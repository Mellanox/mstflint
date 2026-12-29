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

#include "mlxlink_hft_expressions.h"
#include "mlxlink_utils.h"
#include "mlxreg/mlxreg_lib/mlxreg_exception.h"
#include <cctype>
#include <cstdint>
#include <cstring>
#include <string>
#include <spdlog/fmt/bundled/format.h>

namespace
{
struct OperatorInfo
{
    const char* text;
    Operator op;
    Precedence binaryPrecedence; // NONE if the operator is never binary
    bool isUnary;
};

// Grouped by binary precedence, lowest first. Row order does not matter, the lexer takes the longest match.
const OperatorInfo OPERATORS[] = {
  {"||", Operator::BOOLEAN_OR, Precedence::BOOLEAN_OR, false},
  {"&&", Operator::BOOLEAN_AND, Precedence::BOOLEAN_AND, false},
  {"|", Operator::BITWISE_OR, Precedence::BITWISE_OR, false},
  {"^", Operator::BITWISE_XOR, Precedence::BITWISE_XOR, false},
  {"&", Operator::BITWISE_AND, Precedence::BITWISE_AND, false},
  {"==", Operator::EQUAL, Precedence::EQUALITY, false},
  {"!=", Operator::NOT_EQUAL, Precedence::EQUALITY, false},
  {"<", Operator::LESS, Precedence::RELATIONAL, false},
  {"<=", Operator::LESS_EQUAL, Precedence::RELATIONAL, false},
  {">", Operator::GREATER, Precedence::RELATIONAL, false},
  {">=", Operator::GREATER_EQUAL, Precedence::RELATIONAL, false},
  {"<<", Operator::SHIFT_LEFT, Precedence::SHIFT, false},
  {">>", Operator::SHIFT_RIGHT, Precedence::SHIFT, false},
  {"+", Operator::PLUS, Precedence::ADDITIVE, false},
  {"-", Operator::MINUS, Precedence::ADDITIVE, true},
  {"*", Operator::TIMES, Precedence::MULTIPLICATIVE, false},
  {"/", Operator::DIVIDE, Precedence::MULTIPLICATIVE, false},
  {"%", Operator::MOD, Precedence::MULTIPLICATIVE, false},
  {"!", Operator::BOOLEAN_NOT, Precedence::NONE, true},
  {"~", Operator::BITWISE_NOT, Precedence::NONE, true},
};

const OperatorInfo& getOperatorInfo(Operator op)
{
    for (const auto& info : OPERATORS)
    {
        if (info.op == op)
        {
            return info;
        }
    }
    throw mlxreg::MlxRegException("Internal error: operator missing from OPERATORS");
}

// NONE for tokens that are not binary operators
Precedence getBinaryPrecedence(const Token& token)
{
    if (token.type != HftTokenType::OPERATOR)
    {
        return Precedence::NONE;
    }
    return getOperatorInfo(token.op).binaryPrecedence;
}

bool isUnaryOperator(const Token& token)
{
    return token.type == HftTokenType::OPERATOR && getOperatorInfo(token.op).isUnary;
}

bool isIdentifierChar(char c)
{
    return isalnum((unsigned char)c) || c == '_' || c == '.';
}
} // namespace

/*************************************************************/
/* LEXER */
/*************************************************************/
void Expression::_makeToken(HftTokenType type, const string& text, u_int64_t value)
{
    _tokens.push_back(Token{type, text, value, _lexPos, Operator()});
}

void Expression::_lexOperator()
{
    // Longest match, so that e.g. "<=" is not lexed as "<" followed by "="
    const OperatorInfo* match = nullptr;
    size_t matchLength = 0;
    for (const auto& info : OPERATORS)
    {
        const size_t length = strlen(info.text);
        if (length > matchLength && _expStr.compare(_lexPos, length, info.text) == 0)
        {
            match = &info;
            matchLength = length;
        }
    }
    if (match == nullptr)
    {
        _throwLexerError("unexpected character");
    }
    _tokens.push_back(Token{HftTokenType::OPERATOR, match->text, 0, _lexPos, match->op});
    _lexPos += matchLength;
}

void Expression::_lexIdentifier()
{
    const size_t start = _lexPos;
    size_t end = start;
    while (end < _expStr.size())
    {
        if (isIdentifierChar(_expStr[end]))
        {
            end++;
        }
        else if (_expStr[end] == '[')
        {
            // Array index, e.g. psid[3]
            const size_t indexStart = end++;
            while (end < _expStr.size() && isdigit((unsigned char)_expStr[end]))
            {
                end++;
            }
            if (end == indexStart + 1 || end >= _expStr.size() || _expStr[end] != ']')
            {
                _throwLexerError("malformed array index");
            }
            end++;
        }
        else
        {
            break;
        }
    }

    const string text = _expStr.substr(start, end - start);
    if (text == "prev")
    {
        _makeToken(HftTokenType::PREV, text);
    }
    else if (text == "signed")
    {
        _makeToken(HftTokenType::SIGNED, text);
    }
    else
    {
        _makeToken(HftTokenType::FIELD, text);
    }
    _lexPos = end;
}

void Expression::_lexNumber()
{
    const size_t start = _lexPos;
    size_t end = start;
    // Takes the whole word so that e.g. "12abc" or "1.5" is rejected instead of split into a number and a field
    while (end < _expStr.size() && isIdentifierChar(_expStr[end]))
    {
        end++;
    }
    const string text = _expStr.substr(start, end - start);

    size_t parsedLength = 0;
    u_int64_t value = 0;
    try
    {
        // Base 0 accepts decimal, 0x-prefixed hex, and 0-prefixed octal
        value = stoull(text, &parsedLength, 0);
    }
    catch (const out_of_range&)
    {
        _throwLexerError("number out of range");
    }
    if (parsedLength != text.size())
    {
        _throwLexerError("malformed number");
    }
    _makeToken(HftTokenType::NUMBER, text, value);
    _lexPos = end;
}

void Expression::_lexExpression()
{
    while (_lexPos < _expStr.size())
    {
        const char c = _expStr[_lexPos];
        if (isspace((unsigned char)c))
        {
            _lexPos++;
        }
        else if (isdigit((unsigned char)c))
        {
            _lexNumber();
        }
        else if (isalpha((unsigned char)c))
        {
            _lexIdentifier();
        }
        else if (c == '(')
        {
            _makeToken(HftTokenType::OPEN_PAREN, "(");
            _lexPos++;
        }
        else if (c == ')')
        {
            _makeToken(HftTokenType::CLOSE_PAREN, ")");
            _lexPos++;
        }
        else
        {
            _lexOperator();
        }
    }
}

/*************************************************************/
/* PARSER */
/*************************************************************/
unique_ptr<ExpressionNode> Expression::_parseExpression(Precedence minPrecedence)
{
    unique_ptr<ExpressionNode> node = nullptr;
    _assertParserIdx();
    switch (_tokens[_parseIdx].type)
    {
        case HftTokenType::OPEN_PAREN:
            _consumeToken(HftTokenType::OPEN_PAREN, "(");
            node = _parseExpression(Precedence::NONE);
            _consumeToken(HftTokenType::CLOSE_PAREN, ")");
            break;
        case HftTokenType::NUMBER:
            node = unique_ptr<NumberNode>(new NumberNode(_tokens[_parseIdx++].value));
            break;
        case HftTokenType::OPERATOR:
            if (!isUnaryOperator(_tokens[_parseIdx]))
            {
                _throwParserError("expected operand");
            }
            node = _parseUnary();
            break;
        case HftTokenType::FIELD:
        case HftTokenType::PREV:
        case HftTokenType::SIGNED:
            node = _parseField();
            break;
        case HftTokenType::CLOSE_PAREN:
            _throwParserError("expected operand");
            break;
    }
    // Continue parsing binary operators that will fall lower in the tree
    // If a binary operator has lower precedence, it needs to be further up in the tree
    // and will be parsed by the parent call
    while (_parseIdx < _tokens.size() && getBinaryPrecedence(_tokens[_parseIdx]) > minPrecedence)
    {
        node = _parseBinary(std::move(node));
    }
    return node;
}

unique_ptr<UnaryNode> Expression::_parseUnary()
{
    const auto& token = _consumeToken(HftTokenType::OPERATOR, "unary operator");
    auto operand = _parseExpression(Precedence::UNARY);
    return unique_ptr<UnaryNode>(new UnaryNode(token.op, std::move(operand)));
}

unique_ptr<BinaryNode> Expression::_parseBinary(unique_ptr<ExpressionNode> left)
{
    const auto& token = _consumeToken(HftTokenType::OPERATOR, "binary operator");
    auto right = _parseExpression(getBinaryPrecedence(token));
    return unique_ptr<BinaryNode>(new BinaryNode(token.op, std::move(left), std::move(right)));
}

unique_ptr<FieldNode> Expression::_parseField()
{
    bool isPrev = false;
    bool isSigned = false;
    size_t numParen = 0;
    // Need twice to parse prev() and signed()
    for (size_t i = 0;
         i < 2 && _parseIdx < _tokens.size() &&
         (_tokens[_parseIdx].type == HftTokenType::SIGNED || _tokens[_parseIdx].type == HftTokenType::PREV);
         i++)
    {
        if ((_tokens[_parseIdx].type == HftTokenType::SIGNED && isSigned) ||
            (_tokens[_parseIdx].type == HftTokenType::PREV && isPrev))
        {
            _throwParserError("multiple " +
                              string(_tokens[_parseIdx].type == HftTokenType::SIGNED ? "signed" : "prev") + "(");
        }
        isSigned |= _tokens[_parseIdx].type == HftTokenType::SIGNED;
        isPrev |= _tokens[_parseIdx].type == HftTokenType::PREV;
        _parseIdx++;
        _consumeToken(HftTokenType::OPEN_PAREN, "(");
        numParen++;
    }
    const auto& fieldToken = _consumeToken(HftTokenType::FIELD, "field identifier");
    for (size_t i = 0; i < numParen; i++)
    {
        _consumeToken(HftTokenType::CLOSE_PAREN, ")");
    }
    const size_t dotIdx = fieldToken.text.find('.');
    if (dotIdx == string::npos)
    {
        _throwParserError("expected <register alias>.<field name>", &fieldToken);
    }
    string regAlias = fieldToken.text.substr(0, dotIdx);
    toLowerCase(regAlias);
    const string fieldName = fieldToken.text.substr(dotIdx + 1);

    auto regEntry = _regMap->find(regAlias);
    if (regEntry == _regMap->end())
    {
        _throwParserError("register alias '" + regAlias + "' not found", &fieldToken);
    }
    const size_t regIndex = regEntry->second.first;

    // An exact path, so a field in a union is always read from the branch the config names
    const mlxreg::MlxRegLib::LayoutItemRef field = regEntry->second.second->child_by_path(fieldName);
    if (!field)
    {
        _throwParserError("field '" + fieldName + "' not found, fields are given by their full path", &fieldToken);
    }
    if (!_fitsInRegister(field, regEntry->second.second))
    {
        _throwParserError("field '" + fieldName + "' is outside register '" + regAlias + "'", &fieldToken);
    }
    if (!field->isLeaf())
    {
        _throwParserError("field '" + fieldName + "' is not a leaf", &fieldToken);
    }

    return unique_ptr<FieldNode>(new FieldNode(fieldToken.text, isPrev, isSigned, field, regIndex));
}

// A path lookup takes any index on a dynamic array, since a layout has no buffer to bound it, so a configured field
// can lie past the register that is read into the sample buffer. Checks that each array index on the field's path,
// times its element size, stays within the register, computed in 64 bits so an index that wraps the parser's 32-bit
// offset is caught, and that the field ends within the register.
bool Expression::_fitsInRegister(const mlxreg::MlxRegLib::LayoutItemRef& field, mlxreg::MlxRegLib::AdbInstance* regRoot)
{
    const u_int64_t regSize = regRoot->get_size();
    for (mlxreg::MlxRegLib::LayoutItemRef level = field; level && level.get_item() != regRoot; level = level.parent())
    {
        if (level->fieldDesc && level->fieldDesc->isArray() && (u_int64_t)level.arrIdx() * level->get_size() >= regSize)
        {
            return false;
        }
    }
    const u_int64_t regOffset = mlxreg::MlxRegLib::LayoutItemRef(regRoot).get_offset();
    return (u_int64_t)field.get_offset() >= regOffset &&
           (u_int64_t)field.get_offset() - regOffset + field->get_size() <= regSize;
}

/*************************************************************/
/* LEXER AND PARSER ERROR HANDLING */
/*************************************************************/

void Expression::_throwError(const string& reason, size_t position) const
{
    throw HftConfigError("Error parsing expression: " + reason, "", nullptr, (int)position);
}

void Expression::_throwLexerError(const string& reason) const
{
    _throwError(reason, _lexPos);
}

void Expression::_throwParserError(const string& reason, const Token* token) const
{
    const size_t position = token != nullptr ? token->position : _tokens[_parseIdx].position;
    _throwError(reason, position);
}

void Expression::_assertParserIdx() const
{
    if (_parseIdx >= _tokens.size())
    {
        _throwError("unexpected end of expression", _expStr.size());
    }
}

const Token& Expression::_consumeToken(HftTokenType type, const string& expected)
{
    _assertParserIdx();
    if (_tokens[_parseIdx].type != type)
    {
        _throwParserError("expected " + expected + "");
    }
    return _tokens[_parseIdx++];
}

/*************************************************************/
/* NODE EVALUATION */
/*************************************************************/
NumberNode::NumberNode(int64_t value) : _value(value) {}

int64_t NumberNode::evaluate(const HftSlot* slot, const HftSlot* prevSlot) const
{
    (void)slot;
    (void)prevSlot;
    return _value;
}

UnaryNode::UnaryNode(Operator op, unique_ptr<ExpressionNode> operand) : _operator(op), _operand(std::move(operand)) {}

int64_t UnaryNode::evaluate(const HftSlot* slot, const HftSlot* prevSlot) const
{
    // Only the operators marked isUnary in OPERATORS reach here
    switch (_operator)
    {
        case Operator::MINUS:
            // Arithmetic wraps at 64 bits
            return (int64_t)(0 - (u_int64_t)_operand->evaluate(slot, prevSlot));
        case Operator::BOOLEAN_NOT:
            return !_operand->evaluate(slot, prevSlot);
        case Operator::BITWISE_NOT:
            return ~_operand->evaluate(slot, prevSlot);
        default:
            throw mlxreg::MlxRegException("Internal error: unexpected unary operator");
    }
}

FieldNode::FieldNode(const string& field,
                     bool isPrev,
                     bool isSigned,
                     const mlxreg::MlxRegLib::LayoutItemRef& fieldRef,
                     size_t regIndex) :
    _field(field), _isPrev(isPrev), _isSigned(isSigned), _fieldRef(fieldRef), _regIndex(regIndex)
{
}

int64_t FieldNode::evaluate(const HftSlot* slot, const HftSlot* prevSlot) const
{
    const HftSlot* source = _isPrev ? prevSlot : slot;
    // Only the previous sample can be missing, before the first sample has been collected
    if (!source)
    {
        throw ExpressionEvaluationError("prev(" + _field + ") has no previous sample");
    }
    const HftRegisterSample& reg = source->regs[_regIndex];
    if (!reg.valid)
    {
        throw ExpressionEvaluationError("the register of " + _field + " was not read in this sample");
    }
    if ((u_int64_t)_fieldRef.get_offset() + _fieldRef->get_size() > (u_int64_t)reg.data.size() * 32)
    {
        throw ExpressionEvaluationError(_field + " lies outside the register read in this sample");
    }
    u_int64_t value = _fieldRef.popBuf((const u_int8_t*)reg.data.data());
    if (_isSigned)
    {
        // extend sign bit to fill int64_t
        const auto width = _fieldRef->get_size();
        if (width > 0 && width < 64)
        {
            // Flipping the sign bit and subtracting it extends the sign without shifting into the sign bit
            const u_int64_t signBit = 1ULL << (width - 1);
            value = (value ^ signBit) - signBit;
        }
    }
    return value;
}

BinaryNode::BinaryNode(Operator op, unique_ptr<ExpressionNode> left, unique_ptr<ExpressionNode> right) :
    _operator(op), _left(std::move(left)), _right(std::move(right))
{
}

int64_t BinaryNode::evaluate(const HftSlot* slot, const HftSlot* prevSlot) const
{
    // evaluate in place to take advantage of C short-circuiting; arithmetic wraps at 64 bits
    switch (_operator)
    {
        case Operator::TIMES:
            return (int64_t)((u_int64_t)_left->evaluate(slot, prevSlot) * (u_int64_t)_right->evaluate(slot, prevSlot));
        case Operator::DIVIDE:
        case Operator::MOD:
        {
            const int64_t dividend = _left->evaluate(slot, prevSlot);
            const int64_t divisor = _right->evaluate(slot, prevSlot);
            if (divisor == 0)
            {
                throw ExpressionEvaluationError(_operator == Operator::DIVIDE ? "division by zero" : "modulo by zero");
            }
            // The one quotient that overflows, and it traps on x86 instead of wrapping
            if (dividend == INT64_MIN && divisor == -1)
            {
                return _operator == Operator::DIVIDE ? INT64_MIN : 0;
            }
            return _operator == Operator::DIVIDE ? dividend / divisor : dividend % divisor;
        }
        case Operator::PLUS:
            return (int64_t)((u_int64_t)_left->evaluate(slot, prevSlot) + (u_int64_t)_right->evaluate(slot, prevSlot));
        case Operator::MINUS:
            return (int64_t)((u_int64_t)_left->evaluate(slot, prevSlot) - (u_int64_t)_right->evaluate(slot, prevSlot));
        case Operator::SHIFT_LEFT:
        case Operator::SHIFT_RIGHT:
        {
            const int64_t value = _left->evaluate(slot, prevSlot);
            const u_int64_t count = (u_int64_t)_right->evaluate(slot, prevSlot);
            // Shifting by 64 or more gives different results on x86 and ARM
            if (count > 63)
            {
                throw ExpressionEvaluationError("shift count out of range");
            }
            // >> is arithmetic, so a signed() field keeps its sign
            return _operator == Operator::SHIFT_LEFT ? (int64_t)((u_int64_t)value << count) : value >> count;
        }
        case Operator::LESS:
            return _left->evaluate(slot, prevSlot) < _right->evaluate(slot, prevSlot);
        case Operator::LESS_EQUAL:
            return _left->evaluate(slot, prevSlot) <= _right->evaluate(slot, prevSlot);
        case Operator::GREATER:
            return _left->evaluate(slot, prevSlot) > _right->evaluate(slot, prevSlot);
        case Operator::GREATER_EQUAL:
            return _left->evaluate(slot, prevSlot) >= _right->evaluate(slot, prevSlot);
        case Operator::EQUAL:
            return _left->evaluate(slot, prevSlot) == _right->evaluate(slot, prevSlot);
        case Operator::NOT_EQUAL:
            return _left->evaluate(slot, prevSlot) != _right->evaluate(slot, prevSlot);
        case Operator::BITWISE_AND:
            return (u_int64_t)_left->evaluate(slot, prevSlot) & (u_int64_t)_right->evaluate(slot, prevSlot);
        case Operator::BITWISE_XOR:
            return (u_int64_t)_left->evaluate(slot, prevSlot) ^ (u_int64_t)_right->evaluate(slot, prevSlot);
        case Operator::BITWISE_OR:
            return (u_int64_t)_left->evaluate(slot, prevSlot) | (u_int64_t)_right->evaluate(slot, prevSlot);
        case Operator::BOOLEAN_AND:
            return _left->evaluate(slot, prevSlot) && _right->evaluate(slot, prevSlot);
        case Operator::BOOLEAN_OR:
            return _left->evaluate(slot, prevSlot) || _right->evaluate(slot, prevSlot);
        case Operator::BOOLEAN_NOT:
        case Operator::BITWISE_NOT:
            break;
    }
    throw mlxreg::MlxRegException("Internal error: unexpected binary operator");
}

/*************************************************************/
/* EXPRESSION OBJECT */
/*************************************************************/
Expression::Expression(const string& expressionString, const HftRegMap* regMap) :
    _expStr(expressionString), _regMap(regMap)
{
    _lexExpression();
    if (_tokens.empty())
    {
        _throwError("empty expression", _expStr.size());
    }

    _root = _parseExpression(Precedence::NONE);

    if (_parseIdx < _tokens.size())
    {
        _throwParserError("unexpected token '" + _tokens[_parseIdx].text + "'");
    }
    _regMap = nullptr;
}

int64_t Expression::evaluate(const HftSlot* slot, const HftSlot* prevSlot) const
{
    return _root->evaluate(slot, prevSlot);
}

/*************************************************************/
/* FORMATTED EXPRESSION */
/*************************************************************/
FormattedExpression::FormattedExpression(const Json::Value& value, const HftRegMap* regMap)
{
    if (value.isString())
    {
        _formatString = "{}";
        _expressions.emplace_back(value.asString(), regMap);
        _args.reserve(1, 0);
    }
    else
    {
        _formatString = value["formatString"].asString();
        for (const auto& input : value["inputs"])
        {
            try
            {
                _expressions.emplace_back(input.asString(), regMap);
            }
            catch (HftConfigError& e)
            {
                e.addContext("", &input);
                throw;
            }
        }

        _args.reserve(_expressions.size(), 0);

        // Check format string
        for (size_t i = 0; i < _expressions.size(); i++)
        {
            _args.push_back(int64_t(0));
        }
        try
        {
            fmt::vformat(_formatString, _args);
        }
        catch (const fmt::format_error& e)
        {
            throw HftConfigError("Invalid format string \"" + _formatString + "\": " + e.what(), "",
                                 &value["formatString"]);
        }
    }
}

string FormattedExpression::evaluate(const HftSlot* slot, const HftSlot* prevSlot) const
{
    _args.clear();
    try
    {
        for (const auto& expression : _expressions)
        {
            _args.push_back(expression.evaluate(slot, prevSlot));
        }
    }
    catch (const ExpressionEvaluationError&)
    {
        // A value with no result for this sample is output as empty
        return "";
    }
    try
    {
        return fmt::vformat(_formatString, _args);
    }
    catch (const fmt::format_error& e)
    {
        throw mlxreg::MlxRegException("Invalid format string \"" + _formatString + "\": " + e.what());
    }
}
