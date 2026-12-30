// Functions of game/interface/menus/WorkbenchMenuBase in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include <stdint.h>
#include <intrin.h>
#include <type_traits>
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <new>
#include "shared/AllocatorStub.h"
#include "shared/CountedList.h"
#include "shared/EntryManager.h"
#include "shared/ManagedObject.h"
#include "shared/SortedRange.h"
#include "TESForm.h"
#include "shared/BSISoundDescriptor.h"
#include "shared/BSAudioManager.h"
#include "TESObjectREFR.h"
#include "BSHandleRefObject.h"
#include "types/BGSSoundDescriptorForm.h"
#include "types/ExtraDataList.h"
#include "types/GameMenuBase.h"
#include "enums/BSContainer.h"
#include "enums/ITEM_REMOVE_REASON.h"
#include "enums/Interface3D.h"
#include "enums/UI_DEPTH_PRIORITY.h"
#include "enums/UI_MESSAGE_TYPE.h"
#include "enums/UserEvents.h"

// @f4 0x140be9ff0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_WorkbenchMenuBase_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool WorkbenchMenuBase_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_WorkbenchMenuBase_lambda_3917b636_operator_call

// @f4 0x140bea040  bsmain/BSQueuedResourceCollection.h:251
namespace ns_WorkbenchMenuBase_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool WorkbenchMenuBase_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_WorkbenchMenuBase_lambda_4b841932_operator_call

// @f4 0x140bea090  game/interface/menus/WorkbenchMenuBase.cpp:967
namespace ns_WorkbenchMenuBase_InitParams_ctor {
extern uint8_t InventoryInterface_Handle_INVALID_HANDLE[];
extern uint32_t BSUntypedPointerHandle_21_5_hNull;
extern uint64_t pPlayer_2;
void TESObjectREFR_GetHandle(uint64_t, uint64_t);
void InventoryInterface_Handle_ctor_uint(uint64_t, uint64_t);

uint32_t * WorkbenchMenuBase_InitParams_ctor(uint32_t *self)

{
  *self = BSUntypedPointerHandle_21_5_hNull;
  TESObjectREFR_GetHandle((uint64_t)(pPlayer_2),(uint64_t)(self + 1));
  InventoryInterface_Handle_ctor_uint((uint64_t)(self + 2),(uint64_t)(InventoryInterface_Handle_INVALID_HANDLE));
  *(uint64_t *)(self + 4) = 0;
  self[6] = 0;
  self[7] = 0x1000000;
  return self;
}
}   // namespace ns_WorkbenchMenuBase_InitParams_ctor

// @f4 0x140bea2d0  game/interface/menus/WorkbenchMenuBase.cpp:142
namespace ns_WorkbenchMenuBase_dtor {
struct WorkbenchMenuBase;
struct Object3;
struct Object4;
struct Object5;
struct NiNode;
struct Object7;
struct Object8;
struct Object9;
struct NiRefObject;
struct TESObjectREFR;
struct Object12;

struct WorkbenchMenuBase
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    uint8_t pad18[0x38];
    unsigned char m50; // +0x50
    uint8_t pad51[0x8f];
    TESObjectREFR* spSharedContainerRef_m_pObject; // +0xe0
    Object9* spWorkbenchContainerRef_m_pObject; // +0xe8
    unsigned char mf0; // +0xf0
    uint8_t padf1[0x1f];
    unsigned char m110; // +0x110
    uint8_t pad111[0x13f];
    unsigned char m250; // +0x250
    uint8_t pad251[0x7f];
    unsigned char m2d0; // +0x2d0
    uint8_t pad2d1[0x22];
    unsigned char VATSWasEnabled; // +0x2f3
    uint8_t pad2f4[0x4];
    Object7* spWorkbenchRef_m_pObject; // +0x2f8
    ExtraDataList* spRecipeExtraDataList_pPtr; // +0x300
    NiNode* spdbItem3DGeometry_m_pObject; // +0x308
    void* QueuedCraftingComponentsA_pBuffer; // +0x310
    uint8_t pad318[0x8];
    int QueuedCraftingComponentsA_iSize; // +0x320
    uint8_t pad324[0x10];
    unsigned char AutoRumblePause; // +0x334
};


struct Object3
{
    uint8_t pad0[0x18];
    Object4* m18; // +0x18
    uint8_t pad20[0x190];
    int m1b0; // +0x1b0
};

struct Object4
{
    uint8_t pad0[0x50];
    Object5* m50; // +0x50
};

struct Object5
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

struct NiNode
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount; // +0x8
};

struct Object7
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object8
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount; // +0x8
};

struct Object9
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

struct TESObjectREFR
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object12
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount; // +0x8
};


extern Object3* ImageSpaceManager_pInstance;
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char WorkbenchMenuBase_vftable_SWFToCodeFunctionHandler[];
extern unsigned char WorkbenchMenuBase_vftable_BSInputEventUser[];
extern unsigned char TextureManagerDoDetachedDegrades;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned char bMotionBlurActive;
extern void* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
extern void* BSTSingletonSDMBase_pinstanceS_ControlMap;
void* ExtraDataList_dtor(void*);
void* BGSInventoryList_dtor(void*);
void* VatsEffectControl_Enable(int, int);
void* ImageSpaceModifierInstanceForm_Stop_TESImageSpaceModifier(void*);
void* TESImageSpaceModifier_GetInspectIMod(void*);
void* BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_dtor(void*);
void* TESObjectREFR_GetHandle(void*, void*);
void* HUDMode_QInspectMode();
void* SendHUDMessage_PopHudMode(void*);
void GameMenuBase_dtor(void*);
void* BSTArray_WorkbenchMenuBase_ModChoiceData_BSTArrayHeapAllocator_dtor(void*);
void* WorkbenchMenuBase_ShutdownMenu(WorkbenchMenuBase*);
void* DeferredDeleter_Add_BSPointerHandle(void*);
void* Inventory3DManager_dtor(void*);
void* UIUtils_PlayMenuSound_char(const char*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_Deallocate(void*);
void* BSTArrayHeapAllocator_dtor(void*);
void* Rumble_AutoRumblePause_dtor(void*);
void* ControlMap_PopInputContext(void*, int);
void* BSFixedString_QString(void*);
void* InterfaceStrings_QVignetteMenu();
void* UIMessageQueue_AddMessage(void*, void*, int);

void WorkbenchMenuBase_dtor(WorkbenchMenuBase* apThis)
{
    apThis->m0 = WorkbenchMenuBase_vftable_SWFToCodeFunctionHandler;
    apThis->m10 = WorkbenchMenuBase_vftable_BSInputEventUser;
    WorkbenchMenuBase_ShutdownMenu(apThis);
    void* value6 = apThis->spRecipeExtraDataList_pPtr;
    if (apThis->spRecipeExtraDataList_pPtr != 0)
    {
        ExtraDataList* value2 = apThis->spRecipeExtraDataList_pPtr;
        apThis->spRecipeExtraDataList_pPtr = 0;
        long count0 = _InterlockedDecrement((long*)&value2->uiRefCount);
        if (count0 == 0)
        {
            ExtraDataList_dtor(value2);
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value2, 0);
        }
        value6 = value2;
    }
    UIUtils_PlayMenuSound_char("UIModsMenuExit");
    ControlMap_PopInputContext(BSTSingletonSDMBase_pinstanceS_ControlMap, UserEvents::ICI_BASIC_MENU_NAV);
    ControlMap_PopInputContext(BSTSingletonSDMBase_pinstanceS_ControlMap, UserEvents::ICI_THUMB_NAV);
    ControlMap_PopInputContext(BSTSingletonSDMBase_pinstanceS_ControlMap, UserEvents::ICI_VIRT_CONTROLLER);
    void* result9 = HUDMode_QInspectMode();
    SendHUDMessage_PopHudMode(result9);
    void* value13 = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
    void* result11 = InterfaceStrings_QVignetteMenu();
    UIMessageQueue_AddMessage(value13, result11, UIMT_HIDE);
    void* result13 = BSFixedString_QString(&apThis->m50);
    void* result14 = TESImageSpaceModifier_GetInspectIMod(result13);
    ImageSpaceModifierInstanceForm_Stop_TESImageSpaceModifier(result14);
    ImageSpaceManager_pInstance->m18->m50->m8 = bMotionBlurActive;
    --ImageSpaceManager_pInstance->m1b0;
    if (apThis->VATSWasEnabled != 0)
    {
        VatsEffectControl_Enable(0, 0);
    }
    TextureManagerDoDetachedDegrades = 1;
    {
        char tmp;
        if (apThis->spSharedContainerRef_m_pObject != 0)
        {
            void* result17 = TESObjectREFR_GetHandle(apThis->spSharedContainerRef_m_pObject, &tmp);
            DeferredDeleter_Add_BSPointerHandle(result17);
        }
    }
    Rumble_AutoRumblePause_dtor(&apThis->AutoRumblePause);
    if (apThis->QueuedCraftingComponentsA_pBuffer != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&apThis->QueuedCraftingComponentsA_pBuffer);
        apThis->QueuedCraftingComponentsA_iSize = 0;
    }
    BSTArrayBase_dtor(&apThis->QueuedCraftingComponentsA_iSize);
    BSTArrayHeapAllocator_dtor(&apThis->QueuedCraftingComponentsA_pBuffer);
    if (apThis->spdbItem3DGeometry_m_pObject != 0)
    {
        NiNode* value28 = apThis->spdbItem3DGeometry_m_pObject;
        if (_InterlockedDecrement((long*)&apThis->spdbItem3DGeometry_m_pObject->m_uiRefCount) == 0)
        {
            value28->DeleteThis();
        }
    }
    void* value34 = apThis->spRecipeExtraDataList_pPtr;
    if (apThis->spRecipeExtraDataList_pPtr != 0)
    {
        void* value30 = apThis->spRecipeExtraDataList_pPtr;
        if (_InterlockedDecrement((long*)&apThis->spRecipeExtraDataList_pPtr->uiRefCount) == 0)
        {
            ExtraDataList_dtor(value30);
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value30, 0);
        }
        value34 = value30;
    }
    if (apThis->spWorkbenchRef_m_pObject != 0)
    {
        Object8* sub = (Object8*)&apThis->spWorkbenchRef_m_pObject->m20;
        long result27 = _InterlockedDecrement((long*)&sub->m_uiRefCount);
        if (((result27) & 0x3ff) == 0)
        {
            sub->DeleteThis();
        }
    }
    BSTArray_WorkbenchMenuBase_ModChoiceData_BSTArrayHeapAllocator_dtor(&apThis->m2d0);
    BGSInventoryList_dtor(&apThis->m250);
    Inventory3DManager_dtor(&apThis->m110);
    BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_dtor(&apThis->mf0);
    if (apThis->spWorkbenchContainerRef_m_pObject != 0)
    {
        NiRefObject* sub2 = (NiRefObject*)&apThis->spWorkbenchContainerRef_m_pObject->m20;
        long result33 = _InterlockedDecrement((long*)&sub2->m_uiRefCount);
        if (((result33) & 0x3ff) == 0)
        {
            sub2->DeleteThis();
        }
    }
    int value48 = -1;
    if (apThis->spSharedContainerRef_m_pObject != 0)
    {
        Object12* sub3 = (Object12*)&apThis->spSharedContainerRef_m_pObject->m20;
        long result35 = _InterlockedDecrement((long*)&sub3->m_uiRefCount);
        if (((result35) & 0x3ff) == 0)
        {
            sub3->DeleteThis();
        }
        value48 = result35;
    }
    GameMenuBase_dtor(apThis);
}
}   // namespace ns_WorkbenchMenuBase_dtor

// @f4 0x140bea920  game/interface/menus/WorkbenchMenuBase.cpp:840
namespace ns_WorkbenchMenuBase_ShouldHandleEvent {
struct FixedString
{
    const char* text;
};

struct InputEvent
{
    virtual ~InputEvent();
    virtual bool HasUserEvent() const;
    virtual const FixedString& GetUserEvent() const;
};

struct InputHandler;

struct InputHandlerDispatch
{
    void (*destroy)(InputHandler* handler);
    bool (*canProcess)(InputHandler* handler, InputEvent* event);
};

struct InputHandler
{
    const InputHandlerDispatch* dispatch;

    bool CanProcess(InputEvent* event)
    {
        return dispatch->canProcess(this, event);
    }
};

struct WorkbenchMenuBase
{
    std::aligned_storage<0x100, 8>::type menuState;
    InputHandler inputHandler;
    std::aligned_storage<0x1d9, 1>::type workbenchState;
    bool inputBlocked;
    bool inputSuspended;
};

const FixedString& UserEvents_QRightStick();
bool IMenu_ShouldHandleEvent(WorkbenchMenuBase* menu, InputEvent* event);

bool WorkbenchMenuBase_ShouldHandleEvent(WorkbenchMenuBase* menu, InputEvent* apEvent)
{
    if (!menu->inputBlocked && !menu->inputSuspended)
    {
        const FixedString& rightStick = UserEvents_QRightStick();
        const FixedString& userEvent = apEvent->GetUserEvent();
        if (userEvent.text == rightStick.text ||
            IMenu_ShouldHandleEvent(menu, apEvent) ||
            menu->inputHandler.CanProcess(apEvent))
        {
            return true;
        }
    }
    return false;
}
}   // namespace ns_WorkbenchMenuBase_ShouldHandleEvent

// @f4 0x140bea9b0  game/interface/menus/WorkbenchMenuBase.cpp:394
namespace ns_WorkbenchMenuBase_OnMenuStackChanged {
extern unsigned char strWorkbenchItem3D[];

void Interface3D_Renderer_Enable(void*, int);
void Interface3D_Renderer_Disable(void*);
void* Interface3D_Renderer_GetByName(void*);
void IMenu_OnMenuStackChanged(void*);
uint8_t IMenu_IsMenuDisplayEnabled(void*);

void WorkbenchMenuBase_OnMenuStackChanged(void* object)
{
    IMenu_OnMenuStackChanged(object);
    void* result = Interface3D_Renderer_GetByName(strWorkbenchItem3D);
    if (result != 0) {
        if (IMenu_IsMenuDisplayEnabled(object) != 0) {
            Interface3D_Renderer_Enable(result, 0);
            return;
        }
        Interface3D_Renderer_Disable(result);
    }
}
}   // namespace ns_WorkbenchMenuBase_OnMenuStackChanged

// @f4 0x140beaa10  game/interface/menus/WorkbenchMenuBase.cpp:952
extern uint32_t BSGraphics_gState_TaaDisableCounter;

void WorkbenchMenuBase_OnHideMenu()
{
    BSGraphics_gState_TaaDisableCounter--;
}

// @f4 0x140beaa20  game/interface/menus/WorkbenchMenuBase.cpp:181
void SWFToCodeFunctionHandler_MapCodeMethodToASFunction(void*, const char*, int);

void WorkbenchMenuBase_MapCodeObjectFunctions(void* apArg1)
{
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "RegisterComponents", 0);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "PlaySound", 1);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "StartAnimation", 2);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "ConfirmBuild", 3);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "StartBuildConfirm", 4);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "CancelConfirm", 5);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "HideMenu", 6);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "SendTutorialEvent", 7);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "OnAlternateButton", 8);
}

// @f4 0x140beaaf0  game/interface/menus/WorkbenchMenuBase.cpp:174
namespace ns_WorkbenchMenuBase_PreDisplay {
struct WorkbenchMenuBase;

struct WorkbenchMenuBase
{
    uint8_t pad0[0x110];
    unsigned char m110; // +0x110
};

void Inventory3DManager_Display(void*);

void WorkbenchMenuBase_PreDisplay(WorkbenchMenuBase* apArg1)
{
    Inventory3DManager_Display(&apArg1->m110);
}
}   // namespace ns_WorkbenchMenuBase_PreDisplay

// @f4 0x140beafb0  game/interface/menus/WorkbenchMenuBase.cpp:490
namespace ns_WorkbenchMenuBase_PlayCraftingUseSound {
struct ExtraResolutionData;

struct BSSoundHandle {
    int32_t index;
    uint8_t subIndex;
    uint8_t subIndex_hi;
    uint16_t pad06;
};

extern "C" BGSSoundDescriptorForm* BGSCraftingUseSound_GetCraftingUseSound(TESForm* component);
extern "C" BGSSoundDescriptorForm* BGSPickupPutdownSounds_GetPutdownSound(TESForm* component, bool flag);
extern "C" BSAudioManager* BSAudioManager_QInstance();
extern "C" bool BSAudioManager_GetSoundHandle(BSAudioManager* manager, BSSoundHandle& handle, const BSISoundDescriptor* descriptor, float volume, int count, ExtraResolutionData* extra);
extern "C" void BSSoundHandle_SetCompletionCallback(BSSoundHandle& handle, void (*callback)(void*, bool), void* data);
extern "C" bool BSSoundHandle_Play(BSSoundHandle& handle);
extern "C" void StopBackgroundSoundLoop(void* data, bool completed);
extern uint8_t hCraftingSoundLoop;

class WorkbenchMenuBase {
public:
    void PlayCraftingUseSound(TESForm* apComponent, bool abIsFinalSound);
};

// src: PC_PDB_2019 0x140beafb0
void WorkbenchMenuBase::PlayCraftingUseSound(TESForm* apComponent, bool abIsFinalSound)
{
    BGSSoundDescriptorForm* sound = BGSCraftingUseSound_GetCraftingUseSound(apComponent);
    if (!sound)
        sound = BGSPickupPutdownSounds_GetPutdownSound(apComponent, true);
    if (!sound)
        return;

    BSSoundHandle soundHand;
    soundHand.index = -1;
    soundHand.subIndex = 0x0; soundHand.subIndex_hi = 0x0;

    BSISoundDescriptor* descriptor = sound ? reinterpret_cast<BSISoundDescriptor*>(reinterpret_cast<uint8_t*>(sound) + 0x20) : nullptr;

    BSAudioManager* manager = BSAudioManager_QInstance();
    BSAudioManager_GetSoundHandle(manager, soundHand, descriptor, 0.0f, 0x10, nullptr);

    if (abIsFinalSound)
        BSSoundHandle_SetCompletionCallback(soundHand, StopBackgroundSoundLoop, &hCraftingSoundLoop);
    BSSoundHandle_Play(soundHand);
}
}   // namespace ns_WorkbenchMenuBase_PlayCraftingUseSound

// @f4 0x140beb060  game/interface/menus/WorkbenchMenuBase.cpp:525
struct WorkbenchMenuBase_QueueCraftingComponent_Owner {
    uint8_t unk0[0x310];
    BSTArrayHeapAllocator allocator; // 0x310
    BSTArrayBase base;               // 0x320
};

void WorkbenchMenuBase_QueueCraftingComponent(WorkbenchMenuBase_QueueCraftingComponent_Owner* owner, void* value) {
    BSTArrayHeapAllocator* allocator = &owner->allocator;
    BSTArrayBase* base = (BSTArrayBase*)(allocator + 1);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(allocator);
    uint32_t index = base->AddUninitialized(functor, allocator->capacity, 8);
    if (index != (uint32_t)-1) {
        void** data = (void**)allocator->data;
        void** slot = data + index;
        if (slot) {
            *slot = value;
        }
    }
}

// @f4 0x140beb0d0  game/interface/menus/WorkbenchMenuBase.cpp:536
namespace ns_WorkbenchMenuBase_StartCraftingSoundLoop {
struct WorkbenchMenuBase;
struct BGSSoundDescriptorForm;

struct WorkbenchMenuBase
{
    uint8_t pad0[0x320];
    int QueuedCraftingComponentsA_iSize; // +0x320
    uint8_t pad324[0x4];
    void* uiSoundTimer; // +0x328
    uint8_t pad330[0x6];
    unsigned char bSoundsQueued; // +0x336
    void StartCraftingSoundLoop(BGSSoundDescriptorForm* apArg2);
};

struct BGSSoundDescriptorForm
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

extern unsigned char hCraftingSoundLoop[];
extern void* appTimer_uiLastTime;
void* BSSoundHandle_Play(void*);
void* BSSoundHandle_Stop(void*);
unsigned char BSSoundHandle_IsValid(void*, void*);
void* BSAudioManager_QInstance();
void* BSAudioManager_GetSoundHandle(void*, void*, void*, float, int, __int64);

void WorkbenchMenuBase::StartCraftingSoundLoop(BGSSoundDescriptorForm* apLoop)
{
    unsigned char result = BSSoundHandle_IsValid(hCraftingSoundLoop, apLoop);
    if (result != 0)
    {
        BSSoundHandle_Stop(hCraftingSoundLoop);
    }
    if (QueuedCraftingComponentsA_iSize != 0)
    {
        bSoundsQueued = 1;
        uiSoundTimer = appTimer_uiLastTime;
        if (0 != apLoop)
        {
            BSAudioManager_GetSoundHandle((BSAudioManager_QInstance()), hCraftingSoundLoop, &apLoop->m20, 0.0f, 0x10, 0);
            BSSoundHandle_Play(hCraftingSoundLoop);
        }
    }
}
}   // namespace ns_WorkbenchMenuBase_StartCraftingSoundLoop

// @f4 0x140beba10  game/interface/menus/WorkbenchMenuBase.cpp:856
namespace ns_WorkbenchMenuBase_ModChoiceData_ctor_BGSConstructibleObject_TESBoundObject_uchar {
class TESBoundObject;

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a_allocator);
void BSTArrayBase_ctor(BSTArrayBase* a_base);

struct PerkRankArray
{
	PerkRankArray()
	{
		BSTArrayHeapAllocator_ctor(&allocator);
		BSTArrayBase_ctor(&base);
	}

	BSTArrayHeapAllocator allocator;  // 00
	BSTArrayBase base;                // 10
};

struct RequiredItemArray;

class BGSConstructibleObject
{
public:
	void CalcRequiredItemListForTier(RequiredItemArray*& a_items, uint32_t a_tier) const;
};

class WorkbenchMenuBase
{
public:
	class ModChoiceData
	{
	public:
		ModChoiceData(BGSConstructibleObject* a_recipe, TESBoundObject* a_object, uint8_t a_tier);
		void FillPerkRankInfo();

		TESBoundObject* object;              // 00
		BGSConstructibleObject* recipe;      // 08
		RequiredItemArray* requiredItems;    // 10
		PerkRankArray perkRanks;             // 18
		uint8_t tier;                        // 30
		int8_t perkRank;                     // 31
	};
};

// src: PC_PDB_2019 0x140beba10
WorkbenchMenuBase::ModChoiceData::ModChoiceData(BGSConstructibleObject* apRecipe, TESBoundObject* apObj, uint8_t acRank) :
	object(apObj),
	recipe(apRecipe),
	requiredItems(0),
	tier(acRank),
	perkRank(-1)
{
	if (recipe)
		recipe->CalcRequiredItemListForTier(requiredItems, acRank);
	FillPerkRankInfo();
}
}   // namespace ns_WorkbenchMenuBase_ModChoiceData_ctor_BGSConstructibleObject_TESBoundObject_uchar

// @f4 0x140bebbc0  game/interface/menus/WorkbenchMenuBase.cpp:880
namespace ns_WorkbenchMenuBase_ModChoiceData_ctor {
// The engine's dynamic array, built on the shared allocator and base types.
struct ItemArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase          base;
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator); // constructor
void BSTArrayBase_ctor(BSTArrayBase* base);               // constructor
void BSTArray_CopyTo_BGSPerk(const ItemArray* source, ItemArray* destination);

struct SharedObject;
void BGSTypedFormValuePair_Copy(SharedObject** reference, SharedObject* object); // assigns a counted reference

struct ModChoiceData
{
    ModChoiceData* WorkbenchMenuBase_ModChoiceData_ctor(const ModChoiceData& source);

    uint64_t      pMod;
    uint64_t      pRecipe;
    SharedObject* pRequiredItems; // 0x10
    ItemArray     items;  // 0x18
    bool          cRank;
    bool          Index;
};

// Copy constructor, written out by hand.
ModChoiceData* ModChoiceData::WorkbenchMenuBase_ModChoiceData_ctor(const ModChoiceData& arCopy)
{
    pMod = arCopy.pMod;
    pRecipe = arCopy.pRecipe;
    pRequiredItems = NULL;
    BSTArrayHeapAllocator_ctor(&items.allocator);
    BSTArrayBase_ctor(&items.base);
    cRank = arCopy.cRank;
    Index = arCopy.Index;
    BGSTypedFormValuePair_Copy(&pRequiredItems, arCopy.pRequiredItems);
    BSTArray_CopyTo_BGSPerk(&arCopy.items, &items);
    return this;
}
}   // namespace ns_WorkbenchMenuBase_ModChoiceData_ctor

// @f4 0x140bebca0  game/interface/menus/WorkbenchMenuBase.cpp:893
namespace ns_WorkbenchMenuBase_ModChoiceData_operator_assign {
void BGSTypedFormValuePair_Copy(char*, char*);
void BSTArray_CopyTo_BGSPerk(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* WorkbenchMenuBase_ModChoiceData_operator_assign(char* arg0, char* arCopy)
{
    if (arg0 != arCopy) {
        char* value1 = *reinterpret_cast<char**>(arCopy);
        *reinterpret_cast<char**>(((arg0 + 0x10) - 0x10)) = value1;
        char* value2 = *reinterpret_cast<char**>((arCopy + 0x8));
        *reinterpret_cast<char**>(((arg0 + 0x10) - 0x8)) = value2;
        uint8_t value3 = *((arCopy + 0x30));
        *(((arg0 + 0x10) + 0x20)) = value3;
        uint8_t value4 = *((arCopy + 0x31));
        *(((arg0 + 0x10) + 0x21)) = value4;
        char* value5 = *reinterpret_cast<char**>((arCopy + 0x10));
        BGSTypedFormValuePair_Copy((arg0 + 0x10), value5);
        BSTArray_CopyTo_BGSPerk((arCopy + 0x18), (arg0 + 0x18));
    }
    return arg0;
}
}   // namespace ns_WorkbenchMenuBase_ModChoiceData_operator_assign

// @f4 0x140bebe50  game/interface/menus/WorkbenchMenuBase.cpp:559
namespace ns_WorkbenchMenuBase_GetInventoryFilterFlag {
// src: reasoned (layout by offset)
struct WorkbenchData {
    uint8_t pad000[0x178];
    int8_t workbenchType;  // src: reasoned
};

// A placed workbench.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct TESObjectREFR {
    uint8_t pad000[0xE0];
    WorkbenchData* data_pObjectReference;  // src: reasoned
};

// src: modding community (Buffout 4 PDB)
class WorkbenchMenuBase {
public:
    uint32_t GetInventoryFilterFlag();

    uint8_t pad000[0x2F8];
    TESObjectREFR* workbench;  // src: reasoned
};

// The inventory filter for the workbench type (2: 2, 7: 4, else 0).  src: modding community (Buffout 4 PDB, name);
// body src: reasoned
uint32_t WorkbenchMenuBase::GetInventoryFilterFlag()
{
    if (workbench) {
        int type = workbench->data_pObjectReference->workbenchType;
        switch (type) {
        case 2:
            return 2;
        case 7:
            return 4;
        }
    }
    return 0;
}
}   // namespace ns_WorkbenchMenuBase_GetInventoryFilterFlag

// @f4 0x140bebe90  game/interface/menus/WorkbenchMenuBase.cpp:329
namespace ns_WorkbenchMenuBase_UpdateMenu {
// src: PC_PDB_2019 0x140bebe90
// WorkbenchMenuBase::UpdateMenu

class NiRTTI;
class NiCamera;
class NiAVObject;
class NiNode;

extern const float real_3f800000; // 1.0f
extern const char str_RegisterComponents[]; // "RegisterComponents"
extern const char str_Interface_GunModMenu_ModMenuRenderMesh_n[]; // "Interface/GunModMenu/ModMenuRenderMesh.nif"
extern const char str_ModMenuRenderMesh_0[]; // "ModMenuRenderMesh:0"
extern float fExamine3DScreenPositionX_uValue_str;        // fExamine3DScreenPositionX.uValue.i
extern float fExamine3DScreenPositionY_uValue_str;        // fExamine3DScreenPositionY.uValue.i
extern float fWorkbenchItemScreenScale_uValue_str;        // fWorkbenchItemScreenScale.uValue.f
extern unsigned uModConsumptionSoundTime_uValue_str;     // uModConsumptionSoundTime.uValue.u
extern BSFixedString strWorkbenchItem3D; // strWorkbenchItem3D
extern unsigned __int64 appTimer_uiLastTime; // appTimer.uiLastTime

void BSFixedString_operator_assign(BSFixedString* dst, const BSFixedString* src); // BSFixedString::operator=

class NiObject : public NiRefObject
{
public:
	virtual const NiRTTI* GetRTTI() const; // slot 2
	virtual NiNode* IsNode();              // slot 3
	virtual NiNode* IsFadeNode();          // slot 4
};

NiObject* NiObject_Clone(NiObject* obj); // NiObject::Clone
void NiAVObject_Update(NiAVObject* obj, void* updateData); // NiAVObject::Update

template <class T>
class NiPointer
{
public:
	T* m_pObject;
};

struct NiUpdateData
{
	float time;                   // 0x00
	NiCamera* camera;             // 0x08
	unsigned __int64 updateFlags; // 0x10
	unsigned int updatePass;      // 0x18
};

class NiAVObject : public NiObject
{
public:
	unsigned char pad010[0x50]; // 0x10..0x60
	NiPoint3 m_kLocalTranslate; // 0x60
};

class NiNode : public NiAVObject
{
};

namespace BSModelDB
{
struct DBTraits
{
	struct ArgsType
	{
		void* textureSubstitutions; // 0x00
		unsigned char flags;        // 0x08
		unsigned char pad09[7];     // 0x09
	};
};
}

void* BSModelDB_Demand(const char* path, NiPointer<NiNode>* result, BSModelDB::DBTraits::ArgsType* args); // BSModelDB::Demand

namespace Interface3D
{
class Renderer
{
public:
	unsigned char pad00[0x54];
	bool bUseFullPremultAlpha; // 0x54
};
}

Interface3D::Renderer* Interface3D_Renderer_Create(BSFixedString* name, unsigned int id, float f, bool b); // Interface3D::Renderer::Create
void Interface3D_Renderer_Enable(Interface3D::Renderer* renderer, bool b); // Interface3D::Renderer::Enable
void Interface3D_Renderer_MainScreen_SetBackgroundMode(Interface3D::Renderer* renderer, unsigned int mode); // Interface3D::Renderer::MainScreen_SetBackgroundMode
void Interface3D_Renderer_MainScreen_SetScreenAttached3D(Interface3D::Renderer* renderer, NiNode* node); // Interface3D::Renderer::MainScreen_SetScreenAttached3D
void Interface3D_Renderer_MainScreen_RegisterGeometryRequiringFullViewport(Interface3D::Renderer* renderer, NiNode* node); // Interface3D::Renderer::MainScreen_RegisterGeometryRequiringFullViewport
void Interface3D_Renderer_Offscreen_SetRenderTargetSize(Interface3D::Renderer* renderer, unsigned int size); // Interface3D::Renderer::Offscreen_SetRenderTargetSize
void Interface3D_Renderer_Offscreen_SetDisplayMode(Interface3D::Renderer* renderer, unsigned int mode, const char* name, void* p); // Interface3D::Renderer::Offscreen_SetDisplayMode
void Interface3D_Renderer_Offscreen_SetPostEffect(Interface3D::Renderer* renderer, unsigned int effect); // Interface3D::Renderer::Offscreen_SetPostEffect

class Inventory3DManager
{
public:
	unsigned char pad000[0xC0];      // 0x000
	BSFixedString str3DRendererName; // 0x0C0
	unsigned char pad0C8[0x140 - 0xC8];
};

void Inventory3DManager_Begin3D(Inventory3DManager* mgr); // Inventory3DManager::Begin3D
void Inventory3DManager_SetModelScreenPosition(Inventory3DManager* mgr, NiPoint3* pos, bool b); // Inventory3DManager::SetModelScreenPosition

class BGSInventoryList
{
public:
	unsigned char pad[0x80];
};

template <class T, class RefCount>
class BSTSmartPointer
{
public:
	T* m_pObject;
};

class BSTSmartPointerIntrusiveRefCount
{
};

namespace Rumble
{
struct AutoRumblePause
{
	bool bPaused;
};
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray
{
public:
	Allocator _allocator; // 0x00: data, capacity
	BSTArrayBase _base;   // 0x10: size
};

class GameMenuBase
{
public:
	virtual ~GameMenuBase();
	void* unk08;                  // 0x08
	void* unk10;                  // 0x10
	void* unk18;                  // 0x18
	void* pObjectInterface;       // 0x20
	unsigned int Type;            // 0x28
	unsigned int pad2C;           // 0x2C
	void* pStringManaged;         // 0x30
	unsigned char pad38[0xE0 - 0x38];
};

class WorkbenchMenuBase : public GameMenuBase
{
public:
	NiPointer<TESObjectREFR> spSharedContainerRef;                                // 0x0E0
	NiPointer<TESObjectREFR> spWorkbenchContainerRef;                              // 0x0E8
	BSTArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator> SharedContainersA;  // 0x0F0
	unsigned char pad108[8];                                                       // 0x108
	Inventory3DManager _3DModelManager;                                            // 0x110
	BGSInventoryList OptimizedAutoBuildInv;                                        // 0x250
	BSTArray<void*, BSTArrayHeapAllocator> ModChoiceArray;                         // 0x2D0
	unsigned int uiModChoiceIndex;                                                 // 0x2E8
	unsigned int uiLastModChoiceIndex;                                             // 0x2EC
	bool bRepairing;                                                               // 0x2F0
	bool bQueueHide;                                                               // 0x2F1
	bool bHiding;                                                                  // 0x2F2
	bool VATSWasEnabled;                                                           // 0x2F3
	unsigned int pad2F4;                                                           // 0x2F4
	NiPointer<TESObjectREFR> spWorkbenchRef;                                       // 0x2F8
	BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spRecipeExtraDataList; // 0x300
	NiPointer<NiNode> spdbItem3DGeometry;                                          // 0x308
	BSTArray<TESForm*, BSTArrayHeapAllocator> QueuedCraftingComponentsA;           // 0x310
	unsigned __int64 uiSoundTimer;                                                 // 0x328
	unsigned int eHighlightMode;                                                   // 0x330
	Rumble::AutoRumblePause AutoRumblePause;                                      // 0x334
	bool bInitialized;                                                             // 0x335
	bool bSoundsQueued;                                                            // 0x336

	// src: PC_PDB_2019 0x140bebe90
	virtual void UpdateMenu();
};

void WorkbenchMenuBase_PlayCraftingUseSound(WorkbenchMenuBase* menu, TESForm* form, bool last); // WorkbenchMenuBase::PlayCraftingUseSound
bool IMenu_IsMenuDisplayEnabled(WorkbenchMenuBase* menu); // IMenu::IsMenuDisplayEnabled
void IMenu_SetMenuCanBeVisible(WorkbenchMenuBase* menu, bool canBeVisible); // IMenu::SetMenuCanBeVisible
void Scaleform_GFx_Value_ObjectInterface_Invoke(void* objectInterface, void* stringManaged, void* a3, const char* method, void* a5, unsigned __int64 a6, bool a7); // Scaleform::GFx::Value::ObjectInterface::Invoke

// src: PC_PDB_2019 0x140bebe90
void WorkbenchMenuBase::UpdateMenu()
{
	if (!this->bInitialized)
	{
		struct InitLocals
		{
			BSModelDB::DBTraits::ArgsType dbArgs;
			NiPoint3 itemLoc;
		};
		InitLocals initLocals;
		NiUpdateData updateData;
		NiPointer<NiNode> spgeom;

		this->bInitialized = true;
		Inventory3DManager_Begin3D(&this->_3DModelManager);

		*(unsigned __int64*)&initLocals.dbArgs.textureSubstitutions = 0;
		initLocals.dbArgs.flags = (initLocals.dbArgs.flags & 0xC0) | 0x3D;

		spgeom.m_pObject = 0;
		BSModelDB_Demand(str_Interface_GunModMenu_ModMenuRenderMesh_n, &spgeom, &initLocals.dbArgs);

		NiNode* clonedNode;
		if (spgeom.m_pObject != 0)
		{
			NiObject* clonedObject = NiObject_Clone(spgeom.m_pObject);
			clonedNode = clonedObject->IsFadeNode();
		}
		else
		{
			clonedNode = 0;
		}

		NiNode* oldNode = this->spdbItem3DGeometry.m_pObject;
		if (oldNode != clonedNode)
		{
			if (clonedNode != 0)
			{
				clonedNode->IncRefCount();
			}
			this->spdbItem3DGeometry.m_pObject = clonedNode;
			if (oldNode != 0)
			{
				oldNode->DecRefCount();
			}
		}

		Interface3D::Renderer* renderer = Interface3D_Renderer_Create(&strWorkbenchItem3D, UIDP_STANDARD_3D_MODEL, 0.0f, false);
		Interface3D_Renderer_MainScreen_SetBackgroundMode(renderer, ::Interface3D::BG_LIVE);
		Interface3D_Renderer_MainScreen_SetScreenAttached3D(renderer, this->spdbItem3DGeometry.m_pObject);
		Interface3D_Renderer_MainScreen_RegisterGeometryRequiringFullViewport(renderer, this->spdbItem3DGeometry.m_pObject);
		Interface3D_Renderer_Offscreen_SetRenderTargetSize(renderer, ::Interface3D::OM_FULL_FRAME);
		Interface3D_Renderer_Offscreen_SetDisplayMode(renderer, ::Interface3D::SM_SCREEN_ATTACHED, str_ModMenuRenderMesh_0, 0);

		unsigned int postEffect = 0;
		renderer->bUseFullPremultAlpha = true;
		if (this->spWorkbenchRef.m_pObject != 0)
		{
			unsigned int highlightMode = this->eHighlightMode;
			if (highlightMode == 0)
			{
				postEffect = 4;
			}
			else if (highlightMode == 1)
			{
				postEffect = 5;
			}
		}
		Interface3D_Renderer_Offscreen_SetPostEffect(renderer, postEffect);

		NiNode* geometry = this->spdbItem3DGeometry.m_pObject;
		geometry->m_kLocalTranslate.x = 0.0f;
		*(unsigned __int64*)&geometry->m_kLocalTranslate.y = 0x0000000043BB8000ull;

		updateData.time = 0.0f;
		updateData.camera = 0;
		updateData.updateFlags = 0;
		updateData.updatePass = 0;
		NiAVObject_Update(this->spdbItem3DGeometry.m_pObject, &updateData);

		BSFixedString_operator_assign(&this->_3DModelManager.str3DRendererName, &strWorkbenchItem3D);

		initLocals.itemLoc.x = fExamine3DScreenPositionX_uValue_str;
		initLocals.itemLoc.y = fExamine3DScreenPositionY_uValue_str;
		initLocals.itemLoc.z = real_3f800000 / fWorkbenchItemScreenScale_uValue_str;
		Inventory3DManager_SetModelScreenPosition(&this->_3DModelManager, &initLocals.itemLoc, true);

		Scaleform_GFx_Value_ObjectInterface_Invoke(this->pObjectInterface, this->pStringManaged, 0, str_RegisterComponents, 0, 0i64, (this->Type & 0x8Fu) == 10);

		IMenu_SetMenuCanBeVisible(this, true);
		if (IMenu_IsMenuDisplayEnabled(this))
		{
			Interface3D_Renderer_Enable(renderer, false);
		}

		NiNode* spgeomNode = spgeom.m_pObject;
		if (spgeomNode != 0)
		{
			spgeomNode->DecRefCount();
		}
	}

	if (this->bSoundsQueued)
	{
		unsigned __int64 lastTime = appTimer_uiLastTime;
		if (lastTime - this->uiSoundTimer > uModConsumptionSoundTime_uValue_str)
		{
			unsigned int size = this->QueuedCraftingComponentsA._base.size;
			if (size != 0)
			{
				TESForm** buffer = (TESForm**)this->QueuedCraftingComponentsA._allocator.data;
				WorkbenchMenuBase_PlayCraftingUseSound(this, buffer[size - 1], size == 1);
				--this->QueuedCraftingComponentsA._base.size;
				lastTime = appTimer_uiLastTime;
			}
			this->uiSoundTimer = lastTime;
		}
	}
}
}   // namespace ns_WorkbenchMenuBase_UpdateMenu

// @f4 0x140bec1c0  game/interface/menus/WorkbenchMenuBase.cpp:647
namespace ns_WorkbenchMenuBase_SetHighlightMode {
extern uint8_t strWorkbenchItem3D;
void* Interface3D_Renderer_GetByName(void* registry);
void Interface3D_Renderer_Offscreen_SetPostEffect(void* target, uint32_t state);

// An object that tracks a mode and reports it to a shared target.
class TESObjectREFR;
struct WorkbenchMenuBase {
    uint8_t unknown000[0x2f8];
    TESObjectREFR* spWorkbenchRef;
    uint8_t unknown300[0x30];
    int32_t eHighlightMode;

    void WorkbenchMenuBase_SetHighlightMode(int32_t newMode);
};

// Stores the new mode and passes the matching state to the target when it exists.
void WorkbenchMenuBase::WorkbenchMenuBase_SetHighlightMode(int32_t aeMode)
{
    eHighlightMode = aeMode;
    void* target = Interface3D_Renderer_GetByName(&strWorkbenchItem3D);
    if (target) {
        uint32_t state = 0;
        if (spWorkbenchRef) {
            if (eHighlightMode == 0) {
                state = 4;
            } else if (eHighlightMode == 1) {
                state = 5;
            }
        }
        Interface3D_Renderer_Offscreen_SetPostEffect(target, state);
    }
}
}   // namespace ns_WorkbenchMenuBase_SetHighlightMode

// @f4 0x140bec230  game/interface/menus/WorkbenchMenuBase.cpp:636
namespace ns_WorkbenchMenuBase_UpdateOptimizedAutoBuildInv {
class TESObjectREFR;
struct WorkbenchMenuBase
{
    uint8_t unk000[0xe0];
    TESObjectREFR* spSharedContainerRef;
    uint8_t unk0e8[0x250 - 0xe8];
    uint8_t unk250[0x2a8 - 0x250];
    uint8_t unk2a8[0x10];
    uint32_t OptimizedAutoBuildInv_DataA_iSize;
    void UpdateOptimizedAutoBuildInv();
};

extern char ItemPriorityFunc;

void WorkbenchMenuBase_BuildSharedContainer(WorkbenchMenuBase* self);
void BGSInventoryList_Clear(void* arg);
void TESObjectREFR_CopyInventoryList_BGSInventoryList(void* a, void* b, uint8_t c);
uint32_t ArrayPartitionRecursive_lambda_1285365f(void* self, const char* str, uint32_t a, uint32_t b);
void ArrayQuickSortRecursive_lambda_1285365f(void* self, const char* str, uint32_t a, uint32_t b);

void WorkbenchMenuBase::UpdateOptimizedAutoBuildInv()
{
    WorkbenchMenuBase_BuildSharedContainer(this);
    BGSInventoryList_Clear(unk250);
    TESObjectREFR_CopyInventoryList_BGSInventoryList(spSharedContainerRef, unk250, 1);

    uint8_t* list = unk2a8;
    uint32_t count = *(uint32_t*)(list + 0x10);
    if (count > 1) {
        --count;
        if (count != 0) {
            uint32_t index = ArrayPartitionRecursive_lambda_1285365f(list, &ItemPriorityFunc, 0, count);
            if (index != 0)
                ArrayQuickSortRecursive_lambda_1285365f(list, &ItemPriorityFunc, 0, index - 1);
            uint32_t last = *(uint32_t*)(list + 0x10) - 1;
            if (index < last)
                ArrayQuickSortRecursive_lambda_1285365f(list, &ItemPriorityFunc, index + 1, count);
        }
    }
}
}   // namespace ns_WorkbenchMenuBase_UpdateOptimizedAutoBuildInv

// @f4 0x140bec2f0  game/interface/menus/WorkbenchMenuBase.cpp:507
class CookingMenu;

// src: RTTI (slot 22 of CookingMenu's vtable, shared with 3 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void WorkbenchMenuBase_BuildCanceled(CookingMenu* object)
{
}

// @f4 0x140bec300  game/interface/menus/WorkbenchMenuBase.cpp:629
namespace ns_WorkbenchMenuBase_GetWorkbenchHasInventory {
class CookingMenu;

bool WorkbenchMenuBase_GetWorkbenchHasInventory(const CookingMenu*)
{
    return false;
}
}   // namespace ns_WorkbenchMenuBase_GetWorkbenchHasInventory

// @f4 0x140bec310  game/interface/menus/WorkbenchMenuBase.cpp:514
uint64_t WorkbenchMenuBase_QCurrentModChoiceData(uint64_t self)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(self + 0x2e8);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(self + 0x2e0);
    if (!(value1 >= value2)) {
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(self + 0x2d0);
        return ((static_cast<uint64_t>(value1) * 0x38) + value3);
    }
    return static_cast<uint64_t>(0);
}

// @f4 0x140bec340  game/interface/menus/WorkbenchMenuBase.cpp:659
extern void* sCannotBuildMessage_uValue_str;

void SendHUDMessage_ShowHUDMessage(void*, int, bool, bool);

void WorkbenchMenuBase_ShowBuildFailureMessage()
{
    SendHUDMessage_ShowHUDMessage(sCannotBuildMessage_uValue_str, 0, true, true);
}

// @f4 0x140bec360  game/interface/menus/WorkbenchMenuBase.cpp:817
namespace ns_WorkbenchMenuBase_RemoveItemFromWorkshopContainers {
class TESBoundObject;
class TESObjectREFR;

struct BSPointerHandle {
    unsigned int uiHandle;
};

struct RemoveItemData {
    struct StackData {
        unsigned int uiCapacity : 31;
        unsigned int uiUsingInternalBuffer : 1;
        union {
            void* pExternal;
            unsigned int uiStack[4];
        };
        BSTArrayBase base;
    } stackData;

    TESBoundObject* pObject;
    int iNumber;
    int eReason;
    TESObjectREFR* pOtherContainer;
    void* pDropLoc;
    void* pRotate;
};


class TESObjectREFR {
public:
    virtual void v00() {} virtual void GetFormComponentType() {} virtual void InitializeDataComponent() {} virtual void ClearDataComponent() {}
    virtual void InitComponent() {} virtual void v05() {} virtual void v06() {} virtual void InitializeData() {}
    virtual void ClearData() {} virtual void Load() {} virtual void LoadPartial() {} virtual void LoadEdit() {}
    virtual void CreateDuplicateForm() {} virtual void AddChange() {} virtual void RemoveChange() {} virtual void FindInFileFast() {}
    virtual void CheckSaveGame() {} virtual void SaveGame() {} virtual void LoadGame() {} virtual void InitLoadGame() {}
    virtual void FinishLoadGame() {} virtual void Revert() {} virtual void InitItemImpl() {} virtual void GetRevertFile() {}
    virtual void GetDescriptionOwnerFile() {} virtual void GetSavedFormType() {} virtual void GetFormDetailedString() {} virtual void GetKnown() {}
    virtual void GetRandomAnim() {} virtual void GetPlayable() {} virtual void IsHeadingMarker() {} virtual void IsHeadtrackMarker() {}
    virtual void GetDangerous() {} virtual void QHasCurrents() {} virtual void GetObstacle() {} virtual void QIsLODLandObject() {}
    virtual void GetOnLocalMap() {} virtual void GetMustUpdate() {} virtual void SetOnLocalMap() {} virtual void GetIgnoredBySandbox() {}
    virtual void SetDelete() {} virtual void SetAltered() {} virtual void SaveObjectBound() {} virtual void LoadObjectBound() {}
    virtual void SavePreviewTransform() {} virtual void LoadPreviewTransform() {} virtual void IsBoundObject() {} virtual void IsObject() {}
    virtual void IsMagicItem() {} virtual void IsWater() {} virtual void v50() {} virtual void v51() {}
    virtual void GetRefCount() {} virtual void GetTextForParsedSubTag() {} virtual void Copy() {} virtual void BelongsInGroup() {}
    virtual void CreateGroupData() {} virtual void GetFormEditorIDLength() {} virtual void GetFormEditorID() {} virtual void SetFormEditorID() {}
    virtual void IsParentForm() {} virtual void IsParentFormTree() {} virtual void IsFormTypeChild() {} virtual void LoopingActivate() {}
    virtual void Activate() {} virtual void SetFormID() {} virtual void GetObjectTypeName() {} virtual void QAvailableInGame() {}
    virtual void GetObjectTemplate() {} virtual void GetPreviewTransform() {} virtual void GetSoundTagComponent() {} virtual void GetFilledSlots() {}
    virtual void GetFilledSlotsImpl() {} virtual void GetDesirability() {} virtual void Predestroy() {} virtual void PreModelLoaderQueueing() {}
    virtual void v76() {} virtual void v77() {} virtual void IsTalking() {} virtual void ForceEditorLocation() {}
    virtual void Update3DPosition() {} virtual void UpdateSoundCallBack() {} virtual void SetDialoguewithPlayer() {} virtual void AddDynamicIdleCRC() {}
    virtual void GetPreviousDynamicIdleCRCS() {} virtual void GetFullLODRef() {} virtual void SetFullLODRef() {} virtual void GetSequencer() {}
    virtual void QCanUpdateSync() {} virtual void GetAllowPromoteToPersistent() {} virtual void DoesFloat() {} virtual void CheckForCurrentAliasPackage() {}
    virtual void GetCurrentScene() {} virtual void SetCurrentScene() {} virtual void UpdateInDialogue() {} virtual void GetExclusiveBranch() {}
    virtual void SetExclusiveBranch() {} virtual void StopCurrentDialogue() {} virtual void FadeCurrentDialogue() {} virtual void PauseCurrentDialogue() {}
    virtual void ResumeCurrentDialogue() {} virtual void SetActorCause() {} virtual void GetActorCause() {} virtual void GetActorWidthOrRefDiameter() {}
    virtual void GetActorHeightOrRefBound() {} virtual void GetStartingAngle() {} virtual void GetStartingLocation() {} virtual void SetStartingPosition() {}
    virtual void UpdateRefLight() {}
    virtual void RemoveItem(BSPointerHandle* apOutHandle, RemoveItemData* apData);

    uint64_t SourceFiles_pArray;
    uint64_t unk10;
    uint64_t unk18;
    BSHandleRefObject handleRefObject;
};

struct NiPointerRef {
    TESObjectREFR* m_pObject;
};

struct SharedContainersIterator {
    NiPointerRef* pCurrent;
    SharedContainersIterator() {}
    SharedContainersIterator(NiPointerRef* p) : pCurrent(p) {}
};
struct SharedContainersArray : BSTArrayHeapAllocator, BSTArrayBase {
    SharedContainersIterator begin() const { return SharedContainersIterator(size == 0 ? 0 : reinterpret_cast<NiPointerRef*>(data)); }
    NiPointerRef* end() const { return size == 0 ? 0 : reinterpret_cast<NiPointerRef*>(data) + size; }
};


class WorkbenchMenuBase : public GameMenuBase {
public:
    NiPointerRef spSharedContainerRef;
    NiPointerRef spWorkbenchContainerRef;
    SharedContainersArray SharedContainersA;

protected:
    void RemoveItemFromWorkshopContainers(TESBoundObject* apObj, unsigned int auiCount);
};

unsigned int TESObjectREFR_GetInventoryObjectCount(TESObjectREFR* apObject, TESBoundObject* apItem);
void BSTArrayBase_ctor(BSTArrayBase* apBase);
void BSTArrayBase_dtor(BSTArrayBase* apBase);
void BSTSmallArrayHeapAllocatorCore_Deallocate(RemoveItemData::StackData* apAllocator);

// src: PC_PDB_2019 0x140bec360
void WorkbenchMenuBase::RemoveItemFromWorkshopContainers(TESBoundObject* apObj, unsigned int auiCount) {
    if (apObj != 0) {
        unsigned int uiRemaining = auiCount;
        if (uiRemaining != 0) {
            BSPointerHandle removedHandle;
                        SharedContainersIterator it[1];
            it[0] = SharedContainersA.begin();
            NiPointerRef* itEnd = SharedContainersA.end();
            for (; it[0].pCurrent != itEnd; ++it[0].pCurrent) {
                NiPointerRef& spRef = *it[0].pCurrent;
                TESObjectREFR* pObject = spRef.m_pObject;
                if (pObject != 0) {
                    pObject->handleRefObject.IncRefCount();
                    unsigned int uiHave = TESObjectREFR_GetInventoryObjectCount(pObject, apObj);
                    unsigned int uiNumber = uiHave < uiRemaining ? uiHave : uiRemaining;

                    RemoveItemData remdata;
                    remdata.stackData.uiCapacity = 0;
                    remdata.stackData.uiUsingInternalBuffer |= 1;
                    BSTArrayBase_ctor(&remdata.stackData.base);
                    remdata.pObject = apObj;
                    remdata.iNumber = uiNumber;
                    remdata.eReason = IRR_NONE;
                    remdata.pOtherContainer = 0;
                    remdata.pDropLoc = 0;
                    remdata.pRotate = 0;

                    pObject->RemoveItem(&removedHandle, &remdata);
                    uiRemaining -= uiNumber;

                    if (remdata.stackData.uiUsingInternalBuffer != 0 || remdata.stackData.pExternal != 0) {
                        BSTSmallArrayHeapAllocatorCore_Deallocate(&remdata.stackData);
                        remdata.stackData.base.size = 0;
                    }
                    BSTArrayBase_dtor(&remdata.stackData.base);
                }
                if (uiRemaining == 0) {
                    if (pObject != 0) pObject->handleRefObject.DecRefCount();
                    break;
                }
                if (pObject != 0) pObject->handleRefObject.DecRefCount();
            }
        }
    }
}
}   // namespace ns_WorkbenchMenuBase_RemoveItemFromWorkshopContainers

// @f4 0x140bec530  game/interface/menus/WorkbenchMenuBase.cpp:475
namespace ns_StopBackgroundSoundLoop {
void BSSoundHandle_Stop(void*);
uint8_t BSSoundHandle_IsValid(void*);

void StopBackgroundSoundLoop(void* apContext)
{
    if (BSSoundHandle_IsValid(apContext) != 0) {
        BSSoundHandle_Stop(apContext);
    }
}
}   // namespace ns_StopBackgroundSoundLoop

// @f4 0x140bec580  game/interface/menus/WorkbenchMenuBase.cpp:605
namespace ns_WorkbenchMenuBase_lambda_7a9d09f8_operator_call {
void BGSInventoryList_AddItem_ExtraDataList(char*, char*, uint16_t, char*, uint16_t);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t WorkbenchMenuBase_lambda_7a9d09f8_operator_call(char* self, char* arItemPair)
{
    char* value1 = *reinterpret_cast<char**>((self + 0x8));
    uint16_t value2 = *reinterpret_cast<uint16_t*>((arItemPair + 0x8));
    char* value3 = *reinterpret_cast<char**>(arItemPair);
    char* value4 = *reinterpret_cast<char**>((value1 + 0x300));
    char* value5 = *reinterpret_cast<char**>(self);
    BGSInventoryList_AddItem_ExtraDataList(value5, value3, value2, value4, 0);
    return BSContainer::Continue;
}
}   // namespace ns_WorkbenchMenuBase_lambda_7a9d09f8_operator_call

// @f4 0x140bec6e0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_WorkbenchMenuBase_lambda_bb6d3378_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool WorkbenchMenuBase_lambda_bb6d3378_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_WorkbenchMenuBase_lambda_bb6d3378_operator_call

// @f4 0x140bec760  bsmain/BSQueuedResourceCollection.h:216
namespace ns_WorkbenchMenuBase_lambda_ad24f9d8_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool WorkbenchMenuBase_lambda_ad24f9d8_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_WorkbenchMenuBase_lambda_ad24f9d8_operator_call

// @f4 0x140bec7e0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_WorkbenchMenuBase_lambda_6f88caec_operator_call {
struct TrackedObject;

// Registry inside the global manager at 0x200.
struct ObjectRegistry
{
    uint8_t registryData[0x8];
};

// Global manager owning the registry.
struct RegistryManager
{
    uint8_t pad000[0x200];
    ObjectRegistry registry;  // 0x200
};

extern RegistryManager* BSTSingletonSDMBase_pinstanceS_BSTextureDB;

void BSResource_Streamer_RescheduleEntry_NiTexture(ObjectRegistry* registry, TrackedObject* object, uint32_t id);

// Visitor callback: registers each present object under the id; returns false to keep visiting.
bool WorkbenchMenuBase_lambda_6f88caec_operator_call(const uint32_t* id, TrackedObject* const* aHandle)
{
    if (*aHandle)
        BSResource_Streamer_RescheduleEntry_NiTexture(&BSTSingletonSDMBase_pinstanceS_BSTextureDB->registry, *aHandle, *id);
    return false;
}
}   // namespace ns_WorkbenchMenuBase_lambda_6f88caec_operator_call

// @f4 0x140bec860  bsmain/BSQueuedResourceCollection.h:216
namespace ns_WorkbenchMenuBase_lambda_f767946a_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
void BSResource_Streamer_RescheduleEntry_BSShaderData(void* apList, void* apObject, unsigned int auiValue);

bool WorkbenchMenuBase_lambda_f767946a_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSShaderData(BSTSingletonSDMBase_pinstanceS_BSMaterialDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_WorkbenchMenuBase_lambda_f767946a_operator_call

// @f4 0x140bec8e0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_WorkbenchMenuBase_lambda_f4167d20_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool WorkbenchMenuBase_lambda_f4167d20_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_WorkbenchMenuBase_lambda_f4167d20_operator_call

// @f4 0x140bec970  bsmain/BSQueuedResourceCollection.h:251
namespace ns_WorkbenchMenuBase_lambda_c47276b8_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool WorkbenchMenuBase_lambda_c47276b8_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_WorkbenchMenuBase_lambda_c47276b8_operator_call

// @f4 0x140bec9c0  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool WorkbenchMenuBase_lambda_c47276b8_helper_func_cdecl(ManagedObject* const& object)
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

// @f4 0x140beca20  bsmain/BSQueuedResourceCollection.h:251
namespace ns_WorkbenchMenuBase_lambda_7f2f6d94_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool WorkbenchMenuBase_lambda_7f2f6d94_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_WorkbenchMenuBase_lambda_7f2f6d94_operator_call

// @f4 0x140beca70  bsmain/BSQueuedResourceCollection.h:251
namespace ns_WorkbenchMenuBase_lambda_7f2f6d94_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool WorkbenchMenuBase_lambda_7f2f6d94_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_WorkbenchMenuBase_lambda_7f2f6d94_helper_func_cdecl

// @f4 0x140becad0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_WorkbenchMenuBase_lambda_57cb0f84_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool WorkbenchMenuBase_lambda_57cb0f84_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
    return true;
}
}   // namespace ns_WorkbenchMenuBase_lambda_57cb0f84_operator_call

// @f4 0x140becaf0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_WorkbenchMenuBase_lambda_57cb0f84_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool WorkbenchMenuBase_lambda_57cb0f84_helper_func_cdecl(EventSink* aHandle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
    return true;
}
}   // namespace ns_WorkbenchMenuBase_lambda_57cb0f84_helper_func_cdecl

// @f4 0x140becb20  bsmain/BSQueuedResourceCollection.h:251
namespace ns_WorkbenchMenuBase_lambda_01dba64e_operator_call {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
extern void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* database, void** handle);

bool WorkbenchMenuBase_lambda_01dba64e_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, aHandle);
    return true;
}
}   // namespace ns_WorkbenchMenuBase_lambda_01dba64e_operator_call

// @f4 0x140becb40  bsmain/BSQueuedResourceCollection.h:251
namespace ns_WorkbenchMenuBase_lambda_01dba64e_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool WorkbenchMenuBase_lambda_01dba64e_helper_func_cdecl(EventSink* aHandle)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, aHandle);
    return true;
}
}   // namespace ns_WorkbenchMenuBase_lambda_01dba64e_helper_func_cdecl

// @f4 0x140becb90  bsmain/BSQueuedResourceCollection.h:251
namespace ns_WorkbenchMenuBase_lambda_a3da316f_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool WorkbenchMenuBase_lambda_a3da316f_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_WorkbenchMenuBase_lambda_a3da316f_operator_call

// @f4 0x140becbb0  bsmain/BSQueuedResourceCollection.h:251
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool WorkbenchMenuBase_lambda_a3da316f_helper_func_cdecl(EventSink* sink)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, sink);
    return true;
}

// @f4 0x140becc20  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_NiPointer_TESObjectREFR_PlayerCharacter {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct NiRefObject;
struct Object6;

struct Object
{
    void** m0;
    uint32_t m8;
    uint8_t padc[0x4];
    uint8_t m10;
};

struct Object2
{
    Object3* m0;
};

struct Object3
{
    uint8_t pad0[0x20];
    uint8_t m20;
    uint8_t pad21[0x7];
    int32_t m28;
};

struct Object4
{
    Object3* m0;
};

struct NiRefObject
{
    virtual void vf0();
    virtual void* DeleteThis();
    int32_t m_uiRefCount;
};

struct Object6
{
    virtual void vf0();
    virtual void* DeleteThis();
    int32_t m_uiRefCount;
};

struct StackObj20
{
    void* m0;
    void* m8;
};

extern unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
uint32_t BSTArrayBase_AddUninitialized(void*, void*, uint32_t, uint32_t);

uint32_t BSTArray_Add_NiPointer_TESObjectREFR_PlayerCharacter(Object* aP0, Object2* apArg1)
{
    StackObj20 allocatorFunctor;
    allocatorFunctor.m0 = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    allocatorFunctor.m8 = aP0;

    uint32_t index = BSTArrayBase_AddUninitialized((uint8_t*)aP0 + 0x10, &allocatorFunctor, aP0->m8, 8);
    int32_t decrementValue = -1;

    if (index != 0xffffffff)
    {
        Object3* item = apArg1->m0;
        if (item != 0)
        {
            _InterlockedIncrement((long*)&item->m28);
        }

        Object4* destination = (Object4*)(aP0->m0 + index);
        if (destination != 0)
        {
            destination->m0 = item;
            if (item != 0)
            {
                _InterlockedIncrement((long*)&item->m28);
            }
        }

        if (item != 0)
        {
            NiRefObject* refCount = (NiRefObject*)((uint8_t*)item + 0x20);
            int32_t oldCount = _InterlockedExchangeAdd((long*)&refCount->m_uiRefCount, decrementValue);
            if (((oldCount - 1) & 0x3ff) == 0)
            {
                refCount->DeleteThis();
            }
        }
    }

    if (apArg1->m0 != 0)
    {
        Object6* refCount = (Object6*)((uint8_t*)apArg1->m0 + 0x20);
        if ((((_InterlockedExchangeAdd((long*)&refCount->m_uiRefCount, decrementValue)) - 1) & 0x3ff) == 0)
        {
            refCount->DeleteThis();
        }
    }

    return index;
}
}   // namespace ns_BSTArray_Add_NiPointer_TESObjectREFR_PlayerCharacter

// @f4 0x140bece00  bscore/bstarrayalg.inl:49
namespace ns_ArrayPartitionRecursive_lambda_1285365f {
enum { miscellaneousForm = 35 };
struct Form {
  char header[26];
  unsigned char type;
};
struct MiscItem : Form {
  char boundObjectAndComponents[181];
  int value;
  char weightComponent[12];
  float weight;
};
struct Entry {
  Form *item;
  void *data;
};
extern bool bReverseSort;
struct ItemOrder {
  static int compare(const Entry &left, const Entry &right) {

    int result = 0;
    if (left.item->type == miscellaneousForm &&
        right.item->type != miscellaneousForm)
      return -1;
    if (left.item->type != miscellaneousForm &&
        right.item->type == miscellaneousForm)
      return 1;
    if (left.item->type == miscellaneousForm &&
        right.item->type == miscellaneousForm) {
      const MiscItem *a = static_cast<const MiscItem *>(left.item);
      const MiscItem *b = static_cast<const MiscItem *>(right.item);
      result = a->value - b->value;
      if (!result)
        result = static_cast<int>(b->weight - a->weight);
    }
    return result;
  }
};
struct Entries {
  Entry *entries;
  Entry &operator[](unsigned index) const { return entries[index]; }
};
extern void BSTArrayInternal_SwapElements(void *left, void *right, void *temporary,
                          unsigned itemSize);

unsigned ArrayPartitionRecursive_lambda_1285365f(Entries &arArray, const ItemOrder &arFunctor, unsigned aiLowIndex,
                       unsigned aiHighIndex) {
  unsigned left = aiLowIndex;
  const Entry &pivot = arArray[aiLowIndex];
  Entry temporary;
  unsigned last = aiHighIndex;
  while (left < last) {
    while (left < last &&
           ((bReverseSort ? -1 : 1) * arFunctor.compare(arArray[last], pivot) > 0))
      --last;
    while (left < last &&
           (bReverseSort ? -1 : 1) * arFunctor.compare(arArray[left], pivot) <= 0)
      ++left;
    if (left < last)
      BSTArrayInternal_SwapElements(&arArray[left], &arArray[last], &temporary, sizeof(temporary));
  }
  BSTArrayInternal_SwapElements(&arArray[aiLowIndex], &arArray[last], &temporary, sizeof(temporary));
  return last;
}
}   // namespace ns_ArrayPartitionRecursive_lambda_1285365f

// @f4 0x140bed200  bscore/bstarrayalg.inl:49
namespace ns_ArrayPartitionRecursive_lambda_566394d5 {
// src: PC_PDB_2019 0x140bed200

class TESFileArray;
class TESForm {
public:
	void* vfptr;
	TESFileArray* SourceFiles;
	unsigned int iFormFlags;
	unsigned int iFormID;
	unsigned short sInGameFormFlags;
	unsigned char cFormType;

	bool GetFlag(unsigned int aiBit) const { return (iFormFlags >> aiBit) & 1; }
};

class TESBoundObject : public TESForm {
};

class BGSInventoryItem {
public:
	TESBoundObject* pObject;
	void* spStackData;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
	T& operator[](uint32_t aiIndex) { T* pData = static_cast<T*>(Allocator::data); return pData[aiIndex]; }
};

namespace BSTArrayInternal {
	void SwapElements(void* apFirst, void* apSecond, void* apTemp, uint32_t aiSize);
}

struct InventoryItemFunctor {
	static bool Matches(const TESBoundObject* apObject)
	{
		return apObject && apObject->cFormType == 0x23 && apObject->GetFlag(7);
	}

	bool operator()(const BGSInventoryItem& arLeft, const BGSInventoryItem& arRight) const
	{
		const TESBoundObject* pLeft = arLeft.pObject;
		const TESBoundObject* pRight = arRight.pObject;
		return Matches(pLeft) && !Matches(pRight);
	}
};

template <class T, class Functor, class Allocator>
unsigned int ArrayPartitionRecursive(BSTArray<T, Allocator>& arArray, const Functor& arFunctor, unsigned int aiLowIndex, unsigned int aiHighIndex)
{
	unsigned int uiLow = aiLowIndex;
	unsigned int uiHigh = aiHighIndex;
	T kTemp;
	T& kPivot = arArray[aiLowIndex];

	while (uiLow < uiHigh) {
		while (uiLow < uiHigh && arFunctor(arArray[uiHigh], kPivot))
			--uiHigh;
		while (uiLow < uiHigh && !arFunctor(arArray[uiLow], kPivot))
			++uiLow;
		if (uiLow < uiHigh)
			BSTArrayInternal::SwapElements(&arArray[uiLow], &arArray[uiHigh], &kTemp, sizeof(T));
	}
	BSTArrayInternal::SwapElements(&arArray[aiLowIndex], &arArray[uiHigh], &kTemp, sizeof(T));
	return uiHigh;
}

template unsigned int ArrayPartitionRecursive<BGSInventoryItem, InventoryItemFunctor, BSTArrayHeapAllocator>(BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>&, const InventoryItemFunctor&, unsigned int, unsigned int);
}   // namespace ns_ArrayPartitionRecursive_lambda_566394d5

// @f4 0x140bed340  bscore/bstarrayalg.inl:75
namespace ns_ArrayQuickSortRecursive_lambda_1285365f {
unsigned int ArrayPartitionRecursive_lambda_1285365f(SortedRange* range, void* items, unsigned int low, unsigned int high);

void ArrayQuickSortRecursive_lambda_1285365f(SortedRange* arArray, void* arFunctor, unsigned int aiLowIndex, unsigned int aiHighIndex)
{
    while (aiLowIndex < aiHighIndex) {
        unsigned int split = ArrayPartitionRecursive_lambda_1285365f(arArray, arFunctor, aiLowIndex, aiHighIndex);
        if (split != 0) {
            ArrayQuickSortRecursive_lambda_1285365f(arArray, arFunctor, aiLowIndex, split - 1);
        }
        if (split >= arArray->count - 1) {
            break;
        }
        aiLowIndex = split + 1;
    }
}
}   // namespace ns_ArrayQuickSortRecursive_lambda_1285365f

// @f4 0x140bed3d0  bscore/bstarrayalg.inl:75
namespace ns_ArrayQuickSortRecursive_lambda_566394d5 {
unsigned int ArrayPartitionRecursive_lambda_566394d5(SortedRange* range, void* items, unsigned int low, unsigned int high);

void ArrayQuickSortRecursive_lambda_566394d5(SortedRange* arArray, void* arFunctor, unsigned int aiLowIndex, unsigned int aiHighIndex)
{
    while (aiLowIndex < aiHighIndex) {
        unsigned int split = ArrayPartitionRecursive_lambda_566394d5(arArray, arFunctor, aiLowIndex, aiHighIndex);
        if (split != 0) {
            ArrayQuickSortRecursive_lambda_566394d5(arArray, arFunctor, aiLowIndex, split - 1);
        }
        if (split >= arArray->count - 1) {
            break;
        }
        aiLowIndex = split + 1;
    }
}
}   // namespace ns_ArrayQuickSortRecursive_lambda_566394d5

// @f4 0x140bed4f0  bscore/BSTArray.inl:166
namespace ns_BSTArray_CopyTo_BGSPerk {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, Unknown_Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// A position in a BSTArray.
template <class T>
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    T* item;
};

// An item of the array: a pointer and a 32-bit value.
struct Unknown_Item {
    Unknown_Item(const Unknown_Item& other) : unk00(other.unk00), unk08(other.unk08) {}
    Unknown_Item& operator=(const Unknown_Item& other)
    {
        if (&other != this) {
            unk00 = other.unk00;
            unk08 = other.unk08;
        }
        return *this;
    }

    void* unk00;
    uint32_t unk08;
};

// A BSTArray of 16-byte items on the heap allocator.
class Unknown {
public:
    Unknown_Iterator<const Unknown_Item> begin() const
    {
        const Unknown_Item* first = nullptr;
        if (base.size) {
            first = Data();
        }
        return Unknown_Iterator<const Unknown_Item>(first);
    }
    Unknown_Iterator<const Unknown_Item> end() const
    {
        const Unknown_Item* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = Data() + base.size;
        }
        return Unknown_Iterator<const Unknown_Item>(last);
    }

    Unknown_Item* Data() const { return static_cast<Unknown_Item*>(allocator.data); }
    Unknown_Item& operator[](uint32_t index) const { return Data()[index]; }

    void BSTArray_BSTTuple_BGSPerk_unsigned_int_BSTArrayHeapAllocator_SetSize(uint32_t count);

    void Push(const Unknown_Item& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, 16);
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            new (Data() + index) Unknown_Item(item);
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Copies source into dest, reusing dest's items and growing its block first when it is too small; false when the
// block could not grow.
bool BSTArray_CopyTo_BGSPerk(const Unknown& source, Unknown& arDestArray)
{
    if (arDestArray.base.size >= source.base.size) {
        uint32_t i = 0;
        for (auto& item : source) {
            arDestArray[i++] = item;
        }
        arDestArray.BSTArray_BSTTuple_BGSPerk_unsigned_int_BSTArrayHeapAllocator_SetSize(source.base.size);
        return true;
    }
    if (arDestArray.allocator.capacity < source.base.size) {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &arDestArray.allocator;
        bool grown = BSTArrayBase_SetAllocSize(&arDestArray.base, functor, arDestArray.allocator.capacity, source.base.size, 16);
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (!grown) {
            return false;
        }
    }
    uint32_t i = 0;
    uint32_t count = arDestArray.base.size;
    for (auto& item : source) {
        if (i < count) {
            arDestArray[i++] = item;
        } else {
            arDestArray.Push(item);
        }
    }
    return true;
}
}   // namespace ns_BSTArray_CopyTo_BGSPerk

// @f4 0x140bed680  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_7a9d09f8 {
struct Tuple {
    void* first;
    uint16_t second;
};

struct Array {
    void* allocator;
    Tuple* data;
    uint32_t cap;
    uint32_t pad;
    uint32_t size;

    inline Tuple* begin() { return size == 0 ? 0 : data; }
    inline Tuple* end() { return size == 0 ? 0 : data + size; }
};

class ExtraDataList;
struct WorkbenchMenuBase {
    char pad[0x300];
    ExtraDataList* spRecipeExtraDataList;
};

struct Ctx {
    void* a;
    WorkbenchMenuBase* b;
};

void BGSInventoryList_AddItem_ExtraDataList(void* a, void* first, uint32_t second, void* extraList, uint16_t flag);

int BSTArray_ForEach_lambda_7a9d09f8(Array* arr, Ctx* functor)
{
    Tuple* it = arr->begin();
    Tuple* last = arr->end();
    for (; it != last; ++it) {
        void* first = it->first;
        uint32_t second = it->second;
        BGSInventoryList_AddItem_ExtraDataList(functor->a, first, second, functor->b->spRecipeExtraDataList, 0);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_lambda_7a9d09f8

// @f4 0x140bed720  bscore/bstarrayalg.inl:99
namespace ns_QuickSort_BGSInventoryItem_lambda_1285365f_BSTArrayHeapAllocator {
uint32_t ArrayPartitionRecursive_lambda_1285365f(CountedList* list, void* key, uint32_t first, uint32_t last);
void ArrayQuickSortRecursive_lambda_1285365f(CountedList* list, void* key, uint32_t first, uint32_t last);

void QuickSort_BGSInventoryItem_lambda_1285365f_BSTArrayHeapAllocator(CountedList* arArray, void* arFunctor) {
    uint32_t count = arArray->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = ArrayPartitionRecursive_lambda_1285365f(arArray, arFunctor, 0, last);
            if (found != 0) {
                ArrayQuickSortRecursive_lambda_1285365f(arArray, arFunctor, 0, found - 1);
            }
            if (found < arArray->count - 1) {
                ArrayQuickSortRecursive_lambda_1285365f(arArray, arFunctor, found + 1, last);
            }
        }
    }
}
}   // namespace ns_QuickSort_BGSInventoryItem_lambda_1285365f_BSTArrayHeapAllocator

// @f4 0x140bed7a0  bscore/bstarrayalg.inl:99
namespace ns_QuickSort_BGSInventoryItem_lambda_566394d5_BSTArrayHeapAllocator {
uint32_t ArrayPartitionRecursive_lambda_566394d5(CountedList* list, void* key, uint32_t first, uint32_t last);
void ArrayQuickSortRecursive_lambda_566394d5(CountedList* list, void* key, uint32_t first, uint32_t last);

void QuickSort_BGSInventoryItem_lambda_566394d5_BSTArrayHeapAllocator(CountedList* arArray, void* arFunctor) {
    uint32_t count = arArray->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = ArrayPartitionRecursive_lambda_566394d5(arArray, arFunctor, 0, last);
            if (found != 0) {
                ArrayQuickSortRecursive_lambda_566394d5(arArray, arFunctor, 0, found - 1);
            }
            if (found < arArray->count - 1) {
                ArrayQuickSortRecursive_lambda_566394d5(arArray, arFunctor, found + 1, last);
            }
        }
    }
}
}   // namespace ns_QuickSort_BGSInventoryItem_lambda_566394d5_BSTArrayHeapAllocator

// @f4 0x140bed850  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTTuple_BGSPerk_unsigned_int_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTTuple_BGSPerk_unsigned_int_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTTuple_BGSPerk_unsigned_int_BSTArrayHeapAllocator_ctor

// @f4 0x140bed8b0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTTuple_BGSPerk_unsigned_int_BSTArrayHeapAllocator_dtor {
struct BSTTupleBGSPerkUint;  // BSTTuple<BGSPerk*,uint>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTTuple<BGSPerk*,uint>, BSTArrayHeapAllocator>
struct BSTTupleBGSPerkUintArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTTuple_BGSPerk_unsigned_int_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTTupleBGSPerkUintArray::BSTArray_BSTTuple_BGSPerk_unsigned_int_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTTuple_BGSPerk_unsigned_int_BSTArrayHeapAllocator_dtor

// @f4 0x140bed9d0
namespace ns_WorkbenchMenuBase_scalar_deleting_dtor {
extern "C" void WorkbenchMenuBase_dtor(void *obj);

extern "C" AllocatorStub *Scaleform_Memory_pGlobalHeap;

struct WorkbenchMenuBase
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *WorkbenchMenuBase_scalar_deleting_dtor(unsigned int flag);
};

void *WorkbenchMenuBase::WorkbenchMenuBase_scalar_deleting_dtor(unsigned int flag)
{
    WorkbenchMenuBase_dtor(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}
}   // namespace ns_WorkbenchMenuBase_scalar_deleting_dtor

// @f4 0x140beda10  bscore/BSTArray.inl:602
namespace ns_BSTArray_BSTTuple_BGSPerk_unsigned_int_BSTArrayHeapAllocator_Add_WorkbenchMenuBase {
// BSTTuple<BGSPerk*,uint>
struct BSTTupleBGSPerkUint {
    BSTTupleBGSPerkUint(const BSTTupleBGSPerkUint& other)
    {
        value0 = other.value0;
        value1 = other.value1;
    }

    uint64_t value0;
    uint32_t value1;
};

// BSTArray<BSTTuple<BGSPerk*,uint>, BSTArrayHeapAllocator>
struct BSTTupleBGSPerkUintArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTTupleBGSPerkUint&& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Moves item to the end of the array (growing the block when needed); returns its index.
uint32_t BSTTupleBGSPerkUintArray::Add(BSTTupleBGSPerkUint&& amValue)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTTupleBGSPerkUint));
    new (&static_cast<BSTTupleBGSPerkUint*>(data)[index]) BSTTupleBGSPerkUint(amValue);
    return index;
}
}   // namespace ns_BSTArray_BSTTuple_BGSPerk_unsigned_int_BSTArrayHeapAllocator_Add_WorkbenchMenuBase

// @f4 0x140beda70  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTTuple_BGSPerk_unsigned_int_BSTArrayHeapAllocator_Add_WorkbenchMenuBase_2 {
// BSTTuple<BGSPerk*,uint>
struct BSTTupleBGSPerkUint {
    BSTTupleBGSPerkUint(const BSTTupleBGSPerkUint& other)
    {
        value0 = other.value0;
        value1 = other.value1;
    }

    uint64_t value0;
    uint32_t value1;
};

// BSTArray<BSTTuple<BGSPerk*,uint>, BSTArrayHeapAllocator>
struct BSTTupleBGSPerkUintArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const BSTTupleBGSPerkUint& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BSTTupleBGSPerkUintArray::Add(const BSTTupleBGSPerkUint& aValue)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTTupleBGSPerkUint));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTTupleBGSPerkUint*>(data)[index]) BSTTupleBGSPerkUint(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_BSTTuple_BGSPerk_unsigned_int_BSTArrayHeapAllocator_Add_WorkbenchMenuBase_2

// @f4 0x140bedad0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BGSPerk {
uint32_t BSTArrayBase_AddUninitialized(char*, void*, uint32_t, uint32_t);
extern char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t BSTArray_AddUninitialized_BGSPerk(char* self)
{
    struct Local20 {
        char* f0;
        char* f8;
    };
    Local20 out1;
    uint32_t value1 = *reinterpret_cast<uint32_t*>((self + 0x8));
    out1.f8 = self;
    out1.f0 = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    uint32_t result2 = BSTArrayBase_AddUninitialized((self + 0x10), &out1, value1, 0x10);
    return result2;
}
}   // namespace ns_BSTArray_AddUninitialized_BGSPerk

// @f4 0x140bedb10  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTTuple_BGSPerk_unsigned_int_BSTArrayHeapAllocator_Clear {
struct BSTTupleBGSPerkUint;  // BSTTuple<BGSPerk*,uint>

// BSTArray<BSTTuple<BGSPerk*,uint>, BSTArrayHeapAllocator>
struct BSTTupleBGSPerkUintArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTTupleBGSPerkUintArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTTuple_BGSPerk_unsigned_int_BSTArrayHeapAllocator_Clear

// @f4 0x140bedb80  bsmenu/InterfaceStrings.h:131
extern int InterfaceStrings_QRobotModMenu_local_static_guard;
extern unsigned char InterfaceStrings_QRobotModMenu_RobotModMenuStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_InterfaceStrings_QRobotModMenu_RobotModMenuStr();

void* InterfaceStrings_QRobotModMenu()
{
    if ((InterfaceStrings_QRobotModMenu_local_static_guard & 1) == 0)
    {
        InterfaceStrings_QRobotModMenu_local_static_guard = InterfaceStrings_QRobotModMenu_local_static_guard | 1;
        BSFixedString_ctor_char(InterfaceStrings_QRobotModMenu_RobotModMenuStr, "RobotModMenu");
        atexit_atonexit(atexit_InterfaceStrings_QRobotModMenu_RobotModMenuStr);
    }
    return InterfaceStrings_QRobotModMenu_RobotModMenuStr;
}

// @f4 0x140bedc00  bscore/BSTArray.inl:451
namespace ns_BSTArray_SetAllocSize_BGSPerk {
struct BSTTupleBGSPerkUint;  // BSTTuple<BGSPerk*,uint>
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<BSTTuple<BGSPerk*,uint>, BSTArrayHeapAllocator>
struct BSTTupleBGSPerkUintArray : BSTArrayHeapAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void BSTTupleBGSPerkUintArray::SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    BSTArrayBase_SetAllocSize(*this, allocator, currentCapacity, aiAllocSize, 16  /* sizeof(BSTTuple<BGSPerk*,uint>) */);
}
}   // namespace ns_BSTArray_SetAllocSize_BGSPerk

// @f4 0x140bedc40  bscore/BSTArray.inl:380
namespace ns_BSTArray_BSTTuple_BGSPerk_unsigned_int_BSTArrayHeapAllocator_SetSize {
struct BSTTupleBGSPerkUint;  // BSTTuple<BGSPerk*,uint>
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<BSTTuple<BGSPerk*,uint>, BSTArrayHeapAllocator>
struct BSTTupleBGSPerkUintArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool BSTTupleBGSPerkUintArray::SetSize(uint32_t aiNewSize)
{
    bool result = true;
    if (aiNewSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (aiNewSize == size) {
        result = true;
    } else if (aiNewSize > capacity) {
        if (capacity == 0) {
            result = BSTArrayHeapAllocator_Allocate(this, aiNewSize, 16  /* sizeof(BSTTuple<BGSPerk*,uint>) */);
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, 16  /* sizeof(BSTTuple<BGSPerk*,uint>) */);
        }
    }
    if (result) {
        size = aiNewSize;
    }
    return result;
}
}   // namespace ns_BSTArray_BSTTuple_BGSPerk_unsigned_int_BSTArrayHeapAllocator_SetSize

// @f4 0x140bedcd0  bscore/BSTArray.inl:1300
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_Swap {
struct Record16 {
    uint8_t unknown000[0x10];
};

struct RecordArray {
    Record16* elements;
};

void BSTArrayInternal_SwapElements(Record16* first, Record16* second, Record16* result, uint64_t size);

void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_Swap(RecordArray* object, uint32_t aiIndex1, uint32_t aiIndex2)
{
    Record16 result;
    BSTArrayInternal_SwapElements(object->elements + aiIndex1, object->elements + aiIndex2, &result, sizeof(Record16));
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_Swap

// @f4 0x140bedd10  bscore/BSTArray.inl:1231
namespace ns_BSTArrayInternal_SwapItems_BGSInventoryItem_16_Swap {
void BSTArrayInternal_SwapElements(void* apA, void* apB, void* apBuffer, unsigned int auiSize);

void BSTArrayInternal_SwapItems_BGSInventoryItem_16_Swap(void* apItem1, void* apItem2)
{
	char tempBuffer[16];
	BSTArrayInternal_SwapElements(apItem1, apItem2, tempBuffer, 16);
}
}   // namespace ns_BSTArrayInternal_SwapItems_BGSInventoryItem_16_Swap
