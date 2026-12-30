#include "f4_common.h"
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include "Actor.h"
#include "shared/BSTArrayIterator.h"
#include "BSTSingletonImplicit.h"

void BSTArrayBase_ctor(BSTArrayBase* apArray);
void BSTArrayBase_dtor(BSTArrayBase* apArray);

class ActorValueInfo;


template <class T, class A> inline BSTArrayIterator<T> begin(BSTArray<T, A>& arArray)
{
    return BSTArrayIterator<T>(arArray.size == 0 ? 0 : static_cast<T*>(arArray.data));
}
template <class T, class A> inline BSTArrayIterator<T> end(BSTArray<T, A>& arArray)
{
    return BSTArrayIterator<T>(arArray.size == 0 ? 0 : static_cast<T*>(arArray.data) + arArray.size);
}

// src: PC_PDB_2019 (BSScrapArray)
template <class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    BSScrapArray() { BSTArrayBase_ctor(this); }
    ~BSScrapArray()
    {
        if (this->data)
        {
            this->Deallocate();
            this->size = 0;
        }
        BSTArrayBase_dtor(this);
    }

    void SetSize(uint32_t auiSize)
    {
        if (auiSize && auiSize != this->size && auiSize > this->capacity)
        {
            bool bAllocated = this->capacity == 0 ? this->Allocate(auiSize, sizeof(T)) : this->Reallocate(auiSize, this->size, 0, 0, sizeof(T));
            if (!bAllocated)
                return;
        }
        this->size = auiSize;
    }

    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
};

// src: PC_PDB_2019 (ActorValue)
class ActorValue
{
public:
    enum AVType
    {
        AVTYPE_CONDITION = 5
    };

    static unsigned int GetAVTypeCount(AVType aeType);
    template <class F> static void ForEachActorValue(const F& arFunctor, AVType aeType);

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
    ActorValueInfo* pREFLECT_DAMAGE;
    ActorValueInfo* pRESTORE_CONDITION_RATE;
    ActorValueInfo* pRIGHT_ATTACK_CONDITION;
    ActorValueInfo* pRIGHT_ITEM_CHARGE;
    ActorValueInfo* pRIGHT_MOBILITY_CONDITION;
    ActorValueInfo* pROTATION_SPEED_CONDITION;
    ActorValueInfo* pSHIELD_PERKS;
    ActorValueInfo* pSHOUT_RECOVERY_MULT;
    ActorValueInfo* pSNEAK;
    ActorValueInfo* pSPEECHCRAFT;
    ActorValueInfo* pSPEED_MULT;
    ActorValueInfo* pSTAMINA;
    ActorValueInfo* pSTRENGTH;
    ActorValueInfo* pSUSPICIOUS;
    ActorValueInfo* pTELEKINESIS;
    ActorValueInfo* pUNARMED_DAMAGE;
    ActorValueInfo* pVANS_PERK;
    ActorValueInfo* pWARD_POWER;
    ActorValueInfo* pWAITING_FOR_PLAYER;
    ActorValueInfo* pWATER_BREATHING;
    ActorValueInfo* pWATER_WALKING;
    ActorValueInfo* pWEAPON_SPEED_MULT;
    ActorValueInfo* pWEAP_RELOAD_SPEED_MULT;
    ActorValueInfo* pRESTORE_HEALTH_RATE;
    ActorValueInfo* pRESTORE_AP_RATE;
    ActorValueInfo* pAP_RATE_MULT;
    ActorValueInfo* pRESTORE_RADS_RATE;
    ActorValueInfo* pRADS_RATE_MULT;
    ActorValueInfo* pRESTORE_FATIGUE_RATE;
    ActorValueInfo* pFATIGUE_RATE_MULT;
    ActorValueInfo* pCONDITION_RATE_MULT;
    ActorValueInfo* pFIRE_RESISTANCE;
    ActorValueInfo* pELECTRICAL_RESISTANCE;
    ActorValueInfo* pFROST_RESISTANCE;
    ActorValueInfo* pMAGIC_RESISTANCE;
    ActorValueInfo* pRAD_INGESTION_RESISTANCE;
    ActorValueInfo* pRAD_EXPOSURE_RESISTANCE;
    ActorValueInfo* pENERGY;
    ActorValueInfo* pENERGY_RESISTANCE;
    ActorValueInfo* pPARALYSIS;
    ActorValueInfo* pATTACK_CONDITION_ALT1;
    ActorValueInfo* pATTACK_CONDITION_ALT2;
    ActorValueInfo* pATTACK_CONDITION_ALT3;
    ActorValueInfo* pPOWER_GENERATED;
    ActorValueInfo* pPOWER_RADIATION;
    ActorValueInfo* pPOWER_REQUIRED;
    ActorValueInfo* pRESOURCE_FOOD;
    ActorValueInfo* pRESOURCE_WATER;
    ActorValueInfo* pRESOURCE_SAFETY;
    ActorValueInfo* pRESOURCE_BED;
    ActorValueInfo* pRESOURCE_HAPPINESS;
    ActorValueInfo* pRESOURCE_ARTILLERY;
    ActorValueInfo* pWORKSHOP_ITEM_OVERLAP;
    ActorValueInfo* pWORKSHOP_ITEM_CLAMP_DIRECTION;
    ActorValueInfo* pWORKSHOP_ITEM_Z_OFFSET;
    ActorValueInfo* pWORKSHOP_PLAYER_OWNED;
    ActorValueInfo* pWORKSHOP_ACTOR_WOUNDED;
    ActorValueInfo* pWORKSHOP_STACKABLE_ITEM;
    ActorValueInfo* pWORKSHOP_SNAP_POINT_RADIUS;
    ActorValueInfo* pWORKSHOP_ANYTHING_IS_GROUND;
    ActorValueInfo* pWORKSHOP_MAX_TRIANGLES;
    ActorValueInfo* pWORKSHOP_MAX_DRAWS;
    ActorValueInfo* pWORKSHOP_CURRENT_TRIANGLES;
    ActorValueInfo* pWORKSHOP_CURRENT_DRAWS;
    ActorValueInfo* pWORKSHOP_IGNORE_SIMPLE_INTERSECTIONS;
    ActorValueInfo* pWORKSHOP_ALLOW_UNSUPPORTED_STACKING;
    ActorValueInfo* pWORKSHOP_SNAP_TRANSMITS_POWER;
    ActorValueInfo* pWORKSHOP_POWER_CONNECTION;
    ActorValueInfo* pLOGIC_OPERATION;
    ActorValueInfo* pLOGIC_OUTPUT;
    ActorValueInfo* pIGNORE_PLAYER_WHILE_FRENZIED;
    void* kHardcodedActorValuesA_pBuffer;
    void* unk428;
    void* unk430;
    BSTArray<ActorValueInfo*, BSTArrayHeapAllocator> ConditionActorValuesA;
};


// ActorValueOwner's virtual functions up to ModActorValue.  src: vtable of ActorValueOwner
class ActorValueOwnerInterface
{
public:
    virtual ~ActorValueOwnerInterface();
    virtual float GetActorValue(const ActorValueInfo& arInfo) const;
    virtual void Unk010();
    virtual void Unk018();
    virtual void SetBaseActorValue(const ActorValueInfo& arInfo, float afValue);
    virtual void ModBaseActorValue(const ActorValueInfo& arInfo, float afDelta);
    virtual void ModActorValue(ACTOR_VALUE_MODIFIER aeModifier, const ActorValueInfo& arInfo, float afDelta);
};

// A reference seen with the actor value owner part above, for the slot the shared header leaves unnamed.
class ActorValueOwnerReference : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwnerInterface
{
};

extern void* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
void TESDataHandler_ForEachFormOfType_lambda_8d7b9fb9(void* apMap, unsigned int auiKey, void* apFunctor);

// Wraps the caller's functor for the actor value map walk.
template <class F> struct ActorValueOfTypeFunctor
{
    ActorValue::AVType* peType;
    const F* pFunctor;
};

// src: PC_PDB_2019 (ActorValue::ForEachActorValue)
template <class F> void ActorValue::ForEachActorValue(const F& arFunctor, AVType aeType)
{
    if (aeType == AVTYPE_CONDITION)
    {
        for (ActorValueInfo* pInfo : BSTSingletonImplicit<ActorValue>::QInstance().ConditionActorValuesA)
        {
            if (pInfo)
                arFunctor(*pInfo);
        }
    }
    else
    {
        ActorValueOfTypeFunctor<F> kFunctor = { &aeType, &arFunctor };
        TESDataHandler_ForEachFormOfType_lambda_8d7b9fb9(BSTSingletonSDMBase_pinstanceS_TESDataHandler, 0x62, &kFunctor);
    }
}

// Second pass: breaks again the condition values that were at zero.
struct RestoreConditionFunctor
{
    BSScrapArray<float>& rValues;
    uint32_t& ri;
    Actor& rActor;

    void operator()(const ActorValueInfo& arInfo) const
    {
        if (!(rValues[ri] > 0.0f))
            rActor.ModActorValue(ACTOR_VALUE_MODIFIER(2), arInfo, rValues[ri] - 1.0f);
        ++ri;
    }
};

namespace
{
// src: PC_PDB_2019 0x1409d48b0
void RedoUndoLimbCrippledEffects(Actor& arActor, bool abRedo)
{
    BSScrapArray<float> fPreModifiedConditionValues;
    fPreModifiedConditionValues.SetSize(ActorValue::GetAVTypeCount(ActorValue::AVTYPE_CONDITION));
    uint32_t i = 0;
    for (ActorValueInfo* pInfo : BSTSingletonImplicit<ActorValue>::QInstance().ConditionActorValuesA)
    {
        if (pInfo)
        {
            float fValue = arActor.GetActorValue(*pInfo);
            fPreModifiedConditionValues[i] = fValue;
            if (!(fPreModifiedConditionValues[i] > 0.0f))
                arActor.ModActorValue(ACTOR_VALUE_MODIFIER(2), *pInfo, 1.0f - fPreModifiedConditionValues[i]);
            ++i;
        }
    }
    if (abRedo)
    {
        const ActorValueInfo& rIgnoreCrippledLimbs = *BSTSingletonImplicit<ActorValue>::QInstance().pIGNORE_CRIPPLED_LIMBS;
        arActor.SetActorValue(rIgnoreCrippledLimbs, 0.0f);
    }
    else
    {
        const ActorValueInfo& rIgnoreCrippledLimbs = *BSTSingletonImplicit<ActorValue>::QInstance().pIGNORE_CRIPPLED_LIMBS;
        arActor.SetActorValue(rIgnoreCrippledLimbs, 1.0f);
    }
    i = 0;
    RestoreConditionFunctor kRestore = { fPreModifiedConditionValues, i, arActor };
    ActorValue::ForEachActorValue(kRestore, ActorValue::AVTYPE_CONDITION);
}
}
