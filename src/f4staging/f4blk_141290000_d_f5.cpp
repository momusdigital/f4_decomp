// src/f4staging/f4blk_141290000_d_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSoundHandle.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include <intrin.h>

// @f4 0x14129d520
namespace f4m_14129d520 {
// src: PC_PDB_2019 0x14129d520

class Actor;
class ActorValueInfo;
class BSGFxShaderFXTarget;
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

template <class T, class TAllocator = BSTArrayHeapAllocator>
class BSTArray : public TAllocator, public BSTArrayBase {};

struct BSIntrusiveRefCounted {
    unsigned int uiRefCount;
};

template <class T>
struct BSTSingletonImplicit {
    static T& QInstance();
};

class ActorValue : public BSTSingletonImplicit<ActorValue> {
public:
    ActorValueInfo* pABSORB_CHANCE;
    ActorValueInfo* pACTION_POINTS;
    ActorValueInfo* pAGGRESSION;
    ActorValueInfo* pAGILITY;
    ActorValueInfo* pAIM_STABILITY;
    ActorValueInfo* pALCHEMY;
    ActorValueInfo* pANIMATION_MULT;
    ActorValueInfo* pARMOR_PERKS;
    ActorValueInfo* pASSISTANCE;
    ActorValueInfo* pATTACK_DAMAGE_MULT;
    ActorValueInfo* pBLINDNESS;
    ActorValueInfo* pBLOCK;
    ActorValueInfo* pBLOODY_MESS;
    ActorValueInfo* pBOW_SPEED_BONUS;
    ActorValueInfo* pBOW_STAGGER_BONUS;
    ActorValueInfo* pBRAIN_CONDITION;
    ActorValueInfo* pCARRY_WEIGHT;
    ActorValueInfo* pCHARISMA;
    ActorValueInfo* pCOMBAT_HEALTH_REGEN_MULT;
    ActorValueInfo* pCONFIDENCE;
    ActorValueInfo* pCRITICAL_CHANCE;
    ActorValueInfo* pDAMAGE_RESISTANCE;
    ActorValueInfo* pDEAFNESS;
    ActorValueInfo* pENCHANTING;
    ActorValueInfo* pENDURANCE;
    ActorValueInfo* pENDURANCE_CONDITION;
    ActorValueInfo* pEXPERIENCE;
    ActorValueInfo* pHEALTH;
    ActorValueInfo* pHEAL_RATE_MULT;
    ActorValueInfo* pIDLE_CHATTER_TIME_MIN;
    ActorValueInfo* pIDLE_CHATTER_TIME_MAX;
    ActorValueInfo* pIGNORE_CRIPPLED_LIMBS;
    ActorValueInfo* pINTELLIGENCE;
    ActorValueInfo* pINVISIBILITY;
    ActorValueInfo* pKARMA;
    ActorValueInfo* pLEFT_ATTACK_CONDITION;
    ActorValueInfo* pLEFT_ITEM_CHARGE;
    ActorValueInfo* pLEFT_MOBILITY_CONDITION;
    ActorValueInfo* pLEFT_WEAPON_SPEED_MULT;
    ActorValueInfo* pLOCKPICKING;
};

class BSHandleRefObject : public NiRefObject {};

template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent { struct Event; }

class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
};

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    float GetClampedActorValue(const ActorValueInfo& arInfo) const;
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

class Actor : public TESObjectREFR {};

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

class BSInputEventUser {
public:
    virtual ~BSInputEventUser();
    bool InputEventHandlingEnabled;
};

template <class T>
struct BSTAtomicValue {
    T uiValue;
};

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

struct BSReadWriteLock {
    unsigned int uiThreadID;
    unsigned int uiLock;
};

struct HUDModeType {
    BSFixedString Name;
};

template <class T>
struct BSTOptional {
    T Value;
    bool bHasValue;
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

struct NiPoint4 {
    float x;
    float y;
    float z;
    float w;
};

class NiMatrix3 {
public:
    NiPoint4 m_pEntry[3];
};

struct LockModelHandle {
    void* pEntry;
};

extern "C" {
    extern Actor* DAT_145aa4388;
    extern TESObjectREFR* DAT_145adbeb8;
    extern unsigned int DAT_143808720;
    extern float DAT_1438087a8;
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
    float fSkill = DAT_145aa4388->GetClampedActorValue(*BSTSingletonImplicit<ActorValue>::QInstance().pLOCKPICKING);
    float fperkBonuses = 1.0f;
    BGSObjectInstance lockInstance(DAT_145adbeb8, 0);
    BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::ENTRY_POINT_MOD_LOCKPICKING_SWEET_SPOT, DAT_145aa4388, &lockInstance, &fperkBonuses);

    fSweetSpotLength = GamePlayFormulas::GetSweetSpotAngle(fSkill, DAT_143808720, uiPicksBroken, fperkBonuses);
    fPartialPickLength = GamePlayFormulas::GetPartialPickAngle(fSkill, DAT_143808720);

    float fHalfSweetSpot = fSweetSpotLength * 0.5f;
    float fMinAngle = fHalfSweetSpot - DAT_1438087a8;
    float fMaxAngle = DAT_1438087a8 - fHalfSweetSpot;
    fSweetSpotCenter = BSRandom::Float0To1() * (fMaxAngle - fMinAngle) + fMinAngle;

    float fstartingRange = 0.0f;
    BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::ENTRY_POINT_MOD_LOCKPICKING_STARTING_ANGLE, DAT_145aa4388, &fstartingRange);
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

    fPickBreakSecs = GamePlayFormulas::GetPickBreakSeconds(fSkill, DAT_143808720, 1.0f);

    Scaleform::GFx::Value params[3];
    params[0].SetNumber(fSweetSpotCenter);
    params[1].SetNumber(fSweetSpotLength);
    params[2].SetNumber(fPartialPickLength);
    MenuObj.Invoke("UpdateSweetSpot", 0, params, 3);
}
}   // namespace f4m_14129d520
