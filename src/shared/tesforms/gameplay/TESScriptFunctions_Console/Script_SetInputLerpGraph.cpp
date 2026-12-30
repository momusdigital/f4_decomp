#include "f4_common.h"
#include "SCRIPT_PARAMETER.h"
#include "ScriptLocals.h"
#include "TESForm.h"

#include <cfloat>
#include <ios>
#include "types/SCRIPT_HEADER.h"

// Q14: Use the imported runtime instantiation of the stream destructor.
template <> __declspec(dllimport) std::basic_ios<char>::~basic_ios() throw();

#include <sstream>

// Q14: Use the imported runtime instantiations of the stream members.
extern template __declspec(dllimport) std::basic_ios<char>::basic_ios();

// src: PC_PDB_2019 0x14054ab30
template <> std::basic_stringstream<char>::~basic_stringstream();
extern template __declspec(dllimport) std::streambuf* std::basic_ios<char>::rdbuf() const;
extern template __declspec(dllimport) int std::basic_streambuf<char>::sbumpc();
extern template __declspec(dllimport) void std::basic_ios<char>::setstate(std::ios_base::iostate, bool);


// src: PC_PDB_2019 0x140520e40
class Script : public TESForm
{
public:
    // src: PC_PDB_2019 0x1404e37d0
    static bool ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                                unsigned int& auiOffset, TESObjectREFR* apRefObject,
                                TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, ...);

    static bool SetInputLerpGraph(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                                  TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                                  ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset);

private:
    SCRIPT_HEADER header;
    char* pText;
};

// src: PC_PDB_2019 0x140f42bc0
class PlayerControls
{
public:
    // src: graph selection prefixes and console messages
    enum LERP_GRAPH
    {
        ThirdPersonMovement,
        FirstPersonMovement,
        Looking
    };

    // src: PC_PDB_2019 0x140f42bc0
    void ClearLerpGraph(LERP_GRAPH graph);
    // src: PC_PDB_2019 0x140f42c50
    bool AddLerpGraphPoint(LERP_GRAPH graph, float input, float value);
};

// src: PC_PDB_2019 0x141262e90
class ConsoleLog
{
public:
    // src: PC_PDB_2019 0x141262e90
    void PrintLine(const char* format, ...);
};

extern PlayerControls* BSTSingletonSDMBase_pinstanceS_PlayerControls;  // src: player controls singleton
extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;  // src: console log singleton
extern const float real_7f7fffff;  // src: unparsed graph coordinate sentinel
extern const float real_3f800000;  // src: upper bound for graph coordinates
extern const char str_Invalid_value_in_pair_u_Values_must_be_b[];  // src: pair range error format

// src: PC_PDB_2019 0x140520e40
bool Script::SetInputLerpGraph(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                               TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                               ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset)
{
    char pcgraphPointsA[512];
    float finputVal;
    int graph = PlayerControls::ThirdPersonMovement;
    const char commandPrefix = apScript->pText[0];
    if (commandPrefix != '3')
    {
        // Q14: The first-person and looking graph indices are consecutive.
        graph = PlayerControls::FirstPersonMovement + (commandPrefix != '1');
    }

    bool success = ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
                                   apContainer, apScript, apScriptLocals, pcgraphPointsA);

    if (success)
    {
        std::stringstream parser;
        unsigned int pair = 1;
        parser << pcgraphPointsA;

        const float unparsedValue = real_7f7fffff;
        const float upperBound = real_3f800000;
        const auto atEnd = &std::ios_base::eof;  // Q14: Use the imported stream status query.
        while (!(parser.*atEnd)())
        {
            finputVal = FLT_MAX;
            float fgraphVal = FLT_MAX;
            std::istream& input = (parser >> finputVal);
            std::ios_base::iostate separatorState = std::ios_base::goodbit;
            {
                const std::istream::sentry ok(input, false);
                if (ok && input.rdbuf()->sbumpc() == std::char_traits<char>::eof())
                {
                    separatorState |= std::ios_base::eofbit | std::ios_base::failbit;
                }
                input.setstate(separatorState, false);
            }
            input >> fgraphVal;

            if (finputVal == unparsedValue ? fgraphVal != unparsedValue : fgraphVal == unparsedValue)
            {
                BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("Expected two values for pair %u", pair);
                success = false;
            }
            else if (!(finputVal >= 0.0f && finputVal <= upperBound && fgraphVal >= 0.0f && fgraphVal <= upperBound))
            {
                BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine(str_Invalid_value_in_pair_u_Values_must_be_b, pair);
                success = false;
            }
            else
            {
                if (pair == 1)
                {
                    BSTSingletonSDMBase_pinstanceS_PlayerControls->ClearLerpGraph(static_cast<PlayerControls::LERP_GRAPH>(graph));
                }
                if (!BSTSingletonSDMBase_pinstanceS_PlayerControls->AddLerpGraphPoint(static_cast<PlayerControls::LERP_GRAPH>(graph), finputVal, fgraphVal))
                {
                    BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("Too many pairs!");
                    success = false;
                }
            }
            ++pair;
            if (!success)
            {
                break;
            }
        }
    }

    if (success)
    {
        const char* message;
        if (graph == PlayerControls::ThirdPersonMovement)
        {
            message = "3rd person Left Stick movement graph updated.";
        }
        else if (graph == PlayerControls::FirstPersonMovement)
        {
            message = "1st person Left Stick movement graph updated.";
        }
        else if (graph == PlayerControls::Looking)
        {
            message = "Right Stick looking graph updated.";
        }
        else
        {
            return success;
        }
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine(message);
    }
    return success;
}
