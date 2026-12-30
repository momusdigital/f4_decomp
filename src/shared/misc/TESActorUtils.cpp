// Functions of shared/misc/TESActorUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <type_traits>
#include <stdint.h>
#include <intrin.h>
#include <stdlib.h>
#include "shared/BGSEquipIndex.h"
#include "shared/ManagedObject.h"
#include "BSFixedString.h"

// @f4 0x1401e6a80  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESActorUtils_lambda_3917b636_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESActorUtils_lambda_3917b636_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESActorUtils_lambda_3917b636_operator_call

// @f4 0x1401e6ad0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESActorUtils_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESActorUtils_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_TESActorUtils_lambda_4b841932_operator_call

// @f4 0x1401e6bd0  shared/misc/TESActorUtils.cpp:68
struct Object;

struct Object
{
	char pad00[0x1a];
	unsigned char u1a;
	char pad1b[0x19d];
	unsigned __int64 u1b8;
};

unsigned __int64 TESRace_GetBodyPartData(unsigned __int64);
unsigned __int64 ActorUtils_GetBodyPart3D_BGSBodyPartData(unsigned __int64, unsigned __int64, unsigned __int64, unsigned int);

unsigned __int64 ActorUtils_GetBodyPart3D_TESObject(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned char auiArg3)
{
	unsigned __int64 v2;
	v2 = 0;
	if (apThis->u1a == 0x2d)
	{
	unsigned __int64 u1b82 = apThis->u1b8;
	unsigned __int64 v1;
	v1 = 0;
	if (u1b82)
	{
	unsigned __int64 bodyPartData = TESRace_GetBodyPartData(u1b82);
	v1 = bodyPartData;
	}
	unsigned __int64 bGSBodyPartData = ActorUtils_GetBodyPart3D_BGSBodyPartData(v1, auiArg1, auiArg2, (unsigned char)((unsigned char)auiArg3));
	v2 = bGSBodyPartData;
	}
	return v2;
}

// @f4 0x1401e6c30  shared/misc/TESActorUtils.cpp:86
namespace ns_ActorUtils_GetWeaponBoneName {
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern uint8_t BSFixedString_QEmptyString_empty[];
extern const char str_empty;
extern void BSFixedString_ctor_char(void* str, const char* text);
extern void __cdecl atexit_BSFixedString_QEmptyString_empty();
extern int __cdecl atexit(void (*func)());
extern uint32_t BSFixedString_QLength(const void* str);
extern uint32_t BGSEquipIndex_DEFAULT;

class TESRace
{
public:
    char pad000[0x5d8];
    uint8_t* EquipSlotArray;
    char pad5e0[8];
    uint32_t EquipSlotArraySize;
};


namespace ActorUtils
{
    const BSFixedString& GetWeaponBoneName(const TESRace& arRace, BGSEquipIndex aEquipIndex);
}

extern const BSFixedString FixedStrings_strWeapon;
extern const BSFixedString FixedStrings_strWeaponLeft;

// src: PC_PDB_2019 0x1401e6c30
const BSFixedString& ActorUtils::GetWeaponBoneName(const TESRace& arRace, BGSEquipIndex aEquipIndex)
{
    uint8_t* name;
    if (aEquipIndex.uiIndex < arRace.EquipSlotArraySize)
    {
        name = arRace.EquipSlotArray;
        uint64_t offset = aEquipIndex.uiIndex;
        name += 8;
        offset <<= 4;
        name += offset;
    }
    else
    {
        uint32_t guard = BSFixedString_QEmptyString_local_static_guard;
        name = BSFixedString_QEmptyString_empty;
        if (!(guard & 1))
        {
            BSFixedString_QEmptyString_local_static_guard = guard | 1;
            BSFixedString_ctor_char(name, &str_empty);
            atexit(atexit_BSFixedString_QEmptyString_empty);
        }
    }
    if (BSFixedString_QLength(name))
        return *(const BSFixedString*)name;
    const BSFixedString* result;
    if (aEquipIndex.uiIndex == BGSEquipIndex_DEFAULT)
        result = &FixedStrings_strWeapon;
    else
        result = &FixedStrings_strWeaponLeft;
    return *result;
}
}   // namespace ns_ActorUtils_GetWeaponBoneName

// @f4 0x1401e6cd0  shared/misc/TESActorUtils.cpp:96
namespace ns_ActorUtils_IsImmobile {
// src: PC_PDB_2019 0x1401e6cd0 (declaration types; members are read and written at byte offsets)

class TESRace {
public:
    enum { kImmobile = 9 };

    uint8_t unk000[0x1a0];
    uint32_t flags;  // 1A0: DATA flags

    bool IsImmobile() const { return ((flags >> kImmobile) & 1) != 0; }
};

class TESBoundObject {
public:
    uint8_t unk000[0x1b8];
};

class TESNPC : public TESBoundObject {
public:
    TESRace* race;  // 1B8
};

class TESObjectREFR {
public:
    uint8_t unk000[0x1a];
    uint8_t formType;  // 1A
    uint8_t unk01b[0xe0 - 0x1b];
    TESBoundObject* objectReference;  // E0

    TESBoundObject* GetObjectReference() const { return objectReference; }

    // Checked downcast: the reference itself when its form type is T's, otherwise null.
    template <class T>
    const T* As() const
    {
        return formType == T::kFormType ? static_cast<const T*>(this) : 0;
    }
};

class Actor : public TESObjectREFR {
public:
    enum { kFormType = 0x41 };
};

namespace ActorUtils {
    bool IsImmobile(const TESObjectREFR& ref);
}

bool ActorUtils::IsImmobile(const TESObjectREFR& ref)
{
    TESNPC* npc = ref.As<Actor>() ? static_cast<TESNPC*>(ref.GetObjectReference()) : 0;
    return npc && npc->race && npc->race->IsImmobile();
}
}   // namespace ns_ActorUtils_IsImmobile

// @f4 0x1401e6d10  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* TESActorUtils_lambda_f6d2f8fe_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x1401e6d20  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESActorUtils_lambda_f6d2f8fe_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESActorUtils_lambda_f6d2f8fe_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESActorUtils_lambda_f6d2f8fe_operator_call

// @f4 0x1401e6da0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESActorUtils_lambda_51c468ae_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESActorUtils_lambda_51c468ae_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESActorUtils_lambda_51c468ae_operator_call

// @f4 0x1401e6e30  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESActorUtils_lambda_59c32d61_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool TESActorUtils_lambda_59c32d61_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TESActorUtils_lambda_59c32d61_operator_call

// @f4 0x1401e6e50  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESActorUtils_lambda_59c32d61_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool TESActorUtils_lambda_59c32d61_helper_func_cdecl(void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TESActorUtils_lambda_59c32d61_helper_func_cdecl

// @f4 0x1401e6ea0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESActorUtils_lambda_257183ab_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESActorUtils_lambda_257183ab_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_TESActorUtils_lambda_257183ab_operator_call

// @f4 0x1401e6ef0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESActorUtils_lambda_257183ab_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESActorUtils_lambda_257183ab_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_TESActorUtils_lambda_257183ab_helper_func_cdecl

// @f4 0x1429b39a0  shared/misc/TESActorUtils.cpp:24
namespace ns_init_CompanionDisableMenuAllDO_SC {
extern unsigned char CompanionDisableMenuAllDO_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_CompanionDisableMenuAllDO_SC();

void init_CompanionDisableMenuAllDO_SC()
{
    BGSDefaultObject_ctor(CompanionDisableMenuAllDO_SC, "CompanionDisableMenuAll_DO", 4, "Disables all companion-based menu use.");
    atexit_atonexit(atexit_CompanionDisableMenuAllDO_SC);
}
}   // namespace ns_init_CompanionDisableMenuAllDO_SC

// @f4 0x1429b39e0  shared/misc/TESActorUtils.cpp:25
namespace ns_init_CompanionDisableMenuCommandDO_SC {
extern unsigned char CompanionDisableMenuCommandDO_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_CompanionDisableMenuCommandDO_SC();

void init_CompanionDisableMenuCommandDO_SC()
{
    BGSDefaultObject_ctor(CompanionDisableMenuCommandDO_SC, "CompanionDisableMenuCommand_DO", 4, "Disables the ability to command a companion.");
    atexit_atonexit(atexit_CompanionDisableMenuCommandDO_SC);
}
}   // namespace ns_init_CompanionDisableMenuCommandDO_SC

// @f4 0x1429b3a20  shared/misc/TESActorUtils.cpp:26
namespace ns_init_CompanionDisableMenuDialogueDO_SC {
extern unsigned char CompanionDisableMenuDialogueDO_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_CompanionDisableMenuDialogueDO_SC();

void init_CompanionDisableMenuDialogueDO_SC()
{
    BGSDefaultObject_ctor(CompanionDisableMenuDialogueDO_SC, "CompanionDisableMenuDialogue_DO", 4, "Disables the ability to enter dialogue with a companion.");
    atexit_atonexit(atexit_CompanionDisableMenuDialogueDO_SC);
}
}   // namespace ns_init_CompanionDisableMenuDialogueDO_SC

// @f4 0x1429b3a60  shared/misc/TESActorUtils.cpp:27
namespace ns_init_CompanionDisableMenuDismissDO_SC {
extern unsigned char CompanionDisableMenuDismissDO_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_CompanionDisableMenuDismissDO_SC();

void init_CompanionDisableMenuDismissDO_SC()
{
    BGSDefaultObject_ctor(CompanionDisableMenuDismissDO_SC, "CompanionDisableMenuDismiss_DO", 4, "Disables the ability to dismiss a companion.");
    atexit_atonexit(atexit_CompanionDisableMenuDismissDO_SC);
}
}   // namespace ns_init_CompanionDisableMenuDismissDO_SC

// @f4 0x1429b3aa0  shared/misc/TESActorUtils.cpp:28
namespace ns_init_CompanionDisableMenuTradeDO_SC {
extern unsigned char CompanionDisableMenuTradeDO_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_CompanionDisableMenuTradeDO_SC();

void init_CompanionDisableMenuTradeDO_SC()
{
    BGSDefaultObject_ctor(CompanionDisableMenuTradeDO_SC, "CompanionDisableMenuTrade_DO", 4, "Disables the ability to trade with a companion.");
    atexit_atonexit(atexit_CompanionDisableMenuTradeDO_SC);
}
}   // namespace ns_init_CompanionDisableMenuTradeDO_SC

// @f4 0x1429b3ae0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_TESActorUtils {
extern float DEG_1_TESActorUtils;
extern float real_41700000;
extern float DEG_15_TESActorUtils;

void init_DEG_15_TESActorUtils()
{
	DEG_15_TESActorUtils = real_41700000 * DEG_1_TESActorUtils;
}
}   // namespace ns_init_DEG_15_TESActorUtils

// @f4 0x1429b3b00  bscore/bscoremath.h:44
extern float DEG_TO_RAD_TESActorUtils;
extern float DEG_1_TESActorUtils;

void init_DEG_1_TESActorUtils()
{
    DEG_1_TESActorUtils = DEG_TO_RAD_TESActorUtils;
}

// @f4 0x1429b3b20  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_TESActorUtils[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_TESActorUtils()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_TESActorUtils, 0);
}

// @f4 0x1429b3b30  shared/misc/TESActorUtils.cpp:30
namespace ns_init_FastTravelFlightLandingLinkedRefKeyword_DO {
extern unsigned char FastTravelFlightLandingLinkedRefKeyword_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_FastTravelFlightLandingLinkedRefKeyword_DO();

void init_FastTravelFlightLandingLinkedRefKeyword_DO()
{
    BGSDefaultObject_ctor(FastTravelFlightLandingLinkedRefKeyword_DO, "FastTravelFlightLandingLinkedRefKeyword_DO", 4, "Used to point flying creatures to a perch reference so they don't land right on a map marker.");
    atexit_atonexit(atexit_FastTravelFlightLandingLinkedRefKeyword_DO);
}
}   // namespace ns_init_FastTravelFlightLandingLinkedRefKeyword_DO

// @f4 0x1429b3b70  shared/misc/TESActorUtils.cpp:31
namespace ns_init_PassengerMountCanFastTravel_DO {
extern unsigned char PassengerMountCanFastTravel_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_PassengerMountCanFastTravel_DO();

void init_PassengerMountCanFastTravel_DO()
{
    BGSDefaultObject_ctor(PassengerMountCanFastTravel_DO, "PassengerMountCanFastTravel_DO", 4, "Used to identify whether a passenger mount is capable of doing fast travel.");
    atexit_atonexit(atexit_PassengerMountCanFastTravel_DO);
}
}   // namespace ns_init_PassengerMountCanFastTravel_DO

// @f4 0x1429b3bb0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESActorUtils {
extern float DEG_15_TESActorUtils;
extern float fMaxAngleToConsiderForwardC_TESActorUtils;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_TESActorUtils()
{
    fMaxAngleToConsiderForwardC_TESActorUtils = DEG_15_TESActorUtils;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESActorUtils

// @f4 0x1429b3bd0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_TESActorUtils {
extern float DEG_1_TESActorUtils;
extern float fSmallAngleS_TESActorUtils;

void init_Movement_Constants_fSmallAngleS_TESActorUtils()
{
    fSmallAngleS_TESActorUtils = DEG_1_TESActorUtils;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_TESActorUtils

// @f4 0x1429b3bf0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESActorUtils {
extern float DEG_1_TESActorUtils;
extern float fSmallAngleSpeedS_TESActorUtils;

void init_Movement_Constants_fSmallAngleSpeedS_TESActorUtils()
{
    fSmallAngleSpeedS_TESActorUtils = DEG_1_TESActorUtils;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESActorUtils

// @f4 0x142b5b430
namespace ns_atexit_CompanionDisableMenuAllDO_SC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CompanionDisableMenuAllDO_SC;
void BGSDefaultObject_dtor(void *object);

void atexit_CompanionDisableMenuAllDO_SC() { BGSDefaultObject_dtor(&CompanionDisableMenuAllDO_SC); }
}   // namespace ns_atexit_CompanionDisableMenuAllDO_SC

// @f4 0x142b5b440
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CompanionDisableMenuCommandDO_SC;
void BGSDefaultObject_dtor(void *object);

void atexit_CompanionDisableMenuCommandDO_SC() { BGSDefaultObject_dtor(&CompanionDisableMenuCommandDO_SC); }

// @f4 0x142b5b450
namespace ns_atexit_CompanionDisableMenuDialogueDO_SC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CompanionDisableMenuDialogueDO_SC;
void BGSDefaultObject_dtor(void *object);

void atexit_CompanionDisableMenuDialogueDO_SC() { BGSDefaultObject_dtor(&CompanionDisableMenuDialogueDO_SC); }
}   // namespace ns_atexit_CompanionDisableMenuDialogueDO_SC

// @f4 0x142b5b460
namespace ns_atexit_CompanionDisableMenuDismissDO_SC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CompanionDisableMenuDismissDO_SC;
void BGSDefaultObject_dtor(void *object);

void atexit_CompanionDisableMenuDismissDO_SC() { BGSDefaultObject_dtor(&CompanionDisableMenuDismissDO_SC); }
}   // namespace ns_atexit_CompanionDisableMenuDismissDO_SC

// @f4 0x142b5b470
namespace ns_atexit_CompanionDisableMenuTradeDO_SC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CompanionDisableMenuTradeDO_SC;
void BGSDefaultObject_dtor(void *object);

void atexit_CompanionDisableMenuTradeDO_SC() { BGSDefaultObject_dtor(&CompanionDisableMenuTradeDO_SC); }
}   // namespace ns_atexit_CompanionDisableMenuTradeDO_SC

// @f4 0x142b5b480
namespace ns_atexit_FastTravelFlightLandingLinkedRefKeyword_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FastTravelFlightLandingLinkedRefKeyword_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_FastTravelFlightLandingLinkedRefKeyword_DO() { BGSDefaultObject_dtor(&FastTravelFlightLandingLinkedRefKeyword_DO); }
}   // namespace ns_atexit_FastTravelFlightLandingLinkedRefKeyword_DO

// @f4 0x142b5b490
namespace ns_atexit_PassengerMountCanFastTravel_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PassengerMountCanFastTravel_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_PassengerMountCanFastTravel_DO() { BGSDefaultObject_dtor(&PassengerMountCanFastTravel_DO); }
}   // namespace ns_atexit_PassengerMountCanFastTravel_DO
