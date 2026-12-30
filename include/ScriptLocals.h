// ScriptLocals.h: ScriptLocals (shared/tesforms/gameplay/tesscript.h, class, 0x28)
// Prep wave, 6 Dec 2026: written from the PC_PDB_2019 facts (credit: mathisto, with the 1.10.155 names). The compiler's own
// layout of this header (VS2012, /d1reportSingleClassLayout) equals the PDB field by field: every offset and the size.
// The verified sources that declared it privately agree with it. Flag-only under Q5: a private copy stays accepted
// (counted as Q5 debt); including this header is preferred. Data members only: static members and methods are left
// out (call a method you need through its FUN_<address> name).
#pragma once
#include "f4_common.h"
#include "BSSimpleList.h"

struct ACTION_OBJECT;
struct SCRIPT_EFFECT_DATA;
struct SCRIPT_LOCAL;
class Script;

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class TESForm;
class ScriptLocals
{
public:
    Script* m_pMasterScript;   // 0x0
    char m_cFlags;   // 0x8
    BSSimpleList<ACTION_OBJECT*>* m_pActionList;   // 0x10
    BSSimpleList<SCRIPT_LOCAL*>* m_pLocalList;   // 0x18
    SCRIPT_EFFECT_DATA* m_pScriptEffectData;   // 0x20

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool SetActionFlag(TESForm *, unsigned int);
    void AddActionObject(TESForm *);
    bool CheckActionFlag(TESForm *, unsigned int);
    ACTION_OBJECT *GetActionObject(TESForm *, bool);
    void ClearActionList();
    void ClearVariableList();
    void CopyActionList(ScriptLocals *);
    void SetVariable(unsigned int, float);
    float GetVariable(unsigned int, const Script *) const;
    bool IsReferenceVariable(unsigned int) const;
    void SaveGame(BGSSaveFormBuffer *);
    void LoadGame(BGSLoadFormBuffer *);
    void Revert(BGSLoadFormBuffer *);
};
