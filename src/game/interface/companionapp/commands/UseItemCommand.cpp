// Functions of game/interface/companionapp/commands/UseItemCommand in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <intrin.h>
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/RegistryHost.h"
#include "shared/RegistryKey.h"
#include "types/MemoryManager.h"
#include "types/UseItemCommand.h"

// @f4 0x1409fc640  bsmain/BSQueuedResourceCollection.h:216
namespace ns_UseItemCommand_lambda_3917b636_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BSModelDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_NiNode(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool UseItemCommand_lambda_3917b636_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_UseItemCommand_lambda_3917b636_operator_call

// @f4 0x1409fc690  bsmain/BSQueuedResourceCollection.h:251
namespace ns_UseItemCommand_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool UseItemCommand_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_UseItemCommand_lambda_4b841932_operator_call

// @f4 0x1409fc6e0  game/interface/companionapp/commands/UseItemCommand.cpp:35
struct Object
{
	void** pVtable;
	char pad08[0x20];
	unsigned __int64 u28;
	unsigned int u30;
};
extern void* UseItemCommand_vftable[];
void PipboyCommand_ctor(Object* apThis);

Object* UseItemCommand_ctor(Object* apThis)
{
	PipboyCommand_ctor(apThis);
	apThis->pVtable = UseItemCommand_vftable;
	apThis->u28 = 0;
	apThis->u30 = 0;
	return apThis;
}

// @f4 0x1409fc710  game/interface/companionapp/commands/UseItemCommand.cpp:41
uint64_t Json_Value_operator_index_uint_jsoncpp(uint64_t, uint32_t);
uint64_t Json_Value_asUInt(uint64_t);

uint64_t UseItemCommand_Init(uint64_t self, uint64_t arParams)
{
    const uint64_t callResult1 = Json_Value_operator_index_uint_jsoncpp(arParams, 0);
    const uint64_t callResult2 = Json_Value_asUInt(callResult1);
    *reinterpret_cast<uint32_t*>(self + 0x28) = static_cast<uint32_t>(callResult2);
    const uint64_t callResult3 = Json_Value_operator_index_uint_jsoncpp(arParams, 1);
    const uint64_t callResult4 = Json_Value_asUInt(callResult3);
    *reinterpret_cast<uint32_t*>(self + 0x2c) = static_cast<uint32_t>(callResult4);
    const uint64_t callResult5 = Json_Value_operator_index_uint_jsoncpp(arParams, 2);
    const uint64_t callResult6 = Json_Value_asUInt(callResult5);
    *reinterpret_cast<uint32_t*>(self + 0x30) = static_cast<uint32_t>(callResult6);
    return callResult6;
}

// @f4 0x1409fc780  game/interface/companionapp/commands/UseItemCommand.cpp:51
namespace ns_UseItemCommand_DoValidate {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

struct CountTable;
struct Entry;


extern uint8_t* BSTSingletonSDMBase_pinstanceS_PipboyDataManager;
extern CountTable* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;

uint32_t PipboyInventoryData_QInventoryVersion(void* source);
bool BGSInventoryInterface_IsValidHandle(uint32_t* formId);
Entry* BGSInventoryInterface_RequestInventoryItem(CountTable* table, uint32_t* formId);
uint32_t BGSInventoryItem_GetStackCount(Entry* entry);
void* PipboyCommandResult_ctor(void* object, uint32_t id, bool satisfied, uint32_t flags);

static __forceinline bool IsSatisfied(UseItemCommand* request)
{
    bool satisfied = request->uiInventoryVersion == PipboyInventoryData_QInventoryVersion(BSTSingletonSDMBase_pinstanceS_PipboyDataManager + 0x358);
    if (satisfied) {
        if (BGSInventoryInterface_IsValidHandle(&request->uiItemHandleId)) {
            Entry* entry = BGSInventoryInterface_RequestInventoryItem(BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface, &request->uiItemHandleId);
            satisfied = BGSInventoryItem_GetStackCount(entry) > request->uiStackId;
        } else {
            satisfied = false;
        }
    }
    return satisfied;
}

void* UseItemCommand_DoValidate(UseItemCommand* request)
{
    bool satisfied = IsSatisfied(request);
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x10, 0, false);
    if (memory)
        return PipboyCommandResult_ctor(memory, request->uiId, satisfied, 0);
    return 0;
}
}   // namespace ns_UseItemCommand_DoValidate

// @f4 0x1409fc840  game/interface/companionapp/commands/UseItemCommand.cpp:73
namespace ns_UseItemCommand_DoExecute {
struct BSFixedString
{
    const char* data;
    bool operator==(const BSFixedString& other) const { return data == other.data; }
};

class TESFileArray;
struct TESForm
{
    const void* const* vtable;
    TESFileArray* sourceFiles;
    uint32_t flags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

// Pooled heap used for small game objects.
struct HeapManager;
extern HeapManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(HeapManager* heap, int* state);
void* MemoryManager_Allocate(HeapManager* heap, size_t size, uint32_t alignment, bool aligned);

struct FormLookup
{
    TESForm* BGSInventoryInterface_GetObjectA(const uint32_t* id);
};
extern FormLookup* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;

struct MenuState
{
    int32_t GetUnk1a8() const { return *reinterpret_cast<const int32_t*>(reinterpret_cast<const char*>(this) + 0x1a8); }
    bool GetUnk1c6() const { return *(reinterpret_cast<const char*>(this) + 0x1c6) != 0; }
    bool GetUnk1c7() const { return *(reinterpret_cast<const char*>(this) + 0x1c7) != 0; }
    bool PipboyManager_QPipboyActive();
    void PipboyManager_PlayPipboyOpenAnim(const BSFixedString& menuName);
};
extern MenuState* BSTSingletonSDMBase_pinstanceS_PipboyManager;

struct ActiveFormManager
{
    TESForm*& Unka40() { return *reinterpret_cast<TESForm**>(reinterpret_cast<char*>(this) + 0xa40); }
    bool PowerArmor_QActorInPowerArmor();
    bool PlayerCharacter_IsHolotapePlaying(bool value);
    void PlayerCharacter_PauseHolotape(bool value);
    void PlayerCharacter_StopHolotape(bool value);
    void PlayerCharacter_PlayHolotape(bool value);
};
extern ActiveFormManager* pPlayer_2;

const BSFixedString& BSFixedString_QEmptyString();
const BSFixedString& InterfaceStrings_QPipboyMenu();
const BSFixedString& BGSNote_GetNoteProgram(TESForm* form);
void* BGSNote_GetNoteTerminal(TESForm* form);
void PipboyInventoryMenu_UseItem(uint32_t id, uint32_t extra, bool* first, bool* second);

struct Message
{
    Message* PipboyCommandResult_ctor(uint32_t value, bool flag, bool extra);
};

struct UseItemCommand
{
    uint64_t unk00;
    uint32_t uiId;
    uint32_t unk0c;
    uint64_t pValidationResult;
    uint64_t pExecutionResult;
    uint64_t unk20;
    uint32_t uiItemHandleId;
    uint32_t uiStackId;
    Message* UseItemCommand_DoExecute();
};

Message* UseItemCommand::UseItemCommand_DoExecute()
{
    bool success = false;
    bool updated = false;
    MenuState* menus = BSTSingletonSDMBase_pinstanceS_PipboyManager;
    if (!menus->GetUnk1c6() && !menus->GetUnk1c7() && menus->GetUnk1a8() == 0)
    {
        bool handled = false;
        TESForm* form = BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface->BGSInventoryInterface_GetObjectA(&uiItemHandleId);
        if (form && form->formType == 0x32)
        {
            const BSFixedString& empty = BSFixedString_QEmptyString();
            if (BGSNote_GetNoteProgram(form) == empty && !BGSNote_GetNoteTerminal(form))
            {
                if (pPlayer_2->PowerArmor_QActorInPowerArmor() || pPlayer_2->Unka40() == form)
                {
                    if (pPlayer_2->Unka40() == form && pPlayer_2->PlayerCharacter_IsHolotapePlaying(false))
                    {
                        pPlayer_2->PlayerCharacter_PauseHolotape(false);
                    }
                    else
                    {
                        if (pPlayer_2->Unka40())
                            pPlayer_2->PlayerCharacter_StopHolotape(false);
                        pPlayer_2->Unka40() = form;
                        pPlayer_2->PlayerCharacter_PlayHolotape(false);
                    }
                    handled = true;
                }
            }
            else if (!BSTSingletonSDMBase_pinstanceS_PipboyManager->PipboyManager_QPipboyActive())
            {
                MenuState* state = BSTSingletonSDMBase_pinstanceS_PipboyManager;
                state->PipboyManager_PlayPipboyOpenAnim(InterfaceStrings_QPipboyMenu());
            }
        }
        if (!handled)
            PipboyInventoryMenu_UseItem(uiItemHandleId, uiStackId, &success, &updated);
    }
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x10, 0, false);
    if (memory)
        return static_cast<Message*>(memory)->PipboyCommandResult_ctor(uiId, success, false);
    return 0;
}
}   // namespace ns_UseItemCommand_DoExecute

// @f4 0x1409fca10  bsmain/BSQueuedResourceCollection.h:216
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool UseItemCommand_lambda_9ace8be9_operator_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->table, entry, key->id);
    }
    return false;
}

// @f4 0x1409fca90  bsmain/BSQueuedResourceCollection.h:216
namespace ns_UseItemCommand_lambda_518361f4_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool UseItemCommand_lambda_518361f4_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_UseItemCommand_lambda_518361f4_operator_call

// @f4 0x1409fcb10  bsmain/BSQueuedResourceCollection.h:216
namespace ns_UseItemCommand_lambda_e27e7903_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BSModelDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_NiNode(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool UseItemCommand_lambda_e27e7903_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_UseItemCommand_lambda_e27e7903_operator_call

// @f4 0x1409fcb90  bsmain/BSQueuedResourceCollection.h:216
namespace ns_UseItemCommand_lambda_ca37d282_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BSTextureDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_NiTexture(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool UseItemCommand_lambda_ca37d282_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_NiTexture(BSTSingletonSDMBase_pinstanceS_BSTextureDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_UseItemCommand_lambda_ca37d282_operator_call

// @f4 0x1409fcc10  bsmain/BSQueuedResourceCollection.h:216
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSShaderData(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool UseItemCommand_lambda_26992ee9_operator_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSShaderData(BSTSingletonSDMBase_pinstanceS_BSMaterialDB->table, entry, key->id);
    }
    return false;
}

// @f4 0x1409fcca0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_UseItemCommand_lambda_03fe2511_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool UseItemCommand_lambda_03fe2511_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_UseItemCommand_lambda_03fe2511_operator_call

// @f4 0x1409fccc0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_UseItemCommand_lambda_03fe2511_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool UseItemCommand_lambda_03fe2511_helper_func_cdecl(void* aHandle) {
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_UseItemCommand_lambda_03fe2511_helper_func_cdecl

// @f4 0x1409fcd10  bsmain/BSQueuedResourceCollection.h:251
namespace ns_UseItemCommand_lambda_a6f973bc_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool UseItemCommand_lambda_a6f973bc_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_UseItemCommand_lambda_a6f973bc_operator_call

// @f4 0x1409fcd60  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool UseItemCommand_lambda_a6f973bc_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}

// @f4 0x1409fcdc0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_UseItemCommand_lambda_f1d8497a_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool UseItemCommand_lambda_f1d8497a_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_UseItemCommand_lambda_f1d8497a_operator_call

// @f4 0x1409fce10  bsmain/BSQueuedResourceCollection.h:251
namespace ns_UseItemCommand_lambda_f1d8497a_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool UseItemCommand_lambda_f1d8497a_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_UseItemCommand_lambda_f1d8497a_helper_func_cdecl

// @f4 0x1409fce70  bsmain/BSQueuedResourceCollection.h:251
namespace ns_UseItemCommand_lambda_59f19ae6_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool UseItemCommand_lambda_59f19ae6_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
    return true;
}
}   // namespace ns_UseItemCommand_lambda_59f19ae6_operator_call

// @f4 0x1409fce90  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool UseItemCommand_lambda_59f19ae6_helper_func_cdecl(void* object) {
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, object);
    return true;
}

// @f4 0x1409fcec0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_UseItemCommand_lambda_eae61cca_operator_call {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
extern void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* database, void** handle);

bool UseItemCommand_lambda_eae61cca_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, aHandle);
    return true;
}
}   // namespace ns_UseItemCommand_lambda_eae61cca_operator_call

// @f4 0x1409fcee0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_UseItemCommand_lambda_eae61cca_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool UseItemCommand_lambda_eae61cca_helper_func_cdecl(void* aHandle) {
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, aHandle);
    return true;
}
}   // namespace ns_UseItemCommand_lambda_eae61cca_helper_func_cdecl

// @f4 0x1409fcf20
namespace ns_UseItemCommand_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void PipboyCommand_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* UseItemCommand_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    PipboyCommand_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_UseItemCommand_scalar_deleting_dtor

// @f4 0x142a77060  bsmain/bspointerhandlemanager.h:615
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_UseItemCommand();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_UseItemCommand() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_UseItemCommand);
}

// @f4 0x142a77090  bsmain/bspointerhandlemanager.h:614
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_UseItemCommand()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a770a0  bsresource/BSResourceEntryDB.h:534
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

// @f4 0x142a770f0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_UseItemCommand {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_UseItemCommand;

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_UseItemCommand()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_UseItemCommand);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_UseItemCommand

// @f4 0x142a77100  bsresource/bsresourcestreamer.h:162
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_UseItemCommand;

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_UseItemCommand()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_UseItemCommand);
}

// @f4 0x142a77110  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_UseItemCommand {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_UseItemCommand;

void init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_UseItemCommand()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_UseItemCommand);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_UseItemCommand

// @f4 0x142a77120  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_UseItemCommand {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_UseItemCommand;

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_UseItemCommand()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_UseItemCommand);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_UseItemCommand

// @f4 0x142a77130  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_UseItemCommand {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_UseItemCommand;

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_UseItemCommand()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_UseItemCommand);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_UseItemCommand

// @f4 0x142a77140  bscore/bscoremath.h:47
extern float DEG_1_UseItemCommand;
extern float real_41700000;
extern float DEG_15_UseItemCommand;

void init_DEG_15_UseItemCommand()
{
	DEG_15_UseItemCommand = real_41700000 * DEG_1_UseItemCommand;
}

// @f4 0x142a77160  bscore/bscoremath.h:44
namespace ns_init_DEG_1_UseItemCommand {
extern float DEG_TO_RAD_UseItemCommand;
extern float DEG_1_UseItemCommand;

void init_DEG_1_UseItemCommand()
{
    DEG_1_UseItemCommand = DEG_TO_RAD_UseItemCommand;
}
}   // namespace ns_init_DEG_1_UseItemCommand

// @f4 0x142a77180  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_UseItemCommand[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_UseItemCommand()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_UseItemCommand, 0);
}

// @f4 0x142a77190  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_UseItemCommand {
extern float fHk2BSScaleSC_UseItemCommand;
extern float fBS2HkScaleSC_UseItemCommand;

float init_bhkConvert_fBS2HkScaleSC_UseItemCommand()
{
    fBS2HkScaleSC_UseItemCommand = 1.0f / fHk2BSScaleSC_UseItemCommand;
    return 1.0f / fHk2BSScaleSC_UseItemCommand;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_UseItemCommand

// @f4 0x142a771b0  bspathfinding/MovementDefines.h:247
extern float DEG_15_UseItemCommand;
extern float fMaxAngleToConsiderForwardC_UseItemCommand;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_UseItemCommand()
{
    fMaxAngleToConsiderForwardC_UseItemCommand = DEG_15_UseItemCommand;
}

// @f4 0x142a771d0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_UseItemCommand {
extern float DEG_1_UseItemCommand;
extern float fSmallAngleS_UseItemCommand;

void init_Movement_Constants_fSmallAngleS_UseItemCommand()
{
    fSmallAngleS_UseItemCommand = DEG_1_UseItemCommand;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_UseItemCommand

// @f4 0x142a771f0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_UseItemCommand {
extern float DEG_1_UseItemCommand;
extern float fSmallAngleSpeedS_UseItemCommand;

void init_Movement_Constants_fSmallAngleSpeedS_UseItemCommand()
{
    fSmallAngleSpeedS_UseItemCommand = DEG_1_UseItemCommand;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_UseItemCommand

// @f4 0x142a77210  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_UseItemCommand {
extern float fBS2HkScaleSC_UseItemCommand;
extern float vBS2HkScaleSC_UseItemCommand;
extern float vBS2HkScaleSC_m128_f32_1_UseItemCommand;
extern float vBS2HkScaleSC_m128_f32_2_UseItemCommand;

void init_bhkConvert_vBS2HkScaleSC_UseItemCommand()
{
	vBS2HkScaleSC_UseItemCommand = fBS2HkScaleSC_UseItemCommand;
	vBS2HkScaleSC_m128_f32_1_UseItemCommand = fBS2HkScaleSC_UseItemCommand;
	vBS2HkScaleSC_m128_f32_2_UseItemCommand = fBS2HkScaleSC_UseItemCommand;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_UseItemCommand

// @f4 0x142a77240  bshavok/bhkconvert.h:55
extern float fHk2BSScaleSC_UseItemCommand;
extern float vHk2BSScaleSC_UseItemCommand;
extern float vHk2BSScaleSC_m128_f32_1_UseItemCommand;
extern float vHk2BSScaleSC_m128_f32_2_UseItemCommand;

void init_bhkConvert_vHk2BSScaleSC_UseItemCommand()
{
	vHk2BSScaleSC_UseItemCommand = fHk2BSScaleSC_UseItemCommand;
	vHk2BSScaleSC_m128_f32_1_UseItemCommand = fHk2BSScaleSC_UseItemCommand;
	vHk2BSScaleSC_m128_f32_2_UseItemCommand = fHk2BSScaleSC_UseItemCommand;
}

// @f4 0x142bc78a0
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

// @f4 0x142bc7900
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_UseItemCommand {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_UseItemCommand()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_UseItemCommand

// @f4 0x142bc7910
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_UseItemCommand {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_UseItemCommand()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_UseItemCommand

// @f4 0x142bc7920
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_UseItemCommand()
{
}

// @f4 0x142bc7930
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_UseItemCommand {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_UseItemCommand()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_UseItemCommand

// @f4 0x142bc7940
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_UseItemCommand {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_UseItemCommand()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_UseItemCommand
