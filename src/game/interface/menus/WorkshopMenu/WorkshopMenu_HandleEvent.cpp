#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS

#include "f4_common.h"
#include <math.h>
#include <new>
#include "ActorValueOwner.h"
#include "BSFixedString.h"
#include "BSHandleRefObject.h"
#include "BSScript_IVirtualMachine.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "BSTSmartPointer_ExtraDataList_BSTSmartPointerIntrusiveRefCoun_02fcbc.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "IAnimationGraphManagerHolder.h"
#include "MemoryManager.h"
#include "NiPointer.h"
#include "OBJ_REFR.h"
#include "Scaleform_GFx_Value.h"
#include "Setting.h"
#include "TESForm.h"
#include "Workshop_ContextData.h"
#include "Workshop_WorkshopMenuNode.h"
#include "types/BGSKeyword.h"
#include "types/BGSListForm.h"

extern "C" int __cdecl atexit(void(__cdecl*)());

class Actor;
class BGSConstructibleObject;
class BGSInventoryList;
class BGSLocation;
class BGSPerk;
class BGSSoundDescriptorForm;
class BSInputEnableLayer;
class ButtonEvent;
class CharacterEvent;
class CursorMoveEvent;
class DeviceConnectEvent;
class HandleManager;
class InputEvent;
class KinectEvent;
class MouseMoveEvent;
class PlayerCharacter;
class TESObjectCELL;
class TESWorldSpace;
class ThumbstickEvent;
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
struct LOADED_REF_DATA;
struct PickRefUpdateEvent;
struct UserEventEnabledEvent;
namespace ActorValueEvents { struct ActorValueChangedEvent; }
namespace BGSInventoryListEvent { struct Event; }
namespace Workshop {
    struct BuildableAreaEvent;
    struct PlacementStatusEvent;
}

template <class T0, class T1>
class BSPointerHandle : public T1
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) : T1(arOther) {}
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

static inline bool operator==(const BSFixedString& a, const BSFixedString& b)
{
    return a.pData == b.pData;
}

namespace Scaleform
{
    namespace GFx
    {
        class Value::ObjectInterface
        {
        public:
            virtual ~ObjectInterface();
            void ObjectRelease(Value* pval, void* pdata);
            bool Invoke(void* pdata, Value* presult, const char* name, const Value* pargs, size_t nargs, bool isdobj);
        };
    }
}

static inline bool IsManagedValue(const Scaleform::GFx::Value& arVal)
{
    return (arVal.Type & Scaleform::GFx::Value::VTC_ManagedBit) != 0;
}

// src: PC_PDB_2019 0x140a01cd0 (Scaleform::GFx::Value::ReleaseManagedValue)
static inline void ReleaseManagedValue(Scaleform::GFx::Value& arVal)
{
    arVal.pObjectInterface->ObjectRelease(&arVal, arVal.mValue.pData);
    arVal.pObjectInterface = 0;
}

// src: PC_PDB_2019 0x140a01a60 (Scaleform::GFx::Value::~Value)
static inline void ReleaseScaleformValue(Scaleform::GFx::Value& arVal)
{
    if (IsManagedValue(arVal))
    {
        ReleaseManagedValue(arVal);
    }
    arVal.Type = Scaleform::GFx::Value::VT_Undefined;
}

static inline bool InvokeScaleformValue(Scaleform::GFx::Value& arObj, const char* apName, Scaleform::GFx::Value* apResult, const Scaleform::GFx::Value* apArgs, size_t auiNumArgs)
{
    return arObj.pObjectInterface->Invoke(
        arObj.mValue.pData,
        apResult,
        apName,
        apArgs,
        auiNumArgs,
        (arObj.Type & Scaleform::GFx::Value::VTC_TypeMask) == Scaleform::GFx::Value::VT_DisplayObject);
}

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const = 0;
    virtual void CollectAllKeywords() const = 0;
};

class TESObjectREFR
    : public TESForm
    , public BSHandleRefObject
    , public BSTEventSink<BSActiveGraphIfInactiveEvent>
    , public BSTEventSink<BSAnimationGraphEvent>
    , public BSTEventSink<BGSInventoryListEvent::Event>
    , public IAnimationGraphManagerHolder
    , public IKeywordFormBase
    , public ActorValueOwner
    , public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    virtual void vfunc_074(); virtual void vfunc_075(); virtual void vfunc_076(); virtual void vfunc_077();
    virtual void vfunc_078(); virtual void vfunc_079(); virtual void vfunc_080(); virtual void vfunc_081();
    virtual void vfunc_082(); virtual void vfunc_083(); virtual void vfunc_084(); virtual void vfunc_085();
    virtual void vfunc_086(); virtual void vfunc_087(); virtual void vfunc_088(); virtual void vfunc_089();
    virtual void vfunc_090(); virtual void vfunc_091(); virtual void vfunc_092(); virtual void vfunc_093();
    virtual void vfunc_094(); virtual void vfunc_095(); virtual void vfunc_096(); virtual void vfunc_097();
    virtual void vfunc_098(); virtual void vfunc_099(); virtual void vfunc_100(); virtual void vfunc_101();
    virtual void vfunc_102(); virtual void vfunc_103(); virtual void vfunc_104(); virtual void vfunc_105();
    virtual void vfunc_106(); virtual void vfunc_107(); virtual void vfunc_108(); virtual void vfunc_109();
    virtual void vfunc_110(); virtual void vfunc_111(); virtual void vfunc_112(); virtual void vfunc_113();
    virtual void vfunc_114(); virtual void vfunc_115(); virtual void vfunc_116(); virtual void vfunc_117();
    virtual void vfunc_118(); virtual void vfunc_119(); virtual void vfunc_120(); virtual void vfunc_121();
    virtual void vfunc_122(); virtual void vfunc_123(); virtual void vfunc_124(); virtual void vfunc_125();
    virtual void vfunc_126(); virtual void vfunc_127(); virtual void vfunc_128(); virtual void vfunc_129();
    virtual void vfunc_130(); virtual void vfunc_131(); virtual void vfunc_132(); virtual void vfunc_133();
    virtual void vfunc_134(); virtual void vfunc_135(); virtual void vfunc_136(); virtual void vfunc_137();
    virtual void vfunc_138(); virtual void vfunc_139(); virtual void vfunc_140(); virtual void vfunc_141();
    virtual void vfunc_142(); virtual void vfunc_143(); virtual void vfunc_144(); virtual void vfunc_145();
    virtual void vfunc_146(); virtual void vfunc_147(); virtual void vfunc_148(); virtual void vfunc_149();
    virtual void vfunc_150(); virtual void vfunc_151(); virtual void vfunc_152(); virtual void vfunc_153();
    virtual void vfunc_154(); virtual void vfunc_155(); virtual void vfunc_156(); virtual void vfunc_157();
    virtual void vfunc_158(); virtual void vfunc_159(); virtual void vfunc_160(); virtual void vfunc_161();
    virtual void vfunc_162(); virtual void vfunc_163(); virtual void vfunc_164(); virtual void vfunc_165();
    virtual void vfunc_166(); virtual void vfunc_167(); virtual void vfunc_168(); virtual void vfunc_169();
    virtual void vfunc_170(); virtual void vfunc_171(); virtual void vfunc_172(); virtual void vfunc_173();
    virtual void vfunc_174(); virtual void vfunc_175(); virtual void vfunc_176(); virtual void vfunc_177();
    virtual void vfunc_178(); virtual void vfunc_179(); virtual void vfunc_180(); virtual void vfunc_181();
    virtual void vfunc_182(); virtual void vfunc_183(); virtual void vfunc_184(); virtual void vfunc_185();
    virtual void vfunc_186(); virtual void vfunc_187(); virtual void vfunc_188(); virtual void vfunc_189();
    virtual void vfunc_190(); virtual void vfunc_191();
    virtual bool IsDead(bool abNotEssential) const;

    bool IsSpline() const;
    ObjectRefHandle GetHandle();
    bool HasKeywordDirect(const BGSKeyword* apKeyword) const { return HasKeyword(apKeyword, 0); }
    bool IsActor() const { return cFormType == 0x41; }
    Actor* AsActor() { return IsActor() ? reinterpret_cast<Actor*>(this) : 0; }

    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    BSTSmartPointer<ExtraDataList, ::BSTSmartPointerIntrusiveRefCount> spExtraList;
    unsigned short usRefScale;
    unsigned char eModelState;
    bool bPredestroyed;
    unsigned char pad_010c[0x4];
};

class Actor : public TESObjectREFR
{
public:
    void SetCommandState(bool abInCommand, bool abShowMessage);
    unsigned char GetPerkRank(const BGSPerk* apPerk);
};

class PlayerCharacter : public Actor
{
public:
    bool ActivatePickRef();
    Actor* GetActorDoingPlayerCommand();
};

struct BSHandleEntry
{
    unsigned int uiFlags;
    BSHandleRefObject* pObject;
};

extern BSHandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arPtr)
    {
        const unsigned int uiHandle = arHandle.iBits;
        if (uiHandle)
        {
            const unsigned int uiIndex = uiHandle & 0x1fffffu;
            const unsigned int uiAge = uiHandle & 0x3e00000u;
            BSHandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            arPtr = static_cast<T*>(rEntry.pObject);
            if (!((rEntry.uiFlags & (1u << 26)) &&
                  (rEntry.uiFlags & 0x3e00000u) == uiAge &&
                  (((static_cast<T*>(arPtr))->m_uiRefCount >> 11) == uiIndex)))
            {
                arHandle.iBits = 0;
                arPtr = 0;
            }
        }
        else
        {
            arPtr = 0;
        }
        return arPtr != 0;
    }
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arPtr);
};

template <class Interface>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR>
{
public:
    BSPointerHandleSmartPointer(ObjectRefHandle& arHandle)
    {
        Interface::GetSmartPointer(arHandle, *this);
    }
    BSPointerHandleSmartPointer(const ObjectRefHandle& arHandle)
    {
        Interface::GetSmartPointer(arHandle, *this);
    }
};

typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > ObjectRefSmartPtr;

// The game's free wrapper (name ours): the pointer is read before MemoryManager::Instance() runs.
inline void FreeMemory(void* apMemory)
{
    MemoryManager::Instance().Deallocate(apMemory, false);
}

// src: PC_PDB_2019 0x140043380 (DynamicMemoryManagementPol<char,-1>::Deallocate, param arpArray)
class DynamicMemoryManagementPol
{
public:
    void Deallocate(char*& arpArray)
    {
        FreeMemory(arpArray);
        arpArray = 0;
    }
};

template <class CharT, int Size, class AllocPol>
class BSStringT : public AllocPol
{
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
    BSStringT(const CharT* apText)
    {
        Init();
        Set(apText, 0);
    }
    ~BSStringT()
    {
        if (pString)
        {
            AllocPol::Deallocate(pString);
        }
    }
    void SetLength(unsigned short ausLen) { sLen = ausLen; }
    void Init() { pString = 0; SetLength(0); sMaxLen = 0; }
    bool Set(const CharT* apText, size_t auiMaxSize);

    CharT* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};

typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 First;
    T2 Second;
};

// src: PC_PDB_2019 0x140035410, 0x140035470 (BSTArrayIterator<T>::operator*, operator++; one pointer wide)
template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}
    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++() { ++pCurrent; return *this; }
    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }

    T* pCurrent;
};

// src: PC_PDB_2019 0x14007c720, 0x14007c740 (BSTArray<T, Allocator>::begin, ::end; the shared BSTArray carries
// no members, so they are written as free functions that range-for finds)
template <class T, class Allocator>
inline bool empty(const BSTArray<T, Allocator>& arArray)
{
    return arArray.size == 0;
}

template <class T, class Allocator>
inline BSTArrayIterator<const T> begin(const BSTArray<T, Allocator>& arArray)
{
    if (empty(arArray))
    {
        return BSTArrayIterator<const T>(0);
    }
    return BSTArrayIterator<const T>(static_cast<const T*>(arArray.data));
}

template <class T, class Allocator>
inline BSTArrayIterator<const T> end(const BSTArray<T, Allocator>& arArray)
{
    if (empty(arArray))
    {
        return BSTArrayIterator<const T>(0);
    }
    return BSTArrayIterator<const T>(static_cast<const T*>(arArray.data) + arArray.size);
}

namespace BGSTypedFormValuePair
{
    union SharedVal
    {
        unsigned int uiVal;
        float fVal;
    };

    // src: PC_PDB_2019 0x140bfcfd0 (kept copy of the instance this unit inlines; params arFunc, apPairs)
    template <class Functor>
    void ForEachPair(const Functor& arFunc, const BSTArray<BSTTuple<TESForm*, SharedVal>, BSTArrayHeapAllocator>* apPairs)
    {
        if (apPairs)
        {
            for (const BSTTuple<TESForm*, SharedVal>& rPair : *apPairs)
            {
                if (arFunc(rPair.First, rPair.Second.uiVal) == BSContainer::Stop)
                    break;
            }
        }
    }
}

class BGSPickupPutdownSounds : public BaseFormComponent
{
public:
    BGSSoundDescriptorForm* GetPickupSound() const { return pPickupSound; }
    BGSSoundDescriptorForm* GetPutdownSound() const { return pPutdownSound; }

    BGSSoundDescriptorForm* pPickupSound;
    BGSSoundDescriptorForm* pPutdownSound;
};

class BGSConstructibleObject : public TESForm, public BGSPickupPutdownSounds
{
public:
    unsigned char pad_0038[0x18];
    BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>* pRequiredItemA;

    // src: PC_PDB_2019 0x140227f40 (another instance of this member template; param arFunc)
    template <class Functor>
    void ForEachRequiredItem(const Functor& arFunc) const
    {
        BGSTypedFormValuePair::ForEachPair(arFunc, pRequiredItemA);
    }
};


namespace UserEvents
{
    enum SENDER_ID
    {
        SENDER_NONE = 0,
        SENDER_GAMEPLAY = 1,
        SENDER_MENU = 2,
        SENDER_SCRIPT = 3
    };

    enum INPUT_CONTEXT_ID
    {
        ICI_WORKSHOP_ADDENDUM = 20
    };

    const BSFixedString& QZoomIn();
    const BSFixedString& QAlternateControlsKey();
    const BSFixedString& QUp();
    const BSFixedString& QForward();
    const BSFixedString& QDown();
    const BSFixedString& QBack();
    const BSFixedString& QLeft();
    const BSFixedString& QStrafeLeft();
    const BSFixedString& QRight();
    const BSFixedString& QStrafeRight();
    const BSFixedString& QCancel();
    const BSFixedString& QAccept();
    const BSFixedString& QActivate();
    const BSFixedString& QXButton();
    const BSFixedString& QRShoulder();
    const BSFixedString& QCloseMenu();
    const BSFixedString& QYButton();
    const BSFixedString& QLShoulder();
}

extern BSFixedString UserEvents_QZoomOut_ZoomOutStr;
extern unsigned int UserEvents_QZoomOut_local_static_guard;
extern void atexit_UserEvents_QZoomOut_ZoomOutStr();

extern BSFixedString UserEvents_QRTrigger_RTriggerStr;
extern unsigned int UserEvents_QRTrigger_local_static_guard;
extern void atexit_UserEvents_QRTrigger_RTriggerStr();

extern BSFixedString UserEvents_QLTrigger_LTriggerStr;
extern unsigned int UserEvents_QLTrigger_local_static_guard;
extern void atexit_UserEvents_QLTrigger_LTriggerStr();

static inline const BSFixedString& QZoomOutInline()
{
    if (!(UserEvents_QZoomOut_local_static_guard & 1))
    {
        UserEvents_QZoomOut_local_static_guard |= 1;
        ::new (&UserEvents_QZoomOut_ZoomOutStr) BSFixedString("ZoomOut");
        atexit(atexit_UserEvents_QZoomOut_ZoomOutStr);
    }
    return UserEvents_QZoomOut_ZoomOutStr;
}

static inline const BSFixedString& QRTriggerInline()
{
    if (!(UserEvents_QRTrigger_local_static_guard & 1))
    {
        UserEvents_QRTrigger_local_static_guard |= 1;
        ::new (&UserEvents_QRTrigger_RTriggerStr) BSFixedString("RTrigger");
        atexit(atexit_UserEvents_QRTrigger_RTriggerStr);
    }
    return UserEvents_QRTrigger_RTriggerStr;
}

static inline const BSFixedString& QLTriggerInline()
{
    if (!(UserEvents_QLTrigger_local_static_guard & 1))
    {
        UserEvents_QLTrigger_local_static_guard |= 1;
        ::new (&UserEvents_QLTrigger_LTriggerStr) BSFixedString("LTrigger");
        atexit(atexit_UserEvents_QLTrigger_LTriggerStr);
    }
    return UserEvents_QLTrigger_LTriggerStr;
}

class InputEvent
{
public:
    enum HANDLED_RESULT
    {
        HR_UNHANDLED = 0,
        HR_HANDLED_CONTINUE = 1,
        HR_HANDLED_STOP = 2
    };

    virtual ~InputEvent();
    virtual bool HasIDCode() const;
    virtual const BSFixedString& QUserEvent() const;

    void SetHandled_Stop() const { eHandled = HR_HANDLED_STOP; }

    int eDevice;
    int _DeviceID;
    int eEventType;
    InputEvent* pNext;
    unsigned int uiTimeCode;
    mutable HANDLED_RESULT eHandled;
};

class IDEvent : public InputEvent
{
public:
    const BSFixedString& QRawUserEvent() const { return strUserEvent; }

    BSFixedString strUserEvent;
    int iIDCode;
    bool bDisabled;
};

class ButtonEvent : public IDEvent
{
public:
    float QAnalogValue() const { return fValue; }
    float QHeldDownSecs() const { return fHeldDownSecs; }
    bool QJustPressed() const { return fValue != 0.0f && fHeldDownSecs == 0.0f; }
    bool QHeldDown(float afSeconds = 0.0f) const { return fValue != 0.0f && fHeldDownSecs >= afSeconds; }
    bool QReleased(float afSeconds = 0.0f) const { return fValue == 0.0f && fHeldDownSecs >= afSeconds; }

    float fValue;
    float fHeldDownSecs;
};

class BSInputEnableManager
{
public:
    void EnableUserEvent(unsigned int auiLayerID, unsigned int auiFlags, bool abEnable, UserEvents::SENDER_ID aeSender);
};

class BSInputEnableLayer
{
public:
    unsigned int uiLayerID;
    unsigned int uiRefCount;
};

class ControlMap
{
public:
    bool PopInputContext(UserEvents::INPUT_CONTEXT_ID aeContext);
};

class SWFToCodeFunctionHandler
{
public:
    virtual ~SWFToCodeFunctionHandler();
    virtual void Call();
    virtual void MapCodeObjectFunctions();

    unsigned int uiRefCount;
};

class BSInputEventUser
{
public:
    virtual ~BSInputEventUser();
    virtual bool ShouldHandleEvent(const InputEvent* apEvent);
    virtual void HandleEvent(const KinectEvent* apEvent);
    virtual void HandleEvent(const DeviceConnectEvent* apEvent);
    virtual void HandleEvent(const ThumbstickEvent* apEvent);
    virtual void HandleEvent(const CursorMoveEvent* apEvent);
    virtual void HandleEvent(const MouseMoveEvent* apEvent);
    virtual void HandleEvent(const CharacterEvent* apEvent);
    virtual void HandleEvent(const ButtonEvent* apEvent);

    bool InputEventHandlingEnabled;
};

class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser
{
public:
    Scaleform::GFx::Value MenuObj;
    unsigned char pad_0040[0x30];
};

class GameMenuBase : public IMenu
{
public:
    unsigned char pad_0070[0x70];
};

struct EaseOutInterpolator {};
struct GetCurrentPositionFunctor {};

extern unsigned __int64 appTimer_uiLastTime;

template <class T, class Interp, class GetCurr>
class BSTInterpolator
{
public:
    void StartInterpolation(T aStart, T aFinish, float afMilliseconds)
    {
        StartInterpolation(aStart, aFinish, afMilliseconds, 0.0f);
    }
    void StartInterpolation(T aStart, T aFinish, float afMilliseconds, float afStartPercent)
    {
        Start = aStart;
        Finish = aFinish;
        fStartTime = static_cast<float>(appTimer_uiLastTime) - afMilliseconds * afStartPercent;
        fDuration = afMilliseconds;
        bFinished = false;
    }
    T QFinishValue() const { return Finish; }

    unsigned char pad_0000[0x4];
    T Start;
    T Finish;
    float fDuration;
    float fStartTime;
    bool bFinished;
};

class WorkshopMenuGeometry;
class WorkshopMenu
    : public GameMenuBase
    , public BSTEventSink<UserEventEnabledEvent>
    , public BSTEventSink<Workshop::BuildableAreaEvent>
    , public BSTEventSink<PickRefUpdateEvent>
    , public BSTEventSink<Workshop::PlacementStatusEvent>
{
public:
    virtual void HandleEvent(const ButtonEvent* apEvent);

    void ResetOnInput();
    void DPadUp();
    void DPadDown();
    void CheckAndSetItemForPlacement();
    void UpdateButtonText();
    void UpdateDisplayName();

protected:
    void LoadDisplay3D(bool abAnimate, bool abForce);
    void UpdateRequirements(bool abForce);
    unsigned int ShouldShowTagForSearch();
    TESObjectREFR* GetWorkshopPickRef() const;
    void UpdateHappinessBar();
    bool CanBuildCurrentItem(unsigned short auiCurrentRow, unsigned int auiColumn);

public:
    unsigned char pad_0100[0x208];
    BSTInterpolator<float, EaseOutInterpolator, GetCurrentPositionFunctor> UpDownGlassAnimationInterpolator;
    BSTInterpolator<float, EaseOutInterpolator, GetCurrentPositionFunctor> LeftRightGlassAnimationInterpolator[4];
    WorkshopMenuGeometry* spDisplayGeometry;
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
    void* pWorkshopMenuBase;
};

namespace Workshop
{
    void UpdateItemVerticalDistance(const ContextData& arContext, bool abUp, float afMult);
    void UpdateItemHoldDistance(const ContextData& arContext, bool abCloser, float afMult);
    void UpdateItemZRot(bool abLeft, float afSpeed, bool abJustPressed);
    bool CanNavigate();
    bool NewItemQueued();
    bool ChangeFocusedRowSelection(bool abLeft, const ContextData& arContext);
    bool CanStorePlacementItem();
    void RequestStorePlacementItem(const ContextData& arContext);
    float GetBudgetFraction();
    void ToggleWorkshopMode(const ContextData& arContext, TESObjectREFR* apWorkshop);
    void SetWorkshopAdjustInputMode(bool abEnable);
    bool IsInventoryItem(const TESObjectREFR& arRef);
    bool IsValidMultiSelectPlacementItem();
    bool HasRecipe(const TESObjectREFR& arRef);
    bool WorkshopCanSelectRef(const TESObjectREFR& arRef);
    void RecenterPlacementRef(const ContextData& arContext);
    bool RequestScrapPlacementItem(const ContextData& arContext);
    ObjectRefHandle QSharedWorkshopContainer();
    BGSConstructibleObject* GetRecipe(const TESObjectREFR& arRef);
    WorkshopMenuNode* GetSelectedWorkshopMenuNode(unsigned int auiRow, unsigned int& aruiColumn);
    bool ItemNeedsRepair(const TESObjectREFR* apRef);
    unsigned int GetBuildCount(const WorkshopMenuNode& arNode, unsigned int& aruiOutCount);
    void CreateNewReference(const ContextData& arContext, bool abWire);
    void SetPowerConnectionItem(ObjectRefHandle ahRef);
    void ToggleEditMode(const ContextData& arContext);
    void ResetItemLocalSpaceTransl();
    void SetAdjustmentMode(const ContextData& arContext, bool abEnable);
    bool HasActiveEditItem();
    bool HasPlacementItem();
    void CancelActiveEdit(const ContextData& arContext);
    void UpdateActiveEdit(const ContextData& arContext, bool abMultiSelect);
    bool CanPlaceItem();
    bool PlaceCurrentReference(const ContextData& arContext);
    bool GetAvailableCount(unsigned int& aruiCount, unsigned int auiRow, unsigned int auiColumn);
    bool CanScrapPlacementRef(bool abCheckMulti);
    bool RequestRepairItem(const ContextData& arContext);
    void ExpandActiveEdit();
    bool QNewItemMode();
    bool IsPlacementItemWire();
}

namespace PowerUtils
{
    bool ItemIsPowerConnection(const TESObjectREFR& arRef);
}

namespace nsWorkshopMenu
{
    bool ItemCanBeRepaired(const TESObjectREFR* apRef);
}

namespace nsWS_Caravan
{
    bool ShowMenu(
        const ObjectRefHandle& arActorHandle,
        const BGSKeyword* apKeyword,
        const BSString& arConfirmText,
        const BGSLocation* apLocation,
        const BGSListForm* apIncludeList,
        const BGSListForm* apExcludeList,
        bool abFlag1,
        bool abFlag2,
        bool abFlag3,
        bool abFlag4,
        bool abFlag5,
        BSScript::IVirtualMachine* apVM,
        unsigned int auiStackID);
}

namespace SendHUDMessage
{
    void ShowHUDMessage(const char* apMessage, const char* apSound, bool abForce, bool abShow);
}

namespace UIUtils
{
    void PlayMenuSound(const char* apSoundName);
    void PlayMenuSound(const BGSSoundDescriptorForm* apSound, bool abPlay);
}

// src: PC_PDB_2019 0x140bf8390 (<lambda_7802e7d6555e5c3b926681972d0f9a60>::operator(), params apForm, auiCount).
// The closure of the lambda handed to ForEachRequiredItem: it captures spworkshopsharedcont and result by
// reference. A lambda's compiler-made name cannot be spelled, so its body is the game's function at that address,
// declared with the closure first, and operator() forwards to it.
struct lambda_7802e7d6555e5c3b926681972d0f9a60;
extern BSContainer::ForEachResult WorkshopMenu_lambda_7802e7d6_operator_call(const lambda_7802e7d6555e5c3b926681972d0f9a60* apClosure, TESForm* apForm, unsigned int auiCount);

struct lambda_7802e7d6555e5c3b926681972d0f9a60
{
    lambda_7802e7d6555e5c3b926681972d0f9a60(ObjectRefSmartPtr& arWorkshopSharedCont, unsigned int& arResult)
        : spworkshopsharedcont(arWorkshopSharedCont), result(arResult) {}
    BSContainer::ForEachResult operator()(TESForm* apForm, unsigned int auiCount) const
    {
        return WorkshopMenu_lambda_7802e7d6_operator_call(this, apForm, auiCount);
    }

    ObjectRefSmartPtr& spworkshopsharedcont;
    unsigned int& result;
};

extern NiPointer<PlayerCharacter> pPlayer;
extern SettingT<INISettingCollection> fWorkshopRepeatTime;
extern SettingT<INISettingCollection> fWorkshopAnimTime;
extern SettingT<GameSettingCollection> sWNPCConfirmCaravan;
extern SettingT<GameSettingCollection> sWNPCConfirmNewHome;
extern SettingT<GameSettingCollection> sWorkshopNPCMoveFail;
extern SettingT<GameSettingCollection> sWorkshopNPCCommandFail;
extern SettingT<GameSettingCollection> sWorkshopNPCCaravanFail;
extern SettingT<GameSettingCollection> sWorkshopNotEnoughCopper;

extern BSInputEnableLayer* nsWorkshopMenu_spInputLayer;
extern BSInputEnableManager* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;
extern ControlMap* BSTSingletonSDMBase_pinstanceS_ControlMap;
extern float flastHeldLeft;
extern float flastHeldRight;
extern const ObjectRefHandle BSUntypedPointerHandle_21_5_hNull;
extern unsigned short Workshop_uiCurrentRow;
extern ObjectRefHandle Workshop_hPlacementItem;
extern ObjectRefHandle Workshop_hCurrentPowerConnection;
extern ObjectRefHandle Workshop_hCurrentWorkshop;
extern Workshop::WorkshopMenuNode Workshop_WireNode;
extern BGSKeyword* WNPC_Command_KW_pForm;
extern BGSKeyword* WNPC_Caravan_KW_pForm;
extern BGSKeyword* WNPC_Move_KW_pForm;
extern BGSKeyword* WorkshopAssignCaravan_DO_pForm;
extern BGSKeyword* WorkshopAssignHome_DO_pForm;
extern BGSPerk* WorkshopLocalLeaderPerk_DO_pForm;
extern BGSKeyword* MapMarkerRaider_DO_pForm;
extern bool bignoreReleaseS;
static const float real_3f800000 = 1.0f;

static inline float BSAbs(float afVal)
{
    return fabsf(afVal);
}

static inline bool BSCloseTo(float afA, float afB, float afEps)
{
    return BSAbs(afA - afB) <= afEps;
}

inline bool WorkshopMenu::CanBuildCurrentItem(unsigned short auiCurrentRow, unsigned int auiColumn)
{
    unsigned int uitotal;
    return (!Workshop::GetAvailableCount(uitotal, auiCurrentRow, auiColumn) ? 0 : uitotal) != 0;
}

// src: PC_PDB_2019 0x140befe80
void WorkshopMenu::HandleEvent(const ButtonEvent* apEvent)
{
    Workshop::ContextData workshopContext(*pPlayer);

    if (bInputAdjustMode)
    {
        if (apEvent->QRawUserEvent() == QZoomOutInline())
        {
            Workshop::UpdateItemVerticalDistance(workshopContext, false, 1.0f);
        }
        else if (apEvent->QRawUserEvent() == UserEvents::QZoomIn())
        {
            Workshop::UpdateItemVerticalDistance(workshopContext, true, 1.0f);
        }
    }
    else
    {
        if (apEvent->QRawUserEvent() == QZoomOutInline())
        {
            Workshop::UpdateItemHoldDistance(workshopContext, false, 1.0f);
        }
        else if (apEvent->QRawUserEvent() == UserEvents::QZoomIn())
        {
            Workshop::UpdateItemHoldDistance(workshopContext, true, 1.0f);
        }
    }

    if (apEvent->QUserEvent() == QRTriggerInline())
    {
        Workshop::UpdateItemZRot(false, bInputAdjustMode ? apEvent->QAnalogValue() * 0.5f : apEvent->QAnalogValue(), apEvent->QJustPressed());
    }
    else if (apEvent->QUserEvent() == QLTriggerInline())
    {
        Workshop::UpdateItemZRot(true, bInputAdjustMode ? apEvent->QAnalogValue() * 0.5f : apEvent->QAnalogValue(), apEvent->QJustPressed());
    }
    else if (apEvent->QUserEvent() == UserEvents::QAlternateControlsKey())
    {
        if (apEvent->QJustPressed() || apEvent->QReleased())
        {
            bUseMovementAsDirectional = apEvent->QJustPressed();
            BSTSingletonSDMBase_pinstanceS_BSInputEnableManager->EnableUserEvent(nsWorkshopMenu_spInputLayer->uiLayerID, 1, !bUseMovementAsDirectional, UserEvents::SENDER_MENU);
            DPadInput = BSFixedString::QEmptyString();
            flastHeldLeft = 0.0f;
            flastHeldRight = 0.0f;
        }
    }
    else if (DPadInput.QLength() == 0 && apEvent->QJustPressed() &&
             (apEvent->QUserEvent() == UserEvents::QUp() ||
              (bUseMovementAsDirectional && apEvent->QRawUserEvent() == UserEvents::QForward())))
    {
        if (Workshop::CanNavigate())
        {
            DPadInput = apEvent->QRawUserEvent();
            DPadUp();
        }
    }
    else if (DPadInput.QLength() == 0 && apEvent->QJustPressed() &&
             (apEvent->QUserEvent() == UserEvents::QDown() ||
              (bUseMovementAsDirectional && apEvent->QRawUserEvent() == UserEvents::QBack())))
    {
        if (Workshop::CanNavigate())
        {
            DPadInput = apEvent->QRawUserEvent();
            flastHeldRight = apEvent->QHeldDownSecs();
            DPadDown();
        }
    }
    else if ((DPadInput.QLength() == 0 || DPadInput == UserEvents::QLeft() || DPadInput == UserEvents::QStrafeLeft()) &&
             (apEvent->QUserEvent() == UserEvents::QLeft() ||
              (bUseMovementAsDirectional && apEvent->QRawUserEvent() == UserEvents::QStrafeLeft())) &&
             (apEvent->QJustPressed() || (apEvent->QHeldDown() && (apEvent->QHeldDownSecs() - flastHeldLeft) > fWorkshopRepeatTime.uValue.f)))
    {
        if (Workshop::CanNavigate() && !Workshop::NewItemQueued())
        {
            if (!Workshop::HasActiveEditItem() && !Workshop::QNewItemMode())
            {
                Workshop_hPlacementItem = BSUntypedPointerHandle_21_5_hNull;
            }
            unsigned int uicolumn = 0;
            Workshop::GetSelectedWorkshopMenuNode(Workshop_uiCurrentRow, uicolumn);
            bool bCanBuildBefore = CanBuildCurrentItem(Workshop_uiCurrentRow, uicolumn);
            DPadInput = apEvent->QRawUserEvent();
            flastHeldLeft = apEvent->QHeldDownSecs();
            bool bChanged = Workshop::ChangeFocusedRowSelection(true, workshopContext);
            Workshop::GetSelectedWorkshopMenuNode(Workshop_uiCurrentRow, uicolumn);
            if (bCanBuildBefore != CanBuildCurrentItem(Workshop_uiCurrentRow, uicolumn))
            {
                CheckAndSetItemForPlacement();
            }
            if (bChanged)
            {
                if (Workshop_uiCurrentRow > 0)
                {
                    UpdateRequirements(false);
                }
                UpdateDisplayName();
                LeftRightGlassAnimationInterpolator[UpDownGlassAnimationInterpolator.QFinishValue() == real_3f800000 ? 2 : 1]
                    .StartInterpolation(1.0f, 0.0f, fWorkshopAnimTime.uValue.f);
                Scaleform::GFx::Value animDirection;
                animDirection.pObjectInterface = 0;
                animDirection.Type = Scaleform::GFx::Value::VT_Boolean;
                animDirection.mValue.BValue = false;
                InvokeScaleformValue(MenuObj, "Animate", 0, &animDirection, 1);
                LoadDisplay3D(true, true);
                ReleaseScaleformValue(animDirection);
            }
            UIUtils::PlayMenuSound("UIWorkshopModeMenuHorizontal");
        }
    }
    else if ((DPadInput.QLength() == 0 || DPadInput == UserEvents::QRight() || DPadInput == UserEvents::QStrafeRight()) &&
             (apEvent->QUserEvent() == UserEvents::QRight() ||
              (bUseMovementAsDirectional && apEvent->QRawUserEvent() == UserEvents::QStrafeRight())) &&
             (apEvent->QJustPressed() || (apEvent->QHeldDown() && (apEvent->QHeldDownSecs() - flastHeldRight) > fWorkshopRepeatTime.uValue.f)))
    {
        if (Workshop::CanNavigate() && !Workshop::NewItemQueued())
        {
            if (!Workshop::HasActiveEditItem() && !Workshop::QNewItemMode())
            {
                Workshop_hPlacementItem = BSUntypedPointerHandle_21_5_hNull;
            }
            unsigned int uicolumn = 0;
            Workshop::GetSelectedWorkshopMenuNode(Workshop_uiCurrentRow, uicolumn);
            bool bCanBuildBefore = CanBuildCurrentItem(Workshop_uiCurrentRow, uicolumn);
            DPadInput = apEvent->QRawUserEvent();
            flastHeldRight = apEvent->QHeldDownSecs();
            bool bChanged = Workshop::ChangeFocusedRowSelection(false, workshopContext);
            Workshop::GetSelectedWorkshopMenuNode(Workshop_uiCurrentRow, uicolumn);
            if (bCanBuildBefore != CanBuildCurrentItem(Workshop_uiCurrentRow, uicolumn))
            {
                CheckAndSetItemForPlacement();
            }
            if (bChanged)
            {
                if (Workshop_uiCurrentRow > 0)
                {
                    UpdateRequirements(false);
                }
                UpdateDisplayName();
                LeftRightGlassAnimationInterpolator[UpDownGlassAnimationInterpolator.QFinishValue() == real_3f800000 ? 2 : 1]
                    .StartInterpolation(0.0f, 1.0f, fWorkshopAnimTime.uValue.f);
                Scaleform::GFx::Value animDirection;
                animDirection.pObjectInterface = 0;
                animDirection.Type = Scaleform::GFx::Value::VT_Boolean;
                animDirection.mValue.BValue = true;
                InvokeScaleformValue(MenuObj, "Animate", 0, &animDirection, 1);
                LoadDisplay3D(false, true);
                ReleaseScaleformValue(animDirection);
            }
            UIUtils::PlayMenuSound("UIWorkshopModeMenuHorizontal");
        }
    }
    else if (DPadInput == apEvent->QRawUserEvent() && apEvent->QReleased())
    {
        DPadInput = BSFixedString::QEmptyString();
    }
    else if (apEvent->QUserEvent() == UserEvents::QCancel() && apEvent->QJustPressed())
    {
        Actor* pCommandActor = pPlayer->GetActorDoingPlayerCommand();
        if (Workshop::IsPlacementItemWire())
        {
            BSTSingletonSDMBase_pinstanceS_ControlMap->PopInputContext(UserEvents::ICI_WORKSHOP_ADDENDUM);
        }
        if (pCommandActor)
        {
            pCommandActor->SetCommandState(false, false);
        }
        else if (Workshop::QNewItemMode())
        {
            Workshop::ToggleEditMode(workshopContext);
            DPadDown();
        }
        else if (Workshop::HasActiveEditItem())
        {
            Workshop::CancelActiveEdit(workshopContext);
        }
        else if (Workshop::CanStorePlacementItem())
        {
            Workshop::RequestStorePlacementItem(workshopContext);
        }
        else
        {
            DPadDown();
        }
        UpdateRequirements(false);
    }
    else if (apEvent->QUserEvent() == UserEvents::QAccept() || apEvent->QRawUserEvent() == UserEvents::QActivate())
    {
        unsigned int uicolumn = 0;
        Workshop::WorkshopMenuNode* pSelectedNode = Workshop::GetSelectedWorkshopMenuNode(Workshop_uiCurrentRow, uicolumn);
        TESObjectREFR* pPickRef = GetWorkshopPickRef();
        Actor* pPickActor = pPickRef ? pPickRef->AsActor() : 0;
        ObjectRefSmartPtr spplacementRef(Workshop_hPlacementItem);

        if (apEvent->QReleased())
        {
            if (bignoreReleaseS)
            {
                bignoreReleaseS = false;
            }
            else if (pPickActor && !pPickActor->IsDead(true))
            {
                if (pPickActor->HasKeywordDirect(WNPC_Command_KW_pForm))
                {
                    pPickActor->SetCommandState(true, true);
                    UpdateRequirements(false);
                }
                else
                {
                    SendHUDMessage::ShowHUDMessage(sWorkshopNPCCommandFail.uValue.str, "UIMenuCancel", true, true);
                }
            }
            else if (pPlayer->GetActorDoingPlayerCommand())
            {
                pPlayer->ActivatePickRef();
                UpdateRequirements(false);
            }
            else if (bInputAdjustMode)
            {
                Workshop::SetWorkshopAdjustInputMode(false);
                Workshop::SetAdjustmentMode(workshopContext, false);
                bInputAdjustMode = false;
                bVerticalAdjustment = false;
                bDisableAdjustOnThumbEvent = true;
                UpdateRequirements(false);
            }
            else if (!Workshop::QNewItemMode() && Workshop::HasPlacementItem() && !Workshop::HasActiveEditItem())
            {
                if (spplacementRef && Workshop::WorkshopCanSelectRef(*spplacementRef)
                    && (spplacementRef->IsSpline() || Workshop::HasRecipe(*spplacementRef) || Workshop::IsInventoryItem(*spplacementRef)))
                {
                    if (!Workshop::ItemNeedsRepair(spplacementRef) || nsWorkshopMenu::ItemCanBeRepaired(spplacementRef))
                    {
                        if (!Workshop::RequestRepairItem(workshopContext))
                        {
                            Workshop::UpdateActiveEdit(workshopContext, false);
                            UpdateRequirements(false);
                            BGSConstructibleObject* pRecipe = Workshop::GetRecipe(*spplacementRef);
                            BGSSoundDescriptorForm* pSound = pRecipe ? pRecipe->GetPickupSound() : 0;
                            if (pSound)
                            {
                                UIUtils::PlayMenuSound(pSound, true);
                            }
                            else
                            {
                                UIUtils::PlayMenuSound("UIWorkshopModeItemPutDownGeneric");
                            }
                        }
                    }
                }
            }
            else if (!Workshop::QNewItemMode() && Workshop::HasActiveEditItem())
            {
                if (Workshop::CanPlaceItem())
                {
                    Workshop::UpdateActiveEdit(workshopContext, false);
                    if (Workshop::IsPlacementItemWire())
                    {
                        Workshop::PlaceCurrentReference(workshopContext);
                    }
                    BGSConstructibleObject* pRecipe = spplacementRef ? Workshop::GetRecipe(*spplacementRef) : 0;
                    BGSSoundDescriptorForm* pSound = pRecipe ? pRecipe->GetPutdownSound() : 0;
                    if (pSound)
                    {
                        UIUtils::PlayMenuSound(pSound, true);
                    }
                    else
                    {
                        UIUtils::PlayMenuSound("UIWorkshopModeItemPutDownGeneric");
                    }
                }
                else
                {
                    UIUtils::PlayMenuSound("UIWorkshopModeItemPutDownFail");
                }
                UpdateRequirements(false);
            }
            else if (!bInEditMode && !Workshop::QNewItemMode() && CanBuildCurrentItem(Workshop_uiCurrentRow, uicolumn))
            {
                if (Workshop::GetBudgetFraction() >= 1.0f)
                {
                    UIUtils::PlayMenuSound("UIWorkshopModeItemPutDownFail");
                    Workshop::CancelActiveEdit(workshopContext);
                }
                else if (Workshop::CanPlaceItem())
                {
                    Workshop::ToggleEditMode(workshopContext);
                    BGSSoundDescriptorForm* pSound = (pSelectedNode && pSelectedNode->pRecipe) ? pSelectedNode->pRecipe->GetPickupSound() : 0;
                    if (pSound)
                    {
                        UIUtils::PlayMenuSound(pSound, true);
                    }
                    else
                    {
                        UIUtils::PlayMenuSound("UIWorkshopModeItemPickUpGeneric");
                    }
                }
                UpdateRequirements(false);
            }
            else if (Workshop::QNewItemMode() && !Workshop::IsPlacementItemWire())
            {
                if (Workshop::PlaceCurrentReference(workshopContext))
                {
                    Workshop::ResetItemLocalSpaceTransl();
                    if (Workshop::GetBudgetFraction() < 1.0f)
                    {
                        Workshop::CreateNewReference(workshopContext, false);
                    }
                    else
                    {
                        Workshop::CancelActiveEdit(workshopContext);
                    }
                    BGSSoundDescriptorForm* pSound = (pSelectedNode && pSelectedNode->pRecipe) ? pSelectedNode->pRecipe->GetPutdownSound() : 0;
                    if (pSound)
                    {
                        UIUtils::PlayMenuSound(pSound, true);
                    }
                    else
                    {
                        UIUtils::PlayMenuSound("UIWorkshopModeItemPutDownGeneric");
                    }
                    UpdateHappinessBar();
                }
                else
                {
                    UIUtils::PlayMenuSound("UIWorkshopModeItemPutDownFail");
                }
                if (!CanBuildCurrentItem(Workshop_uiCurrentRow, uicolumn) || Workshop::GetBudgetFraction() >= 1.0f)
                {
                    ResetOnInput();
                }
                unsigned int uiRowIdx = BSCloseTo(UpDownGlassAnimationInterpolator.QFinishValue(), real_3f800000, 0.01f) ? 2 : 1;
                bool bAnimate = !BSCloseTo(LeftRightGlassAnimationInterpolator[uiRowIdx].QFinishValue(), real_3f800000, 0.01f);
                LoadDisplay3D(bAnimate, true);
                UpdateRequirements(false);
            }
            else
            {
                DPadUp();
            }
        }
        else if (!pPickActor)
        {
            if ((Workshop::HasActiveEditItem() || Workshop::QNewItemMode())
                && !bInputAdjustMode
                && !bignoreReleaseS
                && apEvent->QHeldDownSecs() > 0.25f)
            {
                Workshop::SetWorkshopAdjustInputMode(true);
                Workshop::SetAdjustmentMode(workshopContext, true);
                bInputAdjustMode = true;
            }
            if (!Workshop::HasActiveEditItem()
                && !Workshop::QNewItemMode()
                && !bignoreReleaseS
                && apEvent->QHeldDownSecs() > 1.0f
                && !Workshop::CanScrapPlacementRef(true)
                && Workshop::IsValidMultiSelectPlacementItem())
            {
                Workshop::UpdateActiveEdit(workshopContext, true);
                Workshop::ExpandActiveEdit();
                bignoreReleaseS = true;
            }
            UpdateRequirements(false);
        }
    }
    else if (apEvent->QUserEvent() == UserEvents::QXButton())
    {
        if (apEvent->QReleased())
        {
            TESObjectREFR* pPickRef = GetWorkshopPickRef();
            if (pPickRef && pPickRef->HasKeywordDirect(WNPC_Move_KW_pForm) && !pPickRef->IsDead(false))
            {
                ObjectRefHandle href = pPickRef->GetHandle();
                BGSKeyword* pIncludeKeyword = MapMarkerRaider_DO_pForm;
                ObjectRefSmartPtr spworkshop(Workshop_hCurrentWorkshop);
                bool bUseInclude = spworkshop && spworkshop->HasKeywordDirect(pIncludeKeyword);
                nsWS_Caravan::ShowMenu(
                    href,
                    WorkshopAssignHome_DO_pForm,
                    BSString(sWNPCConfirmNewHome.uValue.str),
                    0,
                    bUseInclude ? &IncludeList : 0,
                    bUseInclude ? 0 : &ExcludeList,
                    false, true, false, false, false, 0, 0);
            }
            else if ((Workshop::QNewItemMode() || !Workshop::RequestScrapPlacementItem(workshopContext) || Workshop::HasActiveEditItem())
                && pPickRef && pPickRef->AsActor() && !pPickRef->IsDead(true))
            {
                SendHUDMessage::ShowHUDMessage(sWorkshopNPCMoveFail.uValue.str, "UIMenuCancel", true, true);
            }
        }
        UpdateRequirements(false);
    }
    else if (apEvent->QUserEvent() == UserEvents::QRShoulder() && apEvent->QJustPressed())
    {
        if (bInputAdjustMode)
        {
            Workshop::RecenterPlacementRef(workshopContext);
        }
        else
        {
            TESObjectREFR* pPickRef = GetWorkshopPickRef();
            unsigned int uicolumn = 0;
            Workshop::WorkshopMenuNode* pSelectedNode = Workshop::GetSelectedWorkshopMenuNode(Workshop_uiCurrentRow, uicolumn);
            BGSPerk* pLocalLeaderPerk = WorkshopLocalLeaderPerk_DO_pForm;
            if (pPickRef && pPickRef->HasKeywordDirect(WNPC_Caravan_KW_pForm))
            {
                if (pLocalLeaderPerk && pPlayer->GetPerkRank(pLocalLeaderPerk) != 0)
                {
                    ObjectRefHandle href = pPickRef->GetHandle();
                    BGSKeyword* pIncludeKeyword = MapMarkerRaider_DO_pForm;
                    ObjectRefSmartPtr spworkshop(Workshop_hCurrentWorkshop);
                    bool bUseInclude = spworkshop && spworkshop->HasKeywordDirect(pIncludeKeyword);
                    nsWS_Caravan::ShowMenu(
                        href,
                        WorkshopAssignCaravan_DO_pForm,
                        BSString(sWNPCConfirmCaravan.uValue.str),
                        0,
                        bUseInclude ? &IncludeList : 0,
                        bUseInclude ? 0 : &ExcludeList,
                        false, true, false, false, false, 0, 0);
                }
                else
                {
                    UIUtils::PlayMenuSound(sWorkshopNPCCaravanFail.uValue.str);
                }
            }
            else if (pSelectedNode && pSelectedNode->pRecipe)
            {
                unsigned int result = ShouldShowTagForSearch();
                ObjectRefSmartPtr spworkshopsharedcont(Workshop::QSharedWorkshopContainer());
                if (result > 0)
                {
                    pSelectedNode->pRecipe->ForEachRequiredItem(lambda_7802e7d6555e5c3b926681972d0f9a60(spworkshopsharedcont, result));
                }
                UpdateRequirements(false);
            }
            else
            {
                SendHUDMessage::ShowHUDMessage(sWorkshopNPCCaravanFail.uValue.str, "UIMenuCancel", true, true);
            }
        }
    }
    else if (apEvent->QUserEvent() == UserEvents::QCloseMenu())
    {
        if (Workshop::HasActiveEditItem())
        {
            Workshop::CancelActiveEdit(workshopContext);
        }
        if (apEvent->QJustPressed())
        {
            bExitDebounce = true;
        }
        if (apEvent->QReleased() && bExitDebounce)
        {
            Workshop::ToggleWorkshopMode(workshopContext, 0);
        }
    }
    else if (apEvent->QUserEvent() == UserEvents::QYButton())
    {
        if (apEvent->QReleased())
        {
            ObjectRefSmartPtr spplacementRef(Workshop_hPlacementItem);
            ObjectRefSmartPtr spcurrentConnection(Workshop_hCurrentPowerConnection);
            bool bIsEditingSpline = spplacementRef && Workshop::HasActiveEditItem() && spplacementRef->IsSpline();
            unsigned int count = 0;
            if (spplacementRef && PowerUtils::ItemIsPowerConnection(*spplacementRef))
            {
                if (Workshop::GetBuildCount(Workshop_WireNode, count) != 0)
                {
                    Workshop::SetPowerConnectionItem(Workshop_hPlacementItem);
                    if (!bInEditMode)
                    {
                        Workshop::ToggleEditMode(workshopContext);
                    }
                    Workshop::CreateNewReference(workshopContext, true);
                    Workshop::PlaceCurrentReference(workshopContext);
                    UpdateRequirements(true);
                }
                else
                {
                    SendHUDMessage::ShowHUDMessage(sWorkshopNotEnoughCopper.uValue.str, "UIMenuCancel", true, true);
                }
            }
            else if (bIsEditingSpline && spcurrentConnection)
            {
                if (Workshop::CanPlaceItem())
                {
                    Workshop::UpdateActiveEdit(workshopContext, false);
                    Workshop::PlaceCurrentReference(workshopContext);
                    UIUtils::PlayMenuSound("UIWorkshopModeItemPutDownGeneric");
                }
                else
                {
                    UIUtils::PlayMenuSound("UIWorkshopModeItemPutDownFail");
                }
            }
            else if (spcurrentConnection)
            {
                Workshop::PlaceCurrentReference(workshopContext);
                UpdateRequirements(true);
                ResetOnInput();
            }
        }
    }
    else if (apEvent->QUserEvent() == UserEvents::QLShoulder())
    {
        bVerticalAdjustment = !apEvent->QReleased() && bInputAdjustMode;
    }

    if (apEvent->QReleased())
    {
        UpdateButtonText();
        UpdateDisplayName();
    }
    apEvent->SetHandled_Stop();
}
