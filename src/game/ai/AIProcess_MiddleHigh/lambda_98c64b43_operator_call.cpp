#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSFixedString.h"
#include "Actor.h"
#include "shared/TESObjectWEAP.h"
#include "shared/BSTArrayIterator.h"
#include "shared/BGSEquipIndex.h"
#include "shared/BGSObjectInstanceT.h"
#include "types/BGSEquipSlot.h"
#include "types/EquippedItemData.h"

namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}


// src: PC_PDB_2019 (NiAVObject; only the flags and the app-culled setter are used here)
class NiAVObject
{
public:
    virtual void Unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk03();
    virtual void Unk04();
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
    virtual void SetAppCulled(bool abAppCulled);   // slot 45 (+0x168), NiAVObject::SetAppCulled 0x141ba3d30

    bool GetAppCulled() const { return (uiFlags & 1) != 0; }   // src: reasoned (flag bit 0, the one SetAppCulled sets)

    void* unk008[32];        // 0x008-0x107, not read here
    unsigned __int64 uiFlags;   // 0x108
};


// BSTArray over the scrap allocator (BSTArray_inst.h defines the generic class without members)
template <class T>
class BSTArray<T, BSScrapArrayAllocator> : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;
    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(data) + size); }
};

// src: PC_PDB_2019 (BSScrapArray<T> : BSTArray<T, BSScrapArrayAllocator>)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};



class EquippedItem   // src: PDB 1.10.155
{
public:
    BGSObjectInstanceT<TESObjectWEAP> item;   // 0x00
    BGSEquipSlot* pEquipSlot;                         // 0x10
    BGSEquipIndex equipIndex;                 // 0x18
    EquippedItemData* spData;                             // 0x20
};

namespace ActorUtils
{
const BSFixedString& GetWeaponBoneName(const TESRace& arRace, BGSEquipIndex aEquipIndex);
}

class BSUtilities
{
public:
    static NiAVObject* GetObjectByName(NiAVObject* apRoot, const BSFixedString& arName, bool abA, bool abB);
};

// src: PC_PDB_2019 (<lambda_98c64b435ef062dc6877ba5f1b28b06c>, AIProcess_MiddleHigh.cpp: shows or hides the weapon bone in each root)
struct lambda_98c64b435ef062dc6877ba5f1b28b06c
{
    BSScrapArray<NiAVObject*>& rRoots;   // 0x00
    Actor& rActor;                       // 0x08
    const bool& rbHide;                  // 0x10
    bool& rbChanged;                     // 0x18

    BSContainer::ForEachResult operator()(const EquippedItem& arEquippedWeapon) const;
};

// src: PC_PDB_2019 0x140e87890
BSContainer::ForEachResult lambda_98c64b435ef062dc6877ba5f1b28b06c::operator()(const EquippedItem& arEquippedWeapon) const
{
    for (NiAVObject* pRoot : rRoots)
    {
        if (pRoot)
        {
            const TESRace* pRace = rActor.pRace;   // Q14: the race read into a local (an inline Actor::GetRace() gives the same bytes; reading rActor.pRace in the call puts it in rcx, 2 rows)
            NiAVObject* pBone = BSUtilities::GetObjectByName(pRoot, ActorUtils::GetWeaponBoneName(*pRace, arEquippedWeapon.equipIndex), true, true);
            if (pBone && pBone->GetAppCulled() != rbHide)
            {
                pBone->SetAppCulled(rbHide);
                rbChanged = true;
            }
        }
    }
    return BSContainer::kContinue;
}
