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

/*************************** _AdbLayoutTree_impl ***************************/
/**
 * Function: _AdbLayoutTree_impl::_AdbLayoutTree_impl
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
_AdbLayoutTree_impl<e, T_OFFSET>::_AdbLayoutTree_impl(AdbField* i_fieldDesc,
                                                      AdbNode* i_nodeDesc,
                                                      _AdbLayoutTree_impl<e, T_OFFSET>* i_parent,
                                                      map<string, string> vars,
                                                      unsigned char adabe_version,
                                                      bool optimize_time,
                                                      bool stop_on_partition,
                                                      PartitionTree* next_partition_tree,
                                                      bool path_array_wildcards) :
    fieldDesc(i_fieldDesc), nodeDesc(i_nodeDesc), parent(i_parent), offset(calcArrOffset())
{
    _array_depth = (parent ? parent->_array_depth : 0) + (is_array_level() ? 1 : 0);
    if (parent && (parent->_layout_flags & VALIDITY_RULE_ON_PATH))
    {
        _layout_flags |= VALIDITY_RULE_ON_PATH;
    }
    if (path_array_wildcards)
    {
        _layout_flags |= FIRST_ELEMENT_ONLY;
    }
    if (is_array_level())
    {
        AttrsMap::const_iterator first_index = fieldDesc->attrs.find("valid_first_index");
        AttrsMap::const_iterator stride = fieldDesc->attrs.find("valid_stride");
        if (first_index != fieldDesc->attrs.end() && stride != fieldDesc->attrs.end() && !first_index->second.empty() &&
            !stride->second.empty())
        {
            _layout_flags |= HAS_VALIDITY_RULE | VALIDITY_RULE_ON_PATH;
        }
    }

    // Re-initializations due to packing efficiency
    if (optimize_time)
    {
        string suffix;
        if (fieldDesc->isArray())
        {
            suffix = path_array_wildcards ? string("[*]") : "[" + to_string(fieldDesc->lowBound) + "]";
        }
        const string& parent_path = parent ? parent->stored_full_path() : EMPTY_NAME;
        _extras = std::unique_ptr<InstanceExtras>(new InstanceExtras());
        string& path = _extras->full_path;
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
// _AdbLayoutTree_impl<eval_expr, O>::initInstOps()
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
// _AdbLayoutTree_impl<eval_expr, O>::initInstOps()
// {
//     return;
// }

template<bool e, typename T_OFFSET>
T_OFFSET _AdbLayoutTree_impl<e, T_OFFSET>::calcArrOffset(uint8_t align)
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
    return array_element_offset(parent_offset, 0, align);
}

template<bool e, typename T_OFFSET>
void _AdbLayoutTree_impl<e, T_OFFSET>::set_big_endian_arr(bool big_endian_arr)
{
    _big_endian_arr = big_endian_arr;
}

template<bool e, typename T_OFFSET>
T_OFFSET _AdbLayoutTree_impl<e, T_OFFSET>::element_offset(uint32_t index) const
{
    if (fieldDesc->array_type < AdbField::ArrayType::unlimited && index >= fieldDesc->arrayLen())
    {
        throw AdbException("No element offset for index " + to_string(index) + " of field " + fieldDesc->name);
    }
    return element_offset_in(parent ? parent->offset : 0, index);
}

template<bool e, typename T_OFFSET>
bool _AdbLayoutTree_impl<e, T_OFFSET>::is_array_level() const
{
    return parent && fieldDesc && fieldDesc->isArray();
}

template<bool e, typename T_OFFSET>
bool _AdbLayoutTree_impl<e, T_OFFSET>::is_static_array() const
{
    return is_array_level() && fieldDesc->array_type < AdbField::ArrayType::unlimited;
}

template<bool e, typename T_OFFSET>
uint32_t _AdbLayoutTree_impl<e, T_OFFSET>::static_length() const
{
    return is_static_array() && !(_layout_flags & FIRST_ELEMENT_ONLY) ? fieldDesc->arrayLen() : 1;
}

template<bool e, typename T_OFFSET>
T_OFFSET _AdbLayoutTree_impl<e, T_OFFSET>::element_offset_in(T_OFFSET parent_offset, uint32_t index) const
{
    T_OFFSET parent_stored = parent ? parent->offset : 0;
    if (is_static_array())
    {
        return offset + array_element_offset(parent_offset, index, 32) - array_element_offset(parent_stored, 0, 32);
    }
    return offset + (parent_offset - parent_stored) + get_size() * index;
}

template<bool e, typename T_OFFSET>
T_OFFSET _AdbLayoutTree_impl<e, T_OFFSET>::offset_at(const LayoutIndexPath& indices) const
{
    if (!parent)
    {
        return offset;
    }
    uint32_t level = _array_depth - 1;
    uint32_t index = is_array_level() && level < indices.size() ? indices[level] : 0;
    return element_offset_in(parent->offset_at(indices), index);
}

template<bool e, typename T_OFFSET>
T_OFFSET
  _AdbLayoutTree_impl<e, T_OFFSET>::array_element_offset(T_OFFSET parent_offset, uint32_t index, uint8_t align) const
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
const string& _AdbLayoutTree_impl<e, O>::element_name(uint32_t index) const
{
    return fieldDesc->element_name(index);
}

template<bool e, typename O>
bool _AdbLayoutTree_impl<e, O>::is_valid_index(uint32_t index) const
{
    if (!fieldDesc)
    {
        return true;
    }
    AttrsMap::const_iterator first_index = fieldDesc->attrs.find("valid_first_index");
    AttrsMap::const_iterator stride_value = fieldDesc->attrs.find("valid_stride");
    if (first_index == fieldDesc->attrs.end() || stride_value == fieldDesc->attrs.end() ||
        first_index->second.empty() || stride_value->second.empty())
    {
        return true;
    }
    uint32_t fi = stoul(first_index->second);
    int stride = stoi(stride_value->second);
    if (stride <= 0)
    {
        return index == fi;
    }
    return index >= fi && (index - fi) % static_cast<uint32_t>(stride) == 0;
}

template<bool e, typename O>
bool _AdbLayoutTree_impl<e, O>::stop_on_partition() const
{
    return partition_props != nullptr;
}

template<bool eval_expr, typename O>
template<bool U>
typename enable_if<U>::type _AdbLayoutTree_impl<eval_expr, O>::eval_expressions(AttrsMap& parent_vars)
{
    try
    {
        // First add the special variables
        parent_vars["NAME"] = get_field_name();
        parent_vars["ARR_IDX"] = "0";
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
typename enable_if<!U>::type _AdbLayoutTree_impl<eval_expr, O>::eval_expressions(AttrsMap& parent_vars)
{
    (void)parent_vars;
    return;
}

template<bool e, typename O>
string _AdbLayoutTree_impl<e, O>::evalExpr(string expr, AttrsMap* vars)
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
 * Function: _AdbLayoutTree_impl::addPathSuffixForArraySupport
 **/
template<bool e, typename O>
string _AdbLayoutTree_impl<e, O>::addPathSuffixForArraySupport(string path)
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
 * Function: _AdbLayoutTree_impl::_AdbLayoutTree_impl
 **/
template<bool e, typename O>
_AdbLayoutTree_impl<e, O>::~_AdbLayoutTree_impl()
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
 * Function: _AdbLayoutTree_impl::get_field_name
 **/
template<bool e, typename O>
const string& _AdbLayoutTree_impl<e, O>::get_field_name() const
{
    const InstanceRareData* rare = find_rare_data();
    if (rare && rare->name_override)
    {
        return *rare->name_override;
    }
    // Only the root of an optimize_time layout gets here. A root's path is its name, so init_root_name
    // stores the name once, as the path, rather than also as an override.
    if (!parent && !stored_full_path().empty())
    {
        return _extras->full_path;
    }
    if (!parent || !fieldDesc)
    {
        return nodeDesc ? nodeDesc->name : EMPTY_NAME;
    }
    return fieldDesc->isArray() ? fieldDesc->element_name(0) : fieldDesc->name;
}

template<bool e, typename O>
void _AdbLayoutTree_impl<e, O>::set_field_name(const string& name)
{
    rare_data().name_override = std::unique_ptr<string>(new string(name));
}

template<bool e, typename O>
void _AdbLayoutTree_impl<e, O>::set_offset(O new_offset)
{
    offset = new_offset;
}

template<bool e, typename O>
void _AdbLayoutTree_impl<e, O>::init_root_name(const string& name, bool store_full_path)
{
    if (store_full_path)
    {
        extras().full_path = name;
    }
    else
    {
        set_field_name(name);
    }
}

template<bool e, typename O>
const string& _AdbLayoutTree_impl<e, O>::stored_full_path() const
{
    return _extras ? _extras->full_path : EMPTY_NAME;
}

template<bool e, typename O>
typename _AdbLayoutTree_impl<e, O>::InstanceExtras& _AdbLayoutTree_impl<e, O>::extras()
{
    if (!_extras)
    {
        _extras = std::unique_ptr<InstanceExtras>(new InstanceExtras());
    }
    return *_extras;
}

template<bool e, typename O>
typename _AdbLayoutTree_impl<e, O>::InstanceRareData& _AdbLayoutTree_impl<e, O>::rare_data()
{
    InstanceExtras& item_extras = extras();
    if (!item_extras.rare)
    {
        item_extras.rare = std::unique_ptr<InstanceRareData>(new InstanceRareData());
    }
    return *item_extras.rare;
}

template<bool e, typename O>
const typename _AdbLayoutTree_impl<e, O>::InstanceRareData* _AdbLayoutTree_impl<e, O>::find_rare_data() const
{
    return _extras ? _extras->rare.get() : nullptr;
}

template<bool e, typename O>
void _AdbLayoutTree_impl<e, O>::add_exclusion_rule(ExclusionRule rule)
{
    rare_data().exclusion_rules.push_back(std::move(rule));
    _layout_flags |= HAS_EXCLUSION_RULES;
}

template<bool e, typename O>
bool _AdbLayoutTree_impl<e, O>::is_excluded(const LayoutIndexPath& indices) const
{
    if (!(_layout_flags & HAS_EXCLUSION_RULES))
    {
        return false;
    }
    for (const ExclusionRule& rule : find_rare_data()->exclusion_rules)
    {
        bool applies = true;
        for (const pair<uint32_t, vector<uint32_t>>& level : rule.level_indices)
        {
            uint32_t index = level.first < indices.size() ? indices[level.first] : 0;
            if (find(level.second.begin(), level.second.end(), index) == level.second.end())
            {
                applies = false;
                break;
            }
        }
        if (applies && !rule.own_indices.empty())
        {
            uint32_t index = is_array_level() && !indices.empty() ? indices.back() : 0;
            applies = find(rule.own_indices.begin(), rule.own_indices.end(), index) != rule.own_indices.end();
        }
        if (applies)
        {
            return true;
        }
    }
    return false;
}

template<bool e, typename O>
uint32_t _AdbLayoutTree_impl<e, O>::shared_array_levels(const _AdbLayoutTree_impl<e, O>* first,
                                                        const _AdbLayoutTree_impl<e, O>* second)
{
    set<const _AdbLayoutTree_impl<e, O>*> first_chain;
    for (const _AdbLayoutTree_impl<e, O>* item = first; item; item = item->parent)
    {
        first_chain.insert(item);
    }
    for (const _AdbLayoutTree_impl<e, O>* item = second; item; item = item->parent)
    {
        if (first_chain.count(item))
        {
            return item->_array_depth;
        }
    }
    return 0;
}

template<bool e, typename O>
void _AdbLayoutTree_impl<e, O>::update_children_order()
{
    if (isUnion())
    {
        return;
    }
    for (_AdbLayoutTree_impl<e, O>* sub_item : subItems)
    {
        if (sub_item->is_static_array() && sub_item->fieldDesc->array_type == AdbField::ArrayType::definite &&
            _big_endian_arr && sub_item->fieldDesc->eSize() < 32)
        {
            _layout_flags |= SORT_EXPANDED_CHILDREN;
            return;
        }
    }
}

/**
 * Function: _AdbLayoutTree_impl::get_size
 **/
template<bool e, typename T_OFFSET>
T_OFFSET _AdbLayoutTree_impl<e, T_OFFSET>::get_size() const
{
    return fieldDesc ? fieldDesc->eSize() : nodeDesc ? nodeDesc->get_size() : 0;
}

/**
 * Function: _AdbLayoutTree_impl::get_max_leaf_size
 **/
template<bool e, typename T_OFFSET>
T_OFFSET _AdbLayoutTree_impl<e, T_OFFSET>::get_max_leaf_size() const
{
    return _max_leaf ? _max_leaf->get_size() : 0;
}

/**
 * Function: _AdbLayoutTree_impl::get_max_leaf_size
 **/
template<bool e, typename O>
void _AdbLayoutTree_impl<e, O>::update_max_leaf()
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
 * Function: _AdbLayoutTree_impl::isLeaf
 **/
template<bool e, typename O>
bool _AdbLayoutTree_impl<e, O>::isLeaf()
{
    return nodeDesc == NULL;
}

/**
 * Function: isUnionisUnion
 **/
template<bool e, typename O>
bool _AdbLayoutTree_impl<e, O>::isUnion()
{
    return isNode() && nodeDesc->isUnion;
}

/**
 * Function: _AdbLayoutTree_impl::isStruct
 **/
template<bool e, typename O>
bool _AdbLayoutTree_impl<e, O>::isStruct()
{
    return isNode() && !isUnion();
}

/**
 * Function: _AdbLayoutTree_impl::isNode
 **/
template<bool e, typename O>
bool _AdbLayoutTree_impl<e, O>::isNode()
{
    return !isLeaf();
}

/**
 * Function: _AdbLayoutTree_impl::get_array_size
 **/
template<bool e, typename T_OFFSET>
T_OFFSET _AdbLayoutTree_impl<e, T_OFFSET>::get_array_size()
{
    return fieldDesc ? fieldDesc->get_size() : 0;
}

/**
 * Function: _AdbLayoutTree_impl::isNode
 **/
template<bool e, typename O>
bool _AdbLayoutTree_impl<e, O>::isPartOfArray()
{
    return fieldDesc->isArray();
}

/**
 * Function: _AdbLayoutTree_impl::fullName
 **/
template<bool e, typename O>
string _AdbLayoutTree_impl<e, O>::fullName(size_t skipLevel)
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
string _AdbLayoutTree_impl<e, O>::walk_full_name(size_t skipLevel) const
{
    size_t depth = 0;
    for (const _AdbLayoutTree_impl<e, O>* p = this; p != nullptr; p = p->parent)
    {
        ++depth;
    }
    if (depth <= skipLevel)
    {
        return get_field_name();
    }
    size_t levels = depth - skipLevel;
    size_t length = levels - 1;
    const _AdbLayoutTree_impl<e, O>* p = this;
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
void _AdbLayoutTree_impl<e, O>::append_walked_path(string& out, size_t levels) const
{
    if (levels > 1)
    {
        parent->append_walked_path(out, levels - 1);
        out.push_back(path_seperator);
    }
    out.append(get_field_name());
}

template<bool e, typename O>
void _AdbLayoutTree_impl<e, O>::init_props(unsigned char adabe_version)
// and it's bugous
{
    if (!fieldDesc)
    {
        return;
    }

    if (parent)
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
    apply_access_attrs(inst_props, adabe_version);
    apply_access_attrs(_invalid_ancestor_props, adabe_version);
}

template<bool e, typename O>
void _AdbLayoutTree_impl<e, O>::apply_access_attrs(InstancePropertiesMask& props, unsigned char adabe_version)
{
    string access_type;
    string sem;
    if (adabe_version == 2)
    {
        access_type = getInstanceAttr("access_type");
        if (access_type == "ReadSet")
        {
            props.is_semaphore = 1;
        }
        else if (access_type == "WO")
        {
            props.access_r = 0;
        }
        else if (access_type == "RO")
        {
            props.access_w = 0;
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
            props.is_semaphore = stoi(sem) > 0;
        }
        if (access_type == "WO")
        {
            props.is_index = 0;
            props.is_op = 0;
            props.access_r = 0;
            props.access_w = 1;
        }
        else if (access_type == "RO")
        {
            props.is_index = 0;
            props.is_op = 0;
            props.access_w = 0;
            props.access_r = 1;
        }
        else if (access_type == "RW")
        {
            props.is_index = 0;
            props.is_op = 0;
            props.access_r = 1;
            props.access_w = 1;
        }
        else if (access_type == "INDEX")
        {
            props.access_r = 1;
            props.access_w = 1;
            props.is_index = 1;
        }
        else if (access_type == "OP")
        {
            props.access_r = 1;
            props.access_w = 1;
            props.is_op = 1;
        }
    }

    sem = getInstanceAttr("gw");
    if (!sem.empty())
    {
        props.is_semaphore = stoi(sem) > 0;
    }
}

/**
 * Function: _AdbLayoutTree_impl::fullName
 **/
template<bool e, typename O>
bool _AdbLayoutTree_impl<e, O>::isReserved()
{
    return fieldDesc->isReserved;
}

/**
 * Function: _AdbLayoutTree_impl::operator<
 **/
template<bool e, typename T_OFFSET>
bool _AdbLayoutTree_impl<e, T_OFFSET>::operator<(const _AdbLayoutTree_impl<e, T_OFFSET>& other)
{
    return offset < other.offset;
}

template<bool e, typename O>
typename _AdbLayoutTree_impl<e, O>::AdbLayoutItem _AdbLayoutTree_impl<e, O>::child_by_path(const string& path,
                                                                                           bool isCaseSensitive)
{
    return AdbLayoutItem(this).child_by_path(path, isCaseSensitive);
}

template<bool e, typename O>
typename _AdbLayoutTree_impl<e, O>::AdbLayoutItem _AdbLayoutTree_impl<e, O>::item_by_path(const string& path)
{
    uint32_t shared_levels = 0;
    return resolve_item_path(path, shared_levels);
}

template<bool e, typename O>
vector<typename _AdbLayoutTree_impl<e, O>::AdbLayoutItem>
  _AdbLayoutTree_impl<e, O>::find_children(const string& name, bool isCaseSensitive, bool by_inst_name)
{
    return AdbLayoutItem(this).find_children(name, isCaseSensitive, by_inst_name);
}

/**
 * Function: _AdbLayoutTree_impl::get_root
 **/
template<bool e, typename O>
_AdbLayoutTree_impl<e, O>* _AdbLayoutTree_impl<e, O>::get_root()
{
    auto current_layout_item = this;
    while (current_layout_item->parent)
    {
        current_layout_item = current_layout_item->parent;
    }
    return current_layout_item;
}

template<bool e, typename T_OFFSET>
typename _AdbLayoutTree_impl<e, T_OFFSET>::AdbLayoutItem
  _AdbLayoutTree_impl<e, T_OFFSET>::resolve_item_path(const string& path, uint32_t& shared_levels)
{
    shared_levels = 0;
    size_t separator_index = path.find(".");

    // If There's a parent or segment prefix search path according to the prefix
    if (separator_index != std::string::npos)
    {
        std::string prefix = path.substr(0, separator_index);
        // Parent prefix list: "#(parent)", "$(parent)"
        if (prefix == "#(parent)" || prefix == "$(parent)")
        {
            _AdbLayoutTree_impl<e, T_OFFSET>* anchor = this->parent;
            if (anchor && anchor->isUnion())
            {
                anchor = anchor->parent;
            }
            if (!anchor)
            {
                return AdbLayoutItem();
            }
            AdbLayoutItem found = AdbLayoutItem(anchor).child_by_path(path.substr(separator_index + 1));
            if (found)
            {
                shared_levels = shared_array_levels(this, found.get_item());
            }
            return found;
        }
        return AdbLayoutItem();
    }

    if (!this->parent)
    {
        return AdbLayoutItem();
    }

    // Try searching from parent
    AdbLayoutItem found = AdbLayoutItem(this->parent).child_by_path(path);
    if (found)
    {
        shared_levels = shared_array_levels(this, found.get_item());
        return found;
    }

    // Try searching from segment root
    found = AdbLayoutItem(get_root()).child_by_path(path);
    if (found)
    {
        return found;
    }

    // Finally, try searching by DFS from segment root
    return get_root()->find_item_dfs(path);
}

template<bool e, typename T_OFFSET>
typename _AdbLayoutTree_impl<e, T_OFFSET>::AdbLayoutItem
  _AdbLayoutTree_impl<e, T_OFFSET>::find_item_dfs(const string& path)
{
    vector<_AdbLayoutTree_impl<e, T_OFFSET>*> dfs_stack(subItems.rbegin(), subItems.rend());
    while (!dfs_stack.empty())
    {
        _AdbLayoutTree_impl<e, T_OFFSET>* current_item = dfs_stack.back();
        dfs_stack.pop_back();
        AdbLayoutItem current(current_item);
        if (current_item->is_excluded(current.indices()))
        {
            continue;
        }
        AdbLayoutItem found = current.child_by_path(path);
        if (found)
        {
            return found;
        }
        dfs_stack.insert(dfs_stack.end(), current_item->subItems.rbegin(), current_item->subItems.rend());
    }
    return AdbLayoutItem();
}

/**
 * Function: _AdbLayoutTree_impl::getAttr
 **/
template<bool e, typename O>
string _AdbLayoutTree_impl<e, O>::getInstanceAttr(const string& attrName) const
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
 * Function: _AdbLayoutTree_impl::getAttr
 **/
template<bool e, typename O>
bool _AdbLayoutTree_impl<e, O>::getInstanceAttr(const string& attrName,
                                                string& value) // TODO: solve this with templates or more general impl
                                                               // of iterator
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
 * Function: _AdbLayoutTree_impl::getInstanceAttrIterator
 **/
template<bool e, typename O>
LayoutItemAttrsMap::iterator _AdbLayoutTree_impl<e, O>::getInstanceAttrIterator(const string& attrName)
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
 * Function: _AdbLayoutTree_impl::setInstanceAttr
 **/
template<bool e, typename O>
void _AdbLayoutTree_impl<e, O>::setInstanceAttr(const string& attrName, const string& attrValue)
{
    if (!inst_ops_props.instAttrsMap)
    {
        AttrsMap& attrs_map = !parent ? nodeDesc->attrs : fieldDesc->attrs;
        inst_ops_props.instAttrsMap = new LayoutItemAttrsMap(attrs_map);
    }

    (*(inst_ops_props.instAttrsMap))[attrName] = attrValue;
}

/**
 * Function: _AdbLayoutTree_impl::setVarsMap - set an item in vars map
 **/
template<bool eval_expr, typename O>
template<bool U>
typename enable_if<U>::type _AdbLayoutTree_impl<eval_expr, O>::setVarsMap(const string& attrName,
                                                                          const string& attrValue)
{
    inst_ops_props.varsMap[attrName] = attrValue;
}

template<bool eval_expr, typename O>
template<bool U>
typename enable_if<!U>::type _AdbLayoutTree_impl<eval_expr, O>::setVarsMap(const string& attrName,
                                                                           const string& attrValue)
{
    (void)attrName;
    (void)attrValue;
    return;
}

/**
 * Function: _AdbLayoutTree_impl::setVarsMap - set an item in vars map
 **/
template<bool eval_expr, typename O>
template<bool U>
typename enable_if<U>::type _AdbLayoutTree_impl<eval_expr, O>::setVarsMap(const AttrsMap& AttrsMap)
{
    inst_ops_props.varsMap = AttrsMap;
}

template<bool eval_expr, typename O>
template<bool U>
typename enable_if<!U>::type _AdbLayoutTree_impl<eval_expr, O>::setVarsMap(const AttrsMap& AttrsMap)
{
    (void)AttrsMap;
    return;
}

// /**
//  * Function: _AdbLayoutTree_impl::setVarsMap - returns a copy of vars map
//  **/
template<bool eval_expr, typename O>
template<bool U>
typename enable_if<U, AttrsMap>::type _AdbLayoutTree_impl<eval_expr, O>::getVarsMap()
{
    return inst_ops_props.varsMap;
}

template<bool eval_expr, typename O>
template<bool U>
typename enable_if<!U, AttrsMap>::type _AdbLayoutTree_impl<eval_expr, O>::getVarsMap()
{
    return AttrsMap();
}

template<bool eval_expr, typename O>
template<bool U>
typename enable_if<U, _AdbCondition_impl<O>*>::type _AdbLayoutTree_impl<eval_expr, O>::getCondition()
{
    return inst_ops_props.condition.get_condition().empty() ? nullptr : &(inst_ops_props.condition);
}

template<bool eval_expr, typename O>
template<bool U>
typename enable_if<!U, _AdbCondition_impl<O>*>::type _AdbLayoutTree_impl<eval_expr, O>::getCondition()
{
    return nullptr;
}

template<bool eval_expr, typename O>
template<bool U>
typename enable_if<U, _AdbCondition_impl<O>*>::type _AdbLayoutTree_impl<eval_expr, O>::getArraySizeCondition()
{
    return inst_ops_props.conditionalSize.get_condition().empty() ? nullptr : &(inst_ops_props.conditionalSize);
}

template<bool eval_expr, typename O>
template<bool U>
typename enable_if<!U, _AdbCondition_impl<O>*>::type _AdbLayoutTree_impl<eval_expr, O>::getArraySizeCondition()
{
    return nullptr;
}

/**
 * Function: _AdbLayoutTree_impl::isEnumExists
 **/
template<bool e, typename O>
bool _AdbLayoutTree_impl<e, O>::isEnumExists()
{
    return inst_ops_props.instAttrsMap ? inst_ops_props.instAttrsMap->contains("enum") :
           fieldDesc                   ? fieldDesc->attrs.count("enum") :
                                         false;
}

/**
 * Function: _AdbLayoutTree_impl::enumToInt
 **/
template<bool e, typename O>
bool _AdbLayoutTree_impl<e, O>::enumToInt(const string& name, uint64_t& val)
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
 * Function: _AdbLayoutTree_impl::intToEnum
 **/
template<bool e, typename O>
bool _AdbLayoutTree_impl<e, O>::intToEnum(uint64_t val, string& valName)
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
 * Function: _AdbLayoutTree_impl::getEnumMap
 **/
template<bool e, typename O>
map<string, uint64_t> _AdbLayoutTree_impl<e, O>::getEnumMap()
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
 * Function: _AdbLayoutTree_impl::getEnumValues
 **/
template<bool e, typename O>
vector<uint64_t> _AdbLayoutTree_impl<e, O>::getEnumValues()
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
 * Function: _AdbLayoutTree_impl::getUnionSelectedNodeName
 **/
template<bool e, typename O>
_AdbLayoutTree_impl<e, O>* _AdbLayoutTree_impl<e, O>::getUnionSelectedNodeName(const uint64_t& selectorVal)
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
 * Function: _AdbLayoutTree_impl::getUnionSelectedNodeName
 **/
template<bool e, typename O>
_AdbLayoutTree_impl<e, O>* _AdbLayoutTree_impl<e, O>::getUnionSelectedNodeName(const string& selectorEnum)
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
 * Function: _AdbLayoutTree_impl::isConditionalNode
 * Throws exception: AdbException
 **/
template<bool e, typename O>
bool _AdbLayoutTree_impl<e, O>::isConditionalNode()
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
 * Function: _AdbLayoutTree_impl::containsDynamicArray
 **/
template<bool e, typename O>
bool _AdbLayoutTree_impl<e, O>::containsDynamicArray()
{
    if (!isNode() || subItems.empty())
    {
        return false;
    }

    _AdbLayoutTree_impl<e, O>* last = nullptr;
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
 * Function: _AdbLayoutTree_impl::isConditionValid
 * Throws exception: AdbException
 **/
template<bool e, typename O>
bool _AdbLayoutTree_impl<e, O>::isConditionValid(map<string, string>* valuesMap)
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

template<bool e, typename O>
vector<typename _AdbLayoutTree_impl<e, O>::AdbLayoutItem> _AdbLayoutTree_impl<e, O>::leaf_items()
{
    return AdbLayoutItem(this).leaf_items();
}

/**
 * Function: _AdbLayoutTree_impl::print
 **/
template<bool e, typename O>
void _AdbLayoutTree_impl<e, O>::print(int indent)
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
_AdbLayoutTree_impl<e, O>::LayoutPartitionProps::LayoutPartitionProps(PartitionTree* tree) : partition_tree(tree)
{
}

namespace
{
template<bool eval_expr, typename T_OFFSET>
string trvrs_get_element_array_suffix(uint64_t i, _AdbLayoutTree_impl<eval_expr, T_OFFSET>* instance, bool full_path)
{
    string array_index = "";
    string array_suffix = "";
    uint32_t low_bound = instance->fieldDesc ? instance->fieldDesc->lowBound : 0;

    if (instance->fieldDesc && instance->fieldDesc->array_type == AdbField_impl<T_OFFSET>::ArrayType::dynamic)
    {
        array_index = to_string(i + low_bound);
    }
    else if (instance->fieldDesc && instance->fieldDesc->array_type >= AdbField_impl<T_OFFSET>::ArrayType::definite &&
             instance->fieldDesc->array_type < AdbField_impl<T_OFFSET>::ArrayType::unlimited)
    {
        array_index = to_string(i + low_bound);
    }
    else if (instance->fieldDesc && instance->fieldDesc->array_type == AdbField_impl<T_OFFSET>::ArrayType::unlimited)
    {
        array_index = to_string(low_bound);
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
} // namespace

/**
 * Function: _AdbLayoutTree_impl::traverse_layout
 **/
template<bool eval_expr, typename T_OFFSET>
void _AdbLayoutTree_impl<eval_expr, T_OFFSET>::traverse_layout(
  const string& path,
  T_OFFSET offset_shift,
  const uint8_t* buffer,
  uint32_t buffer_size,
  bool (*func)(const string&, uint64_t, uint64_t, const AdbLayoutItem&, void*),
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
    TraversalState state{buffer,
                         buffer_size,
                         func,
                         context,
                         offset_shift,
                         evaluate_conditions && buffer && buffer_size > 0,
                         handle_enums && buffer && buffer_size > 0,
                         full_path,
                         allow_multiple_exceptions,
                         false};
    if (!parent)
    {
        traverse_item(nullptr, path, "", state);
        return;
    }
    AdbLayoutItem parent_ref(parent, parent->offset + offset_shift);
    if (is_static_array())
    {
        traverse_static_element(parent_ref, 0, path, "", state);
    }
    else
    {
        traverse_item(&parent_ref, path, "", state);
    }
}

template<bool eval_expr, typename T_OFFSET>
bool _AdbLayoutTree_impl<eval_expr, T_OFFSET>::condition_holds(const LayoutIndexPath& context,
                                                               const string& name,
                                                               TraversalState& state)
{
    auto* condition = this->getCondition();
    if (!state.evaluate_conditions || !condition || condition->get_condition().empty())
    {
        return true;
    }
    try
    {
        return condition->evaluate(const_cast<uint8_t*>(state.buffer), context, state.base_shift) != 0;
    }
    catch (const AdbException& e)
    {
        string error_message = "Field " + name +
                               " with condition, evaluation failed, treating as regular node and processing all "
                               "children\n" +
                               e.what();
        ExceptionHolder::handle_exception(state.allow_multiple_exceptions, error_message,
                                          ExceptionHolder::WARN_EXCEPTION, "", -1, false);
    }
    return true;
}

template<bool eval_expr, typename T_OFFSET>
uint64_t _AdbLayoutTree_impl<eval_expr, T_OFFSET>::traversed_element_count(const AdbLayoutItem* parent_ref,
                                                                           TraversalState& state)
{
    uint64_t num_elements = 1;
    auto* array_size_condition = this->getArraySizeCondition();
    if (array_size_condition)
    {
        if (state.evaluate_conditions)
        {
            try
            {
                num_elements = array_size_condition->evaluate(const_cast<uint8_t*>(state.buffer),
                                                              parent_ref ? parent_ref->indices() : LayoutIndexPath(),
                                                              state.base_shift);
            }
            catch (const AdbException& e)
            {
                num_elements = 1;
                string message = "Field " + get_field_name() +
                                 " with array size condition, evaluation failed, treating as regular node and "
                                 "processing all children\n" +
                                 e.what();
                ExceptionHolder::handle_exception(state.allow_multiple_exceptions, message,
                                                  ExceptionHolder::WARN_EXCEPTION, "", -1, false);
            }
        }
        else if (state.buffer_size > 0)
        {
            T_OFFSET current_bit_offset = traversed_element(parent_ref, 0, state).get_offset();
            T_OFFSET current_byte_offset = current_bit_offset / 8;
            T_OFFSET remaining_bytes =
              (state.buffer_size > current_byte_offset) ? (state.buffer_size - current_byte_offset) : 0;
            T_OFFSET remaining_bits = remaining_bytes * 8;
            T_OFFSET element_size_bits = get_size();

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
typename _AdbLayoutTree_impl<eval_expr, T_OFFSET>::AdbLayoutItem
  _AdbLayoutTree_impl<eval_expr, T_OFFSET>::traversed_element(const AdbLayoutItem* parent_ref,
                                                              uint64_t index,
                                                              TraversalState& state)
{
    if (parent_ref)
    {
        return parent_ref->child(this, static_cast<uint32_t>(index));
    }
    return AdbLayoutItem(this, offset + state.base_shift + get_size() * index);
}

template<bool eval_expr, typename T_OFFSET>
typename _AdbLayoutTree_impl<eval_expr, T_OFFSET>::AdbLayoutItem
  _AdbLayoutTree_impl<eval_expr, T_OFFSET>::selected_member(const AdbLayoutItem& element, TraversalState& state)
{
    const InstanceRareData* rare = find_rare_data();
    LayoutIndexPath selector_indices =
      rare && !rare->selector_indices.empty() ? rare->selector_indices : LayoutIndexPath(unionSelector->_array_depth);
    for (uint32_t level = 0;
         level < _selector_shared_levels && level < element.indices().size() && level < selector_indices.size();
         ++level)
    {
        selector_indices.set(level, element.indices()[level]);
    }
    AdbLayoutItem selector(unionSelector, selector_indices);
    u_int32_t selectorValue =
      pop_from_buf(state.buffer, static_cast<uint32_t>(selector.get_offset() + state.base_shift),
                   static_cast<uint32_t>(unionSelector->get_size()));
    return element.union_selected(selectorValue);
}

template<bool eval_expr, typename T_OFFSET>
void _AdbLayoutTree_impl<eval_expr, T_OFFSET>::traverse_item(const AdbLayoutItem* parent_ref,
                                                             const string& path,
                                                             const string& suffix,
                                                             TraversalState& state)
{
    if (state.stop)
    {
        return;
    }
    if (is_static_array())
    {
        for (uint32_t i = 0; i < static_length() && !state.stop; i++)
        {
            traverse_static_element(*parent_ref, i, path, suffix, state);
        }
        return;
    }
    AdbLayoutItem first = traversed_element(parent_ref, 0, state);
    if (is_excluded(first.indices()) ||
        !condition_holds(parent_ref ? parent_ref->indices() : LayoutIndexPath(), get_field_name(), state))
    {
        return;
    }
    uint64_t num_elements = traversed_element_count(parent_ref, state);
    for (uint64_t i = 0; i < num_elements; i++)
    {
        if (state.stop)
        {
            return;
        }
        if (!traverse_element(i == 0 ? first : traversed_element(parent_ref, i, state), i, path, suffix, state))
        {
            return;
        }
    }
}

template<bool eval_expr, typename T_OFFSET>
void _AdbLayoutTree_impl<eval_expr, T_OFFSET>::traverse_static_element(const AdbLayoutItem& parent_ref,
                                                                       uint32_t index,
                                                                       const string& path,
                                                                       const string& suffix,
                                                                       TraversalState& state)
{
    if (state.stop)
    {
        return;
    }
    AdbLayoutItem element = parent_ref.child(this, index);
    if (is_excluded(element.indices()) || !condition_holds(element.indices(), element.get_field_name(), state))
    {
        return;
    }
    traverse_element(element, index, path, suffix, state);
}

template<bool eval_expr, typename T_OFFSET>
bool _AdbLayoutTree_impl<eval_expr, T_OFFSET>::traverse_element(const AdbLayoutItem& element,
                                                                uint64_t index,
                                                                const string& path,
                                                                const string& suffix,
                                                                TraversalState& state)
{
    string error_message;
    string path_suffix = trvrs_get_element_array_suffix(index, this, state.full_path);
    string element_path = state.full_path ? path + path_suffix : path;
    string element_suffix = suffix;
    if (!state.full_path && !path_suffix.empty())
    {
        element_suffix = this->isNode() ? suffix + path_suffix : path_suffix;
    }

    string sep = element_path.empty() ? "" : ".";
    if (state.handle_enums && this->isEnumExists())
    {
        T_OFFSET field_offset = element.get_offset();
        uint64_t enum_value =
          pop_from_buf(state.buffer, static_cast<uint32_t>(field_offset), static_cast<uint32_t>(this->get_size()));
        state.func(element_path, field_offset, enum_value, element, state.context);
    }
    else if (this->isNode() && !this->subItems.empty())
    {
        if (state.evaluate_conditions && this->isUnion() && this->unionSelector)
        {
            AdbLayoutItem selected;
            try
            {
                selected = selected_member(element, state);
            }
            catch (const AdbException& e)
            {
                error_message = "Field " + element.get_field_name() +
                                " with union selector failed treating as regular node and processing all "
                                "children\n" +
                                e.what();
                ExceptionHolder::handle_exception(state.allow_multiple_exceptions, error_message,
                                                  ExceptionHolder::WARN_EXCEPTION, "", -1, false);
                for (auto sub_item : this->subItems)
                {
                    if (state.stop)
                    {
                        return false;
                    }
                    string sub_item_path =
                      state.full_path ? element_path + sep + sub_item->fieldDesc->name : sub_item->fieldDesc->name;
                    sub_item->traverse_item(&element, sub_item_path, element_suffix, state);
                }
                return false;
            }
            string selected_node_path =
              state.full_path ? element_path + sep + selected->fieldDesc->name : selected->fieldDesc->name;
            traverse_child(element, selected, selected_node_path, element_suffix, state);
        }
        else
        {
            traverse_children(element, element_path, element_suffix, state);
        }
    }
    else if (this->isLeaf())
    {
        T_OFFSET field_offset = element.get_offset();
        uint64_t value = 0;
        if (state.buffer)
        {
            if (state.buffer_size >= (field_offset + this->get_size()) / 8)
            {
                value = pop_from_buf(state.buffer, static_cast<uint32_t>(field_offset),
                                     static_cast<uint32_t>(this->get_size()));
            }
            else
            {
                error_message = "On layout traversal, trying to evaluate field, " + element.get_field_name() +
                                ", with offset, " + to_string(field_offset) + ",overflowing the buffer size, " +
                                to_string(state.buffer_size) + "\n";
                ExceptionHolder::handle_exception(state.allow_multiple_exceptions, error_message,
                                                  ExceptionHolder::ERROR_EXCEPTION);
            }
        }
        if (!state.full_path)
        {
            bool is_uint64 = this->parent && this->parent->fieldDesc && this->parent->fieldDesc->subNode == "uint64";
            if (is_uint64)
            {
                element_path = this->parent->fieldDesc->name + element_suffix + "_" + element_path;
            }
            else if (!element_suffix.empty())
            {
                element_path += element_suffix;
            }
        }
        state.stop = state.func(element_path, field_offset, value, element, state.context);
    }
    return true;
}

template<bool eval_expr, typename T_OFFSET>
void _AdbLayoutTree_impl<eval_expr, T_OFFSET>::traverse_children(const AdbLayoutItem& element,
                                                                 const string& path,
                                                                 const string& suffix,
                                                                 TraversalState& state)
{
    string sep = path.empty() ? "" : ".";
    if (_layout_flags & SORT_EXPANDED_CHILDREN)
    {
        for (const AdbLayoutItem& child : element.sub_items())
        {
            if (state.stop)
            {
                return;
            }
            string child_path = state.full_path ? path + sep + child->fieldDesc->name : child->fieldDesc->name;
            traverse_child(element, child, child_path, suffix, state);
        }
        return;
    }
    for (auto sub_item : this->subItems)
    {
        if (state.stop)
        {
            return;
        }
        string sub_item_path = state.full_path ? path + sep + sub_item->fieldDesc->name : sub_item->fieldDesc->name;
        sub_item->traverse_item(&element, sub_item_path, suffix, state);
    }
}

template<bool eval_expr, typename T_OFFSET>
void _AdbLayoutTree_impl<eval_expr, T_OFFSET>::traverse_child(const AdbLayoutItem& element,
                                                              const AdbLayoutItem& child,
                                                              const string& path,
                                                              const string& suffix,
                                                              TraversalState& state)
{
    _AdbLayoutTree_impl<eval_expr, T_OFFSET>* child_item = child.get_item();
    if (child_item->is_static_array())
    {
        child_item->traverse_static_element(element, child.arrIdx(), path, suffix, state);
    }
    else
    {
        child_item->traverse_item(&element, path, suffix, state);
    }
}

/*************************** _AdbLayoutItem_impl ***************************/

template<bool e, typename T_OFFSET>
_AdbLayoutItem_impl<e, T_OFFSET>::_AdbLayoutItem_impl(AdbLayoutTree* item) :
    _item(item), _offset(item ? item->offset : 0), _indices(item ? item->_array_depth : 0)
{
}

template<bool e, typename T_OFFSET>
_AdbLayoutItem_impl<e, T_OFFSET>::_AdbLayoutItem_impl(AdbLayoutTree* item, T_OFFSET offset) :
    _item(item), _offset(offset), _indices(item ? item->_array_depth : 0)
{
}

template<bool e, typename T_OFFSET>
_AdbLayoutItem_impl<e, T_OFFSET>::_AdbLayoutItem_impl(AdbLayoutTree* item, const LayoutIndexPath& indices) :
    _item(item), _offset(0), _indices(indices)
{
    _indices.resize(item ? item->_array_depth : 0);
    if (item)
    {
        _offset = item->offset_at(_indices);
    }
}

template<bool e, typename T_OFFSET>
_AdbLayoutItem_impl<e, T_OFFSET>::_AdbLayoutItem_impl(AdbLayoutTree* item, T_OFFSET offset, LayoutIndexPath indices) :
    _item(item), _offset(offset), _indices(std::move(indices))
{
}

template<bool e, typename T_OFFSET>
_AdbLayoutItem_impl<e, T_OFFSET>::operator bool() const
{
    return _item != nullptr;
}

template<bool e, typename T_OFFSET>
bool _AdbLayoutItem_impl<e, T_OFFSET>::operator==(const _AdbLayoutItem_impl& other) const
{
    return _item == other._item && _offset == other._offset && _indices == other._indices;
}

template<bool e, typename T_OFFSET>
bool _AdbLayoutItem_impl<e, T_OFFSET>::operator!=(const _AdbLayoutItem_impl& other) const
{
    return !(*this == other);
}

template<bool e, typename T_OFFSET>
_AdbLayoutTree_impl<e, T_OFFSET>* _AdbLayoutItem_impl<e, T_OFFSET>::get_item() const
{
    return _item;
}

template<bool e, typename T_OFFSET>
_AdbLayoutTree_impl<e, T_OFFSET>* _AdbLayoutItem_impl<e, T_OFFSET>::operator->() const
{
    return _item;
}

template<bool e, typename T_OFFSET>
const LayoutIndexPath& _AdbLayoutItem_impl<e, T_OFFSET>::indices() const
{
    return _indices;
}

template<bool e, typename T_OFFSET>
T_OFFSET _AdbLayoutItem_impl<e, T_OFFSET>::get_offset() const
{
    return _offset;
}

template<bool e, typename T_OFFSET>
const string& _AdbLayoutItem_impl<e, T_OFFSET>::level_name(const AdbLayoutTree* level, const LayoutIndexPath& indices)
{
    const typename AdbLayoutTree::InstanceRareData* rare = level->find_rare_data();
    if (!level->is_array_level() || (rare && rare->name_override))
    {
        return level->get_field_name();
    }
    uint32_t ordinal = level->_array_depth - 1;
    return level->fieldDesc->element_name(ordinal < indices.size() ? indices[ordinal] : 0);
}

template<bool e, typename T_OFFSET>
const string& _AdbLayoutItem_impl<e, T_OFFSET>::get_field_name() const
{
    return level_name(_item, _indices);
}

template<bool e, typename T_OFFSET>
string _AdbLayoutItem_impl<e, T_OFFSET>::stored_full_name(size_t skipLevel) const
{
    vector<const AdbLayoutTree*> levels;
    for (const AdbLayoutTree* level = _item; level; level = level->parent)
    {
        levels.push_back(level);
    }
    string path;
    path.reserve(_item->stored_full_path().size() + _indices.size() * 4);
    for (size_t i = levels.size(); i > 0; --i)
    {
        const AdbLayoutTree* level = levels[i - 1];
        size_t parent_length = level->parent ? level->parent->stored_full_path().size() + 1 : 0;
        string_view segment = string_view(level->stored_full_path()).substr(parent_length);
        if (level->is_array_level())
        {
            uint32_t index = _indices[level->_array_depth - 1];
            string_view name = segment.substr(0, segment.rfind('['));
            path.append(name.data(), name.size())
              .append(1, '[')
              .append(to_string(index + level->fieldDesc->lowBound))
              .append(1, ']');
        }
        else
        {
            path.append(segment.data(), segment.size());
        }
        if (i > 1)
        {
            path.push_back(AdbLayoutTree::path_seperator);
        }
    }
    size_t pos = 0;
    for (size_t i = 0; i < skipLevel; ++i)
    {
        pos = path.find(AdbLayoutTree::path_seperator, pos);
        if (pos == string::npos)
        {
            return "";
        }
        ++pos;
    }
    return path.substr(pos);
}

template<bool e, typename T_OFFSET>
string _AdbLayoutItem_impl<e, T_OFFSET>::fullName(size_t skipLevel) const
{
    if (_indices.all_zero())
    {
        return _item->fullName(skipLevel);
    }
    if (!_item->stored_full_path().empty())
    {
        return stored_full_name(skipLevel);
    }
    vector<const string*> names;
    for (const AdbLayoutTree* level = _item; level; level = level->parent)
    {
        names.push_back(&level_name(level, _indices));
    }
    if (names.size() <= skipLevel)
    {
        return get_field_name();
    }
    size_t levels = names.size() - skipLevel;
    size_t length = levels - 1;
    for (size_t i = 0; i < levels; ++i)
    {
        length += names[i]->size();
    }
    string path;
    path.reserve(length);
    for (size_t i = levels; i > 0; --i)
    {
        path.append(*names[i - 1]);
        if (i > 1)
        {
            path.push_back(AdbLayoutTree::path_seperator);
        }
    }
    return path;
}

template<bool e, typename T_OFFSET>
uint32_t _AdbLayoutItem_impl<e, T_OFFSET>::arrIdx() const
{
    return _item->is_array_level() ? _indices.back() : 0;
}

template<bool e, typename T_OFFSET>
bool _AdbLayoutItem_impl<e, T_OFFSET>::ancestors_valid() const
{
    if (!(_item->_layout_flags & AdbLayoutTree::VALIDITY_RULE_ON_PATH))
    {
        return true;
    }
    for (const AdbLayoutTree* level = _item->parent; level; level = level->parent)
    {
        if ((level->_layout_flags & AdbLayoutTree::HAS_VALIDITY_RULE) &&
            !level->is_valid_index(_indices[level->_array_depth - 1]))
        {
            return false;
        }
    }
    return true;
}

template<bool e, typename T_OFFSET>
const typename _AdbLayoutTree_impl<e, T_OFFSET>::InstancePropertiesMask& _AdbLayoutItem_impl<e, T_OFFSET>::props() const
{
    return ancestors_valid() ? _item->inst_props : _item->_invalid_ancestor_props;
}

template<bool e, typename T_OFFSET>
bool _AdbLayoutItem_impl<e, T_OFFSET>::is_valid_array_index() const
{
    return ancestors_valid() &&
           (!(_item->_layout_flags & AdbLayoutTree::HAS_VALIDITY_RULE) || _item->is_valid_index(_indices.back()));
}

template<bool e, typename T_OFFSET>
bool _AdbLayoutItem_impl<e, T_OFFSET>::is_semaphore() const
{
    return props().is_semaphore;
}

template<bool e, typename T_OFFSET>
bool _AdbLayoutItem_impl<e, T_OFFSET>::is_ro() const
{
    return props().access_r && !props().access_w;
}

template<bool e, typename T_OFFSET>
bool _AdbLayoutItem_impl<e, T_OFFSET>::is_wo() const
{
    return !props().access_r && props().access_w;
}

template<bool e, typename T_OFFSET>
bool _AdbLayoutItem_impl<e, T_OFFSET>::is_index() const
{
    return props().is_index;
}

template<bool e, typename T_OFFSET>
bool _AdbLayoutItem_impl<e, T_OFFSET>::is_op() const
{
    return props().is_op;
}

template<bool e, typename T_OFFSET>
T_OFFSET _AdbLayoutItem_impl<e, T_OFFSET>::dwordAddr(uint8_t alignment) const
{
    return (_offset / alignment) << 2;
}

template<bool e, typename T_OFFSET>
uint32_t _AdbLayoutItem_impl<e, T_OFFSET>::startBit(uint8_t alignment) const
{
    return _offset % alignment;
}

template<bool e, typename T_OFFSET>
void _AdbLayoutItem_impl<e, T_OFFSET>::pushBuf(uint8_t* buf, uint64_t value) const
{
    push_to_buf(buf, static_cast<uint32_t>(_offset), static_cast<uint32_t>(_item->get_size()), value);
}

template<bool e, typename T_OFFSET>
void _AdbLayoutItem_impl<e, T_OFFSET>::pushBufLE(uint8_t* buf, uint64_t value) const
{
    push_to_buf_le(buf, static_cast<uint32_t>(_offset), static_cast<uint32_t>(_item->get_size()), value);
}

template<bool e, typename T_OFFSET>
uint64_t _AdbLayoutItem_impl<e, T_OFFSET>::popBuf(const uint8_t* buf) const
{
    return pop_from_buf(buf, static_cast<uint32_t>(_offset), static_cast<uint32_t>(_item->get_size()));
}

template<bool e, typename T_OFFSET>
uint64_t _AdbLayoutItem_impl<e, T_OFFSET>::popBufLE(const uint8_t* buf) const
{
    bool small_entry_array = _item->get_size() != 32 && _item->isPartOfArray();
    return pop_from_buf_le(buf, static_cast<uint32_t>(_offset), static_cast<uint32_t>(_item->get_size()),
                           small_entry_array);
}

template<bool e, typename T_OFFSET>
const AttrsMap* _AdbLayoutItem_impl<e, T_OFFSET>::element_attrs() const
{
    if (!(_item->_layout_flags & AdbLayoutTree::HAS_ELEMENT_ATTRS))
    {
        return nullptr;
    }
    const map<LayoutIndexPath, AttrsMap>& attrs = _item->find_rare_data()->element_attrs;
    typename map<LayoutIndexPath, AttrsMap>::const_iterator found = attrs.find(_indices);
    return found == attrs.end() ? nullptr : &found->second;
}

template<bool e, typename T_OFFSET>
bool _AdbLayoutItem_impl<e, T_OFFSET>::element_dependent_attr(const string& attrName, string& value) const
{
    if (!e || _indices.all_zero() || !_item->fieldDesc || attrName == "variables")
    {
        return false;
    }
    AttrsMap::const_iterator raw = _item->fieldDesc->attrs.find(attrName);
    if (raw == _item->fieldDesc->attrs.end() || raw->second.find("$(") == string::npos)
    {
        return false;
    }
    AttrsMap vars;
    vars["NAME"] = _item->fieldDesc->isArray() ? _item->fieldDesc->element_name(arrIdx()) : _item->fieldDesc->name;
    vars["ARR_IDX"] = to_string(arrIdx());
    vars["BN"] = "[" + to_string(_offset % 32 + _item->get_size() - 1) + ":" + to_string(_offset % 32) + "]";
    vars["parent"] = "#(parent)";
    try
    {
        value = AdbLayoutTree::evalExpr(raw->second, &vars);
    }
    catch (AdbException& exp)
    {
        throw AdbException("Failed to evaluate expression for field (" + fullName() + "): " + exp.what_s());
    }
    return true;
}

template<bool e, typename T_OFFSET>
string _AdbLayoutItem_impl<e, T_OFFSET>::getInstanceAttr(const string& attrName) const
{
    string value;
    getInstanceAttr(attrName, value);
    return value;
}

template<bool e, typename T_OFFSET>
bool _AdbLayoutItem_impl<e, T_OFFSET>::getInstanceAttr(const string& attrName, string& value) const
{
    const AttrsMap* attrs = element_attrs();
    if (attrs)
    {
        AttrsMap::const_iterator found = attrs->find(attrName);
        if (found != attrs->end())
        {
            value = found->second;
            return true;
        }
    }
    if (element_dependent_attr(attrName, value))
    {
        return true;
    }
    return _item->getInstanceAttr(attrName, value);
}

template<bool e, typename T_OFFSET>
void _AdbLayoutItem_impl<e, T_OFFSET>::setInstanceAttr(const string& attrName, const string& attrValue) const
{
    if (_indices.empty())
    {
        _item->setInstanceAttr(attrName, attrValue);
        return;
    }
    _item->rare_data().element_attrs[_indices][attrName] = attrValue;
    _item->_layout_flags |= AdbLayoutTree::HAS_ELEMENT_ATTRS;
}

template<bool e, typename T_OFFSET>
_AdbLayoutItem_impl<e, T_OFFSET> _AdbLayoutItem_impl<e, T_OFFSET>::parent() const
{
    AdbLayoutTree* parent_item = _item->parent;
    if (!parent_item)
    {
        return _AdbLayoutItem_impl();
    }
    LayoutIndexPath parent_indices = _indices;
    if (_item->is_array_level())
    {
        parent_indices.resize(parent_indices.size() - 1);
    }
    T_OFFSET parent_offset = parent_item->offset_at(parent_indices);
    T_OFFSET own_offset = _item->element_offset_in(parent_offset, arrIdx());
    return _AdbLayoutItem_impl(parent_item, parent_offset + (_offset - own_offset), std::move(parent_indices));
}

template<bool e, typename T_OFFSET>
_AdbLayoutItem_impl<e, T_OFFSET> _AdbLayoutItem_impl<e, T_OFFSET>::child(AdbLayoutTree* child_item,
                                                                         uint32_t index) const
{
    LayoutIndexPath child_indices = _indices;
    if (child_item->is_array_level())
    {
        child_indices.push_back(index);
    }
    return _AdbLayoutItem_impl(child_item, child_item->element_offset_in(_offset, index), std::move(child_indices));
}

template<bool e, typename T_OFFSET>
void _AdbLayoutItem_impl<e, T_OFFSET>::append_sub_items(vector<_AdbLayoutItem_impl>& items) const
{
    size_t first = items.size();
    for (AdbLayoutTree* sub_item : _item->subItems)
    {
        uint32_t length = sub_item->static_length();
        for (uint32_t i = 0; i < length; i++)
        {
            _AdbLayoutItem_impl element = child(sub_item, i);
            if (!sub_item->is_excluded(element._indices))
            {
                items.push_back(std::move(element));
            }
        }
    }
    if (_item->_layout_flags & AdbLayoutTree::SORT_EXPANDED_CHILDREN)
    {
        auto by_offset = [](const _AdbLayoutItem_impl& first_ref, const _AdbLayoutItem_impl& second_ref)
        { return first_ref._offset < second_ref._offset; };
        if (!is_sorted(items.begin() + first, items.end(), by_offset))
        {
            stable_sort(items.begin() + first, items.end(), by_offset);
        }
    }
}

template<bool e, typename T_OFFSET>
vector<_AdbLayoutItem_impl<e, T_OFFSET>> _AdbLayoutItem_impl<e, T_OFFSET>::sub_items() const
{
    vector<_AdbLayoutItem_impl> items;
    append_sub_items(items);
    return items;
}

template<bool e, typename T_OFFSET>
void _AdbLayoutItem_impl<e, T_OFFSET>::append_leaf_items(vector<_AdbLayoutItem_impl>& leaves) const
{
    vector<_AdbLayoutItem_impl> children;
    append_sub_items(children);
    for (const _AdbLayoutItem_impl& child_ref : children)
    {
        if (child_ref._item->isNode())
        {
            child_ref.append_leaf_items(leaves);
        }
        else
        {
            leaves.push_back(child_ref);
        }
    }
}

template<bool e, typename T_OFFSET>
vector<_AdbLayoutItem_impl<e, T_OFFSET>> _AdbLayoutItem_impl<e, T_OFFSET>::leaf_items() const
{
    vector<_AdbLayoutItem_impl> leaves;
    append_leaf_items(leaves);
    return leaves;
}

template<bool e, typename T_OFFSET>
bool _AdbLayoutItem_impl<e, T_OFFSET>::names_match(const string& name, string_view segment, bool isCaseSensitive)
{
    if (name.size() != segment.size())
    {
        return false;
    }
    if (isCaseSensitive)
    {
        return name == segment;
    }
    return equal(name.begin(), name.end(), segment.begin(),
                 [](char c, char lowered)
                 { return static_cast<char>(tolower(static_cast<unsigned char>(c))) == lowered; });
}

template<bool e, typename T_OFFSET>
bool _AdbLayoutItem_impl<e, T_OFFSET>::element_matches(const AdbLayoutTree* item,
                                                       string_view segment,
                                                       bool isCaseSensitive,
                                                       uint32_t& index)
{
    const typename AdbLayoutTree::InstanceRareData* rare = item->find_rare_data();
    if (!item->is_array_level() || (rare && rare->name_override))
    {
        index = 0;
        return names_match(item->get_field_name(), segment, isCaseSensitive);
    }
    const string& name = item->fieldDesc->name;
    if (segment.size() < name.size() + 3 || segment[name.size()] != '[' || segment.back() != ']' ||
        !names_match(name, segment.substr(0, name.size()), isCaseSensitive))
    {
        return false;
    }
    string_view digits = segment.substr(name.size() + 1, segment.size() - name.size() - 2);
    if (digits.empty() || (digits.size() > 1 && digits[0] == '0'))
    {
        return false;
    }
    uint64_t value = 0;
    for (char digit : digits)
    {
        if (digit < '0' || digit > '9')
        {
            return false;
        }
        value = value * 10 + static_cast<uint64_t>(digit - '0');
        if (value > numeric_limits<uint32_t>::max())
        {
            return false;
        }
    }
    uint32_t low_bound = item->fieldDesc->lowBound;
    bool bounded = item->is_static_array() || (item->_layout_flags & AdbLayoutTree::FIRST_ELEMENT_ONLY);
    if (value < low_bound || (bounded && value - low_bound >= item->static_length()))
    {
        return false;
    }
    index = static_cast<uint32_t>(value - low_bound);
    return true;
}

template<bool e, typename T_OFFSET>
_AdbLayoutItem_impl<e, T_OFFSET> _AdbLayoutItem_impl<e, T_OFFSET>::child_named(string_view name,
                                                                               bool isCaseSensitive) const
{
    for (AdbLayoutTree* sub_item : _item->subItems)
    {
        uint32_t index = 0;
        if (!element_matches(sub_item, name, isCaseSensitive, index))
        {
            continue;
        }
        _AdbLayoutItem_impl element = child(sub_item, index);
        if (!sub_item->is_excluded(element._indices))
        {
            return element;
        }
    }
    return _AdbLayoutItem_impl();
}

template<bool e, typename T_OFFSET>
_AdbLayoutItem_impl<e, T_OFFSET> _AdbLayoutItem_impl<e, T_OFFSET>::child_by_path(const string& path,
                                                                                 bool isCaseSensitive) const
{
    if (path.empty())
    {
        return *this;
    }
    string lowered;
    string_view rest(path);
    if (!isCaseSensitive)
    {
        lowered = Algorithm::to_lower_copy(path);
        rest = lowered;
    }
    _AdbLayoutItem_impl current = *this;
    while (true)
    {
        if (!rest.empty() && rest.front() == '.')
        {
            rest.remove_prefix(1);
        }
        size_t separator = rest.find('.');
        current = current.child_named(rest.substr(0, separator), isCaseSensitive);
        if (!current || separator == string_view::npos)
        {
            return current;
        }
        rest.remove_prefix(separator + 1);
        if (rest.empty())
        {
            return current;
        }
    }
}

template<bool e, typename T_OFFSET>
_AdbLayoutItem_impl<e, T_OFFSET> _AdbLayoutItem_impl<e, T_OFFSET>::item_by_path(const string& path) const
{
    uint32_t shared_levels = 0;
    _AdbLayoutItem_impl found = _item->resolve_item_path(path, shared_levels);
    if (!found || shared_levels == 0)
    {
        return found;
    }
    LayoutIndexPath indices = found._indices;
    for (uint32_t level = 0; level < shared_levels && level < _indices.size() && level < indices.size(); level++)
    {
        indices.set(level, _indices[level]);
    }
    return _AdbLayoutItem_impl(found._item, indices);
}

template<bool e, typename T_OFFSET>
void _AdbLayoutItem_impl<e, T_OFFSET>::append_found_children(const string& name,
                                                             bool isCaseSensitive,
                                                             bool by_inst_name,
                                                             vector<_AdbLayoutItem_impl>& found) const
{
    string effName = isCaseSensitive ? name : Algorithm::to_lower_copy(name);
    if (by_inst_name || _item->isLeaf())
    {
        if (get_field_name() == name)
        {
            found.push_back(*this);
        }
    }
    else if (_item->isNode() && _item->nodeDesc->name == name)
    {
        found.push_back(*this);
    }
    vector<_AdbLayoutItem_impl> children;
    append_sub_items(children);
    for (const _AdbLayoutItem_impl& child_ref : children)
    {
        child_ref.append_found_children(effName, true, false, found);
    }
}

template<bool e, typename T_OFFSET>
vector<_AdbLayoutItem_impl<e, T_OFFSET>>
  _AdbLayoutItem_impl<e, T_OFFSET>::find_children(const string& name, bool isCaseSensitive, bool by_inst_name) const
{
    vector<_AdbLayoutItem_impl> found;
    append_found_children(name, isCaseSensitive, by_inst_name, found);
    return found;
}

template<bool e, typename T_OFFSET>
_AdbLayoutItem_impl<e, T_OFFSET> _AdbLayoutItem_impl<e, T_OFFSET>::union_selected(const uint64_t& selectorVal) const
{
    return child(_item->getUnionSelectedNodeName(selectorVal), 0);
}

template<bool e, typename T_OFFSET>
_AdbLayoutItem_impl<e, T_OFFSET> _AdbLayoutItem_impl<e, T_OFFSET>::union_selected(const string& selectorEnum) const
{
    return child(_item->getUnionSelectedNodeName(selectorEnum), 0);
}

template class _AdbLayoutItem_impl<false, uint32_t>;
template class _AdbLayoutItem_impl<true, uint32_t>;
template class _AdbLayoutItem_impl<false, uint64_t>;
template class _AdbLayoutItem_impl<true, uint64_t>;

template class _AdbLayoutTree_impl<false, uint32_t>;
template class _AdbLayoutTree_impl<true, uint32_t>;

template class _AdbLayoutTree_impl<false, uint64_t>;
template class _AdbLayoutTree_impl<true, uint64_t>;

// Explicit instantiations for member template methods - only for valid enable_if combinations
template typename enable_if<true, _AdbCondition_impl<uint32_t>*>::type
  _AdbLayoutTree_impl<true, uint32_t>::getCondition<true>();
template typename enable_if<true, _AdbCondition_impl<uint64_t>*>::type
  _AdbLayoutTree_impl<true, uint64_t>::getCondition<true>();

template typename enable_if<!false, _AdbCondition_impl<uint32_t>*>::type
  _AdbLayoutTree_impl<false, uint32_t>::getCondition<false>();
template typename enable_if<!false, _AdbCondition_impl<uint64_t>*>::type
  _AdbLayoutTree_impl<false, uint64_t>::getCondition<false>();

template typename enable_if<true, _AdbCondition_impl<uint32_t>*>::type
  _AdbLayoutTree_impl<true, uint32_t>::getArraySizeCondition<true>();
template typename enable_if<true, _AdbCondition_impl<uint64_t>*>::type
  _AdbLayoutTree_impl<true, uint64_t>::getArraySizeCondition<true>();

template typename enable_if<!false, _AdbCondition_impl<uint32_t>*>::type
  _AdbLayoutTree_impl<false, uint32_t>::getArraySizeCondition<false>();
template typename enable_if<!false, _AdbCondition_impl<uint64_t>*>::type
  _AdbLayoutTree_impl<false, uint64_t>::getArraySizeCondition<false>();

LayoutIndexPath::LayoutIndexPath(uint32_t levels)
{
    resize(levels);
}

uint32_t LayoutIndexPath::size() const
{
    return _size;
}

bool LayoutIndexPath::empty() const
{
    return _size == 0;
}

bool LayoutIndexPath::all_zero() const
{
    for (uint32_t level = 0; level < _size; level++)
    {
        if (*slot(level) != 0)
        {
            return false;
        }
    }
    return true;
}

uint32_t LayoutIndexPath::operator[](uint32_t level) const
{
    return *slot(level);
}

uint32_t LayoutIndexPath::back() const
{
    return *slot(_size - 1);
}

void LayoutIndexPath::push_back(uint32_t index)
{
    resize(_size + 1);
    *slot(_size - 1) = index;
}

void LayoutIndexPath::set(uint32_t level, uint32_t index)
{
    *slot(level) = index;
}

void LayoutIndexPath::resize(uint32_t levels)
{
    for (uint32_t level = _size; level < levels && level < INLINE_LEVELS; level++)
    {
        _inline_indices[level] = 0;
    }
    _overflow.resize(levels > INLINE_LEVELS ? levels - INLINE_LEVELS : 0, 0);
    _size = levels;
}

bool LayoutIndexPath::operator==(const LayoutIndexPath& other) const
{
    if (_size != other._size)
    {
        return false;
    }
    for (uint32_t level = 0; level < _size; level++)
    {
        if (*slot(level) != *other.slot(level))
        {
            return false;
        }
    }
    return true;
}

bool LayoutIndexPath::operator!=(const LayoutIndexPath& other) const
{
    return !(*this == other);
}

bool LayoutIndexPath::operator<(const LayoutIndexPath& other) const
{
    for (uint32_t level = 0; level < _size && level < other._size; level++)
    {
        if (*slot(level) != *other.slot(level))
        {
            return *slot(level) < *other.slot(level);
        }
    }
    return _size < other._size;
}

uint32_t* LayoutIndexPath::slot(uint32_t level)
{
    return level < INLINE_LEVELS ? &_inline_indices[level] : &_overflow[level - INLINE_LEVELS];
}

const uint32_t* LayoutIndexPath::slot(uint32_t level) const
{
    return level < INLINE_LEVELS ? &_inline_indices[level] : &_overflow[level - INLINE_LEVELS];
}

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
