// Functions of bsmain/BSMultiBound in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <new>
#include "NiPointer.h"
#include "types/NiCloningProcess.h"
#include "types/BSMultiBoundShape.h"

// @f4 0x141caa510  bsmain/BSMultiBound.cpp:58
namespace ns_BSMultiBound_CreateClone {


// src: PC_PDB_2019 (class key); virtual slots before CreateClone are placeholders
class NiObject : public NiRefObject {
protected:
    NiObject();                                                       // 0x141b94ee0
public:
    virtual void GetRTTI();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual NiObject* CreateClone(NiCloningProcess& arCloneData);    // slot 26 (+0xd0)

    void CopyMembers(NiObject* apDest, NiCloningProcess& arCloneData); // 0x141b949a0
    void* operator new(size_t uiSize) { return MemoryManager::Instance().Allocate(uiSize, 0, false); }
};


// src: PC_PDB_2019 (layout)
class BSMultiBound : public NiObject {
public:
    BSMultiBound() : spShape(0)
    {
        uiBoundFrameCount = 0;
        spShape = 0;
    }
    virtual NiObject* CreateClone(NiCloningProcess& arCloneData);

    volatile unsigned int uiBoundFrameCount;                          // 0x10
    NiPointer<BSMultiBoundShape> spShape;                             // 0x18
};

// src: PC_PDB_2019 0x141caa510
NiObject* BSMultiBound::CreateClone(NiCloningProcess& arCloneData)
{
    BSMultiBound* pClone = new BSMultiBound;
    CopyMembers(pClone, arCloneData);
    pClone->spShape = static_cast<BSMultiBoundShape*>(spShape->CreateClone(arCloneData));
    return pClone;
}
}   // namespace ns_BSMultiBound_CreateClone

// @f4 0x141caa7e0  bsmain/BSMultiBound.cpp:158
namespace ns_BSMultiBound_CreateObject {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state) throw();

class MultiBoundBase_NiObject_ctor {
public:
    MultiBoundBase_NiObject_ctor() throw();
    virtual ~MultiBoundBase_NiObject_ctor();
    uint32_t refCount;
};

class BSMultiBoundShape {
public:
    virtual ~BSMultiBoundShape();
    virtual void DeleteThis();
    uint32_t m_uiRefCount;
};

struct ShapeRef {
    ShapeRef() : p(0) {}
    void Reset() {
        BSMultiBoundShape* old = p;
        if (old) {
            p = 0;
            if (_InterlockedDecrement((long*)&old->m_uiRefCount) == 0)
                old->DeleteThis();
        }
    }
    BSMultiBoundShape* p;
};

class BSMultiBound : public MultiBoundBase_NiObject_ctor {
public:
    BSMultiBound() { count = 0; shape.Reset(); }
    virtual ~BSMultiBound();
    uint32_t count;
    ShapeRef shape;
};

BSMultiBound* BSMultiBound_CreateObject()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Instance_cbuffer.Allocate(0x20, 0, false);
    if (memory)
        return new (memory) BSMultiBound;
    return 0;
}
}   // namespace ns_BSMultiBound_CreateObject
