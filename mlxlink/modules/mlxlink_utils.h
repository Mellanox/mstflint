/*
 * Copyright (c) 2013-2024 NVIDIA CORPORATION & AFFILIATES. All rights reserved.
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

#ifndef MLXLINK_UTILS_H
#define MLXLINK_UTILS_H

#include "mlxlink_maps.h"
#include <math.h>
#include <signal.h>
#include <cmath>
#include <ctime>
#include <list>

using namespace std;

#define PDDR_POWER_COUNTS_PER_MW 1000.0
#define PDDR_TENTH_UW_COUNTS_PER_MW 10000.0
#define POWER_NO_READING_DBM (-40.0f)
#define PDDR_TENTH_UW_PER_UW 10
#define PDDR_TENTH_UW_MATCH_TOLERANCE 10

enum CABLE_MULTIPLIER
{
    CABLE_0_0_MUL,
    CABLE_0_1_MUL,
    CABLE_1_0_MUL,
    CABLE_1_1_MUL
};

#if __cplusplus <= 199711L
template<typename T>
std::string to_string(T toConvert)
{
    std::stringstream out;
    out << toConvert;
    return out.str();
}
#endif

template<typename T>
bool isIn(const T& val, const std::vector<T>& vect)
{
    auto it = find(vect.begin(), vect.end(), val);
    return (it != vect.end());
}

u_int32_t findMaxKey(std::vector<std::string> keys);
std::vector<uint32_t> getIdxsFromParams(std::vector<std::string> params);
uint8_t getElsLaserMaskFromList(const std::vector<uint32_t>& laserIdxs);
uint8_t extractMCIAModuleState(uint8_t statusByte);
string getCompliance(u_int32_t compliance, std::map<u_int32_t, std::string> complianceMap, bool bitMasked = false);
string getComplianceIb(u_int32_t compliance, std::map<u_int32_t, std::string> complianceMap, bool bitMasked = false);
void termHandler(int sig);
string deleteLastChar(const string& s, u_int32_t numOfCharsToRemove = 1);
string getStringFromVector(std::vector<std::string> values);
string getStringFromVector(std::vector<uint32_t> values);
string getStringFromVector(std::vector<float> values);
string bitsToPerLaneStr(u_int32_t bitmask, u_int32_t numOfLanes);
float convertFloatPrec(float value);
u_int32_t toNegativePolarity(u_int32_t value, u_int32_t bitWidth = 32);
u_int64_t add32BitTo64(u_int32_t value1, u_int32_t value2);
string getFullString(u_int64_t intVal);
string status2Color(u_int32_t status);
string getLoopbackColor(u_int32_t loopbackMode);
string getAnDisableColor(u_int32_t anDisable);
string IBSupportedSpeeds2Str(u_int32_t mask);
string NVLINKSupportedSpeeds2Str(u_int32_t mask);
string EthSupportedSpeeds2Str(u_int32_t int_mask);
string EthExtSupportedSpeeds2Str(u_int32_t int_mask);
string SupportedSpeeds2Str(u_int32_t proto_active, u_int32_t mask, bool extended = false, bool isModeAsActive = false);
int ptysSpeedToMaskNVLINK(const string& speed);
string convertSpeedToNVLINK(const string& speed);
bool checkNvl6ModeBSpeed(const string& speed);
bool isNvlinkModeBSpeed(bool isNvl6, u_int32_t linkSpeed);
bool isPrbsLaneRateModeB(u_int32_t laneRate);
string getOui(u_int32_t oui);
int getBitvalue(u_int32_t mask, int idx);
string getMaxPowerStr(u_int32_t maxPower);
string getPowerClassStringValue(u_int32_t cableIdentifier, u_int32_t powerClass, MlxlinkMaps* mlxlinkMaps);
float getPowerClassValue(u_int32_t cableIdentifier, u_int32_t powerClass, MlxlinkMaps* mlxlinkMaps);
string getPowerClassStr(MlxlinkMaps* mlxlinkMaps, u_int32_t cableIdentifier, u_int32_t powerClass);
string getPowerClass(MlxlinkMaps* mlxlinkMaps, u_int32_t cableIdentifier, u_int32_t powerClass, u_int32_t maxPower);
int ptysSpeedToExtMaskETH(const string& speed);
int ptysSpeedToMaskETH(const string& speed);
int ptysSpeedToMaskIB(const string& speed);
bool isPAM4Speed(u_int32_t speedMask, u_int32_t protoActive, bool extended = false);
bool checkPaosCmd(const string& paosCmd);
bool checkPmaosCmd(const string& pmaosCmd);
bool checkPepcForceMode(const string& forceMode);
bool checkPepcANMode(const string& anMode);
bool checkPplmCmd(const string& pplmCmd);
bool checkPplrCmd(const string& pplrCmd);
u_int32_t prbsMaskToRateNum(u_int32_t mask);
string prbsMaskToLockStatus(u_int32_t mask, u_int32_t numOfLanesToUse);
bool checkPrbsCmd(const string& prbsCmd);
bool checkTestMode(const string& testMode);
bool checkPhyRecoveryCmd(const string& phyRecoveryCmd);
bool checkLinkTrainingCmd(const string& linkTrainingCmd);
bool checkConstantRoleCmd(const string& constantRole);
string FEC2Str(const string& fecShort, const string& speedStrG);
string speedToFecSpeedStr(const string& speed, u_int32_t numOfLanes);
PAOS_CMD paos_to_int(const string& cmd);
PMAOS_CMD pmaos_to_int(const string& cmd);
int pepc_force_mode_to_int(const string& forceMode);
int pepc_an_mode_to_int(const string& anMode);
bool endsWith(const std::string& value, const std::string& ending);
void findAndReplace(string& source, const string& find, const string& replace);
string getCableIdentifier(u_int32_t identifier);
bool isCMISCable(u_int32_t identifier);
bool isQsfpCable(u_int32_t identifier);
string getCmisCableType(u_int32_t cableType, u_int32_t cableLength);
string getCableType(u_int32_t cableType);
string getTemp(u_int32_t temp, int celsParam = 256);
float powerCountsToDbm(u_int16_t counts, double countsPerMilliWatt);
float getPower(u_int16_t power, PddrModuleInfoExt moduleInfoExt = PDDR_MODULE_INFO_EXT_DBM);
int getHeight(u_int16_t height);
int getPhase(u_int8_t phase);
int getVersion(u_int8_t version);
string getGroupStr(u_int32_t advancedOpcode);
string toUpperCase(string& str);
string toLowerCase(string& str);
string getCableMedia(u_int32_t cableType);
string pcieSpeedStr(u_int32_t linkSpeedActive);
double mw_to_dbm(double x);
string floatToStr(float num, int resolution = -1);
int readSigned(u_int32_t value, u_int32_t fieldSize);
int readSignedByte(u_int32_t value);
uint64_t unsignedToSigned(uint32_t rawValue, uint8_t width);
void setPrintTitle(MlxlinkCmdPrint& mlxlinkCmdPrint, string title, u_int32_t size, bool print = true);
void setPrintVal(MlxlinkCmdPrint& mlxlinkCmdPrint,
                 string key,
                 string value,
                 string color = ANSI_COLOR_RESET,
                 bool print = true,
                 bool valid = true,
                 bool arrayValue = false,
                 bool colorKey = false);
int getPrintRowIndex(MlxlinkCmdPrint& mlxlinkCmdPrint, const string& key);
bool isNRZSpeed(u_int32_t speed, u_int32_t protocol);
bool isSpeed25GPerLane(u_int32_t speed, u_int32_t protocol);
string linkWidthMaskToStr(u_int32_t width);
bool isSpeed50GPerLane(u_int32_t speed, u_int32_t protocol);
bool isSpeed100GPerLane(u_int32_t speed, u_int32_t protocol);
bool isSpeed200GPerLane(u_int32_t speed, u_int32_t protocol);
bool askUser(const char* question, bool force = false);
string getCableLengthStr(u_int32_t cableLength, bool cmisCable);
string getRxTxCDRState(u_int32_t state, u_int32_t numOfLanes);
string getModuleFwVersion(bool passive, u_int32_t moduleFWVer);
string getVendorRev(u_int32_t rev);
string getBDFStr(u_int32_t bdf);
int getBDFInt(const string& bdfStr);
size_t LevStrMatch(const string& s1, const string& s2);
string getStrByValue(u_int32_t flags, map<u_int32_t, string> map);
string getStrByMask(u_int32_t bitmask, map<u_int32_t, string> maskMap, const string& fieldSeparator = ",");
string mergePrbsLaneRateCapStrings(u_int32_t laneRateCap,
                                   u_int32_t laneRateCapExt,
                                   const map<u_int32_t, string>& capPrimary,
                                   const map<u_int32_t, string>& capExt);
string getStrByMaskFromPair(u_int32_t bitmask,
                            map<u_int32_t, pair<string, string>> maskMap,
                            const string& fieldSeparator = ",",
                            u_int32_t pairIndex = 0);

std::string centerString(const std::string& str, int width, char fillChar = ' ');
std::string generateTableRow(const std::vector<std::pair<std::string, u_int32_t>>& columns,
                             const std::string& delimiter);
int getStringLengthWOColorCodes(const std::string& s);
void printMlxlinkTable(const std::vector<std::string>& tableData,
                       const std::vector<std::pair<std::string, u_int32_t>>& tableHeader,
                       const std::vector<u_int32_t>& separatorAfterRows = std::vector<u_int32_t>());
void updateColumnWidthPopulateTable(std::vector<std::pair<std::string, u_int32_t>>& vectorToAmend,
                                    const u_int32_t locationInVector,
                                    std::vector<std::string>& tableData,
                                    const std::string& valToAdd,
                                    u_int32_t unformattedStrLen,
                                    bool isActive = true);
void printProgressBar(int completion, const std::string& preStr, const std::string& endStr);

/* main() and the golden suite have to render an uncaught exception the same way, or an error
 * baseline pins bytes the terminal never produces. The result is always 1; it is returned rather
 * than assigned here so both callers set the same exit code from one place.
 */
int reportUncaughtException(const std::exception& exc);
struct tm getLocalTime(time_t seconds);
std::string string_format(const char* format, ...);

u_int32_t prrMeasDataDwordsForType(u_int32_t measType);

bool readBoolFromSysFs(const string& sysfsPath);
bool isModulePresent(const string& modulePath);
bool isModulePoweredOn(const string& modulePath);

struct AmberReportField
{
    unsigned int sheet_id;
    std::string field_name;
    std::string value;
};

typedef std::pair<unsigned int, std::string> CsvColumn;

// Columns are referenced by their index in `columns`, so each name is stored once.
struct CsvTable
{
    std::vector<CsvColumn> columns;
    std::list<size_t> order;
    std::vector<std::map<size_t, std::string>> rows;
};

// Takes portsFields by value: pass it with std::move, otherwise it is copied.
// The columns are grouped by sheet, in the order of sheetOrder (sheets missing from it go last).
CsvTable mergePortsFields(std::vector<std::vector<AmberReportField>> portsFields,
                          const std::vector<unsigned int>& sheetOrder);

#endif
