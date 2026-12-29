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

#ifndef ADB_INSTANCE_H
#define ADB_INSTANCE_H

#include "adb_xmlCreator.h"
#include "adb_condition.h"

#include <map>
#include <memory>
#include <set>
#include <string>
#include <vector>
#include <iterator>

#include <type_traits>

using namespace std;
using namespace xmlCreator;

typedef map<string, string> AttrsMap;

template<typename T_OFFSET>
class AdbField_impl;

template<typename T_OFFSET>
class AdbFieldLarge_impl;

template<typename T_OFFSET>
class AdbNode_impl;

template<typename T_OFFSET>
class AdbNodeLarge_impl;

struct PartitionTree;

template<bool eval_expr, typename T_OFFSET>
class _LayoutItemRef_impl;

class LayoutItemAttrsMap
{
public:
    class iterator
    {
    public:
        using value_type = pair<const string, string>;
        using difference_type = std::ptrdiff_t;
        using pointer = value_type*;
        using reference = value_type&;
        using iterator_category = bidirectional_iterator_tag;

        explicit iterator(LayoutItemAttrsMap& container, AttrsMap::iterator current, bool past_layout_specific = false);

        iterator(const iterator& other) = default;

        iterator() = default;
        iterator& operator=(const iterator& other) = default;

        reference operator*() const;
        pointer operator->();

        iterator& operator++();
        iterator operator++(int);
        iterator& operator--();
        iterator operator--(int);

        bool operator==(const iterator& rhs) const;
        bool operator!=(const iterator& rhs) const;

    private:
        void advance_internal();
        void regress_internal();

        LayoutItemAttrsMap* _container;
        AttrsMap::iterator _current;
        bool _layout_specific_end;
    };

    using value_type = AttrsMap::value_type;

    LayoutItemAttrsMap(AttrsMap& field_desc_attrs);
    LayoutItemAttrsMap(LayoutItemAttrsMap& field_desc_attrs) = default;
    LayoutItemAttrsMap& operator=(const LayoutItemAttrsMap& other);

    iterator begin();
    iterator& end();

    // string at(const string& key);
    // const string& at(const string& key ) const;

    iterator find(const string& key);
    bool contains(const string& key);

    // pair<iterator, bool> insert(const value_type& value);

    string& operator[](const string& key);

private:
    AttrsMap _layout_specific_attrs{};
    AttrsMap& _field_desc_attrs;
    set<string> _overriden{};
    iterator _end{*this, _field_desc_attrs.end(), true};
};

template<bool eval_expr = false, typename T_OFFSET = uint32_t>
class _AdbInstance_impl
{
    using AdbNode = AdbNode_impl<T_OFFSET>;
    using AdbField = AdbField_impl<T_OFFSET>;

    using AdbNodeLarge = AdbNodeLarge_impl<T_OFFSET>;
    using AdbFieldLarge = AdbFieldLarge_impl<T_OFFSET>;

    using AdbCondition = _AdbCondition_impl<T_OFFSET>;

    struct InstOpsPropertiesBasic
    {
        LayoutItemAttrsMap* instAttrsMap{nullptr}; // Attributes after evaluations and array expanding
    };

    struct InstOpsPropertiesExtended
    {
        LayoutItemAttrsMap* instAttrsMap{nullptr}; // Attributes after evaluations and array expanding
        AttrsMap varsMap{};                        // all variables relevant to this item after evaluation
        AdbCondition condition{};
        AdbCondition conditionalSize{}; // for dynamic arrays
    };

    using InstOpsProperties = typename conditional<eval_expr, InstOpsPropertiesExtended, InstOpsPropertiesBasic>::type;

    struct InstancePropertiesMask
    {
        unsigned char is_semaphore : 1, access_r : 1, access_w : 1, valid_array_index : 1, is_index : 1, is_op : 1;

        InstancePropertiesMask()
        {
            is_semaphore = 0;
            access_r = 1;
            access_w = 1;
            valid_array_index = 1;
            is_index = 0;
            is_op = 0;
        }
    };

    struct LayoutPartitionProps
    {
        PartitionTree* partition_tree;

        LayoutPartitionProps(PartitionTree* tree);
    };

    struct InstanceStrings
    {
        unique_ptr<string> name_override{};
        string full_path{};
    };

public:
    using Ref = _LayoutItemRef_impl<eval_expr, T_OFFSET>;

    // Methods
    _AdbInstance_impl() = default;
    _AdbInstance_impl(AdbField* i_fieldDesc,
                      AdbNode* i_nodeDesc,
                      u_int32_t i_arrIdx,
                      _AdbInstance_impl<eval_expr, T_OFFSET>* i_parent,
                      map<string, string> vars,
                      unsigned char adabe_version = 1,
                      bool optimize_time = false,
                      bool stop_on_partition = false,
                      PartitionTree* next_partition_tree = nullptr,
                      bool path_array_wildcards = false);
    ~_AdbInstance_impl();
    void init_props(unsigned char adabe_version);

    T_OFFSET get_size() const;
    T_OFFSET get_max_leaf_size() const;
    void update_max_leaf();

    static void set_big_endian_arr(bool big_endian_arr);
    T_OFFSET element_offset(uint32_t index) const;
    const string& element_name(uint32_t index) const;
    bool is_valid_index(uint32_t index) const;
    bool stop_on_partition() const;

    template<bool U = eval_expr>
    typename enable_if<U>::type eval_expressions(AttrsMap& i_vars);

    template<bool U = eval_expr>
    typename enable_if<!U>::type eval_expressions(AttrsMap& i_vars);

    static string evalExpr(string expr, AttrsMap* vars);
    static string addPathSuffixForArraySupport(string path);
    // TODO(#5385215): leaves the public API once the consumers use LayoutItemRef::get_field_name()
    const string& get_field_name() const;
    void set_field_name(const string& name);
    void set_offset(T_OFFSET new_offset);
    void init_root_name(const string& name, bool store_full_path);
    bool isLeaf();
    bool isUnion();
    bool isStruct();
    bool isNode();
    T_OFFSET get_array_size();
    bool isPartOfArray();
    // TODO(#5385215): leaves the public API once the consumers use LayoutItemRef::fullName()
    string fullName(size_t skipLevel = 0);
    bool isReserved();
    // TODO(#5385215): the validity and access flags leave the public API once the consumers use the LayoutItemRef ones
    bool is_valid_array_index() const;
    bool is_semaphore() const;
    bool is_ro() const;
    bool is_wo() const;
    bool is_index() const;
    bool is_op() const;
    bool isEnumExists();
    // TODO(#5385215): dwordAddr() and startBit() are removed once the consumers use the LayoutItemRef ones
    T_OFFSET dwordAddr(uint8_t alignment = 32);
    uint32_t startBit(uint8_t alignment = 32);
    bool enumToInt(const string& name, uint64_t& val); // false means no enum value found
    bool intToEnum(uint64_t val, string& valName);     // false means no enum name found
    map<string, uint64_t> getEnumMap();
    vector<uint64_t> getEnumValues();
    // TODO(#5385215): both leave the public API once the consumers use LayoutItemRef::union_selected(); the traversal
    // keeps them
    _AdbInstance_impl<eval_expr, T_OFFSET>* getUnionSelectedNodeName(const uint64_t& selectorVal);
    _AdbInstance_impl<eval_expr, T_OFFSET>* getUnionSelectedNodeName(const string& selectorEnum);
    bool operator<(const _AdbInstance_impl<eval_expr, T_OFFSET>& other);
    bool isConditionalNode();
    bool containsDynamicArray();
    bool isConditionValid(map<string, string>* valuesMap);
    // DB like access methods
    // TODO(#5385215): leaves the public API once the consumers use child_by_path(); createLayout keeps it
    _AdbInstance_impl<eval_expr, T_OFFSET>* getChildByPath(const string& path, bool isCaseSensitive = true);
    // TODO(#5385215): leaves the public API once the consumers use item_by_path(); condition binding keeps it
    _AdbInstance_impl<eval_expr, T_OFFSET>* get_layout_item_by_path(const std::string& path);
    // TODO(#5385215): removed once the consumers use find_children()
    vector<_AdbInstance_impl<eval_expr, T_OFFSET>*>
      findChild(const string& name, bool isCaseSensitive = true, bool by_inst_name = false);
    [[nodiscard]] Ref child_by_path(const string& path, bool isCaseSensitive = true);
    [[nodiscard]] Ref item_by_path(const string& path);
    [[nodiscard]] vector<Ref> find_children(const string& name, bool isCaseSensitive = true, bool by_inst_name = false);
    _AdbInstance_impl<eval_expr, T_OFFSET>* get_root();
    string getInstanceAttr(const string& attrName) const;
    bool getInstanceAttr(const string& attrName, string& value);
    LayoutItemAttrsMap::iterator getInstanceAttrIterator(const string& attrName);
    void setInstanceAttr(const string& attrName, const string& attrValue);

    template<bool U = eval_expr>
    typename enable_if<U>::type setVarsMap(const string& attrName, const string& attrValue);

    template<bool U = eval_expr>
    typename enable_if<!U>::type setVarsMap(const string& attrName, const string& attrValue);

    template<bool U = eval_expr>
    typename enable_if<U>::type setVarsMap(const AttrsMap& AttrsMap);

    template<bool U = eval_expr>
    typename enable_if<!U>::type setVarsMap(const AttrsMap& AttrsMap);

    template<bool U = eval_expr>
    typename enable_if<U, AttrsMap>::type getVarsMap();

    template<bool U = eval_expr>
    typename enable_if<!U, AttrsMap>::type getVarsMap();

    template<bool U = eval_expr>
    typename enable_if<U, AdbCondition*>::type getCondition();

    template<bool U = eval_expr>
    typename enable_if<!U, AdbCondition*>::type getCondition();

    template<bool U = eval_expr>
    typename enable_if<U, AdbCondition*>::type getArraySizeCondition();

    template<bool U = eval_expr>
    typename enable_if<!U, AdbCondition*>::type getArraySizeCondition();

    // TODO(#5385215): removed once the consumers use leaf_items()
    vector<_AdbInstance_impl<eval_expr, T_OFFSET>*> getLeafFields(); // Get all leaf fields
    [[nodiscard]] vector<Ref> leaf_items();
    // TODO(#5385215): the buffer accessors are removed once the consumers use the LayoutItemRef ones
    void pushBuf(uint8_t* buf, uint64_t value);
    void pushBufLE(uint8_t* buf, uint64_t value);
    uint64_t popBuf(uint8_t* buf);
    uint64_t popBufLE(uint8_t* buf);

    // TODO(#5385215): removed once the callers use the LayoutItemRef overload below
    void traverse_layout(const string& path,
                         T_OFFSET offset_shift,
                         const uint8_t* buffer,
                         uint32_t buffer_size,
                         bool (*func)(const string&, uint64_t, uint64_t, _AdbInstance_impl<eval_expr, T_OFFSET>*, void*),
                         void* context,
                         bool evaluate_conditions = true,
                         bool handle_enums = false,
                         bool full_path = true,
                         bool allow_multiple_exceptions = false);

    void traverse_layout(const string& path,
                         T_OFFSET offset_shift,
                         const uint8_t* buffer,
                         uint32_t buffer_size,
                         bool (*func)(const string&, uint64_t, uint64_t, const Ref&, void*),
                         void* context,
                         bool evaluate_conditions = true,
                         bool handle_enums = false,
                         bool full_path = true,
                         bool allow_multiple_exceptions = false);

    template<bool U = eval_expr>
    typename enable_if<U>::type initInstOps();

    template<bool U = eval_expr>
    typename enable_if<!U>::type initInstOps();

    // FOR DEBUG
    void print(int indent = 0);

public:
    // Constants
    static const char path_seperator;
    // Built when the library loads, so exit callbacks registered later can still use them.
    static const mstflint::common::regex::regex EXP_PATTERN;
    static const mstflint::common::regex::regex SINGLE_EXPR_PATTERN;
    static const mstflint::common::regex::regex SINGLE_VAR_PATTERN;
    static const mstflint::common::regex::regex VAR_IN_EXPR_PATTERN;

    // Members
    vector<_AdbInstance_impl<eval_expr, T_OFFSET>*> subItems{};
    AdbField* fieldDesc{nullptr};
    AdbNode* nodeDesc{nullptr};
    _AdbInstance_impl<eval_expr, T_OFFSET>* parent{nullptr};
    _AdbInstance_impl<eval_expr, T_OFFSET>* unionSelector{nullptr}; // For union instances only
    InstOpsProperties inst_ops_props{};
    AdbField* _max_leaf{nullptr}; // for DS alignment check
    LayoutPartitionProps* partition_props{nullptr};

private:
    unique_ptr<InstanceStrings> _strings{};

public:
    // TODO(#5385215): removed when a static array becomes one item; LayoutItemRef::arrIdx() gives the index
    uint32_t arrIdx{0};
    InstancePropertiesMask inst_props{};
    // TODO(#5385215): becomes private once the consumers use LayoutItemRef::get_offset()
    T_OFFSET offset{0xffffffff}; // Global offset in bits (Relative to 0) todo: put static cast

private:
    static const string EMPTY_NAME;
    static bool _big_endian_arr;

    T_OFFSET calcArrOffset(uint8_t align = 32);
    const string& stored_full_path() const;
    T_OFFSET array_element_offset(T_OFFSET parent_offset, uint32_t index, uint8_t align) const;
    _AdbInstance_impl<eval_expr, T_OFFSET>* find_layout_item_dfs(const std::string& path);
    string walk_full_name(size_t skipLevel) const;
    void append_walked_path(string& out, size_t levels) const;

    // TODO(#5385215): takes the LayoutItemRef callback directly once the AdbInstance* overload is removed
    void traverse_layout(const string& path,
                         T_OFFSET offset_shift,
                         const uint8_t* buffer,
                         uint32_t buffer_size,
                         bool (*func)(const string&, uint64_t, uint64_t, _AdbInstance_impl<eval_expr, T_OFFSET>*, void*),
                         void* context,
                         string suffix,
                         bool& stop,
                         bool evaluate_conditions = true,
                         bool handle_enums = false,
                         bool full_path = true,
                         bool allow_multiple_exceptions = false);
};

template<bool eval_expr, typename T_OFFSET>
class _LayoutItemRef_impl
{
    using AdbInstance = _AdbInstance_impl<eval_expr, T_OFFSET>;

public:
    _LayoutItemRef_impl() = default;
    explicit _LayoutItemRef_impl(AdbInstance* item);
    _LayoutItemRef_impl(AdbInstance* item, T_OFFSET offset);

    explicit operator bool() const;
    bool operator==(const _LayoutItemRef_impl& other) const;
    bool operator!=(const _LayoutItemRef_impl& other) const;
    AdbInstance* get_item() const;
    AdbInstance* operator->() const;

    T_OFFSET get_offset() const;
    const string& get_field_name() const;
    string fullName(size_t skipLevel = 0) const;
    uint32_t arrIdx() const;
    bool is_valid_array_index() const;
    bool is_semaphore() const;
    bool is_ro() const;
    bool is_wo() const;
    bool is_index() const;
    bool is_op() const;
    T_OFFSET dwordAddr(uint8_t alignment = 32) const;
    uint32_t startBit(uint8_t alignment = 32) const;
    void pushBuf(uint8_t* buf, uint64_t value) const;
    void pushBufLE(uint8_t* buf, uint64_t value) const;
    uint64_t popBuf(const uint8_t* buf) const;
    uint64_t popBufLE(const uint8_t* buf) const;
    string getInstanceAttr(const string& attrName) const;
    bool getInstanceAttr(const string& attrName, string& value) const;
    void setInstanceAttr(const string& attrName, const string& attrValue) const;
    [[nodiscard]] _LayoutItemRef_impl parent() const;
    [[nodiscard]] vector<_LayoutItemRef_impl> sub_items() const;
    [[nodiscard]] vector<_LayoutItemRef_impl> leaf_items() const;
    [[nodiscard]] _LayoutItemRef_impl child_by_path(const string& path, bool isCaseSensitive = true) const;
    [[nodiscard]] vector<_LayoutItemRef_impl>
      find_children(const string& name, bool isCaseSensitive = true, bool by_inst_name = false) const;
    [[nodiscard]] _LayoutItemRef_impl union_selected(const uint64_t& selectorVal) const;
    [[nodiscard]] _LayoutItemRef_impl union_selected(const string& selectorEnum) const;

private:
    // TODO(#5385215): removed when a static array becomes one item; offsets then come from the index path
    _LayoutItemRef_impl shifted(AdbInstance* item) const;

    AdbInstance* _item{nullptr};
    T_OFFSET _offset{0};
};

// TODO: try to move the function definition below to the cpp file, currently fails linkage
template<bool eval_expr, typename O>
template<bool U>
typename enable_if<U>::type _AdbInstance_impl<eval_expr, O>::initInstOps()
{
    string value;
    auto found_inst_condition = getInstanceAttr("condition", value);
    if (found_inst_condition && parent && parent->nodeDesc)
    {
        auto is_conditional = parent->nodeDesc->attrs.find("is_conditional");
        if (is_conditional != parent->nodeDesc->attrs.end() && is_conditional->second == "1")
        {
            inst_ops_props.condition.init(value);
        }
    }
    auto found_size_condition = getInstanceAttr("size_condition", value);
    if (found_size_condition)
    {
        inst_ops_props.conditionalSize.init(value);
    }
}

template<bool eval_expr, typename O>
template<bool U>
typename enable_if<!U>::type _AdbInstance_impl<eval_expr, O>::initInstOps()
{
    return;
}

using AdbInstanceLegacy = _AdbInstance_impl<false, uint32_t>;
using AdbInstanceAdvLegacy = _AdbInstance_impl<true, uint32_t>;
// using AdbInstance = _AdbInstance_impl<false, uint32_t>;
// using AdbInstanceAdv = _AdbInstance_impl<true, uint32_t>;

using AdbInstance = _AdbInstance_impl<false, uint64_t>;
using AdbInstanceAdv = _AdbInstance_impl<true, uint64_t>;
// using AdbInstanceNew = _AdbInstance_impl<false, uint64_t>;
// using AdbInstanceAdvNew = _AdbInstance_impl<true, uint64_t>;

using LayoutItemRefLegacy = _LayoutItemRef_impl<false, uint32_t>;
using LayoutItemRefAdvLegacy = _LayoutItemRef_impl<true, uint32_t>;
using LayoutItemRef = _LayoutItemRef_impl<false, uint64_t>;
using LayoutItemRefAdv = _LayoutItemRef_impl<true, uint64_t>;

// Constants Definitions
template<bool e, typename O>
const char _AdbInstance_impl<e, O>::path_seperator{'.'};
template<bool e, typename O>
const mstflint::common::regex::regex _AdbInstance_impl<e, O>::EXP_PATTERN{"\\s*([a-zA-Z0-9_]+)=((\\$\\(.*?\\)|\\S+|$)*)\\s*"};
template<bool e, typename O>
const mstflint::common::regex::regex _AdbInstance_impl<e, O>::SINGLE_EXPR_PATTERN{"^([^\\$]*)(\\$\\(([^)]+)\\))(.*)$"};
template<bool e, typename O>
const mstflint::common::regex::regex _AdbInstance_impl<e, O>::SINGLE_VAR_PATTERN{"^[a-zA-Z_][a-zA-Z0-9_]*$"};
template<bool e, typename O>
const mstflint::common::regex::regex _AdbInstance_impl<e, O>::VAR_IN_EXPR_PATTERN{"[a-zA-Z_][a-zA-Z0-9_]*"};
template<bool e, typename O>
const string _AdbInstance_impl<e, O>::EMPTY_NAME{};
template<bool e, typename O>
bool _AdbInstance_impl<e, O>::_big_endian_arr{false};

#endif
