// Functions of gamebryo/corelibs/nimain/NiTimeController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <stddef.h>
#include <float.h>
#include "NiObject.h"
#include "NiPoint3.h"
#include <windows.h>
#include <new>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "fields/NiTimeController.h"
#include "types/NiNode.h"
#include "types/BSGeometry.h"
#include "NiObjectNET.h"
#include "types/NiRTTI.h"

// @f4 0x141ba6410  gamebryo/corelibs/nimain/NiTimeController.cpp:425
namespace ns_NiTimeController_CopyMembers {
class NiObject;
class NiCloningProcess;

extern "C" void BSCRC32_GenerateCRC_uint64(unsigned int&, unsigned __int64, unsigned int);

// The engine's hash map (BSTScatterTable): buckets of { key, value, next }, chains end at a sentinel.
// src: PC_PDB_2019 (class name).  Reasoned layout of the members used here.
template <class K, class V>
class BSTHashMap {
public:
    struct Entry {
        K key;
        V value;
        Entry* pNext;
    };

    bool GetAt(K akKey, V& arValue) const
    {
        unsigned int uiHash;
        BSCRC32_GenerateCRC_uint64(uiHash, reinterpret_cast<unsigned __int64>(akKey), 0);
        Entry* pFound = nullptr;
        if (pEntries) {
            Entry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if ((pEntry && pEntry->pNext)) {
                do {
                    if (pEntry->key == akKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        const bool bFound = pFound != nullptr;
        if (bFound) {
            arValue = pFound->value;
        }
        return bFound;
    }

    uint64_t uiUnk00;
    unsigned int uiSize;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiLastFree;
    Entry* pSentinel;
    void* pAllocator;
    Entry* pEntries;
};

// src: PC_PDB_2019 (class and member names)
class NiCloningProcess {
public:
    BSTHashMap<NiObject*, NiObject*> m_kCloneMap;
};

// src: PC_PDB_2019 (class name).  Only the slots this function calls are named (RTTI casts).
class NiObject {
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const void* GetRTTI() const;   // slot 2
    virtual void VirtualFunction03();
    virtual NiNode* IsNode();               // slot 4
    virtual void VirtualFunction05();
    virtual void VirtualFunction06();
    virtual void VirtualFunction07();
    virtual BSGeometry* IsGeometry();       // slot 8
    virtual void VirtualFunction09();
    virtual void VirtualFunction10();
    virtual void VirtualFunction11();
    virtual void VirtualFunction12();
    virtual void VirtualFunction13();
    virtual void VirtualFunction14();
    virtual void VirtualFunction15();
    virtual void VirtualFunction16();
    virtual void VirtualFunction17();
    virtual void VirtualFunction18();
    virtual void VirtualFunction19();
    virtual void VirtualFunction20();
    virtual void VirtualFunction21();
    virtual void VirtualFunction22();
    virtual void VirtualFunction23();
    virtual void VirtualFunction24();
    virtual void VirtualFunction25();
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);   // slot 26
    virtual void VirtualFunction27();
    virtual void VirtualFunction28();
    virtual void VirtualFunction29();
    virtual void VirtualFunction30();
    virtual void VirtualFunction31();
    virtual void ProcessClone(NiCloningProcess& kCloning);   // slot 32
    virtual void VirtualFunction33();
    virtual void VirtualFunction34();
    virtual void VirtualFunction35();
    virtual void VirtualFunction37();
    virtual void VirtualFunction36();
    virtual void VirtualFunction38();
    virtual void VirtualFunction39();
    virtual void VirtualFunction40();
    virtual void VirtualFunction41();
    virtual void PostLinkObject(NiObject* apObject);   // slot 42 (reasoned name)

    void CopyMembers(NiObject* pkDest, NiCloningProcess& kCloning);

    __forceinline void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if (_InterlockedExchangeAdd(&m_uiRefCount, -1) - 1 == 0) {
            DeleteThis();
        }
    }

    volatile long m_uiRefCount;
};

// src: PC_PDB_2019 (class name)
template <class T>
class NiPointer {
public:
    NiPointer(T* pObject = nullptr) : m_pObject(pObject)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }
    NiPointer& operator=(const NiPointer& kPtr)
    {
        if (m_pObject != kPtr.m_pObject) {
            if (kPtr.m_pObject) {
                kPtr.m_pObject->IncRefCount();
            }
            T* pOld = m_pObject;
            m_pObject = kPtr.m_pObject;
            if (pOld) {
                (pOld)->DecRefCount();
            }
        }
        return *this;
    }

    T* m_pObject;
};

class NiObjectNET : public NiObject {
};

// src: PC_PDB_2019 (class and member names)
class NiTimeController : public NiObject {
public:
    void CopyMembers(NiTimeController* pkDest, NiCloningProcess& kCloning);

    unsigned short m_uFlags;
    float m_fFrequency;
    float m_fPhase;
    float m_fLoKeyTime;
    float m_fHiKeyTime;
    float m_fStartTime;
    float m_fLastTime;
    float m_fWeightedLastTime;
    float m_fScaledTime;
    NiObjectNET* m_pkTarget;
    NiPointer<NiTimeController> m_spNext;
};

// src: PC_PDB_2019 0x141ba6410
void NiTimeController::CopyMembers(NiTimeController* pkDest, NiCloningProcess& kCloning)
{
    NiObject::CopyMembers(pkDest, kCloning);

    pkDest->m_uFlags = m_uFlags;
    pkDest->m_fFrequency = m_fFrequency;
    pkDest->m_fPhase = m_fPhase;
    pkDest->m_fLoKeyTime = m_fLoKeyTime;
    pkDest->m_fHiKeyTime = m_fHiKeyTime;
    pkDest->m_fStartTime = m_fStartTime;
    pkDest->m_fLastTime = m_fLastTime;
    pkDest->m_fWeightedLastTime = m_fWeightedLastTime;

    if (m_pkTarget) {
        NiObject* pkClone = nullptr;
        if (kCloning.m_kCloneMap.GetAt(m_pkTarget, pkClone) && m_pkTarget->GetRTTI() == pkClone->GetRTTI()) {
            pkDest->m_pkTarget = static_cast<NiObjectNET*>(pkClone);
        } else {
            pkDest->m_pkTarget = nullptr;
        }
    }

    if (m_spNext.m_pObject) {
        NiTimeController* pClone = static_cast<NiTimeController*>(m_spNext.m_pObject->CreateClone(kCloning));
        NiTimeController* pOld = pkDest->m_spNext.m_pObject;
        if (pOld != pClone) {
            if (pClone) pClone->IncRefCount();
            pkDest->m_spNext.m_pObject = pClone;
            if (pOld) pOld->DecRefCount();
        }
    }
}
}   // namespace ns_NiTimeController_CopyMembers

// @f4 0x141ba6580  gamebryo/corelibs/nimain/NiTimeController.cpp:470
namespace ns_NiTimeController_LoadBinary {
typedef uint64_t (*StoredCallback1)(uint64_t, uint64_t, uint64_t);
typedef uint64_t (*StoredCallback2)(uint64_t, uint64_t, uint64_t);
typedef uint64_t (*StoredCallback3)(uint64_t, uint64_t, uint64_t);
typedef uint64_t (*StoredCallback4)(uint64_t, uint64_t, uint64_t);
typedef uint64_t (*StoredCallback5)(uint64_t, uint64_t, uint64_t);
void NiObject_LoadBinary();
void NiStream_ReadLinkID(uint64_t);

void NiTimeController_LoadBinary(int64_t self,int64_t kStream)

{
  int64_t *value1;
  int64_t value2;

  NiObject_LoadBinary();
  NiStream_ReadLinkID((uint64_t)(kStream));
  value1 = *(int64_t **)(kStream + 0x398);
  value2 = (*reinterpret_cast<const StoredCallback1*>((*value1 + 0x28)))((uint64_t)(value1), (uint64_t)(self + 0x10), (uint64_t)(2));
  value1[1] = value1[1] + value2;
  value1 = *(int64_t **)(kStream + 0x398);
  value2 = (*reinterpret_cast<const StoredCallback2*>((*value1 + 0x28)))((uint64_t)(value1), (uint64_t)(self + 0x14), (uint64_t)(4));
  value1[1] = value1[1] + value2;
  value1 = *(int64_t **)(kStream + 0x398);
  value2 = (*reinterpret_cast<const StoredCallback3*>((*value1 + 0x28)))((uint64_t)(value1), (uint64_t)(self + 0x18), (uint64_t)(4));
  value1[1] = value1[1] + value2;
  value1 = *(int64_t **)(kStream + 0x398);
  value2 = (*reinterpret_cast<const StoredCallback4*>((*value1 + 0x28)))((uint64_t)(value1), (uint64_t)(self + 0x1c), (uint64_t)(4));
  value1[1] = value1[1] + value2;
  value1 = *(int64_t **)(kStream + 0x398);
  value2 = (*reinterpret_cast<const StoredCallback5*>((*value1 + 0x28)))((uint64_t)(value1), (uint64_t)(self + 0x20), (uint64_t)(4));
  value1[1] = value1[1] + value2;
  NiStream_ReadLinkID((uint64_t)(kStream));
  ((fields::NiTimeController *)self)->m_uFlags_Flags = ((fields::NiTimeController *)self)->m_uFlags_Flags & 0xff7f | 0x40;
  return;
}
}   // namespace ns_NiTimeController_LoadBinary

// @f4 0x141ba6680  gamebryo/corelibs/nimain/NiTimeController.cpp:488
uint64_t NiStream_GetObjectFromLinkID(uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface141ba6680_3c {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t NiTimeController_LinkObject(uint64_t self, uint64_t kStream)
{
    const uint64_t callResult191 = NiStream_GetObjectFromLinkID(kStream);
    const uint64_t value241 = *reinterpret_cast<const uint64_t*>(self + 0x40);
    if (!(value241 == callResult191)) {
        if (!(callResult191 == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(callResult191)->value);
        }
        *reinterpret_cast<uint64_t*>(self + 0x40) = callResult191;
        if (!(value241 == 0)) {
            const uint32_t atomicValue511 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value241)->value));
            if (!(atomicValue511 != 0)) {
                const uint64_t value571 = *reinterpret_cast<const uint64_t*>(value241);
                reinterpret_cast<DispatchInterface141ba6680_3c*>(value241)->Invoke();
            }
        }
    }
    const uint64_t callResult661 = NiStream_GetObjectFromLinkID(kStream);
    *reinterpret_cast<uint64_t*>(self + 0x38) = callResult661;
    return callResult661;
}

// @f4 0x141ba66e0  gamebryo/corelibs/nimain/NiTimeController.cpp:495
namespace ns_NiTimeController_RegisterStreamables {
// Registers a time controller with the stream: its base object, then the next controller in its chain.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiRTTI;
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiTriStrips;
class BSTriShape;
class BSDynamicTriShape;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class NiGeometry;
class NiTriBasedGeom;
class NiTriShape;
class NiParticles;
class NiParticleSystem;
class BSLines;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class NiCloningProcess;
class NiStream;

// Gamebryo's base object: its virtual slots 00-1F after CommonLibF4 NiObject.h and NiRefObject.h.
class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    virtual NiTriStrips* IsTriStrips();
    virtual BSTriShape* IsTriShape();
    virtual BSDynamicTriShape* IsDynamicTriShape();
    virtual BSSegmentedTriShape* IsSegmentedTriShape();
    virtual BSSubIndexTriShape* IsSubIndexTriShape();
    virtual NiGeometry* IsNiGeometry();
    virtual NiTriBasedGeom* IsNiTriBasedGeom();
    virtual NiTriShape* IsNiTriShape();
    virtual NiParticles* IsParticlesGeom();
    virtual NiParticleSystem* IsParticleSystem();
    virtual BSLines* IsLinesGeom();
    virtual NiLight* IsLight();
    virtual bhkNiCollisionObject* IsBhkNiCollisionObject();
    virtual bhkBlendCollisionObject* IsBhkBlendCollisionObject();
    virtual bhkRigidBody* IsBhkRigidBody() const;
    virtual bhkLimitedHingeConstraint* IsBhkLimitedHingeConstraint();
    virtual bhkNPCollisionObject* IsbhkNPCollisionObject();
    virtual NiObject* CreateClone(NiCloningProcess& cloneData);
    virtual void LoadBinary(NiStream& stream);
    virtual void LinkObject(NiStream& stream);
    virtual bool RegisterStreamables(NiStream& stream);
    virtual void SaveBinary(NiStream& stream);
    virtual bool IsEqual(NiObject* object);

    bool NiObject_RegisterStreamables(NiStream& stream);   // NiObject::RegisterStreamables, called directly

    unsigned char unknown008[0x8];
};

// src: RTTI (NiTimeController); next after CommonLibF4 NiTimeController.h.
class NiTimeController : public NiObject
{
public:
    bool NiTimeController_RegisterStreamables(NiStream& stream);

    unsigned char unknown010[0x30];
    NiTimeController* next;
};

bool NiTimeController::NiTimeController_RegisterStreamables(NiStream& kStream)
{
    if (!NiObject::NiObject_RegisterStreamables(kStream))
        return false;
    if (next)
        next->RegisterStreamables(kStream);
    return true;
}
}   // namespace ns_NiTimeController_RegisterStreamables

// @f4 0x141ba6730  gamebryo/corelibs/nimain/NiTimeController.cpp:510
namespace ns_NiTimeController_SaveBinary {
// NiTimeController // src: PDB 1.10.155
struct NiTimeController
{
    void* vtbl;                     // 0x0
    char pad0[8];                   // 0x8
    uint16_t m_uFlags;              // 0x10
    char pad1[2];                   // 0x12
    float m_fFrequency;             // 0x14
    float m_fPhase;                 // 0x18
    float m_fLoKeyTime;             // 0x1c
    float m_fHiKeyTime;             // 0x20
    char pad2[0x14];                // 0x24
    NiObjectNET* m_pkTarget;               // 0x38
    NiTimeController* m_spNext;     // 0x40
};

// NiBinaryStream // src: PDB 1.10.155
struct NiBinaryStream
{
    void* vtbl;                     // 0x0
    uint64_t m_uiAbsoluteCurrentPos; // 0x8
};

// NiStream // src: PDB 1.10.155
struct NiStream
{
    void* vtbl;                     // 0x0
    char pad[0x398];                // 0x8
    NiBinaryStream* m_pkOstr;       // 0x3a0
};

// NiObject::SaveBinary // src: PDB 1.10.155
void __fastcall NiObject_SaveBinary(NiTimeController* object, NiStream* stream);

// NiTimeController::SaveBinary // src: PDB 1.10.155
void __fastcall NiTimeController_SaveBinary(NiTimeController* thisObj, NiStream& kStream)
{
    NiObject_SaveBinary(thisObj, &kStream);

    NiTimeController* i = thisObj->m_spNext;
    while (i != nullptr)
    {
        if (((bool (*)(NiTimeController*))((void**)i->vtbl)[0x180 / 8])(i))
            break;
        i = i->m_spNext;
    }
    ((void (*)(NiStream*, void*))((void**)kStream.vtbl)[0x58 / 8])(&kStream, i);

    NiBinaryStream* m_pkOstr = kStream.m_pkOstr;
    m_pkOstr->m_uiAbsoluteCurrentPos += ((uint64_t (*)(NiBinaryStream*, const void*, uint32_t))((void**)m_pkOstr->vtbl)[0x30 / 8])(m_pkOstr, &thisObj->m_uFlags, 2u);
    m_pkOstr = kStream.m_pkOstr;
    m_pkOstr->m_uiAbsoluteCurrentPos += ((uint64_t (*)(NiBinaryStream*, const void*, uint32_t))((void**)m_pkOstr->vtbl)[0x30 / 8])(m_pkOstr, &thisObj->m_fFrequency, 4u);
    m_pkOstr = kStream.m_pkOstr;
    m_pkOstr->m_uiAbsoluteCurrentPos += ((uint64_t (*)(NiBinaryStream*, const void*, uint32_t))((void**)m_pkOstr->vtbl)[0x30 / 8])(m_pkOstr, &thisObj->m_fPhase, 4u);
    m_pkOstr = kStream.m_pkOstr;
    m_pkOstr->m_uiAbsoluteCurrentPos += ((uint64_t (*)(NiBinaryStream*, const void*, uint32_t))((void**)m_pkOstr->vtbl)[0x30 / 8])(m_pkOstr, &thisObj->m_fLoKeyTime, 4u);
    m_pkOstr = kStream.m_pkOstr;
    m_pkOstr->m_uiAbsoluteCurrentPos += ((uint64_t (*)(NiBinaryStream*, const void*, uint32_t))((void**)m_pkOstr->vtbl)[0x30 / 8])(m_pkOstr, &thisObj->m_fHiKeyTime, 4u);

    ((void (*)(NiStream*, void*))((void**)kStream.vtbl)[0x58 / 8])(&kStream, thisObj->m_pkTarget);
}
}   // namespace ns_NiTimeController_SaveBinary

// @f4 0x141ba68d0  gamebryo/corelibs/nimain/NiTimeController.cpp:39
namespace ns_NiTimeController_ctor {
struct NiTimeController;
void NiObject_ctor(void*);

extern const char NiTimeController_vftable;

struct NiTimeController {
    const void* vtable;
    uint8_t unk08[0x10 - 0x08];
    uint16_t m_uFlags;
    uint8_t unk12[0x14 - 0x12];
    uint8_t unk14[8];
    uint32_t m_fLoKeyTime;
    uint32_t m_fHiKeyTime;
    uint32_t m_fStartTime;
    uint32_t m_fLastTime;
    uint32_t m_fWeightedLastTime;
    uint32_t m_fScaledTime;
    uint64_t m_pkTarget;
    uint64_t m_spNext;
};

NiTimeController* NiTimeController_ctor(NiTimeController* controller)
{
    NiObject_ctor(controller);
    controller->vtable = &NiTimeController_vftable;
    controller->m_uFlags = 0;
    (&controller->m_fWeightedLastTime)[0] = 0;
    controller->m_pkTarget = 0;
    *(uint64_t*)&controller->unk14[0] = 0x3f800000;
    controller->m_fLoKeyTime = 0x7f7fffff;
    controller->m_fHiKeyTime = 0xff7fffff;
    controller->m_fStartTime = 0xff7fffff;
    controller->m_fLastTime = 0xff7fffff;
    (&controller->m_fScaledTime)[0] = 0xff7fffff;
    controller->m_spNext = 0;
    (&controller->m_uFlags)[0] = (uint16_t)((controller->m_uFlags & 0xff6c) | 0x4c);
    return controller;
}
}   // namespace ns_NiTimeController_ctor

// @f4 0x141ba6950  gamebryo/corelibs/nimain/NiTimeController.cpp:49
namespace ns_NiTimeController_dtor {
extern "C" void* NiTimeController_vftable;
extern "C" void* NiRefObject_vftable;
extern "C" long NiRefObject_ms_uiObjects;

struct NiTimeController {
    void* vtable;
    long m_uiRefCount;
    uint32_t pad0c;
};

struct NiTimeController_141ba6950 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    NiTimeController* ref;
};

extern "C" void NiTimeController_dtor(NiTimeController_141ba6950* self)
{
    self->vtable = &NiTimeController_vftable;
    NiTimeController* ref = self->ref;
    if (ref != nullptr) {
        if (_InterlockedDecrement(&ref->m_uiRefCount) == 0) {
            void** vtbl = reinterpret_cast<void**>(ref->vtable);
            reinterpret_cast<void(*)(NiTimeController*)>(vtbl[1])(ref);
        }
    }
    self->vtable = &NiRefObject_vftable;
    _InterlockedDecrement(&NiRefObject_ms_uiObjects);
}
}   // namespace ns_NiTimeController_dtor

// @f4 0x141ba69a0  gamebryo/corelibs/nimain/NiTimeController.cpp:64
namespace ns_NiTimeController_Start {
// Starts a time controller at a time: it becomes active with an invalid last time, and a controller that runs on its
// own start time (not the application's) takes the given time as its start.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; fields after CommonLibF4 NiTimeController.h and NiFlags.h, the flag
// bits as the NIF format names them (NifTools nif.xml, TimeControllerFlags).
template <class Integral, class Owner>
class NiTFlags
{
public:
    void Set(Integral bits) { flags |= bits; }
    void Clear(Integral bits) { flags &= ~bits; }
    bool Test(Integral bits) const { return (flags & bits) != 0; }

    Integral flags;
};

// src: RTTI (NiTimeController)
class NiTimeController
{
public:
    enum
    {
        kAppInit = 0x1,
        kActive = 0x8
    };

    virtual ~NiTimeController();
    void NiTimeController_Start(float time);   // NiTimeController::Start (src: CommonLibF4 NiTimeController.h, slot 0x28)

    unsigned char unknown008[0x8];
    NiTFlags<uint16_t, NiTimeController> flags;
    unsigned char unknown012[0x12];
    float startTime;
    float lastTime;
};

void NiTimeController::NiTimeController_Start(float fTime)
{
    flags.Set(kActive);
    lastTime = -FLT_MAX;
    if (flags.Test(kAppInit))
        startTime = fTime;
}
}   // namespace ns_NiTimeController_Start

// @f4 0x141ba69c0  gamebryo/corelibs/nimain/NiTimeController.cpp:74
namespace ns_NiTimeController_Stop {
// Stops a time controller: its last time becomes invalid and it is no longer active; a controller that runs on its
// own start time (not the application's) loses that start time too.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; fields after CommonLibF4 NiTimeController.h and NiFlags.h, the flag
// bits as the NIF format names them (NifTools nif.xml, TimeControllerFlags).
template <class Integral, class Owner>
class NiTFlags
{
public:
    void Set(Integral bits) { flags |= bits; }
    void Clear(Integral bits) { flags &= ~bits; }
    bool Test(Integral bits) const { return (flags & bits) != 0; }

    Integral flags;
};

// src: RTTI (NiTimeController)
class NiTimeController
{
public:
    enum
    {
        kAppInit = 0x1,
        kActive = 0x8
    };

    virtual ~NiTimeController();
    void NiTimeController_Stop();   // NiTimeController::Stop (src: CommonLibF4 NiTimeController.h, slot 0x29)

    unsigned char unknown008[0x8];
    NiTFlags<uint16_t, NiTimeController> flags;
    unsigned char unknown012[0x12];
    float startTime;
    float lastTime;
};

void NiTimeController::NiTimeController_Stop()
{
    flags.Clear(kActive);
    lastTime = -FLT_MAX;
    if (flags.Test(kAppInit))
        startTime = -FLT_MAX;
}
}   // namespace ns_NiTimeController_Stop

// @f4 0x141ba69f0  gamebryo/corelibs/nimain/NiTimeController.cpp:377
namespace ns_NiTimeController_SetTarget {
struct NiTimeController;
struct Object3;
struct Object4;

struct NiTimeController
{
    virtual void vf0();
    virtual void DeleteThis();
    int m_uiRefCount; // +0x8
    uint8_t padc[0x2c];
    NiObjectNET* m_pkTarget; // +0x38
};


struct Object3
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

struct Object4
{
    uint8_t pad0[0x40];
    void* m40; // +0x40
};


void NiObjectNET_PrependController(void*, void*);
void NiObjectNET_RemoveController(void*, void*);

void NiTimeController_SetTarget(NiTimeController* apArg1, Object3* pkTarget)
{
    void* value;
    Object4* cur;
    if (apArg1->m_pkTarget != (void*)pkTarget)
    {
        _InterlockedIncrement((long*)&apArg1->m_uiRefCount);
        if (apArg1->m_pkTarget != 0 && apArg1->m_pkTarget->m_spControllers != 0)
        {
            NiObjectNET_RemoveController(apArg1->m_pkTarget, apArg1);
        }
        apArg1->m_pkTarget = (NiObjectNET*)pkTarget;
        if (pkTarget != 0)
        {
            value = pkTarget->m18;
            cur = (Object4*)value;
            while (cur != 0)
            {
                if (cur == (void*)apArg1)
                {
                    goto L_5d;
                }
                cur = (Object4*)cur->m40;
            }
            NiObjectNET_PrependController(pkTarget, apArg1);
        }
        L_5d: ;
        long count0 = _InterlockedDecrement((long*)&apArg1->m_uiRefCount);
        if (count0 == 0)
        {
            apArg1->DeleteThis();
        }
    }
}
}   // namespace ns_NiTimeController_SetTarget

// @f4 0x141ba6a70  gamebryo/corelibs/nimain/NiTimeController.cpp:283
namespace ns_NiTimeController_StartAnimations_float {
extern const float real_ff7fffff;struct NiTimeController{virtual void v0();virtual void DeleteThis();virtual void GetRTTI();virtual void v3();virtual void v4();virtual void IsSwitchNode();virtual void IsFadeNode();virtual void IsMultiBoundNode();virtual void IsGeometry();virtual void IsTriStrips();virtual void IsTriShape();virtual void IsDynamicTriShape();virtual void IsSegmentedTriShape();virtual void IsSubIndexTriShape();virtual void IsNiGeometry();virtual void IsNiTriBasedGeom();virtual void IsNiTriShape();virtual void IsParticlesGeom();virtual void IsParticleSystem();virtual void IsLinesGeom();virtual void IsLight();virtual void IsBhkNiCollisionObject();virtual void IsBhkBlendCollisionObject();virtual void IsBhkRigidBody();virtual void IsBhkLimitedHingeConstraint();virtual void IsbhkNPCollisionObject();virtual void CreateClone();virtual void LoadBinary();virtual void LinkObject();virtual void RegisterStreamables();virtual void SaveBinary();virtual void IsEqual();virtual void ProcessClone();virtual void PostLinkObject();virtual void StreamCanSkip();virtual void GetStreamableRTTI();virtual void GetBlockAllocationSize();virtual void GetGroup();virtual void SetGroup();virtual void IsNiControllerManager();virtual void Update(float);void* p8;void* p10;void* p18;void* p20;void* p28;void* p30;void* p38;NiTimeController* next;};struct Object;struct PairNode;struct Object{virtual void v0();virtual void DeleteThis();virtual void GetRTTI();virtual void v3();virtual Object* GetNode();virtual void IsSwitchNode();virtual void IsFadeNode();virtual void IsMultiBoundNode();virtual PairNode* GetPair();void* p8;void* p10;NiTimeController* controller;void* p20;void* p28;void* p30;void* p38;void* p40;void* p48;void* p50;void* p58;void* p60;void* p68;void* p70;void* p78;void* p80;void* p88;void* p90;void* p98;void* pa0;void* pa8;void* pb0;void* pb8;void* pc0;void* pc8;void* pd0;void* pd8;void* pe0;void* pe8;void* pf0;void* pf8;void* p100;void* p108;void* p110;void* p118;void* p120;Object** children;unsigned short capacity,end,count,grow;void NiTimeController_StartAnimations_float(float time);};struct PairNode{void* p0;void* p8;void* p10;void* p18;void* p20;void* p28;void* p30;void* p38;void* p40;void* p48;void* p50;void* p58;void* p60;void* p68;void* p70;void* p78;void* p80;void* p88;void* p90;void* p98;void* pa0;void* pa8;void* pb0;void* pb8;void* pc0;void* pc8;void* pd0;void* pd8;void* pe0;void* pe8;void* pf0;void* pf8;void* p100;void* p108;void* p110;void* p118;void* p120;void* p128;Object* first;Object* second;};void Object::NiTimeController_StartAnimations_float(float fTime){NiTimeController* c=controller;while(c){c->Update(fTime);c=c->next;}PairNode* p=GetPair();if(p){if(p->second&&p->second->controller)p->second->NiTimeController_StartAnimations_float(fTime);if(p->first&&p->first->controller)p->first->NiTimeController_StartAnimations_float(fTime);}if(GetNode()){for(unsigned i=0;i<end;++i){Object* child=children[i];if(child)child->NiTimeController_StartAnimations_float(fTime);}}}
}   // namespace ns_NiTimeController_StartAnimations_float

// @f4 0x141ba6b50  gamebryo/corelibs/nimain/NiTimeController.cpp:239
namespace ns_NiTimeController_StartAnimations {
extern const float real_ff7fffff;struct NiTimeController{virtual void v0();virtual void DeleteThis();virtual void GetRTTI();virtual void v3();virtual void v4();virtual void IsSwitchNode();virtual void IsFadeNode();virtual void IsMultiBoundNode();virtual void IsGeometry();virtual void IsTriStrips();virtual void IsTriShape();virtual void IsDynamicTriShape();virtual void IsSegmentedTriShape();virtual void IsSubIndexTriShape();virtual void IsNiGeometry();virtual void IsNiTriBasedGeom();virtual void IsNiTriShape();virtual void IsParticlesGeom();virtual void IsParticleSystem();virtual void IsLinesGeom();virtual void IsLight();virtual void IsBhkNiCollisionObject();virtual void IsBhkBlendCollisionObject();virtual void IsBhkRigidBody();virtual void IsBhkLimitedHingeConstraint();virtual void IsbhkNPCollisionObject();virtual void CreateClone();virtual void LoadBinary();virtual void LinkObject();virtual void RegisterStreamables();virtual void SaveBinary();virtual void IsEqual();virtual void ProcessClone();virtual void PostLinkObject();virtual void StreamCanSkip();virtual void GetStreamableRTTI();virtual void GetBlockAllocationSize();virtual void GetGroup();virtual void SetGroup();virtual void IsNiControllerManager();virtual void Update(float);void* p8;void* p10;void* p18;void* p20;void* p28;void* p30;void* p38;NiTimeController* next;};struct Object;struct PairNode;struct Object{virtual void v0();virtual void DeleteThis();virtual void GetRTTI();virtual void v3();virtual Object* GetNode();virtual void IsSwitchNode();virtual void IsFadeNode();virtual void IsMultiBoundNode();virtual PairNode* GetPair();void* p8;void* p10;NiTimeController* controller;void* p20;void* p28;void* p30;void* p38;void* p40;void* p48;void* p50;void* p58;void* p60;void* p68;void* p70;void* p78;void* p80;void* p88;void* p90;void* p98;void* pa0;void* pa8;void* pb0;void* pb8;void* pc0;void* pc8;void* pd0;void* pd8;void* pe0;void* pe8;void* pf0;void* pf8;void* p100;void* p108;void* p110;void* p118;void* p120;Object** children;unsigned short capacity,end,count,grow;void NiTimeController_StartAnimations();};struct PairNode{void* p0;void* p8;void* p10;void* p18;void* p20;void* p28;void* p30;void* p38;void* p40;void* p48;void* p50;void* p58;void* p60;void* p68;void* p70;void* p78;void* p80;void* p88;void* p90;void* p98;void* pa0;void* pa8;void* pb0;void* pb8;void* pc0;void* pc8;void* pd0;void* pd8;void* pe0;void* pe8;void* pf0;void* pf8;void* p100;void* p108;void* p110;void* p118;void* p120;void* p128;Object* first;Object* second;};void Object::NiTimeController_StartAnimations(){NiTimeController* c=controller;while(c){c->Update(-FLT_MAX);c=c->next;}PairNode* p=GetPair();if(p){if(p->second&&p->second->controller)p->second->NiTimeController_StartAnimations();if(p->first&&p->first->controller)p->first->NiTimeController_StartAnimations();}if(GetNode()){for(unsigned i=0;i<end;++i){Object* child=children[i];if(child)child->NiTimeController_StartAnimations();}}}
}   // namespace ns_NiTimeController_StartAnimations

// @f4 0x141ba6c40  gamebryo/corelibs/nimain/NiTimeController.cpp:330
struct Node_141ba6c40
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
    virtual void unk140();
    virtual void unk148();
    uint8_t unk08data[0x38];
    Node_141ba6c40* next;
};

struct SubObject_141ba6c40
{
    uint8_t unk00[0x18];
    uint64_t unk18;
};

struct Result_141ba6c40
{
    uint8_t unk00[0x130];
    SubObject_141ba6c40* sub130;
    SubObject_141ba6c40* sub138;
};

struct Self_141ba6c40
{
    virtual void* unk00();
    virtual void* unk08();
    virtual void* unk10();
    virtual void* unk18();
    virtual void* unk20();
    virtual void* unk28();
    virtual void* unk30();
    virtual void* unk38();
    virtual Result_141ba6c40* unk40();
    uint8_t unk08data[0x10];
    Node_141ba6c40* chain;
    uint8_t unk20data[0x108];
    void** children;
    uint8_t unk130[2];
    uint16_t childCount;
};

extern void NiTimeController_StopAnimations_notify130(SubObject_141ba6c40* object);
extern void NiTimeController_StopAnimations_notify138(SubObject_141ba6c40* object);
extern void NiTimeController_StopAnimations_notifyChild(void* object);

void NiTimeController_StopAnimations(Self_141ba6c40* self)
{
    Node_141ba6c40* node = self->chain;
    while (node != 0) {
        node->unk148();
        node = node->next;
    }

    Result_141ba6c40* result = self->unk40();
    if (result != 0) {
        SubObject_141ba6c40* first = result->sub138;
        if (first != 0 && first->unk18 != 0)
            NiTimeController_StopAnimations_notify138(first);
        SubObject_141ba6c40* second = result->sub130;
        if (second != 0 && second->unk18 != 0)
            NiTimeController_StopAnimations_notify130(second);
    }

    if (self->unk20() != 0) {
        for (uint32_t i = 0; i < self->childCount; ++i) {
            void* child = self->children[i];
            if (child != 0)
                NiTimeController_StopAnimations_notifyChild(child);
        }
    }
}

// @f4 0x141ba6d10  gamebryo/corelibs/nimain/NiTimeController.cpp:53
struct Node {
    uint32_t NiTimeController_ItemsInList();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    Node* next;
};

// Counts the nodes of the chain that starts at this node.
uint32_t Node::NiTimeController_ItemsInList()
{
    uint32_t count = 0;
    for (Node* node = this; node; node = node->next) {
        ++count;
    }
    return count;
}

// @f4 0x141ba6f60  gamebryo/corelibs/nimain/NiTimeController.cpp:418
class BSAttachRefController;

void NiTimeController_OnPreDisplay(BSAttachRefController*)
{
}

// @f4 0x141ba6f70  gamebryo/corelibs/nimain/NiTimeController.cpp:456
namespace ns_NiTimeController_ProcessClone {
// Finishes cloning a time controller: its base object's part, then the next controller in its chain.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiRTTI;
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiTriStrips;
class BSTriShape;
class BSDynamicTriShape;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class NiGeometry;
class NiTriBasedGeom;
class NiTriShape;
class NiParticles;
class NiParticleSystem;
class BSLines;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class NiCloningProcess;
class NiStream;

// Gamebryo's base object: its virtual slots 00-20 after CommonLibF4 NiObject.h and NiRefObject.h.
class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    virtual NiTriStrips* IsTriStrips();
    virtual BSTriShape* IsTriShape();
    virtual BSDynamicTriShape* IsDynamicTriShape();
    virtual BSSegmentedTriShape* IsSegmentedTriShape();
    virtual BSSubIndexTriShape* IsSubIndexTriShape();
    virtual NiGeometry* IsNiGeometry();
    virtual NiTriBasedGeom* IsNiTriBasedGeom();
    virtual NiTriShape* IsNiTriShape();
    virtual NiParticles* IsParticlesGeom();
    virtual NiParticleSystem* IsParticleSystem();
    virtual BSLines* IsLinesGeom();
    virtual NiLight* IsLight();
    virtual bhkNiCollisionObject* IsBhkNiCollisionObject();
    virtual bhkBlendCollisionObject* IsBhkBlendCollisionObject();
    virtual bhkRigidBody* IsBhkRigidBody() const;
    virtual bhkLimitedHingeConstraint* IsBhkLimitedHingeConstraint();
    virtual bhkNPCollisionObject* IsbhkNPCollisionObject();
    virtual NiObject* CreateClone(NiCloningProcess& cloneData);
    virtual void LoadBinary(NiStream& stream);
    virtual void LinkObject(NiStream& stream);
    virtual bool RegisterStreamables(NiStream& stream);
    virtual void SaveBinary(NiStream& stream);
    virtual bool IsEqual(NiObject* object);
    virtual void ProcessClone(NiCloningProcess& cloning);

    void NiObject_ProcessClone(NiCloningProcess& cloning);   // NiObject::ProcessClone, the base class's own

    unsigned char unknown008[0x8];
};


class NiTimeController;

// src: RTTI (NiTimeController); the field as the NIF format names it (NifTools nif.xml).
class NiTimeController : public NiObject
{
public:
    void NiTimeController_ProcessClone(NiCloningProcess& cloning);

    unsigned char unknown010[0x30];
    NiTimeController* nextController;
};

void NiTimeController::NiTimeController_ProcessClone(NiCloningProcess& kCloning)
{
    NiObject::NiObject_ProcessClone(kCloning);
    if (nextController)
        nextController->ProcessClone(kCloning);
}
}   // namespace ns_NiTimeController_ProcessClone

// @f4 0x141ba6fb0  gamebryo/corelibs/nisystem/nibinaryloadsave.h:36
namespace ns_NiBinaryStreamLoad_NiTFlags_unsigned_short_NiTimeController {
struct NiBinaryStream
{
	virtual void F0();
	virtual void F1();
	virtual void Seek();
	virtual void GetPosition();
	virtual void GetBufferInfo();
	virtual __int64 Op(void* apBuffer, unsigned __int64 auiSize);
	__int64 m_uiAbsoluteCurrentPos;
};

void NiBinaryStreamLoad_NiTFlags_unsigned_short_NiTimeController(NiBinaryStream* is, void* apValue, unsigned int auiNumEls)
{
	is->m_uiAbsoluteCurrentPos += is->Op(apValue, static_cast<unsigned __int64>(auiNumEls) * 2);
}
}   // namespace ns_NiBinaryStreamLoad_NiTFlags_unsigned_short_NiTimeController

// @f4 0x141ba6fd0  gamebryo/corelibs/nisystem/nibinaryloadsave.h:92
namespace ns_NiBinaryStreamSave_NiTFlags_unsigned_short_NiTimeController {
struct Stream;

struct StreamDispatch
{
    void (*operations[6])();
    size_t (*Transfer)(Stream* stream, wchar_t* buffer, size_t byteCount);
};

struct Stream
{
    const StreamDispatch* dispatch;
    uint64_t position;

    void NiBinaryStreamSave_NiTFlags_unsigned_short_NiTimeController(wchar_t* buffer, uint32_t characterCount);
};

void Stream::NiBinaryStreamSave_NiTFlags_unsigned_short_NiTimeController(wchar_t* pValue, uint32_t uiNumEls)
{
    const uint32_t byteCount = uiNumEls * sizeof(wchar_t);
    position += dispatch->Transfer(this, pValue, byteCount);
}
}   // namespace ns_NiBinaryStreamSave_NiTFlags_unsigned_short_NiTimeController

// @f4 0x141ba6ff0  gamebryo/corelibs/nimain/NiStream.inl:22
namespace ns_NiStreamLoadBinary_NiTFlags_unsigned_short_NiTimeController {
// A byte stream.  src: reasoned name
struct NiBinaryStream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x28
    uint64_t m_uiAbsoluteCurrentPos;
};

// The reader's stream sits at +0x398.  src: reasoned name
struct Reader {
    char unknown000[0x398];
    NiBinaryStream* stream;

    void NiStreamLoadBinary_NiTFlags_unsigned_short_NiTimeController(void* buffer);
};

// Reads 2 bytes and moves the stream on by what was read.
void Reader::NiStreamLoadBinary_NiTFlags_unsigned_short_NiTimeController(void* value)
{
    NiBinaryStream* s = stream;
    s->m_uiAbsoluteCurrentPos += s->Read(value, 2);
}
}   // namespace ns_NiStreamLoadBinary_NiTFlags_unsigned_short_NiTimeController

// @f4 0x141ba7020  gamebryo/corelibs/nimain/NiStream.inl:48
namespace ns_NiStreamSaveBinary_NiTFlags_unsigned_short_NiTimeController {
// A byte stream.  src: reasoned name
struct NiBinaryStream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual void DoRead();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x30
    uint64_t m_uiAbsoluteCurrentPos;
};

// The reader's stream sits at +0x3a0.  src: reasoned name
struct Reader {
    char unknown000[0x3a0];
    NiBinaryStream* stream;

    void NiStreamSaveBinary_NiTFlags_unsigned_short_NiTimeController(void* buffer);
};

// Reads 2 bytes and moves the stream on by what was read.
void Reader::NiStreamSaveBinary_NiTFlags_unsigned_short_NiTimeController(void* value)
{
    NiBinaryStream* s = stream;
    s->m_uiAbsoluteCurrentPos += s->Read(value, 2);
}
}   // namespace ns_NiStreamSaveBinary_NiTFlags_unsigned_short_NiTimeController

// @f4 0x141ba7080
namespace ns_NiTimeController_scalar_deleting_dtor {
extern "C" void* NiTimeController_vftable;
extern "C" void* NiRefObject_vftable;
extern "C" volatile long NiRefObject_ms_uiObjects;
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);

typedef void (*FUN_VTABLE_DTOR_141ba7080)(void*);

struct NiTimeController {
    void** vtable;
    volatile long refCount;
};

struct NiTimeController_141ba7080 {
    void** vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    NiTimeController* ref40;
};

extern "C" void* NiTimeController_scalar_deleting_dtor(NiTimeController_141ba7080* self, uint32_t flags)
{
    self->vtable = &NiTimeController_vftable;
    NiTimeController* ref = self->ref40;
    if (ref != nullptr) {
        if (_InterlockedDecrement(&ref->refCount) == 0) {
            FUN_VTABLE_DTOR_141ba7080 dtor =
                reinterpret_cast<FUN_VTABLE_DTOR_141ba7080>(ref->vtable[1]);
            dtor(ref);
        }
    }
    self->vtable = &NiRefObject_vftable;
    _InterlockedDecrement(&NiRefObject_ms_uiObjects);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_NiTimeController_scalar_deleting_dtor

// @f4 0x141ba7160  gamebryo/corelibs/nimain/NiTimeController.h:44
namespace ns_NiTimeController_GetRTTI {
extern const NiRTTI NiTimeController_ms_RTTI;

class NiTimeController {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiTimeController::GetRTTI() const
{
    return &NiTimeController_ms_RTTI;
}
}   // namespace ns_NiTimeController_GetRTTI

// @f4 0x141ba7170  gamebryo/corelibs/nimain/win32/NiMath.inl:80
void fmodf_2();

void NiFmod(void)
{
    fmodf_2();
    return;
}

// @f4 0x141ba7180  gamebryo/corelibs/nimain/NiTimeController.inl:29
// src: reasoned layout: 16-bit flags at +0x10
struct Object_141ba7180 {
    char unk00[0x10];
    unsigned short flags;  // 10
};

// src: reasoned; stores the two-bit value in bits 1-2 of the flags. Name unknown.
void NiTimeController_SetCycleType(Object_141ba7180* object, unsigned short value)
{
    object->flags &= 0xfff9;
    object->flags |= value << 1;
}

// @f4 0x141ba71a0  gamebryo/corelibs/nimain/NiTimeController.inl:196
// NiTimeController_SetForceUpdate: sets or clears flag 0x80 of the 16-bit flags at +0x10.
// src: reasoned (name unknown)
struct Object_141ba71a0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint16_t flags;  // 10

    void NiTimeController_SetForceUpdate(bool a_set);
};

void Object_141ba71a0::NiTimeController_SetForceUpdate(bool a_set)
{
    if (a_set) {
        flags |= 0x80;
    } else {
        flags &= ~0x80;
    }
}

// @f4 0x141ba71c0  gamebryo/corelibs/nimain/NiTimeController.inl:39
// An object with 16-bit flags at +0x10.  src: reasoned name
struct Flags {
    char unknown000[0x10];
    uint16_t bits;

    void NiTimeController_SetPlayBackwards(bool on);
};

// Turns flag 0x10 on or off.
void Flags::NiTimeController_SetPlayBackwards(bool on)
{
    if (on)
        bits |= 0x10;
    else
        bits &= ~0x10;
}

// @f4 0x142aeed40  gamebryo/corelibs/nimain/NiTimeController.cpp:25
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiTimeController_ms_RTTI;
extern TypeInfo NiObject_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiTimeController type by name.  src: STRING "NiTimeController"
void init_NiTimeController_ms_RTTI()
{
    NiRTTI_ctor(&NiTimeController_ms_RTTI, "NiTimeController", &NiObject_ms_RTTI);
}
