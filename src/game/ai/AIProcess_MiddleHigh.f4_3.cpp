// Functions of game/ai/AIProcess_MiddleHigh in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "AITimeStamp.h"
#include "BSFaceGenAnimationData.h"
#include <intrin.h>
#include "SEX.h"
#include "BSHandleRefObject.h"
#include "shared/HandleManager.h"
#include "BSTSingletonImplicit.h"
#include "types/TESRace.h"
#include "types/BGSAction.h"
#include "types/BSFurnitureMarker.h"
#include "types/MiddleLowProcessData.h"

// @f4 0x140e73480  game/ai/AIProcess_MiddleHigh.cpp:3121
#pragma push_macro("DUMMY_VFUNC")
namespace ns_AIProcess_ProcessGetUp {
// src: PC_PDB_2019 0x140e73480

#define DUMMY_VFUNC(n) virtual void Unk_##n();

class TESObjectREFR;
class TESIdleForm;
class Actor;


enum SIT_SLEEP_STATE
{
    SIT_SLEEP_STATE_NORMAL = 0,
    SIT_SLEEP_STATE_WANT_TO_SIT = 1,
    SIT_SLEEP_STATE_WAITING_FOR_SIT_ANIM = 2,
    SIT_SLEEP_STATE_IS_SITTING = 3,
    SIT_SLEEP_STATE_WANT_TO_STAND = 4,
    SIT_SLEEP_STATE_WANT_TO_SLEEP = 5,
    SIT_SLEEP_STATE_WAITING_FOR_SLEEP_ANIM = 6,
    SIT_SLEEP_STATE_IS_SLEEPING = 7,
    SIT_SLEEP_STATE_WANT_TO_WAKE = 8
};

template <unsigned int INDEX_BITS, unsigned int AGE_SHIFT>
class BSUntypedPointerHandle
{
public:
    unsigned int iHandle;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    H handle;
};


template <class T>
class NiPointer
{
public:
    NiPointer() : pObject(0) {}
    template <class H>
    explicit NiPointer(const H& ahHandle);
    NiPointer(const NiPointer& rhs) : pObject(rhs.pObject)
    {
        if (pObject)
            pObject->IncRef();
    }
    ~NiPointer()
    {
        if (pObject)
            pObject->DecRef();
    }
    NiPointer& operator=(const NiPointer& rhs)
    {
        if (pObject != rhs.pObject)
        {
            if (rhs.pObject)
                rhs.pObject->IncRef();
            T* pOld = pObject;
            pObject = rhs.pObject;
            if (pOld)
                pOld->DecRef();
        }
        return *this;
    }
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }

    T* pObject;
};


template <class T, class M>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspSmartPointerOut);
    __declspec(noalias) static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& aspSmartPointerOut);
};

typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> RefHandleManager;

template <>
template <>
__forceinline NiPointer<TESObjectREFR>::NiPointer(const BSPointerHandle<TESObjectREFR>& ahHandle) : pObject(0)
{
    RefHandleManager::GetSmartPointer(ahHandle, *this);
}

class TESFurniture
{
public:
    const BSFurnitureMarker* GetMarker(unsigned int auiIndex);
    bool IsSpecial();
};

class TESBoundObject;
class TESObjectREFR
{
public:
    char pad0[0x20];
    BSHandleRefObject handleRefObject;  // 20
    char pad30[0xE0 - 0x30];
    TESBoundObject* pObjectReference;  // E0

    void IncRef() { handleRefObject.IncRefCount(); }
    void DecRef() { handleRefObject.DecRefCount(); }

    bool IsFurniture() const;
    bool IsPerch() const;
    TESFurniture* GetObjectReference() const { return (TESFurniture*)pObjectReference; }
    __forceinline TESFurniture* GetFurniture() const
    {
        return IsFurniture() ? GetObjectReference() : 0;
    }
};

class PackageTarget
{
    friend class AIProcess;
    BSPointerHandle<TESObjectREFR> GetTargReference() const;

public:
    NiPointer<TESObjectREFR> GetTargRefSmartPointer() const
    {
        NiPointer<TESObjectREFR> spRef;
        RefHandleManager::GetSmartPointer(GetTargReference(), spRef);
        return spRef;
    }
};

class TESPackage
{
public:
    char pad0[0x40];
    PackageTarget* pTarget;  // 40
};

class ActorState
{
public:
    DUMMY_VFUNC(00) DUMMY_VFUNC(01) DUMMY_VFUNC(02) DUMMY_VFUNC(03) DUMMY_VFUNC(04)
    DUMMY_VFUNC(05) DUMMY_VFUNC(06) DUMMY_VFUNC(07) DUMMY_VFUNC(08) DUMMY_VFUNC(09)
    DUMMY_VFUNC(10) DUMMY_VFUNC(11) DUMMY_VFUNC(12) DUMMY_VFUNC(13) DUMMY_VFUNC(14)
    DUMMY_VFUNC(15) DUMMY_VFUNC(16) DUMMY_VFUNC(17) DUMMY_VFUNC(18) DUMMY_VFUNC(19)
    DUMMY_VFUNC(20) DUMMY_VFUNC(21) DUMMY_VFUNC(22) DUMMY_VFUNC(23) DUMMY_VFUNC(24)
    DUMMY_VFUNC(25) DUMMY_VFUNC(26) DUMMY_VFUNC(27) DUMMY_VFUNC(28) DUMMY_VFUNC(29)
    DUMMY_VFUNC(30) DUMMY_VFUNC(31) DUMMY_VFUNC(32) DUMMY_VFUNC(33) DUMMY_VFUNC(34)
    virtual bool SetSitSleepState(SIT_SLEEP_STATE aeState);  // 118
    virtual SIT_SLEEP_STATE GetSitSleepState() const;          // 120

    unsigned int uiFlags1;  // 08
    unsigned int uiFlags2;  // 0C
};

class Actor
{
public:
    DUMMY_VFUNC(000) DUMMY_VFUNC(001) DUMMY_VFUNC(002) DUMMY_VFUNC(003) DUMMY_VFUNC(004)
    DUMMY_VFUNC(005) DUMMY_VFUNC(006) DUMMY_VFUNC(007) DUMMY_VFUNC(008) DUMMY_VFUNC(009)
    DUMMY_VFUNC(010) DUMMY_VFUNC(011) DUMMY_VFUNC(012) DUMMY_VFUNC(013) DUMMY_VFUNC(014)
    DUMMY_VFUNC(015) DUMMY_VFUNC(016) DUMMY_VFUNC(017) DUMMY_VFUNC(018) DUMMY_VFUNC(019)
    DUMMY_VFUNC(020) DUMMY_VFUNC(021) DUMMY_VFUNC(022) DUMMY_VFUNC(023) DUMMY_VFUNC(024)
    DUMMY_VFUNC(025) DUMMY_VFUNC(026) DUMMY_VFUNC(027) DUMMY_VFUNC(028) DUMMY_VFUNC(029)
    DUMMY_VFUNC(030) DUMMY_VFUNC(031) DUMMY_VFUNC(032) DUMMY_VFUNC(033) DUMMY_VFUNC(034)
    DUMMY_VFUNC(035) DUMMY_VFUNC(036) DUMMY_VFUNC(037) DUMMY_VFUNC(038) DUMMY_VFUNC(039)
    DUMMY_VFUNC(040) DUMMY_VFUNC(041) DUMMY_VFUNC(042) DUMMY_VFUNC(043) DUMMY_VFUNC(044)
    DUMMY_VFUNC(045) DUMMY_VFUNC(046) DUMMY_VFUNC(047) DUMMY_VFUNC(048) DUMMY_VFUNC(049)
    DUMMY_VFUNC(050) DUMMY_VFUNC(051) DUMMY_VFUNC(052) DUMMY_VFUNC(053) DUMMY_VFUNC(054)
    DUMMY_VFUNC(055) DUMMY_VFUNC(056) DUMMY_VFUNC(057) DUMMY_VFUNC(058) DUMMY_VFUNC(059)
    DUMMY_VFUNC(060) DUMMY_VFUNC(061) DUMMY_VFUNC(062) DUMMY_VFUNC(063) DUMMY_VFUNC(064)
    DUMMY_VFUNC(065) DUMMY_VFUNC(066) DUMMY_VFUNC(067) DUMMY_VFUNC(068) DUMMY_VFUNC(069)
    DUMMY_VFUNC(070) DUMMY_VFUNC(071) DUMMY_VFUNC(072) DUMMY_VFUNC(073) DUMMY_VFUNC(074)
    DUMMY_VFUNC(075) DUMMY_VFUNC(076) DUMMY_VFUNC(077) DUMMY_VFUNC(078) DUMMY_VFUNC(079)
    DUMMY_VFUNC(080) DUMMY_VFUNC(081) DUMMY_VFUNC(082) DUMMY_VFUNC(083) DUMMY_VFUNC(084)
    DUMMY_VFUNC(085) DUMMY_VFUNC(086) DUMMY_VFUNC(087) DUMMY_VFUNC(088) DUMMY_VFUNC(089)
    DUMMY_VFUNC(090) DUMMY_VFUNC(091) DUMMY_VFUNC(092) DUMMY_VFUNC(093) DUMMY_VFUNC(094)
    DUMMY_VFUNC(095) DUMMY_VFUNC(096) DUMMY_VFUNC(097) DUMMY_VFUNC(098) DUMMY_VFUNC(099)
    DUMMY_VFUNC(100) DUMMY_VFUNC(101) DUMMY_VFUNC(102) DUMMY_VFUNC(103) DUMMY_VFUNC(104)
    DUMMY_VFUNC(105) DUMMY_VFUNC(106) DUMMY_VFUNC(107) DUMMY_VFUNC(108) DUMMY_VFUNC(109)
    DUMMY_VFUNC(110) DUMMY_VFUNC(111) DUMMY_VFUNC(112) DUMMY_VFUNC(113) DUMMY_VFUNC(114)
    DUMMY_VFUNC(115) DUMMY_VFUNC(116) DUMMY_VFUNC(117) DUMMY_VFUNC(118) DUMMY_VFUNC(119)
    DUMMY_VFUNC(120) DUMMY_VFUNC(121) DUMMY_VFUNC(122) DUMMY_VFUNC(123) DUMMY_VFUNC(124)
    DUMMY_VFUNC(125) DUMMY_VFUNC(126) DUMMY_VFUNC(127) DUMMY_VFUNC(128) DUMMY_VFUNC(129)
    DUMMY_VFUNC(130) DUMMY_VFUNC(131) DUMMY_VFUNC(132) DUMMY_VFUNC(133) DUMMY_VFUNC(134)
    DUMMY_VFUNC(135) DUMMY_VFUNC(136) DUMMY_VFUNC(137) DUMMY_VFUNC(138) DUMMY_VFUNC(139)
    DUMMY_VFUNC(140) DUMMY_VFUNC(141) DUMMY_VFUNC(142) DUMMY_VFUNC(143) DUMMY_VFUNC(144)
    virtual TESRace* GetVisualsRace() const;  // 488

    char pad8[0x128 - 0x8];
    ActorState actorState;  // 128

    bool CanFly() const;
    SEX GetSex() const;
    void RequestFlight();

    void StopInteractingQuick(bool abUnk1, bool abUnk2, bool abUnk3);

    unsigned int GetFlyState() const { return (actorState.uiFlags1 >> 14) & 7; }
    TESObjectREFR& AsReference() { return *(TESObjectREFR*)this; }
};


class MiddleHighProcessData
{
public:
    char pad0[0x3A4];
    AITimeStamp kGetUpTimeStamp;                        // 3A4
    BSPointerHandle<TESObjectREFR> hCurrentFurniture;  // 3A8
    char pad3AC[0x47C - 0x3AC];
    unsigned int uiCurrentFurnitureMarkerID;  // 47C
};

class BGSDefaultObjectManager
{
public:
    char pad0[0x478];
    BGSAction* pActionGetUp;  // 478
};


class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& arString);

    const char* pData;
};

class ActionInput
{
public:
    enum ACTIONPRIORITY { PRIORITY_0, PRIORITY_1, PRIORITY_2 };
    struct Data
    {
        Data(float f = 0.0f)
        {
            float* pf[1] = { &f };
            unsigned int* pu = (unsigned int*)pf[0];
            uiValue = *pu;
        }
        unsigned int uiValue;
    };

    virtual ~ActionInput();

protected:
    ActionInput(ACTIONPRIORITY aePriority, TESObjectREFR* apSource, BGSAction* apAction,
                TESObjectREFR* apTarget, Data akData);

    char pad8[0x28 - 0x8];
};

class ActionOutput
{
public:
    ActionOutput() : uiFlags(0), pAnimEventParams(0), pIdle(0), uiResult(0) {}
    ~ActionOutput() {}

    BSFixedString strAnimEvent;        // 28
    BSFixedString strTargetAnimEvent;  // 30
    unsigned int uiFlags;              // 38
    TESIdleForm* pAnimEventParams;            // 40
    const TESIdleForm* pIdle;          // 48
    unsigned int uiResult;             // 50
};

class BGSActionData : public ActionInput, public ActionOutput
{
public:
    BGSActionData(ACTIONPRIORITY aePriority, TESObjectREFR* apSource, BGSAction* apAction,
                  TESObjectREFR* apTarget, Data akData)
        : ActionInput(aePriority, apSource, apAction, apTarget, akData), uiExtra(0)
    {
    }
    virtual ~BGSActionData() {}

    unsigned int uiExtra;  // 58
};

class TESActionData : public BGSActionData
{
public:
    TESActionData(ACTIONPRIORITY aePriority, TESObjectREFR* apSource, BGSAction* apAction,
                  TESObjectREFR* apTarget, Data akData = Data(0.0f))
        : BGSActionData(aePriority, apSource, apAction, apTarget, akData)
    {
    }

    virtual bool DoIt();
};

class TESIdleForm
{
public:
    char pad0[0x50];
    BSFixedString strAnimEvent;  // 50
};

namespace InteractionUtils
{
const TESIdleForm* SelectGetUpIdle(TESObjectREFR& arActor, const TESRace& arRace, SEX aeSex, bool abIsPlayer,
                                   TESObjectREFR& arFurniture, const BSFurnitureMarker& arMarker);
}

extern Actor* TESObjectREFR_pPlayerRefr;
extern AITimeStamp BSUntypedPointerHandle_21_5_hNull;

TESPackage* AIProcess_GetPackageThatIsRunning_2(AIProcess*);
void Actor_RequestStopHover(Actor*);

class AIProcess
{
public:
    MiddleLowProcessData* pMiddleLow;                    // 00
    MiddleHighProcessData* pMiddleHigh;  // 08


    void AddToProcedureIndexRunning(Actor* apActor, int aiIndex);
    BSFaceGenAnimationData* GetFaceAnimationData(Actor& arActor);
    void SetSitSleepState(Actor* apActor, SIT_SLEEP_STATE aeState);

    bool ProcessGetUp(Actor* apActor);
};


bool AIProcess::ProcessGetUp(Actor* apActor)
{
    bool bContinue = true;
    if (pMiddleHigh)
    {
    if (apActor->CanFly())
    {
        NiPointer<TESObjectREFR> spTarget;
        TESPackage* pPackage = AIProcess_GetPackageThatIsRunning_2(this);
        if (pPackage && pPackage->pTarget)
            spTarget = NiPointer<TESObjectREFR>(pPackage->pTarget->GetTargReference());

        if (!spTarget || spTarget->IsPerch())
        {
            switch (apActor->GetFlyState())
            {
            case 0:
            case 5:
                apActor->RequestFlight();
                break;
            case 3:
                Actor_RequestStopHover(apActor);
                break;
            }
            if ((apActor->actorState.uiFlags1 & 0x1C000) == 0x8000)
                AddToProcedureIndexRunning(apActor, 1);
            bContinue = false;
        }
    }

    if (bContinue)
    {
        NiPointer<TESObjectREFR> spcurrentFurniture;
        RefHandleManager::GetSmartPointer(pMiddleHigh->hCurrentFurniture, spcurrentFurniture);
        if (spcurrentFurniture)
        {
        SIT_SLEEP_STATE eState = apActor->actorState.GetSitSleepState();
        bool bSleeping = (eState == SIT_SLEEP_STATE_IS_SLEEPING);
        switch (eState)
        {
        case SIT_SLEEP_STATE_NORMAL:
            pMiddleHigh->kGetUpTimeStamp = BSUntypedPointerHandle_21_5_hNull;
            AddToProcedureIndexRunning(apActor, 1);
            bContinue = false;
            break;

        case SIT_SLEEP_STATE_IS_SITTING:
        case SIT_SLEEP_STATE_IS_SLEEPING:
        {
            BGSDefaultObjectManager& kDOM = BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance();
            TESActionData actionData(ActionInput::PRIORITY_2, &apActor->AsReference(),
                                     kDOM.pActionGetUp, spcurrentFurniture, ActionInput::Data(0.0f));

            TESFurniture* pFurniture = spcurrentFurniture->GetFurniture();
            if (pFurniture)
            {
                const BSFurnitureMarker* pMarker = pFurniture->GetMarker(pMiddleHigh->uiCurrentFurnitureMarkerID);
                if (apActor->GetVisualsRace() && pMarker)
                {
                    const TESIdleForm* pIdle = InteractionUtils::SelectGetUpIdle(
                        apActor->AsReference(), *apActor->GetVisualsRace(), apActor->GetSex(),
                        apActor == TESObjectREFR_pPlayerRefr, *spcurrentFurniture, *pMarker);
                    if (pIdle)
                    {
                        actionData.strAnimEvent = pIdle->strAnimEvent;
                        actionData.pIdle = pIdle;
                    }
                }
            }

            if (bSleeping)
            {
                BSFaceGenAnimationData* pFaceData = GetFaceAnimationData(*apActor);
                if (pFaceData && pFaceData->bDead)
                    pFaceData->SetDead(false, false);
                SetSitSleepState(apActor, SIT_SLEEP_STATE_WANT_TO_WAKE);
            }
            else
            {
                SetSitSleepState(apActor, SIT_SLEEP_STATE_WANT_TO_STAND);
            }

            if (!actionData.DoIt())
            {
                TESFurniture* pCurrent = spcurrentFurniture->GetFurniture();
                if (pCurrent && pCurrent->IsSpecial())
                    apActor->StopInteractingQuick(true, true, true);
                else
                    apActor->StopInteractingQuick(true, true, true);
            }
            break;
        }

        case SIT_SLEEP_STATE_WANT_TO_STAND:
        case SIT_SLEEP_STATE_WANT_TO_WAKE:
            break;

        default:
            if (bSleeping)
                apActor->actorState.SetSitSleepState(SIT_SLEEP_STATE_IS_SLEEPING);
            else
                apActor->actorState.SetSitSleepState(SIT_SLEEP_STATE_IS_SITTING);
            break;
        }
        }
        else
        {
            SetSitSleepState(apActor, SIT_SLEEP_STATE_NORMAL);
            AddToProcedureIndexRunning(apActor, 1);
            bContinue = false;
        }
    }
    }

    return bContinue;
}
}   // namespace ns_AIProcess_ProcessGetUp
#pragma pop_macro("DUMMY_VFUNC")
