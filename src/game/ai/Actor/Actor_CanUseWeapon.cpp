#include "f4_common.h"
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#include "BSScrapArray.h"
#include "BSIntrusiveRefCounted.h"
#include "TESObjectREFR.h"
#include "Actor.h"
#include "BSTArray_inst.h"
#include "types/BGSKeywordForm.h"
#include "types/TBO_InstanceData.h"


template<> class BSTArray<const IKeywordFormBase*, BSScrapArrayAllocator> : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    template<class U> unsigned int Add(U arItem);
    ~BSTArray()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
};
template<class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {};

class BGSAnimationSubGraphDataSingleton
{
public:
    enum Role { SGR_NONE = 0, SGR_WEAPON = 1 };
    bool HasSubgraphData(unsigned int auiRaceFormID, const Role& arRole, const IKeywordFormBase& arActorKeywords, const BSScrapArray<const IKeywordFormBase*>& arExtraKeywords, bool abFirstPerson);
    bool HasSubgraphData(unsigned int auiRaceFormID, const Role& arRole, bool abFirstPerson);
};
extern "C" BGSAnimationSubGraphDataSingleton* BSTSingletonSDMBase_pinstanceS_BGSAnimationSubGraphDataSingleton;

#include <stddef.h>

enum WEAPON_TYPE { WEAPON_TYPE_GRENADE = 10, WEAPON_TYPE_MINE = 11 };

// Only fields used in this routine are described below. The flag names are inferred.
class TESRace : public TESForm
{
public:
    unsigned int QFlags() const { return flags; }
    bool QCanUseWeaponType(WEAPON_TYPE aeType) const;

    unsigned char unknown020[0x1d8 - sizeof(TESForm)];
    unsigned int flags;
};

struct WeaponFlags
{
    unsigned int bNotPlayable : 1;
    unsigned int uiOtherFlags : 19;
    unsigned int bCantDrop : 1;
};


class WeaponInstanceData : public TBO_InstanceData
{
public:
    const WeaponFlags& QFlags() const { return flags; }

    unsigned char unknown010[0x110 - sizeof(TBO_InstanceData)];
    WeaponFlags flags;
};


class TESObjectWEAP
{
public:
    const WeaponFlags& QFlags() const { return flags; }
    signed char QWeaponType() const { return weaponType; }

    unsigned char unknown000[0x150];
    BGSKeywordForm keywords;
    unsigned char afterKeywords[0x2a8 - 0x150 - sizeof(BGSKeywordForm)];
    WeaponFlags flags;
    unsigned char afterFlags[0x2cf - 0x2a8 - sizeof(WeaponFlags)];
    signed char weaponType;
};

static_assert(offsetof(WeaponInstanceData, flags) == 0x110, "instance flags");
static_assert(offsetof(TESObjectWEAP, keywords) == 0x150, "weapon keyword form");
static_assert(offsetof(TESObjectWEAP, flags) == 0x2a8, "base flags");
static_assert(offsetof(TESObjectWEAP, weaponType) == 0x2cf, "weapon type");
static_assert(offsetof(TESRace, flags) == 0x1d8, "race flags");

class BGSObjectInstance
{
public:
    TESObjectWEAP* pObject;
    WeaponInstanceData* pInstanceData;
    ~BGSObjectInstance()
    {
        TBO_InstanceData* pData = pInstanceData;
        if (pData && pData->DecRef() == 0)
            delete pData;
    }
    bool operator==(const BGSObjectInstance& arRhs) const
    {
        return pObject == arRhs.pObject && pInstanceData == arRhs.pInstanceData;
    }
};

template<class T> class BGSObjectInstanceT : public BGSObjectInstance
{
public:
    enum Flag { NOT_PLAYABLE = 0, CANNOT_DROP = 20 };

    bool IsFlagSet(Flag aeFlag) const
    {
        if (aeFlag == NOT_PLAYABLE)
            return pInstanceData ? pInstanceData->QFlags().bNotPlayable : pObject->QFlags().bNotPlayable;
        return pInstanceData ? pInstanceData->QFlags().bCantDrop : pObject->QFlags().bCantDrop;
    }

    // The same test with the instance data read once into a local.
    bool IsInstanceFlagSet(Flag aeFlag) const
    {
        const WeaponInstanceData* pData = pInstanceData;
        if (aeFlag == NOT_PLAYABLE) {
            if (pData)
                return pData->QFlags().bNotPlayable;
            return pObject->QFlags().bNotPlayable;
        }
        if (pData)
            return pData->QFlags().bCantDrop;
        return pObject->QFlags().bCantDrop;
    }
};

// The shared Actor declaration does not yet include these two methods.
// This view adds no data. Actor_GetUnarmedWeapon is Actor::GetUnarmedWeapon.
class ActorWithWeapon : public Actor
{
public:
    BGSObjectInstanceT<TESObjectWEAP> Actor_GetUnarmedWeapon() const;
    bool CanUseWeapon(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, bool abInInventory) const;
    __forceinline void CanUseImpl(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, bool abInInventory, bool& arResult) const;
};

static_assert(sizeof(Actor) == 0x490, "actor size");
static_assert(offsetof(Actor, pRace) == 0x418, "actor race");
static_assert(sizeof(ActorWithWeapon) == sizeof(Actor), "actor view");
static_assert(sizeof(BGSObjectInstanceT<TESObjectWEAP>) == 16, "instance size");

// fakematch: void-shaped helper (result through a reference) for the register choice; a reconstruction, not a named game function.
__forceinline void ActorWithWeapon::CanUseImpl(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, bool abInInventory, bool& arResult) const
{
    typedef BGSObjectInstanceT<TESObjectWEAP> WeaponInstance;
    if (arWeapon.pObject && !arWeapon.IsFlagSet(WeaponInstance::NOT_PLAYABLE)
        && (abInInventory || !arWeapon.IsInstanceFlagSet(WeaponInstance::CANNOT_DROP))
        && (arWeapon.IsInstanceFlagSet(WeaponInstance::CANNOT_DROP) || (unsigned char)((pRace->QFlags() >> 22) & 1) == 0)) {
        bool bCanUse = pRace->QCanUseWeaponType((WEAPON_TYPE)arWeapon.pObject->QWeaponType())
            || (Actor_GetUnarmedWeapon() == arWeapon);
        if (bCanUse) {
            if ((unsigned char)(arWeapon.pObject->QWeaponType() - WEAPON_TYPE_GRENADE) <= 1)
            {
                arResult = true;
                return;
            }

            BSScrapArray<const IKeywordFormBase*> keywordBaseArray;
            keywordBaseArray.Add(arWeapon.pObject->keywords.GetInstanceKeywordData(arWeapon.pInstanceData));

            BGSAnimationSubGraphDataSingleton::Role eRole = BGSAnimationSubGraphDataSingleton::SGR_WEAPON;
            // Q14: The fallback call takes a distinct role temporary.
            BGSAnimationSubGraphDataSingleton::Role eFallbackRole;
            bool bHasSubgraph = BSTSingletonSDMBase_pinstanceS_BGSAnimationSubGraphDataSingleton->HasSubgraphData(pRace->iFormID, eRole, (*this), keywordBaseArray, false)
                || !BSTSingletonSDMBase_pinstanceS_BGSAnimationSubGraphDataSingleton->HasSubgraphData(pRace->iFormID, (eFallbackRole = BGSAnimationSubGraphDataSingleton::SGR_WEAPON, eFallbackRole), false);
            arResult = bHasSubgraph;
            return;
        }
    }
}

// src: PC_PDB_2019 0x140d8eb70
bool ActorWithWeapon::CanUseWeapon(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, bool abInInventory) const
{
    bool bResult = false;
    CanUseImpl(arWeapon, abInInventory, bResult);
    return bResult;
}
