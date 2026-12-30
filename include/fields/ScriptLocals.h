#pragma once
// The members of ScriptLocals by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct ScriptLocals
{
    void *m_pMasterScript;   // 0x00
    char m_cFlags;   // 0x08
    char pad09[0x7];
    void *m_pActionList;   // 0x10
    void *m_pLocalList;   // 0x18
    void *m_pScriptEffectData;   // 0x20
};
}
