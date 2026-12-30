// Functions of shared/ai/ActionPoints in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <windows.h>
#include "NiPoint3.h"
#include "shared/DispatchSink.h"
#include "shared/Dispatcher.h"
#include "shared/HandleEntry.h"
#include "shared/HandleRefObject.h"
#include "shared/ManagedObject.h"
#include "shared/OwnerStandIn.h"
#include "types/ActionPoints.h"

// @f4 0x1406990c0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_ActionPoints_lambda_3917b636_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool ActionPoints_lambda_3917b636_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_ActionPoints_lambda_3917b636_operator_call

// @f4 0x140699110  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ActionPoints_lambda_4b841932_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(DispatchSink* sink, Record* record);

bool ActionPoints_lambda_4b841932_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_ActionPoints_lambda_4b841932_operator_call

// @f4 0x140699180  bsmain/Setting.h:704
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

int ActionPoints_lambda_b4f61d57_operator_call(FlagHolder14b5* self, void* unused, void* arg)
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

// @f4 0x1406991e0  bsmain/Setting.h:728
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
int ActionPoints_lambda_8070c6ed_operator_call(CheckAll* state, Unused* unused, Item* item)
{
    if (item)
        *state->result &= state->checker->Check(item);
    return 1;
}

// @f4 0x140699220  shared/ai/ActionPoints.cpp:80
// Maps 0 to 0, 5-6 to 2, 7 and 9 to 4, the other values up to 11 to 1, and anything above 11 to 12.
// src: reasoned name
// What the values stand for is not known yet.
int MapCategoryToGroup(int value)
{
    if ((unsigned int)value <= 11) {
        switch (value) {
        case 0:
            return 0;
        case 5:
        case 6:
            return 2;
        case 7:
        case 9:
            return 4;
        default:
            return 1;
        }
    }
    return 12;
}

// @f4 0x140699260  shared/ai/ActionPoints.cpp:112

struct ActionPoints_GetBaseActionPoints_Entry
{
    uint64_t unk00;
    float    value; // 0x08
};

extern ActionPoints_GetBaseActionPoints_Entry* pActionPointsMap[12];

// Reasoned: the value of one of the 12 table entries, 0 when out of range.
float ActionPoints::GetBaseActionPoints(int32_t index)
{
    if ((uint32_t)index <= 11)
        return pActionPointsMap[index]->value;
    return 0.0f;
}


// @f4 0x140699290  shared/ai/ActionPoints.cpp:135
namespace ns_ActionPoints_GetActionPoints {
struct Entry {
    uint8_t pad0[0x8];
    float scale;
};

extern Entry* pActionPointsMap[];

void ActionPoints_AdjustActionPoints(int32_t index, float scale, uint32_t a, uint32_t b);

void ActionPoints_GetActionPoints(int32_t aeAction, bool abVATS, bool abSpecialAttack)
{
    float scale = 0.0f;
    if ((uint32_t)aeAction <= ActionPoints::ACTION_SIGHTED_ENTER)
    {
        scale = pActionPointsMap[aeAction]->scale;
    }
    ActionPoints_AdjustActionPoints(aeAction, scale, abVATS, abSpecialAttack);
}
}   // namespace ns_ActionPoints_GetActionPoints

// @f4 0x1406992c0  shared/ai/ActionPoints.cpp:149
namespace ns_ActionPoints_GetWeaponAttackActionPoints {
// The reference-counted instance data at +0x08.  src: PDB 1.10.155
struct InstanceData
{
    virtual void dtr_TBO_InstanceData(__int64 flags) = 0; // +0x00
    uint32_t     refCount; // +0x08
    uint8_t      pad00c[0xe8];
    float        actionPoints; // +0xf4
};

// The object at +0x00.  src: reasoned name
struct WeaponInstance
{
    uint8_t pad000[0x28c];
    float   actionPoints; // +0x28c
    uint8_t pad290[0x3f];
    int8_t  action; // +0x2cf
};

// The weapon with its two nodes.  src: reasoned name
struct Weapon
{
    WeaponInstance* object;       // +0x00
    InstanceData*   instanceData; // +0x08
};

extern "C" float fActionPointsAttackUnarmed_uValue_str;

extern "C" float ActionPoints_AdjustActionPoints(int mode, float value, int vats, int special);

// Returns the action points for the selected weapon action and releases the instance data.  src: PDB 1.10.155
float GetWeaponAttackActionPoints(Weapon* aWeapon, bool abVATS, bool abSpecialAttack)
{
    WeaponInstance* object = aWeapon->object;

    float value;
    if (object != nullptr)
    {
        InstanceData* data = aWeapon->instanceData;
        if (data != nullptr)
            value = data->actionPoints;
        else
            value = object->actionPoints;
    }
    else
        value = fActionPointsAttackUnarmed_uValue_str;

    int32_t kind = aWeapon->object != nullptr ? aWeapon->object->action : 0;
    int32_t mode = 12;

    if ((uint32_t)kind <= 11)
    {
        if (kind != 0)
        {
            if (kind <= 4 || (kind > 6 && ((kind - 7) & ~2) != 0))
                mode = 1;
            else if (kind <= 6)
                mode = 2;
            else
                mode = 4;
        }
        else
            mode = 0;
    }

    float result = ActionPoints_AdjustActionPoints(mode, value, abVATS, abSpecialAttack);

    InstanceData* data = aWeapon->instanceData;
    if (data != nullptr)
    {
        if (_InterlockedDecrement((long*)&data->refCount) == 0)
            data->dtr_TBO_InstanceData(1);
    }

    return result;
}
}   // namespace ns_ActionPoints_GetWeaponAttackActionPoints

// @f4 0x140699520  shared/ai/ActionPoints.cpp:241
bool ActionPoints_IsAttackAction(unsigned int value)
{
    return value <= 0x4u;
}

// @f4 0x140699530  shared/ai/ActionPoints.cpp:258
bool ActionPoints_IsMeleeAttackAction(unsigned int value)
{
    return value <= 0x2u;
}

// @f4 0x140699540  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* ActionPoints_lambda_2d731dcd_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x140699550  bsmain/BSQueuedResourceCollection.h:216
namespace ns_ActionPoints_lambda_2d731dcd_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool ActionPoints_lambda_2d731dcd_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_ActionPoints_lambda_2d731dcd_operator_call

// @f4 0x1406995d0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_ActionPoints_lambda_6826f20d_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool ActionPoints_lambda_6826f20d_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_ActionPoints_lambda_6826f20d_operator_call

// @f4 0x140699660  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool ActionPoints_lambda_beb25cb6_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}

// @f4 0x140699680  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ActionPoints_lambda_beb25cb6_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool ActionPoints_lambda_beb25cb6_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_ActionPoints_lambda_beb25cb6_helper_func_cdecl

// @f4 0x1406996d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ActionPoints_lambda_f4dc0614_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(DispatchSink* sink, Record* record);

bool ActionPoints_lambda_f4dc0614_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_ActionPoints_lambda_f4dc0614_operator_call

// @f4 0x140699720  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ActionPoints_lambda_f4dc0614_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ActionPoints_lambda_f4dc0614_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_ActionPoints_lambda_f4dc0614_helper_func_cdecl

// @f4 0x142a54d10  bscore/bscoremath.h:47
namespace ns_init_DEG_15_ActionPoints {
extern float DEG_1_ActionPoints;
extern float real_41700000;
extern float DEG_15_ActionPoints;

void init_DEG_15_ActionPoints()
{
	DEG_15_ActionPoints = real_41700000 * DEG_1_ActionPoints;
}
}   // namespace ns_init_DEG_15_ActionPoints

// @f4 0x142a54d30  bscore/bscoremath.h:44
extern float DEG_TO_RAD_ActionPoints;
extern float DEG_1_ActionPoints;

void init_DEG_1_ActionPoints()
{
    DEG_1_ActionPoints = DEG_TO_RAD_ActionPoints;
}

// @f4 0x142a54d50  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_ActionPoints[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_ActionPoints()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_ActionPoints, 0);
}

// @f4 0x142a55310  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_ActionPoints {
extern float fHk2BSScaleSC_ActionPoints;
extern float fBS2HkScaleSC_ActionPoints;

float init_bhkConvert_fBS2HkScaleSC_ActionPoints()
{
    fBS2HkScaleSC_ActionPoints = 1.0f / fHk2BSScaleSC_ActionPoints;
    return 1.0f / fHk2BSScaleSC_ActionPoints;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_ActionPoints

// @f4 0x142a55330  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_ActionPoints {
extern float DEG_15_ActionPoints;
extern float fMaxAngleToConsiderForwardC_ActionPoints;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_ActionPoints()
{
    fMaxAngleToConsiderForwardC_ActionPoints = DEG_15_ActionPoints;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_ActionPoints

// @f4 0x142a55350  bspathfinding/MovementDefines.h:205
extern float DEG_1_ActionPoints;
extern float fSmallAngleS_ActionPoints;

void init_Movement_Constants_fSmallAngleS_ActionPoints()
{
    fSmallAngleS_ActionPoints = DEG_1_ActionPoints;
}

// @f4 0x142a55370  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_ActionPoints {
extern float DEG_1_ActionPoints;
extern float fSmallAngleSpeedS_ActionPoints;

void init_Movement_Constants_fSmallAngleSpeedS_ActionPoints()
{
    fSmallAngleSpeedS_ActionPoints = DEG_1_ActionPoints;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_ActionPoints

// @f4 0x142a55390  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_ActionPoints {
extern float fBS2HkScaleSC_ActionPoints;
extern float vBS2HkScaleSC_ActionPoints;
extern float vBS2HkScaleSC_m128_f32_1_ActionPoints;
extern float vBS2HkScaleSC_m128_f32_2_ActionPoints;

void init_bhkConvert_vBS2HkScaleSC_ActionPoints()
{
	vBS2HkScaleSC_ActionPoints = fBS2HkScaleSC_ActionPoints;
	vBS2HkScaleSC_m128_f32_1_ActionPoints = fBS2HkScaleSC_ActionPoints;
	vBS2HkScaleSC_m128_f32_2_ActionPoints = fBS2HkScaleSC_ActionPoints;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_ActionPoints

// @f4 0x142a553c0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_ActionPoints {
extern float fHk2BSScaleSC_ActionPoints;
extern float vHk2BSScaleSC_ActionPoints;
extern float vHk2BSScaleSC_m128_f32_1_ActionPoints;
extern float vHk2BSScaleSC_m128_f32_2_ActionPoints;

void init_bhkConvert_vHk2BSScaleSC_ActionPoints()
{
	vHk2BSScaleSC_ActionPoints = fHk2BSScaleSC_ActionPoints;
	vHk2BSScaleSC_m128_f32_1_ActionPoints = fHk2BSScaleSC_ActionPoints;
	vHk2BSScaleSC_m128_f32_2_ActionPoints = fHk2BSScaleSC_ActionPoints;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_ActionPoints

// @f4 0x142bb7b10
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ActionPoints()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
