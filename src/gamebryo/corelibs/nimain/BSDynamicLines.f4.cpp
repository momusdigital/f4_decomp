// Functions of gamebryo/corelibs/nimain/BSDynamicLines in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "NiRefObject.h"
#include "Setting.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "NiPointer.h"
#include "NiObject.h"
#include "types/NiCloningProcess.h"

// @f4 0x142976810  gamebryo/corelibs/nimain/BSDynamicLines.cpp:140
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSDynamicLines_CreateClone {
#define BSTARRAY_SPECIAL_MEMBERS

extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;
// MemoryManager::UpdateInitState (protected static in the game)
void MemoryManager_UpdateInitState(MemoryManager* apManager, unsigned int* apInitState);

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

// Sets the thread's memory context for the allocations made while it is in scope.
class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};





class __declspec(align(16)) NiAVObject : public NiObject
{
public:
    void* operator new(size_t auiSize) { return GetMemoryManager().Allocate(auiSize, 0x10, true); }
    void operator delete(void* apMemory) { GetMemoryManager().Deallocate(apMemory, true); }
};

// The game builds its lock members with BSSpinLock() : owningThread(0), lockCount(0) {}, a constructor the shared
// header does not declare yet; this member type does the same.
struct InitializedSpinLock : BSSpinLock
{
    InitializedSpinLock()
    {
        owningThread = 0;
        lockCount = 0;
    }
};

class BSLines : public NiAVObject
{
public:
    BSLines();
    char cUnk10[0x148];
    unsigned char cGeometryType;   // +0x158
    char cUnk159[0x17];
};

class BSDynamicLines : public BSLines
{
public:
    BSDynamicLines() : uiUnk170(0), pUnk180(0) { cGeometryType = 0xD; }
    virtual NiObject* CreateClone(NiCloningProcess& arCloning);
    void CopyMembers(BSDynamicLines* apDest, NiCloningProcess& arCloning);
    unsigned int uiUnk170;
    InitializedSpinLock kLock;      // +0x174
    void* pUnk180;
};

// src: PC_PDB_2019 0x142976810
NiObject* BSDynamicLines::CreateClone(NiCloningProcess& kCloning)
{
    MemoryContextScope kContext(0x3B);
    BSDynamicLines* pkClone = new BSDynamicLines;
    CopyMembers(pkClone, kCloning);
    return pkClone;
}
}   // namespace ns_BSDynamicLines_CreateClone
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x142976b70  gamebryo/corelibs/nimain/BSDynamicLines.cpp:163
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSDynamicLines_CreateObject {
#define BSTARRAY_SPECIAL_MEMBERS

extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;
// MemoryManager::UpdateInitState (protected static in the game)
void MemoryManager_UpdateInitState(MemoryManager* apManager, unsigned int* apInitState);

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

// Sets the thread's memory context for the allocations made while it is in scope.
class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};





class __declspec(align(16)) NiAVObject : public NiObject
{
public:
    void* operator new(size_t auiSize) { return GetMemoryManager().Allocate(auiSize, 0x10, true); }
    void operator delete(void* apMemory) { GetMemoryManager().Deallocate(apMemory, true); }
};

// The game builds its lock members with BSSpinLock() : owningThread(0), lockCount(0) {}, a constructor the shared
// header does not declare yet; this member type does the same.
struct InitializedSpinLock : BSSpinLock
{
    InitializedSpinLock()
    {
        owningThread = 0;
        lockCount = 0;
    }
};

class BSLines : public NiAVObject
{
public:
    BSLines();
    char cUnk10[0x148];
    unsigned char cGeometryType;   // +0x158
    char cUnk159[0x17];
};

class BSDynamicLines : public BSLines
{
public:
    BSDynamicLines() : uiUnk170(0), pUnk180(0) { cGeometryType = 0xD; }
    static NiObject* CreateObject();
    unsigned int uiUnk170;
    InitializedSpinLock kLock;      // +0x174
    void* pUnk180;
};

// src: PC_PDB_2019 0x142976b70
NiObject* BSDynamicLines::CreateObject()
{
    MemoryContextScope kContext(0x3B);
    return new BSDynamicLines;
}
}   // namespace ns_BSDynamicLines_CreateObject
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
