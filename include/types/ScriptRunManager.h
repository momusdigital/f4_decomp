// ScriptRunManager: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class Script;
class ScriptLocals;
class ScriptRunner;
class TESObjectREFR;

class ScriptRunManager
{
public:
    static ScriptRunManager *Instance();
    bool Run(Script *, TESObjectREFR *, ScriptLocals *, TESObjectREFR *, bool, bool, bool, float);
    bool InitActionList(Script *, TESObjectREFR *, ScriptLocals *);

    ScriptRunner *m_pScriptRunner;   // 0x0
    ScriptRunner *pCurrentRunner;   // 0x8

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void Endian(Script *);
};   // 0x10
