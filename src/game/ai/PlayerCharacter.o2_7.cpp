// Functions of game/ai/PlayerCharacter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "TESForm.h"
#include <xmmintrin.h>
#include <atomic>
#include "shared/HandleRefObject.h"
#include "hkPlanarPrelude.h"
#include "shared/hknpThreadSafetyCheck.h"
#include "types/TESObjectCELL.h"
#include "TESObjectREFR.h"
#include "types/TeleportPath.h"
#include "enums/BSContainer.h"

// @f4 0x140ec6040  game/ai/PlayerCharacter.cpp:7537
namespace ns_SetMapMarkerHelper {
class MemoryManager;
class TESWorldSpace;
void SetMapMarkerHelper(uint32_t *a1,uint8_t *a2, uint8_t *a3, uint64_t *a4);
class MemoryManager {
    friend void SetMapMarkerHelper(uint32_t *a1,uint8_t *a2, uint8_t *a3, uint64_t *a4);
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};
class TESWorldSpace {
public:
    TESObjectCELL * GetPersistentCell() const;
};

extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint64_t pXMarkerHeading;
extern uint8_t * pPlayer_2;
uint8_t * BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(uint8_t *, uint8_t *);
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(uint8_t *, uint8_t *);

uint64_t TESObjectREFR_ctor(uint8_t *);

uint64_t CustomMarkerUpdate_QEventSource();
void BSTEventSource_CustomMarkerUpdate_Event_Notify(uint8_t *, uint8_t *);

// Drops one reference of a reference-counted object and deletes it when none are left.
static __forceinline void DecRefCount(uint8_t *obj)
{
    if ((_InterlockedExchangeAdd((long *)(obj + 8), -1) - 1U & 0x3ff) == 0) {
        (*(void (**)(uint8_t *))(*(int64_t *)obj + 8))(obj);
    }
}

void SetMapMarkerHelper(uint32_t *arLocation,uint8_t *apSpace, uint8_t *arRefHandleToSet, uint64_t *arpMarkerPath)
{
    uint8_t *v2;
    uint8_t *v3;
    uint8_t *createHandle;
    uint8_t *v5;
    uint8_t *self;
    uint8_t *this_00;
    bool v6;
    uint32_t home_8;
    uint64_t home_10;
    uint8_t *spMapMarker [2];

    spMapMarker[0] = (uint8_t *)0x0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(arRefHandleToSet,(uint8_t *)spMapMarker);
    this_00 = spMapMarker[0];
    v6 = false;
    if (spMapMarker[0] == (uint8_t *)0x0) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
        }
        v2 = ((uint8_t *)(((MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Allocate(0x110, 0x10, true)));
        if (v2 != (uint8_t *)0x0) {
            v3 = (uint8_t *)TESObjectREFR_ctor(v2);
            if (v3 != (uint8_t *)0x0) {
                _InterlockedIncrement((long *)&*(int *)(v3 + 0x28));
                this_00 = v3;
                spMapMarker[0] = v3;
            }
        }
        createHandle = BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle((uint8_t *)(&home_10),this_00);
        *(uint32_t *)arRefHandleToSet = *(uint32_t *)createHandle;
        (*(void (**)(uint8_t *, uint64_t))(*(int64_t *)this_00 + 0x550))(this_00,pXMarkerHeading);
        ((TESForm *)(this_00))->SetTemporary();
    }
    *(uint32_t *)(this_00 + 0xd0) = *arLocation;
    *(uint32_t *)(this_00 + 0xd4) = arLocation[1];
    *(uint32_t *)(this_00 + 0xd8) = arLocation[2];
    if (apSpace != (uint8_t *)0x0) {
        if (apSpace[0x1a] == (uint8_t)0x3f) {
            *(uint8_t **)(this_00 + 0xb8) = apSpace;
            v6 = true;
        }
        else if (apSpace[0x1a] == (uint8_t)0x4a) {
            v5 = ((uint8_t *)(((TESWorldSpace *)(apSpace))->GetPersistentCell()));
            if (v5 != (uint8_t *)0x0) {
                *(uint8_t **)(this_00 + 0xb8) = v5;
            }
        }
    }
    ((TESObjectREFR *)(pPlayer_2))->BuildPathToTarget((TESObjectREFR *)(this_00), (TeleportPath *)((uint8_t *)*arpMarkerPath), false, v6);
    self = (uint8_t *)CustomMarkerUpdate_QEventSource();
    BSTEventSource_CustomMarkerUpdate_Event_Notify(self,(uint8_t *)(&home_8));
    if (this_00 > 0) {
        DecRefCount(this_00 + 0x20);
    }
    return;
}
}   // namespace ns_SetMapMarkerHelper

// @f4 0x140ec61d0  game/ai/PlayerCharacter.cpp:7786
namespace ns_PlayerCharacter_lambda_81847629_operator_call {
struct Arg1;
struct Object;

struct Arg1
{
	char pad00[0x10];
	unsigned __int64 u10;
};

struct Object
{
	unsigned __int64 u0;
};

extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_ActorEquipManager;
unsigned char TESObjectREFR_CanUnequipObject(unsigned __int64, Arg1*, unsigned __int64);
void ActorEquipManager_UnequipObject(unsigned __int64, unsigned __int64, Arg1*, unsigned int, unsigned __int64, unsigned int, unsigned char, unsigned char, unsigned char, unsigned char, unsigned __int64);

unsigned int PlayerCharacter_lambda_81847629_operator_call(Object* apThis, Arg1* arEquippedItem)
{
	unsigned char u102 = TESObjectREFR_CanUnequipObject(apThis->u0, arEquippedItem, arEquippedItem->u10);
	if ((unsigned char)u102)
	{
	ActorEquipManager_UnequipObject(BSTSingletonSDMBase_pinstanceS_ActorEquipManager, apThis->u0, arEquippedItem, 1, arEquippedItem->u10, 0xffffffff, 1, 0, 1, 0, 0);
	}
	return BSContainer::Continue;
}
}   // namespace ns_PlayerCharacter_lambda_81847629_operator_call

// @f4 0x140ec6260  game/ai/PlayerCharacter.cpp:8426
void BGSSaveGameBuffer_SaveFormID_TESForm(uint64_t, uint64_t, uint64_t);
void BGSSaveGameBuffer_ExpandBuffer(uint64_t, uint32_t);

uint64_t PlayerCharacter_lambda_6b9492dc_operator_call(uint64_t *self,uint64_t *pfaction,uint32_t *crimegoldData)
{
  uint32_t value1;
  int64_t value2;
  uint32_t value3;

  BGSSaveGameBuffer_SaveFormID_TESForm((uint64_t)(*(uint64_t *)*self), (uint64_t)(*pfaction), (uint64_t)(0));
  value1 = *crimegoldData;
  value2 = *(int64_t *)*self;
  value3 = *(int *)(value2 + 0x14) + 4;
  if (value3 > *(uint32_t *)(value2 + 0x10)) {
    BGSSaveGameBuffer_ExpandBuffer((uint64_t)(value2), (uint32_t)(value3));
  }
  *(uint32_t *)((uint64_t)*(uint32_t *)(value2 + 0x14) + *(int64_t *)(value2 + 8)) = value1;
  *(uint32_t *)(value2 + 0x14) = value3;
  value2 = *(int64_t *)*self;
  value1 = crimegoldData[1];
  value3 = *(int *)(value2 + 0x14) + 4;
  if (value3 > *(uint32_t *)(value2 + 0x10)) {
    BGSSaveGameBuffer_ExpandBuffer((uint64_t)(value2), (uint32_t)(value3));
  }
  *(uint32_t *)((uint64_t)*(uint32_t *)(value2 + 0x14) + *(int64_t *)(value2 + 8)) = value1;
  *(uint32_t *)(value2 + 0x14) = value3;
  value2 = *(int64_t *)*self;
  value1 = crimegoldData[2];
  value3 = *(int *)(value2 + 0x14) + 4;
  if (value3 > *(uint32_t *)(value2 + 0x10)) {
    BGSSaveGameBuffer_ExpandBuffer((uint64_t)(value2), (uint32_t)(value3));
  }
  *(uint32_t *)((uint64_t)*(uint32_t *)(value2 + 0x14) + *(int64_t *)(value2 + 8)) = value1;
  *(uint32_t *)(value2 + 0x14) = value3;
  value2 = *(int64_t *)*self;
  value1 = crimegoldData[3];
  value3 = *(int *)(value2 + 0x14) + 4;
  if (value3 > *(uint32_t *)(value2 + 0x10)) {
    BGSSaveGameBuffer_ExpandBuffer((uint64_t)(value2), (uint32_t)(value3));
  }
  *(uint32_t *)((uint64_t)*(uint32_t *)(value2 + 0x14) + *(int64_t *)(value2 + 8)) = value1;
  *(uint32_t *)(value2 + 0x14) = value3;
  return 1;
}

// @f4 0x140ec6380  game/ai/PlayerCharacter.cpp:8435
namespace ns_PlayerCharacter_lambda_b978f028_operator_call {
extern "C" void BGSSaveGameBuffer_SaveFormID_TESForm(void* a, void* b, void* c);
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t count);

struct Buf {
    uint8_t unk00[8];
    uint8_t* data;
    uint32_t capacity;
    uint32_t size;
};

struct Holder {
    Buf* buf;
};

struct Pair {
    uint32_t first;
    uint32_t second;
};

extern "C" uint32_t PlayerCharacter_lambda_b978f028_operator_call(Holder** self, void** pfaction, Pair* stolenvalueData)
{
    BGSSaveGameBuffer_SaveFormID_TESForm((*self)->buf, *pfaction, nullptr);
    Buf* buf = (*self)->buf;
    uint32_t first2 = stolenvalueData->first;
    uint32_t newSize = buf->size + 4;
    if (newSize > buf->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(buf, newSize);
    }
    uint32_t off = buf->size;
    *reinterpret_cast<uint32_t*>(buf->data + off) = first2;
    buf->size = newSize;
    Buf* buf2 = (*self)->buf;
    uint32_t second2 = stolenvalueData->second;
    uint32_t newSize2 = buf2->size + 4;
    if (newSize2 > buf2->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(buf2, newSize2);
    }
    uint32_t off2 = buf2->size;
    *reinterpret_cast<uint32_t*>(buf2->data + off2) = second2;
    buf2->size = newSize2;
    return true;
}
}   // namespace ns_PlayerCharacter_lambda_b978f028_operator_call

// @f4 0x140ec6440  game/ai/PlayerCharacter.cpp:8493
namespace ns_PlayerCharacter_lambda_5584a889_operator_call {
// BGSSaveGameBuffer has vtable at +0x0, then fields at +0x8, +0x10, +0x14
struct BGSSaveGameBuffer {
    void*       _vtable;        // +0x00
    void*       pBuffer;        // +0x08
    uint32_t    iBufferSize;    // +0x10
    uint32_t    iBufferPosition;// +0x14
};

void BGSSaveGameBuffer_SaveFormID_TESForm(BGSSaveGameBuffer* buffer, const TESForm* form, int32_t a3); // BGSSaveGameBuffer::SaveFormID
void BGSSaveGameBuffer_ExpandBuffer(BGSSaveGameBuffer* buffer, uint32_t newSize);                // BGSSaveGameBuffer::ExpandBuffer

int64_t PlayerCharacter_lambda_5584a889_operator_call(BGSSaveGameBuffer*** buffer, const TESForm** pfaction, int16_t* ownerfactionData) {
    BGSSaveGameBuffer_SaveFormID_TESForm(**buffer, *pfaction, 0);
    for (int64_t i = 4; i != 0; --i) {
        BGSSaveGameBuffer* saveBuffer = **buffer;
        int16_t val = *ownerfactionData;
        uint32_t newPos = saveBuffer->iBufferPosition + 2;
        if (newPos > saveBuffer->iBufferSize) {
            BGSSaveGameBuffer_ExpandBuffer(saveBuffer, newPos);
        }
        ++ownerfactionData;
        *(int16_t*)((uint8_t*)saveBuffer->pBuffer + saveBuffer->iBufferPosition) = val;
        saveBuffer->iBufferPosition = newPos;
    }
    return BSContainer::Continue;
}
}   // namespace ns_PlayerCharacter_lambda_5584a889_operator_call

// @f4 0x140ec64f0  game/ai/PlayerCharacter.cpp:8513
namespace ns_PlayerCharacter_lambda_093ec977_operator_call {
extern "C" void BGSSaveGameBuffer_SaveFormID(void* self, uint32_t a, uint32_t b);
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t count);

struct Buf {
    uint8_t unk00[8];
    void* data;
    uint32_t unk10;
    uint32_t unk14;
};

struct Cls {
    Buf** unk00;
};

extern "C" int PlayerCharacter_lambda_093ec977_operator_call(Cls* self, uint32_t* uiinfoID, uint32_t* sayoncetimestampData)
{
    uint32_t edx = *uiinfoID;
    Buf* buf = *self->unk00;
    BGSSaveGameBuffer_SaveFormID(buf, edx, 0);

    Buf* buf2 = *self->unk00;
    uint32_t ebp = *sayoncetimestampData;
    uint32_t edi = buf2->unk14 + 4;
    if (edi > buf2->unk10) {
        BGSSaveGameBuffer_ExpandBuffer(buf2, edi);
    }
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(buf2->data) + buf2->unk14) = ebp;
    buf2->unk14 = edi;

    Buf* buf3 = *self->unk00;
    float xmm6 = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(sayoncetimestampData) + 4);
    uint32_t edi2 = buf3->unk14 + 4;
    if (edi2 > buf3->unk10) {
        BGSSaveGameBuffer_ExpandBuffer(buf3, edi2);
    }
    *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(buf3->data) + buf3->unk14) = xmm6;
    buf3->unk14 = edi2;

    return BSContainer::Continue;
}
}   // namespace ns_PlayerCharacter_lambda_093ec977_operator_call

// @f4 0x140ec65c0  game/ai/PlayerCharacter.cpp:8574
namespace ns_PlayerCharacter_lambda_4ea82291_operator_call {
class ByteWriter
{
public:
    char pad00[8];
    uint8_t* data;              // 0x08
    uint32_t capacity;          // 0x10
    uint32_t size;              // 0x14
};

struct Saver
{
    ByteWriter* writer;
};

struct Entry
{
    uint32_t id;
    float value;
};

void BGSSaveGameBuffer_SaveFormID(ByteWriter* writer, uint32_t key, uint32_t flag);
void BGSSaveGameBuffer_ExpandBuffer(ByteWriter* writer, uint32_t newCapacity);

int PlayerCharacter_lambda_4ea82291_operator_call(Saver** self, const uint32_t* uiinfoID, const Entry* sayoncetimestampData)
{
    BGSSaveGameBuffer_SaveFormID((*self)->writer, *uiinfoID, 0);

    ByteWriter* writer = (*self)->writer;
    uint32_t id = sayoncetimestampData->id;
    uint32_t newSize = writer->size + 4;
    if (newSize > writer->capacity)
        BGSSaveGameBuffer_ExpandBuffer(writer, newSize);
    *(uint32_t*)&writer->data[writer->size] = id;
    writer->size = newSize;

    writer = (*self)->writer;
    float value = sayoncetimestampData->value;
    newSize = writer->size + 4;
    if (newSize > writer->capacity)
        BGSSaveGameBuffer_ExpandBuffer(writer, newSize);
    *(float*)&writer->data[writer->size] = value;
    writer->size = newSize;
    return BSContainer::Continue;
}
}   // namespace ns_PlayerCharacter_lambda_4ea82291_operator_call

// @f4 0x140ec6690  game/ai/PlayerCharacter.cpp:8579
namespace ns_PlayerCharacter_lambda_9c36b870_operator_call {

struct Reference
{
    char pad000[0x20];
    HandleRefObject handleRef;   // 0x20
};

class ByteWriter
{
public:
    char pad00[8];
    uint8_t* data;              // 0x08
    uint32_t capacity;          // 0x10
    uint32_t size;              // 0x14
};

struct Saver
{
    ByteWriter* writer;
};

struct Entry
{
    uint32_t handle;
    float value;
};

struct ReferenceHolder
{
    Reference* pointer;
};

void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(uint32_t* handle, Reference** reference);
void BGSSaveGameBuffer_SaveFormID_TESForm(ByteWriter* writer, Reference* reference, uint32_t flag);
void BGSSaveGameBuffer_ExpandBuffer(ByteWriter* writer, uint32_t newCapacity);

int PlayerCharacter_lambda_9c36b870_operator_call(Saver** self, const Entry* entry)
{
    uint32_t handle = entry->handle;
    ByteWriter* first = (*self)->writer;
    Reference* found = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&handle, &found);
    ReferenceHolder holder;
    holder.pointer = found;
    BGSSaveGameBuffer_SaveFormID_TESForm(first, holder.pointer, 0);
    if (holder.pointer)
    {
        HandleRefObject* ref = &holder.pointer->handleRef;
        if ((_InterlockedDecrement(&ref->refCount) & 0x3ff) == 0)
            ref->DeleteThis();
    }
    ByteWriter* writer = (*self)->writer;
    float value = entry->value;
    uint32_t newSize = writer->size + 4;
    if (newSize > writer->capacity)
        BGSSaveGameBuffer_ExpandBuffer(writer, newSize);
    *(float*)&writer->data[writer->size] = value;
    writer->size = newSize;
    return BSContainer::Continue;
}
}   // namespace ns_PlayerCharacter_lambda_9c36b870_operator_call

// @f4 0x140ec6750  game/ai/PlayerCharacter.cpp:8771
class NegatedResultSource;
bool BGSInstancedQuestObjective_IsValid(NegatedResultSource* source);   // the check

// src: the function's name is not known. Stores the inverse of BGSInstancedQuestObjective_IsValid(second argument) through the third and
// returns 1.
uint32_t PlayerCharacter_lambda_f7a89a05_operator_call(void* owner, NegatedResultSource* source, bool* result)
{
    *result = !BGSInstancedQuestObjective_IsValid(source);
    return 1;
}

// @f4 0x140ec6780  game/ai/PlayerCharacter.cpp:8774
class NegatedResultSource;
bool BGSInstancedQuestObjective_IsValid(NegatedResultSource* source, bool* result);   // the check

// src: the function's name is not known. Stores the inverse of BGSInstancedQuestObjective_IsValid through the second argument and returns 1.
uint32_t PlayerCharacter_lambda_f7a89a05_helper_func_cdecl(NegatedResultSource* source, bool* result)
{
    *result = !BGSInstancedQuestObjective_IsValid(source, result);
    return 1;
}

// @f4 0x140ec67e0  game/ai/PlayerCharacter.cpp:9591


struct hknpBodyId
{
    uint32_t m_serialAndIndex;
};

struct ReadAccessGuard
{
    ReadAccessGuard(hknpThreadSafetyCheck& c) throw() : m_check(c) { m_check.acquireReadAccess(); }
    ~ReadAccessGuard() throw() { m_check.releaseReadAccess(); }

    hknpThreadSafetyCheck& m_check;
};

class hknpBody
{
public:
    char pad00[0x60];
    hknpBodyId m_id;                // 0x60
    char pad64[0x90 - 0x64];
};

class hknpWorld
{
public:
    const hkVector4f& getBodyLinearVelocity(hknpBodyId bodyId) const;

    const hknpBody& getBody(hknpBodyId bodyId) const
    {
        ReadAccessGuard guard(const_cast<hknpThreadSafetyCheck&>(m_threadSafetyCheck));
        return m_bodies[(int)bodyId.m_serialAndIndex];
    }

    char pad00[0x20];
    hknpBody* m_bodies;             // 0x20
    char pad28[0x690 - 0x28];
    hknpThreadSafetyCheck m_threadSafetyCheck;   // 0x690
};

class hknpBSWorld : public hknpWorld
{
public:
    void setBodyLinearVelocity(hknpBodyId bodyId, const hkVector4f& velocity);
};

class bhkNPCollisionObject
{
public:
    static bhkNPCollisionObject* Getbhk(const hknpBody& arBody);
};

namespace TESHavokUtilities
{
    void SetPlayerGrabThrownObject(bhkNPCollisionObject* apObject);
}

class hknpSpringAction
{
public:
    char pad00[0x18];
    hknpBodyId m_bodyIdA;           // 0x18
};

// Captures of the PlayerCharacter.cpp spring-action lambda (by reference).
struct Lambda
{
    hknpBSWorld*& pWorld;
    const hkVector4f& velocityChange;

    int PlayerCharacter_lambda_4d534566_operator_call(hknpSpringAction* const& arSpringAction) const;
};

// src: PC_PDB_2019 0x140ec67e0 (<lambda_4d5345662a5b0e5d5dff408d36a7a15d>::operator())
int Lambda::PlayerCharacter_lambda_4d534566_operator_call(hknpSpringAction* const& arSpringAction) const
{
    const hknpBody& body = pWorld->getBody(arSpringAction->m_bodyIdA);
    TESHavokUtilities::SetPlayerGrabThrownObject(bhkNPCollisionObject::Getbhk(body));
    hkVector4f newLinVel;
    newLinVel.setAdd(velocityChange, pWorld->getBodyLinearVelocity(body.m_id));
    pWorld->setBodyLinearVelocity(body.m_id, newLinVel);
    return 1;
}

// @f4 0x140ec68b0  game/ai/PlayerCharacter.cpp:9651
extern "C" float bhkNPCollisionObject_GetMass(void* self);

struct Obj {
    void** unk00;
    float* unk08;
};

extern "C" int PlayerCharacter_lambda_505fc073_operator_call(Obj* self, void* arg)
{
    if (arg != nullptr) {
        float f = bhkNPCollisionObject_GetMass(arg);
        float* p = self->unk08;
        if (f > *p) {
            *p = f;
            *self->unk00 = arg;
        }
    }
    return 0;
}

// @f4 0x140ec6920  game/ai/PlayerCharacter.cpp:10455
struct VObject {
    virtual void Unk_00();
    virtual void Unk_01();
};

int BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(__int64, __int64);
int Actor_IsFollowing_2(__int64, __int64);

int PlayerCharacter_lambda_91616393_operator_call(__int64 obj, __int64 value, __int64 obj2)
{
    __int64 value2;
    __int64 value3;
    __int64 ptr;
    __int64 ptr2;
    __int64 ptr3;
    __int64 value4;
    __int64 value5;
    __int64 ptr4;
    unsigned int interlockedDecrement;
    unsigned int result;
    __int64 ptr5;
    unsigned int value7;
    value2 = (__int64)&ptr;
    value3 = value;
    ptr = 0;
    ptr2 = BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(value3, value2);
    ptr3 = ptr;
    if (ptr3 != 0) {
        value4 = *(__int64*)obj;
        value5 = ptr3;
        ptr2 = Actor_IsFollowing_2(value5, value4);
        if ((unsigned char)ptr2 != 0) {
            ptr2 = *(__int64*)(obj + 8);
            *(int*)ptr2 += 1;
            goto done;
        }
    }
    *(unsigned char*)obj2 = 1;
    done:
    if (ptr3 != 0) {
        ptr4 = ptr3 + 32;
        ptr5 = (__int64)(int*)(ptr4 + 8);
        interlockedDecrement = (int)_InterlockedDecrement((long*)ptr5);
        value7 = interlockedDecrement & 1023;
        if (value7 == 0) {
            *(__int64*)ptr4;
            ((VObject*)ptr4)->Unk_01();
        }
    }
    result = 1;
    return result;
}

// @f4 0x140ec69b0  game/ai/PlayerCharacter.cpp:11973
void ImageSpaceModifierInstanceForm_Trigger(void*, float, int);
void* TESImageSpaceModifier_GetConcussion();

void FireConcussionIMod()
{
    ImageSpaceModifierInstanceForm_Trigger(TESImageSpaceModifier_GetConcussion(), 1.5f, 0);
}

// @f4 0x140ec6b00  game/ai/PlayerCharacter.cpp:13557
namespace ns_PlayerCharacter_lambda_e76a39da_operator_call {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x20];
    Object2* m20; // +0x20
};

struct Object2
{
    virtual void vf0();
    virtual void DeleteThis();
    int m_uiRefCount; // +0x8
    uint8_t padc[0x94];
    float ma0; // +0xa0
    float ma4; // +0xa4
    float ma8; // +0xa8
};

struct Object3
{
    Object4* m0; // +0x0
};

struct Object4
{
    float m0; // +0x0
    float m4; // +0x4
    float m8; // +0x8
};

int PlayerCharacter_lambda_e76a39da_operator_call(Object3* apArg1, Object* apMuzzleFlash)
{
    Object2* value = apMuzzleFlash->m20;
    if (value)
    {
        _InterlockedIncrement((long*)&value->m_uiRefCount);
        float f0 = value->ma0;
        float f1 = value->ma4;
        float f2 = value->ma8;
        std::atomic_signal_fence(std::memory_order_seq_cst);
        Object4* p = apArg1->m0;
        float d0 = f0 - p->m0;
        std::atomic_signal_fence(std::memory_order_seq_cst);
        float d1 = f1 - p->m4;
        float d2 = f2 - p->m8;
        value->ma0 = d0;
        value->ma4 = d1;
        value->ma8 = d2;
        if (_InterlockedDecrement((long*)&value->m_uiRefCount) == 0)
        {
            value->DeleteThis();
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_PlayerCharacter_lambda_e76a39da_operator_call

// @f4 0x140ec6ff0  game/ai/PlayerCharacter.cpp:13790
// The shared state pointer.  src: reasoned name
extern "C" void* BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData;

// Reports whether the argument carries a live reference.  src: traced callee
extern "C" bool TESObjectCELL_HasAttachedCombinedObjects(void* argument);
// Reports whether the shared state owns the given id.  src: traced callee
extern "C" bool BSPrecomputedVisibility_MultiCellVisibilityData_IsCellVisibilityActive(void* state, uint32_t id);

// The state object; the flag byte sits at +0xe00.  src: reasoned name
struct State {
    uint8_t m_pad00[0xe00];
    uint8_t m_bit0 : 1;
    uint8_t m_bit1 : 1;
    uint8_t m_bit2 : 1;
    uint8_t m_bit3 : 1;
    uint8_t m_bit4 : 1;
    uint8_t m_bit5 : 1;
    uint8_t m_bit6 : 1;
    uint8_t m_bit7 : 1;
};

// The owner: a pointer to the state.  src: reasoned name
struct Owner {
    State* m_state00;  // +0x00
};

// The argument passed by the caller.  src: reasoned name
struct Argument {
    uint8_t m_pad00[0x14];
    uint32_t m_field14;        // +0x14
    uint8_t m_pad18[0xee - 0x18];
    uint16_t m_wordEE;         // +0xee
};

// src: reasoned name — updates and returns the state's third flag.
bool PlayerCharacter_lambda_50357a28_operator_call(Owner* owner, Argument* argument)
{
    owner->m_state00->m_bit3 = (argument->m_wordEE == 0)
        || (TESObjectCELL_HasAttachedCombinedObjects(argument)
            && BSPrecomputedVisibility_MultiCellVisibilityData_IsCellVisibilityActive(BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData, argument->m_field14));

    return owner->m_state00->m_bit3 != 0;
}
