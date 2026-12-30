// Functions of game/interface/menus/LockpickingMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "NiMatrix3.h"
#include "BSSoundHandle.h"
#include "BSIntrusiveRefCounted.h"
#include "BSReadWriteLock.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include <intrin.h>
#include "shared/BSGFxShaderFXTarget.h"
#include "BSTArray_inst.h"
#include "BSHandleRefObject.h"
#include "shared/BSInputEventUser.h"
#include "shared/BSTAtomicValue.h"
#include "Actor.h"
#include "ActorValue.h"
#include "BSTEventSink.h"
#include "types/BSAnimationGraphEvent.h"
#include "ActorValueOwner.h"
#include "shared/BSTOptional.h"

// @f4 0x14129d520  game/interface/menus/LockpickingMenu.cpp:926
namespace ns_LockpickingMenu_CreateSweetSpot {
// src: PC_PDB_2019 0x14129d520

class ActorValueInfo;
class ButtonHintBar;
class NiControllerManager;
class NiControllerSequence;
class NiNode;
class TESObjectREFR;
struct UIShaderFXInfo;

template <class T>
class NiPointer {
public:
    T* m_pObject;
};



template <class T>
struct BSTSingletonImplicit {
    static T& QInstance();
};




struct BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent { struct Event; }

class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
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
{
};


class TBO_InstanceData : public BSIntrusiveRefCounted {
public:
    virtual ~TBO_InstanceData();
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class TRefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    ~BSTSmartPointer() {
        T* p = pObject;
        if (p) {
            if (_InterlockedDecrement(reinterpret_cast<long*>(&p->uiRefCount)) == 0) {
                delete p;
            }
        }
    }

    T* pObject;
};

class BGSObjectInstance {
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);

    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount> spInstanceData;
};

class BGSEntryPoint {
public:
    enum ENTRY_POINT {
        ENTRY_POINT_MOD_LOCKPICKING_SWEET_SPOT = 0x3B,
        ENTRY_POINT_MOD_LOCKPICKING_STARTING_ANGLE = 0x3F
    };

    static bool HandleEntryPoint(ENTRY_POINT aeEntryPoint, Actor* apPerkOwner, ...);
};

namespace GamePlayFormulas {
    float GetSweetSpotAngle(float afSkill, unsigned int auiLockLevel, unsigned int auiPicksBroken, float afPerkBonus);
    float GetPartialPickAngle(float afSkill, unsigned int auiLockLevel);
    float GetPickBreakSeconds(float afSkill, unsigned int auiLockLevel, float afMult);
}

namespace BSRandom {
    float Float(float afMin, float afMax);
    float Float0To1();
}

namespace Scaleform {
namespace GFx {

class Movie;

class FunctionHandler {
public:
    virtual ~FunctionHandler();
    unsigned int RefCount;
};

class Value {
public:
    enum ValueTypeControl {
        VTC_ConvertBit = 0x80,
        VTC_ManagedBit = 0x40,
        VTC_TypeMask = 0x0F
    };

    enum ValueType {
        VT_Undefined = 0x00,
        VT_Number = 0x05,
        VT_DisplayObject = 0x0A
    };

    class ObjectInterface {
    public:
        bool Invoke(void* pdata, Value* presult, const char* name, const Value* pargs, size_t nargs, bool isdobj);
        void ObjectRelease(Value* pval, void* pdata);
    };

    union ValueUnion {
        int IValue;
        unsigned int UIValue;
        double NValue;
        bool BValue;
        const char* pString;
        const char** pStringManaged;
        const wchar_t* pStringW;
        void* pData;
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    void SetNumber(double v) {
        if (IsManagedValue()) {
            pObjectInterface->ObjectRelease(this, mValue.pData);
            pObjectInterface = 0;
        }
        Type = VT_Number;
        mValue.NValue = v;
    }
    ~Value() {
        if (IsManagedValue()) {
            pObjectInterface->ObjectRelease(this, mValue.pData);
            pObjectInterface = 0;
        }
        Type = VT_Undefined;
    }

    bool IsManagedValue() const {
        return (Type & VTC_ManagedBit) != 0;
    }

    bool IsDisplayObject() const {
        return (Type & (VTC_ConvertBit | VTC_TypeMask)) == VT_DisplayObject;
    }

    bool Invoke(const char* name, Value* presult, const Value* pargs, size_t nargs) {
        return pObjectInterface->Invoke(mValue.pData, presult, name, pargs, nargs, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    unsigned __int64 DataAux;
};

} // namespace GFx

template <class T>
class Ptr {
public:
    T* pObject;
};

} // namespace Scaleform

class SWFToCodeFunctionHandler : public Scaleform::GFx::FunctionHandler {};



class IMenu
    : public SWFToCodeFunctionHandler
    , public BSInputEventUser
{
public:
    Scaleform::GFx::Value MenuObj;
    Scaleform::Ptr<Scaleform::GFx::Movie> pUIMovie;
    BSFixedString CustomRendererName;
    BSFixedString MenuName;
    unsigned int uiMenuFlags;
    BSTAtomicValue<unsigned int> AdvanceWithoutRenderCount;
    bool bPassesTopMenuTest;
    bool bMenuCanBeVisible;
    bool bHasQuadsForCumstomRenderer;
    bool bHasDoneFirstAdvanceMovie;
    unsigned char ucDepthPriority;
    int eInputContext;
};


struct HUDModeType {
    BSFixedString Name;
};


class GameMenuBase : public IMenu {
public:
    BSTArray<BSGFxShaderFXTarget*, BSTArrayHeapAllocator> ShaderFXObjectsA;
    BSGFxShaderFXTarget* pFilterHolder;
    ButtonHintBar* pButtonHintBar_mc;
    BSTArray<UIShaderFXInfo, BSTArrayHeapAllocator> CachedColorFXInfosA;
    BSTArray<UIShaderFXInfo, BSTArrayHeapAllocator> CachedBackgroundFXInfosA;
    BSReadWriteLock CachedQuadsLock;
    BSTOptional<HUDModeType> MenuHUDMode;
};



struct LockModelHandle {
    void* pEntry;
};

extern "C" {
    extern Actor* pPlayer_2;
    extern TESObjectREFR* LockpickingMenu_pLockTarget_S;
    extern unsigned int LockpickingMenu_eLockLevel_S;
    extern float fPickMaxAngle_uValue_str;
}

class LockpickingMenu : public GameMenuBase {
protected:
    void CreateSweetSpot();

public:
    NiMatrix3 OrigPickRotate;
    NiPoint3 OrigPickTranslate;
    NiControllerManager* pLockAnimManager;
    NiControllerSequence* pLockIntroAnim;
    NiControllerSequence* pLockRotateAnim;
    NiControllerManager* pPickAnimManager;
    NiControllerSequence* pPickIntroAnim;
    NiControllerSequence* pPickBendAnim;
    NiControllerSequence* pPickBreakAnim;
    NiControllerSequence* pCurrPickAnim;
    NiControllerSequence* pCurrLockAnim;
    LockModelHandle hLockModel;
    LockModelHandle hPickModel;
    NiPointer<NiNode> spLockRoot;
    float fCurrPickAnimElapsedSecs;
    float fCurrLockAnimElapsedSecs;
    float fPickAngle;
    float fLockAngle;
    float fLockDamagePickAngle;
    float fPickBreakSecs;
    BSSoundHandle hPickTensionSound;
    float fSweetSpotCenter;
    float fSweetSpotLength;
    float fPartialPickLength;
    unsigned int uiPicksBroken;
};

// src: PC_PDB_2019 0x14129d520
void LockpickingMenu::CreateSweetSpot() {
    float fSkill = pPlayer_2->GetClampedActorValue(*BSTSingletonImplicit<ActorValue>::QInstance().pLOCKPICKING);
    float fperkBonuses = 1.0f;
    BGSObjectInstance lockInstance(LockpickingMenu_pLockTarget_S, 0);
    BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::ENTRY_POINT_MOD_LOCKPICKING_SWEET_SPOT, pPlayer_2, &lockInstance, &fperkBonuses);

    fSweetSpotLength = GamePlayFormulas::GetSweetSpotAngle(fSkill, LockpickingMenu_eLockLevel_S, uiPicksBroken, fperkBonuses);
    fPartialPickLength = GamePlayFormulas::GetPartialPickAngle(fSkill, LockpickingMenu_eLockLevel_S);

    float fHalfSweetSpot = fSweetSpotLength * 0.5f;
    float fMinAngle = fHalfSweetSpot - fPickMaxAngle_uValue_str;
    float fMaxAngle = fPickMaxAngle_uValue_str - fHalfSweetSpot;
    fSweetSpotCenter = BSRandom::Float0To1() * (fMaxAngle - fMinAngle) + fMinAngle;

    float fstartingRange = 0.0f;
    BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::ENTRY_POINT_MOD_LOCKPICKING_STARTING_ANGLE, pPlayer_2, &fstartingRange);
    if (fstartingRange > 0.0f) {
        float fUpper = fSweetSpotCenter + fstartingRange;
        if (fMaxAngle >= fUpper) {
            fMaxAngle = fUpper;
        }
        float fLower = fSweetSpotCenter - fstartingRange;
        if (fMinAngle <= fLower) {
            fMinAngle = fLower;
        }
        fPickAngle = BSRandom::Float(fMinAngle, fMaxAngle);
    }

    fPickBreakSecs = GamePlayFormulas::GetPickBreakSeconds(fSkill, LockpickingMenu_eLockLevel_S, 1.0f);

    Scaleform::GFx::Value params[3];
    params[0].SetNumber(fSweetSpotCenter);
    params[1].SetNumber(fSweetSpotLength);
    params[2].SetNumber(fPartialPickLength);
    MenuObj.Invoke("UpdateSweetSpot", 0, params, 3);
}
}   // namespace ns_LockpickingMenu_CreateSweetSpot

// @f4 0x14129e830  game/interface/menus/LockpickingMenu.cpp:637
extern "C" __declspec(dllimport) unsigned __int64 __stdcall GetTickCount64();

namespace Scaleform {
namespace GFx {

// A value exchanged with the Flash movie.
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_UInt = 4,
        VT_Number = 5,
        VT_String = 6,
        VT_DisplayObject = 0x0a,
        VTC_ManagedBit = 0x40,
        VTC_TypeMask = 0x8f
    };

    class ObjectInterface {
    public:
        void ObjectRelease(Value* val, void* pobj);
        bool Invoke(void* pdata, Value* presult, const char* name, const Value* pargs, size_t nargs, bool isdobj);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(double v) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = v; }
    ~Value()
    {
        if (IsManagedValue())
            ReleaseManagedValue();
        Type = VT_Undefined;
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }
    void SetString(const char* pstring)
    {
        if (IsManagedValue())
            ReleaseManagedValue();
        Type = VT_String;
        mValue.pString = pstring;
    }
    void SetUInt(unsigned int v)
    {
        if (IsManagedValue())
            ReleaseManagedValue();
        Type = VT_UInt;
        mValue.UInt = v;
    }
    bool Invoke(const char* pmethodName, Value* presult, const Value* pargs, size_t nargs)
    {
        return pObjectInterface->Invoke(mValue.pData, presult, pmethodName, pargs, nargs, (Type & VTC_TypeMask) == VT_DisplayObject);
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    union {
        double NValue;
        unsigned int UInt;
        const char* pString;
        void* pData;
    } mValue;
    size_t DataAux;
};

} // namespace GFx
} // namespace Scaleform



namespace UIUtils
{
void PlayMenuSound(const char* apSoundName);
}

namespace Rumble
{
void ModifyContinuous(unsigned int auiMotor, float afIntensity);
}

// src: PC_PDB_2019 (IMenu)
class IMenu
{
public:
    virtual ~IMenu();

    uint8_t menuData[0x18];
    Scaleform::GFx::Value menuObj;
};

// src: PC_PDB_2019 (LockpickingMenu)
class LockpickingMenu : public IMenu
{
protected:
    void RotateLock(float afAngleDelta);
    void RotateLockModel(float afAngle);
    void RotateLockpickModel(float afAngle);
    void DamageLockpick();

    char pad040[0x148];
    float fPickAngle;
    float fLockAngle;
    float fLockDamagePickAngle;
    float fPickBreakSecs;
    BSSoundHandle hPickTensionSound;
};

// The tick count when the lock opened; zero while it is still locked.
extern unsigned __int64 uiUnlockDoorDelayTimer;
// The lock angle at which the lock opens.
extern const float fLockMaxAngle_uValue_str;
// The rumble motors.
extern unsigned int LockpickingMenu_uiPickDamageRumbleID_S;
extern unsigned int LockpickingMenu_uiRotateLockRumbleID_S;
// The angles at which the cylinder squeaks, and the rumble while turning.
extern const float real_41f00000;
extern const float real_42700000;
extern const float real_3dcccccd;

// src: PC_PDB_2019 0x14129e830
void LockpickingMenu::RotateLock(float afAngleDelta)
{
    if (!uiUnlockDoorDelayTimer)
    {
        float fOldAngle = fLockAngle;
        fLockAngle = fOldAngle + afAngleDelta;
        if (fLockAngle > fLockDamagePickAngle)
            fLockAngle = fLockDamagePickAngle;
        else if (fLockAngle < 0.0f)
            fLockAngle = 0.0f;

        if (fLockAngle == fLockMaxAngle_uValue_str)
        {
            uiUnlockDoorDelayTimer = GetTickCount64();
            UIUtils::PlayMenuSound("UILockpickingUnlock");
            Rumble::ModifyContinuous(LockpickingMenu_uiPickDamageRumbleID_S, 0.0f);
            Rumble::ModifyContinuous(LockpickingMenu_uiRotateLockRumbleID_S, 0.0f);
        }
        else if (fLockAngle == fLockDamagePickAngle)
        {
            if (fOldAngle != fLockAngle)
                UIUtils::PlayMenuSound("UILockpickingCylinderStop");
            hPickTensionSound.Play();
            DamageLockpick();
        }
        else
        {
            RotateLockModel(fLockAngle);
            RotateLockpickModel(fPickAngle);
        }

        if ((fLockAngle < real_41f00000 && fOldAngle >= real_41f00000) || (fLockAngle > real_41f00000 && fOldAngle <= real_41f00000))
            UIUtils::PlayMenuSound("UILockpickingCylinderSqueakA");
        else if ((fLockAngle < real_42700000 && fOldAngle >= real_42700000) || (fLockAngle > real_42700000 && fOldAngle <= real_42700000))
            UIUtils::PlayMenuSound("UILockpickingCylinderSqueakB");

        if (fLockAngle == 0.0f && fOldAngle > 0.0f)
            Rumble::ModifyContinuous(LockpickingMenu_uiRotateLockRumbleID_S, 0.0f);
        else if (fLockAngle > 0.0f && (fOldAngle == 0.0f || fOldAngle == fLockMaxAngle_uValue_str))
            Rumble::ModifyContinuous(LockpickingMenu_uiRotateLockRumbleID_S, real_3dcccccd);

        Scaleform::GFx::Value param(fLockAngle);
        menuObj.Invoke("UpdateLockAngle", 0, &param, 1);
    }
}
