// TESParameters: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct FUNCTION_DATA;
class TESForm;

class TESParameters
{
public:
    static void InitItem(TESForm *, FUNCTION_DATA *, int);
    static void Copy(const FUNCTION_DATA &, FUNCTION_DATA &);
    static bool Compare(const FUNCTION_DATA &, const FUNCTION_DATA &);
    static unsigned int GetParamCount(const FUNCTION_DATA &);
    static bool GetParamDataIsRemapped(const FUNCTION_DATA &, unsigned int, int);
    static bool GetParamIsTESForm(const FUNCTION_DATA &, unsigned int);
    static bool GetParamIsReference(const FUNCTION_DATA &, unsigned int);
    static bool GetParamIsString(const FUNCTION_DATA &, unsigned int);
    static void *GetParameter(const FUNCTION_DATA &, unsigned int);
    static void SetParameter(FUNCTION_DATA &, unsigned int, void *);

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static bool GetParamIsScriptVariable(const FUNCTION_DATA &, unsigned int);
    static bool GetParamIsVMScriptVariable(const FUNCTION_DATA &, unsigned int);
    static bool GetParamIsVMRefOrAliasScript(const FUNCTION_DATA &, unsigned int);
    static void SplitParameter(void *, unsigned short &, unsigned short &);
};   // 0x1
