// Functions of gamebryo/corelibs/niparticle/NiPSysColliderManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <new>
#include "types/NiCloningProcess.h"

// @f4 0x141c6d0d0  gamebryo/corelibs/niparticle/NiPSysColliderManager.cpp:103
extern char MemoryManager_Instance_cbuffer;      // the memory manager
extern int MemoryManager_Instance_uiinitFence;       // its initialization state (2 = ready)
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }


class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long m_uiRefCount;
};

class NiObject : public NiRefObject
{
public:
    virtual void GetRTTI(); virtual void v3(); virtual void v4();
    virtual void IsSwitchNode(); virtual void IsFadeNode(); virtual void IsMultiBoundNode(); virtual void IsGeometry(); virtual void IsTriStrips();
    virtual void IsTriShape(); virtual void IsDynamicTriShape(); virtual void IsSegmentedTriShape(); virtual void IsSubIndexTriShape(); virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom(); virtual void IsNiTriShape(); virtual void IsParticlesGeom(); virtual void IsParticleSystem(); virtual void IsLinesGeom();
    virtual void IsLight(); virtual void IsBhkNiCollisionObject(); virtual void IsBhkBlendCollisionObject(); virtual void IsBhkRigidBody(); virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
};

class NiPSysCollider : public NiObject
{
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer& operator=(T* pObject)
    {
        T* pOld = m_pObject;
        if (pOld != pObject)
        {
            if (pObject)
                _InterlockedIncrement(&pObject->m_uiRefCount);
            m_pObject = pObject;
            if (pOld)
            {
                if (AtomicDecrement(&pOld->m_uiRefCount) == 0)
                    pOld->DeleteThis();
            }
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class NiPSysModifier_ctor_ : public NiObject
{
public:
    NiPSysModifier_ctor_() throw();
    void NiPSysModifier_CopyMembers(NiPSysModifier_ctor_* clone, NiCloningProcess& cloning) throw();   // CopyMembers

    char data[0x30 - 0x10];
};

class NiPSysColliderManager : public NiPSysModifier_ctor_
{
public:
    NiPSysColliderManager() throw() { m_spColliders.m_pObject = 0; }

    static void* operator new(size_t size) throw()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(size, 0, false);
    }

    virtual NiObject* CreateClone(NiCloningProcess& kCloning);

    NiPointer<NiPSysCollider> m_spColliders;     // 0x30
};

// src: PC_PDB_2019 0x141c6d0d0
NiObject* NiPSysColliderManager::CreateClone(NiCloningProcess& kCloning)
{
    ScopedMemoryContext context(0x3e);
    NiPSysColliderManager* pClone = new NiPSysColliderManager;
    NiPSysModifier_CopyMembers(pClone, kCloning);
    if (m_spColliders)
        pClone->m_spColliders = (NiPSysCollider*)m_spColliders->CreateClone(kCloning);
    return pClone;
}
