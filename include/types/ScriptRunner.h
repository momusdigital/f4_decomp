// ScriptRunner: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class Script;
class ScriptLocals;
class TESGlobal;
class TESObject;
class TESObjectREFR;

class ScriptRunner
{
public:
    bool Run(Script *, TESObjectREFR *, ScriptLocals *, TESObjectREFR *, bool, bool, bool, float);
    bool InitActionList(Script *, TESObjectREFR *, ScriptLocals *);
    void Endian(Script *);
    bool EvaluateLine(Script *, const int, TESObjectREFR *, int &, const unsigned int, unsigned int &, const unsigned int, bool, bool);
    bool GetNextLine(Script *, int &, unsigned int &, int &, TESObjectREFR **, bool);
    bool EndianNextLine(Script *, int &, unsigned int &, int &, TESObjectREFR **);
    void ScriptError(Script *, const char *, ...);

    TESObjectREFR *m_currentContainer;   // 0x0
    TESObject *m_currentObject;   // 0x8
    ScriptLocals *m_currentVars;   // 0x10
    TESGlobal *m_global;   // 0x18
    Script *m_scriptRunning;   // 0x20
    int m_error;   // 0x28
    int m_expError;   // 0x2c
    int m_ifNested;   // 0x30
    int m_ifFlags[10];   // 0x34
    bool m_bScriptErrorFound;   // 0x5c
    bool m_bStopObjectScriptExecution;   // 0x5d
};   // 0x60
