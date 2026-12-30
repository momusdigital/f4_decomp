// Functions of shared/ai/BGSAIGuardUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "shared/HandleManager.h"
#include "BSHandleRefObject.h"
#include "NiPointer.h"
#include "types/PackageTarget.h"

// @f4 0x1406a23e0  shared/ai/BGSAIGuardUtils.cpp:201
// src: PC_PDB_2019 0x1406a23e0

namespace BSContainer
{
    enum ForEachResult { kStop = 0, kContinue = 1 };
}

class TESQuest;

template <int A, int B>
class BSUntypedPointerHandle
{
public:
    uint32_t iHandle;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H
{
};



template <class T, class M>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arspObject);
};

class Actor;

class TESForm
{
public:
    virtual ~TESForm();
    char pad08[0x20 - 0x08];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    bool IsAnOwner(const Actor* apActor, bool abCheckFaction, bool abCheckCrimeFaction) const;
    char pad30[0xd0 - 0x30];
    NiPoint3 kPosition;   // +0xd0
};

class Actor : public TESObjectREFR
{
public:
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00A();
    virtual void Unk00B();
    virtual void Unk00C();
    virtual void Unk00D();
    virtual void Unk00E();
    virtual void Unk00F();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk01A();
    virtual void Unk01B();
    virtual void Unk01C();
    virtual void Unk01D();
    virtual void Unk01E();
    virtual void Unk01F();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk02A();
    virtual void Unk02B();
    virtual void Unk02C();
    virtual void Unk02D();
    virtual void Unk02E();
    virtual void Unk02F();
    virtual void Unk030();
    virtual void Unk031();
    virtual void Unk032();
    virtual void Unk033();
    virtual void Unk034();
    virtual void Unk035();
    virtual void Unk036();
    virtual void Unk037();
    virtual void Unk038();
    virtual void Unk039();
    virtual void Unk03A();
    virtual void Unk03B();
    virtual void Unk03C();
    virtual void Unk03D();
    virtual void Unk03E();
    virtual void Unk03F();
    virtual void Unk040();
    virtual void Unk041();
    virtual void Unk042();
    virtual void Unk043();
    virtual void Unk044();
    virtual void Unk045();
    virtual void Unk046();
    virtual void Unk047();
    virtual void Unk048();
    virtual void Unk049();
    virtual void Unk04A();
    virtual void Unk04B();
    virtual void Unk04C();
    virtual void Unk04D();
    virtual void Unk04E();
    virtual void Unk04F();
    virtual void Unk050();
    virtual void Unk051();
    virtual void Unk052();
    virtual void Unk053();
    virtual void Unk054();
    virtual void Unk055();
    virtual void Unk056();
    virtual void Unk057();
    virtual void Unk058();
    virtual void Unk059();
    virtual void Unk05A();
    virtual void Unk05B();
    virtual void Unk05C();
    virtual void Unk05D();
    virtual void Unk05E();
    virtual void Unk05F();
    virtual void Unk060();
    virtual void Unk061();
    virtual void Unk062();
    virtual void Unk063();
    virtual void Unk064();
    virtual void Unk065();
    virtual void Unk066();
    virtual void Unk067();
    virtual void Unk068();
    virtual void Unk069();
    virtual void Unk06A();
    virtual void Unk06B();
    virtual void Unk06C();
    virtual void Unk06D();
    virtual void Unk06E();
    virtual void Unk06F();
    virtual void Unk070();
    virtual void Unk071();
    virtual void Unk072();
    virtual void Unk073();
    virtual void Unk074();
    virtual void Unk075();
    virtual void Unk076();
    virtual void Unk077();
    virtual void Unk078();
    virtual void Unk079();
    virtual void Unk07A();
    virtual void Unk07B();
    virtual void Unk07C();
    virtual void Unk07D();
    virtual void Unk07E();
    virtual void Unk07F();
    virtual void Unk080();
    virtual void Unk081();
    virtual void Unk082();
    virtual void Unk083();
    virtual void Unk084();
    virtual void Unk085();
    virtual void Unk086();
    virtual void Unk087();
    virtual void Unk088();
    virtual void Unk089();
    virtual void Unk08A();
    virtual void Unk08B();
    virtual void Unk08C();
    virtual void Unk08D();
    virtual void Unk08E();
    virtual void Unk08F();
    virtual void Unk090();
    virtual void Unk091();
    virtual void Unk092();
    virtual void Unk093();
    virtual void Unk094();
    virtual void Unk095();
    virtual void Unk096();
    virtual void Unk097();
    virtual void Unk098();
    virtual void Unk099();
    virtual void Unk09A();
    virtual void Unk09B();
    virtual void Unk09C();
    virtual void Unk09D();
    virtual void Unk09E();
    virtual void Unk09F();
    virtual void Unk0A0();
    virtual void Unk0A1();
    virtual void Unk0A2();
    virtual void Unk0A3();
    virtual void Unk0A4();
    virtual void Unk0A5();
    virtual void Unk0A6();
    virtual void Unk0A7();
    virtual void Unk0A8();
    virtual void Unk0A9();
    virtual void Unk0AA();
    virtual void Unk0AB();
    virtual void Unk0AC();
    virtual void Unk0AD();
    virtual void Unk0AE();
    virtual void Unk0AF();
    virtual void Unk0B0();
    virtual void Unk0B1();
    virtual void Unk0B2();
    virtual void Unk0B3();
    virtual void Unk0B4();
    virtual void Unk0B5();
    virtual void Unk0B6();
    virtual void Unk0B7();
    virtual void Unk0B8();
    virtual void Unk0B9();
    virtual void Unk0BA();
    virtual void Unk0BB();
    virtual void Unk0BC();
    virtual void Unk0BD();
    virtual void Unk0BE();
    virtual void Unk0BF();
    virtual bool IsDead(bool abNotEssential) const;   // +0x600
    bool IsKnockedOut() const;
    bool GetShouldAttackActor(Actor* apTarget, char acFlag);
    unsigned int GetLifeState() const { return (uiLifeFlags >> 17) & 0xF; }
    char pad0dc[0x130 - 0xe0];
    unsigned int uiLifeFlags;   // +0x130
    char pad134[0x2d0 - 0x134];
    unsigned int uiFlags2d0;    // +0x2d0
};

enum DETECTION_PRIORITY { };

extern "C" const float AITimer_fTimer;

class AITimeStamp
{
public:
    float GetAge() const { return AITimer_fTimer - fTime; }
    float fTime;
};

class DetectionState
{
public:
    char pad00[0x44];
    AITimeStamp kLastSeen;   // +0x44
    char pad48[0x4];
    short sLevelA;           // +0x4c
    short sLevelB;           // +0x4e
};

class ActorKnowledge
{
public:
    DetectionState* RequestDetectionState(DETECTION_PRIORITY aePriority);
    char pad00[0x14];
    BSPointerHandle<Actor> hTarget;   // +0x14
};

class IAIWorldLocation
{
public:
    virtual ~IAIWorldLocation();
    virtual void Clone();
    virtual void RecycleChildren();
    virtual void IsInSameSpaceAs();
    virtual void GetRefDistanceSqFrom();
    virtual bool IsInLocation(Actor* apActor) const;    // +0x28
    virtual void GetOrientation();
    virtual const NiPoint3* GetCenter() const;          // +0x38
};

extern "C" const float fWarningTimer_uValue_str;

namespace GuardUtils
{
    class FindActorToWarn
    {
    public:
        BSContainer::ForEachResult operator()(unsigned int, const NiPointer<ActorKnowledge>& arspKnowledge);
        bool CheckSuspicions(Actor* apActor);

        TESObjectREFR* pGuardedRef;                    // +0x00
        Actor& rActor;                                 // +0x08
        TESQuest* pQuest;                              // +0x10
        Actor* pActorToWarn;                           // +0x18
        Actor* pActorAlreadyBeingWarned;               // +0x20
        PackageTarget* pSuspiciousOf;                  // +0x28
        bool bOwned;                                   // +0x30
        float fAlreadyWarningActorRadius2;             // +0x34
        const IAIWorldLocation* pWarnLocation;         // +0x38
        const IAIWorldLocation* pWarnAttackLocation;   // +0x40
        const IAIWorldLocation* pAttackLocation;       // +0x48
    };
}

BSContainer::ForEachResult GuardUtils::FindActorToWarn::operator()(unsigned int, const NiPointer<ActorKnowledge>& arspKnowledge)
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    NiPointer<Actor> spActor;
    BSPointerHandle<Actor> hTarget = arspKnowledge->hTarget;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hTarget, spActor);
    Actor* pActor = spActor;
    if (pActor) {
        if (pActor != pGuardedRef && !pActor->IsDead(false) && pActor->GetLifeState() != 1 && !pActor->IsKnockedOut()
            && !static_cast<bool>((pActor->uiFlags2d0 >> 31) & 1) && pActor->GetLifeState() != 3
            && (!pSuspiciousOf || CheckSuspicions(pActor))) {
            DetectionState* pState = arspKnowledge->RequestDetectionState((DETECTION_PRIORITY)3);
            if (pState) {
                short sLevel = pState->sLevelA > pState->sLevelB ? pState->sLevelA : pState->sLevelB;
                if (sLevel > 0 || !(AITimeStamp(pState->kLastSeen).GetAge() >= fWarningTimer_uValue_str)) {
                    float fDistance2;
                    bool bInLocation = false;
                    if (pWarnAttackLocation) {
                        bInLocation = pWarnAttackLocation->IsInLocation(pActor);
                        const NiPoint3* pCenter = pWarnAttackLocation->GetCenter();
                        float fX = pCenter->x - pActor->kPosition.x;
                        float fY = pCenter->y - pActor->kPosition.y;
                        fDistance2 = fY * fY + fX * fX;
                    }
                    if (!bInLocation && pWarnLocation) {
                        bInLocation = pWarnLocation->IsInLocation(pActor);
                        const NiPoint3* pCenter = pWarnLocation->GetCenter();
                        float fX = pCenter->x - pActor->kPosition.x;
                        float fY = pCenter->y - pActor->kPosition.y;
                        fDistance2 = fY * fY + fX * fX;
                    }
                    if (bInLocation
                        && (!pActorAlreadyBeingWarned || !(fDistance2 >= fAlreadyWarningActorRadius2))
                        && (!bOwned || !pGuardedRef->IsAnOwner(pActor, true, false))
                        && rActor.GetShouldAttackActor(pActor, true)) {
                        pActorToWarn = pActor;
                        eResult = BSContainer::kStop;
                    }
                }
            }
        }
    }
    return eResult;
}
