/*
 * Copyright (c) 2026 NVIDIA CORPORATION & AFFILIATES. All rights reserved.
 *
 * This software is available to you under a choice of one of two
 * licenses.  You may choose to be licensed under the terms of the GNU
 * General Public License (GPL) Version 2, available from the file
 * COPYING in the main directory of this source tree, or the
 * OpenIB.org BSD license below:
 *
 *     Redistribution and use in source and binary forms, with or
 *     without modification, are permitted provided that the following
 *     conditions are met:
 *
 *      - Redistributions of source code must retain the above
 *        copyright notice, this list of conditions and the following
 *        disclaimer.
 *
 *      - Redistributions in binary form must reproduce the above
 *        copyright notice, this list of conditions and the following
 *        disclaimer in the documentation and/or other materials
 *        provided with the distribution.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND,
 * EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF
 * MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND
 * NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS
 * BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN
 * ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN
 * CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 *
 *  Version: $Id$
 *
 */
#pragma once
#include "mlxlink_hft_config_error.h"
#include "mlxlink_hft_structs.h"
#include "mlxreg/mlxreg_lib/mlxreg_lib.h"
#include <json/json.h>
#include <spdlog/fmt/bundled/args.h>
#include <stdexcept>

// Register alias to the register's index in the sample buffer and its layout root
using HftRegMap = map<string, pair<size_t, mlxreg::MlxRegLib::AdbInstance*>>;

enum class HftTokenType
{
    NUMBER,      // Decimal or 0x-prefixed hex literal
    FIELD,       // Full register field path
    PREV,        // prev(...)
    SIGNED,      // signed(...)
    OPEN_PAREN,  // (
    CLOSE_PAREN, // )
    OPERATOR,    // One of Operator; spellings and precedence are in the OPERATORS table
};

enum class Operator
{
    BOOLEAN_NOT,   // !
    BITWISE_NOT,   // ~
    TIMES,         // *
    DIVIDE,        // /
    MOD,           // %
    PLUS,          // +
    MINUS,         // -
    SHIFT_LEFT,    // <<
    SHIFT_RIGHT,   // >>
    LESS,          // <
    LESS_EQUAL,    // <=
    GREATER,       // >
    GREATER_EQUAL, // >=
    EQUAL,         // ==
    NOT_EQUAL,     // !=
    BITWISE_AND,   // &
    BITWISE_XOR,   // ^
    BITWISE_OR,    // |
    BOOLEAN_AND,   // &&
    BOOLEAN_OR,    // ||
};

// C operator precedence; a higher value binds tighter
// E.g. a * b + c is parsed as (a * b) + c
enum class Precedence
{
    NONE = 0,
    BOOLEAN_OR,
    BOOLEAN_AND,
    BITWISE_OR,
    BITWISE_XOR,
    BITWISE_AND,
    EQUALITY,
    RELATIONAL,
    SHIFT,
    ADDITIVE,
    MULTIPLICATIVE,
    UNARY
};

struct Token
{
    HftTokenType type;
    string text;
    u_int64_t value; // Parsed literal, NUMBER only
    size_t position; // Offset of the token in the expression, for error messages
    Operator op;     // OPERATOR only
};

// Thrown when a valid expression has no value for a given sample, e.g. division by zero or prev() on the first
// sample. Callers decide how to treat that sample; parse errors are reported as HftConfigError instead.
class ExpressionEvaluationError : public std::runtime_error
{
public:
    explicit ExpressionEvaluationError(const string& message) : std::runtime_error(message) {}
};

// A null slot stands for a missing previous sample
class ExpressionNode
{
public:
    virtual ~ExpressionNode() = default;
    virtual int64_t evaluate(const HftSlot* slot, const HftSlot* prevSlot) const = 0;
};

class NumberNode : public ExpressionNode
{
public:
    NumberNode(int64_t value);
    int64_t evaluate(const HftSlot* slot, const HftSlot* prevSlot) const override;

private:
    int64_t _value;
};

class UnaryNode : public ExpressionNode
{
public:
    UnaryNode(Operator op, unique_ptr<ExpressionNode> operand);
    int64_t evaluate(const HftSlot* slot, const HftSlot* prevSlot) const override;

private:
    Operator _operator;
    unique_ptr<ExpressionNode> _operand;
};

class BinaryNode : public ExpressionNode
{
public:
    BinaryNode(Operator op, unique_ptr<ExpressionNode> left, unique_ptr<ExpressionNode> right);
    int64_t evaluate(const HftSlot* slot, const HftSlot* prevSlot) const override;

private:
    Operator _operator;
    unique_ptr<ExpressionNode> _left;
    unique_ptr<ExpressionNode> _right;
};

class FieldNode : public ExpressionNode
{
public:
    FieldNode(const string& field,
              bool isPrev,
              bool isSigned,
              const mlxreg::MlxRegLib::LayoutItemRef& fieldRef,
              size_t regIndex);
    int64_t evaluate(const HftSlot* slot, const HftSlot* prevSlot) const override;

private:
    string _field;
    bool _isPrev;
    bool _isSigned;
    mlxreg::MlxRegLib::LayoutItemRef _fieldRef;
    size_t _regIndex;
};

class Expression
{
public:
    Expression(const string& expressionString, const HftRegMap* regMap);

    int64_t evaluate(const HftSlot* slot, const HftSlot* prevSlot) const;

private:
    // Lexer functions
    void _lexExpression();
    void _lexIdentifier();
    void _lexNumber();
    void _lexOperator();
    void _makeToken(HftTokenType type, const string& text, u_int64_t value = 0);

    // Parser functions
    unique_ptr<ExpressionNode> _parseExpression(Precedence minPrecedence);
    unique_ptr<UnaryNode> _parseUnary();
    unique_ptr<BinaryNode> _parseBinary(unique_ptr<ExpressionNode> left);
    unique_ptr<FieldNode> _parseField();

    // Error functions
    void _throwError(const string& reason, size_t position) const;
    void _throwLexerError(const string& reason) const;
    void _throwParserError(const string& reason, const Token* token = nullptr) const;
    static bool _fitsInRegister(const mlxreg::MlxRegLib::LayoutItemRef& field, mlxreg::MlxRegLib::AdbInstance* regRoot);
    void _assertParserIdx() const;
    const Token& _consumeToken(HftTokenType type, const string& expected);

    // Expression tree
    unique_ptr<ExpressionNode> _root;
    string _expStr;

    // Lexer state
    vector<Token> _tokens;
    size_t _lexPos = 0;

    // Parser state
    const HftRegMap* _regMap;
    size_t _parseIdx = 0;
};

class FormattedExpression
{
public:
    // An expression string, or a formatted value object with a formatString and its inputs
    FormattedExpression(const Json::Value& value, const HftRegMap* regMap);

    string evaluate(const HftSlot* slot, const HftSlot* prevSlot) const;

private:
    string _formatString;
    vector<Expression> _expressions;
    // Reused across evaluate() calls so that formatting does not allocate
    mutable fmt::dynamic_format_arg_store<fmt::format_context> _args;
};
