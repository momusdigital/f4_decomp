// Functions of game/interface/menus/VATSMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BaseFormComponent.h"
#include <string.h>
#include "BSSpinLock.h"
#include <intrin.h>
#include "NiObject.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "BSPointerHandle.h"
#include "BSTEventSink.h"
#include "IAnimationGraphManagerHolder.h"
#include "IKeywordFormBase.h"
#include <type_traits>
#include "Setting.h"
#include "BSTArray.h"
#include "TESObjectREFR.h"
#include "BSFixedString.h"
#include <stdint.h>
#include <new>
#include <memory>
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include <windows.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <emmintrin.h>
#include <xmmintrin.h>
#include "shared/AllocatorStub.h"
#include "shared/ArrayCount.h"
#include "shared/BSPointerHandleManagerInterface.h"
#include "shared/BSTArrayIterator.h"
#include "shared/CountedList.h"
#include "shared/EntryManager.h"
#include "shared/Form.h"
#include "shared/HandleOwner.h"
#include "shared/LookupKey.h"
#include "shared/ManagedObject.h"
#include "shared/RefCounted.h"
#include "shared/SortList.h"
#include "shared/SortedRange.h"
#include "shared/Sorter.h"
#include "NiAVObject.h"
#include "NiPointer.h"
#include "shared/HandleManager.h"
#include "shared/TESObjectWEAP.h"
#include "shared/MemoryHeap.h"
#include "shared/BGSEquipIndex.h"
#include "shared/BGSObjectInstance.h"
#include "BSTSingletonImplicit.h"
#include "BSIntrusiveRefCounted.h"
#include "shared/SmartPtr.h"
#include "BSTEventSource.h"
#include "shared/BGSObjectInstanceT.h"
#include "Actor.h"
#include "types/BSInputEnableManager.h"
#include "types/PlayerCamera.h"
#include "types/VatsEffectControl.h"
#include "types/Projectile.h"
#include "types/BGSKeyword.h"
#include "types/BGSPerk.h"
#include "shared/BGSLocalizedString.h"
#include "types/BSUtilities.h"
#include "types/BGSDefaultObject.h"
#include "types/HUDDataBase.h"
#include "types/BGSBodyPart.h"
#include "types/bhkCollisionQueryResultHandle.h"
#include "types/bhkCollisionQueryResult.h"
#include "types/BSGFxShaderFXTarget.h"
#include "types/VatsEffectTarget.h"
#include "types/ImageSpaceModifierInstanceForm.h"
#include "types/TBO_InstanceData.h"
#include "enums/BSContainer.h"
#include "enums/BSEventNotifyControl.h"
#include "enums/HUDDataClass.h"
#include "enums/INPUT_EVENT_TYPE.h"
#include "enums/UI_MESSAGE_TYPE.h"
#include "enums/UserEvents.h"
#include "enums/VATSMenuPrivate.h"

// @f4 0x140bd38f0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_VATSMenu_lambda_3917b636_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool VATSMenu_lambda_3917b636_operator_call(HandleOwner* owner, void** aHandle)
{
    void* entry = *aHandle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_NiNode((char*)BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_VATSMenu_lambda_3917b636_operator_call

// @f4 0x140bd3940  bsmain/BSQueuedResourceCollection.h:251
namespace ns_VATSMenu_lambda_4b841932_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool VATSMenu_lambda_4b841932_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_VATSMenu_lambda_4b841932_operator_call

// @f4 0x140bd39b0  bsmain/Setting.h:704
namespace ns_VATSMenu_lambda_b4f61d57_operator_call {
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

int VATSMenu_lambda_b4f61d57_operator_call(FlagHolder14b5* self, void* unused, void* apSetting)
{
    if (apSetting != NULL) {
        void* a = apSetting;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace ns_VATSMenu_lambda_b4f61d57_operator_call

// @f4 0x140bd3a10  bsmain/Setting.h:728
namespace ns_VATSMenu_lambda_8070c6ed_operator_call {
// VATSMenu_lambda_8070c6ed_operator_call: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item;

class Checker {
public:
    virtual void Unk00();
    virtual void Add();
    virtual void Remove();
    virtual void WriteSetting();
    virtual bool ReadSetting(Item* a_item);  // 20
};

struct Callback {
    bool*              result;   // 00
    Checker* checker;  // 08

    uint32_t VATSMenu_lambda_8070c6ed_operator_call(void* a_key, Item* a_item);
};

uint32_t Callback::VATSMenu_lambda_8070c6ed_operator_call(void* a_key, Item* apSetting)
{
    if (apSetting) {
        *result &= checker->ReadSetting(apSetting);
    }
    return BSContainer::Continue;
}
}   // namespace ns_VATSMenu_lambda_8070c6ed_operator_call

// @f4 0x140bd3be0  game/interface/menus/VATSMenu.cpp:3750
namespace ns_VATSMenu_dtor {
char* HUDMode_QVATS();
void SendHUDMessage_PopHudMode(char*);
void ControlMap_PopInputContext(char*, uint32_t);
void BSTEventSource_MenuOpenCloseEvent_UnregisterSink(char*, char*);
void GameMenuBase_dtor(char*);
extern char BSTEventSink_MenuOpenCloseEvent_vftable[];
extern char VATSMenu_vftable_SWFToCodeFunctionHandler[];
extern char VATSMenu_vftable_BSInputEventUser[];
extern char VATSMenu_vftable[];
extern char* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern char* BSTSingletonSDMBase_pinstanceS_ControlMap;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void VATSMenu_dtor(char* self)
{
    *reinterpret_cast<char**>(self) = VATSMenu_vftable_SWFToCodeFunctionHandler;
    *reinterpret_cast<char**>((self + 0x10)) = VATSMenu_vftable_BSInputEventUser;
    *reinterpret_cast<char**>((self + 0xE0)) = VATSMenu_vftable;
    char* result1 = HUDMode_QVATS();
    SendHUDMessage_PopHudMode(result1);
    char* value3 = BSTSingletonSDMBase_pinstanceS_ControlMap;
    ControlMap_PopInputContext(value3, UserEvents::ICI_VATS_PLAYBACK);
    char* value5 = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
    if (value5 != 0) {
        BSTEventSource_MenuOpenCloseEvent_UnregisterSink((value5 + 0x18), (self + 0xE0));
    }
    char* value8 = *reinterpret_cast<char**>((self + 0xE8));
    if (value8 != 0) {
        char* value9 = *reinterpret_cast<char**>(value8);
        (*reinterpret_cast<void (***)(char*, uint32_t)>(value8))[0](value8, 1);
    }
    *reinterpret_cast<char**>((self + 0xE0)) = BSTEventSink_MenuOpenCloseEvent_vftable;
    GameMenuBase_dtor(self);
}
}   // namespace ns_VATSMenu_dtor

// @f4 0x140bd3d30  game/interface/menus/VATSMenu.cpp:3850
// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void VATSMenu_ShouldHandleEvent(char* self)
{
    char* value1 = *reinterpret_cast<char**>((self + 0xD8));
    char* value2 = *reinterpret_cast<char**>((value1 + 0xB0));
    (*reinterpret_cast<void (***)(char*)>((value1 + 0xB0)))[1]((value1 + 0xB0));
}

// @f4 0x140bd3e60  game/interface/menus/VATSMenu.cpp:3889
// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void VATSMenu_HandleEvent_CursorMoveEvent(char* self)
{
    char* value1 = *reinterpret_cast<char**>((self + 0xD8));
    char* value2 = *reinterpret_cast<char**>((value1 + 0xB0));
    (*reinterpret_cast<void (***)(char*)>((value1 + 0xB0)))[5]((value1 + 0xB0));
}

// @f4 0x140bd3e80  game/interface/menus/VATSMenu.cpp:3894
// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void VATSMenu_HandleEvent_ThumbstickEvent(char* self)
{
    char* value1 = *reinterpret_cast<char**>((self + 0xD8));
    char* value2 = *reinterpret_cast<char**>((value1 + 0xB0));
    (*reinterpret_cast<void (***)(char*)>((value1 + 0xB0)))[4]((value1 + 0xB0));
}

// @f4 0x140bd3ea0  game/interface/menus/VATSMenu.cpp:3900
namespace ns_VATSMenu_ProcessEvent {
struct Target
{
    void* unk00;
    bool unk08;
};

struct Panel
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
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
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
};

struct VATSMenu
{
    void* unk00;
    Panel* panel;
};

struct Singleton
{
    void* unk00;
};

struct GlobalState
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint32_t mode;
};

struct Movie
{
    virtual void unk00() = 0;
    virtual void ProcessEvent() = 0;
    virtual void GetCurrentFrame() = 0;
    virtual void HasLooped() = 0;
    virtual void GotoFrame() = 0;
    virtual void GotoLabeledFrame() = 0;
    virtual void SetPlayState() = 0;
    virtual void GetPlayState() = 0;
    virtual void IsValid() = 0;
    virtual void SetVisible(bool enabled) = 0;
};

extern GlobalState* BSTSingletonSDMBase_pinstanceS_VATS;
extern void* BSTSingletonSDMBase_pinstanceS_ControlMap;
extern float real_42c80000;

Singleton* InterfaceStrings_QPauseMenu();
void* HUDMode_QVATS();
void SendHUDMessage_PopHudMode(void* object);
void SendHUDMessage_PushHudMode(void* object);
Movie* BSGFxObject_GetParentMovie(void* area);
void BSGFxObject_Invoke(void* area, const char* name, int flags);
void BSGFxDisplayObjectScopedUpdate_SetAlpha_BSTSmallArray(void* area, float value);
void ControlMap_PopInputContext(void* object, uint32_t index);
void ControlMap_PushInputContext(void* object, uint32_t index);

int VATSMenu_ProcessEvent(VATSMenu* context, Target* arEvent)
{
    if (arEvent->unk00 != InterfaceStrings_QPauseMenu()->unk00)
        return Continue;

    if (arEvent->unk08)
    {
        SendHUDMessage_PopHudMode(HUDMode_QVATS());
        Movie* element = BSGFxObject_GetParentMovie(&context->panel->unk08);
        element->SetVisible(false);
        BSGFxObject_Invoke(&context->panel->unk08, "HideButtonHelp", 0);
        BSGFxDisplayObjectScopedUpdate_SetAlpha_BSTSmallArray(&context->panel->unk280, 0.0f);
        ControlMap_PopInputContext(BSTSingletonSDMBase_pinstanceS_ControlMap, 13 + (BSTSingletonSDMBase_pinstanceS_VATS->mode == 1));
    }
    else
    {
        bool active = BSTSingletonSDMBase_pinstanceS_VATS->mode == 1;
        SendHUDMessage_PushHudMode(HUDMode_QVATS());
        Movie* element = BSGFxObject_GetParentMovie(&context->panel->unk08);
        element->SetVisible(true);
        BSGFxObject_Invoke(&context->panel->unk08, "ShowButtonHelp", 0);
        Panel* panel = context->panel;
        float intensity;
        if (!active)
            intensity = real_42c80000;
        else
            intensity = 0.0f;
        BSGFxDisplayObjectScopedUpdate_SetAlpha_BSTSmallArray(&panel->unk280, intensity);
        ControlMap_PushInputContext(BSTSingletonSDMBase_pinstanceS_ControlMap, 13 + (active != 0));
    }
    return Continue;
}
}   // namespace ns_VATSMenu_ProcessEvent

// @f4 0x140bd4250  game/interface/menus/VATSMenu.cpp:3827
namespace ns_VATSMenu_AdvanceMovie {
struct MenuMovieController;
struct VATSMenu {
    char base[0xE8];
    MenuMovieController* movieController;
};

void IMenu_AdvanceMovie(VATSMenu* menu, float elapsed, unsigned int time);
void VATSMenuPrivate_VatsMenuObj_Update(MenuMovieController* controller, float elapsed);

void VATSMenu_AdvanceMovie(VATSMenu* menu, float afTimeDelta, unsigned int auiTime) {
    IMenu_AdvanceMovie(menu, afTimeDelta, auiTime);
    VATSMenuPrivate_VatsMenuObj_Update(menu->movieController, afTimeDelta);
}
}   // namespace ns_VATSMenu_AdvanceMovie

// @f4 0x140bd4290  game/interface/menus/VATSMenu.cpp:3960
namespace ns_VATSMenu_PreDisplay {
// VATSMenu_PreDisplay: passes the call on to the object held at +0xE8.
// src: reasoned (name unknown)
struct VatsMenuObj {
    uint64_t unk00;  // 00

    void VATSMenuPrivate_VatsMenuObj_PreDisplay();
};

struct VATSMenu {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t MenuObj_pObjectInterface;  // 20
    uint64_t unk28;  // 28
    uint64_t MenuObj_mValue;  // 30
    uint64_t MenuObj_DataAux;  // 38
    uint64_t pUIMovie;  // 40
    uint64_t CustomRendererName;  // 48
    uint64_t MenuName;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t ShaderFXObjectsA_pBuffer;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t pFilterHolder;  // 88
    uint64_t pButtonHintBar_mc;  // 90
    uint64_t CachedColorFXInfosA_pBuffer;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t CachedBackgroundFXInfosA_pBuffer;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t CachedQuadsLock;  // C8
    uint64_t MenuHUDMode_AlignedBuffer;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    VatsMenuObj* inner;  // E8

    void VATSMenu_PreDisplay();
};

void VATSMenu::VATSMenu_PreDisplay()
{
    inner->VATSMenuPrivate_VatsMenuObj_PreDisplay();
}
}   // namespace ns_VATSMenu_PreDisplay

// @f4 0x140bd42b0  game/interface/menus/VATSMenu.cpp:3930
namespace ns_VATSMenu_OpenMenu {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

struct ArrObj_bd42b0 {
    uint8_t unk00[0x40];
    uint32_t* items;
    uint64_t unk48;
    uint32_t count;
};

struct LockObj_bd42b0 {
    uint8_t unk00[8];
    uint8_t list1[0x18];
    uint8_t list2[0x30];
    BSSpinLock lock;
};

extern uint32_t VATSMenuPrivate_PotentialTargets_iSize;
extern ArrObj_bd42b0* BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern LockObj_bd42b0* BSTSingletonSDMBase_pinstanceS_Projectile;

extern "C" uint8_t __fastcall VATSMenuPrivate_IsValidVATSTarget_Actor(uint32_t* pId, uint8_t flag);
extern "C" void __fastcall BSTArray_ForEach_lambda_95bba1a9(void* list, uint8_t*** pppFound);
extern "C" void __fastcall VATSMenuPrivate_CollectPotentialTargets(uint8_t flag);
extern "C" void __fastcall UIUtils_PlayMenuSound_char(const char* msg);

void __fastcall LocalTarget() {
    if (VATSMenuPrivate_PotentialTargets_iSize != 0) {
        return;
    }
    uint8_t btargetInFrustum = 0;
    ArrObj_bd42b0* arr = BSTSingletonSDMBase_pinstanceS_ProcessLists;
    bool keepGoing = true;
    for (uint32_t i = 0; i < arr->count; ++i) {
        if (!keepGoing) {
            break;
        }
        uint32_t id = arr->items[i];
        btargetInFrustum = VATSMenuPrivate_IsValidVATSTarget_Actor(&id, 1);
        keepGoing = (btargetInFrustum == 0);
    }
    if (!btargetInFrustum) {
        LockObj_bd42b0* obj = BSTSingletonSDMBase_pinstanceS_Projectile;
        uint8_t* pFound = &btargetInFrustum;
        {
            LockGuard guard(&obj->lock);
            uint8_t** ppFound = &pFound;
            BSTArray_ForEach_lambda_95bba1a9(obj->list1, &ppFound);
            BSTArray_ForEach_lambda_95bba1a9(obj->list2, &ppFound);
        }
    }
    if (btargetInFrustum) {
        VATSMenuPrivate_CollectPotentialTargets(1);
    } else {
        UIUtils_PlayMenuSound_char("UIVATSNoTarget");
    }
}
}   // namespace ns_VATSMenu_OpenMenu

// @f4 0x140bd43e0  game/ai/AIProcess.h:1380
namespace ns_VATSMenu_lambda_de953133_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int VATSMenu_lambda_de953133_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_VATSMenu_lambda_de953133_operator_call

// @f4 0x140bd4410  game/ai/AIProcess.h:1395
namespace ns_VATSMenu_lambda_258e8d82_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int VATSMenu_lambda_258e8d82_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_VATSMenu_lambda_258e8d82_operator_call

// @f4 0x140bd4530  game/interface/menus/VATSMenu.cpp:503
namespace ns_VATSMenuPrivate_StaticUpdate {
struct Object;

struct Object
{
    uint8_t pad0[0xd48];
    float md48; // +0xd48
    int md4c; // +0xd4c
};

extern "C" {
extern int VATSMenuPrivate_PotentialTargets_iSize;
extern unsigned char VATSMenuPrivate_bPlayCriticalAvailable;
extern unsigned char VATSMenuPrivate_PotentialTargets[];
extern void* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern void* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
extern Object* pPlayer_2;
extern float fVATSCriticalChargeLimit_uValue_str;
extern const char str_UIVATSNoTarget[];
unsigned char VATSMenuPrivate_ProcessPotentialTargets();
unsigned char VATSMenuPrivate_CanShowMenu();
void* BSTArray_ForEach_lambda_518534b9(void*, void*);
void* BSTArray_VATSMenuPrivate_PotentialVATSTarget_BSTArrayHeapAllocator_Clear(void*, uint8_t);
void* UIUtils_PlayMenuSound_char(const char*);
unsigned char UI_GetMenuOpen_BSFixedString(void*, void*);
void* InterfaceStrings_QVATSMenu();
void* UIMessageQueue_AddMessage(void*, void*, int);
}

void* VATSMenuPrivate_StaticUpdate()
{
    unsigned char bvalidTargetFound;
    void* tmp2;
    void* value;
    void* result;
    unsigned char result2;
    void* value14;
    unsigned char result3;
    unsigned char result4;
    void* result5;
    void* value7;
    void* result6;
    void* result7;
    void* result8;
    void* result9;
    if (VATSMenuPrivate_PotentialTargets_iSize != 0)
    {
        value = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
        result = InterfaceStrings_QVATSMenu();
        result2 = UI_GetMenuOpen_BSFixedString(value, result);
        value14 = value;
        if (result2 == 0)
        {
            result3 = VATSMenuPrivate_CanShowMenu();
            void* value13;
            if (result3 != 0)
            {
                result4 = VATSMenuPrivate_ProcessPotentialTargets();
                if (result4 != 0)
                {
                    goto L_a8;
                }
                bvalidTargetFound = result4;
                tmp2 = &bvalidTargetFound;
                result5 = BSTArray_ForEach_lambda_518534b9(VATSMenuPrivate_PotentialTargets, &tmp2);
                if (bvalidTargetFound == 0)
                {
                    goto L_8c;
                }
                value7 = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
                result6 = InterfaceStrings_QVATSMenu();
                result7 = UIMessageQueue_AddMessage(value7, result6, UIMT_SHOW);
                value13 = value7;
            }
            else
            {
                L_8c: ;
                result8 = BSTArray_VATSMenuPrivate_PotentialVATSTarget_BSTArrayHeapAllocator_Clear(VATSMenuPrivate_PotentialTargets, 1);
                result9 = UIUtils_PlayMenuSound_char(str_UIVATSNoTarget);
                value13 = value;
            }
            value14 = value13;
        }
        L_a8: ;
    }
    if (pPlayer_2 != 0)
    {
        if (fVATSCriticalChargeLimit_uValue_str > pPlayer_2->md48)
        {
            VATSMenuPrivate_bPlayCriticalAvailable = (pPlayer_2->md4c == 0 ? 1 : VATSMenuPrivate_bPlayCriticalAvailable);
        }
    }
    return pPlayer_2;
}
}   // namespace ns_VATSMenuPrivate_StaticUpdate

// @f4 0x140bd48b0  game/interface/menus/VATSMenu.cpp:292
namespace ns_VATSMenuPrivate_IsValidVATSTarget_TESObjectREFR {
// addr: 0x140bd48b0
// src: Fallout4 PC_PDB_2019 0x140bd48b0 (class layouts and signatures from the game symbols)
template <int A, int B>
class BSUntypedPointerHandle {
public:
    uint32_t handle;
};


class Actor;

struct SmartPtr {
    TESObjectREFR* ptr;
};

bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const uint32_t* handle, SmartPtr& out);

class Actor {
public:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > Actor_GetActorHandle();
};

// The handle reference counter embedded in every form at +0x20.
class HandleRefObject {
public:
    void* vfptr;
    volatile long refs;

    void Release(long delta) {
        long count = _InterlockedExchangeAdd(&refs, delta) - 1;
        if ((count & 0x3ff) == 0)
            ((void (__cdecl *)(HandleRefObject*))(((void**)vfptr)[1]))(this);
    }
};

// A normal intrusive reference-counted object.
class RefCountedObject {
public:
    void* vfptr;
    volatile long refs;

    void AddRef() { _InterlockedIncrement(&refs); }

    void Release(long delta) {
        long count = _InterlockedExchangeAdd(&refs, delta) - 1;
        if (count == 0)
            ((void (__cdecl *)(RefCountedObject*))(((void**)vfptr)[1]))(this);
    }

    bool HasFlag42() const {
        return ((*(const uint64_t*)((const char*)this + 0x108) >> 42) & 1) != 0;
    }
};

namespace VATSMenuPrivate {

bool VATSMenuPrivate_IsValidVATSTarget_Actor(const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >& ahREFR, bool abCheckAccumulated);
bool IsValidVATSTarget(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& ahREFR, bool abCheckAccumulated);

} // namespace VATSMenuPrivate

// src: PC_PDB_2019 0x140bd48b0 (VATSMenuPrivate::IsValidVATSTarget)

bool VATSMenuPrivate::IsValidVATSTarget(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& ahREFR,
                       bool abCheckAccumulated)
{
    Actor* pActor = 0;
    bool result = false;
    long refDelta = -1;
    SmartPtr sptarget;
    sptarget.ptr = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2((const uint32_t*)&ahREFR, sptarget);
    TESObjectREFR* pRefr = sptarget.ptr;
    if (pRefr) {
        void* pB8 = *(void**)((char*)pRefr + 0xb8);
        if (pB8 && *(uint8_t*)((char*)pB8 + 0x44) == 8) {
            pActor = (*(uint8_t*)((char*)pRefr + 0x1a) == 0x41) ? (Actor*)pRefr : 0;
            if (pActor) {
                result = VATSMenuPrivate::VATSMenuPrivate_IsValidVATSTarget_Actor(pActor->Actor_GetActorHandle(), abCheckAccumulated);
            } else {
                typedef RefCountedObject* (__cdecl *VirtualFn)(TESObjectREFR*);
                RefCountedObject* child = ((VirtualFn*)(*(void**)pRefr))[0x460 / 8](pRefr);
                if (child)
                    child->AddRef();
                if (child && (!abCheckAccumulated || child->HasFlag42())) {
                    pRefr = sptarget.ptr;
                    result = true;
                } else {
                    if (child)
                        pRefr = sptarget.ptr;
                    result = false;
                }
                if (child) {
                    child->Release(refDelta);
                    pRefr = sptarget.ptr;
                }
            }
        }
        ((HandleRefObject*)((char*)pRefr + 0x20))->Release(refDelta);
    }
    return result;
}
}   // namespace ns_VATSMenuPrivate_IsValidVATSTarget_TESObjectREFR

// @f4 0x140bd5190  game/interface/menus/VATSMenu.cpp:404
namespace ns_VATSMenu_lambda_08706dcb_operator_call {
extern "C" bool VATSMenuPrivate_IsValidVATSTarget_Actor(void* self, uint8_t value);
extern "C" void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(void* self, void** out);
extern "C" void VATSMenu_lambda_4aff7326_operator_call(void* self, void* ptr);

struct Cls {
    void* unk00;
    void* unk08;
};

extern "C" int VATSMenu_lambda_08706dcb_operator_call(Cls* self, void* ahActor)
{
    uint8_t value = *static_cast<uint8_t*>(*reinterpret_cast<void**>(self));
    if (VATSMenuPrivate_IsValidVATSTarget_Actor(ahActor, value)) {
        void* result = nullptr;
        BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(ahActor, &result);
        void* ptr = result;
        if (ptr != nullptr) {
            VATSMenu_lambda_4aff7326_operator_call(self->unk08, ptr);
            RefCounted* rc = reinterpret_cast<RefCounted*>(reinterpret_cast<uint8_t*>(ptr) + 0x20);
            long old = _InterlockedExchangeAdd(&rc->refCount, -1);
            long val = old - 1;
            if ((val & 0x3ff) == 0) {
                void** vtbl = *reinterpret_cast<void***>(rc);
                reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_VATSMenu_lambda_08706dcb_operator_call

// @f4 0x140bd5230  game/interface/menus/VATSMenu.cpp:415
namespace ns_VATSMenu_lambda_e70009a0_operator_call {
struct Object;
struct Arg1;
class Projectile;
struct Local10;
struct Type4_0;

struct Object
{
	Type4_0* p0;
	unsigned __int64 u8;
};

struct Arg1
{
	Projectile* p0;
};

class Projectile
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
	virtual void IsMissileProjectile();
	virtual unsigned char IsGrenadeProjectile();
};

struct Local10
{
	char pad00[0x8];
};

struct Type4_0
{
	unsigned char u0;
};

unsigned __int64 TESObjectREFR_GetHandle(Projectile*, void*);
unsigned char VATSMenuPrivate_IsValidVATSTarget_TESObjectREFR(unsigned __int64, unsigned int);
void VATSMenu_lambda_4aff7326_operator_call(unsigned __int64, Projectile*);

unsigned int VATSMenu_lambda_e70009a0_operator_call(Object* apThis, Arg1* apArg1)
{
	Local10 kLocal10;
	Projectile* v0 = apArg1->p0;
	if (v0)
	{
	unsigned char r0 = v0->IsGrenadeProjectile();
	if ((unsigned char)r0)
	{
	Type4_0* v1 = apThis->p0;
	unsigned __int64 handle = TESObjectREFR_GetHandle(apArg1->p0, &kLocal10);
	unsigned char r2 = VATSMenuPrivate_IsValidVATSTarget_TESObjectREFR(handle, v1->u0);
	if ((unsigned char)r2)
	{
	VATSMenu_lambda_4aff7326_operator_call(apThis->u8, apArg1->p0);
	}
	}
	}
	return BSContainer::Continue;
}
}   // namespace ns_VATSMenu_lambda_e70009a0_operator_call

// @f4 0x140bd52a0  game/interface/menus/VATSMenu.cpp:425
namespace ns_VATSMenuPrivate_ProcessPotentialTargets {
struct Entry_VATSMenuPrivate_ProcessPotentialTargets {
    void* field0;
    void* field8;
    void* field10;
    void* field18;
};

struct Visitor_VATSMenuPrivate_ProcessPotentialTargets {
    uint8_t* result;
};

extern Entry_VATSMenuPrivate_ProcessPotentialTargets* VATSMenuPrivate_PotentialTargets;
extern uint32_t VATSMenuPrivate_PotentialTargets_iSize;

int VATSMenu_lambda_cd0547c1_operator_call(Visitor_VATSMenuPrivate_ProcessPotentialTargets* visitor, Entry_VATSMenuPrivate_ProcessPotentialTargets* entry);

uint8_t VATSMenuPrivate_ProcessPotentialTargets()
{
    uint8_t bpendingVisibilityCheck = 0;
    Visitor_VATSMenuPrivate_ProcessPotentialTargets visitor;
    visitor.result = &bpendingVisibilityCheck;
    Entry_VATSMenuPrivate_ProcessPotentialTargets* data = VATSMenuPrivate_PotentialTargets;
    uint32_t size = VATSMenuPrivate_PotentialTargets_iSize;
    Entry_VATSMenuPrivate_ProcessPotentialTargets* it = size == 0 ? 0 : data;
    Entry_VATSMenuPrivate_ProcessPotentialTargets* end = size == 0 ? 0 : data + size;
    if (it != end) {
        do {
            if (VATSMenu_lambda_cd0547c1_operator_call(&visitor, it) != 1)
                break;
            ++it;
        } while (it != end);
        return bpendingVisibilityCheck;
    }
    return 0;
}
}   // namespace ns_VATSMenuPrivate_ProcessPotentialTargets

// @f4 0x140bd5630  game/interface/menus/VATSMenu.cpp:495
namespace ns_VATSMenuPrivate_CanShowMenu {
class ActorState
{
public:
    virtual ~ActorState();
    virtual void DoGetNumericID();
    virtual void DoGetPathingLocation();
    virtual void DoGetLocation();
    virtual void DoGetEulerAngles();
    virtual void DoGetMovementSpeed();
    virtual void DoGetAnimationSpeed();
    virtual void DoGetCurrentSpeed();
    virtual void DoGetRotationSpeed();
    virtual void DoGetMovementRotation();
    virtual void DoGetCurrentMaxSpeeds();
    virtual void DoGetMovementRadius();
    virtual void DoGetMovementWidth();
    virtual void DoGetMovementLength();
    virtual void DoGetMovementHeight();
    virtual void DoGetMovementPitch();
    virtual void DoGetLookingHeight();
    virtual void DoGetPathingRadius();
    virtual void DoMakeDefaultMovementParameters();
    virtual void DoGetDefaultMovementParameters();
    virtual void DoGetFlightAngleGain();
    virtual int GetSitSleepState() const;

    bool IsSwimming() const
    {
        return DoGetMoveModeBits(0x400);
    }

protected:
    bool DoGetMoveModeBits(unsigned short ausBits) const;
};

class Actor
{
public:
    unsigned char pad0[0x128];
    ActorState state;

    bool IsOnMount() const;
};


extern NiPointer<Actor> pPlayer_2;
extern BSInputEnableManager* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;

namespace VATSMenuPrivate
{
// src: PC_PDB_2019 0x140bd5630
bool CanShowMenu()
{
    return pPlayer_2 &&
        pPlayer_2->state.GetSitSleepState() == 0 &&
        !pPlayer_2->IsOnMount() &&
        !pPlayer_2->state.IsSwimming() &&
        BSTSingletonSDMBase_pinstanceS_BSInputEnableManager->UserEventEnabled(0x800) &&
        BSTSingletonSDMBase_pinstanceS_BSInputEnableManager->OtherEventEnabled(0x10);
}
}
}   // namespace ns_VATSMenuPrivate_CanShowMenu

// @f4 0x140bd56d0  game/interface/menus/VATSMenu.cpp:517
namespace ns_VATSMenu_lambda_518534b9_operator_call {
// The object whose flag gates the check.
struct Node
{
    unsigned char m_pad000[0x1c];  // 0x00
    bool m_flag1c;                 // 0x1c
};

extern "C" bool VATSMenuPrivate_IsValidVATSTarget_TESObjectREFR(Node* node, bool arg);

// Writes whether the flag is set and the check passes, then reports whether the
// byte it wrote ended up clear.
int VATSMenu_lambda_518534b9_operator_call(bool** out, Node* arTarget)
{
    *(*out) =
        (arTarget->m_flag1c && VATSMenuPrivate_IsValidVATSTarget_TESObjectREFR(arTarget, true)) ? 1 : 0;
    int result = *(*out) == 0;
    return result;
}
}   // namespace ns_VATSMenu_lambda_518534b9_operator_call

// @f4 0x140bd57d0  game/interface/menus/VATSMenu.cpp:3629
namespace ns_VATSMenuPrivate_GameState_Capture {
// src: PC_PDB_2019 0x140bd57d0 (function name)
// src: PDB 1.10.155 (namespace, class, struct, enumeration, member, method, virtual function and template argument names, the
// layouts of the stand-in types; untouched ranges are gaps named by their offset)

class ActorCause;
class ActorValueInfo;
class BGSAnimationSequencer;
class BGSDialogueBranch;
class BGSEquipSlot;
class BGSLocation;
class BGSOutfit;
class BGSScene;
class BSFaceGenNiNode;
class DialogueResponse;
class ExtraDataList;
class InputEvent;
class MagicCaster;
class MagicTarget;
class PlayerCamera;
class TargetEntry;
class TESActorBase;
class TESBoundObject;
class TESPackage;
class TESTopicInfo;
class TrapData;
class TrapEntry;
class OtherEventEnabledEvent;
class UserEventEnabledEvent;
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
struct IdleInputEvent;
namespace BGSInventoryListEvent
{
    struct Event;
}
namespace MagicSystem
{
    enum CastingSource {};
}
enum BIPED_OBJECT {};
enum IO_TASK_PRIORITY {};
enum ITEM_REMOVE_REASON {};
enum RESET_3D_FLAGS {};
template <class TObject> struct BSTSmartPointerIntrusiveRefCount;
template <class TObject, template <class> class TRefCount> class BSTSmartPointer;

// src: PDB 1.10.155 (class, the nested class Stack, member; the size, 0x10)
class BGSInventoryItem
{
public:
    class Stack;

private:
    TESBoundObject* pObject;
    unsigned char unknown008[0x8];
};

// src: PDB 1.10.155 (class template, member, the conversion and operator->)
template <class TObject>
class NiPointer
{
public:
    operator TObject*() const { return m_pObject; }
    TObject* operator->() const { return m_pObject; }

protected:
    TObject* m_pObject;
};

// src: PDB 1.10.155 (class template, member, GetBit)
template <class TFlagBits, class TFlagOwner>
class NiTFlags
{
public:
    bool GetBit(TFlagBits aMask) const { return (Flags & aMask) != 0; }

private:
    TFlagBits Flags;
};

// src: PDB 1.10.155 (base; the size, 0x10)
// src: PDB 1.10.155 (base; the size, 0x28)
class NiObjectNET : public NiObject
{
public:
    unsigned char unknown010[0x18];
};

// src: PDB 1.10.155 (base, APP_CULLED_MASK, member, GetAppCulled and GetBit; the size, 0x120)
class NiAVObject : public NiObjectNET
{
public:
    bool GetAppCulled() const { return GetBit(APP_CULLED_MASK); }

protected:
    static const unsigned __int64 APP_CULLED_MASK = 1;

    bool GetBit(unsigned __int64 uMask) const { return m_uFlags.GetBit(uMask); }

    unsigned char unknown028[0xe0];
    NiTFlags<unsigned __int64, NiAVObject> m_uFlags;  // 108
    unsigned char unknown110[0x10];
};

// src: PDB 1.10.155 (base; the size, 0x140)
class NiNode : public NiAVObject
{
public:
    unsigned char unknown120[0x20];
};

extern NiPointer<NiNode> ScreenSplatter_spRoot;  // ScreenSplatter::spRoot (src: PDB 1.10.155; no shared-map name)

// src: PDB 1.10.155 (class, GetCurrentRoot). Its static spRoot has no shared-map name: GetCurrentRoot reads it through its
// address (the human form's failed test is kept).
class ScreenSplatter
{
public:
    static NiNode* GetCurrentRoot() { return ScreenSplatter_spRoot; }
};

// src: PDB 1.10.155 (class, the virtual functions up to GetBaseActorValue in the PDB's order)
class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo&) const;
    virtual float GetPermanentActorValue(const ActorValueInfo&) const;
    virtual float GetBaseActorValue(const ActorValueInfo&) const;
};

// src: PDB 1.10.155 (class, the first eight bases, the destructor, GetBaseActorValue and the new virtual functions up to
// Is3rdPersonVisible in the PDB's order; the size, 0x110)
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>,
    public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>,
    public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner
{
public:
    struct RemoveItemData;

    virtual float GetBaseActorValue(const ActorValueInfo&) const;

    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual bool GetEditorLocation(NiPoint3&, NiPoint3&, TESForm*&, TESForm*);
    virtual BGSLocation* GetEditorLocation() const;
    virtual bool IsTalking() const;
    virtual void ForceEditorLocation(BGSLocation*);
    virtual void Update3DPosition(bool);
    virtual void UpdateSoundCallBack(bool);
    virtual bool SetDialoguewithPlayer(bool, bool, TESTopicInfo*);
    virtual void AddDynamicIdleCRC(unsigned int);
    virtual void GetPreviousDynamicIdleCRCS(unsigned int*, unsigned int) const;
    virtual bool GetFullLODRef() const;
    virtual void SetFullLODRef(bool);
    virtual BGSAnimationSequencer* GetSequencer() const;
    virtual bool QCanUpdateSync() const;
    virtual bool GetAllowPromoteToPersistent() const;
    virtual bool DoesFloat() const;
    virtual TESPackage* CheckForCurrentAliasPackage();
    virtual BGSScene* GetCurrentScene() const;
    virtual void SetCurrentScene(BGSScene*);
    virtual bool UpdateInDialogue(DialogueResponse*, bool);
    virtual BGSDialogueBranch* GetExclusiveBranch() const;
    virtual void SetExclusiveBranch(BGSDialogueBranch*);
    virtual void StopCurrentDialogue(bool);
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause(ActorCause*);
    virtual ActorCause* GetActorCause() const;
    virtual float GetActorWidthOrRefDiameter() const;
    virtual float GetActorHeightOrRefBound() const;
    virtual NiPoint3 GetStartingAngle();
    virtual NiPoint3 GetStartingLocation();
    virtual void SetStartingPosition(const NiPoint3&);
    virtual void UpdateRefLight(float);
    virtual BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RemoveItem(RemoveItemData&);
    virtual void AddWornOutfitImpl(BGSOutfit*, bool);
    virtual bool AddWornItem(TESBoundObject*, BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount>, int, bool,
        BGSEquipIndex);
    virtual void DoTrap(TrapEntry*, TargetEntry*);
    virtual void DoTrap(TrapData&);
    virtual void SetEquipStateLocked(TESBoundObject*, bool);
    virtual void SendContainerChangedEvent(const TESObjectREFR*, const TESObjectREFR*, const TESBoundObject*, int,
        unsigned int, unsigned short) const;
    virtual void UnequipArmorFromSlot(BIPED_OBJECT, bool);
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject(const BGSObjectInstance&, const BGSEquipSlot*);
    virtual void Set3DUpdateFlag(RESET_3D_FLAGS);
    virtual void ClearAll3DUpdateFlags();
    virtual float AdjustItemWeight(TESBoundObject&, const BGSInventoryItem::Stack&, float, bool*);
    virtual void AddObjecttoContainer(TESBoundObject*, BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount>,
        int, TESObjectREFR*, ITEM_REMOVE_REASON);
    virtual NiPoint3 GetLookingAtLocation() const;
    virtual MagicCaster* GetMagicCaster(MagicSystem::CastingSource);
    virtual MagicTarget* GetMagicTarget();
    virtual bool IsChild() const;
    virtual TESActorBase* GetTemplateActorBase();
    virtual void SetTemplateActorBase(TESActorBase*);
    virtual BSFaceGenNiNode* GetFaceNodeSkinned();
    virtual BSFaceGenNiNode* GetFaceNode();
    virtual bool ClampToGround();
    virtual bool DetachHavok(NiAVObject*);
    virtual void InitHavok();
    virtual NiAVObject* Load3D(bool);
    virtual void Release3DRelatedData();
    virtual void Set3D(NiAVObject*, bool);
    virtual bool ShouldBackgroundClone() const;
    virtual bool IsReadyForAttach(const IO_TASK_PRIORITY&) const;
    virtual NiAVObject* Get3D() const;
    virtual NiAVObject* Get3D(bool) const;
    virtual NiAVObject* GetFullyLoaded3D() const;
    virtual bool Is3rdPersonVisible() const;

protected:
    virtual ~TESObjectREFR();

    unsigned char unknown060[0xb0];
};

// src: PDB 1.10.155 (class, the first base, the destructor, GetBaseActorValue; the size, 0x490)
class Actor : public TESObjectREFR
{
public:
    virtual ~Actor();
    virtual float GetBaseActorValue(const ActorValueInfo&) const;

    unsigned char unknown110[0x380];
};

// src: PDB 1.10.155 (class, the first base, the destructor, Is3rdPersonVisible; the size, 0xE10)
class PlayerCharacter : public Actor
{
public:
    virtual ~PlayerCharacter();
    virtual bool Is3rdPersonVisible() const;

    unsigned char unknown490[0x980];
};

extern NiPointer<PlayerCharacter> pPlayer_2;  // pPlayer (src: PDB 1.10.155; no shared-map name)


// src: PDB 1.10.155 (class, base, member, the destructor, QAP_RATE_MULT; the size, 0x478)
class ActorValue : public BSTSingletonImplicit<ActorValue>
{
public:
    ~ActorValue();

    static const ActorValueInfo& QAP_RATE_MULT() { return *QInstance().pAP_RATE_MULT; }

private:
    unsigned char unknown000[0x2b0];
    ActorValueInfo* pAP_RATE_MULT;  // 2b0
    unsigned char unknown2b8[0x1c0];
};

// The function-local static the shared map does not name (src: PDB 1.10.155 for its name)
extern PlayerCamera* BSTSingletonSDMBase_pinstanceS_PlayerCamera;  // QInstancePtr's pinstanceS, PlayerCamera's singleton

// src: PDB 1.10.155 (struct template: the singleton's static storage)
template <class TObject>
struct BSTSingletonSDMOpStaticBuffer
{
};

// src: PDB 1.10.155 (struct template BSTSDMTraits: the singleton's type and its storage operations; both typedef names are
// ours)
template <class TObject, class TOperations>
struct BSTSDMTraits
{
    typedef TObject ObjectType;
    typedef TOperations OperationsType;
};

// src: PDB 1.10.155 (struct template BSTSingletonSDMBase: its traits base, its private storage-operations base, the
// destructor, QInstance and QInstancePtr). QInstancePtr's function-local static pinstanceS has no shared-map name for the one
// instance this text uses: QInstancePtr returns it through its address (the human form's failed test is kept).
template <class TTraits>
struct BSTSingletonSDMBase : public TTraits, private TTraits::OperationsType
{
    typedef typename TTraits::ObjectType ObjectType;

    static ObjectType& QInstance() { return *QInstancePtr(); }

protected:
    ~BSTSingletonSDMBase();

private:
    // PlayerCamera's pinstanceS
    static ObjectType*& QInstancePtr() { return BSTSingletonSDMBase_pinstanceS_PlayerCamera; }
};

// src: PDB 1.10.155 (struct template BSTSingletonSDM: the singleton base, the destructor, QInstance)
template <class TObject, template <class> class TOperations>
struct BSTSingletonSDM : public BSTSingletonSDMBase<BSTSDMTraits<TObject, TOperations<TObject> > >
{
    static TObject& QInstance() { return BSTSingletonSDMBase<BSTSDMTraits<TObject, TOperations<TObject> > >::QInstance(); }

protected:
    ~BSTSingletonSDM();
};

// src: PDB 1.10.155 (class, the destructor; the size, 0x38)
class TESCamera
{
public:
    virtual ~TESCamera();

    unsigned char unknown008[0x30];
};

// src: PDB 1.10.155 (class, PerformInputProcessing, member; the size, 0x10)
class BSInputEventReceiver
{
protected:
    virtual void PerformInputProcessing(const InputEvent*) = 0;

    unsigned int uiCurrInputTimeCount;
};

// src: PDB 1.10.155 (class, bases, members, the destructor, QWorldFOV; the size, 0x1B0)
class PlayerCamera : public TESCamera, public BSInputEventReceiver, public BSTSingletonSDM<PlayerCamera, BSTSingletonSDMOpStaticBuffer>,
    public BSTEventSink<IdleInputEvent>, public BSTEventSink<UserEventEnabledEvent>, public BSTEventSink<OtherEventEnabledEvent>
{
public:
    virtual ~PlayerCamera();

    float QWorldFOV() const { return fWorldFOV; }

private:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hCameraTarget;  // 64
    unsigned char unknown068[0x100];
    float fWorldFOV;  // 168
    unsigned char unknown16c[0x44];
};

namespace VATSMenuPrivate
{
    // src: PDB 1.10.155 (class, members, the constructor, Capture)
    class GameState
    {
    public:
        GameState();

        void Capture();

    private:
        float fWorldFOV;
        float fActionPointRestoreMult;
        bool bCullFirstPerson;
        bool bCullBloodSplatter;
    };
}

void VATSMenuPrivate::GameState::Capture()
{
    bCullFirstPerson = pPlayer_2->Is3rdPersonVisible();
    bCullBloodSplatter = ScreenSplatter::GetCurrentRoot() ? ScreenSplatter::GetCurrentRoot()->GetAppCulled() : false;
    fWorldFOV = PlayerCamera::QInstance().QWorldFOV();
    fActionPointRestoreMult = pPlayer_2->GetBaseActorValue(ActorValue::QAP_RATE_MULT());
}
}   // namespace ns_VATSMenuPrivate_GameState_Capture

// @f4 0x140bd5b30  game/interface/menus/VATSMenu.cpp:676
namespace ns_VATSMenu_lambda_6e54f413_operator_call {
struct State
{
    uint32_t flags;
    uint32_t unk04;
    union
    {
        int32_t* pointer;
        int32_t values[2];
    } data;
    uint32_t state;
};

bool BSTSmallArrayHeapAllocatorCore_Allocate(State* object, uint32_t first, uint32_t second, uint32_t third);
bool BSTSmallArrayHeapAllocatorCore_Reallocate(State* object, uint32_t first, uint32_t second, uint32_t third, uint32_t fourth, uint32_t fifth, uint32_t sixth);

int VATSMenu_lambda_6e54f413_operator_call(void* unused, State* arOcclusionResults)
{
    uint32_t state = arOcclusionResults->state;
    bool accepted = true;
    if (state != 2)
    {
        uint32_t kind = arOcclusionResults->flags & 0x7fffffff;
        if (kind < 2)
        {
            if (kind == 0)
                accepted = BSTSmallArrayHeapAllocatorCore_Allocate(arOcclusionResults, 2, 4, 8);
            else
                accepted = BSTSmallArrayHeapAllocatorCore_Reallocate(arOcclusionResults, 2, state, 0, 0, 4, 8);
        }
    }
    if (accepted)
        arOcclusionResults->state = 2;

    *((arOcclusionResults->flags & 0x80000000) ? arOcclusionResults->data.values : arOcclusionResults->data.pointer) = -1;
    ((arOcclusionResults->flags & 0x80000000) ? arOcclusionResults->data.values : arOcclusionResults->data.pointer)[1] = -1;
    return BSContainer::Continue;
}
}   // namespace ns_VATSMenu_lambda_6e54f413_operator_call

// @f4 0x140bd5bf0  game/interface/menus/VATSMenu.cpp:896
namespace ns_VATSMenuPrivate_SetVATSCommandValues {
// src: RTTI and matching handle specializations
class TESObjectREFR;
class SpellItem;

extern const unsigned int BSUntypedPointerHandle_21_5_hNull;
extern const unsigned int uVATSNumLongBurstShots_uValue_str;
extern const float fVATSLongBurstFakeShotFreq_uValue_str;

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : value(BSUntypedPointerHandle_21_5_hNull) {}

private:
    unsigned int value;
};

template <class T, class Handle>
class BSPointerHandle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) : handle(other.handle) {}

private:
    Handle handle;
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;


template <class T>
class NiPointer {
public:
    T* get() const { return pointer; }
    T* operator->() const { return pointer; }
    operator T*() const { return pointer; }

    NiPointer& operator=(T* next)
    {
        T* previous = pointer;
        if (previous != next) {
            if (next)
                next->IncRefCount();
            pointer = next;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }

private:
    T* pointer;
};

// src: reasoned partial declaration of the reference's 3D interface
class TESObjectREFR {
public:
    ObjectRefHandle GetHandle();

    NiAVObject* Get3D() const { return operations->Get3D(this); }

private:
    struct VirtualFunctions {
        std::aligned_storage<0x460, 8>::type precedingOperations;
        NiAVObject* (*Get3D)(const TESObjectREFR*);
    };

    const VirtualFunctions* operations;
};

namespace ActionPoints {
enum Action : unsigned int;
}

namespace BGSBodyPartDefs {
enum LIMB_ENUM : unsigned int;
}

// src: reasoned partial body-part data layout
class BGSBodyPart {
public:
    BGSBodyPartDefs::LIMB_ENUM GetLimb() const
    {
        return static_cast<BGSBodyPartDefs::LIMB_ENUM>(limb);
    }

private:
    std::aligned_storage<0x110, 8>::type bodyPartDataPrefix;
    unsigned int damageData;
    unsigned char flags;
    unsigned char limb;
};

// src: PC_PDB_2019 0x140bd5bf0


class VATSCommand : public BSIntrusiveRefCounted {
public:
    ActionPoints::Action eAction;
    ObjectRefHandle hTarget;
    BGSBodyPartDefs::LIMB_ENUM eLimb;
    NiPointer<NiAVObject> spAimAtObj;
    __declspec(align(16)) std::aligned_storage<224, 8>::type hitData;
    SpellItem* pMeleeImpactEffect;
    float fActionPointCost;
    float fMinActionTime;
    float fActionExecuteDelay;
    float fFakeShotFrequency;
    float fDamageMult;
    unsigned int uiLoadedAmmoCount;
    unsigned char ucFireShots;
    bool bStranger : 1;
    bool bParalyzingPalm : 1;
    bool bLeftHandCast : 1;
    bool bExecuteAction : 1;
    bool bActionExecuteSuccess : 1;
    bool bNextShotCausesCritical : 1;
    bool bSpendCriticalCharge : 1;
    bool bAttackChanceHit : 1;
    bool bShotFired : 1;
    bool bCriticalAttack : 1;
    bool bSyncedAnim : 1;
    bool bAttemptChain : 1;
    bool bAllowWarp : 1;
    bool bMeleeSneakAttack : 1;
};

// src: PC_PDB_2019 0x140fdfef0
class VATS {
public:
    static void InitializeCommand(VATSCommand& command, ObjectRefHandle target, ActionPoints::Action action);
};

namespace VATSMenuPrivate {

// src: PC_PDB_2019 0x140bd5bf0
struct ActionInfo {
    NiPointer<TESObjectREFR> spTarget;
    const BGSBodyPart* pPart;
    NiPointer<NiAVObject> spAimObj;
    ActionPoints::Action eAction;
    unsigned int uiNumRoundsToFire;
    unsigned int uiLoadedAmmoCount;
    float fActionPointCost;
    float fChanceToHit;
    float fDamageMult;
    bool bAttackSuccess;
    bool bCritical;
};

// src: PC_PDB_2019 0x140bd5bf0
void SetVATSCommandValues(VATSCommand& arCommand, const ActionInfo& arAction)
{
    const ObjectRefHandle& target =
        arAction.spTarget ? ObjectRefHandle(arAction.spTarget->GetHandle())
                          : ObjectRefHandle();
    VATS::InitializeCommand(arCommand, target, arAction.eAction);

    arCommand.bExecuteAction = true;
    arCommand.ucFireShots = static_cast<unsigned char>(arAction.uiNumRoundsToFire);
    arCommand.fFakeShotFrequency = arCommand.ucFireShots == uVATSNumLongBurstShots_uValue_str ? fVATSLongBurstFakeShotFreq_uValue_str : 0.0f;
    arCommand.fDamageMult = arAction.fDamageMult;
    arCommand.fActionPointCost = arAction.fActionPointCost;
    arCommand.uiLoadedAmmoCount = arAction.uiLoadedAmmoCount;
    arCommand.bAttackChanceHit = arAction.bAttackSuccess;

    if (arAction.bCritical) {
        arCommand.bCriticalAttack = true;
        arCommand.bNextShotCausesCritical = true;
        arCommand.bAttackChanceHit = true;
    }

    if (arAction.pPart) {
        arCommand.eLimb = arAction.pPart->GetLimb();
        arCommand.spAimAtObj = arAction.spAimObj.get();
    } else if (arAction.spTarget) {
        arCommand.spAimAtObj = arAction.spTarget->Get3D();
    }
}
}
}   // namespace ns_VATSMenuPrivate_SetVATSCommandValues

// @f4 0x140bd5d20  game/interface/menus/VATSMenu.cpp:3575
void SWFToCodeFunctionHandler_MapCodeMethodToASFunction(void*, const char*, int);

void VATSMenuPrivate_ASFunctionHandler_MapCodeObjectFunctions(void* apArg1)
{
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "SelectPart", 0);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "QueueAction", 2);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "StartPlayback", 3);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "CycleTarget", 5);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "ExecuteCritical", 6);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "CancelPlayback", 7);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "onCancel", 1);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "CycleBodyPart", 4);
}

// @f4 0x140bd5de0  game/interface/menus/VATSMenu.cpp:3588
namespace ns_VATSMenuPrivate_ASFunctionHandler_Call {
extern "C" void VATSMenuPrivate_VatsMenuObj_SelectPart(void* self, uint32_t a);
extern "C" void VATSMenuPrivate_VatsMenuObj_CancelTargetSelect(void* self);
extern "C" void VATSMenuPrivate_VatsMenuObj_QueueAction(void* self);
extern "C" void VATSMenuPrivate_VatsMenuObj_StartPlayback(void* self);
extern "C" int VATSMenuPrivate_VatsMenuObj_FindNewPartSelection(void* self, uint32_t a);
extern "C" void VATSMenuPrivate_VatsMenuObj_SetMenuState(void* self, uint32_t a);
extern "C" void VATSMenuPrivate_VatsMenuObj_CycleTarget(void* self, bool a);
extern "C" void VATSMenuPrivate_VatsMenuObj_ExecuteCritical(void* self);
extern "C" void VATS_QuitVATSPlayback(void* self, bool a, uint32_t b, uint32_t c);
extern "C" float fVatsEffectBurstIntensity_uValue_str;
extern "C" float fVatsEffectBurstFadeRate_uValue_str;
extern "C" float VatsEffectControl_ScreenEffects_fBurstState;
extern "C" float VatsEffectControl_ScreenEffects_fBurstFadeRate;
extern "C" void* BSTSingletonSDMBase_pinstanceS_VATS;

struct ASFunctionHandler {
    uint8_t unk00[0x10];
    void* refVatsMenuObj;
};

struct Params {
    uint8_t unk00[0x20];
    void* pArgs;
    uint32_t ArgCount;
    uint32_t unk2c;
    int32_t unk30;
};

struct Node {
    uint8_t unk00[8];
    uint32_t unk08;
    uint8_t unk0c[4];
    uint32_t unk10;
};

extern "C" void VATSMenuPrivate_ASFunctionHandler_Call(ASFunctionHandler* self, Params* arParams)
{
    switch (arParams->unk30) {
    case 0:
        if (arParams->ArgCount == 1) {
            Node* node = static_cast<Node*>(arParams->pArgs);
            if ((node->unk08 & 0x8fU) == 4U) {
                VATSMenuPrivate_VatsMenuObj_SelectPart(self->refVatsMenuObj, node->unk10);
            }
        }
        break;
    case 1:
        VATSMenuPrivate_VatsMenuObj_CancelTargetSelect(self->refVatsMenuObj);
        break;
    case 2:
        VATSMenuPrivate_VatsMenuObj_QueueAction(self->refVatsMenuObj);
        break;
    case 3:
        VATSMenuPrivate_VatsMenuObj_StartPlayback(self->refVatsMenuObj);
        break;
    case 4: {
        void* p = self->refVatsMenuObj;
        int r = VATSMenuPrivate_VatsMenuObj_FindNewPartSelection(p, 0);
        if (r != -1) {
            VATSMenuPrivate_VatsMenuObj_SelectPart(p, static_cast<uint32_t>(r));
            VATSMenuPrivate_VatsMenuObj_SetMenuState(p, VATSMenuPrivate::STATE_TARGET_SELECT);
            VatsEffectControl_ScreenEffects_fBurstState = fVatsEffectBurstIntensity_uValue_str;
            VatsEffectControl_ScreenEffects_fBurstFadeRate = fVatsEffectBurstFadeRate_uValue_str;
        }
        break;
    }
    case 5:
        VATSMenuPrivate_VatsMenuObj_CycleTarget(self->refVatsMenuObj, true);
        break;
    case 6:
        VATSMenuPrivate_VatsMenuObj_ExecuteCritical(self->refVatsMenuObj);
        break;
    case 7: {
        void* p = self->refVatsMenuObj;
        if (*reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(p) + 0x1238) == 5U) {
            VATS_QuitVATSPlayback(BSTSingletonSDMBase_pinstanceS_VATS, true, 0, 0);
        }
        break;
    }
    default:
        break;
    }
}
}   // namespace ns_VATSMenuPrivate_ASFunctionHandler_Call

// @f4 0x140bd6ce0  game/interface/menus/VATSMenu.cpp:1355
namespace VATSMenuPrivate { class VatsMenuObj; }


extern PlayerCamera* BSTSingletonSDMBase_pinstanceS_PlayerCamera;


namespace VATSCamera {
struct StateOutput {
    uint32_t ui0; float f0x, f0y, f0z;
    uint32_t ui1; float f1x, f1y, f1z;
    uint32_t ui2; float f2x, f2y, f2z;
};

struct BaseCamera {
    void Update(float afTimeDelta);
    StateOutput kOutput;
};

struct Camera : BaseCamera {
    uint8_t aucPadding[0xc0 - sizeof(StateOutput)];
};
}

namespace VATSMenuPrivate {
class VatsMenuObj {
public:
    // src: PC_PDB_2019 0x140bd6ce0
    void Update(float afTimeDelta);
private:
    void UpdateState(float afTimeDelta);

    uint8_t aucPadding0[0x120];
    VATSCamera::Camera Camera;
    VATSCamera::StateOutput SavedCameraState;
    uint8_t aucPadding1[5600 - 0x120 - 0xc0 - 0x30];
};
}

void VATSMenuPrivate::VatsMenuObj::Update(float afTimeDelta)
{
    VatsEffectControl::Update();
    if (!BSTSingletonSDMBase_pinstanceS_PlayerCamera->QCameraEquals(3))
        Camera.Update(afTimeDelta);
    UpdateState(afTimeDelta);
    VATSCamera::StateOutput& kSrc = Camera.kOutput;
    VATSCamera::StateOutput& kDst = SavedCameraState;
    {
        uint32_t u = kSrc.ui0;
        float z = kSrc.f0z, y = kSrc.f0y, x = kSrc.f0x;
        kDst.ui0 = u; kDst.f0x = x; kDst.f0y = y; kDst.f0z = z;
    }
    {
        uint32_t u = kSrc.ui1;
        float x = kSrc.f1x, y = kSrc.f1y, z = kSrc.f1z;
        kDst.ui1 = u; kDst.f1x = x; kDst.f1y = y; kDst.f1z = z;
    }
    {
        uint32_t u = kSrc.ui2;
        float x = kSrc.f2x, y = kSrc.f2y, z = kSrc.f2z;
        kDst.ui2 = u; kDst.f2x = x; kDst.f2y = y; kDst.f2z = z;
    }
    BSTSingletonSDMBase_pinstanceS_PlayerCamera->UpdateCameraHeading();
}

// @f4 0x140bd6e00  game/interface/menus/VATSMenu.cpp:3100
namespace ns_VATSMenuPrivate_VatsMenuObj_HandleMessage {
// Scaleform key event: type 5 is a key press, keyCode follows the Windows arrow-key codes.
struct KeyEvent {
    int type;
    int unk04;
    int keyCode;
};

struct UIMessageData {
    const void* const* vtable;
    uint64_t unk08;
    uint64_t unk10;
    KeyEvent* scaleformEvent;
};

class UIMessage {
public:
    virtual ~UIMessage();
    virtual UIMessageData* QData();
    virtual const UIMessageData* QDataConst();

    uint64_t menu;
    int type;
};

extern float fVatsEffectBurstIntensity_uValue_str;
extern float fVatsEffectBurstFadeRate_uValue_str;
extern float VatsEffectControl_ScreenEffects_fBurstState;
extern float VatsEffectControl_ScreenEffects_fBurstFadeRate;

struct VatsMenuObj {
    int VATSMenuPrivate_VatsMenuObj_FindNewPartSelection(int forward);
    void VATSMenuPrivate_VatsMenuObj_SelectPart(int index);
    void VATSMenuPrivate_VatsMenuObj_SetMenuState(int mode);
    void VATSMenuPrivate_VatsMenuObj_HandleMessage(UIMessage& message);

    int GetState() const { return *reinterpret_cast<const int*>(reinterpret_cast<const uint8_t*>(this) + 0x1238); }
};

// Moves the selection when an arrow key press arrives while the menu is in state 3 or 4.
void VatsMenuObj::VATSMenuPrivate_VatsMenuObj_HandleMessage(UIMessage& arMessage)
{
    if (arMessage.QDataConst() && arMessage.type == 5) {
        const UIMessageData* data = arMessage.QDataConst();
        if (GetState() == 3 || GetState() == 4) {
            KeyEvent* key = data->scaleformEvent;
            if (key && key->type == 5) {
                int forward;
                switch (key->keyCode) {
                case 0x25:
                case 0x28:
                    forward = 1;
                    break;
                case 0x26:
                case 0x27:
                    forward = 0;
                    break;
                default:
                    return;
                }
                int index = VATSMenuPrivate_VatsMenuObj_FindNewPartSelection(forward);
                if (index != -1) {
                    VATSMenuPrivate_VatsMenuObj_SelectPart(index);
                    VATSMenuPrivate_VatsMenuObj_SetMenuState(VATSMenuPrivate::STATE_TARGET_SELECT);
                    VatsEffectControl_ScreenEffects_fBurstState = fVatsEffectBurstIntensity_uValue_str;
                    VatsEffectControl_ScreenEffects_fBurstFadeRate = fVatsEffectBurstFadeRate_uValue_str;
                }
            }
        }
    }
}
}   // namespace ns_VATSMenuPrivate_VatsMenuObj_HandleMessage

// @f4 0x140bd9670  game/interface/menus/VATSMenu.cpp:2678
namespace ns_VATSMenuPrivate_VatsMenuObj_StartPlayback {
struct VatsMenuObj;
struct RefCounted;

struct VatsMenuObj
{
    uint8_t pad0[0x1228];
    int field_1228;
    void StartPlayback();
};

struct RefCounted
{
    void** vtable;
    int refCount;
};


extern "C" __declspec(noalias) bool VATSMenuPrivate_VatsMenuObj_GetCurrentTarget(VatsMenuObj* a1, SmartPtr** a2);
extern "C" void VATSMenuPrivate_VatsMenuObj_SetMenuState(VatsMenuObj* a1, int state);

void VatsMenuObj::StartPlayback()
{
    RefCounted* target = 0;
    {
        union { SmartPtr* sptarget; unsigned char pad_1[8]; }; sptarget = 0;

        if (VATSMenuPrivate_VatsMenuObj_GetCurrentTarget(this, &sptarget) && field_1228 != 0)
        {
            VATSMenuPrivate_VatsMenuObj_SetMenuState(this, VATSMenuPrivate::STATE_PLAYBACK);
        }
        target = (RefCounted*)sptarget;
    }

    if (target != 0)
    {
        auto t1 = (uint8_t*)target;
        RefCounted* ref = (RefCounted*)(t1 + 0x20);
        long oldCount = _InterlockedExchangeAdd((long*)&ref->refCount, -1);
        if (((oldCount - 1) & 0x3ff) == 0)
        {
            void** vt = ref->vtable;
            return ((void (__stdcall*)(RefCounted*))vt[1])(ref);
        }
    }
}
}   // namespace ns_VATSMenuPrivate_VatsMenuObj_StartPlayback

// @f4 0x140bd96e0  game/interface/menus/VATSMenu.cpp:2697
namespace ns_VATSMenuPrivate_VatsMenuObj_CycleBodyPart {
extern "C" int VATSMenuPrivate_VatsMenuObj_FindNewPartSelection(void* self, int flag);
extern "C" void VATSMenuPrivate_VatsMenuObj_SelectPart(void* self, int index);
extern "C" void VATSMenuPrivate_VatsMenuObj_SetMenuState(void* self, int mode);
extern "C" float fVatsEffectBurstIntensity_uValue_str;
extern "C" float fVatsEffectBurstFadeRate_uValue_str;
extern "C" float VatsEffectControl_ScreenEffects_fBurstState;
extern "C" float VatsEffectControl_ScreenEffects_fBurstFadeRate;

extern "C" void VATSMenuPrivate_VatsMenuObj_CycleBodyPart(void* self, bool aDirection)
{
    int index = VATSMenuPrivate_VatsMenuObj_FindNewPartSelection(self, aDirection == 0 ? 1 : 0);
    if (index == -1) {
        return;
    }
    VATSMenuPrivate_VatsMenuObj_SelectPart(self, index);
    VATSMenuPrivate_VatsMenuObj_SetMenuState(self, VATSMenuPrivate::STATE_TARGET_SELECT);
    VatsEffectControl_ScreenEffects_fBurstState = fVatsEffectBurstIntensity_uValue_str;
    VatsEffectControl_ScreenEffects_fBurstFadeRate = fVatsEffectBurstFadeRate_uValue_str;
}
}   // namespace ns_VATSMenuPrivate_VatsMenuObj_CycleBodyPart

// @f4 0x140bd9740  game/interface/menus/VATSMenu.cpp:2687
namespace ns_VATSMenuPrivate_VatsMenuObj_CycleTarget {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace VATSMenuPrivate
{

class VatsMenuObj
{
public:
    void CycleTarget(bool forward);

    uint8_t unknown000[0x230];
    int32_t targetCount;
    uint8_t unknown234[0xFFC];
    int32_t selectedTarget;
};

}

void VATSMenuPrivate_VatsMenuObj_SetMenuState(void* object, int state);
void VATSMenuPrivate_VatsMenuObj_SelectTarget(void* object, unsigned int index);

void VATSMenuPrivate::VatsMenuObj::CycleTarget(bool abDirection)
{
    int32_t index = (abDirection ? 1 : -1) + selectedTarget;
    int32_t count = targetCount;
    if (count > 0)
    {
        if (index < 0)
            index = count - ((-1 - index) % count) - 1;
        else if (index >= count)
            index = index % count;
    }
    VATSMenuPrivate_VatsMenuObj_SetMenuState(this, ::VATSMenuPrivate::STATE_TARGET_SELECT);
    VATSMenuPrivate_VatsMenuObj_SelectTarget(this, (unsigned int)index);
}
}   // namespace ns_VATSMenuPrivate_VatsMenuObj_CycleTarget

// @f4 0x140bd97c0  game/interface/menus/VATSMenu.cpp:2709
namespace ns_VATSMenuPrivate_VatsMenuObj_PlayCriticalEffects {
void SendHUDMessage_ShowVATSCritAppliedAnimation();
char* ImageSpaceModifierInstanceForm_Trigger(char*, float, uint32_t);
extern char* VATSCriticalButtonImageSpaceModifier_pForm;
extern float real_3f800000;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void VATSMenuPrivate_VatsMenuObj_PlayCriticalEffects()
{
    SendHUDMessage_ShowVATSCritAppliedAnimation();
    char* value2 = VATSCriticalButtonImageSpaceModifier_pForm;
    float value3 = real_3f800000;
    char* result4 = ImageSpaceModifierInstanceForm_Trigger(value2, value3, 0);
    if (result4 != 0) {
        *reinterpret_cast<uint32_t*>((result4 + 0x24)) |= 0x8;
    }
}
}   // namespace ns_VATSMenuPrivate_VatsMenuObj_PlayCriticalEffects

// @f4 0x140bd9800  game/interface/menus/VATSMenu.cpp:2718
namespace ns_VATSMenuPrivate_VatsMenuObj_ExecuteCritical {
struct VatsMenuObj {  // src: PDB 1.10.155
    char pad0[0x8];
    char gfObject[0x8];   // BSGFxObject subobject at offset 0x8
    char pad1[0x1228];
    int eStateIndex;      // offset 0x1238
};

struct PlayerObject {  // src: PDB 1.10.155
    char pad0[0xd48];
    float fVATSCriticalCharge;        // offset 0xd48
    unsigned int uiVATSCriticalCount; // offset 0xd4c
};


extern "C" float fVATSCriticalChargeLimit_uValue_str;
extern "C" const char str_DisableCriticalButton[];
extern "C" void* BSTSingletonSDMBase_pinstanceS_VATS;
extern "C" void* VATSCriticalButtonImageSpaceModifier_pForm;
extern "C" PlayerObject* pPlayer_2;

extern "C" bool VATS_CanActivateCriticals(void* pVATS);  // VATS::CanActivateCriticals  // src: PDB 1.10.155
extern "C" bool VATS_ApplyCritical(void* pVATS);  // VATS::ApplyCritical  // src: PDB 1.10.155
extern "C" void SendHUDMessage_ShowVATSCritAppliedAnimation();             // SendHUDMessage::ShowVATSCritAppliedAnimation  // src: PDB 1.10.155
extern "C" ImageSpaceModifierInstanceForm* ImageSpaceModifierInstanceForm_Trigger(void* pForm, float strength, void* p);  // ImageSpaceModifierInstanceForm::Trigger  // src: PDB 1.10.155
extern "C" void BSGFxObject_Invoke(void* pObject, const char* pName, void* pArg);  // BSGFxObject::Invoke  // src: PDB 1.10.155

// VATSMenuPrivate::VatsMenuObj::ExecuteCritical  // src: PDB 1.10.155
extern "C" void VATSMenuPrivate_VatsMenuObj_ExecuteCritical(VatsMenuObj* thisPtr) {
    if (thisPtr->eStateIndex == VATSMenuPrivate::STATE_PLAYBACK &&
        (!(fVATSCriticalChargeLimit_uValue_str > pPlayer_2->fVATSCriticalCharge) ||
         pPlayer_2->uiVATSCriticalCount > 0) &&
        VATS_CanActivateCriticals(BSTSingletonSDMBase_pinstanceS_VATS) &&
        VATS_ApplyCritical(BSTSingletonSDMBase_pinstanceS_VATS))
    {
        SendHUDMessage_ShowVATSCritAppliedAnimation();
        ImageSpaceModifierInstanceForm* pInstance = ImageSpaceModifierInstanceForm_Trigger(VATSCriticalButtonImageSpaceModifier_pForm, 1.0f, nullptr);
        if (pInstance != nullptr) {
            pInstance->uiFlags |= 8u;
        }
        if (fVATSCriticalChargeLimit_uValue_str > pPlayer_2->fVATSCriticalCharge &&
            pPlayer_2->uiVATSCriticalCount == 0)
        {
            BSGFxObject_Invoke(&thisPtr->gfObject, str_DisableCriticalButton, nullptr);
        }
    }
}
}   // namespace ns_VATSMenuPrivate_VatsMenuObj_ExecuteCritical

// @f4 0x140bd9900  game/interface/menus/VATSMenu.cpp:2739
namespace ns_VATSMenuPrivate_VatsMenuObj_CancelTargetSelect {
struct VatsMenuObj;
struct Object2;
struct Object3;

struct VatsMenuObj
{
    uint8_t pad0[0x6a0];
    unsigned char m6a0;
    uint8_t pad6a1[0xb87];
    int m1228;
    void CancelTargetSelect();
};

struct Object2
{
    int m0;
    uint8_t pad4[0x4];
    void* m8;
    uint8_t pad10[0xb78];
    int mb88;
};

struct Object3
{
    int m0;
    uint8_t pad4[0x4];
    void* m8;
    uint8_t pad10[0xa0];
    int mb0;
};

extern void* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
extern void* BSTSingletonSDMBase_pinstanceS_VATS;
void VATSMenuPrivate_VatsMenuObj_RefreshActions(VatsMenuObj*, unsigned char);
void BSTArray_DestructItems_3_2944(Object2*, int, int);
void VATS_RemoveLastCommand(void*);
void UIUtils_PlayMenuSound_char(const char*);
void* InterfaceStrings_QVATSMenu();
void UIMessageQueue_AddMessage(void*, void*, int);

void VatsMenuObj::CancelTargetSelect()
{
    if (m1228 != 0)
    {
        Object2* sub = (Object2*)((uint8_t*)this + 0x6a0);
        void* value2;
        if ((sub->m0 & 0x80000000) != 0)
        {
            value2 = (uint8_t*)sub + 8;
        }
        else
        {
            value2 = *(void**)((uint8_t*)sub + 8);
        }
        Object3* sub2 = (Object3*)((uint8_t*)value2 + (((unsigned __int64)(unsigned int)(sub->mb88 - 1)) * 0xb8));
        void* value5;
        if (sub2->mb0 == 0)
        {
            value5 = 0;
        }
        else
        {
            void* value4;
            if ((sub2->m0 & 0x80000000) != 0)
            {
                value4 = (uint8_t*)sub2 + 8;
            }
            else
            {
                value4 = *(void**)((uint8_t*)sub2 + 8);
            }
            value5 = value4;
        }
        void* value7 = 0;
        if (sub2->mb0 != 0)
        {
            void* value6;
            if ((sub2->m0 & 0x80000000) != 0)
            {
                value6 = (uint8_t*)sub2 + 8;
            }
            else
            {
                value6 = *(void**)((uint8_t*)sub2 + 8);
            }
            value7 = (uint8_t*)value6 + (((unsigned __int64)(unsigned int)sub2->mb0) * 0x38);
        }
        if (value5 != value7)
        {
            void* cur = value5;
            do
            {
                VATS_RemoveLastCommand(BSTSingletonSDMBase_pinstanceS_VATS);
                cur = (uint8_t*)cur + 0x38;
            } while (cur != value7);
        }
        BSTArray_DestructItems_3_2944(sub, sub->mb88 - 1, 1);
        --sub->mb88;
        VATSMenuPrivate_VatsMenuObj_RefreshActions(this, 1);
        UIUtils_PlayMenuSound_char("UIMenuCancel");
        return;
    }
    void* value14 = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
    void* result4 = InterfaceStrings_QVATSMenu();
    UIMessageQueue_AddMessage(value14, result4, UIMT_HIDE);
}
}   // namespace ns_VATSMenuPrivate_VatsMenuObj_CancelTargetSelect

// @f4 0x140bd9a20  game/interface/menus/VATSMenu.cpp:3502
namespace ns_VATSMenuPrivate_VatsMenuObj_ProcessEvent_WeaponFiredEvent {
// What an event sink tells its source after an event.  src: PC_PDB_2019 (BSEventNotifyControl)
enum BSEventNotifyControl {
    BSEventNotify_Continue = 0,
    BSEventNotify_Stop = 1
};


class ActorValueInfo;

// The weapon record; its bases are not modelled.  src: PC_PDB_2019 (TESObjectWEAP)
class TESObjectWEAP {
public:
    // The weapon's instance data.  src: PC_PDB_2019 (TESObjectWEAP::InstanceData, 312 bytes)
    struct InstanceData {
        void* vtable;
        uint32_t uiRefCount;
        void* pAttackSound;
        void* pAttackSound2D;
        void* pAttackLoop;
        void* pAttackFailSound;
        void* pIdleSound;
        void* pEquipSound;
        void* pUnEquipSound;
        void* pFastEquipSound;
        void* pBlockBashData;
        void* pImpactDataSet;
        void* pNPCAddAmmoList;
        void* pAmmo;
        void* pEquipSlot;
        void* pEffect;
        void* pKeywords;
        void* pAimModel;
        void* pZoomData;
        void* pRangedData;
        void* pEnchantments;
        void* pMaterialSwapA;
        void* pDamageTypesA;
        void* pActorValuesA;
        float fAttackSeconds;
        float fReloadSpeed;
        float fSpeed;
        float fReach;
        float fMinRange;
        float fMaxRange;
        float fAttackDelaySec;
        float fDamageToWeaponMult;
        float fOutOfRangeDamageMult;
        float fSecondaryDamage;
        float fCriticalChargeBonus;
        float fWeight;
        float fSoundLevelMult;
        float fAttackActionPointCost;
        float fFullPowerSeconds;
        float fMinPowerPerShot;
        float fColorRemappingIndex;
        float fCriticalDamageMult;
        int eStaggerValue;
        uint32_t uiValue;
        uint32_t uiFlags;
        int eSoundLevel;
        int eHitBehavior;
        ActorValueInfo* pSkill;
        ActorValueInfo* pResistance;
        uint16_t usAmmoCapacity;
        uint16_t usAttackDamage;
        uint16_t usRank;
        uint8_t cAccuracyBonus;
        char eType;
    };

    uint64_t unk000;
    uint64_t SourceFiles_pArray;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t ObjectTemplate_ItemA_pBuffer;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t PreviewTransform_pTransform;
    uint64_t SoundTagComponent;
    uint64_t unk068;
    uint64_t strFullName_StringData_pData;
    uint64_t unk078;
    uint64_t cModel_pData;
    uint64_t pTexturesA;
    uint64_t pMaterialsA;
    uint64_t pAddonsA;
    uint64_t unk0a0;
    uint64_t pSwapForm;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t TextureName_pData;
    uint64_t unk0c8;
    uint64_t pFormEnchanting;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t pData;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t Icon_TextureName_pData;
    uint64_t unk120;
    uint64_t pPickupSound;
    uint64_t pPutdownSound;
    uint64_t unk138;
    uint64_t pBlockBashImpactDataSet;
    uint64_t pAltBlockMaterialType;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t pKeywordsA;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t pInstanceNamingRules;
    InstanceData WeaponData;
};


// The first bases of a reference; not modelled.  src: PC_PDB_2019 (TESObjectREFR)
class Unknown_Form {
public:
    virtual ~Unknown_Form();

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
};

// The actor value interface of a reference.  src: PC_PDB_2019 (ActorValueOwner); order: modding community
class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& akInfo);
    virtual float GetPermanentActorValue(const ActorValueInfo& akInfo);
    virtual float GetBaseActorValue(const ActorValueInfo& akInfo);
    virtual void SetBaseActorValue(const ActorValueInfo& akInfo, float afValue);
    virtual void ModBaseActorValue(const ActorValueInfo& akInfo, float afDelta);
    virtual void ModActorValue(int aeModifier, const ActorValueInfo& akInfo, float afDelta);
};

class TESObjectREFR : public Unknown_Form, public ActorValueOwner {
};

class Actor : public TESObjectREFR {
public:
    const ActorValueInfo& GetActionCostActorValue() const;  // src: PC_PDB_2019 0x140df7770
};

// The player.
extern Actor* pPlayer_2;

// fVATSAPCostWeaponThrown.  src: image (the setting's key)
extern SettingT<GameSettingCollection> fVATSAPCostWeaponThrown;

// A reference-counted pointer.  src: PC_PDB_2019 (NiPointer)
template <class T>
class NiPointer {
public:
    T* get() const { return m_pObject; }

    T* m_pObject;
};


// Sent when a weapon fires.  src: PC_PDB_2019 (WeaponFiredEvent)
class WeaponFiredEvent {
public:
    const BGSObjectInstanceT<TESObjectWEAP>& rWeapon;
    const NiPointer<TESObjectREFR> spShooter;
    const void* rLaunchedProjectileA;
};

namespace VATSMenuPrivate {

// The VATS menu's event object.  src: PC_PDB_2019 (VATSMenuPrivate::VatsMenuObj)
class VatsMenuObj : public BSTEventSink<WeaponFiredEvent> {
public:
    virtual BSEventNotifyControl ProcessEvent(const WeaponFiredEvent& arEvent, BSTEventSource<WeaponFiredEvent>*);
};

// Charges the player's action points for a thrown weapon (types 10 and 11) fired in VATS.
// src: PC_PDB_2019 0x140bd9a20
BSEventNotifyControl VatsMenuObj::ProcessEvent(const WeaponFiredEvent& arEvent, BSTEventSource<WeaponFiredEvent>*)
{
    Actor* pPlayer = pPlayer_2;
    if (arEvent.spShooter.get() == pPlayer) {
        TESObjectWEAP* pWeapon = arEvent.rWeapon.pObject;
        if (pWeapon && (pWeapon->WeaponData.eType == 10 || pWeapon->WeaponData.eType == 11)) {
            pPlayer->ModActorValue(2, pPlayer->GetActionCostActorValue(), -fVATSAPCostWeaponThrown.uValue.f);
        }
    }
    return BSEventNotify_Continue;
}

}
}   // namespace ns_VATSMenuPrivate_VatsMenuObj_ProcessEvent_WeaponFiredEvent

// @f4 0x140bd9ab0  game/interface/menus/VATSMenu.cpp:3513
namespace ns_VATSMenuPrivate_VatsMenuObj_ProcessEvent_TESContainerChangedEvent {
// What an event sink tells its source after an event.  src: PC_PDB_2019 (BSEventNotifyControl)
enum BSEventNotifyControl {
    BSEventNotify_Continue = 0,
    BSEventNotify_Stop = 1
};


class ActorValueInfo;

// A form: the form ID lies at 0x14.  src: PC_PDB_2019 (TESForm)
class TESFileArray;
class TESForm {
public:
    virtual ~TESForm();

    static TESForm* GetFormByNumericID(uint32_t auiFormID);

    TESFileArray* pSourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t iInGameFormFlags;
    uint8_t cFormType;
    uint8_t unk1b;
    uint32_t unk1c;
};

// The keyword interface of a form.  src: PC_PDB_2019 (IKeywordFormBase)
class IKeywordFormBase {
public:
    virtual void Unk00();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData);
};


// The keywords of a form.  src: PC_PDB_2019 (BGSKeywordForm)
class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase {
public:
    static BGSKeywordForm* GetFormAsKeywordForm(TESForm* apForm);
};

// The first bases of a reference past the form; not modelled.  src: PC_PDB_2019 (TESObjectREFR)
class Unknown_RefBase : public TESForm {
public:
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
};

// The actor value interface of a reference.  src: PC_PDB_2019 (ActorValueOwner); order: modding community
class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& akInfo);
    virtual float GetPermanentActorValue(const ActorValueInfo& akInfo);
    virtual float GetBaseActorValue(const ActorValueInfo& akInfo);
    virtual void SetBaseActorValue(const ActorValueInfo& akInfo, float afValue);
    virtual void ModBaseActorValue(const ActorValueInfo& akInfo, float afDelta);
    virtual void ModActorValue(int aeModifier, const ActorValueInfo& akInfo, float afDelta);
};

class TESObjectREFR : public Unknown_RefBase, public ActorValueOwner {
};

class Actor : public TESObjectREFR {
public:
    const ActorValueInfo& GetActionCostActorValue() const;  // src: PC_PDB_2019 0x140df7770
};

// The player.
extern Actor* pPlayer_2;

// The keyword of the items whose use costs action points in VATS.
extern BGSKeyword* KeywordStimpakObject_pForm;

// src: f4decomp_symbols.json (the setting's real name)
extern SettingT<GameSettingCollection> fVATSAPCostStimpak;

// Sent when an item moves between containers.  src: PC_PDB_2019 (TESContainerChangedEvent)
struct TESContainerChangedEvent {
    uint32_t uiOldContainerFormID;
    uint32_t uiNewContainerFormID;
    uint32_t uiBaseObjFormID;
    int32_t iItemCount;
    uint32_t uiReferenceFormID;
    uint16_t usUniqueID;
};

namespace VATSMenuPrivate {

// The VATS menu's event object.  src: PC_PDB_2019 (VATSMenuPrivate::VatsMenuObj); only this sink is modelled
class VatsMenuObj : public BSTEventSink<TESContainerChangedEvent> {
public:
    virtual BSEventNotifyControl ProcessEvent(const TESContainerChangedEvent& arEvent, BSTEventSource<TESContainerChangedEvent>*);
};

// Charges the player's action points when an item with the keyword leaves the player's inventory without going to
// another container.
// src: PC_PDB_2019 0x140bd9ab0
BSEventNotifyControl VatsMenuObj::ProcessEvent(const TESContainerChangedEvent& arEvent, BSTEventSource<TESContainerChangedEvent>*)
{
    if (arEvent.uiOldContainerFormID == pPlayer_2->iFormID && arEvent.uiNewContainerFormID == 0) {
        BGSKeywordForm* pKeywords = BGSKeywordForm::GetFormAsKeywordForm(TESForm::GetFormByNumericID(arEvent.uiBaseObjFormID));
        if (pKeywords && pKeywords->HasKeyword(KeywordStimpakObject_pForm, nullptr)) {
            Actor* pPlayer = pPlayer_2;
            pPlayer->ModActorValue(2, pPlayer->GetActionCostActorValue(), -fVATSAPCostStimpak.uValue.f);
        }
    }
    return BSEventNotify_Continue;
}

}
}   // namespace ns_VATSMenuPrivate_VatsMenuObj_ProcessEvent_TESContainerChangedEvent

// @f4 0x140bd9b60  game/interface/menus/VATSMenu.cpp:3337
namespace ns_VATSMenuPrivate_VatsMenuObj_ShouldHandleEvent {
struct InputEvent;
struct Object2;
struct Object3;

struct InputEvent
{
    virtual void vf0();
    virtual void HasIDCode();
    virtual Object2* QUserEvent();
    uint8_t pad8[0x8];
    int eEventType; // +0x10
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    void* m0; // +0x0
};

extern int UserEvents_QLook_local_static_guard;
extern int UserEvents_QChangePart_local_static_guard;
extern void* UserEvents_QLook_LookStr;
extern void* UserEvents_QChangePart_ChangePartStr;
Object3* UserEvents_QCursor(void*);
void* BSFixedString_ctor_char(void*, const char*);
void* atexit_atonexit(void (*)());
void atexit_UserEvents_QLook_LookStr();
void atexit_UserEvents_QChangePart_ChangePartStr();

bool VATSMenuPrivate_VatsMenuObj_ShouldHandleEvent(void* apArg1, InputEvent* apEvent)
{
    if ((UserEvents_QLook_local_static_guard & 1) == 0)
    {
        UserEvents_QLook_local_static_guard = UserEvents_QLook_local_static_guard | 1;
        BSFixedString_ctor_char(&UserEvents_QLook_LookStr, "Look");
        atexit_atonexit(atexit_UserEvents_QLook_LookStr);
    }
    Object2* result3 = apEvent->QUserEvent();
    if (result3->m0 != UserEvents_QLook_LookStr)
    {
        if ((UserEvents_QChangePart_local_static_guard & 1) == 0)
        {
            UserEvents_QChangePart_local_static_guard = UserEvents_QChangePart_local_static_guard | 1;
            BSFixedString_ctor_char(&UserEvents_QChangePart_ChangePartStr, "ChangePart");
            atexit_atonexit(atexit_UserEvents_QChangePart_ChangePartStr);
        }
        Object2* result6 = apEvent->QUserEvent();
        if (result6->m0 != UserEvents_QChangePart_ChangePartStr)
        {
            Object3* result7 = UserEvents_QCursor(UserEvents_QChangePart_ChangePartStr);
            Object2* result8 = apEvent->QUserEvent();
            if (result8->m0 != result7->m0 && apEvent->eEventType != IET_BUTTON)
            {
                return false;
            }
        }
    }
    return true;
}
}   // namespace ns_VATSMenuPrivate_VatsMenuObj_ShouldHandleEvent

// @f4 0x140bd9f50  game/interface/menus/VATSMenu.cpp:3341
namespace ns_VATSMenuPrivate_VatsMenuObj_HandleEvent_CursorMoveEvent {
void VATSMenuPrivate_VatsMenuObj_MousePickLimb(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void VATSMenuPrivate_VatsMenuObj_HandleEvent_CursorMoveEvent(char* self, char* apEvent)
{
    uint32_t value1 = *reinterpret_cast<uint32_t*>((self + 0x1188));
    if (value1 != 5) {
        VATSMenuPrivate_VatsMenuObj_MousePickLimb((self - 0xB0));
        *reinterpret_cast<uint32_t*>((apEvent + 0x24)) = 2;
        return;
    }
    *reinterpret_cast<uint32_t*>((apEvent + 0x24)) = 2;
}
}   // namespace ns_VATSMenuPrivate_VatsMenuObj_HandleEvent_CursorMoveEvent

// @f4 0x140bda0d0  game/interface/menus/VATSMenu.cpp:1335
namespace ns_VATSMenuPrivate_VatsMenuObj_AppendShaderFXInfos {
extern "C" void BSGFxShaderFXTarget_AppendShaderFXInfos(void* self, void* a, void* b);

struct VatsMenuObj {
    uint8_t unk00[0x280];
    uint32_t unk280;
    uint8_t unk284[4];
    void* unk288;
    uint8_t unk290[0x78];
    uint32_t unk308;
};

extern "C" void VATSMenuPrivate_VatsMenuObj_AppendShaderFXInfos(VatsMenuObj* self, void* arColorFXInfosA, void* arBackgroundFXInfosA)
{
    BSGFxShaderFXTarget_AppendShaderFXInfos(self, arColorFXInfosA, arBackgroundFXInfosA);
    uint32_t eax = self->unk308;
    void** rbx;
    if (eax == 0) {
        rbx = nullptr;
    } else if (self->unk280 & 0x80000000U) {
        rbx = &self->unk288;
    } else {
        rbx = static_cast<void**>(self->unk288);
    }
    void** rsi = nullptr;
    if (eax != 0) {
        void* base;
        if (self->unk280 & 0x80000000U) {
            base = &self->unk288;
        } else {
            base = self->unk288;
        }
        rsi = reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(base) + static_cast<uint64_t>(eax) * 8);
    }
    if (rbx != rsi) {
        do {
            void* rcx = *rbx;
            void** vtbl = *static_cast<void***>(rcx);
            reinterpret_cast<void(*)(void*, void*, void*)>(vtbl[1])(rcx, arColorFXInfosA, arBackgroundFXInfosA);
            ++rbx;
        } while (rbx != rsi);
    }
}
}   // namespace ns_VATSMenuPrivate_VatsMenuObj_AppendShaderFXInfos

// @f4 0x140bda190  game/interface/menus/VATSMenu.cpp:1347
namespace ns_VATSMenuPrivate_VatsMenuObj_OnCritAnimationComplete {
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

struct Sub {
    uint8_t unk00[8];
    uint8_t flag8;
    uint8_t flag9;
    uint8_t unka[2];
    BSSpinLock lock;
};

struct VatsMenuObj {
    uint8_t unk00[0x1578];
    Sub sub;
    void OnCritAnimationComplete();
};

extern "C" void BSTValueEventSource_ShowingVATSCritAnim_BroadcastEvent(Sub* sub);

void VatsMenuObj::OnCritAnimationComplete() {
    Sub* sub = &this->sub;
    LockGuard guard(&sub->lock);
    if (sub->flag9) {
        sub->flag8 = 0;
    } else {
        sub->flag8 = 0;
        sub->flag9 = 1;
    }
    BSTValueEventSource_ShowingVATSCritAnim_BroadcastEvent(sub);
}
}   // namespace ns_VATSMenuPrivate_VatsMenuObj_OnCritAnimationComplete

// @f4 0x140bdb7a0  game/interface/menus/VATSMenu.cpp:2946
namespace ns_VATSMenuPrivate_VatsMenuObj_GetCurrentTarget {

class TESObjectREFR
{
public:
    char pad00[0x20];
    BSHandleRefObject kHandleRefObject;     // 0x20 (BSHandleRefObject base)
};

template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            if (apObject)
                apObject->kHandleRefObject.IncRefCount();
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
                pOld->kHandleRefObject.DecRefCount();
        }
        return *this;
    }

    NiPointer& operator=(const NiPointer& arPointer)
    {
        T* pOld = m_pObject;
        T* pNew = arPointer.m_pObject;
        if (pOld != pNew)
        {
            if (pNew)
                pNew->kHandleRefObject.IncRefCount();
            m_pObject = pNew;
            if (pOld)
                pOld->kHandleRefObject.DecRefCount();
        }
        return *this;
    }

    T* m_pObject;
};

template <class T>
class LocalBSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t i) { return static_cast<T*>(data)[i]; }
};

namespace VATSMenuPrivate {

struct TargetHeading
{
    uint32_t uiTargetIndex;
    float fHeading;
};

class VatsMenuObj
{
public:
    char pad000[0x220];
    LocalBSTArray<NiPointer<TESObjectREFR> > TargetsA;          // 0x220
    LocalBSTArray<TargetHeading> TargetsByHeadingA;             // 0x238
    char pad250[0x1230 - 0x250];
    unsigned int uiHeadingTargetIndex;                               // 0x1230

private:
    bool GetCurrentTarget(NiPointer<TESObjectREFR>& aspTarget);
};

// src: PC_PDB_2019 0x140bdb7a0
bool VatsMenuObj::GetCurrentTarget(NiPointer<TESObjectREFR>& aspTarget)
{
    if (uiHeadingTargetIndex < TargetsByHeadingA.size)
        aspTarget = TargetsA[TargetsByHeadingA[uiHeadingTargetIndex].uiTargetIndex];
    else
        aspTarget = 0;
    return aspTarget.m_pObject != 0;
}

}
}   // namespace ns_VATSMenuPrivate_VatsMenuObj_GetCurrentTarget

// @f4 0x140bde3c0  game/interface/menus/VATSMenu.cpp:2308
namespace ns_VATSMenuPrivate_VatsMenuObj_UpdateOcclusionQueries {
struct OcclusionQueryFunctor {
  OcclusionQueryFunctor() {}
};

struct PartEntry {
  virtual void Update(uint32_t index) = 0;
  virtual void Finish(uint32_t index) = 0;
  virtual void Reset(uint32_t index) = 0;
};

struct PartArray {
  PartEntry** data;
  uint32_t capacity;
  uint32_t size;
};

struct VatsMenuObj {
  uint8_t pad0[0x310];
  uint8_t parts[0x129c];
  float totalTimer;
  float queryTimer;
    void UpdateOcclusionQueries(float deltaTime);
};

extern float fVATSOcclusionQueryIssueSec_uValue_str;

void BSTArray_ForEach_PartInfo(void* rawArray, const OcclusionQueryFunctor&)
{
  PartArray* array = reinterpret_cast<PartArray*>(rawArray);
  for (uint32_t i = 0; i < array->size; ++i) {
    PartEntry* entry = array->data[i];
    if (!entry) {
      continue;
    }
    entry->Update(i);
    entry->Finish(i + 1);
    entry->Reset(i + 2);
    entry->Update(i + 3);
    entry->Finish(i + 4);
    entry->Reset(i + 5);
    entry->Update(i + 6);
    entry->Finish(i + 7);
    entry->Reset(i + 8);
    entry->Update(i + 9);
    entry->Finish(i + 10);
    entry->Reset(i + 11);
    entry->Update(i + 12);
    entry->Finish(i + 13);
    entry->Reset(i + 14);
    entry->Update(i + 15);
    entry->Finish(i + 16);
    entry->Reset(i + 17);
  }
}

void VatsMenuObj::UpdateOcclusionQueries(float afTimeDelta)
{
  totalTimer += afTimeDelta;
  queryTimer += afTimeDelta;
  if (queryTimer >= fVATSOcclusionQueryIssueSec_uValue_str) {
    queryTimer = 0.0f;
    BSTArray_ForEach_PartInfo(&parts, OcclusionQueryFunctor());
  }
}
}   // namespace ns_VATSMenuPrivate_VatsMenuObj_UpdateOcclusionQueries

// @f4 0x140bde410  game/interface/menus/VATSMenu.cpp:3442
namespace ns_VATSMenuPrivate_VatsMenuObj_InitializeVATSPredictionCommand {
struct ActionInfo;
struct VATSCommand;
struct Object3;

struct ActionInfo
{
    uint8_t pad0[0x18];
    int m18; // +0x18
};

struct VATSCommand
{
    int uiRefCount; // +0x0
    uint8_t pad4[0x1c];
    unsigned char m20; // +0x20
    uint8_t pad21[0x100];
    unsigned char m121; // +0x121
};

struct Object3
{
    uint8_t pad0[0xc4];
    int mc4; // +0xc4
};


void BSTSmartPointerIntrusiveRefCount_VATSCommand_Release(void*);
unsigned char ActionPoints_IsAttackAction(int);
void VATSMenuPrivate_SetVATSCommandValues(void*, void*, void*, unsigned char);
void HitData_InitializeHitData_BSTSmartPointer(Object3*, void*);

void VATSMenuPrivate_VatsMenuObj_InitializeVATSPredictionCommand(void* apArg1, VATSCommand* arCommand, ActionInfo* apArg3, bool abForceHit)
{
    void* tmp;
    VATSMenuPrivate_SetVATSCommandValues(arCommand, apArg3, apArg3, abForceHit);
    if (ActionPoints_IsAttackAction(apArg3->m18) != 0)
    {
        if (abForceHit != 0)
        {
            arCommand->m121 |= -0x80;
        }
        tmp = arCommand;
        Object3* sub = (Object3*)&arCommand->m20;
        sub->mc4 |= 0x3000;
        if (arCommand != 0)
        {
            _InterlockedIncrement((long*)&arCommand->uiRefCount);
        }
        HitData_InitializeHitData_BSTSmartPointer(sub, &tmp);
        BSTSmartPointerIntrusiveRefCount_VATSCommand_Release(tmp);
    }
}
}   // namespace ns_VATSMenuPrivate_VatsMenuObj_InitializeVATSPredictionCommand

// @f4 0x140bde4a0  game/interface/menus/VATSMenu.cpp:3459
namespace ns_VATSMenuPrivate_VatsMenuObj_InitializeVATSPlaybackCommand {
namespace BGSBodyPartDefs { enum LIMB_ENUM { Torso, LimbCount = 26 }; }
class ActorValueInfo {
public:
    char valueData[0x170];
    int eAVType;
};
class BGSBodyPart {
public:
    char nodeAndPartData[0x100];
    ActorValueInfo *pActorValue;
    char damageData[0xf];
    unsigned char ucToHitChance;
};
class BGSBodyPartData {
public:
    BGSBodyPart *GetBodyPart(BGSBodyPartDefs::LIMB_ENUM) const;
};
class Actor;
class TESObjectREFR : public TESForm {
public:
    Actor *AsActor();
};
class Actor : public TESObjectREFR {
public:
    BGSBodyPartData *GetBodyPartData() const;
};
inline Actor *TESObjectREFR::AsActor() { return cFormType == 0x41 ? static_cast<Actor*>(this) : 0; }
class VATSCommand;
struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy> class BSTSmartPointer {
public:
    T *ptr;
    BSTSmartPointer(T *p) : ptr(p) { if (p) _InterlockedIncrement(&p->uiRefCount); }
    ~BSTSmartPointer();
};
extern void BSTSmartPointerIntrusiveRefCount_VATSCommand_Release(VATSCommand*);
template<> inline BSTSmartPointer<VATSCommand,BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer() { BSTSmartPointerIntrusiveRefCount_VATSCommand_Release(ptr); }
class HitData {
public:
    char hitFields[0xe0];
    void InitializeHitData(const BSTSmartPointer<VATSCommand,BSTSmartPointerIntrusiveRefCount>&);
};
class VATSCommand {
public:
    long uiRefCount;
    unsigned eAction, hTarget;
    BGSBodyPartDefs::LIMB_ENUM eLimb;
    char aimFields[16];
    HitData hitData;
    char commandState[0x22];
    unsigned char bShotFired : 1, bCriticalAttack : 1, bSyncedAnim : 1, bAttemptChain : 1, bAllowWarp : 1;
};
namespace BSRandom { unsigned UnsignedInt(unsigned); }
class ActionPoints { public: enum Action {}; };
extern bool ActionPoints_IsMeleeAttackAction(ActionPoints::Action);
extern bool ActionPoints_IsAttackAction(ActionPoints::Action);

template<class T, unsigned Capacity> struct WeightedChooser {
    T values[Capacity];
    unsigned weights[Capacity], total, count;
    WeightedChooser() : total(0), count(0) {}
    void Add(T value, unsigned weight) {
        if (count < Capacity) {
            total += weight;
            weights[count] = weight;
            values[count] = value;
            ++count;
        }
    }
    T Choose(T fallback) const {
        unsigned roll = BSRandom::UnsignedInt(total);
        for (unsigned i = 0; i < count; ++i) {
            if (roll < weights[i])
                return values[i];
            roll -= weights[i];
        }
        return fallback;
    }
};
template<class T, unsigned N> struct BSTSmallArray {
    unsigned capacity;
    union { T local[N]; T *heap; } buffer;
    BSTArrayBase count;
    T &operator[](unsigned i) { return (capacity & 0x80000000 ? buffer.local : buffer.heap)[i]; }
};
namespace VATSMenuPrivate {
struct ActionInfo {
    TESObjectREFR *spTarget;
    const BGSBodyPart *pPart;
    void *spAimObj;
    ActionPoints::Action eAction;
};
void SetVATSCommandValues(VATSCommand&, const ActionInfo&);
class VatsMenuObj {
    char menuState[0x250];
    BSTSmallArray<bool,26> BodyPartTargetableA;
    void InitializeVATSPlaybackCommand(VATSCommand&, const ActionInfo&) throw();
};
// src: PC_PDB_2019 0x140bde4a0
void VatsMenuObj::InitializeVATSPlaybackCommand(VATSCommand &arCommand, const ActionInfo &arAction) throw() {
    using namespace BGSBodyPartDefs;
    SetVATSCommandValues(arCommand, arAction);
    if (ActionPoints_IsMeleeAttackAction(arAction.eAction)) {
        Actor *target = arAction.spTarget->AsActor();
        BGSBodyPartData *parts = target ? target->GetBodyPartData() : 0;
        LIMB_ENUM limb = Torso;
        if (parts) {
            WeightedChooser<LIMB_ENUM,LimbCount> limbChooser;
            for (unsigned i = 0; i < LimbCount; ++i) {
                if (BodyPartTargetableA[i]) {
                    BGSBodyPart *part = parts->GetBodyPart(static_cast<LIMB_ENUM>(i));
                    if (part && part->pActorValue && part->pActorValue->eAVType == 5)
                        limbChooser.Add(static_cast<LIMB_ENUM>(i), part->ucToHitChance);
                }
            }
            limb = limbChooser.Choose(Torso);
        }
        arCommand.bAllowWarp = true;
        arCommand.eLimb = limb;
    }
    if (ActionPoints_IsAttackAction(arAction.eAction))
        arCommand.hitData.InitializeHitData(&arCommand);
}
}
}   // namespace ns_VATSMenuPrivate_VatsMenuObj_InitializeVATSPlaybackCommand

// @f4 0x140bdeaf0  game/interface/menus/VATSMenu.cpp:1959
namespace ns_VATSMenu_lambda_576cd9ce_operator_call {
struct NiRefObject {
    virtual void Unk00();
    virtual void DeleteThis();
    long m_uiRefCount;
};

struct Holder {
    NiRefObject** ptr;
};

extern "C" bool VATSMenu_lambda_576cd9ce_operator_call(Holder* self, void* arAction)
{
    NiRefObject** slot = self->ptr;
    NiRefObject* incoming = *reinterpret_cast<NiRefObject**>(reinterpret_cast<uint8_t*>(arAction) + 0x10);
    NiRefObject* old = *slot;
    if (old != incoming) {
        if (incoming != nullptr) {
            _InterlockedIncrement(&incoming->m_uiRefCount);
        }
        *slot = incoming;
        if (old != nullptr) {
            if (_InterlockedDecrement(&old->m_uiRefCount) == 0) {
                old->DeleteThis();
            }
        }
    }
    return *self->ptr == nullptr;
}
}   // namespace ns_VATSMenu_lambda_576cd9ce_operator_call

// @f4 0x140bdeb90  game/interface/menus/VATSMenu.cpp:2091
namespace ns_VATSMenu_lambda_4f0f5ded_operator_call {
namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    float Length() const;

    float w;
};

extern const __m128 DirectX_g_XMInfinity;   // four +infinity floats (no map name)

inline float Length3(const NiPoint3A& arV)
{
    __m128 V = _mm_load_ps(&arV.x);
    __m128 V1 = _mm_mul_ps(V, V);
    __m128 vTemp = _mm_shuffle_ps(V1, V1, _MM_SHUFFLE(1, 2, 1, 2));
    V1 = _mm_add_ss(V1, vTemp);
    vTemp = _mm_shuffle_ps(vTemp, vTemp, _MM_SHUFFLE(1, 1, 1, 1));
    V1 = _mm_add_ss(V1, vTemp);
    __m128 vLen = _mm_sqrt_ps(_mm_shuffle_ps(V1, V1, _MM_SHUFFLE(0, 0, 0, 0)));
    return _mm_cvtss_f32(_mm_and_ps(_mm_cmpneq_ps(_mm_load_ps((const float*)&DirectX_g_XMInfinity), vLen), vLen));
}

inline float NiPoint3A::Length() const { return Length3(*this); }


extern Actor* pPlayer_2;   // the player
extern SettingT<GameSettingCollection> sVATSMsgRemoveMeleeCommand;

namespace SendHUDMessage
{
void ShowHUDMessage(const char* apMessage, const char* apSound, bool abThrottle, bool abWarning);
}

// A VATS command (only the target location is modelled; name reasoned).
class VATSCommand
{
public:
    char cPad000[0xd0];
    NiPoint3 kTargetLocation;   // 0xd0
};

// An action group: a small array of commands (local storage of 21 pointers).
class VATSActionGroup
{
public:
    unsigned int GetSize() const { return uiSize; }
    VATSCommand* const& operator[](unsigned int auiIndex) const { return GetData()[auiIndex]; }
    VATSCommand* const* GetData() const { return (uiCapacityAndFlags & 0x80000000) ? kLocal : pHeap; }

    unsigned int uiCapacityAndFlags;   // 0x00 (bit 31: local storage)
    union
    {
        VATSCommand** pHeap;           // 0x08
        VATSCommand* kLocal[21];       // 0x08
    };
    unsigned int uiSize;               // 0xb0
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    int Find(const T& akItem) const
    {
        int iFound = -1;
        for (unsigned int i = 0; i < size && iFound == -1; ++i)
        {
            if (static_cast<const T*>(this->data)[i] == akItem)
                iFound = i;
        }
        return iFound;
    }
};

class VATSMenu
{
public:
    char cPad000[0x220];
    BSTArray<VATSCommand*> kSelectedCommands;   // 0x220
    char cPad238[0x1388];
    float fMeleeRange;            // 0x15c0
    char cPad15c4[0xb];
    bool bCheckMeleeRange;        // 0x15cf
};

// The closure of the VATSMenu.cpp lambda (captures the menu and a "removed any" flag by reference).
struct lambda_4f0f5dedbf81ee8a9b4d04d19f6a670a
{
    BSContainer::ForEachResult operator()(VATSActionGroup& arActionGroup, bool& arShouldRemove) const;

    VATSMenu* pThis;
    bool& rbRemovedAny;
};

// src: PC_PDB_2019 0x140bdeb90
BSContainer::ForEachResult lambda_4f0f5dedbf81ee8a9b4d04d19f6a670a::operator()(VATSActionGroup& arActionGroup, bool& arShouldRemove) const
{
    arShouldRemove = arActionGroup.GetSize() == 0 || pThis->kSelectedCommands.Find(arActionGroup[0]) == -1;
    if (!arShouldRemove && pThis->bCheckMeleeRange)
    {
        VATSCommand* pCommand = arActionGroup[0];
        const NiPoint3& kLocation = pPlayer_2->GetLocationOnActor();
        NiPoint3A kDelta;
        kDelta.x = kLocation.x - pCommand->kTargetLocation.x;
        kDelta.y = kLocation.y - pCommand->kTargetLocation.y;
        kDelta.z = kLocation.z - pCommand->kTargetLocation.z;
        if (kDelta.Length() > pThis->fMeleeRange)
        {
            SendHUDMessage::ShowHUDMessage(sVATSMsgRemoveMeleeCommand.uValue.str, 0, true, true);
            arShouldRemove = true;
        }
    }
    rbRemovedAny = rbRemovedAny || arShouldRemove;
    return BSContainer::kContinue;
}
}   // namespace ns_VATSMenu_lambda_4f0f5ded_operator_call

// @f4 0x140bded60  game/interface/menus/VATSMenu.cpp:2139
namespace ns_VATSMenu_lambda_1d21f37d_operator_call {
void BSTArray_ForEach_lambda_b157552f(char*, void*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t VATSMenu_lambda_1d21f37d_operator_call(char* self, char* arREFR)
{
    struct Local20 {
        char* f0;
        void* f8;
    };
    Local20 out1;
    uint8_t out2;
    char* value1 = *reinterpret_cast<char**>(self);
    out1.f0 = arREFR;
    out2 = 0x0;
    out1.f8 = &out2;
    BSTArray_ForEach_lambda_b157552f((value1 + 0x6A0), &out1);
    uint8_t value3 = out2;
    return value3;
}
}   // namespace ns_VATSMenu_lambda_1d21f37d_operator_call

// @f4 0x140bdedc0  game/interface/menus/VATSMenu.cpp:2149
namespace ns_VATSMenu_lambda_60c89b6a_operator_call {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;
struct NiRefObject;

struct Object
{
    int m0; // +0x0
    uint8_t pad4[0x18];
    unsigned char m1c; // +0x1c
};

struct Object2
{
    Object3* m0; // +0x0
    Object4* m8; // +0x8
    Object7* m10; // +0x10
};

struct Object3
{
    int m0; // +0x0
};

struct Object4
{
    Object5* m0; // +0x0
};

struct Object5
{
    uint8_t pad0[0x6a0];
    unsigned char m6a0; // +0x6a0
};

struct Object6
{
    uint8_t pad0[0x28];
    int m28; // +0x28
};

struct Object7
{
    uint8_t pad0[0x220];
    unsigned char m220; // +0x220
};

struct Object8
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

struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};


void* BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(void*, void*);
unsigned char VATSMenuPrivate_IsValidVATSTarget_TESObjectREFR(void*, int);
void* BSTArray_Add_NiPointer_TESObjectREFR_BSPointerHandleSmartPointer(void*, void*);
void* BSTArray_ForEach_lambda_b157552f(void*, void*, int);

int VATSMenu_lambda_60c89b6a_operator_call(Object2* apArg1, Object* apArg2)
{
    void* sptarget;
    unsigned char tmp2;
    StackObj20 tmp3;
    void* tmp4;
    Object8* value12;
    void* result;
    Object6* value6;
    int value2;
    Object4* __restrict value3;
    void* value4;
    void* result2;
    unsigned char result3;
    void* value11;
    void* value8;
    Object7* value9;
    void* result4;
    NiRefObject* sub;
    long result5;
    void* result6;
    sptarget = 0;
    result = BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(apArg2, &sptarget);
    value6 = (Object6*)sptarget;
    if (apArg2->m1c == 0 && apArg2->m0 != apArg1->m0->m0)
    {
        if (sptarget == 0)
        {
            return BSContainer::Continue;
        }
        value2 = apArg1->m0->m0;
        tmp2 = 0;
        tmp3.m8 = &tmp2;
        value3 = apArg1->m8;
        tmp3.m0 = sptarget;
        value4 = sptarget;
        result2 = BSTArray_ForEach_lambda_b157552f(&value3->m0->m6a0, &tmp3, value2);
        if (tmp2 == 0)
        {
            value12 = (Object8*)value4;
            goto L_ac;
        }
        value6 = (Object6*)value4;
    }
    result3 = VATSMenuPrivate_IsValidVATSTarget_TESObjectREFR(apArg2, 0);
    value11 = value6;
    if (result3 != 0)
    {
        value8 = value6;
        if (value6 != 0)
        {
            _InterlockedIncrement((long*)&value6->m28);
            value8 = sptarget;
        }
        value9 = apArg1->m10;
        tmp4 = value8;
        result4 = BSTArray_Add_NiPointer_TESObjectREFR_BSPointerHandleSmartPointer(&value9->m220, &tmp4);
        value11 = value8;
    }
    value12 = (Object8*)value11;
    L_ac: ;
    if (value12 != 0)
    {
        sub = (NiRefObject*)&value12->m20;
        result5 = _InterlockedExchangeAdd((long*)&sub->m_uiRefCount, -1);
        if (((result5 - 1) & 0x3ff) == 0)
        {
            result6 = sub->DeleteThis();
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_VATSMenu_lambda_60c89b6a_operator_call

// @f4 0x140bdeec0  game/interface/menus/VATSMenu.cpp:2141
namespace ns_VATSMenu_lambda_b157552f_operator_call {
struct Element
{
    uint64_t key;                       // 0x00
    char pad08[0x30];
};

struct Container
{
    uint32_t capacityAndFlags;          // 0x00
    uint32_t pad04;
    Element* heapData;        // 0x08 (inline storage when flag set)
    char pad10[0xb0 - 0x10];
    uint32_t count;                     // 0xb0
};

struct Finder
{
    uint64_t key;                       // 0x00
    bool* found;                        // 0x08

    int VATSMenu_lambda_b157552f_operator_call(Container* c);
};

int Finder::VATSMenu_lambda_b157552f_operator_call(Container* arActionGroup)
{
    uint32_t i = 0;
    while (!*found && i < arActionGroup->count)
    {
        Element* data = (arActionGroup->capacityAndFlags & 0x80000000) ? (Element*)&arActionGroup->heapData : arActionGroup->heapData;
        *found = data[i].key == key;
        ++i;
    }
    return !*found;
}
}   // namespace ns_VATSMenu_lambda_b157552f_operator_call

// @f4 0x140bdef50  game/interface/menus/VATSMenu.cpp:2209
namespace ns_VATSMenu_lambda_eef387d6_operator_call {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager*, int*) throw();
extern void MemoryManager_Deallocate(MemoryManager*, void*, bool) throw();


template <class T>
class NiPointer {
public:
    T* ptr;
    NiPointer(T* value) : ptr(value) {
        if (ptr)
            _InterlockedIncrement(&ptr->refCount);
    }
    ~NiPointer() {
        if (ptr && !_InterlockedDecrement(&ptr->refCount))
            ptr->DeleteThis();
    }
};


class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    long IncRef() { return _InterlockedIncrement(&refCount); }
    long DecRef() { return _InterlockedDecrement(&refCount); }
    long refCount;
};

class VatsEffectTarget;
extern void* operator_new(unsigned __int64) throw();
extern VatsEffectTarget* VatsEffectTarget_ctor(void*, NiAVObject*) throw();
extern void VatsEffectTarget_dtor(VatsEffectTarget*) throw();
extern void VatsEffectTarget_HighlightPart_TESScriptFunctions_Console(VatsEffectTarget*, unsigned) throw();
extern void VatsEffectTarget_AddTargetObject(VatsEffectTarget*, const NiPointer<NiAVObject>&) throw();

class VatsEffectTarget {
    long refCount;
public:
    long IncRef() {
        return _InterlockedIncrement(&refCount);
    }
    long DecRef() {
        return _InterlockedDecrement(&refCount);
    }
    ~VatsEffectTarget() { VatsEffectTarget_dtor(this); }
    static __forceinline VatsEffectTarget* Create() {
        void* mem = operator_new(0xa8);
        return mem ? VatsEffectTarget_ctor(mem, 0) : 0;
    }
    static void operator delete(void* object) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
    }
};

template <class T>
class BSTSmartPointer {
public:
    T* ptr;
    BSTSmartPointer() {}
    BSTSmartPointer(T* value) : ptr(value) {
        if (ptr)
            ptr->IncRef();
    }
    __forceinline BSTSmartPointer& operator=(const BSTSmartPointer& other) {
        T* newPtr = other.ptr;
        if (newPtr != ptr) {
            T* old = ptr;
            if (newPtr)
                newPtr->IncRef();
            ptr = newPtr;
            if (old && old->DecRef() == 0)
                delete old;
        }
        return *this;
    }
    ~BSTSmartPointer() {
        T* old = ptr;
        if (old && old->DecRef() == 0)
            delete old;
    }
};

class BGSBodyPart {
public:
    class Target {
    public:
        char pad[0x170];
        int kind;
    };
    char pad0[8];
    BSFixedString name;
    char pad1[0x40 - 0x10];
    char key[0x100 - 0x40];
    Target* pTarget;
    char pad2[0x115 - 0x108];
    unsigned char eLimb;
    char pad3[0x120 - 0x116];
    unsigned char ucPartNumber;
};

class PartInfo {
public:
    const BGSBodyPart* pPart;
    NiAVObject* spPartObj;
    BSTSmartPointer<VatsEffectTarget> spVatsEffectTarget;
    char rest[0x38 - 0x18];
};

template <unsigned N>
class BSTSmallArrayHeapAllocator {
public:
    unsigned capacityAndLocalFlag;
    union {
        void* heapStorage;
        unsigned char localStorage[N];
    };
    void* QBuffer() {
        return capacityAndLocalFlag & 0x80000000u ? localStorage : heapStorage;
    }
};

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
public:
    T& operator[](unsigned i) { return static_cast<T*>(this->QBuffer())[i]; }
};

class VATSMenu {
public:
    char pad0[0x250];
    BSTArray<unsigned char, BSTSmallArrayHeapAllocator<0x48> > limbs;
    char pad1[0x310 - 0x250 - sizeof(BSTArray<unsigned char, BSTSmallArrayHeapAllocator<0x48> >)];
    BSTArray<PartInfo, BSTSmallArrayHeapAllocator<896> > parts;
    char pad2[0x15cf - 0x310 - sizeof(BSTArray<PartInfo, BSTSmallArrayHeapAllocator<896> >)];
    bool bFlag;
};


class BGSObjectInstance {
public:
    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData> spInstance;
};
extern void BGSObjectInstance_ctor_TESForm(BGSObjectInstance*, TESForm*, TBO_InstanceData*) throw();

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance {
public:
    BGSObjectInstanceT() { BGSObjectInstance_ctor_TESForm(this, 0, 0); }
};

class BGSEquipIndex {
public:
    BGSEquipIndex() : index(0xffffffff) {}
    unsigned index;
};

class Actor : public TESObjectREFR {
public:
    BGSEquipIndex GetWeaponEquipIndex(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon) const throw();
};

extern unsigned BSFixedString_QLength(const BSFixedString*) throw();
extern bool TESObjectREFR_GetDismembered(TESObjectREFR*, int) throw();
extern NiAVObject* BSUtilities_GetObjectByName(NiAVObject*, const BSFixedString&, bool, bool) throw();
extern unsigned BSTArray_Add_BGSBodyPart(void*, const BGSBodyPart*, NiAVObject*) throw();
extern unsigned Find_BGSLocalizedString(void*, const void*, unsigned, unsigned char*) throw();

class lambda_eef387d645cbda73c6cac67e00eaf5b4 {
public:
    VATSMenu* pMenu;
    bool* pbFlag;
    Actor** ppActor;
    NiPointer<NiAVObject>* pspScene;
    bool operator()(const BGSBodyPart& arPart) const;
};

// src: PC_PDB_2019 0x140bdef50
bool lambda_eef387d645cbda73c6cac67e00eaf5b4::operator()(const BGSBodyPart& arPart) const {
    VATSMenu* menu = pMenu;
    if (menu->limbs[arPart.eLimb] && BSFixedString_QLength(&arPart.name)) {
        if ((arPart.pTarget && arPart.pTarget->kind == 5) || *pbFlag) {
            if (!TESObjectREFR_GetDismembered(*ppActor, arPart.eLimb)) {
                bool bOk = arPart.eLimb == 0x11
                    ? (*ppActor)->GetWeaponEquipIndex(BGSObjectInstanceT<TESObjectWEAP>()).index != 0xffffffff
                    : true;
                if (bOk) {
                    unsigned idx;
                    unsigned char uiOut;
                    if (!pMenu->bFlag && !*pbFlag)
                        idx = Find_BGSLocalizedString(&pMenu->parts, arPart.key, 0, &uiOut);
                    else
                        idx = pMenu->parts.size == 0 ? 0xffffffff : 0;
                    if (idx < 0xffffffff && pMenu->parts[idx].spVatsEffectTarget.ptr) {
                        VatsEffectTarget_HighlightPart_TESScriptFunctions_Console(pMenu->parts[idx].spVatsEffectTarget.ptr, arPart.ucPartNumber);
                    } else {
                        NiAVObject* pScene = pspScene->ptr;
                        NiAVObject* pObj = BSUtilities_GetObjectByName(pScene, arPart.name, true, true);
                        if (pObj) {
                            unsigned i = BSTArray_Add_BGSBodyPart(&pMenu->parts, &arPart, pObj);
                            BSTSmartPointer<VatsEffectTarget> spTarget(VatsEffectTarget::Create());
                            VatsEffectTarget_HighlightPart_TESScriptFunctions_Console(spTarget.ptr, pMenu->parts[i].pPart->ucPartNumber);
                            VatsEffectTarget_AddTargetObject(spTarget.ptr, *pspScene);
                            pMenu->parts[i].spVatsEffectTarget = spTarget;
                        }
                    }
                }
            }
        }
    }
    return true;
}
}   // namespace ns_VATSMenu_lambda_eef387d6_operator_call

// @f4 0x140bdf2d0  game/interface/menus/VATSMenu.cpp:2314
namespace ns_VATSMenu_lambda_d8db24ab_operator_call {
struct Target {
    void VatsEffectTarget_CreateOcclusionQueries();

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
    void* unk88;
    void* unk90;
};

struct Request {
    void VATSMenuPrivate_PartInfo_IssueRaycast();

    uint64_t unk00;
    uint64_t unk08;
    Target* target;
};

struct Manager {
    void TaskQueueInterface_QueueVATSOcclusionQuery(Target** target);
};

extern Manager* TaskQueueInterface_pInstance;

struct Handler {
    uint32_t VATSMenu_lambda_d8db24ab_operator_call(Request* request);
};

// Handles a request: a target with nothing attached at 0x88 and 0x90 is first prepared and handed to the manager;
// the request is then finished. Always returns 1.
uint32_t Handler::VATSMenu_lambda_d8db24ab_operator_call(Request* arpart)
{
    Target* target = arpart->target;
    if (!target->unk88 && !target->unk90) {
        target->VatsEffectTarget_CreateOcclusionQueries();
        TaskQueueInterface_pInstance->TaskQueueInterface_QueueVATSOcclusionQuery(&arpart->target);
    }
    arpart->VATSMenuPrivate_PartInfo_IssueRaycast();
    return BSContainer::Continue;
}
}   // namespace ns_VATSMenu_lambda_d8db24ab_operator_call

// @f4 0x140bdf330  game/interface/menus/VATSMenu.cpp:2314
namespace ns_VATSMenu_lambda_d8db24ab_helper_func_cdecl {
void VatsEffectTarget_CreateOcclusionQueries(char*);
void TaskQueueInterface_QueueVATSOcclusionQuery(char*, char*);
void VATSMenuPrivate_PartInfo_IssueRaycast(char*);
extern char* TaskQueueInterface_pInstance;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t VATSMenu_lambda_d8db24ab_helper_func_cdecl(char* arpart)
{
    char* value1 = *reinterpret_cast<char**>((arpart + 0x10));
    char* value2 = *reinterpret_cast<char**>((value1 + 0x88));
    if (value2 == 0) {
        char* value3 = *reinterpret_cast<char**>((value1 + 0x90));
        if (value3 == 0) {
            VatsEffectTarget_CreateOcclusionQueries(value1);
            char* value5 = TaskQueueInterface_pInstance;
            TaskQueueInterface_QueueVATSOcclusionQuery(value5, (arpart + 0x10));
        }
    }
    VATSMenuPrivate_PartInfo_IssueRaycast(arpart);
    return BSContainer::Continue;
}
}   // namespace ns_VATSMenu_lambda_d8db24ab_helper_func_cdecl

// @f4 0x140bdf3c0  game/interface/menus/VATSMenu.cpp:2461
namespace ns_VATSMenu_lambda_dee02a39_operator_call {
class ActorValueInfo;

template <class T, class Allocator>
class BSTArray {
public:
    void* pScrapHeap;
    T* pData;
    uint32_t uiCapacity;
    uint32_t uiSize;

    T& operator[](uint32_t auiIndex) { return pData[auiIndex]; }
};

struct ResistanceValue {
    float fValue;
    bool bFlag;
};

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetValue(ActorValueInfo* apInfo);
};

class Actor {
public:
    uint64_t uiUnknown00;   // meaning unknown
    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
    uint64_t uiUnknown30;   // meaning unknown
    uint64_t uiUnknown38;   // meaning unknown
    uint64_t uiUnknown40;   // meaning unknown
    uint64_t uiUnknown48;   // meaning unknown
    uint64_t uiUnknown50;   // meaning unknown
    ActorValueOwner kValueOwner;
    uint8_t GetPerkRank(const BGSPerk* apPerk);
};

struct PerkHolder {   // name guessed: only the perk pointer at +0x20 is used
    uint64_t uiUnknown00;   // meaning unknown
    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    BGSPerk* pPerk;
};

struct ResistanceInfo {
    ActorValueInfo* pActorValue;
    PerkHolder* pPerkHolder;
    uint32_t uiIndex;
};

template <class T, class Allocator>
unsigned int AddUnique(BSTArray<T, Allocator>& akArray, const T& akValue);

struct lambda_dee02a397cf3aad6ed936790e55f2f43 {
    BSTArray<unsigned int, BSScrapArrayAllocator>& rkIndices;
    BSTArray<ResistanceValue, BSScrapArrayAllocator>& rkValues;
    Actor*& rpActor;

    void operator()(ResistanceInfo& arResistanceMap) const;
};

// src: PC_PDB_2019 0x140bdf3c0
void lambda_dee02a397cf3aad6ed936790e55f2f43::operator()(ResistanceInfo& arResistanceMap) const
{
    if (arResistanceMap.pActorValue) {
        AddUnique(rkIndices, arResistanceMap.uiIndex);
        rkValues[arResistanceMap.uiIndex].fValue += rpActor->kValueOwner.GetValue(arResistanceMap.pActorValue);
        if (arResistanceMap.pPerkHolder && arResistanceMap.pPerkHolder->pPerk) {
            rkValues[arResistanceMap.uiIndex].bFlag = rpActor->GetPerkRank(arResistanceMap.pPerkHolder->pPerk) != 0;
        }
    }
}
}   // namespace ns_VATSMenu_lambda_dee02a39_operator_call

// @f4 0x140bdf490  game/interface/menus/VATSMenu.cpp:2661
namespace ns_VATSMenu_lambda_3b9b62ad_operator_call {
struct Object;
struct Object3;

extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" unsigned char MemoryManager_Instance_cbuffer[];
extern "C" void* BSTSingletonSDMBase_pinstanceS_VATS;

extern "C" void MemoryManager_UpdateInitState(void*, void*);
extern "C" void* MemoryManager_Allocate(void*, int, int, int);
extern "C" Object* VATSCommand_ctor(void*);
extern "C" void VATSMenuPrivate_SetVATSCommandValues(Object*, void*);
extern "C" bool ActionPoints_IsAttackAction(int);
extern "C" void HitData_InitializeHitData_BSTSmartPointer(Object3*, void*);
extern "C" void BSTSmartPointerIntrusiveRefCount_VATSCommand_Release(void*);
extern "C" void VATS_QueueAction(void*, Object*);

struct Object3
{
    uint8_t pad0[0xc4];
    int flags;
};

struct Object
{
    long refCount;
    uint8_t pad4[0x1c];
    Object3 hitData;
};

struct ActionInfo
{
    uint8_t pad0[0x18];
    int action;
};

int VATSMenu_lambda_3b9b62ad_operator_call(void* apThis, ActionInfo* arAction)
{
    void* allocation;
    Object* command;

    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    allocation = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x130, 0, 0);
    if (allocation != 0)
    {
        command = VATSCommand_ctor(allocation);
        if (command != 0)
        {
            _InterlockedIncrement(&command->refCount);
        }
    }
    else
    {
        command = 0;
    }

    VATSMenuPrivate_SetVATSCommandValues(command, arAction);

    if (ActionPoints_IsAttackAction(arAction->action))
    {
        Object3* hitData = &command->hitData;
        apThis = command;
        hitData->flags |= 0x3000;
        if (command != 0)
        {
            _InterlockedIncrement(&command->refCount);
        }
        HitData_InitializeHitData_BSTSmartPointer(hitData, &apThis);
        BSTSmartPointerIntrusiveRefCount_VATSCommand_Release(apThis);
    }

    VATS_QueueAction(BSTSingletonSDMBase_pinstanceS_VATS, command);
    BSTSmartPointerIntrusiveRefCount_VATSCommand_Release(command);
    return BSContainer::Continue;
}
}   // namespace ns_VATSMenu_lambda_3b9b62ad_operator_call

// @f4 0x140bdf570  game/interface/menus/VATSMenu.cpp:2744
namespace ns_VATSMenu_lambda_2136b742_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_VATS;
void VATS_RemoveLastCommand(void*);

int VATSMenu_lambda_2136b742_operator_call()
{
    VATS_RemoveLastCommand(BSTSingletonSDMBase_pinstanceS_VATS);
    return BSContainer::Continue;
}
}   // namespace ns_VATSMenu_lambda_2136b742_operator_call

// @f4 0x140bdf590  game/interface/menus/VATSMenu.cpp:2744
namespace ns_VATSMenu_lambda_2136b742_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_VATS;
void VATS_RemoveLastCommand(void*);

int VATSMenu_lambda_2136b742_helper_func_cdecl()
{
    VATS_RemoveLastCommand(BSTSingletonSDMBase_pinstanceS_VATS);
    return BSContainer::Continue;
}
}   // namespace ns_VATSMenu_lambda_2136b742_helper_func_cdecl

// @f4 0x140bdf5f0  game/interface/menus/VATSMenu.cpp:3673
namespace ns_VATSMenu_lambda_ad3e34fb_operator_call {
// The handle lookup.  src: traced callee
extern "C" bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const void* ahActor, void* apOut);

// The actor teardown.  src: traced callee
extern "C" void ActorSounds_StopAllLoopingFireSounds(void* p);

// The handle-refcount base's v-table; slot 1 releases it.  src: reasoned name
struct BaseVTable {
    void* m_pad000;
    void (*m_pMethod1)(void* self);   // +0x08
};

// The intrusive handle-refcount base.  src: reasoned name
struct Base {
    BaseVTable* m_pVTable;      // +0x00
    volatile long m_refCount;   // +0x08
};


// The closure.  src: PC_PDB_2019 0x140bdf5f0 (lambda_ad3e34fb)
struct Lambda {
    bool operator()(const void* ahActor) const;
};

// Looks the actor up, stops its looping fire sounds and releases it.
bool Lambda::operator()(const void* ahActor) const
{
    Actor* spactor = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(ahActor, &spactor);

    Actor* p = spactor;
    if (p)
    {
        ActorSounds_StopAllLoopingFireSounds(p);

        Base* b = (Base*)((char*)p + 0x20);
        if ((_InterlockedDecrement(&b->m_refCount) & 0x3ff) == 0)
            b->m_pVTable->m_pMethod1(b);
    }

    return true;
}
}   // namespace ns_VATSMenu_lambda_ad3e34fb_operator_call

// @f4 0x140bdf650  game/interface/menus/VATSMenu.cpp:3678
namespace ns_VATSMenu_lambda_ad3e34fb_helper_func_cdecl {
// The object lookup.  src: traced callee
extern "C" void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(void* a1, void* out);

// The object teardown.  src: traced callee
extern "C" void ActorSounds_StopAllLoopingFireSounds(void* p);

// The refcounted base's virtual table; slot 1 releases it.  src: reasoned name
struct BaseVTable {
    void* m_pad000;
    void (*m_pMethod1)(void* self);   // +0x08
};

// The refcounted base.  src: reasoned name
struct Base {
    BaseVTable* m_pVTable;      // +0x00
    volatile long m_refCount;   // +0x08
};

// The looked-up object.  src: reasoned name
struct Local {
    uint8_t m_pad000[0x20];
    Base m_base;   // +0x20
};

// Looks the object up and releases it.  src: reasoned name
bool VATSMenu_lambda_ad3e34fb_helper_func_cdecl(void* ahActor)
{
    Local* local = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(ahActor, &local);

    if (local)
    {
        Local* p = local;
        ActorSounds_StopAllLoopingFireSounds(p);

        Base* b = &p->m_base;
        if ((_InterlockedDecrement(&b->m_refCount) & 0x3ff) == 0)
            b->m_pVTable->m_pMethod1(b);
    }

    return true;
}
}   // namespace ns_VATSMenu_lambda_ad3e34fb_helper_func_cdecl

// @f4 0x140bdf6d0  game/interface/menus/VATSMenu.cpp:3939
uint64_t VATSMenuPrivate_IsValidVATSTarget_Actor(uint64_t, uint8_t);

bool VATSMenu_lambda_7290c9d2_operator_call(uint64_t self, uint64_t ahTarget)
{
    const uint64_t callResult1 = VATSMenuPrivate_IsValidVATSTarget_Actor(ahTarget, 1);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self);
    *reinterpret_cast<uint8_t*>(value2) = static_cast<uint8_t>(callResult1);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(self);
    const uint8_t value5 = *reinterpret_cast<const uint8_t*>(value4);
    return value5 == static_cast<uint8_t>(0);
}

// @f4 0x140bdf720  game/interface/menus/VATSMenu.cpp:3942
namespace ns_VATSMenu_lambda_0e8115cd_operator_call {
struct Object;
struct Arg1;
class Projectile;
struct Local8;
struct Type4_0;

struct Object
{
	Type4_0* p0;
};

struct Arg1
{
	Projectile* p0;
};

class Projectile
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
	virtual void IsMissileProjectile();
	virtual unsigned char IsGrenadeProjectile();
};

struct Local8
{
	char pad00[0x8];
};

struct Type4_0
{
	unsigned char u0;
};

unsigned __int64 TESObjectREFR_GetHandle(Projectile*, void*);
unsigned char VATSMenuPrivate_IsValidVATSTarget_TESObjectREFR(unsigned __int64, unsigned char);

unsigned int VATSMenu_lambda_0e8115cd_operator_call(Object* apThis, Arg1* aspProjectile)
{
	Local8 kLocal8;
	Projectile* v0 = aspProjectile->p0;
	if (v0)
	{
	unsigned char r0 = v0->IsGrenadeProjectile();
	unsigned __int64 v1;
	v1 = r0;
	if ((unsigned char)r0)
	{
	unsigned __int64 handle = TESObjectREFR_GetHandle(aspProjectile->p0, &kLocal8);
	unsigned char tESObjectREFR = VATSMenuPrivate_IsValidVATSTarget_TESObjectREFR(handle, 1);
	apThis->p0->u0 = (unsigned char)tESObjectREFR;
	v1 = tESObjectREFR;
	}
	}
	return !apThis->p0->u0;
}
}   // namespace ns_VATSMenu_lambda_0e8115cd_operator_call

// @f4 0x140bdf790  bsmain/BSQueuedResourceCollection.h:216
namespace ns_VATSMenu_lambda_41a50337_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool VATSMenu_lambda_41a50337_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_VATSMenu_lambda_41a50337_operator_call

// @f4 0x140bdf810  bsmain/BSQueuedResourceCollection.h:216
namespace ns_VATSMenu_lambda_c50dd134_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool VATSMenu_lambda_c50dd134_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_VATSMenu_lambda_c50dd134_operator_call

// @f4 0x140bdf890  bsmain/BSQueuedResourceCollection.h:216
namespace ns_VATSMenu_lambda_50c0b145_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool VATSMenu_lambda_50c0b145_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_VATSMenu_lambda_50c0b145_operator_call

// @f4 0x140bdf910  bsmain/BSQueuedResourceCollection.h:216
namespace ns_VATSMenu_lambda_65cb9c7d_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_Streamer_RescheduleEntry_NiTexture(void* apList, void* apObject, unsigned int auiValue);

bool VATSMenu_lambda_65cb9c7d_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiTexture(BSTSingletonSDMBase_pinstanceS_BSTextureDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_VATSMenu_lambda_65cb9c7d_operator_call

// @f4 0x140bdf990  bsmain/BSQueuedResourceCollection.h:216
namespace ns_VATSMenu_lambda_c0246b9e_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
void BSResource_Streamer_RescheduleEntry_BSShaderData(void* apList, void* apObject, unsigned int auiValue);

bool VATSMenu_lambda_c0246b9e_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSShaderData(BSTSingletonSDMBase_pinstanceS_BSMaterialDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_VATSMenu_lambda_c0246b9e_operator_call

// @f4 0x140bdfa20  bsmain/BSQueuedResourceCollection.h:251
namespace ns_VATSMenu_lambda_b94130d2_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool VATSMenu_lambda_b94130d2_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_VATSMenu_lambda_b94130d2_operator_call

// @f4 0x140bdfa70  bsmain/BSQueuedResourceCollection.h:251
namespace ns_VATSMenu_lambda_b94130d2_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool VATSMenu_lambda_b94130d2_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_VATSMenu_lambda_b94130d2_helper_func_cdecl

// @f4 0x140bdfaf0  bsmain/BSQueuedResourceCollection.h:251
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool VATSMenu_lambda_2dd6820a_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}

// @f4 0x140bdfb10  bsmain/BSQueuedResourceCollection.h:251
namespace ns_VATSMenu_lambda_2dd6820a_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool VATSMenu_lambda_2dd6820a_helper_func_cdecl(EventSink* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_VATSMenu_lambda_2dd6820a_helper_func_cdecl

// @f4 0x140bdfb40  bsmain/BSQueuedResourceCollection.h:251
namespace ns_VATSMenu_lambda_838c55f0_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool VATSMenu_lambda_838c55f0_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_VATSMenu_lambda_838c55f0_operator_call

// @f4 0x140bdfb90  bsmain/BSQueuedResourceCollection.h:251
namespace ns_VATSMenu_lambda_838c55f0_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool VATSMenu_lambda_838c55f0_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_VATSMenu_lambda_838c55f0_helper_func_cdecl

// @f4 0x140bdfbf0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_VATSMenu_lambda_c54b6e5a_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool VATSMenu_lambda_c54b6e5a_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
    return true;
}
}   // namespace ns_VATSMenu_lambda_c54b6e5a_operator_call

// @f4 0x140bdfc10  bsmain/BSQueuedResourceCollection.h:251
namespace ns_VATSMenu_lambda_c54b6e5a_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool VATSMenu_lambda_c54b6e5a_helper_func_cdecl(EventSink* aHandle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
    return true;
}
}   // namespace ns_VATSMenu_lambda_c54b6e5a_helper_func_cdecl

// @f4 0x140bdfc40  bsmain/BSQueuedResourceCollection.h:251
namespace ns_VATSMenu_lambda_64454992_operator_call {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
extern void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* database, void** handle);

bool VATSMenu_lambda_64454992_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, aHandle);
    return true;
}
}   // namespace ns_VATSMenu_lambda_64454992_operator_call

// @f4 0x140bdfc60  bsmain/BSQueuedResourceCollection.h:251
namespace ns_VATSMenu_lambda_64454992_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool VATSMenu_lambda_64454992_helper_func_cdecl(EventSink* aHandle)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, aHandle);
    return true;
}
}   // namespace ns_VATSMenu_lambda_64454992_helper_func_cdecl

// @f4 0x140bdfd10  game/ai/AIProcess.h:1441
namespace ns_VATSMenu_lambda_d83ce2a1_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int VATSMenu_lambda_d83ce2a1_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_VATSMenu_lambda_d83ce2a1_operator_call

// @f4 0x140bdfd50  game/ai/AIProcess.h:1453
namespace ns_VATSMenu_lambda_aa0a6ebd_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int VATSMenu_lambda_aa0a6ebd_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_VATSMenu_lambda_aa0a6ebd_operator_call

// @f4 0x140bdfd80  game/ai/combat/Projectile.h:361
uint8_t Projectile_Manager_IsProjectileCellAttached(char*);
uint32_t VATSMenu_lambda_e70009a0_operator_call(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t VATSMenu_lambda_2022b34b_operator_call(char* self, char* aspProjectile)
{
    uint8_t result1 = Projectile_Manager_IsProjectileCellAttached(aspProjectile);
    if (result1 != 0) {
        char* value2 = *reinterpret_cast<char**>(self);
        return VATSMenu_lambda_e70009a0_operator_call(value2, aspProjectile);
    }
    return 1;
}

// @f4 0x140bdfde0  game/ai/combat/Projectile.h:361
namespace ns_VATSMenu_lambda_95bba1a9_operator_call {
struct Object;
struct Arg1;
class Projectile;
struct Type3_0;
struct Local18;
struct Type5_0;

struct Object
{
	Type3_0* p0;
};

struct Arg1
{
	Projectile* p0;
};

class Projectile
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
	virtual void IsMissileProjectile();
	virtual unsigned char IsGrenadeProjectile();
};

struct Type3_0
{
	Type5_0* p0;
};

struct Local18
{
	char pad00[0x8];
};

struct Type5_0
{
	unsigned char u0;
};

unsigned char Projectile_Manager_IsProjectileCellAttached(Arg1*);
unsigned __int64 TESObjectREFR_GetHandle(Projectile*, void*);
unsigned char VATSMenuPrivate_IsValidVATSTarget_TESObjectREFR(unsigned __int64, unsigned char);

unsigned int VATSMenu_lambda_95bba1a9_operator_call(Object* apThis, Arg1* aspProjectile)
{
	Local18 kLocal18;
	unsigned char projectileCellAttached = Projectile_Manager_IsProjectileCellAttached(aspProjectile);
	if ((unsigned char)projectileCellAttached)
	{
	Type3_0* v0 = apThis->p0;
	Projectile* v1 = aspProjectile->p0;
	unsigned __int64 v3;
	v3 = projectileCellAttached;
	if (v1)
	{
	unsigned char r1 = v1->IsGrenadeProjectile();
	unsigned __int64 v2;
	v2 = r1;
	if ((unsigned char)r1)
	{
	unsigned __int64 handle = TESObjectREFR_GetHandle(aspProjectile->p0, &kLocal18);
	unsigned char tESObjectREFR = VATSMenuPrivate_IsValidVATSTarget_TESObjectREFR(handle, 1);
	v0->p0->u0 = (unsigned char)tESObjectREFR;
	v2 = tESObjectREFR;
	}
	v3 = v2;
	}
	return !v0->p0->u0;
	}
	return BSContainer::Continue;
}
}   // namespace ns_VATSMenu_lambda_95bba1a9_operator_call

// @f4 0x140bdfe80  game/ai/AIProcess.h:1441
namespace ns_VATSMenu_lambda_05d49c43_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int VATSMenu_lambda_05d49c43_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_VATSMenu_lambda_05d49c43_operator_call

// @f4 0x140bdff30  game/ai/camera/VATSCamera.h:93
namespace ns_VATSCamera_Camera_ActivateState_ActorLookCameraState {
struct Camera;
class BaseState;

struct Camera
{
	char pad00[0x80];
	BaseState* pCurrentState;
    void ActivateState(unsigned __int64 auiArg1, float afArg2);
};

class BaseState
{

public:
	virtual void V0();
	virtual void PreUpdate();
	virtual void PostUpdate();
	virtual void Deactivate();
};

unsigned __int64 VATSCamera_Camera_GetState_VATSCamera_ActorLookCameraState(Camera*);
void VATSCamera_ActorLookCameraState_Activate(unsigned __int64, unsigned __int64);
void VATSCamera_BaseCamera_SetCurrentState(Camera*, unsigned __int64, float);

void Camera::ActivateState(unsigned __int64 arData, float afTransitionSec)
{
	BaseState* p802 = pCurrentState;
	if (p802)
	{
	p802->Deactivate();
	}
	unsigned __int64 actorLookCameraState = VATSCamera_Camera_GetState_VATSCamera_ActorLookCameraState(this);
	unsigned __int64 v1 = actorLookCameraState;
	VATSCamera_ActorLookCameraState_Activate(v1, arData);
	VATSCamera_BaseCamera_SetCurrentState(this, v1, afTransitionSec);
}
}   // namespace ns_VATSCamera_Camera_ActivateState_ActorLookCameraState

// @f4 0x140bdffa0  game/ai/camera/VATSCamera.h:93
namespace ns_VATSCamera_Camera_ActivateState_LookAtCameraState {
struct Camera;
class BaseState;

struct Camera
{
	char pad00[0x80];
	BaseState* pCurrentState;
    void ActivateState(unsigned __int64 auiArg1, float afArg2);
};

class BaseState
{

public:
	virtual void V0();
	virtual void PreUpdate();
	virtual void PostUpdate();
	virtual void Deactivate();
};

unsigned __int64 VATSCamera_Camera_GetState_VATSCamera_LookAtCameraState(Camera*);
void VATSCamera_LookAtCameraState_Activate(unsigned __int64, unsigned __int64);
void VATSCamera_BaseCamera_SetCurrentState(Camera*, unsigned __int64, float);

void Camera::ActivateState(unsigned __int64 arData, float afTransitionSec)
{
	BaseState* p802 = pCurrentState;
	if (p802)
	{
	p802->Deactivate();
	}
	unsigned __int64 lookAtCameraState = VATSCamera_Camera_GetState_VATSCamera_LookAtCameraState(this);
	unsigned __int64 v1 = lookAtCameraState;
	VATSCamera_LookAtCameraState_Activate(v1, arData);
	VATSCamera_BaseCamera_SetCurrentState(this, v1, afTransitionSec);
}
}   // namespace ns_VATSCamera_Camera_ActivateState_LookAtCameraState

// @f4 0x140be0010  bscore/BSTArray.inl:641
namespace ns_BSTArray_Add_PartInfo_896 {
struct NiRefObject {
    virtual void s0();
    virtual void s1();
};

extern unsigned char BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_896_vftable[];
int BSTArrayBase_AddUninitialized(__int64, __int64, int, int);

unsigned int BSTArray_Add_PartInfo_896(__int64 self, __int64 aP0, __int64 aP1)
{
    struct { __int64 q[2]; } lframe;
    unsigned int v1006;
    __int64 v1007;
    __int64 v1008;
    __int64 v1009;
    unsigned int v1010;
    __int64 v1011;
    unsigned int v1012;
    unsigned int addUninitialized;
    __int64 v1026;
    __int64 v1028;
    void* v1029;
    __int64 v1030;
    __int64 v1031;
    unsigned char* v1032;
    __int64 v1033;
    __int64 v1048;
    __int64 t7;
    int t9;
    int t10;
    __int64 t14;
    int t16;
    __int64 t18;
    int t20;
    v1006 = (unsigned int)(*(int*)((char*)((__int64)(self))));
    v1007 = (__int64)((__int64)BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_896_vftable);
    v1008 = (__int64)((__int64)(self));
    *(__int64*)((char*)((__int64)&lframe) + 8) = (__int64)((__int64)(self));
    v1009 = (__int64)((__int64)&lframe);
    v1010 = (unsigned int)(v1006 & (unsigned int)2147483647);
    v1011 = (__int64)((__int64)(self) + (__int64)904);
    v1012 = (unsigned int)((int)56);
    *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1007);
    addUninitialized = (int)BSTArrayBase_AddUninitialized((__int64)(v1011), (__int64)(v1009), (int)((int)(v1010)), (int)((int)(v1012)));
    v1026 = (__int64)((__int64)(-1));
    if (addUninitialized != (unsigned int)(-1)) {
        v1028 = (__int64)(*(__int64*)((char*)(aP1)));
        if (v1028 != (__int64)0) {
            t7 = (__int64)((__int64)&*(int*)((char*)(v1028) + 8));
            t9 = (int)_InterlockedIncrement((long*)(t7));
        }
        t10 = (int)((int)*(int*)((char*)(v1008)) & (int)((-2147483647 - 1)));
        if (t10 != (int)0) {
            v1029 = (void*)(v1008 + (__int64)8);
        } else {
            v1029 = (void*)(*(__int64*)((char*)(v1008) + 8));
        }
        v1030 = (__int64)(addUninitialized);
        v1031 = (__int64)(v1030 * (__int64)56);
        v1032 = (unsigned char*)(v1031 + (__int64)v1029);
        if (v1032 != 0) {
            v1033 = (unsigned int)((unsigned int)0);
            *(__int64*)((char*)(v1032)) = (__int64)(v1033);
            (&*(__int64*)((char*)(v1032) + 8))[0] = (__int64)(v1028);
            if (v1028 != (__int64)0) {
                t14 = (__int64)((__int64)&*(int*)((char*)(v1028) + 8));
                t16 = (int)_InterlockedIncrement((long*)(t14));
            }
            *(__int64*)((char*)(v1032) + 8) = (__int64)(v1028);
            *(__int64*)((char*)(v1032) + 16) = (__int64)(v1033);
            *(__int64*)((char*)(v1032) + 32) = (__int64)(v1026);
            *(int*)((char*)(v1032) + 40) = (int)((int)(-1082130432));
            *(int*)((char*)(v1032) + 44) = (int)((int)(-1082130432));
            *(int*)((char*)(v1032) + 48) = (int)((unsigned int)(v1033));
            *(unsigned short*)((char*)(v1032) + 52) = (unsigned short)((unsigned short)(v1033));
            *(__int64*)((char*)(v1032) + 24) = (__int64)(v1026);
        }
        if (v1028 != (__int64)0) {
            t18 = (__int64)((__int64)&*(int*)((char*)(v1028) + 8));
            t20 = (int)_InterlockedDecrement((long*)(t18));
            if (t20 == (int)0) {
                ((NiRefObject*)(v1028))->s1();
            }
        }
    }
    v1048 = (__int64)(*(__int64*)((char*)(aP1)));
    if (v1048 != (__int64)0) {
        if (_InterlockedDecrement((long*)(v1048 + 8)) == 0) {
            ((NiRefObject*)(v1048))->s1();
        }
    }
    return addUninitialized;
}
}   // namespace ns_BSTArray_Add_PartInfo_896

// @f4 0x140be0110  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_BSGFxFunctionBase_VatsMenuObj {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_Add_BSGFxFunctionBase_VatsMenuObj(PointerArray* array, void* aP0)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(aP0);
    return index;
}
}   // namespace ns_BSTArray_Add_BSGFxFunctionBase_VatsMenuObj

// @f4 0x140be0170  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_FXPartInfo {
namespace VATSMenuPrivate {
namespace VatsMenuObj {
class FXPartInfo;
}
}

template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity : 31;
    uint32_t local : 1;
    union {
        void* heap;
        uint8_t localStorage[N];
    };

    void* GetData() {
        return local ? static_cast<void*>(localStorage) : heap;
    }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    template <class U>
    uint32_t Add(U aP0);
};

// src: PC_PDB_2019 0x140be0170
template <class T, class Allocator>
template <class U>
uint32_t BSTArray<T, Allocator>::Add(U aP0) {
    BSTArrayAllocatorFunctor<Allocator> functor(this);
    uint32_t index = AddUninitialized(functor, this->capacity, sizeof(T));
    if (index != 0xFFFFFFFFu) {
        T* slot = reinterpret_cast<T*>(this->GetData()) + index;
        new (slot) T(aP0);
    }
    return index;
}

template uint32_t BSTArray<std::unique_ptr<VATSMenuPrivate::VatsMenuObj::FXPartInfo>, BSTSmallArrayHeapAllocator<128>>::Add<VATSMenuPrivate::VatsMenuObj::FXPartInfo*>(VATSMenuPrivate::VatsMenuObj::FXPartInfo* aP0);
}   // namespace ns_BSTArray_Add_FXPartInfo

// @f4 0x140be0200  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_VATSMenuPrivate_VatsMenuObj {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_Add_VATSMenuPrivate_VatsMenuObj(PointerArray* array, void* aP0)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(aP0);
    return index;
}
}   // namespace ns_BSTArray_Add_VATSMenuPrivate_VatsMenuObj

// @f4 0x140be0260  bscore/BSTArray.inl:641
namespace ns_BSTArray_Add_BGSBodyPart {
// The block of a BSTArray that keeps up to N bytes of elements inside the object.  src: RTTI (class key)
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    void* GetData() { return local ? static_cast<void*>(localData) : heapData; }

    uint32_t capacity : 31;
    uint32_t local : 1;
    union {
        void* heapData;
        char localData[N];
    };
};

// The engine's dynamic array.  src: PC_PDB_2019
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    template <class A1, class A2>
    uint32_t Add(A1 first, A2 second);

private:
    // src: PC_PDB_2019
    template <class A1, class A2>
    void ConstructItems(uint32_t index, uint32_t count, A1 first, A2 second);
};

class BGSBodyPart;

namespace VATSMenuPrivate {
// src: PC_PDB_2019
class PartInfo {
public:
    // Built only through ConstructItems; this function uses only its size.

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
};
}

// src: PC_PDB_2019 0x140be0260
template <>
template <>
uint32_t BSTArray<VATSMenuPrivate::PartInfo, BSTSmallArrayHeapAllocator<896 >>::Add<const BGSBodyPart*, NiAVObject*>(const BGSBodyPart* first, NiAVObject* second)
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<896 >> functor(this);
    uint32_t index = AddUninitialized(functor, capacity, sizeof(VATSMenuPrivate::PartInfo));
    if (index != 0xFFFFFFFF) {
        ConstructItems<const BGSBodyPart*, NiAVObject*>(index, 1, first, second);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BGSBodyPart

// @f4 0x140be02f0  bscore/BSTArray.inl:641
namespace ns_BSTArray_Add_PotentialVATSTarget {
struct Handle
{
    volatile uint32_t value;
};

struct PotentialVATSTarget
{
    uint32_t handle;
    uint8_t pad4[0x4];
    uint64_t unk8;
    void* ptr10;
    float value18;
    uint8_t flag1c;
};

struct StackObj20
{
    void* vtable;
    void* allocator;
};

extern unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
uint32_t BSTArrayBase_AddUninitialized(void*, void*, uint32_t, uint32_t);

uint32_t BSTArray_Add_PotentialVATSTarget(BSTArrayHeapAllocator* array, const Handle& aP0, float aP1)
{
    StackObj20 functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.allocator = array;
    uint32_t result = BSTArrayBase_AddUninitialized((uint8_t*)array + 0x10, &functor, array->capacity, 0x20);
    if (result != 0xFFFFFFFF)
    {
        uint64_t index = result;
        uint64_t offset = index << 5;
        uint8_t* slot = (uint8_t*)array->data + offset;
        uint32_t handleValue = aP0.value;
        if (slot != 0)
        {
            PotentialVATSTarget* target = (PotentialVATSTarget*)slot;
            target->handle = handleValue;
            (&target->unk8)[0] = 0xFFFFFFFFFFFFFFFFULL;
            (&target->ptr10)[0] = 0;
            target->value18 = aP1;
            (&target->flag1c)[0] = 0;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_Add_PotentialVATSTarget

// @f4 0x140be0370  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_NiPointer_TESObjectREFR_BSPointerHandleSmartPointer {
extern uint8_t BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;

struct NiRefObject
{
    virtual void unk00();
    virtual void DeleteThis();
    long m_uiRefCount;

    void decref()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct RefObject
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    NiRefObject refBase;
};

struct Functor
{
    Functor(void* allocator) : vtable(&BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable), allocator(allocator) {}

    void* vtable;
    void* allocator;
};

struct Object2
{
    void* data;
    uint32_t capacity;
    uint32_t unk0c;
    uint32_t size;
    uint32_t unk14;
};

uint32_t BSTArrayBase_AddUninitialized(void* base, Functor* functor, uint32_t capacity, uint32_t itemSize);

uint32_t BSTArray_Add_NiPointer_TESObjectREFR_BSPointerHandleSmartPointer(Object2* array, RefObject** aP0)
{
    Functor functor(array);
    uint32_t index = BSTArrayBase_AddUninitialized(&array->size, &functor, array->capacity, 8);
    if (index != -1)
    {
        RefObject* object = *aP0;
        if (object)
            _InterlockedIncrement(&object->refBase.m_uiRefCount);
        RefObject** slot = (RefObject**)array->data + index;
        if (slot)
        {
            *slot = object;
            if (object)
                _InterlockedIncrement(&object->refBase.m_uiRefCount);
            *slot = object;
        }
        if (object)
            object->refBase.decref();
    }
    RefObject* remaining = *aP0;
    if (remaining)
        remaining->refBase.decref();
    return index;
}
}   // namespace ns_BSTArray_Add_NiPointer_TESObjectREFR_BSPointerHandleSmartPointer

// @f4 0x140be0440  bscore/BSTArray.inl:653
namespace ns_BSTArray_Add_ActionPoints {
struct RefBase
{
    void** vtable;
    long refCount;
};

struct RefObject
{
    uint8_t unk00[0x20];
    RefBase ref;
};

struct ActionInfo
{
    RefObject* object;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t action;
    uint32_t unk1c;
    uint32_t unk20;
    float value;
    float unk28;
    float unk2c;
    uint16_t unk30;
};

struct SmallAllocator
{
    uint32_t rawFlags;
    uint32_t unk04;
    ActionInfo* heapData;
    uint8_t unk10[0x98];
};

struct Object
{
    SmallAllocator allocator;
    uint64_t unkA8;
    BSTArrayBase base;
    uint32_t unkB4;
};

struct Functor
{
    void** vtable;
    SmallAllocator* allocator;
};

extern void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_168_vftable[4];

typedef void (*ReleaseFn)(RefBase*);

// src: PC_PDB_2019 0x140be0440
uint32_t BSTArray_Add_ActionPoints(Object* array, uint32_t aP0, float aP1, RefObject** aP2)
{
    uint32_t flags = array->allocator.rawFlags;
    Functor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_168_vftable;
    functor.allocator = &array->allocator;
    uint32_t index = array->base.AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&functor),
        flags & 0x7fffffffu,
        0x38);

    if (index != 0xFFFFFFFFu)
    {
        RefObject* object = *aP2;
        if (object)
            _InterlockedIncrement(&object->ref.refCount);

        ActionInfo* data = (array->allocator.rawFlags & 0x80000000u)
            ? reinterpret_cast<ActionInfo*>(&array->allocator.heapData)
            : array->allocator.heapData;
        ActionInfo* info = &data[index];

        if (info)
        {
            info->object = object;
            if (object)
                _InterlockedIncrement(&object->ref.refCount);
            (&info->object)[0] = object;
            (&info->unk08)[0] = 0;
            info->unk10 = 0;
            info->action = aP0;
            info->value = aP1;
            info->unk1c = 0;
            info->unk20 = 0;
            info->unk28 = -1.0f;
            info->unk2c = 1.0f;
            info->unk30 = 0;
        }

        if (object)
        {
            RefBase* base = &object->ref;
            long newValue = _InterlockedDecrement(&base->refCount);
            if ((newValue & 0x3ff) == 0)
                ((ReleaseFn)base->vtable[1])(base);
        }
    }

    RefObject* held = *aP2;
    if (held)
    {
        RefBase* base = &held->ref;
        long newValue = _InterlockedDecrement(&base->refCount);
        if ((newValue & 0x3ff) == 0)
            ((ReleaseFn)base->vtable[1])(base);
    }

    return index;
}
}   // namespace ns_BSTArray_Add_ActionPoints

// @f4 0x140be0570  bsmenu/components/BSGFxDisplayObject.h:72
namespace ns_BSGFxDisplayObject_AddChild_BSTSmallArray {
extern "C" void MemoryManager_UpdateInitState(void* lock, void* flag);
extern "C" void* MemoryManager_Allocate(void* manager, uint64_t size, bool aligned, uint32_t extra);
extern "C" void* VATSMenuPrivate_VatsMenuObj_FXPartInfo_ctor(void* memory, void* first, void* third);
extern "C" void BSTArray_Add_FXPartInfo(void* list, void* item);

extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer[];

// The list the item is added to: a flag word, an inline/heap union at +8 and a count at +0x88.
// src: reasoned name
struct ItemList {
    uint32_t flags;   // +0x00
    char pad4[4];
    void* data;       // +0x08 (or the inline first element)
    char pad10[0x78];
    uint32_t count;   // +0x88
};

// Creates the item and registers it, returning the most recently added element.
// src: reasoned name
void* AddItem(void* first, ItemList* arArray, void* arInit)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x218, false, 0);
    if (memory != NULL)
        memory = VATSMenuPrivate_VatsMenuObj_FXPartInfo_ctor(memory, first, arInit);
    BSTArray_Add_FXPartInfo(arArray, memory);

    void** data;
    if ((arArray->flags & 0x80000000u) != 0)
        data = reinterpret_cast<void**>(reinterpret_cast<char*>(arArray) + 8);
    else
        data = *reinterpret_cast<void***>(reinterpret_cast<char*>(arArray) + 8);
    uint32_t index = arArray->count - 1;
    return data[index];
}
}   // namespace ns_BSGFxDisplayObject_AddChild_BSTSmallArray

// @f4 0x140be0610  bsmenu/components/BSGFxFunctionHandler.h:122
namespace ns_UsesBSGFXFunctionHandler_AddFunction_VATSMenuPrivate_VatsMenuObj {
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

inline MemoryManager* GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return &MemoryManager_Instance_cbuffer;
}

// First base of the VATS menu object: 0x28 bytes with its own vtable.
struct VatsPrimaryBase {
    virtual void Unk00();
    uint8_t unk08[0x20];
};

// Second base of the VATS menu object at +0x28; the callback base keeps a pointer to it.
struct VatsCallbackTarget {
    uint64_t unk00;
};

// src: RTTI
namespace VATSMenuPrivate {
class VatsMenuObj : public VatsPrimaryBase, public VatsCallbackTarget {
};
}
using VATSMenuPrivate::VatsMenuObj;

// Shared part of every bound callback; built by its own constructor.
struct FunctionBase {
    uint8_t unk08[0x18];
};

void BSGFxFunctionBase_ctor(void* function, VatsCallbackTarget* target, void* arg1, void* arg2);

// A member function of an object, called back later.  src: RTTI (class key)
template <class T>
class BSTFunction : public FunctionBase {
public:
    typedef void (T::*Method)();

    BSTFunction(T* object, Method method) : method(method), object(object) {}
    virtual void Invoke();

    Method method;
    T* object;
};

typedef BSTFunction<VatsMenuObj> VatsFunction;

// Builds the shared part with its constructor, then the bound method on top of it.
inline VatsFunction* ConstructVatsFunction(void* memory, VatsMenuObj* hint, VatsFunction::Method method, void* arg1, void* arg2)
{
    BSGFxFunctionBase_ctor(memory, hint, arg1, arg2);
    return new (memory) VatsFunction(hint, method);
}

// Array of the VATS menu object's bound callbacks.
struct UsesBSGFXFunctionHandler : BSTArrayHeapAllocator, BSTArrayBase {
    // Appends one callback pointer.
    void PushBack(VatsFunction* function)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(VatsFunction*));
        if (index != 0xFFFFFFFF)
            new (static_cast<VatsFunction**>(data) + index) VatsFunction*(function);
    }

    void UsesBSGFXFunctionHandler_AddFunction_VATSMenuPrivate_VatsMenuObj(VatsMenuObj* hint, VatsFunction::Method method, void* arg1, void* arg2);
};

// Binds a method of the VATS menu object into a new callback and appends it to the array (a null entry when allocation fails).
void UsesBSGFXFunctionHandler::UsesBSGFXFunctionHandler_AddFunction_VATSMenuPrivate_VatsMenuObj(VatsMenuObj* arOwner, VatsFunction::Method pMemberFunc, void* arFuncName, void* arFlashTarget)
{
    void* memory = MemoryManager_Allocate(GetMemoryManager(), sizeof(VatsFunction), 0, false);
    VatsFunction* function = memory ? ConstructVatsFunction(memory, arOwner, pMemberFunc, arFuncName, arFlashTarget) : 0;
    PushBack(function);
}
}   // namespace ns_UsesBSGFXFunctionHandler_AddFunction_VATSMenuPrivate_VatsMenuObj

// @f4 0x140be0800  bscore/bstarrayalg.inl:49
namespace ns_ArrayPartitionRecursive_lambda_3cc52c5b {
struct ItemOrder;
struct SortedItemIndices
{
    const void* allocator;
    uint32_t* indices;
};

// Comparison used by the VATS target-order partition.  src: PDB 1.10.155
int32_t VATSMenu_lambda_3cc52c5b_operator_call(const ItemOrder* order, uint32_t item, uint32_t pivot);

inline uint32_t* AtByteOffset(uint32_t* indices, size_t offset)
{
    return reinterpret_cast<uint32_t*>((uintptr_t)indices + offset);
}

inline uint32_t* AtOffsetBytes(uint32_t* indices, size_t offset)
{
    return reinterpret_cast<uint32_t*>(offset + reinterpret_cast<char*>(indices));
}

// ArrayPartitionRecursive<unsigned int, lambda, BSScrapArrayAllocator>.  src: PDB 1.10.155
uint32_t ArrayPartitionRecursive_lambda_3cc52c5b(SortedItemIndices* arArray, const ItemOrder* arFunctor, uint32_t aiLowIndex, uint32_t aiHighIndex)
{
    uint32_t left = aiLowIndex;
    const size_t pivotOffset = static_cast<size_t>(left) * sizeof(uint32_t);
    uint32_t* initialIndices = arArray->indices;
    uint32_t right = aiHighIndex;

    while (left < right)
    {
        while (left < right)
        {
            const uint32_t* currentIndices = arArray->indices;
            const uint32_t pivotValue = *AtByteOffset(initialIndices, pivotOffset);
            if (VATSMenu_lambda_3cc52c5b_operator_call(arFunctor, currentIndices[right], pivotValue) <= 0)
                break;
            --right;
        }

        while (left < right && VATSMenu_lambda_3cc52c5b_operator_call(arFunctor, *AtOffsetBytes(arArray->indices, static_cast<size_t>(left) * sizeof(uint32_t)), *AtByteOffset(initialIndices, pivotOffset)) <= 0)
            ++left;

        if (left >= right)
            break;

        uint32_t* const first = &arArray->indices[left];
        uint32_t* const second = &arArray->indices[right];
        const uint32_t saved = *first;
        *first = *second;
        *second = saved;
    }

    uint32_t* indices = arArray->indices;
    uint32_t* pivotEntry = AtByteOffset(indices, pivotOffset);
    uint32_t* lastEntry = indices + right;
    const uint32_t pivotValue = *pivotEntry;
    const uint32_t lastValue = *lastEntry;
    *pivotEntry = lastValue;
    *lastEntry = pivotValue;
    return right;
}
}   // namespace ns_ArrayPartitionRecursive_lambda_3cc52c5b

// @f4 0x140be08f0  bscore/bstarrayalg.inl:49
namespace ns_ArrayPartitionRecursive_VATSMenuPrivate {
struct SortItem;

typedef int (*ItemCompare)(SortItem* const* a, SortItem* const* b);

struct SortArray
{
    SortItem** data;
};

static inline void SwapItems(SortItem** a, SortItem** b)
{
    SortItem* temp = *b;
    *b = *a;
    *a = temp;
}

uint32_t ArrayPartitionRecursive_VATSMenuPrivate(SortArray* arArray, ItemCompare arFunctor, uint32_t aiLowIndex, uint32_t aiHighIndex)
{
    SortItem** pivot = arArray->data + aiLowIndex;
    uint32_t i = aiLowIndex;
    uint32_t j = aiHighIndex;
    while (i < j)
    {
        while (i < j)
        {
            SortItem** items = arArray->data;
            if (arFunctor(items + j, pivot) <= 0)
                break;
            --j;
        }
        while (i < j)
        {
            SortItem** items = arArray->data;
            if (arFunctor(items + i, pivot) > 0)
                break;
            ++i;
        }
        if (i < j)
            SwapItems(arArray->data + j, arArray->data + i);
    }
    SwapItems(arArray->data + j, arArray->data + aiLowIndex);
    return j;
}
}   // namespace ns_ArrayPartitionRecursive_VATSMenuPrivate

// @f4 0x140be09c0  bscore/bstarrayalg.inl:75
namespace ns_ArrayQuickSortRecursive_lambda_3cc52c5b {
uint32_t ArrayPartitionRecursive_lambda_3cc52c5b(Sorter* sorter, void* data, uint32_t low, uint32_t high);

// Recursive quicksort over the range [low, high): partitions, recurses on the left, loops on the right.
void ArrayQuickSortRecursive_lambda_3cc52c5b(Sorter* arArray, void* arFunctor, uint32_t aiLowIndex, uint32_t aiHighIndex)
{
    if (aiLowIndex < aiHighIndex) {
        do {
            uint32_t pivot = ArrayPartitionRecursive_lambda_3cc52c5b(arArray, arFunctor, aiLowIndex, aiHighIndex);
            if (pivot != 0)
                ArrayQuickSortRecursive_lambda_3cc52c5b(arArray, arFunctor, aiLowIndex, pivot - 1);
            if (pivot >= arArray->count - 1)
                break;
            aiLowIndex = pivot + 1;
        } while (aiLowIndex < aiHighIndex);
    }
}
}   // namespace ns_ArrayQuickSortRecursive_lambda_3cc52c5b

// @f4 0x140be0a50  bscore/bstarrayalg.inl:75
namespace ns_ArrayQuickSortRecursive_VATSMenuPrivate {
unsigned int ArrayPartitionRecursive_VATSMenuPrivate(SortedRange* range, void* items, unsigned int low, unsigned int high);

void ArrayQuickSortRecursive_VATSMenuPrivate(SortedRange* arArray, void* arFunctor, unsigned int aiLowIndex, unsigned int aiHighIndex)
{
    while (aiLowIndex < aiHighIndex) {
        unsigned int split = ArrayPartitionRecursive_VATSMenuPrivate(arArray, arFunctor, aiLowIndex, aiHighIndex);
        if (split != 0) {
            ArrayQuickSortRecursive_VATSMenuPrivate(arArray, arFunctor, aiLowIndex, split - 1);
        }
        if (split >= arArray->count - 1) {
            break;
        }
        aiLowIndex = split + 1;
    }
}
}   // namespace ns_ArrayQuickSortRecursive_VATSMenuPrivate

// @f4 0x140be0e10  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_ActionInfo_168 {
class TESFileArray;
class BGSBodyPart;
namespace ActionPoints { enum Action : int; }
class VATSMenuPrivate {
public:
    struct ActionInfo {
        NiPointer<TESObjectREFR> spTarget;
        const BGSBodyPart* pPart;
        NiPointer<NiAVObject> spAimObj;
        ActionPoints::Action eAction;
        unsigned uiNumRoundsToFire, uiLoadedAmmoCount;
        float fActionPointCost, fChanceToHit, fDamageMult;
        bool bAttackSuccess, bCritical;
    };
};

template<unsigned Bytes> class BSTSmallArrayHeapAllocator {
protected:
    unsigned capacity : 31;
    unsigned isLocal : 1;
    union {
        void* heap;
        unsigned char local[Bytes];
    };
    void* GetData() { return isLocal ? local : heap; }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template <class P0>
    void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P0 aP0);
};
typedef VATSMenuPrivate::ActionInfo ActionInfo;

template<> template<>
// src: PC_PDB_2019 0x140be0e10
void BSTArray<ActionInfo, BSTSmallArrayHeapAllocator<168> >::ConstructItems<const ActionInfo&>(
    unsigned aiStartIndex, unsigned aiCount, const ActionInfo& aP0)
{
    ActionInfo* next = static_cast<ActionInfo*>(GetData()) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) ActionInfo(aP0);
}
}   // namespace ns_BSTArray_ConstructItems_ActionInfo_168

// @f4 0x140be0ec0  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_3_2944 {
class VATSMenuPrivate {
public:
    struct ActionInfo {
        unsigned char actionData[56];
    };
};

template<unsigned N>
class BSTSmallArrayHeapAllocator {
public:
    unsigned capacityAndFlags;
    union {
        unsigned char local[N];
        void* heap;
    };
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class Arg> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, Arg aP0);
};

template<class T, unsigned N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<N * sizeof(T)> > {
public:
    BSTSmallArray(const BSTSmallArray& other) throw();
};

typedef BSTSmallArray<VATSMenuPrivate::ActionInfo, 3> ActionList;
extern void BSTArray_VATSMenuPrivate_ActionInfo_BSTSmallArrayHeapAllocator_168_ctor(ActionList*, const ActionList&) throw();
template<> inline ActionList::BSTSmallArray(const ActionList& other) throw()
{
    BSTArray_VATSMenuPrivate_ActionInfo_BSTSmallArrayHeapAllocator_168_ctor(this, other);
}

template<> template<>
// src: PC_PDB_2019 0x140be0ec0
void BSTArray<ActionList, BSTSmallArrayHeapAllocator<2944> >::ConstructItems<const ActionList&>(
    unsigned aiStartIndex, unsigned aiCount, const ActionList& aP0)
{
    void* storage = capacityAndFlags & 0x80000000u ? local : heap;
    ActionList* next = static_cast<ActionList*>(storage) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) ActionList(aP0);
}
}   // namespace ns_BSTArray_ConstructItems_3_2944

// @f4 0x140be0fd0  bscore/BSTArray.inl:1366
namespace ns_BSTArray_ConstructItems_PartInfo {


class BGSBodyPart;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager*, int*) throw();
extern void MemoryManager_Deallocate(MemoryManager*, void*, bool) throw();

class VatsEffectTarget;
extern void VatsEffectTarget_dtor(VatsEffectTarget*) throw();

class VatsEffectTarget {
    long refCount;
public:
    long DecRef() {
        return _InterlockedDecrement(&refCount);
    }
    ~VatsEffectTarget() { VatsEffectTarget_dtor(this); }
    static void operator delete(void* object) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
    }
};

class BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy> class BSTSmartPointer {
    T* ptr;
public:
    BSTSmartPointer() : ptr(0) {}
    ~BSTSmartPointer() {
        T* old = ptr;
        if (old && old->DecRef() == 0)
            delete old;
    }
};

class VATSMenuPrivate {
public:
    class PartInfo {
        const BGSBodyPart* pPart;
        NiPointer<NiAVObject> spPartObj;
        BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount> spVatsEffectTarget;
        unsigned OcclusionResults[2];
        unsigned __int64 hPartRaycast;
        float fPercentVisible, fChanceToHit, fChanceToHitMod;
        bool bChanceUIDirty, bRaycastSuccess;
    public:
        PartInfo(const BGSBodyPart* part, const NiPointer<NiAVObject>& object)
            : pPart(part), spPartObj(object), spVatsEffectTarget(), hPartRaycast(-1),
              fPercentVisible(-1.0f), fChanceToHit(-1.0f), fChanceToHitMod(0.0f),
              bChanceUIDirty(false), bRaycastSuccess(false) {
            OcclusionResults[0] = OcclusionResults[1] = ~0u;
        }
    };
};

template<unsigned N>
class BSTSmallArrayHeapAllocator {
    unsigned capacityAndLocalFlag;
    union {
        void* heapStorage;
        unsigned char localStorage[N];
    };
protected:
    void* QBuffer() {
        return capacityAndLocalFlag & 0x80000000u ? localStorage : heapStorage;
    }
};

template<class T, class A>
class BSTArray : public A, public BSTArrayBase {
    template<class P, class Q>
    void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0, Q aP1);
};

typedef VATSMenuPrivate::PartInfo PartInfo;
template<> template<>
// src: PC_PDB_2019 0x140be0fd0
void BSTArray<PartInfo, BSTSmallArrayHeapAllocator<896>>::ConstructItems<const BGSBodyPart*, NiAVObject*>(
    unsigned aiStartIndex, unsigned aiCount, const BGSBodyPart* aP0, NiAVObject* aP1)
{
    PartInfo* next = static_cast<PartInfo*>(QBuffer()) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) PartInfo(aP0, aP1);
}
}   // namespace ns_BSTArray_ConstructItems_PartInfo

// @f4 0x140be10d0  bscore/BSTArray.inl:1366
namespace ns_BSTArray_ConstructItems_PotentialVATSTarget {
template<unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
    unsigned value;
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : value(other.value) {}
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

class VatsEffectTarget;
template<class T> class BSTSmartPointer {
    T* ptr;
public:
    BSTSmartPointer() : ptr(0) {}
};

namespace VATSMenuPrivate {
struct PotentialVATSTarget {
    ObjectRefHandle targetHandle;
    size_t queryHandle;
    BSTSmartPointer<VatsEffectTarget> effectTarget;
    float distance;
    bool selected;

    PotentialVATSTarget(const ObjectRefHandle& target, float range)
        : targetHandle(target), queryHandle(size_t(-1)), distance(range), selected(false) {}
};
}

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class A, class B>
    void ConstructItems(unsigned aiStartIndex, unsigned aiCount, A aP0, B aP1);
};

template<> template<>
// src: PC_PDB_2019 0x140be10d0
void BSTArray<VATSMenuPrivate::PotentialVATSTarget, BSTArrayHeapAllocator>::ConstructItems<ObjectRefHandle, float>(
    unsigned aiStartIndex, unsigned aiCount, ObjectRefHandle aP0, float aP1)
{
    typedef VATSMenuPrivate::PotentialVATSTarget Target;
    Target* next = static_cast<Target*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) Target(aP0, aP1);
}
}   // namespace ns_BSTArray_ConstructItems_PotentialVATSTarget

// @f4 0x140be1300  bscore/bstarrayalg.h:197
namespace ns_Find_TESObjectREFR_NiPointer {
struct ArrayItem;

// BSTArray<ArrayItem*, BSScrapArrayAllocator>
struct ScrapItemArray : BSScrapArrayAllocator, BSTArrayBase
{
    int32_t Find_TESObjectREFR_NiPointer(ArrayItem* const& item, uint32_t start) const;
};

// Index of the first slot at or after start holding item, or -1.
int32_t ScrapItemArray::Find_TESObjectREFR_NiPointer(ArrayItem* const& arValue, uint32_t aiStartIndex) const
{
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < size && index == -1; ++i)
    {
        if (static_cast<ArrayItem* const*>(data)[i] == arValue)
            index = i;
    }
    return index;
}
}   // namespace ns_Find_TESObjectREFR_NiPointer

// @f4 0x140be1350  bscore/bstarrayalg.h:220
namespace ns_Find_TESObjectREFR_BSScrapArrayAllocator_NiPointer_TESObjectREFR {
struct PointerArray {
    void* vtbl;
    const void** items;
    signed char pad10[8];
    uint32_t size;
};

int Find_TESObjectREFR_BSScrapArrayAllocator_NiPointer_TESObjectREFR(PointerArray* arArray, LookupKey* arValue)
{
    int found = -1;
    for (unsigned int index = 0; index < arArray->size; ++index)
    {
        if (found != -1)
            break;
        const void** slot = arArray->items + index;
        if (*slot == arValue->object)
            found = index;
    }
    return found;
}
}   // namespace ns_Find_TESObjectREFR_BSScrapArrayAllocator_NiPointer_TESObjectREFR

// @f4 0x140be13a0  bscore/bstarrayalg.h:197
namespace ns_Find_BSTTuple_BGSBodyPart {
struct Entry
{
    uint64_t first;
    uint64_t second;
};

struct Container
{
    uint8_t unknown000[8];
    Entry* entries;
    uint8_t unknown010[8];
    uint32_t count;
};

struct SearchValue
{
    uint64_t first;
    uint64_t second;
};

int Find_TESObjectREFR_BGSBodyPart(Container* arArray, SearchValue* arValue, uint32_t aiStartIndex)
{
    uint32_t count = arArray->count;
    int result = -1;
    while (aiStartIndex < count)
    {
        if (result != -1)
            break;
        if (arArray->entries[aiStartIndex].first == arValue->first &&
            arArray->entries[aiStartIndex].second == arValue->second)
            result = (int)aiStartIndex;
        ++aiStartIndex;
    }
    return result;
}
}   // namespace ns_Find_BSTTuple_BGSBodyPart

// @f4 0x140be1400  bscore/bstarrayalg.h:197
namespace ns_Find_TargetHeading {
// The value table.  src: reasoned name
struct Entry
{
    int m_i0;        // 0x00
    char pad004[4];
};

struct Self
{
    Entry* m_pData;  // 0x00
    char pad008[8];
    int m_iCount;    // 0x10
};

// Finds the first entry equal to the value, or -1.
// src: reasoned name
int Find_TargetHeading(Self* arArray, int* arValue, unsigned int aiStartIndex)
{
    int index = -1;
    unsigned int count = arArray->m_iCount;

    for (unsigned int i = aiStartIndex; i < count && index == -1; ++i)
    {
        if (arArray->m_pData[i].m_i0 == *arValue)
            index = i;
    }

    return index;
}
}   // namespace ns_Find_TargetHeading

// @f4 0x140be1450  bscore/bstarrayalg.h:197
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_VATSMenu(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}

// @f4 0x140be14a0  bscore/bstarrayalg.h:197
struct ObjectEntry {
    void* object;
    uint8_t unk08[0x30];
};

struct ObjectSmallArray {
    __forceinline ObjectEntry* Data() {
        return (flags & 0x80000000) ? reinterpret_cast<ObjectEntry*>(&storage) : heap;
    }

    int32_t Find_lambda_72e0ffac(void* const& object, uint32_t start);

    uint32_t flags;
    uint32_t unk04;
    union {
        ObjectEntry* heap;
        uint8_t storage[0x380];
    };
    uint32_t size;
};

// Index of object at or after start, or -1.
int32_t ObjectSmallArray::Find_lambda_72e0ffac(void* const& object, uint32_t start) {
    int32_t result = -1;
    for (uint32_t i = start; i < size; ++i) {
        if (result != -1) {
            break;
        }
        if (Data()[i].object == object) {
            result = i;
        }
    }
    return result;
}

// @f4 0x140be1500  bscore/bstarrayalg.h:197
namespace ns_Find_BGSLocalizedString {

struct PartEntry
{
    uint8_t unk00[0x40];
    BGSLocalizedString Name;    // 0x40
};

struct LocalPartInfo
{
    PartEntry* Item;   // 0x00
    uint8_t unk08[0x30];
};

// BSTArray<PartInfo, BSTSmallArrayHeapAllocator<896> >: the allocator's inline
// buffer and heap pointer share offset 8, the element count sits after it.
struct PartArray
{
    uint32_t HeapFlag;          // 0x0000, high bit: elements live in the inline buffer
    uint32_t unk04;
    union
    {
        LocalPartInfo Elements[16];     // 0x0008
        LocalPartInfo* Heap;
    };
    uint32_t size;              // 0x0388
};

int Find_BGSLocalizedString(const PartArray& arArray, const BGSLocalizedString& arValue, unsigned int aiStartIndex)
{
    const unsigned int count = arArray.size;
    int index = -1;
    for (unsigned int i = aiStartIndex; i < count && index == -1; ++i)
    {
        const LocalPartInfo* items = (arArray.HeapFlag & 0x80000000) ? arArray.Elements : arArray.Heap;
        const PartEntry* entry = items[i].Item;
        if (entry && entry->Name.GetEquals(arValue))
            index = (int)i;
    }
    return index;
}
}   // namespace ns_Find_BGSLocalizedString

// @f4 0x140be1590  bscore/BSTArray.h:712
namespace ns_BSTArray_ForEach_lambda_08706dcb {
namespace BSContainer {
// src: PDB 1.10.155 (BSVisit::BSVisitControl)
enum ForEachResult {
    kStop = 0,
    kContinue = 1,
};
}

struct Actor;

// A 4-byte typed reference handle.  src: PC_PDB_2019 BSUntypedPointerHandle<21,5>
struct BSUntypedPointerHandle {
    unsigned int uiHandle;  // +0x00
};

// src: PC_PDB_2019 BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >
struct BSPointerHandle {
    BSUntypedPointerHandle handle;  // +0x00
};


// Only the handle-tracking base of a reference is needed here.  src: PDB 1.10.155
struct Actor {
    char pad[0x20];                     // +0x00
    BSHandleRefObject handleRefObject;  // +0x20
};

// The array of reference handles this walks.  src: PC_PDB_2019
// BSTArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>
class ActorHandleArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }

    BSPointerHandle* begin()
    {
        if (empty())
            return nullptr;
        return (BSPointerHandle*)data;
    }

    BSPointerHandle* end()
    {
        if (empty())
            return nullptr;
        return (BSPointerHandle*)data + size;
    }
};

// The closure CollectPotentialTargets builds around its collection step.  src: PC_PDB_2019
struct CollectFunctor {
    const bool* abOnlyAccumulated;  // +0x00
    void* addPotentialTarget;       // +0x08
};

extern bool VATSMenuPrivate_IsValidVATSTarget_Actor(const BSPointerHandle* pHandle, bool abOnlyAccumulated);
extern void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(const BSPointerHandle* pHandle, Actor** papTarget);
extern void VATSMenu_lambda_4aff7326_operator_call(void* pFunctor, Actor* pTarget);

// BSTArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::ForEach<<lambda_08706dcb680634e3d50a209e08f79bda> >
// src: PC_PDB_2019 0x140be1590
BSContainer::ForEachResult BSTArray_ForEach_lambda_08706dcb(ActorHandleArray* pArray, const CollectFunctor* functor)
{
    for (BSPointerHandle* pCur = pArray->begin(), *pEnd = pArray->end(); pCur != pEnd; ++pCur) {
        BSPointerHandle handle = *pCur;
        if (VATSMenuPrivate_IsValidVATSTarget_Actor(&handle, *functor->abOnlyAccumulated)) {
            Actor* pHandleOwner = nullptr;
            BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(&handle, &pHandleOwner);
            Actor* pTarget = pHandleOwner;
            if (pTarget != nullptr) {
                VATSMenu_lambda_4aff7326_operator_call(functor->addPotentialTarget, pTarget);
                pTarget->handleRefObject.DecRefCount();
            }
        }
    }
    return BSContainer::kContinue;
}
}   // namespace ns_BSTArray_ForEach_lambda_08706dcb

// @f4 0x140be1660  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_0aaf944f {
// src: PC_PDB_2019 0x140be1660

namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}

// BSTSmallArray<VATSMenuPrivate::ActionInfo,3> (0xb8 bytes); only visited here.
struct ActionInfoSmallArray {
    uint8_t storage[0xb8];
};

// The per-action-list functor (it visits every ActionInfo of one list).
struct ActionInfoFunctor;

BSContainer::ForEachResult BSTArray_ForEach_lambda_576cd9ce(ActionInfoSmallArray* actions, const ActionInfoFunctor* functor);

// Lambda that forwards each action list to the inner per-action functor (captured by reference).
struct ActionListFunctor {
    const ActionInfoFunctor* inner;

    BSContainer::ForEachResult operator()(ActionInfoSmallArray& actions) const { return BSTArray_ForEach_lambda_576cd9ce(&actions, inner); }
};

// BSTArray<BSTSmallArray<ActionInfo,3>, BSTSmallArrayHeapAllocator<2944> >
struct ActionListArray {
    enum { LOCAL_STORAGE = 0x80000000 };

    ActionInfoSmallArray* GetData()
    {
        return (capacity & LOCAL_STORAGE) ? reinterpret_cast<ActionInfoSmallArray*>(&heapData) : static_cast<ActionInfoSmallArray*>(heapData);
    }
    ActionInfoSmallArray* begin() { return size == 0 ? 0 : GetData(); }
    ActionInfoSmallArray* end() { return size ? GetData() + size : 0; }

    BSContainer::ForEachResult ForEach(const ActionListFunctor& functor);

    uint32_t capacity;
    union {
        void* heapData;
        uint8_t localData[2944];
    };
    uint32_t size;
};

BSContainer::ForEachResult ActionListArray::ForEach(const ActionListFunctor& functor)
{
    ActionInfoSmallArray* it = begin();
    ActionInfoSmallArray* last = end();
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (; it != last; ++it) {
        result = functor(*it);
        if (result != BSContainer::kContinue)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_0aaf944f

// @f4 0x140be1710  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_lambda_2022b34b {
struct Obj;

struct ObjVtbl
{
    void* slots0[199];
    bool (*Slot199)(Obj* self); // +0x638
};

struct Obj
{
    ObjVtbl* vtbl;
};

struct ObjArray : BSTArrayHeapAllocator, BSTArrayBase
{
    Obj** Begin() { return size == 0 ? 0 : (Obj**)data; }
    Obj** End() { return size == 0 ? 0 : (Obj**)data + size; }
};

struct Tag { uint8_t value; };
struct Request
{
    Tag* tag;
    void* target;
};

bool Projectile_Manager_IsProjectileCellAttached(Obj** slot);
void* TESObjectREFR_GetHandle(Obj* obj, void* out);
bool VATSMenuPrivate_IsValidVATSTarget_TESObjectREFR(void* a, uint32_t b);
void VATSMenu_lambda_4aff7326_operator_call(void* a, Obj* b);

int BSTArray_ForEach_lambda_2022b34b(ObjArray* arr, Request** functor)
{
    Obj** it = arr->Begin();
    Obj** last = arr->End();
    for (; it != last; ++it) {
        if (!Projectile_Manager_IsProjectileCellAttached(it))
            continue;
        Obj* obj = *it;
        Request* req = functor[0];
        if (!obj)
            continue;
        if (!obj->vtbl->Slot199(obj))
            continue;
        Tag* tag = req->tag;
        void* tmp;
        void* r = TESObjectREFR_GetHandle(*it, &tmp);
        if (!VATSMenuPrivate_IsValidVATSTarget_TESObjectREFR(r, tag->value))
            continue;
        VATSMenu_lambda_4aff7326_operator_call(req->target, *it);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_lambda_2022b34b

// @f4 0x140be1840  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_3b9b62ad {
// src: PC_PDB_2019 (BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>: N bytes of local storage, heap beyond that)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>, reduced to the walk)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* begin() const { return this->size == 0 ? 0 : (T*)this->GetBuffer(); }
    T* end() const { return this->size ? (T*)this->GetBuffer() + this->size : 0; }

    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (T* pIter = begin(), *pEnd = end(); pIter != pEnd; ++pIter)
        {
            eResult = functor(*pIter);
            if (eResult != BSContainer::kContinue)
                break;
        }
        return eResult;
    }
};

namespace VATSMenuPrivate
{
    // src: PC_PDB_2019 (VATSMenuPrivate::ActionInfo, 0x38 bytes; not read here)
    struct ActionInfo
    {
        uint64_t uiData[7];
    };
}

struct VATSActionInfoFunctor;
BSContainer::ForEachResult VATSMenu_lambda_3b9b62ad_operator_call(const VATSActionInfoFunctor* pFunctor, const VATSMenuPrivate::ActionInfo& arInfo);

// The lambda VATSMenu.cpp passes to ForEach; its body is VATSMenu_lambda_3b9b62ad_operator_call.
struct VATSActionInfoFunctor
{
    BSContainer::ForEachResult operator()(const VATSMenuPrivate::ActionInfo& arInfo) const
    {
        return VATSMenu_lambda_3b9b62ad_operator_call(this, arInfo);
    }

    void* pCapture;
};

// src: PC_PDB_2019 0x140be1840 (BSTArray<VATSMenuPrivate::ActionInfo, BSTSmallArrayHeapAllocator<168> >::ForEach<lambda>)
template BSContainer::ForEachResult
BSTArray<VATSMenuPrivate::ActionInfo, BSTSmallArrayHeapAllocator<168> >::ForEach<VATSActionInfoFunctor>(const VATSActionInfoFunctor&) const;
}   // namespace ns_BSTArray_ForEach_lambda_3b9b62ad

// @f4 0x140be18e0  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_518534b9 {

template <int INDEX_BITS, int AGE_SHIFT>
class BSUntypedPointerHandle
{
public:
    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle handle;
};

namespace VATSMenuPrivate
{
    bool IsValidVATSTarget(const BSPointerHandle<TESObjectREFR>& arTarget, bool abCheckVisibility);
}

namespace VATSMenuPrivate
{
struct PotentialVATSTarget
{
    BSPointerHandle<TESObjectREFR> hTarget;
    uint32_t unknown04, unknown08, unknown0C, unknown10, unknown14, unknown18;
    bool bSelectable;
    uint8_t unknown1D[3];
};
}

typedef VATSMenuPrivate::PotentialVATSTarget TargetEntry;

enum ForEachResult { kStop, kContinue };

struct FindValidTargetFunctor
{
    bool* found;

    ForEachResult operator()(const TargetEntry& arEntry) const
    {
        *found = arEntry.bSelectable && VATSMenuPrivate::IsValidVATSTarget(arEntry.hTarget, true);
        return *found ? kStop : kContinue;
    }
};

class PotentialVATSTargetArray
{
public:
    class iterator
    {
    public:
        iterator(TargetEntry* apEntry) : entry(apEntry) {}
        TargetEntry& operator*() const { return *entry; }
        iterator& operator++() { ++entry; return *this; }
        bool operator!=(const iterator& arOther) const { return entry != arOther.entry; }

    private:
        TargetEntry* entry;
    };

    iterator begin() const
    {
        return iterator(!size ? nullptr : data);
    }

    iterator end() const
    {
        return iterator(!size ? nullptr : data + size);
    }

    ForEachResult BSTArray_ForEach_lambda_518534b9(const FindValidTargetFunctor& functor) const;

    TargetEntry* data;
    uint32_t capacity;
    uint32_t unknown0C;
    uint32_t size;
};

// src: PC_PDB_2019 0x140be18e0 (BSTArray<VATSMenuPrivate::PotentialVATSTarget>::ForEach<lambda>; placeholder name)
ForEachResult PotentialVATSTargetArray::BSTArray_ForEach_lambda_518534b9(const FindValidTargetFunctor& functor) const
{
    ForEachResult result = kContinue;
    for (iterator it = begin(), last = end(); it != last; ++it) {
        result = functor(*it);
        if (result != kContinue)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_518534b9

// @f4 0x140be1980  bscore/BSTArray.h:688
namespace ns_BSTArray_ForEach_lambda_576cd9ce {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// The heap or local block of a BSTSmallArray: the top bit of the first word says the local buffer is in use.
// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>: N bytes of local storage)
template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    const void* QBuffer() const { return bLocal ? static_cast<const void*>(cLocal) : pHeap; }

    unsigned int uiAllocSize : 31;
    unsigned int bLocal : 1;
    unsigned int uiPad04;
    union
    {
        void* pHeap;
        char cLocal[N];
    };
};

// src: modding community (BSTArray over an allocator and the shared base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(this->QBuffer())); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(this->QBuffer()) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor) const;
};


// src: PC_PDB_2019 (VATSMenuPrivate::ActionInfo, 0x38 bytes; the object it targets at 0x10)
namespace VATSMenuPrivate
{
    struct ActionInfo
    {
        char cData[0x10];
        NiPointer<NiRefObject> spTarget;
        char cData2[0x38 - 0x18];
    };
}

// The lambda in VATSMenu.cpp that takes the first target of the actions.
class lambda_576cd9ced85f7d22aaee724aa2f35380
{
public:
    BSContainer::ForEachResult operator()(const VATSMenuPrivate::ActionInfo& arInfo)
    {
        rspTarget = arInfo.spTarget;
        return rspTarget ? BSContainer::Stop : BSContainer::Continue;
    }

    NiPointer<NiRefObject>& rspTarget;
};

// Visits the elements until the functor stops.
// src: PC_PDB_2019 0x140be1980
template <class T, class Allocator>
template <class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(F& functor) const
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
    {
        eResult = functor(*it);
        if (eResult != BSContainer::Continue)
            break;
    }
    return eResult;
}

template BSContainer::ForEachResult BSTArray<VATSMenuPrivate::ActionInfo, BSTSmallArrayHeapAllocator<168> >::ForEach<lambda_576cd9ced85f7d22aaee724aa2f35380>(
    lambda_576cd9ced85f7d22aaee724aa2f35380& functor) const;
}   // namespace ns_BSTArray_ForEach_lambda_576cd9ce

// @f4 0x140be1a50  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_lambda_60c89b6a {
struct Element
{
    uint8_t unknown000[0x20];
};

class ElementVisitor
{
public:
    uint32_t VATSMenu_lambda_60c89b6a_operator_call(Element* element);
};

class ElementArray
{
public:
    uint32_t BSTArray_ForEach_lambda_60c89b6a(ElementVisitor* visitor) const;

    Element* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ElementArray::BSTArray_ForEach_lambda_60c89b6a(ElementVisitor* functor) const
{
    uint32_t result = 1;
    Element* begin = count == 0 ? 0 : data;
    Element* end = count == 0 ? 0 : data + count;
    for (Element* element = begin; element != end; ++element)
    {
        result = functor->VATSMenu_lambda_60c89b6a_operator_call(element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_60c89b6a

// @f4 0x140be1ac0  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_lambda_95bba1a9 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}


// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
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

        T* pItem;
    };

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(Allocator::data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(Allocator::data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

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
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arHandle) : kHandle(arHandle.kHandle) {}

    Handle kHandle;
};

// src: PC_PDB_2019 (TESObjectREFR: the VATS-target test in vtable slot 199)
class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();
    virtual void unresolved_vfunc_1();   // slot 1 (+0x8)
    virtual void unresolved_vfunc_2();   // slot 2 (+0x10)
    virtual void unresolved_vfunc_3();   // slot 3 (+0x18)
    virtual void unresolved_vfunc_4();   // slot 4 (+0x20)
    virtual void unresolved_vfunc_5();   // slot 5 (+0x28)
    virtual void unresolved_vfunc_6();   // slot 6 (+0x30)
    virtual void unresolved_vfunc_7();   // slot 7 (+0x38)
    virtual void unresolved_vfunc_8();   // slot 8 (+0x40)
    virtual void unresolved_vfunc_9();   // slot 9 (+0x48)
    virtual void unresolved_vfunc_10();   // slot 10 (+0x50)
    virtual void unresolved_vfunc_11();   // slot 11 (+0x58)
    virtual void unresolved_vfunc_12();   // slot 12 (+0x60)
    virtual void unresolved_vfunc_13();   // slot 13 (+0x68)
    virtual void unresolved_vfunc_14();   // slot 14 (+0x70)
    virtual void unresolved_vfunc_15();   // slot 15 (+0x78)
    virtual void unresolved_vfunc_16();   // slot 16 (+0x80)
    virtual void unresolved_vfunc_17();   // slot 17 (+0x88)
    virtual void unresolved_vfunc_18();   // slot 18 (+0x90)
    virtual void unresolved_vfunc_19();   // slot 19 (+0x98)
    virtual void unresolved_vfunc_20();   // slot 20 (+0xa0)
    virtual void unresolved_vfunc_21();   // slot 21 (+0xa8)
    virtual void unresolved_vfunc_22();   // slot 22 (+0xb0)
    virtual void unresolved_vfunc_23();   // slot 23 (+0xb8)
    virtual void unresolved_vfunc_24();   // slot 24 (+0xc0)
    virtual void unresolved_vfunc_25();   // slot 25 (+0xc8)
    virtual void unresolved_vfunc_26();   // slot 26 (+0xd0)
    virtual void unresolved_vfunc_27();   // slot 27 (+0xd8)
    virtual void unresolved_vfunc_28();   // slot 28 (+0xe0)
    virtual void unresolved_vfunc_29();   // slot 29 (+0xe8)
    virtual void unresolved_vfunc_30();   // slot 30 (+0xf0)
    virtual void unresolved_vfunc_31();   // slot 31 (+0xf8)
    virtual void unresolved_vfunc_32();   // slot 32 (+0x100)
    virtual void unresolved_vfunc_33();   // slot 33 (+0x108)
    virtual void unresolved_vfunc_34();   // slot 34 (+0x110)
    virtual void unresolved_vfunc_35();   // slot 35 (+0x118)
    virtual void unresolved_vfunc_36();   // slot 36 (+0x120)
    virtual void unresolved_vfunc_37();   // slot 37 (+0x128)
    virtual void unresolved_vfunc_38();   // slot 38 (+0x130)
    virtual void unresolved_vfunc_39();   // slot 39 (+0x138)
    virtual void unresolved_vfunc_40();   // slot 40 (+0x140)
    virtual void unresolved_vfunc_41();   // slot 41 (+0x148)
    virtual void unresolved_vfunc_42();   // slot 42 (+0x150)
    virtual void unresolved_vfunc_43();   // slot 43 (+0x158)
    virtual void unresolved_vfunc_44();   // slot 44 (+0x160)
    virtual void unresolved_vfunc_45();   // slot 45 (+0x168)
    virtual void unresolved_vfunc_46();   // slot 46 (+0x170)
    virtual void unresolved_vfunc_47();   // slot 47 (+0x178)
    virtual void unresolved_vfunc_48();   // slot 48 (+0x180)
    virtual void unresolved_vfunc_49();   // slot 49 (+0x188)
    virtual void unresolved_vfunc_50();   // slot 50 (+0x190)
    virtual void unresolved_vfunc_51();   // slot 51 (+0x198)
    virtual void unresolved_vfunc_52();   // slot 52 (+0x1a0)
    virtual void unresolved_vfunc_53();   // slot 53 (+0x1a8)
    virtual void unresolved_vfunc_54();   // slot 54 (+0x1b0)
    virtual void unresolved_vfunc_55();   // slot 55 (+0x1b8)
    virtual void unresolved_vfunc_56();   // slot 56 (+0x1c0)
    virtual void unresolved_vfunc_57();   // slot 57 (+0x1c8)
    virtual void unresolved_vfunc_58();   // slot 58 (+0x1d0)
    virtual void unresolved_vfunc_59();   // slot 59 (+0x1d8)
    virtual void unresolved_vfunc_60();   // slot 60 (+0x1e0)
    virtual void unresolved_vfunc_61();   // slot 61 (+0x1e8)
    virtual void unresolved_vfunc_62();   // slot 62 (+0x1f0)
    virtual void unresolved_vfunc_63();   // slot 63 (+0x1f8)
    virtual void unresolved_vfunc_64();   // slot 64 (+0x200)
    virtual void unresolved_vfunc_65();   // slot 65 (+0x208)
    virtual void unresolved_vfunc_66();   // slot 66 (+0x210)
    virtual void unresolved_vfunc_67();   // slot 67 (+0x218)
    virtual void unresolved_vfunc_68();   // slot 68 (+0x220)
    virtual void unresolved_vfunc_69();   // slot 69 (+0x228)
    virtual void unresolved_vfunc_70();   // slot 70 (+0x230)
    virtual void unresolved_vfunc_71();   // slot 71 (+0x238)
    virtual void unresolved_vfunc_72();   // slot 72 (+0x240)
    virtual void unresolved_vfunc_73();   // slot 73 (+0x248)
    virtual void unresolved_vfunc_74();   // slot 74 (+0x250)
    virtual void unresolved_vfunc_75();   // slot 75 (+0x258)
    virtual void unresolved_vfunc_76();   // slot 76 (+0x260)
    virtual void unresolved_vfunc_77();   // slot 77 (+0x268)
    virtual void unresolved_vfunc_78();   // slot 78 (+0x270)
    virtual void unresolved_vfunc_79();   // slot 79 (+0x278)
    virtual void unresolved_vfunc_80();   // slot 80 (+0x280)
    virtual void unresolved_vfunc_81();   // slot 81 (+0x288)
    virtual void unresolved_vfunc_82();   // slot 82 (+0x290)
    virtual void unresolved_vfunc_83();   // slot 83 (+0x298)
    virtual void unresolved_vfunc_84();   // slot 84 (+0x2a0)
    virtual void unresolved_vfunc_85();   // slot 85 (+0x2a8)
    virtual void unresolved_vfunc_86();   // slot 86 (+0x2b0)
    virtual void unresolved_vfunc_87();   // slot 87 (+0x2b8)
    virtual void unresolved_vfunc_88();   // slot 88 (+0x2c0)
    virtual void unresolved_vfunc_89();   // slot 89 (+0x2c8)
    virtual void unresolved_vfunc_90();   // slot 90 (+0x2d0)
    virtual void unresolved_vfunc_91();   // slot 91 (+0x2d8)
    virtual void unresolved_vfunc_92();   // slot 92 (+0x2e0)
    virtual void unresolved_vfunc_93();   // slot 93 (+0x2e8)
    virtual void unresolved_vfunc_94();   // slot 94 (+0x2f0)
    virtual void unresolved_vfunc_95();   // slot 95 (+0x2f8)
    virtual void unresolved_vfunc_96();   // slot 96 (+0x300)
    virtual void unresolved_vfunc_97();   // slot 97 (+0x308)
    virtual void unresolved_vfunc_98();   // slot 98 (+0x310)
    virtual void unresolved_vfunc_99();   // slot 99 (+0x318)
    virtual void unresolved_vfunc_100();   // slot 100 (+0x320)
    virtual void unresolved_vfunc_101();   // slot 101 (+0x328)
    virtual void unresolved_vfunc_102();   // slot 102 (+0x330)
    virtual void unresolved_vfunc_103();   // slot 103 (+0x338)
    virtual void unresolved_vfunc_104();   // slot 104 (+0x340)
    virtual void unresolved_vfunc_105();   // slot 105 (+0x348)
    virtual void unresolved_vfunc_106();   // slot 106 (+0x350)
    virtual void unresolved_vfunc_107();   // slot 107 (+0x358)
    virtual void unresolved_vfunc_108();   // slot 108 (+0x360)
    virtual void unresolved_vfunc_109();   // slot 109 (+0x368)
    virtual void unresolved_vfunc_110();   // slot 110 (+0x370)
    virtual void unresolved_vfunc_111();   // slot 111 (+0x378)
    virtual void unresolved_vfunc_112();   // slot 112 (+0x380)
    virtual void unresolved_vfunc_113();   // slot 113 (+0x388)
    virtual void unresolved_vfunc_114();   // slot 114 (+0x390)
    virtual void unresolved_vfunc_115();   // slot 115 (+0x398)
    virtual void unresolved_vfunc_116();   // slot 116 (+0x3a0)
    virtual void unresolved_vfunc_117();   // slot 117 (+0x3a8)
    virtual void unresolved_vfunc_118();   // slot 118 (+0x3b0)
    virtual void unresolved_vfunc_119();   // slot 119 (+0x3b8)
    virtual void unresolved_vfunc_120();   // slot 120 (+0x3c0)
    virtual void unresolved_vfunc_121();   // slot 121 (+0x3c8)
    virtual void unresolved_vfunc_122();   // slot 122 (+0x3d0)
    virtual void unresolved_vfunc_123();   // slot 123 (+0x3d8)
    virtual void unresolved_vfunc_124();   // slot 124 (+0x3e0)
    virtual void unresolved_vfunc_125();   // slot 125 (+0x3e8)
    virtual void unresolved_vfunc_126();   // slot 126 (+0x3f0)
    virtual void unresolved_vfunc_127();   // slot 127 (+0x3f8)
    virtual void unresolved_vfunc_128();   // slot 128 (+0x400)
    virtual void unresolved_vfunc_129();   // slot 129 (+0x408)
    virtual void unresolved_vfunc_130();   // slot 130 (+0x410)
    virtual void unresolved_vfunc_131();   // slot 131 (+0x418)
    virtual void unresolved_vfunc_132();   // slot 132 (+0x420)
    virtual void unresolved_vfunc_133();   // slot 133 (+0x428)
    virtual void unresolved_vfunc_134();   // slot 134 (+0x430)
    virtual void unresolved_vfunc_135();   // slot 135 (+0x438)
    virtual void unresolved_vfunc_136();   // slot 136 (+0x440)
    virtual void unresolved_vfunc_137();   // slot 137 (+0x448)
    virtual void unresolved_vfunc_138();   // slot 138 (+0x450)
    virtual void unresolved_vfunc_139();   // slot 139 (+0x458)
    virtual void unresolved_vfunc_140();   // slot 140 (+0x460)
    virtual void unresolved_vfunc_141();   // slot 141 (+0x468)
    virtual void unresolved_vfunc_142();   // slot 142 (+0x470)
    virtual void unresolved_vfunc_143();   // slot 143 (+0x478)
    virtual void unresolved_vfunc_144();   // slot 144 (+0x480)
    virtual void unresolved_vfunc_145();   // slot 145 (+0x488)
    virtual void unresolved_vfunc_146();   // slot 146 (+0x490)
    virtual void unresolved_vfunc_147();   // slot 147 (+0x498)
    virtual void unresolved_vfunc_148();   // slot 148 (+0x4a0)
    virtual void unresolved_vfunc_149();   // slot 149 (+0x4a8)
    virtual void unresolved_vfunc_150();   // slot 150 (+0x4b0)
    virtual void unresolved_vfunc_151();   // slot 151 (+0x4b8)
    virtual void unresolved_vfunc_152();   // slot 152 (+0x4c0)
    virtual void unresolved_vfunc_153();   // slot 153 (+0x4c8)
    virtual void unresolved_vfunc_154();   // slot 154 (+0x4d0)
    virtual void unresolved_vfunc_155();   // slot 155 (+0x4d8)
    virtual void unresolved_vfunc_156();   // slot 156 (+0x4e0)
    virtual void unresolved_vfunc_157();   // slot 157 (+0x4e8)
    virtual void unresolved_vfunc_158();   // slot 158 (+0x4f0)
    virtual void unresolved_vfunc_159();   // slot 159 (+0x4f8)
    virtual void unresolved_vfunc_160();   // slot 160 (+0x500)
    virtual void unresolved_vfunc_161();   // slot 161 (+0x508)
    virtual void unresolved_vfunc_162();   // slot 162 (+0x510)
    virtual void unresolved_vfunc_163();   // slot 163 (+0x518)
    virtual void unresolved_vfunc_164();   // slot 164 (+0x520)
    virtual void unresolved_vfunc_165();   // slot 165 (+0x528)
    virtual void unresolved_vfunc_166();   // slot 166 (+0x530)
    virtual void unresolved_vfunc_167();   // slot 167 (+0x538)
    virtual void unresolved_vfunc_168();   // slot 168 (+0x540)
    virtual void unresolved_vfunc_169();   // slot 169 (+0x548)
    virtual void unresolved_vfunc_170();   // slot 170 (+0x550)
    virtual void unresolved_vfunc_171();   // slot 171 (+0x558)
    virtual void unresolved_vfunc_172();   // slot 172 (+0x560)
    virtual void unresolved_vfunc_173();   // slot 173 (+0x568)
    virtual void unresolved_vfunc_174();   // slot 174 (+0x570)
    virtual void unresolved_vfunc_175();   // slot 175 (+0x578)
    virtual void unresolved_vfunc_176();   // slot 176 (+0x580)
    virtual void unresolved_vfunc_177();   // slot 177 (+0x588)
    virtual void unresolved_vfunc_178();   // slot 178 (+0x590)
    virtual void unresolved_vfunc_179();   // slot 179 (+0x598)
    virtual void unresolved_vfunc_180();   // slot 180 (+0x5a0)
    virtual void unresolved_vfunc_181();   // slot 181 (+0x5a8)
    virtual void unresolved_vfunc_182();   // slot 182 (+0x5b0)
    virtual void unresolved_vfunc_183();   // slot 183 (+0x5b8)
    virtual void unresolved_vfunc_184();   // slot 184 (+0x5c0)
    virtual void unresolved_vfunc_185();   // slot 185 (+0x5c8)
    virtual void unresolved_vfunc_186();   // slot 186 (+0x5d0)
    virtual void unresolved_vfunc_187();   // slot 187 (+0x5d8)
    virtual void unresolved_vfunc_188();   // slot 188 (+0x5e0)
    virtual void unresolved_vfunc_189();   // slot 189 (+0x5e8)
    virtual void unresolved_vfunc_190();   // slot 190 (+0x5f0)
    virtual void unresolved_vfunc_191();   // slot 191 (+0x5f8)
    virtual void unresolved_vfunc_192();   // slot 192 (+0x600)
    virtual void unresolved_vfunc_193();   // slot 193 (+0x608)
    virtual void unresolved_vfunc_194();   // slot 194 (+0x610)
    virtual void unresolved_vfunc_195();   // slot 195 (+0x618)
    virtual void unresolved_vfunc_196();   // slot 196 (+0x620)
    virtual void unresolved_vfunc_197();   // slot 197 (+0x628)
    virtual void unresolved_vfunc_198();   // slot 198 (+0x630)
    virtual bool unresolved_vfunc_199();   // slot 199 (+0x638)

    BSPointerHandle<TESObjectREFR> GetHandle();
};

// src: PC_PDB_2019 (Projectile)
class Projectile : public TESObjectREFR
{
};

// A smart pointer looked up from a handle.  src: PC_PDB_2019 (BSPointerHandleSmartPointer)
template <class Interface>
class BSPointerHandleSmartPointer
{
public:
    Projectile* get() const { return pObject; }
    Projectile* operator->() const { return pObject; }

    Projectile* pObject;
};

typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager> > ProjectilePointer;

bool Projectile_Manager_IsProjectileCellAttached(const ProjectilePointer& arspProjectile);   // Projectile::Manager::IsProjectileCellAttached

namespace VATSMenuPrivate
{
    bool IsValidVATSTarget(const BSPointerHandle<TESObjectREFR>& arhTarget, bool abCheckDistance);
}

// The user lambda of VATSMenu.cpp: notes whether a projectile is a valid VATS target.
struct ValidTargetProjectileLambda
{
    BSContainer::ForEachResult operator()(ProjectilePointer& arspProjectile) const
    {
        if (arspProjectile.get() && arspProjectile->unresolved_vfunc_199())
            rbFound = VATSMenuPrivate::IsValidVATSTarget(arspProjectile->GetHandle(), true);
        return rbFound ? BSContainer::Stop : BSContainer::Continue;
    }

    bool& rbFound;
};

// Passes the projectiles of attached cells to the user lambda.
class lambda_95bba1a93511a131db6e19e31bfe92c0
{
public:
    BSContainer::ForEachResult operator()(ProjectilePointer& arspProjectile)
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        if (Projectile_Manager_IsProjectileCellAttached(arspProjectile))
            eResult = rFunctor(arspProjectile);
        return eResult;
    }

    const ValidTargetProjectileLambda& rFunctor;
};

// Visits the elements until the functor stops.
// src: PC_PDB_2019 0x140be1ac0
template <class T, class Allocator>
template <class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(F& functor)
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    for (iterator it = begin(), itEnd = end(); it != itEnd; ++it)
    {
        eResult = functor(*it);
        if (eResult != BSContainer::Continue)
            break;
    }
    return eResult;
}

template BSContainer::ForEachResult BSTArray<ProjectilePointer>::ForEach<lambda_95bba1a93511a131db6e19e31bfe92c0>(lambda_95bba1a93511a131db6e19e31bfe92c0& functor);
}   // namespace ns_BSTArray_ForEach_lambda_95bba1a9

// @f4 0x140be1b90  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_b157552f {
// Heap block with room for N bytes of elements inside the array itself (bit 31 of capacity).  src: RTTI
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    union {
        void* heap;
        char local[N];
    };

    void* GetData() { return (capacity & 0x80000000) ? local : heap; }
};

struct KeyedEntry {
    const void* key;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
};

struct KeyedEntryArray : BSTSmallArrayHeapAllocator<3 * sizeof(KeyedEntry)>, BSTArrayBase {
    KeyedEntry& operator[](uint32_t index) { return static_cast<KeyedEntry*>(GetData())[index]; }
};

// Stops at the first group holding an entry with the key.
struct FindKeyVisitor {
    const void* key;
    bool* found;

    int operator()(KeyedEntryArray& group) const
    {
        for (uint32_t i = 0; !*found && i < group.size; ++i)
            *found = group[i].key == key;
        return !*found;
    }
};

struct KeyedEntryGroups : BSTSmallArrayHeapAllocator<16 * sizeof(KeyedEntryArray)>, BSTArrayBase {
    KeyedEntryArray* begin() { return size == 0 ? 0 : static_cast<KeyedEntryArray*>(GetData()); }
    KeyedEntryArray* end() { return size == 0 ? 0 : static_cast<KeyedEntryArray*>(GetData()) + size; }

    int BSTArray_ForEach_lambda_b157552f(FindKeyVisitor& visitor);
};

int KeyedEntryGroups::BSTArray_ForEach_lambda_b157552f(FindKeyVisitor& functor)
{
    int result = 1;
    for (KeyedEntryArray& group : *this) {
        result = functor(group);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_b157552f

// @f4 0x140be1c70  bscore/BSTArray.h:700
struct InventoryEntry {
    uint64_t data[4];
};

struct InventoryVisitor {
    int VATSMenu_lambda_cd0547c1_operator_call(InventoryEntry* entry);
};

struct InventoryEntries {
    InventoryEntry* entries;
    uint64_t allocation;
    uint32_t count;

    InventoryEntry* GetIterator(uint32_t index)
    {
        InventoryEntry* iterator = 0;
        if (count)
            iterator = entries + index;
        return iterator;
    }

    int BSTArray_ForEach_lambda_cd0547c1(InventoryVisitor& visitor);
};

int InventoryEntries::BSTArray_ForEach_lambda_cd0547c1(InventoryVisitor& visitor)
{
    int result = 1;
    InventoryEntry* entry = GetIterator(0);
    InventoryEntry* end = GetIterator(count);
    while (entry != end) {
        result = visitor.VATSMenu_lambda_cd0547c1_operator_call(entry);
        if (result != 1)
            break;
        ++entry;
    }
    return result;
}

// @f4 0x140be1ce0  bscore/BSTArray.h:712
namespace ns_BSTArray_ForEach_lambda_d574a3c9 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int VATSMenu_lambda_d574a3c9_operator_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_ForEach_lambda_d574a3c9(ElementList* list, void* functor)
{
    int result = 1;
    for (void*& element : *list) {
        result = VATSMenu_lambda_d574a3c9_operator_call(functor, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_d574a3c9

// @f4 0x140be1d50  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_PartInfo {
// src: RTTI
struct Inner
{
    char pad0[0x88];
    void* m_a88;
    void* m_a90;
};

struct Elem
{
    char pad0[0x10];
    Inner* m_inner;
    char pad1[0x20];
};

struct Container
{
    unsigned int m_flags;
    char pad0[4];
    union
    {
        Elem* m_data;
        char m_inline[0x38];
    };
    char pad1[0x388 - 0x40];
    unsigned int m_count;
};

void VatsEffectTarget_CreateOcclusionQueries(Inner* inner);
void TaskQueueInterface_QueueVATSOcclusionQuery(void* owner, Inner** slot);
void VATSMenuPrivate_PartInfo_IssueRaycast(Elem* elem);

extern "C" void* TaskQueueInterface_pInstance;

static Elem* Begin(Container* self)
{
    if (self->m_count == 0)
        return 0;
    return (self->m_flags & 0x80000000) ? (Elem*)self->m_inline : self->m_data;
}

static Elem* End(Container* self)
{
    if (self->m_count == 0)
        return 0;
    Elem* base = (self->m_flags & 0x80000000) ? (Elem*)self->m_inline : self->m_data;
    return base + self->m_count;
}

int BSTArray_ForEach_PartInfo(Container* self)
{
    Elem* elem = Begin(self);
    Elem* stop = End(self);
    for (; elem != stop; ++elem)
    {
        Inner*& slot = elem->m_inner;
        if (slot->m_a88 == 0 && slot->m_a90 == 0)
        {
            VatsEffectTarget_CreateOcclusionQueries(slot);
            TaskQueueInterface_QueueVATSOcclusionQuery(TaskQueueInterface_pInstance, &slot);
        }
        VATSMenuPrivate_PartInfo_IssueRaycast(elem);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_PartInfo

// @f4 0x140be1e00  game/ai/combat/VATS.h:178
namespace ns_VATS_ForEachCommand_lambda_d574a3c9 {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t arg);
void BSTArray_ForEach_lambda_d574a3c9(void* sub, void* arg);
}

struct AutoLock {
    BSSpinLock* lock;
    AutoLock(BSSpinLock* l) : lock(l) { BSSpinLock_Lock(l, 0); }
    ~AutoLock() {
        if (lock) {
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
    }
};

struct LockedUpdater {
    uint8_t pad00[0x28];
    uint8_t sub[0xa8];
    BSSpinLock lock;

    void UpdateMember(void* arg);
};

// Acquires member spin-lock and updates subobject via BSTArray_ForEach_lambda_d574a3c9.
// src: reasoned name
void LockedUpdater::UpdateMember(void* arFunc) {
    AutoLock guard(&lock);
    BSTArray_ForEach_lambda_d574a3c9(sub, arFunc);
}
}   // namespace ns_VATS_ForEachCommand_lambda_d574a3c9

// @f4 0x140be1e70  shared/tesforms/character/BGSBodyPartData.h:75
namespace ns_BGSBodyPartData_ForEachPart_lambda_eef387d6 {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager*, int*) throw();
extern void MemoryManager_Deallocate(MemoryManager*, void*, bool) throw();
extern void* operator_new(unsigned __int64 aSize) throw();


class VatsEffectTarget {
public:
    VatsEffectTarget(NiAVObject* object) throw();
    ~VatsEffectTarget() throw();
    void HighlightPart(unsigned auiPart) throw();
    void AddTargetObject(const NiPointer<NiAVObject>& aspObj) throw();
    long DecRef() { return _InterlockedDecrement(&refCount); }
    long IncRef() { return _InterlockedIncrement(&refCount); }
    static void* operator new(size_t size) { return operator_new(size); }
    static void operator delete(void* object) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
    }
    long refCount;
    char pad[0xa8 - 4];
};

template <class T>
class BSTSmartPointer {
public:
    T* ptr;
    BSTSmartPointer() : ptr(0) {}
    __forceinline BSTSmartPointer(T* p) : ptr(p) {
        if (ptr)
            ptr->IncRef();
    }
    __forceinline ~BSTSmartPointer() {
        if (ptr && ptr->DecRef() == 0)
            delete ptr;
    }
    __forceinline BSTSmartPointer& operator=(const BSTSmartPointer& rhs) {
        if (rhs.ptr != ptr) {
            T* old = ptr;
            if (rhs.ptr)
                rhs.ptr->IncRef();
            ptr = rhs.ptr;
            if (old && old->DecRef() == 0)
                delete old;
        }
        return *this;
    }
    T* operator->() const { return ptr; }
    operator bool() const { return ptr != 0; }
};

class BGSBodyPart;

template <unsigned N>
class BSTSmallArrayHeapAllocator {
public:
    unsigned capacityAndLocalFlag;
    union {
        void* heapStorage;
        unsigned char localStorage[N];
    };
    void* QBuffer() { return (capacityAndLocalFlag & 0x80000000u) ? (void*)localStorage : heapStorage; }
};

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
public:
    T& operator[](unsigned i) { return static_cast<T*>(this->QBuffer())[i]; }
    unsigned QSize() const { return size; }
    bool empty() const { return size == 0; }
};

struct PartInfo {
    const BGSBodyPart* pPart;
    NiPointer<NiAVObject> spPartObj;
    BSTSmartPointer<VatsEffectTarget> spVatsEffectTarget;
    unsigned char rest[0x38 - 0x18];
};
typedef BSTArray<PartInfo, BSTSmallArrayHeapAllocator<896> > PartInfoArray;
extern unsigned BSTArray_Add_BGSBodyPart(PartInfoArray* self, const BGSBodyPart* aP0, NiAVObject* aP1) throw();
extern unsigned Find_BGSLocalizedString(PartInfoArray* self, const void* aKey, unsigned aStart, unsigned char* apOut) throw();


struct ActorValueInfo {
    char pad0[0x170];
    int eAVType;
};

class BGSBodyPart {
public:
    char pad0[8];
    BSFixedString name;
    char pad1[0x40 - 0x10];
    char key[0x100 - 0x40];
    ActorValueInfo* pData;
    char pad2[0x115 - 0x108];
    unsigned char eLimb;
    char pad3[0x120 - 0x116];
    unsigned char uiPart;
};

class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData() throw();
    long refCount;
};
class BGSObjectInstance {
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData) throw();
    ~BGSObjectInstance() {
        TBO_InstanceData* p = inst;
        if (p && _InterlockedDecrement(&p->refCount) == 0)
            delete p;
    }
    TESForm* object;
    TBO_InstanceData* inst;
};
template <class T>
class BGSObjectInstanceT : public BGSObjectInstance {
public:
    BGSObjectInstanceT(T* apObject, TBO_InstanceData* apInstanceData) : BGSObjectInstance((TESForm*)apObject, apInstanceData) {}
};
class BGSEquipIndex {
public:
        unsigned index;
};
namespace BGSBodyPartDefs {
enum LIMB_ENUM {
};
}

class Actor : public TESObjectREFR {
public:
    BGSEquipIndex GetWeaponEquipIndex(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon) const throw();
};

class VATSMenu {
public:
    char pad0[0x250];
    BSTArray<unsigned char, BSTSmallArrayHeapAllocator<176> > partEnabled;
    PartInfoArray partInfos;
    char pad1[0x15cf - 0x310 - sizeof(PartInfoArray)];
    bool bFlag;
};

struct lambda_eef387d645cbda73c6cac67e00eaf5b4 {
    VATSMenu* menu;
    const bool* pbFlag;
    Actor** ppActor;
    NiPointer<NiAVObject>* pspRoot;

    __forceinline void operator()(BGSBodyPart& arPart) const {
        if (!menu->partEnabled[arPart.eLimb])
            return;
        if (!arPart.name.QLength())
            return;
        if ((!arPart.pData || arPart.pData->eAVType != 5) && !*pbFlag)
            return;
        if ((*ppActor)->GetDismembered((BGSBodyPartDefs::LIMB_ENUM)arPart.eLimb))
            return;
        bool bEquipped = arPart.eLimb == 0x11 ?
            (*ppActor)->GetWeaponEquipIndex(BGSObjectInstanceT<TESObjectWEAP>(0, 0)).index != 0xffffffffu : true;
        if (!bEquipped)
            return;
        unsigned uiIndex;
        if (menu->bFlag || *pbFlag) {
            uiIndex = menu->partInfos.empty() ? 0xffffffffu : 0;
        } else {
            unsigned char uiOut;
            uiIndex = Find_BGSLocalizedString(&menu->partInfos, arPart.key, 0, &uiOut);
        }
        if (uiIndex < 0xffffffffu && menu->partInfos[uiIndex].spVatsEffectTarget) {
            menu->partInfos[uiIndex].spVatsEffectTarget->HighlightPart(arPart.uiPart);
            return;
        }
        NiAVObject* pObj = BSUtilities::GetObjectByName(*pspRoot, arPart.name, true, true);
        if (!pObj)
            return;
        unsigned uiNew = BSTArray_Add_BGSBodyPart(&menu->partInfos, &arPart, pObj);
        BSTSmartPointer<VatsEffectTarget> spTarget(new VatsEffectTarget(0));
        spTarget->HighlightPart((menu->partInfos[uiNew].pPart)->uiPart);
        spTarget->AddTargetObject(*pspRoot);
        menu->partInfos[uiNew].spVatsEffectTarget = spTarget;
    }
};

class BGSBodyPartData {
public:
    char pad0[0x58];
    BGSBodyPart* pPartArray[26];
    template <class F> void ForEachPart(const F& arFunctor);
};

template <class F>
// src: PC_PDB_2019 0x140be1e70
void BGSBodyPartData::ForEachPart(const F& arFunctor) {
    for (unsigned i = 0; i < 26; ++i) {
        BGSBodyPart* pPart = pPartArray[i];
        if (pPart)
            arFunctor(*pPart);
    }
}

template void BGSBodyPartData::ForEachPart<lambda_eef387d645cbda73c6cac67e00eaf5b4>(const lambda_eef387d645cbda73c6cac67e00eaf5b4&);
}   // namespace ns_BGSBodyPartData_ForEachPart_lambda_eef387d6

// @f4 0x140be2300  game/interface/InventoryUserUIInterface.h:406
namespace ns_InventoryUserUIUtils_ForEachResistance_lambda_dee02a39 {
// src: PDB 1.10.155 - ActorValueOwner virtual interface
class ActorValueOwner {
public:
    virtual void unk00();
    virtual float GetActorValue(void* pResistance);
};

// src: reasoned - actor layout around its value owner
struct Actor {
    uint64_t pad[0x58 / 8];
    ActorValueOwner actorValueOwner;
};

// src: PDB 1.10.155 - BGSDefaultObject::pForm

// src: PDB 1.10.155 - resistance accumulator slot
struct ResistanceEntry {
    float value;                 // +0x00
    uint8_t flag;                // +0x04
};

// src: reasoned - owner of the resistance accumulator buffer
struct ResistanceBuffer {
    uint64_t pad;
    ResistanceEntry* entries;    // +0x08
};

// src: PDB 1.10.155 - resistance lookup entry
struct ResistancePositionMap {
    void* pResistance;           // +0x00
    BGSDefaultObject* pImmunityPerk; // +0x08
    uint32_t uiPosition;         // +0x10
};

// src: reasoned - the lambda captured by InventoryUserUIUtils::ForEachResistance
struct ResistanceFunctor {
    void* resistanceOrderToType; // +0x00
    ResistanceBuffer* resistances; // +0x08
    Actor** ptargetActor;        // +0x10
};

extern "C" uint32_t InventoryUserUIUtils_GetNumResistances();
extern "C" ResistancePositionMap* InventoryUserUIUtils_GetResistance(uint32_t index);
extern "C" void AddUnique_unsigned_int_BSScrapArrayAllocator(void* array, uint32_t* value);
extern "C" uint8_t Actor_GetPerkRank(Actor* actor, void* perk);

// src: PC_PDB_2019 0x140be2300
void InventoryUserUIUtils_ForEachResistance_lambda_dee02a39(ResistanceFunctor* arFunctor)
{
    for (uint32_t index = 0; index < InventoryUserUIUtils_GetNumResistances(); ++index) {
        ResistancePositionMap* resistance = InventoryUserUIUtils_GetResistance(index);
        if (resistance == nullptr || resistance->pResistance == nullptr)
            continue;

        AddUnique_unsigned_int_BSScrapArrayAllocator(arFunctor->resistanceOrderToType, &resistance->uiPosition);

        uint64_t slot = resistance->uiPosition;
        ResistanceEntry* entries = arFunctor->resistances->entries;
        entries[slot].value += (*arFunctor->ptargetActor)->actorValueOwner.GetActorValue(resistance->pResistance);

        BGSDefaultObject* immunityPerk = resistance->pImmunityPerk;
        if (immunityPerk != nullptr && immunityPerk->pForm != nullptr) {
            uint64_t flagSlot = resistance->uiPosition;
            ResistanceEntry* flagEntries = arFunctor->resistances->entries;
            flagEntries[flagSlot].flag = Actor_GetPerkRank(*arFunctor->ptargetActor, immunityPerk->pForm) != 0;
        }
    }
}
}   // namespace ns_InventoryUserUIUtils_ForEachResistance_lambda_dee02a39

// @f4 0x140be23e0  game/ai/ProcessLists.h:423
namespace ns_ProcessLists_ForHighProcessArray_lambda_7290c9d2 {
struct ProcessLists
{
    uint8_t unknown000[0x40];
    uint32_t* HighActorHandleArray_pBuffer;
    uint8_t unknown048[0x8];
    uint32_t HighActorHandleArray_iSize;
    void ForHighProcessArray(uint8_t** result);
};

bool VATSMenuPrivate_IsValidVATSTarget_Actor(const uint32_t* item, bool flag);

void ProcessLists::ForHighProcessArray(uint8_t** aVisitor)
{
    bool keepGoing = true;
    for (uint32_t index = 0; index < HighActorHandleArray_iSize && keepGoing; ++index)
    {
        uint32_t item = HighActorHandleArray_pBuffer[index];
        **aVisitor = VATSMenuPrivate_IsValidVATSTarget_Actor(&item, true);
        keepGoing = **aVisitor == 0;
    }
}
}   // namespace ns_ProcessLists_ForHighProcessArray_lambda_7290c9d2

// @f4 0x140be24d0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_BSTTuple_TESObjectREFR_BGSBodyPart_ArrayEqualFunctor {
// Allocator block at the front of a scrap-backed BSTArray.
struct VatsScrapAllocator {
    void* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// One VATS target entry: the referring object and its body part.
struct VatsTarget {
    void* referrer;
    void* bodyPart;
};

// Scrap-backed array of VATS targets; the shared base supplies the element count.
struct VatsTargetArray : VatsScrapAllocator, BSTArrayBase {
};

// IsInArray<VatsTarget>  // src: PDB 1.10.155
bool IsInArray_BSTTuple_TESObjectREFR_BGSBodyPart_ArrayEqualFunctor(VatsTargetArray* arArray, VatsTarget* arValue, void* arFunctor)
{
    uint32_t iSize = arArray->size;
    int foundIndex = -1;
    uint32_t index = 0;

    (void)arFunctor;

    if (iSize == 0)
        goto done;
    size_t byteOffset = 0;
scan:
    if (foundIndex != -1)
        goto done;
    if (*(void**)((char*)arArray->pBuffer + byteOffset) == arValue->referrer &&
        *(void**)((char*)arArray->pBuffer + byteOffset + 8) == arValue->bodyPart)
        foundIndex = (int)index;
    ++index;
    byteOffset += sizeof(VatsTarget);
    if (index < iSize)
        goto scan;
done:
    return foundIndex != -1;
}
}   // namespace ns_IsInArray_BSTTuple_TESObjectREFR_BGSBodyPart_ArrayEqualFunctor

// @f4 0x140be2530  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTTuple_TESObjectREFR_BGSBodyPart_BSScrapArrayAllocator {
struct Entry
{
    uint64_t first;
    uint64_t second;
};

struct SearchArray
{
    uint8_t unknown000[0x8];
    Entry* entries;
    uint8_t unknown010[0x8];
    uint32_t count;
};

bool IsInArray_BSTTuple_TESObjectREFR_BGSBodyPart_BSScrapArrayAllocator(SearchArray* arArray, Entry* arValue)
{
    uint32_t count = arArray->count;
    int found = -1;
    uint32_t index = 0;
    if (count != 0)
    {
        do
        {
            if (found != -1)
                break;
            if (arArray->entries[index].first == arValue->first &&
                arArray->entries[index].second == arValue->second)
                found = (int)index;
            ++index;
        } while (index < count);
    }
    return found != -1;
}
}   // namespace ns_IsInArray_BSTTuple_TESObjectREFR_BGSBodyPart_BSScrapArrayAllocator

// @f4 0x140be2590  bscore/bstarrayalg.h:305
namespace ns_IsInArray_NiPointer_TESObjectREFR_ArrayEqualFunctor {
// Private type for IsInArray_NiPointer_TESObjectREFR_ArrayEqualFunctor (shared headers do not define it yet — Q5 debt).
struct PointerArray {
    void** items;              // 0x000
    char pad0008[8];
    unsigned int count;        // 0x010
};

// True when one of the array's entries equals the referenced candidate;
// reports the first index in found.
bool IsInArray_NiPointer_TESObjectREFR_ArrayEqualFunctor(PointerArray* arArray, void* const* arValue)
{
    int found = -1;

    for (unsigned int i = 0; i < arArray->count; ++i) {
        if (found != -1) {
            break;
        }
        if (arArray->items[i] == *arValue) {
            found = i;
        }
    }

    return found != -1;
}
}   // namespace ns_IsInArray_NiPointer_TESObjectREFR_ArrayEqualFunctor

// @f4 0x140be25f0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_NiPointer_TESObjectREFR {
// The same machine code as IsInArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*,ArrayEqualFunctor<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTEventSink<MovementMessageUpdateRequestImmediate>*>,BSTArrayHeapAllocator,BSTEventSink<MovementMessageUpdateRequestImmediate>*>(BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTArrayHeapAllocator>&,BSTEventSink<MovementMessageUpdateRequestImmediate>*&,ArrayEqualFunctor<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTEventSink<MovementMessageUpdateRequestImmediate>*>&) (0x14001d910); the declarations below are named after that copy's types.

struct BSTEventSinkMovementMessageUpdateRequestImmediate;  // BSTEventSink<MovementMessageUpdateRequestImmediate>

// BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*, BSTArrayHeapAllocator>
struct BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<MovementMessageUpdateRequestImmediate>*, BSTEventSink<MovementMessageUpdateRequestImmediate>*>: tells whether two items are the same.
struct BSTEventSinkMovementMessageUpdateRequestImmediateEqualFunctor {
    bool operator()(const BSTEventSinkMovementMessageUpdateRequestImmediate* a, const BSTEventSinkMovementMessageUpdateRequestImmediate* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_NiPointer_TESObjectREFR(BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray& arArray, BSTEventSinkMovementMessageUpdateRequestImmediate*& arValue, BSTEventSinkMovementMessageUpdateRequestImmediateEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkMovementMessageUpdateRequestImmediate**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_NiPointer_TESObjectREFR

// @f4 0x140be2650  bscore/BSTGlobalEvent.h:86
namespace ns_BSTGlobalEvent_Notify_ShowingVATSCritAnim {
struct Manager {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager* BSTSingletonSDMBase_pinstanceS_EventSource_ShowingVATSCritAnim;
extern Source* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ShowingVATSCritAnim[];
Manager* BSTGlobalEvent_EventSource_ShowingVATSCritAnim_ctor(void* storage, void* source);
void BSTEventSource_ShowingVATSCritAnim_Notify(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_Notify_ShowingVATSCritAnim(void* arEvent)
{
    Manager* manager = BSTSingletonSDMBase_pinstanceS_EventSource_ShowingVATSCritAnim;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_ShowingVATSCritAnim_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ShowingVATSCritAnim, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->data);
        BSTSingletonSDMBase_pinstanceS_EventSource_ShowingVATSCritAnim = manager;
    }
    BSTEventSource_ShowingVATSCritAnim_Notify(manager->items, arEvent);
}
}   // namespace ns_BSTGlobalEvent_Notify_ShowingVATSCritAnim

// @f4 0x140be26a0  bscore/BSTGlobalEvent.h:86
namespace ns_BSTGlobalEvent_Notify_VATSCommandTargetEvent {
struct Manager {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager* BSTSingletonSDMBase_pinstanceS_EventSource_VATSCommandTargetEvent;
extern Source* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_VATSCommandTargetEvent[];
Manager* BSTGlobalEvent_EventSource_VATSCommandTargetEvent_ctor(void* storage, void* source);
void BSTEventSource_VATSCommandTargetEvent_Notify(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_Notify_VATSCommandTargetEvent(void* arEvent)
{
    Manager* manager = BSTSingletonSDMBase_pinstanceS_EventSource_VATSCommandTargetEvent;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_VATSCommandTargetEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_VATSCommandTargetEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->data);
        BSTSingletonSDMBase_pinstanceS_EventSource_VATSCommandTargetEvent = manager;
    }
    BSTEventSource_VATSCommandTargetEvent_Notify(manager->items, arEvent);
}
}   // namespace ns_BSTGlobalEvent_Notify_VATSCommandTargetEvent

// @f4 0x140be26f0  bscore/BSTGlobalEvent.h:86
namespace ns_BSTGlobalEvent_Notify_VATSForcedEnemyHealthPercentEvent {
struct Manager {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager* BSTSingletonSDMBase_pinstanceS_EventSource_VATSForcedEnemyHealthPercentEvent;
extern Source* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_VATSForcedEnemyHealthPercentEvent[];
Manager* BSTGlobalEvent_EventSource_VATSForcedEnemyHealthPercentEvent_ctor(void* storage, void* source);
void BSTEventSource_VATSForcedEnemyHealthPercentEvent_Notify(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_Notify_VATSForcedEnemyHealthPercentEvent(void* arEvent)
{
    Manager* manager = BSTSingletonSDMBase_pinstanceS_EventSource_VATSForcedEnemyHealthPercentEvent;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_VATSForcedEnemyHealthPercentEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_VATSForcedEnemyHealthPercentEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->data);
        BSTSingletonSDMBase_pinstanceS_EventSource_VATSForcedEnemyHealthPercentEvent = manager;
    }
    BSTEventSource_VATSForcedEnemyHealthPercentEvent_Notify(manager->items, arEvent);
}
}   // namespace ns_BSTGlobalEvent_Notify_VATSForcedEnemyHealthPercentEvent

// @f4 0x140be2760  bscore/bstarrayalg.inl:99
namespace ns_QuickSort_unsigned_int_lambda_3cc52c5b_BSScrapArrayAllocator {
uint32_t ArrayPartitionRecursive_lambda_3cc52c5b(SortList* list, void* context, uint32_t low, uint32_t high);
void ArrayQuickSortRecursive_lambda_3cc52c5b(SortList* list, void* context, uint32_t low, uint32_t high);

// Sorts a counted list by partitioning once and then sorting each side.
void QuickSort_unsigned_int_lambda_3cc52c5b_BSScrapArrayAllocator(SortList* arArray, void* arFunctor)
{
    uint32_t count = arArray->count;
    if (count > 1)
    {
        uint32_t last = count - 1;
        if (last != 0)
        {
            uint32_t pivot = ArrayPartitionRecursive_lambda_3cc52c5b(arArray, arFunctor, 0, last);
            if (pivot != 0)
                ArrayQuickSortRecursive_lambda_3cc52c5b(arArray, arFunctor, 0, pivot - 1);
            if (pivot < arArray->count - 1)
                ArrayQuickSortRecursive_lambda_3cc52c5b(arArray, arFunctor, pivot + 1, last);
        }
    }
}
}   // namespace ns_QuickSort_unsigned_int_lambda_3cc52c5b_BSScrapArrayAllocator

// @f4 0x140be27e0  bscore/bstarrayalg.inl:99
namespace ns_QuickSort_VATSMenuPrivate {
uint32_t ArrayPartitionRecursive_VATSMenuPrivate(CountedList* list, void* key, uint32_t first, uint32_t last);
void ArrayQuickSortRecursive_VATSMenuPrivate(CountedList* list, void* key, uint32_t first, uint32_t last);

void QuickSort_VATSMenuPrivate(CountedList* arArray, void* arFunctor) {
    uint32_t count = arArray->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = ArrayPartitionRecursive_VATSMenuPrivate(arArray, arFunctor, 0, last);
            if (found != 0) {
                ArrayQuickSortRecursive_VATSMenuPrivate(arArray, arFunctor, 0, found - 1);
            }
            if (found < arArray->count - 1) {
                ArrayQuickSortRecursive_VATSMenuPrivate(arArray, arFunctor, found + 1, last);
            }
        }
    }
}
}   // namespace ns_QuickSort_VATSMenuPrivate

// @f4 0x140be28b0  bsmenu/components/BSGFxDisplayObject.h:169
namespace ns_BSGFxDisplayObjectScopedUpdate_SetAlpha_BSTSmallArray {
struct UpdateTarget;

// A small array of pointers: sixteen kept inline (flag bit 31), more on the heap.
struct SmallPointerArray
{
	unsigned int m_capacityAndFlags;
	unsigned int m_pad04;
	union
	{
		UpdateTarget** m_heap;
		UpdateTarget* m_inline[16];
	};
	unsigned int m_size;

	UpdateTarget** data() { return (m_capacityAndFlags & 0x80000000) ? m_inline : m_heap; }
	UpdateTarget** begin() { return m_size == 0 ? 0 : data(); }
	UpdateTarget** end() { return m_size ? data() + m_size : 0; }
};

// A visitor built on the stack for each element.
struct TargetUpdater
{
	unsigned long long m_state[58];

	void BSGFxDisplayObjectScopedUpdate_ctor(UpdateTarget* a_target);
	void BSGFxDisplayObjectScopedUpdate_SetAlpha(float a_delta);
	void BSGFxDisplayObjectScopedUpdate_dtor();
};

struct TargetList
{
	SmallPointerArray m_targets;

	void BSGFxDisplayObjectScopedUpdate_SetAlpha_BSTSmallArray(float a_delta);
};

void TargetList::BSGFxDisplayObjectScopedUpdate_SetAlpha_BSTSmallArray(float alpha)
{
	for (UpdateTarget* target : m_targets)
	{
		TargetUpdater DisplayInfoUpdater;
		DisplayInfoUpdater.BSGFxDisplayObjectScopedUpdate_ctor(target);
		DisplayInfoUpdater.BSGFxDisplayObjectScopedUpdate_SetAlpha(alpha);
		DisplayInfoUpdater.BSGFxDisplayObjectScopedUpdate_dtor();
	}
}
}   // namespace ns_BSGFxDisplayObjectScopedUpdate_SetAlpha_BSTSmallArray

// @f4 0x140be2a90  bscore/BSScrapArray.inl:48
namespace ns_BSScrapArray_BSTTuple_float_bool_ctor {
void BSTArray_BSTTuple_float_bool_BSScrapArrayAllocator_ctor(void* apThis);

void* BSScrapArray_BSTTuple_float_bool_ctor(void* apThis)
{
	BSTArray_BSTTuple_float_bool_BSScrapArrayAllocator_ctor(apThis);
	return apThis;
}
}   // namespace ns_BSScrapArray_BSTTuple_float_bool_ctor

// @f4 0x140be2ab0  bscore/BSScrapArray.inl:35
namespace ns_BSScrapArray_BSTTuple_TESObjectREFR_BGSBodyPart_ctor {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<BSTTuple<TESObjectREFR*,BGSBodyPart*>>: a BSTArray<BSTTuple<TESObjectREFR*,BGSBodyPart*>, BSScrapArrayAllocator>.
class BSTTupleTESObjectREFRBGSBodyPartScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    BSTTupleTESObjectREFRBGSBodyPartScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSTTupleTESObjectREFRBGSBodyPartScrapArray* BSTTupleTESObjectREFRBGSBodyPartScrapArray::BSScrapArray(uint32_t auiReserveSize)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, auiReserveSize, 16  /* sizeof(BSTTuple<TESObjectREFR*,BGSBodyPart*>) */);
    return this;
}
}   // namespace ns_BSScrapArray_BSTTuple_TESObjectREFR_BGSBodyPart_ctor

// @f4 0x140be2b20  bscore/BSTArray.inl:43
namespace ns_BSTArray_float_BSTSmallArrayHeapAllocator_64_ctor {
void BSTArrayBase_ctor(void*);

void* BSTArray_float_BSTSmallArrayHeapAllocator_64_ctor(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x48);
    return apArg1;
}
}   // namespace ns_BSTArray_float_BSTSmallArrayHeapAllocator_64_ctor

// @f4 0x140be2b50  bscore/BSTArray.inl:72
namespace ns_BSTArray_BSTTuple_float_bool_BSScrapArrayAllocator_ctor {
void BSTArrayBase_ctor(BSTArrayBase* base);
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSTArray of 8-byte items on the scrap heap.
struct ScrapPointerArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    ScrapPointerArray* BSTArray_BSTTuple_float_bool_BSScrapArrayAllocator_ctor(uint32_t capacity, uint32_t count);
};

ScrapPointerArray* ScrapPointerArray::BSTArray_BSTTuple_float_bool_BSScrapArrayAllocator_ctor(uint32_t aiReserveSize, uint32_t aiInitialSize)
{
    allocator.heap = 0;
    allocator.data = 0;
    allocator.capacity = 0;
    BSTArrayBase_ctor(&base);
    base.size = 0;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    if (BSTArrayBase_InitialReserve(&base, functor, aiReserveSize > aiInitialSize ? aiReserveSize : aiInitialSize, 8) && aiInitialSize != 0) {
        base.size = aiInitialSize;
    }
    return this;
}
}   // namespace ns_BSTArray_BSTTuple_float_bool_BSScrapArrayAllocator_ctor

// @f4 0x140be2be0  bscore/BSTArray.inl:56
namespace ns_BSTArray_BSTTuple_TESObjectREFR_BGSBodyPart_BSScrapArrayAllocator_ctor {
void BSTArrayBase_ctor(char*);
void BSTArrayBase_InitialReserve(char*, void*, uint32_t, uint32_t);
extern char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* BSTArray_BSTTuple_TESObjectREFR_BGSBodyPart_BSScrapArrayAllocator_ctor(char* self, uint32_t aiReserveSize)
{
    struct Local20 {
        char* f0;
        char* f8;
    };
    Local20 out1;
    *reinterpret_cast<char**>(((self + 0x18) - 0x18)) = 0;
    *reinterpret_cast<char**>(((self + 0x18) - 0x10)) = 0;
    *reinterpret_cast<uint32_t*>(((self + 0x18) - 0x8)) = 0;
    BSTArrayBase_ctor((self + 0x18));
    out1.f0 = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    out1.f8 = self;
    BSTArrayBase_InitialReserve((self + 0x18), &out1, aiReserveSize, 0x10);
    return self;
}
}   // namespace ns_BSTArray_BSTTuple_TESObjectREFR_BGSBodyPart_BSScrapArrayAllocator_ctor

// @f4 0x140be2c50  bscore/BSTArray.inl:102
namespace ns_BSTArray_VATSMenuPrivate_ActionInfo_BSTSmallArrayHeapAllocator_168_ctor {
namespace ActionPoints {  // src: PDB 1.10.155
    enum Action {
        kActionNone = 0
    };
}


class BGSBodyPart;

namespace VATSMenuPrivate {
    // One entry of the VATS action list.  // src: PDB 1.10.155
    struct ActionInfo
    {
        NiPointer<TESObjectREFR> spTarget;
        const BGSBodyPart* pPart;
        NiPointer<NiAVObject> spAimObj;
        ActionPoints::Action eAction;
        unsigned int uiNumRoundsToFire;
        unsigned int uiLoadedAmmoCount;
        float fActionPointCost;
        float fChanceToHit;
        float fDamageMult;
        bool bAttackSuccess;
        bool bCritical;
    };

    // BSTSmallArrayHeapAllocator<168>: room for three ActionInfo entries.  // src: PDB 1.10.155
    struct ActionInfoArrayAllocator
    {
        struct {
            unsigned __int32 uiAllocSize : 31;
            unsigned __int32 uiUsingInternalBuffer : 1;
        } core;
        union {
            unsigned __int8 internalBytes[168];
            ActionInfo* pExternal;
        } buffer;
    };

    // BSTArray<VATSMenuPrivate::ActionInfo, BSTSmallArrayHeapAllocator<168>>  // src: PDB 1.10.155
    struct ActionInfoArray : ActionInfoArrayAllocator, BSTArrayBase
    {
    };

    // The allocator callback the shared array logic grows through.  // src: PDB 1.10.155
    struct ActionInfoArrayFunctor
    {
        const void* vftable;
        ActionInfoArray* allocator;
    };
}  // namespace VATSMenuPrivate

extern const unsigned char BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_168_vftable[];  // BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<168>> vftable
extern const unsigned char BSTArrayBase_IAllocatorFunctor_vftable[];  // BSTArrayBase::IAllocatorFunctor vftable

extern "C" void BSTArrayBase_ctor(BSTArrayBase* base);  // BSTArrayBase::BSTArrayBase
extern "C" void BSTArrayBase_InitialReserve(BSTArrayBase* base, VATSMenuPrivate::ActionInfoArrayFunctor* functor, uint32_t count, uint32_t itemSize);  // BSTArrayBase::InitialReserve
extern "C" uint32_t BSTArrayBase_AddUninitialized(BSTArrayBase* base, VATSMenuPrivate::ActionInfoArrayFunctor* functor, uint32_t capacity, uint32_t itemSize);  // BSTArrayBase::AddUninitialized

// The copy constructor of the VATS action list.  // src: reasoned
VATSMenuPrivate::ActionInfoArray* BSTArray_VATSMenuPrivate_ActionInfo_BSTSmallArrayHeapAllocator_168_ctor(VATSMenuPrivate::ActionInfoArray* self, const VATSMenuPrivate::ActionInfoArray* aCopy)
{
    self->core.uiAllocSize = 0;
    self->core.uiUsingInternalBuffer = 1;
    BSTArrayBase_ctor(self);

    VATSMenuPrivate::ActionInfoArrayFunctor functor;
    functor.vftable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_168_vftable;
    functor.allocator = self;
    BSTArrayBase_InitialReserve(self, &functor, aCopy->size, sizeof(VATSMenuPrivate::ActionInfo));

    const VATSMenuPrivate::ActionInfo* p = aCopy->size == 0 ? nullptr : (aCopy->core.uiUsingInternalBuffer ? reinterpret_cast<const VATSMenuPrivate::ActionInfo*>(aCopy->buffer.internalBytes) : aCopy->buffer.pExternal);
    const VATSMenuPrivate::ActionInfo* pEnd = aCopy->size == 0 ? nullptr : (aCopy->core.uiUsingInternalBuffer ? reinterpret_cast<const VATSMenuPrivate::ActionInfo*>(aCopy->buffer.internalBytes) : aCopy->buffer.pExternal) + aCopy->size;

    const void* pBaseVftable = BSTArrayBase_IAllocatorFunctor_vftable;
    while (p != pEnd) {
        VATSMenuPrivate::ActionInfoArrayFunctor addFunctor;
        addFunctor.vftable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_168_vftable;
        addFunctor.allocator = self;
        uint32_t index = BSTArrayBase_AddUninitialized(self, &addFunctor, self->core.uiAllocSize, sizeof(VATSMenuPrivate::ActionInfo));
        addFunctor.vftable = pBaseVftable;

        if (index != 0xFFFFFFFF) {
            VATSMenuPrivate::ActionInfo* entry = (self->core.uiUsingInternalBuffer ? reinterpret_cast<VATSMenuPrivate::ActionInfo*>(self->buffer.internalBytes) : self->buffer.pExternal) + index;
            if (entry != nullptr)
                new (entry) VATSMenuPrivate::ActionInfo(*p);
        }
        ++p;
    }
    return self;
}
}   // namespace ns_BSTArray_VATSMenuPrivate_ActionInfo_BSTSmallArrayHeapAllocator_168_ctor

// @f4 0x140be2e00  bscore/BSTArray.inl:43
void BSTArrayBase_ctor(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* BSTArray_VATSMenuPrivate_ActionInfo_BSTSmallArrayHeapAllocator_168_ctor_2(char* self)
{
    *reinterpret_cast<uint32_t*>(self) = 0x80000000;
    BSTArrayBase_ctor((self + 0xB0));
    return self;
}

// @f4 0x140be2e30  bscore/BSTArray.inl:43
namespace ns_BSTArray_VATSMenuPrivate_PotentialVATSTarget_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_VATSMenuPrivate_PotentialVATSTarget_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_VATSMenuPrivate_PotentialVATSTarget_BSTArrayHeapAllocator_ctor

// @f4 0x140be2e50  bscore/BSTArray.inl:43
namespace ns_BSTArray_VATSMenuPrivate_TargetHeading_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_VATSMenuPrivate_TargetHeading_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_VATSMenuPrivate_TargetHeading_BSTArrayHeapAllocator_ctor

// @f4 0x140be2e70  bscore/BSTArray.inl:56
namespace ns_BSTArray_ctor_ActionInfo {
void BSTArrayBase_ctor(char*);
void BSTArrayBase_InitialReserve(char*, void*, uint32_t, uint32_t);
extern char BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_2944_vftable[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* BSTArray_ctor_ActionInfo(char* self, uint32_t aiReserveSize)
{
    struct Local20 {
        char* f0;
        char* f8;
    };
    Local20 out1;
    *reinterpret_cast<uint32_t*>(self) = 0x80000000;
    BSTArrayBase_ctor((self + 0xB88));
    out1.f0 = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_2944_vftable;
    out1.f8 = self;
    BSTArrayBase_InitialReserve((self + 0xB88), &out1, aiReserveSize, 0xB8);
    return self;
}
}   // namespace ns_BSTArray_ctor_ActionInfo

// @f4 0x140be2ee0  bscore/BSTArray.inl:56
namespace ns_BSTArray_ctor_VatsMenuObj {
void BSTArrayBase_ctor(char*);
void BSTArrayBase_InitialReserve(char*, void*, uint32_t, uint32_t);
extern char BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_128_vftable[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* BSTArray_ctor_VatsMenuObj(char* self, uint32_t aiReserveSize)
{
    struct Local20 {
        char* f0;
        char* f8;
    };
    Local20 out1;
    *reinterpret_cast<uint32_t*>(self) = 0x80000000;
    BSTArrayBase_ctor((self + 0x88));
    out1.f0 = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_128_vftable;
    out1.f8 = self;
    BSTArrayBase_InitialReserve((self + 0x88), &out1, aiReserveSize, 8);
    return self;
}
}   // namespace ns_BSTArray_ctor_VatsMenuObj

// @f4 0x140be2f50  bscore/BSTArray.inl:56
namespace ns_BSTArray_VATSMenuPrivate_PartInfo_BSTSmallArrayHeapAllocator_896_ctor {
void BSTArrayBase_ctor(char*);
void BSTArrayBase_InitialReserve(char*, void*, uint32_t, uint32_t);
extern char BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_896_vftable[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* BSTArray_VATSMenuPrivate_PartInfo_BSTSmallArrayHeapAllocator_896_ctor(char* self, uint32_t aiReserveSize)
{
    struct Local20 {
        char* f0;
        char* f8;
    };
    Local20 out1;
    *reinterpret_cast<uint32_t*>(self) = 0x80000000;
    BSTArrayBase_ctor((self + 0x388));
    out1.f0 = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_896_vftable;
    out1.f8 = self;
    BSTArrayBase_InitialReserve((self + 0x388), &out1, aiReserveSize, 0x38);
    return self;
}
}   // namespace ns_BSTArray_VATSMenuPrivate_PartInfo_BSTSmallArrayHeapAllocator_896_ctor

// @f4 0x140be2fc0  bscore/BSTArray.inl:56
namespace ns_BSTArray_bool_BSTSmallArrayHeapAllocator_26_ctor {
void BSTArrayBase_ctor(char*);
void BSTArrayBase_InitialReserve(char*, void*, uint32_t, uint32_t);
extern char BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_26_vftable[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* BSTArray_bool_BSTSmallArrayHeapAllocator_26_ctor(char* self, uint32_t aiReserveSize)
{
    struct Local20 {
        char* f0;
        char* f8;
    };
    Local20 out1;
    *reinterpret_cast<uint32_t*>(self) = 0x80000000;
    BSTArrayBase_ctor((self + 0x28));
    out1.f0 = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_26_vftable;
    out1.f8 = self;
    BSTArrayBase_InitialReserve((self + 0x28), &out1, aiReserveSize, 1);
    return self;
}
}   // namespace ns_BSTArray_bool_BSTSmallArrayHeapAllocator_26_ctor

// @f4 0x140be3200  bsmenu/components/BSGFxFunctionHandler.h:88
namespace ns_BSTFunction_VATSMenuPrivate_VatsMenuObj_ctor {
extern uint8_t BSTFunction_VATSMenuPrivate_VatsMenuObj_vftable[];
void BSGFxFunctionBase_ctor(uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t *
BSTFunction_VATSMenuPrivate_VatsMenuObj_ctor(uint64_t *self,int64_t arParentObject,uint64_t *apMemberFunc,uint64_t arFuncName,
             uint64_t arFlashTarget)

{
  int64_t value1;

  value1 = arParentObject;
  if (arParentObject != 0) {
    value1 = arParentObject + 0x28;
  }
  BSGFxFunctionBase_ctor((uint64_t)(self),(uint64_t)(value1),(uint64_t)(arFuncName),(uint64_t)(arFlashTarget));
  *self = (uint64_t)BSTFunction_VATSMenuPrivate_VatsMenuObj_vftable;
  self[4] = *apMemberFunc;
  self[5] = apMemberFunc[1];
  self[6] = arParentObject;
  return self;
}
}   // namespace ns_BSTFunction_VATSMenuPrivate_VatsMenuObj_ctor

// @f4 0x140be3270  bscore/BSTSmallArray.inl:129
namespace ns_BSTSmallArray_float_16_ctor {
void BSTArrayBase_ctor(void*);

void* BSTSmallArray_float_16_ctor(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x48);
    return apArg1;
}
}   // namespace ns_BSTSmallArray_float_16_ctor

// @f4 0x140be32a0  bscore/BSTSmallArray.inl:165
namespace ns_BSTSmallArray_VATSMenuPrivate_ActionInfo_3_ctor {
void BSTArray_VATSMenuPrivate_ActionInfo_BSTSmallArrayHeapAllocator_168_ctor(void* apThis);

void* BSTSmallArray_VATSMenuPrivate_ActionInfo_3_ctor(void* apThis)
{
	BSTArray_VATSMenuPrivate_ActionInfo_BSTSmallArrayHeapAllocator_168_ctor(apThis);
	return apThis;
}
}   // namespace ns_BSTSmallArray_VATSMenuPrivate_ActionInfo_3_ctor

// @f4 0x140be32c0  bscore/BSTSmallArray.inl:129
void BSTArrayBase_ctor(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* BSTSmallArray_VATSMenuPrivate_ActionInfo_3_ctor_2(char* self)
{
    *reinterpret_cast<uint32_t*>(self) = 0x80000000;
    BSTArrayBase_ctor((self + 0xB0));
    return self;
}

// @f4 0x140be32f0  bscore/BSTSmallArray.inl:141
namespace ns_BSTSmallArray_BSTSmallArray_VATSMenuPrivate_ActionInfo_3_16_ctor {
void BSTArrayBase_ctor(char*);
void BSTArrayBase_InitialReserve(char*, void*, uint32_t, uint32_t);
extern char BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_2944_vftable[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* BSTSmallArray_BSTSmallArray_VATSMenuPrivate_ActionInfo_3_16_ctor(char* self, uint32_t auiReserveSize)
{
    struct Local20 {
        char* f0;
        char* f8;
    };
    Local20 out1;
    *reinterpret_cast<uint32_t*>(self) = 0x80000000;
    BSTArrayBase_ctor((self + 0xB88));
    out1.f0 = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_2944_vftable;
    out1.f8 = self;
    BSTArrayBase_InitialReserve((self + 0xB88), &out1, auiReserveSize, 0xB8);
    return self;
}
}   // namespace ns_BSTSmallArray_BSTSmallArray_VATSMenuPrivate_ActionInfo_3_16_ctor

// @f4 0x140be3360  bscore/BSTSmallArray.inl:141
namespace ns_BSTSmallArray_ctor_VATSMenuPrivate {
void BSTArrayBase_ctor(char*);
void BSTArrayBase_InitialReserve(char*, void*, uint32_t, uint32_t);
extern char BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_128_vftable[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* BSTSmallArray_ctor_VATSMenuPrivate(char* self, uint32_t auiReserveSize)
{
    struct Local20 {
        char* f0;
        char* f8;
    };
    Local20 out1;
    *reinterpret_cast<uint32_t*>(self) = 0x80000000;
    BSTArrayBase_ctor((self + 0x88));
    out1.f0 = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_128_vftable;
    out1.f8 = self;
    BSTArrayBase_InitialReserve((self + 0x88), &out1, auiReserveSize, 8);
    return self;
}
}   // namespace ns_BSTSmallArray_ctor_VATSMenuPrivate

// @f4 0x140be33d0  bscore/BSTSmallArray.inl:141
namespace ns_BSTSmallArray_VATSMenuPrivate_PartInfo_16_ctor {
void BSTArrayBase_ctor(char*);
void BSTArrayBase_InitialReserve(char*, void*, uint32_t, uint32_t);
extern char BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_896_vftable[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* BSTSmallArray_VATSMenuPrivate_PartInfo_16_ctor(char* self, uint32_t auiReserveSize)
{
    struct Local20 {
        char* f0;
        char* f8;
    };
    Local20 out1;
    *reinterpret_cast<uint32_t*>(self) = 0x80000000;
    BSTArrayBase_ctor((self + 0x388));
    out1.f0 = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_896_vftable;
    out1.f8 = self;
    BSTArrayBase_InitialReserve((self + 0x388), &out1, auiReserveSize, 0x38);
    return self;
}
}   // namespace ns_BSTSmallArray_VATSMenuPrivate_PartInfo_16_ctor

// @f4 0x140be3440  bscore/BSTSmallArray.inl:141
namespace ns_BSTSmallArray_bool_26_ctor {
void BSTArrayBase_ctor(char*);
void BSTArrayBase_InitialReserve(char*, void*, uint32_t, uint32_t);
extern char BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_26_vftable[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* BSTSmallArray_bool_26_ctor(char* self, uint32_t auiReserveSize)
{
    struct Local20 {
        char* f0;
        char* f8;
    };
    Local20 out1;
    *reinterpret_cast<uint32_t*>(self) = 0x80000000;
    BSTArrayBase_ctor((self + 0x28));
    out1.f0 = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_26_vftable;
    out1.f8 = self;
    BSTArrayBase_InitialReserve((self + 0x28), &out1, auiReserveSize, 1);
    return self;
}
}   // namespace ns_BSTSmallArray_bool_26_ctor

// @f4 0x140be3620  bsmenu/tmenufactory.h:39
namespace ns_TMenuFactory_VATSMenu_VATSMenuPrivate_VATSMenuName_ctor {
extern unsigned char VATSMenuPrivate_VATSMenuName[];
extern void* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern unsigned char BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer[];

void TMenuFactory_VATSMenu_VATSMenuPrivate_VATSMenuName_CreateMenu();
void* UI_ctor(void*);
void UI_RegisterMenu(void*, void*, void (*)(), void*);

void* TMenuFactory_VATSMenu_VATSMenuPrivate_VATSMenuName_ctor(void* object, void* apfStaticUpdate)
{
    if (BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer == 0) {
        BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer = UI_ctor(BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer);
    }
    UI_RegisterMenu(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer, VATSMenuPrivate_VATSMenuName, TMenuFactory_VATSMenu_VATSMenuPrivate_VATSMenuName_CreateMenu, apfStaticUpdate);
    return object;
}
}   // namespace ns_TMenuFactory_VATSMenu_VATSMenuPrivate_VATSMenuName_ctor

// @f4 0x140be3750
namespace ns_VATSMenuPrivate_ActionInfo_ctor {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* VATSMenuPrivate_ActionInfo_ctor(char* self, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg1);
    *reinterpret_cast<char**>(self) = value1;
    char* value2 = *reinterpret_cast<char**>(arg1);
    if (value2 != 0) {
        long interlockedIncrement = _InterlockedIncrement(reinterpret_cast<long*>((value2 + 0x28)));
    }
    *reinterpret_cast<char**>(self) = value2;
    char* value4 = *reinterpret_cast<char**>((arg1 + 0x8));
    *reinterpret_cast<char**>((self + 0x8)) = value4;
    char* value5 = *reinterpret_cast<char**>((arg1 + 0x10));
    *reinterpret_cast<char**>((self + 0x10)) = value5;
    char* value6 = *reinterpret_cast<char**>((arg1 + 0x10));
    if (value6 != 0) {
        long interlockedIncrement2 = _InterlockedIncrement(reinterpret_cast<long*>((value6 + 0x8)));
    }
    *reinterpret_cast<char**>((self + 0x10)) = value6;
    uint32_t value8 = *reinterpret_cast<uint32_t*>((arg1 + 0x18));
    *reinterpret_cast<uint32_t*>((self + 0x18)) = value8;
    uint32_t value9 = *reinterpret_cast<uint32_t*>((arg1 + 0x1C));
    *reinterpret_cast<uint32_t*>((self + 0x1C)) = value9;
    uint32_t value10 = *reinterpret_cast<uint32_t*>((arg1 + 0x20));
    *reinterpret_cast<uint32_t*>((self + 0x20)) = value10;
    uint32_t value11 = *reinterpret_cast<uint32_t*>((arg1 + 0x24));
    *reinterpret_cast<uint32_t*>((self + 0x24)) = value11;
    uint32_t value12 = *reinterpret_cast<uint32_t*>((arg1 + 0x28));
    *reinterpret_cast<uint32_t*>((self + 0x28)) = value12;
    uint32_t value13 = *reinterpret_cast<uint32_t*>((arg1 + 0x2C));
    *reinterpret_cast<uint32_t*>((self + 0x2C)) = value13;
    uint8_t value14 = *((arg1 + 0x30));
    *((self + 0x30)) = value14;
    uint8_t value15 = *reinterpret_cast<uint8_t*>((arg1 + 0x31));
    *((self + 0x31)) = value15;
    return self;
}
}   // namespace ns_VATSMenuPrivate_ActionInfo_ctor

// @f4 0x140be3c20  game/interface/UIMessageData.h:88
namespace ns_HUDActionPointData_ctor {
struct HUDActionPointData;

struct HUDActionPointData
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    unsigned char m18; // +0x18
    uint8_t pad19[0x7];
    int eClassType; // +0x20
    uint8_t pad24[0x4];
    unsigned int m28; // +0x28
    uint8_t pad2c[0x44];
    unsigned char m70; // +0x70
};

extern unsigned char HUDDataBase_vftable[];
extern unsigned char HUDActionPointData_vftable[];
void BSTArrayBase_ctor(void*);
void BSFixedString_ctor_char(void*, int);
void UIMessage_ctor(void*);

void* HUDActionPointData_ctor(HUDActionPointData* apArg1)
{
    UIMessage_ctor(apArg1);
    apArg1->m0 = HUDDataBase_vftable;
    BSFixedString_ctor_char(&apArg1->m18, 0);
    apArg1->eClassType = ACTION_POINT;
    (&apArg1->m0)[0] = HUDActionPointData_vftable;
    apArg1->m28 = 0x80000000;
    BSTArrayBase_ctor(&apArg1->m70);
    return apArg1;
}
}   // namespace ns_HUDActionPointData_ctor

// @f4 0x140be3cc0  game/interface/menus/VATSMenu.cpp:1045
void BSFixedString_ctor(char*);
void BSGFxDisplayObject_DisplayObjectInit_ctor(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* VATSMenuPrivate_VatsMenuObj_FXPartInfo_PartInfoInit_ctor(char* self)
{
    BSGFxDisplayObject_DisplayObjectInit_ctor(self);
    BSFixedString_ctor((self + 0x110));
    *reinterpret_cast<uint32_t*>((self + 0x118)) = 0x0;
    *reinterpret_cast<uint8_t*>((self + 0x11C)) = 0x0;
    return self;
}

// @f4 0x140be3e30
namespace ns_BSScrapArray_BSTTuple_float_bool_dtor {
struct BSTTupleFloatBool;  // BSTTuple<float,bool>
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<BSTTuple<float,bool>, BSScrapArrayAllocator>
struct BSTTupleFloatBoolArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_BSTTuple_float_bool_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BSTTupleFloatBoolArrayScrap::BSScrapArray_BSTTuple_float_bool_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_BSTTuple_float_bool_dtor

// @f4 0x140be3e60
namespace ns_BSScrapArray_BSTTuple_TESObjectREFR_BGSBodyPart_dtor {
struct BSTTupleTESObjectREFRBGSBodyPart;  // BSTTuple<TESObjectREFR*,BGSBodyPart*>
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<BSTTuple<TESObjectREFR*,BGSBodyPart*>, BSScrapArrayAllocator>
struct BSTTupleTESObjectREFRBGSBodyPartArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_BSTTuple_TESObjectREFR_BGSBodyPart_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BSTTupleTESObjectREFRBGSBodyPartArrayScrap::BSScrapArray_BSTTuple_TESObjectREFR_BGSBodyPart_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_BSTTuple_TESObjectREFR_BGSBodyPart_dtor

// @f4 0x140be3e90  bscore/BSTArray.inl:155
namespace ns_BSTArray_float_BSTSmallArrayHeapAllocator_64_dtor {
// Destructor of a small-buffer array: frees its storage when it has any, clears the count, then runs the
// BSTArrayBase destructor. The top bit of the first field selects the inline storage at +8.
// src: reasoned name unknown; kept as the placeholder.

struct SmallArray {
    uint32_t flags;
    uint32_t unk04;
    union {
        void* heap;
        uint8_t local[0x40];
    } storage;
    BSTArrayBase base;
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallArray* array);   // frees the storage
void BSTArrayBase_dtor(BSTArrayBase* base);           // BSTArrayBase's destructor

void BSTArray_float_BSTSmallArrayHeapAllocator_64_dtor(SmallArray* array)
{
    void* data = (array->flags & 0x80000000) ? array->storage.local : array->storage.heap;
    if (data) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(array);
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
}
}   // namespace ns_BSTArray_float_BSTSmallArrayHeapAllocator_64_dtor

// @f4 0x140be3ed0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTTuple_float_bool_BSScrapArrayAllocator_dtor {
struct ScrapArrayAllocator {
    void* heap;
    void* data;
    uint32_t capacity;
};

struct ScrapArrayStorage {
    ScrapArrayAllocator allocator;
    BSTArrayBase elements;
};

void BSScrapArrayAllocator_Deallocate(ScrapArrayAllocator* allocator);
void BSTArrayBase_dtor(BSTArrayBase* elements);

// src: reasoned name from releasing the scrap allocation and destroying the array base.
void DestroyScrapArrayStorage(ScrapArrayStorage* array)
{
    if (array->allocator.data) {
        BSScrapArrayAllocator_Deallocate(&array->allocator);
        array->elements.size = 0;
    }
    BSTArrayBase_dtor(&array->elements);
}
}   // namespace ns_BSTArray_BSTTuple_float_bool_BSScrapArrayAllocator_dtor

// @f4 0x140be3f00  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTTuple_TESObjectREFR_BGSBodyPart_BSScrapArrayAllocator_dtor {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_BSTTuple_TESObjectREFR_BGSBodyPart_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_BSTTuple_TESObjectREFR_BGSBodyPart_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_BSTTuple_TESObjectREFR_BGSBodyPart_BSScrapArrayAllocator_dtor

// @f4 0x140be3f30  bscore/BSTArray.inl:155
namespace ns_BSTArray_VATSMenuPrivate_ActionInfo_BSTSmallArrayHeapAllocator_168_dtor {
struct Object
{
    uint8_t unknown000[0xb0];
    uint8_t unknown0b0;
};

void BSTArray_VATSMenuPrivate_ActionInfo_BSTSmallArrayHeapAllocator_168_Clear(Object* object, bool flag);
void BSTArrayBase_dtor(uint8_t* field);

void BSTArray_VATSMenuPrivate_ActionInfo_BSTSmallArrayHeapAllocator_168_dtor(Object* object)
{
    BSTArray_VATSMenuPrivate_ActionInfo_BSTSmallArrayHeapAllocator_168_Clear(object, true);
    BSTArrayBase_dtor(&object->unknown0b0);
}
}   // namespace ns_BSTArray_VATSMenuPrivate_ActionInfo_BSTSmallArrayHeapAllocator_168_dtor

// @f4 0x140be3f60  bscore/BSTArray.inl:155
void BSTArray_VATSMenuPrivate_PotentialVATSTarget_BSTArrayHeapAllocator_Clear(void*, unsigned char);
void BSTArrayBase_dtor(unsigned char*);
void BSTArrayHeapAllocator_dtor(void*);

void BSTArray_VATSMenuPrivate_PotentialVATSTarget_BSTArrayHeapAllocator_dtor(void* apArg1)
{
    BSTArray_VATSMenuPrivate_PotentialVATSTarget_BSTArrayHeapAllocator_Clear(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<unsigned char*>(apArg1) + 0x10);
    BSTArrayHeapAllocator_dtor(apArg1);
}

// @f4 0x140be3f90  bscore/BSTArray.inl:155
namespace ns_BSTArray_VATSMenuPrivate_TargetHeading_BSTArrayHeapAllocator_dtor {
struct VATSMenuPrivate_TargetHeading;  // VATSMenuPrivate::TargetHeading
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<VATSMenuPrivate::TargetHeading, BSTArrayHeapAllocator>
struct VATSMenuPrivate_TargetHeadingArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_VATSMenuPrivate_TargetHeading_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void VATSMenuPrivate_TargetHeadingArray::BSTArray_VATSMenuPrivate_TargetHeading_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_VATSMenuPrivate_TargetHeading_BSTArrayHeapAllocator_dtor

// @f4 0x140be3fd0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_ActionInfo {
struct Object
{
    uint32_t flags;
    uint8_t unknown004[0x4];
    void* pointer;
    uint8_t unknown010[0xb78];
    uint32_t value;
};

void BSTArray_DestructItems_3_2944(Object* object, int zero, uint32_t value);
void BSTSmallArrayHeapAllocatorCore_Deallocate(Object* object);
void BSTArrayBase_dtor(uint32_t* value);

void BSTArray_dtor_VATSMenuPrivate(Object* object)
{
    void* target = (object->flags & 0x80000000) != 0 ? (void*)&object->pointer : object->pointer;
    if (target != NULL)
    {
        BSTArray_DestructItems_3_2944(object, 0, object->value);
        BSTSmallArrayHeapAllocatorCore_Deallocate(object);
        object->value = 0;
    }
    BSTArrayBase_dtor(&object->value);
}
}   // namespace ns_BSTArray_dtor_ActionInfo

// @f4 0x140be4020  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_VatsMenuObj {
// src: PC_PDB_2019 0x140be4020
// BSTArray<std::unique_ptr<VATSMenuPrivate::VatsMenuObj::FXPartInfo>, BSTSmallArrayHeapAllocator<128> >::~BSTArray()
// (Game/Interface/Menus/VATSMenu.cpp): deletes the part infos, frees the storage and the BSTArrayBase part.

// BSTArrayBase destructor (not declared by the shared header yet).
void BSTArrayBase_dtor(BSTArrayBase* base);

namespace VATSMenuPrivate {

// src: PC_PDB_2019 (VATSMenuPrivate::VatsMenuObj)
class VatsMenuObj
{
public:
    // src: PC_PDB_2019 (VATSMenuPrivate::VatsMenuObj::FXPartInfo, reduced)
    class FXPartInfo
    {
    public:
        virtual ~FXPartInfo();
    };
};

}   // namespace VATSMenuPrivate

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>: N bytes of local storage, heap beyond that)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (this->GetBuffer()) {
            unsigned int count = this->size;
            T* items = (T*)this->GetBuffer();
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            this->Deallocate();
            this->size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

template class BSTArray<std::unique_ptr<VATSMenuPrivate::VatsMenuObj::FXPartInfo>, BSTSmallArrayHeapAllocator<128> >;
}   // namespace ns_BSTArray_dtor_VatsMenuObj

// @f4 0x140be40b0  bscore/BSTArray.inl:155
namespace ns_BSTArray_VATSMenuPrivate_PartInfo_BSTSmallArrayHeapAllocator_896_dtor {
struct Object
{
    uint32_t flags;
    uint8_t unknown004[0x4];
    void* pointer;
    uint8_t unknown010[0x378];
    uint32_t value;
};

void BSTArray_DestructItems_PartInfo(Object* object, uint32_t index, uint32_t value);
void BSTSmallArrayHeapAllocatorCore_Deallocate(Object* object);
void BSTArrayBase_dtor(uint32_t* value);

void BSTArray_VATSMenuPrivate_PartInfo_BSTSmallArrayHeapAllocator_896_dtor(Object* object)
{
    void* target = (object->flags & 0x80000000) != 0 ? (void*)&object->pointer : object->pointer;
    if (target != NULL)
    {
        BSTArray_DestructItems_PartInfo(object, 0, object->value);
        BSTSmallArrayHeapAllocatorCore_Deallocate(object);
        object->value = 0;
    }
    BSTArrayBase_dtor(&object->value);
}
}   // namespace ns_BSTArray_VATSMenuPrivate_PartInfo_BSTSmallArrayHeapAllocator_896_dtor

// @f4 0x140be4100  bscore/BSTArray.inl:155
namespace ns_BSTArray_bool_BSTSmallArrayHeapAllocator_26_dtor {
// BSTArray_bool_BSTSmallArrayHeapAllocator_26_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator {
    void* Data() { return (flags & 0x80000000) ? &local : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray {
    void BSTArray_bool_BSTSmallArrayHeapAllocator_26_dtor();

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 28
};

void SmallArray::BSTArray_bool_BSTSmallArrayHeapAllocator_26_dtor()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_BSTArray_bool_BSTSmallArrayHeapAllocator_26_dtor

// @f4 0x140be42d0
namespace ns_BSTSmallArray_float_16_dtor {
// BSTSmallArray_float_16_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator {
    void* Data() { return (flags & 0x80000000) ? &local : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray {
    void BSTSmallArray_float_16_dtor();

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 48
};

void SmallArray::BSTSmallArray_float_16_dtor()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_BSTSmallArray_float_16_dtor

// @f4 0x140be4310
namespace ns_BSTSmallArray_VATSMenuPrivate_ActionInfo_3_dtor {
void BSTArrayBase_dtor(BSTArrayBase* base);

struct EntryList
{
    uint8_t unk00[0xb0];
    BSTArrayBase entriesBase;  // 0xb0

    void BSTArray_VATSMenuPrivate_ActionInfo_BSTSmallArrayHeapAllocator_168_Clear(bool freeMemory);
    void BSTSmallArray_VATSMenuPrivate_ActionInfo_3_dtor();
};

// Clears the list and frees its memory, then tears down the array base.
void EntryList::BSTSmallArray_VATSMenuPrivate_ActionInfo_3_dtor()
{
    BSTArray_VATSMenuPrivate_ActionInfo_BSTSmallArrayHeapAllocator_168_Clear(true);
    BSTArrayBase_dtor(&entriesBase);
}
}   // namespace ns_BSTSmallArray_VATSMenuPrivate_ActionInfo_3_dtor

// @f4 0x140be4340
namespace ns_BSTSmallArray_BSTSmallArray_VATSMenuPrivate_ActionInfo_3_16_dtor {
struct Object
{
    uint32_t flags;
    uint8_t unknown004[0x4];
    void* pointer;
    uint8_t unknown010[0xb78];
    uint32_t value;
};

void BSTArray_DestructItems_3_2944(Object* object, int zero, uint32_t value);
void BSTSmallArrayHeapAllocatorCore_Deallocate(Object* object);
void BSTArrayBase_dtor(uint32_t* value);

void BSTSmallArray_BSTSmallArray_VATSMenuPrivate_ActionInfo_3_16_dtor(Object* object)
{
    void* target = (object->flags & 0x80000000) != 0 ? (void*)&object->pointer : object->pointer;
    if (target != NULL)
    {
        BSTArray_DestructItems_3_2944(object, 0, object->value);
        BSTSmallArrayHeapAllocatorCore_Deallocate(object);
        object->value = 0;
    }
    BSTArrayBase_dtor(&object->value);
}
}   // namespace ns_BSTSmallArray_BSTSmallArray_VATSMenuPrivate_ActionInfo_3_16_dtor

// @f4 0x140be43a0
namespace ns_BSTSmallArray_VATSMenuPrivate_PartInfo_16_dtor {
struct Object
{
    uint32_t flags;
    uint8_t unknown004[0x4];
    void* pointer;
    uint8_t unknown010[0x378];
    uint32_t value;
};

void BSTArray_DestructItems_PartInfo(Object* object, uint32_t index, uint32_t value);
void BSTSmallArrayHeapAllocatorCore_Deallocate(Object* object);
void BSTArrayBase_dtor(uint32_t* value);

void BSTSmallArray_VATSMenuPrivate_PartInfo_16_dtor(Object* object)
{
    void* target = (object->flags & 0x80000000) != 0 ? (void*)&object->pointer : object->pointer;
    if (target != NULL)
    {
        BSTArray_DestructItems_PartInfo(object, 0, object->value);
        BSTSmallArrayHeapAllocatorCore_Deallocate(object);
        object->value = 0;
    }
    BSTArrayBase_dtor(&object->value);
}
}   // namespace ns_BSTSmallArray_VATSMenuPrivate_PartInfo_16_dtor

// @f4 0x140be43f0
namespace ns_BSTSmallArray_bool_26_dtor {
// BSTSmallArray_bool_26_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator {
    void* Data() { return (flags & 0x80000000) ? &local : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray {
    void BSTSmallArray_bool_26_dtor();

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 28
};

void SmallArray::BSTSmallArray_bool_26_dtor()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_BSTSmallArray_bool_26_dtor

// @f4 0x140be4430  bscore/BSTValueEvent.h:343
namespace ns_BSTValueEventSource_ShowingVATSCritAnim_dtor {
extern "C" void* BSTValueEventSource_ShowingVATSCritAnim_vftable[];
extern "C" void* BSTEventSink_BSTValueRequestEvent_ShowingVATSCritAnim_vftable[];
extern "C" uint8_t* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingVATSCritAnim;
extern "C" void BSTEventSource_BSTValueRequestEvent_ShowingVATSCritAnim_UnregisterSink(void* mgr, void* sink);
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, uint32_t arg);
extern "C" void BSTValueEventSource_ShowingVATSCritAnim_BroadcastEvent(void* self);

struct AutoSpinLock {
    BSSpinLock* lock;
    AutoSpinLock(BSSpinLock* l) : lock(l) {
        BSSpinLock_Lock(l, 0);
    }
    ~AutoSpinLock() {
        if (lock) {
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
    }
};

struct FlagWrap {
    uint8_t val;
    ~FlagWrap() {
        if (val) val = 0;
    }
};

struct EventSink {
    void* vtbl;
    ~EventSink() {
        vtbl = BSTEventSink_BSTValueRequestEvent_ShowingVATSCritAnim_vftable;
    }
};

struct EventSource : EventSink {
    uint8_t pad08[0x1];
    FlagWrap flag28;
    uint8_t padMid[0x2];
    BSSpinLock lock;

    ~EventSource();
};

// Unregisters and clears the VShowingVATSCritAnim value event source under spin-lock.
// src: reasoned name
EventSource::~EventSource()
{
    vtbl = BSTValueEventSource_ShowingVATSCritAnim_vftable;
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingVATSCritAnim) {
        BSTEventSource_BSTValueRequestEvent_ShowingVATSCritAnim_UnregisterSink(BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingVATSCritAnim + 0x10, this);
    }
    {
        AutoSpinLock guard(&lock);
        if (flag28.val) flag28.val = 0;
        BSTValueEventSource_ShowingVATSCritAnim_BroadcastEvent(this);
    }
}
}   // namespace ns_BSTValueEventSource_ShowingVATSCritAnim_dtor

// @f4 0x140be4560
namespace ns_VATSMenuPrivate_ActionInfo_dtor {
struct ActionInfo;
struct NiAVObject;
struct TESObjectREFR;
struct NiRefObject;

struct ActionInfo
{
    TESObjectREFR* m0; // +0x0
    uint8_t pad8[0x8];
    NiAVObject* m10; // +0x10
};

struct NiAVObject
{
    virtual void vf0();
    virtual void DeleteThis();
    int m_uiRefCount; // +0x8
};

struct TESObjectREFR
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct NiRefObject
{
    virtual void vf0();
    virtual void DeleteThis();
    int m_uiRefCount; // +0x8
};

void VATSMenuPrivate_ActionInfo_dtor(ActionInfo* apArg1)
{
    if (apArg1->m10 != 0)
    {
        NiAVObject* value = apArg1->m10;
        long count0 = _InterlockedDecrement((long*)&apArg1->m10->m_uiRefCount);
        if (count0 == 0)
        {
            value->DeleteThis();
        }
    }
    int value4 = -1;
    if (apArg1->m0 != 0)
    {
        NiRefObject* sub = (NiRefObject*)&apArg1->m0->m20;
        long result = _InterlockedDecrement((long*)&sub->m_uiRefCount);
        if (((result) & 0x3ff) == 0)
        {
            sub->DeleteThis();
        }
        value4 = result;
    }
}
}   // namespace ns_VATSMenuPrivate_ActionInfo_dtor

// @f4 0x140be45c0
namespace ns_VATSMenuPrivate_VatsMenuObj_FXPartInfo_dtor {
// VATSMenuPrivate_VatsMenuObj_FXPartInfo_dtor: tears down the three 0xb0-byte parts of a record, last to first.

struct RecordPart
{
    void BSGFxShaderFXTarget_dtor();

    unsigned char pad00[0xb0];
};

struct FXPartInfo
{
    void VATSMenuPrivate_VatsMenuObj_FXPartInfo_dtor();

    RecordPart parts[3];
};

void FXPartInfo::VATSMenuPrivate_VatsMenuObj_FXPartInfo_dtor()
{
    parts[2].BSGFxShaderFXTarget_dtor();
    parts[1].BSGFxShaderFXTarget_dtor();
    parts[0].BSGFxShaderFXTarget_dtor();
}
}   // namespace ns_VATSMenuPrivate_VatsMenuObj_FXPartInfo_dtor

// @f4 0x140be4670  game/interface/menus/VATSMenu.cpp:702
namespace ns_VATSMenuPrivate_PartInfo_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

void VatsEffectTarget_dtor(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void VATSMenuPrivate_PartInfo_dtor(char* self)
{
    char* value1 = *reinterpret_cast<char**>((self + 0x10));
    if (value1 != 0) {
        long interlockedDecrement = _InterlockedDecrement(reinterpret_cast<long*>(value1));
        if (interlockedDecrement == 0) {
            VatsEffectTarget_dtor(value1);
            int value4 = MemoryManager_Instance_uiinitFence;
            if (value4 != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(value1, false);
        }
    }
    char* value8 = *reinterpret_cast<char**>((self + 0x8));
    if (value8 != 0) {
        long interlockedDecrement2 = _InterlockedDecrement(reinterpret_cast<long*>((value8 + 0x8)));
        if (interlockedDecrement2 == 0) {
            char* value10 = *reinterpret_cast<char**>(value8);
            (*reinterpret_cast<void (***)(char*)>(value8))[1](value8);
        }
    }
}
}   // namespace ns_VATSMenuPrivate_PartInfo_dtor

// @f4 0x140be46f0
namespace ns_VATSMenuPrivate_VatsMenuObj_FXPartInfo_PartInfoInit_dtor {
struct PartInfoInit;
struct MemoryHeap;

struct PartInfoInit
{
    uint8_t pad0[0xe0];
    unsigned char me0; // +0xe0
    uint8_t pade1[0x7];
    unsigned char me8; // +0xe8
    uint8_t pade9[0xf];
    void* initArgs_Data_Data; // +0xf8
    void* initArgs_Data_Size; // +0x100
    uint8_t pad108[0x8];
    unsigned char m110; // +0x110
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_ConstructorCPP_Scaleform_GFx_MemberValue_DestructArray(void*, void*);
void BSFixedString_dtor(void*);
void BSFixedStringCS_dtor(void*);

void VATSMenuPrivate_VatsMenuObj_FXPartInfo_PartInfoInit_dtor(PartInfoInit* apArg1)
{
    BSFixedString_dtor(&apArg1->m110);
    Scaleform_ConstructorCPP_Scaleform_GFx_MemberValue_DestructArray(apArg1->initArgs_Data_Data, apArg1->initArgs_Data_Size);
    if (apArg1->initArgs_Data_Data != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1->initArgs_Data_Data);
    }
    BSFixedStringCS_dtor(&apArg1->me8);
    BSFixedStringCS_dtor(&apArg1->me0);
}
}   // namespace ns_VATSMenuPrivate_VatsMenuObj_FXPartInfo_PartInfoInit_dtor

// @f4 0x140be4750
namespace ns_VATSMenuPrivate_PotentialVATSTarget_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

void VatsEffectTarget_dtor(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void VATSMenuPrivate_PotentialVATSTarget_dtor(char* self)
{
    char* value1 = *reinterpret_cast<char**>((self + 0x10));
    if (value1 != 0) {
        long interlockedDecrement = _InterlockedDecrement(reinterpret_cast<long*>(value1));
        if (interlockedDecrement == 0) {
            VatsEffectTarget_dtor(value1);
            int value4 = MemoryManager_Instance_uiinitFence;
            if (value4 != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(value1, false);
        }
        return;
    }
}
}   // namespace ns_VATSMenuPrivate_PotentialVATSTarget_dtor

// @f4 0x140be4800  bssystem/BSTSmartPointer.h:194
namespace ns_BSTSmartPointer_operator_assign_VATSCommand_BSTSmartPointerIntrusiveRefCount_VATSMenu {
void BSTSmartPointerIntrusiveRefCount_VATSCommand_Release(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* BSTSmartPointer_operator_assign_VATSCommand_BSTSmartPointerIntrusiveRefCount_VATSMenu(char* self, char* aRhs)
{
    char* value1 = *reinterpret_cast<char**>(aRhs);
    char* value2 = *reinterpret_cast<char**>(self);
    if (value1 != value2) {
        if (value1 != 0) {
            long interlockedIncrement = _InterlockedIncrement(reinterpret_cast<long*>(value1));
        }
        *reinterpret_cast<char**>(self) = value1;
        BSTSmartPointerIntrusiveRefCount_VATSCommand_Release(value2);
    }
    return self;
}
}   // namespace ns_BSTSmartPointer_operator_assign_VATSCommand_BSTSmartPointerIntrusiveRefCount_VATSMenu

// @f4 0x140be4830  bssystem/BSTSmartPointer.h:175
namespace ns_BSTSmartPointer_operator_assign_VATSCommand_BSTSmartPointerIntrusiveRefCount_VATSMenu_2 {
struct RefObject
{
    long refCount;
};

struct RefPtr
{
    RefObject* object;
};

void BSTSmartPointerIntrusiveRefCount_VATSCommand_Release(RefObject* object);

RefPtr* BSTSmartPointer_operator_assign_VATSCommand_BSTSmartPointerIntrusiveRefCount_VATSMenu_2(RefPtr* self, RefObject* apRhs)
{
    RefObject* previous = self->object;
    if (apRhs != previous)
    {
        if (apRhs != NULL)
            _InterlockedIncrement(&apRhs->refCount);
        self->object = apRhs;
        BSTSmartPointerIntrusiveRefCount_VATSCommand_Release(previous);
    }
    return self;
}
}   // namespace ns_BSTSmartPointer_operator_assign_VATSCommand_BSTSmartPointerIntrusiveRefCount_VATSMenu_2

// @f4 0x140be4860  bssystem/BSTSmartPointer.h:194
namespace ns_BSTSmartPointer_operator_assign_VatsEffectTarget {
struct Counted {
    uint32_t refCount;
};

struct Handle {
    Counted* pointer;
};

extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void VatsEffectTarget_dtor(Counted* object);
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Reference-counted handle assignment: shares the other handle's object and releases the old one.
Handle* BSTSmartPointer_operator_assign_VatsEffectTarget(Handle* handle, Handle* aRhs)
{
    Counted* incoming = aRhs->pointer;
    Counted* previous = handle->pointer;
    if (incoming != previous) {
        if (incoming)
            _InterlockedIncrement(&incoming->refCount);
        handle->pointer = incoming;
        if (previous && _InterlockedDecrement(&previous->refCount) == 0) {
            VatsEffectTarget_dtor(previous);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Instance_cbuffer.Deallocate(previous, false);
        }
    }
    return handle;
}
}   // namespace ns_BSTSmartPointer_operator_assign_VatsEffectTarget

// @f4 0x140be48e0  VC/Memory:1381
namespace ns_std_unique_ptr_operator_assign_VATSMenuPrivate {
struct VatsMenuObj {
    virtual void* ScalarDtor(uint32_t flags) = 0;
};

struct Ptr {
    VatsMenuObj* p;

    // src: reasoned name
    Ptr* __fastcall MoveAssign(Ptr* rhs);
};

Ptr* __fastcall Ptr::MoveAssign(Ptr* _Right) {
    if (this != _Right) {
        VatsMenuObj* np = _Right->p;
        _Right->p = 0;
        VatsMenuObj* cur = p;
        if (np != cur) {
            if (cur) {
                cur->ScalarDtor(1);
            }
            p = np;
        }
    }
    return this;
}
}   // namespace ns_std_unique_ptr_operator_assign_VATSMenuPrivate

// @f4 0x140be4e30
namespace ns_Scaleform_RefCountImplCore_vector_deleting_dtor {
struct MemoryManager
{
	void MemoryManager_UpdateInitState(int32_t* a_state) throw();  // one-time singleton setup
	void Deallocate(void* a_block, bool a_aligned) throw();

	static MemoryManager& GetSingleton();
};

extern MemoryManager MemoryManager_Instance_cbuffer;  // the MemoryManager singleton
extern int32_t MemoryManager_Instance_uiinitFence;        // its init state (2 = ready)

inline MemoryManager& MemoryManager::GetSingleton()
{
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);
	return MemoryManager_Instance_cbuffer;
}

// src: reasoned - vector deleting destructor of a 16-byte element type (count stored 8 bytes before the array).
struct RefCountImplCore
{
	~RefCountImplCore() { Scaleform_RefCountImplCore_dtor(); }

	void Scaleform_RefCountImplCore_dtor() throw();  // destructor body
	void* Scaleform_RefCountImplCore_vector_deleting_dtor(uint32_t a_flags);

	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
};

void* RefCountImplCore::Scaleform_RefCountImplCore_vector_deleting_dtor(uint32_t a_flags)
{
	if (a_flags & 2) {
		int32_t* header = reinterpret_cast<int32_t*>(this) - 2;
		int32_t count = *header;
		RefCountImplCore* element = this + count;
		while (--count >= 0)
			(--element)->~RefCountImplCore();
		if (a_flags & 1)
			MemoryManager::GetSingleton().Deallocate(header, false);
		return header;
	}
	this->~RefCountImplCore();
	if (a_flags & 1)
		MemoryManager::GetSingleton().Deallocate(this, false);
	return this;
}
}   // namespace ns_Scaleform_RefCountImplCore_vector_deleting_dtor

// @f4 0x140be4f70
namespace ns_BSTArrayAllocatorFunctor_scalar_deleting_dtor_BSTSmallArrayHeapAllocator_26 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSTArrayBase_IAllocatorFunctor_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTArrayAllocatorFunctor_scalar_deleting_dtor_BSTSmallArrayHeapAllocator_26(void** self, uint32_t flags) {
    *self = BSTArrayBase_IAllocatorFunctor_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTArrayAllocatorFunctor_scalar_deleting_dtor_BSTSmallArrayHeapAllocator_26

// @f4 0x140be4fc0
namespace ns_BSTArrayAllocatorFunctor_scalar_deleting_dtor_BSTSmallArrayHeapAllocator_896 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSTArrayBase_IAllocatorFunctor_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTArrayAllocatorFunctor_scalar_deleting_dtor_BSTSmallArrayHeapAllocator_896(void** self, uint32_t flags) {
    *self = BSTArrayBase_IAllocatorFunctor_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTArrayAllocatorFunctor_scalar_deleting_dtor_BSTSmallArrayHeapAllocator_896

// @f4 0x140be5010
namespace ns_BSTArrayAllocatorFunctor_scalar_deleting_dtor_BSTSmallArrayHeapAllocator_168 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSTArrayBase_IAllocatorFunctor_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTArrayAllocatorFunctor_scalar_deleting_dtor_BSTSmallArrayHeapAllocator_168(void** self, uint32_t flags) {
    *self = BSTArrayBase_IAllocatorFunctor_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTArrayAllocatorFunctor_scalar_deleting_dtor_BSTSmallArrayHeapAllocator_168

// @f4 0x140be5060
namespace ns_BSTArrayAllocatorFunctor_scalar_deleting_dtor_BSTSmallArrayHeapAllocator_2944 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSTArrayBase_IAllocatorFunctor_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTArrayAllocatorFunctor_scalar_deleting_dtor_BSTSmallArrayHeapAllocator_2944(void** self, uint32_t flags) {
    *self = BSTArrayBase_IAllocatorFunctor_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTArrayAllocatorFunctor_scalar_deleting_dtor_BSTSmallArrayHeapAllocator_2944

// @f4 0x140be50b0
namespace ns_BSTEventSink_scalar_deleting_dtor_ShowingVATSCritAnim {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class ShowingVATSCritAnim;

template <class TEvent> class BSTEventSink;

template <class T> class BSTValueRequestEvent;

// src: RTTI (.?AV?$BSTEventSink@V?$BSTValueRequestEvent@VShowingVATSCritAnim@@@@@@)
template <>
class BSTEventSink<BSTValueRequestEvent<ShowingVATSCritAnim>> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<BSTValueRequestEvent<ShowingVATSCritAnim>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<BSTValueRequestEvent<ShowingVATSCritAnim>>* object, unsigned int flags)
{
    object->BSTEventSink<BSTValueRequestEvent<ShowingVATSCritAnim>>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_scalar_deleting_dtor_ShowingVATSCritAnim

// @f4 0x140be5100
namespace ns_BSTFunction_VATSMenuPrivate_VatsMenuObj_scalar_deleting_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct Object
{
	void** pVtable;
};
extern void* BSTFunction_VATSMenuPrivate_VatsMenuObj_vftable[];
void BSGFxFunctionBase_dtor(Object* apThis);

Object* BSTFunction_VATSMenuPrivate_VatsMenuObj_scalar_deleting_dtor(Object* apThis, unsigned int auiFlags)
{
	apThis->pVtable = BSTFunction_VATSMenuPrivate_VatsMenuObj_vftable;
	BSGFxFunctionBase_dtor(apThis);
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_BSTFunction_VATSMenuPrivate_VatsMenuObj_scalar_deleting_dtor

// @f4 0x140be5160
namespace ns_BSTSmallArray_VATSMenuPrivate_ActionInfo_3_scalar_deleting_dtor {
struct Object;

struct Object
{
    uint8_t pad0[0xb0];
    unsigned char mb0; // +0xb0
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* BSTArray_VATSMenuPrivate_ActionInfo_BSTSmallArrayHeapAllocator_168_Clear(void*, unsigned char);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTArrayBase_dtor(void*);

void* BSTSmallArray_VATSMenuPrivate_ActionInfo_3_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    BSTArray_VATSMenuPrivate_ActionInfo_BSTSmallArrayHeapAllocator_168_Clear(apArg1, 1);
    BSTArrayBase_dtor(&apArg1->mb0);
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
}   // namespace ns_BSTSmallArray_VATSMenuPrivate_ActionInfo_3_scalar_deleting_dtor

// @f4 0x140be51d0
namespace ns_BSTValueEventSource_ShowingVATSCritAnim_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class ShowingVATSCritAnim;

template <class T> class BSTValueEventSource;

void BSTValueEventSource_ShowingVATSCritAnim_dtor(BSTValueEventSource<ShowingVATSCritAnim>* object);  // BSTValueEventSource<ShowingVATSCritAnim>'s destructor

// src: RTTI (slot 0 of BSTValueEventSource<ShowingVATSCritAnim>'s vtable, .?AV?$BSTValueEventSource@VShowingVATSCritAnim@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTValueEventSource<ShowingVATSCritAnim>* object, unsigned int flags)
{
    BSTValueEventSource_ShowingVATSCritAnim_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTValueEventSource_ShowingVATSCritAnim_scalar_deleting_dtor

// @f4 0x140be5230
namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_FunctionHandler {

// src: shared symbol (the global heap pointer)
extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;

// The base destructor the deleting destructor calls.  src: traced callee 0x14210ead0
extern "C" void Scaleform_RefCountImplCore_dtor(void* apThis);

// The scalar deleting destructor of the Scaleform reference-counted base: run the
// destructor, then free the storage through the global heap when the delete flags
// ask for it, and hand the pointer back.
// src: PC_PDB_2019 0x140be5230 (??_GRefCountBaseStatImpl<RefCountImpl,2>)
extern "C" void* Scaleform_RefCountBase_scalar_deleting_dtor_FunctionHandler(void* apThis, unsigned int auiFlags)
{
    Scaleform_RefCountImplCore_dtor(apThis);

    if ((auiFlags & 1) != 0)
        Scaleform_Memory_pGlobalHeap->Free(apThis);

    return apThis;
}
}   // namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_FunctionHandler

// @f4 0x140be5270
namespace ns_Scaleform_RefCountBaseStatImpl_scalar_deleting_dtor_RefCountImpl_2 {

// src: shared symbol (the global heap pointer)
extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;

// The base destructor the deleting destructor calls.  src: traced callee 0x14210ead0
extern "C" void Scaleform_RefCountImplCore_dtor(void* apThis);

// The scalar deleting destructor of the Scaleform reference-counted base: run the
// destructor, then free the storage through the global heap when the delete flags
// ask for it, and hand the pointer back.
// src: PC_PDB_2019 0x140be5270 (??_GRefCountBaseStatImpl<RefCountImpl,2>)
extern "C" void* Scaleform_RefCountBaseStatImpl_scalar_deleting_dtor_RefCountImpl_2(void* apThis, unsigned int auiFlags)
{
    Scaleform_RefCountImplCore_dtor(apThis);

    if ((auiFlags & 1) != 0)
        Scaleform_Memory_pGlobalHeap->Free(apThis);

    return apThis;
}
}   // namespace ns_Scaleform_RefCountBaseStatImpl_scalar_deleting_dtor_RefCountImpl_2

// @f4 0x140be52b0
namespace ns_std_unique_ptr_scalar_deleting_dtor_VATSMenuPrivate {
// src: reasoned name. An object owned outright and deleted through its virtual destructor.
class FXPartInfo {
public:
    virtual ~FXPartInfo();
};

// src: reasoned name (a unique-pointer holder: one owned object).
struct OwnedObjectHolder {
    FXPartInfo* object;
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: reasoned name (the scalar deleting destructor of a heap-allocated holder of one owned object, written out).
// Deletes the object, and returns the holder's memory to the engine heap when bit 0 of flags is set.
OwnedObjectHolder* std_unique_ptr_scalar_deleting_dtor_VATSMenuPrivate(OwnedObjectHolder* holder, uint32_t flags)
{
    if (holder->object) {
        delete holder->object;
    }
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(holder, false);
    }
    return holder;
}
}   // namespace ns_std_unique_ptr_scalar_deleting_dtor_VATSMenuPrivate

// @f4 0x140be5320
namespace ns_VATSMenuPrivate_ASFunctionHandler_scalar_deleting_dtor {
extern "C" void SWFToCodeFunctionHandler_dtor(void *obj);

extern "C" AllocatorStub *Scaleform_Memory_pGlobalHeap;

struct ASFunctionHandler
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *VATSMenuPrivate_ASFunctionHandler_scalar_deleting_dtor(unsigned int flag);
};

void *ASFunctionHandler::VATSMenuPrivate_ASFunctionHandler_scalar_deleting_dtor(unsigned int flag)
{
    SWFToCodeFunctionHandler_dtor(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}
}   // namespace ns_VATSMenuPrivate_ASFunctionHandler_scalar_deleting_dtor

// @f4 0x140be5360
namespace ns_VATSMenuPrivate_ActionInfo_scalar_deleting_dtor {
struct ActionInfo;
struct NiAVObject;
struct TESObjectREFR;
struct NiRefObject;

struct ActionInfo
{
    TESObjectREFR* m0; // +0x0
    uint8_t pad8[0x8];
    NiAVObject* m10; // +0x10
};

struct NiAVObject
{
    virtual void vf0();
    virtual void DeleteThis(int);
    int m_uiRefCount; // +0x8
};

struct TESObjectREFR
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct NiRefObject
{
    virtual void vf0();
    virtual void DeleteThis();
    int m_uiRefCount; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* VATSMenuPrivate_ActionInfo_scalar_deleting_dtor(ActionInfo* apArg1, int apArg2)
{
    if (apArg1->m10 != 0)
    {
        NiAVObject* value = apArg1->m10;
        long count0 = _InterlockedDecrement((long*)&apArg1->m10->m_uiRefCount);
        if (count0 == 0)
        {
            value->DeleteThis(apArg2);
        }
    }
    int value4 = -1;
    if (apArg1->m0 != 0)
    {
        NiRefObject* sub = (NiRefObject*)&apArg1->m0->m20;
        long result = _InterlockedDecrement((long*)&sub->m_uiRefCount);
        if (((result) & 0x3ff) == 0)
        {
            sub->DeleteThis();
        }
        value4 = result;
    }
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
}   // namespace ns_VATSMenuPrivate_ActionInfo_scalar_deleting_dtor

// @f4 0x140be5400
namespace ns_VATSMenuPrivate_VatsMenuObj_FXPartInfo_scalar_deleting_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct Memberb0
{
	char data[0xb0];
};


struct FXPartInfo
{
	char pad00[0xb0];
	Memberb0 kb0;
	BSGFxShaderFXTarget k160;
};
void BSGFxShaderFXTarget_dtor(void* apThis);

FXPartInfo* VATSMenuPrivate_VatsMenuObj_FXPartInfo_scalar_deleting_dtor(FXPartInfo* apThis, unsigned int auiFlags)
{
	BSGFxShaderFXTarget_dtor(&apThis->k160);
	BSGFxShaderFXTarget_dtor(&apThis->kb0);
	BSGFxShaderFXTarget_dtor(apThis);
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_VATSMenuPrivate_VatsMenuObj_FXPartInfo_scalar_deleting_dtor

// @f4 0x140be5470
namespace ns_Scaleform_GFx_FunctionHandler_scalar_deleting_dtor {
struct FunctionHandler;
struct MemoryHeap;

struct FunctionHandler
{
    void* m0; // +0x0
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern unsigned char Scaleform_GFx_FunctionHandler_vftable[];
void Scaleform_RefCountImplCore_dtor(FunctionHandler*, int);

void* Scaleform_GFx_FunctionHandler_scalar_deleting_dtor(FunctionHandler* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_GFx_FunctionHandler_vftable;
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_FunctionHandler_scalar_deleting_dtor

// @f4 0x140be54c0
namespace ns_HUDActionPointData_scalar_deleting_dtor {
// src: PC_PDB_2019 0x140be54c0

extern "C" {
    extern char MemoryManager_Instance_cbuffer[];        // cbuffer
    extern unsigned int MemoryManager_Instance_uiinitFence;  // uiinitFence
    extern char IUIMessageData_vftable[];        // ??_7IUIMessageData@@6B@
    void MemoryManager_UpdateInitState(char*, unsigned int*);   // MemoryManager::UpdateInitState
    void Deallocate(char*, void*, bool);     // MemoryManager::Deallocate
    void BSTArrayBase_dtor(void*);                  // BSTArrayBase::~BSTArrayBase
    void BSTSmallArrayHeapAllocatorCore_Deallocate(void*);                  // BSTSmallArrayHeapAllocatorCore::Deallocate
    void BSFixedString_dtor(void*);                  // BSFixedString::~BSFixedString
    void UIMessage_dtor(void*);                  // UIMessage::~UIMessage
}

inline MemoryManager& MemMgr()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return *(MemoryManager*)MemoryManager_Instance_cbuffer;
}

struct SmallAlloc
{
    unsigned int m_uiCapacity;
    union {
        void* m_pHeap;
        char  m_pInline[0x40];
    };
    unsigned int m_uiCount;   // +0x48 within the allocator = +0x70 on the object
};

struct HUDActionPointData
{
    void* m_vptr;                 // +0x00
    char  m_pad08[0x10];          // +0x08
    void* MessageType;                 // +0x18
    char  m_pad20[0x08];          // +0x20
    SmallAlloc SegmentWidths;     // +0x28
};

void* HUDActionPointData_scalar_deleting_dtor(HUDActionPointData* p, unsigned int flags)
{
    SmallAlloc* a = &p->SegmentWidths;
    void* data = (a->m_uiCapacity & 0x80000000u) ? a->m_pInline : a->m_pHeap;
    if (data != 0) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(a);
        a->m_uiCount = 0;
    }
    BSTArrayBase_dtor(&a->m_uiCount);
    BSFixedString_dtor(&p->MessageType);
    p->m_vptr = IUIMessageData_vftable;
    UIMessage_dtor(p);
    if (flags & 1)
        MemMgr().Deallocate(p, false);
    return p;
}
}   // namespace ns_HUDActionPointData_scalar_deleting_dtor

// @f4 0x140be5570
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void VATSMenuPrivate_PartInfo_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* VATSMenuPrivate_PartInfo_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    VATSMenuPrivate_PartInfo_dtor(apArg1, apArg2);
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

// @f4 0x140be55d0
namespace ns_VATSMenuPrivate_PotentialVATSTarget_scalar_deleting_dtor {

struct PotentialVATSTarget
{
    uint64_t unk00;
    uint64_t unk08;
    VatsEffectTarget* member;
};

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void VatsEffectTarget_dtor(VatsEffectTarget* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* object, bool releaseMemory);

PotentialVATSTarget* VATSMenuPrivate_PotentialVATSTarget_scalar_deleting_dtor(PotentialVATSTarget* object, uint32_t flags)
{
    VatsEffectTarget* member = object->member;
    if (member != 0)
    {
        if (_InterlockedDecrement(&member->uiRefCount) == 0)
        {
            VatsEffectTarget_dtor(member);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, member, false);
        }
    }
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_VATSMenuPrivate_PotentialVATSTarget_scalar_deleting_dtor

// @f4 0x140be5670
namespace ns_Scaleform_RefCountImpl_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void Scaleform_RefCountImplCore_dtor(void*, int);

void* Scaleform_RefCountImpl_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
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
}   // namespace ns_Scaleform_RefCountImpl_scalar_deleting_dtor

// @f4 0x140be56d0
namespace ns_SWFToCodeFunctionHandler_scalar_deleting_dtor {
extern "C" void SWFToCodeFunctionHandler_dtor(void *obj);

extern "C" AllocatorStub *Scaleform_Memory_pGlobalHeap;

struct SWFToCodeFunctionHandler
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *SWFToCodeFunctionHandler_scalar_deleting_dtor(unsigned int flag);
};

void *SWFToCodeFunctionHandler::SWFToCodeFunctionHandler_scalar_deleting_dtor(unsigned int flag)
{
    SWFToCodeFunctionHandler_dtor(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}
}   // namespace ns_SWFToCodeFunctionHandler_scalar_deleting_dtor

// @f4 0x140be5710
namespace ns_VATSMenu_scalar_deleting_dtor {
extern "C" void VATSMenu_dtor(void *obj);

extern "C" AllocatorStub *Scaleform_Memory_pGlobalHeap;

struct VATSMenu
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *VATSMenu_scalar_deleting_dtor(unsigned int flag);
};

void *VATSMenu::VATSMenu_scalar_deleting_dtor(unsigned int flag)
{
    VATSMenu_dtor(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}
}   // namespace ns_VATSMenu_scalar_deleting_dtor

// @f4 0x140be5750
namespace ns_VATSMenuPrivate_VatsMenuObj_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace VATSMenuPrivate {
    class VatsMenuObj;
}

void VATSMenuPrivate_VatsMenuObj_dtor(VATSMenuPrivate::VatsMenuObj* object);  // VATSMenuPrivate::VatsMenuObj's destructor

// src: RTTI (slot 0 of VATSMenuPrivate::VatsMenuObj's vtable, .?AVVatsMenuObj@VATSMenuPrivate@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(VATSMenuPrivate::VatsMenuObj* object, unsigned int flags)
{
    VATSMenuPrivate_VatsMenuObj_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_VATSMenuPrivate_VatsMenuObj_scalar_deleting_dtor

// @f4 0x140be57c0  bscore/BSTArray.inl:584
namespace ns_BSTArray_float_BSTSmallArrayHeapAllocator_64_Add {
// The block of a BSTSmallArray: N bytes stored inline while the top bit of capacity is set.  src: RTTI
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    void* GetData() { return (capacity & 0x80000000) ? static_cast<void*>(local) : heap; }

    uint32_t capacity;  // 00
    uint32_t pad04;
    union {
        void* heap;     // 08
        char local[N];
    };
};

// A BSTSmallArray of 4-byte items.
struct SmallArray {
    BSTSmallArrayHeapAllocator<0x40> allocator;  // 00
    BSTArrayBase base;                        // 48

    uint32_t BSTArray_float_BSTSmallArrayHeapAllocator_64_Add(const uint32_t& item);
};

// BSTSmallArray<T>::push_back: append a copy of `item`; returns its index, or -1 when the array could not grow.
uint32_t SmallArray::BSTArray_float_BSTSmallArrayHeapAllocator_64_Add(const uint32_t& aValue)
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x40> > functor(&allocator);
    uint32_t index = base.AddUninitialized(functor, allocator.capacity & 0x7fffffff, sizeof(uint32_t));
    if (index != 0xffffffff)
    {
        new (static_cast<uint32_t*>(allocator.GetData()) + index) uint32_t(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_float_BSTSmallArrayHeapAllocator_64_Add

// @f4 0x140be5840  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTTuple_TESObjectREFR_BGSBodyPart_BSScrapArrayAllocator_Add {
// BSTTuple<TESObjectREFR*,BGSBodyPart*>
struct BSTTupleTESObjectREFRBGSBodyPart {
    BSTTupleTESObjectREFRBGSBodyPart(const BSTTupleTESObjectREFRBGSBodyPart& other)
    {
        value0 = other.value0;
        value1 = other.value1;
    }

    uint64_t value0;
    uint64_t value1;
};
class ScrapHeap;

// BSTArray<BSTTuple<TESObjectREFR*,BGSBodyPart*>, BSScrapArrayAllocator>
struct BSTTupleTESObjectREFRBGSBodyPartArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t Add(const BSTTupleTESObjectREFRBGSBodyPart& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BSTTupleTESObjectREFRBGSBodyPartArrayScrap::Add(const BSTTupleTESObjectREFRBGSBodyPart& aValue)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTTupleTESObjectREFRBGSBodyPart));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTTupleTESObjectREFRBGSBodyPart*>(data)[index]) BSTTupleTESObjectREFRBGSBodyPart(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_BSTTuple_TESObjectREFR_BGSBodyPart_BSScrapArrayAllocator_Add

// @f4 0x140be58b0  bscore/BSTArray.inl:602
namespace ns_BSTArray_VATSMenuPrivate_ActionInfo_BSTSmallArrayHeapAllocator_168_Add {
namespace ActionPoints {  // src: PDB 1.10.155
    enum Action {
        kActionNone = 0
    };
}

namespace VATSMenuPrivate {  // src: PDB 1.10.155
    struct TESObjectREFR;
    struct BGSBodyPart;
    struct NiAVObject;

    template <class T>
    struct NiPointer {
        T* pObject;
    };

    // One entry of the VATS action list.
    struct ActionInfo {
        NiPointer<TESObjectREFR> spTarget;
        const BGSBodyPart* pPart;
        NiPointer<NiAVObject> spAimObj;
        ActionPoints::Action eAction;
        unsigned int uiNumRoundsToFire;
        unsigned int uiLoadedAmmoCount;
        float fActionPointCost;
        float fChanceToHit;
        float fDamageMult;
        bool bAttackSuccess;
        bool bCritical;
    };

    // BSTArray<VATSMenuPrivate::ActionInfo, BSTSmallArrayHeapAllocator<168>>  src: PDB 1.10.155
    struct ActionInfoArray {
        struct {  // BSTSmallArrayHeapAllocatorCore
            unsigned __int32 uiAllocSize : 31;
            unsigned __int32 uiUsingInternalBuffer : 1;
        } core;
        union {  // the internal storage or the heap block
            ActionInfo internal[3];
            ActionInfo* pExternal;
        } buffer;
        BSTArrayBase base;  // size and the shared add logic
    };

    // The allocator callback value BSTArrayBase::AddUninitialized works through: the array's
    // interface pointer while it resolves, then the plain interface when the call returns.
    struct ActionInfoArrayFunctor {
        const void* vftable;
        void* allocator;
    };
}  // namespace VATSMenuPrivate

// The allocator callback's virtual table for BSTSmallArrayHeapAllocator<168>, and the vtable a
// freshly built BSTArrayBase::IAllocatorFunctor value starts with.
extern const unsigned char BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_168_vftable[];  // BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<168>>
extern const unsigned char BSTArrayBase_IAllocatorFunctor_vftable[];  // BSTArrayBase::IAllocatorFunctor

// VATSMenuPrivate::ActionInfo copy constructor.
void VATSMenuPrivate_ActionInfo_ctor(VATSMenuPrivate::ActionInfo* self, VATSMenuPrivate::ActionInfo* value);

// BSTArray<VATSMenuPrivate::ActionInfo, BSTSmallArrayHeapAllocator<168>>::Add  // src: PDB 1.10.155
uint32_t BSTArray_VATSMenuPrivate_ActionInfo_BSTSmallArrayHeapAllocator_168_Add(VATSMenuPrivate::ActionInfoArray* array, VATSMenuPrivate::ActionInfo* amValue)
{
    VATSMenuPrivate::ActionInfoArrayFunctor arFunctor;

    arFunctor.allocator = array;
    arFunctor.vftable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_168_vftable;

    uint32_t index = array->base.AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&arFunctor),
        array->core.uiAllocSize, sizeof(VATSMenuPrivate::ActionInfo));

    arFunctor.vftable = BSTArrayBase_IAllocatorFunctor_vftable;

    VATSMenuPrivate::ActionInfo* data;
    if (array->core.uiUsingInternalBuffer != 0) {  // the entry goes into the built-in storage
        data = &array->buffer.internal[0];
    } else {
        data = array->buffer.pExternal;
    }

    VATSMenuPrivate::ActionInfo* entry = data + index;
    if (entry != nullptr) {
        VATSMenuPrivate_ActionInfo_ctor(entry, amValue);
    }
    return index;
}
}   // namespace ns_BSTArray_VATSMenuPrivate_ActionInfo_BSTSmallArrayHeapAllocator_168_Add

// @f4 0x140be5940  bscore/BSTArray.inl:584
namespace ns_BSTArray_VATSMenuPrivate_ActionInfo_BSTSmallArrayHeapAllocator_168_Add_2 {
// The block of a BSTArray that keeps up to N bytes of elements inside the object.  src: RTTI (class key)
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    void* GetData() { return local ? static_cast<void*>(localData) : heapData; }

    uint32_t capacity : 31;
    uint32_t local : 1;
    union {
        void* heapData;
        char localData[N];
    };
};

// The engine's dynamic array.  src: PC_PDB_2019
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& value);

private:
    // src: PC_PDB_2019
    template <class A1>
    void ConstructItems(uint32_t index, uint32_t count, A1 first);
};

namespace VATSMenuPrivate {
// src: PC_PDB_2019
struct ActionInfo {
public:
    // Built only through ConstructItems; this function uses only its size.

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
};
}

// src: PC_PDB_2019 0x140be5940
template <>
uint32_t BSTArray<VATSMenuPrivate::ActionInfo, BSTSmallArrayHeapAllocator<168 >>::Add(const VATSMenuPrivate::ActionInfo& aValue)
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<168 >> functor(this);
    uint32_t index = AddUninitialized(functor, capacity, sizeof(VATSMenuPrivate::ActionInfo));
    if (index != 0xFFFFFFFF) {
        ConstructItems<const VATSMenuPrivate::ActionInfo&>(index, 1, aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_VATSMenuPrivate_ActionInfo_BSTSmallArrayHeapAllocator_168_Add_2

// @f4 0x140be5a60  game/interface/UIMessageData.h:90
namespace ns_HUDActionPointData_AddSegment {
template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    enum { kLocal = 0x80000000 };
    void* GetData() { return (capacity & kLocal) ? static_cast<void*>(&local) : heap; }
    uint32_t capacity;   // 00
    union {
        void* heap;
        struct { uint64_t q[N / 8]; } local;
    };                   // 08
};
template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase {
public:
    typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;
    uint32_t AddUninitialized() {
        uint32_t uiCapacity = this->capacity;
        BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
        return BSTArrayBase::AddUninitialized(kFunctor, uiCapacity & 0x7fffffff, sizeof(T));
    }
    void Add(const T& aItem) {
        uint32_t uiIndex = AddUninitialized();
        if (uiIndex != uint32_t(-1))
            new (&static_cast<T*>(this->GetData())[uiIndex]) T(aItem);
    }
};
class HUDActionPointData : public HUDDataBase {
public:
    void AddSegment(float afWidth);
    BSTSmallArray<float, 16> SegmentWidths;   // 28
};

// src: PC_PDB_2019 0x140be5a60
void HUDActionPointData::AddSegment(float afWidth) {
    if (SegmentWidths.size < 16)
        SegmentWidths.Add(afWidth);
}
}   // namespace ns_HUDActionPointData_AddSegment

// @f4 0x140be5ae0  bscore/BSTArray.inl:731
namespace ns_BSTArray_float_BSTSmallArrayHeapAllocator_64_AddUninitialized {
// BSTArray_float_BSTSmallArrayHeapAllocator_64_AddUninitialized: adds one uninitialised 4-byte element to a small array with 0x40 bytes of inline
// storage and returns its index.

template <uint32_t N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacity() const { return header & 0x7fffffff; }

    uint32_t header;
    unsigned char storage[N];
    unsigned char pad[0x4];
};

struct SmallUIntArray
{
    uint32_t BSTArray_float_BSTSmallArrayHeapAllocator_64_AddUninitialized();

    BSTSmallArrayHeapAllocator<0x40> allocator;
    BSTArrayBase base;
};

uint32_t SmallUIntArray::BSTArray_float_BSTSmallArrayHeapAllocator_64_AddUninitialized()
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x40> > functor(&allocator);
    return base.AddUninitialized(functor, allocator.capacity(), sizeof(uint32_t));
}
}   // namespace ns_BSTArray_float_BSTSmallArrayHeapAllocator_64_AddUninitialized

// @f4 0x140be5b20  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BGSBodyPart {
struct BSTTupleTESObjectREFRBGSBodyPart;  // BSTTuple<TESObjectREFR*,BGSBodyPart*>
class ScrapHeap;

// BSTArray<BSTTuple<TESObjectREFR*,BGSBodyPart*>, BSScrapArrayAllocator>
struct BSTTupleTESObjectREFRBGSBodyPartArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleTESObjectREFRBGSBodyPartArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSTTuple<TESObjectREFR*,BGSBodyPart*>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BGSBodyPart

// @f4 0x140be5b60  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_ActionInfo_168 {
struct VATSMenuPrivate_ActionInfo;  // VATSMenuPrivate::ActionInfo

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

// BSTArray<VATSMenuPrivate::ActionInfo, BSTSmallArrayHeapAllocator<168>>
struct VATSMenuPrivate_ActionInfoArraySmall168 : BSTSmallArrayHeapAllocator<168>, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t VATSMenuPrivate_ActionInfoArraySmall168::AddUninitialized()
{
    uint32_t currentCapacity = GetCapacity();
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<168>> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 56  /* sizeof(VATSMenuPrivate::ActionInfo) */);
}
}   // namespace ns_BSTArray_AddUninitialized_ActionInfo_168

// @f4 0x140be5ba0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_PotentialVATSTarget {
struct VATSMenuPrivate_PotentialVATSTarget;  // VATSMenuPrivate::PotentialVATSTarget

// BSTArray<VATSMenuPrivate::PotentialVATSTarget, BSTArrayHeapAllocator>
struct VATSMenuPrivate_PotentialVATSTargetArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t VATSMenuPrivate_PotentialVATSTargetArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 32  /* sizeof(VATSMenuPrivate::PotentialVATSTarget) */);
}
}   // namespace ns_BSTArray_AddUninitialized_PotentialVATSTarget

// @f4 0x140be5be0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_3_2944 {
struct BSTSmallArrayVATSMenuPrivate_ActionInfo3;  // BSTSmallArray<VATSMenuPrivate::ActionInfo,3>

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

// BSTArray<BSTSmallArray<VATSMenuPrivate::ActionInfo,3>, BSTSmallArrayHeapAllocator<2944>>
struct BSTSmallArrayVATSMenuPrivate_ActionInfo3ArraySmall2944 : BSTSmallArrayHeapAllocator<2944>, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTSmallArrayVATSMenuPrivate_ActionInfo3ArraySmall2944::AddUninitialized()
{
    uint32_t currentCapacity = GetCapacity();
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<2944>> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 184  /* sizeof(BSTSmallArray<VATSMenuPrivate::ActionInfo,3>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_3_2944

// @f4 0x140be5c20  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_VatsMenuObj {
struct Std_unique_ptrVATSMenuPrivate_VatsMenuObj_FXPartInfo;  // std::unique_ptr<VATSMenuPrivate::VatsMenuObj::FXPartInfo>

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

// BSTArray<std::unique_ptr<VATSMenuPrivate::VatsMenuObj::FXPartInfo>, BSTSmallArrayHeapAllocator<128>>
struct Std_unique_ptrVATSMenuPrivate_VatsMenuObj_FXPartInfoArraySmall128 : BSTSmallArrayHeapAllocator<128>, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Std_unique_ptrVATSMenuPrivate_VatsMenuObj_FXPartInfoArraySmall128::AddUninitialized()
{
    uint32_t currentCapacity = GetCapacity();
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<128>> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(std::unique_ptr<VATSMenuPrivate::VatsMenuObj::FXPartInfo>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_VatsMenuObj

// @f4 0x140be5c60  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_PartInfo {
struct VATSMenuPrivate_PartInfo;  // VATSMenuPrivate::PartInfo

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

// BSTArray<VATSMenuPrivate::PartInfo, BSTSmallArrayHeapAllocator<896>>
struct VATSMenuPrivate_PartInfoArraySmall896 : BSTSmallArrayHeapAllocator<896>, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t VATSMenuPrivate_PartInfoArraySmall896::AddUninitialized()
{
    uint32_t currentCapacity = GetCapacity();
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<896>> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 56  /* sizeof(VATSMenuPrivate::PartInfo) */);
}
}   // namespace ns_BSTArray_AddUninitialized_PartInfo

// @f4 0x140be5cd0  bscore/BSTArray.h:838
namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_26_Allocate {
struct Obj {
    char m_pad_0x0[0x8];
    void* m_value;
};

extern "C" void BSTSmallArrayHeapAllocatorCore_Allocate(void*, int, int, int);
void BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_26_Allocate(Obj* self, int auiSize, int auiElemSize) { BSTSmallArrayHeapAllocatorCore_Allocate(self->m_value, auiSize, auiElemSize, 26); }
}   // namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_26_Allocate

// @f4 0x140be5ce0  bscore/BSTArray.h:838
namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_896_Allocate {
struct Obj {
    char m_pad_0x0[0x8];
    void* m_value;
};

extern "C" void BSTSmallArrayHeapAllocatorCore_Allocate(void*, int, int, int);
void BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_896_Allocate(Obj* self, int auiSize, int auiElemSize) { BSTSmallArrayHeapAllocatorCore_Allocate(self->m_value, auiSize, auiElemSize, 896); }
}   // namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_896_Allocate

// @f4 0x140be5cf0  bscore/BSTArray.h:838
namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_168_Allocate {
struct Obj {
    char m_pad_0x0[0x8];
    void* m_value;
};

extern "C" void BSTSmallArrayHeapAllocatorCore_Allocate(void*, int, int, int);
void BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_168_Allocate(Obj* self, int auiSize, int auiElemSize) { BSTSmallArrayHeapAllocatorCore_Allocate(self->m_value, auiSize, auiElemSize, 168); }
}   // namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_168_Allocate

// @f4 0x140be5d00  bscore/BSTArray.h:838
namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_2944_Allocate {
struct Obj {
    char m_pad_0x0[0x8];
    void* m_value;
};

extern "C" void BSTSmallArrayHeapAllocatorCore_Allocate(void*, int, int, int);
void BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_2944_Allocate(Obj* self, int auiSize, int auiElemSize) { BSTSmallArrayHeapAllocatorCore_Allocate(self->m_value, auiSize, auiElemSize, 2944); }
}   // namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_2944_Allocate

// @f4 0x140be5d10  bscore/BSTSmallArray.inl:36
namespace ns_BSTSmallArrayHeapAllocator_26_Allocate {
void BSTSmallArrayHeapAllocatorCore_Allocate(void*, void*, void*, int);

void BSTSmallArrayHeapAllocator_26_Allocate(void* apArg1, void* auiMinNewSize, void* auiElemSize)
{
    BSTSmallArrayHeapAllocatorCore_Allocate(apArg1, auiMinNewSize, auiElemSize, 0x1a);
}
}   // namespace ns_BSTSmallArrayHeapAllocator_26_Allocate

// @f4 0x140be5d20  bscore/BSTSmallArray.inl:36
namespace ns_BSTSmallArrayHeapAllocator_896_Allocate {
void BSTSmallArrayHeapAllocatorCore_Allocate(void*, void*, void*, int);

void BSTSmallArrayHeapAllocator_896_Allocate(void* apArg1, void* auiMinNewSize, void* auiElemSize)
{
    BSTSmallArrayHeapAllocatorCore_Allocate(apArg1, auiMinNewSize, auiElemSize, 0x380);
}
}   // namespace ns_BSTSmallArrayHeapAllocator_896_Allocate

// @f4 0x140be5d30  bscore/BSTSmallArray.inl:36
namespace ns_BSTSmallArrayHeapAllocator_168_Allocate {
void BSTSmallArrayHeapAllocatorCore_Allocate(void*, void*, void*, int);

void BSTSmallArrayHeapAllocator_168_Allocate(void* apArg1, void* auiMinNewSize, void* auiElemSize)
{
    BSTSmallArrayHeapAllocatorCore_Allocate(apArg1, auiMinNewSize, auiElemSize, 0xa8);
}
}   // namespace ns_BSTSmallArrayHeapAllocator_168_Allocate

// @f4 0x140be5d40  bscore/BSTSmallArray.inl:36
namespace ns_BSTSmallArrayHeapAllocator_2944_Allocate {
void BSTSmallArrayHeapAllocatorCore_Allocate(void*, void*, void*, int);

void BSTSmallArrayHeapAllocator_2944_Allocate(void* apArg1, void* auiMinNewSize, void* auiElemSize)
{
    BSTSmallArrayHeapAllocatorCore_Allocate(apArg1, auiMinNewSize, auiElemSize, 0xb80);
}
}   // namespace ns_BSTSmallArrayHeapAllocator_2944_Allocate

// @f4 0x140be5d50  bscore/bscoremath.inl:80
void BSWrap_int(uint64_t ariVal, uint32_t aiMin, uint32_t aiMax)
{
    if (!(static_cast<int32_t>(aiMin) >= static_cast<int32_t>(aiMax))) {
        const uint32_t value111 = *reinterpret_cast<const uint32_t*>(ariVal);
        if (!(static_cast<int32_t>(value111) >= static_cast<int32_t>(aiMin))) {
            *reinterpret_cast<uint32_t*>(ariVal) = ((aiMax - static_cast<uint32_t>((static_cast<int32_t>(((aiMin - value111) - 1)) % static_cast<int32_t>((aiMax - aiMin))))) - 1);
        } else {
            if (!(static_cast<int32_t>(value111) < static_cast<int32_t>(aiMax))) {
                *reinterpret_cast<uint32_t*>(ariVal) = (static_cast<uint32_t>((static_cast<int32_t>((value111 - aiMin)) % static_cast<int32_t>((aiMax - aiMin)))) + aiMin);
            }
        }
    }
}

// @f4 0x140be5da0  bscore/BSTValueEvent.h:412
namespace ns_BSTValueEventSource_ShowingVATSCritAnim_BroadcastEvent {
struct Request {
    uint8_t value;
    uint8_t hasValue;
};

struct Registry {
    char field_00[8];
};

struct Manager {
    char field_00[0x10];
    Registry registry;
};

struct LockedObject {
    char field_00[8];
    uint8_t value;
    uint8_t hasValue;
    char field_0a[2];
    BSSpinLock lock;
};

extern Manager* BSTSingletonSDMBase_pinstanceS_EventSource_ShowingVATSCritAnim;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ShowingVATSCritAnim;
extern char* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spins);
Manager* BSTGlobalEvent_EventSource_ShowingVATSCritAnim_ctor(void* table, char* name);
void BSTEventSource_ShowingVATSCritAnim_Notify(Registry* registry, Request* request);

inline void Release(BSSpinLock* lock)
{
    if (lock) {
        lock->Unlock();
    }
}

// Sends a request carrying the object's value, if it has one, to the shared manager while holding the lock.
void BSTValueEventSource_ShowingVATSCritAnim_BroadcastEvent(LockedObject* object)
{
    BSSpinLock* lock = &object->lock;
    BSSpinLock_Lock(lock, 0);
    if (object->hasValue) {
        Request request;
        request.value = object->value;
        request.hasValue = 1;
        if (!BSTSingletonSDMBase_pinstanceS_EventSource_ShowingVATSCritAnim)
            BSTSingletonSDMBase_pinstanceS_EventSource_ShowingVATSCritAnim = BSTGlobalEvent_EventSource_ShowingVATSCritAnim_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ShowingVATSCritAnim, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTEventSource_ShowingVATSCritAnim_Notify(&BSTSingletonSDMBase_pinstanceS_EventSource_ShowingVATSCritAnim->registry, &request);
    } else {
        Request request;
        request.hasValue = 0;
        if (!BSTSingletonSDMBase_pinstanceS_EventSource_ShowingVATSCritAnim)
            BSTSingletonSDMBase_pinstanceS_EventSource_ShowingVATSCritAnim = BSTGlobalEvent_EventSource_ShowingVATSCritAnim_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ShowingVATSCritAnim, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTEventSource_ShowingVATSCritAnim_Notify(&BSTSingletonSDMBase_pinstanceS_EventSource_ShowingVATSCritAnim->registry, &request);
    }
    Release(lock);
}
}   // namespace ns_BSTValueEventSource_ShowingVATSCritAnim_BroadcastEvent

// @f4 0x140be5e70  bsmenu/components/BSGFxFunctionHandler.h:98
struct VirtualTable
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    int32_t unk28;
    void* unk30;
};

void BSTFunction_VATSMenuPrivate_VatsMenuObj_CallFlashFunction(void* self)
{
    VirtualTable* vtable = static_cast<VirtualTable*>(self);
    void (*func)(void*) = static_cast<void (*)(void*)>(vtable->unk20);
    func(static_cast<char*>(vtable->unk30) + vtable->unk28);
}

// @f4 0x140be5e80  bscore/BSTArray.inl:1188
namespace ns_BSTArray_float_BSTSmallArrayHeapAllocator_64_Clear {
// BSTArray_float_BSTSmallArrayHeapAllocator_64_Clear: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator {
    void* Data() { return (flags & 0x80000000) ? &local : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
};

struct SmallArray {
    void BSTArray_float_BSTSmallArrayHeapAllocator_64_Clear(bool a_freeMemory);

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 48
};

void SmallArray::BSTArray_float_BSTSmallArrayHeapAllocator_64_Clear(bool abFreeMemory)
{
    if (allocator.Data()) {
        if (abFreeMemory) {
            allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        }
        base.size = 0;
    }
}
}   // namespace ns_BSTArray_float_BSTSmallArrayHeapAllocator_64_Clear

// @f4 0x140be5ec0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTTuple_float_bool_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_BSTTuple_float_bool_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_BSTTuple_float_bool_BSScrapArrayAllocator_Clear(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_BSTTuple_float_bool_BSScrapArrayAllocator_Clear

// @f4 0x140be5ef0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTTuple_TESObjectREFR_BGSBodyPart_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_BSTTuple_TESObjectREFR_BGSBodyPart_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_BSTTuple_TESObjectREFR_BGSBodyPart_BSScrapArrayAllocator_Clear(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_BSTTuple_TESObjectREFR_BGSBodyPart_BSScrapArrayAllocator_Clear

// @f4 0x140be5fe0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_VATSMenuPrivate_PotentialVATSTarget_BSTArrayHeapAllocator_Clear {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

static inline void HeapFree(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Instance_cbuffer.Deallocate(memory, false);
}

struct Shared_VatsEffectTarget_dtor {
    uint32_t refCount;
};

void VatsEffectTarget_dtor(Shared_VatsEffectTarget_dtor* object);

struct Entry_BSTArray_VATSMenuPrivate_PotentialVATSTarget_BSTArrayHeapAllocator_Clear {
    void* unk00;
    void* unk08;
    Shared_VatsEffectTarget_dtor* object;
    void* unk18;
};

struct EntryArray_BSTArray_VATSMenuPrivate_PotentialVATSTarget_BSTArrayHeapAllocator_Clear : BSTArrayHeapAllocator, BSTArrayBase {};

void BSTArray_VATSMenuPrivate_PotentialVATSTarget_BSTArrayHeapAllocator_Clear(EntryArray_BSTArray_VATSMenuPrivate_PotentialVATSTarget_BSTArrayHeapAllocator_Clear* self, bool abFreeMemory)
{
    if (self->data) {
        uint32_t size = self->size;
        if (size) {
            Entry_BSTArray_VATSMenuPrivate_PotentialVATSTarget_BSTArrayHeapAllocator_Clear* e = (Entry_BSTArray_VATSMenuPrivate_PotentialVATSTarget_BSTArrayHeapAllocator_Clear*)self->data;
            size_t n = size;
            do {
                Shared_VatsEffectTarget_dtor* object = e->object;
                if (object) {
                    if (_InterlockedDecrement((long*)&object->refCount) == 0) {
                        VatsEffectTarget_dtor(object);
                        HeapFree(object);
                    }
                }
                ++e;
                --n;
            } while (n);
        }
        if (abFreeMemory)
            self->Deallocate();
        self->size = 0;
    }
}
}   // namespace ns_BSTArray_VATSMenuPrivate_PotentialVATSTarget_BSTArrayHeapAllocator_Clear

// @f4 0x140be60a0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_VATSMenuPrivate_TargetHeading_BSTArrayHeapAllocator_Clear {
struct VATSMenuPrivate_TargetHeading;  // VATSMenuPrivate::TargetHeading

// BSTArray<VATSMenuPrivate::TargetHeading, BSTArrayHeapAllocator>
struct VATSMenuPrivate_TargetHeadingArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void VATSMenuPrivate_TargetHeadingArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_VATSMenuPrivate_TargetHeading_BSTArrayHeapAllocator_Clear

// @f4 0x140be60d0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_ActionInfo {
// src: PC_PDB_2019 0x140be60d0
// void BSTArray<BSTSmallArray<VATSMenuPrivate::ActionInfo,3>, BSTSmallArrayHeapAllocator<2944> >::Clear(bool)
// (Game/Interface/Menus/VATSMenu.cpp): destroys the elements and, when asked, frees the storage; the array is then
// empty.

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void Clear(bool abFreeMemory)
    {
        if (this->GetBuffer()) {
            DestructItems(0, this->size);
            if (abFreeMemory)
                this->Deallocate();
            this->size = 0;
        }
    }

private:
    void DestructItems(unsigned int auiStart, unsigned int auiCount);
};

// src: PC_PDB_2019 (BSTSmallArray<T, N>)
template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
};

namespace VATSMenuPrivate {

// src: PC_PDB_2019 (VATSMenuPrivate::ActionInfo, reduced)
struct ActionInfo
{
    char data[0x38];
};

}   // namespace VATSMenuPrivate

template void BSTArray<BSTSmallArray<VATSMenuPrivate::ActionInfo, 3>, BSTSmallArrayHeapAllocator<2944> >::Clear(
    bool abFreeMemory);
}   // namespace ns_BSTArray_Clear_ActionInfo

// @f4 0x140be6130  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_VatsMenuObj {
// src: PC_PDB_2019 0x140be6130
// void BSTArray<std::unique_ptr<VATSMenuPrivate::VatsMenuObj::FXPartInfo>, BSTSmallArrayHeapAllocator<128> >
// ::Clear(bool abFreeMemory) (Game/Interface/Menus/VATSMenu.cpp): deletes the part infos and, when asked, frees the
// storage.

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void Clear(bool abFreeMemory)
    {
        if (this->GetBuffer()) {
            unsigned int count = this->size;
            T* items = (T*)this->GetBuffer();
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            if (abFreeMemory)
                this->Deallocate();
            this->size = 0;
        }
    }
};

namespace VATSMenuPrivate {

// src: PC_PDB_2019 (VATSMenuPrivate::VatsMenuObj)
class VatsMenuObj
{
public:
    // src: PC_PDB_2019 (VATSMenuPrivate::VatsMenuObj::FXPartInfo, reduced)
    class FXPartInfo
    {
    public:
        virtual ~FXPartInfo();
    };
};

}   // namespace VATSMenuPrivate

template void BSTArray<std::unique_ptr<VATSMenuPrivate::VatsMenuObj::FXPartInfo>, BSTSmallArrayHeapAllocator<128> >::Clear(
    bool abFreeMemory);
}   // namespace ns_BSTArray_Clear_VatsMenuObj

// @f4 0x140be61c0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_VATSMenuPrivate_PartInfo_BSTSmallArrayHeapAllocator_896_Clear {
// src: PC_PDB_2019 0x140be61c0
// void BSTArray<VATSMenuPrivate::PartInfo, BSTSmallArrayHeapAllocator<896> >::Clear(bool)
// (Game/Interface/Menus/VATSMenu.cpp): destroys the elements and, when asked, frees the storage; the array is then
// empty.

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void Clear(bool abFreeMemory)
    {
        if (this->GetBuffer()) {
            DestructItems(0, this->size);
            if (abFreeMemory)
                this->Deallocate();
            this->size = 0;
        }
    }

private:
    void DestructItems(unsigned int auiStart, unsigned int auiCount);
};

// src: PC_PDB_2019 (BSTSmallArray<T, N>)
template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
};

namespace VATSMenuPrivate {

// src: PC_PDB_2019 (VATSMenuPrivate::PartInfo, reduced)
class PartInfo
{
public:
    char data[0x38];
};

}   // namespace VATSMenuPrivate

template void BSTArray<VATSMenuPrivate::PartInfo, BSTSmallArrayHeapAllocator<896> >::Clear(bool abFreeMemory);
}   // namespace ns_BSTArray_VATSMenuPrivate_PartInfo_BSTSmallArrayHeapAllocator_896_Clear

// @f4 0x140be6220  bscore/BSTArray.inl:1188
namespace ns_BSTArray_bool_BSTSmallArrayHeapAllocator_26_Clear {
// BSTArray_bool_BSTSmallArrayHeapAllocator_26_Clear: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator {
    void* Data() { return (flags & 0x80000000) ? &local : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
};

struct SmallArray {
    void BSTArray_bool_BSTSmallArrayHeapAllocator_26_Clear(bool a_freeMemory);

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 28
};

void SmallArray::BSTArray_bool_BSTSmallArrayHeapAllocator_26_Clear(bool abFreeMemory)
{
    if (allocator.Data()) {
        if (abFreeMemory) {
            allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        }
        base.size = 0;
    }
}
}   // namespace ns_BSTArray_bool_BSTSmallArrayHeapAllocator_26_Clear

// @f4 0x140be63b0  bscore/BSTArray.h:847
namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_26_Deallocate {
class PinnedArrayAllocator;
void BSTSmallArrayHeapAllocatorCore_Deallocate(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_26_Deallocate();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_26_Deallocate()
{
    BSTSmallArrayHeapAllocatorCore_Deallocate(allocator);
}
}   // namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_26_Deallocate

// @f4 0x140be63c0  bscore/BSTArray.h:847
namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_896_Deallocate {
class PinnedArrayAllocator;
void BSTSmallArrayHeapAllocatorCore_Deallocate(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_896_Deallocate();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_896_Deallocate()
{
    BSTSmallArrayHeapAllocatorCore_Deallocate(allocator);
}
}   // namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_896_Deallocate

// @f4 0x140be63d0  bscore/BSTArray.h:847
namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_168_Deallocate {
class PinnedArrayAllocator;
void BSTSmallArrayHeapAllocatorCore_Deallocate(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_168_Deallocate();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_168_Deallocate()
{
    BSTSmallArrayHeapAllocatorCore_Deallocate(allocator);
}
}   // namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_168_Deallocate

// @f4 0x140be63e0  bscore/BSTArray.h:847
namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_2944_Deallocate {
class PinnedArrayAllocator;
void BSTSmallArrayHeapAllocatorCore_Deallocate(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_2944_Deallocate();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_2944_Deallocate()
{
    BSTSmallArrayHeapAllocatorCore_Deallocate(allocator);
}
}   // namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_2944_Deallocate

// @f4 0x140be63f0  bscore/BSTSmallArray.inl:59
namespace ns_BSTSmallArrayHeapAllocator_26_Deallocate {
void BSTSmallArrayHeapAllocatorCore_Deallocate();

void BSTSmallArrayHeapAllocator_26_Deallocate(void)
{
    BSTSmallArrayHeapAllocatorCore_Deallocate();
    return;
}
}   // namespace ns_BSTSmallArrayHeapAllocator_26_Deallocate

// @f4 0x140be6400  bscore/BSTSmallArray.inl:59
void BSTSmallArrayHeapAllocatorCore_Deallocate();

void BSTSmallArrayHeapAllocator_896_Deallocate(void)
{
    BSTSmallArrayHeapAllocatorCore_Deallocate();
    return;
}

// @f4 0x140be6410  bscore/BSTSmallArray.inl:59
namespace ns_BSTSmallArrayHeapAllocator_168_Deallocate {
void BSTSmallArrayHeapAllocatorCore_Deallocate();

void BSTSmallArrayHeapAllocator_168_Deallocate(void)
{
    BSTSmallArrayHeapAllocatorCore_Deallocate();
    return;
}
}   // namespace ns_BSTSmallArrayHeapAllocator_168_Deallocate

// @f4 0x140be6420  bscore/BSTSmallArray.inl:59
namespace ns_BSTSmallArrayHeapAllocator_2944_Deallocate {
void BSTSmallArrayHeapAllocatorCore_Deallocate();

void BSTSmallArrayHeapAllocator_2944_Deallocate(void)
{
    BSTSmallArrayHeapAllocatorCore_Deallocate();
    return;
}
}   // namespace ns_BSTSmallArrayHeapAllocator_2944_Deallocate

// @f4 0x140be6430  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_float_BSTSmallArrayHeapAllocator_64_DestructItems()
{
}

// @f4 0x140be6440  bscore/BSTArray.inl:1452
namespace ns_BSTArray_BSTTuple_float_bool_BSScrapArrayAllocator_DestructItems {
// Does nothing (an empty override or callback).
void BSTArray_BSTTuple_float_bool_BSScrapArrayAllocator_DestructItems()
{
}
}   // namespace ns_BSTArray_BSTTuple_float_bool_BSScrapArrayAllocator_DestructItems

// @f4 0x140be6450  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_BGSBodyPart()
{
}

// @f4 0x140be6460  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_ActionInfo_168 {
struct NiRefObject
{
    virtual void unknown000();
    virtual void DeleteThis();
    long m_uiRefCount;
};

struct Holder
{
    uint8_t unknown000[0x20];
    NiRefObject refCounted;
};

struct Element
{
    Holder* unknown000;
    uint8_t DeleteThis[8];
    NiRefObject* unknown010;
    uint8_t unknown018[0x20];
};

struct ElementArray
{
    uint32_t flags;
    uint8_t unknown004[4];
    Element* elements;
};

void BSTArray_DestructItems_ActionInfo_168(ElementArray* object, uint32_t aiStartIndex, uint32_t aiCount)
{
    Element* base;
    if (object->flags & 0x80000000)
        base = (Element*)&object->elements;
    else
        base = object->elements;
    Element* current = base + aiStartIndex;
    for (uint32_t i = 0; i < aiCount; ++i)
    {
        NiRefObject* item = current->unknown010;
        if (item != NULL)
        {
            if (InterlockedDecrement(&item->m_uiRefCount) == 0)
                item->DeleteThis();
        }
        Holder* holder = current->unknown000;
        if (holder != NULL)
        {
            NiRefObject* target = &holder->refCounted;
            if ((InterlockedDecrement(&target->m_uiRefCount) & 0x3ff) == 0)
                target->DeleteThis();
        }
        ++current;
    }
}
}   // namespace ns_BSTArray_DestructItems_ActionInfo_168

// @f4 0x140be64e0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_PotentialVATSTarget {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager*, int*) throw();
extern void MemoryManager_Deallocate(MemoryManager*, void*, bool) throw();

class VatsEffectTarget;
extern void VatsEffectTarget_dtor(VatsEffectTarget*) throw();

class VatsEffectTarget {
    long refCount;
public:
    long DecRef() {
        return _InterlockedDecrement(&refCount);
    }
    ~VatsEffectTarget() { VatsEffectTarget_dtor(this); }
    static void operator delete(void* object) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
    }
};

template<class T> class BSTSmartPointer {
    T* ptr;
public:
    ~BSTSmartPointer() {
        T* old = ptr;
        if (old && old->DecRef() == 0)
            delete old;
    }
};

namespace VATSMenuPrivate {
    struct PotentialVATSTarget {
        unsigned targetHandle;
        size_t targetIndex;
        BSTSmartPointer<VatsEffectTarget> effectTarget;
        float distance;
        bool selected;
    };
}

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

template<>
// src: PC_PDB_2019 0x140be64e0
void BSTArray<VATSMenuPrivate::PotentialVATSTarget, BSTArrayHeapAllocator>::DestructItems(
    unsigned aiStartIndex, unsigned aiCount)
{
    using VATSMenuPrivate::PotentialVATSTarget;
    PotentialVATSTarget* item = static_cast<PotentialVATSTarget*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++item)
        item->~PotentialVATSTarget();
}
}   // namespace ns_BSTArray_DestructItems_PotentialVATSTarget

// @f4 0x140be66a0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_VatsMenuObj {
struct FXPartInfo
{
    virtual void unknown000(int value);
};

struct ElementArray
{
    uint32_t flags;
    uint8_t unknown004[4];
    FXPartInfo* elements;
};

void BSTArray_DestructItems_VatsMenuObj(ElementArray* object, uint32_t aiStartIndex, uint32_t aiCount)
{
    FXPartInfo** elements;
    if (object->flags & 0x80000000)
        elements = &object->elements;
    else
        elements = (FXPartInfo**)object->elements;
    FXPartInfo** current = elements + aiStartIndex;
    for (uint32_t i = 0; i < aiCount; ++i)
    {
        FXPartInfo* element = *current;
        if (element != NULL)
            element->unknown000(1);
        ++current;
    }
}
}   // namespace ns_BSTArray_DestructItems_VatsMenuObj

// @f4 0x140be6700  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_PartInfo {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager*, int*) throw();
extern void MemoryManager_Deallocate(MemoryManager*, void*, bool) throw();

class VatsEffectTarget;
extern void VatsEffectTarget_dtor(VatsEffectTarget*) throw();

class VatsEffectTarget {
    long refCount;
public:
    long DecRef() {
        return _InterlockedDecrement(&refCount);
    }
    ~VatsEffectTarget() { VatsEffectTarget_dtor(this); }
    static void operator delete(void* object) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
    }
};

class BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy> class BSTSmartPointer {
    T* ptr;
public:
    ~BSTSmartPointer() {
        T* old = ptr;
        if (old && old->DecRef() == 0)
            delete old;
    }
};


class BGSBodyPart;
class VATSMenuPrivate {
public:
    class PartInfo {
        const BGSBodyPart* pPart;
        NiPointer<NiAVObject> spPartObj;
        BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount> spVatsEffectTarget;
        unsigned OcclusionResults[2];
        unsigned __int64 hPartRaycast;
        float fPercentVisible, fChanceToHit, fChanceToHitMod;
        bool bChanceUIDirty, bRaycastSuccess;
    };
};

template<unsigned Bytes> class BSTSmallArrayHeapAllocator {
protected:
    unsigned capacity : 31;
    unsigned isLocal : 1;
    union {
        void* heap;
        unsigned char local[Bytes];
    };
    void* GetData() { return isLocal ? local : heap; }
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

template<>
// src: PC_PDB_2019 0x140be6700
void BSTArray<VATSMenuPrivate::PartInfo, BSTSmallArrayHeapAllocator<896>>::DestructItems(
    unsigned aiStartIndex, unsigned aiCount)
{
    typedef VATSMenuPrivate::PartInfo PartInfo;
    PartInfo* item = static_cast<PartInfo*>(GetData()) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i)
        item[i].~PartInfo();
}
}   // namespace ns_BSTArray_DestructItems_PartInfo

// @f4 0x140be6890  bscore/BSTArray.inl:1486
namespace ns_BSTArray_BSTTuple_float_bool_BSScrapArrayAllocator_InitialReserve {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_BSTTuple_float_bool_BSScrapArrayAllocator_InitialReserve(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray::BSTArray_BSTTuple_float_bool_BSScrapArrayAllocator_InitialReserve(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, sizeof(void*));
}
}   // namespace ns_BSTArray_BSTTuple_float_bool_BSScrapArrayAllocator_InitialReserve

// @f4 0x140be68d0  bscore/BSTArray.inl:1486
namespace ns_BSTArray_InitialReserve_BGSBodyPart {
class ScrapArray : public BSScrapArrayAllocator
{
public:
    void BSTArray_InitialReserve_BGSBodyPart(uint32_t count);

    BSTArrayBase base;      // 0x18
};

// BSTArrayBase member (not declared in BSTArray.h yet): sizes the block for count items.
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// Reserves room for count 16-byte items.
void ScrapArray::BSTArray_InitialReserve_BGSBodyPart(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 0x10);
}
}   // namespace ns_BSTArray_InitialReserve_BGSBodyPart

// @f4 0x140be6910  bscore/BSTArray.inl:1486
namespace ns_BSTArray_InitialReserve_ActionInfo_168 {
void BSTArrayBase_InitialReserve(char*, void*, uint32_t, uint32_t);
extern char BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_168_vftable[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTArray_InitialReserve_ActionInfo_168(char* self, uint32_t aiReserveSize)
{
    struct Local20 {
        char* f0;
        char* f8;
    };
    Local20 out1;
    out1.f8 = self;
    out1.f0 = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_168_vftable;
    BSTArrayBase_InitialReserve((self + 0xB0), &out1, aiReserveSize, 0x38);
}
}   // namespace ns_BSTArray_InitialReserve_ActionInfo_168

// @f4 0x140be6950  bscore/BSTArray.inl:1486
namespace ns_BSTArray_InitialReserve_3_2944 {
// Small-array heap allocator whose inline buffer holds 16 elements of 184 bytes.
// src: RTTI (vtable ??_7?$BSTArrayAllocatorFunctor@V?$BSTSmallArrayHeapAllocator@$0LIA@@@@@6B@)
template <int InlineBytes>
class BSTSmallArrayHeapAllocator {
public:
    uint8_t inlineBuffer[InlineBytes];
    void* heapBlock;
};

// Grows an array's storage.  src: modding community (BSTArrayBase methods)
extern "C" void BSTArrayBase_InitialReserve(void* array, BSTArrayBase::IAllocatorFunctor* allocator,
                              uint32_t count, uint32_t itemSize);

// The allocator occupies the first 0xb88 bytes of the object; the array follows it.
// src: RTTI (allocator type) and the accessed offsets
struct SmallArrayOwner {
    BSTSmallArrayHeapAllocator<2944> allocator;
    BSTArrayBase array;

    void BSTArray_InitialReserve_3_2944(uint32_t count);
};

void SmallArrayOwner::BSTArray_InitialReserve_3_2944(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<2944> > functor(&allocator);
    BSTArrayBase_InitialReserve(&array, &functor, aiReserveSize, 0xb8);
}
}   // namespace ns_BSTArray_InitialReserve_3_2944

// @f4 0x140be6990  bscore/BSTArray.inl:1486
namespace ns_BSTArray_InitialReserve_VatsMenuObj {
void BSTArrayBase_InitialReserve(char*, void*, uint32_t, uint32_t);
extern char BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_128_vftable[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTArray_InitialReserve_VatsMenuObj(char* self, uint32_t aiReserveSize)
{
    struct Local20 {
        char* f0;
        char* f8;
    };
    Local20 out1;
    out1.f8 = self;
    out1.f0 = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_128_vftable;
    BSTArrayBase_InitialReserve((self + 0x88), &out1, aiReserveSize, 8);
}
}   // namespace ns_BSTArray_InitialReserve_VatsMenuObj

// @f4 0x140be69d0  bscore/BSTArray.inl:1486
void BSTArrayBase_InitialReserve(char*, void*, uint32_t, uint32_t);
extern char BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_896_vftable[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTArray_InitialReserve_PartInfo(char* self, uint32_t aiReserveSize)
{
    struct Local20 {
        char* f0;
        char* f8;
    };
    Local20 out1;
    out1.f8 = self;
    out1.f0 = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_896_vftable;
    BSTArrayBase_InitialReserve((self + 0x388), &out1, aiReserveSize, 0x38);
}

// @f4 0x140be6a10  bscore/BSTArray.inl:1486
namespace ns_BSTArray_bool_BSTSmallArrayHeapAllocator_26_InitialReserve {
// A heap block with room for N bytes of inline storage.  src: RTTI (class key and template argument)
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlags;
    union {
        void* heap;
        char local[N];
    } storage;
};

// A byte array with 26 bytes of inline storage.
struct BSTSmallByteArray : BSTSmallArrayHeapAllocator<26> {
    BSTArrayBase base;
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity,
                   uint32_t itemSize);

// src: reasoned name (grows the small byte array to hold at least capacity items)
void BSTSmallByteArray_Reserve(BSTSmallByteArray* array, uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<26> > functor(array);
    BSTArrayBase_InitialReserve(&array->base, functor, aiReserveSize, 1);
}
}   // namespace ns_BSTArray_bool_BSTSmallArrayHeapAllocator_26_InitialReserve

// @f4 0x140be6a50  bscore/BSTArray.inl:1495
namespace ns_BSTArray_BSTTuple_float_bool_BSScrapArrayAllocator_InitialSetup {
uint64_t BSTArrayBase_InitialReserve(uint64_t, uint64_t, uint32_t, uint32_t);

extern unsigned char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];

void BSTArray_BSTTuple_float_bool_BSScrapArrayAllocator_InitialSetup(uint64_t self, uint32_t aiReserveSize, uint32_t aiInitialSize)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    localState1.value2 = self;
    *reinterpret_cast<uint32_t*>(self + 0x18) = 0;
    localState1.value1 = reinterpret_cast<uintptr_t>(BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable);
    const uint64_t callResult1 = BSTArrayBase_InitialReserve(self + 0x18, reinterpret_cast<uintptr_t>(&localState1), (aiReserveSize > aiInitialSize) ? aiReserveSize : aiInitialSize, 8);
    if (!(static_cast<uint8_t>(callResult1) == 0)) {
        if (!(aiInitialSize == 0)) {
            *reinterpret_cast<uint32_t*>(self + 0x18) = aiInitialSize;
            return;
        }
        return;
    }
    return;
}
}   // namespace ns_BSTArray_BSTTuple_float_bool_BSScrapArrayAllocator_InitialSetup

// @f4 0x140be6ab0  game/interface/menus/VATSMenu.cpp:748
namespace ns_VATSMenuPrivate_PartInfo_IssueOcclusionQueries {
void VatsEffectTarget_CreateOcclusionQueries(char*);
void TaskQueueInterface_QueueVATSOcclusionQuery(char*, char*);
void VATSMenuPrivate_PartInfo_IssueRaycast(char*);
extern char* TaskQueueInterface_pInstance;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void VATSMenuPrivate_PartInfo_IssueOcclusionQueries(char* self)
{
    char* value1 = *reinterpret_cast<char**>((self + 0x10));
    char* value2 = *reinterpret_cast<char**>((value1 + 0x88));
    if (value2 == 0) {
        char* value3 = *reinterpret_cast<char**>((value1 + 0x90));
        if (value3 == 0) {
            VatsEffectTarget_CreateOcclusionQueries(value1);
            char* value5 = TaskQueueInterface_pInstance;
            TaskQueueInterface_QueueVATSOcclusionQuery(value5, (self + 0x10));
        }
    }
    VATSMenuPrivate_PartInfo_IssueRaycast(self);
}
}   // namespace ns_VATSMenuPrivate_PartInfo_IssueOcclusionQueries

// @f4 0x140be6b00  game/interface/menus/VATSMenu.cpp:721
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatTwo")
namespace ns_VATSMenuPrivate_PartInfo_IssueRaycast {
#define g_vectorfConstants g_vectorfConstants_2
#define hkSse_floatTwo hkMath_hkSse_floatTwo

extern __declspec(align(16)) const __m128 vBS2HkScaleSC_VATSMenu;
extern __declspec(align(16)) const __m128 DirectX_g_XMMask3;
extern float fBS2HkScaleSC_VATSMenu;

struct __declspec(align(16)) NiPoint3A : NiPoint3 {
    NiPoint3A() {}
    hkVector4f ToHavok() const {
        hkVector4f result;
        result.m_quad = _mm_and_ps(_mm_mul_ps(_mm_load_ps(&x), vBS2HkScaleSC_VATSMenu), DirectX_g_XMMask3);
        return result;
    }
};

struct NiTransform {
    float rotate[12];
    NiPoint3 translate;
    float scale;
};
class NiAVObject : public NiRefObject {
public:
    char pad10[0x70 - 0x10];
    NiTransform world;
};

extern PlayerCamera* BSTSingletonSDMBase_pinstanceS_PlayerCamera;

struct bhkCollisionQueryResultHandle {
    unsigned long long data;
    bhkCollisionQueryResultHandle() {}
};

struct hkcdRay;
static __forceinline void hkcdRay_setDirection(const hkVector4f& direction, const hkSimdFloat32& fraction, hkcdRay* __restrict ray);
struct hkcdRay {
    hkVector4f m_origin, m_direction, m_invDirection;
    __forceinline void setEndPoints(const hkVector4f& start, const hkVector4f& end, const hkSimdFloat32& fraction = hkSimdFloat32::getConstant(HK_QUADREAL_1)) {
        hkVector4f direction;
        direction.setSub(end, start);
        hkcdRay_setDirection(direction, fraction, this);
        m_origin = start;
    }
};
static __forceinline void hkcdRay_setDirection(const hkVector4f& direction, const hkSimdFloat32& fraction, hkcdRay* __restrict ray) {
    hkVector4f directionV;
    directionV.setXYZ_W(direction, fraction);
    directionV.zeroIfTrue(directionV.equalZero());
    hkVector4f invDirection;
    invDirection.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(directionV);
    invDirection.setInt24W(int(directionV.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>()));
    ray->m_direction = directionV;
    ray->m_invDirection = invDirection;
}
class hknpCollisionFilter;
struct hknpQueryFilterData {
    hkHandle<unsigned short, 0xffff, struct MaterialTag> m_materialId;
    hkPadSpu<unsigned> m_collisionFilterInfo;
    hkPadSpu<hkUlong> m_userData;
    hknpQueryFilterData() : m_materialId(hkHandle<unsigned short, 0xffff, struct MaterialTag>::invalid()), m_collisionFilterInfo(0), m_userData(0) {}
};
struct hknpCollisionQuery {
    hkPadSpu<hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkUint8 m_levelOfDetail;
    hknpCollisionQuery() { m_filter = 0; m_levelOfDetail = 0; }
};
struct hknpRayCastQuery : hknpCollisionQuery {
    hkcdRay m_ray;
    unsigned m_flags;
    hknpRayCastQuery() : m_flags(0) {}
    hknpRayCastQuery(const hkVector4f& start, const hkVector4f& end) { m_ray.setEndPoints(start, end); m_flags = 0; }
};

class bhkCollisionQueryRequest {
public:
    bhkCollisionQueryRequest(const hknpRayCastQuery& query, unsigned char type) throw();
    char pad00[0x30];
    unsigned long long layerMask;
    hkRefPtr<hkReferencedObject> userData;
    char pad40[0x44 - 0x40];
    unsigned pad44 : 7;
    unsigned flag : 1;
    unsigned pad45 : 24;
};
namespace bhkCollisionQuery {
bhkCollisionQueryResultHandle RequestQuery(const bhkCollisionQueryRequest& req) throw();
}

class CFilter {
public:
    CFilter() {}
    unsigned short layer;
    unsigned short group;
};
class Actor {
public:
    CFilter GetCollisionFilter() const throw();
};
extern Actor* pPlayer_2;

struct BSTSmartPointerIntrusiveRefCount;
template<class T, class RefMan>
class BSTSmartPointer {
public:
    T* ptr;
};

namespace VATSMenuPrivate {
struct PartInfo {
    const BGSBodyPart* pPart;
    NiPointer<NiAVObject> spPartObj;
    BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount> spVatsEffectTarget;
    unsigned OcclusionResults[2];
    bhkCollisionQueryResultHandle hPartRaycast;
    float fPercentVisible;
    float fChanceToHit;
    float fChanceToHitMod;
    bool bChanceUIDirty;
    bool bRaycastSuccess;
    void IssueRaycast();
};
}

// src: PC_PDB_2019 0x140be6b00
void VATSMenuPrivate::PartInfo::IssueRaycast() {
    if (spPartObj) {
        NiPoint3A camPos;
        BSTSingletonSDMBase_pinstanceS_PlayerCamera->GetCameraPosition(camPos, true);
        hkVector4f raycastToHK;
        raycastToHK(0) = spPartObj->world.translate.x * fBS2HkScaleSC_VATSMenu;
        raycastToHK(1) = spPartObj->world.translate.y * fBS2HkScaleSC_VATSMenu;
        raycastToHK(2) = spPartObj->world.translate.z * fBS2HkScaleSC_VATSMenu;
        raycastToHK(3) = 0.0f;
        hknpRayCastQuery raycastInput(camPos.ToHavok(), raycastToHK);
        raycastInput.m_filterData.m_collisionFilterInfo = pPlayer_2->GetCollisionFilter().group << 16;
        bhkCollisionQueryRequest req(raycastInput, 1);
        req.flag = 0;
        req.layerMask = 0x28026616;
        req.flag = 1;
        hPartRaycast = bhkCollisionQuery::RequestQuery(req);
    }
}
}   // namespace ns_VATSMenuPrivate_PartInfo_IssueRaycast
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x140be6cf0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BSTSmallArray {
struct BSTSmallArrayVATSMenuPrivate_ActionInfo3;  // BSTSmallArray<VATSMenuPrivate::ActionInfo,3>

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

// BSTArray<BSTSmallArray<VATSMenuPrivate::ActionInfo,3>, BSTSmallArrayHeapAllocator<2944>>
struct BSTSmallArrayVATSMenuPrivate_ActionInfo3ArraySmall2944 : BSTSmallArrayHeapAllocator<2944>, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
    // The items: the local storage while the flag is set, else the heap block.  src: reasoned
    void* GetData() { return (capacityAndFlag & 0x80000000) ? localData : heapData; }
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTSmallArrayVATSMenuPrivate_ActionInfo3ArraySmall2944::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(GetData(), aiDestIndex, aiSrcIndex, aiCount, 184  /* sizeof(BSTSmallArray<VATSMenuPrivate::ActionInfo,3>) */);
}
}   // namespace ns_BSTArray_MoveItems_BSTSmallArray

// @f4 0x140be6d30  bscore/bstevent.h:207
namespace ns_BSTEventSource_ShowingVATSCritAnim_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_ShowingVATSCritAnim_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_ShowingVATSCritAnim_Notify(const UnknownEvent* arEvent)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_ShowingVATSCritAnim_Notify

// @f4 0x140be7030  bscore/bstevent.h:207
namespace ns_BSTEventSource_VATSCommandTargetEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_VATSCommandTargetEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_VATSCommandTargetEvent_Notify(const UnknownEvent* arEvent)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_VATSCommandTargetEvent_Notify

// @f4 0x140be7330  bscore/bstevent.h:207
namespace ns_BSTEventSource_VATSForcedEnemyHealthPercentEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_VATSForcedEnemyHealthPercentEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_VATSForcedEnemyHealthPercentEvent_Notify(const UnknownEvent* arEvent)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_VATSForcedEnemyHealthPercentEvent_Notify

// @f4 0x140be7630  bscore/bsweightedrandom.h:76
namespace ns_BSWeightedRandom_BGSBodyPartDefs_LIMB_ENUM_26_PickResult {
uint32_t BSRandom_UnsignedInt_uint(uint32_t value) throw();

struct Weights
{
    uint32_t values[26];        // 0x00
    uint32_t counts[1];         // 0x68
    uint32_t pad6c[0xd0 / 4 - 0x1b];
    uint32_t seed;              // 0xd0
    uint32_t count;             // 0xd4
};

uint32_t BSWeightedRandom_BGSBodyPartDefs_LIMB_ENUM_26_PickResult(Weights* self)
{
    uint32_t roll = BSRandom_UnsignedInt_uint(self->seed);
    uint32_t result = 0;
    for (uint32_t i = 0; i < self->count; ++i)
    {
        uint32_t c = self->counts[i];
        if (roll < c)
        {
            result = self->values[i];
            break;
        }
        roll -= c;
    }
    return result;
}
}   // namespace ns_BSWeightedRandom_BGSBodyPartDefs_LIMB_ENUM_26_PickResult

// @f4 0x140be7680  game/interface/menus/VATSMenu.cpp:960
extern float fDirectionalDeadzone_uValue_str;
extern float appTimer_fRealTimeDelta;
extern uint64_t NiPoint2_ZERO;

struct ThumbstickInputHandler
{
    uint64_t Input;
    float fHeldTimeSec;
    bool bInputAllowed;
    void Process(float x, float y);
};

struct Components
{
    float x;
    float y;
};

void ThumbstickInputHandler::Process(float x, float y)
{
    Components components;
    components.x = x;
    components.y = y;
    float lengthSquared = x * x + y * y;
    float limit = fDirectionalDeadzone_uValue_str * fDirectionalDeadzone_uValue_str;
    if (lengthSquared >= limit)
    {
        float distance = appTimer_fRealTimeDelta + fHeldTimeSec;
        uint64_t* source = bInputAllowed == 0 ? &NiPoint2_ZERO : (uint64_t*)&components;
        fHeldTimeSec = distance;
        Input = *source;
    }
    else
    {
        fHeldTimeSec = 0.0f;
        uint64_t initial = NiPoint2_ZERO;
        bInputAllowed = true;
        Input = initial;
    }
}

// @f4 0x140be7790  game/interface/menus/VATSMenu.cpp:762
namespace ns_VATSMenuPrivate_PartInfo_ProcessOcclusionQueries {
struct bhkCollisionQueryRequest;


class hknpCollisionResult;

struct VatsEffectTarget
{
    uint8_t pad[0x98];
    uint32_t m98; // +0x98
    uint32_t m9c; // +0x9c
};

struct PartInfo
{
    const void* pPart;
    void* spPartObj;
    VatsEffectTarget* spVatsEffectTarget;
    uint32_t OcclusionResults[2];
    bhkCollisionQueryResultHandle hPartRaycast;
    float fPercentVisible;
    float fChanceToHit;
    float fChanceToHitMod;
    bool bChanceUIDirty;
    bool bRaycastSuccess;

    bool ProcessOcclusionQueries() const;
};

struct BodyInfo
{
    uint32_t shapeKey;
    uint16_t materialId;
    uint16_t pad;
    uint32_t bodyId;
    uint32_t filterInfo;
    uint64_t userData;
};

struct CollectorHit
{
    __m128 position;
    __m128 normal;
    uint32_t fraction;
    uint32_t pad24;
    BodyInfo queryBodyInfo;
    BodyInfo hitBodyInfo;
    uint64_t tail;
};

extern unsigned char hknpAllHitsCollector_vftable[];
extern float real_3f800000;
extern __m128 g_vectorfConstants_34_m128_f32_0;
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;
extern void* VATSGlassOccludeMaterial_pForm;
extern void* pPlayer_2;

struct Collector
{
    void** vtablePtr;
    int32_t hints;
    uint32_t padC;
    __m128 earlyOut;
    void* data;
    int32_t size;
    int32_t capacity;
    CollectorHit hits[10];

    Collector()
        : hints(0),
          vtablePtr((void**)hknpAllHitsCollector_vftable),
          capacity((int32_t)0x8000000a),
          data(hits)
    {
    }
};

int bhkCollisionQuery_GetResults(const bhkCollisionQueryResultHandle&, bhkCollisionQueryResult&, bhkCollisionQueryRequest*);
bool bhkCollisionQueryResult_HasHit(const bhkCollisionQueryResult&);
bool bhkCollisionQueryResult_FillCollector(const bhkCollisionQueryResult&, void*);
void* TESObjectCELL_GetbhkWorld(void*);
void* hknpThreadSafetyCheck_acquireReadAccess(void*);
void hknpThreadSafetyCheck_releaseReadAccess(void*);
uint32_t bhkUtilFunctions_GetMaterialForShape(const void*, uint32_t);
void VATSMenuPrivate_PartInfo_IssueRaycast(PartInfo*);

bool PartInfo::ProcessOcclusionQueries() const
{
    PartInfo* part = const_cast<PartInfo*>(this);
    bool result = true;
    uint32_t first = part->spVatsEffectTarget->m98;
    if (first < 0xffffffffU)
        part->OcclusionResults[0] = first;

    uint32_t second = part->spVatsEffectTarget->m9c;
    if (second < 0xffffffffU)
        part->OcclusionResults[1] = second;

    uint32_t count = part->OcclusionResults[0];
    uint32_t visible = part->OcclusionResults[1];
    if (count < 0xffffffffU && visible < 0xffffffffU)
    {
        if (count != 0)
        {
            float ratio = (float)visible / (float)count;
            float percent = real_3f800000;
            if (!(ratio > percent))
                percent = ratio;
            part->fPercentVisible = percent;
        }
        else
        {
            part->fPercentVisible = 0.0f;
        }
    }
    else
    {
        result = false;
    }

    if (part->hPartRaycast.ullData != 0xffffffffffffffffULL)
    {
        bhkCollisionQueryResult queryResult = { 0, 0, 7 };
        int state = bhkCollisionQuery_GetResults(part->hPartRaycast, queryResult, 0);

        if (state == 1)
        {
            part->bRaycastSuccess = state != 0;
            if (bhkCollisionQueryResult_HasHit(queryResult) && VATSGlassOccludeMaterial_pForm != 0)
            {
                Collector tempRayCollector;
                __m128 zero = _mm_setzero_ps();

                int remaining = 9;
                uint16_t materialId = 0xffff;
                CollectorHit* hit = tempRayCollector.hits;
                do
                {
                    --remaining;
                    hit->tail = 0;
                    hit->position = zero;
                    hit->normal = zero;
                    hit->fraction = 0x7f7fffee;
                    hit->queryBodyInfo.shapeKey = 0x7fffffff;
                    hit->queryBodyInfo.bodyId = 0xffffffff;
                    hit->queryBodyInfo.materialId = materialId;
                    hit->queryBodyInfo.filterInfo = 0;
                    hit->queryBodyInfo.userData = 0;
                    hit->hitBodyInfo.shapeKey = 0x7fffffff;
                    hit->hitBodyInfo.bodyId = 0xffffffff;
                    hit->hitBodyInfo.materialId = materialId;
                    hit->hitBodyInfo.filterInfo = 0;
                    hit->hitBodyInfo.userData = 0;
                    ++hit;
                } while (remaining >= 0);

                tempRayCollector.earlyOut = g_vectorfConstants_34_m128_f32_0;
                tempRayCollector.size = 0;
                bhkCollisionQueryResult_FillCollector(queryResult, &tempRayCollector);

                uint8_t* hits = (uint8_t*)tempRayCollector.data;
                void* cell = *(void**)((uint8_t*)pPlayer_2 + 0xb8);
                if (cell != 0)
                {
                    void* world = TESObjectCELL_GetbhkWorld(cell);
                    if (world != 0)
                    {
                        void* physicsSystem = *(void**)((uint8_t*)world + 0x60);
                        if (physicsSystem != 0)
                        {
                            int32_t index = *(int32_t*)(hits + 0x40);
                            void* safety = (uint8_t*)physicsSystem + 0x690;
                            hknpThreadSafetyCheck_acquireReadAccess(safety);
                            uint8_t* bodyData = *(uint8_t**)((uint8_t*)physicsSystem + 0x20) +
                                static_cast<int64_t>(index) * 0x90;
                            hknpThreadSafetyCheck_releaseReadAccess(safety);

                            void* shape = *(void**)(bodyData + 0x48);
                            if (shape != 0)
                            {
                                uint32_t material = *(uint32_t*)((uint8_t*)VATSGlassOccludeMaterial_pForm + 0x68);
                                part->bRaycastSuccess =
                                    bhkUtilFunctions_GetMaterialForShape(shape, *(uint32_t*)(hits + 0x48)) != material;
                            }
                        }
                    }
                }

                tempRayCollector.size = 0;
                tempRayCollector.earlyOut = g_vectorfConstants_34_m128_f32_0;
                tempRayCollector.vtablePtr = (void**)hknpAllHitsCollector_vftable;
                if (tempRayCollector.capacity >= 0)
                {
                    static_cast<hkMemoryAllocator&>(hkContainerHeapAllocator_s_alloc).bufFree(tempRayCollector.data,
                        (tempRayCollector.capacity & 0x3fffffff) * sizeof(CollectorHit));
                }
            }

            part->hPartRaycast.ullData = 0xffffffffffffffffULL;
            return result;
        }

        if (state == 2)
            return false;

        if (state == 3)
            VATSMenuPrivate_PartInfo_IssueRaycast(part);
    }

    return result;
}
}   // namespace ns_VATSMenuPrivate_PartInfo_ProcessOcclusionQueries

// @f4 0x140be7a70  shared/ai/ActorValue.h:278
namespace ns_ActorValue_QAP_RATE_MULT {
// ActorValue_QAP_RATE_MULT: the pointer at +0x2B0 of the object BSTSingletonImplicit_ActorValue_QInstance returns.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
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
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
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
    void*    value;  // 2B0
};

Inner* BSTSingletonImplicit_ActorValue_QInstance();

void* ActorValue_QAP_RATE_MULT()
{
    return BSTSingletonImplicit_ActorValue_QInstance()->value;
}
}   // namespace ns_ActorValue_QAP_RATE_MULT

// @f4 0x140be7ad0  bsdevices/UserEventDefines.h:103
namespace ns_UserEvents_QApplyCritical {
extern int UserEvents_QApplyCritical_local_static_guard;
extern unsigned char UserEvents_QApplyCritical_ApplyCriticalStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_UserEvents_QApplyCritical_ApplyCriticalStr();

void* UserEvents_QApplyCritical()
{
    if ((UserEvents_QApplyCritical_local_static_guard & 1) == 0)
    {
        UserEvents_QApplyCritical_local_static_guard = UserEvents_QApplyCritical_local_static_guard | 1;
        BSFixedString_ctor_char(UserEvents_QApplyCritical_ApplyCriticalStr, "ApplyCritical");
        atexit_atonexit(atexit_UserEvents_QApplyCritical_ApplyCriticalStr);
    }
    return UserEvents_QApplyCritical_ApplyCriticalStr;
}
}   // namespace ns_UserEvents_QApplyCritical

// @f4 0x140be7c20  bsdevices/UserEventDefines.h:109
namespace ns_UserEvents_QChangePart {
extern int UserEvents_QChangePart_local_static_guard;
extern unsigned char UserEvents_QChangePart_ChangePartStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_UserEvents_QChangePart_ChangePartStr();

void* UserEvents_QChangePart()
{
    if ((UserEvents_QChangePart_local_static_guard & 1) == 0)
    {
        UserEvents_QChangePart_local_static_guard = UserEvents_QChangePart_local_static_guard | 1;
        BSFixedString_ctor_char(UserEvents_QChangePart_ChangePartStr, "ChangePart");
        atexit_atonexit(atexit_UserEvents_QChangePart_ChangePartStr);
    }
    return UserEvents_QChangePart_ChangePartStr;
}
}   // namespace ns_UserEvents_QChangePart

// @f4 0x140be7c80  bsdevices/UserEventDefines.h:110
namespace ns_UserEvents_QClick {
extern int UserEvents_QClick_local_static_guard;
extern unsigned char UserEvents_QClick_ClickStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_UserEvents_QClick_ClickStr();

void* UserEvents_QClick()
{
    if ((UserEvents_QClick_local_static_guard & 1) == 0)
    {
        UserEvents_QClick_local_static_guard = UserEvents_QClick_local_static_guard | 1;
        BSFixedString_ctor_char(UserEvents_QClick_ClickStr, "Click");
        atexit_atonexit(atexit_UserEvents_QClick_ClickStr);
    }
    return UserEvents_QClick_ClickStr;
}
}   // namespace ns_UserEvents_QClick

// @f4 0x140be7d00  bsdevices/UserEventDefines.h:117
namespace ns_UserEvents_QCursor {
extern int UserEvents_QCursor_local_static_guard;
extern unsigned char UserEvents_QCursor_CursorStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_UserEvents_QCursor_CursorStr();

void* UserEvents_QCursor()
{
    if ((UserEvents_QCursor_local_static_guard & 1) == 0)
    {
        UserEvents_QCursor_local_static_guard = UserEvents_QCursor_local_static_guard | 1;
        BSFixedString_ctor_char(UserEvents_QCursor_CursorStr, "Cursor");
        atexit_atonexit(atexit_UserEvents_QCursor_CursorStr);
    }
    return UserEvents_QCursor_CursorStr;
}
}   // namespace ns_UserEvents_QCursor

// @f4 0x140be7db0  bsdevices/UserEventDefines.h:143
namespace ns_UserEvents_QNextPart {
extern int UserEvents_QNextPart_local_static_guard;
extern unsigned char UserEvents_QNextPart_NextPartStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_UserEvents_QNextPart_NextPartStr();

void* UserEvents_QNextPart()
{
    if ((UserEvents_QNextPart_local_static_guard & 1) == 0)
    {
        UserEvents_QNextPart_local_static_guard = UserEvents_QNextPart_local_static_guard | 1;
        BSFixedString_ctor_char(UserEvents_QNextPart_NextPartStr, "NextPart");
        atexit_atonexit(atexit_UserEvents_QNextPart_NextPartStr);
    }
    return UserEvents_QNextPart_NextPartStr;
}
}   // namespace ns_UserEvents_QNextPart

// @f4 0x140be7e10  bsdevices/UserEventDefines.h:145
extern int UserEvents_QNextTarget_local_static_guard;
extern unsigned char UserEvents_QNextTarget_NextTargetStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_UserEvents_QNextTarget_NextTargetStr();

void* UserEvents_QNextTarget()
{
    if ((UserEvents_QNextTarget_local_static_guard & 1) == 0)
    {
        UserEvents_QNextTarget_local_static_guard = UserEvents_QNextTarget_local_static_guard | 1;
        BSFixedString_ctor_char(UserEvents_QNextTarget_NextTargetStr, "NextTarget");
        atexit_atonexit(atexit_UserEvents_QNextTarget_NextTargetStr);
    }
    return UserEvents_QNextTarget_NextTargetStr;
}

// @f4 0x140be7ec0  bsdevices/UserEventDefines.h:149
namespace ns_UserEvents_QPick {
extern int UserEvents_QPick_local_static_guard;
extern unsigned char UserEvents_QPick_PickStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_UserEvents_QPick_PickStr();

void* UserEvents_QPick()
{
    if ((UserEvents_QPick_local_static_guard & 1) == 0)
    {
        UserEvents_QPick_local_static_guard = UserEvents_QPick_local_static_guard | 1;
        BSFixedString_ctor_char(UserEvents_QPick_PickStr, "Pick");
        atexit_atonexit(atexit_UserEvents_QPick_PickStr);
    }
    return UserEvents_QPick_PickStr;
}
}   // namespace ns_UserEvents_QPick

// @f4 0x140be7f20  bsdevices/UserEventDefines.h:155
namespace ns_UserEvents_QPrevPart {
extern int UserEvents_QPrevPart_local_static_guard;
extern unsigned char UserEvents_QPrevPart_PrevPartStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_UserEvents_QPrevPart_PrevPartStr();

void* UserEvents_QPrevPart()
{
    if ((UserEvents_QPrevPart_local_static_guard & 1) == 0)
    {
        UserEvents_QPrevPart_local_static_guard = UserEvents_QPrevPart_local_static_guard | 1;
        BSFixedString_ctor_char(UserEvents_QPrevPart_PrevPartStr, "PrevPart");
        atexit_atonexit(atexit_UserEvents_QPrevPart_PrevPartStr);
    }
    return UserEvents_QPrevPart_PrevPartStr;
}
}   // namespace ns_UserEvents_QPrevPart

// @f4 0x140be7f80  bsdevices/UserEventDefines.h:157
namespace ns_UserEvents_QPrevTarget {
extern int UserEvents_QPrevTarget_local_static_guard;
extern unsigned char UserEvents_QPrevTarget_PrevTargetStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_UserEvents_QPrevTarget_PrevTargetStr();

void* UserEvents_QPrevTarget()
{
    if ((UserEvents_QPrevTarget_local_static_guard & 1) == 0)
    {
        UserEvents_QPrevTarget_local_static_guard = UserEvents_QPrevTarget_local_static_guard | 1;
        BSFixedString_ctor_char(UserEvents_QPrevTarget_PrevTargetStr, "PrevTarget");
        atexit_atonexit(atexit_UserEvents_QPrevTarget_PrevTargetStr);
    }
    return UserEvents_QPrevTarget_PrevTargetStr;
}
}   // namespace ns_UserEvents_QPrevTarget

// @f4 0x140be8050  shared/ai/ActorValue.h:269
namespace ns_ActorValue_QVANS_PERK {
// The global object returned by the singleton accessor; its exact type is not modelled by the shared headers.
struct GlobalService {
    char reserved[0x268];
    void* dependent;  // +0x268
};

extern "C" GlobalService* BSTSingletonImplicit_ActorValue_QInstance();

// Look up the dependent object held by the global service singleton.
void* ActorValue_QVANS_PERK() {
    return BSTSingletonImplicit_ActorValue_QInstance()->dependent;
}
}   // namespace ns_ActorValue_QVANS_PERK

// @f4 0x140be81c0  bscore/BSTSmallArray.inl:50
namespace ns_BSTSmallArrayHeapAllocator_168_Reallocate {
extern "C" void BSTSmallArrayHeapAllocatorCore_Reallocate(void* obj, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t itemSize);

// Forwards the array and its arguments to the common growth helper, supplying the element size.
void BSTSmallArrayHeapAllocator_168_Reallocate(void* obj, uint32_t auiMinNewSizeInItems, uint32_t auiFrontCopyCount, uint32_t auiShiftCount, uint32_t auiBackCopyCount, uint32_t auiElemSize) {
    BSTSmallArrayHeapAllocatorCore_Reallocate(obj, auiMinNewSizeInItems, auiFrontCopyCount, auiShiftCount, auiBackCopyCount, auiElemSize, 0xa8);
}
}   // namespace ns_BSTSmallArrayHeapAllocator_168_Reallocate

// @f4 0x140be8220  bscore/bstevent.h:131
namespace ns_BSTEventSource_BSTValueRequestEvent_ShowingVATSCritAnim_RegisterSink {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void BSTEventSource_BSTValueRequestEvent_ShowingVATSCritAnim_RegisterSink(RegistrationLists* lists, void* pSink)
{
	if (!pSink)
		return;
	BSSpinLock_Lock(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(pSink);
	else
		lists->inactive.AddUnique(pSink);
	uint32_t index = lists->pending.Find(pSink);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	uint32_t count = lists->lock.lockCount;
	if (count - 1 == 0)
	{
		lists->lock.owningThread = 0;
		_mm_mfence();
		_InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, count);
	}
	else
	{
		_InterlockedDecrement((long*)&lists->lock.lockCount);
	}
}
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_ShowingVATSCritAnim_RegisterSink

// @f4 0x140be83d0  bscore/BSTArray.inl:1040
namespace ns_BSTArray_Remove_BSTSmallArray {
class BGSBodyPart;
namespace ActionPoints { enum Action : int; }
namespace VATSMenuPrivate {
    struct ActionInfo {
        NiPointer<TESObjectREFR> spTarget;
        const BGSBodyPart* pPart;
        NiPointer<NiAVObject> spAimObj;
        ActionPoints::Action eAction;
        unsigned uiNumRoundsToFire, uiLoadedAmmoCount;
        float fActionPointCost, fChanceToHit, fDamageMult;
        bool bAttackSuccess, bCritical;
    };
}

template<unsigned Bytes> class BSTSmallArrayHeapAllocator {
protected:
    unsigned capacity : 31;
    unsigned isLocal : 1;
    union {
        void* heap;
        unsigned char local[Bytes];
    };
    void* GetData() { return isLocal ? local : heap; }
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* GetData() { return static_cast<T*>(Allocator::GetData()); }
    void BSTArray_DestructItems_3_2944(unsigned start, unsigned count);
    void Remove(unsigned aiIndex, unsigned aiHowMany);
};

template<class T, unsigned N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<N * sizeof(T)> > {};

typedef BSTSmallArray<VATSMenuPrivate::ActionInfo, 3> ActionList;
typedef BSTArray<ActionList, BSTSmallArrayHeapAllocator<2944> > ActionListArray;

template<>
// src: PC_PDB_2019 0x140be83d0
void ActionListArray::Remove(unsigned aiIndex, unsigned aiHowMany)
{
    if (aiHowMany == size) {
        if (GetData()) {
            BSTArray_DestructItems_3_2944(0, size);
            size = 0;
        }
    } else {
        BSTArray_DestructItems_3_2944(aiIndex, aiHowMany);
        const unsigned remaining = size - aiIndex - aiHowMany;
        MoveItems(GetData(), aiIndex, aiIndex + aiHowMany, remaining, sizeof(ActionList));
        size -= aiHowMany;
    }
}
}   // namespace ns_BSTArray_Remove_BSTSmallArray

// @f4 0x140be8480  bscore/BSTArray.inl:1076
namespace ns_BSTArray_RemoveAt_BSTSmallArray {
class BGSBodyPart;
namespace ActionPoints { enum Action : int; }
namespace VATSMenuPrivate {
    struct ActionInfo {
        NiPointer<TESObjectREFR> spTarget;
        const BGSBodyPart* pPart;
        NiPointer<NiAVObject> spAimObj;
        ActionPoints::Action eAction;
        unsigned uiNumRoundsToFire, uiLoadedAmmoCount;
        float fActionPointCost, fChanceToHit, fDamageMult;
        bool bAttackSuccess, bCritical;
    };
}

template<unsigned Bytes> class BSTSmallArrayHeapAllocator {
protected:
    unsigned capacity : 31;
    unsigned isLocal : 1;
    union {
        void* heap;
        unsigned char local[Bytes];
    };
    void* GetData() { return isLocal ? local : heap; }
};

template<class T> class BSTArrayIterator {
public:
    T* current;
    template<class A> BSTArrayIterator(A& a, unsigned i) {
        if (a.size == 0)
            current = 0;
        else
            current = a.GetData() + i;
    }
    BSTArrayIterator(const BSTArrayIterator& other) : current(other.current) {}
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* GetData() { return static_cast<T*>(Allocator::GetData()); }
    unsigned IndexOf(BSTArrayIterator<T> it) {
        return static_cast<unsigned>(it.current - GetData());
    }
    void Remove(unsigned, unsigned);
    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> aWhere);
};
template<class T, unsigned N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<N * sizeof(T)> > {};
typedef BSTSmallArray<VATSMenuPrivate::ActionInfo, 3> ActionList;
typedef BSTArray<ActionList, BSTSmallArrayHeapAllocator<2944> > ActionListArray;
typedef BSTArrayIterator<ActionList> ActionListIterator;

template<>
// src: PC_PDB_2019 0x140be8480
ActionListIterator ActionListArray::RemoveAt(ActionListIterator aWhere)
{
    unsigned index = IndexOf(aWhere);
    Remove(index, 1);
    return ActionListIterator(*this, index);
}
}   // namespace ns_BSTArray_RemoveAt_BSTSmallArray

// @f4 0x140be8530  bscore/BSTArray.inl:1121
namespace ns_BSTArray_RemoveFast_BSTSmallArray_VATSMenuPrivate_ActionInfo_3_BSTSmallArrayHeapAllocator_2944_BSTArrayIterator {
class BGSBodyPart;
namespace ActionPoints { enum Action : int; }
namespace VATSMenuPrivate {
    struct ActionInfo {
        NiPointer<TESObjectREFR> spTarget;
        const BGSBodyPart* pPart;
        NiPointer<NiAVObject> spAimObj;
        ActionPoints::Action eAction;
        unsigned uiNumRoundsToFire, uiLoadedAmmoCount;
        float fActionPointCost, fChanceToHit, fDamageMult;
        bool bAttackSuccess, bCritical;
    };
}

template<unsigned Bytes> class BSTSmallArrayHeapAllocator {
protected:
    unsigned capacity : 31;
    unsigned isLocal : 1;
    union {
        void* heap;
        unsigned char local[Bytes];
    };
    void* GetData() { return isLocal ? local : heap; }
};

template<class T> class BSTArrayIterator {
public:
    T* current;
    template<class A> BSTArrayIterator(A& a, unsigned i) {
        if (a.size == 0)
            current = 0;
        else
            current = a.GetData() + i;
    }
    BSTArrayIterator(const BSTArrayIterator& other) : current(other.current) {}
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* GetData() { return static_cast<T*>(Allocator::GetData()); }
    unsigned IndexOf(BSTArrayIterator<T> it) {
        return static_cast<unsigned>(it.current - GetData());
    }
    void BSTArray_RemoveFast_BSTSmallArray(unsigned, unsigned);
    BSTArrayIterator<T> RemoveFast(BSTArrayIterator<T> aWhere);
};
template<class T, unsigned N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<N * sizeof(T)> > {};
typedef BSTSmallArray<VATSMenuPrivate::ActionInfo, 3> ActionList;
typedef BSTArray<ActionList, BSTSmallArrayHeapAllocator<2944> > ActionListArray;
typedef BSTArrayIterator<ActionList> ActionListIterator;

template<>
// src: PC_PDB_2019 0x140be8530
ActionListIterator ActionListArray::RemoveFast(ActionListIterator aWhere)
{
    unsigned index = IndexOf(aWhere);
    BSTArray_RemoveFast_BSTSmallArray(index, 1);
    return ActionListIterator(*this, index);
}
}   // namespace ns_BSTArray_RemoveFast_BSTSmallArray_VATSMenuPrivate_ActionInfo_3_BSTSmallArrayHeapAllocator_2944_BSTArrayIterator

// @f4 0x140be85e0  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_BSTSmallArray_VATSMenuPrivate_ActionInfo_3_BSTSmallArrayHeapAllocator_2944_uint {
template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacity;
    union
    {
        void* heap;
        char local[N];
    };
};

struct ItemArray : BSTSmallArrayHeapAllocator<0xb80>, BSTArrayBase
{
    void* GetData() { return (capacity & 0x80000000) ? local : heap; }

    void BSTArray_DestructItems_3_2944(uint32_t index, uint32_t count);
    void BSTArray_RemoveFast_BSTSmallArray(uint32_t index, uint32_t count);
};

void ItemArray::BSTArray_RemoveFast_BSTSmallArray(uint32_t aiIndex, uint32_t aiHowMany)
{
    uint32_t remaining = size - aiIndex - aiHowMany;
    uint32_t moved = remaining < aiHowMany ? remaining : aiHowMany;
    BSTArray_DestructItems_3_2944(aiIndex, aiHowMany);
    uint32_t source = size - moved;
    MoveItems(GetData(), aiIndex, source, moved, 0xb8);
    size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_BSTSmallArray_VATSMenuPrivate_ActionInfo_3_BSTSmallArrayHeapAllocator_2944_uint

// @f4 0x140be8680  bscore/BSTArray.inl:1173
namespace ns_BSTArray_RemoveLast_BSTSmallArray {
struct Object;

struct Object
{
	char pad00[0xb88];
	unsigned int ub88;
};

unsigned __int64 BSTArray_DestructItems_3_2944(Object*, unsigned int, unsigned int);

void BSTArray_RemoveLast_BSTSmallArray(Object* apThis)
{
	unsigned __int64 destructItems = BSTArray_DestructItems_3_2944(apThis, apThis->ub88 - 1, 1);
	unsigned __int64 v0 = destructItems;
	--apThis->ub88;
}
}   // namespace ns_BSTArray_RemoveLast_BSTSmallArray

// @f4 0x140be86c0  bscore/BSTArray.inl:451
namespace ns_BSTArray_SetAllocSize_VATSMenuPrivate {
struct VATSMenuPrivate_PotentialVATSTarget;  // VATSMenuPrivate::PotentialVATSTarget
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<VATSMenuPrivate::PotentialVATSTarget, BSTArrayHeapAllocator>
struct VATSMenuPrivate_PotentialVATSTargetArray : BSTArrayHeapAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void VATSMenuPrivate_PotentialVATSTargetArray::SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    BSTArrayBase_SetAllocSize(*this, allocator, currentCapacity, aiAllocSize, 32  /* sizeof(VATSMenuPrivate::PotentialVATSTarget) */);
}
}   // namespace ns_BSTArray_SetAllocSize_VATSMenuPrivate

// @f4 0x140be8810  bscore/BSTArray.inl:380
namespace ns_BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_8_SetSize {
// The part of a small-buffer array block that does not depend on the buffer size.  src: modding community (Buffout 4 PDB)
class BSTSmallArrayHeapAllocatorCore {
public:
    // BSTSmallArrayHeapAllocatorCore::Allocate  // src: modding community (Buffout 4 PDB)
    bool BSTSmallArrayHeapAllocatorCore_Allocate(uint32_t count, uint32_t itemSize, uint32_t localSize);
    // BSTSmallArrayHeapAllocatorCore::Reallocate  // src: modding community (Buffout 4 PDB)
    bool BSTSmallArrayHeapAllocatorCore_Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize, uint32_t localSize);
};

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    bool Allocate(uint32_t count, uint32_t itemSize) { return BSTSmallArrayHeapAllocatorCore_Allocate(count, itemSize, LocalSize); }
    bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize)
    {
        return BSTSmallArrayHeapAllocatorCore_Reallocate(minCount, frontCount, shiftCount, backCount, itemSize, LocalSize);
    }

    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }
    // The items: the local storage while the flag is set, else the heap block.  src: reasoned
    void* GetData() { return (capacityAndFlag & 0x80000000) ? static_cast<void*>(localData) : heapData; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

// BSTArray<uint, BSTSmallArrayHeapAllocator<8>>
struct UintArraySmall8 : BSTSmallArrayHeapAllocator<8>, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool UintArraySmall8::SetSize(uint32_t aiNewSize)
{
    bool result = true;
    if (aiNewSize == 0) {
        if (GetData()) {
            size = 0;
        }
    } else if (aiNewSize == size) {
        result = true;
    } else {
        uint32_t capacity = GetCapacity();
        if (aiNewSize > capacity) {
            if (capacity == 0) {
                result = Allocate(aiNewSize, 4  /* sizeof(uint) */);
            } else {
                result = Reallocate(aiNewSize, size, 0, 0, 4  /* sizeof(uint) */);
            }
        }
    }
    if (result) {
        size = aiNewSize;
    }
    return result;
}
}   // namespace ns_BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_8_SetSize

// @f4 0x140be88c0  bscore/BSTArray.inl:380
namespace ns_BSTArray_VATSMenuPrivate_TargetHeading_BSTArrayHeapAllocator_SetSize {
// src: PC_PDB_2019 0x140be88c0

struct TargetHeading {
    unsigned int a;
    unsigned int b;
};

extern "C" bool BSTArrayHeapAllocator_Allocate(void* allocator, unsigned int count, unsigned int itemSize);
extern "C" bool BSTArrayHeapAllocator_Reallocate(void* allocator, unsigned int minCount, unsigned int frontCount, unsigned int shiftCount, unsigned int backCount, unsigned int itemSize);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool SetSize(unsigned int aiNewSize);
};

bool BSTArray<TargetHeading, BSTArrayHeapAllocator>::SetSize(unsigned int aiNewSize)
{
    bool result = true;
    if (aiNewSize == 0) {
        if (data) {
            size = aiNewSize;
            result = true;
            size = aiNewSize;
        }
    } else {
        if (aiNewSize == size) {
            result = true;
        } else {
            unsigned int cap = this->BSTArrayHeapAllocator::capacity;
            if (aiNewSize > cap) {
                if (cap == 0)
                    result = BSTArrayHeapAllocator_Allocate(this, aiNewSize, 8);
                else
                    result = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, 8);
                if (!result)
                    goto done;
                {
                    unsigned int count = aiNewSize - size;
                    TargetHeading* p = (TargetHeading*)data + size;
                    if (count) {
                        unsigned long long n = count;
                        do {
                            if (p) { p->a = 0xffffffff; p->b = 0x7f7fffff; }
                            ++p;
                        } while (--n);
                    }
                    size = aiNewSize;
                    return result;
                }
            } else if (aiNewSize >= size) {
                unsigned int count = aiNewSize - size;
                TargetHeading* p = (TargetHeading*)data + size;
                if (count) {
                    unsigned long long n = count;
                    do {
                        if (p) { p->a = 0xffffffff; p->b = 0x7f7fffff; }
                        ++p;
                    } while (--n);
                }
            }
        }
    }
    size = aiNewSize;
done:
    return result;
}
}   // namespace ns_BSTArray_VATSMenuPrivate_TargetHeading_BSTArrayHeapAllocator_SetSize

// @f4 0x140be89e0  bscore/BSTArray.inl:380
namespace ns_BSTArray_bool_BSTSmallArrayHeapAllocator_26_SetSize {
// The part of a small-buffer array block that does not depend on the buffer size.  src: modding community (Buffout 4 PDB)
class BSTSmallArrayHeapAllocatorCore {
public:
    // BSTSmallArrayHeapAllocatorCore::Allocate  // src: modding community (Buffout 4 PDB)
    bool BSTSmallArrayHeapAllocatorCore_Allocate(uint32_t count, uint32_t itemSize, uint32_t localSize);
    // BSTSmallArrayHeapAllocatorCore::Reallocate  // src: modding community (Buffout 4 PDB)
    bool BSTSmallArrayHeapAllocatorCore_Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize, uint32_t localSize);
};

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    bool Allocate(uint32_t count, uint32_t itemSize) { return BSTSmallArrayHeapAllocatorCore_Allocate(count, itemSize, LocalSize); }
    bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize)
    {
        return BSTSmallArrayHeapAllocatorCore_Reallocate(minCount, frontCount, shiftCount, backCount, itemSize, LocalSize);
    }

    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }
    // The items: the local storage while the flag is set, else the heap block.  src: reasoned
    void* GetData() { return (capacityAndFlag & 0x80000000) ? static_cast<void*>(localData) : heapData; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

// BSTArray<bool, BSTSmallArrayHeapAllocator<26>>
struct BoolArraySmall26 : BSTSmallArrayHeapAllocator<26>, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool BoolArraySmall26::SetSize(uint32_t aiNewSize)
{
    bool result = true;
    if (aiNewSize == 0) {
        if (GetData()) {
            size = 0;
        }
    } else if (aiNewSize == size) {
        result = true;
    } else {
        uint32_t capacity = GetCapacity();
        if (aiNewSize > capacity) {
            if (capacity == 0) {
                result = Allocate(aiNewSize, 1  /* sizeof(bool) */);
            } else {
                result = Reallocate(aiNewSize, size, 0, 0, 1  /* sizeof(bool) */);
            }
        }
    }
    if (result) {
        size = aiNewSize;
    }
    return result;
}
}   // namespace ns_BSTArray_bool_BSTSmallArrayHeapAllocator_26_SetSize

// @f4 0x140be8b10  bscore/BSTValueEvent.h:367
namespace ns_BSTValueEventSource_ShowingVATSCritAnim_SetValue {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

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

// src: reasoned name. BSTValueEventSource<Event> for a one-byte event, seen as its fields: the held value, its
// flag and the lock guarding them.
struct ValueSourceFields1 {
    void* vtable;      // 00
    uint8_t value;     // 08
    bool present;      // 09
    char pad0A[2];     // 0A
    BSSpinLock lock;   // 0C
};

void BSTValueEventSource_ShowingVATSCritAnim_BroadcastEvent(ValueSourceFields1* source) throw();  // sends the new value to the sinks

// src: reasoned name (one instance of the BSTValueEventSource<Event> template; which event is not recorded where
// it can be read). Under the lock, stores the value (marking it held) and sends it to the sinks.
void BSTValueEventSource_ShowingVATSCritAnim_SetValue(ValueSourceFields1* source, const uint8_t* arValue)
{
    BSAutoSpinLock locker(&source->lock);
    if (source->present) {
        source->value = *arValue;
    } else {
        source->value = *arValue;
        source->present = true;
    }
    BSTValueEventSource_ShowingVATSCritAnim_BroadcastEvent(source);
}
}   // namespace ns_BSTValueEventSource_ShowingVATSCritAnim_SetValue

// @f4 0x140be8c80  bscore/bstevent.h:166
namespace ns_BSTEventSource_BSTValueRequestEvent_ShowingVATSCritAnim_UnregisterSink {
struct ListedObject;

// A BSTArray<ListedObject*> laid out as the engine's arrays are.
struct ListedObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock-guarded set of object lists.
struct ObjectLists {
    BSSpinLock lock;
    ListedObjectArray activeObjects;
    ListedObjectArray pendingObjects;
    ListedObjectArray deferredObjects;
    uint8_t deferring;
};

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_BSTValueRequestEvent_ShowingVATSCritAnim(ListedObjectArray* array, uint32_t index, uint32_t count);

void BSTEventSource_BSTValueRequestEvent_ShowingVATSCritAnim_UnregisterSink(ObjectLists* lists, ListedObject* pSink)
{
    if (!pSink) {
        return;
    }
    BSSpinLock_Lock(&lists->lock, NULL);

    uint32_t index = 0xFFFFFFFF;
    if (lists->deferring > 0) {
        ListedObjectArray& deferred = lists->deferredObjects;
        for (uint32_t i = 0; i < deferred.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(deferred.allocator.data)[i] == pSink) {
                index = i;
            }
        }
        if (index == 0xFFFFFFFF) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&deferred.allocator);
            uint32_t slot = deferred.base.AddUninitialized(functor, deferred.allocator.capacity, sizeof(ListedObject*));
            if (slot != 0xFFFFFFFF) {
                ListedObject** entry = &static_cast<ListedObject**>(deferred.allocator.data)[slot];
                if (entry) {
                    *entry = pSink;
                }
            }
        }
    } else {
        ListedObjectArray& active = lists->activeObjects;
        for (uint32_t i = 0; i < active.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(active.allocator.data)[i] == pSink) {
                index = i;
            }
        }
        if (index != 0xFFFFFFFF) {
            BSTArray_RemoveFast_BSTValueRequestEvent_ShowingVATSCritAnim(&active, index, 1);
        }
    }

    ListedObjectArray& pending = lists->pendingObjects;
    uint32_t pendingIndex = 0xFFFFFFFF;
    for (int j = 0; static_cast<uint32_t>(j) < pending.base.size && pendingIndex == 0xFFFFFFFF; ++j) {
        if (static_cast<ListedObject**>(pending.allocator.data)[j] == pSink) {
            pendingIndex = j;
        }
    }
    if (pendingIndex != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = pending.base.size - pendingIndex - 1;
        if (tail < count) {
            count = tail;
        }
        pending.base.MoveItems(pending.allocator.data, pendingIndex, pending.base.size - count, count, sizeof(ListedObject*));
        --pending.base.size;
    }

    uint32_t lockCount = lists->lock.lockCount;
    if (lockCount - 1 == 0) {
        lists->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&lists->lock.lockCount);
    }
}
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_ShowingVATSCritAnim_UnregisterSink

// @f4 0x140be93b0  VC/Memory:1432
struct Deletable
{
	virtual void* Dtor(unsigned int auiFlags);
};

void std_unique_ptr_reset_VATSMenuPrivate(Deletable** apThis, Deletable* apObject)
{
	if (apObject != *apThis)
	{
		if (*apThis)
			(*apThis)->Dtor(1);
		*apThis = apObject;
	}
}
