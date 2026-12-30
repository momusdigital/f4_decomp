#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "TESForm.h"
#include "ActorValueOwner.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "shared/BGSEquipIndex.h"
#include "types/BGSEquipSlot.h"
#include "types/BGSKeyword.h"

class Actor;
class ActorValueInfo;
class AIProcess;
class CombatController;
class ExtraDataList;
class NiPoint3;
class TESAmmo;
class TESObjectARMO;

namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

namespace MagicSystem
{
    enum CastingSource
    {
    };
}

enum EXTRA_DATA_TYPE
{
    REMOVE_ENCHANTMENT_ON_UNEQUIP_EXTRA = 0x9b,
};

// src: PC_PDB_2019 (BSIntrusiveRefCounted)
class BSIntrusiveRefCounted
{
public:
    void IncRef() { _InterlockedIncrement(&iRefCount); }
    long DecRef() { return _InterlockedDecrement(&iRefCount); }

    long iRefCount;
};

// src: PC_PDB_2019 (BSTSmartPointer with the intrusive reference count)
template <class T>
class BSTSmartPointer
{
public:
    BSTSmartPointer(const BSTSmartPointer& arOther) : pObject(arOther.pObject)
    {
        T* pNew = arOther.pObject;
        if (pNew)
            pNew->IncRef();
    }
    ~BSTSmartPointer()
    {
        T* pOld = pObject;
        if (pOld && pOld->DecRef() == 0)
            delete pOld;
    }
    operator bool() const { return pObject != 0; }
    T* operator->() const { return pObject; }

    T* pObject;
};

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5> and BSPointerHandle over it)
template <int kAgeBits, int kActiveBit>
class BSUntypedPointerHandle
{
public:
    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const BSPointerHandle& arOther);
};


// src: PC_PDB_2019 (ObjectEquipParams, 32 bytes)
struct ObjectEquipParams
{
    unsigned int uiStackID;
    unsigned int uiNumber;
    const BGSEquipSlot* pEquipSlot;
    const BGSEquipSlot* pSlotBeingReplaced;
    bool bQueueEquip;
    bool bForceEquip;
    bool bPlayEquipSounds;
    bool bApplyNow;
    bool bLocked;
    bool bExtraWasDeleted;
};

// src: PC_PDB_2019 (TBO_InstanceData: its reference count at 0x8)
class TBO_InstanceData : public BSIntrusiveRefCounted
{
public:
    virtual ~TBO_InstanceData();
};

// src: PC_PDB_2019 (TESBoundObject, 0x68 bytes)
class TESBoundObject : public TESForm
{
public:
    char cBoundData[0x48];
};

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    TBO_InstanceData* GetInstanceData() const;
    bool IsFavorite() const;
    bool GetRemoveEnchantmentOnUnequip() const;
};

namespace InventoryInterface
{
    // src: PC_PDB_2019 (InventoryInterface::Handle, 4 bytes)
    class Handle
    {
    public:
        Handle(BSPointerHandle<TESObjectREFR> ahOwner, TESBoundObject* apObject);
        ~Handle();

        unsigned int uiID;
    };
}

// src: PC_PDB_2019 (BGSInventoryItem)
class BGSInventoryItem
{
public:
    // src: PC_PDB_2019 (BGSInventoryItem::Stack: its extra data at 0x18, its flags at 0x24)
    class Stack
    {
    public:
        char cHead[0x18];
        ExtraDataList* pExtra;
        unsigned int uiCount;
        unsigned char ucFlags;   // the slot index in the low three bits, the equip state above it (its lowest bit: locked)
    };

    // Finds the equipped stack of an object.  src: PC_PDB_2019 (GetEquippedStackFunctor)
    class GetEquippedStackFunctor
    {
    public:
        GetEquippedStackFunctor(const TESBoundObject* apObject, const BGSEquipSlot* apEquipSlot)
            : pFoundStack(0), usStackID(0), pObject(apObject), pEquipSlot(apEquipSlot)
        {
        }

        const Stack* pFoundStack;
        unsigned short usStackID;
        const TESBoundObject* pObject;
        const BGSEquipSlot* pEquipSlot;
    };

    const Stack* GetStackAt(unsigned int auiStackID) const;
    template <class F>
    BSContainer::ForEachResult ForEachStack(F& arFunctor) const;
};

// src: PC_PDB_2019 (BGSInventoryInterface)
class BGSInventoryInterface
{
public:
    const BGSInventoryItem* RequestInventoryItem(const unsigned int& arHandleID) const;
    void RemoveItemExtra(const unsigned int& arHandleID, EXTRA_DATA_TYPE aeType, const ExtraDataList* apExtra);
    // BGSInventoryInterface::EquipItem (its code is shared with another function, so the map has no name for it)
    void EquipItem(const unsigned int& arHandleID, unsigned int auiNumber, const ExtraDataList* apExtra, bool abQueue, const BGSEquipSlot* apEquipSlot, bool abForce);
};

extern BGSInventoryInterface* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;   // BGSInventoryInterface::pinstanceS

// src: PC_PDB_2019 (BGSObjectInstance, 16 bytes)
class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);

    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData> spInstanceData;
};

// src: PC_PDB_2019 (TESAmmo)
class TESAmmo : public TESBoundObject
{
public:
    static bool GetReloadsWithAmmoRef(const TESAmmo* apAmmo);
};

// src: PC_PDB_2019 (TESObjectWEAP: its own instance data at 0x198)
class TESObjectWEAP : public TESBoundObject
{
public:
    // src: PC_PDB_2019 (TESObjectWEAP::InstanceData: ammo at 0x68, damage types at 0xb8, flags at 0x110)
    class InstanceData : public TBO_InstanceData
    {
    public:
        bool IsNotUsedInNormalCombat() const { return (uiFlags >> 20) & 1; }

        char cSounds[0x58];
        TESAmmo* pAmmo;
        char cRanged[0x48];
        void* pDamageTypes;
        char cAttack[0x50];
        unsigned int uiFlags;
    };

    char cComponents[0x198 - 0x68];
    InstanceData weaponData;
};

// src: PC_PDB_2019 (BGSKeywordForm)
class BGSKeywordForm
{
public:
    virtual ~BGSKeywordForm();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apInstanceData) const;
};

// The armor's form components up to its keywords.
class TESObjectARMOComponents
{
public:
    virtual ~TESObjectARMOComponents();

    char cComponents[0x210 - 0x70];
};

// src: PC_PDB_2019 (TESObjectARMO: its keywords at 0x210)
class TESObjectARMO : public TESBoundObject, public TESObjectARMOComponents, public BGSKeywordForm
{
public:
    // src: PC_PDB_2019 (TESObjectARMO::InstanceData: damage types at 0x38)
    class InstanceData : public TBO_InstanceData
    {
    public:
        char cHead[0x28];
        void* pDamageTypes;
    };
};

// src: PC_PDB_2019 (BipedAnim: reference counted, freed through the memory manager)
class BipedAnim : public BSIntrusiveRefCounted
{
public:
    ~BipedAnim();
    unsigned char GetGearedUpWeaponCount() const;
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    BSTSmallArrayHeapAllocatorCore() : uiCapacity(0), bLocal(1) {}
    void Deallocate();

    unsigned int uiCapacity : 31;
    unsigned int bLocal : 1;
    union
    {
        void* pHeap;
        unsigned int uiLocal[4];
    };
};

// src: PC_PDB_2019 (BSTSmallArray<unsigned int,4>)
class BSTSmallStackArray : public BSTSmallArrayHeapAllocatorCore, public BSTArrayBase
{
public:
    ~BSTSmallStackArray()
    {
        if (bLocal || pHeap)
        {
            Deallocate();
            size = 0;
        }
    }
};

// src: PC_PDB_2019 (TESObjectREFR::RemoveItemData, 0x48 bytes)
struct RemoveItemData
{
    RemoveItemData(TESBoundObject* apObject, int aiNumber)
        : pObject(apObject), iNumber(aiNumber), eReason(0), pOtherContainer(0), pDropLoc(0), pRotate(0)
    {
    }

    BSTSmallStackArray stackData;
    TESBoundObject* pObject;
    int iNumber;
    int eReason;
    TESObjectREFR* pOtherContainer;
    const NiPoint3* pDropLoc;
    const NiPoint3* pRotate;
};

// The reference's interfaces between the form and the actor value owner.
class TESObjectREFRInterfaces
{
public:
    virtual ~TESObjectREFRInterfaces();

    char cInterfaces[0x30];
};

// src: PC_PDB_2019 (TESNPC: geared-up weapon limit at 0x23e)
class TESNPC
{
public:
    char cData[0x23e];
    unsigned char ucGearedUpWeapons;
};

// src: PC_PDB_2019 (TESObjectREFR, 0x110 bytes: its base object at 0xe0)
class TESObjectREFR : public TESForm, public TESObjectREFRInterfaces, public ActorValueOwner
{
public:
    virtual void unresolved_vfunc_74(); virtual void unresolved_vfunc_75(); virtual void unresolved_vfunc_76(); virtual void unresolved_vfunc_77();
    virtual void unresolved_vfunc_78(); virtual void unresolved_vfunc_79(); virtual void unresolved_vfunc_80(); virtual void unresolved_vfunc_81();
    virtual void unresolved_vfunc_82(); virtual void unresolved_vfunc_83(); virtual void unresolved_vfunc_84(); virtual void unresolved_vfunc_85();
    virtual void unresolved_vfunc_86(); virtual void unresolved_vfunc_87(); virtual void unresolved_vfunc_88(); virtual void unresolved_vfunc_89();
    virtual void unresolved_vfunc_90(); virtual void unresolved_vfunc_91(); virtual void unresolved_vfunc_92(); virtual void unresolved_vfunc_93();
    virtual void unresolved_vfunc_94(); virtual void unresolved_vfunc_95(); virtual void unresolved_vfunc_96(); virtual void unresolved_vfunc_97();
    virtual void unresolved_vfunc_98(); virtual void unresolved_vfunc_99(); virtual void unresolved_vfunc_100(); virtual void unresolved_vfunc_101();
    virtual void unresolved_vfunc_102(); virtual void unresolved_vfunc_103(); virtual void unresolved_vfunc_104(); virtual void unresolved_vfunc_105();
    virtual void unresolved_vfunc_106(); virtual void unresolved_vfunc_107(); virtual void unresolved_vfunc_108();
    virtual BSPointerHandle<TESObjectREFR> RemoveItem(RemoveItemData& arData);   // slot 109 (+0x368)
    virtual void unresolved_vfunc_110(); virtual void unresolved_vfunc_111(); virtual void unresolved_vfunc_112(); virtual void unresolved_vfunc_113();
    virtual void unresolved_vfunc_114(); virtual void unresolved_vfunc_115(); virtual void unresolved_vfunc_116(); virtual void unresolved_vfunc_117();
    virtual void unresolved_vfunc_118(); virtual void unresolved_vfunc_119(); virtual void unresolved_vfunc_120(); virtual void unresolved_vfunc_121();
    virtual void unresolved_vfunc_122(); virtual void unresolved_vfunc_123(); virtual void unresolved_vfunc_124(); virtual void unresolved_vfunc_125();
    virtual void unresolved_vfunc_126(); virtual void unresolved_vfunc_127(); virtual void unresolved_vfunc_128(); virtual void unresolved_vfunc_129();
    virtual void unresolved_vfunc_130(); virtual void unresolved_vfunc_131(); virtual void unresolved_vfunc_132(); virtual void unresolved_vfunc_133();
    virtual void unresolved_vfunc_134(); virtual void unresolved_vfunc_135(); virtual void unresolved_vfunc_136(); virtual void unresolved_vfunc_137();
    virtual void unresolved_vfunc_138(); virtual void unresolved_vfunc_139(); virtual void unresolved_vfunc_140(); virtual void unresolved_vfunc_141();
    virtual void unresolved_vfunc_142(); virtual void unresolved_vfunc_143(); virtual void unresolved_vfunc_144(); virtual void unresolved_vfunc_145();
    virtual void unresolved_vfunc_146(); virtual void unresolved_vfunc_147(); virtual void unresolved_vfunc_148(); virtual void unresolved_vfunc_149();
    virtual void unresolved_vfunc_150(); virtual void unresolved_vfunc_151(); virtual void unresolved_vfunc_152(); virtual void unresolved_vfunc_153();
    virtual void unresolved_vfunc_154(); virtual void unresolved_vfunc_155(); virtual void unresolved_vfunc_156(); virtual void unresolved_vfunc_157();
    virtual void unresolved_vfunc_158(); virtual void unresolved_vfunc_159(); virtual void unresolved_vfunc_160(); virtual void unresolved_vfunc_161();
    virtual const BSTSmartPointer<BipedAnim>& GetBiped() const;   // slot 162 (+0x510)
    virtual void unresolved_vfunc_163(); virtual void unresolved_vfunc_164(); virtual void unresolved_vfunc_165(); virtual void unresolved_vfunc_166();
    virtual void unresolved_vfunc_167(); virtual void unresolved_vfunc_168(); virtual void unresolved_vfunc_169(); virtual void unresolved_vfunc_170();
    virtual void unresolved_vfunc_171(); virtual void unresolved_vfunc_172(); virtual void unresolved_vfunc_173(); virtual void unresolved_vfunc_174();
    virtual void unresolved_vfunc_175(); virtual void unresolved_vfunc_176(); virtual void unresolved_vfunc_177(); virtual void unresolved_vfunc_178();
    virtual void unresolved_vfunc_179(); virtual void unresolved_vfunc_180(); virtual void unresolved_vfunc_181(); virtual void unresolved_vfunc_182();
    virtual void unresolved_vfunc_183(); virtual void unresolved_vfunc_184(); virtual void unresolved_vfunc_185(); virtual void unresolved_vfunc_186();
    virtual void unresolved_vfunc_187(); virtual void unresolved_vfunc_188(); virtual void unresolved_vfunc_189(); virtual void unresolved_vfunc_190();
    virtual void unresolved_vfunc_191();
    virtual bool IsDead(bool abNotEssential) const;   // slot 192 (+0x600)
    virtual void unresolved_vfunc_193(); virtual void unresolved_vfunc_194(); virtual void unresolved_vfunc_195(); virtual void unresolved_vfunc_196();
    virtual void unresolved_vfunc_197();
    virtual void PlayPickUpSound(TESBoundObject* apObject, bool abPickUp, bool abUse);   // slot 198 (+0x630)

    BSPointerHandle<TESObjectREFR> GetHandle();
    BGSEquipIndex GetEquipIndex(const BGSEquipSlot* apEquipSlot) const;
    unsigned int GetInventoryObjectCount(const TESBoundObject* apObject) const;

    char cRefData[0xe0 - 0x60];
    TESNPC* pObjectReference;
    char cRefTail[0x110 - 0xe8];
};

class MagicItem
{
};

class EnchantmentItem : public MagicItem
{
};

// src: PC_PDB_2019 (TESEnchantableForm)
class TESEnchantableForm
{
public:
    static EnchantmentItem* GetFormEnchanting(TESForm* apForm, const ExtraDataList* apExtra);
};

// src: PC_PDB_2019 (MagicTarget, 0x18 bytes)
class MagicTarget
{
public:
    virtual ~MagicTarget();
    void Dispel(TESBoundObject* apSource, bool abForce);

    void* pPostUpdateDispelList;
    unsigned char ucFlags;
};

// src: PC_PDB_2019 (CombatController)
class CombatController
{
public:
    void SetInventoryDirty(bool abDirty);
};

namespace MagicUtilities
{
    const ActorValueInfo* GetAssociatedResource(const MagicItem* apItem, MagicSystem::CastingSource aeSource);
}

namespace SendHUDMessage
{
    void ShowHUDMessage(const char* apMessage, const char* apSound, bool abThrottle, bool abWarning);
}

// The weapon walk of the equipped items: the caller's functor, and the wrapper that hands each weapon to it.
struct EquippedAmmoFunctor
{
    explicit EquippedAmmoFunctor(TESAmmo*& arpAmmo) : rpAmmo(arpAmmo) {}

    TESAmmo*& rpAmmo;
};

struct Unknown_Lambda
{
    const EquippedAmmoFunctor& rFunctor;
};

// src: PC_PDB_2019 (AIProcess)
class AIProcess
{
public:
    template <class F>
    BSContainer::ForEachResult ForEachEquippedItem(unsigned char aucFormType, const F& arFunctor) const;
    // Visits the equipped weapons.
    BSContainer::ForEachResult ForEachEquippedWeapon(const EquippedAmmoFunctor& arFunctor) const
    {
        Unknown_Lambda visit = { arFunctor };
        return ForEachEquippedItem(0x2b, visit);
    }
};

// Marks the magic shaders of an actor for a restart.  src: PC_PDB_2019 (FlagRestartMagicShaderForActorFunctor)
class FlagRestartMagicShaderForActorFunctor
{
public:
    explicit FlagRestartMagicShaderForActorFunctor(Actor* apActor) : pActor(apActor) {}

    Actor* pActor;
};

// src: PC_PDB_2019 (ProcessLists)
class ProcessLists
{
public:
    template <class F>
    void ForEachMagicTempEffect(F& arFunctor) const;
};

extern ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;   // ProcessLists::pinstanceS

// src: PC_PDB_2019 (Actor: magic target at 0x110, process at 0x300, combat controller at 0x328, selected spells at 0x3e8)
class Actor : public TESObjectREFR, public MagicTarget
{
public:
    void ForceUpdateCachedMovementType();
    void ResetArmorRating();
    bool RefreshItemCharge(TESBoundObject* apObject);
    void DeleteModifiers(const ActorValueInfo& arInfo);
    void SetSelectedSpell(MagicSystem::CastingSource aeSource, MagicItem* apSpell);
    MagicSystem::CastingSource GetMagicCastingSource(BGSEquipIndex aEquipIndex);   // Actor::GetMagicCastingSource

    char cActorHead[0x300 - 0x128];
    AIProcess* pCurrentProcess;
    char cActorMid[0x328 - 0x308];
    CombatController* pCombatController;
    char cActorMagic[0x3e8 - 0x330];
    MagicItem* pSelectedSpell[4];

protected:
    void UnequipObject(TESBoundObject* apObject, ObjectEquipParams& arParams);
    void RemoveActorWornItem(const InventoryInterface::Handle& arHandle, int aiNumber, unsigned int auiStackID, BGSEquipIndex aEquipIndex, bool abForce);
    float CalcEquippedWeight();
};

// src: PC_PDB_2019 (PlayerCharacter)
class PlayerCharacter : public Actor
{
public:
    // Holds back the inventory change messages for its scope.  src: PC_PDB_2019
    class ScopedInventoryChangeMessageContext
    {
    public:
        ScopedInventoryChangeMessageContext(bool abSuppress, bool abSuppressSound);
        ~ScopedInventoryChangeMessageContext();

        bool bPrevious;
        bool bPreviousSound;
    };

    void RefreshMagicForUI();
    void TogglePipboyLight();
    bool IsPipboyLightOn() const;
};

extern PlayerCharacter* TESObjectREFR_pPlayerRefr;   // the player, as the actor lists know it
extern PlayerCharacter* pPlayer_2;   // PlayerCharacter::pinstanceS
extern const char* sCantUnequipGeneric_uValue_str;        // the text of the "cannot unequip" message setting
extern bool bDisableGearedUp_uValue_str;                // set while forced unequips may not keep a weapon geared up

// src: PC_PDB_2019 (ActorEquipManager)
class ActorEquipManager
{
public:
    bool UnequipObject(Actor* apActor, const BGSObjectInstance& arObject, unsigned int auiNumber, const BGSEquipSlot* apEquipSlot, unsigned int auiStackID, bool abQueue, bool abForce, bool abPlaySounds, bool abApplyNow, const BGSEquipSlot* apSlotBeingReplaced);
};

extern ActorEquipManager* BSTSingletonSDMBase_pinstanceS_ActorEquipManager;   // ActorEquipManager::pinstanceS

namespace ActorUtils
{
    void CalculateDamageTypeResistances(Actor& arActor);
}

namespace PowerArmor
{
    bool QActorInPowerArmor(const Actor& arActor);
    void HandleUnequipArmor(Actor& arActor, const TESObjectARMO& arArmor);
}

BGSKeyword* PowerArmor_GetPipboyLightOverrideKeyword();   // PowerArmor::GetPipboyLightOverrideKeyword

// The capture of the damage type walks: the actor and the flag the walk sets.
struct DamageTypeVisitor
{
    Actor* pActor;
    bool* pbFound;
};

void BGSTypedFormValuePair_ForEachPair_lambda_ca9b9bcf(DamageTypeVisitor& arVisitor, void* apDamageTypes);   // BGSTypedFormValuePair::ForEachPair, weapon walk
void BGSTypedFormValuePair_ForEachPair_lambda_f97533fe(DamageTypeVisitor& arVisitor, void* apDamageTypes);   // BGSTypedFormValuePair::ForEachPair, armor walk

// Takes an equipped object off the actor: weapons, armor and the simple worn kinds each in their own way.
// src: PC_PDB_2019 0x140dbf900
void Actor::UnequipObject(TESBoundObject* apObject, ObjectEquipParams& arParams)
{
    if (!apObject)
        return;

    InventoryInterface::Handle hitem(GetHandle(), apObject);
    const BGSInventoryItem* pitem = BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface->RequestInventoryItem(hitem.uiID);
    BGSEquipIndex equipIndex = GetEquipIndex(arParams.pEquipSlot);
    unsigned int uiStackID = arParams.uiStackID;
    unsigned int uiNumber = arParams.uiNumber;
    if (pitem)
    {
        const BGSInventoryItem::Stack* pstack = 0;
        if (uiStackID != 0xffffffff)
            pstack = pitem->GetStackAt(uiStackID);
        if (!pstack)
        {
            BGSInventoryItem::GetEquippedStackFunctor func(apObject, arParams.pEquipSlot);
            pitem->ForEachStack(func);
            pstack = func.pFoundStack;
            uiStackID = func.usStackID;
        }
        if (pstack)
        {
            // A living actor keeps an item whose equip state is locked, unless the unequip is forced.
            bool bdead = IsDead(false);
            unsigned char ucequipState = 0;
            if (!bdead)
                ucequipState = pstack->ucFlags >> 3;
            if (!bdead && (ucequipState & 1) && !arParams.bForceEquip)
            {
                if (this == TESObjectREFR_pPlayerRefr)
                    SendHUDMessage::ShowHUDMessage(sCantUnequipGeneric_uValue_str, 0, true, true);
            }
            else
            {
                switch (apObject->cFormType)
                {
                case 0x1d:
                {
                    BGSObjectInstance armor(apObject, pstack->pExtra->GetInstanceData());
                    bool bfound = false;
                    TESObjectARMO::InstanceData* parmorData = static_cast<TESObjectARMO::InstanceData*>(armor.spInstanceData.pObject);
                    if (parmorData)
                    {
                        DamageTypeVisitor visit = { this, &bfound };
                        BGSTypedFormValuePair_ForEachPair_lambda_f97533fe(visit, parmorData->pDamageTypes);
                    }
                    ResetArmorRating();
                    Dispel(apObject, false);
                    RemoveActorWornItem(hitem, uiNumber, uiStackID, equipIndex, arParams.bForceEquip);
                    if (this == TESObjectREFR_pPlayerRefr)
                    {
                        pPlayer_2->RefreshMagicForUI();
                        if (arParams.bPlayEquipSounds)
                            PlayPickUpSound(apObject, false, false);
                    }
                    FlagRestartMagicShaderForActorFunctor flagRestartForActor(this);
                    BSTSingletonSDMBase_pinstanceS_ProcessLists->ForEachMagicTempEffect(flagRestartForActor);
                    ActorUtils::CalculateDamageTypeResistances(*this);
                    if (this == TESObjectREFR_pPlayerRefr && pPlayer_2->IsPipboyLightOn())
                    {
                        TESObjectARMO* parmo = static_cast<TESObjectARMO*>(armor.pObject);
                        if (parmo->HasKeyword(PowerArmor_GetPipboyLightOverrideKeyword(), armor.spInstanceData.pObject))
                            pPlayer_2->TogglePipboyLight();
                    }
                    if (PowerArmor::QActorInPowerArmor(*this))
                        PowerArmor::HandleUnequipArmor(*this, *static_cast<TESObjectARMO*>(armor.pObject));
                    break;
                }
                case 0x2b:
                {
                    bool bunequip = true;
                    BGSObjectInstance weapon(apObject, pstack->pExtra->GetInstanceData());
                    bool bfound = false;
                    TESObjectWEAP::InstanceData* pweaponData = static_cast<TESObjectWEAP::InstanceData*>(weapon.spInstanceData.pObject);
                    if (pweaponData)
                    {
                        DamageTypeVisitor visit = { this, &bfound };
                        BGSTypedFormValuePair_ForEachPair_lambda_ca9b9bcf(visit, pweaponData->pDamageTypes);
                    }
                    TESObjectWEAP* pweap = static_cast<TESObjectWEAP*>(weapon.pObject);
                    TESAmmo* pammo;
                    if (pweap)
                        pammo = weapon.spInstanceData ? static_cast<TESObjectWEAP::InstanceData*>(weapon.spInstanceData.pObject)->pAmmo : pweap->weaponData.pAmmo;
                    else
                        pammo = 0;
                    if (!bDisableGearedUp_uValue_str && arParams.bForceEquip
                        && !(weapon.spInstanceData ? static_cast<TESObjectWEAP::InstanceData*>(weapon.spInstanceData.pObject)->IsNotUsedInNormalCombat() : pweap->weaponData.IsNotUsedInNormalCombat()))
                    {
                        if (this == TESObjectREFR_pPlayerRefr)
                        {
                            if (pstack->pExtra->IsFavorite() && equipIndex.uiIndex == 0)
                            {
                                BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface->EquipItem(hitem.uiID, arParams.uiNumber, pstack->pExtra, false, arParams.pEquipSlot, false);
                                bunequip = false;
                            }
                        }
                        else
                        {
                            BSTSmartPointer<BipedAnim> spbiped(GetBiped());
                            if (spbiped)
                            {
                                unsigned char ucLimit = pObjectReference->ucGearedUpWeapons;
                                if (spbiped->GetGearedUpWeaponCount() < ucLimit)
                                    bunequip = false;
                            }
                        }
                    }
                    if (pstack->pExtra->GetRemoveEnchantmentOnUnequip())
                        BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface->RemoveItemExtra(hitem.uiID, REMOVE_ENCHANTMENT_ON_UNEQUIP_EXTRA, pstack->pExtra);
                    EnchantmentItem* penchantment = TESEnchantableForm::GetFormEnchanting(weapon.pObject, pstack->pExtra);
                    MagicSystem::CastingSource eSource = GetMagicCastingSource(equipIndex);
                    long long ispellSlot = eSource;   // the selected-spell slot of that casting source
                    if (RefreshItemCharge(static_cast<TESBoundObject*>(weapon.pObject)))
                    {
                        if (pCombatController)
                            pCombatController->SetInventoryDirty(true);
                        const ActorValueInfo* presource = MagicUtilities::GetAssociatedResource(penchantment, eSource);
                        if (presource)
                        {
                            SetActorValue(*presource, 0.0f);
                            DeleteModifiers(*presource);
                        }
                    }
                    if (pSelectedSpell[ispellSlot] == penchantment)
                        SetSelectedSpell(eSource, 0);
                    if (pammo)
                    {
                        if (!pCurrentProcess || pCurrentProcess->ForEachEquippedWeapon(EquippedAmmoFunctor(pammo)) != BSContainer::Stop)
                        {
                            if (TESAmmo::GetReloadsWithAmmoRef(pammo))
                            {
                                PlayerCharacter::ScopedInventoryChangeMessageContext scopedMessageContext(true, false);
                                RemoveItemData data(pammo, GetInventoryObjectCount(pammo));
                                RemoveItem(data);
                            }
                            else
                            {
                                BGSObjectInstance ammo(pammo, 0);
                                BSTSingletonSDMBase_pinstanceS_ActorEquipManager->UnequipObject(this, ammo, 1, arParams.pEquipSlot, 0xffffffff, false, false, true, false, 0);
                            }
                        }
                    }
                    if (bunequip)
                    {
                        Dispel(apObject, true);
                        RemoveActorWornItem(hitem, uiNumber, uiStackID, equipIndex, arParams.bForceEquip);
                        if (this == TESObjectREFR_pPlayerRefr)
                        {
                            pPlayer_2->RefreshMagicForUI();
                            if (arParams.bPlayEquipSounds)
                                PlayPickUpSound(apObject, false, false);
                        }
                    }
                    break;
                }
                case 0x1a:
                case 0x22:
                case 0x2c:
                    RemoveActorWornItem(hitem, uiNumber, uiStackID, equipIndex, false);
                    if (this == TESObjectREFR_pPlayerRefr && arParams.bPlayEquipSounds)
                        PlayPickUpSound(apObject, false, false);
                    break;
                }
                CalcEquippedWeight();
                ForceUpdateCachedMovementType();
            }
        }
    }
}
