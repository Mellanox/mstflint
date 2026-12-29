/*
 * Copyright (c) 2012-2021 NVIDIA CORPORATION & AFFILIATES. All rights reserved.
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

/*************************** _Adb_impl ***************************/
/**
 * Function: _Adb_impl::_Adb_impl
 **/

#include "adb_parser.h"
#include "adb_xml_parser.h"

#include "adb_instance.h"
#include "adb_condition.h"
#include "adb_condVar.h"
#include <iostream>
#include <sstream>
#include <algorithm>
#include "common/tools_algorithm.h"
#include "common/tools_regex.h"
#include "common/tools_utils.h"

namespace Algorithm = mstflint::common::algorithm;
namespace Regex = mstflint::common::regex;
using namespace std;
using namespace xmlCreator;

namespace
{
const string ROOT_NODE_NAME = "root";
const string XML_NODES_DEF_OPEN = "<NodesDefinition>\n";
const string XML_NODES_DEF_OPEN_V2 = "<NodesDefinition version=\"2\">\n";
const string XML_NODES_DEF_CLOSE = "</NodesDefinition>\n";

// Render a size in bits as ADB's "0xBYTES.BITS" format.
string formatAdbSize(uint32_t sizeBits)
{
    stringstream buf;
    buf << "0x" << hex << ((sizeBits >> 5) << 2) << "." << dec << (sizeBits % 32);
    return buf.str();
}
} // namespace

#if 0

int main()
{
#define ADB_FILE "path_to.adb"
    _Adb_impl adb;
    if (!adb.load(ADB_FILE, true)) {
        printf("Failed : %s\n", adb.getLastError().c_str());
        return 1;
    }

    try
    {
        //adb.printx(0);
        cout << "Root node: " << adb.rootNode << endl;
        _AdbLayoutTree_impl<> *root = adb.createLayout(adb.rootNode, false, NULL);
        _AdbLayoutTree_impl<> *child = root->getChildByPath("packetA.x");
        if (!child) {
            printf("can't find packetA.x\n");
            return 1;
        }

        printf("Child name: %s, addr: %s\n", child->name.c_str(), formatAddr(child->offset, child->size).c_str());

        string n1, n2;
        u_int64_t v1, v2;
        child->intToEnum(0, n1);
        child->intToEnum(1, n2);
        child->enumToInt("SET", v1);
        child->enumToInt("GET", v2);

        printf("enumName(0) = %s, enumName(1) = %s, value(SET) = %d, value(GET) = %d", n1.c_str(), n2.c_str(), v1, v2);
        //root->print();
    }
    catch (AdbException &exp)
    {
        printf("-E- %s\n", exp.what());
        return 1;
    }

    cout << endl;
    //adb.print(0);
    return 0;
}
#endif

template<bool e, typename O>
_Adb_impl<e, O>::_Adb_impl() :
    bigEndianArr(false), singleEntryArrSupp(false), _checkDsAlign(false), _enforceGuiChecks(false)
{
    _logFile = new LogFile;
}

/**
 * Function: _Adb_impl::~_Adb_impl
 **/
template<bool e, typename O>
_Adb_impl<e, O>::~_Adb_impl()
{
    // Free configs
    for (size_t i = 0; i < configs.size(); i++)
        delete configs[i];

    // Free nodes
    typename NodesMap::iterator iter;
    for (iter = nodesMap.begin(); iter != nodesMap.end(); iter++)
        delete iter->second;

    delete _logFile;
}

/**
 * Function: _Adb_impl::printAdbExceptionMap
 * This function will print the content of the _Adb_impl Exception Map
 **/
template<bool e, typename O>
string _Adb_impl<e, O>::printAdbExceptionMap()
{
    return ExceptionHolder::printAdbExceptionMap();
}

/**
 * Function: _Adb_impl::clearAdbExceptionMap
 * This function will clear the content of the _Adb_impl Exception Map
 **/
template<bool e, typename O>
void _Adb_impl<e, O>::clearAdbExceptionMap()
{
    ExceptionHolder::clearAdbExceptionMap();
}

/**
 * Function: _Adb_impl::load
 **/
template<bool e, typename O>
bool _Adb_impl<e, O>::load(string fname,
                           bool addReserved,
                           bool strict,
                           string includePath,
                           string includeDir,
                           bool enforceExtraChecks,
                           bool allowMultipleExceptions,
                           string logFileStr,
                           bool checkDsAlign,
                           bool enforceGuiChecks,
                           bool force_dword_align,
                           bool cd_mode,
                           bool variable_alignment,
                           string root_node_name)
{
    try
    {
        bool status = true;
        mainFileName = fname;
        if (allowMultipleExceptions)
        {
            AdbParser<e, O>::setAllowMultipleExceptionsTrue();
        }
        _logFile->init(logFileStr, allowMultipleExceptions);
        AdbParser<e, O> p(fname, this, root_node_name, addReserved, strict, includePath, enforceExtraChecks,
                          checkDsAlign, enforceGuiChecks, force_dword_align, cd_mode, variable_alignment);
        _checkDsAlign = checkDsAlign;
        _enforceGuiChecks = enforceGuiChecks;
        _force_dword_align = force_dword_align;
        _cd_mode = cd_mode;
        if (!p.load())
        {
            _lastError = p.getError();
            status = false;
        }
        if (status && includeDir != "")
        {
            AdbParser<e, O>::includeAllFilesInDir(&p, includeDir);
        }
        if (status && !nodesMap.size())
        {
            _lastError = "Empty project, no nodes were found";
            if (allowMultipleExceptions)
            {
                ExceptionHolder::insertNewException(ExceptionHolder::FATAL_EXCEPTION, _lastError);
            }
            status = false;
        }
        if (status)
        {
            bool checkSizeConsistency = strict ? checkInstSizeConsistency(allowMultipleExceptions) : true;
            status = status && checkSizeConsistency;
        }
        if (allowMultipleExceptions && ExceptionHolder::getNumberOfExceptions() > 0)
        {
            status = false;
        }
        return status;
    }
    catch (AdbException& er)
    {
        _lastError = er.what_s();
        if (allowMultipleExceptions)
        {
            ExceptionHolder::insertNewException(ExceptionHolder::FATAL_EXCEPTION, _lastError);
        }
        return false;
    }
    catch (AdbStopException& er)
    {
        return false;
    }
    catch (...)
    {
        _lastError = "Unknown error occurred in loading ADB";
        ExceptionHolder::insertNewException(ExceptionHolder::FATAL_EXCEPTION, _lastError);
        return false;
    }
}

/**
 * Function: _Adb_impl::loadFromString
 **/
template<bool e, typename O>
bool _Adb_impl<e, O>::loadFromString(const char* adbContents,
                                     bool addReserved,
                                     bool strict,
                                     bool enforceExtraChecks,
                                     string root_node_name)
{
    try
    {
        AdbParser<e, O> p(string(), this, root_node_name, addReserved, strict, "", enforceExtraChecks);
        mainFileName = OS_PATH_SEP;
        if (!p.loadFromString(adbContents))
        {
            _lastError = p.getError();
            return false;
        }

        if (!nodesMap.size())
        {
            _lastError = "Empty project, no nodes were found";
            return false;
        }

        return strict ? checkInstSizeConsistency() : true;
    }
    catch (AdbException& er)
    {
        _lastError = er.what_s();
        return false;
    }
    catch (AdbStopException& er)
    {
        return false;
    }
}

// Section emitters — shared by toXml, toXmlStructural, and toXmlWrapper.

template<bool e, typename O>
string _Adb_impl<e, O>::_xmlNodesDefOpen() const
{
    return this->version == "2" ? XML_NODES_DEF_OPEN_V2 : XML_NODES_DEF_OPEN;
}

template<bool e, typename O>
string _Adb_impl<e, O>::_xmlConfigsAndInfo(const string& nameOverride, const string& versionOverride)
{
    string xml;
    for (ConfigList::iterator it = configs.begin(); it != configs.end(); it++)
    {
        xml += (*it)->toXml() + "\n";
    }
    const string& name = nameOverride.empty() ? srcDocName : nameOverride;
    const string& version = versionOverride.empty() ? srcDocVer : versionOverride;
    xml += "<info source_doc_name=\"" + encodeXml(descNativeToXml(name)) + "\" source_doc_version=\"" +
           encodeXml(descNativeToXml(version)) + "\" />\n";
    return xml;
}

template<bool e, typename O>
string _Adb_impl<e, O>::_xmlInclude(const string& filename)
{
    return "<include file=\"" + encodeXml(filename) + "\" />\n";
}

template<bool e, typename O>
string _Adb_impl<e, O>::_xmlAllNodes(bool excludeRoot, const string& addPrefix, bool bigEndian)
{
    string xml;
    for (typename NodesMap::iterator it = nodesMap.begin(); it != nodesMap.end(); it++)
    {
        if (excludeRoot && it->first == ROOT_NODE_NAME)
        {
            continue;
        }
        AdbNode* node = it->second;
        xml += node->toXml(addPrefix, bigEndian) + "\n";
    }
    return xml;
}

// Emit a node (used by toXml's addRootNode synthesis for the root node and the
// grouping union node) whose fields all sit at offset 0x0.0 with subnode =
// (addPrefix + field name). Emitting via AdbNode::toXml() reuses its stable_sort,
// so field order is deterministic (offset-then-name) whatever order the caller gives.
template<bool e, typename O>
string _Adb_impl<e, O>::xmlSynthesizedNode(const string& nodeName,
                                           bool isUnion,
                                           uint32_t nodeSizeBits,
                                           const vector<pair<string, uint32_t>>& fields,
                                           const string& addPrefix)
{
    AdbNode* node = AdbNode::create_AdbNode(nodeName, nodeSizeBits, isUnion);
    if (isUnion)
    {
        node->attrs["attr_is_union"] = "1";
    }
    node->attrs["size"] = formatAdbSize(nodeSizeBits);
    for (size_t i = 0; i < fields.size(); i++)
    {
        AdbField* field =
          AdbField::create_AdbField(fields[i].first, 0, fields[i].second, false, addPrefix + fields[i].first);
        field->attrs["offset"] = "0x0.0";
        field->attrs["size"] = formatAdbSize(fields[i].second);
        node->fields.push_back(field);
    }
    string xml = node->toXml("") + "\n";
    delete node;
    return xml;
}

/**
 * Function: _Adb_impl::toXml
 **/
template<bool e, typename O>
string
  _Adb_impl<e, O>::toXml(vector<string> nodeNames, bool addRootNode, string rootName, string addPrefix, bool bigEndian)
{
    try
    {
        vector<string> nodeDeps;
        for (vector<string>::iterator it = nodeNames.begin(); it != nodeNames.end(); it++)
        {
            vector<string> tmp = getNodeDeps(*it);
            nodeDeps.insert(nodeDeps.end(), tmp.begin(), tmp.end());
        }
        stable_sort(nodeDeps.begin(), nodeDeps.end());
        nodeDeps.erase(unique(nodeDeps.begin(), nodeDeps.end()), nodeDeps.end());

        string xml = _xmlNodesDefOpen();
        xml += _xmlConfigsAndInfo();

        if (nodeNames.empty())
        {
            xml += _xmlAllNodes(/*excludeRoot=*/false, addPrefix, bigEndian);
        }
        else
        {
            uint32_t maxSize = 0;
            for (size_t i = 0; i < nodeDeps.size(); i++)
            {
                typename NodesMap::iterator it = nodesMap.find(nodeDeps[i]);
                if (it == nodesMap.end())
                {
                    _lastError = "Can't find node definition for: " + nodeDeps[i];
                    return "";
                }

                AdbNode* node = it->second;
                xml += node->toXml(addPrefix, bigEndian) + "\n\n";

                maxSize = TOOLS_MAX(node->get_size(), maxSize);
            }

            if (addRootNode)
            {
                xml += xmlSynthesizedNode(ROOT_NODE_NAME, /*isUnion=*/false, maxSize, {{rootName, maxSize}}, addPrefix);
                xml += "\n";
                // Missing names were already rejected by the nodeDeps loop
                // above; skipping here is a belt-and-braces guard, not an
                // expected code path.
                vector<pair<string, uint32_t>> unionFields;
                unionFields.reserve(nodeNames.size());
                for (size_t i = 0; i < nodeNames.size(); i++)
                {
                    typename NodesMap::iterator it = nodesMap.find(nodeNames[i]);
                    if (it != nodesMap.end())
                    {
                        unionFields.emplace_back(nodeNames[i], it->second->get_size());
                    }
                }
                xml += xmlSynthesizedNode(addPrefix + rootName, /*isUnion=*/true, maxSize, unionFields, addPrefix);
            }
        }

        xml += XML_NODES_DEF_CLOSE;
        return xml;
    }
    catch (AdbException& exp)
    {
        _lastError = exp.what_s();
        return "";
    }
}

template<bool e, typename O>
string _Adb_impl<e, O>::toXmlStructural()
{
    try
    {
        string xml = _xmlNodesDefOpen();
        xml += _xmlAllNodes(/*excludeRoot=*/true, /*addPrefix=*/"", /*bigEndian=*/false);
        xml += XML_NODES_DEF_CLOSE;
        return xml;
    }
    catch (AdbException& exp)
    {
        _lastError = exp.what_s();
        return "";
    }
}

template<bool e, typename O>
string _Adb_impl<e, O>::toXmlWrapper(string includeFilename, string sourceDocName, string sourceDocVersion)
{
    try
    {
        string xml = _xmlNodesDefOpen();
        xml += _xmlConfigsAndInfo(sourceDocName, sourceDocVersion);
        if (!includeFilename.empty())
        {
            xml += _xmlInclude(includeFilename);
        }
        typename NodesMap::iterator root_it = nodesMap.find(ROOT_NODE_NAME);
        if (root_it != nodesMap.end())
        {
            xml += root_it->second->toXml(/*addPrefix=*/"", /*bigEndian=*/false) + "\n";
        }
        xml += XML_NODES_DEF_CLOSE;
        return xml;
    }
    catch (AdbException& exp)
    {
        _lastError = exp.what_s();
        return "";
    }
}

/**
 * Function: _Adb_impl::addMissingNodes
 **/

template<bool e, typename O>
void _Adb_impl<e, O>::addMissingNodes(int depth, bool allowMultipleExceptions)
{
    try
    {
        typename NodesMap::iterator it;
        for (it = nodesMap.begin(); it != nodesMap.end(); it++)
        {
            AdbNode* nodeDesc = it->second;
            for (size_t i = 0; (depth == -1 || depth > 0) && i < nodeDesc->fields.size(); i++)
            {
                AdbField* fieldDesc = nodeDesc->fields[i];
                for (uint32_t i = 0; i < fieldDesc->arrayLen(); i++)
                {
                    if (fieldDesc->isStruct())
                    {
                        typename NodesMap::iterator it2 = nodesMap.find(fieldDesc->subNode);
                        if (it2 == nodesMap.end())
                        {
                            // If in ignore missing nodes mode, it should create temporary node with placeholder
                            AdbNode* tmpNode = new AdbNode;
                            tmpNode->name = fieldDesc->subNode;
                            tmpNode->set_size(fieldDesc->eSize());
                            tmpNode->desc = fieldDesc->desc + " ***MISSING NODE***";
                            tmpNode->isUnion = false;
                            tmpNode->fileName = "tempForMissingNodes.adb";
                            tmpNode->lineNumber = 0;
                            AdbField* tmpField = new AdbField;
                            tmpField->name = "placeholder";
                            tmpField->desc = "This field is part of auto generated node for missing node.";
                            tmpField->set_size(tmpNode->get_size());
                            tmpField->offset = 0;
                            tmpNode->fields.push_back(tmpField);
                            nodesMap.insert(pair<string, AdbNode*>(tmpNode->name, tmpNode));
                        }
                    }
                }
            }
        }
    }
    catch (AdbException& exp)
    {
        _lastError = exp.what_s();
        if (allowMultipleExceptions)
        {
            ExceptionHolder::insertNewException(ExceptionHolder::FATAL_EXCEPTION, _lastError);
        }
    }
    catch (...)
    {
        _lastError = "Unknown error occurred";
    }
}

template<bool e, typename O>
typename _Adb_impl<e, O>::PathPart
  _Adb_impl<e, O>::parse_missing_son_part(const string& part, const string& ranges_str, bool allowMultipleExceptions)
{
    PathPart result;
    result.first = part;
    string error_message;

    if (!ranges_str.empty())
    {
        vector<string> ranges;
        Algorithm::split(ranges, ranges_str, Algorithm::is_any_of(","));
        for (auto& range : ranges)
        {
            Algorithm::trim(range);

            // Validate that range is not empty after trimming (throw if field[,2] or field[1,,3])
            if (range.empty())
            {
                error_message =
                  "Failed to parse missing_sons attribute: empty range in '" + part + "[" + ranges_str + "]'";
                ExceptionHolder::handle_exception(allowMultipleExceptions, error_message,
                                                  ExceptionHolder::WARN_EXCEPTION);
                break;
            }

            size_t colon_pos = range.find(':');
            try
            {
                if (colon_pos != string::npos)
                {
                    // Parse range format: start:end
                    string start_str = range.substr(0, colon_pos);
                    string end_str = range.substr(colon_pos + 1);

                    // Validate that both start and end parts are not empty
                    // Example: field[:5] or field[3:] or field[:]
                    if (start_str.empty() || end_str.empty())
                    {
                        error_message =
                          "Failed to parse missing_sons attribute: invalid range '" + part + "[" + range + "]'";
                        ExceptionHolder::handle_exception(allowMultipleExceptions, error_message,
                                                          ExceptionHolder::WARN_EXCEPTION);
                        break;
                    }

                    // Parse and validate that entire strings are consumed
                    size_t start_idx = 0;
                    size_t end_idx = 0;
                    uint32_t start = stoul(start_str, &start_idx);
                    uint32_t end = stoul(end_str, &end_idx);

                    // Validate that the entire string was parsed and start <= end
                    // Examples: field[1a:5] or field[1:5b] or field[3:2] or field[1-5]
                    if (start_idx != start_str.length() || end_idx != end_str.length() || start > end)
                    {
                        error_message =
                          "Failed to parse missing_sons attribute: invalid range '" + part + "[" + range + "]'";
                        ExceptionHolder::handle_exception(allowMultipleExceptions, error_message,
                                                          ExceptionHolder::WARN_EXCEPTION);
                        break;
                    }

                    for (uint32_t i = start; i <= end; ++i)
                    {
                        result.second.push_back(i);
                    }
                }
                else
                {
                    // Parse single index
                    size_t idx = 0;
                    uint32_t value = stoul(range, &idx);

                    // Validate that the entire string was parsed (no trailing invalid characters)
                    // Examples: field[1.] or field[5abc] or field[2-3]
                    if (idx != range.length())
                    {
                        error_message =
                          "Failed to parse missing_sons attribute: invalid index '" + part + "[" + range + "]'";
                        ExceptionHolder::handle_exception(allowMultipleExceptions, error_message,
                                                          ExceptionHolder::WARN_EXCEPTION);
                        break;
                    }

                    result.second.push_back(value);
                }
            }
            catch (const std::runtime_error&)
            {
                error_message =
                  "Failed to parse missing_sons attribute: invalid number in '" + part + "[" + range + "]'";
                ExceptionHolder::handle_exception(allowMultipleExceptions, error_message,
                                                  ExceptionHolder::WARN_EXCEPTION);
                break;
            }
            catch (const std::logic_error&)
            {
                error_message =
                  "Failed to parse missing_sons attribute: invalid number in '" + part + "[" + range + "]'";
                ExceptionHolder::handle_exception(allowMultipleExceptions, error_message,
                                                  ExceptionHolder::WARN_EXCEPTION);
                break;
            }
        }
    }
    return result;
}

template<bool e, typename O>
const Regex::regex _Adb_impl<e, O>::PATH_PART_PATTERN(
#if defined(USE_STDLIB_REGEX)
  // POSIX ERE treats '\' literally inside [...], so ']' must follow '^' unescaped.
  "(\\.)?(\\w+)(\\[([^]]*)])?(@\\([^)]*\\))?"
#else
  // ECMAScript (std::regex, e.g. FreeBSD libc++) requires '\]' inside [...] and outside.
  "(\\.)?(\\w+)(\\[([^\\]]*)\\])?(@\\([^)]*\\))?"
#endif
);

template<bool e, typename O>
vector<typename _Adb_impl<e, O>::SplittedPath> _Adb_impl<e, O>::parse_missing_sons(AdbNode& node,
                                                                                   bool allowMultipleExceptions)
{
    vector<SplittedPath> missing_sons;
    auto found_it = node.attrs.find("missing_sons");
    if (found_it != node.attrs.end() && !found_it->second.empty())
    {
        vector<string> missing_sons_paths;
        Algorithm::split(missing_sons_paths, found_it->second, Algorithm::is_any_of(" "));
        for (auto path : missing_sons_paths)
        {
            if (path.size() > 0)
            {
                SplittedPath splitted_missing_son;
                Regex::sregex_iterator it_end;
                Regex::smatch::difference_type prev_end(0);
                for (Regex::sregex_iterator it(path.begin(), path.end(), PATH_PART_PATTERN); it != it_end; ++it)
                {
                    auto& match = *it;
                    if (match.position() != prev_end)
                    {
                        string message = "Failed to parse missing_sons: invalid format '" + path + "'";
                        ExceptionHolder::handle_exception(allowMultipleExceptions, message,
                                                          ExceptionHolder::WARN_EXCEPTION);
                        return missing_sons;
                    }
                    prev_end = match.position() + match.length();

                    auto& part = match[2];
                    auto& ranges = match[4];

                    splitted_missing_son.push_back(
                      parse_missing_son_part(part.str(), ranges.str(), allowMultipleExceptions));
                }
                missing_sons.push_back(splitted_missing_son);
            }
        }
    }
    return missing_sons;
}

template<bool e, typename O>
bool _Adb_impl<e, O>::split_missing_sons(const vector<MissingSonPath>& missing_sons,
                                         AdbField& child_field,
                                         uint32_t child_level,
                                         bool array_path_wildcards,
                                         vector<ExclusionRule>& exclusion_rules,
                                         vector<MissingSonPath>& child_missing_sons)
{
    bool per_element = child_field.isArray() && child_field.array_type < AdbField::ArrayType::unlimited;
    uint32_t elements = per_element && !array_path_wildcards ? child_field.arrayLen() : 1;
    for (const MissingSonPath& missing_son : missing_sons)
    {
        if (missing_son.parts.empty() || child_field.name != missing_son.parts[0].first)
        {
            continue;
        }
        const vector<uint32_t>& indices = missing_son.parts[0].second;
        bool has_index_zero = find(indices.begin(), indices.end(), 0) != indices.end();
        if (!indices.empty() && !per_element && !has_index_zero)
        {
            continue;
        }
        bool constrains_own_level = per_element && !indices.empty();
        if (missing_son.parts.size() == 1)
        {
            ExclusionRule rule;
            rule.level_indices = missing_son.level_indices;
            if (constrains_own_level)
            {
                rule.own_indices = indices;
            }
            bool every_element = true;
            for (uint32_t i = 0; every_element && !rule.own_indices.empty() && i < elements; i++)
            {
                every_element = find(rule.own_indices.begin(), rule.own_indices.end(), i) != rule.own_indices.end();
            }
            if (rule.level_indices.empty() && every_element)
            {
                return true;
            }
            exclusion_rules.push_back(std::move(rule));
        }
        else
        {
            MissingSonPath child_missing_son;
            child_missing_son.parts.assign(missing_son.parts.begin() + 1, missing_son.parts.end());
            child_missing_son.level_indices = missing_son.level_indices;
            if (constrains_own_level)
            {
                child_missing_son.level_indices.emplace_back(child_level, indices);
            }
            child_missing_sons.push_back(std::move(child_missing_son));
        }
    }
    return false;
}

/**
 * Function: _Adb_impl::createLayout
 **/
template<bool eval_expr, typename T_OFFSET>
typename _Adb_impl<eval_expr, T_OFFSET>::AdbLayoutTree*
  _Adb_impl<eval_expr, T_OFFSET>::createLayout(string rootNodeName,
                                               int depth,
                                               bool ignoreMissingNodes,
                                               bool allowMultipleExceptions,
                                               bool optimize_time,
                                               T_OFFSET root_offset,
                                               string root_display_name,
                                               PartitionTree* partition_tree,
                                               AdbField* rootField,
                                               string ancestor_path,
                                               bool array_path_wildcards,
                                               bool strict_instance_ops,
                                               bool enable_parse_missing_sons)
{
    try
    {
        string error_message;
        // find root in nodes map
        typename NodesMap::iterator it;
        it = nodesMap.find(rootNodeName);
        if (it == nodesMap.end())
        {
            throw AdbException("Can't find definition for node \"" + rootNodeName + "\"");
        }

        AdbNode* nodeDesc = it->second;
        nodeDesc->inLayout = true && depth == -1;
        AdbLayoutTree* rootItem = new AdbLayoutTree();
        rootItem->fieldDesc = rootField;
        rootItem->nodeDesc = nodeDesc;
        rootItem->parent = nullptr;
        rootItem->init_root_name(root_display_name.empty() ? nodeDesc->name : root_display_name, optimize_time);
        rootItem->offset = root_offset;
        rootItem->initInstOps();
        AdbLayoutTree::set_big_endian_arr(bigEndianArr);

        map<string, string> emptyVars;
        _unionSelectorEvalDeffered.clear();
        _conditionInstances.clear();
        _conditionalArrays.clear();
        for (auto& nodes_it : nodesMap)
        {
            nodes_it.second->_ds_align_checked = false;
        }
        if (ignoreMissingNodes)
        {
            addMissingNodes(depth, allowMultipleExceptions);
        }

        vector<MissingSonPath> missing_sons;
        if (enable_parse_missing_sons)
        {
            for (const SplittedPath& missing_son : parse_missing_sons(*nodeDesc, allowMultipleExceptions))
            {
                missing_sons.push_back(MissingSonPath{missing_son, {}});
            }
        }

        for (size_t i = 0; (depth == -1 || depth > 0) && i < nodeDesc->fields.size(); i++)
        {
            PartitionTree* next_partition_tree = nullptr;
            if (partition_tree)
            {
                auto found_partition_tree =
                  find_if(partition_tree->sub_items.begin(), partition_tree->sub_items.end(),
                          [&nodeDesc, i](PartitionTree* si) { return si->name == nodeDesc->fields[i]->name; });
                if (found_partition_tree != partition_tree->sub_items.end())
                {
                    next_partition_tree = *found_partition_tree;
                }
            }
            createInstance(nodeDesc->fields[i], rootItem, emptyVars, depth == -1 ? -1 : depth - 1, ignoreMissingNodes,
                           enable_parse_missing_sons, missing_sons, allowMultipleExceptions, optimize_time,
                           next_partition_tree, array_path_wildcards, nodeDesc->is_ds_align_forced());
        }

        nodeDesc->inLayout = false;

        // Now set the instance attributes (override field attrs), only if this is root node instantiation
        if (depth == -1 && (rootNodeName == rootNode || !ancestor_path.empty()))
        {
            string path_prefix = string();
            if (!ancestor_path.empty())
            {
                // Remove first element if it exists
                size_t first_dot = ancestor_path.find('.');
                if (first_dot != string::npos)
                {
                    path_prefix = ancestor_path.substr(first_dot + 1);
                }
                // Add rootItem's field name
                path_prefix =
                  path_prefix.empty() ? rootItem->get_field_name() : path_prefix + "." + rootItem->get_field_name();
            }
            for (InstanceAttrs::iterator it = instAttrs.begin(); it != instAttrs.end(); it++)
            {
                string path = it->first;
                size_t idx = path.find(".");
                if (idx != string::npos)
                {
                    path = path.substr(idx + 1);
                }

                // If ancestor_th is provided, check if path starts with it and remove it
                if (!path_prefix.empty() && path.compare(0, path_prefix.length(), path_prefix) == 0)
                {
                    path = path.substr(path_prefix.length());
                    // Remove leading dot if present
                    if (!path.empty() && path[0] == '.')
                    {
                        path = path.substr(1);
                    }
                }

                AdbLayoutItem inst = AdbLayoutItem(rootItem).child_by_path(path);
                if (!inst)
                {
                    if (strict_instance_ops)
                    {
                        error_message =
                          "Can't find instance path (" + it->first + ") defined in <instance_ops> section";
                        ExceptionHolder::handle_exception(allowMultipleExceptions, error_message,
                                                          ExceptionHolder::ERROR_EXCEPTION);
                    }
                    else
                    {
                        continue;
                    }
                }

                for (AttrsMap::iterator it2 = it->second.begin(); it2 != it->second.end(); it2++)
                {
                    if (allowMultipleExceptions && !inst)
                    {
                        break;
                    }
                    inst.setInstanceAttr(it2->first, it2->second);
                }
            }
        }

        /* Evaluate unions selector fields*/
        for (typename list<AdbLayoutTree*>::iterator it = _unionSelectorEvalDeffered.begin();
             it != _unionSelectorEvalDeffered.end();
             it++)
        {
            bool foundSelector = true;
            vector<string> path;
            AdbLayoutTree* inst = *it;
            AdbLayoutItem curInst(inst);
            const string splitVal = inst->getInstanceAttr("union_selector");
            Algorithm::split(path, splitVal, Algorithm::is_any_of("."));
            for (size_t i = 0; i < path.size(); i++)
            {
                // TODO: The code below is shady, looks buggy
                if (path[i] == "#(parent)" || path[i] == "$(parent)")
                {
                    curInst = curInst.parent();
                    if (!curInst || i == path.size() - 1)
                    {
                        foundSelector = false;
                        if (rootNodeName == rootNode)
                        { // give this warning only if this root instantiation
                            if (allowMultipleExceptions)
                                cout << "allow multiple";
                            error_message = "Invalid union selector (" + inst->fullName() +
                                            "), must be a leaf field, cannot be a parent of root";
                            ExceptionHolder::handle_exception(allowMultipleExceptions, error_message,
                                                              ExceptionHolder::ERROR_EXCEPTION);
                        }
                        break;
                    }
                }
                else
                {
                    AdbLayoutItem selector = curInst.child_named(path[i], true);
                    if (!selector)
                    {
                        foundSelector = false;
                        if (rootNodeName == rootNode)
                        { // give this warning only if this root instantiation
                            error_message = "Failed to find union selector for union (" + inst->fullName() +
                                            ") Can't find field (" + path[i] + ") under (" + curInst.fullName() + ")";
                            ExceptionHolder::handle_exception(allowMultipleExceptions, error_message,
                                                              ExceptionHolder::ERROR_EXCEPTION);
                        }
                        break;
                    }
                    curInst = selector;
                }
            }

            if (foundSelector)
            {
                string selector_val;
                inst->unionSelector = curInst.get_item();
                inst->_selector_shared_levels =
                  static_cast<uint8_t>(AdbLayoutTree::shared_array_levels(inst, curInst.get_item()));
                if (!curInst.indices().all_zero())
                {
                    inst->rare_data().selector_indices = curInst.indices();
                }

                // Validate the union selector: must be an enum, must have unique
                // values (otherwise selection is ambiguous), and every subitem's
                // "selected_by" value must exist in the enum.
                if (!inst->unionSelector->isEnumExists())
                {
                    error_message = "In union (" + inst->fullName() + ") the union selector (" +
                                    inst->unionSelector->fullName() + ") is not an enum";
                    ExceptionHolder::handle_exception(allowMultipleExceptions, error_message,
                                                      ExceptionHolder::ERROR_EXCEPTION);
                }
                else
                {
                    // Build the enum map once (name -> value) for all subitem checks below.
                    map<string, uint64_t> selectorValMap = inst->unionSelector->getEnumMap();

                    // // Detect duplicate enum values — e.g. "OPT_A=0, OPT_B=0" makes the
                    // // selector ambiguous because the runtime value 0 could match either subnode.
                    // map<uint64_t, string> valueToName;
                    // for (auto it = selectorValMap.begin(); it != selectorValMap.end(); ++it)
                    // {
                    //     auto result = valueToName.insert({it->second, it->first});
                    //     if (!result.second)
                    //     {
                    //         error_message = "In union (" + inst->fullName() + ") the union selector (" +
                    //                         inst->unionSelector->fullName() + ") has duplicate enum value: '" +
                    //                         it->first + "' and '" + result.first->second + "' both map to " +
                    //                         to_string(it->second);
                    //         ExceptionHolder::handle_exception(allowMultipleExceptions, error_message,
                    //                                           ExceptionHolder::WARN_EXCEPTION, "", -1, false);
                    //     }
                    // }

                    for (size_t i = 0; i < inst->subItems.size(); i++)
                    {
                        if (inst->subItems[i]->isReserved())
                        {
                            continue;
                        }

                        // make sure all union subnodes define "selected_by" attribute
                        bool found = inst->subItems[i]->getInstanceAttr("selected_by", selector_val);
                        if (!found)
                        {
                            error_message = "In union (" + inst->fullName() + ") the union subnode (" +
                                            inst->subItems[i]->get_field_name() + ") doesn't define selection value";
                            ExceptionHolder::handle_exception(allowMultipleExceptions, error_message,
                                                              ExceptionHolder::ERROR_EXCEPTION);
                        }

                        if (selector_val == "")
                        {
                            continue;
                        }

                        // Verify the subitem's selected_by value exists in the selector enum
                        if (selectorValMap.find(selector_val) == selectorValMap.end())
                        {
                            error_message = "In union (" + inst->fullName() + ") the union subnode (" +
                                            inst->subItems[i]->get_field_name() + ") uses a selector value (" +
                                            selector_val + ") which isn't defined in the selector field (" +
                                            inst->unionSelector->fullName() + ")";
                            ExceptionHolder::handle_exception(allowMultipleExceptions, error_message,
                                                              ExceptionHolder::ERROR_EXCEPTION);
                        }
                    }
                }
            }
        }

        updateLayoutConditions(false); // Process condition instances
        updateLayoutConditions(true);  // Process conditional arrays

        if (allowMultipleExceptions && ExceptionHolder::getNumberOfExceptions() > 0)
        {
            delete rootItem;
            rootItem = NULL;
        }
        return rootItem;
    }
    catch (AdbException& exp)
    {
        _lastError = exp.what_s();
        if (allowMultipleExceptions)
        {
            ExceptionHolder::insertNewException(ExceptionHolder::FATAL_EXCEPTION, _lastError);
        }
        return nullptr;
    }
    catch (AdbStopException& er)
    {
        return nullptr;
    }
    catch (...)
    {
        _lastError = "Unknown error occurred in create layout";
        ExceptionHolder::insertNewException(ExceptionHolder::FATAL_EXCEPTION, _lastError);
        return nullptr;
    }
}

template<bool eval_expr, typename O>
template<bool U>
typename enable_if<U>::type _Adb_impl<eval_expr, O>::updateLayoutConditions(bool useConditionalArrays)
{
    // Choose which list to iterate based on the flag
    const list<AdbLayoutTree*>& instances = useConditionalArrays ? _conditionalArrays : _conditionInstances;

    for (typename list<AdbLayoutTree*>::const_iterator it = instances.begin(); it != instances.end(); it++)
    {
        // Choose which condition object to use based on the flag
        map<string, AdbCondVar>& variables = useConditionalArrays ?
                                               (*it)->inst_ops_props.conditionalSize.get_vars_map() :
                                               (*it)->inst_ops_props.condition.get_vars_map();

        AdbCondition& conditionObj =
          useConditionalArrays ? (*it)->inst_ops_props.conditionalSize : (*it)->inst_ops_props.condition;

        for (typename map<string, AdbCondVar>::iterator it2 = variables.begin(); it2 != variables.end(); it2++)
        {
            string currentName = it2->first;
            AdbCondVar* currentVar = &(it2->second);
            map<string, string>::iterator currentDefine = defines_map.find(currentName);
            if (currentDefine != defines_map.end())
            {
                currentVar->set_constant(std::stoi(currentDefine->second));
            }
            else // if it's a conditional variable
            {
                auto& search_path = currentVar->is_name_modified() ? currentVar->get_original_name() : currentName;

                uint32_t shared_levels = 0;
                AdbLayoutItem reffered_layout_item = (*it)->resolve_item_path(search_path, shared_levels);
                if (reffered_layout_item)
                {
                    currentVar->set_instance(reffered_layout_item.get_item(), reffered_layout_item.indices(),
                                             shared_levels);

                    if (reffered_layout_item->isEnumExists())
                    {
                        conditionObj.update_enum(currentName);
                    }
                }
            }
        }
    }
}

template<bool eval_expr, typename O>
template<bool U>
typename enable_if<!U>::type _Adb_impl<eval_expr, O>::updateLayoutConditions(bool useConditionalArrays)
{
    (void)useConditionalArrays;
    return;
}

template<bool eval_expr, typename O>
template<bool U>
typename enable_if<U>::type _Adb_impl<eval_expr, O>::updateConditionsLists(AdbLayoutTree* inst)
{
    // if the field has a condition attribute
    if (!inst->inst_ops_props.condition.get_condition().empty())
    {
        _conditionInstances.push_back(inst);
    }

    // if the layout item has a conditional array
    if (!inst->inst_ops_props.conditionalSize.get_condition().empty())
    {
        _conditionalArrays.push_back(inst);
    }
    return;
}

template<bool eval_expr, typename O>
template<bool U>
typename enable_if<!U>::type _Adb_impl<eval_expr, O>::updateConditionsLists(AdbLayoutTree* inst)
{
    (void)inst;
    return;
}

/**
 * Function: _Adb_impl::getNodeDeps
 **/
template<bool e, typename O>
vector<string> _Adb_impl<e, O>::getNodeDeps(string nodeName)
{
    typename NodesMap::iterator it = nodesMap.find(nodeName);
    if (it == nodesMap.end())
    {
        throw AdbException("Can't find node definition for: " + nodeName);
    }

    AdbNode* node = it->second;
    vector<string> deps(1, node->name);

    for (size_t i = 0; i < node->fields.size(); i++)
    {
        if (node->fields[i]->isStruct())
        {
            deps.push_back(node->fields[i]->subNode);
            vector<string> subDeps = getNodeDeps(node->fields[i]->subNode);
            deps.insert(deps.end(), subDeps.begin(), subDeps.end());
        }
    }

    stable_sort(deps.begin(), deps.end());
    deps.erase(unique(deps.begin(), deps.end()), deps.end());
    return deps;
}

/**
 * Function: _Adb_impl::createInstance
 **/
template<bool eval_expr, typename O>
bool _Adb_impl<eval_expr, O>::createInstance(AdbField* field,
                                             AdbLayoutTree* parent,
                                             map<string, string> vars,
                                             int depth,
                                             bool ignoreMissingNodes,
                                             bool enable_parse_missing_sons,
                                             vector<MissingSonPath> parent_missing_sons,
                                             bool allowMultipleExceptions,
                                             bool optimize_time,
                                             PartitionTree* partition_tree,
                                             bool array_path_wildcards,
                                             bool force_ds_align)
{
    string error_message;
    // Stop on exclude tree leaf
    auto stop_on_partition_tree = partition_tree && partition_tree->stop;

    if (stop_on_partition_tree)
    {
        partition_tree = prune_up(partition_tree);
    }

    AdbNode* node{nullptr};
    if (field->isStruct())
    {
        auto nodes_it = nodesMap.find(field->subNode);
        if (nodes_it == nodesMap.end())
        {
            error_message = "Can't find the definition for subnode: " + field->subNode + " of field: " + field->name;
            ExceptionHolder::handle_exception(allowMultipleExceptions, error_message, ExceptionHolder::ERROR_EXCEPTION);
        }
        else
        {
            node = nodes_it->second;
        }
    }

    auto missing_sons =
      enable_parse_missing_sons && node ? parse_missing_sons(*node, allowMultipleExceptions) : vector<SplittedPath>();

    auto ds_align_forced = force_ds_align || (node && node->is_ds_align_forced());

    if (!stop_on_partition_tree && !_checkDsAlign && force_ds_align && !field->isReserved && parent &&
        parent->nodeDesc && !parent->nodeDesc->_ds_align_checked && !parent->nodeDesc->is_ds_align_forced())
    {
        auto esize = field->ds_align_size();
        if (esize != 0 && field->offset % esize != 0)
        {
            error_message = "Field: " + field->name + " in Node: " + parent->nodeDesc->name + " offset(" +
                            to_string(field->offset) + ") is not aligned to size(" + to_string(esize) + ")";
            ExceptionHolder::handle_exception(allowMultipleExceptions, error_message, ExceptionHolder::ERROR_EXCEPTION,
                                              parent->nodeDesc->fileName, parent->nodeDesc->lineNumber);
        }
    }

    if (field->isArray())
    {
        field->build_element_names();
    }

    vector<ExclusionRule> exclusion_rules;
    vector<MissingSonPath> next_missing_sons;
    if (enable_parse_missing_sons)
    {
        if (split_missing_sons(parent_missing_sons, *field, parent->_array_depth, array_path_wildcards, exclusion_rules,
                               next_missing_sons))
        {
            return true;
        }
        for (const SplittedPath& missing_son : missing_sons)
        {
            next_missing_sons.push_back(MissingSonPath{missing_son, {}});
        }
    }

    AdbLayoutTree* inst{nullptr};
    string attr_val;
    bool found_attr;
    try
    {
        inst = new AdbLayoutTree(field, node, parent, vars, stoi(version), optimize_time, stop_on_partition_tree,
                                 partition_tree, array_path_wildcards);
    }
    catch (AdbException& exp)
    {
        delete inst;
        if (allowMultipleExceptions)
        {
            ExceptionHolder::insertNewException(ExceptionHolder::ERROR_EXCEPTION, exp.what());
            return false;
        }
        else
        {
            throw exp;
        }
    }
    for (ExclusionRule& rule : exclusion_rules)
    {
        inst->add_exclusion_rule(std::move(rule));
    }

    checkInstanceOffsetValidity(inst, parent, allowMultipleExceptions, array_path_wildcards);

    if (!stop_on_partition_tree)
    {
        /* if union and uses selecotr field add it to _unionSelectorEvalDeffered in order to defferred evaluation */
        found_attr = inst->getInstanceAttr("union_selector", attr_val);
        if (inst->isUnion() && found_attr)
        {
            _unionSelectorEvalDeffered.push_back(inst);
        }

        updateConditionsLists(inst);

        if (field->isStruct() && inst->nodeDesc && !inst->nodeDesc->fields.empty() && (depth == -1 || depth > 0))
        {
            if (inst->nodeDesc->inLayout)
            {
                delete inst;
                inst = nullptr; // Set inst to nullptr to avoid dangling pointer
                error_message = "Cyclic definition of nodes, node: " + field->name + " was already added to the layout";
                ExceptionHolder::handle_exception(false, error_message, ExceptionHolder::ERROR_EXCEPTION);
            }
            else
            {
                inst->nodeDesc->inLayout = true && depth == -1;
            }

            // // validation 2 TODO: move validation to adbXMLParser
            // if (inst->size != inst->nodeDesc->size)
            // {
            //     inst->nodeDesc->size = inst->size;
            //     /*throw AdbException("Node +(" + inst->name + ") size (" + to_string(inst->size)) +
            //      " isn't the same as its instance (" + inst->nodeDesc->name +
            //      ") (" +  to_string(inst->nodeDesc->size) + ")";*/
            // }

            for (auto it = inst->nodeDesc->fields.begin(); it != inst->nodeDesc->fields.end(); it++)
            {
                PartitionTree* next_partition_tree = nullptr;
                if (partition_tree)
                {
                    auto found_partition_tree =
                      find_if(partition_tree->sub_items.begin(), partition_tree->sub_items.end(),
                              [&it](PartitionTree* si) { return si->name == (*it)->name; });
                    if (found_partition_tree != partition_tree->sub_items.end())
                    {
                        next_partition_tree = *found_partition_tree;
                    }
                }
                createInstance(*it, inst, vars, depth == -1 ? -1 : depth - 1, ignoreMissingNodes,
                               enable_parse_missing_sons, next_missing_sons, allowMultipleExceptions, optimize_time,
                               next_partition_tree, array_path_wildcards, ds_align_forced);
            }
            inst->nodeDesc->inLayout = false;

            if ((_checkDsAlign || ds_align_forced) && inst->get_max_leaf_size() != 0 &&
                inst->get_size() % inst->get_max_leaf_size() != 0)
            {
                error_message = "Node: " + inst->nodeDesc->name + " size(" + to_string(inst->get_size()) +
                                ") is not aligned with largest leaf(" + to_string(inst->get_max_leaf_size()) + ")";
                ExceptionHolder::handle_exception(allowMultipleExceptions, error_message,
                                                  ExceptionHolder::ERROR_EXCEPTION);
            }

            if (!inst->isUnion() && inst->subItems.size() > 0)
            {
                checkChildrenOverlaps(inst, allowMultipleExceptions, array_path_wildcards);
            }

            if (!_checkDsAlign && ds_align_forced)
            {
                inst->nodeDesc->_ds_align_checked = true;
            }
        }

        inst->update_max_leaf();
    }
    if (parent)
    {
        parent->subItems.push_back(inst);
    }
    return true;
}

/**
 * Function: _Adb_impl::checkInstanceOffsetValidity
 **/
template<bool e, typename O>
void _Adb_impl<e, O>::checkInstanceOffsetValidity(AdbLayoutTree* inst,
                                                  _Adb_impl<e, O>::AdbLayoutTree* parent,
                                                  bool allowMultipleExceptions,
                                                  bool array_path_wildcards)
{
    O parent_end = parent->offset + parent->get_size();
    uint32_t elements = array_path_wildcards ? 1 : inst->static_length();
    AdbLayoutItem parent_ref(parent);
    AdbLayoutItem last = parent_ref.child(inst, elements - 1);
    bool linear = !(inst->is_static_array() && inst->fieldDesc->array_type == AdbField::ArrayType::definite &&
                    bigEndianArr && inst->fieldDesc->eSize() < 32);
    if (linear && !inst->is_excluded(last.indices()) && last.get_offset() + inst->get_size() <= parent_end)
    {
        return;
    }
    for (uint32_t i = 0; i < elements; i++)
    {
        AdbLayoutItem element = parent_ref.child(inst, i);
        if (!inst->is_excluded(element.indices()) && element.get_offset() + inst->get_size() > parent_end)
        {
            string error_message = "Field (" + element.get_field_name() + ") " +
                                   formatAddr(element.get_offset(), inst->get_size()) + " crosses its parent node (" +
                                   parent->get_field_name() + ") " + formatAddr(parent->offset, parent->get_size()) +
                                   " boundaries";
            ExceptionHolder::handle_exception(allowMultipleExceptions, error_message, ExceptionHolder::ERROR_EXCEPTION);
            return;
        }
    }
}

/**
 * Function: _Adb_impl::checkChildrenOverlaps
 **/
template<bool e, typename O>
void _Adb_impl<e, O>::checkChildrenOverlaps(AdbLayoutTree* inst, bool allowMultipleExceptions, bool array_path_wildcards)
{
    vector<AdbLayoutTree*> creation_order = inst->subItems;
    stable_sort(inst->subItems.begin(), inst->subItems.end(),
                compareFieldsPtr<AdbLayoutTree>); // TODO: try to remove this shit
    inst->update_children_order();

    vector<AdbLayoutItem> elements;
    if (array_path_wildcards)
    {
        for (AdbLayoutTree* sub_item : inst->subItems)
        {
            AdbLayoutItem element(sub_item);
            if (!sub_item->is_excluded(element.indices()))
            {
                elements.push_back(element);
            }
        }
    }
    else
    {
        bool disjoint = !(inst->_layout_flags & AdbLayoutTree::SORT_EXPANDED_CHILDREN);
        for (size_t j = 0; disjoint && j + 1 < inst->subItems.size(); j++)
        {
            AdbLayoutTree* sub_item = inst->subItems[j];
            disjoint =
              inst->subItems[j + 1]->offset >= sub_item->offset + sub_item->static_length() * sub_item->get_size();
        }
        if (disjoint)
        {
            return;
        }
        AdbLayoutItem parent_ref(inst);
        for (AdbLayoutTree* sub_item : creation_order)
        {
            for (uint32_t i = 0; i < sub_item->static_length(); i++)
            {
                AdbLayoutItem element = parent_ref.child(sub_item, i);
                if (!sub_item->is_excluded(element.indices()))
                {
                    elements.push_back(element);
                }
            }
        }
        stable_sort(elements.begin(), elements.end(),
                    [](const AdbLayoutItem& first, const AdbLayoutItem& second)
                    { return first.get_offset() < second.get_offset(); });
    }

    set<AdbLayoutTree*> reported_arrays;
    for (size_t j = 0; j + 1 < elements.size(); j++)
    {
        const AdbLayoutItem& previous = elements[j];
        const AdbLayoutItem& next = elements[j + 1];
        if (next.get_offset() >= previous.get_offset() + previous->get_size())
        {
            continue;
        }
        if (next->is_static_array() && !reported_arrays.insert(next.get_item()).second)
        {
            continue;
        }
        string error_message = "Field (" + next.get_field_name() + ") (" +
                               formatAddr(next.get_offset(), next->get_size()).c_str() + ") overlaps with (" +
                               previous.get_field_name() + ") (" +
                               formatAddr(previous.get_offset(), previous->get_size()).c_str() + ")";
        ExceptionHolder::handle_exception(allowMultipleExceptions, error_message, ExceptionHolder::ERROR_EXCEPTION);
    }
}

/**
 * Function: _Adb_impl::checkInstSizeConsistency
 **/
template<bool e, typename O>
bool _Adb_impl<e, O>::checkInstSizeConsistency(bool allowMultipleExceptions)
{
    bool status = true;
    for (typename NodesMap::iterator it = nodesMap.begin(); it != nodesMap.end(); it++)
    {
        for (size_t i = 0; i < it->second->fields.size(); i++)
        {
            if (it->second->fields[i]->isStruct())
            {
                typename NodesMap::iterator iter = nodesMap.find(it->second->fields[i]->subNode);
                if (iter == nodesMap.end())
                {
                    continue;
                    /*
                     _lastError = "Can't find definition of subnode \"" + it->second->fields[i]->subNode +
                     "\" instantiated from node \"" + it->first + "\"";
                     return false;
                     */
                }
                AdbNode* node = nodesMap[it->second->fields[i]->subNode];
                if (node->get_size() != it->second->fields[i]->get_size() / it->second->fields[i]->arrayLen())
                {
                    stringstream err_stream;
                    err_stream << "Node (" << node->name << ") size 0x" << std::hex << ((node->get_size() >> 5) << 2)
                               << "." << node->get_size() % 32 << " is not consistent with the instance ("
                               << it->second->name << "->" << it->second->fields[i]->name << ") size 0x" << std::hex
                               << ((it->second->fields[i]->get_size() >> 5) << 2) << "."
                               << it->second->fields[i]->get_size() % 32;
                    _lastError = err_stream.str();
                    if (allowMultipleExceptions)
                    {
                        status = false;
                        ExceptionHolder::insertNewException(ExceptionHolder::ERROR_EXCEPTION, _lastError);
                    }
                    else
                    {
                        return false;
                    }
                }
            }
        }
    }

    return status;
}

/**
 * Function: _Adb_impl::getLastError
 **/
template<bool e, typename O>
string _Adb_impl<e, O>::getLastError()
{
    return _lastError;
}

template<bool e, typename O>
void _Adb_impl<e, O>::add_include(string fileName, string filePath, string included_from, int lineNumber)
{
    includedFiles[fileName] = IncludeFileInfo{filePath, included_from, lineNumber};
}

/**
 * Function: _Adb_impl::print
 **/
template<bool e, typename O>
void _Adb_impl<e, O>::print(int indent)
{
    cout << indentString(indent) << "Include paths: " << endl;
    for (size_t i = 0; i < includePaths.size(); i++)
        cout << indentString(indent + 1) << includePaths[i] << endl;

    cout << indentString(indent) << "Is Big Endian Arrays: " << bigEndianArr << endl;
    cout << "-------------------------------------" << endl;
    cout << indentString(indent) << "Configs: " << endl;
    for (size_t i = 0; i < configs.size(); i++)
        configs[i]->print(indent + 1);

    cout << "-------------------------------------" << endl;
    cout << indentString(indent) << "Nodes" << endl;
    typename NodesMap::iterator iter;
    for (iter = nodesMap.begin(); iter != nodesMap.end(); iter++)
        iter->second->print(indent + 1);
}

template<bool e, typename O>
PartitionTree* _Adb_impl<e, O>::prune_up(PartitionTree* partition_tree)
{
    if (partition_tree->sub_items.size() > 0)
    {
        partition_tree->stop = false;
    }
    else
    {
        auto current_tree = partition_tree;
        PartitionTree* parent_tree = current_tree->parent;
        partition_tree = nullptr;

        do
        {
            auto found = find(parent_tree->sub_items.begin(), parent_tree->sub_items.end(), current_tree);
            parent_tree->sub_items.erase(found);

            auto temp = current_tree;
            current_tree = parent_tree;
            parent_tree = current_tree->parent;
            delete temp;
        } while (parent_tree && current_tree && current_tree->sub_items.size() == 0);
    }
    return partition_tree;
}

template class _Adb_impl<false, uint32_t>;
template class _Adb_impl<false, uint64_t>;

template class _Adb_impl<true, uint32_t>;
template class _Adb_impl<true, uint64_t>;
