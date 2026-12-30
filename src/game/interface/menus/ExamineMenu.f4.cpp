// Functions of game/interface/menus/ExamineMenu in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include "BSExtraData.h"
#include "BSIntrusiveRefCounted.h"
#include "NiPoint2.h"
#include "BSReadWriteLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <memory>
#include "MemoryManager.h"
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include "Setting.h"
#include "TESForm.h"
#include "NiPointer.h"
#include "BSFixedString.h"
#include <float.h>
#include <limits.h>
#include "NiExtraData.h"
#include <stdint.h>
#include <string.h>
#include "BaseFormComponent.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include "BSTArray_inst.h"
#include "BSSpinLock.h"
#include <type_traits>
#include "BSHandleRefObject.h"
#include "BSPointerHandle.h"
#include "Scaleform_GFx_Value.h"
#include "BSTSmartPointer_ExtraDataList_BSTSmartPointerIntrusiveRefCoun_02fcbc.h"
#include "shared/BSGFxShaderFXTarget.h"
#include "shared/IMenu.h"
#include "shared/InvInterfaceStateChangeEvent.h"
#include "shared/SWFToCodeFunctionHandler.h"
#include "shared/BSInputEventUser.h"
#include "NiAVObject.h"
#include "shared/BSTArrayIterator.h"
#include "shared/BSGFxDisplayObject.h"
#include "shared/DynamicMemoryManagementPol.h"
#include "TESObjectREFR.h"
#include "NiObjectNET.h"
#include "shared/BSTArrayIteratorBase.h"
#include "BSTEventSource.h"
#include "BSTEventSink.h"
#include "shared/BSAutoLockReadLockPolicy.h"
#include "shared/BSTArrayConstIterator.h"
#include "shared/ContainerObject.h"
#include "shared/HandleManager.h"
#include "shared/BSAutoLockWriteLockPolicy.h"
#include "types/NiNode.h"
#include "types/TESObject.h"
#include "types/BaseLoadedInventoryModel.h"
#include "types/LoadedInventoryModel.h"
#include "types/BGSInventoryItem.h"
#include "types/BGSKeyword.h"
#include "types/ScrapHeap.h"
#include "types/BGSSoundDescriptorForm.h"
#include "types/TESContainer.h"
#include "types/ExtraDataList.h"
#include "types/BGSConstructibleObject.h"
#include "types/BSFixedStringCS.h"
#include "types/INSTANCE_FILTER.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/TBO_InstanceData.h"
#include "types/BSInputEnableLayer.h"
#include "types/UIMessage.h"
#include "types/BGSModelMaterialSwap.h"
#include "types/BGSDestructibleObjectForm.h"
#include "types/BGSMessageIcon.h"
#include "types/BGSPickupPutdownSounds.h"
#include "types/BGSMessage.h"
#include "types/BGSFeaturedItemMessage.h"
#include "types/BGSPerk.h"
#include "types/BGSObjectInstanceExtra.h"
#include "types/IUIMessageData.h"
#include "types/ControlMap.h"
#include "types/TESObjectARMA.h"
#include "Actor.h"
#include "types/TESDescription.h"
#include "types/NiRTTI.h"
#include "types/NiExtraDataContainer.h"
#include "types/NiTimeController.h"
#include "types/ApplyColorUpdateEvent.h"
#include "types/TESConditionItem.h"
#include "enums/BSContainer.h"
#include "enums/BSEventNotifyControl.h"
#include "enums/UI_MESSAGE_TYPE.h"

// @f4 0x140b176c0  game/interface/menus/ExamineMenu.cpp:531
namespace ns_ExamineMenu_ctor_UIMessage {
namespace Scaleform { namespace GFx {
class Value
{
public:
    Value() : pObjectInterface(0), Type(0) {}

    void* pObjectInterface;
    uint32_t Type;
    void* mValue;
    uint64_t DataAux;
};
} }



class WorkbenchMenuBase : public SWFToCodeFunctionHandler, public BSInputEventUser
{
public:
    enum HighlightMode { HIGHLIGHT_NONE = 0 };
    WorkbenchMenuBase(HighlightMode aeHighlightMode);
    char pad20[0x340 - 0x20];
};

extern char MemoryManager_Instance_cbuffer[];             // MemoryManager cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;       // uiinitFence

class MemoryManager
{
public:
    void* Allocate(size_t auiSize, unsigned int auiAlignment, bool abAligned);
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *(MemoryManager*)MemoryManager_Instance_cbuffer;
    }
protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence);
};

struct BSTArrayHeapAllocator_ctor_ : BSTArrayHeapAllocator
{
    BSTArrayHeapAllocator_ctor_();
};

struct BSTArrayBase_ctor_ : BSTArrayBase
{
    BSTArrayBase_ctor_();
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator_ctor_, public BSTArrayBase_ctor_
{
};

class TESBoundObject;
class BGSComponent;

class ExtraDataList
{
public:
    ExtraDataList();
    static void* operator new(size_t auiSize) { return MemoryManager::GetSingleton().Allocate(auiSize, 0, false); }
    static void operator delete(void*);
    volatile long iRefCount;
    char pad04[0x24];
};

template <class T> class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(T* apPtr) : pPtr(apPtr) { if (pPtr) _InterlockedIncrement(&pPtr->iRefCount); }
    T* pPtr;
};

class InventoryUserUIInterface
{
public:
    InventoryUserUIInterface();
    char pad[0x80];
};

// InventoryInterface::Handle (its constructor InventoryInterface_Handle_ctor_uint is not in the symbol map)
class Handle
{
public:
    Handle(const Handle& arHandle);
    unsigned int uiID;
};

extern const Handle InventoryInterface_Handle_INVALID_HANDLE;     // invalid inventory handle
extern char BSTScatterTableKernel_deadbeef[];                              // deadbeef sentinel

class BGSInventoryItem
{
public:
    BGSInventoryItem(TESBoundObject* apObject, ExtraDataList* apExtra, unsigned int auiCount);
    TESBoundObject* pObject;
    void* pStackData;
};

template <class K, class V>
class BSTHashMap
{
public:
    BSTHashMap() : uiSize(0), uiFree(0), uiLastFree(0), pSentinel(BSTScatterTableKernel_deadbeef), pEntries(0) {}
    uint64_t pad00;
    uint32_t pad08;
    uint32_t uiSize;        // 0x0c
    uint32_t uiFree;        // 0x10
    uint32_t uiLastFree;    // 0x14
    void* pSentinel;        // 0x18
    uint64_t pad20;
    void* pEntries;         // 0x28
};

template <class A, class B> struct BSTTuple { A first; B second; };



class ExamineMenu : public WorkbenchMenuBase
{
public:
    class ComponentBuilderFunctor
    {
    public:
        ComponentBuilderFunctor() : uiCount(0) {}
        BSTArray<BGSComponent*> Components;     // 0x00
        void* pOwner;                           // 0x18
        uint32_t uiCount;                       // 0x20
    };

    enum INSPECT_MODE_STATE { INSPECT_MODE_NONE = 0 };

    ExamineMenu(const UIMessage&);
    virtual ~ExamineMenu();

private:
    void SetUpExamineMenu();

    ComponentBuilderFunctor ComponentFunctor;                       // 0x340
    INSPECT_MODE_STATE eInspectModeState;                           // 0x368
    unsigned int InventorySource;                                   // 0x36c
    InventoryUserUIInterface InvInterface;                          // 0x370
    Handle hModItem;                                  // 0x3f0
    unsigned int ModStack;                                          // 0x3f4
    BSTHashMap<unsigned int, unsigned int> ScrappableItemsMap;      // 0x3f8
    BSTArray<BSTTuple<TESBoundObject*, unsigned int> > ScrappingArrayA;   // 0x428
    BSTArray<BSTTuple<NiAVObject*, const BGSKeyword*> > SlotObjects;      // 0x440
    BSTSmartPointer<ExtraDataList> spExtraDataList;                 // 0x458
    unsigned int uiSlotObjectIndex;                                 // 0x460
    Scaleform::GFx::Value ButtonAnimBase;                           // 0x468
    Scaleform::GFx::Value ItemList;                                 // 0x488
    Scaleform::GFx::Value ItemNameTextField;                        // 0x4a8
    Scaleform::GFx::Value ItemInfoList;                             // 0x4c8
    Scaleform::GFx::Value ModChoiceList;                            // 0x4e8
    Scaleform::GFx::Value ModSlotList;                              // 0x508
    Scaleform::GFx::Value CurrentModsList;                          // 0x528
    BGSInventoryItem ModdedInventoryItem;                           // 0x548
    bool bQueueItemHighlight;                                       // 0x558
    float ZoomDistance;                                             // 0x55c
    float LastFrameDelta;                                           // 0x560
    float MenuCursorLeftPct;
    float MenuCursorRightPct;
    float MenuCursorTopPct;
    float MenuCursorBottomPct;
    BSTArray<BGSComponent*> QueuedSoundArray;                       // 0x578
    void* hattachPointSource3D;                                     // 0x590
    const void* pNullMod;                                           // 0x598
    Scaleform::GFx::Value RequirementsList;                         // 0x5a0
    Scaleform::GFx::Value ItemSelectList;                           // 0x5c0
    const BGSKeyword* pKeyword;                                     // 0x5e0
    bool bQueueChangeCameraPosition;                                // 0x5e8
    bool bReturnToInspect;
    bool bHighlightStoredItem;
    bool bTextEntry;
    bool bVirtualKeyboardPendingEvt;
    bool InspectMode;
    bool InspectingSingleItem;
    bool InspectingFeaturedItem;
    bool ShowFeaturedItemMessage;                                   // 0x5f0
    char renameItemTo[260];                                         // 0x5f1
    char renameItemCancelState[260];                                // 0x6f5
    BSTSmartPointer<BSInputEnableLayer> spInputLayer;               // 0x800
};

// src: PC_PDB_2019 0x140b176c0
ExamineMenu::ExamineMenu(const UIMessage&)
    : WorkbenchMenuBase(HIGHLIGHT_NONE),
      eInspectModeState(INSPECT_MODE_NONE),
      InventorySource(0),
      hModItem(InventoryInterface_Handle_INVALID_HANDLE),
      ModStack(0),
      spExtraDataList(new ExtraDataList),
      uiSlotObjectIndex(0),
      ModdedInventoryItem(0, spExtraDataList.pPtr, 1),
      bQueueItemHighlight(false),
      ZoomDistance(0.0f),
      LastFrameDelta(0.0f),
      hattachPointSource3D(0),
      pNullMod(0),
      bQueueChangeCameraPosition(false),
      bReturnToInspect(false),
      bHighlightStoredItem(false),
      bTextEntry(false),
      bVirtualKeyboardPendingEvt(false),
      InspectMode(false),
      InspectingSingleItem(false),
      InspectingFeaturedItem(false),
      ShowFeaturedItemMessage(true)
{
    SetUpExamineMenu();
}
}   // namespace ns_ExamineMenu_ctor_UIMessage

// @f4 0x140b17fe0  game/interface/menus/ExamineMenu.cpp:3688
namespace ns_ExamineMenu_AdvanceMovie {
namespace Scaleform {
namespace GFx {
// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_DisplayObject = 10,
        VTC_TypeMask = 0x8f,
    };
    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound name)
        bool Invoke(void* data, Value* result, const char* name, const Value* args, unsigned __int64 argCount,
            bool isDisplayObject);
    };
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    bool Invoke(const char* name, Value* result, const Value* args, unsigned __int64 argCount)
    {
        return pObjectInterface->Invoke(pData, result, name, args, argCount, IsDisplayObject());
    }
    bool Invoke(const char* name, Value* result = 0) { return Invoke(name, result, 0, 0); }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    void* pData;
    void* DataAux;
};
}  // namespace GFx
}  // namespace Scaleform

// The engine's shared string.  src: PC_PDB_2019 (class name)
class BSFixedString {
public:
    // src: PC_PDB_2019 (bound names)
    BSFixedString(const char* text);
    ~BSFixedString();
    const char* data;
};

// What a UI message asks of a menu.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum UI_MESSAGE_TYPE {
    kMessage_Hide = 3,
};

// The queue of messages to menus.  src: PC_PDB_2019 (class name)
class UIMessageQueue {
public:
    // src: PC_PDB_2019 (bound name)
    void AddMessage(const BSFixedString& menu, UI_MESSAGE_TYPE type);
};
// The message queue singleton.  src: PC_PDB_2019 (UIMessageQueue* pinstanceS)
extern UIMessageQueue* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;

// The names of the game's menus.  src: PC_PDB_2019 (namespace name)
namespace InterfaceStrings {
    // src: PC_PDB_2019 (bound name)
    const BSFixedString& QExamineConfirmMenu();
}

// The menu system.  src: PC_PDB_2019 (class name)
class UI {
public:
    // src: PC_PDB_2019 (bound name)
    bool GetMenuOpen(const BSFixedString& menu);
};
// The menu system singleton.  src: PC_PDB_2019 (UI* pinstanceS)
extern UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
// The menu system.  src: reasoned
inline UI* GetUI() { return BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer; }

// How an actor sits or sleeps.  src: PC_PDB_2019 (enum name)
enum SIT_SLEEP_STATE {
    kSitSleep_IsSitting = 3,   // src: reasoned
};

// An actor's movement and stance state.  src: PC_PDB_2019 (class name and the virtual order up to slot 36)
class ActorState {
public:
    virtual void VirtualSlot00();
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
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    // src: PC_PDB_2019 (vtable entry name)
    virtual SIT_SLEEP_STATE DoGetSitSleepState() const;
};

// The parts of an actor before its state.  src: reasoned (the actor state at +128)
class ActorHead {
public:
    virtual ~ActorHead();
    uint8_t pad08[0x120];
};

// An actor.  src: PC_PDB_2019 (class name)
class Actor : public ActorHead, public ActorState {
};
// The player.  src: reasoned
extern Actor* pPlayer_2;

// The confirmation box of the examine menu.  src: PC_PDB_2019 (class name)
class ExamineConfirmMenu {
public:
    // What runs when the box is confirmed.  src: PC_PDB_2019 (class name); virtual order src: reasoned
    class ICallback {
    public:
        virtual ~ICallback();
        virtual void Run();
    };
    // src: PC_PDB_2019 (bound names)
    static bool QLastResult();
    static void SetConfirmCallback(ICallback* callback);
};
// The waiting callback and whether the box was just opened.  src: reasoned
extern ExamineConfirmMenu::ICallback* ExamineConfirmMenu_pConfirmCallback;
extern bool ExamineConfirmMenu_ConfirmDebounce;
// The menus' cursor state.  src: reasoned
extern int ImageSpaceEffectTemporalAA_MaskS;

// The Scaleform callback side of a menu.  src: PC_PDB_2019 (class name and virtual order)
class SWFToCodeFunctionHandler {
public:
    virtual ~SWFToCodeFunctionHandler();
    virtual void Call(void* params);
    virtual void MapCodeObjectFunctions();
};

// A menu.  src: PC_PDB_2019 (class name and virtual order)
class IMenu : public SWFToCodeFunctionHandler {
public:
    virtual void ProcessMessage();
    // src: PC_PDB_2019 (bound name)
    virtual void AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime);
    virtual void PreDisplay();
    virtual void PostDisplay();
    virtual bool PassesRenderConditionText();
    virtual void SetIsTopButtonBar(bool isTopButtonBar);
    virtual void OnMenuStackChanged();
    virtual void OnMenuDisplayStateChanged();
    virtual void OnAddedToMenuStack();
    virtual void OnRemovedFromMenuStack();
    virtual bool CanAdvanceMovie(bool pauseMenuShowing);
    virtual bool CanHandleWhenDisabled();
    virtual bool OnButtonEventRelease();
    virtual bool CacheShaderFXQuadsForRenderer_Impl();
    virtual void TransferCachedShaderFXQuadsForRenderer();
    virtual void SetViewportRect();
    virtual void AppendShaderFXInfos();

    uint8_t pad08[0x18];
    Scaleform::GFx::Value menuObj;   // +20
};

// The base of the game's menus.  src: PC_PDB_2019 (class name); layout src: reasoned (the filter holder at +88)
class GameMenuBase : public IMenu {
public:
    uint8_t pad40[0x48];
    BSGFxShaderFXTarget* filterHolder;   // +88
    uint8_t pad90[0x50];
};

// The base of the crafting menus.  src: PC_PDB_2019 (class name and virtual order); layout src: reasoned
class WorkbenchMenuBase : public GameMenuBase {
public:
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    // src: PC_PDB_2019 (vtable entry name)
    virtual bool GetCurrent3DLoaded();
    virtual void VirtualSlot53();
    // src: PC_PDB_2019 (vtable entry name)
    virtual const char* GetMenuName();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    // src: PC_PDB_2019 (vtable entry name)
    virtual void UpdateModSlotList();
    virtual void VirtualSlot63();
    // src: PC_PDB_2019 (bound name)
    void ShutdownMenu();

    uint8_t padE0[0x211];
    bool bQueueHide;                             // +2F1
    bool bHiding;                             // +2F2
    uint8_t pad2F3[0x4d];
};

// The menu that examines and modifies an item.  src: PC_PDB_2019 (class name)
class ExamineMenu : public WorkbenchMenuBase {
public:
    // The examine menu's movie root.  src: PC_PDB_2019 (class name)
    class FXExamineMenu : public BSGFxShaderFXTarget {
    public:
        // src: PC_PDB_2019 (bound name)
        void OnAdvanceMovie();
    };

    virtual void AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime);

    uint8_t pad340[0x218];
    bool bQueueItemHighlight;                    // +558
    uint8_t pad559[7];
    float LastFrameDelta;                        // +560
    uint8_t pad564[0x88];
    bool bVirtualKeyboardPendingEvt;             // +5EC
};

// Advances the examine menu: ends text editing when the keyboard is pending, advances the movie, runs the queued
// actions once the item's 3D is loaded, closes the menu when the player sits down, and runs the confirmation box's
// callback once the box has closed.
// src: PC_PDB_2019 0x140b17fe0
void ExamineMenu::AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime)
{
    if (bVirtualKeyboardPendingEvt) {
        menuObj.Invoke("AbortTextEditing");
        bVirtualKeyboardPendingEvt = false;
    }
    IMenu::AdvanceMovie(afTimeDelta, auiTime);
    if (filterHolder) {
        static_cast<FXExamineMenu*>(filterHolder)->OnAdvanceMovie();
    }
    if (bQueueItemHighlight && GetCurrent3DLoaded()) {
        UpdateModSlotList();
        menuObj.Invoke("ExecuteQueuedActions");
    }
    if (bQueueHide && pPlayer_2->DoGetSitSleepState() == kSitSleep_IsSitting) {
        ShutdownMenu();
        bQueueHide = false;
        bHiding = true;
        BSFixedString cmenuName(GetMenuName());
        BSTSingletonSDMBase_pinstanceS_UIMessageQueue->AddMessage(cmenuName, kMessage_Hide);
    }
    bool justOpened = ExamineConfirmMenu_ConfirmDebounce;
    ExamineConfirmMenu_ConfirmDebounce = false;
    if (!justOpened && ExamineConfirmMenu_pConfirmCallback && !GetUI()->GetMenuOpen(InterfaceStrings::QExamineConfirmMenu())) {
        if (ExamineConfirmMenu::QLastResult()) {
            ExamineConfirmMenu_pConfirmCallback->Run();
        }
        ExamineConfirmMenu::SetConfirmCallback(0);
    }
    ImageSpaceEffectTemporalAA_MaskS = 4;
    LastFrameDelta = afTimeDelta;
}
}   // namespace ns_ExamineMenu_AdvanceMovie

// @f4 0x140b181b0  game/interface/menus/ExamineMenu.cpp:882
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_ExamineMenu_Call {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x140b181b0 (function name, parameter and the locals cleanedNameBuf, nameBuf, info, currentText,
// itemArray, requiredItems, lambda, uicount, tagResult, args, selectedIndex, resetRotation, reshow, isCookingMenu, cmenuName)
// src: PDB 1.10.155 (class, struct, member, enumerator and layout of the stand-in types; untouched ranges are gaps named by their offset)

// src: PC_PDB_2019 0x1400030d0: the engine's global allocation over its memory manager.
inline void* operator new(size_t uiSize)
{
    return MemoryManager::Instance().Allocate(uiSize, 0, false);
}

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apMemory)
{
    MemoryManager::Instance().Deallocate(apMemory, false);
}

namespace Scaleform
{
    // src: PDB 1.10.155 (class template Ptr and its member)
    template <class T>
    class Ptr
    {
    public:
        T* operator->() const { return pObject; }

        T* pObject;
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (class Value: the script value, its layout and the members the code uses)
        // Q14: the two setters below (operator=(bool) and SetInt) carry __forceinline because the Scaleform SDK declares
        // them SF_INLINE, which expands to __forceinline under MSVC (to be confirmed against the SDK header); with plain
        // inline they stay calls. Every other member is plain inline and gives the same bytes.
        class Value
        {
        protected:
            enum ValueTypeControl
            {
                VTC_ManagedBit = 0x40,
                VTC_TypeMask = 0x8f
            };

            class ObjectInterface
            {
            public:
                void ObjectAddRef(Value* apValue, void* apData);
                void ObjectRelease(Value* apValue, void* apData);
                bool GetMember(void* apData, const char* apName, Value* apValue, bool abDisplayObject) const;
                bool SetMember(void* apData, const char* apName, const Value& arValue, bool abDisplayObject);
                bool Invoke(void* apData, Value* apResult, const char* apName, const Value* apArgs, unsigned __int64 auiArgCount,
                            bool abDisplayObject);
                unsigned int GetArraySize(void* apData) const;
                bool GetElement(void* apData, unsigned int auiIndex, Value* apValue) const;
                bool GotoAndPlay(void* apData, const char* apFrame, bool abStop);
            };

        public:
            enum ValueType
            {
                VT_Undefined = 0x00,
                VT_Boolean = 0x02,
                VT_Int = 0x03,
                VT_String = 0x06,
                VT_Array = 0x09,
                VT_DisplayObject = 0x0a
            };

            Value() : pObjectInterface(0), Type(VT_Undefined) {}
            Value(bool abValue) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = abValue; }

            Value(const Value& arSource) : pObjectInterface(0), Type(arSource.Type)
            {
                mValue = arSource.mValue;
                DataAux = arSource.DataAux;
                if (arSource.IsManagedValue()) AcquireManagedValue(arSource);
            }

            ~Value()
            {
                if (IsManagedValue()) ReleaseManagedValue();
                Type = VT_Undefined;
            }

            const Value& operator=(const Value& arSource);

            __forceinline const Value& operator=(bool abValue)
            {
                ChangeType(VT_Boolean);
                mValue.BValue = abValue;
                return *this;
            }

            inline ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
            inline bool IsArray() const { return GetType() == VT_Array; }
            inline bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
            inline bool IsString() const { return GetType() == VT_String; }
            inline bool GetBool() const { return mValue.BValue; }
            inline long GetInt() const { return mValue.IValue; }
            inline const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

            __forceinline void SetInt(long aiValue)
            {
                ChangeType(VT_Int);
                mValue.IValue = aiValue;
            }

            inline bool GetMember(const char* apName, Value* apValue) const
            {
                return pObjectInterface->GetMember(mValue.pData, apName, apValue, IsDisplayObject());
            }

            inline bool SetMember(const char* apName, const Value& arValue)
            {
                return pObjectInterface->SetMember(mValue.pData, apName, arValue, IsDisplayObject());
            }

            inline bool Invoke(const char* apName, Value* apResult, const Value* apArgs, unsigned __int64 auiArgCount)
            {
                return pObjectInterface->Invoke(mValue.pData, apResult, apName, apArgs, auiArgCount, IsDisplayObject());
            }

            inline bool Invoke(const char* apName, Value* apResult = 0)
            {
                return Invoke(apName, apResult, 0, 0);
            }

            inline unsigned int GetArraySize() const
            {
                return pObjectInterface->GetArraySize(mValue.pData);
            }

            inline bool GetElement(unsigned int auiIndex, Value* apValue) const
            {
                return pObjectInterface->GetElement(mValue.pData, auiIndex, apValue);
            }

            inline bool GotoAndPlay(const char* apFrame)
            {
                return pObjectInterface->GotoAndPlay(mValue.pData, apFrame, false);
            }

            inline bool GotoAndStop(const char* apFrame)
            {
                return pObjectInterface->GotoAndPlay(mValue.pData, apFrame, true);
            }

        protected:
            ObjectInterface* pObjectInterface;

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

            ValueType Type;
            ValueUnion mValue;
            unsigned __int64 DataAux;

            inline bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

            inline void ChangeType(ValueType aeType)
            {
                if (IsManagedValue()) ReleaseManagedValue();
                Type = aeType;
            }

            void AcquireManagedValue(const Value& arSource)
            {
                pObjectInterface = arSource.pObjectInterface;
                pObjectInterface->ObjectAddRef(this, mValue.pData);
            }

            void ReleaseManagedValue()
            {
                pObjectInterface->ObjectRelease(this, mValue.pData);
                pObjectInterface = 0;
            }
        };

        class Movie;

        // src: PDB 1.10.155 (class FunctionHandler and its Params: the arguments of a call from the script)
        class FunctionHandler
        {
        public:
            struct Params
            {
                Value* pRetVal;
                Movie* pMovie;
                Value* pThis;
                Value* pArgsWithThisRef;
                Value* pArgs;
                unsigned int ArgCount;
                void* pUserData;
            };
        };
    }
}

// src: PDB 1.10.155 (enumeration BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

// src: PDB 1.10.155 (enumeration HUDColorTypes, the enumerators up to the one the code passes)
enum HUDColorTypes
{
    NO_COLOR_MULTIPLIER = 0,
    MENU_NO_COLOR_BACKGROUND = 1,
    GAMEPLAY_HUD_COLOR = 2
};

// src: PDB 1.10.155 (class BSTArrayConstIterator: the member, the constructor, operator!=)
template <class T>
class BSTArrayConstIterator
{
public:
    BSTArrayConstIterator(const T* apItem) : pCurrent(apItem) {}
    ~BSTArrayConstIterator() {}

    bool operator!=(const BSTArrayConstIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    const T* operator->() const { return pCurrent; }
    BSTArrayConstIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

    const T* pCurrent;
};


// src: PDB 1.10.155 (class BSTArray over the kit's allocator and base: begin, end, AddUninitialized and Add)
template <class T, class TAllocator>
class BSTArray : public TAllocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : QBuffer()); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : QBuffer() + size); }
    BSTArrayConstIterator<T> begin() const { return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(QBuffer())); }
    BSTArrayConstIterator<T> end() const { return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(QBuffer()) + size); }

    T& operator[](unsigned int auiIndex) { return static_cast<T*>(QBuffer())[auiIndex]; }

    unsigned int AddUninitialized()
    {
        return BSTArrayBase::AddUninitialized(BSTArrayAllocatorFunctor<TAllocator>(this), QAllocSize(), sizeof(T));
    }

    unsigned int Add(T&& amValue)
    {
        const unsigned int uiNewIndex = AddUninitialized();
        new (QBuffer() + uiNewIndex) T(amValue);
        return uiNewIndex;
    }

    ~BSTArray()
    {
        if (this->QBuffer())
        {
            this->Deallocate();
            this->size = 0;
        }
    }
};

// src: PDB 1.10.155 (class template BSScrapArray over the scrap-heap allocator)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

// src: PDB 1.10.155 (members, the copy constructor)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    unsigned int iBits;
};

// src: PDB 1.10.155 (base, the copy constructor)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const BSPointerHandle& arHandle) : Handle(arHandle) {}
};

// src: PDB 1.10.155 (member, the conversion)
class TESObjectREFR;

namespace BSStringPool
{
    class Entry;
}

// src: PC_PDB_2019 0x141b41fe0 (QString); src: PDB 1.10.155 (its member)
class BSFixedString
{
public:
    BSFixedString(const char* apString);
    ~BSFixedString();
    const char* QString() const;

    BSStringPool::Entry* pData;
};

// src: PC_PDB_2019 0x14204c330
namespace InterfaceStrings
{
    const BSFixedString& QSoundMenuCancel();
}


// src: PDB 1.10.155 (base, size)
class TESBoundObject : public TESForm
{
public:
    uint64_t unk020; uint64_t unk028; uint64_t unk030; uint64_t unk038; uint64_t unk040; uint64_t CustomRendererName_pData; uint64_t unk050; uint64_t Conditions_pHead; uint64_t unk060;
};

// src: PDB 1.10.155 (the form components before the keyword form in TESObjectMISC: bases and sizes)
class TESFullName : public BaseFormComponent { public: uint64_t unk008; };
// src: PDB 1.10.155 (class, base, size)
class TESIcon : public BaseFormComponent { public: uint64_t unk008; };
// src: PDB 1.10.155 (class, base, size)
class TESValueForm : public BaseFormComponent { public: uint64_t unk008; };
// src: PDB 1.10.155 (class, base, size)
class TESWeightForm : public BaseFormComponent { public: uint64_t unk008; };
// src: PDB 1.10.155 (class, base, size)
class TESDescription : public BaseFormComponent { public: uint64_t unk008; uint64_t unk010; uint64_t unk018; uint64_t unk020; uint64_t unk028; uint64_t unk030; };

class TBO_InstanceData;

// src: PDB 1.10.155 (virtual slots 0 and 1)
class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const = 0;
};

// src: PDB 1.10.155 (bases, members, the override of HasKeyword)
class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase
{
public:
    static BGSKeywordForm* GetFormAsKeywordForm(TESForm* apForm);

    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;

    BGSKeyword** pKeywordsA;
    unsigned int uiNumKeywords;
};



// src: PDB 1.10.155 (bases, members up to the keyword form)
class TESObjectMISC : public TESBoundObject, public TESFullName, public BGSModelMaterialSwap, public TESIcon,
                      public TESValueForm, public TESWeightForm, public BGSDestructibleObjectForm, public BGSMessageIcon,
                      public BGSPickupPutdownSounds, public BGSKeywordForm, public BGSFeaturedItemMessage
{
public:
    uint64_t pComponentDataA; uint64_t unk160;
};



// src: PDB 1.10.155 (base, members, QForm)
class BGSDefaultObject : public TESForm
{
public:
    TESForm* QForm() const { return pForm; }

    TESForm* pForm;
    unsigned char eType;
    BSFixedString cFormEditorID;
};

// A default object (its form is the keyword the scrap check tests); the shared map does not name it
extern BGSDefaultObject UnscrappableObject_DO;

// src: PDB 1.10.155 (members; GetInstanceData and GetDisplayFullName)
class BGSInventoryItem
{
public:
    TBO_InstanceData* GetInstanceData(unsigned int auiStackID) const;
    const char* GetDisplayFullName(unsigned int auiStackID) const;

    TESBoundObject* pObject;
    uint64_t spStackData_pPtr;
};

// src: PC_PDB_2019 (the shared map's names for the three settings)
extern SettingT<INISettingCollection> fInspect3DScreenPositionX;

namespace UIUtils
{
    // src: PC_PDB_2019 0x1412be320
    void PlayMenuSound(const char* apSoundName);
}

namespace SendHUDMessage
{
    // src: PC_PDB_2019 0x140ae1e90
    void ShowHUDMessage(const char* apText, const char* apSubText, bool abWarning, bool abDoSubText);
}




// src: PC_PDB_2019 0x14128b630 (SetModelScreenPosition), 0x14128b3d0 (Zoom); src: PDB 1.10.155 (base, size, the zoom members)
class Inventory3DManager : public BSInputEventUser
{
public:
    void SetModelScreenPosition(const NiPoint3& arPosition, bool abImmediate);
    void StoreModelPosition();
    void Zoom(float afZoom);

    uint64_t unk010; uint64_t unk018; uint64_t unk020; uint64_t unk028; uint64_t unk030; uint64_t unk038; uint64_t unk040; uint64_t CustomRendererName_pData; uint64_t unk050; uint64_t Conditions_pHead; uint64_t unk060; uint64_t unk068; uint64_t ShortName_StringData_pData; uint64_t unk078; uint64_t unk080; uint64_t unk088; uint64_t pButtonHintBar_mc__Myptr; uint64_t unk098; uint64_t unk0A0; uint64_t unk0A8; uint64_t CachedBackgroundFXInfosA_pBuffer; uint64_t unk0B8; uint64_t unk0C0; uint64_t unk0C8; uint64_t unk0D0; uint64_t unk0D8; uint64_t spSharedContainerRef_m_pObject; uint64_t unk0E8; uint64_t unk0F0; uint64_t unk0F8; uint64_t unk100; uint64_t unk108; uint64_t unk110; uint64_t unk118;
    float fStoredXRotation;  // 120
    float fZoomDirection;    // 124
    float fZoomProgress;     // 128
    float MinZoomModifier;   // 12c
    float MaxZoomModifier;   // 130
    uint32_t uiHightlightedPart; uint64_t unk138;
};

class InventoryInterface
{
public:
    // src: PC_PDB_2019 0x1401a34e0 (operator=); src: PDB 1.10.155 (the member)
    class Handle
    {
    public:
        Handle& operator=(const unsigned int& arID);
        operator const unsigned int&() const { return uiID; }

        unsigned int uiID;
    };
};

// src: PDB 1.10.155 (class template BSTSmallArray over the small-array allocator: the buffer union and the size)
template <class T, unsigned int N>
class BSTSmallArray
{
public:
    T& operator[](unsigned int auiIndex)
    {
        T* pBuffer = (uiAllocSize & 0x80000000) ? inlineBuffer : pData;
        return pBuffer[auiIndex];
    }

    unsigned int uiAllocSize;  // 0: the high bit marks a heap block
    union
    {
        T inlineBuffer[N];  // 8
        T* pData;
    };
};

// src: PDB 1.10.155 (members; GetFilterFlag)
class InventoryUserUIInterfaceEntry
{
public:
    int GetFilterFlag() const;

    InventoryInterface::Handle hInvHandle;  // 0
    BSTSmallArray<unsigned short, 4> usStackIndexA;  // 8
    uint64_t unk018;  // 18
};

// src: PC_PDB_2019 (the address); src: PDB 1.10.155 (the invalid entry the interface returns)
extern InventoryUserUIInterfaceEntry InventoryUserUIInterface_INVALID_ENTRY;

// src: PC_PDB_2019 0x140aed200, 0x140aed280 (SetInventoryRef, UpdateInventory_Full); src: PDB 1.10.155 (members, ForEachEntry)
class InventoryUserUIInterface
{
public:
    void SetInventoryRef(BSPointerHandle<TESObjectREFR> ahInventoryRef);
    void UpdateInventory_Full();

    InventoryUserUIInterfaceEntry& GetEntry(int aiIndex)
    {
        if (!bEntriesInvalid && aiIndex >= 0 && (unsigned int)aiIndex < StackedEntriesA.size)
            return StackedEntriesA[aiIndex];
        return InventoryUserUIInterface_INVALID_ENTRY;
    }

    template <class TFunc>
    void ForEachEntry(const TFunc& arForEachFunc)
    {
        for (BSTArrayIterator<InventoryUserUIInterfaceEntry> iter = StackedEntriesA.begin(), iterEnd = StackedEntriesA.end();
             iter != iterEnd && !bEntriesInvalid; ++iter)
        {
            if (arForEachFunc(*iter) == BSContainer::Stop)
                break;
        }
    }

    uint64_t unk000; uint64_t unk008; uint64_t unk010; uint64_t unk018; uint64_t unk020; uint64_t unk028; uint64_t unk030; uint64_t unk038; uint64_t unk040; uint64_t CustomRendererName_pData; uint64_t unk050;
    BSPointerHandle<TESObjectREFR> hInventoryRef;  // 58
    BSTArray<InventoryUserUIInterfaceEntry, BSTArrayHeapAllocator> StackedEntriesA;  // 60
    bool bEntriesInvalid;  // 78
};

class ButtonEvent;
class UIMessage;
template <class T> class NiRect;
enum MENU_RENDER_CONTEXT
{
};
enum UI_MESSAGE_RESULTS
{
};

// src: PDB 1.10.155 (virtual slots 0 to 2; the size, 0x10)
class SWFToCodeFunctionHandler
{
public:
    virtual ~SWFToCodeFunctionHandler();
    virtual void Call(const Scaleform::GFx::FunctionHandler::Params& aParams);
    virtual void MapCodeObjectFunctions();

    uint64_t unk008;
};

// src: PDB 1.10.155 (bases, member, virtual slots 3 to 18)
class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser
{
public:
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& arMessage);
    virtual void AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime);
    virtual void PreDisplay();
    virtual void PostDisplay();
    virtual bool PassesRenderConditionText(MENU_RENDER_CONTEXT eContext, const BSFixedString& aText) const;
    virtual void SetIsTopButtonBar(bool abIsTop);
    virtual void OnMenuStackChanged(const BSFixedString& aTopMenuName, bool abPassesTopMenuTest);
    virtual void OnMenuDisplayStateChanged();
    virtual void OnAddedToMenuStack();
    virtual void OnRemovedFromMenuStack();
    virtual bool CanAdvanceMovie(bool abPauseMenuShowing) const;
    virtual bool CanHandleWhenDisabled(const ButtonEvent* apEvent);
    virtual bool OnButtonEventRelease(const BSFixedString& aEventName);
    virtual bool CacheShaderFXQuadsForRenderer_Impl();
    virtual void TransferCachedShaderFXQuadsForRenderer(const BSFixedString& aRendererName);
    virtual void SetViewportRect(const NiRect<float>& aViewportRect);

    Scaleform::GFx::Value MenuObj;  // 20
    Scaleform::Ptr<Scaleform::GFx::Movie> pUIMovie;  // 40
    uint64_t CustomRendererName_pData; uint64_t unk050; uint64_t Conditions_pHead; uint64_t unk060; uint64_t unk068;
};

struct UIShaderFXInfo;
// src: PDB 1.10.155 (struct template, its nested allocator class)
template <unsigned int Alignment> struct BSTAlignedHeapArrayAllocator
{
    class Allocator;
};

// src: PC_PDB_2019 0x140b326d0 (SetUpButtonBar); src: PDB 1.10.155 (base, members, virtual slot 19; the size, 0xE0)
class GameMenuBase : public IMenu
{
private:
    virtual void AppendShaderFXInfos(BSTArray<UIShaderFXInfo, BSTAlignedHeapArrayAllocator<16>::Allocator>& aColorFXInfos,
                                     BSTArray<UIShaderFXInfo, BSTAlignedHeapArrayAllocator<16>::Allocator>& aBackgroundFXInfos) const;

protected:
    void SetUpButtonBar(BSGFxShaderFXTarget& arParent, const char* apInstanceName, HUDColorTypes aeColorType);

public:
    BSTArray<BSGFxShaderFXTarget*, BSTArrayHeapAllocator> ShaderFXObjectsA;  // 70
    std::unique_ptr<BSGFxShaderFXTarget> pFilterHolder;  // 88
    uint64_t pButtonHintBar_mc__Myptr; uint64_t unk098; uint64_t unk0A0; uint64_t unk0A8; uint64_t CachedBackgroundFXInfosA_pBuffer; uint64_t unk0B8; uint64_t unk0C0; uint64_t unk0C8; uint64_t unk0D0; uint64_t unk0D8;
};

// src: PDB 1.10.155 (class template BSTTuple and its members)
template <class T0, class T1>
struct BSTTuple
{
    T0 First;
    T1 Second;
};

// src: PDB 1.10.155 (the nested union SharedVal)
// src: PC_PDB_2019 (namespace BGSTypedFormValuePair: the union SharedVal and the function template ForEachPair, whose
// kept copies take the functor by const reference and a const array pointer, e.g. 0x140b2d930)
namespace BGSTypedFormValuePair
{
    union SharedVal
    {
        unsigned int i;
        float f;
    };

    template <class TFunctor>
    void ForEachPair(const TFunctor& arFunctor, const BSTArray<BSTTuple<TESForm*, SharedVal>, BSTArrayHeapAllocator>* apArray)
    {
        if (apArray)
        {
            for (BSTArrayConstIterator<BSTTuple<TESForm*, SharedVal> > iter = apArray->begin(), iterEnd = apArray->end();
                 iter != iterEnd; ++iter)
            {
                if (arFunctor(iter->First, iter->Second.i) == BSContainer::Stop)
                    break;
            }
        }
    }
}

namespace BGSMod
{
    namespace Attachment
    {
        class Mod;
    }
}

class TBO_InstanceData;

// src: PDB 1.10.155 (size)
class BGSInventoryList
{
public:
    uint64_t unk000; uint64_t unk008; uint64_t unk010; uint64_t unk018; uint64_t unk020; uint64_t unk028; uint64_t unk030; uint64_t unk038; uint64_t unk040; uint64_t CustomRendererName_pData; uint64_t unk050; uint64_t Conditions_pHead; uint64_t unk060; uint64_t unk068; uint64_t ShortName_StringData_pData; uint64_t unk078;
};

// src: PDB 1.10.155 (base, the required-item array member)
class BGSConstructibleObject : public TESForm
{
public:
    uint64_t unk020; uint64_t unk028; uint64_t unk030; uint64_t unk038; uint64_t unk040; uint64_t CustomRendererName_pData;
    BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>* pRequiredItemA;  // 50
    uint64_t Conditions_pHead; uint64_t unk060; uint64_t unk068; uint64_t ShortName_StringData_pData; uint64_t unk078; uint64_t unk080;
};

// src: PC_PDB_2019 (RequestInventoryItem); src: PDB 1.10.155 (the method)
class BGSInventoryInterface
{
public:
    const BGSInventoryItem* RequestInventoryItem(const unsigned int& auiID) const;

    uint64_t unk000; uint64_t unk008; uint64_t unk010; uint64_t unk018; uint64_t unk020; uint64_t unk028; uint64_t unk030; uint64_t unk038; uint64_t unk040; uint64_t CustomRendererName_pData; uint64_t unk050; uint64_t Conditions_pHead; uint64_t unk060; uint64_t unk068; uint64_t ShortName_StringData_pData; uint64_t unk078; uint64_t unk080; uint64_t unk088; uint64_t pButtonHintBar_mc__Myptr; uint64_t unk098; uint64_t unk0A0; uint64_t unk0A8; uint64_t CachedBackgroundFXInfosA_pBuffer; uint64_t unk0B8; uint64_t unk0C0; uint64_t unk0C8;
};

// src: PC_PDB_2019 0x140bebe50 (GetInventoryFilterFlag); src: PDB 1.10.155 (base, members, virtual slots 20 to 27)
class WorkbenchMenuBase : public GameMenuBase
{
public:
    struct ModChoiceData
    {
        union
        {
            BGSMod::Attachment::Mod* pMod;
            TESBoundObject* pObj;
        };
        const BGSConstructibleObject* pRecipe;
        BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>* pRequiredItems;
        BSTArray<BSTTuple<BGSPerk*, unsigned int>, BSTArrayHeapAllocator> RequiredPerksA;
        unsigned char cRank;
        unsigned char Index;
        uint16_t unk032; uint32_t unk034;
    };

protected:
    virtual void OnHideMenu();
    virtual void UpdateMenu();
    virtual void BuildCanceled();

public:
    virtual void Call(const Scaleform::GFx::FunctionHandler::Params& arParams);
    virtual void BuildConfirmed(bool abIsBuildingNewItem) = 0;

protected:
    virtual bool GetWorkbenchHasInventory() const;
    virtual const ModChoiceData* QCurrentModChoiceData() const;
    virtual void ShowBuildFailureMessage();
    virtual bool TryCreate() = 0;

    int GetInventoryFilterFlag() const;

public:
    void ShutdownMenu();
    bool GenerateBestRecipe(BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>* apRecipeArray,
                            const BGSInventoryList& arInventory,
                            BSScrapArray<BSTTuple<TESBoundObject*, unsigned int> >& arRequiredItems);

    uint64_t spSharedContainerRef_m_pObject; uint64_t unk0E8; uint64_t unk0F0; uint64_t unk0F8; uint64_t unk100; uint64_t unk108;
    Inventory3DManager _3DModelManager;  // 110
    BGSInventoryList OptimizedAutoBuildInv;  // 250
    BSTArray<ModChoiceData, BSTArrayHeapAllocator> ModChoiceArray;  // 2D0
    unsigned int uiModChoiceIndex;      // 2E8
    unsigned int uiLastModChoiceIndex;  // 2EC
    bool bRepairing;                    // 2F0
    bool bQueueHide;                    // 2F1
    bool bHiding;                       // 2F2
    bool VATSWasEnabled;                // 2F3
    uint32_t unk2F4;
    NiPointer<TESObjectREFR> spWorkbenchRef;  // 2F8
    uint64_t spRecipeExtraDataList_pPtr; uint64_t unk308; uint64_t unk310; uint64_t unk318; uint64_t unk320; uint64_t unk328;
    uint32_t eHighlightMode; uint8_t unk334;
    bool bInitialized;                  // 335
    bool bSoundsQueued;                 // 336
    uint8_t unk337; uint64_t unk338;
};

enum EQUIP_TYPE
{
    ET_NONE = 0,
    ET_EQUIPPED = 1,
    ET_LEFT_HAND_EQUIP = 2,
    ET_RIGHT_HAND_EQUIP = 3,
    ET_BOTH_HAND_EQUIP = 4,
    ET_WILL_EQUIP_AGAIN = 5
};
class TESBoundObject;
class ExtraDataList;

namespace Scaleform
{
    namespace GFx
    {
        // src: PDB 1.10.155 (the CreateArray method; size)
        class Movie
        {
        public:
            void CreateArray(Value* apValue);

            uint64_t unk000; uint64_t unk008; uint64_t unk010; uint64_t unk018;
        };
    }
}

// src: PDB 1.10.155 (enumeration UI_MESSAGE_TYPE, the enumerators the code passes)
enum UI_MESSAGE_TYPE
{
    UIMT_UPDATE = 0,
    UIMT_SHOW = 1,
    UIMT_RESHOW = 2,
    UIMT_HIDE = 3,
    UIMT_FORCE_HIDE = 4
};

// src: PDB 1.10.155 (enumeration WARNING_TYPES, the enumerators up to the one the code passes)
enum WARNING_TYPES
{
    WARN_DEFAULT = 0,
    WARN_INGAME_MESSAGE = 0x1a,
};

class IMessageBoxCallback;

// src: PC_PDB_2019 0x1412ada10 (CreateOKMessage); src: PDB 1.10.155 (the method)
class MessageMenuManager
{
public:
    void CreateOKMessage(const char* apMessage, const char* apTitle, IMessageBoxCallback* apCallback, WARNING_TYPES aeWarning,
                         bool abShowCancel);

    uint64_t unk000; uint64_t unk008; uint64_t unk010; uint64_t unk018; uint64_t unk020; uint64_t unk028; uint64_t unk030; uint64_t unk038; uint64_t unk040; uint64_t CustomRendererName_pData;
};

// src: PDB 1.10.155 (the virtual slots)
class IMessageBoxCallback
{
public:
    virtual ~IMessageBoxCallback();
    virtual void operator()(char acButtonIndex) = 0;
};

// src: PC_PDB_2019 0x141b28970 (SetTextEntryMode); src: PDB 1.10.155 (the method)
class ControlMap
{
public:
    void SetTextEntryMode(bool abEnabled);

    uint64_t unk000; uint64_t unk008; uint64_t unk010; uint64_t unk018; uint64_t unk020; uint64_t unk028; uint64_t unk030; uint64_t unk038; uint64_t unk040; uint64_t CustomRendererName_pData; uint64_t unk050; uint64_t Conditions_pHead; uint64_t unk060; uint64_t unk068; uint64_t ShortName_StringData_pData; uint64_t unk078; uint64_t unk080; uint64_t unk088; uint64_t pButtonHintBar_mc__Myptr; uint64_t unk098; uint64_t unk0A0; uint64_t unk0A8; uint64_t CachedBackgroundFXInfosA_pBuffer; uint64_t unk0B8; uint64_t unk0C0; uint64_t unk0C8; uint64_t unk0D0; uint64_t unk0D8; uint64_t spSharedContainerRef_m_pObject; uint64_t unk0E8; uint64_t unk0F0; uint64_t unk0F8; uint64_t unk100; uint64_t unk108; uint64_t unk110; uint64_t unk118; uint64_t unk120; uint64_t unk128; uint64_t unk130; uint64_t unk138; uint64_t unk140;
};

// src: PC_PDB_2019 0x14204cb90 (AddMessage); src: PDB 1.10.155 (the method)
class UIMessageQueue
{
public:
    void AddMessage(const BSFixedString& arMenuName, UI_MESSAGE_TYPE aeType);

    uint64_t unk000; uint64_t unk008; uint64_t unk010; uint64_t unk018; uint64_t unk020; uint64_t unk028; uint64_t unk030; uint64_t unk038; uint64_t unk040; uint64_t CustomRendererName_pData; uint64_t unk050; uint64_t Conditions_pHead; uint64_t unk060; uint64_t unk068; uint64_t ShortName_StringData_pData; uint64_t unk078; uint64_t unk080; uint64_t unk088; uint64_t pButtonHintBar_mc__Myptr; uint64_t unk098; uint64_t unk0A0; uint64_t unk0A8; uint64_t CachedBackgroundFXInfosA_pBuffer; uint64_t unk0B8; uint64_t unk0C0; uint64_t unk0C8; uint64_t unk0D0; uint64_t unk0D8; uint64_t spSharedContainerRef_m_pObject; uint64_t unk0E8; uint64_t unk0F0; uint64_t unk0F8; uint64_t unk100; uint64_t unk108; uint64_t unk110; uint64_t unk118; uint64_t unk120; uint64_t unk128; uint64_t unk130; uint64_t unk138; uint64_t unk140; uint64_t unk148; uint64_t unk150; uint64_t pComponentDataA; uint64_t unk160; uint64_t unk168; uint64_t unk170; uint64_t unk178; uint64_t unk180; uint64_t unk188; uint64_t unk190; uint64_t unk198; uint64_t unk1A0; uint64_t unk1A8; uint64_t unk1B0; uint64_t unk1B8; uint64_t unk1C0; uint64_t unk1C8; uint64_t unk1D0; uint64_t unk1D8; uint64_t unk1E0; uint64_t unk1E8; uint64_t unk1F0; uint64_t unk1F8; uint64_t unk200; uint64_t unk208; uint64_t unk210; uint64_t unk218;
};

class BSInputDeviceManager;
class BSVirtualKeyboardDevice;

// src: PC_PDB_2019 0x141b2c000 (QVkeyboard); src: PDB 1.10.155 (the method)
class BSInputDeviceManager
{
public:
    BSVirtualKeyboardDevice* QVkeyboard();

    uint64_t unk000; uint64_t unk008; uint64_t unk010; uint64_t unk018; uint64_t unk020; uint64_t unk028; uint64_t unk030; uint64_t unk038; uint64_t unk040; uint64_t CustomRendererName_pData; uint64_t unk050; uint64_t Conditions_pHead; uint64_t unk060; uint64_t unk068; uint64_t ShortName_StringData_pData; uint64_t unk078; uint64_t unk080; uint64_t unk088; uint64_t pButtonHintBar_mc__Myptr; uint64_t unk098; uint64_t unk0A0; uint64_t unk0A8; uint64_t CachedBackgroundFXInfosA_pBuffer; uint64_t unk0B8; uint64_t unk0C0; uint64_t unk0C8; uint64_t unk0D0; uint64_t unk0D8; uint64_t spSharedContainerRef_m_pObject; uint64_t unk0E8; uint64_t unk0F0; uint64_t unk0F8;
};

// src: PDB 1.10.155 (the kbInfo struct, the members; the virtual slots the code uses)
class BSVirtualKeyboardDevice
{
public:
    struct kbInfo
    {
        const char* pDefault;                        // 0
        void (*pfCbDone)(void*, const char*);        // 8
        void (*pfCbUserCancel)(void*, const char*);  // 10
        void* pCbData;                              // 18
        unsigned int maxLen;                        // 20
        unsigned int vOffset;                       // 24
        bool LengthIndicatorVisibility;             // 28
        bool IsPasswordField;                       // 29
    };

    virtual void Initialize();
    virtual void Poll(float afTimeDelta);
    virtual void Shutdown();
    virtual bool IsConnected() const;
    virtual ~BSVirtualKeyboardDevice();
    virtual void ClearInputState();
    virtual void Start(const kbInfo* apInfo);
    virtual void Stop();
    virtual void UserCancelled();
};

class ExamineMenu;

// src: PDB 1.10.155 (class, nested types, the virtual slots)
class ExamineConfirmMenu
{
public:
    enum CONFIRM_TYPE
    {
    };

    struct InitData
    {
        virtual ~InitData();

        InitData(const char* apConfirmQuestion, const char* apButtonLabel, bool abHasCancelButton);

        BSFixedString ConfirmQuestion;   // 8
        BSFixedStringCS ButtonLabel;     // 10
        CONFIRM_TYPE ConfirmType;        // 18
        bool HasCancelButton;            // 1c
    };

    struct InitDataScrap : InitData
    {
        InitDataScrap(const char* apConfirmQuestion, const char* apButtonLabel, const char* apScrapSourceName,
                      const BSTArray<BSTTuple<TESBoundObject*, unsigned int>, BSTArrayHeapAllocator>& arScrapResults);

        BSFixedStringCS ScrapSourceName;  // 20
        BSTArray<BSTTuple<TESBoundObject*, unsigned int>, BSTArrayHeapAllocator> ScrapResultsA;  // 28
    };

    class ICallback
    {
    public:
        // Q14: the menu pointer is set by the base constructor, so it is stored before the derived vtable pointer
        ICallback(ExamineMenu* apMenu) : pThisMenu(apMenu) {}
        virtual ~ICallback();
        virtual void OnAccept() = 0;

        ExamineMenu* pThisMenu;  // 8
    };
};

// src: PDB 1.10.155 (the lambda type of this function: its captures and call operator)
class lambda_5ebabcdff3c73801d9e6f0f7cf481b40
{
public:
    int operator()(TESForm* apForm, unsigned int auiIndex) const;

    ExamineMenu* pThis;                // 0
    Scaleform::GFx::Value* pItemArray;  // 8
    unsigned int* pUICount;             // 10
    unsigned int* pTagResult;           // 18
};

// src: PC_PDB_2019 0x140b181b0, 0x140b1f9e0 and the callees' addresses; src: PDB 1.10.155 (base, members, enumeration,
// nested class, virtual slots 1 and 28 to 63)
class ExamineMenu : public WorkbenchMenuBase
{
public:
    virtual void Call(const Scaleform::GFx::FunctionHandler::Params& arParams);
    enum INSPECT_MODE_STATE
    {
        IMS_MOD_SLOT_SELECT = 0,
        IMS_SELECT_NEW_MOD = 1,
        IMS_INV_COMPONENT_SELECT = 2,
        IMS_ITEM_SELECT = 3,
        IMS_CONFIRM = 4
    };

    // src: PC_PDB_2019 0x140b21c70, 0x140b22470; src: PDB 1.10.155 (base, size)
    class FXExamineMenu : public BSGFxShaderFXTarget
    {
    public:
        FXExamineMenu(const Scaleform::GFx::Value& arMenuBase);

        void ShowFeaturedItemVaultBoy(const BSFixedStringCS& arSWFFile);

        uint64_t CachedBackgroundFXInfosA_pBuffer; uint64_t unk0B8; uint64_t unk0C0; uint64_t unk0C8; uint64_t unk0D0; uint64_t unk0D8; uint64_t spSharedContainerRef_m_pObject; uint64_t unk0E8; uint64_t unk0F0; uint64_t unk0F8; uint64_t unk100; uint64_t unk108; uint64_t unk110; uint64_t unk118; uint64_t unk120; uint64_t unk128; uint64_t unk130; uint64_t unk138; uint64_t unk140; uint64_t unk148; uint64_t unk150; uint64_t pComponentDataA; uint64_t unk160; uint64_t unk168; uint64_t unk170; uint64_t unk178; uint64_t unk180; uint64_t unk188; uint64_t unk190; uint64_t unk198; uint64_t unk1A0; uint64_t unk1A8; uint64_t unk1B0; uint64_t unk1B8; uint64_t unk1C0; uint64_t unk1C8; uint64_t unk1D0; uint64_t unk1D8; uint64_t unk1E0; uint64_t unk1E8; uint64_t unk1F0; uint64_t unk1F8; uint64_t unk200; uint64_t unk208; uint64_t unk210; uint64_t unk218; uint64_t unk220; uint64_t unk228; uint64_t unk230; uint64_t unk238; uint64_t unk240; uint64_t unk248; uint64_t unk250; uint64_t unk258; uint64_t unk260; uint64_t unk268; uint64_t unk270; uint64_t unk278; uint64_t unk280; uint64_t unk288; uint64_t unk290; uint64_t unk298; uint64_t unk2A0; uint64_t unk2A8; uint64_t unk2B0; uint64_t unk2B8; uint64_t unk2C0; uint64_t unk2C8; uint64_t unk2D0; uint64_t unk2D8; uint64_t unk2E0; uint64_t unk2E8; uint64_t unk2F0; uint64_t unk2F8; uint64_t spRecipeExtraDataList_pPtr; uint64_t unk308; uint64_t unk310; uint64_t unk318; uint64_t unk320; uint64_t unk328; uint64_t eHighlightMode; uint64_t unk338; uint64_t ComponentFunctor_Components_pBuffer; uint64_t unk348; uint64_t unk350; uint64_t unk358; uint64_t unk360; uint64_t unk368; uint64_t unk370; uint64_t unk378; uint64_t unk380; uint64_t unk388; uint64_t unk390; uint64_t unk398; uint64_t unk3A0; uint64_t unk3A8; uint64_t unk3B0; uint64_t unk3B8; uint64_t unk3C0; uint64_t unk3C8; uint64_t unk3D0; uint64_t unk3D8; uint64_t unk3E0; uint64_t unk3E8; uint64_t unk3F0; uint64_t unk3F8; uint64_t unk400; uint64_t unk408; uint64_t unk410; uint64_t unk418; uint64_t unk420; uint64_t unk428; uint64_t unk430; uint64_t unk438; uint64_t SlotObjects_pBuffer; uint64_t unk448; uint64_t unk450; uint64_t unk458; uint64_t unk460; uint64_t unk468; uint64_t unk470; uint64_t unk478; uint64_t unk480; uint64_t unk488; uint64_t unk490; uint64_t unk498; uint64_t unk4A0; uint64_t unk4A8; uint64_t unk4B0; uint64_t unk4B8; uint64_t unk4C0; uint64_t unk4C8; uint64_t unk4D0; uint64_t unk4D8; uint64_t unk4E0; uint64_t unk4E8; uint64_t unk4F0; uint64_t unk4F8; uint64_t unk500; uint64_t unk508; uint64_t unk510; uint64_t unk518; uint64_t unk520; uint64_t unk528; uint64_t unk530; uint64_t unk538; uint64_t unk540; uint64_t unk548; uint64_t unk550; uint64_t unk558; uint64_t unk560; uint64_t unk568; uint64_t unk570; uint64_t unk578; uint64_t unk580; uint64_t unk588; uint64_t unk590; uint64_t unk598; uint64_t unk5A0; uint64_t unk5A8; uint64_t unk5B0; uint64_t unk5B8; uint64_t unk5C0; uint64_t unk5C8; uint64_t unk5D0; uint64_t unk5D8; uint64_t unk5E0; uint64_t unk5E8; uint64_t unk5F0; uint64_t unk5F8; uint64_t unk600; uint64_t unk608; uint64_t unk610; uint64_t unk618; uint64_t unk620; uint64_t unk628; uint64_t unk630; uint64_t unk638; uint64_t unk640; uint64_t unk648; uint64_t unk650; uint64_t unk658; uint64_t unk660; uint64_t unk668; uint64_t unk670; uint64_t unk678; uint64_t unk680; uint64_t unk688; uint64_t unk690; uint64_t unk698; uint64_t unk6A0; uint64_t unk6A8; uint64_t unk6B0; uint64_t unk6B8; uint64_t unk6C0; uint64_t unk6C8; uint64_t unk6D0; uint64_t unk6D8; uint64_t unk6E0; uint64_t unk6E8; uint64_t unk6F0; uint64_t unk6F8; uint64_t unk700; uint64_t unk708; uint64_t unk710; uint64_t unk718; uint64_t unk720; uint64_t unk728; uint64_t unk730; uint64_t unk738; uint64_t unk740; uint64_t unk748; uint64_t unk750; uint64_t unk758; uint64_t unk760; uint64_t unk768; uint64_t unk770; uint64_t unk778; uint64_t unk780; uint64_t unk788; uint64_t unk790; uint64_t unk798; uint64_t unk7A0; uint64_t unk7A8; uint64_t unk7B0; uint64_t unk7B8; uint64_t unk7C0; uint64_t unk7C8; uint64_t unk7D0; uint64_t unk7D8; uint64_t unk7E0; uint64_t unk7E8; uint64_t unk7F0; uint64_t unk7F8; uint64_t unk800; uint64_t unk808; uint64_t unk810; uint64_t unk818; uint64_t unk820; uint64_t unk828; uint64_t unk830; uint64_t unk838; uint64_t unk840; uint64_t unk848; uint64_t unk850; uint64_t unk858; uint64_t unk860; uint64_t unk868; uint64_t unk870; uint64_t unk878; uint64_t unk880; uint64_t unk888; uint64_t unk890; uint64_t unk898; uint64_t unk8A0; uint64_t unk8A8; uint64_t unk8B0; uint64_t unk8B8; uint64_t unk8C0; uint64_t unk8C8; uint64_t unk8D0; uint64_t unk8D8; uint64_t unk8E0; uint64_t unk8E8; uint64_t unk8F0; uint64_t unk8F8; uint64_t unk900; uint64_t unk908; uint64_t unk910; uint64_t unk918; uint64_t unk920; uint64_t unk928;
    };

    virtual EQUIP_TYPE GetInventoryEntryEquipState(const InventoryUserUIInterfaceEntry& arEntry) const;

protected:
    virtual void ShowCurrent3D();
    virtual TESBoundObject* GetCurrentObj();
    virtual void FindWeaponMods(TESBoundObject* apObject, Scaleform::GFx::Value& arList);
    virtual void BuildPossibleModList(TESBoundObject* apObject);
    virtual void SwitchMod(int aiIndex, Scaleform::GFx::Value& arList);
    virtual void NextItemPart();
    virtual void PreviousItemPart();
    virtual void AttachModToPreview(bool abForce);
    virtual BGSObjectInstanceExtra* GetInitialObjectInstanceExtra();
    virtual BGSObjectInstanceExtra* GetObjectInstanceExtra();
    virtual const ExtraDataList* GetItemExtraDataList();
    virtual void HighlightWeaponPart();
    virtual void ResetHighlight();
    virtual void CreateModdedInventoryItem();
    virtual void RevertToInventoryItem();
    virtual const char* GetCurrentName();
    virtual void RenameCurrent(const char* apName);
    virtual void UpdateItemCard(bool abCompare);
    virtual void UpdateItemList(int aiIndexToSelect);
    virtual const char* GetBuildConfirmButtonLabel() const;
    virtual void GetBuildConfirmQuestion(char* apBuffer, unsigned int auiBufferSize) const;
    virtual bool GetCanRepairSelectedItem();
    virtual NiAVObject* GetCurrent3D() const;
    virtual bool GetCurrent3DLoaded() const;
    virtual bool GetIsValidInventoryItem(const BGSInventoryItem& arItem, unsigned int auiStackID) const;
    virtual const char* GetMenuName() const;
    virtual void OnSwitchBaseItem();
    virtual void PopulateInventoryItemObj(BSPointerHandle<TESObjectREFR> ahRef, const InventoryUserUIInterfaceEntry& arEntry,
                                          Scaleform::GFx::Value& arObject);
    virtual void RegisterMenuComponents(const Scaleform::GFx::FunctionHandler::Params& arParams);
    virtual void RepairSelectedItem();
    virtual void SetFilter();
    virtual void SetMouseRotation(bool abRotation);
    virtual void ToggleItemEquipped();
    virtual void UpdateModSlotList();
    virtual void UpdateModChoiceList();

    void SetInspectModeState(INSPECT_MODE_STATE aeState);
    void UpdateItemSelectList();
    void ItemSelect(const Scaleform::GFx::FunctionHandler::Params& arParams);
    int GetSelectedIndex() const;
    bool CheckRequirements(const ModChoiceData& arModChoice, bool abCheckRank);
    void ShowConfirmMenu(ExamineConfirmMenu::InitData* apInitData, ExamineConfirmMenu::ICallback* apCallback);
    BGSInventoryItem* GetModdedInventoryItem();
    void BuildWeaponScrappingArray();
    void VerifyComponents(const Scaleform::GFx::FunctionHandler::Params& arParams);
    unsigned int ShouldShowTagForSearchButton();

public:
    void UpdateRequiredPartsList();
    static void VirtualKeyboardDone(void* apData, const char* apText);

    uint64_t ComponentFunctor_Components_pBuffer; uint64_t unk348; uint64_t unk350; uint64_t unk358; uint64_t unk360;
    INSPECT_MODE_STATE eInspectModeState;  // 368
    BSPointerHandle<TESObjectREFR> InventorySource;  // 36C
    InventoryUserUIInterface InvInterface;  // 370
    InventoryInterface::Handle hModItem;  // 3F0
    unsigned int ModStack;  // 3F4
    uint64_t unk3F8; uint64_t unk400; uint64_t unk408; uint64_t unk410; uint64_t unk418; uint64_t unk420;
    BSTArray<BSTTuple<TESBoundObject*, unsigned int>, BSTArrayHeapAllocator> ScrappingArrayA;  // 428
    uint64_t SlotObjects_pBuffer; uint64_t unk448; uint64_t unk450; uint64_t unk458; uint64_t unk460;
    Scaleform::GFx::Value ButtonAnimBase;  // 468
    Scaleform::GFx::Value ItemList;  // 488
    Scaleform::GFx::Value ItemNameTextField;  // 4A8
    Scaleform::GFx::Value ItemInfoList;  // 4C8
    Scaleform::GFx::Value ModChoiceList;  // 4E8
    Scaleform::GFx::Value ModSlotList;  // 508
    Scaleform::GFx::Value CurrentModsList;  // 528
    BGSInventoryItem ModdedInventoryItem;  // 548
    bool bQueueItemHighlight;  // 558
    uint8_t unk559; uint16_t unk55A;
    float ZoomDistance;  // 55C
    uint64_t unk560; uint64_t unk568; uint64_t unk570; uint64_t unk578; uint64_t unk580; uint64_t unk588; uint64_t unk590;
    const BGSMod::Attachment::Mod* pNullMod;  // 598
    Scaleform::GFx::Value RequirementsList;  // 5A0
    Scaleform::GFx::Value ItemSelectList;  // 5C0
    const BGSKeyword* pKeyword;  // 5E0
    bool bQueueChangeCameraPosition;  // 5E8
    bool bReturnToInspect;  // 5E9
    bool bHighlightStoredItem;  // 5EA
    bool bTextEntry;  // 5EB
    bool bVirtualKeyboardPendingEvt;  // 5EC
    bool InspectMode;  // 5ED
    bool InspectingSingleItem;  // 5EE
    bool InspectingFeaturedItem;  // 5EF
    bool ShowFeaturedItemMessage;  // 5F0
    char renameItemTo[260];  // 5F1
    char renameItemCancelState[260];  // 6F5
    uint8_t unk7F9; uint16_t unk7FA; uint32_t unk7FC; uint64_t unk800; uint64_t unk808;
};
namespace
{
    // src: PDB 1.10.155 (class ExitCallback: the callback of the exit confirmation)
    class ExitCallback : public ExamineConfirmMenu::ICallback
    {
    public:
        ExitCallback(ExamineMenu* apMenu) : ICallback(apMenu) {}

        virtual void OnAccept();
    };

    // src: PDB 1.10.155 (class ScrapItemCallback: the callback of the scrap confirmation)
    class ScrapItemCallback : public ExamineConfirmMenu::ICallback
    {
    public:
        ScrapItemCallback(ExamineMenu* apMenu, int aiSelectedIndex) : ICallback(apMenu)
        {
            iSelectedIndex = aiSelectedIndex;
        }

        virtual void OnAccept();

        int iSelectedIndex;  // 10
    };
}

// src: PC_PDB_2019 (the addresses); src: PDB 1.10.155 (what each holds; the shared map names none of them)
extern BGSInventoryInterface* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;
extern ControlMap* BSTSingletonSDMBase_pinstanceS_ControlMap;
extern UIMessageQueue* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
extern BSInputDeviceManager* BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager;
// Q14: the string value of a game setting, read through an accessor (the shared Setting.h has only Float()); the call
// form decides that the value is read before the other arguments' calls
inline const char* SettingString(const Setting& arSetting) { return arSetting.uValue.str; }
extern SettingT<GameSettingCollection> sExitWorkbenchMenu;
extern SettingT<GameSettingCollection> sScrapItem;
extern SettingT<GameSettingCollection> sModMenuCannotBuild;
extern const char str_empty[];
extern SettingT<GameSettingCollection> sCannotScrap;
extern MessageMenuManager* BSTSingletonSDMBase_pinstanceS_MessageMenuManager;
extern void ExamineMenu_VirtualKeyboardUserCancelled(void*, const char*);  // ExamineMenu::VirtualKeyboardUserCancelled
extern float fInspectModeZoomDelta_uValue_str;
extern float appTimer_fDelta;
extern float fInspectModePCControlsZoomMultiplier_uValue_str;
extern float fInspectModeMinZoomDistance_uValue_str;
extern float fInspectModeMaxZoomDistance_uValue_str;

// src: PC_PDB_2019 0x140b181b0
void ExamineMenu::Call(const Scaleform::GFx::FunctionHandler::Params& arParams)
{
    switch ((int)(intptr_t)arParams.pUserData)
    {
    case 0:
        if (arParams.ArgCount == 12)
        {
            if (InspectMode)
                MenuObj.Invoke("StartInspectMode");
            RegisterMenuComponents(arParams);
            return;
        }
        break;
    case 12:
    {
        Scaleform::GFx::Value resetRotation;
        Scaleform::GFx::Value reshow;
        Scaleform::GFx::Value isCookingMenu;
        MenuObj.GetMember("resetItemRotation", &resetRotation);
        MenuObj.GetMember("shouldReshow", &reshow);
        MenuObj.GetMember("isCookingMenu", &isCookingMenu);
        if (!resetRotation.GetBool() && !isCookingMenu.GetBool())
            _3DModelManager.StoreModelPosition();
        if (reshow.GetBool())
            ShowCurrent3D();
        UpdateItemCard(true);
        return;
    }
    case 13:
        UpdateModChoiceList();
        return;
    case 14:
        if (arParams.ArgCount == 2)
        {
            SwitchMod(arParams.pArgs[0].GetInt(), arParams.pArgs[1]);
            UpdateRequiredPartsList();
            UpdateItemCard(true);
            return;
        }
        break;
    case 15:
        if (arParams.ArgCount == 5)
            ItemSelect(arParams);
        return;
    case 16:
    {
        Scaleform::GFx::Value args[1];
        Scaleform::GFx::Value selectedIndex;
        RequirementsList.GetMember("selectedIndex", &selectedIndex);
        args[0].SetInt(selectedIndex.GetInt() >= 0 ? selectedIndex.GetInt() : 0);
        ItemSelectList.Invoke("SetFilter", 0, args, 1);
        return;
    }
    case 17:
        SetInspectModeState(IMS_ITEM_SELECT);
        return;
    case 10:
        UpdateItemSelectList();
        return;
    case 19:
        RevertToInventoryItem();
        ShowCurrent3D();
        return;
    case 20:
        if (QCurrentModChoiceData())
            *arParams.pRetVal = CheckRequirements(*QCurrentModChoiceData(), arParams.pArgs[0].GetBool());
        return;
    case 21:
        *arParams.pRetVal =  pNullMod != 0 ;
        return;
    case 22:
        UpdateRequiredPartsList();
        return;
    case 23:
    {
        bool bShowScrapButton = true;
         const BGSInventoryItem* pItem = BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface->RequestInventoryItem(InvInterface.GetEntry(GetSelectedIndex()).hInvHandle);
        if (pItem)
            bShowScrapButton = pItem->pObject && pItem->pObject->GetPlayable(0);
        MenuObj.SetMember("showScrapButton", bShowScrapButton);
        CreateModdedInventoryItem();
        ShowCurrent3D();
        OnSwitchBaseItem();
        return;
    }
    case 6:
        if (!bInitialized)
            break;
        if (InspectMode)
        {
            ShutdownMenu();
            BSFixedString cmenuName(GetMenuName());
            BSTSingletonSDMBase_pinstanceS_UIMessageQueue->AddMessage(cmenuName, UIMT_HIDE);
            return;
        }
        if (bQueueHide || bHiding)
            return;
        ShowConfirmMenu(new ExamineConfirmMenu::InitData(SettingString(sExitWorkbenchMenu), "$EXIT", true), new ExitCallback(this));
        return;
    case 24:
    {
        unsigned int tagResult = ShouldShowTagForSearchButton();
        if (tagResult && QCurrentModChoiceData() && QCurrentModChoiceData()->pRecipe &&
            QCurrentModChoiceData()->pRecipe->pRequiredItemA)
        {
            if (uiModChoiceIndex < ModChoiceArray.size && ModChoiceArray[uiModChoiceIndex].pRecipe)
            {
                BSScrapArray<BSTTuple<TESBoundObject*, unsigned int> > requiredItems;
                GenerateBestRecipe(ModChoiceArray[uiModChoiceIndex].pRequiredItems, OptimizedAutoBuildInv, requiredItems);
                // Q14: the counter is declared before the array value (its zero is stored first)
                unsigned int uicount = 0;
                Scaleform::GFx::Value itemArray;
                pUIMovie->CreateArray(&itemArray);
                lambda_5ebabcdff3c73801d9e6f0f7cf481b40 lambda = { this, &itemArray, &uicount, &tagResult };
                BGSTypedFormValuePair::ForEachPair(lambda, ModChoiceArray[uiModChoiceIndex].pRequiredItems);
            }
            *arParams.pRetVal = true;
            UpdateRequiredPartsList();
        }
        else
        {
            *arParams.pRetVal = false;
        }
         break;
    }
    case 25:
        *arParams.pRetVal = ShouldShowTagForSearchButton() != 0;
        break;
    case 18:
        if (!InspectMode && !bQueueHide && !bHiding)
        {
            InventoryUserUIInterfaceEntry& entry = InvInterface.GetEntry(GetSelectedIndex());
            if (bTextEntry)
            {
                // Q14: the argument string is tested through one read (null test and first character)
                const char* pNewName;
                if (arParams.ArgCount > 0 && arParams.pArgs[0].IsString() && (pNewName = arParams.pArgs[0].GetString()) != 0 && *pNewName)
                {
                    const size_t uiLength = strlen(arParams.pArgs[0].GetString());
                    MemoryManager::AutoScrapBuffer nameBuf(uiLength + 1, 8);
                    char* pSource = static_cast<char*>(nameBuf.pPtr);
                    strcpy_s(pSource, uiLength + 1, arParams.pArgs[0].GetString());
                    MemoryManager::AutoScrapBuffer cleanedNameBuf(uiLength + 1, 8);
                    // Q14: the cleaned text is written back into the first buffer, as the game does
                    char* pDest = static_cast<char*>(nameBuf.pPtr);
                     bool bInTag = false;
                    unsigned int uiDest = 0;
                    for (unsigned int i = 0; i < uiLength; ++i)
                    {
                        if (bInTag)
                        {
                            if (pSource[i] == '>')
                                bInTag = false;
                        }
                        else if (pSource[i] == '<')
                        {
                            bInTag = true;
                        }
                        else
                        {
                            pDest[uiDest] = pSource[i];
                            ++uiDest;
                        }
                    }
                    pDest[uiDest] = 0;
                    if (pDest && *pDest)
                        RenameCurrent(pDest);
                }
                bTextEntry = false;
                BSTSingletonSDMBase_pinstanceS_ControlMap->SetTextEntryMode(false);
                hModItem = entry.hInvHandle.uiID;
                ModStack = entry.usStackIndexA[0];
                UpdateItemList(0);
                break;
            }
            bTextEntry = true;
            BSTSingletonSDMBase_pinstanceS_ControlMap->SetTextEntryMode(true);
            memset(renameItemCancelState, 0, sizeof(renameItemCancelState));
            Scaleform::GFx::Value currentText;
            ItemNameTextField.GetMember("text", &currentText);
            strcpy_s(renameItemCancelState, sizeof(renameItemCancelState), currentText.GetString());
            BSVirtualKeyboardDevice::kbInfo info;
            info.pDefault = 0;
            info.pfCbDone = 0;
            info.pfCbUserCancel = 0;
            info.maxLen = 0x40;
            info.vOffset = 0;
            info.LengthIndicatorVisibility = false;
            info.IsPasswordField = false;
            // Q14: the callback data is assigned after the flags, as the game stores it
            info.pCbData = this;
            info.pDefault = GetCurrentName();
            info.LengthIndicatorVisibility = true;
            info.pfCbDone = VirtualKeyboardDone;
            info.pfCbUserCancel = ExamineMenu_VirtualKeyboardUserCancelled;
            BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager->QVkeyboard()->Start(&info);
            break;
        }
        break;
    case 26:
        ToggleItemEquipped();
        break;
    case 27:
        RepairSelectedItem();
        break;
    case 28:
        *arParams.pRetVal = GetCanRepairSelectedItem();
        break;
    case 29:
    {
        InventoryUserUIInterfaceEntry& entry = InvInterface.GetEntry(GetSelectedIndex());
        *arParams.pRetVal = GetInventoryEntryEquipState(entry) == ET_EQUIPPED;
        break;
    }
    case 30:
    {
        BGSKeywordForm* pKeywordForm = BGSKeywordForm::GetFormAsKeywordForm(ModdedInventoryItem.pObject);
        if (pKeywordForm && pKeywordForm->HasKeyword(static_cast<BGSKeyword*>(UnscrappableObject_DO.QForm()), ModdedInventoryItem.GetInstanceData(0)))
        {
            SendHUDMessage::ShowHUDMessage(SettingString(sCannotScrap), 0, true, true);
            break;
        }
        if (GetModdedInventoryItem())
        {
            BuildWeaponScrappingArray();
            ScrapItemCallback* pCallback = new ScrapItemCallback(this, GetSelectedIndex());
            ExamineConfirmMenu::InitDataScrap* pInitData =
                new ExamineConfirmMenu::InitDataScrap(SettingString(sScrapItem), "$SCRAP", GetModdedInventoryItem()->GetDisplayFullName(0), ScrappingArrayA);
            ShowConfirmMenu(pInitData, pCallback);
        }
        break;
    }
    case 31:
        VerifyComponents(arParams);
        break;
    case 32:
        BSTSingletonSDMBase_pinstanceS_MessageMenuManager->CreateOKMessage(str_empty, SettingString(sModMenuCannotBuild), 0, WARN_INGAME_MESSAGE, false);
        UIUtils::PlayMenuSound("UIMenuCancel");
        break;
    case 33:
        SetMouseRotation(true);
        break;
    case 34:
        SetMouseRotation(false);
        break;
    case 35:
        ResetHighlight();
        break;
    case 36:
    {
        float fZoom = ZoomDistance - appTimer_fDelta * fInspectModeZoomDelta_uValue_str * fInspectModePCControlsZoomMultiplier_uValue_str;
        float fMin = fInspectModeMinZoomDistance_uValue_str * _3DModelManager.MaxZoomModifier;
         fZoom = fZoom > fMin ? fZoom : fMin;
        _3DModelManager.Zoom(fZoom - ZoomDistance);
        ZoomDistance = fZoom;
        break;
    }
    case 37:
    {
        float fZoom = ZoomDistance + appTimer_fDelta * fInspectModeZoomDelta_uValue_str * fInspectModePCControlsZoomMultiplier_uValue_str;
        float fMax = -(fInspectModeMaxZoomDistance_uValue_str * _3DModelManager.MinZoomModifier);
         fZoom = fZoom >= fMax ? fMax : fZoom;
        _3DModelManager.Zoom(fZoom - ZoomDistance);
        ZoomDistance = fZoom;
        break;
    }
    }

    WorkbenchMenuBase::Call(arParams);
}
}   // namespace ns_ExamineMenu_Call
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140b195d0  game/interface/menus/ExamineMenu.cpp:2378
namespace ns_ExamineMenu_UpdateRequiredPartsList {
namespace Scaleform {
namespace GFx {
// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        bool BValue;
        const char* pString;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        unsigned int GetArraySize(void* data) const;
        bool PushBack(void* data, const Value& value);
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }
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
    unsigned int GetArraySize() const { return pObjectInterface->GetArraySize(mValue.pData); }
    bool PushBack(const Value& value) { return pObjectInterface->PushBack(mValue.pData, value); }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

// A Scaleform movie.  src: PC_PDB_2019 (class name)
class Movie {
public:
    // src: PC_PDB_2019 (bound name)
    void CreateArray(Value* value);
    // Scaleform::GFx::Movie::CreateObject  // src: PC_PDB_2019 0x1420ff480 (the shared symbol map does not bind its
    // decorated name)
    void CreateObject(Value* value, const char* className, const Value* args, unsigned int argCount);
};
}  // namespace GFx
}  // namespace Scaleform

// The text shown when a modification needs no parts.  src: reasoned
extern const char* sModMenuNone_uValue_str;

// The Scaleform callback side of a menu.  src: PC_PDB_2019 (class name and virtual order)
class SWFToCodeFunctionHandler {
public:
    virtual ~SWFToCodeFunctionHandler();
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
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
};

// A menu.  src: PC_PDB_2019 (class name)
class IMenu : public SWFToCodeFunctionHandler {
public:
    uint8_t pad08[0x18];
    Scaleform::GFx::Value menuObj;               // +20
    Scaleform::GFx::Movie* uiMovie;              // +40
};

// The base of the crafting menus.  src: PC_PDB_2019 (class name); layout src: reasoned
class WorkbenchMenuBase : public IMenu {
public:
    // One possible modification.  src: PC_PDB_2019 (class name); layout src: reasoned (0x38 bytes)
    struct ModChoiceData {
        uint8_t pad00[0x38];
    };

    // The selected modification, if any.  src: reasoned
    virtual ModChoiceData* GetCurrentModChoiceData();

    uint8_t pad48[0x288];
    struct {
        ModChoiceData* data;
        uint32_t capacity;
        uint32_t pad0C;
        uint32_t size;
    } modChoiceArray;                            // +2D0
    uint32_t modChoiceIndex;                     // +2E8
};

// The menu that examines and modifies an item.  src: PC_PDB_2019 (class name)
class ExamineMenu : public WorkbenchMenuBase {
public:
    // src: PC_PDB_2019 (bound names)
    void UpdateRequiredPartsList();
    unsigned int CreateAutoBuildArray(Scaleform::GFx::Value& entryList);

    uint8_t pad2F0[0x2b0];
    Scaleform::GFx::Value RequirementsList;      // +5A0  src: PC_PDB_2019 (field name)
};

// Fills the list of parts the selected modification needs; when it needs none, the list shows one line of text
// instead. The list is sorted by its text.
// src: PC_PDB_2019 0x140b195d0
void ExamineMenu::UpdateRequiredPartsList()
{
    Scaleform::GFx::Value tmpArray;
    uiMovie->CreateArray(&tmpArray);
    if (GetCurrentModChoiceData()) {
        CreateAutoBuildArray(tmpArray);
        if (tmpArray.GetArraySize() == 0) {
            Scaleform::GFx::Value itemInfo;
            uiMovie->CreateObject(&itemInfo, 0, 0, 0);
            Scaleform::GFx::Value tmpVal(sModMenuNone_uValue_str);
            itemInfo.SetMember("text", tmpVal);
            itemInfo.SetMember("isPerk", Scaleform::GFx::Value(true));
            itemInfo.SetMember("hasPerk", Scaleform::GFx::Value(true));
            tmpArray.PushBack(itemInfo);
        }
    }
    RequirementsList.SetMember("sort", Scaleform::GFx::Value("text"));
    RequirementsList.SetMember("entryList", tmpArray);
}
}   // namespace ns_ExamineMenu_UpdateRequiredPartsList

// @f4 0x140b19a90  game/interface/menus/ExamineMenu.cpp:1410
namespace ns_ExamineMenu_ShowInspectMenu {
// src: PC_PDB_2019 0x140b19a90

struct Source {
    uint32_t formId;
};

struct Local {
    uint64_t unk00;
    uint64_t unk08;
};

struct Global {
    uint8_t unk00[0x1bc];
    uint32_t id;
    uint32_t value;
};

struct Object {
    uint32_t unk00;
    uint32_t formId;
    uint32_t handle;
    uint8_t unk0c[0xc];
    uint32_t value;
    uint8_t flag1;
    uint8_t flag2;
    uint8_t flag3;
    uint8_t flag4;
};

extern void* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern Global* BSTSingletonSDMBase_pinstanceS_PipboyManager;
extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern __declspec(thread) uint32_t etMemContextS;

void* InterfaceStrings_QPipboyMenu();
bool UI_GetMenuOpen_BSFixedString(void* manager, void* handle);
void* InventoryInterface_Handle_ctor_BGSInventoryInterface(Local* local, void* params);
void InventoryInterface_Handle_operator_assign(uint32_t* dest, void* src);
void InventoryInterface_Handle_dtor(void* item);
void PipboyManager_LowerPipboy(void* global, int value);
void MemoryManager_UpdateInitState(MemoryManager* heap, int* state);
Object* WorkbenchMenuBase_InitParams_ctor(void* memory);
void* InterfaceStrings_QExamineMenu();
void BSUIMessageData_SendUIPtrMessage(void* context, int flags, Object* object);

struct Scope {
    uint32_t saved;
    explicit Scope(uint32_t c) { saved = etMemContextS; etMemContextS = c; }
    ~Scope() { etMemContextS = saved; }
};

void ExamineMenu_ShowInspectMenu(Source* ahOwner, void* ahItem, uint32_t aStackID,
                   bool aSingleItemOnly, bool aForFeaturedItem, bool aShowFeaturedItemMessage)
{
    Scope scope(0x42);
    void* manager = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
    void* handle = InterfaceStrings_QPipboyMenu();
    if (UI_GetMenuOpen_BSFixedString(manager, handle)) {
        Global* global = BSTSingletonSDMBase_pinstanceS_PipboyManager;
        Local local;
        void* item = InventoryInterface_Handle_ctor_BGSInventoryInterface(&local, ahItem);
        InventoryInterface_Handle_operator_assign(&global->id, item);
        global->value = aStackID;
        InventoryInterface_Handle_dtor(item);
        PipboyManager_LowerPipboy(BSTSingletonSDMBase_pinstanceS_PipboyManager, 3);
    } else {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        void* memory = MemoryManager_Instance_cbuffer.Allocate(0x28, 0, false);
        Object* object = memory ? WorkbenchMenuBase_InitParams_ctor(memory) : 0;
        object->formId = ahOwner->formId;
        InventoryInterface_Handle_operator_assign((uint32_t*)&object->handle, ahItem);
        object->flag3 = aForFeaturedItem;
        object->value = aStackID;
        object->flag1 = 1;
        object->flag2 = aSingleItemOnly;
        object->flag4 = aShowFeaturedItemMessage;
        void* context = InterfaceStrings_QExamineMenu();
        BSUIMessageData_SendUIPtrMessage(context, UIMT_SHOW, object);
    }
}
}   // namespace ns_ExamineMenu_ShowInspectMenu

// @f4 0x140b1a7b0  game/interface/menus/ExamineMenu.cpp:4364
namespace ns_ExamineMenu_ProcessMessage {
namespace Scaleform {
namespace GFx {
// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_TypeMask = 0x8f,
    };
    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        void ObjectRelease(Value* value, void* data);
    };

    Value(const char* value) : pObjectInterface(0), Type(VT_String) { mValue.pString = value; }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    union ValueUnion {
        const char* pString;
        void* pData;
    } mValue;
    void* DataAux;
};
}  // namespace GFx
}  // namespace Scaleform

// What a UI message asks of a menu.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum UI_MESSAGE_TYPE {
    kMessage_Show = 1,
};

// What a menu did with a message.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum UI_MESSAGE_RESULTS {
    kMessageResult_PassOn = 2,
};


// A message to a menu.  src: PC_PDB_2019 (class name and layout)
class UIMessage {
public:
    virtual ~UIMessage();
    virtual void Unknown08();
    // The message's data, if any.  src: PC_PDB_2019 (bound name)
    virtual IUIMessageData* QData();

    BSFixedString Menu;           // +08
    UI_MESSAGE_TYPE eType;        // +10
};


// The handle bits of a reference.  src: PC_PDB_2019 (class name)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    unsigned int iHandle;
};

// A handle to one kind of object.  src: PC_PDB_2019 (class name)
template <class T, class Untyped = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Untyped {
public:
    BSPointerHandle(const BSPointerHandle& other) { iHandle = other.iHandle; }
};

// A placed object.  src: PC_PDB_2019 (class name)
class TESObjectREFR {
public:
    // src: PC_PDB_2019 (bound name)
    BSPointerHandle<TESObjectREFR> GetHandle();
};
// The player.  src: reasoned
extern TESObjectREFR* pPlayer_2;

// The game's inventory lists.  src: PC_PDB_2019 (namespace name)
namespace InventoryInterface {
    // An item in the inventory lists.  src: PC_PDB_2019 (class name); layout src: reasoned (4 bytes)
    class Handle {
    public:
        // src: PC_PDB_2019 (bound name)
        Handle& operator=(const unsigned int& id);
        unsigned int id;
    };
}
// The id of no item.  src: reasoned
extern const unsigned int InventoryInterface_Handle_INVALID_HANDLE;

// What the examine menu is opened on.  src: reasoned (the fields the menu reads)
struct ExamineMenuInitData {
    uint32_t unknown00;
    BSPointerHandle<TESObjectREFR> inventorySource;   // +04
    unsigned int modItem;                             // +08
    uint8_t pad0C[0xc];
    unsigned int modStack;                            // +18
    bool inspectMode;                                 // +1C
    bool inspectingSingleItem;                        // +1D
    bool inspectingFeaturedItem;                      // +1E
    bool showFeaturedItemMessage;                     // +1F
};

// The examine menu's message data.  src: reasoned (the start data at +28)
class ExamineMenuMessageData : public IUIMessageData {
public:
    uint8_t pad18[0x10];
    ExamineMenuInitData* initData;               // +28
};

// The game's language.  src: PC_PDB_2019 (bound name)
extern SettingT<INISettingCollection> sLanguage;

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for its lifetime.  src: reasoned
class MemoryContextScope {
public:
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// The Scaleform callback side of a menu.  src: PC_PDB_2019 (class name and virtual order)
class SWFToCodeFunctionHandler {
public:
    virtual ~SWFToCodeFunctionHandler();
    virtual void Call(void* params);
    virtual void MapCodeObjectFunctions();
};

// A menu.  src: PC_PDB_2019 (class name and virtual order); layout src: reasoned (the movie object at +20, the flags
// at +58)
class IMenu : public SWFToCodeFunctionHandler {
public:
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& arMessage);
    uint8_t pad08[0x18];
    Scaleform::GFx::Value menuObj;   // +20
    uint8_t pad40[0x18];
    unsigned int menuFlags;          // +58
    uint8_t pad5C[0x84];
};

// The base of the game's menus.  src: PC_PDB_2019 (class name)
class GameMenuBase : public IMenu {
};

// The base of the crafting menus.  src: PC_PDB_2019 (class name); layout src: reasoned (two flags the examine menu
// reads)
class WorkbenchMenuBase : public GameMenuBase {
public:
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& arMessage);

    uint8_t padE0[0x211];
    bool bQueueHide;                             // +2F1
    bool bHiding;                             // +2F2
    uint8_t pad2F3[0x4d];
};

// The menu that examines and modifies an item.  src: PC_PDB_2019 (class name and layout)
class ExamineMenu : public WorkbenchMenuBase {
public:
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& arMessage);

    uint8_t pad340[0x2c];
    BSPointerHandle<TESObjectREFR> InventorySource;   // +36C
    uint8_t pad370[0x80];
    InventoryInterface::Handle hModItem;              // +3F0
    unsigned int ModStack;                            // +3F4
    uint8_t pad3F8[0x1f5];
    bool InspectMode;                                 // +5ED
    bool InspectingSingleItem;                        // +5EE
    bool InspectingFeaturedItem;                      // +5EF
    bool ShowFeaturedItemMessage;                     // +5F0
};

// Handles a message to the examine menu: after the crafting base, opening the menu takes the container, the item and
// the menu's options from the start data (or the player when there is none) and tells the movie the game's language.
// src: PC_PDB_2019 0x140b1a7b0
UI_MESSAGE_RESULTS ExamineMenu::ProcessMessage(UIMessage& arMessage)
{
    MemoryContextScope context(0x42);
    WorkbenchMenuBase::ProcessMessage(arMessage);
    if (!bQueueHide && !bHiding && arMessage.eType == kMessage_Show) {
        IUIMessageData* messageData = arMessage.QData();
        ExamineMenuInitData* initData = messageData ? static_cast<ExamineMenuMessageData*>(messageData)->initData : 0;
        InventorySource = initData ? initData->inventorySource : pPlayer_2->GetHandle();
        InspectMode = initData ? initData->inspectMode : false;
        InspectingFeaturedItem = initData ? initData->inspectingFeaturedItem : false;
        InspectingSingleItem = initData ? initData->inspectingSingleItem : false;
        ShowFeaturedItemMessage = initData ? initData->showFeaturedItemMessage : false;
        if (InspectMode) {
            menuFlags |= 1;
        }
        if (initData) {
            hModItem = initData->modItem;
        } else {
            hModItem = InventoryInterface_Handle_INVALID_HANDLE;
        }
        ModStack = initData ? initData->modStack : 0;
        menuObj.SetMember("language", Scaleform::GFx::Value(sLanguage.uValue.str));
    }
    return kMessageResult_PassOn;
}
}   // namespace ns_ExamineMenu_ProcessMessage

// @f4 0x140b1aa50  game/interface/menus/ExamineMenu.cpp:4471
namespace ns_ExamineMenu_HandleEvent_ThumbstickEvent {
namespace Scaleform {
namespace GFx {
// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_UInt = 4,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };
    union ValueUnion {
        bool BValue;
        unsigned int UIValue;
        void* pData;
    };
    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        void ObjectRelease(Value* value, void* data);
    };
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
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
    bool GetBool() const { return mValue.BValue; }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
    }
    bool Invoke(const char* name, Value* result = 0) { return Invoke(name, result, 0, 0); }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};
}  // namespace GFx
}  // namespace Scaleform


// What became of an input event.  src: modding community (CommonLibF4 HANDLED_RESULT)
enum HANDLED_RESULT {
    kUnhandled = 0,
    kContinue = 1,
    kStop = 2,
};
// An input event.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class InputEvent {
public:
    virtual ~InputEvent();
    uint32_t device;                 // +08
    int32_t deviceID;                // +0C
    uint32_t eventType;              // +10
    uint32_t pad14;
    InputEvent* next;                // +18
    uint32_t timeCode;               // +20
    mutable HANDLED_RESULT handled;  // +24
};
// An input event with a user event name and a key code.  src: PC_PDB_2019 (class name); layout src: modding
// community (CommonLibF4)
class IDEvent : public InputEvent {
public:
    BSFixedString strUserEvent;      // +28
    uint32_t idCode;                 // +30
    uint32_t pad34;
};
// A thumbstick input.  src: PC_PDB_2019 (class name and field names)
class ThumbstickEvent : public IDEvent {
public:
    // The thumbsticks.  src: modding community (CommonLibF4 BS_BUTTON_CODE)
    enum {
        kLeftThumbstick = 0xb,
        kRightThumbstick = 0xc,
    };
    // The direction a thumbstick points.  src: PC_PDB_2019 (enum name); values src: reasoned
    enum DIRECTION_VAL : uint32_t {
        kNone = 0,
    };
    float fXValue;                   // +38
    float fYValue;                   // +3C
    DIRECTION_VAL ePrevDir;          // +40
    DIRECTION_VAL eCurrDir;          // +44
};

// An object that takes input events.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class BSInputEventUser {
public:
    virtual ~BSInputEventUser();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    // src: PC_PDB_2019 (overload name)
    virtual void HandleEvent(const ThumbstickEvent* apEvent);
    bool inputEventHandlingEnabled;
    uint8_t pad09[7];
};

// The 3D model of the item a menu shows.  src: PC_PDB_2019 (class name)
class Inventory3DManager : public BSInputEventUser {
public:
    // src: PC_PDB_2019 (bound name)
    void Pan(const NiPoint2& arDelta);
    uint8_t pad10[0x130];
};

// A menu.  src: PC_PDB_2019 (class name)
class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser {
public:
    Scaleform::GFx::Value menuObj;                    // +20
    uint8_t pad40[0xd0];
};

// The base of the crafting menus.  src: PC_PDB_2019 (class name and field names)
class WorkbenchMenuBase : public IMenu {
public:
    Inventory3DManager _3DModelManager;              // +110
    uint8_t pad250[0xf0];
};

// The speed of the model pan.  src: reasoned
extern float fInspectModeThumbstickToPanSpeed_uValue_str;
// Set while the left thumbstick moves through the list instead of panning the item.  src: reasoned
extern void* ExamineConfirmMenu_pConfirmCallback;

// The menu that examines and modifies an item.  src: PC_PDB_2019 (class name and field names)
class ExamineMenu : public WorkbenchMenuBase {
public:
    // src: PC_PDB_2019 (bound name)
    virtual void HandleEvent(const ThumbstickEvent* apEvent);

    uint8_t pad340[0x220];
    float LastFrameDelta;                            // +560
};

// Sends a new thumbstick direction to the movie (the right stick when the item cannot rotate, the left one when the
// list takes it), pans the item with the left stick otherwise, and passes the rest to the model when it can rotate.
// src: PC_PDB_2019 0x140b1aa50
void ExamineMenu::HandleEvent(const ThumbstickEvent* apEvent)
{
    Scaleform::GFx::Value allowRotate(false);
    menuObj.Invoke("AllowRotate", &allowRotate);
    if (apEvent->idCode == ThumbstickEvent::kRightThumbstick && apEvent->ePrevDir == ThumbstickEvent::kNone && apEvent->eCurrDir != ThumbstickEvent::kNone &&
        !allowRotate.GetBool()) {
        Scaleform::GFx::Value directionVal(apEvent->eCurrDir);
        menuObj.Invoke("onRightThumbstickInput", 0, &directionVal, 1);
    } else if (apEvent->idCode == ThumbstickEvent::kLeftThumbstick) {
        if (ExamineConfirmMenu_pConfirmCallback) {
            if (apEvent->ePrevDir == ThumbstickEvent::kNone && apEvent->eCurrDir != ThumbstickEvent::kNone) {
                Scaleform::GFx::Value directionVal(apEvent->eCurrDir);
                menuObj.Invoke("onLeftThumbstickInput", 0, &directionVal, 1);
            }
        } else {
            NiPoint2 delta;
            delta.x = LastFrameDelta * apEvent->fXValue * fInspectModeThumbstickToPanSpeed_uValue_str;
            delta.y = LastFrameDelta * apEvent->fYValue * fInspectModeThumbstickToPanSpeed_uValue_str;
            _3DModelManager.Pan(delta);
            apEvent->handled = kStop;
        }
    } else if (allowRotate.GetBool()) {
        _3DModelManager.HandleEvent(apEvent);
    }
}
}   // namespace ns_ExamineMenu_HandleEvent_ThumbstickEvent

// @f4 0x140b1adb0  game/interface/menus/ExamineMenu.cpp:860
namespace ns_ExamineMenu_OnVirtualKeyboardCancel {
namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies.  src: modding community (Buffout 4 PDB)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Null = 1,
        VT_Boolean = 2,
        VT_Int = 3,
        VT_UInt = 4,
        VT_Number = 5,
        VT_String = 6,
        VT_StringW = 7,
        VT_Object = 8,
        VT_Array = 9,
        VT_DisplayObject = 10,
        VT_Closure = 11,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F
    };

    // The movie side of a managed value.  src: modding community (Buffout 4 PDB)
    class ObjectInterface {
    public:
        // Scaleform::GFx::Value::ObjectInterface::SetMember  // src: modding community (Buffout 4 PDB)
        bool Scaleform_GFx_Value_ObjectInterface_SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::GetMember  // src: modding community (Buffout 4 PDB)
        bool Scaleform_GFx_Value_ObjectInterface_GetMember(void* data, const char* name, Value* value, bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::Invoke  // src: modding community (Buffout 4 PDB)
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t count,
                           bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::GetElement  // src: modding community (Buffout 4 PDB)
        bool Scaleform_GFx_Value_ObjectInterface_GetElement(void* data, uint32_t index, Value* value);
        // Scaleform::GFx::Value::ObjectInterface::ObjectAddRef  // src: modding community (Buffout 4 PDB)
        void Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: modding community (Buffout 4 PDB)
        void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(Value* value, void* data);
    };

    union ValueUnion {
        int32_t IValue;
        uint32_t UIValue;
        double NValue;
        bool BValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(int32_t v) : pObjectInterface(0), Type(VT_Int) { mValue.IValue = v; }
    Value(uint32_t v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(double v) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }

    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool IsArray() const { return (Type & VTC_TypeMask) == VT_Array; }
    bool IsNull() const { return (Type & VTC_TypeMask) == VT_Null; }
    bool IsObject() const
    {
        uint32_t type = Type & VTC_TypeMask;
        return type == VT_Object || type == VT_Array || type == VT_DisplayObject || type == VT_Closure;
    }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    bool GetBool() const { return mValue.BValue; }
    const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    void SetNumber(double v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Number;
        mValue.NValue = v;
    }

    void SetBoolean(bool v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Boolean;
        mValue.BValue = v;
    }

    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(this, mValue.pData);
    }
    void ReleaseManagedValue()
    {
        pObjectInterface->Scaleform_GFx_Value_ObjectInterface_ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->Scaleform_GFx_Value_ObjectInterface_SetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t count)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, count, IsDisplayObject());
    }
    bool GetElement(uint32_t index, Value* value) const { return pObjectInterface->Scaleform_GFx_Value_ObjectInterface_GetElement(mValue.pData, index, value); }
    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->Scaleform_GFx_Value_ObjectInterface_GetMember(mValue.pData, name, value, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;  // src: reasoned (copied at +0x18)
};

}  // namespace GFx
}  // namespace Scaleform


// The input mapping.  src: reasoned
extern ControlMap* BSTSingletonSDMBase_pinstanceS_ControlMap;

// The workbench menu.  src: RTTI
class ExamineMenu {
public:
    // ExamineMenu::OnVirtualKeyboardCancel  // src: modding community (Buffout 4 PDB)
    void OnVirtualKeyboardCancel();

    uint8_t pad000[0x20];  // src: reasoned (the menu object starts at +0x20)
    Scaleform::GFx::Value menuObj;
    uint8_t pad040[0x5ab];  // src: reasoned (the flag is at +0x5eb)
    bool virtualKeyboardOpen;
    uint8_t pad5ec[0x109];  // src: reasoned (the name is at +0x6f5)
    char editName[1];
};

// Ends the name edit after the virtual keyboard was cancelled.
void ExamineMenu::OnVirtualKeyboardCancel()
{
    Scaleform::GFx::Value argsA(editName);
    menuObj.Invoke("CancelVirtualKeyboardNameEdit", 0, &argsA, 1);
    virtualKeyboardOpen = false;
    BSTSingletonSDMBase_pinstanceS_ControlMap->SetTextEntryMode(false);
}
}   // namespace ns_ExamineMenu_OnVirtualKeyboardCancel

// @f4 0x140b1ae60  game/interface/menus/ExamineMenu.cpp:1434
namespace ns_ExamineMenu_ShowCurrent3D {
namespace Scaleform {
namespace GFx {
class Value;

class ObjectInterface {
public:
  virtual ~ObjectInterface();
};

bool Scaleform_GFx_Value_ObjectInterface_SetMember(ObjectInterface *, void *, const char *, const Value &,
                   bool);
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(ObjectInterface *self, Value *value, void *data);

class Value {
public:
  enum ValueType {
    VT_Undefined = 0,
    VT_Int = 3,
    VT_String = 6,
    VT_DisplayObject = 10,
    VTC_ManagedBit = 0x40,
    VTC_ConvertBit = 0x80,
    VTC_TypeMask = VTC_ConvertBit | 0x0f
  };

  union ValueUnion {
    double NValue;
    bool BValue;
    int32_t IValue;
    uint32_t UValue;
    const char *pString;
    void *pData;
  };

  Value(const char *s) : pObjectInterface(0), Type(VT_String) {
    mValue.pString = s;
  }
  Value() : pObjectInterface(0), Type(VT_Undefined) {}
  ~Value() {
    if (IsManagedValue())
      ReleaseManagedValue();
    Type = VT_Undefined;
  }

  bool IsManagedValue() const {
    return ((static_cast<uint32_t>(Type) >> 6) & 1) != 0;
  }
  bool IsDisplayObject() const {
    return (Type & VTC_TypeMask) == VT_DisplayObject;
  }
  void ReleaseManagedValue() {
    Scaleform_GFx_Value_ObjectInterface_ObjectRelease(pObjectInterface, this, mValue.pData);
    pObjectInterface = 0;
  }
  bool SetMember(const char *name, const Value &value) {
    return Scaleform_GFx_Value_ObjectInterface_SetMember(pObjectInterface, mValue.pData, name, value,
                         IsDisplayObject());
  }
  ObjectInterface *pObjectInterface;
  ValueType Type;
  ValueUnion mValue;
  uint64_t DataAux;
};
} // namespace GFx
} // namespace Scaleform
using Scaleform::GFx::Value;
class BSString {
public:
  char *pString;
  unsigned short sLen, sMaxLen;
  BSString() : pString(0), sLen(0), sMaxLen(0) {}
  ~BSString() {
    char *buffer = pString;
    if (buffer)
      MemoryManager::Instance().Deallocate(buffer, false);
  }
  unsigned Length() const {
    return sLen == 0xffff ? static_cast<unsigned>(strlen(pString)) : sLen;
  }
};
class TESBoundObject : public TESForm {};
struct ArmorAddon {
  unsigned short usIndex;
  TESObjectARMA *pArmorAddon;
};
struct ModelArray : BSTArrayHeapAllocator, BSTArrayBase {
  ArmorAddon &operator[](unsigned i) const {
    return static_cast<ArmorAddon *>(data)[i];
  }
};
class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData();
  long refCount;
};
class TESObjectARMO : public TESBoundObject {
public:
  struct InstanceData : TBO_InstanceData {
    char modifiers[0x56 - 0x10];
    unsigned short usIndex;
  };
  char armorFields[0x250 - 0x20];
  InstanceData data;
  ModelArray ModelArrayData;
};
class InstancePtr {
public:
  TESObjectARMO::InstanceData *ptr;
  InstancePtr() : ptr(0) {}
  ~InstancePtr() {
    TESObjectARMO::InstanceData *data = ptr;
    if (data && !_InterlockedDecrement(&data->refCount))
      delete data;
  }
};
class BGSInventoryItem {
public:
  TESBoundObject *pObject;
  void *spStackData;
  const ExtraDataList *GetExtraDataAt(unsigned) const;
};
struct ModelHandle {
  void *pEntry;
};
extern Actor *pPlayer_2;
extern int Actor_GetSex(const Actor *);
extern const char *TESObjectARMA_GetBipedModel(TESObjectARMA *, int);
extern void BGSObjectInstanceExtra_CreateBaseInstanceData(const BGSObjectInstanceExtra *,
                          const TESBoundObject *, InstancePtr &);
namespace BSModelDB {
struct ArgsType {
  unsigned eLODFadeMult, uiLoadLevel;
  bool bPrepareAfterLoad : 1, bFaceGenModel : 1, bUseErrorMarker : 1,
      bPerformProcess : 1, bCreateFadeNode : 1, bLoadTextures : 1;
  ArgsType()
      : eLODFadeMult(0), uiLoadLevel(0), bPrepareAfterLoad(true),
        bFaceGenModel(false), bUseErrorMarker(true), bPerformProcess(true),
        bCreateFadeNode(false), bLoadTextures(true) {}
};
} // namespace BSModelDB
extern void BSModelDB_Request(const char *, ModelHandle &,
                          const BSModelDB::ArgsType &, unsigned);
extern void *BSResource_RHandleType_operator_assign_NiPointer_NiNode_BSModelDB_BGSGrassManager_2(ModelHandle *, void *);
extern int BSsprintf_char_uint64(char *, size_t, const char *, ...);
class Inventory3DManager {
public:
  void QueueLoad3D(const BGSInventoryItem &, unsigned, TESForm *);
};
extern void UIUtils_SetText(Value &, const char *, bool, bool);
class BGSMessage : public TESForm {
public:
  char nameData[0x10];
  TESDescription description;
};
class LegendaryMod : public TESForm {
public:
  char nameData[0x10];
  TESDescription description;
};
extern BGSMessage *BGSFeaturedItemMessage_GetFeaturedItemMessage(TESForm *);
extern LegendaryMod *ExtraDataList_GetLegendaryMod(const ExtraDataList *);
extern void TESDescription_GetDescription(const TESDescription *, BSString &, const TESForm *);
class ExamineMenu {
public:
  virtual void MenuSlot0();
  virtual void MenuSlot1();
  virtual void MenuSlot2();
  virtual void MenuSlot3();
  virtual void MenuSlot4();
  virtual void MenuSlot5();
  virtual void MenuSlot6();
  virtual void MenuSlot7();
  virtual void MenuSlot8();
  virtual void MenuSlot9();
  virtual void MenuSlot10();
  virtual void MenuSlot11();
  virtual void MenuSlot12();
  virtual void MenuSlot13();
  virtual void MenuSlot14();
  virtual void MenuSlot15();
  virtual void MenuSlot16();
  virtual void MenuSlot17();
  virtual void MenuSlot18();
  virtual void MenuSlot19();
  virtual void MenuSlot20();
  virtual void MenuSlot21();
  virtual void MenuSlot22();
  virtual void MenuSlot23();
  virtual void MenuSlot24();
  virtual void MenuSlot25();
  virtual void MenuSlot26();
  virtual void MenuSlot27();
  virtual void MenuSlot28();
  virtual void MenuSlot29();
  virtual TESBoundObject *GetSelectedObject();
  virtual void MenuSlot31();
  virtual void MenuSlot32();
  virtual void MenuSlot33();
  virtual void MenuSlot34();
  virtual void MenuSlot35();
  virtual void MenuSlot36();
  virtual void MenuSlot37();
  virtual const BGSObjectInstanceExtra *GetInstanceExtra();
  virtual void MenuSlot39();
  virtual void MenuSlot40();
  virtual void MenuSlot41();
  virtual void CreateModdedInventoryItem();
  virtual void MenuSlot43();
  virtual const char *GetItemName();
  char menuHeader[0x20 - 8];
  Value MenuObj;
  char inputData[0x110 - 0x40];
  Inventory3DManager _3DModelManager;
  char inventoryViews[0x4a8 - 0x111];
  Value ItemNameTextField;
  char modViews[0x548 - 0x4c8];
  BGSInventoryItem ModdedInventoryItem;
  bool bQueueItemHighlight;
  float ZoomDistance;
  char cameraData[0x590 - 0x560];
  ModelHandle hattachPointSource3D;
  char inspectState[0x5ef - 0x598];
  bool InspectingFeaturedItem, ShowFeaturedItemMessage;
  BGSInventoryItem *GetModdedItem() {
    if (!ModdedInventoryItem.pObject)
      CreateModdedInventoryItem();
    return ModdedInventoryItem.pObject ? &ModdedInventoryItem : 0;
  }

protected:
  virtual void ShowCurrent3D();
};
// src: PC_PDB_2019 0x140b1ae60
void ExamineMenu::ShowCurrent3D() {
  ZoomDistance = 0;
  BSResource_RHandleType_operator_assign_NiPointer_NiNode_BSModelDB_BGSGrassManager_2(&hattachPointSource3D, 0);
  BGSInventoryItem *item = GetModdedItem();
  if (item) {
    TESBoundObject *base = GetSelectedObject();
    if (base && base->cFormType == 0x1d) {
      TESObjectARMO *armor = static_cast<TESObjectARMO *>(base);
      InstancePtr spcurrentExtra;
      const BGSObjectInstanceExtra *extra = GetInstanceExtra();
      BGSInventoryItem *modded = GetModdedItem();
      if (extra && modded)
        BGSObjectInstanceExtra_CreateBaseInstanceData(extra, modded->pObject, spcurrentExtra);
      unsigned id = spcurrentExtra.ptr ? spcurrentExtra.ptr->usIndex
                                       : armor->data.usIndex;
      ModelArray *addons = &armor->ModelArrayData;
      if (addons && addons->size) {
        unsigned index = ~0u;
        for (unsigned i = 0; i < addons->size; ++i) {
          if ((*addons)[i].usIndex == id)
            index = i;
        }
        if (index == ~0u) {
          char assertBuf[260];
          unsigned formID = armor->iFormID;
          BSsprintf_char_uint64(
              assertBuf, sizeof(assertBuf),
              "No armor model index in '%s' (%08X) for addon index %u.",
              armor->GetFormEditorID(), formID, id);
          index = 0;
        }
        BSModelDB::ArgsType args;
        TESObjectARMA *addon = (*addons)[index].pArmorAddon;
        const char *model = TESObjectARMA_GetBipedModel(addon, Actor_GetSex(pPlayer_2));
        BSModelDB_Request(model, hattachPointSource3D, args, 1);
      }
    }
    _3DModelManager.QueueLoad3D(*item, 0, 0);
  }
  UIUtils_SetText(ItemNameTextField, GetItemName(), false, false);
  BSString description;

  const bool validItem = item && item->pObject;
  if (validItem) {
    if (InspectingFeaturedItem && ShowFeaturedItemMessage) {
      BGSMessage *message = BGSFeaturedItemMessage_GetFeaturedItemMessage(item->pObject);
      if (message)
        TESDescription_GetDescription(&message->description, description, 0);
    }
    if (!description.Length()) {
      LegendaryMod *mod = ExtraDataList_GetLegendaryMod(item->GetExtraDataAt(0));
      if (mod)
        TESDescription_GetDescription(&mod->description, description, 0);
    }
  }
  const char *text =
      validItem && description.pString ? description.pString : "";
  MenuObj.SetMember("legendaryItemDescription", text);
  bQueueItemHighlight = true;
}
}   // namespace ns_ExamineMenu_ShowCurrent3D

// @f4 0x140b1b280  game/interface/menus/ExamineMenu.cpp:2352
namespace ns_ExamineMenu_GetSelectedIndex {
namespace Scaleform {
namespace GFx {

class Value;

class ObjectInterface {
public:
    bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
    void ObjectRelease(Value* value, void* data);
};

class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Int = 3,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_TypeMask = 0x8f
    };

    __forceinline Value() : objectInterface(0), type(VT_Undefined) {}
    __forceinline ~Value() {
        if (IsManagedValue()) {
            objectInterface->ObjectRelease(this, data);
        }
    }
    __forceinline ValueType GetType() const {
        return static_cast<ValueType>(type & VTC_TypeMask);
    }
    __forceinline bool IsManagedValue() const {
        return ((type >> 6) & 1) != 0;
    }
    __forceinline bool IsDisplayObject() const {
        return GetType() == VT_DisplayObject;
    }
    __forceinline bool IsInt() const {
        return GetType() == VT_Int;
    }
    __forceinline int32_t GetInt() const {
        return intValue;
    }
    __forceinline bool GetMember(const char* name, Value* value) const {
        return objectInterface->GetMember(data, name, value, IsDisplayObject());
    }

    ObjectInterface* objectInterface;
    uint32_t type;
    uint32_t pad0c;
    union {
        void* data;
        int32_t intValue;
    };
};

}
}

struct ExamineMenu {
    int32_t ExamineMenu_GetSelectedIndex();

    uint8_t unk000[0x488];
    Scaleform::GFx::Value list;
};

// Returns the list's selectedIndex, or -1.
int32_t ExamineMenu::ExamineMenu_GetSelectedIndex() {
    Scaleform::GFx::Value selectedIndex;
    list.GetMember("selectedIndex", &selectedIndex);
    return selectedIndex.IsInt() ? selectedIndex.GetInt() : -1;
}
}   // namespace ns_ExamineMenu_GetSelectedIndex

// @f4 0x140b1b310  game/interface/menus/ExamineMenu.cpp:1578
namespace ns_ExamineMenu_FindWeaponMods {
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

    // Visits the elements until the functor stops.
    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const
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
};

// src: PC_PDB_2019 (BSTTuple)
template <class First, class Second>
struct BSTTuple
{
    template <class OtherFirst, class OtherSecond>
    BSTTuple(const BSTTuple<OtherFirst, OtherSecond>& arOther) : first(arOther.first), second(arOther.second) {}

    First first;
    Second second;
};

class BGSKeyword;
class BGSObjectInstanceExtra;
class ExamineMenu;
class ExtraDataList;
class TESBoundObject;

namespace Scaleform
{
    namespace GFx
    {
        // src: Scaleform GFx 4 SDK (GFx::Value, 0x20 bytes)
        class Value
        {
        public:
            enum ValueType
            {
                VT_Undefined = 0,
                VT_Null = 1,
                VT_Boolean = 2,
                VT_Int = 3,
                VT_UInt = 4,
                VT_Number = 5,
                VT_String = 6,
                VT_StringW = 7,
                VT_Object = 8,
                VT_Array = 9,
                VT_DisplayObject = 10,
                VTC_ManagedBit = 0x40,
                VTC_ConvertBit = 0x80,
                VTC_TypeMask = VTC_ConvertBit | 0x0f
            };

            // src: Scaleform GFx 4 SDK (GFx::Value::ObjectInterface)
            class ObjectInterface
            {
            public:
                bool GetMember(void* pdata, const char* name, Value* pval, bool isdobj) const;
                bool SetMember(void* pdata, const char* name, const Value& value, bool isdobj);
                bool PushBack(void* pdata, const Value& value);
                bool RemoveElements(void* pdata, unsigned idx, int count);
                unsigned GetArraySize(void* pdata) const;
                void ObjectRelease(Value* val, void* pobj);
            };

            union ValueUnion
            {
                int IValue;
                bool BValue;
                const char* pString;
                void* pData;
            };

            Value() : pObjectInterface(0), Type(VT_Undefined) {}
            Value(int v) : pObjectInterface(0), Type(VT_Int) { mValue.IValue = v; }
            Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
            Value(const char* ps) : pObjectInterface(0), Type(VT_String) { mValue.pString = ps; }
            ~Value()
            {
                ReleaseManagedValue();
                Type = VT_Undefined;
            }

            ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
            bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
            // The managed bit, read as bit 6 of the type.
            bool IsManagedValue() const { return (static_cast<unsigned char>(static_cast<unsigned int>(Type) >> 6) & 1) != 0; }

            bool GetMember(const char* name, Value* pval) const { return pObjectInterface->GetMember(mValue.pData, name, pval, IsDisplayObject()); }
            bool SetMember(const char* name, const Value& val) { return pObjectInterface->SetMember(mValue.pData, name, val, IsDisplayObject()); }
            unsigned GetArraySize() const { return pObjectInterface->GetArraySize(mValue.pData); }
            bool PushBack(const Value& val) { return pObjectInterface->PushBack(mValue.pData, val); }
            bool RemoveElements(unsigned idx, int count = -1) { return pObjectInterface->RemoveElements(mValue.pData, idx, count); }
            bool ClearElements() { return RemoveElements(0); }

            void ReleaseManagedValue()
            {
                if (IsManagedValue())
                {
                    pObjectInterface->ObjectRelease(this, mValue.pData);
                    pObjectInterface = 0;
                }
            }

            ObjectInterface* pObjectInterface;   // 0x00
            ValueType Type;                      // 0x08
            ValueUnion mValue;                   // 0x10
            unsigned __int64 DataAux;            // 0x18
        };

        // src: Scaleform GFx 4 SDK (GFx::Movie)
        class Movie
        {
        public:
            void CreateObject(Value* pval, const char* className, const Value* pargs, unsigned nargs);   // creates an object
        };
    }
}

// src: PC_PDB_2019 (BGSTypedKeywordValueArray)
template <int kType>
class BGSTypedKeywordValueArray
{
public:
    template <class F>
    void ForEachKeyword(F& arFunctor) const;
};

// src: PC_PDB_2019 (BGSAttachParentArray: a form component, its keywords at 0x8)
class BGSAttachParentArray
{
public:
    virtual ~BGSAttachParentArray();

    BGSTypedKeywordValueArray<2> kKeywords;
};

enum
{
    ATTACH_PARENT_ARRAY_COMPONENT = 0x41505041,   // 'APPA'
};

BGSAttachParentArray* TESForm_GetFormComponent_2(TESBoundObject* apForm, unsigned int auiType);   // TESForm::GetFormComponent

// The sort lambda in ExamineMenu.cpp: orders slot entries by their keywords.
struct SlotSortLambda
{
};

// Inserts the slots of a keyword into the menu's sorted slot list.
struct KeywordNodeClosure
{
    ExamineMenu* pMenu;
    SlotSortLambda* pSort;
};

// The lambdas of the instance extra walk, innermost capture first.
struct ModKeywordLambda
{
    BGSAttachParentArray** ppArray;
    KeywordNodeClosure* pSortedInsertFunctor;
};

struct ModDataLambda
{
    bool* pbFound;
    ModKeywordLambda* pKeywordLambda;
};

struct ModIndexLambda
{
    ModDataLambda* pDataLambda;
};

// src: PC_PDB_2019 (BGSObjectInstanceExtra)
class BGSObjectInstanceExtra
{
public:
    void ForEachModIndexData(ModIndexLambda& arFunctor);   // BGSObjectInstanceExtra::ForEachModIndexData<lambda>
};

// The lambda in ExamineMenu.cpp that adds one slot to the entry list: what it captures, and its call operator.
struct SlotEntryLambda
{
    SlotEntryLambda(ExamineMenu* apMenu, const BGSKeyword*& arpNullModKeyword, Scaleform::GFx::Value& arEntryList)
        : pMenu(apMenu), ppNullModKeyword(&arpNullModKeyword), pEntryList(&arEntryList)
    {
    }

    BSContainer::ForEachResult ExamineMenu_lambda_a26b14a3_operator_call(const BSTTuple<const NiAVObject*, const BGSKeyword*>& arSlot) const;   // its operator()
    BSContainer::ForEachResult operator()(const BSTTuple<NiAVObject*, const BGSKeyword*>& arSlot) const { return ExamineMenu_lambda_a26b14a3_operator_call(arSlot); }

    ExamineMenu* pMenu;
    const BGSKeyword** ppNullModKeyword;
    Scaleform::GFx::Value* pEntryList;
};

extern const char str_text[];   // "text"
extern const char str_filterFlag[];   // "filterFlag"
extern const char str_entryList[];   // "entryList"
extern const char str_noScroll[];   // "noScroll"
extern const char str_None_2[];   // "$None"
extern const char str_filterer[];   // "filterer"
extern const char str_itemFilter[];   // "itemFilter"
extern const BGSKeyword* InspectMenu_NullMod_pForm;   // the keyword of the "no mod" entry

// src: PC_PDB_2019 (WorkbenchMenuBase: its movie at 0x40)
class WorkbenchMenuBase
{
public:
    virtual ~WorkbenchMenuBase();
    virtual void unresolved_vfunc_1(); virtual void unresolved_vfunc_2(); virtual void unresolved_vfunc_3(); virtual void unresolved_vfunc_4();
    virtual void unresolved_vfunc_5(); virtual void unresolved_vfunc_6(); virtual void unresolved_vfunc_7(); virtual void unresolved_vfunc_8();
    virtual void unresolved_vfunc_9(); virtual void unresolved_vfunc_10(); virtual void unresolved_vfunc_11(); virtual void unresolved_vfunc_12();
    virtual void unresolved_vfunc_13(); virtual void unresolved_vfunc_14(); virtual void unresolved_vfunc_15(); virtual void unresolved_vfunc_16();
    virtual void unresolved_vfunc_17(); virtual void unresolved_vfunc_18(); virtual void unresolved_vfunc_19(); virtual void unresolved_vfunc_20();
    virtual void unresolved_vfunc_21(); virtual void unresolved_vfunc_22(); virtual void unresolved_vfunc_23(); virtual void unresolved_vfunc_24();
    virtual void unresolved_vfunc_25(); virtual void unresolved_vfunc_26(); virtual void unresolved_vfunc_27(); virtual void unresolved_vfunc_28();
    virtual void unresolved_vfunc_29(); virtual void unresolved_vfunc_30();

    char cMenuHead[0x38];
    Scaleform::GFx::Movie* pMovie;
    char cMenuBody[0x340 - 0x48];
};

// src: PC_PDB_2019 (ExamineMenu: its fields up to InspectMode)
class ExamineMenu : public WorkbenchMenuBase
{
protected:
    virtual void FindWeaponMods(TESBoundObject* apObj, Scaleform::GFx::Value& arModList);   // slot 31 (+0xf8)
    virtual void unresolved_vfunc_32(); virtual void unresolved_vfunc_33(); virtual void unresolved_vfunc_34(); virtual void unresolved_vfunc_35();
    virtual void unresolved_vfunc_36(); virtual void unresolved_vfunc_37();
    virtual BGSObjectInstanceExtra* unresolved_vfunc_38();   // slot 38 (+0x130): the instance extra of the examined item
    virtual void unresolved_vfunc_39();
    virtual void unresolved_vfunc_40();   // slot 40 (+0x140): highlights the current slot object

public:
    // Looks for the slot of a keyword and counts the slots before it.
    struct FindSlotFunctor
    {
        BSContainer::ForEachResult operator()(const BSTTuple<NiAVObject*, const BGSKeyword*>& arSlot) const
        {
            if (arSlot.second == pKeyword)
                return BSContainer::Stop;
            ++pMenu->uiSlotObjectIndex;
            return BSContainer::Continue;
        }

        ExamineMenu* pMenu;
        const BGSKeyword* pKeyword;
    };

    char ComponentFunctor[0x28];                                        // 0x340
    int eInspectModeState;                                              // 0x368
    unsigned int InventorySource;                                       // 0x36c
    char InvInterface[0x80];                                            // 0x370
    unsigned int hModItem;                                              // 0x3f0
    unsigned int ModStack;                                              // 0x3f4
    char ScrappableItemsMap[0x30];                                      // 0x3f8
    BSTArray<BSTTuple<TESBoundObject*, unsigned int> > ScrappingArrayA; // 0x428
    BSTArray<BSTTuple<NiAVObject*, const BGSKeyword*> > SlotObjects;    // 0x440
    ExtraDataList* spExtraDataList;                                     // 0x458
    unsigned int uiSlotObjectIndex;                                     // 0x460
    Scaleform::GFx::Value ButtonAnimBase;                               // 0x468
    Scaleform::GFx::Value ItemList;                                     // 0x488
    Scaleform::GFx::Value ItemNameTextField;                            // 0x4a8
    Scaleform::GFx::Value ItemInfoList;                                 // 0x4c8
    Scaleform::GFx::Value ModChoiceList;                                // 0x4e8
    Scaleform::GFx::Value ModSlotList;                                  // 0x508
    Scaleform::GFx::Value CurrentModsList;                              // 0x528
    void* ModdedInventoryItem[2];                                       // 0x548
    bool bQueueItemHighlight;                                           // 0x558
    float ZoomDistance;                                                 // 0x55c
    float LastFrameDelta;                                               // 0x560
    float MenuCursorLeftPct;                                            // 0x564
    float MenuCursorRightPct;                                           // 0x568
    float MenuCursorTopPct;                                             // 0x56c
    float MenuCursorBottomPct;                                          // 0x570
    BSTArray<void*> QueuedSoundArray;                                   // 0x578
    void* hattachPointSource3D;                                         // 0x590
    const void* pNullMod;                                               // 0x598
    Scaleform::GFx::Value RequirementsList;                             // 0x5a0
    Scaleform::GFx::Value ItemSelectList;                               // 0x5c0
    const BGSKeyword* pKeyword;                                         // 0x5e0
    bool bQueueChangeCameraPosition;                                    // 0x5e8
    bool bReturnToInspect;                                              // 0x5e9
    bool bHighlightStoredItem;                                          // 0x5ea
    bool bTextEntry;                                                    // 0x5eb
    bool bVirtualKeyboardPendingEvt;                                    // 0x5ec
    bool InspectMode;                                                   // 0x5ed
};

// Collects the mod slots of an object and fills the mod list of the menu with them.
// src: PC_PDB_2019 0x140b1b310
void ExamineMenu::FindWeaponMods(TESBoundObject* apObj, Scaleform::GFx::Value& arModList)
{
    SlotSortLambda sortedInsertFunctor;
    KeywordNodeClosure lambda = { this, &sortedInsertFunctor };
    BGSAttachParentArray* parray = TESForm_GetFormComponent_2(apObj, ATTACH_PARENT_ARRAY_COMPONENT);
    if (parray)
        parray->kKeywords.ForEachKeyword(lambda);
    BGSObjectInstanceExtra* pextra = unresolved_vfunc_38();
    if (pextra)
    {
        bool bfound = false;
        ModKeywordLambda keywordLambda = { &parray, &lambda };
        ModDataLambda dataLambda = { &bfound, &keywordLambda };
        ModIndexLambda indexLambda = { &dataLambda };
        pextra->ForEachModIndexData(indexLambda);
    }

    if (pKeyword && bHighlightStoredItem)
    {
        uiSlotObjectIndex = 0;
        FindSlotFunctor find = { this, pKeyword };
        SlotObjects.ForEach(find);
        if (uiSlotObjectIndex >= SlotObjects.size)
            uiSlotObjectIndex = 0;
        if (SlotObjects.size)
            unresolved_vfunc_40();
        bHighlightStoredItem = false;
        pKeyword = 0;
    }
    else if (SlotObjects.size > uiSlotObjectIndex)
    {
        unresolved_vfunc_40();
    }

    const BGSKeyword* pinspectMenuNullModKeyword = InspectMode ? InspectMenu_NullMod_pForm : 0;
    Scaleform::GFx::Value entryList;
    if (arModList.GetMember(str_entryList, &entryList))
    {
        entryList.ClearElements();
        SlotObjects.ForEach(SlotEntryLambda(this, pinspectMenuNullModKeyword, entryList));
        if (InspectMode && entryList.GetArraySize() == 0)
        {
            Scaleform::GFx::Value obj;
            pMovie->CreateObject(&obj, 0, 0, 0);
            obj.SetMember(str_text, str_None_2);
            obj.SetMember(str_noScroll, !InspectMode);
            obj.SetMember(str_filterFlag, 1);
            entryList.PushBack(obj);
        }
    }

    Scaleform::GFx::Value filterer;
    arModList.GetMember(str_filterer, &filterer);
    filterer.SetMember(str_itemFilter, 1);
    arModList.SetMember(str_entryList, entryList);
}
}   // namespace ns_ExamineMenu_FindWeaponMods

// @f4 0x140b1b7e0  game/interface/menus/ExamineMenu.cpp:1519
namespace ns_ExamineMenu_FindMiscItemComponents {
namespace Scaleform {
namespace GFx {
// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Int = 3,
        VT_UInt = 4,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        int IValue;
        unsigned int UIValue;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        void ObjectAddRef(Value* value, void* data);
        void ObjectRelease(Value* value, void* data);
        bool RemoveElements(void* data, unsigned int index, int count);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value& operator=(const Value& src)
    {
        if (this != &src) {
            if (IsManagedValue()) {
                ReleaseManagedValue();
            }
            Type = src.Type;
            mValue = src.mValue;
            DataAux = src.DataAux;
            if (src.IsManagedValue()) {
                AcquireManagedValue(src);
            }
        }
        return *this;
    }
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }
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
    bool IsInt() const { return GetType() == VT_Int; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    int GetInt() const { return mValue.IValue; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
    }
    bool Invoke(const char* name, Value* result = 0) { return Invoke(name, result, 0, 0); }
    bool RemoveElements(unsigned int index = 0, int count = -1)
    {
        return pObjectInterface->RemoveElements(mValue.pData, index, count);
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};
}  // namespace GFx
}  // namespace Scaleform



// An object that can be placed in the world.  src: PC_PDB_2019 (class name)
class TESBoundObject : public TESForm {
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef T value_type;
    // Empties the array and frees its block.  src: reasoned
    void clear()
    {
        if (this->data) {
            this->Deallocate();
            size = 0;
        }
    }
    T& operator[](uint32_t index) const { return static_cast<T*>(this->data)[index]; }
    T* begin() const { return size == 0 ? 0 : static_cast<T*>(this->data); }
    T* end() const { return size == 0 ? 0 : static_cast<T*>(this->data) + size; }
};

// A pair of values.  src: PC_PDB_2019 (class name)
template <class A, class B>
struct BSTTuple {
    BSTTuple(const BSTTuple& other) : first(other.first), second(other.second) {}
    A first;
    B second;
};

// Forms with typed values, as kept in a recipe.  src: PC_PDB_2019 (namespace name)
namespace BGSTypedFormValuePair {
    // The value of a pair.  src: PC_PDB_2019 (class name)
    union SharedVal {
        unsigned int i;
        float f;
    };
    // Calls the functor on each pair of the list.  src: PC_PDB_2019 (bound name)
    template <class F>
    void ForEachPair(const F& functor, const BSTArray<BSTTuple<TESForm*, SharedVal>, BSTArrayHeapAllocator>* list);
}

// A miscellaneous item.  src: PC_PDB_2019 (class name); layout src: reasoned (the components at +158)
class TESObjectMISC : public TESBoundObject {
public:
    uint8_t pad20[0x138];
    BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>* componentData;   // +158
};

// The engine's containers.  src: PC_PDB_2019 (namespace name)
namespace BSContainer {
    // Whether a visit goes on.  src: PC_PDB_2019 (enum name); values src: reasoned
    enum ForEachResult {
        kStop = 0,
        kContinue = 1,
    };
}

class BGSComponent;

// The 3D view of the inventory item.  src: PC_PDB_2019 (class name)
class Inventory3DManager {
public:
    // src: PC_PDB_2019 (bound name)
    void HighlightPart(unsigned int part);
};

// A menu.  src: PC_PDB_2019 (class name)
class IMenu {
public:
    virtual ~IMenu();
    uint8_t pad08[0x38];
};

// The base of the crafting menus.  src: PC_PDB_2019 (class name); layout src: PC_PDB_2019
class WorkbenchMenuBase : public IMenu {
public:
    uint8_t pad40[0xd0];
    Inventory3DManager _3DModelManager;      // +110
    uint8_t pad111[0x22f];
};

class ExamineMenu;

// The lambda that adds one component to the slot list, written as a class named after its type (lambda types
// cannot be named); it calls its out-of-line body.  src: PC_PDB_2019 (class name)
struct _lambda_889f7d8b20ef4d2199d8513aac8e41c8_ {
    ExamineMenu* menu;
    Scaleform::GFx::Value& entryList;
    BSContainer::ForEachResult operator()(const BSTTuple<BGSComponent*, unsigned char>& part)
    {
        return ExamineMenu_lambda_889f7d8b_operator_call(part);
    }
    // _lambda_889f7d8b20ef4d2199d8513aac8e41c8_::operator()  // src: PC_PDB_2019 0x140b22b50
    BSContainer::ForEachResult ExamineMenu_lambda_889f7d8b_operator_call(BSTTuple<BGSComponent*, unsigned char> part);
};

// The menu that examines and modifies an item.  src: PC_PDB_2019 (class name and layout)
class ExamineMenu : public WorkbenchMenuBase {
public:
    // Collects the components of a recipe.  src: PC_PDB_2019 (class name); layout src: reasoned
    struct ComponentBuilderFunctor {
        BSTArray<BSTTuple<BGSComponent*, unsigned char>, BSTArrayHeapAllocator> components;   // +00
        TESBoundObject* object;                                                                // +18
        unsigned int partCount;                                                                // +20

        // Starts a new collection for the object.  src: reasoned
        void Reset(TESBoundObject* newObject)
        {
            object = newObject;
            partCount = 0;
            components.clear();
        }
    };

protected:
    // src: PC_PDB_2019 (bound name)
    void FindMiscItemComponents(TESBoundObject* apObj);

public:
    ComponentBuilderFunctor ComponentFunctor;                          // +340
    uint8_t pad368[0x1a0];
    Scaleform::GFx::Value ModSlotList;                                 // +508
};

// The name of the list member of a Scaleform list ("entryList").  src: reasoned
extern const char str_entryList[];

// Fills the slot list with the components of a misc item: collects them from its recipe, highlights the last
// part on the 3D model and adds one list entry for each component.
// src: PC_PDB_2019 0x140b1b7e0
void ExamineMenu::FindMiscItemComponents(TESBoundObject* apObj)
{
    ComponentFunctor.Reset(apObj);
    TESObjectMISC* misc = static_cast<TESObjectMISC*>(apObj);
    if (misc->componentData) {
        BGSTypedFormValuePair::ForEachPair(ComponentFunctor, misc->componentData);
    }
    if (ComponentFunctor.components.size > 0) {
        _3DModelManager.HighlightPart(ComponentFunctor.components[ComponentFunctor.partCount - 1].second);
        Scaleform::GFx::Value entryList;
        if (ModSlotList.GetMember(str_entryList, &entryList)) {
            entryList.RemoveElements();
            _lambda_889f7d8b20ef4d2199d8513aac8e41c8_ lambda = { this, entryList };
            BSTTuple<BGSComponent*, unsigned char>* it = ComponentFunctor.components.begin();
            BSTTuple<BGSComponent*, unsigned char>* end = ComponentFunctor.components.end();
            for (; it != end; ++it) {
                if (lambda(*it) != BSContainer::kContinue) {
                    break;
                }
            }
        }
    }
}
}   // namespace ns_ExamineMenu_FindMiscItemComponents

// @f4 0x140b1bda0  game/interface/menus/ExamineMenu.cpp:3583
namespace ns_ExamineMenu_CreatePropertyModList {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager *, int *) throw();
extern void MemoryManager_Deallocate(MemoryManager *, void *, bool) throw();

class TESBoundObject;

class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData();
  long refCount;
};

template <class T, int Max, class Policy> class BSStringT {
public:
  bool Set(const char *, unsigned __int64);
  BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
  BSStringT(const char *s) : pString(0), sLen(0), sMaxLen(0) { Set(s, 0); }
  ~BSStringT() {
    char *buffer = pString;
    if (buffer) {
      if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
      MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, buffer, false);
      pString = 0;
    }
  }
  unsigned Length() const {
    unsigned n;
    if (sLen == 0xffff) {
      unsigned __int64 k = (unsigned __int64)-1;
      do
        ++k;
      while (pString[k]);
      n = (unsigned)k;
    } else {
      n = sLen;
    }
    return n;
  }
  char *pString;
  unsigned short sLen;
  unsigned short sMaxLen;
};

typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;
namespace BGSMod {
namespace Property {
class BridgeI;
}
} // namespace BGSMod
using BGSMod::Property::BridgeI;
template <class A, class B> struct BSTTuple {
  A first;
  B second;
};
template <class T> class BSScrapArray;
class ExamineMenu {
public:
  struct PropertyModInfo;
  typedef BSTTuple<BSString, PropertyModInfo> ModTuple;

protected:
  void CreatePropertyModList(BGSObjectInstanceExtra *, const BridgeI *,
                             BSScrapArray<ModTuple> &, TESBoundObject *, bool);

public:
  struct PropertyModInfo {
    PropertyModInfo() : Label(""), Value("") {}
    ~PropertyModInfo();
    BSString Label;
    BSString Value;
    int iValue;
    float fValue;
    float fMultBy;
    bool bMult;
  };
};

typedef ExamineMenu::ModTuple ModTuple;

struct SpData {
  SpData() : ptr(0) {}
  ~SpData() {
    TBO_InstanceData *object = ptr;
    if (object) {
      if (_InterlockedDecrement(&object->refCount) == 0)
        delete object;
    }
  }
  TBO_InstanceData *ptr;
};

struct PropValue {
  unsigned type;
  union {
    float f;
    int i;
    const char *s;
    void *p;
  } v;
};

namespace BGSMod {
namespace Property {
class BridgeI {
public:
  struct Methods {
    unsigned (*GetCount)(const BridgeI *);
    void *slots1And2[2];
    const char *(*GetName)(const BridgeI *, unsigned);
    void *slot4;
    float (*GetScale)(const BridgeI *, unsigned);
    void *slots6Through9[4];
    bool (*GetValue)(const BridgeI *, unsigned, TBO_InstanceData *,
                     PropValue &);
  };
  const Methods *methods;
};
} // namespace Property
} // namespace BGSMod

typedef BSScrapArray<ModTuple> ScrapArray;
extern unsigned BSTArray_Add_PropertyModInfo(ScrapArray *self, const ModTuple &aValue);

struct PropertyDataVisitor {
  ExamineMenu *self;
  TBO_InstanceData **ppdata;
};
struct ModOnlyVisitor {
  bool *pFlag;
  PropertyDataVisitor *a;
};
struct ModVisitor {
  ModOnlyVisitor *b;
};
struct PropertyListVisitor {
  TBO_InstanceData **ppdata;
  const BridgeI **ppbridge;
  ScrapArray *arr;
};
extern void BGSObjectInstanceExtra_ForEachModIndexData_lambda_20f599ac(BGSObjectInstanceExtra *self, ModVisitor *fn);
extern void BGSObjectInstanceExtra_ForEachObjectModPropertyModAndRank_lambda_f287a051(BGSObjectInstanceExtra *self, PropertyListVisitor *fn,
                          TESBoundObject *apObject, bool abFlag);
extern void BGSObjectInstanceExtra_CreateBaseInstanceData(BGSObjectInstanceExtra *self,
                          TESBoundObject *apObject, SpData &arpInstanceData);

// src: PC_PDB_2019 0x140b1bda0
void ExamineMenu::CreatePropertyModList(BGSObjectInstanceExtra *pmodextra,
                                        const BridgeI *pbridge,
                                        ScrapArray &tmpArray,
                                        TESBoundObject *apObject,
                                        bool abModOnly) {
  if (abModOnly) {
    TBO_InstanceData *pmod = 0;
    if (pmodextra) {
      PropertyDataVisitor a = {this, &pmod};
      ModOnlyVisitor b = {&abModOnly, &a};
      ModVisitor c = {&b};
      abModOnly = false;
      BGSObjectInstanceExtra_ForEachModIndexData_lambda_20f599ac(pmodextra, &c);
      if (pmod) {
        PropertyListVisitor d = {&pmod, &pbridge, &tmpArray};
        BGSObjectInstanceExtra_ForEachObjectModPropertyModAndRank_lambda_f287a051(pmodextra, &d, apObject, true);
      }
    }
  } else if (pmodextra) {
    SpData spdata;
    BGSObjectInstanceExtra_CreateBaseInstanceData(pmodextra, apObject, spdata);
    unsigned count = pbridge->methods->GetCount(pbridge);
    for (unsigned i = 0; i < count; ++i) {
      PropValue kvalue;
      kvalue.type = 0xff;
      kvalue.v.p = 0;
      if (!pbridge->methods->GetValue(pbridge, i, spdata.ptr, kvalue))
        continue;
      ModTuple modInfo;
      const BridgeI::Methods *methods = pbridge->methods;
      modInfo.second.iValue = INT_MAX;
      modInfo.second.fValue = FLT_MAX;
      modInfo.second.fMultBy = FLT_MAX;
      modInfo.second.bMult = false;
      modInfo.first.Set(methods->GetName(pbridge, i), 0);
      float scale = pbridge->methods->GetScale(pbridge, i);
      int type = kvalue.type;
      switch (type) {
      case 0:
        modInfo.second.fValue = kvalue.v.f * scale;
        break;
      case 1:
        modInfo.second.fValue = (float)kvalue.v.i * scale;
        break;
      case 2:
        modInfo.second.Value.Set(kvalue.v.s, 0);
        break;
      default:
        continue;
      }
      if (modInfo.first.Length() != 0)
        BSTArray_Add_PropertyModInfo(&tmpArray, modInfo);
    }
  }
}
}   // namespace ns_ExamineMenu_CreatePropertyModList

// @f4 0x140b1c160  game/interface/menus/ExamineMenu.cpp:2117
namespace ns_ExamineMenu_NextItemPart {
struct Value;

struct ObjectInterface {
    void* unk00;
    void* movieRoot;
};

void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(ObjectInterface* objectInterface, Value* value, void* data);
bool Scaleform_GFx_Value_ObjectInterface_SetMember(ObjectInterface* objectInterface, void* data, const char* name, const Value* value, bool isDisplayObject);

struct Value {
    Value(int number) : objectInterface(0), type(3) { data.number = number; }
    ~Value()
    {
        if (IsManagedValue()) {
            Scaleform_GFx_Value_ObjectInterface_ObjectRelease(objectInterface, this, data.object);
        }
    }

    bool IsManagedValue() const { return (type >> 6) & 1; }
    bool IsDisplayObject() const { return (type & 0x8f) == 0xa; }
    bool SetMember(const char* name, const Value& value)
    {
        return Scaleform_GFx_Value_ObjectInterface_SetMember(objectInterface, data.object, name, &value, IsDisplayObject());
    }

    ObjectInterface* objectInterface;
    uint32_t type;
    union {
        int number;
        void* object;
    } data;
};

struct ListEntry {
    void* item;
    uint8_t type;
};

struct ComponentBuilderFunctor {
    ListEntry& operator[](uint32_t index) { return data[index]; }

    ListEntry* data;
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;
};

class ExamineMenu {
public:
    virtual void Unk_00();
    virtual void Call();
    virtual void MapCodeObjectFunctions();
    virtual void ProcessMessage();
    virtual void AdvanceMovie();
    virtual void PreDisplay();
    virtual void PostDisplay();
    virtual void PassesRenderConditionText();
    virtual void SetIsTopButtonBar();
    virtual void OnMenuStackChanged();
    virtual void OnMenuDisplayStateChanged();
    virtual void OnAddedToMenuStack();
    virtual void OnRemovedFromMenuStack();
    virtual void CanAdvanceMovie();
    virtual void CanHandleWhenDisabled();
    virtual void OnButtonEventRelease();
    virtual void CacheShaderFXQuadsForRenderer_Impl();
    virtual void TransferCachedShaderFXQuadsForRenderer();
    virtual void SetViewportRect();
    virtual void AppendShaderFXInfos();
    virtual void OnHideMenu();
    virtual void UpdateMenu();
    virtual void BuildCanceled();
    virtual void BuildConfirmed();
    virtual void GetWorkbenchHasInventory();
    virtual void QCurrentModChoiceData();
    virtual void ShowBuildFailureMessage();
    virtual void TryCreate();
    virtual void GetInventoryEntryEquipState();
    virtual void ShowCurrent3D();
    virtual void GetCurrentObj();
    virtual void FindWeaponMods();
    virtual void BuildPossibleModList();
    virtual void SwitchMod();
    virtual void NextItemPart();
    virtual void PreviousItemPart();
    virtual void AttachModToPreview();
    virtual void GetInitialObjectInstanceExtra();
    virtual void GetObjectInstanceExtra();
    virtual void GetItemExtraDataList();
    virtual void UpdateSelection();
    virtual void ResetHighlight();
    virtual void CreateModdedInventoryItem();
    virtual void RevertToInventoryItem();
    virtual void GetCurrentName();
    virtual void RenameCurrent();
    virtual void UpdateItemCard();
    virtual void UpdateItemList();
    virtual void GetBuildConfirmButtonLabel();
    virtual void GetBuildConfirmQuestion();
    virtual void GetCanRepairSelectedItem();
    virtual void GetCurrent3D();
    virtual bool CanNavigate();

    uint8_t unk08[0x110 - 0x8];
    uint8_t sounds[0x340 - 0x110];
    ComponentBuilderFunctor ComponentFunctor;
    uint8_t unk358[8];
    uint32_t ComponentFunctor_uiIndex;
    uint8_t unk364[4];
    uint32_t eInspectModeState;
    uint8_t unk36C[0x450 - 0x36c];
    uint32_t SlotObjects_iSize;
    uint8_t unk454[0xc];
    uint32_t uiSlotObjectIndex;
    uint8_t unk464[0x508 - 0x464];
    Value ModSlotList;
};

void Inventory3DManager_HighlightPart(void* sounds, uint32_t type);
void UIUtils_PlayMenuSound_char(const char* sound);

void ExamineMenu_NextItemPart(ExamineMenu* menu)
{
    if (menu->eInspectModeState == 0 && menu->CanNavigate()) {
        if (menu->ComponentFunctor.size) {
            if (--menu->ComponentFunctor_uiIndex == 0) {
                menu->ComponentFunctor_uiIndex = menu->ComponentFunctor.size;
            }
            Inventory3DManager_HighlightPart(menu->sounds, menu->ComponentFunctor[menu->ComponentFunctor_uiIndex - 1].type);
            Value index(menu->ComponentFunctor_uiIndex - 1);
            menu->ModSlotList.SetMember("selectedIndex", index);
        } else {
            if (!menu->SlotObjects_iSize) {
                return;
            }
            uint32_t selected = menu->uiSlotObjectIndex ? menu->uiSlotObjectIndex - 1 : menu->SlotObjects_iSize - 1;
            menu->uiSlotObjectIndex = selected;
            {
                Value index(selected);
                menu->ModSlotList.SetMember("selectedIndex", index);
            }
            menu->UpdateSelection();
        }
        UIUtils_PlayMenuSound_char("UIMenuFocus");
    }
}
}   // namespace ns_ExamineMenu_NextItemPart

// @f4 0x140b1c300  game/interface/menus/ExamineMenu.cpp:2088
namespace ns_ExamineMenu_PreviousItemPart {
namespace Scaleform {
namespace GFx {
// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Int = 3,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };
    union ValueUnion {
        int IValue;
        void* pData;
    };
    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        void ObjectRelease(Value* value, void* data);
    };
    Value(int v) : pObjectInterface(0), Type(VT_Int) { mValue.IValue = v; }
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

// Helpers of the menus.  src: PC_PDB_2019 (namespace name)
namespace UIUtils {
    // src: PC_PDB_2019 (bound name)
    void PlayMenuSound(const char* apSoundName);
}

// The 3D model of the item a menu shows.  src: PC_PDB_2019 (class name)
class Inventory3DManager {
public:
    // src: PC_PDB_2019 (bound name)
    void HighlightPart(unsigned int auiPart);
    uint8_t pad00[0x140];
};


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
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    // src: PC_PDB_2019 (slot name)
    virtual void HighlightWeaponPart();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    // src: PC_PDB_2019 (slot name)
    virtual bool GetCurrent3DLoaded();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    uint8_t pad08[0x108];
};

// The base of the crafting menus.  src: PC_PDB_2019 (class name and field names)
class WorkbenchMenuBase : public IMenu {
public:
    Inventory3DManager _3DModelManager;              // +110
    uint8_t pad250[0xf0];
};

// The menu that examines and modifies an item.  src: PC_PDB_2019 (class name and field names)
class ExamineMenu : public WorkbenchMenuBase {
public:
    // The parts of the item that can be highlighted, and the one highlighted.  src: PC_PDB_2019 (class name); layout
    // src: reasoned (the parts +0, their count +10, the index +20)
    struct ComponentBuilderFunctor {
        struct Part {
            NiAVObject* object;
            unsigned char partIndex;              // +08
        };
        Part* parts;                              // +00
        uint32_t partCapacity;
        uint32_t pad0C;
        uint32_t partCount;                       // +10
        uint8_t pad14[0xc];
        unsigned int uiCurrentPart;               // +20
        uint32_t pad24;
    };
    // The state of the inspect mode.  src: PC_PDB_2019 (enum name); value src: reasoned
    enum INSPECT_MODE_STATE {
        kInspectNone = 0,
    };

    // src: PC_PDB_2019 (bound name)
    virtual void PreviousItemPart();

    ComponentBuilderFunctor ComponentFunctor;        // +340
    INSPECT_MODE_STATE eInspectModeState;            // +368
    uint8_t pad36c[0xd4];
    struct SlotObjectArray {
        void* data;
        uint32_t capacity;
        uint32_t pad0C;
        uint32_t size;
        uint32_t pad14;
    } SlotObjects;                                   // +440
    uint8_t pad458[8];
    unsigned int uiSlotObjectIndex;                  // +460
    uint8_t pad464[0xa4];
    Scaleform::GFx::Value ModSlotList;               // +508
};

// Highlights the next part of the item in inspect mode, or else selects the next mod slot, wrapping around at the
// end.  src: PC_PDB_2019 0x140b1c300
void ExamineMenu::PreviousItemPart()
{
    if (eInspectModeState == kInspectNone && GetCurrent3DLoaded()) {
        if (ComponentFunctor.partCount) {
            ++ComponentFunctor.uiCurrentPart;
            if (ComponentFunctor.uiCurrentPart > ComponentFunctor.partCount) {
                ComponentFunctor.uiCurrentPart = 1;
            }
            _3DModelManager.HighlightPart(ComponentFunctor.parts[ComponentFunctor.uiCurrentPart - 1].partIndex);
            ModSlotList.SetMember("selectedIndex", Scaleform::GFx::Value(int(ComponentFunctor.uiCurrentPart - 1)));
            UIUtils::PlayMenuSound("UIMenuFocus");
        } else if (SlotObjects.size) {
            uiSlotObjectIndex = uiSlotObjectIndex >= SlotObjects.size - 1 ? 0 : uiSlotObjectIndex + 1;
            ModSlotList.SetMember("selectedIndex", Scaleform::GFx::Value(int(uiSlotObjectIndex)));
            HighlightWeaponPart();
            UIUtils::PlayMenuSound("UIMenuFocus");
        }
    }
}
}   // namespace ns_ExamineMenu_PreviousItemPart

// @f4 0x140b1c4b0  game/interface/menus/ExamineMenu.cpp:1915
#pragma push_macro("V")
namespace ns_ExamineMenu_AttachModToPreview {
namespace Scaleform {
namespace GFx {
class Value;

class ObjectInterface {
public:
  virtual ~ObjectInterface();
};

bool Scaleform_GFx_Value_ObjectInterface_GetMember(ObjectInterface *self, void *data, const char *name,
                   Value *value, bool isDisplayObject);
bool Scaleform_GFx_Value_ObjectInterface_GetElement(ObjectInterface *self, void *data, unsigned int idx,
                   Value *value);
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(ObjectInterface *self, Value *value, void *data);

class Value {
public:
  enum ValueType {
    VT_Undefined = 0,
    VT_Int = 3,
    VT_DisplayObject = 10,
    VTC_ManagedBit = 0x40,
    VTC_ConvertBit = 0x80,
    VTC_TypeMask = VTC_ConvertBit | 0x0f
  };

  union ValueUnion {
    double NValue;
    bool BValue;
    int32_t IValue;
    uint32_t UValue;
    const char *pString;
    void *pData;
  };

  Value() : pObjectInterface(0), Type(VT_Undefined) {}
  ~Value() {
    if (IsManagedValue())
      ReleaseManagedValue();
    Type = VT_Undefined;
  }

  bool IsManagedValue() const {
    return ((static_cast<uint32_t>(Type) >> 6) & 1) != 0;
  }
  bool IsDisplayObject() const {
    return (Type & VTC_TypeMask) == VT_DisplayObject;
  }
  int32_t GetInt() const { return mValue.IValue; }
  void ReleaseManagedValue() {
    Scaleform_GFx_Value_ObjectInterface_ObjectRelease(pObjectInterface, this, mValue.pData);
    pObjectInterface = 0;
  }
  bool GetMember(const char *name, Value *value) const {
    return Scaleform_GFx_Value_ObjectInterface_GetMember(pObjectInterface, mValue.pData, name, value,
                         IsDisplayObject());
  }
  bool GetElement(uint32_t index, Value *value) const {
    return Scaleform_GFx_Value_ObjectInterface_GetElement(pObjectInterface, mValue.pData, index, value);
  }

  ObjectInterface *pObjectInterface;
  ValueType Type;
  ValueUnion mValue;
  uint64_t DataAux;
};
} // namespace GFx
} // namespace Scaleform
using Scaleform::GFx::Value;

class TESBoundObject;
class Inventory3DManager;

extern BGSObjectInstanceExtra *BGSObjectInstanceExtra_MakeCopy(const BSExtraData &arCopy);
extern void VatsEffectControl_ClearTargets();
extern void VatsEffectControl_Disable(bool abClearTargets);
extern void Inventory3DManager_StoreModelPosition(Inventory3DManager *self);

class BSPointerHandle {
public:
  BSPointerHandle(const BSPointerHandle &other) : iHandleID(other.iHandleID) {}
  uint32_t iHandleID;
};
extern BSPointerHandle BSUntypedPointerHandle_21_5_hNull;

class BGSInventoryItem {
public:
  struct Stack;

  class StackDataCompareFunctor {
  public:
    virtual bool CompareData(const Stack &arStack) = 0;
    virtual bool UseDefaultStackIfNoMatch() const { return false; }
  };

  class CheckStackIDFunctor : public StackDataCompareFunctor {
  public:
    CheckStackIDFunctor(uint32_t auiTargetIndex) : uiTargetIndex(auiTargetIndex) {}
    virtual bool CompareData(const Stack &) { return uiTargetIndex-- == 0; }

    uint32_t uiTargetIndex;
  };

  class StackDataWriteFunctor {
  public:
    virtual void WriteDataImpl(TESBoundObject &arBaseObj, Stack &arStack) = 0;

    bool bShouldSplitStacks;
    bool bTransferEquippedToSplitStack;
  };

  TESBoundObject *pObject;
  void *pStackData;
};

extern bool BGSInventoryItem_FindAndWriteStackData(BGSInventoryItem *self,
                          BGSInventoryItem::StackDataCompareFunctor &arCompareFunc,
                          BGSInventoryItem::StackDataWriteFunctor &arWriteFunc,
                          bool abManualMerge, BSPointerHandle ahListOwner);

// The write functor of this menu, its vtable set by hand.
extern const void *ApplyChangesFunctor_vftable[];
struct ApplyChangesFunctor {
  const void *const *vtable;
  bool bShouldSplitStacks;
  bool bTransferEquippedToSplitStack;
  BGSObjectInstanceExtra *pExtra;
  TESBoundObject *pObj;
  BGSInventoryItem *pItem;
  int8_t iRank;
  bool bA;
  bool bB;
  int8_t iSlot;
};

struct SlotObject {
  NiAVObject *pObject;
  const BGSKeyword *pKeyword;
};

struct ModEntry {
  BGSInventoryItem *pItem;
  uint8_t pad[0x30];
};

#define V(n) virtual void Unk_##n();
class ExamineMenu {
public:
  V(00) V(01) V(02) V(03) V(04) V(05) V(06) V(07) V(08) V(09) V(0A) V(0B)
  V(0C) V(0D) V(0E) V(0F) V(10) V(11) V(12) V(13) V(14) V(15) V(16) V(17)
  V(18) V(19) V(1A) V(1B) V(1C)
  virtual void RefreshAttachments();                       // 0xe8
  V(1E) V(1F) V(20) V(21) V(22) V(23) V(24)
  virtual const BSExtraData *GetModExtra();                // 0x128
  V(26) V(27) V(28) V(29)
  virtual void CreateModdedInventoryItem();                                   // 0x150
  virtual void RevertToInventoryItem();                                   // 0x158

protected:
  virtual void AttachModToPreview(bool abStoreModelPosition);
  bool GetCurrentModSelected();

public:
  uint8_t pad08[0x108];
  uint8_t Inventory3D[0x1c0];
  ModEntry *pEntries;     // 0x2d0
  uint32_t uiEntriesCap;
  uint32_t uiCapPad;
  uint32_t uiEntriesSize; // 0x2e0
  uint32_t uiPad;
  uint32_t uiSelectedIndex; // 0x2e8
  uint8_t pad2ec[0x440 - 0x2ec];
  SlotObject *pSlotObjects; // 0x440
  uint32_t uiSlotCap;
  uint32_t uiSlotPad;
  uint32_t uiSlotCount;     // 0x450
  uint8_t pad454[0x460 - 0x454];
  uint32_t uiSlotObjectIndex; // 0x460
  uint8_t pad464[0x4e8 - 0x464];
  Value ModChoiceList;      // 0x4e8
  uint8_t pad508[0x548 - 0x508];
  BGSInventoryItem ModdedInventoryItem; // 0x548
  bool bQueueItemHighlight; // 0x558
  uint8_t pad559[0x598 - 0x559];
  const void *pNullMod;     // 0x598
  uint8_t pad5a0[0x5e0 - 0x5a0];
  const BGSKeyword *pKeyword; // 0x5e0
  uint8_t pad5e8[2];
  bool bHighlightStoredItem;  // 0x5ea
};

// src: PC_PDB_2019 0x140b1c4b0
void ExamineMenu::AttachModToPreview(bool abStoreModelPosition) {
  VatsEffectControl_ClearTargets();
  VatsEffectControl_Disable(true);
  if (uiSlotObjectIndex < uiSlotCount) {
    pKeyword = pSlotObjects[uiSlotObjectIndex].pKeyword;
    bHighlightStoredItem = true;
  }
  if (abStoreModelPosition)
    Inventory3DManager_StoreModelPosition(reinterpret_cast<Inventory3DManager *>(Inventory3D));
  uint32_t count = uiEntriesSize;
  if (uiSelectedIndex >= count)
    uiSelectedIndex = 0;
  if (count != 0) {
    if (pNullMod == 0 && GetCurrentModSelected()) {
      RevertToInventoryItem();
    } else {
      BGSInventoryItem *element = pEntries[uiSelectedIndex].pItem;
      CreateModdedInventoryItem();
      BGSObjectInstanceExtra *addMod =
          GetModExtra() ? BGSObjectInstanceExtra_MakeCopy(*GetModExtra()) : 0;
      BGSInventoryItem::CheckStackIDFunctor comparefunc(0);
      Value entryList;
      Value selectedIndex;
      Value elementValue;
      Value rank;
      if (ModChoiceList.GetMember("entryList", &entryList) &&
          ModChoiceList.GetMember("selectedIndex", &selectedIndex) &&
          selectedIndex.GetInt() >= 0 &&
          entryList.GetElement(selectedIndex.GetInt(), &elementValue) &&
          elementValue.GetMember("rank", &rank)) {
        ApplyChangesFunctor functor;
        functor.vtable = ApplyChangesFunctor_vftable;
        functor.bShouldSplitStacks = true;
        functor.bTransferEquippedToSplitStack = false;
        functor.pExtra = addMod;
        functor.pObj = ModdedInventoryItem.pObject;
        functor.pItem = element;
        functor.iRank = static_cast<int8_t>(rank.GetInt());
        functor.bA = false;
        functor.bB = false;
        functor.iSlot = -2;
        BGSInventoryItem_FindAndWriteStackData(&ModdedInventoryItem, comparefunc,
                      reinterpret_cast<BGSInventoryItem::StackDataWriteFunctor &>(functor),
                      false, BSUntypedPointerHandle_21_5_hNull);
      }
    }
    RefreshAttachments();
    bQueueItemHighlight = true;
  }
}
}   // namespace ns_ExamineMenu_AttachModToPreview
#pragma pop_macro("V")

// @f4 0x140b1c8c0  game/interface/menus/ExamineMenu.cpp:3679
namespace ns_ExamineMenu_GetObjectInstanceExtra {

extern void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);
extern void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);

struct ScopedReadLock {
    BSReadWriteLock* m_lock;
    ScopedReadLock(BSReadWriteLock* lock) : m_lock(lock) {
        BSReadWriteLock_LockForRead(m_lock);
    }
    ~ScopedReadLock() {
        if (m_lock) {
            BSReadWriteLock_UnlockRead(m_lock);
        }
    }
};

struct ExtraDataList {
    uint8_t unk00[8];
    uint8_t sub8[0x18];
    BSReadWriteLock lock20;
};

extern ExtraDataList* BGSInventoryItem_GetExtraDataAt(void** pp, int idx);
extern void* BaseExtraList_GetExtraData(void* sub, uint8_t key);

struct ObjB1c8c0 {
    virtual void vfn00();
    // 0x150 / 8 = 42
    uint8_t unk08[0x540];
    void* ptr548;
};

struct ObjB1c8c0VT {
    void* v[42];
    void (*vfn150)(ObjB1c8c0VT* self);
    void* ptr548;
};

// Wait: use proper virtual functions!
struct ExamineMenu {
    virtual void v0(); virtual void Call(); virtual void MapCodeObjectFunctions(); virtual void ProcessMessage(); virtual void AdvanceMovie();
    virtual void PreDisplay(); virtual void PostDisplay(); virtual void PassesRenderConditionText(); virtual void SetIsTopButtonBar(); virtual void OnMenuStackChanged();
    virtual void OnMenuDisplayStateChanged(); virtual void OnAddedToMenuStack(); virtual void OnRemovedFromMenuStack(); virtual void CanAdvanceMovie(); virtual void CanHandleWhenDisabled();
    virtual void OnButtonEventRelease(); virtual void CacheShaderFXQuadsForRenderer_Impl(); virtual void TransferCachedShaderFXQuadsForRenderer(); virtual void SetViewportRect(); virtual void AppendShaderFXInfos();
    virtual void OnHideMenu(); virtual void UpdateMenu(); virtual void BuildCanceled(); virtual void BuildConfirmed(); virtual void GetWorkbenchHasInventory();
    virtual void QCurrentModChoiceData(); virtual void ShowBuildFailureMessage(); virtual void TryCreate(); virtual void GetInventoryEntryEquipState(); virtual void ShowCurrent3D();
    virtual void GetCurrentObj(); virtual void FindWeaponMods(); virtual void BuildPossibleModList(); virtual void SwitchMod(); virtual void NextItemPart();
    virtual void PreviousItemPart(); virtual void AttachModToPreview(); virtual void GetInitialObjectInstanceExtra(); virtual void GetObjectInstanceExtra(); virtual void GetItemExtraDataList();
    virtual void HighlightWeaponPart(); virtual void ResetHighlight();
    virtual void vfn150();
    uint8_t unk08[0x540];
    void* ModdedInventoryItem_pObject;
};

// src: PC_PDB_2019 0x140b1c8c0
void* LocalFn(ExamineMenu* self) {
    if (!self->ModdedInventoryItem_pObject) {
        self->vfn150();
    }
    void** pp = self->ModdedInventoryItem_pObject ? &self->ModdedInventoryItem_pObject : 0;
    if (pp) {
        ExtraDataList* inner = BGSInventoryItem_GetExtraDataAt(pp, 0);
        if (inner) {
            ScopedReadLock guard(&inner->lock20);
            return BaseExtraList_GetExtraData(inner->sub8, 0x35);
        }
    }
    return 0;
}
}   // namespace ns_ExamineMenu_GetObjectInstanceExtra

// @f4 0x140b1c9f0  game/interface/menus/ExamineMenu.cpp:1972
namespace ns_ExamineMenu_HighlightWeaponPart {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

namespace Scaleform {
namespace GFx {

// A user-interface value: an interface, a type whose bit 6 marks managed data, and the data.
// src: f4decomp_symbols.json (Scaleform::GFx::Value::ObjectInterface)
class Value {
public:
    class ObjectInterface {
    public:
        void ObjectRelease(Value* val, void* pobj);
        bool GetMember(void* pdata, const char* name, Value* pval, bool isdobj) const;
    };

    enum ValueType {
        VT_Boolean = 2,
        VT_DisplayObject = 10,
        VTC_TypeMask = 0x8f
    };

    Value() : pObjectInterface(nullptr), Type(0) {}
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = 0;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsBool() const { return GetType() == VT_Boolean; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return ((Type >> 6) & 1) != 0; }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, pData);
        pObjectInterface = nullptr;
    }

    bool GetBool() const { return BValue; }
    bool GetMember(const char* name, Value* pval) const { return pObjectInterface->GetMember(pData, name, pval, IsDisplayObject()); }

    ObjectInterface* pObjectInterface;
    uint32_t Type;
    union {
        void* pData;
        bool BValue;
    };
    uint64_t DataAux;
};

}
}





// A smart pointer to a scene graph object.  src: PC_PDB_2019 NiPointer
template <class T>
class NiPointer {
public:
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    NiPointer(const NiPointer& arOther) : m_pObject(arOther.m_pObject)
    {
        T* pObject = arOther.m_pObject;
        if (pObject) {
            pObject->IncRefCount();
        }
        m_pObject = pObject;
    }
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    T* m_pObject;
};

// A BSTArray<NiPointer<NiAVObject> > on the heap allocator.  src: PC_PDB_2019 (BSTArray layout)
class Unknown_ObjectArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Add(const NiPointer<NiAVObject>& arItem)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(NiPointer<NiAVObject>));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            new (static_cast<NiPointer<NiAVObject>*>(data) + index) NiPointer<NiAVObject>(arItem);
        }
    }
};

// The parts that were not reparented.
extern Unknown_ObjectArray VatsEffectControl_EffectOccluders;


// One slot object: the 3D and its attach point keyword.  src: PC_PDB_2019 BSTTuple<NiAVObject*,BGSKeyword const*>
struct Unknown_SlotObject {
    NiAVObject* first;
    const BGSKeyword* second;
};

// src: PC_PDB_2019 (BSTArray layout)
struct Unknown_SlotArray {
    Unknown_SlotObject& operator[](uint32_t index) { return static_cast<Unknown_SlotObject*>(allocator.data)[index]; }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// src: f4decomp_symbols.json (BSShaderProperty::SetFlagRecurse)
class BSShaderProperty {
public:
    enum EShaderPropertyFlag {
        kVATSTargetDrawAll = 0x3b,
        kVATSTarget = 0x40
    };

    static bool SetFlagRecurse(NiAVObject* apObject, EShaderPropertyFlag aeFlag, bool abSet, bool abRecurse, EShaderPropertyFlag aeExtraFlag);
};

// The VATS highlights.  src: f4decomp_symbols.json
class VatsEffectControl {
public:
    static void ClearTargets();
    static void Disable(bool abImmediate);
};

// src: PC_PDB_2019 Inventory3DManager
class Inventory3DManager {
public:
    void CenterOnBoundCenter();

    uint64_t unk00;
};


// The menu that inspects an item.  src: PC_PDB_2019 ExamineMenu
class ExamineMenu {
public:
    virtual void Unk000();
    virtual void Call();
    virtual void MapCodeObjectFunctions();
    virtual void ProcessMessage();
    virtual void AdvanceMovie();
    virtual void PreDisplay();
    virtual void PostDisplay();
    virtual void PassesRenderConditionText();
    virtual void SetIsTopButtonBar();
    virtual void OnMenuStackChanged();
    virtual void OnMenuDisplayStateChanged();
    virtual void OnAddedToMenuStack();
    virtual void OnRemovedFromMenuStack();
    virtual void CanAdvanceMovie();
    virtual void CanHandleWhenDisabled();
    virtual void OnButtonEventRelease();
    virtual void CacheShaderFXQuadsForRenderer_Impl();
    virtual void TransferCachedShaderFXQuadsForRenderer();
    virtual void SetViewportRect();
    virtual void AppendShaderFXInfos();
    virtual void OnHideMenu();
    virtual void UpdateMenu();
    virtual void BuildCanceled();
    virtual void BuildConfirmed();
    virtual void GetWorkbenchHasInventory();
    virtual void QCurrentModChoiceData();
    virtual void ShowBuildFailureMessage();
    virtual void TryCreate();
    virtual void GetInventoryEntryEquipState();
    virtual void ShowCurrent3D();
    virtual void GetCurrentObj();
    virtual void FindWeaponMods();
    virtual void BuildPossibleModList();
    virtual void SwitchMod();
    virtual void NextItemPart();
    virtual void PreviousItemPart();
    virtual void AttachModToPreview();
    virtual void GetInitialObjectInstanceExtra();
    virtual void GetObjectInstanceExtra();
    virtual void GetItemExtraDataList();
    virtual void Unk140();
    virtual void ResetHighlight();
    virtual void CreateModdedInventoryItem();
    virtual void RevertToInventoryItem();
    virtual void GetCurrentName();
    virtual void RenameCurrent();
    virtual void UpdateItemCard();
    virtual void UpdateItemList();
    virtual void GetBuildConfirmButtonLabel();
    virtual void GetBuildConfirmQuestion();
    virtual void GetCanRepairSelectedItem();
    virtual NiAVObject* GetCurrent3D();

protected:
    virtual void HighlightWeaponPart();

    void RecursiveWeaponTree(NiNode* apNode);
    void RecursiveWeaponTreeReparentedOnly(NiNode* apNode, NiNode* apDesiredParent, bool aFoundOrigin);

public:
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    Scaleform::GFx::Value MenuObj;
    uint64_t pUIMovie_pObject;
    uint64_t CustomRendererName_pData;
    uint64_t MenuName_pData;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t ShaderFXObjectsA_pBuffer;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t pFilterHolder__Myptr;
    uint64_t pButtonHintBar_mc__Myptr;
    uint64_t CachedColorFXInfosA_pBuffer;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t CachedBackgroundFXInfosA_pBuffer;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t MenuHUDMode_AlignedBuffer;
    uint64_t unk0d8;
    uint64_t spSharedContainerRef_m_pObject;
    uint64_t spWorkbenchContainerRef_m_pObject;
    uint64_t SharedContainersA_pBuffer;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    Inventory3DManager _3DModelManager;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t _3DModelManager_LoadedModelsA_pBuffer;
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
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t _3DModelManager_spLoadTask_m_pObject;
    uint64_t _3DModelManager_pTempRef;
    uint64_t _3DModelManager_spOriginalExtra_pPtr;
    uint64_t _3DModelManager_str3DRendererName_pData;
    uint64_t _3DModelManager_QueuedDisplayItem_pObject;
    uint64_t _3DModelManager_QueuedDisplayItem_spStackData_pPtr;
    uint64_t unk1e8;
    uint64_t _3DModelManager_pItemBase;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t _3DModelManager_DisableRendererUsers_pTerminator;
    uint64_t unk220;
    uint64_t _3DModelManager_DisableRendererUsers_pTable;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t OptimizedAutoBuildInv_pSinksA_pBuffer;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t OptimizedAutoBuildInv_pPendingRegistersA_pBuffer;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t OptimizedAutoBuildInv_pPendingUnregistersA_pBuffer;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t OptimizedAutoBuildInv_DataA_pBuffer;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t ModChoiceArray_pBuffer;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    NiPointer<TESObjectREFR> spWorkbenchRef;
    uint64_t spRecipeExtraDataList_pPtr;
    uint64_t spdbItem3DGeometry_m_pObject;
    uint64_t QueuedCraftingComponentsA_pBuffer;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t uiSoundTimer;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t ComponentFunctor_Components_pBuffer;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t ComponentFunctor_pObject;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t InvInterface_pSinksA_pBuffer;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t InvInterface_pPendingRegistersA_pBuffer;
    uint64_t unk398;
    uint64_t unk3a0;
    uint64_t InvInterface_pPendingUnregistersA_pBuffer;
    uint64_t unk3b0;
    uint64_t unk3b8;
    uint64_t unk3c0;
    uint64_t unk3c8;
    uint64_t InvInterface_StackedEntriesA_pBuffer;
    uint64_t unk3d8;
    uint64_t unk3e0;
    uint64_t unk3e8;
    uint64_t unk3f0;
    uint64_t unk3f8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t ScrappableItemsMap_pTerminator;
    uint64_t unk418;
    uint64_t ScrappableItemsMap_pTable;
    uint64_t ScrappingArrayA_pBuffer;
    uint64_t unk430;
    uint64_t unk438;
    Unknown_SlotArray SlotObjects;
    uint64_t spExtraDataList;
    uint32_t uiSlotObjectIndex;
};

// Highlights the selected weapon part in the inspected 3D, when the menu asks for it.
// src: PC_PDB_2019 0x140b1c9f0
void ExamineMenu::HighlightWeaponPart()
{
    if (spWorkbenchRef.m_pObject) {
        Scaleform::GFx::Value shouldHighlight;
        if (MenuObj.GetMember("shouldHighlight", &shouldHighlight) && shouldHighlight.IsBool() && shouldHighlight.GetBool()) {
            BSShaderProperty::SetFlagRecurse(GetCurrent3D(), BSShaderProperty::kVATSTargetDrawAll, true, true, BSShaderProperty::kVATSTarget);
            VatsEffectControl::ClearTargets();
            VatsEffectControl::Disable(true);
            NiNode* pSelected;
            if (SlotObjects.base.size && uiSlotObjectIndex < SlotObjects.base.size) {
                pSelected = SlotObjects[uiSlotObjectIndex].first->IsNode();
            } else {
                pSelected = nullptr;
            }
            for (uint32_t i = 0; i < SlotObjects.base.size; ++i) {
                NiNode* pNode = SlotObjects[i].first->IsNode();
                if (pNode && pNode == pSelected) {
                    RecursiveWeaponTree(pSelected);
                } else {
                    VatsEffectControl_EffectOccluders.Add(NiPointer<NiAVObject>(SlotObjects[i].first));
                    RecursiveWeaponTreeReparentedOnly(pNode, pSelected, false);
                }
            }
            RecursiveWeaponTreeReparentedOnly(GetCurrent3D()->IsNode(), pSelected, false);
        }
        _3DModelManager.CenterOnBoundCenter();
    }
}
}   // namespace ns_ExamineMenu_HighlightWeaponPart

// @f4 0x140b1cc90  game/interface/menus/ExamineMenu.cpp:2020
namespace ns_ExamineMenu_RecursiveWeaponTree {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Instance_cbuffer;
    }

    // src: PC_PDB_2019 (bound names)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    void Deallocate(void* block, bool aligned);

protected:
    // src: PC_PDB_2019 (bound name)
    static void UpdateInitState(char* instance, unsigned int* state);

    // The singleton and its init state (2 when ready).  src: reasoned
    static MemoryManager MemoryManager_Instance_cbuffer;
    static unsigned int MemoryManager_Instance_uiinitFence;
};

class NiNode;

// A Gamebryo object with a name and extra data.  src: PC_PDB_2019 (class name); layout src: modding community
// (CommonLibF4: the name at +10)
class NiObjectNET {
public:
    virtual ~NiObjectNET();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    // The object as a node, or null.  src: modding community (CommonLibF4 NiObject::IsNode)
    virtual NiNode* IsNode();

    // src: PC_PDB_2019 (bound name)
    NiExtraData* GetExtraData(const BSFixedString& kKey) const;

    const BSFixedString& GetName() const { return m_kName; }

    uint8_t pad08[8];
    BSFixedString m_kName;     // +10
};
// An object of the scene graph.  src: PC_PDB_2019 (class name)
class NiAVObject : public NiObjectNET {
};
// An array of Gamebryo objects.  src: PC_PDB_2019 (class name); layout src: modding community (Gamebryo NiTArray)
template <class T>
class NiTObjectArray {
public:
    virtual ~NiTObjectArray();
    unsigned int GetSize() const { return m_usSize; }
    const T& GetAt(unsigned int i) const { return m_pBase[i]; }

    T* m_pBase;                // +08
    uint16_t m_usMaxSize;      // +10
    uint16_t m_usSize;         // +12
};
// A node of the scene graph with children.  src: PC_PDB_2019 (class name and field names)
class NiNode : public NiAVObject {
public:
    unsigned int GetArrayCount() const { return m_kChildren.GetSize(); }
    NiAVObject* GetAt(unsigned int i) const { return m_kChildren.GetAt(i); }

    uint8_t pad18[0x108];
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;   // +120
};

// The name of the extra data that keeps a part out of the VATS highlight.  src: reasoned
extern BSFixedString BSConnectPoint_ChildOrigin_TagS;

// A part of the examined item that VATS can highlight.  src: PC_PDB_2019 (class name)
class VatsEffectTarget {
public:
    // src: PC_PDB_2019 (bound names)
    VatsEffectTarget(NiAVObject* apObject);
    ~VatsEffectTarget();

    static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
    static void operator delete(void* block) { MemoryManager::GetSingleton().Deallocate(block, false); }

    long refCount;
    uint8_t pad04[0xa4];
};

// The reference count policy of an object that holds its own count.  src: PC_PDB_2019 (class name)
template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* ptr) { _InterlockedIncrement(&ptr->refCount); }
};
// A counted pointer; the last release deletes the object.  src: PC_PDB_2019 (class name)
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    explicit BSTSmartPointer(T* rhs) : ptr(rhs)
    {
        if (ptr) {
            RefManager<T>::Acquire(ptr);
        }
    }
    ~BSTSmartPointer()
    {
        T* old = ptr;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            delete old;
        }
    }
    T* ptr;
};

// The VATS highlight of the examined item.  src: PC_PDB_2019 (class name)
class VatsEffectControl {
public:
    // src: PC_PDB_2019 (bound name)
    static void AddTarget(const BSTSmartPointer<VatsEffectTarget>& aspTarget);
};


// The menu that examines and modifies an item.  src: PC_PDB_2019 (class name)
class ExamineMenu : public IMenu {
protected:
    // src: PC_PDB_2019 (bound name)
    void RecursiveWeaponTree(NiNode* apNode);
};

// Walks the item's scene graph and makes a VATS highlight target of each leaf, skipping objects marked to be left
// out and nodes whose names start with "P-".  src: PC_PDB_2019 0x140b1cc90
void ExamineMenu::RecursiveWeaponTree(NiNode* apNode)
{
    for (unsigned int i = 0; i < apNode->GetArrayCount(); ++i) {
        NiAVObject* child = apNode->GetAt(i);
        if (child) {
            NiNode* node = child->IsNode();
            if (!child->GetExtraData(BSConnectPoint_ChildOrigin_TagS)) {
                bool isPartNode = node && strlen(node->GetName().QString()) > 2 && node->GetName().QString()[0] == 'P' &&
                                  node->GetName().QString()[1] == '-';
                if (!node) {
                    BSTSmartPointer<VatsEffectTarget> sptarget(new VatsEffectTarget(child));
                    VatsEffectControl::AddTarget(sptarget);
                } else if (!isPartNode) {
                    RecursiveWeaponTree(node);
                }
            }
        }
    }
}
}   // namespace ns_ExamineMenu_RecursiveWeaponTree

// @f4 0x140b1ce50  game/interface/menus/ExamineMenu.cpp:2048
namespace ns_ExamineMenu_RecursiveWeaponTreeReparentedOnly {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};


extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

// MemoryManager::UpdateInitState.  src: f4decomp_symbols.json
void MemoryManager_UpdateInitState(MemoryManager* apManager, uint32_t* apState);

class NiNode;


// The base of the scene graph objects.  src: PC_PDB_2019 NiObject, RTTI (vtable order)
class NiObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
};

// The extra data that names the node a part was moved to.
class Unknown_ParentExtra : public NiExtraData {
public:
    uint64_t unk18;
    NiNode* pParent;
};

// A named scene graph object.  src: PC_PDB_2019 NiObjectNET
class NiObjectNET : public NiObject {
public:
    NiExtraData* GetExtraData(const BSFixedString& arKey) const;

    BSFixedString m_kName;
    NiTimeController* m_spControllers;
    NiExtraDataContainer* pExtra;
};

// A scene graph object with a transform.  src: PC_PDB_2019 NiAVObject
class NiAVObject : public NiObjectNET {
};


// An array of children.  src: PC_PDB_2019 NiTObjectArray<NiPointer<NiAVObject> >
class Unknown_ChildArray {
public:
    virtual ~Unknown_ChildArray();

    NiAVObject** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

// A scene graph node.  src: PC_PDB_2019 NiNode
class NiNode : public NiAVObject {
public:
    uint64_t m_pkParent;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t m_spCollisionObject_m_pObject;
    uint64_t m_uFlags_Flags;
    uint64_t uiUserData;
    uint64_t unk118;
    Unknown_ChildArray m_kChildren;
};

// A BSTArray<NiPointer<NiAVObject> > on the heap allocator.  src: PC_PDB_2019 (BSTArray layout)
class Unknown_ObjectArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Add(const NiPointer<NiAVObject>& arItem)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(NiPointer<NiAVObject>));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            new (static_cast<NiPointer<NiAVObject>*>(data) + index) NiPointer<NiAVObject>(arItem);
        }
    }
};

// The highlight of one object in VATS.  src: PC_PDB_2019 VatsEffectTarget
class VatsEffectTarget {
public:
    explicit VatsEffectTarget(NiAVObject* apObject);
    ~VatsEffectTarget();

    static void* operator new(size_t auiSize)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Instance_cbuffer.Allocate(auiSize, 0, false);
    }
    static void operator delete(void* apBlock)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(apBlock, false);
    }

    uint32_t uiRefCount;
    uint32_t unk004;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t Parts_SegmentDeltas_pTerminator;
    uint64_t unk058;
    uint64_t Parts_SegmentDeltas_pTable;
    uint64_t Parts_BaseBoneName_pData;
    uint64_t SavedSegmentStates_pBuffer;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t QueryResults;
    uint64_t unk0a0;
};

// A BSTSmartPointer<VatsEffectTarget>.  src: PC_PDB_2019 BSTSmartPointer
class Unknown_TargetPtr {
public:
    explicit Unknown_TargetPtr(VatsEffectTarget* apObject) : pObject(apObject)
    {
        if (pObject) {
            _InterlockedIncrement(reinterpret_cast<long*>(&pObject->uiRefCount));
        }
    }
    ~Unknown_TargetPtr()
    {
        VatsEffectTarget* pTarget = pObject;
        if (pTarget && _InterlockedDecrement(reinterpret_cast<long*>(&pTarget->uiRefCount)) == 0) {
            delete pTarget;
        }
    }

    VatsEffectTarget* pObject;
};

// The VATS highlights.  src: f4decomp_symbols.json
class VatsEffectControl {
public:
    // VatsEffectControl::AddTarget.  src: f4decomp_symbols.json
    static void AddTarget(const Unknown_TargetPtr& arTarget);
};

// The extra data key of a reparented part, and the parts that were not reparented.
extern BSFixedString BSConnectPoint_ChildOrigin_TagS;
extern Unknown_ObjectArray VatsEffectControl_EffectOccluders;

// The menu that inspects an item.  src: PC_PDB_2019 ExamineMenu
class ExamineMenu {
protected:
    void RecursiveWeaponTreeReparentedOnly(NiNode* apNode, NiNode* apDesiredParent, bool aFoundOrigin);
};

// src: PC_PDB_2019 0x140b1ce50
void ExamineMenu::RecursiveWeaponTreeReparentedOnly(NiNode* apNode, NiNode* apDesiredParent, bool aFoundOrigin)
{
    for (uint32_t i = 0; i < apNode->m_kChildren.m_usSize; ++i) {
        bool bFound = aFoundOrigin;
        NiAVObject* pChild = apNode->m_kChildren.m_pBase[i];
        if (pChild) {
            NiNode* pChildNode = pChild->IsNode();
            Unknown_ParentExtra* pExtra = static_cast<Unknown_ParentExtra*>(pChild->GetExtraData(BSConnectPoint_ChildOrigin_TagS));
            if (pExtra && pExtra->pParent == apDesiredParent) {
                bFound = true;
            }
            bool bIsPart = pChildNode && strlen(pChildNode->m_kName.QString()) > 2 && pChildNode->m_kName.QString()[0] == 'P'
                && pChildNode->m_kName.QString()[1] == '-';
            if (bFound) {
                Unknown_TargetPtr sptarget(new VatsEffectTarget(pChild));
                VatsEffectControl::AddTarget(sptarget);
                return;
            }
            if (!pChildNode) {
                VatsEffectControl_EffectOccluders.Add(NiPointer<NiAVObject>(pChild));
            } else if (!bIsPart) {
                RecursiveWeaponTreeReparentedOnly(pChildNode, apDesiredParent, false);
            }
        }
    }
}
}   // namespace ns_ExamineMenu_RecursiveWeaponTreeReparentedOnly

// @f4 0x140b1d660  game/interface/menus/ExamineMenu.cpp:3767
namespace ns_ExamineMenu_CreateModdedInventoryItem {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Instance_cbuffer;
    }

    // src: PC_PDB_2019 (bound name)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);

protected:
    // src: PC_PDB_2019 (bound name)
    static void UpdateInitState(char* instance, unsigned int* state);

    // The singleton and its init state (2 when ready).  src: PC_PDB_2019 (cbuffer, uiinitFence)
    static MemoryManager MemoryManager_Instance_cbuffer;
    static unsigned int MemoryManager_Instance_uiinitFence;
};

// The counting policy of a counted pointer.  src: PC_PDB_2019 (class name)
template <class T>
struct BSTSmartPointerIntrusiveRefCount {
};
// A counted pointer.  src: PC_PDB_2019 (class name)
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    // src: PC_PDB_2019 (bound name)
    const BSTSmartPointer& operator=(T* rhs);
    T* ptr;
};

// The extra data of a reference or a stack.  src: PC_PDB_2019 (class name); size src: reasoned (0x28)
class ExtraDataList {
public:
    // src: PC_PDB_2019 (bound names)
    ExtraDataList();
    void CopyList(const ExtraDataList* source);

    uint8_t pad00[0x28];
};

// The kinds of forms.  src: PC_PDB_2019 (enum name); value src: modding community (CommonLibF4)
enum ENUM_FORM_ID {
    kAMMO = 0x2c,
};

// A record of the game's data.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class TESForm {
public:
    virtual ~TESForm();
    uint8_t pad08[0x12];
    uint8_t formType;         // +1A
};
class TESBoundObject : public TESForm {
};

// An item in an inventory.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class BGSInventoryItem {
public:
    // src: PC_PDB_2019 (bound name)
    const ExtraDataList* GetExtraDataAt(unsigned int index) const;
    // One stack of the item.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
    class Stack {
    public:
        uint8_t pad00[0x18];
        BSTSmartPointer<ExtraDataList> spExtra;   // +18
        unsigned int count;                       // +20
    };

    // Sets the object, the count and the extra data of the item.  src: reasoned
    void Set(TESBoundObject* newObject, unsigned int count, ExtraDataList* extra)
    {
        object = newObject;
        if (stackData) {
            stackData->count = count;
        }
        if (stackData) {
            stackData->spExtra = extra;
        }
    }

    TESBoundObject* object;   // +00
    Stack* stackData;         // +08
};

class InventoryUserUIInterfaceEntry;

// The lambda that adds up the counts of an entry's stacks, written as a class named after its type (lambda types
// cannot be named).  src: PC_PDB_2019 (class name)
struct _lambda_2b82c6cd2b376296f24f961b4c377aaf_ {
    unsigned int& count;
};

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
    // InventoryUserUIInterfaceEntry::ForEachEntryStack<lambda>  // src: PC_PDB_2019 0x140b2b9a0
    void ForEachEntryStack(_lambda_2b82c6cd2b376296f24f961b4c377aaf_& functor) const;

    unsigned int handle;                     // +00
    uint32_t pad04;
    uint32_t stackCapacity;                  // +08  high bit: the indexes are stored here
    uint32_t stackCount;                     // +0C
    union {
        uint16_t* heapStacks;
        uint16_t localStacks[4];
    };                                       // +10
    uint8_t pad18[8];
};
// The entry used for an index out of range.  src: reasoned
extern InventoryUserUIInterfaceEntry InventoryUserUIInterface_INVALID_ENTRY;

// The entries of one inventory as a menu lists them.  src: PC_PDB_2019 (class name); layout src: reasoned (the
// entries at +60, a flag at +78)
class InventoryUserUIInterface {
public:
    // The entry at an index, or the empty one.  src: reasoned
    const InventoryUserUIInterfaceEntry& GetEntry(int index) const
    {
        return !updating && index >= 0 && unsigned int(index) < entryCount ? entries[unsigned int(index)]
                                                                            : InventoryUserUIInterface_INVALID_ENTRY;
    }

    uint8_t pad00[0x60];
    InventoryUserUIInterfaceEntry* entries;   // +60
    uint32_t entryCapacity;
    uint32_t pad6C;
    uint32_t entryCount;                      // +70
    uint32_t pad74;
    bool updating;                            // +78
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

// A menu.  src: PC_PDB_2019 (class name)
class IMenu {
public:
    virtual ~IMenu();
    uint8_t pad08[0x368];
};

// The menu that examines and modifies an item.  src: PC_PDB_2019 (class name)
class ExamineMenu : public IMenu {
protected:
    // src: PC_PDB_2019 (bound names)
    virtual void CreateModdedInventoryItem();
    int GetSelectedIndex() const;

public:
    InventoryUserUIInterface InvInterface;               // +370  src: PC_PDB_2019 (field names)
    uint8_t pad3F0[0x68];
    BSTSmartPointer<ExtraDataList> spExtraDataList;      // +458
    uint8_t pad460[0xe8];
    BGSInventoryItem ModdedInventoryItem;                // +548
};

// Builds the item the menu modifies from the selected entry: its object, a copy of the first stack's extra data
// and the count (every stack's count for ammunition, otherwise 1).
// src: PC_PDB_2019 0x140b1d660
void ExamineMenu::CreateModdedInventoryItem()
{
    const InventoryUserUIInterfaceEntry& entry = InvInterface.GetEntry(GetSelectedIndex());
    const BGSInventoryItem* item = BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface->RequestInventoryItem(entry.handle);
    if (item) {
        void* memory = MemoryManager::GetSingleton().Allocate(sizeof(ExtraDataList), 0, false);
        ExtraDataList* extra = memory ? new (memory) ExtraDataList : 0;
        if (item->GetExtraDataAt(entry.GetFirstStack())) {
            extra->CopyList(item->GetExtraDataAt(entry.GetFirstStack()));
        }
        unsigned int count = 0;
        if (item->object && item->object->formType == kAMMO) {
            count = 0;
            _lambda_2b82c6cd2b376296f24f961b4c377aaf_ lambda = { count };
            entry.ForEachEntryStack(lambda);
        } else {
            count = 1;
        }
        ModdedInventoryItem.Set(item->object, count,
            extra ? extra : const_cast<ExtraDataList*>(item->GetExtraDataAt(entry.GetFirstStack())));
    } else {
        ModdedInventoryItem.Set(0, 0, spExtraDataList.ptr);
    }
}
}   // namespace ns_ExamineMenu_CreateModdedInventoryItem

// @f4 0x140b1db00  game/interface/menus/ExamineMenu.cpp:2720
namespace ns_ExamineMenu_UpdateItemSelectList {
namespace Scaleform {
namespace GFx {
// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Int = 3,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        int IValue;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(int v) : pObjectInterface(0), Type(VT_Int) { mValue.IValue = v; }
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
    int GetInt() const { return mValue.IValue; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

// A Scaleform movie.  src: PC_PDB_2019 (class name)
class Movie {
public:
    // src: PC_PDB_2019 (bound name)
    void CreateArray(Value* value);
};
}  // namespace GFx
}  // namespace Scaleform


// The engine's containers.  src: PC_PDB_2019 (namespace name)
namespace BSContainer {
    // Whether a visit goes on.  src: PC_PDB_2019 (enum name); values src: reasoned
    enum ForEachResult {
        kStop = 0,
        kContinue = 1,
    };
}

// A form and a count, as kept in a recipe's component list.  src: PC_PDB_2019 (class name BSTTuple)
template <class A, class B>
struct BSTTuple {
    A first;
    B second;
};

// A list of components.  src: reasoned (a BSTArray: data +0, capacity +8, size +10)
struct ComponentArray {
    typedef BSTTuple<TESForm*, unsigned int> value_type;
    value_type* begin() const { return size == 0 ? 0 : data; }
    value_type* end() const { return size == 0 ? 0 : data + size; }
    value_type* data;
    uint32_t capacity;
    uint32_t pad0C;
    uint32_t size;
};

// The Scaleform callback side of a menu.  src: PC_PDB_2019 (class name and virtual order)
class SWFToCodeFunctionHandler {
public:
    virtual ~SWFToCodeFunctionHandler();
};

// A menu.  src: PC_PDB_2019 (class name)
class IMenu : public SWFToCodeFunctionHandler {
public:
    uint8_t pad08[0x18];
    Scaleform::GFx::Value menuObj;               // +20
    Scaleform::GFx::Movie* uiMovie;              // +40
};

// The base of the crafting menus.  src: PC_PDB_2019 (class name); layout src: reasoned
class WorkbenchMenuBase : public IMenu {
public:
    // One possible modification.  src: PC_PDB_2019 (class name); layout src: reasoned (0x38 bytes)
    struct ModChoiceData {
        uint8_t pad00[0x10];
        ComponentArray* requiredItems;           // +10
        uint8_t pad18[0x20];
    };

    uint8_t pad48[0x288];
    struct {
        ModChoiceData* data;
        uint32_t capacity;
        uint32_t pad0C;
        uint32_t size;
    } modChoiceArray;                            // +2D0
    uint32_t modChoiceIndex;                     // +2E8
};

class ExamineMenu;

// The lambda that adds one required component to the lists, written as a class named after its type (lambda types
// cannot be named); it calls its out-of-line body.  src: PC_PDB_2019 (class name)
struct _lambda_a53904bf36f58ee2e3a05f6d6e838a85_ {
    ExamineMenu* menu;
    Scaleform::GFx::Value* itemArray;
    int* uicount;
    Scaleform::GFx::Value* categoryName;
    BSContainer::ForEachResult operator()(TESForm* form, unsigned int number) { return ExamineMenu_lambda_a53904bf_operator_call(form, number); }
    // _lambda_a53904bf36f58ee2e3a05f6d6e838a85_::operator()  // src: PC_PDB_2019 0x140b25290
    BSContainer::ForEachResult ExamineMenu_lambda_a53904bf_operator_call(TESForm* form, unsigned int number);
};

// The menu that examines and modifies an item.  src: PC_PDB_2019 (class name)
class ExamineMenu : public WorkbenchMenuBase {
public:
    // src: PC_PDB_2019 (bound name)
    void UpdateItemSelectList();

    uint8_t pad2F0[0x2b0];
    Scaleform::GFx::Value RequirementsList;      // +5A0  src: PC_PDB_2019 (field name)
    Scaleform::GFx::Value ItemSelectList;        // +5C0  src: PC_PDB_2019 (field name)
};

// Lists the components the selected modification needs and passes them, with the category names and the item
// filter of the selected category, to the item selection list.
// src: PC_PDB_2019 0x140b1db00
void ExamineMenu::UpdateItemSelectList()
{
    if (modChoiceArray.size > 0) {
        int uicount = 0;
        Scaleform::GFx::Value itemArray;
        Scaleform::GFx::Value categoryName;
        uiMovie->CreateArray(&itemArray);
        uiMovie->CreateArray(&categoryName);
        {
            _lambda_a53904bf36f58ee2e3a05f6d6e838a85_ lambda = { this, &itemArray, &uicount, &categoryName };
            if (modChoiceIndex < modChoiceArray.size) {
                ComponentArray* items = modChoiceArray.data[modChoiceIndex].requiredItems;
                if (items) {
                    BSContainer::ForEachResult result = BSContainer::kContinue;
                    ComponentArray::value_type* it = items->begin();
                    ComponentArray::value_type* end = items->end();
                    for (; it != end; ++it) {
                        result = lambda(it->first, it->second);
                        if (result == BSContainer::kStop) {
                            break;
                        }
                    }
                }
            }
        }
        Scaleform::GFx::Value selectedIndex;
        RequirementsList.GetMember("selectedIndex", &selectedIndex);
        Scaleform::GFx::Value filterer;
        ItemSelectList.GetMember("filterer", &filterer);
        int selected = selectedIndex.GetInt();
        int index = 0;
        if (selected >= 0) {
            index = selected;
        }
        filterer.SetMember("itemFilter", Scaleform::GFx::Value(1 << index));
        ItemSelectList.SetMember("filterer", filterer);
        ItemSelectList.SetMember("entryList", itemArray);
        ItemSelectList.SetMember("CategoryNameList", categoryName);
    }
}
}   // namespace ns_ExamineMenu_UpdateItemSelectList

// @f4 0x140b1de10  game/interface/menus/ExamineMenu.cpp:2896
namespace ns_ExamineMenu_ItemSelect {
// src: PC_PDB_2019 0x140b1de10 (function name, parameter and locals)
// src: PDB 1.10.155 (class, struct, member, enumerator and layout of the stand-in types; untouched ranges are gaps named by their offset)

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apMemory)
{
    MemoryManager::Instance().Deallocate(apMemory, false);
}

namespace Scaleform
{
    namespace GFx
    {
        // src: PDB 1.10.155 (class Value: the script value, its layout and the members the code uses)
        class Value
        {
        protected:
            enum ValueTypeControl
            {
                VTC_ManagedBit = 0x40,
                VTC_TypeMask = 0x8f
            };

            class ObjectInterface
            {
            public:
                // src: PDB 1.10.155 (class ArrVisitor: the virtual destructor and the visit of one element)
                class ArrVisitor
                {
                public:
                    virtual ~ArrVisitor() {}
                    virtual void Visit(unsigned int auiIndex, const Value& arValue) = 0;
                };

                void ObjectAddRef(Value* apValue, void* apData);
                void ObjectRelease(Value* apValue, void* apData);
                bool GetMember(void* apData, const char* apName, Value* apValue, bool abDisplayObject) const;
                bool SetMember(void* apData, const char* apName, const Value& arValue, bool abDisplayObject);
                bool Invoke(void* apData, Value* apResult, const char* apName, const Value* apArgs, unsigned __int64 auiArgCount,
                            bool abDisplayObject);
                bool GetElement(void* apData, unsigned int auiIndex, Value* apValue) const;
                void VisitElements(void* apData, ArrVisitor* apVisitor, unsigned int auiIndex, int aiCount) const;
            };

        public:
            enum ValueType
            {
                VT_Undefined = 0x00,
                VT_UInt = 0x04,
                VT_DisplayObject = 0x0a
            };

            // our own name for the library's public alias of the element visitor class
            typedef ObjectInterface::ArrVisitor ElementVisitor;

            Value() : pObjectInterface(0), Type(VT_Undefined) {}

            Value(const Value& arSource) : pObjectInterface(0), Type(arSource.Type)
            {
                mValue = arSource.mValue;
                DataAux = arSource.DataAux;
                if (arSource.IsManagedValue()) AcquireManagedValue(arSource);
            }

            ~Value()
            {
                if (IsManagedValue()) ReleaseManagedValue();
                Type = VT_Undefined;
            }

            __forceinline ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
            __forceinline bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
            __forceinline long GetInt() const { return mValue.IValue; }
            __forceinline unsigned long GetUInt() const { return mValue.UIValue; }

            __forceinline void SetUInt(unsigned long auiValue)
            {
                ChangeType(VT_UInt);
                mValue.UIValue = auiValue;
            }

            __forceinline bool GetMember(const char* apName, Value* apValue) const
            {
                return pObjectInterface->GetMember(mValue.pData, apName, apValue, IsDisplayObject());
            }

            __forceinline bool SetMember(const char* apName, const Value& arValue)
            {
                return pObjectInterface->SetMember(mValue.pData, apName, arValue, IsDisplayObject());
            }

            __forceinline bool Invoke(const char* apName, Value* apResult, const Value* apArgs, unsigned __int64 auiArgCount)
            {
                return pObjectInterface->Invoke(mValue.pData, apResult, apName, apArgs, auiArgCount, IsDisplayObject());
            }

            __forceinline bool Invoke(const char* apName, Value* apResult = 0)
            {
                return Invoke(apName, apResult, 0, 0);
            }

            __forceinline bool GetElement(unsigned int auiIndex, Value* apValue) const
            {
                return pObjectInterface->GetElement(mValue.pData, auiIndex, apValue);
            }

            __forceinline void VisitElements(ElementVisitor* apVisitor, unsigned int auiIndex, int aiCount = -1) const
            {
                return pObjectInterface->VisitElements(mValue.pData, apVisitor, auiIndex, aiCount);
            }

            __forceinline void VisitElements(ElementVisitor* apVisitor) const { VisitElements(apVisitor, 0); }

        protected:
            ObjectInterface* pObjectInterface;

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

            ValueType Type;
            ValueUnion mValue;
            unsigned __int64 DataAux;

            __forceinline bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

            __forceinline void ChangeType(ValueType aeType)
            {
                if (IsManagedValue()) ReleaseManagedValue();
                Type = aeType;
            }

            void AcquireManagedValue(const Value& arSource)
            {
                pObjectInterface = arSource.pObjectInterface;
                pObjectInterface->ObjectAddRef(this, mValue.pData);
            }

            void ReleaseManagedValue()
            {
                pObjectInterface->ObjectRelease(this, mValue.pData);
                pObjectInterface = 0;
            }
        };

        class Movie;

        // src: PDB 1.10.155 (class FunctionHandler and its Params: the arguments of a call from the script)
        class FunctionHandler
        {
        public:
            struct Params
            {
                Value* pRetVal;
                Movie* pMovie;
                Value* pThis;
                Value* pArgsWithThisRef;
                Value* pArgs;
                unsigned int ArgCount;
                void* pUserData;
            };
        };
    }
}

// src: PC_PDB_2019 0x140152c90 (GetFormByNumericID); src: PDB 1.10.155 (base; the size, 0x20). A private stand-in: the shared
// TESForm header declares no static member yet.
class TESForm : public BaseFormComponent
{
public:
    static TESForm* GetFormByNumericID(unsigned int aiSearchID);

    uint8_t unknown008[0x18];
};



// src: PDB 1.10.155 (bases; the size, 0x70)
class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser
{
public:
    uint8_t unknown020[0x50];
};

// src: PDB 1.10.155 (base; the size, 0xE0)
class GameMenuBase : public IMenu
{
public:
    uint8_t unknown070[0x70];
};

// src: PC_PDB_2019 0x140beafb0 (PlayCraftingUseSound); src: PDB 1.10.155 (base; the size, 0x340)
class WorkbenchMenuBase : public GameMenuBase
{
public:
    void PlayCraftingUseSound(TESForm* apComponent, bool abIsFinalSound);

    uint8_t unknown0E0[0x260];
};

// src: PC_PDB_2019 0x140b1de10; src: PDB 1.10.155 (base, members; the size, 0x810)
class ExamineMenu : public WorkbenchMenuBase
{
protected:
    void ItemSelect(const Scaleform::GFx::FunctionHandler::Params& arParams);

public:
    uint8_t unknown340[0x260];
    Scaleform::GFx::Value RequirementsList;  // 5A0
    Scaleform::GFx::Value ItemSelectList;  // 5C0
    uint8_t unknown5E0[0x230];
};

namespace
{
    // src: PC_PDB_2019 0x140b2ebb0 (the constructor); src: PDB 1.10.155 (base, members, the visit; the size, 0x50)
    class ComponentCountVerifyFunc : public Scaleform::GFx::Value::ElementVisitor
    {
    public:
        ComponentCountVerifyFunc(Scaleform::GFx::Value& aCategoryList, Scaleform::GFx::Value& aComponentsEntryList);

        virtual void Visit(unsigned int, const Scaleform::GFx::Value&);

        unsigned int uiComponentSatisfiedCount;
        Scaleform::GFx::Value CategoryList;
        Scaleform::GFx::Value ComponentsEntryList;
    };

    // src: PC_PDB_2019 0x140b2f010, 0x140b2f6f0 (the constructor and the destructor); src: PDB 1.10.155 (base, members, the visit; the size, 0x58)
    class RemoveUsedCountFunc : public Scaleform::GFx::Value::ElementVisitor
    {
    public:
        RemoveUsedCountFunc(Scaleform::GFx::Value& arCategoryObject, Scaleform::GFx::Value& aEntryList, unsigned int auiFormID,
                            unsigned int auiCurrentlyProvided, int aiFilter)
            : CategoryObj(arCategoryObject), EntryList(aEntryList), uiFormID(auiFormID), uiCurrentlyProvided(auiCurrentlyProvided),
              iFilter(aiFilter)
        {
        }

        virtual void Visit(unsigned int, const Scaleform::GFx::Value&);

        Scaleform::GFx::Value CategoryObj;
        Scaleform::GFx::Value EntryList;
        unsigned int uiFormID;
        unsigned int uiCurrentlyProvided;
        int iFilter;
    };
}

void ExamineMenu::ItemSelect(const Scaleform::GFx::FunctionHandler::Params& arParams)
{
    Scaleform::GFx::Value entryList(arParams.pArgs[0]);
    Scaleform::GFx::Value selectedIndex(arParams.pArgs[1]);
    Scaleform::GFx::Value categoryList(arParams.pArgs[2]);
    Scaleform::GFx::Value categoryIndex(arParams.pArgs[3]);
    Scaleform::GFx::Value filter(arParams.pArgs[4]);

    Scaleform::GFx::Value selectedItem, categoryObj, formID;
    entryList.GetElement(selectedIndex.GetUInt(), &selectedItem);
    categoryList.GetElement(categoryIndex.GetUInt(), &categoryObj);

    Scaleform::GFx::Value invCount, usedCount, componentCountA, providedComponents;
    Scaleform::GFx::Value componentCount, requiredCount;

    Scaleform::GFx::Value requirementsEntryList1;
    RequirementsList.GetMember("entryList", &requirementsEntryList1);
    ComponentCountVerifyFunc componentCountVerify1(categoryList, requirementsEntryList1);
    entryList.VisitElements(&componentCountVerify1);

    if (selectedItem.GetMember("invCount", &invCount) && selectedItem.GetMember("usedCount", &usedCount) &&
        selectedItem.GetMember("componentCountA", &componentCountA) && categoryObj.GetMember("accountedFor", &componentCount) &&
        categoryObj.GetMember("requiredCount", &requiredCount) && componentCountA.GetElement(categoryIndex.GetUInt(), &providedComponents) &&
        categoryObj.GetMember("componentFormID", &formID))
    {
        if (invCount.GetUInt() > 0)
        {
            if (componentCount.GetUInt() >= requiredCount.GetUInt())
            {
                RemoveUsedCountFunc removeUsedCount(categoryObj, entryList, formID.GetUInt(), providedComponents.GetUInt() * usedCount.GetUInt(),
                                                    filter.GetInt());
                entryList.VisitElements(&removeUsedCount);

                invCount.SetUInt(invCount.GetUInt() + usedCount.GetUInt() - 1);
                usedCount.SetUInt(1);
            }
            else
            {
                invCount.SetUInt(invCount.GetUInt() - 1);
                usedCount.SetUInt(usedCount.GetUInt() + 1);
            }

            const unsigned int uiProvided = providedComponents.GetUInt();
            componentCount.SetUInt(componentCount.GetUInt() + uiProvided);
            selectedItem.SetMember("usedCount", usedCount);
            selectedItem.SetMember("invCount", invCount);
            categoryObj.SetMember("accountedFor", componentCount);
            TESForm* pComponentForm = TESForm::GetFormByNumericID(formID.GetUInt());
            PlayCraftingUseSound(pComponentForm, false);
        }
    }

    Scaleform::GFx::Value requirementsEntryList;
    RequirementsList.GetMember("entryList", &requirementsEntryList);
    ComponentCountVerifyFunc componentCountVerify(categoryList, requirementsEntryList);
    entryList.VisitElements(&componentCountVerify);

    ItemSelectList.Invoke("RefreshList");
}
}   // namespace ns_ExamineMenu_ItemSelect

// @f4 0x140b1e910  game/interface/menus/ExamineMenu.cpp:3019
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_ExamineMenu_TryCreate {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

namespace Scaleform {
namespace GFx {

class Value {
public:
    class ObjectInterface {
    public:
        bool GetMember(void* pdata, const char* name, Value* pval, bool isdobj) const;
        void ObjectRelease(Value* val, void* pobj);
    };

    Value() : pObjectInterface(0), Type(0) {}
    ~Value()
    {
        if (IsManagedValue())
            pObjectInterface->ObjectRelease(this, mValue.pData);
    }

    bool IsManagedValue() const { return (Type >> 6) & 1; }
    bool IsDisplayObject() const { return (Type & 0x8F) == 0xA; }

    bool GetMember(const char* name, Value* pval) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, pval, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    uint32_t Type;
    union {
        void* pData;
        bool BValue;
    } mValue;
    unsigned __int64 DataAux;
};

}
}

class TESForm;
class TESBoundObject;
class BGSInventoryList;

union BGSTypedFormValuePair {
    union SharedVal {
        uint32_t i;
        float f;
    };
};

template <class A, class B>
struct BSTTuple {
    A first;
    B second;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray;

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    __forceinline ~BSScrapArray()
    {
        if (data)
        {
            BSScrapArrayAllocator::Deallocate();
            size = 0;
        }
    }
};

typedef BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal> > RequirementArray;
typedef BSScrapArray<BSTTuple<TESBoundObject*, uint32_t> > ConsumedItemArray;

namespace InterfaceStrings {
const BSFixedString& QSoundMenuCancel();
}

namespace UIUtils {
void PlayMenuSound(const char* apSoundName);
}

const char* BSFixedString_QString(const BSFixedString* apString);

class ExamineConfirmMenu {
public:
    struct InitData {
        char pad00[0x40];
    };
    struct InitDataBuild : InitData {
        InitDataBuild(const char* apQuestion, const char* apItemName, const RequirementArray& arRequirements, const ConsumedItemArray& arConsumedItems);
    };
    class ICallback {
    public:
        const void* const* pVTable;
    };
};

extern const void* const ModConfirmCallback_vftable[];
extern const char str_autoBuild[10];

class ExamineMenu;

class ModConfirmCallback : public ExamineConfirmMenu::ICallback {
public:
    ModConfirmCallback(ExamineMenu* apMenu)
    {
        pMenu = apMenu;
        pVTable = ModConfirmCallback_vftable;
    }

    ExamineMenu* pMenu;
};

class WorkbenchMenuBase {
public:
    struct ModChoiceData {
        char pad00[0x10];
        RequirementArray* pRequirements;
    };

    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0a();
    virtual void Unk0b();
    virtual void Unk0c();
    virtual void Unk0d();
    virtual void Unk0e();
    virtual void Unk0f();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual const ModChoiceData* GetCurrentModChoiceData();
    virtual void OnTryCreateFailed();
    virtual void Unk1b();
    virtual void Unk1c();
    virtual void Unk1d();
    virtual void Unk1e();
    virtual void Unk1f();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2a();
    virtual void Unk2b();
    virtual void Unk2c();
    virtual void Unk2d();
    virtual void Unk2e();
    virtual void Unk2f();
    virtual const char* GetBuildItemName();
    virtual void GetBuildConfirmQuestion(char* apBuffer, uint32_t auiBufferSize);

    bool GenerateBestRecipe(RequirementArray* apRequirements, const BGSInventoryList& arInventory, ConsumedItemArray& arConsumedItems);

    char pad08[0x18];
    Scaleform::GFx::Value MenuObj;
    char pad40[0x250 - 0x40];
    char InventoryList[8];
};

class ExamineMenu : public WorkbenchMenuBase {
protected:
    virtual bool TryCreate();

    bool CheckRequirements(const WorkbenchMenuBase::ModChoiceData& arData, bool abShowMessage);
    void ShowConfirmMenu(ExamineConfirmMenu::InitData* apInitData, ExamineConfirmMenu::ICallback* apCallback);
};

// src: PC_PDB_2019 0x140b1e910
bool ExamineMenu::TryCreate()
{
    bool bResult = false;
    if (GetCurrentModChoiceData())
    {
        Scaleform::GFx::Value autoBuild;
        MenuObj.GetMember(str_autoBuild, &autoBuild);
        bResult = CheckRequirements(*GetCurrentModChoiceData(), true);
        if (bResult)
        {
            ConsumedItemArray consumedItems;
            bResult = GenerateBestRecipe(GetCurrentModChoiceData()->pRequirements, *(const BGSInventoryList*)InventoryList, consumedItems);
            char buildQuestion[0x104];
            memset(buildQuestion, 0, sizeof(buildQuestion));
            GetBuildConfirmQuestion(buildQuestion, sizeof(buildQuestion));
            ModConfirmCallback* pCallback = new (MemoryManager::Instance().Allocate(sizeof(ModConfirmCallback), 0, false)) ModConfirmCallback(this);
            ExamineConfirmMenu::InitDataBuild* pInitData = new (MemoryManager::Instance().Allocate(sizeof(ExamineConfirmMenu::InitDataBuild), 0, false)) ExamineConfirmMenu::InitDataBuild(buildQuestion, GetBuildItemName(), *GetCurrentModChoiceData()->pRequirements, consumedItems);
            ShowConfirmMenu(pInitData, pCallback);
        }
        else
        {
            UIUtils::PlayMenuSound(BSFixedString_QString(&InterfaceStrings::QSoundMenuCancel()));
            OnTryCreateFailed();
        }
    }
    return bResult;
}
}   // namespace ns_ExamineMenu_TryCreate
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140b1f640  game/interface/menus/ExamineMenu.cpp:3968
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_ExamineMenu_GetCurrent3D {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x140b1f640 (function name)
// src: PDB 1.10.155 (class, struct, member and method names and the layouts of the stand-in types; untouched ranges are gaps
// named by their offset)





// src: PDB 1.10.155 (class template over the shared allocator and base: operator[] and GetLast)
template <class TElement, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    const TElement& operator[](unsigned int aiIndex) const { return static_cast<const TElement*>(this->QBuffer())[aiIndex]; }

    const TElement& GetLast() const { return (*this)[size - 1]; }
};

namespace BSModelDB
{
    struct DBTraits;
}

// src: PDB 1.10.155 (class template, member, Get)
template <class TAtomic>
class BSTAtomicValue
{
public:
    TAtomic Get() const { return Value; }

protected:
    TAtomic Value;
};

namespace BSResource
{
    template <class TTraits>
    class EntryDB;

    // src: PDB 1.10.155 (struct template, its nested struct)
    template <class TTraits, class TDB>
    struct EntryDBTraits
    {
        struct CArgs;
    };

    // src: PDB 1.10.155 (struct, members, QCtrl)
    struct EntryBase
    {
    public:
        unsigned int QCtrl() const { return Ctrl.Get(); }

    protected:
        uint8_t unknown000[0xc];
        BSTAtomicValue<volatile unsigned int> Ctrl;  // 0C
        uint8_t unknown010[0x8];
    };

    // src: PDB 1.10.155 (class template, base, members, QData)
    template <class TStored, class TArgs>
    class Entry : public EntryBase
    {
    public:
        const TStored& QData() const { return Data; }

    private:
        Entry* pNext;  // 18
        TStored Data;  // 20
        unsigned int UserFlags;  // 28
    };

    // src: PDB 1.10.155 (class template, member, GetPtr and operator->)
    template <class TEntry, class TDB>
    class RHandleType
    {
    public:
        TEntry* GetPtr() const { return pEntry; }
        TEntry* operator->() const { return pEntry; }

    private:
        TEntry* pEntry;
    };

    // src: PDB 1.10.155 (function template; no shared-map name). The handle's entry is available when its state bits (the
    // top nibble's low three bits) hold one of the two loaded states, 3 or 4 (literals in our words).
    template <class TEntry, class TDB>
    bool QAvailable(const RHandleType<TEntry, TDB>& arHandle)
    {
        bool bAvailable = false;
        if (arHandle.GetPtr())
        {
            const unsigned int uiState = arHandle->QCtrl() & 0x70000000;
            bAvailable = uiState == 0x30000000 || uiState == 0x40000000;
        }
        return bAvailable;
    }
}


// src: PDB 1.10.155 (base, the size, 0x68)
class TESBoundObject : public TESObject
{
public:
    uint8_t unknown020[0x48];
};

// src: PDB 1.10.155 (members, QObject; the size, 0x10)
class BGSInventoryItem
{
public:
    TESBoundObject* QObject() const { return pObject; }

private:
    TESBoundObject* pObject;
    uint8_t unknown008[0x8];
};





// src: PC_PDB_2019 0x14128b450 (GetModelAvailable); src: PDB 1.10.155 (base, member, GetLastInventoryModel; the size, 0x140)
class Inventory3DManager : public BSInputEventUser
{
public:
    bool GetModelAvailable() const;

    const LoadedInventoryModel* GetLastInventoryModel() const
    {
        return LoadedModelsA.size > 0 ? &LoadedModelsA.GetLast() : 0;
    }

    uint8_t unknown010[0x20];

protected:
    BSTArray<LoadedInventoryModel, BSTArrayHeapAllocator> LoadedModelsA;  // 30

public:
    uint8_t unknown048[0xF8];
};

// src: PDB 1.10.155 (bases; the size, 0x70)
class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser
{
public:
    uint8_t unknown020[0x50];
};

// src: PDB 1.10.155 (base; the size, 0xE0)
class GameMenuBase : public IMenu
{
public:
    uint8_t unknown070[0x70];
};

// src: PDB 1.10.155 (base, member; the size, 0x340)
class WorkbenchMenuBase : public GameMenuBase
{
public:
    uint8_t unknown0E0[0x30];

protected:
    Inventory3DManager _3DModelManager;  // 110

public:
    uint8_t unknown250[0xF0];
};

// src: PC_PDB_2019 0x140b1f7c0, 0x140b1f640 (GetCurrent3DLoaded, GetCurrent3D); src: PDB 1.10.155 (base, members; the size,
// 0x810)
class ExamineMenu : public WorkbenchMenuBase
{
protected:
    virtual NiAVObject* GetCurrent3D() const;
    virtual bool GetCurrent3DLoaded() const;

public:
    uint8_t unknown340[0x208];

protected:
    BGSInventoryItem ModdedInventoryItem;  // 548

public:
    uint8_t unknown558[0x38];

private:
    BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits,
        BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits> > hattachPointSource3D;  // 590

public:
    uint8_t unknown598[0x278];
};

NiAVObject* ExamineMenu::GetCurrent3D() const
{
    NiAVObject* pCurrent3D = 0;
    const TESBoundObject* pBaseObject = ModdedInventoryItem.QObject();
    if (pBaseObject && pBaseObject->cFormType == 29)  // armor: its 3D is the attach-point source model
        pCurrent3D = BSResource::QAvailable(hattachPointSource3D) ? hattachPointSource3D->QData() : NiPointer<NiNode>();
    else
        pCurrent3D = _3DModelManager.GetModelAvailable() ? _3DModelManager.GetLastInventoryModel()->spModel : NiPointer<NiAVObject>();
    return pCurrent3D;
}
}   // namespace ns_ExamineMenu_GetCurrent3D
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x140b1ff00  game/interface/menus/ExamineMenu.cpp:4127
namespace ns_ExamineMenu_SetFilter {
namespace Scaleform {
namespace GFx {
// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Int = 3,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        int IValue;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(int v) : pObjectInterface(0), Type(VT_Int) { mValue.IValue = v; }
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

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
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


// An item in an inventory.  src: PC_PDB_2019 (class name)

// An inventory entry as the menus show it (0x20 bytes).  src: PC_PDB_2019 (class name); layout src: reasoned (the
// handle +0, the stack indexes as a small array +8)
class InventoryUserUIInterfaceEntry {
public:
    // src: PC_PDB_2019 (bound name)
    int GetFilterFlag() const;
    // The entry's stack at an index.  src: reasoned
    unsigned int GetStack(unsigned int index) const
    {
        const uint16_t* stacks = (stackCapacity & 0x80000000) ? localStacks : heapStacks;
        return stacks[index];
    }

    unsigned int handle;                     // +00
    uint32_t pad04;
    uint32_t stackCapacity;                  // +08  high bit: the indexes are stored here
    uint32_t pad0C;
    union {
        uint16_t* heapStacks;
        uint16_t localStacks[4];
    };                                       // +10
    uint32_t stackCount;                     // +18
    uint32_t pad1C;
};

// The entries of one inventory as a menu lists them.  src: PC_PDB_2019 (class name); layout src: reasoned (the
// entries at +60, a flag at +78)
class InventoryUserUIInterface {
public:
    const InventoryUserUIInterfaceEntry* begin() const { return entryCount == 0 ? 0 : entries; }
    const InventoryUserUIInterfaceEntry* end() const { return entryCount == 0 ? 0 : entries + entryCount; }

    uint8_t pad00[0x60];
    InventoryUserUIInterfaceEntry* entries;   // +60
    uint32_t entryCapacity;
    uint32_t pad6C;
    uint32_t entryCount;                      // +70
    uint32_t pad74;
    bool updating;                            // +78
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

// A menu.  src: PC_PDB_2019 (class name)
class IMenu {
public:
    virtual ~IMenu();
    uint8_t pad08[0x2f0];
};

// The base of the crafting menus.  src: PC_PDB_2019 (class name and field names)
class WorkbenchMenuBase : public IMenu {
public:
    // src: PC_PDB_2019 (bound name)
    unsigned int GetInventoryFilterFlag();

    NiPointer<TESObjectREFR> spWorkbenchRef;          // +2F8
    uint8_t pad300[0x40];
};

// The menu that examines and modifies an item.  src: PC_PDB_2019 (class name)
class ExamineMenu : public WorkbenchMenuBase {
protected:
    // src: PC_PDB_2019 (bound name)
    virtual void SetFilter();

public:
    uint8_t pad340[0x30];
    InventoryUserUIInterface InvInterface;            // +370  src: PC_PDB_2019 (field names)
    unsigned int hModItem;                            // +3F0
    unsigned int ModStack;                            // +3F4
    uint8_t pad3F8[0x90];
    Scaleform::GFx::Value ItemList;                   // +488
};

// Sets the item list's filter: the workbench's filter, or, away from a workbench, the filter of the entry that holds
// the item being modified.
// src: PC_PDB_2019 0x140b1ff00
void ExamineMenu::SetFilter()
{
    Scaleform::GFx::Value filterer;
    ItemList.GetMember("filterer", &filterer);
    int filterFlag = GetInventoryFilterFlag();
    const InventoryUserUIInterfaceEntry* it = InvInterface.begin();
    const InventoryUserUIInterfaceEntry* end = InvInterface.end();
    for (; it != end; ++it) {
        if (InvInterface.updating) {
            break;
        }
        if (BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface->RequestInventoryItem(it->handle) && it->handle == hModItem) {
            int found = -1;
            for (unsigned int i = 0; i < it->stackCount && found == -1; ++i) {
                if (it->GetStack(i) == ModStack) {
                    found = i;
                }
            }
            if (found != -1 && !spWorkbenchRef) {
                filterFlag = it->GetFilterFlag();
            }
        }
        if (filterFlag) {
            break;
        }
    }
    if (filterFlag) {
        filterer.SetMember("itemFilter", Scaleform::GFx::Value(filterFlag));
    }
}
}   // namespace ns_ExamineMenu_SetFilter

// @f4 0x140b20110  game/interface/menus/ExamineMenu.cpp:2407
namespace ns_ExamineMenu_UpdateModSlotList {
namespace Scaleform {
namespace GFx {
// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Int = 3,
        VT_UInt = 4,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        int IValue;
        unsigned int UIValue;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        void ObjectAddRef(Value* value, void* data);
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value& operator=(const Value& src)
    {
        if (this != &src) {
            if (IsManagedValue()) {
                ReleaseManagedValue();
            }
            Type = src.Type;
            mValue = src.mValue;
            DataAux = src.DataAux;
            if (src.IsManagedValue()) {
                AcquireManagedValue(src);
            }
        }
        return *this;
    }
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }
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
    bool IsInt() const { return GetType() == VT_Int; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    int GetInt() const { return mValue.IValue; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
    }
    bool Invoke(const char* name, Value* result = 0) { return Invoke(name, result, 0, 0); }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};
}  // namespace GFx
}  // namespace Scaleform

// The kinds of forms.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum ENUM_FORM_ID {
    kARMO = 0x1d,
    kMISC = 0x23,
    kWEAP = 0x2b,
};

// A record of the game's data.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class TESForm {
public:
    virtual ~TESForm();
    uint8_t pad08[0x12];
    uint8_t formType;         // +1A
};

// An object that can be placed in the world.  src: PC_PDB_2019 (class name)
class TESBoundObject : public TESForm {
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    // Empties the array and frees its block.  src: reasoned
    void clear()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
    // Empties the array and keeps its block.  src: reasoned
    void reset()
    {
        if (data) {
            size = 0;
        }
    }
};

class BGSComponent;

// A form and a count.  src: PC_PDB_2019 (class name)
template <class A, class B>
struct BSTTuple {
    A first;
    B second;
};

// The Scaleform callback side of a menu.  src: PC_PDB_2019 (class name and virtual order)
class SWFToCodeFunctionHandler {
public:
    virtual ~SWFToCodeFunctionHandler();
    virtual void Call(void* params);
    virtual void MapCodeObjectFunctions();
};

// A menu.  src: PC_PDB_2019 (class name and virtual order)
class IMenu : public SWFToCodeFunctionHandler {
public:
    virtual void ProcessMessage();
    virtual void AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime);
    virtual void PreDisplay();
    virtual void PostDisplay();
    virtual bool PassesRenderConditionText();
    virtual void SetIsTopButtonBar(bool isTopButtonBar);
    virtual void OnMenuStackChanged();
    virtual void OnMenuDisplayStateChanged();
    virtual void OnAddedToMenuStack();
    virtual void OnRemovedFromMenuStack();
    virtual bool CanAdvanceMovie(bool pauseMenuShowing);
    virtual bool CanHandleWhenDisabled();
    virtual bool OnButtonEventRelease();
    virtual bool CacheShaderFXQuadsForRenderer_Impl();
    virtual void TransferCachedShaderFXQuadsForRenderer();
    virtual void SetViewportRect();
    virtual void AppendShaderFXInfos();

    uint8_t pad08[0x18];
    Scaleform::GFx::Value menuObj;   // +20
};

// The base of the crafting menus.  src: PC_PDB_2019 (class name and virtual order); layout src: reasoned
class WorkbenchMenuBase : public IMenu {
public:
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    // src: PC_PDB_2019 (vtable entry names)
    virtual TESBoundObject* GetCurrentObj();
    virtual void FindWeaponMods(TESBoundObject* object, Scaleform::GFx::Value& list);
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();

    uint8_t pad40[0x300];
};

// The menu that examines and modifies an item.  src: PC_PDB_2019 (class name and layout)
class ExamineMenu : public WorkbenchMenuBase {
public:
    // Collects the components of a recipe.  src: PC_PDB_2019 (class name); layout src: reasoned (an array first)
    struct ComponentBuilderFunctor {
        BSTArray<BSTTuple<BGSComponent*, unsigned int> > components;
        uint8_t pad18[0x10];
    };

protected:
    // src: PC_PDB_2019 (bound names)
    virtual void UpdateModSlotList();
    void FindMiscItemComponents(TESBoundObject* object);

public:

    ComponentBuilderFunctor ComponentFunctor;                          // +340
    uint8_t pad368[0xd8];
    BSTArray<BSTTuple<NiAVObject*, const BGSKeyword*> > SlotObjects;   // +440
    uint8_t pad458[8];
    unsigned int uiSlotObjectIndex;                                    // +460
    uint8_t pad464[0xa4];
    Scaleform::GFx::Value ModSlotList;                                 // +508
    Scaleform::GFx::Value CurrentModsList;                             // +528
    uint8_t pad548[0x10];
    bool bQueueItemHighlight;                                          // +558
    uint8_t pad559[0x94];
    bool InspectMode;                                                  // +5ED
};

// The names the slot lists use (selectedIndex, RequestUpdate, RepositionCurrentModsList).  src: reasoned
extern const char str_selectedIndex[];
extern const char str_RequestUpdate[];
extern const char str_RepositionCurrentModsList[];

// Rebuilds the list of modification slots of the examined item: the components of a misc item, or the mods of a
// weapon or armor in the slot list (the current mods list in inspect mode), keeping the selection on the chosen
// slot.
// src: PC_PDB_2019 0x140b20110
void ExamineMenu::UpdateModSlotList()
{
    TESBoundObject* object = GetCurrentObj();
    if (object) {
        ComponentFunctor.components.clear();
        SlotObjects.reset();
        unsigned char type = object->formType;
        if (type == kMISC) {
            FindMiscItemComponents(object);
        } else if (type == kWEAP || type == kARMO) {
            Scaleform::GFx::Value* list = InspectMode ? &CurrentModsList : &ModSlotList;
            FindWeaponMods(object, *list);
            Scaleform::GFx::Value currentSlotObjectIndex;
            Scaleform::GFx::Value weapIndex(uiSlotObjectIndex);
            if (list->GetMember(str_selectedIndex, &currentSlotObjectIndex) && currentSlotObjectIndex.IsInt() && currentSlotObjectIndex.GetInt() == -1) {
                weapIndex = Scaleform::GFx::Value(0u);
                list->SetMember(str_selectedIndex, weapIndex);
            }
            list->Invoke(str_RequestUpdate, 0, &weapIndex, 1);
            if (InspectMode) {
                menuObj.Invoke(str_RepositionCurrentModsList);
            }
        }
        if (uiSlotObjectIndex > SlotObjects.size) {
            uiSlotObjectIndex = 0;
        }
        VirtualSlot40();
        bQueueItemHighlight = false;
    }
}
}   // namespace ns_ExamineMenu_UpdateModSlotList

// @f4 0x140b20c30  game/interface/menus/ExamineMenu.cpp:4241
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_ExamineMenu_BuildWeaponScrappingArray {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
struct Reward {
  TESForm *object;
  unsigned count;
};
struct Entry {
  unsigned handle;
  char data[28];
};
struct Mapping {
  unsigned formID, recipeID;
  void *next;
};
struct MapIterator {
  Mapping *current, *end;
  MapIterator(Mapping *p = 0, Mapping *e = 0) : current(p), end(e) {}
  MapIterator(const MapIterator &o) : current(o.current), end(o.end) {}
  static bool occupiedOrEnd(Mapping *entry, Mapping *limit) {
    return entry >= limit || entry->next != 0;
  }
  void skipEmpty() {
    while (!occupiedOrEnd(current, end))
      ++current;
  }
  void advance() {
    do {
      ++current;
    } while (current < end && !current->next);
  }
};
struct ScrapMap {
  unsigned flags[3], capacity, freeCount, lastFree;
  Mapping *sentinel;
  void *allocator;
  Mapping *entries;
  Mapping *end() const { return entries ? entries + capacity : 0; }
  template <class V> void visit(V v) const {
    MapIterator iter = begin();
    Mapping *last = end();
    int state = 1;
    while (iter.current != last && state == 1) {
      state = v(iter.current->formID, iter.current->recipeID);
      iter.advance();
    }
  }
  MapIterator begin() const {
    MapIterator it;
    if (entries) {
      it.current = entries;
      it.end = entries + capacity;
      it.skipEmpty();
    }
    return MapIterator(it);
  }
};

template <class T> struct ArrayIterator : BSTArrayIteratorBase {
  T *ptr;
  ArrayIterator(T *p) : ptr(p) {}
  ArrayIterator(const ArrayIterator &rhs) : ptr(rhs.ptr) {}
  T &operator*() const { return *ptr; }
  void operator++() { ++ptr; }
  bool operator!=(const ArrayIterator &rhs) const { return ptr != rhs.ptr; }
};

class BGSInventoryItem {
public:
  TESForm *object;
};
struct ScrapArray : BSTArray<Reward, BSScrapArrayAllocator> {
  ScrapArray() {
    InitialReserve(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), 32,
                   sizeof(Reward));
  }
  ~ScrapArray() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
  __forceinline Reward *begin() {
    Reward *buffer = static_cast<Reward *>(data);
    if (!size)
      buffer = 0;
    return buffer;
  }
  __forceinline Reward *end() {
    if (size == 0)
      return 0;
    return static_cast<Reward *>(data) + size;
  }
};
struct RewardArray : BSTArray<Reward, BSTArrayHeapAllocator> {
  __forceinline bool empty() const { return size == 0; }
  __forceinline Reward *begin() {
    return empty() ? 0 : static_cast<Reward *>(data);
  }
  __forceinline Reward *end() {
    return empty() ? 0 : static_cast<Reward *>(data) + size;
  }
  __forceinline void add(TESForm *obj, unsigned count) {
    unsigned i =
        AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(this),
                         capacity, sizeof(Reward));
    if (i != ~0u) {
      Reward *slot = static_cast<Reward *>(data) + i;
      if (slot) {
        slot->object = obj;
        slot->count = count;
      }
    }
  }
};
struct ListForm : TESForm {
  BSTArray<TESForm *, BSTArrayHeapAllocator> forms;
  TESForm **begin() {
    if (!forms.size)
      return 0;
    return static_cast<TESForm **>(forms.data);
  }
  TESForm **end() {
    if (!forms.size)
      return 0;
    return static_cast<TESForm **>(forms.data) + forms.size;
  }
  template <class V> void visit(V v) {
    for (ArrayIterator<TESForm *> it(begin()), last(end()); it != last; ++it)
      if (!v(*it))
        break;
  }
};
struct Recipe : TESForm {
  char itemData[0x50 - sizeof(TESForm)];
  void *components;
};
struct Component : TESForm {
  char data[0x98 - sizeof(TESForm)];
  TESForm *scrap;
};
class ExamineMenu;
class BGSInventoryInterface {
public:
  BGSInventoryItem const *
  RequestInventoryItem(unsigned const &arHandleID) const;
};
extern BGSInventoryInterface *BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;
extern unsigned InventoryUserUIInterface_INVALID_ENTRY;
extern TESForm *TESForm_GetFormByNumericID(unsigned);
namespace GamePlayFormulas {
unsigned GetAdjustedScrapCount(const TESForm &arRewardItem,
                               unsigned aOriginalCount, bool aBuildable,
                               bool aMiscItem);
}
struct Collector {
  ScrapArray &array;
};
struct RecipeVisitor {
  Collector &collector;
};
struct StackVisitor {
  bool &done;
  RecipeVisitor &visit;
};
struct ModVisitor {
  StackVisitor &visit;
};
extern void BGSObjectInstanceExtra_ForEachModIndexData_lambda_bd8d838d(void *, ModVisitor *);
extern void BGSTypedFormValuePair_ForEachPair_lambda_c6aa9396(RecipeVisitor *, void *);
struct MatchForm {
  const BGSInventoryItem *&item;
  bool &found;
  unsigned &id;
  const unsigned &recipe;
  bool operator()(TESForm *form) const {
    if (form->GetFormID() == item->object->GetFormID()) {
      found = true;
      id = recipe;
    }
    return !found;
  }
};
struct RecipeSearch {
  const BGSInventoryItem *&item;
  bool &found;
  unsigned &id;
  int operator()(unsigned key, unsigned recipe) const {
    ListForm *list = static_cast<ListForm *>(TESForm_GetFormByNumericID(key));
    MatchForm matches = {item, found, id, recipe};
    list->visit(matches);
    return found ? 0 : 1;
  }
};
class ExamineMenu {
  struct Methods {
    void *earlier[38];
    void *(*getWeapon)(ExamineMenu *);
  };
  Methods *methods;
  char menu[0x3d0 - 8];
  Entry *entries;
  char allocation[8];
  unsigned entryCount;
  unsigned itemListFlags;
  bool invalid;
  char inventoryState[0x3f8 - 0x3e9];
  ScrapMap ScrappableItemsMap;
  RewardArray ScrappingArrayA;

  __forceinline void mergeReward(TESForm *obj, unsigned count) {
    RewardArray &rewards = ScrappingArrayA;
    for (Reward *slot = rewards.begin(), *last = rewards.end(); slot != last;
         ++slot) {
      if (slot->object == obj) {
        slot->count += count;
        return;
      }
    }
    ScrappingArrayA.add(obj, count);
  }

protected:
  int GetSelectedIndex() const;
  void BuildWeaponScrappingArray();
};
// src: PC_PDB_2019 0x140b20c30
void ExamineMenu::BuildWeaponScrappingArray() {
  ScrapArray localscrapA;
  Collector addtolocalscrapfunc = {localscrapA};
  if (void *weapon = methods->getWeapon(this)) {
    RecipeVisitor recipe = {addtolocalscrapfunc};
    bool done = false;
    StackVisitor stack = {done, recipe};
    ModVisitor visitor = {stack};
    BGSObjectInstanceExtra_ForEachModIndexData_lambda_bd8d838d(weapon, &visitor);
  }
  int index = GetSelectedIndex();
  const unsigned &handle =
      !invalid && index >= 0 && static_cast<unsigned>(index) < entryCount
          ? entries[static_cast<unsigned>(index)].handle
          : InventoryUserUIInterface_INVALID_ENTRY;
  const BGSInventoryItem *item = BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface->RequestInventoryItem(handle);
  if (item) {
    unsigned id = 0;
    bool found = false;
    RecipeSearch search = {item, found, id};
    ScrappableItemsMap.visit(search);
    if (found) {
      TESForm *form = TESForm_GetFormByNumericID(id);
      if (form && form->cFormType == 0x8f) {
        RecipeVisitor recipe = {addtolocalscrapfunc};
        BGSTypedFormValuePair_ForEachPair_lambda_c6aa9396(&recipe, static_cast<Recipe *>(form)->components);
      }
    }
  }
  RewardArray &rewards = ScrappingArrayA;
  if (rewards.data) {
    rewards.Deallocate();
    rewards.size = 0;
  }
  for (ArrayIterator<Reward> pos(localscrapA.begin()), end(localscrapA.end());
       pos != end; ++pos) {
    Reward *it = &*pos;
    unsigned count = GamePlayFormulas::GetAdjustedScrapCount(
        *it->object, it->count, true, false);
    TESForm *obj = it->object->IsBoundObject() ? it->object : 0;
    if (it->object->cFormType == 8 &&
        static_cast<Component *>(it->object)->scrap)
      obj = static_cast<Component *>(it->object)->scrap;
    if (obj && count) {
      mergeReward(obj, count);
    }
  }
}
}   // namespace ns_ExamineMenu_BuildWeaponScrappingArray
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140b20fe0  game/interface/menus/ExamineMenu.cpp:3748
namespace ns_ExamineMenu_GetCurrentModSelected {
namespace Scaleform {
namespace GFx {
// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        bool BValue;
        unsigned int UIValue;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool GetElement(void* data, unsigned int index, Value* value) const;
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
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
    bool IsUndefined() const { return GetType() == VT_Undefined; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool GetBool() const { return mValue.BValue; }
    unsigned int GetUInt() const { return mValue.UIValue; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool GetElement(unsigned int index, Value* value) const
    {
        return pObjectInterface->GetElement(mValue.pData, index, value);
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};
}  // namespace GFx
}  // namespace Scaleform

// A menu.  src: PC_PDB_2019 (class name)
class IMenu {
public:
    virtual ~IMenu();
    uint8_t pad08[0x4e0];
};

// The menu that examines and modifies an item.  src: PC_PDB_2019 (class name)
class ExamineMenu : public IMenu {
protected:
    // src: PC_PDB_2019 (bound name)
    bool GetCurrentModSelected();

public:
    Scaleform::GFx::Value ModChoiceList;      // +4E8  src: PC_PDB_2019 (field name)
};

// Whether the modification selected in the list is the one the item has now.
// src: PC_PDB_2019 0x140b20fe0
bool ExamineMenu::GetCurrentModSelected()
{
    bool result = false;
    Scaleform::GFx::Value selectedIndex;
    Scaleform::GFx::Value entryList;
    Scaleform::GFx::Value selectedObj;
    Scaleform::GFx::Value currentMod;
    if (ModChoiceList.IsDisplayObject() && ModChoiceList.GetMember("selectedIndex", &selectedIndex) &&
        ModChoiceList.GetMember("entryList", &entryList) && !entryList.IsUndefined() &&
        entryList.GetElement(selectedIndex.GetUInt(), &selectedObj) && !selectedObj.IsUndefined() &&
        selectedObj.GetMember("currentMod", &currentMod) && currentMod.GetBool() == true) {
        result = true;
    }
    return result;
}
}   // namespace ns_ExamineMenu_GetCurrentModSelected

// @f4 0x140b211b0  game/interface/menus/ExamineMenu.cpp:4214
namespace ns_ExamineMenu_VerifyComponents {
// src: PC_PDB_2019 0x140b211b0
// ExamineMenu::VerifyComponents (Game/Interface/Menus/ExamineMenu.cpp): walks the category list passed from the
// menu script, checking each entry's component counts against the requirements list, then refreshes that list.

namespace Scaleform
{
namespace GFx
{
    class Movie;

    // src: Scaleform GFx 4 SDK (Value, reduced)
    class Value
    {
    public:
        enum ValueTypeControl
        {
            VTC_ManagedBit = 0x40,
            VTC_TypeMask = 0x8F
        };

        enum ValueType
        {
            VT_Undefined = 0x00,
            VT_DisplayObject = 0x0A
        };

        union ValueUnion
        {
            void* pData;
        };

        class ObjectInterface
        {
        public:
            class ArrVisitor
            {
            public:
                virtual ~ArrVisitor() {}
                virtual void Visit(unsigned int idx, const Value& val) = 0;
            };

            void ObjectAddRef(Value* val, void* pobj);
            void ObjectRelease(Value* val, void* pobj);
            bool GetMember(void* pdata, const char* name, Value* pval, bool isdobj) const;
            bool Invoke(void* pdata, Value* presult, const char* name, const Value* pargs, size_t nargs, bool isdobj);
            void VisitElements(void* pdata, ArrVisitor* visitor, unsigned int idx, int count) const;
        };

        Value() : pObjectInterface(0), Type(VT_Undefined) {}

        Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
        {
            if (src.IsManagedValue())
                AcquireManagedValue(src);
        }

        ~Value()
        {
            if (IsManagedValue())
                ReleaseManagedValue();
            Type = VT_Undefined;
        }

        bool IsManagedValue() const { return ((Type >> 6) & 1) != 0; }
        ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
        bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }

        bool GetMember(const char* name, Value* pval) const
        {
            return pObjectInterface->GetMember(mValue.pData, name, pval, IsDisplayObject());
        }

        bool Invoke(const char* name, Value* presult = 0, const Value* pargs = 0, size_t nargs = 0)
        {
            return pObjectInterface->Invoke(mValue.pData, presult, name, pargs, nargs, IsDisplayObject());
        }

        void VisitElements(ObjectInterface::ArrVisitor* visitor, unsigned int idx = 0, int count = -1) const
        {
            pObjectInterface->VisitElements(mValue.pData, visitor, idx, count);
        }

    protected:
        void AcquireManagedValue(const Value& src)
        {
            pObjectInterface = src.pObjectInterface;
            pObjectInterface->ObjectAddRef(this, mValue.pData);
        }

        void ReleaseManagedValue()
        {
            pObjectInterface->ObjectRelease(this, mValue.pData);
            pObjectInterface = 0;
        }

        ObjectInterface* pObjectInterface;  // 00
        unsigned int Type;                  // 08
        ValueUnion mValue;                  // 10
        size_t DataAux;                     // 18
    };

    // src: Scaleform GFx 4 SDK / PC_PDB_2019 (FunctionHandler::Params)
    class FunctionHandler
    {
    public:
        struct Params
        {
            Value* pRetVal;             // 00
            Movie* pMovie;              // 08
            Value* pThis;               // 10
            Value* pArgsWithThisRef;    // 18
            Value* pArgs;               // 20
            unsigned int ArgCount;      // 28
            void* pUserData;            // 30
        };
    };
}
}

// src: RTTI (`anonymous namespace'::ComponentCountVerifyFunc); its constructor is not bound yet, so the class sits in
// a namespace named after it
namespace ComponentCountVerifyFunc_ctor
{
    class ComponentCountVerifyFunc : public Scaleform::GFx::Value::ObjectInterface::ArrVisitor
    {
    public:
        ComponentCountVerifyFunc(const Scaleform::GFx::Value& arRequirements, const Scaleform::GFx::Value& arEntries);
        virtual void Visit(unsigned int idx, const Scaleform::GFx::Value& val);

        unsigned int uiCount;                       // 08
        Scaleform::GFx::Value RequirementsList;     // 10
        Scaleform::GFx::Value EntryList;            // 30
    };
}
using ComponentCountVerifyFunc_ctor::ComponentCountVerifyFunc;

// src: PC_PDB_2019 (ExamineMenu, reduced to the field this function reads)
class ExamineMenu
{
public:
    void VerifyComponents(const Scaleform::GFx::FunctionHandler::Params& arParams);

    char pad000[0x5a0];
    Scaleform::GFx::Value RequirementsList;     // 5a0
};

// src: PC_PDB_2019 0x140b211b0
void ExamineMenu::VerifyComponents(const Scaleform::GFx::FunctionHandler::Params& arParams)
{
    Scaleform::GFx::Value entryList(arParams.pArgs[0]);
    Scaleform::GFx::Value categoryList(arParams.pArgs[1]);
    Scaleform::GFx::Value requirementsEntryList1;
    RequirementsList.GetMember("entryList", &requirementsEntryList1);
    ComponentCountVerifyFunc componentCountVerify1(categoryList, requirementsEntryList1);
    entryList.VisitElements(&componentCountVerify1);
    RequirementsList.Invoke("RefreshList");
}
}   // namespace ns_ExamineMenu_VerifyComponents

// @f4 0x140b21660  game/interface/menus/ExamineMenu.cpp:4568
namespace ns_ExamineMenu_FillPerkArrayForRecipe {
namespace Scaleform {
namespace GFx {

class Value {
public:
    enum ValueTypeControl {
        VTC_ConvertBit = 0x80,
        VTC_ManagedBit = 0x40,
        VTC_TypeMask = VTC_ConvertBit | 0x0F
    };

    enum ValueType {
        VT_Undefined = 0x00,
        VT_Null = 0x01,
        VT_Boolean = 0x02,
        VT_Int = 0x03,
        VT_UInt = 0x04,
        VT_Number = 0x05,
        VT_String = 0x06,
        VT_StringW = 0x07,
        VT_Object = 0x08,
        VT_Array = 0x09,
        VT_DisplayObject = 0x0A
    };

    class ObjectInterface {
    public:
        void ObjectRelease(Value* value, void* data);
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool PushBack(void* data, const Value& value);
    };

    union ValueUnion {
        int IValue;
        unsigned int UIValue;
        double NValue;
        bool BValue;
        const char* pString;
        void* pData;
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(unsigned int value) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = value; }
    Value(bool value) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = value; }
    ~Value()
    {
        if (IsManagedValue())
            ReleaseManagedValue();
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return ((static_cast<unsigned int>(Type) >> 6) & 0x01) != 0; }

    void SetUndefined() { ChangeType(VT_Undefined); }
    void SetString(const char* text)
    {
        ChangeType(VT_String);
        mValue.pString = text;
    }

    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool PushBack(const Value& value) { return pObjectInterface->PushBack(mValue.pData, value); }

private:
    void ChangeType(ValueType type)
    {
        if (IsManagedValue())
            ReleaseManagedValue();
        Type = type;
    }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

class Movie;

}  // namespace GFx
}  // namespace Scaleform

// Scaleform::GFx::Movie::CreateObject
void Scaleform_GFx_Movie_CreateObject(Scaleform::GFx::Movie* movie, Scaleform::GFx::Value* value, const char* className,
    const Scaleform::GFx::Value* args, unsigned int argCount);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef const T* const_iterator;

    const_iterator begin() const
    {
        const T* item = 0;
        if (size)
            item = static_cast<const T*>(this->data);
        return item;
    }
    const_iterator end() const
    {
        if (!size)
            return 0;
        return static_cast<const T*>(this->data) + size;
    }
};

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

class TESForm {
public:
    virtual ~TESForm();

    uint64_t SourceFiles_pArray;
    uint32_t iFormFlags;
    uint32_t formID;
    uint64_t unk18;
};

class TESFullName {
public:
    virtual ~TESFullName();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void unk28();
    virtual void unk30();
    virtual void GetFullNameLength();
    virtual const char* GetFullName() const;
};

class BGSPerk : public TESForm, public TESFullName {
};

class PipboyPerksData {
public:
    static void GetPerkRankInfo(const BGSPerk* perk, const BGSPerk*& lowestPerkInChain, unsigned int& highestPlayerPerkRank,
        unsigned int& maxPerkRank);
};

class WorkbenchMenuBase {
public:
    struct ModChoiceData {
        void* pMod;
        const void* pRecipe;
        void* pRequiredItems;
        BSTArray<BSTTuple<BGSPerk*, unsigned int>, BSTArrayHeapAllocator> RequiredPerksA;
        unsigned char cRank;
        unsigned char Index;
    };

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t MenuObj_pObjectInterface;
    uint64_t unk28;
    uint64_t MenuObj_mValue;
    uint64_t MenuObj_DataAux;
    Scaleform::GFx::Movie* pMovie;
};

class ExamineMenu : public WorkbenchMenuBase {
protected:
    void FillPerkArrayForRecipe(const ModChoiceData& arData, Scaleform::GFx::Value& arArrayToFill);
};

// src: PC_PDB_2019 0x140b21660
void ExamineMenu::FillPerkArrayForRecipe(const ModChoiceData& arData, Scaleform::GFx::Value& arArrayToFill)
{
    for (auto perk = arData.RequiredPerksA.begin(), end = arData.RequiredPerksA.end(); perk != end; ++perk) {
        Scaleform::GFx::Value perkInfo;
        Scaleform_GFx_Movie_CreateObject(pMovie, &perkInfo, 0, 0, 0);

        Scaleform::GFx::Value tmpVal;
        tmpVal.SetString(perk->first->GetFullName());
        perkInfo.SetMember("perkName", tmpVal);

        unsigned int uihighestPlayerPerkRank = 0;
        unsigned int uimaxPerkRank = 0;
        const BGSPerk* plowestPerkInChain = 0;
        PipboyPerksData::GetPerkRankInfo(perk->first, plowestPerkInChain, uihighestPlayerPerkRank, uimaxPerkRank);

        perkInfo.SetMember("perkLocked", uihighestPlayerPerkRank < perk->second);
        perkInfo.SetMember("perkID", perk->first->formID);
        perkInfo.SetMember("perkRank", perk->second);
        arArrayToFill.PushBack(perkInfo);
        tmpVal.SetUndefined();
    }
}
}   // namespace ns_ExamineMenu_FillPerkArrayForRecipe

// @f4 0x140b218f0  game/interface/menus/ExamineMenu.cpp:4513
namespace ns_ExamineMenu_ShouldShowTagForSearchButton {
// BSTArrayBase::BSTArrayBase  // src: PC_PDB_2019 0x141b10d00 (called by placeholder: BSTArray.h does not declare it)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::~BSTArrayBase  // src: PC_PDB_2019 0x141b10fc0 (called by placeholder: BSTArray.h does not declare it)
void BSTArrayBase_dtor(BSTArrayBase* array);

// The engine's containers.  src: PC_PDB_2019 (namespace name)
namespace BSContainer {
    // Whether a visit goes on.  src: PC_PDB_2019 (enum name); values src: reasoned
    enum ForEachResult {
        kStop = 0,
        kContinue = 1,
    };
}


// A BSTArray in scrap memory.  src: PC_PDB_2019 (class name)
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    BSScrapArray()
    {
        heap = 0;
        data = 0;
        capacity = 0;
        BSTArrayBase_ctor(this);
    }
    __forceinline ~BSScrapArray()
    {
        if (data) {
            DestructItems(0, size);
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
    __forceinline void DestructItems(uint32_t start, uint32_t count)
    {
        T* item = data + start;
        for (uint32_t i = 0; i < count; ++i, ++item) {
            item->~T();
        }
    }
};


class TESBoundObject;

// A pair of values.  src: PC_PDB_2019 (class name)
template <class A, class B>
struct BSTTuple {
    A first;
    B second;
};


// The handle bits of a reference.  src: PC_PDB_2019 (class name)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : iHandle(other.iHandle) {}
    unsigned int iHandle;
};
// A handle to one kind of object.  src: PC_PDB_2019 (class name)
template <class T, class Untyped = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Untyped {
};
// The empty handle.  src: reasoned
extern const BSPointerHandle<TESObjectREFR> BSUntypedPointerHandle_21_5_hNull;

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* GetData() const { return static_cast<T*>(this->data); }
    T* begin() const { return size == 0 ? 0 : GetData(); }
    T* end() const { return size == 0 ? 0 : GetData() + size; }

    // Visits each element while the functor goes on.  src: PC_PDB_2019 (template name)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor) const
    {
        T* it = begin();
        T* last = end();
        for (; it != last; ++it) {
            if (functor(it->first, it->second) == BSContainer::kStop) {
                return BSContainer::kStop;
            }
        }
        return BSContainer::kContinue;
    }
};

// Forms with typed values, as kept in a recipe.  src: PC_PDB_2019 (class name)
class BGSTypedFormValuePair {
public:
    // The value of a pair.  src: PC_PDB_2019 (class name)
    union SharedVal {
        unsigned int i;
        float f;
    };
};
typedef BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator> RecipeComponentArray;


// The items of a reference.  src: PC_PDB_2019 (class name and layout)
class BGSInventoryList {
public:
    uint8_t pad00[0x58];
    BSTArray<BGSInventoryItem, BSTArrayHeapAllocator> DataA;   // +58
    uint8_t pad70[0x10];
};

namespace Scaleform {
namespace GFx {
// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VTC_ManagedBit = 0x40,
    };
    union ValueUnion {
        void* pData;
    };
    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound name)
        void ObjectRelease(Value* value, void* data);
    };
    Value() : pObjectInterface(0), Type(VT_Undefined) {}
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
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};
// A Scaleform movie.  src: PC_PDB_2019 (class name)
class Movie {
public:
    // src: PC_PDB_2019 (bound name)
    void CreateArray(Value* pv);
};
}
}

// A menu.  src: PC_PDB_2019 (class name)
class IMenu {
public:
    virtual ~IMenu();
    uint8_t pad08[0x38];
    Scaleform::GFx::Movie* uiMovie;          // +40  (a BSTSmartPointer)  src: reasoned
};

// The base of the crafting menus.  src: PC_PDB_2019 (class name and field names)
class WorkbenchMenuBase : public IMenu {
public:
    // One possible modification.  src: PC_PDB_2019 (class name); layout src: reasoned (the recipe +8, its components
    // +10)
    struct ModChoiceData {
        const void* mod;                         // +00
        BGSConstructibleObject* recipe;          // +08
        RecipeComponentArray* requiredItems;     // +10
        uint8_t pad18[0x20];
    };

    uint8_t pad48[0x288];
    BSTArray<ModChoiceData, BSTArrayHeapAllocator> ModChoiceArray;   // +2D0
    unsigned int uiModChoiceIndex;                                   // +2E8
};

class ExamineMenu;

// The lambda that checks one component of the recipe, written as a class named after its type (lambda types cannot
// be named); it calls its out-of-line body.  src: PC_PDB_2019 (class name)
struct _lambda_ee5c3f3a072bf1ad020746a6838daccb_ {
    ExamineMenu* menu;
    Scaleform::GFx::Value& itemArray;
    unsigned int& uicount;
    unsigned int& showTagButton;
    BSContainer::ForEachResult operator()(TESForm* form, BGSTypedFormValuePair::SharedVal value)
    {
        return ExamineMenu_lambda_ee5c3f3a_operator_call(form, value);
    }
    // _lambda_ee5c3f3a072bf1ad020746a6838daccb_::operator()  // src: PC_PDB_2019 0x140b27840
    BSContainer::ForEachResult ExamineMenu_lambda_ee5c3f3a_operator_call(TESForm* form, BGSTypedFormValuePair::SharedVal value);
};

// The menu that examines and modifies an item.  src: PC_PDB_2019 (class name)
class ExamineMenu : public WorkbenchMenuBase {
protected:
    // src: PC_PDB_2019 (bound name)
    unsigned int ShouldShowTagForSearchButton();
};

// Tells whether the selected recipe has components the player can tag for search, checking each component.
// src: PC_PDB_2019 0x140b218f0
unsigned int ExamineMenu::ShouldShowTagForSearchButton()
{
    unsigned int showTagButton = 0;
    if (uiModChoiceIndex < ModChoiceArray.size && ModChoiceArray.GetData()[uiModChoiceIndex].recipe) {
        unsigned int uicount = 0;
        Scaleform::GFx::Value itemArray;
        uiMovie->CreateArray(&itemArray);
        _lambda_ee5c3f3a072bf1ad020746a6838daccb_ lambda = { this, itemArray, uicount, showTagButton };
        RecipeComponentArray* requiredItems = ModChoiceArray.GetData()[uiModChoiceIndex].requiredItems;
        if (requiredItems) {
            requiredItems->ForEach(lambda);
        }
    }
    return showTagButton;
}
}   // namespace ns_ExamineMenu_ShouldShowTagForSearchButton

// @f4 0x140b21c70  game/interface/menus/ExamineMenu.cpp:1246
namespace ns_ExamineMenu_FXExamineMenu_ctor {
namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: modding community (Buffout 4 PDB)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VTC_ManagedBit = 0x40,
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);
    };

    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    void* pData;
    void* DataAux;
};

}  // namespace GFx
}  // namespace Scaleform

// The game's handle on a movie value.  src: PC_PDB_2019 (class name)
class GFxValue : public Scaleform::GFx::Value {
public:
    GFxValue() {}
};

// GetChildElement  // src: PC_PDB_2019 0x1420f0dc0
GFxValue* GetChildElement(GFxValue* parent, GFxValue& child, const char* name);

// A movie object the game holds.  src: PC_PDB_2019 (class name)
class BSGFxObject : public GFxValue {
public:
    // BSGFxObject::GetMemberObjectByPath  // src: PC_PDB_2019 0x1420f0e00
    Scaleform::GFx::Value GetMemberObjectByPath(const char* path) const;
    // BSGFxObject::SetMemberBool  // src: PC_PDB_2019 0x1420f1130
    void SetMemberBool(const char* name, bool value);
};

// A display object of a movie.  src: PC_PDB_2019 (class name); layout src: reasoned (the vtable store at +0, the
// movie object at +8)
class BSGFxDisplayObject : public BSGFxObject {
public:
    virtual ~BSGFxDisplayObject();
    uint8_t pad28[0x28];
};

enum BSEventNotifyControl {
    kContinue = 0,
};


enum BackgroundColorTypes {
    kBackgroundColorDefault = 0,
    kBackgroundColorStandard = 1,
};

// A BSTArray of pointers.  src: PC_PDB_2019 (class name BSTArray)
template <class T>
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const T& item)
    {
        uint32_t currentCapacity = capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(T));
        if (index != (uint32_t)-1) {
            new (&static_cast<T*>(data)[index]) T(item);
        }
        return index;
    }
    uint32_t Add(T&& item)
    {
        uint32_t currentCapacity = capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(T));
        new (&static_cast<T*>(data)[index]) T(static_cast<T&&>(item));
        return index;
    }
};

// A display object drawn with the game's shader effects.  src: PC_PDB_2019 (class name); layout src: modding
// community (CommonLibF4: shaderFXObjects at +0x90)
class BSGFxShaderFXTarget : public BSGFxDisplayObject, public BSTEventSink<ApplyColorUpdateEvent> {
public:
    // BSGFxShaderFXTarget::BSGFxShaderFXTarget  // src: PC_PDB_2019 0x1420f1770
    BSGFxShaderFXTarget(const Scaleform::GFx::Value& value);
    virtual ~BSGFxShaderFXTarget();
    BSEventNotifyControl ProcessEvent(const ApplyColorUpdateEvent& event, BSTEventSource<ApplyColorUpdateEvent>* source);

    // BSGFxShaderFXTarget::EnableShadedBackground  // src: PC_PDB_2019 0x1420f1c20
    void EnableShadedBackground(BackgroundColorTypes type, float alpha);

    uint8_t pad58[0x38];
    PointerArray<BSGFxShaderFXTarget*> shaderFXObjects;  // +90
    uint8_t padA8[0x8];
};

// A source of one event, registered by the site under its address.  src: PC_PDB_2019 (bound name)
class EventSource {
public:
    // EventSource::EventSource  // src: PC_PDB_2019 0x140b2ea10
    EventSource();
    void* unk00;  // src: reasoned (the member is 8-byte aligned)
    uint8_t pad08[0x50];
};

// The alpha of a shaded background (1.0).  src: reasoned
extern const float real_3f800000;
// A movie path.  src: reasoned
extern const char str_VaultBoySafeRectGroup_mc_FeaturedItemVau[];
// "InventoryBase_mc"  src: reasoned (the movie clip name)
extern const char str_InventoryBase_mc[];
// "PerkPanel0_mc"  src: reasoned (the movie clip name)
extern const char str_PerkPanel0_mc[];
// "PerkPanel1_mc"  src: reasoned (the movie clip name)
extern const char str_PerkPanel1_mc[];
// "ItemName_tf"  src: reasoned (the movie clip name)
extern const char str_ItemName_tf[];
// "LegendaryItemDescription_tf"  src: reasoned (the movie clip name)
extern const char str_LegendaryItemDescription_tf[];
// "InventoryBracketBase_mc"  src: reasoned (the movie clip name)
extern const char str_InventoryBracketBase_mc[];
// "ModSlotBracketBase_mc"  src: reasoned (the movie clip name)
extern const char str_ModSlotBracketBase_mc[];
// "ModBracketBase_mc"  src: reasoned (the movie clip name)
extern const char str_ModBracketBase_mc[];
// "ItemCardList_mc"  src: reasoned (the movie clip name)
extern const char str_ItemCardList_mc[];
// "CurrentModsBase_mc"  src: reasoned (the movie clip name)
extern const char str_CurrentModsBase_mc[];
// "visible"  src: reasoned (the movie clip name)
extern const char str_visible[];


namespace ExamineMenu {
    // The examine menu's movie root.  src: PC_PDB_2019 (class name); layout src: reasoned (the constructor's stores)
    class FXExamineMenu : public BSGFxShaderFXTarget {
    public:
        // The menu's item list part.  src: PC_PDB_2019 (class name)
        class FXExamineSubMenu : public BSGFxShaderFXTarget {
        public:
            // ExamineMenu::FXExamineMenu::FXExamineSubMenu::FXExamineSubMenu  // src: PC_PDB_2019 0x140b225b0
            FXExamineSubMenu(const Scaleform::GFx::Value& value);
            uint8_t padB0[0xb0];
        };

        // A zeroed record.  src: reasoned (two dwords and a byte, stored as a qword and a byte)
        struct Slot {
            Slot() : first(0), second(0), set(false) {}
            uint32_t first;
            uint32_t second;
            bool set;
        };

        FXExamineMenu(const Scaleform::GFx::Value& value);
        BSEventNotifyControl ProcessEvent(const ApplyColorUpdateEvent& event, BSTEventSource<ApplyColorUpdateEvent>* source);

        FXExamineSubMenu inventoryBase;          // +0B0
        BSGFxShaderFXTarget perkPanel0;          // +210
        BSGFxShaderFXTarget perkPanel1;          // +2C0
        BSGFxShaderFXTarget perkPanelPath;       // +370
        BSGFxShaderFXTarget itemName;            // +420
        BSGFxShaderFXTarget legendaryItemDescription;  // +4D0
        BSGFxShaderFXTarget inventoryBracketBase;      // +580
        BSGFxShaderFXTarget modSlotBracketBase;        // +630
        BSGFxShaderFXTarget modBracketBase;            // +6E0
        BSGFxShaderFXTarget itemCardList;              // +790
        BSGFxShaderFXTarget currentModsBase;           // +840
        Slot slots[3];                                  // +8F0
        EventSource events;                  // +918
    };
}

// Builds the menu's movie parts from the movie's named clips, then registers them for the shader effects.
// src: PC_PDB_2019 0x140b21c70
ExamineMenu::FXExamineMenu::FXExamineMenu(const Scaleform::GFx::Value& arFlashObject)
    : BSGFxShaderFXTarget(arFlashObject),
      inventoryBase(*GetChildElement(this, GFxValue(), str_InventoryBase_mc)),
      perkPanel0(*GetChildElement(this, GFxValue(), str_PerkPanel0_mc)),
      perkPanel1(*GetChildElement(this, GFxValue(), str_PerkPanel1_mc)),
      perkPanelPath(GetMemberObjectByPath(str_VaultBoySafeRectGroup_mc_FeaturedItemVau)),
      itemName(*GetChildElement(this, GFxValue(), str_ItemName_tf)),
      legendaryItemDescription(*GetChildElement(this, GFxValue(), str_LegendaryItemDescription_tf)),
      inventoryBracketBase(*GetChildElement(this, GFxValue(), str_InventoryBracketBase_mc)),
      modSlotBracketBase(*GetChildElement(this, GFxValue(), str_ModSlotBracketBase_mc)),
      modBracketBase(*GetChildElement(this, GFxValue(), str_ModBracketBase_mc)),
      itemCardList(*GetChildElement(this, GFxValue(), str_ItemCardList_mc)),
      currentModsBase(*GetChildElement(this, GFxValue(), str_CurrentModsBase_mc))
{
    BSGFxShaderFXTarget* sub = &inventoryBase;
    shaderFXObjects.Add(sub);
    const float alpha = real_3f800000;
    perkPanel0.EnableShadedBackground(kBackgroundColorStandard, alpha);
    perkPanel1.EnableShadedBackground(kBackgroundColorStandard, alpha);
    perkPanelPath.EnableShadedBackground(kBackgroundColorStandard, alpha);
    shaderFXObjects.Add(&perkPanel0);
    shaderFXObjects.Add(&perkPanel1);
    shaderFXObjects.Add(&perkPanelPath);
    shaderFXObjects.Add(&itemName);
    shaderFXObjects.Add(&legendaryItemDescription);
    shaderFXObjects.Add(&inventoryBracketBase);
    shaderFXObjects.Add(&modSlotBracketBase);
    shaderFXObjects.Add(&modBracketBase);
    shaderFXObjects.Add(&itemCardList);
    shaderFXObjects.Add(&currentModsBase);
    perkPanelPath.SetMemberBool(str_visible, false);
}
}   // namespace ns_ExamineMenu_FXExamineMenu_ctor

// @f4 0x140b22470  game/interface/menus/ExamineMenu.cpp:1301
namespace ns_ExamineMenu_FXExamineMenu_ShowFeaturedItemVaultBoy {

namespace Scaleform {
namespace GFx {
class Value {
    class ObjectInterface {
    public:
        void ObjectRelease(Value* value, void* object);
    };

    enum ValueType : unsigned { VT_Undefined = 0, VT_String = 6 };

    ObjectInterface* objectInterface;
    ValueType type;
    union {
        void* object;
        const char* string;
    } data;
    uint64_t dataAux;

    bool IsManagedValue() const { return (static_cast<unsigned char>(type >> 6) & 1) != 0; }

    void ReleaseManagedValue()
    {
        if (IsManagedValue()) {
            objectInterface->ObjectRelease(this, data.object);
            objectInterface = nullptr;
        }
    }

public:
    explicit Value(const char* text) : objectInterface(nullptr), type(VT_String)
    {
        data.string = text;
    }

    ~Value()
    {
        ReleaseManagedValue();
        type = VT_Undefined;
    }
};
}
}

class BSGFxObject {
    unsigned char objectState[0x38];

public:
    bool Invoke(const char* method, Scaleform::GFx::Value* result,
                const Scaleform::GFx::Value* args, unsigned argc);

    template <class T> void InvokeT(const char* method, T value)
    {
        Scaleform::GFx::Value arg(value);
        Invoke(method, nullptr, &arg, 1);
    }
};

template <class T> class BSTOptional {
    typename std::aligned_storage<sizeof(T), __alignof(T)>::type storage;
    bool hasValue;

    T& GetValue() { return *reinterpret_cast<T*>(&storage); }
    const T& GetValue() const { return *reinterpret_cast<const T*>(&storage); }
    bool IsEqual(const T& value) const { return hasValue && value == GetValue(); }

public:
    BSTOptional& operator=(const T& value)
    {
        if (hasValue) {
            GetValue() = value;
        } else {
            new (&storage) T(value);
            hasValue = true;
        }
        return *this;
    }

    bool SetValueIfDifferent(const T& value)
    {
        const bool different = !IsEqual(value);
        if (different)
            *this = value;
        return different;
    }
};

class ShowingFeaturedItemVaultBoyEvent {
public:
    typedef bool ValueType;
};

template <class Event> class BSTValueEventSource {
    BSTOptional<typename Event::ValueType> currentValue;
    BSSpinLock lock;

public:
    virtual ~BSTValueEventSource();
    void BroadcastEvent();

    bool SetValueIfDifferent(const typename Event::ValueType& value)
    {
        BSAutoLock<BSSpinLock> guard(lock);
        const bool different = currentValue.SetValueIfDifferent(value);
        if (different)
            BroadcastEvent();
        return different;
    }
};

extern SettingT<GameSettingCollection> iFeaturedItemVaultboyWaitTime;

class ExamineMenu {
public:
    class FXExamineMenu {
        struct FeaturedItemTimer {
            float remainingSeconds;
            float initialSeconds;
            bool active;
        };

        unsigned char menuState[0x378];
        BSGFxObject featuredItemVaultBoy;
        unsigned char examineState[0x540];
        FeaturedItemTimer waitTimer;
        FeaturedItemTimer displayTimer;
        FeaturedItemTimer unloadTimer;
        BSTValueEventSource<ShowingFeaturedItemVaultBoyEvent> showingFeaturedItemVaultBoy;

    public:
        void ShowFeaturedItemVaultBoy(const BSFixedStringCS& swfPath);
    };
};

// src: PC_PDB_2019 0x140b22470
void ExamineMenu::FXExamineMenu::ShowFeaturedItemVaultBoy(const BSFixedStringCS& arSwfName)
{
    showingFeaturedItemVaultBoy.SetValueIfDifferent(true);

    const float seconds = iFeaturedItemVaultboyWaitTime.uValue.u * 0.001f;
    waitTimer.active = true;
    waitTimer.remainingSeconds = seconds;
    waitTimer.initialSeconds = seconds;

    featuredItemVaultBoy.InvokeT("SWFLoad", arSwfName.QString());
}
}   // namespace ns_ExamineMenu_FXExamineMenu_ShowFeaturedItemVaultBoy

// @f4 0x140b225b0  game/interface/menus/ExamineMenu.cpp:1310
namespace ns_ExamineMenu_FXExamineMenu_FXExamineSubMenu_ctor {
namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: modding community (Buffout 4 PDB)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VTC_ManagedBit = 0x40,
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);
    };

    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    void* pData;
    void* DataAux;
};

}  // namespace GFx
}  // namespace Scaleform

// The game's handle on a movie value.  src: PC_PDB_2019 (class name)
class GFxValue : public Scaleform::GFx::Value {
public:
    GFxValue() {}
};

// GetChildElement  // src: PC_PDB_2019 0x1420f0dc0
GFxValue* GetChildElement(GFxValue* parent, GFxValue& child, const char* name);

// A movie object the game holds.  src: PC_PDB_2019 (class name)
class BSGFxObject : public GFxValue {
public:
    // BSGFxObject::GetMemberObjectByPath  // src: PC_PDB_2019 0x1420f0e00
    Scaleform::GFx::Value GetMemberObjectByPath(const char* path) const;
    // BSGFxObject::SetMemberBool  // src: PC_PDB_2019 0x1420f1130
    void SetMemberBool(const char* name, bool value);
};

// A display object of a movie.  src: PC_PDB_2019 (class name); layout src: reasoned (the vtable store at +0, the
// movie object at +8)
class BSGFxDisplayObject : public BSGFxObject {
public:
    virtual ~BSGFxDisplayObject();
    uint8_t pad28[0x28];
};

enum BSEventNotifyControl {
    kContinue = 0,
};


enum BackgroundColorTypes {
    kBackgroundColorDefault = 0,
    kBackgroundColorStandard = 1,
};

// A BSTArray of pointers.  src: PC_PDB_2019 (class name BSTArray)
template <class T>
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const T& item)
    {
        uint32_t currentCapacity = capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(T));
        if (index != (uint32_t)-1) {
            new (&data[index]) T(item);
        }
        return index;
    }
    uint32_t Add(T&& item)
    {
        uint32_t currentCapacity = capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(T));
        new (&static_cast<T*>(data)[index]) T(static_cast<T&&>(item));
        return index;
    }
};

// A display object drawn with the game's shader effects.  src: PC_PDB_2019 (class name); layout src: modding
// community (CommonLibF4: shaderFXObjects at +0x90)
class BSGFxShaderFXTarget : public BSGFxDisplayObject, public BSTEventSink<ApplyColorUpdateEvent> {
public:
    // BSGFxShaderFXTarget::BSGFxShaderFXTarget  // src: PC_PDB_2019 0x1420f1770
    BSGFxShaderFXTarget(const Scaleform::GFx::Value& value);
    virtual ~BSGFxShaderFXTarget();
    BSEventNotifyControl ProcessEvent(const ApplyColorUpdateEvent& event, BSTEventSource<ApplyColorUpdateEvent>* source);

    // BSGFxShaderFXTarget::EnableShadedBackground  // src: PC_PDB_2019 0x1420f1c20
    void EnableShadedBackground(BackgroundColorTypes type, float alpha);

    uint8_t pad58[0x38];
    PointerArray<BSGFxShaderFXTarget*> shaderFXObjects;  // +90
    uint8_t padA8[0x8];
};

// A source of one event, registered by the site under its address.  src: PC_PDB_2019 (bound name)
class EventSource {
public:
    // EventSource::EventSource  // src: PC_PDB_2019 0x140b2ea10
    EventSource();
    void* unk00;  // src: reasoned (the member is 8-byte aligned)
    uint8_t pad08[0x50];
};

// The alpha of a shaded background (1.0).  src: reasoned
extern const float real_3f800000;
// "Brackets_mc"  src: reasoned (the movie clip name)
extern const char str_Brackets_mc[];

namespace ExamineMenu {
    // The examine menu's movie root.  src: PC_PDB_2019 (class name)
    class FXExamineMenu {
    public:
        // The menu's item list part.  src: PC_PDB_2019 (class name); layout src: reasoned (the constructor's stores)
        class FXExamineSubMenu : public BSGFxShaderFXTarget {
        public:
            FXExamineSubMenu(const Scaleform::GFx::Value& value);
            BSEventNotifyControl ProcessEvent(const ApplyColorUpdateEvent& event, BSTEventSource<ApplyColorUpdateEvent>* source);

            BSGFxShaderFXTarget brackets;  // +0B0
        };
    };
}

// Builds the brackets from the movie's clip and registers them for the shader effects.  src: PC_PDB_2019 0x140b225b0
ExamineMenu::FXExamineMenu::FXExamineSubMenu::FXExamineSubMenu(const Scaleform::GFx::Value& arFlashObject)
    : BSGFxShaderFXTarget(arFlashObject),
      brackets(*GetChildElement(this, GFxValue(), str_Brackets_mc))
{
    brackets.EnableShadedBackground(kBackgroundColorStandard, real_3f800000);
    shaderFXObjects.Add(&brackets);
}
}   // namespace ns_ExamineMenu_FXExamineMenu_FXExamineSubMenu_ctor

// @f4 0x140b22b50  game/interface/menus/ExamineMenu.cpp:1535
namespace ns_ExamineMenu_lambda_889f7d8b_operator_call {
namespace Scaleform
{
	namespace GFx
	{
		class Value;

		class ObjectInterface
		{
		public:
			void ObjectRelease(Value* a_value, void* a_data);                                          // ObjectRelease
			bool SetMember(void* a_data, const char* a_name, const Value& a_value, bool a_isDObj);  // SetMember
			bool PushBack(void* a_data, const Value& a_value);                                    // PushBack
		};

		class Value
		{
		public:
			enum ValueType
			{
				VT_String = 6,
				VT_DisplayObject = 10,
				VTC_ManagedBit = 0x40,
				VTC_TypeMask = 0x8F
			};

			Value() : pObjectInterface(0), Type(0) {}
			Value(const char* a_string) : pObjectInterface(0), Type(VT_String) { mValue.pString = a_string; }
			~Value()
			{
				if (IsManagedValue())
					ReleaseManagedValue();
			}

			bool IsManagedValue() const { return ((Type >> 6) & 1) != 0; }
			bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
			void ReleaseManagedValue() { pObjectInterface->ObjectRelease(this, mValue.pData); }

			bool SetMember(const char* a_name, const Value& a_value)
			{
				return pObjectInterface->SetMember(mValue.pData, a_name, a_value, IsDisplayObject());
			}
			bool PushBack(const Value& a_value) { return pObjectInterface->PushBack(mValue.pData, a_value); }

			ObjectInterface* pObjectInterface;  // 00
			uint32_t         Type;              // 08
			union
			{
				const char* pString;
				void*       pData;
			} mValue;                           // 10
			uint64_t         DataAux;           // 18
		};

		class Movie
		{
		public:
			void CreateObject(Value* a_value, const char* a_className, const Value* a_args, uint32_t a_numArgs);  // CreateObject
		};
	}
}

using Scaleform::GFx::Value;

class TESFullName
{
public:
	virtual void Unk00();
	virtual void GetFormComponentType();
	virtual void InitializeDataComponent();
	virtual void ClearDataComponent();
	virtual void InitComponent();
	virtual void Unk05();
	virtual void Unk06();
	virtual void GetFullNameLength();
	virtual const char* GetText();  // 40
};

struct TextOwner
{
	uint8_t     unk00[0x68];
	TESFullName text;  // 68
};

struct TextEntry
{
	TextOwner* owner;  // 00
};

struct MenuHolder
{
	uint8_t                    unk00[0x40];
	Scaleform::GFx::Movie*     movie;  // 40
};

// src: string "text" - visitor that appends one { text } object per entry to a Scaleform array.
struct TextArrayBuilder
{
	uint32_t ExamineMenu_lambda_889f7d8b_operator_call(TextEntry* a_entry);

	MenuHolder* menu;   // 00
	Value*      array;  // 08
};

uint32_t TextArrayBuilder::ExamineMenu_lambda_889f7d8b_operator_call(TextEntry* atuple)
{
	Value obj;
	menu->movie->CreateObject(&obj, 0, 0, 0);
	{
		Value text(atuple->owner->text.GetText());
		obj.SetMember("text", text);
	}
	array->PushBack(obj);
	return BSContainer::Continue;
}
}   // namespace ns_ExamineMenu_lambda_889f7d8b_operator_call

// @f4 0x140b22da0  game/interface/menus/ExamineMenu.cpp:1603
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_ExamineMenu_lambda_aaf486ae_operator_call {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// BSFixedString::BSFixedString(const char*) and ~BSFixedString, on the shared layout
BSFixedString* BSFixedString_ctor_char(BSFixedString* apString, const char* apText);
void BSFixedString_dtor(BSFixedString* apString);

class NiNode;

class NiAVObject : public NiRefObject
{
public:
	virtual void GetRTTI();
	virtual void Unk18();
	virtual NiNode* IsNode();   // 20
	virtual void IsSwitchNode();
	virtual void IsFadeNode();
	virtual void IsMultiBoundNode();
	virtual void IsGeometry();
	virtual void IsTriStrips();
	virtual void IsTriShape();
	virtual void IsDynamicTriShape();
	virtual void IsSegmentedTriShape();
	virtual void IsSubIndexTriShape();
	virtual void IsNiGeometry();
	virtual void IsNiTriBasedGeom();
	virtual void IsNiTriShape();
	virtual void IsParticlesGeom();
	virtual void IsParticleSystem();
	virtual void IsLinesGeom();
	virtual void IsLight();
	virtual void IsBhkNiCollisionObject();
	virtual void IsBhkBlendCollisionObject();
	virtual void IsBhkRigidBody();
	virtual void IsBhkLimitedHingeConstraint();
	virtual void IsbhkNPCollisionObject();
	virtual void CreateClone();
	virtual void LoadBinary();
	virtual void LinkObject();
	virtual void RegisterStreamables();
	virtual void SaveBinary();
	virtual void IsEqual();
	virtual void ProcessClone();
	virtual void PostLinkObject();
	virtual void StreamCanSkip();
	virtual void GetStreamableRTTI();
	virtual void GetBlockAllocationSize();
	virtual void GetGroup();
	virtual void SetGroup();
	virtual void IsNiControllerManager();
	virtual void UpdateControllers();
	virtual void PerformOp();
	virtual void AttachProperty();
	virtual void SetMaterialNeedsUpdate();
	virtual void SetDefaultMaterialNeedsUpdateFlag();
	virtual void SetAppCulled();
	virtual NiAVObject* GetObjectByName(const BSFixedString& arName);   // 170

	static void* operator new(size_t auiSize);
	static void operator delete(void* apMemory);
};

class NiNode : public NiAVObject
{
public:
	NiNode(unsigned int auiChildCount);

	char pad010[0x130];
};

// NiObjectNET::SetName
void NiObjectNET_SetName_2(NiAVObject* apObject, const BSFixedString& arName);



template <class T1, class T2>
struct BSTTuple
{
	BSTTuple(T1 aFirst, T2 aSecond) : first(aFirst), second(aSecond) {}

	T1 first;    // 00
	T2 second;   // 08
};

typedef BSTTuple<NiAVObject*, const BGSKeyword*> NodeKeyword;

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
	bool Insert(uint32_t auiIndex, const T& arItem)
	{
		if (!InsertUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(this), QBuffer(), QAllocSize(), auiIndex,
		                         sizeof(T)))
			return false;
		new (static_cast<T*>(QBuffer()) + auiIndex) T(arItem);
		return true;
	}

	template <class Less>
	void InsertSorted(const T& arItem, void* apContext);
};

// The sort order of the keyword nodes (a lambda in the game).
struct NodeKeywordLess
{
	NodeKeywordLess() {}
};

// FindFirstGreaterEqualSorted<BSTTuple<NiAVObject*, const BGSKeyword*>, ...>
uint32_t FindFirstGreaterEqualSorted_NiAVObject_BGSKeyword_lambda_415acfef_bool(BSTArray<NodeKeyword>* apArray, const NodeKeyword& arItem, void* apContext,
                       const NodeKeywordLess& arLess);

template <class T>
template <class Less>
void BSTArray<T>::InsertSorted(const T& arItem, void* apContext)
{
	uint32_t uiIndex = FindFirstGreaterEqualSorted_NiAVObject_BGSKeyword_lambda_415acfef_bool(this, arItem, apContext, Less());
	if (uiIndex != 0xFFFFFFFF)
		Insert(uiIndex, arItem);
}

class ExamineMenu
{
public:
	virtual ~ExamineMenu();
	virtual void Call();
	virtual void MapCodeObjectFunctions();
	virtual void ProcessMessage();
	virtual void AdvanceMovie();
	virtual void PreDisplay();
	virtual void PostDisplay();
	virtual void PassesRenderConditionText();
	virtual void SetIsTopButtonBar();
	virtual void OnMenuStackChanged();
	virtual void OnMenuDisplayStateChanged();
	virtual void OnAddedToMenuStack();
	virtual void OnRemovedFromMenuStack();
	virtual void CanAdvanceMovie();
	virtual void CanHandleWhenDisabled();
	virtual void OnButtonEventRelease();
	virtual void CacheShaderFXQuadsForRenderer_Impl();
	virtual void TransferCachedShaderFXQuadsForRenderer();
	virtual void SetViewportRect();
	virtual void AppendShaderFXInfos();
	virtual void OnHideMenu();
	virtual void UpdateMenu();
	virtual void BuildCanceled();
	virtual void BuildConfirmed();
	virtual void GetWorkbenchHasInventory();
	virtual void QCurrentModChoiceData();
	virtual void ShowBuildFailureMessage();
	virtual void TryCreate();
	virtual void GetInventoryEntryEquipState();
	virtual void ShowCurrent3D();
	virtual void GetCurrentObj();
	virtual void FindWeaponMods();
	virtual void BuildPossibleModList();
	virtual void SwitchMod();
	virtual void NextItemPart();
	virtual void PreviousItemPart();
	virtual void AttachModToPreview();
	virtual void GetInitialObjectInstanceExtra();
	virtual void GetObjectInstanceExtra();
	virtual void GetItemExtraDataList();
	virtual void HighlightWeaponPart();
	virtual void ResetHighlight();
	virtual void CreateModdedInventoryItem();
	virtual void RevertToInventoryItem();
	virtual void GetCurrentName();
	virtual void RenameCurrent();
	virtual void UpdateItemCard();
	virtual void UpdateItemList();
	virtual void GetBuildConfirmButtonLabel();
	virtual void GetBuildConfirmQuestion();
	virtual void GetCanRepairSelectedItem();
	virtual NiAVObject* GetPreviewRoot();   // 198
	virtual void GetCurrent3DLoaded();
	virtual void GetIsValidInventoryItem();
	virtual void GetMenuName();
	virtual void OnSwitchBaseItem();
	virtual void PopulateInventoryItemObj();
	virtual void RegisterMenuComponents();
	virtual void RepairSelectedItem();
	virtual void SetFilter();
	virtual void SetMouseRotation();
	virtual void ToggleItemEquipped();
	virtual void UpdateModSlotList();
	virtual void UpdateModChoiceList();
	virtual void GetRankSuffix();
	virtual void QIgnoreRank();
	virtual void ShouldInitToFirstMod();
	virtual void SetDataForConditionCheck();
	virtual void AddLooseModToModChoiceArray();
	virtual bool IsKeywordShown(const BGSKeyword* apKeyword);   // 228

	char pad008[0x438];
	BSTArray<NodeKeyword> KeywordNodesA;   // 440
};

class TaskQueueInterface
{
public:
	void QueueNodeAttach(NiAVObject* __restrict apObject, NiNode* __restrict apParent, bool abFirst, bool abForce);
};

// Q14: the task queue, a global without a name in the symbol map
extern TaskQueueInterface* TaskQueueInterface_pInstance;


// The captures of the lambda ExamineMenu runs over an item's keywords.
struct KeywordNodeClosure
{
	ExamineMenu* pMenu;   // 00
	void* pContext;       // 08

	int ExamineMenu_lambda_aaf486ae_operator_call(const BGSKeyword* aKeyword) const;
};

// src: PC_PDB_2019 0x140b22da0 (<lambda_aaf486ae635a32037f39251aafe5c0ac>::operator())
// Finds or makes the preview node named after the keyword (the part of its editor ID after the last '_') and files it,
// with the keyword, in the menu's sorted list.
int KeywordNodeClosure::ExamineMenu_lambda_aaf486ae_operator_call(const BGSKeyword* aKeyword) const
{
	NiPointer<NiAVObject> spRoot;
	const char* pName = aKeyword->GetFormEditorID();
	const char* p = pName;
	for (int c = *p++; c; c = *p++)
		if (c == '_')
			pName = p;


	spRoot = pMenu->GetPreviewRoot();
	if (spRoot && pName && *pName)
	{
		char nodeName[260] = "\0";
		strcpy_s(nodeName, 260, "P-");
		strcat_s(nodeName, 260, pName);
		if (pMenu->IsKeywordShown(aKeyword))
		{
			BSFixedString kName;
			NiAVObject* pNode = spRoot->GetObjectByName(*BSFixedString_ctor_char(&kName, nodeName));
			BSFixedString_dtor(&kName);
			if (pNode)
			{
				if (strlen(aKeyword->GetDisplayName()))
				{
					pMenu->KeywordNodesA.InsertSorted<NodeKeywordLess>(NodeKeyword(pNode, aKeyword), pContext);
				}
			}
			else
			{
				NiNode* pNewNode = new NiNode(0);
				TaskQueueInterface* pQueue = TaskQueueInterface_pInstance;
				pQueue->QueueNodeAttach(pNewNode, spRoot->IsNode(), true, false);
				BSFixedString kNewName;
				NiObjectNET_SetName_2(pNewNode, *BSFixedString_ctor_char(&kNewName, nodeName));
				BSFixedString_dtor(&kNewName);
				pMenu->KeywordNodesA.InsertSorted<NodeKeywordLess>(NodeKeyword(pNewNode, aKeyword), pContext);
			}
		}
	}
	return BSContainer::Continue;
}
}   // namespace ns_ExamineMenu_lambda_aaf486ae_operator_call
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x140b23180  game/interface/menus/ExamineMenu.cpp:1686
#pragma push_macro("VSLOT")
namespace ns_ExamineMenu_lambda_a26b14a3_operator_call {
namespace BSContainer
{
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};


namespace Scaleform
{
namespace GFx
{
class Value
{
public:
    enum ValueTypeControl
    {
        VTC_ConvertBit = 0x80,
        VTC_ManagedBit = 0x40,
        VTC_TypeMask = VTC_ConvertBit | 0x0F
    };

    enum ValueType
    {
        VT_Undefined = 0x00,
        VT_Null = 0x01,
        VT_Boolean = 0x02,
        VT_Int = 0x03,
        VT_UInt = 0x04,
        VT_Number = 0x05,
        VT_String = 0x06,
        VT_StringW = 0x07,
        VT_Object = 0x08,
        VT_Array = 0x09,
        VT_DisplayObject = 0x0A
    };

    class ObjectInterface
    {
    public:
        bool SetMember(void* pdata, const char* name, const Value& value, bool isdobj);
        void ObjectRelease(Value* val, void* pobj);
        bool PushBack(void* pdata, const Value& value);
    };

    union ValueUnion
    {
        int IValue;
        unsigned UValue;
        double NValue;
        bool BValue;
        const char* pString;
        void* pData;
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(int v) : pObjectInterface(0), Type(VT_Int) { mValue.IValue = v; }
    Value(const char* ps) : pObjectInterface(0), Type(VT_String) { mValue.pString = ps; }
    ~Value() { if (IsManagedValue()) ReleaseManagedValue(); Type = VT_Undefined; }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }

    bool SetMember(const char* name, const Value& val) { return pObjectInterface->SetMember(mValue.pData, name, val, IsDisplayObject()); }
    bool PushBack(const Value& val) { return pObjectInterface->PushBack(mValue.pData, val); }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    unsigned __int64 DataAux;
};

class Movie
{
public:
    // CreateObject (no name in the map)
    void Scaleform_GFx_Movie_CreateObject(Value* pval, const char* className, const Value* pargs, unsigned nargs);
};
}
}

class BGSObjectInstanceExtra;

// Names of the members the examine menu sets on each slot object.
extern const char str_slotName[];
extern const char str_enabled[];
extern const char str_filterFlag[];

#define VSLOT(n) virtual void VirtualSlot##n();

class ExamineMenu
{
public:
    VSLOT(0) VSLOT(1) VSLOT(2) VSLOT(3) VSLOT(4) VSLOT(5) VSLOT(6) VSLOT(7) VSLOT(8) VSLOT(9)
    VSLOT(10) VSLOT(11) VSLOT(12) VSLOT(13) VSLOT(14) VSLOT(15) VSLOT(16) VSLOT(17) VSLOT(18) VSLOT(19)
    VSLOT(20) VSLOT(21) VSLOT(22) VSLOT(23) VSLOT(24) VSLOT(25) VSLOT(26) VSLOT(27) VSLOT(28) VSLOT(29)
    VSLOT(30) VSLOT(31) VSLOT(32) VSLOT(33) VSLOT(34) VSLOT(35) VSLOT(36) VSLOT(37)
    virtual BGSObjectInstanceExtra* VirtualSlot38();   // +0x130: the examined item's instance data
    VSLOT(39)
    VSLOT(40) VSLOT(41) VSLOT(42) VSLOT(43) VSLOT(44) VSLOT(45) VSLOT(46) VSLOT(47) VSLOT(48) VSLOT(49)
    VSLOT(50) VSLOT(51) VSLOT(52) VSLOT(53) VSLOT(54) VSLOT(55) VSLOT(56) VSLOT(57) VSLOT(58) VSLOT(59)
    VSLOT(60) VSLOT(61) VSLOT(62) VSLOT(63) VSLOT(64) VSLOT(65) VSLOT(66) VSLOT(67) VSLOT(68)
    virtual bool VirtualSlot69(BGSKeyword* apKeyword);   // +0x228

    char cPad08[0x40 - 0x08];
    Scaleform::GFx::Movie* uiMovie;   // 40
    char cPad48[0x5ed - 0x48];
    bool bFlag5ed;                    // 5ED
};

// The outer lambda's second by-reference capture; its type is not known (only its address is passed on).
struct ExamineModEntry;

// The captures of the per-mod lambda this function builds (all by reference, in order of first use).
struct ExamineSlotModLambda
{
    const BSTTuple<unsigned int, BGSKeyword*>& rtuple;
    ExamineModEntry*& rpEntry;
    ExamineMenu* const& rpMenu;
    Scaleform::GFx::Value& robj;
    Scaleform::GFx::Value& rslotList;
    bool& rbnameFound;
};

// The game builds this object on the stack around the per-mod lambda: a stop flag and the functor, both by
// reference; lambda_a687... (the type the callee is instantiated with) captures it by reference.
struct ExamineSlotModWrapper
{
    bool& rbStop;
    ExamineSlotModLambda& rfunc;
};

struct lambda_a687f2d4cab31158512ee36627f26c91
{
    ExamineSlotModWrapper& rwrapper;
};

class BGSObjectInstanceExtra
{
public:
    void ForEachModIndexData(const lambda_a687f2d4cab31158512ee36627f26c91& arFunc) const;
};

// src: PC_PDB_2019 name <lambda_a26b14a33f77c792f6853fc038c6b042>::operator() (Game/Interface/Menus/ExamineMenu.cpp):
// the lambda ExamineMenu hands each mod slot to; captures this, one reference and the slot list.
struct ExamineSlotLambda
{
    BSContainer::ForEachResult operator()(const BSTTuple<unsigned int, BGSKeyword*>& atuple) const;

    ExamineMenu* pMenu;
    ExamineModEntry*& rpEntry;
    Scaleform::GFx::Value& rslotList;
};

// src: PC_PDB_2019 0x140b23180
BSContainer::ForEachResult ExamineSlotLambda::operator()(const BSTTuple<unsigned int, BGSKeyword*>& atuple) const
{
    Scaleform::GFx::Value obj;
    pMenu->uiMovie->Scaleform_GFx_Movie_CreateObject(&obj, 0, 0, 0);
    bool bnameFound = false;
    Scaleform::GFx::Value slotName(atuple.second->GetDisplayName());
    obj.SetMember(str_slotName, slotName);
    obj.SetMember(str_enabled, Scaleform::GFx::Value(true));
    BGSObjectInstanceExtra* pExtra = pMenu->VirtualSlot38();
    if (pExtra)
    {
        ExamineSlotModLambda kModFunc = { atuple, rpEntry, pMenu, obj, rslotList, bnameFound };
        bool bStop = false;
        ExamineSlotModWrapper kWrapper = { bStop, kModFunc };
        lambda_a687f2d4cab31158512ee36627f26c91 kFunc = { kWrapper };
        pExtra->ForEachModIndexData(kFunc);
    }
    if (!pMenu->bFlag5ed && !bnameFound && atuple.second->GetDisplayName() && strlen(atuple.second->GetDisplayName()))
    {
        obj.SetMember(str_filterFlag, Scaleform::GFx::Value(pMenu->VirtualSlot69(atuple.second) ? 1 : 2));
        obj.SetMember("text", Scaleform::GFx::Value(atuple.second->GetDisplayName()));
        rslotList.PushBack(obj);
    }
    return BSContainer::kContinue;
}
}   // namespace ns_ExamineMenu_lambda_a26b14a3_operator_call
#pragma pop_macro("VSLOT")

// @f4 0x140b23ea0  game/interface/menus/ExamineMenu.cpp:2468
namespace ns_ExamineMenu_lambda_fe293f0f_operator_call {
// Builds one perk entry object for the perk list of a menu and pushes it into the list array.
// src: reasoned name (member names such as nullMod, text, rank, description, hasRequired and perkData in the executable)

struct MovieInterface;
struct Value;
void Scaleform_GFx_Value_ObjectInterface_SetMember(MovieInterface*, void*, const char*, const Value*, bool);
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(MovieInterface*, Value*, void*);
void Scaleform_GFx_Value_ObjectInterface_PushBack(MovieInterface*, void*, const Value*);

struct Value
{
    MovieInterface* objectInterface;
    enum Type { Undefined, Boolean = 2, UInt = 4, String = 6, Display = 10, Mask = 0x8f } type;
    union { uint32_t integer; void* object; bool boolean; const char* text; } data;
    void* movieState;

    Value() : objectInterface(0), type(Undefined) {}
    explicit Value(bool v) : objectInterface(0), type(Boolean) { data.boolean = v; }
    explicit Value(uint32_t v) : objectInterface(0), type(UInt) { data.integer = v; }
    explicit Value(const char* v) : objectInterface(0), type(String) { data.text = v; }
    ~Value() { Clear(); }
    void Clear()
    {
        if ((static_cast<uint8_t>(static_cast<uint32_t>(type) >> 6) & 1) != 0)
        {
            Scaleform_GFx_Value_ObjectInterface_ObjectRelease(objectInterface, this, data.object);
            objectInterface = 0;
        }
        type = Undefined;
    }
    void SetBoolean(bool v)
    {
        Clear();
        type = Boolean;
        data.boolean = v;
    }
    bool GetBool() const { return data.boolean; }
    void Set(const char* name, const Value& value)
    {
        Scaleform_GFx_Value_ObjectInterface_SetMember(objectInterface, data.object, name, &value, (type & Mask) == Display);
    }
    void PushBack(const Value& value) { Scaleform_GFx_Value_ObjectInterface_PushBack(objectInterface, data.object, &value); }
};

struct MovieView;
void Scaleform_GFx_Movie_CreateObject(MovieView* movie, Value* out, const char* className, const Value* args, uint32_t count);
void Scaleform_GFx_Movie_CreateArray(MovieView* movie, Value* out);
void UIUtils_CreateManagedString(MovieView* movie, Value* out, const char* text);


extern "C" const char str_empty[];

class BSString
{
public:
    BSString() : data(0), size(0), capacity(0) {}
    ~BSString();
    const char* c_str() const { return data ? data : str_empty; }
    char* data;
    uint16_t size;
    uint16_t capacity;
};

class TESDescription
{
public:
    void Get(BSString* out, TESForm* owner);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);

inline void HeapFree(void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Instance_cbuffer.Deallocate(block, false);
}

inline BSString::~BSString()
{
    if (data)
    {
        HeapFree(data);
        data = 0;
    }
}

int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

struct TESFullName
{
    virtual void V00();
    // slot 8
    const char* GetFullName() { return ((const char*(*)(TESFullName*))(*(void***)this)[8])(this); }
};

struct PerkKeywordData
{
    bool BGSTypedKeywordValueArray_4_HasKeyword(void* keyword);
};

struct Globals
{
    uint8_t pad000[0xB18];
    void* nullModKeyword;
};
Globals* BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();

class BGSPerk
{
public:
    void* vtable;
    uint8_t pad08[0x20 - 0x08];
    TESFullName fullName;
    uint8_t pad28[0x30 - 0x28];
    TESDescription description;
    uint8_t pad31[0xB0 - 0x31];
    PerkKeywordData keywords;

    // slot 58
    const char* GetEditorName() { return ((const char*(*)(BGSPerk*))((void**)vtable)[58])(this); }
};

struct ConditionList
{
    bool TESCondition_IsTrue_TESObjectREFR(void* subject, void* target);
};

struct BGSConstructibleObject
{
    uint8_t pad00[0x58];
    TESConditionItem* Conditions;
};

struct ModChoiceData
{
    BGSPerk* perk;
    BGSConstructibleObject* link;
    void* owner;
    uint8_t pad18[0x30 - 0x18];
    uint8_t rank;
};

bool BGSConstructibleObject_ListHasRequiredItems(void* owner, void* list, void* a, void* b);
extern void* pPlayer_2;

// One rank of the visible list.
struct RankElement
{
    void* data[2];
};

struct RankIterator
{
    RankIterator(RankElement* e) : element(e) {}
    bool operator!=(const RankIterator& other) const { return element != other.element; }
    void operator++() { ++element; }
    RankElement* element;
};

struct RankArray : BSTArrayHeapAllocator, BSTArrayBase
{
    RankElement* Data() const { return (RankElement*)data; }
    RankIterator begin() const { return RankIterator(size == 0 ? 0 : Data()); }
    RankIterator end() const { return RankIterator(size == 0 ? 0 : Data() + size); }
};

struct BSReadWriteLock
{
    void BSReadWriteLock_LockForRead();
    void BSReadWriteLock_UnlockRead();
};

// Holds the read lock of the rank list; released by hand.
struct RankLockGuard
{
    RankLockGuard(BSReadWriteLock* l) : lock(l) { lock->BSReadWriteLock_LockForRead(); }
    void Release()
    {
        if (lock)
            lock->BSReadWriteLock_UnlockRead();
    }
    BSReadWriteLock* lock;
};

struct BGSInventoryList
{
    uint8_t pad00[0x58];
    RankArray DataA;
    uint8_t pad70[0x78 - 0x70];
    BSReadWriteLock RWLock;
};

struct TESObjectREFR
{
    uint8_t pad00[0xF8];
    BGSInventoryList* rankList;
};

class ExamineMenu
{
public:
    void* vtable;
    uint8_t pad08[0x40 - 0x08];
    MovieView* pUIMovie;
    uint8_t pad48[0xE0 - 0x48];
    TESObjectREFR* spSharedContainerRef;
    uint8_t padE8[0x250 - 0xE8];
    uint8_t requirementList[8];

    // slot 64
    const char* GetRankText(uint8_t rank) { return ((const char*(*)(ExamineMenu*, uint8_t))((void**)vtable)[64])(this, rank); }
    // slot 67
    void Refresh() { ((void(*)(ExamineMenu*))((void**)vtable)[67])(this); }
};

void ExamineMenu_FillPerkArrayForRecipe(ExamineMenu* menu, ModChoiceData* entry, Value* out);

struct PerkSearch
{
    bool FavoritesManager_IsModFavorite(BGSConstructibleObject* link);
};
extern PerkSearch* BSTSingletonSDMBase_pinstanceS_FavoritesManager;
extern void* nsUIUtils_pModdedObject;
extern void* nsUIUtils_pModdedInstanceData;
extern "C" const char str_empty[];
extern "C" const char str_nullMod[];  // "nullMod"
extern "C" const char str_s_s_5[];  // "%s %s"
extern "C" const char str_rank[];  // "rank"
extern "C" const char str_modTaggedForSearch[];  // "modTaggedForSearch"
extern "C" const char str_perkData[];  // "perkData"
extern "C" const char str_text[];  // "text"
extern "C" const char str_noScroll[];  // "noScroll"
extern "C" const char str_description[];  // "description"
extern "C" const char str_hasRequired[];  // "hasRequired"


struct PerkListBuilder;

// Context for the rank visitor.
struct RankVisitor
{
    ModChoiceData* entry;
    PerkListBuilder* builder;
    Value* object;
    bool* found;
};
int ExamineMenu_lambda_9bab4bf8_operator_call(RankVisitor* visitor, RankElement* element);

struct RankSource
{
    void TESContainer_ForEachContainerObject_lambda_17bbcc4d(void* arg);
};
RankSource* TESObjectREFR_HasContainer();
void* BGSInventoryItem_GetScratchItem();

struct RankSourceArg
{
    void* key;
    RankVisitor* visitor;
};

// Context for the follow-up visitor.
struct LinkVisitor
{
    BGSPerk** perk;
    uint8_t* rank;
    ModChoiceData* entry;
    int32_t* selectIndex;
    int32_t* count;
    void* extra;
};

struct LinkVisitorArg
{
    bool* done;
    LinkVisitor* visitor;
};

struct LinkSource
{
    void BGSObjectInstanceExtra_ForEachMod_lambda_c310b87b(LinkVisitorArg* arg);
};

struct PerkListBuilder
{
    ExamineMenu* menu;
    Value* list;
    LinkSource** source;
    int32_t* selectIndex;
    int32_t* count;
    void* extra;

    int ExamineMenu_lambda_fe293f0f_operator_call(ModChoiceData* entry);
};

int PerkListBuilder::ExamineMenu_lambda_fe293f0f_operator_call(ModChoiceData* entry)
{
    BGSPerk* pmod = entry->perk;
    Value tmpObj;
    Value nullMod;
    Scaleform_GFx_Movie_CreateObject(menu->pUIMovie, &tmpObj, 0, 0, 0);
    nullMod.SetBoolean(pmod->keywords.BGSTypedKeywordValueArray_4_HasKeyword(BSTSingletonImplicit_BGSDefaultObjectManager_QInstance()->nullModKeyword));
    tmpObj.Set(str_nullMod, nullMod);
    uint8_t rank = entry->rank;
    char ptemp[260];
    memset(ptemp, 0, sizeof(ptemp));
    if (rank > 1 && !nullMod.GetBool())
    {
        BGSPerk* form = pmod;
        const char* rankText = menu->GetRankText(rank);
        FormatTextBuffer(ptemp, sizeof(ptemp), str_s_s_5, form->fullName.GetFullName(), rankText);
    }
    else
        strcpy_s(ptemp, sizeof(ptemp), pmod->fullName.GetFullName());
    Value str;
    UIUtils_CreateManagedString(menu->pUIMovie, &str, strlen(ptemp) ? ptemp : pmod->GetEditorName());
    tmpObj.Set(str_text, str);
    {
        Value noScroll(true);
        tmpObj.Set(str_noScroll, noScroll);
    }
    bool looseModFound = false;
    {
    RankVisitor visitor;
    visitor.entry = entry;
    visitor.builder = this;
    visitor.object = &tmpObj;
    visitor.found = &looseModFound;
    BGSInventoryList* rankList = menu->spSharedContainerRef->rankList;
    if (rankList)
    {
        RankLockGuard guard(&rankList->RWLock);
        for (RankIterator it = rankList->DataA.begin(), end = rankList->DataA.end(); it != end; ++it)
        {
            if (ExamineMenu_lambda_9bab4bf8_operator_call(&visitor, it.element) != 1)
                break;
        }
        guard.Release();
    }
    else
    {
        RankSource* source = TESObjectREFR_HasContainer();
        if (source)
        {
            RankSourceArg arg;
            arg.key = BGSInventoryItem_GetScratchItem();
            arg.visitor = &visitor;
            source->TESContainer_ForEachContainerObject_lambda_17bbcc4d(&arg);
        }
    }
    }
    {
        Value rankValue((uint32_t)rank);
        tmpObj.Set(str_rank, rankValue);
    }
    BSString modDescription;
    pmod->description.Get(&modDescription, 0);
    {
        Value descriptionValue(modDescription.c_str());
        tmpObj.Set(str_description, descriptionValue);
    }
    menu->Refresh();
    bool hasRequired = (BGSConstructibleObject_ListHasRequiredItems(entry->owner, menu->requirementList, 0, 0)
        && (!entry->link || !entry->link->Conditions
            || ((ConditionList*)&entry->link->Conditions)->TESCondition_IsTrue_TESObjectREFR(pPlayer_2, pPlayer_2)))
        || looseModFound;
    {
        Value hasRequiredValue(hasRequired);
        tmpObj.Set(str_hasRequired, hasRequiredValue);
    }
    PerkSearch* search = BSTSingletonSDMBase_pinstanceS_FavoritesManager;
    nsUIUtils_pModdedObject = 0;
    nsUIUtils_pModdedInstanceData = 0;
    Value tmpVal;
    tmpVal.SetBoolean(search->FavoritesManager_IsModFavorite(entry->link));
    tmpObj.Set(str_modTaggedForSearch, tmpVal);
    Value tmpArray;
    Scaleform_GFx_Movie_CreateArray(menu->pUIMovie, &tmpArray);
    if (entry->link)
        ExamineMenu_FillPerkArrayForRecipe(menu, entry, &tmpArray);
    tmpObj.Set(str_perkData, tmpArray);
    list->PushBack(tmpObj);
    if (*source && *selectIndex == -1)
    {
        LinkVisitor linkVisitor;
        linkVisitor.perk = &pmod;
        linkVisitor.rank = &rank;
        linkVisitor.entry = entry;
        linkVisitor.selectIndex = selectIndex;
        linkVisitor.count = count;
        linkVisitor.extra = extra;
        bool done = false;
        LinkVisitorArg arg;
        arg.done = &done;
        arg.visitor = &linkVisitor;
        (*source)->BGSObjectInstanceExtra_ForEachMod_lambda_c310b87b(&arg);
    }
    ++*count;
    return BSContainer::Continue;
}
}   // namespace ns_ExamineMenu_lambda_fe293f0f_operator_call

// @f4 0x140b24630  game/interface/menus/ExamineMenu.cpp:2563
namespace ns_ExamineMenu_lambda_b7609155_operator_call {
// src: symbol map
class BSString;
// src: RTTI
class TESForm;
struct MovieValue;
struct ModValue;

void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void* objectInterface, MovieValue* value, const char* data);
void Scaleform_GFx_Value_ObjectInterface_SetMember(void* objectInterface, void* data, const char* name, MovieValue* value, bool isDisplayObject);
void Scaleform_GFx_Value_ObjectInterface_PushBack(void* objectInterface, void* data, const ModValue* value);

// A Scaleform value: its object interface, type tag and payload.
struct ModValue
{
    void* objectInterface;           // 0x00
    uint32_t type;                   // 0x08
    union
    {
        void* raw;
        bool boolean;
        uint32_t number;
        const char* string;
    };                               // 0x10
    uint64_t field18;

    ModValue() : objectInterface(0), type(0) {}
    explicit ModValue(bool value) : objectInterface(0), type(2) { boolean = value; }
    explicit ModValue(uint32_t value) : objectInterface(0), type(4) { number = value; }
    explicit ModValue(const char* value) : objectInterface(0), type(6) { string = value; }
    ~ModValue()
    {
        if (IsManaged())
        {
            Scaleform_GFx_Value_ObjectInterface_ObjectRelease(objectInterface, reinterpret_cast<MovieValue*>(this), string);
            objectInterface = 0;
        }
        type = 0;
    }

    bool IsManaged() const { return (static_cast<uint8_t>(type >> 6) & 1) != 0; }
    bool IsDisplayObject() const { return (type & 0x8f) == 0xa; }

    void SetBoolean(bool value)
    {
        if (IsManaged())
        {
            Scaleform_GFx_Value_ObjectInterface_ObjectRelease(objectInterface, reinterpret_cast<MovieValue*>(this), string);
            objectInterface = 0;
        }
        type = 2;
        boolean = value;
    }

    void SetMember(const char* name, const ModValue& value)
    {
        Scaleform_GFx_Value_ObjectInterface_SetMember(objectInterface, raw, name,
                      reinterpret_cast<MovieValue*>(const_cast<ModValue*>(&value)), IsDisplayObject());
    }

    void PushBack(const ModValue& value)
    {
        Scaleform_GFx_Value_ObjectInterface_PushBack(objectInterface, raw, &value);
    }
};

struct OwnedObject;
extern uint64_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(uint64_t* manager, int* state);
void MemoryManager_Deallocate(uint64_t* manager, OwnedObject* block, int aligned);

// src: symbol map
class BSString
{
public:
    BSString() : text(0), lengths(0) {}
    ~BSString()
    {
        char* block = text;
        if (block)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, reinterpret_cast<OwnedObject*>(block), 0);
            text = 0;
        }
    }

    char* text;                      // 0x00
    uint32_t lengths;                // 0x08
};

static inline const char* TextOrEmpty(const BSString& s) { return s.text ? s.text : ""; }

// src: RTTI TESDescription
class TESDescription
{
public:
    void Get(BSString* text, TESForm* owner);
};

struct NamedPart
{
    virtual void unk00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void unk28();
    virtual void unk30();
    virtual void GetFullNameLength();
    virtual const char* GetFullName();   // 0x40
    void* strFullName_StringData_pData;
    uint64_t field10;
    uint64_t field18;
};

struct Mod
{
    uint8_t field00[0x20];
    NamedPart* NamePart() { return reinterpret_cast<NamedPart*>(reinterpret_cast<uint8_t*>(this) + 0x20); }
    TESDescription* Description() { return reinterpret_cast<TESDescription*>(reinterpret_cast<uint8_t*>(this) + 0x30); }
    uint8_t* Requirements() { return reinterpret_cast<uint8_t*>(this) + 0xb0; }
    uint16_t AttachPoint() const { return *reinterpret_cast<const uint16_t*>(reinterpret_cast<const uint8_t*>(this) + 0xc0); }
};

struct TESObjectMISC
{
    uint8_t field00[0x10];
    uint32_t iFormFlags;                  // 0x10
    uint8_t unk14[6];
    uint8_t cFormType;                // 0x1a
};

struct ExtraNode
{
    uint8_t field00[0x10];
    ExtraNode* next;       // 0x10
    void* data;                      // 0x18
};

struct InventoryEntry
{
    TESObjectMISC* form;   // 0x00
    ExtraNode* extra;      // 0x08
};

struct AttachSlot
{
    void* field00;
    void* point;                     // 0x08
};

struct ExamineMenu
{
    virtual void unk00();
    virtual void Call();
    virtual void MapCodeObjectFunctions();
    virtual void ProcessMessage();
    virtual void AdvanceMovie();
    virtual void PreDisplay();
    virtual void PostDisplay();
    virtual void PassesRenderConditionText();
    virtual void SetIsTopButtonBar();
    virtual void OnMenuStackChanged();
    virtual void OnMenuDisplayStateChanged();
    virtual void OnAddedToMenuStack();
    virtual void OnRemovedFromMenuStack();
    virtual void CanAdvanceMovie();
    virtual void CanHandleWhenDisabled();
    virtual void OnButtonEventRelease();
    virtual void CacheShaderFXQuadsForRenderer_Impl();
    virtual void TransferCachedShaderFXQuadsForRenderer();
    virtual void SetViewportRect();
    virtual void AppendShaderFXInfos();
    virtual void OnHideMenu();
    virtual void UpdateMenu();
    virtual void BuildCanceled();
    virtual void BuildConfirmed();
    virtual void GetWorkbenchHasInventory();
    virtual void QCurrentModChoiceData();
    virtual void ShowBuildFailureMessage();
    virtual void TryCreate();
    virtual void GetInventoryEntryEquipState();
    virtual void ShowCurrent3D();
    virtual void* GetCurrentObj();
    virtual void FindWeaponMods();
    virtual void BuildPossibleModList();
    virtual void SwitchMod();
    virtual void NextItemPart();
    virtual void PreviousItemPart();
    virtual void AttachModToPreview();
    virtual void GetInitialObjectInstanceExtra();
    virtual void GetObjectInstanceExtra();
    virtual void* GetItemExtraDataList();
    virtual void HighlightWeaponPart();
    virtual void ResetHighlight();
    virtual void CreateModdedInventoryItem();
    virtual void RevertToInventoryItem();
    virtual void GetCurrentName();
    virtual void RenameCurrent();
    virtual void UpdateItemCard();
    virtual void UpdateItemList();
    virtual void GetBuildConfirmButtonLabel();
    virtual void GetBuildConfirmQuestion();
    virtual void GetCanRepairSelectedItem();
    virtual void GetCurrent3D();
    virtual void GetCurrent3DLoaded();
    virtual void GetIsValidInventoryItem();
    virtual void GetMenuName();
    virtual void OnSwitchBaseItem();
    virtual void PopulateInventoryItemObj();
    virtual void RegisterMenuComponents();
    virtual void RepairSelectedItem();
    virtual void SetFilter();
    virtual void SetMouseRotation();
    virtual void ToggleItemEquipped();
    virtual void UpdateModSlotList();
    virtual void UpdateModChoiceList();
    virtual const char* GetRankSuffix(uint32_t rank);
    virtual void QIgnoreRank();
    virtual void ShouldInitToFirstMod();
    virtual void SetDataForConditionCheck();
    virtual bool AddLooseModToModChoiceArray(Mod* mod, uint8_t rank);

    uint8_t* Base() { return reinterpret_cast<uint8_t*>(this); }
    void* View() { return *reinterpret_cast<void**>(Base() + 0x40); }
    uint8_t* KnownMods() { return Base() + 0x2d0; }
    AttachSlot* Slots() { return *reinterpret_cast<AttachSlot**>(Base() + 0x440); }
    uint32_t SlotIndex() { return *reinterpret_cast<uint32_t*>(Base() + 0x460); }
};

struct SelectContext
{
    Mod** mod;
    uint8_t* rank;
    uint32_t* index;
    void* field18;
    void* field20;
};

struct SelectResult
{
    bool* found;
    SelectContext* context;
};

struct SelectVisitor
{
    SelectResult* result;
};

struct AddLooseMod
{
    ExamineMenu* menu;         // 0x00
    ModValue* list;        // 0x08
    void** selection;                // 0x10
    uint32_t* index;                 // 0x18
    void* field20;
    void* field28;
};

Mod* TESObjectMISC_GetDefaultMod(TESObjectMISC* form);
void* BGSKeyword_GetTypedKeywordByIndex(uint32_t kind, uint16_t attachPoint);
bool BGSMod_Attachment_Mod_CanBeUsedOnForm(Mod* mod, void* instance, void* item);
int Find_lambda_18a51ba4(uint8_t* known, InventoryEntry* entry, uint32_t start, AddLooseMod** context);
void Scaleform_GFx_Movie_CreateObject(void* view, ModValue* value, void* first, void* second, uint32_t count);
uint8_t* BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
bool BGSTypedKeywordValueArray_4_HasKeyword(uint8_t* requirements, void* player);
uint32_t ExtraDataList_GetModRank(void* data);
int BSsprintf_char_uint64(char* buffer, size_t size, const char* format, ...);
void UIUtils_CreateManagedString(void* view, ModValue* value, const char* text);
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_1107c60e(void*,void*);

static inline int FindKnownMod(AddLooseMod* context, InventoryEntry* entry)
{
    uint8_t* known = context->menu->KnownMods();
    AddLooseMod* self = context;
    return Find_lambda_18a51ba4(known, entry, 0, &self);
}

// Adds a loose weapon or armor mod from the inventory to the menu's list.
int ExamineMenu_lambda_b7609155_operator_call(AddLooseMod* context, InventoryEntry* entry)
{
    TESObjectMISC* form = entry->form;
    if (form && form->cFormType == 0x23 && (static_cast<uint8_t>(form->iFormFlags >> 7) & 1))
    {
        Mod* pmod = TESObjectMISC_GetDefaultMod(form);
        void* slotPoint = context->menu->Slots()[context->menu->SlotIndex()].point;
        if (BGSKeyword_GetTypedKeywordByIndex(2, pmod->AttachPoint()) == slotPoint)
        {
            if (BGSMod_Attachment_Mod_CanBeUsedOnForm(pmod, context->menu->GetCurrentObj(), context->menu->GetItemExtraDataList()))
            {
                if (FindKnownMod(context, entry) == -1)
                {
                    ModValue tmpObj;
                    ModValue nullMod;
                    Scaleform_GFx_Movie_CreateObject(context->menu->View(), &tmpObj, 0, 0, 0);
                    void* player = *reinterpret_cast<void**>(BSTSingletonImplicit_BGSDefaultObjectManager_QInstance() + 0xb18);
                    nullMod.SetBoolean(BGSTypedKeywordValueArray_4_HasKeyword(pmod->Requirements(), player));
                    tmpObj.SetMember("nullMod", nullMod);

                    uint32_t rank = 0;
                    ExtraNode* node = entry->extra;
                    do
                    {
                        if (!node)
                            break;
                        rank = ExtraDataList_GetModRank(node->data);
                        node = node->next;
                    } while (!rank);

                    char ptemp[260];
                    memset(ptemp, 0, sizeof(ptemp));
                    if (rank > 1 && !nullMod.boolean)
                    {
                        Mod* named = pmod;
                        const char* rankName = context->menu->GetRankSuffix(rank);
                        BSsprintf_char_uint64(ptemp, sizeof(ptemp), "%s %s", named->NamePart()->GetFullName(), rankName);
                    }
                    else
                    {
                        strcpy_s(ptemp, sizeof(ptemp), pmod->NamePart()->GetFullName());
                    }

                    ModValue str;
                    UIUtils_CreateManagedString(context->menu->View(), &str, ptemp);
                    tmpObj.SetMember("text", str);
                    tmpObj.SetMember("hasLooseMod", ModValue(true));
                    tmpObj.SetMember("looseModRank", ModValue(rank));
                    tmpObj.SetMember("rank", ModValue(rank));

                    BSString modDescription;
                    pmod->Description()->Get(&modDescription, 0);
                    tmpObj.SetMember("description", ModValue(TextOrEmpty(modDescription)));
                    tmpObj.SetMember("hasRequired", ModValue(true));

                    uint8_t rankByte = static_cast<uint8_t>(rank);
                    if (context->menu->AddLooseModToModChoiceArray(pmod, rankByte))
                        context->list->PushBack(tmpObj);

                    void* selection = *context->selection;
                    if (selection && *context->index == static_cast<uint32_t>(-1))
                    {
                        SelectContext selectContext = { &pmod, &rankByte, context->index, context->field20, context->field28 };
                        bool found = false;
                        SelectResult result = { &found, &selectContext };
                        SelectVisitor visitor = { &result };
                        BGSObjectInstanceExtra_ForEachModIndexData_lambda_1107c60e(selection, (void*)&visitor);
                    }
                }
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_ExamineMenu_lambda_b7609155_operator_call

// @f4 0x140b25290  game/interface/menus/ExamineMenu.cpp:2732
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_ExamineMenu_lambda_a53904bf_operator_call {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

// src: PDB 1.10.155 0x140b25290 (the lambda's call operator, its parameters and captures)
// src: PDB 1.10.155 (class, struct, member, enumeration and layout of the stand-in types; untouched ranges are gaps named by their offset)

// src: PDB 1.10.155 (enumeration BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

class TESBoundObject;
class BGSInventoryItem;
class TESObjectREFR;

// src: PDB 1.10.155 (union BGSTypedFormValuePair::SharedVal: its members)
struct BGSTypedFormValuePair
{
    union SharedVal
    {
        unsigned int i;
        float f;
    };
};

// src: PDB 1.10.155 (struct BSTTuple: its members)
template <class TFirst, class TSecond>
struct BSTTuple
{
    TFirst First;
    TSecond Second;
};

namespace Scaleform
{
    class RefCountImpl
    {
    public:
        void AddRef();
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (class Value: the script value, its layout and the members the code uses)
        class Value
        {
        protected:
            enum ValueTypeControl
            {
                VTC_ManagedBit = 0x40,
                VTC_TypeMask = 0x8f
            };

            class ObjectInterface
            {
            public:
                void ObjectRelease(Value* apValue, void* apData);
                bool SetMember(void* apData, const char* apName, const Value& arValue, bool abDisplayObject);
                bool PushBack(void* apData, const Value& arValue);
            };

        public:
            enum ValueType
            {
                VT_Undefined = 0x00,
                VT_Boolean = 0x02,
                VT_UInt = 0x04,
                VT_String = 0x06,
                VT_DisplayObject = 0x0a
            };

            Value() : pObjectInterface(0), Type(VT_Undefined) {}
            Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }

            ~Value()
            {
                if (IsManagedValue()) ReleaseManagedValue();
                Type = VT_Undefined;
            }

            ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
            bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }

            void SetUInt(unsigned long v)
            {
                ChangeType(VT_UInt);
                mValue.UIValue = v;
            }

            void SetString(const char* p)
            {
                ChangeType(VT_String);
                mValue.pString = p;
            }

            bool SetMember(const char* name, const Value& val)
            {
                return pObjectInterface->SetMember(mValue.pData, name, val, IsDisplayObject());
            }

            bool PushBack(const Value& val)
            {
                return pObjectInterface->PushBack(mValue.pData, val);
            }

        protected:
            ObjectInterface* pObjectInterface;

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

            ValueType Type;
            ValueUnion mValue;
            unsigned __int64 DataAux;

            bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

            void ChangeType(ValueType type)
            {
                if (IsManagedValue()) ReleaseManagedValue();
                Type = type;
            }

            void ReleaseManagedValue()
            {
                pObjectInterface->ObjectRelease(this, mValue.pData);
                pObjectInterface = 0;
            }
        };

        // src: PDB 1.10.155 (class Movie: its reference-counted base, Release and CreateObject)
        class Movie : public RefCountImpl
        {
        public:
            void Release();
            // Scaleform::GFx::Movie::CreateObject (src: PDB 1.10.155): the shared map has no name at this address.
            void CreateObject(Value* apValue, const char* apName, const Value* apArgs, unsigned int auiArgCount);
        };
    }

    // src: PDB 1.10.155 (class template Ptr: its member, the constructors and the destructor)
    template <class T>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        Ptr(T* apObject)
        {
            if (apObject) apObject->AddRef();
            pObject = apObject;
        }
        Ptr(T& arObject)
        {
            arObject.AddRef();
            pObject = &arObject;
        }
        ~Ptr()
        {
            if (pObject) pObject->Release();
        }

        T* operator->() const { return pObject; }
        operator T*() const { return pObject; }

        T* pObject;
    };
}

// src: PDB 1.10.155 (base; the size, 0x68)
class TESBoundObject : public TESForm
{
public:
    uint8_t unknown020[0x48];
};

// src: PC_PDB_2019 0x1401599b0 (GetFullName); src: PDB 1.10.155 (class)
class TESFullName
{
public:
    static const char* GetFullName(const TESForm* apForm);
};




// src: PDB 1.10.155 (class BSTArray over the kit's allocator and base: the constructor, the destructor, the count, begin, end,
// operator[], AddUninitialized, Add, Clear and the member template ForEach)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArray() {}
    ~BSTArray() { Clear(true); }

    unsigned int QSize() const { return size; }

    BSTArrayConstIterator<T> begin() const { return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(this->QBuffer())); }
    BSTArrayConstIterator<T> end() const
    {
        return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(this->QBuffer()) + size);
    }

    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }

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
    BSContainer::ForEachResult ForEach(TFunctor& arFunctor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (BSTArrayConstIterator<T> iter = begin(), iterEnd = end(); iter != iterEnd; ++iter)
        {
            eResult = arFunctor(*iter);
            if (eResult != BSContainer::Continue) break;
        }
        return eResult;
    }
};

// src: PDB 1.10.155 (class BSScrapArray: the scrap array over the kit's scrap allocator and base)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    BSScrapArray() {}
};


// src: PC_PDB_2019 0x1401a5f80 (GetScratchItem); src: PDB 1.10.155 (members)
class BGSInventoryItem
{
public:
    static BGSInventoryItem& GetScratchItem();

    TESBoundObject* pObject;
    uint8_t unknown008[0x8];
};


namespace
{
    class MiscItemFinder;
}

// The lambda of TESObjectREFR::ForEachInventoryItem, written out as the closure the compiler generates (its captures and its call
// operator), because the checker binds only placeholders. It is at namespace scope here, as the header template's lambda is; its
// call operator is declared only: it runs only inside the declared-only ForEachContainerObject instance below.
struct MiscItemContainerVisit
{
    BGSInventoryItem& rScratchItem;
    const MiscItemFinder& arFunctor;

    BSContainer::ForEachResult operator()(ContainerObject* apContObj) const;
};

// src: PDB 1.10.155 (class)
class TESContainer
{
public:
    // TESContainer::ForEachContainerObject over the closure of ForEachInventoryItem's lambda (src: PDB 1.10.155): the one instance
    // this unit calls; the shared map has no name for it.
    BSContainer::ForEachResult ForEachContainerObject(const MiscItemContainerVisit& arFunc);
};

// src: PDB 1.10.155 (members, the member template ForEach)
class BGSInventoryList
{
public:
    template <class TFunctor>
    void ForEach(TFunctor& arFunctor) const
    {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> readLock(RWLock);
        DataA.ForEach(arFunctor);
    }

    uint8_t unknown000[0x58];
    BSTArray<BGSInventoryItem, BSTArrayHeapAllocator> DataA;  // 58
    float fCachedWeight;                                      // 70
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hOwner;  // 74
    mutable BSReadWriteLock RWLock;                           // 78
};

// src: PDB 1.10.155 (bases; the member at 0xf8, the size 0x110; HasContainer and the member template ForEachInventoryItem)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // TESObjectREFR::HasContainer (src: PDB 1.10.155): the shared map has no name at this address.
    TESContainer* HasContainer() const;

    template <class TFunctor>
    void ForEachInventoryItem(TFunctor& arFunctor, bool abSkipIfOriginalContainer) const
    {
        if (pInventoryList)
        {
            pInventoryList->ForEach(arFunctor);
        }
        else if (!abSkipIfOriginalContainer)
        {
            TESContainer* pContainer = HasContainer();
            if (pContainer)
            {
                BGSInventoryItem& rScratchItem = BGSInventoryItem::GetScratchItem();
                const MiscItemContainerVisit itemVisit = { rScratchItem, arFunctor };
                pContainer->ForEachContainerObject(itemVisit);
            }
        }
    }

    uint8_t unknown030[0xc8];
    BGSInventoryList* pInventoryList;  // f8
    uint8_t unknown100[0x10];
};

// src: PDB 1.10.155 (the nested struct ModChoiceData with its member at 0x10; the members at 0x40, 0xe0, 0x250, 0x2d0 and 0x2e8;
// GenerateBestRecipe; the size, 0x340)
class WorkbenchMenuBase
{
public:
    struct ModChoiceData
    {
        uint8_t unknown000[0x10];
        BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>* pRequiredItems;  // 10
        uint8_t unknown018[0x20];
    };

    bool GenerateBestRecipe(BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>* apRequiredItems,
                            const BGSInventoryList& arInventoryList,
                            BSScrapArray<BSTTuple<TESBoundObject*, unsigned int> >& arRequiredItems);

    uint8_t unknown000[0x40];
    Scaleform::Ptr<Scaleform::GFx::Movie> pUIMovie;  // 40
    uint8_t unknown048[0x98];
    NiPointer<TESObjectREFR> spSharedContainerRef;  // e0
    uint8_t unknown0e8[0x168];
    BGSInventoryList OptimizedAutoBuildInv;                                       // 250
    BSTArray<ModChoiceData, BSTArrayHeapAllocator> ModChoiceArray;                // 2d0
    unsigned int uiModChoiceIndex;                                                // 2e8
    uint8_t unknown2ec[0x54];
};

// src: PDB 1.10.155 (base; the size, 0x810)
class ExamineMenu : public WorkbenchMenuBase
{
};

namespace
{
    // src: PDB 1.10.155 (class, members, the constructor with its parameters, QAccountedFor and the call operator)
    class MiscItemFinder
    {
    public:
        MiscItemFinder(ExamineMenu& arExamineMenu, TESBoundObject* apIngredient, Scaleform::GFx::Value* apOutArray,
                        Scaleform::GFx::Movie* arUIMovie, unsigned int auiCount,
                       BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>* apRequiredItems,
                       const BGSInventoryList& arOptimizedList)
            : pSearchIngredient(apIngredient), pOutItemsA(apOutArray), pUIMovie(arUIMovie), uiCount(auiCount), uiAccountedFor(0)
        {
            arExamineMenu.GenerateBestRecipe(apRequiredItems, arOptimizedList, RequiredItems);
        }

        BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem);
        unsigned int QAccountedFor() { return uiAccountedFor; }

        BSScrapArray<BSTTuple<TESBoundObject*, unsigned int> > RequiredItems;  // 00
        TESBoundObject* pSearchIngredient;                                     // 20
        Scaleform::GFx::Value* pOutItemsA;                                     // 28
        Scaleform::Ptr<Scaleform::GFx::Movie> pUIMovie;                        // 30
        unsigned int uiCount;                                                  // 38
        unsigned int uiAccountedFor;                                           // 3c
    };
}

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the
// checker binds only placeholders.
// src: PDB 1.10.155 (the captured locals' names)
class lambda_a53904bf36f58ee2e3a05f6d6e838a85
{
public:
    ExamineMenu* __this;                        // 00
    Scaleform::GFx::Value& itemArray;           // 08
    unsigned int& uicount;                      // 10
    Scaleform::GFx::Value& categoryName;        // 18

    BSContainer::ForEachResult operator()(TESForm* apForm, unsigned int auiCount) const;
};

// src: PDB 1.10.155 0x140b25290 (the lambda's call operator)
BSContainer::ForEachResult lambda_a53904bf36f58ee2e3a05f6d6e838a85::operator()(TESForm* apForm, unsigned int auiCount) const
{
    if (apForm->IsBoundObject())
    {
        const char* pFullName = TESFullName::GetFullName(apForm);  // Q14: the form's full name for the length test, kept for the bytes (1073 B with it, 1079 B without; the PDB lists no such local)
        if (strlen(pFullName))
        {
            MiscItemFinder invfunc(*__this, static_cast<TESBoundObject*>(apForm), &itemArray, __this->pUIMovie, uicount,
                                   __this->ModChoiceArray[__this->uiModChoiceIndex].pRequiredItems, __this->OptimizedAutoBuildInv);
            __this->spSharedContainerRef->ForEachInventoryItem(invfunc, false);

            Scaleform::GFx::Value tmpObj;
            __this->pUIMovie->CreateObject(&tmpObj, 0, 0, 0);
            Scaleform::GFx::Value tmpVal;
            tmpVal.SetString(TESFullName::GetFullName(apForm));
            tmpObj.SetMember("text", tmpVal);
            tmpVal.SetUInt(auiCount);
            tmpObj.SetMember("requiredCount", tmpVal);
            tmpVal.SetUInt(invfunc.QAccountedFor());
            tmpObj.SetMember("accountedFor", tmpVal);
            tmpVal.SetUInt(apForm->iFormID);
            tmpObj.SetMember("componentFormID", tmpVal);
            tmpObj.SetMember("enabled", Scaleform::GFx::Value(true));
            categoryName.PushBack(tmpObj);
        }
    }
    ++uicount;
    return BSContainer::Continue;
}
}   // namespace ns_ExamineMenu_lambda_a53904bf_operator_call
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140b259a0  game/interface/menus/ExamineMenu.cpp:3217
namespace ns_ExamineMenu_lambda_10867f62_operator_call {
// src: PC_PDB_2019 0x140b259a0



template <class T>
struct BSAutoReadLockPolicy {
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};


class BaseExtraList {
public:
    BSExtraData* GetExtraData(unsigned char type) const;
    void* pHead;
    void* ppTail;
};

struct ExtraDataList {
    char pHead[0x08];
    BaseExtraList list;
    char unk18[0x08];
    BSReadWriteLock lock;
};

namespace InventoryInterface {
    class Handle {
    public:
        unsigned int id;
        Handle& operator=(const unsigned int& rhs);
    };
}

struct TargetObj {
    char pHead[0x3f0];
    InventoryInterface::Handle handle;
    unsigned int unk3f4;
};

struct ArgObj {
    char pHead[0x18];
    ExtraDataList* extraList;
};

struct ExamineFunctor {
    BSExtraData** ppData;
    TargetObj* pTarget;
    unsigned int* pNewHandle;
    unsigned int* pCounter;

    int operator()(const ArgObj& arg) const;
};

int ExamineFunctor::operator()(const ArgObj& arg) const {
    int result = 1;
    ExtraDataList* extraList = arg.extraList;
    if (extraList) {
        BSExtraData* data;
        {
            BSAutoLock<BSReadWriteLock, BSAutoReadLockPolicy> lock(extraList->lock);
            data = extraList->list.GetExtraData(0x35);
        }
        if (data && *ppData && !(*ppData)->Compare(data)) {
            pTarget->handle = *pNewHandle;
            pTarget->unk3f4 = *pCounter;
            result = 0;
        }
    }
    ++(*pCounter);
    return result;
}
}   // namespace ns_ExamineMenu_lambda_10867f62_operator_call

// @f4 0x140b25af0  game/interface/menus/ExamineMenu.cpp:3283
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_nsWorkbenchUtils_GiveSpareChangeToPlayer {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x140b25af0 (function name, parameters and locals)
// src: PDB 1.10.155 (class, struct, member, enumeration and layout of the stand-in types; untouched ranges are gaps named by their offset)

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PDB 1.10.155 (enumeration BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

class TESBoundObject;
class TESObjectMISC;
struct GiveSpareInnerVisit;

// src: PDB 1.10.155 (union BGSTypedFormValuePair::SharedVal: its members)
namespace BGSTypedFormValuePair
{
    union SharedVal
    {
        unsigned int i;
        float f;
    };
}

// src: PDB 1.10.155 (struct BSTTuple: its members)
template <class TFirst, class TSecond>
struct BSTTuple
{
    BSTTuple() {}
    BSTTuple(const TFirst& arFirst, const TSecond& arSecond) : First(arFirst), Second(arSecond) {}
    BSTTuple(const BSTTuple& arOther) : First(arOther.First), Second(arOther.Second) {}

    TFirst First;
    TSecond Second;
};


// src: PDB 1.10.155 (Acquire and Release with their parameter): the count is the object's reference-counted base
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr) const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(apPtr))->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(apPtr))->DecRef() == 0)
            delete apPtr;
    }
};


// src: PC_PDB_2019 0x140ba7c70 (the assignment of a pointer); src: PDB 1.10.155 (member, the constructors, the destructor)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arspOther) : pPtr(arspOther.pPtr) { RefCountPolicy<T>::Acquire(arspOther.pPtr); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    const BSTSmartPointer& operator=(T* apPtr)
    {
        T* pOldPtr = pPtr;
        if (apPtr != pOldPtr)
        {
            RefCountPolicy<T>::Acquire(apPtr);
            pPtr = apPtr;
            RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }

    T* pPtr;
};

// src: PDB 1.10.155 (base; the size, 0x68)
class TESBoundObject : public TESForm
{
public:
    uint8_t unknown020[0x48];
};


// src: PDB 1.10.155 (class template, member, the destructor, the comparison, the dereference and the increment)
template <class T>
class BSTArrayIterator
{
    template <class TElement, class TArrayAllocator>
    friend class BSTArray;

public:
    ~BSTArrayIterator() {}

    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

protected:
    BSTArrayIterator(T* apItem) : pCurrent(apItem) {}

    T* pCurrent;
};

// src: PDB 1.10.155 (class BSTArray over the kit's allocator and base: the constructor, the destructor, the count, begin, end,
// operator[], AddUninitialized, Add, Clear, the member template CopyTo and the member template ForEach)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArray() {}
    ~BSTArray() { Clear(true); }

    unsigned int QSize() const { return size; }

    BSTArrayConstIterator<T> begin() const { return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(this->QBuffer())); }
    BSTArrayConstIterator<T> end() const
    {
        return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(this->QBuffer()) + size);
    }

    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer())); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer()) + size); }

    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }

    template <class TItem, class TAllocator2>
    bool CopyTo(BSTArray<TItem, TAllocator2>& arDestArray) const;

    unsigned int AddUninitialized()
    {
        return BSTArrayBase::AddUninitialized(BSTArrayAllocatorFunctor<TAllocator>(this), this->QAllocSize(), sizeof(T));
    }

    unsigned int Add(const T& arItem)
    {
        const unsigned int uiIndex = AddUninitialized();
        new (&(*this)[uiIndex]) T(arItem);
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
    BSContainer::ForEachResult ForEach(const TFunctor& arFunctor) const;

    BSContainer::ForEachResult BSTArray_ForEach_lambda_b1e4a6d1(const GiveSpareInnerVisit& arFunctor)
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (BSTArrayIterator<T> iter = begin(), iterEnd = end(); iter != iterEnd; ++iter)
        {
            eResult = arFunctor.ExamineMenu_lambda_b1e4a6d1_operator_call(*iter);
            if (eResult != BSContainer::Continue) break;
        }
        return eResult;
    }
};

// src: PDB 1.10.155 (class BSScrapArray: the scrap array over the kit's scrap allocator and base)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    BSScrapArray() {}
};

// src: PC_PDB_2019 0x1401fb000 (AdjustComponentCount)
namespace Workshop
{
    unsigned int AdjustComponentCount(bool abRepairing, unsigned int auiCount);
}

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the
// checker binds only placeholders. It is the first lambda of GiveSpareChangeToPlayer, at namespace scope; its call operator is
// reached through the declared-only ExamineMenu_lambda_3e5ceb78_operator_call below: it runs only inside BGSTypedFormValuePair::ForEachPair's instance over it.
struct GiveSpareSourceVisit
{
    GiveSpareSourceVisit(BSScrapArray<BSTTuple<TESBoundObject*, unsigned int> >& arComponentSourcesA)
        : componentSourcesA(arComponentSourcesA)
    {
    }

    BSScrapArray<BSTTuple<TESBoundObject*, unsigned int> >& componentSourcesA;

    BSContainer::ForEachResult ExamineMenu_lambda_3e5ceb78_operator_call(TESForm* apForm, unsigned int auiCount) const;
};

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the
// checker binds only placeholders. It is the inner lambda of the second lambda of GiveSpareChangeToPlayer, at namespace scope; its
// call operator is reached through the declared-only ExamineMenu_lambda_b1e4a6d1_operator_call below.
struct GiveSpareInnerVisit
{
    GiveSpareInnerVisit(TESForm*& arApForm, unsigned int& arAuiCount, unsigned int& arRequired,
                        BSTArray<BSTTuple<TESForm*, unsigned int>, BSTArrayHeapAllocator>& arSpareChangeCounts)
        : apForm(arApForm), auiCount(arAuiCount), required(arRequired), spareChangeCounts(arSpareChangeCounts)
    {
    }

    TESForm*& apForm;
    unsigned int& auiCount;
    unsigned int& required;
    BSTArray<BSTTuple<TESForm*, unsigned int>, BSTArrayHeapAllocator>& spareChangeCounts;

    BSContainer::ForEachResult ExamineMenu_lambda_b1e4a6d1_operator_call(BSTTuple<TESBoundObject*, unsigned int> arItem) const;
};

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the
// checker binds only placeholders. It is the second lambda of GiveSpareChangeToPlayer, at namespace scope; the game inlines its
// call operator into this function, so its body is written here.
struct GiveSpareRequiredVisit
{
    GiveSpareRequiredVisit(bool& arRepairing, BSScrapArray<BSTTuple<TESBoundObject*, unsigned int> >& arComponentSourcesA,
                           BSTArray<BSTTuple<TESForm*, unsigned int>, BSTArrayHeapAllocator>& arSpareChangeCounts)
        : aRepairing(arRepairing), componentSourcesA(arComponentSourcesA), spareChangeCounts(arSpareChangeCounts)
    {
    }

    bool& aRepairing;
    BSScrapArray<BSTTuple<TESBoundObject*, unsigned int> >& componentSourcesA;
    BSTArray<BSTTuple<TESForm*, unsigned int>, BSTArrayHeapAllocator>& spareChangeCounts;

    BSContainer::ForEachResult operator()(TESForm* apForm, unsigned int auiCount) const
    {
        auiCount = Workshop::AdjustComponentCount(aRepairing, auiCount);
        unsigned int required = 0;
        componentSourcesA.BSTArray_ForEach_lambda_b1e4a6d1(GiveSpareInnerVisit(apForm, auiCount, required, spareChangeCounts));
        return BSContainer::Continue;
    }
};

namespace BGSTypedFormValuePair
{
    // src: PDB 1.10.155 (the function template ForEachPair)
    template <class TFunctor>
    __forceinline void ForEachPair(const TFunctor& arFunc, const BSTArray<BSTTuple<TESForm*, SharedVal>, BSTArrayHeapAllocator>* apPairs)
    {
        if (apPairs)
        {
            for (BSTArrayConstIterator<BSTTuple<TESForm*, SharedVal> > iter = apPairs->begin(), iterEnd = apPairs->end();
                 iter != iterEnd; ++iter)
            {
                if (arFunc((*iter).First, (*iter).Second.i) == BSContainer::Stop) break;
            }
        }
    }

    // src: PDB 1.10.155 0x140b2d930 (ForEachPair over the first lambda): the one instance this unit inlines over that closure, the
    // shared map having no name for the lambda-typed instance.
    inline void BGSTypedFormValuePair_ForEachPair_lambda_3e5ceb78(const GiveSpareSourceVisit& arFunc,
                              const BSTArray<BSTTuple<TESForm*, SharedVal>, BSTArrayHeapAllocator>* apPairs)
    {
        if (apPairs)
        {
            for (BSTArrayConstIterator<BSTTuple<TESForm*, SharedVal> > iter = apPairs->begin(), iterEnd = apPairs->end();
                 iter != iterEnd; ++iter)
            {
                if (arFunc.ExamineMenu_lambda_3e5ceb78_operator_call((*iter).First, (*iter).Second.i) == BSContainer::Stop) break;
            }
        }
    }
}

// src: PDB 1.10.155 (base; the member at 0x98; the size, 0xa8)
class BGSComponent : public TESBoundObject
{
public:
    TESObjectMISC* GetScrapItem() const { return pScrapItem; }

    uint8_t unknown068[0x30];
    TESObjectMISC* pScrapItem;  // 98
};

// src: PDB 1.10.155 (base; the member at 0x158; the size, 0x168)
class TESObjectMISC : public TESBoundObject
{
public:
    uint8_t unknown068[0xf0];
    BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>* pComponentDataA;  // 158
};


// src: PDB 1.10.155 (base; the size, 0x110; AddInventoryItem)
class TESObjectREFR : public TESForm
{
public:
    void AddInventoryItem(TESBoundObject* apObject,
                          BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> aspExtraData, unsigned int auiCount,
                          TESObjectREFR* apOtherContainer, const INSTANCE_FILTER* apFilter, const TESObjectREFR* apSourceContainer);

    uint8_t unknown020[0xf0];
};

struct GiveSpareCountVisit
{
    GiveSpareCountVisit(BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>*& arReq, unsigned int& arCount,
                        BSTArray<BSTTuple<TESForm*, unsigned int>, BSTArrayHeapAllocator>& arSpare)
        : apRequiredItems(arReq), uiCount(arCount), spareChangeCounts(arSpare)
    {
    }

    BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>*& apRequiredItems;
    unsigned int uiCount;
    BSTArray<BSTTuple<TESForm*, unsigned int>, BSTArrayHeapAllocator>& spareChangeCounts;

    __forceinline BSContainer::ForEachResult operator()(TESForm* apForm, unsigned int auiCount) const
    {
        bool bRequired = false;
        if (apRequiredItems)
        {
            for (BSTArrayIterator<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal> > reqIter = apRequiredItems->begin(),
                 reqEnd = apRequiredItems->end(); reqIter != reqEnd; ++reqIter)
            {
                bRequired = (*reqIter).First == apForm;
                if (bRequired) break;
            }
        }
        if (!bRequired) spareChangeCounts.Add(BSTTuple<TESForm*, unsigned int>(apForm, uiCount * auiCount));
        return BSContainer::Continue;
    }
};

// src: PDB 1.10.155 0x140b25af0 (the function, its parameters and locals)
namespace nsWorkbenchUtils
{
    void GiveSpareChangeToPlayer(BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>* apRequiredItems,
                                 BSScrapArray<BSTTuple<TESBoundObject*, unsigned int> >& aUseItems, TESObjectREFR& arRefToReceiveComponents,
                                 bool aRepairing)
    {
        BSScrapArray<BSTTuple<TESBoundObject*, unsigned int> > componentSourcesA;
        aUseItems.CopyTo(componentSourcesA);

        BGSTypedFormValuePair::BGSTypedFormValuePair_ForEachPair_lambda_3e5ceb78(GiveSpareSourceVisit(componentSourcesA), apRequiredItems);

        BSScrapArray<BSTTuple<TESBoundObject*, unsigned int> > spareChange;
        BSTArray<BSTTuple<TESForm*, unsigned int>, BSTArrayHeapAllocator> spareChangeCounts;
        BGSTypedFormValuePair::ForEachPair(GiveSpareRequiredVisit(aRepairing, componentSourcesA, spareChangeCounts),
                                           apRequiredItems);

        for (BSTArrayIterator<BSTTuple<TESBoundObject*, unsigned int> > iter = componentSourcesA.begin(),
                                                                              iterEnd = componentSourcesA.end();
             iter != iterEnd; ++iter)
        {
            TESForm* pOuterForm = (*iter).First;
            unsigned int uiCount = (*iter).Second;
            GiveSpareCountVisit kVisit(apRequiredItems, uiCount, spareChangeCounts);
            if (pOuterForm->cFormType == 0x23)
            {
                TESObjectMISC* pMisc = static_cast<TESObjectMISC*>(pOuterForm);
                BGSTypedFormValuePair::ForEachPair(kVisit, pMisc->pComponentDataA);
            }
        }

        TESObjectREFR* pDestRef = &arRefToReceiveComponents;
        for (BSTArrayIterator<BSTTuple<TESForm*, unsigned int> > iter = spareChangeCounts.begin(),
                                                                       iterEnd = spareChangeCounts.end();
             iter != iterEnd; ++iter)
        {
            TESForm* pSpareForm = (*iter).First;
            TESBoundObject* pItem = (pSpareForm && pSpareForm->cFormType == 0x8) ? static_cast<BGSComponent*>(pSpareForm)->GetScrapItem() : 0;
            if (!pItem)
            {
                if (pSpareForm)
                    pItem = static_cast<TESBoundObject*>(pSpareForm);
            }
            if (pItem)
                pDestRef->AddInventoryItem(pItem,
                                                          BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount>(),
                                                          (*iter).Second, 0, 0, 0);
        }
    }
}
}   // namespace ns_nsWorkbenchUtils_GiveSpareChangeToPlayer
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140b25f50  game/interface/menus/ExamineMenu.cpp:3288
namespace ns_ExamineMenu_lambda_3e5ceb78_operator_call {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

struct ComponentSourceEntry
{
    TESForm* pObject;
    uint32_t uiCount;

    ComponentSourceEntry(const ComponentSourceEntry& arOther)
        : pObject(arOther.pObject), uiCount(arOther.uiCount)
    {
    }
};

class ComponentSourceIterator
{
    friend class ComponentSourceArray;

public:
    ComponentSourceIterator(const ComponentSourceIterator& arOther) : pCurrent(arOther.pCurrent) {}
    ~ComponentSourceIterator() {}

    bool operator!=(const ComponentSourceIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    ComponentSourceEntry& operator*() const { return *pCurrent; }
    ComponentSourceIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

protected:
    ComponentSourceIterator(ComponentSourceEntry* apItem) : pCurrent(apItem) {}

    ComponentSourceEntry* pCurrent;
};

class ComponentSourceArray : protected BSScrapArrayAllocator, public BSTArrayBase
{
public:
    ComponentSourceIterator begin()
    {
        return ComponentSourceIterator(size == 0 ? 0 : static_cast<ComponentSourceEntry*>(this->QBuffer()));
    }

    ComponentSourceIterator end()
    {
        return ComponentSourceIterator(size == 0 ? 0 : static_cast<ComponentSourceEntry*>(this->QBuffer()) + size);
    }

    void Remove(uint32_t auiIndex, uint32_t auiCount)
    {
        if (auiCount == size)
        {
            if (this->QBuffer())
                size = 0;
        }
        else
        {
            MoveItems(this->QBuffer(), auiIndex, auiIndex + auiCount, size - auiIndex - auiCount, sizeof(ComponentSourceEntry));
            size -= auiCount;
        }
    }

    ComponentSourceIterator RemoveAt(ComponentSourceIterator aIter)
    {
        uint32_t uiIndex = static_cast<uint32_t>(aIter.pCurrent - static_cast<ComponentSourceEntry*>(this->QBuffer()));
        Remove(uiIndex, 1);
        return ComponentSourceIterator(size == 0 ? 0 : static_cast<ComponentSourceEntry*>(this->QBuffer()) + uiIndex);
    }
};

struct lambda_3e5ceb78fa7dc9d54de231a5f332dd27
{
    ComponentSourceArray& componentSourcesA;

    // src: PC_PDB_2019 0x140b25f50
    BSContainer::ForEachResult operator()(TESForm* apForm, uint32_t auiCount) const;
};

// src: PC_PDB_2019 0x140b25f50
BSContainer::ForEachResult lambda_3e5ceb78fa7dc9d54de231a5f332dd27::operator()(TESForm* apForm, uint32_t auiCount) const
{
    // Q14: inlined BSTArray::ConditionalRemove loop (eContinue guard preserves the
    // conditional temporary flag) and value-copied entry decrement for exact codegen.
    BSContainer::ForEachResult eContinue = BSContainer::Continue;
    ComponentSourceArray& rSources = componentSourcesA;
    for (ComponentSourceIterator iter = rSources.begin();
         iter != rSources.end() && eContinue == BSContainer::Continue; )
    {
        ComponentSourceEntry entry = *iter;
        bool bRemove = false;
        if (entry.pObject == apForm)
        {
            entry.uiCount -= auiCount;
            bRemove = entry.uiCount == 0;
        }
        if (bRemove)
            iter = rSources.RemoveAt(iter);
        else
            ++iter;
    }
    return BSContainer::Continue;
}
}   // namespace ns_ExamineMenu_lambda_3e5ceb78_operator_call

// @f4 0x140b266d0  game/interface/menus/ExamineMenu.cpp:3472
namespace ns_ExamineMenu_lambda_9c81b566_operator_call {
namespace Scaleform {
namespace GFx {

class Value {
public:
    enum ValueTypeControl {
        VTC_ConvertBit = 0x80,
        VTC_ManagedBit = 0x40,
        VTC_TypeMask = VTC_ConvertBit | 0x0F
    };

    enum ValueType {
        VT_Undefined = 0x00,
        VT_Null = 0x01,
        VT_Boolean = 0x02,
        VT_Int = 0x03,
        VT_UInt = 0x04,
        VT_Number = 0x05,
        VT_String = 0x06,
        VT_StringW = 0x07,
        VT_Object = 0x08,
        VT_Array = 0x09,
        VT_DisplayObject = 0x0A
    };

    class ObjectInterface {
    public:
        void ObjectRelease(Value* value, void* data);
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool PushBack(void* data, const Value& value);
    };

    union ValueUnion {
        int IValue;
        unsigned int UIValue;
        double NValue;
        bool BValue;
        const char* pString;
        const char* const* pStringManaged;
        void* pData;
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(unsigned int value) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = value; }
    Value(bool value) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = value; }
    ~Value()
    {
        if (IsManagedValue())
            ReleaseManagedValue();
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return ((static_cast<unsigned int>(Type) >> 6) & 0x01) != 0; }

    void SetUndefined() { ChangeType(VT_Undefined); }
    void SetUInt(unsigned int value)
    {
        ChangeType(VT_UInt);
        mValue.UIValue = value;
    }
    const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }
    bool operator==(const Value& other) const;
    void SetString(const char* text)
    {
        ChangeType(VT_String);
        mValue.pString = text;
    }

    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool PushBack(const Value& value) { return pObjectInterface->PushBack(mValue.pData, value); }

private:
    void ChangeType(ValueType type)
    {
        if (IsManagedValue())
            ReleaseManagedValue();
        Type = type;
    }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

class Movie;

}  // namespace GFx
}  // namespace Scaleform

// Scaleform::GFx::Movie::CreateObject
void Scaleform_GFx_Movie_CreateObject(Scaleform::GFx::Movie* movie, Scaleform::GFx::Value* value, const char* className,
    const Scaleform::GFx::Value* args, unsigned int argCount);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
};

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

class TESBoundObject;
class BGSInventoryItem;

class TESFullName {
public:
    static const char* GetFullName(const TESForm* form);
};

namespace BGSTypedFormValuePair {
union SharedVal {
    unsigned int i;
    float f;
};

unsigned int FindIndexForForm(const TESForm* form, BSTArray<BSTTuple<TESForm*, SharedVal>, BSTArrayHeapAllocator>* pairs);
}

typedef BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator> RequiredItemArray;

class BGSConstructibleObject {
public:
    static bool RequiredItemArrayHasItem(RequiredItemArray* requiredItems, unsigned int index,
        const BSScrapArray<BSTTuple<TESBoundObject*, unsigned int>>* items, unsigned int* unaccountedFor);
};

class FavoritesManager {
public:
    bool IsComponentFavorite(const TESBoundObject* component) const;
};

extern FavoritesManager* BSTSingletonSDMBase_pinstanceS_FavoritesManager;


class BSAutoReadLock {
public:
    BSAutoReadLock(BSReadWriteLock& target) : lock(&target) { lock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (lock)
            lock->UnlockRead();
    }

    BSReadWriteLock* lock;
};

class BGSInventoryItem {
public:
    static BGSInventoryItem& GetScratchItem();
};

// Adds up how many of one form the inventory holds.
struct CountFormFunctor {
    TESForm** form;
    unsigned int* total;
};

struct ContainerItemFunctor {
    BGSInventoryItem* scratchItem;
    CountFormFunctor* functor;
};

class BGSInventoryList {
public:
    uint64_t unk00;
    uint64_t pSinksA_pBuffer;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    BSTArray<BGSInventoryItem, BSTArrayHeapAllocator> dataA;
    uint64_t unk70;
    mutable BSReadWriteLock rwLock;
};

class TESObjectREFR {
public:
    uint64_t unk00;
    uint64_t SourceFiles_pArray;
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
    uint64_t pSinksA_pBuffer;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t pParentCell;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t data_pObjectReference;
    uint64_t unkE8;
    uint64_t pLoadedData;
    BGSInventoryList* pInventoryList;
};

TESContainer* TESObjectREFR_HasContainer(TESObjectREFR* ref);   // TESObjectREFR::HasContainer
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_5fbeff62(BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>* items, CountFormFunctor& functor);
void TESContainer_ForEachContainerObject_lambda_fad52c7d(TESContainer* container, ContainerItemFunctor& functor);

struct ModChoiceData {
    void* pMod;
    const void* pRecipe;
    RequiredItemArray* pRequiredItems;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
};

class ExamineMenu {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t MenuObj_pObjectInterface;
    uint64_t unk28;
    uint64_t MenuObj_mValue;
    uint64_t MenuObj_DataAux;
    Scaleform::GFx::Movie* pMovie;
    uint64_t CustomRendererName_pData;
    uint64_t MenuName_pData;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t ShaderFXObjectsA_pBuffer;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t pFilterHolder__Myptr;
    uint64_t pButtonHintBar_mc__Myptr;
    uint64_t CachedColorFXInfosA_pBuffer;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t CachedBackgroundFXInfosA_pBuffer;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t MenuHUDMode_AlignedBuffer;
    uint64_t unkD8;
    TESObjectREFR* pContainerRef;
    uint64_t spWorkbenchContainerRef_m_pObject;
    uint64_t SharedContainersA_pBuffer;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t _3DModelManager_LoadedModelsA_pBuffer;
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
    uint64_t _3DModelManager_spLoadTask_m_pObject;
    uint64_t _3DModelManager_pTempRef;
    uint64_t _3DModelManager_spOriginalExtra_pPtr;
    uint64_t _3DModelManager_str3DRendererName_pData;
    uint64_t _3DModelManager_QueuedDisplayItem_pObject;
    uint64_t _3DModelManager_QueuedDisplayItem_spStackData_pPtr;
    uint64_t unk1E8;
    uint64_t _3DModelManager_pItemBase;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t _3DModelManager_DisableRendererUsers_pTerminator;
    uint64_t unk220;
    uint64_t _3DModelManager_DisableRendererUsers_pTable;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t OptimizedAutoBuildInv_pSinksA_pBuffer;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t OptimizedAutoBuildInv_pPendingRegistersA_pBuffer;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t OptimizedAutoBuildInv_pPendingUnregistersA_pBuffer;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t OptimizedAutoBuildInv_DataA_pBuffer;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    BSTArray<ModChoiceData, BSTArrayHeapAllocator> ModChoiceArray;
    uint32_t uiCurrentModChoice;
};

// A value that clears itself when it goes out of scope.
class ScopedValue : public Scaleform::GFx::Value {
public:
    ~ScopedValue() { SetUndefined(); }
};

// The closure ExamineMenu passes when it lists a recipe's required components.
class RequiredComponentFunctor {
public:
    int ExamineMenu_lambda_9c81b566_operator_call(TESForm* apForm, unsigned int auiCount);

    ExamineMenu* menu;
    const BSScrapArray<BSTTuple<TESBoundObject*, unsigned int>>* items;
    unsigned int* satisfiedCount;
    Scaleform::GFx::Value* components;
    bool* hasComponents;
};

int RequiredComponentFunctor::ExamineMenu_lambda_9c81b566_operator_call(TESForm* apForm, unsigned int auiCount)
{
    Scaleform::GFx::Value itemInfo;
    Scaleform_GFx_Movie_CreateObject(menu->pMovie, &itemInfo, 0, 0, 0);

    ScopedValue name;
    ScopedValue requiredCount;
    ScopedValue accountedFor;
    name.SetString(TESFullName::GetFullName(apForm));
    requiredCount.SetUInt(auiCount);

    if (strlen(name.GetString()) != 0) {
        itemInfo.SetMember("text", name);
        itemInfo.SetMember("requiredCount", requiredCount);
        itemInfo.SetMember("taggedForSearch", BSTSingletonSDMBase_pinstanceS_FavoritesManager->IsComponentFavorite(reinterpret_cast<TESBoundObject*>(apForm)));

        unsigned int index = BGSTypedFormValuePair::FindIndexForForm(apForm, menu->ModChoiceArray[menu->uiCurrentModChoice].pRequiredItems);
        unsigned int uiunaccountedFor = 0;
        BGSConstructibleObject::RequiredItemArrayHasItem(menu->ModChoiceArray[menu->uiCurrentModChoice].pRequiredItems, index, items, &uiunaccountedFor);

        unsigned int uitotal = 0;
        CountFormFunctor functor = { &apForm, &uitotal };
        TESObjectREFR* ref = menu->pContainerRef;
        BGSInventoryList* inventory = ref->pInventoryList;
        if (inventory) {
            BSAutoReadLock lock(inventory->rwLock);
            BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_5fbeff62(&inventory->dataA, functor);
        } else {
            TESContainer* container = TESObjectREFR_HasContainer(ref);
            if (container) {
                ContainerItemFunctor itemFunctor = { &BGSInventoryItem::GetScratchItem(), &functor };
                TESContainer_ForEachContainerObject_lambda_fad52c7d(container, itemFunctor);
            }
        }

        accountedFor.SetUInt(uitotal);
        itemInfo.SetMember("accountedFor", accountedFor);
        if (requiredCount == accountedFor)
            ++*satisfiedCount;
        components->PushBack(itemInfo);
    }
    *hasComponents = true;
    return BSContainer::Continue;
}
}   // namespace ns_ExamineMenu_lambda_9c81b566_operator_call

// @f4 0x140b26e90  game/interface/menus/ExamineMenu.cpp:4060
namespace ns_ExamineMenu_lambda_543015b2_operator_call {
namespace Scaleform {
namespace GFx {
class Movie;
class Value;

class ObjectInterface {
public:
  virtual ~ObjectInterface();

  Movie *pMovieRoot;
};

bool Scaleform_GFx_Value_ObjectInterface_GetMember(ObjectInterface *self, void *data, const char *name,
                   Value *value, bool isDisplayObject);
void Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(ObjectInterface *self, Value *value, void *data);
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(ObjectInterface *self, Value *value, void *data);
bool Scaleform_GFx_Value_ObjectInterface_PushBack(ObjectInterface *self, void *data, const Value &value);
bool Scaleform_GFx_Value_ObjectInterface_SetMember(ObjectInterface *self, void *data, const char *name,
                   const Value &value, bool isDisplayObject);
void Scaleform_GFx_Movie_CreateObject(Movie *movie, Value *value, const char *className,
                   const Value *args, uint32_t argCount);

class Value {
public:
  enum ValueType {
    VT_Undefined = 0,
    VT_Boolean = 2,
    VT_Int = 3,
    VT_UInt = 4,
    VT_String = 6,
    VT_DisplayObject = 10,
    VTC_ManagedBit = 0x40,
    VTC_ConvertBit = 0x80,
    VTC_TypeMask = VTC_ConvertBit | 0x0f
  };

  union ValueUnion {
    double NValue;
    bool BValue;
    int32_t IValue;
    uint32_t UValue;
    const char *pString;
    void *pData;
  };

  Value() : pObjectInterface(0), Type(VT_Undefined) {}
  Value(bool value) : pObjectInterface(0), Type(VT_Boolean) {
    mValue.BValue = value;
  }
  Value(int32_t value) : pObjectInterface(0), Type(VT_Int) {
    mValue.IValue = value;
  }
  Value(const char *value) : pObjectInterface(0), Type(VT_String) {
    mValue.pString = value;
  }
  ~Value() {
    if (IsManagedValue())
      ReleaseManagedValue();
    Type = VT_Undefined;
  }

  Value &operator=(const Value &rhs) {
    if (this != &rhs) {
      if (IsManagedValue())
        ReleaseManagedValue();
      Type = rhs.Type;
      mValue = rhs.mValue;
      DataAux = rhs.DataAux;
      if (rhs.IsManagedValue())
        AcquireManagedValue(rhs);
    }
    return *this;
  }

  bool IsManagedValue() const {
    return ((static_cast<uint32_t>(Type) >> 6) & 1) != 0;
  }
  bool IsDisplayObject() const {
    return (Type & VTC_TypeMask) == VT_DisplayObject;
  }
  int32_t GetInt() const { return mValue.IValue; }
  void AcquireManagedValue(const Value &rhs) {
    pObjectInterface = rhs.pObjectInterface;
    Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(pObjectInterface, this, mValue.pData);
  }
  void ReleaseManagedValue() {
    Scaleform_GFx_Value_ObjectInterface_ObjectRelease(pObjectInterface, this, mValue.pData);
    pObjectInterface = 0;
  }
  bool GetMember(const char *name, Value *value) const {
    return Scaleform_GFx_Value_ObjectInterface_GetMember(pObjectInterface, mValue.pData, name, value,
                         IsDisplayObject());
  }
  bool SetMember(const char *name, const Value &value) {
    return Scaleform_GFx_Value_ObjectInterface_SetMember(pObjectInterface, mValue.pData, name, value,
                         IsDisplayObject());
  }
  bool PushBack(const Value &value) {
    return Scaleform_GFx_Value_ObjectInterface_PushBack(pObjectInterface, mValue.pData, value);
  }

  ObjectInterface *pObjectInterface;
  ValueType Type;
  ValueUnion mValue;
  uint64_t DataAux;
};
} // namespace GFx
} // namespace Scaleform
using Scaleform::GFx::Value;

class BGSInventoryInterface;

class BGSInventoryItem {
public:
  TESForm *object;
};


struct BGSTypedKeywordValueArray {
  void *array;
  uint32_t size;
};

class BGSAttachParentArray : public BaseFormComponent {
public:
  BGSTypedKeywordValueArray parents;
};

extern BGSInventoryItem const *BGSInventoryInterface_RequestInventoryItem(BGSInventoryInterface const *self,
                                             unsigned int const &arHandleID);
extern char const *BGSInventoryItem_GetDisplayFullName_uint(BGSInventoryItem const *self,
                                 unsigned int auiStackID);
extern BaseFormComponent *TESForm_GetFormComponent_2(TESForm *self,
                                        unsigned int auiComponentType);
extern BGSInventoryInterface *BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;

struct StackIDArray {
  uint32_t capacity;
  uint32_t pad;
  union {
    uint16_t *heap;
    uint16_t local[4];
  };
  uint32_t size;

  uint16_t *data() { return (capacity & 0x80000000) ? local : heap; }
  uint16_t &operator[](uint32_t i) { return data()[i]; }
};

struct InventoryEntry {
  uint32_t handleID;
  StackIDArray stackIDs;
};

class ExamineMenu {
public:
  virtual void Unk_00();
  virtual void Call();
  virtual void MapCodeObjectFunctions();
  virtual void ProcessMessage();
  virtual void AdvanceMovie();
  virtual void PreDisplay();
  virtual void PostDisplay();
  virtual void PassesRenderConditionText();
  virtual void SetIsTopButtonBar();
  virtual void OnMenuStackChanged();
  virtual void OnMenuDisplayStateChanged();
  virtual void OnAddedToMenuStack();
  virtual void OnRemovedFromMenuStack();
  virtual void CanAdvanceMovie();
  virtual void CanHandleWhenDisabled();
  virtual void OnButtonEventRelease();
  virtual void CacheShaderFXQuadsForRenderer_Impl();
  virtual void TransferCachedShaderFXQuadsForRenderer();
  virtual void SetViewportRect();
  virtual void AppendShaderFXInfos();
  virtual void OnHideMenu();
  virtual void UpdateMenu();
  virtual void BuildCanceled();
  virtual void BuildConfirmed();
  virtual void GetWorkbenchHasInventory();
  virtual void QCurrentModChoiceData();
  virtual void ShowBuildFailureMessage();
  virtual void TryCreate();
  virtual void GetInventoryEntryEquipState();
  virtual void ShowCurrent3D();
  virtual void GetCurrentObj();
  virtual void FindWeaponMods();
  virtual void BuildPossibleModList();
  virtual void SwitchMod();
  virtual void NextItemPart();
  virtual void PreviousItemPart();
  virtual void AttachModToPreview();
  virtual void GetInitialObjectInstanceExtra();
  virtual void GetObjectInstanceExtra();
  virtual void GetItemExtraDataList();
  virtual void HighlightWeaponPart();
  virtual void ResetHighlight();
  virtual void CreateModdedInventoryItem();
  virtual void RevertToInventoryItem();
  virtual void GetCurrentName();
  virtual void RenameCurrent();
  virtual void UpdateItemCard();
  virtual void UpdateItemList();
  virtual void GetBuildConfirmButtonLabel();
  virtual void GetBuildConfirmQuestion();
  virtual void GetCanRepairSelectedItem();
  virtual void GetCurrent3D();
  virtual void GetCurrent3DLoaded();
  virtual void GetIsValidInventoryItem();
  virtual void GetMenuName();
  virtual void OnSwitchBaseItem();
  virtual void FillItemData(const uint32_t &index, const InventoryEntry &entry,
                            Value &out);
  uint8_t unk08[0x18];
  Value itemNameObj;
  Scaleform::GFx::Movie *movie;
  uint8_t unk48[0x3a8];
  uint32_t curHandleID;
  uint32_t curStackID;
  uint8_t unk3f8[0x90];
  Value selectedObj;
  uint8_t unk4a8[0x145];
  bool flagX;
};

struct SlotVisitor {
  bool *shown;
  BGSInventoryItem **item;
  const InventoryEntry *entry;
  void *ref;
};
extern void BGSTypedKeywordValueArray_2_ForEachKeyword_lambda_62d768cb(BGSTypedKeywordValueArray *array, SlotVisitor *visitor);

struct EntryLambda {
  ExamineMenu *menu;
  int32_t &selectedIndex;
  int32_t &counter;
  Value &entryObj;
  uint32_t &listIndex;
  void *ref;
  Value &list;
  int operator()(const InventoryEntry &arEntry) const;
};

// src: PC_PDB_2019 0x140b26e90
int EntryLambda::operator()(const InventoryEntry &arEntry) const {
  const BGSInventoryItem *apItem = BGSInventoryInterface_RequestInventoryItem(BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface, arEntry.handleID);
  if (apItem) {
    InventoryEntry &e = const_cast<InventoryEntry &>(arEntry);
    if (arEntry.handleID == menu->curHandleID) {
      int32_t idx = -1;
      for (uint32_t i = 0; i < e.stackIDs.size && idx == -1; ++i) {
        if (e.stackIDs[i] == menu->curStackID)
          idx = i;
      }
      if (idx != -1) {
        selectedIndex = counter;
        menu->selectedObj.SetMember("selectedIndex", Value(selectedIndex));
        Value name(BGSInventoryItem_GetDisplayFullName_uint(apItem, e.stackIDs[0]));
        menu->itemNameObj.SetMember("itemName", name);
      }
    }
    Scaleform::GFx::Scaleform_GFx_Movie_CreateObject(menu->movie, &entryObj, 0, 0, 0);
    {
      uint32_t id = listIndex;
      menu->FillItemData(id, arEntry, entryObj);
    }
    entryObj.SetMember("enabled", Value(true));
    TESForm *form = apItem->object;
    BGSAttachParentArray *comp =
        static_cast<BGSAttachParentArray *>(TESForm_GetFormComponent_2(form, 'APPA'));
    bool shouldShowASlot = !comp || comp->parents.size == 0;
    if (comp && !shouldShowASlot) {
      bool shown = false;
      SlotVisitor visitor = {&shown, const_cast<BGSInventoryItem **>(&apItem),
                             &arEntry, ref};
      BGSTypedKeywordValueArray_2_ForEachKeyword_lambda_62d768cb(&comp->parents, &visitor);
      shouldShowASlot = !shown;
    }
    if (!menu->flagX && shouldShowASlot)
      entryObj.SetMember("filterFlag", Value(0));
    if (menu->flagX) {
      Value filterFlagVal(0);
      entryObj.GetMember("filterFlag", &filterFlagVal);
      filterFlagVal = Value(filterFlagVal.GetInt() & ~1);
      entryObj.SetMember("filterFlag", filterFlagVal);
    }
    list.PushBack(entryObj);
  }
  ++counter;
  return 1;
}
}   // namespace ns_ExamineMenu_lambda_543015b2_operator_call

// @f4 0x140b27840  game/interface/menus/ExamineMenu.cpp:4522
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_ExamineMenu_lambda_ee5c3f3a_operator_call {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

namespace BSContainer {
    enum ForEachResult {
        kAbort = 0,
        kContinue = 1
    };
}

class TESBoundObject : public TESForm {
};

struct TESFullName {
    static const char* GetFullName(const TESForm* apForm);
};

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

namespace BGSTypedFormValuePair {
    union SharedVal {
        uint32_t i;
        float f;
    };
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    struct iterator {
        T* pCur;
        explicit iterator(T* apCur) : pCur(apCur) {}
        T& operator*() const { return *pCur; }
        iterator& operator++() { ++pCur; return *this; }
        bool operator!=(const iterator& arOther) const { return pCur != arOther.pCur; }
    };

    iterator begin() {
        return iterator(size == 0 ? 0 : static_cast<T*>(Allocator::data));
    }

    iterator end() {
        return iterator(size == 0 ? 0 : static_cast<T*>(Allocator::data) + size);
    }

    template <class F>
    BSContainer::ForEachResult ForEach(F& arFunc) {
        for (T& rItem : *this) {
            if (arFunc(rItem) != BSContainer::kContinue)
                return BSContainer::kAbort;
        }
        return BSContainer::kContinue;
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    ~BSScrapArray() {
        if (BSScrapArrayAllocator::data) {
            BSScrapArrayAllocator::Deallocate();
            BSTArrayBase::size = 0;
        }
    }
};



class BGSInventoryItem {
public:
    static BGSInventoryItem& GetScratchItem();

    TESBoundObject* pObject;
    void* spStackData;
};

class BGSInventoryList {
public:
    uint64_t aEventSourceState[11];
    BSTArray<BGSInventoryItem> kData;
    float fCachedWeight;
    uint32_t uiCachedFlags;
    BSReadWriteLock rwLock;
};

class TESContainer;
class TESObjectREFR;

TESContainer* TESObjectREFR_HasContainer(TESObjectREFR* apRef);

namespace Scaleform {
    class RefCountVImpl {
    public:
        void AddRef();
    };

    namespace GFx {
        class Movie : public RefCountVImpl {
        public:
            void Release();
        };

        class Value;
    }

    template <class T>
    class Ptr {
    public:
        Ptr(T* apObj) {
            if (apObj)
                apObj->AddRef();
            pObject = apObj;
        }
        Ptr(const Ptr& arOther) {
            if (arOther.pObject)
                arOther.pObject->AddRef();
            pObject = arOther.pObject;
        }
        ~Ptr() {
            if (pObject)
                pObject->Release();
        }

        T* pObject;
    };
}

class FavoritesManager {
public:
    bool IsComponentFavorite(const TESBoundObject* apComponent) const;
};

extern FavoritesManager* BSTSingletonSDMBase_pinstanceS_FavoritesManager;

typedef BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator> ComponentArray;
typedef BSScrapArray<BSTTuple<TESBoundObject*, unsigned int> > ScrapComponentArray;

class WorkbenchMenuBase {
public:
    struct ModChoiceData {
        void* pRecipe;
        void* pMod;
        ComponentArray* pComponents;
        void* pLooseMod;
        uint64_t aChoiceFlags[3];
    };

    bool GenerateBestRecipe(
        ComponentArray* apComponents,
        const BGSInventoryList& arInventory,
        ScrapComponentArray& arOutScrap);

    uint64_t aMenuBase[8];
    Scaleform::Ptr<Scaleform::GFx::Movie> spMovie;
    uint64_t aMenuState[19];
    TESObjectREFR* pInventoryRef;
    uint64_t aWorkbenchState[45];
    BGSInventoryList kInventoryList;
    BSTArray<ModChoiceData> aModChoiceData;
    uint32_t uiCurrentModIndex;
};

struct MiscItemFinder;
BSContainer::ForEachResult MiscItemFinder_operator_call(MiscItemFinder* apFinder, BGSInventoryItem* apItem);

struct ContainerObjectAdapter {
    BGSInventoryItem* pScratch;
    MiscItemFinder* pFinder;
};

void TESContainer_ForEachContainerObject_lambda_56d307b5(TESContainer* apContainer, ContainerObjectAdapter& arFunc);

struct MiscItemFinder {
    MiscItemFinder(
        TESBoundObject* apForm,
        Scaleform::GFx::Value* apComponentsArr,
        Scaleform::GFx::Movie* apMovie,
        uint32_t auiIndex,
        WorkbenchMenuBase* apMenu,
        ComponentArray* apRecipeComponents,
        const BGSInventoryList& arInventory)
        : aComponents()
        , pForm(apForm)
        , pComponentsArr(apComponentsArr)
        , spMovie(apMovie)
        , uiIndex(auiIndex)
        , uiFoundCount(0) {
        apMenu->GenerateBestRecipe(apRecipeComponents, arInventory, aComponents);
    }

    BSContainer::ForEachResult operator()(BGSInventoryItem& arItem) {
        return MiscItemFinder_operator_call(this, &arItem);
    }

    ScrapComponentArray aComponents;
    TESBoundObject* pForm;
    Scaleform::GFx::Value* pComponentsArr;
    Scaleform::Ptr<Scaleform::GFx::Movie> spMovie;
    uint32_t uiIndex;
    uint32_t uiFoundCount;
};

class TESObjectREFR {
public:
    uint64_t aRefState[31];
    BGSInventoryList* pInventoryList;
};

// src: PC_PDB_2019 0x140b27840
struct ExamineComponentVisitor {
    WorkbenchMenuBase* pMenu;
    Scaleform::GFx::Value* pComponentsArr;
    uint32_t* pIndex;
    uint32_t* pFlags;

    // src: PC_PDB_2019 0x140b27840
    BSContainer::ForEachResult operator()(TESBoundObject* apForm, uint32_t auiCount) const;
};

// src: PC_PDB_2019 0x140b27840
BSContainer::ForEachResult ExamineComponentVisitor::operator()(TESBoundObject* apForm, uint32_t auiCount) const {
    if (apForm->IsBoundObject()) {
        const char* pFullName = TESFullName::GetFullName(apForm);
        if (strlen(pFullName)) {
            uint32_t uiIndex = (*pIndex)++;
            MiscItemFinder invfunc(
                apForm,
                pComponentsArr,
                pMenu->spMovie.pObject,
                uiIndex,
                pMenu,
                static_cast<WorkbenchMenuBase::ModChoiceData*>(pMenu->aModChoiceData.data)[pMenu->uiCurrentModIndex].pComponents,
                pMenu->kInventoryList);

            TESObjectREFR* pRef = pMenu->pInventoryRef;
            BGSInventoryList* pList = pRef->pInventoryList;
            if (pList) {
                BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> kLock(pList->rwLock);
                pList->kData.ForEach(invfunc);
            } else {
                TESContainer* pContainer = TESObjectREFR_HasContainer(pRef);
                if (pContainer) {
                    BGSInventoryItem& rScratch = BGSInventoryItem::GetScratchItem();
                    ContainerObjectAdapter kAdapter = { &rScratch, &invfunc };
                    TESContainer_ForEachContainerObject_lambda_56d307b5(pContainer, kAdapter);
                }
            }

            if (BSTSingletonSDMBase_pinstanceS_FavoritesManager->IsComponentFavorite(apForm)) {
                *pFlags |= 1;
            } else if (!BSTSingletonSDMBase_pinstanceS_FavoritesManager->IsComponentFavorite(apForm) && invfunc.uiFoundCount < auiCount) {
                *pFlags |= 2;
            }
        }
    }
    return BSContainer::kContinue;
}
}   // namespace ns_ExamineMenu_lambda_ee5c3f3a_operator_call
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140b29160  game/interface/InventoryUserUIInterface.h:305
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_ExamineMenu_lambda_0f881832_operator_call {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class TESBoundObject;

template <int A, int B>
class BSUntypedPointerHandle {};

template <class T, class H>
class BSPointerHandle {
public:
    BSPointerHandle(const BSPointerHandle& arOther) : uiHandle(arOther.uiHandle) {}
    unsigned int uiHandle;
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

namespace InventoryInterface {
class Handle {
public:
    Handle(ObjectRefHandle ahItemOwner, TESBoundObject* apObject);
    Handle(const Handle& arOther) { InventoryInterface_Handle_ctor_BGSInventoryInterface(arOther); }
    ~Handle() { InventoryInterface_Handle_dtor(); }
    void InventoryInterface_Handle_ctor_BGSInventoryInterface(const Handle& arOther);
    void InventoryInterface_Handle_dtor();
    unsigned int uiID;
};
}

class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate();
};

class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    BSTSmallArrayHeapAllocator()
    {
        uiAllocSize = 0;
        uiUsingInternalBuffer = 1;
    }
    unsigned short* QInternalBuffer() { return Buffer.internal; }
    unsigned short* QHeapBuffer() { return uiUsingInternalBuffer ? 0 : Buffer.heap; }
    unsigned short* QBuffer() { return uiUsingInternalBuffer ? QInternalBuffer() : QHeapBuffer(); }
    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union {
        unsigned short internal[4];
        unsigned short* heap;
    } Buffer;
};

class StackIndexArray : public BSTSmallArrayHeapAllocator, public BSTArrayBase {
public:
    StackIndexArray() {}
    StackIndexArray(const StackIndexArray& arOther) { arOther.BSTArray_CopyTo_ushort_8(*this); }
    ~StackIndexArray()
    {
        if (QBuffer()) {
            Deallocate();
            size = 0;
        }
    }
    bool BSTArray_CopyTo_ushort_8(StackIndexArray& arDest) const;
    unsigned short& operator[](unsigned int auiIndex) { return QBuffer()[auiIndex]; }
};

class InventoryUserUIInterfaceEntry {
public:
    InventoryUserUIInterfaceEntry(ObjectRefHandle ahItemOwner, TESBoundObject* apObject, unsigned int auiStackID)
        : hInvHandle(ahItemOwner, apObject)
    {
        AddStackID(auiStackID);
    }
    void AddStackID(unsigned int auiStackID);

    InventoryInterface::Handle hInvHandle;
    StackIndexArray usStackIndexA;
};

namespace InventoryUserUIUtils {
class ItemSorter {
public:
    int operator()(const InventoryUserUIInterfaceEntry& arEntry1, const InventoryUserUIInterfaceEntry& arEntry2) const;
};
}

class BGSInventoryItem {
public:
    TESBoundObject* pObject;
    void* spStackData;
};

class InvInterfaceStateChangeEventSource {
public:
    void BSTEventSource_InvInterfaceStateChangeEvent_Notify(const InvInterfaceStateChangeEvent& arEvent);
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    ~BSTArray()
    {
        if (this->data) {
            DestructItems(static_cast<T*>(this->data), size);
            this->Deallocate();
            size = 0;
        }
    }
    static void DestructItems(T* apItems, unsigned int auiCount)
    {
        for (unsigned int i = 0; i < auiCount; ++i)
            apItems[i].~T();
    }
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
    T* begin()
    {
        T* pitem = static_cast<T*>(this->data);
        if (!size)
            pitem = 0;
        return pitem;
    }
    T* end()
    {
        T* pitem;
        if (!size)
            pitem = 0;
        else
            pitem = static_cast<T*>(this->data) + size;
        return pitem;
    }
    void Insert(unsigned int auiIndex, const T& arValue)
    {
        if (InsertUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->data, this->capacity, auiIndex, sizeof(T)))
            new (&static_cast<T*>(this->data)[auiIndex]) T(arValue);
    }
};

class InventoryUserUIInterface : public InvInterfaceStateChangeEventSource {
public:
    unsigned char eventSourceState[0x58];
    ObjectRefHandle hInventoryRef;
    BSTArray<InventoryUserUIInterfaceEntry> stackedEntries;
};

struct ProcessedStack {
    const void* pStack;
    StackIndexArray usStackIDs;
};

// Closure of the lambda run by BGSInventoryItem::ForEachStack.
struct lambda_14f0d974ff2cefe4bb17e6eb6a976d0d {
    BSTArray<ProcessedStack, BSScrapArrayAllocator>* pprocessedStacksA;
    unsigned short* puistackID;
    void* pvalidationFunctor;
    const BGSInventoryItem* pitem;
};

void BGSInventoryItem_ForEachStack_lambda_14f0d974(const BGSInventoryItem* apItem, const lambda_14f0d974ff2cefe4bb17e6eb6a976d0d& arFunctor);

// Closure of this lambda.
struct lambda_0f881832d1ec985b3fd5319fc03fb414 {
    void* pvalidationFunctor;
    InventoryUserUIInterface* pinterface;
    const InventoryUserUIUtils::ItemSorter* psorter;
};

template <class T, class Compare>
__forceinline unsigned int SortedInsert(BSTArray<T>& arArray, const T& arValue, const Compare& arCompare)
{
    unsigned int index = ~0u;
    if (arArray.size == 0) {
        index = 0;
    } else {
        int low = 0;
        int high = static_cast<int>(arArray.size) - 1;
        while (low <= high && index == ~0u) {
            int middle = low + ((high - low) >> 1);
            int iresult = arCompare(arValue, arArray[static_cast<unsigned int>(middle)]);
            if (iresult > 0)
                low = middle + 1;
            else if (iresult < 0)
                high = middle - 1;
            else
                index = middle;
        }
        if (index == ~0u)
            index = low;
    }
    if (index != ~0u)
        arArray.Insert(index, arValue);
    return index;
}

// src: PC_PDB_2019 0x140b29160
int ExamineMenu_lambda_0f881832_operator_call(const lambda_0f881832d1ec985b3fd5319fc03fb414* apThis, const BGSInventoryItem& arItem)
{
    BSTArray<ProcessedStack, BSScrapArrayAllocator> processedStacksA;
    unsigned short uistackID = 0;
    {
        lambda_14f0d974ff2cefe4bb17e6eb6a976d0d functor = {
            &processedStacksA, &uistackID, apThis->pvalidationFunctor, &arItem
        };
        BGSInventoryItem_ForEachStack_lambda_14f0d974(&arItem, functor);
    }

    for (ProcessedStack* pstack = processedStacksA.begin(), *pend = processedStacksA.end(); pstack != pend; ++pstack) {
        InventoryUserUIInterfaceEntry newEntry(apThis->pinterface->hInventoryRef, arItem.pObject, pstack->usStackIDs[0]);
        for (unsigned int i = 1; i < pstack->usStackIDs.size; ++i)
            newEntry.AddStackID(pstack->usStackIDs[i]);

        InvInterfaceStateChangeEvent newAddEvent(
            0, SortedInsert(apThis->pinterface->stackedEntries, newEntry, *apThis->psorter));
        apThis->pinterface->BSTEventSource_InvInterfaceStateChangeEvent_Notify(newAddEvent);
    }
    return BSContainer::Continue;
}

}   // namespace ns_ExamineMenu_lambda_0f881832_operator_call
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140b29c00  game/interface/InventoryUserUIInterface.h:300
namespace ns_InventoryUserUIInterface_AddEntries_lambda_bf11cf91 {
class TESBoundObject;

struct __declspec(align(16)) NiPoint3A : public NiPoint3
{
};

template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* entry) : pEntry(entry) {}
    BSTArrayIterator(const BSTArrayIterator& other) : pEntry(other.pEntry) {}
    T& operator*() const { return *pEntry; }
    BSTArrayIterator& operator++() { ++pEntry; return *this; }
    bool operator!=(const BSTArrayIterator& other) const { return pEntry != other.pEntry; }
private:
    T* pEntry;
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;
    iterator begin() const
    {
        if (!size)
            return iterator(0);
        return iterator(static_cast<T*>(data));
    }
    iterator end() const
    {
        return iterator(size ? static_cast<T*>(data) + size : 0);
    }
};

class BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCount>
class BSTSmartPointer
{
public:
    T* pPtr;  // guess
};



class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long m_uiRefCount;   // +0x08
};


template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};



class BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }
class TESObjectCELL;
class LOADED_REF_DATA;
class BGSInventoryList;

struct OBJ_REFR
{
    NiPoint3A Angle;                    // +00 guess
    NiPoint3A Location;                 // +10 guess
    TESBoundObject* pObjectReference;   // +20 guess
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:

    TESObjectCELL* pParentCell;                  // +B8
    OBJ_REFR data;                               // +C0
    LOADED_REF_DATA* pLoadedData;                // +F0
    BGSInventoryList* pInventoryList;            // +F8
};

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << INDEX_BITS) - 1,
        AGE_MASK = ((1u << AGE_BITS) - 1) << INDEX_BITS,
        IN_USE_BIT = 1u << (INDEX_BITS + AGE_BITS)
    };

    uint32_t uiHandle;   // name is a guess
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};
struct HandleEntry
{
    uint32_t uiBits;             // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type.
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & Handle::INDEX_MASK;
            uint32_t uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (static_cast<uint32_t>(aspObject->m_uiRefCount) >> 11) != uiIndex)
            {
                ahHandle.uiHandle = 0;
                aspObject = 0;
            }
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

class BGSInventoryItem
{
public:
    class Stack;
    TESBoundObject* pObject;
    BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> spStackData;
};



class BGSInventoryList : public BSTEventSource<BGSInventoryListEvent::Event>
{
public:
    BSTArray<BGSInventoryItem> Items;  // name is a guess
    float fCachedWeight;               // name is a guess
    BSPointerHandle<TESObjectREFR> hOwner;  // name is a guess
    BSReadWriteLock Lock;              // name is a guess
};

namespace InventoryUserUIUtils { class ItemSorter; }
class InvInterfaceStateChangeEvent;
class lambda_bf11cf91709535ee2ea95b273924fc17;
class InventoryUserUIInterface : public BSTEventSource<InvInterfaceStateChangeEvent>
{
public:
    template <class Validator, class Sorter>
    void AddEntries(const Validator& arValidationFunc, const Sorter& arSortingFunc);

    BSPointerHandle<TESObjectREFR> hInventoryRef;
};

// Stands in for the per-item lambda of AddEntries (its compiler-generated name); it captures by reference.
struct lambda_0f881832d1ec985b3fd5319fc03fb414
{
    const lambda_bf11cf91709535ee2ea95b273924fc17& validation;
    InventoryUserUIInterface* owner;
    const InventoryUserUIUtils::ItemSorter& sorting;
};

namespace BSContainer { enum ForEachResult { kStop, kContinue }; }  // enumerator names are guesses
BSContainer::ForEachResult ExamineMenu_lambda_0f881832_operator_call(const lambda_0f881832d1ec985b3fd5319fc03fb414&, BGSInventoryItem&);

// src: PC_PDB_2019 0x140b29c00
template <>
void InventoryUserUIInterface::AddEntries(
    const lambda_bf11cf91709535ee2ea95b273924fc17& arValidationFunc,
    const InventoryUserUIUtils::ItemSorter& arSortingFunc)
{
    NiPointer<TESObjectREFR> spcontainerRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hInventoryRef, spcontainerRef);
    if (spcontainerRef) {
        BGSInventoryList* list = spcontainerRef->pInventoryList;
        if (list) {
            lambda_0f881832d1ec985b3fd5319fc03fb414 visitor = { arValidationFunc, this, arSortingFunc };
            BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> guard(list->Lock);
            BSTArray<BGSInventoryItem>::iterator item = list->Items.begin();
            BSTArray<BGSInventoryItem>::iterator end = list->Items.end();
            for (; item != end; ++item) {
                if (ExamineMenu_lambda_0f881832_operator_call(visitor, *item) != BSContainer::kContinue)
                    break;
            }
        }
    }
}
}   // namespace ns_InventoryUserUIInterface_AddEntries_lambda_bf11cf91

// @f4 0x140b29e90  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_TESBoundObject {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: PC_PDB_2019 (BSTArrayIterator<T>: a pointer to the element)
template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* apItem) : pItem(apItem) {}
    ~BSTArrayIterator() {}
    bool operator!=(const BSTArrayIterator& arRhs) const { return pItem != arRhs.pItem; }
    BSTArrayIterator& operator++()
    {
        ++pItem;
        return *this;
    }
    T& operator*() const { return *pItem; }

    T* pItem;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + size); }

    // Removes elements and closes the gap (the order is kept).
    void Remove(uint32_t auiIndex, uint32_t auiCount)
    {
        if (size == auiCount)
        {
            if (Allocator::data)
                size = 0;
        }
        else
        {
            MoveItems(Allocator::data, auiIndex, auiIndex + auiCount, size - auiIndex - auiCount, sizeof(T));
            size -= auiCount;
        }
    }

    // Removes elements by moving the last ones into their place (the order is not kept).
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount)
    {
        const uint32_t uiTail = size - auiIndex - auiCount;
        const uint32_t uiMove = uiTail < auiCount ? uiTail : auiCount;
        MoveItems(Allocator::data, auiIndex, size - uiMove, uiMove, sizeof(T));
        size -= auiCount;
    }

    // The iterator forms: remove the element and return an iterator to the element now in its place.
    BSTArrayIterator<T> RemoveAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        Remove(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }
    BSTArrayIterator<T> RemoveFastAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        RemoveFast(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }

    template <class F>
    void ConditionalRemove(const F& aFunctor, bool abRemoveFast);
};

// src: PC_PDB_2019 (BSTTuple)
template <class T1, class T2>
struct BSTTuple
{
    BSTTuple(const BSTTuple& arRhs) : first(arRhs.first), second(arRhs.second) {}

    T1 first;
    T2 second;
};

class TESBoundObject;

typedef BSTTuple<TESBoundObject*, unsigned int> ObjectCount;   // an object and a count

// The lambda in ExamineMenu.cpp that marks the entries of one object and count for removal.
class lambda_9dd1f8a3abbb304b62e7b18a3253cd07
{
public:
    bool IsMatch(const ObjectCount& arEntry) const
    {
        const ObjectCount kEntry = arEntry;
        if (kEntry.first != rpObject)
            return false;
        return kEntry.second == ruiCount;
    }

    BSContainer::ForEachResult operator()(const ObjectCount& arEntry, bool& rbRemove) const
    {
        if (IsMatch(arEntry))
            rbRemove = true;
        return BSContainer::Continue;
    }

    TESBoundObject* const& rpObject;
    const unsigned int& ruiCount;
};

// Removes the elements the functor marks, until the functor stops.
// src: PC_PDB_2019 0x140b29e90
template <class T, class Allocator>
template <class F>
void BSTArray<T, Allocator>::ConditionalRemove(const F& aFunctor, bool abRemoveFast)
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    BSTArrayIterator<T> it = begin();
    while (it != end() && eResult == BSContainer::Continue)
    {
        bool bRemove = false;
        eResult = aFunctor(*it, bRemove);
        if (bRemove)
        {
            if (abRemoveFast)
                it = RemoveFastAt(it);
            else
                it = RemoveAt(it);
        }
        else
            ++it;
    }
}

template void BSTArray<ObjectCount, BSScrapArrayAllocator>::ConditionalRemove<lambda_9dd1f8a3abbb304b62e7b18a3253cd07>(
    const lambda_9dd1f8a3abbb304b62e7b18a3253cd07& aFunctor, bool abRemoveFast);
}   // namespace ns_BSTArray_ConditionalRemove_TESBoundObject

// @f4 0x140b2bf60  shared/tesforms/world/TESObjectREFR.h:1031
namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_0f881832 {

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
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_0f881832(Inner* target, void* value);
Manager* TESObjectREFR_HasContainer();
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_826a0cd1(Manager* manager, Pair* pair);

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
        BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_0f881832(&owner->DataA, arFunctor);
    } else if (!abSkipIfOriginalContainer) {
        Manager* manager = TESObjectREFR_HasContainer();
        if (manager) {
            Pair pair;
            pair.first = BGSInventoryItem_GetScratchItem();
            pair.second = arFunctor;
            TESContainer_ForEachContainerObject_lambda_826a0cd1(manager, &pair);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_0f881832

// @f4 0x140b2bff0  shared/tesforms/world/TESObjectREFR.h:1031
namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_5fbeff62 {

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
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_5fbeff62(Inner* target, void* value);
Manager* TESObjectREFR_HasContainer();
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_fad52c7d(Manager* manager, Pair* pair);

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
        BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_5fbeff62(&owner->DataA, arFunctor);
    } else if (!abSkipIfOriginalContainer) {
        Manager* manager = TESObjectREFR_HasContainer();
        if (manager) {
            Pair pair;
            pair.first = BGSInventoryItem_GetScratchItem();
            pair.second = arFunctor;
            TESContainer_ForEachContainerObject_lambda_fad52c7d(manager, &pair);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_5fbeff62

// @f4 0x140b2c080  shared/tesforms/world/TESObjectREFR.h:1031
namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_9bab4bf8 {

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
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_9bab4bf8(Inner* target, void* value);
Manager* TESObjectREFR_HasContainer();
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_17bbcc4d(Manager* manager, Pair* pair);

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
        BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_9bab4bf8(&owner->DataA, arFunctor);
    } else if (!abSkipIfOriginalContainer) {
        Manager* manager = TESObjectREFR_HasContainer();
        if (manager) {
            Pair pair;
            pair.first = BGSInventoryItem_GetScratchItem();
            pair.second = arFunctor;
            TESContainer_ForEachContainerObject_lambda_17bbcc4d(manager, &pair);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_9bab4bf8

// @f4 0x140b2c110  shared/tesforms/world/TESObjectREFR.h:1031
namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_b7609155 {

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
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_b7609155(Inner* target, void* value);
Manager* TESObjectREFR_HasContainer();
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_57f086bd(Manager* manager, Pair* pair);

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
        BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_b7609155(&owner->DataA, arFunctor);
    } else if (!abSkipIfOriginalContainer) {
        Manager* manager = TESObjectREFR_HasContainer();
        if (manager) {
            Pair pair;
            pair.first = BGSInventoryItem_GetScratchItem();
            pair.second = arFunctor;
            TESContainer_ForEachContainerObject_lambda_57f086bd(manager, &pair);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_b7609155

// @f4 0x140b2c1a0  shared/tesforms/world/TESObjectREFR.h:1031
namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_bbb8598a {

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
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_bbb8598a(Inner* target, void* value);
Manager* TESObjectREFR_HasContainer();
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_e5f0aa51(Manager* manager, Pair* pair);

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
        BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_bbb8598a(&owner->DataA, arFunctor);
    } else if (!abSkipIfOriginalContainer) {
        Manager* manager = TESObjectREFR_HasContainer();
        if (manager) {
            Pair pair;
            pair.first = BGSInventoryItem_GetScratchItem();
            pair.second = arFunctor;
            TESContainer_ForEachContainerObject_lambda_e5f0aa51(manager, &pair);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_bbb8598a

// @f4 0x140b2c230  shared/tesforms/world/TESObjectREFR.h:1004
namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_ddde4887 {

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
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_ddde4887(Inner* target, void* value);
Manager* TESObjectREFR_HasContainer();
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_673420cd(Manager* manager, Pair* pair);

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
        BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_ddde4887(&owner->DataA, arFunctor);
    } else if (!abSkipIfOriginalContainer) {
        Manager* manager = TESObjectREFR_HasContainer();
        if (manager) {
            Pair pair;
            pair.first = BGSInventoryItem_GetScratchItem();
            pair.second = arFunctor;
            TESContainer_ForEachContainerObject_lambda_673420cd(manager, &pair);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_ddde4887

// @f4 0x140b2c2c0  shared/tesforms/world/TESObjectREFR.h:1004
namespace ns_TESObjectREFR_ForEachInventoryItem_MiscItemFinder {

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
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_MiscItemFinder(Inner* target, void* value);
Manager* TESObjectREFR_HasContainer();
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_56d307b5(Manager* manager, Pair* pair);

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
        BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_MiscItemFinder(&owner->DataA, arFunctor);
    } else if (!abSkipIfOriginalContainer) {
        Manager* manager = TESObjectREFR_HasContainer();
        if (manager) {
            Pair pair;
            pair.first = BGSInventoryItem_GetScratchItem();
            pair.second = arFunctor;
            TESContainer_ForEachContainerObject_lambda_56d307b5(manager, &pair);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_MiscItemFinder

// @f4 0x140b2c3f0  shared/tesforms/character/BGSKeyword.h:474
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BGSTypedKeywordValueArray_2_ForEachKeyword_lambda_aaf486ae {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

// BSFixedString::BSFixedString(const char*) and ~BSFixedString, on the shared layout
BSFixedString* BSFixedString_ctor_char(BSFixedString* apString, const char* apText);
void BSFixedString_dtor(BSFixedString* apString);

class NiNode;

class NiAVObject : public NiRefObject
{
public:
	virtual void GetRTTI();
	virtual void Unk18();
	virtual NiNode* IsNode();   // 20
	virtual void IsSwitchNode();
	virtual void IsFadeNode();
	virtual void IsMultiBoundNode();
	virtual void IsGeometry();
	virtual void IsTriStrips();
	virtual void IsTriShape();
	virtual void IsDynamicTriShape();
	virtual void IsSegmentedTriShape();
	virtual void IsSubIndexTriShape();
	virtual void IsNiGeometry();
	virtual void IsNiTriBasedGeom();
	virtual void IsNiTriShape();
	virtual void IsParticlesGeom();
	virtual void IsParticleSystem();
	virtual void IsLinesGeom();
	virtual void IsLight();
	virtual void IsBhkNiCollisionObject();
	virtual void IsBhkBlendCollisionObject();
	virtual void IsBhkRigidBody();
	virtual void IsBhkLimitedHingeConstraint();
	virtual void IsbhkNPCollisionObject();
	virtual void CreateClone();
	virtual void LoadBinary();
	virtual void LinkObject();
	virtual void RegisterStreamables();
	virtual void SaveBinary();
	virtual void IsEqual();
	virtual void ProcessClone();
	virtual void PostLinkObject();
	virtual void StreamCanSkip();
	virtual void GetStreamableRTTI();
	virtual void GetBlockAllocationSize();
	virtual void GetGroup();
	virtual void SetGroup();
	virtual void IsNiControllerManager();
	virtual void UpdateControllers();
	virtual void PerformOp();
	virtual void AttachProperty();
	virtual void SetMaterialNeedsUpdate();
	virtual void SetDefaultMaterialNeedsUpdateFlag();
	virtual void SetAppCulled();
	virtual NiAVObject* GetObjectByName(const BSFixedString& arName);   // 170

	static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0x10, true); }
	static void operator delete(void* apMemory);
};

class NiNode : public NiAVObject
{
public:
	NiNode(unsigned int auiChildCount);

	char pad010[0x130];
};

// NiObjectNET::SetName
void NiObjectNET_SetName_2(NiAVObject* apObject, const BSFixedString& arName);



template <class T1, class T2>
struct BSTTuple
{
	BSTTuple(T1 aFirst, T2 aSecond) : first(aFirst), second(aSecond) {}

	T1 first;    // 00
	T2 second;   // 08
};

typedef BSTTuple<NiAVObject*, const BGSKeyword*> NodeKeyword;

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
	bool Insert(uint32_t auiIndex, const T& arItem)
	{
		bool bOk = InsertUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(this), QBuffer(), QAllocSize(), auiIndex, sizeof(T));
		if (!bOk) return false;
		new (static_cast<T*>(QBuffer()) + auiIndex) T(arItem);
		return true;
	}

	template <class Less>
	void InsertSorted(const T& arItem, void* apContext);
};

// The sort order of the keyword nodes (a lambda in the game).
struct NodeKeywordLess
{
	NodeKeywordLess() {}
};

// FindFirstGreaterEqualSorted<BSTTuple<NiAVObject*, const BGSKeyword*>, ...>
uint32_t FindFirstGreaterEqualSorted_NiAVObject_BGSKeyword_lambda_415acfef_bool(BSTArray<NodeKeyword>* apArray, const NodeKeyword& arItem, void* apContext,
                       const NodeKeywordLess& arLess);

template <class T>
template <class Less>
void BSTArray<T>::InsertSorted(const T& arItem, void* apContext)
{
	uint32_t uiIndex = FindFirstGreaterEqualSorted_NiAVObject_BGSKeyword_lambda_415acfef_bool(this, arItem, apContext, Less());
	if (uiIndex != 0xFFFFFFFF)
		Insert(uiIndex, arItem);
}

class ExamineMenu
{
public:
	virtual ~ExamineMenu();
	virtual void Call();
	virtual void MapCodeObjectFunctions();
	virtual void ProcessMessage();
	virtual void AdvanceMovie();
	virtual void PreDisplay();
	virtual void PostDisplay();
	virtual void PassesRenderConditionText();
	virtual void SetIsTopButtonBar();
	virtual void OnMenuStackChanged();
	virtual void OnMenuDisplayStateChanged();
	virtual void OnAddedToMenuStack();
	virtual void OnRemovedFromMenuStack();
	virtual void CanAdvanceMovie();
	virtual void CanHandleWhenDisabled();
	virtual void OnButtonEventRelease();
	virtual void CacheShaderFXQuadsForRenderer_Impl();
	virtual void TransferCachedShaderFXQuadsForRenderer();
	virtual void SetViewportRect();
	virtual void AppendShaderFXInfos();
	virtual void OnHideMenu();
	virtual void UpdateMenu();
	virtual void BuildCanceled();
	virtual void BuildConfirmed();
	virtual void GetWorkbenchHasInventory();
	virtual void QCurrentModChoiceData();
	virtual void ShowBuildFailureMessage();
	virtual void TryCreate();
	virtual void GetInventoryEntryEquipState();
	virtual void ShowCurrent3D();
	virtual void GetCurrentObj();
	virtual void FindWeaponMods();
	virtual void BuildPossibleModList();
	virtual void SwitchMod();
	virtual void NextItemPart();
	virtual void PreviousItemPart();
	virtual void AttachModToPreview();
	virtual void GetInitialObjectInstanceExtra();
	virtual void GetObjectInstanceExtra();
	virtual void GetItemExtraDataList();
	virtual void HighlightWeaponPart();
	virtual void ResetHighlight();
	virtual void CreateModdedInventoryItem();
	virtual void RevertToInventoryItem();
	virtual void GetCurrentName();
	virtual void RenameCurrent();
	virtual void UpdateItemCard();
	virtual void UpdateItemList();
	virtual void GetBuildConfirmButtonLabel();
	virtual void GetBuildConfirmQuestion();
	virtual void GetCanRepairSelectedItem();
	virtual NiAVObject* GetPreviewRoot();   // 198
	virtual void GetCurrent3DLoaded();
	virtual void GetIsValidInventoryItem();
	virtual void GetMenuName();
	virtual void OnSwitchBaseItem();
	virtual void PopulateInventoryItemObj();
	virtual void RegisterMenuComponents();
	virtual void RepairSelectedItem();
	virtual void SetFilter();
	virtual void SetMouseRotation();
	virtual void ToggleItemEquipped();
	virtual void UpdateModSlotList();
	virtual void UpdateModChoiceList();
	virtual void GetRankSuffix();
	virtual void QIgnoreRank();
	virtual void ShouldInitToFirstMod();
	virtual void SetDataForConditionCheck();
	virtual void AddLooseModToModChoiceArray();
	virtual bool IsKeywordShown(const BGSKeyword* apKeyword);   // 228

	char pad008[0x438];
	BSTArray<NodeKeyword> KeywordNodesA;   // 440
};

class TaskQueueInterface
{
public:
	void QueueNodeAttach(NiAVObject* __restrict apObject, NiNode* __restrict apParent, bool abFirst, bool abForce);
};

// Q14: the task queue, a global without a name in the symbol map
extern TaskQueueInterface* TaskQueueInterface_pInstance;


// BGSKeyword::GetTypedKeywordByIndex
BGSKeyword* BGSKeyword_GetTypedKeywordByIndex(int aeType, unsigned short ausIndex);

template <int N>
struct BGSTypedKeywordValue
{
	unsigned short sIndex;   // 00
};

// A form's keywords of one type, stored as indices into that type's keyword list.
template <int N>
class BGSTypedKeywordValueArray
{
public:
	template <class F>
	void ForEachKeyword(F& aFunc) const;

	BGSTypedKeywordValue<N>* pArray;   // 00
	unsigned int uiSize;               // 08
};

// The captures of the lambda ExamineMenu runs over an item's keywords.
struct KeywordNodeClosure
{
	ExamineMenu* pMenu;   // 00
	void* pContext;       // 08

	// Finds or makes the preview node named after the keyword (the part of its editor ID after the last '_') and
	// files it, with the keyword, in the menu's sorted list.
	int operator()(const BGSKeyword* aKeyword) const
	{
		NiPointer<NiAVObject> spRoot;
		const char* pName = aKeyword->GetFormEditorID();
		const char* p = pName;
		for (int c = *p++; c; c = *p++)
			if (c == '_')
				pName = p;

		spRoot = pMenu->GetPreviewRoot();
		if (spRoot && pName && *pName)
		{
			char nodeName[260] = "\0";
			strcpy_s(nodeName, 260, "P-");
			strcat_s(nodeName, 260, pName);
			if (pMenu->IsKeywordShown(aKeyword))
			{
				BSFixedString kName;
				NiAVObject* pNode = spRoot->GetObjectByName(*BSFixedString_ctor_char(&kName, nodeName));
				BSFixedString_dtor(&kName);
				if (pNode)
				{
					if (strlen(aKeyword->GetDisplayName()))
					{
						pMenu->KeywordNodesA.InsertSorted<NodeKeywordLess>(NodeKeyword(pNode, aKeyword), pContext);
					}
				}
				else
				{
					NiNode* pNewNode = new NiNode(0);
					TaskQueueInterface* pQueue = TaskQueueInterface_pInstance;
					pQueue->QueueNodeAttach(pNewNode, spRoot->IsNode(), true, false);
					BSFixedString kNewName;
					NiObjectNET_SetName_2(pNewNode, *BSFixedString_ctor_char(&kNewName, nodeName));
					BSFixedString_dtor(&kNewName);
					pMenu->KeywordNodesA.InsertSorted<NodeKeywordLess>(NodeKeyword(pNewNode, aKeyword), pContext);
				}
			}
		}
		return 1;
	}
};

// src: PC_PDB_2019 0x140b2c3f0 (BGSTypedKeywordValueArray<2>::ForEachKeyword<<lambda_aaf486ae635a32037f39251aafe5c0ac> >)
// Runs the function on each of the keywords, looked up by index in the keyword list of type 2.
template <>
template <>
void BGSTypedKeywordValueArray<2>::ForEachKeyword<KeywordNodeClosure>(KeywordNodeClosure& aFunc) const
{
	for (unsigned int i = 0; i < uiSize; ++i)
		aFunc(BGSKeyword_GetTypedKeywordByIndex(2, pArray[i].sIndex));
}
}   // namespace ns_BGSTypedKeywordValueArray_2_ForEachKeyword_lambda_aaf486ae
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140b2e270  shared/misc/BGSInventoryItem.h:265
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BGSInventoryItem_ForEachStack_lambda_14f0d974 {
#define BSTARRAY_SPECIAL_MEMBERS

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}


class TESBoundObject : public TESObject
{
};


struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pObject;
};

class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
};

template <uint32_t T_LOCAL_SIZE>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    BSTSmallArrayHeapAllocator()
    {
        uiCapacity = 0;
        bLocal = 1;
    }

    void* QBuffer()
    {
        return bLocal ? aLocal : pHeap;
    }

    uint32_t QAllocSize() const
    {
        return uiCapacity;
    }

    bool HasAllocated() const
    {
        return bLocal != 0 || pHeap != 0;
    }

    union
    {
        uint8_t aLocal[T_LOCAL_SIZE];
        void* pHeap;
    };
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArray() {}
    BSTArray(const BSTArray& arOther);
    ~BSTArray()
    {
        if (this->HasAllocated())
        {
            Allocator::Deallocate();
            this->size = 0;
        }
    }

    T* begin()
    {
        T* p = 0;
        if (this->size)
        {
            p = static_cast<T*>(this->QBuffer());
        }
        return p;
    }

    T* end()
    {
        if (!this->size)
        {
            return 0;
        }
        return static_cast<T*>(this->QBuffer()) + this->size;
    }

    uint32_t push_back(const T& arValue)
    {
        uint32_t uiIndex = this->AddUninitialized(
            BSTArrayAllocatorFunctor<Allocator>(this),
            this->QAllocSize(),
            sizeof(T));
        if (uiIndex != 0xFFFFFFFFu)
        {
            T* pSlot = static_cast<T*>(this->QBuffer()) + uiIndex;
            if (pSlot)
            {
                ::new (pSlot) T(arValue);
            }
        }
        return uiIndex;
    }
};

class BGSInventoryItem
{
public:
    class Stack
    {
    public:
        uint8_t aStackHeader[0x10];
        BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> spNextStack;
        ExtraDataList* pExtra;
    };

    template <class Functor>
    BSContainer::ForEachResult ForEachStack(const Functor& arFunctor) const;

    TESBoundObject* pObject;
    BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> spStackData;
};

namespace InventoryUserUIUtils
{
    bool IsValidItem(const BGSInventoryItem& arItem, uint32_t auiStackIndex);
}


struct QuickContainerGroupedStack
{
    const BGSInventoryItem::Stack* pStack;
    BSTArray<uint16_t, BSTSmallArrayHeapAllocator<8> > aStackIDs;
};

// The owner the grouping lambda asks whether a stack belongs in the list (virtual slot 53).
class ExamineMenu
{
public:
    virtual void vf0();
    virtual void Call();
    virtual void MapCodeObjectFunctions();
    virtual void ProcessMessage();
    virtual void AdvanceMovie();
    virtual void PreDisplay();
    virtual void PostDisplay();
    virtual void PassesRenderConditionText();
    virtual void SetIsTopButtonBar();
    virtual void OnMenuStackChanged();
    virtual void OnMenuDisplayStateChanged();
    virtual void OnAddedToMenuStack();
    virtual void OnRemovedFromMenuStack();
    virtual void CanAdvanceMovie();
    virtual void CanHandleWhenDisabled();
    virtual void OnButtonEventRelease();
    virtual void CacheShaderFXQuadsForRenderer_Impl();
    virtual void TransferCachedShaderFXQuadsForRenderer();
    virtual void SetViewportRect();
    virtual void AppendShaderFXInfos();
    virtual void OnHideMenu();
    virtual void UpdateMenu();
    virtual void BuildCanceled();
    virtual void BuildConfirmed();
    virtual void GetWorkbenchHasInventory();
    virtual void QCurrentModChoiceData();
    virtual void ShowBuildFailureMessage();
    virtual void TryCreate();
    virtual void GetInventoryEntryEquipState();
    virtual void ShowCurrent3D();
    virtual void GetCurrentObj();
    virtual void FindWeaponMods();
    virtual void BuildPossibleModList();
    virtual void SwitchMod();
    virtual void NextItemPart();
    virtual void PreviousItemPart();
    virtual void AttachModToPreview();
    virtual void GetInitialObjectInstanceExtra();
    virtual void GetObjectInstanceExtra();
    virtual void GetItemExtraDataList();
    virtual void HighlightWeaponPart();
    virtual void ResetHighlight();
    virtual void CreateModdedInventoryItem();
    virtual void RevertToInventoryItem();
    virtual void GetCurrentName();
    virtual void RenameCurrent();
    virtual void UpdateItemCard();
    virtual void UpdateItemList();
    virtual void GetBuildConfirmButtonLabel();
    virtual void GetBuildConfirmQuestion();
    virtual void GetCanRepairSelectedItem();
    virtual void GetCurrent3D();
    virtual void GetCurrent3DLoaded();
    virtual bool ShouldShowStack(const BGSInventoryItem& arItem, uint16_t auiStackIndex);
};

// The stack-grouping lambda that asks the captured owner about each ungrouped stack.
struct lambda_14f0d974ff2cefe4bb17e6eb6a976d0d
{
    BSTArray<QuickContainerGroupedStack, BSScrapArrayAllocator>& rGroupedStacks;
    uint16_t& rStackIndex;
    ExamineMenu*& rpOwner;
    const BGSInventoryItem& rItem;

    BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack& arStack) const
    {
        bool bFound = false;
        for (QuickContainerGroupedStack& rEntry : rGroupedStacks)
        {
            const ExtraDataList* pOther = rEntry.pStack->pExtra;
            if (!arStack.pExtra->CompareListForUI(*pOther))
            {
                rEntry.aStackIDs.push_back(rStackIndex);
                bFound = true;
            }
        }

        if (!bFound)
        {
            uint16_t uiIndex = rStackIndex;
            if (rpOwner->ShouldShowStack(rItem, uiIndex))
            {
                QuickContainerGroupedStack kEntry;
                kEntry.pStack = &arStack;
                kEntry.aStackIDs.push_back(rStackIndex);
                rGroupedStacks.push_back(kEntry);
            }
        }

        ++rStackIndex;
        return BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 0x140b2e270
template <>
BSContainer::ForEachResult BGSInventoryItem::ForEachStack<lambda_14f0d974ff2cefe4bb17e6eb6a976d0d>(
    const lambda_14f0d974ff2cefe4bb17e6eb6a976d0d& arFunctor) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    const Stack* pStack = spStackData.pObject;
    while (eResult == BSContainer::kContinue)
    {
        if (!pStack)
        {
            break;
        }
        eResult = arFunctor(*pStack);
        pStack = pStack->spNextStack.pObject;
    }
    return eResult;
}
}   // namespace ns_BGSInventoryItem_ForEachStack_lambda_14f0d974
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140b2ebb0  game/interface/menus/ExamineMenu.cpp:2786
namespace ns_ComponentCountVerifyFunc_ctor {
namespace Scaleform
{
    namespace GFx
    {
        class Value
        {
        public:
            enum ValueTypeControl
            {
                VTC_ConvertBit = 0x80,
                VTC_ManagedBit = 0x40,
                VTC_TypeMask   = VTC_ConvertBit | 0x0F
            };

            enum ValueType
            {
                VT_Undefined     = 0x00,
                VT_Null          = 0x01,
                VT_Boolean       = 0x02,
                VT_Int           = 0x03,
                VT_UInt          = 0x04,
                VT_Number        = 0x05,
                VT_String        = 0x06,
                VT_StringW       = 0x07,
                VT_Object        = 0x08,
                VT_Array         = 0x09,
                VT_DisplayObject = 0x0A
            };

            union ValueUnion
            {
                int32_t IValue;
                uint32_t UIValue;
                double NValue;
                bool BValue;
                const char* pString;
                const char** pStringManaged;
                const wchar_t* pStringW;
                void* pData;
            };

            class ObjectInterface
            {
            public:
                void ObjectAddRef(Value* apVal, void* apObj);
                void ObjectRelease(Value* apVal, void* apObj);
                bool SetMember(void* apData, const char* apName, const Value& arVal, bool abIsDobj);
                uint32_t GetArraySize(void* apData) const;
                bool GetElement(void* apData, uint32_t auiIdx, Value* apVal) const;
                bool SetElement(void* apData, uint32_t auiIdx, const Value& arVal);
            };

            Value() : pObjectInterface(0), Type(VT_Undefined) {}

            Value(const Value& arSrc) : pObjectInterface(0), Type(arSrc.Type)
            {
                mValue = arSrc.mValue;
                DataAux = arSrc.DataAux;
                if (arSrc.IsManagedValue())
                {
                    AcquireManagedValue(arSrc);
                }
            }

            ~Value()
            {
                if (IsManagedValue())
                {
                    ReleaseManagedValue();
                }
                Type = VT_Undefined;
            }

            ValueType GetType() const
            {
                return static_cast<ValueType>(Type & VTC_TypeMask);
            }

            bool IsManagedValue() const
            {
                return (Type & VTC_ManagedBit) != 0;
            }

            bool IsDisplayObject() const
            {
                return GetType() == VT_DisplayObject;
            }

            void ChangeType(ValueType aeType)
            {
                if (IsManagedValue())
                {
                    ReleaseManagedValue();
                }
                Type = aeType;
            }

            void SetUInt(uint32_t auiVal)
            {
                ChangeType(VT_UInt);
                mValue.UIValue = auiVal;
            }

            uint32_t GetArraySize() const
            {
                return pObjectInterface->GetArraySize(mValue.pData);
            }

            bool GetElement(uint32_t auiIdx, Value* apVal) const
            {
                return pObjectInterface->GetElement(mValue.pData, auiIdx, apVal);
            }

            bool SetElement(uint32_t auiIdx, const Value& arVal)
            {
                return pObjectInterface->SetElement(mValue.pData, auiIdx, arVal);
            }

            bool SetMember(const char* apName, const Value& arVal)
            {
                return pObjectInterface->SetMember(mValue.pData, apName, arVal, IsDisplayObject());
            }

        private:
            void AcquireManagedValue(const Value& arSrc)
            {
                pObjectInterface = arSrc.pObjectInterface;
                pObjectInterface->ObjectAddRef(this, mValue.pData);
            }

            void ReleaseManagedValue()
            {
                pObjectInterface->ObjectRelease(this, mValue.pData);
                pObjectInterface = 0;
            }

            ObjectInterface* pObjectInterface;
            ValueType Type;
            ValueUnion mValue;
            uint64_t DataAux;
        };
    }
}

namespace
{
    class ComponentCountVerifyFunc
    {
    public:
        virtual ~ComponentCountVerifyFunc();

        ComponentCountVerifyFunc(
            Scaleform::GFx::Value& aCategoryList,
            Scaleform::GFx::Value& aComponentsEntryList);

        uint32_t uiMatchCount;
        Scaleform::GFx::Value CategoryList;
        Scaleform::GFx::Value ComponentsEntryList;
    };

    // src: PC_PDB_2019 0x140b2ebb0
    ComponentCountVerifyFunc::ComponentCountVerifyFunc(
        Scaleform::GFx::Value& aCategoryList,
        Scaleform::GFx::Value& aComponentsEntryList)
        : uiMatchCount(0),
          CategoryList(aCategoryList),
          ComponentsEntryList(aComponentsEntryList)
    {
        for (uint32_t i = 0; i < CategoryList.GetArraySize(); ++i)
        {
            Scaleform::GFx::Value accountedFor;
            Scaleform::GFx::Value currObj;
            CategoryList.GetElement(i, &currObj);
            accountedFor.SetUInt(0);
            currObj.SetMember("accountedFor", accountedFor);
            CategoryList.SetElement(i, currObj);
            Scaleform::GFx::Value currComponent;
            ComponentsEntryList.GetElement(i, &currComponent);
            currComponent.SetMember("accountedFor", accountedFor);
        }
    }
}
}   // namespace ns_ComponentCountVerifyFunc_ctor

// @f4 0x140b2f010  game/interface/menus/ExamineMenu.cpp:2849
namespace ns_RemoveUsedCountFunc_ctor {
namespace Scaleform {
namespace GFx {

class Value {
public:
    class ObjectInterface {
    public:
        class ArrVisitor {
        public:
            virtual ~ArrVisitor();
            virtual void Visit(unsigned int index, const Value& value) = 0;
        };

        void ObjectAddRef(Value* value, void* object);
    };

    enum ValueType { VTC_ManagedBit = 0x40 };
    union ValueUnion {
        void* pData;
    };

    Value(const Value& other)
        : pObjectInterface(0), Type(other.Type), mValue(other.mValue), DataAux(other.DataAux)
    {
        if (other.IsManagedValue()) {
            pObjectInterface = other.pObjectInterface;
            pObjectInterface->ObjectAddRef(this, mValue.pData);
        }
    }

private:
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    unsigned __int64 DataAux;
};

}
}

namespace {
using Scaleform::GFx::Value;

class RemoveUsedCountFunc : public Value::ObjectInterface::ArrVisitor {
public:
    RemoveUsedCountFunc(Value& arCategoryObject, Value& aEntryList, unsigned int auiFormID,
                        unsigned int auiCurrentlyProvided, int aiFilter);
    virtual ~RemoveUsedCountFunc();
    virtual void Visit(unsigned int index, const Value& value);

private:
    Value categoryObject;
    Value entryList;
    unsigned int formID;
    unsigned int currentlyProvided;
    int filter;
};

// src: PC_PDB_2019 0x140b2f010
RemoveUsedCountFunc::RemoveUsedCountFunc(Value& arCategoryObject, Value& aEntryList,
                                         unsigned int auiFormID, unsigned int auiCurrentlyProvided,
                                         int aiFilter)
    : categoryObject(arCategoryObject), entryList(aEntryList), formID(auiFormID),
      currentlyProvided(auiCurrentlyProvided), filter(aiFilter)
{
}
}
}   // namespace ns_RemoveUsedCountFunc_ctor

// @f4 0x140b2f4b0
namespace ns_ExamineMenu_FXExamineMenu_dtor {
void BSTValueEventSource_ShowingFeaturedItemVaultBoyEvent_dtor(void*);
void BSGFxShaderFXTarget_dtor(void*);

struct BSGFxShaderFXTarget
{
    uint8_t pad[0xb0];
    ~BSGFxShaderFXTarget()
    {
        BSGFxShaderFXTarget_dtor(this);
    }
};

struct FXExamineSubMenu : BSGFxShaderFXTarget
{
    BSGFxShaderFXTarget m_b0;
};

struct ShowingFeaturedItemVaultBoyEventSource
{
    uint8_t pad[0x18];
    ~ShowingFeaturedItemVaultBoyEventSource()
    {
        BSTValueEventSource_ShowingFeaturedItemVaultBoyEvent_dtor(this);
    }
};

struct FXExamineMenu : BSGFxShaderFXTarget
{
    FXExamineSubMenu InventoryBase_mc;
    BSGFxShaderFXTarget PerkPanel0_mc;
    BSGFxShaderFXTarget PerkPanel1_mc;
    BSGFxShaderFXTarget FeaturedItemVaultboy_mc;
    BSGFxShaderFXTarget ItemName_tf;
    BSGFxShaderFXTarget LegendaryItemDescription_tf;
    BSGFxShaderFXTarget InventoryBracketBase_mc;
    BSGFxShaderFXTarget ModSlotBracketBase_mc;
    BSGFxShaderFXTarget ModBracketBase_mc;
    BSGFxShaderFXTarget ItemCardList_mc;
    BSGFxShaderFXTarget CurrentModsBase_mc;
    uint8_t timers[0x28];
    ShowingFeaturedItemVaultBoyEventSource ShowingFeaturedItemVaultBoy;

    ~FXExamineMenu();
};

FXExamineMenu::~FXExamineMenu()
{
}
}   // namespace ns_ExamineMenu_FXExamineMenu_dtor

// @f4 0x140b2f8f0  game/interface/menus/ExamineMenu.cpp:660
namespace ns_MiscItemFinder_operator_call {
extern const char str_filterFlag[]; // filterFlag
using Scaleform::GFx::Movie;
using Scaleform::GFx::Value;

class BGSInventoryItem {
public:
  struct Stack {
    char referenceData[16];
    Stack *spNextStack;
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> extra;
    unsigned count;
  };
  TESForm *object;
  Stack *spStackData;

  struct SumCount {
    unsigned &count;
    bool operator()(const Stack &s) const {
      count += s.count;
      return true;
    }
  };
  template <class F> void ForEachStack(const F &f) const {
    bool keepGoing = true;
    for (const Stack *stack = spStackData; keepGoing && stack; stack = stack->spNextStack)
      keepGoing = f(*stack);
  }
  void sumCount(unsigned &count) const {
    SumCount sum = {count};
    ForEachStack(sum);
  }
};
class TESObjectMISC : public TESForm {
public:
  char componentsAndModel[0x138];
  void *componentData;
};
extern const BGSInventoryItem::Stack *BGSInventoryItem_GetStackAt(BGSInventoryItem const *, unsigned);
extern bool ExtraDataList_HasQuestObjectAlias(ExtraDataList const *);
extern unsigned BGSTypedFormValuePair_GetFormValue(void *, TESForm const *);
extern void Scaleform_GFx_Value_ObjectInterface_VisitElements(void *, void *, void *, unsigned, int);
extern bool Scaleform_GFx_Value_ObjectInterface_GetMember(void *, void *, const char *, Value *, bool);
extern void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void *, Value *, void *);
extern bool Scaleform_GFx_Value_ObjectInterface_SetMember(void *, void *, const char *, const Value &, bool);
extern bool Scaleform_GFx_Value_ObjectInterface_SetElement(void *, void *, unsigned, const Value &);
// This call passes a class name, an argument array and its size after the output value.
extern void Scaleform_GFx_Movie_CreateObject(Movie *, Value *, const char *, const Value *, unsigned);
extern const char *BGSInventoryItem_GetDisplayFullName_uint(BGSInventoryItem const *, unsigned);
extern void Scaleform_GFx_Movie_CreateArray(Movie *, Value *);
extern bool Scaleform_GFx_Value_ObjectInterface_PushBack(void *, void *, const Value &);
extern const void *FindFormFunc_vftable[];
extern const void *Scaleform_GFx_Value_ObjectInterface_ArrVisitor_vftable[];
static inline bool isManaged(const Value &v) {
  return ((static_cast<unsigned>(v.Type) >> 6) & 1) != 0;
}
static inline void release(Value &v) {
  if (isManaged(v)) {
    Scaleform_GFx_Value_ObjectInterface_ObjectRelease(v.pObjectInterface, &v, v.mValue.pData);
    v.pObjectInterface = 0;
  }
}
static inline void setUInt(Value &v, unsigned n) {
  release(v);
  v.Type = Value::VT_UInt;
  v.mValue.UIValue = n;
}
static inline bool isDisplay(const Value &v) {
  return (v.Type & Value::VTC_TypeMask) == Value::VT_DisplayObject;
}
static inline bool setMember(Value &v, const char *name, const Value &member) {
  return Scaleform_GFx_Value_ObjectInterface_SetMember(v.pObjectInterface, v.mValue.pData, name, member, isDisplay(v));
}
static inline bool getMember(Value &v, const char *name, Value &member) {
  return Scaleform_GFx_Value_ObjectInterface_GetMember(v.pObjectInterface, v.mValue.pData, name, &member, isDisplay(v));
}
struct ScopedValue : Value {
  ScopedValue() {
    pObjectInterface = 0;
    Type = VT_Undefined;
  }
  ScopedValue(unsigned n) {
    pObjectInterface = 0;
    Type = VT_UInt;
    mValue.UIValue = n;
  }
  ~ScopedValue() {
    release(*this);
    Type = VT_Undefined;
  }
};
struct ArrayVisitor {
  const void **vtable;
  ~ArrayVisitor() { vtable = Scaleform_GFx_Value_ObjectInterface_ArrVisitor_vftable; }
};
struct FindFormFunc : ArrayVisitor {
  ScopedValue result;
  TESForm *form;
  bool found;
  FindFormFunc(const BGSInventoryItem &item) : found(false) {
    vtable = FindFormFunc_vftable;
    form = item.object;
  }
};
namespace BSContainer {
enum ForEachResult { Stop, Continue };
}
namespace {
class MiscItemFinder {
public:
  BSTArray<void *, BSScrapArrayAllocator> outItems;
  TESForm *component;
  Value *outArray;
  Movie *movie;
  unsigned total, accountedFor;
  BSContainer::ForEachResult operator()(BGSInventoryItem const &arItem);
};
}
// src: PC_PDB_2019 0x140b2f8f0
BSContainer::ForEachResult MiscItemFinder::operator()(BGSInventoryItem const &arItem) {
  if (!arItem.object || ExtraDataList_HasQuestObjectAlias(BGSInventoryItem_GetStackAt(&arItem, 0)->extra.pPtr))
    return BSContainer::Continue;
  unsigned count = 0;
  TESObjectMISC *misc = arItem.object && arItem.object->cFormType == 35
                            ? static_cast<TESObjectMISC *>(arItem.object)
                            : 0;
  TESForm *ingredient = component && component->cFormType == 8 ? component : 0;
  if (misc && ingredient) {
    unsigned amount = BGSTypedFormValuePair_GetFormValue(misc->componentData, ingredient);
    if (amount) {
      arItem.sumCount(count);
      count *= amount;
    }
  } else if (arItem.object == component) {
    arItem.sumCount(count);
  }
  if (count) {
    ScopedValue obj;
    FindFormFunc find(arItem);
    Scaleform_GFx_Value_ObjectInterface_VisitElements(outArray->pObjectInterface, outArray->mValue.pData, &find, 0, -1);
    if (find.found) {
      ScopedValue tmpVal, tmpArray;
      getMember(find.result, str_filterFlag, tmpVal);
      setUInt(tmpVal, tmpVal.mValue.UIValue | (1u << total));
      setMember(find.result, str_filterFlag, tmpVal);
      getMember(find.result, "componentCountA", tmpArray);
      setUInt(tmpVal, count);
      Scaleform_GFx_Value_ObjectInterface_SetElement(tmpArray.pObjectInterface, tmpArray.mValue.pData, total, tmpVal);
      setMember(find.result, "usedCount", tmpVal);
      accountedFor += tmpVal.mValue.UIValue;
    } else {
      Scaleform_GFx_Movie_CreateObject(movie, &obj, 0, 0, 0);
      ScopedValue tmpVal, tmpArray;
      setUInt(tmpVal, arItem.object->GetFormID());
      setMember(obj, "formID", tmpVal);
      const char *name = BGSInventoryItem_GetDisplayFullName_uint(&arItem, 0);
      release(tmpVal);
      tmpVal.Type = Value::VT_String;
      tmpVal.mValue.pString = name;
      setMember(obj, "text", tmpVal);
      setUInt(tmpVal, BGSInventoryItem_GetStackAt(&arItem, 0)->count);
      setMember(obj, "invCount", tmpVal);
      accountedFor += count;
      setMember(obj, "usedCount", ScopedValue(count));
      setUInt(tmpVal, 1u << total);
      setMember(obj, str_filterFlag, tmpVal);
      setUInt(tmpVal, count);
      if (getMember(obj, "componentCountA", tmpArray)) {
        Scaleform_GFx_Value_ObjectInterface_SetElement(tmpArray.pObjectInterface, tmpArray.mValue.pData, total, tmpVal);
      } else {
        Scaleform_GFx_Movie_CreateArray(movie, &tmpArray);
        Scaleform_GFx_Value_ObjectInterface_SetElement(tmpArray.pObjectInterface, tmpArray.mValue.pData, total, tmpVal);
        setMember(obj, "componentCountA", tmpArray);
      }
      if (strlen(BGSInventoryItem_GetDisplayFullName_uint(&arItem, 0)))
        Scaleform_GFx_Value_ObjectInterface_PushBack(outArray->pObjectInterface, outArray->mValue.pData, obj);
    }
  }
  return BSContainer::Continue;
}
}   // namespace ns_MiscItemFinder_operator_call

// @f4 0x140b304c0  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_PropertyModInfo {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];


// The engine's string.  src: PC_PDB_2019 (BSStringT<char,-1,DynamicMemoryManagementPol>)
template <class T, int MaxLength, class Policy>
class BSStringT {
public:
    BSStringT(const BSStringT& aCopy) : pString(nullptr), sLen(0), sMaxLen(0) { Set(aCopy.c_str(), 0); }

    const T* c_str() const { return pString ? pString : ""; }
    bool Set(const T* apString, size_t aMaxLength);

    T* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

// src: PC_PDB_2019 (ExamineMenu)
class ExamineMenu {
public:
    // One line of a mod's property list.  src: PC_PDB_2019 ExamineMenu::PropertyModInfo
    struct PropertyModInfo {
        PropertyModInfo(const PropertyModInfo& other);

        BSString Label;
        BSString Value;
        int32_t iValue;
        float fValue;
        float fMultBy;
        bool bMult;
    };
};

// A pair of values.  src: PC_PDB_2019 BSTTuple
template <class T1, class T2>
struct BSTTuple {
    T1 First;
    T2 Second;
};

typedef BSTTuple<BSString, ExamineMenu::PropertyModInfo> Unknown_Item;

// The allocator of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
struct Unknown_Allocator {
    void* heap;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    Unknown_Allocator* allocator;
};

// A BSTArray<BSTTuple<BSString, ExamineMenu::PropertyModInfo>, BSScrapArrayAllocator>.  src: PC_PDB_2019 (BSTArray layout)
struct Unknown_Array {
    // Appends a copy of aValue; returns its index, or -1 when the array cannot grow.
    // src: PC_PDB_2019 0x140b304c0 (BSTArray<BSTTuple<BSStringT,ExamineMenu::PropertyModInfo>,BSScrapArrayAllocator>::Add)
    uint32_t BSTArray_Add_PropertyModInfo(const Unknown_Item& aValue);

    Unknown_Allocator allocator;
    BSTArrayBase base;
};

uint32_t Unknown_Array::BSTArray_Add_PropertyModInfo(const Unknown_Item& aValue)
{
    Unknown_Functor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    functor.allocator = &allocator;
    uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown_Item));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != 0xffffffff) {
        new (static_cast<Unknown_Item*>(allocator.data) + index) Unknown_Item(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_PropertyModInfo

// @f4 0x140b30820  bscore/BSTValueEvent.h:392
namespace ns_BSTValueEventSource_ShowingFeaturedItemVaultBoyEvent_ClearValue {
// Under the object's spin lock, clears the pending flag and runs the update helper.

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct Owner {
    uint64_t unk00;
    uint8_t unk08;
    bool pending;
    uint16_t unk0A;
    BSSpinLock lock;
};

void BSTValueEventSource_ShowingFeaturedItemVaultBoyEvent_BroadcastEvent(Owner* self);

struct Locker {
    Locker(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~Locker()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t next = count - 1;
            if (next == 0) {
                lock->owningThread = next;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, next, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }
    BSSpinLock* lock;
};

void BSTValueEventSource_ShowingFeaturedItemVaultBoyEvent_ClearValue(Owner* self)
{
    Locker locker(&self->lock);
    if (self->pending) {
        self->pending = false;
    }
    BSTValueEventSource_ShowingFeaturedItemVaultBoyEvent_BroadcastEvent(self);
}
}   // namespace ns_BSTValueEventSource_ShowingFeaturedItemVaultBoyEvent_ClearValue

// @f4 0x140b308a0  bsmenu/tmenufactory.h:49
namespace ns_TMenuFactory_ExamineMenu_g_pExamineMenuNameA_CreateMenu {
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
class ExamineMenu : public IMenu {
public:
    // ExamineMenu::ExamineMenu(UIMessage&)  // src: modding community (Buffout 4 PDB)
    ExamineMenu* ExamineMenu_ctor_UIMessage(UIMessage& message);
};

// src: modding community (Buffout 4 PDB)
extern char* g_pExamineMenuName;

// Makes the menu named MenuName.  src: modding community (Buffout 4 PDB)
template <class T, char** MenuName>
class TMenuFactory {
public:
    static IMenu* CreateMenu(UIMessage& message);
};

// Allocates and constructs a ExamineMenu.  src: modding community (Buffout 4 PDB)
template <>
IMenu* TMenuFactory<ExamineMenu, &g_pExamineMenuName>::CreateMenu(UIMessage& arMessage)
{
    MemoryContextScope context(66);
    void* memory = Scaleform_Memory_pGlobalHeap->Alloc(0x810);  // sizeof(ExamineMenu)
    if (memory) {
        return static_cast<ExamineMenu*>(memory)->ExamineMenu_ctor_UIMessage(arMessage);
    }
    return 0;
}
}   // namespace ns_TMenuFactory_ExamineMenu_g_pExamineMenuNameA_CreateMenu

// @f4 0x140b30f10  bscore/BSTValueEvent.h:437
namespace ns_BSTValueEventSource_ShowingFeaturedItemVaultBoyEvent_ProcessEvent {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct ValueEvent {
    uint8_t value;
    bool valid;

    ValueEvent() : valid(false) {}
    explicit ValueEvent(uint8_t a_value) : value(a_value), valid(true) {}
};

struct ValueSink {
    virtual ~ValueSink();
    virtual int ProcessEvent(const ValueEvent& event, void* source);
};

struct ValueSource {
    uint64_t unk00;
    uint8_t value;
    bool hasValue;
    BSSpinLock lock;
};

struct LockScope {
    BSSpinLock* lock;
    explicit LockScope(BSSpinLock* a_lock) : lock(a_lock) { BSSpinLock_Lock(lock, 0); }
    ~LockScope()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t next = count - 1;
            if (next == 0) {
                lock->owningThread = next;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, (long)next, (long)count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }
};

// Sends the source's current value (or an empty event when it has none) to one sink under the source's lock.
int BSTValueEventSource_ShowingFeaturedItemVaultBoyEvent_ProcessEvent(ValueSource* self, ValueSink** arEvent)
{
    LockScope guard(&self->lock);
    ValueSink* target = *arEvent;
    if (self->hasValue) {
        target->ProcessEvent(ValueEvent(self->value), 0);
    } else {
        target->ProcessEvent(ValueEvent(), 0);
    }
    return Continue;
}
}   // namespace ns_BSTValueEventSource_ShowingFeaturedItemVaultBoyEvent_ProcessEvent

// @f4 0x140b31640  bscore/BSTValueEvent.h:353
namespace ns_BSTValueEventSource_ShowingFeaturedItemVaultBoyEvent_SetValueIfDifferent {
struct LockedValue
{
    char field_0[8];
    uint8_t value;
    uint8_t hasValue;
    char field_a[2];
    BSSpinLock lock;
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t flags);
void BSTValueEventSource_ShowingFeaturedItemVaultBoyEvent_BroadcastEvent(LockedValue* object);

struct SpinLockGuard
{
    BSSpinLock* lock;

    SpinLockGuard(BSSpinLock* target) : lock(target)
    {
        BSSpinLock_Lock(lock, 0);
    }
    ~SpinLockGuard()
    {
        if (lock) {
            lock->Unlock();
        }
    }
};

inline bool Matches(const LockedValue* object, uint8_t hasValue, uint8_t newValue)
{
    return hasValue != 0 && object->value == newValue ? 1 : 0;
}

// Sets a cached byte under its lock; returns whether the value changed.
bool BSTValueEventSource_ShowingFeaturedItemVaultBoyEvent_SetValueIfDifferent(LockedValue* object, const uint8_t* arValue)
{
    SpinLockGuard guard(&object->lock);
    uint8_t hadValue = object->hasValue;
    bool changed = !Matches(object, hadValue, *arValue);
    if (changed) {
        object->value = *arValue;
        if (!hadValue)
            object->hasValue = 1;
        BSTValueEventSource_ShowingFeaturedItemVaultBoyEvent_BroadcastEvent(object);
    }
    return changed;
}
}   // namespace ns_BSTValueEventSource_ShowingFeaturedItemVaultBoyEvent_SetValueIfDifferent

// @f4 0x140b31f00  game/interface/menus/ExamineMenu.cpp:2852
namespace ns_RemoveUsedCountFunc_Visit {
namespace Scaleform {
namespace GFx {

class Value
{
public:
    enum ValueType
    {
        VT_Undefined = 0x00,
        VT_UInt = 0x04,
        VT_DisplayObject = 0x0a,
        VTC_ManagedBit = 0x40,
        VTC_TypeMask = 0x8f
    };

    class ObjectInterface
    {
    public:
        bool GetMember(void* pdata, const char* name, Value* pval, bool isdobj) const;
        bool SetMember(void* pdata, const char* name, const Value& value, bool isdobj);
        bool GetElement(void* pdata, unsigned int idx, Value* pval) const;
        void ObjectRelease(Value* val, void* pobj);
    };

    Value() : pObjectInterface(NULL), Type(VT_Undefined) {}
    ~Value()
    {
        if (IsManagedValue())
            ReleaseManagedValue();
        Type = VT_Undefined;
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    unsigned int GetUInt() const { return mValue.UIValue; }
    void SetUInt(unsigned int v)
    {
        if (IsManagedValue())
            ReleaseManagedValue();
        Type = VT_UInt;
        mValue.UIValue = v;
    }
    bool GetMember(const char* name, Value* pval) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, pval, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& val)
    {
        return pObjectInterface->SetMember(mValue.pData, name, val, IsDisplayObject());
    }
    bool GetElement(unsigned int idx, Value* pval) const
    {
        return pObjectInterface->GetElement(mValue.pData, idx, pval);
    }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = NULL;
    }

    union ValueUnion
    {
        double NValue;
        int IValue;
        unsigned int UIValue;
        const char* pString;
        void* pData;
        bool BValue;
    };

    ObjectInterface* pObjectInterface;  // +0x00
    ValueType Type;                     // +0x08
    ValueUnion mValue;                  // +0x10
    size_t DataAux;                     // +0x18
};

}  // namespace GFx
}  // namespace Scaleform

// The menu-side state the entries are counted against.
struct RemoveUsedCountFunc
{
    uint8_t pad00[8];
    Scaleform::GFx::Value Root;      // +0x08
    Scaleform::GFx::Value ItemList;  // +0x28
    uint8_t pad48[4];
    uint32_t uiCurrentlyProvided;         // +0x4c
    uint32_t iFilter;           // +0x50
    void Visit(unsigned int index, Scaleform::GFx::Value* entry);
};

void RemoveUsedCountFunc::Visit(unsigned int uiIndex, Scaleform::GFx::Value* val)
{
    Scaleform::GFx::Value filter;
    if (val->GetMember("filterFlag", &filter) && (iFilter & filter.GetUInt()))
    {
        Scaleform::GFx::Value invCount;
        Scaleform::GFx::Value usedCount;
        Scaleform::GFx::Value accountedFor;
        Scaleform::GFx::Value currElement;
        ItemList.GetElement(uiIndex, &currElement);
        val->GetMember("invCount", &invCount);
        val->GetMember("usedCount", &usedCount);
        invCount.SetUInt(invCount.GetUInt() + usedCount.GetUInt());
        usedCount.SetUInt(0);
        Root.GetMember("accountedFor", &accountedFor);
        accountedFor.SetUInt(accountedFor.GetUInt() - uiCurrentlyProvided);
        currElement.SetMember("usedCount", usedCount);
        currElement.SetMember("invCount", invCount);
        Root.SetMember("accountedFor", accountedFor);
    }
}
}   // namespace ns_RemoveUsedCountFunc_Visit

// @f4 0x140b32230  game/interface/menus/ExamineMenu.cpp:426
namespace ns_ApplyChangesFunctor_WriteDataImpl {
class TESBoundObject;
class BGSAttachParentArray;

namespace BGSMod { namespace Attachment {
class Mod {
public:
    static unsigned char CalculateRankForPlayerMadeMod(const TESBoundObject&, const Mod&);
};
} }

extern char MemoryManager_Instance_cbuffer[];       // cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence; // uiinitFence

class MemoryManager {
public:
    static MemoryManager& GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
    void* Allocate(size_t, unsigned int, bool);
protected:
    static void UpdateInitState(char*, unsigned int*);
};

class BSExtraData {
public:
    virtual ~BSExtraData();
    explicit BSExtraData(unsigned char type) : pNext(0), uiUnknown10(0), cType(type) {}
    // Field names below are guesses (only their offsets are known).
    BSExtraData* pNext;
    unsigned short uiUnknown10; // meaning unknown
    unsigned char cType;
};

class BGSObjectInstanceExtra : public BSExtraData {
public:
    virtual ~BGSObjectInstanceExtra();
    BGSObjectInstanceExtra() : BSExtraData(0x35), pModData(0) {}
    static void* operator new(size_t size) {
        return MemoryManager::GetSingleton().Allocate(size, 0, false);
    }
    unsigned RemoveMod(const BGSMod::Attachment::Mod*, unsigned char);
    void AddMod(const BGSMod::Attachment::Mod&, unsigned char, unsigned char, bool);
    unsigned RemoveInvalidMods(const BGSAttachParentArray*);

    void* pModData; // inferred from mod operations
    unsigned short usItemIndex; // inferred from GetItem
};

class BaseExtraList {
public:
    BSExtraData* AddExtra(BSExtraData*);
    bool RemoveExtra(unsigned char);
    // Field names below are guesses (only their offsets are known).
    BSExtraData* pHead;
    BSExtraData** ppTail;
    unsigned char* pPresenceBits;
};




class ExtraDataList : public BSIntrusiveRefCounted {
public:
    void RemoveExtra(unsigned char type) {
        BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> guard(lock);
        list.RemoveExtra(type);
    }
    void AddExtra(BSExtraData* extra) {
        BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> guard(lock);
        list.AddExtra(extra);
    }
    TBO_InstanceData* CreateInstanceData(TESBoundObject*, bool);
    void SetFavorite(char);
    BaseExtraList list;
    BSReadWriteLock lock;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy>
class BSTSmartPointer {
public:
    T* ptr;
};

class BGSInventoryItem {
public:
    class Stack : public BSIntrusiveRefCounted {
    public:
        virtual ~Stack();
        BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> spNextStack;
        BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtra;
        unsigned int uiCount;
        unsigned short usFlags;
        bool HasFlag5() const { return (usFlags >> 5) & 1; }
    };
    class StackDataWriteFunctor {
    public:
        virtual void WriteDataImpl(TESBoundObject&, Stack&) = 0;
        unsigned short uiUnknown08; // meaning unknown
    };
};

// TESForm::GetFormComponent
BGSAttachParentArray* TESForm_GetFormComponent_2(TESBoundObject*, unsigned int);

namespace {
class ApplyChangesFunctor : public BGSInventoryItem::StackDataWriteFunctor {
public:
    virtual void WriteDataImpl(TESBoundObject&, BGSInventoryItem::Stack& arStack);
    // Field roles inferred from the constructor and WriteDataImpl.
    BGSObjectInstanceExtra* pInstanceExtra;
    TESBoundObject* pObject;
    const BGSMod::Attachment::Mod* pMod;
    unsigned char cRank;
    bool bRemoveMod;
    bool bCheckStackFlags;
    char cFavorite;
};
}

// src: PC_PDB_2019 0x140b32230
void ApplyChangesFunctor::WriteDataImpl(TESBoundObject&, BGSInventoryItem::Stack& arStack)
{
    if (bCheckStackFlags && arStack.HasFlag5())
        return;

    ExtraDataList* extra = arStack.spExtra.ptr;
    extra->RemoveExtra(0x35);
    extra->RemoveExtra(0xBA);

    if (!pInstanceExtra)
        pInstanceExtra = new BGSObjectInstanceExtra;
    if (pMod) {
        unsigned char rank = cRank;
        if (!rank)
            rank = BGSMod::Attachment::Mod::CalculateRankForPlayerMadeMod(*pObject, *pMod);
        if (bRemoveMod)
            pInstanceExtra->RemoveMod(pMod, 0xFF);
        else
            pInstanceExtra->AddMod(*pMod, 0, rank, true);
    }

    pInstanceExtra->RemoveInvalidMods(TESForm_GetFormComponent_2(pObject, 'APPA'));
    extra->AddExtra(pInstanceExtra);
    extra->CreateInstanceData(pObject, true);
    if (cFavorite != -2)
        extra->SetFavorite(cFavorite);
}
}   // namespace ns_ApplyChangesFunctor_WriteDataImpl

// @f4 0x142a83810  game/interface/menus/ExamineMenu.cpp:96
namespace ns_init_bShowAllModRanks {
// src: PC_PDB_2019 0x142a83810: bShowAllModRanks. One definition, two functions: its dynamic initializer 0x142a83810 and its atexit
// destructor 0x142bcc080.
SettingT<INISettingCollection> bShowAllModRanks("bShowAllModRanks:Interface", false);
}   // namespace ns_init_bShowAllModRanks

// @f4 0x142a83ba0  game/interface/menus/ExamineMenu.cpp:102
// src: PC_PDB_2019 0x142a83ba0: fInspectModeThumbstickToPanSpeed. One definition, two functions: its dynamic initializer 0x142a83ba0 and its atexit
// destructor 0x142bcc280.
SettingT<INISettingCollection> fInspectModeThumbstickToPanSpeed("fInspectModeThumbstickToPanSpeed:Interface", 0.5f);

// @f4 0x142bcc080
namespace ns_atexit_bShowAllModRanks {
// src: PC_PDB_2019 0x142a83810: bShowAllModRanks. One definition, two functions: its dynamic initializer 0x142a83810 and its atexit
// destructor 0x142bcc080.
SettingT<INISettingCollection> bShowAllModRanks("bShowAllModRanks:Interface", false);
}   // namespace ns_atexit_bShowAllModRanks

// @f4 0x142bcc0c0
// src: PC_PDB_2019 0x142a83890: fInspect3DScreenPositionX. One definition, two functions: its dynamic initializer 0x142a83890 and its atexit
// destructor 0x142bcc0c0.
SettingT<INISettingCollection> fInspect3DScreenPositionX("fInspect3DScreenPositionX:Interface", 0.5f);

// @f4 0x142bcc100
// src: PC_PDB_2019 0x142a83900: fInspect3DScreenPositionY. One definition, two functions: its dynamic initializer 0x142a83900 and its atexit
// destructor 0x142bcc100.
SettingT<INISettingCollection> fInspect3DScreenPositionY("fInspect3DScreenPositionY:Interface", 0.5f);

// @f4 0x142bcc140
// src: PC_PDB_2019 0x142a83970: fInspectItemScreenScale. One definition, two functions: its dynamic initializer 0x142a83970 and its atexit
// destructor 0x142bcc140.
SettingT<INISettingCollection> fInspectItemScreenScale("fInspectItemScreenScale:Interface", 1.5f);

// @f4 0x142bcc180
// src: PC_PDB_2019 0x142a839e0: fInspectModeMaxZoomDistance. One definition, two functions: its dynamic initializer 0x142a839e0 and its atexit
// destructor 0x142bcc180.
SettingT<INISettingCollection> fInspectModeMaxZoomDistance("fInspectModeMaxZoomDistance:Interface", 42.5f);

// @f4 0x142bcc1c0
// src: PC_PDB_2019 0x142a83a50: fInspectModeMinZoomDistance. One definition, two functions: its dynamic initializer 0x142a83a50 and its atexit
// destructor 0x142bcc1c0.
SettingT<INISettingCollection> fInspectModeMinZoomDistance("fInspectModeMinZoomDistance:Interface", -42.5f);

// @f4 0x142bcc200
// src: PC_PDB_2019 0x142a83ac0: fInspectModePCControlsZoomMultiplier. One definition, two functions: its dynamic initializer 0x142a83ac0 and its atexit
// destructor 0x142bcc200.
SettingT<INISettingCollection> fInspectModePCControlsZoomMultiplier("fInspectModePCControlsZoomMultiplier:Interface", 3.0f);

// @f4 0x142bcc240
// src: PC_PDB_2019 0x142a83b30: fInspectModeThumbstickAxisMin. One definition, two functions: its dynamic initializer 0x142a83b30 and its atexit
// destructor 0x142bcc240.
SettingT<INISettingCollection> fInspectModeThumbstickAxisMin("fInspectModeThumbstickAxisMin:Interface", 0.35f);

// @f4 0x142bcc280
namespace ns_atexit_fInspectModeThumbstickToPanSpeed {
// src: PC_PDB_2019 0x142a83ba0: fInspectModeThumbstickToPanSpeed. One definition, two functions: its dynamic initializer 0x142a83ba0 and its atexit
// destructor 0x142bcc280.
SettingT<INISettingCollection> fInspectModeThumbstickToPanSpeed("fInspectModeThumbstickToPanSpeed:Interface", 0.5f);
}   // namespace ns_atexit_fInspectModeThumbstickToPanSpeed

// @f4 0x142bcc2c0
// src: PC_PDB_2019 0x142a83c10: fInspectModeTriggerRepeatRate. One definition, two functions: its dynamic initializer 0x142a83c10 and its atexit
// destructor 0x142bcc2c0.
SettingT<INISettingCollection> fInspectModeTriggerRepeatRate("fInspectModeTriggerRepeatRate:Interface", 0.016666f);

// @f4 0x142bcc300
// src: PC_PDB_2019 0x142a83c80: fInspectModeZoomDelta. One definition, two functions: its dynamic initializer 0x142a83c80 and its atexit
// destructor 0x142bcc300.
SettingT<INISettingCollection> fInspectModeZoomDelta("fInspectModeZoomDelta:Interface", 20.0f);
