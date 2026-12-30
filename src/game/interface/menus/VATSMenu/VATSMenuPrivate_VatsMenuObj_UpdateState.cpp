// src: PC_PDB_2019 0x140bdbe40 (function name, parameter and the locals)
// src: PC_PDB_2019 class layouts (VATSMenuPrivate::VatsMenuObj fields and offsets); further stand-in members named by offset
#define NDEBUG   // release build: no DirectXMath alignment asserts
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "NiPoint2.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "NiPoint4.h"
#include "NiMatrix3.h"
#include "NiTransform.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "ActorValueOwner.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "BSPointerHandle.h"
#include "OBJ_REFR.h"
#include "Setting.h"
#include <float.h>
#include <math.h>
#include <new>
#include <xmmintrin.h>
#include <DirectXMath.h>
#include "shared/HandleManager.h"
#include "types/BGSKeyword.h"
#include "types/BGSSoundDescriptorForm.h"


class __declspec(align(16)) NiPoint3AAlign : public NiPoint3
{
public:
    NiPoint3AAlign() {}
    NiPoint3AAlign(const NiPoint3& pt) { x = pt.x; y = pt.y; z = pt.z; }
    NiPoint3AAlign(const NiPoint3A& pt) { DirectX::XMStoreFloat4A(QFloat4(), DirectX::XMLoadFloat4A(reinterpret_cast<const DirectX::XMFLOAT4A*>(&pt))); }
    NiPoint3AAlign(const __m128& kV) { DirectX::XMStoreFloat4A(QFloat4(), kV); }
    const NiPoint3AAlign& operator=(const NiPoint3& pt) { x = pt.x; y = pt.y; z = pt.z; return *this; }
    const NiPoint3AAlign& operator=(const NiPoint3A& pt) { DirectX::XMStoreFloat4A(QFloat4(), DirectX::XMLoadFloat4A(reinterpret_cast<const DirectX::XMFLOAT4A*>(&pt))); return *this; }
    const NiPoint3AAlign& operator=(const NiPoint3AAlign& pt) { DirectX::XMStoreFloat4A(QFloat4(), DirectX::XMLoadFloat4A(reinterpret_cast<const DirectX::XMFLOAT4A*>(&pt))); return *this; }
    const NiPoint3AAlign& operator=(const __m128& kV) { DirectX::XMStoreFloat4A(QFloat4(), kV); return *this; }
    operator __m128() const { return DirectX::XMLoadFloat4A(QFloat4()); }
    DirectX::XMFLOAT4A* QFloat4() { return reinterpret_cast<DirectX::XMFLOAT4A*>(this); }
    const DirectX::XMFLOAT4A* QFloat4() const { return reinterpret_cast<const DirectX::XMFLOAT4A*>(this); }
    unsigned char pad_000c[0x4];
};

class Actor;
class ActorValueInfo;
class ShowingVATSCritAnim;
class ImageSpaceModifierInstance;

extern SettingT<GameSettingCollection> fVATSCriticalChargeLimit;
extern SettingT<INISettingCollection> fVATSOffscreenPartFocusDelay;
extern SettingT<INISettingCollection> fVATSTargetSelectSec;
extern SettingT<INISettingCollection> fVATSThumbstickSelectionAngle;
extern SettingT<INISettingCollection> fVATSThumbstickSelectionAnglePower;

extern "C" bool VATSMenuPrivate_bPlayCriticalAvailable;
extern "C" BGSKeyword* VATSRestrictedTarget_DO_pForm;
extern "C" const NiPoint2 NiPoint2_ZERO;   // NiPoint2::ZERO

inline bool operator!=(const NiPoint2& arPt1, const NiPoint2& arPt2)
{
    return arPt1.x != arPt2.x || arPt1.y != arPt2.y;
}
extern "C" const __m128 DirectX_g_XMInfinity;   // g_XMInfinity

class NiTimeController;
class NiExtraDataContainer;
class NiNode;
class NiAVObject : public NiRefObject
{
public:
    void* m_kName_pData;
    NiTimeController* m_spControllers_m_pObject;
    NiExtraDataContainer* pExtra;
    NiNode* m_pkParent;
    NiTransform local;   // 0x30
    NiTransform world;   // 0x70
    const NiTransform& GetWorldTransform() const { return world; }
    const NiPoint3& GetWorldTranslate() const { return GetWorldTransform().m_Translate; }
};

// Q14: stand-in for the keyword interface base (slot 1 is HasKeyword)
class IKeywordFormBaseStandIn
{
public:
    virtual ~IKeywordFormBaseStandIn();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const void* apInstanceData) const;
};

class EventSinkStandIn30 { public: virtual ~EventSinkStandIn30(); };
class EventSinkStandIn38 { public: virtual ~EventSinkStandIn38(); };
class EventSinkStandIn40 { public: virtual ~EventSinkStandIn40(); };
class AnimGraphHolderStandIn48 { public: virtual ~AnimGraphHolderStandIn48(); };

// src: PDB 1.10.155 (TESObjectREFR's bases and data; its further virtual slots named by offset)
class TESObjectCELL;
class LOADED_REF_DATA;
class BGSInventoryList;
class ExtraDataList;
class TESObjectREFR : public TESForm, public BSHandleRefObject, public EventSinkStandIn30, public EventSinkStandIn38,
    public EventSinkStandIn40, public AnimGraphHolderStandIn48, public IKeywordFormBaseStandIn, public ActorValueOwner
{
public:
    virtual void vfunc_250();
    virtual void vfunc_258();
    virtual void vfunc_260();
    virtual void vfunc_268();
    virtual void vfunc_270();
    virtual void vfunc_278();
    virtual void vfunc_280();
    virtual void vfunc_288();
    virtual void vfunc_290();
    virtual void vfunc_298();
    virtual void vfunc_2a0();
    virtual void vfunc_2a8();
    virtual void vfunc_2b0();
    virtual void vfunc_2b8();
    virtual void vfunc_2c0();
    virtual void vfunc_2c8();
    virtual void vfunc_2d0();
    virtual void vfunc_2d8();
    virtual void vfunc_2e0();
    virtual void vfunc_2e8();
    virtual void vfunc_2f0();
    virtual void vfunc_2f8();
    virtual void vfunc_300();
    virtual void vfunc_308();
    virtual void vfunc_310();
    virtual void vfunc_318();
    virtual void vfunc_320();
    virtual void vfunc_328();
    virtual void vfunc_330();
    virtual void vfunc_338();
    virtual void vfunc_340();
    virtual void vfunc_348();
    virtual void vfunc_350();
    virtual void vfunc_358();
    virtual void vfunc_360();
    virtual void vfunc_368();
    virtual void vfunc_370();
    virtual void vfunc_378();
    virtual void vfunc_380();
    virtual void vfunc_388();
    virtual void vfunc_390();
    virtual void vfunc_398();
    virtual void vfunc_3a0();
    virtual void vfunc_3a8();
    virtual void vfunc_3b0();
    virtual void vfunc_3b8();
    virtual void vfunc_3c0();
    virtual void vfunc_3c8();
    virtual void vfunc_3d0();
    virtual void vfunc_3d8();
    virtual void vfunc_3e0();
    virtual void vfunc_3e8();
    virtual void vfunc_3f0();
    virtual void vfunc_3f8();
    virtual void vfunc_400();
    virtual void vfunc_408();
    virtual void vfunc_410();
    virtual void vfunc_418();
    virtual void vfunc_420();
    virtual void vfunc_428();
    virtual void vfunc_430();
    virtual void vfunc_438();
    virtual void vfunc_440();
    virtual void vfunc_448();
    virtual void vfunc_450();
    virtual void vfunc_458();
    virtual NiAVObject* Get3D() const;   // slot +0x460
    virtual void vfunc_468();
    virtual void vfunc_470();
    virtual void vfunc_478();
    virtual void vfunc_480();
    virtual void vfunc_488();
    virtual void vfunc_490();
    virtual void vfunc_498();
    virtual void vfunc_4a0();
    virtual void vfunc_4a8();
    virtual void vfunc_4b0();
    virtual void vfunc_4b8();
    virtual void vfunc_4c0();
    virtual void vfunc_4c8();
    virtual void vfunc_4d0();
    virtual void vfunc_4d8();
    virtual void vfunc_4e0();
    virtual void vfunc_4e8();
    virtual void vfunc_4f0();
    virtual void vfunc_4f8();
    virtual void vfunc_500();
    virtual void vfunc_508();
    virtual void vfunc_510();
    virtual void vfunc_518();
    virtual void vfunc_520();
    virtual void vfunc_528();
    virtual void vfunc_530();
    virtual void vfunc_538();
    virtual void vfunc_540();
    virtual void vfunc_548();
    virtual void vfunc_550();
    virtual void vfunc_558();
    virtual void vfunc_560();
    virtual void vfunc_568();
    virtual void vfunc_570();
    virtual void vfunc_578();
    virtual void vfunc_580();
    virtual void vfunc_588();
    virtual void vfunc_590();
    virtual void vfunc_598();
    virtual void vfunc_5a0();
    virtual void vfunc_5a8();
    virtual void vfunc_5b0();
    virtual void vfunc_5b8();
    virtual void vfunc_5c0();
    virtual void vfunc_5c8();
    virtual void vfunc_5d0();
    virtual void vfunc_5d8();
    virtual void vfunc_5e0();
    virtual void vfunc_5e8();
    virtual void vfunc_5f0();
    virtual void vfunc_5f8();
    virtual bool IsDead(bool abNotEssential) const;   // slot +0x600
    const NiPoint3& GetLocation() const { return data.Location; }
    bool IsActor() const { return cFormType == 0x41; }
    void* unk60;
    void* pSinksA_pBuffer;
    void* unk70;
    void* unk78;
    void* pPendingRegistersA_pBuffer;
    void* unk88;
    void* unk90;
    void* pPendingUnregistersA_pBuffer;
    void* unka0;
    void* unka8;
    void* unkb0;
    TESObjectCELL* pParentCell;
    OBJ_REFR data;   // 0xc0
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    ExtraDataList* spExtraList_pPtr;
    void* unk108;
};

class Actor : public TESObjectREFR
{
public:
    const ActorValueInfo& GetActionCostActorValue() const;
    NiAVObject* GetRoot3D() const;
    void SetHeading(float afHeading);
    void SetLooking(float afLooking);
};

class PlayerCharacter : public Actor
{
public:
    float GetCriticalCharge() const { return fVATSCriticalCharge; }
    unsigned int GetCriticalCount() const { return uiVATSCriticalCount; }
    unsigned char pad_0110[0xc38];
    float fVATSCriticalCharge;          // 0xd48
    unsigned int uiVATSCriticalCount;   // 0xd4c
};

extern NiPointer<PlayerCharacter> pPlayer;
inline PlayerCharacter* GetPlayer() { return pPlayer; }

template <class T> struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apObject) { if (apObject) apObject->IncRef(); return apObject; }
    static void Release(T* apObject);
};

template <class T, template <class> class RefManager> class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(RefManager<T>::Acquire(arOther.get())) {}
    ~BSTSmartPointer() { RefManager<T>::Release(pPtr); }
    BSTSmartPointer& operator=(const BSTSmartPointer& arOther) { Reset(arOther.get()); return *this; }
    void Reset(T* apObject)
    {
        if (apObject != pPtr)
        {
            T* pOld = pPtr;
            pPtr = RefManager<T>::Acquire(apObject);
            RefManager<T>::Release(pOld);
        }
    }
    T* get() const { return pPtr; }
    T* operator->() const { return get(); }
    bool operator!=(const BSTSmartPointer& arOther) const { return get() != arOther.get(); }
    T& operator*() const { return *get(); }
    T* pPtr;
};


template<class Handle> class BSPointerHandleManager;
template<>
class BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >
{
public:
    class Entry
    {
    public:
        bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3e00000; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }

        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template<class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // The look-up through a handle it may clear; a stale handle is cleared.
    // @f4-second-body 0x14000ab60
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arspSmartPointerOut)
    {
        if (arHandle.iBits)
        {
            const unsigned int uiEntryIndex = arHandle.iBits & 0x1fffff;
            const unsigned int uiEntryAge = arHandle.iBits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiEntryIndex];
            arspSmartPointerOut = static_cast<T*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
            if (!rEntry.IsValid(uiEntryAge) || (arspSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex)
            {
                arHandle.iBits = 0;
                arspSmartPointerOut = 0;
            }
        }
        else
        {
            arspSmartPointerOut = 0;
        }
        return arspSmartPointerOut != 0;
    }
};

namespace ActionPoints
{
    enum Action { ACTION_NONE = 0 };
}
// ActionPoints::IsMeleeAttackAction  // src: PC_PDB_2019 0x140699520
extern "C" bool ActionPoints_IsAttackAction(ActionPoints::Action aeAction);

class VATSCommand
{
public:
    void IncRef() { _InterlockedIncrement(&iRefCount); }
    ActionPoints::Action GetAction() const { return eAction; }
    bool IsMeleeAttack() const { return ActionPoints_IsAttackAction(GetAction()); }
    const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& GetTarget() const { return hTarget; }
    bool IsCriticalAttack() const { return bCriticalAttack; }
    bool IsSpendingCriticalCharge() const { return bSpendCriticalCharge; }
    long iRefCount;   // 0x0
    ActionPoints::Action eAction;   // 0x4
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;   // 0x8
    unsigned int eLimb;   // 0xc
    NiPointer<NiAVObject> spAimAtObj;   // 0x10
    void* unk18;
    unsigned char pad_0020[0x100];
    unsigned char ucFireShots;   // 0x120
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
};

namespace BSContainer
{
    enum ForEachResult
    {
        FOR_EACH_STOP = 0,
        FOR_EACH_CONTINUE = 1
    };
}

template <class T> class BSTArrayConstIterator
{
public:
    explicit BSTArrayConstIterator(const T* apItem) : pItem(apItem) {}
    const T& operator*() const { return *pItem; }
    BSTArrayConstIterator& operator++() { ++pItem; return *this; }
    bool operator!=(const BSTArrayConstIterator& arOther) const { return pItem != arOther.pItem; }

protected:
    const T* pItem;
};

template <class T> class BSTArrayIterator : public BSTArrayConstIterator<T>
{
public:
    explicit BSTArrayIterator(T* apItem) : BSTArrayConstIterator<T>(apItem) {}
    T& operator*() const { return *const_cast<T*>(this->pItem); }
    BSTArrayIterator& operator++()
    {
        // Q14: the base part is named before it is advanced
        BSTArrayConstIterator<T>& rConstIterator = *this;
        ++rConstIterator;
        return *this;
    }
};

template <class T, class TAllocator> class BSTArrayStandIn : public TAllocator, public BSTArrayBase
{
public:
    unsigned int QSize() const { return size; }
    bool QEmpty() const { return QSize() == 0; }
    T* QItems() { return static_cast<T*>(QBuffer()); }
    const T* QItems() const { return static_cast<const T*>(QBuffer()); }
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(QEmpty() ? 0 : QItems()); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(QEmpty() ? 0 : QItems() + QSize()); }
    BSTArrayConstIterator<T> begin() const { return BSTArrayConstIterator<T>(QEmpty() ? 0 : QItems()); }
    BSTArrayConstIterator<T> end() const { return BSTArrayConstIterator<T>(QEmpty() ? 0 : QItems() + QSize()); }
    template <class TFunctor> BSContainer::ForEachResult ForEach(const TFunctor& arFunctor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::FOR_EACH_CONTINUE;
        for (const T& item : *this)
        {
            eResult = arFunctor(item);
            if (eResult != BSContainer::FOR_EACH_CONTINUE)
                break;
        }
        return eResult;
    }
    T& QItem(unsigned int auiIndex) { return QItems()[auiIndex]; }
    T& operator[](unsigned int auiIndex) { return QItem(auiIndex); }
};

class VATS;
extern "C" VATS* BSTSingletonSDMBase_pinstanceS_VATS;

class VATS
{
public:
    static VATS* QInstance() { return BSTSingletonSDMBase_pinstanceS_VATS; }
    bool GetCurrentAction(BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount>& arspCommand) const;
    static bool IsValidForCritical(const VATSCommand& arCommand);
    void UpdateVATSLight(const NiPoint3& arPos, const NiPointer<TESObjectREFR>& arspTarget);
    template <class TFunctor> void ForEachCommand(const TFunctor& arFunctor) const
    {
        BSAutoLock<BSSpinLock> locker(QueueLock);
        CommandQueue.ForEach(arFunctor);
    }
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    BSTArrayStandIn<BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> CommandQueue;   // 0x28
    unsigned char pad_0040[0x90];
    mutable BSSpinLock QueueLock;   // 0xd0
};
namespace Scaleform
{
    template <class T> class Ptr
    {
    public:
        T* GetPtr() const { return pObject; }
        T* operator->() const { return GetPtr(); }
        T* pObject;
    };
    namespace GFx
    {
        // Q14: private copy of the value with the SDK's inline constructors and destructor
        class Value
        {
        public:
            class ObjectInterface
            {
            public:
                bool SetMember(void* apData, const char* apName, const Value& arValue, bool abIsDObj);
                bool SetElement(void* apData, unsigned int auiIndex, const Value& arValue);
                void ObjectRelease(Value* apValue, void* apData);
            };
            enum ValueType { VT_Undefined = 0, VT_Number = 5, VT_DisplayObject = 10, VTC_ManagedBit = 0x40, VTC_TypeMask = 0x8f };
            Value() : pObjectInterface(0), Type(VT_Undefined) {}
            Value(double adValue) : pObjectInterface(0), Type(VT_Undefined)
            {
                mValue.NValue = adValue;
                ChangeType(VT_Number);
            }
            ~Value() { SetUndefined(); }
            ValueType GetType() const { return static_cast<ValueType>(Type & VTC_TypeMask); }
            bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
            bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
            void SetUndefined() { ChangeType(VT_Undefined); }
            bool SetMember(const char* apName, const Value& arValue) { return pObjectInterface->SetMember(mValue.pData, apName, arValue, IsDisplayObject()); }
            bool SetElement(unsigned int auiIndex, const Value& arValue) { return pObjectInterface->SetElement(mValue.pData, auiIndex, arValue); }

        protected:
            void ChangeType(ValueType aeType)
            {
                if (IsManagedValue())
                    ReleaseManagedValue();
                Type = aeType;
            }
            void ReleaseManagedValue()
            {
                pObjectInterface->ObjectRelease(this, mValue.pData);
                pObjectInterface = 0;
            }

            ObjectInterface* pObjectInterface;   // 0x0
            ValueType Type;   // 0x8
            union ValueUnion
            {
                double NValue;
                void* pData;
            } mValue;   // 0x10
            unsigned __int64 DataAux;   // 0x18
        };
        class Movie
        {
        public:
            void CreateArray(Value* apValue);
        };
    }
}

// Scaleform::GFx::Movie::CreateObject  // src: PC_PDB_2019 0x1420ff480
extern "C" void Scaleform_GFx_Movie_CreateObject(Scaleform::GFx::Movie* apMovie, Scaleform::GFx::Value* apValue, const char* apClassName, const Scaleform::GFx::Value* apArgs, unsigned int auiNumArgs);

class BSGFxObject : public Scaleform::GFx::Value
{
public:
    bool Invoke(const char* apName, Scaleform::GFx::Value* apResult);
    bool Invoke(const char* apName, Scaleform::GFx::Value* apResult, const Scaleform::GFx::Value* apArgs, unsigned int auiNumArgs);
};

class NiCamera
{
public:
    bool WorldPtToScreenPt3(const NiPoint3& arPt, float& arX, float& arY, float& arZ, float afZeroTolerance) const;
};
// Main::MenuRootCamera  // src: PC_PDB_2019 0x140d3c6b0
extern "C" NiCamera* Main_WorldRootCamera();

namespace VATSCamera
{
    struct StateOutput
    {
        NiMatrix3 Rotation;   // 0x0
        NiPoint3 Translation;   // 0x30
        float unk3c;
    };
    class LookAtCameraState
    {
    public:
        struct Data
        {
            Data(const NiPointer<NiAVObject>& arspTarget, const StateOutput& arState);
            ~Data();
            void* unk00;
            NiPointer<NiAVObject> spTarget;
            const StateOutput* pState;
        };
    };
    class Camera
    {
    public:
        template <class State, class StateData> void ActivateState(const StateData& arData, float afBlendTime);
        const StateOutput& GetCurrentState() const { return CurrentState; }
        StateOutput CurrentState;   // 0x0
    };
}

namespace MovementUtils
{
    float ComputeHeadingFromVector(const NiPoint3& arVector);
    float ComputePitchFromVector(const NiPoint3& arVector);
}
namespace UIUtils
{
    void PlayMenuSound(const char* apSound);
}
namespace InterfaceStrings
{
    const BSFixedString& QVATSMenu();
}
enum UI_MESSAGE_TYPE { UI_MESSAGE_TYPE_HIDE = 3 };
class UIMessageQueue;
extern "C" UIMessageQueue* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;

class UIMessageQueue
{
public:
    static UIMessageQueue* QInstance() { return BSTSingletonSDMBase_pinstanceS_UIMessageQueue; }
    void AddMessage(const BSFixedString& arMenu, UI_MESSAGE_TYPE aeType);
};

class TaskQueueInterface;
extern "C" TaskQueueInterface* TaskQueueInterface_pInstance;

class TaskQueueInterface
{
public:
    static TaskQueueInterface* QInstance() { return TaskQueueInterface_pInstance; }
    void QueueSetTimeSlowdown(float afSlowdown, float afPlayerSlowdown);
};

class HUDPerkVaultBoyData
{
public:
    bool QApplyCritical() const { return bApplyCritical; }
    bool QShowFourLeafClip() const { return bShowFourLeafClip; }
    BSFixedString strName;   // 0x0
    BGSSoundDescriptorForm* pSoundForm;
    bool bApplyCritical;   // 0x10
    bool bShowFourLeafClip;   // 0x11
    bool DialogueSpeechChallengeAnim;
};

// An optional value: storage plus a flag, the value built by copy on demand
template <class T> class BSTOptional
{
public:
    BSTOptional() : bHasValue(false) {}
    BSTOptional(const BSTOptional& arOther) : bHasValue(false)
    {
        if (arOther.HasValue())
            Create(arOther.QValue());
    }
    ~BSTOptional() { ClearValue(); }
    void ClearValue()
    {
        if (HasValue())
            DestructValue();
    }
    bool HasValue() const { return bHasValue; }
    T& QValue() { return *static_cast<T*>(QStorage()); }
    const T& QValue() const { return *static_cast<const T*>(QStorage()); }
    void* QStorage() { return &Storage; }
    const void* QStorage() const { return &Storage; }

private:
    void Create(const T& arValue)
    {
        new (QStorage()) T(arValue);
        bHasValue = true;
    }
    void DestructValue()
    {
        QValue().~T();
        bHasValue = false;
    }

    union StorageUnion
    {
        void* pAlign;
        unsigned char Bytes[sizeof(T)];
    } Storage;   // 0x0
    bool bHasValue;
};

enum CopyEventDataAction
{
    COPY_EVENT_DATA_CLEAR_RECEIVED = 1,
    COPY_EVENT_DATA_CLEAR_VALUE = 2
};

class HUDPerkVaultBoySwfDisplayEvent
{
public:
    typedef HUDPerkVaultBoyData ValueType;
    BSTOptional<HUDPerkVaultBoyData> Value;   // 0x0
};

template <class T> class BSTValueEventSink
{
public:
    // The sink's latched value: the optional data and the event flag
    class BSTEventValueData
    {
    public:
        BSTEventValueData() : bEventReceived(false) {}
        BSTEventValueData(const BSTEventValueData& arOther) : Value(arOther.Value), bEventReceived(arOther.bEventReceived) {}
        BSTOptional<typename T::ValueType> Value;   // 0x0
        bool bEventReceived;   // 0x20
    };
    virtual ~BSTValueEventSink();
    BSTEventValueData CopyEventData(CopyEventDataAction aeAction)
    {
        BSAutoLock<BSSpinLock> locker(DataLock);
        BSTEventValueData result(EventData);
        if (aeAction & COPY_EVENT_DATA_CLEAR_RECEIVED)
            EventData.bEventReceived = false;
        if (aeAction & COPY_EVENT_DATA_CLEAR_VALUE)
            EventData.Value.ClearValue();
        return result;
    }
    BSTEventValueData EventData;   // 0x8
    BSSpinLock DataLock;   // 0x30
};

template <class T> class BSTValueEventSource
{
public:
    bool SetValueIfDifferent(const bool& arValue);
    void* unk00;
    void* unk08;
    void* unk10;
};

template <class T> class BSTEventSource
{
public:
    void Notify(const T& arEvent);
};

class VATSCommandTargetEvent
{
public:
    VATSCommandTargetEvent(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arhTarget) : bHasValue(false) { SetValue(arhTarget); }
    ~VATSCommandTargetEvent() { ClearValue(); }
    void SetValue(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arhTarget)
    {
        hTarget = arhTarget;
        bHasValue = true;
    }
    void ClearValue() { bHasValue = false; }
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;   // 0x0
    bool bHasValue;   // 0x4
};

class VATSForcedEnemyHealthPercentEvent
{
public:
    VATSForcedEnemyHealthPercentEvent() : bHasValue(false) {}
    ~VATSForcedEnemyHealthPercentEvent() { ClearValue(); }
    void ClearValue() { bHasValue = false; }
    float fValue;   // 0x0
    bool bHasValue;   // 0x4
};

class BSTGlobalEventStandIn
{
public:
    void* unk00;
    void* unk08;
    void* unk10;   // the kill-event source list the event sources register with
};
extern "C" BSTGlobalEventStandIn* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;

namespace BSTGlobalEvent
{
    template <class T> class EventSource
    {
    public:
        EventSource(void* apGlobalEventSource);
        void* unk00;
        void* unk08;
        BSTEventSource<T> Source;   // 0x10
    };
}
extern "C" BSTGlobalEvent::EventSource<VATSCommandTargetEvent>* BSTSingletonSDMBase_pinstanceS_EventSource_VATSCommandTargetEvent;
extern "C" BSTGlobalEvent::EventSource<VATSForcedEnemyHealthPercentEvent>* BSTSingletonSDMBase_pinstanceS_EventSource_VATSForcedEnemyHealthPercentEvent;
extern "C" void* BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_VATSCommandTargetEvent;
extern "C" void* BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_VATSForcedEnemyHealthPercentEvent;

// Q14: builds a global event source in its static buffer
template <class T>
inline void CreateGlobalEventSource(BSTGlobalEvent::EventSource<T>*& arpInstance, void* apBuffer)
{
    arpInstance = new (apBuffer) BSTGlobalEvent::EventSource<T>(&BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->unk10);
}

// Q14: the global event source's lazily built singleton
template <class T>
inline BSTGlobalEvent::EventSource<T>* GetGlobalEventSource(BSTGlobalEvent::EventSource<T>*& arpInstance, void* apBuffer)
{
    if (!arpInstance)
        CreateGlobalEventSource(arpInstance, apBuffer);
    return arpInstance;
}

// Q14: the engine's safe arc cosine
extern "C" const float real_40490fdb;   // pi
inline float SafeACos(float afValue)
{
    if (afValue > -1.0f)
    {
        if (afValue < 1.0f)
            return acosf(afValue);
        return 0.0f;
    }
    return real_40490fdb;
}

// Q14: a smooth step from one value to another
inline float SmoothStep(float afFrom, float afTo, float afT)
{
    return (3.0f - afT * 2.0f) * (afT * afT) * (afTo - afFrom) + afFrom;
}

// Q14: a value kept inside a range
inline float NiClamp(float afValue, float afMin, float afMax)
{
    return afValue > afMax ? afMax : (afValue < afMin ? afMin : afValue);
}

// Q14: true for a screen position close to the edge of the screen
inline bool IsNearScreenEdge(const NiPoint3& arScreen)
{
    return fabsf(arScreen.x - 0.5f) > 0.4f || fabsf(arScreen.y - 0.5f) > 0.4f;
}

// Q14: a target's score, lower is better
inline float ScoreTarget(float afCrossAngle, float afFacingAngle)
{
    return powf(afCrossAngle, fVATSThumbstickSelectionAnglePower.Float()) * afFacingAngle;
}

// Q14: one row of a matrix
inline const NiPoint4& GetRow(const NiMatrix3& arMatrix, unsigned int auiRow)
{
    return arMatrix.m_pEntry[auiRow];
}

// Q14: a matrix row read as one SIMD value
inline __m128 LoadRow(const NiPoint4& arRow)
{
    return DirectX::XMLoadFloat4A(reinterpret_cast<const DirectX::XMFLOAT4A*>(&arRow));
}

// Q14: the engine's SIMD unitize (zero for a zero or infinite length)
inline __m128 UnitizeVector(__m128 aV)
{
    __m128 vZeroMask = DirectX::XMVectorZero();
    __m128 vLength = DirectX::XMVectorSqrt(DirectX::XMVector3Dot(aV, aV));
    vZeroMask = DirectX::XMVectorNotEqual(vLength, vZeroMask);
    __m128 vResult = DirectX::XMVectorDivide(aV, vLength);
    vLength = DirectX::XMVectorNotEqual(vLength, DirectX_g_XMInfinity);
    vResult = DirectX::XMVectorAndInt(vResult, vZeroMask);
    vResult = DirectX::XMVectorAndInt(vResult, vLength);
    return vResult;
}

// Q14: one row of a matrix as one SIMD value
inline __m128 LoadRow(const NiMatrix3& arMatrix, unsigned int auiRow)
{
    return LoadRow(GetRow(arMatrix, auiRow));
}

inline float Dot3(__m128 aV1, __m128 aV2)
{
    return DirectX::XMVectorGetX(DirectX::XMVector3Dot(aV1, aV2));
}

class BSGFxShaderFXTarget : public BSGFxObject
{
public:
    virtual ~BSGFxShaderFXTarget();
};

namespace VATSMenuPrivate
{
    enum MenuStateIndex
    {
        MENU_STATE_PART_SELECT = 3,
        MENU_STATE_TARGET_SELECT = 4,
        MENU_STATE_PLAYBACK = 5
    };
    struct MenuStateInfo
    {
        unsigned int eType;   // 0x0: 1 for a timed transition
        MenuStateIndex eNextState;   // 0x4
        void* unk08;
        void* unk10;
    };
    extern "C" MenuStateInfo MenuStates[];
    inline const MenuStateInfo& GetMenuState(MenuStateIndex aeState) { return MenuStates[aeState]; }

    struct TargetHeading
    {
        unsigned int uiTargetIndex;   // 0x0
        float fHeading;   // 0x4
    };
    struct ThumbstickInputHandler
    {
        NiPoint2 Input;   // 0x0
        float unk08;
        bool bInputAllowed;   // 0xc
        void SetInputAllowed(bool abAllowed) { bInputAllowed = abAllowed; }
        const NiPoint2& QInput() const { return Input; }
        bool HasInput() const { return Input != NiPoint2_ZERO; }
    };
    struct PartInfo
    {
        void* unk00;
        NiPointer<NiAVObject> spPartObj;   // 0x8
        unsigned char pad_0010[0x1c];
        float GetChanceToHit() const { return fChanceToHit; }
        bool IsChanceToHitDirty() const { return bChanceToHitDirty; }
        void SetChanceToHitDirty(bool abDirty) { bChanceToHitDirty = abDirty; }
        const NiPointer<NiAVObject>& GetPartObject() const { return spPartObj; }
        float fChanceToHit;   // 0x2c
        float unk30;
        bool bChanceToHitDirty;   // 0x34
    };
    template <unsigned int N> class BSTSmallArrayHeapAllocatorStandIn
    {
    public:
        bool IsLocal() const { return (uiFlags >> 31) != 0; }
        void* QLocalBuffer() { return &InlineBuffer; }
        const void* QLocalBuffer() const { return &InlineBuffer; }
        void* QHeapBuffer() { return InlineBuffer.pHeap; }
        const void* QHeapBuffer() const { return InlineBuffer.pHeap; }
        void* QBuffer() { return IsLocal() ? QLocalBuffer() : QHeapBuffer(); }
        const void* QBuffer() const { return IsLocal() ? QLocalBuffer() : QHeapBuffer(); }

        unsigned int uiFlags;   // 0x0
        union Buffer
        {
            void* pHeap;
            unsigned char Local[N];
        } InlineBuffer;   // 0x8
    };

    bool CanShowMenu();
    void GetTargetPosition(const TESObjectREFR& arTarget, NiPoint3& arPos);

    class VatsMenuObj : public BSGFxShaderFXTarget
    {
    public:
        void SetMenuState(MenuStateIndex aeState);
        void PlayCriticalEffects();
    private:
        void UpdateState(float afTimeDelta);
        void RefreshActionPointMeter();
        void UpdateTargets(float afTimeDelta);
        void UpdateOcclusionQueries(float afTimeDelta);
        void SelectTarget(unsigned int auiIndex);
        bool GetCurrentTarget(NiPointer<TESObjectREFR>& arspTarget);
        unsigned int QNumTargets() const { return TargetsByHeadingA.QSize(); }
        NiPointer<TESObjectREFR>& QHeadingTarget(unsigned int auiIndex) { return TargetsA[TargetsByHeadingA[auiIndex].uiTargetIndex]; }
    public:

        unsigned char pad_0028[0xa8];
        Scaleform::Ptr<Scaleform::GFx::Movie> spMovie;   // 0xd0
        Scaleform::GFx::Value ASCodeObj;   // 0xd8
        unsigned char pad_00f8[0x28];
        VATSCamera::Camera Camera;   // 0x120
        unsigned char pad_0160[0x80];
        VATSCamera::StateOutput SavedCameraState;   // 0x1e0
        BSTArrayStandIn<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator> TargetsA;   // 0x220
        BSTArrayStandIn<TargetHeading, BSTArrayHeapAllocator> TargetsByHeadingA;   // 0x238
        unsigned char pad_0250[0xc0];
        BSTArrayStandIn<PartInfo, BSTSmallArrayHeapAllocatorStandIn<896> > TargetBodyPartsA;   // 0x310
        unsigned char pad_06a0[0xb90];
        unsigned int uiHeadingTargetIndex;   // 0x1230
        unsigned int uiSelectedPartIndex;   // 0x1234
        MenuStateIndex eStateIndex;   // 0x1238
        NiPointer<ImageSpaceModifierInstance> spMenuImagespace;   // 0x1240
        unsigned char pad_1248[0x2d0];
        BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> spPrevPlaybackCommand;   // 0x1518
        ThumbstickInputHandler PartSelectionInput;   // 0x1520
        ThumbstickInputHandler TargetSelectionInput;   // 0x1530
        BSTValueEventSink<HUDPerkVaultBoySwfDisplayEvent> CurrentPerkVB;   // 0x1540
        BSTValueEventSource<ShowingVATSCritAnim> ShowingCritAnimation;   // 0x1578
        float fTransitionDurationSec;   // 0x1590
        float fTransitionElapsedSec;   // 0x1594
        float fTransitionBeginTimeMult;   // 0x1598
        float fTransitionEndTimeMult;   // 0x159c
        float fPrevActionPoints;   // 0x15a0
        float fPrevCriticalCharge;   // 0x15a4
        unsigned int uiPrevCriticalCount;   // 0x15a8
        float fPartChanceUpdateTimer;   // 0x15ac
        float fOccQueryIssueTimer;   // 0x15b0
        float fTargetSelectTimer;   // 0x15b4
        float fUpdateTargetsTimer;   // 0x15b8
        float MeleeMaxStraightLineDist;   // 0x15bc
        float MeleeMaxValidDistance;   // 0x15c0
        float MeleeMinDistToApplyDmgBonus;   // 0x15c4
        float MeleeDmgMultAtMaxDist;   // 0x15c8
        bool bWantFreeLook;   // 0x15cc
        bool bExitInputPressed;   // 0x15cd
        bool bCameraFocusedOnPart;   // 0x15ce
        bool bMeleeAttacking;   // 0x15cf
        bool bPlayerCoverPeeking;   // 0x15d0
    };
}

class ImageSpaceModifierInstance : public NiRefObject
{
public:
    void SetStrength(float afStrength) { fStrength = afStrength; }
    void SetTarget(NiAVObject* apTarget) { spTarget = apTarget; }
    float fStrength;   // 0x10
    float unk14;
    NiPointer<NiAVObject> spTarget;   // 0x18
};

// @f4-second-body 0x140bdb7a0
bool VATSMenuPrivate::VatsMenuObj::GetCurrentTarget(NiPointer<TESObjectREFR>& arspTarget)
{
    if (uiHeadingTargetIndex < TargetsByHeadingA.QSize())
        arspTarget = TargetsA[TargetsByHeadingA[uiHeadingTargetIndex].uiTargetIndex];
    else
        arspTarget = 0;
    return arspTarget != 0;
}

// src: PC_PDB_2019 0x140bdbe40
void VATSMenuPrivate::VatsMenuObj::UpdateState(float afTimeDelta)
{
    const MenuStateInfo& currentState = GetMenuState(eStateIndex);
    if (currentState.eType == 1)
    {
        float fElapsed = afTimeDelta + fTransitionElapsedSec;
        if (fElapsed >= fTransitionDurationSec)
            fElapsed = fTransitionDurationSec;
        fTransitionElapsedSec = fElapsed;
        if (fTransitionEndTimeMult >= 0.0f)
        {
            float fTimeMult = fTransitionEndTimeMult;
            if (fTransitionDurationSec > 0.0f)
            {
                float fRatio = fElapsed / fTransitionDurationSec;
                fTimeMult = SmoothStep(fTransitionBeginTimeMult, fTransitionEndTimeMult, fRatio);
                if (fTimeMult < 0.0f)
                    fTimeMult = 0.0f;
            }
            TaskQueueInterface::QInstance()->QueueSetTimeSlowdown(fTimeMult, 1.0f);
        }
        if (fTransitionElapsedSec >= fTransitionDurationSec)
            SetMenuState(currentState.eNextState);
    }

    float fActionPoints = GetPlayer()->GetActorValue(GetPlayer()->GetActionCostActorValue());
    if (fActionPoints < fPrevActionPoints)
        RefreshActionPointMeter();
    fPrevActionPoints = fActionPoints;

    switch (eStateIndex)
    {
    case MENU_STATE_PLAYBACK:
    {
        BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> spcurrentCommand;
        if (VATS::QInstance()->GetCurrentAction(spcurrentCommand))
        {
            GetGlobalEventSource(BSTSingletonSDMBase_pinstanceS_EventSource_VATSCommandTargetEvent, &BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_VATSCommandTargetEvent)->Source.Notify(VATSCommandTargetEvent(spcurrentCommand->GetTarget()));
            GetGlobalEventSource(BSTSingletonSDMBase_pinstanceS_EventSource_VATSForcedEnemyHealthPercentEvent, &BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_VATSForcedEnemyHealthPercentEvent)->Source.Notify(VATSForcedEnemyHealthPercentEvent());
            if (spcurrentCommand != spPrevPlaybackCommand && spcurrentCommand->IsMeleeAttack() && spcurrentCommand->IsCriticalAttack() && !spcurrentCommand->IsSpendingCriticalCharge())
                PlayCriticalEffects();
        }
        spPrevPlaybackCommand = spcurrentCommand;

        unsigned int uiCriticalCount = GetPlayer()->GetCriticalCount();
        float fCriticalCharge = (float)uiCriticalCount * fVATSCriticalChargeLimit.Float() + GetPlayer()->GetCriticalCharge();
        unsigned int uivalidAttacks = 0;
        unsigned int uinumCommands = 0;
        bool bpotentialCriticalFound = false;
        VATS::QInstance()->ForEachCommand([&](const BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount>& arspCommand) -> BSContainer::ForEachResult
            {
                if (!bpotentialCriticalFound)
                    bpotentialCriticalFound = VATS::IsValidForCritical(*arspCommand);
                if (arspCommand->IsMeleeAttack())
                {
                    NiPointer<TESObjectREFR> sptarget;
                    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(arspCommand->hTarget, sptarget);
                    if (sptarget && !sptarget->IsDead(false))
                        ++uivalidAttacks;
                }
                ++uinumCommands;
                return BSContainer::FOR_EACH_CONTINUE;
            });

        BSTValueEventSink<HUDPerkVaultBoySwfDisplayEvent>::BSTEventValueData vaultBoyAnim = CurrentPerkVB.CopyEventData(COPY_EVENT_DATA_CLEAR_RECEIVED);
        if (vaultBoyAnim.bEventReceived && vaultBoyAnim.Value.HasValue())
        {
            HUDPerkVaultBoyData vbDisplayData = vaultBoyAnim.Value.QValue();
            if (vbDisplayData.QApplyCritical())
            {
                Invoke("ApplyCritical", 0);
                UIUtils::PlayMenuSound("UIVATSCriticalExecuted");
                ShowingCritAnimation.SetValueIfDifferent(true);
            }
            else if (vbDisplayData.QShowFourLeafClip())
            {
                Invoke("ShowFourLeafClip", 0);
                UIUtils::PlayMenuSound("UIPerkFourLeafCloverFill");
                ShowingCritAnimation.SetValueIfDifferent(true);
            }
        }

        if (bpotentialCriticalFound && ((fPrevCriticalCharge < fVATSCriticalChargeLimit.Float() && fCriticalCharge >= fVATSCriticalChargeLimit.Float()) || (uiCriticalCount != 0 && uiPrevCriticalCount == 0)))
        {
            Invoke("EnableCriticalButton", 0);
            if (VATSMenuPrivate_bPlayCriticalAvailable)
            {
                VATSMenuPrivate_bPlayCriticalAvailable = false;
                UIUtils::PlayMenuSound("UIVATSCriticalAvailable");
            }
        }
        else if (!bpotentialCriticalFound || (fPrevCriticalCharge >= fVATSCriticalChargeLimit.Float() && fCriticalCharge < fVATSCriticalChargeLimit.Float() && uiCriticalCount == 0))
        {
            Invoke("DisableCriticalButton", 0);
        }
        fPrevCriticalCharge = fCriticalCharge;
        uiPrevCriticalCount = uiCriticalCount;
        if (uivalidAttacks == 0 || uinumCommands == 1)
            Invoke("DisableAbortButton", 0);
        break;
    }
    case MENU_STATE_PART_SELECT:
    {
        if (!CanShowMenu())
        {
            UIMessageQueue* pQueue = UIMessageQueue::QInstance();
            pQueue->AddMessage(InterfaceStrings::QVATSMenu(), UI_MESSAGE_TYPE_HIDE);
            break;
        }
        if (bWantFreeLook)
        {
            SetMenuState(MENU_STATE_TARGET_SELECT);
            break;
        }
        UpdateTargets(afTimeDelta);
        UpdateOcclusionQueries(afTimeDelta);
        fTargetSelectTimer += afTimeDelta;
        NiPoint3AAlign camFacing(LoadRow(Camera.GetCurrentState().Rotation, 1));
        float fHeading = MovementUtils::ComputeHeadingFromVector(camFacing);
        float fPitch = MovementUtils::ComputePitchFromVector(camFacing);
        float fNegPitch = -fPitch;
        GetPlayer()->SetHeading(fHeading);
        GetPlayer()->SetLooking(fNegPitch);
        NiPointer<TESObjectREFR> spcurrentTarget;
        if (GetCurrentTarget(spcurrentTarget))
            VATS::QInstance()->UpdateVATSLight(GetPlayer()->GetLocation(), static_cast<TESObjectREFR*>(spcurrentTarget));
        if (!bCameraFocusedOnPart)
        {
            NiPointer<NiAVObject> sppartObj = uiSelectedPartIndex < TargetBodyPartsA.QSize() ? TargetBodyPartsA[uiSelectedPartIndex].GetPartObject() : NiPointer<NiAVObject>();
            if (sppartObj)
            {
                bool bFocus = false;
                if (fTargetSelectTimer >= fVATSOffscreenPartFocusDelay.Float())
                {
                    NiPoint3 screenPos(-FLT_MAX, -FLT_MAX, -FLT_MAX);
                    Main_WorldRootCamera()->WorldPtToScreenPt3(sppartObj->GetWorldTranslate(), screenPos.x, screenPos.y, screenPos.z, 1e-05f);
                    if (screenPos.z > 0.0f && IsNearScreenEdge(screenPos))
                        bFocus = true;
                }
                if (bFocus || bMeleeAttacking)
                {
                    Camera.ActivateState<VATSCamera::LookAtCameraState, VATSCamera::LookAtCameraState::Data>(VATSCamera::LookAtCameraState::Data(sppartObj, SavedCameraState), fVATSTargetSelectSec.Float());
                    bCameraFocusedOnPart = true;
                }
            }
        }
        if (TargetSelectionInput.HasInput() && TargetsA.QSize() > 1)
        {
            NiPoint3AAlign inputWorld(NiPoint3(TargetSelectionInput.QInput().x, 0.0f, TargetSelectionInput.QInput().y));
            const NiMatrix3& rot = Camera.GetCurrentState().Rotation;
            NiPoint3AAlign rotatedInput(_mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(inputWorld, inputWorld, 0x00), LoadRow(rot, 0)), _mm_mul_ps(_mm_shuffle_ps(inputWorld, inputWorld, 0x55), LoadRow(rot, 1))), _mm_mul_ps(_mm_shuffle_ps(inputWorld, inputWorld, 0xaa), LoadRow(rot, 2))));
            NiPoint3AAlign camCrossInput(DirectX::XMVector3Cross(camFacing, rotatedInput));
            camCrossInput = UnitizeVector(camCrossInput);
            // Q14: a local named in PC_PDB_2019; it is not read again below
            NiPoint3AAlign currentTargetPos(spcurrentTarget->data.Location);
            NiPointer<TESObjectREFR> spbestTarget;
            float fBestScore = FLT_MAX;
            for (NiPointer<TESObjectREFR>& rspTarget : TargetsA)
            {
                if (rspTarget != spcurrentTarget)
                {
                    NiPoint3AAlign targetVec;
                    GetTargetPosition(*rspTarget, targetVec);
                    targetVec = UnitizeVector(DirectX::XMVectorSubtract(targetVec, NiPoint3AAlign(Camera.GetCurrentState().Translation)));
                    NiPoint3AAlign camCrossTarget(DirectX::XMVector3Cross(camFacing, targetVec));
                    camCrossTarget = UnitizeVector(camCrossTarget);
                    float fCrossDot = Dot3(camCrossTarget, camCrossInput);
                    float fCrossAngle = SafeACos(fCrossDot);
                    float fFacingDot = Dot3(camFacing, targetVec);
                    float fFacingAngle = SafeACos(fFacingDot);
                    float fScore = ScoreTarget(fCrossAngle, fFacingAngle);
                    if (fScore < fBestScore)
                    {
                        fBestScore = fScore;
                        spbestTarget = rspTarget;
                    }
                }
            }
            unsigned int uiBestIndex = 0xFFFFFFFF;
            for (unsigned int i = 0; i < QNumTargets() && uiBestIndex == 0xFFFFFFFF; ++i)
            {
                if (QHeadingTarget(i) == spbestTarget)
                    uiBestIndex = i;
            }
            if (uiBestIndex != 0xFFFFFFFF)
            {
                SelectTarget(uiBestIndex);
                TargetSelectionInput.SetInputAllowed(false);
            }
        }
        else if (PartSelectionInput.HasInput())
        {
            unsigned int uiPrevPart = uiSelectedPartIndex;
            Scaleform::GFx::Value inputParams[3] = { (double)PartSelectionInput.QInput().x, (double)PartSelectionInput.QInput().y, (double)fVATSThumbstickSelectionAngle.Float() };
            Invoke("ProcessPartSelectionInput", 0, inputParams, 3);
            PartSelectionInput.SetInputAllowed(uiPrevPart == uiSelectedPartIndex);
        }
        break;
    }
    case MENU_STATE_TARGET_SELECT:
    {
        if (CanShowMenu())
        {
            UpdateTargets(afTimeDelta);
            UpdateOcclusionQueries(afTimeDelta);
            unsigned int uiBestIndex = uiHeadingTargetIndex;
            float fBestDot = -FLT_MAX;
            NiPoint3 facing;
            facing.x = GetRow(Camera.GetCurrentState().Rotation, 1).v.x;
            facing.y = GetRow(Camera.GetCurrentState().Rotation, 1).v.y;
            facing.z = GetRow(Camera.GetCurrentState().Rotation, 1).v.z;
            const NiPoint3 camPos(Camera.GetCurrentState().Translation.x, Camera.GetCurrentState().Translation.y, Camera.GetCurrentState().Translation.z);
            for (unsigned int i = 0; i < QNumTargets(); ++i)
            {
                TESObjectREFR* pTarget = QHeadingTarget(i);
                if (pTarget)
                {
                    NiPoint3 targetVec;
                    GetTargetPosition(*pTarget, targetVec);
                    targetVec.x -= camPos.x;
                    targetVec.y -= camPos.y;
                    targetVec.z -= camPos.z;
                    targetVec.Unitize();
                    float fDot = targetVec.Dot(facing);
                    if (fDot > 0.0f && fDot > fBestDot)
                    {
                        fBestDot = fDot;
                        uiBestIndex = i;
                    }
                }
            }
            if (uiBestIndex != uiHeadingTargetIndex && uiHeadingTargetIndex != 0xFFFFFFFF)
                SelectTarget(uiBestIndex);
            NiPointer<TESObjectREFR> spcurrentTarget;
            if (GetCurrentTarget(spcurrentTarget) && !bWantFreeLook)
            {
                VATS::QInstance()->UpdateVATSLight(GetPlayer()->GetLocation(), static_cast<TESObjectREFR*>(spcurrentTarget));
                if (PartSelectionInput.HasInput())
                    SetMenuState(MENU_STATE_PART_SELECT);
            }
        }
        else
        {
            UIMessageQueue* pQueue = UIMessageQueue::QInstance();
            pQueue->AddMessage(InterfaceStrings::QVATSMenu(), UI_MESSAGE_TYPE_HIDE);
        }
        break;
    }
    }

    NiPointer<TESObjectREFR> sptarget;
    if (uiHeadingTargetIndex < QNumTargets())
    {
        sptarget = QHeadingTarget(uiHeadingTargetIndex);
        if (sptarget && spMenuImagespace)
        {
            Actor* pActor = sptarget->IsActor() ? static_cast<Actor*>(static_cast<TESObjectREFR*>(sptarget)) : 0;
            NiAVObject* p3D = pActor ? pActor->GetRoot3D() : 0;
            if (!p3D)
                p3D = sptarget->Get3D();
            spMenuImagespace->SetTarget(p3D);
            spMenuImagespace->SetStrength(1.0f);
        }
    }

    NiCamera* pCamera = Main_WorldRootCamera();
    if (TargetBodyPartsA.QSize())
    {
        Scaleform::GFx::Value limbPosArray;
        spMovie->CreateArray(&limbPosArray);
        for (unsigned int i = 0; i < TargetBodyPartsA.QSize(); ++i)
        {
            Scaleform::GFx::Value limbPosObj;
            Scaleform_GFx_Movie_CreateObject(spMovie.GetPtr(), &limbPosObj, 0, 0, 0);
            NiPoint3 screenPos(-FLT_MAX, -FLT_MAX, -FLT_MAX);
            if (TargetBodyPartsA[i].GetPartObject())
            {
                pCamera->WorldPtToScreenPt3(TargetBodyPartsA[i].GetPartObject()->GetWorldTranslate(), screenPos.x, screenPos.y, screenPos.z, 1e-05f);
                bool bOnScreen = screenPos.z > 0.0f;
                limbPosObj.SetMember("x", Scaleform::GFx::Value((double)(bOnScreen ? screenPos.x : -1.0f)));
                limbPosObj.SetMember("y", Scaleform::GFx::Value((double)(bOnScreen ? 1.0f - screenPos.y : -1.0f)));
            }
            limbPosArray.SetElement(i, limbPosObj);
        }
        Invoke("UpdatePartPositions", 0, &limbPosArray, 1);
        if (!sptarget || !sptarget->HasKeyword(VATSRestrictedTarget_DO_pForm, 0))
        {
            for (unsigned int i = 0; i < TargetBodyPartsA.QSize(); ++i)
            {
                PartInfo& part = TargetBodyPartsA[i];
                if (part.GetChanceToHit() >= 0.0f && part.IsChanceToHitDirty())
                {
                    float fChance = part.GetChanceToHit() * 100.0f;
                    Scaleform::GFx::Value chanceToHitArgs[2] = { (double)(float)i, (double)(NiClamp(fChance, 0.0f, 95.0f)) };
                    Invoke("SetPartChanceToHit", 0, chanceToHitArgs, 2);
                    part.SetChanceToHitDirty(false);
                }
            }
        }
    }
}

