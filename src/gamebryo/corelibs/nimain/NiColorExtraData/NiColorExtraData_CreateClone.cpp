#include "f4_common.h"
#include "NiRefObject.h"
#include "BSFixedString.h"
#include "Setting.h"
#include "NiObject.h"
#include "types/BSGeometry.h"
#include "types/BSFadeNode.h"
#include "types/NiCloningProcess.h"
#include "types/NiNode.h"
#include "types/NiRTTI.h"
#include "types/NiSwitchNode.h"

// The memory contexts the game files allocations under; their names are not known here.
enum MEM_CONTEXT
{
};

// Files the thread's allocations under one memory context while it lives.  src: PC_PDB_2019 0x1400078e0 (constructor)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bUnknown, const char* pFile, int iLine)
        : eOldContext(static_cast<MEM_CONTEXT>(etMemContextS))
    {
        etMemContextS = eContext;
    }
    ~AutoMemContext() { etMemContextS = eOldContext; }

    MEM_CONTEXT eOldContext;
};

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
    void* Allocate(size_t auiSize, unsigned int auiAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apManager, unsigned int* apState);
};

inline void* operator new(size_t auiSize)
{
    return MemoryManager::GetSingleton().Allocate(auiSize, 0, false);
}

class NiColorA
{
public:
    NiColorA(float fR = 0.0f, float fG = 0.0f, float fB = 0.0f, float fA = 0.0f) : r(fR), g(fG), b(fB), a(fA) {}

    float r;
    float g;
    float b;
    float a;
};

// Opaque black (0, 0, 0, 1); the real symbol name is not in the map.
extern const NiColorA NiColorA_BLACK;




class NiExtraData : public NiObject
{
public:
    NiExtraData();
    void CopyMembers(NiExtraData* pkDest, NiCloningProcess& kCloning);

    BSFixedString m_kName;
};

class NiColorExtraData : public NiExtraData
{
public:
    NiColorExtraData() { m_kColorA = NiColorA_BLACK; }
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);

    NiColorA m_kColorA;
};

// src: PC_PDB_2019 0x141bd0d70
NiObject* NiColorExtraData::CreateClone(NiCloningProcess& kCloning)
{
    AutoMemContext kMemContext(static_cast<MEM_CONTEXT>(0x3c), false, 0, 0);
    NiColorExtraData* pkClone = new NiColorExtraData;
    CopyMembers(pkClone, kCloning);
    pkClone->m_kColorA = m_kColorA;
    return pkClone;
}
