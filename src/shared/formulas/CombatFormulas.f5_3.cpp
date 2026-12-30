// Functions of shared/formulas/CombatFormulas in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "ActorValueOwner.h"
#include "Setting.h"
#include "NiPoint3.h"
#include "ActorValue.h"
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x140660e70  shared/formulas/CombatFormulas.cpp:2183
extern SettingT<GameSettingCollection> fVATSChanceArmConditionBase;
extern SettingT<GameSettingCollection> fVATSChanceArmConditionMult;
extern SettingT<GameSettingCollection> fVATSChanceBodyPartMultiplier;
extern SettingT<GameSettingCollection> fVATSChanceBodyPartOffset;
extern SettingT<GameSettingCollection> fVATSChanceConeDistanceBonus;
extern SettingT<GameSettingCollection> fVATSChanceConeDistanceMaxDegrees;
extern SettingT<GameSettingCollection> fVATSChanceConeDistanceMult;
extern SettingT<GameSettingCollection> fVATSChanceConeDistanceOffset;
extern SettingT<GameSettingCollection> fVATSChanceDistanceMultiplier;
extern SettingT<GameSettingCollection> fVATSChanceDistanceOffset;
extern SettingT<GameSettingCollection> fVATSChanceDistanceTermMin;
extern SettingT<GameSettingCollection> fVATSChanceNonActorBodyTerm;
extern SettingT<GameSettingCollection> fVATSChanceOffset;
extern SettingT<GameSettingCollection> fVATSChancePartVisibilityMax;
extern SettingT<GameSettingCollection> fVATSChancePerceptionMultiplier;
extern SettingT<GameSettingCollection> fVATSChanceWeaponBaseMultiplier;
extern SettingT<GameSettingCollection> fVATSChanceWeaponDistanceMultiplier;
extern SettingT<GameSettingCollection> fVATSChanceWeaponPerceptionOffset;
extern SettingT<GameSettingCollection> fVATSMeleeMaxDistance;

// src: PC_PDB_2019 class NiPoint3A (16-byte aligned NiPoint3); the conversions and operator- are the bodies of the kept
// copies 0x14000a190 and 0x140010ea0.
class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    NiPoint3A(const __m128& kV) { *reinterpret_cast<__m128*>(this) = kV; }
    operator __m128() const { return *reinterpret_cast<const __m128*>(this); }
    NiPoint3A operator-(const NiPoint3A& pt) const { return NiPoint3A(_mm_sub_ps(*this, pt)); }

    float w;
};

// src: PC_PDB_2019 struct OBJ_REFR (0x30)
class TESBoundObject;
struct __declspec(align(16)) OBJ_REFR
{
    NiPoint3A Angle;      // 0x0
    NiPoint3A Location;   // 0x10
    TESBoundObject* pObjectReference;   // 0x20
};

extern const __m128 DirectX_g_XMInfinity;   // four +infinity floats (no map name)

// The length of a 3D vector (DirectXMath XMVector3Length) with an infinite length read as zero.
inline float Length3(const NiPoint3A& arV)
{
    __m128 V = _mm_load_ps(&arV.x);
    __m128 V1 = _mm_mul_ps(V, V);
    __m128 vTemp = _mm_shuffle_ps(V1, V1, _MM_SHUFFLE(1, 2, 1, 2));
    V1 = _mm_add_ss(V1, vTemp);
    vTemp = _mm_shuffle_ps(vTemp, vTemp, _MM_SHUFFLE(1, 1, 1, 1));
    V1 = _mm_add_ss(V1, vTemp);
    __m128 vLen = _mm_sqrt_ps(_mm_shuffle_ps(V1, V1, _MM_SHUFFLE(0, 0, 0, 0)));
    return _mm_cvtss_f32(_mm_and_ps(_mm_cmpneq_ps(vLen, DirectX_g_XMInfinity), vLen));
}


// src: PC_PDB_2019 class TESObjectREFR (0x110): only the members used here; ActorValueOwner base at 0x58, OBJ_REFR data at 0xc0.
class TESObjectREFR
{
public:
    bool HasInteraction() const;   // 0x140023f90 (map name TESObjectREFR::HasInteraction)

    char cPad000[0x1a];
    unsigned char cFormType;       // 0x1a
    char cPad01b[0x58 - 0x1b];
    ActorValueOwner kActorValues;  // 0x58
    char cPad060[0xc0 - 0x60];
    OBJ_REFR data;                 // 0xc0
    char cPad0f0[0x110 - 0xf0];
};

// src: PC_PDB_2019 ActorState (at 0x128 in Actor): the movement/state bits at +8.
class ActorState
{
public:
    // src: reasoned name: the public test of the protected DoGetMoveModeBits (the PDB has it protected)
    bool GetMoveModeBits(unsigned short ausBits) const { return DoGetMoveModeBits(ausBits); }

protected:
    bool DoGetMoveModeBits(unsigned short ausBits) const;   // 0x140e23070

public:
    char cPad000[8];
    unsigned int uiStateFlags;   // 0x8
};


class BGSBodyPartData;

// src: PC_PDB_2019 class Actor: only the members used here.
class Actor : public TESObjectREFR
{
public:
    BGSBodyPartData* GetBodyPartData() const;   // 0x140d6fdc0
    bool IsInteractionFlagSet() const { return (uiFlags >> 1) & 1; }   // src: reasoned name (bit 1 of the flags at 0x43c)

    char cPad110[0x128 - 0x110];
    ActorState kActorState;        // 0x128
    char cPad134[0x43c - 0x134];
    unsigned int uiFlags;          // 0x43c
};

// src: PC_PDB_2019 class BGSBodyPart (0x150): PART_DATA at 0x80 (type at 0x115, hit chance at 0x117).
class BGSBodyPart
{
public:
    char cPad000[0x115];
    unsigned char ucPartType;      // 0x115
    unsigned char ucFlags;         // 0x116
    unsigned char ucToHitChance;   // 0x117
};

class BGSAimModel
{
public:
    char cPad000[0x24];
    float fConeMinDegrees;   // 0x24
};

// src: PC_PDB_2019 class TESObjectWEAP: its own InstanceData at 0x198.
class TESObjectWEAP
{
public:
    // src: PC_PDB_2019 TESObjectWEAP::InstanceData (reference counted at 0x8; aim model 0x88, maximum range 0xd4, weapon type 0x137)
    class InstanceData
    {
    public:
        virtual ~InstanceData();

        long lRefCount;              // 0x8
        char cPad00c[0x88 - 0xc];
        BGSAimModel* pAimModel;      // 0x88
        char cPad090[0xd4 - 0x90];
        float fMaxRange;             // 0xd4
        char cPad0d8[0x137 - 0xd8];
        signed char cType;           // 0x137
    };

    char cPad000[0x198];
    InstanceData weaponData;   // 0x198
};

// The intrusive smart pointer of BGSObjectInstance (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>): the release copies
// the pointer to a local first.
template <class T>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject && !_InterlockedDecrement(&pObject->lRefCount))
            delete pObject;
    }

    T* pPtr;   // 0x0
};

// src: PC_PDB_2019 class BGSObjectInstanceT<TESObjectWEAP> (16 bytes: the object and its instance data)
template <class T>
class BGSObjectInstanceT
{
public:
    float GetMaxRange() const { return spInstanceData.pPtr ? spInstanceData.pPtr->fMaxRange : pObject->weaponData.fMaxRange; }
    BGSAimModel* GetAimModel() const { return spInstanceData.pPtr ? spInstanceData.pPtr->pAimModel : pObject->weaponData.pAimModel; }

    T* pObject;                                                // 0x0
    BSTSmartPointer<TESObjectWEAP::InstanceData> spInstanceData;   // 0x8
};

// src: reasoned name. The third capture of the limb lambda: the game passes the address of an empty stack object (the
// first parameter's home slot) that the kept ForEachPart instance 0x140663060 never reads, i.e. a captureless predicate
// (the arm/leg actor-value test inlined there) captured by reference.
struct IsCrippleableLimb {};

// src: PC_PDB_2019 lambda_057807cb1de61585380160c06cc4c0cd (the ForEachPart functor): counts the player's crippled limbs.
struct lambda_057807cb1de61585380160c06cc4c0cd
{
    unsigned int& uiCrippledLimbs;
    Actor* pPlayer;
    const IsCrippleableLimb& kIsLimb;
};

extern Actor* pPlayer_2;   // the player

class BGSBodyPartData
{
public:
    void ForEachPart(const lambda_057807cb1de61585380160c06cc4c0cd& arFunctor);   // ForEachPart<lambda_0578...> (template instance)
};

class BGSEntryPoint
{
public:
    enum ENTRY_POINT {};   // enumerators not in the PDB facts: 122 and 123 adjust the ranged chance, 151 the melee range
    static bool HandleEntryPoint(ENTRY_POINT aeEntryPoint, Actor* apPerkOwner, ...);   // 0x140560d00
};

inline float Clamp(float afValue, float afLow, float afHigh)
{
    if (afValue > afHigh) return afHigh;
    if (afValue >= afLow) return afValue;
    return afLow;
}

// The same clamp with the lower test written as !(x >= low), so an unordered value takes the low bound.
inline float ClampLow(float afValue, float afLow, float afHigh)
{
    if (afValue > afHigh) return afHigh;
    if (!(afValue >= afLow)) return afLow;
    return afValue;
}

class CombatFormulas
{
public:
    static float CalcWeaponAccuracy(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, Actor* apAttacker);   // 0x14065f6d0
    static float GetVATSChanceToHit(TESObjectREFR& arTarget, BGSObjectInstanceT<TESObjectWEAP> aWeapon, const BGSBodyPart* apTargetedLimb, float afPartPercentVisible);
};

// src: PC_PDB_2019 0x140660e70
float CombatFormulas::GetVATSChanceToHit(TESObjectREFR& arTarget, BGSObjectInstanceT<TESObjectWEAP> aWeapon,
                                         const BGSBodyPart* apTargetedLimb, float afPartPercentVisible)
{
    float fVisibility = fVATSChancePartVisibilityMax.uValue.f > 0 ? Clamp(afPartPercentVisible / fVATSChancePartVisibilityMax.uValue.f, 0, 1) : 1;
    float fAccuracy = aWeapon.pObject ? CalcWeaponAccuracy(aWeapon, pPlayer_2) : 1;
    float fBodyTerm = apTargetedLimb ? apTargetedLimb->ucToHitChance : fVATSChanceNonActorBodyTerm.uValue.f;
    Actor* pPlayer = pPlayer_2;
    const ActorValueInfo* pPerception = ActorValue::QInstance().pPERCEPTION;
    float fPerception = pPlayer->kActorValues.GetActorValue(*pPerception);
    pPlayer = pPlayer_2;   // the game reads the player again after the virtual call
    unsigned int uiCrippledLimbs = 0;
    if (BGSBodyPartData* pBodyParts = pPlayer->GetBodyPartData())
    {
        IsCrippleableLimb kIsLimb;
        lambda_057807cb1de61585380160c06cc4c0cd kCountCrippled = { uiCrippledLimbs, pPlayer, kIsLimb };
        pBodyParts->ForEachPart(kCountCrippled);
    }
    // Q14: the two arm-condition settings are read into locals before the limb term (the game then multiplies the
    // clamped term in place; reading them at the multiply puts the setting first).
    const float fArmConditionMult = fVATSChanceArmConditionMult.uValue.f;
    const float fArmConditionBase = fVATSChanceArmConditionBase.uValue.f;
    float fArmCondition = 1 - uiCrippledLimbs * 0.5f;
    fArmCondition = fArmCondition >= 0 ? fArmCondition : 0;
    fArmCondition = fArmCondition * fArmConditionMult + fArmConditionBase;
    float fDistance = Length3(pPlayer_2->data.Location - arTarget.data.Location);
    float fDistanceTerm;
    float fMaxRange = aWeapon.pObject ? aWeapon.GetMaxRange() : 0.0f;
    if (fMaxRange > 0 && fVATSChanceWeaponDistanceMultiplier.uValue.f > 0)
        fDistanceTerm = ClampLow(1 - fDistance / (fMaxRange * fVATSChanceWeaponDistanceMultiplier.uValue.f), fVATSChanceDistanceTermMin.uValue.f, 1);
    else
        fDistanceTerm = 1;
    BGSAimModel* pAimModel = aWeapon.pObject ? aWeapon.GetAimModel() : 0;
    if (pAimModel)
    {
        float fCone = Clamp(pAimModel->fConeMinDegrees / fVATSChanceConeDistanceMaxDegrees.uValue.f, 0, 1);
        float fConeDistance = (1 - fCone) * fVATSChanceConeDistanceMult.uValue.f + fVATSChanceConeDistanceOffset.uValue.f;
        if (fConeDistance > 0)
            fDistanceTerm += fVATSChanceConeDistanceBonus.uValue.f * Clamp(1 - fDistance / fConeDistance, 0, 1);
    }
    float fchanceToHit = (fVATSChancePerceptionMultiplier.uValue.f * fPerception + fVATSChanceWeaponBaseMultiplier.uValue.f * fAccuracy + fVATSChanceWeaponPerceptionOffset.uValue.f)
        * (fArmCondition * fVisibility) * (fVATSChanceBodyPartMultiplier.uValue.f * fBodyTerm + fVATSChanceBodyPartOffset.uValue.f)
        * (fVATSChanceDistanceMultiplier.uValue.f * fDistanceTerm + fVATSChanceDistanceOffset.uValue.f) + fVATSChanceOffset.uValue.f;
    if (aWeapon.pObject && static_cast<unsigned int>(aWeapon.pObject->weaponData.cType + 1) > 7)
    {
        if (fVisibility > 0)
        {
            if (apTargetedLimb && (apTargetedLimb->ucPartType == 1 || apTargetedLimb->ucPartType == 5))
                BGSEntryPoint::HandleEntryPoint(static_cast<BGSEntryPoint::ENTRY_POINT>(122), pPlayer_2, &aWeapon, &fchanceToHit);
            BGSEntryPoint::HandleEntryPoint(static_cast<BGSEntryPoint::ENTRY_POINT>(123), pPlayer_2, &fchanceToHit);
        }
    }
    else
    {
        Actor* pTargetActor = arTarget.cFormType == 65 ? static_cast<Actor*>(&arTarget) : 0;
        float vatsMeleeMaxDistance = fVATSMeleeMaxDistance.uValue.f;
        BGSEntryPoint::HandleEntryPoint(static_cast<BGSEntryPoint::ENTRY_POINT>(151), pPlayer_2, &aWeapon, &vatsMeleeMaxDistance);
        if ((pTargetActor && (pTargetActor->kActorState.GetMoveModeBits(0x400) ||
             ((pTargetActor->HasInteraction() || pTargetActor->IsInteractionFlagSet()) &&
              (!pTargetActor->IsInteractionFlagSet() || (pTargetActor->kActorState.uiStateFlags & 0x1c000))))) ||
            fDistance > vatsMeleeMaxDistance)
            fchanceToHit = 0;
        else
            fchanceToHit = fAccuracy;
    }
    if (fchanceToHit < 0.01f)
        fchanceToHit = 0;
    else if (fchanceToHit > 1)
        fchanceToHit = 1;
    else if (!(fchanceToHit >= 0))
        fchanceToHit = 0;
    return fchanceToHit;
}
