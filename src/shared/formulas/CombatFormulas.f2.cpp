// Functions of shared/formulas/CombatFormulas in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "ActorValue.h"
#include "ActorValueOwner.h"
#include <math.h>
#include <cmath>
#include "Setting.h"
#include "BSTArray.h"
#include "shared/BGSEquipIndex.h"
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include "BSTSingletonImplicit.h"
#include "Actor.h"

// @f4 0x14065fa90  shared/formulas/CombatFormulas.cpp:1488
namespace ns_CombatFormulas_CalcWeaponAnimationSpeed {
// src: PC_PDB_2019 0x14065fa90

class TESObjectREFR
{
  public:
    unsigned char pad00[0x58];
    ActorValueOwner avOwner;
    unsigned char pad60[0xb0];

  private:
    static TESObjectREFR *pPlayerRefr;
    friend class CombatFormulas;
};

class Actor : public TESObjectREFR
{
};

class TESObjectWEAPData
{
  public:
    unsigned char pad00[0xc8];
    float fSpeed; // 0xc8
    unsigned char padCC[0x44];
    unsigned int uiFlagsPad : 22;
    unsigned int bFlag22 : 1; // 0x110 bit 22
    unsigned char pad114[0x23];
    signed char cAnimType; // 0x137
};

class TESObjectWEAPBase
{
  public:
    virtual ~TESObjectWEAPBase();
    virtual void v001();
    virtual void v002();
    virtual void v003();
    virtual void v004();
    virtual void v005();
    virtual void v006();
    virtual void v007();
    virtual void v008();
    virtual void v009();
    virtual void v010();
    virtual void v011();
    virtual void v012();
    virtual void v013();
    virtual void v014();
    virtual void v015();
    virtual void v016();
    virtual void v017();
    virtual void v018();
    virtual void v019();
    virtual void v020();
    virtual void v021();
    virtual void v022();
    virtual void v023();
    virtual void v024();
    virtual void v025();
    virtual void v026();
    virtual void v027();
    virtual void v028();
    virtual void v029();
    virtual void v030();
    virtual void v031();
    virtual void v032();
    virtual void v033();
    virtual void v034();
    virtual void v035();
    virtual void v036();
    virtual void v037();
    virtual void v038();
    virtual void v039();
    virtual void v040();
    virtual void v041();
    virtual void v042();
    virtual void v043();
    virtual void v044();
    virtual void v045();
    virtual void v046();
    virtual void v047();
    virtual void v048();
    virtual void v049();
    virtual void v050();
    virtual void v051();
    virtual void v052();
    virtual void v053();
    virtual void v054();
    virtual void v055();
    virtual void v056();
    virtual void v057();
    virtual void v058();
    virtual void v059();
    virtual void v060();
    virtual void v061();
    virtual void v062();
    virtual void v063();
    virtual void v064();
    virtual void v065();
    virtual void v066();
    virtual void v067();
    virtual void v068();
    virtual void v069();
    virtual void v070();
    virtual void v071();
    virtual void v072();
    virtual void v073();
    virtual void v074();
    virtual void v075();
    virtual void v076();
    virtual void v077();
    virtual void v078();
    virtual void v079();
    virtual void v080();
    virtual void v081();
    virtual void v082();
    virtual void v083();
    virtual void v084();
    virtual void v085();
    virtual void v086();
};

class TESObjectWEAP : public TESObjectWEAPBase
{
  public:
    // slot 87 at +0x2b8
    virtual TESObjectWEAPData *GetDefaultInstanceData() const;
    unsigned char pad08[0x258];
    float fSpeed; // 0x260
    unsigned char pad264[0x44];
    unsigned int uiFlagsPad : 22;
    unsigned int bFlag22 : 1; // 0x2a8 bit 22
};

class BGSObjectInstance
{
  public:
    TESObjectWEAP *pObject;
    TESObjectWEAPData *pInstanceData;
};

template <class T> class BGSObjectInstanceT : public BGSObjectInstance
{
};

class VATS
{
  public:
    unsigned char pad00[0x40];
    int iMode;
};
extern VATS *BSTSingletonSDMBase_pinstanceS_VATS;
extern float fWeaponTwoHandedAnimationSpeedMult_uValue_str;
extern float fVATSBoltActionAnimSpeedMult_uValue_str;

class CombatFormulas
{
  public:
    static float CalcWeaponAnimationSpeed(const Actor *apActor, const BGSObjectInstanceT<TESObjectWEAP> &arWeapon,
                                          BGSEquipIndex aEquipIndex);
};

float CombatFormulas::CalcWeaponAnimationSpeed(const Actor *apActor,
                                               const BGSObjectInstanceT<TESObjectWEAP> &arWeapon,
                                               BGSEquipIndex aEquipIndex)
{
    // Q14: Keep the default speed and the computed speed on a single return path.
    float fSpeed = 1.0f;
    if (arWeapon.pObject && apActor)
    {

        const ActorValueInfo *pAV = aEquipIndex.uiIndex ? ActorValue::QInstance().pLEFT_WEAPON_SPEED_MULT
                                                        : ActorValue::QInstance().pWEAPON_SPEED_MULT;
        float fRawMult = apActor->avOwner.GetActorValue(*pAV);
        float fSpeedMult = (fRawMult > 0.0f && fabsf(fRawMult) > 0.001f) ? fRawMult : 1.0f;

        TESObjectWEAPData *pData = arWeapon.pInstanceData
                                       ? arWeapon.pInstanceData
                                       : (arWeapon.pObject ? arWeapon.pObject->GetDefaultInstanceData() : 0);

        if (pData)
        {
            int iType = pData->cAnimType;
            if (iType >= 5 && iType <= 7)
            {
                // Q14: Retain the animation category check inside the ranged type test.
                switch (iType)
                {
                case -1:
                case 0:
                case 1:
                case 2:
                case 3:
                case 4:
                case 5:
                case 6:
                    fSpeedMult *= fWeaponTwoHandedAnimationSpeedMult_uValue_str;
                    break;
                }
            }
        }

        float fWeaponSpeed = arWeapon.pInstanceData ? arWeapon.pInstanceData->fSpeed : arWeapon.pObject->fSpeed;
        float fResult = fWeaponSpeed * fSpeedMult;

        if (apActor == TESObjectREFR::pPlayerRefr)
        {
            bool bFlag = pData ? static_cast<bool>(pData->bFlag22) : static_cast<bool>(arWeapon.pObject->bFlag22);
            if (bFlag && BSTSingletonSDMBase_pinstanceS_VATS->iMode == 1)
            {
                fResult *= fVATSBoltActionAnimSpeedMult_uValue_str;
            }
        }

        fSpeed = fResult;
    }
    return fSpeed;
}
}   // namespace ns_CombatFormulas_CalcWeaponAnimationSpeed

// @f4 0x14065fbe0  shared/formulas/CombatFormulas.cpp:1652
namespace ns_CombatFormulas_CalcResistedPercentage {
// CombatFormulas::CalcResistedPercentage: the share of damage that gets through a resistance. With the actor value's
// resistance curve: a power curve of damage over resistance points, clamped to the curve's range; without one, a
// flat percent per resistance point.

class ActorValueInfo;

namespace
{
    // The resistance curve of an actor value.
    struct ResistanceFactors
    {
        ResistanceFactors() : fDamageFactor(0), fDamageBase(0), fResistanceFactor(0), fResistanceBase(0), fReductionExp(0), fMinDamageReduction(0), fMaxDamageReduction(0) {}

        float fDamageFactor;
        float fDamageBase;
        float fResistanceFactor;
        float fResistanceBase;
        float fReductionExp;
        float fMinDamageReduction;
        float fMaxDamageReduction;
    };
}

bool GetResistanceFactors(const ActorValueInfo& arResistance, ResistanceFactors& arFactors);   // fills the curve, false without one

class CombatFormulas
{
public:
    static float CalcResistedPercentage(const ActorValueInfo& arResistance, float afDamage, float afResistancePoints);
};

// src: PC_PDB_2019 0x14065fbe0
float CombatFormulas::CalcResistedPercentage(const ActorValueInfo& arResistance, float afDamage, float afResistancePoints)
{
    float fResult = 1.0f;
    float fReduction = 0.0f;
    ResistanceFactors factors;
    if (afDamage > 0.0f && GetResistanceFactors(arResistance, factors))
    {
        if (afResistancePoints > 0.0f)
        {
            float fDenominator = factors.fResistanceFactor * afResistancePoints + factors.fResistanceBase;
            if (fDenominator != 0.0f)
                fReduction = powf((factors.fDamageFactor * afDamage + factors.fDamageBase) / fDenominator, factors.fReductionExp);
            if (fReduction >= factors.fMaxDamageReduction)
                fReduction = factors.fMaxDamageReduction;
            if (fReduction > factors.fMinDamageReduction)
                return fReduction;
            return factors.fMinDamageReduction;
        }
    }
    else
    {
        float fResistance = afResistancePoints > 0.0f ? afResistancePoints : 0.0f;
        fResistance *= 0.01f;
        if (fResistance > 1.0f)
            fResistance = 1.0f;
        fResult -= fResistance;
    }
    return fResult;
}
}   // namespace ns_CombatFormulas_CalcResistedPercentage

// @f4 0x1406606a0  shared/formulas/CombatFormulas.cpp:1960
float BSRandom_Float(float, float);

float CombatFormulas_GetRandomBetween(float first, float second)
{
    float low = first < second ? first : second;
    float high = first > second ? first : second;
    if (low != high) {
        return BSRandom_Float(low, high);
    }
    return low;
}

// @f4 0x140660850  shared/formulas/CombatFormulas.cpp:2053
namespace ns_CombatFormulas_GetDeathForce {
template<class T> inline T Max(const T& a,const T& b) {return a > b ? a : b;}
template<class T> inline T Min(const T& a,const T& b) {return a < b ? a : b;}

extern SettingT<GameSettingCollection> fDeathForceDamageMin;
extern SettingT<GameSettingCollection> fDeathForceDamageMax;
extern SettingT<GameSettingCollection> fDeathForceForceMin;
extern SettingT<GameSettingCollection> fDeathForceForceMax;
extern SettingT<GameSettingCollection> fDeathForceRangedDamageMin;
extern SettingT<GameSettingCollection> fDeathForceRangedDamageMax;
extern SettingT<GameSettingCollection> fDeathForceRangedForceMin;
extern SettingT<GameSettingCollection> fDeathForceRangedForceMax;

class CombatFormulas
{
public:
    static float GetDeathForce(float afDamage, bool abRanged);
};

// src: PC_PDB_2019 0x140660850
float CombatFormulas::GetDeathForce(float afDamage, bool abRanged)
{
    float damageMin, damageMax, forceMin, forceMax;
    if (abRanged)
    {
        damageMin = fDeathForceRangedDamageMin.uValue.f;
        damageMax = fDeathForceRangedDamageMax.uValue.f;
        forceMin = fDeathForceRangedForceMin.uValue.f;
        forceMax = fDeathForceRangedForceMax.uValue.f;
    }
    else
    {
        damageMin = fDeathForceDamageMin.uValue.f;
        damageMax = fDeathForceDamageMax.uValue.f;
        forceMin = fDeathForceForceMin.uValue.f;
        forceMax = fDeathForceForceMax.uValue.f;
    }
    float t = (fabsf(afDamage) - damageMin) / (damageMax - damageMin);
    t = Min(1.0f,Max(t,0.0f));
    return (forceMax - forceMin) * t + forceMin;
}
}   // namespace ns_CombatFormulas_GetDeathForce

// @f4 0x1406609c0  shared/formulas/CombatFormulas.cpp:2108
// The actor whose mode can override the roll: its mode at +0x2B0.
struct R09C0Actor {
    char unk000[0x2B0];   // 000
    int32_t mode;         // 2B0
};

// The package whose mode can override the roll: its mode at +0x118.
struct R09C0Package {
    char unk000[0x118];   // 000
    int32_t mode;         // 118
};

// What the roll is for: the actor and, when set, its package.
struct R09C0Context {
    R09C0Actor* actor;        // 00
    R09C0Package* package;    // 08
};

extern int32_t iCombatExplodePartChance_uValue_str;  // the bonus added to the first chance's skill
extern int32_t iCombatDismemberPartChance_uValue_str;  // the bonus added to the second chance

uint32_t BSRandom_UnsignedInt_uint(int32_t range);  // a random number

// src: reasoned name (rolls for two outcomes; the real name is not known yet).
// Rolls 0-99 against the first chance (the flat sum, or the base scaled by skill per cent) and then the second
// chance, both scaled; then lets the package's (or actor's) mode force the outcome (1: second, 2: first, 3: none).
void CombatFormulas_CheckDismemberOrExplode(void* unused, R09C0Context* context, int32_t firstBase, int32_t secondBase, int32_t skill,
                   bool flat, float scale, bool* second, bool* first)
{
    *second = false;
    *first = false;
    const uint32_t roll = BSRandom_UnsignedInt_uint(-1) % 100;
    const int32_t firstChance = flat ? skill + firstBase
                                     : static_cast<int32_t>(static_cast<float>(skill + iCombatExplodePartChance_uValue_str) * (static_cast<float>(firstBase) * 0.01f));
    if (static_cast<float>(static_cast<int32_t>(roll)) < static_cast<float>(firstChance) * scale) {
        *first = true;
    } else if (static_cast<float>(static_cast<int32_t>(roll)) < static_cast<float>(iCombatDismemberPartChance_uValue_str + secondBase) * scale) {
        *second = true;
    }
    if (context->actor && (*first || *second)) {
        const int32_t mode = context->package ? context->package->mode : context->actor->mode;
        switch (mode) {
        case 1:
            *first = false;
            *second = true;
            break;
        case 2:
            *first = true;
            *second = false;
            break;
        case 3:
            *first = false;
            *second = false;
            break;
        }
    }
}

// @f4 0x140660b30  shared/formulas/CombatFormulas.cpp:1114
extern float real_3f800000;

float CombatFormulas_CalcExplosionPowerDistance(float first, float second, float third)
{
    float difference = real_3f800000 - third;
    if (difference < 0.0f)
        return 0.0f;
    return sqrtf(difference) * (second - first) + first;
}

// @f4 0x140660b60  shared/formulas/CombatFormulas.cpp:1129
// Eases from start to end by the square root of the remaining fraction; 0 once past the end.
float CombatFormulas_CalcExplosionDamageDistance(float start, float end, float duration, float elapsed)
{
    float fraction = elapsed / duration;
    if (fraction > 1.0f)
    {
        return 0.0f;
    }
    float remaining = 1.0f - fraction;
    if (remaining < 0.0f)
    {
        return 0.0f;
    }
    return sqrtf(remaining) * (end - start) + start;
}

// @f4 0x140660be0  shared/formulas/CombatFormulas.cpp:2316
namespace ns_CombatFormulas_GetVATSKillCamera {
// src: PC_PDB_2019 0x140660be0

namespace BSRandom { float Float(float minValue, float maxValue); }

template <class T>
inline T Max(T aLeft, T aRight)
{
    return aLeft > aRight ? aLeft : aRight;
}

extern int iKillCamLevelOffset_uValue_str;
extern float fKillCamLevelFactor_uValue_str;
extern float fKillCamLevelBias_uValue_str;
extern float fKillCamLevelMaxBias_uValue_str;
extern float fKillCamBaseOdds_uValue_str;


class CombatFormulas
{
public:
    static bool GetVATSKillCamera(unsigned short aiPlayerLevel, unsigned short aiTargetLevel);
};

bool CombatFormulas::GetVATSKillCamera(unsigned short aiPlayerLevel, unsigned short aiTargetLevel)
{
    float fChance = Max((float)iKillCamLevelOffset_uValue_str, (float)aiPlayerLevel * fKillCamLevelFactor_uValue_str);
    float difference = static_cast<float>(aiPlayerLevel - aiTargetLevel);
    float bonus = fKillCamLevelBias_uValue_str * Max(fChance - difference, 0.0f);
    fChance = fKillCamBaseOdds_uValue_str + (bonus < fKillCamLevelMaxBias_uValue_str ? bonus : fKillCamLevelMaxBias_uValue_str);

    bool bKillCamera = false;
    if (fChance >= BSRandom::Float(0.0f, 1.0f))
        bKillCamera = true;

    return bKillCamera;
}
}   // namespace ns_CombatFormulas_GetVATSKillCamera

// @f4 0x140660cf0  shared/formulas/CombatFormulas.cpp:2360
namespace ns_CombatFormulas_CalcTargetedLimbDamage {
class ActorValueInfo;
class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
namespace BGSInventoryListEvent { class Event; }

// src: PC_PDB_2019 (TESForm; 0x20 bytes)
// src: modding-community layout (the members)
class TESFileArray;
class TESForm
{
public:
    virtual ~TESForm();                 // 00

    TESFileArray* sourceFiles;                  // 08
    unsigned int formFlags;             // 10
    unsigned int formID;                // 14
    unsigned short inGameFormFlags;     // 18
    unsigned char formType;             // 1a
};



// src: PC_PDB_2019 (IAnimationGraphManagerHolder)
class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};


// src: PC_PDB_2019 (ActorValueOwner; the first three virtual slots)
class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();                                                     // 00
    virtual float GetActorValue(const ActorValueInfo& arInfo) const;                // 08
    virtual float GetPermanentActorValue(const ActorValueInfo& arInfo) const;       // 10
};

// src: PC_PDB_2019 (TESObjectREFR: the bases up to ActorValueOwner at 58)
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>,
    public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>,
    public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner
{
};

// src: PC_PDB_2019 (Actor: its TESObjectREFR base is at 0)
class Actor : public TESObjectREFR
{
};

// src: PC_PDB_2019 (ENUM_FORM_ID)
enum ENUM_FORM_ID
{
    ENUM_FORM_ID_DMGT = 0xc
};

// src: PC_PDB_2019 (BGSDamageType)
// src: reasoned layout (the resistance actor value at 20)
class BGSDamageType : public TESForm
{
public:
    ActorValueInfo* pResistance;        // 20
};

// src: PC_PDB_2019 (BGSBodyPart::PART_DATA)
// src: reasoned layout (the resistance actor value at 80, the damage multiplier at 96)
struct PART_DATA
{
    unsigned __int64 unk0;              // 00
    unsigned __int64 pExplosionGenericDebris;              // 08
    unsigned __int64 pExplosion;             // 10
    unsigned __int64 unk18;             // 18
    unsigned __int64 pDismemberGenericDebris;             // 20
    unsigned __int64 pDismemberExplosion;             // 28
    unsigned __int64 unk30;             // 30
    unsigned __int64 pOnCrippleGenericDebris;             // 38
    unsigned __int64 pOnCrippleExplosion;             // 40
    unsigned __int64 unk48;             // 48
    unsigned __int64 unk50;             // 50
    unsigned __int64 unk58;             // 58
    unsigned __int64 unk60;             // 60
    unsigned __int64 pDismemberImpactDataSet;             // 68
    unsigned __int64 pExplosionImpactDataSet;             // 70
    unsigned __int64 pOnCrippleImpactDataSet;             // 78
    ActorValueInfo* pActorValue;        // 80
    unsigned __int64 pArtObject;             // 88
    unsigned int fExplosionSpecialDebrisScale;                 // 90
    unsigned short unk94;               // 94
    unsigned char ucDamageMult;         // 96
};

// src: PC_PDB_2019 (BGSBodyPart; 0x150 bytes)
// src: reasoned layout (the members before Data are not used here)
class BGSBodyPart
{
public:
    unsigned __int64 NodeName_pData;              // 00  NodeName
    unsigned __int64 TargetName_pData;              // 08  TargetName
    unsigned __int64 HitReactionVariablePrefix_pData;             // 10  HitReactionVariablePrefix
    unsigned __int64 RuntimeHitReactionData_ChainStart_pData;             // 18  RuntimeHitReactionData
    unsigned __int64 RuntimeHitReactionData_ChainEnd_pData;             // 20
    unsigned __int64 RuntimeHitReactionData_VariableX_pData;             // 28
    unsigned __int64 RuntimeHitReactionData_VariableY_pData;             // 30
    unsigned __int64 RuntimeHitReactionData_VariableZ_pData;             // 38
    unsigned __int64 PartName_StringData_pData;             // 40  PartName
    unsigned __int64 GoreObjectName_pData;             // 48  GoreObjectName
    unsigned __int64 unk50;             // 50  ExplosionSpecialDebris
    unsigned __int64 ExplosionSpecialDebris_cModel_pData;             // 58
    unsigned __int64 ExplosionSpecialDebris_pTexturesA;             // 60
    unsigned __int64 ExplosionSpecialDebris_pMaterialsA;             // 68
    unsigned __int64 ExplosionSpecialDebris_pAddonsA;             // 70
    unsigned __int64 unk78;             // 78
    PART_DATA Data;                     // 80
};

// src: PC_PDB_2019 (BGSTypedFormValuePair)
class BGSTypedFormValuePair
{
public:
    // src: PC_PDB_2019 (BGSTypedFormValuePair::SharedVal)
    union SharedVal
    {
        unsigned int i;
        float f;
    };
};

// src: PC_PDB_2019 (BSTTuple<T1,T2>)
template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

// src: PC_PDB_2019 (BSTArray<T,Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef T* iterator;
    iterator begin() { return size == 0 ? 0 : static_cast<T*>(data); }
    iterator end() { return size == 0 ? 0 : static_cast<T*>(data) + size; }
};

// src: PC_PDB_2019 (ActorValue: the actor value table)
// src: reasoned layout (the two entries used here)
class ActorValue
{
public:
    unsigned __int64 pABSORB_CHANCE;              // 00
    unsigned __int64 pACTION_POINTS;              // 08
    unsigned __int64 pAGGRESSION;             // 10
    unsigned __int64 pAGILITY;             // 18
    unsigned __int64 pAIM_STABILITY;             // 20
    unsigned __int64 pALCHEMY;             // 28
    unsigned __int64 pANIMATION_MULT;             // 30
    unsigned __int64 pARMOR_PERKS;             // 38
    unsigned __int64 pASSISTANCE;             // 40
    unsigned __int64 pATTACK_DAMAGE_MULT;             // 48
    unsigned __int64 pBLINDNESS;             // 50
    unsigned __int64 pBLOCK;             // 58
    unsigned __int64 pBLOODY_MESS;             // 60
    unsigned __int64 pBOW_SPEED_BONUS;             // 68
    unsigned __int64 pBOW_STAGGER_BONUS;             // 70
    unsigned __int64 pBRAIN_CONDITION;             // 78
    unsigned __int64 pCARRY_WEIGHT;             // 80
    unsigned __int64 pCHARISMA;             // 88
    unsigned __int64 pCOMBAT_HEALTH_REGEN_MULT;             // 90
    unsigned __int64 pCONFIDENCE;             // 98
    unsigned __int64 pCRITICAL_CHANCE;             // a0
    ActorValueInfo* pDamageResist;      // a8
    unsigned __int64 pDEAFNESS;             // b0
    unsigned __int64 pENCHANTING;             // b8
    unsigned __int64 pENDURANCE;             // c0
    unsigned __int64 pENDURANCE_CONDITION;             // c8
    unsigned __int64 pEXPERIENCE;             // d0
    ActorValueInfo* pEnduranceCondition;    // d8
};


namespace ActorUtils
{
    // src: PC_PDB_2019 0x140ca6300
    float GetEquippedArmorDamageResistance(Actor& arActor, const ActorValueInfo* apResistance);
}

// src: PC_PDB_2019 (the calcLimbDamage lambda of CalcTargetedLimbDamage: it captures farmorResist and arTarget by
// reference). Its call operator is kept out of line at 0x140662580; a lambda here would get another name.
struct CalcLimbDamageLambda
{
    float& rfArmorResist;
    Actor& rTarget;

    // src: PC_PDB_2019 0x140662580 (the lambda's operator())
    float CombatFormulas_lambda_a0c20160_operator_call(float afDamage, const ActorValueInfo* apResistance) const;
};

// src: reasoned name (the player character)
extern Actor* TESObjectREFR_pPlayerRefr;
// src: reasoned names (float constants and settings used by the formula)
extern const float real_3c23d70a;
extern const float real_3f800000;
extern const float real_42c80000;
extern float fCombatPlayerLimbDamageMult_uValue_str;

// src: PC_PDB_2019 (CombatFormulas)
class CombatFormulas
{
public:
    static float CalcTargetedLimbDamage(Actor& arTarget, const BGSBodyPart& arBodyPart, float afPhysicalDamage,
        BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>* apDamageTypes);
};

// src: PC_PDB_2019 0x140660cf0
float CombatFormulas::CalcTargetedLimbDamage(Actor& arTarget, const BGSBodyPart& arBodyPart, float afPhysicalDamage,
    BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>* apDamageTypes)
{
    float farmorResist = ActorUtils::GetEquippedArmorDamageResistance(arTarget, arBodyPart.Data.pActorValue);
    CalcLimbDamageLambda calcLimbDamage = { farmorResist, arTarget };

    float fDamage = calcLimbDamage.CombatFormulas_lambda_a0c20160_operator_call(afPhysicalDamage, BSTSingletonImplicit<ActorValue>::QInstance().pDamageResist);
    if (apDamageTypes) {
        for (BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>& rEntry : *apDamageTypes) {
            BGSTypedFormValuePair::SharedVal value = rEntry.second;
            TESForm* pForm = rEntry.first;
            if (pForm && pForm->formType == ENUM_FORM_ID_DMGT) {
                const ActorValueInfo* pResistance = static_cast<BGSDamageType*>(pForm)->pResistance;
                fDamage += pResistance ? calcLimbDamage.CombatFormulas_lambda_a0c20160_operator_call(value.f, pResistance) : value.f;
            }
        }
    }

    ActorValue& rActorValues = BSTSingletonImplicit<ActorValue>::QInstance();
    float fCondition = arTarget.GetPermanentActorValue(*rActorValues.pEnduranceCondition);
    float fLimbHealth = static_cast<float>(arBodyPart.Data.ucDamageMult) * fCondition * real_3c23d70a;

    float fResult = fDamage;
    if (fLimbHealth == 0.0f) {
        fResult = 0.0f;
    } else {
        fResult /= fLimbHealth;
        if (fResult > real_3f800000)
            fResult = real_3f800000;
        else if (fResult < 0.0f)
            fResult = 0.0f;
    }

    fResult *= real_42c80000;
    if (&arTarget == TESObjectREFR_pPlayerRefr)
        fResult *= fCombatPlayerLimbDamageMult_uValue_str;
    return fResult;
}
}   // namespace ns_CombatFormulas_CalcTargetedLimbDamage

// @f4 0x140661ac0  shared/formulas/CombatFormulas.cpp:2621
namespace ns_CombatFormulas_CalcWeaponRangeDamageMult {
extern "C" const float real_3f800000;

// src: PC_PDB_2019 0x140661ac0
class TESObjectWEAP {
public:
    char pad268[0x268];
    float fRangeMin;
    float fRangeMax;
    char pad270[8];
    float fRangeBase;
};
struct WeaponInstanceData {
    char padD0[0xd0];
    float fRangeMin;
    float fRangeMax;
    char padD8[8];
    float fRangeBase;
};
class BGSObjectInstance {
public:
    TESObjectWEAP* object;
    WeaponInstanceData* instanceData;
};
template <class T>
class BGSObjectInstanceT : public BGSObjectInstance {
};
struct BGSEntryPoint {
    enum ENTRY_POINT { kWeaponRange = 0x8d };
    static bool HandleEntryPoint(ENTRY_POINT, Actor*, ...);
};
class CombatFormulas {
public:
    static float CalcWeaponRangeDamageMult(
        Actor* apShooter,
        BGSObjectInstanceT<TESObjectWEAP> const& arWeapon,
        float afDistance);
};

float CombatFormulas::CalcWeaponRangeDamageMult(
    Actor* apShooter,
    BGSObjectInstanceT<TESObjectWEAP> const& arWeapon,
    float afDistance)
{
    float one = real_3f800000;
    float base = 0.0f;
    float factor = one;
    if (arWeapon.object) {
        if (arWeapon.instanceData)
            base = arWeapon.instanceData->fRangeBase;
        else
            base = arWeapon.object->fRangeBase;

        float entry = one;
        if (apShooter)
            BGSEntryPoint::HandleEntryPoint(
                BGSEntryPoint::kWeaponRange, apShooter, &arWeapon, &entry);

        float low = arWeapon.instanceData
            ? arWeapon.instanceData->fRangeMin : arWeapon.object->fRangeMin;
        low *= entry;
        float high = arWeapon.instanceData
            ? arWeapon.instanceData->fRangeMax : arWeapon.object->fRangeMax;
        high *= entry;

        if (afDistance <= low)
            factor = one;
        else if (afDistance >= high)
            factor = 0.0f;
        else if (high == low)
            factor = one;
        else
            factor = (high - afDistance) / (high - low);
    }
    return (one - base) * factor + base;
}
}   // namespace ns_CombatFormulas_CalcWeaponRangeDamageMult

// @f4 0x140662580  shared/formulas/CombatFormulas.cpp:2365
namespace ns_CombatFormulas_lambda_a0c20160_operator_call {
class ActorValueInfo;

class ActorValueOwner
{
public:
	virtual ~ActorValueOwner();
	virtual float GetActorValue(const ActorValueInfo& arInfo);
};

// Stand-in for the bases of TESObjectREFR that precede its ActorValueOwner.
class TESObjectREFR
{
public:
	char pad00[0x58];
	ActorValueOwner actorValueOwner;
};

extern const float real_3f800000; // 1.0f

// Combat formula tuning values (initialised data; names unknown).
extern float fLimbArmorFactor_uValue_str; // resistance scale (1.0)
extern float fLimbArmorBase_uValue_str; // resistance offset (0.0)
extern float fLimbDamageFactor_uValue_str; // damage scale (0.25)
extern float fLimbDamageBase_uValue_str; // damage offset (0.0)
extern float fLimbArmorDmgReductionExp_uValue_str; // exponent (0.5)
extern float fLimbMinDamageReduction_uValue_str; // maximum reduction (0.01 -> at most 99% of the damage is kept)
extern float fLimbMaxDamageReduction_uValue_str; // minimum reduction (0.85 -> at least 15% of the damage is kept)

// The resistance lambda from CombatFormulas.cpp; its closure type cannot be named, so the captures are modelled here
// and the call operator is named by placeholder.
struct CombatFormulasResistanceLambda
{
	const float& rfResistanceBonus;
	TESObjectREFR* pTarget;

	float CombatFormulas_lambda_a0c20160_operator_call(float afPreResistDamage, const ActorValueInfo& arResistanceActorValue) const;
};

// src: PC_PDB_2019 0x140662580 (lambda operator() in CombatFormulas.cpp)
float CombatFormulasResistanceLambda::CombatFormulas_lambda_a0c20160_operator_call(float afPreResistDamage, const ActorValueInfo& arResistanceActorValue) const
{
	const float fScale = fLimbArmorFactor_uValue_str;
	const float fOffset = fLimbArmorBase_uValue_str;
	float fResult = afPreResistDamage;
	const float fResistance = (pTarget->actorValueOwner.GetActorValue(arResistanceActorValue) + rfResistanceBonus) * fScale + fOffset;
	if (fResistance > 0.0f)
	{
		float fMult = powf((fLimbDamageFactor_uValue_str * afPreResistDamage + fLimbDamageBase_uValue_str) / fResistance, fLimbArmorDmgReductionExp_uValue_str);
		const float fMax = real_3f800000 - fLimbMinDamageReduction_uValue_str;
		const float fMin = real_3f800000 - fLimbMaxDamageReduction_uValue_str;
		if (fMult > fMax)
			fMult = fMax;
		else if (fMult < fMin)
			fMult = fMin;
		fResult = fMult * afPreResistDamage;
	}
	return fResult;
}
}   // namespace ns_CombatFormulas_lambda_a0c20160_operator_call
