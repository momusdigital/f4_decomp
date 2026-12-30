// Functions of game/script/bindings/BGSInputEnableLayerBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <utility>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>
#include "BSFixedString.h"
#include <new>
#include <stddef.h>
#include "shared/HandleOwner.h"
#include "shared/HandlePolicy.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/PapyrusVariable.h"
#include "shared/ScriptObjectRef.h"
#include "MemoryManager.h"
#include "enums/UserEvents.h"

// @f4 0x1413cfd80  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSInputEnableLayerBindings_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool BGSInputEnableLayerBindings_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BGSInputEnableLayerBindings_lambda_3917b636_operator_call

// @f4 0x1413cfdd0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSInputEnableLayerBindings_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSInputEnableLayerBindings_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BGSInputEnableLayerBindings_lambda_4b841932_operator_call

// @f4 0x1413cff30  game/script/bindings/BGSInputEnableLayerBindings.cpp:48
namespace ns_GameScript_mem_InputEnableLayer_Delete {
extern "C" void* BSTSingletonSDMBase_pinstanceS_GameVM;
extern "C" void GameVM_ForceReleaseObject(void* a, void* b);

struct Cls {
    void* vtbl;
};

struct Vtbl {
    uint8_t unk00[0x198];
    void* (__fastcall* get198)(Cls* self);
};

struct Obj {
    void* vtbl;
};

struct Vtbl2 {
    uint8_t unk00[0x38];
    void* (__fastcall* call38)(Obj* self, uint32_t a2, void* a3);
};

extern "C" void GameScript_mem_InputEnableLayer_Delete(Cls* apVM, uint32_t auiStackID, void* apSelf)
{
    void* r = reinterpret_cast<Vtbl*>(apVM->vtbl)->get198(apVM);
    void* g = BSTSingletonSDMBase_pinstanceS_GameVM;
    Obj* obj = static_cast<Obj*>(r);
    void* out = reinterpret_cast<Vtbl2*>(obj->vtbl)->call38(obj, 0xa4, apSelf);
    GameVM_ForceReleaseObject(g, out);
}
}   // namespace ns_GameScript_mem_InputEnableLayer_Delete

// @f4 0x1413cff80  game/script/bindings/BGSInputEnableLayerBindings.cpp:68
namespace ns_GameScript_mem_InputEnableLayer_DisablePlayerControls {
struct VirtualMachine;

// Input-enable layer object; the first field is its handle.
struct BSInputEnableLayer {
    uint32_t handle;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;
extern void* pPlayer_2;

void BSInputEnableManager_EnableUserEvent(void* manager, uint32_t handle, uint32_t mask, uint32_t zero, uint32_t flags);
void BSInputEnableManager_EnableOtherEvent(void* manager, uint32_t handle, uint32_t mask, uint32_t zero, uint32_t flags);
void Actor_ForceUpdateCachedMovementType(void* player);

void GameScript_mem_InputEnableLayer_DisablePlayerControls(VirtualMachine* apVM, uint32_t auiStackID, BSInputEnableLayer* apSelf,
                   bool arg1, bool arg2, bool arg3, bool arg4,
                   bool arg5, bool arg6, bool arg7, bool arg8,
                   bool arg9, bool arg10, bool arg11)
{
    uint32_t userMask = 0;
    if (arg1) {
        userMask = 0x401;
    }
    if (arg2) {
        userMask |= 0x40;
    }
    uint32_t otherMask = 0;
    if (arg3) {
        otherMask = 8;
    }
    if (arg4) {
        userMask |= 2;
    }
    if (arg5) {
        userMask |= 0x80;
    }
    if (arg6) {
        userMask |= 0x100;
    }
    if (arg7) {
        otherMask |= 2;
    }
    if (arg8) {
        otherMask |= 1;
    }
    if (arg9) {
        otherMask |= 0x10;
    }
    if (arg10) {
        otherMask |= 0x20;
    }
    if (arg11) {
        otherMask |= 0x100;
    }
    if (userMask != 0) {
        BSInputEnableManager_EnableUserEvent(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, apSelf->handle, userMask, 0, 3);
    }
    if (otherMask != 0) {
        BSInputEnableManager_EnableOtherEvent(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, apSelf->handle, otherMask, 0, 3);
        Actor_ForceUpdateCachedMovementType(pPlayer_2);
    }
}
}   // namespace ns_GameScript_mem_InputEnableLayer_DisablePlayerControls

// @f4 0x1413d0080  game/script/bindings/BGSInputEnableLayerBindings.cpp:100
namespace ns_GameScript_mem_InputEnableLayer_EnableActivate {
void BSInputEnableManager_EnableOtherEvent(void* manager, uint32_t id, uint32_t a, void* d, uint32_t b);
extern void* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;

// src: reasoned name (forwards the id it is given by reference, with the constants 2 and 3 and its fourth argument,
// to BSInputEnableManager_EnableOtherEvent on the global BSTSingletonSDMBase_pinstanceS_BSInputEnableManager).
void GameScript_mem_InputEnableLayer_EnableActivate(void* apVM, void* auiStackID, const uint32_t* apSelf, void* arg1)
{
    BSInputEnableManager_EnableOtherEvent(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, *apSelf, 2, arg1, UserEvents::SENDER_SCRIPT);
}
}   // namespace ns_GameScript_mem_InputEnableLayer_EnableActivate

// @f4 0x1413d00b0  game/script/bindings/BGSInputEnableLayerBindings.cpp:111
namespace ns_GameScript_mem_InputEnableLayer_EnableVATS {
void BSInputEnableManager_EnableOtherEvent(void* manager, uint32_t id, uint32_t a, void* d, uint32_t b);
extern void* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;

// src: reasoned name (forwards the id it is given by reference, with the constants 16 and 3 and its fourth argument,
// to BSInputEnableManager_EnableOtherEvent on the global BSTSingletonSDMBase_pinstanceS_BSInputEnableManager).
void GameScript_mem_InputEnableLayer_EnableVATS(void* apVM, void* auiStackID, const uint32_t* apSelf, void* arg1)
{
    BSInputEnableManager_EnableOtherEvent(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, *apSelf, 16, arg1, UserEvents::SENDER_SCRIPT);
}
}   // namespace ns_GameScript_mem_InputEnableLayer_EnableVATS

// @f4 0x1413d00e0  game/script/bindings/BGSInputEnableLayerBindings.cpp:122
namespace ns_GameScript_mem_InputEnableLayer_EnableCamSwitch {
void BSInputEnableManager_EnableOtherEvent(void* manager, uint32_t id, uint32_t a, void* d, uint32_t b);
extern void* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;

// src: reasoned name (forwards the id it is given by reference, with the constants 8 and 3 and its fourth argument,
// to BSInputEnableManager_EnableOtherEvent on the global BSTSingletonSDMBase_pinstanceS_BSInputEnableManager).
void GameScript_mem_InputEnableLayer_EnableCamSwitch(void* apVM, void* auiStackID, const uint32_t* apSelf, void* arg1)
{
    BSInputEnableManager_EnableOtherEvent(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, *apSelf, 8, arg1, UserEvents::SENDER_SCRIPT);
}
}   // namespace ns_GameScript_mem_InputEnableLayer_EnableCamSwitch

// @f4 0x1413d0110  game/script/bindings/BGSInputEnableLayerBindings.cpp:133
namespace ns_GameScript_mem_InputEnableLayer_EnableFastTravel {
void BSInputEnableManager_EnableOtherEvent(void* manager, uint32_t id, uint32_t a, void* d, uint32_t b);
extern void* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;

// src: reasoned name (forwards the id it is given by reference, with the constants 4 and 3 and its fourth argument,
// to BSInputEnableManager_EnableOtherEvent on the global BSTSingletonSDMBase_pinstanceS_BSInputEnableManager).
void GameScript_mem_InputEnableLayer_EnableFastTravel(void* apVM, void* auiStackID, const uint32_t* apSelf, void* arg1)
{
    BSInputEnableManager_EnableOtherEvent(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, *apSelf, 4, arg1, UserEvents::SENDER_SCRIPT);
}
}   // namespace ns_GameScript_mem_InputEnableLayer_EnableFastTravel

// @f4 0x1413d0140  game/script/bindings/BGSInputEnableLayerBindings.cpp:144
namespace ns_GameScript_mem_InputEnableLayer_EnableFavorites {
void BSInputEnableManager_EnableOtherEvent(void* manager, uint32_t id, uint32_t a, void* d, uint32_t b);
extern void* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;

// src: reasoned name (forwards the id it is given by reference, with the constants 32 and 3 and its fourth argument,
// to BSInputEnableManager_EnableOtherEvent on the global BSTSingletonSDMBase_pinstanceS_BSInputEnableManager).
void GameScript_mem_InputEnableLayer_EnableFavorites(void* apVM, void* auiStackID, const uint32_t* apSelf, void* arg1)
{
    BSInputEnableManager_EnableOtherEvent(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, *apSelf, 32, arg1, UserEvents::SENDER_SCRIPT);
}
}   // namespace ns_GameScript_mem_InputEnableLayer_EnableFavorites

// @f4 0x1413d0170  game/script/bindings/BGSInputEnableLayerBindings.cpp:155
namespace ns_GameScript_mem_InputEnableLayer_EnableFighting {
void BSInputEnableManager_EnableUserEvent(void* manager, uint32_t id, uint32_t a, void* d, uint32_t b);
extern void* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;

// src: reasoned name (forwards the id it is given by reference, with the constants 64 and 3 and its fourth argument,
// to BSInputEnableManager_EnableUserEvent on the global BSTSingletonSDMBase_pinstanceS_BSInputEnableManager).
void GameScript_mem_InputEnableLayer_EnableFighting(void* apVM, void* auiStackID, const uint32_t* apSelf, void* arg1)
{
    BSInputEnableManager_EnableUserEvent(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, *apSelf, 64, arg1, UserEvents::SENDER_SCRIPT);
}
}   // namespace ns_GameScript_mem_InputEnableLayer_EnableFighting

// @f4 0x1413d01a0  game/script/bindings/BGSInputEnableLayerBindings.cpp:166
namespace ns_GameScript_mem_InputEnableLayer_EnableJournal {
void BSInputEnableManager_EnableOtherEvent(void* manager, uint32_t id, uint32_t a, void* d, uint32_t b);
extern void* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;

// src: reasoned name (forwards the id it is given by reference, with the constants 1 and 3 and its fourth argument,
// to BSInputEnableManager_EnableOtherEvent on the global BSTSingletonSDMBase_pinstanceS_BSInputEnableManager).
void GameScript_mem_InputEnableLayer_EnableJournal(void* apVM, void* auiStackID, const uint32_t* apSelf, void* arg1)
{
    BSInputEnableManager_EnableOtherEvent(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, *apSelf, 1, arg1, UserEvents::SENDER_SCRIPT);
}
}   // namespace ns_GameScript_mem_InputEnableLayer_EnableJournal

// @f4 0x1413d01d0  game/script/bindings/BGSInputEnableLayerBindings.cpp:177
namespace ns_GameScript_mem_InputEnableLayer_EnableJumping {
void BSInputEnableManager_EnableUserEvent(void* manager, uint32_t id, uint32_t a, void* d, uint32_t b);
extern void* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;

// src: reasoned name (forwards the id it is given by reference, with the constants 1024 and 3 and its fourth argument,
// to BSInputEnableManager_EnableUserEvent on the global BSTSingletonSDMBase_pinstanceS_BSInputEnableManager).
void GameScript_mem_InputEnableLayer_EnableJumping(void* apVM, void* auiStackID, const uint32_t* apSelf, void* arg1)
{
    BSInputEnableManager_EnableUserEvent(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, *apSelf, 1024, arg1, UserEvents::SENDER_SCRIPT);
}
}   // namespace ns_GameScript_mem_InputEnableLayer_EnableJumping

// @f4 0x1413d0200  game/script/bindings/BGSInputEnableLayerBindings.cpp:188
namespace ns_GameScript_mem_InputEnableLayer_EnableLooking {
void BSInputEnableManager_EnableUserEvent(void* manager, uint32_t id, uint32_t a, void* d, uint32_t b);
extern void* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;

// src: reasoned name (forwards the id it is given by reference, with the constants 2 and 3 and its fourth argument,
// to BSInputEnableManager_EnableUserEvent on the global BSTSingletonSDMBase_pinstanceS_BSInputEnableManager).
void GameScript_mem_InputEnableLayer_EnableLooking(void* apVM, void* auiStackID, const uint32_t* apSelf, void* arg1)
{
    BSInputEnableManager_EnableUserEvent(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, *apSelf, 2, arg1, UserEvents::SENDER_SCRIPT);
}
}   // namespace ns_GameScript_mem_InputEnableLayer_EnableLooking

// @f4 0x1413d0230  game/script/bindings/BGSInputEnableLayerBindings.cpp:199
namespace ns_GameScript_mem_InputEnableLayer_EnableMenu {
void BSInputEnableManager_EnableUserEvent(void* manager, uint32_t id, uint32_t a, void* d, uint32_t b);
extern void* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;

// src: reasoned name (forwards the id it is given by reference, with the constants 256 and 3 and its fourth argument,
// to BSInputEnableManager_EnableUserEvent on the global BSTSingletonSDMBase_pinstanceS_BSInputEnableManager).
void GameScript_mem_InputEnableLayer_EnableMenu(void* apVM, void* auiStackID, const uint32_t* apSelf, void* arg1)
{
    BSInputEnableManager_EnableUserEvent(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, *apSelf, 256, arg1, UserEvents::SENDER_SCRIPT);
}
}   // namespace ns_GameScript_mem_InputEnableLayer_EnableMenu

// @f4 0x1413d0260  game/script/bindings/BGSInputEnableLayerBindings.cpp:210
namespace ns_GameScript_mem_InputEnableLayer_EnableMovement {
void BSInputEnableManager_EnableUserEvent(void* manager, uint32_t id, uint32_t a, void* d, uint32_t b);
extern void* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;

// src: reasoned name (forwards the id it is given by reference, with the constants 1025 and 3 and its fourth argument,
// to BSInputEnableManager_EnableUserEvent on the global BSTSingletonSDMBase_pinstanceS_BSInputEnableManager).
void GameScript_mem_InputEnableLayer_EnableMovement(void* apVM, void* auiStackID, const uint32_t* apSelf, void* arg1)
{
    BSInputEnableManager_EnableUserEvent(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, *apSelf, 1025, arg1, UserEvents::SENDER_SCRIPT);
}
}   // namespace ns_GameScript_mem_InputEnableLayer_EnableMovement

// @f4 0x1413d0290  game/script/bindings/BGSInputEnableLayerBindings.cpp:221
namespace ns_GameScript_mem_InputEnableLayer_EnableRunning {
struct Arg2;

struct Arg2
{
	unsigned int u0;
};

extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;
extern unsigned __int64 pPlayer_2;
void BSInputEnableManager_EnableOtherEvent(unsigned __int64, unsigned int, unsigned int, unsigned __int64, unsigned int);
void Actor_ForceUpdateCachedMovementType(unsigned __int64);

void GameScript_mem_InputEnableLayer_EnableRunning(void*, void*, Arg2* apSelf, unsigned __int64 arg1)
{
	unsigned int v0 = apSelf->u0;
	BSInputEnableManager_EnableOtherEvent(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, v0, 0x100, arg1, UserEvents::SENDER_SCRIPT);
	Actor_ForceUpdateCachedMovementType(pPlayer_2);
}
}   // namespace ns_GameScript_mem_InputEnableLayer_EnableRunning

// @f4 0x1413d02d0  game/script/bindings/BGSInputEnableLayerBindings.cpp:233
namespace ns_GameScript_mem_InputEnableLayer_EnableSprinting {
struct Arg2;

struct Arg2
{
	unsigned int u0;
};

extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;
extern unsigned __int64 pPlayer_2;
void BSInputEnableManager_EnableOtherEvent(unsigned __int64, unsigned int, unsigned int, unsigned __int64, unsigned int);
void Actor_ForceUpdateCachedMovementType(unsigned __int64);

void GameScript_mem_InputEnableLayer_EnableSprinting(void*, void*, Arg2* apSelf, unsigned __int64 arg1)
{
	unsigned int v0 = apSelf->u0;
	BSInputEnableManager_EnableOtherEvent(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, v0, 0x400, arg1, UserEvents::SENDER_SCRIPT);
	Actor_ForceUpdateCachedMovementType(pPlayer_2);
}
}   // namespace ns_GameScript_mem_InputEnableLayer_EnableSprinting

// @f4 0x1413d0310  game/script/bindings/BGSInputEnableLayerBindings.cpp:245
namespace ns_GameScript_mem_InputEnableLayer_EnableZKey {
void BSInputEnableManager_EnableOtherEvent(void* manager, uint32_t id, uint32_t a, void* d, uint32_t b);
extern void* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;

// src: reasoned name (forwards the id it is given by reference, with the constants 128 and 3 and its fourth argument,
// to BSInputEnableManager_EnableOtherEvent on the global BSTSingletonSDMBase_pinstanceS_BSInputEnableManager).
void GameScript_mem_InputEnableLayer_EnableZKey(void* apVM, void* auiStackID, const uint32_t* apSelf, void* arg1)
{
    BSInputEnableManager_EnableOtherEvent(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, *apSelf, 128, arg1, UserEvents::SENDER_SCRIPT);
}
}   // namespace ns_GameScript_mem_InputEnableLayer_EnableZKey

// @f4 0x1413d0340  game/script/bindings/BGSInputEnableLayerBindings.cpp:266
namespace ns_GameScript_mem_InputEnableLayer_EnablePlayerControls {
struct Manager;
struct Target;

extern Manager* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;
extern Target* pPlayer_2;

void BSInputEnableManager_EnableUserEvent(Manager* manager, uint32_t id, uint32_t flags, bool enable, uint32_t mode);
void BSInputEnableManager_EnableOtherEvent(Manager* manager, uint32_t id, uint32_t flags, bool enable, uint32_t mode);
void Actor_ForceUpdateCachedMovementType(Target* target);

void GameScript_mem_InputEnableLayer_EnablePlayerControls(void* apVM, void* auiStackID, const uint32_t* apSelf, bool arg1, bool arg2, bool arg3, bool arg4, bool arg5, bool arg6,
                   bool arg7, bool arg8, bool arg9, bool arg10, bool arg11)
{
    uint32_t setFlags = 0;
    uint32_t clearFlags = 0;
    if (arg1) setFlags = 0x401;
    if (arg2) setFlags |= 0x40;
    if (arg3) clearFlags = 8;
    if (arg4) setFlags |= 2;
    if (arg5) setFlags |= 0x80;
    if (arg6) setFlags |= 0x100;
    if (arg7) clearFlags |= 2;
    if (arg8) clearFlags |= 1;
    if (arg9) clearFlags |= 0x10;
    if (arg10) clearFlags |= 0x20;
    if (arg11) clearFlags |= 0x100;
    if (setFlags)
        BSInputEnableManager_EnableUserEvent(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, *apSelf, setFlags, true, UserEvents::SENDER_SCRIPT);
    if (clearFlags)
    {
        BSInputEnableManager_EnableOtherEvent(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, *apSelf, clearFlags, true, UserEvents::SENDER_SCRIPT);
        Actor_ForceUpdateCachedMovementType(pPlayer_2);
    }
}
}   // namespace ns_GameScript_mem_InputEnableLayer_EnablePlayerControls

// @f4 0x1413d0440  game/script/bindings/BGSInputEnableLayerBindings.cpp:299
void BSInputEnableManager_EnableUserEvent(void* manager, uint32_t id, uint32_t a, void* d, uint32_t b);
extern void* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;

// src: reasoned name (forwards the id it is given by reference, with the constants 128 and 3 and its fourth argument,
// to BSInputEnableManager_EnableUserEvent on the global BSTSingletonSDMBase_pinstanceS_BSInputEnableManager).
void GameScript_mem_InputEnableLayer_EnableSneaking(void* unused1, void* unused2, const uint32_t* id, void* extra)
{
    BSInputEnableManager_EnableUserEvent(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, *id, 128, extra, UserEvents::SENDER_SCRIPT);
}

// @f4 0x1413d0470  game/script/bindings/BGSInputEnableLayerBindings.cpp:309
namespace ns_GameScript_mem_InputEnableLayer_IsActivateEnabled {
extern void* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;
void BSInputEnableManager_OtherEventEnabled_2(void*, unsigned, unsigned);

void GameScript_mem_InputEnableLayer_IsActivateEnabled(void*, void*, const unsigned* apSelf)
{
    BSInputEnableManager_OtherEventEnabled_2(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, *apSelf, 2);
}
}   // namespace ns_GameScript_mem_InputEnableLayer_IsActivateEnabled

// @f4 0x1413d0490  game/script/bindings/BGSInputEnableLayerBindings.cpp:319
namespace ns_GameScript_mem_InputEnableLayer_IsVATSEnabled {
extern void* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;
void BSInputEnableManager_OtherEventEnabled_2(void*, unsigned, unsigned);

void GameScript_mem_InputEnableLayer_IsVATSEnabled(void*, void*, const unsigned* apSelf)
{
    BSInputEnableManager_OtherEventEnabled_2(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, *apSelf, 0x10);
}
}   // namespace ns_GameScript_mem_InputEnableLayer_IsVATSEnabled

// @f4 0x1413d04b0  game/script/bindings/BGSInputEnableLayerBindings.cpp:329
namespace ns_GameScript_mem_InputEnableLayer_IsCamSwitchEnabled {
extern void* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;
void BSInputEnableManager_OtherEventEnabled_2(void*, unsigned, unsigned);

void GameScript_mem_InputEnableLayer_IsCamSwitchEnabled(void*, void*, const unsigned* apSelf)
{
    BSInputEnableManager_OtherEventEnabled_2(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, *apSelf, 8);
}
}   // namespace ns_GameScript_mem_InputEnableLayer_IsCamSwitchEnabled

// @f4 0x1413d04d0  game/script/bindings/BGSInputEnableLayerBindings.cpp:339
namespace ns_GameScript_mem_InputEnableLayer_IsFastTravelEnabled {
extern void* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;
void BSInputEnableManager_OtherEventEnabled_2(void*, unsigned, unsigned);

void GameScript_mem_InputEnableLayer_IsFastTravelEnabled(void*, void*, const unsigned* apSelf)
{
    BSInputEnableManager_OtherEventEnabled_2(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, *apSelf, 4);
}
}   // namespace ns_GameScript_mem_InputEnableLayer_IsFastTravelEnabled

// @f4 0x1413d04f0  game/script/bindings/BGSInputEnableLayerBindings.cpp:349
namespace ns_GameScript_mem_InputEnableLayer_IsFavoritesEnabled {
extern void* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;
void BSInputEnableManager_OtherEventEnabled_2(void*, unsigned, unsigned);

void GameScript_mem_InputEnableLayer_IsFavoritesEnabled(void*, void*, const unsigned* apSelf)
{
    BSInputEnableManager_OtherEventEnabled_2(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, *apSelf, 0x20);
}
}   // namespace ns_GameScript_mem_InputEnableLayer_IsFavoritesEnabled

// @f4 0x1413d0510  game/script/bindings/BGSInputEnableLayerBindings.cpp:359
namespace ns_GameScript_mem_InputEnableLayer_IsFightingEnabled {
extern void* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;
void BSInputEnableManager_UserEventEnabled_2(void*, unsigned, unsigned);

void GameScript_mem_InputEnableLayer_IsFightingEnabled(void*, void*, const unsigned* apSelf)
{
    BSInputEnableManager_UserEventEnabled_2(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, *apSelf, 0x40);
}
}   // namespace ns_GameScript_mem_InputEnableLayer_IsFightingEnabled

// @f4 0x1413d0530  game/script/bindings/BGSInputEnableLayerBindings.cpp:369
namespace ns_GameScript_mem_InputEnableLayer_IsJournalEnabled {
extern void* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;
void BSInputEnableManager_OtherEventEnabled_2(void*, unsigned, unsigned);

void GameScript_mem_InputEnableLayer_IsJournalEnabled(void*, void*, const unsigned* apSelf)
{
    BSInputEnableManager_OtherEventEnabled_2(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, *apSelf, 1);
}
}   // namespace ns_GameScript_mem_InputEnableLayer_IsJournalEnabled

// @f4 0x1413d0550  game/script/bindings/BGSInputEnableLayerBindings.cpp:380
namespace ns_GameScript_mem_InputEnableLayer_IsJumpingEnabled {
extern void* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;
void BSInputEnableManager_UserEventEnabled_2(void*, unsigned, unsigned);

void GameScript_mem_InputEnableLayer_IsJumpingEnabled(void*, void*, const unsigned* apSelf)
{
    BSInputEnableManager_UserEventEnabled_2(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, *apSelf, 0x400);
}
}   // namespace ns_GameScript_mem_InputEnableLayer_IsJumpingEnabled

// @f4 0x1413d0570  game/script/bindings/BGSInputEnableLayerBindings.cpp:390
namespace ns_GameScript_mem_InputEnableLayer_IsLookingEnabled {
extern void* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;
void BSInputEnableManager_UserEventEnabled_2(void*, unsigned, unsigned);

void GameScript_mem_InputEnableLayer_IsLookingEnabled(void*, void*, const unsigned* apSelf)
{
    BSInputEnableManager_UserEventEnabled_2(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, *apSelf, 2);
}
}   // namespace ns_GameScript_mem_InputEnableLayer_IsLookingEnabled

// @f4 0x1413d0590  game/script/bindings/BGSInputEnableLayerBindings.cpp:400
namespace ns_GameScript_mem_InputEnableLayer_IsMenuEnabled {
extern void* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;
void BSInputEnableManager_UserEventEnabled_2(void*, unsigned, unsigned);

void GameScript_mem_InputEnableLayer_IsMenuEnabled(void*, void*, const unsigned* apSelf)
{
    BSInputEnableManager_UserEventEnabled_2(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, *apSelf, 0x100);
}
}   // namespace ns_GameScript_mem_InputEnableLayer_IsMenuEnabled

// @f4 0x1413d05b0  game/script/bindings/BGSInputEnableLayerBindings.cpp:410
namespace ns_GameScript_mem_InputEnableLayer_IsMovementEnabled {
struct Arg2;

struct Arg2
{
	unsigned int u0;
};

extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;
unsigned char BSInputEnableManager_UserEventEnabled_2(unsigned __int64, unsigned int, unsigned int);

unsigned char GameScript_mem_InputEnableLayer_IsMovementEnabled(void*, void*, Arg2* apSelf)
{
	unsigned char userEventEnabled = BSInputEnableManager_UserEventEnabled_2(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, apSelf->u0, 1);
	if ((unsigned char)userEventEnabled)
	{
	unsigned char userEventEnabled2 = BSInputEnableManager_UserEventEnabled_2(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, apSelf->u0, 0x400);
	unsigned __int64 v0 = userEventEnabled2;
	if ((unsigned char)v0)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace ns_GameScript_mem_InputEnableLayer_IsMovementEnabled

// @f4 0x1413d0600  game/script/bindings/BGSInputEnableLayerBindings.cpp:420
namespace ns_GameScript_mem_InputEnableLayer_IsRunningEnabled {
extern void* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;
void BSInputEnableManager_OtherEventEnabled_2(void*, unsigned, unsigned);

void GameScript_mem_InputEnableLayer_IsRunningEnabled(void*, void*, const unsigned* apSelf)
{
    BSInputEnableManager_OtherEventEnabled_2(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, *apSelf, 0x100);
}
}   // namespace ns_GameScript_mem_InputEnableLayer_IsRunningEnabled

// @f4 0x1413d0620  game/script/bindings/BGSInputEnableLayerBindings.cpp:430
namespace ns_GameScript_mem_InputEnableLayer_IsSprintingEnabled {
extern void* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;
void BSInputEnableManager_OtherEventEnabled_2(void*, unsigned, unsigned);

void GameScript_mem_InputEnableLayer_IsSprintingEnabled(void*, void*, const unsigned* apSelf)
{
    BSInputEnableManager_OtherEventEnabled_2(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, *apSelf, 0x400);
}
}   // namespace ns_GameScript_mem_InputEnableLayer_IsSprintingEnabled

// @f4 0x1413d0640  game/script/bindings/BGSInputEnableLayerBindings.cpp:440
namespace ns_GameScript_mem_InputEnableLayer_IsZKeyEnabled {
extern void* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;
void BSInputEnableManager_OtherEventEnabled_2(void*, unsigned, unsigned);

void GameScript_mem_InputEnableLayer_IsZKeyEnabled(void*, void*, const unsigned* apSelf)
{
    BSInputEnableManager_OtherEventEnabled_2(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, *apSelf, 0x80);
}
}   // namespace ns_GameScript_mem_InputEnableLayer_IsZKeyEnabled

// @f4 0x1413d0660  game/script/bindings/BGSInputEnableLayerBindings.cpp:450
namespace ns_GameScript_mem_InputEnableLayer_IsSneakingEnabled {
extern void* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;
void BSInputEnableManager_UserEventEnabled_2(void*, unsigned, unsigned);

void GameScript_mem_InputEnableLayer_IsSneakingEnabled(void*, void*, const unsigned* apSelf)
{
    BSInputEnableManager_UserEventEnabled_2(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, *apSelf, 0x80);
}
}   // namespace ns_GameScript_mem_InputEnableLayer_IsSneakingEnabled

// @f4 0x1413d0680  game/script/bindings/BGSInputEnableLayerBindings.cpp:460
// src: STRING "InputEnableLayer" (the script object type name it passes); reasoned name. It forwards the type id 0xA4 and
// that name to virtual slot 7 of the object held at offset 0 (a script type registration shape).
void GameScript_BindBSInputEnableLayerTypeToScript(void** owner)
{
    void* vm = *owner;
    typedef void (*Fn)(void*, uint32_t, const char*);
    (*reinterpret_cast<Fn**>(vm))[7](vm, 0xA4, "InputEnableLayer");
}

// @f4 0x1413d06a0  game/script/bindings/BGSInputEnableLayerBindings.cpp:467
namespace ns_GameScript_BindBSInputEnableLayerToScript {

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence; // 2 once the memory manager is initialised
extern __declspec(thread) int32_t etMemContextS; // allocation context of the current thread

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

inline void* AllocateScriptMemory(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

// Saves the thread's allocation context on entry and puts it back on exit.
struct AllocationContext
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }
    void Leave() { etMemContextS = previous; }
};

// Type descriptor of a script value: a primitive kind, or a pointer to a complex type.
struct ScriptType
{
    enum Kind
    {
        kNone = 0,
        kString = 2,
        kInteger = 3,
        kFloat = 4,
        kBoolean = 5
    };

    struct Primitive
    {
        uint32_t kind;
        uint32_t detail;
    };

    union
    {
        uint64_t encoding;
        Primitive primitive;
    };

    explicit ScriptType(Kind kind) : encoding(0) { primitive.kind = kind; }
    ScriptType& operator=(const ScriptType& other)
    {
        encoding = other.encoding;
        return *this;
    }
};

struct ScriptParameter
{
    const char* name;
    ScriptType type;
};

typedef void (*NativeCallback)();

// Layout of BSScript::NF_util::NativeFunctionBase followed by the callback of the NativeFunction classes.
struct NativeFunction
{
    const void* dispatch;
    uint32_t references;
    const char* name;
    const char* scriptClass;
    const char* stateName;
    ScriptType returnType;
    ScriptParameter* parameters;
    uint16_t parameterCount;
    uint16_t parameterCapacity;
    uint32_t parameterFlags;
    bool isStatic;
    bool isCallableFromTasklets;
    bool isLatent;
    uint32_t userFlags;
    const char* documentation;
    NativeCallback callback;
};

struct IVirtualMachine
{
    virtual void Method00();
    virtual void Method01();
    virtual void Method02();
    virtual void Method03();
    virtual void Method04();
    virtual void Method05();
    virtual void Method06();
    virtual void Method07();
    virtual void Method08();
    virtual void Method09();
    virtual void Method10();
    virtual void Method11();
    virtual void Method12();
    virtual void Method13();
    virtual void Method14();
    virtual void Method15();
    virtual void Method16();
    virtual void Method17();
    virtual void Method18();
    virtual void Method19();
    virtual void Method20();
    virtual void Method21();
    virtual void Method22();
    virtual void Method23();
    virtual void Method24();
    virtual void Method25();
    virtual void Method26();
    virtual void BindNativeMethod(NativeFunction* function);
    virtual void Method28();
    virtual void SetCallableFromTasklets(const char* scriptClass, const char* name, bool callable);
};

struct BSInputEnableLayer;
struct StaticFunctionTag;
extern const void* const BSScript_NativeFunction0_BSInputEnableLayer_void_vftable[];
extern const void* const BSScript_NativeFunction1_BSInputEnableLayer_void_bool_vftable[];
extern const void* const BSScript_NativeFunction0_BSInputEnableLayer_bool_vftable[];

void MemoryManager_UpdateInitState(MemoryManager*, int32_t*);
void* MemoryManager_Allocate(MemoryManager*, size_t, uint32_t, bool);
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(NativeFunction*, const char*, const char*, bool isStatic, uint32_t parameterCount);
NativeFunction* BSScript_NativeFunction0_ctor_StaticFunctionTag(NativeFunction*, const char*, const char*, NativeCallback, IVirtualMachine*&);
NativeFunction* BSScript_NativeFunction11_ctor_BSInputEnableLayer(NativeFunction*, const char*, const char*, NativeCallback, IVirtualMachine*&);

BSInputEnableLayer* GameScript_st_InputEnableLayer_Create(IVirtualMachine*, uint32_t, StaticFunctionTag*);
void GameScript_mem_InputEnableLayer_Delete(IVirtualMachine*, uint32_t, BSInputEnableLayer*);
void GameScript_mem_InputEnableLayer_DisablePlayerControls(IVirtualMachine*, uint32_t, BSInputEnableLayer*, bool, bool, bool, bool, bool, bool, bool, bool, bool, bool, bool);
void GameScript_mem_InputEnableLayer_EnableActivate(IVirtualMachine*, uint32_t, BSInputEnableLayer*, bool);
void GameScript_mem_InputEnableLayer_EnableVATS(IVirtualMachine*, uint32_t, BSInputEnableLayer*, bool);
void GameScript_mem_InputEnableLayer_EnableCamSwitch(IVirtualMachine*, uint32_t, BSInputEnableLayer*, bool);
void GameScript_mem_InputEnableLayer_EnableFastTravel(IVirtualMachine*, uint32_t, BSInputEnableLayer*, bool);
void GameScript_mem_InputEnableLayer_EnableFavorites(IVirtualMachine*, uint32_t, BSInputEnableLayer*, bool);
void GameScript_mem_InputEnableLayer_EnableFighting(IVirtualMachine*, uint32_t, BSInputEnableLayer*, bool);
void GameScript_mem_InputEnableLayer_EnableJournal(IVirtualMachine*, uint32_t, BSInputEnableLayer*, bool);
void GameScript_mem_InputEnableLayer_EnableJumping(IVirtualMachine*, uint32_t, BSInputEnableLayer*, bool);
void GameScript_mem_InputEnableLayer_EnableLooking(IVirtualMachine*, uint32_t, BSInputEnableLayer*, bool);
void GameScript_mem_InputEnableLayer_EnableMenu(IVirtualMachine*, uint32_t, BSInputEnableLayer*, bool);
void GameScript_mem_InputEnableLayer_EnableMovement(IVirtualMachine*, uint32_t, BSInputEnableLayer*, bool);
void GameScript_mem_InputEnableLayer_EnableRunning(IVirtualMachine*, uint32_t, BSInputEnableLayer*, bool);
void GameScript_mem_InputEnableLayer_EnableSprinting(IVirtualMachine*, uint32_t, BSInputEnableLayer*, bool);
void GameScript_mem_InputEnableLayer_EnableZKey(IVirtualMachine*, uint32_t, BSInputEnableLayer*, bool);
void GameScript_mem_InputEnableLayer_EnablePlayerControls(IVirtualMachine*, uint32_t, BSInputEnableLayer*, bool, bool, bool, bool, bool, bool, bool, bool, bool, bool, bool);
void GameScript_mem_InputEnableLayer_EnableSneaking(IVirtualMachine*, uint32_t, BSInputEnableLayer*, bool);
bool GameScript_mem_InputEnableLayer_IsActivateEnabled(IVirtualMachine*, uint32_t, BSInputEnableLayer*);
bool GameScript_mem_InputEnableLayer_IsVATSEnabled(IVirtualMachine*, uint32_t, BSInputEnableLayer*);
bool GameScript_mem_InputEnableLayer_IsCamSwitchEnabled(IVirtualMachine*, uint32_t, BSInputEnableLayer*);
bool GameScript_mem_InputEnableLayer_IsFastTravelEnabled(IVirtualMachine*, uint32_t, BSInputEnableLayer*);
bool GameScript_mem_InputEnableLayer_IsFavoritesEnabled(IVirtualMachine*, uint32_t, BSInputEnableLayer*);
bool GameScript_mem_InputEnableLayer_IsFightingEnabled(IVirtualMachine*, uint32_t, BSInputEnableLayer*);
bool GameScript_mem_InputEnableLayer_IsJournalEnabled(IVirtualMachine*, uint32_t, BSInputEnableLayer*);
bool GameScript_mem_InputEnableLayer_IsJumpingEnabled(IVirtualMachine*, uint32_t, BSInputEnableLayer*);
bool GameScript_mem_InputEnableLayer_IsLookingEnabled(IVirtualMachine*, uint32_t, BSInputEnableLayer*);
bool GameScript_mem_InputEnableLayer_IsMenuEnabled(IVirtualMachine*, uint32_t, BSInputEnableLayer*);
bool GameScript_mem_InputEnableLayer_IsMovementEnabled(IVirtualMachine*, uint32_t, BSInputEnableLayer*);
bool GameScript_mem_InputEnableLayer_IsRunningEnabled(IVirtualMachine*, uint32_t, BSInputEnableLayer*);
bool GameScript_mem_InputEnableLayer_IsSprintingEnabled(IVirtualMachine*, uint32_t, BSInputEnableLayer*);
bool GameScript_mem_InputEnableLayer_IsZKeyEnabled(IVirtualMachine*, uint32_t, BSInputEnableLayer*);
bool GameScript_mem_InputEnableLayer_IsSneakingEnabled(IVirtualMachine*, uint32_t, BSInputEnableLayer*);
void GameScript_BindBSInputEnableLayerToScript_mem_InputEnableLayer_Reset_InputEnableLayer_Reset(IVirtualMachine*, uint32_t, BSInputEnableLayer*);

inline NativeFunction* ConstructFunction0(NativeFunction* function, const char* name, const char* scriptClass,
                                          NativeCallback callback, const void* dispatch, ScriptType::Kind result)
{
    BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(function, name, scriptClass, false, 0);
    function->dispatch = dispatch;
    function->callback = callback;
    AllocationContext context;
    context.Enter(0x12);
    function->returnType = ScriptType(result);
    context.Leave();
    return function;
}

inline NativeFunction* ConstructFunction1(NativeFunction* function, const char* name, const char* scriptClass,
                                          NativeCallback callback, const void* dispatch, ScriptType::Kind result,
                                          ScriptType::Kind first)
{
    BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(function, name, scriptClass, false, 1);
    function->dispatch = dispatch;
    function->callback = callback;
    AllocationContext context;
    context.Enter(0x12);
    function->returnType = ScriptType(result);
    function->parameters[0].type = ScriptType(first);
    context.Leave();
    return function;
}

inline NativeFunction* NewFunction0(const char* name, const char* scriptClass, NativeCallback callback,
                                    const void* dispatch, ScriptType::Kind result)
{
    NativeFunction* function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
    return function ? ConstructFunction0(function, name, scriptClass, callback, dispatch, result) : 0;
}

inline NativeFunction* NewFunction1(const char* name, const char* scriptClass, NativeCallback callback,
                                    const void* dispatch, ScriptType::Kind result, ScriptType::Kind first)
{
    NativeFunction* function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
    return function ? ConstructFunction1(function, name, scriptClass, callback, dispatch, result, first) : 0;
}

typedef NativeFunction* (*ObjectFunctionConstructor)(NativeFunction* function, const char* name,
                                                     const char* scriptClass, NativeCallback callback,
                                                     IVirtualMachine*& machine);

inline NativeFunction* NewObjectFunction(ObjectFunctionConstructor construct, const char* name,
                                         const char* scriptClass, NativeCallback callback, IVirtualMachine*& machine)
{
    NativeFunction* function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
    return function ? construct(function, name, scriptClass, callback, machine) : 0;
}

void GameScript_BindBSInputEnableLayerToScript(IVirtualMachine*& apVM)
{
    AllocationContext context;
    context.Enter(0x17);
    apVM->BindNativeMethod(NewObjectFunction(BSScript_NativeFunction0_ctor_StaticFunctionTag, "Create", "InputEnableLayer", reinterpret_cast<NativeCallback>(GameScript_st_InputEnableLayer_Create), apVM));
    apVM->BindNativeMethod(NewFunction0("Delete", "InputEnableLayer", reinterpret_cast<NativeCallback>(GameScript_mem_InputEnableLayer_Delete), BSScript_NativeFunction0_BSInputEnableLayer_void_vftable, ScriptType::kNone));
    apVM->BindNativeMethod(NewObjectFunction(BSScript_NativeFunction11_ctor_BSInputEnableLayer, "DisablePlayerControls", "InputEnableLayer", reinterpret_cast<NativeCallback>(GameScript_mem_InputEnableLayer_DisablePlayerControls), apVM));
    apVM->BindNativeMethod(NewFunction1("EnableActivate", "InputEnableLayer", reinterpret_cast<NativeCallback>(GameScript_mem_InputEnableLayer_EnableActivate), BSScript_NativeFunction1_BSInputEnableLayer_void_bool_vftable, ScriptType::kNone, ScriptType::kBoolean));
    apVM->BindNativeMethod(NewFunction1("EnableVATS", "InputEnableLayer", reinterpret_cast<NativeCallback>(GameScript_mem_InputEnableLayer_EnableVATS), BSScript_NativeFunction1_BSInputEnableLayer_void_bool_vftable, ScriptType::kNone, ScriptType::kBoolean));
    apVM->BindNativeMethod(NewFunction1("EnableCamSwitch", "InputEnableLayer", reinterpret_cast<NativeCallback>(GameScript_mem_InputEnableLayer_EnableCamSwitch), BSScript_NativeFunction1_BSInputEnableLayer_void_bool_vftable, ScriptType::kNone, ScriptType::kBoolean));
    apVM->BindNativeMethod(NewFunction1("EnableFastTravel", "InputEnableLayer", reinterpret_cast<NativeCallback>(GameScript_mem_InputEnableLayer_EnableFastTravel), BSScript_NativeFunction1_BSInputEnableLayer_void_bool_vftable, ScriptType::kNone, ScriptType::kBoolean));
    apVM->BindNativeMethod(NewFunction1("EnableFavorites", "InputEnableLayer", reinterpret_cast<NativeCallback>(GameScript_mem_InputEnableLayer_EnableFavorites), BSScript_NativeFunction1_BSInputEnableLayer_void_bool_vftable, ScriptType::kNone, ScriptType::kBoolean));
    apVM->BindNativeMethod(NewFunction1("EnableFighting", "InputEnableLayer", reinterpret_cast<NativeCallback>(GameScript_mem_InputEnableLayer_EnableFighting), BSScript_NativeFunction1_BSInputEnableLayer_void_bool_vftable, ScriptType::kNone, ScriptType::kBoolean));
    apVM->BindNativeMethod(NewFunction1("EnableJournal", "InputEnableLayer", reinterpret_cast<NativeCallback>(GameScript_mem_InputEnableLayer_EnableJournal), BSScript_NativeFunction1_BSInputEnableLayer_void_bool_vftable, ScriptType::kNone, ScriptType::kBoolean));
    apVM->BindNativeMethod(NewFunction1("EnableJumping", "InputEnableLayer", reinterpret_cast<NativeCallback>(GameScript_mem_InputEnableLayer_EnableJumping), BSScript_NativeFunction1_BSInputEnableLayer_void_bool_vftable, ScriptType::kNone, ScriptType::kBoolean));
    apVM->BindNativeMethod(NewFunction1("EnableLooking", "InputEnableLayer", reinterpret_cast<NativeCallback>(GameScript_mem_InputEnableLayer_EnableLooking), BSScript_NativeFunction1_BSInputEnableLayer_void_bool_vftable, ScriptType::kNone, ScriptType::kBoolean));
    apVM->BindNativeMethod(NewFunction1("EnableMenu", "InputEnableLayer", reinterpret_cast<NativeCallback>(GameScript_mem_InputEnableLayer_EnableMenu), BSScript_NativeFunction1_BSInputEnableLayer_void_bool_vftable, ScriptType::kNone, ScriptType::kBoolean));
    apVM->BindNativeMethod(NewFunction1("EnableMovement", "InputEnableLayer", reinterpret_cast<NativeCallback>(GameScript_mem_InputEnableLayer_EnableMovement), BSScript_NativeFunction1_BSInputEnableLayer_void_bool_vftable, ScriptType::kNone, ScriptType::kBoolean));
    apVM->BindNativeMethod(NewFunction1("EnableRunning", "InputEnableLayer", reinterpret_cast<NativeCallback>(GameScript_mem_InputEnableLayer_EnableRunning), BSScript_NativeFunction1_BSInputEnableLayer_void_bool_vftable, ScriptType::kNone, ScriptType::kBoolean));
    apVM->BindNativeMethod(NewFunction1("EnableSprinting", "InputEnableLayer", reinterpret_cast<NativeCallback>(GameScript_mem_InputEnableLayer_EnableSprinting), BSScript_NativeFunction1_BSInputEnableLayer_void_bool_vftable, ScriptType::kNone, ScriptType::kBoolean));
    apVM->BindNativeMethod(NewFunction1("EnableZKey", "InputEnableLayer", reinterpret_cast<NativeCallback>(GameScript_mem_InputEnableLayer_EnableZKey), BSScript_NativeFunction1_BSInputEnableLayer_void_bool_vftable, ScriptType::kNone, ScriptType::kBoolean));
    apVM->BindNativeMethod(NewObjectFunction(BSScript_NativeFunction11_ctor_BSInputEnableLayer, "EnablePlayerControls", "InputEnableLayer", reinterpret_cast<NativeCallback>(GameScript_mem_InputEnableLayer_EnablePlayerControls), apVM));
    apVM->BindNativeMethod(NewFunction1("EnableSneaking", "InputEnableLayer", reinterpret_cast<NativeCallback>(GameScript_mem_InputEnableLayer_EnableSneaking), BSScript_NativeFunction1_BSInputEnableLayer_void_bool_vftable, ScriptType::kNone, ScriptType::kBoolean));
    apVM->BindNativeMethod(NewFunction0("IsActivateEnabled", "InputEnableLayer", reinterpret_cast<NativeCallback>(GameScript_mem_InputEnableLayer_IsActivateEnabled), BSScript_NativeFunction0_BSInputEnableLayer_bool_vftable, ScriptType::kBoolean));
    apVM->BindNativeMethod(NewFunction0("IsVATSEnabled", "InputEnableLayer", reinterpret_cast<NativeCallback>(GameScript_mem_InputEnableLayer_IsVATSEnabled), BSScript_NativeFunction0_BSInputEnableLayer_bool_vftable, ScriptType::kBoolean));
    apVM->BindNativeMethod(NewFunction0("IsCamSwitchEnabled", "InputEnableLayer", reinterpret_cast<NativeCallback>(GameScript_mem_InputEnableLayer_IsCamSwitchEnabled), BSScript_NativeFunction0_BSInputEnableLayer_bool_vftable, ScriptType::kBoolean));
    apVM->BindNativeMethod(NewFunction0("IsFastTravelEnabled", "InputEnableLayer", reinterpret_cast<NativeCallback>(GameScript_mem_InputEnableLayer_IsFastTravelEnabled), BSScript_NativeFunction0_BSInputEnableLayer_bool_vftable, ScriptType::kBoolean));
    apVM->BindNativeMethod(NewFunction0("IsFavoritesEnabled", "InputEnableLayer", reinterpret_cast<NativeCallback>(GameScript_mem_InputEnableLayer_IsFavoritesEnabled), BSScript_NativeFunction0_BSInputEnableLayer_bool_vftable, ScriptType::kBoolean));
    apVM->BindNativeMethod(NewFunction0("IsFightingEnabled", "InputEnableLayer", reinterpret_cast<NativeCallback>(GameScript_mem_InputEnableLayer_IsFightingEnabled), BSScript_NativeFunction0_BSInputEnableLayer_bool_vftable, ScriptType::kBoolean));
    apVM->BindNativeMethod(NewFunction0("IsJournalEnabled", "InputEnableLayer", reinterpret_cast<NativeCallback>(GameScript_mem_InputEnableLayer_IsJournalEnabled), BSScript_NativeFunction0_BSInputEnableLayer_bool_vftable, ScriptType::kBoolean));
    apVM->BindNativeMethod(NewFunction0("IsJumpingEnabled", "InputEnableLayer", reinterpret_cast<NativeCallback>(GameScript_mem_InputEnableLayer_IsJumpingEnabled), BSScript_NativeFunction0_BSInputEnableLayer_bool_vftable, ScriptType::kBoolean));
    apVM->BindNativeMethod(NewFunction0("IsLookingEnabled", "InputEnableLayer", reinterpret_cast<NativeCallback>(GameScript_mem_InputEnableLayer_IsLookingEnabled), BSScript_NativeFunction0_BSInputEnableLayer_bool_vftable, ScriptType::kBoolean));
    apVM->BindNativeMethod(NewFunction0("IsMenuEnabled", "InputEnableLayer", reinterpret_cast<NativeCallback>(GameScript_mem_InputEnableLayer_IsMenuEnabled), BSScript_NativeFunction0_BSInputEnableLayer_bool_vftable, ScriptType::kBoolean));
    apVM->BindNativeMethod(NewFunction0("IsMovementEnabled", "InputEnableLayer", reinterpret_cast<NativeCallback>(GameScript_mem_InputEnableLayer_IsMovementEnabled), BSScript_NativeFunction0_BSInputEnableLayer_bool_vftable, ScriptType::kBoolean));
    apVM->BindNativeMethod(NewFunction0("IsRunningEnabled", "InputEnableLayer", reinterpret_cast<NativeCallback>(GameScript_mem_InputEnableLayer_IsRunningEnabled), BSScript_NativeFunction0_BSInputEnableLayer_bool_vftable, ScriptType::kBoolean));
    apVM->BindNativeMethod(NewFunction0("IsSprintingEnabled", "InputEnableLayer", reinterpret_cast<NativeCallback>(GameScript_mem_InputEnableLayer_IsSprintingEnabled), BSScript_NativeFunction0_BSInputEnableLayer_bool_vftable, ScriptType::kBoolean));
    apVM->BindNativeMethod(NewFunction0("IsZKeyEnabled", "InputEnableLayer", reinterpret_cast<NativeCallback>(GameScript_mem_InputEnableLayer_IsZKeyEnabled), BSScript_NativeFunction0_BSInputEnableLayer_bool_vftable, ScriptType::kBoolean));
    apVM->BindNativeMethod(NewFunction0("IsSneakingEnabled", "InputEnableLayer", reinterpret_cast<NativeCallback>(GameScript_mem_InputEnableLayer_IsSneakingEnabled), BSScript_NativeFunction0_BSInputEnableLayer_bool_vftable, ScriptType::kBoolean));
    apVM->BindNativeMethod(NewFunction0("Reset", "InputEnableLayer", reinterpret_cast<NativeCallback>(GameScript_BindBSInputEnableLayerToScript_mem_InputEnableLayer_Reset_InputEnableLayer_Reset), BSScript_NativeFunction0_BSInputEnableLayer_void_vftable, ScriptType::kNone));
    context.Leave();
}
}   // namespace ns_GameScript_BindBSInputEnableLayerToScript

// @f4 0x1413d1c40  game/script/bindings/BGSInputEnableLayerBindings.cpp:503
namespace ns_GameScript_BindBSInputEnableLayerToScript_mem_InputEnableLayer_Reset_InputEnableLayer_Reset {
extern void* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;
void BSInputEnableManager_ResetLayer(void*, unsigned);

void GameScript_BindBSInputEnableLayerToScript_mem_InputEnableLayer_Reset_InputEnableLayer_Reset(void*, void*, const unsigned* apSelf)
{
    BSInputEnableManager_ResetLayer(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, *apSelf);
}
}   // namespace ns_GameScript_BindBSInputEnableLayerToScript_mem_InputEnableLayer_Reset_InputEnableLayer_Reset

// @f4 0x1413d1c60  bsscript/bsscripttypetraitsobject.inl:44
namespace ns_BSScript_Internal_CreateVarFromValue {

// Returns the handle's text.
const char* BSFixedString_QString(const BSFixedString* string);

// A script class description, shared by reference count.
struct ObjectTypeInfo
{
    virtual ~ObjectTypeInfo();

    long refCount;                   // 0x08
    BSFixedString name;              // 0x10
};

// Holds a reference to a script class description.
struct ObjectTypeInfoPointer
{
    void Release()
    {
        ObjectTypeInfo* typeInfo = pointer;
        if (typeInfo && _InterlockedDecrement(&typeInfo->refCount) == 0)
            delete typeInfo;
    }

    ObjectTypeInfo* pointer;
};

// A script variable's type: a raw type code, or a class pointer tagged in bit 0
// when it is an array.
struct TypeInfo
{
    enum RawType
    {
        kNone = 0,
        kObject = 1
    };

    void Reset()
    {
        data = 0;
        rawType = kNone;
    }

    union
    {
        RawType rawType;
        uint64_t data;
    };
};

TypeInfo* BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(TypeInfo* type, const ObjectTypeInfoPointer* typeInfo, bool isArray);
TypeInfo* BSScript_TypeInfo_ctor_ObjectTypeInfo(TypeInfo* type, ObjectTypeInfo* typeInfo, bool isArray);
// Returns the class a type names, or null.
ObjectTypeInfo* BSScript_TypeInfo_GetObjectTypeInfo(const TypeInfo* type);

// A bound script object.
struct Object;

// Drops one reference and returns how many are left.
uint32_t BSScript_Object_DecRef(Object* object);
// Destroys the object's contents.
void BSScript_Object_dtor(Object* object);

// The pool script objects live in.
struct ObjectPool;
extern ObjectPool MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(ObjectPool* pool, int32_t* initState);
void MemoryManager_Deallocate(ObjectPool* pool, void* block, uint32_t flags);

// Holds a reference to a bound script object.
struct ObjectPointer
{
    void Release()
    {
        Object* object = pointer;
        if (object && BSScript_Object_DecRef(object) == 0)
        {
            BSScript_Object_dtor(object);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
        }
    }

    Object* pointer;
};

// A script value: its type and its data.
struct Variable
{
    void Clear()
    {
        type.Reset();
        value = 0;
    }

    TypeInfo type;                   // 0x00
    uint64_t value;                  // 0x08
};

// Releases what a variable holds.
void BSScript_Variable_Cleanup(Variable* variable);
// Stores an object in the variable.
void BSScript_Variable_FromObject_BSScriptVariable(Variable* variable, const ObjectPointer* object);

// Maps game objects to script handles.
struct IObjectHandlePolicy
{
    virtual void Unk00();
    virtual void HandleIsType();
    virtual void GetHandleType();
    virtual void IsHandleLoaded();
    virtual void IsHandleObjectAvailable();
    virtual void ShouldAttemptToCleanHandle();
    virtual void EmptyHandle();
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* object);
};

// The script virtual machine.
struct IVirtualMachine
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual bool GetScriptObjectType(uint32_t formType, ObjectTypeInfoPointer& typeInfo);
    virtual void Unk50();
    virtual void Unk58();
    virtual void Unk60();
    virtual void Unk68();
    virtual void Unk70();
    virtual void Unk78();
    virtual void Unk80();
    virtual void Unk88();
    virtual void Unk90();
    virtual void Unk98();
    virtual void UnkA0();
    virtual void UnkA8();
    virtual void UnkB0();
    virtual bool CreateObject(const BSFixedString& className, ObjectPointer& object);
    virtual void UnkC0();
    virtual void UnkC8();
    virtual void UnkD0();
    virtual void UnkD8();
    virtual void UnkE0();
    virtual void UnkE8();
    virtual void UnkF0();
    virtual bool FindBoundObject(uint64_t handle, const char* className, bool allowConstructed, ObjectPointer& object, bool exactMatch);
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual void Unk190();
    virtual IObjectHandlePolicy* GetObjectHandlePolicy();
};

// Attaches a newly created script object to the game object.
void BSScript_Internal_BindCObject(ObjectPointer* object, const void* form, IObjectHandlePolicy* policy, IVirtualMachine* vm);

// Builds the script variable for a game object of form type 0xa4: finds the
// script object bound to it, or creates and binds one, and returns it.
Variable BSScript_Internal_CreateVarFromValue(const void* form, IVirtualMachine* arVM)
{
    Variable result;
    result.Clear();
    if (form)
    {
        TypeInfo type;
        {
            ObjectTypeInfoPointer typeInfo;
            typeInfo.pointer = NULL;
            TypeInfo found;
            TypeInfo fallback;
            const TypeInfo* source;
            if (arVM->GetScriptObjectType(0xa4, typeInfo))
                source = BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(&found, &typeInfo, false);
            else
            {
                fallback.data = 0;
                fallback.rawType = TypeInfo::kObject;
                source = &fallback;
            }
            type = *source;
            typeInfo.Release();
        }

        ObjectTypeInfo* typeInfo = BSScript_TypeInfo_GetObjectTypeInfo(&type);
        ObjectPointer pnewObj;
        pnewObj.pointer = NULL;
        uint64_t handle = arVM->GetObjectHandlePolicy()->GetHandleForObject(0xa4, form);
        const char* className = BSFixedString_QString(&typeInfo->name);
        if (!arVM->FindBoundObject(handle, className, false, pnewObj, false)
            && arVM->CreateObject(typeInfo->name, pnewObj) && pnewObj.pointer)
        {
            BSScript_Internal_BindCObject(&pnewObj, form, arVM->GetObjectHandlePolicy(), arVM);
        }

        if (pnewObj.pointer)
        {
            TypeInfo objectType;
            const TypeInfo* newType = BSScript_TypeInfo_ctor_ObjectTypeInfo(&objectType, typeInfo, false);
            Variable previous;
            TypeInfo oldType = result.type;
            result.type = *newType;
            previous.type = oldType;
            previous.value = result.value;
            result.value = 0;
            BSScript_Variable_Cleanup(&previous);
            BSScript_Variable_FromObject_BSScriptVariable(&result, &pnewObj);
        }
        pnewObj.Release();
    }
    return result;
}
}   // namespace ns_BSScript_Internal_CreateVarFromValue

// @f4 0x1413d1e90  bsscript/bsscripttypetraitsobject.inl:21
namespace ns_BSScript_Internal_BindCObject {
extern "C" void __fastcall BSScript_ObjectBindPolicy_BindObject(void* target, void* src, void* val);

struct ObjectTypeInfo {
    virtual void Destroy(uint32_t flags);
    volatile long refCount;
    uint32_t pad0c;
    char data[1];
};

struct Holder {
    void* f00;
    ObjectTypeInfo* ref;
};

struct IObjectHandlePolicy {
    virtual void v0();
    virtual bool HandleIsType(uint32_t id, void* val);
    virtual void GetHandleType();
    virtual void IsHandleLoaded();
    virtual void IsHandleObjectAvailable();
    virtual void ShouldAttemptToCleanHandle();
    virtual void* EmptyHandle();
    virtual void* GetHandleForObject(uint32_t tag, void* key);
};

struct IVirtualMachine {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual bool Resolve(const char* name, uint32_t* outId);
    void* GetTarget() {
        typedef void* (__fastcall *Fn)(IVirtualMachine*);
        return (*(Fn**)this)[0x1a8 / 8](this);
    }
};

struct Self {
    Holder* holder;

    // Resolves target slot by name and applies context value if compatible.
    // src: reasoned name
    void __fastcall ApplyValue(void* key, IObjectHandlePolicy* ctx, IVirtualMachine* tgt);
};

void __fastcall Self::ApplyValue(void* akCObj, IObjectHandlePolicy* akHandlePolicy, IVirtualMachine* arVM) {
    ObjectTypeInfo* sp = 0;
    uint32_t id = 0;
    if (holder->ref) {
        sp = holder->ref;
        _InterlockedIncrement(&sp->refCount);
    }
    if (arVM->Resolve(sp->data, &id)) {
        void* val = akHandlePolicy->GetHandleForObject(0xa4, akCObj);
        if (akHandlePolicy->HandleIsType(id, val) || val == akHandlePolicy->EmptyHandle()) {
            BSScript_ObjectBindPolicy_BindObject(arVM->GetTarget(), this, val);
        }
    }
    if (sp && _InterlockedDecrement(&sp->refCount) == 0) {
        sp->Destroy(1);
    }
}
}   // namespace ns_BSScript_Internal_BindCObject

// @f4 0x1413d1f70  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSInputEnableLayerBindings_lambda_222d1549_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool BGSInputEnableLayerBindings_lambda_222d1549_operator_call(HandleOwner* owner, void** aHandle)
{
    void* entry = *aHandle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB((char*)BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_BGSInputEnableLayerBindings_lambda_222d1549_operator_call

// @f4 0x1413d1ff0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSInputEnableLayerBindings_lambda_3c72d18f_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool BGSInputEnableLayerBindings_lambda_3c72d18f_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BGSInputEnableLayerBindings_lambda_3c72d18f_operator_call

// @f4 0x1413d2080  bsmain/BSQueuedResourceCollection.h:251
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSInputEnableLayerBindings_lambda_ed76cdc4_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}

// @f4 0x1413d20a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSInputEnableLayerBindings_lambda_ed76cdc4_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool BGSInputEnableLayerBindings_lambda_ed76cdc4_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
	return true;
}
}   // namespace ns_BGSInputEnableLayerBindings_lambda_ed76cdc4_helper_func_cdecl

// @f4 0x1413d20f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSInputEnableLayerBindings_lambda_e3c15462_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSInputEnableLayerBindings_lambda_e3c15462_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BGSInputEnableLayerBindings_lambda_e3c15462_operator_call

// @f4 0x1413d2140  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSInputEnableLayerBindings_lambda_e3c15462_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSInputEnableLayerBindings_lambda_e3c15462_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BGSInputEnableLayerBindings_lambda_e3c15462_helper_func_cdecl

// @f4 0x1413d21a0  bsdevices/BSInputEnableManager.h:157
namespace ns_BSInputEnableManager_AllocateNewLayer_lambda_3f645720 {
extern const void* const BSInputEnableManager_DebugNameFunctor_lambda_3f645720_vftable[];
struct DebugNameFunctor { const void* const* vtable; void* name; };
void BSInputEnableManager_AllocateNewLayerImpl(void* a, void* b, DebugNameFunctor* functor);
void ForEachWithDebugName(void* a, void* arpNewLayer, void* arFunctor) { DebugNameFunctor f; f.vtable = BSInputEnableManager_DebugNameFunctor_lambda_3f645720_vftable; f.name = arFunctor; BSInputEnableManager_AllocateNewLayerImpl(a, arpNewLayer, &f); }
}   // namespace ns_BSInputEnableManager_AllocateNewLayer_lambda_3f645720

// @f4 0x1413d22d0  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction0_BSInputEnableLayer_void_ctor {
class BSInputEnableLayer;
struct NativeInputLayerFunction;

typedef void (*InputLayerCallback)(BSInputEnableLayer*);

extern void* BSScript_NativeFunction0_BSInputEnableLayer_void_vftable;
extern __declspec(thread) int32_t etMemContextS;

NativeInputLayerFunction* BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(NativeInputLayerFunction* function, const char* name,
                                   const char* scriptClass, bool isStatic, uint32_t parameterCount);

struct TypeInfo
{
    enum PrimitiveKind { kNone = 0 };

    struct Primitive
    {
        uint32_t kind;
        uint32_t detail;
    };

    union
    {
        uint64_t encoding;
        Primitive primitive;
    };

    explicit TypeInfo(PrimitiveKind kind)
        : encoding(0)
    {
        primitive.kind = kind;
    }
};

struct AllocationContextScope
{
    int32_t previous;

    void Enter() { previous = etMemContextS; }
    void Leave() { etMemContextS = previous; }
};

struct NativeInputLayerFunction
{
    void** dispatch;
    uint32_t references;
    const char* name;
    const char* scriptClass;
    const char* stateName;
    TypeInfo returnType;
    void* parameters;
    uint32_t parameterCount;
    uint32_t parameterCapacity;
    uint32_t flags;
    uint32_t callFlags;
    const char* documentation;
    InputLayerCallback callbackFunction;

    NativeInputLayerFunction* BSScript_NativeFunction0_BSInputEnableLayer_void_ctor(const char* name, const char* scriptClass, InputLayerCallback callback);
};

NativeInputLayerFunction* NativeInputLayerFunction::BSScript_NativeFunction0_BSInputEnableLayer_void_ctor(const char* asName, const char* asObjName,
                                                          InputLayerCallback apStub)
{
    BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(this, asName, asObjName, false, 0);
    callbackFunction = apStub;
    dispatch = &BSScript_NativeFunction0_BSInputEnableLayer_void_vftable;

    AllocationContextScope scope;
    scope.Enter();
    returnType = TypeInfo(TypeInfo::kNone);
    scope.Leave();
    return this;
}
}   // namespace ns_BSScript_NativeFunction0_BSInputEnableLayer_void_ctor

// @f4 0x1413d2350  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction0_BSInputEnableLayer_bool_ctor {
extern char BSScript_NativeFunction0_BSInputEnableLayer_bool_vftable;
extern __declspec(thread) int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* object, void* first, void* second, int third, int fourth);

struct TypeInfo {
    struct Fields {
        uint32_t uData_eRawType;
        uint32_t field_04;
    };
    TypeInfo() { uData = 0; }
    union {
        uint64_t uData;
        Fields fields;
    };
};

struct ScopedTag {
    int previous;
    ScopedTag(int tag) {
        previous = etMemContextS;
        etMemContextS = tag;
    }
    ~ScopedTag() { etMemContextS = previous; }
};

struct Function {
    void* vtable;
    char field_08[0x20];
    TypeInfo returnType;
    char field_30[0x20];
    void* callback;
};

// Constructs a function object: base setup, vtable, callback and return type.
Function* BSScript_NativeFunction0_BSInputEnableLayer_bool_ctor(Function* object, void* asName, void* asObjName, void* apStub) {
    BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(object, asName, asObjName, 0, 0);
    object->callback = apStub;
    object->vtable = &BSScript_NativeFunction0_BSInputEnableLayer_bool_vftable;
    TypeInfo code;
    code.fields.uData_eRawType = 5;
    ScopedTag scope(5);
    object->returnType = code;
    return object;
}
}   // namespace ns_BSScript_NativeFunction0_BSInputEnableLayer_bool_ctor

// @f4 0x1413d23d0  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction11_ctor_BSInputEnableLayer {
class BSInputEnableLayer;

// The thread's memory context.
extern __declspec(thread) uint32_t etMemContextS;

struct BSTSmartPointerIntrusiveRefCount;

// Holds a counted reference to an intrusively reference-counted object.
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : ptr(0) {}
    ~BSTSmartPointer()
    {
        T* held = ptr;
        if (held && _InterlockedDecrement(&held->refCount) == 0)
            delete held;
    }

    T* ptr;
};

namespace BSScript
{
    class Variable;
    struct StackFrame;

    // A script array argument or result holding elements of the given type.
    template <class T>
    class ArrayWrapper
    {
    public:
        void* array;
    };

    // Switches the thread's memory context for the lifetime of the scope.
    struct MemoryContextScope
    {
        uint32_t previous;
        explicit MemoryContextScope(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
        ~MemoryContextScope() { etMemContextS = previous; }
    };

    // src: RTTI (ObjectTypeInfo), reference counted
    class ObjectTypeInfo
    {
    public:
        virtual ~ObjectTypeInfo();

        long refCount;
    };

    // A Papyrus type id; the low word holds the raw type.
    class TypeInfo
    {
    public:
        TypeInfo() {}
        // src: PC_PDB_2019 0x1426fcb40
        TypeInfo(const BSTSmartPointer<ObjectTypeInfo>& objectType, bool isArray);

        union
        {
            uint64_t raw;
            uint32_t type;
        };
    };

    inline TypeInfo MakeType(uint32_t type)
    {
        TypeInfo info;
        info.raw = 0;
        info.type = type;
        return info;
    }

    // The array type whose elements have the given raw type.
    inline TypeInfo MakeArrayType(TypeInfo element)
    {
        TypeInfo info;
        info.raw = element.raw;
        info.type = element.type + 10;
        return info;
    }

    struct ParameterInfo
    {
        const char* name;
        TypeInfo type;
    };

    class IVirtualMachine
    {
    public:
        virtual void Unk00();
        virtual void Unk01();
        virtual void Unk02();
        virtual void Unk03();
        virtual void Unk04();
        virtual void Unk05();
        virtual void Unk06();
        virtual void Unk07();
        virtual void Unk08();
        virtual bool GetScriptObjectType(uint32_t formType, BSTSmartPointer<ObjectTypeInfo>& objectType);

        long refCount;
    };

    // Papyrus type of a parameter holding a form of the given form type.
    inline TypeInfo FormParameterType(IVirtualMachine* vm, uint32_t formType)
    {
        BSTSmartPointer<ObjectTypeInfo> objectType;
        return vm->GetScriptObjectType(formType, objectType) ? TypeInfo(objectType, false) : MakeType(1);
    }

    namespace NF_util
    {
        // src: RTTI (??_7NativeFunctionBase@NF_util@BSScript@@6B@)
        class NativeFunctionBase
        {
        public:
            virtual ~NativeFunctionBase();

        protected:
            NativeFunctionBase(const char* name, const char* className, bool isStatic, uint32_t numParams);

        public:
            uint32_t unk08;
            const char* name;
            const char* objectName;
            const char* stateName;
            TypeInfo returnType;
            ParameterInfo* params;
            uint16_t numParams;
            uint16_t unk3A;
            uint32_t unk3C;
            bool isStatic;
            bool unk41;
            bool unk42;
            uint32_t unk44;
            const char* docString;
        };
    }

    template <class Base, class Result, class Arg1, class Arg2, class Arg3, class Arg4, class Arg5, class Arg6, class Arg7, class Arg8, class Arg9, class Arg10, class Arg11>
    class NativeFunction11 : public NF_util::NativeFunctionBase
    {
    public:
        typedef Result (*Callback)(IVirtualMachine*, uint32_t, Base*, Arg1, Arg2, Arg3, Arg4, Arg5, Arg6, Arg7, Arg8, Arg9, Arg10, Arg11);

        NativeFunction11(const char* name, const char* className, Callback function,
                        const BSTSmartPointer<IVirtualMachine>& vm);
        virtual bool MarshallAndDispatch(Variable& self, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                                         const StackFrame& frame) const;

        Callback callback;
    };

    // src: PC_PDB_2019 0x1413d23d0
    template <>
    NativeFunction11<BSInputEnableLayer, void, bool, bool, bool, bool, bool, bool, bool, bool, bool, bool, bool>::NativeFunction11(const char* name, const char* className, Callback function,
                                                         const BSTSmartPointer<IVirtualMachine>& vm)
        : NativeFunctionBase(name, className, false, 11)
    {
        callback = function;
        MemoryContextScope scope(18);
        TypeInfo* result = &returnType;
        *result = MakeType(0);
        TypeInfo* paramType = &params[0].type;
        *paramType = MakeType(5);
        paramType = &params[1].type;
        *paramType = MakeType(5);
        paramType = &params[2].type;
        *paramType = MakeType(5);
        paramType = &params[3].type;
        *paramType = MakeType(5);
        paramType = &params[4].type;
        *paramType = MakeType(5);
        paramType = &params[5].type;
        *paramType = MakeType(5);
        paramType = &params[6].type;
        *paramType = MakeType(5);
        paramType = &params[7].type;
        *paramType = MakeType(5);
        paramType = &params[8].type;
        *paramType = MakeType(5);
        paramType = &params[9].type;
        *paramType = MakeType(5);
        paramType = &params[10].type;
        *paramType = MakeType(5);
    }
}
}   // namespace ns_BSScript_NativeFunction11_ctor_BSInputEnableLayer

// @f4 0x1413d2560  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction1_BSInputEnableLayer_void_bool_ctor {
extern char BSScript_NativeFunction1_BSInputEnableLayer_void_bool_vftable;
extern __declspec(thread) int etMemContextS;

// An eight byte type descriptor: the type code and a reserved word.
union TypeInfo {
    uint64_t uData;

    struct {
        uint32_t type;
        uint32_t reserved;
    } value;

    explicit TypeInfo(uint32_t code) {
        uData = 0;
        value.type = code;
    }

    ~TypeInfo() { uData = 0; }
    TypeInfo& operator=(const TypeInfo& other) { uData = other.uData; return *this; }
};

struct SlotOwner {
    uint64_t field_00;
    TypeInfo type;
};

struct ScopeObject {
    void* vtable;
    uint8_t field_08[0x20];
    TypeInfo field_28;
    SlotOwner* field_30;
    uint8_t field_38[0x18];
    void* field_50;
};

struct AllocationTagScope {
    int previous;
    explicit AllocationTagScope(int tag) {
        previous = etMemContextS;
        etMemContextS = tag;
    }
    ~AllocationTagScope() { etMemContextS = previous; }
};

void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(ScopeObject* object, void* first, void* second, void* third, int flag);

// Constructs the object, then fills two type descriptors under a tag scope.
ScopeObject* BSScript_NativeFunction1_BSInputEnableLayer_void_bool_ctor(ScopeObject* object, void* asName, void* asObjName, void* apStub)
{
    BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(object, asName, asObjName, 0, 1);
    object->vtable = &BSScript_NativeFunction1_BSInputEnableLayer_void_bool_vftable;
    object->field_50 = apStub;
    AllocationTagScope scope(0x12);
    object->field_28 = TypeInfo(0);
    SlotOwner* owner = object->field_30;
    owner->type = TypeInfo(5);
    return object;
}
}   // namespace ns_BSScript_NativeFunction1_BSInputEnableLayer_void_bool_ctor

// @f4 0x1413d2660  bsdevices/BSInputEnableManager.h:148
namespace ns_BSInputEnableManager_DebugNameFunctor_lambda_3f645720_operator_call {
void GameVM_GetStackFrame(void*, uint32_t, uint32_t, void*);
extern void* BSTSingletonSDMBase_pinstanceS_GameVM;

// src: reasoned name (a forwarding stub: it rearranges its arguments and tail-calls GameVM_GetStackFrame).
void BSInputEnableManager_DebugNameFunctor_lambda_3f645720_operator_call(void* self, void* arArg)
{
    GameVM_GetStackFrame(BSTSingletonSDMBase_pinstanceS_GameVM, *static_cast<uint32_t*>(*static_cast<void**>(*reinterpret_cast<void**>(static_cast<char*>(self) + 0x8))), 0x1, arArg);
}
}   // namespace ns_BSInputEnableManager_DebugNameFunctor_lambda_3f645720_operator_call

// @f4 0x1413d2680
namespace ns_BSInputEnableManager_DebugNameFunctor_scalar_deleting_dtor_lambda_3f645720 {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const BSInputEnableManager_DebugNameFunctor_lambda_3f645720_vftable[];

// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
// Initialise the heap singleton.
void MemoryManager_UpdateInitState(void* heap, int* state);
// Free a block: heap, block, aligned.
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// Stand-in for std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.
struct EventSink {
    const void* const* vftable;

    EventSink* BSInputEnableManager_DebugNameFunctor_scalar_deleting_dtor_lambda_3f645720(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink* EventSink::BSInputEnableManager_DebugNameFunctor_scalar_deleting_dtor_lambda_3f645720(uint32_t flags)
{
    vftable = BSInputEnableManager_DebugNameFunctor_lambda_3f645720_vftable;
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSInputEnableManager_DebugNameFunctor_scalar_deleting_dtor_lambda_3f645720

// @f4 0x1413d26d0
namespace ns_BSScript_NativeFunction0_scalar_deleting_dtor_BSInputEnableLayer {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction0_scalar_deleting_dtor_BSInputEnableLayer(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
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
}   // namespace ns_BSScript_NativeFunction0_scalar_deleting_dtor_BSInputEnableLayer

// @f4 0x1413d2730
namespace ns_BSScript_NativeFunction0_BSInputEnableLayer_void_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction0_BSInputEnableLayer_void_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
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
}   // namespace ns_BSScript_NativeFunction0_BSInputEnableLayer_void_scalar_deleting_dtor

// @f4 0x1413d2790
namespace ns_BSScript_NativeFunction0_BSInputEnableLayer_bool_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction0_BSInputEnableLayer_bool_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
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
}   // namespace ns_BSScript_NativeFunction0_BSInputEnableLayer_bool_scalar_deleting_dtor

// @f4 0x1413d27f0
namespace ns_BSScript_NativeFunction11_scalar_deleting_dtor_BSInputEnableLayer {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction11_scalar_deleting_dtor_BSInputEnableLayer(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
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
}   // namespace ns_BSScript_NativeFunction11_scalar_deleting_dtor_BSInputEnableLayer

// @f4 0x1413d2850
namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_BSInputEnableLayer {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_scalar_deleting_dtor_BSInputEnableLayer(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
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
}   // namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_BSInputEnableLayer

// @f4 0x1413d28b0  bsscript/bsscriptnativefunctionimpl.inl:100
namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_StaticFunctionTag_BSInputEnableLayer {
typedef uint64_t (*HelperCallback_15)(uint64_t, uint32_t, uint32_t);
uint64_t BSScript_Internal_CreateVarFromValue(uint64_t, uint64_t, uint64_t);
uint64_t BSScript_Variable_Cleanup(uint64_t, uint64_t);

uint8_t BSScript_NativeFunction0_StubHandler_CallStub_StaticFunctionTag_BSInputEnableLayer(uint64_t arg1, uint64_t apStub, uint64_t apVM, uint64_t auiStackID, uint64_t arRetValue)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    const uint64_t callResult1 = reinterpret_cast<HelperCallback_15>(apStub)(apVM, static_cast<uint32_t>(auiStackID), 0);
    BSScript_Internal_CreateVarFromValue(reinterpret_cast<uintptr_t>(&localState1), callResult1, apVM);
    const uint64_t value12 = localState1.value1;
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arRetValue);
    *reinterpret_cast<uint64_t*>(arRetValue) = value12;
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arRetValue + 0x8);
    localState1.value1 = value4;
    const uint64_t value22 = localState1.value2;
    localState1.value2 = value6;
    *reinterpret_cast<uint64_t*>(arRetValue + 0x8) = value22;
    BSScript_Variable_Cleanup(reinterpret_cast<uintptr_t>(&localState1), arRetValue);
    return 1;
}
}   // namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_StaticFunctionTag_BSInputEnableLayer

// @f4 0x1413d2910  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_BSInputEnableLayer_0 {
extern unsigned int BSScript_Variable_QNoneValue_local_static_guard;
extern PapyrusVariable BSScript_Variable_QNoneValue_noneVar;
extern "C" void atexit_BSScript_Variable_QNoneValue_noneVar();
extern "C" int atexit_atonexit(void (*func)());
extern "C" void* BSScript_TypeTraits_ExtractFromVariable_GameScript(void* stack, void* vm);
extern "C" void BSScript_Variable_Assign(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void BSScript_Variable_Cleanup(PapyrusVariable* variable);

typedef void (*NativeFunction)(void* vm, uint32_t stackID, void* argument);

// src: reasoned name (unpacks one argument, calls the static native function pointer, then resets the result to none)
bool CallNativeFunction(void* arSelf, NativeFunction apStub, void* apVM, uint32_t auiStackID, PapyrusVariable* arRetValue)
{
    bool succeeded = true;
    void* argument = BSScript_TypeTraits_ExtractFromVariable_GameScript(arSelf, apVM);
    if (argument)
        apStub(apVM, auiStackID, argument);
    else
        succeeded = false;
    if (!(BSScript_Variable_QNoneValue_local_static_guard & 1)) {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        BSScript_Variable_QNoneValue_noneVar.rawType = 0;
        BSScript_Variable_QNoneValue_noneVar.type = 0;
        BSScript_Variable_QNoneValue_noneVar.value = 0;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    PapyrusVariable none;
    BSScript_Variable_Assign(&none, &BSScript_Variable_QNoneValue_noneVar);
    uint64_t swapped = arRetValue->rawType;
    arRetValue->rawType = none.rawType;
    none.rawType = swapped;
    swapped = none.value;
    none.value = arRetValue->value;
    arRetValue->value = swapped;
    BSScript_Variable_Cleanup(&none);
    return succeeded;
}
}   // namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_BSInputEnableLayer_0

// @f4 0x1413d29f0  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_BSInputEnableLayer {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// BSScript_NativeFunction1_StubHandler_CallStub_BGSSoundCategorySnapshot: looks up the item for a context and hands it to a callback with one extra float; then the script
// result is reset to a copy of the empty value (a static built on first use). Returns false when no item is found.
// Variable and TypeInfo are private stand-ins after CommonLibF4 (BSScript.h); the item and its source are opaque.

class Item;
class ItemSource;

class TypeInfo
{
public:
    TypeInfo(uint32_t type) { data.rawType = type; }

    union D
    {
        D() : complexTypeInfo(0) {}

        uint32_t rawType;
        void* complexTypeInfo;
    } data;
};

class Variable;
void BSScript_Variable_Assign(Variable* variable, const Variable* source);   // VMValue::Set (src: F4SE 0.6.23 PapyrusValue.h)
void BSScript_Variable_Cleanup(Variable* variable);                          // VMValue::Destroy (src: F4SE 0.6.23 PapyrusValue.h)

class Variable
{
public:
    Variable() : varType(0) { value.p = 0; }
    Variable(const Variable& source) : varType(0) { value.p = 0; BSScript_Variable_Assign(this, &source); }
    ~Variable() { BSScript_Variable_Cleanup(this); }

    void Swap(Variable& other)
    {
        TypeInfo type = varType;
        varType = other.varType;
        other.varType = type;
        void* p = value.p;
        value.p = other.value.p;
        other.value.p = p;
    }

    TypeInfo varType;
    union
    {
        void* p;
    } value;
};

extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;   // guard bit of the empty value
extern Variable BSScript_Variable_QNoneValue_noneVar;   // the empty value
void atexit_BSScript_Variable_QNoneValue_noneVar();            // its destructor, run at exit
int atexit_atonexit(void (*function)());   // atexit

static inline const Variable& EmptyVariable()
{
    if ((BSScript_Variable_QNoneValue_local_static_guard & 1) == 0)
    {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        new (&BSScript_Variable_QNoneValue_noneVar) Variable;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    return BSScript_Variable_QNoneValue_noneVar;
}

typedef void (*ItemCallback)(void* context, uint32_t argument, Item* item, bool extra);

Item* BSScript_TypeTraits_ExtractFromVariable_GameScript(ItemSource* source, void* context);

bool BSScript_NativeFunction1_StubHandler_CallStub_BSInputEnableLayer(ItemSource* arSelf, ItemCallback apStub, bool p1, void* apVM, uint32_t auiStackID,
                   Variable* arRetValue)
{
    bool found = true;
    Item* item = BSScript_TypeTraits_ExtractFromVariable_GameScript(arSelf, apVM);
    if (item)
        apStub(apVM, auiStackID, item, p1);
    else
        found = false;
    Variable empty(EmptyVariable());
    empty.Swap(*arRetValue);
    return found;
}
}   // namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_BSInputEnableLayer

// @f4 0x1413d2ad0  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction11_StubHandler_CallStub_BSInputEnableLayer {
struct Variable {
    uint64_t type;
    uint64_t raw;
};

extern "C" {
    void* BSScript_TypeTraits_ExtractFromVariable_GameScript(const void* var, void* vm);
    extern Variable BSScript_Variable_QNoneValue_noneVar;
    extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;
    extern void (*atexit_BSScript_Variable_QNoneValue_noneVar_address)();
    int atexit_atonexit(void (*fn)());
    void BSScript_Variable_Assign(Variable* dst, const Variable* src);
    void BSScript_Variable_Cleanup(Variable* var);
}

static __forceinline void ResetToEmpty(Variable& outResult) {
    if ((BSScript_Variable_QNoneValue_local_static_guard & 1) == 0) {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        BSScript_Variable_QNoneValue_noneVar.type = 0;
        *reinterpret_cast<uint32_t*>(&BSScript_Variable_QNoneValue_noneVar.type) = 0;
        BSScript_Variable_QNoneValue_noneVar.raw = 0;
        atexit_atonexit(reinterpret_cast<void (*)()>(&atexit_BSScript_Variable_QNoneValue_noneVar_address));
    }
    Variable temp;
    temp.type = 0;
    *reinterpret_cast<uint32_t*>(&temp.type) = 0;
    temp.raw = 0;
    BSScript_Variable_Assign(&temp, &BSScript_Variable_QNoneValue_noneVar);
    uint64_t t0 = outResult.type;
    outResult.type = temp.type;
    temp.type = t0;
    uint64_t t1 = temp.raw;
    temp.raw = outResult.raw;
    outResult.raw = t1;
    BSScript_Variable_Cleanup(&temp);
}

// Unpacks self, invokes the native member function, and packs its return value into outResult.
// src: PC_PDB_2019 0x1413d2ad0
bool CallStub(
    Variable& arSelf,
    void (*apStub)(void*, uint32_t, void*, bool, bool, bool, bool, bool, bool, bool, bool, bool, bool, bool),
    bool p1,
    bool p2,
    bool p3,
    bool p4,
    bool p5,
    bool p6,
    bool p7,
    bool p8,
    bool p9,
    bool p10,
    bool p11,
    void* apVM,
    uint32_t auiStackID,
    Variable& arRetValue)
{
    bool ok = true;
    void* obj = BSScript_TypeTraits_ExtractFromVariable_GameScript(&arSelf, apVM);
    if (obj) {
        apStub(apVM, auiStackID, obj, p1, p2, p3, p4, p5, p6, p7, p8, p9, p10, p11);
    } else {
        ok = false;
    }
    ResetToEmpty(arRetValue);
    return ok;
}
}   // namespace ns_BSScript_NativeFunction11_StubHandler_CallStub_BSInputEnableLayer

// @f4 0x1413d2c50  bsscript/bsscriptnativefunctionimpl.inl:83
namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_BSInputEnableLayer_bool {
// src: RTTI
class Actor;

// The unit's script variable type; only passed on by address here.
struct Variable;

// Releases whatever the script variable holds and resets it to none.
void BSScript_Variable_Cleanup(Variable* variable);

// The script virtual machine's interface as the native stubs see it; only passed on here.
struct IVirtualMachine;

// The script variable as the unit's object lookup takes it; only passed on by reference here.
struct LocalVariable;

namespace BSScript
{
	namespace Internal
	{
		class VirtualMachine;
	}
}

// A script variable's type word: a raw type code in the low half.
struct TypeInfo
{
	TypeInfo() {}
	explicit TypeInfo(uint32_t aeType) : uData(0) { eRawType = aeType; }

	// Returns the raw type code.
	uint32_t BSScript_TypeInfo_GetRawType() const;

	union
	{
		uint32_t eRawType;
		uint64_t uData;
	};
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct VariableCopy
{
	enum { kRawTypeBool = 5 };

	// Builds a boolean variable.
	explicit VariableCopy(int abValue)
	{
		uiValue = 0;
		VarType = TypeInfo(kRawTypeBool);
		SetBool(static_cast<uint8_t>(abValue));
	}

	~VariableCopy() { BSScript_Variable_Cleanup(reinterpret_cast<Variable*>(this)); }

	// Stores a boolean when the variable has the boolean type.
	void SetBool(uint8_t abValue)
	{
		if (VarType.BSScript_TypeInfo_GetRawType() == kRawTypeBool)
			uiValue = abValue != 0;
	}

	// Takes over the other variable's contents by exchanging them with its own.
	VariableCopy& operator=(VariableCopy&& arOther)
	{
		std::swap(arOther.VarType, VarType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	// src: PC_PDB_2019 BSScript::Variable
	TypeInfo VarType;  // 00
	// src: PC_PDB_2019 BSScript::Variable
	uint64_t uiValue;            // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
Actor* BSScript_TypeTraits_ExtractFromVariable_GameScript(const LocalVariable& arVariable, IVirtualMachine& arVM);

// The native call stub for a no-argument script function on an actor that returns a boolean.
// Resolves the bound object, calls the native stub on it and stores the boolean result in arRetValue.
// Returns false when the object cannot be resolved.
bool BSScript_NativeFunction0_StubHandler_CallStub_BSInputEnableLayer_bool(LocalVariable& arSelf, bool (*apStub)(IVirtualMachine*, unsigned int, Actor*),
	BSScript::Internal::VirtualMachine* apVM, unsigned int auiStackID, VariableCopy& arRetValue)
{
	Actor* pSelf = BSScript_TypeTraits_ExtractFromVariable_GameScript(arSelf, *reinterpret_cast<IVirtualMachine*>(apVM));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		VariableCopy kResult(apStub(reinterpret_cast<IVirtualMachine*>(apVM), auiStackID, pSelf));
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_BSInputEnableLayer_bool

// @f4 0x1413d2d10  bsscript/bsscripttypetraitsobject.inl:349
namespace ns_BSScript_TypeTraits_CreateVarFromValue_GameScript {
void BSScript_Internal_CreateVarFromValue(void* apThis);

void* BSScript_TypeTraits_CreateVarFromValue_GameScript(void* apThis)
{
	BSScript_Internal_CreateVarFromValue(apThis);
	return apThis;
}
}   // namespace ns_BSScript_TypeTraits_CreateVarFromValue_GameScript

// @f4 0x1413d2d30  game/script/bgsgamescripttypetraits.h:92
namespace ns_BSScript_TypeTraits_BSInputEnableLayer_CreateVarFromValue {
void BSScript_Internal_CreateVarFromValue(void* apThis);

void* BSScript_TypeTraits_BSInputEnableLayer_CreateVarFromValue(void* apThis)
{
	BSScript_Internal_CreateVarFromValue(apThis);
	return apThis;
}
}   // namespace ns_BSScript_TypeTraits_BSInputEnableLayer_CreateVarFromValue

// @f4 0x1413d2d50  bsscript/bsscripttypetraitsobject.inl:318
namespace ns_BSScript_TypeTraits_ExtractFromVariable_GameScript {
extern HandlePolicy* BSScript_Object_pHandlePolicy;
extern uint32_t BSScript_TypeInfo_GetRawType(const void* var);
extern ScriptObjectRef* BSScript_Variable_AsObjectReference(const void* var);
extern uint64_t BSScript_Object_GetHandle(void* obj);

static inline bool IsObjectType(const void* var) {
    return BSScript_TypeInfo_GetRawType(var) == 1 ? true : false;
}

// src: reasoned name (unpack Papyrus object variable to form pointer for form type 0x93)
void* BSScript_TypeTraits_ExtractFromVariable_GameScript(const void* akVar) {
    void* result = 0;
    bool valid = IsObjectType(akVar);
    if (valid) {
        void* obj = BSScript_Variable_AsObjectReference(akVar)->obj;
        if (obj) {
            valid = BSScript_Object_pHandlePolicy->IsHandleObjectAvailable(0xa4u, BSScript_Object_GetHandle(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = BSScript_Variable_AsObjectReference(akVar)->obj;
        if (obj2) {
            uint64_t handle = BSScript_Object_GetHandle(obj2);
            if (BSScript_Object_pHandlePolicy->HandleIsType(handle)) {
                result = BSScript_Object_pHandlePolicy->GetObjectForHandle(0xa4u, handle);
            }
        }
    }
    return result;
}
}   // namespace ns_BSScript_TypeTraits_ExtractFromVariable_GameScript

// @f4 0x1413d2e20  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction0_HasStub_BSInputEnableLayer {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction0_HasStub_BSInputEnableLayer(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction0_HasStub_BSInputEnableLayer

// @f4 0x1413d2e30  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction0_BSInputEnableLayer_void_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction0_BSInputEnableLayer_void_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction0_BSInputEnableLayer_void_HasStub

// @f4 0x1413d2e40  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction0_BSInputEnableLayer_bool_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction0_BSInputEnableLayer_bool_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction0_BSInputEnableLayer_bool_HasStub

// @f4 0x1413d2e50  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction11_HasStub_BSInputEnableLayer {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction11_HasStub_BSInputEnableLayer(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction11_HasStub_BSInputEnableLayer

// @f4 0x1413d2e60  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction1_BSInputEnableLayer_void_bool_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_BSInputEnableLayer_void_bool_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_BSInputEnableLayer_void_bool_HasStub

// @f4 0x1413d2e70  bsscript/bsscripttypetraits.h:94
class NiObject {
public:
    bool BSScript_SelfTraits_BSInputEnableLayer_IsValid();

    void* vtable;
};

bool NiObject::BSScript_SelfTraits_BSInputEnableLayer_IsValid()
{
    return vtable != 0;
}

// @f4 0x1413d2e80  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction0_MarshallAndDispatch_BSInputEnableLayer {
class BSInputEnableLayer;
namespace BSScript {
struct StaticFunctionTag;
}

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;
}  // namespace BSScript

void BSScript_Variable_Cleanup(BSScript::Variable* variable);

namespace BSScript {

// A script value: its raw type, then the value.  src: modding community (CommonLibF4 BSScript::Variable layout)
class Variable {
public:
    ~Variable() { BSScript_Variable_Cleanup(this); }

    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        float f;
        uint64_t raw;
    } value;
};


// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function without arguments.  src: RTTI (BSScript::NativeFunction0<Base, R>)
template <class Base, class R>
class NativeFunction0 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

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
    Callback callback;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable BSScript_Internal_CreateVarFromValue(BSInputEnableLayer* value, BSScript::IVirtualMachine& vm);

namespace BSScript {

// Calls the static native function and stores its packed return value in result.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                   Variable& arRetVal, const StackFrame& arStackFrame) const
{
    BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    Callback function = callback;
    R value = function(arVM, auiStackID, 0);
    Variable packed = BSScript_Internal_CreateVarFromValue(value, arVM);
    std::swap(arRetVal.type, packed.type);
    std::swap(packed.value.raw, arRetVal.value.raw);
    return true;
}

template bool NativeFunction0<BSScript::StaticFunctionTag, BSInputEnableLayer*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction0_MarshallAndDispatch_BSInputEnableLayer

// @f4 0x1413d2f10  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction0_BSInputEnableLayer_void_MarshallAndDispatch {
class BSInputEnableLayer;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with 0 arguments.  src: RTTI (BSScript::NativeFunction0<Base, R>)
template <class Base, class R>
class NativeFunction0 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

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
    Callback callback;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
bool BSScript_NativeFunction0_StubHandler_CallStub_BSInputEnableLayer_0(BSScript::Variable& baseValue, BSScript::NativeFunction0<BSInputEnableLayer, void>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                   Variable& arRetVal, const StackFrame& arStackFrame) const
{
    BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    return BSScript_NativeFunction0_StubHandler_CallStub_BSInputEnableLayer_0(arSelf, callback, arVM, auiStackID, arRetVal);
}

template bool NativeFunction0<BSInputEnableLayer, void>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction0_BSInputEnableLayer_void_MarshallAndDispatch

// @f4 0x1413d2f70  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction0_BSInputEnableLayer_bool_MarshallAndDispatch {
class BSInputEnableLayer;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with 0 arguments.  src: RTTI (BSScript::NativeFunction0<Base, R>)
template <class Base, class R>
class NativeFunction0 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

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
    Callback callback;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
bool BSScript_NativeFunction0_StubHandler_CallStub_BSInputEnableLayer_bool(BSScript::Variable& baseValue, BSScript::NativeFunction0<BSInputEnableLayer, bool>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                   Variable& arRetVal, const StackFrame& arStackFrame) const
{
    BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    return BSScript_NativeFunction0_StubHandler_CallStub_BSInputEnableLayer_bool(arSelf, callback, arVM, auiStackID, arRetVal);
}

template bool NativeFunction0<BSInputEnableLayer, bool>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction0_BSInputEnableLayer_bool_MarshallAndDispatch

// @f4 0x1413d2fd0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction11_MarshallAndDispatch_BSInputEnableLayer {
class BSInputEnableLayer;
namespace BSScript {
struct Variable {
    unsigned __int64 type, value;
};
struct IVirtualMachine;
struct Stack;
struct StackFrame {
    Stack *parent;
    char invocationState[0x30];
    unsigned size;
};
}
using BSScript::Variable;
using BSScript::Stack;
using BSScript::StackFrame;
using BSScript::IVirtualMachine;
extern unsigned BSScript_Stack_GetPageForFrame(Stack *, const StackFrame *);
extern Variable *BSScript_Stack_GetStackFrameVariable(Stack *, const StackFrame *, unsigned, unsigned);
extern unsigned BSScript_TypeInfo_GetRawType(const Variable *);
namespace BSScript {
template<class Base, class Result, class A0, class A1, class A2, class A3, class A4, class A5, class A6, class A7, class A8, class A9, class A10>
struct NativeFunction11 {
    typedef Result (*Callback)(IVirtualMachine *, unsigned, Base *, A0, A1, A2, A3, A4, A5, A6, A7, A8, A9, A10);
    char functionState[0x50];
    Callback callback;
    bool MarshallAndDispatch(Variable &, IVirtualMachine &, unsigned, Variable &, const StackFrame &) const;
};
}
typedef BSScript::NativeFunction11<BSInputEnableLayer, void, bool, bool, bool, bool, bool, bool, bool, bool, bool, bool, bool> InputFunction;
extern bool BSScript_NativeFunction11_StubHandler_CallStub_BSInputEnableLayer(Variable &, InputFunction::Callback, bool, bool, bool, bool, bool, bool, bool, bool, bool, bool, bool, IVirtualMachine &, unsigned, Variable &);

static inline bool unpack(const StackFrame &frame, unsigned index, unsigned page) {
    if (index >= frame.size)
        return false;
    Variable *argument = BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, index, page);
    if (BSScript_TypeInfo_GetRawType(argument) == 5)
        return argument->value != 0;
    return false;
}

// src: RTTI for the input layer specialization, native dispatch slot 22.
template<>
bool InputFunction::MarshallAndDispatch(Variable &arSelf, IVirtualMachine &arVM, unsigned auiStackID,
                                       Variable &arRetVal, const StackFrame &arStackFrame) const {
    unsigned page = BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    bool first = unpack(arStackFrame, 0, page);
    bool second = unpack(arStackFrame, 1, page);
    bool third = unpack(arStackFrame, 2, page);
    bool fourth = unpack(arStackFrame, 3, page);
    bool fifth = unpack(arStackFrame, 4, page);
    bool sixth = unpack(arStackFrame, 5, page);
    bool seventh = unpack(arStackFrame, 6, page);
    bool eighth = unpack(arStackFrame, 7, page);
    bool ninth = unpack(arStackFrame, 8, page);
    bool tenth = unpack(arStackFrame, 9, page);
    bool eleventh = unpack(arStackFrame, 10, page);
    return BSScript_NativeFunction11_StubHandler_CallStub_BSInputEnableLayer(arSelf, callback, first, second, third, fourth, fifth, sixth, seventh,
                         eighth, ninth, tenth, eleventh, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction11_MarshallAndDispatch_BSInputEnableLayer

// @f4 0x1413d3340  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_BSInputEnableLayer {
// Object that owns the native function; only the field this function reads is named.
struct NativeFunctionOwner {
    char pad0[0x50];
    void* target;
};

// Argument block: the first pointer is the object the calls below operate on, and the count is checked before use.
struct StackFrame {
    void* rkParent;
    char pad8[0x30];
    uint32_t uiSize;
};

// Value returned by the lookup; its second word is tested for presence.
struct ScriptValueRef {
    void* key;
    void* value;
};

uint32_t BSScript_Stack_GetPageForFrame(void* head, StackFrame* args, void* object, int32_t mode);
ScriptValueRef* BSScript_Stack_GetStackFrameVariable(void* head, StackFrame* args, void* none, int32_t status);
int32_t BSScript_TypeInfo_GetRawType(ScriptValueRef* ref);
bool BSScript_NativeFunction1_StubHandler_CallStub_BSInputEnableLayer(void* frame, void* target, bool matches, void* object, int32_t mode, void* context);

bool BSScript_NativeFunction1_MarshallAndDispatch_BSInputEnableLayer(NativeFunctionOwner* self, void* arSelf, void* arVM, int32_t auiStackID, void* arRetVal,
                   StackFrame* arStackFrame)
{
    int32_t status = BSScript_Stack_GetPageForFrame(arStackFrame->rkParent, arStackFrame, arVM, auiStackID);
    bool matches;
    if (arStackFrame->uiSize > 0) {
        ScriptValueRef* ref = BSScript_Stack_GetStackFrameVariable(arStackFrame->rkParent, arStackFrame, nullptr, status);
        if (BSScript_TypeInfo_GetRawType(ref) == 5) {
            matches = ref->value != nullptr;
        } else {
            matches = false;
        }
    } else {
        matches = false;
    }
    return BSScript_NativeFunction1_StubHandler_CallStub_BSInputEnableLayer(arSelf, self->target, matches, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_BSInputEnableLayer

// @f4 0x1413d3490  game/script/bgsgamescripttypetraits.h:54
void BSScript_TypeTraits_QTypeInfo_GameScript(void* apThis);

void* BSScript_TypeTraits_BSInputEnableLayer_QTypeInfo(void* apThis)
{
	BSScript_TypeTraits_QTypeInfo_GameScript(apThis);
	return apThis;
}

// @f4 0x1413d3530  bsscript/bsscripttypetraitsobject.inl:299
namespace ns_BSScript_TypeTraits_TypeMatches_GameScript {
extern "C" {
    int __fastcall BSScript_TypeInfo_GetRawType(void* obj);
    void** __fastcall BSScript_Variable_AsObjectReference(void* obj);
    void* __fastcall BSScript_Object_GetHandle(void* sub);
}

struct IObjectHandlePolicy {
    virtual void v0();
    virtual bool __fastcall Check(uint32_t id, void* val);
};

extern "C" IObjectHandlePolicy* BSScript_Object_pHandlePolicy;

// Checks whether the entry passes slot validation via the manager callback.
// src: reasoned name
bool __fastcall CheckSlot(void* akVar) {
    bool ok = (BSScript_TypeInfo_GetRawType(akVar) == 1);
    const bool& cond = ok;
    if (cond) {
        void* sub = *BSScript_Variable_AsObjectReference(akVar);
        if (sub && BSScript_Object_pHandlePolicy->Check(0xa4, BSScript_Object_GetHandle(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_BSScript_TypeTraits_TypeMatches_GameScript

// @f4 0x142ad91e0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BGSInputEnableLayerBindings {
extern float DEG_1_BGSInputEnableLayerBindings;
extern float DEG_15_BGSInputEnableLayerBindings;

// Derives one global setting from another at startup.
void init_DEG_15_BGSInputEnableLayerBindings()
{
    DEG_15_BGSInputEnableLayerBindings = DEG_1_BGSInputEnableLayerBindings * 15.0f;
}
}   // namespace ns_init_DEG_15_BGSInputEnableLayerBindings

// @f4 0x142ad9200  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BGSInputEnableLayerBindings {
extern float DEG_TO_RAD_BGSInputEnableLayerBindings;
extern float DEG_1_BGSInputEnableLayerBindings;

void init_DEG_1_BGSInputEnableLayerBindings()
{
    DEG_1_BGSInputEnableLayerBindings = DEG_TO_RAD_BGSInputEnableLayerBindings;
}
}   // namespace ns_init_DEG_1_BGSInputEnableLayerBindings

// @f4 0x142ad9220  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSInputEnableLayerBindings[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSInputEnableLayerBindings()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSInputEnableLayerBindings, 0);
}

// @f4 0x142ad9230  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSInputEnableLayerBindings {
extern float fHk2BSScaleSC_BGSInputEnableLayerBindings;
extern float fBS2HkScaleSC_BGSInputEnableLayerBindings;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_BGSInputEnableLayerBindings()
{
    fBS2HkScaleSC_BGSInputEnableLayerBindings = 1.0f / fHk2BSScaleSC_BGSInputEnableLayerBindings;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSInputEnableLayerBindings

// @f4 0x142ad9250  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSInputEnableLayerBindings {
extern float DEG_15_BGSInputEnableLayerBindings;
extern float fMaxAngleToConsiderForwardC_BGSInputEnableLayerBindings;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSInputEnableLayerBindings()
{
    fMaxAngleToConsiderForwardC_BGSInputEnableLayerBindings = DEG_15_BGSInputEnableLayerBindings;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSInputEnableLayerBindings

// @f4 0x142ad9270  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_BGSInputEnableLayerBindings {
extern float DEG_1_BGSInputEnableLayerBindings;
extern float fSmallAngleS_BGSInputEnableLayerBindings;

void init_Movement_Constants_fSmallAngleS_BGSInputEnableLayerBindings()
{
    fSmallAngleS_BGSInputEnableLayerBindings = DEG_1_BGSInputEnableLayerBindings;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSInputEnableLayerBindings

// @f4 0x142ad9290  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSInputEnableLayerBindings {
extern float DEG_1_BGSInputEnableLayerBindings;
extern float fSmallAngleSpeedS_BGSInputEnableLayerBindings;

void init_Movement_Constants_fSmallAngleSpeedS_BGSInputEnableLayerBindings()
{
    fSmallAngleSpeedS_BGSInputEnableLayerBindings = DEG_1_BGSInputEnableLayerBindings;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSInputEnableLayerBindings

// @f4 0x142ad92b0  bsscript/bsscriptconstants.h:46
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSInputEnableLayerBindings {
class BSFixedString;
extern BSFixedString sBaseObjectNameC_BGSInputEnableLayerBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sBaseObjectNameC_BGSInputEnableLayerBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSInputEnableLayerBindings()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSInputEnableLayerBindings, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSInputEnableLayerBindings);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSInputEnableLayerBindings

// @f4 0x142ad92e0  bsscript/bsscriptconstants.h:42
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSInputEnableLayerBindings {
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_BGSInputEnableLayerBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSInputEnableLayerBindings();

void init_BSScript_Constants_sEmptyStateNameC_BGSInputEnableLayerBindings()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSInputEnableLayerBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSInputEnableLayerBindings);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSInputEnableLayerBindings

// @f4 0x142ad9310  bsscript/bsscriptconstants.h:45
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSInputEnableLayerBindings {
class BSFixedString;
extern BSFixedString sSelfVarNameC_BGSInputEnableLayerBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sSelfVarNameC_BGSInputEnableLayerBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSInputEnableLayerBindings()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSInputEnableLayerBindings, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSInputEnableLayerBindings);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSInputEnableLayerBindings

// @f4 0x142ad9340  bsscript/bsscriptconstants.h:44
namespace ns_init_BSScript_Constants_sStateVarNameC_BGSInputEnableLayerBindings {
class BSFixedString;
extern BSFixedString sStateVarNameC_BGSInputEnableLayerBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sStateVarNameC_BGSInputEnableLayerBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSInputEnableLayerBindings()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSInputEnableLayerBindings, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSInputEnableLayerBindings);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BGSInputEnableLayerBindings

// @f4 0x142ad9370  bsscript/bsscriptconstants.h:43
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSInputEnableLayerBindings {
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSInputEnableLayerBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSInputEnableLayerBindings();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSInputEnableLayerBindings()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSInputEnableLayerBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSInputEnableLayerBindings);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSInputEnableLayerBindings

// @f4 0x142ad93a0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSInputEnableLayerBindings {
extern float fBS2HkScaleSC_BGSInputEnableLayerBindings;
extern float vBS2HkScaleSC_BGSInputEnableLayerBindings;
extern float vBS2HkScaleSC_m128_f32_1_BGSInputEnableLayerBindings;
extern float vBS2HkScaleSC_m128_f32_2_BGSInputEnableLayerBindings;

void init_bhkConvert_vBS2HkScaleSC_BGSInputEnableLayerBindings()
{
	vBS2HkScaleSC_BGSInputEnableLayerBindings = fBS2HkScaleSC_BGSInputEnableLayerBindings;
	vBS2HkScaleSC_m128_f32_1_BGSInputEnableLayerBindings = fBS2HkScaleSC_BGSInputEnableLayerBindings;
	vBS2HkScaleSC_m128_f32_2_BGSInputEnableLayerBindings = fBS2HkScaleSC_BGSInputEnableLayerBindings;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSInputEnableLayerBindings

// @f4 0x142ad93d0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSInputEnableLayerBindings {
extern float fHk2BSScaleSC_BGSInputEnableLayerBindings;
extern float vHk2BSScaleSC_BGSInputEnableLayerBindings;
extern float vHk2BSScaleSC_m128_f32_1_BGSInputEnableLayerBindings;
extern float vHk2BSScaleSC_m128_f32_2_BGSInputEnableLayerBindings;

void init_bhkConvert_vHk2BSScaleSC_BGSInputEnableLayerBindings()
{
	vHk2BSScaleSC_BGSInputEnableLayerBindings = fHk2BSScaleSC_BGSInputEnableLayerBindings;
	vHk2BSScaleSC_m128_f32_1_BGSInputEnableLayerBindings = fHk2BSScaleSC_BGSInputEnableLayerBindings;
	vHk2BSScaleSC_m128_f32_2_BGSInputEnableLayerBindings = fHk2BSScaleSC_BGSInputEnableLayerBindings;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSInputEnableLayerBindings

// @f4 0x142bf97c0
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

// @f4 0x142bf9850
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSInputEnableLayerBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSInputEnableLayerBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSInputEnableLayerBindings() { BSFixedString_dtor(&sBaseObjectNameC_BGSInputEnableLayerBindings); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSInputEnableLayerBindings

// @f4 0x142bf9860
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSInputEnableLayerBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BGSInputEnableLayerBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSInputEnableLayerBindings() { BSFixedString_dtor(&sEmptyStateNameC_BGSInputEnableLayerBindings); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSInputEnableLayerBindings

// @f4 0x142bf9870
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSInputEnableLayerBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BGSInputEnableLayerBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSInputEnableLayerBindings() { BSFixedString_dtor(&sSelfVarNameC_BGSInputEnableLayerBindings); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSInputEnableLayerBindings

// @f4 0x142bf9880
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BGSInputEnableLayerBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSInputEnableLayerBindings() { BSFixedString_dtor(&sStateVarNameC_BGSInputEnableLayerBindings); }

// @f4 0x142bf9890
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSInputEnableLayerBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BGSInputEnableLayerBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSInputEnableLayerBindings() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSInputEnableLayerBindings); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSInputEnableLayerBindings
