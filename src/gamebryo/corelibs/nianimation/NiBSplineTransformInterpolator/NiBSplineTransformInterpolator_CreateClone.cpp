#include "f4_common.h"
#include "NiRefObject.h"
#include "Setting.h"
#include "MemoryManager.h"
#include "NiObject.h"
#include "types/NiBSplineData.h"
#include "types/NiBSplineBasisData.h"
#include "types/NiBSplineInterpolator.h"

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


inline void* operator new(size_t auiSize)
{
    return MemoryManager::Instance().Allocate(auiSize, 0, false);
}


class NiNode;
class NiRTTI;
class BSGeometry;
class NiSwitchNode;
class BSFadeNode;
class NiCloningProcess;



class NiPoint3
{
public:
    NiPoint3& operator=(const NiPoint3& point) { x = point.x; y = point.y; z = point.z; return *this; }
    float x;
    float y;
    float z;
};

// 32-byte transform value; member names are not known here.
class NiQuatTransform
{
public:
    NiPoint3 kUnknown00; // meaning unknown
    float fUnknown0C; // meaning unknown
    float fUnknown10; // meaning unknown
    float fUnknown14; // meaning unknown
    float fUnknown18; // meaning unknown
    float fUnknown1C; // meaning unknown
};


class NiBSplineTransformInterpolator : public NiBSplineInterpolator
{
public:
    NiBSplineTransformInterpolator(NiBSplineData* pkData, unsigned int kTransCPHandle, unsigned int kRotCPHandle,
                                   unsigned int kScaleCPHandle, NiBSplineBasisData* pkBasisData);
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);

    NiQuatTransform m_kTransformValue;
    unsigned int m_kTransCPHandle;
    unsigned int m_kRotCPHandle;
    unsigned int m_kScaleCPHandle;
};

// src: PC_PDB_2019 0x141c39280
NiObject* NiBSplineTransformInterpolator::CreateClone(NiCloningProcess& kCloning)
{
    AutoMemContext kMemContext(static_cast<MEM_CONTEXT>(0x74), false, 0, 0);
    NiBSplineTransformInterpolator* pkClone = new NiBSplineTransformInterpolator(0, 0xffff, 0xffff, 0xffff, 0);
    CopyMembers(pkClone, kCloning);
    pkClone->m_kTransformValue = m_kTransformValue;
    pkClone->m_kTransCPHandle = m_kTransCPHandle;
    pkClone->m_kRotCPHandle = m_kRotCPHandle;
    pkClone->m_kScaleCPHandle = m_kScaleCPHandle;
    return pkClone;
}
