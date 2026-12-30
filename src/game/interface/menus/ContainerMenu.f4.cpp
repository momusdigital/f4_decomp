// Functions of game/interface/menus/ContainerMenu in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include <new>
#include "BSTArray.h"
#include <memory>
#include <intrin.h>
#include "BSScrapArray.h"
#include "BSHandleRefObject.h"
#include "BSPointerHandle.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "BSFixedString.h"
#include "BSTEventSink.h"
#include "BaseFormComponent.h"
#include "NiRefObject.h"
#include "TESFileContainer.h"
#include "Setting.h"
#include "BSSpinLock.h"
#include "TESForm.h"
#include "IAnimationGraphManagerHolder.h"
#include "IKeywordFormBase.h"
#include "OBJ_REFR.h"
#include "ENUM_FORM_ID.h"
#include "TESObjectREFR.h"
#include "shared/BSInputEventUser.h"
#include "shared/DisableHeavyItemsFunc.h"
#include "shared/IMenu.h"
#include "shared/SWFToCodeFunctionHandler.h"
#include "shared/InvInterfaceStateChangeEvent.h"
#include "AIProcess.h"
#include "Actor.h"
#include "NiPointer.h"
#include "shared/HandleManager.h"
#include "shared/BGSObjectInstance.h"
#include "shared/BSStringT.h"
#include "shared/BGSEquipIndex.h"
#include "shared/BSAutoLockReadLockPolicy.h"
#include "shared/NiRect.h"
#include "BSTArray_inst.h"
#include "shared/BGSSaveGameBuffer.h"
#include "types/UIMessage.h"
#include "types/MenuOpenCloseEvent.h"
#include "types/BSGFxShaderFXTarget.h"
#include "types/BGSKeyword.h"
#include "types/BGSListForm.h"
#include "types/BGSSoundDescriptorForm.h"
#include "types/TBO_InstanceData.h"
#include "types/BGSAnimationSequencer.h"
#include "types/BGSLocation.h"
#include "types/BGSOutfit.h"
#include "types/BGSScene.h"
#include "types/BGSEquipSlot.h"
#include "types/TESPackage.h"
#include "types/TESTopicInfo.h"
#include "types/ActorCause.h"
#include "types/BGSDialogueBranch.h"
#include "types/DialogueResponse.h"
#include "NiAVObject.h"
#include "types/TESWaterForm.h"
#include "MagicTarget.h"
#include "types/MagicCaster.h"
#include "types/BSFaceGenNiNode.h"
#include "shared/DynamicMemoryManagementPol.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/TESFaction.h"
#include "types/BGSEncounterZone.h"
#include "types/ExtraDataList.h"
#include "types/ContainerItemExtra.h"
#include "types/TESObjectCELL.h"
#include "types/LOADED_REF_DATA.h"
#include "BSTSingletonImplicit.h"
#include "types/ButtonEvent.h"
#include "types/BGSInventoryItem.h"
#include "types/InventoryUserUIInterfaceEntry.h"
#include "types/InventoryUserUIInterface.h"
#include "types/IUIMessageData.h"
#include "types/BGSMessage.h"
#include "types/UIMessageQueue.h"
#include "enums/AQUIRE_TYPE.h"
#include "enums/ContainerMenuMode.h"
#include "enums/UI_MESSAGE_TYPE.h"

// @f4 0x141263750  game/interface/menus/ContainerMenu.cpp:347
namespace ns_ContainerMenu_ctor {
namespace Scaleform {
// A counted pointer of Scaleform.  src: PC_PDB_2019 (class name)
template <class C>
class Ptr {
public:
    C* pObject;
};
namespace GFx {
// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    void* pObjectInterface;
    uint32_t Type;
    void* pData;
    uint64_t DataAux;
};
// A Scaleform movie.  src: PC_PDB_2019 (class name)
class Movie {
public:
    // How a movie scales to the screen.  src: PC_PDB_2019 (enum name); value src: reasoned
    enum ScaleModeType {
        SM_NoScale = 0,
        SM_ShowAll = 1,
    };
};
}  // namespace GFx
}  // namespace Scaleform

// The colours of the HUD.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum HUDColorTypes {
    kNoColorMultiplier = 0,
    kMenuNoColorBackground = 1,
    kGameplayHUDColor = 2,
};

// A display object drawn with the game's shader effects.  src: PC_PDB_2019 (class name)
class BSGFxShaderFXTarget {
public:
    // src: PC_PDB_2019 (bound name)
    void CreateAndSetFiltersToHUD(HUDColorTypes type, float alpha);
};

// A movie object the game holds.  src: PC_PDB_2019 (class name)
class BSGFxObject {
public:
    // Makes a T from the argument and gives it to the pointer.  src: PC_PDB_2019 (bound name)
    template <class T, class A, class B>
    static void make_unique_ptr(std::unique_ptr<T>& pointer, A& argument1, B& argument2);
};

// A BSTArray of pointers.  src: PC_PDB_2019 (class name BSTArray)
template <class T>
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    void push_back(T item)
    {
        uint32_t currentCapacity = capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(T));
        new (&static_cast<T*>(data)[index]) T(item);
    }
};


// A menu.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser {
public:
    Scaleform::GFx::Value menuObj;                         // +20
    Scaleform::Ptr<Scaleform::GFx::Movie> uiMovie;         // +40
    uint8_t pad48[0x10];
    unsigned int menuFlags;                                // +58
    uint8_t pad5C[0x14];
};
// A menu with shader-effect objects and a button bar.  src: PC_PDB_2019 (class name)
class GameMenuBase : public IMenu {
protected:

public:
    PointerArray<BSGFxShaderFXTarget*> shaderFXObjects;    // +70
    std::unique_ptr<BSGFxShaderFXTarget> buttonHintBar;    // +88
    uint8_t pad90[0x50];
};


// The base of the container and barter menus.  src: PC_PDB_2019 (class name and bases)
class ContainerMenuBase : public GameMenuBase, public BSTEventSink<InvInterfaceStateChangeEvent>,
    public BSTEventSink<MenuOpenCloseEvent> {
public:
    // src: PC_PDB_2019 (bound name)
    ContainerMenuBase(const char* apMenuName);
    uint8_t padF0[0x340];
};

// A counter the container menu raises when it opens.  src: reasoned
struct ContainerMenuCounters {
    uint8_t pad000[0x1b0];
    unsigned int uiContainerMenusOpened;         // +1B0
};
extern ContainerMenuCounters* ImageSpaceManager_pInstance;
// The alpha of the shaded objects.  src: reasoned
extern float real_3f800000;

// The container menu.  src: PC_PDB_2019 (class name and field names)
class ContainerMenu : public ContainerMenuBase {
public:
    // src: PC_PDB_2019 (bound name)
    ContainerMenu(const UIMessage& arMessage);
    virtual ~ContainerMenu();

    std::unique_ptr<BSGFxShaderFXTarget> pPickpocketInfo_mc;   // +430
    unsigned int uiValueStolenFromContainer;                   // +438
    bool bContainerAccessed;                                   // +43C
    bool bAddedTempItems;                                      // +43D
    bool bPlantedExplosiveWeapon;                              // +43E
    bool ContainerIsAnimatingOpen;                             // +43F
};

// Builds the container menu: the pickpocket panel, shaded for the HUD, and counts the opening.
// src: PC_PDB_2019 0x141263750
ContainerMenu::ContainerMenu(const UIMessage&)
    : ContainerMenuBase("ContainerMenu"), uiValueStolenFromContainer(0), bContainerAccessed(false),
      bAddedTempItems(false), bPlantedExplosiveWeapon(false), ContainerIsAnimatingOpen(false)
{
    BSGFxObject::make_unique_ptr(pPickpocketInfo_mc, *uiMovie.pObject, "root1.FilterHolder_mc.Menu_mc.PickpocketInfo_mc");
    pPickpocketInfo_mc->CreateAndSetFiltersToHUD(kGameplayHUDColor, real_3f800000);
    shaderFXObjects.push_back(pPickpocketInfo_mc.get());
    ++ImageSpaceManager_pInstance->uiContainerMenusOpened;
}
}   // namespace ns_ContainerMenu_ctor

// @f4 0x1412638c0  game/interface/menus/ContainerMenu.cpp:365
namespace ns_ContainerMenu_ProcessMessage {
// ContainerMenu_ProcessMessage: the container menu's message handler (open, close, item changes, updates).

class BSFixedString {
public:
    BSFixedString(const char* text);
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    void* data;
};

struct TutorialEvent {
    TutorialEvent(const BSFixedString& text) : name(text), arg(0) {}
    BSFixedString name;
    BGSMessage* arg;
};

struct Value;
struct MovieObjects;
bool Scaleform_GFx_Value_ObjectInterface_Invoke(MovieObjects* objects, void* data, Value* result, const char* name, const Value* args, size_t count, bool isDisplay);
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(MovieObjects* objects, Value* value, void* data);

struct Value {
    Value() : objects(0), type(0) {}
    Value(const char* text) : objects(0), type(6) { value.text = text; }
    Value(uint32_t number) : objects(0), type(4) { value.number = number; }
    ~Value()
    {
        if ((bool)((type >> 6) & 1)) {
            Scaleform_GFx_Value_ObjectInterface_ObjectRelease(objects, this, value.data);
            objects = 0;
        }
        type = 0;
    }
    void SetString(const char* text) { type = 6; value.text = text; }
    void SetUInt(uint32_t number) { type = 4; value.number = number; }
    bool Invoke(const char* name, Value* result, const Value* args, size_t count)
    {
        return Scaleform_GFx_Value_ObjectInterface_Invoke(objects, value.data, result, name, args, count, (type & 0x8f) == 10);
    }

    MovieObjects* objects;
    uint32_t type;
    union {
        const char* text;
        uint32_t number;
        void* data;
    } value;
    void* unk18;
};

struct NiRefObject {
    virtual void Unk00();
    virtual void DeleteThis();
    long m_uiRefCount;
};

struct TESObjectREFR {
    virtual void Unk00();
    virtual bool HasKeyword(void* keyword, void* instance);
};

struct BaseForm {
    void* vtable;
    uint8_t pCamera[0x12];
    uint8_t formType;
};

struct Reference {
    void* vtable;
    uint8_t pCamera[0x12];
    uint8_t formType;
    uint8_t unk1B[5];
    NiRefObject handleCount;
    uint8_t unk30[0x20];
    TESObjectREFR keywords;
    uint8_t unk58[0x88];
    BaseForm* base;
    uint8_t unkE8[0x18];
    void* unk100;
};

struct ReferencePtr {
    ReferencePtr(Reference* object) : ref(object) {}
    ~ReferencePtr()
    {
        if (ref) {
            NiRefObject* handle = &ref->handleCount;
            if ((_InterlockedDecrement(&handle->m_uiRefCount) & 0x3ff) == 0)
                handle->DeleteThis();
        }
    }
    Reference* ref;
};

struct UIMessage {
    virtual void Unk00();
    virtual void Unk01();
    virtual void* GetData();
    void* Menu;
    uint32_t eType;
};

struct ObjectHandle {
    uint32_t id;
};

inline bool operator==(const ObjectHandle& left, const ObjectHandle& right)
{
    return left.id == right.id;
}

struct ItemMessageData {
    uint8_t unk00[0x18];
    ObjectHandle handle;
    uint32_t unk1C;
    void* item;
};

struct OpenMessageData {
    uint8_t unk00[0x18];
    uint32_t handle;
    uint32_t mode;
    bool flag;
};

struct PlayerObject {
    void* vtable;
    uint8_t pCamera[0x2f8];
    void* unk300;
};

struct UI {
    uint8_t unk00[0x120];
    uint8_t eventSource[0xc0];
    uint32_t uiMenuMode;
};

struct ItemSet {
    void* unk[3];
};

struct ContainerMenu {
    void* vtable;
    uint8_t pCamera[0x18];
    Value menuObject;
    uint8_t unk40[0x18];
    uint32_t flags;
    uint8_t unk5C[0x11c];
    BSGFxShaderFXTarget* pContainerList_mc__Myptr;
    uint8_t unk180[0x260];
    ItemSet playerItems;
    ItemSet containerItems;
    uint32_t mode;
    uint8_t unk414[0x14];
    ObjectHandle containerHandle;
    uint8_t Suppressed;
    bool bMenuOpening;
    uint8_t unk42E[0xa];
    uint32_t uiValueStolenFromContainer;
    uint8_t unk43C[3];
    bool ContainerIsAnimatingOpen;
};

struct NiUpdateData {
    float fTime;
    uint64_t pCamera;
    uint64_t unk10;
    uint32_t FadeNodeDepth;
};

struct ContextSave {
    ContextSave(uint32_t context);
    void Restore();
    uint32_t saved;
};

extern __declspec(thread) uint32_t etMemContextS;

inline ContextSave::ContextSave(uint32_t context)
{
    saved = etMemContextS;
    etMemContextS = context;
}

inline void ContextSave::Restore()
{
    etMemContextS = saved;
}

uint32_t IMenu_ProcessMessage(ContainerMenu* menu);
bool IsInSortedArray_TESBoundObject_BSTArrayHeapAllocator(ItemSet* set, void** item);
void SortedInsert_TESBoundObject_BSTArrayHeapAllocator(ItemSet* set, void** item);
uint16_t AIProcess_GetAll3DUpdateFlags(void* a);
void AIProcess_Update3dModel(void* a, PlayerObject* player, bool b);
void ContainerMenu_TakeAllItems(ContainerMenu* menu);
void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const uint32_t* handle, Reference** out);
void* PowerArmor_GetFurnitureKeyword();
void BSTEventSource_TutorialEvent_Notify(void* source, TutorialEvent* event);
void ContainerMenu_RemoveTempItems(ContainerMenu* menu);
int BGSOpenCloseForm_GetOpenState(Reference* ref);
void BGSOpenCloseForm_HandleActivate(Reference* ref, PlayerObject* player);
void* TESObjectREFR_GetOwner(Reference* ref);
void Actor_StealAlarm(PlayerObject* player, Reference* ref, int a, int b, uint32_t c, void* d, bool e);
void PlayerCharacter_UpdateLoadedAmmoRefCount(PlayerObject* player);
void ContainerMenuBase_SetContainerRef(ContainerMenu* menu, uint32_t* handle);
void ContainerMenuBase_SetContainerMenuMode(ContainerMenu* menu, uint32_t mode);
const char* TESNPC_GetShortName(BaseForm* base);
const char* TESObjectREFR_GetDisplayFullName(Reference* ref);
void ContainerMenu_AddTempDroppedItems(ContainerMenu* menu);
bool PowerArmor_QActorInPowerArmor(Reference* actor);
void* PowerArmor_GetPreventCoreStealingKeyword();
bool TESObjectREFR_WornHasKeyword(Reference* ref, void* keyword);
BaseForm* Actor_GetCurrentPackage(Reference* actor);
uint8_t ExtraDataList_GetPowerArmorState(void* a);
void ContainerMenu_AddTempFusionCore(ContainerMenu* menu);
void BSGFxShaderFXTarget_SetToHUDColor(void* a, bool b);
void ContainerMenuBase_UpdatePlayerHasJunk(ContainerMenu* menu);
void* InterfaceStrings_QContainerMenu();
void UI_UpdateMenuMode(UI* ui, void* a, bool b);
void NiAVObject_UpdateSelected(void* a, NiUpdateData* params);

extern ObjectHandle hPlayer_2;
extern PlayerObject* pPlayer_2;
extern void* strTakeAllTheThings;
extern UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;

static inline void* GetInventory(PlayerObject* player)
{
    return player->unk300;
}

static inline Reference* Lookup(const uint32_t* handle)
{
    Reference* object = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(handle, &object);
    return object;
}

static inline bool Contains(ItemSet* set, void* item)
{
    return IsInSortedArray_TESBoundObject_BSTArrayHeapAllocator(set, &item);
}

static inline void Insert(ItemSet* set, void* item)
{
    SortedInsert_TESBoundObject_BSTArrayHeapAllocator(set, &item);
}

static inline void SetVisible(ContainerMenu* menu, bool value)
{
    (*(void (**)(ContainerMenu*, bool))(*(uint8_t**)menu + 0x100))(menu, value);
}

static inline void SetList(ContainerMenu* menu, bool value, int index)
{
    (*(void (**)(ContainerMenu*, bool, int))(*(uint8_t**)menu + 0xf0))(menu, value, index);
}

static inline void RefreshPlayer(ItemMessageData* data)
{
    if (data->handle == hPlayer_2) {
        if (AIProcess_GetAll3DUpdateFlags(GetInventory(pPlayer_2)))
            AIProcess_Update3dModel(pPlayer_2->unk300, pPlayer_2, true);
    }
}

uint32_t ContainerMenu_ProcessMessage(ContainerMenu* menu, UIMessage& message)
{
    uint32_t result = 0;
    uint32_t value; // one scratch number: the menu mode on close, the sender handle on item changes
    ContextSave context(0x42);

    switch (message.eType) {
    case UIMT_UPDATE:
        if (menu->ContainerIsAnimatingOpen) {
            ReferencePtr container(Lookup(&menu->containerHandle.id));
            if (!container.ref || BGSOpenCloseForm_GetOpenState(container.ref) != 2) {
                UI* ui = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
                UI_UpdateMenuMode(ui, InterfaceStrings_QContainerMenu(), true);
                menu->ContainerIsAnimatingOpen = false;
            }
        }
        if (!(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->uiMenuMode > 0) && !menu->bMenuOpening) {
            void* target = (*(void* (**)(PlayerObject*, bool))(*(uint8_t**)pPlayer_2 + 0x458))(pPlayer_2, true);
            if (target) {
                NiUpdateData params;
                params.pCamera = 0;
                params.unk10 = 0x200;
                params.FadeNodeDepth = 0;
                params.fTime = 0.0f;
                NiAVObject_UpdateSelected(target, &params);
            }
        }
        result = 2;
        break;

    case UIMT_SHOW: {
        OpenMessageData* data = (OpenMessageData*)message.GetData();
        uint32_t handle = data->handle;
        ContainerMenuBase_SetContainerRef(menu, &handle);
        ContainerMenuBase_SetContainerMenuMode(menu, data->mode);
        if (data->flag) {
            menu->flags &= ~1u;
            menu->ContainerIsAnimatingOpen = true;
        }
        ReferencePtr container(Lookup(&menu->containerHandle.id));
        if (container.ref && container.ref->keywords.HasKeyword(PowerArmor_GetFurnitureKeyword(), 0))
            BSTEventSource_TutorialEvent_Notify(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->eventSource, &TutorialEvent(BSFixedString("PowerArmorTransferEntered")));

        const char* title = "$CONTAINER";
        if (menu->mode == 5) {
            title = "$JUNK JET";
        } else if (menu->mode == 7) {
            title = "$SYRINGER";
        } else if (container.ref) {
            BaseForm* base = container.ref->base;
            if (!(base && base->formType == 0x2d) || ((title = TESNPC_GetShortName(base)) != 0 && *title))
                title = TESObjectREFR_GetDisplayFullName(container.ref);
        }

        Value args[2] = { Value(title), Value(menu->mode) };
        menu->menuObject.Invoke("SetContainerInfo", 0, args, 2);
        ContainerMenu_AddTempDroppedItems(menu);

        if (menu->mode == 2) {
            BSTEventSource_TutorialEvent_Notify(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->eventSource, &TutorialEvent(BSFixedString("PickpocketingEntered")));
            if (container.ref) {
                Reference* actor = container.ref->formType == 0x41 ? container.ref : 0;
                if (actor && PowerArmor_QActorInPowerArmor(actor) && !TESObjectREFR_WornHasKeyword(container.ref, PowerArmor_GetPreventCoreStealingKeyword())) {
                    if (!(Actor_GetCurrentPackage(actor) && Actor_GetCurrentPackage(actor)->pCamera[0x1c] == 0x2c)) {
                        if (ExtraDataList_GetPowerArmorState(actor->unk100) == 2)
                            ContainerMenu_AddTempFusionCore(menu);
                    }
                }
            }
        }

        BSGFxShaderFXTarget_SetToHUDColor(menu->pContainerList_mc__Myptr, menu->mode - 1 <= 1);
        SetVisible(menu, false);
        SetVisible(menu, true);
        menu->menuObject.Invoke("InvalidateLists", 0, 0, 0);
        SetList(menu, false, 0);
        SetList(menu, true, 0);
        ContainerMenuBase_UpdatePlayerHasJunk(menu);
        break;
    }

    case UIMT_HIDE: {
        ReferencePtr container(Lookup(&menu->containerHandle.id));
        if (container.ref && container.ref->keywords.HasKeyword(PowerArmor_GetFurnitureKeyword(), 0))
            BSTEventSource_TutorialEvent_Notify(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->eventSource, &TutorialEvent(BSFixedString("PowerArmorTransferExited")));
        if (menu->mode == 2)
            BSTEventSource_TutorialEvent_Notify(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->eventSource, &TutorialEvent(BSFixedString("PickpocketingExited")));
        ContainerMenu_RemoveTempItems(menu);
        if (container.ref) {
            if (BGSOpenCloseForm_GetOpenState(container.ref) == 1)
                BGSOpenCloseForm_HandleActivate(container.ref, pPlayer_2);
            value = menu->mode;
            if ((value == 1 || value == 8) && menu->uiValueStolenFromContainer > 0) {
                PlayerObject* player = pPlayer_2;
                Actor_StealAlarm(player, container.ref, 0, 0, menu->uiValueStolenFromContainer, TESObjectREFR_GetOwner(container.ref), true);
            } else if (value == 5 || value == 7) {
                PlayerCharacter_UpdateLoadedAmmoRefCount(pPlayer_2);
            }
        }
        break;
    }

    case UIMT_USER_EVENT:
        if (message.GetData()) {
            ItemMessageData* data = (ItemMessageData*)message.GetData();
            if (data->item == strTakeAllTheThings)
                ContainerMenu_TakeAllItems(menu);
        }
        break;

    case UIMT_INVENTORY_UPDATE:
        if (message.GetData()) {
            ItemMessageData* data = (ItemMessageData*)message.GetData();
            value = data->handle.id;
            if (value == hPlayer_2.id || value == menu->containerHandle.id) {
                void* item = data->item;
                if (item) {
                    if (value == hPlayer_2.id && !Contains(&menu->playerItems, item))
                        Insert(&menu->playerItems, item);
                    else if (value == menu->containerHandle.id && !Contains(&menu->containerItems, item))
                        Insert(&menu->containerItems, item);
                } else {
                    SetVisible(menu, value == menu->containerHandle.id);
                    menu->menuObject.Invoke("InvalidateLists", 0, 0, 0);
                    RefreshPlayer(data);
                }
            }
        }
        break;

    default:
        if (!menu->bMenuOpening)
            result = IMenu_ProcessMessage(menu);
        break;
    }

    context.Restore();
    return result;
}
}   // namespace ns_ContainerMenu_ProcessMessage

// @f4 0x141264300  game/interface/menus/ContainerMenu.cpp:882
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_ContainerMenu_TransferItem {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class Actor;
class BGSInventoryItem;
class InventoryUserUIInterfaceEntry;
class PlayerCharacter;
class BGSInventoryInterface;
class TESObjectREFR;
class TESQuest;

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  T *operator->() const { return m_pObject; }
  operator T *() const { return m_pObject; }
  T *m_pObject;
};

class ExtraDataList {
public:
  volatile long uiRefCount;
};
extern void ExtraDataList_dtor(ExtraDataList *);
extern bool ExtraDataList_IsBroken(const ExtraDataList *);
extern void *ExtraDataList_GetExtraData(const ExtraDataList *, unsigned char);

template <class T> class BSTSmartPointer {
public:
  BSTSmartPointer() : pPtr(0) {}
  BSTSmartPointer(const BSTSmartPointer &arOther) : pPtr(arOther.pPtr) {
    if (pPtr)
      _InterlockedIncrement(&pPtr->uiRefCount);
  }
  ~BSTSmartPointer() { Release(pPtr); }
  // __forceinline: the listing has this assignment expanded in place; with plain inline this compiler keeps a call
  // here (the function is past its inlining budget).
  __forceinline BSTSmartPointer &operator=(const BSTSmartPointer &arOther) {
    T *pnew = arOther.pPtr;
    if (pPtr != pnew) {
      if (pnew)
        _InterlockedIncrement(&pnew->uiRefCount);
      T *pold = pPtr;
      pPtr = pnew;
      Release(pold);
    }
    return *this;
  }
  T *operator->() const { return pPtr; }
  static void Release(T *apObject) {
    if (apObject && _InterlockedDecrement(&apObject->uiRefCount) == 0) {
      ExtraDataList_dtor(apObject);
      MemoryManager::Instance().Deallocate(apObject, false);
    }
  }
  T *pPtr;
};

class TESFileArray;
class TESForm {
public:
  virtual ~TESForm();
  virtual void unresolved_vfunc_1(); virtual void unresolved_vfunc_2(); virtual void unresolved_vfunc_3(); virtual void unresolved_vfunc_4(); virtual void unresolved_vfunc_5(); virtual void unresolved_vfunc_6();
  virtual void unresolved_vfunc_7(); virtual void unresolved_vfunc_8(); virtual void unresolved_vfunc_9(); virtual void unresolved_vfunc_10(); virtual void unresolved_vfunc_11(); virtual void unresolved_vfunc_12();
  virtual void unresolved_vfunc_13(); virtual void unresolved_vfunc_14(); virtual void unresolved_vfunc_15(); virtual void unresolved_vfunc_16(); virtual void unresolved_vfunc_17(); virtual void unresolved_vfunc_18();
  virtual void unresolved_vfunc_19(); virtual void unresolved_vfunc_20(); virtual void unresolved_vfunc_21(); virtual void unresolved_vfunc_22(); virtual void unresolved_vfunc_23(); virtual void unresolved_vfunc_24();
  virtual void unresolved_vfunc_25(); virtual void unresolved_vfunc_26(); virtual void unresolved_vfunc_27(); virtual void unresolved_vfunc_28(); virtual void unresolved_vfunc_29(); virtual void unresolved_vfunc_30();
  virtual void unresolved_vfunc_31(); virtual void unresolved_vfunc_32(); virtual void unresolved_vfunc_33(); virtual void unresolved_vfunc_34(); virtual void unresolved_vfunc_35(); virtual void unresolved_vfunc_36();
  virtual void unresolved_vfunc_37(); virtual void unresolved_vfunc_38(); virtual void unresolved_vfunc_39(); virtual void unresolved_vfunc_40(); virtual void unresolved_vfunc_41(); virtual void unresolved_vfunc_42();
  virtual void unresolved_vfunc_43(); virtual void unresolved_vfunc_44(); virtual void unresolved_vfunc_45(); virtual void unresolved_vfunc_46(); virtual void unresolved_vfunc_47(); virtual void unresolved_vfunc_48();
  virtual void unresolved_vfunc_49(); virtual void unresolved_vfunc_50(); virtual void unresolved_vfunc_51(); virtual void unresolved_vfunc_52(); virtual void unresolved_vfunc_53(); virtual void unresolved_vfunc_54();
  virtual void unresolved_vfunc_55(); virtual void unresolved_vfunc_56(); virtual void unresolved_vfunc_57(); virtual void unresolved_vfunc_58(); virtual void unresolved_vfunc_59(); virtual void unresolved_vfunc_60();
  virtual void unresolved_vfunc_61(); virtual void unresolved_vfunc_62(); virtual void unresolved_vfunc_63(); virtual void unresolved_vfunc_64(); virtual void unresolved_vfunc_65(); virtual void unresolved_vfunc_66();
  virtual void unresolved_vfunc_67(); virtual void unresolved_vfunc_68(); virtual void unresolved_vfunc_69(); virtual void unresolved_vfunc_70(); virtual void unresolved_vfunc_71(); virtual void unresolved_vfunc_72();
  virtual void unresolved_vfunc_73();
  bool IsDisabled() const { return (uiFormFlags >> 11) & 1; }
  bool IsDeleted() const { return (uiFormFlags >> 5) & 1; }
  TESFileArray* pSourceFiles;
  unsigned int uiFormFlags;
  unsigned int iFormID;
  unsigned short sInGameFormFlags;
  unsigned char cFormType;
  unsigned char pad1b[5];
};
class TESBoundObject : public TESForm {
public:
  virtual void unresolved_vfunc_74(); virtual void unresolved_vfunc_75(); virtual void unresolved_vfunc_76(); virtual void unresolved_vfunc_77(); virtual void unresolved_vfunc_78(); virtual void unresolved_vfunc_79();
  virtual void unresolved_vfunc_80(); virtual void unresolved_vfunc_81(); virtual void unresolved_vfunc_82(); virtual void unresolved_vfunc_83(); virtual void unresolved_vfunc_84(); virtual void unresolved_vfunc_85();
  virtual void unresolved_vfunc_86(); virtual void unresolved_vfunc_87(); virtual void unresolved_vfunc_88(); virtual void unresolved_vfunc_89(); virtual void unresolved_vfunc_90(); virtual void unresolved_vfunc_91();
  virtual void unresolved_vfunc_92(); virtual void unresolved_vfunc_93(); virtual void unresolved_vfunc_94(); virtual void unresolved_vfunc_95(); virtual void unresolved_vfunc_96(); virtual void unresolved_vfunc_97();
  virtual void HandleRemoveItemFromContainer(TESObjectREFR *apContainer);
};
class TESObjectCONT : public TESBoundObject {
public:
  char pad20[0x168 - 0x20];
  BGSListForm *pContentFilter;
};
class IKeywordFormBase {
public:
  virtual ~IKeywordFormBase();
  virtual bool HasKeyword(const BGSKeyword *apKeyword, const TBO_InstanceData *apData) const;
};
struct TESObjectREFRSink0 {
  virtual ~TESObjectREFRSink0();
};
struct TESObjectREFRSink1 {
  virtual ~TESObjectREFRSink1();
};
struct TESObjectREFRSink2 {
  virtual ~TESObjectREFRSink2();
};
struct TESObjectREFRAnimHolder {
  virtual ~TESObjectREFRAnimHolder();
};
class BSTSmallArrayHeapAllocatorCore {
public:
  void Deallocate();
  unsigned uiCapacity : 31;
  unsigned bLocal : 1;
};
template <class T, unsigned N> class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
  BSTSmallArrayHeapAllocator() {
    uiCapacity = 0;
    bLocal = 1;
  }
  const T *GetBuffer() const { return bLocal ? aLocal : pHeap; }
  union {
    T *pHeap;
    T aLocal[N];
  };
};
template <class T, unsigned N> class BSTSmallArray : public BSTSmallArrayHeapAllocator<T, N>, public BSTArrayBase {
public:
  ~BSTSmallArray() {
    if (this->bLocal || this->pHeap) {
      this->Deallocate();
      size = 0;
    }
  }
  const T &operator[](unsigned auiIndex) const { return this->GetBuffer()[auiIndex]; }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject, public TESObjectREFRSink0, public TESObjectREFRSink1, public TESObjectREFRSink2, public TESObjectREFRAnimHolder, public IKeywordFormBase {
public:
  struct RemoveItemData {
    RemoveItemData(TESBoundObject *apObject, int aiNumber)
        : pObject(apObject), iNumber(aiNumber), eReason(0), pDropLoc(0), pRotate(0) {}
    BSTSmallArray<unsigned int, 4> StackDataA;
    TESBoundObject *pObject;
    int iNumber;
    int eReason;
    TESObjectREFR *pOtherContainer;
    const NiPoint3 *pDropLoc;
    const NiPoint3 *pRotate;
  };
  virtual void unresolved_vfunc_74(); virtual void unresolved_vfunc_75(); virtual void unresolved_vfunc_76(); virtual void unresolved_vfunc_77(); virtual void unresolved_vfunc_78(); virtual void unresolved_vfunc_79();
  virtual void unresolved_vfunc_80(); virtual void unresolved_vfunc_81(); virtual void unresolved_vfunc_82(); virtual void unresolved_vfunc_83(); virtual void unresolved_vfunc_84(); virtual void unresolved_vfunc_85();
  virtual void unresolved_vfunc_86(); virtual void unresolved_vfunc_87(); virtual void unresolved_vfunc_88(); virtual void unresolved_vfunc_89(); virtual void unresolved_vfunc_90(); virtual void unresolved_vfunc_91();
  virtual void unresolved_vfunc_92(); virtual void unresolved_vfunc_93(); virtual void unresolved_vfunc_94(); virtual void unresolved_vfunc_95(); virtual void unresolved_vfunc_96(); virtual void unresolved_vfunc_97();
  virtual void unresolved_vfunc_98(); virtual void unresolved_vfunc_99(); virtual void unresolved_vfunc_100(); virtual void unresolved_vfunc_101(); virtual void unresolved_vfunc_102(); virtual void unresolved_vfunc_103();
  virtual void unresolved_vfunc_104(); virtual void unresolved_vfunc_105(); virtual void unresolved_vfunc_106(); virtual void unresolved_vfunc_107(); virtual void unresolved_vfunc_108();
  virtual ObjectRefHandle RemoveItem(RemoveItemData &arData);
  virtual void unresolved_vfunc_110(); virtual void unresolved_vfunc_111(); virtual void unresolved_vfunc_112(); virtual void unresolved_vfunc_113(); virtual void unresolved_vfunc_114(); virtual void unresolved_vfunc_115();
  virtual void unresolved_vfunc_116(); virtual void unresolved_vfunc_117(); virtual void unresolved_vfunc_118();
  virtual void Set3DUpdateFlag(int aeFlag);
  ObjectRefHandle GetHandle();
  char pad58[0xe0 - 0x58];
  TESBoundObject *pObjectReference;
  char pade8[0x100 - 0xe8];
  ExtraDataList *pExtraList;
  char pad108[8];
};
class Actor : public TESObjectREFR {
public:
  virtual void unresolved_vfunc_120(); virtual void unresolved_vfunc_121(); virtual void unresolved_vfunc_122(); virtual void unresolved_vfunc_123(); virtual void unresolved_vfunc_124(); virtual void unresolved_vfunc_125();
  virtual void unresolved_vfunc_126(); virtual void unresolved_vfunc_127(); virtual void unresolved_vfunc_128(); virtual void unresolved_vfunc_129(); virtual void unresolved_vfunc_130(); virtual void unresolved_vfunc_131();
  virtual void unresolved_vfunc_132(); virtual void unresolved_vfunc_133(); virtual void unresolved_vfunc_134(); virtual void unresolved_vfunc_135(); virtual void unresolved_vfunc_136(); virtual void unresolved_vfunc_137();
  virtual void unresolved_vfunc_138(); virtual void unresolved_vfunc_139(); virtual void unresolved_vfunc_140(); virtual void unresolved_vfunc_141(); virtual void unresolved_vfunc_142(); virtual void unresolved_vfunc_143();
  virtual void unresolved_vfunc_144(); virtual void unresolved_vfunc_145(); virtual void unresolved_vfunc_146(); virtual void unresolved_vfunc_147(); virtual void unresolved_vfunc_148(); virtual void unresolved_vfunc_149();
  virtual void unresolved_vfunc_150(); virtual void unresolved_vfunc_151(); virtual void unresolved_vfunc_152(); virtual void unresolved_vfunc_153(); virtual void unresolved_vfunc_154(); virtual void unresolved_vfunc_155();
  virtual void unresolved_vfunc_156(); virtual void unresolved_vfunc_157(); virtual void unresolved_vfunc_158(); virtual void unresolved_vfunc_159(); virtual void unresolved_vfunc_160(); virtual void unresolved_vfunc_161();
  virtual void unresolved_vfunc_162(); virtual void unresolved_vfunc_163(); virtual void unresolved_vfunc_164(); virtual void unresolved_vfunc_165(); virtual void unresolved_vfunc_166(); virtual void unresolved_vfunc_167();
  virtual void unresolved_vfunc_168(); virtual void unresolved_vfunc_169(); virtual void unresolved_vfunc_170(); virtual void unresolved_vfunc_171(); virtual void unresolved_vfunc_172(); virtual void unresolved_vfunc_173();
  virtual void unresolved_vfunc_174(); virtual void unresolved_vfunc_175(); virtual void unresolved_vfunc_176(); virtual void unresolved_vfunc_177(); virtual void unresolved_vfunc_178(); virtual void unresolved_vfunc_179();
  virtual void unresolved_vfunc_180(); virtual void unresolved_vfunc_181(); virtual void unresolved_vfunc_182(); virtual void unresolved_vfunc_183(); virtual void unresolved_vfunc_184(); virtual void unresolved_vfunc_185();
  virtual void unresolved_vfunc_186(); virtual void unresolved_vfunc_187(); virtual void unresolved_vfunc_188(); virtual void unresolved_vfunc_189(); virtual void unresolved_vfunc_190(); virtual void unresolved_vfunc_191();
  virtual bool IsDead(bool abNotEssential) const;
  char pad110[0x300 - 0x110];
  AIProcess *pCurrentProcess;
  char pad308[0x440 - 0x308];
  unsigned int uiMoreFlags;
};
class PlayerCharacter : public Actor {
public:
  virtual void unresolved_vfunc_193(); virtual void unresolved_vfunc_194(); virtual void unresolved_vfunc_195(); virtual void unresolved_vfunc_196(); virtual void unresolved_vfunc_197();
  virtual void PlayPickUpSound(TESBoundObject *apObject, bool abPickUp, bool abUse);
  virtual void unresolved_vfunc_199(); virtual void unresolved_vfunc_200(); virtual void unresolved_vfunc_201(); virtual void unresolved_vfunc_202(); virtual void unresolved_vfunc_203(); virtual void unresolved_vfunc_204();
  virtual void unresolved_vfunc_205(); virtual void unresolved_vfunc_206(); virtual void unresolved_vfunc_207(); virtual void unresolved_vfunc_208(); virtual void unresolved_vfunc_209(); virtual void unresolved_vfunc_210();
  virtual void unresolved_vfunc_211(); virtual void unresolved_vfunc_212(); virtual void unresolved_vfunc_213(); virtual void unresolved_vfunc_214(); virtual void unresolved_vfunc_215(); virtual void unresolved_vfunc_216();
  virtual void unresolved_vfunc_217(); virtual void unresolved_vfunc_218(); virtual void unresolved_vfunc_219(); virtual void unresolved_vfunc_220(); virtual void unresolved_vfunc_221(); virtual void unresolved_vfunc_222();
  virtual void unresolved_vfunc_223(); virtual void unresolved_vfunc_224(); virtual void unresolved_vfunc_225(); virtual void unresolved_vfunc_226(); virtual void unresolved_vfunc_227(); virtual void unresolved_vfunc_228();
  virtual void unresolved_vfunc_229(); virtual void unresolved_vfunc_230(); virtual void unresolved_vfunc_231(); virtual void unresolved_vfunc_232(); virtual void unresolved_vfunc_233(); virtual void unresolved_vfunc_234();
  virtual void unresolved_vfunc_235();
  virtual void PickUpObject(TESObjectREFR *apObject, int aiCount, bool abPlaySound);
};

class BGSBaseAlias {
public:
  bool IsQuestObject() const { return (uiFlags >> 2) & 1; }
  char pad00[0x1c];
  unsigned int uiFlags;
};
struct BGSRefAliasInstanceData {
  TESQuest *pQuest;
  BGSBaseAlias *pAlias;
  void *pInstancedPackages;
};

// The kit array is an empty shell; this adds the engine's inline members on top of it (same layout).
template <class T, class ALLOC> class BSTArrayT : public ALLOC, public BSTArrayBase {
public:
  class iterator {
  public:
    iterator(T *apItem) : pItem(apItem) {}
    T &operator*() const { return *pItem; }
    iterator &operator++() {
      ++pItem;
      return *this;
    }
    bool operator!=(const iterator &arOther) const { return pItem != arOther.pItem; }
    bool operator!=(const T *apOther) const { return pItem != apOther; }
    T *pItem;
  };
  T *GetData() const { return static_cast<T *>(this->data); }
  iterator begin() { return iterator(!size ? 0 : GetData()); }
  // The end is a plain pointer: the listing computes it into a register with an early-out on an empty array and
  // keeps only the begin iterator in the frame.
  T *end() {
    if (!size)
      return 0;
    return GetData() + size;
  }
  ~BSTArrayT() {
    if (this->data) {
      this->Deallocate();
      size = 0;
    }
  }
  void Add(const T &arItem) {
    uint32_t uiIndex;
    {
      BSTArrayAllocatorFunctor<ALLOC> functor(this);
      uiIndex = AddUninitialized(functor, this->capacity, sizeof(T));
    }
    if (uiIndex != 0xffffffff)
      new (GetData() + uiIndex) T(arItem);
  }
  unsigned int Find(const T &arItem) const {
    unsigned int uiIndex = 0xffffffff;
    const T *pdata = GetData();
    for (uint32_t i = 0; i < size && uiIndex == 0xffffffff; ++i) {
      if (pdata[i] == arItem)
        uiIndex = i;
    }
    return uiIndex;
  }
};
class ExtraAliasInstanceArray {
public:
  char extraData[0x18];
  BSTArrayT<BGSRefAliasInstanceData, BSTArrayHeapAllocator> aAliases;
};

class BGSInventoryItem {
public:
  class Stack {
  public:
    virtual ~Stack();
    volatile long uiRefCount;
    Stack *spNextStack;
    BSTSmartPointer<ExtraDataList> spExtra;
  };
  TESBoundObject *pObject;
};
class InventoryUserUIInterfaceEntry {
public:
  unsigned int InvHandle;
  BSTSmallArray<unsigned short, 4> StackIndices;
};

extern const BGSInventoryItem *BGSInventoryInterface_RequestInventoryItem(const BGSInventoryInterface *, const unsigned int &);
extern TESForm *BGSInventoryInterface_GetItemOwnership(const BGSInventoryInterface *, const unsigned int &);
extern unsigned int BGSInventoryInterface_GetStealValue(const BGSInventoryInterface *, const unsigned int &, unsigned int, TESObjectREFR *,
                                  int, bool);
// The second parameter is the smart pointer the game fills; this file's NiPointer holds exactly one object pointer
// at offset 0, so it is spelled as a reference to that pointer (the listing passes the address of the pointer slot).
extern bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const ObjectRefHandle &, TESObjectREFR *&);
inline TESObjectREFR *ResolveRef(const ObjectRefHandle &ahRef) {
  TESObjectREFR *pref = 0;
  BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(ahRef, pref);
  return pref;
}
extern TBO_InstanceData *BGSInventoryItem_GetInstanceData(const BGSInventoryItem *, unsigned int);
extern bool BGSInventoryItem_IsEquipped_uint(const BGSInventoryItem *, unsigned int);
extern const BGSInventoryItem::Stack *BGSInventoryItem_GetStackAt(const BGSInventoryItem *, unsigned int);
extern bool BGSInventoryItem_IsQuestObject(const BGSInventoryItem *, unsigned int);
extern void BGSInventoryItem_SetEquipStateLocked(BGSInventoryItem *, bool);
extern void SendHUDMessage_ShowHUDMessage(const char *, const char *, bool, bool);
extern BGSKeyword *PowerArmor_GetFurnitureKeyword();
extern TESBoundObject *PowerArmor_GetDefaultBatteryObject();
extern bool InventoryUserUIInterfaceEntry_GetIsFeaturedItem(const InventoryUserUIInterfaceEntry *);
extern BGSSoundDescriptorForm *BGSPickupPutdownSounds_GetPutdownSound(TESForm *, bool);
extern void UIUtils_PlayMenuSound_BGSSoundDescriptorForm(const BGSSoundDescriptorForm *, bool);
extern TESForm *TESObjectREFR_GetOwner(const TESObjectREFR *);
extern bool PlayerCharacter_AttemptPickpocket(PlayerCharacter *, TESObjectREFR *, const InventoryUserUIInterfaceEntry &,
                          const BGSInventoryItem &, int, bool);
extern void PlayerCharacter_AddPlayerAddItemEvent(PlayerCharacter *, TESBoundObject *, TESForm *, TESObjectREFR *, int);
extern void PowerArmor_AddRemoveBatteryMod(Actor &, bool);
extern void Actor_InitiateClearPowerArmorExit(Actor *);
extern void ItemPickpocketed_NotifyOfItemPickpocketed(const Actor *, const Actor *, bool);
// The game passes the handle by value as the address of a copy (its handle class has a copy constructor). The shared
// handle is trivially copyable and would travel in a register, so the parameter is spelled as a reference.
extern void ChestLooted_NotifyOfChestLooted(const ObjectRefHandle &);
extern bool PowerArmor_IsPowerArmorBattery(const TESBoundObject *);
extern const BSFixedString &InterfaceStrings_QContainerMenu();
extern void UIMessageQueue_AddMessage(UIMessageQueue *, const BSFixedString &, int);
extern void PowerArmor_HandleItemTransfer(TESObjectREFR &, TESBoundObject &, bool, BSTSmartPointer<ExtraDataList>);
extern void AIProcess_Update3dModel(AIProcess *, Actor *, bool);

extern BGSInventoryInterface *BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;
extern PlayerCharacter *pPlayer_2;
extern UIMessageQueue *BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
extern const char *sCantPlaceItemInContainer_uValue_str;
extern const char *sCantEquipBrokenItem_uValue_str;
extern const char *sDropQuestItemWarning_uValue_str;

// The closures of the function's lambdas; their bodies are out of line in the game and only called here.
struct CanContainFunc {
  CanContainFunc(TESBoundObject *&arpobj, bool &arcanContain, TBO_InstanceData *&arpinst)
      : pobj(arpobj), canContain(arcanContain), pinst(arpinst) {}
  TESBoundObject *&pobj;
  bool &canContain;
  TBO_InstanceData *&pinst;
};
extern void BGSListForm_ForEachInList_lambda_d94bfea7(BGSListForm *, const CanContainFunc &);

class ContainerMenu;
struct StackFunc {
  StackFunc(unsigned int &aruistackCount, ContainerMenu *apthis, NiPointer<TESObjectREFR> &arspdroppedItem,
            NiPointer<TESObjectREFR> &arspcontainer, ExtraAliasInstanceArray *&arpitemAliasExtra,
            bool &arbanyTempStack, TESObjectREFR::RemoveItemData &ardata)
      : uistackCount(aruistackCount), pthis(apthis), spdroppedItem(arspdroppedItem), spcontainer(arspcontainer),
        pitemAliasExtra(arpitemAliasExtra), banyTempStack(arbanyTempStack), data(ardata) {}
  unsigned int &uistackCount;
  ContainerMenu *pthis;
  NiPointer<TESObjectREFR> &spdroppedItem;
  NiPointer<TESObjectREFR> &spcontainer;
  ExtraAliasInstanceArray *&pitemAliasExtra;
  bool &banyTempStack;
  TESObjectREFR::RemoveItemData &data;
};
template <class FUNC> struct EntryStackVisitor {
  const InventoryUserUIInterfaceEntry *pEntry;
  unsigned int *puiIndex;
  unsigned int *puiCount;
  const FUNC *pFunc;
};
extern void BGSInventoryItem_ForEachStack_lambda_e684aac8(const BGSInventoryItem *, EntryStackVisitor<StackFunc> *);
template <class FUNC> inline void ForEachStack(const InventoryUserUIInterfaceEntry &arEntry, const FUNC &arFunc) {
  const BGSInventoryItem *pitem = BGSInventoryInterface_RequestInventoryItem(BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface, arEntry.InvHandle);
  if (pitem) {
    unsigned int uiIndex = 0;
    unsigned int uiCount = 0;
    EntryStackVisitor<FUNC> visitor = {&arEntry, &uiIndex, &uiCount, &arFunc};
    BGSInventoryItem_ForEachStack_lambda_e684aac8(pitem, &visitor);
  }
}
struct InspectFeaturedItemFunc {
  bool *pisFeaturedItem;
  bool *pabFromContainer;
  ContainerMenu *pthis;
  TESBoundObject **ppobj;
};
extern void ContainerMenu_lambda_f62d03b7_operator_call(InspectFeaturedItemFunc *);

// __forceinline: the listing has this search and its predicate expanded in place; with plain inline this compiler
// keeps a call (the function is past its inlining budget).
template <class ITER, class END, class PRED>
__forceinline void FindAny(ITER first, END last, bool &abFound, PRED pred) {
  // Q14: hand-shaped. The listing keeps the iterator in its frame slot and writes it back on every step; stepping
  // it through a pointer is the only spelling found that gives that store.
  ITER *pfirst = &first;
  for (; first != last && !abFound; ++*pfirst)
    abFound = pred(*first);
}
template <class T> inline T Max(T a, T b) { return a < b ? b : a; }

class ContainerMenuBase {
public:
  virtual ~ContainerMenuBase();
  char pad08[0x410 - 0x8];
  int eMode;
  char pad414[0x428 - 0x414];
  ObjectRefHandle hContainerRef;
  unsigned int pad42c;
};
class ContainerMenu : public ContainerMenuBase {
public:
  enum TRANSFER_RESULT { TRANSFER_0, TRANSFER_1, TRANSFER_2, TRANSFER_3, TRANSFER_4 };
  TRANSFER_RESULT TransferItem(const InventoryUserUIInterfaceEntry &arEntry, unsigned int auiAmount,
                               bool abFromContainer);
  BSGFxShaderFXTarget* pPickpocketInfo_mc;
  unsigned int uiValueStolenFromContainer;
  bool bContainerAccessed;
  bool bAddedTempItems;
  bool bPlantedExplosiveWeapon;
  bool ContainerIsAnimatingOpen;
};
extern bool ContainerMenu_ShouldPlantExplosiveWeapon(const ContainerMenu *, const BGSInventoryItem &);
extern bool ContainerMenu_PlantExplosiveWeapon(ContainerMenu *, const BGSInventoryItem &);
extern void ContainerMenu_RemovePowerArmorBatteries(ContainerMenu *);

inline Actor *AsActor(TESObjectREFR *apRef) { return apRef->cFormType == 0x41 ? static_cast<Actor *>(apRef) : 0; }

// src: PC_PDB_2019 0x141264300
ContainerMenu::TRANSFER_RESULT ContainerMenu::TransferItem(const InventoryUserUIInterfaceEntry &arEntry,
                                                           unsigned int auiAmount, bool abFromContainer) {
  TRANSFER_RESULT eresult = TRANSFER_1;
  const BGSInventoryItem *pitem = BGSInventoryInterface_RequestInventoryItem(BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface, arEntry.InvHandle);
  TESBoundObject *pobj = 0;
  NiPointer<TESObjectREFR> spcontainer;
  BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(hContainerRef, spcontainer.m_pObject);
  bool bwasEquipped = abFromContainer;
  bool isFeaturedItem = false;
  if (pitem) {
    TBO_InstanceData *pinst = BGSInventoryItem_GetInstanceData(pitem, arEntry.StackIndices[0]);
    pobj = pitem->pObject;
    bwasEquipped &= BGSInventoryItem_IsEquipped_uint(pitem, arEntry.StackIndices[0]);
    eresult = (pobj && spcontainer) ? TRANSFER_4 : TRANSFER_0;
    if (!abFromContainer && eresult == TRANSFER_4) {
      TESBoundObject *pbase = spcontainer->pObjectReference;
      TESObjectCONT *pcont = pbase && pbase->cFormType == 0x1f ? static_cast<TESObjectCONT *>(pbase) : 0;
      if (pcont && pcont->pContentFilter) {
        bool canContain = false;
        BGSListForm_ForEachInList_lambda_d94bfea7(pcont->pContentFilter, CanContainFunc(pobj, canContain, pinst));
        if (!canContain)
          SendHUDMessage_ShowHUDMessage(sCantPlaceItemInContainer_uValue_str, 0, true, true);
        eresult = canContain ? TRANSFER_4 : TRANSFER_0;
      }
    }
    if (eresult == TRANSFER_4) {
      const bool bplantExplosive = !abFromContainer && ContainerMenu_ShouldPlantExplosiveWeapon(this, *pitem);
      BSTSmartPointer<ExtraDataList> spextra;
      if (spcontainer->HasKeyword(PowerArmor_GetFurnitureKeyword(), 0) && BGSInventoryItem_GetStackAt(pitem, arEntry.StackIndices[0])) {
        spextra = BGSInventoryItem_GetStackAt(pitem, arEntry.StackIndices[0])->spExtra;
        if (!abFromContainer && ExtraDataList_IsBroken(spextra.pPtr)) {
          SendHUDMessage_ShowHUDMessage(sCantEquipBrokenItem_uValue_str, 0, true, true);
          eresult = TRANSFER_1;
        }
      }
      if (eresult == TRANSFER_4) {
        NiPointer<TESObjectREFR> spdroppedItem;
        ExtraAliasInstanceArray *pitemAliasExtra = 0;
        unsigned int uistackCount = 0;
        TESObjectREFR::RemoveItemData data(pobj, 1);
        if (abFromContainer)
          data.pOtherContainer = pPlayer_2;
        else
          data.pOtherContainer = spcontainer;
        isFeaturedItem = abFromContainer && InventoryUserUIInterfaceEntry_GetIsFeaturedItem(&arEntry);
        bool banyTempStack = false;
        ForEachStack(arEntry, StackFunc(uistackCount, this, spdroppedItem, spcontainer, pitemAliasExtra, banyTempStack,
                                        data));
        const unsigned int uicount = bplantExplosive ? 1 : (auiAmount < uistackCount ? auiAmount : uistackCount);
        data.iNumber = uicount;
        if (abFromContainer)
          pPlayer_2->PlayPickUpSound(pobj, true, false);
        else
          UIUtils_PlayMenuSound_BGSSoundDescriptorForm(BGSPickupPutdownSounds_GetPutdownSound(pobj, true), true);
        InspectFeaturedItemFunc inspectFeaturedItemAfterLoot = {&isFeaturedItem, &abFromContainer, this, &pobj};
        if (abFromContainer && spdroppedItem && !spdroppedItem->IsDisabled() && !spdroppedItem->IsDeleted()) {
          pPlayer_2->PickUpObject(spdroppedItem, uicount, true);
          data.pOtherContainer = 0;
          spcontainer->RemoveItem(data);
          ContainerMenu_lambda_f62d03b7_operator_call(&inspectFeaturedItemAfterLoot);
        } else {
          Actor *pactor = AsActor(spcontainer);
          if (eMode == 2 && !PlayerCharacter_AttemptPickpocket(pPlayer_2, spcontainer, arEntry, *pitem, uicount, abFromContainer)) {
            eresult = TRANSFER_2;
          } else if (abFromContainer) {
            TESForm *powner = pactor ? spcontainer->pObjectReference : TESObjectREFR_GetOwner(spcontainer);
            if (eMode == 2) {
              if (banyTempStack) {
                if (pobj == PowerArmor_GetDefaultBatteryObject() && pactor) {
                  PowerArmor_AddRemoveBatteryMod(*pactor, false);
                  Actor_InitiateClearPowerArmorExit(pactor);
                }
              }
              PlayerCharacter_AddPlayerAddItemEvent(pPlayer_2, pobj, powner, spcontainer, AQUIRE_TYPE_PICKPOCKET);
              ItemPickpocketed_NotifyOfItemPickpocketed(pPlayer_2, AsActor(spcontainer), !bContainerAccessed);
            } else if (pactor && pactor->IsDead(false)) {
              PlayerCharacter_AddPlayerAddItemEvent(pPlayer_2, pobj, powner, spcontainer, AQUIRE_TYPE_DEADBODY);
            } else if (eMode == 1 || eMode == 8) {
              PlayerCharacter_AddPlayerAddItemEvent(pPlayer_2, pobj, powner, spcontainer, AQUIRE_TYPE_STEAL);
            } else {
              PlayerCharacter_AddPlayerAddItemEvent(pPlayer_2, pobj, powner, spcontainer, AQUIRE_TYPE_CONTAINER);
              if (!bContainerAccessed)
                ChestLooted_NotifyOfChestLooted(spcontainer->GetHandle());
            }
            bContainerAccessed = true;
            data.eReason = eMode == 3 ? 5 : ((eMode == 1 || eMode == 2 || eMode == 8) ? 1 : 4);
            if (eMode == 1 || eMode == 8) {
              TESForm *pplayerBase = pPlayer_2->pObjectReference;
              if (BGSInventoryInterface_GetItemOwnership(BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface, arEntry.InvHandle) != pplayerBase) {
                uiValueStolenFromContainer += Max<unsigned int>(
                    1, BGSInventoryInterface_GetStealValue(BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface, arEntry.InvHandle, arEntry.StackIndices[0], spcontainer, uicount,
                                     abFromContainer));
              }
            }
            if (bwasEquipped)
              BGSInventoryItem_SetEquipStateLocked(const_cast<BGSInventoryItem *>(pitem), false);
            spcontainer->RemoveItem(data);
            pobj->HandleRemoveItemFromContainer(spcontainer);
          } else {
            ExtraDataList *plist = spcontainer->pExtraList;
            ExtraAliasInstanceArray *paliasextra = static_cast<ExtraAliasInstanceArray *>(ExtraDataList_GetExtraData(plist, 0x88));
            BSTArrayT<TESQuest *, BSScrapArrayAllocator> questarray;
            if (paliasextra) {
              BSTArrayT<BGSRefAliasInstanceData, BSTArrayHeapAllocator>::iterator it = paliasextra->aAliases.begin();
              BGSRefAliasInstanceData *itend = paliasextra->aAliases.end();
              // Q14: hand-shaped. The listing keeps this iterator in a frame slot (written at the start and after
              // the loop); stepping it through a pointer is the only spelling found that gives those stores.
              BSTArrayT<BGSRefAliasInstanceData, BSTArrayHeapAllocator>::iterator *pit = &it;
              for (; it != itend; ++*pit) {
                BGSRefAliasInstanceData &curr = *it;
                if (curr.pAlias->IsQuestObject())
                  questarray.Add(curr.pQuest);
              }
            }
            bool bsharedQuest = false;
            if (pitemAliasExtra) {
              FindAny(pitemAliasExtra->aAliases.begin(), pitemAliasExtra->aAliases.end(), bsharedQuest,
                      [&questarray](const BGSRefAliasInstanceData &arData) {
                        return arData.pAlias && arData.pAlias->IsQuestObject() &&
                               questarray.Find(arData.pQuest) != 0xffffffff;
                      });
            }
            if (!bsharedQuest && BGSInventoryItem_IsQuestObject(pitem, arEntry.StackIndices[0])) {
              SendHUDMessage_ShowHUDMessage(sDropQuestItemWarning_uValue_str, 0, true, true);
              eresult = TRANSFER_3;
            } else {
              if (spcontainer->HasKeyword(PowerArmor_GetFurnitureKeyword(), 0) && PowerArmor_IsPowerArmorBattery(pobj)) {
                ContainerMenu_RemovePowerArmorBatteries(this);
                UIMessageQueue *pqueue = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
                UIMessageQueue_AddMessage(pqueue, InterfaceStrings_QContainerMenu(), UIMT_HIDE);
              }
              data.eReason = eMode == 3 ? 5 : ((eMode == 1 || eMode == 2 || eMode == 8) ? 1 : 4);
              if (eMode == 8) {
                uiValueStolenFromContainer += Max<unsigned int>(
                    1, BGSInventoryInterface_GetStealValue(BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface, arEntry.InvHandle, arEntry.StackIndices[0], spcontainer, uicount,
                                     abFromContainer));
              } else if (bplantExplosive) {
                if (ContainerMenu_PlantExplosiveWeapon(this, *pitem))
                  data.pOtherContainer = 0;
              }
              pPlayer_2->RemoveItem(data);
            }
            pobj->HandleRemoveItemFromContainer(pPlayer_2);
          }
          if (eresult == TRANSFER_4) {
            if (spcontainer->HasKeyword(PowerArmor_GetFurnitureKeyword(), 0))
              PowerArmor_HandleItemTransfer(*spcontainer, *pobj, abFromContainer, spextra);
            if (pactor && pactor->pCurrentProcess) {
              if (bwasEquipped)
                pactor->Set3DUpdateFlag(1);
              AIProcess_Update3dModel(pactor->pCurrentProcess, pactor, true);
            }
            ContainerMenu_lambda_f62d03b7_operator_call(&inspectFeaturedItemAfterLoot);
          }
        }
      }
    }
  }
  if (bwasEquipped && eresult == TRANSFER_4 && eMode == 3) {
    NiPointer<TESObjectREFR> spref;
    spref.m_pObject = ResolveRef(hContainerRef);
    if (spref) {
      Actor *pactor = AsActor(spref);
      if (pactor)
        pactor->uiMoreFlags |= 0x1000;
    }
  }
  return eresult;
}
}   // namespace ns_ContainerMenu_TransferItem
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x141264f40  game/interface/menus/ContainerMenu.cpp:1196
namespace ns_ContainerMenu_OpenContainerMenu {
// The handle bits of a reference.  src: PC_PDB_2019 (class name)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    unsigned int handle;
};
// A handle to one kind of object.  src: PC_PDB_2019 (class name)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
};


// The kinds of forms.  src: PC_PDB_2019 (enum name); value src: modding community (CommonLibF4)
enum ENUM_FORM_ID {
    kACHR = 0x41,
};

// The extra data of a reference or a stack.  src: PC_PDB_2019 (class name)
class ExtraDataList {
public:
    // src: PC_PDB_2019 (bound name)
    bool GetOwnedNoCrime() const;
};

// A placed object.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class TESObjectREFR {
public:
    // src: PC_PDB_2019 (bound names)
    BSPointerHandle<TESObjectREFR> GetHandle();
    bool IsAnOwner(const Actor* apActor, bool abUseFaction, bool abRequiresOwner) const;

    // The reference as an actor, or null.  src: reasoned
    Actor* AsActor() { return formType == kACHR ? reinterpret_cast<Actor*>(this) : 0; }

    virtual ~TESObjectREFR();
    uint8_t pad08[0x12];
    uint8_t formType;                        // +1A
    uint8_t pad1B[0xe5];
    ExtraDataList* spExtraList;              // +100  (a BSTSmartPointer)
};
// The player.  src: reasoned
extern Actor* pPlayer_2;

// How the container menu opens.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum ContainerMenuMode {
    kLoot = 0,
    kSteal = 1,
    kPickpocket = 2,
};

// Sent when the container menu opens.  src: PC_PDB_2019 (struct name); layout src: reasoned
struct OpenContainerMenuEventData {
    BSPointerHandle<TESObjectREFR> containerRef;   // +0
    ContainerMenuMode mode;                        // +4
    bool containerAnimatingOpen;                   // +8
};

// A source of one event.  src: PC_PDB_2019 (class name)
template <class Event>
class BSTEventSource {
public:
    // src: PC_PDB_2019 (bound name)
    void Notify(const Event& event);
};

// The game's global event sources.  src: PC_PDB_2019 (class name); layout src: reasoned (the list of sources at +10)
class BSTGlobalEvent {
public:
    // One global event source.  src: PC_PDB_2019 (class name); layout src: reasoned (the source at +10)
    template <class Event>
    class EventSource {
    public:
        // src: PC_PDB_2019 (bound name)
        EventSource(void* sourceList);
        uint8_t pad00[0x10];
        BSTEventSource<Event> source;   // +10
    };

    uint8_t pad00[0x10];
    uint8_t eventSources[8];   // +10
};
// The global event singleton.  src: PC_PDB_2019 (BSTGlobalEvent* pinstanceS)
extern BSTGlobalEvent* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
// The container event's source, made on first use, and its storage.  src: PC_PDB_2019 (pinstanceS and cBuffer of
// BSTGlobalEvent::EventSource<OpenContainerMenuEventData>)
extern BSTGlobalEvent::EventSource<OpenContainerMenuEventData>* BSTSingletonSDMBase_pinstanceS_OpenContainerMenuEventData;
extern uint64_t BSTSingletonSDMOpStaticBuffer_cBuffer_OpenContainerMenuEventData[];

// The container event's source.  src: reasoned (made in place on first use)
__forceinline BSTGlobalEvent::EventSource<OpenContainerMenuEventData>* GetOpenContainerMenuEventSource()
{
    if (!BSTSingletonSDMBase_pinstanceS_OpenContainerMenuEventData) {
        BSTSingletonSDMBase_pinstanceS_OpenContainerMenuEventData = new (BSTSingletonSDMOpStaticBuffer_cBuffer_OpenContainerMenuEventData) BSTGlobalEvent::EventSource<OpenContainerMenuEventData>(BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->eventSources);
    }
    return BSTSingletonSDMBase_pinstanceS_OpenContainerMenuEventData;
}


// The container menu.  src: PC_PDB_2019 (class name)
class ContainerMenu : public IMenu {
public:
    // src: PC_PDB_2019 (bound name)
    static void OpenContainerMenu(TESObjectREFR& arContainer, ContainerMenuMode aeMode, bool aContainerAnimatingOpen);
};

// Asks for the container menu on a reference: looting an unowned or allowed container, or stealing from one the
// player does not own; says whether the container plays its opening animation.  src: PC_PDB_2019 0x141264f40
void ContainerMenu::OpenContainerMenu(TESObjectREFR& arContainer, ContainerMenuMode aeMode, bool aContainerAnimatingOpen)
{
    OpenContainerMenuEventData data = { arContainer.GetHandle(), aeMode, aContainerAnimatingOpen };
    if (aeMode == kLoot && !arContainer.AsActor() && !arContainer.IsAnOwner(pPlayer_2, true, false) &&
        !arContainer.spExtraList->GetOwnedNoCrime()) {
        data.mode = kSteal;
    }
    GetOpenContainerMenuEventSource()->source.Notify(data);
}
}   // namespace ns_ContainerMenu_OpenContainerMenu

// @f4 0x141265010  game/interface/menus/ContainerMenu.cpp:612
namespace ns_ContainerMenu_PopulateMenuObj {
namespace Scaleform {
namespace GFx {
// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        bool BValue;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        void ObjectRelease(Value* value, void* data);
    };

    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};
}  // namespace GFx
}  // namespace Scaleform

// The handle of a pointer, split into an index and an age.  src: PC_PDB_2019 (class name)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : handle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : handle(other.handle) {}
    bool operator!=(const BSUntypedPointerHandle& other) const { return handle != other.handle; }
    unsigned int handle;
};
// A handle to an object of one type.  src: PC_PDB_2019 (class name)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
};





// Finds objects by handle.  src: PC_PDB_2019 (class name)
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    // src: PC_PDB_2019 (bound name)
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& object);
};
// A counted pointer found by handle.  src: PC_PDB_2019 (class name)
template <class Interface>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR> {
};
// The player's handle.  src: reasoned
extern BSPointerHandle<TESObjectREFR> hPlayer_2;

// The weight of a form.  src: PC_PDB_2019 (class name)
class TESWeightForm {
public:
    // src: PC_PDB_2019 (bound name)
    static float GetFormWeight(const TESForm* form, const TBO_InstanceData* instance);
};

// An item in an inventory.  src: PC_PDB_2019 (class name)
class BGSInventoryItem {
public:
    // src: PC_PDB_2019 (bound names)
    TBO_InstanceData* GetInstanceData(unsigned int stack) const;
    int GetInventoryValue(unsigned int stack, bool scaled) const;

    TESForm* object;
};

// An inventory entry as the menus show it (0x20 bytes).  src: PC_PDB_2019 (class name); layout src: reasoned (the
// handle +0, the stack indexes as a small array +8)
class InventoryUserUIInterfaceEntry {
public:
    // src: PC_PDB_2019 (bound name)
    bool GetIsStolen(const BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> >& owner,
        int value) const;
    // The entry's first stack.  src: reasoned
    unsigned int GetFirstStack() const
    {
        const uint16_t* stacks = (stackCapacity & 0x80000000) ? localStacks : heapStacks;
        return stacks[0];
    }

    unsigned int hInvHandle;                 // +00  src: PC_PDB_2019 (field names)
    uint32_t pad04;
    uint32_t stackCapacity;                  // +08  high bit: the indexes are stored here
    uint32_t pad0C;
    union {
        uint16_t* heapStacks;
        uint16_t localStacks[4];
    };                                       // +10  (usStackIndexA: a BSTSmallArray<unsigned short,4> at +08)
    uint32_t stackCount;                     // +18
    uint32_t pad1C;
};

// The inventories of all objects.  src: PC_PDB_2019 (class name)
class BGSInventoryInterface {
public:
    // src: PC_PDB_2019 (bound name)
    const BGSInventoryItem* RequestInventoryItem(const unsigned int& handle) const;
};
// The inventory interface singleton.  src: PC_PDB_2019 (BGSInventoryInterface* pinstanceS)
extern BGSInventoryInterface* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;

// The menus' inventory helpers.  src: PC_PDB_2019 (namespace name)
namespace InventoryUserUIUtils {
    // src: PC_PDB_2019 (bound names)
    void PopulateMenuObj(BSPointerHandle<TESObjectREFR> owner, const InventoryUserUIInterfaceEntry& entry,
        Scaleform::GFx::Value& menuObject);
    void PopulateItemCardInfo(const InventoryUserUIInterfaceEntry& entry, Scaleform::GFx::Value& menuObject);
}

// A menu.  src: PC_PDB_2019 (class name)
class IMenu {
public:
    virtual ~IMenu();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();

    uint8_t pad08[0x408];
};

// The base of the container and barter menus.  src: PC_PDB_2019 (class name and virtual order)
class ContainerMenuBase : public IMenu {
public:
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
protected:
    // src: PC_PDB_2019 (vtable entry name)
    virtual void PopulateMenuObj(BSPointerHandle<TESObjectREFR> ahInventoryRef, const InventoryUserUIInterfaceEntry& arEntry,
        Scaleform::GFx::Value& arMenuObj);

public:

    int eMode;                               // +410  src: PC_PDB_2019 (field name; ContainerMenuMode)
    uint32_t pad414;
    DisableHeavyItemsFunc DisableHeavyFunc;  // +418  src: PC_PDB_2019 (field name)
};

// The menu that shows a container's or another actor's inventory.  src: PC_PDB_2019 (class name)
class ContainerMenu : public ContainerMenuBase {
protected:
    virtual void PopulateMenuObj(BSPointerHandle<TESObjectREFR> ahInventoryRef, const InventoryUserUIInterfaceEntry& arEntry,
        Scaleform::GFx::Value& arMenuObj);
    // src: PC_PDB_2019 (bound name)
    bool ShouldPlantExplosiveWeapon(const BGSInventoryItem& item) const;
};

// Fills the movie's object of one entry: the base menu's fields, then for the container's items whether taking them
// is stealing, that they are in the container, and no quantity box for weightless items; for the player's items, no
// quantity box in mode 4 or when the item is an explosive to plant.
// src: PC_PDB_2019 0x141265010
void ContainerMenu::PopulateMenuObj(BSPointerHandle<TESObjectREFR> ahInventoryRef,
    const InventoryUserUIInterfaceEntry& arEntry, Scaleform::GFx::Value& arMenuObj)
{
    ContainerMenuBase::PopulateMenuObj(ahInventoryRef, arEntry, arMenuObj);
    const BGSInventoryItem* item = BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface->RequestInventoryItem(arEntry.hInvHandle);
    if (item) {
        if (ahInventoryRef != hPlayer_2) {
            if (eMode != 3) {
                BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spRef;
                BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahInventoryRef, spRef);
                arMenuObj.SetMember("isStealing",
                    Scaleform::GFx::Value(arEntry.GetIsStolen(spRef, item->GetInventoryValue(arEntry.GetFirstStack(), false))));
            }
            arMenuObj.SetMember("inContainer", Scaleform::GFx::Value(true));
            unsigned int stack = arEntry.GetFirstStack();
            TESForm* object = item->object;
            arMenuObj.SetMember("suppressQuantityMenu",
                Scaleform::GFx::Value(!(TESWeightForm::GetFormWeight(object, item->GetInstanceData(stack)) > 0.0f)));
        } else if (eMode == 4 || ShouldPlantExplosiveWeapon(*item)) {
            arMenuObj.SetMember("suppressQuantityMenu", Scaleform::GFx::Value(true));
        }
    }
}
}   // namespace ns_ContainerMenu_PopulateMenuObj

// @f4 0x1412652a0  game/interface/menus/ContainerMenu.cpp:1244
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_ContainerMenu_UpdateItemPickpocketInfo {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1412652a0 (function name, the parameters aSelectedIndex, aInContainer and aQuantity and the locals)
// src: PDB 1.10.155 (namespace, class, struct, enumeration, enumerator, member, method, virtual function and template
// argument names and the layouts of the stand-in types; untouched ranges are gaps named by their offset)

class Actor;
class TESActorBase;
class BGSVoiceType;
class TrapEntry;
class TargetEntry;
class TrapData;
namespace MagicSystem
{
    enum CastingSource {};
}
struct BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent
{
    struct Event;
}
enum BIPED_OBJECT {};
enum RESET_3D_FLAGS {};
enum IO_TASK_PRIORITY {};
enum MENU_RENDER_CONTEXT {};
enum COMMAND_REFUSAL_TYPE {};
class ActorValueInfo;
class TESGlobal;

template <class T>
struct BSTSmartPointerIntrusiveRefCount;
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer;

// src: PDB 1.10.155 (enumeration, the enumerators)
enum ITEM_REMOVE_REASON
{
    IRR_NONE = 0,
    IRR_STEALING = 1,
    IRR_SELLING = 2,
    IRR_DROPPING = 3,
    IRR_STORE_IN_CONTAINER = 4,
    IRR_STORE_IN_TEAMMATE = 5
};

// src: PDB 1.10.155 (enumeration, the enumerators)
enum AQUIRE_TYPE
{
    AQUIRE_TYPE_NONE = 0,
    AQUIRE_TYPE_STEAL = 1,
    AQUIRE_TYPE_BUY = 2,
    AQUIRE_TYPE_PICKPOCKET = 3,
    AQUIRE_TYPE_PICKUP = 4,
    AQUIRE_TYPE_CONTAINER = 5,
    AQUIRE_TYPE_DEADBODY = 6,
    AQUIRE_TYPE_COUNT = 7
};

// src: PDB 1.10.155 (enumeration, the enumerators)
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

// src: PDB 1.10.155 (class, base, the constants, the destructor, IncRefCount, DecRefCount and QHandleEntryIndex)
class BSHandleRefObject : public NiRefObject
{
public:
    enum Constants
    {
        REFCOUNT_BITS = 10,
        REFCOUNT_MASK = 0x3ff,
        VALIDITY_BIT = 1,
        HANDLE_INDEX_MASK = 0x1fffff
    };

    virtual ~BSHandleRefObject();

    void IncRefCount();
    void DecRefCount();
    unsigned int QHandleEntryIndex() const;
};

// src: PDB 1.10.155 (the handle reference count's increment; no shared-map copy)
inline void BSHandleRefObject::IncRefCount()
{
    _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount));
}

// src: PDB 1.10.155 (the decrement, which deletes the object when no reference is left; no shared-map copy)
inline void BSHandleRefObject::DecRefCount()
{
    if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & REFCOUNT_MASK) == 0) DeleteThis();
}

// src: PDB 1.10.155 (the handle entry index kept above the count and the validity bit; no shared-map copy)
inline unsigned int BSHandleRefObject::QHandleEntryIndex() const
{
    return m_uiRefCount >> (REFCOUNT_BITS + VALIDITY_BIT);
}

template <class T, class Manager>
class BSPointerHandleManagerInterface;

// src: PDB 1.10.155 (class template, the constants, member, QAge, QIndex and IsBitwiseNull; the handle manager's interface reads
// the protected members, so the debug data's labels imply its friend line)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum HandleBitfieldConstants
    {
        H_ARRAY_BITS = IndexBits,
        H_AGE_BITS = AgeBits,
        H_AGE_OFFSET = IndexBits,
        H_ARRAY_MASK = (1 << IndexBits) - 1,
        H_AGE_MASK = ((1 << AgeBits) - 1) << IndexBits
    };

protected:
    template <class T, class Manager>
    friend class BSPointerHandleManagerInterface;

    unsigned int QAge() const { return iBits & H_AGE_MASK; }
    unsigned int QIndex() const { return iBits & H_ARRAY_MASK; }
    bool IsBitwiseNull() const { return !iBits; }

    unsigned int iBits;
};

// src: PDB 1.10.155 (class template, base)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

// src: PDB 1.10.155 (class template, member, the constructors, the destructor, the conversion, the dereference, the assignment
// of a pointer and getPtr)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject) m_pObject->DecRefCount();
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pReleased = m_pObject;
            if (apObject) apObject->IncRefCount();
            m_pObject = apObject;
            if (pReleased) pReleased->DecRefCount();
        }
        return *this;
    }

    T* getPtr() const { return m_pObject; }

protected:
    T* m_pObject;
};

// src: PDB 1.10.155 (class template, the nested class Entry with its constants, members, IsValid with its parameter aiAge, QAge
// and IsInUse)
template <class Handle>
class BSPointerHandleManager
{
public:
    class Entry
    {
    public:
        enum EntryBitfieldConstants
        {
            FREE_LIST_MASK = 0x1fffff,
            AGE_INC = 0x200000,
            IN_USE_BIT = 0x4000000
        };

        bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
        unsigned int QAge() const { return iHandleEntryBits & Handle::H_AGE_MASK; }
        unsigned int IsInUse() const { return iHandleEntryBits & IN_USE_BIT; }

        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// src: PDB 1.10.155 (class, base)
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >
{
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries (src: PDB 1.10.155), the handle manager's table of
// entries: a class template's static the shared map does not name, so it is read through its address.
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// src: PC_PDB_2019 0x140023870, 0x14000ac90 (GetSmartPointer, the parameters aHandle and spSmartPointerOut); src: PDB 1.10.155
// (class template, the typedefs ObjectType, H and EntryType)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    typedef T ObjectType;
    typedef BSPointerHandle<T> H;
    typedef typename Manager::Entry EntryType;

    static bool GetSmartPointer(const H& aHandle, NiPointer<T>& spSmartPointerOut);
};

// src: PC_PDB_2019 0x140023870, 0x14000ac90 (the Actor and TESObjectREFR instances)
template <class T, class Manager>
inline bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const H& aHandle, NiPointer<T>& spSmartPointerOut)
{
    if (!aHandle.IsBitwiseNull())
    {
        const unsigned int uiIndex = aHandle.QIndex();
        const unsigned int uiAge = aHandle.QAge();

        EntryType& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];

        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.getPtr());

        // the entry must still be in use, of the handle's age, and the object must still name this entry
        if (!rEntry.IsValid(uiAge) ||
            spSmartPointerOut->QHandleEntryIndex() != uiIndex)
        {
            spSmartPointerOut = 0;
        }
    }
    else
    {
        spSmartPointerOut = 0;
    }

    return spSmartPointerOut != 0;
}

// src: PDB 1.10.155 (class template, base, the typedefs ObjectType and H, the constructor from a handle)
template <class HandleManagerInterface>
class BSPointerHandleSmartPointer : public NiPointer<typename HandleManagerInterface::ObjectType>
{
public:
    typedef typename HandleManagerInterface::ObjectType ObjectType;
    typedef typename HandleManagerInterface::H H;

    BSPointerHandleSmartPointer(const H& ahHandle) { HandleManagerInterface::GetSmartPointer(ahHandle, *this); }
};



// src: PDB 1.10.155 (class template, member, the destructor, the comparison, the dereference and the increment)
template <class T>
class BSTArrayConstIterator
{
    template <class TElement, class TArrayAllocator>
    friend class BSTArray;

public:
    ~BSTArrayConstIterator() {}

    bool operator!=(const BSTArrayConstIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    const T& operator*() const { return *pCurrent; }
    BSTArrayConstIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

protected:
    BSTArrayConstIterator(const T* apItem) : pCurrent(apItem) {}

    const T* pCurrent;
};

// src: PDB 1.10.155 (class template, member, the comparison, the dereference and the decrement)
template <class T>
class BSTArrayIterator
{
    template <class TElement, class TArrayAllocator>
    friend class BSTArray;

public:
    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator--()
    {
        --pCurrent;
        return *this;
    }

protected:
    BSTArrayIterator(T* apItem) : pCurrent(apItem) {}

    T* pCurrent;
};

// src: PC_PDB_2019 0x141b11be0 (Deallocate); src: PDB 1.10.155 (members, Initialize, QAllocSize and QBuffer, with the bodies of the
// game's own copies)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Initialize()
    {
        uiAllocSize = 0;
        uiUsingInternalBuffer = 1;
    }

    unsigned int QAllocSize() const { return uiAllocSize; }

    void* QBuffer() { return uiUsingInternalBuffer ? Buffer.InternalA : Buffer.pExternal; }
    const void* QBuffer() const { return uiUsingInternalBuffer ? Buffer.InternalA : Buffer.pExternal; }

    void Deallocate();

    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union
    {
        unsigned char InternalA[8];
        void* pExternal;
    } Buffer;
};

// src: PDB 1.10.155 (the buffer union, the constructor, QAllocSize, QBuffer and Deallocate); the union's byte view is not used here
template <unsigned int BufferBytes>
class BSTSmallArrayHeapAllocator
{
public:
    BSTSmallArrayHeapAllocator() { ExtendedBuffer.Core.Initialize(); }

    unsigned int QAllocSize() const { return ExtendedBuffer.Core.QAllocSize(); }
    void* QBuffer() { return ExtendedBuffer.Core.QBuffer(); }
    const void* QBuffer() const { return ExtendedBuffer.Core.QBuffer(); }
    void Deallocate() { ExtendedBuffer.Core.Deallocate(); }

    union
    {
        BSTSmallArrayHeapAllocatorCore Core;
        uint8_t unknown000[BufferBytes + 0x8];
    } ExtendedBuffer;
};

// src: PDB 1.10.155 (class template over the shared allocator and base: the constructor, the destructor, operator[],
// AddUninitialized, Add, Clear with its parameter, RBegin and REnd, and the member template ForEach)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArray() {}
    ~BSTArray() { Clear(true); }

    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
    const T& operator[](unsigned int auiIndex) const { return static_cast<const T*>(this->QBuffer())[auiIndex]; }

    BSTArrayIterator<T> RBegin()
    {
        return BSTArrayIterator<T>(size == 0 ? 0 : &this->QBuffer()[size - 1]);
    }
    BSTArrayIterator<T> REnd()
    {
        return BSTArrayIterator<T>(size == 0 ? 0 : this->QBuffer() - 1);
    }

    unsigned int AddUninitialized()
    {
        return BSTArrayBase::AddUninitialized(BSTArrayAllocatorFunctor<TAllocator>(this), this->QAllocSize(), sizeof(T));
    }

    unsigned int Add(const T& arItem)
    {
        const unsigned int uiIndex = AddUninitialized();
        if (uiIndex != 0xffffffff) new (&(*this)[uiIndex]) T(arItem);
        return uiIndex;
    }

    void Clear(bool abFreeMemory)
    {
        T* pElement = static_cast<T*>(this->QBuffer());
        if (pElement)
        {
            const unsigned int uiCount = size;
            for (unsigned int uiElement = 0; uiElement < uiCount; ++uiElement)
            {
                pElement->~T();
                ++pElement;
            }
            if (abFreeMemory) this->Deallocate();
            size = 0;
        }
    }

    template <class TFunctor>
    BSContainer::ForEachResult ForEach(TFunctor& arFunctor) const;
};

// src: PDB 1.10.155 (the base, the default constructor); the allocator's buffer holds the array's first items
template <class T, unsigned int ItemCount>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * ItemCount> >
{
public:
    BSTSmallArray() {}
};

class TESObject;
class TESBoundObject;

// src: PDB 1.10.155 (class, base)
class TESObject : public TESForm
{
public:
    virtual bool IsBoundAnimObject();
    virtual TESWaterForm* GetWaterType() const;
    virtual bool IsAutoCalc() const;
    virtual void SetAutoCalc(bool);
    virtual void Clone3D(TESObjectREFR*, NiPointer<NiAVObject>&, bool);
    virtual void UnClone3D(TESObjectREFR*);
    virtual bool IsMarker();
    virtual bool IsOcclusionMarker();
    virtual bool ReplaceModel();
    virtual unsigned int IncRef();
    virtual unsigned int DecRef();
    virtual NiAVObject* LoadGraphics(TESObjectREFR*);
};

// src: PDB 1.10.155 (class, base, the destructor; its members are one gap)
class TESBoundObject : public TESObject
{
public:
    virtual TBO_InstanceData* CreateInstanceData(const TBO_InstanceData*) const;
    virtual const TBO_InstanceData* GetBaseInstanceData() const;
    virtual bool GetAttachedMarkersVisible(NiAVObject*) const;
    virtual void SetAttachedMarkersVisible(NiAVObject*, bool);
    virtual bool QSupportsCountPerInstance() const;
    virtual void SetObjectVoiceType(BGSVoiceType*);
    virtual BGSVoiceType* GetObjectVoiceType() const;
    virtual BGSSoundDescriptorForm* GetSoundForTag(const BSFixedString&) const;
    virtual void Clone3D(TESObjectREFR*, NiPointer<NiAVObject>&);
    virtual bool ReplaceModel(const char*);
    virtual bool GetActivateText(TESObjectREFR*, BSStringT<char, -1, DynamicMemoryManagementPol>&);
    virtual COMMAND_REFUSAL_TYPE CalculateDoFavor(Actor*, bool, TESObjectREFR*, float) const;
    virtual void HandleRemoveItemFromContainer(TESObjectREFR*);
    virtual void OnRemove3D(NiAVObject*);

    uint8_t unknown020[0x48];
};

class BGSInventoryItem;

class BGSInventoryList;

// src: PDB 1.10.155 (namespace, class, members, QInvHandle)
namespace InventoryInterface
{
    // src: PDB 1.10.155 (namespace, class, member)
    class Handle
    {
    public:
        operator const unsigned int&() const { return uiID; }

    private:
        unsigned int uiID;   // 00
    };
}

// src: PC_PDB_2019 0x140aec830 (GetEntryCount); src: PDB 1.10.155 (class, members, QStackID with its parameter auiIndex,
// QInvHandle)
class InventoryUserUIInterfaceEntry
{
public:
    unsigned int GetEntryCount() const;
    unsigned int QStackID(unsigned int auiIndex) const { return usStackIndexA[auiIndex]; }
    const InventoryInterface::Handle& QInvHandle() const { return hInvHandle; }

protected:
    InventoryInterface::Handle hInvHandle;             // 00
    BSTSmallArray<unsigned short, 4> usStackIndexA;    // 08
};

// src: PDB 1.10.155 (class, members; the base is one gap)
class InventoryUserUIInterface
{
protected:
    unsigned char unknown000[0x60];
    BSTArray<InventoryUserUIInterfaceEntry, BSTArrayHeapAllocator> StackedEntriesA;
    bool bEntriesInvalid;
    unsigned char unknown079[0x7];
};

// src: PDB 1.10.155 (class, base, member, QObject)
class BGSInventoryItem
{
public:
    class Stack;

    static BGSInventoryItem& GetScratchItem();

    TESBoundObject* QObject() const { return pObject; }

    TESBoundObject* pObject;   // 00
    uint8_t unknown008[0x8];
};

class TESObjectREFR;

// src: PDB 1.10.155 (the destructor, GetActorValue, GetPermanentActorValue and GetBaseActorValue)
class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo&) const;
    virtual float GetPermanentActorValue(const ActorValueInfo&) const;
    virtual float GetBaseActorValue(const ActorValueInfo&) const;
};

// src: PC_PDB_2019 0x1403fc730 (RemoveTemporaryInventoryItems); src: PDB 1.10.155 (class, the first eight bases, the destructor,
// GetBaseActorValue and the new virtual functions up to Is3rdPersonVisible in the PDB's order, the nested struct RemoveItemData,
// GetOwner, the members; the size, 0x110)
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

    TESForm* GetOwner() const;

    uint8_t unknown060[0x58];
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    uint8_t unknown100[0x10];
};

// src: PC_PDB_2019 0x140236510 (the constructor and its parameters); src: PDB 1.10.155 (members)
struct TESObjectREFR::RemoveItemData
{
    RemoveItemData(TESBoundObject* apObject, int aiNumber, ITEM_REMOVE_REASON aeReason, unsigned int auiStackID,
                   TESObjectREFR* apOtherCont, const NiPoint3* apDropLoc, const NiPoint3* apRotate)
        : pObject(apObject), iNumber(aiNumber), eReason(aeReason), pOtherContainer(apOtherCont), pDropLoc(apDropLoc),
          pRotate(apRotate)
    {
        if (auiStackID != 0xffffffff) StackDataA.Add(auiStackID);
    }

    BSTSmallArray<unsigned int, 4> StackDataA;  // 00
    TESBoundObject* pObject;                     // 20
    int iNumber;                                 // 28
    ITEM_REMOVE_REASON eReason;                  // 2c
    TESObjectREFR* pOtherContainer;              // 30
    const NiPoint3* pDropLoc;                    // 38
    const NiPoint3* pRotate;                     // 40
};

// src: PDB 1.10.155 (class, the first base)
class Actor : public TESObjectREFR
{
public:
    uint8_t unknown110[0x380];
};

// src: PDB 1.10.155 (class, the first base)
class PlayerCharacter : public Actor
{
};

// a .data global with no name in the shared map: the player (pPlayer, src: PDB 1.10.155)
extern NiPointer<PlayerCharacter> pPlayer_2;

// src: PC_PDB_2019 0x1401a3650 (RequestInventoryItem), 0x1401a38f0 (GetStealValue); src: PDB 1.10.155 (class)
class BGSInventoryInterface
{
public:
    const BGSInventoryItem* RequestInventoryItem(const unsigned int& arHandleID) const;
    unsigned int GetStealValue(const unsigned int&, unsigned int, TESObjectREFR*, int, bool) const;
};

// The singleton's instance pointer, read at its use through its placeholder because the checker binds only placeholders: the
// zero-initialised function-local static pinstanceS of the singleton base's QInstancePtr (src: PDB 1.10.155), which the game
// reads where the code calls QInstance().
extern BGSInventoryInterface* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;

// src: PC_PDB_2019 0x14016a290 (GetFormWeight); src: PDB 1.10.155 (class)
class TESWeightForm
{
public:
    static float GetFormWeight(const TESForm*, const TBO_InstanceData*);
};

// src: PC_PDB_2019 0x14065d360 (ComputePickpocketSuccess); src: PDB 1.10.155 (class)
class AiFormulas
{
public:
    static int ComputePickpocketSuccess(float, float, unsigned int, float, Actor*, Actor*, TESForm*, bool);
};

// src: PDB 1.10.155 (the overload and its parameters), with the body of the game's own copy 0x140014400
inline unsigned int BSMAX(unsigned int iA, unsigned int iB)
{
    return iA > iB ? iA : iB;
}


// src: PC_PDB_2019 0x14006b1f0 (QInstance); src: PDB 1.10.155 (class, base, QAGILITY, QPERCEPTION and the two members used)
class ActorValue : public BSTSingletonImplicit<ActorValue>
{
public:
    static const ActorValueInfo& QAGILITY() { return *QInstance().pAGILITY; }
    static const ActorValueInfo& QPERCEPTION() { return *QInstance().pPERCEPTION; }

    uint8_t unknown000[0x18];
    ActorValueInfo* pAGILITY;      // 18
    uint8_t unknown020[0x150];
    ActorValueInfo* pPERCEPTION;   // 170
};

class UIShaderFXInfo;

// src: PDB 1.10.155 (enumeration, enumerators)
enum UI_MESSAGE_RESULTS
{
    UIMR_HANDLED = 0,
    UIMR_IGNORE = 1,
    UIMR_PASS_ON = 2
};

// src: PDB 1.10.155 (struct template, the nested class Allocator): a private declaration, because the shared header
// BSTAlignedHeapArrayAllocator_16.h names the nested class differently
template <int AlignBytes>
struct BSTAlignedHeapArrayAllocator
{
    class Allocator;
};

namespace Scaleform
{
// src: PDB 1.10.155 (class, the destructor, member)
class RefCountImplCore
{
public:
    virtual ~RefCountImplCore();

protected:
    volatile int RefCount;   // 08
};

// src: PDB 1.10.155 (class, base)
class RefCountImpl : public RefCountImplCore
{
};

// src: PDB 1.10.155 (class template, base)
template <class CountImpl, int StatId>
class RefCountBaseStatImpl : public CountImpl
{
};

// src: PDB 1.10.155 (class template, base)
template <class Owner, int StatId>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, StatId>
{
};

// src: PDB 1.10.155 (class template; its new and delete operators are left out)
template <int Tag>
class NewOverrideBase
{
};

namespace GFx
{
// src: PDB 1.10.155 (class, base, the nested struct Params, the destructor, Call)
class FunctionHandler : public RefCountBase<FunctionHandler, 2>
{
public:
    struct Params;

    virtual ~FunctionHandler();
    virtual void Call(const Params&) = 0;
};

// src: PDB 1.10.155 (class Value: the enumerations ValueTypeControl and ValueType with the enumerators used, the nested class
// ObjectInterface with Invoke and ObjectRelease, the union ValueUnion, the members, the constructors, the destructor,
// GetType, IsDisplayObject, Invoke, IsManagedValue and ReleaseManagedValue); the library forces GetType, IsDisplayObject,
// Invoke and IsManagedValue inline
class Value
{
protected:
    enum ValueTypeControl
    {
        VTC_ConvertBit = 0x80,
        VTC_ManagedBit = 0x40,
        VTC_OrphanedBit = 0x20,
        VTC_TypeMask = 0x8f
    };

    // src: PDB 1.10.155 (class, base, the virtual destructor, Invoke and ObjectRelease)
    class ObjectInterface : public NewOverrideBase<327>
    {
    public:
        virtual ~ObjectInterface() {}

        bool Invoke(void* apData, Value* apResult, const char* apName, const Value* apArgs, unsigned __int64 auiArgCount,
                    bool abDisplayObject);
        void ObjectRelease(Value* apValue, void* apData);
    };

public:
    enum ValueType
    {
        VT_Undefined = 0x00,
        VT_Boolean = 0x02,
        VT_Integer = 0x04,
        VT_DisplayObject = 0x0a
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool abVal) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = abVal; }
    Value(int aiVal) : pObjectInterface(0), Type(VT_Integer) { mValue.IValue = aiVal; }
    ~Value()
    {
        if (IsManagedValue()) ReleaseManagedValue();
        Type = VT_Undefined;
    }

    __forceinline ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    __forceinline bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }

    __forceinline bool Invoke(const char* apName, Value* apResult, const Value* apArgs, unsigned __int64 auiArgCount)
    {
        return pObjectInterface->Invoke(mValue.pData, apResult, apName, apArgs, auiArgCount, IsDisplayObject());
    }

protected:
    // src: PDB 1.10.155 (the member union of the script value)
    union ValueUnion
    {
        long IValue;
        unsigned long UIValue;
        double NValue;
        bool BValue;
        const char* pString;
        const char** pStringManaged;
        const wchar_t* pStringW;
        void* pData;
    };

    ObjectInterface* pObjectInterface;   // 00
    ValueType Type;                      // 08
    ValueUnion mValue;                   // 10
    unsigned __int64 DataAux;            // 18

    __forceinline bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }
};
}
}

// src: PDB 1.10.155 (class, base, the destructor, MapCodeObjectFunctions, Call)
class SWFToCodeFunctionHandler : public Scaleform::GFx::FunctionHandler
{
public:
    virtual ~SWFToCodeFunctionHandler();

    virtual void MapCodeObjectFunctions();
    virtual void Call(const Scaleform::GFx::FunctionHandler::Params&);
};


// src: PDB 1.10.155 (class, bases, the destructor, the virtual functions of the primary table in order, member MenuObj; the
// members after it are one gap)
class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser
{
public:
    virtual ~IMenu();

    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage&);
    virtual void AdvanceMovie(float, unsigned __int64);
    virtual void PreDisplay();
    virtual void PostDisplay();
    virtual bool PassesRenderConditionText(MENU_RENDER_CONTEXT, const BSFixedString&) const;
    virtual void SetIsTopButtonBar(bool);
    virtual void OnMenuStackChanged(const BSFixedString&, bool);
    virtual void OnMenuDisplayStateChanged();
    virtual void OnAddedToMenuStack();
    virtual void OnRemovedFromMenuStack();
    virtual bool CanAdvanceMovie(bool) const;
    virtual bool CanHandleWhenDisabled(const ButtonEvent*);
    virtual bool OnButtonEventRelease(const BSFixedString&);

private:
    virtual bool CacheShaderFXQuadsForRenderer_Impl();

public:
    virtual void TransferCachedShaderFXQuadsForRenderer(const BSFixedString&);
    virtual void SetViewportRect(const NiRect<float>&);

protected:
    Scaleform::GFx::Value MenuObj;   // 20
    unsigned char unknown040[0x30];
};

// src: PDB 1.10.155 (class, base, the destructor, AppendShaderFXInfos; its members are one gap)
class GameMenuBase : public IMenu
{
protected:
    virtual ~GameMenuBase();

private:
    virtual void AppendShaderFXInfos(BSTArray<UIShaderFXInfo, BSTAlignedHeapArrayAllocator<16>::Allocator>&,
                                     BSTArray<UIShaderFXInfo, BSTAlignedHeapArrayAllocator<16>::Allocator>&) const;

protected:
    unsigned char unknown070[0x70];
};

// src: PDB 1.10.155 (enumeration, enumerators)
enum ContainerMenuMode
{
    LOOT = 0,
    STEALING_FROM_CONTAINER = 1,
    PICKPOCKET = 2,
    TEAMMATE = 3,
    POWER_ARMOR = 4,
    JUNK_JET_RELOAD = 5,
    WORKBENCH = 6,
    SYRINGER_RELOAD = 7,
    STEALING_FROM_POWER_ARMOR = 8
};

// src: PC_PDB_2019 0x140b0c2f0 (UpdateList_Helper); src: PDB 1.10.155 (class, bases, the destructor, QContainerRef, QContainerMenuMode, the virtual
// functions of the primary table in order, members; untouched ranges are gaps named by their offset)
class ContainerMenuBase : public GameMenuBase, public BSTEventSink<InvInterfaceStateChangeEvent>, public BSTEventSink<MenuOpenCloseEvent>
{
public:
    virtual ~ContainerMenuBase();

protected:
    const BSPointerHandle<TESObjectREFR>& QContainerRef() const { return hContainerRef; }
    ContainerMenuMode QContainerMenuMode() const { return eMode; }

    virtual void ConfirmInvestment();
    virtual void DoItemTransfer(unsigned int, unsigned int, bool) = 0;
    virtual bool GetDisplayBarterValues() const;
    virtual bool GetCanEquipItem(int, bool);
    virtual bool GetIsItemEquipped(int, bool);
    virtual void ToggleItemEquipped(int, bool);
    virtual unsigned int GetItemValue(int, bool);
    virtual const InventoryUserUIInterfaceEntry* GetInventoryItemByListIndex(bool, unsigned int);
    virtual void PopulateMenuObj(BSPointerHandle<TESObjectREFR>, const InventoryUserUIInterfaceEntry&, Scaleform::GFx::Value&) = 0;
    virtual void SetMenuSuppressed(bool);
    virtual void UpdateEncumbranceAndCaps(bool, int);
    virtual void UpdateItemPickpocketInfo(int, bool, int);
    virtual void UpdateList(bool) = 0;

    unsigned char unknown0f0[0xb0];
    InventoryUserUIInterface PlayerInv;      // 1a0
    InventoryUserUIInterface ContainerInv;   // 220
    unsigned char unknown2a0[0x170];
    ContainerMenuMode eMode;                 // 410
    unsigned char unknown414[0x14];

private:
    BSPointerHandle<TESObjectREFR> hContainerRef;   // 428
    unsigned char unknown42c[0x4];
};

// src: PC_PDB_2019 0x1412652a0 (UpdateItemPickpocketInfo); src: PDB 1.10.155 (class, base, the destructor, ShouldPlantExplosiveWeapon)
class ContainerMenu : public ContainerMenuBase
{
public:
    virtual ~ContainerMenu();

protected:
    virtual void UpdateItemPickpocketInfo(int aSelectedIndex, bool aInContainer, int aQuantity);

    bool ShouldPlantExplosiveWeapon(const BGSInventoryItem& arItem) const;
};

// src: PC_PDB_2019 0x1412652a0
void ContainerMenu::UpdateItemPickpocketInfo(int aSelectedIndex, bool aInContainer, int aQuantity)
{
    if (QContainerMenuMode() == PICKPOCKET)
    {
        const InventoryUserUIInterfaceEntry* pEntry =
            (aSelectedIndex != -1) ? GetInventoryItemByListIndex(aInContainer, aSelectedIndex) : 0;
        const BGSInventoryItem* pItem = pEntry ? BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface->RequestInventoryItem(pEntry->QInvHandle()) : 0;

        int iPickpocketResult = 0;
        if (pItem)
        {
            BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spcontainer(QContainerRef());
            if (spcontainer)
            {
                // the container reference is an actor when its form type is the PDB's ACHR_ID (0x41); the shared header's TESForm
                // declares no IsActor helper, so the form type is read here
                Actor* pActor = (spcontainer->cFormType == 0x41) ? static_cast<Actor*>(spcontainer.getPtr()) : 0;
                if (pActor)
                {
                    if (ShouldPlantExplosiveWeapon(*pItem))
                        aQuantity = 1;
                    else if (aQuantity == -1)
                        aQuantity = static_cast<int>(pEntry->GetEntryCount());

                    // Q14: the steal value of the selected stack, kept for the bytes (the PDB lists no such local)
                    const unsigned int uiStealValue = BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface->GetStealValue(pEntry->QInvHandle(), pEntry->QStackID(0),
                        spcontainer, aQuantity, aInContainer);
                    // Q14: the weight of the selected quantity, kept for the bytes (the PDB lists no such local)
                    const float fWeight =
                        TESWeightForm::GetFormWeight(pItem->QObject(), 0) * static_cast<unsigned int>(aQuantity);
                    iPickpocketResult = AiFormulas::ComputePickpocketSuccess(
                        pPlayer_2->GetActorValue(ActorValue::QAGILITY()),
                        pActor->GetActorValue(ActorValue::QPERCEPTION()),
                        BSMAX(uiStealValue, 1u),
                        fWeight,
                        pPlayer_2,
                        pActor,
                        pItem->QObject(),
                        !aInContainer);
                }
            }
        }

        Scaleform::GFx::Value argsA[3] = { pItem != 0, aInContainer, iPickpocketResult };
        MenuObj.Invoke("UpdatePickpocketInfo", 0, argsA, 3);
    }
}
}   // namespace ns_ContainerMenu_UpdateItemPickpocketInfo
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1412655c0  game/interface/menus/ContainerMenu.cpp:1479
namespace ns_ContainerMenu_UpdateList {
// src: PC_PDB_2019 0x1412655c0 (function name, the parameter abInContainer and the locals listArray, containerValidFunc,
// hplayerRef and playerValidFunc)
// src: PDB 1.10.155 (namespace, class, struct, enumeration, enumerator, member, method, typedef and template argument names and
// the layouts of the stand-in types; untouched ranges are gaps named by their offset)

class Actor;
class TESBoundObject;
struct UIShaderFXInfo;


// src: PDB 1.10.155 (class template, member, the constructor; the destructor, the conversion, the dereference, the
// assignment of a pointer and getPtr are header definitions after the class, where the debug data places them)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer();

    operator T*() const;
    T* operator->() const;

    NiPointer& operator=(T* apObject);

    T* getPtr() const;

protected:
    T* m_pObject;
};

// src: PC_PDB_2019 0x14000a2c0 (the TESObjectREFR instance)
template <class T>
inline NiPointer<T>::~NiPointer()
{
    if (m_pObject) m_pObject->DecRefCount();
}

// src: PDB 1.10.155 (the conversion to the pointer)
template <class T>
inline NiPointer<T>::operator T*() const
{
    return m_pObject;
}

// src: PDB 1.10.155 (the dereference)
template <class T>
inline T* NiPointer<T>::operator->() const
{
    return m_pObject;
}

// src: PC_PDB_2019 0x14000a3b0 (the TESObjectREFR instance)
template <class T>
inline NiPointer<T>& NiPointer<T>::operator=(T* apObject)
{
    if (m_pObject != apObject)
    {
        T* pReleased = m_pObject;
        if (apObject) apObject->IncRefCount();
        m_pObject = apObject;
        if (pReleased) pReleased->DecRefCount();
    }
    return *this;
}

// src: PDB 1.10.155 (getPtr)
template <class T>
inline T* NiPointer<T>::getPtr() const
{
    return m_pObject;
}

// src: PDB 1.10.155 (class, base, the constants, the destructor, IncRefCount, DecRefCount and QHandleEntryIndex)
class BSHandleRefObject : public NiRefObject
{
public:
    enum Constants
    {
        REFCOUNT_BITS = 10,
        REFCOUNT_MASK = 0x3ff,
        VALIDITY_BIT = 1,
        HANDLE_INDEX_MASK = 0x1fffff
    };

    virtual ~BSHandleRefObject();

    void IncRefCount();
    void DecRefCount();
    unsigned int QHandleEntryIndex() const;
};

// src: PDB 1.10.155 (the handle reference count's increment; no shared-map copy)
inline void BSHandleRefObject::IncRefCount()
{
    _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount));
}

// src: PDB 1.10.155 (the decrement, which deletes the object when no reference is left; no shared-map copy)
inline void BSHandleRefObject::DecRefCount()
{
    if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & REFCOUNT_MASK) == 0) DeleteThis();
}

// src: PDB 1.10.155 (the handle entry index kept above the count and the validity bit; no shared-map copy)
inline unsigned int BSHandleRefObject::QHandleEntryIndex() const
{
    return m_uiRefCount >> (REFCOUNT_BITS + VALIDITY_BIT);
}

template <class T, class Manager>
class BSPointerHandleManagerInterface;

// src: PDB 1.10.155 (class template, the constants, member, the two constructors, QAge, QIndex, IsBitwiseNull and
// SetBitwiseNull; the handle manager's interface reads the protected members, so the debug data's labels imply its friend line)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum HandleBitfieldConstants
    {
        H_ARRAY_BITS = IndexBits,
        H_AGE_BITS = AgeBits,
        H_AGE_OFFSET = IndexBits,
        H_ARRAY_MASK = (1 << IndexBits) - 1,
        H_AGE_MASK = ((1 << AgeBits) - 1) << IndexBits
    };

    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(unsigned int auiBits) : iBits(auiBits) {}

protected:
    template <class T, class Manager>
    friend class BSPointerHandleManagerInterface;

    unsigned int QAge() const { return iBits & H_AGE_MASK; }
    unsigned int QIndex() const { return iBits & H_ARRAY_MASK; }
    bool IsBitwiseNull() const { return !iBits; }
    void SetBitwiseNull() { iBits = 0; }

    unsigned int iBits;
};

// src: PDB 1.10.155 (class template, base, the copy constructor)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const BSPointerHandle& ahHandle) : Handle(ahHandle) {}
};

// src: PDB 1.10.155 (class template, the nested class Entry with its constants, members, IsValid with its parameter aiAge, QAge
// and IsInUse)
template <class Handle>
class BSPointerHandleManager
{
public:
    class Entry
    {
    public:
        enum EntryBitfieldConstants
        {
            FREE_LIST_MASK = 0x1fffff,
            AGE_INC = 0x200000,
            IN_USE_BIT = 0x4000000
        };

        bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
        unsigned int QAge() const { return iHandleEntryBits & Handle::H_AGE_MASK; }
        unsigned int IsInUse() const { return iHandleEntryBits & IN_USE_BIT; }

        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// src: PDB 1.10.155 (class, base)
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >
{
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries (src: PDB 1.10.155), the handle manager's table of
// entries: a class template's static the shared map does not name, so it is read through its address.
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// src: PC_PDB_2019 0x14000ab60 (GetSmartPointer, the parameters aHandle and spSmartPointerOut); src: PDB 1.10.155 (class
// template, the typedefs ObjectType, H and EntryType)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    typedef T ObjectType;
    typedef BSPointerHandle<T> H;
    typedef typename Manager::Entry EntryType;

    static bool GetSmartPointer(H& aHandle, NiPointer<T>& spSmartPointerOut);
};

// src: PC_PDB_2019 0x14000ab60 (the TESObjectREFR instance)
template <class T, class Manager>
inline bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(H& aHandle, NiPointer<T>& spSmartPointerOut)
{
    if (!aHandle.IsBitwiseNull())
    {
        const unsigned int uiIndex = aHandle.QIndex();
        const unsigned int uiAge = aHandle.QAge();

        EntryType& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];

        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.getPtr());

        // a stale handle (the entry no longer in use, of another age, or naming another object) is cleared as well
        if (!rEntry.IsValid(uiAge) ||
            spSmartPointerOut->QHandleEntryIndex() != uiIndex)
        {
            aHandle.SetBitwiseNull();
            spSmartPointerOut = 0;
        }
    }
    else
    {
        spSmartPointerOut = 0;
    }

    return spSmartPointerOut != 0;
}

// src: PDB 1.10.155 (class template, base, the typedefs ObjectType and H, the constructor from a handle)
template <class HandleManagerInterface>
class BSPointerHandleSmartPointer : public NiPointer<typename HandleManagerInterface::ObjectType>
{
public:
    typedef typename HandleManagerInterface::ObjectType ObjectType;
    typedef typename HandleManagerInterface::H H;

    BSPointerHandleSmartPointer(H& ahHandle) { HandleManagerInterface::GetSmartPointer(ahHandle, *this); }
};

// src: PDB 1.10.155 (class, base, the destructor, IsActor, the members): a private stand-in, because the shared header's
// TESForm declares no IsActor; the form type 0x41 is the PDB's ACHR_ID. Actor is only declared here, so the pointer is
// converted as it is.
class TESForm : public BaseFormComponent
{
public:
    virtual ~TESForm();

    Actor* IsActor() { return (cFormType == 0x41) ? reinterpret_cast<Actor*>(this) : 0; }

private:
    TESFileContainer SourceFiles;      // 08
    unsigned int iFormFlags;           // 10
    unsigned int iFormID;              // 14
    unsigned short sInGameFormFlags;   // 18
    unsigned char cFormType;           // 1a
};

// src: PC_PDB_2019 0x140411410 (GetHandle); src: PDB 1.10.155 (class, the first two bases, the destructor)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    BSPointerHandle<TESObjectREFR> GetHandle();

protected:
    virtual ~TESObjectREFR();

    unsigned char unknown030[0xe0];
};

// src: PDB 1.10.155 (enumeration, enumerators)
enum DETECTION_PRIORITY
{
    DETECTION_PRIORITY_NONE = 0,
    DETECTION_PRIORITY_VERY_LOW = 1,
    DETECTION_PRIORITY_LOW = 2,
    DETECTION_PRIORITY_NORMAL = 3,
    DETECTION_PRIORITY_HIGH = 4,
    DETECTION_PRIORITY_CRITICAL = 5,
    DETECTION_PRIORITY_COUNT = 6
};

// src: PC_PDB_2019 0x140daa580 (RequestDetectionLevel); src: PDB 1.10.155 (class, the first base, the destructor)
class Actor : public TESObjectREFR
{
public:
    virtual ~Actor();

    int RequestDetectionLevel(Actor*, DETECTION_PRIORITY);
};

// src: PDB 1.10.155 (class, the first base, the destructor)
class PlayerCharacter : public Actor
{
public:
    virtual ~PlayerCharacter();
};

// a .data global with no name in the shared map: the player (pPlayer, src: PDB 1.10.155)
extern NiPointer<PlayerCharacter> pPlayer_2;



// src: PDB 1.10.155 (struct template, the nested class Allocator): a private declaration, because the shared header
// BSTAlignedHeapArrayAllocator_16.h names the nested class differently
template <int AlignBytes>
struct BSTAlignedHeapArrayAllocator
{
    class Allocator;
};

namespace Scaleform
{
// src: PDB 1.10.155 (class, the destructor, member)
class RefCountImplCore
{
public:
    virtual ~RefCountImplCore();

protected:
    volatile int RefCount;   // 08
};

// src: PDB 1.10.155 (class, base)
class RefCountImpl : public RefCountImplCore
{
};

// src: PDB 1.10.155 (class template, base)
template <class CountImpl, int StatId>
class RefCountBaseStatImpl : public CountImpl
{
};

// src: PDB 1.10.155 (class template, base)
template <class Owner, int StatId>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, StatId>
{
};

// src: PDB 1.10.155 (class template; its new and delete operators are left out)
template <int Tag>
class NewOverrideBase
{
};

namespace GFx
{
// src: PDB 1.10.155 (class, base, the nested struct Params, the destructor, Call)
class FunctionHandler : public RefCountBase<FunctionHandler, 2>
{
public:
    struct Params;

    virtual ~FunctionHandler();
    virtual void Call(const Params&) = 0;
};

// src: PDB 1.10.155 (class Value: the enumerations ValueTypeControl and ValueType with the enumerators used, the nested class
// ObjectInterface with GetMember and ObjectRelease, the union ValueUnion, the members, the constructor, the destructor,
// GetType, IsDisplayObject, GetMember, IsManagedValue and ReleaseManagedValue); the library forces GetType, IsDisplayObject,
// GetMember and IsManagedValue inline
class Value
{
protected:
    enum ValueTypeControl
    {
        VTC_ConvertBit = 0x80,
        VTC_ManagedBit = 0x40,
        VTC_OrphanedBit = 0x20,
        VTC_TypeMask = 0x8f
    };

    // src: PDB 1.10.155 (class, base, the virtual destructor, ObjectRelease and GetMember; its other members are left out)
    class ObjectInterface : public NewOverrideBase<327>
    {
    public:
        virtual ~ObjectInterface() {}

        void ObjectRelease(Value*, void*);
        bool GetMember(void*, const char*, Value*, bool) const;
    };

public:
    enum ValueType
    {
        VT_Undefined = 0x00,
        VT_DisplayObject = 0x0a
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    ~Value()
    {
        if (IsManagedValue()) ReleaseManagedValue();
        Type = VT_Undefined;
    }

    __forceinline ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    __forceinline bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }

    __forceinline bool GetMember(const char* apMemberName, Value* apMemberOut) const
    {
        return pObjectInterface->GetMember(mValue.pData, apMemberName, apMemberOut, IsDisplayObject());
    }

protected:
    union ValueUnion
    {
        double NValue;
        void* pData;
    };

    ObjectInterface* pObjectInterface;   // 00
    ValueType Type;                      // 08
    ValueUnion mValue;                   // 10
    unsigned __int64 DataAux;            // 18

    __forceinline bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }
};
}
}

// src: PDB 1.10.155 (class, base, the destructor, MapCodeObjectFunctions, Call)
class SWFToCodeFunctionHandler : public Scaleform::GFx::FunctionHandler
{
public:
    virtual ~SWFToCodeFunctionHandler();

    virtual void MapCodeObjectFunctions();
    virtual void Call(const Params&);
};


// src: PDB 1.10.155 (enumeration, enumerators)
enum UI_MESSAGE_RESULTS
{
    UIMR_HANDLED = 0,
    UIMR_IGNORE = 1,
    UIMR_PASS_ON = 2
};

// src: PDB 1.10.155 (enumeration, enumerators)
enum MENU_RENDER_CONTEXT
{
    MRC_MENU_DELETE = 0,
    MRC_PRE_DISPLAY = 1,
    MRC_RENDER_SCREENSPACE = 2,
    MRC_RENDER_COPYQUADS = 3,
    MRC_RENDER_IMAGESPACE = 4,
    MRC_ENSURE_DISPLAY_MENU_CALLED = 5,
    MRC_POST_DISPLAY = 6
};

// src: PDB 1.10.155 (class, bases, the destructor, the virtual functions of the primary table in order, member MenuObj; the
// members after it are one gap)
class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser
{
public:
    virtual ~IMenu();

    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage&);
    virtual void AdvanceMovie(float, unsigned __int64);
    virtual void PreDisplay();
    virtual void PostDisplay();
    virtual bool PassesRenderConditionText(MENU_RENDER_CONTEXT, const BSFixedString&) const;
    virtual void SetIsTopButtonBar(bool);
    virtual void OnMenuStackChanged(const BSFixedString&, bool);
    virtual void OnMenuDisplayStateChanged();
    virtual void OnAddedToMenuStack();
    virtual void OnRemovedFromMenuStack();
    virtual bool CanAdvanceMovie(bool) const;
    virtual bool CanHandleWhenDisabled(const ButtonEvent*);
    virtual bool OnButtonEventRelease(const BSFixedString&);

private:
    virtual bool CacheShaderFXQuadsForRenderer_Impl();

public:
    virtual void TransferCachedShaderFXQuadsForRenderer(const BSFixedString&);
    virtual void SetViewportRect(const NiRect<float>&);

protected:
    Scaleform::GFx::Value MenuObj;   // 20
    unsigned char unknown040[0x30];
};

// src: PDB 1.10.155 (class, base, the destructor, AppendShaderFXInfos; its members are one gap)
class GameMenuBase : public IMenu
{
protected:
    virtual ~GameMenuBase();

private:
    virtual void AppendShaderFXInfos(BSTArray<UIShaderFXInfo, BSTAlignedHeapArrayAllocator<16>::Allocator>&,
                                     BSTArray<UIShaderFXInfo, BSTAlignedHeapArrayAllocator<16>::Allocator>&) const;

protected:
    unsigned char unknown070[0x70];
};

// src: PDB 1.10.155 (enumeration, enumerators)
enum ContainerMenuMode
{
    LOOT = 0,
    STEALING_FROM_CONTAINER = 1,
    PICKPOCKET = 2,
    TEAMMATE = 3,
    POWER_ARMOR = 4,
    JUNK_JET_RELOAD = 5,
    WORKBENCH = 6,
    SYRINGER_RELOAD = 7,
    STEALING_FROM_POWER_ARMOR = 8
};

// src: PC_PDB_2019 0x140b0c2f0 (UpdateList_Helper); src: PDB 1.10.155 (class, bases, the nested class IValidFunc, the
// destructor, QContainerRef, the virtual functions of the primary table in order, members; untouched ranges are gaps named by
// their offset)
class ContainerMenuBase : public GameMenuBase, public BSTEventSink<InvInterfaceStateChangeEvent>, public BSTEventSink<MenuOpenCloseEvent>
{
public:
    // src: PDB 1.10.155 (class, members, the constructor with its parameters ahInventoryRef and arMenu, the copy constructor,
    // operator() and the assignment)
    class IValidFunc
    {
    public:
        IValidFunc(BSPointerHandle<TESObjectREFR> ahInventoryRef, ContainerMenuBase& arMenu) : hInventoryRef(ahInventoryRef), rMenu(arMenu) {}

        virtual bool operator()(const BGSInventoryItem&, unsigned int) const = 0;

    protected:
        IValidFunc(const IValidFunc&);
        IValidFunc& operator=(const IValidFunc&);

        BSPointerHandle<TESObjectREFR> hInventoryRef;   // 08
        ContainerMenuBase& rMenu;                       // 10
    };

    virtual ~ContainerMenuBase();

protected:
    const BSPointerHandle<TESObjectREFR>& QContainerRef() const { return hContainerRef; }

    virtual void ConfirmInvestment();
    virtual void DoItemTransfer(unsigned int, unsigned int, bool) = 0;
    virtual bool GetDisplayBarterValues() const;
    virtual bool GetCanEquipItem(int, bool);
    virtual bool GetIsItemEquipped(int, bool);
    virtual void ToggleItemEquipped(int, bool);
    virtual unsigned int GetItemValue(int, bool);
    virtual const InventoryUserUIInterfaceEntry* GetInventoryItemByListIndex(bool, unsigned int);
    virtual void PopulateMenuObj(BSPointerHandle<TESObjectREFR>, const InventoryUserUIInterfaceEntry&, Scaleform::GFx::Value&) = 0;
    virtual void SetMenuSuppressed(bool);
    virtual void UpdateEncumbranceAndCaps(bool, int);
    virtual void UpdateItemPickpocketInfo(int, bool, int);
    virtual void UpdateList(bool) = 0;

    void UpdateList_Helper(InventoryUserUIInterface&, BSTArray<const TESBoundObject*, BSTArrayHeapAllocator>&, Scaleform::GFx::Value&,
                           IValidFunc&, bool);

    unsigned char unknown0f0[0xb0];
    InventoryUserUIInterface PlayerInv;                                                  // 1a0
    InventoryUserUIInterface ContainerInv;                                               // 220
    unsigned char unknown2a0[0x140];
    BSTArray<const TESBoundObject*, BSTArrayHeapAllocator> PartialPlayerUpdateList;      // 3e0
    BSTArray<const TESBoundObject*, BSTArrayHeapAllocator> PartialContainerUpdateList;   // 3f8
    ContainerMenuMode eMode;                                                             // 410
    unsigned char unknown414[0x14];

private:
    BSPointerHandle<TESObjectREFR> hContainerRef;   // 428
    unsigned char unknown42c[0x4];
};

namespace nsContainerMenu
{
    // src: PC_PDB_2019 0x141268f20 (the constructor, its parameters ahInventoryRef, arMenu and aeMode); src: PDB 1.10.155
    // (namespace, class, base, members, operator(), the copy constructor and the assignment)
    class ValidFunc : public ContainerMenuBase::IValidFunc
    {
    public:
        ValidFunc(BSPointerHandle<TESObjectREFR> ahInventoryRef, ContainerMenuBase& arMenu, ContainerMenuMode aeMode) :
            IValidFunc(ahInventoryRef, arMenu),
            eMode(aeMode)
        {
            BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spInventoryRef(ahInventoryRef);
            Actor* pInventoryActor = spInventoryRef ? spInventoryRef->IsActor() : 0;
            iDetectionLevel = pInventoryActor ? pInventoryActor->RequestDetectionLevel(pPlayer_2, DETECTION_PRIORITY_NORMAL) : 0;
        }

        virtual bool operator()(const BGSInventoryItem&, unsigned int) const;

    private:
        ValidFunc(const ValidFunc&);
        ValidFunc& operator=(const ValidFunc&);

        ContainerMenuMode eMode;   // 18
        int iDetectionLevel;       // 1c
    };
}

// src: PC_PDB_2019 0x1412655c0 (UpdateList); src: PDB 1.10.155 (class, base, the destructor)
class ContainerMenu : public ContainerMenuBase
{
public:
    virtual ~ContainerMenu();

protected:
    virtual void UpdateList(bool abInContainer);
};

// src: PC_PDB_2019 0x1412655c0
void ContainerMenu::UpdateList(bool abInContainer)
{
    Scaleform::GFx::Value listArray;

    if (abInContainer)
    {
        nsContainerMenu::ValidFunc containerValidFunc(QContainerRef(), *this, eMode);
        MenuObj.GetMember("containerListArray", &listArray);
        UpdateList_Helper(ContainerInv, PartialContainerUpdateList, listArray, containerValidFunc, true);
    }
    else
    {
        BSPointerHandle<TESObjectREFR> hplayerRef = pPlayer_2->GetHandle();
        nsContainerMenu::ValidFunc playerValidFunc(hplayerRef, *this, eMode);
        MenuObj.GetMember("playerListArray", &listArray);
        UpdateList_Helper(PlayerInv, PartialPlayerUpdateList, listArray, playerValidFunc, false);
    }

    UpdateEncumbranceAndCaps(abInContainer, 0);
}
}   // namespace ns_ContainerMenu_UpdateList

// @f4 0x141265810  game/interface/menus/ContainerMenu.cpp:703
namespace ns_ContainerMenu_DoItemTransfer {
// The handle of a pointer, split into an index and an age.  src: PC_PDB_2019 (class name)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    unsigned int handle;
};
// A handle to an object of one type.  src: PC_PDB_2019 (class name)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
};



// A placed object.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4: BSHandleRefObject at
// +20)
class TESObjectREFR : public TESForm {
public:
    // src: PC_PDB_2019 (bound name)
    const char* GetDisplayFullName();

    BSHandleRefObject handleRef;   // +20
};

// A counted pointer to a scene object.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer {
public:
    NiPointer() : ptr(0) {}
    ~NiPointer()
    {
        if (ptr) {
            ptr->handleRef.DecRefCount();
        }
    }
    NiPointer& operator=(NiPointer&& other)
    {
        if (this != &other) {
            if (ptr) {
                ptr->handleRef.DecRefCount();
            }
            ptr = other.ptr;
            other.ptr = 0;
        }
        return *this;
    }
    T* operator->() const { return ptr; }
    operator T*() const { return ptr; }
    T* ptr;
};

// Finds objects by handle.  src: PC_PDB_2019 (class name)
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    // src: PC_PDB_2019 (bound name)
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& object);
};

// The game's inventory lists.  src: PC_PDB_2019 (namespace name)
namespace InventoryInterface {
    // An item in the inventory lists.  src: PC_PDB_2019 (class name); layout src: reasoned (4 bytes)
    class Handle {
    public:
        unsigned int id;
    };
}

// An item in an inventory.  src: PC_PDB_2019 (class name)

// An inventory entry as the menus show it (0x20 bytes).  src: PC_PDB_2019 (class name); layout src: reasoned (the
// handle +0, the stack indexes as a small array +8)
class InventoryUserUIInterfaceEntry {
public:
    // The entry's first stack.  src: reasoned
    unsigned int GetFirstStack() const
    {
        const uint16_t* stacks = (stackCapacity & 0x80000000) ? localStacks : heapStacks;
        return stacks[0];
    }

    InventoryInterface::Handle hInvHandle;   // +00  src: PC_PDB_2019 (field names)
    uint32_t pad04;
    uint32_t stackCapacity;                  // +08  high bit: the indexes are stored here
    uint32_t pad0C;
    union {
        uint16_t* heapStacks;
        uint16_t localStacks[4];
    };                                       // +10  (usStackIndexA: a BSTSmallArray<unsigned short,4> at +08)
    uint32_t stackCount;                     // +18
    uint32_t pad1C;
};
// The entry used for an index out of range.  src: reasoned
extern InventoryUserUIInterfaceEntry InventoryUserUIInterface_INVALID_ENTRY;

// The entries of one inventory as a menu lists them.  src: PC_PDB_2019 (class name); layout src: reasoned (the
// entries at +60, a flag at +78)
class InventoryUserUIInterface {
public:
    // src: PC_PDB_2019 (bound name)
    void QueueListUpdate();
    // The entry at an index, or the empty one.  src: reasoned
    const InventoryUserUIInterfaceEntry& GetEntry(int index) const
    {
        return !listChanged && index >= 0 && unsigned int(index) < entryCount ? entries[unsigned int(index)]
                                                                               : InventoryUserUIInterface_INVALID_ENTRY;
    }

    uint8_t pad00[0x60];
    InventoryUserUIInterfaceEntry* entries;   // +60
    uint32_t entryCapacity;
    uint32_t pad6C;
    uint32_t entryCount;                      // +70
    uint32_t pad74;
    bool listChanged;                         // +78
    uint8_t pad79[7];
};

// The inventories of all objects.  src: PC_PDB_2019 (class name)
class BGSInventoryInterface {
public:
    // src: PC_PDB_2019 (bound name)
    const BGSInventoryItem* RequestInventoryItem(const unsigned int& handle) const;
};
// The inventory interface singleton.  src: PC_PDB_2019 (BGSInventoryInterface* pinstanceS)
extern BGSInventoryInterface* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;

// A string the engine shares by pointer.  src: PC_PDB_2019 (class name)
// The interface's menu names.  src: PC_PDB_2019 (namespace name)
namespace InterfaceStrings {
    // src: PC_PDB_2019 (bound name)
    const BSFixedString& QContainerMenu();
}
// The kinds of menu messages.  src: PC_PDB_2019 (enum name); value src: modding community (CommonLibF4)
enum UI_MESSAGE_TYPE {
    kHide = 3,
};
// The queue of menu messages.  src: PC_PDB_2019 (class name)
class UIMessageQueue {
public:
    // src: PC_PDB_2019 (bound name)
    void AddMessage(const BSFixedString& menu, UI_MESSAGE_TYPE type);
    // The queue.  src: modding community (CommonLibF4 UIMessageQueue::GetSingleton)
    static UIMessageQueue* GetSingleton();
};
// The menu message queue.  src: PC_PDB_2019 (UIMessageQueue* pinstanceS)
extern UIMessageQueue* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
inline UIMessageQueue* UIMessageQueue::GetSingleton() { return BSTSingletonSDMBase_pinstanceS_UIMessageQueue; }

// The player.  src: PC_PDB_2019 (class name)
class PlayerCharacter {
public:
    // Groups the inventory-change messages sent while it lives.  src: PC_PDB_2019 (class name)
    class ScopedInventoryChangeMessageContext {
    public:
        // src: PC_PDB_2019 (bound names)
        ScopedInventoryChangeMessageContext(bool groupMessages, bool silent);
        ~ScopedInventoryChangeMessageContext();
        uint8_t pad00[1];
    };
};

// The messages of the HUD.  src: PC_PDB_2019 (namespace name)
namespace SendHUDMessage {
    // src: PC_PDB_2019 (bound name)
    void ShowHUDMessage(const char* message, const char* sound, bool throttle, bool warning);
}
// The crimes of taking items.  src: PC_PDB_2019 (namespace name)
namespace ItemSteal {
    // src: PC_PDB_2019 (bound name)
    void NotifyOfItemSteal(unsigned int count);
}

// src: PC_PDB_2019 (bound name)
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);
// The message shown when a teammate cannot carry more.  src: PC_PDB_2019 (symbol name)
extern SettingT<GameSettingCollection> sTeammateOverencumbered;
// The format "%s %s".  src: reasoned
extern const char str_s_s_5[];

// The modes of the container menu.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum ContainerMenuMode {
    kLoot = 0,
    kSteal = 1,
    kPickpocket = 2,
    kTeammate = 3,
    kPowerArmor = 4,
    kStealingPowerArmor = 8,
};

// A menu.  src: PC_PDB_2019 (class name)
class IMenu {
public:
    virtual ~IMenu();
};

// The base of the container and barter menus.  src: PC_PDB_2019 (class name and layout)
class ContainerMenuBase : public IMenu {
protected:
    // src: PC_PDB_2019 (bound name)
    bool ClampItemAmountByWeight(const BGSInventoryItem& item, unsigned int stack, unsigned int count,
        unsigned int& clampedCount, bool fromContainer) const;

public:
    uint8_t pad08[0x198];
    InventoryUserUIInterface PlayerInv;              // +1A0
    InventoryUserUIInterface ContainerInv;           // +220
    uint8_t pad2A0[0x170];
    ContainerMenuMode eMode;                         // +410
    uint8_t pad414[0x14];
    BSPointerHandle<TESObjectREFR> hContainerRef;    // +428
    uint8_t pad42C[4];
};

// The menu that shows a container's items next to the player's.  src: PC_PDB_2019 (class name)
class ContainerMenu : public ContainerMenuBase {
public:
    // The results of moving an item.  src: PC_PDB_2019 (enum name); values src: reasoned
    enum TRANSFER_RESULT {
        kTransferFailed = 0,
        kTransferDone = 1,
        kTransferTooHeavy = 2,
        kTransferStolen = 4,
    };
    // src: PC_PDB_2019 (bound name)
    TRANSFER_RESULT TransferItem(const InventoryUserUIInterfaceEntry& entry, unsigned int count, bool fromContainer);

protected:
    // src: PC_PDB_2019 (bound names)
    virtual void DoItemTransfer(unsigned int auiItemIndex, unsigned int auiAmount, bool abFromContainer);
    bool IsPlantedExplosiveWeapon(const BGSInventoryItem& item, unsigned int stack) const;
};

// Moves the chosen amount of one entry between the lists: clamps the amount by what the receiver can carry (one at a
// time for power armor), tells the player when a teammate can carry nothing more, and after the move closes the menu
// or refreshes both lists and reports a theft.
// src: PC_PDB_2019 0x141265810
void ContainerMenu::DoItemTransfer(unsigned int auiItemIndex, unsigned int auiAmount, bool abFromContainer)
{
    PlayerCharacter::ScopedInventoryChangeMessageContext scopedMessageContext(true, false);
    const InventoryUserUIInterfaceEntry& entry =
        abFromContainer ? ContainerInv.GetEntry(auiItemIndex) : PlayerInv.GetEntry(auiItemIndex);
    const BGSInventoryItem* item = BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface->RequestInventoryItem(entry.hInvHandle.id);
    if (item && !IsPlantedExplosiveWeapon(*item, entry.GetFirstStack())) {
        unsigned int uiamount = auiAmount;
        ClampItemAmountByWeight(*item, entry.GetFirstStack(), auiAmount, uiamount, abFromContainer);
        if (eMode == kPowerArmor) {
            if (uiamount) {
                uiamount = 1;
            }
        }
        if (eMode == kTeammate && uiamount == 0 && auiAmount != 0) {
            NiPointer<TESObjectREFR> spcontainer;
            {
                NiPointer<TESObjectREFR> found;
                BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hContainerRef, found);
                spcontainer = static_cast<NiPointer<TESObjectREFR>&&>(found);
            }
            char message[0x104];
            FormatTextBuffer(message, 0x104, str_s_s_5, spcontainer->GetDisplayFullName(),
                sTeammateOverencumbered.uValue.str);
            SendHUDMessage::ShowHUDMessage(message, 0, true, true);
        } else {
            TRANSFER_RESULT result = TransferItem(entry, uiamount, abFromContainer);
            if (result == kTransferTooHeavy) {
                UIMessageQueue::GetSingleton()->AddMessage(InterfaceStrings::QContainerMenu(), kHide);
            } else if (result == kTransferStolen) {
                PlayerInv.QueueListUpdate();
                ContainerInv.QueueListUpdate();
                if (eMode == kSteal || eMode == kPickpocket || eMode == kStealingPowerArmor) {
                    ItemSteal::NotifyOfItemSteal(uiamount);
                }
            }
        }
    }
}
}   // namespace ns_ContainerMenu_DoItemTransfer

// @f4 0x141265c80  game/interface/menus/ContainerMenu.cpp:1375
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_ContainerMenu_GetCanEquipItem {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x141265c80 (function name, the parameters aItemIndex and aInContainer and the local spref)
// src: PDB 1.10.155 (class, struct, enumeration, enumerator, member, method, typedef and template argument names and the layouts
// of the stand-in types; untouched ranges are gaps named by their offset)

class Actor;
class TBO_InstanceData;
class TESRace;

// src: PDB 1.10.155 (class template, member, the constructor, the destructor, the conversion, the dereference, the assignment
// of a pointer and getPtr)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject) m_pObject->DecRefCount();
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pReleased = m_pObject;
            if (apObject) apObject->IncRefCount();
            m_pObject = apObject;
            if (pReleased) pReleased->DecRefCount();
        }
        return *this;
    }

    T* getPtr() const { return m_pObject; }

protected:
    T* m_pObject;
};

// src: PDB 1.10.155 (class, base, the constants, the destructor, IncRefCount, DecRefCount and QHandleEntryIndex)
class BSHandleRefObject : public NiRefObject
{
public:
    enum Constants
    {
        REFCOUNT_BITS = 10,
        REFCOUNT_MASK = 0x3ff,
        VALIDITY_BIT = 1,
        HANDLE_INDEX_MASK = 0x1fffff
    };

    virtual ~BSHandleRefObject();

    void IncRefCount();
    void DecRefCount();
    unsigned int QHandleEntryIndex() const;
};

// src: PDB 1.10.155 (the handle reference count's increment; no shared-map copy)
inline void BSHandleRefObject::IncRefCount()
{
    _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount));
}

// src: PDB 1.10.155 (the decrement, which deletes the object when no reference is left; no shared-map copy)
inline void BSHandleRefObject::DecRefCount()
{
    if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & REFCOUNT_MASK) == 0) DeleteThis();
}

// src: PDB 1.10.155 (the handle entry index kept above the count and the validity bit; no shared-map copy)
inline unsigned int BSHandleRefObject::QHandleEntryIndex() const
{
    return m_uiRefCount >> (REFCOUNT_BITS + VALIDITY_BIT);
}

template <class T, class Manager>
class BSPointerHandleManagerInterface;

// src: PDB 1.10.155 (class template, the constants, member, QAge, QIndex and IsBitwiseNull; the handle manager's interface reads
// the protected members, so the debug data's labels imply its friend line)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum HandleBitfieldConstants
    {
        H_ARRAY_BITS = IndexBits,
        H_AGE_BITS = AgeBits,
        H_AGE_OFFSET = IndexBits,
        H_ARRAY_MASK = (1 << IndexBits) - 1,
        H_AGE_MASK = ((1 << AgeBits) - 1) << IndexBits
    };

protected:
    template <class T, class Manager>
    friend class BSPointerHandleManagerInterface;

    unsigned int QAge() const { return iBits & H_AGE_MASK; }
    unsigned int QIndex() const { return iBits & H_ARRAY_MASK; }
    bool IsBitwiseNull() const { return !iBits; }

    unsigned int iBits;
};

// src: PDB 1.10.155 (class template, base)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

// src: PDB 1.10.155 (class template, the nested class Entry with its constants, members, IsValid with its parameter aiAge, QAge
// and IsInUse)
template <class Handle>
class BSPointerHandleManager
{
public:
    class Entry
    {
    public:
        enum EntryBitfieldConstants
        {
            FREE_LIST_MASK = 0x1fffff,
            AGE_INC = 0x200000,
            IN_USE_BIT = 0x4000000
        };

        bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
        unsigned int QAge() const { return iHandleEntryBits & Handle::H_AGE_MASK; }
        unsigned int IsInUse() const { return iHandleEntryBits & IN_USE_BIT; }

        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// src: PDB 1.10.155 (class, base)
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >
{
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries (src: PDB 1.10.155), the handle manager's table of
// entries: a class template's static the shared map does not name, so it is read through its address.
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// src: PC_PDB_2019 0x140023870, 0x14000ac90 (GetSmartPointer, the parameters aHandle and spSmartPointerOut); src: PDB 1.10.155
// (class template, the typedefs ObjectType, H and EntryType)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    typedef T ObjectType;
    typedef BSPointerHandle<T> H;
    typedef typename Manager::Entry EntryType;

    static bool GetSmartPointer(const H& aHandle, NiPointer<T>& spSmartPointerOut);
};

// src: PC_PDB_2019 0x140023870, 0x14000ac90 (the Actor and TESObjectREFR instances)
template <class T, class Manager>
inline bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const H& aHandle, NiPointer<T>& spSmartPointerOut)
{
    if (!aHandle.IsBitwiseNull())
    {
        const unsigned int uiIndex = aHandle.QIndex();
        const unsigned int uiAge = aHandle.QAge();

        EntryType& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];

        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.getPtr());

        // the entry must still be in use, of the handle's age, and the object must still name this entry
        if (!rEntry.IsValid(uiAge) ||
            spSmartPointerOut->QHandleEntryIndex() != uiIndex)
        {
            spSmartPointerOut = 0;
        }
    }
    else
    {
        spSmartPointerOut = 0;
    }

    return spSmartPointerOut != 0;
}

// src: PDB 1.10.155 (class template, base, the typedefs ObjectType and H, the constructor from a handle)
template <class HandleManagerInterface>
class BSPointerHandleSmartPointer : public NiPointer<typename HandleManagerInterface::ObjectType>
{
public:
    typedef typename HandleManagerInterface::ObjectType ObjectType;
    typedef typename HandleManagerInterface::H H;

    BSPointerHandleSmartPointer(const H& ahHandle) { HandleManagerInterface::GetSmartPointer(ahHandle, *this); }
};

// src: PDB 1.10.155 (struct, member, DecRef)
struct BSIntrusiveRefCounted
{
public:
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

private:
    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (struct template, Release with its parameter apPtr)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Release(T* apPtr)
    {
        if (apPtr && !apPtr->DecRef()) delete apPtr;
    }
};

// src: PDB 1.10.155 (class template, the typedefs PolicyType and ObjectType, member, the destructor)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    typedef RefCountPolicy<T> PolicyType;
    typedef T ObjectType;

    ~BSTSmartPointer() { PolicyType::Release(pPtr); }

private:
    T* pPtr;
};

// src: PDB 1.10.155 (class, base, the destructor)
class TBO_InstanceData : public BSIntrusiveRefCounted
{
public:
    virtual ~TBO_InstanceData();
};

// src: PDB 1.10.155 (class, base, the destructor, GetFormType, IsActor, the members): a private stand-in, because the
// shared header's TESForm declares no GetFormType or IsActor; the form type 0x41 is the PDB's ACHR_ID. Actor is only
// declared here, so the pointer is converted as it is.
class TESForm : public BaseFormComponent
{
public:
    virtual ~TESForm();

    ENUM_FORM_ID GetFormType() const { return static_cast<ENUM_FORM_ID>(cFormType); }
    Actor* IsActor() { return (cFormType == 0x41) ? reinterpret_cast<Actor*>(this) : 0; }

private:
    TESFileContainer SourceFiles;      // 08
    unsigned int iFormFlags;           // 10
    unsigned int iFormID;              // 14
    unsigned short sInGameFormFlags;   // 18
    unsigned char cFormType;           // 1a
};

class TESObjectREFR;

// TESObjectREFR::pPlayerRefr (src: PDB 1.10.155), the player's reference: a static member the shared map does not name, so
// it is read through its address.
extern TESObjectREFR* TESObjectREFR_pPlayerRefr;

// src: PDB 1.10.155 (class, the first two bases, QIsPlayer, the destructor)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    bool QIsPlayer() const { return this == TESObjectREFR_pPlayerRefr; }

protected:
    virtual ~TESObjectREFR();

    unsigned char unknown030[0xe0];
};

// src: PDB 1.10.155 (class, base, the destructor)
class TESObject : public TESForm
{
public:
    virtual ~TESObject();
};

// src: PDB 1.10.155 (class, base, the destructor; its members are one gap)
class TESBoundObject : public TESObject
{
public:
    virtual ~TESBoundObject();

protected:
    unsigned char unknown020[0x48];
};

// src: PDB 1.10.155 (class, base, the destructor)
class TESBoundAnimObject : public TESBoundObject
{
public:
    virtual ~TESBoundAnimObject();
};

// src: PDB 1.10.155 (class, the first base; the other bases are one gap)
class TESActorBase : public TESBoundAnimObject
{
protected:
    unsigned char unknown068[0x148];
};

// src: PDB 1.10.155 (class, base, member, GetFormRace)
class TESRaceForm : public BaseFormComponent
{
public:
    TESRace* GetFormRace() const { return pFormRace; }

private:
    TESRace* pFormRace;   // 08
};

// src: PDB 1.10.155 (class, the first two bases, the destructor, GetRace)
class TESNPC : public TESActorBase, public TESRaceForm
{
public:
    virtual ~TESNPC();

    TESRace* GetRace() const { return GetFormRace(); }
};

// src: PC_PDB_2019 0x140332db0 (UseArmor); src: PDB 1.10.155 (class, the first base, the destructor)
class TESObjectARMO : public TESBoundObject
{
public:
    virtual ~TESObjectARMO();

    bool UseArmor(TESRace*);
};

// src: PDB 1.10.155 (class, the first base, the destructor)
class TESObjectWEAP : public TESBoundObject
{
public:
    virtual ~TESObjectWEAP();
};

// src: PC_PDB_2019 0x1402f7b50 (the constructor); src: PDB 1.10.155 (class, members)
class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);

protected:
    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount> spInstanceData;
};

// src: PDB 1.10.155 (class template, base, the constructor with its parameters apObject and apInstanceData)
template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
public:
    BGSObjectInstanceT(T* apObject, TBO_InstanceData* apInstanceData) : BGSObjectInstance(apObject, apInstanceData) {}
};

// src: PC_PDB_2019 0x140da4320, 0x140d8eb70 (GetNPC, CanUseWeapon); src: PDB 1.10.155 (class, the first base, the destructor)
class Actor : public TESObjectREFR
{
public:
    virtual ~Actor();

    TESNPC* GetNPC() const;
    bool CanUseWeapon(const BGSObjectInstanceT<TESObjectWEAP>&, bool) const;
};

// src: PDB 1.10.155 (class, the first base, the destructor)
class PlayerCharacter : public Actor
{
public:
    virtual ~PlayerCharacter();
};

// src: PDB 1.10.155 (class, members, QBuffer)
class BSTSmallArrayHeapAllocatorCore
{
public:
    const void* QBuffer() const { return uiUsingInternalBuffer ? Buffer.InternalA : Buffer.pExternal; }

private:
    unsigned int uiAllocSize : 31;             // 00
    unsigned int uiUsingInternalBuffer : 1;
    union
    {
        unsigned char InternalA[8];
        void* pExternal;
    } Buffer;                                  // 08
};

// src: PDB 1.10.155 (class template, member, QBuffer): a private stand-in, because the shared header's allocator declares no
// QBuffer. The extension's size is written from the template's argument; for the one instance here (8) it is the PDB's 16.
template <int Bytes>
class BSTSmallArrayHeapAllocator
{
public:
    const void* QBuffer() const { return ExtendedBuffer.Core.QBuffer(); }

private:
    union
    {
        BSTSmallArrayHeapAllocatorCore Core;
        unsigned char BufferSpaceExtension[Bytes + 8];
    } ExtendedBuffer;
};

// src: PDB 1.10.155 (class template over the shared allocator and base: operator[] and the const operator[])
template <class Elem, class Store>
class BSTArray : protected Store, public BSTArrayBase
{
public:
    Elem& operator[](unsigned int auiIndex) { return static_cast<Elem*>(this->QBuffer())[auiIndex]; }
    const Elem& operator[](unsigned int auiIndex) const { return static_cast<const Elem*>(this->QBuffer())[auiIndex]; }
};

// src: PDB 1.10.155 (class template, base)
template <class Elem, int Count>
class BSTSmallArray : public BSTArray<Elem, BSTSmallArrayHeapAllocator<sizeof(Elem) * Count> >
{
};

namespace InventoryInterface
{
    // src: PDB 1.10.155 (namespace, class, member, the conversion to its identifier)
    class Handle
    {
    public:
        operator const unsigned int&() const { return uiID; }

    private:
        unsigned int uiID;   // 00
    };
}

// src: PDB 1.10.155 (class, members, QStackID with its parameter auiIndex, QInvHandle)
class InventoryUserUIInterfaceEntry
{
public:
    unsigned int QStackID(unsigned int auiIndex) const { return usStackIndexA[auiIndex]; }
    const InventoryInterface::Handle& QInvHandle() const { return hInvHandle; }

protected:
    InventoryInterface::Handle hInvHandle;             // 00
    BSTSmallArray<unsigned short, 4> usStackIndexA;    // 08
};

// InventoryUserUIInterface::INVALID_ENTRY (src: PDB 1.10.155), the entry handed out for an index outside the list: a static
// member the shared map does not name, so it is read through its address.
extern InventoryUserUIInterfaceEntry InventoryUserUIInterface_INVALID_ENTRY;

// src: PDB 1.10.155 (class, GetEntry with its parameter aEntryIndex, members; the base is one gap)
class InventoryUserUIInterface
{
public:
    InventoryUserUIInterfaceEntry& GetEntry(int aEntryIndex)
    {
        return (!bEntriesInvalid && aEntryIndex >= 0 && static_cast<unsigned int>(aEntryIndex) < StackedEntriesA.size) ? StackedEntriesA[aEntryIndex] : InventoryUserUIInterface_INVALID_ENTRY;
    }

protected:
    unsigned char unknown000[0x60];
    BSTArray<InventoryUserUIInterfaceEntry, BSTArrayHeapAllocator> StackedEntriesA;   // 60
    bool bEntriesInvalid;                                                             // 78
    unsigned char unknown079[0x7];
};

// src: PDB 1.10.155 (class, member, QObject)
class BGSInventoryItem
{
public:
    TESBoundObject* QObject() const { return pObject; }

private:
    TESBoundObject* pObject;   // 00
};

// src: PC_PDB_2019 0x1401a3650 (RequestInventoryItem); src: PDB 1.10.155 (class)
class BGSInventoryInterface
{
public:
    const BGSInventoryItem* RequestInventoryItem(const unsigned int&) const;
};

// src: PC_PDB_2019 0x140e1cd00 (CanEquip); src: PDB 1.10.155 (class, the enumeration CanEquipResult and its enumerators)
class ActorEquipManager
{
public:
    enum CanEquipResult
    {
        SUCCESS = 0,
        INVALID_ITEM = 1,
        NO_MOD_EQUIP = 2,
        PA_WHILE_NOT_IN_PA = 3,
        NON_PA_WHILE_IN_PA = 4,
        EQUIP_STATE_LOCKED = 5,
        ITEM_BROKEN = 6,
        NO_EQUIP_KEYWORD = 7
    };

    CanEquipResult CanEquip(Actor&, const InventoryInterface::Handle&, unsigned int);
};

// src: PDB 1.10.155 (class, the destructor, GetCanEquipItem, QContainerRef, members; its first members are one gap)
class ContainerMenuBase
{
public:
    virtual ~ContainerMenuBase();

protected:
    virtual bool GetCanEquipItem(int aItemIndex, bool aInContainer);

    const BSPointerHandle<TESObjectREFR>& QContainerRef() const { return hContainerRef; }

    unsigned char unknown008[0x198];
    InventoryUserUIInterface PlayerInv;      // 1a0
    InventoryUserUIInterface ContainerInv;   // 220
    unsigned char unknown2a0[0x188];

private:
    BSPointerHandle<TESObjectREFR> hContainerRef;   // 428
    unsigned char unknown42c[0x4];
};

// src: PC_PDB_2019 0x141265c80 (GetCanEquipItem); src: PDB 1.10.155 (class, base, the destructor)
class ContainerMenu : public ContainerMenuBase
{
public:
    virtual ~ContainerMenu();

protected:
    virtual bool GetCanEquipItem(int aItemIndex, bool aInContainer);
};

// a .data global with no name in the shared map: the player (pPlayer, src: PDB 1.10.155)
extern NiPointer<PlayerCharacter> pPlayer_2;

// The two singletons' instance pointers, each read at its use through its placeholder because the checker binds only
// placeholders: the zero-initialised function-local static pinstanceS of the singleton base's QInstancePtr, one per
// instance (src: PDB 1.10.155), which the game reads where the code calls QInstance().
extern BGSInventoryInterface* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;   // BGSInventoryInterface's pinstanceS (src: PDB 1.10.155)
extern ActorEquipManager* BSTSingletonSDMBase_pinstanceS_ActorEquipManager;       // ActorEquipManager's pinstanceS (src: PDB 1.10.155)

// src: PC_PDB_2019 0x141265c80
bool ContainerMenu::GetCanEquipItem(int aItemIndex, bool aInContainer)
{
    bool bEquippable = false;
    if (aItemIndex > -1)
    {
        // the player equips, or in the container's list the container itself when it is an actor
        Actor* pEquipper = pPlayer_2;
        if (aInContainer)
        {
            BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spref(QContainerRef());
            pEquipper = spref ? spref->IsActor() : 0;
        }

        if (pEquipper)
        {
            InventoryUserUIInterfaceEntry& rEntry = aInContainer ? ContainerInv.GetEntry(aItemIndex) : PlayerInv.GetEntry(aItemIndex);
            const BGSInventoryItem* pInvItem = BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface->RequestInventoryItem(rEntry.QInvHandle());
            TESBoundObject* pBaseObject = pInvItem ? pInvItem->QObject() : 0;
            if (pBaseObject)
            {
                switch (pBaseObject->GetFormType())
                {
                case 0x2b:   // the PDB's WEAP_ID
                    bEquippable = pEquipper->CanUseWeapon(BGSObjectInstanceT<TESObjectWEAP>(static_cast<TESObjectWEAP*>(pBaseObject), 0), true);
                    break;

                case 0x1d:   // the PDB's ARMO_ID
                    {
                        TESNPC* pNPC = pEquipper->GetNPC();
                        bEquippable = pNPC && pNPC->GetRace() && static_cast<TESObjectARMO*>(pBaseObject)->UseArmor(pNPC->GetRace());
                    }
                    break;
                }

                if (bEquippable)
                {
                    const ActorEquipManager::CanEquipResult eResult = BSTSingletonSDMBase_pinstanceS_ActorEquipManager->CanEquip(*pEquipper, rEntry.QInvHandle(), rEntry.QStackID(0));

                    // an item whose equip state is locked still counts as equippable for anyone but the player
                    bEquippable = eResult == ActorEquipManager::SUCCESS ||
                                  (!pEquipper->QIsPlayer() && eResult == ActorEquipManager::EQUIP_STATE_LOCKED);
                }
            }
        }
    }
    return bEquippable;
}
}   // namespace ns_ContainerMenu_GetCanEquipItem
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x141265f40  game/interface/menus/ContainerMenu.cpp:1444
namespace ns_ContainerMenu_ToggleItemEquipped {
struct TESBoundObject;
struct PlayerCharacter;
struct UIMessageQueue;
class BGSInventoryInterface;

// A packed handle into the game's pointer handle manager.  src: CommonLibF4
struct BSPointerHandle
{
    unsigned int iBits; // 0x00
};

// The reference count a handle-referenced form carries, and the call that frees it.  src: PDB 1.10.155
struct NiRefObject
{
    virtual ~NiRefObject();    // 0x00 the vtable
    virtual void DeleteThis(); // 0x08 the second virtual, called once the count reaches zero
    long uiRefCount;           // 0x08

    void DecRef()
    {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

struct BSHandleRefObject : NiRefObject // src: PDB 1.10.155
{
};

// Holds one reference count of a form; the count is dropped when the pointer dies.  src: CommonLibF4
template <class T>
struct NiPointer
{
    T* m_pObject; // 0x00

    NiPointer() : m_pObject(nullptr) {}

    ~NiPointer()
    {
        if (m_pObject != nullptr)
            m_pObject->handleRefObject.DecRef();
    }
};

struct TESForm // src: PDB 1.10.155
{
    char pad_0000[0x1a];
    unsigned char cFormType; // 0x1a
};

struct TESBoundObject : TESForm // src: PDB 1.10.155
{
};

struct TESObjectREFR : TESForm // src: PDB 1.10.155
{
    char pad_001b[5];
    BSHandleRefObject handleRefObject; // 0x20
};

struct PlayerCharacter : TESObjectREFR // src: PDB 1.10.155
{
    char pad_0030[0x2d0];
    AIProcess* pCurrentProcess; // 0x300
    char pad_0308[0x138];
    unsigned int uiMoreFlags;   // 0x440
};

struct BGSInventoryItem // src: PDB 1.10.155
{
    TESBoundObject* pObject; // 0x00
};

// The id an inventory item is looked up by.  src: PDB 1.10.155
struct Handle
{
    unsigned int uiID; // 0x00
};

// The stack indices of one entry: four inline shorts, a heap block past that.  src: CommonLibF4
struct StackIndexAllocator
{
    uint32_t capacity : 31;          // 0x00
    uint32_t usesInternalBuffer : 1; // 0x00:31
    union
    {
        void* pExternal;             // 0x08
        unsigned short usInline[4];  // 0x08
    } Buffer;
};

struct StackIndexArray : StackIndexAllocator, BSTArrayBase // src: PDB 1.10.155
{
};

// One row of an inventory list.  src: PDB 1.10.155
struct InventoryUserUIInterfaceEntry
{
    Handle hInvHandle; // 0x00
    StackIndexArray usStackIndexA;       // 0x08
};

// One side of the container menu: the listed entries and whether they are stale.  src: PDB 1.10.155
struct InventoryUserUIInterface
{
    struct EntryArray : BSTArrayHeapAllocator, BSTArrayBase // the heap block, its capacity and the count
    {
    };

    EntryArray StackedEntriesA; // 0x00
    bool bEntriesInvalid;       // 0x18
    char pad_0019[0x67];
};


struct InventoryUpdateData : IUIMessageData // src: PDB 1.10.155
{
    InventoryUpdateData();
    BSPointerHandle hInventoryRef;      // 0x18
    const TESBoundObject* pUpdateObj;   // 0x20
};

class ContainerMenu // src: PC_PDB_2019 0x141265f40
{
protected:
    virtual void ToggleItemEquipped(int aItemIndex, bool aInContainer); // vtable slot 25

public:
    char pad_0008[0x1f8];
    InventoryUserUIInterface PlayerInv;    // 0x200
    InventoryUserUIInterface ContainerInv; // 0x280
    char pad_0300[0x110];
    int eMode;                             // 0x410
    char pad_0414[0x14];
    BSPointerHandle hContainerRef;         // 0x428
};

extern PlayerCharacter* pPlayer_2;
extern BGSInventoryInterface* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;
extern TESObjectREFR* TESObjectREFR_pPlayerRefr;
extern void* BSTSingletonSDMBase_pinstanceS_ActorEquipManager;
extern UIMessageQueue* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
extern InventoryUserUIInterfaceEntry InventoryUserUIInterface_INVALID_ENTRY;
extern unsigned int hPlayer_2;

bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const BSPointerHandle& arHandle, NiPointer<TESObjectREFR>& arOut);
const BGSInventoryItem* BGSInventoryInterface_RequestInventoryItem(const BGSInventoryInterface* apInterface, const unsigned int& aruiHandleID);
bool ActorEquipManager_ToggleEquipItem(void* apManager,
                   PlayerCharacter* apActor,
                   const Handle& arHandle,
                   unsigned int auiStackIndex,
                   const TESBoundObject* apEquipSlot,
                   bool abPlaySound,
                   bool abIsPlayer);
void Actor_DispelPermanentMagic(PlayerCharacter* apActor, bool abFirst, bool abSecond, bool abThird, bool abFourth, bool abFifth);
void AIProcess_Update3dModel(AIProcess* apProcess, PlayerCharacter* apActor, bool abUpdate);
const BSFixedString& InterfaceStrings_QContainerMenu();
void UIMessageQueue_AddMessage_InventoryUpdateData(UIMessageQueue* apQueue,
                   const BSFixedString& arMenuName,
                   int aeMessageType,
                   std::unique_ptr<InventoryUpdateData>& arData);

void ContainerMenu::ToggleItemEquipped(int aItemIndex, bool aInContainer)
{
    if (aItemIndex > -1)
    {
        PlayerCharacter* pPlayer = pPlayer_2;
        if (aInContainer)
        {
            NiPointer<TESObjectREFR> spref;
            BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(this->hContainerRef, spref);
            if (spref.m_pObject == nullptr)
                return;
            pPlayer = nullptr;
            if (spref.m_pObject->cFormType == 65)
                pPlayer = (PlayerCharacter*)spref.m_pObject;
        }
        if (pPlayer != nullptr)
        {
            InventoryUserUIInterfaceEntry* pEntry;
            if (aInContainer)
            {
                if (!this->ContainerInv.bEntriesInvalid
                    && aItemIndex >= 0
                    && (unsigned int)aItemIndex < this->ContainerInv.StackedEntriesA.size)
                    pEntry = &((InventoryUserUIInterfaceEntry*)this->ContainerInv.StackedEntriesA.data)[(unsigned int)aItemIndex];
                else
                    pEntry = &InventoryUserUIInterface_INVALID_ENTRY;
            }
            else
            {
                if (!this->PlayerInv.bEntriesInvalid
                    && aItemIndex >= 0
                    && (unsigned int)aItemIndex < this->PlayerInv.StackedEntriesA.size)
                    pEntry = &((InventoryUserUIInterfaceEntry*)this->PlayerInv.StackedEntriesA.data)[(unsigned int)aItemIndex];
                else
                    pEntry = &InventoryUserUIInterface_INVALID_ENTRY;
            }

            const BGSInventoryItem* pItem = BGSInventoryInterface_RequestInventoryItem(BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface, pEntry->hInvHandle.uiID);
            if (pItem != nullptr)
            {
                TESBoundObject* pObject = pItem->pObject;
                if (pObject != nullptr && pObject->cFormType != 44)
                {
                    if (this->eMode == TEAMMATE)
                        pPlayer->uiMoreFlags |= 0x1000;

                    unsigned char* pBuffer;
                    if (pEntry->usStackIndexA.usesInternalBuffer)
                        pBuffer = (unsigned char*)&pEntry->usStackIndexA.Buffer;
                    else
                        pBuffer = (unsigned char*)pEntry->usStackIndexA.Buffer.pExternal;

                    ActorEquipManager_ToggleEquipItem(BSTSingletonSDMBase_pinstanceS_ActorEquipManager,
                                  pPlayer,
                                  pEntry->hInvHandle,
                                  *(unsigned short*)pBuffer,
                                  nullptr,
                                  true,
                                  pPlayer != TESObjectREFR_pPlayerRefr);
                    Actor_DispelPermanentMagic(pPlayer, false, false, false, true, false);
                    AIProcess_Update3dModel(pPlayer->pCurrentProcess, pPlayer, true);

                    std::unique_ptr<InventoryUpdateData> pinvData(new InventoryUpdateData);
                    if (aInContainer)
                        pinvData->hInventoryRef.iBits = this->hContainerRef.iBits;
                    else
                        pinvData->hInventoryRef.iBits = hPlayer_2;

                    UIMessageQueue* pQueue = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
                    UIMessageQueue_AddMessage_InventoryUpdateData(pQueue, InterfaceStrings_QContainerMenu(), UIMT_INVENTORY_UPDATE, pinvData);
                }
            }
        }
    }
}
}   // namespace ns_ContainerMenu_ToggleItemEquipped

// @f4 0x141267580  game/interface/menus/ContainerMenu.cpp:994
namespace ns_ContainerMenu_lambda_f62d03b7_operator_call {
struct Value;
struct Handle;
struct BGSKeywordForm;

extern uint32_t hPlayer_2;
extern void* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;
extern void* pPlayer_2;
extern void* BobbleheadKeyword_DO_pForm;

void** InterfaceStrings_QContainerMenu();
void InventoryInterface_Handle_ctor_TESBoundObject(Handle* handle, uint32_t* refHandle, void* form);
bool BGSInventoryInterface_IsValidHandle(Handle* handle);
uint32_t BGSInventoryInterface_FindFeaturedItemStack(void* mgr, Handle* handle);
bool Scaleform_GFx_Value_ObjectInterface_SetMember(void* objInterface, void* data, const char* name, const Value* val, bool isDisplayObject);
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void* objInterface, Value* val, void* data);
void BSGFxShaderFXTarget_SetBackgroundEnabled(void* target, bool visible);
void Inventory3DManager_DisableRendering(void* component, void** menuName);
void* TESObjectREFR_GetHandle(void* mgr, uint32_t* refHandle);
void ExamineMenu_ShowInspectMenu(void* mgr, Handle* handle, uint32_t index, bool arg4, bool arg5, bool arg6);
void BGSInventoryInterface_SetPlayerHasTakenStack(void* mgr, Handle* handle, uint32_t index);
BGSKeywordForm* BGSKeywordForm_GetFormAsKeywordForm(void* form);
void BobbleheadCollected_NotifyOfBobbleheadCollected();
void InventoryInterface_Handle_dtor(Handle* handle);

struct Value {
    enum ValueTypeControl {
        VTC_ConvertBit = 0x80,
        VTC_ManagedBit = 0x40,
        VTC_TypeMask = VTC_ConvertBit | 0x0F
    };

    void* pObjectInterface;
    uint32_t type;
    union {
        bool bValue;
        void* pData;
    } value;

    Value(bool b) : pObjectInterface(0), type(2) {
        value.bValue = b;
    }

    ~Value() {
        if (IsManagedValue()) {
            Scaleform_GFx_Value_ObjectInterface_ObjectRelease(pObjectInterface, this, value.pData);
        }
    }

    bool IsManagedValue() const {
        return (type & VTC_ManagedBit) != 0;
    }

    bool IsDisplayObject() const {
        return (type & VTC_TypeMask) == 0x0A;
    }

    bool SetMember(const char* name, const Value& val) {
        return Scaleform_GFx_Value_ObjectInterface_SetMember(pObjectInterface, value.pData, name, &val, IsDisplayObject());
    }
};

struct Handle {
    uint32_t uiID;

    Handle() {}

    ~Handle() {
        InventoryInterface_Handle_dtor(this);
    }
};

struct KeywordFormInterface {
    virtual ~KeywordFormInterface();
    virtual bool HasKeyword(void* keyword, uint32_t unused);
};

struct BGSKeywordForm {
    void* primaryBase;
    KeywordFormInterface keywordForm;
};

struct FeaturedItemMenu {
    uint8_t pad00[0x20];
    Value menuObj;
    uint8_t pad38[0x18];
    void* menuName;
    uint8_t pad58[0x110];
    void* subTargetA;
    void* subTargetB;
    uint8_t pad178[0x128];
    uint8_t extraComponent[8];

    bool IsCurrentMenu() const {
        return menuName == *InterfaceStrings_QContainerMenu();
    }
};

struct InspectFeaturedItemContext {
    bool* flagA;
    bool* flagB;
    FeaturedItemMenu* menu;
    void** itemForm;
};

// src: STRING "inspectingFeaturedItem"
void InspectFeaturedItem(InspectFeaturedItemContext* ctx) {
    if (!*ctx->flagA || !*ctx->flagB) {
        return;
    }

    if (!ctx->menu->IsCurrentMenu()) {
        return;
    }

    Handle invHandle;
    uint32_t refHandle = hPlayer_2;
    InventoryInterface_Handle_ctor_TESBoundObject(&invHandle, &refHandle, *ctx->itemForm);

    if (BGSInventoryInterface_IsValidHandle(&invHandle)) {
        uint32_t index = BGSInventoryInterface_FindFeaturedItemStack(BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface, &invHandle);
        if (index < 0xFFFFFFFFu) {
            ctx->menu->menuObj.SetMember("visible", false);
            BSGFxShaderFXTarget_SetBackgroundEnabled(ctx->menu->subTargetA, false);
            BSGFxShaderFXTarget_SetBackgroundEnabled(ctx->menu->subTargetB, false);
            Inventory3DManager_DisableRendering(ctx->menu->extraComponent, &ctx->menu->menuName);
            ctx->menu->menuObj.SetMember("inspectingFeaturedItem", true);

            void* target = TESObjectREFR_GetHandle(pPlayer_2, &refHandle);
            ExamineMenu_ShowInspectMenu(target, &invHandle, index, true, true, true);
            BGSInventoryInterface_SetPlayerHasTakenStack(BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface, &invHandle, index);

            BGSKeywordForm* form = BGSKeywordForm_GetFormAsKeywordForm(*ctx->itemForm);
            if (form && form->keywordForm.HasKeyword(BobbleheadKeyword_DO_pForm, 0)) {
                BobbleheadCollected_NotifyOfBobbleheadCollected();
            }
        }
    }
}
}   // namespace ns_ContainerMenu_lambda_f62d03b7_operator_call

// @f4 0x141268300  bscore/BSTArray.h:688
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSTArray_ForEach_nsContainerMenu {
#define BSTARRAY_SPECIAL_MEMBERS

namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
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

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    // Appends a copy of the item; returns its index (-1 when the array could not grow).
    unsigned int Add(const T& arItem)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kAllocator(this);
        const unsigned int uiIndex = AddUninitialized(kAllocator, capacity, sizeof(T));
        if (uiIndex != 0xffffffff)
            new (data + uiIndex) T(arItem);
        return uiIndex;
    }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor) const;
};

inline void* operator new(size_t, void* apPlace) { return apPlace; }
inline void operator delete(void*, void*) {}

class TESBoundObject;

namespace PowerArmor
{
    bool IsPowerArmorBattery(const TESBoundObject* apObject);
}

// src: PC_PDB_2019 (BGSInventoryItem, 16 bytes; a stack's next stack at 0x10, its count at 0x20)
class BGSInventoryItem
{
public:
    struct Stack
    {
        void* pVTable;
        unsigned int iRefCount;
        unsigned int uiPad0C;
        Stack* pNextStack;
        void* spExtra;
        unsigned int iCount;
    };

    // Visits the stacks until the functor stops.
    template <class F>
    BSContainer::ForEachResult ForEachStack(F& arFunctor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (Stack* pStack = pStackData; eResult == BSContainer::Continue && pStack; pStack = pStack->pNextStack)
            eResult = arFunctor(*pStack);
        return eResult;
    }

    TESBoundObject* pObject;
    Stack* pStackData;
};

namespace nsContainerMenu
{
    // Collects the power armor batteries of an inventory, stack by stack.  src: PC_PDB_2019 (nsContainerMenu::BatteryCollector, 40 bytes)
    struct BatteryCollector
    {
        struct Data
        {
            unsigned int uiCount;
            TESBoundObject* pObject;
            unsigned int uiStackID;
        };

        __forceinline BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem)
        {
            pCurrItem = &arItem;
            uiStackID = 0;
            BSContainer::ForEachResult eResult = BSContainer::Continue;
            for (const BGSInventoryItem::Stack* pStack = arItem.pStackData; eResult == BSContainer::Continue && pStack; pStack = pStack->pNextStack)
                eResult = (*this)(*pStack);
            return BSContainer::Continue;
        }

        __forceinline BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack& arStack)
        {
            const TESBoundObject* const apObject = pCurrItem->pObject;
            if (PowerArmor::IsPowerArmorBattery(apObject))
            {
                TESBoundObject* const pObj = pCurrItem->pObject;
                const unsigned int uiCount = arStack.iCount;
                const unsigned int uiStack = uiStackID;
                const unsigned int uiIndex = ItemDataA.AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&ItemDataA), ItemDataA.capacity, sizeof(Data));
                if (uiIndex != 0xffffffff)
                {
                    Data* const kEntry = static_cast<Data*>(ItemDataA.data) + uiIndex;
                    if (kEntry)
                    {
                        kEntry->uiCount = uiCount;
                        kEntry->pObject = pObj;
                        kEntry->uiStackID = uiStack;
                    }
                }
            }
            ++uiStackID;
            return BSContainer::Continue;
        }

        BSTArray<Data> ItemDataA;
        const BGSInventoryItem* pCurrItem;
        unsigned int uiStackID;
    };
}

// src: PC_PDB_2019 0x141268300  (BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach<nsContainerMenu::BatteryCollector>)
BSContainer::ForEachResult BSTArray_ForEach_nsContainerMenu(const BSTArray<BGSInventoryItem>& arArray, nsContainerMenu::BatteryCollector& functor)
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    for (BSTArray<BGSInventoryItem>::const_iterator it = arArray.begin(), itEnd = arArray.end(); it != itEnd; ++it)
    {
        eResult = functor(*it);
        if (eResult != BSContainer::Continue)
            break;
    }
    return eResult;
}
}   // namespace ns_BSTArray_ForEach_nsContainerMenu
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x141268480  shared/formcomponents/TESContainer.h:183
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_TESContainer_ForEachContainerObject_lambda_32e381ea {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// The lambda is the one TESObjectREFR::ForEachInventoryItem builds for its functor (here nsContainerMenu::BatteryCollector) and passes to this ForEachContainerObject instance.
// The shared header's own switch: it declares the allocator functor's virtual destructor and const members, which
// the game's code uses (the functor's vtable reset after each addition).
#define BSTARRAY_SPECIAL_MEMBERS

// src: PDB 1.10.155 (function name; class, base, member, method, parameter and enumerator names, the closure's
// members, layouts)

// The heap allocator's buffer accessor and allocated size, which BSTArray.h declares, with the bodies of the game's own
// copies (0x140011fe0, 0x1400248d0); the game's code inlines them.// src: PDB 1.10.155 (the overload and its parameters), with the body of the game's own copy 0x140014400
inline unsigned int BSMAX(unsigned int iA, unsigned int iB)
{
    return iA > iB ? iA : iB;
}

// src: PDB 1.10.155 (enumerators)
namespace BSContainer
{
enum ForEachResult
{
    Stop = 0,
    Continue = 1,
    SkipChildren = 2
};
}

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: QAllocSize, Add, AddUninitialized and
// ConstructItems with their parameters); the inline members with their bodies as the template defines them
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    unsigned int QAllocSize() const { return BlockAllocator::QAllocSize(); }

    template <class P0, class P1, class P2>
    unsigned int Add(P0 aP0, P1 aP1, P2 aP2)
    {
        unsigned int index = AddUninitialized();
        if (index != 0xFFFFFFFF)
            ConstructItems<P0, P1, P2>(index, 1, aP0, aP1, aP2);
        return index;
    }

private:
    unsigned int AddUninitialized()
    {
        return BSTArrayBase::AddUninitialized(BSTArrayAllocatorFunctor<BlockAllocator>(this), QAllocSize(), sizeof(T));
    }

    template <class P0, class P1, class P2>
    void ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, P0 aP0, P1 aP1, P2 aP2)
    {
        T* item = static_cast<T*>(this->QBuffer()) + aiStartIndex;
        for (unsigned int i = 0; i < aiCount; ++i)
        {
            new (item) T(aP0, aP1, aP2);
            ++item;
        }
    }
};

class TESBoundObject;

template <class T>
class BSTSmartPointerIntrusiveRefCount;

// src: PDB 1.10.155 (member and GetPtr)
template <class T, template <class> class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* GetPtr() const { return pPtr; }

private:
    T* pPtr;
};

// src: PDB 1.10.155 (members); a private stand-in until include/ has it
class ContainerObject
{
public:
    int i_count;
    TESBoundObject* pObj;
    ContainerItemExtra* pItemExtra;
};

// src: PDB 1.10.155 (the virtual destructor, members, ForEachContainerObject and its parameter); a private stand-in
// until include/ has it
class TESContainer
{
public:
    virtual ~TESContainer();

    template <class ObjectFunctor>
    BSContainer::ForEachResult ForEachContainerObject(const ObjectFunctor& arFunc);

    ContainerObject** pContainerObjectsA;
    unsigned int uiNumContainerObjects;
};

// src: PDB 1.10.155 (members, the nested stack with its virtual destructor, members, QNext, QCount and SetCount,
// QObject, SetBaseObject,
// ForEachStack and its parameter); a private stand-in until include/ has it
class BGSInventoryItem
{
public:
    class Stack
    {
    public:
        virtual ~Stack();

        const Stack* QNext() const { return spNextStack.GetPtr(); }
        unsigned int QCount() const { return uiCount; }
        void SetCount(unsigned int auiCount) { uiCount = auiCount; }

    private:
        uint8_t unknown008[0x8];
        BSTSmartPointer<Stack> spNextStack;
        uint8_t unknown018[0x8];
        unsigned int uiCount;
        unsigned short usFlags;
    };

    // Each stack of the item is passed to the functor while it answers Continue, and its last answer is returned.
    template <class StackFunctor>
    BSContainer::ForEachResult ForEachStack(StackFunctor& arFunctor) const
    {
        BSContainer::ForEachResult result = BSContainer::Continue;
        for (const Stack* stack = spStackData.GetPtr(); result == BSContainer::Continue && stack; stack = stack->QNext())
            result = arFunctor(*stack);
        return result;
    }

    TESBoundObject* QObject() const { return pObject; }

    // The item's object and, on its first stack, its count, as the game's own copy does (0x14012cb70).
    void SetBaseObject(TESBoundObject* apObject, unsigned int auiCount)
    {
        pObject = apObject;
        if (Stack* stack = spStackData.GetPtr())
            stack->SetCount(auiCount);
    }

    TESBoundObject* pObject;
    BSTSmartPointer<Stack> spStackData;
};

namespace PowerArmor
{
bool IsPowerArmorBattery(const TESBoundObject* apItemData);
}

namespace nsContainerMenu
{
// src: PDB 1.10.155 (members, the data's constructor, the two call operators and their parameters); a private
// stand-in until include/ has it
struct BatteryCollector
{
    struct Data
    {
        Data(unsigned int auiCount, TESBoundObject* apObj, unsigned int auiStackID)
            : uiCount(auiCount), pObj(apObj), uiStackID(auiStackID)
        {
        }

        unsigned int uiCount;
        TESBoundObject* pObj;
        unsigned int uiStackID;
    };

    BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack& arStack);
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem);

    BSTArray<Data, BSTArrayHeapAllocator> ItemDataA;
    const BGSInventoryItem* pCurrItem;
    unsigned int uiStackID;
};
}

// The collector's call operators, defined out of the class as the original unit defines them, beside this function;
// their bodies are the game's own copies (0x141269200, 0x141269190). The compiler inlines them here, as in the game.
// Each stack of the current item that holds a power armor battery is gathered with its count and its stack ID.
BSContainer::ForEachResult nsContainerMenu::BatteryCollector::operator()(const BGSInventoryItem::Stack& arStack)
{
    if (PowerArmor::IsPowerArmorBattery(pCurrItem->QObject()))
        ItemDataA.Add(arStack.QCount(), pCurrItem->QObject(), uiStackID);
    ++uiStackID;
    return BSContainer::Continue;
}

BSContainer::ForEachResult nsContainerMenu::BatteryCollector::operator()(const BGSInventoryItem& arItem)
{
    pCurrItem = &arItem;
    uiStackID = 0;
    arItem.ForEachStack(*this);
    return BSContainer::Continue;
}

// src: PDB 1.10.155 (the closure's members in its order and kind, its constructor, its call operator with its
// parameter; the closure's name is ours): ForEachInventoryItem's lambda, which loads each container object into the
// scratch item (its object and, on its first stack, its count, at least one) and passes the item to the functor
struct ContainerObjectVisitor
{
    ContainerObjectVisitor(BGSInventoryItem& ritem, nsContainerMenu::BatteryCollector& arFunctor)
        : ritem(ritem), arFunctor(arFunctor)
    {
    }

    BSContainer::ForEachResult operator()(ContainerObject* apContObj) const
    {
        if (apContObj)
        {
            ritem.SetBaseObject(apContObj->pObj, BSMAX(1u, static_cast<unsigned int>(apContObj->i_count)));
            return arFunctor(ritem);
        }
        return BSContainer::Continue;
    }

    BGSInventoryItem& ritem;
    nsContainerMenu::BatteryCollector& arFunctor;
};

// The instance is written as its explicit specialization; the body is the template's (read from its other instances,
// such as 0x140b0eed0, where the functor can answer Stop). Each container object is passed to the functor; an answer
// other than Continue ends the walk and is returned.
template <>
BSContainer::ForEachResult TESContainer::ForEachContainerObject<ContainerObjectVisitor>(
    const ContainerObjectVisitor& arFunc)
{
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (unsigned int i = 0; i < uiNumContainerObjects; ++i)
    {
        result = arFunc(pContainerObjectsA[i]);
        if (result != BSContainer::Continue)
            i = uiNumContainerObjects;
    }
    return result;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_32e381ea
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x141268950  shared/tesforms/world/TESObjectREFR.h:1004
namespace ns_TESObjectREFR_ForEachInventoryItem_nsContainerMenu_BatteryCollector {
struct Manager;
struct Inner {
    char pad_00[0x20];
};
struct BGSInventoryList {
    char pad_00[0x58];
    Inner DataA;
    BSReadWriteLock RWLock;
};
struct Pair {
    void* first;
    void* second;
};
struct TESObjectREFR {
    char pad_00[0xf8];
    BGSInventoryList* pInventoryList;
    void ForEachInventoryItem(void* value, bool skip);
};

void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);
void BSTArray_ForEach_nsContainerMenu(Inner* target, void* value);
Manager* TESObjectREFR_HasContainer();
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_32e381ea(Manager* manager, Pair* pair);

// Scoped hold of a lock for the duration of a block.
struct LockHold {
    BSReadWriteLock* lock;
    LockHold(BSReadWriteLock* target) {
        lock = target;
        BSReadWriteLock_LockForRead(lock);
    }
    ~LockHold() {
        if (lock) BSReadWriteLock_UnlockRead(lock);
    }
};

// Applies a value to the owner's sub-object under its lock, or forwards it to a manager.
void TESObjectREFR::ForEachInventoryItem(void* arFunctor, bool abSkipIfOriginalContainer) {
    BGSInventoryList* owner = pInventoryList;
    if (owner) {
        LockHold hold(&owner->RWLock);
        BSTArray_ForEach_nsContainerMenu(&owner->DataA, arFunctor);
    } else if (!abSkipIfOriginalContainer) {
        Manager* manager = TESObjectREFR_HasContainer();
        if (manager) {
            Pair pair;
            pair.first = BGSInventoryItem_GetScratchItem();
            pair.second = arFunctor;
            TESContainer_ForEachContainerObject_lambda_32e381ea(manager, &pair);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_nsContainerMenu_BatteryCollector

// @f4 0x141268f20  game/interface/menus/ContainerMenu.cpp:196
namespace ns_nsContainerMenu_ValidFunc_ctor {


// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    NiPointer(const NiPointer& aRhs) : m_pObject(aRhs.m_pObject)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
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

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}

    unsigned int iBits;
};


// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};


// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object; clears a stale handle and the pointer.
// src: PC_PDB_2019 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = rEntry.spPointer.m_pObject;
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
enum DETECTION_PRIORITY { DETECTION_NORMAL=3 };
class Actor : public TESObjectREFR {
public:
    int RequestDetectionLevel(Actor*, DETECTION_PRIORITY);
};
inline Actor* AsActor(TESObjectREFR* reference) { return reference->cFormType == 0x41 ? static_cast<Actor*>(reference) : 0; }
extern Actor* pPlayer_2;enum ContainerMenuMode { CONTAINER_NORMAL=0 };
class ContainerMenuBase {
public:
    class IValidFunc {
    public:
        virtual ~IValidFunc();
        BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > hInventoryRef;
        ContainerMenuBase& rMenu;
        IValidFunc(BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > handle, ContainerMenuBase& menu)
            : hInventoryRef(handle), rMenu(menu) {}
    };
};
namespace nsContainerMenu {
class ValidFunc : public ContainerMenuBase::IValidFunc {
public:
    ContainerMenuMode eMode;
    int iDetectionLevel;
    ValidFunc(BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > ahInventoryRef, ContainerMenuBase& arMenu, ContainerMenuMode aeMode);
    virtual ~ValidFunc();
};
// src: PC_PDB_2019 0x141268f20
ValidFunc::ValidFunc(BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > ahInventoryRef, ContainerMenuBase& arMenu, ContainerMenuMode aeMode)
    : IValidFunc(ahInventoryRef, arMenu), eMode(aeMode)
{
    NiPointer<TESObjectREFR> spContainerRef;
    BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>::GetSmartPointer(ahInventoryRef, spContainerRef);
    int level = 0;
    if (spContainerRef.m_pObject) {
        Actor* actor = AsActor(spContainerRef.m_pObject);
        if (actor) level = actor->RequestDetectionLevel(pPlayer_2, DETECTION_NORMAL);
    }
    iDetectionLevel = level;
}
}
}   // namespace ns_nsContainerMenu_ValidFunc_ctor

// @f4 0x141269b10  bsmenu/tmenufactory.h:49
namespace ns_TMenuFactory_ContainerMenu_g_pContainerMenuNameA_CreateMenu {
namespace Scaleform {

class SysAllocPaged;
class AllocInfo;

// A Scaleform memory heap.  src: modding community (CommonLibF4)
class MemoryHeap {
public:
    struct HeapDesc;
    class LimitHandler;

    virtual ~MemoryHeap();
    virtual void CreateArena(uint64_t arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(uint64_t arena) = 0;
    virtual bool ArenaIsEmpty(uint64_t arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
    virtual void SetLimitHandler(LimitHandler* handler) = 0;
    virtual void SetLimit(uint64_t newLimit) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(uint64_t size, const AllocInfo* info = 0) = 0;
    virtual void* Alloc(uint64_t size, uint64_t align, const AllocInfo* info = 0) = 0;
};

}

// Scaleform::Memory::pGlobalHeap, the heap Scaleform objects are allocated from (set by
// Scaleform::MemoryHeap::CreateRootHeapMH).  src: modding community (Buffout 4 PDB)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// src: RTTI (class key)
class UIMessage;

// src: RTTI (class key)
class ContainerMenu : public IMenu {
public:
    // ContainerMenu::ContainerMenu(UIMessage&)  // src: modding community (Buffout 4 PDB)
    ContainerMenu* ContainerMenu_ctor(UIMessage& message);
};

// src: modding community (Buffout 4 PDB)
extern char* g_pContainerMenuName;

// Makes the menu named MenuName.  src: modding community (Buffout 4 PDB)
template <class T, char** MenuName>
class TMenuFactory {
public:
    static IMenu* CreateMenu(UIMessage& message);
};

// Allocates and constructs a ContainerMenu.  src: modding community (Buffout 4 PDB)
template <>
IMenu* TMenuFactory<ContainerMenu, &g_pContainerMenuName>::CreateMenu(UIMessage& arMessage)
{
    MemoryContextScope context(66);
    void* memory = Scaleform_Memory_pGlobalHeap->Alloc(0x440);  // sizeof(ContainerMenu)
    if (memory) {
        return static_cast<ContainerMenu*>(memory)->ContainerMenu_ctor(arMessage);
    }
    return 0;
}
}   // namespace ns_TMenuFactory_ContainerMenu_g_pContainerMenuNameA_CreateMenu

// @f4 0x142ac7b10  game/interface/menus/ContainerMenu.cpp:558
namespace ns_init_uConfirmContainerTakeAllMinimumItems {
// src: PC_PDB_2019 0x142ac7b10: uConfirmContainerTakeAllMinimumItems. One definition, two functions: its dynamic initializer 0x142ac7b10 and its atexit
// destructor 0x142bf1040.
SettingT<INISettingCollection> uConfirmContainerTakeAllMinimumItems("uConfirmContainerTakeAllMinimumItems:Interface", 11u);
}   // namespace ns_init_uConfirmContainerTakeAllMinimumItems

// @f4 0x142bf1040
// src: PC_PDB_2019 0x142ac7b10: uConfirmContainerTakeAllMinimumItems. One definition, two functions: its dynamic initializer 0x142ac7b10 and its atexit
// destructor 0x142bf1040.
SettingT<INISettingCollection> uConfirmContainerTakeAllMinimumItems("uConfirmContainerTakeAllMinimumItems:Interface", 11u);
