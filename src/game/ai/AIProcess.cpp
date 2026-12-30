// Functions of game/ai/AIProcess in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "TESForm.h"
#include "BSTArray.h"
#include <new>
#include <string.h>
#include <intrin.h>
#include <type_traits>
#include "BSSpinLock.h"
#include <stdint.h>
#include "BSSimpleList.h"
#include "NiRefObject.h"
#include "TESObjectREFR.h"
#include <float.h>
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "BSScrapArray.h"
#include "shared/ArrayQuickSortFunctor.h"
#include "shared/BGSEquipIndex.h"
#include "shared/BGSObjectInstance.h"
#include "shared/Collector.h"
#include "shared/Form.h"
#include "shared/HandleOwner.h"
#include "shared/InitializedOwner.h"
#include "shared/ListNode.h"
#include "shared/ManagedObject.h"
#include "shared/MatchContext.h"
#include "shared/Member28_Object.h"
#include "shared/Member40_Object.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/PointerList.h"
#include "shared/ReadWriteLock.h"
#include "shared/SortList.h"
#include "shared/Sorter.h"
#include "shared/ValueChainNode.h"
#include "shared/Vector3.h"
#include "BSExtraData.h"
#include "BSHandleRefObject.h"
#include "shared/HandleManager.h"
#include "BSPointerHandle.h"
#include "BSFixedString.h"
#include "NiAVObject.h"
#include "shared/TESObjectWEAP.h"
#include "MagicTarget.h"
#include "shared/IProcedure.h"
#include "NiPointer.h"
#include "shared/ContainerObject.h"
#include "fields/AIProcess.h"
#include "fields/Actor.h"
#include "shared/BSISoundDescriptor.h"
#include "types/BGSSoundDescriptorForm.h"
#include "types/BGSEquipSlot.h"
#include "types/EquippedItemData.h"
#include "types/BSAudioManager.h"
#include "types/BSPathingGoal.h"
#include "types/BGSProcessContext.h"
#include "enums/ACQUIRE_TYPE.h"
#include "enums/BSContainer.h"
#include "enums/PACKAGE_OBJECT_TYPE.h"
#include "enums/PACKAGE_PROCEDURE_TYPE.h"

// @f4 0x140e27ec0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_AIProcess_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool AIProcess_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_AIProcess_lambda_3917b636_operator_call

// @f4 0x140e27f10  bsmain/BSQueuedResourceCollection.h:251
namespace ns_AIProcess_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool AIProcess_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_AIProcess_lambda_4b841932_operator_call

// @f4 0x140e27f60  game/ai/AIProcess.cpp:119
namespace ns_AIProcessUtils_UnLockDoorsatLocation {
// Unlocks a door reference for an AI actor and, when the door has a teleport
// partner, makes the connected cells public as well.
// Real name: AIProcessUtils::UnLockDoorsatLocation  // src: PDB 1.10.155

struct TESObjectREFR;
struct Actor;

// src: PDB 1.10.155
struct ActorVTable
{
    unsigned char pad0[0x600];
    bool (*IsDead)(Actor* apActor, bool abKill);
};

struct Actor
{
    ActorVTable* vtable;
};

struct IKeywordFormBase;

// src: PDB 1.10.155
struct IKeywordFormBaseVTable
{
    unsigned char pad0[8];
    bool (*HasKeyword)(IKeywordFormBase* apBase, unsigned __int64 aKeyword, void* apUnk);
};

struct IKeywordFormBase
{
    IKeywordFormBaseVTable* vtable;
};

// src: PDB 1.10.155
struct TESBoundObject
{
    unsigned char pad0[0x1a];
    unsigned char cFormType;
};

// src: PDB 1.10.155
struct TESObjectREFR
{
    unsigned char pad0[0x50];
    IKeywordFormBase keywordFormBase;
    unsigned char pad1[0x88];
    TESBoundObject* data;
};

extern "C"
{
    extern unsigned __int64 KeywordNoPackageLockUnlockDO_SC_pForm;

    BSExtraData* TESObjectREFR_GetTeleport(TESObjectREFR* apSelf);
    bool TESObjectREFR_IsAnOwner(TESObjectREFR* apRef, Actor* apActor, bool aIsTeleport, bool aBool);
    void* TESObjectREFR_GetLock(TESObjectREFR* apRef);
    void TESObjectREFR_UnLock(TESObjectREFR* apRef);
    void DoorTeleportData_SetConnectedCellsPublic(BSExtraData* apTeleport, TESObjectREFR* apRef, bool aBool);
}

bool AIProcessUtils_UnLockDoorsatLocation(TESObjectREFR* apRef, Actor* aiFilterData)
{
    if (aiFilterData != nullptr
        && !aiFilterData->vtable->IsDead(aiFilterData, false)
        && apRef != nullptr
        && apRef->data->cFormType == 32)
    {
        BSExtraData* teleport = TESObjectREFR_GetTeleport(apRef);
        if (TESObjectREFR_IsAnOwner(apRef, aiFilterData, teleport != nullptr, true))
        {
            void* lock = TESObjectREFR_GetLock(apRef);
            unsigned __int64 noPackageKeyword = KeywordNoPackageLockUnlockDO_SC_pForm;
            if (lock != nullptr
                && (noPackageKeyword == 0
                    || !apRef->keywordFormBase.vtable->HasKeyword(
                           &apRef->keywordFormBase, noPackageKeyword, nullptr)))
            {
                TESObjectREFR_UnLock(apRef);
                if (teleport != nullptr)
                    DoorTeleportData_SetConnectedCellsPublic(teleport, apRef, true);
            }
        }
    }
    return false;
}
}   // namespace ns_AIProcessUtils_UnLockDoorsatLocation

// @f4 0x140e28030  game/ai/AIProcess.cpp:151
namespace ns_AIProcessUtils_LockDoorsatLocation {
extern "C" {
void* TESObjectREFR_GetTeleport(void* a);
bool TESObjectREFR_IsAnOwner(void* a, void* b, bool c, bool d);
void* TESObjectREFR_GetLock(void* a);
void TESObjectREFR_Lock(void* a);
void DoorTeleportData_SetConnectedCellsPublic(void* a, void* b, int c);
extern void* KeywordNoPackageLockUnlockDO_SC_pForm;
}

struct A2 { void** vtbl; };

struct TESBoundObject { char pad[0x1a]; uint8_t flags; };

struct Sub50 { void** vtbl; };

struct TESObjectREFR {
    char pad0[0x50];
    Sub50 sub50;
    char pad1[0xe0 - 0x50 - sizeof(Sub50)];
    TESBoundObject* data_pObjectReference;
};

typedef bool (*VFn0)(A2*, int);
typedef bool (*VFn1)(Sub50*, void*, int);

// Validates the object's current state before registering a deferred callback.  src: reasoned name
bool AIProcessUtils_LockDoorsatLocation(TESObjectREFR* apRef, A2* aiFilterData)
{
    if (!aiFilterData)
        return false;
    if (((VFn0)aiFilterData->vtbl[0x600 / sizeof(void*)])(aiFilterData, 0))
        return false;
    if (!apRef)
        return false;
    if (apRef->data_pObjectReference->flags != 0x20)
        return false;

    bool flag = false;
    void* p = TESObjectREFR_GetTeleport(apRef);
    if (p)
        flag = true;
    if (!TESObjectREFR_IsAnOwner(apRef, aiFilterData, flag, true))
        return false;

    void* q = TESObjectREFR_GetLock(apRef);
    void* d = KeywordNoPackageLockUnlockDO_SC_pForm;
    if (!q)
        return false;

    if (d) {
        if (((VFn1)apRef->sub50.vtbl[1])(&apRef->sub50, d, 0))
            return false;
    }

    TESObjectREFR_Lock(apRef);
    void* r = TESObjectREFR_GetTeleport(apRef);
    if (r)
        DoorTeleportData_SetConnectedCellsPublic(r, apRef, 0);
    return false;
}
}   // namespace ns_AIProcessUtils_LockDoorsatLocation

// @f4 0x140e28120  game/ai/AIProcess.cpp:215
// src: PC_PDB_2019 0x140e28120 (declaration types; members are read and written at byte offsets)

void ActorPackage_ctor(uint8_t*);
void ActorPackage_NullOut(uint8_t*);

uint64_t AIProcess_ctor(uint64_t self)
{
    *(uint64_t*)((uint8_t*)(uint8_t*)(self + (uint64_t)0x18) - 0x18) = (uint64_t)0;
    *(uint64_t*)((uint8_t*)(uint8_t*)(self + (uint64_t)0x18) - 0x10) = (uint64_t)0;
    *(uint64_t*)((uint8_t*)(uint8_t*)(self + (uint64_t)0x18) - 0x8) = (uint64_t)0;
    ActorPackage_ctor((uint8_t*)(self + (uint64_t)0x18));
    *(uint32_t*)((uint8_t*)(uint8_t*)self + 0x48) = 0xbf800000u;
    *(uint64_t*)((uint8_t*)(uint8_t*)self + 0x4c) = (uint64_t)0;
    *(uint64_t*)((uint8_t*)(uint8_t*)self + 0x58) = (uint64_t)0;
    *(uint32_t*)((uint8_t*)(uint8_t*)self + 0x60) = 0;
    *(uint64_t*)((uint8_t*)(uint8_t*)self + 0x68) = (uint64_t)0;
    *(uint64_t*)((uint8_t*)(uint8_t*)self + 0x70) = (uint64_t)0;
    *(uint64_t*)((uint8_t*)(uint8_t*)self + 0x78) = (uint64_t)0;
    *(uint64_t*)((uint8_t*)(uint8_t*)self + 0x80) = (uint64_t)0;
    *(uint64_t*)((uint8_t*)(uint8_t*)self + 0x88) = (uint64_t)0;
    *(uint64_t*)((uint8_t*)(uint8_t*)self + 0x90) = (uint64_t)0;
    *(uint64_t*)((uint8_t*)(uint8_t*)self + 0x98) = (uint64_t)0;
    *(uint32_t*)((uint8_t*)(uint8_t*)self + 0xa0) = 0;
    *(uint64_t*)((uint8_t*)(uint8_t*)self + 0xa8) = (uint64_t)0;
    *(uint32_t*)((uint8_t*)(uint8_t*)self + 0xb0) = 0xff7fffffu;
    *(uint32_t*)((uint8_t*)(uint8_t*)self + 0xb4) = 0xff7fffffu;
    *(uint64_t*)((uint8_t*)(uint8_t*)self + 0xb8) = (uint64_t)0;
    *(uint64_t*)((uint8_t*)(uint8_t*)self + 0xc0) = (uint64_t)0;
    *(uint64_t*)((uint8_t*)(uint8_t*)self + 0xc8) = (uint64_t)0;
    *(uint64_t*)((uint8_t*)(uint8_t*)self + 0xd0) = (uint64_t)0;
    ((uint32_t*)((uint8_t*)(uint8_t*)self + 0xd8))[0] = 0;
    *(uint64_t*)((uint8_t*)(uint8_t*)self + 0xde) = (uint64_t)0x300;
    *(uint8_t*)((uint8_t*)(uint8_t*)self + 0xe6) = (uint8_t)0x0;
    ActorPackage_NullOut((uint8_t*)(self + (uint64_t)0x18));
    return self;
}

// @f4 0x140e28200  game/ai/AIProcess.cpp:3341
extern "C" {
    extern void AIProcess_UpdateHigh_AIProcess_High(void* rcx, void* rdx);
    extern void AIProcess_UpdateMiddleHigh_AIProcess_MiddleHigh(void* rcx, void* rdx);
    extern void AIProcess_UpdateMiddleLow(void* rcx, void* rdx);
    extern void AIProcess_UpdateLow(void* rcx, void* rdx);
}

extern "C" void AIProcess_Update(void* self, void* other)
{
    if (other != nullptr)
    {
        struct RCX_Struct {
            uint64_t field0;
            uint64_t field8;
            uint64_t field10;
        };

        RCX_Struct* rcx_ptr = (RCX_Struct*)self;

        if (rcx_ptr->field10 != 0)
        {
            AIProcess_UpdateHigh_AIProcess_High(self, other);
        }
        else if (rcx_ptr->field8 != 0)
        {
            AIProcess_UpdateMiddleHigh_AIProcess_MiddleHigh(self, other);
        }
        else if (rcx_ptr->field0 != 0)
        {
            AIProcess_UpdateMiddleLow(self, other);
        }
        else
        {
            AIProcess_UpdateLow(self, other);
        }
    }
}

// @f4 0x140e28240  game/ai/AIProcess.cpp:3710
namespace ns_AIProcess_Update_float {
class Actor;
extern "C" void AIProcess_UpdateHigh_float(void* self, void* arg);
extern "C" void AIProcess_UpdateMiddleHigh_float(void* self, void* arg);
extern "C" void AIProcess_UpdateMissedPackages(void* self, void* arg, bool flag);
extern "C" void Actor_Process(void* self, float xmm1);
extern "C" int iSecondsToSleepPerUpdate_uValue_str;

class MiddleHighProcessData;
class HighProcessData;
struct AIProcess {
    uint8_t unk00[8];
    MiddleHighProcessData* pMiddleHigh;
    HighProcessData* pHigh;
};

extern "C" void AIProcess_Update_float(AIProcess* self, Actor* apActor, float afTimeDelta)
{
    if (apActor == nullptr) {
        return;
    }
    if (self->pHigh != nullptr) {
        AIProcess_UpdateHigh_float(self, apActor);
        return;
    }
    if (self->pMiddleHigh != nullptr) {
        AIProcess_UpdateMiddleHigh_float(self, apActor);
        return;
    }
    float limit = static_cast<float>(iSecondsToSleepPerUpdate_uValue_str);
    if (afTimeDelta > limit) {
        AIProcess_UpdateMissedPackages(self, apActor, true);
    }
    Actor_Process(apActor, 0.0f);
}
}   // namespace ns_AIProcess_Update_float

// @f4 0x140e28f10  game/ai/AIProcess.cpp:578
namespace ns_AIProcess_GetCurrentPackageLocation {
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;

class TESPackage;
struct AIProcess
{
    uint8_t unk00[0x20];
    TESPackage* CurrentPackage_pPackage;
    Vector3* GetCurrentPackageLocation(Vector3* out);
};

Vector3* TESPackage_GetLocationCoord(void* target, Vector3* out);

Vector3* AIProcess::GetCurrentPackageLocation(Vector3* out)
{
    Vector3* source;
    Vector3 fallback;

    if (CurrentPackage_pPackage != 0)
    {
        source = TESPackage_GetLocationCoord(CurrentPackage_pPackage, &fallback);
    }
    else
    {
        fallback.x = NiPoint3_ZERO;
        fallback.y = NiPoint3_ZERO_y;
        fallback.z = NiPoint3_ZERO_z;
        source = &fallback;
    }

    out->x = source->x;
    out->y = source->y;
    out->z = source->z;
    return out;
}
}   // namespace ns_AIProcess_GetCurrentPackageLocation

// @f4 0x140e28f80  game/ai/AIProcess.cpp:2712
namespace ns_AIProcess_CheckforNewPackage {
class ActorValueInfo;
class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& value) const;
};

class ActorValue {
public:
    const ActorValueInfo& GetWaitingForPlayer() const { return *waitingForPlayer; }

private:
    char beforeWaitingForPlayer[0x278];
    ActorValueInfo* waitingForPlayer;
};

template <class T> class BSTSingletonImplicit {
public:
    static T& QInstance();
};

class Actor {
public:
    bool CannotEvaluatePackages() const { return (actorFlags >> 4) & 1; }
    float GetWaitingForPlayerValue() const
    {
        return actorValueOwner.GetActorValue(BSTSingletonImplicit<ActorValue>::QInstance().GetWaitingForPlayer());
    }

private:
    char beforeActorValueOwner[0x58];
    ActorValueOwner actorValueOwner;
    char beforeActorFlags[0x440 - 0x60];
    unsigned int actorFlags;
};

class Calendar;
extern "C" Calendar* BSTSingletonSDMBase_pinstanceS_Calendar;
extern "C" float Calendar_GetHour(const Calendar* calendar); // src: reasoned Calendar game hour getter
extern "C" Actor* TESObjectREFR_pPlayerRefr;

struct MiddleLowProcessData {
    int lastPackageEvaluationHour;
};
class MiddleHighProcessData;
class HighProcessData;
class TESPackage;

class AIProcess {
public:
    bool CheckforNewPackage(Actor* actor, bool force);

private:
    bool CheckforNewPackage_High(Actor* actor, bool force);
    bool CheckforNewPackage_MiddleHigh(Actor* actor, bool force);
    bool CheckforNewPackage_Priv(Actor* actor, bool force);

    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    HighProcessData* pHigh;
    char beforeCurrentPackage[sizeof(void*)];
    TESPackage* currentPackage;
};

// src: PC_PDB_2019 0x140e28f80
bool AIProcess::CheckforNewPackage(Actor* apActor, bool abFlag)
{
    bool changed = false;
    if (apActor && !apActor->CannotEvaluatePackages() && apActor != TESObjectREFR_pPlayerRefr) {
        if (pHigh) {
            if (!(apActor->GetWaitingForPlayerValue() >= 1.0f))
                changed = CheckforNewPackage_High(apActor, abFlag);
        } else if (!(apActor->GetWaitingForPlayerValue() >= 1.0f)) {
            if (pMiddleHigh) {
                changed = CheckforNewPackage_MiddleHigh(apActor, abFlag);
            } else {
                bool needsEvaluation = true;
                if (pMiddleLow) {
                    const float hour = Calendar_GetHour(BSTSingletonSDMBase_pinstanceS_Calendar);
                    needsEvaluation = abFlag || !currentPackage || pMiddleLow->lastPackageEvaluationHour != static_cast<int>(hour);
                }
                changed = needsEvaluation && CheckforNewPackage_Priv(apActor, abFlag);
            }
        }
    }
    return changed;
}
}   // namespace ns_AIProcess_CheckforNewPackage

// @f4 0x140e29120  game/ai/AIProcess.cpp:584
namespace ns_AIProcess_ComputeLastTimeProcessed {
struct AIProcess;

struct AIProcess
{
	char pad00[0x48];
	float fHourLastProcessed;
	unsigned int fTimeAdjustmentsMade;
	unsigned int iDateLastProcessed;
    void ComputeLastTimeProcessed();
};

extern float AIProcess_fCurrentGameHour;
extern unsigned int AIProcess_iCurrentGameYear;
extern signed char AIProcess_cCurrentGameDay;
extern unsigned int AIProcess_eCurrentGameMonth;

void AIProcess::ComputeLastTimeProcessed()
{
	float v0 = AIProcess_fCurrentGameHour;
	fTimeAdjustmentsMade = 0;
	fHourLastProcessed = v0;
	unsigned int v1 = AIProcess_cCurrentGameDay;
	iDateLastProcessed = (((AIProcess_iCurrentGameYear << 4) | AIProcess_eCurrentGameMonth) << 9) | v1;
}
}   // namespace ns_AIProcess_ComputeLastTimeProcessed

// @f4 0x140e29160  game/ai/AIProcess.cpp:592
namespace ns_AIProcess_IsWandering {
struct AIProcess;
struct TESPackage;
struct Glob;
struct Elem3_0;

struct AIProcess
{
	char pad00[0x20];
	TESPackage* CurrentPackage_pPackage;
	char pad28[0xc];
	unsigned int CurrentPackage_iCurrentProcedureIndex;
    unsigned char IsWandering();
};

struct TESPackage
{
	char pad00[0xc0];
	int ePROCEDURE_TYPE;
};

struct Glob
{
	Elem3_0* a0[1];
};

struct Elem3_0
{
	unsigned int a0[1];
};

extern Glob Procedure_Action;
unsigned __int64 AIProcess_GetRunOncePackage_AIProcess_MiddleHigh();
unsigned int AIProcess_GetRunOnceProcedureIndex(AIProcess*);

unsigned char AIProcess::IsWandering()
{
	TESPackage* p202 = CurrentPackage_pPackage;
	Elem3_0* v4;
	v4 = (Elem3_0*)p202;
	if (p202)
	{
	int uc02 = p202->ePROCEDURE_TYPE;
	unsigned __int64 middleHigh = AIProcess_GetRunOncePackage_AIProcess_MiddleHigh();
	unsigned int v2;
	if (middleHigh)
	{
	unsigned int runOnceProcedureIndex = AIProcess_GetRunOnceProcedureIndex(this);
	v2 = (unsigned int)runOnceProcedureIndex;
	}
	else
	{
	v2 = CurrentPackage_iCurrentProcedureIndex;
	}
	Elem3_0* v3 = Procedure_Action.a0[uc02];
	if (v3->a0[(int)v2] == 1)
	{
	return 1;
	}
	v4 = v3;
	}
	return 0;
}
}   // namespace ns_AIProcess_IsWandering

// @f4 0x140e291d0  game/ai/AIProcess.cpp:601
struct FloatState
{
    uint8_t unknown000[0x48];
    float unknown048;
    float unknown04c;
};

void AIProcess_SetLastTimeProcessed(FloatState* object, float value, uint8_t flag)
{
    if (flag)
    {
        object->unknown04c = 0.0f;
        object->unknown048 = value;
    }
    else
    {
        float delta = value - object->unknown048;
        object->unknown048 = value;
        object->unknown04c = delta + object->unknown04c;
    }
}

// @f4 0x140e29200  game/ai/AIProcess.cpp:616
namespace ns_AIProcess_GetProcessedDay {
class MiddleLowProcessData;
class ActorPackageData;
struct AIProcess {
    MiddleLowProcessData* pMiddleLow; void* f08; void* f10; void* f18; void* f20;
    ActorPackageData* CurrentPackage_pData; void* f30; void* f38; void* f40; void* f48;
    unsigned int iDateLastProcessed;
    unsigned int GetProcessedDay();
};

// src: reasoned — 9-bit field read at offset 0x50
unsigned int AIProcess::GetProcessedDay()
{
    return iDateLastProcessed & 0x1ff;
}
}   // namespace ns_AIProcess_GetProcessedDay

// @f4 0x140e29210  game/ai/AIProcess.cpp:622
namespace ns_AIProcess_GetProcessedMonth {
// An object with packed flags at +0x50.  src: reasoned name
struct AIProcess {
    char unknown000[0x50];
    uint32_t iDateLastProcessed;

    uint32_t AIProcess_GetProcessedMonth() const;
};

// The 4-bit field at bit 9.
uint32_t AIProcess::AIProcess_GetProcessedMonth() const
{
    return (iDateLastProcessed >> 9) & 15;
}
}   // namespace ns_AIProcess_GetProcessedMonth

// @f4 0x140e29220  game/ai/AIProcess.cpp:628
namespace ns_AIProcess_GetProcessedYear {
// An object with packed flags at +0x50.  src: reasoned name
struct AIProcess {
    char unknown000[0x50];
    uint32_t iDateLastProcessed;

    uint32_t AIProcess_GetProcessedYear() const;
};

// The 14-bit field at bit 13.
uint32_t AIProcess::AIProcess_GetProcessedYear() const
{
    return (iDateLastProcessed >> 13) & 16383;
}
}   // namespace ns_AIProcess_GetProcessedYear

// @f4 0x140e29240  game/ai/AIProcess.cpp:1269
// Reasoned: writes a value through an optional pointer.
struct AIProcess_SetPackageEvaluateHour_Slot
{
    uint32_t* target;
    void AIProcess_SetPackageEvaluateHour(uint32_t value);
};

void AIProcess_SetPackageEvaluateHour_Slot::AIProcess_SetPackageEvaluateHour(uint32_t value)
{
    if (target)
        *target = value;
}

// @f4 0x140e29260  game/ai/AIProcess.cpp:1276
// Reasoned: the value behind an optional pointer, or 0.
struct AIProcess_GetPackageEvaluateHour_Slot
{
    uint32_t* source;
    uint32_t AIProcess_GetPackageEvaluateHour() const;
};

uint32_t AIProcess_GetPackageEvaluateHour_Slot::AIProcess_GetPackageEvaluateHour() const
{
    return source ? *source : 0;
}

// @f4 0x140e29280  game/ai/AIProcess.cpp:634
namespace ns_AIProcess_SetLocationForPackage {
class Actor;
struct TESObjectREFR
{
    uint8_t unk00[0x28];
    uint32_t m_uiRefCount;
};

class TESPackage;
struct AIProcess
{
    uint8_t unk00[0x20];
    TESPackage* CurrentPackage_pPackage;
    uint8_t unk28[0x98];
    uint32_t hGenericLocation;
    uint32_t hGenericSecondLocation;
    TESObjectREFR* SetLocationForPackage(Actor* arg, bool flag);
};

extern uint32_t BSUntypedPointerHandle_21_5_hNull;

void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(uint32_t* handle, TESObjectREFR* reference);
TESObjectREFR* AIProcess_GetLocationForPackage(AIProcess* object, void* arg, void* ptr, uint8_t flag);

TESObjectREFR* AIProcess::SetLocationForPackage(Actor* apActor, bool abSecondLoc)
{
    void* ptr = CurrentPackage_pPackage;
    if (ptr)
    {
        TESObjectREFR* reference = AIProcess_GetLocationForPackage(this, apActor, ptr, abSecondLoc);
        if (!abSecondLoc)
        {
            uint32_t handle;
            if (reference && (reference->m_uiRefCount & 0x3ff) == 0)
                handle = BSUntypedPointerHandle_21_5_hNull;
            else
            {
                uint32_t resolved;
                BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&resolved, reference);
                handle = resolved;
            }
            hGenericLocation = handle;
            return reference;
        }
        else
        {
            uint32_t handle;
            if (reference && (reference->m_uiRefCount & 0x3ff) == 0)
                handle = BSUntypedPointerHandle_21_5_hNull;
            else
            {
                uint32_t resolved;
                BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&resolved, reference);
                handle = resolved;
            }
            hGenericSecondLocation = handle;
            return reference;
        }
    }
    return 0;
}
}   // namespace ns_AIProcess_SetLocationForPackage

// @f4 0x140e296f0  game/ai/AIProcess.cpp:924
namespace ns_AIProcess_GetCurrentDestinationCoordinate {
class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
};


template <class T>
class NiPointer {
public:
    NiPointer(T* pObject = 0) throw() {
        m_pObject = pObject;
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    NiPointer(const NiPointer& ptr) throw() {
        m_pObject = ptr.m_pObject;
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer() throw() {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

template <int N, int M>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : uiHandle(0) {}
    uint32_t uiHandle;
};


template <class T, class M>
class BSPointerHandleManagerInterface {
public:
    // The lookup only fills the smart pointer it is handed; it does not keep that pointer's address.
    static __declspec(noalias) bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& handle, NiPointer<T>& out) throw();
    static __declspec(noalias) bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& handle, NiPointer<T>& out) throw();
};


template <class T, class M>
class BSPointerHandleSmartPointer : public NiPointer<T> {
public:
    BSPointerHandleSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& handle) throw() {
        BSPointerHandleManagerInterface<T, M>::GetSmartPointer(handle, *this);
    }
};

class TESObjectREFR;
class TESPackage;
class Actor;

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

class ExtraDataList {
public:
    TESPackage* GetPackageExtra() const throw();
    int GetPackageExtraIndex() throw();
    ObjectRefHandle GetPackageExtraTarget() throw();
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    void* pPackData[20];
    NiPoint3 kLocation;
    uint32_t unkDC;
    void* unkE0[4];
    ExtraDataList* pExtraList;

    const NiPoint3& GetPackageStartLocationCoord() throw();
    Actor* AsActor() { return cFormType == 0x41 ? reinterpret_cast<Actor*>(this) : 0; }
};

class Actor : public TESObjectREFR {
public:
    TESPackage* GetCurrentPackage() const throw();
};

class AIProcess;

class PackageTarget {
    friend class AIProcess;
    ObjectRefHandle GetTargReference() const throw();
};

class TESPackageData;
class PackageLocation;
class TESPackage {
public:
    void* unk00[4];
    uint32_t PackData_iPackFlags;
    uint8_t cPackType;
    uint8_t unk25[5];
    uint8_t cFlags2A;
    TESPackageData* pPackData;
    PackageLocation* pLocation;
    PackageTarget* pTarget;
    void* unk48[15];
    int eProcedureType;

    bool IsInterruptPackage() throw();
    const NiPoint3 GetLocationCoord(Actor* apActor) throw();
};

extern const NiPoint3 NiPoint3_ZERO;
extern int* Procedure_Action[];

class MiddleLowProcessData;
class MiddleHighProcessData;
class HighProcessData;
class AIProcess {
public:
    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    HighProcessData* pHigh;
    void* unk18;
    TESPackage* pPackage;
    uint32_t unk28[3];
    int iProcedureIndex;
    void* unk38[16];
    uint32_t hFollowTarget;
    ObjectRefHandle hTarget;
    ObjectRefHandle hGenericLocation;

    ObjectRefHandle GetGenericLocation() const { return hGenericLocation; }
    int GetRunOnceProcedureIndex() const throw();
    NiPoint3 GetCurrentDestinationCoordinate(Actor* apActor, bool abInterrupt);
};

TESPackage* AIProcess_GetRunOncePackage_AIProcess_MiddleHigh(AIProcess* apProcess) throw();

static_assert(offsetof(TESObjectREFR, kLocation) == 0xd0, "");
static_assert(offsetof(TESObjectREFR, pExtraList) == 0x100, "");
static_assert(offsetof(TESPackage, cPackType) == 0x24, "");
static_assert(offsetof(TESPackage, cFlags2A) == 0x2a, "");
static_assert(offsetof(TESPackage, pLocation) == 0x38, "");
static_assert(offsetof(TESPackage, eProcedureType) == 0xc0, "");
static_assert(offsetof(AIProcess, iProcedureIndex) == 0x34, "");
static_assert(offsetof(AIProcess, hTarget) == 0xbc, "");

// src: PC_PDB_2019 0x140e296f0
NiPoint3 AIProcess::GetCurrentDestinationCoordinate(Actor* apActor, bool abInterrupt)
{
    NiPoint3 result = NiPoint3_ZERO;
    TESPackage* pPkg = pPackage;

    NiPointer<TESObjectREFR> sptarget;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hTarget, sptarget);
    NiPointer<TESObjectREFR> ptarg(sptarget);

    BSPointerHandleSmartPointer<TESObjectREFR, HandleManager> spgenicloc(GetGenericLocation());

    int procIdx;
    if (AIProcess_GetRunOncePackage_AIProcess_MiddleHigh(this)) {
        procIdx = GetRunOnceProcedureIndex();
    } else {
        procIdx = iProcedureIndex;
    }

    if (!abInterrupt && pPkg && pPkg->IsInterruptPackage()) {
        pPkg = apActor->pExtraList->GetPackageExtra();
        procIdx = apActor->pExtraList->GetPackageExtraIndex();
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(
            apActor->pExtraList->GetPackageExtraTarget(), ptarg);
    }

    if (!pPkg) {
        return NiPoint3(result.x, result.y, result.z);
    }
    if (pPkg->eProcedureType == -1) {
        return NiPoint3(result.x, result.y, result.z);
    }
    switch (Procedure_Action[pPkg->eProcedureType][procIdx]) {
    case 26:
        result = apActor->kLocation;
        if (ptarg && ptarg->AsActor()) {
            NiPointer<Actor> spActor(static_cast<Actor*>(ptarg.m_pObject));
            TESPackage* pTargPkg = spActor->GetCurrentPackage();
            if (pTargPkg) {
                result = pTargPkg->GetLocationCoord(spActor);
            }
        }
        break;
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 12:
    case 13:
    case 14:
    case 27:
    case 29:
    case 41:
    case 43:
    case 49:
        if (pPkg->pLocation) {
            result = pPkg->GetLocationCoord(apActor);
        } else {
            result = apActor->kLocation;
        }
        break;
    case 46:
        if ((((uint8_t)~(uint8_t)(pPkg->cFlags2A >> 2)) & 1) && pPkg->pLocation) {
            result = pPkg->GetLocationCoord(apActor);
        } else if (pPkg->pTarget) {
            BSPointerHandleSmartPointer<TESObjectREFR, HandleManager> sptargref(pPkg->pTarget->GetTargReference());
            if (sptargref) {
                result = sptargref->kLocation;
            } else {
                result = apActor->kLocation;
            }
        }
        break;
    case 55:
        if (!abInterrupt && pPkg->cPackType == 6) {
            if (pPkg->pLocation) {
                result = pPkg->GetLocationCoord(apActor);
            } else {
                result = apActor->GetPackageStartLocationCoord();
            }
        } else if (ptarg) {
            result.z = ptarg->kLocation.z;
            result.y = ptarg->kLocation.y;
            result.x = ptarg->kLocation.x;
        } else {
            result.z = apActor->kLocation.z;
            result.y = apActor->kLocation.y;
            result.x = apActor->kLocation.x;
        }
        break;
    default:
        break;
    }

    return NiPoint3(result.x, result.y, result.z);
}
}   // namespace ns_AIProcess_GetCurrentDestinationCoordinate

// @f4 0x140e29e60  game/ai/AIProcess.cpp:1182
namespace ns_AIProcess_GetCurrentDestinationRadius {
// addr: 0x140e29e60
// src: public symbol name, PC_PDB_2019 0x140e29e60 (AIProcess::GetCurrentDestinationRadius)

class Actor;

class PackageLocation;
class PackageTarget;
class TESPackage
{
public:
    float TESPackage_GetPackageRadiusActorToLocation(Actor* apActor, bool abFlag);
    float TESPackage_GetPackageRadiusActorToRefTarget(Actor* apActor, bool abFlag);

    char pad00[0x38];
    PackageLocation* pLocation;
    PackageTarget* pTarget;
    char pad48[0x78];
    int iType;
};

extern const float real_43000000;

class AIProcess
{
public:
    float AIProcess_GetCurrentDestinationRadius(Actor* apActor);
    void* AIProcess_GetRunOncePackage_AIProcess_MiddleHigh();
    int AIProcess_GetRunOnceProcedureIndex() const;

    char pad00[0x20];
    TESPackage* pCurrentPackage;
    char pad28[0xc];
    int CurrentPackage_iCurrentProcedureIndex;
};

extern int* Procedure_Action[];

float AIProcess::AIProcess_GetCurrentDestinationRadius(Actor* apActor)
{
    float fRadius = real_43000000;
    TESPackage* pPackage = pCurrentPackage;
    if (pPackage)
    {
        int iType = pPackage->iType;
        int iIndex;
        if (AIProcess_GetRunOncePackage_AIProcess_MiddleHigh())
            iIndex = AIProcess_GetRunOnceProcedureIndex();
        else
            iIndex = CurrentPackage_iCurrentProcedureIndex;
        switch (Procedure_Action[iType][iIndex])
        {
        case 0:
        case 49:
            if (pCurrentPackage->pLocation)
                fRadius = pCurrentPackage->TESPackage_GetPackageRadiusActorToLocation(apActor, false);
            break;
        case 1:
        case 2:
        case 3:
        case 6:
        case 7:
        case 8:
        case 12:
        case 13:
        case 14:
        case 29:
            if (pCurrentPackage->pTarget)
                fRadius = pCurrentPackage->TESPackage_GetPackageRadiusActorToRefTarget(apActor, false);
            break;
        default:
            break;
        }
    }
    return fRadius;
}
}   // namespace ns_AIProcess_GetCurrentDestinationRadius

// @f4 0x140e29f70  game/ai/AIProcess.cpp:1282
namespace ns_AIProcess_GetIgnoringCombat {
struct AIProcess
{
    uint8_t AIProcess_GetIgnoringCombat() const;

    uint8_t unk00[0xE1];
    uint8_t bIgnoringCombat; // 0xE1
};

// Returns the field at 0xE1.
uint8_t AIProcess::AIProcess_GetIgnoringCombat() const
{
    return bIgnoringCombat;
}
}   // namespace ns_AIProcess_GetIgnoringCombat

// @f4 0x140e29f80  game/ai/AIProcess.cpp:1288
namespace ns_AIProcess_SetIgnoringCombat {
struct AIProcess {
    char m_pad[0xe1];
    unsigned char bIgnoringCombat;
    void SetIgnoringCombat(bool v);
};

void AIProcess::SetIgnoringCombat(bool abIgnore) { bIgnoringCombat = abIgnore; }
}   // namespace ns_AIProcess_SetIgnoringCombat

// @f4 0x140e2a1b0  game/ai/AIProcess.cpp:1294
struct TimedState
{
    std::aligned_storage<0x98, 8>::type state;
    float timeRemaining;
};

extern float appTimer_fDelta;

void AIProcess_ModEssentialDownTimer(TimedState* timer)
{
    timer->timeRemaining -= appTimer_fDelta;
}

// @f4 0x140e2a1d0  game/ai/AIProcess.cpp:1300
namespace ns_AIProcess_GetEssentialDownTimer {
class MiddleLowProcessData;
struct AIProcess {
    MiddleLowProcessData* pMiddleLow; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030; void* f038; void* f040; void* f048; void* f050; void* f058; void* f060; void* f068; void* f070; void* f078; void* f080; void* f088; void* f090;
    float fEssentialDownTimer;
    float GetEssentialDownTimer();
};

// src: reasoned - field accessor at offset 0x98
float AIProcess::GetEssentialDownTimer()
{
    return fEssentialDownTimer;
}
}   // namespace ns_AIProcess_GetEssentialDownTimer

// @f4 0x140e2a1e0  game/ai/AIProcess.cpp:1306
namespace ns_AIProcess_SetEssentialDownTimer {
class MiddleLowProcessData;
struct AIProcess {
    MiddleLowProcessData* pMiddleLow; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030; void* f038; void* f040; void* f048; void* f050; void* f058; void* f060; void* f068; void* f070; void* f078; void* f080; void* f088; void* f090;
    float fEssentialDownTimer;
    void SetEssentialDownTimer(float value);
};

// src: reasoned - field accessor at offset 0x98
void AIProcess::SetEssentialDownTimer(float afvalue)
{
    fEssentialDownTimer = afvalue;
}
}   // namespace ns_AIProcess_SetEssentialDownTimer

// @f4 0x140e2a1f0  game/ai/AIProcess.cpp:1312
namespace ns_AIProcess_SetCurrentActionComplete {
// Stand-in (Q5 flagged until include/ has the class).
class AIProcess {
public:
    char pad1[0xDE];        // Q4 debt (0x00-0xdd)
    uint8_t ucLowProcessFlags;            // +0xde flag byte

    void AIProcess_SetCurrentActionComplete(bool set);
};

void AIProcess::AIProcess_SetCurrentActionComplete(bool abValue)
{
    if (abValue) {
        ucLowProcessFlags |= 2;
    } else {
        ucLowProcessFlags &= ~2;
    }
}
}   // namespace ns_AIProcess_SetCurrentActionComplete

// @f4 0x140e2a210  game/ai/AIProcess.cpp:1319
namespace ns_AIProcess_GetCurrentActionComplete {
// An object with packed flags at +0xde.  src: reasoned name
struct AIProcess {
    char unknown000[0xde];
    uint8_t ucLowProcessFlags;

    uint32_t AIProcess_GetCurrentActionComplete() const;
};

// The 1-bit field at bit 1.
uint32_t AIProcess::AIProcess_GetCurrentActionComplete() const
{
    return (ucLowProcessFlags >> 1) & 1;
}
}   // namespace ns_AIProcess_GetCurrentActionComplete

// @f4 0x140e2a230  game/ai/AIProcess.cpp:1325
namespace ns_AIProcess_GetTarget {
// AIProcess_GetTarget: returns the 32-bit handle at +0xBC by value (through the caller's buffer).
// src: reasoned (name unknown)
struct Handle {
    Handle(uint32_t a_value) : value(a_value) {}

    uint32_t value;  // 00
};

struct AIProcess {
    uint64_t pMiddleLow;  // 00
    uint64_t pMiddleHigh;  // 08
    uint64_t pHigh;  // 10
    uint64_t CurrentPackage_PackageLock;  // 18
    uint64_t CurrentPackage_pPackage;  // 20
    uint64_t CurrentPackage_pData;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t pCachedValues;  // 58
    uint64_t unk60;  // 60
    uint64_t ObjectList_m_item;  // 68
    uint64_t ObjectList_m_pkNext;  // 70
    uint64_t GenericLocationsList_m_item;  // 78
    uint64_t GenericLocationsList_m_pkNext;  // 80
    uint64_t pAcquireObject;  // 88
    uint64_t pSavedAcquireObject;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t pItemBeingUsed;  // A8
    uint64_t fCombatDelayTimer;  // B0
    uint32_t hFollowTarget;  // B8
    uint32_t hTarget;  // BC

    Handle AIProcess_GetTarget();
};

Handle AIProcess::AIProcess_GetTarget()
{
    return Handle(hTarget);
}
}   // namespace ns_AIProcess_GetTarget

// @f4 0x140e2a250  game/ai/AIProcess.cpp:1330
uint32_t *AIProcess_GetIdleTarget(const void *object, uint32_t *destination) {
  const char *bytes = static_cast<const char *>(object);
  *destination = *reinterpret_cast<const uint32_t *>(bytes + 0xd8);
  return destination;
}

// @f4 0x140e2a270  game/ai/AIProcess.cpp:1335
namespace ns_AIProcess_GetFollowTarget {
// AIProcess_GetFollowTarget: returns the 32-bit handle at +0xB8 by value (through the caller's buffer).
// src: reasoned (name unknown)
struct Handle {
    Handle(uint32_t a_value) : value(a_value) {}

    uint32_t value;  // 00
};

struct AIProcess {
    uint64_t pMiddleLow;  // 00
    uint64_t pMiddleHigh;  // 08
    uint64_t pHigh;  // 10
    uint64_t CurrentPackage_PackageLock;  // 18
    uint64_t CurrentPackage_pPackage;  // 20
    uint64_t CurrentPackage_pData;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t pCachedValues;  // 58
    uint64_t unk60;  // 60
    uint64_t ObjectList_m_item;  // 68
    uint64_t ObjectList_m_pkNext;  // 70
    uint64_t GenericLocationsList_m_item;  // 78
    uint64_t GenericLocationsList_m_pkNext;  // 80
    uint64_t pAcquireObject;  // 88
    uint64_t pSavedAcquireObject;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t pItemBeingUsed;  // A8
    uint64_t fCombatDelayTimer;  // B0
    uint32_t hFollowTarget;  // B8

    Handle AIProcess_GetFollowTarget();
};

Handle AIProcess::AIProcess_GetFollowTarget()
{
    return Handle(hFollowTarget);
}
}   // namespace ns_AIProcess_GetFollowTarget

// @f4 0x140e2a290  game/ai/AIProcess.cpp:1347
// movzx eax, byte ptr [rcx + 0xe3]. // src: reasoned name

unsigned char AIProcess_IsEscortingPlayer(void* self, void* a2)
{
    return *(unsigned char *)&((fields::AIProcess *)self)->bEscortingPlayer;
}

// @f4 0x140e2a2a0  game/ai/AIProcess.cpp:1389
namespace ns_AIProcess_SetTarget {
class Actor;
// Packed reference to a world object.  // src: PDB 1.10.155
struct TargetHandle
{
    unsigned int iBits;  // src: PDB 1.10.155
};

// AIProcess layout, only the fields this unit touches.  // src: PDB 1.10.155
class MiddleLowProcessData;
class MiddleHighProcessData;
class HighProcessData;
struct AIProcess
{
    MiddleLowProcessData* pMiddleLow;      // 0x00  // src: PDB 1.10.155
    MiddleHighProcessData* pMiddleHigh;     // 0x08  // src: PDB 1.10.155
    HighProcessData* pHigh;           // 0x10  // src: PDB 1.10.155
    char padding[0xA4];    // 0x18
    TargetHandle hTarget;  // 0xbc  // src: PDB 1.10.155
    void SetTarget(Actor* apActor, unsigned int* ahRef);
};

// AIProcess::SetTarget_MiddleHigh  // src: PDB 1.10.155
extern "C" void AIProcess_SetTarget_MiddleHigh(AIProcess* self, void* apActor, TargetHandle* handle);

// AIProcess::SetTarget  // src: PDB 1.10.155
void AIProcess::SetTarget(Actor* apActor, unsigned int* ahRef)
{
    if (pMiddleHigh != nullptr)
    {
        TargetHandle handle;
        handle.iBits = *ahRef;
        AIProcess_SetTarget_MiddleHigh(this, apActor, &handle);
    }
    else
    {
        hTarget.iBits = *ahRef;
    }
}
}   // namespace ns_AIProcess_SetTarget

// @f4 0x140e2a2e0  game/ai/AIProcess.cpp:1399
namespace ns_AIProcess_SetIdleTarget {
class MiddleLowProcessData;
class ActorPackageData;
class TESObjectREFR;
class BGSListForm;
struct AIProcess {
    MiddleLowProcessData* pMiddleLow; void* f08; void* f10; void* f18; void* f20;
    ActorPackageData* CurrentPackage_pData; void* f30; void* f38; void* f40; void* f48;
    void* f50; void* f58; void* f60; void* f68; void* f70;
    TESObjectREFR* GenericLocationsList_m_item; void* f80; void* f88; void* f90; void* f98;
    void* fa0; void* fa8; void* fb0; void* fb8; void* fc0;
    BGSListForm* pTargetFormList; void* fd0;
    int hIdleTarget;
    void SetIdleTarget(const int* src);
};

// src: reasoned — copies a 32-bit value into the field at 0xd8
void AIProcess::SetIdleTarget(const int* ahRef)
{
    hIdleTarget = *ahRef;
}
}   // namespace ns_AIProcess_SetIdleTarget

// @f4 0x140e2a2f0  game/ai/AIProcess.cpp:1341
// src: reasoned - copy int from arg2 into 0xb8
void AIProcess_SetFollowTarget(void* self, void* other)
{
    *(int *)&((fields::AIProcess *)self)->hFollowTarget_iBits = *(int*)other;
}

// @f4 0x140e2a300  game/ai/AIProcess.cpp:1353
namespace ns_AIProcess_SetEscortingPlayer {
struct AIProcess {
    char m_pad[0xe3];
    unsigned char bEscortingPlayer;
    void SetEscortingPlayer(bool v);
};

void AIProcess::SetEscortingPlayer(bool abVal) { bEscortingPlayer = abVal; }
}   // namespace ns_AIProcess_SetEscortingPlayer

// @f4 0x140e2a310  game/ai/AIProcess.cpp:1430
// The object whose 64-bit link selects the slow path and whose 0xbc field is assigned.
struct TargetState {
    void* unused0;
    void* link;
    uint8_t reserved[0xac];
    uint32_t value;
};

extern "C" {
extern uint32_t BSUntypedPointerHandle_21_5_hNull;
void AIProcess_ClearTarget_MiddleHigh(TargetState* state);
}

// AIProcess_ClearTarget: 24 bytes.
void AIProcess_ClearTarget(TargetState* state) {
    if (state->link != nullptr) {
        AIProcess_ClearTarget_MiddleHigh(state);
    } else {
        state->value = BSUntypedPointerHandle_21_5_hNull;
    }
}

// @f4 0x140e2a330  game/ai/AIProcess.cpp:1365
namespace ns_AIProcess_SetUpdateEditorDeadActorModel {
struct AIProcess {
    char m_pad[0xe4];
    unsigned char bUpdateEditorDeadModel;
    void SetUpdateEditorDeadActorModel(bool v);
};

void AIProcess::SetUpdateEditorDeadActorModel(bool abVal) { bUpdateEditorDeadModel = abVal; }
}   // namespace ns_AIProcess_SetUpdateEditorDeadActorModel

// @f4 0x140e2a340  game/ai/AIProcess.cpp:1359
// movzx eax, byte ptr [rcx + 0xe4]. // src: reasoned name

unsigned char AIProcess_QUpdateEditorDeadActorModel(void* self, void* a2)
{
    return *(unsigned char *)&((fields::AIProcess *)self)->bUpdateEditorDeadModel;
}

// @f4 0x140e2a350  game/ai/AIProcess.cpp:1383
namespace ns_AIProcess_SetEditorDeadActorActive {
struct AIProcess {
    char m_pad[0xe5];
    unsigned char bEditorDeadActive;
    void SetEditorDeadActorActive(bool v);
};

void AIProcess::SetEditorDeadActorActive(bool abVal) { bEditorDeadActive = abVal; }
}   // namespace ns_AIProcess_SetEditorDeadActorActive

// @f4 0x140e2a360  game/ai/AIProcess.cpp:1374
// movzx eax, byte ptr [rcx + 0xe5]. // src: reasoned name

unsigned char AIProcess_QEditorDeadActorActive(void* self, void* a2)
{
    return *(unsigned char *)&((fields::AIProcess *)self)->bEditorDeadActive;
}

// @f4 0x140e2a370  game/ai/AIProcess.cpp:1439
namespace ns_AIProcess_GetNumberOfItemsActivated {
struct AIProcess
{
    uint64_t pMiddleLow;
    uint64_t pMiddleHigh;
    uint64_t pHigh;
    uint64_t CurrentPackage_PackageLock;
    uint64_t CurrentPackage_pPackage;
    uint64_t CurrentPackage_pData;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t pCachedValues;
    int32_t iNumberItemsActivate;
    int32_t GetNumberOfItemsActivated() const;
};

// Reads the value kept at 0x60.
int32_t AIProcess::GetNumberOfItemsActivated() const
{
    return iNumberItemsActivate;
}
}   // namespace ns_AIProcess_GetNumberOfItemsActivated

// @f4 0x140e2a380  game/ai/AIProcess.cpp:1445
// Stand-in view of the object whose dword at 0x60 this stores.
struct HolderState
{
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
    uint32_t value60;
};

// Stores the value at 0x60.
void AIProcess_SetNumberOfItemsActivated(HolderState* holder, uint32_t value)
{
    holder->value60 = value;
}

// @f4 0x140e2a390  game/ai/AIProcess.cpp:4645
namespace ns_AIProcess_GetBoneScaleMap {
// src: PC_PDB_2019 0x140e2a390

struct BSTDefaultScatterTable;

class NiPoint3 {
public:
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    float x;
    float y;
    float z;
};

extern NiPoint3 NiPoint3_ZERO;

template <class K, class V, class T>
class BSTHashMap {
public:
    uint8_t unk00[0x0c];
    uint32_t uiSize;
    uint32_t uiFree;

    uint32_t size() const { return uiSize - uiFree; }
};

typedef BSTHashMap<BSFixedString, NiPoint3, BSTDefaultScatterTable> BoneScaleMap;

class ExtraDataList {
public:
    BoneScaleMap* GetBoneScaleMap() const;
    void SetBoneScaleMap(BoneScaleMap* apMap);
};

class TESNPC {
public:
    void FillBoneScaleMap(NiAVObject* apRoot, BoneScaleMap*& arpMap, const NiPoint3* apWeight) const;
};

class TESObjectREFR {
public:
    virtual NiAVObject* Get3D() const;

    uint8_t unk008[0x100 - 0x008];
    ExtraDataList* pExtraList;
};

class Actor : public TESObjectREFR {
public:
    TESNPC* GetNPC() const;
    void GetWeight(NiPoint3& arWeight) const;
};

class AIProcess {
public:
    BoneScaleMap* GetBoneScaleMap(Actor& arActor, bool abRecreate, NiAVObject* apAlternate3D) const;
};

// The actor's bone scale map; when asked, rebuilds it from the NPC's weight and stores the new map (or none).
BoneScaleMap* AIProcess::GetBoneScaleMap(Actor& arActor, bool abRecreate, NiAVObject* apAlternate3D) const
{
    BoneScaleMap* pmap = 0;
    BoneScaleMap* pOld = arActor.pExtraList->GetBoneScaleMap();
    pmap = pOld;
    if (!abRecreate)
        return pOld;
    {
        TESNPC* pNPC = arActor.GetNPC();
        if (pNPC) {
            NiPoint3 kweight(NiPoint3_ZERO.x, NiPoint3_ZERO.y, NiPoint3_ZERO.z);
            arActor.GetWeight(kweight);
            if (!apAlternate3D)
                apAlternate3D = arActor.TESObjectREFR::Get3D();
            pNPC->FillBoneScaleMap(apAlternate3D, pmap, &kweight);
            BoneScaleMap* pNew = pmap;
            if (pOld != pNew) {
                if (!pNew || pNew->size() == 0)
                    pNew = 0;
                arActor.pExtraList->SetBoneScaleMap(pNew);
            } else {
                return pNew;
            }
        }
    }
    return pmap;
}
}   // namespace ns_AIProcess_GetBoneScaleMap

// @f4 0x140e2a4d0  game/ai/AIProcess.cpp:1464
namespace ns_AIProcess_GetIsAggressor {
// An object with packed flags at +0xde.  src: reasoned name
struct AIProcess {
    char unknown000[0xde];
    uint8_t ucLowProcessFlags;

    uint32_t AIProcess_GetIsAggressor() const;
};

// The 1-bit field at bit 2.
uint32_t AIProcess::AIProcess_GetIsAggressor() const
{
    return (ucLowProcessFlags >> 2) & 1;
}
}   // namespace ns_AIProcess_GetIsAggressor

// @f4 0x140e2a4f0  game/ai/AIProcess.cpp:1470
// src: REASONED sets or clears one field bit according to the requested state.
void SetByteBitAtDEMask4(uint8_t* fields, bool enabled) {
    if (enabled) {
        fields[222] |= 0x4;
    } else {
        fields[222] &= ~0x4;
    }
}

// @f4 0x140e2a510  game/ai/AIProcess.cpp:1477
namespace ns_AIProcess_SetItemBeingUsed {
class TESBoundObject;
struct AIProcess {
    char m_pad_0x0[0xa8];
    void* pItemBeingUsed;
    void SetItemBeingUsed(TESBoundObject* v);
};

void AIProcess::SetItemBeingUsed(TESBoundObject* apobject) { pItemBeingUsed = apobject; }
}   // namespace ns_AIProcess_SetItemBeingUsed

// @f4 0x140e2a520  game/ai/AIProcess.cpp:1483
namespace ns_AIProcess_SetCombatDelayTimer {
struct AIProcess;

struct AIProcess
{
	char pad00[0xb0];
	float fCombatDelayTimer_fStartTime;
	float fCombatDelayTimer_fTargetTime;
    void SetCombatDelayTimer(float afArg1);
};

extern float AITimer_fTimer;

void AIProcess::SetCombatDelayTimer(float afvalue)
{
	float v0 = AITimer_fTimer;
	fCombatDelayTimer_fTargetTime = afvalue;
	fCombatDelayTimer_fStartTime = v0;
}
}   // namespace ns_AIProcess_SetCombatDelayTimer

// @f4 0x140e2a540  game/ai/AIProcess.cpp:1489
namespace ns_AIProcess_CheckCombatDelayTimer {
extern "C" {
    extern float AITimer_fTimer;
}

struct AIProcess {
    uint8_t unk00[0xb0];
    float fCombatDelayTimer_fStartTime;
    float fCombatDelayTimer_fTargetTime;
};

extern "C" bool AIProcess_CheckCombatDelayTimer(const AIProcess* self)
{
    float base = AITimer_fTimer;
    float diff = base - self->fCombatDelayTimer_fStartTime;
    return diff >= self->fCombatDelayTimer_fTargetTime;
}
}   // namespace ns_AIProcess_CheckCombatDelayTimer

// @f4 0x140e2a570  game/ai/AIProcess.cpp:1495
namespace ns_AIProcess_IsPackageDone {
struct TESPackage {
    char pad00[0xc0];
    int ePROCEDURE_TYPE;                    // 0xc0
};

extern int* Procedure_Action[];

struct AIProcess {
    char pad00[0x20];
    TESPackage* CurrentPackage_pPackage;       // 0x20
    char pad28[0xc];
    int CurrentPackage_iCurrentProcedureIndex;                 // 0x34

    bool AIProcess_IsPackageDone();
};

TESPackage* AIProcess_GetRunOncePackage_AIProcess_MiddleHigh(AIProcess* self) throw();
int AIProcess_GetRunOnceProcedureIndex(AIProcess* self) throw();

bool AIProcess::AIProcess_IsPackageDone()
{
    TESPackage* current = AIProcess_GetRunOncePackage_AIProcess_MiddleHigh(this);
    if (!current)
        current = CurrentPackage_pPackage;
    bool result = false;
    if (current) {
        int row = current->ePROCEDURE_TYPE;
        int col;
        if (AIProcess_GetRunOncePackage_AIProcess_MiddleHigh(this))
            col = AIProcess_GetRunOnceProcedureIndex(this);
        else
            col = CurrentPackage_iCurrentProcedureIndex;
        if (Procedure_Action[row][col] == 0x37)
            result = true;
    }
    else
        result = true;
    return result;
}
}   // namespace ns_AIProcess_IsPackageDone

// @f4 0x140e2a5f0  game/ai/AIProcess.cpp:1502
uint64_t TESPackage_ComputeInitialTarget(uint64_t, uint64_t);
void ActorPackage_InitFromPackage(uint64_t, uint64_t, uint64_t, uint64_t);
void ExtraDataList_RemovePackageStartLocation(uint64_t);
void AIProcess_SetSandboxLocation(uint64_t, uint64_t);
void CombatController_UpdatePackageData(uint64_t, uint64_t);

void AIProcess_SetCurrentPackage(int64_t self,int64_t apNewPackage,int64_t apMob)

{
  uint64_t computeInitialTarget;

  computeInitialTarget = 0;
  if (apNewPackage != 0) {
    computeInitialTarget = TESPackage_ComputeInitialTarget((uint64_t)(apNewPackage),(uint64_t)(apMob));
  }
  ActorPackage_InitFromPackage((uint64_t)(self + 0x18),(uint64_t)(apNewPackage),(uint64_t)(computeInitialTarget),(uint64_t)(apMob));
  ExtraDataList_RemovePackageStartLocation((uint64_t)(*(uint64_t *)&((fields::Actor *)apMob)->spExtraList_pPtr));
  AIProcess_SetSandboxLocation((uint64_t)(self),(uint64_t)(0));
  if (*(int64_t *)&((fields::Actor *)apMob)->pCombatController != 0) {
    CombatController_UpdatePackageData((uint64_t)(*(int64_t *)&((fields::Actor *)apMob)->pCombatController),(uint64_t)(apNewPackage));
  }
  return;
}

// @f4 0x140e2a670  game/ai/AIProcess.cpp:1518
namespace ns_AIProcess_ClearCurrentPackage {
struct AIProcess;

struct AIProcess
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
    void ClearCurrentPackage();
};

void ActorPackage_Clear(void*);

void AIProcess::ClearCurrentPackage()
{
    ActorPackage_Clear(&m18);
}
}   // namespace ns_AIProcess_ClearCurrentPackage

// @f4 0x140e2a680  game/ai/AIProcess.cpp:1524
// Stand-in view of the object whose dword at 0x34 this stores.
struct HolderFields34
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint32_t unk30;
    uint32_t value34;
};

// Stores the value at 0x34.
void AIProcess_SetCurrentProcedureIndex(HolderFields34* holder, uint32_t value)
{
    holder->value34 = value;
}

// @f4 0x140e2a690  game/ai/AIProcess.cpp:1530
namespace ns_AIProcess_GetCurrentProcedureIndex {
struct AIProcess
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int CurrentPackage_PackageLock_OwningThread;
    int CurrentPackage_PackageLock_uiLockCount;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int CurrentPackage_hTarget;
    int CurrentPackage_iCurrentProcedureIndex;
    int GetCurrentProcedureIndex() const;
};
int AIProcess::GetCurrentProcedureIndex() const
{
    return CurrentPackage_iCurrentProcedureIndex;
}
}   // namespace ns_AIProcess_GetCurrentProcedureIndex

// @f4 0x140e2a6a0  game/ai/AIProcess.cpp:1536
namespace ns_AIProcess_AddToCurrentProcedureIndex {
struct AIProcess
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int CurrentPackage_PackageLock_OwningThread;
    int CurrentPackage_PackageLock_uiLockCount;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int CurrentPackage_hTarget;
    int CurrentPackage_iCurrentProcedureIndex;
    void AddToCurrentProcedureIndex(int value);
};
void AIProcess::AddToCurrentProcedureIndex(int aiOffset)
{
    CurrentPackage_iCurrentProcedureIndex += aiOffset;
}
}   // namespace ns_AIProcess_AddToCurrentProcedureIndex

// @f4 0x140e2a6b0  game/ai/AIProcess.cpp:1548
namespace ns_AIProcess_GetInstanceDataThatIsRunning {
struct AIProcess;

struct AIProcess
{
	char pad00[0x28];
	unsigned __int64 CurrentPackage_pData;
    unsigned __int64 GetInstanceDataThatIsRunning();
};

unsigned __int64 AIProcess_GetRunOncePackage_AIProcess_MiddleHigh_2();
unsigned __int64 AIProcess_GetRunOncePackageInstanceData(AIProcess*);

unsigned __int64 AIProcess::GetInstanceDataThatIsRunning()
{
	unsigned __int64 middleHigh = AIProcess_GetRunOncePackage_AIProcess_MiddleHigh_2();
	if (middleHigh)
	{
	return AIProcess_GetRunOncePackageInstanceData(this);

	}
	return CurrentPackage_pData;
}
}   // namespace ns_AIProcess_GetInstanceDataThatIsRunning

// @f4 0x140e2a6e0  game/ai/AIProcess.cpp:1554
namespace ns_AIProcess_GetPackageThatIsRunning {
extern "C" {
    void* AIProcess_GetRunOncePackage_AIProcess_MiddleHigh(void* param);
}

class HighProcessData;
struct AIProcess {
    uint64_t pMiddleLow;
    uint64_t pMiddleHigh;
    HighProcessData* pHigh;
    void* GetPackageThatIsRunning();
};

void* AIProcess::GetPackageThatIsRunning() {
    void* result = AIProcess_GetRunOncePackage_AIProcess_MiddleHigh(this);
    if (result == nullptr) {
        result = *(void* *)&((fields::AIProcess *)this)->CurrentPackage_pPackage;
    }
    return result;
}
}   // namespace ns_AIProcess_GetPackageThatIsRunning

// @f4 0x140e2a710  game/ai/AIProcess.cpp:1561
namespace ns_AIProcess_GetPackageThatIsRunning_2 {
extern "C" {
    void* AIProcess_GetRunOncePackage_AIProcess_MiddleHigh_2(void* param);
}

class HighProcessData;
struct AIProcess {
    uint64_t pMiddleLow;
    uint64_t pMiddleHigh;
    HighProcessData* pHigh;
    void* GetPackageThatIsRunning();
};

void* AIProcess::GetPackageThatIsRunning() {
    void* result = AIProcess_GetRunOncePackage_AIProcess_MiddleHigh_2(this);
    if (result == nullptr) {
        result = *(void* *)&((fields::AIProcess *)this)->CurrentPackage_pPackage;
    }
    return result;
}
}   // namespace ns_AIProcess_GetPackageThatIsRunning_2

// @f4 0x140e2a740  game/ai/AIProcess.cpp:1588
namespace ns_AIProcess_GetProcedureIndexRunning {
struct AIProcess;

struct AIProcess
{
	char pad00[0x34];
	unsigned int CurrentPackage_iCurrentProcedureIndex;
    unsigned int GetProcedureIndexRunning();
};

unsigned __int64 AIProcess_GetRunOncePackage_AIProcess_MiddleHigh();
unsigned int AIProcess_GetRunOnceProcedureIndex(AIProcess*);

unsigned int AIProcess::GetProcedureIndexRunning()
{
	unsigned __int64 middleHigh = AIProcess_GetRunOncePackage_AIProcess_MiddleHigh();
	if (middleHigh)
	{
	return AIProcess_GetRunOnceProcedureIndex(this);

	}
	return CurrentPackage_iCurrentProcedureIndex;
}
}   // namespace ns_AIProcess_GetProcedureIndexRunning

// @f4 0x140e2a800  game/ai/AIProcess.cpp:1615
namespace ns_AIProcess_AddToProcedureIndexRunning {
class AIProcess;
class Actor;
enum PACKAGE_PROCEDURE_TYPE {};
class Procedure;
enum SCENE_ACTION_TYPE {};
class TESObjectREFR;
class TESPackage;
class AIProcess {
public:
    void SetProcedureIndexRunning(int);
    void AddToProcedureIndexRunning(Actor * apActor, int ainumb);
    TESPackage * GetCommandPackage() const;
    void PackageDone(Actor *, TESPackage *);
private:
    void SetAnimationActiveFlag(bool);
public:
    int GetRunOnceProcedureIndex() const;
};
class Procedure {
public:
    static int GetProcedureCount(PACKAGE_PROCEDURE_TYPE);
};
class TESObjectREFR {
public:
    void SetCurrentSceneActionComplete(SCENE_ACTION_TYPE);
};
class TESPackage {
public:
    bool IsScriptPackage();
    bool IsInterruptPackage();
};

extern uint8_t* Procedure_Action;

int64_t AIProcess_GetRunOncePackage_AIProcess_MiddleHigh(uint8_t *);
uint64_t AIProcess_GetRunOncePackage_AIProcess_MiddleHigh_2(uint8_t *);

uint8_t AIProcess_AddToRunOnceProcedureIndex(uint8_t *, int);

// src: PC_PDB_2019 0x140e2a800
void AIProcess::AddToProcedureIndexRunning(Actor * apActor, int ainumb)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)apActor;
    bool v1;
    int v2;
    int v3;
    uint8_t *this_00;
    int64_t middleHigh;
    uint8_t *v5;

    this_00 = (uint8_t *)AIProcess_GetRunOncePackage_AIProcess_MiddleHigh_2(self);
    if (this_00 == (uint8_t *)0x0) {
        this_00 = *(uint8_t **)(self + 0x20);
    }
    if (*(int64_t *)(self + 8) != 0) {
        ((AIProcess *)(self))->SetAnimationActiveFlag(false);
    }
    middleHigh = AIProcess_GetRunOncePackage_AIProcess_MiddleHigh_2(self);
    if (middleHigh != 0) {
        AIProcess_AddToRunOnceProcedureIndex(self,ainumb);
    }
    else {
        *(int *)(self + 0x34) = *(int *)(self + 0x34) + ainumb;
    }
    middleHigh = AIProcess_GetRunOncePackage_AIProcess_MiddleHigh(self);
    if (middleHigh != 0) {
        v2 = ((AIProcess *)(self))->GetRunOnceProcedureIndex();
    }
    else {
        v2 = *(int *)(self + 0x34);
    }
    if (v2 < 0) {
        ((AIProcess *)(self))->SetProcedureIndexRunning(0);
    }
    if (this_00 != (uint8_t *)0x0) {
        v2 = Procedure::GetProcedureCount((PACKAGE_PROCEDURE_TYPE)(*(uint32_t *)(this_00 + 0xc0)));
        middleHigh = AIProcess_GetRunOncePackage_AIProcess_MiddleHigh(self);
        if (middleHigh != 0) {
            v3 = ((AIProcess *)(self))->GetRunOnceProcedureIndex();
        }
        else {
            v3 = *(int *)(self + 0x34);
        }
        if (v3 >= v2) {
            ((AIProcess *)(self))->SetProcedureIndexRunning(v2 + -1);
        }
        v2 = *(int *)(this_00 + 0xc0);
        middleHigh = AIProcess_GetRunOncePackage_AIProcess_MiddleHigh(self);
        if (middleHigh != 0) {
            v3 = ((AIProcess *)(self))->GetRunOnceProcedureIndex();
        }
        else {
            v3 = *(int *)(self + 0x34);
        }
        if (*(int *)((&Procedure_Action)[v2] + (int64_t)v3 * 4) == 0x37) {
            v1 = ((TESPackage *)(this_00))->IsScriptPackage();
            if (v1) {
                ((TESObjectREFR *)(a1))->SetCurrentSceneActionComplete((SCENE_ACTION_TYPE)(1));
            }
            v5 = ((uint8_t *)(((AIProcess *)(self))->GetCommandPackage()));
            if (this_00 != v5) {
                if (((uint8_t)self[0xde] & 0x20) != 0) {
                    return;
                }
                v1 = ((TESPackage *)(this_00))->IsInterruptPackage();
                if (v1) {
                    return;
                }
            }
            ((AIProcess *)(self))->PackageDone((Actor *)(a1), (TESPackage *)(this_00));
            self[0xde] = (uint8_t)((uint8_t)self[0xde] | 0x20);
        }
    }
    return;
}
}   // namespace ns_AIProcess_AddToProcedureIndexRunning

// @f4 0x140e2a970  game/ai/AIProcess.cpp:1569
namespace ns_AIProcess_GetProcedureThatIsRunning {
struct TESPackage {
    char pad[0xc0];
    int ePROCEDURE_TYPE;
};

struct AIProcess {
    char pad0[0x20];
    TESPackage* CurrentPackage_pPackage;
    char pad1[0x34 - 0x28];
    int CurrentPackage_iCurrentProcedureIndex;
    int GetProcedureThatIsRunning();
};

extern int* Procedure_Action[];

TESPackage* AIProcess_GetRunOncePackage_AIProcess_MiddleHigh(AIProcess* self);
int AIProcess_GetRunOnceProcedureIndex(AIProcess* self);

int AIProcess::GetProcedureThatIsRunning()
{
    TESPackage* info = AIProcess_GetRunOncePackage_AIProcess_MiddleHigh(this);
    if (!info) info = CurrentPackage_pPackage;
    int result = -1;
    if (info) {
        int row = info->ePROCEDURE_TYPE;
        int col = AIProcess_GetRunOncePackage_AIProcess_MiddleHigh(this) ? AIProcess_GetRunOnceProcedureIndex(this) : CurrentPackage_iCurrentProcedureIndex;
        result = Procedure_Action[row][col];
    }
    return result;
}
}   // namespace ns_AIProcess_GetProcedureThatIsRunning

// @f4 0x140e2a9e0  game/ai/AIProcess.cpp:1651
namespace ns_AIProcess_ProcessFollow {
struct LinkNode {
    uint64_t unk00;
    uint64_t next;
    uint64_t owner;
};

extern "C" void AIProcess_ProcessFollow_High(LinkNode* a, LinkNode* b, LinkNode* c, LinkNode* d, bool flag);
extern "C" void AIProcess_ProcessFollow_MiddleHigh(LinkNode* a, LinkNode* b, LinkNode* c, LinkNode* d);
extern "C" void AIProcess_ProcessFollow_Low(LinkNode* a, LinkNode* b, LinkNode* c, LinkNode* d);

void AIProcess_ProcessFollow(LinkNode* a, LinkNode* apActor, LinkNode* abFlag, LinkNode* aeMovemode, bool abPursuit) {
    if (a->owner != 0) {
        AIProcess_ProcessFollow_High(a, apActor, abFlag, aeMovemode, abPursuit);
        return;
    }
    if (a->next != 0) {
        AIProcess_ProcessFollow_MiddleHigh(a, apActor, abFlag, aeMovemode);
        return;
    }
    AIProcess_ProcessFollow_Low(a, apActor, abFlag, aeMovemode);
}
}   // namespace ns_AIProcess_ProcessFollow

// @f4 0x140e2aa10  game/ai/AIProcess.cpp:1662
// Reasoned: two paths depending on whether the object at 0x08 is set.
struct AIProcess_ProcessPursue_Owner
{
    void AIProcess_ProcessPursue_MiddleHigh();
    void AIProcess_ProcessPursue_Low();
    void AIProcess_ProcessPursue();

    uint64_t unk00;
    void*    object; // 0x08
};

void AIProcess_ProcessPursue_Owner::AIProcess_ProcessPursue()
{
    if (object)
        AIProcess_ProcessPursue_MiddleHigh();
    else
        AIProcess_ProcessPursue_Low();
}

// @f4 0x140e2aa30  game/ai/AIProcess.cpp:1671
namespace ns_AIProcess_ProcessFlee {
struct AIProcess;
class TESPackage;

struct AIProcess
{
	char pad00[0x8];
	unsigned __int64 pMiddleHigh;
	unsigned __int64 pHigh;
	char pad18[0x8];
	TESPackage* CurrentPackage_pPackage;
    void ProcessFlee(unsigned __int64 auiArg1);
};

class TESPackage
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
	virtual unsigned char IsActorAtLocation(unsigned __int64, unsigned int, float, unsigned char);
};

void AIProcess_ProcessFlee_High();
void AIProcess_ProcessFlee_MiddleHigh();
void Actor_EndInterruptPackage(unsigned __int64, unsigned int);

void AIProcess::ProcessFlee(unsigned __int64 apActor)
{
	if (pHigh)
	{
	AIProcess_ProcessFlee_High();
	return;
	}
	if (pMiddleHigh)
	{
	AIProcess_ProcessFlee_MiddleHigh();
	return;
	}
	unsigned char r2 = CurrentPackage_pPackage->IsActorAtLocation(apActor, 0, -1.0f, 0);
	if ((unsigned char)r2)
	{
	Actor_EndInterruptPackage(apActor, 0);
	return;
	}
}
}   // namespace ns_AIProcess_ProcessFlee

// @f4 0x140e2aaa0  game/ai/AIProcess.cpp:1697
namespace ns_AIProcess_ProcessGreet_TESTopic {
class BSHandleRefObject : public NiRefObject {
public:
  virtual void DeleteThis() throw();
  void Release() throw() {
    unsigned count =
        _InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount));
    if (!(count & 1023))
      DeleteThis();
  }
};
class BGSLocation;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  virtual void Predestroy();
  virtual void PreModelLoaderQueueing();
  virtual BGSLocation *GetEditorLocation() const;
  virtual bool GetEditorLocation(NiPoint3 &, NiPoint3 &, TESForm *&, TESForm *);
  virtual bool IsTalking() const;
  virtual void ForceEditorLocation(BGSLocation *);
  virtual void Update3DPosition(bool);
  virtual void UpdateSoundCallBack(bool);
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() throw() : ptr(0) {}
  ~NiPointer() throw() {
    if (ptr)
      ptr->Release();
  }
  operator T *() const { return ptr; }
  T *operator->() const { return ptr; }
  void Set(T *value) throw() {
    T *old = ptr;
    if (old != value) {
      if (value)
        value->IncRefCount();
      ptr = value;
      if (old)
        old->Release();
    }
  }
};
template <unsigned I, unsigned A> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class H> class BSPointerHandle : public H {
public:
  BSPointerHandle(unsigned bits = 0) { value = bits; }
  BSPointerHandle(const BSPointerHandle &rhs) throw() { value = rhs.value; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectRefHandle;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template <class T, class M> class BSPointerHandleManagerInterface {
public:
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> H;
  static bool GetSmartPointer(const H &handle, NiPointer<T> &out) throw() {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (out.ptr->m_uiRefCount >> 11) != index) {

        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};

class TESTopicInfo;
class DialogueResponse;
class BGSSoundOutput;
class BGSSoundCategory;
class TESQuest;
class TESTopic;
enum TOPIC_INFO_RESULT_SCRIPT { BeginScript, EndScript };
class DialogueItem {
public:
  struct Responses : BSTArrayHeapAllocator, BSTArrayBase {
  } lResponses;
  TESTopicInfo *pInfo;
  TESTopic *pTopic;
  TESQuest *pQuest;
  TESObjectREFR *pSpeaker;
  unsigned CurrentResponse;
  bool bEndResponse, bCanSkip, bSubtitle;
  DialogueItem();
  DialogueItem(DialogueItem &&);
  ~DialogueItem();
  bool FirstResponse();
  DialogueResponse *GetCurrentResponse() const;
  void RunResult(TOPIC_INFO_RESULT_SCRIPT, bool);
  void RunStartSceneOnEndResult();
};
class TESTopic : public TESForm {
public:
  bool InitDialogueItem(DialogueItem &, TESObjectREFR *, TESObjectREFR *,
                        TESTopicInfo *, TESTopic *,
                        BSSimpleList<DialogueItem *> *);
};
class Actor : public TESObjectREFR {
public:
  char actorData[0x37c - sizeof(TESObjectREFR)];
  ObjectRefHandle hDialogueItemTarget;
  char dialogueState[0x440 - 0x380];
  unsigned uiMoreFlags;
  static void SayToCallBack(void *, bool);
  static void DialogueConversationCallBack(void *, bool);
};
class MiddleLowProcessData;
class MiddleHighProcessData;
class HighProcessData;
class AIProcess {
public:
  MiddleLowProcessData *pMiddleLow;
  MiddleHighProcessData *pMiddleHigh;
  HighProcessData *pHigh;
  char processState[0xd0 - 0x18];
  unsigned CurrentSpeakingTopicID;
  bool IsPCapLineFired() const;
  bool ProcessGreet(Actor *, TESTopic *, TESTopicInfo *, bool, bool, bool,
                    bool) throw();

private:
  bool ProcessGreet_High(Actor *, TESTopic *, TESTopicInfo *, bool, bool, bool,
                         bool);
};
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContextScope {
  unsigned previous;
  MemoryContextScope(unsigned value) : previous(etMemContextS) {
    etMemContextS = value;
  }
  ~MemoryContextScope() { etMemContextS = previous; }
};
extern unsigned BSUntypedPointerHandle_21_5_hNull;
extern void TESObjectREFR_SetSayToTopic(TESObjectREFR *, TESTopic *);
extern void TESObjectREFR_SetSayToTopicInfo(TESObjectREFR *, DialogueItem *, BGSSoundOutput *,
                          BGSSoundCategory *);
// src: PC_PDB_2019 0x140e2aaa0
bool AIProcess::ProcessGreet(Actor *apActor, TESTopic *apGreetTopic,
                             TESTopicInfo *apGreetTopicInfo, bool abForceSub,
                             bool abStop, bool abQue,
                             bool abSayCallBack) throw() {
  bool result = true;
  if (apGreetTopic || apGreetTopicInfo)
    apActor->uiMoreFlags &= ~0x40u;
  if (pHigh) {
    if (IsPCapLineFired())
      result = ProcessGreet_High(apActor, apGreetTopic, apGreetTopicInfo,
                                 abForceSub, abStop, abQue, abSayCallBack);
  } else {
    MemoryContextScope context(0x72);
    ObjectRefHandle targetHandle(apActor->hDialogueItemTarget);
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<
        TESObjectREFR, HandleManager>::GetSmartPointer(targetHandle, spref);
    NiPointer<Actor> spdiatarget;
    if (spref)
      spdiatarget.Set(spref->cFormType == 0x41 ? static_cast<Actor *>(spref.ptr)
                                               : 0);
    if (apGreetTopic) {
      DialogueItem voice;
      CurrentSpeakingTopicID = apGreetTopic->iFormID;
      if (apGreetTopic->InitDialogueItem(voice, apActor, spdiatarget.ptr,
                                         apGreetTopicInfo, 0, 0)) {
        voice.FirstResponse();
        if (voice.GetCurrentResponse()) {
          voice.RunResult(BeginScript, false);
          if (abSayCallBack) {
            TESObjectREFR_SetSayToTopic(apActor, apGreetTopic);
            TESObjectREFR_SetSayToTopicInfo(apActor,
                          new DialogueItem(static_cast<DialogueItem &&>(voice)),
                          0, 0);
            Actor::SayToCallBack(
                reinterpret_cast<void *>(static_cast<size_t>(apActor->iFormID)),
                true);
          } else {
            voice.RunResult(EndScript, false);
            voice.RunStartSceneOnEndResult();
            apActor->hDialogueItemTarget.value = BSUntypedPointerHandle_21_5_hNull;
          }
        }
      } else
        result = false;
    }
    Actor::DialogueConversationCallBack(
        reinterpret_cast<void *>(static_cast<size_t>(apActor->iFormID)), true);
    apActor->UpdateSoundCallBack(true);
  }
  return result;
}
}   // namespace ns_AIProcess_ProcessGreet_TESTopic

// @f4 0x140e2ad80  game/ai/AIProcess.cpp:1683
struct AIProcess_ProcessTravel_Object;
void AIProcess_ProcessTravel_High(AIProcess_ProcessTravel_Object* object, void* a, void* b, void* c, void* e, bool d);
void AIProcess_ProcessTravel_MiddleHigh(AIProcess_ProcessTravel_Object* object, void* a, void* b, void* c, void* e);

// Reasoned: dispatches to the handler for whichever part (0x10, else 0x08) exists.
struct AIProcess_ProcessTravel_Object
{
    void AIProcess_ProcessTravel(void* a, void* b, void* c, void* e, bool d);

    uint64_t unk00;
    void*    second; // 0x08
    void*    first;  // 0x10
};

void AIProcess_ProcessTravel_Object::AIProcess_ProcessTravel(void* a, void* b, void* c, void* e, bool d)
{
    if (first)
        AIProcess_ProcessTravel_High(this, a, b, c, e, d);
    else if (second)
        AIProcess_ProcessTravel_MiddleHigh(this, a, b, c, e);
}

// @f4 0x140e2adb0  game/ai/AIProcess.cpp:1867
namespace ns_AIProcess_GetAlert {
// An object with packed flags at +0xde.  src: reasoned name
struct AIProcess {
    char unknown000[0xde];
    uint8_t ucLowProcessFlags;

    uint32_t AIProcess_GetAlert() const;
};

// The 1-bit field at bit 3.
uint32_t AIProcess::AIProcess_GetAlert() const
{
    return (ucLowProcessFlags >> 3) & 1;
}
}   // namespace ns_AIProcess_GetAlert

// @f4 0x140e2add0  game/ai/AIProcess.cpp:1873
// src: REASONED sets or clears one field bit according to the requested state.
void SetByteBitAtDEMask8(uint8_t* fields, bool enabled) {
    if (enabled) {
        fields[222] |= 0x8;
    } else {
        fields[222] &= ~0x8;
    }
}

// @f4 0x140e2adf0  game/ai/AIProcess.cpp:1861
namespace ns_AIProcess_GetPackageIdleDone {
// An object with packed flags at +0xde.  src: reasoned name
struct AIProcess {
    char unknown000[0xde];
    uint8_t ucLowProcessFlags;

    uint32_t AIProcess_GetPackageIdleDone() const;
};

// The 1-bit field at bit 6.
uint32_t AIProcess::AIProcess_GetPackageIdleDone() const
{
    return (ucLowProcessFlags >> 6) & 1;
}
}   // namespace ns_AIProcess_GetPackageIdleDone

// @f4 0x140e2ae10  game/ai/AIProcess.cpp:2052
namespace ns_AIProcess_ClearAcquireList {
struct MemoryManager {
  void UpdateInitState(unsigned *);
  void Deallocate(void *, bool);
};
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
inline void FreeStorage(void *object) {
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_Instance_cbuffer.UpdateInitState(&MemoryManager_Instance_uiinitFence);
  MemoryManager_Instance_cbuffer.Deallocate(object, false);
}
struct ExtraDataList {
  long uiRefCount;
};
void ClearEmbeddedList(ExtraDataList *);
struct ObjectstoAcquire {
  unsigned handle;
  char state[20];
  ExtraDataList *records;
  ~ObjectstoAcquire() {
    ExtraDataList *old = records;
    if (old && !_InterlockedDecrement(&old->uiRefCount)) {
      ClearEmbeddedList(old);
      FreeStorage(old);
    }
  }
  static void operator delete(void *p) { FreeStorage(p); }
};
void BSSimpleList_ObjectstoAcquire_RemoveAll(BSSimpleList<ObjectstoAcquire *> *, void *, void *);
template <class T> void ReleaseNode(BSSimpleList<T> *node) {
  node->m_pkNext = 0;
  BSSimpleList_ObjectstoAcquire_RemoveAll(node, 0, 0);
  FreeStorage(node);
}
template <class T> void RemoveHead(BSSimpleList<T> *head) {
  BSSimpleList<T> *next = head->m_pkNext;
  if (next) {
    head->m_pkNext = next->m_pkNext;
    head->m_item = next->m_item;
    ReleaseNode(next);
  } else
    head->m_item = 0;
}
template <class T> __forceinline void RemoveItem(BSSimpleList<T> *head, const T &item) {
  BSSimpleList<T> *node = 0, *predecessor = 0;
  if (head->m_pkNext || head->m_item) {
    node = head;
    predecessor = head;
  }
  for (; node; node = node->m_pkNext) {
    if (node->m_item == item)
      break;
    predecessor = node;
  }
  if (node) {
    if (node == head) {
      RemoveHead(head);
    } else {
      predecessor->m_pkNext = node->m_pkNext;
      ReleaseNode(node);
    }
  }
}
class AIProcess {
public:
  char processState[0x68];
  BSSimpleList<ObjectstoAcquire *> ObjectList;
  void ClearAcquireList();
};
// src: PC_PDB_2019 0x140e2ae10
void AIProcess::ClearAcquireList() {
  typedef BSSimpleList<ObjectstoAcquire *> AcquireList;
  AcquireList *head = &ObjectList;
  while (head->m_pkNext || head->m_item) {
    ObjectstoAcquire *item = head->m_item;
    if (item) {
      delete item;
      RemoveItem(&ObjectList, item);
    }
  }
}
}   // namespace ns_AIProcess_ClearAcquireList

// @f4 0x140e2afd0  game/ai/AIProcess.cpp:2075
namespace ns_AIProcess_IsAFollower {
// An object with packed flags at +0xde.  src: reasoned name
struct AIProcess {
    char unknown000[0xde];
    uint8_t ucLowProcessFlags;

    uint32_t AIProcess_IsAFollower() const;
};

// The 1-bit field at bit 4.
uint32_t AIProcess::AIProcess_IsAFollower() const
{
    return (ucLowProcessFlags >> 4) & 1;
}
}   // namespace ns_AIProcess_IsAFollower

// @f4 0x140e2aff0  game/ai/AIProcess.cpp:2081
// src: REASONED sets or clears one field bit according to the requested state.
void SetByteBitAtDEMask10(uint8_t* fields, bool enabled) {
    if (enabled) {
        fields[222] |= 0x10;
    } else {
        fields[222] &= ~0x10;
    }
}

// @f4 0x140e2b400  game/ai/AIProcess.cpp:2089
namespace ns_AIProcess_ClearObjectFromAcquireList_TESObjectREFR {
struct MemoryManager {
  void UpdateInitState(unsigned *);
  void Deallocate(void *, bool);
};
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence, BSUntypedPointerHandle_21_5_hNull;
void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(unsigned *, TESObjectREFR *);
inline void FreeStorage(void *object) {
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_Instance_cbuffer.UpdateInitState(&MemoryManager_Instance_uiinitFence);
  MemoryManager_Instance_cbuffer.Deallocate(object, false);
}
struct ExtraDataList {
  long uiRefCount;
};
void ClearEmbeddedList(ExtraDataList *);
struct ObjectstoAcquire {
  unsigned handle;
  char state[20];
  ExtraDataList *records;
  ~ObjectstoAcquire() {
    ExtraDataList *old = records;
    if (old && !_InterlockedDecrement(&old->uiRefCount)) {
      ClearEmbeddedList(old);
      FreeStorage(old);
    }
  }
  static void operator delete(void *p) { FreeStorage(p); }
};
void ObjectstoAcquire_scalar_deleting_dtor(ObjectstoAcquire *, unsigned);
void BSSimpleList_ObjectstoAcquire_RemoveAll(BSSimpleList<ObjectstoAcquire *> *, void *, void *);
void BSSimpleList_TESObjectREFR_dtor(BSSimpleList<TESObjectREFR *> *);
inline void ClearNode(BSSimpleList<ObjectstoAcquire *> *node) {
  BSSimpleList_ObjectstoAcquire_RemoveAll(node, 0, 0);
}
inline void ClearNode(BSSimpleList<TESObjectREFR *> *node) {
  BSSimpleList_TESObjectREFR_dtor(node);
}
template <class T> void ReleaseNode(BSSimpleList<T> *node) {
  node->m_pkNext = 0;
  ClearNode(node);
  FreeStorage(node);
}
template <class T> void RemoveHead(BSSimpleList<T> *head) {
  BSSimpleList<T> *next = head->m_pkNext;
  if (next) {
    head->m_pkNext = next->m_pkNext;
    head->m_item = next->m_item;
    ReleaseNode(next);
  } else
    head->m_item = 0;
}
class AIProcess {
public:
  char processState[0x68];
  BSSimpleList<ObjectstoAcquire *> ObjectList;
  BSSimpleList<TESObjectREFR *> GenericLocationsList;
  ObjectstoAcquire *pAcquireObject, *pSavedAcquireObject;
  void ClearObjectFromAcquireList(TESObjectREFR *apRef);
};
// src: PC_PDB_2019 0x140e2b400
void AIProcess::ClearObjectFromAcquireList(TESObjectREFR *apRef) {
  unsigned ahRef;
  if (apRef && !(apRef->m_uiRefCount & 0x3ff))
    ahRef = BSUntypedPointerHandle_21_5_hNull;
  else
    BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&ahRef, apRef);
  if (pAcquireObject && pAcquireObject->handle == ahRef) {
    ObjectstoAcquire_scalar_deleting_dtor(pAcquireObject, 1);
    pAcquireObject = 0;
  }
  if (pSavedAcquireObject && pSavedAcquireObject->handle == ahRef) {
    ObjectstoAcquire_scalar_deleting_dtor(pSavedAcquireObject, 1);
    pSavedAcquireObject = 0;
  }
  typedef BSSimpleList<ObjectstoAcquire *> AcquireList;
  typedef BSSimpleList<TESObjectREFR *> LocationList;
  AcquireList *it = &ObjectList;
  while (it && it->m_item) {
    ObjectstoAcquire *item = it->m_item;
    it = it->m_pkNext;
    if (item->handle == ahRef) {
      AcquireList *head = &ObjectList;

      AcquireList *node = 0, *predecessor = 0;
      if (head->m_pkNext || head->m_item) {
        node = &ObjectList;
        predecessor = head;
      }
      for (; node; node = node->m_pkNext) {
        if (node->m_item == item)
          break;
        predecessor = node;
      }
      if (node) {
        if (node == head) {
          RemoveHead(head);
        } else {
          predecessor->m_pkNext = node->m_pkNext;
          ReleaseNode(node);
        }
      }
      delete item;
    }
  }
  LocationList *node = &GenericLocationsList, *previous = 0;
  while (node && node->m_item) {
    if (node->m_item == apRef) {
      if (previous) {
        LocationList *head = previous;
        TESObjectREFR *value = node->m_item;
        if (head->m_pkNext || head->m_item) {
          LocationList *node = head;
          LocationList *predecessor = node;
          for (; node; node = node->m_pkNext) {
            if (node->m_item == value) {
              if (node == head) {
                RemoveHead(head);
              } else {
                predecessor->m_pkNext = node->m_pkNext;
                ReleaseNode(node);
              }
              break;
            }
            predecessor = node;
          }
        }
        node = previous->m_pkNext;
      } else
        RemoveHead(node);
    } else {
      previous = node;
      node = node->m_pkNext;
    }
  }
}
}   // namespace ns_AIProcess_ClearObjectFromAcquireList_TESObjectREFR

// @f4 0x140e2b7b0  game/ai/AIProcess.cpp:1419
struct TargetStruct
{
    uint8_t unk00[0xd0];
    uint32_t unk0d0;
};

struct SourceStruct
{
    uint8_t unk00[0x14];
    uint32_t unk014;
};

extern "C" void AIProcess_SetSpeakingTopic(TargetStruct* self, SourceStruct* src)
{
    if (src == nullptr)
    {
        self->unk0d0 = 0;
    }
    else
    {
        self->unk0d0 = src->unk014;
    }
}

// @f4 0x140e2b7d0  game/ai/AIProcess.cpp:1406
void* TESForm_GetFormByNumericID(uint32_t id); // looks an object up by id

// Reasoned: the object for the id at 0xd0, or NULL.
struct AIProcess_GetSpeakingTopic_Owner
{
    void* AIProcess_GetSpeakingTopic() const;

    uint8_t  unk00[0xd0];
    uint32_t id; // 0xd0
};

void* AIProcess_GetSpeakingTopic_Owner::AIProcess_GetSpeakingTopic() const
{
    return id ? TESForm_GetFormByNumericID(id) : NULL;
}

// @f4 0x140e2b7f0  game/ai/AIProcess.cpp:2215
namespace ns_AIProcess_MoveRider {
// Applies the update to the object.  src: reasoned name
extern "C" void TESObjectREFR_ForEachInteraction_lambda_643ddb6f(void* aObject, void** aSlot);

// The owner.  src: reasoned name
class MiddleLowProcessData;
class MiddleHighProcessData;
struct AIProcess
{
    MiddleLowProcessData* pMiddleLow;  // 0x00
    MiddleHighProcessData* pMiddleHigh;  // 0x08
};

// The target's flags.  src: reasoned name
struct TargetFlags
{
    unsigned int b0 : 1;
    unsigned int b1 : 1;  // bit 1
    unsigned int b2 : 1;
    unsigned int b3 : 1;
    unsigned int b4 : 1;
    unsigned int b5 : 1;
    unsigned int b6 : 1;
    unsigned int b7 : 1;
    unsigned int b8 : 1;
    unsigned int b9 : 1;
    unsigned int b10 : 1;
    unsigned int b11 : 1;
    unsigned int b12 : 1;
    unsigned int b13 : 1;
    unsigned int b14 : 1;
    unsigned int b15 : 1;
    unsigned int b16 : 1;
    unsigned int b17 : 1;
    unsigned int b18 : 1;
    unsigned int b19 : 1;
    unsigned int b20 : 1;
    unsigned int b21 : 1;
    unsigned int b22 : 1;
    unsigned int b23 : 1;
    unsigned int b24 : 1;
    unsigned int b25 : 1;
    unsigned int b26 : 1;
    unsigned int b27 : 1;
    unsigned int b28 : 1;
    unsigned int b29 : 1;
    unsigned int b30 : 1;
    unsigned int b31 : 1;
};

// The target object.  src: reasoned name
struct Actor
{
    char pad000[0x43c];
    TargetFlags m_flags;  // 0x43c
};

// Applies the update when the owner is free and the target is eligible.
// src: reasoned name
void AIProcess_MoveRider(AIProcess* self, Actor* apActor)
{
    if (self->pMiddleHigh != NULL)
        return;

    if (apActor == NULL)
        return;

    bool flag = apActor->m_flags.b1;
    if (!flag)
        return;

    TESObjectREFR_ForEachInteraction_lambda_643ddb6f(apActor, (void**)&apActor);
}
}   // namespace ns_AIProcess_MoveRider

// @f4 0x140e2b830  game/ai/AIProcess.cpp:2238
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint32_t MaskByteAtDEBy1(const uint8_t* fields) {
    return static_cast<uint32_t>(fields[222]) & 0x1;
}

// @f4 0x140e2b850  game/ai/AIProcess.cpp:2244
// src: REASONED sets or clears one field bit according to the requested state.
void SetByteBitAtDEMask1(uint8_t* fields, bool enabled) {
    if (enabled) {
        fields[222] |= 0x1;
    } else {
        fields[222] &= ~0x1;
    }
}

// @f4 0x140e2b870  game/ai/AIProcess.cpp:2251
namespace ns_AIProcess_GetGenericLocation {
// AIProcess_GetGenericLocation: returns the 32-bit handle at +0xC0 by value (through the caller's buffer).
// src: reasoned (name unknown)
struct Handle {
    Handle(uint32_t a_value) : value(a_value) {}

    uint32_t value;  // 00
};

struct AIProcess {
    uint64_t pMiddleLow;  // 00
    uint64_t pMiddleHigh;  // 08
    uint64_t pHigh;  // 10
    uint64_t CurrentPackage_PackageLock;  // 18
    uint64_t CurrentPackage_pPackage;  // 20
    uint64_t CurrentPackage_pData;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t pCachedValues;  // 58
    uint64_t unk60;  // 60
    uint64_t ObjectList_m_item;  // 68
    uint64_t ObjectList_m_pkNext;  // 70
    uint64_t GenericLocationsList_m_item;  // 78
    uint64_t GenericLocationsList_m_pkNext;  // 80
    uint64_t pAcquireObject;  // 88
    uint64_t pSavedAcquireObject;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t pItemBeingUsed;  // A8
    uint64_t fCombatDelayTimer;  // B0
    uint64_t unkB8;  // B8
    uint32_t hGenericLocation;  // C0

    Handle AIProcess_GetGenericLocation();
};

Handle AIProcess::AIProcess_GetGenericLocation()
{
    return Handle(hGenericLocation);
}
}   // namespace ns_AIProcess_GetGenericLocation

// @f4 0x140e2b890  game/ai/AIProcess.cpp:2258
namespace ns_AIProcess_SetGenericLocation {
// A 32-bit object handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

// An object with flag bits at +0x28.  src: reasoned name
struct TESObjectREFR {
    char unknown000[0x28];
    uint32_t m_uiRefCount;
};

extern Handle BSUntypedPointerHandle_21_5_hNull;
void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(Handle* handle, TESObjectREFR* target);

// An object holding a handle at +0xc0.  src: reasoned name
struct AIProcess {
    char unknown000[0xc0];
    Handle hGenericLocation;

    void AIProcess_SetGenericLocation(TESObjectREFR* target);
};

// Stores the target's handle, or the null handle for a target with none of flag bits 0x3ff.
void AIProcess::AIProcess_SetGenericLocation(TESObjectREFR* apLoc)
{
    AIProcess* self = this;
    if (apLoc && !(apLoc->m_uiRefCount & 0x3ff)) {
        self->hGenericLocation = BSUntypedPointerHandle_21_5_hNull;
    } else {
        Handle made;
        BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&made, apLoc);
        self->hGenericLocation = made;
    }
}
}   // namespace ns_AIProcess_SetGenericLocation

// @f4 0x140e2b8e0  game/ai/AIProcess.cpp:2264
namespace ns_AIProcess_GetSecondGenericLocation {
// AIProcess_GetSecondGenericLocation: returns the 32-bit handle at +0xC4 by value (through the caller's buffer).
// src: reasoned (name unknown)
struct Handle {
    Handle(uint32_t a_value) : value(a_value) {}

    uint32_t value;  // 00
};

struct AIProcess {
    uint64_t pMiddleLow;  // 00
    uint64_t pMiddleHigh;  // 08
    uint64_t pHigh;  // 10
    uint64_t CurrentPackage_PackageLock;  // 18
    uint64_t CurrentPackage_pPackage;  // 20
    uint64_t CurrentPackage_pData;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t pCachedValues;  // 58
    uint64_t unk60;  // 60
    uint64_t ObjectList_m_item;  // 68
    uint64_t ObjectList_m_pkNext;  // 70
    uint64_t GenericLocationsList_m_item;  // 78
    uint64_t GenericLocationsList_m_pkNext;  // 80
    uint64_t pAcquireObject;  // 88
    uint64_t pSavedAcquireObject;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t pItemBeingUsed;  // A8
    uint64_t fCombatDelayTimer;  // B0
    uint64_t unkB8;  // B8
    uint32_t hGenericLocation;  // C0
    uint32_t hGenericSecondLocation;  // C4

    Handle AIProcess_GetSecondGenericLocation();
};

Handle AIProcess::AIProcess_GetSecondGenericLocation()
{
    return Handle(hGenericSecondLocation);
}
}   // namespace ns_AIProcess_GetSecondGenericLocation

// @f4 0x140e2b900  game/ai/AIProcess.cpp:2271
namespace ns_AIProcess_SetSecondGenericLocation {
// A 32-bit object handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

// An object with flag bits at +0x28.  src: reasoned name
struct TESObjectREFR {
    char unknown000[0x28];
    uint32_t m_uiRefCount;
};

extern Handle BSUntypedPointerHandle_21_5_hNull;
void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(Handle* handle, TESObjectREFR* target);

// An object holding a handle at +0xc4.  src: reasoned name
struct AIProcess {
    char unknown000[0xc4];
    Handle hGenericSecondLocation;

    void AIProcess_SetSecondGenericLocation(TESObjectREFR* target);
};

// Stores the target's handle, or the null handle for a target with none of flag bits 0x3ff.
void AIProcess::AIProcess_SetSecondGenericLocation(TESObjectREFR* apLoc)
{
    AIProcess* self = this;
    if (apLoc && !(apLoc->m_uiRefCount & 0x3ff)) {
        self->hGenericSecondLocation = BSUntypedPointerHandle_21_5_hNull;
    } else {
        Handle made;
        BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&made, apLoc);
        self->hGenericSecondLocation = made;
    }
}
}   // namespace ns_AIProcess_SetSecondGenericLocation

// @f4 0x140e2b950  game/ai/AIProcess.cpp:2279
namespace ns_AIProcess_CalculateIgnoreCombatState {
// src: PC_PDB_2019 0x140e2b950

struct MiddleLowProcessData;
struct MiddleHighProcessData;
struct HighProcessData;
struct ActorPackageData;
struct ActorValueInfo;
struct CachedValues;
struct ObjectstoAcquire;
struct TESBoundObject;
struct BGSListForm;
struct TESObjectREFR;
struct TESForm;
struct CombatController;
class TESPackage;
struct Actor;

// src: PDB 1.10.155
struct PACKAGE_DATA
{
    unsigned int iPackFlags;
    char cPackType;
    char cInterruptOverrideType;
    unsigned __int8 ucMaxSpeed;
    unsigned __int16 iFOBehaviorFlags;
    unsigned __int16 iPackageSpecificFlags;
};

// src: PDB 1.10.155
struct ActorPackage
{
    BSSpinLock PackageLock;
    TESPackage* pPackage;
    ActorPackageData* pData;
    int hTarget;
    int iCurrentProcedureIndex;
    float fPackageStartTime;
    unsigned int iModifiedPackageFlag;
    unsigned __int16 iModifiedInterruptFlag;
    unsigned __int8 ucActorPackageFlags;
    unsigned __int8 ucPreferredSpeed;
};

// src: PDB 1.10.155 (only the members this function touches)
struct ActorValue
{
    ActorValueInfo* pValues[79];
    ActorValueInfo* pWAITING_FOR_PLAYER;
};

// src: PDB 1.10.155 (only the members this function touches)
struct AIProcess
{
    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    HighProcessData* pHigh;
    ActorPackage CurrentPackage;
    unsigned char pad_48[0x99];
    bool bIgnoringCombat;

    void CalculateIgnoreCombatState(Actor* apActor, TESPackage* apPack);
};

// The value owner reached through the actor at offset 0x58.
struct ActorValueOwner
{
    virtual void Unk_00();
    virtual float GetActorValue(ActorValueInfo* apActorValue);
};

// src: PDB 1.10.155 (only the members this function touches)
struct Actor
{
    unsigned char pad_00[0x58];
    ActorValueOwner ValueOwner;
    unsigned char pad_60[0x328 - 0x60];
    CombatController* pCombatController;
};

// src: PDB 1.10.155
struct TESForm
{
    unsigned char pad_00[0x20];
};

class TESPackage : public TESForm
{
public:
    PACKAGE_DATA PackData;
};

extern ActorValue* BSTSingletonImplicit_ActorValue_QInstance();
extern void CombatController_PauseCombat(CombatController* apController);
extern void CombatController_UnPauseCombat(CombatController* apController);
extern bool Actor_PerformAction_uint(Actor* apActor, unsigned int uiAction, TESObjectREFR* apTarget);
extern TESPackage* AIProcess_GetCommandPackage(AIProcess* apProcess);

void AIProcess::CalculateIgnoreCombatState(Actor* apActor, TESPackage* apPack)
{
    if (apActor == nullptr)
        return;

    bool bIgnoringCombat = this->bIgnoringCombat;
    bool bIgnoreCombat;
    ActorPackage* pCurrentPackage;
    if (this->CurrentPackage.pPackage != nullptr && (pCurrentPackage = &this->CurrentPackage) != nullptr)
    {
        bIgnoreCombat = (pCurrentPackage->iModifiedPackageFlag >> 20) & 1;
    }
    else if (apPack != nullptr)
    {
        bIgnoreCombat = (apPack->PackData.iPackFlags >> 20) & 1;
    }
    else
    {
        bIgnoreCombat = false;
    }

    if (!bIgnoreCombat && AIProcess_GetCommandPackage(this) != nullptr)
    {
        TESPackage* pPackage = this->CurrentPackage.pPackage;
        if (AIProcess_GetCommandPackage(this) == pPackage)
            bIgnoreCombat = (AIProcess_GetCommandPackage(this)->PackData.iPackFlags >> 20) & 1;
    }

    ActorValue* pActorValue = BSTSingletonImplicit_ActorValue_QInstance();
    if (apActor->ValueOwner.GetActorValue(pActorValue->pWAITING_FOR_PLAYER) > 0.0f || bIgnoreCombat)
    {
        if (!bIgnoringCombat)
        {
            this->bIgnoringCombat = true;
            if (apActor->pCombatController != nullptr)
            {
                CombatController_PauseCombat(apActor->pCombatController);
                Actor_PerformAction_uint(apActor, 0x95, nullptr);
            }
        }
    }
    else if (bIgnoringCombat)
    {
        this->bIgnoringCombat = false;
        if (apActor->pCombatController != nullptr)
        {
            CombatController_UnPauseCombat(apActor->pCombatController);
            Actor_PerformAction_uint(apActor, 0x96, nullptr);
        }
    }
}
}   // namespace ns_AIProcess_CalculateIgnoreCombatState

// @f4 0x140e2ba80  game/ai/AIProcess.cpp:2322
namespace ns_AIProcess_IsPackageDoneOnce {
// An object with packed flags at +0xde.  src: reasoned name
struct AIProcess {
    char unknown000[0xde];
    uint8_t ucLowProcessFlags;

    uint32_t AIProcess_IsPackageDoneOnce() const;
};

// The 1-bit field at bit 5.
uint32_t AIProcess::AIProcess_IsPackageDoneOnce() const
{
    return (ucLowProcessFlags >> 5) & 1;
}
}   // namespace ns_AIProcess_IsPackageDoneOnce

// @f4 0x140e2baa0  game/ai/AIProcess.cpp:2328
// src: REASONED sets or clears one field bit according to the requested state.
void SetByteBitAtDEMask20(uint8_t* fields, bool enabled) {
    if (enabled) {
        fields[222] |= 0x20;
    } else {
        fields[222] &= ~0x20;
    }
}

// @f4 0x140e2bac0  game/ai/AIProcess.cpp:2335
float AIProcess_GetDeathTime(const void* record)
{
    const char* data = static_cast<const char*>(record);
    return *reinterpret_cast<const float*>(data + 0x9c);
}

// @f4 0x140e2bad0  game/ai/AIProcess.cpp:2341
namespace ns_AIProcess_SetDeathTime {
class MiddleLowProcessData;
struct AIProcess {
    MiddleLowProcessData* pMiddleLow; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030; void* f038; void* f040; void* f048; void* f050; void* f058; void* f060; void* f068; void* f070; void* f078; void* f080; void* f088; void* f090; int f098;
    float fDeathTime;
    void SetDeathTime(float value);
};

// src: reasoned - field accessor at offset 0x9c
void AIProcess::SetDeathTime(float afDeathTime)
{
    fDeathTime = afDeathTime;
}
}   // namespace ns_AIProcess_SetDeathTime

// @f4 0x140e2bae0  game/ai/AIProcess.cpp:2348
namespace ns_AIProcess_GetDeathTimeStamp {
class Calendar {
public:
    float GetHoursPassedExact() const;
    float GetTimeScale() const;
};
extern Calendar* BSTSingletonSDMBase_pinstanceS_Calendar;
extern float AITimer_fTimer;

class AITimeStamp {
public:
    explicit AITimeStamp(float time = -FLT_MAX) : fTimeStamp(time) {}
private:
    float fTimeStamp;
};

class AIProcess {
public:
    AITimeStamp GetDeathTimeStamp() const;
private:
    char pad00[156];
    float fDeathTime;

    AITimeStamp DeathTimeToStamp() const {
        Calendar* calendar = BSTSingletonSDMBase_pinstanceS_Calendar;
        float now = AITimer_fTimer;
        float seconds = (calendar->GetHoursPassedExact() - fDeathTime) * 3600.0f;
        return AITimeStamp(now - seconds / calendar->GetTimeScale());
    }
};

// src: PC_PDB_2019 0x140e2bae0
AITimeStamp AIProcess::GetDeathTimeStamp() const {
    // Q14: Construct the computed timestamp in the first arm.
    return !(fDeathTime <= 0.0f) ? DeathTimeToStamp() : AITimeStamp();
}
}   // namespace ns_AIProcess_GetDeathTimeStamp

// @f4 0x140e2bf20  game/ai/AIProcess.cpp:2442
namespace ns_AIProcess_ModTrackedDamage {
extern uint64_t TESObjectREFR_pPlayerRefr;

void AIProcess_ModTrackedDamage(uint64_t self, uint64_t apAggressor, float afAmount)
{
    if (apAggressor == 0) {
        return;
    }
    const uint64_t value1 = TESObjectREFR_pPlayerRefr;
    if (apAggressor != value1) {
        return;
    }
    const float value2 = *reinterpret_cast<const float*>(self + 0xa0);
    *reinterpret_cast<float*>(self + 0xa0) = (afAmount + value2);
    return;
}
}   // namespace ns_AIProcess_ModTrackedDamage

// @f4 0x140e2bf50  game/ai/AIProcess.cpp:2449
namespace ns_AIProcess_ClearCachedActorValues {
struct Part;
void CachedValues_ClearCachedActorValues(Part* part);

// An object with an optional part at +0x58.  src: reasoned name
struct AIProcess {
    char unknown000[0x58];
    Part* pCachedValues;

    void AIProcess_ClearCachedActorValues();
};

// Hands the part on when there is one.
void AIProcess::AIProcess_ClearCachedActorValues()
{
    if (pCachedValues)
        CachedValues_ClearCachedActorValues(pCachedValues);
}
}   // namespace ns_AIProcess_ClearCachedActorValues

// @f4 0x140e2c3e0  game/ai/AIProcess.cpp:2529
namespace ns_AIProcess_SetEquippedItem {
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContextScope {
    unsigned previous;
    explicit MemoryContextScope(unsigned context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = previous; }
};
class BGSEquipSlot;
class TESObjectREFR {
public:
    BGSEquipIndex GetEquipIndex(const BGSEquipSlot*) const;
};
class Actor : public TESObjectREFR {};
class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    long refCount;
};
class BGSObjectInstance {
public:
    BGSObjectInstance(const BGSObjectInstance&);
    ~BGSObjectInstance() {
        TBO_InstanceData* instance = spInstanceData;
        if (instance && _InterlockedDecrement(&instance->refCount) == 0) delete instance;
    }
    TESForm* pObject;
    TBO_InstanceData* spInstanceData;
};
template<class T> class BGSObjectInstanceT : public BGSObjectInstance {};
class EquippedItemData : public NiRefObject {};
class EquippedWeaponData : public EquippedItemData {
public:
    char weaponState[0x98];
    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    EquippedWeaponData(Actor*, const BGSObjectInstanceT<TESObjectWEAP>&, BGSEquipIndex);
};
template<class T> class NiPointer {
public:
    T* m_pObject;
    NiPointer(T* object = 0) : m_pObject(object) { if (object) object->IncRefCount(); }
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    NiPointer& operator=(T* object) {
        if (object != m_pObject) {
            if (object) object->IncRefCount();
            if (m_pObject) m_pObject->DecRefCount();
            m_pObject = object;
        }
        return *this;
    }
};
class EquippedItem {
public:
    EquippedItem(const BGSObjectInstance& item, const BGSEquipSlot* slot, BGSEquipIndex index, EquippedItemData* data)
        : Item(item), pEquipSlot(slot), EquipIndex(index), spData(data) {}
    bool operator>(const EquippedItem& rhs) const { return EquipIndex.uiIndex > rhs.EquipIndex.uiIndex; }
    BGSObjectInstance Item;
    const BGSEquipSlot* pEquipSlot;
    BGSEquipIndex EquipIndex;
    NiPointer<EquippedItemData> spData;
};
template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned index) const { return static_cast<const T*>(this->data)[index]; }
    bool Insert(unsigned index, const T& value);
};

template<class T, class Allocator>
unsigned SortedInsert(BSTArray<T, Allocator>& arArray, const T& arValue)
{
    unsigned index = ~0u;

    if (arArray.size == 0) {
        index = 0;
    } else {
        int low = 0;
        int high = static_cast<int>(arArray.size) - 1;
        while (low <= high && index == ~0u) {
            int middle = low + ((high - low) >> 1);
            const T& element = arArray[static_cast<unsigned>(middle)];
            if (!(arValue > element)) {
                if (element > arValue)
                    high = middle - 1;
                else
                    index = middle;
            } else {
                low = middle + 1;
            }
        }
        if (index == ~0u)
            index = low;
    }
    if (index != ~0u)
        arArray.Insert(index, arValue);
    return index;
}

class MiddleHighProcessData {
public:
    char processData[0x288];
    BSTArray<EquippedItem, BSTArrayHeapAllocator> EquippedItems;
};
class AIProcess;
extern BSSpinLock* AIProcess_GetEquippedItemArrayLock(const AIProcess*);
class MiddleLowProcessData;
class AIProcess {
public:
    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    void NotifyItemEquipped(Actor*, const EquippedItem&);
    void SetEquippedItem(Actor*, const BGSObjectInstance&, const BGSEquipSlot*) throw();
};

// src: PC_PDB_2019 0x140e2c3e0
void AIProcess::SetEquippedItem(Actor* apActor, const BGSObjectInstance& arItem, const BGSEquipSlot* apSlot) throw() {
    MemoryContextScope context(0x70);
    if (pMiddleHigh) {
        BGSEquipIndex equipIndex = apActor->GetEquipIndex(apSlot);
        NiPointer<EquippedItemData> data;
        if (arItem.pObject->cFormType == 0x2b)
            data = new EquippedWeaponData(apActor, static_cast<const BGSObjectInstanceT<TESObjectWEAP>&>(arItem), equipIndex);
        EquippedItem insertedItem(arItem, apSlot, equipIndex, data.m_pObject);
        {
            BSAutoLock<BSSpinLock> lock(AIProcess_GetEquippedItemArrayLock(this));
            SortedInsert(pMiddleHigh->EquippedItems, insertedItem);
        }
        NotifyItemEquipped(apActor, insertedItem);
    }
}
}   // namespace ns_AIProcess_SetEquippedItem

// @f4 0x140e2ca00  game/ai/AIProcess.cpp:2593
namespace ns_AIProcess_NotifyItemEquipped {
class NiAVObject { public: char pad[0xa0]; NiPoint3 worldTranslate; };
class TESForm { public: virtual ~TESForm(); char pad08[0x12]; unsigned char formType; };
class TESAmmo;
class TESBoundObject : public TESForm {};
class TBO_InstanceData { public: virtual ~TBO_InstanceData(); };

class TESObjectWEAP : public TESBoundObject {
public:
    class InstanceData : public TBO_InstanceData {
    public:
        char pad08[8];
        BGSSoundDescriptorForm* pAttackSound;      // 10
        BGSSoundDescriptorForm* pAttackSound2D;    // 18
        char pad20[8];
        BGSSoundDescriptorForm* pEquipSound;       // 28
        char pad30[0x38];
        TESAmmo* pAmmo;                             // 68
    };
    char padWeap[0x198 - 0x20];
    InstanceData weaponData;                        // 198

    TESAmmo* GetAmmo(TBO_InstanceData* apInstance) const { return apInstance ? static_cast<InstanceData*>(apInstance)->pAmmo : weaponData.pAmmo; }
    BGSSoundDescriptorForm* GetAttackSound(TBO_InstanceData* apInstance) const { return apInstance ? static_cast<InstanceData*>(apInstance)->pAttackSound : weaponData.pAttackSound; }
    BGSSoundDescriptorForm* GetAttackSound2D(TBO_InstanceData* apInstance) const { return apInstance ? static_cast<InstanceData*>(apInstance)->pAttackSound2D : weaponData.pAttackSound2D; }
    BGSSoundDescriptorForm* GetEquipSound(TBO_InstanceData* apInstance) const { return apInstance ? static_cast<InstanceData*>(apInstance)->pEquipSound : weaponData.pEquipSound; }
};

struct BGSObjectInstance {
    TESBoundObject* pObject;
    TBO_InstanceData* pInstanceData;
};

class EquippedItem {
public:
    BGSObjectInstance Item;
    const BGSEquipSlot* pEquipSlot;
    BGSEquipIndex EquipIndex;
    EquippedItemData* spData;
};

class Actor {
public:
    virtual void vf000();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void vf005();
    virtual void vf006();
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
    virtual void vf050();
    virtual void vf051();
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
    virtual void vf076();
    virtual void vf077();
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
    virtual NiAVObject* Get3D() const;
};

class BSAudio : public BSAudioManager {};
extern BSAudio& BSAudioManager_QInstance();
static inline float GetListenerDistance(const NiPoint3& arPosition) { return BSAudioManager_QInstance().GetListenerDistance(arPosition); }

struct ActorInventoryEvent {
    unsigned int eType;
    BGSEquipIndex EquipIndex;
};

class AIProcess;
extern void AIProcess_NotifyInventoryEvent(AIProcess* self, const ActorInventoryEvent& arEvent);
class AIProcess {
public:
    void SetCurrentAmmo(BGSEquipIndex aEquipIndex, TESAmmo* apAmmo);
    void NotifyItemEquipped(Actor* apActor, const EquippedItem& arEquippedItem);
};

// src: PC_PDB_2019 0x140e2ca00
void AIProcess::NotifyItemEquipped(Actor* apActor, const EquippedItem& arEquippedItem)
{
    if (arEquippedItem.Item.pObject->formType == 0x2b) {
        SetCurrentAmmo(arEquippedItem.EquipIndex, static_cast<TESObjectWEAP*>(arEquippedItem.Item.pObject)->GetAmmo(arEquippedItem.Item.pInstanceData));
        float fDistance = apActor->Get3D() ? GetListenerDistance(apActor->Get3D()->worldTranslate) : 0.0f;
        if (static_cast<TESObjectWEAP*>(arEquippedItem.Item.pObject)->GetAttackSound(arEquippedItem.Item.pInstanceData)) {
            BSAudioManager_QInstance().PrecacheDescriptor(*static_cast<TESObjectWEAP*>(arEquippedItem.Item.pObject)->GetAttackSound(arEquippedItem.Item.pInstanceData), fDistance, 0x11, 0);
        }
        if (static_cast<TESObjectWEAP*>(arEquippedItem.Item.pObject)->GetAttackSound2D(arEquippedItem.Item.pInstanceData)) {
            BSAudioManager_QInstance().PrecacheDescriptor(*static_cast<TESObjectWEAP*>(arEquippedItem.Item.pObject)->GetAttackSound2D(arEquippedItem.Item.pInstanceData), fDistance, 0x12, 0);
        }
        if (static_cast<TESObjectWEAP*>(arEquippedItem.Item.pObject)->GetEquipSound(arEquippedItem.Item.pInstanceData)) {
            BSAudioManager_QInstance().PrecacheDescriptor(*static_cast<TESObjectWEAP*>(arEquippedItem.Item.pObject)->GetEquipSound(arEquippedItem.Item.pInstanceData), fDistance, 0x11, 0);
        }
        ActorInventoryEvent Event;
        Event.eType = 0;
        Event.EquipIndex = arEquippedItem.EquipIndex;
        AIProcess_NotifyInventoryEvent(this, Event);
    }
}
}   // namespace ns_AIProcess_NotifyItemEquipped

// @f4 0x140e2cbe0  game/ai/AIProcess.cpp:2618
namespace ns_AIProcess_NotifyItemUnequipped {
class AIProcess;
class Actor;
extern "C" void EquippedWeaponData_ReleaseSounds(void* self, int value);
extern "C" void AIProcess_NotifyInventoryEvent(void* self, void* data);

class EquippedItemData;
struct EquippedItem {
    uint8_t unk00[0x18];
    uint32_t EquipIndex;
    uint8_t unk1c[0x04];
    EquippedItemData* spData;
};

extern "C" void AIProcess_NotifyItemUnequipped(AIProcess* self, Actor* unused, EquippedItem* obj)
{
    uint8_t* p = *reinterpret_cast<uint8_t**>(obj);
    if (p[0x1a] == 0x2b) {
        EquippedWeaponData_ReleaseSounds(obj->spData, 0);
        struct {
            uint32_t a;
            uint32_t b;
        } local;
        local.a = 0;
        local.b = obj->EquipIndex;
        AIProcess_NotifyInventoryEvent(self, &local);
    }
}
}   // namespace ns_AIProcess_NotifyItemUnequipped

// @f4 0x140e2cc60  game/ai/AIProcess.cpp:2665
// movzx eax, byte ptr [rcx + 0xe2]. // src: reasoned name

unsigned char AIProcess_GetEndAlarm(void* self, void* a2)
{
    return *(unsigned char *)&((fields::AIProcess *)self)->bEndAlarmOnActor;
}

// @f4 0x140e2cc70  game/ai/AIProcess.cpp:2660
namespace ns_AIProcess_SetEndAlarm {
struct AIProcess {
    char m_pad[0xe2];
    unsigned char bEndAlarmOnActor;
    void SetEndAlarm(bool v);
};

void AIProcess::SetEndAlarm(bool abFlag) { bEndAlarmOnActor = abFlag; }
}   // namespace ns_AIProcess_SetEndAlarm

// @f4 0x140e2cc80  game/ai/AIProcess.cpp:2674
namespace ns_AIProcess_CanProcessPackage {
class Actor;
class TESPackage;
class BSFixedString;
class UI;

extern void* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern Actor* TESObjectREFR_pPlayerRefr;
extern float real_3f800000;

bool Actor_GetCommandState(Actor* actor);
int TESPackage_QInterruptOverrideType(TESPackage* package);
const BSFixedString& InterfaceStrings_QMultiActivateMenu();
bool UI_GetMenuOpen_BSFixedString(UI* ui, const BSFixedString& menu);
void Actor_StopMoving(Actor* actor, float value);
bool Actor_IsInActiveCombat(const Actor* actor);

struct LocalTESPackage
{
    uint8_t pad00[0x24];
    int8_t kind;
};

class AIProcess
{
public:
    bool CanProcessPackage(Actor* apActor, TESPackage* apPackage) const;
};

// src: PC_PDB_2019 0x140e2cc80
bool AIProcess::CanProcessPackage(Actor* apActor, TESPackage* apPackage) const
{
    bool result = true;

    if (apActor != nullptr)
    {
        if (Actor_GetCommandState(apActor))
        {
            UI* ui = (UI*)BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
            if (UI_GetMenuOpen_BSFixedString(ui, InterfaceStrings_QMultiActivateMenu()))
            {
                Actor_StopMoving(apActor, real_3f800000);
                result = false;
            }
        }

        if (result)
        {
            if (apActor != TESObjectREFR_pPlayerRefr)
            {
                if (Actor_IsInActiveCombat(apActor))
                {
                    if (TESPackage_QInterruptOverrideType(apPackage) != 4)
                    {
                        int kind = (int)((LocalTESPackage*)apPackage)->kind;
                        result = ((kind - 0x1a) == 0) || ((kind - 0x1a) == 0x10);
                    }
                }
            }
        }
    }

    return result;
}
}   // namespace ns_AIProcess_CanProcessPackage

// @f4 0x140e2cd40  game/ai/AIProcess.cpp:4635
namespace ns_AIProcess_GetPackedDate {
extern int8_t AIProcess_cCurrentGameDay;
extern uint32_t AIProcess_eCurrentGameMonth;
extern uint32_t AIProcess_iCurrentGameYear;

uint32_t AIProcess_GetPackedDate()
{
    return (AIProcess_iCurrentGameYear << 4 | AIProcess_eCurrentGameMonth) << 9 | AIProcess_cCurrentGameDay;
}
}   // namespace ns_AIProcess_GetPackedDate

// @f4 0x140e2cd70  game/ai/AIProcess.cpp:3327
namespace ns_AIProcess_ResetTarget {
class Actor;
struct AIProcess;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct NiRefObject;

class MiddleHighProcessData;
class TESPackage;
struct AIProcess
{
    uint8_t pad0[0x8];
    MiddleHighProcessData* pMiddleHigh;
    uint8_t pad10[0x10];
    TESPackage* CurrentPackage_pPackage;
    uint8_t pad28[0x94];
    int hTarget;
    void ResetTarget(Actor* apArg2);
};

struct Object2
{
    uint8_t pad0[0x40];
    void* m40;
};

struct Object3
{
    int m0;
};

struct Object4
{
    uint8_t pad0[0x10];
    unsigned int m10;
};

struct Object5
{
    uint8_t pad0[0x20];
    unsigned char m20;
};

struct NiRefObject
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount;
};

void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(void*, void*);
Object3* PackageTarget_GetTargReference(void*, void*);
int AIProcess_SetTarget_MiddleHigh(void*, void*, void*);
void* AIProcess_GetRunOncePackage_AIProcess_MiddleHigh_2(void*);

void AIProcess::ResetTarget(Actor* apActor)
{
    unsigned char tmp[4];
    int hpref;
    Object4* spref;
    int tmp4;
    void* result = AIProcess_GetRunOncePackage_AIProcess_MiddleHigh_2(this);
    Object2* value2;
    if (result != 0)
    {
        value2 = (Object2*)result;
    }
    else
    {
        value2 = (Object2*)CurrentPackage_pPackage;
    }
    void* value16 = value2;
    if (value2 != 0 && value2->m40 != 0)
    {
        Object3* result2 = (Object3*)(PackageTarget_GetTargReference(value2->m40, tmp));
        void* value15 = value2;
        if (result2->m0 != 0)
        {
            (Object3*)(PackageTarget_GetTargReference(value2->m40, &hpref));
            spref = 0;
            BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&hpref, &spref);
            void* value14 = spref;
            if (spref != 0)
            {
                Object5* value10 = (Object5*)spref;
                if ((((uint8_t)(spref->m10 >> 5) & 1)) == 0 && hpref != hTarget)
                {
                    void* value9;
                    if (pMiddleHigh != 0)
                    {
                        tmp4 = hpref;
                        void* value6 = spref;
                        AIProcess_SetTarget_MiddleHigh(this, apActor, &tmp4);
                        value9 = value6;
                    }
                    else
                    {
                        hTarget = hpref;
                        value9 = spref;
                    }
                    value10 = (Object5*)value9;
                }
                NiRefObject* sub = (NiRefObject*)&value10->m20;
                long result6 = _InterlockedExchangeAdd((long*)&sub->m_uiRefCount, -1);
                if (((result6 - 1) & 0x3ff) == 0)
                {
                    sub->DeleteThis();
                }
                value14 = value10;
            }
            value15 = value14;
        }
        value16 = value15;
    }
}
}   // namespace ns_AIProcess_ResetTarget

// @f4 0x140e2d170  game/ai/AIProcess.cpp:1541
// src: REASONED sets or clears one field bit according to the requested state.
void SetByteBitAtDEMask40(uint8_t* fields, bool enabled) {
    if (enabled) {
        fields[222] |= 0x40;
    } else {
        fields[222] &= ~0x40;
    }
}

// @f4 0x140e2d190  game/ai/AIProcess.cpp:3192
namespace ns_AIProcess_SetupPathFinding {
class TESObjectCELL;
class TESWorldSpace;
class BSPathingAvoidNodeArray;

class TESObjectREFR
{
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
    virtual void StopPathing();     // slot 249
    char pad08[0x110 - 8];
};


class ActorState
{
public:
    virtual void s00();
    virtual void s01();
    virtual void s02();
    virtual void s03();
    virtual void s04();
    virtual void s05();
    virtual void s06();
    virtual void s07();
    virtual void s08();
    virtual void s09();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual void s31();
    virtual void s32();
    virtual void s33();
    virtual void s34();
    virtual void s35();
    virtual int GetSitSleepState();     // slot 36
    char pad08[16];
};

class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    bool SetPathfindingGoal(const NiPoint3& aDestPoint, TESObjectCELL* apDestIntCell, TESWorldSpace* apDestWorld, float afRadius, BSPathingAvoidNodeArray* apAvoid);
};

class AIProcess
{
public:
    bool SetupPathFinding(Actor* apActor, const NiPoint3& aDestPoint, TESObjectCELL* apDestIntCell, TESWorldSpace* apDestWorld);
};

// src: PC_PDB_2019 0x140e2d190
bool AIProcess::SetupPathFinding(Actor* apActor, const NiPoint3& aDestPoint, TESObjectCELL* apDestIntCell, TESWorldSpace* apDestWorld)
{
    bool result = false;
    int state = apActor->GetSitSleepState();
    if (state == 3 || state == 7)
        apActor->StopPathing();
    else
        result = apActor->SetPathfindingGoal(aDestPoint, apDestIntCell, apDestWorld, -1.0f, 0);
    return result;
}
}   // namespace ns_AIProcess_SetupPathFinding

// @f4 0x140e2d220  game/ai/AIProcess.cpp:3122
namespace ns_AIProcess_SortObjectListByType {
struct ObjectstoAcquire
{
    uint8_t unknown000[0x20];
    int32_t eType;
};

struct ListNode
{
    ObjectstoAcquire* value;
    ListNode* next;
};

struct AIProcess
{
    uint8_t unknown000[0x68];
    ListNode ObjectList;
    void SortObjectListByType();
};

void AIProcess::SortObjectListByType()
{
    ListNode* list = &ObjectList;
    if (list == NULL)
        return;

    int count = 0;
    for (ListNode* node = list; node != NULL; node = node->next)
    {
        if (node->value != NULL)
            ++count;
    }

    bool swapped = true;
    if (count == 0)
        return;

    ListNode* current = list;
    do
    {
        if (!swapped)
            break;
        swapped = false;
        ListNode* scan = current;
        if (current != NULL)
        {
            do
            {
                ObjectstoAcquire* currentItem = current->value;
                ObjectstoAcquire* scanItem = scan->value;
                if (currentItem->eType > scanItem->eType)
                {
                    current->value = scanItem;
                    swapped = true;
                    scan->value = currentItem;
                }
                scan = scan->next;
            } while (scan != NULL);
            current = current->next;
        }
        --count;
    } while (count != 0);
}
}   // namespace ns_AIProcess_SortObjectListByType

// @f4 0x140e2d2a0  game/ai/AIProcess.cpp:3157
namespace ns_AIProcess_SortObjectListByDistance {
// src: PC_PDB_2019 0x140e2d2a0 (ObjectstoAcquire, field read only)
struct ObjectstoAcquire {
    uint8_t pad[0x14];  // src: reasoned
    int32_t iWantValue;  // src: reasoned
};

// src: PC_PDB_2019 0x140e2d2a0 (BSSimpleList<ObjectstoAcquire*>)
struct List {
    ObjectstoAcquire* item;
    List* next;
};

// src: PC_PDB_2019 0x140e2d2a0 (AIProcess, ObjectList only)
struct AIProcess {
    uint8_t pad[0x68];        // src: reasoned
    List ObjectList;  // src: PC_PDB_2019 0x140e2d2a0
    void AIProcess_SortObjectListByDistance();
};

// src: PC_PDB_2019 0x140e2d2a0 (AIProcess::SortObjectListByDistance)
void AIProcess::AIProcess_SortObjectListByDistance() {
    List* outer = &ObjectList;
    if (outer) {
        bool swapped = true;
        while (outer && swapped) {
            swapped = false;
            List* inner = outer;
            while (inner) {
                ObjectstoAcquire* b = outer->item;
                ObjectstoAcquire* a = inner->item;
                if (b->iWantValue > a->iWantValue) {
                    outer->item = a;
                    swapped = true;
                    inner->item = b;
                }
                inner = inner->next;
            }
            outer = outer->next;
        }
    }
}
}   // namespace ns_AIProcess_SortObjectListByDistance

// @f4 0x140e2d660  game/ai/AIProcess.cpp:2966
namespace ns_AIProcess_SetCurrentPackageFromSchedule {
class Actor;
class BGSListForm;
class IAIWorldLocation;
class IPackageDataAIWorldLocationHandle;
class TESPackage;
class TESNPC;
extern "C" TESPackage* TESNPC_ComputePlayerOnElevatorOverridePackage(TESNPC* npc, Actor* actor);

class TESObjectREFR {
public:
    float GetDistanceFromReference(const TESObjectREFR*, bool, bool) const;
};

class Actor : public TESObjectREFR {
public:
    TESPackage* GetPackage();
    TESNPC* GetNPC() const;
    bool IsInSittingSleepingState(bool);
    bool IsFollowing(Actor*);
    TESPackage* GetCurrentEditorPackage();
    TESPackage* InitiateEscortFollowerPackage(Actor&, const IPackageDataAIWorldLocationHandle*, TESPackage*, float,
                                             float, bool, bool);
    bool IsInActiveCombat() const;
    void ClearLookAtTarget();
    void UpdatePackageStartLocation();

    uint8_t precedingActorFlags[0x2d0];
    unsigned int precedingFollowerFlag : 26;
    unsigned int followerFlags : 6;
};

class PlayerCharacter : public Actor {
public:
    uint8_t precedingScheduleFlags[0xe02 - sizeof(Actor)];
    uint8_t scheduleFlags;
};

class AIProcess;
class PlayerCamera {
    friend class AIProcess;
    bool QCameraEquals(unsigned int) const;
};

extern "C" PlayerCharacter* pPlayer_2;
extern "C" PlayerCamera* BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern "C" const float fAIInDialogueCameraPlayerDistanceEntry_uValue_str;
extern "C" const float fFollowWalkMinPlayerinDialogueDistance_uValue_str;
extern "C" const float fFollowWalkMaxPlayerinDialogueDistance_uValue_str;

class AIProcess {
public:
    void SetCurrentPackage(TESPackage*, Actor*);
    void SetupNewPackage();
    void SetSandboxLocation(const IAIWorldLocation*);

private:
    bool SetCurrentPackageFromSchedule(Actor*);

    uint8_t precedingCurrentPackage[0x20];
    TESPackage* currentPackage;
    uint8_t precedingProcessLevel[0xdf - 0x28];
    uint8_t processLevel;
};

// src: PC_PDB_2019 0x140e2d660
bool AIProcess::SetCurrentPackageFromSchedule(Actor* apActor)
{
    TESPackage* package = apActor->GetPackage();
    if (pPlayer_2->scheduleFlags & 4) {
        if (TESPackage* scheduled = TESNPC_ComputePlayerOnElevatorOverridePackage(apActor->GetNPC(), apActor))
            package = scheduled;
    } else if (processLevel <= 1 && !apActor->IsInSittingSleepingState(false)) {
        if (!apActor->IsFollowing(pPlayer_2)) {
            if (!(static_cast<uint8_t>(apActor->followerFlags) & 1))
                goto applyPackage;
            float followDistance = fAIInDialogueCameraPlayerDistanceEntry_uValue_str;
            const float distance = apActor->GetDistanceFromReference(pPlayer_2, false, false);
            followDistance *= 2.0f;
            if (distance > followDistance)
                goto applyPackage;
        }
        if (BSTSingletonSDMBase_pinstanceS_PlayerCamera->QCameraEquals(12)) {
            PlayerCharacter* player = pPlayer_2;
            TESPackage* editorPackage = apActor->GetCurrentEditorPackage();
            package = apActor->InitiateEscortFollowerPackage(*player, nullptr, editorPackage, fFollowWalkMinPlayerinDialogueDistance_uValue_str,
                                                          fFollowWalkMaxPlayerinDialogueDistance_uValue_str, false, false);
        }
    }
applyPackage:
    if (package != currentPackage) {
        SetCurrentPackage(package, apActor);
        SetupNewPackage();
        if (!apActor->IsInActiveCombat())
            apActor->ClearLookAtTarget();
        if (currentPackage)
            apActor->UpdatePackageStartLocation();
        SetSandboxLocation(nullptr);
        return true;
    }
    return false;
}
}   // namespace ns_AIProcess_SetCurrentPackageFromSchedule

// @f4 0x140e2f020  game/ai/AIProcess.cpp:1821
namespace ns_AIProcess_ProcessPursue_Low {
class Actor;
struct AIProcess;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct NiRefObject;

class MiddleHighProcessData;
class HighProcessData;
struct AIProcess
{
    uint8_t pad0[0x8];
    MiddleHighProcessData* pMiddleHigh; // +0x8
    HighProcessData* pHigh; // +0x10
    uint8_t pad18[0xa4];
    unsigned char mbc; // +0xbc
    void ProcessPursue_Low(Actor* apArg2, int apArg3);
};

struct Object2
{
    uint8_t pad0[0x1a];
    unsigned char m1a; // +0x1a
};

struct Object3
{
    uint8_t pad0[0x300];
    Object4* m300; // +0x300
};

struct Object4
{
    uint8_t pad0[0xe2];
    unsigned char me2; // +0xe2
};

struct Object5
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct NiRefObject
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount; // +0x8
};


void* BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(void*, void*);
float TESObjectREFR_GetDistanceSqFromReference(void*, void*, int, int, unsigned char);
int Actor_GetCurrentProcessType(Object3*);
void* Actor_StopAlarmOnActor(void*);
unsigned char Actor_IsAlarmed(void*);
void* Actor_RemoveFleeTarget(Object3*, void*);
void* AIProcess_AddToProcedureIndexRunning(void*, void*, int);
void* AIProcess_ProcessFollow_Low(void*, void*);
void* AIProcess_ProcessFollow_High(void*, void*, int, int, unsigned char);
void* AIProcess_SetTargetForPackage(void*, void*);
void* AIProcess_ProcessFollow_MiddleHigh(void*, void*, int, int);

void AIProcess::ProcessPursue_Low(Actor* apActor, int emovemode)
{
    Object2* sptarget;
    Object5* value22;
    void* result;
    void* value2;
    void* result2;
    void* result3;
    void* result4;
    Object3* sub;
    void* value7;
    void* result5;
    void* value9;
    int result6;
    unsigned char result7;
    void* result8;
    void* result9;
    float result10;
    void* result11;
    void* result12;
    void* result13;
    void* result14;
    NiRefObject* sub2;
    long result15;
    void* result16;
    sptarget = 0;
    result = BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&mbc, &sptarget);
    if (sptarget == 0)
    {
        value2 = sptarget;
        result2 = AIProcess_SetTargetForPackage(this, apActor);
        result3 = BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&mbc, &sptarget);
        if (sptarget != 0)
        {
            goto L_7d;
        }
        result4 = AIProcess_AddToProcedureIndexRunning(this, apActor, 0 + 1);
    }
    else
    {
        L_7d: ;
        sub = (Object3*)(sptarget->m1a == 0x41 ? sptarget : 0);
        void* value21;
        if (sub->m300 != 0 && sub->m300->me2 != 0)
        {
            value7 = sptarget;
            result5 = Actor_StopAlarmOnActor(apActor);
            value21 = value7;
        }
        else
        {
            value9 = sptarget;
            result6 = Actor_GetCurrentProcessType(sub);
            if ((int)result6 < 1)
            {
                result7 = Actor_IsAlarmed(apActor);
                if (result7 == 0)
                {
                    result8 = AIProcess_AddToProcedureIndexRunning(this, apActor, 2);
                    result9 = Actor_RemoveFleeTarget(sub, apActor);
                }
            }
            result10 = TESObjectREFR_GetDistanceSqFromReference(apActor, value9, 0, 0, 1);
            void* value19;
            if (result10 > 4e+04f)
            {
                if (pHigh != 0)
                {
                    result11 = AIProcess_ProcessFollow_High(this, apActor, 0, emovemode, 1);
                    value22 = (Object5*)value9;
                    goto L_140;
                }
                if (pMiddleHigh != 0)
                {
                    result12 = AIProcess_ProcessFollow_MiddleHigh(this, apActor, 0, emovemode);
                    value22 = (Object5*)value9;
                    goto L_140;
                }
                result13 = AIProcess_ProcessFollow_Low(this, apActor);
                value19 = result13;
            }
            else
            {
                result14 = AIProcess_AddToProcedureIndexRunning(this, apActor, 1);
                value19 = result14;
            }
            value21 = value9;
        }
        value22 = (Object5*)value21;
        L_140: ;
        sub2 = (NiRefObject*)&value22->m20;
        result15 = _InterlockedExchangeAdd((long*)&sub2->m_uiRefCount, -1);
        if (((result15 - 1) & 0x3ff) == 0)
        {
            result16 = sub2->DeleteThis();
        }
    }
}
}   // namespace ns_AIProcess_ProcessPursue_Low

// @f4 0x140e2f1a0  game/ai/AIProcess.cpp:2069
void Actor_StartCombat(void*, void*, void*);

void AIProcess_EnterCombat_Low(void*, void* object, void* object2, void* object3)
{
    Actor_StartCombat(object, object2, object3);
}

// @f4 0x140e2fb20  game/ai/AIProcess.cpp:4050
namespace ns_AIProcess_ProcessLand_Low {
class AIProcess;
class Actor;
void AIProcess_AddToProcedureIndexRunning(void*, void*, int);

void AIProcess_ProcessLand_Low(AIProcess* apArg1, Actor* apActor)
{
    AIProcess_AddToProcedureIndexRunning(apArg1, apActor, 1);
}
}   // namespace ns_AIProcess_ProcessLand_Low

// @f4 0x140e30010  game/ai/AIProcess.cpp:4039
namespace ns_AIProcess_ProcessUseItem_Low_Generic {
class Actor;
extern float real_bf800000;

void AIProcess_AddToProcedureIndexRunning(void* self, void* arg, int mode);

struct TESPackage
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
    virtual bool IsActorAtLocation(void* arg, int r8, float xmm3, uint8_t stackArg);
};

struct Inner
{
    char pad00[0x20];
    uint32_t flags;
};

struct AIProcess
{
    char pad00[0x20];
    TESPackage* CurrentPackage_pPackage;
    bool ProcessUseItem_Low_Generic(Actor* arg);
};

bool AIProcess::ProcessUseItem_Low_Generic(Actor* apActor)
{
    TESPackage* sub = CurrentPackage_pPackage;
    if (sub != 0)
    {
        if (!sub->IsActorAtLocation(apActor, 0, real_bf800000, 0))
        {
            AIProcess_AddToProcedureIndexRunning(this, apActor, -1);
            return false;
        }
    }

    if ((uint8_t)(((Inner*)CurrentPackage_pPackage)->flags >> 2) & 1)
        AIProcess_AddToProcedureIndexRunning(this, apActor, 1);

    return false;
}
}   // namespace ns_AIProcess_ProcessUseItem_Low_Generic

// @f4 0x140e30080  game/ai/AIProcess.cpp:4197
namespace ns_AIProcess_ProcessAcquire_Low {
extern const unsigned BSUntypedPointerHandle_21_5_hNull;
class BSHandleRefObject : public NiRefObject {
public:
    void DecRefCount() throw() {
        unsigned remaining = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if (!(remaining & 0x3ff)) DeleteThis();
    }
};
class TESBoundObject : public TESForm {};
class TESObjectLIGH : public TESBoundObject {
public:
    bool TestFlag(unsigned bit) const { return ((data.flags >> bit) & 1) != 0; }
    char components[0x128];
    struct { int time; unsigned radius, color, flags; } data;
};
class __declspec(align(16)) NiPoint3A : public NiPoint3 {};
struct OBJ_REFR { NiPoint3A Angle, Location; TESBoundObject* pObjectReference; };
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    char referenceComponents[0x90];
    OBJ_REFR data;
};
enum PROCESS_TYPE {};
class Actor : public TESObjectREFR { public: PROCESS_TYPE GetCurrentProcessType() const; };
template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  explicit NiPointer(T* object) : m_pObject(object) { if (object) object->IncRefCount(); }
  NiPointer(const NiPointer &rhs) : m_pObject(rhs.m_pObject) {
    if (m_pObject)
      m_pObject->IncRefCount();
  }
  ~NiPointer() throw() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) {
    if (m_pObject != apObject) {
      T *pOld = m_pObject;
      if (apObject) apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld) pOld->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(BSUntypedPointerHandle_21_5_hNull) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs) : iBits(aRhs.iBits) {}
  unsigned int iBits;
};
template <class T, class Handle> class BSPointerHandle : public Handle {};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectHandle;


template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut);
  static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut);
};
// @f4-second-body 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}
typedef BSPointerHandleManagerInterface<TESObjectREFR,HandleManager> ReferenceHandles;

class PackageTarget {
    friend class AIProcess;
    ObjectHandle GetTargReference() const;
};
class BGSIdleCollection;
class TESPackage : public TESForm {
public:
    bool TestFlag(unsigned bit) const { return ((PackData.iPackFlags >> bit) & 1) != 0; }
    virtual bool IsActorAtLocation(Actor*, bool, float, bool);
    struct { unsigned iPackFlags; char cPackType; } PackData;
    int GetInitialTargetCount();
    char packageData[24];
    PackageTarget* pPackTarg;
    BGSIdleCollection* pIdleCollection;
    struct { struct { char dateAndTime[8]; int iDuration; } PSData; } packSched;
    char packageActions[100];
    int ePROCEDURE_TYPE;
};
class AIProcess {
private:
    bool CheckIfHasObject_LowOrMiddleHigh(Actor*, int);
    bool ProcessActivate_Low(Actor*, bool);
    void ProcessEscort_Low(Actor*);
public:
    bool SetTargetForPackage(Actor*);
    void SetProcedureIndexRunning(int);
    void AddToProcedureIndexRunning(Actor*, int);
private:
    void ProcessAcquire_Low(Actor* apActor) throw();
    void* processLevels[3];
    struct { unsigned lock[2]; TESPackage* pPackage; } CurrentPackage;
    char processState[0x94];
    ObjectHandle hTarget;
};
// src: PC_PDB_2019 0x140e30080
void AIProcess::ProcessAcquire_Low(Actor* apActor) throw() {
    NiPointer<TESObjectREFR> sptarget;
    ReferenceHandles::GetSmartPointer(hTarget, sptarget);
    if (!sptarget.m_pObject) {
        SetTargetForPackage(apActor);
        ReferenceHandles::GetSmartPointer(hTarget, sptarget);
    }
    if (sptarget.m_pObject) {
        TESPackage* package = CurrentPackage.pPackage;
        PackageTarget* target = package->pPackTarg;
        if (sptarget.m_pObject && (package->PackData.cPackType == 8 || package->PackData.cPackType == 16)) {
            TESBoundObject* base = sptarget.m_pObject->data.pObjectReference;
            switch (base->cFormType) {
            case 27: case 31: case 32: case 36: case 37: case 39: case 40:
            case 41: case 42: case 45: case 46: case 55: case 65:
                AddToProcedureIndexRunning(apActor, 1);
                return;
            case 34: {
                TESObjectLIGH* light = dynamic_cast<TESObjectLIGH*>(base);
                if (light && !light->TestFlag(1))
                    AddToProcedureIndexRunning(apActor, 1);
                return;
            }
            }
        }
        if (target && target->GetTargReference().iBits)
            goto checkInventory;
    }
    if (CurrentPackage.pPackage->TestFlag(2)) {
checkInventory:
        int count = 1;
        if (CurrentPackage.pPackage->pPackTarg)
            count = CurrentPackage.pPackage->GetInitialTargetCount();
        if (CheckIfHasObject_LowOrMiddleHigh(apActor, count)) {
            if (!CurrentPackage.pPackage->IsActorAtLocation(apActor, false, -1.0f, false)
                && CurrentPackage.pPackage->PackData.cPackType == 3)
                SetProcedureIndexRunning(0);
            else if (CurrentPackage.pPackage->ePROCEDURE_TYPE == PACKAGE_PROCEDURE_EXPLORE_ACQUIRE_GENERIC && !CurrentPackage.pPackage->packSched.PSData.iDuration)
                AddToProcedureIndexRunning(apActor, 2);
            else
                AddToProcedureIndexRunning(apActor, 1);
            if (CurrentPackage.pPackage->PackData.cPackType == 2)
                ProcessEscort_Low(apActor);
        } else if (apActor->GetCurrentProcessType() >= 2)
            ProcessActivate_Low(apActor, true);
    } else {
        if (CurrentPackage.pPackage->ePROCEDURE_TYPE == PACKAGE_PROCEDURE_EXPLORE_ACQUIRE_GENERIC)
            AddToProcedureIndexRunning(apActor, 2);
        else
            AddToProcedureIndexRunning(apActor, 1);
    }
}
}   // namespace ns_AIProcess_ProcessAcquire_Low

// @f4 0x140e307b0  game/ai/AIProcess.cpp:4544
namespace ns_AIProcess_ProcessCustom {
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContextScope {
  unsigned previous;
  explicit MemoryContextScope(unsigned context) : previous(etMemContextS) {
    etMemContextS = context;
  }
  ~MemoryContextScope() { etMemContextS = previous; }
};
class BSHandleRefObject : public NiRefObject {
public:
  void Release() {
    long count = _InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount));
    if (!(count & 0x3ff))
      DeleteThis();
  }
};
class Actor : public TESForm, public BSHandleRefObject {};
class PlayerCharacter : public Actor {
public:
  char playerData[0xdfc - 0x30];
  unsigned char : 3;
  unsigned char bTransporting : 1;
  unsigned char otherFlags[2];
  unsigned char : 4;
  unsigned char bPositioning : 1;
};
extern PlayerCharacter *pPlayer_2;
extern float fEvaluateProcedureTimer_uValue_str;
class Calendar;
extern Calendar *BSTSingletonSDMBase_pinstanceS_Calendar;
extern char Calendar_GetDay(const Calendar *);
class PathingRequest {
public:
  virtual ~PathingRequest();
  virtual unsigned GetType() const;
  long uiRefCount;
  char start[0x48 - 0xc];
  BSPathingGoal Goal;
};
template <class T> class BSTSmartPointer {
public:
  T *pPtr;
  BSTSmartPointer() : pPtr(0) {}
  ~BSTSmartPointer() {
    T *old = pPtr;
    if (old && _InterlockedDecrement(&old->uiRefCount) == 0)
      delete old;
  }
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    if (ptr)
      ptr->Release();
  }
};
class TESCustomPackageData {
public:
  char parameters[58];
  bool bAlwaysRecheckConditions;
};
struct PackageSchedule {
  char start[8];
  int iDuration;
};
class TESPackage : public TESForm {
public:
  char packageData[0x30];
  PackageSchedule packSched;
  TESCustomPackageData *GetCustomPackageData() const;
  bool GetOncePerDay();
  PackageSchedule *GetSchedule() { return &packSched; }
};
class ActorPackage {
public:
  BSSpinLock PackageLock;
  TESPackage *pPackage;
  char runtimeData[0x20];
};
class IVisitProcedures {
public:
  virtual ~IVisitProcedures() {}
  virtual void Visit(IProcedure *, BGSProcessContext &) const = 0;
};
class BGSVisitProceduresProcess : public IVisitProcedures {
public:
  BGSVisitProceduresProcess() : bMaintainSpeedThroughGoal(false) {}
  virtual void Visit(IProcedure *, BGSProcessContext &) const;
  mutable bool bMaintainSpeedThroughGoal;
};
extern unsigned PathingRequestStopMoving_GetClassType();
extern unsigned PathingRequestRotate_GetClassType();
extern bool Actor_GetCurrentPathingRequest(const Actor *, BSTSmartPointer<PathingRequest> &);
extern bool Actor_GetControllingActor_NiPointer(Actor *, NiPointer<Actor> &);
extern float Actor_GetNormalizedSpeedFromMoveMode(const Actor *, bool, bool);
extern void Actor_SetRunOnceExtraPackage(Actor *, TESPackage *, char);
class AIProcess {
public:
  void *pMiddleLow, *pMiddleHigh, *pHigh;
  ActorPackage CurrentPackage;
  char processState[0xe6 - 0x48];
  bool InitializingPosition;
  void SetProcedureEvalTimer(float);
  ActorPackage *GetActorPackageThatIsRunning();
  bool VisitProcedureTree(Actor &, ActorPackage &, IVisitProcedures &, float,
                          bool, bool, bool);
  void AddToProcedureIndexRunning(Actor *, int);

private:
  void ProcessCustom(Actor *apActor, bool abNewPackage, bool abPackageDone,
                     float afSeconds) throw();
};
extern float AIProcess_GetProcedureEvalTimer(const AIProcess *);
extern TESPackage *AIProcess_GetRunOncePackage_AIProcess_MiddleHigh_2(AIProcess *);

// src: PC_PDB_2019 0x140e307b0
void AIProcess::ProcessCustom(Actor *apActor, bool abNewPackage,
                              bool abPackageDone, float afSeconds) throw() {
  MemoryContextScope context(0x70);
  bool evaluate;
  if (abNewPackage || !(AIProcess_GetProcedureEvalTimer(this) > 0.0f) ||
      pPlayer_2->bPositioning || pPlayer_2->bTransporting) {
    evaluate = true;
    SetProcedureEvalTimer(fEvaluateProcedureTimer_uValue_str);
  } else {
    evaluate = false;
  }
  BGSVisitProceduresProcess processVisitor;
  ActorPackage *active = GetActorPackageThatIsRunning();
  bool done = false;
  if (pHigh && active->pPackage) {
    TESCustomPackageData *custom = active->pPackage->GetCustomPackageData();
    if (custom && custom->bAlwaysRecheckConditions)
      evaluate = true;
  }
  if (active && !InitializingPosition)
    done = VisitProcedureTree(*apActor, *active, processVisitor, afSeconds,
                              evaluate, abPackageDone, true);

  BSTSmartPointer<PathingRequest> sppathRequest;
  Actor_GetCurrentPathingRequest(apActor, sppathRequest);
  if (sppathRequest.pPtr) {
    unsigned type = sppathRequest.pPtr->GetType();
    if (processVisitor.bMaintainSpeedThroughGoal && type != PathingRequestStopMoving_GetClassType() &&
        type != PathingRequestRotate_GetClassType()) {
      NiPointer<Actor> spactor;
      Actor_GetControllingActor_NiPointer(apActor, spactor);
      sppathRequest.pPtr->Goal.fNormalizedSpeedAtGoal =
          Actor_GetNormalizedSpeedFromMoveMode(spactor.ptr, false, false);
    }
  }
  if (!abPackageDone && done && GetActorPackageThatIsRunning() == active) {
    TESPackage *runOnce = AIProcess_GetRunOncePackage_AIProcess_MiddleHigh_2(this);
    TESPackage *package = runOnce ? runOnce : CurrentPackage.pPackage;
    if (package && package->GetOncePerDay() &&
        (!package->GetSchedule() || !package->GetSchedule()->iDuration))
      Actor_SetRunOnceExtraPackage(apActor, package,
                    static_cast<char>(Calendar_GetDay(BSTSingletonSDMBase_pinstanceS_Calendar)));
    AddToProcedureIndexRunning(apActor, 1);
  }
}
}   // namespace ns_AIProcess_ProcessCustom

// @f4 0x140e310b0  game/ai/AIProcess.cpp:4628
namespace ns_AIProcess_ProcessAvoidArea_Low {
class AIProcess;
class Actor;
void AIProcess_AddToProcedureIndexRunning(void*, void*, int);

void AIProcess_ProcessAvoidArea_Low(AIProcess* apArg1, Actor* apActor)
{
    AIProcess_AddToProcedureIndexRunning(apArg1, apActor, 1);
}
}   // namespace ns_AIProcess_ProcessAvoidArea_Low

// @f4 0x140e31600  game/ai/AIProcess.h:1380
namespace ns_AIProcess_lambda_1afc758d_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int AIProcess_lambda_1afc758d_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_AIProcess_lambda_1afc758d_operator_call

// @f4 0x140e31630  game/ai/AIProcess.h:1395
namespace ns_AIProcess_lambda_dfdc824d_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int AIProcess_lambda_dfdc824d_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_AIProcess_lambda_dfdc824d_operator_call

// @f4 0x140e31a20  shared/tesforms/character/BGSBaseAlias.h:166
struct Owner6 {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Notify() = 0;
};

// AIProcess_lambda_2620f1c6_operator_call: notify the optional object, then report success.
int AIProcess_lambda_2620f1c6_operator_call(void* self, Owner6* obj)
{
    if (obj) obj->Notify();
    return 1;
}

// @f4 0x140e31a50  shared/tesforms/character/BGSBaseAlias.h:166
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int AIProcess_lambda_2620f1c6_helper_func_cdecl(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}

// @f4 0x140e31cd0  game/ai/AIProcess.cpp:2219
namespace ns_AIProcess_lambda_643ddb6f_operator_call {
// src: PC_PDB_2019 0x140e31cd0

class TESObjectCELL;
class TESWorldSpace;

// src: modding community (NiRefObject)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long m_uiRefCount;
};

// src: PC_PDB_2019 (BSHandleRefObject: the low 10 bits of the count are references)
class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

// src: modding community (NiPointer)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->handleRefObject.DecRefCount();
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: RTTI and reference layout
class TESObjectREFR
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

    TESWorldSpace* GetWorldspace() throw();
    const NiPoint3& GetPosition() const { return location; }
    TESObjectCELL* GetParentCell() const { return parentCell; }

    // The rest of the form data is opaque here.
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    BSHandleRefObject handleRefObject;

private:
    // Opaque reference subobjects and state preceding the parent cell.
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;

    TESObjectCELL* parentCell;
    NiPoint3 rotation;
    uint32_t : 32;
    NiPoint3 location;
};

// src: PC_PDB_2019 (INTERACTION_EXIT)
enum INTERACTION_EXIT
{
    INTERACTION_EXIT_NORMAL,
    INTERACTION_EXIT_FAST,
    INTERACTION_EXIT_INSTANT
};

class Actor : public TESObjectREFR
{
public:
    virtual void PlayPickUpSound();
    virtual float GetHeading() const throw();

    bool Dismount(INTERACTION_EXIT eExit) throw();
    void WarpTo(const NiPoint3& rkPos, float fAngleZ, float fAngleX, TESObjectCELL* pCell, TESWorldSpace* pWorld,
                bool bResetWeapon, bool bUpdate3D, bool bResetAI) throw();
};

class PlayerCharacter;
extern PlayerCharacter* TESObjectREFR_pPlayerRefr;   // the player

// src: PC_PDB_2019 (RefrInteraction, intrusive count after the vtable)
class RefrInteraction
{
public:
    virtual ~RefrInteraction();

    bool GetActor(NiPointer<Actor>& rspActor) const throw();

    volatile long refCount;
};

// src: PC_PDB_2019 (BSTSmartPointer with BSTSmartPointerIntrusiveRefCount)
template <class T>
class BSTSmartPointer
{
public:
    BSTSmartPointer(const BSTSmartPointer& rhs);
    ~BSTSmartPointer()
    {
        T* pOld = pObject;
        if (pOld && _InterlockedDecrement(&pOld->refCount) == 0)
            delete pOld;
    }
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }

    T* pObject;
};

// src: PC_PDB_2019 (BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        kStop,
        kContinue
    };
}

// The lambda's closure: it captures the reference by reference.
struct WarpRiderClosure
{
    Actor*& mount;
    BSContainer::ForEachResult AIProcess_lambda_643ddb6f_operator_call(BSTSmartPointer<RefrInteraction> aspInteraction) const throw();
};

BSContainer::ForEachResult WarpRiderClosure::AIProcess_lambda_643ddb6f_operator_call(BSTSmartPointer<RefrInteraction> aspInteraction) const throw()
{
    NiPointer<Actor> sprider;
    if (aspInteraction != 0 && aspInteraction->GetActor(sprider))
    {
        Actor* pRider = sprider;
        if (pRider == (Actor*)TESObjectREFR_pPlayerRefr)
        {
            pRider->Dismount(INTERACTION_EXIT_INSTANT);
        }
        else
        {
            pRider->WarpTo(mount->GetPosition(), mount->GetHeading(), 0.0f, mount->GetParentCell(),
                           mount->GetWorldspace(), false, true, false);
        }
    }
    return BSContainer::kContinue;
}
}   // namespace ns_AIProcess_lambda_643ddb6f_operator_call

// @f4 0x140e31e70  game/ai/AIProcess.cpp:2584
namespace ns_AIProcess_lambda_0eda5ac6_operator_call {
extern "C" void EquippedWeaponData_ReleaseSounds(void* self, int value);
extern "C" void AIProcess_NotifyInventoryEvent(void* self, void* data);

struct Cls {
    void* unk00;
    uint8_t unk08[0x10];
    uint32_t unk18;
    uint8_t unk1c[0x04];
    void* unk20;
};

extern "C" int AIProcess_lambda_0eda5ac6_operator_call(void* self, Cls* arEquippedItem)
{
    void* p = *reinterpret_cast<void**>(arEquippedItem);
    void* rdi = *reinterpret_cast<void**>(self);
    if (*(static_cast<uint8_t*>(p) + 0x1a) == 0x2b) {
        EquippedWeaponData_ReleaseSounds(arEquippedItem->unk20, 0);
        uint32_t v = arEquippedItem->unk18;
        struct {
            uint32_t a;
            uint32_t b;
        } local;
        local.a = 0;
        local.b = v;
        AIProcess_NotifyInventoryEvent(rdi, &local);
    }
    return BSContainer::Continue;
}
}   // namespace ns_AIProcess_lambda_0eda5ac6_operator_call

// @f4 0x140e31ee0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_AIProcess_lambda_e5990f63_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool AIProcess_lambda_e5990f63_operator_call(HandleOwner* owner, void** aHandle)
{
    void* entry = *aHandle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData((char*)BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_AIProcess_lambda_e5990f63_operator_call

// @f4 0x140e31f60  bsmain/BSQueuedResourceCollection.h:216
namespace ns_AIProcess_lambda_50ecf553_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool AIProcess_lambda_50ecf553_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_AIProcess_lambda_50ecf553_operator_call

// @f4 0x140e32010  bsmain/BSQueuedResourceCollection.h:251
namespace ns_AIProcess_lambda_7b11403a_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool AIProcess_lambda_7b11403a_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_AIProcess_lambda_7b11403a_operator_call

// @f4 0x140e32060  bsmain/BSQueuedResourceCollection.h:251
namespace ns_AIProcess_lambda_7b11403a_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool AIProcess_lambda_7b11403a_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_AIProcess_lambda_7b11403a_helper_func_cdecl

// @f4 0x140e320e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_AIProcess_lambda_63305786_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool AIProcess_lambda_63305786_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_AIProcess_lambda_63305786_operator_call

// @f4 0x140e32100  bsmain/BSQueuedResourceCollection.h:251
namespace ns_AIProcess_lambda_63305786_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool AIProcess_lambda_63305786_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
	return true;
}
}   // namespace ns_AIProcess_lambda_63305786_helper_func_cdecl

// @f4 0x140e32190  game/ai/AIProcess.h:1441
namespace ns_AIProcess_lambda_406ffd19_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int AIProcess_lambda_406ffd19_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_AIProcess_lambda_406ffd19_operator_call

// @f4 0x140e321d0  game/ai/AIProcess.h:1453
namespace ns_AIProcess_lambda_bbf1542e_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int AIProcess_lambda_bbf1542e_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_AIProcess_lambda_bbf1542e_operator_call

// @f4 0x140e32260  shared/tesforms/world/TESObjectREFR.h:1015
namespace ns_AIProcess_lambda_207bcdb4_operator_call {
class TESForm;

struct ContainerEntry {
    uint32_t count;
    TESForm* form;
};

struct InventoryStack {
    void* dispatch;
    uint64_t referenceState;
    InventoryStack* next;
    void* extraData;
    uint32_t count;
};

struct InventoryItem {
    TESForm* object;
    InventoryStack* stack;
};

struct PackageObjectQuery {
    void* location;
    uint32_t type;
};

struct PackageObjectSearch {
    const PackageObjectQuery* query;
    bool found;
};

struct SearchContainerEntry {
    InventoryItem& item;
    PackageObjectSearch& search;
};

bool BGSInventoryItem_IsEquipped_uint(const InventoryItem* item, uint32_t stackIndex);
bool TESPackage_FormMatchesPackageObjectType(TESForm* form, uint32_t type);

uint32_t AIProcess_lambda_207bcdb4_operator_call(SearchContainerEntry* visitor, const ContainerEntry* apContObj)
{
    uint32_t result = 1;
    if (apContObj) {
        InventoryItem& item = visitor->item;
        TESForm* form = apContObj->form;
        uint32_t count = apContObj->count;
        item.object = form;
        if (item.stack) {
            if (count < result)
                count = result;
            item.stack->count = count;
        }

        InventoryItem& current = visitor->item;
        PackageObjectSearch& search = visitor->search;
        if (!BGSInventoryItem_IsEquipped_uint(&current, 0)) {
            uint32_t type = search.query->type;
            if (type)
                TESPackage_FormMatchesPackageObjectType(current.object, type);
        }
        result = !search.found;
    }
    return result;
}
}   // namespace ns_AIProcess_lambda_207bcdb4_operator_call

// @f4 0x140e323f0  game/ai/AIProcess.h:1441
namespace ns_AIProcess_lambda_1ba3314c_operator_call {

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* collector, Form** form);

struct Functor
{
    const uint8_t* formType;
    Collector** collector;

    uint32_t operator()(Form** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add((*collector)->unk00, form);
        return 1;
    }
};

uint32_t AIProcess_lambda_1ba3314c_operator_call(Functor* self, Form** arEquippedItem)
{
    return (*self)(arEquippedItem);
}
}   // namespace ns_AIProcess_lambda_1ba3314c_operator_call

// @f4 0x140e32470  bscore/bstarrayalg.inl:49
namespace ns_ArrayPartitionRecursive_TESPackage {
class ScrapHeap;

class TESPackage;

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
public:
    T* QBuffer() { return static_cast<T*>(this->data); }
    T& operator[](unsigned index) { return QBuffer()[index]; }
};

template <class T, class F, class A>
unsigned ArrayPartitionRecursive(BSTArray<T,A>&, const F&, unsigned, unsigned);

typedef TESPackage* ItemPtr;
typedef int ItemOrder(TESPackage*, TESPackage*);

// src: PC_PDB_2019 0x140e32470
template <>
unsigned ArrayPartitionRecursive<ItemPtr, ItemOrder, BSScrapArrayAllocator>(
    BSTArray<ItemPtr,BSScrapArrayAllocator>& arArray, ItemOrder& arFunctor,
    unsigned aiLowIndex, unsigned aiHighIndex)
{
    unsigned left = aiLowIndex;
    const ItemPtr& pivot = arArray[aiLowIndex];
    unsigned last = aiHighIndex;
    while (left < last) {
        while (left < last && arFunctor(arArray[last], pivot) > 0)
            --last;
        while (left < last && arFunctor(arArray[left], pivot) <= 0)
            ++left;
        if (left < last) {
            ItemPtr* buffer = arArray.QBuffer();
            ItemPtr* lower = buffer + left;
            ItemPtr* upper = buffer + last;
            ItemPtr temp = *lower;
            *lower = *upper;
            *upper = temp;
        }
    }
    ItemPtr& first = arArray[aiLowIndex];
    ItemPtr& end = arArray[last];
    ItemPtr temp = first;
    first = end;
    end = temp;
    return last;
}
}   // namespace ns_ArrayPartitionRecursive_TESPackage

// @f4 0x140e32560  bscore/bstarrayalg.inl:75
namespace ns_ArrayQuickSortRecursive_TESPackage {
uint32_t ArrayPartitionRecursive_TESPackage(Sorter* sorter, void* data, uint32_t low, uint32_t high);

// Recursive quicksort over the range [low, high): partitions, recurses on the left, loops on the right.
void ArrayQuickSortRecursive_TESPackage(Sorter* arArray, void* arFunctor, uint32_t aiLowIndex, uint32_t aiHighIndex)
{
    if (aiLowIndex < aiHighIndex) {
        do {
            uint32_t pivot = ArrayPartitionRecursive_TESPackage(arArray, arFunctor, aiLowIndex, aiHighIndex);
            if (pivot != 0)
                ArrayQuickSortRecursive_TESPackage(arArray, arFunctor, aiLowIndex, pivot - 1);
            if (pivot >= arArray->count - 1)
                break;
            aiLowIndex = pivot + 1;
        } while (aiLowIndex < aiHighIndex);
    }
}
}   // namespace ns_ArrayQuickSortRecursive_TESPackage

// @f4 0x140e32660  bscore/BSTArray.inl:1352
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ConstructItems_EquippedItem {
class BGSEquipSlot;
class TESForm;
class TBO_InstanceData;
class BGSObjectInstance;
extern void BGSObjectInstance_ctor(BGSObjectInstance*, const BGSObjectInstance&) throw();
class BGSObjectInstance {
public:
    TESForm* object;
    TBO_InstanceData* instanceData;
    BGSObjectInstance(const BGSObjectInstance& other) { BGSObjectInstance_ctor(this, other); }
};
class EquippedItemData {
public:
    virtual ~EquippedItemData();
    long refCount;
};
template<class T>
class NiPointer {
    T* pointer;
public:
    NiPointer(const NiPointer& other) : pointer(other.pointer) {
        T* object = other.pointer;
        if (object)
            _InterlockedIncrement(&object->refCount);
        pointer = object;
    }
};
class EquippedItem {
public:
    BGSObjectInstance item;
    const BGSEquipSlot* equipSlot;
    unsigned equipIndex;
    NiPointer<EquippedItemData> data;
};
template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class Arg> void ConstructItems(unsigned, unsigned, Arg);
};
template<> template<>
// src: PC_PDB_2019 0x140e32660
void BSTArray<EquippedItem,BSTArrayHeapAllocator>::ConstructItems<const EquippedItem&>(
    unsigned aiStartIndex, unsigned aiCount, const EquippedItem& aP0)
{
    EquippedItem* next = static_cast<EquippedItem*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) EquippedItem(aP0);
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ConstructItems_EquippedItem

// @f4 0x140e326e0  bscore/bstarrayalg.h:197
namespace ns_Find_EquippedItem_SearchEquippedItemsFunctor_BGSEquipSlot {
extern "C" bool BGSEquipSlot_CheckForSlotConflict(void* a, void* b);

struct Cls {
    void* unk00;
    uint8_t unk08[8];
    uint32_t count;
};

extern "C" uint32_t Find_EquippedItem(Cls* arArray, void** arValue, uint32_t aiStartIndex)
{
    uint32_t count = arArray->count;
    uint32_t idx = 0xFFFFFFFF;
    uint32_t i = aiStartIndex;
    if (i < count) {
        uint64_t offset = static_cast<uint64_t>(i) * 0x28;
        do {
            if (idx != 0xFFFFFFFF) {
                break;
            }
            void* table = arArray->unk00;
            void* k = *arValue;
            void* item = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(table) + offset + 0x10);
            if (BGSEquipSlot_CheckForSlotConflict(item, k)) {
                idx = i;
            }
            ++i;
            offset += 0x28;
        } while (i < count);
    }
    return idx;
}
}   // namespace ns_Find_EquippedItem_SearchEquippedItemsFunctor_BGSEquipSlot

// @f4 0x140e32760  bscore/bstarrayalg.h:197
namespace ns_Find_EquippedItem_SearchEquippedItemsFunctor_uint {
class TESBoundObject;
class TBO_InstanceData;
class BGSEquipSlot;
class EquippedItemData;
struct BGSObjectInstance {
    TESBoundObject* object;
    TBO_InstanceData* instanceData;
};
class EquippedItem {
public:
    BGSObjectInstance Item;
    const BGSEquipSlot* pEquipSlot;
    unsigned EquipIndex;
    EquippedItemData* spData;
};
extern bool BGSEquipSlot_CheckForSlotConflict(const BGSEquipSlot*, const BGSEquipSlot*);
namespace {
struct SearchEquippedItemsFunctor {
    bool operator()(const EquippedItem& item, const EquippedItem& value) const {
        return item.Item.object == value.Item.object &&
            (!value.pEquipSlot || BGSEquipSlot_CheckForSlotConflict(item.pEquipSlot, value.pEquipSlot));
    }
};
}
template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned i) const { return static_cast<const T*>(this->data)[i]; }
};

template<class T, class F, class Allocator, class V>
// src: PC_PDB_2019 0x140e32760
unsigned Find(const BSTArray<T, Allocator>& arArray, const V& arValue, unsigned aiStartIndex, const F& arFunctor) {
    unsigned found = ~0u;
    unsigned size = arArray.size;
    for (unsigned i = aiStartIndex; i < size && found == ~0u; ++i) {
        if (arFunctor(arArray[i], arValue))
            found = i;
    }
    return found;
}

template unsigned Find<EquippedItem, SearchEquippedItemsFunctor, BSTArrayHeapAllocator, EquippedItem>(
    const BSTArray<EquippedItem, BSTArrayHeapAllocator>&, const EquippedItem&, unsigned, const SearchEquippedItemsFunctor&);
}   // namespace ns_Find_EquippedItem_SearchEquippedItemsFunctor_uint

// @f4 0x140e327f0  bscore/bstarrayalg.h:197
// src: REASONED returns the first index with a matching key, or UINT32_MAX when absent.
uint32_t FindDwordKeyAt18Stride28FromIndex(const BSTArrayHeapAllocator* entries, const uint32_t* key, uint32_t start) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(entries + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = start; i < base->size && result == UINT32_MAX; ++i) {
        const uint32_t* data = static_cast<const uint32_t*>(entries->data);
        if (data[static_cast<size_t>(i) * 10 + 6] == *key) {
            result = i;
        }
    }
    return result;
}

// @f4 0x140e32840  bscore/bstarrayalg.inl:262
namespace ns_FindFirstGreaterEqualSorted_EquippedItem {
class BGSEquipSlot;
class EquippedItemData;
struct BGSEquipIndex { unsigned int iIndex; };
class EquippedItem
{
public:
    bool operator>(const EquippedItem& arOther) const { return EquipIndex.iIndex > arOther.EquipIndex.iIndex; }
    BGSObjectInstance Item;
    const BGSEquipSlot* pEquipSlot;
    BGSEquipIndex EquipIndex;
    EquippedItemData* spData;
};
template <class T>
struct ArrayQuickSortFunctor
{
    int operator()(const T& a, const T& b) const
    {
        if (a > b)
            return 1;
        if (b > a)
            return -1;
        return 0;
    }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(Allocator::data)[auiIndex]; }
};

template <class T, class F, class Allocator, class K>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const K& arKey, const F& arFunctor);

// src: PC_PDB_2019 0x140e32840
template <>
unsigned int FindFirstGreaterEqualSorted<EquippedItem, ArrayQuickSortFunctor<EquippedItem>, BSTArrayHeapAllocator, EquippedItem>(const BSTArray<EquippedItem, BSTArrayHeapAllocator>& arArray, const EquippedItem& arKey, const ArrayQuickSortFunctor<EquippedItem>& arFunctor)
{

    int iFound = -1;
    int iLow = 0;
    if (arArray.size)
    {
        int iHigh = arArray.size - 1;
        while (iLow <= iHigh)
        {
            if (iFound != -1)
                return iFound;
            int iMid = iLow + ((iHigh - iLow) >> 1);
            int iResult = arFunctor(arKey, arArray[iMid]);
            if (iResult < 0)
                iHigh = iMid - 1;
            else if (iResult > 0)
                iLow = iMid + 1;
            else
            {
                iFound = iMid;
            }
        }
    }
    if (iFound != -1)
        return iFound;
    return iLow;
}
}   // namespace ns_FindFirstGreaterEqualSorted_EquippedItem

// @f4 0x140e328d0  bscore/bstarrayalg.inl:210
namespace ns_FindFirstGreaterEqualSorted_EquippedItem_ArrayQuickSortFunctor_bool {
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t QSize() const { return size; }
    bool QEmpty() const { return size == 0; }
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->data)[auiIndex]; }
};

// The search itself; the caller has already cleared the exact-match flag.
template <class T, class Functor, class Allocator, class Value>
__forceinline unsigned int FindFirstGreaterEqualSortedImpl(const BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor,
                                                           bool& arbFoundExact)
{
    int iFound = -1;
    int iLow = 0;
    if (arArray.QEmpty()) {
        return iLow;
    }
    int iHigh = arArray.QSize() - 1;
    while (iLow <= iHigh && iFound == -1) {
        const int iMid = iLow + ((iHigh - iLow) >> 1);
        if (!arFunctor(arArray[iMid], arValue)) {
            if (arFunctor(arValue, arArray[iMid])) {
                iHigh = iMid - 1;
            } else {
                iFound = iMid;
                arbFoundExact = true;
            }
        } else {
            iLow = iMid + 1;
        }
    }
    if (iFound != -1) {
        return iFound;
    }
    return iLow;
}

// Finds the place of a value in a sorted array: the index of an equal item when there is one, otherwise the index
// of the first greater item.
// src: PC_PDB_2019 0x140e328d0
template <class T, class Functor, class Allocator, class Value>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor, bool& arbFoundExact)
{
    arbFoundExact = false;
    return FindFirstGreaterEqualSortedImpl(arArray, arValue, arFunctor, arbFoundExact);
}

class TESBoundObject;
class BGSInstanceData;
class BGSEquipIndex { public: unsigned index; };
class EquippedItem {
public:
    BGSObjectInstance Item;
    const BGSEquipSlot* pEquipSlot;
    BGSEquipIndex EquipIndex;
    NiPointer<EquippedItemData> spData;
    bool operator>(const EquippedItem& other) const { return EquipIndex.index > other.EquipIndex.index; }
};
typedef EquippedItem SearchKey;
typedef ArrayQuickSortFunctor<SearchKey> CompareKeys;
template unsigned int FindFirstGreaterEqualSorted<SearchKey, CompareKeys, BSTArrayHeapAllocator, SearchKey>(
    const BSTArray<SearchKey, BSTArrayHeapAllocator>&, const SearchKey&, const CompareKeys&, bool&);
}   // namespace ns_FindFirstGreaterEqualSorted_EquippedItem_ArrayQuickSortFunctor_bool

// @f4 0x140e32970  bscore/BSTArray.h:700
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_0eda5ac6 {
struct Node {
    char pad[0x1a];
    uint8_t type;
};

struct Entry {
    Node* node;   // 0x00
    char pad[0x10];
    uint32_t id;            // 0x18
    uint32_t pad2;
    void* target;           // 0x20
};

struct EntryArray {
    Entry* data;
    uint64_t cap;
    uint32_t size;

    Entry* begin() { return size == 0 ? 0 : data; }
    Entry* end() { return size == 0 ? 0 : data + size; }
};

struct Request {
    uint32_t kind;
    uint32_t id;
};

void EquippedWeaponData_ReleaseSounds(void* target, uint32_t flags);
void AIProcess_NotifyInventoryEvent(void* context, Request* req);

int BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_0eda5ac6(EntryArray* self, void** functor)
{
    Entry* it = self->begin();
    Entry* last = self->end();
    for (; it != last; ++it) {
        void* ctx = *functor;
        if (it->node->type == 0x2b) {
            EquippedWeaponData_ReleaseSounds(it->target, 0);
            Request req;
            req.kind = 0;
            req.id = it->id;
            AIProcess_NotifyInventoryEvent(ctx, &req);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_0eda5ac6

// @f4 0x140e32a10  bscore/BSTArray.h:712
namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_3296a5ad {
// Each element is tested against two values carried by the caller's context.
int BGSEquipSlot_ForEachBaseSlot_lambda_53d7a0a1_lambda_0abed277(void* element, void* first, void* second);

// Returns the failing test result, or 1 when every entry passed.
int BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_3296a5ad(PointerList* list, MatchContext* functor) {
    int result = 1;
    for (void* element : *list) {
        result = BGSEquipSlot_ForEachBaseSlot_lambda_53d7a0a1_lambda_0abed277(element, functor->first, functor->second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_3296a5ad

// @f4 0x140e32a90  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_643ddb6f {
// BSTArray_ForEach_lambda_643ddb6f: visits every ref-counted entry of an array with a visitor,
// stopping at the first result other than 1 (continue).

struct RefCounted
{
	void* vtable;
	uint32_t refCount;
};

template <class T>
class NiPointer
{
public:
	NiPointer(T* a_object) : object(a_object)
	{
		if (object)
			_InterlockedIncrement((long*)&object->refCount);
	}

	NiPointer(const NiPointer& a_rhs) : object(a_rhs.object)
	{
		if (object)
			_InterlockedIncrement((long*)&object->refCount);
	}

	~NiPointer()
	{
		if (object && _InterlockedDecrement((long*)&object->refCount) == 0)
			object = 0;
	}

	T* object;
};

struct EntryArray
{
	struct iterator
	{
		iterator(RefCounted** a_ptr) : ptr(a_ptr) {}
		bool operator!=(const iterator& a_rhs) const { return ptr != a_rhs.ptr; }
		iterator& operator++() { ++ptr; return *this; }
		RefCounted* operator*() const { return *ptr; }

		RefCounted** ptr;
	};

	iterator begin() { return iterator(size == 0 ? 0 : (RefCounted**)allocator.data); }
	iterator end() { return iterator(size == 0 ? 0 : (RefCounted**)allocator.data + size); }

	BSTArrayHeapAllocator allocator;
	uint32_t size;
};

uint32_t AIProcess_lambda_643ddb6f_operator_call(void* visitor, NiPointer<RefCounted> entry);

uint32_t BSTArray_ForEach_lambda_643ddb6f(EntryArray* entries, void* functor)
{
	uint32_t result = 1;
	for (EntryArray::iterator it = entries->begin(), last = entries->end(); it != last; ++it) {
		result = [&it, functor]() { return AIProcess_lambda_643ddb6f_operator_call(functor, NiPointer<RefCounted>(*it)); }();
		if (result != 1)
			break;
	}
	return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_643ddb6f

// @f4 0x140e32b30  shared/extradata/ExtraDataObjects.h:3379
namespace ns_ExtraInteraction_ForEach_lambda_643ddb6f {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

extern BSSpinLock ExtraInteraction_Lock;  // the lock these calls share

// src: reasoned name. The object whose part at +0x18 is worked on under the lock.
struct ExtraInteraction {
    char unk00[0x18];
    char part[8];  // 18
    void ForEach(void* argument);
};

void BSTArray_ForEach_lambda_643ddb6f(void* part, void* argument) throw();  // the work done under the lock

// src: reasoned name (one instance of a template). Runs 0x1409c7060 on the part at +0x18 with the argument while
// holding the shared lock.
void ExtraInteraction::ForEach(void* arFunctor)
{
    BSAutoSpinLock locker(&ExtraInteraction_Lock);
    BSTArray_ForEach_lambda_643ddb6f(part, arFunctor);
}
}   // namespace ns_ExtraInteraction_ForEach_lambda_643ddb6f

// @f4 0x140e32ba0  bscore/BSTArray.h:688
namespace ns_BSTArray_ForEach_AIProcessPriv {
// A 16-byte element; its fields are not used by this function.
struct Entry {
    uint64_t field_00;
    uint64_t field_08;
};

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry* begin() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data); }
    Entry* end() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data) + base.size; }
};

uint32_t AIProcessPriv_AddIfHelper_operator_call(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t BSTArray_ForEach_AIProcessPriv(EntryArray* entries, void* functor)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = AIProcessPriv_AddIfHelper_operator_call(functor, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_AIProcessPriv

// @f4 0x140e32c10  shared/misc/BGSInventoryList.h:147
namespace ns_BGSInventoryList_ForEach_AIProcessPriv_AddIfHelper {
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct BGSInventoryList {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_AIProcessPriv_AddIfHelper(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach_AIProcessPriv(void* items, void* argument) throw();

// Run BSTArray_ForEach_AIProcessPriv on the items under the read lock.
void BGSInventoryList::BGSInventoryList_ForEach_AIProcessPriv_AddIfHelper(void* arFunctor)
{
    ReadLockGuard guard(&lock);
    BSTArray_ForEach_AIProcessPriv(items, arFunctor);
}
}   // namespace ns_BGSInventoryList_ForEach_AIProcessPriv_AddIfHelper

// @f4 0x140e32c60  bscore/BSTArray.h:688
namespace ns_BSTArray_ForEach_BuildMultiTargetObjectListFunctor {
// A 16-byte element; its fields are not used by this function.
struct Entry {
    uint64_t field_00;
    uint64_t field_08;
};

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry* begin() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data); }
    Entry* end() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data) + base.size; }
};

uint32_t BuildMultiTargetObjectListFunctor_operator_call(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t BSTArray_ForEach_BuildMultiTargetObjectListFunctor(EntryArray* entries, void* functor)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = BuildMultiTargetObjectListFunctor_operator_call(functor, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_BuildMultiTargetObjectListFunctor

// @f4 0x140e32cd0  shared/misc/BGSInventoryList.h:147
namespace ns_BGSInventoryList_ForEach_BuildMultiTargetObjectListFunctor {
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct BGSInventoryList {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_BuildMultiTargetObjectListFunctor(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach_BuildMultiTargetObjectListFunctor(void* items, void* argument) throw();

// Run BSTArray_ForEach_BuildMultiTargetObjectListFunctor on the items under the read lock.
void BGSInventoryList::BGSInventoryList_ForEach_BuildMultiTargetObjectListFunctor(void* arFunctor)
{
    ReadLockGuard guard(&lock);
    BSTArray_ForEach_BuildMultiTargetObjectListFunctor(items, arFunctor);
}
}   // namespace ns_BGSInventoryList_ForEach_BuildMultiTargetObjectListFunctor

// @f4 0x140e32d20  bscore/BSTArray.h:688
namespace ns_BSTArray_ForEach_EvaluateInventoryFunctor {
struct Form;

struct ItemStack
{
    Form* form;
    uint64_t state;
};

struct StackArray : BSTArrayHeapAllocator, BSTArrayBase
{
    ItemStack* begin() { if (size == 0) return 0; return static_cast<ItemStack*>(data); }
    ItemStack* end() { if (size == 0) return 0; return static_cast<ItemStack*>(data) + size; }
    int BSTArray_ForEach_EvaluateInventoryFunctor(struct EvaluateInventoryFunctor* visitor);
};

struct EvaluateGenericLocation_Results
{
    char pad00[8];
    uint32_t ePackageObjectType;                // 0x08
};

struct EvaluateInventoryFunctor
{
    EvaluateGenericLocation_Results* rResults;
    bool bShouldAdd;                     // 0x08
};

bool BGSInventoryItem_IsEquipped_uint(const ItemStack* stack, unsigned index);
bool TESPackage_FormMatchesPackageObjectType(Form* a, uint32_t b);

int StackArray::BSTArray_ForEach_EvaluateInventoryFunctor(EvaluateInventoryFunctor* functor)
{
    ItemStack* it = begin();
    ItemStack* last = end();
    int result = 1;
    for (; it != last; ++it)
    {
        if (!BGSInventoryItem_IsEquipped_uint(it, 0) && functor->rResults->ePackageObjectType)
            TESPackage_FormMatchesPackageObjectType(it->form, functor->rResults->ePackageObjectType);
        result = functor->bShouldAdd == 0;
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_EvaluateInventoryFunctor

// @f4 0x140e32dc0  shared/misc/BGSInventoryList.h:147
namespace ns_BGSInventoryList_ForEach_EvaluateInventoryFunctor {
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct BGSInventoryList {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_EvaluateInventoryFunctor(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach_EvaluateInventoryFunctor(void* items, void* argument) throw();

// Run BSTArray_ForEach_EvaluateInventoryFunctor on the items under the read lock.
void BGSInventoryList::BGSInventoryList_ForEach_EvaluateInventoryFunctor(void* arFunctor)
{
    ReadLockGuard guard(&lock);
    BSTArray_ForEach_EvaluateInventoryFunctor(items, arFunctor);
}
}   // namespace ns_BGSInventoryList_ForEach_EvaluateInventoryFunctor

// @f4 0x140e32e10  shared/tesforms/character/BGSEquipSlot.h:126
namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_53d7a0a1_lambda_0abed277 {
struct BGSEquipSlot;
struct Key;

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    BGSEquipSlot** begin() const { return base.size == 0 ? 0 : static_cast<BGSEquipSlot**>(allocator.data); }
    BGSEquipSlot** end() const { return base.size == 0 ? 0 : static_cast<BGSEquipSlot**>(allocator.data) + base.size; }
};

struct BGSEquipSlot {
    void* field_00[4];
    ItemArray ParentSlotA;
    uint32_t uiFlags;
    uint32_t field_3c;
    Key* pConditionActorValue;

    bool IsNotFlagged() const { return ((~(uiFlags >> 1)) & 1) != 0; }
};

// Checks each child recursively until one returns something other than 1.
uint32_t BGSEquipSlot_ForEachBaseSlot_lambda_53d7a0a1_lambda_0abed277(BGSEquipSlot* list, void* arCheckSlotFunctor, Key** arFunctor)
{
    if (list->ParentSlotA.base.size != 0) {
        if (list->IsNotFlagged()) {
            uint32_t result = 1;
            for (BGSEquipSlot* item : list->ParentSlotA) {
                result = BGSEquipSlot_ForEachBaseSlot_lambda_53d7a0a1_lambda_0abed277(item, arCheckSlotFunctor, arFunctor);
                if (result != 1)
                    break;
            }
            return result;
        }
        return BSContainer::Continue;
    }
    return list->pConditionActorValue != *reinterpret_cast<Key**>(*arFunctor);
}
}   // namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_53d7a0a1_lambda_0abed277

// @f4 0x140e32ee0  shared/formcomponents/TESContainer.h:183
namespace ns_TESContainer_ForEachContainerObject_lambda_207bcdb4 {
extern bool BGSInventoryItem_IsEquipped_uint(const void* item, uint32_t stackIndex);
extern bool TESPackage_FormMatchesPackageObjectType(void* form, uint32_t packageObjectType);


struct Stack
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t spNextStack;
    uint64_t spExtra;
    uint32_t uiCount;
};

class TESBoundObject;
struct BGSInventoryItem
{
    void* pObject;
    Stack* spStackData;
};

struct PackageTarget
{
    uint64_t unk00;
    uint32_t uiObjectType;
};

struct EvaluateInventoryFunctor
{
    PackageTarget* rResults;
    bool bShouldAdd;
};

struct ContainerVisitor
{
    BGSInventoryItem* pItem;
    EvaluateInventoryFunctor* pState;

    uint32_t operator()(ContainerObject* pObject) const
    {
        uint32_t result = 1;
        if (pObject)
        {
            BGSInventoryItem* item = pItem;
            uint32_t count = pObject->uiCount;
            item->pObject = pObject->pObject;
            Stack* stack = item->spStackData;
            if (stack)
            {
                if (count < 1)
                    count = 1;
                stack->uiCount = count;
            }

            BGSInventoryItem* checkItem = pItem;
            EvaluateInventoryFunctor* state = pState;
            if (!BGSInventoryItem_IsEquipped_uint(checkItem, 0))
            {
                uint32_t objectType = state->rResults->uiObjectType;
                if (objectType != 0)
                {
                    TESPackage_FormMatchesPackageObjectType(checkItem->pObject, objectType);
                }
            }
            result = state->bShouldAdd == false ? 1 : 0;
        }
        return result;
    }
};

struct TESContainer
{
    void* pVtable;
    ContainerObject** pContainerObjectsA;
    uint32_t uiNumContainerObjects;

    uint32_t ForEachContainerObject(const ContainerVisitor& arFunc);
};

// src: PC_PDB_2019 0x140e32ee0
uint32_t TESContainer::ForEachContainerObject(const ContainerVisitor& arFunc)
{
    uint32_t result = 1;
    for (uint32_t i = 0; i < uiNumContainerObjects; ++i)
    {
        result = arFunc(pContainerObjectsA[i]);
        if (result != 1)
            i = uiNumContainerObjects;
    }
    return result;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_207bcdb4

// @f4 0x140e32fb0  shared/formcomponents/TESContainer.h:183
namespace ns_TESContainer_ForEachContainerObject_lambda_d139ecb7 {
struct Stack {
    uint8_t field_00[0x20];
    uint32_t uiCount;
};

class TESBoundObject;
struct BGSInventoryItem {
    TESBoundObject* pObject;
    Stack* spStackData;
};

struct ContainerObject {
    uint32_t i_count;
    uint32_t field_04;
    TESBoundObject* pObj;
};

struct TESContainer {
    uint64_t field_00;
    ContainerObject** pContainerObjectsA;
    uint32_t uiNumContainerObjects;
};

struct Holder {
    BGSInventoryItem* target;
    void* owner;
};

uint32_t BuildMultiTargetObjectListFunctor_operator_call(void* owner, BGSInventoryItem* target);

// Applies one record to the holder's target; a missing record succeeds.
inline uint32_t ApplyRecord(ContainerObject* record, Holder* holder)
{
    uint32_t result = 1;
    if (record) {
        BGSInventoryItem* target = holder->target;
        uint32_t count = record->i_count;
        target->pObject = record->pObj;
        if (target->spStackData)
            target->spStackData->uiCount = count < 1 ? 1 : count;
        result = BuildMultiTargetObjectListFunctor_operator_call(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t TESContainer_ForEachContainerObject_lambda_d139ecb7(TESContainer* list, Holder* arFunc)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->uiNumContainerObjects; ++index) {
        result = ApplyRecord(list->pContainerObjectsA[index], arFunc);
        if (result != 1)
            index = list->uiNumContainerObjects;
    }
    return result;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_d139ecb7

// @f4 0x140e33040  shared/formcomponents/TESContainer.h:183
namespace ns_TESContainer_ForEachContainerObject_lambda_f9601594 {
struct Stack {
    uint8_t field_00[0x20];
    uint32_t uiCount;
};

class TESBoundObject;
struct BGSInventoryItem {
    TESBoundObject* pObject;
    Stack* spStackData;
};

struct ContainerObject {
    uint32_t i_count;
    uint32_t field_04;
    TESBoundObject* pObj;
};

struct TESContainer {
    uint64_t field_00;
    ContainerObject** pContainerObjectsA;
    uint32_t uiNumContainerObjects;
};

struct Holder {
    BGSInventoryItem* target;
    void* owner;
};

uint32_t AIProcessPriv_AddIfHelper_operator_call(void* owner, BGSInventoryItem* target);

// Applies one record to the holder's target; a missing record succeeds.
inline uint32_t ApplyRecord(ContainerObject* record, Holder* holder)
{
    uint32_t result = 1;
    if (record) {
        BGSInventoryItem* target = holder->target;
        uint32_t count = record->i_count;
        target->pObject = record->pObj;
        if (target->spStackData)
            target->spStackData->uiCount = count < 1 ? 1 : count;
        result = AIProcessPriv_AddIfHelper_operator_call(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t TESContainer_ForEachContainerObject_lambda_f9601594(TESContainer* list, Holder* arFunc)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->uiNumContainerObjects; ++index) {
        result = ApplyRecord(list->pContainerObjectsA[index], arFunc);
        if (result != 1)
            index = list->uiNumContainerObjects;
    }
    return result;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_f9601594

// @f4 0x140e332f0  bscore/bstarrayalg.inl:99
namespace ns_QuickSort_TESPackage {
uint32_t ArrayPartitionRecursive_TESPackage(SortList* list, void* context, uint32_t low, uint32_t high);
void ArrayQuickSortRecursive_TESPackage(SortList* list, void* context, uint32_t low, uint32_t high);

// Sorts a counted list by partitioning once and then sorting each side.
void QuickSort_TESPackage(SortList* arArray, void* arFunctor)
{
    uint32_t count = arArray->count;
    if (count > 1)
    {
        uint32_t last = count - 1;
        if (last != 0)
        {
            uint32_t pivot = ArrayPartitionRecursive_TESPackage(arArray, arFunctor, 0, last);
            if (pivot != 0)
                ArrayQuickSortRecursive_TESPackage(arArray, arFunctor, 0, pivot - 1);
            if (pivot < arArray->count - 1)
                ArrayQuickSortRecursive_TESPackage(arArray, arFunctor, pivot + 1, last);
        }
    }
}
}   // namespace ns_QuickSort_TESPackage

// @f4 0x140e33370  bscore/bstarrayalg.inl:336
namespace ns_SortedInsert_EquippedItem {
class SortedArray;
struct ArrayEntry;

extern int32_t FindFirstGreaterEqualSorted_EquippedItem(const SortedArray* entries, const ArrayEntry& entry);
extern void BSTArray_EquippedItem_BSTArrayHeapAllocator_Insert(SortedArray* entries, uint32_t index, const ArrayEntry& entry);

int32_t SortedInsert_EquippedItem(SortedArray* arArray, const ArrayEntry& arValue)
{
    const int32_t index = FindFirstGreaterEqualSorted_EquippedItem(arArray, arValue);
    if (index != -1)
        BSTArray_EquippedItem_BSTArrayHeapAllocator_Insert(arArray, index, arValue);
    return index;
}
}   // namespace ns_SortedInsert_EquippedItem

// @f4 0x140e333b0  bscore/bstarrayalg.inl:346
namespace ns_SortedInsert_EquippedItem_BSTArrayHeapAllocator {
class TESBoundObject;
class TBO_InstanceData;
class BGSEquipSlot;
class EquippedItemData;
struct BGSObjectInstance {
    TESBoundObject* object;
    TBO_InstanceData* instanceData;
};
class EquippedItem {
    BGSObjectInstance Item;
    const BGSEquipSlot* pEquipSlot;
    unsigned EquipIndex;
    EquippedItemData* spData;
public:
    bool operator>(const EquippedItem& rhs) const { return EquipIndex > rhs.EquipIndex; }
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](unsigned i) { return static_cast<T*>(this->data)[i]; }
    void BSTArray_EquippedItem_BSTArrayHeapAllocator_Insert(unsigned index, const T& value);
};

template<class T, class Allocator>
// src: PC_PDB_2019 0x140e333b0
unsigned SortedInsert(BSTArray<T, Allocator>& arArray, const T& arValue)
{
    unsigned index = ~0u;
    int low = 0;
    if (arArray.size == 0) {
        index = 0;
    } else {
        int high = static_cast<int>(arArray.size) - 1;
        while (low <= high && index == ~0u) {
            int middle = low + ((high - low) >> 1);
            const T& element = arArray[static_cast<unsigned>(middle)];
            if (!(arValue > element)) {
                if (element > arValue)
                    high = middle - 1;
                else
                    index = middle;
            } else {
                low = middle + 1;
            }
        }
        if (index == ~0u)
            index = low;
    }
    if (index != ~0u)
        arArray.BSTArray_EquippedItem_BSTArrayHeapAllocator_Insert(index, arValue);
    return index;
}

template unsigned SortedInsert(BSTArray<EquippedItem, BSTArrayHeapAllocator>&, const EquippedItem&);
}   // namespace ns_SortedInsert_EquippedItem_BSTArrayHeapAllocator

// @f4 0x140e33450  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_ObjectstoAcquire_ctor {
void BSTArrayBase_ctor(void* child);

InitializedOwner* BSScrapArray_ObjectstoAcquire_ctor(InitializedOwner* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    BSTArrayBase_ctor(&self->childStorage);
    return self;
}
}   // namespace ns_BSScrapArray_ObjectstoAcquire_ctor

// @f4 0x140e334b0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ObjectstoAcquire_BSScrapArrayAllocator_ctor {
// Zeroes the three plain fields and constructs the embedded array.
// src: reasoned name (list constructor)

struct PointerListB {
    void* unk00;                      // 0x00
    BSTArrayHeapAllocator allocator;  // 0x08 data, 0x10 capacity
    BSTArrayBase base;                // 0x18 size
};

void* BSTArrayBase_ctor(BSTArrayBase* base);

PointerListB* BSTArray_ObjectstoAcquire_BSScrapArrayAllocator_ctor(PointerListB* self)
{
    self->unk00 = 0;
    self->allocator.data = 0;
    self->allocator.capacity = 0;
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ObjectstoAcquire_BSScrapArrayAllocator_ctor

// @f4 0x140e335a0  game/ai/AIProcess.h:289
namespace ns_EquippedItem_ctor_BGSObjectInstance {
// The base copy.  src: traced callee
extern "C" void BGSObjectInstance_ctor(void* self, const void* src);

// The reference-counted object.  src: reasoned name
struct EquippedItemData {
    void* m_pVTable;          // +0x00
    volatile long m_lCount;   // +0x08
};

// The holder.  src: reasoned name
class TESForm;
class TBO_InstanceData;
class BGSEquipSlot;
struct EquippedItem {
    TESForm* Item_pObject;         // +0x00
    TBO_InstanceData* Item_spInstanceData;         // +0x08
    void* pEquipSlot;        // +0x10
    uint32_t EquipIndex;     // +0x18
    uint8_t m_pad1c[4];
    EquippedItemData* spData;  // +0x20
};

// Copies the base and stores the arguments.  src: reasoned name
EquippedItem* EquippedItem_ctor_BGSObjectInstance(EquippedItem* self, const void* arObject, void* apEquipSlot, volatile uint32_t aEquipIndex, EquippedItemData* apData)
{
    BGSObjectInstance_ctor(self, arObject);
    self->pEquipSlot = apEquipSlot;
    self->EquipIndex = aEquipIndex;
    self->spData = apData;

    if (apData)
        _InterlockedIncrement(&apData->m_lCount);

    return self;
}
}   // namespace ns_EquippedItem_ctor_BGSObjectInstance

// @f4 0x140e335f0  game/ai/aiprocesspriv.h:95
namespace ns_EvaluateForAcquire_Results_ctor {
struct EvaluateForAcquire_Results;

struct EvaluateForAcquire_Results
{
	unsigned __int64 pActor;
	unsigned __int64 pProcess;
	unsigned int eFormType;
	char pad14[0x4];
	unsigned __int64 pObjecttoAcquire;
	unsigned __int64 pFactionToAcquire;
	unsigned __int64 resultsA_pScrapHeap;
	unsigned __int64 resultsA_pBuffer;
	unsigned int resultsA_uiAllocSize;
	char pad3c[0x4];
	Member40_Object k40;
};

void BSTArrayBase_ctor(void*);

EvaluateForAcquire_Results* EvaluateForAcquire_Results_ctor(EvaluateForAcquire_Results* apThis)
{
	apThis->pActor = 0;
	apThis->pProcess = 0;
	apThis->eFormType = POTYPE_NONE;
	apThis->pObjecttoAcquire = 0;
	apThis->pFactionToAcquire = 0;
	apThis->resultsA_pScrapHeap = 0;
	apThis->resultsA_pBuffer = 0;
	apThis->resultsA_uiAllocSize = 0;
	BSTArrayBase_ctor(&apThis->k40);
	return apThis;
}
}   // namespace ns_EvaluateForAcquire_Results_ctor

// @f4 0x140e33630  game/ai/AIProcess.cpp:751
namespace ns_EvaluateGenericLocation_Results_ctor {
struct EvaluateGenericLocation_Results;

struct EvaluateGenericLocation_Results
{
	unsigned __int64 pActor;
	unsigned int ePackageObjectType;
	char pad0c[0x4];
	unsigned __int64 resultsA_pScrapHeap;
	unsigned __int64 resultsA_pBuffer;
	unsigned int resultsA_uiAllocSize;
	char pad24[0x4];
	Member28_Object k28;
	unsigned __int64 pObjectForLocation;
	unsigned __int64 pObjecttoAcquire;
};

void BSTArrayBase_ctor(void*);

EvaluateGenericLocation_Results* EvaluateGenericLocation_Results_ctor(EvaluateGenericLocation_Results* apThis)
{
	apThis->pActor = 0;
	apThis->ePackageObjectType = POTYPE_NONE;
	apThis->resultsA_pScrapHeap = 0;
	apThis->resultsA_pBuffer = 0;
	apThis->resultsA_uiAllocSize = 0;
	BSTArrayBase_ctor(&apThis->k28);
	apThis->pObjectForLocation = 0;
	apThis->pObjecttoAcquire = 0;
	return apThis;
}
}   // namespace ns_EvaluateGenericLocation_Results_ctor

// @f4 0x140e33700
namespace ns_BSScrapArray_ObjectstoAcquire_dtor {
void BSTArray_ObjectstoAcquire_BSScrapArrayAllocator_Clear(void*, unsigned char);
void BSTArrayBase_dtor(void*);

void BSScrapArray_ObjectstoAcquire_dtor(void* apArg1)
{
    BSTArray_ObjectstoAcquire_BSScrapArrayAllocator_Clear(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x18));
}
}   // namespace ns_BSScrapArray_ObjectstoAcquire_dtor

// @f4 0x140e33720  bscore/BSSimpleList.inl:40
namespace ns_BSSimpleList_ObjectstoAcquire_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Releases every node of a singly linked list, recursively releasing each node's own list.
void BSSimpleList_ObjectstoAcquire_dtor(ListNode* list)
{
    while (list->next) {
        ListNode* next = list->next->next;
        list->next->next = 0;
        ListNode* node = list->next;
        if (node) {
            BSSimpleList_ObjectstoAcquire_dtor(node);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, 0);
        }
        list->next = next;
    }
    list->field_0 = 0;
}
}   // namespace ns_BSSimpleList_ObjectstoAcquire_dtor

// @f4 0x140e337c0  bscore/BSTArray.inl:155
namespace ns_BSTArray_ObjectstoAcquire_BSScrapArrayAllocator_dtor {
void BSTArray_ObjectstoAcquire_BSScrapArrayAllocator_Clear(void*, unsigned char);
void BSTArrayBase_dtor(void*);

void BSTArray_ObjectstoAcquire_BSScrapArrayAllocator_dtor(void* apArg1)
{
    BSTArray_ObjectstoAcquire_BSScrapArrayAllocator_Clear(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x18));
}
}   // namespace ns_BSTArray_ObjectstoAcquire_BSScrapArrayAllocator_dtor

// @f4 0x140e33800
extern "C" {
    void BSTArray_ObjectstoAcquire_BSScrapArrayAllocator_Clear(void* self, uint8_t param);
    void BSTArrayBase_dtor(void* self);
}

void EvaluateForAcquire_Results_dtor(void* self) {
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    uint8_t* rbx = p + 0x28;
    BSTArray_ObjectstoAcquire_BSScrapArrayAllocator_Clear(rbx, 1);
    BSTArrayBase_dtor(rbx + 0x18);
}

// @f4 0x140e33830
namespace ns_EvaluateGenericLocation_Results_dtor {
// src: RTTI (BSTArrayAllocatorFunctor<BSScrapArrayAllocator>): the allocator of scrap-heap arrays.
class ScrapHeap;
class BSScrapArrayAllocator {
public:
    ScrapHeap* heap;         // 00
    void* data;         // 08
    uint32_t capacity;  // 10
};

// src: reasoned name. A scrap-heap array, seen as its allocator and base parts.
struct ScrapArrayParts {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18
};

// src: reasoned name. An object with a scrap-heap array at +0x10.
struct EvaluateGenericLocation_Results {
    char unk00[0x10];
    ScrapArrayParts resultsA;  // 10
};

void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator* allocator);  // frees the scrap block
void BSTArrayBase_dtor(BSTArrayBase* base);                // BSTArrayBase's destructor

// src: reasoned name (the array member's destructor, written out). Frees the block, empties the array and destroys
// the base part.
void EvaluateGenericLocation_Results_dtor(EvaluateGenericLocation_Results* owner)
{
    ScrapArrayParts* array = &owner->resultsA;
    if (array->allocator.data) {
        BSScrapArrayAllocator_Deallocate(&array->allocator);
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
}
}   // namespace ns_EvaluateGenericLocation_Results_dtor

// @f4 0x140e33860  game/ai/aiprocesspriv.h:88
namespace ns_ObjectstoAcquire_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

void ExtraDataList_dtor(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void ObjectstoAcquire_dtor(char* self)
{
    char* value1 = *reinterpret_cast<char**>((self + 0x18));
    if (value1 != 0) {
        long interlockedDecrement = _InterlockedDecrement(reinterpret_cast<long*>(value1));
        if (interlockedDecrement == 0) {
            ExtraDataList_dtor(value1);
            int value4 = MemoryManager_Instance_uiinitFence;
            if (value4 != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(value1, false);
        }
        return;
    }
}
}   // namespace ns_ObjectstoAcquire_dtor

// @f4 0x140e338c0  gamebryo/corelibs/nimain/nismartpointer.h:155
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
RefCell42a* NiPointer_EquippedItemData_operator_assign_AIProcess(RefCell42a* self, RefCounted42a* next)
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

// @f4 0x140e33960  game/ai/AIProcess.cpp:1888
#pragma push_macro("LocalMemoryManager")
namespace ns_AIProcessPriv_AddIfHelper_operator_call {
// addr: 0x140e33960
// src: AIProcessPriv_AddIfHelper_operator_call PC_PDB_2019 0x140e33960, add matching inventory item to acquire results

struct ExtraDataList
{
    volatile long refCount;
};

struct Stack
{
    char pad[0x18];
    ExtraDataList* pRecord;
};

class TESBoundObject;
struct BGSInventoryItem
{
    TESBoundObject* pObject;
    Stack* spStackData;
};

struct ObjectstoAcquire
{
    uint32_t hRef;       // +0x00
    char pad0[4];
    TESBoundObject* pObject;         // +0x08
    uint32_t iamount;        // +0x10
    uint32_t iWantValue;     // +0x14
    ExtraDataList* spExtra;// +0x18
    uint32_t eType;      // +0x20
    uint8_t bSteal;
    uint8_t bKill;
};

struct Results
{
    char pad0[0x10];
    uint32_t objectType;   // +0x10
    char pad1[4];
    void* pForm;           // +0x18
    char pad2[8];
    char objectsToAcquire[8]; // +0x28
};

struct Helper
{
    Results* pResults;
    uint32_t hRef;
};

#define LocalMemoryManager MemoryManager
class LocalMemoryManager
{
    friend uint32_t AIProcessPriv_AddIfHelper_operator_call(Helper*, BGSInventoryItem*);
public:
    void Deallocate(void* p, bool b);
protected:
    static void UpdateInitState(char* buffer, unsigned int* fence);
};

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

extern "C" bool TESPackage_FormMatchesPackageObjectType(void* pForm, uint32_t type);
extern "C" uint32_t BGSInventoryItem_SumStackCounts(BGSInventoryItem* item);
extern "C" uint32_t BSTArray_ObjectstoAcquire_BSScrapArrayAllocator_Add(void* arr, ObjectstoAcquire* e);
extern "C" void ExtraDataList_dtor(ExtraDataList* r);

uint32_t AIProcessPriv_AddIfHelper_operator_call(Helper* self, BGSInventoryItem* arItem)
{
    Results* r = self->pResults;
    if (!(r->objectType && TESPackage_FormMatchesPackageObjectType(arItem->pObject, r->objectType)) &&
        !(self->pResults->pForm && self->pResults->pForm == arItem->pObject) &&
        (self->pResults->objectType || self->pResults->pForm))
        return BSContainer::Continue;

    ObjectstoAcquire objectToAcquire;
    objectToAcquire.spExtra = 0;
    objectToAcquire.pObject = arItem->pObject;
    objectToAcquire.bSteal = 0;
    objectToAcquire.bKill = 0;
    objectToAcquire.iWantValue = 0x7fffffff;
    objectToAcquire.eType = ACQUIRE_TYPE_NOOWNED_CONTAINER;
    objectToAcquire.hRef = self->hRef;
    objectToAcquire.iamount = BGSInventoryItem_SumStackCounts(arItem);
    if (ExtraDataList* p = arItem->spStackData->pRecord)
    {
        _InterlockedIncrement(&p->refCount);
        objectToAcquire.spExtra = p;
    }
    BSTArray_ObjectstoAcquire_BSScrapArrayAllocator_Add(self->pResults->objectsToAcquire, &objectToAcquire);
    if (ExtraDataList* q = objectToAcquire.spExtra)
    {
        if (_InterlockedDecrement(&q->refCount) == 0)
        {
            ExtraDataList* q2 = objectToAcquire.spExtra;
            ExtraDataList_dtor(q2);
            if (MemoryManager_Instance_uiinitFence != 2)
                LocalMemoryManager::UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            ((LocalMemoryManager*)MemoryManager_Instance_cbuffer)->Deallocate(q2, false);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_AIProcessPriv_AddIfHelper_operator_call
#pragma pop_macro("LocalMemoryManager")

// @f4 0x140e33cd0  game/ai/AIProcess.cpp:767
namespace ns_EvaluateInventoryFunctor_operator_call {
extern "C" bool BGSInventoryItem_IsEquipped_uint(void* self, uint32_t value);
extern "C" void TESPackage_FormMatchesPackageObjectType(void* self, uint32_t value);

struct EvaluateInventoryFunctor_operator_call_Struct {
    uint64_t* unk00;
    uint8_t unk08;
};

extern "C" bool EvaluateInventoryFunctor_operator_call(EvaluateInventoryFunctor_operator_call_Struct* self, void* arItem)
{
    if (!BGSInventoryItem_IsEquipped_uint(arItem, 0)) {
        uint64_t* p = self->unk00;
        uint32_t value = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(p) + 8);
        if (value != 0) {
            TESPackage_FormMatchesPackageObjectType(*reinterpret_cast<void**>(arItem), value);
        }
    }
    return self->unk08 == 0;
}
}   // namespace ns_EvaluateInventoryFunctor_operator_call

// @f4 0x140e33d20  game/ai/AIProcess.cpp:2471
namespace ns_SearchEquippedItemsFunctor_operator_call {
// An entry with an id and an optional text.  src: reasoned name
struct Entry {
    void* id;     // +0x00
    char pad08[8];
    void* text;   // +0x10
};

// Compares two texts.  src: reasoned name
extern "C" bool BGSEquipSlot_CheckForSlotConflict(void* left, void* right);

// Reports whether two entries identify the same thing.  src: reasoned name
bool SearchEquippedItemsFunctor_operator_call(void* unused, Entry* arItem, Entry* arCheckItem)
{
    return arItem->id == arCheckItem->id &&
           (arCheckItem->text == NULL || BGSEquipSlot_CheckForSlotConflict(arItem->text, arCheckItem->text) != 0);
}
}   // namespace ns_SearchEquippedItemsFunctor_operator_call

// @f4 0x140e33d70
namespace ns_BSSimpleList_ObjectstoAcquire_scalar_deleting_dtor {
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

struct ReleasedObject;

void BSSimpleList_ObjectstoAcquire_RemoveAll(ReleasedObject* object, uint64_t first, uint64_t second);

// Object whose teardown is one release call.
struct ReleasedObject
{
    ReleasedObject* BSSimpleList_ObjectstoAcquire_scalar_deleting_dtor(uint32_t flags);
};

// Deleting destructor: releases the object's contents, then frees it when asked to.
ReleasedObject* ReleasedObject::BSSimpleList_ObjectstoAcquire_scalar_deleting_dtor(uint32_t flags)
{
    BSSimpleList_ObjectstoAcquire_RemoveAll(this, 0, 0);
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace ns_BSSimpleList_ObjectstoAcquire_scalar_deleting_dtor

// @f4 0x140e33dd0
namespace ns_BGSVisitProceduresInitActorAnimPose_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AVIVisitProcedures@@)
class IVisitProcedures {
public:
    virtual ~IVisitProcedures() {}
};

// src: RTTI (.?AVBGSVisitProceduresInitActorAnimPose@@)
class BGSVisitProceduresInitActorAnimPose : public IVisitProcedures {
public:
    virtual ~BGSVisitProceduresInitActorAnimPose() {}

    void* ScalarDeletingDestructor(unsigned int flags);
};

// src: RTTI (slot 0 of BGSVisitProceduresInitActorAnimPose's vtable: its scalar deleting destructor, written out). Runs the destructor chain,
// which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* BGSVisitProceduresInitActorAnimPose::ScalarDeletingDestructor(unsigned int flags)
{
    this->BGSVisitProceduresInitActorAnimPose::~BGSVisitProceduresInitActorAnimPose();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_BGSVisitProceduresInitActorAnimPose_scalar_deleting_dtor

// @f4 0x140e33e20
namespace ns_BGSVisitProceduresProcess_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AVIVisitProcedures@@)
class IVisitProcedures {
public:
    virtual ~IVisitProcedures() {}
};

// src: RTTI (.?AVBGSVisitProceduresProcess@@)
class BGSVisitProceduresProcess : public IVisitProcedures {
public:
    virtual ~BGSVisitProceduresProcess() {}

    void* ScalarDeletingDestructor(unsigned int flags);
};

// src: RTTI (slot 0 of BGSVisitProceduresProcess's vtable: its scalar deleting destructor, written out). Runs the destructor chain,
// which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* BGSVisitProceduresProcess::ScalarDeletingDestructor(unsigned int flags)
{
    this->BGSVisitProceduresProcess::~BGSVisitProceduresProcess();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_BGSVisitProceduresProcess_scalar_deleting_dtor

// @f4 0x140e33e70
namespace ns_ObjectstoAcquire_scalar_deleting_dtor {
// src: reasoned name (a ref-counted handle releaser: drops the owned block,
// optionally reports this object to the heap tracker as well).

extern "C" long _InterlockedDecrement(volatile long *Addend);

extern int32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];

void ExtraDataList_dtor(void *block);
void MemoryManager_UpdateInitState(void *heap, int32_t *state);
void MemoryManager_Deallocate(void *heap, void *block, bool aligned);

// The heap-tracked block held by the owner; its first word is a ref count.
struct Block
{
    long refCount;  // 0x00
};

// Owner of one ref-counted block.  src: reasoned name (only +0x18 is used).
struct LocalOwner
{
    void* unk00;    // 0x00
    void* unk08;    // 0x08
    void* unk10;    // 0x10
    Block* block;  // 0x18
};

LocalOwner* ReleaseOwner(LocalOwner* self, uint32_t flags)
{
    Block* block = self->block;
    if (block) {
        if (_InterlockedDecrement(&block->refCount) == 0) {
            ExtraDataList_dtor(block);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
        }
    }
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_ObjectstoAcquire_scalar_deleting_dtor

// @f4 0x140e33f10  bscore/BSTArray.inl:584
namespace ns_BSTArray_ObjectstoAcquire_BSScrapArrayAllocator_Add {
struct ExtraDataList {
    long uiRefCount;
};

struct SharedPointer {
    SharedPointer(const SharedPointer& other) : object(other.object) {
        if (other.object)
            _InterlockedIncrement(&other.object->uiRefCount);
    }

    ExtraDataList* object;
};

class TESBoundObject;
struct ObjectstoAcquire {
    uint32_t hRef;
    TESBoundObject* pObject;
    uint32_t iamount;
    uint32_t iWantValue;
    SharedPointer spExtra;
    uint32_t eType;
    uint8_t bSteal;
    uint8_t bKill;
};

struct ScrapEntryArray : BSScrapArrayAllocator {
    BSTArrayBase base;
};

// Appends a copy of the entry and returns its index, or -1 when the array cannot grow.
uint32_t BSTArray_ObjectstoAcquire_BSScrapArrayAllocator_Add(ScrapEntryArray* self, const ObjectstoAcquire* aValue) {
    uint32_t currentCapacity = self->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(self);
    uint32_t index = self->base.AddUninitialized(functor, currentCapacity, sizeof(ObjectstoAcquire));
    if (index != 0xFFFFFFFF)
        new (&static_cast<ObjectstoAcquire*>(self->data)[index]) ObjectstoAcquire(*aValue);
    return index;
}
}   // namespace ns_BSTArray_ObjectstoAcquire_BSScrapArrayAllocator_Add

// @f4 0x140e33fc0  bscore/BSSimpleList.inl:93
namespace ns_BSSimpleList_ObjectstoAcquire_AddHead {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void* MemoryManager_Allocate(void* heap, size_t size, int alignment, bool zeroed);
void MemoryManager_UpdateInitState(void* heap, int* guard);

// Pushes the current value of the head onto the chain when the head holds one, then stores the new value.
void BSSimpleList_ObjectstoAcquire_AddHead(ValueChainNode* head, void** item, ValueChainNode* (*apAllocateFn)(void* value, void* apArg),
                   void* apArg)
{
    void* value = *item;
    if (value == 0) {
        return;
    }
    if (head->value == 0) {
        head->value = value;
        return;
    }
    ValueChainNode* node;
    if (apAllocateFn != 0) {
        node = apAllocateFn(head->value, apArg);
    } else {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(ValueChainNode), 0, false);
        node = memory ? new (memory) ValueChainNode(head->value) : 0;
    }
    node->next = head->next;
    head->next = node;
    head->value = *item;
}
}   // namespace ns_BSSimpleList_ObjectstoAcquire_AddHead

// @f4 0x140e34070  bscore/BSTArray.inl:731
namespace ns_BSTArray_ObjectstoAcquire_BSScrapArrayAllocator_AddUninitialized {
struct ObjectstoAcquire;  // ObjectstoAcquire
class ScrapHeap;

// BSTArray<ObjectstoAcquire, BSScrapArrayAllocator>
struct ObjectstoAcquireArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t ObjectstoAcquireArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 40  /* sizeof(ObjectstoAcquire) */);
}
}   // namespace ns_BSTArray_ObjectstoAcquire_BSScrapArrayAllocator_AddUninitialized

// @f4 0x140e340b0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_ObjectstoAcquire_BSScrapArrayAllocator_Clear {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, uint32_t* apFence) throw();

struct ExtraDataList
{
    volatile long refCount;

    static void operator delete(void* p) throw()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Instance_cbuffer.Deallocate(p, false);
    }
};
void ClearEmbeddedList(ExtraDataList* p) throw();

struct ObjectstoAcquire
{
    char pad00[0x18];
    ExtraDataList* pList;
    char pad20[8];
};

template <class T, class A> class BSTArray;

template <>
class BSTArray<ObjectstoAcquire, BSScrapArrayAllocator> : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    void Clear(bool abFreeMemory);
};

// src: PC_PDB_2019 0x140e340b0
void BSTArray<ObjectstoAcquire, BSScrapArrayAllocator>::Clear(bool abFreeMemory)
{
    ObjectstoAcquire* items = (ObjectstoAcquire*)data;
    if (items)
    {
        uint32_t n = size;
        if (n)
        {
            uint64_t remaining = n;
            ObjectstoAcquire* it = items;
            do
            {
                ExtraDataList* p = it->pList;
                if (p && _InterlockedDecrement(&p->refCount) == 0)
                {
                    ClearEmbeddedList(p);
                    delete p;
                }
                ++it;
            } while (--remaining != 0);
        }
        if (abFreeMemory)
            Deallocate();
        size = 0;
    }
}
}   // namespace ns_BSTArray_ObjectstoAcquire_BSScrapArrayAllocator_Clear

// @f4 0x140e34170  bscore/BSTArray.inl:1188
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_Clear {
struct Object;
struct Object2;
struct Object3;
struct NiRefObject;
struct TBO_InstanceData;

struct Object
{
    Object2* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

struct Object3
{
    TBO_InstanceData* m0; // +0x0
    uint8_t pad8[0x10];
    NiRefObject* m18; // +0x18
};

struct NiRefObject
{
    virtual void vf0();
    virtual void DeleteThis();
    int m_uiRefCount; // +0x8
};

struct TBO_InstanceData
{
    virtual void vf0(int);
    int uiRefCount; // +0x8
};


void BSTArrayHeapAllocator_Deallocate(Object*);

void BSTArray_EquippedItem_BSTArrayHeapAllocator_Clear(Object* apArg1, unsigned char abFreeMemory)
{
    Object3* value8 = (Object3*)apArg1->m0;
    if (apArg1->m0 != 0)
    {
        Object3* value7 = (Object3*)apArg1->m0;
        if (apArg1->m10 != 0)
        {
            void* value = &apArg1->m0->m8;
            int value2 = apArg1->m10;
            Object3* cur = (Object3*)value;
            unsigned __int64 cur2 = (unsigned int)value2;
            do
            {
                if (cur->m18 != 0)
                {
                    NiRefObject* value5 = cur->m18;
                    long count0 = _InterlockedDecrement((long*)&cur->m18->m_uiRefCount);
                    if (count0 == 0)
                    {
                        value5->DeleteThis();
                    }
                }
                if (cur->m0 != 0)
                {
                    TBO_InstanceData* value6 = cur->m0;
                    if (_InterlockedDecrement((long*)&cur->m0->uiRefCount) == 0)
                    {
                        value6->vf0(1);
                    }
                }
                cur = (Object3*)((uint8_t*)cur + 0x28);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value7 = cur;
        }
        if (abFreeMemory != 0)
        {
            BSTArrayHeapAllocator_Deallocate(apArg1);
        }
        apArg1->m10 = 0;
        value8 = value7;
    }
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_Clear

// @f4 0x140e34200  bscore/BSTArray.inl:1452
namespace ns_BSTArray_ObjectstoAcquire_BSScrapArrayAllocator_DestructItems {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager*, int*);
extern void MemoryManager_Deallocate(MemoryManager*, void*, bool);

struct ExtraDataList {
    long uiRefCount;
};
extern void ExtraDataList_dtor(ExtraDataList*);

struct ObjectstoAcquire {
    unsigned handle;
    unsigned char state[20];
    ExtraDataList* records;
    unsigned char acquisitionState[8];

    ~ObjectstoAcquire() {
        ExtraDataList* old = records;
        if (old && !_InterlockedDecrement(&old->uiRefCount)) {
            ExtraDataList_dtor(old);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, old, false);
        }
    }
};

class ScrapHeap;
class BSScrapArrayAllocator {
protected:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    unsigned uiAllocSize;
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

template<>
// src: PC_PDB_2019 0x140e34200
void BSTArray<ObjectstoAcquire, BSScrapArrayAllocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount)
{
    ObjectstoAcquire* items = static_cast<ObjectstoAcquire*>(pBuffer) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i)
        items[i].~ObjectstoAcquire();
}
}   // namespace ns_BSTArray_ObjectstoAcquire_BSScrapArrayAllocator_DestructItems

// @f4 0x140e34290  bscore/BSTArray.inl:1452
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_DestructItems {
class NiRefObject {
public:
    virtual ~NiRefObject() throw();
    virtual void DeleteThis() throw();
    long refCount;
};

class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData() throw();
    long refCount;
};

class EquippedItemData : public NiRefObject {};
class TESForm;
class BGSEquipSlot;

class BGSObjectInstance {
public:
    TESForm* object;
    TBO_InstanceData* instanceData;

    ~BGSObjectInstance() throw() {
        TBO_InstanceData* old = instanceData;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
};

class EquippedItem {
public:
    BGSObjectInstance item;
    const BGSEquipSlot* equipSlot;
    unsigned equipIndex;
    EquippedItemData* data;

    ~EquippedItem() throw() {
        EquippedItemData* old = data;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            old->DeleteThis();
    }
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

template<>
// src: PC_PDB_2019 0x140e34290
void BSTArray<EquippedItem, BSTArrayHeapAllocator>::DestructItems(
    unsigned aiStartIndex, unsigned aiCount) {
    EquippedItem* item = static_cast<EquippedItem*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++item)
        item->~EquippedItem();
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_DestructItems

// @f4 0x140e34400  bscore/BSTArray.inl:745
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_Insert {
struct EquippedItemData {
    void* unk00;
    long m_uiRefCount;
};

class TESForm;
class TBO_InstanceData;
struct EquippedItem {
    TESForm* Item_pObject;
    TBO_InstanceData* Item_spInstanceData;
    uint64_t pEquipSlot;
    uint32_t EquipIndex;
    uint32_t unk1c;
    EquippedItemData* spData;
};

struct Object {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern "C" bool BSTArrayBase_InsertUninitialized(BSTArrayBase* arrayBase, BSTArrayBase::IAllocatorFunctor& functor,
                              void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

extern "C" void BGSObjectInstance_ctor(EquippedItem* destination, EquippedItem* source);

bool BSTArray_EquippedItem_BSTArrayHeapAllocator_Insert(Object* array, uint32_t aiIndex, EquippedItem* aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    bool result = BSTArrayBase_InsertUninitialized(&array->base, functor, array->allocator.data,
                                array->allocator.capacity, aiIndex, sizeof(EquippedItem));
    if (result) {
        EquippedItem* element = (EquippedItem*)array->allocator.data + aiIndex;
        if (element != 0) {
            BGSObjectInstance_ctor(element, aValue);
            element->pEquipSlot = aValue->pEquipSlot;
            element->EquipIndex = aValue->EquipIndex;
            element->spData = aValue->spData;
            EquippedItemData* retained = aValue->spData;
            if (retained)
                _InterlockedIncrement(&retained->m_uiRefCount);
            element->spData = retained;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_Insert

// @f4 0x140e344c0  bscore/BSTArray.inl:1024
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_InsertUninitialized {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_EquippedItem_BSTArrayHeapAllocator_InsertUninitialized(uint32_t count);
};

void BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Changes the array to the count, growing through the allocator.
void Array::BSTArray_EquippedItem_BSTArrayHeapAllocator_InsertUninitialized(uint32_t aiIndex)
{
    uint32_t oldCapacity = capacity;
    void* oldData = data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_InsertUninitialized(this, functor, oldData, oldCapacity, aiIndex, 40);
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_InsertUninitialized

// @f4 0x140e34540  bscore/BSTArray.inl:1478
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_MoveItems {
struct EquippedItem;  // EquippedItem

// BSTArray<EquippedItem, BSTArrayHeapAllocator>
struct EquippedItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void EquippedItemArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 40  /* sizeof(EquippedItem) */);
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_MoveItems

// @f4 0x140e34610  bscore/BSSimpleList.inl:125
namespace ns_BSSimpleList_ObjectstoAcquire_Remove {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);

// Singly linked list whose first node is stored inline in the list.
struct ListNode
{
    void* item;
    ListNode* next;
};

typedef void (*NodeDeleter)(ListNode* node, void* context);

void BSSimpleList_ObjectstoAcquire_RemoveAll(ListNode* node, int flags);

// Removes the first node holding *item; the removed node goes to deleter, or is freed when there is none.
void BSSimpleList_ObjectstoAcquire_Remove(ListNode* list, void* const* item, NodeDeleter apDeallocateFn, void* apArg)
{
    void* value = *item;
    if (!value)
        return;
    ListNode* second = list->next;
    if (!second && !list->item)
        return;
    ListNode* prev = list;
    ListNode* node = list;
    do {
        if (node->item == value)
            break;
        prev = node;
        node = node->next;
    } while (node);
    if (!node)
        return;
    if (node == list) {
        if (second) {
            list->next = second->next;
            list->item = second->item;
            second->next = 0;
            if (apDeallocateFn)
                apDeallocateFn(second, apArg);
            else
            {
                BSSimpleList_ObjectstoAcquire_RemoveAll(second, 0);
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, second, false);
            }
        } else {
            list->item = 0;
        }
    } else {
        prev->next = node->next;
        node->next = 0;
        if (apDeallocateFn)
            apDeallocateFn(node, apArg);
        else
        {
            BSSimpleList_ObjectstoAcquire_RemoveAll(node, 0);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, false);
        }
    }
}
}   // namespace ns_BSSimpleList_ObjectstoAcquire_Remove

// @f4 0x140e34740  bscore/BSTArray.inl:1040
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_Remove {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

struct TBO_InstanceData
{
    virtual void* DeleteThis(uint32_t flags);
    volatile long refCount;
};

struct NiRefObject
{
    virtual void Unknown00();
    virtual void Destroy();
    volatile long refCount;
};

struct Entry
{
    void* pad00;
    TBO_InstanceData* object;     // 0x08
    char pad10[0x10];
    NiRefObject* counted;     // 0x20
};

struct Slot
{
    TBO_InstanceData* object;
    char pad08[0x10];
    NiRefObject* counted;
    char pad20[8];
};

class EntryArray
{
public:
    Entry* data;      // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0c;
    BSTArrayBase base;          // 0x10

    void BSTArray_EquippedItem_BSTArrayHeapAllocator_DestructItems(uint32_t index, uint32_t count);
    void BSTArray_EquippedItem_BSTArrayHeapAllocator_Remove(uint32_t index, uint32_t count);
};

void EntryArray::BSTArray_EquippedItem_BSTArrayHeapAllocator_Remove(uint32_t aiIndex, uint32_t aiHowMany)
{
    if (aiHowMany == base.size)
    {
        if (data)
        {
            if (base.size)
            {
                Slot* it = reinterpret_cast<Slot*>(reinterpret_cast<char*>(data) + 8);
                uint64_t i = base.size;
                do
                {
                    NiRefObject* counted = it->counted;
                    if (counted && AtomicDecrement(&counted->refCount) == 0)
                        counted->Destroy();
                    TBO_InstanceData* object = it->object;
                    if (object && AtomicDecrement(&object->refCount) == 0)
                        object->DeleteThis(1);
                    ++it;
                    --i;
                } while (i != 0);
            }
            base.size = 0;
        }
        return;
    }
    BSTArray_EquippedItem_BSTArrayHeapAllocator_DestructItems(aiIndex, aiHowMany);
    base.MoveItems(data, aiIndex, aiIndex + aiHowMany, base.size - aiIndex - aiHowMany, sizeof(Entry));
    base.size -= aiHowMany;
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_Remove

// @f4 0x140e34810  bscore/BSSimpleList.inl:19
namespace ns_BSSimpleList_ObjectstoAcquire_RemoveAll {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void BSSimpleList_ObjectstoAcquire_RemoveAll(void** self, void (*apDeallocateFn)(void*, void*), void* apArg) {
    if (self[1] != nullptr) {
        void* next;
        do {
            void** node = static_cast<void**>(self[1]);
            next = node[1];
            node[1] = nullptr;
            if (apDeallocateFn != nullptr) {
                apDeallocateFn(self[1], apArg);
            } else {
                void* p = self[1];
                if (p != nullptr) {
                    BSSimpleList_ObjectstoAcquire_RemoveAll(static_cast<void**>(p), nullptr, nullptr);
                    HeapFree(p);
                }
            }
            self[1] = next;
        } while (next != nullptr);
    }
    self[0] = nullptr;
}
}   // namespace ns_BSSimpleList_ObjectstoAcquire_RemoveAll

// @f4 0x142aa7cd0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_AIProcess {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_AIProcess();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_AIProcess() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_AIProcess);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_AIProcess

// @f4 0x142aa7d00  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_AIProcess()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142aa7d10  bscore/bstsingleton.h:138
extern float Scaleform_Render_Matrix3x4_float_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Scaleform_Render_Matrix3x4_float_Identity[row][col] = 0.0f;
    Scaleform_Render_Matrix3x4_float_Identity[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[2][2] = 1.0f;
}

// @f4 0x142aa7d60  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_AIProcess {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_AIProcess();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_AIProcess()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_AIProcess);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_AIProcess

// @f4 0x142aa7d70  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_AIProcess {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_AIProcess();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_AIProcess()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_AIProcess);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_AIProcess

// @f4 0x142aa7d80  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_AIProcess {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_AIProcess();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_AIProcess()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_AIProcess);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_AIProcess

// @f4 0x142aa7d90  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_AIProcess {
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_AIProcess();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_AIProcess()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_AIProcess);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_AIProcess

// @f4 0x142aa7da0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_AIProcess {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_AIProcess();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_AIProcess()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_AIProcess);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_AIProcess

// @f4 0x142aa7db0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_AIProcess {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_AIProcess();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_AIProcess()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_AIProcess);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_AIProcess

// @f4 0x142aa7dc0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_AIProcess {
extern float DEG_1_AIProcess;
extern float real_41700000;
extern float DEG_15_AIProcess;

void init_DEG_15_AIProcess()
{
	DEG_15_AIProcess = real_41700000 * DEG_1_AIProcess;
}
}   // namespace ns_init_DEG_15_AIProcess

// @f4 0x142aa7de0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_AIProcess {
extern float DEG_TO_RAD_AIProcess;
extern float DEG_1_AIProcess;

void init_DEG_1_AIProcess()
{
    DEG_1_AIProcess = DEG_TO_RAD_AIProcess;
}
}   // namespace ns_init_DEG_1_AIProcess

// @f4 0x142aa7e00  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_AIProcess[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_AIProcess()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_AIProcess, 0);
}

// @f4 0x142aa7e10  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_AIProcess {
extern float fHk2BSScaleSC_AIProcess;
extern float fBS2HkScaleSC_AIProcess;

float init_bhkConvert_fBS2HkScaleSC_AIProcess()
{
    fBS2HkScaleSC_AIProcess = 1.0f / fHk2BSScaleSC_AIProcess;
    return 1.0f / fHk2BSScaleSC_AIProcess;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_AIProcess

// @f4 0x142aa7e30  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_AIProcess {
extern float DEG_15_AIProcess;
extern float fMaxAngleToConsiderForwardC_AIProcess;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_AIProcess()
{
    fMaxAngleToConsiderForwardC_AIProcess = DEG_15_AIProcess;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_AIProcess

// @f4 0x142aa7e50  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_AIProcess {
extern float DEG_15_AIProcess;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_AIProcess;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_AIProcess()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_AIProcess = DEG_15_AIProcess;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_AIProcess

// @f4 0x142aa7e70  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_AIProcess {
extern float DEG_1_AIProcess;
extern float fSmallAngleS_AIProcess;

void init_Movement_Constants_fSmallAngleS_AIProcess()
{
    fSmallAngleS_AIProcess = DEG_1_AIProcess;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_AIProcess

// @f4 0x142aa7e90  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_AIProcess {
extern float DEG_1_AIProcess;
extern float fSmallAngleSpeedS_AIProcess;

void init_Movement_Constants_fSmallAngleSpeedS_AIProcess()
{
    fSmallAngleSpeedS_AIProcess = DEG_1_AIProcess;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_AIProcess

// @f4 0x142aa7eb0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_AIProcess {
extern float fBS2HkScaleSC_AIProcess;
extern float vBS2HkScaleSC_AIProcess;
extern float vBS2HkScaleSC_m128_f32_1_AIProcess;
extern float vBS2HkScaleSC_m128_f32_2_AIProcess;

void init_bhkConvert_vBS2HkScaleSC_AIProcess()
{
	vBS2HkScaleSC_AIProcess = fBS2HkScaleSC_AIProcess;
	vBS2HkScaleSC_m128_f32_1_AIProcess = fBS2HkScaleSC_AIProcess;
	vBS2HkScaleSC_m128_f32_2_AIProcess = fBS2HkScaleSC_AIProcess;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_AIProcess

// @f4 0x142aa7ee0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_AIProcess {
extern float fHk2BSScaleSC_AIProcess;
extern float vHk2BSScaleSC_AIProcess;
extern float vHk2BSScaleSC_m128_f32_1_AIProcess;
extern float vHk2BSScaleSC_m128_f32_2_AIProcess;

void init_bhkConvert_vHk2BSScaleSC_AIProcess()
{
	vHk2BSScaleSC_AIProcess = fHk2BSScaleSC_AIProcess;
	vHk2BSScaleSC_m128_f32_1_AIProcess = fHk2BSScaleSC_AIProcess;
	vHk2BSScaleSC_m128_f32_2_AIProcess = fHk2BSScaleSC_AIProcess;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_AIProcess

// @f4 0x142bdf3b0
extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}

// @f4 0x142bdf410
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_AIProcess {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_AIProcess()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_AIProcess

// @f4 0x142bdf420
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_AIProcess {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_AIProcess()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_AIProcess

// @f4 0x142bdf430
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_AIProcess {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_AIProcess()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_AIProcess

// @f4 0x142bdf440
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_AIProcess {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_AIProcess()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_AIProcess

// @f4 0x142bdf450
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_AIProcess {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_AIProcess()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_AIProcess

// @f4 0x142bdf460
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_AIProcess {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_AIProcess()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_AIProcess
