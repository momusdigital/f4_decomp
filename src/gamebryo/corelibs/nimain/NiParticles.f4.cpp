// Functions of gamebryo/corelibs/nimain/NiParticles in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include "NiBound.h"
#include "NiTransform.h"
#include "NiPoint3.h"
#include "BSFixedString.h"
#include <new>
#include "NiObject.h"
#include "Setting.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "NiObjectNET.h"
#include "NiPointer.h"
#include "types/BSFadeNode.h"
#include "types/NiCloningProcess.h"
#include "types/NiCollisionObject.h"
#include "types/NiNode.h"

// @f4 0x141bb6900  gamebryo/corelibs/nimain/NiParticles.cpp:59
namespace ns_NiParticles_CreateClone {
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


class NiRTTI;
class BSGeometry;
class NiSwitchNode;



template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    T* m_pObject;
};

class NiProperty;
class NiParticlesData;

namespace BSSkin
{
class Instance;
}

class NiAVObject : public NiObjectNET
{
public:
    // Holds 16-byte aligned transforms, so it is allocated aligned.
    static void* operator new(size_t auiSize)
    {
        return MemoryManager::Instance().Allocate(auiSize, 16, true);
    }

    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiPointer<NiCollisionObject> m_spCollisionObject;
    uint64_t m_uFlags;
    uint64_t uiUserData;
    float fFadeAmount;
    unsigned char eMultType;
    unsigned char cMeshLODFadingLevel;
    unsigned char ucCurrentMeshLODLevel;
    unsigned char ucPreviousMeshLODLevel;
};

class BSGeometry : public NiAVObject
{
public:
    BSGeometry();

    NiBound kModelBound;
    NiPointer<NiProperty> spProperties[2];
    NiPointer<BSSkin::Instance> spSkinInstance;
    void* pRendererData;
    uint64_t uiVertexDesc;
    unsigned char ucType;
    bool Registered;
};

// BSGeometry::SetVertexDesc; not yet bound to its real symbol.
void BSGeometry_SetVertexDesc(BSGeometry* apGeometry, uint64_t auiVertexDesc);

class NiParticles : public BSGeometry
{
public:
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    void CopyMembers(NiParticles* pkDest, NiCloningProcess& kCloning);

protected:
    NiParticles()
        : sFarFadeBegin(0), sFarFadeEnd(0), sNearFadeBegin(0), sNearFadeEnd(0)
    {
        m_uFlags |= 0x400000000ULL;   // flag meaning unknown
        ucType = 1;                   // type value meaning unknown
        BSGeometry_SetVertexDesc(this, 0x840200002000031ULL);
    }

    NiPointer<NiParticlesData> m_spModelData;
    unsigned short sFarFadeBegin;
    unsigned short sFarFadeEnd;
    unsigned short sNearFadeBegin;
    unsigned short sNearFadeEnd;
};

// src: PC_PDB_2019 0x141bb6900
NiObject* NiParticles::CreateClone(NiCloningProcess& kCloning)
{
    AutoMemContext kMemContext(static_cast<MEM_CONTEXT>(0x3b), false, 0, 0);
    NiParticles* pkClone = new NiParticles;
    CopyMembers(pkClone, kCloning);
    return pkClone;
}
}   // namespace ns_NiParticles_CreateClone

// @f4 0x141bb6f50  gamebryo/corelibs/nimain/NiParticles.cpp:31
namespace ns_NiParticles_ctor_NiParticlesData {


class NiParticlesData : public NiRefObject
{
};

class BSGeometry
{
public:
    BSGeometry();
    virtual ~BSGeometry();

    char objectState[0x100];
    unsigned __int64 uiFlags;
    char geometryState[0x48];
    unsigned char ucType;
};

void BSGeometry_SetVertexDesc(BSGeometry* geometry, unsigned __int64 auiVertexDesc);

class NiParticles : public BSGeometry
{
public:
    NiParticles(NiParticlesData* pModelData);
    virtual ~NiParticles();

    NiPointer<NiParticlesData> m_spModelData;
    unsigned short sFarFadeBegin;
    unsigned short sFarFadeEnd;
    unsigned short sNearFadeBegin;
    unsigned short sNearFadeEnd;
};

// src: PC_PDB_2019 0x141bb6f50
NiParticles::NiParticles(NiParticlesData* pModelData)
    : sFarFadeBegin(0), sFarFadeEnd(0), sNearFadeBegin(0), sNearFadeEnd(0)
{
    m_spModelData = pModelData;
    uiFlags |= 0x400000000;
    ucType = 1;
    BSGeometry_SetVertexDesc(this, 0x840200002000031);
}
}   // namespace ns_NiParticles_ctor_NiParticlesData
