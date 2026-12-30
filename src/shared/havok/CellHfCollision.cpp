// Functions of shared/havok/CellHfCollision in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "BSTArray.h"
#include <stdint.h>
#include "NiObject.h"
#include "NiRefObject.h"
#include "hkPlanarPrelude.h"
#include <atomic>
#include <new>
#include <string.h>
#include "BSSpinLock.h"
#include <windows.h>
#include <math.h>
#include <cstdint>
#include <emmintrin.h>
#include "shared/RefBase.h"
#include "shared/ValueBuffer.h"
#include "shared/hkObj.h"
#include "havok_base.h"
#include "shared/hkArr.h"
#include "hknpCollisionTypes.h"
#include "NiPointer.h"
#include "NiAVObject.h"
#include "shared/Sink.h"
#include "fields/hknpShape.h"
#include "types/hkClass.h"
#include "types/hkLocalFrame.h"
#include "types/hkpConstraintData.h"
#include "types/bhkNPCollisionObject.h"
#include "enums/BSContainer.h"

// @f4 0x14005b720  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:889
namespace ns_hkMath_clamp_int_int_int_CellHfCollision {
// src: signed comparisons bound the input to the supplied minimum and maximum.
int ClampSignedInteger(int x, int mi, int ma)
{
    if (x < mi)
        return mi;
    return x > ma ? ma : x;
}
}   // namespace ns_hkMath_clamp_int_int_int_CellHfCollision

// @f4 0x14005b740  shared/havok/CellHfCollision.cpp:70
namespace ns_CellHfCollision_ctor {
extern "C" long NiRefObject_ms_uiObjects;
extern "C" void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a1);
extern "C" void BSTArrayBase_ctor(BSTArrayBase* a1);

class NiRefObject
{
public:
    NiRefObject()
    {
        m_uiRefCount = 0;
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
    }
    virtual void Unknown00();
    unsigned int m_uiRefCount;   // 0x08
};

struct CollisionArray
{
    BSTArrayHeapAllocator m_allocator;   // 0x00
    BSTArrayBase m_base;                 // 0x10

    CollisionArray()
    {
        BSTArrayHeapAllocator_ctor(&m_allocator);
        BSTArrayBase_ctor(&m_base);
    }
};

class CellHfCollision : public NiRefObject
{
public:
    CellHfCollision();
    virtual void DeleteThis();
    CollisionArray CollisionA;   // 0x10
};

CellHfCollision::CellHfCollision()
{
}
}   // namespace ns_CellHfCollision_ctor

// @f4 0x14005b7a0  shared/havok/CellHfCollision.cpp:73
namespace ns_CellHfCollision_dtor {
uint64_t CellHfCollision_Kill();
uint64_t BSTArray_NiPointer_bhkNPCollisionObject_BSTArrayHeapAllocator_dtor(uint64_t);

extern unsigned char CellHfCollision_vftable[];
extern unsigned char NiRefObject_vftable[];
extern volatile long NiRefObject_ms_uiObjects;

uint64_t CellHfCollision_dtor(uint64_t self)
{
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(CellHfCollision_vftable);
    CellHfCollision_Kill();
    BSTArray_NiPointer_bhkNPCollisionObject_BSTArrayHeapAllocator_dtor(self + 0x10);
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(NiRefObject_vftable);
    _InterlockedDecrement(&NiRefObject_ms_uiObjects);
    return reinterpret_cast<uintptr_t>(NiRefObject_vftable);
}
}   // namespace ns_CellHfCollision_dtor

// @f4 0x14005c2c0  shared/havok/CellHfCollision.cpp:209
#pragma push_macro("NIOBJ_VSLOT")
namespace ns_CellHfCollision_Add {
class bhkWorld;


#define NIOBJ_VSLOT(n) virtual void VirtualSlot##n();

// NiObject: slots 2..39 (0x10..0x138) are not modelled by name here.
class NiCollisionObject : public NiObject
{
public:
    virtual void SetSceneGraphObject(NiAVObject* apSceneObject);   // slot 40 (+0x140)
    NIOBJ_VSLOT(41) NIOBJ_VSLOT(42) NIOBJ_VSLOT(43) NIOBJ_VSLOT(44) NIOBJ_VSLOT(45)

    NiAVObject* pSceneObject;   // 10
};

class bhkNPCollisionObject : public NiCollisionObject
{
public:
    virtual void AddToWorld(bhkWorld& arWorld);   // slot 46 (+0x170)
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator {
    public:
        iterator(T* ap) : p(ap) {}
        T& operator*() const { return *p; }
        T* operator->() const { return p; }
        iterator& operator++() { ++p; return *this; }
        bool operator!=(const iterator& o) const { return p != o.p; }
        bool operator==(const iterator& o) const { return p == o.p; }
        T* p;
    };
    uint32_t QSize() const { return size; }
    bool IsEmpty() const { return size == 0; }
    iterator begin() { return iterator(IsEmpty() ? 0 : (T*)this->data); }
    iterator end() { return iterator(IsEmpty() ? 0 : (T*)this->data + QSize()); }
};

class CellHfCollision : public NiRefObject
{
public:
    bool Add(bhkWorld* apWorld);

    BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator> CollisionA;   // 10
};

// src: PC_PDB_2019 0x14005c2c0
bool CellHfCollision::Add(bhkWorld* apWorld)
{
    if (apWorld)
    {
        for (NiPointer<bhkNPCollisionObject>& spObject : CollisionA)
        {
            bhkNPCollisionObject* pObject = spObject;
            NiAVObject* pSceneObject = pObject->pSceneObject;
            pObject->SetSceneGraphObject(0);
            pObject->AddToWorld(*apWorld);
            pObject->SetSceneGraphObject(pSceneObject);
        }
    }
    return false;
}
}   // namespace ns_CellHfCollision_Add
#pragma pop_macro("NIOBJ_VSLOT")

// @f4 0x14005c390  shared/havok/CellHfCollision.cpp:94
namespace ns_CellHfCollision_Remove {
class bhkNPCollisionObject {
public:
    virtual void V00(); virtual void DeleteThis(); virtual void GetRTTI(); virtual void V03();
    virtual void V04(); virtual void IsSwitchNode(); virtual void IsFadeNode(); virtual void IsMultiBoundNode();
    virtual void IsGeometry(); virtual void IsTriStrips(); virtual void IsTriShape(); virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape(); virtual void IsSubIndexTriShape(); virtual void IsNiGeometry(); virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape(); virtual void IsParticlesGeom(); virtual void IsParticleSystem(); virtual void IsLinesGeom();
    virtual void IsLight(); virtual void IsBhkNiCollisionObject(); virtual void IsBhkBlendCollisionObject(); virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint(); virtual void IsbhkNPCollisionObject(); virtual void CreateClone(); virtual void LoadBinary();
    virtual void LinkObject(); virtual void RegisterStreamables(); virtual void SaveBinary(); virtual void IsEqual();
    virtual void ProcessClone(); virtual void PostLinkObject(); virtual void StreamCanSkip(); virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize(); virtual void GetGroup(); virtual void SetGroup(); virtual void IsNiControllerManager();
    virtual void SetSceneGraphObject(); virtual void UpdateWorldData(); virtual void Initialize(); virtual void Convert();
    virtual void LockMotionImpl(); virtual void CreateInstance(); virtual void AddToWorld();
    virtual void RemoveFromWorld();
};


struct CollisionArray : BSTArrayHeapAllocator, BSTArrayBase {
    NiPointer<bhkNPCollisionObject>* begin() { return !size ? 0 : (NiPointer<bhkNPCollisionObject>*)data; }
    NiPointer<bhkNPCollisionObject>* end() { return !size ? 0 : (NiPointer<bhkNPCollisionObject>*)data + size; }
};


class CellHfCollision : public NiRefObject {
public:
    void Remove();
    CollisionArray CollisionA;
};

// src: PC_PDB_2019 0x14005c390
void CellHfCollision::Remove()
{
    for (NiPointer<bhkNPCollisionObject>& obj : CollisionA) {
        obj->RemoveFromWorld();
    }
}
}   // namespace ns_CellHfCollision_Remove

// @f4 0x14005c3f0  shared/havok/CellHfCollision.cpp:238
namespace ns_CellHfCollision_CalcAabb {
class bhkNPCollisionObject { public: const hknpBody* GetBody() const; };
template<class T,class Allocator> class BSTArray {
public:
 Allocator allocator;
 BSTArrayBase base;
 const T* begin() const { if(base.size==0) return 0; return static_cast<const T*>(allocator.data); }
 const T* end() const { if(base.size==0) return 0; return static_cast<const T*>(allocator.data)+base.size; }
};
class CellHfCollision : public NiRefObject {
public:
 BSTArray<NiPointer<bhkNPCollisionObject>,BSTArrayHeapAllocator> CollisionA;
 void CalcAabb(hkAabb&) const;
};
// src: PC_PDB_2019 0x14005c3f0
void CellHfCollision::CalcAabb(hkAabb& arAabb) const {
 const NiPointer<bhkNPCollisionObject>* current=CollisionA.begin();
 const NiPointer<bhkNPCollisionObject>* last=CollisionA.end();
 for(;current!=last;++current) {
  if(*current) {
   const hknpBody* body=(*current)->GetBody();
   if(body && body->m_shape) {
    hkAabb bounds;
    body->m_shape->calcAabb(body->m_transform,bounds);
    arAabb.includeAabb(bounds);
   }
  }
 }
}
}   // namespace ns_CellHfCollision_CalcAabb

// @f4 0x14005cb90  shared/havok/CellHfCollision.cpp:325
namespace ns_CellHfCollision_LoadChunkData {
struct TESFile {
    unsigned char header[0x2b8];
    unsigned int m_actualChunkSize;
};

struct hkReferencedObject {
    virtual void Reserved0();
    virtual void Reserved1();
    virtual void getClassType();
    virtual void Destroy();
    volatile long refAndFlags;
};

void MemoryManager_AutoScrapBuffer_ctor_uint64(char**, unsigned int, unsigned int);
void MemoryManager_AutoScrapBuffer_dtor(char**);
bool TESFile_GetChunkData_uint(TESFile*, void*, unsigned int);
hkReferencedObject* hkSerializeUtil_loadObject_hknpShape(char*, unsigned int, int);
void BSTArray_hkRefPtr_hknpShape_BSTArrayHeapAllocator_Add_hkRefPtr_hknpShape(Sink*, hkReferencedObject**);

static void AddRef(hkReferencedObject* p)
{
    if (p && (((unsigned short*)&p->refAndFlags)[1] != 0)) {
        long old, desired;
        do {
            old = p->refAndFlags;
            desired = old ^ (((old + 1) ^ old) & 0xffff);
        } while (_InterlockedCompareExchange(&p->refAndFlags, desired, old) != old);
    }
}

static void Release(hkReferencedObject* p)
{
    if (p && (((unsigned short*)&p->refAndFlags)[1] != 0)) {
        long old, desired;
        do {
            old = p->refAndFlags;
            desired = old ^ (((old - 1) ^ old) & 0xffff);
        } while (_InterlockedCompareExchange(&p->refAndFlags, desired, old) != old);
        if ((desired & 0xffff) == 0)
            p->Destroy();
    }
}

void CellHfCollision_LoadChunkData(TESFile& reader, Sink* arLoadHfDataA)
{
    unsigned int size = reader.m_actualChunkSize;
    char* buffer;
    MemoryManager_AutoScrapBuffer_ctor_uint64(&buffer, size, 8);
    TESFile_GetChunkData_uint(&reader, buffer, size);
    hkReferencedObject* entry = hkSerializeUtil_loadObject_hknpShape(buffer, size, 0);
    AddRef(entry);
    hkReferencedObject* argument = entry;
    BSTArray_hkRefPtr_hknpShape_BSTArrayHeapAllocator_Add_hkRefPtr_hknpShape(arLoadHfDataA, &argument);
    Release(entry);
    MemoryManager_AutoScrapBuffer_dtor(&buffer);
}
}   // namespace ns_CellHfCollision_LoadChunkData

// @f4 0x14005cc80  shared/havok/CellHfCollision.cpp:83
namespace ns_CellHfCollision_lambda_99ec5571_operator_call {
class NiCollisionObject {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual void ReservedSlot20() = 0;
    virtual void ReservedSlot21() = 0;
    virtual void ReservedSlot22() = 0;
    virtual void ReservedSlot23() = 0;
    virtual void ReservedSlot24() = 0;
    virtual void ReservedSlot25() = 0;
    virtual void ReservedSlot26() = 0;
    virtual void ReservedSlot27() = 0;
    virtual void ReservedSlot28() = 0;
    virtual void ReservedSlot29() = 0;
    virtual void ReservedSlot30() = 0;
    virtual void ReservedSlot31() = 0;
    virtual void ReservedSlot32() = 0;
    virtual void ReservedSlot33() = 0;
    virtual void ReservedSlot34() = 0;
    virtual void ReservedSlot35() = 0;
    virtual void ReservedSlot36() = 0;
    virtual void ReservedSlot37() = 0;
    virtual void ReservedSlot38() = 0;
    virtual void ReservedSlot39() = 0;
    virtual uint64_t SetSceneGraphObject(uint64_t) = 0;
};
class NiRefObject {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t DeleteThis() = 0;
};

uint32_t CellHfCollision_lambda_99ec5571_operator_call(uint64_t self, uint64_t pcolObj)
{
    const uint64_t value61 = *reinterpret_cast<const uint64_t*>(pcolObj + 0x10);
    if (!(value61 == 0)) {
        const uint64_t value151 = *reinterpret_cast<const uint64_t*>(value61 + 0x100);
        if (!(value151 == 0)) {
            *reinterpret_cast<uint64_t*>(value61 + 0x100) = 0;
            const uint32_t atomicValue381 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value151 + 0x8)->fetch_sub(1) - 1);
            if (!(atomicValue381 != 0)) {
                const uint64_t value441 = *reinterpret_cast<const uint64_t*>(value151);
                reinterpret_cast<NiRefObject*>(value151)->DeleteThis();
            }
        }
        const uint64_t value501 = *reinterpret_cast<const uint64_t*>(value61 + 0x100);
        if (!(value501 == 0)) {
            const uint64_t value621 = *reinterpret_cast<const uint64_t*>(value501 + 0x10);
            if (!(value621 == value61)) {
                const uint64_t value681 = *reinterpret_cast<const uint64_t*>(value501);
                reinterpret_cast<NiCollisionObject*>(value501)->SetSceneGraphObject(value61);
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_CellHfCollision_lambda_99ec5571_operator_call

// @f4 0x14005ccf0  shared/havok/CellHfCollision.cpp:87
namespace ns_CellHfCollision_lambda_99ec5571_helper_func_cdecl {
class NiCollisionObject {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual void ReservedSlot20() = 0;
    virtual void ReservedSlot21() = 0;
    virtual void ReservedSlot22() = 0;
    virtual void ReservedSlot23() = 0;
    virtual void ReservedSlot24() = 0;
    virtual void ReservedSlot25() = 0;
    virtual void ReservedSlot26() = 0;
    virtual void ReservedSlot27() = 0;
    virtual void ReservedSlot28() = 0;
    virtual void ReservedSlot29() = 0;
    virtual void ReservedSlot30() = 0;
    virtual void ReservedSlot31() = 0;
    virtual void ReservedSlot32() = 0;
    virtual void ReservedSlot33() = 0;
    virtual void ReservedSlot34() = 0;
    virtual void ReservedSlot35() = 0;
    virtual void ReservedSlot36() = 0;
    virtual void ReservedSlot37() = 0;
    virtual void ReservedSlot38() = 0;
    virtual void ReservedSlot39() = 0;
    virtual uint64_t SetSceneGraphObject(uint64_t) = 0;
};
class NiRefObject {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t DeleteThis() = 0;
};

uint32_t CellHfCollision_lambda_99ec5571_helper_func_cdecl(uint64_t pcolObj)
{
    const uint64_t value61 = *reinterpret_cast<const uint64_t*>(pcolObj + 0x10);
    if (!(value61 == 0)) {
        const uint64_t value151 = *reinterpret_cast<const uint64_t*>(value61 + 0x100);
        if (!(value151 == 0)) {
            *reinterpret_cast<uint64_t*>(value61 + 0x100) = 0;
            const uint32_t atomicValue381 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value151 + 0x8)->fetch_sub(1) - 1);
            if (!(atomicValue381 != 0)) {
                const uint64_t value441 = *reinterpret_cast<const uint64_t*>(value151);
                reinterpret_cast<NiRefObject*>(value151)->DeleteThis();
            }
        }
        const uint64_t value501 = *reinterpret_cast<const uint64_t*>(value61 + 0x100);
        if (!(value501 == 0)) {
            const uint64_t value621 = *reinterpret_cast<const uint64_t*>(value501 + 0x10);
            if (!(value621 == value61)) {
                const uint64_t value681 = *reinterpret_cast<const uint64_t*>(value501);
                reinterpret_cast<NiCollisionObject*>(value501)->SetSceneGraphObject(value61);
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_CellHfCollision_lambda_99ec5571_helper_func_cdecl

// @f4 0x14005cd70  shared/havok/CellHfCollision.cpp:96
struct I {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9();
    virtual void f10();
    virtual void f11();
    virtual void f12();
    virtual void f13();
    virtual void f14();
    virtual void f15();
    virtual void f16();
    virtual void f17();
    virtual void f18();
    virtual void f19();
    virtual void f20();
    virtual void f21();
    virtual void f22();
    virtual void f23();
    virtual void f24();
    virtual void f25();
    virtual void f26();
    virtual void f27();
    virtual void f28();
    virtual void f29();
    virtual void f30();
    virtual void f31();
    virtual void f32();
    virtual void f33();
    virtual void f34();
    virtual void f35();
    virtual void f36();
    virtual void f37();
    virtual void f38();
    virtual void f39();
    virtual void f40();
    virtual void f41();
    virtual void f42();
    virtual void f43();
    virtual void f44();
    virtual void f45();
    virtual void f46();
    virtual void f47();
};

int CellHfCollision_lambda_c751aa84_operator_call(void* a, I* p)
{
    p->f47();
    return 1;
}

// @f4 0x14005cd90  shared/havok/CellHfCollision.cpp:99
namespace ns_CellHfCollision_lambda_c751aa84_helper_func_cdecl {
struct bhkNPCollisionObject {
    virtual void f0();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void f3();
    virtual void f4();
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
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void SetSceneGraphObject();
    virtual void UpdateWorldData();
    virtual void Initialize();
    virtual void Convert();
    virtual void LockMotionImpl();
    virtual void CreateInstance();
    virtual void AddToWorld();
    virtual void RemoveFromWorld();
};

int CellHfCollision_lambda_c751aa84_helper_func_cdecl(bhkNPCollisionObject* pcolObj)
{
    pcolObj->RemoveFromWorld();
    return BSContainer::Continue;
}
}   // namespace ns_CellHfCollision_lambda_c751aa84_helper_func_cdecl

// @f4 0x14005cdd0  shared/havok/CellHfCollision.cpp:213
namespace ns_CellHfCollision_lambda_d499f39c_operator_call {
class NiCollisionObject {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual void ReservedSlot20() = 0;
    virtual void ReservedSlot21() = 0;
    virtual void ReservedSlot22() = 0;
    virtual void ReservedSlot23() = 0;
    virtual void ReservedSlot24() = 0;
    virtual void ReservedSlot25() = 0;
    virtual void ReservedSlot26() = 0;
    virtual void ReservedSlot27() = 0;
    virtual void ReservedSlot28() = 0;
    virtual void ReservedSlot29() = 0;
    virtual void ReservedSlot30() = 0;
    virtual void ReservedSlot31() = 0;
    virtual void ReservedSlot32() = 0;
    virtual void ReservedSlot33() = 0;
    virtual void ReservedSlot34() = 0;
    virtual void ReservedSlot35() = 0;
    virtual void ReservedSlot36() = 0;
    virtual void ReservedSlot37() = 0;
    virtual void ReservedSlot38() = 0;
    virtual void ReservedSlot39() = 0;
    virtual uint64_t SetSceneGraphObject(uint32_t) = 0;
};
typedef uint64_t (*MemberCallback_30)(uint64_t, uint64_t);
class DispatchInterface_3f {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual void ReservedSlot20() = 0;
    virtual void ReservedSlot21() = 0;
    virtual void ReservedSlot22() = 0;
    virtual void ReservedSlot23() = 0;
    virtual void ReservedSlot24() = 0;
    virtual void ReservedSlot25() = 0;
    virtual void ReservedSlot26() = 0;
    virtual void ReservedSlot27() = 0;
    virtual void ReservedSlot28() = 0;
    virtual void ReservedSlot29() = 0;
    virtual void ReservedSlot30() = 0;
    virtual void ReservedSlot31() = 0;
    virtual void ReservedSlot32() = 0;
    virtual void ReservedSlot33() = 0;
    virtual void ReservedSlot34() = 0;
    virtual void ReservedSlot35() = 0;
    virtual void ReservedSlot36() = 0;
    virtual void ReservedSlot37() = 0;
    virtual void ReservedSlot38() = 0;
    virtual void ReservedSlot39() = 0;
    virtual uint64_t SetSceneGraphObject(uint64_t) = 0;
};

uint32_t CellHfCollision_lambda_d499f39c_operator_call(uint64_t self, uint64_t pcolObj)
{
    const uint64_t value181 = *reinterpret_cast<const uint64_t*>(pcolObj + 0x10);
    reinterpret_cast<NiCollisionObject*>(pcolObj)->SetSceneGraphObject(0);
    const uint64_t value391 = *reinterpret_cast<const uint64_t*>(pcolObj);
    const uint64_t value421 = *reinterpret_cast<const uint64_t*>(self);
    (*reinterpret_cast<const MemberCallback_30*>(value391 + 0x170))(pcolObj, value421);
    reinterpret_cast<DispatchInterface_3f*>(pcolObj)->SetSceneGraphObject(value181);
    return BSContainer::Continue;
}
}   // namespace ns_CellHfCollision_lambda_d499f39c_operator_call

// @f4 0x14005ce40  shared/havok/CellHfCollision.cpp:241
namespace ns_CellHfCollision_lambda_03967178_operator_call {
struct Bound
{
    __m128 min;
    __m128 max;
};

struct hknpShape
{
    virtual void v00();
    virtual void v01();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void getType();
    virtual void calcSize();
    virtual void GetBound(void* node, Bound* out);
};

struct Node
{
    char pad00[0x48];
    hknpShape* shape;     // 0x48
};

Node* bhkNPCollisionObject_GetBody(void* object);

class BoundAccumulator
{
public:
    int CellHfCollision_lambda_03967178_operator_call(void* object);

    Bound* total;     // 0x00
};

int BoundAccumulator::CellHfCollision_lambda_03967178_operator_call(void* pcolObj)
{
    if (pcolObj)
    {
        Node* node = bhkNPCollisionObject_GetBody(pcolObj);
        if (node && node->shape)
        {
            Bound aabb;
            node->shape->GetBound(node, &aabb);
            Bound* t = total;
            __m128 lo = t->min;
            __m128 hi = t->max;
            t->min = _mm_min_ps(lo, aabb.min);
            t->max = _mm_max_ps(hi, aabb.max);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_CellHfCollision_lambda_03967178_operator_call

// @f4 0x14005cea0  bscore/BSTArray.inl:629
struct Outer_cea0 { void* data; uint32_t cap; char pad[4]; BSTArrayBase array; };
uint32_t BSTArray_Add_NiPointer_bhkNPCollisionObject(Outer_cea0* self, void* obj)
{
    uint32_t cap = self->cap;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> f((BSTArrayHeapAllocator*)self);
    uint32_t idx = self->array.AddUninitialized(f, cap, 8);
    if (idx != 0xFFFFFFFFu) {
        void* data = self->data;
        void** slot = (void**)((char*)data + (uint64_t)idx * 8);
        if (slot) {
            *slot = obj;
            if (obj)
                _InterlockedIncrement((long*)((char*)obj + 8));
        }
    }
    return idx;
}

// @f4 0x14005cf10  bscore/BSTArray.inl:629
namespace ns_BSTArray_hkRefPtr_hknpShape_BSTArrayHeapAllocator_Add_hkRefPtr_hknpShape {
extern "C" long _InterlockedCompareExchange(long*, long, long);

class hkReferencedObject {
public:
    virtual void Unk0();
    virtual void Unk1();
    virtual void getClassType();
    virtual void Destroy();
    union RefCountWord {
        uint32_t value;
        struct { uint16_t referenceCount; uint16_t memSizeAndFlags; };
    };
    RefCountWord refCount;
};

struct ArrayContainer {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;
};

extern "C" void BSTArray_ConstructItems_hknpShape(ArrayContainer* container, uint32_t index, uint32_t count, hkReferencedObject** object);

uint32_t BSTArray_hkRefPtr_hknpShape_BSTArrayHeapAllocator_Add_hkRefPtr_hknpShape(ArrayContainer* container, hkReferencedObject** aP0)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&container->allocator);
    uint32_t index = container->array.AddUninitialized(functor, container->allocator.capacity, 8);

    if (index != 0xFFFFFFFFu) {
        hkReferencedObject* object = *aP0;
        if (object != nullptr) {
            if (object->refCount.memSizeAndFlags != 0) {
                uint32_t oldValue;
                uint32_t newValue;
                do {
                    oldValue = object->refCount.value;
                    newValue = (oldValue & 0xFFFF0000u) | ((oldValue + 1u) & 0xFFFFu);
                } while (_InterlockedCompareExchange((long*)&object->refCount.value, (long)newValue, (long)oldValue) != (long)oldValue);
            }
        }
        hkReferencedObject* stored = *aP0;
        BSTArray_ConstructItems_hknpShape(container, index, 1, &stored);
    }

    hkReferencedObject* oldObject = *aP0;
    if (oldObject != nullptr) {
        if (oldObject->refCount.memSizeAndFlags != 0) {
            uint32_t oldValue;
            uint32_t newValue;
            do {
                oldValue = oldObject->refCount.value;
                newValue = (oldValue & 0xFFFF0000u) | ((oldValue - 1u) & 0xFFFFu);
            } while (_InterlockedCompareExchange((long*)&oldObject->refCount.value, (long)newValue, (long)oldValue) != (long)oldValue);
            if ((uint16_t)newValue == 0)
                oldObject->Destroy();
        }
    }
    *aP0 = nullptr;
    return index;
}
}   // namespace ns_BSTArray_hkRefPtr_hknpShape_BSTArrayHeapAllocator_Add_hkRefPtr_hknpShape

// @f4 0x14005d030  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_hknpShape {
// addr: 0x14005d030
// src: public symbol name, PC_PDB_2019 0x14005d030

inline void* operator new(size_t, void* apPlace) throw() { return apPlace; }
inline void operator delete(void*, void*) throw() {}


struct LocalBSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
    void BSTArray_ConstructItems_hknpShape(unsigned int aiStartIndex, unsigned int aiCount, hkRefPtr<hknpShape> aP0);
};

void LocalBSTArray::BSTArray_ConstructItems_hknpShape(unsigned int aiStartIndex, unsigned int aiCount, hkRefPtr<hknpShape> aP0)
{
    hkRefPtr<const hknpShape>* pDest = (hkRefPtr<const hknpShape>*)data + aiStartIndex;
    if (aiCount)
    {
        size_t i = aiCount;
        do
        {
            if (pDest)
            {
                new (pDest) hkRefPtr<const hknpShape>(aP0);
            }
            ++pDest;
        } while (--i);
    }
}
}   // namespace ns_BSTArray_ConstructItems_hknpShape

// @f4 0x14005d0f0  bscore/BSTArray.h:712
namespace ns_BSTArray_ForEach_lambda_03967178 {
void* bhkNPCollisionObject_GetBody(void* obj);

struct Bounds
{
    __m128 lo;
    __m128 hi;
};

class hknpShape
{
public:
    virtual void Dummy00();
    virtual void Dummy08();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void getType();
    virtual void calcSize();
    virtual void GetBounds(void* node, Bounds* out);
};

struct Node
{
    char pad00[0x48];
    hknpShape* source; // 0x48
};

struct ObjList
{
    void** data;        // 0x00
    uint32_t capacity;  // 0x08
    uint32_t pad0c;
    uint32_t size;      // 0x10

    void** begin() { return size == 0 ? 0 : data; }
    void** end() { return size == 0 ? 0 : data + size; }
};

int BSTArray_ForEach_lambda_03967178(ObjList* list, Bounds** functor)
{
    void** it = list->begin();
    void** last = list->end();
    for (; it != last; ++it)
    {
        if (*it)
        {
            Node* node = (Node*)bhkNPCollisionObject_GetBody(*it);
            if (node && node->source)
            {
                Bounds b;
                node->source->GetBounds(node, &b);
                Bounds* a = *functor;
                a->lo = _mm_min_ps(a->lo, b.lo);
                a->hi = _mm_max_ps(a->hi, b.hi);
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_lambda_03967178

// @f4 0x14005d240  bscore/BSTArray.h:700
class BSTArray_ForEach_lambda_c751aa84Target;

class Element
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
};

class BSTArray_ForEach_lambda_c751aa84Target;

class ObjectArray
{
public:
    Element** items;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t BSTArray_ForEach_lambda_c751aa84(ObjectArray* object)
{
    Element** current = object->count == 0 ? 0 : object->items;
    Element** end = object->count == 0 ? 0 : object->items + object->count;
    for (; current != end; ++current)
    {
        Element* element = *current;
        element->unknown178();
    }
    return 1;
}

// @f4 0x14005d2a0  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_d499f39c {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

class hknpWorld;

class bhkNPCollisionObject
{
public:
    virtual void V00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void V03();
    virtual void V04();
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
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void SetSceneObject(NiAVObject* apObj);
    virtual void UpdateWorldData();
    virtual void Initialize();
    virtual void Convert();
    virtual void LockMotionImpl();
    virtual void CreateInstance();
    virtual void SetWorld(void* apWorld);

    unsigned int m_uiRefCount;
    unsigned int pad0c;
    NiAVObject* m_pkSceneObject;
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;
    T* operator->() const { return m_pObject; }
};

struct Functor
{
    void* pWorld;
    void operator()(const NiPointer<bhkNPCollisionObject>& p) const
    {
        bhkNPCollisionObject* obj = p.m_pObject;
        NiAVObject* save = obj->m_pkSceneObject;
        obj->SetSceneObject(0);
        obj->SetWorld(pWorld);
        obj->SetSceneObject(save);
    }
};

struct It { NiPointer<bhkNPCollisionObject>* p; It(NiPointer<bhkNPCollisionObject>* a) : p(a) {} bool operator!=(const It& o) const { return p != o.p; } void operator++() { ++p; } NiPointer<bhkNPCollisionObject>& operator*() const { return *p; } };
struct PtrArray
{
    NiPointer<bhkNPCollisionObject>* data;
    unsigned int capacity;
    unsigned int pad0c;
    unsigned int size;
    It begin() { return !size ? 0 : data; }
    It end() { return !size ? 0 : data + size; }
};

// src: PC_PDB_2019 0x14005d2a0
BSContainer::ForEachResult BSTArray_ForEach_lambda_d499f39c(PtrArray* self, const Functor& functor)
{
    for (It it = self->begin(), e = self->end(); it != e; ++it)
        functor(*it);
    return BSContainer::kContinue;
}
}   // namespace ns_BSTArray_ForEach_lambda_d499f39c

// @f4 0x14005d340  Havok/common/base/container/array/hkArrayUtil.inl:15
namespace ns_hkArrayUtil_construct_hknpMaterial {
extern "C" void hknpMaterial_ctor(void*);
void hkArrayUtil_construct_hknpMaterial(void* t, int32_t n)
{
    if (n <= 0) return;
    uint64_t i = (uint32_t)n;
    do {
        if (t) hknpMaterial_ctor(t);
        t = (char*)t + 0x50;
    } while (--i);
}
}   // namespace ns_hkArrayUtil_construct_hknpMaterial

// @f4 0x14005d4c0  Havok/common/base/container/array/hkArrayUtil.inl:33
namespace ns_hkArrayUtil_constructWithCopy_hknpMaterial {
extern "C" void hknpMaterial_ctor_2(void*, void*);
void hkArrayUtil_constructWithCopy_hknpMaterial(void* t, int32_t n, void* tcopy)
{
    if (n <= 0) return;
    uint64_t i = (uint32_t)n;
    do {
        if (t) hknpMaterial_ctor_2(t, tcopy);
        t = (char*)t + 0x50;
    } while (--i);
}
}   // namespace ns_hkArrayUtil_constructWithCopy_hknpMaterial

// @f4 0x14005d530  Havok/common/base/container/array/hkArrayUtil.inl:66
namespace ns_hkArrayUtil_destruct_hknpMinMaxQuadTree_MinMaxLevel {
// addr: 0x14005d530
// src: public symbol name, PC_PDB_2019 0x14005d530

class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

struct hkContainerHeapAllocator {
    struct Allocator : public hkMemoryAllocator {
    };
    static hkMemoryAllocator& getAllocator();
};

extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::getAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

struct hkArrayUint32 {
    uint32_t* m_data;
    int m_size;
    int m_capacityAndFlags;

    inline ~hkArrayUint32()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0)
            hkContainerHeapAllocator::getAllocator().bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * 4);
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }
};

struct MinMaxLevel {
    hkArrayUint32 m_minMaxData;
    uint16_t m_xRes;
    uint16_t m_zRes;
};

void hkArrayUtil_destruct_hknpMinMaxQuadTree_MinMaxLevel(MinMaxLevel* t, int n)
{
    for (int i = n - 1; i >= 0; --i)
        t[i].~MinMaxLevel();
}
}   // namespace ns_hkArrayUtil_destruct_hknpMinMaxQuadTree_MinMaxLevel

// @f4 0x14005d660  Havok/common/base/container/array/hkArrayUtil.inl:66
namespace ns_hkArrayUtil_destruct_hkRefPtr_hkReferencedObject_CellHfCollision {
// hkArrayUtil_destruct_hkRefPtr_hkReferencedObject_CellHfCollision: destroys a run of reference-counted object pointers from the last to the first, releasing each
// reference (the out-of-line copy of the SDK's hkArrayUtil::destruct for hkRefPtr elements).
// Written after the Havok 2014.1.0 SDK headers (hkArrayUtil, hkRefPtr, hkReferencedObject, hkBaseObject), whose
// HK_FORCE_INLINE is __forceinline on this compiler; private stand-ins of those classes until include/ has them.


// src: Havok 2014.1.0 SDK, Common/Base/Object/hkReferencedObject.h and .inl
class hkClass;


// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the class-type overload)
struct hkArrayUtil
{
    template <class T>
    static void hkArrayUtil_destruct_hkRefPtr_hkReferencedObject_CellHfCollision(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            t[i].~T();
    }
};

template void hkArrayUtil::hkArrayUtil_destruct_hkRefPtr_hkReferencedObject_CellHfCollision<hkRefPtr<hkReferencedObject> >(hkRefPtr<hkReferencedObject>* t, int n);
}   // namespace ns_hkArrayUtil_destruct_hkRefPtr_hkReferencedObject_CellHfCollision

// @f4 0x14005d6e0  Havok/common/base/container/array/hkArrayUtil.inl:66
namespace ns_hkArrayUtil_destruct_hknpConstraintCinfo {


// class key unknown (no RTTI)
class hknpConstraintCinfo {
public:
    hkRefPtr<hkReferencedObject> m_object;  // src: reasoned (the one member with a destructor)
    uint8_t pad08[0x10];  // src: reasoned (the loop step)
};

// Type traits Havok's array code selects on.  src: modding community (Buffout 4 PDB)
namespace hkTrait {
template <int VALUE>
struct TraitBool {
};
}

// Havok's untyped array helpers.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    template <class T>
    static void destruct(T* t, int n, hkTrait::TraitBool<0> hasTrivialDestructor)
    {
        for (int i = n - 1; i >= 0; i--) {
            t[i].~T();
        }
    }
};

// Destroys count items, the last first.  src: modding community (Buffout 4 PDB)
template <>
void hkArrayUtil::destruct<hknpConstraintCinfo>(hknpConstraintCinfo* elements, int count, hkTrait::TraitBool<0> hasTrivialDestructor)
{
    for (int i = count - 1; i >= 0; i--) {
        elements[i].~hknpConstraintCinfo();
    }
}
}   // namespace ns_hkArrayUtil_destruct_hknpConstraintCinfo

// @f4 0x14005d760  Havok/common/base/container/array/hkArrayUtil.inl:66
namespace ns_hkArrayUtil_destruct_hknpMaterial {
// A plain pointer to a constant string; its destructor lives in another unit.
class hkStringPtr
{
public:
    ~hkStringPtr();

    const char* m_pString;           // 0x00
};


namespace hkTrait {

template <int N> struct TraitBool
{
};

}

class hkArrayUtil
{
public:
    template <class T>
    static void destruct(T* t, int n, hkTrait::TraitBool<0>);

    int m_dummy;                     // 0x00
};

// Destroys n elements in place, newest first.
template <class T>
void hkArrayUtil::destruct(T* t, int n, hkTrait::TraitBool<0>)
{
    for (int i = n - 1; i >= 0; --i)
        t[i].~T();
}

template void hkArrayUtil::destruct<hknpMaterial>(hknpMaterial* t, int n, hkTrait::TraitBool<0>);
}   // namespace ns_hkArrayUtil_destruct_hknpMaterial

// @f4 0x14005d7e0  Havok/common/serialize/util/hkSerializeUtil.inl:33
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkSerializeUtil_loadObject_hknpShape {
// src: Havok 2014.1 SDK (hk2014_1_0_r1) Source/Common/Serialize/Util/hkSerializeUtil.inl:33 (loadObject<T>(const void*, int, ErrorDetails*)),
// Source/Common/Serialize/Resource/hkObjectResource.h:48 (stealContents<T>); types and slots from the PDB/listing.
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkTypeInfoRegistry;

// src: Source/Common/Serialize/Util/hkBuiltinTypeRegistry.h:21-27
class hkBuiltinTypeRegistry : public hkReferencedObject
{
public:
    virtual hkTypeInfoRegistry* getTypeInfoRegistry() throw();   // +0x20
    inline hkTypeInfoRegistry* getLoadedObjectRegistry() { return getTypeInfoRegistry(); }
};
extern hkBuiltinTypeRegistry* hkSingleton_hkBuiltinTypeRegistry_s_instance;   // hkBuiltinTypeRegistry::s_instance

class hkObjectResource : public hkReferencedObject
{
public:
    virtual const char* getName() const;                 // slot 4
    virtual void callDestructors();                      // 5
    virtual void getImportsExports();                    // 6
    virtual void* getContentsPointer(const char* typeName, const hkTypeInfoRegistry* r) const;  // 7
    virtual const char* getContentsTypeName() const;     // 8
    virtual void* stealContentsPointer(const char* typeName, const hkTypeInfoRegistry* r) throw();      // 9
};

extern "C" const hkClass* hknpShape_staticClass() throw();   // hknpShape::staticClass

namespace hkSerializeUtil
{
    struct ErrorDetails;
    struct LoadOptions
    {
        int m_storage; const void* m_classNameReg; const void* m_typeInfoReg;
        LoadOptions(int b = 0) : m_storage(b), m_classNameReg(0), m_typeInfoReg(0) {}
    };
    hkObjectResource* loadOnHeap(const void* buf, int buflen, ErrorDetails* errorOut, LoadOptions options = LoadOptions()) throw();
}

hknpShape* hkSerializeUtil_loadObject_hknpShape(const void* buf, int bufLen, hkSerializeUtil::ErrorDetails* errorOut) throw()
{
    hkRefPtr<hkObjectResource> res; res.setAndDontIncrementRefCount(hkSerializeUtil::loadOnHeap(buf, bufLen, errorOut));
    if (res)
    {
        const hkTypeInfoRegistry* reg = hkSingleton_hkBuiltinTypeRegistry_s_instance->getLoadedObjectRegistry();
        return (hknpShape*)res->stealContentsPointer(hknpShape_staticClass()->getName(), reg);
    }
    return 0;
}


}   // namespace ns_hkSerializeUtil_loadObject_hknpShape
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14005d8b0  Havok/common/serialize/resource/hkObjectResource.h:43
namespace ns_hkObjectResource_stealContents_hknpShape {
class hkBuiltinTypeRegistry {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t getTypeInfoRegistry() = 0;
};
uint64_t hknpShape_staticClass();
uint64_t hkClass_getName(uint64_t);
typedef uint64_t (*HelperCallback_4e)(uint64_t, uint64_t, uint64_t);

extern uint64_t hkSingleton_hkBuiltinTypeRegistry_s_instance;

void hkObjectResource_stealContents_hknpShape(uint64_t self)
{
    const uint64_t value1 = hkSingleton_hkBuiltinTypeRegistry_s_instance;
    const uint64_t callResult1 = reinterpret_cast<hkBuiltinTypeRegistry*>(value1)->getTypeInfoRegistry();
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(self);
    const uint64_t callResult2 = hknpShape_staticClass();
    const uint64_t callResult3 = hkClass_getName(callResult2);
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(value4 + 0x48);
    reinterpret_cast<HelperCallback_4e>(value7)(self, callResult3, callResult1);
    return;
}
}   // namespace ns_hkObjectResource_stealContents_hknpShape

// @f4 0x14005d910  bscore/BSTArray.inl:43
namespace ns_BSTArray_NiPointer_bhkNPCollisionObject_BSTArrayHeapAllocator_ctor {
// BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator>::BSTArray  // src: PDB 1.10.155
// Initializes the heap allocator base and the array-state base.

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);  // src: PDB 1.10.155
void BSTArrayBase_ctor(BSTArrayBase* arrayBase);           // src: PDB 1.10.155

struct BSTArrayObj {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

BSTArrayObj* BSTArray_NiPointer_bhkNPCollisionObject_BSTArrayHeapAllocator_ctor(BSTArrayObj* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_NiPointer_bhkNPCollisionObject_BSTArrayHeapAllocator_ctor

// @f4 0x14005dd00  Havok/common/base/types/geometry/aabb/hkAabb.h:25
namespace ns_hkAabb_ctor {
class hkAabb;
// Returns the given object unchanged.
void* hkAabb_ctor(hkAabb* object)
{
    return object;
}
}   // namespace ns_hkAabb_ctor

// @f4 0x14005dd10
// src: reasoned - copies an aligned packed vector and returns the destination.
__m128* CopyAlignedVector(__m128* destination, const __m128* source)
{
    *destination = *source;
    return destination;
}

// @f4 0x14005dd20  shared/havok/CellHfCollision.cpp:33
namespace ns_hknpBSHeightFieldShape_ctor {
extern "C" {
void hknpHeightFieldShape_ctor(void* shape, const void* config);
void hknpHeightFieldShape_buildMinMaxTree(void* shape);
extern const uintptr_t hknpBSHeightFieldShape_vftable[];
}

// src: hknpBSHeightFieldShape vtable; initializes the height field shape.
void* InitializeBSHeightFieldShape(void* shape, const void* cinfo,
                                   const void* apfHeightData, const void* apShapeTagData,
                                   float afOffset)
{
    uint8_t* object = static_cast<uint8_t*>(shape);
    const uint8_t* settings = static_cast<const uint8_t*>(cinfo);

    hknpHeightFieldShape_ctor(shape, cinfo);
    const uintptr_t* vtable = hknpBSHeightFieldShape_vftable;
    *reinterpret_cast<float*>(object + 0x104) = afOffset;
    *reinterpret_cast<const uintptr_t**>(object) = vtable;
    *reinterpret_cast<const void**>(object + 0xf0) = apfHeightData;
    *reinterpret_cast<const void**>(object + 0xf8) = apShapeTagData;
    *reinterpret_cast<uint32_t*>(object + 0x108) =
        *reinterpret_cast<const uint32_t*>(settings + 0x20);
    *reinterpret_cast<uint32_t*>(object + 0x100) =
        *reinterpret_cast<const uint32_t*>(settings + 0x24) - 1;
    hknpHeightFieldShape_buildMinMaxTree(shape);
    return shape;
}
}   // namespace ns_hknpBSHeightFieldShape_ctor

// @f4 0x14005ddb0
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hknpBodyCinfo_ctor_CellHfCollision {
// Havok's forced inlining.  src: modding community (Havok headers)
#define HK_FORCE_INLINE __forceinline

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (blockAlloc is slot 1)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
};
// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator hkArray grows through)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
// The thread-local slot of the thread's memory router.  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;


// Havok's four-float vector.  src: modding community (Buffout 4 PDB)
struct hkVector4f {
    HK_FORCE_INLINE hkVector4f(const hkVector4f& v) { m_quad = v.m_quad; }
    __m128 m_quad;
};
// A rotation.  src: modding community (Buffout 4 PDB)
struct hkQuaternionf {
    hkVector4f m_vec;
};
// A rotation matrix as three columns.  src: modding community (Buffout 4 PDB)
struct hkRotationf {
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};
// A rotation and a translation.  src: modding community (Buffout 4 PDB)
struct hkTransformf {
    hkRotationf m_rotation;
    hkVector4f m_translation;
};

// Havok's string pointer (the low bit marks an owned copy).  src: modding community (Buffout 4 PDB)
class hkStringPtr {
public:
    // src: PC_PDB_2019 (bound name)
    hkStringPtr(const hkStringPtr& strRef);
    const char* m_stringAndFlag;
};
namespace hknpBodyFlags {
enum SpuFlagsEnum { FORCE_NARROW_PHASE_PPU = 1 };
}

// The settings a body is made from.  src: PC_PDB_2019 (class name, field names and types of 0x14005ddb0)
class hknpBodyCinfo {
public:
    // The game's copy is the one the compiler writes: every member in order.  src: PC_PDB_2019 0x14005ddb0
    hknpBodyCinfo(const hknpBodyCinfo& other);

    const hknpShape* m_shape;                                     // +00
    hknpBodyId m_reservedBodyId;                                  // +08
    hknpMotionId m_motionId;                                      // +0C
    hknpBodyQualityId m_qualityId;                                // +10
    hknpMaterialId m_materialId;                                  // +12
    unsigned int m_collisionFilterInfo;                           // +14
    hknpCollisionFlags m_flags;                                   // +18
    float m_collisionLookAheadDistance;                           // +1C
    hkStringPtr m_name;                                           // +20
    unsigned __int64 m_userData;                                  // +28
    hkVector4f m_position;                                        // +30
    hkQuaternionf m_orientation;                                  // +40
    hkFlags<hknpBodyFlags::SpuFlagsEnum, unsigned char> m_spuFlags;  // +50
    hkRefPtr<hkLocalFrame> m_localFrame;                          // +58
};

// src: PC_PDB_2019 0x14005ddb0
hknpBodyCinfo::hknpBodyCinfo(const hknpBodyCinfo& other) :
    m_shape(other.m_shape), m_reservedBodyId(other.m_reservedBodyId), m_motionId(other.m_motionId),
    m_qualityId(other.m_qualityId), m_materialId(other.m_materialId), m_collisionFilterInfo(other.m_collisionFilterInfo),
    m_flags(other.m_flags), m_collisionLookAheadDistance(other.m_collisionLookAheadDistance), m_name(other.m_name),
    m_userData(other.m_userData), m_position(other.m_position), m_orientation(other.m_orientation),
    m_spuFlags(other.m_spuFlags), m_localFrame(other.m_localFrame)
{
}
}   // namespace ns_hknpBodyCinfo_ctor_CellHfCollision
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x14005de80  Havok/physics/physics/extensions/physicssystem/hknpPhysicsSystem.h:30
namespace ns_hknpPhysicsSystemData_ctor_CellHfCollision {
struct hkStringPtr
{
	char data[0x8];
};

struct hknpPhysicsSystemData
{
	void** pVtable;
	volatile unsigned int u8;
	char pad0c[0x4];
	volatile unsigned __int64 u10;
	volatile unsigned int u18;
	volatile unsigned int u1c;
	volatile unsigned __int64 u20;
	volatile unsigned int u28;
	volatile unsigned int u2c;
	volatile unsigned __int64 u30;
	volatile unsigned int u38;
	volatile unsigned int u3c;
	volatile unsigned __int64 u40;
	volatile unsigned int u48;
	volatile unsigned int u4c;
	volatile unsigned __int64 u50;
	volatile unsigned int u58;
	volatile unsigned int u5c;
	volatile unsigned __int64 u60;
	volatile unsigned int u68;
	volatile unsigned int u6c;
	hkStringPtr m_name;
};
extern void* hknpPhysicsSystemData_vftable[];
void hkStringPtr_ctor(void* apThis);

hknpPhysicsSystemData* hknpPhysicsSystemData_ctor_CellHfCollision(hknpPhysicsSystemData* apThis)
{
	apThis->u8 = 0xffff0001;
	apThis->pVtable = hknpPhysicsSystemData_vftable;
	apThis->u1c = 0x80000000;
	apThis->u10 = 0;
	apThis->u18 = 0;
	apThis->u20 = 0;
	apThis->u28 = 0;
	apThis->u2c = 0x80000000;
	apThis->u30 = 0;
	apThis->u38 = 0;
	apThis->u3c = 0x80000000;
	apThis->u40 = 0;
	apThis->u48 = 0;
	apThis->u4c = 0x80000000;
	apThis->u50 = 0;
	apThis->u58 = 0;
	apThis->u5c = 0x80000000;
	apThis->u60 = 0;
	apThis->u68 = 0;
	apThis->u6c = 0x80000000;
	hkStringPtr_ctor(&apThis->m_name);
	return apThis;
}
}   // namespace ns_hknpPhysicsSystemData_ctor_CellHfCollision

// @f4 0x14005df10  bscore/BSTArray.inl:155
namespace ns_BSTArray_NiPointer_bhkNPCollisionObject_BSTArrayHeapAllocator_dtor {
struct ScrapArr {
    RefBase** data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArrayHeapAllocator_dtor();
    void BSTArray_NiPointer_bhkNPCollisionObject_BSTArrayHeapAllocator_dtor();
};

void BSTArrayBase_dtor(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr::BSTArray_NiPointer_bhkNPCollisionObject_BSTArrayHeapAllocator_dtor() {
    RefBase** p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (*p) {
                    (*p)->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        BSTArrayHeapAllocator_Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(&size);
    BSTArrayHeapAllocator_dtor();
}
}   // namespace ns_BSTArray_NiPointer_bhkNPCollisionObject_BSTArrayHeapAllocator_dtor

// @f4 0x14005dfc0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_unsigned_short_hkContainerHeapAllocator_dtor {
extern "C" void* hkContainerHeapAllocator_s_alloc;
typedef void (*Fn)(void*, void*, uint32_t);

struct Arr {
    void* data;
    uint32_t f8;
    uint32_t flags;
};

void hkArray_unsigned_short_hkContainerHeapAllocator_dtor(Arr* self)
{
    uint32_t n = self->flags;
    self->f8 = 0;
    if ((int)n >= 0) {
        ((Fn*)hkContainerHeapAllocator_s_alloc)[4]((void*)&hkContainerHeapAllocator_s_alloc, self->data, (n & 0x3fffffffu) * 2u);
    }
    self->data = nullptr;
    self->flags = 0x80000000u;
}
}   // namespace ns_hkArray_unsigned_short_hkContainerHeapAllocator_dtor

// @f4 0x14005e020  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_unsigned_int_hkContainerHeapAllocator_dtor {
// Empties an hkArray of 4-byte elements and gives its buffer back to the container allocator, unless the array
// does not own its buffer.


// src: CommonLibF4 (RE/Havok/hkMemoryAllocator.h); a private stand-in until include/ has the type.
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* BlockAlloc(int32_t numBytes);
    virtual void BlockFree(void* block, int32_t numBytes);
    virtual void* BufAlloc(int32_t& numBytes);
    virtual void BufFree(void* buffer, int32_t numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;  // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}


// src: CommonLibF4 (RE/Havok/hkArray.h); a private stand-in until include/ has the type.
class hkArray
{
public:
    enum
    {
        kCapacityMask = 0x3FFFFFFF,
        kDontDeallocate = (int32_t)0x80000000
    };

    void hkArray_unsigned_int_hkContainerHeapAllocator_dtor();

    uint32_t* _data;
    int32_t _size;
    int32_t _capacityAndFlags;
};

void hkArray::hkArray_unsigned_int_hkContainerHeapAllocator_dtor()
{
    _size = 0;
    if ((_capacityAndFlags & kDontDeallocate) == 0)
        ContainerAllocator().BufFree(_data, (_capacityAndFlags & kCapacityMask) * sizeof(uint32_t));
    _data = 0;
    _capacityAndFlags = kDontDeallocate;
}
}   // namespace ns_hkArray_unsigned_int_hkContainerHeapAllocator_dtor

// @f4 0x14005e080  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hknpMinMaxQuadTree_MinMaxLevel_hkContainerHeapAllocator_dtor {
struct hkMemoryAllocator
{
    virtual void AllocateBlock();
    virtual void FreeBlock();
    virtual void AllocateBuffer();
    virtual void ReallocateBuffer();
    virtual void FreeBuffer(void* memory, uint32_t bytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

template <class T>
struct HavokArray
{
    T* data;
    int32_t size;
    int32_t capacityAndFlags;

    void ClearAndFree()
    {
        int32_t capacity = capacityAndFlags;
        size = 0;
        if (capacity >= 0)
        {
            hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
            allocator->FreeBuffer(data, (capacity & 0x3fffffff) * static_cast<uint32_t>(sizeof(T)));
        }
        data = 0;
        capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }
};

struct ArrayEntry : HavokArray<uint32_t>
{
    uint64_t metadata;
};

void hkArray_hknpMinMaxQuadTree_MinMaxLevel_hkContainerHeapAllocator_dtor(HavokArray<ArrayEntry>* array)
{
    ArrayEntry* entries = array->data;
    for (ptrdiff_t index = array->size - 1; index >= 0; --index)
        entries[index].ClearAndFree();

    array->ClearAndFree();
}
}   // namespace ns_hkArray_hknpMinMaxQuadTree_MinMaxLevel_hkContainerHeapAllocator_dtor

// @f4 0x14005e220  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hknpMotionCinfo_hkContainerHeapAllocator_dtor {
extern "C" void* hkContainerHeapAllocator_s_alloc;
typedef void (*Fn)(void*, void*, uint32_t);

struct Arr {
    void* data;
    uint32_t f8;
    uint32_t flags;
};

void hkArray_hknpMotionCinfo_hkContainerHeapAllocator_dtor(Arr* self)
{
    uint32_t n = self->flags;
    self->f8 = 0;
    if ((int)n >= 0) {
        ((Fn*)hkContainerHeapAllocator_s_alloc)[4]((void*)&hkContainerHeapAllocator_s_alloc, self->data, (n & 0x3fffffffu) * 0x70);
    }
    self->data = nullptr;
    self->flags = 0x80000000u;
}
}   // namespace ns_hkArray_hknpMotionCinfo_hkContainerHeapAllocator_dtor

// @f4 0x14005e280  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkRefPtr_hkReferencedObject_hkContainerHeapAllocator_dtor_CellHfCollision {
// A reference-counted object: the low 16 bits of the counter word count references.
struct hkReferencedObject
{
    virtual void unk00();
    virtual void unk01();
    virtual void getClassType();
    virtual void Destroy(); // slot 3

    void RemoveReference()
    {
        if (memSize != 0)
        {
            uint32_t oldValue;
            uint32_t newValue;
            do
            {
                oldValue = counter;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xFFFF);
            } while (static_cast<uint32_t>(_InterlockedCompareExchange(&counter, newValue, oldValue)) != oldValue);
            if ((newValue & 0xFFFF) == 0)
            {
                Destroy();
            }
        }
    }

    union
    {
        volatile long counter; // 0x08
        struct
        {
            uint16_t references; // 0x08
            uint16_t memSize;    // 0x0A, zero for objects that are never freed
        };
    };
};

struct hkMemoryAllocator
{
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void Free(void* block, int32_t size); // slot 4
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& GetAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// A counted pointer to such an object.
struct RefPtr
{
    void Release()
    {
        if (object)
        {
            object->RemoveReference();
        }
        object = NULL;
    }

    hkReferencedObject* object;
};

struct Array
{
    void hkArray_hkRefPtr_hkReferencedObject_hkContainerHeapAllocator_dtor();

    RefPtr*      data;             // 0x00
    int32_t                size;             // 0x08
    int32_t                capacityAndFlags; // 0x0C, negative when the storage is not owned
};

// Releases every element, last first, then frees the storage.
void Array::hkArray_hkRefPtr_hkReferencedObject_hkContainerHeapAllocator_dtor()
{
    RefPtr* elements = data;
    for (int32_t i = size - 1; i >= 0; --i)
    {
        elements[i].Release();
    }
    size = 0;
    if (capacityAndFlags >= 0)
    {
        GetAllocator().Free(data, (capacityAndFlags & 0x3FFFFFFF) * sizeof(RefPtr));
    }
    data = NULL;
    capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_hkRefPtr_hkReferencedObject_hkContainerHeapAllocator_dtor_CellHfCollision

// @f4 0x14005e350  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hknpConstraintCinfo_hkContainerHeapAllocator_dtor {
// hkArray<hknpConstraintCinfo, hkContainerHeapAllocator>::~hkArray
// src: PDB 1.10.155 0x14005e350

// A reference-counted object. Only the counts and the virtual slot that runs
// when the last reference goes are needed here.
class hkReferencedObject
{
public:
    virtual void m_unk00();
    virtual void m_unk08();
    virtual void m_unk10();
    virtual void DeleteThis();  // +0x18

    union RefCount
    {
        uint32_t m_value;
        struct
        {
            uint16_t m_refCount;
            uint16_t m_derefCount;
        } m_parts;
    } m_count;  // +0x8
};

// One element of the array. The first pointer is its only non-trivial member.
struct hknpConstraintCinfo
{
    hkReferencedObject* m_constraint;  // +0x0
    uint32_t m_constraintType;         // +0x8
    uint32_t m_bodyA;                  // +0xc
    uint32_t m_bodyB;                  // +0x10
    uint32_t m_flags;                  // +0x14
};

// The allocator interface. Slot 4 (+0x20) frees a block.
class hkMemoryAllocator
{
public:
    virtual void m_unk00();
    virtual void m_unk08();
    virtual void m_unk10();
    virtual void m_unk18();
    virtual void Deallocate(void* block, int numBytes);  // +0x20
};

// The heap allocator singleton, which overrides the free slot.
class hkContainerHeapAllocator : public hkMemoryAllocator
{
public:
    virtual void Deallocate(void* block, int numBytes);  // +0x20
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

struct hkArray
{
    hknpConstraintCinfo* m_data;  // +0x0
    int m_size;                   // +0x8
    int m_capacityAndFlags;       // +0xc
};

void hkArray_hknpConstraintCinfo_hkContainerHeapAllocator_dtor(hkArray* self)
{
    hknpConstraintCinfo* data = self->m_data;
    for (int i = self->m_size - 1; i >= 0; --i)
    {
        hknpConstraintCinfo* element = &data[i];
        hkReferencedObject* object = element->m_constraint;
        if (object != 0 && object->m_count.m_parts.m_derefCount != 0)
        {
            uint32_t oldValue;
            uint32_t newValue;
            do
            {
                oldValue = object->m_count.m_value;
                newValue = (oldValue & 0xffff0000) | ((oldValue - 1) & 0xffff);
            }
            while (_InterlockedCompareExchange(&object->m_count.m_value,
                                               static_cast<long>(newValue),
                                               static_cast<long>(oldValue)) != static_cast<long>(oldValue));
            if ((newValue & 0xffff) == 0)
            {
                object->DeleteThis();
            }
        }
        element->m_constraint = 0;
    }

    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000) == 0)
    {
        hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
        allocator.Deallocate(self->m_data,
                             (self->m_capacityAndFlags & 0x3fffffff) * static_cast<int>(sizeof(hknpConstraintCinfo)));
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_hknpConstraintCinfo_hkContainerHeapAllocator_dtor

// @f4 0x14005e420  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hknpMaterial_hkContainerHeapAllocator_dtor {
class hkMemoryAllocator {
public:
    virtual void Slot0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void Free(void*, int) throw();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hknpMaterial
{
    ~hknpMaterial() throw();
    char data[0x50];
};

void hkStringPtr_dtor(hknpMaterial* self) throw();

hknpMaterial::~hknpMaterial() throw()
{
    hkStringPtr_dtor(this);
}

struct hkArray
{
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void hkArray_hknpMaterial_hkContainerHeapAllocator_dtor();

    hknpMaterial* m_data;      // 0x00
    int m_size;                     // 0x08
    int m_capacityAndFlags;         // 0x0c
};

void hkArray::hkArray_hknpMaterial_hkContainerHeapAllocator_dtor()
{
    hknpMaterial* data = m_data;
    for (int i = m_size - 1; i >= 0; --i)
        data[i].~hknpMaterial();
    m_size = 0;
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
    {
        hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
        allocator.Free(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(hknpMaterial));
    }
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArray_hknpMaterial_hkContainerHeapAllocator_dtor

// @f4 0x14005e4b0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hknpMotionProperties_hkContainerHeapAllocator_dtor {
// Empties an hkArray of 64-byte elements and gives its buffer back to the container allocator, unless the array
// does not own its buffer.


// src: CommonLibF4 (RE/Havok/hkMemoryAllocator.h); a private stand-in until include/ has the type.
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* BlockAlloc(int32_t numBytes);
    virtual void BlockFree(void* block, int32_t numBytes);
    virtual void* BufAlloc(int32_t& numBytes);
    virtual void BufFree(void* buffer, int32_t numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;  // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

struct hknpMotionProperties
{
    unsigned char unknown000[0x40];
};

// src: CommonLibF4 (RE/Havok/hkArray.h); a private stand-in until include/ has the type.
class hkArray
{
public:
    enum
    {
        kCapacityMask = 0x3FFFFFFF,
        kDontDeallocate = (int32_t)0x80000000
    };

    void hkArray_hknpMotionProperties_hkContainerHeapAllocator_dtor();

    hknpMotionProperties* _data;
    int32_t _size;
    int32_t _capacityAndFlags;
};

void hkArray::hkArray_hknpMotionProperties_hkContainerHeapAllocator_dtor()
{
    _size = 0;
    if ((_capacityAndFlags & kDontDeallocate) == 0)
        ContainerAllocator().BufFree(_data, (_capacityAndFlags & kCapacityMask) * sizeof(hknpMotionProperties));
    _data = 0;
    _capacityAndFlags = kDontDeallocate;
}
}   // namespace ns_hkArray_hknpMotionProperties_hkContainerHeapAllocator_dtor

// @f4 0x14005e5a0  Havok/common/base/types/hkrefptr.inl:61
struct hkRefPtr_hkReferencedObject_dtor_Object {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Destroy();
    volatile long bits;
};

// Drops a reference held by the pointer: atomically decrements the low 16-bit count and destroys the object at zero.
void hkRefPtr_hkReferencedObject_dtor(hkRefPtr_hkReferencedObject_dtor_Object** pointer)
{
    hkRefPtr_hkReferencedObject_dtor_Object* object = *pointer;
    if (object && *((uint16_t*)&object->bits + 1)) {
        long oldBits;
        long newBits;
        do {
            oldBits = object->bits;
            newBits = (oldBits & 0xffff0000) | ((oldBits - 1) & 0xffff);
        } while (_InterlockedCompareExchange(&object->bits, newBits, oldBits) != oldBits);
        if ((uint16_t)newBits == 0) {
            object->Destroy();
        }
    }
    *pointer = 0;
}

// @f4 0x14005e600  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hkLocalFrame_dtor {
class hkClass;

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot(hkReferencedObject*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject* object = slot;
    if (object && object->reference.fields.memorySizeAndFlags != 0) {
        long previous;
        long next;
        do {
            previous = object->reference.packed;
            const uint32_t bits = static_cast<uint32_t>(previous);
            next = static_cast<long>(bits ^ ((bits ^ (bits - 1)) & referenceCountMask));
        } while (_InterlockedCompareExchange(&object->reference.packed, next, previous) != previous);
        if ((next & referenceCountMask) == 0) {
            object->DeleteThisReferencedObject();
        }
    }
    slot = nullptr;
}
}   // namespace ns_hkRefPtr_hkLocalFrame_dtor

// @f4 0x14005e660  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hkObjectResource_dtor {
class hkClass;

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot(hkReferencedObject*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject* object = slot;
    if (object && object->reference.fields.memorySizeAndFlags != 0) {
        long previous;
        long next;
        do {
            previous = object->reference.packed;
            const uint32_t bits = static_cast<uint32_t>(previous);
            next = static_cast<long>(bits ^ ((bits ^ (bits - 1)) & referenceCountMask));
        } while (_InterlockedCompareExchange(&object->reference.packed, next, previous) != previous);
        if ((next & referenceCountMask) == 0) {
            object->DeleteThisReferencedObject();
        }
    }
    slot = nullptr;
}
}   // namespace ns_hkRefPtr_hkObjectResource_dtor

// @f4 0x14005e6c0  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hknpShape_dtor_CellHfCollision {
class hkClass;

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot(hkReferencedObject*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject* object = slot;
    if (object && object->reference.fields.memorySizeAndFlags != 0) {
        long previous;
        long next;
        do {
            previous = object->reference.packed;
            const uint32_t bits = static_cast<uint32_t>(previous);
            next = static_cast<long>(bits ^ ((bits ^ (bits - 1)) & referenceCountMask));
        } while (_InterlockedCompareExchange(&object->reference.packed, next, previous) != previous);
        if ((next & referenceCountMask) == 0) {
            object->DeleteThisReferencedObject();
        }
    }
    slot = nullptr;
}
}   // namespace ns_hkRefPtr_hknpShape_dtor_CellHfCollision

// @f4 0x14005e720  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hkpConstraintData_dtor {
class hkClass;

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot(hkReferencedObject*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject* object = slot;
    if (object && object->reference.fields.memorySizeAndFlags != 0) {
        long previous;
        long next;
        do {
            previous = object->reference.packed;
            const uint32_t bits = static_cast<uint32_t>(previous);
            next = static_cast<long>(bits ^ ((bits ^ (bits - 1)) & referenceCountMask));
        } while (_InterlockedCompareExchange(&object->reference.packed, next, previous) != previous);
        if ((next & referenceCountMask) == 0) {
            object->DeleteThisReferencedObject();
        }
    }
    slot = nullptr;
}
}   // namespace ns_hkRefPtr_hkpConstraintData_dtor

// @f4 0x14005e780
namespace ns_hknpSparseCompactMap_unsigned_short_dtor {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int32_t size);
    virtual void blockFree(void* memory, int32_t size);
    virtual void* bufAlloc(int32_t& size);
    virtual void bufFree(void* memory, int32_t size);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;


struct IndexArrays {
    void hknpSparseCompactMap_unsigned_short_dtor();

    uint64_t unk00;
    hkArray<uint16_t> first;
    hkArray<uint16_t> second;
};

// Frees both index arrays.
void IndexArrays::hknpSparseCompactMap_unsigned_short_dtor() {
    second.clearAndDeallocate();
    first.clearAndDeallocate();
}
}   // namespace ns_hknpSparseCompactMap_unsigned_short_dtor

// @f4 0x14005e810
namespace ns_hknpMinMaxQuadTree_MinMaxLevel_dtor {
// The heap every buffer's block comes from: an object with a virtual free entry.
class hkMemoryAllocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// Frees the buffer's block and marks the buffer empty.
void hknpMinMaxQuadTree_MinMaxLevel_dtor(ValueBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hknpMinMaxQuadTree_MinMaxLevel_dtor

// @f4 0x14005e890  shared/havok/CellHfCollision.cpp:38
namespace ns_hknpBSHeightFieldShape_dtor {
struct Member30
{
	char data[0x80];
};

struct hknpMinMaxQuadTree
{
	char data[0x8];
};

struct hknpBSHeightFieldShape
{
	void** pVtable;
	char pad08[0x28];
	Member30 k30;
	hknpMinMaxQuadTree kb0;
};
extern void* hknpBSHeightFieldShape_vftable[];
void hknpMinMaxQuadTree_dtor(void* apThis);
void hknpSparseCompactMap_unsigned_short_dtor(void* apThis);
void hknpShape_dtor(hknpBSHeightFieldShape* apThis);

void hknpBSHeightFieldShape_dtor(hknpBSHeightFieldShape* apThis)
{
	apThis->pVtable = hknpBSHeightFieldShape_vftable;
	hknpMinMaxQuadTree_dtor(&apThis->kb0);
	hknpSparseCompactMap_unsigned_short_dtor(&apThis->k30);
	hknpShape_dtor(apThis);
}
}   // namespace ns_hknpBSHeightFieldShape_dtor

// @f4 0x14005e8d0
namespace ns_hknpBodyCinfo_dtor {

struct HavokReferenceOwnerPart;
// destructor of the member at +0x20
void hkStringPtr_dtor(HavokReferenceOwnerPart* part);

// The member at +0x20.  src: reasoned
struct HavokReferenceOwnerPart {
    uint8_t data[0x38];
};

// An object with a member at +0x20 and an hkRefPtr<T> at +0x58.  src: reasoned
struct HavokReferenceOwner {
    void Release();

    uint8_t unk00[0x20];
    HavokReferenceOwnerPart part;
    hkReferencedObject* object;
};

// src: reasoned name (drops the held reference, then destroys the member at +0x20)
void HavokReferenceOwner::Release()
{
    if (object)
        object->removeReference();
    object = 0;
    hkStringPtr_dtor(&part);
}
}   // namespace ns_hknpBodyCinfo_dtor

// @f4 0x14005e930
extern "C" {
    void hknpSparseCompactMap_unsigned_short_dtor(void* a);
    void* hknpShape_dtor(void* a);
}

void* hknpCompositeShape_dtor(char* self)
{
    hknpSparseCompactMap_unsigned_short_dtor(self + 0x30);
    return hknpShape_dtor(self);
}

// @f4 0x14005e950
namespace ns_hknpConstraintCinfo_dtor {
class hkClass;

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot(hkReferencedObject*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject* object = slot;
    if (object && object->reference.fields.memorySizeAndFlags != 0) {
        long previous;
        long next;
        do {
            previous = object->reference.packed;
            const uint32_t bits = static_cast<uint32_t>(previous);
            next = static_cast<long>(bits ^ ((bits ^ (bits - 1)) & referenceCountMask));
        } while (_InterlockedCompareExchange(&object->reference.packed, next, previous) != previous);
        if ((next & referenceCountMask) == 0) {
            object->DeleteThisReferencedObject();
        }
    }
    slot = nullptr;
}
}   // namespace ns_hknpConstraintCinfo_dtor

// @f4 0x14005e9b0
extern "C" {
    void hknpMinMaxQuadTree_dtor(void* a);
    void hknpSparseCompactMap_unsigned_short_dtor(void* a);
    void* hknpShape_dtor(void* a);
}
void* hknpHeightFieldShape_dtor(char* self)
{
    hknpMinMaxQuadTree_dtor(self + 0xb0);
    hknpSparseCompactMap_unsigned_short_dtor(self + 0x30);
    return hknpShape_dtor(self);
}

// @f4 0x14005e9e0
namespace ns_hknpMinMaxQuadTree_dtor {
// Allocator interface; only the release slot is used here.
struct hkMemoryAllocator
{
    virtual void Reserved0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void Free(void* memory, uint32_t size);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

inline void ReleaseMemory(void* memory, uint32_t size)
{
    hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
    allocator->Free(memory, size);
}

// Growable array of 32-bit values; the capacity's top bit marks storage that must not be released.
struct ValueArray
{
    uint32_t* data;
    uint32_t size;
    int32_t capacity;
};

// An entry that owns a value array.
struct MinMaxLevel
{
    ValueArray values;
    uint64_t reserved;
};

struct hknpMinMaxQuadTree
{
    MinMaxLevel* m_coarseTreeData_m_data;
    uint32_t m_coarseTreeData_m_size;
    int32_t m_coarseTreeData_m_capacityAndFlags;

    void hknpMinMaxQuadTree_dtor();
};

// Releases every entry's values, then the entry storage itself, leaving the array empty.
void hknpMinMaxQuadTree::hknpMinMaxQuadTree_dtor()
{
    MinMaxLevel* entries = m_coarseTreeData_m_data;
    for (int64_t index = (int32_t)(m_coarseTreeData_m_size - 1); index >= 0; --index)
    {
        ValueArray& values = entries[index].values;
        int32_t valueCapacity = values.capacity;
        values.size = 0;
        if (valueCapacity >= 0)
        {
            ReleaseMemory(values.data, (valueCapacity & 0x3fffffff) * 4);
        }
        values.data = 0;
        values.capacity = (int32_t)0x80000000;
    }
    int32_t entryCapacity = m_coarseTreeData_m_capacityAndFlags;
    m_coarseTreeData_m_size = 0;
    if (entryCapacity >= 0)
    {
        ReleaseMemory(m_coarseTreeData_m_data, (entryCapacity & 0x3fffffff) * 24);
    }
    m_coarseTreeData_m_data = 0;
    m_coarseTreeData_m_capacityAndFlags = (int32_t)0x80000000;
}
}   // namespace ns_hknpMinMaxQuadTree_dtor

// @f4 0x14005eac0  Havok/common/base/types/properties/hkRefCountedProperties.h:24
namespace ns_hkRefCountedProperties_operator_new_CellHfCollision {
extern "C" void* (*__imp_TlsGetValue)(uint32_t idx);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
void hkRefCountedProperties_operator_new_CellHfCollision()
{
    void* tls = __imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void** obj = *(void***)((char*)tls + 0x58);
    reinterpret_cast<hkMemoryAllocator*>(obj)->blockAlloc(0x10);
}
}   // namespace ns_hkRefCountedProperties_operator_new_CellHfCollision

// @f4 0x14005eaf0  Havok/physics/physics/collide/shape/composite/heightfield/compressed/hknpCompressedHeightFieldShape.h:21
namespace ns_hknpCompressedHeightFieldShape_operator_new {
extern "C" void* (*__imp_TlsGetValue)(uint32_t idx);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
void hknpCompressedHeightFieldShape_operator_new(uint64_t nbytes)
{
    void* tls = __imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void** obj = *(void***)((char*)tls + 0x58);
    reinterpret_cast<hkMemoryAllocator*>(obj)->blockAlloc((uint32_t)nbytes);
}
}   // namespace ns_hknpCompressedHeightFieldShape_operator_new

// @f4 0x14005eb20  Havok/physics/physics/extensions/physicssystem/hknpPhysicsSystem.h:26
namespace ns_hknpPhysicsSystemData_operator_new {
extern "C" void* (*__imp_TlsGetValue)(uint32_t idx);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
void hknpPhysicsSystemData_operator_new(uint64_t nbytes)
{
    void* tls = __imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void** obj = *(void***)((char*)tls + 0x58);
    reinterpret_cast<hkMemoryAllocator*>(obj)->blockAlloc((uint32_t)nbytes);
}
}   // namespace ns_hknpPhysicsSystemData_operator_new

// @f4 0x14005eb60  Havok/physics/physics/collide/shape/composite/heightfield/hknpMinMaxQuadTree.h:29
namespace ns_hknpMinMaxQuadTree_MinMaxLevel_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct hkMemoryAllocator
{
    virtual void unknown000();
    virtual void blockAlloc();
    virtual void blockFree(void* object, unsigned int size);
};

struct ThreadData
{
    uint8_t unknown000[0x58];
    hkMemoryAllocator* unknown058;
};

void hknpMinMaxQuadTree_MinMaxLevel_operator_delete(void* p)
{
    if (p == NULL)
        return;
    ThreadData* threadData = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    unsigned int size = 0x18;
    void* target = p;
    threadData->unknown058->blockFree(target, size);
}
}   // namespace ns_hknpMinMaxQuadTree_MinMaxLevel_operator_delete

// @f4 0x14005eba0  Havok/physics/physics/dynamics/body/hknpBody.h:273
namespace ns_hknpBodyCinfo_operator_delete {
extern "C" void* (*__imp_TlsGetValue)(uint32_t idx);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
void hknpBodyCinfo_operator_delete(void* p)
{
    if (!p) return;
    void* tls = __imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void** obj = *(void***)((char*)tls + 0x58);
    reinterpret_cast<hkMemoryAllocator*>(obj)->blockFree(p, 0x60);
}
}   // namespace ns_hknpBodyCinfo_operator_delete

// @f4 0x14005ebe0  Havok/physics/physics/dynamics/constraint/hknpConstraintCinfo.h:22
namespace ns_hknpConstraintCinfo_operator_delete {
extern "C" void* (*__imp_TlsGetValue)(uint32_t idx);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
void hknpConstraintCinfo_operator_delete(void* p)
{
    if (!p) return;
    void* tls = __imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void** obj = *(void***)((char*)tls + 0x58);
    reinterpret_cast<hkMemoryAllocator*>(obj)->blockFree(p, 0x18);
}
}   // namespace ns_hknpConstraintCinfo_operator_delete

// @f4 0x14005ec20  Havok/physics/physics/collide/shape/composite/heightfield/hknpHeightFieldShape.h:74
namespace ns_hknpHeightFieldShape_operator_delete {
// Import via IAT: dllimport makes the call site bind to __imp_TlsGetValue.
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

extern unsigned long hkMemoryRouter_s_memoryRouter;

// Stand-ins (Q5 flagged until include/ has the classes).
class hkMemoryAllocator {
public:
    virtual void Slot0();
    virtual void blockAlloc();
    virtual void blockFree(void*, uint32_t);
};

class Cls {
public:
    void* unk00;        // +0x00
    uint16_t f08;       // +0x08
    uint16_t f0a;       // +0x0a

    void hknpHeightFieldShape_operator_delete(uint64_t a2);
};

void Cls::hknpHeightFieldShape_operator_delete(uint64_t nbytes)
{
    uint16_t w = f0a;
    uint64_t idx = nbytes;
    if (w != 0xffff) {
        idx = w;
    }
    void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    hkMemoryAllocator* tgt = *(hkMemoryAllocator**)((char*)tls + 0x58);
    tgt->blockFree(this, (uint32_t)idx);
}
}   // namespace ns_hknpHeightFieldShape_operator_delete

// @f4 0x14005ec70  Havok/physics/physics/dynamics/material/hknpMaterial.h:77
namespace ns_hknpMaterial_operator_delete {
extern "C" void* (*__imp_TlsGetValue)(uint32_t idx);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
void hknpMaterial_operator_delete(void* p)
{
    if (!p) return;
    void* tls = __imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void** obj = *(void***)((char*)tls + 0x58);
    reinterpret_cast<hkMemoryAllocator*>(obj)->blockFree(p, 0x50);
}
}   // namespace ns_hknpMaterial_operator_delete

// @f4 0x14005ecb0  Havok/physics/physics/extensions/physicssystem/hknpPhysicsSystem.h:26
namespace ns_hknpPhysicsSystemData_operator_delete {
// Import via IAT: dllimport makes the call site bind to __imp_TlsGetValue.
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

extern unsigned long hkMemoryRouter_s_memoryRouter;

// Stand-ins (Q5 flagged until include/ has the classes).
class hkMemoryAllocator {
public:
    virtual void Slot0();
    virtual void blockAlloc();
    virtual void blockFree(void*, uint32_t);
};

class Cls {
public:
    void* unk00;        // +0x00
    uint16_t f08;       // +0x08
    uint16_t f0a;       // +0x0a

    void hknpPhysicsSystemData_operator_delete(uint64_t a2);
};

void Cls::hknpPhysicsSystemData_operator_delete(uint64_t nbytes)
{
    uint16_t w = f0a;
    uint64_t idx = nbytes;
    if (w != 0xffff) {
        idx = w;
    }
    void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    hkMemoryAllocator* tgt = *(hkMemoryAllocator**)((char*)tls + 0x58);
    tgt->blockFree(this, (uint32_t)idx);
}
}   // namespace ns_hknpPhysicsSystemData_operator_delete

// @f4 0x14005ed00  gamebryo/corelibs/nimain/nismartpointer.h:155
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_NiCollisionObject_operator_assign(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}

// @f4 0x14005ee40
#pragma push_macro("NI_REF_OBJECT_DECLARED")
namespace ns_NiPointer_bhkNPCollisionObject_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef NI_REF_OBJECT_DECLARED
#define NI_REF_OBJECT_DECLARED
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long refCount;
};
#endif

NiRefObject** NiPointer_bhkNPCollisionObject_scalar_deleting_dtor(NiRefObject** object, unsigned int flags)
{
    NiRefObject* referenced = *object;
    if (referenced && _InterlockedDecrement(&referenced->refCount) == 0) {
        referenced->DeleteThis();
    }
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_NiPointer_bhkNPCollisionObject_scalar_deleting_dtor
#pragma pop_macro("NI_REF_OBJECT_DECLARED")

// @f4 0x14005eeb0
namespace ns_hkRefPtr_hkReferencedObject_scalar_deleting_dtor_CellHfCollision {

// An hkRefPtr<T> (one reference-counted Havok object pointer).  src: reasoned
struct LocalHkRefPtr {
    LocalHkRefPtr& Clear();

    hkReferencedObject* object;
};

// src: reasoned name (drops the reference and clears the pointer)
LocalHkRefPtr& LocalHkRefPtr::Clear()
{
    if (object)
        object->removeReference();
    object = 0;
    return *this;
}
}   // namespace ns_hkRefPtr_hkReferencedObject_scalar_deleting_dtor_CellHfCollision

// @f4 0x14005ef20
extern "C" {
extern const uint8_t CellHfCollision_vftable;
extern const uint8_t NiRefObject_vftable;
extern long NiRefObject_ms_uiObjects;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void CellHfCollision_Kill(void* object);
void BSTArray_NiPointer_bhkNPCollisionObject_BSTArrayHeapAllocator_dtor(void* member);
void MemoryManager_UpdateInitState(void* heap, uint32_t* state);
void MemoryManager_Deallocate(void* heap, void* object, uint32_t flags);
}

// src: CellHfCollision and NiRefObject vtables identify the deleting destructor.
void* DestroyCellHfCollision(void* object, uint32_t flags)
{
    *static_cast<const void**>(object) = &CellHfCollision_vftable;
    CellHfCollision_Kill(object);
    BSTArray_NiPointer_bhkNPCollisionObject_BSTArrayHeapAllocator_dtor(static_cast<uint8_t*>(object) + 0x10);
    *static_cast<const void**>(object) = &NiRefObject_vftable;
    _InterlockedDecrement(&NiRefObject_ms_uiObjects);

    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}

// @f4 0x14005efa0
namespace ns_hknpMinMaxQuadTree_MinMaxLevel_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void Free(void* p, uint32_t size);
};

extern "C" void* hkContainerHeapAllocator_s_alloc[];

struct TlsAlloc {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    TlsAlloc* alloc58;
};


// src: PC_PDB_2019 0x14005efa0
hkArr* target(hkArr* self, uint32_t flags) {
    uint32_t cap = self->capAndFlags;
    self->size = 0;
    if ((cap & 0x80000000u) == 0) {
        reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * sizeof(uint32_t)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x18);
    }
    return self;
}
}   // namespace ns_hknpMinMaxQuadTree_MinMaxLevel_scalar_deleting_dtor

// @f4 0x14005f020
namespace ns_NiRefObject_scalar_deleting_dtor {
extern char NiRefObject_vftable;
extern long NiRefObject_ms_uiObjects;
extern int MemoryManager_Instance_uiinitFence;
extern BSSpinLock MemoryManager_Instance_cbuffer;
extern void MemoryManager_UpdateInitState(BSSpinLock*, int*);
extern void MemoryManager_Deallocate(BSSpinLock*, void*, int);

// Stand-in (Q5 flagged until include/ has the class).
class NiRefObject {
public:
    void* vtbl;         // +0x00

    NiRefObject* NiRefObject_scalar_deleting_dtor(int flags);
};

NiRefObject* NiRefObject::NiRefObject_scalar_deleting_dtor(int flags)
{
    vtbl = &NiRefObject_vftable;
    _InterlockedDecrement(&NiRefObject_ms_uiObjects);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
    return this;
}
}   // namespace ns_NiRefObject_scalar_deleting_dtor

// @f4 0x14005f080
namespace ns_hknpBSHeightFieldShape_scalar_deleting_dtor {
extern uint8_t hknpBSHeightFieldShape_vftable;
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct hkMemoryAllocator {
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree(void* object, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* unk58;
};

struct hknpBSHeightFieldShape {
    void* vtable;
    uint16_t unk08;
    uint16_t unk0a;
    uint8_t unk0c[0x24];
    uint8_t unk30[0x80];
    uint8_t unkB0[0x60];
};

void hknpMinMaxQuadTree_dtor(void* object);
void hknpSparseCompactMap_unsigned_short_dtor(void* object);
void hknpShape_dtor(void* object);

hknpBSHeightFieldShape* hknpBSHeightFieldShape_scalar_deleting_dtor(hknpBSHeightFieldShape* object, uint32_t flags)
{
    object->vtable = (void*)&hknpBSHeightFieldShape_vftable;
    hknpMinMaxQuadTree_dtor(object->unkB0);
    hknpSparseCompactMap_unsigned_short_dtor(object->unk30);
    hknpShape_dtor(object);

    if (flags & 1)
    {
        uint32_t size = 0x110;
        uint16_t stored = object->unk0a;
        if (stored != 0xffff)
            size = stored;

        TlsBlock* tls = (TlsBlock*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        hkMemoryAllocator* vt = tls->unk58;
        vt->blockFree(object, size);
    }

    return object;
}
}   // namespace ns_hknpBSHeightFieldShape_scalar_deleting_dtor

// @f4 0x14005f1a0
namespace ns_hknpConstraintCinfo_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;  // hkMemoryRouter::s_memoryRouter (TLS slot of the thread's router)


// src: PC_PDB_2019 (hknpConstraintCinfo, Shared/Havok/CellHfCollision.cpp)
class hknpConstraintCinfo
{
public:
    static void operator delete(void* p, size_t numBytes)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, (int)numBytes);
    }

    void* ScalarDeletingDestructor(unsigned int flags);

    hkRefPtr<hkpConstraintData> m_constraintData;  // 00
    hknpBodyId m_bodyA;                            // 08
    hknpBodyId m_bodyB;                            // 0c
    unsigned char m_flags;                         // 10
};

// src: PC_PDB_2019 0x14005f1a0 (hknpConstraintCinfo scalar deleting destructor)
void* hknpConstraintCinfo::ScalarDeletingDestructor(unsigned int flags)
{
    this->~hknpConstraintCinfo();
    if (flags & 1)
        operator delete(this, sizeof(hknpConstraintCinfo));
    return this;
}
}   // namespace ns_hknpConstraintCinfo_scalar_deleting_dtor

// @f4 0x14005f230
namespace ns_hknpMaterial_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkStringPtr_dtor(void* self);

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

// src: PC_PDB_2019 0x14005f230
void* target(void* self, uint32_t flags) {
    hkStringPtr_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x50);
    }
    return self;
}
}   // namespace ns_hknpMaterial_scalar_deleting_dtor

// @f4 0x14005f280
namespace ns_hknpPhysicsSystemData_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpPhysicsSystemData_dtor(void* self);

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

// src: PC_PDB_2019 0x14005f280
hkObj* target(hkObj* self, uint32_t flags) {
    hknpPhysicsSystemData_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x78 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hknpPhysicsSystemData_scalar_deleting_dtor

// @f4 0x14005f300  bscore/BSTArray.inl:731
// Element type of the array; only its pointer is ever stored.
struct BhkNPCollisionObject;

// A BSTArray of bhkNPCollisionObject pointers: the heap block followed by the element count.
struct BhkNPCollisionObjectPtrArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTArray_AddUninitialized_bhkNPCollisionObject(BhkNPCollisionObjectPtrArray* array)
{
    uint32_t currentCapacity = array->heap.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->heap);
    return array->base.AddUninitialized(allocator, currentCapacity, sizeof(BhkNPCollisionObject*));
}

// @f4 0x14005f340  bscore/BSTArray.inl:731
namespace ns_BSTArray_hkRefPtr_hknpShape_BSTArrayHeapAllocator_AddUninitialized {
extern "C" unsigned int BSTArrayBase_AddUninitialized(void* self, void* functor, unsigned int n, unsigned int elem);
extern "C" char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;

struct Functor
{
    void* m_vtable;
    void* m_owner;
};

class BSTArray
{
public:
    unsigned int AddUninitialized();
    char m_pad[8];
    unsigned int m_size;
};

// src: PC_PDB_2019 0x14005f340
unsigned int BSTArray::AddUninitialized()
{
    unsigned int n = m_size;
    void* vt = &BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    Functor f;
    f.m_vtable = vt;
    f.m_owner = this;
    return BSTArrayBase_AddUninitialized((char*)this + 0x10, &f, n, 8);
}
}   // namespace ns_BSTArray_hkRefPtr_hknpShape_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x14005f380  bscore/BSTArray.inl:1188
namespace ns_BSTArray_NiPointer_bhkNPCollisionObject_BSTArrayHeapAllocator_Clear {
struct Object;
struct Object2;
struct NiRefObject;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

struct Object2
{
    NiRefObject* m0; // +0x0
};

struct NiRefObject
{
    virtual void vf0();
    virtual void DeleteThis();
    int m_uiRefCount; // +0x8
};


void BSTArrayHeapAllocator_Deallocate(Object*);

void BSTArray_NiPointer_bhkNPCollisionObject_BSTArrayHeapAllocator_Clear(Object* apArg1, unsigned char abFreeMemory)
{
    Object2* value7 = (Object2*)apArg1->m0;
    if (apArg1->m0 != 0)
    {
        Object2* value6 = (Object2*)apArg1->m0;
        if (apArg1->m10 != 0)
        {
            void* value = apArg1->m0;
            int value2 = apArg1->m10;
            Object2* cur = (Object2*)value;
            unsigned __int64 cur2 = (unsigned int)value2;
            do
            {
                if (cur->m0 != 0)
                {
                    NiRefObject* value5 = cur->m0;
                    long count0 = _InterlockedDecrement((long*)&cur->m0->m_uiRefCount);
                    if (count0 == 0)
                    {
                        value5->DeleteThis();
                    }
                }
                cur = (Object2*)((uint8_t*)cur + 0x8);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value6 = cur;
        }
        if (abFreeMemory != 0)
        {
            BSTArrayHeapAllocator_Deallocate(apArg1);
        }
        apArg1->m10 = 0;
        value7 = value6;
    }
}
}   // namespace ns_BSTArray_NiPointer_bhkNPCollisionObject_BSTArrayHeapAllocator_Clear

// @f4 0x14005f400  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_CellHfCollision {
// src: PC_PDB_2019 0x14005f400


// The engine's dynamic array: the heap block first, then the element count.
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
private:
    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
};

template <class T, class Allocator>
void BSTArray<T, Allocator>::DestructItems(unsigned int aiStartIndex, unsigned int aiCount)
{
    T* item = static_cast<T*>(this->data) + aiStartIndex;

    if (aiCount == 0)
        return;

    size_t remaining = aiCount;
    do
    {
        item->~T();
        ++item;
    } while (--remaining);
}

template class BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator>;
}   // namespace ns_BSTArray_DestructItems_CellHfCollision

// @f4 0x14005f450  gamebryo/corelibs/nimain/NiQuaternion.inl:184
namespace ns_NiQuaternion_FromAngleAxisX {
extern "C" float sinf(float angle);
extern "C" float cosf(float angle);

struct NiQuaternion {
    float m_fW;
    float m_fX;
    float m_fY;
    float m_fZ;
    void FromAngleAxisX(float angle);
};

void NiQuaternion::FromAngleAxisX(float fAngle)
{
    float halfAngle = fAngle * 0.5f;
    m_fX = sinf(halfAngle);
    m_fW = cosf(halfAngle);
    m_fY = 0.0f;
    m_fZ = 0.0f;
}
}   // namespace ns_NiQuaternion_FromAngleAxisX

// @f4 0x14005f580  gamebryo/corelibs/nimain/win32/NiMath.inl:100
// src: PC_PDB_2019 0x14005f580 (function name)
// src: PDB 1.10.155 (parameter names)
void NiSinCos(float fRadians, float& fSin, float& fCos)
{
    fSin = sinf(fRadians);
    fCos = cosf(fRadians);
}

// @f4 0x14005f600  gamebryo/corelibs/nimain/NiAVObject.inl:439
struct RefTarget
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140(void* owner);

    long refCount;
    void* owner;
};

struct Owner
{
    uint8_t unk000[0x100];
    RefTarget* target;
};

void NiAVObject_SetCollisionObject(Owner* owner, RefTarget* incoming)
{
    RefTarget* previous = owner->target;

    if (previous != incoming)
    {
        if (incoming != 0)
            _InterlockedIncrement(&incoming->refCount);

        owner->target = incoming;

        if (previous != 0 && _InterlockedDecrement(&previous->refCount) == 0)
            previous->unk08();
    }

    RefTarget* target = owner->target;
    if (target != 0 && target->owner != owner)
        target->unk140(owner);
}

// @f4 0x14005f660  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_unsigned_short_clearAndDeallocate {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)


class hkArrayBase
{
public:
    void _clearAndDeallocate(hkMemoryAllocator& allocator);

    uint16_t* _data;
    int32_t _size;
    int32_t _capacityAndFlags;
};

void hkArrayBase::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    int32_t capacityAndFlags = _capacityAndFlags;
    _size = 0;
    if (capacityAndFlags >= 0)
    {
        int32_t byteCount = (capacityAndFlags & 0x3FFFFFFF) * sizeof(uint16_t);
        alloc.bufFree(_data, byteCount);
        _data = 0;
        _capacityAndFlags = 0x80000000;
    }
    else
    {
        _data = 0;
        _capacityAndFlags = 0x80000000;
    }
}
}   // namespace ns_hkArrayBase_unsigned_short_clearAndDeallocate

// @f4 0x14005f6c0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_unsigned_int_clearAndDeallocate {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x14005f6c0)


struct Elem {
    uint32_t f;
};

template <typename T>
struct hkArrayBase {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator& alloc) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            alloc.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase<Elem>;
}   // namespace ns_hkArrayBase_unsigned_int_clearAndDeallocate

// @f4 0x14005f720  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hknpMinMaxQuadTree_MinMaxLevel_clearAndDeallocate {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void clear() { m_size = 0; }
    void _clearAndDeallocate(hkMemoryAllocator& alloc);
    static __forceinline void destruct(T* p, int n) {
        for (int64_t i = n - 1; i >= 0; --i)
            p[i].~T();
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
struct hknpMinMaxQuadTree {
    struct MinMaxLevel {
        hkArray<uint32_t, hkContainerHeapAllocator> m_minMaxData;   // 00
        uint16_t m_xRes;   // 10
        uint16_t m_zRes;   // 12
        uint32_t m_pad14;
    };
};

// src: PC_PDB_2019 0x14005f720
template <>
void hkArrayBase<hknpMinMaxQuadTree::MinMaxLevel>::_clearAndDeallocate(hkMemoryAllocator& alloc) {
    destruct(m_data, m_size);
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc.bufFree(m_data, getCapacity() * sizeof(hknpMinMaxQuadTree::MinMaxLevel));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArrayBase_hknpMinMaxQuadTree_MinMaxLevel_clearAndDeallocate

// @f4 0x14005f8e0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hknpMotionCinfo_clearAndDeallocate {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class hkMemoryAllocator
{
public:
    virtual void unknown000();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* buffer, int32_t numBytes);
};

struct hknpMotionCinfo
{
    uint8_t unknown000[0x70];
};

class hkArrayBase
{
public:
    enum
    {
        kCapacityMask = 0x3FFFFFFF,
        kDontDeallocate = (int32_t)0x80000000
    };

    void _clearAndDeallocate(hkMemoryAllocator& allocator);

    hknpMotionCinfo* _data;
    int32_t _size;
    int32_t _capacityAndFlags;
};

void hkArrayBase::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    int32_t capacity = _capacityAndFlags;
    _size = 0;
    if (capacity >= 0)
    {
        alloc.bufFree(_data, (capacity & kCapacityMask) * sizeof(hknpMotionCinfo));
        _data = 0;
        _capacityAndFlags = kDontDeallocate;
    }
    else
    {
        _data = 0;
        _capacityAndFlags = kDontDeallocate;
    }
}
}   // namespace ns_hkArrayBase_hknpMotionCinfo_clearAndDeallocate

// @f4 0x14005f940  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkRefPtr_hkReferencedObject_clearAndDeallocate_CellHfCollision {
struct hkReferencedObject {
    virtual void dtor() = 0;
    virtual void f08() = 0;
    virtual void getClassType() = 0;
    virtual void deleteThis() const = 0;
    union {
        long m_refCountAndSize;
        struct {
            unsigned short m_referenceCount;
            unsigned short m_memSizeAndFlags;
        };
    };
};

struct hkRefPtr {
    const hkReferencedObject* m_pntr;
    ~hkRefPtr() {
        const hkReferencedObject* p = m_pntr;
        if (p && p->m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = p->m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange((long*)&p->m_refCountAndSize, nextVal, oldVal) != oldVal);
            if ((short)nextVal == 0) {
                p->deleteThis();
            }
        }
        m_pntr = 0;
    }
};


struct hkArrayBase {
    hkRefPtr* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x14005f940
void hkArrayBase::_clearAndDeallocate(hkMemoryAllocator& alloc) {
    hkRefPtr* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~hkRefPtr();
    }
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
        alloc.bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (int)sizeof(hkRefPtr));
    }
    m_data = 0;
    m_capacityAndFlags = (int)0x80000000;
}
}   // namespace ns_hkArrayBase_hkRefPtr_hkReferencedObject_clearAndDeallocate_CellHfCollision

// @f4 0x14005fa10  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hknpConstraintCinfo_clearAndDeallocate {
// src: PC_PDB_2019 0x14005fa10

// The Havok heap allocator interface. Only the block release entry (slot 4) is
// used here; the earlier slots belong to the allocator's own interface.
class hkMemoryAllocator
{
public:
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void blockFree(void* p, int numBytes);
};


// The constraint record an array holds: a counted constraint plus its ids.
class hknpConstraintCinfo
{
public:
    hkRefPtr<hkReferencedObject> m_constraint;   // 0x00
    unsigned int m_constraintId;                 // 0x08
    unsigned int m_bodyIdA;                      // 0x0c
    unsigned int m_bodyIdB;                      // 0x10
    unsigned int m_flags;                        // 0x14
};

// A growable array; the top bit of the capacity word marks storage it does not own.
template <typename T>
class hkArrayBase
{
public:
    // Destroys every element and releases the storage block.
    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        T* data = m_data;
        int i = m_size - 1;
        for (; i >= 0; i--)
        {
            data[i].~T();
        }

        m_size = 0;

        if (m_capacityAndFlags >= 0)
        {
            alloc.blockFree(m_data, (m_capacityAndFlags & 0x3fffffff) * sizeof(T));
        }

        m_data = 0;
        m_capacityAndFlags = (int)0x80000000;
    }

    T* m_data;                  // 0x00
    int m_size;                 // 0x08
    int m_capacityAndFlags;     // 0x0c
};

template class hkArrayBase<hknpConstraintCinfo>;
}   // namespace ns_hkArrayBase_hknpConstraintCinfo_clearAndDeallocate

// @f4 0x14005fae0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hknpMaterial_clearAndDeallocate {
// src: PC_PDB_2019 0x14005fae0


template <typename T>
class hkArrayBase;

template <>
class hkArrayBase<hknpMaterial>
{
public:
    void _clearAndDeallocate(hkMemoryAllocator& alloc);

    hknpMaterial* m_data;       // 0x00
    int m_size;                 // 0x08
    int m_capacityAndFlags;     // 0x0C
};

void hkArrayBase<hknpMaterial>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    hknpMaterial* data = m_data;
    int i = m_size;
    while (--i >= 0)
    {
        data[i].~hknpMaterial();
    }
    m_size = 0;
    if (m_capacityAndFlags >= 0)
    {
        alloc.bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * sizeof(hknpMaterial));
    }
    m_data = 0;
    m_capacityAndFlags = (int)0x80000000;
}
}   // namespace ns_hkArrayBase_hknpMaterial_clearAndDeallocate

// @f4 0x14005fb70  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hknpMotionProperties_clearAndDeallocate {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x14005fb70)


struct Elem {
    uint64_t f[8];
};

template <typename T>
struct hkArrayBase {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator& alloc) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            alloc.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase<Elem>;
}   // namespace ns_hkArrayBase_hknpMotionProperties_clearAndDeallocate

// @f4 0x14005fbd0  Havok/common/base/container/array/hkarray.inl:361
namespace ns_hkArrayBase_hknpMaterial_expandOne {
struct LocalObject;

struct hknpMaterial
{
    uint8_t unk00[0x50];
};

struct EntryArray
{
    hknpMaterial* data;
    int32_t size;
    uint32_t capacityBits;
};
void hkArrayUtil_reserveMore(void*,LocalObject*,int);
void hknpMaterial_ctor(hknpMaterial* entry);

hknpMaterial* hkArrayBase_hknpMaterial_expandOne(EntryArray* array, void* alloc)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(alloc, (LocalObject*)array, 0x50);

    hknpMaterial* slot = array->data + array->size;
    if (slot != 0)
        hknpMaterial_ctor(slot);

    hknpMaterial* result = array->data + array->size;
    array->size = array->size + 1;
    return result;
}
}   // namespace ns_hkArrayBase_hknpMaterial_expandOne

// @f4 0x14005fc30  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hknpBodyCinfo_pushBack {
struct hknpBodyCinfo
{
    uint8_t unk00[0x60];
};

struct LocalObject
{
    hknpBodyCinfo* data;
    int32_t size;
    uint32_t capacityBits;
};

void hkArrayUtil_reserveMore(void* lock, LocalObject* array, int itemSize);
void hknpBodyCinfo_ctor_CellHfCollision(hknpBodyCinfo* dest, const void* source);

void hkArrayBase_hknpBodyCinfo_pushBack(LocalObject* array, void* alloc, const void* t)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(alloc, array, 0x60);

    hknpBodyCinfo* slot = array->data + array->size;
    if (slot != 0)
        hknpBodyCinfo_ctor_CellHfCollision(slot, t);

    ++array->size;
}
}   // namespace ns_hkArrayBase_hknpBodyCinfo_pushBack

// @f4 0x14005fc90  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkRefPtr_hkReferencedObject_pushBack {


template <typename T>
class hkRefPtr
{
public:
	T* m_pntr;

	hkRefPtr& operator=(const hkRefPtr& rhs)
	{
		if (rhs.m_pntr)
			rhs.m_pntr->addReference();
		m_pntr = rhs.m_pntr;
		return *this;
	}
};


template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _pushBack(hkMemoryAllocator& alloc, const T& t);
};

template <typename T>
void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
	T* p = &m_data[m_size];
	if (p)
		*p = t;
	++m_size;
}

template class hkArrayBase<hkRefPtr<const hkReferencedObject>>;
}   // namespace ns_hkArrayBase_hkRefPtr_hkReferencedObject_pushBack

// @f4 0x14005fd20  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hknpMaterial_pushBack {
struct LocalObject;

struct hknpMaterial
{
    uint64_t m_name;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t m_surfaceVelocity;
    uint64_t unk38;
    uint64_t m_userData;
    uint64_t unk48;
};

struct EntryArray
{
    hknpMaterial* data;
    int32_t size;
    uint32_t capacityBits;
};
void hkArrayUtil_reserveMore(void*,LocalObject*,int);
void hknpMaterial_ctor_2(hknpMaterial* dest, const void* source);

void hkArrayBase_hknpMaterial_pushBack(EntryArray* array, void* alloc, const void* t)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(alloc, (LocalObject*)array, 0x50);

    hknpMaterial* slot = &array->data[array->size];
    if (slot != 0)
        hknpMaterial_ctor_2(slot, t);

    ++array->size;
}
}   // namespace ns_hkArrayBase_hknpMaterial_pushBack

// @f4 0x14005fdd0  shared/havok/CellHfCollision.cpp:40
namespace ns_hknpBSHeightFieldShape_calcSize {
struct hknpBSHeightFieldShape
{
    int hknpBSHeightFieldShape_calcSize();
};

int hknpBSHeightFieldShape::hknpBSHeightFieldShape_calcSize()
{
    return 0x110;
}
}   // namespace ns_hknpBSHeightFieldShape_calcSize

// @f4 0x14005fde0  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_unsigned_short_clear {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};


void hkArrayBase_unsigned_short_clear(Object* apArg1)
{
    apArg1->m8 = 0;
}
}   // namespace ns_hkArrayBase_unsigned_short_clear

// @f4 0x14005fdf0  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_unsigned_int_clear {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};


void hkArrayBase_unsigned_int_clear(Object* apArg1)
{
    apArg1->m8 = 0;
}
}   // namespace ns_hkArrayBase_unsigned_int_clear

// @f4 0x14005fe00  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_hknpMinMaxQuadTree_MinMaxLevel_clear {

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;


struct MinMaxLevel
{
	hkArray<int, hkContainerHeapAllocator> m_nodes;
	char m_pad[8];
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void clear();
};

// src: PC_PDB_2019 0x14005fe00
template <typename T>
void hkArrayBase<T>::clear()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
}

template class hkArrayBase<MinMaxLevel>;
}   // namespace ns_hkArrayBase_hknpMinMaxQuadTree_MinMaxLevel_clear

// @f4 0x14005ff70  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_hkRefPtr_hkReferencedObject_clear_CellHfCollision {
struct hkReferencedObject {
    virtual void dtor() = 0;
    virtual void f08() = 0;
    virtual void getClassType() = 0;
    virtual void deleteThis() const = 0;
    union {
        long m_refCountAndSize;
        struct {
            unsigned short m_referenceCount;
            unsigned short m_memSizeAndFlags;
        };
    };
};

struct hkRefPtr {
    const hkReferencedObject* m_pntr;
    ~hkRefPtr() {
        const hkReferencedObject* p = m_pntr;
        if (p && p->m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = p->m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange((long*)&p->m_refCountAndSize, nextVal, oldVal) != oldVal);
            if ((short)nextVal == 0) {
                p->deleteThis();
            }
        }
        m_pntr = 0;
    }
};

struct hkArrayBase {
    hkRefPtr* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clear();
};

// src: PC_PDB_2019 0x14005ff70
void hkArrayBase::clear() {
    hkRefPtr* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~hkRefPtr();
    }
    m_size = 0;
}
}   // namespace ns_hkArrayBase_hkRefPtr_hkReferencedObject_clear_CellHfCollision

// @f4 0x140060020  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_hknpConstraintCinfo_clear {
// src: PC_PDB_2019 0x140060020


class hknpConstraintCinfo {
public:
    hkRefPtr<hkReferencedObject> m_constraintData;
    uint64_t m_unk08;
    uint64_t m_unk10;
};

template <class T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clear();
};

template <>
void hkArrayBase<hknpConstraintCinfo>::clear() {
    hknpConstraintCinfo* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~hknpConstraintCinfo();
    }
    m_size = 0;
}
}   // namespace ns_hkArrayBase_hknpConstraintCinfo_clear

// @f4 0x1400600d0  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_hknpMaterial_clear {

namespace hkArrayUtil
{
    template<typename T>
    inline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
}

template<typename T>
class hkArrayBase
{
public:
    // src: PC_PDB_2019 0x1400600d0
    void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};


template void hkArrayBase<hknpMaterial>::clear();
}   // namespace ns_hkArrayBase_hknpMaterial_clear

// @f4 0x140060140  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_unsigned_short_hkContainerHeapAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x140060140
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};


extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;


template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
	void clearAndDeallocate();
};

// src: PC_PDB_2019 0x140060140
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 2);
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

// src: PC_PDB_2019 0x140060140
template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 2);
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template void hkArray<unsigned short, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace ns_hkArray_unsigned_short_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x1400601a0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_unsigned_int_hkContainerHeapAllocator_clearAndDeallocate {
// The heap every buffer's block comes from: an object with a virtual free entry.
class hkMemoryAllocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// Frees the buffer's block and marks the buffer empty.
void hkArray_unsigned_int_hkContainerHeapAllocator_clearAndDeallocate(ValueBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArray_unsigned_int_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x140060200  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hknpMinMaxQuadTree {
// src: PC_PDB_2019 0x140060200
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray()
	{
		m_size = 0;
		if (m_capacityAndFlags >= 0)
		{
			hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
			alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
		}
		m_data = 0;
		m_capacityAndFlags = 0x80000000;
	}
};

namespace hknpMinMaxQuadTree
{
	struct MinMaxLevel
	{
		hkArray<int, hkContainerHeapAllocator> m_nodes;
		char m_pad[8];
	};
}

template <typename T, typename A>
class hkArray2
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void clearAndDeallocate();
};

// src: PC_PDB_2019 0x140060200
template <typename T, typename A>
void hkArray2<T, A>::clearAndDeallocate()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template void hkArray2<hknpMinMaxQuadTree::MinMaxLevel, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace ns_hkArray_clearAndDeallocate_hknpMinMaxQuadTree

// @f4 0x1400603a0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hknpMotionCinfo_hkContainerHeapAllocator_clearAndDeallocate {
// addr: 0x1400603a0
// src: reasoned name

class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* block, uint32_t bytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct Buffer {
    void* data;
    uint32_t field08;
    int32_t count;
};


void hkArray_hknpMotionCinfo_hkContainerHeapAllocator_clearAndDeallocate(Buffer* buffer)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 0x70;
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->bufFree(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArray_hknpMotionCinfo_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x140060400  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_CellHfCollision {
// Havok array of reference-counted pointers: releases every element, newest first, then frees the
// buffer unless the array does not own it.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// The container heap allocator's shared instance.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};


namespace hkArrayUtil
{
// Destroys n elements, last first.
template <class T>
__forceinline void destruct(T* ptr, int numElements)
{
    for (int i = numElements - 1; i >= 0; --i)
        ptr[i].~T();
}
}

template <class T, class Allocator>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    ~hkArray();

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void clearAndDeallocate();

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::clearAndDeallocate()
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        Allocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

// src: PC_PDB_2019 0x140060400
template <>
void hkArray<hkRefPtr<const hkReferencedObject>, hkContainerHeapAllocator>::clearAndDeallocate()
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        hkContainerHeapAllocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(hkRefPtr<const hkReferencedObject>));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArray_clearAndDeallocate_CellHfCollision

// @f4 0x1400604d0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hknpConstraintCinfo_hkContainerHeapAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x1400604d0
class hkpConstraintData
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void getClassType();
	virtual void DeleteThis() const;

	union
	{
		mutable volatile long m_memSizeAndRefCount;
		struct
		{
			unsigned short m_refCount;
			unsigned short m_memSize;
		};
	};

	void removeReference() const
	{
		if (m_memSize == 0)
			return;
		for (;;)
		{
			long old = m_memSizeAndRefCount;
			long value = (long)((((unsigned int)old - 1) ^ (unsigned int)old) & 0xFFFF) ^ old;
			if (_InterlockedCompareExchange(&m_memSizeAndRefCount, value, old) == old)
			{
				if ((unsigned short)value == 0)
					DeleteThis();
				break;
			}
		}
	}
};

class hknpConstraintCinfo
{
public:
	hkpConstraintData* m_pntr;
	char m_pad[16];

	~hknpConstraintCinfo()
	{
		if (m_pntr != 0)
			m_pntr->removeReference();
		m_pntr = 0;
	}
};

class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
	void clearAndDeallocate();
};

template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template void hkArray<hknpConstraintCinfo, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace ns_hkArray_hknpConstraintCinfo_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x1400605a0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hknpMaterial_hkContainerHeapAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x1400605a0
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;


struct Elem
{
	hkStringPtr m_str;
	char m_pad[0x48];

	~Elem() {}
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void clearAndDeallocate();
};

// src: PC_PDB_2019 0x1400605a0
template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template void hkArray<Elem, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace ns_hkArray_hknpMaterial_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x140060630  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hknpMotionProperties_hkContainerHeapAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x140060630 (twin 0x140060630)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[8];
};


template struct hkArray<Elem>;
}   // namespace ns_hkArray_hknpMotionProperties_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x140060870  shared/havok/CellHfCollision.cpp:43
namespace ns_hknpBSHeightFieldShape_getQuadInfoAt {
namespace
{
	// Only the members this function uses. Field names are guesses.
	class hknpBSHeightFieldShape
	{
	public:
		virtual void getQuadInfoAt(int x, int z, hkVector4f* heightOut, unsigned short* shapeTagOut, unsigned int* triangleFlipOut) const;

		uint64_t uiUnknown08;   // meaning unknown
		uint64_t uiUnknown10;   // meaning unknown
		uint64_t uiUnknown18;   // meaning unknown
		uint64_t uiUnknown20;   // meaning unknown
		uint64_t uiUnknown28;   // meaning unknown
		uint64_t uiUnknown30;   // meaning unknown
		uint64_t uiUnknown38;   // meaning unknown
		uint64_t uiUnknown40;   // meaning unknown
		uint64_t uiUnknown48;   // meaning unknown
		uint64_t uiUnknown50;   // meaning unknown
		uint64_t uiUnknown58;   // meaning unknown
		uint64_t uiUnknown60;   // meaning unknown
		uint64_t uiUnknown68;   // meaning unknown
		uint64_t uiUnknown70;   // meaning unknown
		uint64_t uiUnknown78;   // meaning unknown
		uint64_t uiUnknown80;   // meaning unknown
		uint64_t uiUnknown88;   // meaning unknown
		uint64_t uiUnknown90;   // meaning unknown
		uint64_t uiUnknown98;   // meaning unknown
		uint64_t uiUnknownA0;   // meaning unknown
		uint64_t uiUnknownA8;   // meaning unknown
		uint64_t uiUnknownB0;   // meaning unknown
		uint64_t uiUnknownB8;   // meaning unknown
		uint64_t uiUnknownC0;   // meaning unknown
		uint64_t uiUnknownC8;   // meaning unknown
		uint64_t uiUnknownD0;   // meaning unknown
		uint64_t uiUnknownD8;   // meaning unknown
		uint64_t uiUnknownE0;   // meaning unknown
		uint64_t uiUnknownE8;   // meaning unknown
		float* pHeights;              // 0xF0, row-major height samples (guess)
		unsigned short* pShapeTags;   // 0xF8, per-sample shape tags, may be null (guess)
		int iMaxZ;                    // 0x100, highest z index (guess)
		float fBaseHeight;            // 0x104 (guess)
		int iWidth;                   // 0x108, samples per row (guess)

		float GetClampedHeight(int x, int z) const
		{
			int clampedX = hkMath::clamp(x, 0, iWidth - 1);
			int clampedZ = hkMath::clamp(z, 0, iMaxZ);
			return fBaseHeight + pHeights[clampedX + (iMaxZ - clampedZ) * iWidth];
		}
	};

	// src: PC_PDB_2019 0x140060870
	void hknpBSHeightFieldShape::getQuadInfoAt(int x, int z, hkVector4f* heightOut, unsigned short* shapeTagOut, unsigned int* triangleFlipOut) const
	{
		heightOut->set(GetClampedHeight(x, z), GetClampedHeight(x + 1, z), GetClampedHeight(x, z + 1), GetClampedHeight(x + 1, z + 1));
		if (pShapeTags)
		{
			int tagX = hkMath::clamp(x, 0, iWidth - 1);
			int tagZ = hkMath::clamp(z, 0, iMaxZ);
			*shapeTagOut = pShapeTags[tagX + (iMaxZ - tagZ) * iWidth];
		}
		*triangleFlipOut = 0;
	}
}
}   // namespace ns_hknpBSHeightFieldShape_getQuadInfoAt

// @f4 0x140060ac0  Havok/physics/physics/collide/shape/composite/heightfield/hknpHeightFieldShape.h:123
namespace ns_hknpHeightFieldShape_getType {
// hknpHeightFieldShape::getType  // src: PC_PDB_2019 0x140060ac0

struct hknpShapeType
{
	enum Enum
	{
		SHAPE_TYPE_HEIGHTFIELD = 9
	};
};

struct hknpHeightFieldShape
{
	virtual hknpShapeType::Enum getType() const;
};

hknpShapeType::Enum hknpHeightFieldShape::getType() const
{
	return hknpShapeType::SHAPE_TYPE_HEIGHTFIELD;
}
}   // namespace ns_hknpHeightFieldShape_getType

// @f4 0x140060ad0  Havok/common/base/types/geometry/aabb/hkAabb.inl:93
namespace ns_hkAabb_includeAabb {
// src: PDB 1.10.155 (names and layouts of this function and its classes)


struct hkAabb
{
    __m128 m_min;
    __m128 m_max;

    void includeAabb(const hkAabb& aabb);
};

void hkAabb::includeAabb(const hkAabb& aabb)
{
    m_min = _mm_min_ps(m_min, aabb.m_min);
    m_max = _mm_max_ps(m_max, aabb.m_max);
}
}   // namespace ns_hkAabb_includeAabb

// @f4 0x140060af0  Havok/common/base/types/hkhandle.h:78
namespace ns_hkHandle_unsigned_int_2147483647_hknpMotionIdBaseDiscriminant_invalid {
struct Object;

struct Object
{
    int m0; // +0x0
};


Object* hkHandle_unsigned_int_2_hknpMotionIdBaseDiscriminant_invalid(Object* apArg1)
{
    apArg1->m0 = 0x7fffffff;
    return apArg1;
}
}   // namespace ns_hkHandle_unsigned_int_2147483647_hknpMotionIdBaseDiscriminant_invalid

// @f4 0x140060b60  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hkRefPtr_hkReferencedObject_hkContainerHeapAllocator_pushBack {
// hkArray<hkRefPtr<hkReferencedObject const>, hkContainerHeapAllocator>::pushBack
// src: PDB 1.10.155 0x140060b60


class hkReferencedObject : public hkBaseObject
{
public:
    void addReference() const;

    mutable int16_t m_referenceCount;   // +0x08
    uint16_t m_memSizeAndFlags;         // +0x0a
};

inline void hkReferencedObject::addReference() const
{
    if (m_memSizeAndFlags == 0)
        return;

    uint32_t oldValue;
    uint32_t newValue;
    do
    {
        oldValue = *reinterpret_cast<const uint32_t*>(&m_referenceCount);
        newValue = (oldValue & 0xffff0000) | ((oldValue + 1) & 0xffff);
    }
    while (static_cast<uint32_t>(_InterlockedCompareExchange(
               reinterpret_cast<long*>(&m_referenceCount),
               static_cast<long>(newValue),
               static_cast<long>(oldValue))) != oldValue);
}


class hkMemoryAllocator;


struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int sizeElem);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

template <class T, class Allocator>
class hkArray
{
public:
    void pushBack(const T& value);

    T* m_data;                 // +0x00
    int m_size;                // +0x08
    int m_capacityAndFlags;    // +0x0c
};

typedef hkArray<hkRefPtr<const hkReferencedObject>, hkContainerHeapAllocator> hkRefPtrArray;

template <>
void hkRefPtrArray::pushBack(const hkRefPtr<const hkReferencedObject>& e)
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(hkRefPtr<const hkReferencedObject>));

    hkRefPtr<const hkReferencedObject>* slot = &m_data[m_size];
    if (slot)
        new (slot) hkRefPtr<const hkReferencedObject>(e);

    ++m_size;
}
}   // namespace ns_hkArray_hkRefPtr_hkReferencedObject_hkContainerHeapAllocator_pushBack

// @f4 0x140060bf0  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hknpMaterial_hkContainerHeapAllocator_pushBack {
class Object;


struct EntryArray
{
    hknpMaterial* data;
    int32_t size;
    uint32_t capacityBits;
};

extern Object hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(void* lock, void* owner, int size);
void hknpMaterial_ctor_2(hknpMaterial* dest, const hknpMaterial* src);

void hkArray_hknpMaterial_hkContainerHeapAllocator_pushBack(EntryArray* array, const hknpMaterial* e)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 0x50);

    hknpMaterial* slot = array->data + array->size;
    if (slot != 0)
        hknpMaterial_ctor_2(slot, e);

    array->size++;
}
}   // namespace ns_hkArray_hknpMaterial_hkContainerHeapAllocator_pushBack

// @f4 0x140060c70  Havok/common/base/types/hkrefptr.inl:139
namespace ns_hkRefPtr_hkObjectResource_setAndDontIncrementRefCount {

struct Obj : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void setAndDontIncrementRefCount(T* e);
};

// src: PC_PDB_2019 0x140060c70
template <>
void hkRefPtr<Obj>::setAndDontIncrementRefCount(Obj* e) {
    if (m_pntr && m_pntr != e) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace ns_hkRefPtr_hkObjectResource_setAndDontIncrementRefCount

// @f4 0x140060ce0  Havok/common/base/types/hkrefptr.inl:139
namespace ns_hkRefPtr_hknpShape_setAndDontIncrementRefCount_CellHfCollision {

struct Obj : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void setAndDontIncrementRefCount(T* e);
};

// src: PC_PDB_2019 0x140060ce0
template <>
void hkRefPtr<Obj>::setAndDontIncrementRefCount(Obj* e) {
    if (m_pntr && m_pntr != e) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace ns_hkRefPtr_hknpShape_setAndDontIncrementRefCount_CellHfCollision

// @f4 0x140060d70  Havok/physics/physics/collide/shape/hknpShape.inl:82

class hkReferencedObject;

struct TlsBlock {
    uint8_t unk00[0x58];
    void* unk58;
};

struct TlsAllocator {
    virtual void* unk00();
    virtual void* unk08(uint32_t size);
};

extern DWORD hkMemoryRouter_s_memoryRouter;

void* hkRefCountedProperties_ctor(void* object);
void hkRefCountedProperties_addPropertyInternal(void* object, uint16_t index, void* value, int unused);

void hknpShape::setProperty(uint16_t index, hkReferencedObject* value)
{
    if (*(void* *)&(this)->m_properties == 0)
    {
        TlsBlock* tls = (TlsBlock*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        TlsAllocator* allocator = (TlsAllocator*)tls->unk58;
        void* object = allocator->unk08(0x10);
        if (object)
            object = hkRefCountedProperties_ctor(object);
        *(void* *)&(this)->m_properties = object;
    }
    hkRefCountedProperties_addPropertyInternal(*(void* *)&(this)->m_properties, index, value, 0);
}


// @f4 0x1429a2dd0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_CellHfCollision {
extern float DEG_TO_RAD_CellHfCollision;
extern float DEG_1_CellHfCollision;

void init_DEG_1_CellHfCollision()
{
    DEG_1_CellHfCollision = DEG_TO_RAD_CellHfCollision;
}
}   // namespace ns_init_DEG_1_CellHfCollision

// @f4 0x1429a2df0  bscore/bscoremath.h:52
namespace ns_init_DEG_90_CellHfCollision {
extern float DEG_1_CellHfCollision;
extern float DEG_90_CellHfCollision;

// Derives one global setting from another at startup.
void init_DEG_90_CellHfCollision()
{
    DEG_90_CellHfCollision = DEG_1_CellHfCollision * 90.0f;
}
}   // namespace ns_init_DEG_90_CellHfCollision

// @f4 0x1429a2e10  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_CellHfCollision {
extern float fHk2BSScaleSC_CellHfCollision;
extern float fBS2HkScaleSC_CellHfCollision;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_CellHfCollision()
{
    fBS2HkScaleSC_CellHfCollision = 1.0f / fHk2BSScaleSC_CellHfCollision;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_CellHfCollision

// @f4 0x1429a2e30  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_CellHfCollision {
extern "C" float fBS2HkScaleSC_CellHfCollision;
extern "C" float vBS2HkScaleSC_CellHfCollision;
extern "C" float vBS2HkScaleSC_m128_f32_1_CellHfCollision;
extern "C" float vBS2HkScaleSC_m128_f32_2_CellHfCollision;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vBS2HkScaleSC_CellHfCollision()
{
    float v = fBS2HkScaleSC_CellHfCollision;
    vBS2HkScaleSC_CellHfCollision = v;
    vBS2HkScaleSC_m128_f32_1_CellHfCollision = v;
    vBS2HkScaleSC_m128_f32_2_CellHfCollision = v;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_CellHfCollision

// @f4 0x1429a2e60  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_CellHfCollision {
extern "C" float fHk2BSScaleSC_CellHfCollision;
extern "C" float vHk2BSScaleSC_CellHfCollision;
extern "C" float vHk2BSScaleSC_m128_f32_1_CellHfCollision;
extern "C" float vHk2BSScaleSC_m128_f32_2_CellHfCollision;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vHk2BSScaleSC_CellHfCollision()
{
    float v = fHk2BSScaleSC_CellHfCollision;
    vHk2BSScaleSC_CellHfCollision = v;
    vHk2BSScaleSC_m128_f32_1_CellHfCollision = v;
    vHk2BSScaleSC_m128_f32_2_CellHfCollision = v;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_CellHfCollision
