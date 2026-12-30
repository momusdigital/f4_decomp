#pragma once
// The members of IMenu by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct IMenu
{
    char pad00[0x8];
    int RefCount;   // 0x08
    char pad0c[0xc];
    bool InputEventHandlingEnabled;   // 0x18
    char pad19[0x7];
    void *MenuObj_pObjectInterface;   // 0x20
    int MenuObj_Type;   // 0x28
    char pad2c[0xc];
    unsigned __int64 MenuObj_DataAux;   // 0x38
    void *pUIMovie_pObject;   // 0x40
    void *CustomRendererName_pData;   // 0x48
    void *MenuName_pData;   // 0x50
    unsigned int uiMenuFlags;   // 0x58
    unsigned int AdvanceWithoutRenderCount_Value;   // 0x5c
    bool bPassesTopMenuTest;   // 0x60
    bool bMenuCanBeVisible;   // 0x61
    bool bHasQuadsForCumstomRenderer;   // 0x62
    bool bHasDoneFirstAdvanceMovie;   // 0x63
    unsigned char ucDepthPriority;   // 0x64
    char pad65[0x3];
    int eInputContext;   // 0x68
    char pad6c[0x4];
};
}
