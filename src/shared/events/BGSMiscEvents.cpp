// Functions of shared/events/BGSMiscEvents in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "TESObjectREFR.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <cstdint>
#include <string.h>
#include <stdint.h>
#include <intrin.h>
#include "shared/ManagedObject.h"
#include "shared/OwnerStandIn.h"
#include "shared/HandleManager.h"
#include "fields/BGSChangeLocationEvent.h"
#include "fields/TESObjectREFR.h"
#include "types/BGSLocation.h"
#include "types/BGSKeyword.h"
#include "TESForm.h"
#include "shared/TESObjectWEAP.h"

// @f4 0x1407e71d0  shared/events/BGSMiscEvents.cpp:24
namespace ns_BGSChangeLocationEvent_ctor {
// permuter: matched under flags: /O2 /GS- /MD /GR /fp:fast

extern uint32_t BSUntypedPointerHandle_21_5_hNull;
extern void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(uint64_t);

uint32_t * BGSChangeLocationEvent_ctor(uint32_t * __restrict self,int64_t apActor,uint64_t apOldLocation,uint64_t apNewLocation)
{
  uint32_t handleStorage [2];

  *self = 0;
  if ((apActor == 0) || ((((fields::TESObjectREFR *)apActor)->m_uiRefCount & 0x3ff) != 0)) {
    BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle((uint64_t)(handleStorage));
  } else {
    handleStorage[0] = BSUntypedPointerHandle_21_5_hNull;
  }
  *self = handleStorage[0];
  *(uint64_t *)&((fields::BGSChangeLocationEvent *)self)->pOldLocation = apOldLocation;
  *(uint64_t *)(&self[4]) = apNewLocation;
  return (uint32_t *)((uint64_t)self);
}
}   // namespace ns_BGSChangeLocationEvent_ctor

// @f4 0x1407e7240  shared/events/BGSMiscEvents.cpp:39
void* BGSClearLocationEvent_ctor(void** self, void* value) { *self = value; return self; }

// @f4 0x1407e7250  shared/events/BGSMiscEvents.cpp:55
namespace ns_BGSScriptEvent_ctor {
struct Reference;


extern uint32_t BSUntypedPointerHandle_21_5_hNull;
void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(uint32_t*,Reference*);

struct BGSScriptEvent
{
    void* pKeyword;
    void* pLocation;
    uint32_t hRef1;
    uint32_t hRef2;
    uint32_t uiValue1;
    uint32_t uiValue2;
};

BGSScriptEvent* BGSScriptEvent_ctor(BGSScriptEvent* out, BGSKeyword* apKeyword,
                                    BGSLocation* apLocation, TESObjectREFR* apRef1,
                                    TESObjectREFR* secondReference,
                                    uint32_t auiValue1, uint32_t auiValue2)
{
    out->hRef1 = 0;
    out->hRef2 = 0;
    (&out->pKeyword)[0] = apKeyword;
    out->pLocation = apLocation;

    uint32_t handle;
    if (apRef1 && (apRef1->m_uiRefCount & 0x3ff) == 0)
        handle = BSUntypedPointerHandle_21_5_hNull;
    else
    {
        uint32_t resolved;
        BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&resolved, (Reference*)apRef1);
        handle = resolved;
    }
    out->hRef1 = handle;

    if (secondReference && (secondReference->m_uiRefCount & 0x3ff) == 0)
        handle = BSUntypedPointerHandle_21_5_hNull;
    else
    {
        uint32_t resolved;
        BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&resolved, (Reference*)secondReference);
        handle = resolved;
    }
    out->hRef2 = handle;
    out->uiValue1 = auiValue1;
    out->uiValue2 = auiValue2;
    return out;
}
}   // namespace ns_BGSScriptEvent_ctor

// @f4 0x1407e72e0  shared/events/BGSMiscEvents.cpp:72
namespace ns_BGSDialogueEvent_ctor {
// Not a PairOfUInt32: the PDB (PC_PDB_2019) shows BGSDialogueEvent here. A plain pair until the real type is written.
struct PairOfUInt32 {
    uint32_t first;
    uint32_t second;
};

// BGSDialogueEvent_ctor: initialise a descriptor that carries a pointer and a pair of
// thread-owner/count values.  A source that has no index yet is resolved through
// the engine helper; otherwise the global default value is used.
extern uint32_t BSUntypedPointerHandle_21_5_hNull;


void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(uint32_t* out, TESObjectREFR* source);

struct BGSDialogueEvent {
    void*       pLocation;   // +0x00
    PairOfUInt32  hActor1;      // +0x08
};

BGSDialogueEvent* BGSDialogueEvent_ctor(BGSDialogueEvent* self, BGSLocation* apLocation, TESObjectREFR* apRef1, TESObjectREFR* apRef2)
{
    memset(&self->hActor1, 0, sizeof(PairOfUInt32));
    self->pLocation = apLocation;

    uint32_t firstId;
    if (apRef1 && !(apRef1->m_uiRefCount & 0x3ff))
        firstId = BSUntypedPointerHandle_21_5_hNull;
    else {
        uint32_t resolved;
        BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&resolved, apRef1);
        firstId = resolved;
    }
    self->hActor1.first = firstId;

    uint32_t secondId;
    if (apRef2 && !(apRef2->m_uiRefCount & 0x3ff))
        secondId = BSUntypedPointerHandle_21_5_hNull;
    else {
        uint32_t resolved;
        BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&resolved, apRef2);
        secondId = resolved;
    }
    self->hActor1.second = secondId;

    return self;
}
}   // namespace ns_BGSDialogueEvent_ctor

// @f4 0x1407e7380  shared/events/BGSMiscEvents.cpp:87
namespace ns_BGSHelloEvent_ctor {

template <int N, int M>
class BSUntypedPointerHandle
{
public:
    unsigned int m_handle;                  // +0x00
};

template <class T, class Handle>
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() { m_handle = 0; }
    BSPointerHandle(const BSPointerHandle& rhs) : Handle(rhs) {}
};

template <class T, class HandleManagerType>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > CreateHandle(T* apRef);
};

extern "C" unsigned int BSUntypedPointerHandle_21_5_hNull;

class BGSHelloEvent
{
public:
    BGSHelloEvent(BGSLocation* apLocation, TESObjectREFR* apRef1, TESObjectREFR* apRef2);

    BGSLocation* pLocation;                 // +0x00
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hActor1; // +0x08
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hActor2; // +0x0c
};

// src: PC_PDB_2019 0x1407e7380
BGSHelloEvent::BGSHelloEvent(BGSLocation* apLocation, TESObjectREFR* apRef1, TESObjectREFR* apRef2)
    : hActor1()
    , hActor2()
{
    pLocation = apLocation;

    unsigned int h1;
    if (apRef1 && (apRef1->m_uiRefCount & 0x3FF) == 0)
        h1 = BSUntypedPointerHandle_21_5_hNull;
    else
    {
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > created =
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(apRef1);
        h1 = created.m_handle;
    }
    hActor1.m_handle = h1;

    unsigned int h2;
    if (apRef2 && (apRef2->m_uiRefCount & 0x3FF) == 0)
        h2 = BSUntypedPointerHandle_21_5_hNull;
    else
    {
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > created =
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(apRef2);
        h2 = created.m_handle;
    }
    hActor2.m_handle = h2;
}
}   // namespace ns_BGSHelloEvent_ctor

// @f4 0x1407e7420  shared/events/BGSMiscEvents.cpp:102
namespace ns_BGSFavorEvent_ctor {
// A reference whose low ten count bits say how many holders it has.
struct CountedReference {
    uint32_t GetRefCount() const throw() { return countAndFlags & 0x3FF; }

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t countAndFlags;
};

// A handle to a reference; zero-initialised until one is assigned.
struct ReferenceHandle {
    ReferenceHandle() throw() : value(0) {}

    uint32_t value;
};

ReferenceHandle BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(CountedReference* reference) throw();

// The handle that refers to nothing.
extern ReferenceHandle BSUntypedPointerHandle_21_5_hNull;

// The handle for a reference: nothing for one that no longer has holders, otherwise the one the engine makes.
inline ReferenceHandle GetHandle(CountedReference* reference) throw()
{
    if (reference && reference->GetRefCount() == 0) {
        return BSUntypedPointerHandle_21_5_hNull;
    }
    return BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(reference);
}

// An object together with a handle to a reference.
struct ObjectAndReference {
    ObjectAndReference(void* object, CountedReference* reference) throw();

    void* object;
    ReferenceHandle handle;
};

ObjectAndReference::ObjectAndReference(void* apLocation, CountedReference* apRef1) throw()
{
    this->object = apLocation;
    handle = GetHandle(apRef1);
}
}   // namespace ns_BGSFavorEvent_ctor

// @f4 0x1407e7480  shared/events/BGSMiscEvents.cpp:119
namespace ns_BGSAddToPlayerInventoryEvent_ctor {
class TESForm
{
public:
    uint8_t unk00[0x28];
    uint32_t iFormFlags;  // 0x28
};

class TESObjectREFR : public TESForm
{
};


enum AQUIRE_TYPE
{
    AQUIRE_TYPE_NONE = 0
};

class ObjectHandle
{
public:
    ObjectHandle() : iBits(0) {}
    ObjectHandle(const ObjectHandle& aRhs) : iBits(aRhs.iBits) {}
    ObjectHandle& operator=(const ObjectHandle& aRhs)
    {
        iBits = aRhs.iBits;
        return *this;
    }

    uint32_t iBits;
};

extern ObjectHandle BSUntypedPointerHandle_21_5_hNull;  // the invalid (null) handle

ObjectHandle BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(TESObjectREFR* apObject);  // CreateHandle

// Objects with no reference handle bits get the null handle without asking the manager.
inline ObjectHandle GetObjectHandle(TESObjectREFR* apObject)
{
    if (apObject && !(apObject->iFormFlags & 0x3ff))
        return BSUntypedPointerHandle_21_5_hNull;
    return BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(apObject);
}

class BGSAddToPlayerInventoryEvent
{
public:
    BGSAddToPlayerInventoryEvent(TESObjectREFR* apOwner, BGSLocation* apLocation, TESObjectREFR* apContainer,
                                 TESForm* apBaseObject, AQUIRE_TYPE aeAquireType, unsigned int auiVal);

    ObjectHandle hOwnerRef;      // 0x00
    ObjectHandle hContainerRef;  // 0x04
    BGSLocation* pLocation;      // 0x08
    TESForm* pItemBase;          // 0x10
    AQUIRE_TYPE eAquiretype;     // 0x18
    unsigned int uiItemValue;    // 0x1C
};

// src: PC_PDB_2019 0x1407e7480
BGSAddToPlayerInventoryEvent::BGSAddToPlayerInventoryEvent(TESObjectREFR* apOwner, BGSLocation* apLocation,
                                                           TESObjectREFR* apContainer, TESForm* apBaseObject,
                                                           AQUIRE_TYPE aeAquireType, unsigned int auiVal)
    : pLocation(apLocation)
{
    hOwnerRef = GetObjectHandle(apOwner);
    hContainerRef = GetObjectHandle(apContainer);
    pItemBase = apBaseObject;
    eAquiretype = aeAquireType;
    uiItemValue = auiVal;
}
}   // namespace ns_BGSAddToPlayerInventoryEvent_ctor

// @f4 0x1407e7520  shared/events/BGSMiscEvents.cpp:140
namespace ns_BGSRemoveFromPlayerEvent_ctor {
struct Reference;


extern uint32_t BSUntypedPointerHandle_21_5_hNull;
void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(uint32_t*,Reference*);


struct BGSRemoveFromPlayerEvent
{
    uint32_t hOwnerRef;
    uint32_t hItemRef;
    void* pLocation;
    uint64_t pItemBase;
    uint32_t eRemovetype;
    uint32_t uiItemValue;
};

BGSRemoveFromPlayerEvent* BGSRemoveFromPlayerEvent_ctor(BGSRemoveFromPlayerEvent* out,
                                      TESObjectREFR* apOwner,
                                      TESObjectREFR* apItemRef,
                                      BGSLocation* apLocation,
                                      uint64_t apBaseObject,
                                      uint32_t aeRemoveType,
                                      uint32_t auiVal)
{
    out->hOwnerRef = 0;
    out->hItemRef = 0;
    (&out->pLocation)[0] = apLocation;

    uint32_t handle;
    if (apOwner && (apOwner->m_uiRefCount & 0x3ff) == 0)
        handle = BSUntypedPointerHandle_21_5_hNull;
    else
    {
        uint32_t resolved;
        BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&resolved, (Reference*)apOwner);
        handle = resolved;
    }
    out->hOwnerRef = handle;

    if (apItemRef && (apItemRef->m_uiRefCount & 0x3ff) == 0)
        handle = BSUntypedPointerHandle_21_5_hNull;
    else
    {
        uint32_t resolved;
        BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&resolved, (Reference*)apItemRef);
        handle = resolved;
    }
    out->hItemRef = handle;

    out->pItemBase = apBaseObject;
    out->eRemovetype = aeRemoveType;
    out->uiItemValue = auiVal;

    return out;
}
}   // namespace ns_BGSRemoveFromPlayerEvent_ctor

// @f4 0x1407e75c0  shared/events/BGSMiscEvents.cpp:157
namespace ns_BGSCraftItemEvent_ctor {

struct BGSCraftItemEvent {
    int hBench;                 // 0x00
    void* fields[2];           // 0x08, 0x10
};

extern int BSUntypedPointerHandle_21_5_hNull;

extern "C" void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(int* out, TESObjectREFR* object);

BGSCraftItemEvent* BGSCraftItemEvent_ctor(BGSCraftItemEvent* result, TESObjectREFR* apBench, BGSLocation* apLocation, TESForm* apBaseObject)
{
    int value;
    result->hBench = 0;
    if (apBench != nullptr && (apBench->m_uiRefCount & 0x3ff) == 0) {
        value = BSUntypedPointerHandle_21_5_hNull;
    } else {
        BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&value, apBench);
    }
    result->hBench = value;
    result->fields[0] = apLocation;
    result->fields[1] = apBaseObject;
    return result;
}
}   // namespace ns_BGSCraftItemEvent_ctor

// @f4 0x1407e7630  shared/events/BGSMiscEvents.cpp:172
namespace ns_BGSPickLockEvent_ctor {
struct Reference;


extern uint32_t BSUntypedPointerHandle_21_5_hNull;
void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(uint32_t*,Reference*);


struct BGSPickLockEvent
{
    uint32_t hActor;
    uint32_t hLockObject;
    uint32_t IsCrime;
};

BGSPickLockEvent* BGSPickLockEvent_ctor(BGSPickLockEvent* out, TESObjectREFR* apActor,
                                    TESObjectREFR* apLockRef, bool flag)
{
    uint64_t zero = 0;
    *(uint64_t*)out = zero;
    uint32_t handle;
    if (apActor && (apActor->m_uiRefCount & 0x3ff) == 0)
        handle = BSUntypedPointerHandle_21_5_hNull;
    else
    {
        uint32_t resolved;
        BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&resolved, (Reference*)apActor);
        handle = resolved;
    }
    out->hActor = handle;
    if (apLockRef && (apLockRef->m_uiRefCount & 0x3ff) == 0)
        handle = BSUntypedPointerHandle_21_5_hNull;
    else
    {
        uint32_t resolved;
        BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&resolved, (Reference*)apLockRef);
        handle = resolved;
    }
    (&out->hLockObject)[0] = handle;
    out->IsCrime = flag != 0 ? 1 : 0;
    return out;
}
}   // namespace ns_BGSPickLockEvent_ctor

// @f4 0x1407e76d0  shared/events/BGSMiscEvents.cpp:185
namespace ns_BGSInfectionEvent_ctor {

struct BGSInfectionEvent
{
    uint32_t hTransmittingActor;
    uint8_t unknown004[0x4];
    void* pInfection;
};

extern uint32_t BSUntypedPointerHandle_21_5_hNull;

uint32_t BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(uint32_t* result);

BGSInfectionEvent* BGSInfectionEvent_ctor(BGSInfectionEvent* object, TESObjectREFR* apActor, TESForm* apInfection)
{
    object->hTransmittingActor = 0;
    uint32_t field;
    if (apActor && (apActor->m_uiRefCount & 0x3ff) == 0)
        field = BSUntypedPointerHandle_21_5_hNull;
    else
        BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&field);
    object->hTransmittingActor = field;
    object->pInfection = apInfection;
    return object;
}
}   // namespace ns_BGSInfectionEvent_ctor

// @f4 0x1407e7730  shared/events/BGSMiscEvents.cpp:196
void* BGSCureEvent_ctor(void** self, void* value) { *self = value; return self; }

// @f4 0x1407e7740  shared/events/BGSMiscEvents.cpp:207
namespace ns_BGSNewVoicePowerEvent_ctor {
extern uint32_t BSUntypedPointerHandle_21_5_hNull;  // the null handle

void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(uint32_t* handle, TESObjectREFR* ref);   // gets/creates the reference's handle

// The handle for a reference: the null handle for an unreferenced object.
inline uint32_t GetHandle(TESObjectREFR* ref)
{
    if (ref && (ref->m_uiRefCount & 0x3FF) == 0)
        return BSUntypedPointerHandle_21_5_hNull;
    uint32_t handle;
    BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&handle, ref);
    return handle;
}

// A reference handle paired with a data pointer.
class RefHandlePair_BGSNewVoicePowerEvent_ctor
{
public:
    RefHandlePair_BGSNewVoicePowerEvent_ctor(TESObjectREFR* ref, void* data);

    uint32_t handle;    // 0x00
    void* data;         // 0x08
};

RefHandlePair_BGSNewVoicePowerEvent_ctor::RefHandlePair_BGSNewVoicePowerEvent_ctor(TESObjectREFR* apActor, void* apVoicePower) : handle(0)
{
    handle = GetHandle(apActor);
    this->data = apVoicePower;
}
}   // namespace ns_BGSNewVoicePowerEvent_ctor

// @f4 0x1407e77a0  shared/events/BGSMiscEvents.cpp:221
namespace ns_BGSDiscoverDeadBodyEvent_ctor {

// The result written to the caller.
struct BGSDiscoverDeadBodyEvent
{
    int32_t hActor;           // 0x00
    int32_t hDeadActor;           // 0x04
    void* pLocation;             // 0x08
};

// The lookup output.
struct Temp
{
    int32_t value;            // 0x00
};

extern "C" int32_t BSUntypedPointerHandle_21_5_hNull;
extern "C" void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(Temp* temp, TESObjectREFR* input);

// Resolves the two inputs into the result.
extern "C" BGSDiscoverDeadBodyEvent* BGSDiscoverDeadBodyEvent_ctor(BGSDiscoverDeadBodyEvent* out, TESObjectREFR* apActor, TESObjectREFR* apDeadActor, BGSLocation* apLocation)
{
    out->hActor = 0;
    out->hDeadActor = 0;

    int32_t value0;
    if (apActor != 0 && (apActor->m_uiRefCount & 0x3ff) == 0)
    {
        value0 = BSUntypedPointerHandle_21_5_hNull;
    }
    else
    {
        Temp temp;
        BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&temp, apActor);
        value0 = temp.value;
    }
    out->hActor = value0;

    int32_t value1;
    if (apDeadActor != 0 && (apDeadActor->m_uiRefCount & 0x3ff) == 0)
    {
        value1 = BSUntypedPointerHandle_21_5_hNull;
    }
    else
    {
        Temp temp;
        BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&temp, apDeadActor);
        value1 = temp.value;
    }
    out->hDeadActor = value1;
    out->pLocation = apLocation;
    return out;
}
}   // namespace ns_BGSDiscoverDeadBodyEvent_ctor

// @f4 0x1407e7830  shared/events/BGSMiscEvents.cpp:233
struct Self {
    int value;
};

// src: reasoned — stores a dword and returns the object
Self* BGSIncreaseLevelEvent_ctor(Self* self, int value)
{
    self->value = value;
    return self;
}

// @f4 0x1407e7840  shared/events/BGSMiscEvents.cpp:246
namespace ns_BGSRelationshipChangeRankEvent_ctor {
class TESObjectREFR
{
public:
    uint32_t GetRefCount() const { return refCountAndFlags & 0x3ff; }

    void* vtable;
    uint64_t SourceFiles_pArray;
    uint64_t unk10;
    uint64_t unk18;
    void* handleVtable;
    uint32_t refCountAndFlags;
};

struct ObjectRefHandle
{
    uint32_t handle;
};

extern ObjectRefHandle BSUntypedPointerHandle_21_5_hNull;

ObjectRefHandle* BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(ObjectRefHandle* handle, TESObjectREFR* ref);

inline ObjectRefHandle GetHandle(TESObjectREFR* ref)
{
    if (ref && ref->GetRefCount() == 0)
        return BSUntypedPointerHandle_21_5_hNull;
    ObjectRefHandle handle;
    BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&handle, ref);
    return handle;
}

struct BGSRelationshipChangeRankEvent
{
    ObjectRefHandle first;
    ObjectRefHandle second;
    uint32_t iOld;
    uint32_t iNew;

    BGSRelationshipChangeRankEvent* BGSRelationshipChangeRankEvent_ctor(TESObjectREFR* a, TESObjectREFR* b, uint32_t value08, uint32_t value0C);
};

BGSRelationshipChangeRankEvent* BGSRelationshipChangeRankEvent::BGSRelationshipChangeRankEvent_ctor(TESObjectREFR* apActor1, TESObjectREFR* apActor2, uint32_t aiOld, uint32_t aiNew)
{
    first.handle = 0;
    second.handle = 0;
    first = GetHandle(apActor1);
    second = GetHandle(apActor2);
    iOld = aiOld;
    iNew = aiNew;
    return this;
}
}   // namespace ns_BGSRelationshipChangeRankEvent_ctor

// @f4 0x1407e78d0  shared/events/BGSMiscEvents.cpp:259
namespace ns_BGSIntimidateNPCEvent_ctor {
extern uint32_t BSUntypedPointerHandle_21_5_hNull;


class BGSIntimidateNPCEvent {
public:
    uint32_t hActor;          // +0x00

    BGSIntimidateNPCEvent* BGSIntimidateNPCEvent_ctor(TESObjectREFR* p2);
};

extern void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(uint32_t*);

BGSIntimidateNPCEvent* BGSIntimidateNPCEvent::BGSIntimidateNPCEvent_ctor(TESObjectREFR* apActor)
{
    hActor = 0;
    if (apActor != 0 && (apActor->m_uiRefCount & 0x3ff) == 0) {
        hActor = BSUntypedPointerHandle_21_5_hNull;
        return this;
    }
    uint32_t out;
    BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&out);
    hActor = out;
    return this;
}
}   // namespace ns_BGSIntimidateNPCEvent_ctor

// @f4 0x1407e7920  shared/events/BGSMiscEvents.cpp:270
namespace ns_BGSBribeNPCEvent_ctor {
// A reference handle and the mask that goes with it.  src: reasoned name
struct BGSBribeNPCEvent {
    uint32_t hActor;                 // 0x00
    volatile uint32_t mask;          // 0x04
};


// The handle value that means "no object".  src: modded community
extern "C" int BSUntypedPointerHandle_21_5_hNull;

// Resolves the object's handle, creating one when it does not have it yet.
// src: reasoned name (BSHandleRefObject handle helper)
extern "C" void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(uint32_t* apHandle, TESObjectREFR* apObject);

// Fills the handle/mask pair for the object.  src: reasoned name
BGSBribeNPCEvent* BGSBribeNPCEvent_ctor(BGSBribeNPCEvent* result, TESObjectREFR* apActor, uint32_t mask)
{
    result->hActor = 0;

    if (apActor && (apActor->m_uiRefCount & 0x3ff) == 0) {
        result->hActor = BSUntypedPointerHandle_21_5_hNull;
    } else {
        uint32_t handle;
        BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&handle, apActor);
        result->hActor = handle;
    }

    result->mask = mask;
    return result;
}
}   // namespace ns_BGSBribeNPCEvent_ctor

// @f4 0x1407e7990  shared/events/BGSMiscEvents.cpp:282
namespace ns_BGSFlatterNPCEvent_ctor {
extern uint32_t BSUntypedPointerHandle_21_5_hNull;


class BGSFlatterNPCEvent {
public:
    uint32_t hActor;          // +0x00

    BGSFlatterNPCEvent* BGSFlatterNPCEvent_ctor(TESObjectREFR* p2);
};

extern void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(uint32_t*);

BGSFlatterNPCEvent* BGSFlatterNPCEvent::BGSFlatterNPCEvent_ctor(TESObjectREFR* apActor)
{
    hActor = 0;
    if (apActor != 0 && (apActor->m_uiRefCount & 0x3ff) == 0) {
        hActor = BSUntypedPointerHandle_21_5_hNull;
        return this;
    }
    uint32_t out;
    BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&out);
    hActor = out;
    return this;
}
}   // namespace ns_BGSFlatterNPCEvent_ctor

// @f4 0x1407e79e0  shared/events/BGSMiscEvents.cpp:293
namespace ns_BGSPlayerGetsFavorEvent_ctor {
extern uint32_t BSUntypedPointerHandle_21_5_hNull;


class BGSPlayerGetsFavorEvent {
public:
    uint32_t hActor;          // +0x00

    BGSPlayerGetsFavorEvent* BGSPlayerGetsFavorEvent_ctor(TESObjectREFR* p2);
};

extern void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(uint32_t*);

BGSPlayerGetsFavorEvent* BGSPlayerGetsFavorEvent::BGSPlayerGetsFavorEvent_ctor(TESObjectREFR* apActor)
{
    hActor = 0;
    if (apActor != 0 && (apActor->m_uiRefCount & 0x3ff) == 0) {
        hActor = BSUntypedPointerHandle_21_5_hNull;
        return this;
    }
    uint32_t out;
    BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&out);
    hActor = out;
    return this;
}
}   // namespace ns_BGSPlayerGetsFavorEvent_ctor

// @f4 0x1407e7a30  shared/events/BGSMiscEvents.cpp:306
namespace ns_BGSPayFine_ctor {
struct HandleRef {
    uint8_t unk00[0x28];
    uint32_t refCount;
};

struct ObjectHandle {
    __forceinline ObjectHandle() : value(0) {}

    uint32_t value;
};

extern const ObjectHandle BSUntypedPointerHandle_21_5_hNull;
ObjectHandle BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(HandleRef* ref);

__forceinline ObjectHandle GetHandle(HandleRef* ref) {
    if (ref && (ref->refCount & 0x3ff) == 0) {
        return BSUntypedPointerHandle_21_5_hNull;
    }
    return BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(ref);
}

struct HandlePairData {
    __forceinline HandlePairData(HandleRef* first, HandleRef* second, void* data, uint32_t flags) {
        this->first = GetHandle(first);
        this->second = GetHandle(second);
        this->data = data;
        this->flags = flags;
    }

    ObjectHandle first;
    ObjectHandle second;
    void* data;
    uint32_t flags;
};

HandlePairData BGSPayFine_ctor(HandleRef* apCriminal, HandleRef* apGuard, void* apCrimeGroup, uint32_t aiCrimegold) {
    return HandlePairData(apCriminal, apGuard, apCrimeGroup, aiCrimegold);
}
}   // namespace ns_BGSPayFine_ctor

// @f4 0x1407e7ad0  shared/events/BGSMiscEvents.cpp:321
namespace ns_BGSJailEvent_ctor {
extern uint32_t BSUntypedPointerHandle_21_5_hNull; // the invalid handle

// src: reasoned (a reference: handle reference count in the low 10 bits of 0x28)
struct Reference
{
    uint8_t  unk00[0x28];
    uint32_t handleRefCount; // 0x28
};

void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(uint32_t* handle, Reference* reference); // creates the reference's handle

// src: reasoned
struct Entry
{
    Entry(Reference* reference, uint32_t kind, void* data, void* extra);

    uint32_t handle; // 0x00
    uint32_t unk04;
    void*    data;   // 0x08
    void*    extra;  // 0x10
    uint32_t kind;   // 0x18
};

// Constructor: holds a handle to the reference (invalid for a reference without handles).
Entry::Entry(Reference* apGuard, uint32_t k, void* apCrimeGroup, void* apLocation)
{
    handle = 0;
    uint32_t value;
    if (apGuard && !(apGuard->handleRefCount & 0x3FF))
    {
        value = BSUntypedPointerHandle_21_5_hNull;
    }
    else
    {
        uint32_t created;
        BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&created, apGuard);
        value = created;
    }
    handle = value;
    kind = k;
    extra = apLocation;
    data = apCrimeGroup;
}
}   // namespace ns_BGSJailEvent_ctor

// @f4 0x1407e7b40  shared/events/BGSMiscEvents.cpp:336
struct BGSServedTime;

struct BGSServedTime
{
	unsigned __int64 pLocation;
	unsigned __int64 pCrimeGroup;
	unsigned int iCrimeGold;
	unsigned int iDaysInJail;
};

BGSServedTime* BGSServedTime_ctor(BGSServedTime* apThis, unsigned int auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned int auiArg4)
{
	apThis->iCrimeGold = (unsigned int)auiArg1;
	apThis->pCrimeGroup = auiArg2;
	apThis->iDaysInJail = (unsigned int)auiArg4;
	apThis->pLocation = auiArg3;
	return apThis;
}

// @f4 0x1407e7b60  shared/events/BGSMiscEvents.cpp:350
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BGSEscapeJailEvent_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}

// @f4 0x1407e7b80  shared/events/BGSMiscEvents.cpp:364
namespace ns_BGSTrespassEvent_ctor {
struct Reference;


extern uint32_t BSUntypedPointerHandle_21_5_hNull;
void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(uint32_t*,Reference*);


// A pair of handles with the pointer and flag that travel with them.
struct BGSTrespassEvent
{
    uint32_t hVictim;       // 0x00
    uint32_t hTrespasser;      // 0x04
    void* pLocation;        // 0x08
    uint8_t bCrime;         // 0x10
};

BGSTrespassEvent* BGSTrespassEvent_ctor(BGSTrespassEvent* out, TESObjectREFR* apVictim,
                                    TESObjectREFR* apTrespasser, BGSLocation* apLocation, bool abCrime)
{
    out->hVictim = 0;
    out->hTrespasser = 0;
    uint32_t handle;
    if (apVictim && (apVictim->m_uiRefCount & 0x3ff) == 0)
        handle = BSUntypedPointerHandle_21_5_hNull;
    else
    {
        uint32_t resolved;
        BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&resolved, (Reference*)apVictim);
        handle = resolved;
    }
    out->hVictim = handle;
    if (apTrespasser && (apTrespasser->m_uiRefCount & 0x3ff) == 0)
        handle = BSUntypedPointerHandle_21_5_hNull;
    else
    {
        uint32_t resolved;
        BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&resolved, (Reference*)apTrespasser);
        handle = resolved;
    }
    out->hTrespasser = handle;
    out->pLocation = apLocation;
    out->bCrime = abCrime;
    return out;
}
}   // namespace ns_BGSTrespassEvent_ctor

// @f4 0x1407e7c20  shared/events/BGSMiscEvents.cpp:383
namespace ns_BGSCrimeGoldEvent_ctor {
extern uint32_t BSUntypedPointerHandle_21_5_hNull;
void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(uint32_t* out, void* obj);


struct BGSCrimeGoldEvent
{
    uint32_t hVictim;
    uint32_t hCriminal;
    void* pFaction;
    uint32_t iGoldAmount;
    uint32_t iCrimeType;
};

static uint32_t GetId(TESObjectREFR* o)
{
    if (o && !(o->m_uiRefCount & 0x3ff))
        return BSUntypedPointerHandle_21_5_hNull;
    uint32_t id;
    BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&id, o);
    return id;
}

BGSCrimeGoldEvent* BGSCrimeGoldEvent_ctor(BGSCrimeGoldEvent* self, TESObjectREFR* apVictim, TESObjectREFR* apCriminal, TESForm* apFaction, uint32_t aiValue, uint32_t aiCrimeType)
{
    self->hVictim = 0;
    self->hCriminal = 0;
    self->hVictim = GetId(apVictim);
    self->hCriminal = GetId(apCriminal);
    self->pFaction = apFaction;
    self->iGoldAmount = aiValue;
    self->iCrimeType = aiCrimeType;
    return self;
}
}   // namespace ns_BGSCrimeGoldEvent_ctor

// @f4 0x1407e7cc0  shared/events/BGSMiscEvents.cpp:401
namespace ns_BGSArrestEvent_ctor {
struct Reference;


extern uint32_t BSUntypedPointerHandle_21_5_hNull;
void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(uint32_t*,Reference*);


struct BGSArrestEvent
{
    uint32_t hArrestingGuard;
    uint32_t hCriminal;
    void* pLocation;
    uint32_t iCrimeType;
};

BGSArrestEvent* BGSArrestEvent_ctor(BGSArrestEvent* out, TESObjectREFR* apArrestingGuard,
                                    TESObjectREFR* apCriminal, BGSLocation* apLocation, uint32_t aiCrimeType)
{
    out->hArrestingGuard = 0;
    out->hCriminal = 0;
    uint32_t handle;
    if (apArrestingGuard && (apArrestingGuard->m_uiRefCount & 0x3ff) == 0)
        handle = BSUntypedPointerHandle_21_5_hNull;
    else
    {
        uint32_t resolved;
        BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&resolved, (Reference*)apArrestingGuard);
        handle = resolved;
    }
    out->hArrestingGuard = handle;
    if (apCriminal && (apCriminal->m_uiRefCount & 0x3ff) == 0)
        handle = BSUntypedPointerHandle_21_5_hNull;
    else
    {
        uint32_t resolved;
        BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&resolved, (Reference*)apCriminal);
        handle = resolved;
    }
    out->hCriminal = handle;
    out->pLocation = apLocation;
    out->iCrimeType = aiCrimeType;
    return out;
}
}   // namespace ns_BGSArrestEvent_ctor

// @f4 0x1407e7d60  shared/events/BGSMiscEvents.cpp:417
namespace ns_BGSCastMagicEvent_ctor {
struct Reference;


extern uint32_t BSUntypedPointerHandle_21_5_hNull;
void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(uint32_t*,Reference*);


struct BGSCastMagicEvent
{
    uint32_t hCastingActor;
    uint32_t hSpellTarget;
    void* pLocation;
    uint64_t pSpell;
};

BGSCastMagicEvent* BGSCastMagicEvent_ctor(BGSCastMagicEvent* out, TESObjectREFR* apCastingActor,
                                    TESObjectREFR* apTarget, BGSLocation* apLocation, uint64_t apSpell)
{
    out->hCastingActor = 0;
    out->hSpellTarget = 0;
    uint32_t handle;
    if (apCastingActor && (apCastingActor->m_uiRefCount & 0x3ff) == 0)
        handle = BSUntypedPointerHandle_21_5_hNull;
    else
    {
        uint32_t resolved;
        BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&resolved, (Reference*)apCastingActor);
        handle = resolved;
    }
    out->hCastingActor = handle;
    if (apTarget && (apTarget->m_uiRefCount & 0x3ff) == 0)
        handle = BSUntypedPointerHandle_21_5_hNull;
    else
    {
        uint32_t resolved;
        BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&resolved, (Reference*)apTarget);
        handle = resolved;
    }
    out->hSpellTarget = handle;
    out->pLocation = apLocation;
    out->pSpell = apSpell;
    return out;
}
}   // namespace ns_BGSCastMagicEvent_ctor

// @f4 0x1407e7e00  shared/events/BGSMiscEvents.cpp:453
void* BGSStartQuestEvent_ctor(void** self, void* value) { *self = value; return self; }

// @f4 0x1407e7e10  shared/events/BGSMiscEvents.cpp:443
void* BGSLocationLoadedStoryEvent_ctor(void** self, void* value) { *self = value; return self; }

// @f4 0x1407e7e20  shared/events/BGSMiscEvents.cpp:431
namespace ns_BGSOnActorAttachEvent_ctor {
extern "C" void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(void* out, void* in);
extern "C" uint32_t BSUntypedPointerHandle_21_5_hNull;

struct BGSOnActorAttachEvent {
    void* pLocation;
    uint32_t hActor;
};


extern "C" BGSOnActorAttachEvent* BGSOnActorAttachEvent_ctor(BGSOnActorAttachEvent* self, BGSLocation* apLocation, TESObjectREFR* apRef)
{
    self->hActor = 0;
    uint32_t val;
    if (apRef != nullptr && (apRef->m_uiRefCount & 0x3ff) == 0) {
        val = BSUntypedPointerHandle_21_5_hNull;
    } else {
        BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&val, apRef);
    }
    self->hActor = val;
    self->pLocation = apLocation;
    return self;
}
}   // namespace ns_BGSOnActorAttachEvent_ctor

// @f4 0x1407e7e80  shared/events/BGSMiscEvents.cpp:468
namespace ns_BGSAttractionObject_ctor {
// Four-byte typed reference handle: an opaque bit pattern until resolved.
// src: PDB 1.10.155 BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >
struct RefHandle {
    unsigned int iBits;
};

struct BGSLocation;    // src: PDB 1.10.155


// Null handle bits shared by all typed reference handles.
// src: PDB 1.10.155 BSUntypedPointerHandle<21, 5>::hNull
extern unsigned BSUntypedPointerHandle_21_5_hNull;

// Turns a live reference into a typed handle, written through the first argument.
// src: PDB 1.10.155 BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle
void __fastcall BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(RefHandle* apHandleOut, TESObjectREFR* apRef);

// src: PDB 1.10.155 BGSAttractionObject
struct BGSAttractionObject {
    RefHandle hActor;
    RefHandle hObject;
    BGSLocation* pLocation;
    unsigned int iCommanded;
};

// BGSAttractionObject::BGSAttractionObject // src: PDB 1.10.155
BGSAttractionObject* __fastcall BGSAttractionObject_ctor(BGSAttractionObject* apThis,
                                              TESObjectREFR* apActor,
                                              TESObjectREFR* apObject,
                                              BGSLocation* apLocation,
                                              unsigned int aiCommanded)
{
    apThis->hActor.iBits = 0;
    apThis->hObject.iBits = 0;

    RefHandle handle;

    unsigned int actorBits;
    if (apActor == nullptr || (apActor->m_uiRefCount & 0x3ff) != 0)
    {
        BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&handle, apActor);
        actorBits = handle.iBits;
    }
    else
    {
        actorBits = BSUntypedPointerHandle_21_5_hNull;
    }
    apThis->hActor.iBits = actorBits;

    unsigned int objectBits;
    if (apObject == nullptr || (apObject->m_uiRefCount & 0x3ff) != 0)
    {
        BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&handle, apObject);
        objectBits = handle.iBits;
    }
    else
    {
        objectBits = BSUntypedPointerHandle_21_5_hNull;
    }
    apThis->hObject.iBits = objectBits;

    apThis->pLocation = apLocation;
    apThis->iCommanded = aiCommanded;
    return apThis;
}
}   // namespace ns_BGSAttractionObject_ctor

// @f4 0x1407e7f20  shared/events/BGSMiscEvents.cpp:484
namespace ns_BGSIronSights_ctor {

struct BGSIronSights
{
    uint32_t hActor;
    uint8_t unknown004[0x4];
    void* pWeapon;
};

extern uint32_t BSUntypedPointerHandle_21_5_hNull;

uint32_t BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(uint32_t* result);

BGSIronSights* BGSIronSights_ctor(BGSIronSights* object, TESObjectREFR* apActor, TESObjectWEAP* apWeapon)
{
    object->hActor = 0;
    uint32_t field;
    if (apActor && (apActor->m_uiRefCount & 0x3ff) == 0)
        field = BSUntypedPointerHandle_21_5_hNull;
    else
        BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&field);
    object->hActor = field;
    object->pWeapon = apWeapon;
    return object;
}
}   // namespace ns_BGSIronSights_ctor

// @f4 0x1407e7f80  shared/events/BGSMiscEvents.cpp:497
namespace ns_BGSHackTerminal_ctor {
struct ObjectRefHandle;
ObjectRefHandle BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(TESObjectREFR* ref);
extern uint32_t BSUntypedPointerHandle_21_5_hNull;

struct ObjectRefHandle
{
    uint32_t handle;
    ObjectRefHandle() : handle(0) {}
    ObjectRefHandle(TESObjectREFR* ref) : handle(0)
    {
        if (ref && (ref->m_uiRefCount & 0x3FF) == 0)
            handle = BSUntypedPointerHandle_21_5_hNull;
        else
        {
            ObjectRefHandle created = BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(ref);
            handle = created.handle;
        }
    }
};

struct HandleAndValue
{
    HandleAndValue(TESObjectREFR* ref, uint32_t value);
    ObjectRefHandle handle;
    uint32_t value;
};

// src: reasoned name (constructor of a reference-handle plus value pair)
HandleAndValue::HandleAndValue(TESObjectREFR* apComputer, uint32_t aiSuccess) :
    handle(apComputer),
    value(aiSuccess)
{
}
}   // namespace ns_BGSHackTerminal_ctor

// @f4 0x1407e7ff0  shared/events/BGSMiscEvents.cpp:509
namespace ns_BGSPickPocket_ctor {
struct ObjectRefHandle;
ObjectRefHandle BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(TESObjectREFR* ref);
extern uint32_t BSUntypedPointerHandle_21_5_hNull;

struct ObjectRefHandle
{
    uint32_t handle;
    ObjectRefHandle() : handle(0) {}
    ObjectRefHandle(TESObjectREFR* ref) : handle(0)
    {
        if (ref && (ref->m_uiRefCount & 0x3FF) == 0)
            handle = BSUntypedPointerHandle_21_5_hNull;
        else
        {
            ObjectRefHandle created = BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(ref);
            handle = created.handle;
        }
    }
};

struct HandleAndValue
{
    HandleAndValue(TESObjectREFR* ref, uint32_t value);
    ObjectRefHandle handle;
    uint32_t value;
};

// src: reasoned name (constructor of a reference-handle plus value pair)
HandleAndValue::HandleAndValue(TESObjectREFR* apTarget, uint32_t aiSuccess) :
    handle(apTarget),
    value(aiSuccess)
{
}
}   // namespace ns_BGSPickPocket_ctor

// @f4 0x1407e8070  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSMiscEvents_lambda_1e95a345_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSMiscEvents_lambda_1e95a345_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSMiscEvents_lambda_1e95a345_operator_call

// @f4 0x1407e80f0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSMiscEvents_lambda_8d088edb_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSMiscEvents_lambda_8d088edb_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSMiscEvents_lambda_8d088edb_operator_call

// @f4 0x1407e8180  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSMiscEvents_lambda_a86265c2_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSMiscEvents_lambda_a86265c2_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSMiscEvents_lambda_a86265c2_operator_call

// @f4 0x1407e81d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSMiscEvents_lambda_a86265c2_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSMiscEvents_lambda_a86265c2_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSMiscEvents_lambda_a86265c2_helper_func_cdecl

// @f4 0x1407e8250  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSMiscEvents_lambda_10fc3520_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSMiscEvents_lambda_10fc3520_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSMiscEvents_lambda_10fc3520_operator_call

// @f4 0x1407e8270  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSMiscEvents_lambda_10fc3520_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BGSMiscEvents_lambda_10fc3520_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSMiscEvents_lambda_10fc3520_helper_func_cdecl

// @f4 0x1407e82a0  shared/events/bgsstoryeventautoregister.h:26
namespace ns_BGSStoryEventAutoRegister_BGSAddToPlayerInventoryEvent_ctor {
extern __declspec(thread) int etMemContextS;
extern int BGSAddToPlayerInventoryEvent_uiIndex;
extern char BGSAddToPlayerInventoryEvent_MemberArray;

void BGSAddToPlayerInventoryEvent_CreateMembers();
void* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
int BGSStoryEventManager_RegisterEvent(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* BGSStoryEventAutoRegister_BGSAddToPlayerInventoryEvent_ctor(void* result, void* apName, void* apID, bool abImmediate)
{
    int previous = etMemContextS;
    etMemContextS = 0x6c;
    BGSAddToPlayerInventoryEvent_CreateMembers();
    BGSAddToPlayerInventoryEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), apName, apID, &BGSAddToPlayerInventoryEvent_MemberArray, abImmediate);
    etMemContextS = previous;
    return result;
}
}   // namespace ns_BGSStoryEventAutoRegister_BGSAddToPlayerInventoryEvent_ctor

// @f4 0x1407e8340  shared/events/bgsstoryeventautoregister.h:26
namespace ns_BGSStoryEventAutoRegister_BGSArrestEvent_ctor {
extern __declspec(thread) int etMemContextS;
extern int BGSArrestEvent_uiIndex;
extern char BGSArrestEvent_MemberArray;

void BGSArrestEvent_CreateMembers();
void* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
int BGSStoryEventManager_RegisterEvent(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* BGSStoryEventAutoRegister_BGSArrestEvent_ctor(void* result, void* apName, void* apID, bool abImmediate)
{
    int previous = etMemContextS;
    etMemContextS = 0x6c;
    BGSArrestEvent_CreateMembers();
    BGSArrestEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), apName, apID, &BGSArrestEvent_MemberArray, abImmediate);
    etMemContextS = previous;
    return result;
}
}   // namespace ns_BGSStoryEventAutoRegister_BGSArrestEvent_ctor

// @f4 0x1407e83e0  shared/events/bgsstoryeventautoregister.h:26
namespace ns_BGSStoryEventAutoRegister_BGSAttractionObject_ctor {
extern __declspec(thread) int etMemContextS;
extern int BGSAttractionObject_uiIndex;
extern char BGSAttractionObject_MemberArray;

void BGSAttractionObject_CreateMembers();
void* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
int BGSStoryEventManager_RegisterEvent(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* BGSStoryEventAutoRegister_BGSAttractionObject_ctor(void* result, void* apName, void* apID, bool abImmediate)
{
    int previous = etMemContextS;
    etMemContextS = 0x6c;
    BGSAttractionObject_CreateMembers();
    BGSAttractionObject_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), apName, apID, &BGSAttractionObject_MemberArray, abImmediate);
    etMemContextS = previous;
    return result;
}
}   // namespace ns_BGSStoryEventAutoRegister_BGSAttractionObject_ctor

// @f4 0x1407e8480  shared/events/bgsstoryeventautoregister.h:26
namespace ns_BGSStoryEventAutoRegister_BGSBribeNPCEvent_ctor {
extern __declspec(thread) int etMemContextS;
extern int BGSBribeNPCEvent_uiIndex;
extern char BGSBribeNPCEvent_MemberArray;

void BGSBribeNPCEvent_CreateMembers();
void* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
int BGSStoryEventManager_RegisterEvent(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* BGSStoryEventAutoRegister_BGSBribeNPCEvent_ctor(void* result, void* apName, void* apID, bool abImmediate)
{
    int previous = etMemContextS;
    etMemContextS = 0x6c;
    BGSBribeNPCEvent_CreateMembers();
    BGSBribeNPCEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), apName, apID, &BGSBribeNPCEvent_MemberArray, abImmediate);
    etMemContextS = previous;
    return result;
}
}   // namespace ns_BGSStoryEventAutoRegister_BGSBribeNPCEvent_ctor

// @f4 0x1407e8520  shared/events/bgsstoryeventautoregister.h:26
namespace ns_BGSStoryEventAutoRegister_BGSCastMagicEvent_ctor {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context
extern uint32_t BGSCastMagicEvent_uiIndex;
extern char BGSCastMagicEvent_MemberArray;

void BGSCastMagicEvent_CreateMembers();
void* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
uint32_t BGSStoryEventManager_RegisterEvent(void* manager, void* first, void* second, void* table, bool flag);

struct Registrar
{
    Registrar* BGSStoryEventAutoRegister_BGSCastMagicEvent_ctor(void* first, void* second, bool flag);
};

// With the thread memory context set to 0x6C, prepares via BGSCastMagicEvent_CreateMembers and stores the id BGSStoryEventManager_RegisterEvent
// assigns for the arguments in BGSCastMagicEvent_uiIndex.
Registrar* Registrar::BGSStoryEventAutoRegister_BGSCastMagicEvent_ctor(void* apName, void* apID, bool abImmediate)
{
    uint32_t saved = etMemContextS;
    etMemContextS = 0x6c;
    BGSCastMagicEvent_CreateMembers();
    BGSCastMagicEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), apName, apID, &BGSCastMagicEvent_MemberArray, abImmediate);
    etMemContextS = saved;
    return this;
}
}   // namespace ns_BGSStoryEventAutoRegister_BGSCastMagicEvent_ctor

// @f4 0x1407e85c0  shared/events/bgsstoryeventautoregister.h:26
extern __declspec(thread) int etMemContextS;
extern int BGSChangeLocationEvent_uiIndex;
extern char BGSChangeLocationEvent_MemberArray;

void BGSChangeLocationEvent_CreateMembers();
void* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
int BGSStoryEventManager_RegisterEvent(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* BGSStoryEventAutoRegister_BGSChangeLocationEvent_ctor(void* result, void* first, void* second, bool flag)
{
    int previous = etMemContextS;
    etMemContextS = 0x6c;
    BGSChangeLocationEvent_CreateMembers();
    BGSChangeLocationEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), first, second, &BGSChangeLocationEvent_MemberArray, flag);
    etMemContextS = previous;
    return result;
}

// @f4 0x1407e8660  shared/events/bgsstoryeventautoregister.h:26
namespace ns_BGSStoryEventAutoRegister_BGSClearLocationEvent_ctor {
extern __declspec(thread) int etMemContextS;
extern int BGSClearLocationEvent_uiIndex;
extern char BGSClearLocationEvent_MemberArray;

void BGSClearLocationEvent_CreateMembers();
void* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
int BGSStoryEventManager_RegisterEvent(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* BGSStoryEventAutoRegister_BGSClearLocationEvent_ctor(void* result, void* apName, void* apID, bool abImmediate)
{
    int previous = etMemContextS;
    etMemContextS = 0x6c;
    BGSClearLocationEvent_CreateMembers();
    BGSClearLocationEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), apName, apID, &BGSClearLocationEvent_MemberArray, abImmediate);
    etMemContextS = previous;
    return result;
}
}   // namespace ns_BGSStoryEventAutoRegister_BGSClearLocationEvent_ctor

// @f4 0x1407e8700  shared/events/bgsstoryeventautoregister.h:26
namespace ns_BGSStoryEventAutoRegister_BGSCraftItemEvent_ctor {
extern __declspec(thread) int etMemContextS;
extern int BGSCraftItemEvent_uiIndex;
extern char BGSCraftItemEvent_MemberArray;

void BGSCraftItemEvent_CreateMembers();
void* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
int BGSStoryEventManager_RegisterEvent(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* BGSStoryEventAutoRegister_BGSCraftItemEvent_ctor(void* result, void* apName, void* apID, bool abImmediate)
{
    int previous = etMemContextS;
    etMemContextS = 0x6c;
    BGSCraftItemEvent_CreateMembers();
    BGSCraftItemEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), apName, apID, &BGSCraftItemEvent_MemberArray, abImmediate);
    etMemContextS = previous;
    return result;
}
}   // namespace ns_BGSStoryEventAutoRegister_BGSCraftItemEvent_ctor

// @f4 0x1407e87a0  shared/events/bgsstoryeventautoregister.h:26
namespace ns_BGSStoryEventAutoRegister_BGSCrimeGoldEvent_ctor {
extern __declspec(thread) int etMemContextS;
extern int BGSCrimeGoldEvent_uiIndex;
extern char BGSCrimeGoldEvent_MemberArray;

void BGSCrimeGoldEvent_CreateMembers();
void* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
int BGSStoryEventManager_RegisterEvent(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* BGSStoryEventAutoRegister_BGSCrimeGoldEvent_ctor(void* result, void* apName, void* apID, bool abImmediate)
{
    int previous = etMemContextS;
    etMemContextS = 0x6c;
    BGSCrimeGoldEvent_CreateMembers();
    BGSCrimeGoldEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), apName, apID, &BGSCrimeGoldEvent_MemberArray, abImmediate);
    etMemContextS = previous;
    return result;
}
}   // namespace ns_BGSStoryEventAutoRegister_BGSCrimeGoldEvent_ctor

// @f4 0x1407e8840  shared/events/bgsstoryeventautoregister.h:26
namespace ns_BGSStoryEventAutoRegister_BGSCureEvent_ctor {
extern __declspec(thread) int etMemContextS;
extern int BGSCureEvent_uiIndex;
extern char BGSCureEvent_MemberArray;

void BGSCureEvent_CreateMembers();
void* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
int BGSStoryEventManager_RegisterEvent(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* BGSStoryEventAutoRegister_BGSCureEvent_ctor(void* result, void* apName, void* apID, bool abImmediate)
{
    int previous = etMemContextS;
    etMemContextS = 0x6c;
    BGSCureEvent_CreateMembers();
    BGSCureEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), apName, apID, &BGSCureEvent_MemberArray, abImmediate);
    etMemContextS = previous;
    return result;
}
}   // namespace ns_BGSStoryEventAutoRegister_BGSCureEvent_ctor

// @f4 0x1407e88e0  shared/events/bgsstoryeventautoregister.h:26
namespace ns_BGSStoryEventAutoRegister_BGSDialogueEvent_ctor {
extern __declspec(thread) int etMemContextS;
extern int BGSDialogueEvent_uiIndex;
extern char BGSDialogueEvent_MemberArray;

void BGSDialogueEvent_CreateMembers();
void* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
int BGSStoryEventManager_RegisterEvent(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* BGSStoryEventAutoRegister_BGSDialogueEvent_ctor(void* result, void* apName, void* apID, bool abImmediate)
{
    int previous = etMemContextS;
    etMemContextS = 0x6c;
    BGSDialogueEvent_CreateMembers();
    BGSDialogueEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), apName, apID, &BGSDialogueEvent_MemberArray, abImmediate);
    etMemContextS = previous;
    return result;
}
}   // namespace ns_BGSStoryEventAutoRegister_BGSDialogueEvent_ctor

// @f4 0x1407e8980  shared/events/bgsstoryeventautoregister.h:26
namespace ns_BGSStoryEventAutoRegister_BGSDiscoverDeadBodyEvent_ctor {
extern __declspec(thread) int etMemContextS;
extern int BGSDiscoverDeadBodyEvent_uiIndex;
extern char BGSDiscoverDeadBodyEvent_MemberArray;

void BGSDiscoverDeadBodyEvent_CreateMembers();
void* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
int BGSStoryEventManager_RegisterEvent(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* BGSStoryEventAutoRegister_BGSDiscoverDeadBodyEvent_ctor(void* result, void* apName, void* apID, bool abImmediate)
{
    int previous = etMemContextS;
    etMemContextS = 0x6c;
    BGSDiscoverDeadBodyEvent_CreateMembers();
    BGSDiscoverDeadBodyEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), apName, apID, &BGSDiscoverDeadBodyEvent_MemberArray, abImmediate);
    etMemContextS = previous;
    return result;
}
}   // namespace ns_BGSStoryEventAutoRegister_BGSDiscoverDeadBodyEvent_ctor

// @f4 0x1407e8a20  shared/events/bgsstoryeventautoregister.h:26
namespace ns_BGSStoryEventAutoRegister_BGSEscapeJailEvent_ctor {
extern __declspec(thread) int etMemContextS;
extern int BGSEscapeJailEvent_uiIndex;
extern char BGSEscapeJailEvent_MemberArray;

void BGSEscapeJailEvent_CreateMembers();
void* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
int BGSStoryEventManager_RegisterEvent(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* BGSStoryEventAutoRegister_BGSEscapeJailEvent_ctor(void* result, void* apName, void* apID, bool abImmediate)
{
    int previous = etMemContextS;
    etMemContextS = 0x6c;
    BGSEscapeJailEvent_CreateMembers();
    BGSEscapeJailEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), apName, apID, &BGSEscapeJailEvent_MemberArray, abImmediate);
    etMemContextS = previous;
    return result;
}
}   // namespace ns_BGSStoryEventAutoRegister_BGSEscapeJailEvent_ctor

// @f4 0x1407e8ac0  shared/events/bgsstoryeventautoregister.h:26
extern __declspec(thread) int etMemContextS;
extern int BGSFavorEvent_uiIndex;
extern char BGSFavorEvent_MemberArray;

void BGSFavorEvent_CreateMembers();
void* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
int BGSStoryEventManager_RegisterEvent(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* BGSStoryEventAutoRegister_BGSFavorEvent_ctor(void* result, void* first, void* second, bool flag)
{
    int previous = etMemContextS;
    etMemContextS = 0x6c;
    BGSFavorEvent_CreateMembers();
    BGSFavorEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), first, second, &BGSFavorEvent_MemberArray, flag);
    etMemContextS = previous;
    return result;
}

// @f4 0x1407e8b60  shared/events/bgsstoryeventautoregister.h:26
namespace ns_BGSStoryEventAutoRegister_BGSFlatterNPCEvent_ctor {
extern __declspec(thread) int etMemContextS;
extern int BGSFlatterNPCEvent_uiIndex;
extern char BGSFlatterNPCEvent_MemberArray;

void BGSFlatterNPCEvent_CreateMembers();
void* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
int BGSStoryEventManager_RegisterEvent(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* BGSStoryEventAutoRegister_BGSFlatterNPCEvent_ctor(void* result, void* apName, void* apID, bool abImmediate)
{
    int previous = etMemContextS;
    etMemContextS = 0x6c;
    BGSFlatterNPCEvent_CreateMembers();
    BGSFlatterNPCEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), apName, apID, &BGSFlatterNPCEvent_MemberArray, abImmediate);
    etMemContextS = previous;
    return result;
}
}   // namespace ns_BGSStoryEventAutoRegister_BGSFlatterNPCEvent_ctor

// @f4 0x1407e8c00  shared/events/bgsstoryeventautoregister.h:26
namespace ns_BGSStoryEventAutoRegister_BGSHackTerminal_ctor {
extern __declspec(thread) int etMemContextS;
extern int BGSHackTerminal_uiIndex;
extern char BGSHackTerminal_MemberArray;

void BGSHackTerminal_CreateMembers();
void* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
int BGSStoryEventManager_RegisterEvent(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* BGSStoryEventAutoRegister_BGSHackTerminal_ctor(void* result, void* apName, void* apID, bool abImmediate)
{
    int previous = etMemContextS;
    etMemContextS = 0x6c;
    BGSHackTerminal_CreateMembers();
    BGSHackTerminal_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), apName, apID, &BGSHackTerminal_MemberArray, abImmediate);
    etMemContextS = previous;
    return result;
}
}   // namespace ns_BGSStoryEventAutoRegister_BGSHackTerminal_ctor

// @f4 0x1407e8ca0  shared/events/bgsstoryeventautoregister.h:26
namespace ns_BGSStoryEventAutoRegister_BGSHelloEvent_ctor {
extern __declspec(thread) int etMemContextS;
extern int BGSHelloEvent_uiIndex;
extern char BGSHelloEvent_MemberArray;

void BGSHelloEvent_CreateMembers();
void* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
int BGSStoryEventManager_RegisterEvent(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* BGSStoryEventAutoRegister_BGSHelloEvent_ctor(void* result, void* apName, void* apID, bool abImmediate)
{
    int previous = etMemContextS;
    etMemContextS = 0x6c;
    BGSHelloEvent_CreateMembers();
    BGSHelloEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), apName, apID, &BGSHelloEvent_MemberArray, abImmediate);
    etMemContextS = previous;
    return result;
}
}   // namespace ns_BGSStoryEventAutoRegister_BGSHelloEvent_ctor

// @f4 0x1407e8d40  shared/events/bgsstoryeventautoregister.h:26
namespace ns_BGSStoryEventAutoRegister_BGSIncreaseLevelEvent_ctor {
extern __declspec(thread) int etMemContextS;
extern int BGSIncreaseLevelEvent_uiIndex;
extern char BGSIncreaseLevelEvent_MemberArray;

void BGSIncreaseLevelEvent_CreateMembers();
void* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
int BGSStoryEventManager_RegisterEvent(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* BGSStoryEventAutoRegister_BGSIncreaseLevelEvent_ctor(void* result, void* apName, void* apID, bool abImmediate)
{
    int previous = etMemContextS;
    etMemContextS = 0x6c;
    BGSIncreaseLevelEvent_CreateMembers();
    BGSIncreaseLevelEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), apName, apID, &BGSIncreaseLevelEvent_MemberArray, abImmediate);
    etMemContextS = previous;
    return result;
}
}   // namespace ns_BGSStoryEventAutoRegister_BGSIncreaseLevelEvent_ctor

// @f4 0x1407e8de0  shared/events/bgsstoryeventautoregister.h:26
namespace ns_BGSStoryEventAutoRegister_BGSInfectionEvent_ctor {
extern __declspec(thread) int etMemContextS;
extern int BGSInfectionEvent_uiIndex;
extern char BGSInfectionEvent_MemberArray;

void BGSInfectionEvent_CreateMembers();
void* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
int BGSStoryEventManager_RegisterEvent(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* BGSStoryEventAutoRegister_BGSInfectionEvent_ctor(void* result, void* apName, void* apID, bool abImmediate)
{
    int previous = etMemContextS;
    etMemContextS = 0x6c;
    BGSInfectionEvent_CreateMembers();
    BGSInfectionEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), apName, apID, &BGSInfectionEvent_MemberArray, abImmediate);
    etMemContextS = previous;
    return result;
}
}   // namespace ns_BGSStoryEventAutoRegister_BGSInfectionEvent_ctor

// @f4 0x1407e8e80  shared/events/bgsstoryeventautoregister.h:26
namespace ns_BGSStoryEventAutoRegister_BGSIntimidateNPCEvent_ctor {
struct Manager;
struct EntryArray;

extern __declspec(thread) uint32_t etMemContextS;
extern EntryArray BGSIntimidateNPCEvent_MemberArray;
extern int32_t BGSIntimidateNPCEvent_uiIndex;

void BGSIntimidateNPCEvent_CreateMembers();
Manager* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
int32_t BGSStoryEventManager_RegisterEvent(Manager* manager, const void* name, const char* signature, EntryArray* table,
                      bool flag);

// Under memory context 0x6c: adds an entry to the array, then registers the name and four-character
// signature with the manager and keeps the returned id.
void** BGSStoryEventAutoRegister_BGSIntimidateNPCEvent_ctor(void** result, const void* apName, const char* apID, bool abImmediate)
{
    uint32_t savedContext = etMemContextS;
    etMemContextS = 0x6c;
    BGSIntimidateNPCEvent_CreateMembers();
    BGSIntimidateNPCEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), apName, apID, &BGSIntimidateNPCEvent_MemberArray, abImmediate);
    etMemContextS = savedContext;
    return result;
}
}   // namespace ns_BGSStoryEventAutoRegister_BGSIntimidateNPCEvent_ctor

// @f4 0x1407e8f20  shared/events/bgsstoryeventautoregister.h:26
namespace ns_BGSStoryEventAutoRegister_BGSIronSights_ctor {
extern __declspec(thread) int etMemContextS;
extern int BGSIronSights_uiIndex;
extern char BGSIronSights_MemberArray;

void BGSIronSights_CreateMembers();
void* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
int BGSStoryEventManager_RegisterEvent(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* BGSStoryEventAutoRegister_BGSIronSights_ctor(void* result, void* apName, void* apID, bool abImmediate)
{
    int previous = etMemContextS;
    etMemContextS = 0x6c;
    BGSIronSights_CreateMembers();
    BGSIronSights_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), apName, apID, &BGSIronSights_MemberArray, abImmediate);
    etMemContextS = previous;
    return result;
}
}   // namespace ns_BGSStoryEventAutoRegister_BGSIronSights_ctor

// @f4 0x1407e8fc0  shared/events/bgsstoryeventautoregister.h:26

extern __declspec(thread) int etMemContextS;
extern int BGSJailEvent_uiIndex;
extern char BGSJailEvent_MemberArray;

void BGSJailEvent_CreateMembers();
void* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
int BGSStoryEventManager_RegisterEvent(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* BGSStoryEventAutoRegister_BGSJailEvent_ctor(void* result, void* first, void* second, bool flag)
{
    int previous = etMemContextS;
    etMemContextS = 0x6c;
    BGSJailEvent_CreateMembers();
    BGSJailEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), first, second, &BGSJailEvent_MemberArray, flag);
    etMemContextS = previous;
    return result;
}

// @f4 0x1407e9060  shared/events/bgsstoryeventautoregister.h:26
namespace ns_BGSStoryEventAutoRegister_BGSLocationLoadedStoryEvent_ctor {
extern __declspec(thread) int etMemContextS;
extern int BGSLocationLoadedStoryEvent_uiIndex;
extern char BGSLocationLoadedStoryEvent_MemberArray;

void BGSLocationLoadedStoryEvent_CreateMembers();
void* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
int BGSStoryEventManager_RegisterEvent(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* BGSStoryEventAutoRegister_BGSLocationLoadedStoryEvent_ctor(void* result, void* apName, void* apID, bool abImmediate)
{
    int previous = etMemContextS;
    etMemContextS = 0x6c;
    BGSLocationLoadedStoryEvent_CreateMembers();
    BGSLocationLoadedStoryEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), apName, apID, &BGSLocationLoadedStoryEvent_MemberArray, abImmediate);
    etMemContextS = previous;
    return result;
}
}   // namespace ns_BGSStoryEventAutoRegister_BGSLocationLoadedStoryEvent_ctor

// @f4 0x1407e9100  shared/events/bgsstoryeventautoregister.h:26
namespace ns_BGSStoryEventAutoRegister_BGSNewVoicePowerEvent_ctor {
extern __declspec(thread) int etMemContextS;
extern int BGSNewVoicePowerEvent_uiIndex;
extern char BGSNewVoicePowerEvent_MemberArray;

void BGSNewVoicePowerEvent_CreateMembers();
void* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
int BGSStoryEventManager_RegisterEvent(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* BGSStoryEventAutoRegister_BGSNewVoicePowerEvent_ctor(void* result, void* apName, void* apID, bool abImmediate)
{
    int previous = etMemContextS;
    etMemContextS = 0x6c;
    BGSNewVoicePowerEvent_CreateMembers();
    BGSNewVoicePowerEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), apName, apID, &BGSNewVoicePowerEvent_MemberArray, abImmediate);
    etMemContextS = previous;
    return result;
}
}   // namespace ns_BGSStoryEventAutoRegister_BGSNewVoicePowerEvent_ctor

// @f4 0x1407e91a0  shared/events/bgsstoryeventautoregister.h:26
namespace ns_BGSStoryEventAutoRegister_BGSOnActorAttachEvent_ctor {
extern __declspec(thread) int etMemContextS;
extern int BGSOnActorAttachEvent_uiIndex;
extern char BGSOnActorAttachEvent_MemberArray;

void BGSOnActorAttachEvent_CreateMembers();
void* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
int BGSStoryEventManager_RegisterEvent(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* BGSStoryEventAutoRegister_BGSOnActorAttachEvent_ctor(void* result, void* apName, void* apID, bool abImmediate)
{
    int previous = etMemContextS;
    etMemContextS = 0x6c;
    BGSOnActorAttachEvent_CreateMembers();
    BGSOnActorAttachEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), apName, apID, &BGSOnActorAttachEvent_MemberArray, abImmediate);
    etMemContextS = previous;
    return result;
}
}   // namespace ns_BGSStoryEventAutoRegister_BGSOnActorAttachEvent_ctor

// @f4 0x1407e9240  shared/events/bgsstoryeventautoregister.h:26
namespace ns_BGSStoryEventAutoRegister_BGSPayFine_ctor {
extern __declspec(thread) int etMemContextS;
extern int BGSPayFine_uiIndex;
extern char BGSPayFine_MemberArray;

void BGSPayFine_CreateMembers();
void* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
int BGSStoryEventManager_RegisterEvent(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* BGSStoryEventAutoRegister_BGSPayFine_ctor(void* result, void* apName, void* apID, bool abImmediate)
{
    int previous = etMemContextS;
    etMemContextS = 0x6c;
    BGSPayFine_CreateMembers();
    BGSPayFine_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), apName, apID, &BGSPayFine_MemberArray, abImmediate);
    etMemContextS = previous;
    return result;
}
}   // namespace ns_BGSStoryEventAutoRegister_BGSPayFine_ctor

// @f4 0x1407e92e0  shared/events/bgsstoryeventautoregister.h:26
namespace ns_BGSStoryEventAutoRegister_BGSPickLockEvent_ctor {
extern __declspec(thread) int etMemContextS;
extern int BGSPickLockEvent_uiIndex;
extern char BGSPickLockEvent_MemberArray;

void BGSPickLockEvent_CreateMembers();
void* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
int BGSStoryEventManager_RegisterEvent(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* BGSStoryEventAutoRegister_BGSPickLockEvent_ctor(void* result, void* apName, void* apID, bool abImmediate)
{
    int previous = etMemContextS;
    etMemContextS = 0x6c;
    BGSPickLockEvent_CreateMembers();
    BGSPickLockEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), apName, apID, &BGSPickLockEvent_MemberArray, abImmediate);
    etMemContextS = previous;
    return result;
}
}   // namespace ns_BGSStoryEventAutoRegister_BGSPickLockEvent_ctor

// @f4 0x1407e9380  shared/events/bgsstoryeventautoregister.h:26
namespace ns_BGSStoryEventAutoRegister_BGSPickPocket_ctor {
extern __declspec(thread) int etMemContextS;
extern int BGSPickPocket_uiIndex;
extern char BGSPickPocket_MemberArray;

void BGSPickPocket_CreateMembers();
void* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
int BGSStoryEventManager_RegisterEvent(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* BGSStoryEventAutoRegister_BGSPickPocket_ctor(void* result, void* apName, void* apID, bool abImmediate)
{
    int previous = etMemContextS;
    etMemContextS = 0x6c;
    BGSPickPocket_CreateMembers();
    BGSPickPocket_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), apName, apID, &BGSPickPocket_MemberArray, abImmediate);
    etMemContextS = previous;
    return result;
}
}   // namespace ns_BGSStoryEventAutoRegister_BGSPickPocket_ctor

// @f4 0x1407e9420  shared/events/bgsstoryeventautoregister.h:26
namespace ns_BGSStoryEventAutoRegister_BGSPlayerGetsFavorEvent_ctor {
extern __declspec(thread) int etMemContextS;
extern int BGSPlayerGetsFavorEvent_uiIndex;
extern char BGSPlayerGetsFavorEvent_MemberArray;

void BGSPlayerGetsFavorEvent_CreateMembers();
void* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
int BGSStoryEventManager_RegisterEvent(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* BGSStoryEventAutoRegister_BGSPlayerGetsFavorEvent_ctor(void* result, void* apName, void* apID, bool abImmediate)
{
    int previous = etMemContextS;
    etMemContextS = 0x6c;
    BGSPlayerGetsFavorEvent_CreateMembers();
    BGSPlayerGetsFavorEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), apName, apID, &BGSPlayerGetsFavorEvent_MemberArray, abImmediate);
    etMemContextS = previous;
    return result;
}
}   // namespace ns_BGSStoryEventAutoRegister_BGSPlayerGetsFavorEvent_ctor

// @f4 0x1407e94c0  shared/events/bgsstoryeventautoregister.h:26
extern __declspec(thread) int etMemContextS;
extern int BGSRelationshipChangeRankEvent_uiIndex;
extern char BGSRelationshipChangeRankEvent_MemberArray;

void BGSRelationshipChangeRankEvent_CreateMembers();
void* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
int BGSStoryEventManager_RegisterEvent(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* BGSStoryEventAutoRegister_BGSRelationshipChangeRankEvent_ctor(void* result, void* first, void* second, bool flag)
{
    int previous = etMemContextS;
    etMemContextS = 0x6c;
    BGSRelationshipChangeRankEvent_CreateMembers();
    BGSRelationshipChangeRankEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), first, second, &BGSRelationshipChangeRankEvent_MemberArray, flag);
    etMemContextS = previous;
    return result;
}

// @f4 0x1407e9560  shared/events/bgsstoryeventautoregister.h:26
namespace ns_BGSStoryEventAutoRegister_BGSRemoveFromPlayerEvent_ctor {
extern __declspec(thread) int etMemContextS;
extern int BGSRemoveFromPlayerEvent_uiIndex;
extern char BGSRemoveFromPlayerEvent_MemberArray;

void BGSRemoveFromPlayerEvent_CreateMembers();
void* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
int BGSStoryEventManager_RegisterEvent(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* BGSStoryEventAutoRegister_BGSRemoveFromPlayerEvent_ctor(void* result, void* apName, void* apID, bool abImmediate)
{
    int previous = etMemContextS;
    etMemContextS = 0x6c;
    BGSRemoveFromPlayerEvent_CreateMembers();
    BGSRemoveFromPlayerEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), apName, apID, &BGSRemoveFromPlayerEvent_MemberArray, abImmediate);
    etMemContextS = previous;
    return result;
}
}   // namespace ns_BGSStoryEventAutoRegister_BGSRemoveFromPlayerEvent_ctor

// @f4 0x1407e9600  shared/events/bgsstoryeventautoregister.h:26
namespace ns_BGSStoryEventAutoRegister_BGSScriptEvent_ctor {
extern __declspec(thread) int etMemContextS;
extern int BGSScriptEvent_uiIndex;
extern char BGSScriptEvent_MemberArray;

void BGSScriptEvent_CreateMembers();
void* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
int BGSStoryEventManager_RegisterEvent(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* BGSStoryEventAutoRegister_BGSScriptEvent_ctor(void* result, void* apName, void* apID, bool abImmediate)
{
    int previous = etMemContextS;
    etMemContextS = 0x6c;
    BGSScriptEvent_CreateMembers();
    BGSScriptEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), apName, apID, &BGSScriptEvent_MemberArray, abImmediate);
    etMemContextS = previous;
    return result;
}
}   // namespace ns_BGSStoryEventAutoRegister_BGSScriptEvent_ctor

// @f4 0x1407e96a0  shared/events/bgsstoryeventautoregister.h:26
namespace ns_BGSStoryEventAutoRegister_BGSServedTime_ctor {
extern __declspec(thread) int etMemContextS;
extern int BGSServedTime_uiIndex;
extern char BGSServedTime_MemberArray;

void BGSServedTime_CreateMembers();
void* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
int BGSStoryEventManager_RegisterEvent(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* BGSStoryEventAutoRegister_BGSServedTime_ctor(void* result, void* apName, void* apID, bool abImmediate)
{
    int previous = etMemContextS;
    etMemContextS = 0x6c;
    BGSServedTime_CreateMembers();
    BGSServedTime_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), apName, apID, &BGSServedTime_MemberArray, abImmediate);
    etMemContextS = previous;
    return result;
}
}   // namespace ns_BGSStoryEventAutoRegister_BGSServedTime_ctor

// @f4 0x1407e9740  shared/events/bgsstoryeventautoregister.h:26
namespace ns_BGSStoryEventAutoRegister_BGSStartQuestEvent_ctor {
extern __declspec(thread) int etMemContextS;
extern int BGSStartQuestEvent_uiIndex;
extern char BGSStartQuestEvent_MemberArray;

void BGSStartQuestEvent_CreateMembers();
void* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
int BGSStoryEventManager_RegisterEvent(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* BGSStoryEventAutoRegister_BGSStartQuestEvent_ctor(void* result, void* apName, void* apID, bool abImmediate)
{
    int previous = etMemContextS;
    etMemContextS = 0x6c;
    BGSStartQuestEvent_CreateMembers();
    BGSStartQuestEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), apName, apID, &BGSStartQuestEvent_MemberArray, abImmediate);
    etMemContextS = previous;
    return result;
}
}   // namespace ns_BGSStoryEventAutoRegister_BGSStartQuestEvent_ctor

// @f4 0x1407e97e0  shared/events/bgsstoryeventautoregister.h:26
namespace ns_BGSStoryEventAutoRegister_BGSTrespassEvent_ctor {
extern __declspec(thread) int etMemContextS;
extern int BGSTrespassEvent_uiIndex;
extern char BGSTrespassEvent_MemberArray;

void BGSTrespassEvent_CreateMembers();
void* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
int BGSStoryEventManager_RegisterEvent(void* context, void* first, void* second, char* table, bool flag);

// Runs a registration step with the thread-local setting temporarily changed and stores its result.
void* BGSStoryEventAutoRegister_BGSTrespassEvent_ctor(void* result, void* apName, void* apID, bool abImmediate)
{
    int previous = etMemContextS;
    etMemContextS = 0x6c;
    BGSTrespassEvent_CreateMembers();
    BGSTrespassEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), apName, apID, &BGSTrespassEvent_MemberArray, abImmediate);
    etMemContextS = previous;
    return result;
}
}   // namespace ns_BGSStoryEventAutoRegister_BGSTrespassEvent_ctor

// @f4 0x1407e9af0  shared/events/BGSMiscEvents.h:541
namespace ns_BGSArrestEvent_CreateMembers {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// One named entry of the table.
struct Unknown_Entry {
    const char* name;
    uint32_t unk08;
    const void* unk10;
};

void BGSStoryEventMember_ctor(Unknown_Entry* entry, uint32_t type, const char* name, const void* value);

extern const char str_R1[];
extern const char str_R2[];
extern const char str_L1[];
extern const char str_V1[];

// A BSTArray of entries on the heap allocator.
struct Unknown_Array {
    void Add(uint32_t type, const char* name, const void* value)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown_Entry));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            Unknown_Entry* slot = static_cast<Unknown_Entry*>(allocator.data) + index;
            if (slot) {
                BGSStoryEventMember_ctor(slot, type, name, value);
            }
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern Unknown_Array BGSArrestEvent_MemberArray;

// Fills the table with the Victim, Attacker, Location and Crime entries.
void BGSArrestEvent_CreateMembers()
{
    BGSArrestEvent_MemberArray.Add(0, "ArestingGuard", str_R1);
    BGSArrestEvent_MemberArray.Add(0, "Criminal", str_R2);
    BGSArrestEvent_MemberArray.Add(2, "Location", str_L1);
    BGSArrestEvent_MemberArray.Add(3, "iCrimeType", str_V1);
}
}   // namespace ns_BGSArrestEvent_CreateMembers

// @f4 0x1407e9ca0  shared/events/BGSMiscEvents.h:628
namespace ns_BGSAttractionObject_CreateMembers {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// One named entry of the table.
struct Unknown_Entry {
    const char* name;
    uint32_t unk08;
    const void* unk10;
};

void BGSStoryEventMember_ctor(Unknown_Entry* entry, uint32_t type, const char* name, const void* value);

extern const char str_R1[];
extern const char str_R2[];
extern const char str_L1[];
extern const char str_V1[];

// A BSTArray of entries on the heap allocator.
struct Unknown_Array {
    void Add(uint32_t type, const char* name, const void* value)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown_Entry));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            Unknown_Entry* slot = static_cast<Unknown_Entry*>(allocator.data) + index;
            if (slot) {
                BGSStoryEventMember_ctor(slot, type, name, value);
            }
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern Unknown_Array BGSAttractionObject_MemberArray;

// Fills the table with the Victim, Attacker, Location and Crime entries.
void BGSAttractionObject_CreateMembers()
{
    BGSAttractionObject_MemberArray.Add(0, "ActorSeesObject", str_R1);
    BGSAttractionObject_MemberArray.Add(0, "Object", str_R2);
    BGSAttractionObject_MemberArray.Add(2, "Location", str_L1);
    BGSAttractionObject_MemberArray.Add(3, "iCommanded", str_V1);
}
}   // namespace ns_BGSAttractionObject_CreateMembers

// @f4 0x1407e9e50  shared/events/BGSMiscEvents.h:375
namespace ns_BGSBribeNPCEvent_CreateMembers {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// One 24-byte entry of the list.
struct Unknown_Entry {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

void BGSStoryEventMember_ctor(Unknown_Entry* entry, uint32_t type, const char* name, const void* data);

// A BSTArray of entries on the heap allocator.
struct Unknown_Array {
    Unknown_Entry* Data() const { return static_cast<Unknown_Entry*>(allocator.data); }

    void Add(uint32_t type, const char* name, const void* value)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown_Entry));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            Unknown_Entry* slot = Data() + index;
            if (slot) {
                BGSStoryEventMember_ctor(slot, type, name, value);
            }
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern Unknown_Array BGSBribeNPCEvent_MemberArray;
extern const char str_R1[];
extern const char str_V1[];

// Adds the "Actor" and "Gold Value" entries to the list.
void BGSBribeNPCEvent_CreateMembers()
{
    BGSBribeNPCEvent_MemberArray.Add(0, "Actor", str_R1);
    BGSBribeNPCEvent_MemberArray.Add(3, "Gold Value", str_V1);
}
}   // namespace ns_BGSBribeNPCEvent_CreateMembers

// @f4 0x1407e9f50  shared/events/BGSMiscEvents.h:560
namespace ns_BGSCastMagicEvent_CreateMembers {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// One named entry of the table.
struct Unknown_Entry {
    const char* name;
    uint32_t unk08;
    const void* unk10;
};

void BGSStoryEventMember_ctor(Unknown_Entry* entry, uint32_t type, const char* name, const void* value);

extern const char str_R1[];
extern const char str_R2[];
extern const char str_L1[];
extern const char str_F1[];

// A BSTArray of entries on the heap allocator.
struct Unknown_Array {
    void Add(uint32_t type, const char* name, const void* value)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown_Entry));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            Unknown_Entry* slot = static_cast<Unknown_Entry*>(allocator.data) + index;
            if (slot) {
                BGSStoryEventMember_ctor(slot, type, name, value);
            }
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern Unknown_Array BGSCastMagicEvent_MemberArray;

// Fills the table with the Victim, Attacker, Location and Crime entries.
void BGSCastMagicEvent_CreateMembers()
{
    BGSCastMagicEvent_MemberArray.Add(0, "CastingActor", str_R1);
    BGSCastMagicEvent_MemberArray.Add(0, "SpellTarget", str_R2);
    BGSCastMagicEvent_MemberArray.Add(2, "Location", str_L1);
    BGSCastMagicEvent_MemberArray.Add(1, "SpellForm", str_F1);
}
}   // namespace ns_BGSCastMagicEvent_CreateMembers

// @f4 0x1407ea100  shared/events/BGSMiscEvents.h:54
namespace ns_BGSChangeLocationEvent_CreateMembers {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// One named entry of the table.
struct Unknown_Entry {
    const char* name;
    uint32_t unk08;
    const void* unk10;
};

void BGSStoryEventMember_ctor(Unknown_Entry* entry, uint32_t type, const char* name, const void* value);

extern const char str_R1[];
extern const char str_L1[];
extern const char str_L2[];

// A BSTArray of entries on the heap allocator.
struct Unknown_Array {
    void Add(uint32_t type, const char* name, const void* value)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown_Entry));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            Unknown_Entry* slot = static_cast<Unknown_Entry*>(allocator.data) + index;
            if (slot) {
                BGSStoryEventMember_ctor(slot, type, name, value);
            }
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern Unknown_Array BGSChangeLocationEvent_MemberArray;

// Fills the table with the Actor, Old Location and New Location entries.
void BGSChangeLocationEvent_CreateMembers()
{
    BGSChangeLocationEvent_MemberArray.Add(0, "Actor", str_R1);
    BGSChangeLocationEvent_MemberArray.Add(2, "Old Location", str_L1);
    BGSChangeLocationEvent_MemberArray.Add(2, "New Location", str_L2);
}
}   // namespace ns_BGSChangeLocationEvent_CreateMembers

// @f4 0x1407ea260  shared/events/BGSMiscEvents.h:68
namespace ns_BGSClearLocationEvent_CreateMembers {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// One 24-byte entry of the list.
struct Unknown_Entry {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

void BGSStoryEventMember_ctor(Unknown_Entry* entry, uint32_t type, const char* name, const void* data);

// A BSTArray of entries on the heap allocator.
struct Unknown_Array {
    Unknown_Entry* Data() const { return static_cast<Unknown_Entry*>(allocator.data); }

    void Add(uint32_t type, const char* name, const void* value)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown_Entry));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            Unknown_Entry* slot = Data() + index;
            if (slot) {
                BGSStoryEventMember_ctor(slot, type, name, value);
            }
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern Unknown_Array BGSClearLocationEvent_MemberArray;
extern const char str_L1[];

// Adds the "Location" entry to the list.
void BGSClearLocationEvent_CreateMembers()
{
    BGSClearLocationEvent_MemberArray.Add(2, "Location", str_L1);
}
}   // namespace ns_BGSClearLocationEvent_CreateMembers

// @f4 0x1407ea2e0  shared/events/BGSMiscEvents.h:219
namespace ns_BGSCraftItemEvent_CreateMembers {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// One named entry of the table.
struct Unknown_Entry {
    const char* name;
    uint32_t unk08;
    const void* unk10;
};

void BGSStoryEventMember_ctor(Unknown_Entry* entry, uint32_t type, const char* name, const void* value);

extern const char str_R1[];
extern const char str_L1[];
extern const char str_O1[];

// A BSTArray of entries on the heap allocator.
struct Unknown_Array {
    void Add(uint32_t type, const char* name, const void* value)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown_Entry));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            Unknown_Entry* slot = static_cast<Unknown_Entry*>(allocator.data) + index;
            if (slot) {
                BGSStoryEventMember_ctor(slot, type, name, value);
            }
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern Unknown_Array BGSCraftItemEvent_MemberArray;

// Fills the table with the Actor, Old Location and New Location entries.
void BGSCraftItemEvent_CreateMembers()
{
    BGSCraftItemEvent_MemberArray.Add(0, "Workbench", str_R1);
    BGSCraftItemEvent_MemberArray.Add(2, "BenchLocation", str_L1);
    BGSCraftItemEvent_MemberArray.Add(1, "CreatedObject", str_O1);
}
}   // namespace ns_BGSCraftItemEvent_CreateMembers

// @f4 0x1407ea650  shared/events/BGSMiscEvents.h:270
namespace ns_BGSCureEvent_CreateMembers {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// One 24-byte entry of the list.
struct Unknown_Entry {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

void BGSStoryEventMember_ctor(Unknown_Entry* entry, uint32_t type, const char* name, const void* data);

// A BSTArray of entries on the heap allocator.
struct Unknown_Array {
    Unknown_Entry* Data() const { return static_cast<Unknown_Entry*>(allocator.data); }

    void Add(uint32_t type, const char* name, const void* value)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown_Entry));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            Unknown_Entry* slot = Data() + index;
            if (slot) {
                BGSStoryEventMember_ctor(slot, type, name, value);
            }
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern Unknown_Array BGSCureEvent_MemberArray;
extern const char str_F1[];

// Adds the "Infection" entry to the list.
void BGSCureEvent_CreateMembers()
{
    BGSCureEvent_MemberArray.Add(1, "Infection", str_F1);
}
}   // namespace ns_BGSCureEvent_CreateMembers

// @f4 0x1407ea6d0  shared/events/BGSMiscEvents.h:112
namespace ns_BGSDialogueEvent_CreateMembers {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A named entry of the table.
struct Unknown_Item {
    void* unk00;
    void* unk08;
    void* unk10;
};

void BGSStoryEventMember_ctor(Unknown_Item* item, uint32_t type, const char* name, const uint32_t* value);

// A BSTArray of 24-byte entries on the heap allocator.
struct Unknown_Array {
    void Add(uint32_t type, const char* name, const uint32_t* value)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, 24);
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            Unknown_Item* item = static_cast<Unknown_Item*>(allocator.data) + index;
            if (item) {
                BGSStoryEventMember_ctor(item, type, name, value);
            }
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern Unknown_Array BGSDialogueEvent_MemberArray;
extern const uint32_t str_L1;
extern const uint32_t str_R1;
extern const uint32_t str_R2;

// Fills the table with its three entries: the location and the two actors.
void BGSDialogueEvent_CreateMembers()
{
    BGSDialogueEvent_MemberArray.Add(2, "Location", &str_L1);
    BGSDialogueEvent_MemberArray.Add(0, "Actor 1", &str_R1);
    BGSDialogueEvent_MemberArray.Add(0, "Actor 2", &str_R2);
}
}   // namespace ns_BGSDialogueEvent_CreateMembers

// @f4 0x1407ea820  shared/events/BGSMiscEvents.h:306
namespace ns_BGSDiscoverDeadBodyEvent_CreateMembers {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A named entry: a kind, a two-character code and a name.
struct Unknown_Entry {
    uint32_t kind;
    uint32_t code;
    void* name;
    uint32_t unk10;
};

Unknown_Entry* BGSStoryEventMember_ctor(Unknown_Entry* entry, uint32_t kind, const char* name, const char* code);

// A BSTArray of entries on the heap allocator.
struct Unknown_Array {
    Unknown_Entry* Data() const { return static_cast<Unknown_Entry*>(allocator.data); }

    void Add(uint32_t kind, const char* name, const char* code)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown_Entry));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            Unknown_Entry* entry = &Data()[index];
            if (entry) {
                BGSStoryEventMember_ctor(entry, kind, name, code);
            }
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern Unknown_Array BGSDiscoverDeadBodyEvent_MemberArray;
extern const char str_R1[];
extern const char str_R2[];
extern const char str_L1[];

// Fills the table of entries.
void BGSDiscoverDeadBodyEvent_CreateMembers()
{
    BGSDiscoverDeadBodyEvent_MemberArray.Add(0, "Actor", str_R1);
    BGSDiscoverDeadBodyEvent_MemberArray.Add(0, "Dead Actor", str_R2);
    BGSDiscoverDeadBodyEvent_MemberArray.Add(2, "Location", str_L1);
}
}   // namespace ns_BGSDiscoverDeadBodyEvent_CreateMembers

// @f4 0x1407eab70  shared/events/BGSMiscEvents.h:389
namespace ns_BGSFlatterNPCEvent_CreateMembers {
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
extern const void* BSTArrayBase_IAllocatorFunctor_vftable;
extern void* BGSFlatterNPCEvent_MemberArray;
extern uint32_t BGSFlatterNPCEvent_MemberArray_iAllocSize;
extern uint32_t BGSFlatterNPCEvent_MemberArray_iSize;

extern uint32_t BSTArrayBase_AddUninitialized(void* a1, void* a2, uint32_t a3, uint32_t a4);
extern void BGSStoryEventMember_ctor(void* a1, uint32_t a2, const char* a3, const char* a4);

struct Functor {
    const void* vftable;
    void* allocator;
};

void BGSFlatterNPCEvent_CreateMembers() {
    Functor functor;
    functor.vftable = &BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.allocator = &BGSFlatterNPCEvent_MemberArray;
    uint32_t idx = BSTArrayBase_AddUninitialized(&BGSFlatterNPCEvent_MemberArray_iSize, &functor, BGSFlatterNPCEvent_MemberArray_iAllocSize, 0x18);
    functor.vftable = &BSTArrayBase_IAllocatorFunctor_vftable;
    if (idx != 0xFFFFFFFF) {
        char* elem = static_cast<char*>(BGSFlatterNPCEvent_MemberArray) + static_cast<uint64_t>(idx) * 0x18;
        if (elem) {
            BGSStoryEventMember_ctor(elem, 0, "Actor", "R1");
        }
    }
}
}   // namespace ns_BGSFlatterNPCEvent_CreateMembers

// @f4 0x1407eabf0  shared/events/BGSMiscEvents.h:661
namespace ns_BGSHackTerminal_CreateMembers {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// One 24-byte entry of the list.
struct Unknown_Entry {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

void BGSStoryEventMember_ctor(Unknown_Entry* entry, uint32_t type, const char* name, const void* data);

// A BSTArray of entries on the heap allocator.
struct Unknown_Array {
    Unknown_Entry* Data() const { return static_cast<Unknown_Entry*>(allocator.data); }

    void Add(uint32_t type, const char* name, const void* value)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown_Entry));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            Unknown_Entry* slot = Data() + index;
            if (slot) {
                BGSStoryEventMember_ctor(slot, type, name, value);
            }
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern Unknown_Array BGSHackTerminal_MemberArray;
extern const char str_R1[];
extern const char str_V1[];

// Adds the "Computer" and "Success" entries to the list.
void BGSHackTerminal_CreateMembers()
{
    BGSHackTerminal_MemberArray.Add(0, "Computer", str_R1);
    BGSHackTerminal_MemberArray.Add(3, "Success", str_V1);
}
}   // namespace ns_BGSHackTerminal_CreateMembers

// @f4 0x1407eacf0  shared/events/BGSMiscEvents.h:130
namespace ns_BGSHelloEvent_CreateMembers {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A named entry of the table.
struct Unknown_Item {
    void* unk00;
    void* unk08;
    void* unk10;
};

void BGSStoryEventMember_ctor(Unknown_Item* item, uint32_t type, const char* name, const uint32_t* value);

// A BSTArray of 24-byte entries on the heap allocator.
struct Unknown_Array {
    void Add(uint32_t type, const char* name, const uint32_t* value)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, 24);
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            Unknown_Item* item = static_cast<Unknown_Item*>(allocator.data) + index;
            if (item) {
                BGSStoryEventMember_ctor(item, type, name, value);
            }
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern Unknown_Array BGSHelloEvent_MemberArray;
extern const uint32_t str_L1;
extern const uint32_t str_R1;
extern const uint32_t str_R2;

// Fills the table with its three entries: the location and the two actors.
void BGSHelloEvent_CreateMembers()
{
    BGSHelloEvent_MemberArray.Add(2, "Location", &str_L1);
    BGSHelloEvent_MemberArray.Add(0, "Actor 1", &str_R1);
    BGSHelloEvent_MemberArray.Add(0, "Actor 2", &str_R2);
}
}   // namespace ns_BGSHelloEvent_CreateMembers

// @f4 0x1407eae40  shared/events/BGSMiscEvents.h:321
namespace ns_BGSIncreaseLevelEvent_CreateMembers {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// One 24-byte entry of the list.
struct Unknown_Entry {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

void BGSStoryEventMember_ctor(Unknown_Entry* entry, uint32_t type, const char* name, const void* data);

// A BSTArray of entries on the heap allocator.
struct Unknown_Array {
    Unknown_Entry* Data() const { return static_cast<Unknown_Entry*>(allocator.data); }

    void Add(uint32_t type, const char* name, const void* value)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown_Entry));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            Unknown_Entry* slot = Data() + index;
            if (slot) {
                BGSStoryEventMember_ctor(slot, type, name, value);
            }
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern Unknown_Array BGSIncreaseLevelEvent_MemberArray;
extern const char str_V1[];

// Adds the "New Level" entry to the list.
void BGSIncreaseLevelEvent_CreateMembers()
{
    BGSIncreaseLevelEvent_MemberArray.Add(3, "New Level", str_V1);
}
}   // namespace ns_BGSIncreaseLevelEvent_CreateMembers

// @f4 0x1407eaec0  shared/events/BGSMiscEvents.h:254
namespace ns_BGSInfectionEvent_CreateMembers {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// One 24-byte entry of the list.
struct Unknown_Entry {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

void BGSStoryEventMember_ctor(Unknown_Entry* entry, uint32_t type, const char* name, const void* data);

// A BSTArray of entries on the heap allocator.
struct Unknown_Array {
    Unknown_Entry* Data() const { return static_cast<Unknown_Entry*>(allocator.data); }

    void Add(uint32_t type, const char* name, const void* value)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown_Entry));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            Unknown_Entry* slot = Data() + index;
            if (slot) {
                BGSStoryEventMember_ctor(slot, type, name, value);
            }
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern Unknown_Array BGSInfectionEvent_MemberArray;
extern const char str_R1[];
extern const char str_F1[];

// Adds the "Transmitting Actor" and "Infection" entries to the list.
void BGSInfectionEvent_CreateMembers()
{
    BGSInfectionEvent_MemberArray.Add(0, "Transmitting Actor", str_R1);
    BGSInfectionEvent_MemberArray.Add(1, "Infection", str_F1);
}
}   // namespace ns_BGSInfectionEvent_CreateMembers

// @f4 0x1407eafc0  shared/events/BGSMiscEvents.h:357
namespace ns_BGSIntimidateNPCEvent_CreateMembers {
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
extern const void* BSTArrayBase_IAllocatorFunctor_vftable;
extern void* BGSIntimidateNPCEvent_MemberArray;
extern uint32_t BGSIntimidateNPCEvent_MemberArray_iAllocSize;
extern uint32_t BGSIntimidateNPCEvent_MemberArray_iSize;

extern uint32_t BSTArrayBase_AddUninitialized(void* a1, void* a2, uint32_t a3, uint32_t a4);
extern void BGSStoryEventMember_ctor(void* a1, uint32_t a2, const char* a3, const char* a4);

struct Functor {
    const void* vftable;
    void* allocator;
};

void BGSIntimidateNPCEvent_CreateMembers() {
    Functor functor;
    functor.vftable = &BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.allocator = &BGSIntimidateNPCEvent_MemberArray;
    uint32_t idx = BSTArrayBase_AddUninitialized(&BGSIntimidateNPCEvent_MemberArray_iSize, &functor, BGSIntimidateNPCEvent_MemberArray_iAllocSize, 0x18);
    functor.vftable = &BSTArrayBase_IAllocatorFunctor_vftable;
    if (idx != 0xFFFFFFFF) {
        char* elem = static_cast<char*>(BGSIntimidateNPCEvent_MemberArray) + static_cast<uint64_t>(idx) * 0x18;
        if (elem) {
            BGSStoryEventMember_ctor(elem, 0, "Actor", "R1");
        }
    }
}
}   // namespace ns_BGSIntimidateNPCEvent_CreateMembers

// @f4 0x1407eb040  shared/events/BGSMiscEvents.h:645
namespace ns_BGSIronSights_CreateMembers {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// One 24-byte entry of the list.
struct Unknown_Entry {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

void BGSStoryEventMember_ctor(Unknown_Entry* entry, uint32_t type, const char* name, const void* data);

// A BSTArray of entries on the heap allocator.
struct Unknown_Array {
    Unknown_Entry* Data() const { return static_cast<Unknown_Entry*>(allocator.data); }

    void Add(uint32_t type, const char* name, const void* value)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown_Entry));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            Unknown_Entry* slot = Data() + index;
            if (slot) {
                BGSStoryEventMember_ctor(slot, type, name, value);
            }
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern Unknown_Array BGSIronSights_MemberArray;
extern const char str_R1[];
extern const char str_F1[];

// Adds the "Actor in IronSights" and "Weapon Aimed" entries to the list.
void BGSIronSights_CreateMembers()
{
    BGSIronSights_MemberArray.Add(0, "Actor in IronSights", str_R1);
    BGSIronSights_MemberArray.Add(1, "Weapon Aimed", str_F1);
}
}   // namespace ns_BGSIronSights_CreateMembers

// @f4 0x1407eb300  shared/events/BGSMiscEvents.h:590
namespace ns_BGSLocationLoadedStoryEvent_CreateMembers {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// One 24-byte entry of the list.
struct Unknown_Entry {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

void BGSStoryEventMember_ctor(Unknown_Entry* entry, uint32_t type, const char* name, const void* data);

// A BSTArray of entries on the heap allocator.
struct Unknown_Array {
    Unknown_Entry* Data() const { return static_cast<Unknown_Entry*>(allocator.data); }

    void Add(uint32_t type, const char* name, const void* value)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown_Entry));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            Unknown_Entry* slot = Data() + index;
            if (slot) {
                BGSStoryEventMember_ctor(slot, type, name, value);
            }
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern Unknown_Array BGSLocationLoadedStoryEvent_MemberArray;
extern const char str_L1[];

// Adds the "Location" entry to the list.
void BGSLocationLoadedStoryEvent_CreateMembers()
{
    BGSLocationLoadedStoryEvent_MemberArray.Add(2, "Location", str_L1);
}
}   // namespace ns_BGSLocationLoadedStoryEvent_CreateMembers

// @f4 0x1407eb380  shared/events/BGSMiscEvents.h:287
namespace ns_BGSNewVoicePowerEvent_CreateMembers {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// One 24-byte entry of the list.
struct Unknown_Entry {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

void BGSStoryEventMember_ctor(Unknown_Entry* entry, uint32_t type, const char* name, const void* data);

// A BSTArray of entries on the heap allocator.
struct Unknown_Array {
    Unknown_Entry* Data() const { return static_cast<Unknown_Entry*>(allocator.data); }

    void Add(uint32_t type, const char* name, const void* value)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown_Entry));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            Unknown_Entry* slot = Data() + index;
            if (slot) {
                BGSStoryEventMember_ctor(slot, type, name, value);
            }
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern Unknown_Array BGSNewVoicePowerEvent_MemberArray;
extern const char str_R1[];
extern const char str_F1[];

// Adds the "Actor" and "Voice Power" entries to the list.
void BGSNewVoicePowerEvent_CreateMembers()
{
    BGSNewVoicePowerEvent_MemberArray.Add(0, "Actor", str_R1);
    BGSNewVoicePowerEvent_MemberArray.Add(1, "Voice Power", str_F1);
}
}   // namespace ns_BGSNewVoicePowerEvent_CreateMembers

// @f4 0x1407eb580  shared/events/BGSMiscEvents.h:426
namespace ns_BGSPayFine_CreateMembers {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// One named entry of the table.
struct Unknown_Entry {
    const char* name;
    uint32_t unk08;
    const void* unk10;
};

void BGSStoryEventMember_ctor(Unknown_Entry* entry, uint32_t type, const char* name, const void* value);

extern const char str_R1[];
extern const char str_R2[];
extern const char str_F1[];
extern const char str_V1[];

// A BSTArray of entries on the heap allocator.
struct Unknown_Array {
    void Add(uint32_t type, const char* name, const void* value)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown_Entry));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            Unknown_Entry* slot = static_cast<Unknown_Entry*>(allocator.data) + index;
            if (slot) {
                BGSStoryEventMember_ctor(slot, type, name, value);
            }
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern Unknown_Array BGSPayFine_MemberArray;

// Fills the table with the Victim, Attacker, Location and Crime entries.
void BGSPayFine_CreateMembers()
{
    BGSPayFine_MemberArray.Add(0, "hCriminal", str_R1);
    BGSPayFine_MemberArray.Add(0, "hGuard", str_R2);
    BGSPayFine_MemberArray.Add(1, "pCrimeGroup", str_F1);
    BGSPayFine_MemberArray.Add(3, "Crime Gold", str_V1);
}
}   // namespace ns_BGSPayFine_CreateMembers

// @f4 0x1407eb730  shared/events/BGSMiscEvents.h:237
namespace ns_BGSPickLockEvent_CreateMembers {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A named entry: a kind, a two-character code and a name.
struct Unknown_Entry {
    uint32_t kind;
    uint32_t code;
    void* name;
    uint32_t unk10;
};

Unknown_Entry* BGSStoryEventMember_ctor(Unknown_Entry* entry, uint32_t kind, const char* name, const char* code);

// A BSTArray of entries on the heap allocator.
struct Unknown_Array {
    Unknown_Entry* Data() const { return static_cast<Unknown_Entry*>(allocator.data); }

    void Add(uint32_t kind, const char* name, const char* code)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown_Entry));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            Unknown_Entry* entry = &Data()[index];
            if (entry) {
                BGSStoryEventMember_ctor(entry, kind, name, code);
            }
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern Unknown_Array BGSPickLockEvent_MemberArray;
extern const char str_R1[];
extern const char str_R2[];
extern const char str_V1[];

// Fills the table of entries.
void BGSPickLockEvent_CreateMembers()
{
    BGSPickLockEvent_MemberArray.Add(0, "Actor", str_R1);
    BGSPickLockEvent_MemberArray.Add(0, "Lock Object", str_R2);
    BGSPickLockEvent_MemberArray.Add(3, "Is Crime", str_V1);
}
}   // namespace ns_BGSPickLockEvent_CreateMembers

// @f4 0x1407eb880  shared/events/BGSMiscEvents.h:676
namespace ns_BGSPickPocket_CreateMembers {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// One 24-byte entry of the list.
struct Unknown_Entry {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

void BGSStoryEventMember_ctor(Unknown_Entry* entry, uint32_t type, const char* name, const void* data);

// A BSTArray of entries on the heap allocator.
struct Unknown_Array {
    Unknown_Entry* Data() const { return static_cast<Unknown_Entry*>(allocator.data); }

    void Add(uint32_t type, const char* name, const void* value)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown_Entry));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            Unknown_Entry* slot = Data() + index;
            if (slot) {
                BGSStoryEventMember_ctor(slot, type, name, value);
            }
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern Unknown_Array BGSPickPocket_MemberArray;
extern const char str_R1[];
extern const char str_V1[];

// Adds the "Target" and "Success" entries to the list.
void BGSPickPocket_CreateMembers()
{
    BGSPickPocket_MemberArray.Add(0, "Target", str_R1);
    BGSPickPocket_MemberArray.Add(3, "Success", str_V1);
}
}   // namespace ns_BGSPickPocket_CreateMembers

// @f4 0x1407eb980  shared/events/BGSMiscEvents.h:406
namespace ns_BGSPlayerGetsFavorEvent_CreateMembers {
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
extern const void* BSTArrayBase_IAllocatorFunctor_vftable;
extern void* BGSPlayerGetsFavorEvent_MemberArray;
extern uint32_t BGSPlayerGetsFavorEvent_MemberArray_iAllocSize;
extern uint32_t BGSPlayerGetsFavorEvent_MemberArray_iSize;

extern uint32_t BSTArrayBase_AddUninitialized(void* a1, void* a2, uint32_t a3, uint32_t a4);
extern void BGSStoryEventMember_ctor(void* a1, uint32_t a2, const char* a3, const char* a4);

struct Functor {
    const void* vftable;
    void* allocator;
};

void BGSPlayerGetsFavorEvent_CreateMembers() {
    Functor functor;
    functor.vftable = &BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.allocator = &BGSPlayerGetsFavorEvent_MemberArray;
    uint32_t idx = BSTArrayBase_AddUninitialized(&BGSPlayerGetsFavorEvent_MemberArray_iSize, &functor, BGSPlayerGetsFavorEvent_MemberArray_iAllocSize, 0x18);
    functor.vftable = &BSTArrayBase_IAllocatorFunctor_vftable;
    if (idx != 0xFFFFFFFF) {
        char* elem = static_cast<char*>(BGSPlayerGetsFavorEvent_MemberArray) + static_cast<uint64_t>(idx) * 0x18;
        if (elem) {
            BGSStoryEventMember_ctor(elem, 0, "Actor", "R1");
        }
    }
}
}   // namespace ns_BGSPlayerGetsFavorEvent_CreateMembers

// @f4 0x1407eba00  shared/events/BGSMiscEvents.h:341
namespace ns_BGSRelationshipChangeRankEvent_CreateMembers {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// One named entry of the table.
struct Unknown_Entry {
    const char* name;
    uint32_t unk08;
    const void* unk10;
};

void BGSStoryEventMember_ctor(Unknown_Entry* entry, uint32_t type, const char* name, const void* value);

extern const char str_R1[];
extern const char str_R2[];
extern const char str_V1[];
extern const char str_V2[];

// A BSTArray of entries on the heap allocator.
struct Unknown_Array {
    void Add(uint32_t type, const char* name, const void* value)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown_Entry));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            Unknown_Entry* slot = static_cast<Unknown_Entry*>(allocator.data) + index;
            if (slot) {
                BGSStoryEventMember_ctor(slot, type, name, value);
            }
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern Unknown_Array BGSRelationshipChangeRankEvent_MemberArray;

// Fills the table with the Victim, Attacker, Location and Crime entries.
void BGSRelationshipChangeRankEvent_CreateMembers()
{
    BGSRelationshipChangeRankEvent_MemberArray.Add(0, "NPC 1", str_R1);
    BGSRelationshipChangeRankEvent_MemberArray.Add(0, "NPC 2", str_R2);
    BGSRelationshipChangeRankEvent_MemberArray.Add(3, "Old Relationship", str_V1);
    BGSRelationshipChangeRankEvent_MemberArray.Add(3, "New Relationship", str_V2);
}
}   // namespace ns_BGSRelationshipChangeRankEvent_CreateMembers

// @f4 0x1407ec250  shared/events/BGSMiscEvents.h:575
namespace ns_BGSStartQuestEvent_CreateMembers {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// One 24-byte entry of the list.
struct Unknown_Entry {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

void BGSStoryEventMember_ctor(Unknown_Entry* entry, uint32_t type, const char* name, const void* data);

// A BSTArray of entries on the heap allocator.
struct Unknown_Array {
    Unknown_Entry* Data() const { return static_cast<Unknown_Entry*>(allocator.data); }

    void Add(uint32_t type, const char* name, const void* value)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown_Entry));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            Unknown_Entry* slot = Data() + index;
            if (slot) {
                BGSStoryEventMember_ctor(slot, type, name, value);
            }
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern Unknown_Array BGSStartQuestEvent_MemberArray;
extern const char str_Q1[];

// Adds the "Quest" entry to the list.
void BGSStartQuestEvent_CreateMembers()
{
    BGSStartQuestEvent_MemberArray.Add(1, "Quest", str_Q1);
}
}   // namespace ns_BGSStartQuestEvent_CreateMembers

// @f4 0x1407ec2d0  shared/events/BGSMiscEvents.h:499
namespace ns_BGSTrespassEvent_CreateMembers {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// One named entry of the table.
struct Unknown_Entry {
    const char* name;
    uint32_t unk08;
    const void* unk10;
};

void BGSStoryEventMember_ctor(Unknown_Entry* entry, uint32_t type, const char* name, const void* value);

extern const char str_R1[];
extern const char str_R2[];
extern const char str_L1[];
extern const char str_V1[];

// A BSTArray of entries on the heap allocator.
struct Unknown_Array {
    void Add(uint32_t type, const char* name, const void* value)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown_Entry));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            Unknown_Entry* slot = static_cast<Unknown_Entry*>(allocator.data) + index;
            if (slot) {
                BGSStoryEventMember_ctor(slot, type, name, value);
            }
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern Unknown_Array BGSTrespassEvent_MemberArray;

// Fills the table with the Victim, Attacker, Location and Crime entries.
void BGSTrespassEvent_CreateMembers()
{
    BGSTrespassEvent_MemberArray.Add(0, "Victim", str_R1);
    BGSTrespassEvent_MemberArray.Add(0, "Trespasser", str_R2);
    BGSTrespassEvent_MemberArray.Add(2, "Location", str_L1);
    BGSTrespassEvent_MemberArray.Add(3, "Crime", str_V1);
}
}   // namespace ns_BGSTrespassEvent_CreateMembers

// @f4 0x142a698d0  shared/events/BGSMiscEvents.cpp:109
namespace ns_init_BGSAddToPlayerInventoryEvent_MemberArray {
extern unsigned char BGSAddToPlayerInventoryEvent_MemberArray[];
extern unsigned char BGSAddToPlayerInventoryEvent_MemberArray_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSAddToPlayerInventoryEvent_MemberArray();

void init_BGSAddToPlayerInventoryEvent_MemberArray()
{
    BSTArrayHeapAllocator_ctor(BGSAddToPlayerInventoryEvent_MemberArray);
    BSTArrayBase_ctor(BGSAddToPlayerInventoryEvent_MemberArray_iSize);
    atexit_atonexit(atexit_BGSAddToPlayerInventoryEvent_MemberArray);
}
}   // namespace ns_init_BGSAddToPlayerInventoryEvent_MemberArray

// @f4 0x142a69900  shared/events/BGSMiscEvents.cpp:393
namespace ns_init_BGSArrestEvent_MemberArray {
extern unsigned char BGSArrestEvent_MemberArray[];
extern unsigned char BGSArrestEvent_MemberArray_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSArrestEvent_MemberArray();

void init_BGSArrestEvent_MemberArray()
{
    BSTArrayHeapAllocator_ctor(BGSArrestEvent_MemberArray);
    BSTArrayBase_ctor(BGSArrestEvent_MemberArray_iSize);
    atexit_atonexit(atexit_BGSArrestEvent_MemberArray);
}
}   // namespace ns_init_BGSArrestEvent_MemberArray

// @f4 0x142a69930  shared/events/BGSMiscEvents.cpp:460
extern unsigned char BGSAttractionObject_MemberArray[];
extern unsigned char BGSAttractionObject_MemberArray_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSAttractionObject_MemberArray();

void init_BGSAttractionObject_MemberArray()
{
    BSTArrayHeapAllocator_ctor(BGSAttractionObject_MemberArray);
    BSTArrayBase_ctor(BGSAttractionObject_MemberArray_iSize);
    atexit_atonexit(atexit_BGSAttractionObject_MemberArray);
}

// @f4 0x142a69960  shared/events/BGSMiscEvents.cpp:264
namespace ns_init_BGSBribeNPCEvent_MemberArray {
extern unsigned char BGSBribeNPCEvent_MemberArray[];
extern unsigned char BGSBribeNPCEvent_MemberArray_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSBribeNPCEvent_MemberArray();

void init_BGSBribeNPCEvent_MemberArray()
{
    BSTArrayHeapAllocator_ctor(BGSBribeNPCEvent_MemberArray);
    BSTArrayBase_ctor(BGSBribeNPCEvent_MemberArray_iSize);
    atexit_atonexit(atexit_BGSBribeNPCEvent_MemberArray);
}
}   // namespace ns_init_BGSBribeNPCEvent_MemberArray

// @f4 0x142a69990  shared/events/BGSMiscEvents.cpp:409
namespace ns_init_BGSCastMagicEvent_MemberArray {
extern unsigned char BGSCastMagicEvent_MemberArray[];
extern unsigned char BGSCastMagicEvent_MemberArray_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSCastMagicEvent_MemberArray();

void init_BGSCastMagicEvent_MemberArray()
{
    BSTArrayHeapAllocator_ctor(BGSCastMagicEvent_MemberArray);
    BSTArrayBase_ctor(BGSCastMagicEvent_MemberArray_iSize);
    atexit_atonexit(atexit_BGSCastMagicEvent_MemberArray);
}
}   // namespace ns_init_BGSCastMagicEvent_MemberArray

// @f4 0x142a699c0  shared/events/BGSMiscEvents.cpp:17
namespace ns_init_BGSChangeLocationEvent_MemberArray {
extern unsigned char BGSChangeLocationEvent_MemberArray[];
extern unsigned char BGSChangeLocationEvent_MemberArray_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSChangeLocationEvent_MemberArray();

void init_BGSChangeLocationEvent_MemberArray()
{
    BSTArrayHeapAllocator_ctor(BGSChangeLocationEvent_MemberArray);
    BSTArrayBase_ctor(BGSChangeLocationEvent_MemberArray_iSize);
    atexit_atonexit(atexit_BGSChangeLocationEvent_MemberArray);
}
}   // namespace ns_init_BGSChangeLocationEvent_MemberArray

// @f4 0x142a699f0  shared/events/BGSMiscEvents.cpp:34
namespace ns_init_BGSClearLocationEvent_MemberArray {
extern unsigned char BGSClearLocationEvent_MemberArray[];
extern unsigned char BGSClearLocationEvent_MemberArray_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSClearLocationEvent_MemberArray();

void init_BGSClearLocationEvent_MemberArray()
{
    BSTArrayHeapAllocator_ctor(BGSClearLocationEvent_MemberArray);
    BSTArrayBase_ctor(BGSClearLocationEvent_MemberArray_iSize);
    atexit_atonexit(atexit_BGSClearLocationEvent_MemberArray);
}
}   // namespace ns_init_BGSClearLocationEvent_MemberArray

// @f4 0x142a69a20  shared/events/BGSMiscEvents.cpp:150
namespace ns_init_BGSCraftItemEvent_MemberArray {
extern unsigned char BGSCraftItemEvent_MemberArray[];
extern unsigned char BGSCraftItemEvent_MemberArray_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSCraftItemEvent_MemberArray();

void init_BGSCraftItemEvent_MemberArray()
{
    BSTArrayHeapAllocator_ctor(BGSCraftItemEvent_MemberArray);
    BSTArrayBase_ctor(BGSCraftItemEvent_MemberArray_iSize);
    atexit_atonexit(atexit_BGSCraftItemEvent_MemberArray);
}
}   // namespace ns_init_BGSCraftItemEvent_MemberArray

// @f4 0x142a69a50  shared/events/BGSMiscEvents.cpp:374
namespace ns_init_BGSCrimeGoldEvent_MemberArray {
extern unsigned char BGSCrimeGoldEvent_MemberArray[];
extern unsigned char BGSCrimeGoldEvent_MemberArray_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSCrimeGoldEvent_MemberArray();

void init_BGSCrimeGoldEvent_MemberArray()
{
    BSTArrayHeapAllocator_ctor(BGSCrimeGoldEvent_MemberArray);
    BSTArrayBase_ctor(BGSCrimeGoldEvent_MemberArray_iSize);
    atexit_atonexit(atexit_BGSCrimeGoldEvent_MemberArray);
}
}   // namespace ns_init_BGSCrimeGoldEvent_MemberArray

// @f4 0x142a69a80  shared/events/BGSMiscEvents.cpp:191
namespace ns_init_BGSCureEvent_MemberArray {
extern unsigned char BGSCureEvent_MemberArray[];
extern unsigned char BGSCureEvent_MemberArray_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSCureEvent_MemberArray();

void init_BGSCureEvent_MemberArray()
{
    BSTArrayHeapAllocator_ctor(BGSCureEvent_MemberArray);
    BSTArrayBase_ctor(BGSCureEvent_MemberArray_iSize);
    atexit_atonexit(atexit_BGSCureEvent_MemberArray);
}
}   // namespace ns_init_BGSCureEvent_MemberArray

// @f4 0x142a69ab0  shared/events/BGSMiscEvents.cpp:65
extern unsigned char BGSDialogueEvent_MemberArray[];
extern unsigned char BGSDialogueEvent_MemberArray_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSDialogueEvent_MemberArray();

void init_BGSDialogueEvent_MemberArray()
{
    BSTArrayHeapAllocator_ctor(BGSDialogueEvent_MemberArray);
    BSTArrayBase_ctor(BGSDialogueEvent_MemberArray_iSize);
    atexit_atonexit(atexit_BGSDialogueEvent_MemberArray);
}

// @f4 0x142a69ae0  shared/events/BGSMiscEvents.cpp:214
namespace ns_init_BGSDiscoverDeadBodyEvent_MemberArray {
extern unsigned char BGSDiscoverDeadBodyEvent_MemberArray[];
extern unsigned char BGSDiscoverDeadBodyEvent_MemberArray_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSDiscoverDeadBodyEvent_MemberArray();

void init_BGSDiscoverDeadBodyEvent_MemberArray()
{
    BSTArrayHeapAllocator_ctor(BGSDiscoverDeadBodyEvent_MemberArray);
    BSTArrayBase_ctor(BGSDiscoverDeadBodyEvent_MemberArray_iSize);
    atexit_atonexit(atexit_BGSDiscoverDeadBodyEvent_MemberArray);
}
}   // namespace ns_init_BGSDiscoverDeadBodyEvent_MemberArray

// @f4 0x142a69b10  shared/events/BGSMiscEvents.cpp:345
namespace ns_init_BGSEscapeJailEvent_MemberArray {
extern unsigned char BGSEscapeJailEvent_MemberArray[];
extern unsigned char BGSEscapeJailEvent_MemberArray_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSEscapeJailEvent_MemberArray();

void init_BGSEscapeJailEvent_MemberArray()
{
    BSTArrayHeapAllocator_ctor(BGSEscapeJailEvent_MemberArray);
    BSTArrayBase_ctor(BGSEscapeJailEvent_MemberArray_iSize);
    atexit_atonexit(atexit_BGSEscapeJailEvent_MemberArray);
}
}   // namespace ns_init_BGSEscapeJailEvent_MemberArray

// @f4 0x142a69b40  shared/events/BGSMiscEvents.cpp:96
namespace ns_init_BGSFavorEvent_MemberArray {
extern unsigned char BGSFavorEvent_MemberArray[];
extern unsigned char BGSFavorEvent_MemberArray_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSFavorEvent_MemberArray();

void init_BGSFavorEvent_MemberArray()
{
    BSTArrayHeapAllocator_ctor(BGSFavorEvent_MemberArray);
    BSTArrayBase_ctor(BGSFavorEvent_MemberArray_iSize);
    atexit_atonexit(atexit_BGSFavorEvent_MemberArray);
}
}   // namespace ns_init_BGSFavorEvent_MemberArray

// @f4 0x142a69b70  shared/events/BGSMiscEvents.cpp:277
namespace ns_init_BGSFlatterNPCEvent_MemberArray {
extern unsigned char BGSFlatterNPCEvent_MemberArray[];
extern unsigned char BGSFlatterNPCEvent_MemberArray_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSFlatterNPCEvent_MemberArray();

void init_BGSFlatterNPCEvent_MemberArray()
{
    BSTArrayHeapAllocator_ctor(BGSFlatterNPCEvent_MemberArray);
    BSTArrayBase_ctor(BGSFlatterNPCEvent_MemberArray_iSize);
    atexit_atonexit(atexit_BGSFlatterNPCEvent_MemberArray);
}
}   // namespace ns_init_BGSFlatterNPCEvent_MemberArray

// @f4 0x142a69ba0  shared/events/BGSMiscEvents.cpp:491
namespace ns_init_BGSHackTerminal_MemberArray {
extern unsigned char BGSHackTerminal_MemberArray[];
extern unsigned char BGSHackTerminal_MemberArray_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSHackTerminal_MemberArray();

void init_BGSHackTerminal_MemberArray()
{
    BSTArrayHeapAllocator_ctor(BGSHackTerminal_MemberArray);
    BSTArrayBase_ctor(BGSHackTerminal_MemberArray_iSize);
    atexit_atonexit(atexit_BGSHackTerminal_MemberArray);
}
}   // namespace ns_init_BGSHackTerminal_MemberArray

// @f4 0x142a69bd0  shared/events/BGSMiscEvents.cpp:80
namespace ns_init_BGSHelloEvent_MemberArray {
extern unsigned char BGSHelloEvent_MemberArray[];
extern unsigned char BGSHelloEvent_MemberArray_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSHelloEvent_MemberArray();

void init_BGSHelloEvent_MemberArray()
{
    BSTArrayHeapAllocator_ctor(BGSHelloEvent_MemberArray);
    BSTArrayBase_ctor(BGSHelloEvent_MemberArray_iSize);
    atexit_atonexit(atexit_BGSHelloEvent_MemberArray);
}
}   // namespace ns_init_BGSHelloEvent_MemberArray

// @f4 0x142a69c00  shared/events/BGSMiscEvents.cpp:228
namespace ns_init_BGSIncreaseLevelEvent_MemberArray {
extern unsigned char BGSIncreaseLevelEvent_MemberArray[];
extern unsigned char BGSIncreaseLevelEvent_MemberArray_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSIncreaseLevelEvent_MemberArray();

void init_BGSIncreaseLevelEvent_MemberArray()
{
    BSTArrayHeapAllocator_ctor(BGSIncreaseLevelEvent_MemberArray);
    BSTArrayBase_ctor(BGSIncreaseLevelEvent_MemberArray_iSize);
    atexit_atonexit(atexit_BGSIncreaseLevelEvent_MemberArray);
}
}   // namespace ns_init_BGSIncreaseLevelEvent_MemberArray

// @f4 0x142a69c30  shared/events/BGSMiscEvents.cpp:179
extern unsigned char BGSInfectionEvent_MemberArray[];
extern unsigned char BGSInfectionEvent_MemberArray_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSInfectionEvent_MemberArray();

void init_BGSInfectionEvent_MemberArray()
{
    BSTArrayHeapAllocator_ctor(BGSInfectionEvent_MemberArray);
    BSTArrayBase_ctor(BGSInfectionEvent_MemberArray_iSize);
    atexit_atonexit(atexit_BGSInfectionEvent_MemberArray);
}

// @f4 0x142a69c60  shared/events/BGSMiscEvents.cpp:254
namespace ns_init_BGSIntimidateNPCEvent_MemberArray {
extern unsigned char BGSIntimidateNPCEvent_MemberArray[];
extern unsigned char BGSIntimidateNPCEvent_MemberArray_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSIntimidateNPCEvent_MemberArray();

void init_BGSIntimidateNPCEvent_MemberArray()
{
    BSTArrayHeapAllocator_ctor(BGSIntimidateNPCEvent_MemberArray);
    BSTArrayBase_ctor(BGSIntimidateNPCEvent_MemberArray_iSize);
    atexit_atonexit(atexit_BGSIntimidateNPCEvent_MemberArray);
}
}   // namespace ns_init_BGSIntimidateNPCEvent_MemberArray

// @f4 0x142a69c90  shared/events/BGSMiscEvents.cpp:478
namespace ns_init_BGSIronSights_MemberArray {
extern unsigned char BGSIronSights_MemberArray[];
extern unsigned char BGSIronSights_MemberArray_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSIronSights_MemberArray();

void init_BGSIronSights_MemberArray()
{
    BSTArrayHeapAllocator_ctor(BGSIronSights_MemberArray);
    BSTArrayBase_ctor(BGSIronSights_MemberArray_iSize);
    atexit_atonexit(atexit_BGSIronSights_MemberArray);
}
}   // namespace ns_init_BGSIronSights_MemberArray

// @f4 0x142a69cc0  shared/events/BGSMiscEvents.cpp:315
namespace ns_init_BGSJailEvent_MemberArray {
extern unsigned char BGSJailEvent_MemberArray[];
extern unsigned char BGSJailEvent_MemberArray_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSJailEvent_MemberArray();

void init_BGSJailEvent_MemberArray()
{
    BSTArrayHeapAllocator_ctor(BGSJailEvent_MemberArray);
    BSTArrayBase_ctor(BGSJailEvent_MemberArray_iSize);
    atexit_atonexit(atexit_BGSJailEvent_MemberArray);
}
}   // namespace ns_init_BGSJailEvent_MemberArray

// @f4 0x142a69cf0  shared/events/BGSMiscEvents.cpp:438
namespace ns_init_BGSLocationLoadedStoryEvent_MemberArray {
extern unsigned char BGSLocationLoadedStoryEvent_MemberArray[];
extern unsigned char BGSLocationLoadedStoryEvent_MemberArray_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSLocationLoadedStoryEvent_MemberArray();

void init_BGSLocationLoadedStoryEvent_MemberArray()
{
    BSTArrayHeapAllocator_ctor(BGSLocationLoadedStoryEvent_MemberArray);
    BSTArrayBase_ctor(BGSLocationLoadedStoryEvent_MemberArray_iSize);
    atexit_atonexit(atexit_BGSLocationLoadedStoryEvent_MemberArray);
}
}   // namespace ns_init_BGSLocationLoadedStoryEvent_MemberArray

// @f4 0x142a69d20  shared/events/BGSMiscEvents.cpp:201
namespace ns_init_BGSNewVoicePowerEvent_MemberArray {
extern unsigned char BGSNewVoicePowerEvent_MemberArray[];
extern unsigned char BGSNewVoicePowerEvent_MemberArray_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSNewVoicePowerEvent_MemberArray();

void init_BGSNewVoicePowerEvent_MemberArray()
{
    BSTArrayHeapAllocator_ctor(BGSNewVoicePowerEvent_MemberArray);
    BSTArrayBase_ctor(BGSNewVoicePowerEvent_MemberArray_iSize);
    atexit_atonexit(atexit_BGSNewVoicePowerEvent_MemberArray);
}
}   // namespace ns_init_BGSNewVoicePowerEvent_MemberArray

// @f4 0x142a69d50  shared/events/BGSMiscEvents.cpp:425
namespace ns_init_BGSOnActorAttachEvent_MemberArray {
extern unsigned char BGSOnActorAttachEvent_MemberArray[];
extern unsigned char BGSOnActorAttachEvent_MemberArray_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSOnActorAttachEvent_MemberArray();

void init_BGSOnActorAttachEvent_MemberArray()
{
    BSTArrayHeapAllocator_ctor(BGSOnActorAttachEvent_MemberArray);
    BSTArrayBase_ctor(BGSOnActorAttachEvent_MemberArray_iSize);
    atexit_atonexit(atexit_BGSOnActorAttachEvent_MemberArray);
}
}   // namespace ns_init_BGSOnActorAttachEvent_MemberArray

// @f4 0x142a69d80  shared/events/BGSMiscEvents.cpp:298
namespace ns_init_BGSPayFine_MemberArray {
extern unsigned char BGSPayFine_MemberArray[];
extern unsigned char BGSPayFine_MemberArray_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSPayFine_MemberArray();

void init_BGSPayFine_MemberArray()
{
    BSTArrayHeapAllocator_ctor(BGSPayFine_MemberArray);
    BSTArrayBase_ctor(BGSPayFine_MemberArray_iSize);
    atexit_atonexit(atexit_BGSPayFine_MemberArray);
}
}   // namespace ns_init_BGSPayFine_MemberArray

// @f4 0x142a69db0  shared/events/BGSMiscEvents.cpp:165
extern unsigned char BGSPickLockEvent_MemberArray[];
extern unsigned char BGSPickLockEvent_MemberArray_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSPickLockEvent_MemberArray();

void init_BGSPickLockEvent_MemberArray()
{
    BSTArrayHeapAllocator_ctor(BGSPickLockEvent_MemberArray);
    BSTArrayBase_ctor(BGSPickLockEvent_MemberArray_iSize);
    atexit_atonexit(atexit_BGSPickLockEvent_MemberArray);
}

// @f4 0x142a69de0  shared/events/BGSMiscEvents.cpp:503
namespace ns_init_BGSPickPocket_MemberArray {
extern unsigned char BGSPickPocket_MemberArray[];
extern unsigned char BGSPickPocket_MemberArray_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSPickPocket_MemberArray();

void init_BGSPickPocket_MemberArray()
{
    BSTArrayHeapAllocator_ctor(BGSPickPocket_MemberArray);
    BSTArrayBase_ctor(BGSPickPocket_MemberArray_iSize);
    atexit_atonexit(atexit_BGSPickPocket_MemberArray);
}
}   // namespace ns_init_BGSPickPocket_MemberArray

// @f4 0x142a69e10  shared/events/BGSMiscEvents.cpp:288
namespace ns_init_BGSPlayerGetsFavorEvent_MemberArray {
extern unsigned char BGSPlayerGetsFavorEvent_MemberArray[];
extern unsigned char BGSPlayerGetsFavorEvent_MemberArray_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSPlayerGetsFavorEvent_MemberArray();

void init_BGSPlayerGetsFavorEvent_MemberArray()
{
    BSTArrayHeapAllocator_ctor(BGSPlayerGetsFavorEvent_MemberArray);
    BSTArrayBase_ctor(BGSPlayerGetsFavorEvent_MemberArray_iSize);
    atexit_atonexit(atexit_BGSPlayerGetsFavorEvent_MemberArray);
}
}   // namespace ns_init_BGSPlayerGetsFavorEvent_MemberArray

// @f4 0x142a69e40  shared/events/BGSMiscEvents.cpp:238
namespace ns_init_BGSRelationshipChangeRankEvent_MemberArray {
extern unsigned char BGSRelationshipChangeRankEvent_MemberArray[];
extern unsigned char BGSRelationshipChangeRankEvent_MemberArray_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSRelationshipChangeRankEvent_MemberArray();

void init_BGSRelationshipChangeRankEvent_MemberArray()
{
    BSTArrayHeapAllocator_ctor(BGSRelationshipChangeRankEvent_MemberArray);
    BSTArrayBase_ctor(BGSRelationshipChangeRankEvent_MemberArray_iSize);
    atexit_atonexit(atexit_BGSRelationshipChangeRankEvent_MemberArray);
}
}   // namespace ns_init_BGSRelationshipChangeRankEvent_MemberArray

// @f4 0x142a69e70  shared/events/BGSMiscEvents.cpp:130
namespace ns_init_BGSRemoveFromPlayerEvent_MemberArray {
extern unsigned char BGSRemoveFromPlayerEvent_MemberArray[];
extern unsigned char BGSRemoveFromPlayerEvent_MemberArray_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSRemoveFromPlayerEvent_MemberArray();

void init_BGSRemoveFromPlayerEvent_MemberArray()
{
    BSTArrayHeapAllocator_ctor(BGSRemoveFromPlayerEvent_MemberArray);
    BSTArrayBase_ctor(BGSRemoveFromPlayerEvent_MemberArray_iSize);
    atexit_atonexit(atexit_BGSRemoveFromPlayerEvent_MemberArray);
}
}   // namespace ns_init_BGSRemoveFromPlayerEvent_MemberArray

// @f4 0x142a69ea0  shared/events/BGSMiscEvents.cpp:45
namespace ns_init_BGSScriptEvent_MemberArray {
extern unsigned char BGSScriptEvent_MemberArray[];
extern unsigned char BGSScriptEvent_MemberArray_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSScriptEvent_MemberArray();

void init_BGSScriptEvent_MemberArray()
{
    BSTArrayHeapAllocator_ctor(BGSScriptEvent_MemberArray);
    BSTArrayBase_ctor(BGSScriptEvent_MemberArray_iSize);
    atexit_atonexit(atexit_BGSScriptEvent_MemberArray);
}
}   // namespace ns_init_BGSScriptEvent_MemberArray

// @f4 0x142a69ed0  shared/events/BGSMiscEvents.cpp:330
namespace ns_init_BGSServedTime_MemberArray {
extern unsigned char BGSServedTime_MemberArray[];
extern unsigned char BGSServedTime_MemberArray_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSServedTime_MemberArray();

void init_BGSServedTime_MemberArray()
{
    BSTArrayHeapAllocator_ctor(BGSServedTime_MemberArray);
    BSTArrayBase_ctor(BGSServedTime_MemberArray_iSize);
    atexit_atonexit(atexit_BGSServedTime_MemberArray);
}
}   // namespace ns_init_BGSServedTime_MemberArray

// @f4 0x142a69f00  shared/events/BGSMiscEvents.cpp:448
namespace ns_init_BGSStartQuestEvent_MemberArray {
extern unsigned char BGSStartQuestEvent_MemberArray[];
extern unsigned char BGSStartQuestEvent_MemberArray_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSStartQuestEvent_MemberArray();

void init_BGSStartQuestEvent_MemberArray()
{
    BSTArrayHeapAllocator_ctor(BGSStartQuestEvent_MemberArray);
    BSTArrayBase_ctor(BGSStartQuestEvent_MemberArray_iSize);
    atexit_atonexit(atexit_BGSStartQuestEvent_MemberArray);
}
}   // namespace ns_init_BGSStartQuestEvent_MemberArray

// @f4 0x142a69f30  shared/events/BGSMiscEvents.cpp:356
extern unsigned char BGSTrespassEvent_MemberArray[];
extern unsigned char BGSTrespassEvent_MemberArray_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTrespassEvent_MemberArray();

void init_BGSTrespassEvent_MemberArray()
{
    BSTArrayHeapAllocator_ctor(BGSTrespassEvent_MemberArray);
    BSTArrayBase_ctor(BGSTrespassEvent_MemberArray_iSize);
    atexit_atonexit(atexit_BGSTrespassEvent_MemberArray);
}

// @f4 0x142a69f60  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSMiscEvents[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSMiscEvents()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSMiscEvents, 0);
}

// @f4 0x142a69f70  shared/events/BGSMiscEvents.cpp:109
namespace ns_init_RegisterBGSAddToPlayerInventoryEvent {
// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char BGSAddToPlayerInventoryEvent_MemberArray[];
// The story event index the registration hands back.
extern uint32_t BGSAddToPlayerInventoryEvent_uiIndex;

void BGSAddToPlayerInventoryEvent_CreateMembers() throw();
BGSStoryEventManager* BSTSingletonImplicit_BGSStoryEventManager_QInstance() throw();
uint32_t BGSStoryEventManager_RegisterEvent(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("Player Add Item", id "AIPL"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterPlayerAddItemEvent()
{
    MemoryContextScope scope(0x6c);
    BGSAddToPlayerInventoryEvent_CreateMembers();
    BGSAddToPlayerInventoryEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), "Player Add Item", "AIPL", BGSAddToPlayerInventoryEvent_MemberArray, false);
}
}   // namespace ns_init_RegisterBGSAddToPlayerInventoryEvent

// @f4 0x142a69fe0  shared/events/BGSMiscEvents.cpp:393
namespace ns_init_RegisterBGSArrestEvent {
// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char BGSArrestEvent_MemberArray[];
// The story event index the registration hands back.
extern uint32_t BGSArrestEvent_uiIndex;

void BGSArrestEvent_CreateMembers() throw();
BGSStoryEventManager* BSTSingletonImplicit_BGSStoryEventManager_QInstance() throw();
uint32_t BGSStoryEventManager_RegisterEvent(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("Arrest Event", id "ARRT"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterArrestEvent()
{
    MemoryContextScope scope(0x6c);
    BGSArrestEvent_CreateMembers();
    BGSArrestEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), "Arrest Event", "ARRT", BGSArrestEvent_MemberArray, false);
}
}   // namespace ns_init_RegisterBGSArrestEvent

// @f4 0x142a6a050  shared/events/BGSMiscEvents.cpp:460
namespace ns_init_RegisterBGSAttractionObject {
// Thread-local event dispatch guard: save the depth, mark it, dispatch, restore.
// src: reasoned name (TLS slot at .tls+0x9c0 holds the event-dispatch guard value).
extern __declspec(thread) int etMemContextS;
extern int BGSAttractionObject_uiIndex;
extern const char BGSAttractionObject_MemberArray[];

void BGSAttractionObject_CreateMembers();
void* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
int BGSStoryEventManager_RegisterEvent(void* pListener, const char* pEvent, const char* pTag, const void* pData, bool bImmediate);

void init_RegisterBGSAttractionObject()
{
    int previousGuard = etMemContextS;
    etMemContextS = 0x6c;
    BGSAttractionObject_CreateMembers();
    void* pListener = BSTSingletonImplicit_BGSStoryEventManager_QInstance();
    int status = BGSStoryEventManager_RegisterEvent(pListener, "Attraction Object Event", "AOBJ", BGSAttractionObject_MemberArray, false);
    etMemContextS = previousGuard;
    BGSAttractionObject_uiIndex = status;
}
}   // namespace ns_init_RegisterBGSAttractionObject

// @f4 0x142a6a0c0  shared/events/BGSMiscEvents.cpp:264
namespace ns_init_RegisterBGSBribeNPCEvent {
// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char BGSBribeNPCEvent_MemberArray[];
// The story event index the registration hands back.
extern uint32_t BGSBribeNPCEvent_uiIndex;

void BGSBribeNPCEvent_CreateMembers() throw();
BGSStoryEventManager* BSTSingletonImplicit_BGSStoryEventManager_QInstance() throw();
uint32_t BGSStoryEventManager_RegisterEvent(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("Bribe", id "BRIB"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterBribeEvent()
{
    MemoryContextScope scope(0x6c);
    BGSBribeNPCEvent_CreateMembers();
    BGSBribeNPCEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), "Bribe", "BRIB", BGSBribeNPCEvent_MemberArray, false);
}
}   // namespace ns_init_RegisterBGSBribeNPCEvent

// @f4 0x142a6a130  shared/events/BGSMiscEvents.cpp:409
namespace ns_init_RegisterBGSCastMagicEvent {
// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char BGSCastMagicEvent_MemberArray[];
// The story event index the registration hands back.
extern uint32_t BGSCastMagicEvent_uiIndex;

void BGSCastMagicEvent_CreateMembers() throw();
BGSStoryEventManager* BSTSingletonImplicit_BGSStoryEventManager_QInstance() throw();
uint32_t BGSStoryEventManager_RegisterEvent(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("Cast Magic Event", id "CAST"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterCastMagicEvent()
{
    MemoryContextScope scope(0x6c);
    BGSCastMagicEvent_CreateMembers();
    BGSCastMagicEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), "Cast Magic Event", "CAST", BGSCastMagicEvent_MemberArray, false);
}
}   // namespace ns_init_RegisterBGSCastMagicEvent

// @f4 0x142a6a1a0  shared/events/BGSMiscEvents.cpp:17
namespace ns_init_RegisterBGSChangeLocationEvent {
struct StoryEventRegistry;
struct StoryEventFields;

extern __declspec(thread) int32_t etMemContextS;
extern StoryEventFields BGSChangeLocationEvent_MemberArray;
extern uint32_t BGSChangeLocationEvent_uiIndex;

void BGSChangeLocationEvent_CreateMembers();
StoryEventRegistry* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
uint32_t BGSStoryEventManager_RegisterEvent(StoryEventRegistry*, const char* name, const char* code,
                       StoryEventFields* fields, bool hidden);

void init_RegisterBGSChangeLocationEvent()
{
    int32_t* context = &etMemContextS;
    const int32_t previous = etMemContextS;
    etMemContextS = 0x6c;

    BGSChangeLocationEvent_CreateMembers();
    StoryEventRegistry* registry = BSTSingletonImplicit_BGSStoryEventManager_QInstance();
    const uint32_t eventId = BGSStoryEventManager_RegisterEvent(registry, "Change Location Event", "CLOC",
                                          &BGSChangeLocationEvent_MemberArray, false);

    *context = previous;
    BGSChangeLocationEvent_uiIndex = eventId;
}
}   // namespace ns_init_RegisterBGSChangeLocationEvent

// @f4 0x142a6a210  shared/events/BGSMiscEvents.cpp:34
namespace ns_init_RegisterBGSClearLocationEvent {
// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char BGSClearLocationEvent_MemberArray[];
// The story event index the registration hands back.
extern uint32_t BGSClearLocationEvent_uiIndex;

void BGSClearLocationEvent_CreateMembers() throw();
BGSStoryEventManager* BSTSingletonImplicit_BGSStoryEventManager_QInstance() throw();
uint32_t BGSStoryEventManager_RegisterEvent(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("Clear Location Event", id "CLRL"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterClearLocationEvent()
{
    MemoryContextScope scope(0x6c);
    BGSClearLocationEvent_CreateMembers();
    BGSClearLocationEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), "Clear Location Event", "CLRL", BGSClearLocationEvent_MemberArray, false);
}
}   // namespace ns_init_RegisterBGSClearLocationEvent

// @f4 0x142a6a280  shared/events/BGSMiscEvents.cpp:150
namespace ns_init_RegisterBGSCraftItemEvent {
// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char BGSCraftItemEvent_MemberArray[];
// The story event index the registration hands back.
extern uint32_t BGSCraftItemEvent_uiIndex;

void BGSCraftItemEvent_CreateMembers() throw();
BGSStoryEventManager* BSTSingletonImplicit_BGSStoryEventManager_QInstance() throw();
uint32_t BGSStoryEventManager_RegisterEvent(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("Craft Item", id "CRFT"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterCraftItemEvent()
{
    MemoryContextScope scope(0x6c);
    BGSCraftItemEvent_CreateMembers();
    BGSCraftItemEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), "Craft Item", "CRFT", BGSCraftItemEvent_MemberArray, false);
}
}   // namespace ns_init_RegisterBGSCraftItemEvent

// @f4 0x142a6a2f0  shared/events/BGSMiscEvents.cpp:374
namespace ns_init_RegisterBGSCrimeGoldEvent {
// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char BGSCrimeGoldEvent_MemberArray[];
// The story event index the registration hands back.
extern uint32_t BGSCrimeGoldEvent_uiIndex;

void BGSCrimeGoldEvent_CreateMembers() throw();
BGSStoryEventManager* BSTSingletonImplicit_BGSStoryEventManager_QInstance() throw();
uint32_t BGSStoryEventManager_RegisterEvent(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("Crime Gold Event", id "ADCR"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterCrimeGoldEvent()
{
    MemoryContextScope scope(0x6c);
    BGSCrimeGoldEvent_CreateMembers();
    BGSCrimeGoldEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), "Crime Gold Event", "ADCR", BGSCrimeGoldEvent_MemberArray, false);
}
}   // namespace ns_init_RegisterBGSCrimeGoldEvent

// @f4 0x142a6a360  shared/events/BGSMiscEvents.cpp:191
namespace ns_init_RegisterBGSCureEvent {
extern __declspec(thread) uint32_t etMemContextS; // per-thread memory context id
extern uint32_t BGSCureEvent_uiIndex;
extern char BGSCureEvent_MemberArray[];

void BGSCureEvent_CreateMembers();
void* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
uint32_t BGSStoryEventManager_RegisterEvent(void* manager, const char* name, const char* code, void* owner, bool flag);

// src: STRING "Player Cured" (registers the player-cured event under memory context 0x6c)
void RegisterPlayerCuredEvent()
{
    uint32_t savedContext = etMemContextS;
    etMemContextS = 0x6c;
    BGSCureEvent_CreateMembers();
    BGSCureEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), "Player Cured", "CURE", BGSCureEvent_MemberArray, false);
    etMemContextS = savedContext;
}
}   // namespace ns_init_RegisterBGSCureEvent

// @f4 0x142a6a3d0  shared/events/BGSMiscEvents.cpp:65
namespace ns_init_RegisterBGSDialogueEvent {
// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char BGSDialogueEvent_MemberArray[];
// The story event index the registration hands back.
extern uint32_t BGSDialogueEvent_uiIndex;

void BGSDialogueEvent_CreateMembers() throw();
BGSStoryEventManager* BSTSingletonImplicit_BGSStoryEventManager_QInstance() throw();
uint32_t BGSStoryEventManager_RegisterEvent(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("Actor Dialogue Event", id "ADIA"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterActorDialogueEvent()
{
    MemoryContextScope scope(0x6c);
    BGSDialogueEvent_CreateMembers();
    BGSDialogueEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), "Actor Dialogue Event", "ADIA", BGSDialogueEvent_MemberArray, false);
}
}   // namespace ns_init_RegisterBGSDialogueEvent

// @f4 0x142a6a440  shared/events/BGSMiscEvents.cpp:214
namespace ns_init_RegisterBGSDiscoverDeadBodyEvent {
// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char BGSDiscoverDeadBodyEvent_MemberArray[];
// The story event index the registration hands back.
extern uint32_t BGSDiscoverDeadBodyEvent_uiIndex;

void BGSDiscoverDeadBodyEvent_CreateMembers() throw();
BGSStoryEventManager* BSTSingletonImplicit_BGSStoryEventManager_QInstance() throw();
uint32_t BGSStoryEventManager_RegisterEvent(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("Dead Body", id "DEAD"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterDeadBodyEvent()
{
    MemoryContextScope scope(0x6c);
    BGSDiscoverDeadBodyEvent_CreateMembers();
    BGSDiscoverDeadBodyEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), "Dead Body", "DEAD", BGSDiscoverDeadBodyEvent_MemberArray, false);
}
}   // namespace ns_init_RegisterBGSDiscoverDeadBodyEvent

// @f4 0x142a6a4b0  shared/events/BGSMiscEvents.cpp:345
namespace ns_init_RegisterBGSEscapeJailEvent {
// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char BGSEscapeJailEvent_MemberArray[];
// The story event index the registration hands back.
extern uint32_t BGSEscapeJailEvent_uiIndex;

void BGSEscapeJailEvent_CreateMembers() throw();
BGSStoryEventManager* BSTSingletonImplicit_BGSStoryEventManager_QInstance() throw();
uint32_t BGSStoryEventManager_RegisterEvent(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("Escape Jail", id "ESJA"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterEscapeJailEvent()
{
    MemoryContextScope scope(0x6c);
    BGSEscapeJailEvent_CreateMembers();
    BGSEscapeJailEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), "Escape Jail", "ESJA", BGSEscapeJailEvent_MemberArray, false);
}
}   // namespace ns_init_RegisterBGSEscapeJailEvent

// @f4 0x142a6a520  shared/events/BGSMiscEvents.cpp:96
namespace ns_init_RegisterBGSFavorEvent {
// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char BGSFavorEvent_MemberArray[];
// The story event index the registration hands back.
extern uint32_t BGSFavorEvent_uiIndex;

void BGSFavorEvent_CreateMembers() throw();
BGSStoryEventManager* BSTSingletonImplicit_BGSStoryEventManager_QInstance() throw();
uint32_t BGSStoryEventManager_RegisterEvent(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("Player Activate Actor", id "AFAV"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterPlayerActivateActorEvent()
{
    MemoryContextScope scope(0x6c);
    BGSFavorEvent_CreateMembers();
    BGSFavorEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), "Player Activate Actor", "AFAV", BGSFavorEvent_MemberArray, true);
}
}   // namespace ns_init_RegisterBGSFavorEvent

// @f4 0x142a6a590  shared/events/BGSMiscEvents.cpp:277
namespace ns_init_RegisterBGSFlatterNPCEvent {
// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char BGSFlatterNPCEvent_MemberArray[];
// The story event index the registration hands back.
extern uint32_t BGSFlatterNPCEvent_uiIndex;

void BGSFlatterNPCEvent_CreateMembers() throw();
BGSStoryEventManager* BSTSingletonImplicit_BGSStoryEventManager_QInstance() throw();
uint32_t BGSStoryEventManager_RegisterEvent(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("Flatter", id "FLAT"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterFlatterEvent()
{
    MemoryContextScope scope(0x6c);
    BGSFlatterNPCEvent_CreateMembers();
    BGSFlatterNPCEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), "Flatter", "FLAT", BGSFlatterNPCEvent_MemberArray, false);
}
}   // namespace ns_init_RegisterBGSFlatterNPCEvent

// @f4 0x142a6a600  shared/events/BGSMiscEvents.cpp:491
namespace ns_init_RegisterBGSHackTerminal {
// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char BGSHackTerminal_MemberArray[];
// The story event index the registration hands back.
extern uint32_t BGSHackTerminal_uiIndex;

void BGSHackTerminal_CreateMembers() throw();
BGSStoryEventManager* BSTSingletonImplicit_BGSStoryEventManager_QInstance() throw();
uint32_t BGSStoryEventManager_RegisterEvent(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("Hack Computer", id "HACK"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterHackComputerEvent()
{
    MemoryContextScope scope(0x6c);
    BGSHackTerminal_CreateMembers();
    BGSHackTerminal_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), "Hack Computer", "HACK", BGSHackTerminal_MemberArray, false);
}
}   // namespace ns_init_RegisterBGSHackTerminal

// @f4 0x142a6a670  shared/events/BGSMiscEvents.cpp:80
namespace ns_init_RegisterBGSHelloEvent {
// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char BGSHelloEvent_MemberArray[];
// The story event index the registration hands back.
extern uint32_t BGSHelloEvent_uiIndex;

void BGSHelloEvent_CreateMembers() throw();
BGSStoryEventManager* BSTSingletonImplicit_BGSStoryEventManager_QInstance() throw();
uint32_t BGSStoryEventManager_RegisterEvent(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("Actor Hello Event", id "AHEL"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterActorHelloEvent()
{
    MemoryContextScope scope(0x6c);
    BGSHelloEvent_CreateMembers();
    BGSHelloEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), "Actor Hello Event", "AHEL", BGSHelloEvent_MemberArray, false);
}
}   // namespace ns_init_RegisterBGSHelloEvent

// @f4 0x142a6a6e0  shared/events/BGSMiscEvents.cpp:228
namespace ns_init_RegisterBGSIncreaseLevelEvent {
// src: reasoned name -- sets a thread-local context before reporting a scripted level change
extern "C" void BGSIncreaseLevelEvent_CreateMembers();
extern "C" void* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
extern "C" int BGSStoryEventManager_RegisterEvent(void* a1, const char* a2, const char* a3, const void* a4, bool a5);

extern "C" __declspec(thread) int etMemContextS;
extern "C" int BGSIncreaseLevelEvent_uiIndex;
extern "C" char BGSIncreaseLevelEvent_MemberArray;

int init_RegisterBGSIncreaseLevelEvent()
{
    int old = etMemContextS;
    etMemContextS = 0x6c;
    BGSIncreaseLevelEvent_CreateMembers();
    void* ctx = BSTSingletonImplicit_BGSStoryEventManager_QInstance();
    int result = BGSStoryEventManager_RegisterEvent(ctx, "Increase Level", "LEVL", &BGSIncreaseLevelEvent_MemberArray, false);
    etMemContextS = old;
    BGSIncreaseLevelEvent_uiIndex = result;
    return result;
}
}   // namespace ns_init_RegisterBGSIncreaseLevelEvent

// @f4 0x142a6a750  shared/events/BGSMiscEvents.cpp:179
namespace ns_init_RegisterBGSInfectionEvent {
// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char BGSInfectionEvent_MemberArray[];
// The story event index the registration hands back.
extern uint32_t BGSInfectionEvent_uiIndex;

void BGSInfectionEvent_CreateMembers() throw();
BGSStoryEventManager* BSTSingletonImplicit_BGSStoryEventManager_QInstance() throw();
uint32_t BGSStoryEventManager_RegisterEvent(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("Player Infected", id "INFC"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterPlayerInfectedEvent()
{
    MemoryContextScope scope(0x6c);
    BGSInfectionEvent_CreateMembers();
    BGSInfectionEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), "Player Infected", "INFC", BGSInfectionEvent_MemberArray, false);
}
}   // namespace ns_init_RegisterBGSInfectionEvent

// @f4 0x142a6a7c0  shared/events/BGSMiscEvents.cpp:254
namespace ns_init_RegisterBGSIntimidateNPCEvent {
// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char BGSIntimidateNPCEvent_MemberArray[];
// The story event index the registration hands back.
extern uint32_t BGSIntimidateNPCEvent_uiIndex;

void BGSIntimidateNPCEvent_CreateMembers() throw();
BGSStoryEventManager* BSTSingletonImplicit_BGSStoryEventManager_QInstance() throw();
uint32_t BGSStoryEventManager_RegisterEvent(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("Intimidate", id "INTM"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterIntimidateEvent()
{
    MemoryContextScope scope(0x6c);
    BGSIntimidateNPCEvent_CreateMembers();
    BGSIntimidateNPCEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), "Intimidate", "INTM", BGSIntimidateNPCEvent_MemberArray, false);
}
}   // namespace ns_init_RegisterBGSIntimidateNPCEvent

// @f4 0x142a6a830  shared/events/BGSMiscEvents.cpp:478
namespace ns_init_RegisterBGSIronSights {
// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char BGSIronSights_MemberArray[];
// The story event index the registration hands back.
extern uint32_t BGSIronSights_uiIndex;

void BGSIronSights_CreateMembers() throw();
BGSStoryEventManager* BSTSingletonImplicit_BGSStoryEventManager_QInstance() throw();
uint32_t BGSStoryEventManager_RegisterEvent(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("Iron Sights", id "IRON"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterIronSightsEvent()
{
    MemoryContextScope scope(0x6c);
    BGSIronSights_CreateMembers();
    BGSIronSights_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), "Iron Sights", "IRON", BGSIronSights_MemberArray, false);
}
}   // namespace ns_init_RegisterBGSIronSights

// @f4 0x142a6a8a0  shared/events/BGSMiscEvents.cpp:315
namespace ns_init_RegisterBGSJailEvent {
// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char BGSJailEvent_MemberArray[];
// The story event index the registration hands back.
extern uint32_t BGSJailEvent_uiIndex;

void BGSJailEvent_CreateMembers() throw();
BGSStoryEventManager* BSTSingletonImplicit_BGSStoryEventManager_QInstance() throw();
uint32_t BGSStoryEventManager_RegisterEvent(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("Jail Event", id "JAIL"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterJailEvent()
{
    MemoryContextScope scope(0x6c);
    BGSJailEvent_CreateMembers();
    BGSJailEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), "Jail Event", "JAIL", BGSJailEvent_MemberArray, false);
}
}   // namespace ns_init_RegisterBGSJailEvent

// @f4 0x142a6a910  shared/events/BGSMiscEvents.cpp:438
namespace ns_init_RegisterBGSLocationLoadedStoryEvent {
// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char BGSLocationLoadedStoryEvent_MemberArray[];
// The story event index the registration hands back.
extern uint32_t BGSLocationLoadedStoryEvent_uiIndex;

void BGSLocationLoadedStoryEvent_CreateMembers() throw();
BGSStoryEventManager* BSTSingletonImplicit_BGSStoryEventManager_QInstance() throw();
uint32_t BGSStoryEventManager_RegisterEvent(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("Location Loaded", id "LCLD"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterLocationLoadedEvent()
{
    MemoryContextScope scope(0x6c);
    BGSLocationLoadedStoryEvent_CreateMembers();
    BGSLocationLoadedStoryEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), "Location Loaded", "LCLD", BGSLocationLoadedStoryEvent_MemberArray, false);
}
}   // namespace ns_init_RegisterBGSLocationLoadedStoryEvent

// @f4 0x142a6a980  shared/events/BGSMiscEvents.cpp:201
namespace ns_init_RegisterBGSNewVoicePowerEvent {
// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char BGSNewVoicePowerEvent_MemberArray[];
// The story event index the registration hands back.
extern uint32_t BGSNewVoicePowerEvent_uiIndex;

void BGSNewVoicePowerEvent_CreateMembers() throw();
BGSStoryEventManager* BSTSingletonImplicit_BGSStoryEventManager_QInstance() throw();
uint32_t BGSStoryEventManager_RegisterEvent(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("New Voice Power", id "NVPE"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterNewVoicePowerEvent()
{
    MemoryContextScope scope(0x6c);
    BGSNewVoicePowerEvent_CreateMembers();
    BGSNewVoicePowerEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), "New Voice Power", "NVPE", BGSNewVoicePowerEvent_MemberArray, false);
}
}   // namespace ns_init_RegisterBGSNewVoicePowerEvent

// @f4 0x142a6a9f0  shared/events/BGSMiscEvents.cpp:425
namespace ns_init_RegisterBGSOnActorAttachEvent {
class StoryEventRegistry;
class StoryEventDescription;

extern __declspec(thread) uint32_t etMemContextS;
extern StoryEventDescription BGSOnActorAttachEvent_MemberArray;
extern uint32_t BGSOnActorAttachEvent_uiIndex;

void BGSOnActorAttachEvent_CreateMembers();
StoryEventRegistry* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
uint32_t BGSStoryEventManager_RegisterEvent(StoryEventRegistry* registry, const char* name, const char* tag,
                      StoryEventDescription* description, bool option);

// src: string "On Actor Attach" and its OAAT event tag.
void RegisterOnActorAttachStoryEvent()
{
    const uint32_t previousMemoryContext = etMemContextS;
    etMemContextS = 0x6c;

    BGSOnActorAttachEvent_CreateMembers();
    StoryEventRegistry* registry = BSTSingletonImplicit_BGSStoryEventManager_QInstance();
    const uint32_t eventId = BGSStoryEventManager_RegisterEvent(registry, "On Actor Attach", "OAAT", &BGSOnActorAttachEvent_MemberArray, false);

    etMemContextS = previousMemoryContext;
    BGSOnActorAttachEvent_uiIndex = eventId;
}
}   // namespace ns_init_RegisterBGSOnActorAttachEvent

// @f4 0x142a6aa60  shared/events/BGSMiscEvents.cpp:298
namespace ns_init_RegisterBGSPayFine {
// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char BGSPayFine_MemberArray[];
// The story event index the registration hands back.
extern uint32_t BGSPayFine_uiIndex;

void BGSPayFine_CreateMembers() throw();
BGSStoryEventManager* BSTSingletonImplicit_BGSStoryEventManager_QInstance() throw();
uint32_t BGSStoryEventManager_RegisterEvent(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("Pay Fine Event", id "PFIN"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterPayFineEvent()
{
    MemoryContextScope scope(0x6c);
    BGSPayFine_CreateMembers();
    BGSPayFine_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), "Pay Fine Event", "PFIN", BGSPayFine_MemberArray, false);
}
}   // namespace ns_init_RegisterBGSPayFine

// @f4 0x142a6aad0  shared/events/BGSMiscEvents.cpp:165
namespace ns_init_RegisterBGSPickLockEvent {
// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char BGSPickLockEvent_MemberArray[];
// The story event index the registration hands back.
extern uint32_t BGSPickLockEvent_uiIndex;

void BGSPickLockEvent_CreateMembers() throw();
BGSStoryEventManager* BSTSingletonImplicit_BGSStoryEventManager_QInstance() throw();
uint32_t BGSStoryEventManager_RegisterEvent(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("Lock Pick", id "LOCK"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterLockPickEvent()
{
    MemoryContextScope scope(0x6c);
    BGSPickLockEvent_CreateMembers();
    BGSPickLockEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), "Lock Pick", "LOCK", BGSPickLockEvent_MemberArray, false);
}
}   // namespace ns_init_RegisterBGSPickLockEvent

// @f4 0x142a6ab40  shared/events/BGSMiscEvents.cpp:503
namespace ns_init_RegisterBGSPickPocket {
// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char BGSPickPocket_MemberArray[];
// The story event index the registration hands back.
extern uint32_t BGSPickPocket_uiIndex;

void BGSPickPocket_CreateMembers() throw();
BGSStoryEventManager* BSTSingletonImplicit_BGSStoryEventManager_QInstance() throw();
uint32_t BGSStoryEventManager_RegisterEvent(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("PickPocket", id "PICK"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterPickPocketEvent()
{
    MemoryContextScope scope(0x6c);
    BGSPickPocket_CreateMembers();
    BGSPickPocket_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), "PickPocket", "PICK", BGSPickPocket_MemberArray, false);
}
}   // namespace ns_init_RegisterBGSPickPocket

// @f4 0x142a6abb0  shared/events/BGSMiscEvents.cpp:288
namespace ns_init_RegisterBGSPlayerGetsFavorEvent {
// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char BGSPlayerGetsFavorEvent_MemberArray[];
// The story event index the registration hands back.
extern uint32_t BGSPlayerGetsFavorEvent_uiIndex;

void BGSPlayerGetsFavorEvent_CreateMembers() throw();
BGSStoryEventManager* BSTSingletonImplicit_BGSStoryEventManager_QInstance() throw();
uint32_t BGSStoryEventManager_RegisterEvent(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("Player Recieves Favor", id "PRFV"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterPlayerRecievesFavorEvent()
{
    MemoryContextScope scope(0x6c);
    BGSPlayerGetsFavorEvent_CreateMembers();
    BGSPlayerGetsFavorEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), "Player Recieves Favor", "PRFV", BGSPlayerGetsFavorEvent_MemberArray, false);
}
}   // namespace ns_init_RegisterBGSPlayerGetsFavorEvent

// @f4 0x142a6ac20  shared/events/BGSMiscEvents.cpp:238
namespace ns_init_RegisterBGSRelationshipChangeRankEvent {
// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char BGSRelationshipChangeRankEvent_MemberArray[];
// The story event index the registration hands back.
extern uint32_t BGSRelationshipChangeRankEvent_uiIndex;

void BGSRelationshipChangeRankEvent_CreateMembers() throw();
BGSStoryEventManager* BSTSingletonImplicit_BGSStoryEventManager_QInstance() throw();
uint32_t BGSStoryEventManager_RegisterEvent(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("Change Relationship Rank", id "CHRR"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterChangeRelationshipRankEvent()
{
    MemoryContextScope scope(0x6c);
    BGSRelationshipChangeRankEvent_CreateMembers();
    BGSRelationshipChangeRankEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), "Change Relationship Rank", "CHRR", BGSRelationshipChangeRankEvent_MemberArray, false);
}
}   // namespace ns_init_RegisterBGSRelationshipChangeRankEvent

// @f4 0x142a6ac90  shared/events/BGSMiscEvents.cpp:130
namespace ns_init_RegisterBGSRemoveFromPlayerEvent {
// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char BGSRemoveFromPlayerEvent_MemberArray[];
// The story event index the registration hands back.
extern uint32_t BGSRemoveFromPlayerEvent_uiIndex;

void BGSRemoveFromPlayerEvent_CreateMembers() throw();
BGSStoryEventManager* BSTSingletonImplicit_BGSStoryEventManager_QInstance() throw();
uint32_t BGSStoryEventManager_RegisterEvent(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("Player Remove Item", id "REMP"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterPlayerRemoveItemEvent()
{
    MemoryContextScope scope(0x6c);
    BGSRemoveFromPlayerEvent_CreateMembers();
    BGSRemoveFromPlayerEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), "Player Remove Item", "REMP", BGSRemoveFromPlayerEvent_MemberArray, false);
}
}   // namespace ns_init_RegisterBGSRemoveFromPlayerEvent

// @f4 0x142a6ad00  shared/events/BGSMiscEvents.cpp:45
namespace ns_init_RegisterBGSScriptEvent {
// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char BGSScriptEvent_MemberArray[];
// The story event index the registration hands back.
extern uint32_t BGSScriptEvent_uiIndex;

void BGSScriptEvent_CreateMembers() throw();
BGSStoryEventManager* BSTSingletonImplicit_BGSStoryEventManager_QInstance() throw();
uint32_t BGSStoryEventManager_RegisterEvent(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("Script Event", id "SCPT"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterScriptEvent()
{
    MemoryContextScope scope(0x6c);
    BGSScriptEvent_CreateMembers();
    BGSScriptEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), "Script Event", "SCPT", BGSScriptEvent_MemberArray, false);
}
}   // namespace ns_init_RegisterBGSScriptEvent

// @f4 0x142a6ad70  shared/events/BGSMiscEvents.cpp:330
namespace ns_init_RegisterBGSServedTime {
// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char BGSServedTime_MemberArray[];
// The story event index the registration hands back.
extern uint32_t BGSServedTime_uiIndex;

void BGSServedTime_CreateMembers() throw();
BGSStoryEventManager* BSTSingletonImplicit_BGSStoryEventManager_QInstance() throw();
uint32_t BGSStoryEventManager_RegisterEvent(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("Served Time", id "STIJ"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterServedTimeEvent()
{
    MemoryContextScope scope(0x6c);
    BGSServedTime_CreateMembers();
    BGSServedTime_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), "Served Time", "STIJ", BGSServedTime_MemberArray, false);
}
}   // namespace ns_init_RegisterBGSServedTime

// @f4 0x142a6ade0  shared/events/BGSMiscEvents.cpp:448
namespace ns_init_RegisterBGSStartQuestEvent {
// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char BGSStartQuestEvent_MemberArray[];
// The story event index the registration hands back.
extern uint32_t BGSStartQuestEvent_uiIndex;

void BGSStartQuestEvent_CreateMembers() throw();
BGSStoryEventManager* BSTSingletonImplicit_BGSStoryEventManager_QInstance() throw();
uint32_t BGSStoryEventManager_RegisterEvent(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("Quest Start", id "QSTR"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterQuestStartEvent()
{
    MemoryContextScope scope(0x6c);
    BGSStartQuestEvent_CreateMembers();
    BGSStartQuestEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), "Quest Start", "QSTR", BGSStartQuestEvent_MemberArray, true);
}
}   // namespace ns_init_RegisterBGSStartQuestEvent

// @f4 0x142a6ae50  shared/events/BGSMiscEvents.cpp:356
namespace ns_init_RegisterBGSTrespassEvent {
// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// src: RTTI
class BGSStoryEventManager;

// The event's argument-type list, filled in by the call just before registration.
extern char BGSTrespassEvent_MemberArray[];
// The story event index the registration hands back.
extern uint32_t BGSTrespassEvent_uiIndex;

void BGSTrespassEvent_CreateMembers() throw();
BGSStoryEventManager* BSTSingletonImplicit_BGSStoryEventManager_QInstance() throw();
uint32_t BGSStoryEventManager_RegisterEvent(BGSStoryEventManager* manager, const char* name, const char* id, void* argumentTypes, bool flag) throw();

// src: string in the exe ("Trespass Actor Event", id "TRES"); named like the bound siblings RegisterPlayerCuredEvent and
// RegisterOnActorAttachStoryEvent
void RegisterTrespassActorEvent()
{
    MemoryContextScope scope(0x6c);
    BGSTrespassEvent_CreateMembers();
    BGSTrespassEvent_uiIndex = BGSStoryEventManager_RegisterEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), "Trespass Actor Event", "TRES", BGSTrespassEvent_MemberArray, false);
}
}   // namespace ns_init_RegisterBGSTrespassEvent

// @f4 0x142bc0380
struct HandleObject
{
    virtual void Destroy();
    virtual void DeleteThis();
    long referenceState;
};

struct HandleEntry
{
    HandleObject* object;
    uint64_t state;
};

extern HandleEntry BSTSingletonSDMBase_pinstanceS_Pathing;

void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSMiscEvents()
{

    int32_t remaining = 0x1fffff;
    HandleEntry* entry = &BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; remaining >= 0; --remaining)
    {
        HandleObject* object = (--entry)->object;
        if (object && ((_InterlockedDecrement(&object->referenceState) & 0x3ff) == 0))
        {
            object->DeleteThis();
        }
    }
}

// @f4 0x142bc0400
namespace ns_atexit_BGSAddToPlayerInventoryEvent_MemberArray {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray BGSAddToPlayerInventoryEvent_MemberArray;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void atexit_BGSAddToPlayerInventoryEvent_MemberArray() {
    if (BGSAddToPlayerInventoryEvent_MemberArray.allocator.data) {
        uint32_t size = BGSAddToPlayerInventoryEvent_MemberArray.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(BGSAddToPlayerInventoryEvent_MemberArray.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (MemoryManager_Instance_uiinitFence != 2)
                        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        BGSAddToPlayerInventoryEvent_MemberArray.allocator.Deallocate();
        BGSAddToPlayerInventoryEvent_MemberArray.base.size = 0;
    }
    BSTArrayBase_dtor(&BGSAddToPlayerInventoryEvent_MemberArray.base);
    BSTArrayHeapAllocator_dtor(&BGSAddToPlayerInventoryEvent_MemberArray.allocator);
}
}   // namespace ns_atexit_BGSAddToPlayerInventoryEvent_MemberArray

// @f4 0x142bc04c0
namespace ns_atexit_BGSArrestEvent_MemberArray {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray BGSArrestEvent_MemberArray;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void atexit_BGSArrestEvent_MemberArray() {
    if (BGSArrestEvent_MemberArray.allocator.data) {
        uint32_t size = BGSArrestEvent_MemberArray.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(BGSArrestEvent_MemberArray.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (MemoryManager_Instance_uiinitFence != 2)
                        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        BGSArrestEvent_MemberArray.allocator.Deallocate();
        BGSArrestEvent_MemberArray.base.size = 0;
    }
    BSTArrayBase_dtor(&BGSArrestEvent_MemberArray.base);
    BSTArrayHeapAllocator_dtor(&BGSArrestEvent_MemberArray.allocator);
}
}   // namespace ns_atexit_BGSArrestEvent_MemberArray

// @f4 0x142bc0580
namespace ns_atexit_BGSAttractionObject_MemberArray {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray BGSAttractionObject_MemberArray;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void atexit_BGSAttractionObject_MemberArray() {
    if (BGSAttractionObject_MemberArray.allocator.data) {
        uint32_t size = BGSAttractionObject_MemberArray.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(BGSAttractionObject_MemberArray.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (MemoryManager_Instance_uiinitFence != 2)
                        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        BGSAttractionObject_MemberArray.allocator.Deallocate();
        BGSAttractionObject_MemberArray.base.size = 0;
    }
    BSTArrayBase_dtor(&BGSAttractionObject_MemberArray.base);
    BSTArrayHeapAllocator_dtor(&BGSAttractionObject_MemberArray.allocator);
}
}   // namespace ns_atexit_BGSAttractionObject_MemberArray

// @f4 0x142bc0640
namespace ns_atexit_BGSBribeNPCEvent_MemberArray {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray BGSBribeNPCEvent_MemberArray;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void atexit_BGSBribeNPCEvent_MemberArray() {
    if (BGSBribeNPCEvent_MemberArray.allocator.data) {
        uint32_t size = BGSBribeNPCEvent_MemberArray.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(BGSBribeNPCEvent_MemberArray.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (MemoryManager_Instance_uiinitFence != 2)
                        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        BGSBribeNPCEvent_MemberArray.allocator.Deallocate();
        BGSBribeNPCEvent_MemberArray.base.size = 0;
    }
    BSTArrayBase_dtor(&BGSBribeNPCEvent_MemberArray.base);
    BSTArrayHeapAllocator_dtor(&BGSBribeNPCEvent_MemberArray.allocator);
}
}   // namespace ns_atexit_BGSBribeNPCEvent_MemberArray

// @f4 0x142bc0700
namespace ns_atexit_BGSCastMagicEvent_MemberArray {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray BGSCastMagicEvent_MemberArray;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void atexit_BGSCastMagicEvent_MemberArray() {
    if (BGSCastMagicEvent_MemberArray.allocator.data) {
        uint32_t size = BGSCastMagicEvent_MemberArray.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(BGSCastMagicEvent_MemberArray.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (MemoryManager_Instance_uiinitFence != 2)
                        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        BGSCastMagicEvent_MemberArray.allocator.Deallocate();
        BGSCastMagicEvent_MemberArray.base.size = 0;
    }
    BSTArrayBase_dtor(&BGSCastMagicEvent_MemberArray.base);
    BSTArrayHeapAllocator_dtor(&BGSCastMagicEvent_MemberArray.allocator);
}
}   // namespace ns_atexit_BGSCastMagicEvent_MemberArray

// @f4 0x142bc07c0
namespace ns_atexit_BGSChangeLocationEvent_MemberArray {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray BGSChangeLocationEvent_MemberArray;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void atexit_BGSChangeLocationEvent_MemberArray() {
    if (BGSChangeLocationEvent_MemberArray.allocator.data) {
        uint32_t size = BGSChangeLocationEvent_MemberArray.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(BGSChangeLocationEvent_MemberArray.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (MemoryManager_Instance_uiinitFence != 2)
                        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        BGSChangeLocationEvent_MemberArray.allocator.Deallocate();
        BGSChangeLocationEvent_MemberArray.base.size = 0;
    }
    BSTArrayBase_dtor(&BGSChangeLocationEvent_MemberArray.base);
    BSTArrayHeapAllocator_dtor(&BGSChangeLocationEvent_MemberArray.allocator);
}
}   // namespace ns_atexit_BGSChangeLocationEvent_MemberArray

// @f4 0x142bc0880
namespace ns_atexit_BGSClearLocationEvent_MemberArray {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray BGSClearLocationEvent_MemberArray;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void atexit_BGSClearLocationEvent_MemberArray() {
    if (BGSClearLocationEvent_MemberArray.allocator.data) {
        uint32_t size = BGSClearLocationEvent_MemberArray.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(BGSClearLocationEvent_MemberArray.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (MemoryManager_Instance_uiinitFence != 2)
                        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        BGSClearLocationEvent_MemberArray.allocator.Deallocate();
        BGSClearLocationEvent_MemberArray.base.size = 0;
    }
    BSTArrayBase_dtor(&BGSClearLocationEvent_MemberArray.base);
    BSTArrayHeapAllocator_dtor(&BGSClearLocationEvent_MemberArray.allocator);
}
}   // namespace ns_atexit_BGSClearLocationEvent_MemberArray

// @f4 0x142bc0940
namespace ns_atexit_BGSCraftItemEvent_MemberArray {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray BGSCraftItemEvent_MemberArray;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void atexit_BGSCraftItemEvent_MemberArray() {
    if (BGSCraftItemEvent_MemberArray.allocator.data) {
        uint32_t size = BGSCraftItemEvent_MemberArray.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(BGSCraftItemEvent_MemberArray.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (MemoryManager_Instance_uiinitFence != 2)
                        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        BGSCraftItemEvent_MemberArray.allocator.Deallocate();
        BGSCraftItemEvent_MemberArray.base.size = 0;
    }
    BSTArrayBase_dtor(&BGSCraftItemEvent_MemberArray.base);
    BSTArrayHeapAllocator_dtor(&BGSCraftItemEvent_MemberArray.allocator);
}
}   // namespace ns_atexit_BGSCraftItemEvent_MemberArray

// @f4 0x142bc0a00
namespace ns_atexit_BGSCrimeGoldEvent_MemberArray {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray BGSCrimeGoldEvent_MemberArray;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void atexit_BGSCrimeGoldEvent_MemberArray() {
    if (BGSCrimeGoldEvent_MemberArray.allocator.data) {
        uint32_t size = BGSCrimeGoldEvent_MemberArray.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(BGSCrimeGoldEvent_MemberArray.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (MemoryManager_Instance_uiinitFence != 2)
                        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        BGSCrimeGoldEvent_MemberArray.allocator.Deallocate();
        BGSCrimeGoldEvent_MemberArray.base.size = 0;
    }
    BSTArrayBase_dtor(&BGSCrimeGoldEvent_MemberArray.base);
    BSTArrayHeapAllocator_dtor(&BGSCrimeGoldEvent_MemberArray.allocator);
}
}   // namespace ns_atexit_BGSCrimeGoldEvent_MemberArray

// @f4 0x142bc0ac0
namespace ns_atexit_BGSCureEvent_MemberArray {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray BGSCureEvent_MemberArray;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void atexit_BGSCureEvent_MemberArray() {
    if (BGSCureEvent_MemberArray.allocator.data) {
        uint32_t size = BGSCureEvent_MemberArray.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(BGSCureEvent_MemberArray.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (MemoryManager_Instance_uiinitFence != 2)
                        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        BGSCureEvent_MemberArray.allocator.Deallocate();
        BGSCureEvent_MemberArray.base.size = 0;
    }
    BSTArrayBase_dtor(&BGSCureEvent_MemberArray.base);
    BSTArrayHeapAllocator_dtor(&BGSCureEvent_MemberArray.allocator);
}
}   // namespace ns_atexit_BGSCureEvent_MemberArray

// @f4 0x142bc0b80
namespace ns_atexit_BGSDialogueEvent_MemberArray {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

inline void FreeAllocation(void* allocation)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, allocation, false);
}

struct CacheEntry
{
    uint64_t key;
    void* allocation;
    size_t length;
};

struct CacheStorage
{
    CacheEntry* entries;
    uint32_t capacity;
};

extern CacheStorage BGSDialogueEvent_MemberArray;
extern uint32_t BGSDialogueEvent_MemberArray_iSize;
void BSTArrayHeapAllocator_Deallocate(CacheStorage* storage);
void BSTArrayBase_dtor(uint32_t* count);
void BSTArrayHeapAllocator_dtor(CacheStorage* storage);

void atexit_BGSDialogueEvent_MemberArray()
{
    CacheEntry* entry = BGSDialogueEvent_MemberArray.entries;
    if (entry)
    {
        const uint32_t count = BGSDialogueEvent_MemberArray_iSize;
        void* emptyAllocation = 0;
        if (count != 0)
        {
            size_t remaining = count;
            do
            {
                void* allocation = entry->allocation;
                if (allocation)
                {
                    FreeAllocation(allocation);
                    entry->allocation = emptyAllocation;
                }
                ++entry;
            } while (--remaining);
        }
        BSTArrayHeapAllocator_Deallocate(&BGSDialogueEvent_MemberArray);
        BGSDialogueEvent_MemberArray_iSize = 0;
    }
    BSTArrayBase_dtor(&BGSDialogueEvent_MemberArray_iSize);
    BSTArrayHeapAllocator_dtor(&BGSDialogueEvent_MemberArray);
}
}   // namespace ns_atexit_BGSDialogueEvent_MemberArray

// @f4 0x142bc0c40
namespace ns_atexit_BGSDiscoverDeadBodyEvent_MemberArray {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray BGSDiscoverDeadBodyEvent_MemberArray;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void atexit_BGSDiscoverDeadBodyEvent_MemberArray() {
    if (BGSDiscoverDeadBodyEvent_MemberArray.allocator.data) {
        uint32_t size = BGSDiscoverDeadBodyEvent_MemberArray.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(BGSDiscoverDeadBodyEvent_MemberArray.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (MemoryManager_Instance_uiinitFence != 2)
                        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        BGSDiscoverDeadBodyEvent_MemberArray.allocator.Deallocate();
        BGSDiscoverDeadBodyEvent_MemberArray.base.size = 0;
    }
    BSTArrayBase_dtor(&BGSDiscoverDeadBodyEvent_MemberArray.base);
    BSTArrayHeapAllocator_dtor(&BGSDiscoverDeadBodyEvent_MemberArray.allocator);
}
}   // namespace ns_atexit_BGSDiscoverDeadBodyEvent_MemberArray

// @f4 0x142bc0d00
namespace ns_atexit_BGSEscapeJailEvent_MemberArray {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray BGSEscapeJailEvent_MemberArray;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void atexit_BGSEscapeJailEvent_MemberArray() {
    if (BGSEscapeJailEvent_MemberArray.allocator.data) {
        uint32_t size = BGSEscapeJailEvent_MemberArray.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(BGSEscapeJailEvent_MemberArray.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (MemoryManager_Instance_uiinitFence != 2)
                        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        BGSEscapeJailEvent_MemberArray.allocator.Deallocate();
        BGSEscapeJailEvent_MemberArray.base.size = 0;
    }
    BSTArrayBase_dtor(&BGSEscapeJailEvent_MemberArray.base);
    BSTArrayHeapAllocator_dtor(&BGSEscapeJailEvent_MemberArray.allocator);
}
}   // namespace ns_atexit_BGSEscapeJailEvent_MemberArray

// @f4 0x142bc0dc0
namespace ns_atexit_BGSFavorEvent_MemberArray {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray BGSFavorEvent_MemberArray;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void atexit_BGSFavorEvent_MemberArray() {
    if (BGSFavorEvent_MemberArray.allocator.data) {
        uint32_t size = BGSFavorEvent_MemberArray.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(BGSFavorEvent_MemberArray.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (MemoryManager_Instance_uiinitFence != 2)
                        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        BGSFavorEvent_MemberArray.allocator.Deallocate();
        BGSFavorEvent_MemberArray.base.size = 0;
    }
    BSTArrayBase_dtor(&BGSFavorEvent_MemberArray.base);
    BSTArrayHeapAllocator_dtor(&BGSFavorEvent_MemberArray.allocator);
}
}   // namespace ns_atexit_BGSFavorEvent_MemberArray

// @f4 0x142bc0e80
namespace ns_atexit_BGSFlatterNPCEvent_MemberArray {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray BGSFlatterNPCEvent_MemberArray;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void atexit_BGSFlatterNPCEvent_MemberArray() {
    if (BGSFlatterNPCEvent_MemberArray.allocator.data) {
        uint32_t size = BGSFlatterNPCEvent_MemberArray.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(BGSFlatterNPCEvent_MemberArray.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (MemoryManager_Instance_uiinitFence != 2)
                        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        BGSFlatterNPCEvent_MemberArray.allocator.Deallocate();
        BGSFlatterNPCEvent_MemberArray.base.size = 0;
    }
    BSTArrayBase_dtor(&BGSFlatterNPCEvent_MemberArray.base);
    BSTArrayHeapAllocator_dtor(&BGSFlatterNPCEvent_MemberArray.allocator);
}
}   // namespace ns_atexit_BGSFlatterNPCEvent_MemberArray

// @f4 0x142bc0f40
namespace ns_atexit_BGSHackTerminal_MemberArray {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray BGSHackTerminal_MemberArray;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void atexit_BGSHackTerminal_MemberArray() {
    if (BGSHackTerminal_MemberArray.allocator.data) {
        uint32_t size = BGSHackTerminal_MemberArray.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(BGSHackTerminal_MemberArray.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (MemoryManager_Instance_uiinitFence != 2)
                        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        BGSHackTerminal_MemberArray.allocator.Deallocate();
        BGSHackTerminal_MemberArray.base.size = 0;
    }
    BSTArrayBase_dtor(&BGSHackTerminal_MemberArray.base);
    BSTArrayHeapAllocator_dtor(&BGSHackTerminal_MemberArray.allocator);
}
}   // namespace ns_atexit_BGSHackTerminal_MemberArray

// @f4 0x142bc1000
namespace ns_atexit_BGSHelloEvent_MemberArray {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray BGSHelloEvent_MemberArray;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void atexit_BGSHelloEvent_MemberArray() {
    if (BGSHelloEvent_MemberArray.allocator.data) {
        uint32_t size = BGSHelloEvent_MemberArray.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(BGSHelloEvent_MemberArray.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (MemoryManager_Instance_uiinitFence != 2)
                        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        BGSHelloEvent_MemberArray.allocator.Deallocate();
        BGSHelloEvent_MemberArray.base.size = 0;
    }
    BSTArrayBase_dtor(&BGSHelloEvent_MemberArray.base);
    BSTArrayHeapAllocator_dtor(&BGSHelloEvent_MemberArray.allocator);
}
}   // namespace ns_atexit_BGSHelloEvent_MemberArray

// @f4 0x142bc10c0
namespace ns_atexit_BGSIncreaseLevelEvent_MemberArray {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray BGSIncreaseLevelEvent_MemberArray;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void atexit_BGSIncreaseLevelEvent_MemberArray() {
    if (BGSIncreaseLevelEvent_MemberArray.allocator.data) {
        uint32_t size = BGSIncreaseLevelEvent_MemberArray.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(BGSIncreaseLevelEvent_MemberArray.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (MemoryManager_Instance_uiinitFence != 2)
                        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        BGSIncreaseLevelEvent_MemberArray.allocator.Deallocate();
        BGSIncreaseLevelEvent_MemberArray.base.size = 0;
    }
    BSTArrayBase_dtor(&BGSIncreaseLevelEvent_MemberArray.base);
    BSTArrayHeapAllocator_dtor(&BGSIncreaseLevelEvent_MemberArray.allocator);
}
}   // namespace ns_atexit_BGSIncreaseLevelEvent_MemberArray

// @f4 0x142bc1180
namespace ns_atexit_BGSInfectionEvent_MemberArray {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray BGSInfectionEvent_MemberArray;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void atexit_BGSInfectionEvent_MemberArray() {
    if (BGSInfectionEvent_MemberArray.allocator.data) {
        uint32_t size = BGSInfectionEvent_MemberArray.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(BGSInfectionEvent_MemberArray.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (MemoryManager_Instance_uiinitFence != 2)
                        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        BGSInfectionEvent_MemberArray.allocator.Deallocate();
        BGSInfectionEvent_MemberArray.base.size = 0;
    }
    BSTArrayBase_dtor(&BGSInfectionEvent_MemberArray.base);
    BSTArrayHeapAllocator_dtor(&BGSInfectionEvent_MemberArray.allocator);
}
}   // namespace ns_atexit_BGSInfectionEvent_MemberArray

// @f4 0x142bc1240
namespace ns_atexit_BGSIntimidateNPCEvent_MemberArray {
struct MemoryManager;
struct CacheEntry
{
    void* key;
    void* data;
    size_t length;
};

struct CacheStorage
{
    CacheEntry* entries;
    uint32_t capacity;
    uint32_t growth;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern CacheStorage BGSIntimidateNPCEvent_MemberArray;
extern uint32_t BGSIntimidateNPCEvent_MemberArray_iSize;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSTArrayHeapAllocator_Deallocate(CacheStorage* storage);
void BSTArrayBase_dtor(uint32_t* count);
void BSTArrayHeapAllocator_dtor(CacheStorage* storage);

inline void FreeCacheData(void* data)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, data, false);
}

void atexit_BGSIntimidateNPCEvent_MemberArray()
{
    CacheEntry* entry = BGSIntimidateNPCEvent_MemberArray.entries;
    if (entry)
    {
        const uint32_t count = BGSIntimidateNPCEvent_MemberArray_iSize;
        if (count)
        {
            size_t remaining = count;
            do
            {
                void* data = entry->data;
                if (data)
                {
                    FreeCacheData(data);
                    entry->data = 0;
                }
                ++entry;
            }
            while (--remaining);
        }
        BSTArrayHeapAllocator_Deallocate(&BGSIntimidateNPCEvent_MemberArray);
        BGSIntimidateNPCEvent_MemberArray_iSize = 0;
    }

    BSTArrayBase_dtor(&BGSIntimidateNPCEvent_MemberArray_iSize);
    return BSTArrayHeapAllocator_dtor(&BGSIntimidateNPCEvent_MemberArray);
}
}   // namespace ns_atexit_BGSIntimidateNPCEvent_MemberArray

// @f4 0x142bc1300
namespace ns_atexit_BGSIronSights_MemberArray {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray BGSIronSights_MemberArray;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void atexit_BGSIronSights_MemberArray() {
    if (BGSIronSights_MemberArray.allocator.data) {
        uint32_t size = BGSIronSights_MemberArray.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(BGSIronSights_MemberArray.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (MemoryManager_Instance_uiinitFence != 2)
                        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        BGSIronSights_MemberArray.allocator.Deallocate();
        BGSIronSights_MemberArray.base.size = 0;
    }
    BSTArrayBase_dtor(&BGSIronSights_MemberArray.base);
    BSTArrayHeapAllocator_dtor(&BGSIronSights_MemberArray.allocator);
}
}   // namespace ns_atexit_BGSIronSights_MemberArray

// @f4 0x142bc13c0
namespace ns_atexit_BGSJailEvent_MemberArray {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

struct BufferEntry
{
    size_t size;
    void* allocation;
    size_t capacity;
};

extern BufferEntry* BGSJailEvent_MemberArray;
extern uint32_t BGSJailEvent_MemberArray_iSize;

void BSTArrayHeapAllocator_Deallocate(BufferEntry** storage);
void BSTArrayBase_dtor(uint32_t* count);
void BSTArrayHeapAllocator_dtor(BufferEntry** storage);

inline void ReleaseEntry(BufferEntry& entry)
{
    void* allocation = entry.allocation;
    if (allocation)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, allocation, false);
        entry.allocation = 0;
    }
}

void atexit_BGSJailEvent_MemberArray()
{
    BufferEntry* entry = BGSJailEvent_MemberArray;
    if (entry)
    {
        const uint32_t count = BGSJailEvent_MemberArray_iSize;
        if (count)
        {
            size_t remaining = count;
            do
            {
                ReleaseEntry(*entry++);
            } while (--remaining);
        }
        BSTArrayHeapAllocator_Deallocate(&BGSJailEvent_MemberArray);
        BGSJailEvent_MemberArray_iSize = 0;
    }
    BSTArrayBase_dtor(&BGSJailEvent_MemberArray_iSize);
    BSTArrayHeapAllocator_dtor(&BGSJailEvent_MemberArray);
}
}   // namespace ns_atexit_BGSJailEvent_MemberArray

// @f4 0x142bc1480
namespace ns_atexit_BGSLocationLoadedStoryEvent_MemberArray {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray BGSLocationLoadedStoryEvent_MemberArray;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void atexit_BGSLocationLoadedStoryEvent_MemberArray() {
    if (BGSLocationLoadedStoryEvent_MemberArray.allocator.data) {
        uint32_t size = BGSLocationLoadedStoryEvent_MemberArray.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(BGSLocationLoadedStoryEvent_MemberArray.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (MemoryManager_Instance_uiinitFence != 2)
                        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        BGSLocationLoadedStoryEvent_MemberArray.allocator.Deallocate();
        BGSLocationLoadedStoryEvent_MemberArray.base.size = 0;
    }
    BSTArrayBase_dtor(&BGSLocationLoadedStoryEvent_MemberArray.base);
    BSTArrayHeapAllocator_dtor(&BGSLocationLoadedStoryEvent_MemberArray.allocator);
}
}   // namespace ns_atexit_BGSLocationLoadedStoryEvent_MemberArray

// @f4 0x142bc1540
namespace ns_atexit_BGSNewVoicePowerEvent_MemberArray {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray BGSNewVoicePowerEvent_MemberArray;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void atexit_BGSNewVoicePowerEvent_MemberArray() {
    if (BGSNewVoicePowerEvent_MemberArray.allocator.data) {
        uint32_t size = BGSNewVoicePowerEvent_MemberArray.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(BGSNewVoicePowerEvent_MemberArray.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (MemoryManager_Instance_uiinitFence != 2)
                        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        BGSNewVoicePowerEvent_MemberArray.allocator.Deallocate();
        BGSNewVoicePowerEvent_MemberArray.base.size = 0;
    }
    BSTArrayBase_dtor(&BGSNewVoicePowerEvent_MemberArray.base);
    BSTArrayHeapAllocator_dtor(&BGSNewVoicePowerEvent_MemberArray.allocator);
}
}   // namespace ns_atexit_BGSNewVoicePowerEvent_MemberArray

// @f4 0x142bc1600
namespace ns_atexit_BGSOnActorAttachEvent_MemberArray {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray BGSOnActorAttachEvent_MemberArray;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void atexit_BGSOnActorAttachEvent_MemberArray() {
    if (BGSOnActorAttachEvent_MemberArray.allocator.data) {
        uint32_t size = BGSOnActorAttachEvent_MemberArray.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(BGSOnActorAttachEvent_MemberArray.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (MemoryManager_Instance_uiinitFence != 2)
                        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        BGSOnActorAttachEvent_MemberArray.allocator.Deallocate();
        BGSOnActorAttachEvent_MemberArray.base.size = 0;
    }
    BSTArrayBase_dtor(&BGSOnActorAttachEvent_MemberArray.base);
    BSTArrayHeapAllocator_dtor(&BGSOnActorAttachEvent_MemberArray.allocator);
}
}   // namespace ns_atexit_BGSOnActorAttachEvent_MemberArray

// @f4 0x142bc16c0
namespace ns_atexit_BGSPayFine_MemberArray {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray BGSPayFine_MemberArray;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void atexit_BGSPayFine_MemberArray() {
    if (BGSPayFine_MemberArray.allocator.data) {
        uint32_t size = BGSPayFine_MemberArray.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(BGSPayFine_MemberArray.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (MemoryManager_Instance_uiinitFence != 2)
                        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        BGSPayFine_MemberArray.allocator.Deallocate();
        BGSPayFine_MemberArray.base.size = 0;
    }
    BSTArrayBase_dtor(&BGSPayFine_MemberArray.base);
    BSTArrayHeapAllocator_dtor(&BGSPayFine_MemberArray.allocator);
}
}   // namespace ns_atexit_BGSPayFine_MemberArray

// @f4 0x142bc1780
namespace ns_atexit_BGSPickLockEvent_MemberArray {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray BGSPickLockEvent_MemberArray;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void atexit_BGSPickLockEvent_MemberArray() {
    if (BGSPickLockEvent_MemberArray.allocator.data) {
        uint32_t size = BGSPickLockEvent_MemberArray.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(BGSPickLockEvent_MemberArray.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (MemoryManager_Instance_uiinitFence != 2)
                        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        BGSPickLockEvent_MemberArray.allocator.Deallocate();
        BGSPickLockEvent_MemberArray.base.size = 0;
    }
    BSTArrayBase_dtor(&BGSPickLockEvent_MemberArray.base);
    BSTArrayHeapAllocator_dtor(&BGSPickLockEvent_MemberArray.allocator);
}
}   // namespace ns_atexit_BGSPickLockEvent_MemberArray

// @f4 0x142bc1840
namespace ns_atexit_BGSPickPocket_MemberArray {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray BGSPickPocket_MemberArray;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void atexit_BGSPickPocket_MemberArray() {
    if (BGSPickPocket_MemberArray.allocator.data) {
        uint32_t size = BGSPickPocket_MemberArray.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(BGSPickPocket_MemberArray.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (MemoryManager_Instance_uiinitFence != 2)
                        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        BGSPickPocket_MemberArray.allocator.Deallocate();
        BGSPickPocket_MemberArray.base.size = 0;
    }
    BSTArrayBase_dtor(&BGSPickPocket_MemberArray.base);
    BSTArrayHeapAllocator_dtor(&BGSPickPocket_MemberArray.allocator);
}
}   // namespace ns_atexit_BGSPickPocket_MemberArray

// @f4 0x142bc1900
namespace ns_atexit_BGSPlayerGetsFavorEvent_MemberArray {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray BGSPlayerGetsFavorEvent_MemberArray;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void atexit_BGSPlayerGetsFavorEvent_MemberArray() {
    if (BGSPlayerGetsFavorEvent_MemberArray.allocator.data) {
        uint32_t size = BGSPlayerGetsFavorEvent_MemberArray.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(BGSPlayerGetsFavorEvent_MemberArray.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (MemoryManager_Instance_uiinitFence != 2)
                        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        BGSPlayerGetsFavorEvent_MemberArray.allocator.Deallocate();
        BGSPlayerGetsFavorEvent_MemberArray.base.size = 0;
    }
    BSTArrayBase_dtor(&BGSPlayerGetsFavorEvent_MemberArray.base);
    BSTArrayHeapAllocator_dtor(&BGSPlayerGetsFavorEvent_MemberArray.allocator);
}
}   // namespace ns_atexit_BGSPlayerGetsFavorEvent_MemberArray

// @f4 0x142bc19c0
namespace ns_atexit_BGSRelationshipChangeRankEvent_MemberArray {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray BGSRelationshipChangeRankEvent_MemberArray;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void atexit_BGSRelationshipChangeRankEvent_MemberArray() {
    if (BGSRelationshipChangeRankEvent_MemberArray.allocator.data) {
        uint32_t size = BGSRelationshipChangeRankEvent_MemberArray.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(BGSRelationshipChangeRankEvent_MemberArray.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (MemoryManager_Instance_uiinitFence != 2)
                        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        BGSRelationshipChangeRankEvent_MemberArray.allocator.Deallocate();
        BGSRelationshipChangeRankEvent_MemberArray.base.size = 0;
    }
    BSTArrayBase_dtor(&BGSRelationshipChangeRankEvent_MemberArray.base);
    BSTArrayHeapAllocator_dtor(&BGSRelationshipChangeRankEvent_MemberArray.allocator);
}
}   // namespace ns_atexit_BGSRelationshipChangeRankEvent_MemberArray

// @f4 0x142bc1a80
namespace ns_atexit_BGSRemoveFromPlayerEvent_MemberArray {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray BGSRemoveFromPlayerEvent_MemberArray;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void atexit_BGSRemoveFromPlayerEvent_MemberArray() {
    if (BGSRemoveFromPlayerEvent_MemberArray.allocator.data) {
        uint32_t size = BGSRemoveFromPlayerEvent_MemberArray.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(BGSRemoveFromPlayerEvent_MemberArray.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (MemoryManager_Instance_uiinitFence != 2)
                        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        BGSRemoveFromPlayerEvent_MemberArray.allocator.Deallocate();
        BGSRemoveFromPlayerEvent_MemberArray.base.size = 0;
    }
    BSTArrayBase_dtor(&BGSRemoveFromPlayerEvent_MemberArray.base);
    BSTArrayHeapAllocator_dtor(&BGSRemoveFromPlayerEvent_MemberArray.allocator);
}
}   // namespace ns_atexit_BGSRemoveFromPlayerEvent_MemberArray

// @f4 0x142bc1b40
namespace ns_atexit_BGSScriptEvent_MemberArray {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray BGSScriptEvent_MemberArray;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void atexit_BGSScriptEvent_MemberArray() {
    if (BGSScriptEvent_MemberArray.allocator.data) {
        uint32_t size = BGSScriptEvent_MemberArray.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(BGSScriptEvent_MemberArray.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (MemoryManager_Instance_uiinitFence != 2)
                        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        BGSScriptEvent_MemberArray.allocator.Deallocate();
        BGSScriptEvent_MemberArray.base.size = 0;
    }
    BSTArrayBase_dtor(&BGSScriptEvent_MemberArray.base);
    BSTArrayHeapAllocator_dtor(&BGSScriptEvent_MemberArray.allocator);
}
}   // namespace ns_atexit_BGSScriptEvent_MemberArray

// @f4 0x142bc1c00
namespace ns_atexit_BGSServedTime_MemberArray {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray BGSServedTime_MemberArray;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void atexit_BGSServedTime_MemberArray() {
    if (BGSServedTime_MemberArray.allocator.data) {
        uint32_t size = BGSServedTime_MemberArray.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(BGSServedTime_MemberArray.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (MemoryManager_Instance_uiinitFence != 2)
                        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        BGSServedTime_MemberArray.allocator.Deallocate();
        BGSServedTime_MemberArray.base.size = 0;
    }
    BSTArrayBase_dtor(&BGSServedTime_MemberArray.base);
    BSTArrayHeapAllocator_dtor(&BGSServedTime_MemberArray.allocator);
}
}   // namespace ns_atexit_BGSServedTime_MemberArray

// @f4 0x142bc1cc0
namespace ns_atexit_BGSStartQuestEvent_MemberArray {
struct Entry { void* unk00; void* unk08; void* unk10; };
extern Entry* BGSStartQuestEvent_MemberArray;
extern uint32_t BGSStartQuestEvent_MemberArray_iSize;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_Deallocate(char* heap, void* block, uint8_t aligned);
void MemoryManager_UpdateInitState(char* heap, uint32_t* lock);
void BSTArrayBase_dtor(uint32_t* count);
void BSTArrayHeapAllocator_Deallocate(Entry** array);
void BSTArrayHeapAllocator_dtor(Entry** array);
void atexit_BGSStartQuestEvent_MemberArray()
{
    Entry* e = BGSStartQuestEvent_MemberArray;
    if (e) {
        uint32_t n = BGSStartQuestEvent_MemberArray_iSize;
        for (uint32_t i = 0; i < n; ++i) {
            void* block = e[i].unk08;
            if (block) {
                if (MemoryManager_Instance_uiinitFence != 2) {
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                }
                MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
                e[i].unk08 = 0;
            }
        }
        BSTArrayHeapAllocator_Deallocate(&BGSStartQuestEvent_MemberArray);
        BGSStartQuestEvent_MemberArray_iSize = 0;
    }
    BSTArrayBase_dtor(&BGSStartQuestEvent_MemberArray_iSize);
    BSTArrayHeapAllocator_dtor(&BGSStartQuestEvent_MemberArray);
}
}   // namespace ns_atexit_BGSStartQuestEvent_MemberArray

// @f4 0x142bc1d80
namespace ns_atexit_BGSTrespassEvent_MemberArray {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray BGSTrespassEvent_MemberArray;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void atexit_BGSTrespassEvent_MemberArray() {
    if (BGSTrespassEvent_MemberArray.allocator.data) {
        uint32_t size = BGSTrespassEvent_MemberArray.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(BGSTrespassEvent_MemberArray.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (MemoryManager_Instance_uiinitFence != 2)
                        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        BGSTrespassEvent_MemberArray.allocator.Deallocate();
        BGSTrespassEvent_MemberArray.base.size = 0;
    }
    BSTArrayBase_dtor(&BGSTrespassEvent_MemberArray.base);
    BSTArrayHeapAllocator_dtor(&BGSTrespassEvent_MemberArray.allocator);
}
}   // namespace ns_atexit_BGSTrespassEvent_MemberArray
