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

#include "mlxlink_record.h"

#define MAX_LEN_OF_GRADE 6
#define MAX_LEN_OF_DDM_FIELD 14
#define MAX_LEN_OF_MODULE_PRBS_FIELD 15

bool MlxlinkRecord::jsonFormat = false;
std::ostream* MlxlinkRecord::cOut = &std::cout;
bool MlxlinkRecord::silent = false;

std::ostream& MlxlinkRecord::out()
{
    /* Writing to a stream with badbit set is a no-op, so a silenced caller needs no branch. */
    static std::ostream discarded(NULL);
    return MlxlinkRecord::silent ? discarded : *MlxlinkRecord::cOut;
}

MlxlinkRecord::MlxlinkRecord()
{
    key = "";
    val = "N/A";
    color = ANSI_COLOR_RESET;
    visible = true;
    arrayValue = false;
    colorKey = false;
    lineLen = PDDR_LINE_LEN;
}

MlxlinkRecord::~MlxlinkRecord() {}

std::vector<std::string> MlxlinkRecord::split(const std::string& str, const std::string& delim)
{
    std::vector<std::string> list;
    std::string tmp = str;
    std::string token;
    std::size_t found = tmp.find(delim);
    while (found != std::string::npos)
    {
        token = tmp.substr(0, found);
        if (!token.empty())
        {
            MlxlinkRecord::trim(token);
            list.push_back(token);
        }
        tmp = tmp.substr(found + delim.length());
        found = tmp.find(delim);
    }
    list.push_back(tmp);
    return list;
}

void MlxlinkRecord::trim(std::string& str, const std::string& chars)
{
    str.erase(0, str.find_first_not_of(chars));
    str.erase(str.find_last_not_of(chars) + 1);
}

std::string MlxlinkRecord::ddmFlagValue2Color(u_int32_t val, u_int32_t type)
{
    std::string color;
    if (!val)
    {
        color = MlxlinkRecord::state2Color(GREEN);
    }
    else
    {
        switch (type)
        {
            case DDM_FLAG_WARN:
                color = MlxlinkRecord::state2Color(YELLOW);
                break;
            case DDM_FLAG_ALARM:
                color = MlxlinkRecord::state2Color(RED);
                break;
            default:
                color = MlxlinkRecord::state2Color(GREEN);
        }
    }
    return color;
}

std::string MlxlinkRecord::state2Color(u_int32_t state)
{
    std::string color;
    switch (state)
    {
        case RED:
            color = ANSI_COLOR_RED;
            break;

        case BLUE:
            color = ANSI_COLOR_BLUE;
            break;

        case YELLOW:
            color = ANSI_COLOR_YELLOW;
            break;

        case GREEN:
            color = ANSI_COLOR_GREEN;
            break;

        case MAGENTA:
            color = ANSI_COLOR_MAGENTA;
            break;

        case CYAN:
            color = ANSI_COLOR_CYAN;
            break;

        default:
            color = ANSI_COLOR_RESET;
    }
    return color;
}

std::string MlxlinkRecord::supported2Color(const std::string& supported)
{
    return (supported != "") ? ANSI_COLOR_GREEN : ANSI_COLOR_RED;
}

void MlxlinkRecord::changeColorOS(std::ostream& out, const std::string& color, bool newLine)
{
    /* Colour is a console concern, and the gate belongs here rather than in each caller. Keyed on
     * the stream rather than on cOut: printErr and printWar write std::cerr while cOut is
     * std::cout, so comparing against cOut left errors and warnings uncoloured. A report capture
     * points the record stream at its own buffer, and an SDK reader of that buffer wants text,
     * not a terminal; without this the Errors section wrapped every captured report in raw
     * escapes.
     */
    const bool console = (&out == &std::cout) || (&out == &std::cerr);
#if defined(__linux__) || defined(__FreeBSD__)
    if (console)
    {
        out << color << "";
    }
#elif defined(_WIN32) || defined(_WIN64) || defined(__MINGW32__) || defined(__MINGW64__)
    if (console)
    {
        const HANDLE handle = GetStdHandle(&out == &std::cerr ? STD_ERROR_HANDLE : STD_OUTPUT_HANDLE);

        /* Remember what the operator had, once per handle, so a reset puts their scheme back. The
         * reset used to write white, which left every console this ever painted light grey on exit
         * - reachable now that errors and warnings paint it too.
         */
        static bool savedOut = false, savedErr = false;
        static WORD originalOut = 0, originalErr = 0;
        const bool isErr = (&out == &std::cerr);
        bool& saved = isErr ? savedErr : savedOut;
        WORD& original = isErr ? originalErr : originalOut;
        if (!saved)
        {
            CONSOLE_SCREEN_BUFFER_INFO info;
            if (GetConsoleScreenBufferInfo(handle, &info))
            {
                original = info.wAttributes;
                saved = true;
            }
        }

        const short unsigned int col =
          (saved && color == ANSI_COLOR_RESET) ? original : MlxlinkRecord::getWinColor(color);
        SetConsoleTextAttribute(handle, col);
    }
#endif
    out << "";
    if (newLine)
    {
        out << " " << std::endl;
    }
}

#if defined(_WIN32) || defined(_WIN64) || defined(__MINGW32__) || defined(__MINGW64__)
short unsigned int MlxlinkRecord::getWinColor(const std::string& color)
{
    short unsigned int col = FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE;
    if (color == ANSI_COLOR_RESET)
    {
        col = FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE;
    }
    else if (color == ANSI_COLOR_RED)
    {
        col = FOREGROUND_RED | FOREGROUND_INTENSITY;
    }
    else if (color == ANSI_COLOR_GREEN)
    {
        col = FOREGROUND_GREEN | FOREGROUND_INTENSITY;
    }
    else if (color == ANSI_COLOR_BLUE)
    {
        col = FOREGROUND_BLUE | FOREGROUND_INTENSITY;
    }
    else if (color == ANSI_COLOR_YELLOW)
    {
        col = FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_INTENSITY;
    }
    else if (color == ANSI_COLOR_CYAN)
    {
        col = FOREGROUND_BLUE | FOREGROUND_GREEN | FOREGROUND_INTENSITY;
    }
    else if (color == ANSI_COLOR_MAGENTA)
    {
        col = FOREGROUND_RED | FOREGROUND_BLUE | FOREGROUND_INTENSITY;
    }
    return col;
}
#endif

void MlxlinkRecord::printFlagLine(const char flag_s,
                                  const std::string& flag_l,
                                  const std::string& param,
                                  const std::string& desc)
{
    std::string sflags_s(1, flag_s);
    if (sflags_s != " ")
    {
        printf(IDENT2 "-%-2s|--%-10s", sflags_s.c_str(), flag_l.c_str());
    }
    else
    {
        printf(IDENT2 "--%-14s", flag_l.c_str());
    }
    if (param.length())
    {
        printf(" <%s> ", param.c_str());
    }
    else
    {
        printf("\t");
    }
    printf(IDENT3 ": %-30s\n", desc.c_str());
}

void MlxlinkRecord::printFlagLineWithAcronym(const char flag_s,
                                             const std::string& flag_l,
                                             const char flag_acr_s,
                                             const std::string& flag_acr_l,
                                             const std::string& param,
                                             const std::string& desc)
{
    std::string sflags_s(1, flag_s);
    std::string sflags_acr_s(1, flag_acr_s);
    if (sflags_s != " " || sflags_acr_s != " ")
    {
        printf(IDENT2 "-%-2s|-%-2s|--%-10s|--%-10s",
               sflags_s.c_str(),
               sflags_acr_s.c_str(),
               flag_l.c_str(),
               flag_acr_l.c_str());
    }
    else
    {
        printf(IDENT2 "--%s |--%-10s", flag_l.c_str(), flag_acr_l.c_str());
    }
    if (param.length())
    {
        printf(" <%s>", param.c_str());
    }
    else
    {
        printf("\t");
    }
    printf(IDENT3 ": %-30s\n", desc.c_str());
}

std::string MlxlinkRecord::addSpace(const std::string& str, u_int32_t size, bool right)
{
    if (MlxlinkRecord::jsonFormat)
    {
        return str;
    }
    u_int32_t strSize = (size > str.length()) ? size - str.length() : 0;
    std::string spacesToAdd = std::string(strSize, ' ');
    return right ? (spacesToAdd + str) : (str + spacesToAdd);
}

std::string MlxlinkRecord::addSpaceForSlrg(const std::string& str)
{
    return MlxlinkRecord::addSpace(str, MAX_LEN_OF_GRADE);
}

std::string MlxlinkRecord::addSpaceForDDM(const std::string& str)
{
    return MlxlinkRecord::addSpace(str, MAX_LEN_OF_DDM_FIELD, false);
}

std::string MlxlinkRecord::addSpaceForModulePrbs(const std::string& str)
{
    return MlxlinkRecord::addSpace(str, MAX_LEN_OF_MODULE_PRBS_FIELD, false);
}

void MlxlinkRecord::printErrorsSection(const std::string& title, const std::string& lines)
{
    /* The colour transitions and the rule take the same stream as the text, so a silenced run
    * drops the whole section. The gate is MlxlinkRecord::silent, which only MlxlinkReportCapture
    * sets; MlxlinkCommander::setSilentMode() quiets that one commander's printOutput and leaves
    * this section printing. Before the transitions moved onto out(), the escapes and a bare rule
    * of dashes reached the terminal with no title and no error under them.
    */
    changeColorOS(MlxlinkRecord::out(), ANSI_COLOR_RED, true);
    MlxlinkRecord::out() << std::endl << title << std::endl;
    PRINT_UNDER_TITLE((int)title.length());
    MlxlinkRecord::out() << lines;
    changeColorOS(MlxlinkRecord::out(), ANSI_COLOR_RESET, false);
}

void MlxlinkRecord::printCmdLine(const std::string& line, Json::Value& jsonRoot)
{
    if (MlxlinkRecord::jsonFormat)
    {
        jsonRoot[JSON_RESULT_SECTION][JSON_CONFIG_SECTION].append(line);
        return;
    }
    MlxlinkRecord::out() << std::endl << line << "..." << std::endl;
}

void MlxlinkRecord::printErr(const std::string& err)
{
    changeColorOS(std::cerr, ANSI_COLOR_RED, true);
    std::cerr << err << std::endl;
    changeColorOS(std::cerr, ANSI_COLOR_RESET, true);
}

void MlxlinkRecord::printWar(const std::string& war, Json::Value& jsonRoot)
{
    if (MlxlinkRecord::jsonFormat)
    {
        jsonRoot[JSON_RESULT_SECTION][JSON_WARN_SECTION][JSON_MSG] =
          jsonRoot[JSON_RESULT_SECTION][JSON_WARN_SECTION][JSON_MSG].asString() + war;
        return;
    }
    changeColorOS(std::cerr, ANSI_COLOR_YELLOW, true);
    std::cerr << war << std::endl;
    changeColorOS(std::cerr, ANSI_COLOR_RESET, false);
}

std::ostream& operator<<(std::ostream& out, const MlxlinkRecord& mlxlinkRecord)
{
    if (!mlxlinkRecord.visible || mlxlinkRecord.key == "")
    {
        return out;
    }
    /* Colour only on a console stream. A report capture aliases cOut to its own buffer and an SDK
     * caller reads that back as text, so testing against cOut would be exactly backwards: the
     * version row came back wrapped in raw escapes where it should read 4.39.0-0. Under --json
     * cOut is std::cerr, which is still a console, so the terminal keeps its colour.
     */
    const bool console = (&out == &std::cout) || (&out == &std::cerr);
    bool changeColor = mlxlinkRecord.color != ANSI_COLOR_RESET && console;
    out << mlxlinkRecord.key << std::setw(mlxlinkRecord.lineLen - mlxlinkRecord.key.length()) << ": ";
    if (changeColor)
    {
        MlxlinkRecord::changeColorOS(out, mlxlinkRecord.color);
    }
    out << mlxlinkRecord.val << std::endl;
    if (changeColor)
    {
        MlxlinkRecord::changeColorOS(out, ANSI_COLOR_RESET);
    }
    return out;
}
