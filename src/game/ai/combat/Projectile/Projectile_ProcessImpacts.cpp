// src: PC_PDB_2019 0x140fcc660
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BaseFormComponent.h"
#include "CHUNK_ID.h"
#include "ENUM_FORM_ID.h"
#include "NiObject.h"
#include "TESFileContainer.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "NiTransform.h"
#include "NiPointer.h"
#include "BSHandleRefObject.h"
#include "BSFixedString.h"
#include "BSReadWriteLock.h"
#include "BSExtraData.h"
#include "BSIntrusiveRefCounted.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "ActorValueOwner.h"
#include "ActorValue.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "IAnimationGraphManagerHolder.h"
#include "IKeywordFormBase.h"
#include "OBJ_REFR.h"
#include "BSTSmartPointer_ExtraDataList_BSTSmartPointerIntrusiveRefCoun_02fcbc.h"
#include "shared/HandleManager.h"
#include "shared/BGSEquipIndex.h"

class BGSLoadFormBuffer;
class BGSPreviewTransform;
class BGSSaveFormBuffer;
class BGSSoundTagComponent;
struct FORM;
struct FORM_GROUP;
class TBO_InstanceData;
class TESBoundObject;
class TESFile;
class TESObjectREFR;
namespace BGSMod { namespace Template {
    class Items;
}}
template<class T0, class T1> struct BSTDefaultScatterTable;
template<class T0, class T1, template<class, class> class T2> class BSTHashMap;

// shared/formcomponents/tesform.h:263  (size 0x20)
class TESForm : public BaseFormComponent
{
public:
    // virtual functions in vftable order (the overrides and new slots of this class)
    virtual ~TESForm();   // slot 0 (+0x0)
    virtual void InitializeDataComponent();   // slot 2 (+0x10)
    virtual void ClearDataComponent();   // slot 3 (+0x18)
    virtual void CopyComponent(BaseFormComponent * apCopyFC);   // slot 6 (+0x30)
    virtual void InitializeData();   // slot 7 (+0x38), named from 44 derived overrides
    virtual void ClearData();   // slot 8 (+0x40)
    virtual bool Load(TESFile * __formal);   // slot 9 (+0x48)
    virtual bool LoadPartial(TESFile * __formal);   // slot 10 (+0x50)
    virtual bool LoadEdit(TESFile * apFile);   // slot 11 (+0x58)
    virtual TESForm * CreateDuplicateForm(bool abCreateEditorID, BSTHashMap<TESForm *,TESForm *,BSTDefaultScatterTable> * apCopyMap);   // slot 12 (+0x60)
    virtual bool AddChange(int aiChangeFlags);   // slot 13 (+0x68)
    virtual void RemoveChange(int aiChangeFlags);   // slot 14 (+0x70)
    virtual bool FindInFileFast(TESFile * apFile);   // slot 15 (+0x78), named from TESQuest, TESObjectCELL, BGSLocation, TESNPC and TESWorldSpace overrides
    virtual bool CheckSaveGame(BGSSaveFormBuffer * __formal) const;   // slot 16 (+0x80)
    virtual void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer);   // slot 17 (+0x88)
    virtual void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);   // slot 18 (+0x90)
    virtual void InitLoadGame(BGSLoadFormBuffer * apBuffer);   // slot 19 (+0x98), named from 4 derived overrides (the rest fold it with Revert)
    virtual void FinishLoadGame(BGSLoadFormBuffer * __formal);   // slot 20 (+0xa0)
    virtual void Revert(BGSLoadFormBuffer * __formal);   // slot 21 (+0xa8), named from 70 derived overrides
    virtual void InitItemImpl();   // slot 22 (+0xb0)
    virtual TESFile * GetRevertFile() const;   // slot 23 (+0xb8)
    virtual TESFile * GetDescriptionOwnerFile() const;   // slot 24 (+0xc0)
    virtual ENUM_FORM_ID GetSavedFormType() const;   // slot 25 (+0xc8)
    virtual void GetFormDetailedString(char * apDest, unsigned int auiSize) const;   // slot 26 (+0xd0)
    virtual bool GetKnown() const;   // slot 27 (+0xd8)
    virtual bool GetRandomAnim() const;   // slot 28 (+0xe0)
    virtual bool GetPlayable(TBO_InstanceData const * __formal) const;   // slot 29 (+0xe8)
    virtual bool IsHeadingMarker() const;   // slot 30 (+0xf0)
    virtual bool IsHeadtrackMarker() const;   // slot 31 (+0xf8)
    virtual bool GetDangerous() const;   // slot 32 (+0x100)
    virtual bool QHasCurrents() const;   // slot 33 (+0x108)
    virtual bool GetObstacle() const;   // slot 34 (+0x110)
    virtual bool QIsLODLandObject() const;   // slot 35 (+0x118)
    virtual bool GetOnLocalMap() const;   // slot 36 (+0x120)
    virtual bool GetMustUpdate() const;   // slot 37 (+0x128)
    virtual void SetOnLocalMap(bool abVal);   // slot 38 (+0x130)
    virtual bool GetIgnoredBySandbox() const;   // slot 39 (+0x138)
    virtual void SetDelete(bool abDeleted);   // slot 40 (+0x140)
    virtual void SetAltered(bool abAltered);   // slot 41 (+0x148)
    virtual void SaveObjectBound();   // slot 42 (+0x150)
    virtual void LoadObjectBound(TESFile * __formal);   // slot 43 (+0x158)
    virtual void SavePreviewTransform(CHUNK_ID __formal);   // slot 44 (+0x160)
    virtual void LoadPreviewTransform(TESFile * __formal);   // slot 45 (+0x168)
    virtual bool IsBoundObject() const;   // slot 46 (+0x170)
    virtual bool IsObject() const;   // slot 47 (+0x178)
    virtual bool IsMagicItem() const;   // slot 48 (+0x180)
    virtual bool IsWater() const;   // slot 49 (+0x188)
    // overloads: declared in reverse so that VC++ 2012 puts the const form in slot 50, as in the game's vftable (9 Dec 2026)
    virtual TESObjectREFR * IsReference();   // slot 51 (+0x198)
    virtual TESObjectREFR const * IsReference() const;   // slot 50 (+0x190)
    virtual unsigned int GetRefCount() const;   // slot 52 (+0x1a0)
    virtual char const * GetTextForParsedSubTag(BSFixedString const & aSubTag) const;   // slot 53 (+0x1a8)
    virtual void Copy(TESForm * apCopy);   // slot 54 (+0x1b0)
    virtual bool BelongsInGroup(FORM *, bool, bool);   // slot 55 (+0x1b8)
    virtual void CreateGroupData(FORM * apOutGroupFORM, FORM_GROUP * apParentGroup);   // slot 56 (+0x1c0)
    virtual unsigned int GetFormEditorIDLength() const;   // slot 57 (+0x1c8)
    virtual char const * GetFormEditorID() const;   // slot 58 (+0x1d0)
    virtual bool SetFormEditorID(char const * __formal);   // slot 59 (+0x1d8)
    virtual bool IsParentForm();   // slot 60 (+0x1e0), named from TESQuest, TESObjectCELL, TESTopic and TESWorldSpace overrides
    virtual bool IsParentFormTree();   // slot 61 (+0x1e8)
    virtual bool IsFormTypeChild(unsigned char __formal);   // slot 62 (+0x1f0)
    virtual bool LoopingActivate(TESObjectREFR * apItemActivated, TESObjectREFR * apActionRef);   // slot 63 (+0x1f8)
    virtual bool Activate(TESObjectREFR *, TESObjectREFR *, TESBoundObject *, int);   // slot 64 (+0x200)
    virtual void SetFormID(unsigned int aiID, bool abUpdateFile);   // slot 65 (+0x208)
    virtual char const * GetObjectTypeName() const;   // slot 66 (+0x210)
    virtual bool QAvailableInGame() const;   // slot 67 (+0x218)
    virtual BGSMod::Template::Items * GetObjectTemplate();   // slot 68 (+0x220)
    virtual BGSPreviewTransform * GetPreviewTransform();   // slot 69 (+0x228)
    virtual BGSSoundTagComponent * GetSoundTagComponent();   // slot 70 (+0x230)
    virtual unsigned int GetFilledSlots() const;   // slot 71 (+0x238)
    virtual unsigned int GetFilledSlotsImpl() const;   // slot 72 (+0x240), named from TESAmmo and TESObjectWEAP overrides
    virtual float GetDesirability(TBO_InstanceData *, TESForm const *) const;   // slot 73 (+0x248)
    TESFileContainer SourceFiles;   // 0x8
    unsigned int iFormFlags;   // 0x10
    unsigned int iFormID;   // 0x14
    unsigned int GetFormID() const { return iFormID; }   // kept copy 0x1400234c0 (10 Dec 2026, RedWatchWanderer)
    unsigned short sInGameFormFlags;   // 0x18
    unsigned char cFormType;   // 0x1a
    unsigned char pad_001b[0x5];
    bool GetDisabledOrDeleted() const;   // 0x140023470
};

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>: the bits and the null handle)
template<int V0, int V1> class BSUntypedPointerHandle;

template<> class BSUntypedPointerHandle<21,5>
{
public:
    bool operator==(const BSUntypedPointerHandle<21,5>& kRhs) const { return iBits == kRhs.iBits; }
    bool operator!=(const BSUntypedPointerHandle<21,5>& kRhs) const { return iBits != kRhs.iBits; }

    static const BSUntypedPointerHandle<21,5> hNull;

    unsigned int iBits;   // 0x0
};

template<class T0, class T1> class BSPointerHandle : public T1
{
public:
};

class TESObjectREFR;
class Actor;
class Projectile;
class MagicItem;
class MagicCaster;
class TESBoundObject;
class ActorValueInfo;
class BGSSoundDescriptorForm;
class BGSBodyPartData;
class BGSImpactData;
class BGSDecalGroup;
class EnchantmentItem;
class PlayerCharacter;
class MagicItemTraversalFunctor;
class TESObjectCELL;
class BGSInventoryList;
struct LOADED_REF_DATA;
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent {
    struct Event;
}
namespace ActorValueEvents {
    struct ActorValueChangedEvent;
}

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > ObjectRefHandle;

// src: PDB 1.10.155 (the class template, its nested class Entry: the members, IsValid, QAge and IsInUse with their
// parameters); the bodies as the game's own copies of the 21 / 5 instance (0x14000af40, 0x14000afc0, 0x14000aee0) have them
template <class TUntyped>
class BSPointerHandleManager
{
public:
    class Entry
    {
    public:
        bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3e00000; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }

        unsigned int iHandleEntryBits;          // 00
        NiPointer<BSHandleRefObject> spPointer;  // 08
    };
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries (src: PDB 1.10.155), the handle table: one
// instance of a class-template static the shared map does not name, read through its placeholder
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// src: PDB 1.10.155 (the interface: both GetSmartPointer overloads and their parameters)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& aHandle,
                                NiPointer<TESObjectREFR>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& aHandle,
                                NiPointer<TESObjectREFR>& spSmartPointerOut);
};

typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> RefHandleManager;

// RTTI at the NiAVObject vtable (0x142e150a8) establishes the base chain.
// Only the prefix through the world transform is needed here.
class NiObjectNET : public NiObject
{
public:
    uint64_t m_kName_pData;
    uint64_t m_spControllers_m_pObject;
    uint64_t pExtra;
    uint64_t unknown028;
};

class NiAVObject : public NiObjectNET
{
public:
    NiTransform kLocal;   // 0x30
    NiTransform kWorld;   // 0x70
};

class BSUtilities
{
public:
    static NiAVObject* GetObjectByName(NiAVObject* apRoot, const BSFixedString& arName, bool abTryBSX, bool abDontAttach);
};

// src: Havok 2014.1.0 SDK, hknpBody (the flags at their offset)
class hknpBody
{
public:
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
    uint64_t unknown018;
    uint64_t unknown020;
    uint64_t unknown028;
    uint64_t unknown030;
    uint64_t unknown038;
    unsigned int m_flags;   // 0x40
};

// src: Havok 2014.1.0 SDK, hknpBodyId
struct hknpBodyId
{
    hknpBodyId() {}
    unsigned int m_serialAndIndex;
};

// Base chain from the bhkNPCollisionObject vtable at 0x142e3dfd8.
// ProcessImpacts reads the scene object at offset 0x10.
class NiCollisionObject : public NiObject
{
public:
    NiAVObject* GetSceneObject() const { return pSceneObject; }
    NiAVObject* pSceneObject;   // 0x10
};

class bhkNPCollisionObjectBase : public NiCollisionObject {};

class bhkNPCollisionObject : public bhkNPCollisionObjectBase
{
public:
    const hknpBody* GetBody() const;
    hknpBodyId GetBodyId() const;
};

// src: PC_PDB_2019 (bhkCollisionQueryResultHandle: the query id, invalid when all bits are set)
struct bhkCollisionQueryResultHandle
{
    bool IsValid() const { return uiID != 0xffffffffffffffffULL; }

    uint64_t uiID;
};

// src: PC_PDB_2019 (BGSMaterialType: the material id)
class BGSMaterialType
{
public:
    uint64_t unknown000;
    uint64_t SourceFiles_pArray;
    uint64_t unknown010;
    uint64_t unknown018;
    uint64_t unknown020;
    uint64_t BreakableFXModel_cModel_pData;
    uint64_t BreakableFXModel_pTexturesA;
    uint64_t BreakableFXModel_pMaterialsA;
    uint64_t BreakableFXModel_pAddonsA;
    uint64_t unknown048;
    uint64_t pParentType;
    uint64_t pHavokImpactDataSet;
    uint64_t MaterialName_pData;
    unsigned int uiMaterialID;   // 0x68
};

class BGSImpactDataSet
{
public:
    BGSImpactData* GetImpactData(const BGSMaterialType* apMaterial);
};

class EffectSetting
{
public:
    BGSImpactDataSet* GetImpactDataSet(bool abAlternate);
};

// src: PC_PDB_2019 (TBO_InstanceData: the reference count, the enchantments and the impact data set)
class TBO_InstanceData : public BSIntrusiveRefCounted
{
public:
    virtual ~TBO_InstanceData();
    virtual void VirtualSlot008();
    virtual void VirtualSlot010();
    virtual void VirtualSlot018();
    virtual void VirtualSlot020();
    virtual void VirtualSlot028();
    virtual void VirtualSlot030();
    virtual BSTArray<EnchantmentItem*, BSTArrayHeapAllocator>* GetEnchantmentArray();   // slot 7 (+0x38)

    uint64_t unknown010;
    uint64_t unknown018;
    uint64_t unknown020;
    uint64_t unknown028;
    uint64_t unknown030;
    uint64_t unknown038;
    uint64_t unknown040;
    uint64_t unknown048;
    uint64_t unknown050;
    BGSImpactDataSet* pImpactDataSet;   // 0x58
};

// src: PC_PDB_2019 (BSTSmartPointer<TBO_InstanceData>: the intrusive release)
class InstanceDataPointer
{
public:
    ~InstanceDataPointer()
    {
        TBO_InstanceData* data = pPtr;
        if (data && data->DecRef() == 0)
        {
            delete data;
        }
    }

    TBO_InstanceData* pPtr;   // 0x0
};

// src: PC_PDB_2019 (BGSObjectInstance: the object and its instance data)
class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);

    TESForm* pObject;                      // 0x0
    InstanceDataPointer spInstanceData;    // 0x8
};

template<class T> class BGSObjectInstanceT : public BGSObjectInstance
{
};


// src: PC_PDB_2019 (TESBoundObject: the base instance data slot)
class TESBoundObject : public TESForm
{
public:
    virtual void VirtualSlot250();   // slot 74 (+0x250)
    virtual void VirtualSlot258();   // slot 75 (+0x258)
    virtual void VirtualSlot260();   // slot 76 (+0x260)
    virtual void VirtualSlot268();   // slot 77 (+0x268)
    virtual void VirtualSlot270();   // slot 78 (+0x270)
    virtual void VirtualSlot278();   // slot 79 (+0x278)
    virtual void VirtualSlot280();   // slot 80 (+0x280)
    virtual void VirtualSlot288();   // slot 81 (+0x288)
    virtual void VirtualSlot290();   // slot 82 (+0x290)
    virtual void VirtualSlot298();   // slot 83 (+0x298)
    virtual void VirtualSlot2a0();   // slot 84 (+0x2a0)
    virtual void VirtualSlot2a8();   // slot 85 (+0x2a8)
    virtual void VirtualSlot2b0();   // slot 86 (+0x2b0)
    virtual TBO_InstanceData* GetBaseInstanceData();   // slot 87 (+0x2b8)
};

// src: PC_PDB_2019 (TESObjectWEAP: the impact data set at its offset)
class TESObjectWEAP : public TESBoundObject
{
public:
    uint64_t unknown020;
    uint64_t unknown028;
    uint64_t unknown030;
    uint64_t ObjectTemplate_ItemA_pBuffer;
    uint64_t unknown040;
    uint64_t unknown048;
    uint64_t unknown050;
    uint64_t PreviewTransform_pTransform;
    uint64_t SoundTagComponent;
    uint64_t unknown068;
    uint64_t strFullName_StringData_pData;
    uint64_t unknown078;
    uint64_t cModel_pData;
    uint64_t pTexturesA;
    uint64_t pMaterialsA;
    uint64_t pAddonsA;
    uint64_t unknown0a0;
    uint64_t pSwapForm;
    uint64_t unknown0b0;
    uint64_t unknown0b8;
    uint64_t TextureName_pData;
    uint64_t unknown0c8;
    uint64_t pFormEnchanting;
    uint64_t unknown0d8;
    uint64_t unknown0e0;
    uint64_t pData;
    uint64_t unknown0f0;
    uint64_t pEquipSlot;
    uint64_t unknown100;
    uint64_t unknown108;
    uint64_t unknown110;
    uint64_t Icon_TextureName_pData;
    uint64_t unknown120;
    uint64_t pPickupSound;
    uint64_t pPutdownSound;
    uint64_t unknown138;
    uint64_t pBlockBashImpactDataSet;
    uint64_t pAltBlockMaterialType;
    uint64_t unknown150;
    uint64_t unknown158;
    uint64_t pKeywordsA;
    uint64_t unknown168;
    uint64_t unknown170;
    uint64_t unknown178;
    uint64_t unknown180;
    uint64_t unknown188;
    uint64_t pInstanceNamingRules;
    uint64_t unknown198;
    uint64_t unknown1a0;
    uint64_t WeaponData_pAttackSound;
    uint64_t WeaponData_pAttackSound2D;
    uint64_t WeaponData_pAttackLoop;
    uint64_t WeaponData_pAttackFailSound;
    uint64_t WeaponData_pIdleSound;
    uint64_t WeaponData_pEquipSound;
    uint64_t WeaponData_pUnEquipSound;
    uint64_t WeaponData_pFastEquipSound;
    uint64_t WeaponData_pBlockBashData;
    BGSImpactDataSet* pImpactDataSet;   // 0x1f0
};

// src: PC_PDB_2019 (BGSProjectile: the projectile flags)
class BGSProjectile : public TESBoundObject
{
public:
    BGSSoundDescriptorForm* GetRicochetSound() const;

    uint64_t unknown020;
    uint64_t unknown028;
    uint64_t unknown030;
    uint64_t ObjectTemplate_ItemA_pBuffer;
    uint64_t unknown040;
    uint64_t unknown048;
    uint64_t unknown050;
    uint64_t PreviewTransform_pTransform;
    uint64_t SoundTagComponent;
    uint64_t unknown068;
    uint64_t strFullName_StringData_pData;
    uint64_t unknown078;
    uint64_t cModel_pData;
    uint64_t pTexturesA;
    uint64_t pMaterialsA;
    uint64_t pAddonsA;
    uint64_t unknown0a0;
    uint64_t unknown0a8;
    uint64_t unknown0b0;
    uint64_t pData;
    unsigned int iFlags;   // 0xc0
};

// src: PC_PDB_2019 (BGSExplosion: the explosion flags)
class BGSExplosion
{
public:
    uint64_t unknown000;
    uint64_t SourceFiles_pArray;
    uint64_t unknown010;
    uint64_t unknown018;
    uint64_t unknown020;
    uint64_t unknown028;
    uint64_t unknown030;
    uint64_t ObjectTemplate_ItemA_pBuffer;
    uint64_t unknown040;
    uint64_t unknown048;
    uint64_t unknown050;
    uint64_t PreviewTransform_pTransform;
    uint64_t SoundTagComponent;
    uint64_t unknown068;
    uint64_t strFullName_StringData_pData;
    uint64_t unknown078;
    uint64_t cModel_pData;
    uint64_t pTexturesA;
    uint64_t pMaterialsA;
    uint64_t pAddonsA;
    uint64_t unknown0a0;
    uint64_t unknown0a8;
    uint64_t pFormEnchanting;
    uint64_t unknown0b8;
    uint64_t unknown0c0;
    uint64_t unknown0c8;
    uint64_t pFormImageSpaceModifying;
    uint64_t Data_pLight;
    uint64_t Data_pSound1;
    uint64_t Data_pSound2;
    uint64_t Data_pImpactDataSet;
    uint64_t Data_pImpactPlacedObject;
    uint64_t Data_pSpawnProjectile;
    uint64_t unknown108;
    uint64_t unknown110;
    uint64_t unknown118;
    uint64_t unknown120;
    uint64_t unknown128;
    unsigned int Data_fVerticalOffsetMult;
    unsigned int iFlags;   // 0x134
};

// src: PC_PDB_2019 (MagicItem: the casting type and the delivery)
class MagicItem : public TESBoundObject
{
public:
    virtual void VirtualSlot2c0();   // slot 88 (+0x2c0)
    virtual void VirtualSlot2c8();   // slot 89 (+0x2c8)
    virtual void VirtualSlot2d0();   // slot 90 (+0x2d0)
    virtual void VirtualSlot2d8();   // slot 91 (+0x2d8)
    virtual void VirtualSlot2e0();   // slot 92 (+0x2e0)
    virtual void VirtualSlot2e8();   // slot 93 (+0x2e8)
    virtual void VirtualSlot2f0();   // slot 94 (+0x2f0)
    virtual void VirtualSlot2f8();   // slot 95 (+0x2f8)
    virtual void VirtualSlot300();   // slot 96 (+0x300)
    virtual void VirtualSlot308();   // slot 97 (+0x308)
    virtual void VirtualSlot310();   // slot 98 (+0x310)
    virtual void VirtualSlot318();   // slot 99 (+0x318)
    virtual void VirtualSlot320();   // slot 100 (+0x320)
    virtual void VirtualSlot328();   // slot 101 (+0x328)
    virtual void VirtualSlot330();   // slot 102 (+0x330)
    virtual void VirtualSlot338();   // slot 103 (+0x338)
    virtual void VirtualSlot340();   // slot 104 (+0x340)
    virtual unsigned int GetCastingType() const;   // slot 105 (+0x348)
    virtual void VirtualSlot350();
    virtual unsigned int GetDelivery() const;      // slot 107 (+0x358)

    void Traverse(MagicItemTraversalFunctor& arFunctor) const;
};

class EnchantmentItem : public MagicItem
{
};

// src: PC_PDB_2019 (TESEnchantableForm: the enchantment)
class TESEnchantableForm : public BaseFormComponent
{
public:
    EnchantmentItem* pFormEnchanting;   // 0x8
};

// MagicItemTraversalFunctor initializes an 8-byte result at +8 (0x140079f20).
// Its visitors use this as a float (0x140fd7af0) or an integer (0x14007a710).
class EffectItem;
namespace BSContainer { enum ForEachResult { kStop, kContinue }; }

class MagicItemTraversalFunctor
{
public:
    MagicItemTraversalFunctor() : result() {}
    virtual ~MagicItemTraversalFunctor() {}
    virtual BSContainer::ForEachResult operator()(EffectItem* effect) = 0;

    union Result
    {
        float fValue;
        int iValue;
        void* pValue;
    } result;
};

class HealthDamageFunctor : public MagicItemTraversalFunctor
{
public:
    HealthDamageFunctor(TESObjectREFR* apCaster, TESObjectREFR* apTarget)
        : pCaster(apCaster), pTarget(apTarget) {}
    virtual BSContainer::ForEachResult operator()(EffectItem* effect);

    TESObjectREFR* pCaster;     // 0x10
    TESObjectREFR* pTarget;     // 0x18
};

// src: PC_PDB_2019 (BaseExtraList: GetExtraData)
class BaseExtraList
{
public:
    BSExtraData* GetExtraData(unsigned char aucType) const;

    uint64_t pHead;
    uint64_t ppTail;
    uint64_t pFlags;
};

// src: PC_PDB_2019 (ExtraDataList: the extra list and its lock)
class ExtraDataList
{
public:
    uint64_t unknown000;
    BaseExtraList kExtraList;       // 0x8
    BSReadWriteLock kExtraRWLock;   // 0x20
};

// src: PC_PDB_2019 (BSAutoReadLock: a read lock held for a scope)
class BSAutoReadLock
{
public:
    BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
        {
            pLock->UnlockRead();
        }
    }

    BSReadWriteLock* pLock;
};

// src: PC_PDB_2019 (ExtraObjectBreakable::DamageBodyHealth)
class ExtraObjectBreakable : public BSExtraData
{
public:
    bool DamageBodyHealth(float afDamage, const TESObjectREFR& arRef, NiAVObject& arObject);
};

// src: PC_PDB_2019 (TESObjectREFR: the virtual slots this function calls, Get3D and GetHandle)
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
    friend class Projectile;

public:
    virtual void VirtualSlot250();   // slot 74 (+0x250)
    virtual void VirtualSlot258();   // slot 75 (+0x258)
    virtual void VirtualSlot260();   // slot 76 (+0x260)
    virtual void VirtualSlot268();   // slot 77 (+0x268)
    virtual void VirtualSlot270();   // slot 78 (+0x270)
    virtual void VirtualSlot278();   // slot 79 (+0x278)
    virtual void VirtualSlot280();   // slot 80 (+0x280)
    virtual void VirtualSlot288();   // slot 81 (+0x288)
    virtual void VirtualSlot290();   // slot 82 (+0x290)
    virtual void VirtualSlot298();   // slot 83 (+0x298)
    virtual void VirtualSlot2a0();   // slot 84 (+0x2a0)
    virtual void VirtualSlot2a8();   // slot 85 (+0x2a8)
    virtual void VirtualSlot2b0();   // slot 86 (+0x2b0)
    virtual void VirtualSlot2b8();   // slot 87 (+0x2b8)
    virtual void VirtualSlot2c0();   // slot 88 (+0x2c0)
    virtual void VirtualSlot2c8();   // slot 89 (+0x2c8)
    virtual void VirtualSlot2d0();   // slot 90 (+0x2d0)
    virtual void VirtualSlot2d8();   // slot 91 (+0x2d8)
    virtual void VirtualSlot2e0();   // slot 92 (+0x2e0)
    virtual void VirtualSlot2e8();   // slot 93 (+0x2e8)
    virtual void VirtualSlot2f0();   // slot 94 (+0x2f0)
    virtual void VirtualSlot2f8();   // slot 95 (+0x2f8)
    virtual void VirtualSlot300();   // slot 96 (+0x300)
    virtual void VirtualSlot308();   // slot 97 (+0x308)
    virtual void VirtualSlot310();   // slot 98 (+0x310)
    virtual void VirtualSlot318();   // slot 99 (+0x318)
    virtual void VirtualSlot320();   // slot 100 (+0x320)
    virtual void SetVelocity(const NiPoint3* apVelocity);   // slot 101 (+0x328)
    virtual const NiPoint3* GetVelocity();                  // slot 102 (+0x330)
    virtual void VirtualSlot338();   // slot 103 (+0x338)
    virtual void VirtualSlot340();   // slot 104 (+0x340)
    virtual void VirtualSlot348();   // slot 105 (+0x348)
    virtual void VirtualSlot350();   // slot 106 (+0x350)
    virtual void VirtualSlot358();   // slot 107 (+0x358)
    virtual void VirtualSlot360();   // slot 108 (+0x360)
    virtual void VirtualSlot368();   // slot 109 (+0x368)
    virtual void VirtualSlot370();   // slot 110 (+0x370)
    virtual void VirtualSlot378();   // slot 111 (+0x378)
    virtual void VirtualSlot380();   // slot 112 (+0x380)
    virtual void VirtualSlot388();   // slot 113 (+0x388)
    virtual void VirtualSlot390();   // slot 114 (+0x390)
    virtual void VirtualSlot398();   // slot 115 (+0x398)
    virtual void VirtualSlot3a0();   // slot 116 (+0x3a0)
    virtual void VirtualSlot3a8();   // slot 117 (+0x3a8)
    virtual void VirtualSlot3b0();   // slot 118 (+0x3b0)
    virtual void VirtualSlot3b8();   // slot 119 (+0x3b8)
    virtual void VirtualSlot3c0();   // slot 120 (+0x3c0)
    virtual void VirtualSlot3c8();   // slot 121 (+0x3c8)
    virtual void VirtualSlot3d0();   // slot 122 (+0x3d0)
    virtual void VirtualSlot3d8();   // slot 123 (+0x3d8)
    virtual void VirtualSlot3e0();   // slot 124 (+0x3e0)
    virtual void VirtualSlot3e8();   // slot 125 (+0x3e8)
    virtual void VirtualSlot3f0();   // slot 126 (+0x3f0)
    virtual void VirtualSlot3f8();   // slot 127 (+0x3f8)
    virtual void VirtualSlot400();   // slot 128 (+0x400)
    virtual void VirtualSlot408();   // slot 129 (+0x408)
    virtual void VirtualSlot410();   // slot 130 (+0x410)
    virtual void VirtualSlot418();   // slot 131 (+0x418)
    virtual void VirtualSlot420();   // slot 132 (+0x420)
    virtual void VirtualSlot428();   // slot 133 (+0x428)
    virtual void VirtualSlot430();   // slot 134 (+0x430)
    virtual void VirtualSlot438();   // slot 135 (+0x438)
    virtual void VirtualSlot440();   // slot 136 (+0x440)
    virtual void VirtualSlot448();   // slot 137 (+0x448)
    virtual NiAVObject* Get3D() const;                      // slot 138 (+0x450)
    virtual void VirtualSlot458();
    virtual NiAVObject* GetCurrent3D() const;               // slot 140 (+0x460)
    virtual void VirtualSlot468();   // slot 141 (+0x468)
    virtual void VirtualSlot470();   // slot 142 (+0x470)
    virtual void VirtualSlot478();   // slot 143 (+0x478)
    virtual void VirtualSlot480();   // slot 144 (+0x480)
    virtual void VirtualSlot488();   // slot 145 (+0x488)
    virtual void VirtualSlot490();   // slot 146 (+0x490)
    virtual void VirtualSlot498();   // slot 147 (+0x498)
    virtual void VirtualSlot4a0();   // slot 148 (+0x4a0)
    virtual void VirtualSlot4a8();   // slot 149 (+0x4a8)
    virtual void VirtualSlot4b0();   // slot 150 (+0x4b0)
    virtual void VirtualSlot4b8();   // slot 151 (+0x4b8)
    virtual void VirtualSlot4c0();   // slot 152 (+0x4c0)
    virtual void VirtualSlot4c8();   // slot 153 (+0x4c8)
    virtual void VirtualSlot4d0();   // slot 154 (+0x4d0)
    virtual void VirtualSlot4d8();   // slot 155 (+0x4d8)
    virtual void VirtualSlot4e0();   // slot 156 (+0x4e0)
    virtual void VirtualSlot4e8();   // slot 157 (+0x4e8)
    virtual void VirtualSlot4f0();   // slot 158 (+0x4f0)
    virtual void VirtualSlot4f8();   // slot 159 (+0x4f8)
    virtual void VirtualSlot500();   // slot 160 (+0x500)
    virtual void VirtualSlot508();   // slot 161 (+0x508)
    virtual void VirtualSlot510();   // slot 162 (+0x510)
    virtual void VirtualSlot518();   // slot 163 (+0x518)
    virtual void VirtualSlot520();   // slot 164 (+0x520)
    virtual void VirtualSlot528();   // slot 165 (+0x528)
    virtual void VirtualSlot530();   // slot 166 (+0x530)
    virtual void VirtualSlot538();   // slot 167 (+0x538)
    virtual void VirtualSlot540();   // slot 168 (+0x540)
    virtual void VirtualSlot548();   // slot 169 (+0x548)
    virtual void VirtualSlot550();   // slot 170 (+0x550)
    virtual void VirtualSlot558();   // slot 171 (+0x558)
    virtual void VirtualSlot560();   // slot 172 (+0x560)
    virtual void VirtualSlot568();   // slot 173 (+0x568)
    virtual void VirtualSlot570();   // slot 174 (+0x570)
    virtual void VirtualSlot578();   // slot 175 (+0x578)
    virtual void VirtualSlot580();   // slot 176 (+0x580)
    virtual void VirtualSlot588();   // slot 177 (+0x588)
    virtual void VirtualSlot590();   // slot 178 (+0x590)
    virtual void VirtualSlot598();   // slot 179 (+0x598)
    virtual void VirtualSlot5a0();   // slot 180 (+0x5a0)
    virtual void VirtualSlot5a8();   // slot 181 (+0x5a8)
    virtual Projectile* GetAsProjectile();                  // slot 182 (+0x5b0)

    Actor* GetAsActor();

    ObjectRefHandle GetHandle();
    NiPoint3& GetObjectCenter(NiPoint3& arCenter) const;
    void QuickRelease(MagicItem* apItem, TESObjectREFR* apTarget, TESBoundObject* apSource);

    TESObjectCELL* pParentCell;   // 0xb8
    OBJ_REFR data;   // 0xc0
    LOADED_REF_DATA* pLoadedData;   // 0xf0
    BGSInventoryList* pInventoryList;   // 0xf8
    BSTSmartPointer<ExtraDataList, ::BSTSmartPointerIntrusiveRefCount> spExtraList;   // 0x100
    unsigned short usRefScale;   // 0x108
    unsigned char eModelState;   // 0x10a
    bool bPredestroyed;   // 0x10b

private:
    static TESObjectREFR* pPlayerRefr;
};

// The game's body of the look-up (proven equal to its kept copy); it also clears a stale handle.
// @f4-second-body 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<TESObjectREFR>& arspSmartPointerOut)
{
    if (arHandle.iBits)
    {
        const unsigned int uiEntryIndex = arHandle.iBits & 0x1fffff;
        const unsigned int uiEntryAge = arHandle.iBits & 0x3e00000;
        const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiEntryIndex];
        arspSmartPointerOut = static_cast<TESObjectREFR*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
        if (!rEntry.IsValid(uiEntryAge) || (arspSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex)
        {
            arHandle.iBits = 0;
            arspSmartPointerOut = 0;
        }
    }
    else
    {
        arspSmartPointerOut = 0;
    }
    return arspSmartPointerOut != 0;
}

// The game's body of the look-up through a const handle (proven equal to its kept copy).
// @f4-second-body 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<TESObjectREFR>& arspSmartPointerOut)
{
    if (arHandle.iBits)
    {
        const unsigned int uiEntryIndex = arHandle.iBits & 0x1fffff;
        const unsigned int uiEntryAge = arHandle.iBits & 0x3e00000;
        const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiEntryIndex];
        arspSmartPointerOut = static_cast<TESObjectREFR*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
        if (!rEntry.IsValid(uiEntryAge) || (arspSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex)
        {
            arspSmartPointerOut = 0;
        }
    }
    else
    {
        arspSmartPointerOut = 0;
    }
    return arspSmartPointerOut != 0;
}

// src: PC_PDB_2019 (Actor: the virtual slots this function calls and GetBodyPartData)
class Actor : public TESObjectREFR
{
public:
    virtual void VirtualSlot5b8();   // slot 183 (+0x5b8)
    virtual void VirtualSlot5c0();   // slot 184 (+0x5c0)
    virtual void VirtualSlot5c8();   // slot 185 (+0x5c8)
    virtual void VirtualSlot5d0();   // slot 186 (+0x5d0)
    virtual void VirtualSlot5d8();   // slot 187 (+0x5d8)
    virtual void VirtualSlot5e0();   // slot 188 (+0x5e0)
    virtual void VirtualSlot5e8();   // slot 189 (+0x5e8)
    virtual void VirtualSlot5f0();   // slot 190 (+0x5f0)
    virtual void VirtualSlot5f8();   // slot 191 (+0x5f8)
    virtual void VirtualSlot600();   // slot 192 (+0x600)
    virtual void VirtualSlot608();   // slot 193 (+0x608)
    virtual void VirtualSlot610();   // slot 194 (+0x610)
    virtual void VirtualSlot618();   // slot 195 (+0x618)
    virtual void VirtualSlot620();   // slot 196 (+0x620)
    virtual void VirtualSlot628();   // slot 197 (+0x628)
    virtual void VirtualSlot630();   // slot 198 (+0x630)
    virtual void VirtualSlot638();   // slot 199 (+0x638)
    virtual void VirtualSlot640();   // slot 200 (+0x640)
    virtual void VirtualSlot648();   // slot 201 (+0x648)
    virtual void VirtualSlot650();   // slot 202 (+0x650)
    virtual void VirtualSlot658();   // slot 203 (+0x658)
    virtual void VirtualSlot660();   // slot 204 (+0x660)
    virtual void VirtualSlot668();   // slot 205 (+0x668)
    virtual void VirtualSlot670();   // slot 206 (+0x670)
    virtual void VirtualSlot678();   // slot 207 (+0x678)
    virtual void VirtualSlot680();   // slot 208 (+0x680)
    virtual void VirtualSlot688();   // slot 209 (+0x688)
    virtual void VirtualSlot690();   // slot 210 (+0x690)
    virtual void VirtualSlot698();   // slot 211 (+0x698)
    virtual void VirtualSlot6a0();   // slot 212 (+0x6a0)
    virtual void VirtualSlot6a8();   // slot 213 (+0x6a8)
    virtual void VirtualSlot6b0();   // slot 214 (+0x6b0)
    virtual void VirtualSlot6b8();   // slot 215 (+0x6b8)
    virtual void VirtualSlot6c0();   // slot 216 (+0x6c0)
    virtual void VirtualSlot6c8();   // slot 217 (+0x6c8)
    virtual void VirtualSlot6d0();   // slot 218 (+0x6d0)
    virtual void VirtualSlot6d8();   // slot 219 (+0x6d8)
    virtual void VirtualSlot6e0();   // slot 220 (+0x6e0)
    virtual void VirtualSlot6e8();   // slot 221 (+0x6e8)
    virtual void VirtualSlot6f0();   // slot 222 (+0x6f0)
    virtual void VirtualSlot6f8();   // slot 223 (+0x6f8)
    virtual void VirtualSlot700();   // slot 224 (+0x700)
    virtual void VirtualSlot708();   // slot 225 (+0x708)
    virtual void VirtualSlot710();   // slot 226 (+0x710)
    virtual void VirtualSlot718();   // slot 227 (+0x718)
    virtual void VirtualSlot720();   // slot 228 (+0x720)
    virtual void VirtualSlot728();   // slot 229 (+0x728)
    virtual void VirtualSlot730();   // slot 230 (+0x730)
    virtual void VirtualSlot738();   // slot 231 (+0x738)
    virtual void VirtualSlot740();   // slot 232 (+0x740)
    virtual void VirtualSlot748();   // slot 233 (+0x748)
    virtual void VirtualSlot750();   // slot 234 (+0x750)
    virtual void VirtualSlot758();   // slot 235 (+0x758)
    virtual void VirtualSlot760();   // slot 236 (+0x760)
    virtual void VirtualSlot768();   // slot 237 (+0x768)
    virtual void VirtualSlot770();   // slot 238 (+0x770)
    virtual void VirtualSlot778();   // slot 239 (+0x778)
    virtual void VirtualSlot780();   // slot 240 (+0x780)
    virtual void VirtualSlot788();   // slot 241 (+0x788)
    virtual void VirtualSlot790();   // slot 242 (+0x790)
    virtual void VirtualSlot798();   // slot 243 (+0x798)
    virtual bool CanDamageDestructible(TESObjectREFR* apRef);   // slot 244 (+0x7a0)
    virtual void VirtualSlot7a8();   // slot 245 (+0x7a8)
    virtual void VirtualSlot7b0();   // slot 246 (+0x7b0)
    virtual void VirtualSlot7b8();   // slot 247 (+0x7b8)
    virtual void VirtualSlot7c0();   // slot 248 (+0x7c0)
    virtual void VirtualSlot7c8();   // slot 249 (+0x7c8)
    virtual void VirtualSlot7d0();   // slot 250 (+0x7d0)
    virtual void VirtualSlot7d8();   // slot 251 (+0x7d8)
    virtual void VirtualSlot7e0();   // slot 252 (+0x7e0)
    virtual void VirtualSlot7e8();   // slot 253 (+0x7e8)
    virtual void VirtualSlot7f0();   // slot 254 (+0x7f0)
    virtual void VirtualSlot7f8();   // slot 255 (+0x7f8)
    virtual void VirtualSlot800();   // slot 256 (+0x800)
    virtual void VirtualSlot808();   // slot 257 (+0x808)
    virtual void VirtualSlot810();   // slot 258 (+0x810)
    virtual void VirtualSlot818();   // slot 259 (+0x818)
    virtual void VirtualSlot820();   // slot 260 (+0x820)
    virtual void VirtualSlot828();   // slot 261 (+0x828)
    virtual void VirtualSlot830();   // slot 262 (+0x830)
    virtual void VirtualSlot838();   // slot 263 (+0x838)
    virtual void VirtualSlot840();   // slot 264 (+0x840)
    virtual void VirtualSlot848();   // slot 265 (+0x848)
    virtual void VirtualSlot850();   // slot 266 (+0x850)
    virtual bool HasPerkEntries(unsigned char aucEntryPoint);   // slot 267 (+0x858)

    BGSBodyPartData* GetBodyPartData() const;
};

inline Actor* TESObjectREFR::GetAsActor()
{
    return cFormType == 0x41 ? static_cast<Actor*>(this) : 0;
}

class BGSBodyPart
{
public:
    uint64_t NodeName_pData;
    BSFixedString sPartNode;   // 0x8
};

namespace BGSBodyPartDefs
{
    enum LIMB_ENUM
    {
        LIMB_TORSO = 0,
    };
}

class BGSBodyPartData
{
public:
    BGSBodyPart* GetBodyPart(BGSBodyPartDefs::LIMB_ENUM aeLimb) const;
};

class BGSEntryPoint
{
public:
    enum ENTRY_POINT
    {
        ENTRY_POINT_RICOCHET_CHANCE = 0x2c,
    };

    static bool HandleEntryPoint(ENTRY_POINT aeEntryPoint, Actor* apPerkOwner, ...);
};

namespace BSRandom
{
    float Float0To1();
}

class BSISoundDescriptor
{
public:
    struct ExtraResolutionData;

    virtual ~BSISoundDescriptor();
};

class BGSSoundDescriptorForm : public TESForm, public BSISoundDescriptor
{
public:
};

// src: PC_PDB_2019 (BSSoundHandle: the sound id and the state)
class BSSoundHandle
{
public:
    BSSoundHandle() : uiSoundID(0xffffffff), bAssumeSuccess(false), cState(0) {}

    bool SetPosition(const NiPoint3& arPosition);
    bool Play();

    unsigned int uiSoundID;   // 0x0
    bool bAssumeSuccess;      // 0x4
    unsigned char cState;     // 0x5
};

class BSAudioManager
{
public:
    typedef BSISoundDescriptor::ExtraResolutionData ExtraResolutionData;

    bool GetSoundHandle(BSSoundHandle& arHandle, const BSISoundDescriptor& arDescriptor, float afDelay,
                        unsigned int auiFlags, ExtraResolutionData* apExtra);
};

extern "C" BSAudioManager* BSAudioManager_QInstance();

namespace BGSAudio
{
    BGSSoundDescriptorForm* GetSoundDescriptor(const char* apName);
}

namespace SendHUDMessage
{
    void ShowPerkVaultBoyOnHUD(const BSFixedString& arSwf, const BGSSoundDescriptorForm* apSound);
}

// src: PC_PDB_2019 (HitData: built, initialised and applied in place)
class HitData
{
public:
    HitData();
    ~HitData();

    void InitializeHitData(Actor* apAggressor, Actor* apTarget, Projectile* apProjectile);
    void InitializeHitData(Actor* apAggressor, Actor* apTarget, const BGSObjectInstanceT<TESObjectWEAP>& arWeapon,
                           BGSEquipIndex aEquipIndex, bool abAllowDamage);
    void ApplyTypedDamageToDestructibleRef(TESObjectREFR* apRef, float afDamage);

    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
    uint64_t unknown018;
    uint64_t unknown020;
    uint64_t unknown028;
    uint64_t ImpactData_spColObj_m_pObject;
    uint64_t unknown038;
    uint64_t unknown040;
    uint64_t unknown048;
    uint64_t spAttackData_m_pObject;
    uint64_t Weapon_pObject;
    uint64_t Weapon_spInstanceData_pPtr;
    uint64_t pCriticalEffect;
    uint64_t pHitEffect;
    uint64_t spVATSCommand_pPtr;
    uint64_t pAmmo;
    uint64_t pDamageTypesA;
    uint64_t unknown090;
    uint64_t unknown098;
    uint64_t unknown0a0;
    uint64_t unknown0a8;
    uint64_t unknown0b0;
    uint64_t unknown0b8;
    uint64_t unknown0c0;
    uint64_t unknown0c8;
    uint64_t unknown0d0;
    uint64_t unknown0d8;
};

class TaskQueueInterface
{
public:
    void QueueProjectileCombatHit(Projectile& arProjectile, Actor* apTarget);
    void QueueActorHitMe(Actor* __restrict apActor, const HitData& arHitData);
    void QueueUpdateDestructibleObject(TESObjectREFR* __restrict apRef, float afDamage, const ActorValueInfo* apInfo,
                                       bool abSkipDamageCheck);
};

// TaskQueueInterface's instance
extern TaskQueueInterface* TaskQueueInterface_pInstance;

class MagicCaster
{
public:
    void FindTargets(const NiPoint3& arLocation, Projectile* apProjectile, TESObjectREFR* apTarget, float afRadius,
                     float afHeight, bool abTargetCaster, bool abOnlyTarget);
};

enum PLAYER_ACTION
{
    PLAYER_ACTION_HIT_DESTRUCTIBLE = 9,
};

class PlayerCharacter
{
public:
    void AddPlayerAction(PLAYER_ACTION aeAction, TESObjectREFR* apRef);
};

extern NiPointer<PlayerCharacter> pPlayer;

// the ricochet chance floor
extern const float fRicochetMaxChanceMult_uValue_str;

// src: PC_PDB_2019 (BSTArray<EnchantmentItem*>::ForEach and the closure of its visit)
struct EnchantmentVisitor
{
    NiPointer<TESObjectREFR>* pspshooter;
    Actor** ppcollideeActor;
};

void BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_00d81bc3(BSTArray<EnchantmentItem*, BSTArrayHeapAllocator>* apArray, EnchantmentVisitor& arFunctor);

// src: PC_PDB_2019 (Projectile: members at their offsets)
class Projectile : public TESObjectREFR
{
public:
    class ImpactData
    {
    public:
        NiPoint3 kLocation;                                // 0x00
        NiPoint3 kNormal;                                  // 0x0c
        bhkCollisionQueryResultHandle hImpactDecalQuery;   // 0x18
        ObjectRefHandle hCollidee;                         // 0x20
        NiPointer<bhkNPCollisionObject> spColObj;          // 0x28
        BGSMaterialType* pMaterialType;                    // 0x30
        BGSBodyPartDefs::LIMB_ENUM eDamageLimb;            // 0x38
        unsigned int eCollisionLayer;                      // 0x3c
        uint64_t spClosestBone;                            // 0x40
        unsigned int eResultOverride;                      // 0x48
        float fDecalSize;                                  // 0x4c
        unsigned int iCollisionShapeKey;                   // 0x50
        unsigned int unknown054;
        bool bProcessed;                                   // 0x58
        bool bContinuousUpdate;                            // 0x59
    };

    class ImpactIterator
    {
    public:
        ImpactIterator(ImpactData* apCurrent) : pCurrent(apCurrent) {}
        ImpactIterator& operator++() { ++pCurrent; return *this; }
        bool operator!=(const ImpactIterator& arOther) const { return pCurrent != arOther.pCurrent; }

        ImpactData* pCurrent;
    };

    virtual bool ProcessImpacts();

    float GetTotalDamage() const;
    float GetDistanceDamageMult(TESObjectREFR* apRef) const;
    MagicCaster* DetermineMagicCaster() const;
    void ApplyDecals(const NiPoint3& arContactPoint, const NiPoint3& arContactNormal, unsigned int aeMaterial,
                     bool abPermanent, BGSImpactData* apImpactData, BGSDecalGroup* apDecalGroup, bool abForceAdd,
                     ImpactData* apImpactInstance);

protected:
    void SpawnCollisionEffects(TESObjectREFR* apRef, const NiPoint3& arLocation, const NiPoint3& arNormal,
                               unsigned int aeMaterial, bool abForce, ImpactData* apImpact);
    void ApplyImpactForce(const NiPoint3& arLocation, const NiPoint3& arDirection, hknpBodyId aBodyId);

public:
    BSTArray<ImpactData, BSTArrayHeapAllocator> ImpactsA;   // 0x110
    uint32_t unknown124;
    NiTransform kFollowOffset;                             // 0x130
    NiPointer<bhkNPCollisionObject> spCollisionObject;     // 0x170
    NiPointer<TESObjectREFR> spDroppedRefr;                // 0x178
    NiPoint3 MovementDirection;                            // 0x180
    NiPoint3 Velocity;                                     // 0x18c
    uint64_t spLight;                                      // 0x198
    uint64_t spActorCause;                                 // 0x1a0
    ObjectRefHandle hShooter;                              // 0x1a8
    ObjectRefHandle hDesiredTarget;                        // 0x1ac
    BSSoundHandle hSndHandle;                              // 0x1b0
    BSSoundHandle hSndCountdown;                           // 0x1b8
    BGSExplosion* pExplosion;                              // 0x1c0
    MagicItem* pSpell;                                     // 0x1c8
    unsigned int eCastingSource;                           // 0x1d0
    EffectSetting* pAVEffect;                              // 0x1d8
    uint64_t spProjectileDBFiles;                          // 0x1e0
    uint64_t hMuzzleFlashDBHandle;                         // 0x1e8
    uint64_t spMuzzleFlashArt;                             // 0x1f0
    uint64_t pParticles;                                   // 0x1f8
    BGSBodyPartDefs::LIMB_ENUM eTargetLimb;                // 0x200
    NiPointer<NiAVObject> spTargetLimbObj;                 // 0x208
    NiAVObject* pClonePoolKey;                             // 0x210
    float fPower;                                          // 0x218
    float fSpeedMult;                                      // 0x21c
    float fRange;                                          // 0x220
    float fAge;                                            // 0x224
    float fDamage;                                         // 0x228
    float fAlpha;                                          // 0x22c
    float fExplosionTimer;                                 // 0x230
    float fBlinkTimer;                                     // 0x234
    BGSObjectInstanceT<TESObjectWEAP> WeaponSource;        // 0x238
    uint64_t pAmmoSource;                                  // 0x248
    BGSEquipIndex EquipIndex;                              // 0x250
    float fDistanceMoved;                                  // 0x254
    float fMovementDelta;                                  // 0x258
    float fScale;                                          // 0x25c
    uint64_t uiFlags;                                      // 0x260
    bool bArtRequested;                                    // 0x268
    bool bAnimationsLoaded;                                // 0x269
};

inline Projectile::ImpactIterator begin(BSTArray<Projectile::ImpactData, BSTArrayHeapAllocator>& arArray)
{
    if (!arArray.size)
    {
        return Projectile::ImpactIterator(0);
    }
    return Projectile::ImpactIterator(static_cast<Projectile::ImpactData*>(arArray.data));
}

inline Projectile::ImpactIterator end(BSTArray<Projectile::ImpactData, BSTArrayHeapAllocator>& arArray)
{
    return Projectile::ImpactIterator(!arArray.size ? 0 : static_cast<Projectile::ImpactData*>(arArray.data) + arArray.size);
}

bool Projectile::ProcessImpacts()
{
    if (ImpactsA.size)
    {
        bool bRemove = true;
        ImpactIterator it = begin(ImpactsA);
        ImpactIterator last = end(ImpactsA);
        for (; it != last; ++it)
        {
            ImpactData* const& pImpact = it.pCurrent;
            if (pImpact->hImpactDecalQuery.IsValid())
            {
                BGSImpactDataSet* pImpactDataSet = 0;
                if (WeaponSource.pObject)
                {
                    if (WeaponSource.spInstanceData.pPtr)
                    {
                        pImpactDataSet = WeaponSource.spInstanceData.pPtr->pImpactDataSet;
                    }
                    else
                    {
                        pImpactDataSet = static_cast<TESObjectWEAP*>(WeaponSource.pObject)->pImpactDataSet;
                    }
                }
                else if (pAVEffect)
                {
                    pImpactDataSet = pAVEffect->GetImpactDataSet(((uiFlags >> 28) & 1) != 0);
                }
                BGSImpactData* pImpactData;
                if (pImpactDataSet && pImpact->pMaterialType)
                {
                    pImpactData = pImpactDataSet->GetImpactData(pImpact->pMaterialType);
                }
                else
                {
                    pImpactData = nullptr;
                }
                ApplyDecals(pImpact->kLocation, pImpact->kNormal,
                            pImpact->pMaterialType ? pImpact->pMaterialType->uiMaterialID : 0, false, pImpactData, 0,
                            false, pImpact);
                if (pImpact->hImpactDecalQuery.IsValid())
                {
                    bRemove = false;
                }
            }
            else if (!pImpact->bProcessed)
            {
                ImpactData& impact = *pImpact;
                bool b3DChanged = false;
                impact.bProcessed = true;
                if (WeaponSource.pObject && impact.hCollidee != BSUntypedPointerHandle<21,5>::hNull &&
                    hShooter != BSUntypedPointerHandle<21,5>::hNull)
                {
                    NiPointer<TESObjectREFR> spcollidee;
                    RefHandleManager::GetSmartPointer(impact.hCollidee, spcollidee);
                    NiPointer<TESObjectREFR> spshooter;
                    RefHandleManager::GetSmartPointer(ObjectRefHandle(hShooter), spshooter);
                    Actor* pcollideeActor = spcollidee ? spcollidee->GetAsActor() : 0;
                    if (pcollideeActor && pcollideeActor->HasPerkEntries(BGSEntryPoint::ENTRY_POINT_RICOCHET_CHANCE))
                    {
                        float fmaxChance = 1.0f;
                        BGSObjectInstance shooterInstance(spshooter, 0);
                        BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::ENTRY_POINT_RICOCHET_CHANCE, pcollideeActor,
                                                        &WeaponSource, &shooterInstance, &fmaxChance);
                        float fminChance = fRicochetMaxChanceMult_uValue_str * fmaxChance;
                        ActorValueInfo* permanentInfo = ActorValue::QInstance().pHEALTH;
                        float fPermanentHealth = pcollideeActor->GetPermanentActorValue(*permanentInfo);
                        float fHealthPercent;
                        if (fPermanentHealth > 0.0f)
                        {
                            ActorValueInfo* currentInfo = ActorValue::QInstance().pHEALTH;
                            fHealthPercent = pcollideeActor->GetActorValue(*currentInfo) / fPermanentHealth;
                        }
                        else
                        {
                            fHealthPercent = 0.0f;
                        }
                        float fChance = (fmaxChance - fminChance) * (1.0f - fHealthPercent) + fminChance;
                        if (!(BSRandom::Float0To1() > fChance))
                        {
                            BGSSoundDescriptorForm* pRicochetSound =
                                static_cast<BGSProjectile*>(data.pObjectReference)->GetRicochetSound();
                            if (pRicochetSound)
                            {
                                BSSoundHandle hsound;
                                BSAudioManager_QInstance()->GetSoundHandle(hsound, *pRicochetSound, 0.0f, 0x10, 0);
                                hsound.SetPosition(impact.kLocation);
                                hsound.Play();
                            }
                            SendHUDMessage::ShowPerkVaultBoyOnHUD(
                                BSFixedString("Components/VaultBoys/Perks/PerkClip_1d247c.swf"),
                                BGSAudio::GetSoundDescriptor("UIPerkRicochet"));
                            hShooter = impact.hCollidee;
                            impact.hCollidee = spshooter->GetHandle();
                            NiPoint3 newLocation;
                            spshooter->GetObjectCenter(newLocation);
                            Actor* pShooterActor = spshooter->GetAsActor();
                            BGSBodyPartData* pBodyPartData = pShooterActor ? pShooterActor->GetBodyPartData() : 0;
                            NiPointer<NiAVObject> sp3D = spshooter->GetCurrent3D();
                            if (pShooterActor && pBodyPartData && sp3D)
                            {
                                BGSBodyPart* pBodyPart = pBodyPartData->GetBodyPart(impact.eDamageLimb);
                                if (!pBodyPart)
                                {
                                    pBodyPart = pBodyPartData->GetBodyPart(BGSBodyPartDefs::LIMB_TORSO);
                                }
                                if (pBodyPart)
                                {
                                    spTargetLimbObj = BSUtilities::GetObjectByName(sp3D, pBodyPart->sPartNode, true, true);
                                    if (spTargetLimbObj)
                                    {
                                        newLocation = spTargetLimbObj->kWorld.m_Translate;
                                    }
                                }
                            }
                            impact.kLocation = newLocation;
                            impact.kNormal = MovementDirection;
                            impact.kNormal.Unitize();
                            impact.spColObj = 0;
                            uiFlags |= 0x1000000000ULL;
                        }
                    }
                }

                NiPointer<TESObjectREFR> spcollidee;
                RefHandleManager::GetSmartPointer(impact.hCollidee, spcollidee);
                NiPointer<TESObjectREFR> spshooter;
                RefHandleManager::GetSmartPointer(ObjectRefHandle(hShooter), spshooter);
                {
                    if (spcollidee && (GetTotalDamage() > 0.0f || pSpell))
                    {
                        NiAVObject* p3DBefore = spcollidee->TESObjectREFR::Get3D();
                        Actor* pShooterActor = spshooter ? spshooter->GetAsActor() : 0;
                        Actor* pcollideeActor = spcollidee->GetAsActor();
                        if (pShooterActor && pcollideeActor &&
                            !(static_cast<unsigned char>(pShooterActor->iFormFlags >> 11) & 1) &&
                            !(static_cast<unsigned char>(pShooterActor->iFormFlags >> 5) & 1))
                        {
                            if (!pSpell)
                            {
                                TaskQueueInterface_pInstance->QueueProjectileCombatHit(*this, pcollideeActor);
                            }
                            if (spshooter)
                            {
                                EnchantmentVisitor functor = { &spshooter, &pcollideeActor };
                                TBO_InstanceData* pInstanceData = WeaponSource.spInstanceData.pPtr;
                                if (!pInstanceData)
                                {
                                    pInstanceData = WeaponSource.pObject
                                        ? static_cast<TESBoundObject*>(WeaponSource.pObject)->GetBaseInstanceData()
                                        : 0;
                                }
                                TESEnchantableForm* pEnchantableForm =
                                    dynamic_cast<TESEnchantableForm*>(WeaponSource.pObject);
                                if (pEnchantableForm)
                                {
                                    if (pInstanceData)
                                    {
                                        BSTArray<EnchantmentItem*, BSTArrayHeapAllocator>* pEnchantments =
                                            pInstanceData->GetEnchantmentArray();
                                        if (pEnchantments)
                                        {
                                            BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_00d81bc3(pEnchantments, functor);
                                        }
                                    }
                                    EnchantmentItem* pEnchantment = pEnchantableForm->pFormEnchanting;
                                    if (pEnchantment && pEnchantment->GetCastingType() == 1 &&
                                        pEnchantment->GetDelivery() == 1)
                                    {
                                        spshooter->QuickRelease(pEnchantment, pcollideeActor, 0);
                                    }
                                }
                            }
                        }
                        else
                        {
                            ExtraObjectBreakable* pBreakable;
                            {
                                ExtraDataList* pExtraList = spcollidee->spExtraList.pPtr;
                                BSAutoReadLock kLock(&pExtraList->kExtraRWLock);
                                pBreakable = static_cast<ExtraObjectBreakable*>(pExtraList->kExtraList.GetExtraData(0xc6));
                            }
                            const hknpBody* pBody = nullptr;
                            if (impact.spColObj)
                            {
                                pBody = impact.spColObj->GetBody();
                            }
                            if (((spcollidee->iFormFlags >> 24) & 1) ||
                                (pBody && (pBody->m_flags & 2) && !(pBody->m_flags & 4)))
                            {
                                spcollidee->SetVelocity(GetVelocity());
                            }
                            NiPointer<Projectile> sptarget = spcollidee->GetAsProjectile();
                            if (sptarget)
                            {
                                sptarget->uiFlags |= 0x2000000000ULL;
                            }
                            if (pcollideeActor)
                            {
                                HitData hitData;
                                hitData.InitializeHitData(0, pcollideeActor, this);
                                TaskQueueInterface_pInstance->QueueActorHitMe(pcollideeActor, hitData);
                            }
                            else if (((spcollidee->iFormFlags >> 24) & 1) || pBreakable)
                            {
                                if (!pShooterActor || pShooterActor->CanDamageDestructible(spcollidee))
                                {
                                    float fDistanceMult = GetDistanceDamageMult(spcollidee);
                                    float fBaseDamage = fDistanceMult * fPower;
                                    float fTotalDamage = fBaseDamage * fDamage;
                                    if (pSpell)
                                    {
                                        HealthDamageFunctor functor(spshooter, spcollidee);
                                        pSpell->Traverse(functor);
                                        if (!(fTotalDamage > functor.result.fValue))
                                        {
                                            fTotalDamage = functor.result.fValue;
                                        }
                                        pSpell->Traverse(functor);
                                    }
                                    {
                                        HitData hitData;
                                        hitData.InitializeHitData(pShooterActor, 0, WeaponSource, EquipIndex, true);
                                        hitData.ApplyTypedDamageToDestructibleRef(spcollidee, fBaseDamage);
                                        TaskQueueInterface_pInstance->QueueUpdateDestructibleObject(spcollidee, fTotalDamage, 0, false);
                                    }
                                    if (pBreakable)
                                    {
                                        NiCollisionObject* collision = impact.spColObj;
                                        NiAVObject* pObject = collision ? collision->GetSceneObject() : nullptr;
                                        if (pObject)
                                        {
                                            pBreakable->DamageBodyHealth(GetTotalDamage() * fDistanceMult, *spcollidee,
                                                                         *pObject);
                                        }
                                    }
                                }
                            }
                            if (!impact.bContinuousUpdate)
                            {
                                MagicCaster* pCaster = DetermineMagicCaster();
                                if (pCaster)
                                {
                                    pCaster->FindTargets(impact.kLocation, this, spcollidee, -1.0f, -1.0f, false, false);
                                }
                            }
                            if ((static_cast<unsigned char>(spcollidee->iFormFlags >> 23) & 1) && spshooter &&
                                spshooter == TESObjectREFR::pPlayerRefr)
                            {
                                pPlayer->AddPlayerAction(PLAYER_ACTION_HIT_DESTRUCTIBLE, spcollidee);
                            }
                        }
                        if (p3DBefore != spcollidee->TESObjectREFR::Get3D())
                        {
                            b3DChanged = true;
                        }
                    }
                    if ((!spcollidee || !(spcollidee->iFormFlags & 0x20)) &&
                        (!pExplosion || (static_cast<unsigned char>(pExplosion->iFlags >> 7) & 1) ||
                         (static_cast<unsigned char>(static_cast<BGSProjectile*>(data.pObjectReference)->iFlags >> 2) & 1)) &&
                        !b3DChanged && !(static_cast<unsigned char>(uiFlags >> 23) & 1))
                    {
                        if (!impact.bContinuousUpdate)
                        {
                            SpawnCollisionEffects(spcollidee, impact.kLocation, impact.kNormal,
                                                  impact.pMaterialType ? impact.pMaterialType->uiMaterialID : 0,
                                                  false, &impact);
                        }
                        if (impact.spColObj)
                        {
                            ApplyImpactForce(impact.kLocation, MovementDirection, impact.spColObj->GetBodyId());
                        }
                    }
                }
                if (pImpact->hImpactDecalQuery.IsValid())
                {
                    bRemove = false;
                }
                if (GetDisabledOrDeleted())
                {
                    break;
                }
            }
        }
        if (bRemove)
        {
            uiFlags |= 0x400000ULL;
        }
        else
        {
            uiFlags &= ~0x400000ULL;
        }
    }
    return static_cast<bool>((uiFlags >> 22) & 1);
}
