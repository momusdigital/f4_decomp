// Functions of shared/pathfinding/movement/MovementTweenerAnimationUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>
#include "shared/ManagedObject.h"
#include "TESObjectREFR.h"
#include "NiPoint3A.h"
#include "BSFixedString.h"

// @f4 0x140285a90  bsmain/BSModelDB.h:365
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* MovementTweenerAnimationUtils_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}

// @f4 0x140285ab0  bsmain/BSModelDB.h:365
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool MovementTweenerAnimationUtils_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::MovementTweenerAnimationUtils_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}

// @f4 0x140285af0  shared/pathfinding/movement/MovementTweenerAnimationUtils.cpp:143
namespace ns_MovementTweenerAnimationUtils_GetAnimationMovementData_IdleMovementData {
extern "C" float fTweenerAnimDurationOffsetS_uValue_str;

namespace AnimationSystemUtils
{
	struct UtilsClipData;
}
template <typename T>
struct BSScrapArray;


struct IdleMovementData
{
	NiPoint3A Translation;
	NiPoint3A Rotation;
	NiPoint3A StartVelocity;
	NiPoint3A EndVelocity;
	NiPoint3A StartRotSpeed;
	NiPoint3A EndRotSpeed;
	NiPoint3A AverageRotSpeed;
	NiPoint3A TranslationUntilAllowRotation;
	NiPoint3A VelocityAtAllowRotation;
	NiPoint3A RotSpeedAtAllowRotation;
	float fDuration;
	float fTweenStart;
	float fTweenEnd;
	float fRotationTweenStart;
	float fRotationTweenEnd;
	float SyncAnimTimes[4];
	bool bUsesAllowRotation;
};

extern "C" float TESObjectREFR_GetScale(TESObjectREFR const* object);
extern "C" bool AnimationSystemUtils_GetAnimationEndpoint(float scale, BSScrapArray<AnimationSystemUtils::UtilsClipData> const& clips,
	NiPoint3A* translation, NiPoint3A* rotation, float* endTime,
	NiPoint3A* startVelocity, NiPoint3A* endVelocity,
	NiPoint3A* startRotSpeed, NiPoint3A* endRotSpeed);
extern "C" bool GetAnimationAverageRotationSpeed(BSScrapArray<AnimationSystemUtils::UtilsClipData> const& clips,
	NiPoint3A* rotation, float endTime, NiPoint3A* averageRotSpeed);
extern "C" void GetSplitAnimationTweenerData(BSScrapArray<AnimationSystemUtils::UtilsClipData> const* clips,
	float endTime, float* tweenStart, float* tweenEnd, float* rotationTweenStart,
	float* rotationTweenEnd, float (*syncAnimTimes)[4], bool* usesAllowRotation,
	NiPoint3A* translationUntilAllowRotation, NiPoint3A* velocityAtAllowRotation,
	NiPoint3A* rotSpeedAtAllowRotation);

namespace MovementTweenerAnimationUtils
{

bool GetAnimationMovementData(TESObjectREFR const& arObjectToCheckC,
	BSScrapArray<AnimationSystemUtils::UtilsClipData> const& arClipDataC,
	IdleMovementData& arOutMovementData, bool abRequireTweenability) // src: PC_PDB_2019 0x140285af0
{
	float* endTime = &arOutMovementData.fDuration;

	bool ok = AnimationSystemUtils_GetAnimationEndpoint(TESObjectREFR_GetScale(&arObjectToCheckC), arClipDataC, &arOutMovementData.Translation, &arOutMovementData.Rotation,
		endTime, &arOutMovementData.StartVelocity, &arOutMovementData.EndVelocity,
		&arOutMovementData.StartRotSpeed, &arOutMovementData.EndRotSpeed)
		&& GetAnimationAverageRotationSpeed(arClipDataC, &arOutMovementData.Rotation, *endTime, &arOutMovementData.AverageRotSpeed)
		&& !(abRequireTweenability && fTweenerAnimDurationOffsetS_uValue_str >= *endTime);
	if (ok)
	{
		GetSplitAnimationTweenerData(&arClipDataC, *endTime, &arOutMovementData.fTweenStart, &arOutMovementData.fTweenEnd,
			&arOutMovementData.fRotationTweenStart, &arOutMovementData.fRotationTweenEnd,
			&arOutMovementData.SyncAnimTimes, &arOutMovementData.bUsesAllowRotation,
			&arOutMovementData.TranslationUntilAllowRotation, &arOutMovementData.VelocityAtAllowRotation,
			&arOutMovementData.RotSpeedAtAllowRotation);
	}
	return ok;
}

} // namespace MovementTweenerAnimationUtils
}   // namespace ns_MovementTweenerAnimationUtils_GetAnimationMovementData_IdleMovementData

// @f4 0x140285c30  shared/pathfinding/movement/MovementTweenerAnimationUtils.cpp:178
struct Arg4;

struct Memberd0_Arg4
{
	char data[0x8];
};

struct Arg4
{
	char pad00[0xd0];
	Memberd0_Arg4 kd0;
	unsigned int ud8;
};

void BSFixedString_operator_assign(void*, unsigned __int64);
void MovementTweenerAnimationUtils_GetAnimationMovementData_IdleMovementData(unsigned __int64, unsigned __int64, Arg4*, unsigned int);

void MovementTweenerAnimationUtils_GetAnimationMovementData_uint(unsigned __int64 auiArg0, unsigned int auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, Arg4* apArg4, unsigned char auiArg5)
{
	apArg4->ud8 = (unsigned int)auiArg1;
	BSFixedString_operator_assign(&apArg4->kd0, auiArg2);
	MovementTweenerAnimationUtils_GetAnimationMovementData_IdleMovementData(auiArg0, auiArg3, apArg4, (unsigned char)auiArg5);
}

// @f4 0x140286020  shared/pathfinding/movement/MovementTweenerAnimationUtils.cpp:93
namespace ns_GetSplitAnimationTweenerData {
struct UnkValueReader;
struct UnkScaledValue;

// The object whose embedded key names the scale value.
struct UnkScaleSource
{
    uint64_t unk00;                    // 00
    BSFixedString key;         // 08
};

extern BSFixedString FixedStrings_strTweenStartEvent;
extern BSFixedString FixedStrings_strTweenEndEvent;
extern BSFixedString FixedStrings_strTweenRotateStartEvent;
extern BSFixedString FixedStrings_strTweenRotateEndEvent;
extern BSFixedString FixedStrings_strSyncFootLeftEvent;
extern BSFixedString FixedStrings_strSyncFootRightEvent;
extern BSFixedString FixedStrings_strSecondSyncFootLeftEvent;
extern BSFixedString FixedStrings_strSecondSyncFootRightEvent;
extern const float fTweenerAnimDurationOffsetS_uValue_str;

bool AnimationSystemUtils_GetEventTimeFromClipData(UnkValueReader* reader, BSFixedString* key, void* value, int32_t flags);
UnkScaleSource* AnimationSystemUtils_QAllowRotationEvent();
void AnimationSystemUtils_GetTranslationFromClipData(UnkValueReader* reader, float scale, UnkScaledValue* value);
void AnimationSystemUtils_GetVelocityFromClipData(UnkValueReader* reader, float scale, UnkScaledValue* value);
void AnimationSystemUtils_GetRotSpeedFromClipData(UnkValueReader* reader, float scale, UnkScaledValue* value);

void GetSplitAnimationTweenerData(UnkValueReader* arClipDataC, float afDurationC, float* low, float* arfOutTweenEnd, float* arfOutTweenRotateStart, float* arfOutTweenRotateEnd,
                   float* arSyncAnimTimes, bool* arbUsesAllowRotation, UnkScaledValue* arTranslationUntilAllowRotation, UnkScaledValue* arVelocityAtAllowRotation,
                   UnkScaledValue* arRotSpeedAtAllowRotation)
{
    if (!AnimationSystemUtils_GetEventTimeFromClipData(arClipDataC, &FixedStrings_strTweenStartEvent, low, 0))
    {
        *low = 0.0f;
    }
    if (!AnimationSystemUtils_GetEventTimeFromClipData(arClipDataC, &FixedStrings_strTweenEndEvent, arfOutTweenEnd, 0))
    {
        float value = afDurationC - fTweenerAnimDurationOffsetS_uValue_str;
        *arfOutTweenEnd = value > 0.0f ? value : 0.0f;
    }
    if (!AnimationSystemUtils_GetEventTimeFromClipData(arClipDataC, &FixedStrings_strTweenRotateStartEvent, arfOutTweenRotateStart, 0))
    {
        *arfOutTweenRotateStart = *low;
    }
    if (!AnimationSystemUtils_GetEventTimeFromClipData(arClipDataC, &FixedStrings_strTweenRotateEndEvent, arfOutTweenRotateEnd, 0))
    {
        *arfOutTweenRotateEnd = *arfOutTweenEnd;
    }

    float scale = 0.0f;
    bool found = AnimationSystemUtils_GetEventTimeFromClipData(arClipDataC, &AnimationSystemUtils_QAllowRotationEvent()->key, &scale, 0);
    *arbUsesAllowRotation = found;
    if (found)
    {
        AnimationSystemUtils_GetTranslationFromClipData(arClipDataC, scale, arTranslationUntilAllowRotation);
        AnimationSystemUtils_GetVelocityFromClipData(arClipDataC, scale, arVelocityAtAllowRotation);
        AnimationSystemUtils_GetRotSpeedFromClipData(arClipDataC, scale, arRotSpeedAtAllowRotation);
    }

    if (!AnimationSystemUtils_GetEventTimeFromClipData(arClipDataC, &FixedStrings_strSyncFootLeftEvent, &arSyncAnimTimes[0], 0))
    {
        arSyncAnimTimes[0] = -3.402823466e+38f;
    }
    if (!AnimationSystemUtils_GetEventTimeFromClipData(arClipDataC, &FixedStrings_strSyncFootRightEvent, &arSyncAnimTimes[1], 0))
    {
        arSyncAnimTimes[1] = -3.402823466e+38f;
    }
    if (!AnimationSystemUtils_GetEventTimeFromClipData(arClipDataC, &FixedStrings_strSecondSyncFootLeftEvent, &arSyncAnimTimes[2], 0))
    {
        arSyncAnimTimes[2] = -3.402823466e+38f;
    }
    if (!AnimationSystemUtils_GetEventTimeFromClipData(arClipDataC, &FixedStrings_strSecondSyncFootRightEvent, &arSyncAnimTimes[3], 0))
    {
        arSyncAnimTimes[3] = -3.402823466e+38f;
    }

    if (*low >= *arfOutTweenEnd)
    {
        *low = 0.0f;
        float value = afDurationC - fTweenerAnimDurationOffsetS_uValue_str;
        *arfOutTweenEnd = value;
        if (!(value > 0.0f))
        {
            *arfOutTweenEnd = afDurationC;
        }
    }
}
}   // namespace ns_GetSplitAnimationTweenerData

// @f4 0x140286240  bsmain/BSQueuedResourceCollection.h:216
namespace ns_MovementTweenerAnimationUtils_lambda_1dd11a5b_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool MovementTweenerAnimationUtils_lambda_1dd11a5b_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_MovementTweenerAnimationUtils_lambda_1dd11a5b_operator_call

// @f4 0x1402862c0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_MovementTweenerAnimationUtils_lambda_667fdee4_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool MovementTweenerAnimationUtils_lambda_667fdee4_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_MovementTweenerAnimationUtils_lambda_667fdee4_operator_call

// @f4 0x140286350  bsmain/BSQueuedResourceCollection.h:251
namespace ns_MovementTweenerAnimationUtils_lambda_7706e9ac_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool MovementTweenerAnimationUtils_lambda_7706e9ac_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_MovementTweenerAnimationUtils_lambda_7706e9ac_operator_call

// @f4 0x1402863a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_MovementTweenerAnimationUtils_lambda_7706e9ac_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool MovementTweenerAnimationUtils_lambda_7706e9ac_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_MovementTweenerAnimationUtils_lambda_7706e9ac_helper_func_cdecl

// @f4 0x140286420  bsmain/BSQueuedResourceCollection.h:251
namespace ns_MovementTweenerAnimationUtils_lambda_7941a3f1_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool MovementTweenerAnimationUtils_lambda_7941a3f1_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_MovementTweenerAnimationUtils_lambda_7941a3f1_operator_call

// @f4 0x140286440  bsmain/BSQueuedResourceCollection.h:251
namespace ns_MovementTweenerAnimationUtils_lambda_7941a3f1_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool MovementTweenerAnimationUtils_lambda_7941a3f1_helper_func_cdecl(void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_MovementTweenerAnimationUtils_lambda_7941a3f1_helper_func_cdecl

// @f4 0x1429bf160  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MovementTweenerAnimationUtils {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MovementTweenerAnimationUtils;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MovementTweenerAnimationUtils(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MovementTweenerAnimationUtils);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MovementTweenerAnimationUtils

// @f4 0x1429bf170  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MovementTweenerAnimationUtils {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MovementTweenerAnimationUtils;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MovementTweenerAnimationUtils(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MovementTweenerAnimationUtils);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MovementTweenerAnimationUtils

// @f4 0x1429bf180  bscore/bscoremath.h:47
namespace ns_init_DEG_15_MovementTweenerAnimationUtils {
extern float DEG_1_MovementTweenerAnimationUtils;
extern float real_41700000;
extern float DEG_15_MovementTweenerAnimationUtils;

void init_DEG_15_MovementTweenerAnimationUtils()
{
	DEG_15_MovementTweenerAnimationUtils = real_41700000 * DEG_1_MovementTweenerAnimationUtils;
}
}   // namespace ns_init_DEG_15_MovementTweenerAnimationUtils

// @f4 0x1429bf1a0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_MovementTweenerAnimationUtils {
extern float DEG_TO_RAD_MovementTweenerAnimationUtils;
extern float DEG_1_MovementTweenerAnimationUtils;

void init_DEG_1_MovementTweenerAnimationUtils()
{
    DEG_1_MovementTweenerAnimationUtils = DEG_TO_RAD_MovementTweenerAnimationUtils;
}
}   // namespace ns_init_DEG_1_MovementTweenerAnimationUtils

// @f4 0x1429bf1c0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_MovementTweenerAnimationUtils[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_MovementTweenerAnimationUtils()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_MovementTweenerAnimationUtils, 0);
}

// @f4 0x1429bf1d0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementTweenerAnimationUtils {
extern float DEG_15_MovementTweenerAnimationUtils;
extern float fMaxAngleToConsiderForwardC_MovementTweenerAnimationUtils;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementTweenerAnimationUtils()
{
    fMaxAngleToConsiderForwardC_MovementTweenerAnimationUtils = DEG_15_MovementTweenerAnimationUtils;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementTweenerAnimationUtils

// @f4 0x1429bf1f0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_MovementTweenerAnimationUtils {
extern float DEG_1_MovementTweenerAnimationUtils;
extern float fSmallAngleS_MovementTweenerAnimationUtils;

void init_Movement_Constants_fSmallAngleS_MovementTweenerAnimationUtils()
{
    fSmallAngleS_MovementTweenerAnimationUtils = DEG_1_MovementTweenerAnimationUtils;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_MovementTweenerAnimationUtils

// @f4 0x1429bf210  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MovementTweenerAnimationUtils {
extern float DEG_1_MovementTweenerAnimationUtils;
extern float fSmallAngleSpeedS_MovementTweenerAnimationUtils;

void init_Movement_Constants_fSmallAngleSpeedS_MovementTweenerAnimationUtils()
{
    fSmallAngleSpeedS_MovementTweenerAnimationUtils = DEG_1_MovementTweenerAnimationUtils;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MovementTweenerAnimationUtils

// @f4 0x142b61b00
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MovementTweenerAnimationUtils {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MovementTweenerAnimationUtils()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MovementTweenerAnimationUtils

// @f4 0x142b61b10
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MovementTweenerAnimationUtils()
{
}
