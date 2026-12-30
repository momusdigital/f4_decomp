// FOScriptFunctions: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct ConditionCheckParams;
struct FUNCTION_DATA;

struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESObjectREFR;
class FOScriptFunctions
{
public:
    static bool GetParamIsTESForm(const FUNCTION_DATA &, unsigned int);
    static bool GetVATSValueConditionFunction(ConditionCheckParams &, void *, void *, float &);

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static bool GetVATSValueFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
};   // 0x1
