// Functions of game/ai/combat/CombatManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "TESForm.h"
#include <float.h>
#include "AITimeStamp.h"
#include "BSTSingletonSDM.h"
#include "BSTArray_inst.h"
#include <intrin.h>
#include "TESObjectREFR.h"
#include <stdint.h>
#include "shared/BSIMusicType.h"
#include "Actor.h"
#include "BSPointerHandle.h"
#include "shared/HandleManager.h"
#include "shared/CombatTarget.h"
#include "types/BGSExplosionData.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/CombatBlackboard.h"

// @f4 0x1410855d0  game/ai/combat/CombatManager.cpp:929
namespace ns_CombatManager_CheckExplosionAttack {
// src: PC_PDB_2019 0x1410855d0 (CombatManager::CheckExplosionAttack, Game/AI/Combat/CombatManager.cpp): an explosion that
// does real damage over a big enough area makes the combat manager count the actors around the targeted point.

// src: modding community (NiPoint3)
class NiPoint3
{
public:
    NiPoint3(const NiPoint3& arPoint) : x(arPoint.x), y(arPoint.y), z(arPoint.z) {}

    float x;
    float y;
    float z;
};


extern const float fDangerousProjectileExplosionRadius_uValue_str;   // 30.0f, the smallest damage radius worth reacting to


// src: PC_PDB_2019 (BGSExplosion, reduced: Data at +0xd8)
class BGSExplosion
{
public:
    char unk00[0xd8];
    BGSExplosionData Data;  // d8
};

// src: PC_PDB_2019 (CombatFormulas)
class CombatFormulas
{
public:
    static float CalcExplosionDamageDistance(float afInnerRadius, float afOuterRadius, float afDamage, float afMinDamage);
};

// src: PC_PDB_2019 (CombatManager)
class CombatManager
{
public:
    bool CheckExplosionAttack(Actor* apAttacker, BGSExplosion* apExplosion, const NiPoint3& arTargetedPoint, float afTime);
    unsigned int FindLocalActorsInRadius(NiPoint3 akPoint, float afRadius, float afTime, Actor* apActor,
        unsigned int* apNumSelf, unsigned int* apNumGroupMembers, unsigned int* apNumTargets,
        unsigned int* apNumNonTargets);
};

bool CombatManager::CheckExplosionAttack(Actor* apAttacker, BGSExplosion* apExplosion, const NiPoint3& arTargetedPoint, float afTime)
{
    if (apExplosion->Data.fDamage < 5.0f)
        return true;
    float fRadius = CombatFormulas::CalcExplosionDamageDistance(apExplosion->Data.fInnerRadius,
        apExplosion->Data.fOuterRadius, apExplosion->Data.fDamage, 5.0f);
    if (fRadius < fDangerousProjectileExplosionRadius_uValue_str)
        return true;
    unsigned int inumNonTargetsInRadius;
    unsigned int inumGroupMembersInRadius;
    unsigned int inumSelfInRadius;
    FindLocalActorsInRadius(arTargetedPoint, fRadius, afTime, apAttacker, &inumSelfInRadius,
        &inumGroupMembersInRadius, 0, &inumNonTargetsInRadius);
    return true;
}
}   // namespace ns_CombatManager_CheckExplosionAttack

// @f4 0x1410856b0  game/ai/combat/CombatManager.cpp:1179
namespace ns_CombatManager_UpdateCombatMusic {
class BGSMusicType : public TESForm, public BSIMusicType {};

extern BGSMusicType *BGSAudio_QBattleMusic();

extern const char str_empty[];

struct BSMusicEvent {
    BSMusicEvent(BSIMusicType *apMusicType, unsigned int auiEventType)
        : pMusicType(apMusicType), uiEventType(auiEventType), pName(str_empty) {}
    BSIMusicType *pMusicType;
    unsigned int uiEventType;
    const char *pName;
    static void ProcessEvent(const BSMusicEvent &arEvt);
};

extern float AITimer_fTimer;
struct AITimer {
    float fStartTime;
    float fTargetTime;
    bool IsSet() const { return -FLT_MAX < fTargetTime; }
    bool Elapsed() const { return AITimer_fTimer - fStartTime >= fTargetTime; }
    void Start(float afTime) {
        fStartTime = AITimer_fTimer;
        fTargetTime = afTime;
    }
};
extern const float fCombatMusicUpdateTime_uValue_str;
extern const float fCombatMusicStopTime_uValue_str;

class BGSSaveLoadGame {
public:
    bool IsFlagSet() const { return (uiFlags >> 1) & 1; }
    unsigned char pad_000[0x360];
    unsigned int uiFlags;  // 0x360
};
extern BGSSaveLoadGame *pSaveLoadGame;

class CombatManager {
public:
    bool ShouldPlayCombatMusic() const;
    void UpdateCombatMusic();

    unsigned char pad_000[0x40];
    float fCombatMusicStartedTimeStamp;  // 0x40
    AITimer CombatMusicStopTimer;        // 0x44
    AITimer CombatMusicUpdateTimer;      // 0x4c
};

// src: PC_PDB_2019 0x1410856b0
void CombatManager::UpdateCombatMusic() {
    bool bPlaying = fCombatMusicStartedTimeStamp != -FLT_MAX;
    if (CombatMusicUpdateTimer.Elapsed() && !pSaveLoadGame->IsFlagSet()) {
        CombatMusicUpdateTimer.Start(fCombatMusicUpdateTime_uValue_str);
        bool bShouldPlay = ShouldPlayCombatMusic();
        if (bPlaying != bShouldPlay) {
            if (bShouldPlay) {
                CombatMusicStopTimer.fStartTime = -FLT_MAX;
                CombatMusicStopTimer.fTargetTime = -FLT_MAX;
                fCombatMusicStartedTimeStamp = AITimer_fTimer;
                BSMusicEvent evt(BGSAudio_QBattleMusic(), 0);
                BSMusicEvent::ProcessEvent(evt);
            } else {
                if (!CombatMusicStopTimer.IsSet()) {
                    CombatMusicStopTimer.Start(fCombatMusicStopTime_uValue_str);
                    return;
                }
                if (!CombatMusicStopTimer.Elapsed())
                    return;
                fCombatMusicStartedTimeStamp = -FLT_MAX;
                CombatMusicStopTimer.fStartTime = -FLT_MAX;
                CombatMusicStopTimer.fTargetTime = -FLT_MAX;
                BSMusicEvent evt(BGSAudio_QBattleMusic(), 1);
                BSMusicEvent::ProcessEvent(evt);
            }
        }
    }
}
}   // namespace ns_CombatManager_UpdateCombatMusic

// @f4 0x141085810  game/ai/combat/CombatManager.cpp:1108
namespace ns_CombatManager_ShouldPlayCombatMusic {
// src: PC_PDB_2019 0x141085810

template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}

    unsigned int iBits;
};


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


// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<Actor,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};


enum DETECTION_PRIORITY { kDetectionPriority3 = 3 };
class Actor : public TESObjectREFR
{
public:
    int RequestDetectionLevel(Actor*, DETECTION_PRIORITY);
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
struct CombatMember
{
    ActorHandle hMember;
    unsigned char unknown04[0x14];
};

class CombatGroup;

// The lambda of this function, written out as the closure the compiler generates (its captures), because the checker binds only placeholders.
struct PlayerCombatStrengthCapture
{
    PlayerCombatStrengthCapture(bool& requireDetection, float& totalHealth, float& groupCombatStrength, float& playerCombatStrength)
        : bRequireDetection(requireDetection), fTotalHealth(totalHealth), fgroupCombatStrength(groupCombatStrength), fplayerCombatStrength(playerCombatStrength)
    {
    }
    bool& bRequireDetection;
    float& fTotalHealth;
    float& fgroupCombatStrength;
    float& fplayerCombatStrength;
};

extern float real_ff7fffff;
extern float real_7f7fffff;
extern float fCombatMusicNearCombatInnerRadius_uValue_str;
extern float fCombatMusicNearCombatOuterRadius_uValue_str;
extern float fCombatMusicPlayerTargetedThreatRatio_uValue_str;
extern float fCombatMusicPlayerNearStrengthMult_uValue_str;
extern Actor* pPlayer_2;

struct PlayerDetectedCapture
{
    PlayerDetectedCapture() {}
};

int CombatGroup_ForEachMemberT_lambda_f5130914(CombatGroup* pGroup, const PlayerCombatStrengthCapture& capture, Actor* pExcludedActor); // CombatGroup::ForEachMemberT<CalculatePlayerCombatStrength::__l6::<lambda_f5130914b85e2d6b857f944847d67ac5> const> (src: PC_PDB_2019 0x141088010)
int CombatGroup_ForEachMemberT_lambda_92949aaf(CombatGroup* pGroup, const PlayerDetectedCapture& capture, Actor* pExcludedActor); // CombatGroup::ForEachMemberT<CombatManager::ShouldPlayCombatMusic::__l38::<lambda_92949aaf4739d17d87c5d31b2909f0a5> const> (src: PC_PDB_2019 0x141087f40)

template <class T>
class NiTPrimitiveArray
{
public:
    T operator[](unsigned int index) const { return m_pBase[index]; }
    virtual ~NiTPrimitiveArray();
    T* m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

class CombatGroup
{
public:
    bool IsFleeing() const;
    bool IsTarget(Actor* actor) const;
    bool GetTargetLost(Actor* actor) const;
    Actor* FindMemberNearActor(Actor* actor, float distance) const;
    unsigned int GetTargetCount() const { return TargetArray.size; }

    uint8_t unknown000[0x8];
    BSTArray<CombatTarget, BSTArrayHeapAllocator> TargetArray;
    BSTArray<CombatMember, BSTArrayHeapAllocator> MemberArray;
    uint8_t unknown038[0x60];
    unsigned int uiSearchCount;
    uint8_t unknown09C[0x80];
    char cCombatMusicState;
};

// Visitor call operator inferred from the strength walk at 0x141088010.
int CombatManager_lambda_f5130914_operator_call(const PlayerCombatStrengthCapture* capture, Actor* actor);

int CombatGroup_ForEachMemberT_lambda_92949aaf(CombatGroup* pGroup, const PlayerDetectedCapture& capture, Actor* pExcludedActor)
{
    int result = 1;
    for (unsigned int i = 0; i < pGroup->MemberArray.size && result == 1; ++i)
    {
        ActorHandle handle = static_cast<CombatMember*>(pGroup->MemberArray.data)[i].hMember;
        NiPointer<Actor> actor;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(handle, actor);
        if (actor && actor.m_pObject != pExcludedActor)
            result = pPlayer_2->RequestDetectionLevel(actor, kDetectionPriority3) > 0 ? 0 : 1;
    }
    return result;
}

int CombatGroup_ForEachMemberT_lambda_f5130914(CombatGroup* pGroup, const PlayerCombatStrengthCapture& capture, Actor* pExcludedActor)
{
    int result = 1;
    for (unsigned int i = 0; i < pGroup->MemberArray.size && result == 1; ++i)
    {
        ActorHandle handle = static_cast<CombatMember*>(pGroup->MemberArray.data)[i].hMember;
        NiPointer<Actor> actor;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(handle, actor);
        if (actor && actor.m_pObject != pExcludedActor)
            result = CombatManager_lambda_f5130914_operator_call(&capture, actor);
    }
    return result;
}

class CombatManager : public BSTSingletonSDM<CombatManager, BSTSingletonSDMOpStaticBuffer>
{
public:
    bool ShouldPlayCombatMusic() const;

    NiTPrimitiveArray<CombatGroup*> CombatGroups;
    uint8_t unknown020[0x20];
    AITimeStamp fCombatMusicStartedTimeStamp;
};

static float CalculatePlayerCombatStrength(CombatGroup* pGroup, bool bRequireDetection, float& fgroupCombatStrength, float& fplayerCombatStrength)
{
    float fTotalHealth = 0.0f;
    CombatGroup_ForEachMemberT_lambda_f5130914(pGroup, PlayerCombatStrengthCapture(bRequireDetection, fTotalHealth, fgroupCombatStrength, fplayerCombatStrength), nullptr);
    return fTotalHealth;
}

// src: PC_PDB_2019 0x141085810
bool CombatManager::ShouldPlayCombatMusic() const
{
    bool bShouldPlayCombatMusic = false;
    bool bCombatMusicStarted = real_ff7fffff != fCombatMusicStartedTimeStamp.fTimeStamp;
    float fCombatStrength = 0.0f;
    bool bPlayerDetected = false;
    for (unsigned int i = 0; i < CombatGroups.m_usSize; ++i)
    {
        if (bShouldPlayCombatMusic)
            break;
        CombatGroup* pGroup = CombatGroups[i];
        if (pGroup == nullptr)
            continue;
        if (pGroup->uiSearchCount > 0 || pGroup->GetTargetCount() == 0 || pGroup->IsFleeing())
            continue;
        if (pGroup->IsTarget(pPlayer_2))
        {
            if (pGroup->GetTargetLost(pPlayer_2))
                continue;
            if (bCombatMusicStarted)
            {
                bShouldPlayCombatMusic = true;
                continue;
            }
            float fplayerCombatStrength = 0.0f;
            float fgroupCombatStrength = 0.0f;
            float fTotalHealth = CalculatePlayerCombatStrength(pGroup, true, fgroupCombatStrength, fplayerCombatStrength); // Q14: total health returned by the member walk, kept for the bytes (the PDB lists no such local)
            float fStrengthRatio;
            if (fTotalHealth > 0.0f)
                fStrengthRatio = fplayerCombatStrength / fTotalHealth;
            else
                fStrengthRatio = 0.0f;
            if (fgroupCombatStrength > 0.0f)
                fStrengthRatio /= fgroupCombatStrength;
            else
                fStrengthRatio = real_7f7fffff;
            if (fStrengthRatio < fCombatMusicPlayerTargetedThreatRatio_uValue_str)
                bShouldPlayCombatMusic = true;
        }
        else if (pGroup->cCombatMusicState == 1)
        {
            if (bCombatMusicStarted)
            {
                if (pGroup->FindMemberNearActor(pPlayer_2, fCombatMusicNearCombatOuterRadius_uValue_str) != nullptr)
                    bShouldPlayCombatMusic = true;
            }
            else if (pGroup->FindMemberNearActor(pPlayer_2, fCombatMusicNearCombatInnerRadius_uValue_str) != nullptr)
            {
                if (!bPlayerDetected)
                    bPlayerDetected = CombatGroup_ForEachMemberT_lambda_92949aaf(pGroup, PlayerDetectedCapture(), nullptr) == 0;
                float fplayerCombatStrength = 0.0f;
                float fgroupCombatStrength = 0.0f;
                float fTotalHealth = CalculatePlayerCombatStrength(pGroup, false, fgroupCombatStrength, fplayerCombatStrength); // Q14: total health returned by the member walk, kept for the bytes (the PDB lists no such local)
                float fContribution;
                fplayerCombatStrength = fTotalHealth > 0.0f ? fplayerCombatStrength / fTotalHealth : 0.0f;
                if (fplayerCombatStrength > 0.0f)
                    fContribution = fgroupCombatStrength / (fplayerCombatStrength * fCombatMusicPlayerNearStrengthMult_uValue_str);
                else
                    fContribution = 0.0f;
                fCombatStrength += fContribution;
                if (bPlayerDetected && fCombatStrength > 1.0f)
                    bShouldPlayCombatMusic = true;
            }
        }
    }
    return bShouldPlayCombatMusic;
}
}   // namespace ns_CombatManager_ShouldPlayCombatMusic

// @f4 0x141086db0  game/ai/combat/CombatManager.cpp:1428
namespace ns_CombatManager_Revert {
extern const float real_ff7fffff;   // -FLT_MAX (unset time stamp)


class BGSMusicType {
public:
    uint64_t unk00;
    uint64_t SourceFiles_pArray;
    uint64_t unk10;
    uint64_t unk18;
};

class BGSMusicTypeImpl : public BGSMusicType {
};

BGSMusicType* BGSAudio_QBattleMusic();   // BGSAudio::QBattleMusic

struct BSMusicEvent {
    enum MUSIC_MESSAGE_TYPE { MUSIC_MESSAGE_STOP = 2 };
    BSMusicEvent(BSIMusicType* apType, MUSIC_MESSAGE_TYPE aeMessage) : pMusicType(apType), eMessage(aeMessage), pName("") {}
    static void ProcessEvent(const BSMusicEvent& arEvent);
    BSIMusicType* pMusicType;      // 00
    MUSIC_MESSAGE_TYPE eMessage;   // 08
    const char* pName;             // 10
};

inline BSIMusicType* AsMusicType(BGSMusicType* apMusic) {
    return apMusic ? reinterpret_cast<BSIMusicType*>(reinterpret_cast<char*>(apMusic) + 0x20) : 0;
}

class CombatGroup {
public:
    void StopCombat();
};

template <class T>
class NiTPrimitiveArray {
public:
    virtual ~NiTPrimitiveArray();
    uint16_t GetSize() const { return m_usSize; }
    T GetAt(uint32_t auiIndex) const { return m_pBase[auiIndex]; }
    T* m_pBase;            // 08
    uint16_t m_usMaxSize;  // 10
    uint16_t m_usSize;     // 12
    uint16_t m_usESize;    // 14
    uint16_t m_usGrowBy;   // 16
};

class PlayerCharacter {
public:
    virtual void VUnk000();
    virtual void VUnk001();
    virtual void VUnk002();
    virtual void VUnk003();
    virtual void VUnk004();
    virtual void VUnk005();
    virtual void VUnk006();
    virtual void VUnk007();
    virtual void VUnk008();
    virtual void VUnk009();
    virtual void VUnk010();
    virtual void VUnk011();
    virtual void VUnk012();
    virtual void VUnk013();
    virtual void VUnk014();
    virtual void VUnk015();
    virtual void VUnk016();
    virtual void VUnk017();
    virtual void VUnk018();
    virtual void VUnk019();
    virtual void VUnk020();
    virtual void VUnk021();
    virtual void VUnk022();
    virtual void VUnk023();
    virtual void VUnk024();
    virtual void VUnk025();
    virtual void VUnk026();
    virtual void VUnk027();
    virtual void VUnk028();
    virtual void VUnk029();
    virtual void VUnk030();
    virtual void VUnk031();
    virtual void VUnk032();
    virtual void VUnk033();
    virtual void VUnk034();
    virtual void VUnk035();
    virtual void VUnk036();
    virtual void VUnk037();
    virtual void VUnk038();
    virtual void VUnk039();
    virtual void VUnk040();
    virtual void VUnk041();
    virtual void VUnk042();
    virtual void VUnk043();
    virtual void VUnk044();
    virtual void VUnk045();
    virtual void VUnk046();
    virtual void VUnk047();
    virtual void VUnk048();
    virtual void VUnk049();
    virtual void VUnk050();
    virtual void VUnk051();
    virtual void VUnk052();
    virtual void VUnk053();
    virtual void VUnk054();
    virtual void VUnk055();
    virtual void VUnk056();
    virtual void VUnk057();
    virtual void VUnk058();
    virtual void VUnk059();
    virtual void VUnk060();
    virtual void VUnk061();
    virtual void VUnk062();
    virtual void VUnk063();
    virtual void VUnk064();
    virtual void VUnk065();
    virtual void VUnk066();
    virtual void VUnk067();
    virtual void VUnk068();
    virtual void VUnk069();
    virtual void VUnk070();
    virtual void VUnk071();
    virtual void VUnk072();
    virtual void VUnk073();
    virtual void VUnk074();
    virtual void VUnk075();
    virtual void VUnk076();
    virtual void VUnk077();
    virtual void VUnk078();
    virtual void VUnk079();
    virtual void VUnk080();
    virtual void VUnk081();
    virtual void VUnk082();
    virtual void VUnk083();
    virtual void VUnk084();
    virtual void VUnk085();
    virtual void VUnk086();
    virtual void VUnk087();
    virtual void VUnk088();
    virtual void VUnk089();
    virtual void VUnk090();
    virtual void VUnk091();
    virtual void VUnk092();
    virtual void VUnk093();
    virtual void VUnk094();
    virtual void VUnk095();
    virtual void VUnk096();
    virtual void VUnk097();
    virtual void VUnk098();
    virtual void VUnk099();
    virtual void VUnk100();
    virtual void VUnk101();
    virtual void VUnk102();
    virtual void VUnk103();
    virtual void VUnk104();
    virtual void VUnk105();
    virtual void VUnk106();
    virtual void VUnk107();
    virtual void VUnk108();
    virtual void VUnk109();
    virtual void VUnk110();
    virtual void VUnk111();
    virtual void VUnk112();
    virtual void VUnk113();
    virtual void VUnk114();
    virtual void VUnk115();
    virtual void VUnk116();
    virtual void VUnk117();
    virtual void VUnk118();
    virtual void VUnk119();
    virtual void VUnk120();
    virtual void VUnk121();
    virtual void VUnk122();
    virtual void VUnk123();
    virtual void VUnk124();
    virtual void VUnk125();
    virtual void VUnk126();
    virtual void VUnk127();
    virtual void VUnk128();
    virtual void VUnk129();
    virtual void VUnk130();
    virtual void VUnk131();
    virtual void VUnk132();
    virtual void VUnk133();
    virtual void VUnk134();
    virtual void VUnk135();
    virtual void VUnk136();
    virtual void VUnk137();
    virtual void VUnk138();
    virtual void VUnk139();
    virtual void VUnk140();
    virtual void VUnk141();
    virtual void VUnk142();
    virtual void VUnk143();
    virtual void VUnk144();
    virtual void VUnk145();
    virtual void VUnk146();
    virtual void VUnk147();
    virtual void VUnk148();
    virtual void VUnk149();
    virtual void VUnk150();
    virtual void VUnk151();
    virtual void VUnk152();
    virtual void VUnk153();
    virtual void VUnk154();
    virtual void VUnk155();
    virtual void VUnk156();
    virtual void VUnk157();
    virtual void VUnk158();
    virtual void VUnk159();
    virtual void VUnk160();
    virtual void VUnk161();
    virtual void VUnk162();
    virtual void VUnk163();
    virtual void VUnk164();
    virtual void VUnk165();
    virtual void VUnk166();
    virtual void VUnk167();
    virtual void VUnk168();
    virtual void VUnk169();
    virtual void VUnk170();
    virtual void VUnk171();
    virtual void VUnk172();
    virtual void VUnk173();
    virtual void VUnk174();
    virtual void VUnk175();
    virtual void VUnk176();
    virtual void VUnk177();
    virtual void VUnk178();
    virtual void VUnk179();
    virtual void VUnk180();
    virtual void VUnk181();
    virtual void VUnk182();
    virtual void VUnk183();
    virtual void VUnk184();
    virtual void VUnk185();
    virtual void VUnk186();
    virtual void VUnk187();
    virtual void VUnk188();
    virtual void VUnk189();
    virtual void VUnk190();
    virtual void VUnk191();
    virtual void VUnk192();
    virtual void VUnk193();
    virtual void VUnk194();
    virtual void VUnk195();
    virtual void VUnk196();
    virtual void VUnk197();
    virtual void VUnk198();
    virtual void VUnk199();
    virtual void VUnk200();
    virtual void VUnk201();
    virtual void VUnk202();
    virtual void VUnk203();
    virtual void VUnk204();
    virtual void VUnk205();
    virtual void VUnk206();
    virtual void VUnk207();
    virtual void VUnk208();
    virtual void VUnk209();
    virtual void VUnk210();
    virtual void VUnk211();
    virtual void VUnk212();
    virtual void VUnk213();
    virtual void VUnk214();
    virtual void VUnk215();
    virtual void VUnk216();
    virtual void VUnk217();
    virtual void VUnk218();
    virtual void VUnk219();
    virtual void VUnk220();
    virtual void VUnk221();
    virtual void VUnk222();
    virtual void VUnk223();
    virtual void VUnk224();
    virtual void VUnk225();
    virtual void VUnk226();
    virtual void VUnk227();
    virtual void VUnk228();
    virtual void VUnk229();
    virtual void VUnk230();
    virtual void VUnk231();
    virtual void VUnk232();
    virtual void VUnk233();
    virtual void VUnk234();
    virtual void VUnk235();
    virtual void VUnk236();
    virtual void VUnk237();
    virtual void VUnk238();
    virtual void VUnk239();
    virtual void VUnk240();
    virtual void VUnk241();
    virtual void VUnk242();
    virtual void SetCombatMusicPlaying(bool abPlaying);
};
extern PlayerCharacter* pPlayer_2;   // PlayerCharacter::pinstanceS

class AITimer {
public:
    AITimer() : fStartTime(-3.402823466e+38f), fTargetTime(-3.402823466e+38f) {}
    void Reset() { fStartTime = -3.402823466e+38f; fTargetTime = -3.402823466e+38f; }
    float fStartTime;
    float fTargetTime;
};


class CombatManager {
public:
    void Revert(BGSLoadGameBuffer*);
    void ClearData();
    void InitializeData();

    uint64_t unk00;
    NiTPrimitiveArray<CombatGroup*> CombatGroups;   // 08
    void* pLocalActorTargetingMap;                  // 20
    CombatBlackboard* pCombatBlackboard;                        // 28
    uint64_t CombatGroupLock;                       // 30
    uint64_t LocalActorLock;                        // 38
    float fCombatMusicStartedTimeStamp;             // 40
    AITimer CombatMusicStopTimer;                   // 44
    AITimer CombatMusicUpdateTimer;                 // 4c
    uint32_t uiCombatantCount;                      // 54
    uint32_t uiNextGroupID;                         // 58
};

// src: PC_PDB_2019 0x141086db0
void CombatManager::Revert(BGSLoadGameBuffer*) {
    if (fCombatMusicStartedTimeStamp != real_ff7fffff)
        BSMusicEvent::ProcessEvent(BSMusicEvent(AsMusicType(BGSAudio_QBattleMusic()), BSMusicEvent::MUSIC_MESSAGE_STOP));
    fCombatMusicStartedTimeStamp = -3.402823466e+38f;
    CombatMusicStopTimer.Reset();
    CombatMusicUpdateTimer.Reset();
    uiCombatantCount = 0;
    uiNextGroupID = 1;
    pPlayer_2->SetCombatMusicPlaying(false);
    for (uint32_t i = 0; i < CombatGroups.GetSize(); ++i) {
        CombatGroup* pGroup = CombatGroups.GetAt(i);
        if (pGroup)
            pGroup->StopCombat();
    }
    ClearData();
    InitializeData();
}
}   // namespace ns_CombatManager_Revert

// @f4 0x141089e40  game/ai/combat/CombatManager.h:94
extern float real_ff7fffff;

uint8_t CombatManager_QCombatMusicStarted(uint64_t self)
{
    const float value1 = real_ff7fffff;
    const float value81 = *reinterpret_cast<const float*>(self + 0x40);
    if (!(value1 == value81)) {
        return 1;
    } else {
        return 0;
    }
}
