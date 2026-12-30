#pragma once
// The members of ScopeMenu by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct ScopeMenu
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
    void *ShaderFXObjectsA_pBuffer;   // 0x70
    unsigned int ShaderFXObjectsA_iAllocSize;   // 0x78
    char pad7c[0x4];
    unsigned int ShaderFXObjectsA_iSize;   // 0x80
    char pad84[0x4];
    void *pFilterHolder__Myptr;   // 0x88
    void *pButtonHintBar_mc__Myptr;   // 0x90
    void *CachedColorFXInfosA_pBuffer;   // 0x98
    unsigned int CachedColorFXInfosA_iAllocSize;   // 0xa0
    char pada4[0x4];
    unsigned int CachedColorFXInfosA_iSize;   // 0xa8
    char padac[0x4];
    void *CachedBackgroundFXInfosA_pBuffer;   // 0xb0
    unsigned int CachedBackgroundFXInfosA_iAllocSize;   // 0xb8
    char padbc[0x4];
    unsigned int CachedBackgroundFXInfosA_iSize;   // 0xc0
    char padc4[0x4];
    unsigned int CachedQuadsLock_uiWriterThread;   // 0xc8
    unsigned int CachedQuadsLock_uiLock;   // 0xcc
    char padd0[0x8];
    bool MenuHUDMode_hasValue;   // 0xd8
    char padd9[0x7];
    void *spFadeCallback_pPtr;   // 0xe0
    void *spInputLayer_pPtr;   // 0xe8
    void *spImageSpaceMod_m_pObject;   // 0xf0
    bool bWasIn3rdPerson;   // 0xf8
    char padf9[0x7];
};
}
