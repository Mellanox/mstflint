/*
 * Copyright (c) 2021 NVIDIA CORPORATION & AFFILIATES. ALL RIGHTS RESERVED.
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
 */

/*************************** _AdbInstance_impl ***************************/
/**
 * Function: _AdbInstance_impl::_AdbInstance_impl
 **/

#include "adb_instance.h"
#include "adb_node.h"
#include "adb_field.h"
#include "adb_expr.h"
#include "adb_exceptionHolder.h"
#include "buf_ops.h"
#include <cctype>
#include <string>
#include <list>
#include <algorithm>
#include <iostream>
#include "common/tools_regex.h"
#include "common/tools_algorithm.h"

namespace Regex = mstflint::common::regex;
namespace Algorithm = mstflint::common::algorithm;

template<bool e, typename T_OFFSET>
_AdbInstance_impl<e, T_OFFSET>::_AdbInstance_impl(AdbField* i_fieldDesc,
                                                  AdbNode* i_nodeDesc,
                                                  uint32_t i_arrIdx,
                                                  _AdbInstance_impl<e, T_OFFSET>* i_parent,
                                                  map<string, string> vars,
                                                  unsigned char adabe_version,
                                                  bool optimize_time,
                                                  bool stop_on_partition,
                                                  PartitionTree* next_partition_tree,
                                                  bool path_array_wildcards) :
    fieldDesc(i_fieldDesc), nodeDesc(i_nodeDesc), parent(i_parent), arrIdx(i_arrIdx), offset(calcArrOffset())
{
    // Re-initializations due to packing efficiency
    if (optimize_time)
    {
        string suffix;
        if (fieldDesc->isArray())
        {
            suffix = path_array_wildcards ? string("[*]") : "[" + to_string(arrIdx + fieldDesc->lowBound) + "]";
        }
        const string& parent_path = parent ? parent->stored_full_path() : EMPTY_NAME;
        _strings.reset(new InstanceStrings());
        string& path = _strings->full_path;
        path.reserve(parent_path.size() + 1 + i_fieldDesc->name.size() + suffix.size());
        if (parent)
        {
            path.append(parent_path).append(1, '.');
        }
        path.append(i_fieldDesc->name).append(suffix);
    }

    // TODO: the whole block below looks unnecesarry
    if (fieldDesc->offset == static_cast<T_OFFSET>(-1))
    {
        if (parent->subItems.size() > 0)
        {
            fieldDesc->offset = parent->subItems.back()->offset;
        }
        else
        {
            fieldDesc->offset = parent->offset;
        }
    }

    if (stop_on_partition)
    {
        partition_props = new LayoutPartitionProps(next_partition_tree);
    }

    if (!stop_on_partition)
    {
        init_props(adabe_version);

        initInstOps();
        eval_expressions(vars);
    }
}

// template<bool eval_expr, typename O>
// template<bool U>
// typename enable_if<U>::type
// _AdbInstance_impl<eval_expr, O>::initInstOps()
// {
//     string value;
//     auto found = getInstanceAttr("condition", value);
//     if (found && parent->getInstanceAttr("is_conditional") == "1")
//     {
//         inst_ops_props.condition.init(value);
//     }

//     found = getInstanceAttr("size_condition", value);
//     if (found)
//     {
//         string cond_size = value;
//         if (cond_size.substr(0, 10) == "$(parent).")
//         {
//             cond_size.erase(0, 10);
//         }
//         inst_ops_props.conditionalSize.init(cond_size);
//     }
// }

// template<bool eval_expr, typename O>
// template<bool U>
// typename enable_if<!U>::type
// _AdbInstance_impl<eval_expr, O>::initInstOps()
// {
//     return;
// }

template<bool e, typename T_OFFSET>
T_OFFSET _AdbInstance_impl<e, T_OFFSET>::calcArrOffset(uint8_t align)
{
    T_OFFSET parent_offset = parent ? parent->offset : 0;
    if (fieldDesc->eSize() >= 32)
    {
        // Make sure this is dword aligned
        if (fieldDesc->eSize() % 32 || parent_offset % 32 || fieldDesc->offset % 32)
        {
            throw AdbException("Field " + fieldDesc->name + " isn't dword aligned");
        }
    }
    return array_element_offset(parent_offset, arrIdx, align);
}

template<bool e, typename T_OFFSET>
void _AdbInstance_impl<e, T_OFFSET>::set_big_endian_arr(bool big_endian_arr)
{
    _big_endian_arr = big_endian_arr;
}

template<bool e, typename T_OFFSET>
T_OFFSET _AdbInstance_impl<e, T_OFFSET>::element_offset(uint32_t index) const
{
    if (fieldDesc->array_type < AdbField::ArrayType::unlimited && index >= fieldDesc->arrayLen())
    {
        throw AdbException("No element offset for index " + to_string(index) + " of field " + fieldDesc->name);
    }
    return array_element_offset(parent ? parent->offset : 0, index, 32);
}

template<bool e, typename T_OFFSET>
T_OFFSET
  _AdbInstance_impl<e, T_OFFSET>::array_element_offset(T_OFFSET parent_offset, uint32_t index, uint8_t align) const
{
    T_OFFSET element_size = fieldDesc->eSize();
    if (element_size >= 32 || !_big_endian_arr || fieldDesc->array_type == AdbField::ArrayType::none ||
        fieldDesc->array_type == AdbField::ArrayType::single_entry)
    {
        return parent_offset + fieldDesc->offset + element_size * index;
    }
    // be arrays, small elements
    T_OFFSET array_offset = parent_offset + fieldDesc->offset;
    T_OFFSET array_dword_offset = array_offset / align * align;
    T_OFFSET element_dword_offset =
      (align - array_offset % align + ((T_OFFSET)index - 1) * element_size) / align * align;
    T_OFFSET element_bit_offset = (array_offset + (align - (T_OFFSET)index * element_size) % align) % align;
    return array_dword_offset + element_dword_offset + element_bit_offset;
}

template<bool e, typename O>
const string& _AdbInstance_impl<e, O>::element_name(uint32_t index) const
{
    return fieldDesc->element_name(index);
}

template<bool e, typename O>
bool _AdbInstance_impl<e, O>::is_valid_index(uint32_t index) const
{
    string fiVal = getInstanceAttr("valid_first_index");
    string strideVal = getInstanceAttr("valid_stride");
    if (fiVal.empty() || strideVal.empty())
    {
        return true;
    }
    uint32_t fi = stoul(fiVal);
    int stride = stoi(strideVal);
    if (stride <= 0)
    {
        return index == fi;
    }
    return index >= fi && (index - fi) % static_cast<uint32_t>(stride) == 0;
}

template<bool e, typename O>
bool _AdbInstance_impl<e, O>::stop_on_partition() const
{
    return partition_props != nullptr;
}

template<bool eval_expr, typename O>
template<bool U>
typename enable_if<U>::type _AdbInstance_impl<eval_expr, O>::eval_expressions(AttrsMap& parent_vars)
{
    try
    {
        // First add the special variables
        parent_vars["NAME"] = get_field_name();
        parent_vars["ARR_IDX"] = to_string(arrIdx);
        parent_vars["BN"] = "[" + to_string(offset % 32 + get_size() - 1) + ":" + to_string(offset % 32) + "]";
        parent_vars["parent"] = "#(parent)"; // special internal name

        // Get variables attribute value
        AttrsMap::iterator it = fieldDesc->attrs.find("variables");

        // build var_name->value map from varAttrStr
        if (it != fieldDesc->attrs.end())
        {
            string& varStr = it->second;
            Algorithm::trim(varStr);
            Regex::match_results<string::const_iterator> what;
            string::const_iterator start = varStr.begin();
            string::const_iterator end = varStr.end();

            string var;
            string exp;

            while (Regex::regex_search(start, end, what, EXP_PATTERN))
            {
                var = string(what[1].first, what[1].second);
                exp = string(what[2].first, what[2].second);

                parent_vars[var] = evalExpr(exp, &parent_vars);
                start = what[0].second;
            }
        }

        // evaluate other attrs
        for (auto attr : fieldDesc->attrs)
        {
            if (attr.first == "variables")
            {
                continue;
            }
            setInstanceAttr(attr.first, evalExpr(attr.second, &parent_vars));
        }
        inst_ops_props.varsMap = parent_vars;
    }
    catch (AdbException& exp)
    {
        string exceptionTxt = "Failed to evaluate expression for field (" + fullName() + "): " + exp.what_s();
        throw AdbException(exceptionTxt);
    }
}

template<bool eval_expr, typename O>
template<bool U>
typename enable_if<!U>::type _AdbInstance_impl<eval_expr, O>::eval_expressions(AttrsMap& parent_vars)
{
    (void)parent_vars;
    return;
}

template<bool e, typename O>
string _AdbInstance_impl<e, O>::evalExpr(string expr, AttrsMap* vars)
{
    if (expr.find('$') == string::npos)
    {
        return expr;
    }

    Regex::smatch what, what2;
    while (Regex::regex_search(expr, what, SINGLE_EXPR_PATTERN))
    {
        string vname = what[3].str();
        string vvalue;

        // Need to change to array-like initialization when we'll move to c++11
        vector<string> specialVars;
        specialVars.push_back("NAME");
        specialVars.push_back("ARR_IDX");
        specialVars.push_back("BN");
        specialVars.push_back("parent");

        if (Regex::regex_search(vname, what2, SINGLE_VAR_PATTERN))
        {
            if (find(specialVars.begin(), specialVars.end(), vname) == specialVars.end())
            {
                return expr;
            }
            else
            {
                AttrsMap::iterator it = vars->find(vname);
                if (it == vars->end())
                {
                    throw AdbException("Can't find the variable: " + vname);
                }
                vvalue = it->second;
            }
        }
        else
        {
            string vnameCopy = vname;
            Regex::smatch matches;
            while (Regex::regex_search(vnameCopy, matches, VAR_IN_EXPR_PATTERN))
            {
                if (find(specialVars.begin(), specialVars.end(), matches[0]) == specialVars.end())
                {
                    return expr;
                }
                vnameCopy = matches.suffix();
            }

            const char* expPtr = vname.c_str();
            uint64_t res;
            AdbExpr adbExpr;
            adbExpr.setVars(vars);
            int status = adbExpr.expr(&expPtr, &res);
            string statusStr;

            if (status < 0)
            {
                switch (status)
                {
                    case Expr::ERR_RPAR_EXP:
                        statusStr = "Right parentheses expected";
                        break;

                    case Expr::ERR_VALUE_EXP:
                        statusStr = "Value expected";
                        break;

                    case Expr::ERR_BIN_EXP:
                        statusStr = "Binary operation expected ";
                        break;

                    case Expr::ERR_DIV_ZERO:
                        statusStr = "Divide zero attempt";
                        break;

                    case Expr::ERR_BAD_NUMBER:
                        statusStr = "Bad constant syntax";
                        break;

                    case Expr::ERR_BAD_NAME:
                        statusStr = "Variable Name not resolved";
                        break;

                    default:
                        statusStr = "Unknown error";
                }

                throw AdbException("Error evaluating expression " + expr + " : " + statusStr);
            }

            vvalue = to_string(res);
        }

        expr = what[1].str() + vvalue + what[4].str();
    }

    return expr;
}

/**
 * Function: _AdbInstance_impl::addPathSuffixForArraySupport
 **/
template<bool e, typename O>
string _AdbInstance_impl<e, O>::addPathSuffixForArraySupport(string path)
{
    if (path[path.length() - 1] == ']')
    { // Won't add suffix if leaf is in Array
        return "";
    }
    size_t pos = 0;
    string suffix = "";
    while ((pos = path.find("[")) != std::string::npos)
    { // Add array index number in path to suffix.
        size_t end_pos = path.find("]");
        size_t len = end_pos - pos - 1;
        suffix = suffix + "_" + path.substr(pos + 1, len);
        path.erase(0, end_pos + 1);
    }
    return suffix;
}

/**
 * Function: _AdbInstance_impl::_AdbInstance_impl
 **/
template<bool e, typename O>
_AdbInstance_impl<e, O>::~_AdbInstance_impl()
{
    for (size_t i = 0; i < subItems.size(); i++)
    {
        delete subItems[i];
    }

    if (inst_ops_props.instAttrsMap)
    {
        delete inst_ops_props.instAttrsMap;
    }

    if (partition_props)
    {
        delete partition_props;
    }
}

/**
 * Function: _AdbInstance_impl::get_field_name
 **/
template<bool e, typename O>
const string& _AdbInstance_impl<e, O>::get_field_name() const
{
    if (_strings && _strings->name_override)
    {
        return *_strings->name_override;
    }
    // Only the root of an optimize_time layout gets here. A root's path is its name, so init_root_name
    // stores the name once, as the path, rather than also as an override.
    if (!parent && !stored_full_path().empty())
    {
        return _strings->full_path;
    }
    if (!parent || !fieldDesc)
    {
        return nodeDesc ? nodeDesc->name : EMPTY_NAME;
    }
    return fieldDesc->isArray() ? fieldDesc->element_name(arrIdx) : fieldDesc->name;
}

template<bool e, typename O>
void _AdbInstance_impl<e, O>::set_field_name(const string& name)
{
    if (!_strings)
    {
        _strings.reset(new InstanceStrings());
    }
    _strings->name_override.reset(new string(name));
}

template<bool e, typename O>
void _AdbInstance_impl<e, O>::set_offset(O new_offset)
{
    offset = new_offset;
}

template<bool e, typename O>
void _AdbInstance_impl<e, O>::init_root_name(const string& name, bool store_full_path)
{
    if (store_full_path)
    {
        unique_ptr<InstanceStrings> strings(new InstanceStrings());
        strings->full_path = name;
        _strings.swap(strings);
    }
    else
    {
        set_field_name(name);
    }
}

template<bool e, typename O>
const string& _AdbInstance_impl<e, O>::stored_full_path() const
{
    return _strings ? _strings->full_path : EMPTY_NAME;
}

/**
 * Function: _AdbInstance_impl::get_size
 **/
template<bool e, typename T_OFFSET>
T_OFFSET _AdbInstance_impl<e, T_OFFSET>::get_size() const
{
    return fieldDesc ? fieldDesc->eSize() : nodeDesc ? nodeDesc->get_size() : 0;
}

/**
 * Function: _AdbInstance_impl::get_max_leaf_size
 **/
template<bool e, typename T_OFFSET>
T_OFFSET _AdbInstance_impl<e, T_OFFSET>::get_max_leaf_size() const
{
    return _max_leaf ? _max_leaf->get_size() : 0;
}

/**
 * Function: _AdbInstance_impl::get_max_leaf_size
 **/
template<bool e, typename O>
void _AdbInstance_impl<e, O>::update_max_leaf()
{
    uint64_t esize = fieldDesc ? fieldDesc->get_size() : 0;
    if ((fieldDesc->isLeaf() || fieldDesc->subNode == "uint64") && (esize == 16 || esize == 32 || esize == 64)) // A
                                                                                                                // leaf
    {
        _max_leaf = fieldDesc;
    }
    if (parent)
    {
        if (_max_leaf && _max_leaf->get_size() > parent->get_max_leaf_size())
        {
            parent->_max_leaf = _max_leaf;
        }
    }
}

/**
 * Function: _AdbInstance_impl::isLeaf
 **/
template<bool e, typename O>
bool _AdbInstance_impl<e, O>::isLeaf()
{
    return nodeDesc == NULL;
}

/**
 * Function: isUnionisUnion
 **/
template<bool e, typename O>
bool _AdbInstance_impl<e, O>::isUnion()
{
    return isNode() && nodeDesc->isUnion;
}

/**
 * Function: _AdbInstance_impl::isStruct
 **/
template<bool e, typename O>
bool _AdbInstance_impl<e, O>::isStruct()
{
    return isNode() && !isUnion();
}

/**
 * Function: _AdbInstance_impl::isNode
 **/
template<bool e, typename O>
bool _AdbInstance_impl<e, O>::isNode()
{
    return !isLeaf();
}

/**
 * Function: _AdbInstance_impl::get_array_size
 **/
template<bool e, typename T_OFFSET>
T_OFFSET _AdbInstance_impl<e, T_OFFSET>::get_array_size()
{
    return fieldDesc ? fieldDesc->get_size() : 0;
}

/**
 * Function: _AdbInstance_impl::isNode
 **/
template<bool e, typename O>
bool _AdbInstance_impl<e, O>::isPartOfArray()
{
    return fieldDesc->isArray();
}

/**
 * Function: _AdbInstance_impl::fullName
 **/
template<bool e, typename O>
string _AdbInstance_impl<e, O>::fullName(size_t skipLevel)
{
    const string& full_path = stored_full_path();
    if (!full_path.empty())
    {
        if (skipLevel == 0)
        {
            return full_path;
        }
        else
        {
            size_t pos = 0;
            for (size_t i = 0; i < skipLevel; ++i)
            {
                pos = full_path.find('.', pos);
                if (pos == std::string::npos)
                {
                    return "";
                }
                ++pos;
            }
            return full_path.substr(pos);
        }
    }
    return walk_full_name(skipLevel);
}

template<bool e, typename O>
string _AdbInstance_impl<e, O>::walk_full_name(size_t skipLevel) const
{
    size_t depth = 0;
    for (const _AdbInstance_impl<e, O>* p = this; p != nullptr; p = p->parent)
    {
        ++depth;
    }
    if (depth <= skipLevel)
    {
        return get_field_name();
    }
    size_t levels = depth - skipLevel;
    size_t length = levels - 1;
    const _AdbInstance_impl<e, O>* p = this;
    for (size_t i = 0; i < levels; ++i, p = p->parent)
    {
        length += p->get_field_name().size();
    }
    string path;
    path.reserve(length);
    append_walked_path(path, levels);
    return path;
}

template<bool e, typename O>
void _AdbInstance_impl<e, O>::append_walked_path(string& out, size_t levels) const
{
    if (levels > 1)
    {
        parent->append_walked_path(out, levels - 1);
        out.push_back(path_seperator);
    }
    out.append(get_field_name());
}

template<bool e, typename O>
void _AdbInstance_impl<e, O>::init_props(unsigned char adabe_version)
// and it's bugous
{
    if (!fieldDesc)
    {
        return;
    }

    if (parent)
    {
        if (!parent->inst_props.valid_array_index)
        {
            inst_props.valid_array_index = 0;
        }

        if (!inst_props.valid_array_index)
        {
            inst_props.access_r = 1;
            inst_props.access_w = 1;
            inst_props.is_semaphore = 0;
        }
        else
        {
            if (!parent->inst_props.access_w)
            {
                inst_props.access_w = 0;
            }
            if (!parent->inst_props.access_r)
            {
                inst_props.access_r = 0;
            }
            if (parent->inst_props.is_semaphore)
            {
                inst_props.is_semaphore = 1;
            }
            if (parent->inst_props.is_index)
            {
                inst_props.is_index = 1;
            }
            if (parent->inst_props.is_op)
            {
                inst_props.is_op = 1;
            }
        }
    }

    if (isPartOfArray() && !is_valid_index(arrIdx))
    {
        inst_props.valid_array_index = 0;
    }

    string access_type;
    string sem;
    if (adabe_version == 2)
    {
        access_type = getInstanceAttr("access_type");
        if (access_type == "ReadSet")
        {
            inst_props.is_semaphore = 1;
        }
        else if (access_type == "WO")
        {
            inst_props.access_r = 0;
        }
        else if (access_type == "RO")
        {
            inst_props.access_w = 0;
        }
    }
    else
    {
        sem = getInstanceAttr("sem");
        access_type = getInstanceAttr("rw");
        if (access_type.empty())
        {
            access_type = getInstanceAttr("access");
        }
        if (!sem.empty())
        {
            inst_props.is_semaphore = stoi(sem) > 0;
        }
        if (access_type == "WO")
        {
            inst_props.is_index = 0;
            inst_props.is_op = 0;
            inst_props.access_r = 0;
            inst_props.access_w = 1;
        }
        else if (access_type == "RO")
        {
            inst_props.is_index = 0;
            inst_props.is_op = 0;
            inst_props.access_w = 0;
            inst_props.access_r = 1;
        }
        else if (access_type == "RW")
        {
            inst_props.is_index = 0;
            inst_props.is_op = 0;
            inst_props.access_r = 1;
            inst_props.access_w = 1;
        }
        else if (access_type == "INDEX")
        {
            inst_props.access_r = 1;
            inst_props.access_w = 1;
            inst_props.is_index = 1;
        }
        else if (access_type == "OP")
        {
            inst_props.access_r = 1;
            inst_props.access_w = 1;
            inst_props.is_op = 1;
        }
    }

    sem = getInstanceAttr("gw");
    if (!sem.empty())
    {
        inst_props.is_semaphore = stoi(sem) > 0;
    }
}

/**
 * Function: _AdbInstance_impl::fullName
 **/
template<bool e, typename O>
bool _AdbInstance_impl<e, O>::isReserved()
{
    return fieldDesc->isReserved;
}

template<bool e, typename O>
bool _AdbInstance_impl<e, O>::is_valid_array_index() const
{
    return inst_props.valid_array_index;
}

template<bool e, typename O>
bool _AdbInstance_impl<e, O>::is_semaphore() const
{
    return inst_props.is_semaphore;
}

template<bool e, typename O>
bool _AdbInstance_impl<e, O>::is_ro() const
{
    return inst_props.access_r && !inst_props.access_w;
}

template<bool e, typename O>
bool _AdbInstance_impl<e, O>::is_wo() const
{
    return !inst_props.access_r && inst_props.access_w;
}

template<bool e, typename O>
bool _AdbInstance_impl<e, O>::is_index() const
{
    return inst_props.is_index;
}

template<bool e, typename O>
bool _AdbInstance_impl<e, O>::is_op() const
{
    return inst_props.is_op;
}

/**
 * Function: _AdbInstance_impl::dwordAddr
 **/
template<bool e, typename T_OFFSET>
T_OFFSET _AdbInstance_impl<e, T_OFFSET>::dwordAddr(uint8_t alignment)
{
    return (offset / alignment) << 2;
}

/**
 * Function: _AdbInstance_impl::startBit
 **/
template<bool e, typename O>
uint32_t _AdbInstance_impl<e, O>::startBit(uint8_t alignment)
{
    return offset % alignment;
}

/**
 * Function: _AdbInstance_impl::operator<
 **/
template<bool e, typename T_OFFSET>
bool _AdbInstance_impl<e, T_OFFSET>::operator<(const _AdbInstance_impl<e, T_OFFSET>& other)
{
    return offset < other.offset;
}

/**
 * Function: _AdbInstance_impl::getChildByPath
 **/
template<bool e, typename O>
_AdbInstance_impl<e, O>* _AdbInstance_impl<e, O>::getChildByPath(const string& path, bool isCaseSensitive)
{
    string effPath = isCaseSensitive ? path : Algorithm::to_lower_copy(path);

    if (effPath[0] == '.')
    {
        effPath.erase(0, 1);
    }

    size_t idx = effPath.find(".");
    string childName = idx == string::npos ? effPath : effPath.substr(0, idx);
    string grandChildPath = idx == string::npos ? string() : effPath.substr(idx + 1);

    if (path.empty())
    {
        return this;
    }

    auto matchesLowered = [&childName](const string& name)
    {
        return name.size() == childName.size() &&
               equal(name.begin(), name.end(), childName.begin(),
                     [](char c, char lowered)
                     { return static_cast<char>(tolower(static_cast<unsigned char>(c))) == lowered; });
    };

    // Search for childName
    _AdbInstance_impl<e, O>* child = NULL;
    for (size_t i = 0; i < subItems.size(); i++)
    {
        const string& subName = subItems[i]->get_field_name();
        if (isCaseSensitive ? subName == childName : matchesLowered(subName))
        {
            child = subItems[i];
            break;
        }
    }

    if (!child)
    {
        return NULL;
    }

    // if grandChildPath isn't empty this means we need to continue and find the desired field in grand child node
    return grandChildPath.empty() ? child : child->getChildByPath(grandChildPath, isCaseSensitive);
}

/**
 * Function: _AdbInstance_impl::findChild
 **/
template<bool e, typename O>
vector<_AdbInstance_impl<e, O>*>
  _AdbInstance_impl<e, O>::findChild(const string& childName, bool isCaseSensitive, bool by_inst_name)
{
    string effName = isCaseSensitive ? childName : Algorithm::to_lower_copy(childName);
    vector<_AdbInstance_impl<e, O>*> childList;

    if (by_inst_name || isLeaf())
    {
        if (get_field_name() == childName)
        {
            childList.push_back(this);
        }
    }
    else
    {
        if (isNode() && nodeDesc->name == childName)
        {
            childList.push_back(this);
        }
    }

    // do that recursively for all child items
    for (size_t i = 0; i < subItems.size(); i++)
    {
        vector<_AdbInstance_impl<e, O>*> l = subItems[i]->findChild(effName, true);
        childList.insert(childList.end(), l.begin(), l.end());
    }

    return childList;
}

// TODO(#5385215): the delegation to getChildByPath() is removed when a static array becomes one item; the lookup then
// parses the element indices itself
template<bool e, typename O>
typename _AdbInstance_impl<e, O>::Ref _AdbInstance_impl<e, O>::child_by_path(const string& path, bool isCaseSensitive)
{
    return Ref(getChildByPath(path, isCaseSensitive));
}

// TODO(#5385215): the delegation to get_layout_item_by_path() is removed when a static array becomes one item; the
// lookup then resolves the element indices itself
template<bool e, typename O>
typename _AdbInstance_impl<e, O>::Ref _AdbInstance_impl<e, O>::item_by_path(const string& path)
{
    return Ref(get_layout_item_by_path(path));
}

// TODO(#5385215): the delegation to findChild() is removed with findChild(); the search then expands the arrays into
// element references itself
template<bool e, typename O>
vector<typename _AdbInstance_impl<e, O>::Ref>
  _AdbInstance_impl<e, O>::find_children(const string& name, bool isCaseSensitive, bool by_inst_name)
{
    vector<Ref> found;
    for (_AdbInstance_impl<e, O>* child : findChild(name, isCaseSensitive, by_inst_name))
    {
        found.emplace_back(child);
    }
    return found;
}

/**
 * Function: _AdbInstance_impl::get_root
 **/
template<bool e, typename O>
_AdbInstance_impl<e, O>* _AdbInstance_impl<e, O>::get_root()
{
    auto current_layout_item = this;
    while (current_layout_item->parent)
    {
        current_layout_item = current_layout_item->parent;
    }
    return current_layout_item;
}

/**
 * Function: _AdbInstance_impl::get_layout_item_by_path
 **/
template<bool e, typename T_OFFSET>
_AdbInstance_impl<e, T_OFFSET>* _AdbInstance_impl<e, T_OFFSET>::get_layout_item_by_path(const std::string& path)
{
    size_t separator_index = path.find(".");
    _AdbInstance_impl<e, T_OFFSET>* root_item = nullptr;

    // If There's a parent or segment prefix search path according to the prefix
    if (separator_index != std::string::npos)
    {
        std::string prefix = path.substr(0, separator_index);
        // Parent prefix list: "#(parent)", "$(parent)"
        if (prefix == "#(parent)" || prefix == "$(parent)")
        {
            root_item = this->parent;
            if (root_item && root_item->isUnion())
            {
                root_item = root_item->parent;
            }
            return root_item ? root_item->getChildByPath(path.substr(separator_index + 1)) : nullptr;
        }
        // Segment prefix: "$(segment)" todo: implement get_segment
        // else if (prefix == "$(segment)")
        // {
        //     root_item = this->get_segment();
        //     return root_item ? root_item->getChildByPath(path.substr(separator_index + 1)) : nullptr;
        // }
    }

    // If no relevant prefix
    else
    {
        root_item = this->parent;
        if (!root_item)
        {
            return nullptr;
        }

        // Try searching from parent
        _AdbInstance_impl<e, T_OFFSET>* found_item = root_item->getChildByPath(path);
        if (found_item)
        {
            return found_item;
        }

        // Try searching from segment root
        root_item = this->get_root();
        found_item = root_item->getChildByPath(path);
        if (found_item)
        {
            return found_item;
        }

        // Finally, try searching by DFS from segment root
        return root_item->find_layout_item_dfs(path);
    }

    return nullptr;
}

/**
 * Function: _AdbInstance_impl::_find_layout_item_dfs
 **/
template<bool e, typename T_OFFSET>
_AdbInstance_impl<e, T_OFFSET>* _AdbInstance_impl<e, T_OFFSET>::find_layout_item_dfs(const std::string& path)
{
    // Use a stack for DFS (equivalent to Python's deque)
    std::vector<_AdbInstance_impl<e, T_OFFSET>*> dfs_stack;

    // Add all subItems in reverse order to stack (equivalent to reversed(this->subItems))
    for (int i = this->subItems.size() - 1; i >= 0; --i)
    {
        dfs_stack.push_back(this->subItems[i]);
    }

    while (!dfs_stack.empty())
    {
        _AdbInstance_impl<e, T_OFFSET>* current_item = dfs_stack.back();
        dfs_stack.pop_back();

        _AdbInstance_impl<e, T_OFFSET>* found_item = current_item->getChildByPath(path);
        if (found_item)
        {
            return found_item;
        }

        // Add all subItems in reverse order to stack
        for (int i = current_item->subItems.size() - 1; i >= 0; --i)
        {
            dfs_stack.push_back(current_item->subItems[i]);
        }
    }

    return nullptr;
}

/**
 * Function: _AdbInstance_impl::getAttr
 **/
template<bool e, typename O>
string _AdbInstance_impl<e, O>::getInstanceAttr(const string& attrName) const
{
    if (inst_ops_props.instAttrsMap)
    {
        LayoutItemAttrsMap::iterator it = inst_ops_props.instAttrsMap->find(attrName);
        return it == inst_ops_props.instAttrsMap->end() ? string() : it->second;
    }
    else if (fieldDesc)
    {
        AttrsMap::iterator it = fieldDesc->attrs.find(attrName);
        return it == fieldDesc->attrs.end() ? string() : it->second;
    }
    else if (nodeDesc)
    {
        AttrsMap::iterator it = nodeDesc->attrs.find(attrName);
        return it == nodeDesc->attrs.end() ? string() : it->second;
    }
    return string();
}

/**
 * Function: _AdbInstance_impl::getAttr
 **/
template<bool e, typename O>
bool _AdbInstance_impl<e, O>::getInstanceAttr(const string& attrName,
                                              string& value) // TODO: solve this with templates or more general impl of
                                                             // iterator
{
    bool ret{false};
    if (inst_ops_props.instAttrsMap)
    {
        LayoutItemAttrsMap::iterator it = inst_ops_props.instAttrsMap->find(attrName);
        if (it != inst_ops_props.instAttrsMap->end())
        {
            value = it->second;
            ret = true;
        }
    }
    else if (fieldDesc)
    {
        AttrsMap::iterator it = fieldDesc->attrs.find(attrName);
        if (it != fieldDesc->attrs.end())
        {
            value = it->second;
            ret = true;
        }
    }
    else if (nodeDesc)
    {
        AttrsMap::iterator it = nodeDesc->attrs.find(attrName);
        if (it != nodeDesc->attrs.end())
        {
            value = it->second;
            ret = true;
        }
    }
    return ret;
}

/**
 * Function: _AdbInstance_impl::getInstanceAttrIterator
 **/
template<bool e, typename O>
LayoutItemAttrsMap::iterator _AdbInstance_impl<e, O>::getInstanceAttrIterator(const string& attrName)
{
    if (inst_ops_props.instAttrsMap)
    {
        return inst_ops_props.instAttrsMap->find(attrName);
    }
    else
    {
        throw AdbException("Getting Layout-Item attributes is illegal, when eval_expr is disabled");
    }
}

/**
 * Function: _AdbInstance_impl::setInstanceAttr
 **/
template<bool e, typename O>
void _AdbInstance_impl<e, O>::setInstanceAttr(const string& attrName, const string& attrValue)
{
    if (!inst_ops_props.instAttrsMap)
    {
        AttrsMap& attrs_map = !parent ? nodeDesc->attrs : fieldDesc->attrs;
        inst_ops_props.instAttrsMap = new LayoutItemAttrsMap(attrs_map);
    }

    (*(inst_ops_props.instAttrsMap))[attrName] = attrValue;
}

/**
 * Function: _AdbInstance_impl::setVarsMap - set an item in vars map
 **/
template<bool eval_expr, typename O>
template<bool U>
typename enable_if<U>::type _AdbInstance_impl<eval_expr, O>::setVarsMap(const string& attrName, const string& attrValue)
{
    inst_ops_props.varsMap[attrName] = attrValue;
}

template<bool eval_expr, typename O>
template<bool U>
typename enable_if<!U>::type _AdbInstance_impl<eval_expr, O>::setVarsMap(const string& attrName,
                                                                         const string& attrValue)
{
    (void)attrName;
    (void)attrValue;
    return;
}

/**
 * Function: _AdbInstance_impl::setVarsMap - set an item in vars map
 **/
template<bool eval_expr, typename O>
template<bool U>
typename enable_if<U>::type _AdbInstance_impl<eval_expr, O>::setVarsMap(const AttrsMap& AttrsMap)
{
    inst_ops_props.varsMap = AttrsMap;
}

template<bool eval_expr, typename O>
template<bool U>
typename enable_if<!U>::type _AdbInstance_impl<eval_expr, O>::setVarsMap(const AttrsMap& AttrsMap)
{
    (void)AttrsMap;
    return;
}

// /**
//  * Function: _AdbInstance_impl::setVarsMap - returns a copy of vars map
//  **/
template<bool eval_expr, typename O>
template<bool U>
typename enable_if<U, AttrsMap>::type _AdbInstance_impl<eval_expr, O>::getVarsMap()
{
    return inst_ops_props.varsMap;
}

template<bool eval_expr, typename O>
template<bool U>
typename enable_if<!U, AttrsMap>::type _AdbInstance_impl<eval_expr, O>::getVarsMap()
{
    return AttrsMap();
}

template<bool eval_expr, typename O>
template<bool U>
typename enable_if<U, _AdbCondition_impl<O>*>::type _AdbInstance_impl<eval_expr, O>::getCondition()
{
    return inst_ops_props.condition.get_condition().empty() ? nullptr : &(inst_ops_props.condition);
}

template<bool eval_expr, typename O>
template<bool U>
typename enable_if<!U, _AdbCondition_impl<O>*>::type _AdbInstance_impl<eval_expr, O>::getCondition()
{
    return nullptr;
}

template<bool eval_expr, typename O>
template<bool U>
typename enable_if<U, _AdbCondition_impl<O>*>::type _AdbInstance_impl<eval_expr, O>::getArraySizeCondition()
{
    return inst_ops_props.conditionalSize.get_condition().empty() ? nullptr : &(inst_ops_props.conditionalSize);
}

template<bool eval_expr, typename O>
template<bool U>
typename enable_if<!U, _AdbCondition_impl<O>*>::type _AdbInstance_impl<eval_expr, O>::getArraySizeCondition()
{
    return nullptr;
}

/**
 * Function: _AdbInstance_impl::isEnumExists
 **/
template<bool e, typename O>
bool _AdbInstance_impl<e, O>::isEnumExists()
{
    return inst_ops_props.instAttrsMap ? inst_ops_props.instAttrsMap->contains("enum") :
           fieldDesc                   ? fieldDesc->attrs.count("enum") :
                                         false;
}

/**
 * Function: _AdbInstance_impl::enumToInt
 **/
template<bool e, typename O>
bool _AdbInstance_impl<e, O>::enumToInt(const string& name, uint64_t& val)
{
    string enums;
    bool enum_found = getInstanceAttr("enum", enums);

    if (!enum_found)
    {
        return false;
    }

    vector<string> enumValues;
    Algorithm::split(enumValues, enums, Algorithm::is_any_of(","));

    for (size_t i = 0; i < enumValues.size(); i++)
    {
        vector<string> pair;
        string trimedEnumValues = enumValues[i];
        Algorithm::trim(trimedEnumValues);
        Algorithm::split(pair, trimedEnumValues, Algorithm::is_any_of("="));

        if (pair.size() != 2)
        {
            continue;
        }

        char* end;
        if (pair[0] == name)
        {
            val = strtoul(pair[1].c_str(), &end, 0);
            if (*end != '\0')
            {
                return false;
            }
            return true;
        }
    }

    return false;
}

/**
 * Function: _AdbInstance_impl::intToEnum
 **/
template<bool e, typename O>
bool _AdbInstance_impl<e, O>::intToEnum(uint64_t val, string& valName)
{
    string enums;
    bool enum_found = getInstanceAttr("enum", enums);

    if (!enum_found)
    {
        return false;
    }

    vector<string> enumValues;
    Algorithm::split(enumValues, enums, Algorithm::is_any_of(","));

    for (size_t i = 0; i < enumValues.size(); i++)
    {
        vector<string> pair;
        string trimedEnumValues = enumValues[i];
        Algorithm::trim(trimedEnumValues);
        Algorithm::split(pair, trimedEnumValues, Algorithm::is_any_of("="));

        if (pair.size() != 2)
        {
            continue;
        }

        char* end;
        uint64_t tmp = strtoul(pair[1].c_str(), &end, 0);
        if (*end != '\0')
        {
            continue;
        }

        if (tmp == val)
        {
            valName = pair[0];
            return true;
        }
    }

    return false;
}

/**
 * Function: _AdbInstance_impl::getEnumMap
 **/
template<bool e, typename O>
map<string, uint64_t> _AdbInstance_impl<e, O>::getEnumMap()
{
    map<string, uint64_t> enumMap;
    string enums;

    bool enum_found = getInstanceAttr("enum", enums);

    if (!enum_found)
    {
        return enumMap;
    }

    vector<string> enumValues;
    Algorithm::split(enumValues, enums, Algorithm::is_any_of(","));

    // This function is permissive to errors in the format of specific enum pairs, to return even partial enum if
    // possible.
    // TODO: add to AdbParse level warning for all those cases in addition to continuing (1)
    for (size_t i = 0; i < enumValues.size(); i++)
    {
        vector<string> pair;
        string trimedEnumValues = enumValues[i];
        Algorithm::trim(trimedEnumValues);
        Algorithm::split(pair, trimedEnumValues, Algorithm::is_any_of("="));
        if (pair.size() != 2)
        {
            continue;
            // (1)
            // throw AdbException("Can't parse enum: " + enums);
        }

        if (pair[0].empty())
        {
            continue;
            // (1)
            // throw AdbException("Can't parse enum: " + enums + ", " + enumValues[i] + ", empty key");
        }
        char* end;
        uint64_t intVal = strtoul(pair[1].c_str(), &end, 0);
        if (*end != '\0')
        {
            continue;
            // (1)
            // throw AdbException(string("Can't evaluate enum (") + pair[0].c_str() + "): " + pair[1].c_str());
        }

        enumMap[pair[0]] = intVal;
    }

    return enumMap;
}

/**
 * Function: _AdbInstance_impl::getEnumValues
 **/
template<bool e, typename O>
vector<uint64_t> _AdbInstance_impl<e, O>::getEnumValues()
{
    vector<uint64_t> values;
    string enums;

    bool enum_found = getInstanceAttr("enum", enums);
    if (!enum_found)
    {
        return values;
    }

    vector<string> enumValues;
    Algorithm::split(enumValues, enums, Algorithm::is_any_of(","));

    for (size_t i = 0; i < enumValues.size(); i++)
    {
        vector<string> pair;
        string trimedEnumValues = enumValues[i];
        Algorithm::trim(trimedEnumValues);
        Algorithm::split(pair, trimedEnumValues, Algorithm::is_any_of("="));
        if (pair.size() != 2)
        {
            continue;
        }

        char* end;
        uint64_t intVal = strtoul(pair[1].c_str(), &end, 0);
        if (*end != '\0')
        {
            continue;
        }

        values.push_back(intVal);
    }

    return values;
}

/**
 * Function: _AdbInstance_impl::getUnionSelectedNodeName
 **/
template<bool e, typename O>
_AdbInstance_impl<e, O>* _AdbInstance_impl<e, O>::getUnionSelectedNodeName(const uint64_t& selectorVal)
{
    if (!isUnion())
    {
        throw AdbException("This is not union node (%s), can't get selected node name", fullName().c_str());
    }

    if (!unionSelector)
    {
        throw AdbException("Can't find selector for union: " + get_field_name());
    }

    map<string, uint64_t> selectorValMap = unionSelector->getEnumMap();
    for (map<string, uint64_t>::iterator it = selectorValMap.begin(); it != selectorValMap.end(); it++)
    {
        if (it->second == selectorVal)
        {
            const string& selectorEnum = it->first;
            // search for the sub instance with the "selected_by" attribute == selectorEnum
            string sel_by;
            for (auto subItem : subItems)
            {
                if (subItem->getInstanceAttr("selected_by", sel_by) && sel_by == selectorEnum)
                {
                    return subItem;
                }
            }
            throw AdbException("Found selector value (" + selectorEnum + ") is defined for selector field (" +
                               unionSelector->get_field_name() +
                               ") but no appropriate subfield of this union was found");
        }
    }

    throw AdbException("Union selector field (" + unionSelector->get_field_name() +
                       ") doesn't define selector value (" + to_string(selectorVal) + ")");
}

/**
 * Function: _AdbInstance_impl::getUnionSelectedNodeName
 **/
template<bool e, typename O>
_AdbInstance_impl<e, O>* _AdbInstance_impl<e, O>::getUnionSelectedNodeName(const string& selectorEnum)
{
    if (!isUnion())
    {
        throw AdbException("This is not union node (%s), can't get selected node name", fullName().c_str());
    }

    if (!unionSelector)
    {
        throw AdbException("Can't find selector for union: " + fullName());
    }

    string sel_by;
    for (auto subItem : subItems)
    {
        if (subItem->getInstanceAttr("selected_by", sel_by) && sel_by == selectorEnum)
        {
            return subItem;
        }
    }

    throw AdbException("Union selector field (" + unionSelector->get_field_name() +
                       ") doesn't define a selector value (" + selectorEnum + ")");
}

/**
 * Function: _AdbInstance_impl::isConditionalNode
 * Throws exception: AdbException
 **/
template<bool e, typename O>
bool _AdbInstance_impl<e, O>::isConditionalNode()
{
    if (isNode())
    {
        string is_conditional;
        bool found = getInstanceAttr("is_conditional", is_conditional);
        if (!found)
        {
            const auto& it = nodeDesc->attrs.find("is_conditional");
            if (it != nodeDesc->attrs.end())
            {
                is_conditional = it->second;
                found = true;
            }
        }
        return (found && is_conditional == "1");
    }
    return false;
}

/**
 * Function: _AdbInstance_impl::containsDynamicArray
 **/
template<bool e, typename O>
bool _AdbInstance_impl<e, O>::containsDynamicArray()
{
    if (!isNode() || subItems.empty())
    {
        return false;
    }

    _AdbInstance_impl<e, O>* last = nullptr;
    last = subItems.back();
    while (last)
    {
        if (last->fieldDesc->array_type >= AdbField_impl<O>::ArrayType::unlimited)
        {
            return true;
        }
        last = last->isNode() && last->subItems.size() > 0 ? last->subItems.back() : nullptr;
    }
    return false;
}

/**
 * Function: _AdbInstance_impl::isConditionValid
 * Throws exception: AdbException
 **/
template<bool e, typename O>
bool _AdbInstance_impl<e, O>::isConditionValid(map<string, string>* valuesMap)
{
    uint64_t res;
    AdbExpr expressionChecker;
    int status = -1;

    if (fieldDesc->condition.empty())
    {
        return true;
    }

    const char* exp = fieldDesc->condition.c_str();

    expressionChecker.setVars(valuesMap);
    try
    {
        status = expressionChecker.expr(&exp, &res);
    }
    catch (AdbException& er)
    {
        throw AdbException(string("AdbException: ") + er.what_s());
    }

    if (status < 0)
    {
        throw AdbException(string("Error evaluating expression \"") + fieldDesc->condition.c_str() +
                           "\" : " + AdbExpr::statusStr(status));
    }

    return (status >= 0 && res != 0);
}

/**
 * Function: _AdbInstance_impl::getLeafFields
 **/
template<bool e, typename O>
vector<_AdbInstance_impl<e, O>*> _AdbInstance_impl<e, O>::getLeafFields()
{
    vector<_AdbInstance_impl<e, O>*> fields;

    for (size_t i = 0; i < subItems.size(); i++)
    {
        if (subItems[i]->isNode())
        {
            vector<_AdbInstance_impl<e, O>*> subFields = subItems[i]->getLeafFields();
            fields.insert(fields.end(), subFields.begin(), subFields.end());
        }
        else
        {
            fields.push_back(subItems[i]);
        }
    }

    return fields;
}

// TODO(#5385215): the delegation to getLeafFields() is removed with getLeafFields(); the walk then expands the arrays
// into element references itself
template<bool e, typename O>
vector<typename _AdbInstance_impl<e, O>::Ref> _AdbInstance_impl<e, O>::leaf_items()
{
    vector<Ref> leaves;
    for (_AdbInstance_impl<e, O>* leaf : getLeafFields())
    {
        leaves.emplace_back(leaf);
    }
    return leaves;
}

/**
 * Function: _AdbInstance_impl::pushBuf
 **/
template<bool e, typename O>
void _AdbInstance_impl<e, O>::pushBuf(uint8_t* buf, uint64_t value)
{
    push_to_buf(buf, offset, get_size(), value);
}

/**
 * Function: _AdbInstance_impl::pushBuf
 **/
template<bool e, typename O>
void _AdbInstance_impl<e, O>::pushBufLE(uint8_t* buf, uint64_t value)
{
    push_to_buf_le(buf, offset, get_size(), value);
}

/**
 * Function: _AdbInstance_impl::popBuf
 **/
template<bool e, typename O>
uint64_t _AdbInstance_impl<e, O>::popBuf(uint8_t* buf)
{
    return pop_from_buf(buf, offset, get_size());
}

/**
 * Function: _AdbInstance_impl::popBufLE
 **/
template<bool e, typename O>
uint64_t _AdbInstance_impl<e, O>::popBufLE(uint8_t* buf)
{
    bool wa = get_size() != 32 && isPartOfArray();
    return pop_from_buf_le(buf, offset, get_size(), wa);
}

/**
 * Function: _AdbInstance_impl::print
 **/
template<bool e, typename O>
void _AdbInstance_impl<e, O>::print(int indent)
{
    string indentStr = indentString(indent);
    auto offset_32 = static_cast<uint32_t>(offset);
    auto size_32 = static_cast<uint32_t>(get_size());

    printf("%sfullName: %s, offset: 0x%x.%d, size: 0x%x.%d, isNode:%d, isUnion:%d\n", indentStr.c_str(),
           fullName().c_str(), (offset_32 >> 5) << 2, offset_32 % 32, (size_32 >> 5) << 2, size_32 % 32, isNode(),
           isUnion());

    if (isNode())
    {
        for (size_t i = 0; i < subItems.size(); i++)
            subItems[i]->print(indent + 1);
    }
}

template<bool e, typename O>
_AdbInstance_impl<e, O>::LayoutPartitionProps::LayoutPartitionProps(PartitionTree* tree) : partition_tree(tree)
{
}

namespace
{
// TODO(#5385215): RefTraversal and trvrs_call_with_ref are removed with the AdbInstance* callback overload of
// traverse_layout()
template<bool eval_expr, typename T_OFFSET>
struct RefTraversal
{
    bool (*func)(const string&, uint64_t, uint64_t, const _LayoutItemRef_impl<eval_expr, T_OFFSET>&, void*);
    void* context;
};

template<bool eval_expr, typename T_OFFSET>
bool trvrs_call_with_ref(const string& path,
                         uint64_t offset,
                         uint64_t value,
                         _AdbInstance_impl<eval_expr, T_OFFSET>* instance,
                         void* context)
{
    auto* traversal = static_cast<RefTraversal<eval_expr, T_OFFSET>*>(context);
    return traversal->func(path, offset, value,
                           _LayoutItemRef_impl<eval_expr, T_OFFSET>(instance, static_cast<T_OFFSET>(offset)),
                           traversal->context);
}

template<bool eval_expr, typename T_OFFSET>
uint64_t trvrs_calc_cond_num_elements(_AdbInstance_impl<eval_expr, T_OFFSET>* instance,
                                      T_OFFSET offset_shift,
                                      const uint8_t* buffer,
                                      uint32_t buffer_size,
                                      bool evaluate_conditions,
                                      bool allow_multiple_exceptions)
{
    uint64_t num_elements = 1;
    auto* array_size_condition = instance->getArraySizeCondition();
    if (array_size_condition)
    {
        if (evaluate_conditions)
        {
            try
            {
                num_elements = array_size_condition->evaluate(const_cast<uint8_t*>(buffer), offset_shift);
            }
            catch (const AdbException& e)
            {
                num_elements = 1;
                string message = "Field " + instance->get_field_name() +
                                 " with array size condition, evaluation failed, treating as regular node and "
                                 "processing all children\n" +
                                 e.what();
                ExceptionHolder::handle_exception(allow_multiple_exceptions, message, ExceptionHolder::WARN_EXCEPTION,
                                                  "", -1, false);
            }
        }
        else if (buffer_size > 0)
        {
            T_OFFSET current_bit_offset = instance->offset + offset_shift;
            T_OFFSET current_byte_offset = current_bit_offset / 8;
            T_OFFSET remaining_bytes = (buffer_size > current_byte_offset) ? (buffer_size - current_byte_offset) : 0;
            T_OFFSET remaining_bits = remaining_bytes * 8;
            T_OFFSET element_size_bits = instance->get_size();

            if (element_size_bits > 0 && remaining_bits >= element_size_bits)
            {
                num_elements = remaining_bits / element_size_bits;
            }
            else
            {
                num_elements = 0;
            }
        }
    }
    return num_elements;
}

template<bool eval_expr, typename T_OFFSET>
string trvrs_get_element_array_suffix(uint64_t i, _AdbInstance_impl<eval_expr, T_OFFSET>* instance, bool full_path)
{
    string array_index = "";
    string array_suffix = "";
    uint32_t low_bound = instance->fieldDesc ? instance->fieldDesc->lowBound : 0;

    if (instance->fieldDesc && instance->fieldDesc->array_type == AdbField_impl<T_OFFSET>::ArrayType::dynamic)
    {
        array_index = to_string(i + low_bound);
    }
    else if (instance->fieldDesc && instance->fieldDesc->array_type >= AdbField_impl<T_OFFSET>::ArrayType::definite &&
             instance->fieldDesc->array_type < AdbField_impl<T_OFFSET>::ArrayType::dynamic)
    {
        array_index = to_string(instance->arrIdx + low_bound);
    }
    if (!array_index.empty())
    {
        array_suffix =
          full_path || !instance->isNode() || (instance->fieldDesc && instance->fieldDesc->subNode == "uint64") ?
            "[" + array_index + "]" :
            "_" + array_index;
    }
    return array_suffix;
}

template<bool eval_expr, typename T_OFFSET>
void trvrs_handle_enums(_AdbInstance_impl<eval_expr, T_OFFSET>* instance,
                        const string& element_path,
                        T_OFFSET element_offset_shift,
                        const uint8_t* buffer,
                        bool (*func)(const string&, uint64_t, uint64_t, _AdbInstance_impl<eval_expr, T_OFFSET>*, void*),
                        void* context)
{
    T_OFFSET field_offset = instance->offset + element_offset_shift;
    uint64_t enum_value =
      pop_from_buf(buffer, static_cast<uint32_t>(field_offset), static_cast<uint32_t>(instance->get_size()));

    string enum_string;
    if (instance->intToEnum(enum_value, enum_string))
    {
        func(element_path, field_offset, enum_value, instance, context);
    }
    else
    {
        func(element_path, field_offset, enum_value, instance, context);
    }
}

template<bool eval_expr, typename T_OFFSET>
_AdbInstance_impl<eval_expr, T_OFFSET>* trvrs_get_selected_node(_AdbInstance_impl<eval_expr, T_OFFSET>* instance,
                                                                T_OFFSET element_offset_shift,
                                                                const uint8_t* buffer)
{
    u_int32_t selectorValue =
      pop_from_buf(buffer, static_cast<uint32_t>(instance->unionSelector->offset + element_offset_shift),
                   static_cast<uint32_t>(instance->unionSelector->get_size()));

    return instance->getUnionSelectedNodeName(selectorValue);
}
} // namespace

/**
 * Function: _AdbInstance_impl::traverse_layout
 **/
template<bool eval_expr, typename T_OFFSET>
void _AdbInstance_impl<eval_expr, T_OFFSET>::traverse_layout(
  const string& path,
  T_OFFSET offset_shift,
  const uint8_t* buffer,
  uint32_t buffer_size,
  bool (*func)(const string&, uint64_t, uint64_t, _AdbInstance_impl<eval_expr, T_OFFSET>*, void*),
  void* context,
  bool evaluate_conditions,
  bool handle_enums,
  bool full_path,
  bool allow_multiple_exceptions)
{
    string suffix = "";
    bool stop = false;
    traverse_layout(path, offset_shift, buffer, buffer_size, func, context, suffix, stop, evaluate_conditions,
                    handle_enums, full_path, allow_multiple_exceptions);
}

template<bool eval_expr, typename T_OFFSET>
void _AdbInstance_impl<eval_expr, T_OFFSET>::traverse_layout(
  const string& path,
  T_OFFSET offset_shift,
  const uint8_t* buffer,
  uint32_t buffer_size,
  bool (*func)(const string&, uint64_t, uint64_t, const Ref&, void*),
  void* context,
  bool evaluate_conditions,
  bool handle_enums,
  bool full_path,
  bool allow_multiple_exceptions)
{
    if (!func)
    {
        return;
    }
    // TODO(#5385215): calls the recursion directly once the AdbInstance* callback overload is removed
    RefTraversal<eval_expr, T_OFFSET> traversal{func, context};
    traverse_layout(path, offset_shift, buffer, buffer_size, trvrs_call_with_ref<eval_expr, T_OFFSET>, &traversal,
                    evaluate_conditions, handle_enums, full_path, allow_multiple_exceptions);
}

template<bool eval_expr, typename T_OFFSET>
void _AdbInstance_impl<eval_expr, T_OFFSET>::traverse_layout(
  const string& path,
  T_OFFSET offset_shift,
  const uint8_t* buffer,
  uint32_t buffer_size,
  bool (*func)(const string&, uint64_t, uint64_t, _AdbInstance_impl<eval_expr, T_OFFSET>*, void*),
  void* context,
  string suffix,
  bool& stop,
  bool evaluate_conditions,
  bool handle_enums,
  bool full_path,
  bool allow_multiple_exceptions)
{
    string error_message;

    if (stop || !func)
    {
        return;
    }

    evaluate_conditions = evaluate_conditions && buffer && buffer_size > 0;
    handle_enums = handle_enums && buffer && buffer_size > 0;

    auto* condition = this->getCondition();
    if (evaluate_conditions && condition && !condition->get_condition().empty())
    {
        try
        {
            uint64_t condition_result = condition->evaluate(const_cast<uint8_t*>(buffer), offset_shift);
            if (condition_result == 0)
            {
                return;
            }
        }
        catch (const AdbException& e)
        {
            error_message = "Field " + this->get_field_name() +
                            " with condition, evaluation failed, treating as regular node and processing all "
                            "children\n" +
                            e.what();
            ExceptionHolder::handle_exception(allow_multiple_exceptions, error_message, ExceptionHolder::WARN_EXCEPTION,
                                              "", -1, false);
        }
    }

    uint64_t num_elements = trvrs_calc_cond_num_elements(this, offset_shift, buffer, buffer_size, evaluate_conditions,
                                                         allow_multiple_exceptions);

    string previous_suffix = suffix;
    for (uint64_t i = 0; i < num_elements; i++)
    {
        if (stop)
        {
            return;
        }

        string path_suffix = trvrs_get_element_array_suffix(i, this, full_path);
        string element_path = full_path ? path + path_suffix : path;
        if (!full_path && !path_suffix.empty())
        {
            suffix = this->isNode() ? previous_suffix + path_suffix : path_suffix;
        }

        string sep = element_path.empty() ? "" : ".";
        T_OFFSET element_offset_shift = offset_shift + (this->get_size() * i);

        if (handle_enums && this->isEnumExists())
        {
            trvrs_handle_enums(this, element_path, element_offset_shift, buffer, func, context);
        }
        else if (this->isNode() && !this->subItems.empty())
        {
            if (evaluate_conditions && this->isUnion() && this->unionSelector)
            {
                _AdbInstance_impl<eval_expr, T_OFFSET>* selectedNode = nullptr;
                try
                {
                    selectedNode = trvrs_get_selected_node(this, element_offset_shift, buffer);
                }
                catch (const AdbException& e)
                {
                    error_message = "Field " + this->get_field_name() +
                                    " with union selector failed treating as regular node and processing all "
                                    "children\n" +
                                    e.what();
                    ExceptionHolder::handle_exception(allow_multiple_exceptions, error_message,
                                                      ExceptionHolder::WARN_EXCEPTION, "", -1, false);
                    for (auto sub_item : this->subItems)
                    {
                        if (stop)
                        {
                            return;
                        }
                        string sub_item_path =
                          full_path ? element_path + sep + sub_item->fieldDesc->name : sub_item->fieldDesc->name;
                        sub_item->traverse_layout(sub_item_path, element_offset_shift, buffer, buffer_size, func,
                                                  context, suffix, stop, evaluate_conditions, handle_enums, full_path,
                                                  allow_multiple_exceptions);
                    }
                    return;
                }
                string selected_node_path =
                  full_path ? element_path + sep + selectedNode->fieldDesc->name : selectedNode->fieldDesc->name;
                selectedNode->traverse_layout(selected_node_path, element_offset_shift, buffer, buffer_size, func,
                                              context, suffix, stop, evaluate_conditions, handle_enums, full_path,
                                              allow_multiple_exceptions);
            }
            else
            {
                for (auto sub_item : this->subItems)
                {
                    if (stop)
                    {
                        return;
                    }
                    string sub_item_path =
                      full_path ? element_path + sep + sub_item->fieldDesc->name : sub_item->fieldDesc->name;
                    sub_item->traverse_layout(sub_item_path, element_offset_shift, buffer, buffer_size, func, context,
                                              suffix, stop, evaluate_conditions, handle_enums, full_path,
                                              allow_multiple_exceptions);
                }
            }
        }
        else if (this->isLeaf())
        {
            T_OFFSET field_offset = this->offset + element_offset_shift;
            uint64_t value = 0;
            if (buffer)
            {
                if (buffer_size >= (field_offset + this->get_size()) / 8)
                {
                    value = pop_from_buf(buffer, static_cast<uint32_t>(field_offset),
                                         static_cast<uint32_t>(this->get_size()));
                }
                else
                {
                    error_message = "On layout traversal, trying to evaluate field, " + this->get_field_name() +
                                    ", with offset, " + to_string(field_offset) + ",overflowing the buffer size, " +
                                    to_string(buffer_size) + "\n";
                    ExceptionHolder::handle_exception(allow_multiple_exceptions, error_message,
                                                      ExceptionHolder::ERROR_EXCEPTION);
                }
            }
            if (!full_path)
            {
                bool is_uint64 =
                  this->parent && this->parent->fieldDesc && this->parent->fieldDesc->subNode == "uint64";
                if (is_uint64)
                {
                    element_path = this->parent->fieldDesc->name + suffix + "_" + element_path;
                }
                else if (!suffix.empty())
                {
                    element_path += suffix;
                }
            }
            stop = func(element_path, field_offset, value, this, context);
        }
    }
}

/*************************** _LayoutItemRef_impl ***************************/

template<bool e, typename T_OFFSET>
_LayoutItemRef_impl<e, T_OFFSET>::_LayoutItemRef_impl(AdbInstance* item) : _item(item), _offset(item ? item->offset : 0)
{
}

template<bool e, typename T_OFFSET>
_LayoutItemRef_impl<e, T_OFFSET>::_LayoutItemRef_impl(AdbInstance* item, T_OFFSET offset) : _item(item), _offset(offset)
{
}

template<bool e, typename T_OFFSET>
_LayoutItemRef_impl<e, T_OFFSET>::operator bool() const
{
    return _item != nullptr;
}

template<bool e, typename T_OFFSET>
bool _LayoutItemRef_impl<e, T_OFFSET>::operator==(const _LayoutItemRef_impl& other) const
{
    return _item == other._item && _offset == other._offset;
}

template<bool e, typename T_OFFSET>
bool _LayoutItemRef_impl<e, T_OFFSET>::operator!=(const _LayoutItemRef_impl& other) const
{
    return !(*this == other);
}

template<bool e, typename T_OFFSET>
_AdbInstance_impl<e, T_OFFSET>* _LayoutItemRef_impl<e, T_OFFSET>::get_item() const
{
    return _item;
}

template<bool e, typename T_OFFSET>
_AdbInstance_impl<e, T_OFFSET>* _LayoutItemRef_impl<e, T_OFFSET>::operator->() const
{
    return _item;
}

template<bool e, typename T_OFFSET>
T_OFFSET _LayoutItemRef_impl<e, T_OFFSET>::get_offset() const
{
    return _offset;
}

template<bool e, typename T_OFFSET>
const string& _LayoutItemRef_impl<e, T_OFFSET>::get_field_name() const
{
    return _item->get_field_name();
}

template<bool e, typename T_OFFSET>
string _LayoutItemRef_impl<e, T_OFFSET>::fullName(size_t skipLevel) const
{
    return _item->fullName(skipLevel);
}

template<bool e, typename T_OFFSET>
uint32_t _LayoutItemRef_impl<e, T_OFFSET>::arrIdx() const
{
    return _item->arrIdx;
}

template<bool e, typename T_OFFSET>
bool _LayoutItemRef_impl<e, T_OFFSET>::is_valid_array_index() const
{
    return _item->is_valid_array_index();
}

template<bool e, typename T_OFFSET>
bool _LayoutItemRef_impl<e, T_OFFSET>::is_semaphore() const
{
    return _item->is_semaphore();
}

template<bool e, typename T_OFFSET>
bool _LayoutItemRef_impl<e, T_OFFSET>::is_ro() const
{
    return _item->is_ro();
}

template<bool e, typename T_OFFSET>
bool _LayoutItemRef_impl<e, T_OFFSET>::is_wo() const
{
    return _item->is_wo();
}

template<bool e, typename T_OFFSET>
bool _LayoutItemRef_impl<e, T_OFFSET>::is_index() const
{
    return _item->is_index();
}

template<bool e, typename T_OFFSET>
bool _LayoutItemRef_impl<e, T_OFFSET>::is_op() const
{
    return _item->is_op();
}

template<bool e, typename T_OFFSET>
T_OFFSET _LayoutItemRef_impl<e, T_OFFSET>::dwordAddr(uint8_t alignment) const
{
    return (_offset / alignment) << 2;
}

template<bool e, typename T_OFFSET>
uint32_t _LayoutItemRef_impl<e, T_OFFSET>::startBit(uint8_t alignment) const
{
    return _offset % alignment;
}

template<bool e, typename T_OFFSET>
void _LayoutItemRef_impl<e, T_OFFSET>::pushBuf(uint8_t* buf, uint64_t value) const
{
    push_to_buf(buf, static_cast<uint32_t>(_offset), static_cast<uint32_t>(_item->get_size()), value);
}

template<bool e, typename T_OFFSET>
void _LayoutItemRef_impl<e, T_OFFSET>::pushBufLE(uint8_t* buf, uint64_t value) const
{
    push_to_buf_le(buf, static_cast<uint32_t>(_offset), static_cast<uint32_t>(_item->get_size()), value);
}

template<bool e, typename T_OFFSET>
uint64_t _LayoutItemRef_impl<e, T_OFFSET>::popBuf(const uint8_t* buf) const
{
    return pop_from_buf(buf, static_cast<uint32_t>(_offset), static_cast<uint32_t>(_item->get_size()));
}

template<bool e, typename T_OFFSET>
uint64_t _LayoutItemRef_impl<e, T_OFFSET>::popBufLE(const uint8_t* buf) const
{
    bool small_entry_array = _item->get_size() != 32 && _item->isPartOfArray();
    return pop_from_buf_le(buf, static_cast<uint32_t>(_offset), static_cast<uint32_t>(_item->get_size()),
                           small_entry_array);
}

template<bool e, typename T_OFFSET>
string _LayoutItemRef_impl<e, T_OFFSET>::getInstanceAttr(const string& attrName) const
{
    return _item->getInstanceAttr(attrName);
}

template<bool e, typename T_OFFSET>
bool _LayoutItemRef_impl<e, T_OFFSET>::getInstanceAttr(const string& attrName, string& value) const
{
    return _item->getInstanceAttr(attrName, value);
}

// TODO(#5385215): stores an override for this element on the shared item once a static array becomes one item
template<bool e, typename T_OFFSET>
void _LayoutItemRef_impl<e, T_OFFSET>::setInstanceAttr(const string& attrName, const string& attrValue) const
{
    _item->setInstanceAttr(attrName, attrValue);
}

template<bool e, typename T_OFFSET>
_LayoutItemRef_impl<e, T_OFFSET> _LayoutItemRef_impl<e, T_OFFSET>::parent() const
{
    AdbInstance* parent_item = _item->parent;
    if (!parent_item)
    {
        return _LayoutItemRef_impl();
    }
    // TODO(#5385215): the dynamic array case is removed when a static array becomes one item; the parent's offset then
    // comes from the index path
    bool shifted_by_own_array = _item->fieldDesc && _item->fieldDesc->isDynamicArr();
    return shifted_by_own_array ? _LayoutItemRef_impl(parent_item) : shifted(parent_item);
}

template<bool e, typename T_OFFSET>
vector<_LayoutItemRef_impl<e, T_OFFSET>> _LayoutItemRef_impl<e, T_OFFSET>::sub_items() const
{
    vector<_LayoutItemRef_impl> items;
    items.reserve(_item->subItems.size());
    for (AdbInstance* sub_item : _item->subItems)
    {
        items.push_back(shifted(sub_item));
    }
    return items;
}

// TODO(#5385215): the delegation to getLeafFields() is removed with getLeafFields(), as in AdbInstance::leaf_items()
template<bool e, typename T_OFFSET>
vector<_LayoutItemRef_impl<e, T_OFFSET>> _LayoutItemRef_impl<e, T_OFFSET>::leaf_items() const
{
    vector<_LayoutItemRef_impl> leaves;
    for (AdbInstance* leaf : _item->getLeafFields())
    {
        leaves.push_back(shifted(leaf));
    }
    return leaves;
}

template<bool e, typename T_OFFSET>
_LayoutItemRef_impl<e, T_OFFSET> _LayoutItemRef_impl<e, T_OFFSET>::child_by_path(const string& path,
                                                                                 bool isCaseSensitive) const
{
    AdbInstance* found = _item->getChildByPath(path, isCaseSensitive);
    return found ? shifted(found) : _LayoutItemRef_impl();
}

// TODO(#5385215): the delegation to findChild() is removed with findChild(), as in AdbInstance::find_children()
template<bool e, typename T_OFFSET>
vector<_LayoutItemRef_impl<e, T_OFFSET>>
  _LayoutItemRef_impl<e, T_OFFSET>::find_children(const string& name, bool isCaseSensitive, bool by_inst_name) const
{
    vector<_LayoutItemRef_impl> found;
    for (AdbInstance* child : _item->findChild(name, isCaseSensitive, by_inst_name))
    {
        found.push_back(shifted(child));
    }
    return found;
}

template<bool e, typename T_OFFSET>
_LayoutItemRef_impl<e, T_OFFSET> _LayoutItemRef_impl<e, T_OFFSET>::union_selected(const uint64_t& selectorVal) const
{
    return shifted(_item->getUnionSelectedNodeName(selectorVal));
}

template<bool e, typename T_OFFSET>
_LayoutItemRef_impl<e, T_OFFSET> _LayoutItemRef_impl<e, T_OFFSET>::union_selected(const string& selectorEnum) const
{
    return shifted(_item->getUnionSelectedNodeName(selectorEnum));
}

template<bool e, typename T_OFFSET>
_LayoutItemRef_impl<e, T_OFFSET> _LayoutItemRef_impl<e, T_OFFSET>::shifted(AdbInstance* item) const
{
    return _LayoutItemRef_impl(item, item->offset + (_offset - _item->offset));
}

template class _LayoutItemRef_impl<false, uint32_t>;
template class _LayoutItemRef_impl<true, uint32_t>;
template class _LayoutItemRef_impl<false, uint64_t>;
template class _LayoutItemRef_impl<true, uint64_t>;

template class _AdbInstance_impl<false, uint32_t>;
template class _AdbInstance_impl<true, uint32_t>;

template class _AdbInstance_impl<false, uint64_t>;
template class _AdbInstance_impl<true, uint64_t>;

// Explicit instantiations for member template methods - only for valid enable_if combinations
template typename enable_if<true, _AdbCondition_impl<uint32_t>*>::type
  _AdbInstance_impl<true, uint32_t>::getCondition<true>();
template typename enable_if<true, _AdbCondition_impl<uint64_t>*>::type
  _AdbInstance_impl<true, uint64_t>::getCondition<true>();

template typename enable_if<!false, _AdbCondition_impl<uint32_t>*>::type
  _AdbInstance_impl<false, uint32_t>::getCondition<false>();
template typename enable_if<!false, _AdbCondition_impl<uint64_t>*>::type
  _AdbInstance_impl<false, uint64_t>::getCondition<false>();

template typename enable_if<true, _AdbCondition_impl<uint32_t>*>::type
  _AdbInstance_impl<true, uint32_t>::getArraySizeCondition<true>();
template typename enable_if<true, _AdbCondition_impl<uint64_t>*>::type
  _AdbInstance_impl<true, uint64_t>::getArraySizeCondition<true>();

template typename enable_if<!false, _AdbCondition_impl<uint32_t>*>::type
  _AdbInstance_impl<false, uint32_t>::getArraySizeCondition<false>();
template typename enable_if<!false, _AdbCondition_impl<uint64_t>*>::type
  _AdbInstance_impl<false, uint64_t>::getArraySizeCondition<false>();

LayoutItemAttrsMap::LayoutItemAttrsMap(AttrsMap& field_desc_attrs) : _field_desc_attrs(field_desc_attrs) {}

LayoutItemAttrsMap& LayoutItemAttrsMap::operator=(const LayoutItemAttrsMap& other)
{
    _layout_specific_attrs = other._layout_specific_attrs;
    _field_desc_attrs = other._layout_specific_attrs;

    return *this;
}

LayoutItemAttrsMap::iterator LayoutItemAttrsMap::find(const string& key)
{
    auto attr_it = _layout_specific_attrs.find(key);
    bool past_layout_specific = attr_it == _layout_specific_attrs.end();
    if (past_layout_specific)
    {
        attr_it = _field_desc_attrs.find(key);
    }
    return iterator(*this, attr_it, past_layout_specific);
}

bool LayoutItemAttrsMap::contains(const string& key)
{
    return find(key) != end();
}

string& LayoutItemAttrsMap::operator[](const string& key)
{
    auto attr_value_it = _layout_specific_attrs.find(key);
    if (attr_value_it == _layout_specific_attrs.end())
    {
        attr_value_it = _field_desc_attrs.find(key);
        if (attr_value_it != _field_desc_attrs.end())
        {
            _overriden.insert(key);
            return _layout_specific_attrs[key] = attr_value_it->second;
        }
    }
    return _layout_specific_attrs[key];
}

LayoutItemAttrsMap::iterator LayoutItemAttrsMap::begin()
{
    return iterator(*this, _layout_specific_attrs.begin(),
                    _layout_specific_attrs.begin() == _layout_specific_attrs.end());
}

LayoutItemAttrsMap::iterator& LayoutItemAttrsMap::end() // TODO: implement static end
{
    return _end;
}

LayoutItemAttrsMap::iterator::iterator(LayoutItemAttrsMap& container,
                                       AttrsMap::iterator current,
                                       bool past_layout_specific) :
    _container(&container),
    _current{current != container._layout_specific_attrs.end() ? current : container._field_desc_attrs.begin()},
    _layout_specific_end{past_layout_specific}
{
}

LayoutItemAttrsMap::iterator::reference LayoutItemAttrsMap::iterator::operator*() const
{
    return *_current;
}

LayoutItemAttrsMap::iterator::pointer LayoutItemAttrsMap::iterator::operator->()
{
    return &(*_current);
}

void LayoutItemAttrsMap::iterator::advance_internal()
{
    ++_current;
    if (!_layout_specific_end && _current == _container->_layout_specific_attrs.end())
    {
        _layout_specific_end = true;
        _current = _container->_field_desc_attrs.begin();
    }
    if (_layout_specific_end)
    {
        while (_current != _container->_field_desc_attrs.end() && _container->_overriden.count(_current->first))
        {
            ++_current;
        }
    }
}

void LayoutItemAttrsMap::iterator::regress_internal()
{
    if (_layout_specific_end && _current == _container->_field_desc_attrs.begin())
    {
        _layout_specific_end = false;
        _current = _container->_layout_specific_attrs.end();
    }
    --_current;

    if (_layout_specific_end)
    {
        while (_container->_overriden.count(_current->first))
        {
            if (_current != _container->_field_desc_attrs.begin())
            {
                --_current;
            }
            else
            {
                _layout_specific_end = false;
                _current = _container->_layout_specific_attrs.end();
                --_current;
                break;
            }
        }
    }
}

LayoutItemAttrsMap::iterator& LayoutItemAttrsMap::iterator::operator++()
{
    advance_internal();
    return *this;
}

LayoutItemAttrsMap::iterator LayoutItemAttrsMap::iterator::operator++(int)
{
    iterator tmp = *this; // TODO: make sure that the copy ctor is sufficient for this
    advance_internal();
    return tmp;
}

LayoutItemAttrsMap::iterator& LayoutItemAttrsMap::iterator::operator--()
{
    regress_internal();
    return *this;
}

LayoutItemAttrsMap::iterator LayoutItemAttrsMap::iterator::operator--(int)
{
    iterator tmp = *this; // TODO: make sure that the copy ctor is sufficient for this
    regress_internal();
    return tmp;
}

bool LayoutItemAttrsMap::iterator::operator==(const iterator& rhs) const
{
    return _current == rhs._current;
}

bool LayoutItemAttrsMap::iterator::operator!=(const iterator& rhs) const
{
    return _current != rhs._current;
}
