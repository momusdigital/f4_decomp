// Functions of shared/tesforms/character/TESActorBase in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include "types/TESPackage.h"
#include "types/TESAIForm.h"
#include "types/TESFullName.h"
#include "ActorValueOwner.h"
#include "types/DestructibleObjectData.h"
#include "types/BGSDestructibleObjectForm.h"
#include "types/BGSSkinForm.h"
#include "types/BGSKeywordForm.h"
#include "types/BGSAttackDataMap.h"
#include "types/BGSAttackDataForm.h"
#include "types/PerkRankData.h"
#include "types/BGSPerkRankArray.h"
#include "types/BGSPropertySheet.h"

// @f4 0x1405a26e0  shared/tesforms/character/TESActorBase.cpp:101
class ActorValueInfo;

// The actor value singleton: one ActorValueInfo pointer per hard-coded actor value.
class ActorValue
{
public:
    ActorValueInfo* pVTable;
    ActorValueInfo* pUnused08;
    ActorValueInfo* pAggression;            // 0x10
    ActorValueInfo* pPrecedingAssistance[5];
    ActorValueInfo* pAssistance;            // 0x40
    ActorValueInfo* pPrecedingConfidence[10];
    ActorValueInfo* pConfidence;            // 0x98
    ActorValueInfo* pPrecedingMorality[23];
    ActorValueInfo* pMorality;              // 0x158
    ActorValueInfo* pPrecedingEnergy[54];
    ActorValueInfo* pEnergy;                // 0x310
};

// BSTSingletonImplicit<ActorValue>::QInstance
ActorValue& BSTSingletonImplicit_ActorValue_QInstance();





class TESObjectARMO;





class TESActorBase :
    public TESAIForm,
    public TESFullName,
    public ActorValueOwner,
    public BGSDestructibleObjectForm,
    public BGSSkinForm,
    public BGSKeywordForm,
    public BGSAttackDataForm,
    public BGSPerkRankArray,
    public BGSPropertySheet
{
public:
    virtual void SetBaseActorValue(const ActorValueInfo& arInfo, float afValue);
};

// src: PC_PDB_2019 0x1405a26e0
void TESActorBase::SetBaseActorValue(const ActorValueInfo& arInfo, float afValue)
{
    if (&arInfo == BSTSingletonImplicit_ActorValue_QInstance().pAggression)
    {
        SetAggression(static_cast<uint8_t>(afValue), true);
    }
    else if (&arInfo == BSTSingletonImplicit_ActorValue_QInstance().pAssistance)
    {
        SetAssistance(static_cast<uint8_t>(afValue));
    }
    else if (&arInfo == BSTSingletonImplicit_ActorValue_QInstance().pConfidence)
    {
        SetConfidence(static_cast<uint8_t>(afValue), true);
    }
    else if (&arInfo == BSTSingletonImplicit_ActorValue_QInstance().pEnergy)
    {
        SetEnergy(static_cast<uint8_t>(afValue), true);
    }
    else if (&arInfo == BSTSingletonImplicit_ActorValue_QInstance().pMorality)
    {
        SetMorality(static_cast<uint8_t>(afValue), true);
    }
    else
    {
        BGSPropertySheet::SetPropertyValue(arInfo, floorf(afValue));
    }
}
