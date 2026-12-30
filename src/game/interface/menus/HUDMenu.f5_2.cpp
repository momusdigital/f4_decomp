// Functions of game/interface/menus/HUDMenu in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSSpinLock.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <new>
#include <type_traits>
#include <math.h>
#include "NiPointer.h"
#include "types/NiCamera.h"

// @f4 0x14127a3e0  game/interface/menus/HUDMenu.cpp:698
namespace ns_PowerArmorGeometry_UpdatePowerArmorHUD {
// src: PC_PDB_2019 0x14127a3e0

// src: PDB 1.10.155
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

namespace BSStringPool { struct Entry; }
class BSFixedString
{
public:
    BSStringPool::Entry* pData;
    BSFixedString(const char* text);
    ~BSFixedString();
};

class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void slot3();
    virtual void slot4();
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
    virtual void SetAppCulled(bool culled);
};

class ActorValueInfo;
class TESRace;
class TESBoundObject { };
class TESAmmo : public TESBoundObject { };

template <class T> class BSTSingletonImplicit { public: static T& QInstance(); };

class ActorValue
{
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
    ActorValueInfo* pLUCK;
    ActorValueInfo* pMASS;
    ActorValueInfo* pMELEE_DAMAGE;
    ActorValueInfo* pMORALITY;
    ActorValueInfo* pMOVEMENT_NOISE_MULT;
    ActorValueInfo* pNIGHT_EYE_BONUS;
    ActorValueInfo* pPERCEPTION;
    ActorValueInfo* pPERCEPTION_CONDITION;
    ActorValueInfo* pPICKPOCKET;
    ActorValueInfo* pPOISON_RESISTANCE;
    ActorValueInfo* pPOWER_ARMOR_BATTERY;
    ActorValueInfo* pPOWER_ARMOR_HEAD_CONDITION;
    ActorValueInfo* pPOWER_ARMOR_TORSO_CONDITION;
    ActorValueInfo* pPOWER_ARMOR_LEFT_ARM_CONDITION;
    ActorValueInfo* pPOWER_ARMOR_RIGHT_ARM_CONDITION;
    ActorValueInfo* pPOWER_ARMOR_LEFT_LEG_CONDITION;
    ActorValueInfo* pPOWER_ARMOR_RIGHT_LEG_CONDITION;
    ActorValueInfo* pRAD_HEALTH_MAX;
    ActorValueInfo* pRADS;
    ActorValueInfo* pFATIGUE_AP_MAX;
    ActorValueInfo* pFATIGUE;
};

enum ACTOR_VALUE_MODIFIER { AVM_PERMANENT, AVM_TEMPORARY, AVM_DAMAGE };

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& info) const;
    virtual float GetPermanentActorValue(const ActorValueInfo&);
    virtual float GetBaseActorValue(const ActorValueInfo&);
    virtual void SetBaseActorValue(const ActorValueInfo&, float);
    virtual void ModBaseActorValue(const ActorValueInfo&, float);
    virtual void ModActorValue(ACTOR_VALUE_MODIFIER, const ActorValueInfo&, float);
    virtual float GetModifier(ACTOR_VALUE_MODIFIER modifier, const ActorValueInfo& info) const;
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
    virtual bool NotifyAnimationGraphImpl(const BSFixedString& eventName);
    bool NotifyAnimationGraph(const BSFixedString& eventName) { return NotifyAnimationGraphImpl(eventName); }
    bool SetGraphVariable(const BSFixedString& name, float value);
};

class TESForm
{
public:
    virtual ~TESForm();
    const class TESFileArray* SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    unsigned int m_uiRefCount;
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
};

class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
namespace BGSInventoryListEvent { struct Event; }

class TESObjectREFR : public TESForm, public BSHandleRefObject,
    public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>,
    public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder,
    public IKeywordFormBase, public ActorValueOwner
{
public:
    virtual ~TESObjectREFR();
    uint32_t GetInventoryObjectCount(const TESBoundObject* object) const;
};

class Actor : public TESObjectREFR
{
public:
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();
    virtual void slot19();
    virtual void slot20();
    virtual void slot21();
    virtual void slot22();
    virtual void slot23();
    virtual void slot24();
    virtual void slot25();
    virtual void slot26();
    virtual void slot27();
    virtual void slot28();
    virtual void slot29();
    virtual void slot30();
    virtual void slot31();
    virtual void slot32();
    virtual void slot33();
    virtual void slot34();
    virtual void slot35();
    virtual void slot36();
    virtual void slot37();
    virtual void slot38();
    virtual void slot39();
    virtual void slot40();
    virtual void slot41();
    virtual void slot42();
    virtual void slot43();
    virtual void slot44();
    virtual void slot45();
    virtual void slot46();
    virtual void slot47();
    virtual void slot48();
    virtual void slot49();
    virtual void slot50();
    virtual void slot51();
    virtual void slot52();
    virtual void slot53();
    virtual void slot54();
    virtual void slot55();
    virtual void slot56();
    virtual void slot57();
    virtual void slot58();
    virtual void slot59();
    virtual void slot60();
    virtual void slot61();
    virtual void slot62();
    virtual void slot63();
    virtual void slot64();
    virtual void slot65();
    virtual void slot66();
    virtual void slot67();
    virtual void slot68();
    virtual void slot69();
    virtual void slot70();
    virtual void slot71();
    virtual void slot72();
    virtual void slot73();
    virtual void slot74();
    virtual void slot75();
    virtual void slot76();
    virtual void slot77();
    virtual void slot78();
    virtual void slot79();
    virtual void slot80();
    virtual void slot81();
    virtual void slot82();
    virtual void slot83();
    virtual void slot84();
    virtual void slot85();
    virtual void slot86();
    virtual void slot87();
    virtual void slot88();
    virtual void slot89();
    virtual void slot90();
    virtual void slot91();
    virtual void slot92();
    virtual void slot93();
    virtual void slot94();
    virtual void slot95();
    virtual void slot96();
    virtual void slot97();
    virtual void slot98();
    virtual void slot99();
    virtual void slot100();
    virtual void slot101();
    virtual void slot102();
    virtual void slot103();
    virtual void slot104();
    virtual void slot105();
    virtual void slot106();
    virtual void slot107();
    virtual void slot108();
    virtual void slot109();
    virtual void slot110();
    virtual void slot111();
    virtual void slot112();
    virtual void slot113();
    virtual void slot114();
    virtual void slot115();
    virtual void slot116();
    virtual void slot117();
    virtual void slot118();
    virtual void slot119();
    virtual void slot120();
    virtual void slot121();
    virtual void slot122();
    virtual void slot123();
    virtual void slot124();
    virtual void slot125();
    virtual void slot126();
    virtual void slot127();
    virtual void slot128();
    virtual void slot129();
    virtual void slot130();
    virtual void slot131();
    virtual void slot132();
    virtual void slot133();
    virtual void slot134();
    virtual void slot135();
    virtual void slot136();
    virtual void slot137();
    virtual void slot138();
    virtual void slot139();
    virtual void slot140();
    virtual void slot141();
    virtual void slot142();
    virtual void slot143();
    virtual void slot144();
    virtual TESRace* GetRace();
};

class PlayerCharacter : public Actor
{
public:
    bool IsPipboyLightOn() const;
};

class PowerArmorGeometry;
class TESCamera
{
public:
    virtual ~TESCamera();
    float RotationInput[2];
    NiPoint3 TranslationInput;
    float fZoomInput;
    class NiNode* spCameraRoot;
    class TESCameraState* spCurrentState;
    bool bEnabled;
};
class InputEvent;
class BSInputEventReceiver
{
public:
    virtual void PerformInputProcessing(const InputEvent*);
    uint32_t uiCurrInputTimeCount;
};
struct IdleInputEvent;
struct UserEventEnabledEvent;
struct OtherEventEnabledEvent;
template <class T> struct BSTSingletonSDMOpStaticBuffer {};

struct CameraReturnStates
{
    uint32_t capacity;
    union {
        TESCameraState** heap;
        TESCameraState* local[13];
    };
    uint32_t size;
};

class PlayerCamera : public TESCamera, public BSInputEventReceiver, public BSTEventSink<IdleInputEvent>,
    public BSTEventSink<UserEventEnabledEvent>, public BSTEventSink<OtherEventEnabledEvent>
{
private:
    friend class PowerArmorGeometry;
    bool QCameraEquals(uint32_t camera) const;
public:
    BSTSingletonSDMOpStaticBuffer<PlayerCamera> singleton;
    uint32_t hCameraTarget;
    CameraReturnStates TempReturnStatesA;
    TESCameraState* CameraStatesA[13];
    uint32_t CameraBodyId;
    class hknpShape* spCameraShape;
    class hknpBSWorld* spPhysicsWorld;
    uint32_t hSavedCollidedActor;
    uint32_t hCollisionIgnoredReference;
    float fWorldFOV, f1stPersonFOV;
    float fFOVAdjustCurrent, fFOVAdjustTarget, fFOVAdjustPerSec, fFOVAnimatorAdjust;
    float fCollisionDistPercent, fCurPlayerVisible;
    NiPoint3 bufferedCameraPos;
    float fHeading;
};

enum UI_MESSAGE_TYPE { UI_MESSAGE_TYPE_SHOW = 1 };

class PowerArmorGeometry;
class UIMessageQueue
{
public:
    void AddMessage(const BSFixedString& menuName, UI_MESSAGE_TYPE type);
};

namespace PowerArmor
{
    TESRace* GetPowerArmorRace();
    TESAmmo* GetDefaultBatteryObject();
}
namespace HUDMenuUtils
{
    float CalculatePercentRelativeToAdjustedMaximumValue(const ActorValueInfo& info);
}
namespace PowerArmorHUDUtils
{
    void UpdateModStatusIndicator();
}
namespace InterfaceStrings
{
    const BSFixedString& QPowerArmorHUDMenu();
}
namespace UIUtils
{
    void PlayMenuSound(const char* name);
}
namespace Interface3D
{
    class Renderer
    {
    public:
        void Enable(bool enable);
    };
}

struct PowerArmorLightData
{
    bool LightOn;
};

template <class Event>
class BSTEventSource
{
public:
    void Notify(const Event& data);
    BSSpinLock mLock;
    BSTArray<BSTEventSink<Event>*> pSinksA, pPendingRegistersA, pPendingUnregistersA;
    unsigned char cNotifying;
};

class BSTGlobalEvent
{
public:
    virtual ~BSTGlobalEvent();
    BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent> singleton;
    struct KillSDMEvent;
    class KillSDMEventSource : public BSTEventSource<KillSDMEvent> {};
    KillSDMEventSource EventSourceSDMKiller;

    template <class Event>
    class EventSource : public BSTEventSink<KillSDMEvent>
    {
    public:
        explicit EventSource(KillSDMEventSource*);
        BSTSingletonSDMOpStaticBuffer<EventSource> singleton;
        BSTEventSource<Event> source;
    };
};

template <class T>
class BSTOptional
{
public:
    BSTOptional() : hasValue(false) {}
    BSTOptional(const BSTOptional& other) : hasValue(false)
    {
        if (other.hasValue) {
            new (&AlignedBuffer) T(other.QValue());
            hasValue = true;
        }
    }
    ~BSTOptional() { ClearValue(); }
    const T& QValue() const { return *reinterpret_cast<const T*>(&AlignedBuffer); }
    bool QHasValue() const { return hasValue; }
    void ClearValue()
    {
        if (hasValue) {
            reinterpret_cast<T*>(&AlignedBuffer)->~T();
            hasValue = false;
        }
    }

private:
    typename std::aligned_storage<sizeof(T), std::alignment_of<T>::value>::type AlignedBuffer;
    bool hasValue;
};

struct LockGuard
{
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

struct PlayerAmmoCounts { uint32_t ClipAmmo, ReserveAmmo; };
template <class T> class BSTValueEvent { public: typedef T ValueType; };
class PipboyLightEvent : public BSTValueEvent<bool> {};
class PlayerAmmoCountEvent : public BSTValueEvent<PlayerAmmoCounts> {};
class PlayerWeaponReloadEvent : public BSTValueEvent<bool> {};
struct CurrentRadsDisplayMagnitude : BSTValueEvent<float> {};
struct CurrentRadsPercentOfLethal : BSTValueEvent<float> {};
struct CurrentRadiationSourceCount : BSTValueEvent<uint32_t> {};
enum CopyEventDataAction { DO_NOT_CLEAR, CLEAR_EVENT_RECEIVED_FLAG, CLEAR_EVENT_VALUE, CLEAR_FLAG_AND_VALUE };

template <class Event>
class BSTValueEventSink : public BSTEventSink<Event>
{
public:
    struct BSTEventValueData
    {
        BSTOptional<typename Event::ValueType> OptionalValue;
        bool EventReceived;
    };

    BSTEventValueData CopyEventData(CopyEventDataAction action)
    {
        LockGuard guard(&DataLock);
        BSTEventValueData result(EventDataStruct);
        if (action & CLEAR_EVENT_RECEIVED_FLAG)
            EventDataStruct.EventReceived = false;
        if (action & CLEAR_EVENT_VALUE)
            EventDataStruct.OptionalValue.ClearValue();
        return result;
    }

    BSTEventValueData EventDataStruct;
    BSSpinLock DataLock;
};

class SimpleAnimationGraphManagerHolder : public IAnimationGraphManagerHolder
{
    class BSAnimationGraphManager* spAnimationGraphManager;
    class SimpleAnimationGraphManagerLoadingTask* spLoadingTask;
};
namespace PreloadPowerArmor { struct Event; }
namespace ExitPowerArmor { struct Event; }
class HUDModeType;
class HUDModes
{
public:
    BSTArray<HUDModeType> ValidHUDModesA;
    int ePowerArmorHUDVisibilityRule;
    bool bCanBeVisible;
};

class PowerArmorGeometry : public SimpleAnimationGraphManagerHolder, public BSTEventSink<PreloadPowerArmor::Event>,
    public BSTEventSink<ExitPowerArmor::Event>
{
public:
    void UpdatePowerArmorHUD();
    bool GetPowerArmorShouldBeVisible() const;

private:
    void HidePowerArmorGeometry();
    void InitModels();
    void RequestPowerArmorGeometry();
    void UpdateAmmoCount();
    void UpdateRadsMeter();
    void Update(float deltaTime);
    void SetLight(bool on);
    Interface3D::Renderer* GetRenderer(const BSFixedString& name);

    unsigned int uiRefCount;
    BSTSingletonSDMOpStaticBuffer<PowerArmorGeometry> singletonState;
    BSTValueEventSink<PipboyLightEvent> PipboySpotLightEvent;
    BSTValueEventSink<PlayerAmmoCountEvent> NextAmmoCount;
    BSTValueEventSink<PlayerWeaponReloadEvent> PlayerReloaded;
    BSTValueEventSink<CurrentRadsDisplayMagnitude> RadsCount;
    BSTValueEventSink<CurrentRadsPercentOfLethal> RadsPercentOfLethal;
    BSTValueEventSink<CurrentRadiationSourceCount> RadiationSourceCount;
    class TESImageSpaceModifier* pPAPipboyEffect;
    NiAVObject* spPADashDials;
    NiAVObject* spPipboyPAGlass;
    NiAVObject* pPADashLightSpot;
    NiAVObject* pPADashLightScope;
    NiAVObject* pPADashLightAux;
    NiAVObject* pPADash;
    NiAVObject* pPlane;
    NiAVObject* pCompass;
    BSTArray<class QueuedModelHandle> Queued3D;
    HUDModes ValidHUDModes;
    float fRadiationSmoother;
    NiAVObject* spdbHUDRain;
    bool bHudRain;
    bool bPrevShouldBeVisible;
    bool bPowerArmorEmergencyLightOn;
    bool bQueueInit;
    bool bPrevIsFirstPerson;
    bool bAmmoDirty;
    bool bInitialized;
};

extern PlayerCharacter* pPlayer_2;
extern PlayerCamera* BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern UIMessageQueue* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
extern PowerArmorGeometry* BSTSingletonSDMBase_pinstanceS_PowerArmorGeometry;
extern BSTGlobalEvent* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_PowerArmorLightData[];
extern BSTGlobalEvent::EventSource<PowerArmorLightData>* BSTSingletonSDMBase_pinstanceS_PowerArmorLightData;
extern uint64_t appTimer_uiLastTime;
extern uint64_t PowerArmor_EmergencyLightBlinker;
extern float appTimer_fDelta;
extern float RAD_TO_DEG_HUDMenu;
extern float PowerArmor_fNewBatteryCapacity_uValue_str;
extern float fLethalRads_uValue_str;
extern float fLethalFatigue_uValue_str;
extern float fPAEmergencyLightBlinkPercent_uValue_str;
extern uint32_t uPAEmergencyLIghtBlinkTimer_uValue_str;

extern "C" float fmodf(float x, float y);

const BSFixedString& QPowerArmorRenderer();  // QPowerArmorRenderer
const BSFixedString& QfHUD_CompassDial();  // QfHUD_CompassDial
const BSFixedString& QfHUD_HPDial();  // QfHUD_HPDial
const BSFixedString& QfHUD_PowerDial();  // QfHUD_PowerDial
const BSFixedString& QfHUD_MaxPowerDial();  // QfHUD_MaxPowerDial
const BSFixedString& QfHUD_FatigueDial();  // QfHUD_FatigueDial
const BSFixedString& QfHUD_RadioDial();  // QfHUD_RadioDial
const BSFixedString& QfHUD_RadsCounterOnes();  // QfHUD_RadsCounterOnes
const BSFixedString& QfHUD_RadsCounterTens();  // QfHUD_RadsCounterTens

void PowerArmorGeometry::UpdatePowerArmorHUD()
{
    bool visible = pPlayer_2->GetRace() == PowerArmor::GetPowerArmorRace() && ValidHUDModes.bCanBeVisible;
    bool firstPerson = BSTSingletonSDMBase_pinstanceS_PlayerCamera->QCameraEquals(0);
    if (bPrevShouldBeVisible != visible || bPrevIsFirstPerson != firstPerson)
    {
        bPrevShouldBeVisible = visible;
        bPrevIsFirstPerson = firstPerson;
        if (visible)
        {
            bQueueInit = true;
        }
        else
        {
            HidePowerArmorGeometry();
            if (bPowerArmorEmergencyLightOn)
            {
                bPowerArmorEmergencyLightOn = false;
                PowerArmorLightData lightData;
                lightData.LightOn = false;
                if (!BSTSingletonSDMBase_pinstanceS_PowerArmorLightData)
                    BSTSingletonSDMBase_pinstanceS_PowerArmorLightData = new (BSTSingletonSDMOpStaticBuffer_cBuffer_PowerArmorLightData) BSTGlobalEvent::EventSource<PowerArmorLightData>(
                        &BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->EventSourceSDMKiller);
                BSTSingletonSDMBase_pinstanceS_PowerArmorLightData->source.Notify(lightData);
            }
        }
    }

    if (bQueueInit)
    {
        if (spPADashDials && spdbHUDRain && spPipboyPAGlass)
        {
            if (GetPowerArmorShouldBeVisible())
            {
                bool culled = !firstPerson;
                GetRenderer(QPowerArmorRenderer())->Enable(false);
                if (pPADash)
                    pPADash->SetAppCulled(culled);
                if (pPlane)
                    pPlane->SetAppCulled(culled);
                spPADashDials->SetAppCulled(false);
                pPADashLightSpot->SetAppCulled(!pPlayer_2->IsPipboyLightOn());
                UIMessageQueue* queue = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
                queue->AddMessage(InterfaceStrings::QPowerArmorHUDMenu(), UI_MESSAGE_TYPE_SHOW);
                bQueueInit = false;
            }
        }
        else if (!bInitialized)
        {
            RequestPowerArmorGeometry();
        }
        else
        {
            InitModels();
        }
        return;
    }

    PowerArmorGeometry* instance = BSTSingletonSDMBase_pinstanceS_PowerArmorGeometry;
    if (pPlayer_2->GetRace() != PowerArmor::GetPowerArmorRace() || !instance->ValidHUDModes.bCanBeVisible)
        return;

    float heading = RAD_TO_DEG_HUDMenu * BSTSingletonSDMBase_pinstanceS_PlayerCamera->fHeading;
    if (heading > 360.0f)
        heading = fmodf(heading, 360.0f);
    else if (heading < 0.0f)
        heading = fmodf(heading, 360.0f) + 360.0f;
    SetGraphVariable(QfHUD_CompassDial(), 1.0f - heading / 360.0f);

    SetGraphVariable(QfHUD_HPDial(), HUDMenuUtils::CalculatePercentRelativeToAdjustedMaximumValue(*BSTSingletonImplicit<ActorValue>::QInstance().pHEALTH) * 0.01f);
    SetGraphVariable(QfHUD_PowerDial(), HUDMenuUtils::CalculatePercentRelativeToAdjustedMaximumValue(*BSTSingletonImplicit<ActorValue>::QInstance().pACTION_POINTS) * 0.01f);

    PlayerCharacter* radsOwner = pPlayer_2;
    float powerDivisor = fLethalRads_uValue_str;
    const ActorValueInfo& rads = *BSTSingletonImplicit<ActorValue>::QInstance().pRADS;
    float maxPower = radsOwner->GetActorValue(rads) / powerDivisor;
    if (maxPower > 1.0f)
        maxPower = 1.0f;
    else if (maxPower < 0.0f)
        maxPower = 0.0f;
    SetGraphVariable(QfHUD_MaxPowerDial(), 1.0f - maxPower);

    PlayerCharacter* fatigueOwner = pPlayer_2;
    float fatigueDivisor = fLethalFatigue_uValue_str;
    const ActorValueInfo& fatigueInfo = *BSTSingletonImplicit<ActorValue>::QInstance().pFATIGUE;
    float fatigue = fatigueOwner->GetActorValue(fatigueInfo) / fatigueDivisor;
    if (fatigue > 1.0f)
        fatigue = 1.0f;
    else if (fatigue < 0.0f)
        fatigue = 0.0f;
    SetGraphVariable(QfHUD_FatigueDial(), 1.0f - fatigue);

    const ActorValueInfo& battery = *BSTSingletonImplicit<ActorValue>::QInstance().pPOWER_ARMOR_BATTERY;
    float current = pPlayer_2->GetActorValue(battery);
    float available = [](PlayerCharacter* owner, const ActorValueInfo& info) { return owner->GetActorValue(info) - owner->GetModifier(AVM_DAMAGE, info); }(pPlayer_2, battery);
    float capacity = PowerArmor_fNewBatteryCapacity_uValue_str;
    SetGraphVariable(QfHUD_RadioDial(), current / capacity);
    float level = available / capacity;

    if (level < fPAEmergencyLightBlinkPercent_uValue_str && appTimer_uiLastTime - PowerArmor_EmergencyLightBlinker > uPAEmergencyLIghtBlinkTimer_uValue_str)
    {
        SetLight(true);
        PowerArmor_EmergencyLightBlinker = appTimer_uiLastTime;
        PowerArmorGeometry* geometry = BSTSingletonSDMBase_pinstanceS_PowerArmorGeometry;
        geometry->NotifyAnimationGraph(BSFixedString("PADashLightOn"));
        UIUtils::PlayMenuSound("UIPowerArmorBatteryLevelLowLightFlash");
    }
    else if (level >= fPAEmergencyLightBlinkPercent_uValue_str)
    {
        SetLight(false);
    }

    auto pipboyLightEvent = PipboySpotLightEvent.CopyEventData(CLEAR_FLAG_AND_VALUE);
    if (pipboyLightEvent.EventReceived)
    {
        bool on = pipboyLightEvent.OptionalValue.QHasValue() && pipboyLightEvent.OptionalValue.QValue();
        NiAVObject* spot = BSTSingletonSDMBase_pinstanceS_PowerArmorGeometry->pPADashLightSpot;
        if (spot)
            spot->SetAppCulled(!on);
    }

    PlayerCharacter* inventoryOwner = pPlayer_2;
    uint32_t count = inventoryOwner->GetInventoryObjectCount(PowerArmor::GetDefaultBatteryObject());
    if (count == 0)
    {
        SetGraphVariable(QfHUD_RadsCounterOnes(), 0.0f);
        SetGraphVariable(QfHUD_RadsCounterTens(), 0.0f);
    }
    else if (count > 99)
    {
        SetGraphVariable(QfHUD_RadsCounterOnes(), 0.9f);
        SetGraphVariable(QfHUD_RadsCounterTens(), 0.9f);
    }
    else
    {
        SetGraphVariable(QfHUD_RadsCounterOnes(), (float)(count % 10) * 0.1f);
        SetGraphVariable(QfHUD_RadsCounterTens(), (float)((count / 10 * 10) % 100) * 0.01f);
    }

    UpdateAmmoCount();
    PowerArmorHUDUtils::UpdateModStatusIndicator();
    UpdateRadsMeter();
    Update(appTimer_fDelta);
}
}   // namespace ns_PowerArmorGeometry_UpdatePowerArmorHUD

// @f4 0x14127b640  game/interface/menus/HUDMenu.cpp:1298
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_PowerArmorGeometry_InitializePAHUDGeom {
// HUDMenu.cpp: setup of the power armor HUD renderer (Interface3D offscreen
// renderer, dash dial attachment, dash lights and HUD marker objects).

#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

// ---------------------------------------------------------------------------
// Engine types this unit's own headers provide.
// ---------------------------------------------------------------------------

// Interned string handle. The shared header does not declare its members yet.
class BSFixedString
{
public:
    BSFixedString(const char* a_string);
    ~BSFixedString();

    const void* pData;
};

class NiColor
{
public:
    NiColor(float a_red, float a_green, float a_blue)
        : red(a_red), green(a_green), blue(a_blue) {}

    float red;
    float green;
    float blue;
};


// Per-frame update request block passed to the 3D processing helper.
class NiUpdateData
{
public:
    NiUpdateData() : fTime(0.0f), pCamera(nullptr), uiFlags(0), uiRenderObjects(0), uiFadeNodeDepth(0) {}

    float fTime;                // 00
    NiCamera* pCamera;          // 08
    uint32_t uiFlags;           // 10
    uint32_t uiRenderObjects;   // 14
    uint32_t uiFadeNodeDepth;   // 18
};

class NiAVObject
{
public:
    // Virtual table slots above the two this code uses.
    virtual void vf000(); virtual void DeleteThis(); virtual void GetRTTI(); virtual void vf018();
    virtual void vf020(); virtual void IsSwitchNode(); virtual void IsFadeNode(); virtual void IsMultiBoundNode();
    virtual void IsGeometry(); virtual void IsTriStrips(); virtual void IsTriShape(); virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape(); virtual void IsSubIndexTriShape(); virtual void IsNiGeometry(); virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape(); virtual void IsParticlesGeom(); virtual void IsParticleSystem(); virtual void IsLinesGeom();
    virtual void IsLight(); virtual void IsBhkNiCollisionObject(); virtual void IsBhkBlendCollisionObject(); virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint(); virtual void IsbhkNPCollisionObject(); virtual void CreateClone(); virtual void LoadBinary();
    virtual void LinkObject(); virtual void RegisterStreamables(); virtual void SaveBinary(); virtual void IsEqual();
    virtual void ProcessClone(); virtual void PostLinkObject(); virtual void StreamCanSkip(); virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize(); virtual void GetGroup(); virtual void SetGroup(); virtual void IsNiControllerManager();
    virtual void UpdateControllers(); virtual void PerformOp(); virtual void AttachProperty(); virtual void SetMaterialNeedsUpdate();
    virtual void SetDefaultMaterialNeedsUpdateFlag();

    virtual void SetDisable(bool a_disable);                             // 0x168
    virtual NiAVObject* GetObjectByName(const BSFixedString& a_name);    // 0x170

    void* unk08_; void* unk10_; void* unk18_; void* unk20_; void* unk28_;
    void* unk30_; void* unk38_; void* unk40_; void* unk48_; void* unk50_;
    void* unk58_;

    float m_kLocal_m_Translate_x;
    float m_kLocal_m_Translate_y;
    float m_kLocal_m_Translate_z;
};

class NiNode : public NiAVObject {};


class PlayerCharacter
{
public:
    bool IsPipboyLightOn() const;
};

// Depth priority for Interface3D renderers; the value this menu uses is 6
// (enumerator names reasoned from use).
enum UI_DEPTH_PRIORITY
{
    kUIDepthDefault = 0,
    kUIDepthPowerArmorHUD = 6
};

namespace Interface3D
{
    // Screen, post-effect, background and menu-size selections of the renderers.
    enum ScreenMode
    {
        kScreenModeDefault = 0,
        kScreenModePowerArmor = 2
    };
    enum PostEffect
    {
        kPostEffectDefault = 0,
        kPostEffectPowerArmor = 2
    };
    enum BackgroundMode
    {
        kBackgroundModeSolid = 0
    };
    enum OffscreenMenuSize
    {
        kOffscreenMenuSizeDefault = 0,
        kOffscreenMenuSizePowerArmor = 1
    };

    class Renderer
    {
    public:
        static Renderer* GetByName(const BSFixedString& a_name);
        static Renderer* Create(const BSFixedString& a_name, UI_DEPTH_PRIORITY a_priority,
                                float a_depth, bool a_visible);
        void MainScreen_SetBackgroundMode(BackgroundMode a_mode);
        void MainScreen_SetScreenAttached3D(NiAVObject* a_object);
        void MainScreen_EnableScreenAttached3DMasking(const char* a_left, const char* a_right);
        void Offscreen_SetRenderTargetSize(OffscreenMenuSize a_size);
        void Offscreen_SetDisplayMode(ScreenMode a_mode, const char* a_left, const char* a_right);
        void Offscreen_SetPostEffect(PostEffect a_effect);
        void Offscreen_AddLight(NiPoint3 a_position, NiColor a_colorFrom, NiColor a_colorTo,
                                float a_duration);

        void* unk00; void* unk08; void* unk10; void* unk18; void* unk20;
        void* unk28; void* unk30; void* unk38; void* unk40;

        float unk48;
        uint32_t unk4C;
        uint8_t NextAmmoCount_EventDataStruct_OptionalValue_AlignedBuffer;
        uint8_t unk51;
        uint8_t unk52;
        uint8_t unk53;
    };
}

// ---------------------------------------------------------------------------
// The menu object (layout from the class record; only the dash members are
// touched here).
// ---------------------------------------------------------------------------

class TESImageSpaceModifier;
class PowerArmorGeometry
{
    void InitializePAHUDGeom();

    // Base objects, value event sinks and pipboy effect pointer.
    void* unk00; void* unk08; void* unk10; void* unk18; void* unk20;
    void* unk28; void* unk30; void* unk38; void* unk40; void* unk48;
    void* NextAmmoCount_EventDataStruct_OptionalValue_AlignedBuffer; void* unk58; void* m_kLocal_m_Translate_x; void* m_kLocal_m_Translate_z; void* unk70;
    void* unk78; void* unk80; void* unk88; void* unk90; void* unk98;
    void* unkA0; void* unkA8; void* unkB0; void* unkB8; void* unkC0;
    void* unkC8; void* unkD0; void* unkD8;

    TESImageSpaceModifier* pPAPipboyEffect;             // 0xE0
    NiPointer<NiNode> spPADashDials;   // 0xE8
    NiNode* spPipboyPAGlass_m_pObject;                       // 0xF0 (spPipboyPAGlass)
    NiAVObject* pPADashLightSpot;      // 0xF8
    NiAVObject* pPADashLightScope;     // 0x100
    NiAVObject* pPADashLightAux;       // 0x108

    // Queued 3D queue, HUD mode set, radiation smoother, rain pointers, flags.
    NiAVObject* pPADash; void* unk118; void* unk120; void* unk128; void* unk130;
    void* unk138; void* unk140; void* unk148; void* unk150; void* unk158;
    void* unk160; void* unk168; void* unk170;
};

// ---------------------------------------------------------------------------
// Image state.
// ---------------------------------------------------------------------------

// Function-local static renderer name and its init guard.
extern BSFixedString PowerArmorRendererStr;    // PowerArmorRendererStr
extern unsigned int S47_HUDMenu;     // $S47 guard
extern unsigned char atexit_anonymous_namespace_QPowerArmorRenderer_PowerArmorRendererStr;    // unnamed static destructor

extern unsigned int BSGraphics_gState_uiBackBufferWidth;     // screen width
extern unsigned int BSGraphics_gState_uiBackBufferHeight;     // screen height
extern float real_3fcccccd;            // reference aspect ratio
extern float real_38d1b717;            // aspect tolerance
extern PlayerCharacter* pPlayer_2; // the player

extern float fUIPowerArmorGeometry_TranslateX_uValue_str;            // wide dash dial offset
extern float fUIPowerArmorGeometry_TranslateY_uValue_str;
extern float fUIPowerArmorGeometry_TranslateZ_uValue_str;
extern float fUIPowerArmorGeometry_TranslateX16x10_uValue_str;            // narrow dash dial offset
extern float fUIPowerArmorGeometry_TranslateY16x10_uValue_str;
extern float fUIPowerArmorGeometry_TranslateZ16x10_uValue_str;

extern float fInventoryLightDiffuseColorR_uValue_str;            // spot light color, duration
extern float fInventoryLightDiffuseColorG_uValue_str;
extern float fInventoryLightDiffuseColorB_uValue_str;
extern float fInventoryLightRadius_uValue_str;
extern float fInventoryLightDimmerValue_uValue_str;
extern float fInventoryLight2DiffuseColorR_uValue_str;            // scope light color, duration
extern float fInventoryLight2DiffuseColorG_uValue_str;
extern float fInventoryLight2DiffuseColorB_uValue_str;
extern float fInventoryLight2Radius_uValue_str;
extern float fInventoryLight2DimmerValue_uValue_str;
extern float fInventoryLight3DiffuseColorR_uValue_str;            // aux light color, duration
extern float fInventoryLight3DiffuseColorG_uValue_str;
extern float fInventoryLight3DiffuseColorB_uValue_str;
extern float fInventoryLight3Radius_uValue_str;
extern float fInventoryLight3DimmerValue_uValue_str;
extern float real_43960000;            // aux light height
extern float fHUDOpacity_uValue_str;            // offscreen render size factor

extern const char* sFlatModelMaterial_uValue_str;      // offscreen display mode string
extern const char* sFlatModelMesh_Shadow_uValue_str;      // screen attached 3D masking strings
extern const char* sFlatModelMaterial_Shadow_uValue_str;

extern "C" int atexit(void (*a_func)(void));
void ProcessForwardableRequest(void* a_object, void* a_update);

// ---------------------------------------------------------------------------
// PowerArmorGeometry::InitializePAHUDGeom
// ---------------------------------------------------------------------------

// src: PC_PDB_2019 0x14127b640
void PowerArmorGeometry::InitializePAHUDGeom()
{
    // Q14: guard, construction and destructor registration of the function-local
    // static PowerArmorRendererStr, written at its addresses.
    unsigned int initFlags = S47_HUDMenu;
    if ((initFlags & 1) == 0) {
        initFlags |= 1;
        S47_HUDMenu = initFlags;
        ::new (&PowerArmorRendererStr) BSFixedString("PowerArmorRenderer");
        atexit(reinterpret_cast<void (*)(void)>(&atexit_anonymous_namespace_QPowerArmorRenderer_PowerArmorRendererStr));
    }

    Interface3D::Renderer* renderer = Interface3D::Renderer::GetByName(PowerArmorRendererStr);
    if (!renderer)
        renderer = Interface3D::Renderer::Create(PowerArmorRendererStr, kUIDepthPowerArmorHUD, 0.0f, false);

    renderer->MainScreen_SetScreenAttached3D(spPADashDials);

    float aspectDiff = fabsf(real_3fcccccd - static_cast<float>(BSGraphics_gState_uiBackBufferWidth) / static_cast<float>(BSGraphics_gState_uiBackBufferHeight));
    float translateX;
    float translateY;
    float translateZ;
    if (aspectDiff <= real_38d1b717) {
        translateX = fUIPowerArmorGeometry_TranslateX16x10_uValue_str;
        translateY = fUIPowerArmorGeometry_TranslateY16x10_uValue_str;
        translateZ = fUIPowerArmorGeometry_TranslateZ16x10_uValue_str;
    } else {
        translateX = fUIPowerArmorGeometry_TranslateX_uValue_str;
        translateY = fUIPowerArmorGeometry_TranslateY_uValue_str;
        translateZ = fUIPowerArmorGeometry_TranslateZ_uValue_str;
    }
    NiAVObject* pDashDials = spPADashDials;
    pDashDials->m_kLocal_m_Translate_x = translateX;
    pDashDials->m_kLocal_m_Translate_y = translateY;
    pDashDials->m_kLocal_m_Translate_z = translateZ;

    NiUpdateData data;
    ProcessForwardableRequest(pDashDials, &data);

    pPADashLightSpot->SetDisable(pPlayer_2->IsPipboyLightOn());
    pPADashLightScope->SetDisable(true);
    pPADashLightAux->SetDisable(true);

    renderer->Offscreen_AddLight(NiPoint3(0, 0, 0),
                                 NiColor(fInventoryLightDiffuseColorR_uValue_str, fInventoryLightDiffuseColorG_uValue_str, fInventoryLightDiffuseColorB_uValue_str),
                                 NiColor(fInventoryLightRadius_uValue_str, 0.0f, 0.0f),
                                 fInventoryLightDimmerValue_uValue_str);
    renderer->Offscreen_AddLight(NiPoint3(0, 0, 0),
                                 NiColor(fInventoryLight2DiffuseColorR_uValue_str, fInventoryLight2DiffuseColorG_uValue_str, fInventoryLight2DiffuseColorB_uValue_str),
                                 NiColor(fInventoryLight2Radius_uValue_str, 0.0f, 0.0f),
                                 fInventoryLight2DimmerValue_uValue_str);
    renderer->Offscreen_AddLight(NiPoint3(0, real_43960000, 0),
                                 NiColor(fInventoryLight3DiffuseColorR_uValue_str, fInventoryLight3DiffuseColorG_uValue_str, fInventoryLight3DiffuseColorB_uValue_str),
                                 NiColor(fInventoryLight3Radius_uValue_str, 0.0f, 0.0f),
                                 fInventoryLight3DimmerValue_uValue_str);

    renderer->Offscreen_SetDisplayMode(Interface3D::kScreenModePowerArmor, nullptr, sFlatModelMaterial_uValue_str);
    renderer->MainScreen_EnableScreenAttached3DMasking(sFlatModelMesh_Shadow_uValue_str, sFlatModelMaterial_Shadow_uValue_str);
    renderer->Offscreen_SetPostEffect(Interface3D::kPostEffectPowerArmor);
    renderer->unk53 = true;
    renderer->MainScreen_SetBackgroundMode(Interface3D::kBackgroundModeSolid);
    renderer->unk48 = fHUDOpacity_uValue_str;
    renderer->Offscreen_SetRenderTargetSize(Interface3D::kOffscreenMenuSizePowerArmor);

    NiAVObject* marker = spPADashDials->GetObjectByName(BSFixedString("LocMarker"));
    if (marker)
        marker->SetDisable(true);
    marker = spPADashDials->GetObjectByName(BSFixedString("LocMarkerDiscovered"));
    if (marker)
        marker->SetDisable(true);
    marker = spPADashDials->GetObjectByName(BSFixedString("QuestMarker"));
    if (marker)
        marker->SetDisable(true);
    marker = spPADashDials->GetObjectByName(BSFixedString("EnemyMarker"));
    if (marker)
        marker->SetDisable(true);
}
}   // namespace ns_PowerArmorGeometry_InitializePAHUDGeom
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
