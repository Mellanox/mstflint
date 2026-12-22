/*
 * SPDX-FileCopyrightText: NVIDIA CORPORATION & AFFILIATES
 * Copyright (c) 2013-2026 NVIDIA CORPORATION & AFFILIATES. All rights reserved.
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

#include <algorithm>
#include <cstring>
#include <initializer_list>

#include "mft_sdk/mft_sdk_telemetry_common.hpp"

std::string TelemetryContextView::getPort() const
{
    if (!has(offsetof(MstTelemetryContext_t, label_port) + sizeof(_context.label_port)))
    {
        return std::string();
    }
    return std::string(_context.label_port, strnlen(_context.label_port, MST_TELEMETRY_PORT_MAX_LENGTH));
}

MstTelemetryPortType TelemetryContextView::getPortType() const
{
    if (!has(offsetof(MstTelemetryContext_t, port_type) + sizeof(_context.port_type)))
    {
        return MST_TELEMETRY_PORT_TYPE_NETWORK;
    }
    return _context.port_type == MST_TELEMETRY_PORT_TYPE_PCIE ? MST_TELEMETRY_PORT_TYPE_PCIE :
                                                                MST_TELEMETRY_PORT_TYPE_NETWORK;
}

PcieDpn TelemetryContextView::getDpn() const
{
    PcieDpn dpn;
    if (!has(offsetof(MstTelemetryContext_t, node) + sizeof(_context.node)) || !_context.has_dpn)
    {
        return dpn;
    }
    dpn.hasDpn = true;
    dpn.depth = _context.depth;
    dpn.pcieIndex = _context.pcie_index;
    dpn.node = _context.node;
    return dpn;
}

bool TelemetryContextView::hasConflictingPortSelection() const
{
    return !getPort().empty() && getPortType() == MST_TELEMETRY_PORT_TYPE_PCIE && getDpn().hasDpn;
}

const MstTelemetryContext& defaultTelemetryContext()
{
    static const MstTelemetryContext defaults = []
    {
        MstTelemetryContext c;
        MST_TELEMETRY_CONTEXT_INIT(&c);
        return c;
    }();
    return defaults;
}

namespace
{
// Where a field ends in its record. The lists below give it for each valid bit, in bit order.
#define FIELD_END(record, field) (offsetof(record, field) + sizeof(static_cast<record*>(nullptr)->field))

// Clears each valid bit whose field ends past the bytes copied; a bit past fieldEnds needs the whole record.
template<typename T>
void copyFields(T* caller, T& filled, std::initializer_list<size_t> fieldEnds)
{
    const size_t copied = std::min<size_t>(caller->header.size, sizeof(T));
    for (size_t bit = 0; bit < 2 * MASK_SIZE; bit++)
    {
        if ((bit < fieldEnds.size() ? fieldEnds.begin()[bit] : sizeof(T)) > copied)
        {
            uint64_t& mask =
              bit < MASK_SIZE ? filled.header.valid_fields_mask : filled.header.extended_valid_fields_mask;
            mask &= ~(1ULL << bit % MASK_SIZE);
        }
    }
    filled.header.size = caller->header.size;
    memcpy(caller, &filled, copied);
}
} // namespace

void copyToCaller(MstTelemetryOperationalInfo* caller, MstTelemetryOperationalInfo& filled)
{
    typedef MstTelemetryOperationalInfo T;
    copyFields(caller, filled,
               {FIELD_END(T, state), FIELD_END(T, physicalState), FIELD_END(T, speed), FIELD_END(T, width),
                FIELD_END(T, fec), FIELD_END(T, loopbackMode), FIELD_END(T, autoNegotiation)});
}

void copyToCaller(MstFecHistogram* caller, MstFecHistogram& filled)
{
    // An older histogram has room for fewer bins: count only the bins the caller gets.
    const size_t copied = std::min<size_t>(caller->header.size, sizeof(filled));
    const size_t binsOffset = offsetof(MstFecHistogram, bins);
    const size_t binsFit = copied > binsOffset ? (copied - binsOffset) / sizeof(filled.bins[0]) : 0;
    filled.numberOfBins = static_cast<uint8_t>(std::min<size_t>(filled.numberOfBins, binsFit));
    copyFields(caller, filled, {});
}

void copyToCaller(MstCountersInfo* caller, MstCountersInfo& filled)
{
    typedef MstCountersInfo T;
    copyFields(caller, filled,
               {FIELD_END(T, timeSinceLastClear), FIELD_END(T, symbolErrors), FIELD_END(T, symbolBER),
                FIELD_END(T, effectivePhysicalErrors), FIELD_END(T, effectivePhysicalBER),
                FIELD_END(T, rawPhysicalErrorsPerLane), FIELD_END(T, rawPhysicalBERPerLane),
                FIELD_END(T, rawPhysicalBER), FIELD_END(T, linkDownCounter), FIELD_END(T, linkErrorRecoveryCounter)});
}

void copyToCaller(MstCableDDMInfo* caller, MstCableDDMInfo& filled)
{
    typedef MstCableDDMInfo T;
    // The flags and channels bits also need numberOfChannels, the last field, which counts them.
    copyFields(caller, filled,
               {FIELD_END(T, temperature.value), FIELD_END(T, voltage.value), FIELD_END(T, numberOfChannels),
                FIELD_END(T, numberOfChannels), FIELD_END(T, numberOfChannels), FIELD_END(T, txBias.thresholds)});
}

void copyToCaller(MstTroubleShootingInfo* caller, MstTroubleShootingInfo& filled)
{
    typedef MstTroubleShootingInfo T;
    copyFields(caller, filled, {FIELD_END(T, statusOpcode), FIELD_END(T, groupOpcode), FIELD_END(T, recommendation)});
}

void copyToCaller(MstModuleInfo* caller, MstModuleInfo& filled)
{
    typedef MstModuleInfo T;
    copyFields(caller, filled,
               {FIELD_END(T, vendorInfo.identifier),
                FIELD_END(T, vendorInfo.compliance),
                FIELD_END(T, vendorInfo.cableTechnology),
                FIELD_END(T, vendorInfo.cableType),
                FIELD_END(T, vendorInfo.oui),
                FIELD_END(T, vendorInfo.vendorName),
                FIELD_END(T, vendorInfo.vendorPartNumber),
                FIELD_END(T, vendorInfo.vendorSerialNumber),
                FIELD_END(T, vendorInfo.vendorRevision),
                FIELD_END(T, vendorInfo.wavelength),
                FIELD_END(T, vendorInfo.transferDistance),
                FIELD_END(T, attenuationInfo.attenuation5g),
                FIELD_END(T, attenuationInfo.attenuation7g),
                FIELD_END(T, attenuationInfo.attenuation12g),
                FIELD_END(T, attenuationInfo.attenuation25g),
                FIELD_END(T, attenuationInfo.attenuation53g),
                FIELD_END(T, fwVersion),
                FIELD_END(T, powerAndCdrInfo.digitalDiagnosticMonitoring),
                FIELD_END(T, powerAndCdrInfo.powerClass),
                FIELD_END(T, powerAndCdrInfo.maxPower),
                FIELD_END(T, powerAndCdrInfo.cdrRx),
                FIELD_END(T, powerAndCdrInfo.cdrTx),
                FIELD_END(T, latencyInfo.intraAsicLatency),
                FIELD_END(T, latencyInfo.moduleDatapathLatency),
                FIELD_END(T, latencyInfo.roundTripLatency),
                FIELD_END(T, berModuleInfo.snrInfo.snrMediaLanes),
                FIELD_END(T, berModuleInfo.snrInfo.snrHostLanes),
                FIELD_END(T, berModuleInfo.ibCableWidth),
                FIELD_END(T, berModuleInfo.memoryMapRevision),
                FIELD_END(T, berModuleInfo.linearDirectDrive),
                FIELD_END(T, berModuleInfo.cableBreakout),
                FIELD_END(T, berModuleInfo.smfLength),
                FIELD_END(T, berModuleInfo.cableRxAmp),
                FIELD_END(T, berModuleInfo.cableRxEmphasis),
                FIELD_END(T, berModuleInfo.cableRxPostEmphasis),
                FIELD_END(T, berModuleInfo.cableTxEqualization),
                FIELD_END(T, berModuleInfo.wavelengthTolerance),
                FIELD_END(T, berModuleInfo.moduleState),
                FIELD_END(T, berModuleInfo.dataPathStatePerLane),
                FIELD_END(T, berModuleInfo.rxOutputValidPerLane),
                FIELD_END(T, berModuleInfo.nominalBitRate),
                FIELD_END(T, berModuleInfo.rxPowerType),
                FIELD_END(T, berModuleInfo.manufacturingDate),
                FIELD_END(T, berModuleInfo.activeSetHostComplianceCode),
                FIELD_END(T, berModuleInfo.activeSetMediaComplianceCode),
                FIELD_END(T, berModuleInfo.errorCodeResponse),
                FIELD_END(T, berModuleInfo.moduleFwFault),
                FIELD_END(T, berModuleInfo.dataPathFwFault),
                FIELD_END(T, berModuleInfo.txFaultPerLane),
                FIELD_END(T, berModuleInfo.txLosPerLane),
                FIELD_END(T, berModuleInfo.txCdrLolPerLane),
                FIELD_END(T, berModuleInfo.rxLosPerLane),
                FIELD_END(T, berModuleInfo.rxCdrLolPerLane),
                FIELD_END(T, berModuleInfo.txAdaptiveEqFaultPerLane),
                FIELD_END(T, powerInfo.rxPowerCurrent),
                FIELD_END(T, powerInfo.txPowerCurrent)});
}
