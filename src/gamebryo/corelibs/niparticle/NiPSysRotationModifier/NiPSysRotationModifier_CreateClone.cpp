#include "f4_common.h"
#include "NiRefObject.h"
#include "Setting.h"
#include "MemoryManager.h"
#include "NiObject.h"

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

class NiPoint3
{
public:
    NiPoint3& operator=(const NiPoint3& kPoint)
    {
        x = kPoint.x;
        y = kPoint.y;
        z = kPoint.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

// The point (1, 0, 0) in .data; likely the unit X axis constant (guess).
extern const NiPoint3 NiPoint3_UNIT_X;


class NiNode;
class NiRTTI;
class BSGeometry;
class NiSwitchNode;
class BSFadeNode;
class NiCloningProcess;


class BSStringPool
{
public:
    struct Entry;
};

class BSFixedString
{
    BSStringPool::Entry* pData;
};
class NiParticleSystem;

class NiPSysModifier : public NiObject
{
public:
    void CopyMembers(NiPSysModifier* pkDest, NiCloningProcess& kCloning);

protected:
    NiPSysModifier();

    BSFixedString m_kName;
    unsigned int m_uiOrder;
    NiParticleSystem* m_pkTarget;
    bool m_bActive;
};

class NiPSysRotationModifier : public NiPSysModifier
{
public:
    NiPSysRotationModifier()
        : m_fInitialRotSpeed(0.0f), m_fInitialRotSpeedVar(0.0f), m_fInitialRotAngle(0.0f),
          m_fInitialRotAngleVar(0.0f)
    {
        m_kInitialAxis = NiPoint3_UNIT_X;
        m_bRandomInitialAxis = true;
        m_bRandomRotSpeedSign = false;
    }
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);

    float m_fInitialRotSpeed;
    float m_fInitialRotSpeedVar;
    float m_fInitialRotAngle;
    float m_fInitialRotAngleVar;
    NiPoint3 m_kInitialAxis;
    bool m_bRandomInitialAxis;
    bool m_bRandomRotSpeedSign;
};

// src: PC_PDB_2019 0x141c77f90
NiObject* NiPSysRotationModifier::CreateClone(NiCloningProcess& kCloning)
{
    AutoMemContext kMemContext(static_cast<MEM_CONTEXT>(0x3e), false, 0, 0);
    NiPSysRotationModifier* pkClone = new NiPSysRotationModifier;
    CopyMembers(pkClone, kCloning);
    pkClone->m_fInitialRotSpeed = m_fInitialRotSpeed;
    pkClone->m_fInitialRotSpeedVar = m_fInitialRotSpeedVar;
    pkClone->m_bRandomRotSpeedSign = m_bRandomRotSpeedSign;
    pkClone->m_fInitialRotAngle = m_fInitialRotAngle;
    pkClone->m_fInitialRotAngleVar = m_fInitialRotAngleVar;
    pkClone->m_bRandomInitialAxis = m_bRandomInitialAxis;
    pkClone->m_kInitialAxis = m_kInitialAxis;
    return pkClone;
}
