#include "f4_common.h"
#include "BSSoundHandle.h"
#include <intrin.h>
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "BSIntrusiveRefCounted.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "BSTEventSink.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include "BSFixedString.h"
#include "BSTSingletonImplicit.h"
#include "MemoryManager.h"
#include "NiPointer.h"
#include "Setting.h"
#include "shared/HandleManager.h"
#include "shared/BGSEquipIndex.h"
#include "types/BGSEquipSlot.h"
#include "types/BGSKeyword.h"
#include "types/BSAnimationGraphEvent.h"

class Actor;
class ActorValueInfo;
class AlchemyItem;
class ExtraDataList;
class PlayerCharacter;
class TESAmmo;
class TESBoundObject;
class TESObjectWEAP;
struct INSTANCE_FILTER;
struct BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent
{
    struct Event;
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}


// src: PC_PDB_2019 (IAnimationGraphManagerHolder, the setter used here)
class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
    bool SetGraphVariable(const BSFixedString& arVariable, float afValue);
};

// src: PC_PDB_2019 (BSPointerHandle member)
template<class TObject, class THandle>
class BSPointerHandle : public THandle
{
public:
    BSPointerHandle()
    {
    }

    BSPointerHandle(const BSPointerHandle& arHandle) : THandle(arHandle)
    {
    }
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

// src: PC_PDB_2019 (BSPointerHandleManagerInterface member, out of line)
template<class TObject, class TManager>
class BSPointerHandleManagerInterface
{
public:
    typedef TObject PointerObject;

    static bool GetSmartPointer(const BSPointerHandle<TObject, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<TObject>& arspSmartPointerOut);
};

// src: PC_PDB_2019 (BSPointerHandleSmartPointer: the smart pointer looked up from a handle on construction)
template<class TPointerManager>
class BSPointerHandleSmartPointer : public NiPointer<typename TPointerManager::PointerObject>
{
public:
    BSPointerHandleSmartPointer(const BSPointerHandle<typename TPointerManager::PointerObject, BSUntypedPointerHandle<21, 5> >& arHandle)
    {
        TPointerManager::GetSmartPointer(arHandle, *this);
    }
};

typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> ObjectRefManager;

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount member)
template<class TRefCountedObject>
struct BSTSmartPointerIntrusiveRefCount
{
    static TRefCountedObject* Acquire(TRefCountedObject* apObject)
    {
        if (apObject)
            _InterlockedIncrement(reinterpret_cast<long*>(&apObject->uiRefCount));
        return apObject;
    }

    static void Release(TRefCountedObject* apObject)
    {
        if (apObject && _InterlockedDecrement(reinterpret_cast<long*>(&apObject->uiRefCount)) == 0)
        {
            apObject->~TRefCountedObject();
            MemoryManager::Instance().Deallocate(apObject, false);
        }
    }
};

// src: PC_PDB_2019 (BSTSmartPointer member)
template<class TObject, template<class TRefCountedObject> class TRefCountTrait>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0)
    {
    }

    BSTSmartPointer(TObject* apObject) : pPtr(TRefCountTrait<TObject>::Acquire(apObject))
    {
    }

    BSTSmartPointer(const BSTSmartPointer& arPointer) : pPtr(arPointer.pPtr)
    {
        TRefCountTrait<TObject>::Acquire(pPtr);
    }

    BSTSmartPointer& operator=(TObject* apObject)
    {
        if (pPtr != apObject)
        {
            TObject* pOld = pPtr;
            if (apObject)
                _InterlockedIncrement(reinterpret_cast<long*>(&apObject->uiRefCount));
            pPtr = apObject;
            TRefCountTrait<TObject>::Release(pOld);
        }
        return *this;
    }

    ~BSTSmartPointer()
    {
        TRefCountTrait<TObject>::Release(pPtr);
    }

    TObject* operator->() const
    {
        return pPtr;
    }

    TObject* pPtr;   // 0x0
};

// src: PC_PDB_2019 (TBO_InstanceData: a reference-counted instance record)
class TBO_InstanceData : public BSIntrusiveRefCounted
{
public:
    virtual ~TBO_InstanceData();
};

// src: PC_PDB_2019 (BGSTypedFormValuePair arrays read from the instance data)
struct BGSTypedFormValuePairArray;

// src: PC_PDB_2019 (ExtraDataList members used here)
class ExtraDataList : public BSIntrusiveRefCounted
{
public:
    ~ExtraDataList();
    TBO_InstanceData* GetInstanceData() const;
    void GetUniqueID(unsigned short& arusUniqueID, unsigned int& aruiOriginalID) const;
    ObjectRefHandle GetOriginalReferenceHandle() const;
    bool HasQuestObjectAlias() const;
};

typedef BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> ExtraDataListPointer;

// src: PC_PDB_2019 (BGSObjectInstance layout)
class BGSObjectInstance
{
public:
    struct InstanceDataPointer
    {
        ~InstanceDataPointer()
        {
            TBO_InstanceData* pObject = pPtr;
            if (pObject && _InterlockedDecrement(reinterpret_cast<long*>(&pObject->uiRefCount)) == 0)
                delete pObject;
        }

        TBO_InstanceData* pPtr;   // 0x0
    };

    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);

    TESForm* pObject;   // 0x0
    InstanceDataPointer spInstanceData;   // 0x8
};

// src: PC_PDB_2019 (BGSObjectInstanceT layout)
template<class TObject>
class BGSObjectInstanceT : public BGSObjectInstance
{
};

// src: PC_PDB_2019 (BGSEquipType member)
class BGSEquipType
{
public:
    static unsigned int GetEquipSlotIndex(const BGSObjectInstance& arObject, const BGSEquipSlot* apSlot);
};

// src: PC_PDB_2019 (TESBoundObject, the slots up to the one used here)
class TESBoundObject : public TESForm
{
public:
    virtual void IsBoundAnimObject();
    virtual void GetWaterType();
    virtual void IsAutoCalc();
    virtual void SetAutoCalc();
    virtual void unknown270();
    virtual void UnClone3D();
    virtual void IsMarker();
    virtual void IsOcclusionMarker();
    virtual void unknown290();
    virtual void IncRef();
    virtual void DecRef();
    virtual void LoadGraphics();
    virtual void CreateInstanceData();
    virtual TBO_InstanceData* GetBaseInstanceData() const;   // slot 87 (+0x2b8)

    uint64_t unknown020;   // 0x20
    uint64_t unknown028;   // 0x28
    uint64_t unknown030;   // 0x30
    uint64_t ObjectTemplate_ItemA_pBuffer;   // 0x38
    uint64_t unknown040;   // 0x40
    uint64_t unknown048;   // 0x48
    uint64_t unknown050;   // 0x50
    uint64_t PreviewTransform_pTransform;   // 0x58
    uint64_t SoundTagComponent;   // 0x60
};

// src: PC_PDB_2019 (BGSKeywordForm, the keyword test)
class BGSKeywordForm
{
public:
    virtual ~BGSKeywordForm();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apInstanceData) const;
};

// src: PC_PDB_2019 (AlchemyItem members used here)
class AlchemyItemBasePad : public TESBoundObject
{
public:
    uint64_t unknown068;   // 0x68
    uint64_t unknown070;   // 0x70
    uint64_t unknown078;   // 0x78
};

class AlchemyItem : public AlchemyItemBasePad, public BGSKeywordForm
{
public:
    virtual void unknown2c0();
    virtual void unknown2c8();
    virtual void unknown2d0();
    virtual void unknown2d8();
    virtual void unknown2e0();
    virtual void unknown2e8();
    virtual void unknown2f0();
    virtual void unknown2f8();
    virtual void unknown300();
    virtual void unknown308();
    virtual void unknown310();
    virtual void unknown318();
    virtual void unknown320();
    virtual void unknown328();
    virtual void unknown330();
    virtual void unknown338();
    virtual void unknown340();
    virtual void unknown348();
    virtual void unknown350();
    virtual void unknown358();
    virtual void unknown360();
    virtual void unknown368();
    virtual void unknown370();
    virtual void unknown378();
    virtual void unknown380();
    virtual void unknown388();
    virtual void unknown390();
    virtual void unknown398();
    virtual void unknown3a0();
    virtual bool IsPoison() const;   // slot 117 (+0x3a8)
};

// src: PC_PDB_2019 (TESAmmo member used here)
class TESAmmo : public TESBoundObject
{
public:
    static bool GetReloadsWithAmmoRef(const TESAmmo* apAmmo);
};

// src: PC_PDB_2019 (BGSZoomData, the value read here)
struct BGSZoomData
{
    uint64_t unknown000;   // 0x0
    uint64_t SourceFiles_pArray;   // 0x8
    uint64_t unknown010;   // 0x10
    uint64_t unknown018;   // 0x18
    float fOverlayFOVMult;   // 0x20
};

// src: PC_PDB_2019 (TESObjectWEAP and its instance data, the members used here)
class TESObjectWEAP : public TESBoundObject
{
public:
    class InstanceData : public TBO_InstanceData
    {
    public:
        unsigned char unknown010[0x58];   // 0x10..0x68
        TESAmmo* pAmmo;   // 0x68
        unsigned char unknown070[0x28];   // 0x70..0x98
        BGSZoomData* pZoomData;   // 0x98
        unsigned char unknown0a0[0x24];   // 0xa0..0xc4
        float fSpeed;   // 0xc4
        unsigned char unknown0c8[0x48];   // 0xc8..0x110
        unsigned int uiFlagsPad0 : 3;   // 0x110
        unsigned int bWeaponFlag3 : 1;
        unsigned int uiFlagsPad4 : 28;
    };

    unsigned char unknown068[0x130];   // 0x68..0x198 (the form components)
    InstanceData weaponData;   // 0x198
};

// src: PC_PDB_2019 (BGSInventoryItem members used here)
class BGSInventoryItem
{
public:
    class Stack : public BSIntrusiveRefCounted
    {
    public:
        virtual ~Stack();

        BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> spNextStack;   // 0x10
        ExtraDataListPointer spExtraData;   // 0x18
        unsigned int uiCount;   // 0x20
        unsigned short usFlags;   // 0x24

        bool IsFlagSet(unsigned int auiBit) const { return ((usFlags >> auiBit) & 1) != 0; }
        bool IsSlotEquipped(unsigned int auiBit) const { return (usFlags & (1 << auiBit)) != 0; }
    };

    template<class TFunctor>
    BSContainer::ForEachResult ForEachStack(TFunctor& arFunctor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        Stack* pStack = spStackData.pPtr;
        while (eResult == BSContainer::kContinue && pStack)
        {
            eResult = arFunctor(*pStack);
            pStack = pStack->spNextStack.pPtr;
        }
        return eResult;
    }

    const Stack* GetStackAt(unsigned int auiIndex) const;

    TESBoundObject* pObject;   // 0x0
    BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> spStackData;   // 0x8
};

namespace InventoryInterface
{
    // src: PC_PDB_2019 (InventoryInterface::Handle)
    class Handle
    {
    public:
        Handle(ObjectRefHandle ahOwner, TESBoundObject* apObject);
        ~Handle();

        unsigned int uiID;   // 0x0
    };
}

// src: PC_PDB_2019 (BGSInventoryInterface member used here)
class BGSInventoryInterface
{
public:
    const BGSInventoryItem* RequestInventoryItem(const unsigned int& auiHandleID) const;
};

// src: PC_PDB_2019 (TESObjectREFR members used here)
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner
{
public:
    ObjectRefHandle GetHandle();
    BGSEquipIndex GetEquipIndex(const BGSEquipSlot* apSlot) const;
    BGSObjectInstance GetEquippedObject(TESBoundObject* apObject) const;
    unsigned int GetInventoryObjectCount(const TESBoundObject* apObject) const;
    void AddInventoryItem(TESBoundObject* apObject, ExtraDataListPointer aspExtra, unsigned int auiCount, TESObjectREFR* apOldContainer, const INSTANCE_FILTER* apFilter, const TESObjectREFR* apNewContainer);

    unsigned char SoundTagComponent[0xb0];   // 0x60..0x110

private:
    static TESObjectREFR* pPlayerRefr;
    friend class Actor;
};

// src: PC_PDB_2019 (AIProcess members used here)
class AIProcess
{
public:
    void SetTracerCounter(unsigned char aucCount);
    void SetCurrentAmmo(BGSEquipIndex aEquipIndex, TESAmmo* apAmmo);
};


// src: PC_PDB_2019 (ObjectEquipParams layout)
struct ObjectEquipParams
{
    unsigned int uiStackID;   // 0x0
    unsigned int uiNumber;   // 0x4
    const BGSEquipSlot* pEquipSlot;   // 0x8
    const BGSEquipSlot* pSlotBeingReplaced;   // 0x10
    bool bQueueEquip;   // 0x18
    bool bForceEquip;   // 0x19
    bool bPlayEquipSounds;   // 0x1a
    bool bApplyNow;   // 0x1b
    bool bLocked;   // 0x1c
    bool bExtraWasDeleted;   // 0x1d
};

// src: PC_PDB_2019 (Actor members used here)
class Actor : public TESObjectREFR
{
public:
    virtual void unknown250();
    virtual void unknown258();
    virtual void unknown260();
    virtual void unknown268();
    virtual void unknown270();
    virtual void unknown278();
    virtual void unknown280();
    virtual void unknown288();
    virtual void unknown290();
    virtual void unknown298();
    virtual void unknown2a0();
    virtual void unknown2a8();
    virtual void unknown2b0();
    virtual void unknown2b8();
    virtual void unknown2c0();
    virtual void unknown2c8();
    virtual void unknown2d0();
    virtual void unknown2d8();
    virtual void unknown2e0();
    virtual void unknown2e8();
    virtual void unknown2f0();
    virtual void unknown2f8();
    virtual void unknown300();
    virtual void unknown308();
    virtual void unknown310();
    virtual void unknown318();
    virtual void unknown320();
    virtual void unknown328();
    virtual void unknown330();
    virtual void unknown338();
    virtual void unknown340();
    virtual void unknown348();
    virtual void unknown350();
    virtual void unknown358();
    virtual void unknown360();
    virtual void unknown368();
    virtual void unknown370();
    virtual bool AddWornItem(TESBoundObject* apObject, BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> aspExtra, int aiNumber, bool abForceEquip, BGSEquipIndex aEquipIndex);   // slot 111 (+0x378)
    virtual void unknown380();
    virtual void unknown388();
    virtual void unknown390();
    virtual void unknown398();
    virtual void unknown3a0();
    virtual void unknown3a8();
    virtual void unknown3b0();
    virtual void unknown3b8();
    virtual void unknown3c0();
    virtual void unknown3c8();
    virtual void unknown3d0();
    virtual void unknown3d8();
    virtual void unknown3e0();
    virtual void unknown3e8();
    virtual void unknown3f0();
    virtual void unknown3f8();
    virtual void unknown400();
    virtual void unknown408();
    virtual void unknown410();
    virtual void unknown418();
    virtual void unknown420();
    virtual void unknown428();
    virtual void unknown430();
    virtual void unknown438();
    virtual void unknown440();
    virtual void unknown448();
    virtual void unknown450();
    virtual void unknown458();
    virtual void unknown460();
    virtual void unknown468();
    virtual void unknown470();
    virtual void unknown478();
    virtual void unknown480();
    virtual void unknown488();
    virtual void unknown490();
    virtual void unknown498();
    virtual void unknown4a0();
    virtual void unknown4a8();
    virtual void unknown4b0();
    virtual void unknown4b8();
    virtual void unknown4c0();
    virtual void unknown4c8();
    virtual void unknown4d0();
    virtual void unknown4d8();
    virtual void unknown4e0();
    virtual void unknown4e8();
    virtual void unknown4f0();
    virtual void unknown4f8();
    virtual void unknown500();
    virtual void unknown508();
    virtual void unknown510();
    virtual void unknown518();
    virtual void unknown520();
    virtual void unknown528();
    virtual void unknown530();
    virtual void unknown538();
    virtual void unknown540();
    virtual void unknown548();
    virtual void unknown550();
    virtual void unknown558();
    virtual void unknown560();
    virtual void unknown568();
    virtual void unknown570();
    virtual void unknown578();
    virtual void unknown580();
    virtual void unknown588();
    virtual void unknown590();
    virtual void unknown598();
    virtual void unknown5a0();
    virtual void unknown5a8();
    virtual void unknown5b0();
    virtual void unknown5b8();
    virtual void unknown5c0();
    virtual void unknown5c8();
    virtual void unknown5d0();
    virtual void unknown5d8();
    virtual void unknown5e0();
    virtual void unknown5e8();
    virtual void unknown5f0();
    virtual void unknown5f8();
    virtual void unknown600();
    virtual void unknown608();
    virtual void unknown610();
    virtual void unknown618();
    virtual void unknown620();
    virtual void unknown628();
    virtual void PlayPickUpSound(TESBoundObject* apObject, bool abPickup, bool abUse);   // slot 198 (+0x630)
    virtual void unknown638();
    virtual void unknown640();
    virtual void unknown648();
    virtual void unknown650();
    virtual void unknown658();
    virtual void unknown660();
    virtual void unknown668();
    virtual void unknown670();
    virtual void unknown678();
    virtual void unknown680();
    virtual void unknown688();
    virtual void unknown690();
    virtual void unknown698();
    virtual void unknown6a0();
    virtual void unknown6a8();
    virtual void unknown6b0();
    virtual void unknown6b8();
    virtual void unknown6c0();
    virtual void unknown6c8();
    virtual void unknown6d0();
    virtual void unknown6d8();
    virtual void unknown6e0();
    virtual void unknown6e8();
    virtual void unknown6f0();
    virtual void unknown6f8();
    virtual void unknown700();
    virtual void unknown708();
    virtual void unknown710();
    virtual void unknown718();
    virtual void unknown720();
    virtual void unknown728();
    virtual void unknown730();
    virtual void unknown738();
    virtual void unknown740();
    virtual void unknown748();
    virtual void unknown750();
    virtual void unknown758();
    virtual void unknown760();
    virtual void unknown768();
    virtual void unknown770();
    virtual void UpdateWeaponAmmoCount(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, BGSEquipIndex aEquipIndex);   // slot 239 (+0x778)
    virtual void unknown780();
    virtual void unknown788();
    virtual void unknown790();
    virtual void unknown798();
    virtual void unknown7a0();
    virtual void unknown7a8();
    virtual void unknown7b0();
    virtual void unknown7b8();
    virtual void unknown7c0();
    virtual void unknown7c8();
    virtual void unknown7d0();
    virtual void unknown7d8();
    virtual void unknown7e0();
    virtual void unknown7e8();
    virtual void unknown7f0();
    virtual void unknown7f8();
    virtual void unknown800();
    virtual void unknown808();
    virtual void unknown810();
    virtual void unknown818();
    virtual void unknown820();
    virtual void unknown828();
    virtual void unknown830();
    virtual void unknown838();
    virtual void unknown840();
    virtual void unknown848();
    virtual void unknown850();
    virtual void unknown858();
    virtual void unknown860();
    virtual void unknown868();
    virtual void unknown870();
    virtual void unknown878();
    virtual void unknown880();
    virtual void unknown888();
    virtual void unknown890();
    virtual void unknown898();
    virtual void unknown8a0();
    virtual void unknown8a8();
    virtual void unknown8b0();
    virtual void unknown8b8();
    virtual void unknown8c0();
    virtual bool DrinkPotion(AlchemyItem* apPotion, unsigned int auiStackID);   // slot 281 (+0x8c8)

    bool CanCastAllWornEnchantments(TESBoundObject* apObject, const ExtraDataList* apExtra);
    void CheckEquipWornEnchantment(const BGSObjectInstance& arObject, const ExtraDataList* apExtra);
    BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(BGSEquipIndex aEquipIndex) const;
    bool EquipAmmo(BGSEquipIndex aEquipIndex);
    void ResetArmorRating();
    void RefreshEquippedActorValueCharge(const BGSObjectInstance& arObject, BGSEquipIndex aEquipIndex);
    BSSoundHandle PlaySoundByEditorName(const char* apEditorID, bool abForce, unsigned int auiFlags, bool abQueue);
    void Eat(TESBoundObject* apObject, unsigned int auiStackID);
    void ForceUpdateCachedMovementType();

protected:
    float CalcEquippedWeight();
    void EquipObject(const BGSObjectInstance& arObject, ObjectEquipParams& arParams);

public:
    unsigned char unknown110[0x1f0];   // 0x110..0x300
    AIProcess* pCurrentProcess;   // 0x300
};

// src: PC_PDB_2019 (PlayerCharacter members used here)
class PlayerCharacter : public Actor
{
public:
    class ScopedInventoryChangeMessageContext
    {
    public:
        ScopedInventoryChangeMessageContext(bool abShowMessages, bool abPlaySounds);
        ~ScopedInventoryChangeMessageContext();

        bool bOldShowMessages;   // 0x0
        bool bOldPlaySounds;   // 0x1
    };

    void UpdateLoadedAmmoRefCount();
    void RefreshMagicForUI();
    void ResetInsufficientChargeMessage(unsigned char aucType);
    void CheckPoisonWeapon(AlchemyItem* apPoison);

    unsigned char unknown308[0xa80];   // 0x308..0xd88
    int iCurrentAmmoCount;   // 0xd88
};

// src: PC_PDB_2019 (FlagRestartMagicShaderForActorFunctor: the actor whose shaders restart)
class FlagRestartMagicShaderForActorFunctor
{
public:
    FlagRestartMagicShaderForActorFunctor(Actor* apActor) : pActor(apActor)
    {
    }

    Actor* pActor;   // 0x0
};

// src: PC_PDB_2019 (ProcessLists member used here)
class ProcessLists
{
public:
    template<class TFunctor> void ForEachMagicTempEffect(TFunctor& arFunctor) const;
};

// src: PC_PDB_2019 (FavoritesManager member used here)
class FavoritesManager
{
public:
    void ClearCurrentAmmoCount();
};

// src: PC_PDB_2019 (UI, the menu count read here)
class UI
{
public:
    unsigned char unknown000[0x1e0];   // 0x0..0x1e0
    unsigned int uiMenuCount;   // 0x1e0
};

// src: PC_PDB_2019 (ActorValue, the value read here)
class ActorValue
{
public:
    unsigned char unknown000[0x298];   // 0x0..0x298
    ActorValueInfo* pAmmoWeightAV;   // 0x298
};

namespace ActorItemEquipped
{
    void NotifyOfEquip(const TESBoundObject* apObject, const Actor* apActor);
}

namespace TESObjectREFR_Events
{
    void SendEquip(const NiPointer<TESObjectREFR>& arspActor, unsigned int auiBaseObjectFormID, unsigned short ausUniqueID, unsigned int auiOriginalRefrFormID, bool abEquipped);
}

namespace SendHUDMessage
{
    void ShowHUDMessage(const char* apMessage, const char* apSound, bool abThrottle, bool abWarning);
}

namespace ActorUtils
{
    void CalculateDamageTypeResistances(Actor& arActor);
}

// Q14: stand-in flag accessor of the weapon's instance data (the instance's own data, else the weapon form's)
inline unsigned char GetWeaponFlag3(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon)
{
    return arWeapon.spInstanceData.pPtr ? (unsigned char)static_cast<TESObjectWEAP::InstanceData*>(arWeapon.spInstanceData.pPtr)->bWeaponFlag3 : (unsigned char)static_cast<TESObjectWEAP*>(arWeapon.pObject)->weaponData.bWeaponFlag3;
}

// Q14: the closure of the lambdas passed to the value-pair walks (the actor and the flag they write)
struct EquipValuePairClosure
{
    Actor* pActor;   // 0x0
    bool* pbFlag;   // 0x8
};

void BGSTypedFormValuePair_ForEachPair_lambda_ca9b9bcf(const EquipValuePairClosure& arClosure, BGSTypedFormValuePairArray* apPairs);   // BGSTypedFormValuePair::ForEachPair with the weapon lambda
void BGSTypedFormValuePair_ForEachPair_lambda_f97533fe(const EquipValuePairClosure& arClosure, BGSTypedFormValuePairArray* apPairs);   // BGSTypedFormValuePair::ForEachPair with the armour lambda
BGSKeyword* PowerArmor_GetBatteryKeyword();   // PowerArmor::GetBatteryKeyword

// Q14: stand-in instance-data members read by offset (the weapon's and the armour's value-pair arrays)
struct WeaponInstancePairs
{
    unsigned char unknown000[0xb8];   // 0x0..0xb8
    BGSTypedFormValuePairArray* pPairs;   // 0xb8
};

struct ArmorInstancePairs
{
    unsigned char unknown000[0x38];   // 0x0..0x38
    BGSTypedFormValuePairArray* pPairs;   // 0x38
};

extern BGSInventoryInterface* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;
extern ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern FavoritesManager* BSTSingletonSDMBase_pinstanceS_FavoritesManager;
extern UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern BGSEquipIndex BGSEquipIndex_DEFAULT;
extern BSFixedString FixedStrings_strReloadSpeedMult;
extern BSFixedString FixedStrings_strSightedSpeedMult;
extern NiPointer<PlayerCharacter> pPlayer;
extern SettingT<GameSettingCollection> sCantEquipGeneric;
extern SettingT<GameSettingCollection> sCanNotEquipWornEnchantment;
extern SettingT<GameSettingCollection> sNoEatQuestItem;
extern SettingT<GameSettingCollection> sNoEatItem;

// Q14: stand-in test of a stack's instance data against the object's (the two pointers read before the call)
inline bool IsSameInstance(const TBO_InstanceData* apInstance, const ExtraDataList* apExtra)
{
    return apInstance == apExtra->GetInstanceData();
}

// Q14: the thread's memory context for the equip, restored when the function leaves
class ScopedMemoryContext
{
public:
    ScopedMemoryContext(uint32_t auiContext) : uiPreviousContext(etMemContextS)
    {
        etMemContextS = auiContext;
    }

    ~ScopedMemoryContext()
    {
        etMemContextS = uiPreviousContext;
    }

    uint32_t uiPreviousContext;   // 0x0
};

// src: PC_PDB_2019 0x140dbea80
void Actor::EquipObject(const BGSObjectInstance& arObject, ObjectEquipParams& arParams)
{
    ScopedMemoryContext memoryContext(101);
        const BGSInventoryItem::Stack* pstack;
        TESBoundObject* pinventoryObject = static_cast<TESBoundObject*>(arObject.pObject);   // Q14: the object read before the handle (the PDB lists no such local)
        unsigned short usuniqueInventoryID = 0;
        __declspec(align(8)) unsigned int uioriginalRefrID = 0;   // Q14: the original reference's form id (the PDB lists no such local)
        InventoryInterface::Handle hitem(GetHandle(), pinventoryObject);
        const BGSInventoryItem* pitem = BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface->RequestInventoryItem(hitem.uiID);   // Q14: the item kept for the stack walk (the PDB lists no such local)
        pstack = pitem ? pitem->GetStackAt(arParams.uiStackID) : 0;
        if (!pstack || !IsSameInstance(arObject.spInstanceData.pPtr, pstack->spExtraData.pPtr))
        {
            pstack = 0;
            arParams.uiStackID = 0;
            if (pitem)
            {
                pitem->ForEachStack([&](const BGSInventoryItem::Stack& arStack) -> BSContainer::ForEachResult
                {
                    if (IsSameInstance(arObject.spInstanceData.pPtr, arStack.spExtraData.pPtr))
                    {
                        pstack = &arStack;
                        return BSContainer::kStop;
                    }
                    ++arParams.uiStackID;
                    return BSContainer::kContinue;
                });
            }
            if (!pstack)
                arParams.uiStackID = 0xffffffff;
        }

        if (pstack)
        {
            unsigned int uitemp = 0;
            pstack->spExtraData->GetUniqueID(usuniqueInventoryID, uitemp);
            BSPointerHandleSmartPointer<ObjectRefManager> poriginalRefr(pstack->spExtraData->GetOriginalReferenceHandle());
            if (poriginalRefr)
                uioriginalRefrID = poriginalRefr->GetFormID();
        }


        BGSEquipIndex equipIndex = GetEquipIndex(arParams.pEquipSlot);

        if (arObject.pObject->cFormType == 0x2c && pstack && pstack->spExtraData->HasQuestObjectAlias())
        {
            TESObjectREFR_Events::SendEquip(BSPointerHandleSmartPointer<ObjectRefManager>(GetHandle()), arObject.pObject->GetFormID(), usuniqueInventoryID, uioriginalRefrID, true);
            return;
        }
        if (pstack && pstack->IsFlagSet(3) && !arParams.bForceEquip)
        {
            if (this == pPlayerRefr)
                SendHUDMessage::ShowHUDMessage(sCantEquipGeneric.uValue.str, 0, true, true);
            return;
        }
        if ((unsigned char)(arObject.pObject->cFormType - 0x2b) > 1 && pstack && pstack->IsSlotEquipped(BGSEquipType::GetEquipSlotIndex(arObject, arParams.pEquipSlot)))
            return;
        unsigned int uiCount = GetInventoryObjectCount(static_cast<TESBoundObject*>(arObject.pObject));
        if (!uiCount)
            return;
        {
            {
                if (!arParams.uiNumber && arObject.pObject->cFormType == 0x2c)
                    arParams.uiNumber = uiCount;

                bool buse = false;   // Q14: whether the item is used rather than worn, passed to the pick-up sound (the PDB lists no such local)
                ExtraDataListPointer spextra;   // Q14: the stack's extra data held for the equip (the PDB lists no such local)
                if (pstack)
                    spextra = pstack->spExtraData.pPtr;
                TESBoundObject* object = static_cast<TESBoundObject*>(arObject.pObject);
                switch (arObject.pObject->cFormType)
                {
                case 0x2b:
                    if (CanCastAllWornEnchantments(static_cast<TESBoundObject*>(arObject.pObject), spextra.pPtr))
                    {
                        AddWornItem(static_cast<TESBoundObject*>(arObject.pObject), spextra, arParams.uiNumber, arParams.bForceEquip, equipIndex);
                        FlagRestartMagicShaderForActorFunctor flagRestartForActor(this);
                        BSTSingletonSDMBase_pinstanceS_ProcessLists->ForEachMagicTempEffect(flagRestartForActor);
                        ActorItemEquipped::NotifyOfEquip(static_cast<TESBoundObject*>(arObject.pObject), this);
                        BGSObjectInstanceT<TESObjectWEAP> weapon = GetCurrentWeapon(equipIndex);
                        if (weapon.pObject)
                        {
                            CheckEquipWornEnchantment(weapon, spextra.pPtr);
                            TESAmmo* pammo = weapon.spInstanceData.pPtr ? static_cast<TESObjectWEAP::InstanceData*>(weapon.spInstanceData.pPtr)->pAmmo : static_cast<TESObjectWEAP*>(weapon.pObject)->weaponData.pAmmo;   // Q14: the ammunition read once for the add (the PDB lists no such local)
                            if (TESAmmo::GetReloadsWithAmmoRef(pammo))
                            {
                                PlayerCharacter::ScopedInventoryChangeMessageContext scopedMessageContext(true, false);
                                AddInventoryItem(pammo, ExtraDataListPointer(), 1, 0, 0, 0);
                            }
                            EquipAmmo(equipIndex);
                            if (TESAmmo::GetReloadsWithAmmoRef(weapon.spInstanceData.pPtr ? static_cast<TESObjectWEAP::InstanceData*>(weapon.spInstanceData.pPtr)->pAmmo : static_cast<TESObjectWEAP*>(weapon.pObject)->weaponData.pAmmo))
                            {
                                if (this == pPlayerRefr)
                                    pPlayer->UpdateLoadedAmmoRefCount();
                            }
                            else if (!GetWeaponFlag3(weapon))
                            {
                                UpdateWeaponAmmoCount(weapon, equipIndex);
                            }
                            if (pCurrentProcess)
                                pCurrentProcess->SetTracerCounter(0);
                        }
                        ResetArmorRating();
                        RefreshEquippedActorValueCharge(arObject, equipIndex);
                        if (this == pPlayerRefr)
                        {
                            pPlayer->iCurrentAmmoCount = -1;
                            BSTSingletonSDMBase_pinstanceS_FavoritesManager->ClearCurrentAmmoCount();
                            if (weapon.pObject)
                            {
                                float fspeed = weapon.spInstanceData.pPtr ? static_cast<TESObjectWEAP::InstanceData*>(weapon.spInstanceData.pPtr)->fSpeed : static_cast<TESObjectWEAP*>(weapon.pObject)->weaponData.fSpeed;   // Q14: the speed read before the actor value (the PDB lists no such local)
                                const ActorValueInfo& rinfo = *BSTSingletonImplicit<ActorValue>::QInstance().pAmmoWeightAV;   // Q14: the actor value looked up before the call
                                float fmult = GetActorValue(rinfo);
                                pPlayer->SetGraphVariable(FixedStrings_strReloadSpeedMult, (fmult + 1.0f) * fspeed);
                                float fzoom = (weapon.spInstanceData.pPtr && static_cast<TESObjectWEAP::InstanceData*>(weapon.spInstanceData.pPtr)->pZoomData) ? static_cast<TESObjectWEAP::InstanceData*>(weapon.spInstanceData.pPtr)->pZoomData->fOverlayFOVMult : (static_cast<TESObjectWEAP*>(weapon.pObject)->weaponData.pZoomData ? static_cast<TESObjectWEAP*>(weapon.pObject)->weaponData.pZoomData->fOverlayFOVMult : 0.25f);
                                pPlayer->SetGraphVariable(FixedStrings_strSightedSpeedMult, fzoom);
                            }
                            pPlayer->RefreshMagicForUI();
                        }
                    }
                    else if (this == pPlayerRefr)
                    {
                        SendHUDMessage::ShowHUDMessage(sCanNotEquipWornEnchantment.uValue.str, 0, true, true);
                        return;
                    }
                    if (pstack)
                    {
                        TESForm* pform = arObject.pObject;
                        BGSObjectInstance weap(pform, pstack->spExtraData->GetInstanceData());
                        bool bflag = true;   // Q14: the flag the lambda writes (the PDB lists no such local)
                        if (weap.spInstanceData.pPtr)
                        {
                            BGSTypedFormValuePairArray* ppairs = reinterpret_cast<WeaponInstancePairs*>(weap.spInstanceData.pPtr)->pPairs;
                            EquipValuePairClosure cl;
                            cl.pbFlag = &bflag;
                            cl.pActor = this;
                            BGSTypedFormValuePair_ForEachPair_lambda_ca9b9bcf(cl, ppairs);
                        }
                    }
                    else
                    {
                        bool bflag = true;   // Q14: the flag the lambda writes (the PDB lists no such local)
                        TBO_InstanceData* pdata = static_cast<TESBoundObject*>(arObject.pObject)->GetBaseInstanceData();
                        if (pdata)
                        {
                            EquipValuePairClosure cl = { this, &bflag };
                            BGSTypedFormValuePair_ForEachPair_lambda_ca9b9bcf(cl, reinterpret_cast<WeaponInstancePairs*>(pdata)->pPairs);
                        }
                    }
                    break;

                case 0x33:
                    AddWornItem(static_cast<TESBoundObject*>(arObject.pObject), spextra, arParams.uiNumber, arParams.bForceEquip, BGSEquipIndex_DEFAULT);
                    ActorItemEquipped::NotifyOfEquip(static_cast<TESBoundObject*>(arObject.pObject), this);
                    pPlayer->ResetInsufficientChargeMessage(0xff);
                    ResetArmorRating();
                    break;

                case 0x1d:
                {
                    ResetArmorRating();
                    bool bcanCast = CanCastAllWornEnchantments(static_cast<TESBoundObject*>(arObject.pObject), spextra.pPtr);   // Q14: the enchantment test kept for the message below (the PDB lists no such local)
                    if (bcanCast)
                    {
                        if (arParams.uiNumber > 1)
                            arParams.uiNumber = 1;
                        if (AddWornItem(static_cast<TESBoundObject*>(arObject.pObject), spextra, arParams.uiNumber, arParams.bForceEquip, equipIndex))
                        {
                            BGSObjectInstance armor = GetEquippedObject(static_cast<TESBoundObject*>(arObject.pObject));
                            if (armor.pObject)
                            {
                                CheckEquipWornEnchantment(armor, spextra.pPtr);
                                FlagRestartMagicShaderForActorFunctor flagRestartForActor(this);
                                BSTSingletonSDMBase_pinstanceS_ProcessLists->ForEachMagicTempEffect(flagRestartForActor);
                            }
                            ActorItemEquipped::NotifyOfEquip(static_cast<TESBoundObject*>(arObject.pObject), this);
                        }
                    }
                    if (this == pPlayerRefr)
                    {
                        pPlayer->RefreshMagicForUI();
                        if (!bcanCast)
                        {
                            SendHUDMessage::ShowHUDMessage(sCanNotEquipWornEnchantment.uValue.str, 0, true, true);
                            return;
                        }
                    }
                    ActorUtils::CalculateDamageTypeResistances(*this);
                    TESForm* pform = arObject.pObject;
                    BGSObjectInstance armorInstance(pform, pstack->spExtraData->GetInstanceData());
                    bool bflag = true;   // Q14: the flag the lambda writes (the PDB lists no such local)
                    if (armorInstance.spInstanceData.pPtr)
                    {
                        BGSTypedFormValuePairArray* ppairs = reinterpret_cast<ArmorInstancePairs*>(armorInstance.spInstanceData.pPtr)->pPairs;
                        EquipValuePairClosure cl;
                        cl.pbFlag = &bflag;
                        cl.pActor = this;
                        BGSTypedFormValuePair_ForEachPair_lambda_f97533fe(cl, ppairs);
                    }
                    break;
                }

                case 0x22:
                    PlaySoundByEditorName("ITMTorchHeldEquip", false, ((this == pPlayerRefr && BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->uiMenuCount > 0) ? 2 : 0) | 0x10, true);
                    AddWornItem(static_cast<TESBoundObject*>(arObject.pObject), spextra, arParams.uiNumber, arParams.bForceEquip, equipIndex);
                    ActorItemEquipped::NotifyOfEquip(static_cast<TESBoundObject*>(arObject.pObject), this);
                    break;

                case 0x2c:
                    AddWornItem(static_cast<TESBoundObject*>(arObject.pObject), spextra, arParams.uiNumber, arParams.bForceEquip, equipIndex);
                    ActorItemEquipped::NotifyOfEquip(static_cast<TESBoundObject*>(arObject.pObject), this);
                    if (pCurrentProcess)
                        pCurrentProcess->SetCurrentAmmo(equipIndex, static_cast<TESAmmo*>(arObject.pObject));
                    break;

                case 0x1a:
                    if (!spextra.pPtr || !spextra->HasQuestObjectAlias())
                    {
                        AddWornItem(static_cast<TESBoundObject*>(arObject.pObject), spextra, arParams.uiNumber, arParams.bForceEquip, equipIndex);
                        ActorItemEquipped::NotifyOfEquip(static_cast<TESBoundObject*>(arObject.pObject), this);
                    }
                    else if (this == pPlayerRefr)
                    {
                        SendHUDMessage::ShowHUDMessage(sNoEatQuestItem.uValue.str, 0, true, true);
                    }
                    break;

                case 0x21:
                {
                    TESObjectREFR_Events::SendEquip(BSPointerHandleSmartPointer<ObjectRefManager>(GetHandle()), object->GetFormID(), usuniqueInventoryID, uioriginalRefrID, true);
                    if (spextra.pPtr && spextra->HasQuestObjectAlias())
                    {
                        if (this == pPlayerRefr)
                            SendHUDMessage::ShowHUDMessage(sNoEatQuestItem.uValue.str, 0, true, true);
                        return;
                    }
                    unsigned short usuniqueID = 0;
                    if (spextra.pPtr)
                    {
                        unsigned int uioldbaseID = 0;
                        spextra->GetUniqueID(usuniqueID, uioldbaseID);
                        BSPointerHandleSmartPointer<ObjectRefManager> poriginalRef(spextra->GetOriginalReferenceHandle());
                    }
                    Eat(static_cast<TESBoundObject*>(arObject.pObject), arParams.uiStackID);
                    PlayPickUpSound(static_cast<TESBoundObject*>(arObject.pObject), true, true);
                    ActorItemEquipped::NotifyOfEquip(static_cast<TESBoundObject*>(arObject.pObject), this);
                    return;
                }

                case 0x30:
                {
                    AlchemyItem* ppotion = static_cast<AlchemyItem*>(object);   // Q14: the object as a potion (the PDB lists no such local)
                    if (ppotion && ppotion->HasKeyword(PowerArmor_GetBatteryKeyword(), 0))
                    {
                        if (this == pPlayerRefr)
                            SendHUDMessage::ShowHUDMessage(sNoEatItem.uValue.str, 0, true, true);
                    }
                    else if (spextra.pPtr && spextra->HasQuestObjectAlias())
                    {
                        if (this == pPlayerRefr)
                            SendHUDMessage::ShowHUDMessage(sNoEatQuestItem.uValue.str, 0, true, true);
                    }
                    else
                    {
                        unsigned short usuniqueID = 0;
                        if (spextra.pPtr)
                        {
                            unsigned int uioldbaseID = 0;
                            spextra->GetUniqueID(usuniqueID, uioldbaseID);
                            BSPointerHandleSmartPointer<ObjectRefManager> poriginalRef(spextra->GetOriginalReferenceHandle());
                        }
                        buse = true;
                        if (ppotion)
                        {
                            if (ppotion->IsPoison())
                            {
                                if (this == pPlayerRefr)
                                {
                                    pPlayer->CheckPoisonWeapon(ppotion);
                                    return;
                                }
                            }
                            else
                            {
                                TESObjectREFR_Events::SendEquip(BSPointerHandleSmartPointer<ObjectRefManager>(GetHandle()), arObject.pObject->GetFormID(), usuniqueInventoryID, uioriginalRefrID, true);
                                if (DrinkPotion(ppotion, arParams.uiStackID))
                                {
                                    PlayPickUpSound(static_cast<TESBoundObject*>(arObject.pObject), true, true);
                                    ActorItemEquipped::NotifyOfEquip(static_cast<TESBoundObject*>(arObject.pObject), this);
                                }
                                return;
                            }
                        }
                    }
                    break;
                }

                default:
                    if (this == pPlayerRefr)
                        SendHUDMessage::ShowHUDMessage(sCantEquipGeneric.uValue.str, 0, true, true);
                    break;

                case 0x1e:
                case 0x32:
                    break;
                }

                if (this == pPlayerRefr && arParams.bPlayEquipSounds)
                    PlayPickUpSound(static_cast<TESBoundObject*>(arObject.pObject), true, buse);
                CalcEquippedWeight();
                ForceUpdateCachedMovementType();
                if (arObject.pObject)
                    TESObjectREFR_Events::SendEquip(BSPointerHandleSmartPointer<ObjectRefManager>(GetHandle()), arObject.pObject->GetFormID(), usuniqueInventoryID, uioriginalRefrID, true);
            }
        }
}
