// Functions of game/interface/menus/WorkshopMenu in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiMatrix3.h"
#include "BSIntrusiveRefCounted.h"
#include "NiPoint2.h"
#include "BSReadWriteLock.h"
#include "BSTArray.h"
#include "BSTEventSink.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <memory>
#include <stdlib.h>
#include <new>
#include "NiPointer.h"
#include <xmmintrin.h>
#include "Setting.h"
#include "TESForm.h"
#include <string.h>
#include "BSFixedString.h"
#include "BSScrapArray.h"
#include <algorithm>
#include <type_traits>
#include "shared/IMenu.h"
#include "shared/NiQuaternion.h"
#include "shared/BSGFxShaderFXTarget.h"
#include "shared/BSInputEventUser.h"
#include "shared/HandleManager.h"
#include "Actor.h"
#include "BSPointerHandle.h"
#include "BSTEventSource.h"
#include "shared/BSTIteratorBase.h"
#include "shared/BSTArrayIterator.h"
#include "BSExtraData.h"
#include "shared/Visitor.h"
#include "NiAVObject.h"
#include "TESObjectREFR.h"
#include "types/BSInputEnableLayer.h"
#include "types/BSAnimationGraphManager.h"
#include "types/BGSInventoryItem.h"
#include "types/BGSLocation.h"
#include "types/BGSKeyword.h"
#include "types/EaseOutInterpolator.h"
#include "types/BGSConstructibleObject.h"
#include "shared/SWFToCodeFunctionHandler.h"
#include "types/InputEvent.h"
#include "types/UserEventEnabledEvent.h"
#include "types/BGSPerk.h"
#include "types/BaseExtraList.h"
#include "types/BSFixedStringCS.h"
#include "types/TESFullName.h"
#include "types/TESDescription.h"
#include "types/TESIcon.h"
#include "types/TESConditionItem.h"
#include "types/BGSSoundDescriptorForm.h"
#include "types/BGSListForm.h"

// @f4 0x140bede90  game/interface/menus/WorkshopMenu.cpp:384
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_WorkshopMenu_ctor {
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS

class UIMessage;
class HUDModeType;
struct BSTSmartPointerIntrusiveRefCount;
enum UI_MESSAGE_TYPE { UMT_HIDE = 3 };
enum HUDColorTypes { HCT_BUTTON_BAR = 2 };

// src: PC_PDB_2019 BSFixedString
class BSFixedString
{
public:
    BSFixedString(const char* apString);
    BSFixedString(const BSFixedString& arOther);
    ~BSFixedString();

    const char* pData;
};

// An empty path for shader data without a texture.
inline const BSFixedString& BSShaderDataEmptyPath()
{
    static BSFixedString empty("");
    return empty;
}

// src: PC_PDB_2019 BSReadWriteLock (bscore/bsreadwritelock.h; the lock word is volatile there)
class BSReadWriteLock
{
public:
    BSReadWriteLock();

    unsigned int uiWriterThread;     // 0x0
    volatile unsigned int uiLock;    // 0x4
};

class BSTAlignedHeapArrayAllocatorBase
{
public:
    BSTAlignedHeapArrayAllocatorBase();

    void* pBuffer;              // 0x0
    unsigned int iAllocSize;    // 0x8
};

template <class T, class TAllocator>
class BSTArray : public TAllocator, public BSTArrayBase
{
public:
    BSTArray() { }
    explicit BSTArray(uint32_t auiReserve)
    {
        InitialReserve(BSTArrayAllocatorFunctor<TAllocator>(this), auiReserve, sizeof(T));
    }

    template <class A1, class A2, class A3>
    void Emplace(A1 a1, A2 a2, A3 a3)
    {
        BSTArrayAllocatorFunctor<TAllocator> kFunctor(this);
        uint32_t uiIndex = AddUninitialized(kFunctor, this->capacity, sizeof(T));
        if (uiIndex != 0xFFFFFFFF)
            new (static_cast<T*>(this->data) + uiIndex) T(a1, a2, a3);
    }

    void Add(const T& arItem)
    {
        BSTArrayAllocatorFunctor<TAllocator> kFunctor(this);
        uint32_t uiIndex = AddUninitialized(kFunctor, this->capacity, sizeof(T));
        if (uiIndex != 0xFFFFFFFF)
            new (static_cast<T*>(this->data) + uiIndex) T(arItem);
    }
};

// Reference counted on the object itself.
template <class T, class TPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) { }
    BSTSmartPointer& operator=(T* apObject)
    {
        T* pOld = pObject;
        if (apObject != pOld)
        {
            if (apObject)
                _InterlockedIncrement(&apObject->iRefCount);
            pObject = apObject;
            if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
                delete pOld;
        }
        return *this;
    }

    T* pObject;
};

namespace Scaleform
{
template <class T>
class Ptr
{
public:
    T* pObject;
};

namespace GFx
{
class Movie
{
public:
    enum ScaleModeType { SM_ExactFit = 2 };
};

class Value
{
public:
    class ObjectInterface
    {
    public:
        bool SetMember(void* apData, const char* apName, const Value& arValue, bool abDisplayObject);
        void ObjectRelease(Value* apValue, void* apData);
    };

    Value(const char* apString) : pObjectInterface(0), uiType(6) { mValue.pString = apString; }
    Value(unsigned int auiValue) : pObjectInterface(0), uiType(4) { mValue.uiNumber = auiValue; }
    ~Value()
    {
        if (IsManaged())
            pObjectInterface->ObjectRelease(this, mValue.pData);
    }

    bool IsManaged() const { return (static_cast<unsigned char>(uiType >> 6) & 1) != 0; }
    bool IsDisplayObject() const { return (uiType & 0x8F) == 10; }
    bool SetMember(const char* apName, const Value& arValue)
    {
        return pObjectInterface->SetMember(mValue.pData, apName, arValue, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;    // 0x00
    unsigned int uiType;                  // 0x08
    union
    {
        void* pData;
        const char* pString;
        unsigned int uiNumber;
    } mValue;                             // 0x10
    void* pDataAux;                       // 0x18
};
}
}

class UserEventEnabledEvent;
struct PickRefUpdateEvent;
namespace Workshop
{
struct BuildableAreaEvent;
struct PlacementStatusEvent;
}

class SWFToCodeFunctionHandler
{
public:
    virtual ~SWFToCodeFunctionHandler();

    void* pCodeObject;
};


class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser
{
public:
    void SetMenuCanBeVisible(bool abVisible);
    void SetFlags(unsigned int auiFlags) { uiMenuFlags |= auiFlags; }

protected:
    IMenu();

public:
    Scaleform::GFx::Value MenuObj;                       // 0x20
    Scaleform::Ptr<Scaleform::GFx::Movie> spMovie;       // 0x40
    BSFixedString CustomRendererName;                    // 0x48
    BSFixedString MenuName;                              // 0x50
    unsigned int uiMenuFlags;                            // 0x58
    unsigned int uiAdvanceWithoutRenderCount;            // 0x5C
    bool bPassesTopMenuTest;                             // 0x60
    bool bMenuCanBeVisible;                              // 0x61
    bool bHasQuadsForCustomRenderer;                     // 0x62
    bool bHasDoneFirstAdvanceMovie;                      // 0x63
    unsigned int uiDepthPriority;                        // 0x64
    int eInputContext;                                   // 0x68
};

class BSGFxShaderFXTarget;
class ButtonHintBar;
class GameMenuBase : public IMenu
{
protected:
    GameMenuBase();
    void SetUpButtonBar(BSGFxShaderFXTarget& arParent, const char* apName, HUDColorTypes aeColor);

    BSTArray<BSGFxShaderFXTarget*, BSTArrayHeapAllocator> ShaderFXObjectsA;    // 0x70
    BSGFxShaderFXTarget* pFilterHolder;                                                       // 0x88
    ButtonHintBar* pButtonHintBar;                                                      // 0x90
    uint64_t uiCachedColorFXInfosA[3];                                         // 0x98
    uint64_t uiCachedBackgroundFXInfosA[3];                                    // 0xB0
    uint64_t uiCachedQuadsLock;                                                // 0xC8
    uint64_t uiMenuHUDMode[2];                                                 // 0xD0
};

class BSScaleformManager
{
public:
    bool LoadMovie(IMenu& arMenu, Scaleform::Ptr<Scaleform::GFx::Movie>& arspMovie, const char* apFile, const char* apRoot,
        Scaleform::GFx::Movie::ScaleModeType aeScaleMode, float afBackgroundAlpha);
};

class Inventory3DManager
{
public:
    Inventory3DManager();
    void Begin3D();

    uint64_t uiState[40];
};

class TESForm
{
public:
    virtual ~TESForm();
    void SetTemporary();

    uint64_t uiFormState[3];    // 0x08
};

class BGSListForm : public TESForm
{
public:
    BGSListForm();
    void AddScriptAddedForm(TESForm* apForm);

    uint64_t uiList[5];    // 0x20
};

// Counts references in the low bits of a word it shares with the handle index.
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long iRefCount;    // 0x08
};

class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(&iRefCount); }
    unsigned int GetHandleIndex() const { return static_cast<unsigned int>(iRefCount) >> 11; }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&iRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) { }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* m_pObject;
};

// A value easing from its start to its target.
struct GlassInterpolator
{
    GlassInterpolator() : fElapsed(0.0f), fDuration(0.0f), bFinished(true) { }

    float fStart;        // 0x00
    float fTarget;       // 0x04
    float fCurrent;      // 0x08
    float fElapsed;      // 0x0C
    float fDuration;     // 0x10
    bool bFinished;      // 0x14
};

class SimpleAnimationGraphManagerLoadingTask;
class WorkshopMenuGeometry
{
public:
    WorkshopMenuGeometry();
    virtual ~WorkshopMenuGeometry();
    static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    BSAnimationGraphManager* pGeometry;             // 0x08
    SimpleAnimationGraphManagerLoadingTask* pOwner;                // 0x10
    volatile long iRefCount;     // 0x18
    uint64_t uiData[2];          // 0x20
};

struct DisplayItem
{
    uint64_t uiData[12];
};

class WorkshopMenu : public GameMenuBase,
    public BSTEventSink<UserEventEnabledEvent>,
    public BSTEventSink<Workshop::BuildableAreaEvent>,
    public BSTEventSink<PickRefUpdateEvent>,
    public BSTEventSink<Workshop::PlacementStatusEvent>
{
public:
    class FXWorkshopMenu
    {
    public:
        ~FXWorkshopMenu();
    };

    WorkshopMenu(const UIMessage& arMessage);

    void CheckAndSetItemForPlacement();
    void UpdateButtonText();
    void UpdateDisplayName();

protected:
    void LoadDisplay3D(bool abReset, bool abForce);
    void UpdateRequirements(bool abForce);

    BSTArray<NiPoint3, BSTArrayHeapAllocator> Item3DPositions[4];                       // 0x100
    BSTArray<DisplayItem, BSTArrayHeapAllocator> DisplayItemModelsA;                    // 0x160
    BSTArray<uint64_t, BSTAlignedHeapArrayAllocatorBase> IconBG_CachedColorFXInfosA;       // 0x178
    BSTArray<uint64_t, BSTAlignedHeapArrayAllocatorBase> IconBG_CachedBackgroundFXInfosA;  // 0x190
    BSReadWriteLock IconBG_CachedQuadsLock;                                             // 0x1A8
    Inventory3DManager _3DModelManager;                                                 // 0x1B0
    BSTArray<uint64_t, BSTArrayHeapAllocator> spLoadTaskA;                              // 0x2F0
    GlassInterpolator UpDownGlassAnimationInterpolator;                                 // 0x308
    GlassInterpolator LeftRightGlassAnimationInterpolator[4];                           // 0x320
    BSTSmartPointer<WorkshopMenuGeometry, BSTSmartPointerIntrusiveRefCount> spDisplayGeometry;  // 0x380
    BSFixedString DPadInput;                                                            // 0x388
    BGSListForm IncludeList;                                                            // 0x390
    BGSListForm ExcludeList;                                                            // 0x3D8
    double LastBudget;                                                                  // 0x420
    unsigned short uiTopMenuCount;                                                      // 0x428
    bool bInputAdjustMode;                                                              // 0x42A
    bool bVerticalAdjustment;                                                           // 0x42B
    bool bDisableAdjustOnThumbEvent;                                                    // 0x42C
    bool bInitialized;                                                                  // 0x42D
    bool bInEditMode;                                                                   // 0x42E
    bool bElectricalDevice;                                                             // 0x42F
    bool bUseMovementAsDirectional;                                                     // 0x430
    bool bMotionBlurActive;                                                             // 0x431
    bool bExitDebounce;                                                                 // 0x432
    std::unique_ptr<FXWorkshopMenu> pWorkshopMenuBase;                                                  // 0x438
};
static_assert(sizeof(WorkshopMenu) == 0x440, "WorkshopMenu");

template <int tiIndexBits, int tiAgeBits>
class BSUntypedPointerHandle
{
public:
    unsigned int uiBits;
};


class HandleManager;

// One slot of the handle table: the age and in-use bits of its handle, and the object.
struct HandleEntry
{
    enum { INDEX_MASK = 0x1FFFFF, AGE_MASK = 0x3E00000, IN_USE = 0x4000000 };

    unsigned int uiBits;             // 0x0
    BSHandleRefObject* pObject;      // 0x8
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class TManager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arspObject)
    {
        const unsigned int uiBits = arHandle.uiBits;
        if (uiBits != 0)
        {
            const unsigned int uiIndex = uiBits & HandleEntry::INDEX_MASK;
            const unsigned int uiAge = uiBits & HandleEntry::AGE_MASK;
            const HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            arspObject = static_cast<T*>(rEntry.pObject);
            if (!(rEntry.uiBits & HandleEntry::IN_USE) || (rEntry.uiBits & HandleEntry::AGE_MASK) != uiAge
                || arspObject.m_pObject->GetHandleIndex() != uiIndex)
            {
                arHandle.uiBits = 0;
                arspObject = 0;
            }
        }
        else
        {
            arspObject = 0;
        }
        return arspObject.m_pObject != 0;
    }
};

template <class TEvent>
class BSTEventSource
{
public:
    void RegisterSink(BSTEventSink<TEvent>* apSink);

    uint64_t uiState;
};


class PlayerCharacter
{
public:
    Actor* GetActorDoingPlayerCommand();

    uint64_t uiActorState[186];                              // 0x000
    BSTEventSource<PickRefUpdateEvent> kPickRefEvents;       // 0x5D0
};

class BSInputEnableManager
{
public:
    void RegisterForUserEventEnabled(BSTEventSink<UserEventEnabledEvent>* apSink);
    bool AllocateNewLayer(BSTSmartPointer<BSInputEnableLayer, BSTSmartPointerIntrusiveRefCount>& arspLayer, const char* apName);
};

class UIMessageQueue
{
public:
    void AddMessage(const BSFixedString& arMenu, UI_MESSAGE_TYPE aeType);
};

// The image space effect the menu turns off while it is open.
class ImageSpaceEffect
{
public:
    virtual void Reserved0();
    virtual void Render();
    virtual void Dispatch();
    virtual void Setup();
    virtual void Shutdown();
    virtual void BorrowTextures();
    virtual void ReturnTextures();
    virtual void UpdateComputeShaderParam();
    virtual bool IsActive();

    bool bIsActive;    // 0x08
};

struct ImageSpaceEffects
{
    void* pEffects[10];
    ImageSpaceEffect* pMotionBlur;    // 0x50
};

struct ImageSpaceManager
{
    void* pState[3];
    ImageSpaceEffects* pEffects;    // 0x18
};

namespace HUDMode { const HUDModeType& QWorkshopMode(); }
namespace InterfaceStrings { const BSFixedString& QPromptMenu(); }
namespace UIUtils { void PlayMenuSound(const char* apSound); }

void SendHUDMessage_PushHudMode(const HUDModeType& arMode);
void Workshop_RegisterForBuildableAreaEvent(BSTEventSink<Workshop::BuildableAreaEvent>* apSink);
void Workshop_RegisterForPickRefChangeEvent(BSTEventSink<PickRefUpdateEvent>* apSink);
void Workshop_RegisterForPlacementStatusEvent(BSTEventSink<Workshop::PlacementStatusEvent>* apSink);
void BSGFxObject_make_unique_ptr_WorkshopMenu(std::unique_ptr<WorkshopMenu::FXWorkshopMenu>& arpObject, Scaleform::GFx::Value& arValue);

extern BSScaleformManager* BSTSingletonSDMBase_pinstanceS_BSScaleformManager;
extern const char* sLanguage_uValue_str;
extern PlayerCharacter* pPlayer_2;
extern bool Workshop_bMenuModeFlag;
extern UIMessageQueue* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
extern ImageSpaceManager* ImageSpaceManager_pInstance;
extern BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > Workshop_hCurrentWorkshop;
extern BSInputEnableManager* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;
extern bool LastHappinessBarData_firstTime;
extern BSTSmartPointer<BSInputEnableLayer, BSTSmartPointerIntrusiveRefCount> nsWorkshopMenu_spInputLayer;
extern TESForm* MapMarkerRaider_DO_pForm;

// src: PC_PDB_2019 0x140bede90
WorkshopMenu::WorkshopMenu(const UIMessage& arMessage)
    : DisplayItemModelsA(23)
    , DPadInput(BSShaderDataEmptyPath())
    , LastBudget(0.0)
    , uiTopMenuCount(0)
    , bInputAdjustMode(false)
    , bVerticalAdjustment(false)
    , bDisableAdjustOnThumbEvent(false)
    , bInitialized(false)
    , bInEditMode(false)
    , bElectricalDevice(false)
    , bUseMovementAsDirectional(false)
    , bMotionBlurActive(false)
    , bExitDebounce(false)
{
    SetFlags(0x8100);
    SetMenuCanBeVisible(bInitialized);
    BSTSingletonSDMBase_pinstanceS_BSScaleformManager->LoadMovie(*this, spMovie, "Workshop", "root1.WorkshopBase_mc", Scaleform::GFx::Movie::SM_ExactFit, 0.0f);
    _3DModelManager.Begin3D();
    eInputContext = 16;

    Item3DPositions[0].Emplace(115.0f, 990.0f, 250.0f);
    Item3DPositions[0].Emplace(285.0f, 990.0f, 250.0f);
    Item3DPositions[0].Emplace(455.0f, 990.0f, 250.0f);
    Item3DPositions[0].Emplace(625.0f, 990.0f, 250.0f);
    Item3DPositions[0].Emplace(795.0f, 990.0f, 250.0f);
    Item3DPositions[0].Emplace(960.0f, 990.0f, 250.0f);
    Item3DPositions[0].Emplace(1125.0f, 990.0f, 250.0f);
    Item3DPositions[0].Emplace(1295.0f, 990.0f, 250.0f);
    Item3DPositions[0].Emplace(1465.0f, 990.0f, 250.0f);
    Item3DPositions[0].Emplace(1670.0f, 990.0f, 250.0f);
    Item3DPositions[1].Emplace(115.0f, 895.0f, 4000.0f);
    Item3DPositions[1].Emplace(285.0f, 895.0f, 4000.0f);
    Item3DPositions[1].Emplace(455.0f, 895.0f, 4000.0f);
    Item3DPositions[1].Emplace(625.0f, 895.0f, 4000.0f);
    Item3DPositions[1].Emplace(795.0f, 895.0f, 4000.0f);
    Item3DPositions[1].Emplace(962.0f, 895.0f, 4000.0f);
    Item3DPositions[1].Emplace(1130.0f, 895.0f, 4000.0f);
    Item3DPositions[1].Emplace(1295.0f, 895.0f, 4000.0f);
    Item3DPositions[1].Emplace(1465.0f, 895.0f, 4000.0f);
    Item3DPositions[1].Emplace(1630.0f, 895.0f, 4000.0f);
    Item3DPositions[2].Emplace(115.0f, 725.0f, 4000.0f);
    Item3DPositions[2].Emplace(285.0f, 725.0f, 4000.0f);
    Item3DPositions[2].Emplace(455.0f, 725.0f, 4000.0f);
    Item3DPositions[2].Emplace(625.0f, 725.0f, 4000.0f);
    Item3DPositions[2].Emplace(795.0f, 725.0f, 4000.0f);
    Item3DPositions[2].Emplace(962.0f, 725.0f, 4000.0f);
    Item3DPositions[2].Emplace(1130.0f, 725.0f, 4000.0f);
    Item3DPositions[2].Emplace(1295.0f, 725.0f, 4000.0f);
    Item3DPositions[2].Emplace(1465.0f, 725.0f, 4000.0f);
    Item3DPositions[2].Emplace(1630.0f, 725.0f, 4000.0f);
    Item3DPositions[2].Emplace(1835.0f, 725.0f, 4000.0f);
    Item3DPositions[3].Emplace(115.0f, 480.0f, 4000.0f);
    Item3DPositions[3].Emplace(285.0f, 480.0f, 4000.0f);
    Item3DPositions[3].Emplace(455.0f, 480.0f, 4000.0f);
    Item3DPositions[3].Emplace(625.0f, 480.0f, 4000.0f);
    Item3DPositions[3].Emplace(795.0f, 480.0f, 4000.0f);
    Item3DPositions[3].Emplace(960.0f, 480.0f, 4000.0f);
    Item3DPositions[3].Emplace(1125.0f, 480.0f, 4000.0f);
    Item3DPositions[3].Emplace(1295.0f, 480.0f, 4000.0f);
    Item3DPositions[3].Emplace(1465.0f, 480.0f, 4000.0f);
    Item3DPositions[3].Emplace(1630.0f, 480.0f, 4000.0f);
    Item3DPositions[3].Emplace(1835.0f, 480.0f, 4000.0f);

    BSGFxObject_make_unique_ptr_WorkshopMenu(pWorkshopMenuBase, MenuObj);
    ShaderFXObjectsA.Add(reinterpret_cast<BSGFxShaderFXTarget*>(pWorkshopMenuBase.get()));
    SetUpButtonBar(*reinterpret_cast<BSGFxShaderFXTarget*>(pWorkshopMenuBase.get()), "ButtonBackground_mc", HCT_BUTTON_BAR);

    spDisplayGeometry = new WorkshopMenuGeometry;

    LoadDisplay3D(true, true);
    CheckAndSetItemForPlacement();
    SendHUDMessage_PushHudMode(HUDMode::QWorkshopMode());
    UpdateDisplayName();
    UpdateButtonText();
    MenuObj.SetMember("language", sLanguage_uValue_str);
    UpdateRequirements(false);

    Workshop_RegisterForBuildableAreaEvent(this);
    Workshop_RegisterForPickRefChangeEvent(this);
    Workshop_RegisterForPlacementStatusEvent(this);
    pPlayer_2->kPickRefEvents.RegisterSink(this);

    Workshop_bMenuModeFlag = false;
    UIUtils::PlayMenuSound("UIWorkshopModeEnter");
    UIMessageQueue* pMessageQueue = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
    pMessageQueue->AddMessage(InterfaceStrings::QPromptMenu(), UMT_HIDE);

    bMotionBlurActive = ImageSpaceManager_pInstance->pEffects->pMotionBlur->IsActive();
    ImageSpaceManager_pInstance->pEffects->pMotionBlur->bIsActive = false;

    NiPointer<TESObjectREFR> spworkshop;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(Workshop_hCurrentWorkshop, spworkshop);
    BSTSingletonSDMBase_pinstanceS_BSInputEnableManager->RegisterForUserEventEnabled(this);

    if (Actor* pCommanded = pPlayer_2->GetActorDoingPlayerCommand())
        pCommanded->SetCommandState(false, false);

    LastHappinessBarData_firstTime = true;
    BSTSingletonSDMBase_pinstanceS_BSInputEnableManager->AllocateNewLayer(nsWorkshopMenu_spInputLayer, "Workshop Menu Input Layer");

    IncludeList.SetTemporary();
    ExcludeList.SetTemporary();
    IncludeList.AddScriptAddedForm(MapMarkerRaider_DO_pForm);
    ExcludeList.AddScriptAddedForm(MapMarkerRaider_DO_pForm);
    MenuObj.SetMember("CClubIndex", 8u);
}
}   // namespace ns_WorkshopMenu_ctor
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x140bef1e0  game/interface/menus/WorkshopMenu.cpp:636
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_WorkshopMenu_dtor {
#define BSTARRAY_SPECIAL_MEMBERS

extern "C" long _InterlockedDecrement(long volatile *value);
extern "C" int atexit(void (*)(void));

class BSFixedString {
public:
    BSFixedString(const char *apString);
    ~BSFixedString();
    BSFixedString &operator=(const BSFixedString &aRhs);
    void *pData;
};

class SWFToCodeFunctionHandler {
    unsigned refs;

public:
    virtual ~SWFToCodeFunctionHandler();
};
class InputEvent;
class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser {
public:
    char state[0x20];
    void *uiMovie;
    char menuState[0x10];
    unsigned menuFlags;
    char inputState[8];
    unsigned char depthPriority;
    unsigned menuContext;
};
class GameMenuBase : public IMenu {
public:
    char shaderFXObjects[0x18];
    BSGFxShaderFXTarget *menuObj;
    char menuData[0x50];

protected:
    GameMenuBase();
    virtual ~GameMenuBase();
};
template <class Event> class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual unsigned ProcessEvent(const Event &, void *) = 0;
};
template <class Event> class BSTEventSource {
public:
    void UnregisterSink(BSTEventSink<Event> *apSink);
};

class UserEventEnabledEvent;
struct PickRefUpdateEvent;
namespace Workshop {
struct BuildableAreaEvent;
struct PlacementStatusEvent;
}
extern void Workshop_UnregisterForBuildableAreaEvent(BSTEventSink<Workshop::BuildableAreaEvent> *apSink);
extern void Workshop_UnregisterForPickRefChangeEvent(BSTEventSink<PickRefUpdateEvent> *apSink);
extern void Workshop_UnregisterForPlacementStatusEvent(BSTEventSink<Workshop::PlacementStatusEvent> *apSink);

// generic BSTArray: inline clear, the base and allocator destructors stay calls
template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    ~BSTArray() {
        T *item = static_cast<T *>(this->data);
        if (item) {
            const unsigned int count = this->size;
            for (unsigned int index = 0; index < count; ++index) {
                item->~T();
                ++item;
            }
            this->Deallocate();
            this->size = 0;
        }
    }
};

class BSTAlignedHeapArrayAllocatorBase {
public:
    void Deallocate();
    void *data;
    unsigned int capacity;

protected:
    ~BSTAlignedHeapArrayAllocatorBase();
};
struct UIShaderFXInfo {
    unsigned int flags;
};

class BaseLoadedInventoryModel {
public:
    ~BaseLoadedInventoryModel();
    void *model[11];
};
struct DisplayItemModel : BaseLoadedInventoryModel {};
class TESObjectREFR;
template <class First, class Second> struct BSTTuple {
    First first;
    Second second;
};

namespace nsInventory3DManager {
class NewInventoryMenuItemLoadTask {
public:
    virtual ~NewInventoryMenuItemLoadTask();
    long DecRefCount() { return _InterlockedDecrement(&refCount); }

private:
    unsigned char taskState[0x28];
    long refCount;
};
}
template <class T> class NiPointer {
public:
    ~NiPointer() {
        T *task = ptr;
        if (task) {
            const long newRefCount = task->DecRefCount();
            if (newRefCount == 0)
                delete task;
        }
    }

private:
    T *ptr;
};
typedef BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3> LoadEntry;
template <> class BSTArray<LoadEntry, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    ~BSTArray();
};

struct LoadedInventoryModel {
    void *model[12];
};
class ExtraDataList;
class TESForm;
struct BSTSetOfNames {
    void *buckets[6];
};

class Inventory3DManager : public BSInputEventUser {
public:
    bool bUseBoundForScale : 1;
    bool bStartedZoomThisFrame : 1;
    bool bUseStoredModelPosition : 1;
    bool bRotating : 1;
    bool bModelPositionInScreenCoords : 1;
    bool bCenterOnBoundCenter : 1;
    NiPoint3 ModelPosition;
    float ModelScale;
    NiPoint3 ModelScaleOffset;
    BSTArray<LoadedInventoryModel, BSTArrayHeapAllocator> LoadedModelsA;
    NiPoint3 InitialPosition;
    NiPoint3 StoredPostion;
    NiMatrix3 InitialRotation;
    NiQuaternion StoredRotation;
    NiPoint2 PreviousInput;
    NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask> spLoadTask;
    TESObjectREFR *pTempRef;
    ExtraDataList *spOriginalExtra;
    BSFixedString str3DRendererName;
    BGSInventoryItem QueuedDisplayItem;
    unsigned int uiItemExtraIndex;
    TESForm *pItemBase;
    unsigned char DisableInputUserCount;
    BSTSetOfNames DisableRendererUsers;
    float fStoredXRotation;
    float fZoomDirection;
    float fZoomProgress;
    float MinZoomModifier;
    float MaxZoomModifier;
    unsigned int uiHightlightedPart;
    bool bQueueShowItem;
    bool bMouseRotation;
    bool bPrevUsesCursorFlag;
    bool bPrevUpdateUsesCursorFlag;
    bool AddedLightsToScene;

    virtual ~Inventory3DManager();
    void End3D();
};


class BSInputEnableLayer {
public:
    unsigned int DecRef();
    void operator delete(void *apMem) { MemoryManager::Instance().Deallocate(apMem, false); }
};
class BSInputEnableManager {
public:
    void UnregisterForUserEventEnabled(BSTEventSink<UserEventEnabledEvent> *apSink);
};
template <class T> class BSTSmartPointer {
public:
    T *pObject;
    ~BSTSmartPointer() {
        T *pold = pObject;
        if (pold && pold->DecRef() == 0)
            delete pold;
    }
    void Reset() {
        T *pold = pObject;
        if (pold) {
            pObject = 0;
            if (pold->DecRef() == 0)
                delete pold;
        }
    }
};
class WorkshopMenuGeometry {
public:
    virtual ~WorkshopMenuGeometry();
    long DecRef() { return _InterlockedDecrement(&refCount); }
    void *geometryData[2];
    long refCount;
};
class FXWorkshopMenu {
public:
    virtual ~FXWorkshopMenu();
};

namespace Interface3D {
class Renderer {
public:
    static Renderer *GetByName(const BSFixedString &astrName);
    void Disable();
    void Release();
};
}
class HUDModeType;
namespace HUDMode {
const HUDModeType &QWorkshopMode();
}
extern void SendHUDMessage_PopHudMode(const HUDModeType &arHUDMode);
namespace UIUtils {
void PlayMenuSound(const char *apSoundNameA);
}
class ExamineConfirmMenu {
public:
    class ICallback;
    static void SetConfirmCallback(ICallback *apCallback);
};
class BGSSaveLoadManager {
public:
    enum QUEUED_TASK { QUEUED_TASK_NONE };
    void QueueSaveLoadTask(QUEUED_TASK aeQueuedTask);
};
namespace UserEvents {
enum INPUT_CONTEXT_ID { INPUT_CONTEXT_NONE };
}
class ControlMap {
public:
    bool PopInputContext(UserEvents::INPUT_CONTEXT_ID aeContext);
};
enum DifficultyLevel { DIFFICULTY_LEVEL_NONE };
struct MotionBlurState {
    char pad[8];
    bool bDisabled;
};
struct ImageSpaceEffects {
    char pad[0x50];
    MotionBlurState *pMotionBlur;
};
struct ImageSpaceManagerData {
    char pad[0x18];
    ImageSpaceEffects *pEffects;
};
class PlayerCharacter {
public:
    char playerData[0x5d0];
    BSTEventSource<PickRefUpdateEvent> PickRefUpdateEventSource;
    DifficultyLevel GetDifficultyLevel() const;
    Actor *GetActorDoingPlayerCommand();
};

extern BSTSmartPointer<BSInputEnableLayer> nsWorkshopMenu_spInputLayer;
extern BSFixedString strWorkshopMenu3D;
extern unsigned int BSFixedString_QEmptyString_local_static_guard;
extern BSFixedString BSFixedString_QEmptyString_empty;
extern void atexit_BSFixedString_QEmptyString_empty();
extern PlayerCharacter *pPlayer_2;
extern bool bWorkshopAutoSaveOnExit_uValue_str;
extern BGSSaveLoadManager *pSaveLoadManager;
extern ImageSpaceManagerData *ImageSpaceManager_pInstance;
extern ControlMap *BSTSingletonSDMBase_pinstanceS_ControlMap;
extern BSInputEnableManager *BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;

struct GlassInterpolator {
    float state[6];
};

class WorkshopMenu : public GameMenuBase,
                     public BSTEventSink<UserEventEnabledEvent>,
                     public BSTEventSink<Workshop::BuildableAreaEvent>,
                     public BSTEventSink<PickRefUpdateEvent>,
                     public BSTEventSink<Workshop::PlacementStatusEvent> {
public:
    BSTArray<NiPoint3, BSTArrayHeapAllocator> Item3DPositions[4];
    BSTArray<BSTTuple<DisplayItemModel, TESObjectREFR *>, BSTArrayHeapAllocator> DisplayItemModelsA;
    BSTArray<UIShaderFXInfo, BSTAlignedHeapArrayAllocatorBase> IconBG_CachedColorFXInfosA;
    BSTArray<UIShaderFXInfo, BSTAlignedHeapArrayAllocatorBase> IconBG_CachedBackgroundFXInfosA;
    unsigned __int64 IconBG_CachedQuadsLock;
    Inventory3DManager _3DModelManager;
    BSTArray<LoadEntry, BSTArrayHeapAllocator> spLoadTaskA;
    GlassInterpolator UpDownGlassAnimationInterpolator;
    GlassInterpolator LeftRightGlassAnimationInterpolator[4];
    BSTSmartPointer<WorkshopMenuGeometry> spDisplayGeometry;
    BSFixedString DPadInput;
    BGSListForm IncludeList;
    BGSListForm ExcludeList;
    double LastBudget;
    unsigned short uiTopMenuCount;
    bool bInputAdjustMode;
    bool bVerticalAdjustment;
    bool bDisableAdjustOnThumbEvent;
    bool bInitialized;
    bool bInEditMode;
    bool bElectricalDevice;
    bool bUseMovementAsDirectional;
    bool bMotionBlurActive;
    bool bExitDebounce;
    std::unique_ptr<FXWorkshopMenu> pWorkshopMenuBase;

    virtual ~WorkshopMenu();
    virtual unsigned ProcessEvent(const UserEventEnabledEvent &, void *);
    virtual unsigned ProcessEvent(const Workshop::BuildableAreaEvent &, void *);
    virtual unsigned ProcessEvent(const PickRefUpdateEvent &, void *);
    virtual unsigned ProcessEvent(const Workshop::PlacementStatusEvent &, void *);
};

// src: PC_PDB_2019 0x140bef1e0
WorkshopMenu::~WorkshopMenu() {
    nsWorkshopMenu_spInputLayer.Reset();
    Interface3D::Renderer *prenderer = Interface3D::Renderer::GetByName(strWorkshopMenu3D);
    if (prenderer) {
        prenderer->Disable();
        prenderer->Release();
    }
    SendHUDMessage_PopHudMode(HUDMode::QWorkshopMode());
    _3DModelManager.bUseBoundForScale = false;
    _3DModelManager.End3D();
    if (!(BSFixedString_QEmptyString_local_static_guard & 1)) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        new (&BSFixedString_QEmptyString_empty) BSFixedString("");
        atexit(atexit_BSFixedString_QEmptyString_empty);
    }
    _3DModelManager.str3DRendererName = BSFixedString_QEmptyString_empty;
    pPlayer_2->PickRefUpdateEventSource.UnregisterSink(static_cast<BSTEventSink<PickRefUpdateEvent> *>(this));
    Workshop_UnregisterForBuildableAreaEvent(static_cast<BSTEventSink<Workshop::BuildableAreaEvent> *>(this));
    Workshop_UnregisterForPickRefChangeEvent(static_cast<BSTEventSink<PickRefUpdateEvent> *>(this));
    Workshop_UnregisterForPlacementStatusEvent(static_cast<BSTEventSink<Workshop::PlacementStatusEvent> *>(this));
    if (bWorkshopAutoSaveOnExit_uValue_str && pPlayer_2->GetDifficultyLevel() != 6)
        pSaveLoadManager->QueueSaveLoadTask(static_cast<BGSSaveLoadManager::QUEUED_TASK>(1));
    UIUtils::PlayMenuSound("UIWorkshopModeExit");
    Actor *pactor = pPlayer_2->GetActorDoingPlayerCommand();
    if (pactor)
        pactor->SetCommandState(false, false);
    ImageSpaceManager_pInstance->pEffects->pMotionBlur->bDisabled = bMotionBlurActive;
    BSTSingletonSDMBase_pinstanceS_ControlMap->PopInputContext(static_cast<UserEvents::INPUT_CONTEXT_ID>(0x14));
    spDisplayGeometry.Reset();
    BSTSingletonSDMBase_pinstanceS_BSInputEnableManager->UnregisterForUserEventEnabled(static_cast<BSTEventSink<UserEventEnabledEvent> *>(this));
    ExamineConfirmMenu::SetConfirmCallback(0);
}
}   // namespace ns_WorkshopMenu_dtor
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140bef5e0  game/interface/menus/WorkshopMenu.cpp:693
namespace ns_WorkshopMenu_ProcessMessage {


namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_Int = 3,
        VT_UInt = 4,
        VT_Number = 5,
        VT_String = 6,
        VT_Array = 9,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        int IValue;
        unsigned int UIValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        virtual ~ObjectInterface();
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool GetElement(void* data, unsigned int index, Value* value) const;
        unsigned int GetArraySize(void* data) const;
        bool RemoveElements(void* data, unsigned int index, int count);
        bool PushBack(void* data, const Value& value);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        // src: PC_PDB_2019 (bound name)
        void ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);

        // The movie the values belong to.  src: modding community (Scaleform SDK: pMovieRoot)
        class Movie* pMovieRoot;
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(int v) : pObjectInterface(0), Type(VT_Int) { mValue.IValue = v; }
    Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(double v) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    // src: PC_PDB_2019 (bound name; the game keeps it out of line)
    const Value& operator=(const Value& src);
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

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsBool() const { return GetType() == VT_Boolean; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool IsString() const { return GetType() == VT_String; }
    bool IsUInt() const { return GetType() == VT_UInt; }
    bool IsInt() const { return GetType() == VT_Int; }
    bool IsNumber() const { return GetType() == VT_Number; }
    bool IsArray() const { return GetType() == VT_Array; }
    bool GetBool() const { return mValue.BValue; }
    int GetInt() const { return mValue.IValue; }
    unsigned int GetUInt() const { return mValue.UIValue; }
    double GetNumber() const { return mValue.NValue; }
    const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    bool GetElement(unsigned int index, Value* value) const
    {
        return pObjectInterface->GetElement(mValue.pData, index, value);
    }
    unsigned int GetArraySize() const { return pObjectInterface->GetArraySize(mValue.pData); }
    bool RemoveElements(unsigned int index, int count = -1)
    {
        return pObjectInterface->RemoveElements(mValue.pData, index, count);
    }
    bool RemoveElement(unsigned int index) { return RemoveElements(index, 1); }
    void SetNumber(double v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Number;
        mValue.NValue = v;
    }
    void SetUInt(unsigned int v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_UInt;
        mValue.UIValue = v;
    }
    void SetBoolean(bool v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Boolean;
        mValue.BValue = v;
    }
    void SetString(const char* v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_String;
        mValue.pString = v;
    }
    bool PushBack(const Value& value) { return pObjectInterface->PushBack(mValue.pData, value); }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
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

// A call from a movie into game code.  src: PC_PDB_2019 (class name and layout)
class FunctionHandler {
public:
    struct Params {
        Value* pRetVal;
        Movie* pMovie;
        Value* pThis;
        Value* pArgsWithThisRef;
        Value* pArgs;
        unsigned int ArgCount;
        void* pUserData;
    };
};

}  // namespace GFx
}  // namespace Scaleform

// The engine's shared string.  src: PC_PDB_2019 (class name)
class BSFixedString {
public:
    // src: PC_PDB_2019 (bound names)
    const char* QString() const;
    unsigned int QLength() const;
    bool operator==(const BSFixedString& other) const { return data == other.data; }
    const char* data;
};

// What a UI message asks of a menu.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum UI_MESSAGE_TYPE {
    kMessage_Update = 0,
    kMessage_Show = 1,
    kMessage_Hide = 3,
    kMessage_ScaleformEvent = 5,
    kMessage_UserEvent = 6,
};

// What a menu did with a message.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum UI_MESSAGE_RESULTS {
    kMessageResult_Handled = 0,
    kMessageResult_Ignore = 1,
    kMessageResult_PassOn = 2,
};

class IUIMessageData;

// A message to a menu.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4 UIMessage)
class UIMessage {
public:
    virtual ~UIMessage();
    virtual void Unknown08();
    // The message's data, if any.  src: PC_PDB_2019 (bound name)
    virtual IUIMessageData* QData();

    BSFixedString menu;           // +08
    UI_MESSAGE_TYPE type;         // +10
};

// The data of a UI message.  src: PC_PDB_2019 (class name)
class IUIMessageData : public UIMessage {
};

class BSString;

// A message that carries a string.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4
// BSUIMessageData)
class BSUIMessageData : public IUIMessageData {
public:
    BSString* string;              // +18
    BSFixedString fixedString;     // +20
    union {
        unsigned int u;
        bool b;
        float f;
        void* p;
    } data;                        // +28
};

// A reference-counted object.  src: PC_PDB_2019 (class name)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long refCount;
};

// A reference-counted object that handles can point to; the low 10 bits of the count are references.
// src: PC_PDB_2019 (class name)
class BSHandleRefObject : public NiRefObject {
public:
    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0) {
            DeleteThis();
        }
    }
};

class TESForm {
public:
    // src: PC_PDB_2019 (bound name)
    virtual ~TESForm();
    uint64_t SourceFiles_pArray;   // +08
    uint64_t unknown10;   // +10
    uint64_t unknown18;   // +18
};

// A placed object.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4: BSHandleRefObject at
// +20)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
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
};


// The handle table.  src: PC_PDB_2019 (class name, Entry members)
template <class HandleType> class BSPointerHandleManager;
template <> class BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {
public:
    class Entry {
    public:
        bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3e00000; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// Turns handles into pointers.  src: PC_PDB_2019 (class name)
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    // BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>::GetSmartPointer  // src: PC_PDB_2019 0x14000ab60
    // Q14: the engine's own body, defined so the caller knows what the out-of-line call may write
    static bool GetSmartPointer(BSPointerHandle<T>& aHandle, NiPointer<T>& spSmartPointerOut)
    {
        if (aHandle.iHandle) {
            const unsigned int uiEntryIndex = aHandle.iHandle & 0x1fffff;
            const unsigned int uiEntryAge = aHandle.iHandle & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiEntryIndex];
            spSmartPointerOut = static_cast<T*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
            if (!rEntry.IsValid(uiEntryAge) || (static_cast<unsigned int>(spSmartPointerOut->refCount) >> 11) != uiEntryIndex) {
                aHandle.iHandle = 0;
                spSmartPointerOut = 0;
            }
        } else {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
};

// A counted pointer got from a handle.  src: PC_PDB_2019 (class name)
template <class Interface>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR> {
};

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
    virtual void Call(const Scaleform::GFx::FunctionHandler::Params& params);
    virtual void MapCodeObjectFunctions();
};

// A menu.  src: PC_PDB_2019 (class name); virtual order src: PC_PDB_2019 (the vtable's names); layout src: modding
// community (CommonLibF4 IMenu: menuObj at +20)
class IMenu : public SWFToCodeFunctionHandler {
public:
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& message);
    // src: PC_PDB_2019 (bound names)
    void SetMenuCanBeVisible(bool visible);
    bool IsMenuDisplayEnabled() const;

    uint64_t unknown08;   // +08
    uint64_t unknown10;   // +10
    uint64_t unknown18;   // +18
    Scaleform::GFx::Value menuObj;   // +20
};


// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray {
public:
    uint32_t size() const { return base.size; }
    T& operator[](uint32_t index) { return static_cast<T*>(allocator.data)[index]; }
    T* begin() { return base.size == 0 ? 0 : static_cast<T*>(allocator.data); }
    T* end() { return base.size == 0 ? 0 : static_cast<T*>(allocator.data) + base.size; }

    Allocator allocator;
    BSTArrayBase base;
};

namespace InterfaceStrings {
    // src: PC_PDB_2019 (bound name)
    const BSFixedString& QClosingAllMenus();
}

// The player.  src: PC_PDB_2019 (class name)
class PlayerCharacter;
// The player singleton.  src: reasoned
extern Actor* pPlayer_2;

// The conditions of a form.  src: PC_PDB_2019 (class name)
class TESCondition {
public:
    // src: PC_PDB_2019 (bound name)
    bool IsTrue(TESObjectREFR* subject, TESObjectREFR* target) const;
};

class TESObjectCELL;
class TESWorldSpace;

// A recipe of the workshop menu.  src: PC_PDB_2019 (class name); layout src: reasoned (the conditions at +58)
class BGSConstructibleObject : public TESForm {
public:
    uint64_t unknown20;        // +20
    uint64_t pPickupSound;        // +28
    uint64_t pPutdownSound;        // +30
    uint64_t unknown38;        // +38
    uint64_t unknown40;        // +40
    uint64_t unknown48;        // +48
    uint64_t pRequiredItemA;        // +50
    TESCondition conditions;   // +58
};

// The workshop mode's functions.  src: PC_PDB_2019 (namespace name)
namespace Workshop {
    // One entry of the workshop's build menu.  src: PC_PDB_2019 (class name); layout src: reasoned
    class WorkshopMenuNode {
    public:
        BGSKeyword* pFilterKeyword;                      // +00
        WorkshopMenuNode* pParent;                       // +08
        WorkshopMenuNode** childData;                    // +10
        uint32_t childCapacity;                          // +18
        uint32_t unknown1c;                              // +1C
        uint32_t childSize;                              // +20
        uint32_t unknown24;                              // +24
        BGSConstructibleObject* pRecipe;                 // +28
        BGSConstructibleObject* pSourceFormListRecipe;   // +30
        TESForm* pForm;                                  // +38
        unsigned int uiUniqueID;                         // +40
        unsigned short uiRow;                            // +44
        unsigned short uiColumn;                         // +46
        bool bSelected;                                  // +48
    };

    // What the player works on.  src: PC_PDB_2019 (struct name and layout)
    struct ContextData {
        // src: PC_PDB_2019 (bound name)
        ContextData(const Actor& arActor);
        float LookPos[3];               // +00
        float LookDir[3];               // +0C
        float fZAngle;                  // +18
        TESObjectCELL* pParentCell;     // +20
        TESWorldSpace* pWorldSpace;     // +28
    };

    // src: PC_PDB_2019 (bound names)
    WorkshopMenuNode* GetSelectedWorkshopMenuNode(unsigned int depth, unsigned int& index);
    bool GetAvailableCount(unsigned int& count, unsigned int depth, unsigned int index);
    unsigned int GetStoredItemCount(const TESForm& form);
    unsigned int GetWorkshopMenuNodeOriginFileIndex(const WorkshopMenuNode& node);
    bool QNewItemMode();
    bool IsPlacementItemWire();
    void ToggleEditMode(const ContextData& context);
    bool QEnabled();
    void RequestExitWorkshop(bool playSound);
}

// The depth of the open workshop menu.  src: reasoned
extern uint16_t Workshop_uiCurrentRow;
// The workshop's references.  src: reasoned
extern BSPointerHandle<TESObjectREFR> Workshop_hCurrentWorkshop;
extern BSPointerHandle<TESObjectREFR> Workshop_hLastWorkshop;
// The user events the workshop menu reacts to.  src: reasoned
extern BSFixedString strUpdateButtons;
extern BSFixedString strItemScrapped;
extern BSFixedString strPlacementStatusChanged;
// The name of the workshop's 3D renderer.  src: reasoned
extern BSFixedString strWorkshopMenu3D;
// The frame's time and its length.  src: reasoned
extern unsigned __int64 appTimer_uiLastTime;
extern float appTimer_fDelta;

// The 3D view of a menu.  src: PC_PDB_2019 (namespace name)
namespace Interface3D {
    // src: PC_PDB_2019 (class name)
    class Renderer {
    public:
        // src: PC_PDB_2019 (bound names)
        static Renderer* GetByName(const BSFixedString& name);
        void Enable(bool fadeIn);
    };
}

class NiAVObject;

// Owns an animation graph.  src: PC_PDB_2019 (class name)
class IAnimationGraphManagerHolder {
public:
    // src: PC_PDB_2019 (bound name)
    bool UpdateAnimationGraphManager(float timeDelta);
    virtual ~IAnimationGraphManagerHolder();
    uint64_t unknown08;   // +08
    uint64_t unknown10;   // +10
    uint64_t unknown18;   // +18
    NiAVObject* root;     // +20  src: reasoned
};

// A simple animation graph holder.  src: PC_PDB_2019 (class name)
class SimpleAnimationGraphManagerHolder : public IAnimationGraphManagerHolder {
    friend class WorkshopMenu;
protected:
    // src: PC_PDB_2019 (bound name)
    bool IsAnimationLoadingComplete() const;
};

// The workshop menu's 3D display.  src: PC_PDB_2019 (class name)
class WorkshopMenuGeometry : public SimpleAnimationGraphManagerHolder {
public:
    void UpdateRoot(float afTime);
};


class EaseOutInterpolator;
class GetCurrentPositionFunctor;

// Moves a value over time.  src: PC_PDB_2019 (class name); layout src: reasoned (the menu sets it up)
template <class T, class Interpolator, class Functor>
class BSTInterpolator {
    friend class WorkshopMenu;
protected:
    // src: PC_PDB_2019 (bound name)
    T GetInterpolationValue();
public:

    uint32_t unknown00;
    T startValue;       // +04
    T endValue;         // +08
    T currentValue;     // +0C
    float startTime;    // +10
    bool finished;      // +14
};
typedef BSTInterpolator<float, EaseOutInterpolator, GetCurrentPositionFunctor> FloatInterpolator;

class TESBoundObject;
class NiAVObject;

// The inventory data of a menu item (16-byte aligned: the display tuple's stride is 0x60).  src: PC_PDB_2019
struct __declspec(align(16)) BaseLoadedInventoryModel {
    // src: PC_PDB_2019 (bound name)
    BaseLoadedInventoryModel(const BaseLoadedInventoryModel& other);
    // src: PC_PDB_2019 (bound name)
    ~BaseLoadedInventoryModel();
    TESForm* spForm;              // +00
    TESBoundObject* pBoundObject; // +08
    NiAVObject* spModel;          // +10
    uint64_t unknown018;          // +18
    uint64_t unknown020;          // +20
    float fInitialDistance;             // +28
    float fBoundRadius;             // +2C
    float HorizontalBound;             // +30
    float VerticalBound;             // +34
    float VerticalBoundOffset;             // +38
};

// One item of the workshop menu.  src: PC_PDB_2019 (struct name and layout)
struct DisplayItemModel : BaseLoadedInventoryModel {
    float fItemRotation;          // +40
    unsigned int uiUniqueIndex;   // +44
    unsigned short uiColumn;      // +48
    unsigned short uiIndex;       // +4A
    unsigned short uiRow;         // +4C
};

// A pair.  src: PC_PDB_2019 (class name)
template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

// What an update of a scene graph needs.  src: PC_PDB_2019 (class name and layout)
class NiCamera;
class NiUpdateData {
public:
    NiUpdateData(float afTime, unsigned int auiFlags)
        : fTime(afTime), pCamera(0), uiFlags(auiFlags), uiRenderObjects(0), uiFadeNodeDepth(0) {}
    float fTime;                  // +00
    NiCamera* pCamera;                // +08
    unsigned int uiFlags;         // +10
    unsigned int uiRenderObjects; // +14
    unsigned int uiFadeNodeDepth; // +18
};

// A node of a scene graph.  src: PC_PDB_2019 (class name)
class NiAVObject {
public:
    // src: PC_PDB_2019 (bound name)
    void Update(NiUpdateData& updateData);
};
typedef BSTTuple<DisplayItemModel, TESObjectREFR*> DisplayItem;

// A counted pointer to an object that counts its own references.  src: PC_PDB_2019 (class name)
template <class T>
class BSTSmartPointer {
public:
    T* operator->() const { return pObject; }
    T* pObject;
};

// A model loading for the menu.  src: reasoned
struct ItemLoadTask {
    struct Task {
        uint64_t unknown00;   // +00
        uint64_t unknown08;   // +08
        uint64_t unknown10;   // +10
        uint64_t unknown18;   // +18
        uint64_t unknown20;   // +20
        uint64_t unknown28;   // +28
        uint32_t unknown30;   // +30
        int state;   // +34
    };
    Task* task;
    uint64_t unknown08[2];
};

class WorkshopMenu;

// The lambdas of WorkshopMenu::ProcessMessage.  src: PC_PDB_2019 (lambda names); captures src: reasoned
struct lambda_09f6a210ec1ef9c343be8cd7f7cee69a {
    WorkshopMenu* menu;
    unsigned int* index;
    Workshop::WorkshopMenuNode** node;
    // src: PC_PDB_2019 (bound name)
    bool WorkshopMenu_lambda_09f6a210_operator_call(DisplayItem item, unsigned short depth) const;
};
struct lambda_1292e8dece64b31a4fd9c75fac82193e {
    WorkshopMenu* menu;
    int* selected;
    // src: PC_PDB_2019 (bound name)
    int WorkshopMenu_lambda_1292e8de_operator_call(DisplayItem& item) const;
};

// The workshop's build menu.  src: PC_PDB_2019 (class name and layout)
class WorkshopMenu : public IMenu {
public:
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& message);
    // src: PC_PDB_2019 (bound names)
    void UpdateButtonText();
protected:
    void LoadDisplay3D(bool animate, bool force);
    void UpdateRequirements(bool force);
    void FinishItemLoadTask(unsigned int index);
    void UpdateHappinessBar();

    // GameMenuBase's fields, the event sinks and Item3DPositions (src: PC_PDB_2019 layout; not used here)
    uint64_t unknown0x40;   // +0x40
    uint64_t CustomRendererName_pData;   // +48
    uint64_t MenuName_pData;   // +50
    uint64_t unknown058;   // +58
    uint64_t unknown060;   // +60
    uint64_t unknown068;   // +68
    uint64_t ShaderFXObjectsA_pBuffer;   // +70
    uint64_t unknown078;   // +78
    uint64_t unknown080;   // +80
    uint64_t pFilterHolder__Myptr;   // +88
    uint64_t pButtonHintBar_mc__Myptr;   // +90
    uint64_t CachedColorFXInfosA_pBuffer;   // +98
    uint64_t unknown0a0;   // +A0
    uint64_t unknown0a8;   // +A8
    uint64_t CachedBackgroundFXInfosA_pBuffer;   // +B0
    uint64_t unknown0b8;   // +B8
    uint64_t unknown0c0;   // +C0
    uint64_t unknown0c8;   // +C8
    uint64_t MenuHUDMode_AlignedBuffer;   // +D0
    uint64_t unknown0d8;   // +D8
    uint64_t unknown0e0;   // +E0
    uint64_t unknown0e8;   // +E8
    uint64_t unknown0f0;   // +F0
    uint64_t unknown0f8;   // +F8
    uint64_t unknown100;   // +100
    uint64_t unknown108;   // +108
    uint64_t unknown110;   // +110
    uint64_t unknown118;   // +118
    uint64_t unknown120;   // +120
    uint64_t unknown128;   // +128
    uint64_t unknown130;   // +130
    uint64_t unknown138;   // +138
    uint64_t unknown140;   // +140
    uint64_t unknown148;   // +148
    uint64_t unknown150;   // +150
    uint64_t unknown158;   // +158
    BSTArray<DisplayItem, BSTArrayHeapAllocator> DisplayItemModelsA;                 // +160
    // the icon caches, their lock and the 3D model manager (src: PC_PDB_2019 layout; not used here)
    uint64_t unknown0x178;   // +0x178
    uint64_t unknown180;   // +180
    uint64_t unknown188;   // +188
    uint64_t IconBG_CachedBackgroundFXInfosA_pBuffer;   // +190
    uint64_t unknown198;   // +198
    uint64_t unknown1a0;   // +1A0
    uint64_t unknown1a8;   // +1A8
    uint64_t unknown1b0;   // +1B0
    uint64_t unknown1b8;   // +1B8
    uint64_t unknown1c0;   // +1C0
    uint64_t unknown1c8;   // +1C8
    uint64_t unknown1d0;   // +1D0
    uint64_t unknown1d8;   // +1D8
    uint64_t _3DModelManager_LoadedModelsA_pBuffer;   // +1E0
    uint64_t unknown1e8;   // +1E8
    uint64_t unknown1f0;   // +1F0
    uint64_t unknown1f8;   // +1F8
    uint64_t unknown200;   // +200
    uint64_t unknown208;   // +208
    uint64_t unknown210;   // +210
    uint64_t unknown218;   // +218
    uint64_t unknown220;   // +220
    uint64_t unknown228;   // +228
    uint64_t unknown230;   // +230
    uint64_t unknown238;   // +238
    uint64_t unknown240;   // +240
    uint64_t unknown248;   // +248
    uint64_t unknown250;   // +250
    uint64_t _3DModelManager_spLoadTask_m_pObject;   // +258
    uint64_t _3DModelManager_pTempRef;   // +260
    uint64_t _3DModelManager_spOriginalExtra_pPtr;   // +268
    uint64_t _3DModelManager_str3DRendererName_pData;   // +270
    uint64_t _3DModelManager_QueuedDisplayItem_pObject;   // +278
    uint64_t _3DModelManager_QueuedDisplayItem_spStackData_pPtr;   // +280
    uint64_t unknown288;   // +288
    uint64_t _3DModelManager_pItemBase;   // +290
    uint64_t unknown298;   // +298
    uint64_t unknown2a0;   // +2A0
    uint64_t unknown2a8;   // +2A8
    uint64_t unknown2b0;   // +2B0
    uint64_t _3DModelManager_DisableRendererUsers_pTerminator;   // +2B8
    uint64_t unknown2c0;   // +2C0
    uint64_t _3DModelManager_DisableRendererUsers_pTable;   // +2C8
    uint64_t unknown2d0;   // +2D0
    uint64_t unknown2d8;   // +2D8
    uint64_t unknown2e0;   // +2E0
    uint64_t unknown2e8;   // +2E8
    BSTArray<ItemLoadTask, BSTArrayHeapAllocator> spLoadTaskA;                       // +2F0
    FloatInterpolator UpDownGlassAnimationInterpolator;                              // +308
    FloatInterpolator LeftRightGlassAnimationInterpolator[4];                        // +320
    BSTSmartPointer<WorkshopMenuGeometry> spDisplayGeometry;                         // +380
    BSFixedString DPadInput;                                                         // +388
    // IncludeList, ExcludeList and LastBudget (src: PC_PDB_2019 layout; not used here)
    uint64_t unknown0x390;   // +0x390
    uint64_t IncludeList_SourceFiles_pArray;   // +398
    uint64_t unknown3a0;   // +3A0
    uint64_t unknown3a8;   // +3A8
    uint64_t IncludeList_ArrayOfForms_pBuffer;   // +3B0
    uint64_t unknown3b8;   // +3B8
    uint64_t unknown3c0;   // +3C0
    uint64_t IncludeList_pScriptAddedTempFormA;   // +3C8
    uint64_t unknown3d0;   // +3D0
    uint64_t unknown3d8;   // +3D8
    uint64_t ExcludeList_SourceFiles_pArray;   // +3E0
    uint64_t unknown3e8;   // +3E8
    uint64_t unknown3f0;   // +3F0
    uint64_t ExcludeList_ArrayOfForms_pBuffer;   // +3F8
    uint64_t unknown400;   // +400
    uint64_t unknown408;   // +408
    uint64_t ExcludeList_pScriptAddedTempFormA;   // +410
    uint64_t unknown418;   // +418
    uint64_t LastBudget;   // +420
    unsigned short uiTopMenuCount;                                                   // +428
    bool bInputAdjustMode;                                                           // +42A
    bool bVerticalAdjustment;                                                        // +42B
    bool bDisableAdjustOnThumbEvent;                                                 // +42C
    bool bInitialized;                                                               // +42D
};

// Q14: the scene-graph update of the display as an inline member of the geometry (the root is read through its own this)
inline void WorkshopMenuGeometry::UpdateRoot(float afTime)
{
    NiUpdateData updateData(afTime, 1);
    root->Update(updateData);
}

// The two unsigned tick conversions share the same 2^64 correction (L0462).
extern const float real_5f800000;
static __forceinline float TickFloat(uint64_t ticks, float wrap)
{
    const __int64 n = static_cast<__int64>(ticks);
    float result = static_cast<float>(n);
    if (n < 0)
        result += wrap;
    return result;
}

// Handles a message to the workshop menu: user events that move through the menu (and may leave the item placing),
// closing (which leaves the workshop), and the frame update (the menu's animations, finished item loads, the
// selected item's state and the happiness bar). The message is always passed on.
// src: PC_PDB_2019 0x140bef5e0
UI_MESSAGE_RESULTS WorkshopMenu::ProcessMessage(UIMessage& message)
{
    MemoryContextScope context(0x42);
    switch (message.type) {
    case kMessage_UserEvent:
        if (message.QData()) {
            const BSFixedString& event = static_cast<BSUIMessageData*>(message.QData())->fixedString;
            bool placementStatusChanged = event == strPlacementStatusChanged;
            if (event == strUpdateButtons || event == strItemScrapped || placementStatusChanged) {
                if (!placementStatusChanged) {
                    unsigned int uiselectedIndexOffset = 0;
                    unsigned int uicolumn = 0;
                    Workshop::WorkshopMenuNode* pnode = Workshop::GetSelectedWorkshopMenuNode(Workshop_uiCurrentRow, uiselectedIndexOffset);
                    if (!Workshop::GetSelectedWorkshopMenuNode(Workshop_uiCurrentRow + 1, uicolumn)) {
                        unsigned int available;
                        if ((!Workshop::GetAvailableCount(available, Workshop_uiCurrentRow, uiselectedIndexOffset) ? 0 : available) == 0 || (pnode && pnode->pRecipe && Workshop::GetStoredItemCount(*pnode->pForm) == 0
                            && !pnode->pRecipe->conditions.IsTrue(reinterpret_cast<TESObjectREFR*>(pPlayer_2),
                                reinterpret_cast<TESObjectREFR*>(pPlayer_2)))) {
                            Workshop::ContextData workshopContext(*pPlayer_2);
                            if (Workshop::QNewItemMode() && !Workshop::IsPlacementItemWire()) {
                                Workshop::ToggleEditMode(workshopContext);
                            }
                        }
                    }
                    float menuOffset = UpDownGlassAnimationInterpolator.endValue - 1.0f;
                    uint64_t item = (menuOffset < 0.0f ? -menuOffset : menuOffset) > 0.01f ? 1 : 2;
                    float itemOffset = LeftRightGlassAnimationInterpolator[item].endValue - 1.0f;
                    LoadDisplay3D((itemOffset < 0.0f ? -itemOffset : itemOffset) > 0.01f, true);
                    UpdateRequirements(false);
                }
                UpdateButtonText();
            }
        }
        break;
    case kMessage_Hide: {
        NiPointer<TESObjectREFR> spworkshop;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(Workshop_hCurrentWorkshop, spworkshop);
        if (!spworkshop) {
            NiPointer<TESObjectREFR> other;
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(Workshop_hLastWorkshop, other);
            spworkshop = other;
        }
        bool closingAll = false;
        if (message.QData()) {
            const BSFixedString& name = static_cast<BSUIMessageData*>(message.QData())->fixedString;
            closingAll = name == InterfaceStrings::QClosingAllMenus();
        }
        if (Workshop::QEnabled()) {
            Workshop::RequestExitWorkshop(!closingAll);
        }
        break;
    }
    case kMessage_Update: {
        bool animating = false;
        bool loadingComplete = spDisplayGeometry->IsAnimationLoadingComplete();
        const float wrap = real_5f800000;
        if (loadingComplete && !bInitialized) {
            bInitialized = true;
            SetMenuCanBeVisible(true);
            UpDownGlassAnimationInterpolator.startValue = 0.0f;
            UpDownGlassAnimationInterpolator.endValue = 1.0f;
            UpDownGlassAnimationInterpolator.startTime = TickFloat(appTimer_uiLastTime, wrap);
            UpDownGlassAnimationInterpolator.currentValue = 0.0f;
            UpDownGlassAnimationInterpolator.finished = false;
            if (IsMenuDisplayEnabled()) {
                if (Interface3D::Renderer* renderer = Interface3D::Renderer::GetByName(strWorkshopMenu3D)) {
                    renderer->Enable(false);
                }
            }
        }
        if (!UpDownGlassAnimationInterpolator.finished) {
            UpDownGlassAnimationInterpolator.GetInterpolationValue();
            animating = true;
        }
        for (unsigned int i = 0; i < 4; ++i) {
            if (!LeftRightGlassAnimationInterpolator[i].finished) {
                LeftRightGlassAnimationInterpolator[i].GetInterpolationValue();
                animating = true;
            }
        }
        bool loaded = false;
        if (!animating) {
            for (unsigned int i = 0; i < spLoadTaskA.size(); ++i) {
                ItemLoadTask::Task* task = spLoadTaskA[i].task;
                if (task && task->state == 5) {
                    loaded = true;
                    FinishItemLoadTask(i);
                }
            }
        }
        unsigned int uiselectedIndexOffset = 0;
        Workshop::WorkshopMenuNode* pnode = Workshop::GetSelectedWorkshopMenuNode(Workshop_uiCurrentRow, uiselectedIndexOffset);
        if (loaded && pnode) {
            {
                unsigned int uiCount = pnode->pForm ? Workshop::GetStoredItemCount(*pnode->pForm) : 0u;
                Scaleform::GFx::Value aArgs[1];
                aArgs[0].SetUInt(uiCount);
                menuObj.Invoke("SetItemCount", 0, aArgs, 1);
            }
            {
                unsigned int uiOriginFile = Workshop::GetWorkshopMenuNodeOriginFileIndex(*pnode);
                Scaleform::GFx::Value aArgs[1];
                aArgs[0].SetUInt(uiOriginFile);
                menuObj.Invoke("SetItemIsNew", 0, aArgs, 1);
            }
        }
        lambda_09f6a210ec1ef9c343be8cd7f7cee69a isSelected = { this, &uiselectedIndexOffset, &pnode };
        unsigned int found = 0xFFFFFFFF; // Q14: an unsigned index (an int -1 shares one register with the reference-count decrement)
        unsigned int count = DisplayItemModelsA.size();
        for (unsigned int i = 0; i < count; ++i) {
            if (found != -1) {
                break;
            }
            if (isSelected.WorkshopMenu_lambda_09f6a210_operator_call(DisplayItemModelsA[i], Workshop_uiCurrentRow)) {
                found = i;
            }
        }
        int uiindex = found;
        lambda_1292e8dece64b31a4fd9c75fac82193e update = { this, &uiindex };
        for (DisplayItem* it = DisplayItemModelsA.begin(), * last = DisplayItemModelsA.end(); it != last; ++it) {
            int result = update.WorkshopMenu_lambda_1292e8de_operator_call(*it);
            if (result != 1) {
                break;
            }
        }
        WorkshopMenuGeometry* holder = spDisplayGeometry.pObject;
        holder->UpdateAnimationGraphManager(appTimer_fDelta);
        holder->UpdateRoot(TickFloat(appTimer_uiLastTime, wrap) * 0.001f);
        UpdateHappinessBar();
        break;
    }
    }
    return kMessageResult_PassOn;
}
}   // namespace ns_WorkshopMenu_ProcessMessage

// @f4 0x140befd00  game/interface/menus/WorkshopMenu.cpp:879
namespace ns_WorkshopMenu_ShowWorkshopMenu {
// A pooled, case-insensitive game string.  class key unknown (no RTTI)
class BSFixedString;

// What a UI message asks a menu to do.  src: modding community (CommonLibF4)
enum UI_MESSAGE_TYPE {
    kUpdate = 0,
    kShow = 1,
    kReshow = 2,
    kHide = 3,
    kForceHide = 4
};

// The queue of messages for the menus.  class key unknown (no RTTI)
class UIMessageQueue {
public:
    // UIMessageQueue::AddMessage  // src: modding community (Buffout 4 PDB)
    void AddMessage(BSFixedString& menu, UI_MESSAGE_TYPE type);
};

// The UIMessageQueue singleton.  src: reasoned
extern UIMessageQueue* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;

// The menus' names.  src: modding community (Buffout 4 PDB)
namespace InterfaceStrings {
    // InterfaceStrings::QWorkshopMenu  // src: modding community (Buffout 4 PDB)
    BSFixedString& QWorkshopMenu();
}

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// src: RTTI
class WorkshopMenu {
public:
    static void ShowWorkshopMenu();
};

// Asks the Workshop Menu to open.  src: modding community (Buffout 4 PDB)
void WorkshopMenu::ShowWorkshopMenu()
{
    MemoryContextScope context(66);
    UIMessageQueue* queue = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
    queue->AddMessage(InterfaceStrings::QWorkshopMenu(), kShow);
}
}   // namespace ns_WorkshopMenu_ShowWorkshopMenu

// @f4 0x140befd70  game/interface/menus/WorkshopMenu.cpp:894
namespace ns_WorkshopMenu_HideWorkshopMenu {
class IPromptMenuRequest;
class MemoryManager;
class UIMessageQueue;
enum UI_MESSAGE_TYPE {};
class WorkshopMenu;
namespace nsPromptMenu { void ShowMenu(IPromptMenuRequest *); }
namespace InterfaceStrings { BSFixedString const & QWorkshopMenu(); }
class MemoryManager {
    friend class WorkshopMenu;
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};
class UIMessageQueue {
public:
    void AddMessage(BSFixedString const &, UI_MESSAGE_TYPE);
};
class WorkshopMenu {
public:
    static void HideWorkshopMenu(bool aAllowReentry);
};

extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t * BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
extern __declspec(thread) uint32_t etMemContextS;

uint64_t nsWorkshopMenu_WorkshopMenuPromptRequest_ctor(uint8_t *);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
// src: PC_PDB_2019 0x140befd70
void WorkshopMenu::HideWorkshopMenu(bool aAllowReentry)
{
    uint8_t *self;
    uint8_t *this_00;
    uint8_t *v2;
    uint8_t *v3;

    MemoryContextScope ctx0(0x42);
    if (aAllowReentry) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
        }
        this_00 = ((uint8_t *)(((MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Allocate(0x28, 0, false)));
        v2 = (uint8_t *)0x0;
        nsPromptMenu::ShowMenu((IPromptMenuRequest *)((this_00 != (uint8_t *)0x0 ? (uint8_t *)nsWorkshopMenu_WorkshopMenuPromptRequest_ctor(this_00) : v2)));
    }
    self = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
    v3 = ((uint8_t *)&(InterfaceStrings::QWorkshopMenu()));
    ((UIMessageQueue *)(self))->AddMessage(*(BSFixedString const *)(v3), (UI_MESSAGE_TYPE)(3));
    return;
}
}   // namespace ns_WorkshopMenu_HideWorkshopMenu

// @f4 0x140bf1b20  game/interface/menus/WorkshopMenu.cpp:2958

extern "C" void BSReadWriteLock_LockForWrite(BSReadWriteLock* lock);

struct AutoWriteLock {
    explicit AutoWriteLock(BSReadWriteLock* l) : target(l) {
        BSReadWriteLock_LockForWrite(target);
    }
    ~AutoWriteLock() {
        if (target) {
            target->UnlockWrite();
        }
    }
    BSReadWriteLock* target;
};

struct Arr {
    void* data;
    uint64_t cap;
    uint32_t size;
    uint32_t unk14;
};

struct Sub1E0 {
    virtual void v00();
    virtual void v08(Arr* a1, Arr* a2);
};

struct Sub438 {
    uint8_t unk00[0x1e0];
    Sub1E0* ptr1e0;
};

struct Obj {
    uint8_t unk00[0x178];
    Arr arr178;
    Arr arr190;
    BSReadWriteLock lock1a8;
    uint8_t unk1b0[0x288];
    Sub438* ptr438;
};

extern "C" {
void BSTAlignedHeapArrayAllocatorBase_Deallocate(Arr* arr);
void GameMenuBase_CacheShaderFXQuadsForRenderer_Impl(Obj* self);
}

void WorkshopMenu_CacheShaderFXQuadsForRenderer_Impl(Obj* self) {
    if (self->ptr438) {
        AutoWriteLock guard(&self->lock1a8);
        if (self->arr178.data) {
            BSTAlignedHeapArrayAllocatorBase_Deallocate(&self->arr178);
            self->arr178.size = 0;
        }
        if (self->arr190.data) {
            BSTAlignedHeapArrayAllocatorBase_Deallocate(&self->arr190);
            self->arr190.size = 0;
        }
        self->ptr438->ptr1e0->v08(&self->arr178, &self->arr190);
    }
    GameMenuBase_CacheShaderFXQuadsForRenderer_Impl(self);
}

// @f4 0x140bf1ee0  game/interface/menus/WorkshopMenu.cpp:2615
namespace ns_WorkshopMenu_DPadDown {
namespace Scaleform {
namespace GFx {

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
        VTC_TypeMask = 0x8F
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

    class ObjectInterface {
    public:
        void ObjectRelease(Value* val, void* data);
        bool SetMember(void* data, const char* name, const Value& val, bool isDisplayObj);
    };

    Value(uint32_t val) : pObjectInterface(0), Type(VT_UInt) {
        mValue.UIValue = val;
    }

    ~Value() {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
    }

    bool IsManagedValue() const {
        return (Type & VTC_ManagedBit) != 0;
    }

    bool IsDisplayObject() const {
        return (Type & VTC_TypeMask) == VT_DisplayObject;
    }

    void ReleaseManagedValue() {
        pObjectInterface->ObjectRelease(this, mValue.pData);
    }

    bool SetMember(const char* name, const Value& val) {
        return pObjectInterface->SetMember(mValue.pData, name, val, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
};

}
}

class BSFixedString {
public:
    BSFixedString(const char* str);
    ~BSFixedString();

    const char* data;
};


class IAnimationGraphManagerHolder {
public:
    bool SetGraphVariable(const BSFixedString& name, float value);
};

class WorkshopMenuGeometry : public IAnimationGraphManagerHolder {
};

template <class T>
class BSTSmartPointer {
public:
    T* ptr;
    T* operator->() const { return ptr; }
};

namespace Workshop {

struct ContextData {
    ContextData(const Actor& actor);
    uint8_t contextFields[0x30];
};

bool CanNavigate();
bool QNewItemMode();
void ToggleEditMode(const ContextData& context);
bool HasActiveEditItem();
void CancelActiveEdit(const ContextData& context);

}

namespace UIUtils {
void PlayMenuSound(const char* soundName);
}

struct GetCurrentPositionFunctor {};

template <class T, class Interp, class Functor>
struct BSTInterpolator {
    uint32_t interpolationState;
    T start;
    T end;
    float duration;
    float startTime;
    bool finished;

    void Start(T a_start, T a_end, float a_duration, float a_offset);
    void StartImmediate(T a_start, T a_end);
};

extern uint16_t Workshop_uiCurrentRow;
extern uint64_t appTimer_uiLastTime;
extern const char* pAnimVarNames[4];
extern Actor* pPlayer_2;
extern uint32_t BSUntypedPointerHandle_21_5_hNull;
extern uint8_t Workshop_bMenuModeFlag;
extern uint32_t Workshop_hPlacementItem;
extern SettingT<INISettingCollection> fWorkshopAnimTime;

template <class T, class Interp, class Functor>
inline void BSTInterpolator<T, Interp, Functor>::Start(T a_start, T a_end, float a_duration, float a_offset) {
    start = a_start;
    end = a_end;
    const float currentTime = static_cast<float>(appTimer_uiLastTime);
    duration = a_duration;
    finished = false;
    // STEERING (not queueable): the natural "currentTime - a_duration * a_offset" keeps 0.0f in xmm7 for the whole
    // function (55 rows); this intrinsic form only stops that constant sharing.
    startTime = currentTime - _mm_cvtss_f32(_mm_mul_ss(_mm_set_ss(a_duration), _mm_set_ss(a_offset)));
}

template <class T, class Interp, class Functor>
inline void BSTInterpolator<T, Interp, Functor>::StartImmediate(T a_start, T a_end) {
    start = a_start;
    end = a_end;
    startTime = static_cast<float>(appTimer_uiLastTime);
    duration = 0.0f;
    finished = false;
}

class WorkshopMenu {
protected:
    void LoadDisplay3D(bool reload, bool preserveSelection);
    void UpdateRequirements(bool force);

public:
    void UpdateDisplayName();
    void DPadDown();  // src: PC_PDB_2019 0x140bf1ee0

    uint8_t menuBase[0x20];
    Scaleform::GFx::Value menuObj;
    uint8_t menuData[0x308 - 0x38];
    BSTInterpolator<float, EaseOutInterpolator, GetCurrentPositionFunctor> UpDownGlassAnimationInterpolator;
    BSTInterpolator<float, EaseOutInterpolator, GetCurrentPositionFunctor> LeftRightGlassAnimationInterpolator[4];
    BSTSmartPointer<WorkshopMenuGeometry> spDisplayGeometry;
    uint8_t pad388[0x42E - 0x388];
    bool bInEditMode;
};

void WorkshopMenu::DPadDown() {
    if (!Workshop::CanNavigate()) {
        return;
    }

    if (Workshop_uiCurrentRow != 0) {
        Workshop_uiCurrentRow--;
        UpDownGlassAnimationInterpolator.Start(1.0f, 0.0f, fWorkshopAnimTime.uValue.f, 0.0f);
        menuObj.SetMember("filter", Scaleform::GFx::Value(1u));
    }

    for (unsigned int i = 0; i < 4; ++i) {
        LeftRightGlassAnimationInterpolator[i].StartImmediate(1.0f, 0.0f);
        spDisplayGeometry->SetGraphVariable(BSFixedString(pAnimVarNames[i]), 0.0f);
    }

    {
        Workshop::ContextData context(*pPlayer_2);
        if (Workshop::QNewItemMode()) {
            Workshop::ToggleEditMode(context);
        } else if (Workshop::HasActiveEditItem()) {
            Workshop::CancelActiveEdit(context);
        }
    }

    bInEditMode = false;
    Workshop_bMenuModeFlag = 0;
    Workshop_hPlacementItem = BSUntypedPointerHandle_21_5_hNull;

    LoadDisplay3D(true, false);
    UpdateRequirements(false);
    UpdateDisplayName();
    UIUtils::PlayMenuSound("UIWorkshopModeMenuVerticalBackward");
}
}   // namespace ns_WorkshopMenu_DPadDown

// @f4 0x140bf28f0  game/interface/menus/WorkshopMenu.cpp:2104
namespace ns_WorkshopMenu_UpdateDisplayName {
namespace Scaleform {
namespace GFx {
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VT_TypeMask = 0x8f
    };
    class ObjectInterface {
    public:
        void ObjectRelease(Value *val, void *pobj);
        bool SetMember(void *pdata, const char *name, const Value &value, bool isdobj);
    };
    union ValueUnion {
        const char *pString;
        void *pData;
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(const char *pstring) : pObjectInterface(0), Type(VT_String) { mValue.pString = pstring; }
    ~Value() {
        if (IsManagedValue())
            ReleaseManagedValue();
        Type = VT_Undefined;
    }
    Value &operator=(const char *pstring) {
        if (IsManagedValue())
            ReleaseManagedValue();
        Type = VT_String;
        mValue.pString = pstring;
        return *this;
    }
    ValueType GetType() const { return ValueType(Type & VT_TypeMask); }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return ((Type >> 6) & 1) != 0; }
    void ReleaseManagedValue() {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }
    bool SetMember(const char *name, const Value &value) {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    ObjectInterface *pObjectInterface;
    unsigned int Type;
    ValueUnion mValue;
    unsigned __int64 DataAux;
};
}
}
using Scaleform::GFx::Value;

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    unsigned int uiRefCount;
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long *>(&uiRefCount)); }
    void DecRefCount() {
        if ((_InterlockedDecrement(reinterpret_cast<long *>(&uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
    unsigned int QHandleIndex() const { return uiRefCount >> 11; }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    bool IsSpline() const;
    const char *GetDisplayFullName();
};
template <class T> class NiPointer {
public:
    T *m_pObject;
    NiPointer() : m_pObject(0) {}
    ~NiPointer() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer &operator=(T *pObject) {
        T *pold = m_pObject;
        if (pold != pObject) {
            if (pObject)
                pObject->IncRefCount();
            m_pObject = pObject;
            if (pold)
                pold->DecRefCount();
        }
        return *this;
    }
    operator T *() const { return m_pObject; }
    T *operator->() const { return m_pObject; }
    T &operator*() const { return *m_pObject; }
};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(0) {}
    unsigned int iBits;
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;
template <class Handle> class BSPointerHandleManager {
public:
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle,
                                NiPointer<T> &spSmartPointerOut);
};
// header template: resolves the handle, clears it when it is stale
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut) {
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
            spSmartPointerOut->QHandleIndex() != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = 0;
        }
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut.m_pObject != 0;
}
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> RefHandleManager;

template <class T, class Allocator = BSTArrayHeapAllocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    unsigned int QSize() const { return size; }
};

class TESFullName {
public:
    static const char *GetFullName(const TESForm *apObj);
};
namespace Workshop {
class WorkshopMenuNode {
public:
    TESForm *filterKeyword;
    WorkshopMenuNode *parent;
    BSTArray<WorkshopMenuNode *> children;
    BGSConstructibleObject *recipe;
    BGSConstructibleObject *sourceFormListRecipe;
    TESForm *form;
};
WorkshopMenuNode *GetSelectedWorkshopMenuNode(unsigned int auiRow, unsigned int &auiColumn);
bool ItemNeedsRepair(const TESObjectREFR *apItem);
bool GetPathTextToWorkshopMenuNode(char *pPath, const char *pDelimiter);
unsigned int GetBuildCount(const WorkshopMenuNode &arNode, unsigned int &arStoredCount);
const char *GetRecipeDisplayName(const BGSConstructibleObject &arRecipe);
}
namespace SplineUtils {
void GetEndPointsForSpline(const TESObjectREFR &arSpline, ObjectRefHandle &arhSplineAttachPoint0,
                           unsigned int &arLinkType0, ObjectRefHandle &arhSplineAttachPoint1,
                           unsigned int &arLinkType1);
}
int BSsprintf(char *apDest, unsigned __int64 auiSize, const char *apFormat, ...);

extern unsigned short Workshop_uiCurrentRow;
extern ObjectRefHandle Workshop_hPlacementItem;
extern SettingT<GameSettingCollection> sWireDisplayName;
extern SettingT<GameSettingCollection> sTo;
extern SettingT<GameSettingCollection> sMisc;

class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser {
public:
    Value MenuObj;
};
class WorkshopMenu : public IMenu {
public:
    char menuData[0x3ee];
    bool bInEditMode;

    void UpdateDisplayName();
};

// src: PC_PDB_2019 0x140bf28f0
void WorkshopMenu::UpdateDisplayName() {
    unsigned int uicolumn = 0;
    Workshop::WorkshopMenuNode *pnode = Workshop::GetSelectedWorkshopMenuNode(Workshop_uiCurrentRow, uicolumn);
    TESForm *pkeyword = pnode ? pnode->filterKeyword : 0;
    Value name;
    Value displayPath;
    NiPointer<TESObjectREFR> spref;
    RefHandleManager::GetSmartPointer(Workshop_hPlacementItem, spref);
    bool bneedsRepair = Workshop::ItemNeedsRepair(spref);
    char path[260] = "\0";
    char delimeter[2] = ";";
    if (Workshop::GetPathTextToWorkshopMenuNode(path, delimeter)) {
        displayPath = path;
        MenuObj.SetMember("displayPath", displayPath);
    }
    if (pnode && pnode->children.QSize() > 0) {
        if (spref && spref->IsSpline()) {
            ObjectRefHandle hendpoint1;
            unsigned int linkType1 = 0;
            ObjectRefHandle hendpoint2;
            unsigned int linkType2 = 0;
            SplineUtils::GetEndPointsForSpline(*spref, hendpoint1, linkType1, hendpoint2, linkType2);
            NiPointer<TESObjectREFR> spendpoint1;
            RefHandleManager::GetSmartPointer(hendpoint1, spendpoint1);
            NiPointer<TESObjectREFR> spendpoint2;
            RefHandleManager::GetSmartPointer(hendpoint2, spendpoint2);
            TESObjectREFR *pfirst = spendpoint1;
            TESObjectREFR *psecond = spendpoint2;
            if (spendpoint1 && spendpoint2) {
                if (linkType1 == 1) {
                    pfirst = spendpoint2;
                    psecond = spendpoint1;
                }
                const char *pto = sTo.uValue.str;
                const char *pwire = sWireDisplayName.uValue.str;
                char buffer[512];
                BSsprintf(buffer, 512, "%s: %s %s %s", pwire, pfirst->GetDisplayFullName(), pto,
                          psecond->GetDisplayFullName());
                name = buffer;
            } else {
                name = spref->GetDisplayFullName();
            }
        } else {
            name = spref ? spref->GetDisplayFullName() : "";
        }
        MenuObj.SetMember("displayName", name);
    } else if ((pnode && !pnode->recipe && !bneedsRepair) || bInEditMode) {
        name = bInEditMode ? "" : (pkeyword ? TESFullName::GetFullName(pkeyword) : sMisc.uValue.str);
        MenuObj.SetMember("displayName", name);
    } else if (MenuObj.IsDisplayObject()) {
        char tmpName[260] = "/0";
        unsigned int storedCount = 0;
        unsigned int count = (pnode && pnode->recipe) ? Workshop::GetBuildCount(*pnode, storedCount) : 0;
        bool bhasName = pnode && ((pnode->recipe && Workshop::GetRecipeDisplayName(*pnode->recipe)) ||
                                  (pnode->form && TESFullName::GetFullName(pnode->form)));
        if (count && bhasName) {
            BSsprintf(tmpName, 260, "%s (%u)",
                      (pnode->form && TESFullName::GetFullName(pnode->form) &&
                       strlen(TESFullName::GetFullName(pnode->form)))
                          ? TESFullName::GetFullName(pnode->form)
                          : Workshop::GetRecipeDisplayName(*pnode->recipe),
                      count);
        } else if (spref) {
            strncpy_s(tmpName, 261, spref->GetDisplayFullName() ? spref->GetDisplayFullName() : "", 260);
        } else if (bhasName) {
            strncpy_s(tmpName, 261,
                      (pnode->form && TESFullName::GetFullName(pnode->form) &&
                       strlen(TESFullName::GetFullName(pnode->form)))
                          ? TESFullName::GetFullName(pnode->form)
                          : (pnode->recipe ? Workshop::GetRecipeDisplayName(*pnode->recipe) : ""),
                      260);
        }
        Value arg(tmpName);
        MenuObj.SetMember("displayName", arg);
    }
}
}   // namespace ns_WorkshopMenu_UpdateDisplayName

// @f4 0x140bf30d0  game/interface/menus/WorkshopMenu.cpp:3007
namespace ns_WorkshopMenu_ProcessEvent_UserEventEnabledEvent {
// The thread's memory context.
extern __declspec(thread) uint32_t etMemContextS;

// Files the allocations of its scope under one memory context.
struct Unknown_ContextScope {
    explicit Unknown_ContextScope(uint32_t value) : saved(etMemContextS) { etMemContextS = value; }
    ~Unknown_ContextScope() { etMemContextS = saved; }

    uint32_t saved;
};

// What an event sink tells its source after an event.  src: PC_PDB_2019 (BSEventNotifyControl)
enum BSEventNotifyControl {
    BSEventNotify_Continue = 0,
    BSEventNotify_Stop = 1
};



namespace InterfaceStrings {
const BSFixedString& QWorkshopMenu();  // src: PC_PDB_2019 0x14204ca50
}

// What a menu message asks for; the value names are not known (3 closes the menu).
enum UI_MESSAGE_TYPE {
    UI_MESSAGE_TYPE_3 = 3
};

// The queue of menu messages.  src: PC_PDB_2019 (UIMessageQueue)
class UIMessageQueue {
public:
    void AddMessage(const BSFixedString& arMenuName, UI_MESSAGE_TYPE aeType);  // src: PC_PDB_2019 0x14204cb90
};

extern UIMessageQueue* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;

namespace UserEvents {
// Who changed the enabled user events; the value names are not known.
enum SENDER_ID {
    SENDER_ID_2 = 2
};
}


// The workshop menu.  src: PC_PDB_2019 (WorkshopMenu); only the sink this function belongs to is modelled
class WorkshopMenu : public BSTEventSink<UserEventEnabledEvent> {
public:
    virtual BSEventNotifyControl ProcessEvent(const UserEventEnabledEvent& arEvent, BSTEventSource<UserEventEnabledEvent>*);
};

// Closes the menu when the first user event flag is switched off by anyone but sender 2.
// src: PC_PDB_2019 0x140bf30d0
BSEventNotifyControl WorkshopMenu::ProcessEvent(const UserEventEnabledEvent& arEvent, BSTEventSource<UserEventEnabledEvent>*)
{
    if (arEvent.eSenderID != UserEvents::SENDER_ID_2 && !(arEvent.iNewUserEventFlag & 1) && (arEvent.iOldUserEventFlag & 1)) {
        Unknown_ContextScope scope(0x42);
        UIMessageQueue* pQueue = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
        pQueue->AddMessage(InterfaceStrings::QWorkshopMenu(), UI_MESSAGE_TYPE_3);
    }
    return BSEventNotify_Continue;
}
}   // namespace ns_WorkshopMenu_ProcessEvent_UserEventEnabledEvent

// @f4 0x140bf31c0  game/interface/menus/WorkshopMenu.cpp:2259
namespace ns_WorkshopMenu_InitialLoadDisplay3D {
extern uint8_t Workshop_RootNode[];
extern __declspec(thread) int32_t etMemContextS;

struct MemoryManagerAutoContext
{
    int32_t iPreviousContext;

    explicit MemoryManagerAutoContext(int32_t aiContext)
        : iPreviousContext(etMemContextS)
    {
        etMemContextS = aiContext;
    }

    ~MemoryManagerAutoContext()
    {
        etMemContextS = iPreviousContext;
    }
};

struct LoadDisplay3DFunctor
{
    class WorkshopMenu* pMenu;
};

void Workshop_WorkshopMenuNode_VisitSelectedChildren_lambda_f900566a(void* apNode, LoadDisplay3DFunctor& arLambda, uint16_t ausArg3, bool abArg4, bool abArg5);

class WorkshopMenu
{
protected:
    void InitialLoadDisplay3D();
    void UpdateValidDirectionArrows();
};

// src: PC_PDB_2019 0x140bf31c0
void WorkshopMenu::InitialLoadDisplay3D()
{
    MemoryManagerAutoContext kContext(0x42);
    LoadDisplay3DFunctor lambda = { this };
    Workshop_WorkshopMenuNode_VisitSelectedChildren_lambda_f900566a(Workshop_RootNode, lambda, 0, false, true);
    UpdateValidDirectionArrows();
}
}   // namespace ns_WorkshopMenu_InitialLoadDisplay3D

// @f4 0x140bf3be0  game/interface/menus/WorkshopMenu.cpp:2930
class Unknown_Interface;

// A script value with a type tag; managed values hold a reference through the interface.
class Unknown_Value {
public:
    Unknown_Value() : objectInterface(nullptr), type(0) {}
    ~Unknown_Value();
    bool IsManaged() const { return ((type >> 6) & 1) != 0; }
    void ReleaseManaged();
    void SetBoolean(bool value)
    {
        if (IsManaged()) {
            ReleaseManaged();
        }
        type = 2;
        data.boolean = value;
    }

    Unknown_Interface* objectInterface;
    uint32_t type;
    union {
        void* pointer;
        bool boolean;
    } data;
    uint64_t unk18;
};

class Unknown_Interface {
public:
    void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(Unknown_Value* value, void* data);
};

inline void Unknown_Value::ReleaseManaged()
{
    objectInterface->Scaleform_GFx_Value_ObjectInterface_ObjectRelease(this, data.pointer);
    objectInterface = nullptr;
}

inline Unknown_Value::~Unknown_Value()
{
    if (IsManaged()) {
        ReleaseManaged();
    }
    type = 0;
}

class Unknown_Movie;
class Unknown_Target;
class Unknown_Result;
bool Scaleform_GFx_Value_ObjectInterface_Invoke(Unknown_Movie* movie, Unknown_Target* target, Unknown_Result* result, const char* name, Unknown_Value* args, uint64_t count, bool flag);

bool Workshop_CanGoLeft();
bool Workshop_CanGoRight();
bool Workshop_CanGoUp();
bool Workshop_CanGoDown();

class Unknown {
public:
    bool IsDisplayObject() const { return (flags & 0x8f) == 10; }
    void WorkshopMenu_UpdateValidDirectionArrows();

    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    Unknown_Movie* movie;
    uint32_t flags;
    Unknown_Target* target;
};

// Tells the menu script which directions are currently allowed.  src: STRING "SetValidDirections"
void Unknown::WorkshopMenu_UpdateValidDirectionArrows()
{
    Unknown_Value args[4];
    args[0].SetBoolean(Workshop_CanGoLeft());
    args[1].SetBoolean(Workshop_CanGoRight());
    args[2].SetBoolean(Workshop_CanGoUp());
    args[3].SetBoolean(Workshop_CanGoDown());
    Scaleform_GFx_Value_ObjectInterface_Invoke(movie, target, nullptr, "SetValidDirections", args, 4, IsDisplayObject());
}

// @f4 0x140bf3d80  game/interface/menus/WorkshopMenu.cpp:1714
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_WorkshopMenu_UpdateRequirements {
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

template <int tiIndexBits, int tiAgeBits>
class BSUntypedPointerHandle
{
public:
    unsigned int uiBits;
};

template <class T>
class NiPointer;

template <class T, class THandle>
class BSPointerHandle : public THandle
{
public:
    NiPointer<T> get() const;
};

class Component;
class Keyword;
class ValueInfo;
class ExtraDataList;
class Recipe;
class TESObjectREFR;

class TESFileArray;
class TESForm
{
public:
    virtual ~TESForm();
    void SetTemporary();
    static TESForm* GetFormByNumericID(unsigned int auiFormID);

    TESFileArray* pSourceFiles;         // 0x08
    uint32_t uiFormFlags;       // 0x10
    uint32_t uiFormID;          // 0x14
    uint16_t uiInGameFlags;     // 0x18
    uint8_t cFormType;          // 0x1A
};

// Counts references in the low bits of a word it shares with the handle index.
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long iRefCount;    // 0x08
};

class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(&iRefCount); }
    unsigned int GetHandleIndex() const { return static_cast<unsigned int>(iRefCount) >> 11; }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&iRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const Keyword* apKeyword, const void* apInstanceData) const;
};

class ActorValue;

class ActorValueOwner
{
public:
    inline float QValue(const ValueInfo* ActorValue::* apInfo) const;
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ValueInfo& arInfo) const;
};

template <int N>
class ReferenceInterface
{
public:
    virtual ~ReferenceInterface();
};

class TESObjectREFR : public TESForm, public BSHandleRefObject, public ReferenceInterface<0>, public ReferenceInterface<1>,
    public ReferenceInterface<2>, public ReferenceInterface<3>, public IKeywordFormBase
{
public:
    TESObjectREFR();
    virtual void Reserved1();
    virtual void Reserved2();
    virtual void Reserved3();
    virtual void Reserved4();
    virtual void Reserved5();
    virtual void Reserved6();
    virtual void Reserved7();
    virtual void Reserved8();
    virtual void Reserved9();
    virtual void Reserved10();
    virtual void Reserved11();
    virtual void Reserved12();
    virtual void Reserved13();
    virtual void Reserved14();
    virtual void Reserved15();
    virtual void Reserved16();
    virtual void Reserved17();
    virtual void Reserved18();
    virtual void Reserved19();
    virtual void Reserved20();
    virtual void Reserved21();
    virtual void Reserved22();
    virtual void Reserved23();
    virtual void Reserved24();
    virtual void Reserved25();
    virtual void Reserved26();
    virtual void Reserved27();
    virtual void Reserved28();
    virtual void Reserved29();
    virtual void Reserved30();
    virtual void Reserved31();
    virtual void Reserved32();
    virtual void Reserved33();
    virtual void Reserved34();
    virtual void Reserved35();
    virtual void Reserved36();
    virtual void Reserved37();
    virtual void Reserved38();
    virtual void Reserved39();
    virtual void Reserved40();
    virtual void Reserved41();
    virtual void Reserved42();
    virtual void Reserved43();
    virtual void Reserved44();
    virtual void Reserved45();
    virtual void Reserved46();
    virtual void Reserved47();
    virtual void Reserved48();
    virtual void Reserved49();
    virtual void Reserved50();
    virtual void Reserved51();
    virtual void Reserved52();
    virtual void Reserved53();
    virtual void Reserved54();
    virtual void Reserved55();
    virtual void Reserved56();
    virtual void Reserved57();
    virtual void Reserved58();
    virtual void Reserved59();
    virtual void Reserved60();
    virtual void Reserved61();
    virtual void Reserved62();
    virtual void Reserved63();
    virtual void Reserved64();
    virtual void Reserved65();
    virtual void Reserved66();
    virtual void Reserved67();
    virtual void Reserved68();
    virtual void Reserved69();
    virtual void Reserved70();
    virtual void Reserved71();
    virtual void Reserved72();
    virtual void Reserved73();
    virtual void Reserved74();
    virtual void Reserved75();
    virtual void Reserved76();
    virtual void Reserved77();
    virtual void Reserved78();
    virtual void Reserved79();
    virtual void Reserved80();
    virtual void Reserved81();
    virtual void Reserved82();
    virtual void Reserved83();
    virtual void Reserved84();
    virtual void Reserved85();
    virtual void Reserved86();
    virtual void Reserved87();
    virtual void Reserved88();
    virtual void Reserved89();
    virtual void Reserved90();
    virtual void Reserved91();
    virtual void Reserved92();
    virtual void Reserved93();
    virtual void Reserved94();
    virtual void Reserved95();
    virtual void Reserved96();
    virtual void Reserved97();
    virtual void Reserved98();
    virtual void Reserved99();
    virtual void Reserved100();
    virtual void Reserved101();
    virtual void Reserved102();
    virtual void Reserved103();
    virtual void Reserved104();
    virtual void Reserved105();
    virtual void Reserved106();
    virtual void Reserved107();
    virtual void Reserved108();
    virtual void Reserved109();
    virtual void Reserved110();
    virtual void Reserved111();
    virtual void Reserved112();
    virtual void Reserved113();
    virtual void Reserved114();
    virtual void Reserved115();
    virtual void Reserved116();
    virtual void Reserved117();
    virtual void Reserved118();
    virtual void Reserved119();
    virtual void Reserved120();
    virtual void Reserved121();
    virtual void Reserved122();
    virtual void Reserved123();
    virtual void Reserved124();
    virtual void Reserved125();
    virtual void Reserved126();
    virtual void Reserved127();
    virtual void Reserved128();
    virtual void Reserved129();
    virtual void Reserved130();
    virtual void Reserved131();
    virtual void Reserved132();
    virtual void Reserved133();
    virtual void Reserved134();
    virtual void Reserved135();
    virtual void Reserved136();
    virtual void Reserved137();
    virtual void Reserved138();
    virtual void Reserved139();
    virtual void Reserved140();
    virtual void Reserved141();
    virtual void Reserved142();
    virtual void Reserved143();
    virtual void Reserved144();
    virtual void Reserved145();
    virtual void Reserved146();
    virtual void Reserved147();
    virtual void Reserved148();
    virtual void Reserved149();
    virtual void Reserved150();
    virtual void Reserved151();
    virtual void Reserved152();
    virtual void Reserved153();
    virtual void Reserved154();
    virtual void Reserved155();
    virtual void Reserved156();
    virtual void Reserved157();
    virtual void Reserved158();
    virtual void Reserved159();
    virtual void Reserved160();
    virtual void Reserved161();
    virtual void Reserved162();
    virtual void Reserved163();
    virtual void Reserved164();
    virtual void Reserved165();
    virtual void Reserved166();
    virtual void Reserved167();
    virtual void Reserved168();
    virtual void Reserved169();
    virtual void SetObjectReference(TESForm* apObject);
    virtual void Reserved171();
    virtual void Reserved172();
    virtual void Reserved173();
    virtual void Reserved174();
    virtual void Reserved175();
    virtual void Reserved176();
    virtual void Reserved177();
    virtual void Reserved178();
    virtual void Reserved179();
    virtual void Reserved180();
    virtual void Reserved181();
    virtual void Reserved182();
    virtual void Reserved183();
    virtual void Reserved184();
    virtual void Reserved185();
    virtual void Reserved186();
    virtual void Reserved187();
    virtual void Reserved188();
    virtual void Reserved189();
    virtual void Reserved190();
    virtual void Reserved191();
    virtual bool IsDead(bool abEssential) const;

    static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(0x110, 16, true); }
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, true); }

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();
    bool IsSpline() const;
    unsigned int GetInventoryObjectCount(const Component* apItem) const;
    unsigned int GetComponentItemCount(Component* apComponent, bool abIncludeItems) const;
    const char* GetDisplayFullName();

    ActorValueOwner kActorValues;     // 0x58
    uint64_t uiState[20];             // 0x60
    ExtraDataList* pExtra;                // 0x100
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) { }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    NiPointer& operator=(const NiPointer& arOther) { return Assign(arOther.m_pObject); }
    NiPointer& operator=(T* apObject) { return Assign(apObject); }
    NiPointer& Assign(T* apObject)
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
    T& operator*() const { return *m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};


// One slot of the handle table: the age and in-use bits of its handle, and the object.
struct HandleEntry
{
    enum { INDEX_MASK = 0x1FFFFF, AGE_MASK = 0x3E00000, IN_USE = 0x4000000 };

    unsigned int uiBits;             // 0x0
    BSHandleRefObject* pObject;      // 0x8
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class TManager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arspObject)
    {
        const unsigned int uiBits = arHandle.uiBits;
        if (uiBits != 0)
        {
            const unsigned int uiIndex = uiBits & HandleEntry::INDEX_MASK;
            const unsigned int uiAge = uiBits & HandleEntry::AGE_MASK;
            const HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            arspObject = static_cast<T*>(rEntry.pObject);
            if (!(rEntry.uiBits & HandleEntry::IN_USE) || (rEntry.uiBits & HandleEntry::AGE_MASK) != uiAge
                || arspObject.m_pObject->GetHandleIndex() != uiIndex)
            {
                arHandle.uiBits = 0;
                arspObject = 0;
            }
        }
        else
        {
            arspObject = 0;
        }
        return arspObject.m_pObject != 0;
    }

    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arspObject);
    static void Destroy(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle);
};

template <class T, class THandle>
inline NiPointer<T> BSPointerHandle<T, THandle>::get() const
{
    NiPointer<T> spObject;
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(*this, spObject);
    return spObject;
}

namespace Scaleform
{
namespace GFx
{
class Value
{
public:
    enum ValueType { VT_Undefined = 0, VT_Boolean = 2, VT_Int = 3, VT_UInt = 4, VT_Number = 5, VT_String = 6, VT_Array = 9,
        VT_DisplayObject = 10, VTC_ManagedBit = 0x40, VTC_TypeMask = 0x8F };

    class ObjectInterface
    {
    public:
        bool GetMember(void* apData, const char* apName, Value* apValue, bool abDisplayObject) const;
        bool SetMember(void* apData, const char* apName, const Value& arValue, bool abDisplayObject);
        bool Invoke(void* apData, Value* apResult, const char* apName, const Value* apArguments, size_t auiCount, bool abDisplayObject);
        bool RemoveElements(void* apData, unsigned int auiIndex, int aiCount);
        bool PushBack(void* apData, const Value& arValue);
        void ObjectRelease(Value* apValue, void* apData);
    };

    Value() : pObjectInterface(0), eType(VT_Undefined) { }
    Value(bool abValue) : pObjectInterface(0), eType(VT_Boolean) { mValue.bValue = abValue; }
    Value(unsigned int auiValue) : pObjectInterface(0), eType(VT_UInt) { mValue.uiValue = auiValue; }
    Value(double adValue) : pObjectInterface(0), eType(VT_Number) { mValue.dValue = adValue; }
    Value(const char* apValue) : pObjectInterface(0), eType(VT_String) { mValue.pString = apValue; }
    ~Value()
    {
        if (IsManaged())
        {
            pObjectInterface->ObjectRelease(this, mValue.pData);
            pObjectInterface = 0;
        }
        eType = VT_Undefined;
    }

    bool IsManaged() const { return (static_cast<unsigned char>(eType >> 6) & 1) != 0; }
    bool IsArray() const { return (eType & VTC_TypeMask) == VT_Array; }
    bool IsDisplayObject() const { return (eType & VTC_TypeMask) == VT_DisplayObject; }
    void ChangeType(ValueType aeType)
    {
        if (IsManaged())
        {
            pObjectInterface->ObjectRelease(this, mValue.pData);
            pObjectInterface = 0;
        }
        eType = aeType;
    }
    void SetString(const char* apValue)
    {
        ChangeType(VT_String);
        mValue.pString = apValue;
    }
    bool GetMember(const char* apName, Value* apValue) const { return pObjectInterface->GetMember(mValue.pData, apName, apValue, IsDisplayObject()); }
    bool SetMember(const char* apName, const Value& arValue) { return pObjectInterface->SetMember(mValue.pData, apName, arValue, IsDisplayObject()); }
    bool Invoke(const char* apName) { return pObjectInterface->Invoke(mValue.pData, 0, apName, 0, 0, IsDisplayObject()); }
    bool PushBack(const Value& arValue) { return pObjectInterface->PushBack(mValue.pData, arValue); }
    bool ClearElements() { return pObjectInterface->RemoveElements(mValue.pData, 0, -1); }

    ObjectInterface* pObjectInterface;    // 0x00
    unsigned int eType;                   // 0x08
    union
    {
        void* pData;
        bool bValue;
        unsigned int uiValue;
        double dValue;
        const char* pString;
    } mValue;                             // 0x10
    void* pDataAux;                       // 0x18
};

class Movie
{
public:
    void CreateArray(Value* apValue);
};
}
}

using Scaleform::GFx::Value;

class TESDescription;
class Component;

class BSString
{
public:
    BSString() : pString(0), sLen(0), sMaxLen(0) { }
    ~BSString()
    {
        char* pOld = pString;
        if (pOld)
        {
            MemoryManager::Instance().Deallocate(pOld, false);
            pString = 0;
        }
    }
    const char* QString() const { return pString ? pString : ""; }

    char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

class TESDescription
{
public:
    void Get(BSString* apString, TESForm* apParent);

    uint64_t uiState[3];
};

template <class T, class TAllocator>
class BSTArray : public TAllocator, public BSTArrayBase
{
public:
    const T* begin() const { return size == 0 ? 0 : static_cast<const T*>(this->data); }
    const T* end() const { return size == 0 ? 0 : static_cast<const T*>(this->data) + size; }
};



template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    BSScrapArray() { }
    ~BSScrapArray()
    {
        if (QBuffer())
        {
            Deallocate();
            size = 0;
        }
    }
    typedef BSTArrayIterator<T> iterator;
    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(data) + size); }
};

struct RequiredItem
{
    Component* pComponent;
    unsigned int uiCount;
};

class BGSConstructibleObject
{
public:
    uint64_t uiForm[7];                                             // 0x00
    TESDescription kDescription;                                    // 0x38
    BSTArray<RequiredItem, BSTArrayHeapAllocator>* pRequiredItems;  // 0x50
};

namespace Workshop
{
enum AssignmentCategory : signed char { AC_NONE };

class WorkshopMenuNode
{
public:
    Keyword* pFilterKeyword;                                        // 0x00
    WorkshopMenuNode* pParent;                                      // 0x08
    BSTArray<WorkshopMenuNode*, BSTArrayHeapAllocator> ChildrenA;   // 0x10
    BGSConstructibleObject* pRecipe;                                // 0x28
    void* pEntryData;                                               // 0x30
    TESForm* pForm;                                                 // 0x38
};

WorkshopMenuNode* GetSelectedWorkshopMenuNode(unsigned int auiRow, unsigned int& aruiColumn);
BGSConstructibleObject* GetRecipe(const TESObjectREFR& arRef);
bool IsWorkshopItem(const TESObjectREFR& arRef);
bool IsReferenceWithinBuildableArea(const TESObjectREFR& arWorkshop, const TESObjectREFR& arRef);
bool WorkshopCanScrapRef(const TESObjectREFR& arRef, bool abSilent);
bool QNewItemMode();
bool ItemNeedsRepair(const TESObjectREFR* apRef);
BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > QSharedWorkshopContainer();
const Actor* IsTurret(const TESObjectREFR* apRef);
bool IsMannequin(const TESObjectREFR* apRef);
AssignmentCategory GetAssignmentCategoryForActor(TESObjectREFR& arRef);
bool IsPowered(TESObjectREFR& arRef);
}

namespace PowerUtils
{
bool ItemCanBePowered(const TESObjectREFR& arRef);
bool ItemInterruptsPower(TESObjectREFR& arRef);
}
int PowerUtils_GetLogicOperation(TESObjectREFR* apRef);
void* ExtraDataList_GetOwnerAsRef(const ExtraDataList* apExtra);

class BSGFxShaderFXTarget
{
public:
    void SetToHUDColor(bool abWarning);
};

class ActorValueInfo;
class ActorValue
{
public:
    static ActorValue& QInstance();

    uint64_t uiState[104];
    const ValueInfo* pPowerGenerated;     // 0x340
    ActorValueInfo* pUnused348;
    const ValueInfo* pPowerRequired;      // 0x350
    const ValueInfo* pFood;               // 0x358
    const ValueInfo* pWater;              // 0x360
    const ValueInfo* pSafety;             // 0x368
    uint64_t uiState370[20];
    const ValueInfo* pLogicValue;         // 0x410
};
ActorValue& BSTSingletonImplicit_ActorValue_QInstance();

static_assert(sizeof(TESObjectREFR) == 0x108, "TESObjectREFR");

class WorkshopMenu
{
public:
    struct FXWorkshopMenu
    {
        uint64_t uiState[51];
        BSGFxShaderFXTarget* pSafetyIcon;      // 0x198
        BSGFxShaderFXTarget* pFirstIcon;       // 0x1A0
        BSGFxShaderFXTarget* pSecondIcon;      // 0x1A8
        BSGFxShaderFXTarget* pAssignedIcon;    // 0x1B0
    };

    void UpdateDisplayName();

protected:
    void UpdateRequirements(bool abStringingWire);

public:
    uint64_t uiState[4];                 // 0x000
    Value MenuObj;                       // 0x020
    Scaleform::GFx::Movie* pMovie;       // 0x040
    uint64_t uiState48[126];             // 0x048
    FXWorkshopMenu* pWorkshopMenuBase;   // 0x438
};

enum ItemCardType { ICT_BUILD, ICT_REPAIR, ICT_COMPONENTS, ICT_SCRAP, ICT_LOGIC_GATE, ICT_COUNT };

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

namespace SplineUtils
{
void GetEndPointsForSpline(const TESObjectREFR& arSpline, ObjectRefHandle& arStart, int& ariStartIndex, ObjectRefHandle& arEnd, int& ariEndIndex);
}
namespace UIUtils { void CreateManagedString(Scaleform::GFx::Movie& arMovie, Value* apValue, const char* apString); }
int FormatTextBuffer(char* apBuffer, size_t auiSize, const char* apFormat, ...);
void Scaleform_GFx_Movie_CreateObject(Scaleform::GFx::Movie* apMovie, Value* apValue, const char* apClass, const Value* apArguments, unsigned int auiCount);
extern const char* sIn_uValue_str;    // "Input"
extern const char* sOut_uValue_str;    // "Output"

// The reference at the other end of a wire attached to a logic gate.
inline NiPointer<TESObjectREFR> QWireEnd(const TESObjectREFR& arWire, TESObjectREFR& arGate)
{
    ObjectRefHandle hStart, hEnd;
    hStart.uiBits = 0;
    hEnd.uiBits = 0;
    int iStartIndex = 0;
    int iEndIndex = 0;
    SplineUtils::GetEndPointsForSpline(arWire, hStart, iStartIndex, hEnd, iEndIndex);
    NiPointer<TESObjectREFR> spOther;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hStart.uiBits != arGate.GetHandle().uiBits ? hStart : hEnd, spOther);
    return spOther;
}

// Adds a card entry for every input wire of the gate.
struct LogicGateItems
{
    int operator()(ObjectRefHandle& arWire, unsigned int auiConnectionType) const;

    NiPointer<TESObjectREFR>* pspRef;
    WorkshopMenu* pMenu;
    Value* pEntryList;
};

// Adds a card entry for every output wire of the gate; the first one shows the gate's output.
struct LogicGateCosts
{
    int operator()(ObjectRefHandle& arWire, unsigned int auiConnectionType) const;

    NiPointer<TESObjectREFR>* pspRef;
    WorkshopMenu* pMenu;
    bool* pbEnough;
    float* pfOutput;
    Value* pEntryList;
};

inline int LogicGateItems::operator()(ObjectRefHandle& arWire, unsigned int auiConnectionType) const
{
    if (auiConnectionType == 1)
    {
        NiPointer<TESObjectREFR> spWire;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(arWire, spWire);
        if (spWire && spWire->IsSpline())
        {
            NiPointer<TESObjectREFR> spOther(QWireEnd(*spWire, **pspRef));
            if (spOther)
            {
                char acText[260] = "  ";
                Value kText;
                Value kEntry;
                Scaleform_GFx_Movie_CreateObject(pMenu->pMovie, &kEntry, 0, 0, 0);
                strcpy_s(acText, sizeof(acText), spOther->GetDisplayFullName());
                UIUtils::CreateManagedString(*pMenu->pMovie, &kText, acText);
                kEntry.SetMember("text", kText);
                const bool bOn = Workshop::IsPowered(*spOther) && !PowerUtils::ItemInterruptsPower(*spOther);
                FormatTextBuffer(acText, sizeof(acText), "%s: %s", sIn_uValue_str, bOn ? "1" : "0");
                UIUtils::CreateManagedString(*pMenu->pMovie, &kText, acText);
                kEntry.SetMember("counts", kText);
                pEntryList->PushBack(kEntry);
            }
        }
    }
    return 1;
}

inline int LogicGateCosts::operator()(ObjectRefHandle& arWire, unsigned int auiConnectionType) const
{
    if (auiConnectionType == 2)
    {
        NiPointer<TESObjectREFR> spWire;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(arWire, spWire);
        if (spWire && spWire->IsSpline())
        {
            NiPointer<TESObjectREFR> spOther(QWireEnd(*spWire, **pspRef));
            if (spOther)
            {
                char acText[260] = "  ";
                Value kText;
                Value kEntry;
                Scaleform_GFx_Movie_CreateObject(pMenu->pMovie, &kEntry, 0, 0, 0);
                strcpy_s(acText, sizeof(acText), spOther->GetDisplayFullName());
                UIUtils::CreateManagedString(*pMenu->pMovie, &kText, acText);
                kEntry.SetMember("text", kText);
                if (*pbEnough)
                {
                    *pbEnough = false;
                    FormatTextBuffer(acText, sizeof(acText), "%s: %s", sOut_uValue_str, *pfOutput > 0.0f ? "1" : "0");
                    UIUtils::CreateManagedString(*pMenu->pMovie, &kText, acText);
                    kEntry.SetMember("counts", kText);
                }
                pEntryList->PushBack(kEntry);
            }
        }
    }
    return 1;
}

struct RequirementVisitor
{
    bool* pbScrappable;
    WorkshopMenu* pMenu;
    NiPointer<TESObjectREFR>* pspContainer;
    bool* pbDestroyed;
    NiPointer<TESObjectREFR>* pspRef;
    ItemCardType* peCardType;
    Value* pEntryList;
};
struct PerkVisitor { WorkshopMenu* pMenu; Value* pPerks; };


// A wire attached to a reference, and which of its connections it uses.
struct PowerConnection
{
    unsigned int uiWireID;
    unsigned int uiType;
};



class ExtraPowerLinks : public BSExtraData
{
public:
    enum { EXTRA_TYPE = 0xD0 };

    BSTArray<PowerConnection, BSTArrayHeapAllocator> LinksA;    // 0x18
};


extern ObjectRefHandle BSUntypedPointerHandle_21_5_hNull;    // the null handle

// The extra data of a reference.
class ExtraDataList
{
public:
    template <class TVisitor>
    __forceinline void ForEachPowerLink(const TVisitor& arVisitor) const
    {
        kLock.LockForRead();
        const ExtraPowerLinks* pLinks = static_cast<const ExtraPowerLinks*>(kList.GetExtraData(ExtraPowerLinks::EXTRA_TYPE));
        kLock.UnlockRead();
        if (pLinks)
        {
            for (const PowerConnection *pLink = pLinks->LinksA.begin(), *pEnd = pLinks->LinksA.end(); pLink != pEnd; ++pLink)
            {
                TESObjectREFR* pWire = static_cast<TESObjectREFR*>(TESForm::GetFormByNumericID(pLink->uiWireID));
                ObjectRefHandle hWire = pWire ? pWire->GetHandle() : BSUntypedPointerHandle_21_5_hNull;
                if (arVisitor(hWire, pLink->uiType) != 1)
                    break;
            }
        }
    }
    void ExtraDataList_ForEachPowerLink_lambda_9946887a(const LogicGateItems& arVisitor) const { ForEachPowerLink(arVisitor); }
    void ExtraDataList_ForEachPowerLink_lambda_94233652(const LogicGateCosts& arVisitor) const { ForEachPowerLink(arVisitor); }

    uint64_t uiRefCount;               // 0x00
    BaseExtraList kList;               // 0x08
    mutable BSReadWriteLock kLock;     // 0x20
};
int WorkshopMenu_lambda_2aeb1de8_operator_call(const PerkVisitor* apVisitor, BGSPerk* apPerk);
// A crafting component, or an item a recipe asks for.
class Component
{
public:
    virtual ~Component();
    virtual void ReservedForm1();
    virtual void ReservedForm2();
    virtual void ReservedForm3();
    virtual void ReservedForm4();
    virtual void ReservedForm5();
    virtual void ReservedForm6();
    virtual void ReservedForm7();
    virtual void ReservedForm8();
    virtual void ReservedForm9();
    virtual void ReservedForm10();
    virtual void ReservedForm11();
    virtual void ReservedForm12();
    virtual void ReservedForm13();
    virtual void ReservedForm14();
    virtual void ReservedForm15();
    virtual void ReservedForm16();
    virtual void ReservedForm17();
    virtual void ReservedForm18();
    virtual void ReservedForm19();
    virtual void ReservedForm20();
    virtual void ReservedForm21();
    virtual void ReservedForm22();
    virtual void ReservedForm23();
    virtual void ReservedForm24();
    virtual void ReservedForm25();
    virtual void ReservedForm26();
    virtual void ReservedForm27();
    virtual void ReservedForm28();
    virtual void ReservedForm29();
    virtual void ReservedForm30();
    virtual void ReservedForm31();
    virtual void ReservedForm32();
    virtual void ReservedForm33();
    virtual void ReservedForm34();
    virtual void ReservedForm35();
    virtual void ReservedForm36();
    virtual void ReservedForm37();
    virtual void ReservedForm38();
    virtual void ReservedForm39();
    virtual void ReservedForm40();
    virtual void ReservedForm41();
    virtual void ReservedForm42();
    virtual void ReservedForm43();
    virtual void ReservedForm44();
    virtual void ReservedForm45();
    virtual bool IsInventoryObject() const;

    uint64_t uiForm[2];         // 0x08
    uint16_t uiInGameFlags;     // 0x18
    uint8_t cFormType;          // 0x1A
    uint64_t uiState[15];       // 0x20
    void* pScrapItem;           // 0x98
};

namespace Workshop
{
bool FreeBuild();
unsigned int AdjustScrapComponentCount(const TESObjectREFR& arRef, const Component& arComponent, unsigned int auiCount);
}
bool PlayerCharacter_IsGodMode();
unsigned int GetWorkshopComponentCount(bool abRepair, unsigned int auiCount);
const char* TESFullName_GetFullName_TESForm(const Component* apForm);
class FavoritesManager
{
public:
    bool IsComponentFavorite(const Component* apComponent) const;
};
extern FavoritesManager* BSTSingletonSDMBase_pinstanceS_FavoritesManager;
extern const char* sWorkshopThousandsAbbreviation_uValue_str;    // the suffix for thousands

// Adds one required (or scrapped) item to the card: its name and how many of it the workshop has.
inline unsigned int WorkshopMenu_lambda_5eb2d4b7_operator_call(const RequirementVisitor* apVisitor, Component* apComponent, unsigned int auiCount)
{
    enum { COLOR_ENOUGH = 0xFFFFFF, COLOR_MISSING = 0x888888, FORM_COMPONENT = 8, MAX_NEEDED = 99999, MAX_OWNED = 999999 };

    if (apComponent && auiCount && !(*apVisitor->pbScrappable && apComponent->cFormType == FORM_COMPONENT && !apComponent->pScrapItem))
    {
        Value kEntry;
        Scaleform_GFx_Movie_CreateObject(apVisitor->pMenu->pMovie, &kEntry, 0, 0, 0);

        unsigned int uiOwned = 0;
        if (PlayerCharacter_IsGodMode() || Workshop::FreeBuild())
        {
            uiOwned = 999;
        }
        else if (*apVisitor->pspContainer)
        {
            if (apComponent->IsInventoryObject())
                uiOwned = (*apVisitor->pspContainer)->GetInventoryObjectCount(apComponent);
            if (apComponent->cFormType == FORM_COMPONENT)
                uiOwned += (*apVisitor->pspContainer)->GetComponentItemCount(apComponent, true);
        }

        unsigned int uiNeeded = auiCount;
        if (*apVisitor->pbDestroyed)
            uiNeeded = GetWorkshopComponentCount(true, auiCount);
        else if (*apVisitor->pbScrappable)
            uiNeeded = Workshop::AdjustScrapComponentCount(**apVisitor->pspRef, *apComponent, auiCount);

        if (*apVisitor->peCardType != ICT_SCRAP)
        {
            char acText[260] = "  ";
            Value kText;
            const unsigned int uiNameColor = *apVisitor->pbScrappable || uiOwned >= uiNeeded ? COLOR_ENOUGH : COLOR_MISSING;
            FormatTextBuffer(acText, sizeof(acText), "<font color='#%.6X'>%s</font>", uiNameColor, TESFullName_GetFullName_TESForm(apComponent));
            UIUtils::CreateManagedString(*apVisitor->pMenu->pMovie, &kText, acText);
            kEntry.SetMember("text", kText);
            kEntry.SetMember("taggedForSearch", BSTSingletonSDMBase_pinstanceS_FavoritesManager->IsComponentFavorite(apComponent));

            if (uiNeeded > MAX_NEEDED)
                uiNeeded = MAX_NEEDED;
            if (uiOwned > MAX_OWNED)
                uiOwned = MAX_OWNED;
            const unsigned int uiCountColor = uiOwned < uiNeeded ? COLOR_MISSING : COLOR_ENOUGH;
            if (*apVisitor->pbScrappable)
                FormatTextBuffer(acText, sizeof(acText), "<font color='#%.6X'>%u</font>", COLOR_ENOUGH, uiNeeded);
            else if (uiOwned < 10000)
                FormatTextBuffer(acText, sizeof(acText), "<font color='#%.6X'>%u/%u</font>", uiCountColor, uiOwned, uiNeeded);
            else
                FormatTextBuffer(acText, sizeof(acText), "<font color='#%.6X'>%u%s/%u</font>", uiCountColor, uiOwned / 1000, sWorkshopThousandsAbbreviation_uValue_str, uiNeeded);
            UIUtils::CreateManagedString(*apVisitor->pMenu->pMovie, &kText, acText);
            kEntry.SetMember("counts", kText);
            apVisitor->pEntryList->PushBack(kEntry);
        }
    }
    return 1;
}

namespace nsWorkshopMenu { void CollectPerksFromRecipe(const BGSConstructibleObject& arRecipe, BSScrapArray<BGSPerk*>& arPerks); }
void Scaleform_GFx_Movie_CreateObject(Scaleform::GFx::Movie* apMovie, Value* apValue, const char* apClass, const Value* apArguments, unsigned int auiCount);

struct MessageSetting { void* pVtable; const char* pText; };
extern MessageSetting* ItemCardTextSettings[ICT_COUNT];
extern const char* Workshop_ppAssignmentIconFrameNames[];
extern BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > Workshop_hPlacementItem;
extern BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > Workshop_hCurrentWorkshop;
extern unsigned short Workshop_uiCurrentRow;
extern Workshop::WorkshopMenuNode Workshop_WireNode;
extern const Keyword* WorkShopObject_DO_pForm;
extern const ValueInfo* WorkshopBonusHappiness_DO_pForm;

inline TESObjectREFR* AsActor(TESObjectREFR* apRef) { return apRef->cFormType == 0x41 ? apRef : 0; }
inline const char* QCardText(ItemCardType aeType) { return aeType < ICT_COUNT ? ItemCardTextSettings[static_cast<unsigned int>(aeType)]->pText : ""; }

inline const ValueInfo& QInfo(const ValueInfo* ActorValue::* apInfo)
{
    return *(BSTSingletonImplicit_ActorValue_QInstance().*apInfo);
}

inline float ActorValueOwner::QValue(const ValueInfo* ActorValue::* apInfo) const
{
    const ValueInfo& rInfo = *(BSTSingletonImplicit_ActorValue_QInstance().*apInfo);
    return GetActorValue(rInfo);
}

inline float QActorValue(const TESObjectREFR& arRef, const ValueInfo* ActorValue::* apInfo)
{
    const ValueInfo& rInfo = *(BSTSingletonImplicit_ActorValue_QInstance().*apInfo);
    return arRef.kActorValues.GetActorValue(rInfo);
}

typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> RefHandleManager;

// src: PC_PDB_2019 0x140bf3d80
inline bool HasAssignedWorker(const TESObjectREFR& arRef)
{
    const ExtraDataList* const pextra = arRef.pExtra;
    return ExtraDataList_GetOwnerAsRef(pextra) != 0;
}

void WorkshopMenu::UpdateRequirements(bool abStringingWire)
{
    ItemCardType cardType = ICT_BUILD;
    Value entryList;
    MenuObj.GetMember("requirements", &entryList);
    if (entryList.IsArray())
        entryList.ClearElements();

    unsigned int uicolumn = 0;
    NiPointer<TESObjectREFR> spref;
    RefHandleManager::GetSmartPointer(Workshop_hPlacementItem, spref);
    Workshop::WorkshopMenuNode* pNode = abStringingWire ? &Workshop_WireNode : Workshop::GetSelectedWorkshopMenuNode(Workshop_uiCurrentRow, uicolumn);
    BGSConstructibleObject* pRefRecipe = spref ? Workshop::GetRecipe(*spref) : 0;
    BGSConstructibleObject* pRecipe = !spref || (pNode->pRecipe && pNode->pRecipe == pRefRecipe) ? pNode->pRecipe : 0;

    NiPointer<TESObjectREFR> spworkshop;
    RefHandleManager::GetSmartPointer(Workshop_hCurrentWorkshop, spworkshop);

    bool scrappable = false;
    if (spref && Workshop::IsWorkshopItem(*spref) && PowerUtils_GetLogicOperation(spref))
    {
        cardType = ICT_LOGIC_GATE;
    }
    else if (!pRecipe && spref)
    {
        scrappable = Workshop::IsReferenceWithinBuildableArea(*spworkshop, *spref) && Workshop::WorkshopCanScrapRef(*spref, false)
            && !Workshop::QNewItemMode();
        if (scrappable)
            cardType = ICT_SCRAP;
    }

    bool bdestroyed = spref && !AsActor(spref) && Workshop::ItemNeedsRepair(spref);
    if (bdestroyed)
        cardType = ICT_REPAIR;

    if (cardType == ICT_LOGIC_GATE)
    {
        LogicGateItems kItems = { &spref, this, &entryList };
        spref->pExtra->ExtraDataList_ForEachPowerLink_lambda_9946887a(kItems);

        bool bEnough = true;
        float output = spref->kActorValues.QValue(&ActorValue::pLogicValue);
        LogicGateCosts kCosts = { &spref, this, &bEnough, &output, &entryList };
        spref->pExtra->ExtraDataList_ForEachPowerLink_lambda_94233652(kCosts);

        MenuObj.SetMember("requirements", entryList);
        MenuObj.SetMember("requirementsText", QCardText(cardType));
        UpdateDisplayName();
    }
    else if (cardType != ICT_SCRAP && (pRecipe || bdestroyed))
    {
        if (!pRecipe)
            pRecipe = Workshop::GetRecipe(*spref);

        if (pRecipe)
        {
            NiPointer<TESObjectREFR> spworkshopsharedcont = Workshop::QSharedWorkshopContainer().get();
            RequirementVisitor kVisitor = { &scrappable, this, &spworkshopsharedcont, &bdestroyed, &spref, &cardType, &entryList };
            if (pRecipe->pRequiredItems)
            {
                const BSTArray<RequiredItem, BSTArrayHeapAllocator>& rItems = *pRecipe->pRequiredItems;
                for (const RequiredItem *pItem = rItems.begin(), *pEnd = rItems.end(); pItem != pEnd; ++pItem)
                {
                    if (!WorkshopMenu_lambda_5eb2d4b7_operator_call(&kVisitor, pItem->pComponent, pItem->uiCount))
                        break;
                }
            }
        }
        else
        {
            MenuObj.Invoke("HideRequirements");
        }

        MenuObj.SetMember("requirements", entryList);
        MenuObj.SetMember("requirementsText", QCardText(cardType));
        UpdateDisplayName();
    }
    else
    {
        MenuObj.Invoke("HideRequirements");
    }

    const bool bPreview = !spref && pNode->ChildrenA.size == 0 && pNode->pForm;
    NiPointer<TESObjectREFR> spPreview;
    if (bPreview)
    {
        spPreview = new TESObjectREFR;
        spPreview->SetTemporary();
        spPreview->SetObjectReference(pNode->pForm);
        spref = spPreview;
    }

    if (spref)
    {
        Value obj;
        Scaleform_GFx_Movie_CreateObject(pMovie, &obj, 0, 0, 0);

        bool bAssigned = false;
        if (AsActor(spref) && !Workshop::IsTurret(spref) && !Workshop::IsMannequin(spref) && !spref->IsDead(true))
        {
            const Workshop::AssignmentCategory eCategory = Workshop::GetAssignmentCategoryForActor(*spref);
            obj.SetMember("assignedTo", Workshop_ppAssignmentIconFrameNames[static_cast<unsigned int>(eCategory)]);
            pWorkshopMenuBase->pAssignedIcon->SetToHUDColor(eCategory == Workshop::AC_NONE);
            bAssigned = true;
        }

        const bool bRequiresWorker = spref->HasKeyword(WorkShopObject_DO_pForm, 0);
        obj.SetMember("requiresWorker", bRequiresWorker);
        const float fPowerRequired = QActorValue(*spref, &ActorValue::pPowerRequired);
        obj.SetMember("powerRequired", static_cast<unsigned int>(fPowerRequired));
        const bool bPowerRequired = PowerUtils::ItemCanBePowered(*spref);
        obj.SetMember("bpowerRequired", bPowerRequired);
        const float fPowerGenerated = QActorValue(*spref, &ActorValue::pPowerGenerated);
        obj.SetMember("powerGenerated", static_cast<unsigned int>(fPowerGenerated));
        const float fFood = QActorValue(*spref, &ActorValue::pFood);
        obj.SetMember("foodCount", static_cast<double>(fFood));
        const float fWater = QActorValue(*spref, &ActorValue::pWater);
        obj.SetMember("waterCount", static_cast<unsigned int>(fWater));
        const float fSafety = spref->kActorValues.QValue(&ActorValue::pSafety);
        obj.SetMember("safetyCount", static_cast<unsigned int>(!(fSafety >= 0.0f) ? 0.0f : fSafety));
        obj.SetMember("showSafetyWarning", !(fSafety >= 0.0f));

        float fHappiness = 0.0f;
        const ValueInfo* const pHappiness = WorkshopBonusHappiness_DO_pForm;
        if (pHappiness && WorkshopBonusHappiness_DO_pForm)
        {
            fHappiness = spref->kActorValues.GetActorValue(*pHappiness);
            obj.SetMember("happyCount", static_cast<unsigned int>(fHappiness));
        }

        if (bAssigned || bRequiresWorker || bPowerRequired
            || fPowerGenerated + fPowerRequired + fFood + fWater + fSafety + fHappiness > 0.0f)
        {
            MenuObj.SetMember("showIconCard", obj);
            const bool bPowerWarning = !Workshop::QNewItemMode() && bPowerRequired && !Workshop::IsPowered(*spref);
            const bool bWorkerWarning = !bPreview && !Workshop::QNewItemMode() && !HasAssignedWorker(*spref);
            if (bPowerRequired)
            {
                pWorkshopMenuBase->pFirstIcon->SetToHUDColor(bPowerWarning);
                if (bRequiresWorker)
                    pWorkshopMenuBase->pSecondIcon->SetToHUDColor(bWorkerWarning);
            }
            else if (bRequiresWorker)
            {
                pWorkshopMenuBase->pFirstIcon->SetToHUDColor(bWorkerWarning);
            }
        }
        else
        {
            MenuObj.Invoke("HideIconCard");
        }
        pWorkshopMenuBase->pSafetyIcon->SetToHUDColor(fSafety < 0.0f);
    }
    else
    {
        MenuObj.Invoke("HideIconCard");
    }
    UpdateDisplayName();

    Value descriptionText;
    if (pRecipe)
    {
        BSScrapArray<BGSPerk*> perksA;
        nsWorkshopMenu::CollectPerksFromRecipe(*pRecipe, perksA);
        Value tmpArray;
        pMovie->CreateArray(&tmpArray);
        PerkVisitor kVisitor = { this, &tmpArray };
        for (BSScrapArray<BGSPerk*>::iterator first = perksA.begin(), last = perksA.end(); first != last; ++first)
        {
            if (WorkshopMenu_lambda_2aeb1de8_operator_call(&kVisitor, *first) != 1)
                break;
        }
        MenuObj.SetMember("perkData", tmpArray);

        BSString tmpString;
        pRecipe->kDescription.Get(&tmpString, 0);
        descriptionText.SetString(tmpString.QString());
        MenuObj.SetMember("descriptionText", descriptionText);
    }
    else
    {
        MenuObj.Invoke("HidePerkPanels");
        descriptionText.SetString("");
        MenuObj.SetMember("descriptionText", descriptionText);
    }
    MenuObj.Invoke("PositionItemCardInformation");

    if (bPreview)
        RefHandleManager::Destroy(spPreview->GetHandle());
}
}   // namespace ns_WorkshopMenu_UpdateRequirements
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140bf5a60  game/interface/menus/WorkshopMenu.cpp:2546
namespace ns_WorkshopMenu_SetItemCount {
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
        VT_DisplayObject = 10,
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
        // Scaleform::GFx::Value::ObjectInterface::ObjectAddRef  // src: modding community (Buffout 4 PDB)
        void Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: modding community (Buffout 4 PDB)
        void ObjectRelease(Value* value, void* data);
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

    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    bool GetBool() const { return mValue.BValue; }
    const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(this, mValue.pData);
    }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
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

// The workshop build menu.  src: RTTI
class WorkshopMenu {
public:
    // WorkshopMenu::SetItemCount  // src: modding community (Buffout 4 PDB)
    void SetItemCount(uint32_t count);

    uint8_t pad000[0x20];  // src: reasoned (the menu object starts at +0x20)
    Scaleform::GFx::Value menuObj;
};

// Tells the menu movie how many items to show.  src: modding community (Buffout 4 PDB)
void WorkshopMenu::SetItemCount(uint32_t auiCount)
{
    Scaleform::GFx::Value args(auiCount);
    menuObj.Invoke("SetItemCount", 0, &args, 1);
}
}   // namespace ns_WorkshopMenu_SetItemCount

// @f4 0x140bf5ef0  game/interface/menus/WorkshopMenu.cpp:2418
namespace ns_WorkshopMenu_UpdateHappinessBar {
class BSHandleRefObject
{
public:
    void DecRef()
    {
        if ((_InterlockedDecrement(&handleRefCount) & 0x3ff) == 0) {
            DeleteThis();
        }
    }
    virtual ~BSHandleRefObject();

protected:
    virtual void DeleteThis();

private:
    long handleRefCount;
};

class TESObjectREFR
{
public:
    unsigned char formData[0x20];
    BSHandleRefObject handleRefObject;

    void DecRef() { handleRefObject.DecRef(); }
};

template <class T>
class NiPointer
{
public:
    NiPointer() : object(nullptr) {}
    NiPointer(NiPointer&& other) : object(other.object) { other.object = nullptr; }
    static NiPointer Adopt(T* object) { return NiPointer(object); }
    ~NiPointer()
    {
        if (object) {
            object->DecRef();
        }
    }
    T* get() const { return object; }

private:
    explicit NiPointer(T* object) : object(object) {}
    T* object;
};

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
    uint32_t value;
};

template <class T, class Storage = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
    Storage handle;
};


template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T>&, NiPointer<T>&);
};

template <class Interface>
class BSPointerHandleSmartPointer
{
public:
    explicit BSPointerHandleSmartPointer(BSPointerHandle<TESObjectREFR>& handle) : pointer(Acquire(handle)) {}

    TESObjectREFR* get() const { return pointer.get(); }

private:
    static NiPointer<TESObjectREFR> Acquire(BSPointerHandle<TESObjectREFR>& handle)
    {
        // The lookup hands ownership of its reference to this smart pointer.
        typedef NiPointer<TESObjectREFR> Reference;
        std::aligned_storage<sizeof(Reference), __alignof(Reference)>::type storage;
        Reference* result = new (&storage) Reference;
        Interface::GetSmartPointer(handle, *result);
        return Reference::Adopt(result->get());
    }

    NiPointer<TESObjectREFR> pointer;
};

namespace Scaleform
{
namespace GFx
{
class Value
{
public:
    class ObjectInterface
    {
    public:
        bool SetMember(void* object, const char* name, const Value& value, bool isDisplayObject);
        void ObjectRelease(Value* value, void* object);
    };

    Value(bool value) : objectInterface(nullptr), type(kBoolean) { data.boolean = value; }
    Value(int value) : objectInterface(nullptr), type(kInt) { data.integer = value; }
    Value(unsigned int value) : objectInterface(nullptr), type(kUInt) { data.unsignedInteger = value; }
    Value(double value) : objectInterface(nullptr), type(kNumber) { data.number = value; }

    ~Value()
    {
        if (IsManagedValue()) {
            objectInterface->ObjectRelease(this, data.object);
        }
    }

    bool SetMember(const char* name, const Value& value) const
    {
        return objectInterface->SetMember(data.object, name, value, (type & kTypeMask) == kDisplayObject);
    }

private:
    bool IsManagedValue() const { return (type & kManagedFlag) != 0; }

    enum ValueType
    {
        kBoolean = 2,
        kInt = 3,
        kUInt = 4,
        kNumber = 5,
        kDisplayObject = 10,
        kTypeMask = 0x8f,
        kManagedFlag = 0x40
    };

    ObjectInterface* objectInterface;
    ValueType type;
    union
    {
        bool boolean;
        int integer;
        unsigned int unsignedInteger;
        double number;
        void* object;
    } data;
    void* dataAux;
};
}
}

enum HUDColorTypes
{
    kHUDColorGameplay = 2,
    kHUDColorWarning = 6
};

class BSGFxShaderFXTarget
{
public:
    void SetToHUDColor(bool warning);
    void CreateAndSetFiltersToHUD(HUDColorTypes color, float multiplier);
};

class WorkshopMenu
{
protected:
    void UpdateHappinessBar();

private:
    class FXWorkshopMenu
    {
    public:
        unsigned char displayData[0x110];
        BSGFxShaderFXTarget* foodIndicator;
        BSGFxShaderFXTarget* waterIndicator;
        BSGFxShaderFXTarget* powerIndicator;
        BSGFxShaderFXTarget* safetyIndicator;
        BSGFxShaderFXTarget* bedsIndicator;
        unsigned char otherIndicators[0x18];
        BSGFxShaderFXTarget* happinessTargetIndicator;
        BSGFxShaderFXTarget* sizeIndicator;
    };

    unsigned char menuHeader[0x20];
    Scaleform::GFx::Value menuObject;
    unsigned char menuData[0x3e0];
    double lastBudgetFraction;
    unsigned char budgetData[0x10];
    FXWorkshopMenu* fxMenu;
};

namespace Workshop
{
int GetFoodRating(const TESObjectREFR& workshop);
int GetWaterRating(const TESObjectREFR& workshop);
int GetSafetyRating(const TESObjectREFR& workshop);
int GetBedsRating(const TESObjectREFR& workshop);
int GetHappinessTarget(const TESObjectREFR& workshop);
int GetPowerRating(const TESObjectREFR& workshop);
float GetBudgetFraction();
bool ShouldHideHappinessBar(TESObjectREFR& workshop);
}

namespace SendHUDMessage
{
void ShowHUDMessage(const char* message, const char* sound, bool, bool);
}

extern "C" {
extern BSPointerHandle<TESObjectREFR> Workshop_hCurrentWorkshop;
extern unsigned int LastHappinessBarData;
extern unsigned int LastHappinessBarData_food;
extern unsigned int LastHappinessBarData_water;
extern unsigned int LastHappinessBarData_beds;
extern unsigned int LastHappinessBarData_safety;
extern unsigned int LastHappinessBarData_population;
extern unsigned int LastHappinessBarData_happiness;
extern int LastHappinessBarData_foodRating;
extern int LastHappinessBarData_waterRating;
extern int LastHappinessBarData_safetyRating;
extern int LastHappinessBarData_happinessTarget;
extern int LastHappinessBarData_bedsRating;
extern bool LastHappinessBarData_firstTime;
extern const char* sWorkshopCanBuildNoMore_uValue_str;

unsigned int Workshop_GetGeneratedPower(const TESObjectREFR& workshop); // Power count.
unsigned int Workshop_GetFood(const TESObjectREFR& workshop); // Food count.
unsigned int Workshop_GetWater(const TESObjectREFR& workshop); // Water count.
unsigned int Workshop_GetBeds(const TESObjectREFR& workshop); // Beds count.
unsigned int Workshop_GetSafety(const TESObjectREFR& workshop); // Safety count.
unsigned int Workshop_GetPopulation(const TESObjectREFR& workshop); // Population.
unsigned int Workshop_GetHappiness(const TESObjectREFR& workshop); // Happiness.
}

// src: shared symbol map
void WorkshopMenu::UpdateHappinessBar()
{
    const BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > workshopPointer(
        Workshop_hCurrentWorkshop);
    TESObjectREFR* const workshop = workshopPointer.get();
    if (!workshop) {
        return;
    }

    const unsigned int power = Workshop_GetGeneratedPower(*workshop);
    const unsigned int food = Workshop_GetFood(*workshop);
    const unsigned int water = Workshop_GetWater(*workshop);
    const unsigned int beds = Workshop_GetBeds(*workshop);
    const unsigned int safety = Workshop_GetSafety(*workshop);
    const unsigned int people = Workshop_GetPopulation(*workshop);
    const unsigned int happiness = Workshop_GetHappiness(*workshop);
    const int foodRating = Workshop::GetFoodRating(*workshop);
    const int waterRating = Workshop::GetWaterRating(*workshop);
    const int safetyRating = Workshop::GetSafetyRating(*workshop);
    const int bedsRating = Workshop::GetBedsRating(*workshop);
    const int happinessTarget = Workshop::GetHappinessTarget(*workshop);

    if (LastHappinessBarData_firstTime || LastHappinessBarData != power) {
        menuObject.SetMember("powerCount", power);
    }
    if (LastHappinessBarData_firstTime || LastHappinessBarData_food != food) {
        menuObject.SetMember("foodCount", food);
    }
    if (LastHappinessBarData_firstTime || LastHappinessBarData_water != water) {
        menuObject.SetMember("waterCount", water);
    }
    if (LastHappinessBarData_firstTime || LastHappinessBarData_beds != beds) {
        menuObject.SetMember("bedsCount", beds);
    }
    if (LastHappinessBarData_firstTime || LastHappinessBarData_safety != safety) {
        menuObject.SetMember("safetyCount", safety);
    }
    if (LastHappinessBarData_firstTime || LastHappinessBarData_population != people) {
        menuObject.SetMember("peopleCount", people);
    }
    if (LastHappinessBarData_firstTime || LastHappinessBarData_happiness != happiness) {
        menuObject.SetMember("happyCount", happiness);
    }
    if (LastHappinessBarData_firstTime || LastHappinessBarData_happinessTarget != happinessTarget) {
        menuObject.SetMember("happyTarget", happinessTarget);
        fxMenu->happinessTargetIndicator->SetToHUDColor(happinessTarget <= 0);
    }
    if (LastHappinessBarData_firstTime || LastHappinessBarData_foodRating != foodRating) {
        fxMenu->foodIndicator->SetToHUDColor(foodRating < 0);
    }
    if (LastHappinessBarData_firstTime || LastHappinessBarData_waterRating != waterRating) {
        fxMenu->waterIndicator->SetToHUDColor(waterRating < 0);
    }
    if (LastHappinessBarData_firstTime || LastHappinessBarData_safety != safety || LastHappinessBarData_population != people) {
        fxMenu->safetyIndicator->SetToHUDColor(safety < people);
    }
    if (LastHappinessBarData_firstTime || LastHappinessBarData_bedsRating != bedsRating) {
        fxMenu->bedsIndicator->SetToHUDColor(bedsRating < 0);
    }

    double budgetFraction = Workshop::GetBudgetFraction();
    if (budgetFraction > 1.0) {
        budgetFraction = 1.0;
    } else if (!(budgetFraction >= 0.0)) {
        budgetFraction = 0.0;
    }
    menuObject.SetMember("size", budgetFraction);

    if (budgetFraction >= 1.0) {
        if (lastBudgetFraction < 1.0) {
            SendHUDMessage::ShowHUDMessage(sWorkshopCanBuildNoMore_uValue_str, "UIMenuCancel", true, true);
        }
        fxMenu->sizeIndicator->CreateAndSetFiltersToHUD(kHUDColorWarning, 1.0f);
    } else if (budgetFraction >= 0.9) {
        fxMenu->sizeIndicator->CreateAndSetFiltersToHUD(kHUDColorWarning, 1.0f);
    } else {
        fxMenu->sizeIndicator->CreateAndSetFiltersToHUD(kHUDColorGameplay, 1.0f);
    }
    lastBudgetFraction = budgetFraction;
    BSGFxShaderFXTarget* powerIndicator = fxMenu->powerIndicator;
    powerIndicator->SetToHUDColor(Workshop::GetPowerRating(*workshop) < 0);
    menuObject.SetMember("happinessBarVisible", !Workshop::ShouldHideHappinessBar(*workshop));

    LastHappinessBarData = power;
    LastHappinessBarData_food = food;
    LastHappinessBarData_water = water;
    LastHappinessBarData_beds = beds;
    LastHappinessBarData_safety = safety;
    LastHappinessBarData_population = people;
    LastHappinessBarData_happiness = happiness;
    LastHappinessBarData_foodRating = foodRating;
    LastHappinessBarData_waterRating = waterRating;
    LastHappinessBarData_safetyRating = safetyRating;
    LastHappinessBarData_happinessTarget = happinessTarget;
    LastHappinessBarData_bedsRating = bedsRating;
    LastHappinessBarData_firstTime = false;
}
}   // namespace ns_WorkshopMenu_UpdateHappinessBar

// @f4 0x140bf78f0  game/interface/menus/WorkshopMenu.cpp:920
namespace ns_WorkshopMenuGeometry_SetGeometryAlpha {
class BSFixedString
{
public:
    const char* data;
    BSFixedString(const char* apString);
    ~BSFixedString();
};

class BSEffectShaderMaterial
{
public:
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
    uint32_t kBaseColor_b;
    float fAlpha;
};

class BSShaderProperty
{
public:
    virtual ~BSShaderProperty();
    uint64_t unk08;
    uint64_t m_kName_pData;
    uint64_t m_spControllers_m_pObject;
    uint64_t pExtra;
    uint64_t unk28;
    uint64_t ulFlags;
    uint64_t kRenderPassList_pPassList;
    uint64_t kDebugRenderPassList_pPassList;
    uint64_t pFadeNode;
    uint64_t pEffectData;
    BSEffectShaderMaterial* pMaterial;
};

class BSEffectShaderProperty : public BSShaderProperty
{
public:
};

class NiNode;
class BSGeometry;

class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void VFunc18();
    virtual NiNode* IsNode();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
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
    virtual NiAVObject* GetObjectByName(const BSFixedString& arName);
};

class NiNode : public NiAVObject
{
public:
    uint64_t unk08[36];
    NiAVObject** pChildren;
};

class BSGeometry : public NiAVObject
{
public:
    uint64_t unk08[38];
    BSShaderProperty* pShaderProperty;
};

class SimpleAnimationGraphManagerHolder
{
public:
    uint64_t unk00;
    uint64_t spAnimationGraphManager_pPtr;
    uint64_t spLoadingTask_m_pObject;
};


class WorkshopMenuGeometry : public SimpleAnimationGraphManagerHolder, public BSIntrusiveRefCounted
{
public:
    NiNode* spdbGlass;
    NiNode* spDisplay3DRoot;

    void SetGeometryAlpha(const char* apName, float afAlpha);
};

// src: PC_PDB_2019 0x140bf78f0
void WorkshopMenuGeometry::SetGeometryAlpha(const char* apName, float afAlpha)
{
    NiNode* pGlass = spdbGlass;
    NiAVObject* pObject = pGlass->GetObjectByName(BSFixedString(apName));
    if (pObject)
    {
        BSGeometry* pGeom = pObject->IsNode() ? pObject->IsNode()->pChildren[0]->IsGeometry() : pObject->IsGeometry();
        if (pGeom)
        {
            BSEffectShaderProperty* pEffect = dynamic_cast<BSEffectShaderProperty*>(pGeom->pShaderProperty);
            if (pEffect)
            {
                pEffect->pMaterial->fAlpha = afAlpha;
            }
        }
    }
}
}   // namespace ns_WorkshopMenuGeometry_SetGeometryAlpha

// @f4 0x140bf8260  game/interface/menus/WorkshopMenu.cpp:1042
namespace ns_Workshop_CanNavigate {

// An object that handles can point at; the low 10 bits of its count are references.  src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

// A placed reference.  src: PC_PDB_2019 (TESObjectREFR bases)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
};


// The player.  src: PC_PDB_2019 PlayerCharacter
class PlayerCharacter : public Actor {
public:
    // src: f4decomp_symbols.json (PlayerCharacter::GetActorDoingPlayerCommand)
    Actor* GetActorDoingPlayerCommand();
};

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
    BSUntypedPointerHandle() : iBits(0) {}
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
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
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
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// The player.
extern PlayerCharacter* pPlayer_2;

namespace Workshop {
// src: f4decomp_symbols.json (Workshop::HasActiveEditItem)
bool HasActiveEditItem();
// src: f4decomp_symbols.json (Workshop::QNewItemMode)
bool QNewItemMode();
bool CanNavigate();
}

// The workshop's last highlighted reference.
extern BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > Workshop_hLastPlacedSplineMarker;

// Whether the workshop menu may navigate: nothing is highlighted, no item is being edited (outside new item mode) and
// the player is not commanding an actor.
// src: PC_PDB_2019 0x140bf8260
bool Workshop::CanNavigate()
{
    NiPointer<TESObjectREFR> splast;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(Workshop_hLastPlacedSplineMarker, splast);
    return !splast && (!HasActiveEditItem() || QNewItemMode()) && !pPlayer_2->GetActorDoingPlayerCommand();
}
}   // namespace ns_Workshop_CanNavigate

// @f4 0x140bf9040  game/interface/menus/WorkshopMenu.cpp:2024
namespace ns_WorkshopMenu_lambda_2aeb1de8_operator_call {
namespace BSStringPool { class Entry; }


namespace BSContainer
{
    enum ForEachResult { Stop = 0, Continue = 1 };   // value names are guesses
}

namespace Scaleform {
template <class T> class Ptr
{
public:
    T* GetPtr() const { return pObject; }
private:
    T* pObject;
};

namespace GFx {
class Movie;

class Value
{
public:
    enum ValueType {
        VT_Undefined = 0, VT_Boolean = 2, VT_Int = 4, VT_String = 6, VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40, VTC_TypeMask = 0x8f
    };
    class ObjectInterface
    {
    public:
        bool SetMember(void* pdata, const char* name, const Value& value, bool isdobj);
        bool PushBack(void* pdata, const Value& value);
        void ObjectRelease(Value* val, void* pobj);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(int v) : pObjectInterface(0), Type(VT_Int) { mValue.IValue = v; }
    Value(const char* ps) : pObjectInterface(0), Type(VT_String) { mValue.pString = ps; }
    ~Value()
    {
        if (IsManagedValue())
            ReleaseManagedValue();
        Type = VT_Undefined;
    }
    void SetString(const char* pstr)
    {
        if (IsManagedValue())
            ReleaseManagedValue();
        Type = VT_String;
        mValue.pString = pstr;
    }
    bool SetMember(const char* name, const Value& val)
    {
        return pObjectInterface->SetMember(mValue.pData, name, val, IsDisplayObject());
    }
    bool PushBack(const Value& val)
    {
        return pObjectInterface->PushBack(mValue.pData, val);
    }

private:
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    union ValueUnion {
        int IValue;
        bool BValue;
        const char* pString;
        void* pData;
    };
    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    unsigned __int64 DataAux;
};
}
}

// Movie::CreateObject(Value*, const char* className, const Value* args, unsigned nargs)
void Scaleform_GFx_Movie_CreateObject(Scaleform::GFx::Movie* apMovie, Scaleform::GFx::Value* apValue, const char* apClassName,
                   const Scaleform::GFx::Value* apArgs, unsigned int auiNumArgs);

namespace Private
{
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};
}




class BGSPerk;

class Actor
{
public:
    unsigned char GetPerkRank(const BGSPerk* apPerk);
};

class PlayerCharacter : public Actor {};
extern PlayerCharacter* pPlayer_2;

class BGSPerk : public TESForm, public TESFullName, public TESDescription, public TESIcon
{
public:
    struct Data
    {
        bool bTrait;
        signed char cLevel;
        signed char cNumRanks;
        bool bPlayable;
        bool bHidden;
    };
    Data data;
    TESConditionItem* pConditions;          // TESCondition, layout not needed
    Private::BSTArray<void*> perkEntries;  // BGSPerkEntry*
    BGSPerk* pNextPerk;
    BGSSoundDescriptorForm* pSound;               // BGSSoundDescriptorForm*
    BSFixedStringCS strSWFFile;
};

class WorkshopMenu
{
public:
    char pad00[0x40];
    Scaleform::Ptr<Scaleform::GFx::Movie> uiMovie;
};

struct lambda_2aeb1de86f17743bd64d1ff2035c6686
{
    WorkshopMenu* __this;
    Scaleform::GFx::Value* perkArray;
    BSContainer::ForEachResult operator()(BGSPerk* apPerk) const;
};

// src: PC_PDB_2019 0x140bf9040
BSContainer::ForEachResult lambda_2aeb1de86f17743bd64d1ff2035c6686::operator()(BGSPerk* apPerk) const
{
    Scaleform::GFx::Value tmpVal;
    Scaleform_GFx_Movie_CreateObject(__this->uiMovie.GetPtr(), &tmpVal, 0, 0, 0);
    Scaleform::GFx::Value perkInfo;

    BGSPerk* pFirstRank = 0;
    for (BGSPerk* pPerk = apPerk; pPerk && pPerk->pNextPerk && !pFirstRank; ) {
        // Q14: the game reads this rank's level before stepping to the next rank
        signed char cLevel = pPerk->data.cLevel;
        pPerk = pPerk->pNextPerk;
        if (cLevel > pPerk->data.cLevel)
            pFirstRank = pPerk;
    }
    if (!pFirstRank)
        pFirstRank = apPerk;

    if (pFirstRank) {
        perkInfo.SetString(pFirstRank->GetFullName());
        tmpVal.SetMember("perkName", perkInfo);
        tmpVal.SetMember("perkLocked", Scaleform::GFx::Value(pPlayer_2->GetPerkRank(apPerk) == 0));
        tmpVal.SetMember("perkID", Scaleform::GFx::Value(static_cast<int>(pFirstRank->iFormID)));
        tmpVal.SetMember("swfName", Scaleform::GFx::Value(apPerk->strSWFFile.QString()));

        int iRank = 1;
        for (BGSPerk* pPerk = pFirstRank; pPerk && pPerk->pNextPerk && pPerk != apPerk; pPerk = pPerk->pNextPerk)
            ++iRank;
        tmpVal.SetMember("perkRank", Scaleform::GFx::Value(iRank));
        perkArray->PushBack(tmpVal);
    }
    return BSContainer::Continue;
}
}   // namespace ns_WorkshopMenu_lambda_2aeb1de8_operator_call

// @f4 0x140bfd0b0  shared/extradata/ExtraDataList.h:1266
namespace ns_ExtraDataList_ForEachPowerLink_lambda_94233652 {
// ExtraDataList_ForEachPowerLink_lambda_94233652: under the owner's read lock, finds the owner's item of kind 0xD0; then hands each of its entries to
// WorkshopMenu_lambda_94233652_operator_call with the visitor, as the handle of the entry's form (the null handle when the form id is not loaded)
// and the entry's value, as long as the visitor answers 1. The owner, the item and its entries are private stand-ins
// in own words; the handle after CommonLibF4 BSPointerHandle (a 32-bit value class).


void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);   // takes the lock for reading
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);   // gives the read lock back

class ReadLock
{
public:
    explicit ReadLock(BSReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(this->lock); }
    ~ReadLock()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }

private:
    BSReadWriteLock* lock;
};

class Handle
{
public:
    Handle() {}
    Handle(const Handle& other) : handle(other.handle) {}

    uint32_t handle;
};


struct FormEntry
{
    uint32_t formID;
    uint32_t value;
};

struct FormEntryArray
{
    bool empty() const { return base.size == 0; }
    FormEntry* begin() { return empty() ? 0 : static_cast<FormEntry*>(allocator.data); }
    FormEntry* end() { return empty() ? 0 : static_cast<FormEntry*>(allocator.data) + base.size; }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Item
{
    uint8_t unknown000[0x18];
    FormEntryArray entries;
};

struct ExtraDataList
{
    uint8_t unknown000[0x8];
    BaseExtraList ExtraData;
    BSReadWriteLock lock;
};

extern Handle BSUntypedPointerHandle_21_5_hNull;   // the null handle
Item* BaseExtraList_GetExtraData(BaseExtraList* items, uint8_t kind);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);               // the form with an id
Handle* TESObjectREFR_GetHandle(TESForm* form, Handle* handle);  // the form's handle
uint32_t WorkshopMenu_lambda_94233652_operator_call(Visitor* visitor, Handle* handle, uint32_t value);

void ExtraDataList_ForEachPowerLink_lambda_94233652(ExtraDataList* owner, Visitor* arFunc)
{
    Item* item;
    {
        ReadLock guard(&owner->lock);
        item = BaseExtraList_GetExtraData(&owner->ExtraData, 0xD0);
    }
    if (item)
    {
        for (FormEntry& entry : item->entries)
        {
            TESForm* form = TESForm_GetFormByNumericID(entry.formID);
            Handle temporary;
            Handle handle = form ? Handle(*TESObjectREFR_GetHandle(form, &temporary)) : Handle(BSUntypedPointerHandle_21_5_hNull);
            if (WorkshopMenu_lambda_94233652_operator_call(arFunc, &handle, entry.value) != 1)
                break;
        }
    }
}
}   // namespace ns_ExtraDataList_ForEachPowerLink_lambda_94233652

// @f4 0x140bfd180  shared/extradata/ExtraDataList.h:1266
namespace ns_ExtraDataList_ForEachPowerLink_lambda_9946887a {
// ExtraDataList_ForEachPowerLink_lambda_9946887a: under the owner's read lock, finds the owner's item of kind 0xD0; then hands each of its entries to
// WorkshopMenu_lambda_9946887a_operator_call with the visitor, as the handle of the entry's form (the null handle when the form id is not loaded)
// and the entry's value, as long as the visitor answers 1. The owner, the item and its entries are private stand-ins
// in own words; the handle after CommonLibF4 BSPointerHandle (a 32-bit value class).


void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);   // takes the lock for reading
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);   // gives the read lock back

class ReadLock
{
public:
    explicit ReadLock(BSReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(this->lock); }
    ~ReadLock()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }

private:
    BSReadWriteLock* lock;
};

class Handle
{
public:
    Handle() {}
    Handle(const Handle& other) : handle(other.handle) {}

    uint32_t handle;
};


struct FormEntry
{
    uint32_t formID;
    uint32_t value;
};

struct FormEntryArray
{
    bool empty() const { return base.size == 0; }
    FormEntry* begin() { return empty() ? 0 : static_cast<FormEntry*>(allocator.data); }
    FormEntry* end() { return empty() ? 0 : static_cast<FormEntry*>(allocator.data) + base.size; }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Item
{
    uint8_t unknown000[0x18];
    FormEntryArray entries;
};

struct ExtraDataList
{
    uint8_t unknown000[0x8];
    BaseExtraList ExtraData;
    BSReadWriteLock lock;
};

extern Handle BSUntypedPointerHandle_21_5_hNull;   // the null handle
Item* BaseExtraList_GetExtraData(BaseExtraList* items, uint8_t kind);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);               // the form with an id
Handle* TESObjectREFR_GetHandle(TESForm* form, Handle* handle);  // the form's handle
uint32_t WorkshopMenu_lambda_9946887a_operator_call(Visitor* visitor, Handle* handle, uint32_t value);

void ExtraDataList_ForEachPowerLink_lambda_9946887a(ExtraDataList* owner, Visitor* arFunc)
{
    Item* item;
    {
        ReadLock guard(&owner->lock);
        item = BaseExtraList_GetExtraData(&owner->ExtraData, 0xD0);
    }
    if (item)
    {
        for (FormEntry& entry : item->entries)
        {
            TESForm* form = TESForm_GetFormByNumericID(entry.formID);
            Handle temporary;
            Handle handle = form ? Handle(*TESObjectREFR_GetHandle(form, &temporary)) : Handle(BSUntypedPointerHandle_21_5_hNull);
            if (WorkshopMenu_lambda_9946887a_operator_call(arFunc, &handle, entry.value) != 1)
                break;
        }
    }
}
}   // namespace ns_ExtraDataList_ForEachPowerLink_lambda_9946887a

// @f4 0x140bff920  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_DisplayItemModel {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

class TESBoundObject;


// The 3D model of an inventory item.  src: PC_PDB_2019 BaseLoadedInventoryModel (layout), f4decomp_symbols.json
// (copy constructor); 16-byte aligned (its tuples are 96 bytes with the second member at 80).
struct __declspec(align(16)) BaseLoadedInventoryModel {
    BaseLoadedInventoryModel(const BaseLoadedInventoryModel& other);

    TESForm* spItemBase;
    TESBoundObject* pModelObj;
    NiAVObject* spModel;
    NiPoint2 PanMinima;
    NiPoint2 PanMaxima;
    float fInitialDistance;
    float fBoundRadius;
    float HorizontalBound;
    float VerticalBound;
    float VerticalBoundOffset;
};

// A workshop menu item's model and its place in the menu.  src: PC_PDB_2019 DisplayItemModel (layout)
struct DisplayItemModel : BaseLoadedInventoryModel {
    float fItemRotation;
    uint32_t uiUniqueIndex;
    uint16_t uiColumn;
    uint16_t uiIndex;
    uint16_t uiRow;
};

// A BSTTuple<DisplayItemModel, TESObjectREFR*>.  src: PC_PDB_2019 (layout)
struct Unknown_Tuple {
    DisplayItemModel First;
    TESObjectREFR* Second;
};

// A BSTArray<BSTTuple<DisplayItemModel, TESObjectREFR*>, BSTArrayHeapAllocator>.
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    // BSTArray<BSTTuple<DisplayItemModel, TESObjectREFR*> >::Add  src: PC_PDB_2019 0x140bff920
    uint32_t BSTArray_Add_DisplayItemModel(const Unknown_Tuple& aValue);
};

// Appends a copy of aValue; returns its index, or -1 when the array cannot grow.
uint32_t Unknown_Array::BSTArray_Add_DisplayItemModel(const Unknown_Tuple& aValue)
{
    Unknown_Functor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.allocator = this;
    uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(Unknown_Tuple));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != 0xffffffff) {
        new (static_cast<Unknown_Tuple*>(data) + index) Unknown_Tuple(aValue);
    }
    return index;
}

}   // namespace ns_BSTArray_Add_DisplayItemModel

// @f4 0x140bffcc0  bsmenu/tmenufactory.h:49
namespace ns_TMenuFactory_WorkshopMenu_g_pWorkshopMenuNameA_CreateMenu {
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
class WorkshopMenu : public IMenu {
public:
    // WorkshopMenu::WorkshopMenu(UIMessage&)  // src: modding community (Buffout 4 PDB)
    WorkshopMenu* WorkshopMenu_ctor(UIMessage& message);
};

// src: modding community (Buffout 4 PDB)
extern char* g_pWorkshopMenuName;

// Makes the menu named MenuName.  src: modding community (Buffout 4 PDB)
template <class T, char** MenuName>
class TMenuFactory {
public:
    static IMenu* CreateMenu(UIMessage& message);
};

// Allocates and constructs a WorkshopMenu.  src: modding community (Buffout 4 PDB)
template <>
IMenu* TMenuFactory<WorkshopMenu, &g_pWorkshopMenuName>::CreateMenu(UIMessage& arMessage)
{
    MemoryContextScope context(66);
    void* memory = Scaleform_Memory_pGlobalHeap->Alloc(0x440);  // sizeof(WorkshopMenu)
    if (memory) {
        return static_cast<WorkshopMenu*>(memory)->WorkshopMenu_ctor(arMessage);
    }
    return 0;
}
}   // namespace ns_TMenuFactory_WorkshopMenu_g_pWorkshopMenuNameA_CreateMenu

// @f4 0x142a8dcd0  game/interface/menus/WorkshopMenu.cpp:633
namespace ns_init_bWorkshopAutoSaveOnExit {
// src: PC_PDB_2019 0x142a8dcd0: bWorkshopAutoSaveOnExit. One definition, two functions: its dynamic initializer 0x142a8dcd0 and its atexit
// destructor 0x142bd1e70.
SettingT<INISettingCollection> bWorkshopAutoSaveOnExit("bWorkshopAutoSaveOnExit:Workshop", false);
}   // namespace ns_init_bWorkshopAutoSaveOnExit

// @f4 0x142a8e410  game/interface/menus/WorkshopMenu.cpp:1712
namespace ns_init_iWorkshopMenuBuildRequirementsFormat {
// src: PC_PDB_2019 0x142a8e410: iWorkshopMenuBuildRequirementsFormat. One definition, two functions: its dynamic initializer 0x142a8e410 and its atexit
// destructor 0x142bd2230.
SettingT<INISettingCollection> iWorkshopMenuBuildRequirementsFormat("iWorkshopMenuBuildRequirementsFormat:Workshop", 0);
}   // namespace ns_init_iWorkshopMenuBuildRequirementsFormat

// @f4 0x142bd1e70
namespace ns_atexit_bWorkshopAutoSaveOnExit {
// src: PC_PDB_2019 0x142a8dcd0: bWorkshopAutoSaveOnExit. One definition, two functions: its dynamic initializer 0x142a8dcd0 and its atexit
// destructor 0x142bd1e70.
SettingT<INISettingCollection> bWorkshopAutoSaveOnExit("bWorkshopAutoSaveOnExit:Workshop", false);
}   // namespace ns_atexit_bWorkshopAutoSaveOnExit

// @f4 0x142bd1eb0
// src: PC_PDB_2019 0x142a8ddb0: fWorkshopAnimTime. One definition, two functions: its dynamic initializer 0x142a8ddb0 and its atexit
// destructor 0x142bd1eb0.
SettingT<INISettingCollection> fWorkshopAnimTime("fWorkshopAnimTime:Interface", 500.0f);

// @f4 0x142bd1ef0
// src: PC_PDB_2019 0x142a8de20: fWorkshopDirectionalLIghtDimmer. One definition, two functions: its dynamic initializer 0x142a8de20 and its atexit
// destructor 0x142bd1ef0.
SettingT<INISettingCollection> fWorkshopDirectionalLIghtDimmer("fWorkshopDirectionalLIghtDimmer:Interface", 3.0f);

// @f4 0x142bd1f30
// src: PC_PDB_2019 0x142a8de90: fWorkshopDirectionalLightColorB. One definition, two functions: its dynamic initializer 0x142a8de90 and its atexit
// destructor 0x142bd1f30.
SettingT<INISettingCollection> fWorkshopDirectionalLightColorB("fWorkshopDirectionalLightColorB:Interface", 0.65f);

// @f4 0x142bd1f70
// src: PC_PDB_2019 0x142a8df00: fWorkshopDirectionalLightColorG. One definition, two functions: its dynamic initializer 0x142a8df00 and its atexit
// destructor 0x142bd1f70.
SettingT<INISettingCollection> fWorkshopDirectionalLightColorG("fWorkshopDirectionalLightColorG:Interface", 0.7f);

// @f4 0x142bd1fb0
// src: PC_PDB_2019 0x142a8df70: fWorkshopDirectionalLightColorR. One definition, two functions: its dynamic initializer 0x142a8df70 and its atexit
// destructor 0x142bd1fb0.
SettingT<INISettingCollection> fWorkshopDirectionalLightColorR("fWorkshopDirectionalLightColorR:Interface", 0.7f);

// @f4 0x142bd1ff0
// src: PC_PDB_2019 0x142a8dfe0: fWorkshopDirectionalLightXYAngle. One definition, two functions: its dynamic initializer 0x142a8dfe0 and its atexit
// destructor 0x142bd1ff0.
SettingT<INISettingCollection> fWorkshopDirectionalLightXYAngle("fWorkshopDirectionalLightXYAngle:Interface", -80.0f);

// @f4 0x142bd2030
// src: PC_PDB_2019 0x142a8e050: fWorkshopDirectionalLightZAngle. One definition, two functions: its dynamic initializer 0x142a8e050 and its atexit
// destructor 0x142bd2030.
SettingT<INISettingCollection> fWorkshopDirectionalLightZAngle("fWorkshopDirectionalLightZAngle:Interface", -20.0f);

// @f4 0x142bd2070
// src: PC_PDB_2019 0x142a8e0c0: fWorkshopFadeOut3DAlpha. One definition, two functions: its dynamic initializer 0x142a8e0c0 and its atexit
// destructor 0x142bd2070.
SettingT<INISettingCollection> fWorkshopFadeOut3DAlpha("fWorkshopFadeOut3DAlpha:Interface", 0.75f);

// @f4 0x142bd20b0
// src: PC_PDB_2019 0x142a8e130: fWorkshopMenuItem3DCameraFOV. One definition, two functions: its dynamic initializer 0x142a8e130 and its atexit
// destructor 0x142bd20b0.
SettingT<INISettingCollection> fWorkshopMenuItem3DCameraFOV("fWorkshopMenuItem3DCameraFOR:Interface", 53.0f);

// @f4 0x142bd20f0
// src: PC_PDB_2019 0x142a8e1a0: fWorkshopMenuItem3DScale. One definition, two functions: its dynamic initializer 0x142a8e1a0 and its atexit
// destructor 0x142bd20f0.
SettingT<INISettingCollection> fWorkshopMenuItem3DScale("fWorkshopMenuItem3DScale:Interface", 6.0f);

// @f4 0x142bd2130
// src: PC_PDB_2019 0x142a8e210: fWorkshopMenuItemGlassPosition. One definition, two functions: its dynamic initializer 0x142a8e210 and its atexit
// destructor 0x142bd2130.
SettingT<INISettingCollection> fWorkshopMenuItemGlassPosition("fWorkshopMenuItemGlassPosition:Interface", 570.0f);

// @f4 0x142bd2170
// src: PC_PDB_2019 0x142a8e280: fWorkshopReenterTime. One definition, two functions: its dynamic initializer 0x142a8e280 and its atexit
// destructor 0x142bd2170.
SettingT<INISettingCollection> fWorkshopReenterTime("fWorkshopReenterTime:Interface", 45.0f);

// @f4 0x142bd21b0
// src: PC_PDB_2019 0x142a8e2f0: fWorkshopRepeatTime. One definition, two functions: its dynamic initializer 0x142a8e2f0 and its atexit
// destructor 0x142bd21b0.
SettingT<INISettingCollection> fWorkshopRepeatTime("fWorkshopRepeatTime:Interface", 0.25f);

// @f4 0x142bd21f0
// src: PC_PDB_2019 0x142a8e360: fWorkshopRotateSpeed. One definition, two functions: its dynamic initializer 0x142a8e360 and its atexit
// destructor 0x142bd21f0.
SettingT<INISettingCollection> fWorkshopRotateSpeed("fWorkshopRotateSpeed:Interface", 1.0f);

// @f4 0x142bd2230
namespace ns_atexit_iWorkshopMenuBuildRequirementsFormat {
// src: PC_PDB_2019 0x142a8e410: iWorkshopMenuBuildRequirementsFormat. One definition, two functions: its dynamic initializer 0x142a8e410 and its atexit
// destructor 0x142bd2230.
SettingT<INISettingCollection> iWorkshopMenuBuildRequirementsFormat("iWorkshopMenuBuildRequirementsFormat:Workshop", 0);
}   // namespace ns_atexit_iWorkshopMenuBuildRequirementsFormat
