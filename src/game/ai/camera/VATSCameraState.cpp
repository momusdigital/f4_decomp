// Functions of game/ai/camera/VATSCameraState in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include "TESForm.h"
#include "BSTArray.h"
#include <intrin.h>
#include <type_traits>
#include <xmmintrin.h>
#include "BSHandleRefObject.h"
#include "NiPointer.h"
#include "shared/Collector.h"
#include "shared/EntryFilter.h"
#include "shared/HandleEntry.h"
#include "shared/HandleRefObject.h"
#include "shared/ManagedObject.h"
#include "shared/Form.h"
#include "Setting.h"
#include "types/CameraCollisionRig.h"
#include "enums/BSContainer.h"

// @f4 0x141256350  bsmain/BSQueuedResourceCollection.h:216
namespace ns_VATSCameraState_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool VATSCameraState_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_VATSCameraState_lambda_3917b636_operator_call

// @f4 0x1412563a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_VATSCameraState_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool VATSCameraState_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_VATSCameraState_lambda_4b841932_operator_call

// @f4 0x141256410  bsmain/Setting.h:704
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

int VATSCameraState_lambda_b4f61d57_operator_call(FlagHolder14b5* self, void* unused, void* arg)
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

// @f4 0x141256470  bsmain/Setting.h:728
// VATSCameraState_lambda_8070c6ed_operator_call: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item;

class Checker {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Item* a_item);  // 20
};

struct Callback {
    bool*              result;   // 00
    Checker* checker;  // 08

    uint32_t VATSCameraState_lambda_8070c6ed_operator_call(void* a_key, Item* a_item);
};

uint32_t Callback::VATSCameraState_lambda_8070c6ed_operator_call(void* a_key, Item* a_item)
{
    if (a_item) {
        *result &= checker->Unk04(a_item);
    }
    return 1;
}

// @f4 0x141256530  game/ai/camera/VATSCameraState.cpp:36
namespace ns_VATSCameraState_dtor {
void CameraCollisionRig_dtor(void* member);
extern char VATSCameraState_vftable[];
extern char BSInputEventUser_vftable[];

// src: reasoned name (a destructor body written out: stores its own vtable VATSCameraState_vftable, destroys the member at offset 0x28
// with CameraCollisionRig_dtor, then restores the base vtable BSInputEventUser_vftable).
void VATSCameraState_dtor(void** object)
{
    object[0] = VATSCameraState_vftable;
    CameraCollisionRig_dtor(reinterpret_cast<char*>(object) + 0x28);
    object[0] = BSInputEventUser_vftable;
}
}   // namespace ns_VATSCameraState_dtor

// @f4 0x141256570  game/ai/camera/VATSCameraState.cpp:41
struct CameraContext;
struct CameraTransition {
    char fields[0x20];
};

struct VatsCameraState {
    char base[0x28];
    CameraTransition transition;
    float blend[4];
    float speed;
};

extern CameraContext* pPlayer_2;
extern void PlayerCharacter_Show1stPerson(CameraContext*, bool);
extern void CameraCollisionRig_Init(CameraTransition*);

void VATSCameraState_Begin(VatsCameraState* state)
{
    PlayerCharacter_Show1stPerson(pPlayer_2, false);
    CameraCollisionRig_Init(&state->transition);
    for (unsigned i = 0; i < 4; ++i)
        state->blend[i] = 0.0f;
    state->speed = 1.0f;
}

// @f4 0x1412565b0  game/ai/camera/VATSCameraState.cpp:50
namespace ns_VATSCameraState_End {
struct CameraCollisionRig
{
	char data[0x20];
};

struct VATSCameraState
{
	char pad00[0x28];
	CameraCollisionRig CollisionRig;
	unsigned __int64 pPrevCamLocationObj;
};
void CameraCollisionRig_Destroy(void* apThis);

void VATSCameraState_End(VATSCameraState* apThis)
{
	CameraCollisionRig_Destroy(&apThis->CollisionRig);
	apThis->pPrevCamLocationObj = 0;
}
}   // namespace ns_VATSCameraState_End

// @f4 0x1412571b0  game/ai/camera/VATSCameraState.cpp:209
// src: REASONED copies the observed fields in order.
void CopyDword3CTo0And40To4And44To8(const uint32_t* src, uint32_t* dest) {
    dest[0] = src[15];
    dest[1] = src[16];
    dest[2] = src[17];
}

// @f4 0x1412571d0  game/ai/camera/VATSCameraState.cpp:218
struct VATSCameraState_SetCameraRotation_Param
{
    uint64_t unk00[6];
};

void VATSCameraState_SetCameraRotation(VATSCameraState_SetCameraRotation_Param* self, float val1, float val2, float val3)
{
    float* out = (float*)&self->unk00[6];
    out[0] = val1;
    out[1] = val2;
    out[2] = val3;
}

// @f4 0x1412571f0  game/ai/camera/VATSCameraState.cpp:225
// src: REASONED copies the observed fields in order.
void CopyDword0To3CAnd4To40And8To44(uint32_t* dest, const uint32_t* src) {
    dest[15] = src[0];
    dest[16] = src[1];
    dest[17] = src[2];
}

// @f4 0x141257210  game/ai/AIProcess.h:1380
void* VATSCameraState_lambda_41e5d599_ctor(void** self, void* value) { *self = value; return self; }

// @f4 0x141257220  game/ai/AIProcess.h:1380
namespace ns_VATSCameraState_lambda_41e5d599_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int VATSCameraState_lambda_41e5d599_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_VATSCameraState_lambda_41e5d599_operator_call

// @f4 0x141257250  game/ai/AIProcess.h:1395
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int VATSCameraState_lambda_5e67d8cb_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return 1;
}

// @f4 0x141257280  bsmain/BSQueuedResourceCollection.h:216
namespace ns_VATSCameraState_lambda_13c7e1dc_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool VATSCameraState_lambda_13c7e1dc_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_VATSCameraState_lambda_13c7e1dc_operator_call

// @f4 0x141257300  bsmain/BSQueuedResourceCollection.h:216
namespace ns_VATSCameraState_lambda_a66cfdaf_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool VATSCameraState_lambda_a66cfdaf_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_VATSCameraState_lambda_a66cfdaf_operator_call

// @f4 0x1412573b0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_VATSCameraState_lambda_1b6b3bf3_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool VATSCameraState_lambda_1b6b3bf3_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_VATSCameraState_lambda_1b6b3bf3_operator_call

// @f4 0x1412573d0  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool VATSCameraState_lambda_1b6b3bf3_helper_func_cdecl(void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}

// @f4 0x141257420  bsmain/BSQueuedResourceCollection.h:251
namespace ns_VATSCameraState_lambda_222f37c0_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool VATSCameraState_lambda_222f37c0_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_VATSCameraState_lambda_222f37c0_operator_call

// @f4 0x141257470  bsmain/BSQueuedResourceCollection.h:251
namespace ns_VATSCameraState_lambda_222f37c0_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool VATSCameraState_lambda_222f37c0_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_VATSCameraState_lambda_222f37c0_helper_func_cdecl

// @f4 0x1412574f0  game/ai/AIProcess.h:1441
namespace ns_VATSCameraState_lambda_05b15e94_operator_call {
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(void* receiver, const void* const* entry);

int VATSCameraState_lambda_05b15e94_operator_call(const EntryFilter* self, const void* const* arEquippedItem)
{
    const void* incoming = *arEquippedItem;
    uint8_t expected = *self->acceptedType;
    uint8_t actual = static_cast<const uint8_t*>(incoming)[0x1a];
    if (actual == expected) {
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*self->receiver, arEquippedItem);
    }
    return BSContainer::Continue;
}
}   // namespace ns_VATSCameraState_lambda_05b15e94_operator_call

// @f4 0x141257530  game/ai/AIProcess.h:1453
namespace ns_VATSCameraState_lambda_9c27e995_operator_call {
struct EntryArray;
struct ArrayEntry;

uint32_t BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(EntryArray* array, const ArrayEntry& entry);

struct EntryDestination
{
    EntryArray* array;
};

struct AppendEntryVisitor
{
    EntryDestination* destination;

    int32_t VATSCameraState_lambda_9c27e995_operator_call(const ArrayEntry& entry);
};

int32_t AppendEntryVisitor::VATSCameraState_lambda_9c27e995_operator_call(const ArrayEntry& arEquippedItem)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(destination->array, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_VATSCameraState_lambda_9c27e995_operator_call

// @f4 0x141257570  game/ai/AIProcess.h:1441
namespace ns_VATSCameraState_lambda_553c362c_operator_call {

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

uint32_t VATSCameraState_lambda_553c362c_operator_call(Functor* self, Form** arEquippedItem)
{
    return (*self)(arEquippedItem);
}
}   // namespace ns_VATSCameraState_lambda_553c362c_operator_call

// @f4 0x1412575a0
namespace ns_VATSCameraState_scalar_deleting_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);


struct VATSCameraState
{
	void** pVtable;
	char pad08[0x20];
	CameraCollisionRig CollisionRig;
};
extern void* VATSCameraState_vftable[];
void CameraCollisionRig_dtor(void* apThis);
extern void* BSInputEventUser_vftable[];

VATSCameraState* VATSCameraState_scalar_deleting_dtor(VATSCameraState* apThis, unsigned int auiFlags)
{
	apThis->pVtable = VATSCameraState_vftable;
	CameraCollisionRig_dtor(&apThis->CollisionRig);
	apThis->pVtable = BSInputEventUser_vftable;
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_VATSCameraState_scalar_deleting_dtor

// @f4 0x142ac6250  bscore/bscoremath.h:47
extern float DEG_1_VATSCameraState;
extern float real_41700000;
extern float DEG_15_VATSCameraState;

void init_DEG_15_VATSCameraState()
{
	DEG_15_VATSCameraState = real_41700000 * DEG_1_VATSCameraState;
}

// @f4 0x142ac6270  bscore/bscoremath.h:44
namespace ns_init_DEG_1_VATSCameraState {
extern float DEG_TO_RAD_VATSCameraState;
extern float DEG_1_VATSCameraState;

void init_DEG_1_VATSCameraState()
{
    DEG_1_VATSCameraState = DEG_TO_RAD_VATSCameraState;
}
}   // namespace ns_init_DEG_1_VATSCameraState

// @f4 0x142ac6290  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_VATSCameraState[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_VATSCameraState()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_VATSCameraState, 0);
}

// @f4 0x142ac62a0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_VATSCameraState {
extern float fHk2BSScaleSC_VATSCameraState;
extern float fBS2HkScaleSC_VATSCameraState;

float init_bhkConvert_fBS2HkScaleSC_VATSCameraState()
{
    fBS2HkScaleSC_VATSCameraState = 1.0f / fHk2BSScaleSC_VATSCameraState;
    return 1.0f / fHk2BSScaleSC_VATSCameraState;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_VATSCameraState

// @f4 0x142ac6330  bspathfinding/MovementDefines.h:247
extern float DEG_15_VATSCameraState;
extern float fMaxAngleToConsiderForwardC_VATSCameraState;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_VATSCameraState()
{
    fMaxAngleToConsiderForwardC_VATSCameraState = DEG_15_VATSCameraState;
}

// @f4 0x142ac6350  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_VATSCameraState {
extern float DEG_15_VATSCameraState;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_VATSCameraState;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_VATSCameraState()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_VATSCameraState = DEG_15_VATSCameraState;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_VATSCameraState

// @f4 0x142ac6370  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_VATSCameraState {
extern float DEG_1_VATSCameraState;
extern float fSmallAngleS_VATSCameraState;

void init_Movement_Constants_fSmallAngleS_VATSCameraState()
{
    fSmallAngleS_VATSCameraState = DEG_1_VATSCameraState;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_VATSCameraState

// @f4 0x142ac6390  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_VATSCameraState {
extern float DEG_1_VATSCameraState;
extern float fSmallAngleSpeedS_VATSCameraState;

void init_Movement_Constants_fSmallAngleSpeedS_VATSCameraState()
{
    fSmallAngleSpeedS_VATSCameraState = DEG_1_VATSCameraState;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_VATSCameraState

// @f4 0x142ac6420  bshavok/bhkconvert.h:61
extern float fBS2HkScaleSC_VATSCameraState;
extern float vBS2HkScaleSC_VATSCameraState;
extern float vBS2HkScaleSC_m128_f32_1_VATSCameraState;
extern float vBS2HkScaleSC_m128_f32_2_VATSCameraState;

void init_bhkConvert_vBS2HkScaleSC_VATSCameraState()
{
	vBS2HkScaleSC_VATSCameraState = fBS2HkScaleSC_VATSCameraState;
	vBS2HkScaleSC_m128_f32_1_VATSCameraState = fBS2HkScaleSC_VATSCameraState;
	vBS2HkScaleSC_m128_f32_2_VATSCameraState = fBS2HkScaleSC_VATSCameraState;
}

// @f4 0x142ac6450  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_VATSCameraState {
extern float fHk2BSScaleSC_VATSCameraState;
extern float vHk2BSScaleSC_VATSCameraState;
extern float vHk2BSScaleSC_m128_f32_1_VATSCameraState;
extern float vHk2BSScaleSC_m128_f32_2_VATSCameraState;

void init_bhkConvert_vHk2BSScaleSC_VATSCameraState()
{
	vHk2BSScaleSC_VATSCameraState = fHk2BSScaleSC_VATSCameraState;
	vHk2BSScaleSC_m128_f32_1_VATSCameraState = fHk2BSScaleSC_VATSCameraState;
	vHk2BSScaleSC_m128_f32_2_VATSCameraState = fHk2BSScaleSC_VATSCameraState;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_VATSCameraState

// @f4 0x142bf0260
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_VATSCameraState()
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

// @f4 0x142bf0300


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* fCameraCasterMinTargetHeight_G;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fCameraCasterMinTargetHeight:Camera" (the key of the setting at fCameraCasterMinTargetHeight_G)
void DestroyINISetting_fCameraCasterMinTargetHeight_Camera()
{
	fCameraCasterMinTargetHeight_G = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fCameraCasterMinTargetHeight_G));
	Setting_dtor(&fCameraCasterMinTargetHeight_G);
}
