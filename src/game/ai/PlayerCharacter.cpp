// Functions of game/ai/PlayerCharacter in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define NIPOINT2_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiMatrix3.h"
#include "BaseFormComponent.h"
#include "BSTArray.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>
#include <time.h>
#include <xmmintrin.h>
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "TESForm.h"
#include "BSSpinLock.h"
#include "NiAVObject.h"
#include <new>
#include <stddef.h>
#include <emmintrin.h>
#include "NiPoint2.h"
#include "Actor.h"
#include "TESObjectREFR.h"
#include "BSTArray_inst.h"
#include "NiTransform.h"
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>
#include <math.h>
#include "Setting.h"
#include "BSFixedString.h"
#include "BSScrapArray.h"
#include "BSReadWriteLock.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "BSHandleRefObject.h"
#include "IAnimationGraphManagerHolder.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include "BSTSmartPointer_ExtraDataList_BSTSmartPointerIntrusiveRefCoun_02fcbc.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "BSPointerHandle.h"
#include "AIProcess.h"
#include "OBJ_REFR.h"
#include <float.h>
#include "shared/BGSEquipIndex.h"
#include "shared/BGSObjectInstanceT.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/IMovementPlayerControlsFilter.h"
#include "shared/ManagedObject.h"
#include "shared/QUEST_DATA.h"
#include "shared/RefCount.h"
#include "shared/RefCounted.h"
#include "shared/Scratch.h"
#include "shared/TwoPointers.h"
#include "shared/Vector4.h"
#include "BSTSingletonImplicit.h"
#include "shared/HandleManager.h"
#include "shared/TESObjectWEAP.h"
#include "shared/NiTObjectArray.h"
#include "NiPointer.h"
#include "SEX.h"
#include "BSSoundHandle.h"
#include "shared/BSTAtomicValue.h"
#include "shared/BSTArrayConstIterator.h"
#include "shared/BGSObjectInstance.h"
#include "shared/BSStaticStringT.h"
#include "shared/BSAudioManager.h"
#include "shared/TESDataHandler.h"
#include "NiPoint3A.h"
#include "IMovementInterface.h"
#include "BSExtraData.h"
#include "shared/BSIntToType.h"
#include "fields/PlayerCharacter.h"
#include "types/ExtraDataList.h"
#include "types/TBO_InstanceData.h"
#include "types/TESContainer.h"
#include "types/NiCollisionObject.h"
#include "types/NiRTTI.h"
#include "types/MenuTopicManager.h"
#include "types/UI.h"
#include "types/BSLight.h"
#include "types/BGSActorCellEvent.h"
#include "types/BGSLocation.h"
#include "types/TESObject.h"
#include "types/TESTopicInfo.h"
#include "types/Calendar.h"
#include "types/SayOnceTimeStampStruct.h"
#include "types/TESObjectCELL.h"
#include "types/LOADED_REF_DATA.h"
#include "types/NiNode.h"
#include "types/AimModel.h"
#include "MagicTarget.h"
#include "types/Main.h"
#include "types/Sky.h"
#include "types/PlayerCamera.h"
#include "types/NiCamera.h"
#include "types/BSSceneGraph.h"
#include "types/MenuModeChangeEvent.h"
#include "types/TESFaction.h"
#include "types/ExteriorCellLoader.h"
#include "enums/BGSInventoryListEvent.h"
#include "enums/BSEventNotifyControl.h"
#include "enums/CHARISMA_CHALLENGE_SUCCESS.h"
#include "enums/COMMAND_TYPE.h"
#include "enums/DEFAULT_OBJECT.h"
#include "enums/DifficultyLevel.h"
#include "enums/INPUT_DEVICE_LIGHT_STATE.h"
#include "enums/MagicSystem.h"
#include "enums/PACK_LOC_TYPE.h"
#include "enums/PLAYER_ACTION.h"
#include "enums/PTYPE.h"
#include "enums/WARNING_TYPES.h"
#include "types/BGSEntryPoint.h"
#include "types/BGSRelationship.h"

// @f4 0x140e958a0  VC/time.inl:132
// The linker folds every out-of-line copy of the VC++ 2012 CRT inline
// time() to this one thunk, a tail call on the CRT's _time64 entry.

__time64_t time_PlayerCharacter(__time64_t *timer)
{
    return _time64(timer);
}

// @f4 0x140e958b0  bsmain/BSModelDB.h:365
TwoPointers* PlayerCharacter_lambda_3763db3e_ctor(TwoPointers* ptr, void* first, void* second)
{
    ptr->first = first;
    ptr->second = second;
    return ptr;
}

// @f4 0x140e958d0  bsmain/BSModelDB.h:365
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool PlayerCharacter_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::PlayerCharacter_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}

// @f4 0x140e95910  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:74
// One Newton-Raphson step refining an approximate reciprocal of four floats.
__m128 hkMath_quadReciprocal_PlayerCharacter(const __m128* values)
{
    const __m128 estimate = _mm_rcp_ps(*values);
    const __m128 product = _mm_mul_ps(*values, estimate);
    return _mm_mul_ps(_mm_sub_ps(_mm_set1_ps(2.0f), product), estimate);
}

// @f4 0x140e95930  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:104
// Reciprocal square root of four values with one Newton-Raphson refinement step.
__m128 hkMath_quadReciprocalSquareRoot_PlayerCharacter(const Vector4* vector)
{
    const __m128 estimate = _mm_rsqrt_ps(vector->value);
    const __m128 squared = _mm_mul_ps(_mm_mul_ps(vector->value, estimate), estimate);
    const __m128 residual = _mm_sub_ps(_mm_set1_ps(3.0f), squared);
    return _mm_mul_ps(residual, _mm_mul_ps(_mm_set1_ps(0.5f), estimate));
}

// @f4 0x140e95960  bsmain/BSQueuedResourceCollection.h:216
uint32_t *PlayerCharacter_lambda_3917b636_ctor(uint32_t *destination, const uint32_t *source) {
  *destination = *source;
  return destination;
}

// @f4 0x140e95970  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PlayerCharacter_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool PlayerCharacter_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_PlayerCharacter_lambda_3917b636_operator_call

// @f4 0x140e959c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PlayerCharacter_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PlayerCharacter_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_PlayerCharacter_lambda_4b841932_operator_call

// @f4 0x140e95a30  bsmain/Setting.h:704
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int PlayerCharacter_lambda_b4f61d57_operator_call(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}

// @f4 0x140e95a90  bsmain/Setting.h:728
struct Item;
struct Unused;
// Tests items.  src: reasoned name
struct Checker {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual bool Check(Item* item) = 0;  // vtable +0x20
};

// A callback's captured state: where the combined answer goes, and the checker.  src: reasoned name
struct CheckAll {
    bool* result;
    Checker* checker;
};

// Folds the checker's answer for the item into the result; always continues.
int PlayerCharacter_lambda_8070c6ed_operator_call(CheckAll* state, Unused* unused, Item* item)
{
    if (item)
        *state->result &= state->checker->Check(item);
    return 1;
}

// @f4 0x140e95ad0  game/ai/PlayerCharacter.cpp:641
struct Object;
struct Owner;
Owner* CriticalHitEvent_QEventSource(Object* object);
void BSTEventSource_CriticalHitEvent_Event_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void CriticalHitEvent_RegisterSink(Object* object)
{
    BSTEventSource_CriticalHitEvent_Event_RegisterSink(CriticalHitEvent_QEventSource(object), object);
}

// @f4 0x140e95b00  game/ai/PlayerCharacter.cpp:646
namespace ns_CriticalHitEvent_UnregisterSink {
struct Object;
struct Owner;
Owner* CriticalHitEvent_QEventSource(Object* object);
void BSTEventSource_CriticalHitEvent_Event_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void CriticalHitEvent_UnregisterSink(Object* apSink)
{
    BSTEventSource_CriticalHitEvent_Event_UnregisterSink(CriticalHitEvent_QEventSource(apSink), apSink);
}
}   // namespace ns_CriticalHitEvent_UnregisterSink

// @f4 0x140e95b30  game/ai/PlayerCharacter.cpp:676
namespace ns_BobbleheadCollected_RegisterSink {
struct Object;
struct Owner;
Owner* BobbleheadCollected_QEventSource(Object* object);
void BSTEventSource_BobbleheadCollected_Event_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void BobbleheadCollected_RegisterSink(Object* apSink)
{
    BSTEventSource_BobbleheadCollected_Event_RegisterSink(BobbleheadCollected_QEventSource(apSink), apSink);
}
}   // namespace ns_BobbleheadCollected_RegisterSink

// @f4 0x140e95b60  game/ai/PlayerCharacter.cpp:676
namespace ns_BobbleheadCollected_UnregisterSink {
struct Object;
struct Owner;
Owner* BobbleheadCollected_QEventSource(Object* object);
void BSTEventSource_BobbleheadCollected_Event_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void BobbleheadCollected_UnregisterSink(Object* apSink)
{
    BSTEventSource_BobbleheadCollected_Event_UnregisterSink(BobbleheadCollected_QEventSource(apSink), apSink);
}
}   // namespace ns_BobbleheadCollected_UnregisterSink

// @f4 0x140e95b90  game/ai/PlayerCharacter.cpp:676
struct Manager;

Manager* BobbleheadCollected_QEventSource();
void BSTEventSource_BobbleheadCollected_Event_Notify(Manager* manager, Scratch* scratch);

// Runs the step on the current manager.
void BobbleheadCollected_NotifyOfBobbleheadCollected()
{
    Scratch scratch;
    BSTEventSource_BobbleheadCollected_Event_Notify(BobbleheadCollected_QEventSource(), &scratch);
}

// @f4 0x140e95bc0  game/ai/PlayerCharacter.cpp:677
namespace ns_Bounty_RegisterSink {
struct Object;
struct Owner;
Owner* Bounty_QEventSource(Object* object);
void BSTEventSource_Bounty_Event_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void Bounty_RegisterSink(Object* apSink)
{
    BSTEventSource_Bounty_Event_RegisterSink(Bounty_QEventSource(apSink), apSink);
}
}   // namespace ns_Bounty_RegisterSink

// @f4 0x140e95bf0  game/ai/PlayerCharacter.cpp:677
namespace ns_Bounty_UnregisterSink {
struct Object;
struct Owner;
Owner* Bounty_QEventSource(Object* object);
void BSTEventSource_Bounty_Event_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void Bounty_UnregisterSink(Object* apSink)
{
    BSTEventSource_Bounty_Event_UnregisterSink(Bounty_QEventSource(apSink), apSink);
}
}   // namespace ns_Bounty_UnregisterSink

// @f4 0x140e95c20  game/ai/PlayerCharacter.cpp:677
namespace ns_Bounty_NotifyOfBounty {
class TESFaction;
// src: reasoned layout from this function: the record passed on
struct Event {
    void* pointer;    // 00
    int32_t first;    // 08
    int32_t second;   // 0C
};

class TripleHandler;
TripleHandler* Bounty_QEventSource();                                              // the handler
void BSTEventSource_Bounty_Event_Notify(TripleHandler* handler, Event* argument);   // takes the record

// src: the function's name is not known. Passes the three arguments, as one record, to the handler from Bounty_QEventSource.
void Bounty_NotifyOfBounty(void* apInFaction, int32_t aiCurrentBounty, int32_t aiOldBounty)
{
    Event argument = { apInFaction, aiCurrentBounty, aiOldBounty };
    BSTEventSource_Bounty_Event_Notify(Bounty_QEventSource(), &argument);
}
}   // namespace ns_Bounty_NotifyOfBounty

// @f4 0x140e95c50  game/ai/PlayerCharacter.cpp:678
namespace ns_ChestLooted_RegisterSink {
struct Object;
struct Owner;
Owner* ChestLooted_QEventSource(Object* object);
void BSTEventSource_ChestLooted_Event_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void ChestLooted_RegisterSink(Object* apSink)
{
    BSTEventSource_ChestLooted_Event_RegisterSink(ChestLooted_QEventSource(apSink), apSink);
}
}   // namespace ns_ChestLooted_RegisterSink

// @f4 0x140e95c80  game/ai/PlayerCharacter.cpp:678
struct Object;
struct Owner;
Owner* ChestLooted_QEventSource(Object* object);
void BSTEventSource_ChestLooted_Event_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void ChestLooted_UnregisterSink(Object* object)
{
    BSTEventSource_ChestLooted_Event_UnregisterSink(ChestLooted_QEventSource(object), object);
}

// @f4 0x140e95cb0  game/ai/PlayerCharacter.cpp:678
namespace ns_ChestLooted_NotifyOfChestLooted {
uint64_t ChestLooted_QEventSource();
uint64_t BSTEventSource_ChestLooted_Event_Notify(uint64_t, uint64_t);

uint64_t ChestLooted_NotifyOfChestLooted(uint64_t ahChest)
{
    uint32_t outputValue1;
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(ahChest);
    outputValue1 = value1;
    const uint64_t callResult1 = ChestLooted_QEventSource();
    const uint64_t callResult2 = BSTEventSource_ChestLooted_Event_Notify(callResult1, reinterpret_cast<uintptr_t>(&outputValue1));
    return callResult2;
}
}   // namespace ns_ChestLooted_NotifyOfChestLooted

// @f4 0x140e95ce0  game/ai/PlayerCharacter.cpp:679
namespace ns_CorpseEaten_RegisterSink {
struct Object;
struct Owner;
Owner* CorpseEaten_QEventSource(Object* object);
void BSTEventSource_CorpseEaten_Event_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void CorpseEaten_RegisterSink(Object* apSink)
{
    BSTEventSource_CorpseEaten_Event_RegisterSink(CorpseEaten_QEventSource(apSink), apSink);
}
}   // namespace ns_CorpseEaten_RegisterSink

// @f4 0x140e95d10  game/ai/PlayerCharacter.cpp:679
namespace ns_CorpseEaten_UnregisterSink {
struct Object;
struct Owner;
Owner* CorpseEaten_QEventSource(Object* object);
void BSTEventSource_CorpseEaten_Event_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void CorpseEaten_UnregisterSink(Object* apSink)
{
    BSTEventSource_CorpseEaten_Event_UnregisterSink(CorpseEaten_QEventSource(apSink), apSink);
}
}   // namespace ns_CorpseEaten_UnregisterSink

// @f4 0x140e95d40  game/ai/PlayerCharacter.cpp:679
struct Manager;

Manager* CorpseEaten_QEventSource();
void BSTEventSource_CorpseEaten_Event_Notify(Manager* manager, Scratch* scratch);

// Runs the step on the current manager.
void CorpseEaten_NotifyOfCorpseEaten()
{
    Scratch scratch;
    BSTEventSource_CorpseEaten_Event_Notify(CorpseEaten_QEventSource(), &scratch);
}

// @f4 0x140e95d70  game/ai/PlayerCharacter.cpp:680
namespace ns_CustomMarkerUpdate_RegisterSink {
struct Object;
struct Owner;
Owner* CustomMarkerUpdate_QEventSource(Object* object);
void BSTEventSource_CustomMarkerUpdate_Event_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void CustomMarkerUpdate_RegisterSink(Object* apSink)
{
    BSTEventSource_CustomMarkerUpdate_Event_RegisterSink(CustomMarkerUpdate_QEventSource(apSink), apSink);
}
}   // namespace ns_CustomMarkerUpdate_RegisterSink

// @f4 0x140e95da0  game/ai/PlayerCharacter.cpp:680
namespace ns_CustomMarkerUpdate_UnregisterSink {
struct Object;
struct Owner;
Owner* CustomMarkerUpdate_QEventSource(Object* object);
void BSTEventSource_CustomMarkerUpdate_Event_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void CustomMarkerUpdate_UnregisterSink(Object* apSink)
{
    BSTEventSource_CustomMarkerUpdate_Event_UnregisterSink(CustomMarkerUpdate_QEventSource(apSink), apSink);
}
}   // namespace ns_CustomMarkerUpdate_UnregisterSink

// @f4 0x140e95dd0  game/ai/PlayerCharacter.cpp:680
namespace ns_CustomMarkerUpdate_NotifyOfCustomMarkerUpdate {
struct Manager;

Manager* CustomMarkerUpdate_QEventSource();
void BSTEventSource_CustomMarkerUpdate_Event_Notify(Manager* manager, Scratch* scratch);

// Runs the step on the current manager.
void CustomMarkerUpdate_NotifyOfCustomMarkerUpdate()
{
    Scratch scratch;
    BSTEventSource_CustomMarkerUpdate_Event_Notify(CustomMarkerUpdate_QEventSource(), &scratch);
}
}   // namespace ns_CustomMarkerUpdate_NotifyOfCustomMarkerUpdate

// @f4 0x140e95e00  game/ai/PlayerCharacter.cpp:681
struct Object;
struct Owner;
Owner* DaysJailed_QEventSource(Object* object);
void BSTEventSource_DaysJailed_Event_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void DaysJailed_RegisterSink(Object* object)
{
    BSTEventSource_DaysJailed_Event_RegisterSink(DaysJailed_QEventSource(object), object);
}

// @f4 0x140e95e30  game/ai/PlayerCharacter.cpp:681
namespace ns_DaysJailed_UnregisterSink {
struct Object;
struct Owner;
Owner* DaysJailed_QEventSource(Object* object);
void BSTEventSource_DaysJailed_Event_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void DaysJailed_UnregisterSink(Object* apSink)
{
    BSTEventSource_DaysJailed_Event_UnregisterSink(DaysJailed_QEventSource(apSink), apSink);
}
}   // namespace ns_DaysJailed_UnregisterSink

// @f4 0x140e95e60  game/ai/PlayerCharacter.cpp:681
namespace ns_DaysJailed_NotifyOfDaysJailed {
void* DaysJailed_QEventSource();
void BSTEventSource_DaysJailed_Event_Notify(void* apThis, int* apValue);

void DaysJailed_NotifyOfDaysJailed(int aiValue)
{
	int iValue = aiValue;
	BSTEventSource_DaysJailed_Event_Notify(DaysJailed_QEventSource(), &iValue);
}
}   // namespace ns_DaysJailed_NotifyOfDaysJailed

// @f4 0x140e95e90  game/ai/PlayerCharacter.cpp:682
namespace ns_FatmanDeaths_RegisterSink {
struct Object;
struct Owner;
Owner* FatmanDeaths_QEventSource(Object* object);
void BSTEventSource_FatmanDeaths_Event_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FatmanDeaths_RegisterSink(Object* apSink)
{
    BSTEventSource_FatmanDeaths_Event_RegisterSink(FatmanDeaths_QEventSource(apSink), apSink);
}
}   // namespace ns_FatmanDeaths_RegisterSink

// @f4 0x140e95ec0  game/ai/PlayerCharacter.cpp:682
struct Object;
struct Owner;
Owner* FatmanDeaths_QEventSource(Object* object);
void BSTEventSource_FatmanDeaths_Event_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FatmanDeaths_UnregisterSink(Object* object)
{
    BSTEventSource_FatmanDeaths_Event_UnregisterSink(FatmanDeaths_QEventSource(object), object);
}

// @f4 0x140e95ef0  game/ai/PlayerCharacter.cpp:682
namespace ns_FatmanDeaths_NotifyOfFatmanDeaths {
class Actor;
void* FatmanDeaths_QEventSource();
void BSTEventSource_FatmanDeaths_Event_Notify(void* apThis, void** apValue);

void FatmanDeaths_NotifyOfFatmanDeaths(Actor* apValue)
{
	void* pValue = apValue;
	BSTEventSource_FatmanDeaths_Event_Notify(FatmanDeaths_QEventSource(), &pValue);
}
}   // namespace ns_FatmanDeaths_NotifyOfFatmanDeaths

// @f4 0x140e95f20  game/ai/PlayerCharacter.cpp:683
namespace ns_FinePaid_RegisterSink {
struct Object;
struct Owner;
Owner* FinePaid_QEventSource(Object* object);
void BSTEventSource_FinePaid_Event_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FinePaid_RegisterSink(Object* apSink)
{
    BSTEventSource_FinePaid_Event_RegisterSink(FinePaid_QEventSource(apSink), apSink);
}
}   // namespace ns_FinePaid_RegisterSink

// @f4 0x140e95f50  game/ai/PlayerCharacter.cpp:683
namespace ns_FinePaid_UnregisterSink {
struct Object;
struct Owner;
Owner* FinePaid_QEventSource(Object* object);
void BSTEventSource_FinePaid_Event_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FinePaid_UnregisterSink(Object* apSink)
{
    BSTEventSource_FinePaid_Event_UnregisterSink(FinePaid_QEventSource(apSink), apSink);
}
}   // namespace ns_FinePaid_UnregisterSink

// @f4 0x140e95f80  game/ai/PlayerCharacter.cpp:683
void* FinePaid_QEventSource();
void BSTEventSource_FinePaid_Event_Notify(void* apThis, int* apValue);

void FinePaid_NotifyOfFinePaid(int aiValue)
{
	int iValue = aiValue;
	BSTEventSource_FinePaid_Event_Notify(FinePaid_QEventSource(), &iValue);
}

// @f4 0x140e95fb0  game/ai/PlayerCharacter.cpp:684
namespace ns_FusionCoreConsumed_RegisterSink {
struct Object;
struct Owner;
Owner* FusionCoreConsumed_QEventSource(Object* object);
void BSTEventSource_FusionCoreConsumed_Event_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FusionCoreConsumed_RegisterSink(Object* apSink)
{
    BSTEventSource_FusionCoreConsumed_Event_RegisterSink(FusionCoreConsumed_QEventSource(apSink), apSink);
}
}   // namespace ns_FusionCoreConsumed_RegisterSink

// @f4 0x140e95fe0  game/ai/PlayerCharacter.cpp:684
namespace ns_FusionCoreConsumed_UnregisterSink {
struct Object;
struct Owner;
Owner* FusionCoreConsumed_QEventSource(Object* object);
void BSTEventSource_FusionCoreConsumed_Event_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FusionCoreConsumed_UnregisterSink(Object* apSink)
{
    BSTEventSource_FusionCoreConsumed_Event_UnregisterSink(FusionCoreConsumed_QEventSource(apSink), apSink);
}
}   // namespace ns_FusionCoreConsumed_UnregisterSink

// @f4 0x140e96010  game/ai/PlayerCharacter.cpp:684
namespace ns_FusionCoreConsumed_NotifyOfFusionCoreConsumed {
struct Manager;

Manager* FusionCoreConsumed_QEventSource();
void BSTEventSource_FusionCoreConsumed_Event_Notify(Manager* manager, Scratch* scratch);

// Runs the step on the current manager.
void FusionCoreConsumed_NotifyOfFusionCoreConsumed()
{
    Scratch scratch;
    BSTEventSource_FusionCoreConsumed_Event_Notify(FusionCoreConsumed_QEventSource(), &scratch);
}
}   // namespace ns_FusionCoreConsumed_NotifyOfFusionCoreConsumed

// @f4 0x140e96040  game/ai/PlayerCharacter.cpp:685
struct Object;
struct Owner;
Owner* FusionCoreEjected_QEventSource(Object* object);
void BSTEventSource_FusionCoreEjected_Event_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FusionCoreEjected_RegisterSink(Object* object)
{
    BSTEventSource_FusionCoreEjected_Event_RegisterSink(FusionCoreEjected_QEventSource(object), object);
}

// @f4 0x140e96070  game/ai/PlayerCharacter.cpp:685
namespace ns_FusionCoreEjected_UnregisterSink {
// Resolves the object through its source helper and forwards both the result and the
// original argument to the sink.
void* FusionCoreEjected_QEventSource(void* a1);
void* BSTEventSource_FusionCoreEjected_Event_UnregisterSink(void* a1, void* a2);

void* FusionCoreEjected_UnregisterSink(void* apSink) {
    return BSTEventSource_FusionCoreEjected_Event_UnregisterSink(FusionCoreEjected_QEventSource(apSink), apSink);
}
}   // namespace ns_FusionCoreEjected_UnregisterSink

// @f4 0x140e960a0  game/ai/PlayerCharacter.cpp:685
namespace ns_FusionCoreEjected_NotifyOfFusionCoreEjected {
struct Manager;

Manager* FusionCoreEjected_QEventSource();
void BSTEventSource_FusionCoreEjected_Event_Notify(Manager* manager, Scratch* scratch);

// Runs the step on the current manager.
void FusionCoreEjected_NotifyOfFusionCoreEjected()
{
    Scratch scratch;
    BSTEventSource_FusionCoreEjected_Event_Notify(FusionCoreEjected_QEventSource(), &scratch);
}
}   // namespace ns_FusionCoreEjected_NotifyOfFusionCoreEjected

// @f4 0x140e960d0  game/ai/PlayerCharacter.cpp:686
namespace ns_HolotapeStateChanged_RegisterSink {
struct Object;
struct Owner;
Owner* HolotapeStateChanged_QEventSource(Object* object);
void BSTEventSource_HolotapeStateChanged_Event_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void HolotapeStateChanged_RegisterSink(Object* apSink)
{
    BSTEventSource_HolotapeStateChanged_Event_RegisterSink(HolotapeStateChanged_QEventSource(apSink), apSink);
}
}   // namespace ns_HolotapeStateChanged_RegisterSink

// @f4 0x140e96100  game/ai/PlayerCharacter.cpp:686
struct Object;
struct Owner;
Owner* HolotapeStateChanged_QEventSource(Object* object);
void BSTEventSource_HolotapeStateChanged_Event_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void HolotapeStateChanged_UnregisterSink(Object* object)
{
    BSTEventSource_HolotapeStateChanged_Event_UnregisterSink(HolotapeStateChanged_QEventSource(object), object);
}

// @f4 0x140e96130  game/ai/PlayerCharacter.cpp:686
namespace ns_HolotapeStateChanged_NotifyOfHolotapeStateChanged {
struct Manager;

Manager* HolotapeStateChanged_QEventSource();
void BSTEventSource_HolotapeStateChanged_Event_Notify(Manager* manager, Scratch* scratch);

// Runs the step on the current manager.
void HolotapeStateChanged_NotifyOfHolotapeStateChanged()
{
    Scratch scratch;
    BSTEventSource_HolotapeStateChanged_Event_Notify(HolotapeStateChanged_QEventSource(), &scratch);
}
}   // namespace ns_HolotapeStateChanged_NotifyOfHolotapeStateChanged

// @f4 0x140e96160  game/ai/PlayerCharacter.cpp:687
namespace ns_InvestmentMade_RegisterSink {
struct Object;
struct Owner;
Owner* InvestmentMade_QEventSource(Object* object);
void BSTEventSource_InvestmentMade_Event_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void InvestmentMade_RegisterSink(Object* apSink)
{
    BSTEventSource_InvestmentMade_Event_RegisterSink(InvestmentMade_QEventSource(apSink), apSink);
}
}   // namespace ns_InvestmentMade_RegisterSink

// @f4 0x140e96190  game/ai/PlayerCharacter.cpp:687
namespace ns_InvestmentMade_UnregisterSink {
struct Object;
struct Owner;
Owner* InvestmentMade_QEventSource(Object* object);
void BSTEventSource_InvestmentMade_Event_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void InvestmentMade_UnregisterSink(Object* apSink)
{
    BSTEventSource_InvestmentMade_Event_UnregisterSink(InvestmentMade_QEventSource(apSink), apSink);
}
}   // namespace ns_InvestmentMade_UnregisterSink

// @f4 0x140e961c0  game/ai/PlayerCharacter.cpp:687
struct Manager;

Manager* InvestmentMade_QEventSource();
void BSTEventSource_InvestmentMade_Event_Notify(Manager* manager, Scratch* scratch);

// Runs the step on the current manager.
void InvestmentMade_NotifyOfInvestmentMade()
{
    Scratch scratch;
    BSTEventSource_InvestmentMade_Event_Notify(InvestmentMade_QEventSource(), &scratch);
}

// @f4 0x140e961f0  game/ai/PlayerCharacter.cpp:688
namespace ns_ItemCrafted_RegisterSink {
struct Object;
struct Owner;
Owner* ItemCrafted_QEventSource(Object* object);
void BSTEventSource_ItemCrafted_Event_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void ItemCrafted_RegisterSink(Object* apSink)
{
    BSTEventSource_ItemCrafted_Event_RegisterSink(ItemCrafted_QEventSource(apSink), apSink);
}
}   // namespace ns_ItemCrafted_RegisterSink

// @f4 0x140e96220  game/ai/PlayerCharacter.cpp:688
namespace ns_ItemCrafted_UnregisterSink {
struct Object;
struct Owner;
Owner* ItemCrafted_QEventSource(Object* object);
void BSTEventSource_ItemCrafted_Event_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void ItemCrafted_UnregisterSink(Object* apSink)
{
    BSTEventSource_ItemCrafted_Event_UnregisterSink(ItemCrafted_QEventSource(apSink), apSink);
}
}   // namespace ns_ItemCrafted_UnregisterSink

// @f4 0x140e96250  game/ai/PlayerCharacter.cpp:688
namespace ns_ItemCrafted_NotifyOfItemCrafted {
char* ItemCrafted_QEventSource();
void BSTEventSource_ItemCrafted_Event_Notify(char*, void*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void ItemCrafted_NotifyOfItemCrafted(char* apWorkbench, char* apRecipe)
{
    struct Local20 {
        char* f0;
        char* f8;
    };
    Local20 out1;
    out1.f0 = apWorkbench;
    out1.f8 = apRecipe;
    char* result1 = ItemCrafted_QEventSource();
    BSTEventSource_ItemCrafted_Event_Notify(result1, &out1);
}
}   // namespace ns_ItemCrafted_NotifyOfItemCrafted

// @f4 0x140e96280  game/ai/PlayerCharacter.cpp:689
struct Object;
struct Owner;
Owner* ItemPickpocketed_QEventSource(Object* object);
void BSTEventSource_ItemPickpocketed_Event_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void ItemPickpocketed_RegisterSink(Object* object)
{
    BSTEventSource_ItemPickpocketed_Event_RegisterSink(ItemPickpocketed_QEventSource(object), object);
}

// @f4 0x140e962b0  game/ai/PlayerCharacter.cpp:689
namespace ns_ItemPickpocketed_UnregisterSink {
struct Object;
struct Owner;
Owner* ItemPickpocketed_QEventSource(Object* object);
void BSTEventSource_ItemPickpocketed_Event_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void ItemPickpocketed_UnregisterSink(Object* apSink)
{
    BSTEventSource_ItemPickpocketed_Event_UnregisterSink(ItemPickpocketed_QEventSource(apSink), apSink);
}
}   // namespace ns_ItemPickpocketed_UnregisterSink

// @f4 0x140e962e0  game/ai/PlayerCharacter.cpp:689
namespace ns_ItemPickpocketed_NotifyOfItemPickpocketed {
char* ItemPickpocketed_QEventSource();
void BSTEventSource_ItemPickpocketed_Event_Notify(char*, void*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void ItemPickpocketed_NotifyOfItemPickpocketed(char* apPickpocket, char* apVictim, bool aFirstItemTaken)
{
    struct Local20 {
        char* f0;
        char* f8;
        uint8_t f10;
    };
    Local20 out1;
    out1.f0 = apPickpocket;
    out1.f8 = apVictim;
    out1.f10 = aFirstItemTaken;
    char* result1 = ItemPickpocketed_QEventSource();
    BSTEventSource_ItemPickpocketed_Event_Notify(result1, &out1);
}
}   // namespace ns_ItemPickpocketed_NotifyOfItemPickpocketed

// @f4 0x140e96310  game/ai/PlayerCharacter.cpp:690
namespace ns_ItemSteal_RegisterSink {
struct Object;
struct Owner;
Owner* ItemSteal_QEventSource(Object* object);
void BSTEventSource_ItemSteal_Event_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void ItemSteal_RegisterSink(Object* apSink)
{
    BSTEventSource_ItemSteal_Event_RegisterSink(ItemSteal_QEventSource(apSink), apSink);
}
}   // namespace ns_ItemSteal_RegisterSink

// @f4 0x140e96340  game/ai/PlayerCharacter.cpp:690
struct Object;
struct Owner;
Owner* ItemSteal_QEventSource(Object* object);
void BSTEventSource_ItemSteal_Event_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void ItemSteal_UnregisterSink(Object* object)
{
    BSTEventSource_ItemSteal_Event_UnregisterSink(ItemSteal_QEventSource(object), object);
}

// @f4 0x140e96370  game/ai/PlayerCharacter.cpp:690
namespace ns_ItemSteal_NotifyOfItemSteal {
void* ItemSteal_QEventSource();
void BSTEventSource_ItemSteal_Event_Notify(void* apThis, int* apValue);

void ItemSteal_NotifyOfItemSteal(unsigned int aiValue)
{
	int iValue = aiValue;
	BSTEventSource_ItemSteal_Event_Notify(ItemSteal_QEventSource(), &iValue);
}
}   // namespace ns_ItemSteal_NotifyOfItemSteal

// @f4 0x140e963a0  game/ai/PlayerCharacter.cpp:691
namespace ns_JailEscape_RegisterSink {
struct Object;
struct Owner;
Owner* JailEscape_QEventSource(Object* object);
void BSTEventSource_JailEscape_Event_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void JailEscape_RegisterSink(Object* apSink)
{
    BSTEventSource_JailEscape_Event_RegisterSink(JailEscape_QEventSource(apSink), apSink);
}
}   // namespace ns_JailEscape_RegisterSink

// @f4 0x140e963d0  game/ai/PlayerCharacter.cpp:691
namespace ns_JailEscape_UnregisterSink {
struct Object;
struct Owner;
Owner* JailEscape_QEventSource(Object* object);
void BSTEventSource_JailEscape_Event_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void JailEscape_UnregisterSink(Object* apSink)
{
    BSTEventSource_JailEscape_Event_UnregisterSink(JailEscape_QEventSource(apSink), apSink);
}
}   // namespace ns_JailEscape_UnregisterSink

// @f4 0x140e96400  game/ai/PlayerCharacter.cpp:691
struct Manager;

Manager* JailEscape_QEventSource();
void BSTEventSource_JailEscape_Event_Notify(Manager* manager, Scratch* scratch);

// Runs the step on the current manager.
void JailEscape_NotifyOfJailEscape()
{
    Scratch scratch;
    BSTEventSource_JailEscape_Event_Notify(JailEscape_QEventSource(), &scratch);
}

// @f4 0x140e96430  game/ai/PlayerCharacter.cpp:692
namespace ns_Jailing_RegisterSink {
struct Object;
struct Owner;
Owner* Jailing_QEventSource(Object* object);
void BSTEventSource_Jailing_Event_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void Jailing_RegisterSink(Object* apSink)
{
    BSTEventSource_Jailing_Event_RegisterSink(Jailing_QEventSource(apSink), apSink);
}
}   // namespace ns_Jailing_RegisterSink

// @f4 0x140e96460  game/ai/PlayerCharacter.cpp:692
namespace ns_Jailing_UnregisterSink {
struct Object;
struct Owner;
Owner* Jailing_QEventSource(Object* object);
void BSTEventSource_Jailing_Event_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void Jailing_UnregisterSink(Object* apSink)
{
    BSTEventSource_Jailing_Event_UnregisterSink(Jailing_QEventSource(apSink), apSink);
}
}   // namespace ns_Jailing_UnregisterSink

// @f4 0x140e96490  game/ai/PlayerCharacter.cpp:692
namespace ns_Jailing_NotifyOfJailing {
struct Manager;

Manager* Jailing_QEventSource();
void BSTEventSource_Jailing_Event_Notify(Manager* manager, Scratch* scratch);

// Runs the step on the current manager.
void Jailing_NotifyOfJailing()
{
    Scratch scratch;
    BSTEventSource_Jailing_Event_Notify(Jailing_QEventSource(), &scratch);
}
}   // namespace ns_Jailing_NotifyOfJailing

// @f4 0x140e964c0  game/ai/PlayerCharacter.cpp:693
struct Object;
struct Owner;
Owner* JunkItemFound_QEventSource(Object* object);
void BSTEventSource_JunkItemFound_Event_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void JunkItemFound_RegisterSink(Object* object)
{
    BSTEventSource_JunkItemFound_Event_RegisterSink(JunkItemFound_QEventSource(object), object);
}

// @f4 0x140e964f0  game/ai/PlayerCharacter.cpp:693
namespace ns_JunkItemFound_UnregisterSink {
struct Object;
struct Owner;
Owner* JunkItemFound_QEventSource(Object* object);
void BSTEventSource_JunkItemFound_Event_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void JunkItemFound_UnregisterSink(Object* apSink)
{
    BSTEventSource_JunkItemFound_Event_UnregisterSink(JunkItemFound_QEventSource(apSink), apSink);
}
}   // namespace ns_JunkItemFound_UnregisterSink

// @f4 0x140e96520  game/ai/PlayerCharacter.cpp:693
namespace ns_JunkItemFound_NotifyOfJunkItemFound {
void* JunkItemFound_QEventSource();
void BSTEventSource_JunkItemFound_Event_Notify(void* apThis, int* apValue);

void JunkItemFound_NotifyOfJunkItemFound(unsigned int aiValue)
{
	int iValue = aiValue;
	BSTEventSource_JunkItemFound_Event_Notify(JunkItemFound_QEventSource(), &iValue);
}
}   // namespace ns_JunkItemFound_NotifyOfJunkItemFound

// @f4 0x140e96550  game/ai/PlayerCharacter.cpp:694
namespace ns_LevelIncrease_RegisterSink {
struct Object;
struct Owner;
Owner* LevelIncrease_QEventSource(Object* object);
void BSTEventSource_LevelIncrease_Event_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void LevelIncrease_RegisterSink(Object* apSink)
{
    BSTEventSource_LevelIncrease_Event_RegisterSink(LevelIncrease_QEventSource(apSink), apSink);
}
}   // namespace ns_LevelIncrease_RegisterSink

// @f4 0x140e96580  game/ai/PlayerCharacter.cpp:694
struct Object;
struct Owner;
Owner* LevelIncrease_QEventSource(Object* object);
void BSTEventSource_LevelIncrease_Event_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void LevelIncrease_UnregisterSink(Object* object)
{
    BSTEventSource_LevelIncrease_Event_UnregisterSink(LevelIncrease_QEventSource(object), object);
}

// @f4 0x140e965b0  game/ai/PlayerCharacter.cpp:694
namespace ns_LevelIncrease_NotifyOfLevelIncrease {
void* LevelIncrease_QEventSource();
void BSTEventSource_LevelIncrease_Event_Notify(void* apThis, int* apValue);

void LevelIncrease_NotifyOfLevelIncrease(unsigned int aiValue)
{
	int iValue = aiValue;
	BSTEventSource_LevelIncrease_Event_Notify(LevelIncrease_QEventSource(), &iValue);
}
}   // namespace ns_LevelIncrease_NotifyOfLevelIncrease

// @f4 0x140e965e0  game/ai/PlayerCharacter.cpp:695
namespace ns_LocationMarkerArrayUpdate_RegisterSink {
struct Object;
struct Owner;
Owner* LocationMarkerArrayUpdate_QEventSource(Object* object);
void BSTEventSource_LocationMarkerArrayUpdate_Event_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void LocationMarkerArrayUpdate_RegisterSink(Object* apSink)
{
    BSTEventSource_LocationMarkerArrayUpdate_Event_RegisterSink(LocationMarkerArrayUpdate_QEventSource(apSink), apSink);
}
}   // namespace ns_LocationMarkerArrayUpdate_RegisterSink

// @f4 0x140e96610  game/ai/PlayerCharacter.cpp:695
namespace ns_LocationMarkerArrayUpdate_UnregisterSink {
struct Object;
struct Owner;
Owner* LocationMarkerArrayUpdate_QEventSource(Object* object);
void BSTEventSource_LocationMarkerArrayUpdate_Event_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void LocationMarkerArrayUpdate_UnregisterSink(Object* apSink)
{
    BSTEventSource_LocationMarkerArrayUpdate_Event_UnregisterSink(LocationMarkerArrayUpdate_QEventSource(apSink), apSink);
}
}   // namespace ns_LocationMarkerArrayUpdate_UnregisterSink

// @f4 0x140e96640  game/ai/PlayerCharacter.cpp:695
class ByteHandler;
ByteHandler* LocationMarkerArrayUpdate_QEventSource();                                 // the handler
void* BSTEventSource_LocationMarkerArrayUpdate_Event_Notify(ByteHandler* handler, uint8_t* value);    // passes it the byte

// src: the function's name is not known. Passes the byte argument (by address) to the handler from LocationMarkerArrayUpdate_QEventSource.
void* LocationMarkerArrayUpdate_NotifyOfLocationMarkerArrayUpdate(uint8_t value)
{
    uint8_t copy = value;
    return BSTEventSource_LocationMarkerArrayUpdate_Event_Notify(LocationMarkerArrayUpdate_QEventSource(), &copy);
}

// @f4 0x140e96670  game/ai/PlayerCharacter.cpp:696
namespace ns_MineDisarmed_RegisterSink {
struct Object;
struct Owner;
Owner* MineDisarmed_QEventSource(Object* object);
void BSTEventSource_MineDisarmed_Event_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void MineDisarmed_RegisterSink(Object* apSink)
{
    BSTEventSource_MineDisarmed_Event_RegisterSink(MineDisarmed_QEventSource(apSink), apSink);
}
}   // namespace ns_MineDisarmed_RegisterSink

// @f4 0x140e966a0  game/ai/PlayerCharacter.cpp:696
namespace ns_MineDisarmed_UnregisterSink {
struct Object;
struct Owner;
Owner* MineDisarmed_QEventSource(Object* object);
void BSTEventSource_MineDisarmed_Event_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void MineDisarmed_UnregisterSink(Object* apSink)
{
    BSTEventSource_MineDisarmed_Event_UnregisterSink(MineDisarmed_QEventSource(apSink), apSink);
}
}   // namespace ns_MineDisarmed_UnregisterSink

// @f4 0x140e966d0  game/ai/PlayerCharacter.cpp:696
namespace ns_MineDisarmed_NotifyOfMineDisarmed {
struct Manager;

Manager* MineDisarmed_QEventSource();
void BSTEventSource_MineDisarmed_Event_Notify(Manager* manager, Scratch* scratch);

// Runs the step on the current manager.
void MineDisarmed_NotifyOfMineDisarmed()
{
    Scratch scratch;
    BSTEventSource_MineDisarmed_Event_Notify(MineDisarmed_QEventSource(), &scratch);
}
}   // namespace ns_MineDisarmed_NotifyOfMineDisarmed

// @f4 0x140e96700  game/ai/PlayerCharacter.cpp:697
struct Object;
struct Owner;
Owner* MysteriousStrangerVisits_QEventSource(Object* object);
void BSTEventSource_MysteriousStrangerVisits_Event_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void MysteriousStrangerVisits_RegisterSink(Object* object)
{
    BSTEventSource_MysteriousStrangerVisits_Event_RegisterSink(MysteriousStrangerVisits_QEventSource(object), object);
}

// @f4 0x140e96730  game/ai/PlayerCharacter.cpp:697
namespace ns_MysteriousStrangerVisits_UnregisterSink {
struct Object;
struct Owner;
Owner* MysteriousStrangerVisits_QEventSource(Object* object);
void BSTEventSource_MysteriousStrangerVisits_Event_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void MysteriousStrangerVisits_UnregisterSink(Object* apSink)
{
    BSTEventSource_MysteriousStrangerVisits_Event_UnregisterSink(MysteriousStrangerVisits_QEventSource(apSink), apSink);
}
}   // namespace ns_MysteriousStrangerVisits_UnregisterSink

// @f4 0x140e96760  game/ai/PlayerCharacter.cpp:697
namespace ns_MysteriousStrangerVisits_NotifyOfMysteriousStrangerVisits {
struct Manager;

Manager* MysteriousStrangerVisits_QEventSource();
void BSTEventSource_MysteriousStrangerVisits_Event_Notify(Manager* manager, Scratch* scratch);

// Runs the step on the current manager.
void MysteriousStrangerVisits_NotifyOfMysteriousStrangerVisits()
{
    Scratch scratch;
    BSTEventSource_MysteriousStrangerVisits_Event_Notify(MysteriousStrangerVisits_QEventSource(), &scratch);
}
}   // namespace ns_MysteriousStrangerVisits_NotifyOfMysteriousStrangerVisits

// @f4 0x140e96790  game/ai/PlayerCharacter.cpp:698
namespace ns_PlayerAddicted_RegisterSink {
struct Object;
struct Owner;
Owner* PlayerAddicted_QEventSource(Object* object);
void BSTEventSource_PlayerAddicted_Event_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void PlayerAddicted_RegisterSink(Object* apSink)
{
    BSTEventSource_PlayerAddicted_Event_RegisterSink(PlayerAddicted_QEventSource(apSink), apSink);
}
}   // namespace ns_PlayerAddicted_RegisterSink

// @f4 0x140e967c0  game/ai/PlayerCharacter.cpp:698
struct Object;
struct Owner;
Owner* PlayerAddicted_QEventSource(Object* object);
void BSTEventSource_PlayerAddicted_Event_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void PlayerAddicted_UnregisterSink(Object* object)
{
    BSTEventSource_PlayerAddicted_Event_UnregisterSink(PlayerAddicted_QEventSource(object), object);
}

// @f4 0x140e967f0  game/ai/PlayerCharacter.cpp:698
namespace ns_PlayerAddicted_NotifyOfPlayerAddicted {
class AlchemyItem;
void* PlayerAddicted_QEventSource();
void BSTEventSource_PlayerAddicted_Event_Notify(void* apThis, void** apValue);

void PlayerAddicted_NotifyOfPlayerAddicted(void* apValue)
{
	void* pValue = apValue;
	BSTEventSource_PlayerAddicted_Event_Notify(PlayerAddicted_QEventSource(), &pValue);
}
}   // namespace ns_PlayerAddicted_NotifyOfPlayerAddicted

// @f4 0x140e96820  game/ai/PlayerCharacter.cpp:699
namespace ns_PlayerDifficultySettingChanged_RegisterSink {
struct Object;
struct Owner;
Owner* PlayerDifficultySettingChanged_QEventSource(Object* object);
void BSTEventSource_PlayerDifficultySettingChanged_Event_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void PlayerDifficultySettingChanged_RegisterSink(Object* apSink)
{
    BSTEventSource_PlayerDifficultySettingChanged_Event_RegisterSink(PlayerDifficultySettingChanged_QEventSource(apSink), apSink);
}
}   // namespace ns_PlayerDifficultySettingChanged_RegisterSink

// @f4 0x140e96850  game/ai/PlayerCharacter.cpp:699
namespace ns_PlayerDifficultySettingChanged_UnregisterSink {
struct Object;
struct Owner;
Owner* PlayerDifficultySettingChanged_QEventSource(Object* object);
void BSTEventSource_PlayerDifficultySettingChanged_Event_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void PlayerDifficultySettingChanged_UnregisterSink(Object* apSink)
{
    BSTEventSource_PlayerDifficultySettingChanged_Event_UnregisterSink(PlayerDifficultySettingChanged_QEventSource(apSink), apSink);
}
}   // namespace ns_PlayerDifficultySettingChanged_UnregisterSink

// @f4 0x140e96880  game/ai/PlayerCharacter.cpp:699
namespace ns_PlayerDifficultySettingChanged_NotifyOfPlayerDifficultySettingChanged {
// src: reasoned layout from this function: the pair passed on
struct Event {
    int32_t first;    // 00
    int32_t second;   // 04
};

class PairHandler;
PairHandler* PlayerDifficultySettingChanged_QEventSource();                                          // the handler
void BSTEventSource_PlayerDifficultySettingChanged_Event_Notify(PairHandler* handler, Event* argument);   // takes the pair

// src: the function's name is not known. Passes the two arguments, as a pair, to the handler from PlayerDifficultySettingChanged_QEventSource.
void PlayerDifficultySettingChanged_NotifyOfPlayerDifficultySettingChanged(int32_t aaOldDifficulty, int32_t aaNewDifficulty)
{
    Event argument = { aaOldDifficulty, aaNewDifficulty };
    BSTEventSource_PlayerDifficultySettingChanged_Event_Notify(PlayerDifficultySettingChanged_QEventSource(), &argument);
}
}   // namespace ns_PlayerDifficultySettingChanged_NotifyOfPlayerDifficultySettingChanged

// @f4 0x140e968b0  game/ai/PlayerCharacter.cpp:700
struct Object;
struct Owner;
Owner* PlayerInDialogueChanged_QEventSource(Object* object);
void BSTEventSource_PlayerInDialogueChanged_Event_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void PlayerInDialogueChanged_RegisterSink(Object* object)
{
    BSTEventSource_PlayerInDialogueChanged_Event_RegisterSink(PlayerInDialogueChanged_QEventSource(object), object);
}

// @f4 0x140e968e0  game/ai/PlayerCharacter.cpp:700
namespace ns_PlayerInDialogueChanged_UnregisterSink {
struct Object;
struct Owner;
Owner* PlayerInDialogueChanged_QEventSource(Object* object);
void BSTEventSource_PlayerInDialogueChanged_Event_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void PlayerInDialogueChanged_UnregisterSink(Object* apSink)
{
    BSTEventSource_PlayerInDialogueChanged_Event_UnregisterSink(PlayerInDialogueChanged_QEventSource(apSink), apSink);
}
}   // namespace ns_PlayerInDialogueChanged_UnregisterSink

// @f4 0x140e96910  game/ai/PlayerCharacter.cpp:700
namespace ns_PlayerInDialogueChanged_NotifyOfPlayerInDialogueChanged {
class ByteHandler;
ByteHandler* PlayerInDialogueChanged_QEventSource();                                 // the handler
void* BSTEventSource_PlayerInDialogueChanged_Event_Notify(ByteHandler* handler, uint8_t* value);    // passes it the byte

// src: the function's name is not known. Passes the byte argument (by address) to the handler from PlayerInDialogueChanged_QEventSource.
void* PlayerInDialogueChanged_NotifyOfPlayerInDialogueChanged(bool value)
{
    uint8_t copy = value;
    return BSTEventSource_PlayerInDialogueChanged_Event_Notify(PlayerInDialogueChanged_QEventSource(), &copy);
}
}   // namespace ns_PlayerInDialogueChanged_NotifyOfPlayerInDialogueChanged

// @f4 0x140e96940  game/ai/PlayerCharacter.cpp:701
namespace ns_PlayerLifeStateChanged_RegisterSink {
struct Object;
struct Owner;
Owner* PlayerLifeStateChanged_QEventSource(Object* object);
void BSTEventSource_PlayerLifeStateChanged_Event_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void PlayerLifeStateChanged_RegisterSink(Object* apSink)
{
    BSTEventSource_PlayerLifeStateChanged_Event_RegisterSink(PlayerLifeStateChanged_QEventSource(apSink), apSink);
}
}   // namespace ns_PlayerLifeStateChanged_RegisterSink

// @f4 0x140e96970  game/ai/PlayerCharacter.cpp:701
struct Object;
struct Owner;
Owner* PlayerLifeStateChanged_QEventSource(Object* object);
void BSTEventSource_PlayerLifeStateChanged_Event_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void PlayerLifeStateChanged_UnregisterSink(Object* object)
{
    BSTEventSource_PlayerLifeStateChanged_Event_UnregisterSink(PlayerLifeStateChanged_QEventSource(object), object);
}

// @f4 0x140e969a0  game/ai/PlayerCharacter.cpp:701
namespace ns_PlayerLifeStateChanged_NotifyOfPlayerLifeStateChanged {
void* PlayerLifeStateChanged_QEventSource();
void BSTEventSource_PlayerLifeStateChanged_Event_Notify(void* apThis, int* apValue);

void PlayerLifeStateChanged_NotifyOfPlayerLifeStateChanged(int aiValue)
{
	int iValue = aiValue;
	BSTEventSource_PlayerLifeStateChanged_Event_Notify(PlayerLifeStateChanged_QEventSource(), &iValue);
}
}   // namespace ns_PlayerLifeStateChanged_NotifyOfPlayerLifeStateChanged

// @f4 0x140e969d0  game/ai/PlayerCharacter.cpp:702
namespace ns_PoisonedWeapon_RegisterSink {
struct Object;
struct Owner;
Owner* PoisonedWeapon_QEventSource(Object* object);
void BSTEventSource_PoisonedWeapon_Event_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void PoisonedWeapon_RegisterSink(Object* apSink)
{
    BSTEventSource_PoisonedWeapon_Event_RegisterSink(PoisonedWeapon_QEventSource(apSink), apSink);
}
}   // namespace ns_PoisonedWeapon_RegisterSink

// @f4 0x140e96a00  game/ai/PlayerCharacter.cpp:702
namespace ns_PoisonedWeapon_UnregisterSink {
struct Object;
struct Owner;
Owner* PoisonedWeapon_QEventSource(Object* object);
void BSTEventSource_PoisonedWeapon_Event_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void PoisonedWeapon_UnregisterSink(Object* apSink)
{
    BSTEventSource_PoisonedWeapon_Event_UnregisterSink(PoisonedWeapon_QEventSource(apSink), apSink);
}
}   // namespace ns_PoisonedWeapon_UnregisterSink

// @f4 0x140e96a30  game/ai/PlayerCharacter.cpp:702
struct Manager;

Manager* PoisonedWeapon_QEventSource();
void BSTEventSource_PoisonedWeapon_Event_Notify(Manager* manager, Scratch* scratch);

// Runs the step on the current manager.
void PoisonedWeapon_NotifyOfPoisonedWeapon()
{
    Scratch scratch;
    BSTEventSource_PoisonedWeapon_Event_Notify(PoisonedWeapon_QEventSource(), &scratch);
}

// @f4 0x140e96a60  game/ai/PlayerCharacter.cpp:703
namespace ns_RelationshipChange_RegisterSink {
struct Object;
struct Owner;
Owner* RelationshipChange_QEventSource(Object* object);
void BSTEventSource_RelationshipChange_Event_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void RelationshipChange_RegisterSink(Object* apSink)
{
    BSTEventSource_RelationshipChange_Event_RegisterSink(RelationshipChange_QEventSource(apSink), apSink);
}
}   // namespace ns_RelationshipChange_RegisterSink

// @f4 0x140e96a90  game/ai/PlayerCharacter.cpp:703
namespace ns_RelationshipChange_UnregisterSink {
struct Object;
struct Owner;
Owner* RelationshipChange_QEventSource(Object* object);
void BSTEventSource_RelationshipChange_Event_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void RelationshipChange_UnregisterSink(Object* apSink)
{
    BSTEventSource_RelationshipChange_Event_UnregisterSink(RelationshipChange_QEventSource(apSink), apSink);
}
}   // namespace ns_RelationshipChange_UnregisterSink

// @f4 0x140e96ac0  game/ai/PlayerCharacter.cpp:703
namespace ns_RelationshipChange_NotifyOfRelationshipChange {
class TESNPC;
// src: reasoned layout from this function: the record passed on
struct PointerIntsArgument {
    void* pointer;    // 00
    int32_t first;    // 08
    int32_t second;   // 0C
};

class TripleHandler;
TripleHandler* RelationshipChange_QEventSource();                                              // the handler
void BSTEventSource_RelationshipChange_Event_Notify(TripleHandler* handler, PointerIntsArgument* argument);   // takes the record

// src: the function's name is not known. Passes the three arguments, as one record, to the handler from RelationshipChange_QEventSource.
void RelationshipChange_NotifyOfRelationshipChange(void* apWithThisNPC, int32_t aiPrevious, int32_t aiNew)
{
    PointerIntsArgument argument = { apWithThisNPC, aiPrevious, aiNew };
    BSTEventSource_RelationshipChange_Event_Notify(RelationshipChange_QEventSource(), &argument);
}
}   // namespace ns_RelationshipChange_NotifyOfRelationshipChange

// @f4 0x140e96af0  game/ai/PlayerCharacter.cpp:704
namespace ns_RicochetHit_RegisterSink {
struct Object;
struct Owner;
Owner* RicochetHit_QEventSource(Object* object);
void BSTEventSource_RicochetHit_Event_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void RicochetHit_RegisterSink(Object* apSink)
{
    BSTEventSource_RicochetHit_Event_RegisterSink(RicochetHit_QEventSource(apSink), apSink);
}
}   // namespace ns_RicochetHit_RegisterSink

// @f4 0x140e96b20  game/ai/PlayerCharacter.cpp:704
struct Object;
struct Owner;
Owner* RicochetHit_QEventSource(Object* object);
void BSTEventSource_RicochetHit_Event_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void RicochetHit_UnregisterSink(Object* object)
{
    BSTEventSource_RicochetHit_Event_UnregisterSink(RicochetHit_QEventSource(object), object);
}

// @f4 0x140e96b50  game/ai/PlayerCharacter.cpp:704
namespace ns_RicochetHit_NotifyOfRicochetHit {
struct Manager;

Manager* RicochetHit_QEventSource();
void BSTEventSource_RicochetHit_Event_Notify(Manager* manager, Scratch* scratch);

// Runs the step on the current manager.
void RicochetHit_NotifyOfRicochetHit()
{
    Scratch scratch;
    BSTEventSource_RicochetHit_Event_Notify(RicochetHit_QEventSource(), &scratch);
}
}   // namespace ns_RicochetHit_NotifyOfRicochetHit

// @f4 0x140e96b80  game/ai/PlayerCharacter.cpp:705
namespace ns_SandmanKill_RegisterSink {
struct Object;
struct Owner;
Owner* SandmanKill_QEventSource(Object* object);
void BSTEventSource_SandmanKill_Event_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void SandmanKill_RegisterSink(Object* apSink)
{
    BSTEventSource_SandmanKill_Event_RegisterSink(SandmanKill_QEventSource(apSink), apSink);
}
}   // namespace ns_SandmanKill_RegisterSink

// @f4 0x140e96bb0  game/ai/PlayerCharacter.cpp:705
namespace ns_SandmanKill_UnregisterSink {
struct Object;
struct Owner;
Owner* SandmanKill_QEventSource(Object* object);
void BSTEventSource_SandmanKill_Event_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void SandmanKill_UnregisterSink(Object* apSink)
{
    BSTEventSource_SandmanKill_Event_UnregisterSink(SandmanKill_QEventSource(apSink), apSink);
}
}   // namespace ns_SandmanKill_UnregisterSink

// @f4 0x140e96be0  game/ai/PlayerCharacter.cpp:705
struct Manager;

Manager* SandmanKill_QEventSource();
void BSTEventSource_SandmanKill_Event_Notify(Manager* manager, Scratch* scratch);

// Runs the step on the current manager.
void SandmanKill_NotifyOfSandmanKill()
{
    Scratch scratch;
    BSTEventSource_SandmanKill_Event_Notify(SandmanKill_QEventSource(), &scratch);
}

// @f4 0x140e96c10  game/ai/PlayerCharacter.cpp:706
namespace ns_SpeechChallengeSucceeded_RegisterSink {
struct Object;
struct Owner;
Owner* SpeechChallengeSucceeded_QEventSource(Object* object);
void BSTEventSource_SpeechChallengeSucceeded_Event_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void SpeechChallengeSucceeded_RegisterSink(Object* apSink)
{
    BSTEventSource_SpeechChallengeSucceeded_Event_RegisterSink(SpeechChallengeSucceeded_QEventSource(apSink), apSink);
}
}   // namespace ns_SpeechChallengeSucceeded_RegisterSink

// @f4 0x140e96c40  game/ai/PlayerCharacter.cpp:706
namespace ns_SpeechChallengeSucceeded_UnregisterSink {
struct Object;
struct Owner;
Owner* SpeechChallengeSucceeded_QEventSource(Object* object);
void BSTEventSource_SpeechChallengeSucceeded_Event_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void SpeechChallengeSucceeded_UnregisterSink(Object* apSink)
{
    BSTEventSource_SpeechChallengeSucceeded_Event_UnregisterSink(SpeechChallengeSucceeded_QEventSource(apSink), apSink);
}
}   // namespace ns_SpeechChallengeSucceeded_UnregisterSink

// @f4 0x140e96c70  game/ai/PlayerCharacter.cpp:706
namespace ns_SpeechChallengeSucceeded_NotifyOfSpeechChallengeSucceeded {
struct Manager;

Manager* SpeechChallengeSucceeded_QEventSource();
void BSTEventSource_SpeechChallengeSucceeded_Event_Notify(Manager* manager, Scratch* scratch);

// Runs the step on the current manager.
void SpeechChallengeSucceeded_NotifyOfSpeechChallengeSucceeded()
{
    Scratch scratch;
    BSTEventSource_SpeechChallengeSucceeded_Event_Notify(SpeechChallengeSucceeded_QEventSource(), &scratch);
}
}   // namespace ns_SpeechChallengeSucceeded_NotifyOfSpeechChallengeSucceeded

// @f4 0x140e96ca0  game/ai/PlayerCharacter.cpp:707
struct Object;
struct Owner;
Owner* TerminalHacked_QEventSource(Object* object);
void BSTEventSource_TerminalHacked_Event_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TerminalHacked_RegisterSink(Object* object)
{
    BSTEventSource_TerminalHacked_Event_RegisterSink(TerminalHacked_QEventSource(object), object);
}

// @f4 0x140e96cd0  game/ai/PlayerCharacter.cpp:707
namespace ns_TerminalHacked_UnregisterSink {
struct Object;
struct Owner;
Owner* TerminalHacked_QEventSource(Object* object);
void BSTEventSource_TerminalHacked_Event_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TerminalHacked_UnregisterSink(Object* apSink)
{
    BSTEventSource_TerminalHacked_Event_UnregisterSink(TerminalHacked_QEventSource(apSink), apSink);
}
}   // namespace ns_TerminalHacked_UnregisterSink

// @f4 0x140e96d00  game/ai/PlayerCharacter.cpp:707
namespace ns_TerminalHacked_NotifyOfTerminalHacked {
// The singleton returned by the initializer owns the registry updated below.
void* TerminalHacked_QEventSource();
void BSTEventSource_TerminalHacked_Event_Notify(void* registry, uint32_t* value);

// A request carries the identifier of the object to register at offset zero.
struct RegistrationRequest {
    uint32_t objectId;
};

// Queues the object named by the request for registration in the global registry.
void TerminalHacked_NotifyOfTerminalHacked(RegistrationRequest* request) {
    uint32_t objectId = request->objectId;
    void* registry = TerminalHacked_QEventSource();
    BSTEventSource_TerminalHacked_Event_Notify(registry, &objectId);
}
}   // namespace ns_TerminalHacked_NotifyOfTerminalHacked

// @f4 0x140e96d30  game/ai/PlayerCharacter.cpp:708
namespace ns_WeaponAttack_RegisterSink {
struct Object;
struct Owner;
Owner* WeaponAttack_QEventSource(Object* object);
void BSTEventSource_WeaponAttack_Event_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void WeaponAttack_RegisterSink(Object* apSink)
{
    BSTEventSource_WeaponAttack_Event_RegisterSink(WeaponAttack_QEventSource(apSink), apSink);
}
}   // namespace ns_WeaponAttack_RegisterSink

// @f4 0x140e96d60  game/ai/PlayerCharacter.cpp:708
namespace ns_WeaponAttack_UnregisterSink {
struct Object;
struct Owner;
Owner* WeaponAttack_QEventSource(Object* object);
void BSTEventSource_WeaponAttack_Event_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void WeaponAttack_UnregisterSink(Object* apSink)
{
    BSTEventSource_WeaponAttack_Event_UnregisterSink(WeaponAttack_QEventSource(apSink), apSink);
}
}   // namespace ns_WeaponAttack_UnregisterSink

// @f4 0x140e96d90  game/ai/PlayerCharacter.cpp:708
void* WeaponAttack_QEventSource();
void BSTEventSource_WeaponAttack_Event_Notify(void* apThis, void** apValue);

void WeaponAttack_NotifyOfWeaponAttack(void* apValue)
{
	void* pValue = apValue;
	BSTEventSource_WeaponAttack_Event_Notify(WeaponAttack_QEventSource(), &pValue);
}

// @f4 0x140e96dc0  game/ai/PlayerCharacter.cpp:721
namespace ns_TravelMarkerStateChange_RegisterSink {
struct Object;
struct Owner;
Owner* TravelMarkerStateChange_QEventSource(Object* object);
void BSTEventSource_TravelMarkerStateChange_Event_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TravelMarkerStateChange_RegisterSink(Object* apSink)
{
    BSTEventSource_TravelMarkerStateChange_Event_RegisterSink(TravelMarkerStateChange_QEventSource(apSink), apSink);
}
}   // namespace ns_TravelMarkerStateChange_RegisterSink

// @f4 0x140e96df0  game/ai/PlayerCharacter.cpp:726
namespace ns_TravelMarkerStateChange_UnregisterSink {
struct Object;
struct Owner;
Owner* TravelMarkerStateChange_QEventSource(Object* object);
void BSTEventSource_TravelMarkerStateChange_Event_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TravelMarkerStateChange_UnregisterSink(Object* apSink)
{
    BSTEventSource_TravelMarkerStateChange_Event_UnregisterSink(TravelMarkerStateChange_QEventSource(apSink), apSink);
}
}   // namespace ns_TravelMarkerStateChange_UnregisterSink

// @f4 0x140e96e20  game/ai/PlayerCharacter.cpp:731
namespace ns_TravelMarkerStateChange_NotifyOfChange {
uint64_t TravelMarkerStateChange_QEventSource();
uint64_t BSTEventSource_TravelMarkerStateChange_Event_Notify(uint64_t, uint64_t);

uint64_t TravelMarkerStateChange_NotifyOfChange(uint64_t ahMarkerRef, uint64_t apData, uint64_t aSelectedMarkerIndex, uint64_t Discovered)
{
    struct LocalHelperState1 {
        uint32_t value1;
        uint64_t value2;
        uint32_t value3;
        uint8_t value4;
    };
    LocalHelperState1 localState1;
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(ahMarkerRef);
    localState1.value2 = apData;
    localState1.value3 = static_cast<uint32_t>(aSelectedMarkerIndex);
    localState1.value1 = value1;
    localState1.value4 = static_cast<uint8_t>(Discovered);
    const uint64_t callResult1 = TravelMarkerStateChange_QEventSource();
    const uint64_t callResult2 = BSTEventSource_TravelMarkerStateChange_Event_Notify(callResult1, reinterpret_cast<uintptr_t>(&localState1));
    return callResult2;
}
}   // namespace ns_TravelMarkerStateChange_NotifyOfChange

// @f4 0x140e96e60  game/ai/PlayerCharacter.cpp:772
struct Object;
struct Owner;
Owner* FirstThirdPersonSwitch_QEventSource(Object* object);
void BSTEventSource_FirstThirdPersonSwitch_Event_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FirstThirdPersonSwitch_RegisterForEvent(Object* object)
{
    BSTEventSource_FirstThirdPersonSwitch_Event_RegisterSink(FirstThirdPersonSwitch_QEventSource(object), object);
}

// @f4 0x140e96e90  game/ai/PlayerCharacter.cpp:777
namespace ns_FirstThirdPersonSwitch_UnregisterForEvent {
struct Object;
struct Owner;
Owner* FirstThirdPersonSwitch_QEventSource(Object* object);
void BSTEventSource_FirstThirdPersonSwitch_Event_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FirstThirdPersonSwitch_UnregisterForEvent(Object* apSink)
{
    BSTEventSource_FirstThirdPersonSwitch_Event_UnregisterSink(FirstThirdPersonSwitch_QEventSource(apSink), apSink);
}
}   // namespace ns_FirstThirdPersonSwitch_UnregisterForEvent

// @f4 0x140e96ec0  game/ai/PlayerCharacter.cpp:802
namespace ns_PlayerActiveEffectChanged_RegisterSink {
struct Object;
struct Owner;
Owner* PlayerActiveEffectChanged_QEventSource(Object* object);
void BSTEventSource_PlayerActiveEffectChanged_Event_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void PlayerActiveEffectChanged_RegisterSink(Object* apSink)
{
    BSTEventSource_PlayerActiveEffectChanged_Event_RegisterSink(PlayerActiveEffectChanged_QEventSource(apSink), apSink);
}
}   // namespace ns_PlayerActiveEffectChanged_RegisterSink

// @f4 0x140e96ef0  game/ai/PlayerCharacter.cpp:807
namespace ns_PlayerActiveEffectChanged_UnregisterSink {
struct Manager;
struct Object;

Manager* PlayerActiveEffectChanged_QEventSource();                                     // the manager singleton
void               BSTEventSource_PlayerActiveEffectChanged_Event_UnregisterSink(Manager* manager, Object* object);

// Hands the object to the manager.
void PlayerActiveEffectChanged_UnregisterSink(Object* apSink)
{
    BSTEventSource_PlayerActiveEffectChanged_Event_UnregisterSink(PlayerActiveEffectChanged_QEventSource(), apSink);
}
}   // namespace ns_PlayerActiveEffectChanged_UnregisterSink

// @f4 0x140e96f20  game/ai/PlayerCharacter.cpp:811
namespace ns_PlayerActiveEffectChanged_Notify {
// A reference-counted guard that keeps an object alive across a deferred callback.
struct ActiveEffect
{
    volatile long refCount;     // 0x008 - atomic reference count (vtable at 0x000)

    virtual void release(unsigned int) = 0; // first virtual method
};

// State handed to the deferred-callback helper by address.
struct Event
{
    ActiveEffect* guard;   // 0x000
    unsigned int arg;       // 0x008
};

extern void* PlayerActiveEffectChanged_QEventSource(ActiveEffect* guard, unsigned int arg);
extern void BSTEventSource_PlayerActiveEffectChanged_Event_Notify(void* result, Event* context);

void PlayerActiveEffectChanged_Notify(ActiveEffect* apActiveEffect, unsigned int aeStatus)
{
    Event context;
    context.guard = apActiveEffect;
    if (apActiveEffect)
    {
        _InterlockedIncrement(&apActiveEffect->refCount);
    }
    context.arg = aeStatus;
    void* result = PlayerActiveEffectChanged_QEventSource(apActiveEffect, aeStatus);
    BSTEventSource_PlayerActiveEffectChanged_Event_Notify(result, &context);
    ActiveEffect* held = context.guard;
    if (held)
    {
        if (_InterlockedDecrement(&held->refCount) == 0)
        {
            held->release(1);
        }
    }
}
}   // namespace ns_PlayerActiveEffectChanged_Notify

// @f4 0x140e96f70  game/ai/PlayerCharacter.cpp:16767
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_PLAYER_TARGET_LOC_SaveData {
// PLAYER_TARGET_LOC::SaveData: writes where the player is being sent (world, position, rotation, references, options) to a save.
#define NIPOINT3COPY_SPECIAL_MEMBERS


// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle kHandle;
};


// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer) throw();
};

// src: PC_PDB_2019 (BGSSaveGameBuffer: the data at 0x8, its capacity at 0x10, the write position at 0x14)
class BGSSaveGameBuffer
{
public:
    // Appends a value straight into the buffer, growing it first when the value would not fit.
    template <class T>
    __forceinline void SaveData(T aValue)
    {
        if (!SwapsBytes())
        {
            const unsigned int uiNewPosition = uiPosition + sizeof(T);
            if (uiNewPosition > uiCapacity)
                ExpandBuffer(uiNewPosition);
            *reinterpret_cast<T*>(&pData[uiPosition]) = aValue;
            uiPosition = uiNewPosition;
        }
    }

    // Always false on this platform, so the test folds away. Inferred from the game's stack layout: every function that
    // writes through this template keeps the buffer parameter's home slot out of its locals, which MSVC 2012 does when
    // the parameter's inlined uses sit behind a condition.
    static bool SwapsBytes() { return false; }

    void SaveFormID(const TESForm* apForm, unsigned int auiFlags) throw();

    // Saves the form ID of the reference a handle points to (zero when it is gone).
    __forceinline void SaveFormID(BSPointerHandle<TESObjectREFR> ahRef, unsigned int auiFlags)
    {
        NiPointer<TESObjectREFR> spRef;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahRef, spRef);
        SaveFormID(spRef, auiFlags);
    }

protected:
    void ExpandBuffer(unsigned int auiSize) throw();

public:
    void* pVTable;              // 0x00
    char* pData;                // 0x08
    unsigned int uiCapacity;    // 0x10
    unsigned int uiPosition;    // 0x14
};

// src: PC_PDB_2019 (BGSSaveFormBuffer: the form header at 0x18, the form being saved at 0x28)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
};

class TESWorldSpace;
class TESObjectCELL;
class DoorTeleportData;

// src: PC_PDB_2019 (PLAYER_TARGET_LOC, 96 bytes: where a door, fast travel or a script sends the player)
struct PLAYER_TARGET_LOC
{
    void SaveData(BGSSaveFormBuffer* apSaveGameBuffer) const;

    const TESForm* pWorld;                                 // 0x00 (TESWorldSpace)
    TESObjectCELL* pInterior;                              // 0x08
    DoorTeleportData* pTransitionTel;                      // 0x10
    NiPoint3 Location;                                     // 0x18
    NiPoint3 Angle;                                        // 0x24
    TESObjectREFR* pWalkThroughDoor;                       // 0x30
    void (*pfnArrivalFunc)(void*);                         // 0x38
    __int64 iArrivalFuncData;                              // 0x40
    BSPointerHandle<TESObjectREFR> hFurnitureRef;          // 0x48
    BSPointerHandle<TESObjectREFR> hFastTravelMarker;      // 0x4c
    float fFastTravelDist;                                 // 0x50
    bool bResetWeather;                                    // 0x54
    bool bAllowAutoSave;                                   // 0x55
    bool bPreventLoadMenu;                                 // 0x56
    bool bSkyTransition;                                   // 0x57
    bool bIsValid;                                         // 0x58
};

// src: PC_PDB_2019 0x140e96f70
void PLAYER_TARGET_LOC::SaveData(BGSSaveFormBuffer* apSaveGameBuffer) const
{
    apSaveGameBuffer->SaveData(bIsValid);
    if (bIsValid)
    {
        apSaveGameBuffer->SaveFormID(pWorld, 0);
        apSaveGameBuffer->SaveData(Location);
        apSaveGameBuffer->SaveData(Angle);
        apSaveGameBuffer->SaveFormID(hFurnitureRef, 0);
        apSaveGameBuffer->SaveFormID(hFastTravelMarker, 0);
        apSaveGameBuffer->SaveData(bResetWeather);
        apSaveGameBuffer->SaveData(bAllowAutoSave);
        apSaveGameBuffer->SaveData(bPreventLoadMenu);
        apSaveGameBuffer->SaveData(bSkyTransition);
    }
}
}   // namespace ns_PLAYER_TARGET_LOC_SaveData
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

// @f4 0x140e971f0  game/ai/PlayerCharacter.cpp:16787
namespace ns_PLAYER_TARGET_LOC_LoadData {
class TESWorldSpace:public TESForm{};TESForm* TESForm_GetFormByNumericID(unsigned);struct Point{float x,y,z;};struct BGSLoadFormBuffer{void BGSLoadGameBuffer_LoadDataEndian(void*,unsigned,unsigned);void BGSLoadGameBuffer_LoadFormID(unsigned*);void BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(unsigned*);};
struct PLAYER_TARGET_LOC{TESWorldSpace* world;void* field8;void* field10;Point field18,field24;void* field30;void* field38;void* field40;unsigned field48,field4c,field50;unsigned char field54,field55,field56,field57;bool enabled;void PLAYER_TARGET_LOC_LoadData(BGSLoadFormBuffer*);};
void PLAYER_TARGET_LOC::PLAYER_TARGET_LOC_LoadData(BGSLoadFormBuffer* apLoadGameBuffer){apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&enabled,1,1);if(enabled){unsigned id=0;apLoadGameBuffer->BGSLoadGameBuffer_LoadFormID(&id);world=dynamic_cast<TESWorldSpace*>(TESForm_GetFormByNumericID(id));apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&field18,12,4);apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&field24,12,4);apLoadGameBuffer->BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(&field48);apLoadGameBuffer->BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(&field4c);apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&field54,1,1);apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&field55,1,1);apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&field56,1,1);apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&field57,1,1);}}
}   // namespace ns_PLAYER_TARGET_LOC_LoadData

// @f4 0x140e97310  game/ai/PlayerCharacter.cpp:747
struct Object;
struct Owner;
Owner* PlayerCharacterQuestEvent_QEventSource(Object* object);
void BSTEventSource_PlayerCharacterQuestEvent_Event_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void PlayerCharacterQuestEvent_RegisterSink(Object* object)
{
    BSTEventSource_PlayerCharacterQuestEvent_Event_RegisterSink(PlayerCharacterQuestEvent_QEventSource(object), object);
}

// @f4 0x140e97340  game/ai/PlayerCharacter.cpp:752
namespace ns_PlayerCharacterQuestEvent_UnregisterSink {
struct Object;
struct Owner;
Owner* PlayerCharacterQuestEvent_QEventSource(Object* object);
void BSTEventSource_PlayerCharacterQuestEvent_Event_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void PlayerCharacterQuestEvent_UnregisterSink(Object* apSink)
{
    BSTEventSource_PlayerCharacterQuestEvent_Event_UnregisterSink(PlayerCharacterQuestEvent_QEventSource(apSink), apSink);
}
}   // namespace ns_PlayerCharacterQuestEvent_UnregisterSink

// @f4 0x140e97370  game/ai/PlayerCharacter.cpp:740
namespace ns_PlayerCharacterQuestEvent_QEventSource {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};
struct EventSource
{
	volatile BSSpinLock kLock;
	Array kSinks;
	Array kPendingRegister;
	Array kPendingUnregister;
	uint8_t ucNotifying;
};
extern unsigned int S58_PlayerCharacter;
extern EventSource evtSource_PlayerCharacter_36;
void atexit_PlayerCharacterQuestEvent_anonymous_namespace_QEventSource_evtSource();
int atexit_atonexit(void (*apFunc)());
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* apThis);
void BSTArrayBase_ctor(BSTArrayBase* apThis);

inline void InitArray(Array* apArray)
{
	BSTArrayHeapAllocator_ctor(&apArray->kAlloc);
	BSTArrayBase_ctor(&apArray->kBase);
}

EventSource* PlayerCharacterQuestEvent_QEventSource()
{
	if (!(S58_PlayerCharacter & 1))
	{
		S58_PlayerCharacter |= 1;
		evtSource_PlayerCharacter_36.kLock.owningThread = 0;
		evtSource_PlayerCharacter_36.kLock.lockCount = 0;
		(void)evtSource_PlayerCharacter_36.kLock;
		InitArray(&evtSource_PlayerCharacter_36.kSinks);
		InitArray(&evtSource_PlayerCharacter_36.kPendingRegister);
		InitArray(&evtSource_PlayerCharacter_36.kPendingUnregister);
		evtSource_PlayerCharacter_36.ucNotifying = 0;
		atexit_atonexit(atexit_PlayerCharacterQuestEvent_anonymous_namespace_QEventSource_evtSource);
	}
	return &evtSource_PlayerCharacter_36;
}
}   // namespace ns_PlayerCharacterQuestEvent_QEventSource

// @f4 0x140e97410  game/ai/PlayerCharacter.cpp:757
namespace ns_PlayerCharacterQuestEvent_Notify {
struct Event
{
    uint32_t first;
    uint64_t second;
};

void* PlayerCharacterQuestEvent_QEventSource();
void BSTEventSource_PlayerCharacterQuestEvent_Event_Notify(void* object, Event* values);

void PlayerCharacterQuestEvent_Notify(uint32_t aChangeType, uint64_t aQuestObjective)
{
    Event values;
    values.first = aChangeType;
    values.second = aQuestObjective;
    void* object = PlayerCharacterQuestEvent_QEventSource();
    BSTEventSource_PlayerCharacterQuestEvent_Event_Notify(object, &values);
}
}   // namespace ns_PlayerCharacterQuestEvent_Notify

// @f4 0x140e99470  game/ai/PlayerCharacter.cpp:1183
namespace ns_PlayerCharacter_CreateJunkContainer {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_Allocate(void* self, uint64_t size, uint32_t align, bool a);
extern "C" void* TESObjectREFR_ctor(void* self);
extern "C" void TESForm_SetTemporary(void* self);
extern "C" void TESObjectREFR_MakeInventoryChanges(void* self);
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;
extern "C" void* pDefLootBag;

struct PlayerCharacter {
    uint8_t unk00[0xd80];
    void* pWeaponAmmoRef;
};

extern "C" void PlayerCharacter_CreateJunkContainer(PlayerCharacter* self)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* mem = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x110, 0x10, true);
    void* obj;
    if (mem != nullptr) {
        obj = TESObjectREFR_ctor(mem);
    } else {
        obj = nullptr;
    }
    self->pWeaponAmmoRef = obj;
    reinterpret_cast<TESObjectREFR*>(obj)->SetFormID(0x295, true);
    void* p = self->pWeaponAmmoRef;
    void** vtbl2 = *reinterpret_cast<void***>(p);
    reinterpret_cast<void(*)(void*, void*)>(vtbl2[0xaa])(p, pDefLootBag);
    TESForm_SetTemporary(self->pWeaponAmmoRef);
    TESObjectREFR_MakeInventoryChanges(self->pWeaponAmmoRef);
}
}   // namespace ns_PlayerCharacter_CreateJunkContainer

// @f4 0x140e99520  game/ai/PlayerCharacter.cpp:4934
namespace ns_PlayerCharacter_IsSleepingorResting {
struct PlayerCharacter
{
    bool PlayerCharacter_IsSleepingorResting() const;

    uint8_t unk00[0xB6C];
    uint32_t uiSleepSeconds; // 0xB6C
};

// Whether the field is set.
bool PlayerCharacter::PlayerCharacter_IsSleepingorResting() const
{
    return uiSleepSeconds ? true : false;
}
}   // namespace ns_PlayerCharacter_IsSleepingorResting

// @f4 0x140e99650  game/ai/PlayerCharacter.cpp:4975
namespace ns_PlayerCharacter_Wait {
// The target's name is unknown; no RTTI or string in the executable identifies it.
// PlayerCharacter_Wait (standards Q9).

namespace {

struct GlobalOwner {
    uint8_t pad0[0x28];
    void* node;
};

struct Target {
    uint8_t pad0[0xb6c];
    uint32_t seconds;
    uint8_t pad1[0xdfd - 0xb6c - 4];
    uint8_t flags;
};

} // namespace

extern "C" {
extern void* BSTSingletonSDMBase_pinstanceS_Calendar;
extern float real_3d2aaaab;
extern uint8_t bSleepInterruptedS;
extern uint8_t bsleep;
float Calendar_GetDaysPassedExact(void* p);
void TESObjectREFR_Events_SendWaitStartEvent(float a, float b);
}

extern "C" void PlayerCharacter_Wait(Target* owner, int aiHours)
{
    float f = Calendar_GetDaysPassedExact(BSTSingletonSDMBase_pinstanceS_Calendar);
    TESObjectREFR_Events_SendWaitStartEvent(f, (float)aiHours * real_3d2aaaab + f);

    int t = aiHours * 3600;
    bSleepInterruptedS = 0;
    bsleep = 0;
    if (t < 0)
        t = 0;
    owner->flags &= ~4;
    owner->seconds = t;
    owner->flags |= (uint8_t)(((t != 0) & 1) << 2);
}
}   // namespace ns_PlayerCharacter_Wait

// @f4 0x140e996d0  game/ai/PlayerCharacter.cpp:4990
namespace ns_PlayerCharacter_InterruptSleep {
extern unsigned char bSleepInterruptedS;
void PlayerCharacter_WakeUp();

void PlayerCharacter_InterruptSleep()
{
    bSleepInterruptedS = 1;
    PlayerCharacter_WakeUp();
}
}   // namespace ns_PlayerCharacter_InterruptSleep

// @f4 0x140e99870  game/ai/PlayerCharacter.cpp:13275
namespace ns_PlayerCharacter_PassTime {
struct Sky {
    uint8_t pad000[0x394];
    uint32_t flags;
};

class PlayerCharacter {
public:
    void PassTime(int aiHours, bool abAllowAutoSave);
    uint8_t pad000[0xb6c];
    uint32_t sleepState;
    bool IsSleeping() const { if (sleepState) return true; return false; }
};

extern uint8_t bSaveOnWait_uValue_str;
extern uint8_t bSaveOnRest_uValue_str;
extern uint8_t bSaveOnWait;
extern uint8_t bSaveOnRest;
extern PlayerCharacter* pPlayer_2;

extern "C" void SettingHandlerMap_SettingUpdated(void* setting);
extern "C" void PlayerCharacter_Wait(PlayerCharacter* player, int hours);
extern "C" Sky* Sky_GetInstance();
extern "C" void PlayerCharacter_PlayerSleep(PlayerCharacter* player);

// src: PC_PDB_2019 0x140e99870
void PlayerCharacter::PassTime(int aiHours, bool abAllowAutoSave)
{
    PlayerCharacter* player = this;
    uint8_t savedWait = bSaveOnWait_uValue_str;
    uint8_t savedRest = bSaveOnRest_uValue_str;

    if (!abAllowAutoSave) {
        bSaveOnWait_uValue_str = 0;
        SettingHandlerMap_SettingUpdated(&bSaveOnWait);
        bSaveOnRest_uValue_str = 0;
        SettingHandlerMap_SettingUpdated(&bSaveOnRest);
    }

    PlayerCharacter_Wait(player, aiHours);

    bSaveOnWait_uValue_str = savedWait;
    SettingHandlerMap_SettingUpdated(&bSaveOnWait);
    bSaveOnRest_uValue_str = savedRest;
    SettingHandlerMap_SettingUpdated(&bSaveOnRest);

    Sky* sky = Sky_GetInstance();
    sky->flags &= ~0x20u;

    while (player->IsSleeping()) {
        PlayerCharacter_PlayerSleep(pPlayer_2);
    }
    sky = Sky_GetInstance();
    sky->flags |= 0x20u;
}
}   // namespace ns_PlayerCharacter_PassTime

// @f4 0x140e99940  game/ai/PlayerCharacter.cpp:14613
namespace ns_PlayerCharacter_HideShield {

struct BGSObjectInstance
{
    TESForm* pObject;            // +0  // src: PDB 1.10.155
};

struct NiPointerAV
{
    NiAVObject* pObject;         // +0  // src: PDB 1.10.155
};

struct BIPOBJECT
{
    BGSObjectInstance Parent;    // +0
    char pad0[0x28];             // +8
    NiPointerAV spPartClone;     // +0x30
    char pad1[0x20];             // +0x38
};

struct BipedAnim
{
    volatile long refCount;      // BSIntrusiveRefCounted, +0  // src: PDB 1.10.155
    char pad0[4];
    NiNode* pRoot;                 // +8  // src: PDB 1.10.155
    BIPOBJECT object[44];        // +0x10  // src: PDB 1.10.155
};

struct BipedSmartPtr
{
    BipedAnim* pPtr;
};

struct PlayerCharacter
{
    char pad0[0x134];
    unsigned int nWeaponState; // +0x134  // src: PDB 1.10.155
    void HideShield();
};

typedef BipedSmartPtr* (__fastcall *GetBipedFn)(void* self, bool firstPerson);
typedef void (__fastcall *SetAppCulledFn)(NiAVObject* self, bool culled);

struct PlayerCharacterVtbl
{
    void* pad0[0x508 / 8];
    GetBipedFn GetBiped;         // +0x508  // src: PDB 1.10.155
};

struct NiAVObjectVtbl
{
    void* pad0[0x168 / 8];
    SetAppCulledFn SetAppCulled; // +0x168  // src: PDB 1.10.155
};

extern "C" int TESObjectREFR_GetShieldObject(PlayerCharacter* self);
extern "C" void BipedAnim_dtor(BipedAnim* self);
extern "C" void MemoryManager_UpdateInitState(void* buffer, unsigned* fence);
extern "C" void MemoryManager_Deallocate(void* buffer, void* ptr, bool freeMem);

extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

static __forceinline bool AddRef(BipedAnim* biped)
{
    _InterlockedIncrement(&biped->refCount);
    return biped != nullptr;
}

static __forceinline void CullPart(TESForm* parent, NiAVObject* part)
{
    if (parent != nullptr)
    {
        unsigned char formType = parent->cFormType;
        if (formType == 29 || formType == 34)
            (*(NiAVObjectVtbl**)part)->SetAppCulled(part, true);
    }
}

static __forceinline BipedSmartPtr* GetBipedSmart(PlayerCharacter* self, bool firstPerson)
{
    return ((PlayerCharacterVtbl*)*(void**)self)->GetBiped(self, firstPerson);
}

static __forceinline BipedAnim* GetBipedPtr(PlayerCharacter* self, bool firstPerson)
{
    return GetBipedSmart(self, firstPerson)->pPtr;
}

static __forceinline void ReleaseBiped(BipedAnim* biped)
{
    BipedAnim_dtor(biped);
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, biped, false);
}

void PlayerCharacter::HideShield() // src: PC_PDB_2019 0x140e99940
{
    int weaponState = (int)((nWeaponState >> 1) & 7);
    if (weaponState < 3)
        return;

    int shieldObject = TESObjectREFR_GetShieldObject(this);
    BipedSmartPtr* smart = GetBipedSmart(this, false);
    BipedAnim* pPtr = smart->pPtr;
    if (smart->pPtr != nullptr)
        _InterlockedIncrement(&pPtr->refCount);
    if (pPtr != nullptr)
    {
        TESForm* parent;
        unsigned char formType;
        __int64 objectOffset = (__int64)shieldObject * sizeof(BIPOBJECT);
        NiAVObject* part = pPtr->object[shieldObject].spPartClone.pObject;
        if (part != nullptr)
        {
            parent = pPtr->object[shieldObject].Parent.pObject;
            if (parent != nullptr)
            {
                formType = parent->cFormType;
                if (formType == 29 || formType == 34)
                    (*(NiAVObjectVtbl**)part)->SetAppCulled(part, true);
            }
        }
    }

    BipedAnim* newBiped = GetBipedPtr(this, true);
    if (newBiped != pPtr)
    {
        BipedAnim* oldBiped = pPtr;
        pPtr = newBiped;
        if (pPtr != nullptr)
            _InterlockedIncrement(&pPtr->refCount);
        if (oldBiped != nullptr && _InterlockedDecrement(&oldBiped->refCount) == 0)
            ReleaseBiped(oldBiped);
    }

    if (pPtr != nullptr)
    {
        NiAVObject* part = pPtr->object[shieldObject].spPartClone.pObject;
        if (part != nullptr)
        {
            CullPart(pPtr->object[shieldObject].Parent.pObject, part);
        }
        if (_InterlockedDecrement(&pPtr->refCount) == 0)
            ReleaseBiped(pPtr);
    }
}
}   // namespace ns_PlayerCharacter_HideShield

// @f4 0x140e99c40  game/ai/PlayerCharacter.cpp:15136
extern "C" void PlayerCharacter_SetReportCrime(void* rcx, uint32_t edx)
{
    uint8_t* target = (uint8_t*)rcx + 0xdff;

    uint8_t dl = static_cast<uint8_t>(edx & 1);
    uint8_t shifted = dl << 5;

    *target = (*target & 0xdf) | shifted;
}

// @f4 0x140e99c60  game/ai/PlayerCharacter.cpp:10382
namespace ns_PlayerCharacter_CheckGetAwayFromGuards {
class PlayerCharacter;
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x10];
    void* m10;
    uint8_t pad18[0x2];
    unsigned short m1a;
};

struct Object2
{
    unsigned char m0;
};

struct Object3
{
    uint8_t pad0[0xdfe];
    unsigned char : 3;
    unsigned char mdfe_b3 : 1;
};

extern Object* __restrict BSTSingletonSDMBase_pinstanceS_CombatManager;
extern Object3* pPlayer_2;
int CombatingAGuardFunctor_operator_call(Object2*, void*);
unsigned char CombatGroup_IsTarget(void*, void*);

void PlayerCharacter_CheckGetAwayFromGuards(PlayerCharacter* apArg1)
{
    Object* value10 = BSTSingletonSDMBase_pinstanceS_CombatManager;
    int value11 = 1;
    Object2 ftor;
    ftor.m0 = 0;
    int cur = 0;
    if (cur < (&value10->m1a)[0])
    {
        do
        {
            if (value11 != 1)
            {
                break;
            }
            void* value7 = *(void**)((uint8_t*)value10->m10 + ((unsigned __int64)(unsigned int)cur) * 8);
            if (value7 != 0)
            {
                unsigned char result2 = CombatGroup_IsTarget(value7, apArg1);
                if (result2 != 0)
                {
                    value11 = CombatingAGuardFunctor_operator_call(&ftor, value7);
                }
                else
                {
                    value11 = 1;
                }
            }
            else
            {
                value11 = 1;
            }
            cur = cur + 1;
        } while (((unsigned int)cur) < (&value10->m1a)[0]);
    }
    unsigned char value12 = ftor.m0;
    pPlayer_2->mdfe_b3 = value12;
}
}   // namespace ns_PlayerCharacter_CheckGetAwayFromGuards

// @f4 0x140e99d10  game/ai/PlayerCharacter.cpp:11441
struct PlayerCharacter_GetCannibal_Struct {
    uint8_t unk000[0x300];
    void* unk300;
    uint8_t unk308[0xaf5];
    uint8_t unkdfd;
    uint8_t unkdfe;
};

extern "C" bool PlayerCharacter_GetCannibal(PlayerCharacter_GetCannibal_Struct* self)
{
    uint8_t flags = self->unkdfe;
    if ((flags & 1) != 0 || (self->unkdfd & 0x80) != 0 || (flags & 2) != 0) {
        void* p = self->unk300;
        void* q = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 0x20);
        if (q != nullptr && *(reinterpret_cast<uint8_t*>(q) + 0x24) == 0x26) {
            return true;
        }
    }
    return false;
}

// @f4 0x140e99d50  game/ai/PlayerCharacter.cpp:11429
namespace ns_PlayerCharacter_GetVampireFeed {
class AIProcess;
struct PlayerCharacter {
    uint8_t unk00[0x300];
    AIProcess* pCurrentProcess;
    uint8_t unk308[0xaf5];
    uint8_t b0dfd;
    uint8_t b0dfe;
};

extern "C" bool PlayerCharacter_GetVampireFeed(PlayerCharacter* self)
{
    uint8_t al = self->b0dfe;
    if ((al & 1) != 0 || (self->b0dfd & 0x80) != 0 || (al & 2) != 0) {
        void* p = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self->pCurrentProcess) + 0x20);
        if (p != nullptr && *(reinterpret_cast<uint8_t*>(p) + 0x24) == 0x25) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_PlayerCharacter_GetVampireFeed

// @f4 0x140e99d90  game/ai/PlayerCharacter.cpp:11312
namespace ns_PlayerCharacter_InitiateWalkThroughDoor {
struct Object;
struct Object2;
struct PlayerCharacter;
struct Object4;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x88];
    unsigned char m88; // +0x88
};

class AIProcess;
class TESObjectREFR;
struct PlayerCharacter
{
    virtual void vf0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void vf5();
    virtual void vf6();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void vf50();
    virtual void vf51();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void vf76();
    virtual void vf77();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void vf112();
    virtual void vf113();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void vf139();
    virtual void vf140();
    virtual void GetFullyLoaded3D();
    virtual void Is3rdPersonVisible();
    virtual void PopulateGraphProjectsToLoad();
    virtual void GetTESModel();
    virtual void GetVisualsRace();
    virtual void GetPhysicsTransform();
    virtual void GetBoundMin();
    virtual void GetBoundMax();
    virtual void GetBehaviorRootNameOverrides();
    virtual void GetBehaviorRootNameReplacement();
    virtual void GetBehaviorRootData();
    virtual void OnHeadInitialized();
    virtual void InitNonNPCAnimation();
    virtual void CheckAndFixSkinAndBoneOrder();
    virtual void ModifyAnimationUpdateData();
    virtual void ShouldSaveAnimationOnUnloading();
    virtual void ShouldSaveAnimationOnSaving();
    virtual void ShouldPerformRevert();
    virtual void UpdateAnimation();
    virtual void CollectPickNodes();
    virtual void vf161();
    virtual void vf162();
    virtual void GetCurrentBiped();
    virtual void SetBiped();
    virtual void AttachWeapon();
    virtual void RemoveWeapon();
    virtual void CreateInventoryList();
    virtual void DestroyInventoryList();
    virtual void SetRunsInLow();
    virtual void SetObjectReference();
    virtual void MoveHavok();
    virtual void GetLinearVelocity();
    virtual void ApplyMovementDelta();
    virtual void SetActionComplete();
    virtual void SetMovementComplete();
    virtual void Disable();
    virtual void ResetInventory();
    virtual void GetCurrent3D();
    virtual void vf179();
    virtual void vf180();
    virtual void vf181();
    virtual void vf182();
    virtual void OnAddCellPerformQueueReference();
    virtual void DoMoveToHigh();
    virtual void TryMoveToMiddleLow();
    virtual void TryChangeSkyCellActorsProcessLevel();
    virtual void SetDisplayGeometry();
    virtual void TryUpdateActorLastSeenTime();
    virtual void SaveGameTest();
    virtual void GetSaveParentCell();
    virtual void SetParentCell();
    virtual void IsDead();
    virtual void ProcessInWater();
    virtual void ApplyCurrent();
    virtual void GetDecalGroup();
    virtual void InitDefaultWornImpl();
    virtual void HasKeywordHelper();
    virtual void PlayPickUpSound();
    virtual void GetHeading();
    virtual void SetAvoidanceDisabled();
    virtual void DrawWeaponMagicHands();
    virtual void SetPosition();
    virtual void KillDying();
    virtual void Resurrect();
    virtual void PutActorInChairBedQuick();
    virtual void PutActorOnMountQuick();
    virtual void Update();
    virtual void UpdateNoAI();
    virtual void UpdateMotionDrivenState();
    virtual void UpdateCharacterControllerSimulationSettings();
    virtual void PotentiallyFixRagdollState();
    virtual void UpdateNonRenderSafe();
    virtual void ShouldHandleEquipNow();
    virtual void SetCrimeGoldValue();
    virtual void ModCrimeGoldValue();
    virtual void RemoveCrimeGoldValue();
    virtual void GetCrimeGoldValue();
    virtual void GoToPrison();
    virtual void ServePrisonTime();
    virtual void PayFine();
    virtual void GetCurrentEyeLevel();
    virtual void SetInDialoguewithPlayer();
    virtual void GetCannibal();
    virtual void SetCannibal();
    virtual void GetVampireFeed();
    virtual void SetVampireFeed();
    virtual void InitiateVampireFeedPackage();
    virtual void InitiateCannibalPackage();
    virtual void GetEyeHeading();
    virtual void GetEyeAngles();
    virtual void GetEyeVector();
    virtual void SetRefraction();
    virtual void GetAcrobatics();
    virtual void Get3DUpdateFlag();
    virtual void DropObject();
    virtual void PickUpObject();
    virtual void AttachArrow();
    virtual void DetachArrow();
    virtual void ReloadWeapon();
    virtual void UseAmmo();
    virtual void CalculateCachedOwnerIsInCombatantFaction();
    virtual void GetCombatGroup();
    virtual void SetCombatGroup();
    virtual void CheckValidTarget();
    virtual void InitiateDialogue();
    virtual void EndDialogue();
    virtual void SetUpTalkingActivatorActor();
    virtual void InitiateFlee();
    virtual void InitiateGetUpPackage();
    virtual void* PutCreatedPackage(Object4*, int, unsigned char, unsigned char);
    uint8_t pad8[0x2f8];
    AIProcess* pCurrentProcess; // +0x300
    uint8_t pad308[0xa28];
    void* pWalkThroughDoor; // +0xd30
    uint8_t padd38[0xc6];
    unsigned char mdfe; // +0xdfe
    void InitiateWalkThroughDoor(TESObjectREFR* apArg2);
};

struct Object4
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

extern Object2* BSTSingletonSDMBase_pinstanceS_PlayerControls;
void* BGSOpenCloseForm_SetOpenState(void*, unsigned char, int);
void* TESObjectREFR_SetNoCollision(void*, unsigned char);
Object4* TESPackage_CreatePackage(int);
void* TESPackage_SetPackageLocation(Object4*, void*);
void* TESPackage_SetPackageTarget(Object4*, void*);
void* PackageLocation_ctor(void*);
void* PackageLocation_dtor(void*);
void* PackageLocation_SetLocType(void*, int);
void* PackageLocation_SetLocReference(void*, void*);
void* PackageTarget_ctor(void*);
void* PackageTarget_dtor(void*);
void* Actor_StopSprinting(void*);
Object* Actor_QMovementControllerNPC(void*);
void* AIProcess_ComputeLastTimeProcessed(void*);
void* AIProcess_ClearActionHeadTrackTarget(void*, void*, int);
void* AIProcess_SetRunOncePackage(void*, int, void*);
void* MovementControllerNPC_SetAIDriven(void*);

void PlayerCharacter::InitiateWalkThroughDoor(TESObjectREFR* apDoor)
{
    unsigned char loc[32];
    unsigned char newPTarget[24];
    if (apDoor != 0)
    {
        Object* result = Actor_QMovementControllerNPC(this);
        MovementControllerNPC_SetAIDriven(result->m0);
        Actor_StopSprinting(this);
        BSTSingletonSDMBase_pinstanceS_PlayerControls->m88 = 0;
        mdfe |= 2;
        pWalkThroughDoor = apDoor;
        TESObjectREFR_SetNoCollision(this, 1);
        BGSOpenCloseForm_SetOpenState(pWalkThroughDoor, 1, 0);
        AIProcess_SetRunOncePackage(pCurrentProcess, 0, this);
        AIProcess_ClearActionHeadTrackTarget(pCurrentProcess, this, 0);
        Object4* result8 = TESPackage_CreatePackage(PTYPE_TRAVEL);
        result8->m20 |= 6;
        PackageLocation_ctor(loc);
        PackageLocation_SetLocType(loc, PLT_REFERENCE);
        PackageLocation_SetLocReference(loc, apDoor);
        TESPackage_SetPackageLocation(result8, loc);
        PackageTarget_ctor(newPTarget);
        TESPackage_SetPackageTarget(result8, newPTarget);
        AIProcess_ComputeLastTimeProcessed(pCurrentProcess);
        PutCreatedPackage(result8, 0, 1, 0);
        PackageTarget_dtor(newPTarget);
        PackageLocation_dtor(loc);
    }
}
}   // namespace ns_PlayerCharacter_InitiateWalkThroughDoor

// @f4 0x140e9a180  game/ai/PlayerCharacter.cpp:11393
namespace ns_PlayerCharacter_InitiateCannibalPackage {
struct Object;
struct Object2;
struct PlayerCharacter;
struct Actor;
struct Object5;

struct Object
{
    void* m0;
};

struct Object2
{
    uint8_t pad0[0x88];
    unsigned char m88;
};

struct PlayerCharacter
{
    virtual void vf0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void vf5();
    virtual void vf6();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void vf50();
    virtual void vf51();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void vf76();
    virtual void vf77();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void vf112();
    virtual void vf113();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void vf139();
    virtual void vf140();
    virtual void GetFullyLoaded3D();
    virtual void Is3rdPersonVisible();
    virtual void PopulateGraphProjectsToLoad();
    virtual void GetTESModel();
    virtual void GetVisualsRace();
    virtual void GetPhysicsTransform();
    virtual void GetBoundMin();
    virtual void GetBoundMax();
    virtual void GetBehaviorRootNameOverrides();
    virtual void GetBehaviorRootNameReplacement();
    virtual void GetBehaviorRootData();
    virtual void OnHeadInitialized();
    virtual void InitNonNPCAnimation();
    virtual void CheckAndFixSkinAndBoneOrder();
    virtual void ModifyAnimationUpdateData();
    virtual void ShouldSaveAnimationOnUnloading();
    virtual void ShouldSaveAnimationOnSaving();
    virtual void ShouldPerformRevert();
    virtual void UpdateAnimation();
    virtual void CollectPickNodes();
    virtual void vf161();
    virtual void vf162();
    virtual void GetCurrentBiped();
    virtual void SetBiped();
    virtual void AttachWeapon();
    virtual void RemoveWeapon();
    virtual void CreateInventoryList();
    virtual void DestroyInventoryList();
    virtual void SetRunsInLow();
    virtual void SetObjectReference();
    virtual void MoveHavok();
    virtual void GetLinearVelocity();
    virtual void ApplyMovementDelta();
    virtual void SetActionComplete();
    virtual void SetMovementComplete();
    virtual void Disable();
    virtual void ResetInventory();
    virtual void GetCurrent3D();
    virtual void vf179();
    virtual void vf180();
    virtual void vf181();
    virtual void vf182();
    virtual void OnAddCellPerformQueueReference();
    virtual void DoMoveToHigh();
    virtual void TryMoveToMiddleLow();
    virtual void TryChangeSkyCellActorsProcessLevel();
    virtual void SetDisplayGeometry();
    virtual void TryUpdateActorLastSeenTime();
    virtual void SaveGameTest();
    virtual void GetSaveParentCell();
    virtual void SetParentCell();
    virtual void IsDead();
    virtual void ProcessInWater();
    virtual void ApplyCurrent();
    virtual void GetDecalGroup();
    virtual void InitDefaultWornImpl();
    virtual void HasKeywordHelper();
    virtual void PlayPickUpSound();
    virtual void GetHeading();
    virtual void SetAvoidanceDisabled();
    virtual void DrawWeaponMagicHands();
    virtual void SetPosition();
    virtual void KillDying();
    virtual void Resurrect();
    virtual void PutActorInChairBedQuick();
    virtual void PutActorOnMountQuick();
    virtual void Update();
    virtual void UpdateNoAI();
    virtual void UpdateMotionDrivenState();
    virtual void UpdateCharacterControllerSimulationSettings();
    virtual void PotentiallyFixRagdollState();
    virtual void UpdateNonRenderSafe();
    virtual void ShouldHandleEquipNow();
    virtual void SetCrimeGoldValue();
    virtual void ModCrimeGoldValue();
    virtual void RemoveCrimeGoldValue();
    virtual void GetCrimeGoldValue();
    virtual void GoToPrison();
    virtual void ServePrisonTime();
    virtual void PayFine();
    virtual void GetCurrentEyeLevel();
    virtual void SetInDialoguewithPlayer();
    virtual void GetCannibal();
    virtual void SetCannibal();
    virtual void GetVampireFeed();
    virtual void SetVampireFeed();
    virtual void InitiateVampireFeedPackage();
    virtual void InitiateCannibalPackage();
    virtual void GetEyeHeading();
    virtual void GetEyeAngles();
    virtual void GetEyeVector();
    virtual void SetRefraction();
    virtual void GetAcrobatics();
    virtual void Get3DUpdateFlag();
    virtual void DropObject();
    virtual void PickUpObject();
    virtual void AttachArrow();
    virtual void DetachArrow();
    virtual void ReloadWeapon();
    virtual void UseAmmo();
    virtual void CalculateCachedOwnerIsInCombatantFaction();
    virtual void GetCombatGroup();
    virtual void SetCombatGroup();
    virtual void CheckValidTarget();
    virtual void InitiateDialogue();
    virtual void EndDialogue();
    virtual void SetUpTalkingActivatorActor();
    virtual void InitiateFlee();
    virtual void InitiateGetUpPackage();
    virtual void PutCreatedPackage(Object5*, int, uint8_t, unsigned char);
    uint8_t pad8[0xc8];
    __m128 md0;
    uint8_t pad230[0x21e];
    void* __restrict m300;
    uint8_t pad308[0xaf6];
    unsigned char mdfe;
    void PlayerCharacter_InitiateCannibalPackage(Actor* apArg2);
};

struct Actor
{
    uint8_t pad0[0xd0];
    __m128 md0;
};

struct Object5
{
    uint8_t pad0[0x20];
    int m20;
    uint8_t pad24[0x1c];
    void* m40;
    uint8_t pad48[0x78];
    int32_t mc0;
};

struct StackObj30
{
    void* __restrict m0;
    float m8;
};

extern Object2* BSTSingletonSDMBase_pinstanceS_PlayerControls;
extern void* BSTSingletonSDMBase_pinstanceS_PlayerCamera;
void* TESObjectREFR_DisableInputForPlayer(void*, const char*, int);
void* TESObjectREFR_GetHandle(void*, void*);
Object5* TESPackage_CreatePackage(int);
void* TESPackage_SetPackageLocation(Object5*, void*);
void* TESPackage_SetPackageTarget(Object5*, void*);
void* PackageLocation_ctor(void*);
void* PackageLocation_dtor(void*);
void* PackageLocation_SetLocType(void*, int);
void* PackageLocation_SetLocReference(void*, void*);
void* PackageTarget_ctor(void*);
void* PackageTarget_dtor(void*);
void* PackageTarget_SetTargType(void*, int);
void* PackageTarget_SetTargReference_BSPointerHandle(void*, void*);
void* PackageTarget_SetTargValue(void*, int);
void* Actor_StopSprinting(void*);
unsigned char Actor_GetHasBeenEaten(void*);
void* Actor_SetRotation(void*, void*);
Object* Actor_QMovementControllerNPC(void*);
void* AIProcess_ComputeLastTimeProcessed(void*);
void* AIProcess_ClearActionHeadTrackTarget(void*, void*, int);
void* AIProcess_SetRunOncePackage(void*, int, void*);
void* MovementControllerNPC_SetAIDriven(void*);
void* PlayerCamera_StartTempForced3rdPerson(void*);
float NiPoint3_GetZAngleFromVector(void*);

void PlayerCharacter::PlayerCharacter_InitiateCannibalPackage(Actor* apArg2)
{
    __m128 tmp;
    StackObj30 tmp2;
    unsigned char loc[40];
    unsigned char newtarget[24];
    uint32_t tmp5;
    if (0 != apArg2)
    {
        unsigned char result = Actor_GetHasBeenEaten(apArg2);
        if (0 == result)
        {
            TESObjectREFR_DisableInputForPlayer(this, "InitiateCannibalPackage", 0xde5);
            Object* result3 = Actor_QMovementControllerNPC(this);
            MovementControllerNPC_SetAIDriven(result3->m0);
            Actor_StopSprinting(this);
            BSTSingletonSDMBase_pinstanceS_PlayerControls->m88 = 0;
            this->mdfe |= 2;
            PlayerCamera_StartTempForced3rdPerson(BSTSingletonSDMBase_pinstanceS_PlayerCamera);
            tmp = _mm_sub_ps(apArg2->md0, this->md0);
            float result7 = NiPoint3_GetZAngleFromVector(&tmp);
            tmp2.m0 = 0;
            tmp2.m8 = result7;
            Actor_SetRotation(this, &tmp2);
            AIProcess_SetRunOncePackage(this->m300, 0, this);
            AIProcess_ClearActionHeadTrackTarget(this->m300, this, 0);
            Object5* result11 = TESPackage_CreatePackage(PTYPE_CANNIBAL);
            result11->m20 |= 6;
            PackageLocation_ctor(loc);
            PackageLocation_SetLocType(loc, PLT_REFERENCE);
            PackageLocation_SetLocReference(loc, this);
            TESPackage_SetPackageLocation(result11, loc);
            PackageTarget_ctor(newtarget);
            TESPackage_SetPackageTarget(result11, newtarget);
            result11->mc0 = 0x2d;
            PackageTarget_SetTargType(result11->m40, 0);
            void* value21 = result11->m40;
            PackageTarget_SetTargReference_BSPointerHandle(value21, (TESObjectREFR_GetHandle(apArg2, &tmp5)));
            auto t1 = result11->m40;
            PackageTarget_SetTargValue(t1, 0);
            AIProcess_ComputeLastTimeProcessed(this->m300);
            this->PutCreatedPackage(result11, 0, 1, 0);
            PackageTarget_dtor(newtarget);
            PackageLocation_dtor(loc);
        }
    }
}
}   // namespace ns_PlayerCharacter_InitiateCannibalPackage

// @f4 0x140e9a4c0  game/ai/PlayerCharacter.cpp:1284
namespace ns_PlayerCharacter_GetInventoryEncumbrance {
class TESObjectREFR {
public:
    float GetCarryWeight();
};

extern "C" {
float TESObjectREFR_GetWeightInContainer(TESObjectREFR* a);
}

void PlayerCharacter_GetInventoryEncumbrance(TESObjectREFR* self, float* afCurrentEncumbrance, float* afMaxEncumbrance)
{
    *afMaxEncumbrance = self->GetCarryWeight();
    *afCurrentEncumbrance = TESObjectREFR_GetWeightInContainer(self);
}
}   // namespace ns_PlayerCharacter_GetInventoryEncumbrance

// @f4 0x140e9a720  game/ai/PlayerCharacter.cpp:1294
namespace ns_PlayerCharacter_GetWaterCell {
struct CellPoint {
  float x, y;
  CellPoint(float a, float b) : x(a), y(b) {}
  CellPoint operator+(const CellPoint &p) const {
    return CellPoint(x + p.x, y + p.y);
  }
};
extern const float CELL_WIDTH_FLOAT;
struct TESObjectCELL {
  char formData[0x40];
  unsigned short flags;
  bool interior() const { return (flags & 1) != 0; }
  bool hasWater() const { return ((flags >> 1) & 1) != 0; }
};
struct TESWorldSpace;
struct TES {
  TESWorldSpace *GetWorldSpace() const;
  TESObjectCELL *GetGridCellCell(int x, int y) const;
  TESObjectCELL **FindFirstGridCellWithWater() const;
};
extern TES *tes_2;

static int cellCoordinate(float coordinate) {
  float whole = float(int(coordinate));
  if (!(coordinate - whole >= 0))
    whole -= 1.0f;
  return int(whole) >> 12;
}

struct TESObjectREFR {
  char referenceData[0xb8];
  TESObjectCELL *parentCell;
  char orientation[0x10];
  float x, y, z;
  TESObjectCELL *PlayerCharacter_GetWaterCell(float radius) const;
};

TESObjectCELL *TESObjectREFR::PlayerCharacter_GetWaterCell(float afCheckRadius) const {
  bool wide = false;
  if (afCheckRadius > 2048.0f) {
    afCheckRadius = 2048.0f;
    wide = true;
  }
  TESObjectCELL *cell = parentCell;
  if (!cell || (!cell->interior() && !cell->hasWater() &&
                tes_2->GetWorldSpace())) {
    float px = x, py = y;
    int cx = cellCoordinate(px), cy = cellCoordinate(py);
    CellPoint low(float(cx * 4096), float(cy * 4096));
    CellPoint span(CELL_WIDTH_FLOAT, CELL_WIDTH_FLOAT);
    CellPoint high = span + low;
    int dx = 0;
    if (!(px - afCheckRadius > low.x))
      dx = -1;
    else if (px + afCheckRadius >= high.x)
      dx = 1;
    if (dx)
      cell = tes_2->GetGridCellCell(cx + dx, cy);
    if (!cell || !cell->hasWater()) {
      int dy = 0;
      if (!(py - afCheckRadius > low.y))
        dy = -1;
      else if (py + afCheckRadius >= high.y)
        dy = 1;
      if (dy)
        cell = tes_2->GetGridCellCell(cx, cy + dy);
      if ((!cell || !cell->hasWater()) && dx && dy) {
        cell = tes_2->GetGridCellCell(cx + dx, cy + dy);
        if ((!cell || !cell->hasWater()) && wide) {
          TESObjectCELL **found = tes_2->FindFirstGridCellWithWater();
          if (found)
            cell = *found;
        }
      }
    }
  }
  if (cell && !cell->hasWater())
    cell = 0;
  return cell;
}
}   // namespace ns_PlayerCharacter_GetWaterCell

// @f4 0x140e9a990  game/ai/PlayerCharacter.cpp:2919
namespace ns_PlayerCharacter_CenterOnCell {
class BGSEncounterZone;
class TES;
class TESForm;
class TESObjectCELL;
class TESWorldSpace;
extern void Main_DoBeforeNewOrLoad();
extern class TESForm *TESForm_GetFormByEditorID_char(char const *apSearchID);
extern void TES_CancelMasterFileLoads(TES *self);
extern class TESWorldSpace *TESDataHandler_GetExtCellDataFromFileByEditorID(TESDataHandler *self,
                                          char const *apCellID, int &aiOutX,
                                          int &aiOutY);
extern class BGSEncounterZone *TESWorldSpace_GetEncounterZone(TESWorldSpace const *self);
extern void SetZoneAttachDetachTimes(class BGSEncounterZone *apNewZone);
extern class TESObjectCELL *TESWorldSpace_LoadCell(TESWorldSpace *self, int aiInX,
                                          int aiInY);
extern void TESObjectCELL_GetDataXandY(TESObjectCELL const *self, int &arX, int &arY);
extern void TES_ResumeMasterFileLoads(TES *self);
extern class BGSEncounterZone *TESObjectCELL_GetEncounterZone(TESObjectCELL const *self);
extern void TESObjectCELL_GetCOCPlacementInfo(TESObjectCELL *self, class NiPoint3 &aOutPos,
                          class NiPoint3 &aOutRot, bool abAllowCellLoad);
extern TES *tes_2;
extern TESDataHandler *BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern bool Main_bGameSystemsShouldUpdate;

extern const unsigned BSUntypedPointerHandle_21_5_hNull;
class TESForm {
public:
  char header[26];
  unsigned char type;
};
class TESObjectCELL : public TESForm {
public:
  char cellData[0x40 - sizeof(TESForm)];
  unsigned flags;
  char cellState[0xc8 - 0x44];
  TESWorldSpace *world;
  bool Interior() const { return (flags & 1) != 0; }
};
extern NiPoint3 const NiPoint3_ZERO;
struct ObjectRefHandle {
  unsigned value;
  ObjectRefHandle &operator=(const unsigned &id) {
    value = id;
    return *this;
  }
};
struct PLAYER_TARGET_LOC {
  TESWorldSpace *world;
  TESObjectCELL *interior;
  class DoorTeleportData *transitionTel;
  NiPoint3 location, angle;
  class TESObjectREFR *walkThroughDoor;
  void (*arrivalFunc)(void *);
  void *arrivalFuncData;
  ObjectRefHandle furnitureRef, fastTravelMarker;
  float fastTravelDist;
  bool resetWeather, allowAutoSave, preventLoadMenu, skyTransition, isValid;
  void Clear() {
    world = 0;
    interior = 0;
    transitionTel = 0;
    location = NiPoint3_ZERO;
    angle = NiPoint3_ZERO;
    walkThroughDoor = 0;
    arrivalFunc = 0;
    arrivalFuncData = 0;
    furnitureRef = BSUntypedPointerHandle_21_5_hNull;
    fastTravelMarker = BSUntypedPointerHandle_21_5_hNull;
    fastTravelDist = 0.0f;
    resetWeather = false;
    allowAutoSave = true;
    skyTransition = false;
    isValid = false;
    preventLoadMenu = false;
  }
};
class PlayerCharacter {
public:
  char actorData[0x8e8];
  PLAYER_TARGET_LOC kQueuedTargetLoc;
  bool CenterOnCell(const char *, TESObjectCELL *);
};
// src: PC_PDB_2019 0x140e9a990
bool PlayerCharacter::CenterOnCell(const char *apCellID,
                                   TESObjectCELL *apCellIn) {
  Main_DoBeforeNewOrLoad();
  if (!apCellIn) {
    TESForm *form = TESForm_GetFormByEditorID_char(apCellID);
    if (form && form->type == 63)
      apCellIn = static_cast<TESObjectCELL *>(form);
  }
  TES_CancelMasterFileLoads(tes_2);
  if (!apCellIn) {
    int ix = 0, iy = 0;
    TESWorldSpace *world = TESDataHandler_GetExtCellDataFromFileByEditorID(BSTSingletonSDMBase_pinstanceS_TESDataHandler, apCellID, ix, iy);
    if (world) {
      SetZoneAttachDetachTimes(TESWorldSpace_GetEncounterZone(world));
      apCellIn = TESWorldSpace_LoadCell(world, ix, iy);
    }
  } else if (!apCellIn->Interior()) {
    TESWorldSpace *world = apCellIn->world;
    if (world) {
      SetZoneAttachDetachTimes(TESWorldSpace_GetEncounterZone(world));
      int icellX, icellY;
      TESObjectCELL_GetDataXandY(apCellIn, icellX, icellY);
      TESWorldSpace_LoadCell(world, icellX, icellY);
    }
  }
  TES_ResumeMasterFileLoads(tes_2);
  bool found = false;
  if (apCellIn) {
    found = true;
    Main_bGameSystemsShouldUpdate = true;
    if (apCellIn->Interior())
      SetZoneAttachDetachTimes(TESObjectCELL_GetEncounterZone(apCellIn));
    NiPoint3 pos, rot;
    rot = NiPoint3_ZERO;
    TESObjectCELL_GetCOCPlacementInfo(apCellIn, pos, rot, true);
    kQueuedTargetLoc.Clear();
    kQueuedTargetLoc.location = pos;
    kQueuedTargetLoc.angle = rot;
    kQueuedTargetLoc.resetWeather = true;
    if (apCellIn->Interior())
      kQueuedTargetLoc.interior = apCellIn;
    else
      kQueuedTargetLoc.world = apCellIn->world;
    kQueuedTargetLoc.isValid = true;
  }
  return found;
}
}   // namespace ns_PlayerCharacter_CenterOnCell

// @f4 0x140e9bde0  game/ai/PlayerCharacter.cpp:14369
namespace ns_PlayerCharacter_SetCurrentAmmoCount {

// src: modding community (Buffout 4 PDB)
class Actor {
public:
    // Actor::SetCurrentAmmoCount(BGSEquipIndex,uint)  // src: modding community (Buffout 4 PDB)
    void Actor_SetCurrentAmmoCount(BGSEquipIndex equipIndex, uint32_t count);
};

// src: modding community (Buffout 4 PDB)
class PlayerCharacter : public Actor {
public:
    void SetCurrentAmmoCount(uint32_t count, BGSEquipIndex equipIndex);
};

// Sets the ammo count for one equip slot (the actor version takes the arguments the other way round).  src: modding
// community (Buffout 4 PDB)
void PlayerCharacter::SetCurrentAmmoCount(uint32_t auiCount, BGSEquipIndex aEquipIndex)
{
    Actor_SetCurrentAmmoCount(aEquipIndex, auiCount);
}
}   // namespace ns_PlayerCharacter_SetCurrentAmmoCount

// @f4 0x140e9be00  game/ai/PlayerCharacter.cpp:14375
namespace ns_PlayerCharacter_ReloadWeapon {
struct TESAmmo
{
    uint8_t unk000[0x168];
    int32_t data_uiHealth;
};

struct Source
{
    uint8_t unk000[0x200];
    TESAmmo* target;
};

struct Holder
{
    uint8_t unk000[0x68];
    TESAmmo* target;
};

struct Handle
{
    Source* first;
    Holder* second;
};

struct Config
{
    uint8_t unk000[0x40];
    int32_t unk40;
};


class TESObjectREFR;
struct PlayerCharacter
{
    uint8_t unk000[0xd80];
    TESObjectREFR* pWeaponAmmoRef;
    int32_t EquippingAmmoCount;
};

extern void* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern Config* BSTSingletonSDMBase_pinstanceS_VATS;
extern TESAmmo* AmmoJunkJet_DO_pForm;
extern int32_t BGSEquipIndex_DEFAULT;

extern "C" bool TESAmmo_GetReloadsWithAmmoRef(TESAmmo* target);
extern "C" void* InterfaceStrings_QVATSMenu();
extern "C" bool UI_GetMenuOpen_BSFixedString(void* owner, void* item);
extern "C" void ContainerMenu_OpenContainerMenu(void* callback, int32_t mode, int32_t flags);
extern "C" bool Actor_ReloadWeapon(PlayerCharacter* self, Handle* handle, BGSEquipIndex value);
extern "C" unsigned int Actor_GetCurrentAmmoCount(PlayerCharacter* self, int32_t id);
extern "C" void Actor_SetCurrentAmmoCount(PlayerCharacter* self, int32_t id, unsigned int count);
extern "C" void SendHUDMessage_OnPlayerReloaded();

bool PlayerCharacter_ReloadWeapon(PlayerCharacter* self, Handle* arWeapon, BGSEquipIndex aEquipIndex)
{
    Source* first = arWeapon->first;
    bool result = false;
    TESAmmo* target = first != nullptr
        ? (arWeapon->second != nullptr ? arWeapon->second->target : first->target)
        : nullptr;

    if (TESAmmo_GetReloadsWithAmmoRef(target))
    {
        void* owner = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
        void* item = InterfaceStrings_QVATSMenu();
        if (!UI_GetMenuOpen_BSFixedString(owner, item) || BSTSingletonSDMBase_pinstanceS_VATS->unk40 != 0)
        {
            int32_t mode = target == AmmoJunkJet_DO_pForm ? 5 : 7;
            ContainerMenu_OpenContainerMenu(self->pWeaponAmmoRef, mode, 0);
            result = true;
        }
    }
    else
    {
        result = Actor_ReloadWeapon(self, arWeapon, aEquipIndex);
        if (self->EquippingAmmoCount >= 0 && target != nullptr && target->data_uiHealth == 0)
        {
            unsigned int limit = Actor_GetCurrentAmmoCount(self, BGSEquipIndex_DEFAULT);
            int32_t count = self->EquippingAmmoCount;
            Actor_SetCurrentAmmoCount(self, BGSEquipIndex_DEFAULT, limit < (unsigned int)count ? limit : (unsigned int)count);
            self->EquippingAmmoCount = -1;
        }
    }

    SendHUDMessage_OnPlayerReloaded();
    return result;
}
}   // namespace ns_PlayerCharacter_ReloadWeapon

// @f4 0x140e9bf30  game/ai/PlayerCharacter.cpp:13885
#pragma push_macro("RESERVED_VIRTUAL")
#pragma push_macro("RESERVED_VIRTUALS_16")
#pragma push_macro("RESERVED_VIRTUALS_2")
#pragma push_macro("RESERVED_VIRTUALS_32")
#pragma push_macro("RESERVED_VIRTUALS_4")
#pragma push_macro("RESERVED_VIRTUALS_64")
#pragma push_macro("RESERVED_VIRTUALS_8")
namespace ns_PlayerCharacter_CopyToInventoryActor {

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pointer(nullptr) {}
    BSTSmartPointer(const BSTSmartPointer& other);
    ~BSTSmartPointer();

    operator bool() const { return pointer != nullptr; }
    T* operator->() const { return pointer; }

private:
    T* pointer;
};

enum class ENUM_FORM_ID : uint8_t
{
    kArmor = 0x1D
};

enum class ITEM_REMOVE_REASON
{
    kRemove
};

// Unused vtable entries in these partial class declarations.
#define RESERVED_VIRTUAL(name) virtual void ReservedVirtual##name() = 0
#define RESERVED_VIRTUALS_2(name) RESERVED_VIRTUAL(name##0); RESERVED_VIRTUAL(name##1)
#define RESERVED_VIRTUALS_4(name) RESERVED_VIRTUALS_2(name##0); RESERVED_VIRTUALS_2(name##1)
#define RESERVED_VIRTUALS_8(name) RESERVED_VIRTUALS_4(name##0); RESERVED_VIRTUALS_4(name##1)
#define RESERVED_VIRTUALS_16(name) RESERVED_VIRTUALS_8(name##0); RESERVED_VIRTUALS_8(name##1)
#define RESERVED_VIRTUALS_32(name) RESERVED_VIRTUALS_16(name##0); RESERVED_VIRTUALS_16(name##1)
#define RESERVED_VIRTUALS_64(name) RESERVED_VIRTUALS_32(name##0); RESERVED_VIRTUALS_32(name##1)

class TESForm
{
public:
    RESERVED_VIRTUALS_16(a);
    RESERVED_VIRTUALS_8(b);
    RESERVED_VIRTUALS_4(c);
    RESERVED_VIRTUAL(d);
    virtual bool GetPlayable(const TBO_InstanceData* instanceData) const;
    RESERVED_VIRTUALS_16(e);
    virtual bool IsBoundObject() const;
    RESERVED_VIRTUALS_4(f);
    RESERVED_VIRTUALS_2(g);
    RESERVED_VIRTUAL(h);
    virtual void Copy(TESForm* source);

protected:
    uint8_t formData[0x12];

public:
    ENUM_FORM_ID formType;
};

class TESBoundObject : public TESForm {};
class TESObjectARMO : public TESBoundObject {};

class TESNPC : public TESBoundObject
{
public:
    TESObjectARMO* GetSkin() const;
};


TESContainer* TESForm_GetFormComponent_2(TESForm* form, uint32_t componentType);

struct BGSObjectInstance
{
    TESForm* object;
    TBO_InstanceData* instanceData;
};

struct BIPOBJECT
{
    BGSObjectInstance item;
    uint8_t modelData[0x20];
    NiAVObject* partClone;
    uint8_t animationData[0x20];
};

class BipedAnim
{
public:
    static const unsigned kSlotCount = 44;

    uint8_t header[0x10];
    BIPOBJECT objects[kSlotCount];
};

class TESObjectREFR : public TESForm
{
protected:
    uint8_t referenceData[0xC0];
    TESBoundObject* baseObject;

public:
    RESERVED_VIRTUALS_64(i);
    RESERVED_VIRTUALS_2(j);
    RESERVED_VIRTUAL(k);
    virtual void AddObjecttoContainer(TESBoundObject* object, BSTSmartPointer<ExtraDataList> extraData, int count,
                                      TESObjectREFR* source, ITEM_REMOVE_REASON reason);
    RESERVED_VIRTUALS_32(l);
    RESERVED_VIRTUALS_4(m);
    RESERVED_VIRTUALS_2(n);
    virtual const BSTSmartPointer<BipedAnim>& GetBiped(bool firstPerson) const;
};

#undef RESERVED_VIRTUALS_64
#undef RESERVED_VIRTUALS_32
#undef RESERVED_VIRTUALS_16
#undef RESERVED_VIRTUALS_8
#undef RESERVED_VIRTUALS_4
#undef RESERVED_VIRTUALS_2
#undef RESERVED_VIRTUAL

class Actor : public TESObjectREFR
{
    friend class PlayerCharacter;

public:
    TESNPC* GetNPC() const;
};

class PlayerCharacter : public Actor
{
public:
    void CopyToInventoryActor(Actor* inventoryActor);
};

// src: PC_PDB_2019 0x140e9bf30
void PlayerCharacter::CopyToInventoryActor(Actor* apInvActor)
{
    TESBoundObject* inventoryBase = apInvActor->baseObject;
    inventoryBase->Copy(baseObject);
    TESForm_GetFormComponent_2(inventoryBase, 'TNCC')->FreeObjectList();

    const BSTSmartPointer<BipedAnim>& biped = GetBiped(false);
    if (biped) {
        TESObjectARMO* skin = GetNPC()->GetSkin();
        for (unsigned slotIndex = 0; slotIndex < BipedAnim::kSlotCount; ++slotIndex) {
            const BIPOBJECT& slot = biped->objects[slotIndex];
            if (slot.item.object && slot.item.object->IsBoundObject() && slot.partClone && skin != slot.item.object &&
                (slot.item.object->formType != ENUM_FORM_ID::kArmor ||
                 slot.item.object->GetPlayable(slot.item.instanceData))) {
                apInvActor->AddObjecttoContainer(static_cast<TESBoundObject*>(slot.item.object),
                                                     BSTSmartPointer<ExtraDataList>(), 1, nullptr,
                                                     ITEM_REMOVE_REASON::kRemove);
            }
        }
    }
}
}   // namespace ns_PlayerCharacter_CopyToInventoryActor
#pragma pop_macro("RESERVED_VIRTUAL")
#pragma pop_macro("RESERVED_VIRTUALS_16")
#pragma pop_macro("RESERVED_VIRTUALS_2")
#pragma pop_macro("RESERVED_VIRTUALS_32")
#pragma pop_macro("RESERVED_VIRTUALS_4")
#pragma pop_macro("RESERVED_VIRTUALS_64")
#pragma pop_macro("RESERVED_VIRTUALS_8")

// @f4 0x140e9c060  game/ai/PlayerCharacter.cpp:1193
extern void* BSTSingletonSDMBase_pinstanceS_FavoritesManager;
void TESObjectREFR_CreateInventoryList();
void FavoritesManager_RegisterPlayer(void*);

void PlayerCharacter_CreateInventoryList()
{
    TESObjectREFR_CreateInventoryList();
    FavoritesManager_RegisterPlayer(BSTSingletonSDMBase_pinstanceS_FavoritesManager);
}

// @f4 0x140e9c080  game/ai/PlayerCharacter.cpp:1200
namespace ns_PlayerCharacter_DestroyInventoryList {
class PlayerCharacter;
extern void* BSTSingletonSDMBase_pinstanceS_FavoritesManager;
void TESObjectREFR_DestroyInventoryList(void*);
void FavoritesManager_UnregisterPlayer(void*);

void PlayerCharacter_DestroyInventoryList(PlayerCharacter* apArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_FavoritesManager != 0)
    {
        FavoritesManager_UnregisterPlayer(BSTSingletonSDMBase_pinstanceS_FavoritesManager);
    }
    TESObjectREFR_DestroyInventoryList(apArg1);
}
}   // namespace ns_PlayerCharacter_DestroyInventoryList

// @f4 0x140e9c0b0  game/ai/PlayerCharacter.cpp:1215
// Does nothing (an empty override or callback).
void PlayerCharacter_SetActorStartingPosition()
{
}

// @f4 0x140e9c0c0  game/ai/PlayerCharacter.cpp:1220
namespace ns_PlayerCharacter_SetLifeState {
extern "C" void Actor_SetLifeState(void* self);
extern "C" void* PlayerLifeStateChanged_QEventSource();
extern "C" void BSTEventSource_PlayerLifeStateChanged_Event_Notify(void* self, uint32_t* value);

struct PlayerCharacter {
    uint8_t unk00[0x130];
    uint32_t flags130;
};

extern "C" void PlayerCharacter_SetLifeState(PlayerCharacter* self)
{
    Actor_SetLifeState(self);
    uint32_t value = (self->flags130 >> 0x11) & 0xF;
    void* obj = PlayerLifeStateChanged_QEventSource();
    BSTEventSource_PlayerLifeStateChanged_Event_Notify(obj, &value);
}
}   // namespace ns_PlayerCharacter_SetLifeState

// @f4 0x140e9c100  game/ai/PlayerCharacter.cpp:1370
namespace ns_PlayerCharacter_RequestPositionPlayer {
struct PLAYER_TARGET_LOC {
	uint64_t pWorld;
	uint64_t pInterior;
	uint64_t pTransitionTel;
	uint32_t Location_x;
	uint32_t Location_y;
	uint32_t Location_z;
	uint32_t Angle_x;
	uint32_t Angle_y;
	uint32_t Angle_z;
	uint64_t pWalkThroughDoor;
	uint64_t pfnArrivalFunc;
	uint64_t iArrivalFuncData;
	uint32_t hFurnitureRef;
	uint32_t hFastTravelMarker;
	uint32_t fFastTravelDist;
	uint8_t bResetWeather;
	uint8_t bAllowAutoSave;
	uint8_t bPreventLoadMenu;
	uint8_t bSkyTransition;
	uint8_t bIsValid;
};

struct PlayerCharacter {
	uint8_t unk000[0x8e8];
	uint64_t kQueuedTargetLoc_pWorld;
	uint64_t kQueuedTargetLoc_pInterior;
	uint64_t kQueuedTargetLoc_pTransitionTel;
	uint32_t kQueuedTargetLoc_Location_x;
	uint32_t kQueuedTargetLoc_Location_y;
	uint32_t kQueuedTargetLoc_Location_z;
	uint32_t kQueuedTargetLoc_Angle_x;
	uint32_t kQueuedTargetLoc_Angle_y;
	uint32_t kQueuedTargetLoc_Angle_z;
	uint64_t kQueuedTargetLoc_pWalkThroughDoor;
	uint64_t kQueuedTargetLoc_pfnArrivalFunc;
	uint64_t kQueuedTargetLoc_iArrivalFuncData;
	uint32_t kQueuedTargetLoc_hFurnitureRef;
	uint32_t kQueuedTargetLoc_hFastTravelMarker;
	uint32_t kQueuedTargetLoc_fFastTravelDist;
	uint8_t kQueuedTargetLoc_bResetWeather;
	uint8_t kQueuedTargetLoc_bAllowAutoSave;
	uint8_t kQueuedTargetLoc_bPreventLoadMenu;
	uint8_t kQueuedTargetLoc_bSkyTransition;
	uint8_t kQueuedTargetLoc_bIsValid;
    void RequestPositionPlayer(const PLAYER_TARGET_LOC& settings);
};

void PlayerCharacter::RequestPositionPlayer(const PLAYER_TARGET_LOC& arkTargetLoc)
{
	kQueuedTargetLoc_pWorld = arkTargetLoc.pWorld;
	kQueuedTargetLoc_pInterior = arkTargetLoc.pInterior;
	kQueuedTargetLoc_pTransitionTel = arkTargetLoc.pTransitionTel;
	kQueuedTargetLoc_Location_x = arkTargetLoc.Location_x;
	kQueuedTargetLoc_Location_y = arkTargetLoc.Location_y;
	kQueuedTargetLoc_Location_z = arkTargetLoc.Location_z;
	kQueuedTargetLoc_Angle_x = arkTargetLoc.Angle_x;
	kQueuedTargetLoc_Angle_y = arkTargetLoc.Angle_y;
	kQueuedTargetLoc_Angle_z = arkTargetLoc.Angle_z;
	kQueuedTargetLoc_pWalkThroughDoor = arkTargetLoc.pWalkThroughDoor;
	kQueuedTargetLoc_pfnArrivalFunc = arkTargetLoc.pfnArrivalFunc;
	kQueuedTargetLoc_iArrivalFuncData = arkTargetLoc.iArrivalFuncData;
	kQueuedTargetLoc_hFurnitureRef = arkTargetLoc.hFurnitureRef;
	kQueuedTargetLoc_hFastTravelMarker = arkTargetLoc.hFastTravelMarker;
	kQueuedTargetLoc_fFastTravelDist = arkTargetLoc.fFastTravelDist;
	kQueuedTargetLoc_bResetWeather = arkTargetLoc.bResetWeather;
	kQueuedTargetLoc_bAllowAutoSave = arkTargetLoc.bAllowAutoSave;
	kQueuedTargetLoc_bPreventLoadMenu = arkTargetLoc.bPreventLoadMenu;
	kQueuedTargetLoc_bSkyTransition = arkTargetLoc.bSkyTransition;
	kQueuedTargetLoc_bIsValid = arkTargetLoc.bIsValid;
}
}   // namespace ns_PlayerCharacter_RequestPositionPlayer

// @f4 0x140e9c1d0  game/ai/PlayerCharacter.cpp:1381
// src: reasoned - read byte at offset 0x940
unsigned char PlayerCharacter_HasRequestedPositionPlayer(void* self)
{
    return *(unsigned char *)&((fields::PlayerCharacter *)self)->kQueuedTargetLoc_bIsValid;
}

// @f4 0x140e9d2c0  game/ai/PlayerCharacter.cpp:2605
namespace ns_PlayerCharacter_QueueFastTravel {
struct TESWorldSpace;
struct TESObjectCELL;
struct DoorTeleportData;
struct TESObjectREFR;
struct PlayerCharacter;


struct BSUntypedPointerHandle {
    unsigned int iBits;
};

template <class T>
struct BSPointerHandle : BSUntypedPointerHandle {
};

template <class T>
struct NiPointer {
    T* m_pObject;
};


struct NiRefObject {
    virtual void ReleaseRef() {}
    virtual void DeleteThis() {}
    volatile long m_uiRefCount;
};

struct BSHandleRefObject : NiRefObject {
};

struct TESObjectREFR {
    char m_pad00[0x20];
    BSHandleRefObject handleRefObject;
    char m_pad30[0x88];
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
};

struct TESObjectCELL {
    char m_pad00[0x40];
    unsigned short sCellFlags;
};

struct TES {
    char m_pad00[0xc5];
    bool bRunningCellTests;
    bool bRunningCellTests2;
};

struct PLAYER_TARGET_LOC {
    TESWorldSpace* pWorld;
    TESObjectCELL* pInterior;
    DoorTeleportData* pTransitionTel;
    NiPoint3 Location;
    NiPoint3 Angle;
    TESObjectREFR* pWalkThroughDoor;
    void(__fastcall* pfnArrivalFunc)(__int64);
    __int64 iArrivalFuncData;
    BSPointerHandle<TESObjectREFR> hFurnitureRef;
    BSPointerHandle<TESObjectREFR> hFastTravelMarker;
    float fFastTravelDist;
    bool bResetWeather;
    bool bAllowAutoSave;
    bool bPreventLoadMenu;
    bool bSkyTransition;
    bool bIsValid;
};

struct PlayerCharacter {
    void QueueFastTravel(BSPointerHandle<TESObjectREFR>* ahMarkerRef, bool abAllowAutoSave);
};

extern "C" void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(BSPointerHandle<TESObjectREFR>* ahHandle, NiPointer<TESObjectREFR>* aspOut);
extern "C" TESWorldSpace* TESObjectREFR_GetWorldSpace(TESObjectREFR* apRefr);
extern "C" void PlayerCharacter_RequestPositionPlayer(PlayerCharacter* apPlayer, PLAYER_TARGET_LOC* apLoc);

extern unsigned int BSUntypedPointerHandle_21_5_hNull;
extern TES* tes_2;
extern PlayerCharacter* pPlayer_2;

// src: PC_PDB_2019 0x140e9d2c0
void PlayerCharacter::QueueFastTravel(BSPointerHandle<TESObjectREFR>* ahMarkerRef, bool abAllowAutoSave)
{
    NiPointer<TESObjectREFR> spref;
    spref.m_pObject = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(ahMarkerRef, &spref);
    TESObjectREFR* refr = spref.m_pObject;
    if (refr != nullptr)
    {
        TES* tes = tes_2;
        if (tes != nullptr && !tes->bRunningCellTests && !tes->bRunningCellTests2)
        {
            PLAYER_TARGET_LOC loc;
            float y = refr->data.Location.y;
            uint32_t hFurn = BSUntypedPointerHandle_21_5_hNull;
            loc.fFastTravelDist = 0.0f;
            float x = refr->data.Location.x;
            loc.Location.y = y;
            loc.hFurnitureRef.iBits = hFurn;
            TESObjectCELL* cell = refr->pParentCell;
            loc.pWorld = nullptr;
            loc.pTransitionTel = nullptr;
            loc.pWalkThroughDoor = nullptr;
            loc.pfnArrivalFunc = nullptr;
            float ax = refr->data.Angle.x;
            loc.Location.x = x;
            float z = refr->data.Location.z;
            loc.Angle.x = ax;
            float az = refr->data.Angle.z;
            loc.Location.z = z;
            float ay = refr->data.Angle.y;
            loc.Angle.z = az;
            loc.Angle.y = ay;
            loc.iArrivalFuncData = 0;
            *(uint16_t*)&loc.bPreventLoadMenu = 0;
            loc.bIsValid = true;
            loc.bResetWeather = true;
            loc.pInterior = cell;
            if (loc.pInterior == nullptr || (loc.pInterior->sCellFlags & 1) == 0)
            {
                loc.pInterior = nullptr;
                loc.pWorld = TESObjectREFR_GetWorldSpace(refr);
            }
            loc.hFastTravelMarker.iBits = ahMarkerRef->iBits;
            loc.bAllowAutoSave = abAllowAutoSave;
            PlayerCharacter_RequestPositionPlayer(pPlayer_2, &loc);
        }
        BSHandleRefObject* refObject = &refr->handleRefObject;
        if ((_InterlockedExchangeAdd(&refObject->m_uiRefCount, -1) - 1) & 0x3FF)
            return;
        refObject->DeleteThis();
    }
}
}   // namespace ns_PlayerCharacter_QueueFastTravel

// @f4 0x140e9d430  game/ai/PlayerCharacter.cpp:2629
namespace ns_PlayerCharacter_ClearCellsIfTargetNotLoaded {
extern "C" void* TESObjectCELL_Get3D(void* self);
extern "C" void TESObjectCELL_RemoveReference(void* self, void* arg);
extern "C" void TES_DetachAllCells(void* self);
extern "C" void* BSTSingletonImplicit_MemoryLevelManager_QInstance();
extern "C" void MemoryLevelManager_BeginMemoryFree(void* self, void* arg2, uint32_t arg3, uint8_t arg4);
extern "C" void TES_ClearAllCells(void* self, uint32_t arg2, uint8_t arg3);
extern "C" void MemoryLevelManager_FreeReleasedObjects(void* self);
extern "C" void MemoryLevelManager_EndMemoryFree(void* self, void* flags);
extern "C" void* pPlayer_2;
extern "C" void* tes_2;

class TESObjectCELL;
struct PlayerCharacter {
    uint8_t unk00[0xb8];
    void* pParentCell;
};

extern "C" void PlayerCharacter_ClearCellsIfTargetNotLoaded(PlayerCharacter* self, void* arg)
{
    if (arg != nullptr) {
        void* r = TESObjectCELL_Get3D(arg);
        if (r != nullptr) {
            return;
        }
    }

    void* rdi = self->pParentCell;
    if (rdi != nullptr) {
        TESObjectCELL_RemoveReference(rdi, pPlayer_2);
        self->pParentCell = rdi;
        TES_DetachAllCells(tes_2);
        self->pParentCell = nullptr;
        void** vtbl = *reinterpret_cast<void***>(pPlayer_2);
        reinterpret_cast<void(*)(void*, uint32_t)>(vtbl[0x84])(pPlayer_2, 0);
    }

    void** vtbl2 = *reinterpret_cast<void***>(self);
    void* rbx = reinterpret_cast<void*(*)(void*, uint8_t)>(vtbl2[0x8b])(self, 1);
    if (rbx != nullptr) {
        void** vtbl3 = *reinterpret_cast<void***>(rbx);
        void* rax = reinterpret_cast<void*(*)(void*)>(vtbl3[4])(rbx);
        if (rax != nullptr) {
            void* rcx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rax) + 0x28);
            if (rcx != nullptr) {
                void** vtbl4 = *reinterpret_cast<void***>(rcx);
                reinterpret_cast<void(*)(void*, void*)>(vtbl4[0x3d])(rcx, rbx);
            }
        }
    }

    void* rax2 = BSTSingletonImplicit_MemoryLevelManager_QInstance();
    uint8_t flags[8];
    MemoryLevelManager_BeginMemoryFree(rax2, flags, 0, 1);
    TES_ClearAllCells(tes_2, 0, 1);
    MemoryLevelManager_FreeReleasedObjects(rax2);
    MemoryLevelManager_EndMemoryFree(rax2, flags);
}
}   // namespace ns_PlayerCharacter_ClearCellsIfTargetNotLoaded

// @f4 0x140e9e490  game/ai/PlayerCharacter.cpp:3845
extern void* BSTSingletonSDMBase_pinstanceS_VATS;
void PlayerCharacter_UpdateDialogueRotation(void*);
void PlayerCharacter_TryDialogueCamera(void*, int, int);
void VATS_Update(void*);

void PlayerCharacter_UpdateHeadingAndLooking(void* apArg1)
{
    VATS_Update(BSTSingletonSDMBase_pinstanceS_VATS);
    PlayerCharacter_TryDialogueCamera(apArg1, 0, 0);
    PlayerCharacter_UpdateDialogueRotation(apArg1);
}

// @f4 0x140e9e4d0  game/ai/PlayerCharacter.cpp:4059
namespace ns_PlayerCharacter_UpdateCamera {
// src: Reasoned layout for subobjects outside the fields used here.
#pragma pack(push, 1)
template <size_t Size>
struct UnmappedLayout {
    UnmappedLayout<Size / 2> first;
    UnmappedLayout<Size - Size / 2> second;
};

template <>
struct UnmappedLayout<1> {
    unsigned char opaque;
};
#pragma pack(pop)


struct NiMatrix3 {
    float entry[3][4];

    NiPoint3 GetRow(unsigned int row) const
    {
        return NiPoint3(entry[row][0], entry[row][1], entry[row][2]);
    }
};

class NiCamera {
public:
    UnmappedLayout<0x70> objectAndLocalTransform;
    NiMatrix3 worldRotate;
};

class SceneGraph {
public:
    UnmappedLayout<0x140> sceneRoot;
    NiCamera* camera;
};

class BGSCameraShot {
public:
    bool IsInitialized() const;
};

class VATS {
public:
    BGSCameraShot* GetCurrentCamera() const;
};

class PlayerCamera {
public:
    bool IsInVATSState() const;
    void UpdateCamera();
    bool GetCameraPosition(NiPoint3& position, bool includeOffset);
};

class BSAudioManager {
public:
    void PositionListener(const NiPoint3& position);
    void OrientListener(const NiPoint3& forward, const NiPoint3& up);
};

BSAudioManager* BSAudioManager_QInstance();
extern VATS* BSTSingletonSDMBase_pinstanceS_VATS;
extern PlayerCamera* BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern SceneGraph* Main_spWorldRoot;
extern float appTimer_fDelta;

class PlayerRegionState {
public:
    UnmappedLayout<0x58> regionData;
    float accurateOcclusionThreshold;  // src: Reasoned from the threshold setter.
};

extern PlayerRegionState* BSTSingletonSDMBase_pinstanceS_PlayerRegionState;

class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

// src: PC_PDB_2019 allocation declarations.
class MemoryManager {
protected:
    static void UpdateInitState(char* buffer, unsigned int* fence) throw();

public:
    void Deallocate(void* block, bool aligned) throw();

    static MemoryManager& GetSingleton() throw()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Instance_cbuffer;
    }
};

// src: PC_PDB_2019 visibility declarations.
namespace BSPrecomputedVisibility {
class CellVisibilityData {
public:
    long refCount;

    ~CellVisibilityData() throw();
    bool CheckPointInTome(const NiPoint3& position) const throw();

    void DecRef() throw()
    {
        if (_InterlockedDecrement(&refCount) == 0)
        {
            this->~CellVisibilityData();
            MemoryManager::GetSingleton().Deallocate(this, false);
        }
    }
};

class MultiCellVisibilityData {
public:
    void Update(bool force);
    void TrySwapTomes();
    bool IsCellVisibilityActive(unsigned int cellID) const;
};
}

void BSPrecomputedVisibility_SetAccurateOcclusionThreshold(float threshold);
extern BSPrecomputedVisibility::MultiCellVisibilityData* BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData;

// src: PC_PDB_2019 GetPrecomputedVisibilityData parameter.
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : ptr(0) {}
    ~BSTSmartPointer() throw()
    {
        if (ptr)
            ptr->DecRef();
    }
    operator bool() const { return ptr != 0; }
    T* operator->() const { return ptr; }

private:
    T* ptr;
};

class TESObjectCELL;

class TESWorldSpace {
public:
    TESObjectCELL* GetCellFromWorldCoord(const NiPoint3& position) const;
};

// src: Modding community cell layout and PC_PDB_2019 visibility declaration.
class TESObjectCELL {
public:
    enum { kInterior = 1 };

    UnmappedLayout<0x14> formHeader;
    unsigned int formID;
    UnmappedLayout<0x28> formData;
    unsigned short cellFlags;
    UnmappedLayout<0x86> cellData;
    TESWorldSpace* worldSpace;
    UnmappedLayout<0x1c> exteriorData;
    unsigned short visibilityDataCount;  // src: Reasoned from the visibility data guard.

    void GetPrecomputedVisibilityData(BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData>& result) throw();
};


// src: PC_PDB_2019 GetMount parameter.
template <class T>
class NiPointer {
public:
    NiPointer() : ptr(0) {}
    ~NiPointer() throw()
    {
        if (ptr)
            ptr->DecRefCount();
    }

private:
    T* ptr;
};

// src: Modding community reference layout and PC_PDB_2019 GetMount declaration.
class TESObjectREFR {
public:
    UnmappedLayout<0x20> form;
    BSHandleRefObject handleRefObject;
    UnmappedLayout<0x88> referenceData;
    TESObjectCELL* parentCell;

    void DecRefCount() throw() { handleRefObject.DecRefCount(); }
};

class Actor : public TESObjectREFR {
public:
    bool GetMount(NiPointer<Actor>& mount) const throw();
};

class PlayerCharacter : public Actor {
public:
    enum { kDisablePrecomputedVisibility = 0x10 };  // src: Reasoned from the visibility data guard.

    UnmappedLayout<0xba4 - 0xc0> actorAndPlayerData;
    float fPivotToFaceCamera;  // src: PC_PDB_2019 PlayerCharacter layout.
    UnmappedLayout<0xe00 - 0xba8> playerData;
    unsigned char playerFlags;  // src: Reasoned from the visibility data guard.

    void UpdateCamera();
};

// src: PC_PDB_2019 preculling declarations.
namespace BSPreCulledObjects {
bool QEnabled();
void SetTempDisabled(bool disabled, bool immediate);
}

bool BSPreCulledObjects_QWantEnabled();

// src: PC_PDB_2019 0x140e9e4d0
void PlayerCharacter::UpdateCamera()
{
    if (BSTSingletonSDMBase_pinstanceS_PlayerCamera->IsInVATSState())
    {
        BGSCameraShot* shot = BSTSingletonSDMBase_pinstanceS_VATS->GetCurrentCamera();
        if (!shot || !shot->IsInitialized())
            return;
    }

    const float pivotTime = fPivotToFaceCamera - appTimer_fDelta;
    fPivotToFaceCamera = pivotTime > 0.0f ? pivotTime : 0.0f;

    NiCamera* camera = Main_spWorldRoot->camera;
    BSTSingletonSDMBase_pinstanceS_PlayerCamera->UpdateCamera();

    NiPoint3 cameraPos;
    BSTSingletonSDMBase_pinstanceS_PlayerCamera->GetCameraPosition(cameraPos, true);
    BSAudioManager_QInstance()->PositionListener(cameraPos);

    BSAudioManager_QInstance()->OrientListener(camera->worldRotate.GetRow(0), camera->worldRotate.GetRow(1));
    BSPrecomputedVisibility_SetAccurateOcclusionThreshold(BSTSingletonSDMBase_pinstanceS_PlayerRegionState->accurateOcclusionThreshold);

    TESObjectCELL* cell = parentCell;
    if (!cell)
        return;
    if (!(cell->cellFlags & TESObjectCELL::kInterior))
        cell = cell->worldSpace->GetCellFromWorldCoord(cameraPos);
    if (!cell || !BSPreCulledObjects_QWantEnabled())
        return;

    const bool wasEnabled = BSPreCulledObjects::QEnabled();
    bool enabled;
    if (cell->visibilityDataCount && !(playerFlags & kDisablePrecomputedVisibility))
    {
        BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData> spvis;
        cell->GetPrecomputedVisibilityData(spvis);
        if (spvis && spvis->CheckPointInTome(cameraPos))
        {
            NiPointer<Actor> spmount;
            enabled = !GetMount(spmount);
        }
        else
        {
            enabled = false;
        }
    }
    else
    {
        enabled = false;
    }

    if (enabled != wasEnabled)
    {
        if (enabled)
        {
            BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData->Update(false);
            BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData->TrySwapTomes();
            enabled = BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData->IsCellVisibilityActive(cell->formID);
        }
        BSPreCulledObjects::SetTempDisabled(!enabled, true);
    }
}
}   // namespace ns_PlayerCharacter_UpdateCamera

// @f4 0x140e9e910  game/ai/PlayerCharacter.cpp:13837
namespace ns_PlayerCharacter_ModifyMovementData {




class IMovementControllerRegisterInterface {
public:
    virtual ~IMovementControllerRegisterInterface();
    virtual bool RegisterInterface(const BSFixedString&, IMovementInterface*) = 0;
    virtual const IMovementInterface* GetInterfaceConst(const BSFixedString&) const = 0;
    virtual IMovementInterface* GetInterface(const BSFixedString&) = 0;
};

class MovementControllerNPC : public IMovementControllerRegisterInterface {};

class IMovementMotionDrivenControl : public IMovementInterface {
public:
    virtual void SetAnimationDriven() = 0;
    virtual void SetMotionDriven() = 0;
    virtual void ResetMotionDrivenControls() = 0;
    virtual bool IsMotionDriven() const = 0;
    virtual bool IsAnimationRotationDriven() const = 0;
    virtual bool AllowsPitchAdjustment() const = 0;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
    T* operator->() const { return pointer; }

private:
    T* pointer;
};

enum SIT_SLEEP_STATE { kNormal };

class ActorState {
public:
    SIT_SLEEP_STATE GetSitSleepState() const { return dispatch->doGetSitSleepState(this); }

private:
    struct Dispatch {
        const void* precedingEntries[36];
        SIT_SLEEP_STATE (*doGetSitSleepState)(const ActorState*);
    };
    const Dispatch* dispatch;
};

extern "C" const BGSEquipIndex BGSEquipIndex_DEFAULT;
extern "C" const NiPoint2 NiPoint2_ZERO;
extern "C" BSFixedString IMovementMotionDrivenControl_TypeString;

class Actor {
public:
    AimModel* GetAimModel(BGSEquipIndex) const;
    const BSTSmartPointer<MovementControllerNPC>& QMovementControllerNPC() const;

protected:
    virtual void ModifyMovementData(float, NiPoint3&, NiPoint3&);

    char beforeActorState[0x128 - sizeof(void*)];
    ActorState actorState;
    char actorFields[0x490 - 0x130];
};

class PlayerCharacter : public Actor {
public:
    NiPoint3 UpdateMagnetism(const NiPoint3& translation, const NiPoint3& rotation);
    virtual void ModifyMovementData(float, NiPoint3&, NiPoint3&);

private:
    enum { kRestPitchLock = 0x80, kPitchLock = 1, kSecondaryPitchLock = 2 };
    char playerFields[0xdfd - sizeof(Actor)];
    uint8_t restFlags;
    uint8_t movementFlags;
};

// src: PC_PDB_2019 0x140e9e910
void PlayerCharacter::ModifyMovementData(float afDelta, NiPoint3& arMoveDelta, NiPoint3& arAngleDelta)
{
    if ((movementFlags & kPitchLock) || (restFlags & kRestPitchLock) || (movementFlags & kSecondaryPitchLock)) {
        arAngleDelta.x = 0.0f;
    } else {
        if (actorState.GetSitSleepState() == kNormal)
            arAngleDelta += UpdateMagnetism(arMoveDelta, arAngleDelta);

        if (AimModel* model = GetAimModel(BGSEquipIndex_DEFAULT)) {
            NiPoint2 recoil = NiPoint2_ZERO;
            model->ApplyAimAdjust(recoil);
            arAngleDelta.x = recoil.y + arAngleDelta.x;
            arAngleDelta.z = recoil.x + arAngleDelta.z;
        }

        IMovementMotionDrivenControl* control = static_cast<IMovementMotionDrivenControl*>(
            QMovementControllerNPC()->GetInterface(IMovementMotionDrivenControl_TypeString));
        if (control && control->IsAnimationRotationDriven() && !control->AllowsPitchAdjustment())
            arAngleDelta.x = 0.0f;
    }
    Actor::ModifyMovementData(afDelta, arMoveDelta, arAngleDelta);
}
}   // namespace ns_PlayerCharacter_ModifyMovementData

// @f4 0x140e9eb70  game/ai/PlayerCharacter.cpp:12490
namespace ns_PlayerCharacter_SelectPerk {
class PlayerCharacter;
struct BGSPerk {
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
    uint8_t unk1b;
    uint8_t unk1c;
    uint8_t unk1d;
    uint8_t unk1e;
    uint8_t unk1f;
    uint8_t unk20[0x60];
    BGSPerk* pNextPerk;
};

extern uint8_t* pPlayer_2;
extern uint8_t* BSTSingletonSDMBase_pinstanceS_PerkPointIncreaseEvent;
extern uint8_t* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_PerkPointIncreaseEvent;

BGSPerk* TESForm_GetFormByNumericID(int id);
void Actor_AddPerk(void* a, BGSPerk* node, int zero);
void* BSTGlobalEvent_EventSource_PerkPointIncreaseEvent_ctor(void* a, void* b);
void BSTEventSource_PerkPointIncreaseEvent_Notify(void* a, uint8_t* b);

void PlayerCharacter_SelectPerk(PlayerCharacter* self, unsigned int auiPerkID, uint32_t auiRank)
{
    BGSPerk* node = TESForm_GetFormByNumericID(auiPerkID);
    if (!node || node->cFormType != 0x5f)
        return;

    for (uint32_t i = 0; node && i < auiRank; ++i)
        node = node->pNextPerk;

    if (!node)
        return;

    Actor_AddPerk(self, node, 0);

    uint8_t remaining = (uint8_t)(pPlayer_2[0xcf1] - 1);
    ((uint8_t*)self)[0xcf1] = remaining;

    uint8_t* cache = BSTSingletonSDMBase_pinstanceS_PerkPointIncreaseEvent;
    if (!cache) {
        cache = (uint8_t*)BSTGlobalEvent_EventSource_PerkPointIncreaseEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_PerkPointIncreaseEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_PerkPointIncreaseEvent = cache;
    }
    BSTEventSource_PerkPointIncreaseEvent_Notify(cache + 0x10, &remaining);
}
}   // namespace ns_PlayerCharacter_SelectPerk

// @f4 0x140e9ec40  game/ai/PlayerCharacter.cpp:3945
namespace ns_PlayerCharacter_UpdateAlpha {
extern float fMagicPlayerMinimumInvisibility_uValue_str; // the minimum value

void    Actor_UpdateAlpha(void* player);
int32_t AIProcess_GetFadeState(void* state);

// src: RTTI
class AIProcess;
class PlayerCharacter
{
public:
    virtual void Unk000();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk005();
    virtual void Unk006();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void Unk050();
    virtual void Unk051();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void Unk076();
    virtual void Unk077();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void Unk112();
    virtual void Unk113();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void Unk139();
    virtual void Unk140();
    virtual void GetFullyLoaded3D();
    virtual void Is3rdPersonVisible();
    virtual void PopulateGraphProjectsToLoad();
    virtual void GetTESModel();
    virtual void GetVisualsRace();
    virtual void GetPhysicsTransform();
    virtual void GetBoundMin();
    virtual void GetBoundMax();
    virtual void GetBehaviorRootNameOverrides();
    virtual void GetBehaviorRootNameReplacement();
    virtual void GetBehaviorRootData();
    virtual void OnHeadInitialized();
    virtual void InitNonNPCAnimation();
    virtual void CheckAndFixSkinAndBoneOrder();
    virtual void ModifyAnimationUpdateData();
    virtual void ShouldSaveAnimationOnUnloading();
    virtual void ShouldSaveAnimationOnSaving();
    virtual void ShouldPerformRevert();
    virtual void UpdateAnimation();
    virtual void CollectPickNodes();
    virtual void Unk161();
    virtual void Unk162();
    virtual void GetCurrentBiped();
    virtual void SetBiped();
    virtual void AttachWeapon();
    virtual void RemoveWeapon();
    virtual void CreateInventoryList();
    virtual void DestroyInventoryList();
    virtual void SetRunsInLow();
    virtual void SetObjectReference();
    virtual void MoveHavok();
    virtual void GetLinearVelocity();
    virtual void ApplyMovementDelta();
    virtual void SetActionComplete();
    virtual void SetMovementComplete();
    virtual void Disable();
    virtual void ResetInventory();
    virtual void GetCurrent3D();
    virtual void Unk179();
    virtual void Unk180();
    virtual void Unk181();
    virtual void Unk182();
    virtual void OnAddCellPerformQueueReference();
    virtual void DoMoveToHigh();
    virtual void TryMoveToMiddleLow();
    virtual void TryChangeSkyCellActorsProcessLevel();
    virtual void SetDisplayGeometry();
    virtual void TryUpdateActorLastSeenTime();
    virtual void SaveGameTest();
    virtual void GetSaveParentCell();
    virtual void SetParentCell();
    virtual void IsDead();
    virtual void ProcessInWater();
    virtual void ApplyCurrent();
    virtual void GetDecalGroup();
    virtual void InitDefaultWornImpl();
    virtual void HasKeywordHelper();
    virtual void PlayPickUpSound();
    virtual void GetHeading();
    virtual void SetAvoidanceDisabled();
    virtual void DrawWeaponMagicHands();
    virtual void SetPosition();
    virtual void KillDying();
    virtual void Resurrect();
    virtual void PutActorInChairBedQuick();
    virtual void PutActorOnMountQuick();
    virtual void Update();
    virtual void UpdateNoAI();
    virtual void UpdateMotionDrivenState();
    virtual void UpdateCharacterControllerSimulationSettings();
    virtual void PotentiallyFixRagdollState();
    virtual void UpdateNonRenderSafe();
    virtual void ShouldHandleEquipNow();
    virtual void SetCrimeGoldValue();
    virtual void ModCrimeGoldValue();
    virtual void RemoveCrimeGoldValue();
    virtual void GetCrimeGoldValue();
    virtual void GoToPrison();
    virtual void ServePrisonTime();
    virtual void PayFine();
    virtual void GetCurrentEyeLevel();
    virtual void SetInDialoguewithPlayer();
    virtual void GetCannibal();
    virtual void SetCannibal();
    virtual void GetVampireFeed();
    virtual void SetVampireFeed();
    virtual void InitiateVampireFeedPackage();
    virtual void InitiateCannibalPackage();
    virtual void GetEyeHeading();
    virtual void GetEyeAngles();
    virtual void GetEyeVector();
    virtual void SetRefraction();
    virtual void GetAcrobatics();
    virtual void Get3DUpdateFlag();
    virtual void DropObject();
    virtual void PickUpObject();
    virtual void AttachArrow();
    virtual void DetachArrow();
    virtual void ReloadWeapon();
    virtual void UseAmmo();
    virtual void CalculateCachedOwnerIsInCombatantFaction();
    virtual void GetCombatGroup();
    virtual void SetCombatGroup();
    virtual void CheckValidTarget();
    virtual void InitiateDialogue();
    virtual void EndDialogue();
    virtual void SetUpTalkingActivatorActor();
    virtual void InitiateFlee();
    virtual void InitiateGetUpPackage();
    virtual void PutCreatedPackage();
    virtual void  UpdateAlpha();      // slot 251
    virtual void  SetValue(float value); // slot 252
    virtual float GetValue();            // slot 253

    uint8_t unk008[0x2F8];
    AIProcess*   state; // 0x300
};

// Virtual slot 251: refreshes, then (when the state allows) clamps the value to the minimum.
void PlayerCharacter::UpdateAlpha()
{
    Actor_UpdateAlpha(this);
    if (AIProcess_GetFadeState(state) == 0)
    {
        float value = GetValue();
        if (!(value >= fMagicPlayerMinimumInvisibility_uValue_str))
            value = fMagicPlayerMinimumInvisibility_uValue_str;
        SetValue(value);
    }
}
}   // namespace ns_PlayerCharacter_UpdateAlpha

// @f4 0x140e9f180  game/ai/PlayerCharacter.cpp:8139
namespace ns_PlayerCharacter_AddPlayerRemoveItemEvent {
class TESObjectREFR;
struct BGSRemoveFromPlayerEvent {
    uint64_t unk00;
    uint64_t pLocation;
    uint64_t pItemBase;
    uint64_t unk18;
};

struct Actor;
struct Weapon;
struct Projectile;
struct EventSource;
uint32_t TESValueForm_GetFormValue(Actor* actor, void* unused);
void BGSRemoveFromPlayerEvent_ctor(BGSRemoveFromPlayerEvent* event, void* c, void* b, void* weapon, Actor* actor, uint32_t flags, uint32_t id);
EventSource* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
void BGSStoryEventManager_AddEvent(EventSource* source, uint32_t type, BGSRemoveFromPlayerEvent* event);
extern uint32_t BGSRemoveFromPlayerEvent_uiIndex;

struct PlayerCharacter;
void* TESObjectREFR_GetCurrentLocation(PlayerCharacter* source);

struct PlayerCharacter {
    void PlayerCharacter_AddPlayerRemoveItemEvent(Actor* actor, TESObjectREFR* b, TESObjectREFR* c, uint32_t flags);
};

// Builds a hit event for the actor and dispatches it.
void PlayerCharacter::PlayerCharacter_AddPlayerRemoveItemEvent(Actor* pObject, TESObjectREFR* apRef, TESObjectREFR* apOwner, uint32_t aeType) {
    uint32_t id = TESValueForm_GetFormValue(pObject, 0);
    BGSRemoveFromPlayerEvent removeEvent;
    BGSRemoveFromPlayerEvent_ctor(&removeEvent, apOwner, apRef, TESObjectREFR_GetCurrentLocation(this), pObject, aeType, id);
    BGSStoryEventManager_AddEvent(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), BGSRemoveFromPlayerEvent_uiIndex, &removeEvent);
}
}   // namespace ns_PlayerCharacter_AddPlayerRemoveItemEvent

// @f4 0x140e9f370  game/ai/PlayerCharacter.cpp:8176
namespace ns_PlayerCharacter_CheckedAddRelationshipRankChangeEvent {
class Actor;
class PlayerCharacter;
// PlayerCharacter_CheckedAddRelationshipRankChangeEvent: reports a mismatch between the resolved identifiers of two
// arguments; when they match nothing is emitted.
extern void* Actor_GetNPC(void* obj);
extern unsigned int BGSRelationship_GetRelationshipLevel_TESNPC(void* a, void* b);
extern void* BGSRelationshipChangeRankEvent_ctor(void* out, void* a, void* b, int codeA, int codeB);
extern void* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
extern void* BGSStoryEventManager_AddEvent(void* sink, int level, void* msg);
extern void* RelationshipChange_QEventSource();
extern void  BSTEventSource_RelationshipChange_Event_Notify(void* sink, void* info);

extern int BGSRelationship_iNumericValueForRelationShip[];
extern int BGSRelationshipChangeRankEvent_uiIndex;

struct MismatchInfo
{
    void* obj;       // +0x00
    int   expected;  // +0x08
    int   actual;    // +0x0c
};

void PlayerCharacter_CheckedAddRelationshipRankChangeEvent(PlayerCharacter* self, Actor* apActor, unsigned int aiOldLevel)
{
    void* gotA = Actor_GetNPC(apActor);
    void* gotB = Actor_GetNPC(self);
    unsigned int actual = BGSRelationship_GetRelationshipLevel_TESNPC(gotB, gotA);
    if (actual == aiOldLevel)
        return;

    MismatchInfo changerelationshipEvent;
    BGSRelationshipChangeRankEvent_ctor(&changerelationshipEvent, self, apActor, BGSRelationship_iNumericValueForRelationShip[aiOldLevel], BGSRelationship_iNumericValueForRelationShip[actual]);
    void* sink = BSTSingletonImplicit_BGSStoryEventManager_QInstance();
    BGSStoryEventManager_AddEvent(sink, BGSRelationshipChangeRankEvent_uiIndex, &changerelationshipEvent);

    MismatchInfo report;
    report.obj = gotA;
    report.expected = aiOldLevel;
    report.actual = actual;
    BSTEventSource_RelationshipChange_Event_Notify(RelationshipChange_QEventSource(), &report);
}
}   // namespace ns_PlayerCharacter_CheckedAddRelationshipRankChangeEvent

// @f4 0x140e9fd20  game/ai/PlayerCharacter.cpp:5882
namespace ns_PlayerCharacter_Setup3rdPerson3D {
class PlayerCharacter;
extern "C" void PlayerCamera_Init3rdPersonCamera3D(void* a, void* b);
extern "C" void* BSTSingletonSDMBase_pinstanceS_PlayerCamera;

struct Vtbl {
    uint8_t unk00[0x168];
    void* (__fastcall* fn168)(void* self, uint8_t flag);
};

struct NiAVObject {
    Vtbl* vtable;
};

extern "C" void PlayerCharacter_Setup3rdPerson3D(PlayerCharacter* a, NiAVObject* ap3rdPerson3D, bool abCull3rdPerson3D)
{
    if (ap3rdPerson3D == nullptr) {
        return;
    }
    if (abCull3rdPerson3D) {
        ap3rdPerson3D->vtable->fn168(ap3rdPerson3D, 1);
    }
    PlayerCamera_Init3rdPersonCamera3D(BSTSingletonSDMBase_pinstanceS_PlayerCamera, ap3rdPerson3D);
}
}   // namespace ns_PlayerCharacter_Setup3rdPerson3D

// @f4 0x140e9fd60  game/ai/PlayerCharacter.cpp:6806
namespace ns_PlayerCharacter_Generate1stTo3rdBoneMap {

class NiNode;

template <class T>
class NiPointer {
public:
    T* get() const { return pointer; }

private:
    T* pointer;
};

class NiAVObject {
public:
    virtual ~NiAVObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;

    const BSFixedString& GetName() const { return name; }

    uint32_t refCount;
    BSFixedString name;
    unsigned char sceneData[0xe8];
    NiPointer<NiCollisionObject> collisionObject;
    uint64_t flags;
    unsigned char updateData[0x10];
};

template <class T>
class NiTObjectArray {
public:
    virtual ~NiTObjectArray();

    T* data;
    uint16_t capacity;
    uint16_t freeIndex;
    uint16_t size;
    uint16_t growBy;
};

namespace BSContainer {
enum class ForEachResult {
    kStop,
    kContinue
};
}

class NiNode : public NiAVObject {
public:
    template <class Func>
    BSContainer::ForEachResult ForEachChild(const Func& visit) const {
        auto result = BSContainer::ForEachResult::kContinue;
        for (uint32_t index = 0; result == BSContainer::ForEachResult::kContinue && index < children.freeIndex; ++index) {
            NiAVObject* child = children.data[index].get();
            if (child) {
                result = visit(child);
            }
        }
        return result;
    }

    NiTObjectArray<NiPointer<NiAVObject> > children;
    unsigned char nodeData[8];
};

class BSFlattenedBoneTree : public NiNode {
public:
    int GetBoneIndex(const BSFixedString& name) const;

    int boneCount;
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    template <class A, class B>
    void emplace_back(const A& first, const B& second) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        const uint32_t index = AddUninitialized(allocator, capacity, sizeof(T));
        new (static_cast<T*>(data) + index) T(first, second);
    }
};

class PlayerCharacter {
public:
    void Generate1stTo3rdBoneMap(NiAVObject* object, BSFlattenedBoneTree* firstPersonTree, BSFlattenedBoneTree* thirdPersonTree,
        NiAVObject* excludedObject);

private:
    struct BoneMapEntry {
        BoneMapEntry(const int& first, const int& third) : firstPersonIndex(first), thirdPersonIndex(third) {}

        int firstPersonIndex;
        int thirdPersonIndex;
    };

    unsigned char playerData[0xdc8];
    BSTArray<BoneMapEntry> firstToThirdBoneMap;
};

// src: PC_PDB_2019 (symbol name)
void PlayerCharacter::Generate1stTo3rdBoneMap(NiAVObject* ap3rdAV, BSFlattenedBoneTree* ap1stBoneTree,
    BSFlattenedBoneTree* ap3rdBoneTree, NiAVObject* apNeckAV) {
    if (ap3rdAV->collisionObject.get() && ap3rdAV != apNeckAV) {
        const int thirdPersonIndex = ap3rdBoneTree->GetBoneIndex(ap3rdAV->GetName());
        const int firstPersonIndex = ap1stBoneTree->GetBoneIndex(ap3rdAV->GetName());
        if (thirdPersonIndex >= 0 && thirdPersonIndex < ap3rdBoneTree->boneCount &&
            firstPersonIndex >= 0 && firstPersonIndex < ap1stBoneTree->boneCount) {
            firstToThirdBoneMap.emplace_back(firstPersonIndex, thirdPersonIndex);
        }
    }

    if (NiNode* node = ap3rdAV->IsNode()) {
        node->ForEachChild([&](NiAVObject* child) -> BSContainer::ForEachResult {
            Generate1stTo3rdBoneMap(child, ap1stBoneTree, ap3rdBoneTree, apNeckAV);
            return BSContainer::ForEachResult::kContinue;
        });
    }
}
}   // namespace ns_PlayerCharacter_Generate1stTo3rdBoneMap

// @f4 0x140e9fe90  game/ai/PlayerCharacter.cpp:6884
namespace ns_PlayerCharacter_Get3D {
class NiAVObject;
struct PlayerCharacter;

// src: reasoned name — the object's virtual table.
struct PlayerVtbl
{
    void* pad[0x8e];
    bool (*fn)(PlayerCharacter*);
};

// src: RTTI (PlayerCharacter)
class NiNode;
struct PlayerCharacter
{
    PlayerVtbl* m_vtable;                // 0x00
    uint8_t pad[0xb78 - 0x08];
    NiNode* sp1stPerson3D_m_pObject;                         // 0xb78
};

// src: reasoned name — resolves an actor's current 3D data.
extern "C" void* TESObjectREFR_Get3D(void* self) throw();

void* PlayerCharacter_Get3D(PlayerCharacter* self)
{
    if (!self->m_vtable->fn(self))
    {
        if (self->sp1stPerson3D_m_pObject != NULL)
            return self->sp1stPerson3D_m_pObject;
    }
    return TESObjectREFR_Get3D(self);
}
}   // namespace ns_PlayerCharacter_Get3D

// @f4 0x140e9fed0  game/ai/PlayerCharacter.cpp:6904
namespace ns_PlayerCharacter_GetCurrent3D {
class NiAVObject;
// The part of the object's virtual table this routine reaches.  src: reasoned name
struct SelfVtbl
{
    char pad000[0x470];
    bool (*m_pfn470)(void* aSelf);  // 0x470
};

// The object.  src: reasoned name
class NiNode;
struct PlayerCharacter
{
    SelfVtbl* m_pVtbl;  // 0x00
    char pad008[0xb70];
    NiNode* sp1stPerson3D;       // 0xb78
};

// Returns the current input target.  src: reasoned name
extern "C" void* TESObjectREFR_Get3D(void* aSelf);

// Returns the current target when the object is ready, otherwise the stored one.
// src: reasoned name
void* PlayerCharacter_GetCurrent3D(PlayerCharacter* self)
{
    if (!self->m_pVtbl->m_pfn470(self))
        return self->sp1stPerson3D;

    return TESObjectREFR_Get3D(self);
}
}   // namespace ns_PlayerCharacter_GetCurrent3D

// @f4 0x140e9ff10  game/ai/PlayerCharacter.cpp:6895
// Reasoned: the cached object at 0xb78, or the computed one.
struct PlayerCharacter_Get3D_bool_Object
{
    void* TESObjectREFR_Get3D();
    void* PlayerCharacter_Get3D_bool(bool cached);

    uint8_t unk000[0xb78];
    void*   cache; // 0xb78
};

void* PlayerCharacter_Get3D_bool_Object::PlayerCharacter_Get3D_bool(bool cached)
{
    if (cached)
        return cache;
    return TESObjectREFR_Get3D();
}

// @f4 0x140e9ff30  game/ai/PlayerCharacter.cpp:5898
namespace ns_PlayerCharacter_Set3D {
// src: PC_PDB_2019 0x140e9ff30
// PlayerCharacter::Set3D

extern int32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* manager, int32_t* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool alignedPool);

inline void DeallocateFromHeap(void* apMemory)
{
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apMemory, false);
}

class NiNode;

class NiTimeController;
class NiExtraDataContainer;
class NiAVObject
{
public:
	virtual ~NiAVObject();
	virtual void DeleteThis();
	virtual void GetRTTI();
	virtual void Unk003();
	virtual void Unk004();
	virtual void IsSwitchNode();
	virtual NiAVObject* GetAsFadeNode();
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
	virtual void UpdateControllers();
	virtual void PerformOp();
	virtual void AttachProperty();
	virtual void SetMaterialNeedsUpdate();
	virtual void SetDefaultMaterialNeedsUpdateFlag();
	virtual void SetAppCulled();
	virtual void GetObjectByName();
	virtual void SetSelectiveUpdateFlags();
	virtual void UpdateDownwardPass();
	virtual void UpdateSelectedDownwardPass();
	virtual void UpdateRigidDownwardPass();
	virtual void UpdateWorldBound();
	virtual void UpdateWorldData();
	virtual void UpdateTransformAndBounds();
	virtual void UpdateTransforms();
	virtual void PreAttachUpdate();
	virtual void PostAttachUpdate();
	virtual void OnVisible();
	virtual void AttachChild();
	virtual void InsertChildAt();
	virtual void Unk03C();
	virtual void DetachChildFromScene(NiAVObject* apChild);

	bool IsFadeNodeFlagSet() const { return ((m_uFlags >> 14) & 1) != 0; }

	volatile long m_uiRefCount;
	void* m_name;
	NiTimeController* m_controllers;
	NiExtraDataContainer* m_extra;
	NiNode* m_pkParent;
	uint8_t m_localTransform[0xd8];
	uint64_t m_uFlags;
};

class NiNode : public NiAVObject
{
public:
	void ClearPlayerAudioOverrides(NiAVObject* apThirdPerson3D);
	void SetupPlayerAudioOverrides(NiAVObject* apThirdPerson3D, const void* apPosition);
};

class BipedAnim
{
public:
	~BipedAnim();

	uint32_t DecRef()
	{
		uint32_t uiCount = _InterlockedDecrement(&uiRefCount);
		if (uiCount == 0)
		{
			this->~BipedAnim();
			DeallocateFromHeap(this);
		}
		return uiCount;
	}

	volatile long uiRefCount;
};

template <class T>
class BSTSmartPointer
{
public:
	void Release()
	{
		if (pObject)
		{
			T* pOld = pObject;
			pObject = 0;
			pOld->DecRef();
		}
	}

	T* pObject;
};

template <class T>
class NiPointer
{
public:
	NiPointer& operator=(T* apObject)
	{
		if (m_pObject != apObject)
		{
			T* pOld = m_pObject;
			m_pObject = apObject;
			if (pOld && _InterlockedDecrement(&pOld->m_uiRefCount) == 0)
				pOld->DeleteThis();
		}
		return *this;
	}

	operator T*() const { return m_pObject; }
	T* operator->() const { return m_pObject; }

	T* m_pObject;
};

struct Main
{
	uint8_t unk00[0x100d];
	bool bQuitGame;
};

struct MiscSettings
{
	uint8_t unk00[0x360];
	uint32_t uiFlags;
};

class TESObjectCELL
{
public:
	uint8_t unk00[0x44];
	uint8_t cCellState;
};

namespace BSPrecomputedVisibility {
class MultiCellVisibilityData
{
public:
	void UnregisterDynamicObject(NiAVObject* apObject);
};
}

class PlayerCamera
{
public:
	void Clear1stPersonCamera3D();
};

class TaskQueueInterface
{
public:
	void QueueNodeDetach(NiAVObject* __restrict apNode);
};

void UpdateManagedByteProperty(void* apOwner, unsigned char aucValue);
void ShadowSceneNode_RemoveObject(void* apScene, NiAVObject* apObject, bool abFirst, bool abSecond);

extern Main* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern void* BSShaderManager_St;
extern BSPrecomputedVisibility::MultiCellVisibilityData* BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData;
extern PlayerCamera* BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern MiscSettings* pSaveLoadGame;
extern TaskQueueInterface* TaskQueueInterface_pInstance;

class TESObjectREFR
{
public:
	virtual ~TESObjectREFR();
	virtual void GetFormComponentType();
	virtual void InitializeDataComponent();
	virtual void ClearDataComponent();
	virtual void InitComponent();
	virtual void Unk005();
	virtual void Unk006();
	virtual void InitializeData();
	virtual void ClearData();
	virtual void Load();
	virtual void LoadPartial();
	virtual void LoadEdit();
	virtual void CreateDuplicateForm();
	virtual void AddChange();
	virtual void RemoveChange();
	virtual void FindInFileFast();
	virtual void CheckSaveGame();
	virtual void SaveGame();
	virtual void LoadGame();
	virtual void InitLoadGame();
	virtual void FinishLoadGame();
	virtual void Revert();
	virtual void InitItemImpl();
	virtual void GetRevertFile();
	virtual void GetDescriptionOwnerFile();
	virtual void GetSavedFormType();
	virtual void GetFormDetailedString();
	virtual void GetKnown();
	virtual void GetRandomAnim();
	virtual void GetPlayable();
	virtual void IsHeadingMarker();
	virtual void IsHeadtrackMarker();
	virtual void GetDangerous();
	virtual void QHasCurrents();
	virtual void GetObstacle();
	virtual void QIsLODLandObject();
	virtual void GetOnLocalMap();
	virtual void GetMustUpdate();
	virtual void SetOnLocalMap();
	virtual void GetIgnoredBySandbox();
	virtual void SetDelete();
	virtual void SetAltered();
	virtual void SaveObjectBound();
	virtual void LoadObjectBound();
	virtual void SavePreviewTransform();
	virtual void LoadPreviewTransform();
	virtual void IsBoundObject();
	virtual void IsObject();
	virtual void IsMagicItem();
	virtual void IsWater();
	virtual void Unk032();
	virtual void Unk033();
	virtual void GetRefCount();
	virtual void GetTextForParsedSubTag();
	virtual void Copy();
	virtual void BelongsInGroup();
	virtual void CreateGroupData();
	virtual void GetFormEditorIDLength();
	virtual void GetFormEditorID();
	virtual void SetFormEditorID();
	virtual void IsParentForm();
	virtual void IsParentFormTree();
	virtual void IsFormTypeChild();
	virtual void LoopingActivate();
	virtual void Activate();
	virtual void SetFormID();
	virtual void GetObjectTypeName();
	virtual void QAvailableInGame();
	virtual void GetObjectTemplate();
	virtual void GetPreviewTransform();
	virtual void GetSoundTagComponent();
	virtual void GetFilledSlots();
	virtual void GetFilledSlotsImpl();
	virtual void GetDesirability();
	virtual void Predestroy();
	virtual void PreModelLoaderQueueing();
	virtual void Unk04C();
	virtual void Unk04D();
	virtual void IsTalking();
	virtual void ForceEditorLocation();
	virtual void Update3DPosition();
	virtual void UpdateSoundCallBack();
	virtual void SetDialoguewithPlayer();
	virtual void AddDynamicIdleCRC();
	virtual void GetPreviousDynamicIdleCRCS();
	virtual void GetFullLODRef();
	virtual void SetFullLODRef();
	virtual void GetSequencer();
	virtual void QCanUpdateSync();
	virtual void GetAllowPromoteToPersistent();
	virtual void DoesFloat();
	virtual void CheckForCurrentAliasPackage();
	virtual void GetCurrentScene();
	virtual void SetCurrentScene();
	virtual void UpdateInDialogue();
	virtual void GetExclusiveBranch();
	virtual void SetExclusiveBranch();
	virtual void StopCurrentDialogue();
	virtual void FadeCurrentDialogue();
	virtual void PauseCurrentDialogue();
	virtual void ResumeCurrentDialogue();
	virtual void SetActorCause();
	virtual void GetActorCause();
	virtual void GetActorWidthOrRefDiameter();
	virtual void GetActorHeightOrRefBound();
	virtual void GetStartingAngle();
	virtual void GetStartingLocation();
	virtual void SetStartingPosition();
	virtual void UpdateRefLight();
	virtual void RemoveItem();
	virtual void AddWornOutfitImpl();
	virtual void AddWornItem();
	virtual void Unk070();
	virtual void Unk071();
	virtual void SetEquipStateLocked();
	virtual void SendContainerChangedEvent();
	virtual void UnequipArmorFromSlot();
	virtual void RemoveAllObjectsWorn();
	virtual void PostRemoveWornObject();
	virtual void Set3DUpdateFlag();
	virtual void ClearAll3DUpdateFlags();
	virtual void AdjustItemWeight();
	virtual void AddObjecttoContainer();
	virtual void GetLookingAtLocation();
	virtual void GetMagicCaster();
	virtual void GetMagicTarget();
	virtual void IsChild();
	virtual void GetTemplateActorBase();
	virtual void SetTemplateActorBase();
	virtual void GetFaceNodeSkinned();
	virtual void GetFaceNode();
	virtual void ClampToGround();
	virtual void DetachHavok();
	virtual void InitHavok();
	virtual void Load3D();
	virtual void Release3DRelatedData();
	virtual void Set3D();
	virtual void ShouldBackgroundClone();
	virtual NiAVObject* Get3D(bool abFirstPerson) const;
	virtual NiAVObject* Get3D() const;

	uint8_t unk08[0xb0];
	TESObjectCELL* parentCell;
	uint8_t unkC0[0x10];
	float position[3];
};

class Actor : public TESObjectREFR
{
public:
	virtual void Set3D(NiAVObject* apObject, bool abQueue3DTasks);
};

struct CellArray
{
	void Clear()
	{
		if (kAllocator.data)
		{
			kAllocator.Deallocate();
			kBase.size = 0;
		}
	}

	BSTArrayHeapAllocator kAllocator;
	BSTArrayBase kBase;
};

class PlayerCharacter : public Actor
{
public:
	virtual void Set3D(NiAVObject* apObject, bool abQueue3DTasks);

	uint8_t unkE0[0x348];
	BSTSmartPointer<BipedAnim> spBiped;
	uint8_t unk430[0x740];
	BSTSmartPointer<BipedAnim> sp1stPersonBipedAnim;
	NiPointer<NiNode> sp1stPerson3D;
	NiAVObject* p1stPersonTorso;
	NiAVObject* p1stPersonEye;
	uint8_t unkB90[0x238];
	CellArray kCells;
};

void PlayerCharacter::Set3D(NiAVObject* apObject, bool abQueue3DTasks)
{
	if (!apObject)
	{
		if (!BSTSingletonSDMBase_pinstanceS_TESDataHandler->bQuitGame)
		{
			if (sp1stPerson3D)
				ShadowSceneNode_RemoveObject(BSShaderManager_St, sp1stPerson3D->IsFadeNodeFlagSet() ? sp1stPerson3D->GetAsFadeNode() : 0, true, true);
			if (Get3D(false))
			{
				NiAVObject* p3D = Get3D(false);
				ShadowSceneNode_RemoveObject(BSShaderManager_St, p3D->IsFadeNodeFlagSet() ? p3D->GetAsFadeNode() : 0, true, true);
			}
		}

		sp1stPersonBipedAnim.Release();
		spBiped.Release();

		if (Get3D(true))
		{
			BSPrecomputedVisibility::MultiCellVisibilityData* pVisibility = BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData;
			pVisibility->UnregisterDynamicObject(Get3D(true));
		}
		if (Get3D(false))
		{
			BSPrecomputedVisibility::MultiCellVisibilityData* pVisibility = BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData;
			pVisibility->UnregisterDynamicObject(Get3D(false));
		}

		sp1stPerson3D->ClearPlayerAudioOverrides(TESObjectREFR::Get3D());
	}

	Actor::Set3D(apObject, abQueue3DTasks);

	if (!apObject)
	{
		BSTSingletonSDMBase_pinstanceS_PlayerCamera->Clear1stPersonCamera3D();
		if (!(static_cast<uint8_t>(pSaveLoadGame->uiFlags >> 1) & 1))
			UpdateManagedByteProperty(BSTSingletonSDMBase_pinstanceS_PlayerCamera, 0);

		if (sp1stPerson3D)
		{
			if (sp1stPerson3D->m_pkParent)
			{
				if (parentCell && parentCell->cCellState == 8 && abQueue3DTasks)
					TaskQueueInterface_pInstance->QueueNodeDetach(sp1stPerson3D);
				else
					sp1stPerson3D->m_pkParent->DetachChildFromScene(sp1stPerson3D);
			}
			sp1stPerson3D = 0;
			p1stPersonTorso = 0;
			p1stPersonEye = 0;
		}

		kCells.Clear();
	}
	else
	{
		sp1stPerson3D->SetupPlayerAudioOverrides(TESObjectREFR::Get3D(), position);
	}
}
}   // namespace ns_PlayerCharacter_Set3D

// @f4 0x140ea0630  game/ai/PlayerCharacter.cpp:6618
struct Inner_140ea0630;
void AIProcess_Update3dModel(Inner_140ea0630* inner, void* owner, bool flag);

struct Owner_140ea0630 {
    char pad[0x300];
    Inner_140ea0630* inner;
};

void PlayerCharacter_UpdatePlayer3d(Owner_140ea0630* self) {
    AIProcess_Update3dModel(self->inner, self, true);
}

// @f4 0x140ea0650  game/ai/PlayerCharacter.cpp:10291
// addr: 0x140ea0650
// src: PC_PDB_2019 0x140ea0650
// src: public symbol name, PC_PDB_2019 0x140ea0650

class NiAVObject_140ea0650;

class ExtraDataList_140ea0650
{
public:
    // ExtraDataList::SetRefractionPropertyExtra
    void ExtraDataList_SetRefractionPropertyExtra(bool abEnable, float afPower);
};

class AIProcess_140ea0650
{
public:
    // AIProcess::GetScriptRefractionPower
    float AIProcess_GetScriptRefractionPower() const;
};

class PipboyManager_140ea0650
{
public:
    // PipboyManager::QPipboyActive
    bool PipboyManager_QPipboyActive() const;
    // PipboyManager::RefreshPipboyRenderSurface
    void PipboyManager_RefreshPipboyRenderSurface();
};

// BSLightingShaderProperty::SetRefractionRecurse
void BSLightingShaderProperty_SetRefractionRecurse(NiAVObject_140ea0650* apObject, bool abEnable, float afPower, bool abFirst);

extern PipboyManager_140ea0650* BSTSingletonSDMBase_pinstanceS_PipboyManager;

// PlayerCharacter
class PlayerCharacter_140ea0650
{
public:
    virtual void v000();
    virtual void v001();
    virtual void v002();
    virtual void v003();
    virtual void v004();
    virtual void v005();
    virtual void v006();
    virtual void v007();
    virtual void v008();
    virtual void v009();
    virtual void v010();
    virtual void v011();
    virtual void v012();
    virtual void v013();
    virtual void v014();
    virtual void v015();
    virtual void v016();
    virtual void v017();
    virtual void v018();
    virtual void v019();
    virtual void v020();
    virtual void v021();
    virtual void v022();
    virtual void v023();
    virtual void v024();
    virtual void v025();
    virtual void v026();
    virtual void v027();
    virtual void v028();
    virtual void v029();
    virtual void v030();
    virtual void v031();
    virtual void v032();
    virtual void v033();
    virtual void v034();
    virtual void v035();
    virtual void v036();
    virtual void v037();
    virtual void v038();
    virtual void v039();
    virtual void v040();
    virtual void v041();
    virtual void v042();
    virtual void v043();
    virtual void v044();
    virtual void v045();
    virtual void v046();
    virtual void v047();
    virtual void v048();
    virtual void v049();
    virtual void v050();
    virtual void v051();
    virtual void v052();
    virtual void v053();
    virtual void v054();
    virtual void v055();
    virtual void v056();
    virtual void v057();
    virtual void v058();
    virtual void v059();
    virtual void v060();
    virtual void v061();
    virtual void v062();
    virtual void v063();
    virtual void v064();
    virtual void v065();
    virtual void v066();
    virtual void v067();
    virtual void v068();
    virtual void v069();
    virtual void v070();
    virtual void v071();
    virtual void v072();
    virtual void v073();
    virtual void v074();
    virtual void v075();
    virtual void v076();
    virtual void v077();
    virtual void v078();
    virtual void v079();
    virtual void v080();
    virtual void v081();
    virtual void v082();
    virtual void v083();
    virtual void v084();
    virtual void v085();
    virtual void v086();
    virtual void v087();
    virtual void v088();
    virtual void v089();
    virtual void v090();
    virtual void v091();
    virtual void v092();
    virtual void v093();
    virtual void v094();
    virtual void v095();
    virtual void v096();
    virtual void v097();
    virtual void v098();
    virtual void v099();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual void v125();
    virtual void v126();
    virtual void v127();
    virtual void v128();
    virtual void v129();
    virtual void v130();
    virtual void v131();
    virtual void v132();
    virtual void v133();
    virtual void v134();
    virtual void v135();
    virtual void v136();
    virtual void v137();
    virtual void v138();
    // Get3D
    virtual NiAVObject_140ea0650* v139(bool abFirstPerson) const;

    char pad_0008[0xF8];
    ExtraDataList_140ea0650* extraList;      // 0x100
    char pad_0108[0x1F8];
    AIProcess_140ea0650* currentProcess;     // 0x300

    // PlayerCharacter::SetRefraction
    void PlayerCharacter_SetRefraction(bool abEnable, float afRefractionPower);
};

void PlayerCharacter_140ea0650::PlayerCharacter_SetRefraction(bool abEnable, float afRefractionPower)
{
    float fPower = afRefractionPower;
    if (abEnable && !(afRefractionPower > 0.0f) && currentProcess)
        fPower = currentProcess->AIProcess_GetScriptRefractionPower();
    bool bEnable = abEnable;
    if (abEnable && !(fPower > 0.0f))
        bEnable = false;
    BSLightingShaderProperty_SetRefractionRecurse(v139(true), bEnable, fPower, true);
    BSLightingShaderProperty_SetRefractionRecurse(v139(false), bEnable, fPower, true);
    extraList->ExtraDataList_SetRefractionPropertyExtra(bEnable, afRefractionPower);
    if (BSTSingletonSDMBase_pinstanceS_PipboyManager->PipboyManager_QPipboyActive())
        BSTSingletonSDMBase_pinstanceS_PipboyManager->PipboyManager_RefreshPipboyRenderSurface();
}

// @f4 0x140ea0b10  game/ai/PlayerCharacter.cpp:4029
namespace ns_PlayerCharacter_SetLastKnownGoodPosition {
// src: PC_PDB_2019 0x140ea0b10

class TESForm {
public:
};

class TESWorldSpace : public TESForm {
public:
};

class TESObjectCELL : public TESForm {
public:
    char pad_00[0x40];
    unsigned char cCellFlags;
    char pad_41[0xc8 - 0x41];
    TESWorldSpace* pWorldSpace;      // +0xc8

    bool IsInteriorCell() const throw() { return (cCellFlags & 1) != 0; }
    TESWorldSpace* GetWorldSpace() const throw() { return IsInteriorCell() ? 0 : pWorldSpace; }
};

struct __declspec(align(16)) NiPoint3A {
    union {
        struct { float x, y, z; };
        __m128 m;
    };
    NiPoint3A& operator=(const NiPoint3A& o) throw() { m = o.m; return *this; }
};

struct BSHandleRefObject {
    virtual ~BSHandleRefObject() throw();
    virtual void DeleteThis() throw();
    volatile long m_refCount;

    void IncRef() throw() { _InterlockedIncrement(&m_refCount); }
    void DecRef() throw() {
        if (((_InterlockedExchangeAdd(&m_refCount, -1) - 1) & 0x3ff) == 0)
            DeleteThis();
    }
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
    NiPointer() throw() : m_pObject(0) {}
    ~NiPointer() throw() {
        if (m_pObject)
            m_pObject->DecRef();
    }
    NiPointer& operator=(T* pNew) throw() {
        if (m_pObject != pNew) {
            T* pOld = m_pObject;
            if (pNew)
                pNew->IncRef();
            m_pObject = pNew;
            if (pOld)
                pOld->DecRef();
        }
        return *this;
    }
    T* operator->() const throw() { return m_pObject; }
    operator T*() const throw() { return m_pObject; }
};

class Actor {
public:
    char pad_00[0x20];
    BSHandleRefObject m_refObj;      // +0x20
    char pad_30[0xb8 - 0x30];
    TESObjectCELL* pParentCell;      // +0xb8
    char pad_c0[0xd0 - 0xc0];
    NiPoint3A kLocation;             // +0xd0

    void IncRef() throw() { m_refObj.IncRef(); }
    void DecRef() throw() { m_refObj.DecRef(); }
    bool GetMount(NiPointer<Actor>& apMount) const throw();
};

class PlayerCharacter : public Actor {
public:
    char pad_e0[0x700 - 0xe0];
    NiPoint3A LastKnownGoodPosition; // +0x700
    char pad_710[0xc20 - 0x710];
    TESForm* pLastKnownGoodLocation; // +0xc20
    char pad_c28[3600 - 0xc28];

    void SetLastKnownGoodPosition();
};

// src: PC_PDB_2019 0x140ea0b10
void PlayerCharacter::SetLastKnownGoodPosition()
{
    NiPointer<Actor> spactorToMove;
    if (!GetMount(spactorToMove))
        spactorToMove = this;

    LastKnownGoodPosition = spactorToMove->kLocation;

    if (spactorToMove->pParentCell && spactorToMove->pParentCell->GetWorldSpace())
        pLastKnownGoodLocation = spactorToMove->pParentCell->GetWorldSpace();
    else
        pLastKnownGoodLocation = spactorToMove->pParentCell;
}
}   // namespace ns_PlayerCharacter_SetLastKnownGoodPosition

// @f4 0x140ea0c00  game/ai/PlayerCharacter.cpp:6850
namespace ns_PlayerCharacter_GetBiped {
// The player's biped: the first-person one when the player is not visible in third person and has one, otherwise the
// actor's own.
// Written from the game's code with CommonLibF4's names.


// Private stand-ins until include/ has the types.

// src: RTTI (BipedAnim)
class BipedAnim;

// src: CommonLibF4 BSTSmartPointer.h (one pointer)
template <class T>
class BSTSmartPointer
{
public:
    T* get() const { return _ptr; }

    T* _ptr;
};

// src: RTTI (TESObjectREFR); slots 00-8D named by their offset, Is3rdPersonVisible (8E) after CommonLibF4 TESObjectREFRs.h
class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void unknown028();
    virtual void unknown030();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void unknown190();
    virtual void unknown198();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void unknown260();
    virtual void unknown268();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void unknown380();
    virtual void unknown388();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void unknown458();
    virtual void unknown460();
    virtual void GetFullyLoaded3D();
    virtual bool Is3rdPersonVisible() const;
};

// src: RTTI (Actor; TESObjectREFR first)
class Actor : public TESObjectREFR
{
public:
    const BSTSmartPointer<BipedAnim>& Actor_GetBiped() const;   // Actor::GetBiped() (src: CommonLibF4 TESObjectREFRs.h, slot A2)
};

// src: RTTI (PlayerCharacter; Actor first), firstPersonBipedAnim after CommonLibF4 PlayerCharacter.h
class PlayerCharacter : public Actor
{
public:
    const BSTSmartPointer<BipedAnim>& GetBiped() const;   // src: CommonLibF4 TESObjectREFRs.h (TESObjectREFR slot A2; vtable from the f4decomp symbol map)

    unsigned char GetFormComponentType[0xB68];
    BSTSmartPointer<BipedAnim> firstPersonBipedAnim;   // B70
};

const BSTSmartPointer<BipedAnim>& PlayerCharacter::GetBiped() const
{
    if (!Is3rdPersonVisible() && firstPersonBipedAnim.get())
        return firstPersonBipedAnim;
    return Actor_GetBiped();
}
}   // namespace ns_PlayerCharacter_GetBiped

// @f4 0x140ea0c40  game/ai/PlayerCharacter.cpp:6862
extern "C" void PlayerCharacter_GetCurrentBiped(void* self)
{
    uint8_t* obj = reinterpret_cast<uint8_t*>(self);
    void** vtable = *reinterpret_cast<void***>(obj);
    typedef bool (*Func470)(void*);
    bool result = reinterpret_cast<Func470>(vtable[0x470 / 8])(obj);
    typedef void (*Func508)(void*, uint8_t);
    reinterpret_cast<Func508>(vtable[0x508 / 8])(obj, result ? 0 : 1);
}

// @f4 0x140ea0c80  game/ai/PlayerCharacter.cpp:6869
namespace ns_PlayerCharacter_GetBiped_bool {
// The player's biped: the first-person one when asked for it, otherwise the actor's own (Actor's version of the slot without the flag).
// Written from the game's code with CommonLibF4's names.


// Private stand-ins until include/ has the types.

// src: RTTI (BipedAnim)
class BipedAnim;

// src: CommonLibF4 BSTSmartPointer.h (one pointer)
template <class T>
class BSTSmartPointer
{
public:
    T* _ptr;
};

// src: RTTI (Actor)
class Actor
{
public:
    virtual ~Actor();

    const BSTSmartPointer<BipedAnim>& Actor_GetBiped() const;   // Actor::GetBiped() (src: CommonLibF4 TESObjectREFRs.h, slot A2)
};

// src: RTTI (PlayerCharacter; Actor first), firstPersonBipedAnim after CommonLibF4 PlayerCharacter.h
class PlayerCharacter : public Actor
{
public:
    const BSTSmartPointer<BipedAnim>& GetBiped(bool firstPerson) const;   // src: CommonLibF4 TESObjectREFRs.h (TESObjectREFR slot A1; vtable from the f4decomp symbol map)

    unsigned char unknown008[0xB68];
    BSTSmartPointer<BipedAnim> firstPersonBipedAnim;   // B70
};

const BSTSmartPointer<BipedAnim>& PlayerCharacter::GetBiped(bool abFirstPerson) const
{
    if (abFirstPerson)
        return firstPersonBipedAnim;
    return Actor_GetBiped();
}
}   // namespace ns_PlayerCharacter_GetBiped_bool

// @f4 0x140ea0ca0  game/ai/PlayerCharacter.cpp:6878
namespace ns_PlayerCharacter_Is1stPersonBiped {
class BipedAnim;
struct PlayerCharacter
{
    uint8_t unk00[0xb70];
    BipedAnim* sp1stPersonBipedAnim;
};

extern "C" bool PlayerCharacter_Is1stPersonBiped(PlayerCharacter* self, void** aspBiped)
{
    void* val = self->sp1stPersonBipedAnim;
    if (val != nullptr)
    {
        if (val == aspBiped[0])
        {
            return true;
        }
    }

    return false;
}
}   // namespace ns_PlayerCharacter_Is1stPersonBiped

// @f4 0x140ea0cc0  game/ai/PlayerCharacter.cpp:6937
namespace ns_PlayerCharacter_Show1stPerson {
extern void* TaskQueueInterface_pInstance;
void TaskQueueInterface_QueueShow1stPerson(void*);

void PlayerCharacter_Show1stPerson()
{
    TaskQueueInterface_QueueShow1stPerson(TaskQueueInterface_pInstance);
}
}   // namespace ns_PlayerCharacter_Show1stPerson

// @f4 0x140ea0ce0  game/ai/PlayerCharacter.cpp:16650
struct Object_140ea0ce0
{
    void* vtable;
    uint8_t unk08[0xa8 - 0x08];
    float unka8;
    uint8_t unkac[0xd8 - 0xac];
    float unkd8;
};

extern "C" float Actor_GetCurrentEyeLevel(Object_140ea0ce0* actor);
extern "C" Object_140ea0ce0* Main_WorldRootCamera();

struct Vtable_140ea0ce0
{
    void* unk00[0x470 / sizeof(void*)];
    bool (*unk470)(Object_140ea0ce0* actor);
};

float PlayerCharacter_GetCurrentEyeLevel(Object_140ea0ce0* actor)
{
    Vtable_140ea0ce0* vtable = (Vtable_140ea0ce0*)actor->vtable;
    if (vtable->unk470(actor))
        return Actor_GetCurrentEyeLevel(actor);

    Object_140ea0ce0* other = Main_WorldRootCamera();
    return other->unka8 - actor->unkd8;
}

// @f4 0x140ea0d30  game/ai/PlayerCharacter.cpp:14085
namespace ns_PlayerCharacter_RemoveWeapon {
class BipedAnim;

class TESForm {
public:
    virtual ~TESForm();
};

class TESObjectWEAP : public TESForm {
public:
    uint8_t GetWeaponType() const { return *((const uint8_t*)this + 0x2cf); }
};


enum BIPED_OBJECT { BIPED_OBJECT_NONE = 0 };

class BipedHolder {
public:
    BipedAnim* pBiped;
};

class VATS;
extern VATS* BSTSingletonSDMBase_pinstanceS_VATS;
class VATS {
public:
    void QuitVATSPlayback(bool a, bool b, bool c);
    int GetMode() const { return *(const int*)(this + 0x40); }
};

class TESObjectREFR : public TESForm {
public:
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void vf4();
    virtual void vf5();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void vf49();
    virtual void vf50();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void vf75();
    virtual void vf76();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void vf111();
    virtual void vf112();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void vf138();
    virtual void vf139();
    virtual void GetFullyLoaded3D();
    virtual void Is3rdPersonVisible();
    virtual void PopulateGraphProjectsToLoad();
    virtual void GetTESModel();
    virtual void GetVisualsRace();
    virtual void GetPhysicsTransform();
    virtual void GetBoundMin();
    virtual void GetBoundMax();
    virtual void GetBehaviorRootNameOverrides();
    virtual void GetBehaviorRootNameReplacement();
    virtual void GetBehaviorRootData();
    virtual void OnHeadInitialized();
    virtual void InitNonNPCAnimation();
    virtual void CheckAndFixSkinAndBoneOrder();
    virtual void ModifyAnimationUpdateData();
    virtual void ShouldSaveAnimationOnUnloading();
    virtual void ShouldSaveAnimationOnSaving();
    virtual void ShouldPerformRevert();
    virtual void UpdateAnimation();
    virtual void CollectPickNodes();
    virtual BipedHolder* GetBiped(bool abFirstPerson);
    virtual NiAVObject* Get3D() const;
};

class BipedAnim {
public:
    static BIPED_OBJECT GetBipedObject(TESObjectREFR* arRef, TESForm* apObject, BGSEquipIndex aEquipIndex);
    void RemoveBipedWeapon(BIPED_OBJECT aeObject, bool abQueue3DTasks);
};

namespace PerkUtilities { void RemoveGrenadeTrajectory(); }

class Actor : public TESObjectREFR {
public:
    virtual void RemoveWeapon(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, BGSEquipIndex aEquipIndex, bool abQueue3DTasks);
};

class PlayerCharacter : public Actor {
public:
    virtual void RemoveWeapon(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, BGSEquipIndex aEquipIndex, bool abQueue3DTasks);
};

// src: PC_PDB_2019 0x140ea0d30
void PlayerCharacter::RemoveWeapon(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, BGSEquipIndex aEquipIndex, bool abQueue3DTasks)
{
    if (TESObjectREFR::Get3D()) {
        BipedHolder* holder = GetBiped(true);
        if (BSTSingletonSDMBase_pinstanceS_VATS && BSTSingletonSDMBase_pinstanceS_VATS->GetMode() == 1)
            BSTSingletonSDMBase_pinstanceS_VATS->QuitVATSPlayback(false, true, false);
        BipedAnim* biped = holder->pBiped;
        if (biped) {
            BIPED_OBJECT slot = BipedAnim::GetBipedObject(this, arWeapon.pObject, aEquipIndex);
            biped->RemoveBipedWeapon(slot, abQueue3DTasks);
        }
        Actor::RemoveWeapon(arWeapon, aEquipIndex, abQueue3DTasks);
        if (arWeapon.pObject) {
            uint8_t t = arWeapon.pObject->GetWeaponType();
            if ((uint8_t)(t - 10) <= 1)
                PerkUtilities::RemoveGrenadeTrajectory();
        }
    }
}
}   // namespace ns_PlayerCharacter_RemoveWeapon

// @f4 0x140ea0e00  game/ai/PlayerCharacter.cpp:12529
namespace ns_PlayerCharacter_ShouldHandleEquipNow {
struct Type_1458d0898;

struct Type_1458d0898
{
	char pad00[0x1e0];
	unsigned int u1e0;
};

extern Type_1458d0898* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
unsigned char Actor_IsEquipReady();

unsigned char PlayerCharacter_ShouldHandleEquipNow()
{
	unsigned char equipReady = Actor_IsEquipReady();
	if ((unsigned char)equipReady)
	{
	Type_1458d0898* v0 = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
	if (BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->u1e0 <= 0)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace ns_PlayerCharacter_ShouldHandleEquipNow

// @f4 0x140ea0e40  game/ai/PlayerCharacter.cpp:9427
namespace ns_PlayerCharacter_CheckPoisonWeapon {
extern int BGSEquipIndex_DEFAULT;
extern const char* sPoisonUnableToPoison_uValue_str;
extern const char* sPoisonAlreadyPoisonedMessage_uValue_str;
extern const char* sPoisonNoWeaponMessage_uValue_str;
extern const char* sPoisonConfirmMessage_uValue_str;
extern void* BSTSingletonSDMBase_pinstanceS_MessageMenuManager;
extern char str_empty[];
extern char str_s_s_11[];
extern void* DefaultMessageBoxCallback_vftable[];

class BGSInventoryList;
class AlchemyItem;
struct PlayerCharacter
{
    uint8_t unk00[0xf8];
    BGSInventoryList* pInventoryList;
    uint8_t unk100[0xb00];
    void* pPendingPoison;
    void CheckPoisonWeapon(AlchemyItem* argument);
};

struct TBO_InstanceData
{
    virtual void unk00(uint32_t flags) = 0;

    uint32_t uiRefCount;
};

struct TESFullName
{
    virtual void unk00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void unk28();
    virtual void unk30();
    virtual void GetFullNameLength();
    virtual const char* GetFullName();
};

struct Record_140ea0e40
{
    uint8_t unk00[0x68];
    TESFullName unk68;
    uint8_t unk70[0x25f];
    uint8_t kind;
};

struct Holder_140ea0e40
{
    Record_140ea0e40* record;
    TBO_InstanceData* owner;
};

struct Object_140ea0e40
{
    void** vtable;
    uint32_t unk08;
    void (*InitializeDataComponent)();
};

struct Locals_140ea0e40
{
    Holder_140ea0e40 holder;
    char formatBuffer[0x100];
};

extern "C" void Actor_GetCurrentWeapon(PlayerCharacter* session, Holder_140ea0e40* holder, int context);
extern "C" void* Actor_GetCurrentWeaponPoison(PlayerCharacter* session, int context);
extern "C" const char* BGSInventoryList_GetDisplayFullName(void* target, Record_140ea0e40* record, uint32_t flags);
extern "C" void MessageMenuManager_CreateOKMessage(void* ui, const char* title, const char* message, void* callback, uint32_t flags, uint8_t extra);
extern "C" void MessageMenuManager_CreateYesNoMessage(void* ui, const char* title, const char* message, void* callback, uint32_t flags, uint8_t extra, uint8_t extra2);
extern "C" void PlayerCharacter_PoisonWeapon();

int FormatTextBuffer(char* buffer, uint64_t size, const char* format, ...);
void* AllocateDefaultAlignedBytes(uint64_t size);

void PlayerCharacter::CheckPoisonWeapon(AlchemyItem* apPoison)
{
    Locals_140ea0e40 locals;

    Actor_GetCurrentWeapon(this, &locals.holder, BGSEquipIndex_DEFAULT);

    Record_140ea0e40* record = locals.holder.record;
    TBO_InstanceData* owner = locals.holder.owner;

    if (owner != 0 && _InterlockedDecrement(reinterpret_cast<long*>(&owner->uiRefCount)) == 0)
        owner->unk00(1);

    if (apPoison == 0)
        return;

    const char* message;
    if (record == 0 || record->kind == 0)
    {
        message = sPoisonNoWeaponMessage_uValue_str;
    }
    else if (record->kind == 8)
    {
        message = sPoisonUnableToPoison_uValue_str;
    }
    else if (Actor_GetCurrentWeaponPoison(this, BGSEquipIndex_DEFAULT) != 0)
    {
        message = sPoisonAlreadyPoisonedMessage_uValue_str;
    }
    else
    {
        void* target = pInventoryList;
        pPendingPoison = apPoison;

        const char* detail;
        if (target != 0)
            detail = BGSInventoryList_GetDisplayFullName(target, record, 0);
        else
            detail = record->unk68.GetFullName();

        FormatTextBuffer(locals.formatBuffer, 0x100, str_s_s_11, sPoisonConfirmMessage_uValue_str, detail);

        Object_140ea0e40* callback = static_cast<Object_140ea0e40*>(AllocateDefaultAlignedBytes(0x18));
        if (callback != 0)
        {
            void** callbackVtable = DefaultMessageBoxCallback_vftable;
            callback->unk08 = 0;
            callback->vtable = callbackVtable;
            callback->InitializeDataComponent = PlayerCharacter_PoisonWeapon;
        }

        MessageMenuManager_CreateYesNoMessage(BSTSingletonSDMBase_pinstanceS_MessageMenuManager, str_empty, locals.formatBuffer, callback, WARN_INGAME_MESSAGE, 0, 0);
        return;
    }

    MessageMenuManager_CreateOKMessage(BSTSingletonSDMBase_pinstanceS_MessageMenuManager, str_empty, message, 0, WARN_INGAME_MESSAGE, 0);
}
}   // namespace ns_PlayerCharacter_CheckPoisonWeapon

// @f4 0x140ea1240  game/ai/PlayerCharacter.cpp:5036
namespace ns_PlayerCharacter_PlayerSleep {
class PlayerCharacter;
class ProcessLists;
class PlayerCharacter {
public:
    void WakeUp();
    void PlayerSleep();
};
class ProcessLists {
public:
    enum LevelFlags {};
public:
    void UpdateNonHighActors(float, bool, ProcessLists::LevelFlags);
    void UpdateActorsMovementPlayerSleepWait(float) const;
    void UpdateLowProcessStaticGameTimeValues();
    float GetSystemTimeClock();
    void SetSystemTimeClock(float);
    void UpdateTheCrimeList();
    void RunActorUpdates(float, bool);
};

extern uint32_t iSecondsToSleepPerUpdate_uValue_str;
extern uint8_t * BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern uint8_t * BSTSingletonSDMBase_pinstanceS_Calendar;
extern uint8_t * appMain;
extern int64_t tes_2;
extern uint32_t isecondsToSleepLow;
extern float appTimer_fDelta;

// src: PC_PDB_2019 0x140ea1240
void PlayerCharacter::PlayerSleep()
{
    uint8_t *self = (uint8_t *)this;
    uint32_t v1;
    uint8_t *v2;
    float v3;
    float v4;
    float v5;

    ((Actor *)(self))->InterruptCast(false);
    v1 = iSecondsToSleepPerUpdate_uValue_str;
    v5 = (float)iSecondsToSleepPerUpdate_uValue_str;
    v3 = ((Calendar *)(BSTSingletonSDMBase_pinstanceS_Calendar))->GetTimeScale();
    v2 = BSTSingletonSDMBase_pinstanceS_ProcessLists;
    v3 = v5 / v3;
    v4 = ((ProcessLists *)(BSTSingletonSDMBase_pinstanceS_ProcessLists))->GetSystemTimeClock();
    ((ProcessLists *)(v2))->SetSystemTimeClock(v4 + v3);
    ((ProcessLists *)(BSTSingletonSDMBase_pinstanceS_ProcessLists))->UpdateLowProcessStaticGameTimeValues();
    ((Calendar *)(BSTSingletonSDMBase_pinstanceS_Calendar))->Update(v3);
    if (((uint8_t)self[0xdff] & 0x10) == 0) {
        if (((uint8_t)self[0xcf2] & 2) == 0) {
            v2 = BSTSingletonSDMBase_pinstanceS_ProcessLists;
            if (v2[0x214] != (uint8_t)0x0) {
                ((ProcessLists *)(BSTSingletonSDMBase_pinstanceS_ProcessLists))->UpdateLowProcessStaticGameTimeValues();
                ((ProcessLists *)(v2))->RunActorUpdates(v5, true);
                ((ProcessLists *)(v2))->UpdateActorsMovementPlayerSleepWait(v5);
                ((ProcessLists *)(v2))->UpdateNonHighActors(v5, true, (ProcessLists::LevelFlags)(6));
                isecondsToSleepLow = isecondsToSleepLow + v1;
                if (0xe10 <= isecondsToSleepLow) {
                    ((ProcessLists *)(v2))->UpdateNonHighActors((float)isecondsToSleepLow, true, (ProcessLists::LevelFlags)(1));
                    isecondsToSleepLow = 0;
                }
            }
        }
        else {
            ((MagicTarget *)((uint8_t *)(self + 0x110)))->UpdateTarget(v3);
        }
        ((Actor *)(self))->RestoreHealth(v3);
        ((Actor *)(self))->RestoreCondition(v3);
    }
    ((Sky *)(*(uint8_t **)(tes_2 + 0x98)))->Update(appTimer_fDelta);
    ((ProcessLists *)(BSTSingletonSDMBase_pinstanceS_ProcessLists))->UpdateTheCrimeList();
    ((Actor *)(self))->UpdateMagic(v3);
    ((Main *)(appMain))->HandlePlayerWaitSleep(v3);
    if (*(uint32_t *)(self + 0xb6c) > v1) {
        *(uint32_t *)(self + 0xb6c) = *(uint32_t *)(self + 0xb6c) - v1;
    }
    else {
        ((PlayerCharacter *)(self))->WakeUp();
    }
    return;
}
}   // namespace ns_PlayerCharacter_PlayerSleep

// @f4 0x140ea17a0  game/ai/PlayerCharacter.cpp:7849
namespace ns_PlayerCharacter_InitiateGetUpPackage {
class Actor {
public:
    virtual ~Actor();
    virtual void VirtualSlot001();
    virtual void VirtualSlot002();
    virtual void VirtualSlot003();
    virtual void VirtualSlot004();
    virtual void VirtualSlot005();
    virtual void VirtualSlot006();
    virtual void VirtualSlot007();
    virtual void VirtualSlot008();
    virtual void VirtualSlot009();
    virtual void VirtualSlot010();
    virtual void VirtualSlot011();
    virtual void VirtualSlot012();
    virtual void VirtualSlot013();
    virtual void VirtualSlot014();
    virtual void VirtualSlot015();
    virtual void VirtualSlot016();
    virtual void VirtualSlot017();
    virtual void VirtualSlot018();
    virtual void VirtualSlot019();
    virtual void VirtualSlot020();
    virtual void VirtualSlot021();
    virtual void VirtualSlot022();
    virtual void VirtualSlot023();
    virtual void VirtualSlot024();
    virtual void VirtualSlot025();
    virtual void VirtualSlot026();
    virtual void VirtualSlot027();
    virtual void VirtualSlot028();
    virtual void VirtualSlot029();
    virtual void VirtualSlot030();
    virtual void VirtualSlot031();
    virtual void VirtualSlot032();
    virtual void VirtualSlot033();
    virtual void VirtualSlot034();
    virtual void VirtualSlot035();
    virtual void VirtualSlot036();
    virtual void VirtualSlot037();
    virtual void VirtualSlot038();
    virtual void VirtualSlot039();
    virtual void VirtualSlot040();
    virtual void VirtualSlot041();
    virtual void VirtualSlot042();
    virtual void VirtualSlot043();
    virtual void VirtualSlot044();
    virtual void VirtualSlot045();
    virtual void VirtualSlot046();
    virtual void VirtualSlot047();
    virtual void VirtualSlot048();
    virtual void VirtualSlot049();
    virtual void VirtualSlot050();
    virtual void VirtualSlot051();
    virtual void VirtualSlot052();
    virtual void VirtualSlot053();
    virtual void VirtualSlot054();
    virtual void VirtualSlot055();
    virtual void VirtualSlot056();
    virtual void VirtualSlot057();
    virtual void VirtualSlot058();
    virtual void VirtualSlot059();
    virtual void VirtualSlot060();
    virtual void VirtualSlot061();
    virtual void VirtualSlot062();
    virtual void VirtualSlot063();
    virtual void VirtualSlot064();
    virtual void VirtualSlot065();
    virtual void VirtualSlot066();
    virtual void VirtualSlot067();
    virtual void VirtualSlot068();
    virtual void VirtualSlot069();
    virtual void VirtualSlot070();
    virtual void VirtualSlot071();
    virtual void VirtualSlot072();
    virtual void VirtualSlot073();
    virtual void VirtualSlot074();
    virtual void VirtualSlot075();
    virtual void VirtualSlot076();
    virtual void VirtualSlot077();
    virtual void VirtualSlot078();
    virtual void VirtualSlot079();
    virtual void VirtualSlot080();
    virtual void VirtualSlot081();
    virtual void VirtualSlot082();
    virtual void VirtualSlot083();
    virtual void VirtualSlot084();
    virtual void VirtualSlot085();
    virtual void VirtualSlot086();
    virtual void VirtualSlot087();
    virtual void VirtualSlot088();
    virtual void VirtualSlot089();
    virtual void VirtualSlot090();
    virtual void VirtualSlot091();
    virtual void VirtualSlot092();
    virtual void VirtualSlot093();
    virtual void VirtualSlot094();
    virtual void VirtualSlot095();
    virtual void VirtualSlot096();
    virtual void VirtualSlot097();
    virtual void VirtualSlot098();
    virtual void VirtualSlot099();
    virtual void VirtualSlot100();
    virtual void VirtualSlot101();
    virtual void VirtualSlot102();
    virtual void VirtualSlot103();
    virtual void VirtualSlot104();
    virtual void VirtualSlot105();
    virtual void VirtualSlot106();
    virtual void VirtualSlot107();
    virtual void VirtualSlot108();
    virtual void VirtualSlot109();
    virtual void VirtualSlot110();
    virtual void VirtualSlot111();
    virtual void VirtualSlot112();
    virtual void VirtualSlot113();
    virtual void VirtualSlot114();
    virtual void VirtualSlot115();
    virtual void VirtualSlot116();
    virtual void VirtualSlot117();
    virtual void VirtualSlot118();
    virtual void VirtualSlot119();
    virtual void VirtualSlot120();
    virtual void VirtualSlot121();
    virtual void VirtualSlot122();
    virtual void VirtualSlot123();
    virtual void VirtualSlot124();
    virtual void VirtualSlot125();
    virtual void VirtualSlot126();
    virtual void VirtualSlot127();
    virtual void VirtualSlot128();
    virtual void VirtualSlot129();
    virtual void VirtualSlot130();
    virtual void VirtualSlot131();
    virtual void VirtualSlot132();
    virtual void VirtualSlot133();
    virtual void VirtualSlot134();
    virtual void VirtualSlot135();
    virtual void VirtualSlot136();
    virtual void VirtualSlot137();
    virtual void VirtualSlot138();
    virtual void VirtualSlot139();
    virtual void VirtualSlot140();
    virtual void VirtualSlot141();
    virtual void VirtualSlot142();
    virtual void VirtualSlot143();
    virtual void VirtualSlot144();
    virtual void VirtualSlot145();
    virtual void VirtualSlot146();
    virtual void VirtualSlot147();
    virtual void VirtualSlot148();
    virtual void VirtualSlot149();
    virtual void VirtualSlot150();
    virtual void VirtualSlot151();
    virtual void VirtualSlot152();
    virtual void VirtualSlot153();
    virtual void VirtualSlot154();
    virtual void VirtualSlot155();
    virtual void VirtualSlot156();
    virtual void VirtualSlot157();
    virtual void VirtualSlot158();
    virtual void VirtualSlot159();
    virtual void VirtualSlot160();
    virtual void VirtualSlot161();
    virtual void VirtualSlot162();
    virtual void VirtualSlot163();
    virtual void VirtualSlot164();
    virtual void VirtualSlot165();
    virtual void VirtualSlot166();
    virtual void VirtualSlot167();
    virtual void VirtualSlot168();
    virtual void VirtualSlot169();
    virtual void VirtualSlot170();
    virtual void VirtualSlot171();
    virtual void VirtualSlot172();
    virtual void VirtualSlot173();
    virtual void VirtualSlot174();
    virtual void VirtualSlot175();
    virtual void VirtualSlot176();
    virtual void VirtualSlot177();
    virtual void VirtualSlot178();
    virtual void VirtualSlot179();
    virtual void VirtualSlot180();
    virtual void VirtualSlot181();
    virtual void VirtualSlot182();
    virtual void VirtualSlot183();
    virtual void VirtualSlot184();
    virtual void VirtualSlot185();
    virtual void VirtualSlot186();
    virtual void VirtualSlot187();
    virtual void VirtualSlot188();
    virtual void VirtualSlot189();
    virtual void VirtualSlot190();
    virtual void VirtualSlot191();
    virtual void VirtualSlot192();
    virtual void VirtualSlot193();
    virtual void VirtualSlot194();
    virtual void VirtualSlot195();
    virtual void VirtualSlot196();
    virtual void VirtualSlot197();
    virtual void VirtualSlot198();
    virtual void VirtualSlot199();
    virtual void VirtualSlot200(bool enable);
    virtual void VirtualSlot201();
    virtual void VirtualSlot202();
    virtual void VirtualSlot203();
    virtual void VirtualSlot204();
    virtual void VirtualSlot205();
    virtual void VirtualSlot206();
    virtual void VirtualSlot207();
    virtual void VirtualSlot208();
    virtual void VirtualSlot209();
    virtual void VirtualSlot210();
    virtual void VirtualSlot211();
    virtual void VirtualSlot212();
    virtual void VirtualSlot213();
    virtual void VirtualSlot214();
    virtual void VirtualSlot215();
    virtual void VirtualSlot216();
    virtual void VirtualSlot217();
    virtual void VirtualSlot218();
    virtual void VirtualSlot219();
    virtual void VirtualSlot220();
    virtual void VirtualSlot221();
    virtual void VirtualSlot222();
    virtual void VirtualSlot223();
    virtual void VirtualSlot224();
    virtual void VirtualSlot225();
    virtual void VirtualSlot226();
    virtual void VirtualSlot227();
    virtual void VirtualSlot228();
    virtual void VirtualSlot229();
    virtual void VirtualSlot230();
    virtual void VirtualSlot231();
    virtual void VirtualSlot232();
    virtual void VirtualSlot233();
    virtual void VirtualSlot234();
    virtual void VirtualSlot235();
    virtual void VirtualSlot236();
    virtual void VirtualSlot237();
    virtual void VirtualSlot238();
    virtual void VirtualSlot239();
    virtual void VirtualSlot240();
    virtual void VirtualSlot241();
    virtual void VirtualSlot242();
    virtual void VirtualSlot243();
    virtual void VirtualSlot244();
    virtual void VirtualSlot245();
    virtual void VirtualSlot246();
    virtual void VirtualSlot247();
    virtual void VirtualSlot248();
    virtual void InitiateGetUpPackage();

    bool IsPathingComplete();

    // NiTFlags<unsigned int, Actor> m_uFlags at +0x2D0.
    uint32_t& ActorFlags() { return *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(this) + 0x2D0); }
};

extern Actor* pPlayer_2;

class PlayerCharacter : public Actor {
public:
    virtual void InitiateGetUpPackage();

    // Player state bits at +0xDFD and +0xDFE.
    uint8_t& StateBitsDFD() { return *(reinterpret_cast<uint8_t*>(this) + 0xDFD); }
    uint8_t& StateBitsDFE() { return *(reinterpret_cast<uint8_t*>(this) + 0xDFE); }
};

// Marks the player as getting up, then runs the actor's get-up package.
void PlayerCharacter::InitiateGetUpPackage() // src: PC_PDB_2019 0x140ea17a0
{
    pPlayer_2->IsPathingComplete();
    StateBitsDFE() |= 1;
    ActorFlags() &= ~0x10000u;
    VirtualSlot200(((StateBitsDFE() & 1) || (StateBitsDFD() & 0x80) || (StateBitsDFE() & 2)) ? false : true);
    Actor::InitiateGetUpPackage();
}
}   // namespace ns_PlayerCharacter_InitiateGetUpPackage

// @f4 0x140ea1810  game/ai/PlayerCharacter.cpp:7760
namespace ns_PlayerCharacter_PutActorInChairBedQuick {
class TESObjectREFR;
struct PlayerCharacter {
    virtual void unk00() = 0;
    virtual void GetFormComponentType() = 0;
    virtual void InitializeDataComponent() = 0;
    virtual void ClearDataComponent() = 0;
    virtual void InitComponent() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void InitializeData() = 0;
    virtual void ClearData() = 0;
    virtual void Load() = 0;
    virtual void LoadPartial() = 0;
    virtual void LoadEdit() = 0;
    virtual void CreateDuplicateForm() = 0;
    virtual void AddChange() = 0;
    virtual void RemoveChange() = 0;
    virtual void FindInFileFast() = 0;
    virtual void CheckSaveGame() = 0;
    virtual void SaveGame() = 0;
    virtual void LoadGame() = 0;
    virtual void InitLoadGame() = 0;
    virtual void FinishLoadGame() = 0;
    virtual void Revert() = 0;
    virtual void InitItemImpl() = 0;
    virtual void GetRevertFile() = 0;
    virtual void GetDescriptionOwnerFile() = 0;
    virtual void GetSavedFormType() = 0;
    virtual void GetFormDetailedString() = 0;
    virtual void GetKnown() = 0;
    virtual void GetRandomAnim() = 0;
    virtual void GetPlayable() = 0;
    virtual void IsHeadingMarker() = 0;
    virtual void IsHeadtrackMarker() = 0;
    virtual void GetDangerous() = 0;
    virtual void QHasCurrents() = 0;
    virtual void GetObstacle() = 0;
    virtual void QIsLODLandObject() = 0;
    virtual void GetOnLocalMap() = 0;
    virtual void GetMustUpdate() = 0;
    virtual void SetOnLocalMap() = 0;
    virtual void GetIgnoredBySandbox() = 0;
    virtual void SetDelete() = 0;
    virtual void SetAltered() = 0;
    virtual void SaveObjectBound() = 0;
    virtual void LoadObjectBound() = 0;
    virtual void SavePreviewTransform() = 0;
    virtual void LoadPreviewTransform() = 0;
    virtual void IsBoundObject() = 0;
    virtual void IsObject() = 0;
    virtual void IsMagicItem() = 0;
    virtual void IsWater() = 0;
    virtual void unk190() = 0;
    virtual void unk198() = 0;
    virtual void GetRefCount() = 0;
    virtual void GetTextForParsedSubTag() = 0;
    virtual void Copy() = 0;
    virtual void BelongsInGroup() = 0;
    virtual void CreateGroupData() = 0;
    virtual void GetFormEditorIDLength() = 0;
    virtual void GetFormEditorID() = 0;
    virtual void SetFormEditorID() = 0;
    virtual void IsParentForm() = 0;
    virtual void IsParentFormTree() = 0;
    virtual void IsFormTypeChild() = 0;
    virtual void LoopingActivate() = 0;
    virtual void Activate() = 0;
    virtual void SetFormID() = 0;
    virtual void GetObjectTypeName() = 0;
    virtual void QAvailableInGame() = 0;
    virtual void GetObjectTemplate() = 0;
    virtual void GetPreviewTransform() = 0;
    virtual void GetSoundTagComponent() = 0;
    virtual void GetFilledSlots() = 0;
    virtual void GetFilledSlotsImpl() = 0;
    virtual void GetDesirability() = 0;
    virtual void Predestroy() = 0;
    virtual void PreModelLoaderQueueing() = 0;
    virtual void unk260() = 0;
    virtual void unk268() = 0;
    virtual void IsTalking() = 0;
    virtual void ForceEditorLocation() = 0;
    virtual void Update3DPosition() = 0;
    virtual void UpdateSoundCallBack() = 0;
    virtual void SetDialoguewithPlayer() = 0;
    virtual void AddDynamicIdleCRC() = 0;
    virtual void GetPreviousDynamicIdleCRCS() = 0;
    virtual void GetFullLODRef() = 0;
    virtual void SetFullLODRef() = 0;
    virtual void GetSequencer() = 0;
    virtual void QCanUpdateSync() = 0;
    virtual void GetAllowPromoteToPersistent() = 0;
    virtual void DoesFloat() = 0;
    virtual void CheckForCurrentAliasPackage() = 0;
    virtual void GetCurrentScene() = 0;
    virtual void SetCurrentScene() = 0;
    virtual void UpdateInDialogue() = 0;
    virtual void GetExclusiveBranch() = 0;
    virtual void SetExclusiveBranch() = 0;
    virtual void StopCurrentDialogue() = 0;
    virtual void FadeCurrentDialogue() = 0;
    virtual void PauseCurrentDialogue() = 0;
    virtual void ResumeCurrentDialogue() = 0;
    virtual void SetActorCause() = 0;
    virtual void GetActorCause() = 0;
    virtual void GetActorWidthOrRefDiameter() = 0;
    virtual void GetActorHeightOrRefBound() = 0;
    virtual void GetStartingAngle() = 0;
    virtual void GetStartingLocation() = 0;
    virtual void SetStartingPosition() = 0;
    virtual void UpdateRefLight() = 0;
    virtual void RemoveItem() = 0;
    virtual void AddWornOutfitImpl() = 0;
    virtual void AddWornItem() = 0;
    virtual void unk380() = 0;
    virtual void unk388() = 0;
    virtual void SetEquipStateLocked() = 0;
    virtual void SendContainerChangedEvent() = 0;
    virtual void UnequipArmorFromSlot() = 0;
    virtual void RemoveAllObjectsWorn() = 0;
    virtual void PostRemoveWornObject() = 0;
    virtual void Set3DUpdateFlag() = 0;
    virtual void ClearAll3DUpdateFlags() = 0;
    virtual void AdjustItemWeight() = 0;
    virtual void AddObjecttoContainer() = 0;
    virtual void GetLookingAtLocation() = 0;
    virtual void GetMagicCaster() = 0;
    virtual void GetMagicTarget() = 0;
    virtual void IsChild() = 0;
    virtual void GetTemplateActorBase() = 0;
    virtual void SetTemplateActorBase() = 0;
    virtual void GetFaceNodeSkinned() = 0;
    virtual void GetFaceNode() = 0;
    virtual void ClampToGround() = 0;
    virtual void DetachHavok() = 0;
    virtual void InitHavok() = 0;
    virtual void Load3D() = 0;
    virtual void Release3DRelatedData() = 0;
    virtual void Set3D() = 0;
    virtual void ShouldBackgroundClone() = 0;
    virtual void IsReadyForAttach() = 0;
    virtual void unk458() = 0;
    virtual void unk460() = 0;
    virtual void GetFullyLoaded3D() = 0;
    virtual void Is3rdPersonVisible() = 0;
    virtual void PopulateGraphProjectsToLoad() = 0;
    virtual void GetTESModel() = 0;
    virtual void GetVisualsRace() = 0;
    virtual void GetPhysicsTransform() = 0;
    virtual void GetBoundMin() = 0;
    virtual void GetBoundMax() = 0;
    virtual void GetBehaviorRootNameOverrides() = 0;
    virtual void GetBehaviorRootNameReplacement() = 0;
    virtual void GetBehaviorRootData() = 0;
    virtual void OnHeadInitialized() = 0;
    virtual void InitNonNPCAnimation() = 0;
    virtual void CheckAndFixSkinAndBoneOrder() = 0;
    virtual void ModifyAnimationUpdateData() = 0;
    virtual void ShouldSaveAnimationOnUnloading() = 0;
    virtual void ShouldSaveAnimationOnSaving() = 0;
    virtual void ShouldPerformRevert() = 0;
    virtual void UpdateAnimation() = 0;
    virtual void CollectPickNodes() = 0;
    virtual void unk508() = 0;
    virtual void unk510() = 0;
    virtual void GetCurrentBiped() = 0;
    virtual void SetBiped() = 0;
    virtual void AttachWeapon() = 0;
    virtual void RemoveWeapon() = 0;
    virtual void CreateInventoryList() = 0;
    virtual void DestroyInventoryList() = 0;
    virtual void SetRunsInLow() = 0;
    virtual void SetObjectReference() = 0;
    virtual void MoveHavok() = 0;
    virtual void GetLinearVelocity() = 0;
    virtual void ApplyMovementDelta() = 0;
    virtual void SetActionComplete() = 0;
    virtual void SetMovementComplete() = 0;
    virtual void Disable() = 0;
    virtual void ResetInventory() = 0;
    virtual void GetCurrent3D() = 0;
    virtual void unk598() = 0;
    virtual void unk5a0() = 0;
    virtual void unk5a8() = 0;
    virtual void unk5b0() = 0;
    virtual void OnAddCellPerformQueueReference() = 0;
    virtual void DoMoveToHigh() = 0;
    virtual void TryMoveToMiddleLow() = 0;
    virtual void TryChangeSkyCellActorsProcessLevel() = 0;
    virtual void SetDisplayGeometry() = 0;
    virtual void TryUpdateActorLastSeenTime() = 0;
    virtual void SaveGameTest() = 0;
    virtual void GetSaveParentCell() = 0;
    virtual void SetParentCell() = 0;
    virtual void IsDead() = 0;
    virtual void ProcessInWater() = 0;
    virtual void ApplyCurrent() = 0;
    virtual void GetDecalGroup() = 0;
    virtual void InitDefaultWornImpl() = 0;
    virtual void HasKeywordHelper() = 0;
    virtual void PlayPickUpSound() = 0;
    virtual void GetHeading() = 0;
    virtual void SetAvoidanceDisabled(bool value) = 0;
    char pad08[0x2d0 - 0x8];
    uint32_t m_uFlags;
    char pad2d4[0xdfd - 0x2d4];
    uint8_t fieldDfd;
    uint8_t fieldDfe;
};

void Actor_PutActorInChairBedQuick(PlayerCharacter* object, void* arg2, uint32_t arg3);

void PlayerCharacter_PutActorInChairBedQuick(PlayerCharacter* object, TESObjectREFR* apFurniture, uint32_t aiIndex)
{
    object->m_uFlags &= 0xfffeffff;
    uint8_t* pFlags = &object->fieldDfe;
    uint8_t flags = *pFlags;
    object->fieldDfd |= 0x80;
    object->SetAvoidanceDisabled(!(flags & 1) && !(object->fieldDfd & 0x80) && !(flags & 2));
    return Actor_PutActorInChairBedQuick(object, apFurniture, aiIndex);
}
}   // namespace ns_PlayerCharacter_PutActorInChairBedQuick

// @f4 0x140ea1890  game/ai/PlayerCharacter.cpp:6348
// Does nothing (an empty override or callback).
void PlayerCharacter_UseSkill()
{
}

// @f4 0x140ea18a0  game/ai/PlayerCharacter.cpp:6356
// Does nothing (an empty override or callback).
void PlayerCharacter_IncrementSkill()
{
}

// @f4 0x140ea18b0  game/ai/PlayerCharacter.cpp:6414
namespace ns_PlayerCharacter_GetLevelProgress {
extern "C" void* BSTSingletonImplicit_ActorValue_QInstance(void* self);
extern "C" uint16_t Actor_GetLevel(void* self);
extern "C" float GamePlayFormulas_GetRequiredExperiencePoints(uint16_t index);

struct PlayerCharacter {
    uint8_t unk00[0x58];
    void* vtable58;
};

extern "C" float PlayerCharacter_GetLevelProgress(PlayerCharacter* self)
{
    void* obj = BSTSingletonImplicit_ActorValue_QInstance(self);
    void* vtbl = self->vtable58;
    void* arg = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(obj) + 0xd0);
    typedef float (*Fn)(void*, void*);
    float a = reinterpret_cast<Fn>(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(vtbl) + 8))(reinterpret_cast<uint8_t*>(self) + 0x58, arg);
    uint16_t idx = Actor_GetLevel(self);
    float b = GamePlayFormulas_GetRequiredExperiencePoints(idx);
    return a - b;
}
}   // namespace ns_PlayerCharacter_GetLevelProgress

// @f4 0x140ea1910  game/ai/PlayerCharacter.cpp:6423
namespace ns_PlayerCharacter_GetLevelProgressPct {
// A provider object embedded in the owner: the requested value is its vtable's
// second entry.  src: reasoned name
struct ProviderVtbl {
    char pad00[0x08];
    float (__fastcall* get)(void* self, void* argument);  // +0x08
};

struct Provider {
    ProviderVtbl* vtbl;  // +0x00
};

// The global manager whose field at +0xd0 is the provider argument.
// src: reasoned name
struct GameManager {
    char pad00[0xd0];
    void* argument;  // +0xd0
};

// The owner: an embedded provider at +0x58.  src: reasoned name
struct PlayerCharacter {
    char pad00[0x58];
    Provider provider;  // +0x58
};

extern "C" uint16_t Actor_GetLevel(PlayerCharacter* self);
extern "C" float GamePlayFormulas_GetRequiredExperiencePoints(int index);
extern "C" GameManager* BSTSingletonImplicit_ActorValue_QInstance();

// Returns the normalised position of a point along the indexed timeline; a
// negative input is resolved through the provider first.  src: reasoned name
extern "C" float PlayerCharacter_GetLevelProgressPct(PlayerCharacter* self, float afProgress)
{
    uint16_t index = Actor_GetLevel(self);
    float high = GamePlayFormulas_GetRequiredExperiencePoints(index + 1);
    float low = GamePlayFormulas_GetRequiredExperiencePoints(index);
    float span = high - low;
    if (span > 0.0f) {
        if (!(afProgress >= 0.0f)) {
            GameManager* manager = BSTSingletonImplicit_ActorValue_QInstance();
            Provider* provider = &self->provider;
            afProgress = provider->vtbl->get(provider, manager->argument);

            int current = Actor_GetLevel(self);
            afProgress = afProgress - GamePlayFormulas_GetRequiredExperiencePoints(current);
        }

        float result = afProgress / span;
        if (result > 1.0f)
            return 1.0f;
        if (!(result >= 0.0f))
            return 0.0f;
        return result;
    }
    return 0.0f;
}
}   // namespace ns_PlayerCharacter_GetLevelProgressPct

// @f4 0x140ea19d0  game/ai/PlayerCharacter.cpp:6440
extern "C" uint16_t Actor_GetLevel();
extern "C" float GamePlayFormulas_GetRequiredExperiencePoints(uint32_t index);

extern "C" float PlayerCharacter_GetLevelThreshold()
{
    uint16_t v = Actor_GetLevel();
    float a = GamePlayFormulas_GetRequiredExperiencePoints(static_cast<uint32_t>(v) + 1);
    float b = GamePlayFormulas_GetRequiredExperiencePoints(v);
    return a - b;
}

// @f4 0x140ea1a10  game/ai/PlayerCharacter.cpp:6450
namespace ns_PlayerCharacter_IsReadyToLevelUp {
extern "C" void* BSTSingletonImplicit_ActorValue_QInstance(void* self);
extern "C" uint16_t Actor_GetLevel(void* self);
extern "C" float GamePlayFormulas_GetRequiredExperiencePoints(uint32_t index);

struct PlayerCharacter {
    uint8_t unk00[0x58];
    void* vtable58;
};

extern "C" bool PlayerCharacter_IsReadyToLevelUp(PlayerCharacter* self)
{
    void* obj = BSTSingletonImplicit_ActorValue_QInstance(self);
    void* vtbl = self->vtable58;
    void* arg = *reinterpret_cast<void**>(static_cast<uint8_t*>(obj) + 0xd0);
    float f = reinterpret_cast<float(*)(void*, void*)>(*reinterpret_cast<void**>(static_cast<uint8_t*>(vtbl) + 8))(&self->vtable58, arg);
    uint32_t idx = static_cast<uint32_t>(Actor_GetLevel(self));
    float g = GamePlayFormulas_GetRequiredExperiencePoints(idx + 1);
    return f >= g;
}
}   // namespace ns_PlayerCharacter_IsReadyToLevelUp

// @f4 0x140ea1a70  game/ai/PlayerCharacter.cpp:6462
namespace ns_PlayerCharacter_BeginLevelUp {
struct Object;
struct PlayerCharacter;

struct Object
{
    uint8_t unknown000[0x68];
    uint8_t unknown068[0x70];
    void* unknown0d8;
};

struct PlayerCharacter
{
    void BeginLevelUp();

    uint8_t unknown000[0x338];
    uint8_t unknown338[0x8];
};

extern uint32_t BGSIncreaseLevelEvent_uiIndex;
Object* BSTSingletonImplicit_ActorValue_QInstance();
void TESActorBaseData_SetLevel(uint8_t*, uint16_t);  // SetFormComponentWord7 (src: f4decomp symbol map)
Object* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
void BGSIncreaseLevelEvent_ctor(uint8_t*, uint32_t);  // BGSIncreaseLevelEvent::BGSIncreaseLevelEvent (src: PDB 1.10.155)
uint32_t BGSStoryEventManager_AddEvent(Object*, uint32_t, uint8_t*);  // BGSStoryEventManager::AddEvent (src: PDB 1.10.155)
void nsLevelUpMenu_TriggerLevelUpSound();  // nsLevelUpMenu::TriggerLevelUpSound (src: PDB 1.10.155)
Object* Actor_GetActorBase(PlayerCharacter*);  // Actor::GetActorBase (src: PDB 1.10.155)
uint16_t Actor_GetLevel(PlayerCharacter*);  // Actor::GetLevel (src: PDB 1.10.155)
void ActorValueStorage_RemoveBaseActorValue(uint8_t*, void*);  // ActorValueStorage::RemoveBaseActorValue (src: PDB 1.10.155)
Object* LevelIncrease_QEventSource();  // LevelIncrease::`anonymous namespace'::QEventSource (src: PDB 1.10.155)
void BSTEventSource_LevelIncrease_Event_Notify(Object*, uint32_t*);
Object* BSAudioManager_QInstance();  // BSAudioManager::QInstance (src: PDB 1.10.155)
void BSAudioManager_Precache_char(Object*, char*, float, uint32_t);  // BSAudioManager::Precache (src: PDB 1.10.155)

// src: PDB 1.10.155 (function name, class names)
void PlayerCharacter::BeginLevelUp()
{
    uint16_t value;
    Object* object;
    uint8_t levelraiseevent[8];
    uint32_t index[2];

    value = Actor_GetLevel(this);
    value = value + 1;
    object = BSAudioManager_QInstance();
    BSAudioManager_Precache_char(object, "UILevelUp", 18.0, 0);
    BGSIncreaseLevelEvent_ctor(levelraiseevent, (uint32_t)value);
    object = BSTSingletonImplicit_BGSStoryEventManager_QInstance();
    BGSStoryEventManager_AddEvent(object, BGSIncreaseLevelEvent_uiIndex, levelraiseevent);
    index[0] = (uint32_t)value;
    object = LevelIncrease_QEventSource();
    BSTEventSource_LevelIncrease_Event_Notify(object, index);
    object = Actor_GetActorBase(this);
    TESActorBaseData_SetLevel(object->unknown068, value);
    object = BSTSingletonImplicit_ActorValue_QInstance();
    ActorValueStorage_RemoveBaseActorValue(this->unknown338, object->unknown0d8);
    nsLevelUpMenu_TriggerLevelUpSound();
}
}   // namespace ns_PlayerCharacter_BeginLevelUp

// @f4 0x140ea1b30  game/ai/PlayerCharacter.cpp:6484
namespace ns_PlayerCharacter_SetLevel {
class PlayerCharacter;
extern "C" void* Actor_GetActorBase(void* self);
extern "C" void TESActorBaseData_SetLevel(void* self, uint16_t value);
extern "C" void* BSTSingletonImplicit_ActorValue_QInstance();
extern "C" void ActorValueStorage_RemoveBaseActorValue(void* self, void* param);

extern "C" void PlayerCharacter_SetLevel(PlayerCharacter* self, uint16_t ausLevel)
{
    void* obj = Actor_GetActorBase(self);
    TESActorBaseData_SetLevel(reinterpret_cast<uint8_t*>(obj) + 0x68, ausLevel);
    void* global = BSTSingletonImplicit_ActorValue_QInstance();
    ActorValueStorage_RemoveBaseActorValue(reinterpret_cast<uint8_t*>(self) + 0x338, *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(global) + 0xD8));
}
}   // namespace ns_PlayerCharacter_SetLevel

// @f4 0x140ea1b80  game/ai/PlayerCharacter.cpp:6517
namespace ns_PlayerCharacter_FinishLevelUp {
class PlayerCharacter;
class ProcessLists;
class TESDataHandler;
class PlayerCharacter {
public:
    void FinishLevelUp();
};
class ProcessLists {
public:
    void InitActorLeveledItems();
};
class TESDataHandler {
public:
    void UpdateAutoCalcNPCs();
};

extern uint8_t * BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern uint8_t * BSTSingletonSDMBase_pinstanceS_TESDataHandler;
uint8_t * BSTSingletonImplicit_ActorValue_QInstance();

uint32_t ProcessLists_ForAllActors_CheckGetMatchesPCLevelVisitor(uint8_t *, uint8_t *);

// src: PC_PDB_2019 0x140ea1b80
void PlayerCharacter::FinishLevelUp()
{
    uint8_t *self = (uint8_t *)this;
    uint64_t v1;
    int64_t v2;
    uint64_t v3;
    uint8_t *instance;
    float v5;
    uint64_t visitor;

    ((TESDataHandler *)(BSTSingletonSDMBase_pinstanceS_TESDataHandler))->UpdateAutoCalcNPCs();
    ((ProcessLists *)(BSTSingletonSDMBase_pinstanceS_ProcessLists))->InitActorLeveledItems();
    ProcessLists_ForAllActors_CheckGetMatchesPCLevelVisitor(BSTSingletonSDMBase_pinstanceS_ProcessLists,(uint8_t *)(&visitor));
    instance = BSTSingletonImplicit_ActorValue_QInstance();
    v1 = *(uint64_t *)(instance + 0xd8);
    instance = BSTSingletonImplicit_ActorValue_QInstance();
    v2 = *(int64_t *)(self + 0x58);
    v3 = *(uint64_t *)(instance + 0xd8);
    v5 = (*(float (**)(uint8_t *, uint64_t, uint64_t))(v2 + 0x38))(self + 0x58,2,v1);
    (*(void (**)(uint8_t *, uint64_t, float))(v2 + 0x40))(self + 0x58,v3,-v5);
    instance = BSTSingletonImplicit_ActorValue_QInstance();
    v1 = *(uint64_t *)(instance + 8);
    instance = BSTSingletonImplicit_ActorValue_QInstance();
    v2 = *(int64_t *)(self + 0x58);
    v3 = *(uint64_t *)(instance + 8);
    v5 = (*(float (**)(uint8_t *, uint64_t, uint64_t))(v2 + 0x38))(self + 0x58,2,v1);
    (*(void (**)(uint8_t *, uint64_t, float))(v2 + 0x40))(self + 0x58,v3,-v5);
    instance = BSTSingletonImplicit_ActorValue_QInstance();
    v1 = *(uint64_t *)(instance + 0x240);
    instance = BSTSingletonImplicit_ActorValue_QInstance();
    v2 = *(int64_t *)(self + 0x58);
    v3 = *(uint64_t *)(instance + 0x240);
    v5 = (*(float (**)(uint8_t *, uint64_t, uint64_t))(v2 + 0x38))(self + 0x58,2,v1);
    (*(void (**)(uint8_t *, uint64_t, float))(v2 + 0x40))(self + 0x58,v3,-v5);
    *(uint32_t *)(self + 0xbd0) = 0;
    return;
}
}   // namespace ns_PlayerCharacter_FinishLevelUp

// @f4 0x140ea1d60  game/ai/PlayerCharacter.cpp:6574
namespace ns_PlayerCharacter_RaiseLevelTo {
class ActorValueInfo;
class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo&) const;
    virtual float GetPermanentActorValue(const ActorValueInfo&) const;
    virtual float GetBaseActorValue(const ActorValueInfo&) const;
    virtual void SetBaseActorValue(const ActorValueInfo&, float);
    virtual void ModBaseActorValue(const ActorValueInfo&, float);
};

class TESObjectREFR {
public:
    virtual ~TESObjectREFR();

private:
    unsigned char referenceData[0x50];
};

class Actor : public TESObjectREFR, public ActorValueOwner {
public:
    unsigned short GetLevel() const;

};

class PlayerCharacter : public Actor {
public:
    void RaiseLevelTo(unsigned int level);
    void SynchronizePlayerLevelAndExperience();
};

class ActorValue {
public:
    unsigned char precedingExperience[0xd0];
    ActorValueInfo* experience;
};


class ConsoleLog {
public:
    void PrintLine(const char* format, ...);
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;

namespace GamePlayFormulas {
float GetRequiredExperiencePoints(unsigned int level);
}

// src: PC_PDB_2019 0x140ea1d60
void PlayerCharacter::RaiseLevelTo(unsigned int aDesiredLevel)
{
    const unsigned int currentLevel = GetLevel();
    const float minimumXP = GamePlayFormulas::GetRequiredExperiencePoints(currentLevel);
    const float nextLevelXP = GamePlayFormulas::GetRequiredExperiencePoints(currentLevel + 1);
    const ActorValueInfo& experience = *BSTSingletonImplicit<ActorValue>::QInstance().experience;
    const float currentXP = GetActorValue(experience);
    if (!(currentXP >= minimumXP) || currentXP >= nextLevelXP) {
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("Fixing Experience/Level Mismatch.  Please see warnings.txt logfile for information.");
        SynchronizePlayerLevelAndExperience();
    }

    if (aDesiredLevel < currentLevel) {
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("Player Level is not changed.  Player is currently at level %u.  Level was requested to be changed to %u.   We do not support leveling the player down.", currentLevel, aDesiredLevel);
    } else if (aDesiredLevel == currentLevel) {
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("Player Level is not changed.  Player is already at the requested level of %u.", aDesiredLevel);
    } else {
        const float award = GamePlayFormulas::GetRequiredExperiencePoints(aDesiredLevel) - currentXP + 1.0f;
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("Current Level is %u, Current XP is %0.f", currentLevel, currentXP);
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("Awarding %0.f XP", award);
        const ActorValueInfo& experienceToAward = *BSTSingletonImplicit<ActorValue>::QInstance().experience;
        ModBaseActorValue(experienceToAward, award);
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("Player level has been raised from %u to %u", currentLevel, aDesiredLevel);
    }
}
}   // namespace ns_PlayerCharacter_RaiseLevelTo

// @f4 0x140ea1ed0  game/ai/PlayerCharacter.cpp:6626
namespace ns_PlayerCharacter_Resurrect {
struct PlayerCharacter;
struct Object2;
struct Object3;

class AIProcess;
struct PlayerCharacter
{
    virtual void vf0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void vf5();
    virtual void vf6();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void vf50();
    virtual void vf51();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void vf76();
    virtual void vf77();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void vf112();
    virtual void vf113();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    uint8_t pad8[0x2f8];
    void* pCurrentProcess;
};

struct Object2
{
    uint8_t pad0[0x30];
    int m30;
};

struct Object3
{
    uint8_t pad0[0x428];
    void* m428;
};

extern int MemoryManager_Instance_uiinitFence;
extern int hPlayer_2;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_ProcessLists;
void TESObjectREFR_InitAnimation(PlayerCharacter*);
int Actor_GetCurrentProcessType(PlayerCharacter*);
void Actor_Resurrect(PlayerCharacter*, int, int);
void* AIProcess_ctor(void*);
void* AIProcess_dtor(void*);
void* AIProcess_MoveToHigh(void*, PlayerCharacter*);
void* ProcessLists_RemoveReference(void*, void*, int);
void* MemoryManager_Allocate(void*, int, int, int);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void PlayerCharacter_Resurrect(PlayerCharacter* apArg1)
{
    void* value5 = apArg1->pCurrentProcess;
    if (apArg1->pCurrentProcess != 0)
    {
        void* value = apArg1->pCurrentProcess;
        AIProcess_dtor(apArg1->pCurrentProcess);
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value, 0);
        value5 = value;
    }
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result5 = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0xe8, 0, 0);
    void* value9 = result5;
    if (result5 != 0)
    {
        void* result6 = AIProcess_ctor(result5);
        value9 = result6;
    }
    apArg1->pCurrentProcess = value9;
    {
        int tmp;
        tmp = hPlayer_2;
        void* value10 = BSTSingletonSDMBase_pinstanceS_ProcessLists;
        int result7 = Actor_GetCurrentProcessType(apArg1);
        ProcessLists_RemoveReference(value10, &tmp, result7);
        AIProcess_MoveToHigh(apArg1->pCurrentProcess, apArg1);
        tmp = hPlayer_2;
        value10 = BSTSingletonSDMBase_pinstanceS_ProcessLists;
        int result10 = Actor_GetCurrentProcessType(apArg1);
        ProcessLists_RemoveReference(value10, &tmp, result10);
    }
    ((Object3*)apArg1)->m428;
    apArg1->InitHavok();
    Actor_Resurrect(apArg1, 0, 0);
    TESObjectREFR_InitAnimation(apArg1);
}
}   // namespace ns_PlayerCharacter_Resurrect

// @f4 0x140ea2000  game/ai/PlayerCharacter.cpp:6649
namespace ns_PlayerCharacter_ResetInventory {
class PlayerCharacter;
extern "C" __declspec(thread) uint32_t PlayerCharacter_ScopedInventoryChangeMessageContext_SuppressMessageCounter;
extern "C" void Actor_ResetInventory(void* self, char c);

void PlayerCharacter_ResetInventory(PlayerCharacter* self, bool abLeveledOnly)
{
    ++PlayerCharacter_ScopedInventoryChangeMessageContext_SuppressMessageCounter;
    Actor_ResetInventory(self, abLeveledOnly);
    --PlayerCharacter_ScopedInventoryChangeMessageContext_SuppressMessageCounter;
}
}   // namespace ns_PlayerCharacter_ResetInventory

// @f4 0x140ea2040  game/ai/PlayerCharacter.cpp:8234
namespace ns_PlayerCharacter_IsActorFollowingEscortingPlayer {
class Actor;
class TESBoundObject;

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    char referenceState[0xe0 - 0x30];
    TESBoundObject* pObjectReference;
};
extern unsigned int BSUntypedPointerHandle_21_5_hNull;
template<class T> class NiPointer;
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() throw() : iBits(BSUntypedPointerHandle_21_5_hNull) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) throw() : iBits(aRhs.iBits) {}
    unsigned int iBits;
};

template <class T, class Handle>
class BSPointerHandle : public Handle {
public:
};

template <class T>
class NiPointer {
public:
    NiPointer() throw() : m_pObject(nullptr) {}
    NiPointer(const NiPointer& rhs) throw() : m_pObject(rhs.m_pObject) { if (m_pObject) m_pObject->IncRefCount(); }
    ~NiPointer() throw()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }
    NiPointer& operator=(T* apObject) throw()
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }
    T* operator->() const throw() { return m_pObject; }
    operator T*() const throw() { return m_pObject; }
    T* m_pObject;
};

template <class Handle>
class BSPointerHandleManager {
public:
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};


extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut) throw();
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut) throw()
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}


class Actor;
class AIProcess;
class PackageTarget;
typedef BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > RefHandle;
struct PACKAGE_DATA {
    unsigned iPackFlags;
    unsigned char cPackType;
};
class TESPackage : public TESForm {
public:
    PACKAGE_DATA PackData;
    char packageState[0x40-0x28];
    PackageTarget* pPackTarg;
};
struct ActorPackage {
    char state[0x18];
    RefHandle hTarget;
};
class AIProcess {
public:
    char processLevels[0x18];
    ActorPackage CurrentPackage;
    bool GetEndAlarm() const throw();
    bool CheckforNewPackage(Actor*, bool) throw();
};
extern bool AIProcess_QTalkingtoPC(const AIProcess* self) throw();
extern TESPackage* AIProcess_GetPackageThatIsRunning_2(AIProcess* self) throw();
extern TESPackage* AIProcess_GetRunOncePackage_AIProcess_MiddleHigh_2(AIProcess* self) throw();
extern TESBoundObject* PackageTarget_GetTargObject(const PackageTarget* self) throw();
struct ReferenceMethods {
    void* preceding[192];
    bool (*IsDead)(const TESObjectREFR*, bool);
};
class Actor : public TESObjectREFR {
public:
    char actorState[0x130-0xe8];
    unsigned movementState;
    char actorValues[0x2d0-0x134];
    unsigned m_uFlags;
    char processState[0x300-0x2d4];
    AIProcess* pCurrentProcess;
    bool IsDead(bool abNotEssential) const {
        return (*reinterpret_cast<ReferenceMethods* const*>(this))->IsDead(this,abNotEssential);
    }
    bool IsDisabled() const { return (iFormFlags >> 11) & 1; }
    bool TestActorFlag(unsigned bit) const { return (m_uFlags >> bit) & 1; }
    bool IsFollowing(Actor*) throw();
    bool IsEscortingPlayer() throw();
    void EndInterruptPackage(bool) throw();
    TESPackage* GetPackageSetAsPcurrent() throw();
};
class PlayerCharacter : public Actor {
public:
    bool IsActorFollowingEscortingPlayer(Actor* apActor);
};
extern PlayerCharacter* pPlayer_2;
extern RefHandle hPlayer_2;
extern __declspec(thread) unsigned etMemContextS;
class MemoryContext {
public:
    unsigned previous;
    explicit MemoryContext(unsigned context) throw() : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContext() throw() { etMemContextS = previous; }
};
typedef BSPointerHandleManagerInterface<TESObjectREFR,HandleManager> RefManager;
// src: PC_PDB_2019 0x140ea2040
bool PlayerCharacter::IsActorFollowingEscortingPlayer(Actor* apActor)
{
    bool follows = false;
    if (!apActor->IsDead(false) && !apActor->IsDisabled() && !apActor->TestActorFlag(31) &&
        (apActor->movementState & 0x1e0000) != 0xc0000) {
        if (pCurrentProcess->GetEndAlarm() && !AIProcess_QTalkingtoPC(apActor->pCurrentProcess))
            apActor->EndInterruptPackage(false);
        TESPackage* running = AIProcess_GetPackageThatIsRunning_2(apActor->pCurrentProcess);
        TESPackage* runOnce = AIProcess_GetRunOncePackage_AIProcess_MiddleHigh_2(apActor->pCurrentProcess);
        if ((!runOnce || runOnce->PackData.cPackType != 32) && (!running || running->PackData.cPackType != 1))
            apActor->pCurrentProcess->CheckforNewPackage(apActor, true);
        TESPackage* current = apActor->GetPackageSetAsPcurrent();
        if (current) {
            MemoryContext scope(112);
            if (current->PackData.cPackType == 1 || current->PackData.cPackType == 7) {
                if (current->pPackTarg) {
                    NiPointer<TESObjectREFR> spref;
                    const RefHandle target = apActor->pCurrentProcess->CurrentPackage.hTarget;
                    RefManager::GetSmartPointer(target, spref);
                    if (!spref) {
                        TESBoundObject* object = PackageTarget_GetTargObject(current->pPackTarg);
                        if (object && object == pPlayer_2->pObjectReference) {
                            const RefHandle player = hPlayer_2;
                            RefManager::GetSmartPointer(player, spref);
                        }
                    }
                    if (spref == pPlayer_2) follows = !(current->PackData.iPackFlags & 0x10000);
                }
            } else {
                follows = apActor->IsFollowing(pPlayer_2) || apActor->IsEscortingPlayer();
            }
        }
    }
    return follows;
}
}   // namespace ns_PlayerCharacter_IsActorFollowingEscortingPlayer

// @f4 0x140ea2270  game/ai/PlayerCharacter.cpp:8216
namespace ns_PlayerCharacter_IsActorFollowingPlayer {
class AIProcess;
class Actor
{
public:
    virtual void v0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void v5();
    virtual void v6();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void v50();
    virtual void v51();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void v76();
    virtual void v77();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void v112();
    virtual void v113();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void v139();
    virtual void v140();
    virtual void GetFullyLoaded3D();
    virtual void Is3rdPersonVisible();
    virtual void PopulateGraphProjectsToLoad();
    virtual void GetTESModel();
    virtual void GetVisualsRace();
    virtual void GetPhysicsTransform();
    virtual void GetBoundMin();
    virtual void GetBoundMax();
    virtual void GetBehaviorRootNameOverrides();
    virtual void GetBehaviorRootNameReplacement();
    virtual void GetBehaviorRootData();
    virtual void OnHeadInitialized();
    virtual void InitNonNPCAnimation();
    virtual void CheckAndFixSkinAndBoneOrder();
    virtual void ModifyAnimationUpdateData();
    virtual void ShouldSaveAnimationOnUnloading();
    virtual void ShouldSaveAnimationOnSaving();
    virtual void ShouldPerformRevert();
    virtual void UpdateAnimation();
    virtual void CollectPickNodes();
    virtual void v161();
    virtual void v162();
    virtual void GetCurrentBiped();
    virtual void SetBiped();
    virtual void AttachWeapon();
    virtual void RemoveWeapon();
    virtual void CreateInventoryList();
    virtual void DestroyInventoryList();
    virtual void SetRunsInLow();
    virtual void SetObjectReference();
    virtual void MoveHavok();
    virtual void GetLinearVelocity();
    virtual void ApplyMovementDelta();
    virtual void SetActionComplete();
    virtual void SetMovementComplete();
    virtual void Disable();
    virtual void ResetInventory();
    virtual void GetCurrent3D();
    virtual void v179();
    virtual void v180();
    virtual void v181();
    virtual void v182();
    virtual void OnAddCellPerformQueueReference();
    virtual void DoMoveToHigh();
    virtual void TryMoveToMiddleLow();
    virtual void TryChangeSkyCellActorsProcessLevel();
    virtual void SetDisplayGeometry();
    virtual void TryUpdateActorLastSeenTime();
    virtual void SaveGameTest();
    virtual void GetSaveParentCell();
    virtual void SetParentCell();
    virtual bool Query600(int flag);
    char pad[0x10 - 8];
    uint32_t iFormFlags;
    char pad14[0x130 - 0x14];
    uint32_t flags130;
    char pad134[0x2d0 - 0x134];
    uint32_t m_uFlags;
    char pad2d4[0x300 - 0x2d4];
    AIProcess* pCurrentProcess;

    bool IsFlag10() const { return (iFormFlags >> 11) & 1; }
    bool IsFlag2d0() const { return (m_uFlags >> 31) & 1; }
};

extern uint32_t hPlayer_2;

bool Actor_IsWaiting(Actor* ref);
uint32_t* AIProcess_GetFollowTarget(void* process, uint32_t* out);

struct PlayerCharacter
{
    bool PlayerCharacter_IsActorFollowingPlayer(Actor* ref);
};

bool PlayerCharacter::PlayerCharacter_IsActorFollowingPlayer(Actor* apActor)
{
    bool result = false;
    if (!Actor_IsWaiting(apActor) && !apActor->Query600(0)
        && !apActor->IsFlag10()
        && !apActor->IsFlag2d0()
        && (apActor->flags130 & 0x1e0000) != 0xc0000) {
        uint32_t tmp;
        if (*AIProcess_GetFollowTarget(apActor->pCurrentProcess, &tmp) == hPlayer_2) {
            if (!Actor_IsWaiting(apActor))
                result = true;
        }
    }
    return result;
}
}   // namespace ns_PlayerCharacter_IsActorFollowingPlayer

// @f4 0x140ea2320  game/ai/PlayerCharacter.cpp:13690
namespace ns_PlayerCharacter_ModAwarePlayerTimer {
// PlayerCharacter_ModAwarePlayerTimer: passes the call on to the object held at +0x300.
// src: reasoned (name unknown)
struct AIProcess {
    uint64_t pMiddleLow;  // 00

    void AIProcess_ModAwarePlayerTimer();
};

struct PlayerCharacter {
    uint64_t unk00;  // 00
    uint64_t SourceFiles;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t pParentCell;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t data_pObjectReference;  // E0
    uint64_t unkE8;  // E8
    uint64_t pLoadedData;  // F0
    uint64_t pInventoryList;  // F8
    uint64_t spExtraList;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t pPostUpdateDispelList;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t mLock;  // 278
    uint64_t pSinksA_pBuffer;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t pPendingRegistersA_pBuffer;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t pPendingUnregistersA_pBuffer;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t pEditorLocForm;  // 2F0
    uint64_t pEditorLocation;  // 2F8
    AIProcess* inner;  // 300

    void PlayerCharacter_ModAwarePlayerTimer();
};

void PlayerCharacter::PlayerCharacter_ModAwarePlayerTimer()
{
    inner->AIProcess_ModAwarePlayerTimer();
}
}   // namespace ns_PlayerCharacter_ModAwarePlayerTimer

// @f4 0x140ea2340  game/ai/PlayerCharacter.cpp:13697
namespace ns_PlayerCharacter_GetPlayerAwareTimer {
// PlayerCharacter_GetPlayerAwareTimer: passes the call on to the object held at +0x300.
// src: reasoned (name unknown)
struct AIProcess {
    uint64_t pMiddleLow;  // 00

    void AIProcess_GetAwarePlayerTimer();
};

struct PlayerCharacter {
    uint64_t unk00;  // 00
    uint64_t SourceFiles;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t pParentCell;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t data_pObjectReference;  // E0
    uint64_t unkE8;  // E8
    uint64_t pLoadedData;  // F0
    uint64_t pInventoryList;  // F8
    uint64_t spExtraList;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t pPostUpdateDispelList;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t mLock;  // 278
    uint64_t pSinksA_pBuffer;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t pPendingRegistersA_pBuffer;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t pPendingUnregistersA_pBuffer;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t pEditorLocForm;  // 2F0
    uint64_t pEditorLocation;  // 2F8
    AIProcess* inner;  // 300

    void PlayerCharacter_GetPlayerAwareTimer();
};

void PlayerCharacter::PlayerCharacter_GetPlayerAwareTimer()
{
    inner->AIProcess_GetAwarePlayerTimer();
}
}   // namespace ns_PlayerCharacter_GetPlayerAwareTimer

// @f4 0x140ea2710  game/ai/PlayerCharacter.cpp:11518
#pragma push_macro("NIPOINT2_SPECIAL_MEMBERS")
namespace ns_PlayerCharacter_UpdateDialogueRotation {
#define NIPOINT2_SPECIAL_MEMBERS

inline NiPoint2 operator-(const NiPoint2& l, const NiPoint2& r)
{
    NiPoint2 v(l);
    v -= r;
    return v;
}
inline NiPoint2 operator*(const NiPoint2& p, float scale)
{
    NiPoint2 v(p);
    v.x *= scale;
    v.y *= scale;
    return v;
}
inline NiPoint2 operator+(const NiPoint2& l, const NiPoint2& r)
{
    NiPoint2 v(l);
    v.x += r.x;
    v.y += r.y;
    return v;
}

class EaseOutInterpolator;
class GetCurrentPositionFunctor;
template <class T, class Ease, class Position>
class BSTInterpolator
{
    friend class PlayerCharacter;
protected:
    float GetInterpolationValue();
};

// DialogueRotationInterp: the instance, endpoints, and completion flag.
extern BSTInterpolator<NiPoint2, EaseOutInterpolator, GetCurrentPositionFunctor> DialogueRotationInterp;
extern NiPoint2 DialogueRotationInterp_Start_x;
extern NiPoint2 DialogueRotationInterp_Finish_x;
extern bool DialogueRotationInterp_bFinished;

class TESCameraState
{
public:
    unsigned int QID() const
    {
        return *reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this) + 0x20);
    }
};
class PlayerCamera
{
    friend class PlayerCharacter;
    bool QCameraEquals(unsigned int state) const;
public:
    void ModFreeRotation(const NiPoint2& delta);
    void SetSittingRotation(float angle);
    float GetCameraHeading() const
    {
        return *reinterpret_cast<const float*>(reinterpret_cast<const char*>(this) + 0x194);
    }
    bool IsFreeRotation() const
    {
        const TESCameraState* state = CurrentState();
        return state ? state->QID() >= 8 : false;
    }
    const TESCameraState* CurrentState() const
    {
        return *reinterpret_cast<TESCameraState* const*>(reinterpret_cast<const char*>(this) + 0x28);
    }
};
class MenuTopicManager
{
public:
    void ResetInputLayer();
};
extern PlayerCamera* BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern MenuTopicManager* BSTSingletonSDMBase_pinstanceS_MenuTopicManager;

// Shared Actor layout; the following members are not declared in it yet.
extern float Actor_GetLooking(const Actor* actor);  // Actor::GetLooking
extern void Actor_SetHeading_float(Actor* actor, float heading);  // Actor::SetHeading
extern void Actor_SetLooking(Actor* actor, float looking);  // Actor::SetLooking

class PlayerCharacter : public Actor
{
public:
    void UpdateDialogueRotation();
    unsigned GetSitSleepState() const
    {
        typedef unsigned (*QueryState)(const ActorState*);
        // The sit/sleep query belongs to the movement base, whose slot 36
        // is unresolved in the shared declaration.
        const ActorState& state = *reinterpret_cast<const ActorState*>(
            reinterpret_cast<const char*>(this) + 0x128);
        return (*reinterpret_cast<QueryState* const*>(&state))[36](&state);
    }
    float GetHeading() const
    {
        typedef float (*QueryAngle)(const Actor*);
        return (*reinterpret_cast<QueryAngle* const*>(this))[199](this);
    }
};

// src: PC_PDB_2019 0x140ea2710
void PlayerCharacter::UpdateDialogueRotation()
{
    if (!DialogueRotationInterp_bFinished)
    {
        float fHeading = BSTSingletonSDMBase_pinstanceS_PlayerCamera->GetCameraHeading();
        Actor_GetLooking(this);

        float fInterpolation = DialogueRotationInterp.GetInterpolationValue();
        NiPoint2 diff;
        NiPoint2 start;
        diff = DialogueRotationInterp_Finish_x;
        start = DialogueRotationInterp_Start_x;
        diff = diff - start;
        diff = diff * fInterpolation;
        diff = diff + start;
        NiPoint2 newRotation = diff;

        if (GetSitSleepState() == 0)
        {
            Actor_SetHeading_float(this, diff.x);
            Actor_SetLooking(this, diff.y);
        }
        else if (BSTSingletonSDMBase_pinstanceS_PlayerCamera->QCameraEquals(0))
        {
            PlayerCamera* camera = BSTSingletonSDMBase_pinstanceS_PlayerCamera;
            camera->SetSittingRotation(diff.x - GetHeading());
            Actor_SetLooking(this, diff.y);
        }
        else
        {
            PlayerCamera* camera = BSTSingletonSDMBase_pinstanceS_PlayerCamera;
            if (camera->IsFreeRotation())
            {
                diff = newRotation;
                diff.x -= fHeading;
                diff.y = 0.0f;
                camera->ModFreeRotation(diff);
            }
        }
    }
    else
    {
        BSTSingletonSDMBase_pinstanceS_MenuTopicManager->ResetInputLayer();
    }
}
}   // namespace ns_PlayerCharacter_UpdateDialogueRotation
#pragma pop_macro("NIPOINT2_SPECIAL_MEMBERS")

// @f4 0x140ea38b0  game/ai/PlayerCharacter.cpp:11851
namespace ns_PlayerCharacter_StopDialogueCamera {
struct GameSettings;
extern GameSettings* BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern float fDialogueCameraResumeTime_uValue_str;
struct PlayerCharacter;
extern PlayerCharacter* pPlayer_2;

bool PlayerCamera_QCameraEquals(GameSettings* settings, uint32_t id);
void PlayerCamera_StopDialogueMode(GameSettings* settings, bool value);

struct ActorProcess;
void AIProcess_ClearDialogHeadTrackTarget(ActorProcess* process, PlayerCharacter* player, uint32_t flags);

struct Hud;
Hud* PlayerInDialogueChanged_QEventSource();
void BSTEventSource_PlayerInDialogueChanged_Event_Notify(Hud* hud, bool* flag);

struct PlayerControls {
    void PlayerCharacter_StopDialogueCamera(bool enable, bool silent);
    void Actor_ClearPath();

    uint8_t unk000[0x2d0];
    uint32_t flags;
    uint8_t unk2d4[0x2c];
    ActorProcess* process;
    uint8_t unk308[0xa84];
    float timer;
    uint8_t unkd90[0x64];
    uint8_t mode;
    uint8_t unkdf5[0xc];
    uint8_t unke01Low : 6;
    uint8_t enabled : 1;
    uint8_t unke01High : 1;
};

// Switches the control mode on or off.
void PlayerControls::PlayerCharacter_StopDialogueCamera(bool abConsiderResume, bool abSwitchingTo1stP) {
    if (!PlayerCamera_QCameraEquals(BSTSingletonSDMBase_pinstanceS_PlayerCamera, 0xc)) {
        return;
    }
    if (process) {
        AIProcess_ClearDialogHeadTrackTarget(process, pPlayer_2, 0);
    }
    if (abConsiderResume && !abSwitchingTo1stP) {
        timer = fDialogueCameraResumeTime_uValue_str;
    }
    this->enabled = abConsiderResume;
    PlayerCamera_StopDialogueMode(BSTSingletonSDMBase_pinstanceS_PlayerCamera, abSwitchingTo1stP);
    Actor_ClearPath();
    flags &= ~0x400000u;
    mode = 2;
    bool refresh = false;
    BSTEventSource_PlayerInDialogueChanged_Event_Notify(PlayerInDialogueChanged_QEventSource(), &refresh);
}
}   // namespace ns_PlayerCharacter_StopDialogueCamera

// @f4 0x140ea3990  game/ai/PlayerCharacter.cpp:11876
namespace ns_PlayerCharacter_StartDialogueCameraOrCenterOnTarget {

class TESFileArray;


template <unsigned int IndexBits, unsigned int GenerationBits> class BSUntypedPointerHandle {
    uint32_t value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle {
public:
    const uint32_t& GetNativeHandle() const { return value; }

private:
    uint32_t value;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    BSPointerHandle<TESObjectREFR> GetHandle();
};

struct SmartPtr {
    TESObjectREFR* object;
};

bool ResolveHandle(const uint32_t* handle, SmartPtr& result);

static void ResolveDialogueTarget(const uint32_t& handle, SmartPtr& result)
{
    result.object = nullptr;
    ResolveHandle(&handle, result);
}

class MenuTopicManager {
public:
    char beforeDialogueActor[0x14];
    BSPointerHandle<TESObjectREFR> dialogueActorHandle;
    char beforeDialogueRotation[0x56 - 0x18];
    bool bCenterOnDialogueTarget;
};

class PlayerCharacter {
public:
    void StartDialogueCameraOrCenterOnTarget(TESObjectREFR* target);
    void StartDialogueRotation(TESObjectREFR* target, bool force);
};

extern "C" MenuTopicManager* BSTSingletonSDMBase_pinstanceS_MenuTopicManager;
extern "C" PlayerCharacter* pPlayer_2;
extern "C" TESObjectREFR* pLastActivatedRef;

// src: PC_PDB_2019 0x140ea3990
void PlayerCharacter::StartDialogueCameraOrCenterOnTarget(TESObjectREFR* target)
{
    const uint32_t dialogueHandle = BSTSingletonSDMBase_pinstanceS_MenuTopicManager->dialogueActorHandle.GetNativeHandle();
    SmartPtr sptarget;
    ResolveDialogueTarget(dialogueHandle, sptarget);
    if (target) {
        SmartPtr explicitTarget;
        ResolveDialogueTarget(target->GetHandle().GetNativeHandle(), explicitTarget);
        if (sptarget.object != explicitTarget.object) {
            TESObjectREFR* oldTarget = sptarget.object;
            if (explicitTarget.object)
                explicitTarget.object->IncRefCount();
            sptarget.object = explicitTarget.object;
            if (oldTarget)
                oldTarget->DecRefCount();
        }
        if (explicitTarget.object)
            explicitTarget.object->DecRefCount();
    }
    if (TESObjectREFR* reference = sptarget.object) {
        pLastActivatedRef = reference;
        BSTSingletonSDMBase_pinstanceS_MenuTopicManager->bCenterOnDialogueTarget = true;
        pPlayer_2->StartDialogueRotation(reference, true);
        reference->DecRefCount();
    }
}
}   // namespace ns_PlayerCharacter_StartDialogueCameraOrCenterOnTarget

// @f4 0x140ea3ac0  game/ai/PlayerCharacter.cpp:3860
namespace ns_PlayerCharacter_QUpdatingDialogueRotation {
extern uint8_t DialogueRotationInterp_bFinished;

bool PlayerCharacter_QUpdatingDialogueRotation()
{
    return DialogueRotationInterp_bFinished == 0;
}
}   // namespace ns_PlayerCharacter_QUpdatingDialogueRotation

// @f4 0x140ea3ae0  game/ai/PlayerCharacter.cpp:11510
namespace ns_PlayerCharacter_StopRotation {

struct PlayerCamera
{
    char pad00[0x194];
    float fRotation;    // 0x194
};


extern PlayerCamera* BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern MenuTopicManager* BSTSingletonSDMBase_pinstanceS_MenuTopicManager;
extern uint64_t appTimer_uiLastTime;
extern NiPoint2 DialogueRotationInterp_Start_x;
extern NiPoint2 DialogueRotationInterp_Finish_x;
extern float DialogueRotationInterp_fStartTime;
extern bool DialogueRotationInterp_bFinished;
extern float DialogueRotationInterp_fDuration;


class PlayerCharacter : public Actor
{
public:
    void StopRotation();
};

// src: PC_PDB_2019 0x140ea3ae0
void PlayerCharacter::StopRotation()
{
    float yaw = BSTSingletonSDMBase_pinstanceS_PlayerCamera->fRotation;
    NiPoint2 currRotation(yaw, GetLooking());
    DialogueRotationInterp_Start_x = currRotation;
    DialogueRotationInterp_Finish_x = currRotation;
    DialogueRotationInterp_fStartTime = (float)appTimer_uiLastTime;
    DialogueRotationInterp_bFinished = false;
    DialogueRotationInterp_fDuration = 0.0f;
    BSTSingletonSDMBase_pinstanceS_MenuTopicManager->ResetInputLayer();
}
}   // namespace ns_PlayerCharacter_StopRotation

// @f4 0x140ea3b90  game/ai/PlayerCharacter.cpp:7119
// mov byte ptr [rip -> bGodMode], cl. // src: reasoned name

extern "C" { extern unsigned char bGodMode; }

void PlayerCharacter_SetGodMode(char v)
{
    bGodMode = v;
}

// @f4 0x140ea3ba0  game/ai/PlayerCharacter.cpp:7126
namespace ns_PlayerCharacter_IsGodMode {
struct DifficultyContext;

extern bool bGodMode;
extern DifficultyContext* pPlayer_2;
extern int32_t iDifficultySetting_G_uValue_str;
extern bool bStroud_uValue_str;

enum Difficulty
{
    VeryEasy = 0,
    DefaultSurvivalTier = 5,
    Survival = 6
};

inline int32_t EffectiveDifficulty(int32_t difficulty)
{
    if (!pPlayer_2)
    {
        return VeryEasy;
    }
    int32_t result = VeryEasy;
    if (difficulty > Survival)
    {
        result = Survival;
    }
    else if (difficulty >= VeryEasy)
    {
        result = difficulty;
    }
    if (result >= DefaultSurvivalTier)
    {
        result = DefaultSurvivalTier + (bStroud_uValue_str != false);
    }
    return result;
}

bool PlayerCharacter_IsGodMode()
{
    if (bGodMode && EffectiveDifficulty(iDifficultySetting_G_uValue_str) != Survival)
    {
        return true;
    }
    return false;
}
}   // namespace ns_PlayerCharacter_IsGodMode

// @f4 0x140ea3bf0  game/ai/PlayerCharacter.cpp:7137
// mov byte ptr [rip -> bImmortalMode], cl. // src: reasoned name

extern "C" { extern unsigned char bImmortalMode; }

void PlayerCharacter_SetImmortal(char v)
{
    bImmortalMode = v;
}

// @f4 0x140ea3c00  game/ai/PlayerCharacter.cpp:7144
namespace ns_PlayerCharacter_IsImmortal {
extern bool bImmortalMode;
extern void* pPlayer_2;
extern int iDifficultySetting_G_uValue_str;
extern bool bStroud_uValue_str;
bool PlayerCharacter_IsImmortal()
{
    if (!bImmortalMode) goto ret_false;
    if (!pPlayer_2) goto ret_true;
    int v = iDifficultySetting_G_uValue_str;
    int r = v;
    if (v > 6) goto compute_d;
    if (v < 0) goto ret_true;
    if (v < 5) goto compare_r;
compute_d:
    r = 5 + (bStroud_uValue_str != 0);
compare_r:
    if (r == 6) goto ret_false;
ret_true:
    return true;
ret_false:
    return false;
}
}   // namespace ns_PlayerCharacter_IsImmortal

// @f4 0x140ea3c50  game/ai/PlayerCharacter.cpp:7156
namespace ns_PlayerCharacter_IsInvulnerable {
extern bool bGodMode; // God mode.
extern int iDifficultySetting_G_uValue_str; // Configured difficulty.
extern bool bStroud_uValue_str; // Survival difficulty enabled.
extern float AITimer_fTimer; // Current AI time.

class MagicTarget
{
public:
    virtual bool IsInvulnerable() const;

private:
    char magicTargetData[0x18 - 8];
};

class Actor : public TESObjectREFR, public MagicTarget
{
public:
    bool GetGhost() const;

private:
    char remainingActorData[0x490 - 0x128];
};

class PlayerCharacter;
extern PlayerCharacter* pPlayer_2;

class PlayerCharacter : public Actor
{
public:
    bool IsInvulnerable() const override;

private:
    static bool IsGodMode()
    {
        if (bGodMode) {
            if (!pPlayer_2)
                return true;
            int difficulty = iDifficultySetting_G_uValue_str;
            if (difficulty <= 6) {
                if (difficulty < 0)
                    return true;
                if (difficulty >= 5)
                    difficulty = 5 + static_cast<int>(bStroud_uValue_str != false);
            } else {
                difficulty = 5 + static_cast<int>(bStroud_uValue_str != false);
            }
            if (difficulty != 6)
                return true;
        }
        return false;
    }

    char beforeInvulnerabilityEnd[0xa1c - 0x490];
    float invulnerabilityEndTime;
};

// src: PC_PDB_2019 0x140ea3c50
bool PlayerCharacter::IsInvulnerable() const
{
    return IsGodMode() || GetGhost() || invulnerabilityEndTime - AITimer_fTimer > 0.0f;
}
}   // namespace ns_PlayerCharacter_IsInvulnerable

// @f4 0x140ea3cd0  game/ai/PlayerCharacter.cpp:13704
namespace ns_PlayerCharacter_GetEyeHeading {
// src: RTTI
struct Actor;

class PlayerCharacter
{
public:
    virtual void unk00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void unk28();
    virtual void unk30();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void unk190();
    virtual void unk198();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void unk260();
    virtual void unk268();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void unk380();
    virtual void unk388();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void unk458();
    virtual void unk460();
    virtual void GetFullyLoaded3D();
    virtual bool Is3rdPersonVisible();
    virtual void PopulateGraphProjectsToLoad();
    virtual void GetTESModel();
    virtual void GetVisualsRace();
    virtual void GetPhysicsTransform();
    virtual void GetBoundMin();
    virtual void GetBoundMax();
    virtual void GetBehaviorRootNameOverrides();
    virtual void GetBehaviorRootNameReplacement();
    virtual void GetBehaviorRootData();
    virtual void OnHeadInitialized();
    virtual void InitNonNPCAnimation();
    virtual void CheckAndFixSkinAndBoneOrder();
    virtual void ModifyAnimationUpdateData();
    virtual void ShouldSaveAnimationOnUnloading();
    virtual void ShouldSaveAnimationOnSaving();
    virtual void ShouldPerformRevert();
    virtual void UpdateAnimation();
    virtual void CollectPickNodes();
    virtual void unk508();
    virtual void unk510();
    virtual void GetCurrentBiped();
    virtual void SetBiped();
    virtual void AttachWeapon();
    virtual void RemoveWeapon();
    virtual void CreateInventoryList();
    virtual void DestroyInventoryList();
    virtual void SetRunsInLow();
    virtual void SetObjectReference();
    virtual void MoveHavok();
    virtual void GetLinearVelocity();
    virtual void ApplyMovementDelta();
    virtual void SetActionComplete();
    virtual void SetMovementComplete();
    virtual void Disable();
    virtual void ResetInventory();
    virtual void GetCurrent3D();
    virtual void unk598();
    virtual void unk5a0();
    virtual void unk5a8();
    virtual void unk5b0();
    virtual void OnAddCellPerformQueueReference();
    virtual void DoMoveToHigh();
    virtual void TryMoveToMiddleLow();
    virtual void TryChangeSkyCellActorsProcessLevel();
    virtual void SetDisplayGeometry();
    virtual void TryUpdateActorLastSeenTime();
    virtual void SaveGameTest();
    virtual void GetSaveParentCell();
    virtual void SetParentCell();
    virtual void IsDead();
    virtual void ProcessInWater();
    virtual void ApplyCurrent();
    virtual void GetDecalGroup();
    virtual void InitDefaultWornImpl();
    virtual void HasKeywordHelper();
    virtual void PlayPickUpSound();
    virtual void GetHeading();
};

void Actor_GetEyeHeading(PlayerCharacter* actor);

void PlayerCharacter_GetEyeHeading(PlayerCharacter* actor)
{
    if (actor->Is3rdPersonVisible())
    {
        Actor_GetEyeHeading(actor);
        return;
    }
    actor->GetHeading();
}
}   // namespace ns_PlayerCharacter_GetEyeHeading

// @f4 0x140ea3d10  game/ai/PlayerCharacter.cpp:13713
namespace ns_PlayerCharacter_GetEyeAngles {
class PlayerCharacter;
void Actor_GetEyeAngles(PlayerCharacter* actor, float* first, float* second);  // the other way of getting both values
float Actor_GetLooking(PlayerCharacter* actor);                              // the second value

// src: RTTI (.?AVPlayerCharacter@@, an Actor); slots 142 and 199 used here
class PlayerCharacter {
public:
    virtual void Slot000();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Slot005();
    virtual void Slot006();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void Slot050();
    virtual void Slot051();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void Slot076();
    virtual void Slot077();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void Slot112();
    virtual void Slot113();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void Slot139();
    virtual void Slot140();
    virtual void GetFullyLoaded3D();
    virtual bool Is3rdPersonVisible();   // slot 142
    virtual void PopulateGraphProjectsToLoad();
    virtual void GetTESModel();
    virtual void GetVisualsRace();
    virtual void GetPhysicsTransform();
    virtual void GetBoundMin();
    virtual void GetBoundMax();
    virtual void GetBehaviorRootNameOverrides();
    virtual void GetBehaviorRootNameReplacement();
    virtual void GetBehaviorRootData();
    virtual void OnHeadInitialized();
    virtual void InitNonNPCAnimation();
    virtual void CheckAndFixSkinAndBoneOrder();
    virtual void ModifyAnimationUpdateData();
    virtual void ShouldSaveAnimationOnUnloading();
    virtual void ShouldSaveAnimationOnSaving();
    virtual void ShouldPerformRevert();
    virtual void UpdateAnimation();
    virtual void CollectPickNodes();
    virtual void Slot161();
    virtual void Slot162();
    virtual void GetCurrentBiped();
    virtual void SetBiped();
    virtual void AttachWeapon();
    virtual void RemoveWeapon();
    virtual void CreateInventoryList();
    virtual void DestroyInventoryList();
    virtual void SetRunsInLow();
    virtual void SetObjectReference();
    virtual void MoveHavok();
    virtual void GetLinearVelocity();
    virtual void ApplyMovementDelta();
    virtual void SetActionComplete();
    virtual void SetMovementComplete();
    virtual void Disable();
    virtual void ResetInventory();
    virtual void GetCurrent3D();
    virtual void Slot179();
    virtual void Slot180();
    virtual void Slot181();
    virtual void Slot182();
    virtual void OnAddCellPerformQueueReference();
    virtual void DoMoveToHigh();
    virtual void TryMoveToMiddleLow();
    virtual void TryChangeSkyCellActorsProcessLevel();
    virtual void SetDisplayGeometry();
    virtual void TryUpdateActorLastSeenTime();
    virtual void SaveGameTest();
    virtual void GetSaveParentCell();
    virtual void SetParentCell();
    virtual void IsDead();
    virtual void ProcessInWater();
    virtual void ApplyCurrent();
    virtual void GetDecalGroup();
    virtual void InitDefaultWornImpl();
    virtual void HasKeywordHelper();
    virtual void PlayPickUpSound();
    virtual float GetHeading();  // slot 199
};

// src: RTTI (slot 230 of PlayerCharacter's vtable); the function's name is not known. Fills the two values either
// through Actor_GetEyeAngles (when slot 142 says so) or from slot 199 and Actor_GetLooking.
void PlayerCharacter_GetEyeAngles(PlayerCharacter* player, float* arfEyeHeading, float* arfEyeLooking)
{
    if (player->Is3rdPersonVisible()) {
        Actor_GetEyeAngles(player, arfEyeHeading, arfEyeLooking);
    } else {
        *arfEyeHeading = player->GetHeading();
        *arfEyeLooking = Actor_GetLooking(player);
    }
}
}   // namespace ns_PlayerCharacter_GetEyeAngles

// @f4 0x140ea3d90  game/ai/PlayerCharacter.cpp:13728
namespace ns_PlayerCharacter_GetEyeVector {
extern void DirectX_XMScalarSinCos(float *sine, float *cosine, float radians);
extern const __m128 DirectX_g_XMIdentityR2, DirectX_g_XMIdentityR0, DirectX_g_XMNegateX, DirectX_g_XMNegateY;
struct RotationMatrix {
  __m128 x, y, z, w;
  static RotationMatrix aroundZ(float angle) {
    RotationMatrix matrix;
    float sinAngle, cosAngle;
    DirectX_XMScalarSinCos(&sinAngle, &cosAngle, angle);
    __m128 c = _mm_set_ss(cosAngle), s = _mm_set_ss(sinAngle);
    matrix.x = _mm_unpacklo_ps(c, s);
    matrix.y =
        _mm_mul_ps(_mm_shuffle_ps(matrix.x, matrix.x, 0xe1), DirectX_g_XMNegateX);
    matrix.z = DirectX_g_XMIdentityR2;
    matrix.w = _mm_set_ps(1, 0, 0, 0);
    return matrix;
  }
  static RotationMatrix aroundX(float angle) {
    RotationMatrix matrix;
    float sinAngle, cosAngle;
    DirectX_XMScalarSinCos(&sinAngle, &cosAngle, angle);
    __m128 c = _mm_set_ss(cosAngle), s = _mm_set_ss(sinAngle);
    matrix.x = DirectX_g_XMIdentityR0;
    matrix.y = _mm_shuffle_ps(c, s, 0xc3);
    matrix.z =
        _mm_mul_ps(_mm_shuffle_ps(matrix.y, matrix.y, 0xd8), DirectX_g_XMNegateY);
    matrix.w = _mm_set_ps(1, 0, 0, 0);
    return matrix;
  }
};

struct PackedRow {
  __m128 lanes;
  PackedRow() {}
  PackedRow(__m128 v) : lanes(v) {}
  template <int N> PackedRow splat() const {
    return _mm_shuffle_ps(lanes, lanes, _MM_SHUFFLE(N, N, N, N));
  }
};

struct NiMatrix3 {
  __declspec(align(16)) float rows[3][4];
};
struct CameraMatrix {
  PackedRow x, y, z;
  void set(const RotationMatrix &basis) {
    x = basis.x;
    y = basis.y;
    z = basis.z;
  }
  __m128 transform(PackedRow v) const {
    __m128 a[3] = {_mm_mul_ps(v.splat<0>().lanes, x.lanes),
                   _mm_mul_ps(v.splat<1>().lanes, y.lanes),
                   _mm_mul_ps(v.splat<2>().lanes, z.lanes)};
    return _mm_add_ps(_mm_add_ps(a[0], a[1]), a[2]);
  }
  NiMatrix3 operator*(const CameraMatrix &right) const {
    NiMatrix3 r;
    __m128 vx = right.transform(x);
    _mm_store_ps(r.rows[0], vx);
    __m128 vy = right.transform(y);
    _mm_store_ps(r.rows[1], vy);
    __m128 vz = right.transform(z);
    _mm_store_ps(r.rows[2], vz);
    return r;
  }
};

struct NiPoint3 {
  float x, y, z;
  NiPoint3 &operator+=(const NiPoint3 &v) {
    x += v.x;
    y += v.y;
    z += v.z;
    return *this;
  }
  void set(__m128 row) {
    x = row.m128_f32[0];
    y = row.m128_f32[1];
    z = row.m128_f32[2];
  }
  float Unitize();
};
struct PlayerCharacter;
struct PlayerMethods {
  void *operations[199];
  float (*heading)(PlayerCharacter *);
};
struct PlayerCharacter {
  PlayerMethods *methods;
  char formState[0xd0 - 8];
  NiPoint3 position;
  float Actor_GetLooking();
};
struct TESCameraState {
  char cameraState[32];
  unsigned uiID;
};
struct PlayerCamera {
  char cameraData[0x28];
  TESCameraState *state;
  bool offsetState() const { return state ? state->uiID >= 8 : false; }
  void Get1stPersonCameraPosition(NiPoint3 &result);
  void Get3rdPersonShoulderOffset(NiPoint3 &result, bool option);
};
extern PlayerCamera *BSTSingletonSDMBase_pinstanceS_PlayerCamera;
// src: REASONED, player camera origin and normalized forward direction.
void PlayerCharacter_GetEyeVector(PlayerCharacter *actor, NiPoint3 &aOrigin,
                   NiPoint3 &aDirection, bool abIncludeCameraOffset) {
  BSTSingletonSDMBase_pinstanceS_PlayerCamera->Get1stPersonCameraPosition(aOrigin);
  aOrigin += actor->position;
  if (abIncludeCameraOffset) {
    PlayerCamera *cam = BSTSingletonSDMBase_pinstanceS_PlayerCamera;
    if (cam->offsetState()) {
      NiPoint3 shoulderOffset;
      cam->Get3rdPersonShoulderOffset(shoulderOffset, false);
      aOrigin += shoulderOffset;
    }
  }
  CameraMatrix yaw;
  yaw.set(RotationMatrix::aroundZ(-actor->methods->heading(actor)));
  CameraMatrix pitch;
  pitch.set(RotationMatrix::aroundX(-actor->Actor_GetLooking()));
  NiMatrix3 rotation;
  rotation = pitch * yaw;
  __m128 f = _mm_load_ps(rotation.rows[1]);
  aDirection.set(f);
  aDirection.Unitize();
}
}   // namespace ns_PlayerCharacter_GetEyeVector

// @f4 0x140ea3fe0  game/ai/PlayerCharacter.cpp:15317
namespace ns_PlayerCharacter_AllowHitEffects {
struct GlobalSettings
{
    uint8_t unk00[0x1e0];
    uint32_t count1e0;
};

class MagicTarget;
struct ActiveEffect
{
    uint8_t unk00[0x58];
    MagicTarget* pTarget;
};

void* MagicTarget_GetTargetAsActor(void* object);

extern void* TESObjectREFR_pPlayerRefr;
extern GlobalSettings* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern int32_t iDeferredHitEffectCount;

bool PlayerCharacter_AllowHitEffects(const ActiveEffect& arEffect)
{
    void* target = MagicTarget_GetTargetAsActor(arEffect.pTarget);
    if (target == 0 || target != TESObjectREFR_pPlayerRefr)
        return true;
    if (BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->count1e0 <= 0)
        return true;
    if (iDeferredHitEffectCount < 0)
        return true;
    bool result = iDeferredHitEffectCount == 0;
    iDeferredHitEffectCount++;
    return result;
}
}   // namespace ns_PlayerCharacter_AllowHitEffects

// @f4 0x140ea41a0  game/ai/PlayerCharacter.cpp:14268
namespace ns_PlayerCharacter_OnQuestCompleted {

class TESQuest
{
public:
    float QCompletionXP() const;
    bool QShowsCompletion() const { return ((usFlags >> 5) & 1) != 0; }
    char pad000[0xf4];
    unsigned short usFlags;   // +0xf4
};

void SendHUDMessage_DisplayQuestComplete(TESQuest* apQuest, void* apData);

class Actor
{
public:
    void RewardExperience(float afExperience, bool abDirect, TESObjectREFR* apTarget, TESObjectWEAP* apWeapon);
};

struct QuestCompleteData { int iUnk0; int iUnk4; int iUnk8; int iUnkC; bool bPending; };

class PlayerCharacter : public Actor
{
public:
    void OnQuestCompleted(TESQuest& arQuest);
    char pad000[0xde0];
    QuestCompleteData kQuestCompleteData;   // +0xde0
    char padDF4[0x8];
    unsigned char bFlag0 : 1;
    unsigned char bQuestCompleting : 1;     // +0xdfc bit 1
};

// src: PC_PDB_2019 0x140ea41a0
void PlayerCharacter::OnQuestCompleted(TESQuest& arQuest)
{
    float fExperience = arQuest.QCompletionXP();
    if (!arQuest.QShowsCompletion())
    {
        RewardExperience(fExperience, false, 0, 0);
        return;
    }
    QuestCompleteData& rData = kQuestCompleteData;
    bQuestCompleting = true;
    RewardExperience(fExperience, false, 0, 0);
    SendHUDMessage_DisplayQuestComplete(&arQuest, &rData);
    bQuestCompleting = false;
    if (rData.bPending)
        rData.bPending = false;
}
}   // namespace ns_PlayerCharacter_OnQuestCompleted

// @f4 0x140ea4a70  game/ai/PlayerCharacter.cpp:7502
namespace ns_PlayerCharacter_HasActiveQuests {
// src: PC_PDB_2019 (TESQuest: QUEST_DATA at 0xf0, quest type byte at 0xf7)
enum QUEST_TYPE
{
    QTYPE_NONE = 0,
    QTYPE_MAINQUEST = 1,
    QTYPE_BROTHERHOOD = 2,
    QTYPE_INSTITUTE = 3,
    QTYPE_MINUTEMEN = 4,
    QTYPE_RAILROAD = 5,
    QTYPE_MISCELLANEOUS = 6
};

class TESQuest
{
public:
    bool GetActive() const;

    unsigned char unknown000[0xf0];
    QUEST_DATA data;
};

class BGSQuestObjective
{
public:
    unsigned char unknown000[8];
    TESQuest* pOwnerQuest;
};

enum QUEST_OBJECTIVE_STATE
{
    QOS_DORMANT = 0,
    QOS_DISPLAYED = 1,
    QOS_COMPLETED = 2,
    QOS_COMPLETED_DISPLAYED = 3,
    QOS_FAILED = 4,
    QOS_FAILED_DISPLAYED = 5
};

class BGSInstancedQuestObjective
{
public:
    BGSQuestObjective* pObjective;
    unsigned int uiInstanceID;
    QUEST_OBJECTIVE_STATE eInstanceState;

    TESQuest* GetOwnerQuest() const { return pObjective->pOwnerQuest; }

    bool QDisplayed() const
    {
        return eInstanceState == QOS_DISPLAYED || eInstanceState == QOS_COMPLETED_DISPLAYED || eInstanceState == QOS_FAILED_DISPLAYED;
    }

    bool QCompleted() const
    {
        return eInstanceState == QOS_COMPLETED || eInstanceState == QOS_COMPLETED_DISPLAYED;
    }

    bool QFailed() const
    {
        return eInstanceState == QOS_FAILED || eInstanceState == QOS_FAILED_DISPLAYED;
    }
};

// src: PC_PDB_2019 (PlayerCharacter, 3600 bytes: listObjectives at 0x7d8)
class PlayerCharacter
{
public:
    bool HasActiveQuests() const;

    unsigned char unknown000[0x7d8];
    BSTArray<BGSInstancedQuestObjective, BSTArrayHeapAllocator> listObjectives;
    unsigned char unknown7f0[0xe10 - 0x7f0];
};

// Returns true if any instanced objective belongs to an active quest (for miscellaneous quests, requiring an active displayed objective).
// src: PC_PDB_2019 0x140ea4a70
bool PlayerCharacter::HasActiveQuests() const
{
    bool bHasActiveQuests = false;
    const BGSInstancedQuestObjective* iter = listObjectives.size == 0 ? 0 : static_cast<const BGSInstancedQuestObjective*>(listObjectives.data);
    const BGSInstancedQuestObjective* iterEnd = listObjectives.size == 0 ? 0 : static_cast<const BGSInstancedQuestObjective*>(listObjectives.data) + listObjectives.size;
    for (; iter != iterEnd; ++iter)
    {
        if (iter->GetOwnerQuest()->GetActive() &&
            (iter->GetOwnerQuest()->data.ucQuestType != QTYPE_MISCELLANEOUS ||
             (iter->QDisplayed() && !iter->QCompleted() && !iter->QFailed())))
        {
            bHasActiveQuests = true;
        }
    }
    return bHasActiveQuests;
}
}   // namespace ns_PlayerCharacter_HasActiveQuests

// @f4 0x140ea4cf0  game/ai/PlayerCharacter.cpp:7413
namespace ns_PlayerCharacter_GetQuestTargetArray {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock();
    }
    ~LockGuard() {
        if (target) {
            target->Unlock();
        }
    }
    BSSpinLock* target;
};

struct PlayerCharacter {
    uint8_t unk00[0x630];
    BSSpinLock lock;
    uint8_t unk638[0x1c0];
    uint8_t sub7f8[8];
    bool GetQuestTargetArray(void* a, void* b);
};

extern "C" bool BSTScatterTableBase_GetAtImpl_QuestTargetArray(void* sub, void* a, void* b);

bool PlayerCharacter::GetQuestTargetArray(void* arQuest, void* arpOutArray) {
    LockGuard guard(&lock);
    return BSTScatterTableBase_GetAtImpl_QuestTargetArray(sub7f8, arQuest, arpOutArray);
}
}   // namespace ns_PlayerCharacter_GetQuestTargetArray

// @f4 0x140ea4d70  game/ai/PlayerCharacter.cpp:7400
namespace ns_PlayerCharacter_RemoveQuestObjectives {
// addr: 0x140ea4d70
// src: public symbol name, PC_PDB_2019 0x140ea4d70
// PlayerCharacter::RemoveQuestObjectives
//
// Drops every tracked objective instance that belongs to the given quest.

struct BGSQuestObjective
{
    char pad00[8];
    void* pQuest;                               // 08
};

// One tracked objective instance, 0x10 bytes.
struct BGSInstancedQuestObjective
{
    BGSQuestObjective* pObjective;    // 00
    uint32_t uiInstanceID;                      // 08
};

struct TESQuest;

class QuestObjectiveArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        iterator(QuestObjectiveArray& arArray, uint32_t auiIndex)
        {
            BGSInstancedQuestObjective* pResult = arArray.size == 0 ? 0 : (BGSInstancedQuestObjective*)arArray.data + auiIndex;
            pItem = pResult;
        }
        ~iterator() {}

        bool operator!=(const iterator& arRHS) const { return pItem != arRHS.pItem; }
        iterator& operator++() { ++pItem; return *this; }
        BGSInstancedQuestObjective* operator->() const { return pItem; }

        BGSInstancedQuestObjective* pItem;
    };

    // BSTArray::Remove, single element
    void Remove(uint32_t auiIndex)
    {
        if (size == 1)
        {
            if (data)
            {
                size = 0;
            }
        }
        else
        {
            MoveItems(data, auiIndex, auiIndex + 1, size - auiIndex - 1, sizeof(BGSInstancedQuestObjective));
            --size;
        }
    }
};

class PlayerCharacter
{
public:
    void PlayerCharacter_RemoveQuestObjectives(TESQuest* apQuest);

    char pad00[0x7d8];
    QuestObjectiveArray listObjectives;   // 7d8
};

void PlayerCharacter::PlayerCharacter_RemoveQuestObjectives(TESQuest* apQuest)
{
    QuestObjectiveArray& rArray = listObjectives;
    QuestObjectiveArray::iterator iter(rArray, 0);
    while (true && iter != QuestObjectiveArray::iterator(rArray, rArray.size))
    {
        if (iter->pObjective->pQuest == apQuest)
        {
            uint32_t uiIndex = (uint32_t)(iter.pItem - (BGSInstancedQuestObjective*)rArray.data);
            rArray.Remove(uiIndex);
            iter = QuestObjectiveArray::iterator(rArray, uiIndex);
        }
        else
        {
            ++iter;
        }
    }
}
}   // namespace ns_PlayerCharacter_RemoveQuestObjectives

// @f4 0x140ea5cc0  game/ai/PlayerCharacter.cpp:6746
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_PlayerCharacter_UpdateScenegraph {
#define NIPOINT3COPY_SPECIAL_MEMBERS

class PlayerCamera;
// The camera call passes the offset by reference immediately after the camera pointer.
extern void PlayerCamera_Get3rdPersonRootOffset(PlayerCamera *self, NiPoint3 &arOffset);
extern PlayerCamera *BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern __declspec(thread) unsigned etMemContextS;
class NiCamera;
class NiUpdateData {
public:
  float fTime;
  NiCamera *pCamera;
  unsigned Flags, RenderObjects, FadeNodeDepth;
  NiUpdateData(float time) : fTime(time), pCamera(0), Flags(0x101), RenderObjects(0), FadeNodeDepth(0) {}
};

static inline void copyRow(NiPoint4 &dest, const NiPoint4 &src) {
  dest.m_pt[0] = src.m_pt[0];
  dest.m_pt[1] = src.m_pt[1];
  dest.m_pt[2] = src.m_pt[2];
  dest.m_pt[3] = src.m_pt[3];
}

static inline void copyRotation(NiMatrix3 &dest, const NiMatrix3 &src) {
  for (int i = 0; i < 3; ++i)
    copyRow(dest.m_pEntry[i], src.m_pEntry[i]);
}

class NiNode;
class NiAVObject {
public:
  virtual ~NiAVObject();
  virtual void DeleteThis();
  virtual const void *GetRTTI() const;
  virtual void *IsFadeNode();
  virtual NiNode *IsNode();
  char objectData[0x28 - 8];
  NiNode *m_pkParent;
  NiTransform m_kLocal;
  void SetLocalTransform(const NiTransform &transform) {
    copyRotation(m_kLocal.m_Rotate, transform.m_Rotate);
    m_kLocal.m_Translate = transform.m_Translate;
    m_kLocal.m_fScale = transform.m_fScale;
  }
  void Update(NiUpdateData &arData);
  char worldState[0xb0];
};

template <class T> class NiPointer {
public:
  T *m_pObject;
  T *operator->() const { return m_pObject; }
  operator T *() const { return m_pObject; }
};

class NiNode : public NiAVObject {
public:
  NiTObjectArray<NiPointer<NiAVObject>> m_children;
  NiAVObject *GetAt(unsigned i) const {
    static_assert(offsetof(NiAVObject, m_kLocal) == 0x30, "local transform");
    static_assert(offsetof(NiNode, m_children.m_pBase) == 0x128, "children");
    static_assert(offsetof(NiNode, m_children.m_usSize) == 0x132, "child count");
    return m_children.m_usSize > i ? m_children.m_pBase[i].m_pObject : 0;
  }
};

class BSSceneGraph : public NiNode {
public:
  NiPointer<NiCamera> spCamera;
};
extern NiPointer<BSSceneGraph> Main_spWorldRoot;
extern float fCellAppTime, appTimer_fDelta;
extern bool Actor_ShouldBeRagdolled(const Actor *self);
namespace FootIKUtils {
bool ApplyFootIKErrorFeedback(Actor &arActor);
}
extern NiCamera *DrawWorld_Q1stPersonCamera();
class BSAudioManager {
public:
  void SetLocationOverride(const NiAVObject *apAVObj, const NiPoint3A &arLoc);
};
class BSAudio : public BSAudioManager {};
extern BSAudio &BSAudioManager_QInstance();

static __forceinline void UpdateRoot(NiAVObject *root, NiCamera *camera) {
  unsigned previous = etMemContextS;
  etMemContextS = 102;
  NiUpdateData update(fCellAppTime);
  update.pCamera = camera;
  root->Update(update);
  etMemContextS = previous;
}

class PlayerCharacter;
struct PlayerMethods {
  void *beforeUpdate[108];
  void (*updateAnimation)(PlayerCharacter *, float);
  void *referenceMethods[30];
  NiAVObject *(*Get3D)(PlayerCharacter *, bool);
  void *actorMethods[158];
  void (*updateRoot)(PlayerCharacter *);
};
// The movement query returns a full integer at slot 36.
struct StateMethods {
  void *movementMethods[36];
  unsigned (*GetSitSleepState)(const ActorState &);
};
// The state call adjusts the player address unconditionally across the first two bases.
struct ActorBases {
  TESObjectREFR reference;
  MagicTarget magic;
  ActorState state;
};
class PlayerCharacter : public Actor {
public:
  const PlayerMethods *methods() const { return *reinterpret_cast<const PlayerMethods *const *>(this); }
  void UpdateScenegraph();
};

// src: PC_PDB_2019 0x140ea5cc0
void PlayerCharacter::UpdateScenegraph() {
  const ActorState &state = reinterpret_cast<const ActorBases *>(this)->state;
  const StateMethods *movement = *reinterpret_cast<const StateMethods *const *>(&state);
  if (movement->GetSitSleepState(state) == 0 && !Actor_ShouldBeRagdolled(this))
    FootIKUtils::ApplyFootIKErrorFeedback(*this);
  methods()->updateRoot(this);
  NiAVObject *root = methods()->Get3D(this, false);
  if (root) {
    NiPoint3 rootOffset;
    PlayerCamera_Get3rdPersonRootOffset(BSTSingletonSDMBase_pinstanceS_PlayerCamera, rootOffset);
    NiTransform localTrans;
    struct PackedTransform {
      __m128 row[4];
    } rows;
    rows.row[0] = _mm_load_ps(root->m_kLocal.m_Rotate.m_pEntry[0].m_pt);
    rows.row[1] = _mm_load_ps(root->m_kLocal.m_Rotate.m_pEntry[1].m_pt);
    rows.row[2] = _mm_load_ps(root->m_kLocal.m_Rotate.m_pEntry[2].m_pt);
    // Q14: Initialize scale between the basis and translation loads.
    localTrans.m_fScale = 1.0f;
    rows.row[3] = _mm_load_ps(&root->m_kLocal.m_Translate.x);
    _mm_store_ps(localTrans.m_Rotate.m_pEntry[0].m_pt, rows.row[0]);
    _mm_store_ps(localTrans.m_Rotate.m_pEntry[1].m_pt, rows.row[1]);
    _mm_store_ps(localTrans.m_Rotate.m_pEntry[2].m_pt, rows.row[2]);
    _mm_store_ps(&localTrans.m_Translate.x, rows.row[3]);
    rootOffset = localTrans.m_Rotate * rootOffset;
    localTrans.m_Translate.x += rootOffset.x;
    localTrans.m_Translate.y += rootOffset.y;
    localTrans.m_Translate.z += rootOffset.z;
    root->SetLocalTransform(localTrans);
    UpdateRoot(root, Main_spWorldRoot->spCamera);
    localTrans.m_Translate.x -= rootOffset.x;
    localTrans.m_Translate.y -= rootOffset.y;
    localTrans.m_Translate.z -= rootOffset.z;
    root->SetLocalTransform(localTrans);
  }
  root = methods()->Get3D(this, true);
  if (root)
    UpdateRoot(root, DrawWorld_Q1stPersonCamera());
  methods()->updateAnimation(this, appTimer_fDelta);
  if (root) {
    NiAVObject *child = 0;
    NiNode *node = root->IsNode();
    if (node)
      child = node->GetAt(0);
    BSAudioManager_QInstance().SetLocationOverride(root, data.Location);
    BSAudioManager_QInstance().SetLocationOverride(child ? child : root, data.Location);
  }
}
}   // namespace ns_PlayerCharacter_UpdateScenegraph
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

// @f4 0x140ea61b0  game/ai/PlayerCharacter.cpp:6720
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace ns_PlayerCharacter_Update3rdPSceneGraph {
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

// The camera call passes the offset by reference immediately after the camera pointer.
extern void PlayerCamera_Get3rdPersonRootOffset(PlayerCamera *self, NiPoint3 &arOffset);
extern PlayerCamera *BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern __declspec(thread) unsigned etMemContextS;
class NiUpdateData {
public:
  float fTime;
  NiCamera *pCamera;
  unsigned Flags, RenderObjects, FadeNodeDepth;
  NiUpdateData() : fTime(0.0f), pCamera(0), Flags(0x800), RenderObjects(0), FadeNodeDepth(0) {}
};

static inline void copyRow(NiPoint4 &dest, const NiPoint4 &src) {
  dest.m_pt[0] = src.m_pt[0];
  dest.m_pt[1] = src.m_pt[1];
  dest.m_pt[2] = src.m_pt[2];
  dest.m_pt[3] = src.m_pt[3];
}

static inline void copyRotation(NiMatrix3 &dest, const NiMatrix3 &src) {
  for (int i = 0; i < 3; ++i)
    copyRow(dest.m_pEntry[i], src.m_pEntry[i]);
}

class NiAVObject {
public:
  char objectState[0x30];
  NiTransform m_kLocal;
  void SetLocalTransform(const NiTransform &transform) {
    copyRotation(m_kLocal.m_Rotate, transform.m_Rotate);
    m_kLocal.m_Translate = transform.m_Translate;
    m_kLocal.m_fScale = transform.m_fScale;
  }
  void Update(NiUpdateData &arData);
};

extern NiPointer<BSSceneGraph> Main_spWorldRoot;
struct RefMethods {
  void *beforeGet3D[139];
  NiAVObject *(*Get3D)(TESObjectREFR *, bool);
};
class PlayerCharacter : public Actor {
public:
  void Update3rdPSceneGraph();
};

// src: PC_PDB_2019 0x140ea61b0
void PlayerCharacter::Update3rdPSceneGraph() {
  const RefMethods *methods = *reinterpret_cast<const RefMethods *const *>(this);
  NiAVObject *root = methods->Get3D(this, false);
  if (root) {
    NiPoint3 rootOffset;
    PlayerCamera_Get3rdPersonRootOffset(BSTSingletonSDMBase_pinstanceS_PlayerCamera, rootOffset);
    NiTransform localTrans;
    struct PackedTransform {
      __m128 row[4];
    } rows;
    rows.row[0] = _mm_load_ps(root->m_kLocal.m_Rotate.m_pEntry[0].m_pt);
    rows.row[1] = _mm_load_ps(root->m_kLocal.m_Rotate.m_pEntry[1].m_pt);
    rows.row[2] = _mm_load_ps(root->m_kLocal.m_Rotate.m_pEntry[2].m_pt);
    // Q14: Initialize scale between the basis and translation loads.
    localTrans.m_fScale = 1.0f;
    rows.row[3] = _mm_load_ps(&root->m_kLocal.m_Translate.x);
    _mm_store_ps(localTrans.m_Rotate.m_pEntry[0].m_pt, rows.row[0]);
    _mm_store_ps(localTrans.m_Rotate.m_pEntry[1].m_pt, rows.row[1]);
    _mm_store_ps(localTrans.m_Rotate.m_pEntry[2].m_pt, rows.row[2]);
    _mm_store_ps(&localTrans.m_Translate.x, rows.row[3]);
    rootOffset = localTrans.m_Rotate * rootOffset;
    localTrans.m_Translate += rootOffset;
    root->SetLocalTransform(localTrans);
    {
      unsigned previous = etMemContextS;
      etMemContextS = 102;
      NiUpdateData updateData;
      updateData.pCamera = Main_spWorldRoot->spCamera;
      root->Update(updateData);
      etMemContextS = previous;
    }
    localTrans.m_Translate -= rootOffset;
    root->SetLocalTransform(localTrans);
  }
}
}   // namespace ns_PlayerCharacter_Update3rdPSceneGraph
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")

// @f4 0x140ea6590  game/ai/PlayerCharacter.cpp:6795
void PerkUtilities_UpdateGrenadeTrajectory();

void PlayerCharacter_UpdateMainThread(void)
{
    PerkUtilities_UpdateGrenadeTrajectory();
    return;
}

// @f4 0x140ea65a0  game/ai/PlayerCharacter.cpp:5602
namespace ns_PlayerCharacter_PopulateGraphProjectsToLoad {
class NiAVObject;
class PlayerCharacter;
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    int m10; // +0x10
    uint8_t pad14[0x4];
    unsigned char m18; // +0x18
};

struct StackObj30
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
void* BSTArray_BSStaticStringT_260_BSScrapArrayAllocator_Add_BSFixedString(void*, void*);
unsigned char AnimationSystemUtils_GetPotentialFirstPersonProject(void*, void*);
unsigned char Actor_PopulateGraphProjectsToLoad(void*, void*, void*);
void* BGSAnimationSystemUtils_GetProjectForActor(void*);
void* BSTArrayBase_SetAllocSize(void*, void*, int, int, int);
void* BSFixedString_ctor(void*);
void* BSFixedString_dtor(void*);

int PlayerCharacter_PopulateGraphProjectsToLoad(void* apArg1, void* ap3D, Object* apArg3)
{
    StackObj30 tmp;
    int tmp2;
    tmp.m8 = apArg3;
    int value = apArg3->m10;
    tmp.m0 = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    BSTArrayBase_SetAllocSize(&apArg3->m18, &tmp, value, 2, 0x118);
    unsigned char result2 = Actor_PopulateGraphProjectsToLoad(apArg1, ap3D, apArg3);
    BSFixedString_ctor(&tmp2);
    void* result4 = BGSAnimationSystemUtils_GetProjectForActor(apArg1);
    unsigned char result5 = AnimationSystemUtils_GetPotentialFirstPersonProject(result4, &tmp2);
    unsigned char value8 = result2;
    if (result5 != 0)
    {
        BSTArray_BSStaticStringT_260_BSScrapArrayAllocator_Add_BSFixedString(apArg3, &tmp2);
        value8 = 1;
    }
    BSFixedString_dtor(&tmp2);
    return value8;
}
}   // namespace ns_PlayerCharacter_PopulateGraphProjectsToLoad

// @f4 0x140ea6650  game/ai/PlayerCharacter.cpp:5686
namespace ns_PlayerCharacter_Get1stPersonSkeletonModelName {
class TESObjectREFR;
namespace BGSAnimationSystemUtils { char const * GetProjectForActor(Actor const &); }
bool PlayerCharacter_Get1stPersonSkeletonModelName(uint8_t *self,uint8_t *a1);
class TESObjectREFR {
public:
    char const * GetModel() const;
};

extern uint8_t * strPlayerCharacterBehavior1stPGraphPathAddition_uValue_str;
bool BSStringT_char_260_FixedLengthMemoryManagementPol_Set(uint8_t *, char *, uint64_t);

uint8_t BSFixedString_ctor(uint8_t *);
uint64_t BSFixedString_ctor_char(uint8_t *, char *);
void BSFixedString_dtor(uint8_t *);
uint8_t * BSFixedString_operator_assign_2(uint8_t *, uint8_t *);
bool FilePathUtilities_Join(char *, char *, uint8_t *);
bool FilePathUtilities_SplitPath(char *, uint8_t *, uint8_t *);
bool FilePathUtilities_NormPath(char *, uint8_t *, bool);

bool PlayerCharacter_Get1stPersonSkeletonModelName(uint8_t *self,uint8_t *arSkeletonModelName)
{
    bool v1;
    int stricmp;
    char *v3;
    uint64_t v4;
    uint8_t *v5;
    char *v6;
    bool v7;
    uint64_t home_18;
    uint64_t projectName;
    struct { uint8_t f0[264]; char *f1; uint32_t f2; } modelName;
    struct { uint8_t f0[264]; char *f1; uint32_t f2; } thirdModelName;
    struct { uint8_t f0[264]; char *f1; uint32_t f2; } graphRootPath;
    struct { uint8_t f0[264]; char *f1; uint32_t f2; } temp;

    v7 = false;
    v3 = ((char *)(((TESObjectREFR *)(self))->GetModel()));
    thirdModelName.f1 = (char *)0x0;
    thirdModelName.f2 = 0;
    BSStringT_char_260_FixedLengthMemoryManagementPol_Set(thirdModelName.f0,v3,0);
    graphRootPath.f1 = (char *)0x0;
    graphRootPath.f2 = 0;
    temp.f1 = (char *)0x0;
    temp.f2 = 0;
    if (thirdModelName.f1 != (char *)0x0) {
        _strlwr_s(thirdModelName.f1,(int64_t)(int)((thirdModelName.f2 & 0xffff) + 1));
    }
    BSFixedString_ctor((uint8_t *)(&projectName));
    if ((uint16_t)thirdModelName.f2 == 0xffff) {
        v4 = strlen(thirdModelName.f1);
    }
    else {
        v4 = (uint64_t)(uint16_t)thirdModelName.f2;
    }
    if ((int)v4 != 0) {
        v3 = ((char *)(BGSAnimationSystemUtils::GetProjectForActor(*(Actor const *)(self))));
        v1 = FilePathUtilities_SplitPath(v3,graphRootPath.f0,temp.f0);
        if (v1) {
            if (graphRootPath.f1 != (char *)0x0) {
                _strlwr_s(graphRootPath.f1,(int64_t)(int)((graphRootPath.f2 & 0xffff) + 1));
            }
            modelName.f1 = (char *)0x0;
            modelName.f2 = 0;
            v1 = true;
            do {
                v3 = "";
                if (thirdModelName.f1 != (char *)0x0) {
                    v3 = thirdModelName.f1;
                }
                v6 = "";
                if (graphRootPath.f1 != (char *)0x0) {
                    v6 = graphRootPath.f1;
                }
                if (v3 != (char *)0x0) {
                    stricmp = _stricmp(v6,v3);
                    if (stricmp == 0) {
LAB:
                        if (v1 != false) {
                            v3 = "";
                            if (modelName.f1 != (char *)0x0) {
                                v3 = modelName.f1;
                            }
                            FilePathUtilities_Join((char *)(strPlayerCharacterBehavior1stPGraphPathAddition_uValue_str),v3,modelName.f0);
                            v3 = "";
                            if (modelName.f1 != (char *)0x0) {
                                v3 = modelName.f1;
                            }
                            v6 = "";
                            if (graphRootPath.f1 != (char *)0x0) {
                                v6 = graphRootPath.f1;
                            }
                            FilePathUtilities_Join(v6,v3,modelName.f0);
                            v3 = "";
                            if (modelName.f1 != (char *)0x0) {
                                v3 = modelName.f1;
                            }
                            FilePathUtilities_NormPath(v3,modelName.f0,true);
                            v3 = "";
                            if (modelName.f1 != (char *)0x0) {
                                v3 = modelName.f1;
                            }
                            v5 = (uint8_t *)BSFixedString_ctor_char((uint8_t *)(&home_18),v3);
                            BSFixedString_operator_assign_2(arSkeletonModelName,v5);
                            BSFixedString_dtor((uint8_t *)(&home_18));
                            v7 = true;
                        }
                        break;
                    }
                }
                else {
                    if (graphRootPath.f1 == (char *)0x0) goto LAB;
                }
                if (v1 == false) break;
                v3 = "";
                if (thirdModelName.f1 != (char *)0x0) {
                    v3 = thirdModelName.f1;
                }
                v1 = FilePathUtilities_SplitPath(v3,thirdModelName.f0,temp.f0);
                if (v1) {
                    if ((uint16_t)modelName.f2 == 0xffff) {
                        v4 = strlen(modelName.f1);
                    }
                    else {
                        v4 = (uint64_t)(uint16_t)modelName.f2;
                    }
                    if ((int)v4 == 0) {
                        v3 = "";
                        if (temp.f1 != (char *)0x0) {
                            v3 = temp.f1;
                        }
                        BSStringT_char_260_FixedLengthMemoryManagementPol_Set(modelName.f0,v3,0);
                    }
                    else {
                        v3 = "";
                        if (modelName.f1 != (char *)0x0) {
                            v3 = modelName.f1;
                        }
                        v6 = "";
                        if (temp.f1 != (char *)0x0) {
                            v6 = temp.f1;
                        }
                        FilePathUtilities_Join(v6,v3,modelName.f0);
                    }
                }
            } while(true);
        }
    }
    BSFixedString_dtor((uint8_t *)(&projectName));
    return v7;
}
}   // namespace ns_PlayerCharacter_Get1stPersonSkeletonModelName

// @f4 0x140ea6940  game/ai/PlayerCharacter.cpp:5727
void AnimationSystemUtils_GetPotentialFirstPersonProject(void*, void*);
void* BGSAnimationSystemUtils_GetProjectForActor(void*, void*);

void PlayerCharacter_Get1stPersonGraphName(void* apArg1, void* apArg2)
{
    void* result = BGSAnimationSystemUtils_GetProjectForActor(apArg1, apArg2);
    AnimationSystemUtils_GetPotentialFirstPersonProject(result, apArg2);
}

// @f4 0x140ea6970  game/ai/PlayerCharacter.cpp:7738
namespace ns_PlayerCharacter_ResetPlayerGreetFlag {
struct PlayerCharacter;

struct PlayerCharacter
{
	char pad00[0xb94];
	unsigned int fGreetTimer;
	char padb98[0x265];
	unsigned char udfd;
    void ResetPlayerGreetFlag();
};

void PlayerCharacter::ResetPlayerGreetFlag()
{
	udfd = udfd & 0xef;
	fGreetTimer = 0;
}
}   // namespace ns_PlayerCharacter_ResetPlayerGreetFlag

// @f4 0x140ea6990  game/ai/PlayerCharacter.cpp:7743
extern float real_40a00000;

void PlayerCharacter_CheckPlayerGreetFlag(uint64_t self)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(self + 0xdfd);
    if ((static_cast<uint8_t>(static_cast<uint32_t>(value1)) & 16) == 0) {
        return;
    }
    const float value2 = real_40a00000;
    const float value3 = *reinterpret_cast<const float*>(self + 0xb94);
    if (value2 >= value3) {
        return;
    }
    *reinterpret_cast<uint32_t*>(self + 0xb94) = 0;
    *reinterpret_cast<uint8_t*>(self + 0xdfd) = (static_cast<uint8_t>(static_cast<uint32_t>(value1)) & 0xef);
    return;
}

// @f4 0x140ea69d0  game/ai/PlayerCharacter.cpp:7750
namespace ns_PlayerCharacter_ModPlayerGreetTimer {
extern float appTimer_fDelta;

void PlayerCharacter_ModPlayerGreetTimer(uint64_t self)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(self + 0xdfd);
    if (!((value1 & 16) == 0)) {
        const float value2 = appTimer_fDelta;
        const float value3 = *reinterpret_cast<const float*>(self + 0xb94);
        *reinterpret_cast<float*>(self + 0xb94) = (value2 + value3);
    }
}
}   // namespace ns_PlayerCharacter_ModPlayerGreetTimer

// @f4 0x140ea6a00  game/ai/PlayerCharacter.cpp:13873
namespace ns_PlayerCharacter_GetCanForceGreet {

namespace InterfaceStrings
{
    const BSFixedString& QVATSMenu() throw();
}


class MenuTopicManager
{
public:
    bool IsCraftingMenuOpen() throw();
    char pad00[0x4c];
    bool flag4c;            // 0x4c
};

extern UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern MenuTopicManager* BSTSingletonSDMBase_pinstanceS_MenuTopicManager;

struct NiRefObject
{
    virtual void v0();
    virtual void DeleteThis();
    volatile long count;
};

struct Reference
{
    char pad00[0x20];
    NiRefObject handleRefObject;
};

struct SmartPtr
{
    Reference* ptr;
};

bool ResolveHandle(const uint32_t* handle, SmartPtr& out);
uint32_t* AIProcess_GetCurrentFurnitureHandle(void* process, uint32_t* out);

class Actor
{
public:
    virtual void Slot000();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Slot005();
    virtual void Slot006();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void Slot050();
    virtual void Slot051();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void Slot076();
    virtual void Slot077();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void Slot112();
    virtual void Slot113();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void Slot139();
    virtual void Slot140();
    virtual void GetFullyLoaded3D();
    virtual void Is3rdPersonVisible();
    virtual void PopulateGraphProjectsToLoad();
    virtual void GetTESModel();
    virtual void GetVisualsRace();
    virtual void GetPhysicsTransform();
    virtual void GetBoundMin();
    virtual void GetBoundMax();
    virtual void GetBehaviorRootNameOverrides();
    virtual void GetBehaviorRootNameReplacement();
    virtual void GetBehaviorRootData();
    virtual void OnHeadInitialized();
    virtual void InitNonNPCAnimation();
    virtual void CheckAndFixSkinAndBoneOrder();
    virtual void ModifyAnimationUpdateData();
    virtual void ShouldSaveAnimationOnUnloading();
    virtual void ShouldSaveAnimationOnSaving();
    virtual void ShouldPerformRevert();
    virtual void UpdateAnimation();
    virtual void CollectPickNodes();
    virtual void Slot161();
    virtual void Slot162();
    virtual void GetCurrentBiped();
    virtual void SetBiped();
    virtual void AttachWeapon();
    virtual void RemoveWeapon();
    virtual void CreateInventoryList();
    virtual void DestroyInventoryList();
    virtual void SetRunsInLow();
    virtual void SetObjectReference();
    virtual void MoveHavok();
    virtual void GetLinearVelocity();
    virtual void ApplyMovementDelta();
    virtual void SetActionComplete();
    virtual void SetMovementComplete();
    virtual void Disable();
    virtual void ResetInventory();
    virtual void GetCurrent3D();
    virtual void Slot179();
    virtual void Slot180();
    virtual void Slot181();
    virtual void Slot182();
    virtual void OnAddCellPerformQueueReference();
    virtual void DoMoveToHigh();
    virtual void TryMoveToMiddleLow();
    virtual void TryChangeSkyCellActorsProcessLevel();
    virtual void SetDisplayGeometry();
    virtual void TryUpdateActorLastSeenTime();
    virtual void SaveGameTest();
    virtual void GetSaveParentCell();
    virtual void SetParentCell();
    virtual void IsDead();
    virtual void ProcessInWater();
    virtual void ApplyCurrent();
    virtual void GetDecalGroup();
    virtual void InitDefaultWornImpl();
    virtual void HasKeywordHelper();
    virtual void PlayPickUpSound();
    virtual void GetHeading();
    virtual void SetAvoidanceDisabled();
    virtual void DrawWeaponMagicHands();
    virtual void SetPosition();
    virtual void KillDying();
    virtual void Resurrect();
    virtual void PutActorInChairBedQuick();
    virtual void PutActorOnMountQuick();
    virtual void Update();
    virtual void UpdateNoAI();
    virtual void UpdateMotionDrivenState();
    virtual void UpdateCharacterControllerSimulationSettings();
    virtual void PotentiallyFixRagdollState();
    virtual void UpdateNonRenderSafe();
    virtual void ShouldHandleEquipNow();
    virtual void SetCrimeGoldValue();
    virtual void ModCrimeGoldValue();
    virtual void RemoveCrimeGoldValue();
    virtual void GetCrimeGoldValue();
    virtual void GoToPrison();
    virtual void ServePrisonTime();
    virtual void PayFine();
    virtual void GetCurrentEyeLevel();
    virtual void SetInDialoguewithPlayer();
    virtual bool GetCannibal();
    virtual void SetCannibal();
    virtual bool GetVampireFeed();
    bool IsAlarmed();

    char pad08[0x2d0 - 8];
    uint32_t flags2d0;      // 0x2d0
    char pad2d4[0x300 - 0x2d4];
    AIProcess* process;          // 0x300
};

class PlayerCharacter : public Actor
{
public:
    bool GetCanForceGreet();
};

// src: PC_PDB_2019 0x140ea6a00
bool PlayerCharacter::GetCanForceGreet()
{
    bool result = false;
    uint32_t tmp;
    const uint32_t* handle = AIProcess_GetCurrentFurnitureHandle(process, &tmp);
    SmartPtr spfur;
    spfur.ptr = 0;
    ResolveHandle(handle, spfur);
    UI* ui = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
    if ((!ui->GetMenuOpen(InterfaceStrings::QVATSMenu())
         && !BSTSingletonSDMBase_pinstanceS_MenuTopicManager->IsCraftingMenuOpen()
         && !GetVampireFeed()
         && !GetCannibal()
         && BSTSingletonSDMBase_pinstanceS_MenuTopicManager->flag4c == false)
        || ((bool)((flags2d0 >> 30) & 1) && IsAlarmed()))
    {
        result = true;
    }
    if (spfur.ptr)
    {
        NiRefObject* o = &spfur.ptr->handleRefObject;
        if (((_InterlockedExchangeAdd(&o->count, -1) - 1) & 0x3ff) == 0)
            o->DeleteThis();
    }
    return result;
}
}   // namespace ns_PlayerCharacter_GetCanForceGreet

// @f4 0x140ea6b30  game/ai/PlayerCharacter.cpp:7875
// Answers whether the flag at offset 0xcf0 is set.
bool PlayerCharacter_IsAMurderer(const char* object)
{
    return object[0xcf0] != 0;
}

// @f4 0x140ea6b50  game/ai/PlayerCharacter.cpp:7879
namespace ns_PlayerCharacter_SetIsAMurderer {
// The object whose counter and flag are updated.
struct PlayerCharacter
{
    unsigned char pad[0xbf0];
    volatile uint32_t count;  // 0xbf0
    unsigned char pad2[0xfc];
    volatile uint8_t flag;    // 0xcf0
};

// Marks the flag and counts one more.
extern "C" void PlayerCharacter_SetIsAMurderer(PlayerCharacter* self)
{
    self->flag = 1;
    ++self->count;
}
}   // namespace ns_PlayerCharacter_SetIsAMurderer

// @f4 0x140ea6b70  game/ai/PlayerCharacter.cpp:7888
namespace ns_PlayerCharacter_HasBeenAttacked {
struct PlayerCharacter
{
	char pad00[0xdfd];
	unsigned char ucLow : 5;
	unsigned char ucField : 1;
};

bool PlayerCharacter_HasBeenAttacked(PlayerCharacter* apThis)
{
	return apThis->ucField;
}
}   // namespace ns_PlayerCharacter_HasBeenAttacked

// @f4 0x140ea6b90  game/ai/PlayerCharacter.cpp:7895
extern "C" void PlayerCharacter_SetBeenAttacked(void* rcx, uint32_t edx)
{
    uint8_t* target = (uint8_t*)rcx + 0xdfd;

    uint32_t check = edx;
    uint8_t bit = static_cast<uint8_t>(check & 1);
    uint8_t shifted = static_cast<uint8_t>(bit << 5);

    *target = (*target & 0xdf) | shifted;
}

// @f4 0x140ea71a0  game/ai/PlayerCharacter.cpp:7523
namespace ns_PlayerCharacter_QPlayerMarkerTrackingRef {
extern unsigned int BSUntypedPointerHandle_21_5_hNull;


template <unsigned int UI_BITS, unsigned int UI_GEN_BITS>
class BSUntypedPointerHandle {
public:
    unsigned int m_uiHandle;

    BSUntypedPointerHandle() : m_uiHandle(BSUntypedPointerHandle_21_5_hNull) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : m_uiHandle(arOther.m_uiHandle) {}
};


template <class T, class ManagerT = HandleManager>
class BSPointerHandleManagerInterface {
public:
    static BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > CreateHandle(T* apObject);
};

class TESObjectREFR {
public:
    uint64_t m_ullVtable;
    uint64_t m_ullFormPad08;
    uint64_t m_ullFormPad10;
    uint64_t m_ullFormPad18;
    uint64_t m_ullFormPad20;
    unsigned int m_uiFlags;

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > CreateRefHandle() {
        if (this && (m_uiFlags & 0x3FF) == 0) {
            return BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >();
        }
        return BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(this);
    }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t auiIndex) {
        return reinterpret_cast<T*>(data)[auiIndex];
    }
};

class TeleportPath {
public:
    uint64_t m_ullUnk00;
    uint64_t m_ullUnk08;
    uint64_t m_ullUnk10;
    BSTArray<TESObjectREFR*, BSTArrayHeapAllocator> DoorsA;
};

class Actor {
public:
    uint64_t m_ullUnk[376];
};

class PlayerCharacter : public Actor {
public:
    float fSitHeadingDelta;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hPlayerMapMarker;
    TeleportPath* pPlayerMarkerPath;

    // src: PC_PDB_2019 0x140ea71a0
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > QPlayerMarkerTrackingRef() const;
};

// src: PC_PDB_2019 0x140ea71a0
BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > PlayerCharacter::QPlayerMarkerTrackingRef() const {
    return (pPlayerMarkerPath && pPlayerMarkerPath->DoorsA.size > 0)
        ? pPlayerMarkerPath->DoorsA[0]->CreateRefHandle()
        : hPlayerMapMarker;
}
}   // namespace ns_PlayerCharacter_QPlayerMarkerTrackingRef

// @f4 0x140ea7220  game/ai/PlayerCharacter.cpp:7583
namespace ns_PlayerCharacter_SetPlayerMapMarker {
struct PlayerCharacter;

struct Memberbc4_Object
{
	char data[0x4];
};

struct Memberbc8_Object
{
	char data[0x8];
};

struct PlayerCharacter
{
	char pad00[0xbc4];
	Memberbc4_Object hPlayerMapMarker;
	Memberbc8_Object kbc8;
    void SetPlayerMapMarker(unsigned __int64 auiArg1, unsigned __int64 auiArg2);
};

void SetMapMarkerHelper(unsigned __int64, unsigned __int64, void*, void*);

void PlayerCharacter::SetPlayerMapMarker(unsigned __int64 aLocation, unsigned __int64 apSpace)
{
	SetMapMarkerHelper(aLocation, apSpace, &hPlayerMapMarker, &kbc8);
}
}   // namespace ns_PlayerCharacter_SetPlayerMapMarker

// @f4 0x140ea7250  game/ai/PlayerCharacter.cpp:7589
namespace ns_PlayerCharacter_RemovePlayerMapMarker {
class TeleportPath
{
public:
    void Clear();
};

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << INDEX_BITS) - 1,
        AGE_MASK = ((1u << AGE_BITS) - 1) << INDEX_BITS,
        IN_USE_BIT = 1u << (INDEX_BITS + AGE_BITS)
    };

    BSUntypedPointerHandle() : uiHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& ahHandle) : uiHandle(ahHandle.uiHandle) {}
    BSUntypedPointerHandle& operator=(const BSUntypedPointerHandle& ahHandle)
    {
        uiHandle = ahHandle.uiHandle;
        return *this;
    }

    uint32_t uiHandle;   // name is a guess
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};


// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    uint32_t uiBits;             // +00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
extern const BSPointerHandle<TESObjectREFR> BSUntypedPointerHandle_21_5_hNull;   // the null handle

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static void Destroy(BSPointerHandle<T>& ahHandle);

    // Inline in the engine header; the game keeps one out-of-line copy of it.
    static bool IsValid(const BSPointerHandle<T>& ahHandle)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiIndex = ahHandle.uiHandle & Handle::INDEX_MASK;
        HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
        if (!(rEntry.uiBits & Handle::IN_USE_BIT) || ((ahHandle.uiHandle ^ rEntry.uiBits) & Handle::AGE_MASK) != 0)
            return false;
        return (rEntry.pObject->m_uiRefCount >> 11) == uiIndex;
    }
};

namespace CustomMarkerUpdate { struct Event {}; }

template <class Event>
class BSTEventSource
{
public:
    void Notify(const Event& akEvent);
};

// CustomMarkerUpdate::`anonymous namespace'::QEventSource in the symbols (no bound decorated name).
BSTEventSource<CustomMarkerUpdate::Event>* CustomMarkerUpdate_QEventSource();

class PlayerCharacter
{
public:
    void RemovePlayerMapMarker();

    // Partial layout: the members before 0xBC4 are placeholders (meaning unknown).
    uint64_t uiUnknown0, uiUnknown8, uiUnknown10, uiUnknown18, uiUnknown20, uiUnknown28;
    uint64_t uiUnknown30, uiUnknown38, uiUnknown40, uiUnknown48, uiUnknown50, uiUnknown58;
    uint64_t uiUnknown60, uiUnknown68, uiUnknown70, uiUnknown78, uiUnknown80, uiUnknown88;
    uint64_t uiUnknown90, uiUnknown98, uiUnknownA0, uiUnknownA8, uiUnknownB0, uiUnknownB8;
    uint64_t uiUnknownC0, uiUnknownC8, uiUnknownD0, uiUnknownD8, uiUnknownE0, uiUnknownE8;
    uint64_t uiUnknownF0, uiUnknownF8, uiUnknown100, uiUnknown108, uiUnknown110, uiUnknown118;
    uint64_t uiUnknown120, uiUnknown128, uiUnknown130, uiUnknown138, uiUnknown140, uiUnknown148;
    uint64_t uiUnknown150, uiUnknown158, uiUnknown160, uiUnknown168, uiUnknown170, uiUnknown178;
    uint64_t uiUnknown180, uiUnknown188, uiUnknown190, uiUnknown198, uiUnknown1A0, uiUnknown1A8;
    uint64_t uiUnknown1B0, uiUnknown1B8, uiUnknown1C0, uiUnknown1C8, uiUnknown1D0, uiUnknown1D8;
    uint64_t uiUnknown1E0, uiUnknown1E8, uiUnknown1F0, uiUnknown1F8, uiUnknown200, uiUnknown208;
    uint64_t uiUnknown210, uiUnknown218, uiUnknown220, uiUnknown228, uiUnknown230, uiUnknown238;
    uint64_t uiUnknown240, uiUnknown248, uiUnknown250, uiUnknown258, uiUnknown260, uiUnknown268;
    uint64_t uiUnknown270, uiUnknown278, uiUnknown280, uiUnknown288, uiUnknown290, uiUnknown298;
    uint64_t uiUnknown2A0, uiUnknown2A8, uiUnknown2B0, uiUnknown2B8, uiUnknown2C0, uiUnknown2C8;
    uint64_t uiUnknown2D0, uiUnknown2D8, uiUnknown2E0, uiUnknown2E8, uiUnknown2F0, uiUnknown2F8;
    uint64_t uiUnknown300, uiUnknown308, uiUnknown310, uiUnknown318, uiUnknown320, uiUnknown328;
    uint64_t uiUnknown330, uiUnknown338, uiUnknown340, uiUnknown348, uiUnknown350, uiUnknown358;
    uint64_t uiUnknown360, uiUnknown368, uiUnknown370, uiUnknown378, uiUnknown380, uiUnknown388;
    uint64_t uiUnknown390, uiUnknown398, uiUnknown3A0, uiUnknown3A8, uiUnknown3B0, uiUnknown3B8;
    uint64_t uiUnknown3C0, uiUnknown3C8, uiUnknown3D0, uiUnknown3D8, uiUnknown3E0, uiUnknown3E8;
    uint64_t uiUnknown3F0, uiUnknown3F8, uiUnknown400, uiUnknown408, uiUnknown410, uiUnknown418;
    uint64_t uiUnknown420, uiUnknown428, uiUnknown430, uiUnknown438, uiUnknown440, uiUnknown448;
    uint64_t uiUnknown450, uiUnknown458, uiUnknown460, uiUnknown468, uiUnknown470, uiUnknown478;
    uint64_t uiUnknown480, uiUnknown488, uiUnknown490, uiUnknown498, uiUnknown4A0, uiUnknown4A8;
    uint64_t uiUnknown4B0, uiUnknown4B8, uiUnknown4C0, uiUnknown4C8, uiUnknown4D0, uiUnknown4D8;
    uint64_t uiUnknown4E0, uiUnknown4E8, uiUnknown4F0, uiUnknown4F8, uiUnknown500, uiUnknown508;
    uint64_t uiUnknown510, uiUnknown518, uiUnknown520, uiUnknown528, uiUnknown530, uiUnknown538;
    uint64_t uiUnknown540, uiUnknown548, uiUnknown550, uiUnknown558, uiUnknown560, uiUnknown568;
    uint64_t uiUnknown570, uiUnknown578, uiUnknown580, uiUnknown588, uiUnknown590, uiUnknown598;
    uint64_t uiUnknown5A0, uiUnknown5A8, uiUnknown5B0, uiUnknown5B8, uiUnknown5C0, uiUnknown5C8;
    uint64_t uiUnknown5D0, uiUnknown5D8, uiUnknown5E0, uiUnknown5E8, uiUnknown5F0, uiUnknown5F8;
    uint64_t uiUnknown600, uiUnknown608, uiUnknown610, uiUnknown618, uiUnknown620, uiUnknown628;
    uint64_t uiUnknown630, uiUnknown638, uiUnknown640, uiUnknown648, uiUnknown650, uiUnknown658;
    uint64_t uiUnknown660, uiUnknown668, uiUnknown670, uiUnknown678, uiUnknown680, uiUnknown688;
    uint64_t uiUnknown690, uiUnknown698, uiUnknown6A0, uiUnknown6A8, uiUnknown6B0, uiUnknown6B8;
    uint64_t uiUnknown6C0, uiUnknown6C8, uiUnknown6D0, uiUnknown6D8, uiUnknown6E0, uiUnknown6E8;
    uint64_t uiUnknown6F0, uiUnknown6F8, uiUnknown700, uiUnknown708, uiUnknown710, uiUnknown718;
    uint64_t uiUnknown720, uiUnknown728, uiUnknown730, uiUnknown738, uiUnknown740, uiUnknown748;
    uint64_t uiUnknown750, uiUnknown758, uiUnknown760, uiUnknown768, uiUnknown770, uiUnknown778;
    uint64_t uiUnknown780, uiUnknown788, uiUnknown790, uiUnknown798, uiUnknown7A0, uiUnknown7A8;
    uint64_t uiUnknown7B0, uiUnknown7B8, uiUnknown7C0, uiUnknown7C8, uiUnknown7D0, uiUnknown7D8;
    uint64_t uiUnknown7E0, uiUnknown7E8, uiUnknown7F0, uiUnknown7F8, uiUnknown800, uiUnknown808;
    uint64_t uiUnknown810, uiUnknown818, uiUnknown820, uiUnknown828, uiUnknown830, uiUnknown838;
    uint64_t uiUnknown840, uiUnknown848, uiUnknown850, uiUnknown858, uiUnknown860, uiUnknown868;
    uint64_t uiUnknown870, uiUnknown878, uiUnknown880, uiUnknown888, uiUnknown890, uiUnknown898;
    uint64_t uiUnknown8A0, uiUnknown8A8, uiUnknown8B0, uiUnknown8B8, uiUnknown8C0, uiUnknown8C8;
    uint64_t uiUnknown8D0, uiUnknown8D8, uiUnknown8E0, uiUnknown8E8, uiUnknown8F0, uiUnknown8F8;
    uint64_t uiUnknown900, uiUnknown908, uiUnknown910, uiUnknown918, uiUnknown920, uiUnknown928;
    uint64_t uiUnknown930, uiUnknown938, uiUnknown940, uiUnknown948, uiUnknown950, uiUnknown958;
    uint64_t uiUnknown960, uiUnknown968, uiUnknown970, uiUnknown978, uiUnknown980, uiUnknown988;
    uint64_t uiUnknown990, uiUnknown998, uiUnknown9A0, uiUnknown9A8, uiUnknown9B0, uiUnknown9B8;
    uint64_t uiUnknown9C0, uiUnknown9C8, uiUnknown9D0, uiUnknown9D8, uiUnknown9E0, uiUnknown9E8;
    uint64_t uiUnknown9F0, uiUnknown9F8, uiUnknownA00, uiUnknownA08, uiUnknownA10, uiUnknownA18;
    uint64_t uiUnknownA20, uiUnknownA28, uiUnknownA30, uiUnknownA38, uiUnknownA40, uiUnknownA48;
    uint64_t uiUnknownA50, uiUnknownA58, uiUnknownA60, uiUnknownA68, uiUnknownA70, uiUnknownA78;
    uint64_t uiUnknownA80, uiUnknownA88, uiUnknownA90, uiUnknownA98, uiUnknownAA0, uiUnknownAA8;
    uint64_t uiUnknownAB0, uiUnknownAB8, uiUnknownAC0, uiUnknownAC8, uiUnknownAD0, uiUnknownAD8;
    uint64_t uiUnknownAE0, uiUnknownAE8, uiUnknownAF0, uiUnknownAF8, uiUnknownB00, uiUnknownB08;
    uint64_t uiUnknownB10, uiUnknownB18, uiUnknownB20, uiUnknownB28, uiUnknownB30, uiUnknownB38;
    uint64_t uiUnknownB40, uiUnknownB48, uiUnknownB50, uiUnknownB58, uiUnknownB60, uiUnknownB68;
    uint64_t uiUnknownB70, uiUnknownB78, uiUnknownB80, uiUnknownB88, uiUnknownB90, uiUnknownB98;
    uint64_t uiUnknownBA0, uiUnknownBA8;
    unsigned int uiValueStolen;                 // +0xBB0
    BSPointerHandle<Actor> hLastRiddenMount;    // +0xBB4
    BSPointerHandle<Actor> hLightTarget;        // +0xBB8
    float fSortActorDistanceTimer;              // +0xBBC
    float fSitHeadingDelta;                     // +0xBC0
    BSPointerHandle<TESObjectREFR> hPlayerMapMarker;  // +0xBC4
    TeleportPath* pPlayerMarkerPath;                  // +0xBC8
};

// src: PC_PDB_2019 0x140ea7250
void PlayerCharacter::RemovePlayerMapMarker()
{
    if (BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::IsValid(hPlayerMapMarker))
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::Destroy(hPlayerMapMarker);
    hPlayerMapMarker = BSUntypedPointerHandle_21_5_hNull;
    pPlayerMarkerPath->Clear();
    CustomMarkerUpdate::Event kEvent;
    CustomMarkerUpdate_QEventSource()->Notify(kEvent);
}
}   // namespace ns_PlayerCharacter_RemovePlayerMapMarker

// @f4 0x140ea73d0  game/ai/PlayerCharacter.cpp:7619
namespace ns_PlayerCharacter_RemoveLastUsedPowerArmor {
extern "C" uint32_t BSUntypedPointerHandle_21_5_hNull;
extern "C" void TeleportPath_Clear(void* self);
extern "C" void* CustomMarkerUpdate_QEventSource();
extern "C" void BSTEventSource_CustomMarkerUpdate_Event_Notify(void* self, void* out);

class TeleportPath;
struct PlayerCharacter {
    uint8_t unk00[0xd90];
    uint32_t hLastUsedPowerArmor;
    uint8_t unk0d94[0x4];
    TeleportPath* pLastUsedPowerArmorMarkerPath;
};

extern "C" void PlayerCharacter_RemoveLastUsedPowerArmor(PlayerCharacter* self)
{
    self->hLastUsedPowerArmor = BSUntypedPointerHandle_21_5_hNull;
    TeleportPath_Clear(self->pLastUsedPowerArmorMarkerPath);
    void* p = CustomMarkerUpdate_QEventSource();
    uint8_t out[8];
    BSTEventSource_CustomMarkerUpdate_Event_Notify(p, out);
}
}   // namespace ns_PlayerCharacter_RemoveLastUsedPowerArmor

// @f4 0x140ea7410  game/ai/PlayerCharacter.cpp:7627
namespace ns_PlayerCharacter_EnablePowerArmorInteriorSounds {
class BGSSoundCategorySnapshot;
class BSSoundHandle;
class PlayerCharacter;
namespace PowerArmor { BGSSoundCategorySnapshot * GetInteriorSoundCategorySnapshot(); }
namespace TESAudio { void PushCategorySnapshot(BGSSoundCategorySnapshot const *, float); }
class BSSoundHandle {
public:
    bool Play();
};
class PlayerCharacter {
public:
    void EnablePowerArmorInteriorSounds();
};

int64_t PowerArmor_GetInteriorHumSound();

uint64_t BSAudioManager_QInstance();
bool BSAudioManager_GetSoundHandle(uint8_t *, uint8_t *, uint8_t *, float, uint32_t, uint8_t *);

// src: PC_PDB_2019 0x140ea7410
void PlayerCharacter::EnablePowerArmorInteriorSounds()
{
    uint8_t *self = (uint8_t *)this;
    uint8_t *v1;
    int64_t interiorHumSound;

    v1 = ((uint8_t *)(PowerArmor::GetInteriorSoundCategorySnapshot()));
    if (v1 != (uint8_t *)0x0) {
        TESAudio::PushCategorySnapshot((BGSSoundCategorySnapshot const *)(v1), 2.0f);
    }
    interiorHumSound = PowerArmor_GetInteriorHumSound();
    if (interiorHumSound != 0) {
        BSAudioManager_GetSoundHandle(((uint8_t *)BSAudioManager_QInstance()),(uint8_t *)(self + 0xda8),(uint8_t *)(interiorHumSound + 0x20),0.0f, 0x10,(uint8_t *)0x0);
        ((BSSoundHandle *)((uint8_t *)(self + 0xda8)))->Play();
    }
    return;
}
}   // namespace ns_PlayerCharacter_EnablePowerArmorInteriorSounds

// @f4 0x140ea7490  game/ai/PlayerCharacter.cpp:7644
namespace ns_PlayerCharacter_DisablePowerArmorInteriorSounds {
struct PlayerCharacter;

struct BSSoundHandle
{
	char data[0x8];
};

struct PlayerCharacter
{
	char pad00[0xda8];
	BSSoundHandle hPowerArmorInteriorSoundHandle;
    void DisablePowerArmorInteriorSounds();
};

unsigned __int64 PowerArmor_GetInteriorSoundCategorySnapshot();
void TESAudio_RemoveCategorySnapshot(unsigned __int64);
void BSSoundHandle_Stop(void*);

void PlayerCharacter::DisablePowerArmorInteriorSounds()
{
	unsigned __int64 interiorSoundCategorySnapshot = PowerArmor_GetInteriorSoundCategorySnapshot();
	unsigned __int64 v0 = interiorSoundCategorySnapshot;
	if (v0)
	{
	TESAudio_RemoveCategorySnapshot(v0);
	}
	BSSoundHandle_Stop(&hPowerArmorInteriorSoundHandle);
}
}   // namespace ns_PlayerCharacter_DisablePowerArmorInteriorSounds

// @f4 0x140eabf20  game/ai/PlayerCharacter.cpp:9170
namespace ns_PlayerCharacter_SynchronizePlayerLevelAndExperience {
class ActorValueInfo;

// The set of standard actor values; the one at +0xD0 is experience.
struct ActorValueList {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    ActorValueInfo* experience;
};

ActorValueList* BSTSingletonImplicit_ActorValue_QInstance() throw();
// The experience needed to reach a level.
float GamePlayFormulas_GetRequiredExperiencePoints(uint32_t level) throw();

// The interface an actor's values are read and changed through.
class ActorValueOwner {
public:
    virtual void Slot00() throw();
    virtual float GetValue(ActorValueInfo* info) throw();
    virtual void GetPermanentActorValue() throw();
    virtual void GetBaseActorValue() throw();
    virtual void SetBaseActorValue() throw();
    virtual void ModValue(ActorValueInfo* info, float amount) throw();
};

struct Actor;
uint16_t Actor_GetLevel(Actor* actor) throw();

struct Actor {
    void PlayerCharacter_SynchronizePlayerLevelAndExperience() throw();

    uint64_t unk00;
    uint64_t SourceFiles_pArray;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    ActorValueOwner valueOwner;
};

// Keeps the actor's experience inside the range of its level: raised to just past the level's threshold when it
// is below, and bumped by one when it has reached the next level's.
void Actor::PlayerCharacter_SynchronizePlayerLevelAndExperience() throw()
{
    uint16_t level = Actor_GetLevel(this);
    float needed = GamePlayFormulas_GetRequiredExperiencePoints(level);
    float next = GamePlayFormulas_GetRequiredExperiencePoints(level + 1);
    ActorValueInfo* experienceInfo = BSTSingletonImplicit_ActorValue_QInstance()->experience;
    float experience = valueOwner.GetValue(experienceInfo);
    if (!(experience >= needed)) {
        ActorValueInfo* info = BSTSingletonImplicit_ActorValue_QInstance()->experience;
        valueOwner.ModValue(info, needed - experience + 1.0f);
    } else if (experience >= next) {
        ActorValueInfo* info = BSTSingletonImplicit_ActorValue_QInstance()->experience;
        valueOwner.ModValue(info, 1.0f);
    }
}
}   // namespace ns_PlayerCharacter_SynchronizePlayerLevelAndExperience

// @f4 0x140eacef0  game/ai/PlayerCharacter.cpp:15538
namespace ns_PlayerCharacter_RequestQueueDoorAutosave {
extern "C" uint8_t bSaveOnTravel_uValue_str;
extern "C" int32_t iDifficultySetting_G_uValue_str;
extern "C" uint8_t bStroud_uValue_str;

extern "C" void PlayerCharacter_RequestQueueDoorAutosave(uint8_t* self)
{
    if (bSaveOnTravel_uValue_str == 0) {
        return;
    }
    int32_t value = iDifficultySetting_G_uValue_str;
    if (value > 6) {
        value = 0;
        value = (bStroud_uValue_str != 0) ? 1 : 0;
        value += 5;
    } else if (value < 0) {
        self[0xE00] |= 4;
        return;
    } else if (value < 5) {
        if (value == 6) {
            return;
        }
        self[0xE00] |= 4;
        return;
    } else {
        value = 0;
        value = (bStroud_uValue_str != 0) ? 1 : 0;
        value += 5;
    }
    if (value == 6) {
        return;
    }
    self[0xE00] |= 4;
}
}   // namespace ns_PlayerCharacter_RequestQueueDoorAutosave

// @f4 0x140eacf30  game/ai/PlayerCharacter.cpp:4525
namespace ns_PlayerCharacter_ActivatePickRef {
class TESFileArray;
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

protected:
    volatile long refCount;
};

class BSHandleRefObject : public NiRefObject {
public:
    void DecRefCount()
    {
        const long remaining = _InterlockedExchangeAdd(&refCount, -1) - 1;
        if ((remaining & 0x3ff) == 0)
            DeleteThis();
    }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    void SetOwner(TESForm* owner);
};

class TESNPC : public TESForm {};

template <unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
protected:
    uint32_t value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : public Handle {
public:
    bool operator==(const BSPointerHandle& other) const { return this->value == other.value; }
};

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;
extern const ObjectRefHandle BSUntypedPointerHandle_21_5_hNull;

class Actor : public TESObjectREFR {
public:
    ObjectRefHandle GetInteractionHandle() const;
    TESNPC* GetNPC() const;
};

template <class T>
class NiPointer {
public:
    NiPointer() : pointer(nullptr) {}

    T* get() const { return pointer; }

private:
    NiPointer(const NiPointer&);
    NiPointer& operator=(const NiPointer&);
    T* pointer;
};


template <class T, class Manager = HandleManager>
class BSPointerHandleManagerInterface {
public:
    typedef T ObjectType;
    typedef BSPointerHandle<T> Handle;

    static bool GetSmartPointer(Handle& handle, NiPointer<T>& result);
};

template <class Interface>
class BSPointerHandleSmartPointer : public NiPointer<typename Interface::ObjectType> {
public:
    explicit BSPointerHandleSmartPointer(typename Interface::Handle& handle)
    {
        Interface::GetSmartPointer(handle, *this);
    }
};

typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR>> ObjectRefPtr;

class ViewCasterBase {
public:
    ObjectRefHandle QActivatePickRef() const;
};

extern ViewCasterBase* BSTSingletonSDMBase_pinstanceS_ViewCaster;

namespace UIUtils {
void PlayMenuSound(const char* name);
}

class PlayerCharacter : public Actor {
public:
    bool ActivatePickRef();
    bool ActivateReference(ObjectRefPtr& reference);
    ObjectRefHandle FindTravelCommandLocation();

    Actor* GetActorDoingPlayerCommand()
    {
        NiPointer<Actor> actor;
        BSPointerHandleManagerInterface<Actor>::GetSmartPointer(hActorDoingPlayerCommand, actor);
        Actor* const commandActor = actor.get();
        if (commandActor)
            commandActor->DecRefCount();
        return commandActor;
    }

private:
    unsigned char beforePlayerCommand[0xb1c - sizeof(Actor)];
    BSPointerHandle<Actor> hActorDoingPlayerCommand;
};

extern PlayerCharacter* pPlayer_2;

// src: PC_PDB_2019 0x140eacf30
bool PlayerCharacter::ActivatePickRef()
{
    ObjectRefHandle hpickRefHandle = BSTSingletonSDMBase_pinstanceS_ViewCaster->QActivatePickRef();
    bool travelCommand = false;
    if (hpickRefHandle == BSUntypedPointerHandle_21_5_hNull) {
        if (GetActorDoingPlayerCommand()) {
            hpickRefHandle = FindTravelCommandLocation();
            travelCommand = true;
        } else {
            hpickRefHandle = GetInteractionHandle();
        }
        if (hpickRefHandle == BSUntypedPointerHandle_21_5_hNull)
            UIUtils::PlayMenuSound("UIVATSNoTarget");
    }

    ObjectRefPtr spref(hpickRefHandle);
    TESObjectREFR* const target = spref.get();
    if (target) {
        if (travelCommand)
            target->SetOwner(pPlayer_2->GetNPC());

        const bool activated = ActivateReference(spref);
        target->DecRefCount();
        return activated;
    }
    return false;
}
}   // namespace ns_PlayerCharacter_ActivatePickRef

// @f4 0x140ead9c0  game/ai/PlayerCharacter.cpp:9418
// src: reasoned - read qword at offset 0xbd8
long long PlayerCharacter_CalculateClassCharGen(void* self)
{
    return *(long long*)((char*)self + 0xbd8);
}

// @f4 0x140ead9d0  game/ai/PlayerCharacter.cpp:12173
namespace ns_PlayerCharacter_ExpireAIControlTimer {
extern "C" float real_4f800000;
extern "C" float fAiControlTimer;

void PlayerCharacter_ExpireAIControlTimer()
{
    float val = real_4f800000;
    fAiControlTimer = val;
}
}   // namespace ns_PlayerCharacter_ExpireAIControlTimer

// @f4 0x140ead9f0  game/ai/PlayerCharacter.cpp:1275
struct PlayerCharacter_GetUnderAIControl_Param
{
    uint8_t unk00[0xdfd];
    uint8_t unkdfd;
    uint8_t unkdfe;
    uint8_t unkdff;
    uint8_t unkdf0[0x1];
};

extern "C" bool PlayerCharacter_GetUnderAIControl(PlayerCharacter_GetUnderAIControl_Param* self)
{
    uint8_t val = self->unkdfe;

    if ((val & 1) != 0 || (self->unkdfd & 0x80) != 0 || (val & 2) != 0)
    {
        return true;
    }

    return false;
}

// @f4 0x140eada20  game/ai/PlayerCharacter.cpp:9491
namespace ns_PlayerCharacter_ForceRestart {
struct FlaggedObject {
    uint8_t unk00;
    uint8_t unk01;
    uint8_t unk02;
    uint8_t unk03;
    uint8_t unk04;
    uint8_t unk05;
    uint8_t unk06;
    uint8_t unk07;
    uint8_t unk08;
    uint8_t unk09;
    uint8_t unk0a;
    uint8_t unk0b;
    uint8_t unk0c;
    uint8_t unk0d;
    uint8_t unk0e;
    uint8_t unk0f;
    uint8_t unk10;
    uint8_t unk11;
    uint8_t unk12;
    uint8_t unk13;
    uint8_t unk14;
    uint8_t unk15;
    uint8_t unk16;
    uint8_t unk17;
    uint8_t unk18;
    uint8_t unk19;
    uint8_t unk1a;
    uint8_t unk1b;
    uint8_t unk1c;
    uint8_t unk1d;
    uint8_t unk1e;
    uint8_t unk1f;
    uint8_t unk20;
    uint8_t unk21;
    uint8_t unk22;
    uint8_t unk23;
    uint8_t unk24;
    uint8_t flag;
};

extern FlaggedObject* appMain;

void PlayerCharacter_ForceRestart()
{
    appMain->flag = 1;
}
}   // namespace ns_PlayerCharacter_ForceRestart

// @f4 0x140eada40  game/ai/PlayerCharacter.cpp:14431
namespace ns_PlayerCharacter_SetTelekinesis {
extern const float fMagicTelekinesisBaseDistance_uValue_str;
extern const float fMagicUnitsPerFoot_uValue_str;

struct Actor
{
    uint8_t unk000[0xcd4];
    float timer;  // 0xcd4

    void PlayerCharacter_SetTelekinesis(float elapsed);
};

void BGSEntryPoint_HandleEntryPoint(uint32_t entryPoint, Actor* actor, float* value);

// Restarts the timer from its base value adjusted by the perk entry point, or clears it when no time passed.
void Actor::PlayerCharacter_SetTelekinesis(float afTelekinesisValue)
{
    if (afTelekinesisValue > 0.0f)
    {
        timer = fMagicTelekinesisBaseDistance_uValue_str;
        BGSEntryPoint_HandleEntryPoint(BGSEntryPoint::MOD_TELEKINESIS_DISTANCE, this, &timer);
        timer = fMagicUnitsPerFoot_uValue_str * timer;
    }
    else
    {
        timer = 0.0f;
    }
}
}   // namespace ns_PlayerCharacter_SetTelekinesis

// @f4 0x140eadcb0  game/ai/PlayerCharacter.cpp:9553
// Reasoned: runs the update only while the count at 0xce8 is nonzero.
struct PlayerCharacter_EndGrabObject_Object
{
    void PlayerCharacter_DestroyMouseSprings();
    void PlayerCharacter_EndGrabObject();

    uint8_t  unk000[0xce8];
    uint32_t count; // 0xce8
};

void PlayerCharacter_EndGrabObject_Object::PlayerCharacter_EndGrabObject()
{
    if (count != 0)
        PlayerCharacter_DestroyMouseSprings();
}

// @f4 0x140eb02c0  game/ai/PlayerCharacter.cpp:4683
namespace ns_PlayerCharacter_SetPlayerStartSpells {
class TESLevSpell;
class TESShout;

// A magic item; its virtual functions before GetData are not used here.
class MagicItem
{
public:
    // The data block shared by spells, potions and enchantments.
    struct Data
    {
        int32_t iCostOverride;
        uint32_t iFlags;
    };

    virtual void Unk_00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void Unk_32();
    virtual void Unk_33();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void IsBoundAnimObject();
    virtual void GetWaterType();
    virtual void IsAutoCalc();
    virtual void SetAutoCalc();
    virtual void Unk_4E();
    virtual void UnClone3D();
    virtual void IsMarker();
    virtual void IsOcclusionMarker();
    virtual void Unk_52();
    virtual void IncRef();
    virtual void DecRef();
    virtual void LoadGraphics();
    virtual void CreateInstanceData();
    virtual void GetBaseInstanceData();
    virtual void GetAttachedMarkersVisible();
    virtual void SetAttachedMarkersVisible();
    virtual void QSupportsCountPerInstance();
    virtual void SetObjectVoiceType();
    virtual void GetObjectVoiceType();
    virtual void GetSoundForTag();
    virtual void Unk_5E();
    virtual void Unk_5F();
    virtual void GetActivateText();
    virtual void CalculateDoFavor();
    virtual void HandleRemoveItemFromContainer();
    virtual void OnRemove3D();
    virtual void OnCheckModels();
    virtual void OnCopyReference();
    virtual void OnFinishScale();
    virtual void GetSpellType();
    virtual void SetCastingType();
    virtual void GetCastingType();
    virtual void SetDelivery();
    virtual void GetDelivery();
    virtual void IsValidDelivery();
    virtual void GetFixedCastDuration();
    virtual void GetRange();
    virtual void IgnoreResistance();
    virtual void IgnoreLOS();
    virtual void IsFood();
    virtual void GetNoAbsorb();
    virtual void GetNoDualCastModifications();
    virtual void GetSkillUsageData();
    virtual void IsPoison();
    virtual void IsMedicine();
    virtual void AdjustCost();
    virtual void GetChargeTime();
    virtual void GetMaxEffectCount();
    virtual void GetAssociatedSkill();
    virtual void IsTwoHanded();
    virtual void GetChunkID();
    virtual void CopyMagicItemData();
    virtual void LoadMagicItemChunk();
    virtual void LoadChunkDataPostProcess();
    virtual Data* GetData();
};

class SpellItem : public MagicItem
{
};

class TESSpellList
{
public:
    struct SpellData
    {
        SpellItem** pSpells;
        TESLevSpell** pLevSpells;
        TESShout** pShouts;
        uint32_t iNumSpells;
        uint32_t iNumLevSpells;
        uint32_t iNumShouts;
    };

    virtual void Unk_00();

    void RemoveSpell(SpellItem* apSpell, bool abNoClear);

    uint32_t GetSpellCount() const { return pSpellData ? pSpellData->iNumSpells : 0; }
    SpellItem* GetNthSpell(uint32_t auiIndex) const { return pSpellData ? pSpellData->pSpells[auiIndex] : 0; }

    SpellData* pSpellData;
};

class TESActorBase
{
public:
    uint64_t unk0;
    uint64_t SourceFiles_pArray;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t ObjectTemplate_ItemA_pBuffer;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t PreviewTransform_pTransform;
    uint64_t SoundTagComponent;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t pDeathItem;
    uint64_t pVoiceType;
    uint64_t pBaseTemplateForm;
    uint64_t ppTemplateFormA;
    uint64_t pLegendChance;
    uint64_t pLegendTemplate;
    uint64_t FactionsA_pBuffer;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t pContainerObjectsA;
    uint64_t unke0;
    TESSpellList spellList;  // +0xe8
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool empty() const { return size == 0; }
    T* begin() const { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() const { return empty() ? 0 : static_cast<T*>(this->data) + size; }
};

class TESDataHandler
{
public:
    uint8_t unk00[0x2c0];
    BSTArray<TESForm*> spellArray;  // +0x2c0 (the SPEL forms)
};

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

namespace BSContainer
{
    enum ForEachResult
    {
        FER_STOP = 0,
        FER_CONTINUE = 1
    };
}

BSContainer::ForEachResult SetStartSpellFunctor(TESForm* apForm);

class EffectSettingCollection
{
public:
    static void ClearKnownEffects();
};

class Actor
{
public:
    TESActorBase* GetActorBase() const;
};

class PlayerCharacter : public Actor
{
public:
    void SetPlayerStartSpells();
};

// src: PC_PDB_2019 0x140eb02c0
void PlayerCharacter::SetPlayerStartSpells()
{
    TESActorBase* pBase = GetActorBase();
    if (pBase)
    {
        EffectSettingCollection::ClearKnownEffects();
        uint32_t i = 0;
        while (i < pBase->spellList.GetSpellCount())
        {
            SpellItem* pSpell = pBase->spellList.GetNthSpell(i);
            if (pSpell->GetData()->iFlags & 0x20000)
                pBase->spellList.RemoveSpell(pSpell, false);
            else
                ++i;
        }

        for (TESForm* pForm : BSTSingletonSDMBase_pinstanceS_TESDataHandler->spellArray)
        {
            if (pForm && SetStartSpellFunctor(pForm) == BSContainer::FER_STOP)
                break;
        }
    }
}
}   // namespace ns_PlayerCharacter_SetPlayerStartSpells

// @f4 0x140eb03a0  game/ai/PlayerCharacter.cpp:10321
namespace ns_PlayerCharacter_DeathMenu {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object;

struct Object
{
    uint8_t pad0[0x25];
    unsigned char m25; // +0x25
};

extern Object* appMain;
extern unsigned char bShowDeathMessage;
extern void* pSaveLoadManager;
void BGSSaveLoadManager_LoadMostRecentSaveGame(void*);

void PlayerCharacter_DeathMenu(char acButtonPressed)
{
    bShowDeathMessage = 0;
    if (acButtonPressed == 1)
    {
        BGSSaveLoadManager_LoadMostRecentSaveGame(pSaveLoadManager);
        return;
    }
    if (acButtonPressed == 2)
    {
        appMain->m25 = 1;
    }
}
}   // namespace ns_PlayerCharacter_DeathMenu

// @f4 0x140eb03d0  game/ai/PlayerCharacter.cpp:3964
namespace ns_PlayerCharacter_CheckBorderRegion {
// src: PC_PDB_2019 0x140eb03d0

namespace SendHUDMessage {
void ShowHUDMessage(const char* apMessage, const char* apSound, bool abThrottle, bool abWarning);
}

// The world state: two flags that suspend border checks.
struct TES {
    uint8_t unk00[0xc5];
    bool bSuspendA;
    bool bSuspendB;
};

extern bool bEnableBorderRegion_uValue_str;
extern TES* tes_2;
extern const char* sPlayerLeavingBorderRegion_uValue_str;

class PlayerCharacter {
public:
    bool CheckInBorderRegion(bool* apbShowMessage) const;
    void ReturnToLastKnownGoodPosition(bool abForce);
    void SetLastKnownGoodPosition();
    void CheckBorderRegion();
};

// Keeps the player inside the world border: inside, remember the position; outside, move back. Warns when asked.
void PlayerCharacter::CheckBorderRegion()
{
    if (!bEnableBorderRegion_uValue_str)
        return;
    if (tes_2->bSuspendA || tes_2->bSuspendB)
        return;
    bool bShowMessage;
    {
        bool bclose = false;
        if (!CheckInBorderRegion(&bclose))
            ReturnToLastKnownGoodPosition(false);
        else
            SetLastKnownGoodPosition();
        bShowMessage = bclose;
    }
    if (bShowMessage)
        SendHUDMessage::ShowHUDMessage(sPlayerLeavingBorderRegion_uValue_str, 0, true, true);
}
}   // namespace ns_PlayerCharacter_CheckBorderRegion

// @f4 0x140eb0450  game/ai/PlayerCharacter.cpp:3986
namespace ns_PlayerCharacter_CheckInBorderRegion {
class NiRefObject {
public:
  virtual ~NiRefObject();
  virtual void DeleteThis();
  long m_uiRefCount;
  void release() {
    long remaining = _InterlockedDecrement(&m_uiRefCount);
    if (!(remaining & 0x3ff))
      DeleteThis();
  }
};
class TESObjectREFR {
public:
  char form[32];
  NiRefObject handle;
  char referenceState[160];
  NiPoint3 location;
};
class Actor : public TESObjectREFR {
public:
  char processState[80];
  unsigned movementFlags;
  unsigned flying() const { return (movementFlags >> 14) & 7; }
  bool grounded() const { return !flying() || flying() == 5; }
};
class PlayerCharacter : public Actor {
public:
  bool CheckInBorderRegion(bool *apbOutClose) const;
};
class TESWorldSpace;
class PlayerRegionState {
public:
  char regionData[96];
  bool ignoreBorders;
};
struct BorderSettings {
  char state[197];
  bool disabled, suspended;
};
struct CameraNode {
  char localTransform[112];
  NiPoint3 forward;
  char worldRotation[36];
  NiPoint3 origin;
  void GetForward(NiPoint3 &out) const {
    out.x = forward.x;
    out.y = forward.y;
    out.z = forward.z;
  }
  NiPoint3 direction() const {
    NiPoint3 out;
    GetForward(out);
    return out;
  }
};
struct CameraState {
  char data[320];
  CameraNode *node;
};
extern SettingT<INISettingCollection> bEnableBorderRegion;
extern BorderSettings *tes_2;
extern PlayerRegionState *BSTSingletonSDMBase_pinstanceS_PlayerRegionState;
extern CameraState *Main_spWorldRoot;
extern SettingT<INISettingCollection> fTooCloseToBorderDistance;
extern TESWorldSpace *TESObjectREFR_GetWorldSpace(TESObjectREFR const *);
extern bool TESWorldSpace_GetHasBorderRegion(TESWorldSpace const *);
extern bool Actor_GetMount(Actor const *, void *);
extern bool PlayerRegionState_CurrentBorderRegionPointTest(PlayerRegionState *, NiPoint3 const &);
extern void NiPoint3_Unitize(NiPoint3 *);
struct ActorPtr {
  Actor *ptr;
  ActorPtr() : ptr(0) {}
};
// src: PC_PDB_2019 0x140eb0450
bool PlayerCharacter::CheckInBorderRegion(bool *apbOutClose) const {
  if (!bEnableBorderRegion.uValue.b || tes_2->disabled ||
      tes_2->suspended || BSTSingletonSDMBase_pinstanceS_PlayerRegionState->ignoreBorders ||
      !TESObjectREFR_GetWorldSpace(this) || !TESWorldSpace_GetHasBorderRegion(TESObjectREFR_GetWorldSpace(this)))
    return true;
  ActorPtr spmount;
  unsigned mounted = Actor_GetMount(this, &spmount);
  Actor *mount = spmount.ptr;
  NiPoint3 loc(static_cast<unsigned char>(mounted) ? mount->location
                                                   : location);

  bool inside;
  if (mount && !mount->grounded()) {
    inside = true;
  } else {
    inside = PlayerRegionState_CurrentBorderRegionPointTest(BSTSingletonSDMBase_pinstanceS_PlayerRegionState, loc);
    if (apbOutClose) {
      CameraNode *camera = Main_spWorldRoot->node;
      NiPoint3 origin(camera->origin);
      const NiPoint3 start(origin);
      NiPoint3 dir;
      dir = camera->direction();
      dir.z = 0;
      NiPoint3_Unitize(&dir);
      const float distance = fTooCloseToBorderDistance.uValue.f;
      float x = dir.x * distance;
      float y = dir.y * distance;
      float z = dir.z * distance;
      origin = NiPoint3(start.x + x, start.y + y, start.z + z);
      *apbOutClose = !(PlayerRegionState_CurrentBorderRegionPointTest(BSTSingletonSDMBase_pinstanceS_PlayerRegionState, origin) && inside);
    }
  }
  Actor *held = spmount.ptr;
  if (held)
    held->handle.release();
  return inside;
}
}   // namespace ns_PlayerCharacter_CheckInBorderRegion

// @f4 0x140eb06b0  game/ai/PlayerCharacter.cpp:17320
extern int iDifficultySetting_G_uValue_str;
extern uint8_t bStroud_uValue_str;

int PlayerCharacter_GetDifficultyLevel()
{
    int value = iDifficultySetting_G_uValue_str;
    if (value <= 6)
    {
        if (value < 0)
            return 0;
        if (value < 5)
            return value;
    }
    return (bStroud_uValue_str != 0) + 5;
}

// @f4 0x140eb06e0  game/ai/PlayerCharacter.cpp:17329
namespace ns_PlayerCharacter_SetDifficultyLevel {
// enumerator names: src: reasoned name
enum DifficultyLevel
{
    DIFFICULTY_VERY_EASY = 0,
    DIFFICULTY_EASY = 1,
    DIFFICULTY_NORMAL = 2,
    DIFFICULTY_HARD = 3,
    DIFFICULTY_VERY_HARD = 4,
    DIFFICULTY_SURVIVAL = 5,
    DIFFICULTY_TRUE_SURVIVAL = 6
};

namespace MiscStatManager
{
    // src: PC_PDB_2019 0x1401e11e0
    int SetVal(const BSFixedString& name, int value);
}

struct PlayerDifficultySettingChanged
{
    struct Event
    {
        DifficultyLevel oldDifficulty;
        DifficultyLevel newDifficulty;
    };
};

template <class Event>
class BSTEventSource
{
public:
    void Notify(const Event& event);
};

extern bool bStroud_uValue_str;
extern DifficultyLevel iDifficultySetting_G_uValue_str;
extern BSFixedString TESTrackedEvents_strGameDifficulty;

BSTEventSource<PlayerDifficultySettingChanged::Event>* PlayerDifficultySettingChanged_QEventSource();

// src: reasoned name
inline DifficultyLevel ValidateDifficultyLevel(DifficultyLevel level)
{
    DifficultyLevel result;
    if (level > DIFFICULTY_TRUE_SURVIVAL)
    {
        result = DIFFICULTY_TRUE_SURVIVAL;
    }
    else if (level < DIFFICULTY_VERY_EASY)
    {
        result = DIFFICULTY_VERY_EASY;
    }
    else
    {
        result = level;
    }
    if (result >= DIFFICULTY_SURVIVAL)
    {
        result = bStroud_uValue_str ? DIFFICULTY_TRUE_SURVIVAL : DIFFICULTY_SURVIVAL;
    }
    return result;
}

class PlayerCharacter
{
public:
    void SetDifficultyLevel(DifficultyLevel level, bool force, bool updateForms);

private:
    void UpdateHardcoreSettingsFormList() const;
};

// src: PC_PDB_2019 0x140eb06e0
void PlayerCharacter::SetDifficultyLevel(DifficultyLevel aDifficulty, bool aForceUpdate, bool aExpectGameDataLoaded)
{
    DifficultyLevel newLevel = ValidateDifficultyLevel(aDifficulty);
    DifficultyLevel oldLevel = ValidateDifficultyLevel(iDifficultySetting_G_uValue_str);
    if (oldLevel != newLevel || aForceUpdate)
    {
        iDifficultySetting_G_uValue_str = ValidateDifficultyLevel(newLevel);
        MiscStatManager::SetVal(TESTrackedEvents_strGameDifficulty, iDifficultySetting_G_uValue_str + 1);
        if (aExpectGameDataLoaded)
        {
            UpdateHardcoreSettingsFormList();
        }
        PlayerDifficultySettingChanged::Event event;
        event.oldDifficulty = oldLevel;
        event.newDifficulty = newLevel;
        PlayerDifficultySettingChanged_QEventSource()->Notify(event);
    }
}
}   // namespace ns_PlayerCharacter_SetDifficultyLevel

// @f4 0x140eb07c0  game/ai/PlayerCharacter.cpp:17361
namespace ns_PlayerCharacter_ConstrainDifficultyLevel {
extern "C" uint8_t bStroud_uValue_str;

extern "C" int PlayerCharacter_ConstrainDifficultyLevel(int unused, int aDifficulty)
{
    if (aDifficulty <= DIFFICULTY_TRUE_SURVIVAL) {
        if (aDifficulty < DIFFICULTY_VERY_EASY) {
            return DIFFICULTY_VERY_EASY;
        }
        if (aDifficulty < DIFFICULTY_SURVIVAL) {
            return aDifficulty;
        }
    }
    int result = 0;
    result = (bStroud_uValue_str != 0) ? 1 : 0;
    result += 5;
    return result;
}
}   // namespace ns_PlayerCharacter_ConstrainDifficultyLevel

// @f4 0x140eb07f0  game/ai/PlayerCharacter.cpp:17372
void PlayerCharacter_LoadGameDifficultyLevel();

void PlayerCharacter_OnMiscStatsLoaded(void)
{
    PlayerCharacter_LoadGameDifficultyLevel();
    return;
}

// @f4 0x140eb0800  game/ai/PlayerCharacter.cpp:17379
void PlayerCharacter_UpdateHardcoreSettingsFormList();

void PlayerCharacter_OnLoadGameCompleted(void)
{
    PlayerCharacter_UpdateHardcoreSettingsFormList();
    return;
}

// @f4 0x140eb0810  game/ai/PlayerCharacter.cpp:17312
namespace ns_PlayerCharacter_ApplyDifficultyForNewGame {
// PlayerCharacter::ApplyDifficultyForNewGame
// src: PC_PDB_2019 0x140eb0810 (Game/AI/PlayerCharacter.cpp)

extern SettingT<INIPrefSettingCollection> iDifficultySetting_G;   // iDifficulty:GamePlay
extern SettingT<INISettingCollection> bStroud;                    // survival mode
extern BSFixedString TESTrackedEvents_strGameDifficulty;                               // difficulty misc stat name

namespace MiscStatManager
{
    int SetVal(const BSFixedString& name, int value);
}

// src: reasoned (game difficulty levels; 6 is Survival, 5 the level it falls back to outside survival mode)
enum DIFFICULTY_LEVEL
{
    DIFFICULTY_VERY_EASY = 0,
    DIFFICULTY_EASY = 1,
    DIFFICULTY_NORMAL = 2,
    DIFFICULTY_HARD = 3,
    DIFFICULTY_VERY_HARD = 4,
    DIFFICULTY_SURVIVAL_LEGACY = 5,
    DIFFICULTY_SURVIVAL = 6
};

namespace PlayerDifficultySettingChanged
{
    struct Event
    {
        Event(DIFFICULTY_LEVEL eOld, DIFFICULTY_LEVEL eNew) : eOldDifficulty(eOld), eNewDifficulty(eNew) {}

        DIFFICULTY_LEVEL eOldDifficulty;   // 00
        DIFFICULTY_LEVEL eNewDifficulty;   // 04
    };
}

template <class Event>
class BSTEventSource
{
public:
    void Notify(const Event& event);
};

// PlayerDifficultySettingChanged::`anonymous namespace'::QEventSource
BSTEventSource<PlayerDifficultySettingChanged::Event>* PlayerDifficultySettingChanged_QEventSource();

// src: reasoned name. Survival difficulties only exist in their own mode: the top two levels follow the survival setting.
inline DIFFICULTY_LEVEL GetValidDifficulty(int iDifficulty)
{
    DIFFICULTY_LEVEL eDifficulty;
    if (iDifficulty > DIFFICULTY_SURVIVAL)
        eDifficulty = DIFFICULTY_SURVIVAL;
    else if (iDifficulty < DIFFICULTY_VERY_EASY)
        eDifficulty = DIFFICULTY_VERY_EASY;
    else
        eDifficulty = (DIFFICULTY_LEVEL)iDifficulty;

    if (eDifficulty >= DIFFICULTY_SURVIVAL_LEGACY)
        eDifficulty = bStroud.uValue.b ? DIFFICULTY_SURVIVAL : DIFFICULTY_SURVIVAL_LEGACY;
    return eDifficulty;
}

class PlayerCharacter
{
public:
    void ApplyDifficultyForNewGame();

private:
    void UpdateHardcoreSettingsFormList() const;
};

void PlayerCharacter::ApplyDifficultyForNewGame()
{
    DIFFICULTY_LEVEL eNew = GetValidDifficulty(iDifficultySetting_G.uValue.i);
    DIFFICULTY_LEVEL eOld = GetValidDifficulty(iDifficultySetting_G.uValue.i);
    iDifficultySetting_G.uValue.i = GetValidDifficulty(eNew);
    MiscStatManager::SetVal(TESTrackedEvents_strGameDifficulty, iDifficultySetting_G.uValue.i + 1);
    UpdateHardcoreSettingsFormList();
    PlayerDifficultySettingChanged::Event event(eOld, eNew);
    PlayerDifficultySettingChanged_QEventSource()->Notify(event);
}
}   // namespace ns_PlayerCharacter_ApplyDifficultyForNewGame

// @f4 0x140eb0920  game/ai/PlayerCharacter.cpp:17386
namespace ns_PlayerCharacter_LoadGameDifficultyLevel {
namespace MiscStatManager
{
    bool QueryStat(const BSFixedString& arName, int& ariValue) throw();
    int SetVal(const BSFixedString& arName, int aiValue) throw();
}

// src: PC_PDB_2019 (BSTEventSource<T>)
template <class T>
class BSTEventSource
{
public:
    void Notify(const T& arEvent) throw();
};

namespace BSTGlobalEvent
{
    // src: PC_PDB_2019 (BSTGlobalEvent::EventSource<T>: the event source at 0x10)
    template <class T>
    class EventSource
    {
    public:
        EventSource(void* apEventSourceList) throw();

        void* pVTable;            // 0x00
        void* pEventSourceList;   // 0x08
        BSTEventSource<T> kSource;  // 0x10
    };
}

// src: PC_PDB_2019 (QueueSurvivalBumpDownMessage, 1 byte)
struct QueueSurvivalBumpDownMessage
{
    bool bFromLoad;
};

// The global event manager: its list of event sources at 0x10
class GlobalEventManager
{
public:
    char cData00[0x10];
    char cEventSourceList[1];   // 0x10
};

extern GlobalEventManager* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern BSTGlobalEvent::EventSource<QueueSurvivalBumpDownMessage>* BSTSingletonSDMBase_pinstanceS_QueueSurvivalBumpDownMessage;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_QueueSurvivalBumpDownMessage[];

extern int iDifficultySetting_G_uValue_str;
extern bool bStroud_uValue_str;
extern BSFixedString TESTrackedEvents_strGameDifficulty;

enum DifficultyLevel
{
    DIFFICULTY_VERY_EASY = 0,
    DIFFICULTY_VERY_HARD = 4,
    DIFFICULTY_HARDEST = 5,
    DIFFICULTY_HIGH = 6,
};

// src: PC_PDB_2019 (PlayerCharacter)
class PlayerCharacter
{
private:
    void LoadGameDifficultyLevel();
};

// PlayerCharacter::ConstrainDifficultyLevel, with the survival flag passed in.
// Q14: the clamped value goes into a separate result, the parameter itself is only read: the survival mapping then
// tests a value of its own, which keeps the `>= DIFFICULTY_HARDEST` test on the bump-down path.
inline int ConstrainDifficulty(int aiDifficulty, bool abTrueSurvival)
{
    int iResult;
    if (aiDifficulty > DIFFICULTY_HIGH)
        iResult = DIFFICULTY_HIGH;
    else if (aiDifficulty < DIFFICULTY_VERY_EASY)
        iResult = DIFFICULTY_VERY_EASY;
    else
        iResult = aiDifficulty;
    if (iResult >= DIFFICULTY_HARDEST)
        iResult = abTrueSurvival ? DIFFICULTY_HIGH : DIFFICULTY_HARDEST;
    return iResult;
}

inline void SendSurvivalBumpDown(const QueueSurvivalBumpDownMessage& kMessage)
{
    if (!BSTSingletonSDMBase_pinstanceS_QueueSurvivalBumpDownMessage)
        BSTSingletonSDMBase_pinstanceS_QueueSurvivalBumpDownMessage = new (BSTSingletonSDMOpStaticBuffer_cBuffer_QueueSurvivalBumpDownMessage) BSTGlobalEvent::EventSource<QueueSurvivalBumpDownMessage>(BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->cEventSourceList);
    BSTSingletonSDMBase_pinstanceS_QueueSurvivalBumpDownMessage->kSource.Notify(kMessage);
}

// src: PC_PDB_2019 0x140eb0920
void PlayerCharacter::LoadGameDifficultyLevel()
{
    int iDifficulty = ConstrainDifficulty(iDifficultySetting_G_uValue_str, bStroud_uValue_str);
    int igameDifficulty = 0;
    MiscStatManager::QueryStat(TESTrackedEvents_strGameDifficulty, igameDifficulty);
    bool bTrueSurvival = bStroud_uValue_str;
    if (igameDifficulty > 0)
        iDifficulty = ConstrainDifficulty(igameDifficulty - 1, bTrueSurvival);
    else if (iDifficulty == DIFFICULTY_HIGH)
    {
        // Q14: the new level is set before the message is sent, so its store comes before the message is built
        iDifficulty = DIFFICULTY_VERY_HARD;
        QueueSurvivalBumpDownMessage kMessage = QueueSurvivalBumpDownMessage();
        SendSurvivalBumpDown(kMessage);
        bTrueSurvival = bStroud_uValue_str;
    }
    iDifficulty = ConstrainDifficulty(iDifficulty, bTrueSurvival);
    iDifficultySetting_G_uValue_str = iDifficulty;
    MiscStatManager::SetVal(TESTrackedEvents_strGameDifficulty, iDifficulty + 1);
}
}   // namespace ns_PlayerCharacter_LoadGameDifficultyLevel

// @f4 0x140eb0a20  game/ai/PlayerCharacter.cpp:17415
namespace ns_PlayerCharacter_UpdateHardcoreSettingsFormList {
extern SettingT<INIPrefSettingCollection> iDifficultySetting_G;
extern SettingT<INISettingCollection> bStroud;

class TESForm {
public:
    virtual ~TESForm();

    uint8_t pad08[0x1a - 0x08];
    uint8_t formType;   // +0x1a
    uint8_t pad1b[0x20 - 0x1b];
};

// A global variable form (GLOB).
class TESGlobal : public TESForm {
public:
    uint8_t pad20[0x30 - 0x20];
    float value;   // +0x30
};

// A form list (FLST).
class BGSListForm : public TESForm {
public:
    class const_iterator {
    public:
        const_iterator(TESForm** item) : item(item) {}
        bool operator!=(const const_iterator& other) const { return item != other.item; }
        const_iterator& operator++() {
            ++item;
            return *this;
        }
        TESForm* operator*() const { return *item; }

        TESForm** item;
    };

    bool empty() const { return count == 0; }
    const_iterator begin() const { return const_iterator(empty() ? 0 : forms); }
    const_iterator end() const { return const_iterator(empty() ? 0 : forms + count); }

    TESForm** forms;      // +0x20
    uint32_t capacity;    // +0x28
    uint32_t pad2c;
    uint32_t count;       // +0x30
};

enum DIFFICULTY_LEVEL {
    DIFFICULTY_VERY_EASY,
    DIFFICULTY_EASY,
    DIFFICULTY_NORMAL,
    DIFFICULTY_HARD,
    DIFFICULTY_VERY_HARD,
    DIFFICULTY_SURVIVAL,
    DIFFICULTY_SURVIVAL_HARDCORE,
};

// The difficulty setting, clamped; survival counts as hardcore only while hardcore mode is on.
inline int GetDifficultyLevel() {
    int level = iDifficultySetting_G.uValue.i;
    if (level > DIFFICULTY_SURVIVAL_HARDCORE) {
        level = DIFFICULTY_SURVIVAL_HARDCORE;
    } else if (level < DIFFICULTY_VERY_EASY) {
        level = DIFFICULTY_VERY_EASY;
    }
    if (level >= DIFFICULTY_SURVIVAL) {
        level = bStroud.uValue.b ? DIFFICULTY_SURVIVAL_HARDCORE : DIFFICULTY_SURVIVAL;
    }
    return level;
}

extern BGSListForm* HardcoreModeSettingsFormList_pForm;

class PlayerCharacter {
private:
    void UpdateHardcoreSettingsFormList() const;
};

// Sets every global in the hardcore settings list to 1 in hardcore survival, else to 0.
// src: PC_PDB_2019 0x140eb0a20
void PlayerCharacter::UpdateHardcoreSettingsFormList() const {
    BGSListForm* list = HardcoreModeSettingsFormList_pForm;
    if (list) {
        float value = GetDifficultyLevel() == DIFFICULTY_SURVIVAL_HARDCORE ? 1.0f : 0.0f;
        for (TESForm* form : *list) {
            if (form && form->formType == 0xb) {
                static_cast<TESGlobal*>(form)->value = value;
            }
        }
    }
}
}   // namespace ns_PlayerCharacter_UpdateHardcoreSettingsFormList

// @f4 0x140eb0ab0  game/ai/PlayerCharacter.cpp:10338
namespace ns_PlayerCharacter_PlayMagicFailureSound {
extern "C" bool BSSoundHandle_IsValid(void* self);
extern "C" void BSSoundHandle_Stop(void* self);
extern "C" void BSSoundHandle_SetObjectToFollow(void* self, void* form);
extern "C" void BSSoundHandle_Play(void* self);
extern "C" void* MagicSystem_GetMagicFailureSound(uint32_t formId);
extern "C" void* Actor_PlayASound(void* self, void** out, void* form, uint32_t a);

struct PlayerCharacter {
    uint8_t unk00[0x9d0];
    void* MagicFailureSound;
};

extern "C" void PlayerCharacter_PlayMagicFailureSound(PlayerCharacter* self, uint32_t aeSpellType)
{
    if (BSSoundHandle_IsValid(&self->MagicFailureSound)) {
        BSSoundHandle_Stop(&self->MagicFailureSound);
        void** vtbl = *reinterpret_cast<void***>(self);
        void* form = reinterpret_cast<void*(*)(void*)>(vtbl[0x8c])(self);
        BSSoundHandle_SetObjectToFollow(&self->MagicFailureSound, form);
        BSSoundHandle_Play(&self->MagicFailureSound);
        return;
    }
    void* form = MagicSystem_GetMagicFailureSound(aeSpellType);
    if (form != nullptr) {
        void* out;
        void* result = Actor_PlayASound(self, &out, form, 0);
        self->MagicFailureSound = *reinterpret_cast<void**>(result);
    }
}
}   // namespace ns_PlayerCharacter_PlayMagicFailureSound

// @f4 0x140eb0eb0  game/ai/PlayerCharacter.cpp:13610
namespace ns_PlayerCharacter_Update1stPersonLights {
struct NiPoint3
{
    NiPoint3 operator+(const NiPoint3& other) const
    {
        NiPoint3 result = { x + other.x, y + other.y, z + other.z };
        return result;
    }

    float x;
    float y;
    float z;
};

struct Node
{
    char pad000[0xa0];
    NiPoint3 worldTranslate;    // 0xa0
};

// An attached node and whether it follows its owner.
struct Attachment
{
    Node* node;
    bool follows;                       // 0x08
};

// A position in the attachment array.
struct AttachmentIterator
{
    AttachmentIterator(Attachment* position) : position(position) {}

    bool operator!=(const AttachmentIterator& other) const { return position != other.position; }
    AttachmentIterator& operator++() { ++position; return *this; }
    Attachment* operator->() const { return position; }

    Attachment* position;
};

class PlayerCharacter
{
public:
    virtual void Slot000();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Slot005();
    virtual void Slot006();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void Slot050();
    virtual void Slot051();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void Slot076();
    virtual void Slot077();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void Slot112();
    virtual void Slot113();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void Slot139();
    virtual void Slot140();
    virtual void GetFullyLoaded3D();
    virtual bool Is3rdPersonVisible();             // 0x470: true when attachments must not be moved

    void PlayerCharacter_Update1stPersonLights(const NiPoint3& offset);

    char pad008[0x7b0 - 0x8];
    Attachment* PlayerLights_pBuffer;  // 0x7b0
    uint32_t PlayerLights_iAllocSize;        // 0x7b8
    uint32_t pad7bc;
    uint32_t PlayerLights_iSize;           // 0x7c0
};

// Moves the world position of every following attachment by offset.
void PlayerCharacter::PlayerCharacter_Update1stPersonLights(const NiPoint3& arOffset)
{
    if (Is3rdPersonVisible())
        return;
    Attachment* final = 0;
    Attachment* first = 0;
    if (PlayerLights_iSize)
    {
        first = PlayerLights_pBuffer;
        final = PlayerLights_pBuffer + PlayerLights_iSize;
    }
    for (AttachmentIterator it(first), last(final); it != last; ++it)
    {
        if (it->follows)
            it->node->worldTranslate = it->node->worldTranslate + arOffset;
    }
}
}   // namespace ns_PlayerCharacter_Update1stPersonLights

// @f4 0x140eb0f60  game/ai/PlayerCharacter.cpp:13625
namespace ns_PlayerCharacter_EnableTorchLight {
// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        explicit iterator(T* apItem) : pItem(apItem) {}
        bool operator!=(const iterator& arRhs) const { return pItem != arRhs.pItem; }
        iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        T& operator*() const { return *pItem; }
        T* operator->() const { return pItem; }

    private:
        T* pItem;
    };

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(data) + size); }
};

class NiLight;
class PlayerCharacter;


// src: PC_PDB_2019 (BipedAnim: the first-person flag in bit 0 at 0x108)
class BipedAnim
{
public:
    static bool FadeNodeOrParentCulled(NiAVObject* apObject);

    char cBipedData[0x108];
    unsigned char ucFlags;   // 0x108
};

// src: PC_PDB_2019 (BSLight: its NiLight at 0xb8)
class BSLight
{
public:
    char cLightData[0xb8];
    NiLight* pLight;   // 0xb8
};

// The torch light's equipped nodes (one per view).
struct TorchNode
{
    NiAVObject* pNode;     // 0x0
    bool bFirstPerson;     // 0x8
};

// Hands the torch light the lit equipment of one view.
struct TorchLightFunctor
{
    PlayerCharacter* pPlayer;
    const bool* pbFirstPerson;
};

// The player's equipment (names assumed).
class AIProcess
{
public:
    void AIProcess_ForEachEquippedItem_lambda_f601dcb3(char acEquipSlot, TorchLightFunctor& arFunctor);
};

// src: PC_PDB_2019 (TESObjectREFR::SetLight)
class TESObjectREFR
{
public:
    void SetLight(NiLight* apLight, BSLight* apBSLight);
};

// src: PC_PDB_2019 (SIT_SLEEP_STATE: 3 and up is sitting or sleeping in place)
enum SIT_SLEEP_STATE
{
    SIT_SLEEP_STATE_NORMAL = 0,
    SIT_SLEEP_STATE_IS_SITTING = 3,
};

// src: PC_PDB_2019 (PlayerCharacter: the torch lights at 0xc28 (first person) and 0xc30, the torch nodes at 0x7b0)
class PlayerCharacter
{
public:
    virtual ~PlayerCharacter();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unknown028();
    virtual void Unknown030();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void Unknown190();
    virtual void Unknown198();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void Unknown260();
    virtual void Unknown268();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void Unknown380();
    virtual void Unknown388();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual BipedAnim* GetBiped(bool abFirstPerson) const;   // slot 139 (+0x458)

    void EnableTorchLight();
    SIT_SLEEP_STATE GetSitSleepState() const { return static_cast<SIT_SLEEP_STATE>(uiSitSleepState); }

    char cPlayerData08[0x134 - 0x8];
    unsigned int uiActorFlags0 : 1;      // 0x134
    unsigned int uiSitSleepState : 3;
    unsigned int uiActorFlags1 : 28;
    char cPlayerData138[0x300 - 0x138];
    AIProcess* pEquippedItems;       // 0x300
    char cPlayerData308[0x7b0 - 0x308];
    BSTArray<TorchNode> kTorchNodes;     // 0x7b0
    char cPlayerData7c8[0xc28 - 0x7c8];
    BSLight* pFirstPersonTorchLight;     // 0xc28
    BSLight* pThirdPersonTorchLight;     // 0xc30
};

// Turns on the torch light of the current view and shows the torch nodes of that view only.
// src: PC_PDB_2019 0x140eb0f60
void PlayerCharacter::EnableTorchLight()
{
    bool b1stperson = GetBiped(false)->ucFlags & 1;
    if (pFirstPersonTorchLight || pThirdPersonTorchLight)
    {
        TorchLightFunctor kFunctor = { this, &b1stperson };
        pEquippedItems->AIProcess_ForEachEquippedItem_lambda_f601dcb3(0x22, kFunctor);
        BSLight* pLight = b1stperson ? pFirstPersonTorchLight : pThirdPersonTorchLight;
        reinterpret_cast<TESObjectREFR*>(this)->SetLight(pLight ? pLight->pLight : 0, pLight);
    }
    for (BSTArray<TorchNode>::iterator it = kTorchNodes.begin(), itEnd = kTorchNodes.end(); it != itEnd; ++it)
    {
        it->pNode->SetAppCulled(!(b1stperson == it->bFirstPerson && !BipedAnim::FadeNodeOrParentCulled(it->pNode) && GetSitSleepState() >= SIT_SLEEP_STATE_IS_SITTING));
    }
}
}   // namespace ns_PlayerCharacter_EnableTorchLight

// @f4 0x140eb1070  game/ai/PlayerCharacter.cpp:13569
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_PlayerCharacter_UpdateRefLight {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

class NiNode;
class NiTimeController;
class NiExtraDataContainer;
// Partial views. The light transform and the two ownership roles are inferred.
class NiLight : public NiRefObject {
public:
    BSFixedString name;
    NiTimeController* controller;
    NiExtraDataContainer* extra;
    NiNode* parent;
    NiTransform local;
    NiTransform world;
};
struct PlayerLight {
    NiLight* light;
    bool relativeToPlayer;
};
class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    long uiRefCount;
};
struct EquipmentRefs {
    TBO_InstanceData* instance;
    const void* equipSlot;
    const void* equipData;
    NiRefObject* model;

    void Release() {
        NiRefObject* currentModel = model;
        if (currentModel) currentModel->DecRefCount();
        TBO_InstanceData* old = instance;
        if (old && !_InterlockedDecrement(&old->uiRefCount))
            delete old;
    }
};
struct EquippedItem { TESBoundObject* object; EquipmentRefs refs; };
void BSTArrayBase_ctor(BSTArrayBase*);
void BSTArrayBase_dtor(BSTArrayBase*);
struct TorchArray : BSScrapArrayAllocator, BSTArrayBase {
    void Initialize() {
        heap = nullptr;
        data = nullptr;
        capacity = 0;
        BSTArrayBase_ctor(this);
    }
    void Clear() {
        EquippedItem* item = static_cast<EquippedItem*>(data);
        if (item) {
            if (size) {
                uintptr_t refs = reinterpret_cast<uintptr_t>(&item->refs);
                size_t remaining = size;
                do {
                    reinterpret_cast<EquipmentRefs*>(refs)->Release();
                    refs += sizeof(EquippedItem); // Q14: iterate over the same subobject at the item stride.
                } while (--remaining);
            }
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

template<class T>
struct LightIterator {
    T* cursor;
    LightIterator(T* p) : cursor(p) {}
    T*& unwrap() { return cursor; }
    LightIterator(const LightIterator& other) : cursor(other.cursor) {}
};

class PlayerCharacter;
struct CollectTorches {
    TorchArray& items;
};
struct UpdateTorch {
    PlayerCharacter* player;
    float& delta;
};
void AIProcess_ForEachEquippedItem_lambda_d835c3fd(AIProcess*, unsigned char, const CollectTorches&);
int PlayerCharacter_lambda_a9a889ce_operator_call(const UpdateTorch*, const EquippedItem&);

class PlayerCharacter : public Actor {
public:
    virtual void UpdateRefLight(float afDelta);

    // src: PC_PDB_2019 PlayerCharacter::PlayerLights, not in the shared headers yet.
    BSTArray<PlayerLight,BSTArrayHeapAllocator>& GetPlayerLights() {
        return *reinterpret_cast<BSTArray<PlayerLight,BSTArrayHeapAllocator>*>(reinterpret_cast<char*>(this) + 0x7b0);
    }

    bool SkipLightTranslation() {
        typedef bool (*Query)(PlayerCharacter*);
        return (*reinterpret_cast<Query**>(this))[142](this);
    }
};

// src: PC_PDB_2019 0x140eb1070
void PlayerCharacter::UpdateRefLight(float afDelta) {
    TorchArray torchArray;
    torchArray.Initialize();
    CollectTorches collect = {torchArray};
    AIProcess_ForEachEquippedItem_lambda_d835c3fd(pCurrentProcess, 0x22, collect);
    UpdateTorch update = {this, afDelta};
    EquippedItem* first = static_cast<EquippedItem*>(torchArray.data);
    LightIterator<EquippedItem> it = torchArray.size == 0 ? nullptr : first;
    LightIterator<EquippedItem> end = torchArray.size == 0 ? nullptr : first + torchArray.size;
    // Q14: keep both advancing iterators by reference.
    EquippedItem*& itRef = it.unwrap();
    while (itRef != end.cursor) {
        if (PlayerCharacter_lambda_a9a889ce_operator_call(&update, *itRef) != 1) break;
        ++itRef;
    }
    const NiPoint3 location = data.Location;
    if (!SkipLightTranslation()) {
        auto& lights = GetPlayerLights();
        LightIterator<PlayerLight> light = lights.size == 0 ? nullptr : static_cast<PlayerLight*>(lights.data);
        LightIterator<PlayerLight> last = lights.size == 0 ? nullptr : static_cast<PlayerLight*>(lights.data) + lights.size;
        for (PlayerLight*& entry = light.unwrap(); entry != last.cursor; ++entry) {
            if (entry->relativeToPlayer) {
                NiLight* ref = entry->light;
                ref->world.m_Translate = location + ref->world.m_Translate;
            }
        }
    }
    torchArray.Clear();
}
}   // namespace ns_PlayerCharacter_UpdateRefLight
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x140eb1280  game/ai/PlayerCharacter.cpp:13477
namespace ns_PlayerCharacter_SetLightPointer {
struct PlayerCharacter {
    uint8_t unk00[0xc28];
    RefCounted* sp1stPersonLight;
    RefCounted* sp3rdPersonLight;
};

extern "C" void PlayerCharacter_SetLightPointer(PlayerCharacter* self, RefCounted* apLight, bool abFirstPerson)
{
    RefCounted* old;
    if (abFirstPerson) {
        old = self->sp1stPersonLight;
        if (old == apLight) {
            return;
        }
        if (apLight != nullptr) {
            _InterlockedIncrement(&apLight->refCount);
        }
        self->sp1stPersonLight = apLight;
    } else {
        old = self->sp3rdPersonLight;
        if (old == apLight) {
            return;
        }
        if (apLight != nullptr) {
            _InterlockedIncrement(&apLight->refCount);
        }
        self->sp3rdPersonLight = apLight;
    }
    if (old != nullptr) {
        if (_InterlockedDecrement(&old->refCount) == 0) {
            void** vtbl = *reinterpret_cast<void***>(old);
            reinterpret_cast<void(*)(RefCounted*)>(vtbl[1])(old);
        }
    }
}
}   // namespace ns_PlayerCharacter_SetLightPointer

// @f4 0x140eb12e0  game/ai/PlayerCharacter.cpp:13489
namespace ns_PlayerCharacter_ReAddLights {

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

class NiLight : public NiRefObject
{
};


class ShadowSceneNode
{
public:
    BSLight* GetLight(NiLight* apLight);
    void AddLight(BSLight* apLight);
    BSLight* AddLight(NiLight* apLight, bool abStatic);
};

extern ShadowSceneNode* BSShaderManager_St;

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        explicit iterator(T* apItem) : pItem(apItem) {}
        T* operator->() const { return pItem; }
        T& operator*() const { return *pItem; }
        iterator& operator++() { ++pItem; return *this; }
        bool operator!=(const iterator& arOther) const { return pItem != arOther.pItem; }
        T* pItem;
    };

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(Allocator::data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(Allocator::data) + size); }
};

struct Block64
{
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
    uint64_t q3;
    uint64_t q4;
    uint64_t q5;
    uint64_t q6;
    uint64_t q7;
};

struct Block256
{
    Block64 b0;
    Block64 b1;
    Block64 b2;
    Block64 b3;
};

struct ActorBaseLayout
{
    Block256 b000;
    Block256 b100;
    Block256 b200;
    Block256 b300;
    Block64 b400;
    Block64 b440;
    uint64_t q480;
    uint64_t q488;
};


extern "C" void Actor_ReAddCasterLights(Actor* apActor, ShadowSceneNode* apSceneNode);

struct PlayerPreLightsFields
{
    Block256 b490;
    Block256 b590;
    Block256 b690;
    uint64_t q790;
    uint64_t q798;
    uint64_t q7A0;
    uint64_t q7A8;
};

struct PlayerPostLightsFields
{
    Block256 b7C8;
    Block256 b8C8;
    Block256 b9C8;
    Block256 bAC8;
    Block64 bBC8;
    uint64_t qC08;
    uint64_t qC10;
    uint64_t qC18;
    uint64_t qC20;
};

class PlayerCharacter : public Actor
{
public:
    void ReAddLights();

    PlayerPreLightsFields kPreLights;
    BSTArray<BSTTuple<NiPointer<NiLight>, bool>, BSTArrayHeapAllocator> PlayerLights;
    PlayerPostLightsFields kPostLights;
    NiPointer<BSLight> sp1stPersonLight;
    NiPointer<BSLight> sp3rdPersonLight;
    NiPointer<BSLight> spPipboyLight;
    NiPointer<NiLight> spNiPipboyLight;
};

// src: PC_PDB_2019 0x140eb12e0
void PlayerCharacter::ReAddLights()
{
    ShadowSceneNode* pShadowSceneNode = BSShaderManager_St;
    if (!pShadowSceneNode)
        return;

    if (spPipboyLight && spNiPipboyLight && !pShadowSceneNode->GetLight(spNiPipboyLight))
        pShadowSceneNode->AddLight(spPipboyLight);

    if (sp1stPersonLight)
        pShadowSceneNode->AddLight(sp1stPersonLight);

    if (sp3rdPersonLight)
        pShadowSceneNode->AddLight(sp3rdPersonLight);

    for (BSTArray<BSTTuple<NiPointer<NiLight>, bool>, BSTArrayHeapAllocator>::iterator it = PlayerLights.begin(), itEnd = PlayerLights.end(); it != itEnd; ++it)
    {
        if (!pShadowSceneNode->GetLight(it->first))
            pShadowSceneNode->AddLight(it->first, false);
    }

    Actor_ReAddCasterLights(this, pShadowSceneNode);
}
}   // namespace ns_PlayerCharacter_ReAddLights

// @f4 0x140eb1560  game/ai/PlayerCharacter.cpp:12629
namespace ns_PlayerCharacter_OnPlayerAction {
enum DEFAULT_OBJECT {
    kActionLeftAttack = 0x21,
    kActionRightAttack = 0x25,
    kActionRightRelease = 0x27,
    kActionLeftPowerAttack = 0x3a,
    kActionRightPowerAttack = 0x3b,
    kActionDualPowerAttack = 0x3c,
    kActionReload = 0x6c,
    kActionFireSingle = 0x71,
    kActionFireCharge = 0x72,
    kActionFireAuto = 0x74
};
enum PLAYER_ACTION {};
enum ATTACK_STATE_ENUM {};
class BGSEquipIndex {
public:
    unsigned uiIndex;
    BGSEquipIndex(unsigned index) : uiIndex(index) {}
};
class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    volatile long refCount;
};
class TESObjectWEAP {
public:
    char baseData[0x198];
    struct Data {
        char instanceData[0x137];
        signed char eType;
    } WeaponData;
    bool IsMelee() const { return unsigned(WeaponData.eType + 1) <= 7; }
    bool IsGun() const { return WeaponData.eType >= 7 && WeaponData.eType <= 9; }
};
template<class T> class BGSObjectInstanceT {
public:
    T* object;
    TBO_InstanceData* instanceData;
    void Release() {
        TBO_InstanceData* data = instanceData;
        if (data && _InterlockedDecrement(&data->refCount) == 0)
            delete data;
    }
};
class AIProcess;
class TESObjectREFR {};
class Actor : public TESObjectREFR {
public:
    struct VTable {
        void* precedingMethods[254];
        bool (*IsInCombat)(const Actor*);
    };
    const VTable* methods;
    char actorData[0x300 - 8];
    AIProcess* pCurrentProcess;
    BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(BGSEquipIndex index) const;
    ATTACK_STATE_ENUM GetAttackState(BGSEquipIndex index) const;
};
class TESActionData {
public:
    char actionData[0x10];
    TESObjectREFR* spTargetRef;
    char animationData[0x18];
    BSFixedString TargetAnimEvent;
};
class PlayerCharacter : public Actor {
public:
    char playerData[0xce4 - 0x308];
    DEFAULT_OBJECT aeAnimationObjectAction;
    void AddPlayerAction(PLAYER_ACTION action, TESObjectREFR* object);
    void OnPlayerAction(DEFAULT_OBJECT aeAction, TESActionData* apActionData);
};
class CombatDialogueManager {
public:
    bool StartDialogue(Actor*, TESObjectREFR*, int, int, bool, float) const;
};
class VATS {
public:
    void ProcessAttack(bool, TESObjectREFR*);
};
class AIProcess {
public:
    void SetupFireSounds(const Actor&, const BGSObjectInstanceT<TESObjectWEAP>&, BGSEquipIndex) const;
};
namespace WeaponAttack { struct Event { TESObjectWEAP* weapon; }; }
template<class T> class BSTEventSource {
public:
    void Notify(const T&);
};
extern BSTEventSource<WeaponAttack::Event>& WeaponAttack_QEventSource();
extern unsigned BSFixedString_QLength(const BSFixedString*);
extern const float real_bf800000;
extern const BGSEquipIndex BGSEquipIndex_DEFAULT;
extern CombatDialogueManager* BSTSingletonSDMBase_pinstanceS_CombatDialogueManager;
extern VATS* BSTSingletonSDMBase_pinstanceS_VATS;

// src: PC_PDB_2019 0x140eb1560
void PlayerCharacter::OnPlayerAction(DEFAULT_OBJECT aeAction, TESActionData* apActionData) {
    bool secondary = aeAction == kActionLeftAttack || aeAction == kActionLeftPowerAttack;
    BGSEquipIndex index(static_cast<unsigned char>(secondary));
    BGSObjectInstanceT<TESObjectWEAP> weapon = GetCurrentWeapon(index);
    int type = weapon.object ? weapon.object->WeaponData.eType : 0;
    switch (aeAction) {
    case kActionLeftPowerAttack:
    case kActionRightPowerAttack:
    case kActionDualPowerAttack:
        if (GetAttackState(BGSEquipIndex_DEFAULT) == 6)
            BSTSingletonSDMBase_pinstanceS_CombatDialogueManager->StartDialogue(this, 0, 3, 27, false, real_bf800000);
    case kActionLeftAttack:
    case kActionRightAttack:
        if (GetAttackState(BGSEquipIndex_DEFAULT) >= 1 && GetAttackState(BGSEquipIndex_DEFAULT) <= 2 &&
            ((weapon.object && weapon.object->IsMelee()) || (type == 0 && aeAction == kActionRightAttack))) {
            TESObjectREFR* target = apActionData->spTargetRef;
            VATS* vats = BSTSingletonSDMBase_pinstanceS_VATS;
            vats->ProcessAttack(BSFixedString_QLength(&apActionData->TargetAnimEvent) != 0, target);
        }
        break;
    case kActionRightRelease:
        if (weapon.object && weapon.object->IsGun()) {
            if (!methods->IsInCombat(this))
                AddPlayerAction(static_cast<PLAYER_ACTION>(3), 0);
            TESObjectREFR* target = apActionData->spTargetRef;
            VATS* vats = BSTSingletonSDMBase_pinstanceS_VATS;
            vats->ProcessAttack(BSFixedString_QLength(&apActionData->TargetAnimEvent) != 0, target);
            WeaponAttack::Event event = {weapon.object};
            WeaponAttack_QEventSource().Notify(event);
        }
        break;
    case kActionFireSingle:
    case kActionFireCharge:
    case kActionFireAuto:
        if (weapon.object) {
            BSTSingletonSDMBase_pinstanceS_VATS->ProcessAttack(false, 0);
            WeaponAttack::Event event = {weapon.object};
            WeaponAttack_QEventSource().Notify(event);
        }
        break;
    case kActionReload:
        if (weapon.object)
            pCurrentProcess->SetupFireSounds(*this, weapon, BGSEquipIndex_DEFAULT);
        break;
    }
    aeAnimationObjectAction = aeAction;
    weapon.Release();
}
}   // namespace ns_PlayerCharacter_OnPlayerAction

// @f4 0x140eb1840  game/ai/PlayerCharacter.cpp:10446
namespace ns_PlayerCharacter_GetNumberOfFollowers {

struct AutoWriteLock {
    explicit AutoWriteLock(BSReadWriteLock* l) : lock(l) {
        lock->LockForWrite();
    }
    void Release() {
        if (lock) {
            lock->UnlockWrite();
        }
    }
    BSReadWriteLock* lock;
};

class ExtraDataList {
public:
    void* unk000;
    BSExtraData* ExtraData_pHead;
    void* ExtraData_ppTail;
    void* ExtraData_pFlags;
    BSReadWriteLock lock;
};

BSExtraData* GetFollowerExtraData(const ExtraDataList* list);

class TESFileArray;
class TESBoundObject;
class BGSInventoryList;
struct TESObjectREFR {
    void* unk000;
    TESFileArray* SourceFiles_pArray;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* pSinksA_pBuffer;
    void* unk070;
    void* unk078;
    void* pPendingRegistersA_pBuffer;
    void* unk088;
    void* unk090;
    void* pPendingUnregistersA_pBuffer;
    void* unk0a0;
    void* unk0a8;
    void* unk0b0;
    TESObjectCELL* pParentCell;
    void* unk0c0;
    void* unk0c8;
    void* unk0d0;
    void* unk0d8;
    TESBoundObject* data_pObjectReference;
    void* unk0e8;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    ExtraDataList* extraList;
};

extern TESObjectREFR* pPlayer_2;

struct FollowerList;
struct CountContext {
    void* owner;
    uint32_t* count;
};
void BSTArray_ConditionalRemove_lambda_91616393(FollowerList* list, CountContext& context, bool flag);

struct PlayerCharacter {
    uint32_t PlayerCharacter_GetNumberOfFollowers();
};

// Counts the player's followers matching this counter.
uint32_t PlayerCharacter::PlayerCharacter_GetNumberOfFollowers() {
    uint32_t ifollowers = 0;
    AutoWriteLock locker(&pPlayer_2->extraList->lock);
    ExtraDataList* list = pPlayer_2->extraList;
    BSExtraData* extra = GetFollowerExtraData(list);
    if (extra) {
        CountContext context;
        context.owner = this;
        context.count = &ifollowers;
        BSTArray_ConditionalRemove_lambda_91616393(reinterpret_cast<FollowerList*>(reinterpret_cast<uint8_t*>(extra) + 0x18), context, true);
    }
    uint32_t result = ifollowers;
    locker.Release();
    return result;
}
}   // namespace ns_PlayerCharacter_GetNumberOfFollowers

// @f4 0x140eb19a0  game/ai/PlayerCharacter.cpp:10530
extern "C" void PlayerCharacter_ResetInsufficientChargeMessage(void* rcx, uint8_t r8)
{
    uint8_t* target = (uint8_t*)((uint8_t*)rcx + 0xdfe);

    if ((r8 & 1) != 0)
    {
        *target &= 0xbf;
    }

    if ((r8 & 2) != 0)
    {
        *target &= 0x7f;
    }
}

// @f4 0x140eb19c0  game/ai/PlayerCharacter.cpp:10497
namespace ns_PlayerCharacter_ShowInsufficientChargeMessage {
struct BGSEquipIndex {};

struct PlayerCharacter
{
    uint8_t unk000[0xdfe];
    uint8_t flags;
    void ShowInsufficientChargeMessage(BGSEquipIndex);
};

int Actor_GetMagicCastingSource_BGSEquipIndex(PlayerCharacter* object);
void* MagicSystem_GetCannotCastString(uint32_t kind);
void SendHUDMessage_ShowHUDMessage(void* ptr, uint32_t mode, uint8_t flagA, uint8_t flagB);
void TutorialMenu_OpenTutorialMenu(uint32_t value);

void PlayerCharacter::ShowInsufficientChargeMessage(BGSEquipIndex)
{
    uint8_t flags;
    if (!Actor_GetMagicCastingSource_BGSEquipIndex(this))
    {
        flags = this->flags;
        if ((flags & 0x40) != 0)
            return;
        flags |= 0x40;
    }
    else
    {
        flags = this->flags;
        if ((flags & 0x80) != 0)
            return;
        flags |= 0x80;
    }
    this->flags = flags;
    void* result = MagicSystem_GetCannotCastString(MagicSystem::NOCAST_ITEM_CHARGE);
    SendHUDMessage_ShowHUDMessage(result, 0, 1, 1);
    TutorialMenu_OpenTutorialMenu(DO_HELP_WEAPON_CHARGE);
}
}   // namespace ns_PlayerCharacter_ShowInsufficientChargeMessage

// @f4 0x140eb1c10  game/ai/PlayerCharacter.cpp:10541
namespace ns_PlayerCharacter_GetLastSpaceForDoor {
class TESObjectDOOR
{
public:
    uint8_t pad00[0x14];
    uint32_t formID;
};

struct RandomDoorSpaceNode
{
    RandomDoorSpaceNode* next;
    uint32_t key;
    uint8_t value;
};

class NiTMapBase
{
public:
    virtual void slot0();
    virtual uint32_t getBucket(uint32_t key) const;
    virtual bool compare(uint32_t key, uint32_t nodeKey) const;
    uint64_t unk08;
    RandomDoorSpaceNode** buckets;
};

class PlayerCharacter
{
    uint8_t pad00[0x890];
public:
    NiTMapBase RandomDoorSpaceMap;
    unsigned char GetLastSpaceForDoor(TESObjectDOOR* apDoor);
};

// src: PC_PDB_2019 0x140eb1c10
unsigned char PlayerCharacter::GetLastSpaceForDoor(TESObjectDOOR* apDoor)
{
    unsigned char result = 0xff;

    if (apDoor != nullptr)
    {
        uint32_t key = apDoor->formID;
        NiTMapBase* map = &this->RandomDoorSpaceMap;
        uint32_t bucket = map->getBucket(key);
        RandomDoorSpaceNode* node = map->buckets[bucket];

        while (node != nullptr)
        {
            if (map->compare(key, node->key))
            {
                result = node->value;
                break;
            }
            node = node->next;
        }
    }
    return result;
}
}   // namespace ns_PlayerCharacter_GetLastSpaceForDoor

// @f4 0x140eb1cb0  game/ai/PlayerCharacter.cpp:10554
extern "C" {
    extern void NiTMapBase_SetAt_uchar(void* rcx, uint32_t rdx);
}

struct PlayerCharacter_SetLastSpaceForDoor_Param
{
    uint8_t unk00[0x14];
    uint32_t val;
};

extern "C" void PlayerCharacter_SetLastSpaceForDoor(void* rcx, PlayerCharacter_SetLastSpaceForDoor_Param* rdx)
{
    if (rdx != nullptr)
    {
        uint32_t val = rdx->val;
        void* adjusted_rcx = (uint8_t*)rcx + 0x890;
        NiTMapBase_SetAt_uchar(adjusted_rcx, val);
    }
}

// @f4 0x140eb1d50  game/ai/PlayerCharacter.cpp:10910
namespace ns_PlayerCharacter_ModWarnToLeave {
extern float fWarningTimer_uValue_str;
extern float AITimer_fTimer;

struct PlayerCharacter {
    uint8_t pad0[0xa18];
    uint32_t WarnToLeaveTimeStamp;
    void ModWarnToLeave();
};

void PlayerCharacter::ModWarnToLeave()
{
    float stamp = AITimer_fTimer + fWarningTimer_uValue_str;
    WarnToLeaveTimeStamp = *(uint32_t*)&stamp;
}
}   // namespace ns_PlayerCharacter_ModWarnToLeave

// @f4 0x140eb1d80  game/ai/PlayerCharacter.cpp:10919
namespace ns_PlayerCharacter_QIsBusyActivatingTeleportDoor {
extern "C" {
    extern float AITimer_fTimer;
}

struct PlayerCharacter {
    uint8_t unk00[0xa1c];
    float UsingTeleportDoorTimeStamp;
};

extern "C" bool PlayerCharacter_QIsBusyActivatingTeleportDoor(const PlayerCharacter* self)
{
    float val = self->UsingTeleportDoorTimeStamp;
    float sub = AITimer_fTimer;
    val -= sub;
    if (val > 0.0f)
    {
        return true;
    }
    else
    {
        return false;
    }
}
}   // namespace ns_PlayerCharacter_QIsBusyActivatingTeleportDoor

// @f4 0x140eb1da0  game/ai/PlayerCharacter.cpp:10925
namespace ns_PlayerCharacter_SetBusyActivatingTeleportDoor {
extern float fTeleportDoorActivatePlayerBusyTimer_uValue_str; // the delay
extern float AITimer_fTimer; // the running game time, in seconds

// Reasoned: schedules the next update (0xa1c) one delay from now.
struct PlayerCharacter
{
    void PlayerCharacter_SetBusyActivatingTeleportDoor();

    uint8_t unk000[0xa1c];
    float   UsingTeleportDoorTimeStamp; // 0xa1c
};

void PlayerCharacter::PlayerCharacter_SetBusyActivatingTeleportDoor()
{
    UsingTeleportDoorTimeStamp = AITimer_fTimer + fTeleportDoorActivatePlayerBusyTimer_uValue_str;
}
}   // namespace ns_PlayerCharacter_SetBusyActivatingTeleportDoor

// @f4 0x140eb1dc0  game/ai/PlayerCharacter.cpp:15031
namespace ns_PlayerCharacter_SetAIControlledPackage {
extern "C" void* Actor_QMovementControllerNPC(void* self);
extern "C" void MovementControllerNPC_SetAIDriven(void* self);
extern "C" void Actor_StopSprinting(void* self);
extern "C" void TESObjectREFR_ReenableInputForPlayer();
extern "C" void MovementControllerNPC_SetControlsDriven(void* self);
extern "C" void* BSTSingletonSDMBase_pinstanceS_PlayerControls;

struct PlayerCharacter {
    uint8_t unk00[0xdfe];
    uint8_t flags_dfe;
};

extern "C" void PlayerCharacter_SetAIControlledPackage(PlayerCharacter* self, bool abTF)
{
    if (abTF) {
        void* p = Actor_QMovementControllerNPC(self);
        MovementControllerNPC_SetAIDriven(*reinterpret_cast<void**>(p));
        Actor_StopSprinting(self);
        *(reinterpret_cast<uint8_t*>(BSTSingletonSDMBase_pinstanceS_PlayerControls) + 0x88) = 0;
    } else {
        TESObjectREFR_ReenableInputForPlayer();
        void* p = Actor_QMovementControllerNPC(self);
        MovementControllerNPC_SetControlsDriven(*reinterpret_cast<void**>(p));
    }
    self->flags_dfe &= 0xfd;
    self->flags_dfe |= static_cast<uint8_t>((abTF & 1) * 2);
}
}   // namespace ns_PlayerCharacter_SetAIControlledPackage

// @f4 0x140eb1f00  game/ai/PlayerCharacter.cpp:10990
namespace ns_PlayerCharacter_GetBumpedRef {

class TESObjectREFR
{
public:
    static TESObjectREFR* FindReferenceFor3D(NiAVObject* apObject);

    char pad[0x20];
    RefCount handle;
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* p) throw() : m_pObject(p)
    {
        if (p)
            _InterlockedIncrement(&p->handle.count);
    }
    ~NiPointer() throw()
    {
        if (m_pObject)
        {
            RefCount* c = &m_pObject->handle;
            if (((_InterlockedExchangeAdd(&c->count, -1) - 1) & 0x3ff) == 0)
                c->DeleteThis();
        }
    }
    T* m_pObject;
};

class bhkNPCollisionObject
{
public:
    NiAVObject* GetSceneObject() const { return m_pkSceneObject; }
    char pad[0x10];
    NiAVObject* m_pkSceneObject;      // 0x10
};

class bhkCharacterController
{
public:
    bhkNPCollisionObject* GetSupportBody() const;
    bhkNPCollisionObject* GetBumpedBody() const;
};

class Actor
{
public:
    bhkCharacterController* GetCharController() const;
};

class PlayerCharacter : public Actor
{
public:
    TESObjectREFR* GetBumpedRef();
};

// src: PC_PDB_2019 0x140eb1f00
TESObjectREFR* PlayerCharacter::GetBumpedRef()
{
    TESObjectREFR* result = 0;
    bhkCharacterController* controller = GetCharController();
    if (controller)
    {
        if (controller->GetSupportBody() != controller->GetBumpedBody())
        {
            bhkNPCollisionObject* body = controller->GetBumpedBody();
            NiAVObject* node = body ? body->GetSceneObject() : 0;
            if (node)
            {
                TESObjectREFR* found = TESObjectREFR::FindReferenceFor3D(node);
                if (found)
                {
                    NiPointer<TESObjectREFR> ref(found);
                    result = found;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_PlayerCharacter_GetBumpedRef

// @f4 0x140eb1fa0  game/ai/PlayerCharacter.cpp:11008
namespace ns_PlayerCharacter_GetBumpedActor {
class Actor;
class PlayerCharacter;
class TESObjectREFR;
class bhkCharacterController;
class Actor {
public:
    bhkCharacterController * GetCharController() const;
};
class PlayerCharacter {
public:
    Actor * GetBumpedActor();
};
class TESObjectREFR {
public:
    static TESObjectREFR * FindReferenceFor3D(NiAVObject *);
};
class bhkCharacterController {
public:
    bhkCharacterController * GetBumpedCharacterController() const;
};

// Drops one reference of a reference-counted object and deletes it when none are left.
static __forceinline void DecRefCount(uint8_t *obj)
{
    if ((_InterlockedExchangeAdd((long *)(obj + 8), -1) - 1U & 0x3ff) == 0) {
        (*(void (**)(uint8_t *))(*(int64_t *)obj + 8))(obj);
    }
}

// src: PC_PDB_2019 0x140eb1fa0
Actor * PlayerCharacter::GetBumpedActor()
{
    uint8_t *self = (uint8_t *)this;
    uint8_t *v3;
    uint8_t *v4;
    struct { uint8_t *v; } w_v5;

    w_v5.v = (uint8_t *)0x0;
    v3 = ((uint8_t *)(((Actor *)(self))->GetCharController()));
    if (v3 != (uint8_t *)0x0) {
        v3 = ((uint8_t *)(((bhkCharacterController *)(v3))->GetBumpedCharacterController()));
        if (v3 != (uint8_t *)0x0) {
            v4 = ((uint8_t *)(TESObjectREFR::FindReferenceFor3D((NiAVObject *)(*(uint8_t **)(v3 + 0x10)))));
            if (v4 != (uint8_t *)0x0) {
                _InterlockedIncrement((long *)&*(int *)(v4 + 0x28));
                if (v4[0x1a] == (uint8_t)0x41) {
                    w_v5.v = v4;
                }
                DecRefCount(v4 + 0x20);
            }
        }
    }
    return (Actor *)(w_v5.v);
}
}   // namespace ns_PlayerCharacter_GetBumpedActor

// @f4 0x140eb2010  game/ai/PlayerCharacter.cpp:3866
// src: REASONED sets the field to the observed constant.
void SetDwordAtBA4To3F000000(uint32_t* fields) {
    fields[745] = 0x3f000000;
}

// @f4 0x140eb2030  game/ai/PlayerCharacter.cpp:3872
namespace ns_PlayerCharacter_ShouldPivotToFaceCamera {
// src: PC_PDB_2019 0x140eb2030
// PlayerCharacter::ShouldPivotToFaceCamera
// Original source file: Game/AI/PlayerCharacter.cpp

class SettingBool
{
public:
	uint8_t pad000[0x8a];
	unsigned char bEnabled;
};

extern SettingBool* BSTSingletonSDMBase_pinstanceS_PlayerControls;

class PlayerCharacter
{
public:
	uint8_t pad000[0x12c];
	unsigned long uiState134;
	uint8_t pad138[0xba4 - 0x138];
	float fPivotAngle;

	virtual bool ShouldPivotToFaceCamera() const;
};

bool PlayerCharacter::ShouldPivotToFaceCamera() const
{
	if ((uiState134 & 0xe) == 4 && BSTSingletonSDMBase_pinstanceS_PlayerControls->bEnabled == 0)
		goto pivot;

	if (0.0f >= fPivotAngle)
		return false;

pivot:
	return true;
}
}   // namespace ns_PlayerCharacter_ShouldPivotToFaceCamera

// @f4 0x140eb2e10  game/ai/PlayerCharacter.cpp:11033
namespace ns_PlayerCharacter_YieldRequest {
class PlayerCharacter;
struct Crime;

class PlayerCharacter
{

public:
	virtual void V0();
	virtual void GetFormComponentType();
	virtual void InitializeDataComponent();
	virtual void ClearDataComponent();
	virtual void InitComponent();
	virtual void V5();
	virtual void V6();
	virtual void InitializeData();
	virtual void ClearData();
	virtual void Load();
	virtual void LoadPartial();
	virtual void LoadEdit();
	virtual void CreateDuplicateForm();
	virtual void AddChange();
	virtual void RemoveChange();
	virtual void FindInFileFast();
	virtual void CheckSaveGame();
	virtual void SaveGame();
	virtual void LoadGame();
	virtual void InitLoadGame();
	virtual void FinishLoadGame();
	virtual void Revert();
	virtual void InitItemImpl();
	virtual void GetRevertFile();
	virtual void GetDescriptionOwnerFile();
	virtual void GetSavedFormType();
	virtual void GetFormDetailedString();
	virtual void GetKnown();
	virtual void GetRandomAnim();
	virtual void GetPlayable();
	virtual void IsHeadingMarker();
	virtual void IsHeadtrackMarker();
	virtual void GetDangerous();
	virtual void QHasCurrents();
	virtual void GetObstacle();
	virtual void QIsLODLandObject();
	virtual void GetOnLocalMap();
	virtual void GetMustUpdate();
	virtual void SetOnLocalMap();
	virtual void GetIgnoredBySandbox();
	virtual void SetDelete();
	virtual void SetAltered();
	virtual void SaveObjectBound();
	virtual void LoadObjectBound();
	virtual void SavePreviewTransform();
	virtual void LoadPreviewTransform();
	virtual void IsBoundObject();
	virtual void IsObject();
	virtual void IsMagicItem();
	virtual void IsWater();
	virtual void V50();
	virtual void V51();
	virtual void GetRefCount();
	virtual void GetTextForParsedSubTag();
	virtual void Copy();
	virtual void BelongsInGroup();
	virtual void CreateGroupData();
	virtual void GetFormEditorIDLength();
	virtual void GetFormEditorID();
	virtual void SetFormEditorID();
	virtual void IsParentForm();
	virtual void IsParentFormTree();
	virtual void IsFormTypeChild();
	virtual void LoopingActivate();
	virtual void Activate();
	virtual void SetFormID();
	virtual void GetObjectTypeName();
	virtual void QAvailableInGame();
	virtual void GetObjectTemplate();
	virtual void GetPreviewTransform();
	virtual void GetSoundTagComponent();
	virtual void GetFilledSlots();
	virtual void GetFilledSlotsImpl();
	virtual void GetDesirability();
	virtual void Predestroy();
	virtual void PreModelLoaderQueueing();
	virtual void V76();
	virtual void V77();
	virtual void IsTalking();
	virtual void ForceEditorLocation();
	virtual void Update3DPosition();
	virtual void UpdateSoundCallBack();
	virtual void SetDialoguewithPlayer();
	virtual void AddDynamicIdleCRC();
	virtual void GetPreviousDynamicIdleCRCS();
	virtual void GetFullLODRef();
	virtual void SetFullLODRef();
	virtual void GetSequencer();
	virtual void QCanUpdateSync();
	virtual void GetAllowPromoteToPersistent();
	virtual void DoesFloat();
	virtual void CheckForCurrentAliasPackage();
	virtual void GetCurrentScene();
	virtual void SetCurrentScene();
	virtual void UpdateInDialogue();
	virtual void GetExclusiveBranch();
	virtual void SetExclusiveBranch();
	virtual void StopCurrentDialogue();
	virtual void FadeCurrentDialogue();
	virtual void PauseCurrentDialogue();
	virtual void ResumeCurrentDialogue();
	virtual void SetActorCause();
	virtual void GetActorCause();
	virtual void GetActorWidthOrRefDiameter();
	virtual void GetActorHeightOrRefBound();
	virtual void GetStartingAngle();
	virtual void GetStartingLocation();
	virtual void SetStartingPosition();
	virtual void UpdateRefLight();
	virtual void RemoveItem();
	virtual void AddWornOutfitImpl();
	virtual void AddWornItem();
	virtual void V112();
	virtual void V113();
	virtual void SetEquipStateLocked();
	virtual void SendContainerChangedEvent();
	virtual void UnequipArmorFromSlot();
	virtual void RemoveAllObjectsWorn();
	virtual void PostRemoveWornObject();
	virtual void Set3DUpdateFlag();
	virtual void ClearAll3DUpdateFlags();
	virtual void AdjustItemWeight();
	virtual void AddObjecttoContainer();
	virtual void GetLookingAtLocation();
	virtual void GetMagicCaster();
	virtual void GetMagicTarget();
	virtual void IsChild();
	virtual void GetTemplateActorBase();
	virtual void SetTemplateActorBase();
	virtual void GetFaceNodeSkinned();
	virtual void GetFaceNode();
	virtual void ClampToGround();
	virtual void DetachHavok();
	virtual void InitHavok();
	virtual void Load3D();
	virtual void Release3DRelatedData();
	virtual void Set3D();
	virtual void ShouldBackgroundClone();
	virtual void IsReadyForAttach();
	virtual void V139();
	virtual void V140();
	virtual void GetFullyLoaded3D();
	virtual void Is3rdPersonVisible();
	virtual void PopulateGraphProjectsToLoad();
	virtual void GetTESModel();
	virtual void GetVisualsRace();
	virtual void GetPhysicsTransform();
	virtual void GetBoundMin();
	virtual void GetBoundMax();
	virtual void GetBehaviorRootNameOverrides();
	virtual void GetBehaviorRootNameReplacement();
	virtual void GetBehaviorRootData();
	virtual void OnHeadInitialized();
	virtual void InitNonNPCAnimation();
	virtual void CheckAndFixSkinAndBoneOrder();
	virtual void ModifyAnimationUpdateData();
	virtual void ShouldSaveAnimationOnUnloading();
	virtual void ShouldSaveAnimationOnSaving();
	virtual void ShouldPerformRevert();
	virtual void UpdateAnimation();
	virtual void CollectPickNodes();
	virtual void V161();
	virtual void V162();
	virtual void GetCurrentBiped();
	virtual void SetBiped();
	virtual void AttachWeapon();
	virtual void RemoveWeapon();
	virtual void CreateInventoryList();
	virtual void DestroyInventoryList();
	virtual void SetRunsInLow();
	virtual void SetObjectReference();
	virtual void MoveHavok();
	virtual void GetLinearVelocity();
	virtual void ApplyMovementDelta();
	virtual void SetActionComplete();
	virtual void SetMovementComplete();
	virtual void Disable();
	virtual void ResetInventory();
	virtual void GetCurrent3D();
	virtual void V179();
	virtual void V180();
	virtual void V181();
	virtual void V182();
	virtual void OnAddCellPerformQueueReference();
	virtual void DoMoveToHigh();
	virtual void TryMoveToMiddleLow();
	virtual void TryChangeSkyCellActorsProcessLevel();
	virtual void SetDisplayGeometry();
	virtual void TryUpdateActorLastSeenTime();
	virtual void SaveGameTest();
	virtual void GetSaveParentCell();
	virtual void SetParentCell();
	virtual void IsDead();
	virtual void ProcessInWater();
	virtual void ApplyCurrent();
	virtual void GetDecalGroup();
	virtual void InitDefaultWornImpl();
	virtual void HasKeywordHelper();
	virtual void PlayPickUpSound();
	virtual void GetHeading();
	virtual void SetAvoidanceDisabled();
	virtual void DrawWeaponMagicHands();
	virtual void SetPosition();
	virtual void KillDying();
	virtual void Resurrect();
	virtual void PutActorInChairBedQuick();
	virtual void PutActorOnMountQuick();
	virtual void Update();
	virtual void UpdateNoAI();
	virtual void UpdateMotionDrivenState();
	virtual void UpdateCharacterControllerSimulationSettings();
	virtual void PotentiallyFixRagdollState();
	virtual void UpdateNonRenderSafe();
	virtual void ShouldHandleEquipNow();
	virtual void SetCrimeGoldValue();
	virtual void ModCrimeGoldValue();
	virtual void RemoveCrimeGoldValue();
	virtual void GetCrimeGoldValue();
	virtual void GoToPrison();
	virtual void ServePrisonTime();
	virtual void PayFine();
	virtual void GetCurrentEyeLevel();
	virtual void SetInDialoguewithPlayer();
	virtual void GetCannibal();
	virtual void SetCannibal();
	virtual void GetVampireFeed();
	virtual void SetVampireFeed();
	virtual void InitiateVampireFeedPackage();
	virtual void InitiateCannibalPackage();
	virtual void GetEyeHeading();
	virtual void GetEyeAngles();
	virtual void GetEyeVector();
	virtual void SetRefraction();
	virtual void GetAcrobatics();
	virtual void Get3DUpdateFlag();
	virtual void DropObject();
	virtual void PickUpObject();
	virtual void AttachArrow();
	virtual void DetachArrow();
	virtual void ReloadWeapon();
	virtual void UseAmmo();
	virtual void CalculateCachedOwnerIsInCombatantFaction();
	virtual void GetCombatGroup();
	virtual void SetCombatGroup();
	virtual void CheckValidTarget();
	virtual void InitiateDialogue();
	virtual void EndDialogue();
	virtual void SetUpTalkingActivatorActor();
	virtual void InitiateFlee();
	virtual void InitiateGetUpPackage();
	virtual void PutCreatedPackage();
	virtual void UpdateAlpha();
	virtual void SetAlpha();
	virtual void GetAlpha();
	virtual unsigned char IsInCombat();
	char pad08[0xcf0];
	Crime* pResistArrestCrime;
	char padd00[0xff];
	unsigned char udff;
public:
    void YieldRequest(bool auiArg1);
};

struct Crime
{
	char pad00[0x60];
	unsigned __int64 pCrimeFaction;
};

void PlayerCharacter_AttemptYield(PlayerCharacter*, unsigned int);
void TESFaction_SetUpResistArrestTimeStamp(unsigned __int64);

void PlayerCharacter::YieldRequest(bool abYield)
{
	unsigned char r0 = IsInCombat();
	if ((unsigned char)r0)
	{
	if ((unsigned char)((unsigned char)abYield))
	{
	PlayerCharacter_AttemptYield(this, 0);
	return;
	}
	if ((udff & 4))
	{
	Crime* pcf82 = pResistArrestCrime;
	if (pcf82)
	{
	unsigned __int64 u602 = pcf82->pCrimeFaction;
	if (u602)
	{
	TESFaction_SetUpResistArrestTimeStamp(u602);
	}
	}
	}
	}
}
}   // namespace ns_PlayerCharacter_YieldRequest

// @f4 0x140eb2e80  game/ai/PlayerCharacter.cpp:11942
// Reasoned: whether the object at 0xa00 is set.
struct PlayerCharacter_IsImportantConversationRunning_Object
{
    bool PlayerCharacter_IsImportantConversationRunning() const;

    uint8_t unk000[0xa00];
    void*   object; // 0xa00
};

bool PlayerCharacter_IsImportantConversationRunning_Object::PlayerCharacter_IsImportantConversationRunning() const
{
    bool result = false;
    if (object)
        result = true;
    return result;
}

// @f4 0x140eb3110  game/ai/PlayerCharacter.cpp:3818
namespace ns_PlayerCharacter_StealthMeterChanged {
extern "C" void* BSTSingletonImplicit_ActorValue_QInstance();
extern "C" float fSkillUsageSneakHidden_uValue_str;

struct PlayerCharacter {
    void** vtable;
};

extern "C" void PlayerCharacter_StealthMeterChanged(PlayerCharacter* self, bool abHidden)
{
    typedef bool (*Fn7f0)(PlayerCharacter*);
    typedef void (*Fn840)(PlayerCharacter*, void*, float, int);
    if (!reinterpret_cast<Fn7f0>(self->vtable[0x7f0 / 8])(self)) {
        return;
    }
    if (abHidden == 0) {
        return;
    }
    float f = fSkillUsageSneakHidden_uValue_str;
    void* r = BSTSingletonImplicit_ActorValue_QInstance();
    void** vt = self->vtable;
    void* arg = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(r) + 0x228);
    reinterpret_cast<Fn840>(vt[0x840 / 8])(self, arg, f, 0);
}
}   // namespace ns_PlayerCharacter_StealthMeterChanged

// @f4 0x140eb3180  game/ai/PlayerCharacter.cpp:8195
namespace ns_PlayerCharacter_PlayPickUpSound {
// src: modding community (BSSoundHandle: the sound ID, -1 when none, then two state bytes)
struct PlayerSoundHandle {
    uint32_t soundID;      // 00
    bool assumeSuccess;    // 04
    uint8_t state;         // 05

    PlayerSoundHandle() throw() : soundID(0xFFFFFFFF), assumeSuccess(false), state(0) {}
};

class BSAudioManager;
class NiAVObject;
BSAudioManager* BSAudioManager_QInstance() throw();  // BSAudioManager::GetSingleton (modding-community name)
bool BSAudioManager_GetSoundHandle(BSAudioManager* manager, PlayerSoundHandle* handle, void* descriptor, float delay, uint32_t flags,
                   void* extra) throw();  // builds the sound from its descriptor (modding community: BuildSoundDataFromDescriptor)
bool BSSoundHandle_SetObjectToFollow(PlayerSoundHandle* handle, NiAVObject* node) throw();  // BSSoundHandle::SetObjectToFollow (modding-community name)
bool BSSoundHandle_Play(PlayerSoundHandle* handle) throw();                    // BSSoundHandle::Play (modding-community name)

// src: reasoned layout from this function: the sound descriptor's holder (the descriptor at +0x20)
struct PlayerSoundSource {
    uint8_t unk00[0x20];
    uint8_t descriptor[8];   // 20
};
PlayerSoundSource* Actor_GetPickUpSound() throw();  // the sound to play

// src: RTTI (.?AVPlayerCharacter@@); slot 140 gives the node the sound follows
class PlayerCharacter {
public:
    virtual void v000();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void v005();
    virtual void v006();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void v050();
    virtual void v051();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void v076();
    virtual void v077();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void v112();
    virtual void v113();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void v139();
    virtual NiAVObject* v140();

    uint8_t unk008[0xa28];
    uint32_t iJailSentence;   // A30 (0 lets the sound play)
};

// src: RTTI (slot 198 of PlayerCharacter's vtable); the function's name is not known. With an argument and +0xA30
// clear, plays Actor_GetPickUpSound's sound following the player's slot-140 node.
void PlayerCharacter_PlayPickUpSound(PlayerCharacter* player, void* argument)
{
    if (argument && !player->iJailSentence) {
        PlayerSoundSource* source = Actor_GetPickUpSound();
        if (source) {
            PlayerSoundHandle handle;
            BSAudioManager_GetSoundHandle(BSAudioManager_QInstance(), &handle, source->descriptor, 0.0f, 0x10, 0);
            BSSoundHandle_SetObjectToFollow(&handle, player->v140());
            BSSoundHandle_Play(&handle);
        }
    }
}
}   // namespace ns_PlayerCharacter_PlayPickUpSound

// @f4 0x140eb3220  game/ai/PlayerCharacter.cpp:1209
// Reasoned: the top bit of the flag byte at 0xdfd.
struct PlayerCharacter_GetAIControlledToPosition_Object
{
    uint8_t PlayerCharacter_GetAIControlledToPosition() const;

    uint8_t unk000[0xdfd];
    uint8_t unkLow : 7; // 0xdfd
    uint8_t top : 1;    // bit 7
};

uint8_t PlayerCharacter_GetAIControlledToPosition_Object::PlayerCharacter_GetAIControlledToPosition() const
{
    return top;
}

// @f4 0x140eb3240  game/ai/PlayerCharacter.cpp:1231
namespace ns_PlayerCharacter_SetAIControlledToPosition {
extern float fAiControlTimer;

struct PlayerCharacter
{
    virtual void unk00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void unk28();
    virtual void unk30();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void unk190();
    virtual void unk198();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void unk260();
    virtual void unk268();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void unk380();
    virtual void unk388();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void unk458();
    virtual void unk460();
    virtual void GetFullyLoaded3D();
    virtual void Is3rdPersonVisible();
    virtual void PopulateGraphProjectsToLoad();
    virtual void GetTESModel();
    virtual void GetVisualsRace();
    virtual void GetPhysicsTransform();
    virtual void GetBoundMin();
    virtual void GetBoundMax();
    virtual void GetBehaviorRootNameOverrides();
    virtual void GetBehaviorRootNameReplacement();
    virtual void GetBehaviorRootData();
    virtual void OnHeadInitialized();
    virtual void InitNonNPCAnimation();
    virtual void CheckAndFixSkinAndBoneOrder();
    virtual void ModifyAnimationUpdateData();
    virtual void ShouldSaveAnimationOnUnloading();
    virtual void ShouldSaveAnimationOnSaving();
    virtual void ShouldPerformRevert();
    virtual void UpdateAnimation();
    virtual void CollectPickNodes();
    virtual void unk508();
    virtual void unk510();
    virtual void GetCurrentBiped();
    virtual void SetBiped();
    virtual void AttachWeapon();
    virtual void RemoveWeapon();
    virtual void CreateInventoryList();
    virtual void DestroyInventoryList();
    virtual void SetRunsInLow();
    virtual void SetObjectReference();
    virtual void MoveHavok();
    virtual void GetLinearVelocity();
    virtual void ApplyMovementDelta();
    virtual void SetActionComplete();
    virtual void SetMovementComplete();
    virtual void Disable();
    virtual void ResetInventory();
    virtual void GetCurrent3D();
    virtual void unk598();
    virtual void unk5A0();
    virtual void unk5A8();
    virtual void unk5B0();
    virtual void OnAddCellPerformQueueReference();
    virtual void DoMoveToHigh();
    virtual void TryMoveToMiddleLow();
    virtual void TryChangeSkyCellActorsProcessLevel();
    virtual void SetDisplayGeometry();
    virtual void TryUpdateActorLastSeenTime();
    virtual void SaveGameTest();
    virtual void GetSaveParentCell();
    virtual void SetParentCell();
    virtual void IsDead();
    virtual void ProcessInWater();
    virtual void ApplyCurrent();
    virtual void GetDecalGroup();
    virtual void InitDefaultWornImpl();
    virtual void HasKeywordHelper();
    virtual void PlayPickUpSound();
    virtual void GetHeading();
    virtual void SetAvoidanceDisabled(bool value);

    char pad08[0x2d0 - 0x08];
    uint32_t m_uFlags;
    char pad2d4[0xdfd - 0x2d4];
    uint8_t flagsDfd;
    uint8_t flagsDfe;
    void SetAIControlledToPosition(bool value);
};

void PlayerCharacter::SetAIControlledToPosition(bool abTF)
{
    if ((flagsDfd & 0x80) != 0)
    {
        if (abTF == 0)
            fAiControlTimer = 0.0f;
        else
            m_uFlags &= 0xfffeffff;
    }
    else if (abTF != 0)
    {
        m_uFlags &= 0xfffeffff;
    }

    flagsDfd &= 0x7f;
    uint8_t flagsDfe = this->flagsDfe;
    flagsDfd |= (uint8_t)(abTF << 7);

    if ((flagsDfe & 1) == 0 && (flagsDfd & 0x80) == 0 && (flagsDfe & 2) == 0)
        SetAvoidanceDisabled(true);
    else
        SetAvoidanceDisabled(false);
}
}   // namespace ns_PlayerCharacter_SetAIControlledToPosition

// @f4 0x140eb32b0  game/ai/PlayerCharacter.cpp:1250
namespace ns_PlayerCharacter_GetAIControlledFromPosition {
struct PlayerCharacter
{
    bool PlayerCharacter_GetAIControlledFromPosition() const;

    uint8_t unk00[0xDFE];
    bool flag : 1; // 0xDFE, bit 0
};

// Whether flag bit 0 is set.
bool PlayerCharacter::PlayerCharacter_GetAIControlledFromPosition() const
{
    return flag;
}
}   // namespace ns_PlayerCharacter_GetAIControlledFromPosition

// @f4 0x140eb32c0  game/ai/PlayerCharacter.cpp:1257
namespace ns_PlayerCharacter_SetAIControlledFromPosition {
extern float fAiControlTimer;

struct PlayerCharacter
{
    virtual void unk00();  virtual void GetFormComponentType();  virtual void InitializeDataComponent();  virtual void ClearDataComponent();  virtual void InitComponent();
    virtual void unk28();  virtual void unk30();  virtual void InitializeData();  virtual void ClearData();  virtual void Load();
    virtual void LoadPartial();  virtual void LoadEdit();  virtual void CreateDuplicateForm();  virtual void AddChange();  virtual void RemoveChange();
    virtual void FindInFileFast();  virtual void CheckSaveGame();  virtual void SaveGame();  virtual void LoadGame();  virtual void InitLoadGame();
    virtual void FinishLoadGame();  virtual void Revert();  virtual void InitItemImpl();  virtual void GetRevertFile();  virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();  virtual void GetFormDetailedString();  virtual void GetKnown();  virtual void GetRandomAnim();  virtual void GetPlayable();
    virtual void IsHeadingMarker();  virtual void IsHeadtrackMarker();  virtual void GetDangerous(); virtual void QHasCurrents(); virtual void GetObstacle();
    virtual void QIsLODLandObject(); virtual void GetOnLocalMap(); virtual void GetMustUpdate(); virtual void SetOnLocalMap(); virtual void GetIgnoredBySandbox();
    virtual void SetDelete(); virtual void SetAltered(); virtual void SaveObjectBound(); virtual void LoadObjectBound(); virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform(); virtual void IsBoundObject(); virtual void IsObject(); virtual void IsMagicItem(); virtual void IsWater();
    virtual void unk190(); virtual void unk198(); virtual void GetRefCount(); virtual void GetTextForParsedSubTag(); virtual void Copy();
    virtual void BelongsInGroup(); virtual void CreateGroupData(); virtual void GetFormEditorIDLength(); virtual void GetFormEditorID(); virtual void SetFormEditorID();
    virtual void IsParentForm(); virtual void IsParentFormTree(); virtual void IsFormTypeChild(); virtual void LoopingActivate(); virtual void Activate();
    virtual void SetFormID(); virtual void GetObjectTypeName(); virtual void QAvailableInGame(); virtual void GetObjectTemplate(); virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent(); virtual void GetFilledSlots(); virtual void GetFilledSlotsImpl(); virtual void GetDesirability(); virtual void Predestroy();
    virtual void PreModelLoaderQueueing(); virtual void unk260(); virtual void unk268(); virtual void IsTalking(); virtual void ForceEditorLocation();
    virtual void Update3DPosition(); virtual void UpdateSoundCallBack(); virtual void SetDialoguewithPlayer(); virtual void AddDynamicIdleCRC(); virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef(); virtual void SetFullLODRef(); virtual void GetSequencer(); virtual void QCanUpdateSync(); virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat(); virtual void CheckForCurrentAliasPackage(); virtual void GetCurrentScene(); virtual void SetCurrentScene(); virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch(); virtual void SetExclusiveBranch(); virtual void StopCurrentDialogue(); virtual void FadeCurrentDialogue(); virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue(); virtual void SetActorCause(); virtual void GetActorCause(); virtual void GetActorWidthOrRefDiameter(); virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle(); virtual void GetStartingLocation(); virtual void SetStartingPosition(); virtual void UpdateRefLight(); virtual void RemoveItem();
    virtual void AddWornOutfitImpl(); virtual void AddWornItem(); virtual void unk380(); virtual void unk388(); virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent(); virtual void UnequipArmorFromSlot(); virtual void RemoveAllObjectsWorn(); virtual void PostRemoveWornObject(); virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags(); virtual void AdjustItemWeight(); virtual void AddObjecttoContainer(); virtual void GetLookingAtLocation(); virtual void GetMagicCaster();
    virtual void GetMagicTarget(); virtual void IsChild(); virtual void GetTemplateActorBase(); virtual void SetTemplateActorBase(); virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode(); virtual void ClampToGround(); virtual void DetachHavok(); virtual void InitHavok(); virtual void Load3D();
    virtual void Release3DRelatedData(); virtual void Set3D(); virtual void ShouldBackgroundClone(); virtual void IsReadyForAttach(); virtual void unk458();
    virtual void unk460(); virtual void GetFullyLoaded3D(); virtual void Is3rdPersonVisible(); virtual void PopulateGraphProjectsToLoad(); virtual void GetTESModel();
    virtual void GetVisualsRace(); virtual void GetPhysicsTransform(); virtual void GetBoundMin(); virtual void GetBoundMax(); virtual void GetBehaviorRootNameOverrides();
    virtual void GetBehaviorRootNameReplacement(); virtual void GetBehaviorRootData(); virtual void OnHeadInitialized(); virtual void InitNonNPCAnimation(); virtual void CheckAndFixSkinAndBoneOrder();
    virtual void ModifyAnimationUpdateData(); virtual void ShouldSaveAnimationOnUnloading(); virtual void ShouldSaveAnimationOnSaving(); virtual void ShouldPerformRevert(); virtual void UpdateAnimation();
    virtual void CollectPickNodes(); virtual void unk508(); virtual void unk510(); virtual void GetCurrentBiped(); virtual void SetBiped();
    virtual void AttachWeapon(); virtual void RemoveWeapon(); virtual void CreateInventoryList(); virtual void DestroyInventoryList(); virtual void SetRunsInLow();
    virtual void SetObjectReference(); virtual void MoveHavok(); virtual void GetLinearVelocity(); virtual void ApplyMovementDelta(); virtual void SetActionComplete();
    virtual void SetMovementComplete(); virtual void Disable(); virtual void ResetInventory(); virtual void GetCurrent3D(); virtual void unk598();
    virtual void unk5a0(); virtual void unk5a8(); virtual void unk5b0(); virtual void OnAddCellPerformQueueReference(); virtual void DoMoveToHigh();
    virtual void TryMoveToMiddleLow(); virtual void TryChangeSkyCellActorsProcessLevel(); virtual void SetDisplayGeometry(); virtual void TryUpdateActorLastSeenTime(); virtual void SaveGameTest();
    virtual void GetSaveParentCell(); virtual void SetParentCell(); virtual void IsDead(); virtual void ProcessInWater(); virtual void ApplyCurrent();
    virtual void GetDecalGroup(); virtual void InitDefaultWornImpl(); virtual void HasKeywordHelper(); virtual void PlayPickUpSound(); virtual void GetHeading();
    virtual void SetAvoidanceDisabled(bool arg);

    char pad08[0x2c8];
    uint32_t m_uFlags;
    char pad2d4[0xb29];
    uint8_t unkdfdValue;
    uint8_t flags;
    void SetAIControlledFromPosition(bool enable);
};

void PlayerCharacter::SetAIControlledFromPosition(bool abTF)
{
    uint8_t flag = flags;
    if ((flag & 1) != 0 && !abTF)
        fAiControlTimer = 0.0f;

    uint8_t mixed = flag;
    mixed ^= (uint8_t)abTF;
    mixed &= 1;
    mixed ^= flag;
    (&flags)[0] = mixed;

    if (abTF)
        m_uFlags &= 0xfffeffff;

    uint8_t current = flags;
    if ((current & 1) != 0 || (unkdfdValue & 0x80) != 0 || (current & 2) != 0)
        SetAvoidanceDisabled(false);
    else
        SetAvoidanceDisabled(true);
}
}   // namespace ns_PlayerCharacter_SetAIControlledFromPosition

// @f4 0x140eb3340  game/ai/PlayerCharacter.cpp:10695
namespace ns_PlayerCharacter_IsActionInList {
// One of the owner's 15 slots.
struct Slot {
    uint32_t type;
    uint32_t unk04;
    uint32_t unk08;
};

class PlayerCharacter {
public:
    bool PlayerCharacter_IsActionInList(int32_t index) const;
};

// True when slot index exists and is not of type 0x10.
bool PlayerCharacter::PlayerCharacter_IsActionInList(int32_t aeAction) const {
    const Slot* slots = reinterpret_cast<const Slot*>(reinterpret_cast<const char*>(this) + 0xA6C);
    if (aeAction < PLAYER_ACTION_TOTAL && slots[aeAction].type != 0x10) {
        return true;
    }
    return false;
}
}   // namespace ns_PlayerCharacter_IsActionInList

// @f4 0x140eb3370  game/ai/PlayerCharacter.cpp:10801
// Reasoned: the level at 0xb18 when below 15, else 0.
struct PlayerCharacter_GetRecentAction_Object
{
    int32_t PlayerCharacter_GetRecentAction() const;

    uint8_t unk000[0xb18];
    int32_t level; // 0xb18
};

int32_t PlayerCharacter_GetRecentAction_Object::PlayerCharacter_GetRecentAction() const
{
    int32_t v = level;
    return v < 15 ? v : 0;
}

// @f4 0x140eb3390  game/ai/PlayerCharacter.cpp:10808
namespace ns_PlayerCharacter_GetRecentActionObject {
struct Entry
{
    int32_t m_uField0;
    int32_t m_uField4;
    int32_t m_uField8;
};

struct Self
{
    union
    {
        Entry m_auEntries[0xed];
        struct
        {
            uint8_t m_auGap00[0xb18];
            int32_t m_iFieldB18;
        };
    };
};
extern "C" int BSUntypedPointerHandle_21_5_hNull;
int* PlayerCharacter_GetRecentActionObject(Self* self, int* out)
{
    int idx = self->m_iFieldB18;
    int* p = (idx < 15) ? &self->m_auEntries[(int64_t)idx + 0xde].m_uField0 : &BSUntypedPointerHandle_21_5_hNull;
    *out = *p;
    return out;
}
}   // namespace ns_PlayerCharacter_GetRecentActionObject

// @f4 0x140eb3400  game/ai/PlayerCharacter.cpp:10759
namespace ns_PlayerCharacter_AddPlayerAction {
class TESObjectREFR {
public:
    void SetTargeted(bool referenced);

    unsigned char formAndHandleBase[0x28];
    uint32_t handleRefCount;
};


template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle {
    uint32_t value;
};

template <class T, class UntypedHandle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    BSPointerHandle();

private:
    UntypedHandle handle;
};

extern const BSPointerHandle<TESObjectREFR> BSUntypedPointerHandle_21_5_hNull;

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static BSPointerHandle<T> CreateHandle(T* object);

    static BSPointerHandle<T> GetHandle(T* object)
    {
        if (object && !(object->handleRefCount & 0x3ff)) {
            return BSUntypedPointerHandle_21_5_hNull;
        }
        return CreateHandle(object);
    }
};

class ProcessLists {
public:
    unsigned char processData[0x200];
    float playerActionCommentTimer;
};

extern ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern float fAICommentTimeWindow_uValue_str;

enum PLAYER_ACTION {
    kNoPlayerAction = 15,
    kUnusedPlayerAction = 16
};

struct PlayerActionObject {
    float fTimer;
    BSPointerHandle<TESObjectREFR> object;
    PLAYER_ACTION next;
};

class PlayerCharacter {
public:
    void AddPlayerAction(PLAYER_ACTION action, TESObjectREFR* object);

private:
    struct VTable {
        void (*precedingSlots[0x7f0 / sizeof(void*)])();
        bool (*IsInCombat)(const PlayerCharacter* player);
    };

    const VTable* vtable;
    unsigned char actorAndPlayerData[0xa64 - sizeof(VTable*)];
    PlayerActionObject playerActions[kNoPlayerAction];
    PLAYER_ACTION recentAction;
};

// src: PC_PDB_2019 0x140eb3400
void PlayerCharacter::AddPlayerAction(PLAYER_ACTION aeAction, TESObjectREFR* apActObject)
{
    if (vtable->IsInCombat(this)) {
        return;
    }

    if (BSTSingletonSDMBase_pinstanceS_ProcessLists->playerActionCommentTimer < 0.1f) {
        BSTSingletonSDMBase_pinstanceS_ProcessLists->playerActionCommentTimer = 0.1f;
    }

    PLAYER_ACTION current = recentAction;
    PLAYER_ACTION previous = kNoPlayerAction;
    PlayerActionObject& entry = playerActions[aeAction];
    while (current < kNoPlayerAction) {
        if (current == aeAction) {
            if (recentAction == current) {
                recentAction = entry.next == kUnusedPlayerAction ? kNoPlayerAction : entry.next;
            } else {
                playerActions[previous].next = entry.next == kUnusedPlayerAction ? kNoPlayerAction : entry.next;
            }
            break;
        }
        const PlayerActionObject& currentEntry = playerActions[current];
        previous = current;
        current = currentEntry.next;
    }

    entry.fTimer = fAICommentTimeWindow_uValue_str;
    if (apActObject) {
        apActObject->SetTargeted(true);
    }
    entry.object = BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetHandle(apActObject);
    entry.next = recentAction;
    recentAction = aeAction;
}
}   // namespace ns_PlayerCharacter_AddPlayerAction

// @f4 0x140eb3680  game/ai/PlayerCharacter.cpp:10708
namespace ns_PlayerCharacter_RemoveAllActionsForObject {
class TESObjectREFR;

template <int ABits, int AShift>
class BSUntypedPointerHandle {};


template <class T>
class NiPointer {
public:
    T* ptr;
};

template <class T, class M>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle,
                                NiPointer<T>& aOutPointer);
};


class BSHandleRefObject {
public:
    virtual void FirstVirtual() {}
    virtual void DecRefCountImpl() {}

    void DecRefCount() {
        long previous = _InterlockedExchangeAdd((long*)&uiRefCount, -1L);
        long remaining = previous - 1;
        if ((remaining & 0x3ff) == 0)
            DecRefCountImpl();
    }

    volatile unsigned long uiRefCount;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    char reserved[240];
};

class PlayerActionObject {
public:
    float timer;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > handle;
    int nextIndex;
};

class PlayerCharacter {
public:
    // src: PC_PDB_2019 0x140eb3680
    void RemoveAllActionsForObject(TESObjectREFR* apActObject);

private:
    char reserved[2660];
    PlayerActionObject PlayerActionObjectsA[15];
    int eMostRecentAction;
};

// src: PC_PDB_2019 0x140eb3680
void PlayerCharacter::RemoveAllActionsForObject(TESObjectREFR* apActObject) {
    int previous = 15;
    int index = eMostRecentAction;
    if (index >= 15)
        return;
    while (index < 15) {
        PlayerActionObject* action = &PlayerActionObjectsA[index];
        NiPointer<TESObjectREFR> smartPointer;
        smartPointer.ptr = 0;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(
            action->handle, smartPointer);
        TESObjectREFR* referenced = smartPointer.ptr;
        bool sameObject = (apActObject == referenced);
        if (referenced)
            referenced->DecRefCount();
        if (sameObject) {
            if (index == eMostRecentAction)
                eMostRecentAction = action->nextIndex;
            else
                PlayerActionObjectsA[previous].nextIndex = action->nextIndex;
            int following = action->nextIndex;
            action->timer = -1.0f;
            action->nextIndex = 16;
            index = following;
        } else {
            previous = index;
            index = action->nextIndex;
        }
    }
}
}   // namespace ns_PlayerCharacter_RemoveAllActionsForObject

// @f4 0x140eb3790  game/ai/PlayerCharacter.cpp:12019
namespace ns_PlayerCharacter_GetAutoAimActorSimple {
// PlayerCharacter_GetAutoAimActorSimple: returns the 32-bit handle at +0xC58 by value (through the caller's buffer).
// src: reasoned (name unknown)
struct Handle {
    Handle(uint32_t a_value) : value(a_value) {}

    uint32_t value;  // 00
};

struct PlayerCharacter {
    uint64_t unk00;  // 00
    uint64_t SourceFiles;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t pParentCell;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t data_pObjectReference;  // E0
    uint64_t unkE8;  // E8
    uint64_t pLoadedData;  // F0
    uint64_t pInventoryList;  // F8
    uint64_t spExtraList;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t pPostUpdateDispelList;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t pEditorLocForm;  // 2F0
    uint64_t pEditorLocation;  // 2F8
    uint64_t pCurrentProcess;  // 300
    uint64_t pActorMover;  // 308
    uint64_t pSpeakingAnimArchType;  // 310
    uint64_t spMovementController;  // 318
    uint64_t pInitialPackage;  // 320
    uint64_t pCombatController;  // 328
    uint64_t pVendorFaction;  // 330
    uint64_t AVStorage_BaseValuesA_pBuffer;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t AVStorage_ModifiersA_pBuffer;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t AVStorage_AVLock;  // 368
    uint64_t pExclusiveBranch;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t unk390;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t unk3B0;  // 3B0
    uint64_t AddedSpellsA_ExtendedBuffer_Core_Buffer;  // 3B8
    uint64_t unk3C0;  // 3C0
    uint64_t unk3C8;  // 3C8
    uint64_t unk3D0;  // 3D0
    uint64_t unk3D8;  // 3D8
    uint64_t unk3E0;  // 3E0
    uint64_t unk3E8;  // 3E8
    uint64_t unk3F0;  // 3F0
    uint64_t unk3F8;  // 3F8
    uint64_t unk400;  // 400
    uint64_t pCastPowerItems;  // 408
    uint64_t pSelectedPower;  // 410
    uint64_t pRace;  // 418
    uint64_t pPerks;  // 420
    uint64_t spBiped;  // 428
    uint64_t unk430;  // 430
    uint64_t unk438;  // 438
    uint64_t unk440;  // 440
    uint64_t unk448;  // 448
    uint64_t unk450;  // 450
    uint64_t unk458;  // 458
    uint64_t unk460;  // 460
    uint64_t unk468;  // 468
    uint64_t unk470;  // 470
    uint64_t unk478;  // 478
    uint64_t unk480;  // 480
    uint64_t unk488;  // 488
    uint64_t unk490;  // 490
    uint64_t unk498;  // 498
    uint64_t unk4A0;  // 4A0
    uint64_t unk4A8;  // 4A8
    uint64_t unk4B0;  // 4B0
    uint64_t unk4B8;  // 4B8
    uint64_t unk4C0;  // 4C0
    uint64_t unk4C8;  // 4C8
    uint64_t unk4D0;  // 4D0
    uint64_t unk4D8;  // 4D8
    uint64_t unk4E0;  // 4E0
    uint64_t unk4E8;  // 4E8
    uint64_t unk4F0;  // 4F0
    uint64_t unk4F8;  // 4F8
    uint64_t unk500;  // 500
    uint64_t unk508;  // 508
    uint64_t unk510;  // 510
    uint64_t unk518;  // 518
    uint64_t unk520;  // 520
    uint64_t unk528;  // 528
    uint64_t unk530;  // 530
    uint64_t unk538;  // 538
    uint64_t unk540;  // 540
    uint64_t unk548;  // 548
    uint64_t unk550;  // 550
    uint64_t unk558;  // 558
    uint64_t unk560;  // 560
    uint64_t unk568;  // 568
    uint64_t unk570;  // 570
    uint64_t unk578;  // 578
    uint64_t unk580;  // 580
    uint64_t unk588;  // 588
    uint64_t unk590;  // 590
    uint64_t unk598;  // 598
    uint64_t unk5A0;  // 5A0
    uint64_t unk5A8;  // 5A8
    uint64_t unk5B0;  // 5B0
    uint64_t unk5B8;  // 5B8
    uint64_t unk5C0;  // 5C0
    uint64_t unk5C8;  // 5C8
    uint64_t mLock;  // 5D0
    uint64_t pSinksA_pBuffer;  // 5D8
    uint64_t unk5E0;  // 5E0
    uint64_t unk5E8;  // 5E8
    uint64_t pPendingRegistersA_pBuffer;  // 5F0
    uint64_t unk5F8;  // 5F8
    uint64_t unk600;  // 600
    uint64_t pPendingUnregistersA_pBuffer;  // 608
    uint64_t unk610;  // 610
    uint64_t unk618;  // 618
    uint64_t unk620;  // 620
    uint64_t ActorToDisplayOnHUDLock;  // 628
    uint64_t QuestTargetLock;  // 630
    uint64_t unk638;  // 638
    uint64_t unk640;  // 640
    uint64_t unk648;  // 648
    uint64_t CrimeGoldMap_pTerminator;  // 650
    uint64_t unk658;  // 658
    uint64_t CrimeGoldMap_pTable;  // 660
    uint64_t unk668;  // 668
    uint64_t unk670;  // 670
    uint64_t unk678;  // 678
    uint64_t StolenItemValueMap_pTerminator;  // 680
    uint64_t unk688;  // 688
    uint64_t StolenItemValueMap_pTable;  // 690
    uint64_t unk698;  // 698
    uint64_t unk6A0;  // 6A0
    uint64_t unk6A8;  // 6A8
    uint64_t unk6B0;  // 6B0
    uint64_t unk6B8;  // 6B8
    uint64_t unk6C0;  // 6C0
    uint64_t unk6C8;  // 6C8
    uint64_t unk6D0;  // 6D0
    uint64_t unk6D8;  // 6D8
    uint64_t FactionOwnerFriendsMap_pTerminator;  // 6E0
    uint64_t unk6E8;  // 6E8
    uint64_t FactionOwnerFriendsMap_pTable;  // 6F0
    uint64_t unk6F8;  // 6F8
    uint64_t unk700;  // 700
    uint64_t unk708;  // 708
    uint64_t unk710;  // 710
    uint64_t unk718;  // 718
    uint64_t unk720;  // 720
    uint64_t unk728;  // 728
    uint64_t unk730;  // 730
    uint64_t CurrentMapMarkers_pBuffer;  // 738
    uint64_t unk740;  // 740
    uint64_t unk748;  // 748
    uint64_t VelocityArray_pBuffer;  // 750
    uint64_t unk758;  // 758
    uint64_t unk760;  // 760
    uint64_t RunesCast_pBuffer;  // 768
    uint64_t unk770;  // 770
    uint64_t unk778;  // 778
    uint64_t pAnimationImageSpaceModifierA_pBuffer;  // 780
    uint64_t unk788;  // 788
    uint64_t unk790;  // 790
    uint64_t pAnimationImageSpaceInstanceA_pBuffer;  // 798
    uint64_t unk7A0;  // 7A0
    uint64_t unk7A8;  // 7A8
    uint64_t PlayerLights_pBuffer;  // 7B0
    uint64_t unk7B8;  // 7B8
    uint64_t unk7C0;  // 7C0
    uint64_t listQuestLog_m_item;  // 7C8
    uint64_t listQuestLog_m_pkNext;  // 7D0
    uint64_t listObjectives_pBuffer;  // 7D8
    uint64_t unk7E0;  // 7E0
    uint64_t unk7E8;  // 7E8
    uint64_t unk7F0;  // 7F0
    uint64_t unk7F8;  // 7F8
    uint64_t unk800;  // 800
    uint64_t QuestTargets_pTerminator;  // 808
    uint64_t unk810;  // 810
    uint64_t QuestTargets_pTable;  // 818
    uint64_t unk820;  // 820
    uint64_t unk828;  // 828
    uint64_t unk830;  // 830
    uint64_t CurrentSayOnceInfosMap_pTerminator;  // 838
    uint64_t unk840;  // 840
    uint64_t CurrentSayOnceInfosMap_pTable;  // 848
    uint64_t unk850;  // 850
    uint64_t unk858;  // 858
    uint64_t unk860;  // 860
    uint64_t CurrentSpeechRepeatMap_pTerminator;  // 868
    uint64_t unk870;  // 870
    uint64_t CurrentSpeechRepeatMap_pTable;  // 878
    uint64_t unk880;  // 880
    uint64_t DroppedRefList_m_pkNext;  // 888
    uint64_t unk890;  // 890
    uint64_t unk898;  // 898
    uint64_t RandomDoorSpaceMap_m_ppkHashTable;  // 8A0
    uint64_t unk8A8;  // 8A8
    uint64_t pCachedWorldspace;  // 8B0
    uint64_t unk8B8;  // 8B8
    uint64_t unk8C0;  // 8C0
    uint64_t unk8C8;  // 8C8
    uint64_t PipboyAnimSubGraph_ExtendedBuffer_Core_Buffer;  // 8D0
    uint64_t unk8D8;  // 8D8
    uint64_t unk8E0;  // 8E0
    uint64_t kQueuedTargetLoc_pWorld;  // 8E8
    uint64_t kQueuedTargetLoc_pInterior;  // 8F0
    uint64_t kQueuedTargetLoc_pTransitionTel;  // 8F8
    uint64_t unk900;  // 900
    uint64_t unk908;  // 908
    uint64_t unk910;  // 910
    uint64_t kQueuedTargetLoc_pWalkThroughDoor;  // 918
    uint64_t kQueuedTargetLoc_pfnArrivalFunc;  // 920
    uint64_t kQueuedTargetLoc_iArrivalFuncData;  // 928
    uint64_t unk930;  // 930
    uint64_t unk938;  // 938
    uint64_t unk940;  // 940
    uint64_t QueuedFlightLoc_pWorld;  // 948
    uint64_t QueuedFlightLoc_pInterior;  // 950
    uint64_t QueuedFlightLoc_pTransitionTel;  // 958
    uint64_t unk960;  // 960
    uint64_t unk968;  // 968
    uint64_t unk970;  // 970
    uint64_t QueuedFlightLoc_pWalkThroughDoor;  // 978
    uint64_t QueuedFlightLoc_pfnArrivalFunc;  // 980
    uint64_t QueuedFlightLoc_iArrivalFuncData;  // 988
    uint64_t unk990;  // 990
    uint64_t unk998;  // 998
    uint64_t unk9A0;  // 9A0
    uint64_t unk9A8;  // 9A8
    uint64_t unk9B0;  // 9B0
    uint64_t unk9B8;  // 9B8
    uint64_t pFlightMountPathingSolution;  // 9C0
    uint64_t pFlightMountPreloadCell;  // 9C8
    uint64_t MagicFailureSound;  // 9D0
    uint64_t RumorTopicInfoList_pBuffer;  // 9D8
    uint64_t unk9E0;  // 9E0
    uint64_t unk9E8;  // 9E8
    uint64_t unk9F0;  // 9F0
    uint64_t pClosestConversation;  // 9F8
    uint64_t pAIConversationRunning;  // A00
    uint64_t unkA08;  // A08
    uint64_t unkA10;  // A10
    uint64_t unkA18;  // A18
    uint64_t spIronsightsDOFInstance;  // A20
    uint64_t pCurrentPrisonFaction;  // A28
    uint64_t unkA30;  // A30
    uint64_t spAutoAimDebugSphere;  // A38
    uint64_t pCurrHolotape;  // A40
    uint64_t soundHand;  // A48
    uint64_t unkA50;  // A50
    uint64_t unkA58;  // A58
    uint64_t unkA60;  // A60
    uint64_t unkA68;  // A68
    uint64_t unkA70;  // A70
    uint64_t unkA78;  // A78
    uint64_t unkA80;  // A80
    uint64_t unkA88;  // A88
    uint64_t unkA90;  // A90
    uint64_t unkA98;  // A98
    uint64_t unkAA0;  // AA0
    uint64_t unkAA8;  // AA8
    uint64_t unkAB0;  // AB0
    uint64_t unkAB8;  // AB8
    uint64_t unkAC0;  // AC0
    uint64_t unkAC8;  // AC8
    uint64_t unkAD0;  // AD0
    uint64_t unkAD8;  // AD8
    uint64_t unkAE0;  // AE0
    uint64_t unkAE8;  // AE8
    uint64_t unkAF0;  // AF0
    uint64_t unkAF8;  // AF8
    uint64_t unkB00;  // B00
    uint64_t unkB08;  // B08
    uint64_t unkB10;  // B10
    uint64_t unkB18;  // B18
    uint64_t unkB20;  // B20
    uint64_t PlayerCurrentCommandType_OptionalValue;  // B28
    uint64_t PlayerCurrentCommandType_DataLock;  // B30
    uint64_t GrabSpringA_pBuffer;  // B38
    uint64_t unkB40;  // B40
    uint64_t unkB48;  // B48
    uint64_t unkB50;  // B50
    uint64_t unkB58;  // B58
    uint64_t unkB60;  // B60
    uint64_t unkB68;  // B68
    uint64_t sp1stPersonBipedAnim;  // B70
    uint64_t sp1stPerson3D;  // B78
    uint64_t p1stPersonTorso;  // B80
    uint64_t p1stPersonEye;  // B88
    uint64_t unkB90;  // B90
    uint64_t unkB98;  // B98
    uint64_t unkBA0;  // BA0
    uint64_t unkBA8;  // BA8
    uint64_t unkBB0;  // BB0
    uint64_t unkBB8;  // BB8
    uint64_t unkBC0;  // BC0
    uint64_t pPlayerMarkerPath;  // BC8
    uint64_t unkBD0;  // BD0
    uint64_t pDefaultClass;  // BD8
    uint64_t unkBE0;  // BE0
    uint64_t unkBE8;  // BE8
    uint64_t unkBF0;  // BF0
    uint64_t unkBF8;  // BF8
    uint64_t pPendingPoison;  // C00
    uint64_t iLastPlayingTimeUpdate;  // C08
    uint64_t iTotalPlayingTime;  // C10
    uint64_t unkC18;  // C18
    uint64_t pLastKnownGoodLocation;  // C20
    uint64_t sp1stPersonLight;  // C28
    uint64_t sp3rdPersonLight;  // C30
    uint64_t spPipboyLight;  // C38
    uint64_t spNiPipboyLight;  // C40
    uint64_t unkC48;  // C48
    uint64_t unkC50;  // C50
    uint32_t hAutoAimActor_OptionalValue_AlignedBuffer;  // C58

    Handle PlayerCharacter_GetAutoAimActorSimple();
};

Handle PlayerCharacter::PlayerCharacter_GetAutoAimActorSimple()
{
    return Handle(hAutoAimActor_OptionalValue_AlignedBuffer);
}
}   // namespace ns_PlayerCharacter_GetAutoAimActorSimple

// @f4 0x140eb38a0  game/ai/PlayerCharacter.cpp:12048
namespace ns_PlayerCharacter_StopLowHealthIMod {
extern unsigned char bshouldPlayLowHealthIMod;
extern void* pLowHealthIMod;
void ImageSpaceModifierInstanceForm_Stop_TESImageSpaceModifier(void*);

void PlayerCharacter_StopLowHealthIMod()
{
    bshouldPlayLowHealthIMod = 0;
    ImageSpaceModifierInstanceForm_Stop_TESImageSpaceModifier(pLowHealthIMod);
}
}   // namespace ns_PlayerCharacter_StopLowHealthIMod

// @f4 0x140eb38c0  game/ai/PlayerCharacter.cpp:12056
namespace ns_PlayerCharacter_UpdateConcussionIMod {
extern float fConcussionIModTimer;
extern uint8_t bShouldPlayConcussionIMod;

void ImageSpaceModifierInstanceForm_Stop_TESImageSpaceModifier(void*);
void* TESImageSpaceModifier_GetConcussion();

void PlayerCharacter_UpdateConcussionIMod(void*, bool abPlay)
{
    bShouldPlayConcussionIMod = abPlay;
    if (abPlay == 0) {
        fConcussionIModTimer = -1.0f;
        ImageSpaceModifierInstanceForm_Stop_TESImageSpaceModifier(TESImageSpaceModifier_GetConcussion());
    }
}
}   // namespace ns_PlayerCharacter_UpdateConcussionIMod

// @f4 0x140eb3900  game/ai/PlayerCharacter.cpp:12014
extern void* pLowHealthIMod;

void PlayerCharacter_ClearLowHealthIMod()
{
    pLowHealthIMod = 0;
}

// @f4 0x140eb3920  game/ai/PlayerCharacter.cpp:10860
namespace ns_PlayerCharacter_AddNote {

class TESBoundObject;
class ExtraDataList;
struct BSTSmartPointerIntrusiveRefCount;
struct INSTANCE_FILTER;

template <class T, class Policy>
class BSTSmartPointer {
public:
    BSTSmartPointer() : m_ptr(0) {}
    BSTSmartPointer(const BSTSmartPointer& other) : m_ptr(other.m_ptr) {}
    T* m_ptr;
};

extern "C" void TESObjectREFR_AddInventoryItem(TESObjectREFR* apRefr, TESBoundObject* apItem,
                   BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> aExtraData,
                   unsigned int aiCount, TESBoundObject* apObject,
                   const INSTANCE_FILTER* apFilter, const TESBoundObject* apTemplate);

class PlayerCharacter;

struct PlayerCharacterVTable {
    unsigned char reserved[0x760];
    void (*HandleNote)(PlayerCharacter* apSelf, TESForm* apNote, int aiValue, bool abFlag);
};

class PlayerCharacter {
public:
    // src: PC_PDB_2019 0x140eb3920
    void AddNote(TESForm* apNote);
};

void PlayerCharacter::AddNote(TESForm* apNote) {
    if (!apNote)
        return;
    unsigned int formType = apNote->cFormType;
    switch (formType) {
    case 0x32:
        TESObjectREFR_AddInventoryItem((TESObjectREFR*)this, (TESBoundObject*)apNote,
                      BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount>(),
                      1, 0, 0, 0);
        break;
    case 0x40: {
        PlayerCharacterVTable* vtable = *(PlayerCharacterVTable**)this;
        vtable->HandleNote(this, apNote, 1, true);
        break;
    }
    }
}
}   // namespace ns_PlayerCharacter_AddNote

// @f4 0x140eb3c60  game/ai/PlayerCharacter.cpp:11026
namespace ns_PlayerCharacter_SpeakDoneCallback {
struct Type;

struct Type
{
	char pad00[0xdfd];
	unsigned char udfd;
};

extern Type* pPlayer_2;

void PlayerCharacter_SpeakDoneCallback()
{
	Type* v0 = pPlayer_2;
	pPlayer_2->udfd = pPlayer_2->udfd & 0xfd;
}
}   // namespace ns_PlayerCharacter_SpeakDoneCallback

// @f4 0x140eb3c80  game/ai/PlayerCharacter.cpp:12608
namespace ns_PlayerCharacter_GetRelationshipValue {
extern "C" void* Actor_GetActorBase(void* object);
extern "C" bool Actor_GetIntimidatedbyPlayer(void* object);
extern "C" uint32_t BGSRelationship_GetRelationshipValue(int type);
extern "C" uint32_t BGSRelationship_GetRelationshipLevelValue(void* owner, void* data);

// An object with a payload pointer at 0xe0.  src: reasoned name
struct PayloadOwner
{
    uint8_t m_auGap00[0xe0];  // 0x000
    void* m_pPayload;         // 0x0e0
};

// The payload's state word.  src: reasoned name
struct Payload
{
    uint8_t m_auGap00[0x70];  // 0x00
    uint32_t m_uiFlags;       // 0x70
};

// src: reasoned name — resolves the payload's category, or the default one.
uint32_t ResolvePayloadCategory(PayloadOwner* owner, PayloadOwner* apActor)
{
    Payload* payload = (Payload*)Actor_GetActorBase(apActor);

    if (Actor_GetIntimidatedbyPlayer(apActor))
        return BGSRelationship_GetRelationshipValue(BGSRelationship::FRIEND);

    if (payload != NULL && (uint8_t)((payload->m_uiFlags >> 5) & 1) != 0)
        return BGSRelationship_GetRelationshipLevelValue(Actor_GetActorBase(owner), payload);

    return 0;
}
}   // namespace ns_PlayerCharacter_GetRelationshipValue

// @f4 0x140eb3d10  game/ai/PlayerCharacter.cpp:12584
namespace ns_PlayerCharacter_CalculateRelationshipShouldIgnoreCrime {
class TESNPC;


enum RELATIONSHIP_LEVEL : int;

int BGSRelationship_GetRelationshipLevel_TESNPC(const TESNPC* npc1, const TESNPC* npc2) throw();
TESNPC* Actor_GetNPC(const Actor* actor) throw();

class PlayerCharacter : public Actor
{
public:
    bool CalculateRelationshipShouldIgnoreCrime(Actor const* apActor, unsigned int aiCrimeGold);
};

extern int iCrimeFavorBaseValue_uValue_str;
extern float fCrimeFavorMult_uValue_str;
extern int BGSRelationship_iNumericValueForRelationShip[];

// src: PC_PDB_2019 0x140eb3d10
bool PlayerCharacter::CalculateRelationshipShouldIgnoreCrime(Actor const* apActor, unsigned int aiCrimeGold)
{
    bool result = true;
    if (apActor) {
        TESNPC* npc = Actor_GetNPC(apActor);
        if (npc) {
            int threshold = (int)((float)aiCrimeGold * fCrimeFavorMult_uValue_str + (float)iCrimeFavorBaseValue_uValue_str);
            int level = BGSRelationship_GetRelationshipLevel_TESNPC(Actor_GetNPC(this), npc);
            if (threshold <= BGSRelationship_iNumericValueForRelationShip[level]) {
                result = false;
            }
        }
    }
    return result;
}
}   // namespace ns_PlayerCharacter_CalculateRelationshipShouldIgnoreCrime

// @f4 0x140eb3dd0  game/ai/PlayerCharacter.cpp:15144
namespace ns_PlayerCharacter_SetLightTarget {
struct Local8;
struct Result0;
struct PlayerCharacter;

struct Local8
{
	char pad00[0x8];
};

struct Result0
{
	unsigned int u0;
};

struct PlayerCharacter
{
	char pad00[0xbb8];
	unsigned int hLightTarget;
    void SetLightTarget();
};

Result0* BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(void*);

void PlayerCharacter::SetLightTarget()
{
	Local8 kLocal8;
	Result0* createHandle = BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(&kLocal8);
	hLightTarget = createHandle->u0;
}
}   // namespace ns_PlayerCharacter_SetLightTarget

// @f4 0x140eb3e00  game/ai/PlayerCharacter.cpp:12789
namespace ns_PlayerCharacter_SetCrimeGoldValue {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(const typename Traits::KeyType& arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable::GetAt, inlined (copies the key's value out when it is there).  src: reasoned name
    __forceinline bool GetAt(const typename Traits::KeyType& arKey, typename Traits::ValueType& arValue) const
    {
        const typename Kernel::Entry* entry = Find(arKey);
        if (entry) {
            arValue = entry->value;
            return true;
        }
        return false;
    }
    // Finds the key's entry.  src: reasoned name
    __forceinline const typename Kernel::Entry* Find(const typename Traits::KeyType& arKey) const
    {
        const uint32_t hash = this->CalcHash(arKey);
        const typename Kernel::Entry* result = 0;
        if (this->m_entries) {
            const typename Kernel::Entry* entry = &this->m_entries[hash & (this->m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == arKey) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != this->m_sentinel);
            }
        }
        return result;
    }
};


extern BSReadWriteLock CrimeGoldMapLock;           // guards the player's crime gold map

class TESFaction;

// src: PC_PDB_2019
struct CrimeGoldStruct
{
    CrimeGoldStruct() : iViolent(0), iNonViolent(0), iTotalNonViolentAccumulated(0), iTotalViolentAccumulated(0) {}
    uint32_t iViolent;                      // 00
    uint32_t iNonViolent;                   // 04
    uint32_t iTotalNonViolentAccumulated;   // 08
    uint32_t iTotalViolentAccumulated;      // 0c
};

typedef BSTScatterTableTraits<const TESFaction*, CrimeGoldStruct, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<const TESFaction*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<const TESFaction*, CrimeGoldStruct,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    CrimeGoldTraits;

// src: PC_PDB_2019 (BSTHashMap<const TESFaction*, CrimeGoldStruct, BSTDefaultScatterTable>; layout from the code)
struct CrimeGoldHashMap
{
    uint8_t pad00[0x08];
    BSTScatterTable<CrimeGoldTraits> m_table;       // 08
};

// src: PC_PDB_2019
namespace Bounty
{
    struct Event
    {
        Event(const TESFaction* apFaction, int32_t aiCurrent, int32_t aiOld)
            : pInFaction(apFaction), iCurrentBounty(aiCurrent), iOldBounty(aiOld)
        {
        }
        const TESFaction* pInFaction;   // 00
        int32_t iCurrentBounty;         // 08
        int32_t iOldBounty;             // 0c
    };
}

// src: PC_PDB_2019
template <class Event>
class BSTEventSource
{
public:
    void Notify(const Event& arEvent);
};

BSTEventSource<Bounty::Event>* Bounty_QEventSource();     // the bounty event source

// src: PC_PDB_2019
class PlayerCharacter
{
public:
    virtual void SetCrimeGoldValue(TESFaction* apFaction, bool abViolent, uint32_t aiValue);

    uint8_t pad08[0x638 - 0x08];
    CrimeGoldHashMap CrimeGoldMap;                  // 638
};

// src: PC_PDB_2019 0x140eb3e00
void PlayerCharacter::SetCrimeGoldValue(TESFaction* apFaction, bool abViolent, uint32_t aiValue)
{
    if (apFaction) {
        CrimeGoldStruct pgoldstruct;
        CrimeGoldMapLock.LockForWrite();
        CrimeGoldMap.m_table.GetAt(apFaction, pgoldstruct);
        const uint32_t iOldBounty = pgoldstruct.iViolent + pgoldstruct.iNonViolent;
        if (abViolent) {
            pgoldstruct.iViolent = aiValue;
            if (aiValue)
                pgoldstruct.iTotalViolentAccumulated += aiValue;
        } else {
            pgoldstruct.iNonViolent = aiValue;
            if (aiValue)
                pgoldstruct.iTotalNonViolentAccumulated += aiValue;
        }
        CrimeGoldMap.m_table.SetAt(apFaction, pgoldstruct);
        CrimeGoldMapLock.UnlockWrite();
        Bounty_QEventSource()->Notify(Bounty::Event(apFaction, pgoldstruct.iViolent + pgoldstruct.iNonViolent, iOldBounty));
    }
}
}   // namespace ns_PlayerCharacter_SetCrimeGoldValue

// @f4 0x140eb3fd0  game/ai/PlayerCharacter.cpp:12823
namespace ns_PlayerCharacter_ModCrimeGoldValue {
// src: RTTI
class TESFaction;
struct PlayerCharacter;

struct PlayerVtbl
{
    void* slots0[214];
    void (*unk6b0)(PlayerCharacter* self, TESFaction* apFaction, bool abViolent, unsigned int auiValue);
    void* slots215[93];
    int (*unk9a0)(PlayerCharacter* self, TESFaction* apFaction);
    int (*unk9a8)(PlayerCharacter* self, TESFaction* apFaction);
};

struct PlayerCharacter
{
    PlayerVtbl* vtbl;
};

// src: PC_PDB_2019 0x140eb3fd0
unsigned int PlayerCharacter_ModCrimeGoldValue(PlayerCharacter* self, TESFaction* apFaction, bool abViolent, int aiValue)
{
    unsigned int uiNewValue = 0;
    if (apFaction)
    {
        int iSum = (abViolent ? self->vtbl->unk9a0(self, apFaction)
                              : self->vtbl->unk9a8(self, apFaction)) + aiValue;
        uiNewValue = iSum > 0 ? iSum : 0;
        self->vtbl->unk6b0(self, apFaction, abViolent, uiNewValue);
    }
    return uiNewValue;
}
}   // namespace ns_PlayerCharacter_ModCrimeGoldValue

// @f4 0x140eb4060  game/ai/PlayerCharacter.cpp:12847
namespace ns_PlayerCharacter_RemoveCrimeGoldValue {

namespace BSCRC32
{
    void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiKey, unsigned int auiSeed);

    template <class T>
    inline unsigned int CRC(const T& arData, unsigned int auiSeed, BSIntToType<8>)
    {
        unsigned int uiHash;
        GenerateCRC(uiHash, reinterpret_cast<const unsigned __int64&>(arData), auiSeed);
        return uiHash;
    }

    template <class T>
    inline unsigned int CRC(const T& arData, unsigned int auiSeed = 0)
    {
        return CRC(arData, auiSeed, BSIntToType<sizeof(T)>());
    }
}

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& arKey) const
    {
        return BSCRC32::CRC(arKey);
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    BSTScatterTableEntry(BSTScatterTableEntry* apNext, const Key& arKey, const Value& arValue)
        : key(arKey), value(arValue), pNext(apNext)
    {
    }

    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
    size_t uiAllocatorHeader;
    Entry* pEntries;
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value mapped_type;
    typedef HashPolicy hash_policy;
    typedef Allocator allocator_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
};

template <class Traits>
class BSTScatterTableKernel
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::entry_type entry_type;
    typedef typename Traits::hash_policy hash_policy;

    struct NoOpPreviousValueFunctor
    {
        void operator()(const mapped_type&) {}
    };

    unsigned int uiPad00;
    unsigned int uiSize;
    unsigned int uiFreeCount;
    unsigned int uiLastFree;
    entry_type* pSentinel;

    entry_type* GetNewEntry(entry_type* apEntries);

    static void ConstructEntry(entry_type* apEntry, entry_type* apNext, const key_type& arKey, const mapped_type& arValue)
    {
        new (apEntry) entry_type(apNext, arKey, arValue);
    }

    template <class Functor>
    bool SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& arKey, const mapped_type& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        entry_type* pBucket = &apEntries[auiHash & (uiSize - 1)];
        if (!pBucket->pNext)
        {
            ConstructEntry(pBucket, pSentinel, arKey, arValue);
            --uiFreeCount;
            return true;
        }
        entry_type* pEntry = pBucket;
        do
        {
            if (pEntry->key == arKey)
            {
                arFunctor(pEntry->value);
                pEntry->value = arValue;
                return true;
            }
            pEntry = pEntry->pNext;
        } while (pEntry != pSentinel);

        entry_type* pFree = GetNewEntry(apEntries);
        if (!pFree)
            return false;

        const unsigned int uiHomeHash = hash_policy()(pBucket->key);
        entry_type* pHome = &apEntries[uiHomeHash & (uiSize - 1)];
        if (pBucket == pHome)
        {
            ConstructEntry(pFree, pBucket->pNext, arKey, arValue);
            pBucket->pNext = pFree;
        }
        else
        {
            entry_type* pPrev = pHome;
            while (pPrev->pNext != pBucket)
                pPrev = pPrev->pNext;
            memcpy_s(pFree, sizeof(entry_type), pBucket, sizeof(entry_type));
            pPrev->pNext = pFree;
            ConstructEntry(pBucket, pSentinel, arKey, arValue);
        }
        return true;
    }

    const entry_type* GetAt(const entry_type* apEntries, unsigned int auiHash, const key_type& arKey) const
    {
        const entry_type* pResult = 0;
        if (apEntries)
        {
            const entry_type* pEntry = &apEntries[(uiSize - 1) & auiHash];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    // Q14: identical arms raise pEntry/this register-coloring weights so pEntry takes rax and hash ecx;
                    // post-RA branch optimization tail-merges both arms and removes the pointer comparison.
                    if (pEntry < reinterpret_cast<const entry_type*>(this))
                    {
                        if (pEntry->key == arKey)
                        {
                            pResult = pEntry;
                            break;
                        }
                        pEntry = pEntry->pNext;
                    }
                    else
                    {
                        if (pEntry->key == arKey)
                        {
                            pResult = pEntry;
                            break;
                        }
                        pEntry = pEntry->pNext;
                    }
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pResult;
    }

    template <class OutputValue>
    bool GetAt(const entry_type* apEntries, unsigned int auiHash, const key_type& arKey, OutputValue& arValue) const
    {
        const entry_type* pEntry = GetAt(apEntries, auiHash, arKey);
        const bool bFound = pEntry != 0;
        if (bFound)
            arValue = pEntry->value;
        return bFound;
    }
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::hash_policy hash_policy;
    typedef typename Traits::allocator_type allocator_type;
    typedef typename Traits::entry_type entry_type;
    typedef typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor NoOpPreviousValueFunctor;

    allocator_type kAllocator;

    bool GetAtImpl(const key_type& arKey, mapped_type& arValue) const
    {
        const unsigned int uiHash = hash_policy()(arKey);
        return this->GetAt(kAllocator.pEntries, uiHash, arKey, arValue);
    }

    void SetAtImpl(const key_type& arKey, const mapped_type& arValue)
    {
        const unsigned int uiHash = hash_policy()(arKey);
        NoOpPreviousValueFunctor kNoOp;
        if (!BSTScatterTableKernel<Traits>::SetAt(kAllocator.pEntries, uiHash, arKey, arValue, kNoOp))
        {
            do
            {
                // Q14: identical arms balance uiHash/uiOldBounty weights during coloring (keeping 0/uiHash in rsi
                // and uiOldBounty in r14) and give Kernel::SetAt multiple callsites so it stays out of line;
                // post-RA branch optimization tail-merges both arms back into the single Rehash/SetAt loop.
                if (this->uiSize)
                {
                    Rehash();
                    if (BSTScatterTableKernel<Traits>::SetAt(kAllocator.pEntries, uiHash, arKey, arValue, kNoOp))
                        break;
                }
                else
                {
                    Rehash();
                    if (BSTScatterTableKernel<Traits>::SetAt(kAllocator.pEntries, uiHash, arKey, arValue, kNoOp))
                        break;
                }
            } while (true);
        }
    }

private:
    void Rehash();
};

template <class Key, class Value>
struct BSTDefaultScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<
    Key,
    Value,
    BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<Key>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
    8> >
{
};

template <class Key, class Value, template <class, class> class TableType = BSTDefaultScatterTable>
class BSTHashMap
{
public:
    uint64_t uiBaseHeader;
    TableType<Key, Value> kTable;

    bool GetAt(const Key& arKey, Value& arValue) const
    {
        return kTable.GetAtImpl(arKey, arValue);
    }

    void SetAt(const Key& arKey, const Value& arValue)
    {
        kTable.SetAtImpl(arKey, arValue);
    }
};

// src: PC_PDB_2019 (CrimeGoldStruct, 16 bytes)
struct CrimeGoldStruct
{
    CrimeGoldStruct()
        : iViolent(0), iNonViolent(0), iTotalNonViolentAccumulated(0), iTotalViolentAccumulated(0)
    {
    }

    unsigned int iViolent;
    unsigned int iNonViolent;
    unsigned int iTotalNonViolentAccumulated;
    unsigned int iTotalViolentAccumulated;
};

// src: PC_PDB_2019 (Bounty::Event)
namespace Bounty
{
    struct Event
    {
        Event(const TESFaction* apFaction, int aiCurrent, int aiOld)
            : pInFaction(apFaction), iCurrentBounty(aiCurrent), iOldBounty(aiOld)
        {
        }

        const TESFaction* pInFaction;
        int iCurrentBounty;
        int iOldBounty;
    };
}

template <>
class BSTEventSource<Bounty::Event>
{
public:
    void Notify(const Bounty::Event& arEvent);

    BSSpinLock mLock;
    BSTArray<BSTEventSink<Bounty::Event>*, BSTArrayHeapAllocator> pSinksA;
    BSTArray<BSTEventSink<Bounty::Event>*, BSTArrayHeapAllocator> pPendingRegistersA;
    BSTArray<BSTEventSink<Bounty::Event>*, BSTArrayHeapAllocator> pPendingUnregistersA;
    unsigned char cNotifying;
};

extern "C" BSReadWriteLock CrimeGoldMapLock;
BSTEventSource<Bounty::Event>& Bounty_QEventSource();

struct MenuOpenCloseEvent;
struct UserEventEnabledEvent;
struct OtherEventEnabledEvent;
struct TESHitEvent;
struct BGSActorDeathEvent;
struct PositionPlayerEvent;
struct PickRefUpdateEvent;

// src: PC_PDB_2019 (PlayerCharacter)
class PlayerCharacter
    : public Actor
    , public BSTEventSink<MenuOpenCloseEvent>
    , public BSTEventSink<MenuModeChangeEvent>
    , public BSTEventSink<UserEventEnabledEvent>
    , public BSTEventSink<OtherEventEnabledEvent>
    , public BSTEventSink<TESHitEvent>
    , public BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent>
    , public IMovementPlayerControlsFilter
    , public BSTEventSource<BGSActorCellEvent>
    , public BSTEventSource<BGSActorDeathEvent>
    , public BSTEventSource<PositionPlayerEvent>
    , public BSTEventSource<PickRefUpdateEvent>
{
public:
    virtual void RemoveCrimeGoldValue(TESFaction* apFaction, bool abViolent, int aiValue);

    BSSpinLock ActorToDisplayOnHUDLock;
    BSSpinLock QuestTargetLock;
    BSTHashMap<const TESFaction*, CrimeGoldStruct, BSTDefaultScatterTable> CrimeGoldMap;
};

// src: PC_PDB_2019 0x140eb4060
void PlayerCharacter::RemoveCrimeGoldValue(TESFaction* apFaction, bool abViolent, int aiValue)
{
    if (apFaction)
    {
        CrimeGoldStruct pgoldstruct;
        CrimeGoldMapLock.LockForWrite();
        CrimeGoldMap.GetAt(apFaction, pgoldstruct);
        const unsigned int uiOldBounty = pgoldstruct.iNonViolent + pgoldstruct.iViolent;
        if (abViolent)
        {
            const int iViolent = pgoldstruct.iViolent + aiValue;
            pgoldstruct.iViolent = iViolent > 0 ? iViolent : 0;
            const int iTotal = pgoldstruct.iTotalViolentAccumulated + aiValue;
            pgoldstruct.iTotalViolentAccumulated = iTotal > 0 ? iTotal : 0;
        }
        else
        {
            const int iNonViolent = pgoldstruct.iNonViolent + aiValue;
            pgoldstruct.iNonViolent = iNonViolent > 0 ? iNonViolent : 0;
            const int iTotal = aiValue + pgoldstruct.iTotalNonViolentAccumulated;
            pgoldstruct.iTotalNonViolentAccumulated = iTotal > 0 ? iTotal : 0;
        }
        CrimeGoldMap.SetAt(apFaction, pgoldstruct);
        CrimeGoldMapLock.UnlockWrite();
        Bounty_QEventSource().Notify(Bounty::Event(apFaction, pgoldstruct.iViolent + pgoldstruct.iNonViolent, uiOldBounty));
    }
}
}   // namespace ns_PlayerCharacter_RemoveCrimeGoldValue

// @f4 0x140eb4350  game/ai/PlayerCharacter.cpp:12965
namespace ns_PlayerCharacter_GetViolentCrimeGoldValue {
class TESFaction;
class BSReadWriteLock
{
public:
	void BSReadWriteLock_LockForRead() throw();  // lock for reading
	void BSReadWriteLock_UnlockRead() throw();  // unlock read

	uint32_t writerThread;  // 00
	uint32_t lockCount;     // 04
};

struct BSReadLockGuard
{
	explicit BSReadLockGuard(BSReadWriteLock* a_lock) : lock(a_lock) { lock->BSReadWriteLock_LockForRead(); }
	~BSReadLockGuard() { lock->BSReadWriteLock_UnlockRead(); }

	BSReadWriteLock* lock;
};

extern BSReadWriteLock CrimeGoldMapLock;

void BSCRC32_GenerateCRC_uint64(uint32_t* a_hash, void* a_key, uint32_t a_seed) throw();  // CRC32 of the key

struct TrackedValue
{
	TrackedValue() : id(0) {}

	uint32_t id;     // 00
	uint32_t unk04;  // 04
	uint32_t unk08;  // 08
	uint32_t unk0C;  // 0C
};

struct MapEntry
{
	void*        key;    // 00
	TrackedValue value;  // 08
	MapEntry*    next;   // 18
};

struct MapIterator
{
	MapIterator(MapEntry* a_entry) : entry(a_entry) {}
	MapIterator(const MapIterator& a_rhs) : entry(a_rhs.entry) {}

	MapEntry* entry;
};

struct ObjectMap
{
	MapIterator find(void* a_key) const { return MapIterator(Find(a_key)); }

	MapEntry* Find(void* a_key) const
	{
		uint32_t hash;
		BSCRC32_GenerateCRC_uint64(&hash, a_key, 0);
		if (!entries)
			return 0;
		MapEntry* probe = &entries[hash & (capacity - 1)];
		if (!probe || !probe->next)
			return 0;
		do {
			if (probe->key == a_key)
				return probe;
			probe = probe->next;
		} while (probe && probe != sentinel);
		return 0;
	}

	uint32_t  unk00;     // 00
	uint32_t  capacity;  // 04
	uint32_t  unk08;     // 08
	uint32_t  unk0C;     // 0C
	MapEntry* sentinel;  // 10
	uint64_t  unk18;     // 18
	MapEntry* entries;   // 20
};

// src: RTTI owner (PlayerCharacter, virtual function slot 308) - id tracked for a_key under the map's read lock, or 0.
class PlayerCharacter
{
public:
	uint32_t GetViolentCrimeGoldValue(void* a_key);

	uint8_t   unk000[0x640];
	ObjectMap tracked;  // 640
};

uint32_t PlayerCharacter::GetViolentCrimeGoldValue(void* apFaction)
{
	TrackedValue pgoldstruct;
	if (apFaction) {
		BSReadLockGuard guard(&CrimeGoldMapLock);
		MapIterator it = tracked.find(apFaction);
		if (it.entry)
			pgoldstruct = it.entry->value;
	}
	return pgoldstruct.id;
}
}   // namespace ns_PlayerCharacter_GetViolentCrimeGoldValue

// @f4 0x140eb4410  game/ai/PlayerCharacter.cpp:12981
namespace ns_PlayerCharacter_GetNonViolentCrimeGoldValue {
struct LocalBSReadWriteLock
{
    void BSReadWriteLock_LockForRead() throw();     // LockForWrite
    void BSReadWriteLock_UnlockRead() throw();     // UnlockWrite

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

extern LocalBSReadWriteLock CrimeGoldMapLock;

struct BSAutoWriteLock
{
    explicit BSAutoWriteLock(LocalBSReadWriteLock* lock) throw() : lock(lock) { lock->BSReadWriteLock_LockForRead(); }
    ~BSAutoWriteLock() throw()
    {
        if (lock)
            lock->BSReadWriteLock_UnlockRead();
    }

    LocalBSReadWriteLock* lock;
};

struct Values
{
    int a;
    int b;
    int c;
    int d;
};

struct Entry
{
    uint64_t key;                 // 0x00
    Values values;      // 0x08
    Entry* next;        // 0x18
};

struct PlayerCharacter
{
    char pad00[0x640];
    uint32_t pad640;
    uint32_t CrimeGoldMap_uiSize;            // 0x644
    char pad648[8];
    Entry* CrimeGoldMap_pTerminator;    // 0x650
    char pad658[8];
    Entry* CrimeGoldMap_pTable;     // 0x660

    Entry* Find(Entry* table, uint32_t hash, uint64_t key)
    {
        Entry* result = 0;
        if (table)
        {
            Entry* entry = &table[hash & (CrimeGoldMap_uiSize - 1)];
            if (entry && entry->next)
            {
                do
                {
                    if (entry->key == key)
                    {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != CrimeGoldMap_pTerminator);
            }
        }
        return result;
    }

    int PlayerCharacter_GetNonViolentCrimeGoldValue(uint64_t key);
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed) throw();

int PlayerCharacter::PlayerCharacter_GetNonViolentCrimeGoldValue(uint64_t key)
{
    int result = 0;
    if (key)
    {
        BSAutoWriteLock guard(&CrimeGoldMapLock);
        Values pgoldstruct;
        pgoldstruct.b = 0;
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key, 0);
        Entry* e = Find(CrimeGoldMap_pTable, hash, key);
        if (e)
            pgoldstruct = e->values;
        result = pgoldstruct.b;
    }
    return result;
}
}   // namespace ns_PlayerCharacter_GetNonViolentCrimeGoldValue

// @f4 0x140eb45e0  game/ai/PlayerCharacter.cpp:12911
namespace ns_PlayerCharacter_GetViolentAccumulatedCrimeGoldValue {
struct LocalBSReadWriteLock
{
    void BSReadWriteLock_LockForRead() throw();     // LockForRead
    void BSReadWriteLock_UnlockRead() throw();     // UnlockRead

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

extern LocalBSReadWriteLock CrimeGoldMapLock;

struct BSAutoReadLock
{
    explicit BSAutoReadLock(LocalBSReadWriteLock* lock) throw() : lock(lock) { lock->BSReadWriteLock_LockForRead(); }
    ~BSAutoReadLock() throw()
    {
        if (lock)
            lock->BSReadWriteLock_UnlockRead();
    }

    LocalBSReadWriteLock* lock;
};

struct Values
{
    int a;
    int b;
    int c;
    int d;
};

struct Entry
{
    uint64_t key;                 // 0x00
    Values values;      // 0x08
    Entry* next;        // 0x18
};

struct PlayerCharacter
{
    char pad00[0x640];
    uint32_t pad640;
    uint32_t CrimeGoldMap_uiSize;            // 0x644
    char pad648[8];
    Entry* CrimeGoldMap_pTerminator;    // 0x650
    char pad658[8];
    Entry* CrimeGoldMap_pTable;     // 0x660

    Entry* Find(Entry* table, uint32_t hash, uint64_t key) const
    {
        Entry* result = 0;
        if (table)
        {
            Entry* entry = &table[hash & (CrimeGoldMap_uiSize - 1)];
            if (entry && entry->next)
            {
                do
                {
                    if (entry->key == key)
                    {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != CrimeGoldMap_pTerminator);
            }
        }
        return result;
    }

    uint32_t PlayerCharacter_GetViolentAccumulatedCrimeGoldValue(uint64_t key) const;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed) throw();

uint32_t PlayerCharacter::PlayerCharacter_GetViolentAccumulatedCrimeGoldValue(uint64_t key) const
{
    uint32_t result = 0;
    if (key)
    {
        BSAutoReadLock guard(&CrimeGoldMapLock);
        Values pgoldstruct;
        pgoldstruct.d = 0;
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key, 0);
        Entry* e = Find(CrimeGoldMap_pTable, hash, key);
        if (e)
            pgoldstruct = e->values;
        result = pgoldstruct.d;
    }
    return result;
}
}   // namespace ns_PlayerCharacter_GetViolentAccumulatedCrimeGoldValue

// @f4 0x140eb46c0  game/ai/PlayerCharacter.cpp:12928
namespace ns_PlayerCharacter_GetNonViolentAccumulatedCrimeGoldValue {
extern uint8_t CrimeGoldMapLock;

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
void BSReadWriteLock_LockForRead(void* lock);
void BSReadWriteLock_UnlockRead(void* lock);

struct CrimeGoldStruct {
    uint32_t iViolent;
    uint32_t iNonViolent;
    uint32_t iTotalNonViolentAccumulated;
    uint32_t iTotalViolentAccumulated;
};

struct Slot {
    uint64_t key;
    CrimeGoldStruct value;
    Slot* next;
};

struct PlayerCharacter {
    uint8_t unk000[0x644];
    uint32_t CrimeGoldMap_uiSize;
    uint8_t unk648[8];
    Slot* CrimeGoldMap_pTerminator;
    uint8_t unk658[8];
    Slot* CrimeGoldMap_pTable;
    uint32_t GetNonViolentAccumulatedCrimeGoldValue(uint64_t key);
};

static inline Slot* Find(PlayerCharacter* table, uint32_t hash, uint64_t key)
{
    Slot* found = 0;
    Slot* slots = table->CrimeGoldMap_pTable;
    if (slots != 0) {
        Slot* slot = &slots[hash & (table->CrimeGoldMap_uiSize - 1)];
        if (slot != 0 && slot->next != 0) {
            do {
                if (slot->key == key) {
                    found = slot;
                    break;
                }
                slot = slot->next;
                if (slot == 0)
                    break;
            } while (slot != table->CrimeGoldMap_pTerminator);
        }
    }
    return found;
}

uint32_t PlayerCharacter::GetNonViolentAccumulatedCrimeGoldValue(uint64_t key)
{
    uint32_t result = 0;
    if (key != 0) {
        BSReadWriteLock_LockForRead(&CrimeGoldMapLock);

        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key, 0);

        Slot* found = Find(this, hash, key);
        if (found != 0) {
            CrimeGoldStruct pgoldstruct = found->value;
            result = pgoldstruct.iTotalNonViolentAccumulated;
        }

        BSReadWriteLock_UnlockRead(&CrimeGoldMapLock);
    }
    return result;
}
}   // namespace ns_PlayerCharacter_GetNonViolentAccumulatedCrimeGoldValue

// @f4 0x140eb4780  game/ai/PlayerCharacter.cpp:12998
namespace ns_PlayerCharacter_GetStolenItemValueNoCrime {
// PlayerCharacter::GetStolenItemValueNoCrime (0x140eb4780): the value of the items stolen from a faction without a
// crime being reported.

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

protected:
    template <class> friend class BSTScatterTableKernel;

    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    // Visit every value until the functor stops.
    template <class F>
    void ForEachImpl(F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey, it->kValue);
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

private:
    void Rehash();

protected:
    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    struct NoOpPreviousValueFunctor
    {
    };

    entry_type* GetNewEntry(entry_type* apEntries);

    template <class F>
    bool SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor);

    __forceinline void SetAt(const key_type& akKey, const value_type& akValue)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        NoOpPreviousValueFunctor kFunctor;
        while (!SetAt(this->pEntries, uiHash, akKey, akValue, kFunctor))
            this->Rehash();
    }
};

// Stores the value under the key; false when the table must grow first.
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor)
{
    if (!apEntries)
        return false;
    entry_type* pBucket = &apEntries[auiHash & (this->uiCapacity - 1)];
    if (!pBucket->pNext)
    {
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
        pBucket->pNext = this->pSentinel;
        --this->uiFree;
        return true;
    }
    entry_type* pEntry = pBucket;
    do
    {
        if (pEntry->kKey == akKey)
        {
            pEntry->kValue = akValue;
            return true;
        }
        pEntry = pEntry->pNext;
    } while (pEntry != this->pSentinel);

    entry_type* pFree = GetNewEntry(apEntries);
    if (!pFree)
        return false;
    entry_type* pHome = &apEntries[typename Traits::hash_policy()(pBucket->kKey) & (this->uiCapacity - 1)];
    if (pBucket == pHome)
    {
        pFree->kKey = akKey;
        pFree->kValue = akValue;
        pFree->pNext = pBucket->pNext;
        pBucket->pNext = pFree;
    }
    else
    {
        entry_type* pPrev = pHome;
        while (pPrev->pNext != pBucket)
            pPrev = pPrev->pNext;
        memcpy_s(pFree, sizeof(entry_type), pBucket, sizeof(entry_type));
        pPrev->pNext = pFree;
        pBucket->pNext = this->pSentinel;
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
    }
    return true;
}

template <class Key, class Value>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                      BSTScatterTableDefaultHashPolicy<Key>,
                                                                      BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                      8> >
{
};

class TESFaction;

struct StolenItemValueStruct
{
    StolenItemValueStruct() : iStolenItemValueNoCrime(0), iStolenItemValueCrime(0) {}

    int iStolenItemValueNoCrime;    // 00
    int iStolenItemValueCrime;      // 04
};

class PlayerCharacter
{
public:
    unsigned int GetStolenItemValueNoCrime(const TESFaction* apFaction) const;

    char cPad000[0x668];
    BSTHashMap<const TESFaction*, StolenItemValueStruct> StolenItemValueMap;    // 668
};

// src: PC_PDB_2019 0x140eb4780
unsigned int PlayerCharacter::GetStolenItemValueNoCrime(const TESFaction* apFaction) const
{
    unsigned int uiValue = 0;
    if (apFaction)
    {
        StolenItemValueStruct pstolenstruct;
        StolenItemValueMap.GetValue(apFaction, pstolenstruct);
        uiValue = pstolenstruct.iStolenItemValueNoCrime;
    }
    return uiValue;
}
}   // namespace ns_PlayerCharacter_GetStolenItemValueNoCrime

// @f4 0x140eb4830  game/ai/PlayerCharacter.cpp:13013
namespace ns_PlayerCharacter_GetStolenItemValueCrime {
class TESFaction;
void BSCRC32_GenerateCRC_uint64(uint32_t& crc, const void* key, uint32_t seed);

struct CountedValue
{
    uint32_t unk00;
    uint32_t count;
};

struct ScatterEntry
{
    const void* key;
    CountedValue value;
    ScatterEntry* next;
};

struct MapIterator
{
    ScatterEntry* entry;
    MapIterator(ScatterEntry* found) : entry(found) {}
};

struct ScatterTable
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    ScatterEntry* sentinel;
    void* unk18;
    ScatterEntry* entries;
    MapIterator Find(const void* key)
    {
        uint32_t crc;
        BSCRC32_GenerateCRC_uint64(crc, key, 0);
        ScatterEntry* found = 0;
        if (entries)
        {
            ScatterEntry* entry = &entries[crc & (capacity - 1)];
            if (entry && entry->next)
            {
                do
                {
                    if (entry->key == key)
                    {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return MapIterator(found);
    }
};

struct PlayerCharacter
{
    ScatterTable& GetTable() { return *reinterpret_cast<ScatterTable*>(reinterpret_cast<uint8_t*>(this) + 0x670); }

    uint32_t PlayerCharacter_GetStolenItemValueCrime(const TESFaction* key);
};

// Returns the count stored for the key, or 0 when the key is not in the table.
uint32_t PlayerCharacter::PlayerCharacter_GetStolenItemValueCrime(const TESFaction* apFaction)
{
    if (apFaction)
    {
        CountedValue pstolenstruct;
        pstolenstruct.count = 0;
        MapIterator it = GetTable().Find(apFaction);
        if (it.entry)
            pstolenstruct = it.entry->value;
        return pstolenstruct.count;
    }
    return 0;
}
}   // namespace ns_PlayerCharacter_GetStolenItemValueCrime

// @f4 0x140eb48f0  game/ai/PlayerCharacter.cpp:13027
namespace ns_PlayerCharacter_SetStolenItemValueNoCrime {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(const typename Traits::KeyType& arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable::GetAt, inlined (copies the key's value out when it is there).  src: reasoned name
    __forceinline bool GetAt(const typename Traits::KeyType& arKey, typename Traits::ValueType& arValue) const
    {
        const typename Kernel::Entry* entry = Find(arKey);
        if (entry) {
            arValue = entry->value;
            return true;
        }
        return false;
    }
    // Finds the key's entry.  src: reasoned name
    __forceinline const typename Kernel::Entry* Find(const typename Traits::KeyType& arKey) const
    {
        const uint32_t hash = this->CalcHash(arKey);
        const typename Kernel::Entry* result = 0;
        if (this->m_entries) {
            const typename Kernel::Entry* entry = &this->m_entries[hash & (this->m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == arKey) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != this->m_sentinel);
            }
        }
        return result;
    }
    // BSTScatterTable remove, inlined (frees the key's entry).  src: reasoned name
    __forceinline void Remove(const typename Traits::KeyType& arKey)
    {
        const uint64_t hash = this->CalcHash(arKey);
        typename Kernel::Entry* entries = this->m_entries;
        if (entries) {
            typename Kernel::Entry* entry = &entries[hash & (this->m_capacity - 1)];
            if (entry->next) {
                typename Kernel::Entry* prev = 0;
                typename Kernel::Entry* sentinel = this->m_sentinel;
                do {
                    if (entry->key == arKey) {
                        typename Kernel::Entry* next = entry->next;
                        if (next == sentinel) {
                            if (prev)
                                prev->next = sentinel;
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                            next->next = 0;
                        }
                        ++this->m_freeCount;
                        break;
                    }
                    prev = entry;
                    entry = entry->next;
                } while (entry != sentinel);
            }
        }
    }
};

class TESFaction;

// src: PC_PDB_2019 (layout from the code)
struct StolenItemValueStruct
{
    uint32_t uiNoCrime;         // 00
    uint32_t uiCrime;           // 04
};

typedef BSTScatterTableTraits<const TESFaction*, StolenItemValueStruct, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<const TESFaction*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<const TESFaction*, StolenItemValueStruct,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    StolenItemValueTraits;

// src: PC_PDB_2019 (BSTHashMap<const TESFaction*, StolenItemValueStruct, BSTDefaultScatterTable>; layout from the code)
struct StolenItemValueMapType
{
    uint8_t pad00[0x08];
    BSTScatterTable<StolenItemValueTraits> m_table;     // 08
};

// src: PC_PDB_2019
class PlayerCharacter
{
public:
    void SetStolenItemValueNoCrime(TESFaction* apFaction, uint32_t aiValue);

    uint8_t pad000[0x668];
    StolenItemValueMapType StolenItemValueMap;          // 668
};

// src: PC_PDB_2019 0x140eb48f0
void PlayerCharacter::SetStolenItemValueNoCrime(TESFaction* apFaction, uint32_t aiValue)
{
    if (apFaction) {
        StolenItemValueStruct pstolenstruct;
        pstolenstruct.uiCrime = 0;
        StolenItemValueMap.m_table.GetAt(apFaction, pstolenstruct);
        pstolenstruct.uiNoCrime = aiValue;
        StolenItemValueMap.m_table.SetAt(apFaction, pstolenstruct);
    }
}
}   // namespace ns_PlayerCharacter_SetStolenItemValueNoCrime

// @f4 0x140eb4a10  game/ai/PlayerCharacter.cpp:13044
extern "C" uint32_t PlayerCharacter_GetStolenItemValueNoCrime(void* self, void* ptr);
extern "C" void PlayerCharacter_SetStolenItemValueNoCrime(void* self, void* ptr, uint32_t value);

extern "C" void PlayerCharacter_ModStolenItemValueNoCrime(void* self, void* ptr, uint32_t value)
{
    if (ptr == nullptr)
        return;
    uint32_t base = PlayerCharacter_GetStolenItemValueNoCrime(self, ptr);
    uint32_t sum = value + base;
    PlayerCharacter_SetStolenItemValueNoCrime(self, ptr, sum);
}

// @f4 0x140eb4a60  game/ai/PlayerCharacter.cpp:13058
namespace ns_PlayerCharacter_SetStolenItemValueCrime {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(const typename Traits::KeyType& arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable::GetAt, inlined (copies the key's value out when it is there).  src: reasoned name
    __forceinline bool GetAt(const typename Traits::KeyType& arKey, typename Traits::ValueType& arValue) const
    {
        const typename Kernel::Entry* entry = Find(arKey);
        if (entry) {
            arValue = entry->value;
            return true;
        }
        return false;
    }
    // Finds the key's entry.  src: reasoned name
    __forceinline const typename Kernel::Entry* Find(const typename Traits::KeyType& arKey) const
    {
        const uint32_t hash = this->CalcHash(arKey);
        const typename Kernel::Entry* result = 0;
        if (this->m_entries) {
            const typename Kernel::Entry* entry = &this->m_entries[hash & (this->m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == arKey) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != this->m_sentinel);
            }
        }
        return result;
    }
    // BSTScatterTable remove, inlined (frees the key's entry).  src: reasoned name
    __forceinline void Remove(const typename Traits::KeyType& arKey)
    {
        const uint64_t hash = this->CalcHash(arKey);
        typename Kernel::Entry* entries = this->m_entries;
        if (entries) {
            typename Kernel::Entry* entry = &entries[hash & (this->m_capacity - 1)];
            if (entry->next) {
                typename Kernel::Entry* prev = 0;
                typename Kernel::Entry* sentinel = this->m_sentinel;
                do {
                    if (entry->key == arKey) {
                        typename Kernel::Entry* next = entry->next;
                        if (next == sentinel) {
                            if (prev)
                                prev->next = sentinel;
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                            next->next = 0;
                        }
                        ++this->m_freeCount;
                        break;
                    }
                    prev = entry;
                    entry = entry->next;
                } while (entry != sentinel);
            }
        }
    }
};


// src: PC_PDB_2019 (layout from the code)
struct StolenItemValueStruct
{
    uint32_t uiNoCrime;         // 00
    uint32_t uiCrime;           // 04
};

typedef BSTScatterTableTraits<const TESFaction*, StolenItemValueStruct, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<const TESFaction*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<const TESFaction*, StolenItemValueStruct,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    StolenItemValueTraits;

// src: PC_PDB_2019 (BSTHashMap<const TESFaction*, StolenItemValueStruct, BSTDefaultScatterTable>; layout from the code)
struct StolenItemValueMapType
{
    uint8_t pad00[0x08];
    BSTScatterTable<StolenItemValueTraits> m_table;     // 08
};

// src: PC_PDB_2019
class PlayerCharacter
{
public:
    void SetStolenItemValueCrime(TESFaction* apFaction, uint32_t aiValue);

    uint8_t pad000[0x668];
    StolenItemValueMapType StolenItemValueMap;          // 668
};

// src: PC_PDB_2019 0x140eb4a60
void PlayerCharacter::SetStolenItemValueCrime(TESFaction* apFaction, uint32_t aiValue)
{
    if (apFaction) {
        StolenItemValueStruct pstolenstruct;
        pstolenstruct.uiNoCrime = 0;
        StolenItemValueMap.m_table.GetAt(apFaction, pstolenstruct);
        pstolenstruct.uiCrime = aiValue;
        StolenItemValueMap.m_table.SetAt(apFaction, pstolenstruct);
    }
}
}   // namespace ns_PlayerCharacter_SetStolenItemValueCrime

// @f4 0x140eb4b80  game/ai/PlayerCharacter.cpp:13073
struct QueueItem;

struct ItemQueue {
    void PlayerCharacter_ModStolenItemValueCrime(QueueItem* item, uint32_t extra);
    uint32_t PlayerCharacter_GetStolenItemValueCrime(QueueItem* item);
    void PlayerCharacter_SetStolenItemValueCrime(QueueItem* item, uint32_t total);
};

// Re-queues item with extra added to its current count.
void ItemQueue::PlayerCharacter_ModStolenItemValueCrime(QueueItem* item, uint32_t extra) {
    if (item) {
        PlayerCharacter_SetStolenItemValueCrime(item, extra + PlayerCharacter_GetStolenItemValueCrime(item));
    }
}

// @f4 0x140eb5440  game/ai/PlayerCharacter.cpp:13301
namespace ns_PlayerCharacter_ServePrisonTime {
class TESForm;
class TESObjectREFR;
class TESForm { public: char unk00[0x60]; TESObjectREFR* unk60; };
class TESObjectREFR
{
public:
    virtual void v000(); virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent(); virtual void InitComponent(); virtual void v005(); virtual void v006(); virtual void InitializeData();
    virtual void ClearData(); virtual void Load(); virtual void LoadPartial(); virtual void LoadEdit(); virtual void CreateDuplicateForm(); virtual void AddChange(); virtual void RemoveChange(); virtual void FindInFileFast();
    virtual void CheckSaveGame(); virtual void SaveGame(); virtual void LoadGame(); virtual void InitLoadGame(); virtual void FinishLoadGame(); virtual void Revert(); virtual void InitItemImpl(); virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile(); virtual void GetSavedFormType(); virtual void GetFormDetailedString(); virtual void GetKnown(); virtual void GetRandomAnim(); virtual void GetPlayable(); virtual void IsHeadingMarker(); virtual void IsHeadtrackMarker();
    virtual void GetDangerous(); virtual void QHasCurrents(); virtual void GetObstacle(); virtual void QIsLODLandObject(); virtual void GetOnLocalMap(); virtual void GetMustUpdate(); virtual void SetOnLocalMap(); virtual void GetIgnoredBySandbox();
    virtual void SetDelete(); virtual void SetAltered(); virtual void SaveObjectBound(); virtual void LoadObjectBound(); virtual void SavePreviewTransform(); virtual void LoadPreviewTransform(); virtual void IsBoundObject(); virtual void IsObject();
    virtual void IsMagicItem(); virtual void IsWater(); virtual void v032(); virtual void v033(); virtual void GetRefCount(); virtual void GetTextForParsedSubTag(); virtual void Copy(); virtual void BelongsInGroup();
    virtual void CreateGroupData(); virtual void GetFormEditorIDLength(); virtual void GetFormEditorID(); virtual void SetFormEditorID(); virtual void IsParentForm(); virtual void IsParentFormTree(); virtual void IsFormTypeChild(); virtual void LoopingActivate();
    virtual void Activate(); virtual void SetFormID(); virtual void GetObjectTypeName(); virtual void QAvailableInGame(); virtual void GetObjectTemplate(); virtual void GetPreviewTransform(); virtual void GetSoundTagComponent(); virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl(); virtual void GetDesirability(); virtual void Predestroy(); virtual void PreModelLoaderQueueing(); virtual void v04c(); virtual void v04d(); virtual void IsTalking(); virtual void ForceEditorLocation();
    virtual void Update3DPosition(); virtual void UpdateSoundCallBack(); virtual void SetDialoguewithPlayer(); virtual void AddDynamicIdleCRC(); virtual void GetPreviousDynamicIdleCRCS(); virtual void GetFullLODRef(); virtual void SetFullLODRef(); virtual void GetSequencer();
    virtual void QCanUpdateSync(); virtual void GetAllowPromoteToPersistent(); virtual void DoesFloat(); virtual void CheckForCurrentAliasPackage(); virtual void GetCurrentScene(); virtual void SetCurrentScene(); virtual void UpdateInDialogue(); virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch(); virtual void StopCurrentDialogue(); virtual void FadeCurrentDialogue(); virtual void PauseCurrentDialogue(); virtual void ResumeCurrentDialogue(); virtual void SetActorCause(); virtual void GetActorCause(); virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound(); virtual void GetStartingAngle(); virtual void GetStartingLocation(); virtual void SetStartingPosition(); virtual void UpdateRefLight(); virtual void RemoveItem(); virtual void AddWornOutfitImpl(); virtual void AddWornItem();
    virtual void v070(); virtual void v071(); virtual void SetEquipStateLocked(); virtual void SendContainerChangedEvent(); virtual void UnequipArmorFromSlot(); virtual void RemoveAllObjectsWorn(); virtual void PostRemoveWornObject(); virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags(); virtual void AdjustItemWeight(); virtual void AddObjecttoContainer(); virtual void GetLookingAtLocation(); virtual void GetMagicCaster(); virtual void GetMagicTarget(); virtual void IsChild(); virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase(); virtual void GetFaceNodeSkinned(); virtual void GetFaceNode(); virtual void ClampToGround(); virtual void DetachHavok(); virtual void InitHavok(); virtual void Load3D(); virtual void Release3DRelatedData();
    virtual void Set3D(); virtual void ShouldBackgroundClone(); virtual void IsReadyForAttach(); virtual void v08b(); virtual void v08c(); virtual void GetFullyLoaded3D(); virtual void Is3rdPersonVisible(); virtual void PopulateGraphProjectsToLoad();
    virtual void GetTESModel(); virtual void GetVisualsRace(); virtual void GetPhysicsTransform(); virtual void GetBoundMin(); virtual void GetBoundMax(); virtual void GetBehaviorRootNameOverrides(); virtual void GetBehaviorRootNameReplacement(); virtual void GetBehaviorRootData();
    virtual void OnHeadInitialized(); virtual void InitNonNPCAnimation(); virtual void CheckAndFixSkinAndBoneOrder(); virtual void ModifyAnimationUpdateData(); virtual void ShouldSaveAnimationOnUnloading(); virtual void ShouldSaveAnimationOnSaving(); virtual void ShouldPerformRevert(); virtual void UpdateAnimation();
    virtual void CollectPickNodes(); virtual void v0a1(); virtual void v0a2(); virtual void GetCurrentBiped(); virtual void SetBiped(); virtual void AttachWeapon(); virtual void RemoveWeapon(); virtual void CreateInventoryList();
    virtual void DestroyInventoryList(); virtual void SetRunsInLow(); virtual void SetObjectReference(); virtual void MoveHavok(); virtual void GetLinearVelocity(); virtual void ApplyMovementDelta(); virtual void SetActionComplete(); virtual void SetMovementComplete();
    virtual void Disable(); virtual void ResetInventory(); virtual void GetCurrent3D(); virtual void v0b3(); virtual void v0b4(); virtual void v0b5(); virtual void v0b6(); virtual void OnAddCellPerformQueueReference();
    virtual void DoMoveToHigh(); virtual void TryMoveToMiddleLow(); virtual void TryChangeSkyCellActorsProcessLevel(); virtual void SetDisplayGeometry(); virtual void TryUpdateActorLastSeenTime(); virtual void SaveGameTest(); virtual void GetSaveParentCell(); virtual void SetParentCell();
    virtual void IsDead(); virtual void ProcessInWater(); virtual void ApplyCurrent(); virtual void GetDecalGroup(); virtual void InitDefaultWornImpl(); virtual void HasKeywordHelper(); virtual void PlayPickUpSound(); virtual void GetHeading();
    virtual void SetAvoidanceDisabled(); virtual void DrawWeaponMagicHands(); virtual void SetPosition(); virtual void KillDying(); virtual void Resurrect(); virtual void PutActorInChairBedQuick(); virtual void PutActorOnMountQuick(); virtual void Update();
    virtual void UpdateNoAI(); virtual void UpdateMotionDrivenState(); virtual void UpdateCharacterControllerSimulationSettings(); virtual void PotentiallyFixRagdollState(); virtual void UpdateNonRenderSafe(); virtual void ShouldHandleEquipNow(); virtual void SetCrimeGoldValue(); virtual void ModCrimeGoldValue();
    virtual void RemoveCrimeGoldValue();
    virtual unsigned GetPrisonId(TESForm* a);
    BGSLocation* GetCurrentLocation() const;
};
class TES { public: void ShowLoadingMenu(BGSLocation* loc, bool a, bool b); };
class BGSServedTime { public: char unk00[0x20]; BGSServedTime(unsigned id, TESForm* f, BGSLocation* loc, unsigned days); };
class PlayerCharacter;
class BGSStoryEventManager { friend class PlayerCharacter; protected: unsigned AddEvent(unsigned type, const void* data); };
struct DaysJailed { struct Event { unsigned days; }; };
template <class T> class BSTEventSource { public: void Notify(const T& e); };
class PlayerCharacter : public TESObjectREFR
{
public:
    char unk08[0x60 - 8];
    char unk68[0xa28 - 0x60];
    TESForm* pPrison;
    unsigned uiDaysJailed;
    void PassTime(int hours, bool b);
    void GoToOutsidePrisonMarker();
    void ServePrisonTime();
};
BSTEventSource<DaysJailed::Event>* DaysJailed_QEventSource();
extern PlayerCharacter* pPlayer_2;
extern TES* tes_2;
extern unsigned BGSServedTime_uiIndex;
// src: PC_PDB_2019 0x140eb5440
void PlayerCharacter::ServePrisonTime()
{
    if (pPrison)
    {
        BGSLocation* loc = 0;
        BGSLocation* show = 0;
        if (pPrison->unk60)
        {
            loc = pPrison->unk60->GetCurrentLocation();
            show = loc;
        }
        if (!show)
            show = pPlayer_2->GetCurrentLocation();
        tes_2->ShowLoadingMenu(show, false, false);
        unsigned id = GetPrisonId(pPrison);
        BGSServedTime servetime(id, pPrison, loc, uiDaysJailed);
        BSTSingletonImplicit<BGSStoryEventManager>::QInstance().AddEvent(BGSServedTime_uiIndex, &servetime);
        DaysJailed::Event ev;
        ev.days = uiDaysJailed;
        DaysJailed_QEventSource()->Notify(ev);
        PassTime(uiDaysJailed * 24, true);
        GoToOutsidePrisonMarker();
        ((AIProcess*)*(AIProcess**)((char*)pPlayer_2 + 0x300))->SetEndAlarm(false);
    }
}
}   // namespace ns_PlayerCharacter_ServePrisonTime

// @f4 0x140eb5550  game/ai/PlayerCharacter.cpp:13384
namespace ns_PlayerCharacter_PayFine {
struct BSHandleRefObject {
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
  void DecRefCount() {
    if (((unsigned)_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
      DeleteThis();
  }
  volatile long uiRefCount;
};

template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  ~NiPointer() throw() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(0) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs)
      : iBits(aRhs.iBits) {}
  unsigned iBits;
};


class TESForm;
class TESFaction;
class TESObjectREFR;
class Actor;
class AIProcess;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;

struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  typedef T ObjectType;
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > HandleType;
  static bool GetSmartPointer(HandleType &aHandle,
                              NiPointer<T> &spSmartPointerOut) throw();
  static bool GetSmartPointer(const HandleType &aHandle,
                              NiPointer<T> &spSmartPointerOut) throw();
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    HandleType &aHandle, NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        ((unsigned)spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const HandleType &aHandle, NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        ((unsigned)spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> RefManager;

class TESForm {
public:
  virtual void Virtual000();
  virtual void GetFormComponentType();
  virtual void InitializeDataComponent();
  virtual void ClearDataComponent();
  virtual void InitComponent();
  virtual void Virtual005();
  virtual void Virtual006();
  virtual void InitializeData();
  virtual void ClearData();
  virtual void Load();
  virtual void LoadPartial();
  virtual void LoadEdit();
  virtual void CreateDuplicateForm();
  virtual void AddChange();
  virtual void RemoveChange();
  virtual void FindInFileFast();
  virtual void CheckSaveGame();
  virtual void SaveGame();
  virtual void LoadGame();
  virtual void InitLoadGame();
  virtual void FinishLoadGame();
  virtual void Revert();
  virtual void InitItemImpl();
  virtual void GetRevertFile();
  virtual void GetDescriptionOwnerFile();
  virtual void GetSavedFormType();
  virtual void GetFormDetailedString();
  virtual void GetKnown();
  virtual void GetRandomAnim();
  virtual void GetPlayable();
  virtual void IsHeadingMarker();
  virtual void IsHeadtrackMarker();
  virtual void GetDangerous();
  virtual void QHasCurrents();
  virtual void GetObstacle();
  virtual void QIsLODLandObject();
  virtual void GetOnLocalMap();
  virtual void GetMustUpdate();
  virtual void SetOnLocalMap();
  virtual void GetIgnoredBySandbox();
  virtual void SetDelete();
  virtual void SetAltered();
  virtual void SaveObjectBound();
  virtual void LoadObjectBound();
  virtual void SavePreviewTransform();
  virtual void LoadPreviewTransform();
  virtual void IsBoundObject();
  virtual void IsObject();
  virtual void IsMagicItem();
  virtual void IsWater();
  virtual void Virtual050();
  virtual void Virtual051();
  virtual void GetRefCount();
  virtual void GetTextForParsedSubTag();
  virtual void Copy();
  virtual void BelongsInGroup();
  virtual void CreateGroupData();
  virtual void GetFormEditorIDLength();
  virtual void GetFormEditorID();
  virtual void SetFormEditorID();
  virtual void IsParentForm();
  virtual void IsParentFormTree();
  virtual void IsFormTypeChild();
  virtual void LoopingActivate();
  virtual void Activate();
  virtual void SetFormID();
  virtual void GetObjectTypeName();
  virtual void QAvailableInGame();
  virtual void GetObjectTemplate();
  virtual void GetPreviewTransform();
  virtual void GetSoundTagComponent();
  virtual void GetFilledSlots();
  virtual void GetFilledSlotsImpl();
  virtual void GetDesirability();
  virtual void Predestroy();
  virtual void PreModelLoaderQueueing();
  virtual void Virtual076();
  virtual void Virtual077();
  virtual void IsTalking();
  virtual void ForceEditorLocation();
  virtual void Update3DPosition();
  virtual void UpdateSoundCallBack();
  virtual void SetDialoguewithPlayer();
  virtual void AddDynamicIdleCRC();
  virtual void GetPreviousDynamicIdleCRCS();
  virtual void GetFullLODRef();
  virtual void SetFullLODRef();
  virtual void GetSequencer();
  virtual void QCanUpdateSync();
  virtual void GetAllowPromoteToPersistent();
  virtual void DoesFloat();
  virtual void CheckForCurrentAliasPackage();
  virtual void GetCurrentScene();
  virtual void SetCurrentScene();
  virtual void UpdateInDialogue();
  virtual void GetExclusiveBranch();
  virtual void SetExclusiveBranch();
  virtual void StopCurrentDialogue();
  virtual void FadeCurrentDialogue();
  virtual void PauseCurrentDialogue();
  virtual void ResumeCurrentDialogue();
  virtual void SetActorCause();
  virtual void GetActorCause();
  virtual void GetActorWidthOrRefDiameter();
  virtual void GetActorHeightOrRefBound();
  virtual void GetStartingAngle();
  virtual void GetStartingLocation();
  virtual void SetStartingPosition();
  virtual void UpdateRefLight();
  virtual void RemoveItem();
  virtual void AddWornOutfitImpl();
  virtual void AddWornItem();
  virtual void Virtual112();
  virtual void Virtual113();
  virtual void SetEquipStateLocked();
  virtual void SendContainerChangedEvent();
  virtual void UnequipArmorFromSlot();
  virtual void RemoveAllObjectsWorn();
  virtual void PostRemoveWornObject();
  virtual void Set3DUpdateFlag();
  virtual void ClearAll3DUpdateFlags();
  virtual void AdjustItemWeight();
  virtual void AddObjecttoContainer();
  virtual void GetLookingAtLocation();
  virtual void GetMagicCaster();
  virtual void GetMagicTarget();
  virtual void IsChild();
  virtual void GetTemplateActorBase();
  virtual void SetTemplateActorBase();
  virtual void GetFaceNodeSkinned();
  virtual void GetFaceNode();
  virtual void ClampToGround();
  virtual void DetachHavok();
  virtual void InitHavok();
  virtual void Load3D();
  virtual void Release3DRelatedData();
  virtual void Set3D();
  virtual void ShouldBackgroundClone();
  virtual void IsReadyForAttach();
  virtual void Virtual139();
  virtual void Virtual140();
  virtual void GetFullyLoaded3D();
  virtual void Is3rdPersonVisible();
  virtual void PopulateGraphProjectsToLoad();
  virtual void GetTESModel();
  virtual void GetVisualsRace();
  virtual void GetPhysicsTransform();
  virtual void GetBoundMin();
  virtual void GetBoundMax();
  virtual void GetBehaviorRootNameOverrides();
  virtual void GetBehaviorRootNameReplacement();
  virtual void GetBehaviorRootData();
  virtual void OnHeadInitialized();
  virtual void InitNonNPCAnimation();
  virtual void CheckAndFixSkinAndBoneOrder();
  virtual void ModifyAnimationUpdateData();
  virtual void ShouldSaveAnimationOnUnloading();
  virtual void ShouldSaveAnimationOnSaving();
  virtual void ShouldPerformRevert();
  virtual void UpdateAnimation();
  virtual void CollectPickNodes();
  virtual void Virtual161();
  virtual void Virtual162();
  virtual void GetCurrentBiped();
  virtual void SetBiped();
  virtual void AttachWeapon();
  virtual void RemoveWeapon();
  virtual void CreateInventoryList();
  virtual void DestroyInventoryList();
  virtual void SetRunsInLow();
  virtual void SetObjectReference();
  virtual void MoveHavok();
  virtual void GetLinearVelocity();
  virtual void ApplyMovementDelta();
  virtual void SetActionComplete();
  virtual void SetMovementComplete();
  virtual void Disable();
  virtual void ResetInventory();
  virtual void GetCurrent3D();
  virtual void Virtual179();
  virtual void Virtual180();
  virtual void Virtual181();
  virtual void Virtual182();
  virtual void OnAddCellPerformQueueReference();
  virtual void DoMoveToHigh();
  virtual void TryMoveToMiddleLow();
  virtual void TryChangeSkyCellActorsProcessLevel();
  virtual void SetDisplayGeometry();
  virtual void TryUpdateActorLastSeenTime();
  virtual void SaveGameTest();
  virtual void GetSaveParentCell();
  virtual void SetParentCell();
  virtual void IsDead();
  virtual void ProcessInWater();
  virtual void ApplyCurrent();
  virtual void GetDecalGroup();
  virtual void InitDefaultWornImpl();
  virtual void HasKeywordHelper();
  virtual void PlayPickUpSound();
  virtual void GetHeading();
  virtual void SetAvoidanceDisabled();
  virtual void DrawWeaponMagicHands();
  virtual void SetPosition();
  virtual void KillDying();
  virtual void Resurrect();
  virtual void PutActorInChairBedQuick();
  virtual void PutActorOnMountQuick();
  virtual void Update();
  virtual void UpdateNoAI();
  virtual void UpdateMotionDrivenState();
  virtual void UpdateCharacterControllerSimulationSettings();
  virtual void PotentiallyFixRagdollState();
  virtual void UpdateNonRenderSafe();
  virtual void ShouldHandleEquipNow();
  virtual void SetCrimeGoldValue();
  virtual void ModCrimeGoldValue();
  virtual void RemoveCrimeGoldValue();
  virtual int GetCrimeGoldValue(const TESFaction *apFaction);
  virtual void GoToPrison();
  virtual void ServePrisonTime();
  virtual void PayFine();
  virtual void GetCurrentEyeLevel();
  virtual void SetInDialoguewithPlayer();
  virtual void GetCannibal();
  virtual void SetCannibal();
  virtual void GetVampireFeed();
  virtual void SetVampireFeed();
  virtual void InitiateVampireFeedPackage();
  virtual void InitiateCannibalPackage();
  virtual void GetEyeHeading();
  virtual void GetEyeAngles();
  virtual void GetEyeVector();
  virtual void SetRefraction();
  virtual void GetAcrobatics();
  virtual void Get3DUpdateFlag();
  virtual void DropObject();
  virtual void PickUpObject();
  virtual void AttachArrow();
  virtual void DetachArrow();
  virtual void ReloadWeapon();
  virtual void UseAmmo();
  virtual void CalculateCachedOwnerIsInCombatantFaction();
  virtual void GetCombatGroup();
  virtual void SetCombatGroup();
  virtual void CheckValidTarget();
  virtual void InitiateDialogue();
  virtual void EndDialogue();
  virtual void SetUpTalkingActivatorActor();
  virtual void InitiateFlee();
  virtual void InitiateGetUpPackage();
  virtual void PutCreatedPackage();
  virtual void UpdateAlpha();
  virtual void SetAlpha();
  virtual void GetAlpha();
  virtual void IsInCombat();
  virtual void UpdateCombat();
  virtual void StopCombat();
  virtual void GetUsesAttackPercents();
  virtual void GetPowerAttackPercent();
  virtual void WeaponSwingCallBack();
  virtual void SetActorStartingPosition();
  virtual void SetLifeState();
  virtual void HasBeenAttacked();
  virtual void SetBeenAttacked();
  virtual void UseSkill();
  virtual void IsAtPoint();
  virtual void IsInFaction();
  virtual void HasPerkEntries();
  virtual void ForEachPerkEntry();
  virtual void ApplyPerksFromBase();
  virtual void StartPowerAttackCoolDown();
  virtual void IsPowerAttackCoolingDown();
  virtual void HandleHealthDamage();
  virtual void QSpeakingDone();
  virtual void SetSpeakingDone();
  virtual void CalculateLOSLocation();
  virtual void CreateMovementController();
  virtual void ShouldPivotToFaceCamera();
  virtual void GetSpeakingAnimArchType();
  virtual void KillImpl();
  virtual void DoReparentWeapon();
  virtual void DrinkPotion();
  virtual void CheckCast();
  virtual void CheckTempModifiers();
  virtual void SetLastRiddenMount();
  virtual void QLastRiddenMount();
  virtual void CalculateCachedOwnerIsUndead();
  virtual void CalculateCachedOwnerIsNPC();
  virtual void SetSneaking();
  virtual void ResetHavokPhysics();
  virtual void ShouldDoCharacterUpdate();
  virtual void GetAnimationCanBeInterpolated();
  virtual void GetResponseString();
  virtual void ModifyMovementData();
  virtual void UpdateCombatControllerSettings();
  virtual void UpdateFadeSettings();
  virtual void ComputeMotionFeedbackSpeedAndDirection();
  virtual void UpdateFeedbackGraphSpeedAndDirection();
  virtual void UpdateActor3DPosition();
  virtual void PrecacheData();
  virtual void WornArmorChanged();
  virtual void ProcessTracking();
  virtual void CreateActorMover();
  virtual void DestroyActorMover();
  virtual void ShouldRespondToActorCollision();
  virtual void CheckClampDamageModifier();
  virtual void ValidateNewPath();
  virtual void InitiateSpectator();
  virtual void GetViolentCrimeGoldValue();
  virtual void GetNonViolentCrimeGoldValue();
  virtual void SetPrisonFaction(TESFaction *apFaction);
  char pad08[0x18];
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char pad30[0xe0 - 0x30];
  void PayGoldToContainer(TESObjectREFR *apRef, int aiAmount) throw();
};

template <class Interface>
class BSPointerHandleSmartPointer
    : public NiPointer<typename Interface::ObjectType> {
public:
  BSPointerHandleSmartPointer(const typename Interface::HandleType aHandle) throw() {
    Interface::GetSmartPointer(aHandle, *this);
  }
};

class AIProcess {
public:
  void SetArrested(bool abFlag) throw();
};

enum INTERACTION_EXIT { INTERACTION_EXIT_2 = 2 };
class Actor : public TESObjectREFR {
public:
  char padE0[0x300 - 0xe0];
  AIProcess *currentProcess;
  void SetCommandState(bool abFlag, bool abWorkShopCommandMode) throw();
  void StopSneaking() throw();
  void StopInteractingQuick(bool abInstant, bool abMoveActor,
                            bool abUpdate3d) throw();
  bool IsOnMount() const throw();
  bool Dismount(INTERACTION_EXIT aeExitType) throw();
};

class BGSPayFine {
public:
  BGSPayFine(TESObjectREFR *apActor, TESObjectREFR *apTarget,
             TESForm *apFaction, unsigned auiAmount) throw();
  unsigned data[6];
};
class BGSStoryEventManager;
extern BGSStoryEventManager &BSTSingletonImplicit_BGSStoryEventManager_QInstance() throw();
extern unsigned BGSStoryEventManager_AddEvent(BGSStoryEventManager *self, unsigned auiIndex,
                              void const *apEvent) throw();
extern unsigned BGSPayFine_uiIndex;

namespace FinePaid {
struct Event {
  unsigned uiAmount;
};
}
extern BSTEventSource<FinePaid::Event> &FinePaid_QEventSource() throw();
extern void BSTEventSource_FinePaid_Event_Notify(BSTEventSource<FinePaid::Event> *self,
                          FinePaid::Event const &arEvent) throw();

class ProcessLists {
public:
  void StopCombatandAlarmonActor(Actor *apActor, bool bNotAlarm) throw();
};
extern ProcessLists *BSTSingletonSDMBase_pinstanceS_ProcessLists;

struct PrisonGuardOwner {
  char pad00[0x14];
  RefHandle hRef;
};
extern PrisonGuardOwner *BSTSingletonSDMBase_pinstanceS_MenuTopicManager;

class Crime;
class PlayerCharacter : public Actor {
public:
  char pad308[0xa28 - 0x308];
  TESFaction *pCurrentPrisonFaction;
  char padA30[0xb1c - 0xa30];
  ActorHandle hActorDoingPlayerCommand;
  char padB20[0xcf8 - 0xb20];
  Crime* pArrestTarget;
  char padD00[0xdff - 0xd00];
  unsigned char ucFlagsDFF;
  unsigned char ucFlagsE00;
  void ClearPrison() throw();
  Actor *GetActorDoingPlayerCommand() {
    NiPointer<Actor> spactor;
    ActorManager::GetSmartPointer(hActorDoingPlayerCommand, spactor);
    return spactor;
  }
  virtual void PayFine(TESFaction *apFaction, bool abMovetoMarker,
                       bool abRemoveStolenItems);
};

// src: PC_PDB_2019 0x140eb5550
void PlayerCharacter::PayFine(TESFaction *apFaction, bool abMovetoMarker,
                              bool abRemoveStolenItems) {
  if (!apFaction)
    return;
  if (Actor *pactor = GetActorDoingPlayerCommand())
    pactor->SetCommandState(false, false);
  ucFlagsDFF &= ~4;
  pArrestTarget = 0;
  currentProcess->SetArrested(false);
  unsigned uiFine = GetCrimeGoldValue(apFaction);
  BGSPayFine payfineevent(this, BSPointerHandleSmartPointer<RefManager>(BSTSingletonSDMBase_pinstanceS_MenuTopicManager->hRef), (TESForm *)apFaction, uiFine);
  BGSStoryEventManager_AddEvent(&BSTSingletonImplicit_BGSStoryEventManager_QInstance(), BGSPayFine_uiIndex, &payfineevent);
  FinePaid::Event event = {uiFine};
  BSTEventSource_FinePaid_Event_Notify(&FinePaid_QEventSource(), event);
  PayGoldToContainer(0, GetCrimeGoldValue(apFaction));
  pCurrentPrisonFaction = apFaction;
  StopSneaking();
  SetPrisonFaction(pCurrentPrisonFaction);
  if (abMovetoMarker) {
    StopInteractingQuick(true, true, true);
    if (IsOnMount())
      Dismount(INTERACTION_EXIT_2);
    ucFlagsE00 |= 2;
  } else {
    ClearPrison();
  }
  BSTSingletonSDMBase_pinstanceS_ProcessLists->StopCombatandAlarmonActor(this, false);
}
}   // namespace ns_PlayerCharacter_PayFine

// @f4 0x140eb5740  game/ai/PlayerCharacter.cpp:14508
namespace ns_PlayerCharacter_SetEscaping {
typedef uint64_t vfunc_t(...);

class AIProcess;
class Actor;
class BGSStoryEventManager;
class PlayerCharacter;
class ProcessLists;
class TESFaction;
int BSsprintf(char *, unsigned __int64, char const *, ...);
namespace SendHUDMessage { void ShowHUDMessage(char const *, char const *, bool, bool); }
class AIProcess {
public:
    void SetEndAlarm(bool);
};
class Actor {
public:
    Actor * IsInCombatWithGuard();
};
class BGSStoryEventManager {
    friend class PlayerCharacter;
protected:
    unsigned int AddEvent(unsigned int, void const *);
};
class PlayerCharacter {
public:
    void SetEscaping(bool abFlag, bool abEscaped);
};
class ProcessLists {
public:
    void MoveActorsToJailMarker(TESObjectREFR *, TESObjectREFR *, bool);
};
class TESFaction {
public:
    void SetPCAnEnemy(bool, bool);
    void SetUpResistArrestTimeStamp();
};

extern uint8_t * sAddCrimeGold_uValue_str;
extern uint32_t BGSEscapeJailEvent_uiIndex;
extern uint8_t * BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern uint8_t * pPlayer_2;

uint8_t * BSTSingletonImplicit_BGSStoryEventManager_QInstance();

uint8_t BGSEscapeJailEvent_ctor(uint8_t *, uint8_t *, uint8_t *);

uint64_t JailEscape_QEventSource();
void BSTEventSource_JailEscape_Event_Notify(uint8_t *, uint8_t *);

// src: PC_PDB_2019 0x140eb5740
void PlayerCharacter::SetEscaping(bool abFlag, bool abEscaped)
{
    uint8_t *self = (uint8_t *)this;
    uint16_t v1;
    int64_t v2;
    uint8_t *v3;
    uint8_t *v4;
    uint64_t v5;
    uint8_t *this_00;
    uint8_t *v6;
    uint8_t *this_01;
    uint8_t home_8[8];
    uint8_t escapeJailevent[16];
    char strTemp [272];

    v2 = *(int64_t *)(self + 0xa28);
    if ((v2 != 0) && (*(uint16_t *)(v2 + 0xa0) > 0)) {
        if (abEscaped) {
            v3 = *(uint8_t **)(v2 + 0x60);
            ((AIProcess *)(*(uint8_t **)(pPlayer_2 + 0x300)))->SetEndAlarm(false);
            (**(vfunc_t **)(*(int64_t *)self + 0x6b8)) (self,*(int64_t *)(self + 0xa28),0, *(uint16_t *)(*(int64_t *)(self + 0xa28) + 0xa0));
            v4 = sAddCrimeGold_uValue_str;
            v2 = *(int64_t *)(self + 0xa28);
            v1 = *(uint16_t *)(v2 + 0xa0);
            v5 = (*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)(v2 + 0x20) + 0x40)))(v2 + 0x20);
            BSsprintf(strTemp, 0x104, (char const *)("%u %s %s"), (uint64_t)v1, v4, v5);
            BGSEscapeJailEvent_ctor(escapeJailevent,*(uint8_t **)(self + 0xcc8),*(uint8_t **)(self + 0xa28));
            this_00 = BSTSingletonImplicit_BGSStoryEventManager_QInstance();
            ((BGSStoryEventManager *)(this_00))->AddEvent(BGSEscapeJailEvent_uiIndex, (void const *)(escapeJailevent));
            v6 = ((uint8_t *)(((Actor *)(pPlayer_2))->IsInCombatWithGuard()));
            if ((v6 != (uint8_t *)0x0) && (*(uint8_t **)(self + 0xa28) != (uint8_t *)0x0)) {
                ((TESFaction *)(*(uint8_t **)(self + 0xa28)))->SetUpResistArrestTimeStamp();
                ((TESFaction *)(*(uint8_t **)(self + 0xa28)))->SetPCAnEnemy(true, true);
            }
            SendHUDMessage::ShowHUDMessage((char const *)(strTemp), (char const *)((char *)0x0), true, true);
            *(uint64_t *)(self + 0xa28) = 0;
            *(uint32_t *)(self + 0xa30) = 0;
            this_01 = (uint8_t *)JailEscape_QEventSource();
            BSTEventSource_JailEscape_Event_Notify(this_01,home_8);
            ((ProcessLists *)(BSTSingletonSDMBase_pinstanceS_ProcessLists))->MoveActorsToJailMarker((TESObjectREFR *)((uint8_t *)0x0), (TESObjectREFR *)(v3), false);
        }
        self[0xdfc] = (uint8_t)((uint8_t)self[0xdfc] & 0x7f);
        self[0xdfc] = (uint8_t)((uint8_t)self[0xdfc] | abFlag << 7);
        return;
    }
    self[0xdfc] = (uint8_t)((uint8_t)self[0xdfc] & 0x7f);
    return;
}
}   // namespace ns_PlayerCharacter_SetEscaping

// @f4 0x140eb5900  game/ai/PlayerCharacter.cpp:13343
namespace ns_PlayerCharacter_GoToOutsidePrisonMarker {
struct BSHandleRefObject {
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
  void DecRefCount() {
    if (((unsigned)_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
      DeleteThis();
  }
  volatile long uiRefCount;
};

template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  ~NiPointer() throw() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(0) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs)
      : iBits(aRhs.iBits) {}
  unsigned iBits;
};


struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  typedef T ObjectType;
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > HandleType;
  static bool GetSmartPointer(const HandleType &aHandle,
                              NiPointer<T> &spSmartPointerOut) throw();
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const HandleType &aHandle, NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        ((unsigned)spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}

template <class Interface>
class BSPointerHandleSmartPointer
    : public NiPointer<typename Interface::ObjectType> {
public:
  BSPointerHandleSmartPointer(typename Interface::HandleType aHandle) throw() {
    Interface::GetSmartPointer(aHandle, *this);
  }
};

class TESObjectCELL;
class TESFaction;
class Actor;
class TESWorldSpace;
class ProcessLists;
class TES;
class TESForm {
public:
  virtual ~TESForm();
  virtual void GetFormComponentType();
  virtual void InitializeDataComponent();
  virtual void ClearDataComponent();
  virtual void InitComponent();
  virtual void Virtual005();
  virtual void Virtual006();
  virtual void InitializeData();
  virtual void ClearData();
  virtual void Load();
  virtual void LoadPartial();
  virtual void LoadEdit();
  virtual void CreateDuplicateForm();
  virtual void AddChange();
  virtual void RemoveChange();
  virtual void FindInFileFast();
  virtual void CheckSaveGame();
  virtual void SaveGame();
  virtual void LoadGame();
  virtual void InitLoadGame();
  virtual void FinishLoadGame();
  virtual void Revert();
  virtual void InitItemImpl();
  virtual void GetRevertFile();
  virtual void GetDescriptionOwnerFile();
  virtual void GetSavedFormType();
  virtual void GetFormDetailedString();
  virtual void GetKnown();
  virtual void GetRandomAnim();
  virtual void GetPlayable();
  virtual void IsHeadingMarker();
  virtual void IsHeadtrackMarker();
  virtual void GetDangerous();
  virtual void QHasCurrents();
  virtual void GetObstacle();
  virtual void QIsLODLandObject();
  virtual void GetOnLocalMap();
  virtual void GetMustUpdate();
  virtual void SetOnLocalMap();
  virtual void GetIgnoredBySandbox();
  virtual void SetDelete();
  virtual void SetAltered();
  virtual void SaveObjectBound();
  virtual void LoadObjectBound();
  virtual void SavePreviewTransform();
  virtual void LoadPreviewTransform();
  virtual void IsBoundObject();
  virtual void IsObject();
  virtual void IsMagicItem();
  virtual void IsWater();
  virtual void Virtual050();
  virtual void Virtual051();
  virtual void GetRefCount();
  virtual void GetTextForParsedSubTag();
  virtual void Copy();
  virtual void BelongsInGroup();
  virtual void CreateGroupData();
  virtual void GetFormEditorIDLength();
  virtual void GetFormEditorID();
  virtual void SetFormEditorID();
  virtual void IsParentForm();
  virtual void IsParentFormTree();
  virtual void IsFormTypeChild();
  virtual void LoopingActivate();
  virtual void Activate();
  virtual void SetFormID();
  virtual void GetObjectTypeName();
  virtual void QAvailableInGame();
  virtual void GetObjectTemplate();
  virtual void GetPreviewTransform();
  virtual void GetSoundTagComponent();
  virtual void GetFilledSlots();
  virtual void GetFilledSlotsImpl();
  virtual void GetDesirability();
  virtual void Predestroy();
  virtual void PreModelLoaderQueueing();
  virtual void Virtual076();
  virtual void Virtual077();
  virtual void IsTalking();
  virtual void ForceEditorLocation();
  virtual void Update3DPosition();
  virtual void UpdateSoundCallBack();
  virtual void SetDialoguewithPlayer();
  virtual void AddDynamicIdleCRC();
  virtual void GetPreviousDynamicIdleCRCS();
  virtual void GetFullLODRef();
  virtual void SetFullLODRef();
  virtual void GetSequencer();
  virtual void QCanUpdateSync();
  virtual void GetAllowPromoteToPersistent();
  virtual void DoesFloat();
  virtual void CheckForCurrentAliasPackage();
  virtual void GetCurrentScene();
  virtual void SetCurrentScene();
  virtual void UpdateInDialogue();
  virtual void GetExclusiveBranch();
  virtual void SetExclusiveBranch();
  virtual void StopCurrentDialogue();
  virtual void FadeCurrentDialogue();
  virtual void PauseCurrentDialogue();
  virtual void ResumeCurrentDialogue();
  virtual void SetActorCause();
  virtual void GetActorCause();
  virtual void GetActorWidthOrRefDiameter();
  virtual void GetActorHeightOrRefBound();
  virtual void GetStartingAngle();
  virtual void GetStartingLocation();
  virtual void SetStartingPosition();
  virtual void UpdateRefLight();
  virtual void RemoveItem();
  virtual void AddWornOutfitImpl();
  virtual void AddWornItem();
  virtual void Virtual112();
  virtual void Virtual113();
  virtual void SetEquipStateLocked();
  virtual void SendContainerChangedEvent();
  virtual void UnequipArmorFromSlot();
  virtual void RemoveAllObjectsWorn();
  virtual void PostRemoveWornObject();
  virtual void Set3DUpdateFlag();
  virtual void ClearAll3DUpdateFlags();
  virtual void AdjustItemWeight();
  virtual void AddObjecttoContainer();
  virtual void GetLookingAtLocation();
  virtual void GetMagicCaster();
  virtual void GetMagicTarget();
  virtual void IsChild();
  virtual void GetTemplateActorBase();
  virtual void SetTemplateActorBase();
  virtual void GetFaceNodeSkinned();
  virtual void GetFaceNode();
  virtual void ClampToGround();
  virtual void DetachHavok();
  virtual void InitHavok();
  virtual void Load3D();
  virtual void Release3DRelatedData();
  virtual void Set3D();
  virtual void ShouldBackgroundClone();
  virtual void IsReadyForAttach();
  virtual void Virtual139();
  virtual void Virtual140();
  virtual void GetFullyLoaded3D();
  virtual void Is3rdPersonVisible();
  virtual void PopulateGraphProjectsToLoad();
  virtual void GetTESModel();
  virtual void GetVisualsRace();
  virtual void GetPhysicsTransform();
  virtual void GetBoundMin();
  virtual void GetBoundMax();
  virtual void GetBehaviorRootNameOverrides();
  virtual void GetBehaviorRootNameReplacement();
  virtual void GetBehaviorRootData();
  virtual void OnHeadInitialized();
  virtual void InitNonNPCAnimation();
  virtual void CheckAndFixSkinAndBoneOrder();
  virtual void ModifyAnimationUpdateData();
  virtual void ShouldSaveAnimationOnUnloading();
  virtual void ShouldSaveAnimationOnSaving();
  virtual void ShouldPerformRevert();
  virtual void UpdateAnimation();
  virtual void CollectPickNodes();
  virtual void Virtual161();
  virtual void Virtual162();
  virtual void GetCurrentBiped();
  virtual void SetBiped();
  virtual void AttachWeapon();
  virtual void RemoveWeapon();
  virtual void CreateInventoryList();
  virtual void DestroyInventoryList();
  virtual void SetRunsInLow();
  virtual void SetObjectReference();
  virtual void MoveHavok();
  virtual void GetLinearVelocity();
  virtual void ApplyMovementDelta();
  virtual void SetActionComplete();
  virtual void SetMovementComplete();
  virtual void Disable();
  virtual void ResetInventory();
  virtual void GetCurrent3D();
  virtual void Virtual179();
  virtual void Virtual180();
  virtual void Virtual181();
  virtual void Virtual182();
  virtual void OnAddCellPerformQueueReference();
  virtual void DoMoveToHigh();
  virtual void TryMoveToMiddleLow();
  virtual void TryChangeSkyCellActorsProcessLevel();
  virtual void SetDisplayGeometry();
  virtual void TryUpdateActorLastSeenTime();
  virtual void SaveGameTest();
  virtual void GetSaveParentCell();
  virtual void SetParentCell();
  virtual void IsDead();
  virtual void ProcessInWater();
  virtual void ApplyCurrent();
  virtual void GetDecalGroup();
  virtual void InitDefaultWornImpl();
  virtual void HasKeywordHelper();
  virtual void PlayPickUpSound();
  virtual void GetHeading();
  virtual void SetAvoidanceDisabled();
  virtual void DrawWeaponMagicHands();
  virtual void SetPosition();
  virtual void KillDying();
  virtual void Resurrect();
  virtual void PutActorInChairBedQuick();
  virtual void PutActorOnMountQuick();
  virtual void Update();
  virtual void UpdateNoAI();
  virtual void UpdateMotionDrivenState();
  virtual void UpdateCharacterControllerSimulationSettings();
  virtual void PotentiallyFixRagdollState();
  virtual void UpdateNonRenderSafe();
  virtual void ShouldHandleEquipNow();
  virtual void SetCrimeGoldValue();
  virtual void ModCrimeGoldValue();
  virtual void RemoveCrimeGoldValue();
  virtual void GetCrimeGoldValue();
  virtual void GoToPrison();
  virtual void ServePrisonTime();
  virtual void PayFine();
  virtual void GetCurrentEyeLevel();
  virtual void SetInDialoguewithPlayer();
  virtual void GetCannibal();
  virtual void SetCannibal();
  virtual void GetVampireFeed();
  virtual void SetVampireFeed();
  virtual void InitiateVampireFeedPackage();
  virtual void InitiateCannibalPackage();
  virtual void GetEyeHeading();
  virtual void GetEyeAngles();
  virtual void GetEyeVector();
  virtual void SetRefraction();
  virtual void GetAcrobatics();
  virtual void Get3DUpdateFlag();
  virtual void DropObject();
  virtual void PickUpObject();
  virtual void AttachArrow();
  virtual void DetachArrow();
  virtual void ReloadWeapon();
  virtual void UseAmmo();
  virtual void CalculateCachedOwnerIsInCombatantFaction();
  virtual void GetCombatGroup();
  virtual void SetCombatGroup();
  virtual void CheckValidTarget();
  virtual void InitiateDialogue();
  virtual void EndDialogue();
  virtual void SetUpTalkingActivatorActor();
  virtual void InitiateFlee();
  virtual void InitiateGetUpPackage();
  virtual void PutCreatedPackage();
  virtual void UpdateAlpha();
  virtual void SetAlpha();
  virtual void GetAlpha();
  virtual void IsInCombat();
  virtual void UpdateCombat();
  virtual void StopCombat();
  virtual void GetUsesAttackPercents();
  virtual void GetPowerAttackPercent();
  virtual void WeaponSwingCallBack();
  virtual void SetActorStartingPosition();
  virtual void SetLifeState();
  virtual void HasBeenAttacked();
  virtual void SetBeenAttacked();
  virtual void UseSkill();
  virtual void IsAtPoint();
  virtual void IsInFaction();
  virtual void HasPerkEntries();
  virtual void ForEachPerkEntry();
  virtual void ApplyPerksFromBase();
  virtual void StartPowerAttackCoolDown();
  virtual void IsPowerAttackCoolingDown();
  virtual void HandleHealthDamage();
  virtual void QSpeakingDone();
  virtual void SetSpeakingDone();
  virtual void CalculateLOSLocation();
  virtual void CreateMovementController();
  virtual void ShouldPivotToFaceCamera();
  virtual void GetSpeakingAnimArchType();
  virtual void KillImpl();
  virtual void DoReparentWeapon();
  virtual void DrinkPotion();
  virtual void CheckCast();
  virtual void CheckTempModifiers();
  virtual void SetLastRiddenMount();
  virtual void QLastRiddenMount();
  virtual void CalculateCachedOwnerIsUndead();
  virtual void CalculateCachedOwnerIsNPC();
  virtual void SetSneaking();
  virtual void ResetHavokPhysics();
  virtual void ShouldDoCharacterUpdate();
  virtual void GetAnimationCanBeInterpolated();
  virtual void GetResponseString();
  virtual void ModifyMovementData();
  virtual void UpdateCombatControllerSettings();
  virtual void UpdateFadeSettings();
  virtual void ComputeMotionFeedbackSpeedAndDirection();
  virtual void UpdateFeedbackGraphSpeedAndDirection();
  virtual void UpdateActor3DPosition();
  virtual void PrecacheData();
  virtual void WornArmorChanged();
  virtual void ProcessTracking();
  virtual void CreateActorMover();
  virtual void DestroyActorMover();
  virtual void ShouldRespondToActorCollision();
  virtual void CheckClampDamageModifier();
  virtual void ValidateNewPath();
  virtual void InitiateSpectator();
  virtual void GetViolentCrimeGoldValue();
  virtual void GetNonViolentCrimeGoldValue();
  virtual void ClearAllCrimeGold(TESFaction *apFaction);
  char pad08[0x18];
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char pad30[0xe0 - 0x30];
};
class DoorTeleportData {
public:
  const NiPoint3 &GetTeleportPosition() throw();
  const NiPoint3 &GetTeleportRotation() throw();
  TESWorldSpace *GetTeleportWorldSpace() throw();
  TESObjectCELL *GetTeleportCell() throw();
  char pad00[8];
  BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > linkedDoor;
};
extern DoorTeleportData *TESObjectREFR_GetTeleport(const TESObjectREFR *self) throw();  // TESObjectREFR::GetTeleport

class TESFaction {
public:
  char pad00[0x60];
  TESObjectREFR *pInteriorJailMarker;
  void SetPCAnEnemy(bool abVal, bool abClearCrime) throw();
};

class TESObjectCELL {
public:
  char pad00[0x40];
  unsigned short usCellFlags;
  char pad42[2];
  char cCellState;
  bool IsInterior() const { return (usCellFlags & 1) != 0; }
  void SetDetachTime(unsigned aiTime, bool abForce) throw();
  void HandleExpiredReferences() throw();
};
extern unsigned TESObjectCELL_GetDetachTime(TESObjectCELL *self) throw();  // TESObjectCELL::GetDetachTime

class ProcessLists {
public:
  void StopCombatandAlarmonActor(Actor *apActor, bool bNotAlarm) throw();
  void MoveActorsToJailMarker(TESObjectREFR *apDoor, TESObjectREFR *apMarkercheck, bool abSetWaiting) throw();
};
extern ProcessLists *BSTSingletonSDMBase_pinstanceS_ProcessLists;
class TES {
public:
  bool IsCellLoaded(TESObjectCELL *apCell, bool abIgnorebuffered) throw();
};
extern Actor *pPlayer_2;
class AIProcess {
public:
  void SetEndAlarm(bool abFlag) throw();
};

enum INTERACTION_EXIT { INTERACTION_EXIT_2 = 2 };
class Actor : public TESObjectREFR {
public:
  bool IsOnMount() const throw();
  bool Dismount(INTERACTION_EXIT aeExitType) throw();
  bool PlaceMountAtClosestMountMarker(Actor *apMount) throw();
};

class PLAYER_TARGET_LOC {
public:
  TESWorldSpace *world;
  TESObjectCELL *interior;
  DoorTeleportData *transitionTel;
  NiPoint3 location;
  NiPoint3 angle;
  char pad30[0x54 - 0x30];
  bool resetWeather;
  bool allowAutoSave;
  bool preventLoadMenu;
  bool skyTransition;
  bool isValid;
private:
  friend class PlayerCharacter;
  void Reset() throw();
};

typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> RefManager;

class PlayerCharacter : public Actor {
public:
  char padE0[0x300 - 0xe0];
  AIProcess *currentProcess;
  char pad308[0x8e8 - 0x308];
  PLAYER_TARGET_LOC kQueuedTargetLoc;
  char pad948[0xa28 - 0x948];
  TESFaction *pCurrentPrisonFaction;
  unsigned uiPrisonDays;
  char padA34[0xdfc - 0xa34];
  unsigned char ucFlagsDFC;
  char padDFD[3];
  unsigned char ucFlagsE00;
  void GoToOutsidePrisonMarker();
};

// src: PC_PDB_2019 0x140eb5900
void PlayerCharacter::GoToOutsidePrisonMarker() {
  TESFaction *pfaction = pCurrentPrisonFaction;
  if (pfaction) {
    TESObjectREFR *pjailMarker = pfaction->pInteriorJailMarker;
    if (pjailMarker) {
      BSTSingletonSDMBase_pinstanceS_ProcessLists->StopCombatandAlarmonActor(pPlayer_2, false);
      BSTSingletonSDMBase_pinstanceS_ProcessLists->MoveActorsToJailMarker(pjailMarker, pjailMarker, false);
      DoorTeleportData *pteleport = TESObjectREFR_GetTeleport(pjailMarker);
      BSPointerHandleSmartPointer<RefManager> spinsideprison(pteleport->linkedDoor);
      pteleport = TESObjectREFR_GetTeleport(spinsideprison);
      if (pteleport) {
        kQueuedTargetLoc.Reset();
        kQueuedTargetLoc.location = pteleport->GetTeleportPosition();
        kQueuedTargetLoc.angle.z = pteleport->GetTeleportRotation().z;
        kQueuedTargetLoc.angle.x = pteleport->GetTeleportRotation().x;
        kQueuedTargetLoc.resetWeather = true;
        kQueuedTargetLoc.world = pteleport->GetTeleportWorldSpace();
        TESObjectCELL *pcell = pteleport->GetTeleportCell();
        if (pcell && pcell->IsInterior())
          kQueuedTargetLoc.interior = pcell;
        kQueuedTargetLoc.isValid = true;
      }
    }
  }
  if (pCurrentPrisonFaction) {
    pCurrentPrisonFaction->SetPCAnEnemy(false, false);
    uiPrisonDays = 0;
    ClearAllCrimeGold(pCurrentPrisonFaction);
    pCurrentPrisonFaction = 0;
    currentProcess->SetEndAlarm(false);
  }
  ucFlagsE00 &= ~2;
}
}   // namespace ns_PlayerCharacter_GoToOutsidePrisonMarker

// @f4 0x140eb5ac0  game/ai/PlayerCharacter.cpp:13923
namespace ns_PlayerCharacter_CalculateDaysInJail {
extern "C" uint32_t iCrimeDaysInPrisonMod_uValue_str;
extern "C" uint32_t iCrimeMaxNumberofDaysinJail_uValue_str;

struct VTable {
    uint64_t unk_field_1[217];
    uint32_t (*func_6c8)(void*);
};

struct PlayerCharacter {
    VTable* vtable;
};

extern "C" uint32_t PlayerCharacter_CalculateDaysInJail(PlayerCharacter* self)
{
    uint32_t divisor = iCrimeDaysInPrisonMod_uValue_str;
    uint32_t result = self->vtable->func_6c8(self);
    uint32_t limit = iCrimeMaxNumberofDaysinJail_uValue_str;
    uint32_t quotient = result / divisor;
    if ((int32_t)quotient > (int32_t)limit) {
        return limit;
    }
    if ((int32_t)quotient < 1) {
        quotient = 1;
    }
    return quotient;
}
}   // namespace ns_PlayerCharacter_CalculateDaysInJail

// @f4 0x140eb5b10  game/ai/PlayerCharacter.cpp:14106
namespace ns_PlayerCharacter_WeaponSwingCallBack {
class Actor;

struct BSIntrusiveRefCounted
{
    virtual void DeleteThis(int flags);
    long refCount;
};

template <class T>
class BGSObjectInstanceT
{
public:
    T* object;
    BSIntrusiveRefCounted* extra;

    ~BGSObjectInstanceT()
    {
        BSIntrusiveRefCounted* p = extra;
        if (p && _InterlockedDecrement(&p->refCount) == 0)
        {
            p->DeleteThis(1);
        }
    }
};

enum PLAYER_ACTION
{
    kPlayerAction_Swing = 1
};

namespace WeaponAttack
{
    struct Event
    {
        TESObjectWEAP* weapon;
    };
}

template <class T>
class BSTEventSource
{
public:
    void Notify(const T& aEvent);
};

class CombatDialogueManager
{
public:
    bool StartDialogue(Actor* aSpeaker, TESObjectREFR* aTarget, int aArg3, int aArg4, bool aArg5, float aArg6) const;
};

extern CombatDialogueManager* BSTSingletonSDMBase_pinstanceS_CombatDialogueManager;
extern const float real_bf800000;

BSTEventSource<WeaponAttack::Event>* WeaponAttack_QEventSource();

template <int N>
struct VSlotTag {};

template <int N>
struct ActorVTablePad : ActorVTablePad<N - 1>
{
    virtual void pad_vfunc(VSlotTag<N>) = 0;
};

template <>
struct ActorVTablePad<0>
{
    virtual void pad_vfunc(VSlotTag<0>) = 0;
};

class Actor : public ActorVTablePad<253>
{
public:
    virtual bool IsInCombat();
    virtual void pad_255();
    virtual void pad_256();
    virtual void pad_257();
    virtual void pad_258();
    virtual void WeaponSwingCallBack(BGSEquipIndex aEquipIndex);

    BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(BGSEquipIndex aEquipIndex) const;
    bool IsPowerAttacking() const;
};

class PlayerCharacter : public Actor
{
public:
    virtual void WeaponSwingCallBack(BGSEquipIndex aEquipIndex);
    void AddPlayerAction(PLAYER_ACTION aAction, TESObjectREFR* aRef);
};

// src: PC_PDB_2019 0x140eb5b10
void PlayerCharacter::WeaponSwingCallBack(BGSEquipIndex aEquipIndex)
{
    Actor::WeaponSwingCallBack(aEquipIndex);
    TESObjectWEAP* weap = GetCurrentWeapon(aEquipIndex).object;
    if (weap)
    {
        if (!IsInCombat())
        {
            AddPlayerAction(kPlayerAction_Swing, 0);
        }
        CombatDialogueManager* mgr = BSTSingletonSDMBase_pinstanceS_CombatDialogueManager;
        int arg4 = IsPowerAttacking() ? 26 : 25;
        mgr->StartDialogue(this, 0, 3, arg4, false, real_bf800000);
        WeaponAttack::Event ev;
        ev.weapon = weap;
        WeaponAttack_QEventSource()->Notify(ev);
    }
}
}   // namespace ns_PlayerCharacter_WeaponSwingCallBack

// @f4 0x140eb5c00  game/ai/PlayerCharacter.cpp:14122
bool ActorState_SetWeaponState();
void SendHUDMessage_OnPlayerSetWeaponState();

bool PlayerCharacter_SetWeaponState()
{
    bool result = ActorState_SetWeaponState();
    SendHUDMessage_OnPlayerSetWeaponState();
    return result;
}

// @f4 0x140eb5c30  game/ai/PlayerCharacter.cpp:10265
namespace ns_PlayerCharacter_GetLookingAtLocation {
// PlayerCharacter, virtual function slot 123 (src: RTTI). Only the part this
// function reads is modelled here.
struct NiPoint3
{
    float x;
    float y;
    float z;
};

class PlayerCharacter
{
public:
    virtual void engineSlot0() = 0;
    virtual void engineSlot1() = 0;
    virtual void engineSlot2() = 0;
    virtual void engineSlot3() = 0;
    virtual void engineSlot4() = 0;
    virtual void engineSlot5() = 0;
    virtual void engineSlot6() = 0;
    virtual void engineSlot7() = 0;
    virtual void engineSlot8() = 0;
    virtual void engineSlot9() = 0;
    virtual void engineSlot10() = 0;
    virtual void engineSlot11() = 0;
    virtual void engineSlot12() = 0;
    virtual void engineSlot13() = 0;
    virtual void engineSlot14() = 0;
    virtual void engineSlot15() = 0;
    virtual void engineSlot16() = 0;
    virtual void engineSlot17() = 0;
    virtual void engineSlot18() = 0;
    virtual void engineSlot19() = 0;
    virtual void engineSlot20() = 0;
    virtual void engineSlot21() = 0;
    virtual void engineSlot22() = 0;
    virtual void engineSlot23() = 0;
    virtual void engineSlot24() = 0;
    virtual void engineSlot25() = 0;
    virtual void engineSlot26() = 0;
    virtual void engineSlot27() = 0;
    virtual void engineSlot28() = 0;
    virtual void engineSlot29() = 0;
    virtual void engineSlot30() = 0;
    virtual void engineSlot31() = 0;
    virtual void engineSlot32() = 0;
    virtual void engineSlot33() = 0;
    virtual void engineSlot34() = 0;
    virtual void engineSlot35() = 0;
    virtual void engineSlot36() = 0;
    virtual void engineSlot37() = 0;
    virtual void engineSlot38() = 0;
    virtual void engineSlot39() = 0;
    virtual void engineSlot40() = 0;
    virtual void engineSlot41() = 0;
    virtual void engineSlot42() = 0;
    virtual void engineSlot43() = 0;
    virtual void engineSlot44() = 0;
    virtual void engineSlot45() = 0;
    virtual void engineSlot46() = 0;
    virtual void engineSlot47() = 0;
    virtual void engineSlot48() = 0;
    virtual void engineSlot49() = 0;
    virtual void engineSlot50() = 0;
    virtual void engineSlot51() = 0;
    virtual void engineSlot52() = 0;
    virtual void engineSlot53() = 0;
    virtual void engineSlot54() = 0;
    virtual void engineSlot55() = 0;
    virtual void engineSlot56() = 0;
    virtual void engineSlot57() = 0;
    virtual void engineSlot58() = 0;
    virtual void engineSlot59() = 0;
    virtual void engineSlot60() = 0;
    virtual void engineSlot61() = 0;
    virtual void engineSlot62() = 0;
    virtual void engineSlot63() = 0;
    virtual void engineSlot64() = 0;
    virtual void engineSlot65() = 0;
    virtual void engineSlot66() = 0;
    virtual void engineSlot67() = 0;
    virtual void engineSlot68() = 0;
    virtual void engineSlot69() = 0;
    virtual void engineSlot70() = 0;
    virtual void engineSlot71() = 0;
    virtual void engineSlot72() = 0;
    virtual void engineSlot73() = 0;
    virtual void engineSlot74() = 0;
    virtual void engineSlot75() = 0;
    virtual void engineSlot76() = 0;
    virtual void engineSlot77() = 0;
    virtual void engineSlot78() = 0;
    virtual void engineSlot79() = 0;
    virtual void engineSlot80() = 0;
    virtual void engineSlot81() = 0;
    virtual void engineSlot82() = 0;
    virtual void engineSlot83() = 0;
    virtual void engineSlot84() = 0;
    virtual void engineSlot85() = 0;
    virtual void engineSlot86() = 0;
    virtual void engineSlot87() = 0;
    virtual void engineSlot88() = 0;
    virtual void engineSlot89() = 0;
    virtual void engineSlot90() = 0;
    virtual void engineSlot91() = 0;
    virtual void engineSlot92() = 0;
    virtual void engineSlot93() = 0;
    virtual void engineSlot94() = 0;
    virtual void engineSlot95() = 0;
    virtual void engineSlot96() = 0;
    virtual void engineSlot97() = 0;
    virtual void engineSlot98() = 0;
    virtual void engineSlot99() = 0;
    virtual void engineSlot100() = 0;
    virtual void engineSlot101() = 0;
    virtual void engineSlot102() = 0;
    virtual void engineSlot103() = 0;
    virtual void engineSlot104() = 0;
    virtual void engineSlot105() = 0;
    virtual void engineSlot106() = 0;
    virtual void engineSlot107() = 0;
    virtual void engineSlot108() = 0;
    virtual void engineSlot109() = 0;
    virtual void engineSlot110() = 0;
    virtual void engineSlot111() = 0;
    virtual void engineSlot112() = 0;
    virtual void engineSlot113() = 0;
    virtual void engineSlot114() = 0;
    virtual void engineSlot115() = 0;
    virtual void engineSlot116() = 0;
    virtual void engineSlot117() = 0;
    virtual void engineSlot118() = 0;
    virtual void engineSlot119() = 0;
    virtual void engineSlot120() = 0;
    virtual void engineSlot121() = 0;
    virtual void engineSlot122() = 0;
    virtual void engineSlot123() = 0;
    virtual void engineSlot124() = 0;
    virtual void engineSlot125() = 0;
    virtual void engineSlot126() = 0;
    virtual void engineSlot127() = 0;
    virtual void engineSlot128() = 0;
    virtual void engineSlot129() = 0;
    virtual void engineSlot130() = 0;
    virtual void engineSlot131() = 0;
    virtual void engineSlot132() = 0;
    virtual void engineSlot133() = 0;
    virtual void engineSlot134() = 0;
    virtual void engineSlot135() = 0;
    virtual void engineSlot136() = 0;
    virtual void engineSlot137() = 0;
    virtual void engineSlot138() = 0;
    virtual void engineSlot139() = 0;
    virtual void engineSlot140() = 0;
    virtual void engineSlot141() = 0;
    // Query that decides whether the fallback offset is used.
    virtual bool useFallbackOffset() = 0;

    NiPoint3* ComputeAttachmentOffset(NiPoint3* aResult);
};

extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
extern float fFirstPersonLookAtVertOffset_uValue_str;
extern void* BSTSingletonSDMBase_pinstanceS_PlayerCamera;

extern bool PlayerCamera_GetCameraPosition(void* aManager, NiPoint3* aOut, bool aFlag);
extern NiPoint3* Actor_GetLookingAtLocation(void* aSelf, NiPoint3* aBuf);

// src: reasoned - PlayerCharacter virtual slot 123; fills a 3-float offset with
// defaults, then resolves it through the character or a manager.
NiPoint3* PlayerCharacter::ComputeAttachmentOffset(NiPoint3* aResult)
{
    aResult->x = NiPoint3_ZERO;
    aResult->y = NiPoint3_ZERO_y;
    aResult->z = NiPoint3_ZERO_z;

    if (!useFallbackOffset())
    {
        if (PlayerCamera_GetCameraPosition(BSTSingletonSDMBase_pinstanceS_PlayerCamera, aResult, true))
        {
            aResult->z += fFirstPersonLookAtVertOffset_uValue_str;
            return aResult;
        }
    }

    NiPoint3 buffered;
    NiPoint3* source = Actor_GetLookingAtLocation(this, &buffered);
    *aResult = *source;
    return aResult;
}
}   // namespace ns_PlayerCharacter_GetLookingAtLocation

// @f4 0x140eb5ce0  game/ai/PlayerCharacter.cpp:13932
namespace ns_PlayerCharacter_GetActorDoingPlayerCommand {
extern "C" void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(void* self, void** out);

struct RefCounted {
    void** vtable;
    volatile long refCount;
    uint32_t unk0c;
};

extern "C" void* PlayerCharacter_GetActorDoingPlayerCommand(uint8_t* self)
{
    void* result = nullptr;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(self + 0xb1c, &result);
    if (result != nullptr) {
        RefCounted* obj = reinterpret_cast<RefCounted*>(
            reinterpret_cast<uint8_t*>(result) + 0x20);
        long prev = _InterlockedExchangeAdd(&obj->refCount, -1);
        if ((prev - 1) & 0x3ff) {
        } else {
            void (*dtor)(void*) = reinterpret_cast<void (*)(void*)>(obj->vtable[1]);
            dtor(obj);
        }
    }
    return result;
}
}   // namespace ns_PlayerCharacter_GetActorDoingPlayerCommand

// @f4 0x140eb5d40  game/ai/PlayerCharacter.cpp:13938
namespace ns_PlayerCharacter_GetActorDoingPlayerCommand_2 {
extern "C" void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(void* self, void** out);

struct RefCounted {
    void** vtable;
    volatile long refCount;
    uint32_t unk0c;
};

extern "C" void* PlayerCharacter_GetActorDoingPlayerCommand_2(uint8_t* self)
{
    void* result = nullptr;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(self + 0xb1c, &result);
    if (result != nullptr) {
        RefCounted* obj = reinterpret_cast<RefCounted*>(
            reinterpret_cast<uint8_t*>(result) + 0x20);
        long prev = _InterlockedExchangeAdd(&obj->refCount, -1);
        if ((prev - 1) & 0x3ff) {
        } else {
            void (*dtor)(void*) = reinterpret_cast<void (*)(void*)>(obj->vtable[1]);
            dtor(obj);
        }
    }
    return result;
}
}   // namespace ns_PlayerCharacter_GetActorDoingPlayerCommand_2

// @f4 0x140eb5da0  game/ai/PlayerCharacter.cpp:13946
namespace ns_PlayerCharacter_SetActorDoingPlayerCommand {
// Replaces the reference the player is focused on: the previous one (looked up through its handle) is
// told it lost focus, the new one is told it gained focus and its handle stored, and listeners are
// notified of the change.

struct NiRefObject
{
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long m_uiRefCount;

    void Release()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct Actor;
struct AIProcess;
struct LinkedHandle
{
    uint32_t value;
    LinkedHandle();
};

struct ObjectReferenceVtbl
{
    void* slots000[0xfe];
    bool (*IsFocusable)(Actor* self);     // 7f0
    void* slot7f8;
    void (*OnFocusGained)(Actor* self);   // 800
};

struct Actor
{
    ObjectReferenceVtbl* vtbl;
    uint8_t unk08[0x18];
    NiRefObject handleRef;   // 20
    uint8_t unk30[0x2d0];
    AIProcess* pCurrentProcess;       // 300

    LinkedHandle TESObjectREFR_GetHandle();
};

class TESPackage;
struct AIProcess
{
    uint8_t unk00[0x20];
    TESPackage* CurrentPackage_pPackage;           // 20

    void AIProcess_CalculateIgnoreCombatState(Actor* reference, void* data);
};

struct LinkedObject;
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const LinkedHandle& handle, LinkedObject** object);

struct LinkedObject
{
    uint8_t unk00[0x20];
    NiRefObject handleRef;   // 20
};

// Owning pointer to the object a reference is linked to, looked up from the link handle.
struct LinkedPointer
{
    LinkedObject* object;

    explicit LinkedPointer(const LinkedHandle& handle) : object(0) { BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(handle, &object); }
    void Release()
    {
        if (object)
            object->handleRef.Release();
    }
};

struct FocusEvent
{
    bool focusChanged;
    bool notify;
};

struct EventSourceHolder
{
    uint8_t unk00[0x10];
    uint8_t source[0x10];        // 10
};

struct EventManager
{
    uint8_t unk00[0x10];
    uint8_t registry[0x10];      // 10
};

extern uint32_t BSUntypedPointerHandle_21_5_hNull;          // the invalid reference handle
extern EventSourceHolder* BSTSingletonSDMBase_pinstanceS_EventSource_PickRefStateChangedEvent;
extern uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_PickRefStateChangedEvent;
extern EventManager* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;

bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(const uint32_t* handle, Actor** reference);
void BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(uint32_t* handle, Actor* reference);
void TESObjectREFR_Events_SendCommandModeExit(LinkedObject** object);
void TESObjectREFR_Events_SendCommandModeEnter(LinkedObject** object);
void Actor_EvaluatePackage(Actor* reference, bool update, int32_t mode);
void Actor_DropDogItems(Actor* reference);
EventSourceHolder* BSTGlobalEvent_EventSource_PickRefStateChangedEvent_ctor(uint8_t* storage, uint8_t* registry);
void BSTEventSource_PickRefStateChangedEvent_Notify(uint8_t* source, FocusEvent* event);

struct PlayerCharacter
{
    uint8_t unk000[0xb1c];
    uint32_t hActorDoingPlayerCommand;              // b1c
    uint8_t unkb20[0x208];
    Actor* pCommandTarget;   // d28

    void PlayerCharacter_ClearCommandType();
    void PlayerCharacter_SetActorDoingPlayerCommand(Actor* reference);
};

void PlayerCharacter::PlayerCharacter_SetActorDoingPlayerCommand(Actor* reference)
{
    Actor* lookedUp = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(&hActorDoingPlayerCommand, &lookedUp);
    if (lookedUp)
        lookedUp->handleRef.Release();
    Actor* previous = lookedUp;

    if (reference != previous)
    {
        if (previous)
        {
            LinkedPointer linked(previous->TESObjectREFR_GetHandle());
            TESObjectREFR_Events_SendCommandModeExit(&linked.object);
            if (previous->pCurrentProcess && previous->vtbl->IsFocusable(previous))
            {
                Actor_EvaluatePackage(previous, true, 0);
                previous->pCurrentProcess->AIProcess_CalculateIgnoreCombatState(previous, previous->pCurrentProcess->CurrentPackage_pPackage);
            }
            linked.Release();
        }
        if (reference)
        {
            reference->vtbl->OnFocusGained(reference);
            Actor_DropDogItems(reference);
            reference->pCurrentProcess->AIProcess_CalculateIgnoreCombatState(reference, reference->pCurrentProcess->CurrentPackage_pPackage);
            uint32_t handle;
            if (!(reference->handleRef.m_uiRefCount & 0x3ff))
                handle = BSUntypedPointerHandle_21_5_hNull;
            else
                BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(&handle, reference);
            hActorDoingPlayerCommand = handle;
            LinkedPointer linked(reference->TESObjectREFR_GetHandle());
            TESObjectREFR_Events_SendCommandModeEnter(&linked.object);
            linked.Release();
        }
        else
        {
            pCommandTarget = 0;
            hActorDoingPlayerCommand = BSUntypedPointerHandle_21_5_hNull;
            PlayerCharacter_ClearCommandType();
        }
    }

    FocusEvent event = { true, true };
    if (!BSTSingletonSDMBase_pinstanceS_EventSource_PickRefStateChangedEvent)
        BSTSingletonSDMBase_pinstanceS_EventSource_PickRefStateChangedEvent = BSTGlobalEvent_EventSource_PickRefStateChangedEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_PickRefStateChangedEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->registry);
    BSTEventSource_PickRefStateChangedEvent_Notify(BSTSingletonSDMBase_pinstanceS_EventSource_PickRefStateChangedEvent->source, &event);
}
}   // namespace ns_PlayerCharacter_SetActorDoingPlayerCommand

// @f4 0x140eb5fc0  game/ai/PlayerCharacter.cpp:17304
namespace ns_PlayerCharacter_SetCurrentCommandTarget {
extern "C" void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(void* self, void** out);
extern "C" uint32_t PlayerCharacter_EvaluateForCommandType(void* self, void* a, void* b);

class TESObjectREFR;
struct PlayerCharacter {
    uint8_t unk00[0xb1c];
    uint8_t unk_b1c[0x20c];
    void* pCommandTarget;
    uint8_t unk_d30[8];
    uint32_t eCurrentCommand;
};

extern "C" void PlayerCharacter_SetCurrentCommandTarget(PlayerCharacter* self, TESObjectREFR* apTarget)
{
    self->pCommandTarget = apTarget;
    if (apTarget != nullptr) {
        void* result = nullptr;
        BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(&self->unk_b1c, &result);
        void* ptr = result;
        if (ptr != nullptr) {
            RefCounted* rc = reinterpret_cast<RefCounted*>(reinterpret_cast<uint8_t*>(ptr) + 0x20);
            long old = _InterlockedExchangeAdd(&rc->refCount, -1);
            long val = old - 1;
            if ((val & 0x3ff) == 0) {
                void** vtbl = *reinterpret_cast<void***>(rc);
                reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
            }
            ptr = result;
        }
        self->eCurrentCommand = PlayerCharacter_EvaluateForCommandType(self, ptr, apTarget);
    }
}
}   // namespace ns_PlayerCharacter_SetCurrentCommandTarget

// @f4 0x140eb7140  game/ai/PlayerCharacter.cpp:13988
namespace ns_PlayerCharacter_ObjectCloseEnoughToPickUp {
// src: PC_PDB_2019 0x140eb7140

enum
{
    kFormType_ACHR = 0x41
};

// A 16-byte aligned point, the way the engine stores world positions.
struct __declspec(align(16)) NiPoint3A
{
    float x, y, z, w;
};

struct TESObjectREFR
{
    uint8_t pad_formType[0x1a];
    uint8_t formType;                   // 0x1a
    uint8_t pad_position[0xd0 - 0x1b];
    NiPoint3A position;                 // 0xd0
};

// The value of an empty actor handle.
extern uint32_t BSUntypedPointerHandle_21_5_hNull;
// The smallest reach used when picking an object up.
extern float fActivatePickLength_G_uValue_str;

struct PlayerCharacter
{
    uint8_t pad_position[0xd0];
    NiPoint3A position;                 // 0xd0
    uint8_t pad_command[0xb1c - 0xe0];
    uint32_t hActorDoingPlayerCommand;  // 0xb1c
    uint8_t pad_type[0xb28 - 0xb20];
    uint32_t eCommandType;              // 0xb28
    uint8_t pad_pickup[0xcd4 - 0xb2c];
    float fPickupDistance;              // 0xcd4

    bool ObjectCloseEnoughToPickUp(TESObjectREFR const* apRef) const;
};

bool PlayerCharacter::ObjectCloseEnoughToPickUp(TESObjectREFR const* apRef) const
{
    bool bCloseEnough = false;

    // Reachable when the actor is carrying out a pick-up command, or when the
    // target is a character reference.
    if (apRef && ((this->hActorDoingPlayerCommand != BSUntypedPointerHandle_21_5_hNull && this->eCommandType == COMMAND_RETRIEVE)
                  || (apRef->formType == kFormType_ACHR ? apRef : (TESObjectREFR const*)0)))
    {
        // Offset of the target from the player, as a whole 16-byte vector.
        __m128 vDelta = _mm_sub_ps(_mm_load_ps(&apRef->position.x), _mm_load_ps(&this->position.x));
        NiPoint3A delta;
        _mm_store_ps(&delta.x, vDelta);

        // Reach is the larger of the player's pick-up distance and the base reach.
        float fMax = fActivatePickLength_G_uValue_str > this->fPickupDistance ? fActivatePickLength_G_uValue_str : this->fPickupDistance;

        float fSqrDist = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;
        if (fSqrDist <= fMax * fMax)
            bCloseEnough = true;
    }

    return bCloseEnough;
}
}   // namespace ns_PlayerCharacter_ObjectCloseEnoughToPickUp

// @f4 0x140eb72d0  game/ai/PlayerCharacter.cpp:15052
namespace ns_PlayerCharacter_AddOwnerFactionFriendship {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(const typename Traits::KeyType& arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable::GetAt, inlined (copies the key's value out when it is there).  src: reasoned name
    __forceinline bool GetAt(const typename Traits::KeyType& arKey, typename Traits::ValueType& arValue) const
    {
        const typename Kernel::Entry* entry = Find(arKey);
        if (entry) {
            arValue = entry->value;
            return true;
        }
        return false;
    }
    // Finds the key's entry.  src: reasoned name
    __forceinline const typename Kernel::Entry* Find(const typename Traits::KeyType& arKey) const
    {
        const uint32_t hash = this->CalcHash(arKey);
        const typename Kernel::Entry* result = 0;
        if (this->m_entries) {
            const typename Kernel::Entry* entry = &this->m_entries[hash & (this->m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == arKey) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != this->m_sentinel);
            }
        }
        return result;
    }
    // BSTScatterTable remove, inlined (frees the key's entry).  src: reasoned name
    __forceinline void Remove(const typename Traits::KeyType& arKey)
    {
        const uint64_t hash = this->CalcHash(arKey);
        typename Kernel::Entry* entries = this->m_entries;
        if (entries) {
            typename Kernel::Entry* entry = &entries[hash & (this->m_capacity - 1)];
            if (entry->next) {
                typename Kernel::Entry* prev = 0;
                typename Kernel::Entry* sentinel = this->m_sentinel;
                do {
                    if (entry->key == arKey) {
                        typename Kernel::Entry* next = entry->next;
                        if (next == sentinel) {
                            if (prev)
                                prev->next = sentinel;
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                            next->next = 0;
                        }
                        ++this->m_freeCount;
                        break;
                    }
                    prev = entry;
                    entry = entry->next;
                } while (entry != sentinel);
            }
        }
    }
};

// src: PC_PDB_2019
class BGSRelationship
{
public:
    enum RELATIONSHIP_LEVEL
    {
    };
};

// src: PC_PDB_2019
class TESFaction
{
public:
    // FACTION_DATA flag 0x8000.  src: reasoned name
    bool IsOwnerFriendshipTracked() const { return (iFactionFlags >> 15) & 1; }

    uint8_t pad00[0x58];
    uint32_t iFactionFlags;     // 58 (FACTION_DATA)
};

// src: PC_PDB_2019 (layout from the code)
struct FriendshipFactionsStruct
{
    FriendshipFactionsStruct() { for (int i = 0; i < 4; ++i) usFriendCounts[i] = 0; }
    uint16_t usFriendCounts[4];     // 00 (by relationship level)
};

typedef BSTScatterTableTraits<const TESFaction*, FriendshipFactionsStruct, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<const TESFaction*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<const TESFaction*, FriendshipFactionsStruct,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    FriendshipFactionsTraits;

// src: PC_PDB_2019 (BSTHashMap<const TESFaction*, FriendshipFactionsStruct, BSTDefaultScatterTable>; layout from the code)
struct FriendshipFactionsMapType
{
    uint8_t pad00[0x08];
    BSTScatterTable<FriendshipFactionsTraits> m_table;  // 08
};

// src: PC_PDB_2019
class PlayerCharacter
{
public:
    void AddOwnerFactionFriendship(TESFaction* apFaction, BGSRelationship::RELATIONSHIP_LEVEL aeRelationshipLevel);

    uint8_t pad000[0x6c8];
    FriendshipFactionsMapType FactionOwnerFriendsMap;   // 6c8
};

// src: PC_PDB_2019 0x140eb72d0
void PlayerCharacter::AddOwnerFactionFriendship(TESFaction* apFaction, BGSRelationship::RELATIONSHIP_LEVEL aeRelationshipLevel)
{
    if (apFaction && apFaction->IsOwnerFriendshipTracked()) {
        FriendshipFactionsStruct pfriendfact;
        FactionOwnerFriendsMap.m_table.GetAt(apFaction, pfriendfact);
        ++pfriendfact.usFriendCounts[aeRelationshipLevel];
        FactionOwnerFriendsMap.m_table.SetAt(apFaction, pfriendfact);
    }
}
}   // namespace ns_PlayerCharacter_AddOwnerFactionFriendship

// @f4 0x140eb7400  game/ai/PlayerCharacter.cpp:15065
namespace ns_PlayerCharacter_RemoveOwnerFactionFriendship {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(const typename Traits::KeyType& arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable::GetAt, inlined (copies the key's value out when it is there).  src: reasoned name
    __forceinline bool GetAt(const typename Traits::KeyType& arKey, typename Traits::ValueType& arValue) const
    {
        const typename Kernel::Entry* entry = Find(arKey);
        if (entry) {
            arValue = entry->value;
            return true;
        }
        return false;
    }
    // Finds the key's entry.  src: reasoned name
    __forceinline const typename Kernel::Entry* Find(const typename Traits::KeyType& arKey) const
    {
        const uint32_t hash = this->CalcHash(arKey);
        const typename Kernel::Entry* result = 0;
        if (this->m_entries) {
            const typename Kernel::Entry* entry = &this->m_entries[hash & (this->m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == arKey) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != this->m_sentinel);
            }
        }
        return result;
    }
    // BSTScatterTable remove, inlined (frees the key's entry).  src: reasoned name
    __forceinline void Remove(const typename Traits::KeyType& arKey)
    {
        const uint64_t hash = this->CalcHash(arKey);
        typename Kernel::Entry* entries = this->m_entries;
        if (entries) {
            typename Kernel::Entry* entry = &entries[hash & (this->m_capacity - 1)];
            if (entry->next) {
                typename Kernel::Entry* prev = 0;
                typename Kernel::Entry* sentinel = this->m_sentinel;
                do {
                    if (entry->key == arKey) {
                        typename Kernel::Entry* next = entry->next;
                        if (next == sentinel) {
                            if (prev)
                                prev->next = sentinel;
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                            next->next = 0;
                        }
                        ++this->m_freeCount;
                        break;
                    }
                    prev = entry;
                    entry = entry->next;
                } while (entry != sentinel);
            }
        }
    }
};

// src: PC_PDB_2019
class BGSRelationship
{
public:
    enum RELATIONSHIP_LEVEL
    {
    };
};

// src: PC_PDB_2019
class TESFaction
{
public:
    // FACTION_DATA flag 0x8000.  src: reasoned name
    bool IsOwnerFriendshipTracked() const { return (iFactionFlags >> 15) & 1; }

    uint8_t pad00[0x58];
    uint32_t iFactionFlags;     // 58 (FACTION_DATA)
};

// src: PC_PDB_2019 (layout from the code)
struct FriendshipFactionsStruct
{
    FriendshipFactionsStruct() { for (int i = 0; i < 4; ++i) usFriendCounts[i] = 0; }
    uint16_t usFriendCounts[4];     // 00 (by relationship level)
};

typedef BSTScatterTableTraits<const TESFaction*, FriendshipFactionsStruct, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<const TESFaction*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<const TESFaction*, FriendshipFactionsStruct,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    FriendshipFactionsTraits;

// src: PC_PDB_2019 (BSTHashMap<const TESFaction*, FriendshipFactionsStruct, BSTDefaultScatterTable>; layout from the code)
struct FriendshipFactionsMapType
{
    uint8_t pad00[0x08];
    BSTScatterTable<FriendshipFactionsTraits> m_table;  // 08
};

// src: PC_PDB_2019
class PlayerCharacter
{
public:
    void RemoveOwnerFactionFriendship(TESFaction* apFaction, BGSRelationship::RELATIONSHIP_LEVEL aeRelationshipLevel);

    uint8_t pad000[0x6c8];
    FriendshipFactionsMapType FactionOwnerFriendsMap;   // 6c8
};

// src: PC_PDB_2019 0x140eb7400
void PlayerCharacter::RemoveOwnerFactionFriendship(TESFaction* apFaction, BGSRelationship::RELATIONSHIP_LEVEL aeRelationshipLevel)
{
    if (apFaction && apFaction->IsOwnerFriendshipTracked()) {
        FriendshipFactionsStruct pfriendfact;
        FactionOwnerFriendsMap.m_table.GetAt(apFaction, pfriendfact);
        if (pfriendfact.usFriendCounts[aeRelationshipLevel]) {
            --pfriendfact.usFriendCounts[aeRelationshipLevel];
            FactionOwnerFriendsMap.m_table.SetAt(apFaction, pfriendfact);
        }
    }
}
}   // namespace ns_PlayerCharacter_RemoveOwnerFactionFriendship

// @f4 0x140eb7540  game/ai/PlayerCharacter.cpp:15082
namespace ns_PlayerCharacter_GetOwnerFactionFriendshipValue {
struct TESFaction
{
    bool HasFlag15() const { return (data >> 15) & 1; }

    char pad00[0x58];
    uint32_t data;                     // 0x58
};

struct Counts
{
    uint16_t count[4];
};

struct HashEntry
{
    TESFaction* key;                // 0x00
    Counts value;             // 0x08
    HashEntry* next;          // 0x10: null when the slot is empty
};

struct HashTable
{
    uint32_t pad00;
    uint32_t capacity;                  // 0x04: power of two
    uint32_t free;                      // 0x08
    uint32_t pad0c;
    HashEntry* sentinel;      // 0x10: end of a chain
    uint64_t pad18;
    HashEntry* entries;       // 0x20
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, TESFaction* key, uint32_t seed);
int BGSRelationship_GetFavorPointsValue(uint32_t index);

inline HashEntry* Find(HashTable* table, HashEntry* entries, uint32_t hash, TESFaction* key)
{
    HashEntry* result = 0;
    if (entries)
    {
        HashEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}

struct PlayerCharacter
{
    char pad000[0x6d0];
    HashTable table;          // 0x6d0

    int PlayerCharacter_GetOwnerFactionFriendshipValue(TESFaction* form);
};

int PlayerCharacter::PlayerCharacter_GetOwnerFactionFriendshipValue(TESFaction* form)
{
    int result = 0;
    if (form && form->HasFlag15())
    {
        Counts pfriendfact = {};
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, form, 0);
        HashEntry* found = Find(&table, table.entries, hash, form);
        if (found)
            pfriendfact = found->value;
        for (uint32_t i = 0; i < 4; ++i)
        {
            if (pfriendfact.count[i] > 0)
                result = BGSRelationship_GetFavorPointsValue(i);
        }
    }
    return result;
}
}   // namespace ns_PlayerCharacter_GetOwnerFactionFriendshipValue

// @f4 0x140eb7620  game/ai/PlayerCharacter.cpp:15103
namespace ns_PlayerCharacter_IsFriendAnOwner {
struct TESNPC;

struct TESForm
{
    uint8_t pad0[0x1a];
    uint8_t formType;
};

struct PlayerCharacter
{
    bool IsFriendAnOwner(TESForm* apOwner, int aiValue) const; // src: PC_PDB_2019 0x140eb7620
};

struct PlayerCharacterVTable
{
    uint8_t pad0[0x850];
    bool (*IsInFaction)(PlayerCharacter* apSelf, TESFaction* apFaction);
};

extern Actor* pPlayer_2;
TESNPC* Actor_GetNPC(Actor* apActor);
int PlayerCharacter_GetOwnerFactionFriendshipValue(const PlayerCharacter* apSelf, TESFaction* apFaction);
int BGSRelationship_GetRelationshipFavorPointsValue(const TESNPC* apFirst, const TESNPC* apSecond);

// src: PC_PDB_2019 0x140eb7620
bool PlayerCharacter::IsFriendAnOwner(TESForm* apOwner, int aiValue) const
{
    bool result = false;
    if (apOwner != nullptr)
    {
        if (apOwner == reinterpret_cast<TESForm*>(Actor_GetNPC(pPlayer_2)))
        {
            result = true;
        }
        else if (apOwner->formType == 14)
        {
            int value = PlayerCharacter_GetOwnerFactionFriendshipValue(this, reinterpret_cast<TESFaction*>(apOwner));
            if (value > 1 && aiValue <= value)
                result = true;
            else
                result = reinterpret_cast<PlayerCharacterVTable*>(*reinterpret_cast<void**>(const_cast<PlayerCharacter*>(this)))
                    ->IsInFaction(const_cast<PlayerCharacter*>(this), reinterpret_cast<TESFaction*>(apOwner));
        }
        else
        {
            int value = BGSRelationship_GetRelationshipFavorPointsValue(Actor_GetNPC(pPlayer_2), reinterpret_cast<TESNPC*>(apOwner));
            int cmpValue = value;
            if (value > 1)
            {
                if (aiValue <= cmpValue)
                    result = true;
            }
        }
    }
    return result;
}
}   // namespace ns_PlayerCharacter_IsFriendAnOwner

// @f4 0x140eb7830  game/ai/PlayerCharacter.cpp:14135
namespace ns_PlayerCharacter_ClearMapMarkerArray {
// src: PC_PDB_2019 0x140eb7830 (the map-marker lock: BSSpinLock MapMarkerLock)
extern BSSpinLock MapMarkerLock;

// BSTArray<T, BSTArrayHeapAllocator>: only the part this function uses.
template <class T>
struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear() { if (data) { Deallocate(); size = 0; } }
};

// src: PC_PDB_2019 0x140eb7830 (class PlayerCharacter, 3,600 bytes; CurrentMapMarkers at +0x738)
class PlayerCharacter {
public:
    void ClearMapMarkerArray();

    char pad0[0x738];
    BSTArray<uint32_t> CurrentMapMarkers;  // BSPointerHandle<TESObjectREFR> elements
};

// src: PC_PDB_2019 0x140eb7830
void PlayerCharacter::ClearMapMarkerArray()
{
    MapMarkerLock.Lock();
    CurrentMapMarkers.Clear();
    MapMarkerLock.Unlock();
}
}   // namespace ns_PlayerCharacter_ClearMapMarkerArray

// @f4 0x140eb78b0  game/ai/PlayerCharacter.cpp:14182
namespace ns_PlayerCharacter_GetMapMarkerArray {
extern "C" {
extern BSSpinLock MapMarkerLock;
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t arg);
void BSTArray_CopyTo_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_BSScrapArrayAllocator(void* sub, void* arg);
}

struct AutoLock {
    BSSpinLock* lock;
    AutoLock(BSSpinLock* l) : lock(l) { BSSpinLock_Lock(l, 0); }
    ~AutoLock() {
        uint32_t old = lock->lockCount;
        uint32_t next = old - 1;
        if (next == 0) {
            lock->owningThread = next;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, next, old);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
};

struct LockedUpdater {
    uint8_t pad00[0x738];
    uint8_t sub[8];

    void UpdateLocked(void* arg);
};

// Acquires global spin-lock and updates member subobject via BSTArray_CopyTo_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_BSScrapArrayAllocator.
// src: reasoned name
void LockedUpdater::UpdateLocked(void* arMarkers) {
    AutoLock guard(&MapMarkerLock);
    BSTArray_CopyTo_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_BSScrapArrayAllocator(sub, arMarkers);
}
}   // namespace ns_PlayerCharacter_GetMapMarkerArray

// @f4 0x140eb7920  game/ai/PlayerCharacter.cpp:14334
namespace ns_PlayerCharacter_TrackRune {
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
  void Release() {
    if (!(_InterlockedDecrement(&refCount) & 0x3ff))
      DeleteThis();
  }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Projectile : public TESObjectREFR {
public:
  void Kill();
};
class GrenadeProjectile : public Projectile {};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}

};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  explicit BSPointerHandle(unsigned bits = 0) { this->value = bits; }
  BSPointerHandle(const BSPointerHandle &h) { this->value = h.value; }
};
typedef BSPointerHandle<Projectile, BSUntypedPointerHandle<21, 5> > ProjectileHandle;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static ProjectileHandle CreateHandle(T *apObject);
  static bool GetSmartPointer(ProjectileHandle &arHandle, NiPointer<T> &arspPointer);
};
typedef BSPointerHandleManagerInterface<Projectile, HandleManager> ProjectileManager;
extern unsigned BSUntypedPointerHandle_21_5_hNull;

template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
  unsigned Add(const T &arItem) {
    unsigned uiCapacity = this->capacity;
    BSTArrayAllocatorFunctor<Allocator> functor(this);
    unsigned uiIndex = AddUninitialized(functor, uiCapacity, sizeof(T));
    if (uiIndex != unsigned(-1))
      new (&static_cast<T *>(this->data)[uiIndex]) T(arItem);
    return uiIndex;
  }
  T &operator[](unsigned auiIndex) { return static_cast<T *>(this->data)[auiIndex]; }
  unsigned QSize() const { return this->size; }
};

extern float real_bf800000;
class FindReplacementSlotFunctor {
public:
  FindReplacementSlotFunctor() : uiSlot(0xffffffff), fValue(real_bf800000) {}
  unsigned uiSlot;
  float fValue;
};
static __forceinline ProjectileHandle GetHandle(Projectile *apRune) {
  if (!(apRune->refCount & 0x3ff))
    return ProjectileHandle(BSUntypedPointerHandle_21_5_hNull);
  return ProjectileManager::CreateHandle(apRune);
}
class PlayerCharacter {
public:
  void TrackRune(GrenadeProjectile *apRune);
  template <class F> void ForEachRune(F &aFunctor) const;
  char pad[0x768];
  BSTArray<ProjectileHandle, BSTArrayHeapAllocator> RunesCast;
};
class MagicFormulas {
public:
  static unsigned CalcMaxPlayerRunes();
};

// src: PC_PDB_2019 0x140eb7920
void PlayerCharacter::TrackRune(GrenadeProjectile *apRune) {
  if (apRune) {
    ProjectileHandle hnewRune;
    hnewRune = GetHandle(apRune);
    if (RunesCast.QSize() < MagicFormulas::CalcMaxPlayerRunes()) {
      RunesCast.Add(hnewRune);
    } else if (RunesCast.QSize()) {
      FindReplacementSlotFunctor findReplacementSlot;
      ForEachRune(findReplacementSlot);
      unsigned uiSlot = findReplacementSlot.uiSlot;
      ProjectileHandle &old = RunesCast[uiSlot];
      if (hnewRune.value != old.value) {
        NiPointer<Projectile> spoldRune;
        ProjectileManager::GetSmartPointer(old, spoldRune);
        Projectile *pOldRune = spoldRune.ptr;
        if (pOldRune)
          pOldRune->Kill();
        RunesCast[uiSlot] = hnewRune;
        if (pOldRune)
          pOldRune->Release();
      }
    }
  }
}
}   // namespace ns_PlayerCharacter_TrackRune

// @f4 0x140eb7b40  game/ai/PlayerCharacter.cpp:14466
namespace ns_PlayerCharacter_ClearAssumedIdentity {
// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiBits(arHandle.uiBits) {}

    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle kHandle;
};


class Actor;

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer) throw();
};

extern const BSPointerHandle<Actor> BSUntypedPointerHandle_21_5_hNull;   // the invalid actor handle

// src: PC_PDB_2019 (Actor: a handle-reachable reference, its BSHandleRefObject at 0x20)
class Actor
{
public:
    void ClearCachedFactionFightReaction(bool abAll) throw();
    void DecRefCount() { kHandleRefObject.DecRefCount(); }

    char cFormData[0x20];
    BSHandleRefObject kHandleRefObject;   // 0x20
};

// src: PC_PDB_2019 (PlayerCharacter, 3600 bytes: hAssumedIdentity at 0xcec)
class PlayerCharacter : public Actor
{
public:
    bool ClearAssumedIdentity(Actor* apActorMatch);

    Actor* GetAssumedIdentity() const
    {
        NiPointer<Actor> spIdentity;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hAssumedIdentity, spIdentity);
        return spIdentity;
    }

    char cPlayerData[0xcec - 0x30];
    BSPointerHandle<Actor> hAssumedIdentity;   // 0xcec
};

// Drops the identity the player assumed (only when it is the given actor, unless none is given).
// src: PC_PDB_2019 0x140eb7b40
bool PlayerCharacter::ClearAssumedIdentity(Actor* apActorMatch)
{
    bool bCleared = false;
    Actor* pIdentity = GetAssumedIdentity();
    if (pIdentity && (!apActorMatch || apActorMatch == pIdentity))
    {
        hAssumedIdentity = BSUntypedPointerHandle_21_5_hNull;
        ClearCachedFactionFightReaction(true);
        bCleared = true;
    }
    return bCleared;
}
}   // namespace ns_PlayerCharacter_ClearAssumedIdentity

// @f4 0x140eb7bf0  game/ai/PlayerCharacter.cpp:14488
namespace ns_PlayerCharacter_GetAssumedIdentity {
class PlayerCharacter;
void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(void* self, void** out);

struct NiRefObject {
    virtual void unk00();
    virtual void DeleteThis();

    long m_uiRefCount;
};

struct Actor {
    unsigned char unk00[0x20];
    NiRefObject subobject;
};

Actor* PlayerCharacter_GetAssumedIdentity(const PlayerCharacter* self)
{
    Actor* result = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2((char*)self + 0xcec, (void**)&result);
    if (result != 0) {
        NiRefObject* subobject = &result->subobject;
        int remaining = _InterlockedDecrement(&subobject->m_uiRefCount);
        if ((remaining & 0x3ff) == 0)
            subobject->DeleteThis();
    }
    return result;
}
}   // namespace ns_PlayerCharacter_GetAssumedIdentity

// @f4 0x140eb7ce0  game/ai/PlayerCharacter.cpp:14555
namespace ns_PlayerCharacter_CheckClampDamageModifier {
struct Actor;
struct ActorValues;

struct ActorValueDispatch
{
    void* destroy;
    float (*read)(ActorValues*, Actor*);
};

struct ActorValues
{
    const ActorValueDispatch* dispatch;
};

struct Actor
{
    unsigned char actorState[0x16c];
    uint32_t actorFlags;

    bool HasProtectedFlag() const
    {
        return (actorFlags >> 27) & 1;
    }
};

struct PlayerState
{
    unsigned char state[0xd8];
    Actor* player;
};

struct DifficultyContext;

struct PlayerCharacter
{
    unsigned char systemState[0x58];
    ActorValues values;

    void PlayerCharacter_CheckClampDamageModifier(Actor* actor, float change);
};

extern bool bImmortalMode;
extern bool bGodMode;
extern DifficultyContext* pPlayer_2;
extern int32_t iDifficultySetting_G_uValue_str;
extern bool bStroud_uValue_str;

PlayerState* BSTSingletonImplicit_ActorValue_QInstance();
void Actor_CheckClampDamageModifier(PlayerCharacter* system, Actor* actor, float change);

inline int32_t EffectiveDifficulty(int32_t difficulty)
{
    if (!pPlayer_2)
        return 0;

    int32_t result = 0;
    if (difficulty > 6)
        result = 6;
    else if (difficulty >= 0)
        result = difficulty;

    if (result >= 5)
        result = 5 + (bStroud_uValue_str != false);

    return result;
}

void PlayerCharacter::PlayerCharacter_CheckClampDamageModifier(Actor* arInfo, float afDelta)
{
    const float noChange = 0.0f;
    if (bImmortalMode && EffectiveDifficulty(iDifficultySetting_G_uValue_str) != 6 &&
        arInfo == BSTSingletonImplicit_ActorValue_QInstance()->player && !(afDelta >= noChange) &&
        !(values.dispatch->read(&values, arInfo) + afDelta > noChange))
    {
        afDelta = noChange;
    }
    const int32_t difficulty = iDifficultySetting_G_uValue_str;
    if (bGodMode && EffectiveDifficulty(difficulty) != 6 && arInfo->HasProtectedFlag() && !(afDelta >= noChange))
        afDelta = noChange;

    return Actor_CheckClampDamageModifier(this, arInfo, afDelta);
}
}   // namespace ns_PlayerCharacter_CheckClampDamageModifier

// @f4 0x140eb7de0  game/ai/PlayerCharacter.cpp:15414
namespace ns_PlayerCharacter_HandleAttributeDamaged {
// src: PC_PDB_2019 0x140eb7de0 (declaration types; members are read and written at byte offsets)

extern float fLowHealthTutorialPercentage_uValue_str;
extern float fLowStaminaTutorialPercentage_uValue_str;
extern uint64_t pSaveLoadGame;
bool HandleShowTutorialMenu(uint8_t*, float, float, int32_t);
uint8_t* BSTSingletonImplicit_ActorValue_QInstance();

void PlayerCharacter_HandleAttributeDamaged(uint8_t* self, uint8_t* arInfo, float afPercentage)
{
    uint8_t* v0;
    uint8_t* v1;
    uint8_t* v2;
    uint8_t* v3;
    uint8_t* instance;
    bool r1;
    uint8_t* instance2;
    bool r3;
    uint8_t* instance3;
    bool r5;
    if (((uint8_t)((uint8_t)(*(uint32_t*)((uint8_t*)(uint8_t*)pSaveLoadGame + 0x360) >> (uint8_t)0x1) & (uint8_t)0x1) == (uint8_t)0x0)) {
        instance = BSTSingletonImplicit_ActorValue_QInstance();
        if (((uint64_t)arInfo == *(uint64_t*)(instance + 0xd8))) {
            if (((uint8_t)(*(uint8_t*)(self + 0xdff) & (uint8_t)0x40) == (uint8_t)0x0)) {
                r1 = HandleShowTutorialMenu(arInfo, afPercentage, fLowHealthTutorialPercentage_uValue_str, DO_HELP_LOW_HEALTH);
                *(uint8_t*)(self + 0xdff) = (uint8_t)(*(uint8_t*)(self + 0xdff) & (uint8_t)0xbf);
                *(uint8_t*)(self + 0xdff) = (uint8_t)(*(uint8_t*)(self + 0xdff) | (uint8_t)((uint8_t)((uint8_t)r1 & (uint8_t)0x1) << (uint8_t)0x6));
                return;
            } else {
                instance2 = BSTSingletonImplicit_ActorValue_QInstance();
                if (((uint64_t)arInfo == *(uint64_t*)(instance2 + 0x240))) {
                    if (((uint8_t)(*(uint8_t*)(self + 0xe00) & (uint8_t)0x1) == (uint8_t)0x0)) {
                        r3 = HandleShowTutorialMenu(arInfo, afPercentage, fLowStaminaTutorialPercentage_uValue_str, DO_HELP_LOW_STAMINA);
                        *(uint8_t*)(self + 0xe00) = (uint8_t)(*(uint8_t*)(self + 0xe00) & (uint8_t)0xfe);
                        *(uint8_t*)(self + 0xe00) = (uint8_t)(*(uint8_t*)(self + 0xe00) | (uint8_t)((uint8_t)r3 & (uint8_t)0x1));
                        v0 = (uint8_t*)(uint8_t)((uint8_t)r3 & (uint8_t)0x1);
                    } else {
                        v0 = instance2;
                    }
                    v1 = v0;
                } else {
                    v1 = instance2;
                }
                return;
            }
        } else {
            instance3 = BSTSingletonImplicit_ActorValue_QInstance();
            if (((uint64_t)arInfo == *(uint64_t*)(instance3 + 0x240))) {
                if (((uint8_t)(*(uint8_t*)(self + 0xe00) & (uint8_t)0x1) == (uint8_t)0x0)) {
                    r5 = HandleShowTutorialMenu(arInfo, afPercentage, fLowStaminaTutorialPercentage_uValue_str, DO_HELP_LOW_STAMINA);
                    *(uint8_t*)(self + 0xe00) = (uint8_t)(*(uint8_t*)(self + 0xe00) & (uint8_t)0xfe);
                    *(uint8_t*)(self + 0xe00) = (uint8_t)(*(uint8_t*)(self + 0xe00) | (uint8_t)((uint8_t)r5 & (uint8_t)0x1));
                    v2 = (uint8_t*)(uint8_t)((uint8_t)r5 & (uint8_t)0x1);
                } else {
                    v2 = instance3;
                }
                v3 = v2;
            } else {
                v3 = instance3;
            }
            return;
        }
    } else {
        return;
    }
}
}   // namespace ns_PlayerCharacter_HandleAttributeDamaged

// @f4 0x140eb7ec0  game/ai/PlayerCharacter.cpp:14589
namespace ns_PlayerCharacter_DrinkPotion {
// src: PC_PDB_2019 0x140eb7ec0

enum REMOVE_TYPE {
    REMOVE_TYPE_NONE = 0,
    REMOVE_TYPE_CONSUME = 2
};

class MagicItem {
public:
    virtual ~MagicItem();
};


class AlchemyItem : public MagicItem {
public:
    operator TESObject*() { return reinterpret_cast<TESObject*>(this); }
};

class MagicTarget {
public:
    void StartSpell(MagicItem* apSpell);
};

class Actor {
public:
    uint8_t pad_00[0x108];
    MagicTarget magicTarget;

    virtual bool DrinkPotion(AlchemyItem* apPotion, unsigned int auiStackID);
};


extern UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern TESObjectREFR* pPlayer_2;
extern __declspec(thread) int32_t PlayerCharacter_ScopedInventoryChangeMessageContext_SuppressMessageCounter;

class PlayerCharacter : public Actor {
public:
    void AddPlayerRemoveItemEvent(TESObject* apItem, TESObjectREFR* apDestContainer, TESObjectREFR* apSourceContainer, REMOVE_TYPE aeType);
    virtual bool DrinkPotion(AlchemyItem* apPotion, unsigned int auiStackID);
};

bool PlayerCharacter::DrinkPotion(AlchemyItem* apPotion, unsigned int auiStackID) {
    ++PlayerCharacter_ScopedInventoryChangeMessageContext_SuppressMessageCounter;
    bool result = Actor::DrinkPotion(apPotion, auiStackID);
    if (result) {
        if (BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->uiMenuMode > 0) {
            magicTarget.StartSpell(apPotion);
        }
        AddPlayerRemoveItemEvent(*apPotion, 0, pPlayer_2, REMOVE_TYPE_CONSUME);
    }
    --PlayerCharacter_ScopedInventoryChangeMessageContext_SuppressMessageCounter;
    return result;
}
}   // namespace ns_PlayerCharacter_DrinkPotion

// @f4 0x140eb7f70  game/ai/PlayerCharacter.cpp:14609
class PlayerCharacter;

// src: RTTI (slot 10 of PlayerCharacter's vtable); the function's name is not known. It returns true.
bool PlayerCharacter_GetIsPlayerOwner(PlayerCharacter* object)
{
    return true;
}

// @f4 0x140eb7f80  game/ai/PlayerCharacter.cpp:14672
namespace ns_PlayerCharacter_AddSayOnceTopicInfo {
struct TESTopicInfo;
struct PlayerCharacter;
struct Object3;

struct TESTopicInfo
{
    uint8_t pad0[0x14];
    int iFormID;
};

struct PlayerCharacter
{
    uint8_t pad0[0x828];
    unsigned char m828;
    void AddSayOnceTopicInfo(const TESTopicInfo* apTopicInfo);
};

struct Object3
{
    uint8_t pad0[0x20];
    void* __restrict m20;
};

struct StackObj30
{
    unsigned int m0;
    float m4;
};

extern float AIProcess_fCurrentGameHour;
extern int CurrentSayOnceInfosMapLock;
int AIProcess_GetPackedDate();
unsigned char BSTScatterTableKernel_SetAt_SayOnceTimeStampStruct_NoOpPreviousValueFunctor(Object3*, void*, int, void*, void*, void*);
void* BSTScatterTableBase_Rehash_SayOnceTimeStampStruct(Object3*);
void* BSCRC32_GenerateCRC_2(void*, int, int) throw();
void PlayerCharacter::AddSayOnceTopicInfo(const TESTopicInfo* apTopicInfo)
{
    int tmp2;
    StackObj30 timestamp;
    int tmp3;
    char tmp4;
    if (apTopicInfo != 0)
    {
        BSSpinLock* __restrict lock = (BSSpinLock*)&CurrentSayOnceInfosMapLock;
        lock->Lock();
        int result2 = AIProcess_GetPackedDate();
        int value3 = apTopicInfo->iFormID;
        tmp3 = value3;
        timestamp.m4 = AIProcess_fCurrentGameHour;
        timestamp.m0 = result2;
        Object3* sub = (Object3*)&m828;
        BSCRC32_GenerateCRC_2(&tmp2, value3, 0);
        int value6 = tmp2;
        auto t2 = sub->m20;
        unsigned char result4 = BSTScatterTableKernel_SetAt_SayOnceTimeStampStruct_NoOpPreviousValueFunctor(sub, t2, tmp2, &tmp3, &timestamp, &tmp4);
        if (result4 == 0)
        {
            unsigned char result6;
            do
            {
                BSTScatterTableBase_Rehash_SayOnceTimeStampStruct(sub);
                auto t1 = sub->m20;
                result6 = BSTScatterTableKernel_SetAt_SayOnceTimeStampStruct_NoOpPreviousValueFunctor(sub, t1, value6, &tmp3, &timestamp, &tmp4);
            } while (result6 == 0);
        }
        lock->Unlock();
    }
}
}   // namespace ns_PlayerCharacter_AddSayOnceTopicInfo

// @f4 0x140eb8090  game/ai/PlayerCharacter.cpp:14796
namespace ns_PlayerCharacter_RemoveSayOnceTopicInfo {
// src: PC_PDB_2019 0x140eb8090

// Private stand-ins (Q5 debt): the say-once topic map is a chained scatter table of
// 24-byte entries under the shared spin lock. Field names/offsets from the layout of
// PlayerCharacter::CurrentSayOnceInfosMap (uiSize +0x82c, uiFree +0x830,
// pTerminator +0x838, pTable +0x848).
struct ScatterEntry {
    unsigned int key;
    unsigned int uiDate;
    float fHour;
    unsigned int pad000C;
    ScatterEntry* next;
};

struct PlayerCharacter {
    char pad0000[0x82c];
    unsigned int CurrentSayOnceInfosMap_uiSize;
    unsigned int CurrentSayOnceInfosMap_uiFree;
    unsigned int CurrentSayOnceInfosMap_uiLastFree;
    ScatterEntry* CurrentSayOnceInfosMap_pTerminator;
    unsigned int unk0840;
    unsigned int unk0844;
    ScatterEntry* CurrentSayOnceInfosMap_pTable;
};

class TESTopicInfo {
public:
    char pad0000[0x14];
    unsigned int iFormID;
};

// the shared spin lock: defined in this unit, not just declared
extern "C" extern "C" BSSpinLock CurrentSayOnceInfosMapLock;

// src: PC_PDB_2019 0x141b107a0 (BSCRC32::GenerateCRC)
extern "C" void BSCRC32_GenerateCRC_2(unsigned int* pOut, unsigned int uiData, unsigned int uiOld);

// Drops the topic info's form id from the say-once map while the shared lock is held.
void PlayerCharacter_RemoveSayOnceTopicInfo(PlayerCharacter* pMap, const TESTopicInfo* pTopicInfo)
{
    if (pTopicInfo == NULL) {
        return;
    }

    CurrentSayOnceInfosMapLock.Lock();

    const unsigned int key = pTopicInfo->iFormID;
    unsigned int hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);

    ScatterEntry* pTable = pMap->CurrentSayOnceInfosMap_pTable;
    if (pTable != NULL) {
        const unsigned long long slot = (unsigned long long)(pMap->CurrentSayOnceInfosMap_uiSize - 1) & hash;
        ScatterEntry* entry = &pTable[slot];
        if (entry->next != NULL) {
            ScatterEntry* previous = NULL;
            do {
                if (entry->key == key) {
                    goto found;
                }
                previous = entry;
                entry = entry->next;
            } while (entry != pMap->CurrentSayOnceInfosMap_pTerminator);
            goto released;

        found:
            ScatterEntry* successor = entry->next;
            ScatterEntry* terminator = pMap->CurrentSayOnceInfosMap_pTerminator;
            if (successor == terminator) {
                if (previous != NULL) {
                    previous->next = terminator;
                }
                entry->next = NULL;
            } else {
                entry->next = NULL;
                memcpy_s(entry, sizeof(ScatterEntry), successor, sizeof(ScatterEntry));
                successor->next = NULL;
            }
            ++pMap->CurrentSayOnceInfosMap_uiFree;
        }
    }

released:
    CurrentSayOnceInfosMapLock.Unlock();
}
}   // namespace ns_PlayerCharacter_RemoveSayOnceTopicInfo

// @f4 0x140eb81b0  game/ai/PlayerCharacter.cpp:14807
namespace ns_PlayerCharacter_HasSaidTopicInfo {
struct TESForm
{
    void* vtable;
    uint64_t SourceFiles_pArray;
    uint32_t iFormFlags;
    uint32_t formID;
};

void BSCRC32_GenerateCRC_2(uint32_t* a_out, uint32_t a_key, uint32_t a_seed);

struct FormIDEntry
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    FormIDEntry* next;
};

struct FormIDMap
{
    uint64_t unk00;
    uint32_t unk08;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    FormIDEntry* sentinel;
    uint64_t unk20;
    FormIDEntry* entries;
};

extern BSSpinLock CurrentSayOnceInfosMapLock;

struct PlayerCharacter
{
    uint64_t unk000;
    uint64_t SourceFiles;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t pParentCell;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t data_pObjectReference;
    uint64_t unk0E8;
    uint64_t pLoadedData;
    uint64_t pInventoryList;
    uint64_t spExtraList;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t pPostUpdateDispelList;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t pEditorLocForm;
    uint64_t pEditorLocation;
    uint64_t pCurrentProcess;
    uint64_t pActorMover;
    uint64_t pSpeakingAnimArchType;
    uint64_t spMovementController;
    uint64_t pInitialPackage;
    uint64_t pCombatController;
    uint64_t pVendorFaction;
    uint64_t AVStorage_BaseValuesA_pBuffer;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t AVStorage_ModifiersA_pBuffer;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t AVStorage_AVLock;
    uint64_t pExclusiveBranch;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3A0;
    uint64_t unk3A8;
    uint64_t unk3B0;
    uint64_t AddedSpellsA_ExtendedBuffer_Core_Buffer;
    uint64_t unk3C0;
    uint64_t unk3C8;
    uint64_t unk3D0;
    uint64_t unk3D8;
    uint64_t unk3E0;
    uint64_t unk3E8;
    uint64_t unk3F0;
    uint64_t unk3F8;
    uint64_t unk400;
    uint64_t pCastPowerItems;
    uint64_t pSelectedPower;
    uint64_t pRace;
    uint64_t pPerks;
    uint64_t spBiped;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
    uint64_t unk448;
    uint64_t unk450;
    uint64_t unk458;
    uint64_t unk460;
    uint64_t unk468;
    uint64_t unk470;
    uint64_t unk478;
    uint64_t unk480;
    uint64_t unk488;
    uint64_t unk490;
    uint64_t unk498;
    uint64_t unk4A0;
    uint64_t unk4A8;
    uint64_t unk4B0;
    uint64_t unk4B8;
    uint64_t unk4C0;
    uint64_t unk4C8;
    uint64_t unk4D0;
    uint64_t unk4D8;
    uint64_t unk4E0;
    uint64_t unk4E8;
    uint64_t unk4F0;
    uint64_t unk4F8;
    uint64_t unk500;
    uint64_t unk508;
    uint64_t unk510;
    uint64_t unk518;
    uint64_t unk520;
    uint64_t unk528;
    uint64_t unk530;
    uint64_t unk538;
    uint64_t unk540;
    uint64_t unk548;
    uint64_t unk550;
    uint64_t unk558;
    uint64_t unk560;
    uint64_t unk568;
    uint64_t unk570;
    uint64_t unk578;
    uint64_t unk580;
    uint64_t unk588;
    uint64_t unk590;
    uint64_t unk598;
    uint64_t unk5A0;
    uint64_t unk5A8;
    uint64_t unk5B0;
    uint64_t unk5B8;
    uint64_t unk5C0;
    uint64_t unk5C8;
    uint64_t mLock;
    uint64_t pSinksA_pBuffer;
    uint64_t unk5E0;
    uint64_t unk5E8;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk5F8;
    uint64_t unk600;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unk610;
    uint64_t unk618;
    uint64_t unk620;
    uint64_t ActorToDisplayOnHUDLock;
    uint64_t QuestTargetLock;
    uint64_t unk638;
    uint64_t unk640;
    uint64_t unk648;
    uint64_t CrimeGoldMap_pTerminator;
    uint64_t unk658;
    uint64_t CrimeGoldMap_pTable;
    uint64_t unk668;
    uint64_t unk670;
    uint64_t unk678;
    uint64_t StolenItemValueMap_pTerminator;
    uint64_t unk688;
    uint64_t StolenItemValueMap_pTable;
    uint64_t unk698;
    uint64_t unk6A0;
    uint64_t unk6A8;
    uint64_t unk6B0;
    uint64_t unk6B8;
    uint64_t unk6C0;
    uint64_t unk6C8;
    uint64_t unk6D0;
    uint64_t unk6D8;
    uint64_t FactionOwnerFriendsMap_pTerminator;
    uint64_t unk6E8;
    uint64_t FactionOwnerFriendsMap_pTable;
    uint64_t unk6F8;
    uint64_t unk700;
    uint64_t unk708;
    uint64_t unk710;
    uint64_t unk718;
    uint64_t unk720;
    uint64_t unk728;
    uint64_t unk730;
    uint64_t CurrentMapMarkers_pBuffer;
    uint64_t unk740;
    uint64_t unk748;
    uint64_t VelocityArray_pBuffer;
    uint64_t unk758;
    uint64_t unk760;
    uint64_t RunesCast_pBuffer;
    uint64_t unk770;
    uint64_t unk778;
    uint64_t pAnimationImageSpaceModifierA_pBuffer;
    uint64_t unk788;
    uint64_t unk790;
    uint64_t pAnimationImageSpaceInstanceA_pBuffer;
    uint64_t unk7A0;
    uint64_t unk7A8;
    uint64_t PlayerLights_pBuffer;
    uint64_t unk7B8;
    uint64_t unk7C0;
    uint64_t listQuestLog_m_item;
    uint64_t listQuestLog_m_pkNext;
    uint64_t listObjectives_pBuffer;
    uint64_t unk7E0;
    uint64_t unk7E8;
    uint64_t unk7F0;
    uint64_t unk7F8;
    uint64_t unk800;
    uint64_t QuestTargets_pTerminator;
    uint64_t unk810;
    uint64_t QuestTargets_pTable;
    FormIDMap CurrentSayOnceInfosMap;
    bool HasSaidTopicInfo(const TESForm* a_form);
};

bool PlayerCharacter::HasSaidTopicInfo(const TESForm* a_form)
{
    CurrentSayOnceInfosMapLock.Lock();
    bool result;
    if (a_form) {
        const uint32_t key = a_form->formID;
        uint32_t hash;
        BSCRC32_GenerateCRC_2(&hash, key, 0);
        FormIDEntry* found = 0;
        FormIDEntry* entries = CurrentSayOnceInfosMap.entries;
        if (entries) {
            FormIDEntry* entry = &entries[hash & (CurrentSayOnceInfosMap.capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != CurrentSayOnceInfosMap.sentinel);
            }
        }
        result = found != 0;
    } else {
        result = false;
    }
    CurrentSayOnceInfosMapLock.Unlock();
    return result;
}
}   // namespace ns_PlayerCharacter_HasSaidTopicInfo

// @f4 0x140eb82a0  game/ai/PlayerCharacter.cpp:14814
namespace ns_PlayerCharacter_UpdateTopicInfoSayOnce {
class TESForm
{
public:
    static TESForm* GetFormByNumericID(unsigned int auiFormID);
    char pad00[0x1a];
    unsigned char cFormType;
};

struct TESGlobal
{
    char pad00[0x30];
    float fValue;
};

class TESTopicInfo : public TESForm
{
public:
    char pad1b[0x28 - 0x1b];
    TESGlobal* pData;
    char pad30[0x46 - 0x30];
    unsigned short usResetHours;
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned int auiData, unsigned int auiSeed);
}

struct SayOnceTimeStampStruct
{
    unsigned int uiDate;
    float fHour;
    SayOnceTimeStampStruct() : uiDate(0), fHour(0.0f) {}
};

struct SayOnceEntry
{
    unsigned int uiKey;
    SayOnceTimeStampStruct kValue;
    SayOnceEntry* pNext;
};

class BSTHashMap_SayOnce
{
public:
    typedef SayOnceEntry Entry;
    struct iterator
    {
        Entry* pEntry;
        Entry* pEnd;
        static bool IsEmptySlot(const Entry* e, const Entry* end) { return e < end && !e->pNext; }
        iterator() : pEntry(0), pEnd(0) {}
        iterator(Entry* e, Entry* end) : pEntry(e), pEnd(end) {}
        iterator& operator++()
        {
            do
                ++pEntry;
            while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        iterator& operator=(const iterator& o)
        {
            if (this != &o)
            {
                pEntry = o.pEntry;
                pEnd = o.pEnd;
            }
            return *this;
        }
        bool operator!=(const iterator& o) const { return pEntry != o.pEntry; }
    };

    iterator begin()
    {
        Entry* pFirst = 0;
        Entry* pLast = 0;
        if (pEntries)
        {
            pFirst = pEntries;
            pLast = pEntries + uiCapacity;
            while (iterator::IsEmptySlot(pFirst, pLast))
                ++pFirst;
        }
        return iterator(pFirst, pLast);
    }
    iterator end()
    {
        iterator kEnd;
        kEnd.pEntry = kEnd.pEnd = pEntries ? pEntries + uiCapacity : 0;
        return kEnd;
    }

    iterator erase(const iterator& it)
    {
        Entry* pEntry = it.pEntry;
        Entry* pPos = pEntry;
        if (pEntry)
        {
            Entry* pNext = pEntry->pNext;
            if (pNext)
            {
                Entry* pRemoved;
                if (pNext == pSentinel)
                {
                    unsigned int uiCRC;
                    BSCRC32::GenerateCRC(uiCRC, pEntry->uiKey, 0);
                    Entry* pBucket = pEntries + (uiCRC & (uiCapacity - 1));
                    if (pBucket != pEntry)
                    {
                        while (pBucket->pNext != pEntry)
                            pBucket = pBucket->pNext;
                        pBucket->pNext = pSentinel;
                    }
                    pRemoved = pEntry;
                    ++pPos;
                }
                else
                {
                    pEntry->uiKey = pNext->uiKey;
                    pEntry->kValue = pNext->kValue;
                    pEntry->pNext = pNext->pNext;
                    pRemoved = pNext;
                    if (pNext < pEntry)
                        ++pPos;
                }
                pRemoved->pNext = 0;
                ++uiFree;
            }
            while (iterator::IsEmptySlot(pPos, it.pEnd))
                ++pPos;
        }
        iterator result;
        result.pEntry = pPos;
        result.pEnd = it.pEnd;
        return result;
    }

    char pad00[0xc];
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    Entry* pSentinel;
    char pad20[8];
    Entry* pEntries;
};

extern BSSpinLock CurrentSayOnceInfosMapLock;
extern char AIProcess_cCurrentGameDay;
extern float AIProcess_fCurrentGameHour;
extern int AIProcess_eCurrentGameMonth;
extern int AIProcess_iCurrentGameYear;

class PlayerCharacter
{
public:
    void UpdateTopicInfoSayOnce();
    char pad00[0x820];
    BSTHashMap_SayOnce CurrentSayOnceInfosMap;
};

// src: PC_PDB_2019 0x140eb82a0
void PlayerCharacter::UpdateTopicInfoSayOnce()
{
    CurrentSayOnceInfosMapLock.Lock();
    BSTHashMap_SayOnce::iterator it = CurrentSayOnceInfosMap.begin();
    int iCurMonth = AIProcess_eCurrentGameMonth;
    int iCurDay = AIProcess_cCurrentGameDay;
    int iCurYear = AIProcess_iCurrentGameYear;
    float fCurHour = AIProcess_fCurrentGameHour;
    while (it != CurrentSayOnceInfosMap.end())
    {
        SayOnceTimeStampStruct timestamp;
        unsigned int uiFormID = 0;
        if (it.pEntry)
        {
            uiFormID = it.pEntry->uiKey;
            timestamp = it.pEntry->kValue;
        }
        TESForm* pForm = TESForm::GetFormByNumericID(uiFormID);
        bool bRemove = true;
        if (pForm && pForm->cFormType == 0x4f)
        {
            TESTopicInfo* pInfo = static_cast<TESTopicInfo*>(pForm);
            float fHours = pInfo->pData ? pInfo->pData->fValue * 24.0f : (float)pInfo->usResetHours * (1.0f / 65535.0f) * 24.0f;
            timestamp.fHour += fHours;
            int iDay = timestamp.uiDate & 0x1ff;
            int iMonth = (timestamp.uiDate >> 9) & 0xf;
            int iYear = (timestamp.uiDate >> 13) & 0x3fff;
            if (timestamp.fHour > 23.0f || (iCurDay > iDay || iCurMonth > iMonth || iCurYear > iYear))
            {
                if (timestamp.fHour > 23.0f)
                {
                    timestamp.fHour -= 23.0f;
                    if (!(fCurHour >= timestamp.fHour && (iCurDay > iDay || iCurMonth > iMonth || iCurYear > iYear)))
                        bRemove = false;
                }
                else if (fCurHour > timestamp.fHour)
                    bRemove = false;
            }
            else if (!(fCurHour >= timestamp.fHour))
                bRemove = false;
        }
        if (bRemove)
            it = CurrentSayOnceInfosMap.erase(it);
        else
            ++it;
    }
    CurrentSayOnceInfosMapLock.Unlock();
}
}   // namespace ns_PlayerCharacter_UpdateTopicInfoSayOnce

// @f4 0x140eb8600  game/ai/PlayerCharacter.cpp:14686
namespace ns_PlayerCharacter_AddRepeatableSpeechChallengeTopicInfo {
struct TESTopicInfo;
struct PlayerCharacter;
struct Object3;

struct TESTopicInfo
{
    uint8_t pad0[0x14];
    int iFormID; // +0x14
};

struct PlayerCharacter
{
    uint8_t pad0[0x858];
    unsigned char m858; // +0x858
    void AddRepeatableSpeechChallengeTopicInfo(TESTopicInfo* apArg2);
};

struct Object3
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
};

struct StackObj30
{
    int m0; // +0x0
    float m4; // +0x4
};

extern float AIProcess_fCurrentGameHour;
int AIProcess_GetPackedDate(void*, void*);
unsigned char BSTScatterTableKernel_SetAt_SayOnceTimeStampStruct_NoOpPreviousValueFunctor(Object3*, void*, int, void*, void*, void*);
void* BSTScatterTableBase_Rehash_SayOnceTimeStampStruct(Object3*);
void* BSCRC32_GenerateCRC_2(void*, int, int);

void PlayerCharacter::AddRepeatableSpeechChallengeTopicInfo(TESTopicInfo* apArg2)
{
    int tmp;
    StackObj30 timestamp;
    int tmp3;
    char tmp4;
    if (apArg2 != 0)
    {
        int result;
        result = AIProcess_GetPackedDate(this, apArg2);
        int value2 = (&apArg2->iFormID)[0];
        (&timestamp.m4)[0] = AIProcess_fCurrentGameHour;
        timestamp.m0 = result;
        tmp3 = value2;
        Object3* sub = (Object3*)&m858;
        BSCRC32_GenerateCRC_2(&tmp, value2, 0);
        int value5 = tmp;
        unsigned char result3 = BSTScatterTableKernel_SetAt_SayOnceTimeStampStruct_NoOpPreviousValueFunctor(sub, sub->m20, tmp, &tmp3, &timestamp, &tmp4);
        if (result3 == 0)
        {
            unsigned char result5;
            do
            {
                BSTScatterTableBase_Rehash_SayOnceTimeStampStruct(sub);
                result5 = BSTScatterTableKernel_SetAt_SayOnceTimeStampStruct_NoOpPreviousValueFunctor(sub, sub->m20, value5, &tmp3, &timestamp, &tmp4);
            } while (result5 == 0);
        }
    }
}
}   // namespace ns_PlayerCharacter_AddRepeatableSpeechChallengeTopicInfo

// @f4 0x140eb86d0  game/ai/PlayerCharacter.cpp:14698
namespace ns_PlayerCharacter_UpdateRepeatableSpeechChallengeTopicInfo {
// Walks a table of timed form records (form ID -> date and hour stamp) and removes every record whose form is gone,
// is not of the expected type, has no active state, or whose stamp is more than a day old; expired forms are reset
// before their record is erased.

struct TESForm
{
    void* vtable;          // 0x00
    uint8_t unknown08[0x12];
    uint8_t formType;      // 0x1a

    int32_t TESTopicInfo_GetSuccessLevel();             // current state, -1 when none
    void TESTopicInfo_SetSuccessLevel(int32_t state);   // sets the state
    void TESTopicInfo_SetHasPlayerHeardAlready(bool enable);
};

TESForm* TESForm_GetFormByNumericID(uint32_t formID);
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

struct GameDate
{
    uint8_t unknown00;     // 0x00
    int8_t day;            // 0x01
    float hour;            // 0x04
    int32_t month;         // 0x08
    int32_t year;          // 0x0c
};

extern GameDate searchFunc;


struct StampEntry
{
    uint32_t formID;       // 0x00
    SayOnceTimeStampStruct stamp;       // 0x04
    StampEntry* next;      // 0x10
};

struct StampTable
{
    uint64_t unknown00;    // 0x00
    uint32_t unknown08;    // 0x08
    uint32_t capacity;     // 0x0c
    uint32_t freeCount;    // 0x10
    uint32_t freeOffset;   // 0x14
    StampEntry* sentinel;  // 0x18
    void* allocator;       // 0x20
    StampEntry* entries;   // 0x28

    StampEntry* End() { return entries ? entries + capacity : 0; }

};

struct PlayerCharacter
{
    uint8_t unknown000[0x850];
    StampTable timedForms;  // 0x850

    void PlayerCharacter_UpdateRepeatableSpeechChallengeTopicInfo();
};

// Advances to the first occupied entry at or after entry.
static inline StampEntry* SkipEmpty(StampEntry* entry, StampEntry* last)
{
    bool occupied = false;
    while (!occupied && entry < last)
    {
        if (entry->next)
            occupied = true;
        else
            ++entry;
    }
    return entry;
}

void PlayerCharacter::PlayerCharacter_UpdateRepeatableSpeechChallengeTopicInfo()
{
    StampEntry* entry = 0;
    StampEntry* last = 0;
    if (timedForms.entries)
    {
        last = timedForms.entries + timedForms.capacity;
        entry = SkipEmpty(timedForms.entries, last);
    }
    const int32_t currentMonth = searchFunc.month;
    const int32_t currentDay = searchFunc.day;
    const int32_t currentYear = searchFunc.year;
    const float currentHour = searchFunc.hour;

    while (entry != timedForms.End())
    {
        SayOnceTimeStampStruct timestamp = { 0, 0.0f };
        uint32_t formID = 0;
        if (entry)
        {
            timestamp = entry->stamp;
            formID = entry->formID;
        }

        TESForm* form = TESForm_GetFormByNumericID(formID);
        if (form && form->formType == 0x4f)
        {
            if (form->TESTopicInfo_GetSuccessLevel() != -1)
            {
                // The record stays until its stamp, pushed one day ahead, is reached by the current date and hour.
                bool expired = false;
                float expireHour = timestamp.fHour + 24.0f;
                int32_t day = timestamp.uiDate & 0x1ff;
                int32_t month = (timestamp.uiDate >> 9) & 0xf;
                int32_t year = (timestamp.uiDate >> 13) & 0x3fff;
                if (expireHour > 23.0f || currentDay > day || currentMonth > month || currentYear > year)
                {
                    if (!(expireHour > 23.0f))
                    {
                        if (!(currentHour > expireHour))
                            expired = true;
                    }
                    else
                    {
                        expireHour -= 23.0f;
                        if (currentHour >= expireHour && (currentDay > day || currentMonth > month || currentYear > year))
                            expired = true;
                    }
                }
                else if (currentHour >= expireHour)
                {
                    expired = true;
                }
                if (!expired)
                {
                    do
                        ++entry;
                    while (entry < last && !entry->next);
                    continue;
                }
            }
            form->TESTopicInfo_SetSuccessLevel(CC_SUCCESS_NONE);
            form->TESTopicInfo_SetHasPlayerHeardAlready(false);
        }
        if (entry)
        {
            if (entry->next)
            {
                StampEntry* freed;
                if (entry->next == timedForms.sentinel)
                {
                    uint32_t hash;
                    BSCRC32_GenerateCRC_2(&hash, entry->formID, 0);
                    StampEntry* link = &timedForms.entries[hash & (timedForms.capacity - 1)];
                    if (link != entry)
                    {
                        while (link->next != entry)
                            link = link->next;
                        link->next = timedForms.sentinel;
                    }
                    freed = entry;
                    ++entry;
                }
                else
                {
                    freed = entry->next;
                    entry->formID = freed->formID;
                    entry->stamp = freed->stamp;
                    entry->next = freed->next;
                    if (freed < entry)
                        ++entry;
                }
                freed->next = 0;
                ++timedForms.freeCount;
            }
            entry = SkipEmpty(entry, last);
        }
    }
}
}   // namespace ns_PlayerCharacter_UpdateRepeatableSpeechChallengeTopicInfo

// @f4 0x140eb89a0  game/ai/PlayerCharacter.cpp:14776
namespace ns_PlayerCharacter_AddRumorInfo {
class TESTopicInfo;

class PlayerCharacter
{
public:
    void AddRumorInfo(TESTopicInfo* apInfo);
};

struct LocalTESTopicInfo
{
    uint8_t pad00[0x14];
    uint32_t infoId;
};

struct RumorArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// src: PC_PDB_2019 0x140eb89a0
void PlayerCharacter::AddRumorInfo(TESTopicInfo* apInfo)
{
    if (apInfo != nullptr) {
        RumorArray* array = (RumorArray*)(this + 0x9d8);
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
        uint32_t value = ((LocalTESTopicInfo*)apInfo)->infoId;
        uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 4);
        uint32_t* slot = (uint32_t*)array->allocator.data + index;
        if (slot != nullptr) {
            *slot = value;
        }
    }
}
}   // namespace ns_PlayerCharacter_AddRumorInfo

// @f4 0x140eb8a10  game/ai/PlayerCharacter.cpp:14783
class MovementHandlerArbiter;

// src: RTTI (slot 17 of MovementHandlerArbiter's vtable); the function's name is not known. Resets the 32-bit value at
// +0x9e8 when the pointer at +0x9d8 is set.
void PlayerCharacter_ClearRumorInfos(MovementHandlerArbiter* object)
{
    char* bytes = reinterpret_cast<char*>(object);
    if (*reinterpret_cast<void**>(bytes + 0x9d8)) {
        *reinterpret_cast<unsigned int*>(bytes + 0x9e8) = 0;
    }
}

// @f4 0x140eb8a30  game/ai/PlayerCharacter.cpp:14789
namespace ns_PlayerCharacter_HasRumorInfo {


template <typename T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    const T* Data() const { return static_cast<const T*>(data); }
    int GetIndex(const T& rItem) const {
        int index = -1;
        for (uint32_t i = 0; i < size && index == -1; ++i) {
            if (Data()[i] == rItem) {
                index = static_cast<int>(i);
            }
        }
        return index;
    }
};

class PlayerCharacter {
public:
    bool HasRumorInfo(TESTopicInfo* apInfo) const;

    uint8_t unk000[0x9d8];
    BSTArray<uint32_t> RumorTopicInfoList;
};

// src: PC_PDB_2019 0x140eb8a30
bool PlayerCharacter::HasRumorInfo(TESTopicInfo* apInfo) const
{
    return apInfo && RumorTopicInfoList.GetIndex(apInfo->GetFormID()) != -1;
}
}   // namespace ns_PlayerCharacter_HasRumorInfo

// @f4 0x140eb8a80  game/ai/PlayerCharacter.cpp:16710
namespace ns_PlayerCharacter_CopyTintingDataFrom {
struct Member;

void BGSCharacterTint_Entries_CopyFrom(Member* member);

struct PlayerCharacter
{
    void PlayerCharacter_CopyTintingDataFrom();

    uint8_t unk00[0xD00];
    Member* pTintingData; // 0xD00
};

// Forwards to the member.
void PlayerCharacter::PlayerCharacter_CopyTintingDataFrom()
{
    BGSCharacterTint_Entries_CopyFrom(pTintingData);
}
}   // namespace ns_PlayerCharacter_CopyTintingDataFrom

// @f4 0x140eb8aa0  game/ai/PlayerCharacter.cpp:16716
namespace ns_PlayerCharacter_FreeTintingData {
// PlayerCharacter_FreeTintingData: passes the call on to the object held at +0xD00.
// src: reasoned (name unknown)
struct Entries {
    uint64_t unk00;  // 00

    void BGSCharacterTint_Entries_Clear();
};

struct PlayerCharacter {
    uint64_t unk00;  // 00
    uint64_t SourceFiles;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t pParentCell;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t data_pObjectReference;  // E0
    uint64_t unkE8;  // E8
    uint64_t pLoadedData;  // F0
    uint64_t pInventoryList;  // F8
    uint64_t spExtraList;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t pPostUpdateDispelList;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t pEditorLocForm;  // 2F0
    uint64_t pEditorLocation;  // 2F8
    uint64_t pCurrentProcess;  // 300
    uint64_t pActorMover;  // 308
    uint64_t pSpeakingAnimArchType;  // 310
    uint64_t spMovementController;  // 318
    uint64_t pInitialPackage;  // 320
    uint64_t pCombatController;  // 328
    uint64_t pVendorFaction;  // 330
    uint64_t AVStorage_BaseValuesA_pBuffer;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t AVStorage_ModifiersA_pBuffer;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t AVStorage_AVLock;  // 368
    uint64_t pExclusiveBranch;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t unk390;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t unk3B0;  // 3B0
    uint64_t AddedSpellsA_ExtendedBuffer_Core_Buffer;  // 3B8
    uint64_t unk3C0;  // 3C0
    uint64_t unk3C8;  // 3C8
    uint64_t unk3D0;  // 3D0
    uint64_t unk3D8;  // 3D8
    uint64_t unk3E0;  // 3E0
    uint64_t unk3E8;  // 3E8
    uint64_t unk3F0;  // 3F0
    uint64_t unk3F8;  // 3F8
    uint64_t unk400;  // 400
    uint64_t pCastPowerItems;  // 408
    uint64_t pSelectedPower;  // 410
    uint64_t pRace;  // 418
    uint64_t pPerks;  // 420
    uint64_t spBiped;  // 428
    uint64_t unk430;  // 430
    uint64_t unk438;  // 438
    uint64_t unk440;  // 440
    uint64_t unk448;  // 448
    uint64_t unk450;  // 450
    uint64_t unk458;  // 458
    uint64_t unk460;  // 460
    uint64_t unk468;  // 468
    uint64_t unk470;  // 470
    uint64_t unk478;  // 478
    uint64_t unk480;  // 480
    uint64_t unk488;  // 488
    uint64_t unk490;  // 490
    uint64_t unk498;  // 498
    uint64_t unk4A0;  // 4A0
    uint64_t unk4A8;  // 4A8
    uint64_t unk4B0;  // 4B0
    uint64_t unk4B8;  // 4B8
    uint64_t unk4C0;  // 4C0
    uint64_t unk4C8;  // 4C8
    uint64_t unk4D0;  // 4D0
    uint64_t unk4D8;  // 4D8
    uint64_t unk4E0;  // 4E0
    uint64_t unk4E8;  // 4E8
    uint64_t unk4F0;  // 4F0
    uint64_t unk4F8;  // 4F8
    uint64_t unk500;  // 500
    uint64_t unk508;  // 508
    uint64_t unk510;  // 510
    uint64_t unk518;  // 518
    uint64_t unk520;  // 520
    uint64_t unk528;  // 528
    uint64_t unk530;  // 530
    uint64_t unk538;  // 538
    uint64_t unk540;  // 540
    uint64_t unk548;  // 548
    uint64_t unk550;  // 550
    uint64_t unk558;  // 558
    uint64_t unk560;  // 560
    uint64_t unk568;  // 568
    uint64_t unk570;  // 570
    uint64_t unk578;  // 578
    uint64_t unk580;  // 580
    uint64_t unk588;  // 588
    uint64_t unk590;  // 590
    uint64_t unk598;  // 598
    uint64_t unk5A0;  // 5A0
    uint64_t unk5A8;  // 5A8
    uint64_t unk5B0;  // 5B0
    uint64_t unk5B8;  // 5B8
    uint64_t unk5C0;  // 5C0
    uint64_t unk5C8;  // 5C8
    uint64_t mLock;  // 5D0
    uint64_t pSinksA_pBuffer;  // 5D8
    uint64_t unk5E0;  // 5E0
    uint64_t unk5E8;  // 5E8
    uint64_t pPendingRegistersA_pBuffer;  // 5F0
    uint64_t unk5F8;  // 5F8
    uint64_t unk600;  // 600
    uint64_t pPendingUnregistersA_pBuffer;  // 608
    uint64_t unk610;  // 610
    uint64_t unk618;  // 618
    uint64_t unk620;  // 620
    uint64_t ActorToDisplayOnHUDLock;  // 628
    uint64_t QuestTargetLock;  // 630
    uint64_t unk638;  // 638
    uint64_t unk640;  // 640
    uint64_t unk648;  // 648
    uint64_t CrimeGoldMap_pTerminator;  // 650
    uint64_t unk658;  // 658
    uint64_t CrimeGoldMap_pTable;  // 660
    uint64_t unk668;  // 668
    uint64_t unk670;  // 670
    uint64_t unk678;  // 678
    uint64_t StolenItemValueMap_pTerminator;  // 680
    uint64_t unk688;  // 688
    uint64_t StolenItemValueMap_pTable;  // 690
    uint64_t unk698;  // 698
    uint64_t unk6A0;  // 6A0
    uint64_t unk6A8;  // 6A8
    uint64_t unk6B0;  // 6B0
    uint64_t unk6B8;  // 6B8
    uint64_t unk6C0;  // 6C0
    uint64_t unk6C8;  // 6C8
    uint64_t unk6D0;  // 6D0
    uint64_t unk6D8;  // 6D8
    uint64_t FactionOwnerFriendsMap_pTerminator;  // 6E0
    uint64_t unk6E8;  // 6E8
    uint64_t FactionOwnerFriendsMap_pTable;  // 6F0
    uint64_t unk6F8;  // 6F8
    uint64_t unk700;  // 700
    uint64_t unk708;  // 708
    uint64_t unk710;  // 710
    uint64_t unk718;  // 718
    uint64_t unk720;  // 720
    uint64_t unk728;  // 728
    uint64_t unk730;  // 730
    uint64_t CurrentMapMarkers_pBuffer;  // 738
    uint64_t unk740;  // 740
    uint64_t unk748;  // 748
    uint64_t VelocityArray_pBuffer;  // 750
    uint64_t unk758;  // 758
    uint64_t unk760;  // 760
    uint64_t RunesCast_pBuffer;  // 768
    uint64_t unk770;  // 770
    uint64_t unk778;  // 778
    uint64_t pAnimationImageSpaceModifierA_pBuffer;  // 780
    uint64_t unk788;  // 788
    uint64_t unk790;  // 790
    uint64_t pAnimationImageSpaceInstanceA_pBuffer;  // 798
    uint64_t unk7A0;  // 7A0
    uint64_t unk7A8;  // 7A8
    uint64_t PlayerLights_pBuffer;  // 7B0
    uint64_t unk7B8;  // 7B8
    uint64_t unk7C0;  // 7C0
    uint64_t listQuestLog_m_item;  // 7C8
    uint64_t listQuestLog_m_pkNext;  // 7D0
    uint64_t listObjectives_pBuffer;  // 7D8
    uint64_t unk7E0;  // 7E0
    uint64_t unk7E8;  // 7E8
    uint64_t unk7F0;  // 7F0
    uint64_t unk7F8;  // 7F8
    uint64_t unk800;  // 800
    uint64_t QuestTargets_pTerminator;  // 808
    uint64_t unk810;  // 810
    uint64_t QuestTargets_pTable;  // 818
    uint64_t unk820;  // 820
    uint64_t unk828;  // 828
    uint64_t unk830;  // 830
    uint64_t CurrentSayOnceInfosMap_pTerminator;  // 838
    uint64_t unk840;  // 840
    uint64_t CurrentSayOnceInfosMap_pTable;  // 848
    uint64_t unk850;  // 850
    uint64_t unk858;  // 858
    uint64_t unk860;  // 860
    uint64_t CurrentSpeechRepeatMap_pTerminator;  // 868
    uint64_t unk870;  // 870
    uint64_t CurrentSpeechRepeatMap_pTable;  // 878
    uint64_t unk880;  // 880
    uint64_t DroppedRefList_m_pkNext;  // 888
    uint64_t unk890;  // 890
    uint64_t unk898;  // 898
    uint64_t RandomDoorSpaceMap_m_ppkHashTable;  // 8A0
    uint64_t unk8A8;  // 8A8
    uint64_t pCachedWorldspace;  // 8B0
    uint64_t unk8B8;  // 8B8
    uint64_t unk8C0;  // 8C0
    uint64_t unk8C8;  // 8C8
    uint64_t PipboyAnimSubGraph_ExtendedBuffer_Core_Buffer;  // 8D0
    uint64_t unk8D8;  // 8D8
    uint64_t unk8E0;  // 8E0
    uint64_t kQueuedTargetLoc_pWorld;  // 8E8
    uint64_t kQueuedTargetLoc_pInterior;  // 8F0
    uint64_t kQueuedTargetLoc_pTransitionTel;  // 8F8
    uint64_t unk900;  // 900
    uint64_t unk908;  // 908
    uint64_t unk910;  // 910
    uint64_t kQueuedTargetLoc_pWalkThroughDoor;  // 918
    uint64_t kQueuedTargetLoc_pfnArrivalFunc;  // 920
    uint64_t kQueuedTargetLoc_iArrivalFuncData;  // 928
    uint64_t unk930;  // 930
    uint64_t unk938;  // 938
    uint64_t unk940;  // 940
    uint64_t QueuedFlightLoc_pWorld;  // 948
    uint64_t QueuedFlightLoc_pInterior;  // 950
    uint64_t QueuedFlightLoc_pTransitionTel;  // 958
    uint64_t unk960;  // 960
    uint64_t unk968;  // 968
    uint64_t unk970;  // 970
    uint64_t QueuedFlightLoc_pWalkThroughDoor;  // 978
    uint64_t QueuedFlightLoc_pfnArrivalFunc;  // 980
    uint64_t QueuedFlightLoc_iArrivalFuncData;  // 988
    uint64_t unk990;  // 990
    uint64_t unk998;  // 998
    uint64_t unk9A0;  // 9A0
    uint64_t unk9A8;  // 9A8
    uint64_t unk9B0;  // 9B0
    uint64_t unk9B8;  // 9B8
    uint64_t pFlightMountPathingSolution;  // 9C0
    uint64_t pFlightMountPreloadCell;  // 9C8
    uint64_t MagicFailureSound;  // 9D0
    uint64_t RumorTopicInfoList_pBuffer;  // 9D8
    uint64_t unk9E0;  // 9E0
    uint64_t unk9E8;  // 9E8
    uint64_t unk9F0;  // 9F0
    uint64_t pClosestConversation;  // 9F8
    uint64_t pAIConversationRunning;  // A00
    uint64_t unkA08;  // A08
    uint64_t unkA10;  // A10
    uint64_t unkA18;  // A18
    uint64_t spIronsightsDOFInstance;  // A20
    uint64_t pCurrentPrisonFaction;  // A28
    uint64_t unkA30;  // A30
    uint64_t spAutoAimDebugSphere;  // A38
    uint64_t pCurrHolotape;  // A40
    uint64_t soundHand;  // A48
    uint64_t unkA50;  // A50
    uint64_t unkA58;  // A58
    uint64_t unkA60;  // A60
    uint64_t unkA68;  // A68
    uint64_t unkA70;  // A70
    uint64_t unkA78;  // A78
    uint64_t unkA80;  // A80
    uint64_t unkA88;  // A88
    uint64_t unkA90;  // A90
    uint64_t unkA98;  // A98
    uint64_t unkAA0;  // AA0
    uint64_t unkAA8;  // AA8
    uint64_t unkAB0;  // AB0
    uint64_t unkAB8;  // AB8
    uint64_t unkAC0;  // AC0
    uint64_t unkAC8;  // AC8
    uint64_t unkAD0;  // AD0
    uint64_t unkAD8;  // AD8
    uint64_t unkAE0;  // AE0
    uint64_t unkAE8;  // AE8
    uint64_t unkAF0;  // AF0
    uint64_t unkAF8;  // AF8
    uint64_t unkB00;  // B00
    uint64_t unkB08;  // B08
    uint64_t unkB10;  // B10
    uint64_t unkB18;  // B18
    uint64_t unkB20;  // B20
    uint64_t PlayerCurrentCommandType_OptionalValue;  // B28
    uint64_t PlayerCurrentCommandType_DataLock;  // B30
    uint64_t GrabSpringA_pBuffer;  // B38
    uint64_t unkB40;  // B40
    uint64_t unkB48;  // B48
    uint64_t unkB50;  // B50
    uint64_t unkB58;  // B58
    uint64_t unkB60;  // B60
    uint64_t unkB68;  // B68
    uint64_t sp1stPersonBipedAnim;  // B70
    uint64_t sp1stPerson3D;  // B78
    uint64_t p1stPersonTorso;  // B80
    uint64_t p1stPersonEye;  // B88
    uint64_t unkB90;  // B90
    uint64_t unkB98;  // B98
    uint64_t unkBA0;  // BA0
    uint64_t unkBA8;  // BA8
    uint64_t unkBB0;  // BB0
    uint64_t unkBB8;  // BB8
    uint64_t unkBC0;  // BC0
    uint64_t pPlayerMarkerPath;  // BC8
    uint64_t unkBD0;  // BD0
    uint64_t pDefaultClass;  // BD8
    uint64_t unkBE0;  // BE0
    uint64_t unkBE8;  // BE8
    uint64_t unkBF0;  // BF0
    uint64_t unkBF8;  // BF8
    uint64_t pPendingPoison;  // C00
    uint64_t iLastPlayingTimeUpdate;  // C08
    uint64_t iTotalPlayingTime;  // C10
    uint64_t unkC18;  // C18
    uint64_t pLastKnownGoodLocation;  // C20
    uint64_t sp1stPersonLight;  // C28
    uint64_t sp3rdPersonLight;  // C30
    uint64_t spPipboyLight;  // C38
    uint64_t spNiPipboyLight;  // C40
    uint64_t unkC48;  // C48
    uint64_t unkC50;  // C50
    uint64_t hAutoAimActor_OptionalValue;  // C58
    uint64_t hAutoAimActor_DataLock;  // C60
    uint64_t unkC68;  // C68
    uint64_t spTargeted3D;  // C70
    uint64_t pCombatGroup;  // C78
    uint64_t ActorsToDisplayOnTheHUDArray_pBuffer;  // C80
    uint64_t unkC88;  // C88
    uint64_t unkC90;  // C90
    uint64_t LastOneHandItemArray_pBuffer;  // C98
    uint64_t unkCA0;  // CA0
    uint64_t unkCA8;  // CA8
    uint64_t unkCB0;  // CB0
    uint64_t unkCB8;  // CB8
    uint64_t unkCC0;  // CC0
    uint64_t pCurrentLocation;  // CC8
    uint64_t unkCD0;  // CD0
    uint64_t unkCD8;  // CD8
    uint64_t unkCE0;  // CE0
    uint64_t unkCE8;  // CE8
    uint64_t unkCF0;  // CF0
    uint64_t pResistArrestCrime;  // CF8
    Entries* inner;  // D00

    void PlayerCharacter_FreeTintingData();
};

void PlayerCharacter::PlayerCharacter_FreeTintingData()
{
    inner->BGSCharacterTint_Entries_Clear();
}
}   // namespace ns_PlayerCharacter_FreeTintingData

// @f4 0x140eb8ac0  game/ai/PlayerCharacter.cpp:16725
namespace ns_PlayerCharacter_SetTintingData {

namespace BGSCharacterTint
{
namespace Template
{
// src: PC_PDB_2019 0x1402a4980
class Groups;
}

// src: PC_PDB_2019 0x1402a4980
class Entries
{
public:
    // src: PC_PDB_2019 0x1402a4980
    void SetEntryData(const Template::Groups& arGroups, unsigned short ausID, float afValue,
        unsigned int auiColor);
};
}

struct FaceRelatedData
{
    BGSCharacterTint::Template::Groups* pTintingTemplate;
};

struct TESRace
{
    char unk00[0x698];
    FaceRelatedData* faceData[2];

    BGSCharacterTint::Template::Groups* GetTintGroups(SEX aeSex) const
    {
        return faceData[aeSex] ? faceData[aeSex]->pTintingTemplate : 0;
    }
};

// src: PC_PDB_2019 0x140d74610
class Actor
{
public:
    SEX GetSex() const;  // src: PC_PDB_2019 0x140d74610
};

// src: PC_PDB_2019 0x140eb8ac0
class PlayerCharacter : public Actor
{
public:
    void SetTintingData(unsigned short ausID, float afValue, unsigned int auiColor);

    char unk00[0xd00];
    BGSCharacterTint::Entries* pTintingData;
    char unkd08[8];
    TESRace* pCharGenRace;
};

// src: PC_PDB_2019 0x140eb8ac0
void PlayerCharacter::SetTintingData(unsigned short ausID, float afValue, unsigned int auiColor)
{
    if (pCharGenRace)
    {
        BGSCharacterTint::Template::Groups* groups = pCharGenRace->GetTintGroups(GetSex());
        if (groups)
            pTintingData->SetEntryData(*groups, ausID, afValue, auiColor);
    }
}
}   // namespace ns_PlayerCharacter_SetTintingData

// @f4 0x140eb8b40  game/ai/PlayerCharacter.cpp:15023
namespace ns_PlayerCharacter_RefreshMagicForUI {
// The process-wide manager pointer.  src: reasoned name
extern "C" void* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;

// Returns the current console object.  src: traced callee
extern "C" void* InterfaceStrings_QConsole();
// Tests the manager against the console object.  src: traced callee
extern "C" bool UI_GetMenuOpen_BSFixedString(void* manager, void* object);
// Applies a float value to the sub-object.  src: traced callee
extern "C" void MagicTarget_UpdateTarget(void* object, float value);

// The manager layout; only the count at +0x1e0 is read.  src: reasoned name
struct Manager {
    uint8_t m_pad00[0x1e0];
    uint32_t m_count1e0;  // +0x1e0
};

// The owner object; only the flag at +0xb6c is read.  src: reasoned name
struct PlayerCharacter {
    uint8_t m_pad00[0xb6c];
    uint32_t uiSleepSeconds;  // +0xb6c
    void RefreshMagicForUI();
};

// src: reasoned name — refreshes the owner's sub-object when the manager allows.
void PlayerCharacter::RefreshMagicForUI()
{
    Manager* manager = (Manager*)BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;

    if (manager->m_count1e0 > 0)
    {
        if (uiSleepSeconds != 0)
            return;

        if (UI_GetMenuOpen_BSFixedString(manager, InterfaceStrings_QConsole()))
            return;

        MagicTarget_UpdateTarget((char*)this + 0x110, 0.0f);
    }
}
}   // namespace ns_PlayerCharacter_RefreshMagicForUI

// @f4 0x140eb8ba0  game/ai/PlayerCharacter.cpp:6611
namespace ns_PlayerCharacter_SetPerkCount {
class PlayerCharacter;
extern "C" void* BSTSingletonSDMBase_pinstanceS_PerkPointIncreaseEvent;
extern "C" void* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern "C" char BSTSingletonSDMOpStaticBuffer_cBuffer_PerkPointIncreaseEvent;
extern "C" void* BSTGlobalEvent_EventSource_PerkPointIncreaseEvent_ctor(void* a, void* b);
extern "C" void BSTEventSource_PerkPointIncreaseEvent_Notify(void* a, void* b);

extern "C" void PlayerCharacter_SetPerkCount(PlayerCharacter* self, uint8_t value)
{
    *(reinterpret_cast<uint8_t*>(self) + 0xCF1) = value;
    void* p = BSTSingletonSDMBase_pinstanceS_PerkPointIncreaseEvent;
    uint8_t local = value;
    if (p == nullptr) {
        p = BSTGlobalEvent_EventSource_PerkPointIncreaseEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_PerkPointIncreaseEvent, reinterpret_cast<uint8_t*>(BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer) + 0x10);
        BSTSingletonSDMBase_pinstanceS_PerkPointIncreaseEvent = p;
    }
    BSTEventSource_PerkPointIncreaseEvent_Notify(reinterpret_cast<uint8_t*>(p) + 0x10, &local);
}
}   // namespace ns_PlayerCharacter_SetPerkCount

// @f4 0x140eb8c00  game/ai/PlayerCharacter.cpp:16736
namespace ns_PlayerCharacter_GetChallengeTestInfo {
struct Form;
Form* TESForm_GetFormByNumericID(uint32_t formId);

struct PlayerCharacter {
    uint8_t objectState[0x9f0];
    uint32_t TestChallangeInfoID;

    Form* PlayerCharacter_GetChallengeTestInfo() const;
};

Form* PlayerCharacter::PlayerCharacter_GetChallengeTestInfo() const
{
    const uint32_t formId = TestChallangeInfoID;
    return formId ? TESForm_GetFormByNumericID(formId) : nullptr;
}
}   // namespace ns_PlayerCharacter_GetChallengeTestInfo

// @f4 0x140eb8c20  game/ai/PlayerCharacter.cpp:16747
namespace ns_PlayerCharacter_SetChallengeTestInfo {
struct TESTopicInfo;
struct PlayerCharacter;

struct TESTopicInfo
{
	char pad00[0x14];
	unsigned int iFormID;
};

struct PlayerCharacter
{
	char pad00[0x9f0];
	unsigned int TestChallangeInfoID;
	char pad9f4[0x40d];
	unsigned char ue01;
    void SetChallengeTestInfo(TESTopicInfo* apArg1);
};

void PlayerCharacter::SetChallengeTestInfo(TESTopicInfo* apInfo)
{
	if (apInfo)
	{
	unsigned int u142 = apInfo->iFormID;
	ue01 = ue01 & 0xef;
	TestChallangeInfoID = u142;
	return;
	}
	ue01 = ue01 & 0xef;
	TestChallangeInfoID = 0;
}
}   // namespace ns_PlayerCharacter_SetChallengeTestInfo

// @f4 0x140eb8df0  game/ai/PlayerCharacter.cpp:15243
namespace ns_PlayerCharacter_CanSaveOnPause {
// The float getter.  src: traced callee
extern "C" float Actor_GetHealthPercentage(void* p);

// The comparison threshold.  src: reasoned name
extern "C" float fPlayerHealthSaveOnPauseLimit_uValue_str;

// The object's virtual table; slot 254 is the predicate.  src: reasoned name
struct SelfVTable {
    void* m_pad000[254];
    bool (*m_pMethod254)(void* self);   // +0x7f0
};

// The object.  src: reasoned name
struct PlayerCharacter {
    SelfVTable* m_pVTable;   // +0x00
    bool CanSaveOnPause();
};

// Returns true when the object is active and its value exceeds the threshold.
bool PlayerCharacter::CanSaveOnPause()
{
    if (!m_pVTable->m_pMethod254(this))
    {
        float threshold = fPlayerHealthSaveOnPauseLimit_uValue_str;
        float value = Actor_GetHealthPercentage(this);
        if (value > threshold)
            return true;
    }

    return false;
}
}   // namespace ns_PlayerCharacter_CanSaveOnPause

// @f4 0x140eb8e40  game/ai/PlayerCharacter.cpp:15335
namespace ns_PlayerCharacter_StartPowerAttackCoolDown {
// Starts the power attack cooldown: the timer takes the cooldown setting's value.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

extern float fPowerAttackCoolDownTime_uValue_str;   // the cooldown setting's value

// src: RTTI (PlayerCharacter); powerAttackTimer after CommonLibF4 PlayerCharacter.h
class PlayerCharacter
{
public:
    virtual ~PlayerCharacter();
    void StartPowerAttackCoolDown();

    unsigned char unknown008[0xB94];
    float powerAttackTimer;   // B9C
};

void PlayerCharacter::StartPowerAttackCoolDown()
{
    powerAttackTimer = fPowerAttackCoolDownTime_uValue_str;
}
}   // namespace ns_PlayerCharacter_StartPowerAttackCoolDown

// @f4 0x140eb8e60  game/ai/PlayerCharacter.cpp:15342
namespace ns_PlayerCharacter_IsPowerAttackCoolingDown {
// Whether the power attack is cooling down: its timer is above zero.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (PlayerCharacter); powerAttackTimer after CommonLibF4 PlayerCharacter.h
class PlayerCharacter
{
public:
    virtual ~PlayerCharacter();
    bool IsPowerAttackCoolingDown() const;

    unsigned char unknown008[0xB94];
    float powerAttackTimer;   // B9C
};

bool PlayerCharacter::IsPowerAttackCoolingDown() const
{
    return !(powerAttackTimer <= 0.0f);
}
}   // namespace ns_PlayerCharacter_IsPowerAttackCoolingDown

// @f4 0x140eb8e80  game/ai/PlayerCharacter.cpp:15355
namespace ns_PlayerCharacter_AddWornItem {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once
extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: modding community (BSIntrusiveRefCounted: the reference count first)
struct ExtraDataList {
    volatile long refCount;  // 00
};
void ExtraDataList_dtor(ExtraDataList* data) throw();  // the data's destructor

// src: modding community (BSTSmartPointer: copying takes a reference, the last release destroys and frees it)
struct PlayerSharedPointer {
    ExtraDataList* object;

    PlayerSharedPointer(const PlayerSharedPointer& other) throw() : object(other.object)
    {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
    }
    ~PlayerSharedPointer() throw()
    {
        ExtraDataList* released = object;
        if (released && _InterlockedDecrement(&released->refCount) == 0) {
            ExtraDataList_dtor(released);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(released, false);
        }
    }
};

// src: reasoned layout from this function: the form (type byte at +0x1A, a kind byte at +0x2CF)
struct PlayerItemForm {
    uint8_t unk000[0x1a];
    uint8_t formType;    // 1A
    uint8_t unk01B[0x2b4];
    uint8_t kind;        // 2CF
};

// src: RTTI (.?AVPlayerCharacter@@); fields from this function
class TESObjectWEAP;
struct PlayerCharacter {
    uint8_t unk000[0xda0];
    TESObjectWEAP* pLastUsedThrownWeapon;   // DA0 (cleared for kinds 10 and 11 of type 0x2B)
};

bool Actor_AddWornItem(PlayerCharacter* player, PlayerItemForm* form, PlayerSharedPointer data, void* extra,
                   bool flag, uint32_t count) throw();  // the base class's handler

// src: RTTI (slot 111 of PlayerCharacter's vtable); the function's name is not known. Clears +0xDA0 for a type-0x2B
// form of kind 10 or 11, then hands everything to the base class's handler.
bool PlayerCharacter_AddWornItem(PlayerCharacter* player, PlayerItemForm* apObject, PlayerSharedPointer aspExtra, void* aiNumber,
                   bool abForceEquip, uint32_t aEquipIndex)
{
    if (player->pLastUsedThrownWeapon && apObject->formType == 0x2b && static_cast<uint8_t>(apObject->kind - 10) <= 1) {
        player->pLastUsedThrownWeapon = 0;
    }
    return Actor_AddWornItem(player, apObject, aspExtra, aiNumber, abForceEquip, aEquipIndex);
}
}   // namespace ns_PlayerCharacter_AddWornItem

// @f4 0x140eb8f40  game/ai/PlayerCharacter.cpp:15365
namespace ns_PlayerCharacter_WornArmorChanged {
// Worn armor changed: when the player has an inventory list, its cached weight is marked for recount and the change is handled as on any reference.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (BGSInventoryList)
class BGSInventoryList
{
public:
    void SetCachedWeightDirty();   // marks the cached weight for recount
};

// src: RTTI (TESObjectREFR); inventoryList after CommonLibF4 TESObjectREFRs.h
class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();
    void GetWeightInContainer();   // the reference's own handling

    unsigned char unknown008[0xF0];
    BGSInventoryList* inventoryList;   // 0F8
};

// src: RTTI (PlayerCharacter; bases Actor, TESObjectREFR)
class PlayerCharacter : public TESObjectREFR
{
public:
    void WornArmorChanged();
};

void PlayerCharacter::WornArmorChanged()
{
    if (inventoryList)
    {
        inventoryList->SetCachedWeightDirty();
        TESObjectREFR::GetWeightInContainer();
    }
}
}   // namespace ns_PlayerCharacter_WornArmorChanged

// @f4 0x140eb8f80  game/ai/PlayerCharacter.cpp:13086
namespace ns_PlayerCharacter_ClearPrison {
class PlayerCharacter;

class PlayerCharacter
{

public:
	virtual void V0();
	virtual void GetFormComponentType();
	virtual void InitializeDataComponent();
	virtual void ClearDataComponent();
	virtual void InitComponent();
	virtual void V5();
	virtual void V6();
	virtual void InitializeData();
	virtual void ClearData();
	virtual void Load();
	virtual void LoadPartial();
	virtual void LoadEdit();
	virtual void CreateDuplicateForm();
	virtual void AddChange();
	virtual void RemoveChange();
	virtual void FindInFileFast();
	virtual void CheckSaveGame();
	virtual void SaveGame();
	virtual void LoadGame();
	virtual void InitLoadGame();
	virtual void FinishLoadGame();
	virtual void Revert();
	virtual void InitItemImpl();
	virtual void GetRevertFile();
	virtual void GetDescriptionOwnerFile();
	virtual void GetSavedFormType();
	virtual void GetFormDetailedString();
	virtual void GetKnown();
	virtual void GetRandomAnim();
	virtual void GetPlayable();
	virtual void IsHeadingMarker();
	virtual void IsHeadtrackMarker();
	virtual void GetDangerous();
	virtual void QHasCurrents();
	virtual void GetObstacle();
	virtual void QIsLODLandObject();
	virtual void GetOnLocalMap();
	virtual void GetMustUpdate();
	virtual void SetOnLocalMap();
	virtual void GetIgnoredBySandbox();
	virtual void SetDelete();
	virtual void SetAltered();
	virtual void SaveObjectBound();
	virtual void LoadObjectBound();
	virtual void SavePreviewTransform();
	virtual void LoadPreviewTransform();
	virtual void IsBoundObject();
	virtual void IsObject();
	virtual void IsMagicItem();
	virtual void IsWater();
	virtual void V50();
	virtual void V51();
	virtual void GetRefCount();
	virtual void GetTextForParsedSubTag();
	virtual void Copy();
	virtual void BelongsInGroup();
	virtual void CreateGroupData();
	virtual void GetFormEditorIDLength();
	virtual void GetFormEditorID();
	virtual void SetFormEditorID();
	virtual void IsParentForm();
	virtual void IsParentFormTree();
	virtual void IsFormTypeChild();
	virtual void LoopingActivate();
	virtual void Activate();
	virtual void SetFormID();
	virtual void GetObjectTypeName();
	virtual void QAvailableInGame();
	virtual void GetObjectTemplate();
	virtual void GetPreviewTransform();
	virtual void GetSoundTagComponent();
	virtual void GetFilledSlots();
	virtual void GetFilledSlotsImpl();
	virtual void GetDesirability();
	virtual void Predestroy();
	virtual void PreModelLoaderQueueing();
	virtual void V76();
	virtual void V77();
	virtual void IsTalking();
	virtual void ForceEditorLocation();
	virtual void Update3DPosition();
	virtual void UpdateSoundCallBack();
	virtual void SetDialoguewithPlayer();
	virtual void AddDynamicIdleCRC();
	virtual void GetPreviousDynamicIdleCRCS();
	virtual void GetFullLODRef();
	virtual void SetFullLODRef();
	virtual void GetSequencer();
	virtual void QCanUpdateSync();
	virtual void GetAllowPromoteToPersistent();
	virtual void DoesFloat();
	virtual void CheckForCurrentAliasPackage();
	virtual void GetCurrentScene();
	virtual void SetCurrentScene();
	virtual void UpdateInDialogue();
	virtual void GetExclusiveBranch();
	virtual void SetExclusiveBranch();
	virtual void StopCurrentDialogue();
	virtual void FadeCurrentDialogue();
	virtual void PauseCurrentDialogue();
	virtual void ResumeCurrentDialogue();
	virtual void SetActorCause();
	virtual void GetActorCause();
	virtual void GetActorWidthOrRefDiameter();
	virtual void GetActorHeightOrRefBound();
	virtual void GetStartingAngle();
	virtual void GetStartingLocation();
	virtual void SetStartingPosition();
	virtual void UpdateRefLight();
	virtual void RemoveItem();
	virtual void AddWornOutfitImpl();
	virtual void AddWornItem();
	virtual void V112();
	virtual void V113();
	virtual void SetEquipStateLocked();
	virtual void SendContainerChangedEvent();
	virtual void UnequipArmorFromSlot();
	virtual void RemoveAllObjectsWorn();
	virtual void PostRemoveWornObject();
	virtual void Set3DUpdateFlag();
	virtual void ClearAll3DUpdateFlags();
	virtual void AdjustItemWeight();
	virtual void AddObjecttoContainer();
	virtual void GetLookingAtLocation();
	virtual void GetMagicCaster();
	virtual void GetMagicTarget();
	virtual void IsChild();
	virtual void GetTemplateActorBase();
	virtual void SetTemplateActorBase();
	virtual void GetFaceNodeSkinned();
	virtual void GetFaceNode();
	virtual void ClampToGround();
	virtual void DetachHavok();
	virtual void InitHavok();
	virtual void Load3D();
	virtual void Release3DRelatedData();
	virtual void Set3D();
	virtual void ShouldBackgroundClone();
	virtual void IsReadyForAttach();
	virtual void V139();
	virtual void V140();
	virtual void GetFullyLoaded3D();
	virtual void Is3rdPersonVisible();
	virtual void PopulateGraphProjectsToLoad();
	virtual void GetTESModel();
	virtual void GetVisualsRace();
	virtual void GetPhysicsTransform();
	virtual void GetBoundMin();
	virtual void GetBoundMax();
	virtual void GetBehaviorRootNameOverrides();
	virtual void GetBehaviorRootNameReplacement();
	virtual void GetBehaviorRootData();
	virtual void OnHeadInitialized();
	virtual void InitNonNPCAnimation();
	virtual void CheckAndFixSkinAndBoneOrder();
	virtual void ModifyAnimationUpdateData();
	virtual void ShouldSaveAnimationOnUnloading();
	virtual void ShouldSaveAnimationOnSaving();
	virtual void ShouldPerformRevert();
	virtual void UpdateAnimation();
	virtual void CollectPickNodes();
	virtual void V161();
	virtual void V162();
	virtual void GetCurrentBiped();
	virtual void SetBiped();
	virtual void AttachWeapon();
	virtual void RemoveWeapon();
	virtual void CreateInventoryList();
	virtual void DestroyInventoryList();
	virtual void SetRunsInLow();
	virtual void SetObjectReference();
	virtual void MoveHavok();
	virtual void GetLinearVelocity();
	virtual void ApplyMovementDelta();
	virtual void SetActionComplete();
	virtual void SetMovementComplete();
	virtual void Disable();
	virtual void ResetInventory();
	virtual void GetCurrent3D();
	virtual void V179();
	virtual void V180();
	virtual void V181();
	virtual void V182();
	virtual void OnAddCellPerformQueueReference();
	virtual void DoMoveToHigh();
	virtual void TryMoveToMiddleLow();
	virtual void TryChangeSkyCellActorsProcessLevel();
	virtual void SetDisplayGeometry();
	virtual void TryUpdateActorLastSeenTime();
	virtual void SaveGameTest();
	virtual void GetSaveParentCell();
	virtual void SetParentCell();
	virtual void IsDead();
	virtual void ProcessInWater();
	virtual void ApplyCurrent();
	virtual void GetDecalGroup();
	virtual void InitDefaultWornImpl();
	virtual void HasKeywordHelper();
	virtual void PlayPickUpSound();
	virtual void GetHeading();
	virtual void SetAvoidanceDisabled();
	virtual void DrawWeaponMagicHands();
	virtual void SetPosition();
	virtual void KillDying();
	virtual void Resurrect();
	virtual void PutActorInChairBedQuick();
	virtual void PutActorOnMountQuick();
	virtual void Update();
	virtual void UpdateNoAI();
	virtual void UpdateMotionDrivenState();
	virtual void UpdateCharacterControllerSimulationSettings();
	virtual void PotentiallyFixRagdollState();
	virtual void UpdateNonRenderSafe();
	virtual void ShouldHandleEquipNow();
	virtual void SetCrimeGoldValue();
	virtual void ModCrimeGoldValue();
	virtual void RemoveCrimeGoldValue();
	virtual void GetCrimeGoldValue();
	virtual void GoToPrison();
	virtual void ServePrisonTime();
	virtual void PayFine();
	virtual void GetCurrentEyeLevel();
	virtual void SetInDialoguewithPlayer();
	virtual void GetCannibal();
	virtual void SetCannibal();
	virtual void GetVampireFeed();
	virtual void SetVampireFeed();
	virtual void InitiateVampireFeedPackage();
	virtual void InitiateCannibalPackage();
	virtual void GetEyeHeading();
	virtual void GetEyeAngles();
	virtual void GetEyeVector();
	virtual void SetRefraction();
	virtual void GetAcrobatics();
	virtual void Get3DUpdateFlag();
	virtual void DropObject();
	virtual void PickUpObject();
	virtual void AttachArrow();
	virtual void DetachArrow();
	virtual void ReloadWeapon();
	virtual void UseAmmo();
	virtual void CalculateCachedOwnerIsInCombatantFaction();
	virtual void GetCombatGroup();
	virtual void SetCombatGroup();
	virtual void CheckValidTarget();
	virtual void InitiateDialogue();
	virtual void EndDialogue();
	virtual void SetUpTalkingActivatorActor();
	virtual void InitiateFlee();
	virtual void InitiateGetUpPackage();
	virtual void PutCreatedPackage();
	virtual void UpdateAlpha();
	virtual void SetAlpha();
	virtual void GetAlpha();
	virtual void IsInCombat();
	virtual void UpdateCombat();
	virtual void StopCombat();
	virtual void GetUsesAttackPercents();
	virtual void GetPowerAttackPercent();
	virtual void WeaponSwingCallBack();
	virtual void SetActorStartingPosition();
	virtual void SetLifeState();
	virtual void HasBeenAttacked();
	virtual void SetBeenAttacked();
	virtual void UseSkill();
	virtual void IsAtPoint();
	virtual void IsInFaction();
	virtual void HasPerkEntries();
	virtual void ForEachPerkEntry();
	virtual void ApplyPerksFromBase();
	virtual void StartPowerAttackCoolDown();
	virtual void IsPowerAttackCoolingDown();
	virtual void HandleHealthDamage();
	virtual void QSpeakingDone();
	virtual void SetSpeakingDone();
	virtual void CalculateLOSLocation();
	virtual void CreateMovementController();
	virtual void ShouldPivotToFaceCamera();
	virtual void GetSpeakingAnimArchType();
	virtual void KillImpl();
	virtual void DoReparentWeapon();
	virtual void DrinkPotion();
	virtual void CheckCast();
	virtual void CheckTempModifiers();
	virtual void SetLastRiddenMount();
	virtual void QLastRiddenMount();
	virtual void CalculateCachedOwnerIsUndead();
	virtual void CalculateCachedOwnerIsNPC();
	virtual void SetSneaking();
	virtual void ResetHavokPhysics();
	virtual void ShouldDoCharacterUpdate();
	virtual void GetAnimationCanBeInterpolated();
	virtual void GetResponseString();
	virtual void ModifyMovementData();
	virtual void UpdateCombatControllerSettings();
	virtual void UpdateFadeSettings();
	virtual void ComputeMotionFeedbackSpeedAndDirection();
	virtual void UpdateFeedbackGraphSpeedAndDirection();
	virtual void UpdateActor3DPosition();
	virtual void PrecacheData();
	virtual void WornArmorChanged();
	virtual void ProcessTracking();
	virtual void CreateActorMover();
	virtual void DestroyActorMover();
	virtual void ShouldRespondToActorCollision();
	virtual void CheckClampDamageModifier();
	virtual void ValidateNewPath();
	virtual void InitiateSpectator();
	virtual void GetViolentCrimeGoldValue();
	virtual void GetNonViolentCrimeGoldValue();
	virtual unsigned __int64 ClearAllCrimeGold(unsigned __int64);
	char pad08[0x2f8];
	unsigned __int64 pCurrentProcess;
	char pad308[0x720];
	unsigned __int64 pCurrentPrisonFaction;
	unsigned int iJailSentence;
	char pada34[0x3cc];
	unsigned char ue00;
public:
    void ClearPrison();
};

void TESFaction_SetPCAnEnemy(unsigned __int64, unsigned int, unsigned int);
void AIProcess_SetEndAlarm(unsigned __int64, unsigned int);

void PlayerCharacter::ClearPrison()
{
	unsigned __int64 ua282 = pCurrentPrisonFaction;
	if (ua282)
	{
	TESFaction_SetPCAnEnemy(ua282, 0, 0);
	unsigned __int64 ua283 = pCurrentPrisonFaction;
	iJailSentence = 0;
	unsigned __int64 r1 = ClearAllCrimeGold(ua283);
	unsigned __int64 u3002 = pCurrentProcess;
	pCurrentPrisonFaction = 0;
	unsigned __int64 v3 = r1;
	AIProcess_SetEndAlarm(u3002, 0);
	}
	ue00 = ue00 & 0xfd;
}
}   // namespace ns_PlayerCharacter_ClearPrison

// @f4 0x140eb8ff0  game/ai/PlayerCharacter.cpp:15433
namespace ns_PlayerCharacter_GetAllowPromoteToPersistent {
class PlayerCharacter;

// src: RTTI (slot 89 of PlayerCharacter's vtable); the function's name is not known. It returns false.
bool PlayerCharacter_GetAllowPromoteToPersistent(const PlayerCharacter* object)
{
    return false;
}
}   // namespace ns_PlayerCharacter_GetAllowPromoteToPersistent

// @f4 0x140eb9000  game/ai/PlayerCharacter.cpp:15438
void PlayerCharacter_ToggleControllerSprint(uint64_t self)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(self + 0xe00);
    *reinterpret_cast<uint8_t*>(self + 0xe00) = (((((~(static_cast<uint8_t>(static_cast<uint32_t>(static_cast<uint8_t>(static_cast<uint32_t>(value1)))) >> 3)) << 3) ^ static_cast<uint8_t>(static_cast<uint32_t>(value1))) & 8) ^ static_cast<uint8_t>(static_cast<uint32_t>(value1)));
}

// @f4 0x140eb9030  game/ai/PlayerCharacter.cpp:15446
namespace ns_PlayerCharacter_UpdateHighSpeedLoadingFlag {
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class TESObjectCELL {
public:
  char pad0[0x44];
  unsigned char cCellState;
  bool IsAttached() const { return cCellState == 8; }
};
struct GridCell {
  TESObjectCELL *pCell;
};
class GridCellArray {
public:
  char pad0[0x10];
  unsigned int uiDimension;
};
class TES {
public:
  char pad0[0x18];
  GridCellArray *pGridCellArray;
  char pad20[0x38];
  TESObjectCELL *pInteriorCell;
};
class Sky;
class TESWeather;
class Actor;


class Actor : public TESObjectREFR {
public:
  char pad30[0x100];
  unsigned int uiActorStateFlags;
  unsigned int GetFlyState() const { return (uiActorStateFlags >> 14) & 7; }
};

struct InterfaceState {
  char pad0[0x360];
  unsigned int uiFlags;
  bool GetFlag1() const { return static_cast<unsigned char>(uiFlags >> 1) & 1; }
};

extern bool TESObjectREFR_GetInterior(const TESObjectREFR *self) throw();
extern bool Actor_GetMount(const Actor *self, NiPointer<Actor> &arspMount) throw();
extern Sky *Sky_GetInstance() throw();
extern void Sky_SetWeatherExternal(Sky *self, TESWeather *apWeather, bool abOverride,
                          bool abAccelerate) throw();
extern void Sky_ReleaseWeatherOverride(Sky *self) throw();
extern GridCell *GridCellArray_Get(const GridCellArray *self, unsigned int aiX,
                               unsigned int aiY) throw();
extern void TESObjectCELL_QueueReferences(TESObjectCELL *self, bool abHighPriorityOnly) throw();
extern void TESObjectCELL_QueueGrassData(TESObjectCELL *self) throw();
extern TESObjectCELL *TES_GetSkyCell(const TES *self) throw();

extern TESWeather *VertibirdWeather_DO_pForm;
extern InterfaceState *pSaveLoadGame;
extern TES *tes_2;

class PlayerCharacter : public Actor {
public:
  char pad134[0xe00 - 0x138];
  unsigned char bit0 : 1;
  unsigned char bit1 : 1;
  unsigned char bit2 : 1;
  unsigned char bit3 : 1;
  unsigned char bHighSpeedLoading : 1;
  void UpdateHighSpeedLoadingFlag();
};

static inline void QueueCell(TESObjectCELL *cell) {
  TESObjectCELL_QueueReferences(cell, false);
  TESObjectCELL_QueueGrassData(cell);
}

// src: PC_PDB_2019 0x140eb9030
void PlayerCharacter::UpdateHighSpeedLoadingFlag() {
  bool bHighSpeed = false;
  bool bRequeue = false;
  if (!TESObjectREFR_GetInterior(this)) {
    NiPointer<Actor> spmount;
    if (Actor_GetMount(this, spmount) && spmount->GetFlyState() == 2) {
      bHighSpeed = true;
      if (!bHighSpeedLoading) {
        TESWeather *weather = VertibirdWeather_DO_pForm;
        if (weather)
          Sky_SetWeatherExternal(Sky_GetInstance(), weather, bHighSpeed, false);
      }
    } else if (bHighSpeedLoading && !pSaveLoadGame->GetFlag1()) {
      bRequeue = true;
      Sky_ReleaseWeatherOverride(Sky_GetInstance());
    }
  }
  bHighSpeedLoading = bHighSpeed;
  if (bRequeue) {
    TES *tes = tes_2;
    TESObjectCELL *interior = tes->pInteriorCell;
    if (interior) {
      QueueCell(interior);
    } else {
      GridCellArray *grid = tes->pGridCellArray;
      for (unsigned int x = 0; x < grid->uiDimension; ++x) {
        for (unsigned int y = 0; y < grid->uiDimension; ++y) {
          TESObjectCELL *cell = GridCellArray_Get(grid, x, y)->pCell;
          if (cell && cell->IsAttached())
            QueueCell(cell);
        }
      }
      TESObjectCELL *sky = TES_GetSkyCell(tes);
      if (sky && sky->IsAttached())
        QueueCell(sky);
    }
  }
}
}   // namespace ns_PlayerCharacter_UpdateHighSpeedLoadingFlag

// @f4 0x140eb9380  game/ai/PlayerCharacter.cpp:15917
uint64_t UIUtils_PlayMenuSound_char(uint64_t);
uint64_t PlayerCharacter_ShowPipboyLight(uint64_t, bool, uint32_t);
uint64_t BSInputDeviceManager_SetInputDeviceLightState(uint64_t, uint32_t, bool);

extern unsigned char str_UIPipBoyLightOff[];
extern unsigned char str_UIPipBoyLightOn[];
extern uint64_t BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager;

uint64_t PlayerCharacter_TogglePipboyLight(uint64_t self)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0xc38);
    UIUtils_PlayMenuSound_char((value1 != 0) ? reinterpret_cast<uintptr_t>(str_UIPipBoyLightOff) : reinterpret_cast<uintptr_t>(str_UIPipBoyLightOn));
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(self + 0xc38);
    PlayerCharacter_ShowPipboyLight(self, value3 == 0, 0);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(self + 0xc38);
    const uint64_t value6 = BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager;
    return BSInputDeviceManager_SetInputDeviceLightState(value6, DEVICE_LIGHT_STATE_PIPBOY_LIGHT, value5 != 0);
}

// @f4 0x140eb93f0  game/ai/PlayerCharacter.cpp:15926
namespace ns_PlayerCharacter_IsPipboyLightOn {
class BSLight;
struct PlayerCharacter {
    char m_pad_0x0[0xc38];
    BSLight* spPipboyLight;
    bool IsPipboyLightOn();
};

bool PlayerCharacter::IsPipboyLightOn() { return spPipboyLight != 0; }
}   // namespace ns_PlayerCharacter_IsPipboyLightOn

// @f4 0x140eb98b0  game/ai/PlayerCharacter.cpp:16185
namespace ns_PlayerCharacter_UpdatePipboyRadNeedle {
struct Container;

struct Element {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* unk40;
    uint64_t unk48;
    uint64_t unk50;
};

struct Block {
    uint64_t unk00;
    uint64_t unk08;
    Element element[1];
};

struct Container {
    Block* data;
};

struct PlayerCharacter {
    virtual void unk00() = 0;
    virtual void GetFormComponentType() = 0;
    virtual void InitializeDataComponent() = 0;
    virtual void ClearDataComponent() = 0;
    virtual void InitComponent() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void InitializeData() = 0;
    virtual void ClearData() = 0;
    virtual void Load() = 0;
    virtual void LoadPartial() = 0;
    virtual void LoadEdit() = 0;
    virtual void CreateDuplicateForm() = 0;
    virtual void AddChange() = 0;
    virtual void RemoveChange() = 0;
    virtual void FindInFileFast() = 0;
    virtual void CheckSaveGame() = 0;
    virtual void SaveGame() = 0;
    virtual void LoadGame() = 0;
    virtual void InitLoadGame() = 0;
    virtual void FinishLoadGame() = 0;
    virtual void Revert() = 0;
    virtual void InitItemImpl() = 0;
    virtual void GetRevertFile() = 0;
    virtual void GetDescriptionOwnerFile() = 0;
    virtual void GetSavedFormType() = 0;
    virtual void GetFormDetailedString() = 0;
    virtual void GetKnown() = 0;
    virtual void GetRandomAnim() = 0;
    virtual void GetPlayable() = 0;
    virtual void IsHeadingMarker() = 0;
    virtual void IsHeadtrackMarker() = 0;
    virtual void GetDangerous() = 0;
    virtual void QHasCurrents() = 0;
    virtual void GetObstacle() = 0;
    virtual void QIsLODLandObject() = 0;
    virtual void GetOnLocalMap() = 0;
    virtual void GetMustUpdate() = 0;
    virtual void SetOnLocalMap() = 0;
    virtual void GetIgnoredBySandbox() = 0;
    virtual void SetDelete() = 0;
    virtual void SetAltered() = 0;
    virtual void SaveObjectBound() = 0;
    virtual void LoadObjectBound() = 0;
    virtual void SavePreviewTransform() = 0;
    virtual void LoadPreviewTransform() = 0;
    virtual void IsBoundObject() = 0;
    virtual void IsObject() = 0;
    virtual void IsMagicItem() = 0;
    virtual void IsWater() = 0;
    virtual void unk190() = 0;
    virtual void unk198() = 0;
    virtual void GetRefCount() = 0;
    virtual void GetTextForParsedSubTag() = 0;
    virtual void Copy() = 0;
    virtual void BelongsInGroup() = 0;
    virtual void CreateGroupData() = 0;
    virtual void GetFormEditorIDLength() = 0;
    virtual void GetFormEditorID() = 0;
    virtual void SetFormEditorID() = 0;
    virtual void IsParentForm() = 0;
    virtual void IsParentFormTree() = 0;
    virtual void IsFormTypeChild() = 0;
    virtual void LoopingActivate() = 0;
    virtual void Activate() = 0;
    virtual void SetFormID() = 0;
    virtual void GetObjectTypeName() = 0;
    virtual void QAvailableInGame() = 0;
    virtual void GetObjectTemplate() = 0;
    virtual void GetPreviewTransform() = 0;
    virtual void GetSoundTagComponent() = 0;
    virtual void GetFilledSlots() = 0;
    virtual void GetFilledSlotsImpl() = 0;
    virtual void GetDesirability() = 0;
    virtual void Predestroy() = 0;
    virtual void PreModelLoaderQueueing() = 0;
    virtual void unk260() = 0;
    virtual void unk268() = 0;
    virtual void IsTalking() = 0;
    virtual void ForceEditorLocation() = 0;
    virtual void Update3DPosition() = 0;
    virtual void UpdateSoundCallBack() = 0;
    virtual void SetDialoguewithPlayer() = 0;
    virtual void AddDynamicIdleCRC() = 0;
    virtual void GetPreviousDynamicIdleCRCS() = 0;
    virtual void GetFullLODRef() = 0;
    virtual void SetFullLODRef() = 0;
    virtual void GetSequencer() = 0;
    virtual void QCanUpdateSync() = 0;
    virtual void GetAllowPromoteToPersistent() = 0;
    virtual void DoesFloat() = 0;
    virtual void CheckForCurrentAliasPackage() = 0;
    virtual void GetCurrentScene() = 0;
    virtual void SetCurrentScene() = 0;
    virtual void UpdateInDialogue() = 0;
    virtual void GetExclusiveBranch() = 0;
    virtual void SetExclusiveBranch() = 0;
    virtual void StopCurrentDialogue() = 0;
    virtual void FadeCurrentDialogue() = 0;
    virtual void PauseCurrentDialogue() = 0;
    virtual void ResumeCurrentDialogue() = 0;
    virtual void SetActorCause() = 0;
    virtual void GetActorCause() = 0;
    virtual void GetActorWidthOrRefDiameter() = 0;
    virtual void GetActorHeightOrRefBound() = 0;
    virtual void GetStartingAngle() = 0;
    virtual void GetStartingLocation() = 0;
    virtual void SetStartingPosition() = 0;
    virtual void UpdateRefLight() = 0;
    virtual void RemoveItem() = 0;
    virtual void AddWornOutfitImpl() = 0;
    virtual void AddWornItem() = 0;
    virtual void unk380() = 0;
    virtual void unk388() = 0;
    virtual void SetEquipStateLocked() = 0;
    virtual void SendContainerChangedEvent() = 0;
    virtual void UnequipArmorFromSlot() = 0;
    virtual void RemoveAllObjectsWorn() = 0;
    virtual void PostRemoveWornObject() = 0;
    virtual void Set3DUpdateFlag() = 0;
    virtual void ClearAll3DUpdateFlags() = 0;
    virtual void AdjustItemWeight() = 0;
    virtual void AddObjecttoContainer() = 0;
    virtual void GetLookingAtLocation() = 0;
    virtual void GetMagicCaster() = 0;
    virtual void GetMagicTarget() = 0;
    virtual void IsChild() = 0;
    virtual void GetTemplateActorBase() = 0;
    virtual void SetTemplateActorBase() = 0;
    virtual void GetFaceNodeSkinned() = 0;
    virtual void GetFaceNode() = 0;
    virtual void ClampToGround() = 0;
    virtual void DetachHavok() = 0;
    virtual void InitHavok() = 0;
    virtual void Load3D() = 0;
    virtual void Release3DRelatedData() = 0;
    virtual void Set3D() = 0;
    virtual void ShouldBackgroundClone() = 0;
    virtual void IsReadyForAttach() = 0;
    virtual void unk458() = 0;
    virtual void unk460() = 0;
    virtual void GetFullyLoaded3D() = 0;
    virtual void Is3rdPersonVisible() = 0;
    virtual void PopulateGraphProjectsToLoad() = 0;
    virtual void GetTESModel() = 0;
    virtual void GetVisualsRace() = 0;
    virtual void GetPhysicsTransform() = 0;
    virtual void GetBoundMin() = 0;
    virtual void GetBoundMax() = 0;
    virtual void GetBehaviorRootNameOverrides() = 0;
    virtual void GetBehaviorRootNameReplacement() = 0;
    virtual void GetBehaviorRootData() = 0;
    virtual void OnHeadInitialized() = 0;
    virtual void InitNonNPCAnimation() = 0;
    virtual void CheckAndFixSkinAndBoneOrder() = 0;
    virtual void ModifyAnimationUpdateData() = 0;
    virtual void ShouldSaveAnimationOnUnloading() = 0;
    virtual void ShouldSaveAnimationOnSaving() = 0;
    virtual void ShouldPerformRevert() = 0;
    virtual void UpdateAnimation() = 0;
    virtual void CollectPickNodes() = 0;
    virtual Container* unk508(bool flag) = 0;
    void UpdatePipboyRadNeedle();
};

struct Object {
    void* unk00;
};

extern "C" {
extern uint32_t S116;
extern Object strRadLevelVar;
extern uint8_t atexit_PlayerCharacter_UpdatePipboyRadNeedle_strRadLevelVar;
extern char str_fRadLevel;
int TESObjectREFR_GetPipboyObject(PlayerCharacter* object);
void BSFixedString_ctor_char(Object* str, const char* text);
void atexit_atonexit(void* registry);
float nsStatsMenuUtils_CalculateRadiationDamagePercentOfLethal();
void IAnimationGraphManagerHolder_SetGraphVariable_float(void* target, void* name, float value);
}

void PlayerCharacter::UpdatePipboyRadNeedle()
{
    int index = TESObjectREFR_GetPipboyObject(this);
    uint32_t flags = S116;
    if ((flags & 1) == 0) {
        flags |= 1;
        S116 = flags;
        BSFixedString_ctor_char(&strRadLevelVar, &str_fRadLevel);
        atexit_atonexit(&atexit_PlayerCharacter_UpdatePipboyRadNeedle_strRadLevelVar);
    }
    float radLevel = nsStatsMenuUtils_CalculateRadiationDamagePercentOfLethal();
    Container* first = unk508(true);
    if (first->data != 0) {
        Container* second = unk508(true);
        Element* element = second->data->element + index;
        if (element != 0 && element->unk40 != 0) {
            IAnimationGraphManagerHolder_SetGraphVariable_float(element->unk40, &strRadLevelVar, radLevel);
        }
    }
    Container* third = unk508(false);
    if (third->data != 0) {
        Element* element = third->data->element + index;
        if (element != 0 && element->unk40 != 0) {
            IAnimationGraphManagerHolder_SetGraphVariable_float(element->unk40, &strRadLevelVar, radLevel);
        }
    }
}
}   // namespace ns_PlayerCharacter_UpdatePipboyRadNeedle

// @f4 0x140eb99b0  game/ai/PlayerCharacter.cpp:10853
struct PlayerCharacter_QHoloTapeScene_Object;
#ifdef __clang__
void* BGSNote_GetNoteScene(PlayerCharacter_QHoloTapeScene_Object* object)
    __asm__("?BGSNote_GetNoteScene@ns_PlayerCharacter_QHoloTapeScene@@YAIPEAUPlayerCharacter_QHoloTapeScene_Object@1@@Z");
#else
uint32_t BGSNote_GetNoteScene(PlayerCharacter_QHoloTapeScene_Object* object);
#endif

// Reasoned: BGSNote_GetNoteScene of the object at 0xa40, or 0.
struct PlayerCharacter_QHoloTapeScene_Owner
{
#ifdef __clang__
    void* PlayerCharacter_QHoloTapeScene() const
    __asm__("?PlayerCharacter_QHoloTapeScene@PlayerCharacter_QHoloTapeScene_Owner@@QEBAIXZ");
#else
    uint32_t PlayerCharacter_QHoloTapeScene() const;
#endif

    uint8_t               unk000[0xa40];
    PlayerCharacter_QHoloTapeScene_Object* object; // 0xa40
};

#ifdef __clang__
void* PlayerCharacter_QHoloTapeScene_Owner::PlayerCharacter_QHoloTapeScene() const
#else
uint32_t PlayerCharacter_QHoloTapeScene_Owner::PlayerCharacter_QHoloTapeScene() const
#endif
{
    return object ? BGSNote_GetNoteScene(object) : 0;
}

// @f4 0x140eb99d0  game/ai/PlayerCharacter.cpp:16205
namespace ns_PlayerCharacter_IsHolotapePlaying {
// src: PC_PDB_2019 0x140eb99d0

class BGSScene;

class BGSNote {
public:
    BGSScene* GetNoteScene() const;
};

class BGSScene {
public:
    char pad[0x28];
    unsigned int uiFlags;   // +0x28
};

class PlayerCharacter {
public:
    bool IsHolotapePlaying(BGSNote* apHolotape) const;

private:
    char pad[0xa40];
    BGSNote* pCurrHolotape; // +0xa40
};

bool PlayerCharacter::IsHolotapePlaying(BGSNote* apHolotape) const
{
    if (!apHolotape)
        apHolotape = pCurrHolotape;

    if (apHolotape && apHolotape->GetNoteScene() &&
        (apHolotape->GetNoteScene()->uiFlags & 1u) &&
        !((unsigned char)(apHolotape->GetNoteScene()->uiFlags >> 20) & 1u))
        return true;
    return false;
}
}   // namespace ns_PlayerCharacter_IsHolotapePlaying

// @f4 0x140eb9a30  game/ai/PlayerCharacter.cpp:16255
namespace ns_PlayerCharacter_PlayHolotape {
// src: PC_PDB_2019 0x140eb9a30

class BGSNote;
class BSAudioManager;

class BGSScene {
public:
    char pad0[0x28];
    unsigned int flags;
    char pad1[0x8c];
    unsigned int flags2;

    void SetSceneActive(bool aActive);
};

class BGSNote {
public:
    BGSScene* GetNoteScene() const;
};


class BSISoundDescriptor {
public:
    struct ExtraResolutionData;
};

namespace HolotapeStateChanged {
struct Event {};
}

template <class T>
class BSTEventSource {
public:
    void Notify(const T& aEvent);
};

struct BSISoundDescriptor::ExtraResolutionData {};

class SoundDescriptorHolder {
public:
    char pad0[0x20];
    BSISoundDescriptor descriptor;
};

class BSAudioManager {
public:
    bool GetSoundHandle(BSSoundHandle& aHandle, const BSISoundDescriptor& aDescriptor,
                        float aVolume, unsigned int aType,
                        BSISoundDescriptor::ExtraResolutionData* aExtra);
};

namespace RadioManager {
void EnablePlayerRadio(bool aEnable, bool aToggle);
bool QPlayerRadioEnabled();
}

extern "C" {
extern BSSoundHandle hholotapesound;
extern SoundDescriptorHolder* HoloTapeFSound_DO_pForm;
bool BSSoundHandle_IsValid(BSSoundHandle* aHandle);
BSAudioManager* BSAudioManager_QInstance();
BSTEventSource<HolotapeStateChanged::Event>* HolotapeStateChanged_QEventSource();
}

class PlayerCharacter {
public:
    void PlayHolotape(BGSNote* apHolotape);

private:
    char pad0[0xa40];
    BGSNote* pCurrHolotape;
    char pad1[0x3b8];
    unsigned char flags;
    char pad2[0xf];
};

void PlayerCharacter::PlayHolotape(BGSNote* apHolotape)
{
    if (!apHolotape) {
        apHolotape = pCurrHolotape;
        if (!apHolotape)
            goto notify;
    }

    if (!apHolotape->GetNoteScene())
        goto notify;

    if (!(apHolotape->GetNoteScene()->flags & 1)) {
        apHolotape->GetNoteScene()->SetSceneActive(true);
    } else {
        bool bPaused = (apHolotape->GetNoteScene()->flags >> 2) & 1;
        if (bPaused)
            apHolotape->GetNoteScene()->flags &= ~4u;
    }
    apHolotape->GetNoteScene()->flags2 |= 0x100u;

    if (RadioManager::QPlayerRadioEnabled()) {
        RadioManager::EnablePlayerRadio(false, true);
        flags |= 0x80;
    }

    SoundDescriptorHolder* pSound = HoloTapeFSound_DO_pForm;
    if (pSound) {
        if (!BSSoundHandle_IsValid(&hholotapesound)) {
            BSAudioManager_QInstance()->GetSoundHandle(hholotapesound, pSound->descriptor, 0.0f, 0x10u, nullptr);
            hholotapesound.Play();
        }
    }

notify:
    HolotapeStateChanged::Event event;
    HolotapeStateChanged_QEventSource()->Notify(event);
}
}   // namespace ns_PlayerCharacter_PlayHolotape

// @f4 0x140eb9b50  game/ai/PlayerCharacter.cpp:16289
namespace ns_PlayerCharacter_PauseHolotape {
class BGSScene {
public:
    enum { kPausedBit = 2, kPausedMask = 1u << kPausedBit, kResume = 0x100 };
    void RestartAllCurrentPhaseActions();
    unsigned char formData[0x28];
    uint32_t sceneFlags;
    unsigned char sceneData[0xb8 - 0x2c];
    uint32_t runtimeFlags;
};
class BGSNote {
public:
    BGSScene* GetNoteScene() const;
};
class TESObjectREFR {
public:
    virtual void StopCurrentDialogue(bool force);
};
extern TESObjectREFR* pPlayer_2;

namespace RadioManager {
    bool QPlayerRadioEnabled();
    void EnablePlayerRadio(bool enable, bool update);
}
class BSSoundHandle {
public:
    bool BSSoundHandle_Stop(); // Stops the current sound.
    bool BSSoundHandle_IsValid() const; // Tests whether the handle still identifies a sound.
    bool Play();
private:
    uint32_t soundID;
    uint8_t state[4];
};
class BSISoundDescriptor {
public:
    struct ExtraResolutionData;
};
class BGSSoundDescriptorForm {
public:
    unsigned char formData[0x20];
    BSISoundDescriptor descriptor;
};
class BSAudioManager {
public:
    bool GetSoundHandle(BSSoundHandle& handle, const BSISoundDescriptor& descriptor, float distance,
                        unsigned flags, BSISoundDescriptor::ExtraResolutionData* resolution);
};
extern BSAudioManager* BSAudioManager_QInstance();
extern BSSoundHandle hholotapesound;
extern BGSSoundDescriptorForm* HoloTapeFSound_DO_pForm;

namespace HolotapeStateChanged {
    struct Event {};
}
template <class T> class BSTEventSource {
public:
    void Notify(const T& event);
};
extern BSTEventSource<HolotapeStateChanged::Event>* HolotapeStateChanged_QEventSource();

class PlayerCharacter {
public:
    bool PauseHolotape(BGSNote* note);
private:
    unsigned char playerData[0xa40];
    BGSNote* playingHolotape;
    BSSoundHandle holotapeSound;
    unsigned char radioData[0xe00 - 0xa50];
    unsigned char : 7;
    unsigned char restoreRadio : 1;
};

// src: PC_PDB_2019 0x140eb9b50
bool PlayerCharacter::PauseHolotape(BGSNote* note) {
    if (!note)
        note = playingHolotape;
    if (note && note->GetNoteScene()) {
        if (!(static_cast<unsigned char>(note->GetNoteScene()->sceneFlags >> BGSScene::kPausedBit) & 1)) {
            pPlayer_2->TESObjectREFR::StopCurrentDialogue(false);
            note->GetNoteScene()->sceneFlags |= BGSScene::kPausedMask;
            if (restoreRadio)
                RadioManager::EnablePlayerRadio(true, true);
            restoreRadio = false;
            hholotapesound.BSSoundHandle_Stop();
            holotapeSound.BSSoundHandle_Stop();
        } else {
            note->GetNoteScene()->runtimeFlags |= BGSScene::kResume;
            note->GetNoteScene()->sceneFlags &= ~static_cast<uint32_t>(BGSScene::kPausedMask);
            note->GetNoteScene()->RestartAllCurrentPhaseActions();
            if (RadioManager::QPlayerRadioEnabled()) {
                RadioManager::EnablePlayerRadio(false, true);
                restoreRadio = true;
            }
            BGSSoundDescriptorForm* backgroundSound = HoloTapeFSound_DO_pForm;
            if (backgroundSound && !hholotapesound.BSSoundHandle_IsValid()) {
                BSAudioManager_QInstance()->GetSoundHandle(hholotapesound, backgroundSound->descriptor, 0.0f, 0x10, nullptr);
                hholotapesound.Play();
            }
        }
    }
    HolotapeStateChanged::Event event;
    HolotapeStateChanged_QEventSource()->Notify(event);
    return note && !(static_cast<unsigned char>(note->GetNoteScene()->sceneFlags >> BGSScene::kPausedBit) & 1);
}
}   // namespace ns_PlayerCharacter_PauseHolotape

// @f4 0x140eb9cd0  game/ai/PlayerCharacter.cpp:16321
namespace ns_PlayerCharacter_StopHolotape {
void BSSoundHandle_Stop(BSSoundHandle* handle);

namespace HolotapeStateChanged
{
    struct Event
    {
    };
}

template <class T>
class BSTEventSource
{
public:
    void Notify(const T& arEvent);
};

class BGSScene
{
public:
    char pad[0x28];
    uint32_t m_uFlags;      // 0x28
};

class BGSNote
{
public:
    BGSScene* GetNoteScene() const;
};

class TESObjectREFR
{
public:
    virtual void StopCurrentDialogue(bool abForce);
};

namespace RadioManager
{
    void EnablePlayerRadio(bool, bool);
}

extern TESObjectREFR* pPlayer_2;
extern BSSoundHandle hholotapesound;
BSTEventSource<HolotapeStateChanged::Event>* HolotapeStateChanged_QEventSource();

class PlayerCharacter
{
public:
    char pad0[0xa40];
    BGSNote* pCurrHolotape;     // 0xa40
    BSSoundHandle soundHand;    // 0xa48
    char pad1[0xe00 - 0xa50];
    uint8_t flagsE00;           // 0xe00

    void StopHolotape(BGSNote* apHolotape);
};

// src: PC_PDB_2019 0x140eb9cd0
void PlayerCharacter::StopHolotape(BGSNote* apHolotape)
{
    if (!apHolotape)
        apHolotape = pCurrHolotape;
    if (apHolotape && apHolotape->GetNoteScene())
    {
        if (apHolotape->GetNoteScene()->m_uFlags & 1)
        {
            pPlayer_2->TESObjectREFR::StopCurrentDialogue(false);
            if (flagsE00 & 0x80)
                RadioManager::EnablePlayerRadio(true, true);
            flagsE00 &= 0x7f;
        }
        apHolotape->GetNoteScene()->m_uFlags &= ~4u;
        apHolotape->GetNoteScene()->m_uFlags |= 0x100000;
    }
    BSSoundHandle_Stop(&hholotapesound);
    BSSoundHandle_Stop(&soundHand);
    HolotapeStateChanged::Event ev;
    HolotapeStateChanged_QEventSource()->Notify(ev);
}
}   // namespace ns_PlayerCharacter_StopHolotape

// @f4 0x140eb9d90  game/ai/PlayerCharacter.cpp:16237
namespace ns_PlayerCharacter_PlayHoloTapeSound {
class PlayerCharacter;
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    uint8_t m20; // +0x20
};

extern Object* HoloTapeFSound_DO_pForm;
extern unsigned char hholotapesound[];
void BSSoundHandle_Play(void*);
void BSSoundHandle_Stop(void*);
unsigned char BSSoundHandle_IsValid(void*, unsigned char);
void* BSAudioManager_QInstance();
void* BSAudioManager_GetSoundHandle(void*, void*, void*, float, int, __int64);

void PlayerCharacter_PlayHoloTapeSound(PlayerCharacter* apArg1, bool abPlay)
{
    if (0 != abPlay)
    {
        void* value5 = HoloTapeFSound_DO_pForm;
        if (0 != HoloTapeFSound_DO_pForm)
        {
            Object* value = HoloTapeFSound_DO_pForm;
            unsigned char result = BSSoundHandle_IsValid(hholotapesound, abPlay);
            if (result == 0)
            {
                BSAudioManager_GetSoundHandle((BSAudioManager_QInstance()), hholotapesound, &value->m20, 0.0f, 0x10, 0);
                BSSoundHandle_Play(hholotapesound);
                return;
            }
            value5 = value;
        }
        return;
    }
    BSSoundHandle_Stop(hholotapesound);
}
}   // namespace ns_PlayerCharacter_PlayHoloTapeSound

// @f4 0x140eb9e20  game/ai/PlayerCharacter.cpp:16215
namespace ns_PlayerCharacter_EnableRadio {
extern "C" bool RadioManager_QPlayerRadioEnabled();
extern "C" void RadioManager_EnablePlayerRadio(uint8_t flag, uint8_t value);

struct PlayerCharacter {
    uint8_t unk00[0xe00];
    uint8_t flags;
};

extern "C" void PlayerCharacter_EnableRadio(PlayerCharacter* self, bool abEnable)
{
    uint8_t value = abEnable;
    if (abEnable == 0) {
        if (RadioManager_QPlayerRadioEnabled()) {
            RadioManager_EnablePlayerRadio(0, 1);
            self->flags |= 0x80;
        }
    } else {
        if (self->flags & 0x80) {
            RadioManager_EnablePlayerRadio(value, 1);
        }
        self->flags &= 0x7f;
    }
}
}   // namespace ns_PlayerCharacter_EnableRadio

// @f4 0x140eb9e80  game/ai/PlayerCharacter.cpp:16359
namespace ns_PlayerCharacter_NotifyOnLoadItemsInInventory {

void BSReadWriteLock_LockForRead(BSReadWriteLock* lock) throw();       // lock
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock) throw();       // unlock


struct AutoLock
{
	explicit AutoLock(BSReadWriteLock* l) throw() : lock(l) { BSReadWriteLock_LockForRead(l); }
	~AutoLock() throw() { if (lock) BSReadWriteLock_UnlockRead(lock); }

	BSReadWriteLock* lock;
};

struct Param
{
	uint64_t value;
};

struct BGSInventoryList
{
	char pad0[0x58];
	char list[0x20];
	BSReadWriteLock RWLock;
};

struct Pending
{
	void* object;
	Param* param;
};

struct PlayerCharacter
{
	char pad[0xf8];
	BGSInventoryList* pInventoryList;
    void NotifyOnLoadItemsInInventory();
};

void BSTArray_ForEach_StatInventoryVisitor(void* list, Param* p) throw();
void* TESObjectREFR_HasContainer() throw();
void* BGSInventoryItem_GetScratchItem() throw();
void TESContainer_ForEachContainerObject_lambda_b3337e21(void* target, Pending* p) throw();

void PlayerCharacter::NotifyOnLoadItemsInInventory()
{
	Param inventoryCrawl;
	BGSInventoryList* q = pInventoryList;
	if (q) {
		AutoLock guard(&q->RWLock);
		BSTArray_ForEach_StatInventoryVisitor(q->list, &inventoryCrawl);
	} else {
		void* target = TESObjectREFR_HasContainer();
		if (target) {
			Pending pending;
			pending.object = BGSInventoryItem_GetScratchItem();
			pending.param = &inventoryCrawl;
			TESContainer_ForEachContainerObject_lambda_b3337e21(target, &pending);
		}
	}
}
}   // namespace ns_PlayerCharacter_NotifyOnLoadItemsInInventory

// @f4 0x140eb9f10  game/ai/PlayerCharacter.cpp:16279
namespace ns_PlayerCharacter_StartHolotapeSoundfile {
// src: reasoned (the parts of the three inputs the effect uses)
struct BGSSoundDescriptorForm { uint8_t unk00[0x20]; uint8_t data[0x10]; }; // data at 0x20
struct BGSSoundOutput { uint8_t unk00[0x20]; uint8_t data[0x10]; }; // data at 0x20
struct BGSSoundCategory { uint8_t unk00[0x30]; uint8_t data[0x10]; }; // data at 0x30

void* BSAudioManager_QInstance();
void  BSAudioManager_GetSoundHandle(void* device, void* effect, void* a, float start, uint32_t flags, void* extra);
void  BSSoundHandle_SetOutputModel(void* effect, void* b);
void  BSSoundHandle_SetSoundCategory(void* effect, void* c, uint32_t durationMs);
void  BSSoundHandle_Play(void* effect);

// src: reasoned
struct PlayerCharacter
{
    void PlayerCharacter_StartHolotapeSoundfile(BGSSoundDescriptorForm* a, BGSSoundOutput* b, BGSSoundCategory* c);

    uint8_t unk000[0xA48];
    uint8_t effect[0x40]; // 0xA48
};

// Sets the owner's effect up from the three inputs (each optional) and starts it.
void PlayerCharacter::PlayerCharacter_StartHolotapeSoundfile(BGSSoundDescriptorForm* apSound, BGSSoundOutput* apOutputModel, BGSSoundCategory* apCategory)
{
    BSAudioManager_GetSoundHandle(BSAudioManager_QInstance(), effect, apSound ? apSound->data : NULL, 0.0f, 0x10, NULL);
    BSSoundHandle_SetOutputModel(effect, apOutputModel ? apOutputModel->data : NULL);
    BSSoundHandle_SetSoundCategory(effect, apCategory ? apCategory->data : NULL, 1000);
    BSSoundHandle_Play(effect);
}
}   // namespace ns_PlayerCharacter_StartHolotapeSoundfile

// @f4 0x140eb9fc0  game/ai/PlayerCharacter.cpp:16366
namespace ns_PlayerCharacter_SetStimpakTarget {
struct PlayerCharacter
{
    uint8_t unk00[0xd40];
    void* pStimpakTarget;
};

struct ActorValueInfo
{
    uint8_t unk00[0x170];
    uint32_t eAVType;
};

extern "C" void PlayerCharacter_SetStimpakTarget(PlayerCharacter* self, ActorValueInfo* apInfo)
{
    if (apInfo != nullptr)
    {
        if (apInfo->eAVType == 5)
        {
            self->pStimpakTarget = apInfo;
            return;
        }
    }

    self->pStimpakTarget = nullptr;
}
}   // namespace ns_PlayerCharacter_SetStimpakTarget

// @f4 0x140eba170  game/ai/PlayerCharacter.cpp:16409
namespace ns_PlayerCharacter_FinishCommandHealTarget {
class BGSEquipSlot;


class TESBoundObject : public TESForm {};


enum COMMAND_TYPE { kNoCommand = 0 };

class AIProcess {
public:
    void SetCommandType(COMMAND_TYPE command);
};

extern "C" void AIProcess_SetEssentialDownTimer(AIProcess* process, float duration);
extern SettingT<GameSettingCollection> fEssentialStimpakTime;

class Actor : public TESObjectREFR {
public:
    AIProcess* GetCurrentProcess() const { return pCurrentProcess; }

private:
    unsigned char beforeProcess[0x300 - sizeof(TESObjectREFR)];
    AIProcess* pCurrentProcess;
};

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle {
    unsigned int value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : public Handle {};

template <class T>
class NiPointer {
public:
    NiPointer() : pointer(0) {}
    T* get() const { return pointer; }

private:
    T* pointer;
};


template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& result);
};

namespace ActorUtils {
bool HasHealObject(const TESObjectREFR& target);
TESBoundObject* GetHealObjectForTarget(const TESObjectREFR& target, bool requireAvailableItem);
}

class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    long DecRef() { return _InterlockedDecrement(&refCount); }

private:
    long refCount;
};

class BGSObjectInstance {
public:
    BGSObjectInstance(TESForm* object, TBO_InstanceData* data);
    TBO_InstanceData* GetInstanceData() const { return instanceData; }

private:
    TESForm* object;
    TBO_InstanceData* instanceData;
};

class ActorEquipManager {
public:
    bool EquipObject(Actor* actor, const BGSObjectInstance& object, unsigned int stackID, unsigned int count,
                     const BGSEquipSlot* slot, bool queueEquip, bool forceEquip, bool playSounds, bool applyNow,
                     bool lockEquip);
};

extern ActorEquipManager* BSTSingletonSDMBase_pinstanceS_ActorEquipManager;

class PlayerCharacter : public Actor {
public:
    bool FinishCommandHealTarget();
    void SetActorDoingPlayerCommand(Actor* actor);

private:
    void ResolveActorDoingPlayerCommand(NiPointer<Actor>& actor)
    {
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hActorDoingPlayerCommand, actor);
    }
    unsigned char beforePlayerCommand[0xb1c - sizeof(Actor)];
    BSPointerHandle<Actor> hActorDoingPlayerCommand;
};

// src: PC_PDB_2019 0x140eba170
bool PlayerCharacter::FinishCommandHealTarget()
{
    bool healed = false;
    NiPointer<Actor> target;
    ResolveActorDoingPlayerCommand(target);
    if (Actor* resolved = target.get())
        resolved->DecRefCount();
    Actor* actor = target.get();
    if (ActorUtils::HasHealObject(*actor)) {
        BGSObjectInstance healItem(ActorUtils::GetHealObjectForTarget(*actor, true), 0);
        BSTSingletonSDMBase_pinstanceS_ActorEquipManager->EquipObject(actor, healItem, 0, 1, 0, false, true, true, false, false);
        if (TBO_InstanceData* data = healItem.GetInstanceData()) {
            if (data->DecRef() == 0)
                delete data;
            actor = target.get();
        }
        if (AIProcess* process = actor->GetCurrentProcess())
            AIProcess_SetEssentialDownTimer(process, fEssentialStimpakTime.uValue.f);
        healed = true;
    }
    GetCurrentProcess()->SetCommandType(kNoCommand);
    SetActorDoingPlayerCommand(0);
    return healed;
}
}   // namespace ns_PlayerCharacter_FinishCommandHealTarget

// @f4 0x140eba2c0  game/ai/PlayerCharacter.cpp:16444
namespace ns_PlayerCharacter_IsReadyForAttach {
// Whether the player is ready to attach: the actor's version says so and BGSAnimationSystemUtils_IsAnimationSubGraphLoaded agrees for the Pip-Boy
// animation subgraphs.
// Written from the game's code with CommonLibF4's names.


// Private stand-ins until include/ has the types.

class IO_TASK_PRIORITY;

// src: CommonLibF4 BSTSmallArray.h (two subgraph handles kept inline)
struct PipboyAnimSubGraphs
{
    unsigned char unknown000[0x20];
};

// src: RTTI (Actor)
class Actor
{
public:
    virtual ~Actor();

    bool Actor_IsReadyForAttach(const IO_TASK_PRIORITY& priority) const;   // Actor::IsReadyForAttach (src: CommonLibF4 TESObjectREFRs.h, slot 8A)
    bool BGSAnimationSystemUtils_IsAnimationSubGraphLoaded(const PipboyAnimSubGraphs& subGraphs, const IO_TASK_PRIORITY& priority) const;
};

// src: RTTI (PlayerCharacter; Actor first), pipboyAnimSubGraph after CommonLibF4 PlayerCharacter.h
class PlayerCharacter : public Actor
{
public:
    bool IsReadyForAttach(const IO_TASK_PRIORITY& priority) const;   // src: CommonLibF4 TESObjectREFRs.h (TESObjectREFR slot 8A; vtable from the f4decomp symbol map)

    unsigned char unknown008[0x8C0];
    PipboyAnimSubGraphs pipboyAnimSubGraph;   // 8C8 (BSTSmallArray<SubgraphHandle, 2>)
};

bool PlayerCharacter::IsReadyForAttach(const IO_TASK_PRIORITY& arePriority) const
{
    if (Actor_IsReadyForAttach(arePriority) && BGSAnimationSystemUtils_IsAnimationSubGraphLoaded(pipboyAnimSubGraph, arePriority))
        return true;
    return false;
}
}   // namespace ns_PlayerCharacter_IsReadyForAttach

// @f4 0x140eba340  game/ai/PlayerCharacter.cpp:16456
namespace ns_PlayerCharacter_SetVATSCriticalCount {
struct PlayerCharacter {
    char m_pad[0xd4c];
    int uiVATSCriticalCount;
    void SetVATSCriticalCount(unsigned int v);
};

void PlayerCharacter::SetVATSCriticalCount(unsigned int auiCriticalCount) { uiVATSCriticalCount = auiCriticalCount; }
}   // namespace ns_PlayerCharacter_SetVATSCriticalCount

// @f4 0x140eba350  game/ai/PlayerCharacter.cpp:16464
extern uint8_t bBlendInFirstPersonRotation;

bool Actor_IsOnMount(void* object);

struct FlagObject_140eba350 {
    char unk000[0xd54];
    uint32_t unkd54;
    char unkd58[0xe01 - 0xd58];
    uint8_t flags;
};

void PlayerCharacter_SetBlendingOutFirstPersonRotationOffset(FlagObject_140eba350* object, uint8_t enable)
{
    if (!Actor_IsOnMount(object))
    {
        if ((object->flags & 0x20) == 0 && enable == 0)
        {
            uint8_t newFlags = object->flags | 0x20;
            object->flags = newFlags;
            bBlendInFirstPersonRotation = 1;
        }
        else
        {
            uint8_t mixed = (uint8_t)(enable << 5);
            mixed ^= object->flags;
            mixed &= 0x20;
            mixed ^= object->flags;
            object->flags = mixed;
        }
    }
    object->unkd54 = 0;
}

// @f4 0x140eba3c0  game/ai/PlayerCharacter.cpp:5181
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_PlayerCharacter_GetVoiceFollowNode {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x140eba3c0 (function name)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types; template parameter names (ours); bytes no
// member names are gaps named by their offset)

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

// src: PDB 1.10.155 (base, the destructor, virtual slots 2 to 4 (overload group in descending slot order), the size, 0x10)
class NiObject : public NiRefObject
{
public:
    virtual ~NiObject();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;

    static const NiRTTI ms_RTTI;
};

// src: PDB 1.10.155 (base, the destructor, the size, 0x28)
class NiObjectNET : public NiObject
{
public:
    virtual ~NiObjectNET();

    unsigned char unknown010[0x18];
};

class NiAVObject;

// src: PDB 1.10.155 (base, the destructor, the size, 0x120)
class NiAVObject : public NiObjectNET
{
public:
    virtual ~NiAVObject();

    unsigned char unknown028[0xf8];
};

// src: PDB 1.10.155 (member, the constructors, the destructor, the conversion and the dereference)
template <class T>
class NiPointer
{
public:
    NiPointer();
    NiPointer(T* apObject);
    ~NiPointer();

    operator T*() const;
    T* operator->() const;

    T* m_pObject;
};

template <class T> class NiTNewInterface;

// src: PDB 1.10.155 (the class template, from its instance NiTArray<NiPointer<NiAVObject>, NiTNewInterface<NiPointer<NiAVObject> > >
// (the parameter names are ours), the destructor, the constructors, the copy assignment, the members used, the size, 0x18)
template <class T, class TAllocator>
class NiTArray
{
public:
    NiTArray(const NiTArray<T, TAllocator>&);
    NiTArray(unsigned int uiMaxSize, unsigned int uiGrowBy);
    NiTArray<T, TAllocator>& operator=(const NiTArray<T, TAllocator>&);

    virtual ~NiTArray();

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

// src: PDB 1.10.155 (the class template, from its instance NiTObjectArray<NiPointer<NiAVObject> > (the parameter names are ours), base, the constructor, the size, 0x18)
template <class T>
class NiTObjectArray : public NiTArray<T, NiTNewInterface<T> >
{
public:
    NiTObjectArray(unsigned int uiMaxSize, unsigned int uiGrowBy);
};


// src: PDB 1.10.155 (base, members, methods GetAt and GetChildCount with their parameter names, the size, 0x140)
class NiNode : public NiAVObject
{
public:
    unsigned int GetChildCount() const { return m_kChildren.m_usESize; }
    NiAVObject* GetAt(unsigned int i) const { return m_kChildren.m_pBase[i].m_pObject; }
    NiAVObject* GetAtChecked(unsigned int i) const { if (m_kChildren.m_usSize <= i) return 0; return GetAt(i); }

    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
    BSTAtomicValue<unsigned int> DirtyState;
    float fMeshLODFadeAmount;
};

// src: PDB 1.10.155 (enumeration QUEST_OBJECTIVE_STATE)
enum QUEST_OBJECTIVE_STATE
{
    QOS_DORMANT = 0,
    QOS_DISPLAYED = 1,
    QOS_COMPLETED = 2,
    QOS_COMPLETED_DISPLAYED = 3,
    QOS_FAILED = 4,
    QOS_FAILED_DISPLAYED = 5
};

// src: PDB 1.10.155 (enumeration QUEST_TYPE)
enum QUEST_TYPE
{
    QTYPE_NONE = 0,
    QTYPE_MAINQUEST = 1,
    QTYPE_BROTHERHOOD = 2,
    QTYPE_INSTITUTE = 3,
    QTYPE_MINUTEMEN = 4,
    QTYPE_RAILROAD = 5,
    QTYPE_MISCELLANEOUS = 6,
    QTYPE_SIDEQUESTS = 7,
    QTYPE_DLC01 = 8,
    QTYPE_DLC02 = 9,
    QTYPE_DLC03 = 10,
    QTYPE_COUNT = 11
};

class TESQuest;

// src: PDB 1.10.155 (class and its size, 0x2f0; QUEST_DATA at 0xf0; methods GetActive and QQuestType)
class TESQuest
{
public:
    // src: PC_PDB_2019 0x1405d6aa0
    bool GetActive() const;
    QUEST_TYPE QQuestType() const;

    unsigned char unknown000[0xf0];
    QUEST_DATA data;
    unsigned char unknown0f8[0x2f0 - 0xf8];
};

// src: PDB 1.10.155 (class and its size, 0x28; member pOwnerQuest)
class BGSQuestObjective
{
public:
    TESQuest* GetOwner() const;

    unsigned char unknown000[8];
    TESQuest* pOwnerQuest;
    unsigned char unknown010[0x28 - 0x10];
};

// src: PDB 1.10.155 (the destructor, the constructors, methods QObjective, QOwner and QState, the members, the size, 0x10)
class BGSInstancedQuestObjective
{
public:
    BGSInstancedQuestObjective(BGSQuestObjective* apObj, unsigned int auiInstanceID);
    BGSInstancedQuestObjective();
    ~BGSInstancedQuestObjective();

    BGSQuestObjective* QObjective() const;
    TESQuest* QOwner() const;
    QUEST_OBJECTIVE_STATE QState() const;
    bool CheckState(QUEST_OBJECTIVE_STATE aeState) const;

    BGSQuestObjective* pObjective;
    unsigned int uiInstanceID;
    QUEST_OBJECTIVE_STATE eInstanceState;
};


// src: PDB 1.10.155 (class template, members; a private stand-in because the kit's BSTEventSource.h pulls in the kit's empty BSTArray)
template <class TEvent>
class BSTEventSource
{
private:
    BSSpinLock mLock;
    BSTArray<BSTEventSink<TEvent>*, BSTArrayHeapAllocator> pSinksA;
    BSTArray<BSTEventSink<TEvent>*, BSTArrayHeapAllocator> pPendingRegistersA;
    BSTArray<BSTEventSink<TEvent>*, BSTArrayHeapAllocator> pPendingUnregistersA;
    unsigned char cNotifying;
};

class ActorCause;
class BGSAnimationSequencer;
struct BGSBehaviorRootData;
class BGSDecalGroup;
class BGSDialogueBranch;
class BGSEquipSlot;
class BGSKeyword;
class BGSLocation;
class BGSOutfit;
class BGSScene;
enum BIPED_OBJECT;
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
class BSAnimationGraphManager;
struct BSAnimationUpdateData;
enum BSEventNotifyControl;
class BSFaceGenNiNode;
class BShkbAnimationGraph;
class BipedAnim;
class DialogueResponse;
class Explosion;
class ExtraDataList;
class INISettingCollection;
enum IO_TASK_PRIORITY;
enum ITEM_REMOVE_REASON;
class MagicCaster;
class MagicTarget;
class NiPoint3;
class NiPoint3A;
class NiTransform;
class Projectile;
enum RESET_3D_FLAGS;
class TBO_InstanceData;
class TESActorBase;
class TESBoundObject;
class TESContainer;
class TESModel;
class TESObjectCELL;
class TESObjectREFR;
class TESObjectWEAP;
class TESPackage;
class TESRace;
class TESTopicInfo;
class TargetEntry;
class TrapData;
class TrapEntry;
class hkVector4f;
struct hknpBodyId;
namespace ActorValueEvents
{
    struct ActorValueChangedEvent;
}
namespace BGSInventoryItem
{
    class Stack;
}
namespace BGSInventoryListEvent
{
    struct Event;
}
namespace MagicSystem
{
    enum CastingSource;
}
template <class T> class BSScrapArray;
template <class T> class BSTEventSource;
template <class T, template <class> class TAllocator> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <int IndexBits, int AgeBits> class BSUntypedPointerHandle;
template <class T> class SettingT;

// src: PDB 1.10.155 (bases, virtual slots 74 to 140 (overload groups in descending slot order), the size, 0x110;
// a private stand-in for the TESObjectREFR header the kit ships, whose Get3D overloads land in the wrong slots there)
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner, public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    struct RemoveItemData;

    virtual ~TESObjectREFR();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual bool GetEditorLocation(NiPoint3& arOriginalLocation, NiPoint3& arOriginalAngle, TESForm*& arpLocationForm, TESForm* apLocationForm);
    virtual BGSLocation* GetEditorLocation() const;
    virtual bool IsTalking() const;
    virtual void ForceEditorLocation(BGSLocation* apLocation);
    virtual void Update3DPosition(bool abWarp);
    virtual void UpdateSoundCallBack(bool abEndSceneAction);
    virtual bool SetDialoguewithPlayer(bool abFlag, bool, TESTopicInfo* apTopicInfo);
    virtual void AddDynamicIdleCRC(unsigned int auiCRC);
    virtual void GetPreviousDynamicIdleCRCS(unsigned int* apCRCA, unsigned int auiRequestSize) const;
    virtual bool GetFullLODRef() const;
    virtual void SetFullLODRef(bool abVal);
    virtual BGSAnimationSequencer* GetSequencer() const;
    virtual bool QCanUpdateSync() const;
    virtual bool GetAllowPromoteToPersistent() const;
    virtual bool DoesFloat() const;
    virtual TESPackage* CheckForCurrentAliasPackage();
    virtual BGSScene* GetCurrentScene() const;
    virtual void SetCurrentScene(BGSScene* apScene);
    virtual bool UpdateInDialogue(DialogueResponse* apResponse, bool);
    virtual BGSDialogueBranch* GetExclusiveBranch() const;
    virtual void SetExclusiveBranch(BGSDialogueBranch* apExclusiveBranch);
    virtual void StopCurrentDialogue(bool aForce);
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause(ActorCause* apActorCause);
    virtual ActorCause* GetActorCause() const;
    virtual float GetActorWidthOrRefDiameter() const;
    virtual float GetActorHeightOrRefBound() const;
    virtual NiPoint3 GetStartingAngle();
    virtual NiPoint3 GetStartingLocation();
    virtual void SetStartingPosition(const NiPoint3& aposition);
    virtual void UpdateRefLight(float afDelta);
    virtual BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RemoveItem(TESObjectREFR::RemoveItemData& arData);
    virtual void AddWornOutfitImpl(BGSOutfit* apOutfit, bool);
    virtual bool AddWornItem(TESBoundObject* apObject, BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> aspExtra, int aiNumber, bool abForceEquip, BGSEquipIndex aEquipIndex);
    virtual void DoTrap(TrapEntry*, TargetEntry*);
    virtual void DoTrap(TrapData&);
    virtual void SetEquipStateLocked(TESBoundObject* apObject, bool abLock);
    virtual void SendContainerChangedEvent(const TESObjectREFR* apOldContainer, const TESObjectREFR* apNewContainer, const TESBoundObject* apBaseObject, int aiCount, unsigned int auiReferenceFormID, unsigned short ausUniqueID) const;
    virtual void UnequipArmorFromSlot(BIPED_OBJECT, bool);
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject(const BGSObjectInstance&, const BGSEquipSlot*);
    virtual void Set3DUpdateFlag(RESET_3D_FLAGS);
    virtual void ClearAll3DUpdateFlags();
    virtual float AdjustItemWeight(TESBoundObject&, const BGSInventoryItem::Stack&, float, bool*);
    virtual void AddObjecttoContainer(TESBoundObject* apObj, BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> aspExtra, int aicount, TESObjectREFR* apOldContainer, ITEM_REMOVE_REASON);
    virtual NiPoint3 GetLookingAtLocation() const;
    virtual MagicCaster* GetMagicCaster(MagicSystem::CastingSource);
    virtual MagicTarget* GetMagicTarget();
    virtual bool IsChild() const;
    virtual TESActorBase* GetTemplateActorBase();
    virtual void SetTemplateActorBase(TESActorBase*);
    virtual BSFaceGenNiNode* GetFaceNodeSkinned();
    virtual BSFaceGenNiNode* GetFaceNode();
    virtual bool ClampToGround();
    virtual bool DetachHavok(NiAVObject* ap3d);
    virtual void InitHavok();
    virtual NiAVObject* Load3D(bool abBackgroundLoading);
    virtual void Release3DRelatedData();
    virtual void Set3D(NiAVObject* apObject, bool abQueue3DTasks);
    virtual bool ShouldBackgroundClone() const;
    virtual bool IsReadyForAttach(const IO_TASK_PRIORITY&) const;
    virtual NiAVObject* Get3D() const;
    virtual NiAVObject* Get3D(bool abFirstPerson) const;

    unsigned char unknown0b8[0x58];
};

// src: PDB 1.10.155 (base, the size, 0x490)
class Actor : public TESObjectREFR
{
public:
    unsigned char unknown110[0x380];
};

// src: PDB 1.10.155 (base, member listObjectives, methods GetVoiceFollowNode and HasActiveQuests, the size, 0xe10)
class PlayerCharacter : public Actor
{
public:
    NiAVObject* GetVoiceFollowNode();
    bool HasActiveQuests() const;

    unsigned char unknown490[0x7d8 - 0x490];
    BSTArray<BGSInstancedQuestObjective, BSTArrayHeapAllocator> listObjectives;
    unsigned char unknown7f0[0xe10 - 0x7f0];
};

NiAVObject* PlayerCharacter::GetVoiceFollowNode()
{
    NiAVObject* pObject3D = Get3D();
    NiNode* pNode = pObject3D ? pObject3D->IsNode() : 0;
    NiAVObject* pFollowNode = pNode ? pNode->GetAtChecked(0) : 0;
    return pFollowNode ? pFollowNode : pObject3D;
}
}   // namespace ns_PlayerCharacter_GetVoiceFollowNode
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x140eba4e0  game/ai/PlayerCharacter.cpp:16596
namespace ns_PlayerCharacter_IsLockedOutOfTerminal {
extern "C" const uint32_t BSUntypedPointerHandle_21_5_hNull;

template <unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : value(BSUntypedPointerHandle_21_5_hNull) {}
    bool operator==(const BSUntypedPointerHandle& other) const { return value == other.value; }

private:
    uint32_t value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) : Handle(other) {}
};

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](uint32_t index) const { return static_cast<const T*>(this->data)[index]; }

    void Remove(uint32_t index)
    {
        if (this->size == 1) {
            if (this->data)
                this->size = 0;
        } else {
            this->MoveItems(this->data, index, index + 1, this->size - index - 1, sizeof(T));
            --this->size;
        }
    }
};


extern "C" Calendar* BSTSingletonSDMBase_pinstanceS_Calendar;

class PlayerCharacter {
public:
    bool IsLockedOutOfTerminal(ObjectRefHandle terminal);

private:
    struct TerminalLockout {
        ObjectRefHandle terminal;
        float expiryHour;
    };

    uint8_t playerData[0xdb0];
    BSTArray<TerminalLockout> terminalLockouts;
};

// src: offline symbol metadata
bool PlayerCharacter::IsLockedOutOfTerminal(ObjectRefHandle ahTerminal)
{
    bool lockedOut = true;
    const float now = BSTSingletonSDMBase_pinstanceS_Calendar->GetHoursPassedExact();
    while (terminalLockouts.size && now > terminalLockouts[0].expiryHour) {
        if (terminalLockouts[0].terminal == ahTerminal)
            lockedOut = false;
        terminalLockouts.Remove(0);
    }

    const uint32_t notFound = static_cast<uint32_t>(-1);
    uint32_t found = notFound;
    for (uint32_t index = 0; index < terminalLockouts.size && found == notFound; ++index) {
        if (terminalLockouts[index].terminal == ahTerminal)
            found = index;
    }
    return static_cast<bool>((found != notFound) & lockedOut);
}
}   // namespace ns_PlayerCharacter_IsLockedOutOfTerminal

// @f4 0x140eba5f0  game/ai/PlayerCharacter.cpp:16632
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_PlayerCharacter_CalculateLOSLocation {
// src: PC_PDB_2019 0x140eba5f0 (function name, parameter name)
// src: PDB 1.10.155 (class, member, method, enumerator and parameter names, layouts)
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS


// Private stand-ins until include/ has the types.

extern const NiPoint3 NiPoint3_ZERO;  // NiPoint3::ZERO (src: PDB 1.10.155)

// src: PDB 1.10.155 (base, constructors, the conversion to __m128, operator+); a point held in one SSE register,
// 16-byte aligned, as its size and the game's aligned copies show
class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    NiPoint3A(const NiPoint3& arRhs) : NiPoint3(arRhs) {}
    NiPoint3A(const __m128& aRhs) { _mm_store_ps(&x, aRhs); }

    operator __m128() const { return _mm_load_ps(&x); }

    NiPoint3A operator+(const NiPoint3A& pt) const { return NiPoint3A(_mm_add_ps(pt, *this)); }
};


// src: PDB 1.10.155 (enumerators)
enum ACTOR_LOS_LOCATION
{
    ACTOR_LOS_LOCATION_NONE = 0,
    ACTOR_LOS_LOCATION_EYE = 1,
    ACTOR_LOS_LOCATION_HEAD = 2,
    ACTOR_LOS_LOCATION_TORSO = 3,
    ACTOR_LOS_LOCATION_FEET = 4,
    ACTOR_LOS_LOCATION_COUNT = 5
};

// src: PDB 1.10.155 (members)
struct OBJ_REFR
{
    NiPoint3A Angle;     // 00
    NiPoint3A Location;  // 10
    uint8_t InitComponent[0x10];
};

// src: PDB 1.10.155 (the destructor in slot 0, Is3rdPersonVisible in slot 142, member); the other slots by their
// offset
class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();
    virtual void unknownVirtual008();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void unknown028();
    virtual void unknown030();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void unknownVirtual0F0();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void unknown190();
    virtual void unknown198();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void unknown260();
    virtual void unknown268();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void unknown380();
    virtual void unknown388();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void unknown458();
    virtual void unknown460();
    virtual void GetFullyLoaded3D();
    virtual bool Is3rdPersonVisible() const;
    virtual void PopulateGraphProjectsToLoad();
    virtual void GetTESModel();
    virtual void GetVisualsRace();
    virtual void GetPhysicsTransform();
    virtual void GetBoundMin();
    virtual void GetBoundMax();
    virtual void GetBehaviorRootNameOverrides();
    virtual void GetBehaviorRootNameReplacement();
    virtual void GetBehaviorRootData();
    virtual void OnHeadInitialized();
    virtual void InitNonNPCAnimation();
    virtual void CheckAndFixSkinAndBoneOrder();
    virtual void ModifyAnimationUpdateData();
    virtual void ShouldSaveAnimationOnUnloading();
    virtual void ShouldSaveAnimationOnSaving();
    virtual void ShouldPerformRevert();
    virtual void UpdateAnimation();
    virtual void CollectPickNodes();
    virtual void unknown508();
    virtual void unknown510();
    virtual void GetCurrentBiped();
    virtual void SetBiped();
    virtual void AttachWeapon();
    virtual void RemoveWeapon();
    virtual void CreateInventoryList();
    virtual void DestroyInventoryList();
    virtual void SetRunsInLow();
    virtual void SetObjectReference();
    virtual void MoveHavok();
    virtual void GetLinearVelocity();
    virtual void ApplyMovementDelta();
    virtual void SetActionComplete();
    virtual void SetMovementComplete();
    virtual void Disable();
    virtual void ResetInventory();
    virtual void GetCurrent3D();
    virtual void unknown598();
    virtual void unknown5A0();
    virtual void unknown5A8();
    virtual void unknown5B0();
    virtual void OnAddCellPerformQueueReference();
    virtual void DoMoveToHigh();
    virtual void TryMoveToMiddleLow();
    virtual void TryChangeSkyCellActorsProcessLevel();
    virtual void SetDisplayGeometry();
    virtual void TryUpdateActorLastSeenTime();
    virtual void SaveGameTest();
    virtual void GetSaveParentCell();
    virtual void SetParentCell();
    virtual void IsDead();
    virtual void ProcessInWater();
    virtual void ApplyCurrent();
    virtual void GetDecalGroup();
    virtual void InitDefaultWornImpl();
    virtual void HasKeywordHelper();

    uint8_t unknown008[0xB8];
    OBJ_REFR data;  // C0
    uint8_t unknown0F0[0x20];
};

// src: PDB 1.10.155 (CalculateLOSLocation in slot 275); the slots before it by their offset
class Actor : public TESObjectREFR
{
public:
    virtual void PlayPickUpSound();
    virtual void GetHeading();
    virtual void SetAvoidanceDisabled();
    virtual void DrawWeaponMagicHands();
    virtual void SetPosition();
    virtual void KillDying();
    virtual void Resurrect();
    virtual void PutActorInChairBedQuick();
    virtual void PutActorOnMountQuick();
    virtual void Update();
    virtual void UpdateNoAI();
    virtual void UpdateMotionDrivenState();
    virtual void UpdateCharacterControllerSimulationSettings();
    virtual void PotentiallyFixRagdollState();
    virtual void UpdateNonRenderSafe();
    virtual void ShouldHandleEquipNow();
    virtual void SetCrimeGoldValue();
    virtual void ModCrimeGoldValue();
    virtual void RemoveCrimeGoldValue();
    virtual void GetCrimeGoldValue();
    virtual void GoToPrison();
    virtual void ServePrisonTime();
    virtual void PayFine();
    virtual void GetCurrentEyeLevel();
    virtual void SetInDialoguewithPlayer();
    virtual void GetCannibal();
    virtual void SetCannibal();
    virtual void GetVampireFeed();
    virtual void SetVampireFeed();
    virtual void InitiateVampireFeedPackage();
    virtual void InitiateCannibalPackage();
    virtual void GetEyeHeading();
    virtual void GetEyeAngles();
    virtual void GetEyeVector();
    virtual void SetRefraction();
    virtual void GetAcrobatics();
    virtual void Get3DUpdateFlag();
    virtual void DropObject();
    virtual void PickUpObject();
    virtual void AttachArrow();
    virtual void DetachArrow();
    virtual void ReloadWeapon();
    virtual void UseAmmo();
    virtual void CalculateCachedOwnerIsInCombatantFaction();
    virtual void GetCombatGroup();
    virtual void SetCombatGroup();
    virtual void CheckValidTarget();
    virtual void InitiateDialogue();
    virtual void EndDialogue();
    virtual void SetUpTalkingActivatorActor();
    virtual void InitiateFlee();
    virtual void InitiateGetUpPackage();
    virtual void PutCreatedPackage();
    virtual void UpdateAlpha();
    virtual void SetAlpha();
    virtual void GetAlpha();
    virtual void IsInCombat();
    virtual void UpdateCombat();
    virtual void StopCombat();
    virtual void GetUsesAttackPercents();
    virtual void GetPowerAttackPercent();
    virtual void WeaponSwingCallBack();
    virtual void SetActorStartingPosition();
    virtual void SetLifeState();
    virtual void HasBeenAttacked();
    virtual void SetBeenAttacked();
    virtual void UseSkill();
    virtual void IsAtPoint();
    virtual void IsInFaction();
    virtual void HasPerkEntries();
    virtual void ForEachPerkEntry();
    virtual void ApplyPerksFromBase();
    virtual void StartPowerAttackCoolDown();
    virtual void IsPowerAttackCoolingDown();
    virtual void HandleHealthDamage();
    virtual void QSpeakingDone();
    virtual void SetSpeakingDone();
    virtual NiPoint3 CalculateLOSLocation(ACTOR_LOS_LOCATION aeLocation) const;

    uint8_t GetObstacle[0x380];
};

// src: PDB 1.10.155 (members, CalculateLOSLocation)
class PlayerCharacter : public Actor
{
public:
    virtual NiPoint3 CalculateLOSLocation(ACTOR_LOS_LOCATION aeLocation) const;

    uint8_t GetPhysicsTransform[0x6F0];
    NiAVObject* p1stPersonTorso;  // B80
    NiAVObject* p1stPersonEye;    // B88
    uint8_t unknownB90[0x280];
};

// Where the player's line of sight starts or ends: in first person, the eye (for the eye and the head) or the torso
// of the first-person body, at the height of that node over the player's location; otherwise as for any actor.
NiPoint3 PlayerCharacter::CalculateLOSLocation(ACTOR_LOS_LOCATION aeLocation) const
{
    static_assert(offsetof(TESObjectREFR, data) == 0xc0, "reference data");
    static_assert(offsetof(PlayerCharacter, p1stPersonEye) == 0xb88, "eye node");
    NiPoint3 location = NiPoint3_ZERO;
    switch (aeLocation)
    {
    case ACTOR_LOS_LOCATION_EYE:
    case ACTOR_LOS_LOCATION_HEAD:
        location = (p1stPersonEye && !Is3rdPersonVisible())
                       ? data.Location + NiPoint3(0.0f, 0.0f, p1stPersonEye->m_kWorld.m_Translate.z)
                       : Actor::CalculateLOSLocation(aeLocation);
        break;
    case ACTOR_LOS_LOCATION_TORSO:
        location = (p1stPersonTorso && !Is3rdPersonVisible())
                       ? data.Location + NiPoint3(0.0f, 0.0f, p1stPersonTorso->m_kWorld.m_Translate.z)
                       : Actor::CalculateLOSLocation(aeLocation);
        break;
    default:
        location = Actor::CalculateLOSLocation(aeLocation);
        break;
    }
    return location;
}
}   // namespace ns_PlayerCharacter_CalculateLOSLocation
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x140eba890  game/ai/PlayerCharacter.cpp:16758
namespace ns_PlayerCharacter_SetOnElevator {
class PlayerCharacter;
extern void *BSTSingletonSDMBase_pinstanceS_ProcessLists;
void ProcessLists_UpdateFollowersPackages(void *object);

void PlayerCharacter_SetOnElevator(void *object, bool abFlag) {
  uint8_t *flags = static_cast<uint8_t *>(object) + 0xe02;
  *flags &= 0xfb;
  *flags |= (abFlag & 1) << 2;
  ProcessLists_UpdateFollowersPackages(BSTSingletonSDMBase_pinstanceS_ProcessLists);
}
}   // namespace ns_PlayerCharacter_SetOnElevator

// @f4 0x140eba8c0  game/ai/PlayerCharacter.cpp:14409
namespace ns_PlayerCharacter_UpdateLoadedAmmoRefCount {
class BSReadWriteLock {
public:
  void LockForRead() throw();
  void UnlockRead() throw();
};

class BSAutoReadLock {
public:
  BSAutoReadLock(BSReadWriteLock *lock) : lock(lock) { lock->LockForRead(); }
  ~BSAutoReadLock() {
    if (lock)
      lock->UnlockRead();
  }
  BSReadWriteLock *lock;
};

class TESForm {
public:
  void *methods;
  char data[0x1a - 8];
  unsigned char formType;
};
class TESBoundObject : public TESForm {};
class TESAmmo : public TESBoundObject {
public:
  static bool GetReloadsWithAmmoRef(const TESAmmo *apAmmo) throw();
};

class BGSInventoryItem {
public:
  TESBoundObject *object;
  void *stack;
  unsigned SumStackCounts() const throw();
  static BGSInventoryItem &GetScratchItem() throw();
};
class BGSInventoryList {
public:
  char pad00[0x58];
  BSTArrayHeapAllocator items;
  BSTArrayBase itemsBase;
  char pad6c[0x78 - 0x6c];
  BSReadWriteLock lock;
  struct Iterator {
    BGSInventoryItem *p;
    Iterator(BGSInventoryItem *item) : p(item) {}
    BGSInventoryItem &operator*() const { return *p; }
    Iterator &operator++() {
      ++p;
      return *this;
    }
    bool operator!=(const Iterator &o) const { return p != o.p; }
  };
  Iterator begin() const {
    return !itemsBase.size ? 0 : static_cast<BGSInventoryItem *>(items.data);
  }
  Iterator end() const {
    return !itemsBase.size
               ? 0
               : static_cast<BGSInventoryItem *>(items.data) + itemsBase.size;
  }
};

class TESContainer;
struct ContainerItemVisitor {
  BGSInventoryItem *pScratch;
  void *pFunctor;
};
extern void TESContainer_ForEachContainerObject_lambda_1a84d0e7(TESContainer *self,
                          ContainerItemVisitor &arVisitor) throw();

class TESObjectREFR {
public:
  void *methods;
  char referenceData[0xf8 - 8];
  BGSInventoryList *pInventoryList;
  TESContainer *TESObjectREFR_HasContainer() const throw();
  template <class F> __forceinline void ForEachInventoryItem(F &aFunctor) const {
    if (BGSInventoryList *list = pInventoryList) {
      BSAutoReadLock guard(&list->lock);
      for (BGSInventoryItem &item : *list)
        aFunctor(item);
    } else if (TESContainer *container = TESObjectREFR_HasContainer()) {
      ContainerItemVisitor visitor = {&BGSInventoryItem::GetScratchItem(),
                                      &aFunctor};
      TESContainer_ForEachContainerObject_lambda_1a84d0e7(container, visitor);
    }
  }
};

class TESObjectWEAP : public TESBoundObject {
public:
  char weaponData[0x200 - 0x20];
  TESAmmo *pAmmo;
};
class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData();
  long refCount;
};
class TESObjectWEAP_InstanceData : public TBO_InstanceData {
public:
  char instanceData[0x68 - 0x10];
  TESAmmo *pAmmo;
};

template <class T> class BGSObjectInstanceT {
public:
  T *pObject;
  TBO_InstanceData *pInstanceData;
  ~BGSObjectInstanceT() {
    TBO_InstanceData *p = pInstanceData;
    if (p && !_InterlockedDecrement(&p->refCount))
      delete p;
  }
  TESAmmo *GetAmmo() const {
    return pInstanceData
               ? static_cast<TESObjectWEAP_InstanceData *>(pInstanceData)->pAmmo
               : pObject->pAmmo;
  }
};

extern BGSEquipIndex BGSEquipIndex_DEFAULT;
extern TESAmmo *AmmoJunkJet_DO_pForm;

class Actor : public TESObjectREFR {
public:
  BGSObjectInstanceT<TESObjectWEAP>
  GetCurrentWeapon(BGSEquipIndex aEquipIndex) const throw();
  void SetCurrentAmmoCount(BGSEquipIndex aEquipIndex,
                           unsigned auiCount) throw();
};

class PlayerCharacter : public Actor {
public:
  char playerData[0xd80 - 0x100];
  TESObjectREFR *pAmmoContainer;
  void UpdateLoadedAmmoRefCount();
};

struct LoadedAmmoCounter {
  const unsigned &evalidFormType;
  unsigned &uiammoCount;
  void operator()(const BGSInventoryItem &arItem) const {
    if (arItem.object && arItem.object->formType == evalidFormType)
      uiammoCount += arItem.SumStackCounts();
  }
};

// src: PC_PDB_2019 0x140eba8c0
void PlayerCharacter::UpdateLoadedAmmoRefCount() {
  BGSObjectInstanceT<TESObjectWEAP> weapon = GetCurrentWeapon(BGSEquipIndex_DEFAULT);
  if (weapon.pObject) {
    TESAmmo *pAmmo = weapon.GetAmmo();
    if (TESAmmo::GetReloadsWithAmmoRef(pAmmo) && pAmmoContainer) {
      unsigned evalidFormType = pAmmo == AmmoJunkJet_DO_pForm ? 0x23 : 0x30;
      unsigned uiammoCount = 0;
      LoadedAmmoCounter counter = {evalidFormType, uiammoCount};
      pAmmoContainer->ForEachInventoryItem(counter);
      SetCurrentAmmoCount(BGSEquipIndex_DEFAULT, uiammoCount);
    }
  }
}
}   // namespace ns_PlayerCharacter_UpdateLoadedAmmoRefCount

// @f4 0x140ebaca0  game/ai/PlayerCharacter.cpp:16697
namespace ns_PlayerCharacter_RemovePlayerLight {
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

class NiLight : public NiRefObject {
};

template <class T>
class NiPointer {
public:
    NiPointer(const NiPointer& o) : m_pObject(o.m_pObject) { if (m_pObject) _InterlockedIncrement(&m_pObject->m_uiRefCount); }
    ~NiPointer() { if (m_pObject && _InterlockedDecrement(&m_pObject->m_uiRefCount) == 0) m_pObject->DeleteThis(); }
    bool operator==(const NiPointer& o) const { return m_pObject == o.m_pObject; }
    T* m_pObject;
};

template <class A, class B>
struct BSTTuple {
    BSTTuple(const A& a, const B& b) : first(a), second(b) {}
    bool operator==(const BSTTuple& o) const { return first == o.first && second == o.second; }
    A first;
    B second;
};

template <class T, class Alloc>
class BSTArray : public Alloc, public BSTArrayBase {
public:
    void BSTArray_BSTTuple_NiPointer_NiLight_bool_BSTArrayHeapAllocator_Remove(uint32_t index, uint32_t count);
    uint32_t Find(const T& item) const {
        uint32_t idx = 0xffffffff;
        for (uint32_t i = 0; i < size && idx == 0xffffffff; ++i) {
            if (((T*)data)[i] == item)
                idx = i;
        }
        return idx;
    }
};

class PlayerCharacter {
public:
    void RemovePlayerLight(const NiPointer<NiLight>& aspLight, bool abFirstPerson);
    char pad000[0x7b0];
    BSTArray<BSTTuple<NiPointer<NiLight>, bool>, BSTArrayHeapAllocator> PlayerLights;
};

// src: PC_PDB_2019 0x140ebaca0
void PlayerCharacter::RemovePlayerLight(const NiPointer<NiLight>& aspLight, bool abFirstPerson)
{
    NiLight* light = aspLight.m_pObject;
    if (light)
        _InterlockedIncrement(&light->m_uiRefCount);
    BSTArray<BSTTuple<NiPointer<NiLight>, bool>, BSTArrayHeapAllocator>* arr = &PlayerLights;
    uint32_t idx = 0xffffffff;
    for (uint32_t i = 0; i < arr->size && idx == 0xffffffff; ++i) {
        BSTTuple<NiPointer<NiLight>, bool>* e = (BSTTuple<NiPointer<NiLight>, bool>*)arr->data + i;
        if (e->first.m_pObject == light && e->second == abFirstPerson)
            idx = i;
    }
    if (idx != 0xffffffff)
        arr->BSTArray_BSTTuple_NiPointer_NiLight_bool_BSTArrayHeapAllocator_Remove(idx, 1);
    if (light && _InterlockedDecrement(&light->m_uiRefCount) == 0)
        light->DeleteThis();
}
}   // namespace ns_PlayerCharacter_RemovePlayerLight

// @f4 0x140ebad30  game/ai/PlayerCharacter.cpp:16703
namespace ns_PlayerCharacter_RemovePlayerLights {
struct PlayerCharacter;
struct Object2;
struct Object3;
struct NiRefObject;

struct PlayerCharacter
{
    uint8_t pad0[0x7b0];
    unsigned char m7b0; // +0x7b0
    void RemovePlayerLights();
};

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

struct Object3
{
    NiRefObject* m0; // +0x0
};

struct NiRefObject
{
    virtual void vf0();
    virtual void DeleteThis();
    int m_uiRefCount; // +0x8
};


void BSTArrayHeapAllocator_Deallocate(Object2*);

void PlayerCharacter::RemovePlayerLights()
{
    Object2* sub = (Object2*)&m7b0;
    Object3* value10 = (Object3*)sub->m0;
    if (sub->m0 != 0)
    {
        Object3* value8 = (Object3*)sub->m0;
        if (sub->m10 != 0)
        {
            void* value2 = sub->m0;
            int value3 = sub->m10;
            Object3* cur = (Object3*)value2;
            unsigned __int64 cur2 = (unsigned int)value3;
            do
            {
                if (cur->m0 != 0)
                {
                    NiRefObject* value6 = cur->m0;
                    long count0 = _InterlockedDecrement((long*)&cur->m0->m_uiRefCount);
                    if (count0 == 0)
                    {
                        value6->DeleteThis();
                    }
                }
                cur = (Object3*)((uint8_t*)cur + 0x10);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value8 = cur;
        }
        BSTArrayHeapAllocator_Deallocate(sub);
        sub->m10 = 0;
        value10 = value8;
    }
}
}   // namespace ns_PlayerCharacter_RemovePlayerLights

// @f4 0x140ebae90  game/ai/PlayerCharacter.cpp:17485
void SpellExpiredFeedback_Request();

void PlayerCharacter_RequestSpellExpiredFeedback(void)
{
    SpellExpiredFeedback_Request();
    return;
}

// @f4 0x140ebaea0  game/ai/PlayerCharacter.cpp:17491
extern uint8_t SpellExpiredFeedback_RWLock[];   // handled first and last
extern uint8_t SpellExpiredFeedback_DataA[];   // the list taken from

void BSReadWriteLock_LockForWrite(void* value);                              // the first step
void BSTArray_ConditionalRemove_MagicItem(void* list, void** removed, void* extra);  // takes from the list
void BSReadWriteLock_UnlockWrite(void* value);                              // the last step

// src: the function's name is not known. Runs BSReadWriteLock_LockForWrite on SpellExpiredFeedback_RWLock, takes from the SpellExpiredFeedback_DataA list into a local, then
// runs BSReadWriteLock_UnlockWrite on SpellExpiredFeedback_RWLock.
void PlayerCharacter_ProcessSpellExpiredFeedback()
{
    BSReadWriteLock_LockForWrite(SpellExpiredFeedback_RWLock);
    {
        void* removed;
        BSTArray_ConditionalRemove_MagicItem(SpellExpiredFeedback_DataA, &removed, 0);
    }
    BSReadWriteLock_UnlockWrite(SpellExpiredFeedback_RWLock);
}

// @f4 0x140ebaee0  game/ai/PlayerCharacter.cpp:6663
#pragma push_macro("V1")
#pragma push_macro("V10")
namespace ns_PlayerCharacter_KillImpl {
extern unsigned int BSUntypedPointerHandle_21_5_hNull;
extern unsigned char bImmortalMode;
extern int iDifficultySetting_G_uValue_str;
extern unsigned char bStroud_uValue_str;

template <int Bits, int Age> class BSUntypedPointerHandle {
public:
    unsigned int value;
    BSUntypedPointerHandle() : value(BSUntypedPointerHandle_21_5_hNull) {}
};
template <class T, class H = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public H {};

template <class T, class M> class BSPointerHandleManagerInterface {
public:
    static BSPointerHandle<T> CreateHandle(T *apPtr);
};

struct BGSActorEvent {
    BSPointerHandle<class Actor> hActor;
};
struct BGSActorDeathEvent : public BGSActorEvent {
    BSPointerHandle<class Actor> hAttacker;
    float fDamage;
};

template <class Event> class BSTEventSource {
public:
    void Notify(const Event &arEvent);
};

#define V1(n) virtual void v##n();
#define V10(n) V1(n##0) V1(n##1) V1(n##2) V1(n##3) V1(n##4) V1(n##5) V1(n##6) V1(n##7) V1(n##8) V1(n##9)

class Actor {
public:
    V10(0) V10(1) V10(2) V10(3) V10(4) V10(5) V10(6) V10(7) V10(8) V10(9)
    V10(10) V10(11) V10(12) V10(13) V10(14) V10(15) V10(16) V10(17) V10(18)
    V1(190) V1(191)
    virtual bool IsDead(bool abValue);
    char pad008[0x20];
    unsigned int uiRefCount;
    char pad02c[0x410];
    unsigned int uiFlags;
    char pad440[0x80];
    void SetKillQueued(bool abValue);
    bool IsDeferredKill();
    bool QKillFlag() const { return ((uiFlags >> 18) & 1) != 0; }
protected:
    virtual void KillImpl(Actor *apAttacker, float afDamage, bool abSendEvent, bool abRagdollInstant);
};

class VATS {
public:
    void QuitVATSPlayback(bool abForceQuit, bool abFinishCommandPlayback, bool abForceQuitNow);
};
extern VATS *BSTSingletonSDMBase_pinstanceS_VATS;
extern class PlayerCharacter *pPlayer_2;

namespace Workshop {
bool QEnabled();
}
class WorkshopMenu {
public:
    static void CloseWorkshop(bool aAllowReentry);
};

class PlayerCharacter : public Actor {
public:
    char pad4c0[0x520 - 0x4c0];
    BSTEventSource<BGSActorDeathEvent> DeathEventSource;
protected:
    virtual void KillImpl(Actor *apAttacker, float afDamage, bool abSendEvent, bool abRagdollInstant);
};

static __forceinline BSPointerHandle<Actor> GetHandle(Actor *apRef)
{
    if (apRef && (apRef->uiRefCount & 0x3ff) == 0)
        return BSPointerHandle<Actor>();
    return BSPointerHandleManagerInterface<Actor, HandleManager>::CreateHandle(apRef);
}

static __forceinline int GetLevel()
{
    int iLevel = iDifficultySetting_G_uValue_str;
    if (iLevel > 6)
        iLevel = 6;
    if (iLevel < 0)
        iLevel = 0;
    if (iLevel >= 5)
        iLevel = 5 + (bStroud_uValue_str != 0);
    return iLevel;
}

// src: PC_PDB_2019 0x140ebaee0
void PlayerCharacter::KillImpl(Actor *apAttacker, float afDamage, bool abSendEvent, bool abRagdollInstant)
{
    SetKillQueued(false);
    if (!IsDead(false)) {
        if (!bImmortalMode || (pPlayer_2 && GetLevel() == 6)) {
            if (!QKillFlag() && !IsDeferredKill()) {
                unsigned int uiAttacker = GetHandle(apAttacker).value;
                unsigned int uiActor = GetHandle(this).value;
                BGSActorDeathEvent event;
                event.hActor.value = uiActor;
                event.hAttacker.value = uiAttacker;
                event.fDamage = afDamage;
                DeathEventSource.Notify(event);
            }
            BSTSingletonSDMBase_pinstanceS_VATS->QuitVATSPlayback(false, false, false);
            if (Workshop::QEnabled())
                WorkshopMenu::CloseWorkshop(false);
            Actor::KillImpl(apAttacker, afDamage, abSendEvent, abRagdollInstant);
        }
    }
}
}   // namespace ns_PlayerCharacter_KillImpl
#pragma pop_macro("V1")
#pragma pop_macro("V10")

// @f4 0x140ebb050  game/ai/PlayerCharacter.cpp:12407
namespace ns_PlayerCharacter_DoReparentWeapon {
// src: RTTI (PlayerCharacter, virtual slot 280). Runs Actor_ReparentWeaponHelper for each hand: once with the slot-161 lookup for
// the right hand (false), once for the left (true), passing the caller's arguments through. Real name unknown.

struct HandData;


class PlayerCharacter
{
public:
    virtual void Unk000();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk005();
    virtual void Unk006();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void Unk050();
    virtual void Unk051();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void Unk076();
    virtual void Unk077();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void Unk112();
    virtual void Unk113();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void Unk139();
    virtual void Unk140();
    virtual void GetFullyLoaded3D();
    virtual void Is3rdPersonVisible();
    virtual void PopulateGraphProjectsToLoad();
    virtual void GetTESModel();
    virtual void GetVisualsRace();
    virtual void GetPhysicsTransform();
    virtual void GetBoundMin();
    virtual void GetBoundMax();
    virtual void GetBehaviorRootNameOverrides();
    virtual void GetBehaviorRootNameReplacement();
    virtual void GetBehaviorRootData();
    virtual void OnHeadInitialized();
    virtual void InitNonNPCAnimation();
    virtual void CheckAndFixSkinAndBoneOrder();
    virtual void ModifyAnimationUpdateData();
    virtual void ShouldSaveAnimationOnUnloading();
    virtual void ShouldSaveAnimationOnSaving();
    virtual void ShouldPerformRevert();
    virtual void UpdateAnimation();
    virtual void CollectPickNodes();
    virtual HandData* GetHandData(bool leftHand);   // slot 161 (+0x508)

    void DoReparentWeapon(void* target, BGSEquipIndex value, bool flag);
    void Actor_ReparentWeaponHelper(void* target, BGSEquipIndex value, bool flag, HandData* hand);
};

void PlayerCharacter::DoReparentWeapon(void* apWeapon, BGSEquipIndex aEquipIndex, bool abWeaponDrawn)
{
    Actor_ReparentWeaponHelper(apWeapon, aEquipIndex, abWeaponDrawn, GetHandData(false));
    Actor_ReparentWeaponHelper(apWeapon, aEquipIndex, abWeaponDrawn, GetHandData(true));
}
}   // namespace ns_PlayerCharacter_DoReparentWeapon

// @f4 0x140ebb7a0  game/ai/PlayerCharacter.cpp:10815
namespace ns_PlayerCharacter_CreateMovementController {
class PlayerCharacter;
extern "C" void Actor_CreateMovementController(void* self);
extern "C" void* Actor_QMovementControllerNPC(void* self);
extern "C" void MovementControllerNPC_OnMoveToHigh(void* state);
extern "C" void MovementControllerNPC_SetControlsDriven(void* state);
extern "C" void* IMovementPlayerControlsFilter_TypeString;

extern "C" void PlayerCharacter_CreateMovementController(PlayerCharacter* self)
{
    Actor_CreateMovementController(self);
    if (*reinterpret_cast<void**>(Actor_QMovementControllerNPC(self)) != nullptr) {
        MovementControllerNPC_OnMoveToHigh(*reinterpret_cast<void**>(Actor_QMovementControllerNPC(self)));
        void* state = *reinterpret_cast<void**>(Actor_QMovementControllerNPC(self));
        MovementControllerNPC_SetControlsDriven(state);
        void* rdi;
        if (self != nullptr) {
            rdi = reinterpret_cast<uint8_t*>(self) + 0x4c0;
        } else {
            rdi = nullptr;
        }
        void* obj = *reinterpret_cast<void**>(Actor_QMovementControllerNPC(self));
        void** vtbl = *reinterpret_cast<void***>(obj);
        reinterpret_cast<void(*)(void*, void*, void*)>(vtbl[1])(obj, &IMovementPlayerControlsFilter_TypeString, rdi);
    }
}
}   // namespace ns_PlayerCharacter_CreateMovementController

// @f4 0x140ebb820  game/ai/PlayerCharacter.cpp:10832
namespace ns_PlayerCharacter_UpdateMotionDrivenState {
struct Object;

struct Owner {
    uint8_t unk00[0xdf4];
    uint8_t state;
};

struct Holder {
    void* unk00;
};

Holder* Actor_QMovementControllerNPC(Object* actor);
void MovementControllerNPC_SetControlsDriven(void* object);
void MovementControllerNPC_SetAIDriven(void* object);
void Actor_ClearLookAtTarget(Object* actor);
void Actor_UpdateMotionDrivenState(Object* actor);

void PlayerCharacter_UpdateMotionDrivenState(Object* actor)
{
    Owner* owner = reinterpret_cast<Owner*>(actor);
    uint8_t state = owner->state;

    if (state != 0)
    {
        switch (state)
        {
        case 1:
            MovementControllerNPC_SetAIDriven(Actor_QMovementControllerNPC(actor)->unk00);
            Actor_ClearLookAtTarget(actor);
            break;
        case 2:
            MovementControllerNPC_SetControlsDriven(Actor_QMovementControllerNPC(actor)->unk00);
            break;
        }
        owner->state = 0;
    }

    Actor_UpdateMotionDrivenState(actor);
}
}   // namespace ns_PlayerCharacter_UpdateMotionDrivenState

// @f4 0x140ebc080  game/ai/PlayerCharacter.cpp:12514
namespace ns_PlayerCharacter_ProcessEvent_MenuOpenCloseEvent {
// A form reference: the form pointer and whether the reference is transient.
struct MenuOpenCloseEvent {
    void* MenuName;
    bool bOpening;
};

// The player character.  Only the field used by this function is modelled.
struct PlayerCharacter {
    char padding[0x190];
};

// Two flags carried in the lookup request.
struct QueryFlags {
    bool includeInactive;
    bool includeDisabled;
};

extern "C" {
void* InterfaceStrings_QLoadingMenu();
void AIProcess_SetAllowForceReadyWeapon(void* target, bool value);
void* InterfaceStrings_QTweenMenu();
void* InterfaceStrings_QContainerMenu(void* form);
void* BSTGlobalEvent_EventSource_PickRefStateChangedEvent_ctor(void* storage, void* source);
void BSTEventSource_PickRefStateChangedEvent_Notify(void* target, const void* message);
}

extern void* BSTSingletonSDMBase_pinstanceS_EventSource_PickRefStateChangedEvent;
extern void* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_PickRefStateChangedEvent;

// PlayerCharacter, virtual function slot 1.  src: RTTI
int PlayerCharacter_ProcessEvent_MenuOpenCloseEvent(PlayerCharacter* self, MenuOpenCloseEvent* ref)
{
    void* found = InterfaceStrings_QLoadingMenu();
    if (ref->MenuName == *(void**)found) {
        AIProcess_SetAllowForceReadyWeapon(*(void**)((char*)self - 0x190), !ref->bOpening);
        return Continue;
    }

    void* candidate = InterfaceStrings_QTweenMenu();
    if (ref->MenuName != *(void**)candidate) {
        if (ref->MenuName != *(void**)InterfaceStrings_QContainerMenu(*(void**)candidate))
            return Continue;
    }
    if (ref->bOpening)
        return Continue;

    void* service = BSTSingletonSDMBase_pinstanceS_EventSource_PickRefStateChangedEvent;
    QueryFlags flags = { true, true };
    if (!service) {
        service = BSTGlobalEvent_EventSource_PickRefStateChangedEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_PickRefStateChangedEvent, (char*)BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_EventSource_PickRefStateChangedEvent = service;
    }
    BSTEventSource_PickRefStateChangedEvent_Notify((char*)service + 0x10, &flags);
    return Continue;
}
}   // namespace ns_PlayerCharacter_ProcessEvent_MenuOpenCloseEvent

// @f4 0x140ebc130  game/ai/PlayerCharacter.cpp:15263
namespace ns_PlayerCharacter_ProcessEvent_MenuModeChangeEvent {
extern "C" void Actor_ClearCachedActorValues(void* self, uint32_t value);
extern "C" uint32_t iDeferredHitEffectCount;

struct MenuModeChangeEvent {
    uint64_t MenuName;
    uint8_t bEnteringMenuMode;
};

extern "C" int32_t PlayerCharacter_ProcessEvent_MenuModeChangeEvent(void* self, MenuModeChangeEvent* arEvent)
{
    if (arEvent->bEnteringMenuMode != 0) {
        iDeferredHitEffectCount = 0;
        Actor_ClearCachedActorValues(reinterpret_cast<uint8_t*>(self) - 0x498, 0);
    } else {
        iDeferredHitEffectCount = 0xFFFFFFFF;
    }
    return Continue;
}
}   // namespace ns_PlayerCharacter_ProcessEvent_MenuModeChangeEvent

// @f4 0x140ebc550  game/ai/PlayerCharacter.cpp:12748
uint64_t Actor_ForceUpdateCachedMovementType(uint64_t);

uint32_t PlayerCharacter_ProcessEvent_OtherEventEnabledEvent(uint64_t self, uint64_t arEvent)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arEvent);
    if ((static_cast<uint8_t>((value1 >> 8)) & 1) == 0) {
        return 0;
    }
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arEvent + 0x4);
    if ((static_cast<uint8_t>((value2 >> 8)) & 1) != 0) {
        return 0;
    }
    Actor_ForceUpdateCachedMovementType((self + 0xfffffffffffffb58ULL));
    return 0;
}

// @f4 0x140ebc580  game/ai/PlayerCharacter.cpp:15282
namespace ns_PlayerCharacter_ProcessEvent_PerkValueEvents {
extern "C" void* pPlayer_2;
extern "C" void BGSEntryPoint_HandleEntryPoint(uint32_t id, void* param, float* out);
extern "C" void PerkUtilities_PreloadGrenadeTrajectory();

extern "C" int32_t PlayerCharacter_ProcessEvent_PerkValueEvents(uint8_t* self)
{
    float value = 0.0f;
    BGSEntryPoint_HandleEntryPoint(BGSEntryPoint::MOD_VATS_CRITICAL_COUNT, pPlayer_2, &value);
    *reinterpret_cast<int32_t*>(self + 0x898) = static_cast<int32_t>(value);
    PerkUtilities_PreloadGrenadeTrajectory();
    return Continue;
}
}   // namespace ns_PlayerCharacter_ProcessEvent_PerkValueEvents

// @f4 0x140ebc5d0  game/ai/PlayerCharacter.cpp:15298
namespace ns_PlayerCharacter_ProcessEvent_BGSInventoryListEvent {
// src: modding community (BSIntrusiveRefCounted: the reference count at +8; the last release deletes it)
class TBO_InstanceData {
public:
    virtual void DeletingDestructor(uint32_t flags);  // slot 0: the scalar deleting destructor (1 frees the memory)

    volatile long refCount;  // 08
};

// src: reasoned layout from this function: the value BGSObjectInstance_ctor_TESForm builds (a reference held at +8)
struct PlayerTargetValue {
    void* unk00;                        // 00
    TBO_InstanceData* owner;      // 08 (holds a reference)

    ~PlayerTargetValue() throw()
    {
        TBO_InstanceData* released = owner;
        if (released && _InterlockedDecrement(&released->refCount) == 0) {
            released->DeletingDestructor(1);
        }
    }
};

// src: reasoned layout from this function: the event (a 16-bit kind first, the object at +8)
struct Event {
    uint16_t ChangeType;      // 00
    uint8_t unk02[6];
    void* pObjAffected;       // 08
};

// src: RTTI (PlayerCharacter's event-sink base at +0x40); fields from this function
struct PlayerCharacter {
    uint8_t unk000[0xd60];
    void* target;   // D60 (the object waited for)
};

class PlayerTargetManager;
class PlayerCharacterActorView;
extern PlayerTargetManager* BSTSingletonSDMBase_pinstanceS_ActorEquipManager;  // the manager told about the target
void BGSObjectInstance_ctor_TESForm(PlayerTargetValue* value, void* object, uint32_t flags) throw();  // builds the value for the object
void ActorEquipManager_EquipObject(PlayerTargetManager* manager, PlayerCharacterActorView* player, PlayerTargetValue* value, void* a,
                   uint32_t b, void* c, bool d, bool e, bool f, bool g, bool h) throw();  // hands it to the manager
int32_t Actor_ProcessEvent_BGSInventoryListEvent(PlayerCharacter* sink, Event* event, void* source);  // the base class's handler

// src: RTTI (slot 1 of PlayerCharacter's vtable for its event-sink base at +0x40); the function's name is not known.
// When a kind-2 event names the object at +0xD60, hands that object to BSTSingletonSDMBase_pinstanceS_ActorEquipManager and clears +0xD60; then
// passes the event to the base handler.
int32_t PlayerCharacter_ProcessEvent_BGSInventoryListEvent(PlayerCharacter* sink, Event* arEvtC, void* apSrc)
{
    if (sink->target && arEvtC->ChangeType == BGSInventoryListEvent::AddNewItem && arEvtC->pObjAffected == sink->target) {
        {
            PlayerTargetValue value;
            BGSObjectInstance_ctor_TESForm(&value, sink->target, 0);
            ActorEquipManager_EquipObject(BSTSingletonSDMBase_pinstanceS_ActorEquipManager, reinterpret_cast<PlayerCharacterActorView*>(reinterpret_cast<char*>(sink) - 0x40),
                          &value, 0, 1, 0, false, false, true, false, false);
        }
        sink->target = 0;
    }
    return Actor_ProcessEvent_BGSInventoryListEvent(sink, arEvtC, apSrc);
}
}   // namespace ns_PlayerCharacter_ProcessEvent_BGSInventoryListEvent

// @f4 0x140ebc6a0  game/ai/PlayerCharacter.cpp:13827
// Three floats copied as a block.
struct PlayerCharacter_DoGetEulerAngles_Point
{
    uint32_t x, y, z; // float bits
};

// A result: a kind word with the value sharing its storage.
union PlayerCharacter_DoGetEulerAngles_Result
{
    uint32_t            kind;
    PlayerCharacter_DoGetEulerAngles_Point point;
};

// Reasoned: the record that holds this part at 0x68; its point is at 0x00.
struct PlayerCharacter_DoGetEulerAngles_Outer
{
    PlayerCharacter_DoGetEulerAngles_Point point; // 0x00
};

struct PlayerCharacter_DoGetEulerAngles_Inner
{
    void PlayerCharacter_DoGetEulerAngles(PlayerCharacter_DoGetEulerAngles_Result* result) const;
};

// Copies the record's point into the result, then marks it kind 0.
void PlayerCharacter_DoGetEulerAngles_Inner::PlayerCharacter_DoGetEulerAngles(PlayerCharacter_DoGetEulerAngles_Result* result) const
{
    const PlayerCharacter_DoGetEulerAngles_Outer* outer = reinterpret_cast<const PlayerCharacter_DoGetEulerAngles_Outer*>(reinterpret_cast<const char*>(this) - 0x68);
    result->point.x = outer->point.x;
    result->point.y = outer->point.y;
    uint32_t z = outer->point.z;
    result->kind = 0;
    result->point.z = z;
}

// @f4 0x140ebd140  game/ai/PlayerCharacter.cpp:2316
namespace ns_PlayerCharacter_PositionPlayerExterior {
class BGSLocation {
public:
    void LoadLocation();
    void UnloadLocation();

    unsigned char locationData[0x108];
    volatile int loadCount;
};

class TESObjectCELL {
public:
    BGSLocation* GetLocation();
};

class TESWorldSpace {
public:
    TESObjectCELL* GetCellFromKey(unsigned int key) const;
    BGSLocation* GetLocationForWorldCoord(const NiPoint3& position) const;
    TESObjectCELL* LoadCell(int x, int y);
};

class TESDataHandler {
public:
    TESObjectCELL* NewCell(const char* editorID, int x, int y, TESWorldSpace* worldSpace);
};

class TES {
public:
    void CancelMasterFileLoads();
    void ResumeMasterFileLoads();
};

class PlayerCharacter {
public:
    void ClearCellsIfTargetNotLoaded(TESObjectCELL* cell, TESWorldSpace* worldSpace);

protected:
    void PositionPlayer(const NiPoint3& position, const NiPoint3& rotation, TESObjectCELL* cell, bool resetWeather);
    void PositionPlayerExterior(const NiPoint3& position, const NiPoint3& rotation, TESWorldSpace* worldSpace,
                                bool resetWeather);
};

class BGSEncounterZone;
void* ResolveCachedOrCreatedData(void* owner);
extern "C" void SetZoneAttachDetachTimes(BGSEncounterZone* zone);
extern "C" TES* tes_2;
extern "C" TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern "C" PlayerCharacter* pPlayer_2;
inline float FloorCoordinate(float coordinate)
{
    const float integral = static_cast<float>(static_cast<int>(coordinate));
    return coordinate - integral >= 0.0f ? integral : integral - 1.0f;
}

// src: PC_PDB_2019 0x140ebd140
void PlayerCharacter::PositionPlayerExterior(const NiPoint3& aPos, const NiPoint3& aAngle,
                                             TESWorldSpace* apWorld, bool abResetWeather)
{
    if (!apWorld)
        return;

    tes_2->CancelMasterFileLoads();
    const int x = static_cast<int>(FloorCoordinate(aPos.x)) >> 12;
    const int y = static_cast<int>(FloorCoordinate(aPos.y)) >> 12;
    const unsigned int key = (static_cast<unsigned int>(static_cast<short>(x)) << 16) | static_cast<unsigned short>(y);
    TESObjectCELL* cell = apWorld->GetCellFromKey(key);
    BGSLocation* location = cell ? cell->GetLocation() : apWorld->GetLocationForWorldCoord(aPos);
    if (location && location->loadCount > 0)
        location->LoadLocation();
    else
        location = 0;

    SetZoneAttachDetachTimes(static_cast<BGSEncounterZone*>(ResolveCachedOrCreatedData(apWorld)));
    ClearCellsIfTargetNotLoaded(cell, apWorld);
    if (!cell) {
        cell = apWorld->LoadCell(x, y);
        if (!cell)
            cell = BSTSingletonSDMBase_pinstanceS_TESDataHandler->NewCell(0, x, y, apWorld);
    }

    if (location)
        location->UnloadLocation();
    tes_2->ResumeMasterFileLoads();
    if (cell)
        pPlayer_2->PositionPlayer(aPos, aAngle, cell, abResetWeather);
}
}   // namespace ns_PlayerCharacter_PositionPlayerExterior

// @f4 0x140ebdd20  game/ai/PlayerCharacter.cpp:12330
#pragma push_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
namespace ns_PlayerCharacter_AIControlledActivate {
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x140ebdd20 (function name and locals)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types; template parameter names (T, TObject, TUntyped, Manager, TFlagWord, TOwner) are ours; bytes no
// member names are gaps named by their offset)

class TESBoundObject;
struct LOADED_REF_DATA;
class BGSInventoryList;
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent { struct Event; }
namespace ActorValueEvents { struct ActorValueChangedEvent; }

// src: PDB 1.10.155 (member, the default and copy constructors, the destructor, the assignment from a pointer, the
// dereference, getPtr, the comparison with a pointer and the conversion, Acquire and Release)
template <class TObject>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& arPtr) : m_pObject(arPtr.m_pObject) { m_pObject = Acquire(arPtr.m_pObject); }
    ~NiPointer() throw() { Release(m_pObject); }
    NiPointer& operator=(TObject* apObject)
    {
        if (m_pObject != apObject)
        {
            TObject* pOldObject = m_pObject;
            m_pObject = Acquire(apObject);
            Release(pOldObject);
        }
        return *this;
    }
    operator TObject*() const { return m_pObject; }
    TObject* operator->() const { return m_pObject; }
    TObject* getPtr() const { return m_pObject; }
    bool operator!=(TObject* pObject) const { return m_pObject != pObject; }
protected:
    TObject* Acquire(TObject* apObject)
    {
        if (apObject)
            apObject->IncRefCount();
        return apObject;
    }
    void Release(TObject* apObject) throw()
    {
        if (apObject)
            apObject->DecRefCount();
    }
    TObject* m_pObject;
};

// src: PDB 1.10.155 (the class template, its nested class Entry: the members, IsValid, QAge and IsInUse)
template <class TUntyped>
class BSPointerHandleManager
{
public:
    class Entry
    {
    public:
        bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3e00000; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries (src: PDB 1.10.155), the handle table: one
// instance of a class-template static the shared map does not name, read through its placeholder
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// src: PDB 1.10.155 (the interface: GetSmartPointer and its parameters); GetSmartPointer as the engine's header
// defines it, with the bodies of the game's own copies of this instance (0x14000ab60 and 0x14000ac90): the handle's
// entry gives the object, kept only while the entry is in use, of the handle's age, and still names that entry; the
// non-const overload also clears a stale handle
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
    {
        if (aHandle.iBits != 0)
        {
            const unsigned int uiEntryIndex = aHandle.iBits & 0x1fffff;
            const unsigned int uiEntryAge = aHandle.iBits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rentry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiEntryIndex];
            spSmartPointerOut = static_cast<T*>(rentry.spPointer.getPtr());
            if (!rentry.IsValid(uiEntryAge) || (spSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex)
            {
                aHandle.iBits = 0;
                spSmartPointerOut = 0;
            }
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
    {
        if (aHandle.iBits != 0)
        {
            const unsigned int uiEntryIndex = aHandle.iBits & 0x1fffff;
            const unsigned int uiEntryAge = aHandle.iBits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rentry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiEntryIndex];
            spSmartPointerOut = static_cast<T*>(rentry.spPointer.getPtr());
            if (!rentry.IsValid(uiEntryAge) || (spSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex)
                spSmartPointerOut = 0;
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
};

// src: PDB 1.10.155 (base over NiPointer<TESObjectREFR>, the constructors and their parameters)
template <class Manager>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR>
{
public:
    BSPointerHandleSmartPointer(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        Manager::GetSmartPointer(ahHandle, *this);
    }
    BSPointerHandleSmartPointer(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        Manager::GetSmartPointer(ahHandle, *this);
    }
};

// AIProcess::GetCurrentFurniture (src: PDB 1.10.155): the shared map bears only a placeholder-kind name at this address.
unsigned int* AIProcess_GetCurrentFurnitureHandle(void* apProcess, unsigned int* apOutHandle) throw();

// UI's singleton instance pointer (src: PDB 1.10.155: the function-local static pinstanceS of
// BSTSingletonSDMBase<UI>::QInstancePtr), read through its placeholder
class UI
{
public:
    unsigned char unknown000[0x1e0];
    unsigned int uiMenuMode;
    unsigned char unknown1e4[0x250 - 0x1e4];
};
extern UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;

// BSInputEnableManager's singleton instance pointer (src: PDB 1.10.155), read through its placeholder
class BSInputEnableManager;
bool BSInputEnableManager_UserEventEnabled(const BSInputEnableManager* apThis, unsigned int auiUserEventFlags) throw();
extern BSInputEnableManager* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;

// src: PDB 1.10.155 (class, QCameraEquals; its private access and this call imply the friend line below)
class PlayerCamera;
bool PlayerCamera_QCameraEquals(const PlayerCamera* apThis, unsigned int auiState) throw();
extern PlayerCamera* BSTSingletonSDMBase_pinstanceS_PlayerCamera;

// TESObjectREFR::ActivateRef (src: PC_PDB_2019 0x14040c750): shared TESObjectREFR.h declares no methods, call by FUN name
bool TESObjectREFR_ActivateRef(TESObjectREFR* apThis, TESObjectREFR* apActionRef, TESBoundObject* apObjecttoGet, int aiCount, bool abDefaultProcessingOnly, bool abFromScript, bool abLooping) throw();

// src: PDB 1.10.155 (base; the size, 0xe10)
class PlayerCharacter : public Actor
{
public:
    bool AIControlledActivate() throw();
    unsigned char unknown490[0xe10 - 0x490];
};

struct BGSAwakeSoundData;

// ExtraDataList::GetCreatureAwakeSound / SetCreatureAwakeSound (src: PC_PDB_2019 0x14008b4f0 / 0x1400875f0)
bool ExtraDataList_GetCreatureAwakeSound(const ExtraDataList* apThis, BGSAwakeSoundData& arData) throw();
void ExtraDataList_SetCreatureAwakeSound(ExtraDataList* apThis, const BGSAwakeSoundData* apData) throw();

// src: PDB 1.10.155 (members, the default constructor)
class BSSoundHandle
{
public:
    BSSoundHandle() : iSoundID(0xffffffff), bAssumeSuccess(false), eState(0) {}
    bool Play() throw();
    bool IsPlaying() const throw();
    // BSSoundHandle::IsValid (src: PDB 1.10.155): the shared map has no name at this address.
    bool IsValid() const throw();
    unsigned int iSoundID;
    bool bAssumeSuccess;
    unsigned char eState;
};

extern const float real_3f800000;

// src: PDB 1.10.155 (the nested enumeration State with its enumerators, the members and the default constructor)
struct BGSAwakeSoundData
{
    enum State
    {
        ASD_PLAYING = 0,
        ASD_PAUSED = 1,
        ASD_STOPPED = 2,
        ASD_COUNT = 3
    };
    BGSAwakeSoundData() : uiSoundFormID(0), fVolume(real_3f800000), eState(ASD_PLAYING) {}
    BSSoundHandle hSound;
    unsigned int uiSoundFormID;
    float fVolume;
    State eState;
};

// src: PDB 1.10.155 (the sound descriptor interface, its nested resolution data)
class BSISoundDescriptor
{
public:
    struct ExtraResolutionData;
    virtual ~BSISoundDescriptor();
};

// src: PDB 1.10.155 (bases)
class BGSSoundDescriptorForm : public TESForm, public BSISoundDescriptor
{
};

BSAudioManager* BSAudioManager_QInstance() throw();
bool BSAudioManager_GetSoundHandle(BSAudioManager* apThis, BSSoundHandle& arHandle, const BSISoundDescriptor& arDescriptor, float afDistance, unsigned int auiUsageFlags, BSISoundDescriptor::ExtraResolutionData* apData) throw();

namespace TESAudio
{
    // src: PC_PDB_2019 0x140c8e910
    BGSSoundDescriptorForm* GetNoActivationSound() throw();
}

// src: PC_PDB_2019 0x140ebdd20
bool PlayerCharacter::AIControlledActivate() throw()
{
    bool bCannotActivate = false;
    bool bActivateFailed = false;
    if (!(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->uiMenuMode > 0 || static_cast<bool>((reinterpret_cast<unsigned int&>(m_uFlags) >> 31) & 1)))
    {
    if (!BSInputEnableManager_UserEventEnabled(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, 4))
        bCannotActivate = true;
    if (PlayerCamera_QCameraEquals(BSTSingletonSDMBase_pinstanceS_PlayerCamera, 5))
        bCannotActivate = true;
    if (!bCannotActivate)
    {
        unsigned int uiFurnitureHandle;
        unsigned int* pFurnitureHandle = AIProcess_GetCurrentFurnitureHandle(pCurrentProcess, &uiFurnitureHandle);
        {
            BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spcurrentfur(*reinterpret_cast<const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >*>(pFurnitureHandle));
            if (spcurrentfur)
                bActivateFailed = !TESObjectREFR_ActivateRef(spcurrentfur.getPtr(), this, 0, 1, false, false, false);
            else
                bActivateFailed = true;
        }
    }
    if (bCannotActivate || bActivateFailed)
    {
    BGSAwakeSoundData localData;
    ExtraDataList_GetCreatureAwakeSound(spExtraList.pPtr, localData);
    BGSSoundDescriptorForm* pNoActivationSound = TESAudio::GetNoActivationSound();
    if (pNoActivationSound && !localData.hSound.IsValid())
        BSAudioManager_GetSoundHandle(BSAudioManager_QInstance(), localData.hSound, *pNoActivationSound, 0.0f, 0x10, 0);
    if (!localData.hSound.IsPlaying())
        localData.hSound.Play();
    ExtraDataList_SetCreatureAwakeSound(spExtraList.pPtr, &localData);
    }
    }
    return !bActivateFailed && !bCannotActivate;
}
}   // namespace ns_PlayerCharacter_AIControlledActivate
#pragma pop_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")

// @f4 0x140ebe2a0  game/ai/PlayerCharacter.cpp:3611
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
namespace ns_PlayerCharacter_PreloadLinkedAreas {
#define BSSCRAPARRAY_SPECIAL_MEMBERS
class TESObjectCELL : public TESForm {
public:
  bool TestFlag(unsigned bit) const { return (iFormFlags >> bit) & 1; }
};
class TESObjectREFR;
class TESWorldSpace;
struct TES {
  char grids[0x58];
  TESObjectCELL *pInteriorCell;
  TESObjectCELL **pInteriorBuffer;
  char loadingState[0xc5 - 0x68];
  bool bRunningCellTests, bRunningCellTests2;
};
class PlayerCharacter {
  char referenceData[0xb8];
  TESObjectCELL *pParentCell;
  char playerData[0xe00 - 0xc0];
  unsigned char playerFlags;

protected:
  void PreloadLinkedAreas() throw();
};
struct LoadedReferenceMap {
  BSReadWriteLock Lock;
  struct {
    void *allocator;
    char table;
  } ReferenceMap;
};
struct BGSLoadedReferenceCollection {
  char lists[0x150];
  LoadedReferenceMap TeleportDoorMap;
};
extern BGSLoadedReferenceCollection *pLoadedReferenceCollection;
extern TES *tes_2;
extern ExteriorCellLoader *pExteriorCellLoader;
extern bool bPreloadLinkedAreas_uValue_str;
extern float fTeleportPreloadDistance_uValue_str;
extern unsigned LoadedReferenceMap_GetCount(LoadedReferenceMap *) throw();
extern void BSReadWriteLock_LockForRead(void *) throw();
extern void BSReadWriteLock_UnlockRead(void *) throw();
extern unsigned TES_GetInteriorBufferSize(const TES *) throw();
extern void TES_RemoveCellFromInteriorBuffer(TES *, TESObjectCELL *) throw();
extern TESWorldSpace *TES_GetWorldSpace(const TES *) throw();
extern void ExteriorCellLoader_CancelAllCellLoads(ExteriorCellLoader *) throw();
extern bool TES_ClearOldestBufferedCell(TES *) throw();
extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern bool BSTArrayBase_InitialReserve(BSTArrayBase *, void *, unsigned, unsigned) throw();
extern const void *BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
template <class T> struct BSScrapArray : BSScrapArrayAllocator, BSTArrayBase {
  BSScrapArray(unsigned capacity) {
    BSTArrayBase_ctor(this);
    struct Functor {
      const void **vtable;
      BSScrapArrayAllocator *allocator;
    };
    Functor allocator = {BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, this};
    BSTArrayBase_InitialReserve(this, &allocator, capacity, sizeof(T));
  }
  ~BSScrapArray() {
    if (data) {
      Deallocate();
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  struct IteratorBase {};
  struct Iterator : IteratorBase {
    T *p;
    explicit Iterator(T *cursor) : p(cursor) {}
    T &operator*() const { return *p; }
    bool operator!=(const Iterator &rhs) const { return p != rhs.p; }
    void operator++() { ++p; }
  };
  bool empty() const { return size == 0; }
  Iterator begin() { return Iterator(empty() ? 0 : static_cast<T *>(data)); }
  Iterator end() {
    return Iterator(empty() ? 0 : static_cast<T *>(data) + size);
  }
  int Find(T value) {
    int found = -1;
    unsigned i = 0;
    if (size) {
      T *items = static_cast<T *>(data);
      for (; i < size && found == -1; ++i, ++items)
        if (*items == value)
          found = i;
    }
    return found;
  }
};
struct CollectDoors {
  float &fmaxdistsq;
  BSScrapArray<TESObjectREFR *> &doorA;
};
struct HandleCell {
  BSScrapArray<TESObjectCELL *> &cellA;
  unsigned &uiintindex;
  unsigned &uimaxints;
};
struct HandleDoor {
  bool &bqueuedexterior;
  HandleCell &handleCellFunc;
};
extern void BSTScatterTableBase_ForEachImpl_lambda_81a98a73(void *, CollectDoors &) throw();
extern void PlayerCharacter_lambda_419f76bc_operator_call(HandleCell *, TESObjectCELL *) throw();
extern int PlayerCharacter_lambda_c4e693f9_operator_call(HandleDoor *, TESObjectREFR *) throw();

// src: PC_PDB_2019 0x140ebe2a0
void PlayerCharacter::PreloadLinkedAreas() throw() {
  if (!bPreloadLinkedAreas_uValue_str || (playerFlags & 0x10) || !pParentCell ||
      pParentCell->TestFlag(4) || tes_2->bRunningCellTests ||
      tes_2->bRunningCellTests2)
    return;
  LoadedReferenceMap &doors = pLoadedReferenceCollection->TeleportDoorMap;
  bool foundDoors = false;
  unsigned count = LoadedReferenceMap_GetCount(&doors);
  if (count) {
    BSScrapArray<TESObjectREFR *> doorA(count);
    float fmaxdistsq = fTeleportPreloadDistance_uValue_str * fTeleportPreloadDistance_uValue_str;
    {
      CollectDoors collect = {fmaxdistsq, doorA};
      LoadedReferenceMap *lock = &doors;
      BSReadWriteLock_LockForRead(lock);
      BSTScatterTableBase_ForEachImpl_lambda_81a98a73(&doors.ReferenceMap.table, collect);
      if (lock)
        BSReadWriteLock_UnlockRead(lock);
    }
    if (doorA.size) {
      foundDoors = true;
      bool bqueuedexterior = !tes_2->pInteriorCell;
      unsigned uimaxints = TES_GetInteriorBufferSize(tes_2);
      unsigned uiintindex = 0;
      BSScrapArray<TESObjectCELL *> cellA(uimaxints);
      HandleCell handleCellFunc = {cellA, uiintindex, uimaxints};
      PlayerCharacter_lambda_419f76bc_operator_call(&handleCellFunc, tes_2->pInteriorCell);
      {
        HandleDoor handleDoor = {bqueuedexterior, handleCellFunc};
        for (auto it = doorA.begin(), last = doorA.end(); it != last; ++it)
          if (PlayerCharacter_lambda_c4e693f9_operator_call(&handleDoor, *it) != 1)
            break;
      }
      if (uiintindex < uimaxints) {
        for (unsigned i = 0; i < uimaxints; ++i) {
          TESObjectCELL *cell = tes_2->pInteriorBuffer[i];
          if (cell && cellA.Find(cell) == -1) {
            TES_RemoveCellFromInteriorBuffer(tes_2, cell);
            --i;
          }
        }
      }
    }
  }
  if (!foundDoors) {
    if (tes_2->pInteriorCell && TES_GetWorldSpace(tes_2)) {
      ExteriorCellLoader_CancelAllCellLoads(pExteriorCellLoader);
      TES_ClearOldestBufferedCell(tes_2);
    }
    unsigned i = 0;
    while (TESObjectCELL *cell = tes_2->pInteriorBuffer[i]) {
      if (cell != tes_2->pInteriorCell)
        TES_RemoveCellFromInteriorBuffer(tes_2, cell);
      else
        ++i;
    }
  }
}
}   // namespace ns_PlayerCharacter_PreloadLinkedAreas
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")

// @f4 0x140ebf3f0  game/ai/PlayerCharacter.cpp:5450
namespace ns_PlayerCharacter_SetWeaponMagicDrawn {
// src: modding community (ObjectRefHandle: a 32-bit handle, returned through the caller's buffer)
struct PlayerSlotHandle {
    uint32_t value;

    PlayerSlotHandle(const PlayerSlotHandle& other) : value(other.value) {}
};

// src: reasoned layout from this function: a global holding a handle at +0x64 and a byte at +0x1A6
struct PlayerSlotTracker {
    uint8_t unk000[0x64];
    uint32_t handle;   // 64
    uint8_t unk068[0x1a6 - 0x68];
    bool flag1A6;      // 1A6
};

extern PlayerSlotTracker* BSTSingletonSDMBase_pinstanceS_PlayerCamera;

// src: RTTI (.?AVPlayerCharacter@@); the two handle getters used here
class PlayerSlotCharacter {
public:
    PlayerSlotHandle Actor_GetActorHandle();
    PlayerSlotHandle Actor_GetMountHandle();
};

// src: RTTI (PlayerCharacter, its base at +0x128); fields from this function
struct PlayerCharacter {
    uint8_t unk000[0xb98];
    float fEncumberedTimer;  // B98 (reset to -FLT_MAX)
};

void Actor_SetWeaponMagicDrawn(PlayerCharacter* base, bool flag);  // the base class's version of this slot

// src: RTTI (slot 33 of PlayerCharacter's vtable for its base at +0x128); the function's name is not known. When one
// of the player's two handles is the tracker's, sets the tracker's byte (the first handle stores the inverse of the
// flag, the second stores true); then resets +0xB98 and runs the base slot.
void PlayerCharacter_SetWeaponMagicDrawn(PlayerCharacter* base, bool abDrawn)
{
    PlayerSlotCharacter* player = reinterpret_cast<PlayerSlotCharacter*>(reinterpret_cast<char*>(base) - 0x128);
    PlayerSlotTracker* tracker = BSTSingletonSDMBase_pinstanceS_PlayerCamera;
    if (player->Actor_GetActorHandle().value == tracker->handle) {
        BSTSingletonSDMBase_pinstanceS_PlayerCamera->flag1A6 = !abDrawn;
    } else {
        tracker = BSTSingletonSDMBase_pinstanceS_PlayerCamera;
        if (player->Actor_GetMountHandle().value == tracker->handle) {
            BSTSingletonSDMBase_pinstanceS_PlayerCamera->flag1A6 = true;
        }
    }
    base->fEncumberedTimer = -FLT_MAX;
    Actor_SetWeaponMagicDrawn(base, abDrawn);
}
}   // namespace ns_PlayerCharacter_SetWeaponMagicDrawn
