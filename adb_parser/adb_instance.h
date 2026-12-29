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

#ifndef ADB_INSTANCE_H
#define ADB_INSTANCE_H

#include "adb_xmlCreator.h"
#include "adb_condition.h"

#include <map>
#include <memory>
#include <set>
#include <string>
#if __cplusplus >= 201703L
#include <string_view>
#elif defined(__has_include)
#if __has_include(<experimental/string_view>)
#include <experimental/string_view>
#define ADB_EXPERIMENTAL_STRING_VIEW
#else
#include <string_view>
#endif
#else
#include <experimental/string_view>
#define ADB_EXPERIMENTAL_STRING_VIEW
#endif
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
class _AdbLayoutItem_impl;

template<bool eval_expr, typename T_OFFSET>
class _Adb_impl;

class LayoutIndexPath
{
public:
    LayoutIndexPath() = default;
    explicit LayoutIndexPath(uint32_t levels);

    uint32_t size() const;
    bool empty() const;
    bool all_zero() const;
    uint32_t operator[](uint32_t level) const;
    uint32_t back() const;
    void push_back(uint32_t index);
    void set(uint32_t level, uint32_t index);
    void resize(uint32_t levels);
    bool operator==(const LayoutIndexPath& other) const;
    bool operator!=(const LayoutIndexPath& other) const;
    bool operator<(const LayoutIndexPath& other) const;

private:
    static constexpr uint32_t INLINE_LEVELS = 8;

    uint32_t* slot(uint32_t level);
    const uint32_t* slot(uint32_t level) const;

    uint32_t _size{0};
    uint32_t _inline_indices[INLINE_LEVELS]{};
    vector<uint32_t> _overflow{};
};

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
class _AdbLayoutTree_impl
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

    struct ExclusionRule
    {
        vector<pair<uint32_t, vector<uint32_t>>> level_indices{};
        vector<uint32_t> own_indices{};
    };

    struct InstanceRareData
    {
        unique_ptr<string> name_override{};
        map<LayoutIndexPath, AttrsMap> element_attrs{};
        vector<ExclusionRule> exclusion_rules{};
        LayoutIndexPath selector_indices{};
    };

    struct InstanceExtras
    {
        unique_ptr<InstanceRareData> rare{};
        string full_path{};
    };

public:
    using AdbLayoutItem = _AdbLayoutItem_impl<eval_expr, T_OFFSET>;

    // Methods
    _AdbLayoutTree_impl() = default;
    _AdbLayoutTree_impl(AdbField* i_fieldDesc,
                        AdbNode* i_nodeDesc,
                        _AdbLayoutTree_impl<eval_expr, T_OFFSET>* i_parent,
                        map<string, string> vars,
                        unsigned char adabe_version = 1,
                        bool optimize_time = false,
                        bool stop_on_partition = false,
                        PartitionTree* next_partition_tree = nullptr,
                        bool path_array_wildcards = false);
    ~_AdbLayoutTree_impl();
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
    void set_field_name(const string& name);
    void set_offset(T_OFFSET new_offset);
    void init_root_name(const string& name, bool store_full_path);
    bool isLeaf();
    bool isUnion();
    bool isStruct();
    bool isNode();
    T_OFFSET get_array_size();
    bool isPartOfArray();
    bool isReserved();
    bool isEnumExists();
    bool enumToInt(const string& name, uint64_t& val); // false means no enum value found
    bool intToEnum(uint64_t val, string& valName);     // false means no enum name found
    map<string, uint64_t> getEnumMap();
    vector<uint64_t> getEnumValues();
    bool operator<(const _AdbLayoutTree_impl<eval_expr, T_OFFSET>& other);
    bool isConditionalNode();
    bool containsDynamicArray();
    bool isConditionValid(map<string, string>* valuesMap);
    // DB like access methods
    [[nodiscard]] AdbLayoutItem child_by_path(const string& path, bool isCaseSensitive = true);
    [[nodiscard]] AdbLayoutItem item_by_path(const string& path);
    [[nodiscard]] vector<AdbLayoutItem>
      find_children(const string& name, bool isCaseSensitive = true, bool by_inst_name = false);
    _AdbLayoutTree_impl<eval_expr, T_OFFSET>* get_root();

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

    [[nodiscard]] vector<AdbLayoutItem> leaf_items();

    void traverse_layout(const string& path,
                         T_OFFSET offset_shift,
                         const uint8_t* buffer,
                         uint32_t buffer_size,
                         bool (*func)(const string&, uint64_t, uint64_t, const AdbLayoutItem&, void*),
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
    vector<_AdbLayoutTree_impl<eval_expr, T_OFFSET>*> subItems{};
    AdbField* fieldDesc{nullptr};
    AdbNode* nodeDesc{nullptr};
    _AdbLayoutTree_impl<eval_expr, T_OFFSET>* parent{nullptr};
    _AdbLayoutTree_impl<eval_expr, T_OFFSET>* unionSelector{nullptr}; // For union instances only
    InstOpsProperties inst_ops_props{};
    AdbField* _max_leaf{nullptr}; // for DS alignment check
    LayoutPartitionProps* partition_props{nullptr};

private:
    friend class _AdbLayoutItem_impl<eval_expr, T_OFFSET>;
    friend class _Adb_impl<eval_expr, T_OFFSET>;

    struct TraversalState
    {
        const uint8_t* buffer;
        uint32_t buffer_size;
        bool (*func)(const string&, uint64_t, uint64_t, const AdbLayoutItem&, void*);
        void* context;
        T_OFFSET base_shift;
        bool evaluate_conditions;
        bool handle_enums;
        bool full_path;
        bool allow_multiple_exceptions;
        bool stop;
    };

    static constexpr uint8_t SORT_EXPANDED_CHILDREN = 0x1;
    static constexpr uint8_t HAS_ELEMENT_ATTRS = 0x2;
    static constexpr uint8_t HAS_EXCLUSION_RULES = 0x4;
    static constexpr uint8_t HAS_VALIDITY_RULE = 0x8;
    static constexpr uint8_t VALIDITY_RULE_ON_PATH = 0x10;
    static constexpr uint8_t FIRST_ELEMENT_ONLY = 0x20;

    unique_ptr<InstanceExtras> _extras{};
    InstancePropertiesMask inst_props{};
    InstancePropertiesMask _invalid_ancestor_props{};
    uint8_t _array_depth{0};
    uint8_t _layout_flags{0};
    uint8_t _selector_shared_levels{0};
    T_OFFSET offset{0xffffffff}; // Global offset in bits (Relative to 0) todo: put static cast

    static const string EMPTY_NAME;
    static bool _big_endian_arr;

    T_OFFSET calcArrOffset(uint8_t align = 32);
    void apply_access_attrs(InstancePropertiesMask& props, unsigned char adabe_version);
    bool is_array_level() const;
    bool is_static_array() const;
    uint32_t static_length() const;
    T_OFFSET element_offset_in(T_OFFSET parent_offset, uint32_t index) const;
    T_OFFSET offset_at(const LayoutIndexPath& indices) const;
    void update_children_order();
    InstanceExtras& extras();
    InstanceRareData& rare_data();
    const InstanceRareData* find_rare_data() const;
    void add_exclusion_rule(ExclusionRule rule);
    bool is_excluded(const LayoutIndexPath& indices) const;
    static uint32_t shared_array_levels(const _AdbLayoutTree_impl<eval_expr, T_OFFSET>* first,
                                        const _AdbLayoutTree_impl<eval_expr, T_OFFSET>* second);
    const string& get_field_name() const;
    string fullName(size_t skipLevel = 0);
    _AdbLayoutTree_impl<eval_expr, T_OFFSET>* getUnionSelectedNodeName(const uint64_t& selectorVal);
    _AdbLayoutTree_impl<eval_expr, T_OFFSET>* getUnionSelectedNodeName(const string& selectorEnum);
    AdbLayoutItem resolve_item_path(const string& path, uint32_t& shared_levels);
    AdbLayoutItem find_item_dfs(const string& path);
    string getInstanceAttr(const string& attrName) const;
    bool getInstanceAttr(const string& attrName, string& value);
    LayoutItemAttrsMap::iterator getInstanceAttrIterator(const string& attrName);
    void setInstanceAttr(const string& attrName, const string& attrValue);
    const string& stored_full_path() const;
    T_OFFSET array_element_offset(T_OFFSET parent_offset, uint32_t index, uint8_t align) const;
    string walk_full_name(size_t skipLevel) const;
    void append_walked_path(string& out, size_t levels) const;

    bool condition_holds(const LayoutIndexPath& context, const string& name, TraversalState& state);
    uint64_t traversed_element_count(const AdbLayoutItem* parent, TraversalState& state);
    AdbLayoutItem traversed_element(const AdbLayoutItem* parent, uint64_t index, TraversalState& state);
    AdbLayoutItem selected_member(const AdbLayoutItem& element, TraversalState& state);
    void traverse_item(const AdbLayoutItem* parent, const string& path, const string& suffix, TraversalState& state);
    void traverse_static_element(const AdbLayoutItem& parent,
                                 uint32_t index,
                                 const string& path,
                                 const string& suffix,
                                 TraversalState& state);
    bool traverse_element(const AdbLayoutItem& element,
                          uint64_t index,
                          const string& path,
                          const string& suffix,
                          TraversalState& state);
    void
      traverse_children(const AdbLayoutItem& element, const string& path, const string& suffix, TraversalState& state);
    void traverse_child(const AdbLayoutItem& element,
                        const AdbLayoutItem& child,
                        const string& path,
                        const string& suffix,
                        TraversalState& state);
};

template<bool eval_expr, typename T_OFFSET>
class _AdbLayoutItem_impl
{
    using AdbLayoutTree = _AdbLayoutTree_impl<eval_expr, T_OFFSET>;

public:
    _AdbLayoutItem_impl() = default;
    explicit _AdbLayoutItem_impl(AdbLayoutTree* item);
    _AdbLayoutItem_impl(AdbLayoutTree* item, T_OFFSET offset);
    _AdbLayoutItem_impl(AdbLayoutTree* item, const LayoutIndexPath& indices);

    explicit operator bool() const;
    bool operator==(const _AdbLayoutItem_impl& other) const;
    bool operator!=(const _AdbLayoutItem_impl& other) const;
    AdbLayoutTree* get_item() const;
    AdbLayoutTree* operator->() const;

    const LayoutIndexPath& indices() const;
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
    [[nodiscard]] _AdbLayoutItem_impl parent() const;
    [[nodiscard]] vector<_AdbLayoutItem_impl> sub_items() const;
    [[nodiscard]] vector<_AdbLayoutItem_impl> leaf_items() const;
    [[nodiscard]] _AdbLayoutItem_impl child_by_path(const string& path, bool isCaseSensitive = true) const;
    [[nodiscard]] _AdbLayoutItem_impl item_by_path(const string& path) const;
    [[nodiscard]] vector<_AdbLayoutItem_impl>
      find_children(const string& name, bool isCaseSensitive = true, bool by_inst_name = false) const;
    [[nodiscard]] _AdbLayoutItem_impl union_selected(const uint64_t& selectorVal) const;
    [[nodiscard]] _AdbLayoutItem_impl union_selected(const string& selectorEnum) const;

private:
    friend class _AdbLayoutTree_impl<eval_expr, T_OFFSET>;
    friend class _Adb_impl<eval_expr, T_OFFSET>;

    _AdbLayoutItem_impl(AdbLayoutTree* item, T_OFFSET offset, LayoutIndexPath indices);

#ifdef ADB_EXPERIMENTAL_STRING_VIEW
    using string_view = std::experimental::string_view;
#endif

    static const string& level_name(const AdbLayoutTree* level, const LayoutIndexPath& indices);
    string stored_full_name(size_t skipLevel) const;
    static bool names_match(const string& name, string_view segment, bool isCaseSensitive);
    static bool element_matches(const AdbLayoutTree* item, string_view segment, bool isCaseSensitive, uint32_t& index);

    _AdbLayoutItem_impl child(AdbLayoutTree* child_item, uint32_t index) const;
    _AdbLayoutItem_impl child_named(string_view name, bool isCaseSensitive) const;
    bool ancestors_valid() const;
    const typename AdbLayoutTree::InstancePropertiesMask& props() const;
    const AttrsMap* element_attrs() const;
    bool element_dependent_attr(const string& attrName, string& value) const;
    void append_sub_items(vector<_AdbLayoutItem_impl>& items) const;
    void append_leaf_items(vector<_AdbLayoutItem_impl>& leaves) const;
    void append_found_children(const string& name,
                               bool isCaseSensitive,
                               bool by_inst_name,
                               vector<_AdbLayoutItem_impl>& found) const;

    AdbLayoutTree* _item{nullptr};
    T_OFFSET _offset{0};
    LayoutIndexPath _indices{};
};

// TODO: try to move the function definition below to the cpp file, currently fails linkage
template<bool eval_expr, typename O>
template<bool U>
typename enable_if<U>::type _AdbLayoutTree_impl<eval_expr, O>::initInstOps()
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
typename enable_if<!U>::type _AdbLayoutTree_impl<eval_expr, O>::initInstOps()
{
    return;
}

using AdbLayoutTreeLegacy = _AdbLayoutTree_impl<false, uint32_t>;
using AdbLayoutTreeAdvLegacy = _AdbLayoutTree_impl<true, uint32_t>;
// using AdbLayoutTree = _AdbLayoutTree_impl<false, uint32_t>;
// using AdbLayoutTreeAdv = _AdbLayoutTree_impl<true, uint32_t>;

using AdbLayoutTree = _AdbLayoutTree_impl<false, uint64_t>;
using AdbLayoutTreeAdv = _AdbLayoutTree_impl<true, uint64_t>;
// using AdbLayoutTreeNew = _AdbLayoutTree_impl<false, uint64_t>;
// using AdbLayoutTreeAdvNew = _AdbLayoutTree_impl<true, uint64_t>;

using AdbLayoutItemLegacy = _AdbLayoutItem_impl<false, uint32_t>;
using AdbLayoutItemAdvLegacy = _AdbLayoutItem_impl<true, uint32_t>;
using AdbLayoutItem = _AdbLayoutItem_impl<false, uint64_t>;
using AdbLayoutItemAdv = _AdbLayoutItem_impl<true, uint64_t>;

template<bool eval_expr, typename T_OFFSET>
using _AdbInstance_impl = _AdbLayoutItem_impl<eval_expr, T_OFFSET>;
using AdbInstanceLegacy = AdbLayoutItemLegacy;
using AdbInstanceAdvLegacy = AdbLayoutItemAdvLegacy;
using AdbInstance = AdbLayoutItem;
using AdbInstanceAdv = AdbLayoutItemAdv;

// Constants Definitions
template<bool e, typename O>
const char _AdbLayoutTree_impl<e, O>::path_seperator{'.'};
template<bool e, typename O>
const mstflint::common::regex::regex _AdbLayoutTree_impl<e, O>::EXP_PATTERN{"\\s*([a-zA-Z0-9_]+)=((\\$\\(.*?\\)|\\S+|$)*)\\s*"};
template<bool e, typename O>
const mstflint::common::regex::regex _AdbLayoutTree_impl<e, O>::SINGLE_EXPR_PATTERN{"^([^\\$]*)(\\$\\(([^)]+)\\))(.*)$"};
template<bool e, typename O>
const mstflint::common::regex::regex _AdbLayoutTree_impl<e, O>::SINGLE_VAR_PATTERN{"^[a-zA-Z_][a-zA-Z0-9_]*$"};
template<bool e, typename O>
const mstflint::common::regex::regex _AdbLayoutTree_impl<e, O>::VAR_IN_EXPR_PATTERN{"[a-zA-Z_][a-zA-Z0-9_]*"};
template<bool e, typename O>
const string _AdbLayoutTree_impl<e, O>::EMPTY_NAME{};
template<bool e, typename O>
bool _AdbLayoutTree_impl<e, O>::_big_endian_arr{false};

#endif
