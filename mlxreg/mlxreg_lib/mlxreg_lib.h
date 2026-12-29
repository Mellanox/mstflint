/*
 * Copyright (c) 2019-2021 NVIDIA CORPORATION & AFFILIATES. All rights reserved.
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
 */

#ifndef MLXREG_LIB_H
#define MLXREG_LIB_H

#include <vector>
#include <mtcr.h>
#include <adb_parser/adb_parser.h>
#include <dev_mgt/tools_dev_types.h>
#include <mft_utils/errmsg.h>
#include "mlxreg_exception.h"
#include <tools_layouts/prm_adb_db.h>

namespace mlxreg
{
typedef enum
{
    MRLS_SUCCESS = 0,
    MRLS_GENERAL
} MlxRegLibStatus;

// Abstract, to prevent creating the open-source library in an internal (MFT) scope.
// Each package creates its own library; mstflint's is _MlxRegLib_impl below.
template<bool dynamic = false>
class _MlxRegLib_abstract : public ErrMsg
{
public:
    // Type aliases based on dynamic template parameter
    using Adb = _Adb_impl<dynamic, uint32_t>;
    using AdbLayoutTree = _AdbLayoutTree_impl<dynamic, uint32_t>;
    using AdbInstance = _AdbInstance_impl<dynamic, uint32_t>;

    virtual ~_MlxRegLib_abstract(); // Dto'r
    /* * * * * * * * * * * * * *
     * library Getters/Setters *
     * * * * * * * * * * * * * */
    AdbLayoutTree* findAdbNode(string name);
    AdbLayoutTree* findAdbNode(uint64_t id);
    AdbLayoutTree* getAdbTable() { return _regAccessRootNode; };
    AdbLayoutTree* get_current_node() { return _currentNode; };
    void set_current_node(string name) { _currentNode = findAdbNode(name); }
    /* * * * * * * *
     * library API *
     * * * * * * * */
    string getLastErrMsg();
    MlxRegLibStatus ThrowErrorMsgWithSyndrome(int rc);
    MlxRegLibStatus showRegisters(std::vector<string>& regs); // Return all available register names
    MlxRegLibStatus sendRegister(string regName, int method, std::vector<u_int32_t>& data);  // Send register by name
    MlxRegLibStatus sendRegister(u_int16_t regId, int method, std::vector<u_int32_t>& data); // Send register by ID
    MlxRegLibStatus sendRegister(u_int16_t regId, int method, void* data, uint32_t size);    // Send register with raw
                                                                                             // buffer
    std::vector<u_int32_t>
      generate_cmd_buffer(string regName, int method, std::vector<u_int32_t>& data); // Generate command buffer
                                                                                     // without sending
    dm_dev_id_t getDevId();
    static dm_dev_id_t getDevId(mfile* mf);
    static bool isDeviceSupported(mfile* mf);
    static void isAccessRegisterSupported(mfile* mf);
    static void handle_buffer_endianness(void* buffer, uint32_t size);
    bool isAccessRegisterGMPSupported(maccess_reg_method_t reg_method);
    bool isIBDevice();
    MlxRegLibStatus dumpRegisterData(string output_file_name, std::vector<u_int32_t>& data);

protected:
    /* Functions */
    _MlxRegLib_abstract() {} // a derived library calls init() in its constructor, so that its overrides run
    void init(mfile* mf, string extAdbFile, bool isExternal, PrmAdbType deviceType);
    bool isRegSizeSupported(string regName);
    int sendMaccessReg(u_int16_t regId, int method, std::vector<u_int32_t>& data);
    int sendMaccessReg(u_int16_t regId, int method, void* data, uint32_t size);
    void initAdb(string extAdbFile, PrmAdbType deviceType);
    // Loads the register DB when no ADB file is given; each library defines it, so MlxRegLib cannot be created.
    virtual void loadEmbeddedAdb(PrmAdbType deviceType) = 0;

    /* Data Members */
    mfile* _mf;
    static map<dm_dev_id_t, Adb*> _adbDBs;
    static const int RETRIES_COUNT;
    static const int SLEEP_INTERVAL;
    Adb* _adb{nullptr};
    AdbLayoutTree* _regAccessRootNode{nullptr};
    AdbInstance _regAccessUnionNode;
    std::map<string, u_int64_t> _regAccessMap;
    AdbLayoutTree* _currentNode{nullptr};
    std::map<string, AdbLayoutTree*> _layoutCache;
    bool _isExternal;
};

// mstflint's library: no register DB is built in, so it needs an ADB file.
template<bool dynamic = false>
class _MlxRegLib_impl : public _MlxRegLib_abstract<dynamic>
{
public:
    _MlxRegLib_impl(mfile* mf,
                    string extAdbFile,
                    bool isExternal = true,
                    PrmAdbType deviceType = PrmAdbType::PRM_ADB_TYPE_UNKNOWN);

protected:
    void loadEmbeddedAdb(PrmAdbType deviceType) override;
};

// Type aliases
using MlxRegLib = _MlxRegLib_abstract<true>;

} // namespace mlxreg
#endif /* MLXREG_LIB_H */
