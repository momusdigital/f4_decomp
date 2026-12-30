// Functions of shared/tesforms/character/TESNPC in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include "BaseFormComponent.h"
#include "BSReadWriteLock.h"
#include "BSTArray.h"
#include <new>
#include <stdlib.h>
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <string.h>
#include <intrin.h>
#include "NiObject.h"
#include "NiRefObject.h"
#include "BSFixedString.h"
#include "NiPoint3A.h"
#include "NiTransform.h"
#include "TESForm.h"
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include "BSExtraData.h"
#include "Setting.h"
#include "shared/BGSLocalizedString.h"
#include "shared/BGSNavmeshableObject.h"
#include "shared/BGSOpenCloseForm.h"
#include "shared/BSStaticStringT.h"
#include "shared/FormFactoryBase.h"
#include "shared/SaveSource.h"
#include "shared/TESMagicTargetForm.h"
#include "NiExtraData.h"
#include "NiPointer.h"
#include "shared/BSDataBufferHeapAllocator.h"
#include "shared/ArrayEqualFunctor.h"
#include "BSTEventSink.h"
#include "BSTSingletonImplicit.h"
#include "shared/HandleManager.h"
#include "TESObjectREFR.h"
#include "BSHandleRefObject.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "NiObjectNET.h"
#include "SEX.h"
#include "Actor.h"
#include "BSTEventSource.h"
#include "shared/TESObjectWEAP.h"
#include "shared/BSTScatterTableBase.h"
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "types/BGSAttackDataForm.h"
#include "types/BGSListForm.h"
#include "types/BGSOutfit.h"
#include "types/BGSHeadPart.h"
#include "types/BGSRelationship.h"
#include "NiAVObject.h"
#include "types/NiNode.h"
#include "types/BSFadeNode.h"
#include "types/BSMultiBoundNode.h"
#include "types/BSGeometry.h"
#include "types/BSTriShape.h"
#include "types/BSDynamicTriShape.h"
#include "types/BSSegmentedTriShape.h"
#include "types/BSSubIndexTriShape.h"
#include "types/BSLines.h"
#include "types/NiCloningProcess.h"
#include "types/NiControllerManager.h"
#include "types/NiAlphaProperty.h"
#include "types/NiCullingProcess.h"
#include "types/TESModel.h"
#include "types/BGSAttackDataMap.h"
#include "types/BGSEquipSlot.h"
#include "types/ScrapHeap.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "types/BGSDestructibleObjectForm.h"
#include "types/TESClass.h"
#include "types/TESCombatStyle.h"
#include "types/TESRace.h"
#include "types/TESFaction.h"
#include "types/NiGeometry.h"
#include "types/NiExtraDataContainer.h"
#include "types/BipedAnim.h"
#include "enums/BSContainer.h"

// @f4 0x1405ae800  shared/tesforms/character/TESNPC.cpp:566
namespace ns_TESNPC_ctor {
// A game object loaded from the data files.  src: PC_PDB_2019 (class name); layout src: modding community
// (CommonLibF4: the form type at +1A)
class TESForm {
public:
    virtual ~TESForm();
    // src: PC_PDB_2019 (bound name)
    void SetInitialized(bool initialized);
    uint8_t pad08[0x12];
    uint8_t formType;   // +1A
    uint8_t pad1B[0x15];
};
// A form with bounds.  src: PC_PDB_2019 (class name)
class TESBoundObject : public TESForm {
public:
    // src: PC_PDB_2019 (bound name)
    TESBoundObject();
    virtual ~TESBoundObject();
    uint8_t pad30[0x38];
};
// A form with bounds and animations.  src: PC_PDB_2019 (class name)
class TESBoundAnimObject : public TESBoundObject {
public:
    // src: PC_PDB_2019 (bound name)
    TESBoundAnimObject();
    virtual ~TESBoundAnimObject();
};
// A form's name.  src: PC_PDB_2019 (class name and field name)
class TESFullName : public BaseFormComponent {
public:
    virtual ~TESFullName();
    BGSLocalizedString fullName;   // +08
};
// A form's model with material swaps.  src: PC_PDB_2019 (class name)
class BGSModelMaterialSwap : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSModelMaterialSwap();
    virtual ~BGSModelMaterialSwap();
    uint8_t pad08[0x38];
};
// A form that can be destroyed.  src: PC_PDB_2019 (class name)
class DestructibleObjectData;
// A form with keywords.  src: PC_PDB_2019 (class name)
class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase {
public:
    // src: PC_PDB_2019 (bound name)
    BGSKeywordForm();
    virtual ~BGSKeywordForm();
    uint8_t pad10[0x10];
};
// A form's property sheet.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class BGSPropertySheet : public BaseFormComponent {
public:
    BGSPropertySheet() : properties(0) {}
    virtual ~BGSPropertySheet();
    void* properties;   // +08
};
// A form's forced location reference type.  src: PC_PDB_2019 (class name)
class BGSLocationRefType;
class BGSForcedLocRefType : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSForcedLocRefType();
    virtual ~BGSForcedLocRefType();
    BGSLocationRefType* forcedType;
};
// A form's terminal.  src: PC_PDB_2019 (class name)
class BGSTerminal;
class BGSNativeTerminalForm : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSNativeTerminalForm();
    virtual ~BGSNativeTerminalForm();
    BGSTerminal* terminal;
};

// An actor form's base data.  src: PC_PDB_2019 (class name); size src: reasoned (from the offsets)
class TESActorBaseData : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    TESActorBaseData();
    virtual ~TESActorBaseData();
    uint8_t pad08[0x60];
};
// A form's inventory.  src: PC_PDB_2019 (class name); size src: reasoned (from the offsets)
class TESContainer : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    TESContainer();
    virtual ~TESContainer();
    uint8_t pad08[0x10];
};
// A form's spells.  src: PC_PDB_2019 (class name); size src: reasoned (from the offsets)
class TESSpellList : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    TESSpellList();
    virtual ~TESSpellList();
    uint8_t pad08[0x8];
};
// A form's skin.  src: PC_PDB_2019 (class name); size src: reasoned (from the offsets)
class BGSSkinForm : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSSkinForm();
    virtual ~BGSSkinForm();
    uint8_t pad08[0x8];
};
// A form's perks.  src: PC_PDB_2019 (class name); size src: reasoned (from the offsets)
class BGSPerkRankArray : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSPerkRankArray();
    virtual ~BGSPerkRankArray();
    uint8_t pad08[0x10];
};
// A form's race.  src: PC_PDB_2019 (class name); size src: reasoned (from the offsets)
class TESRaceForm : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    TESRaceForm();
    virtual ~TESRaceForm();
    uint8_t pad08[0x8];
};
// A form's override packages.  src: PC_PDB_2019 (class name); size src: reasoned (from the offsets)
class BGSOverridePackCollection : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSOverridePackCollection();
    virtual ~BGSOverridePackCollection();
    uint8_t pad08[0x30];
};

// A form's AI settings.  src: PC_PDB_2019 (class name); size src: reasoned (from the offsets)
class TESAIForm : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound names)
    TESAIForm();
    virtual ~TESAIForm();
    void SetAggression(unsigned char aggression, bool modified);
    void SetConfidence(unsigned char confidence, bool modified);
    void SetEnergyLevel(unsigned char energyLevel, bool modified);
    uint8_t pad08[0x20];
};

// The base of the actor forms.  src: PC_PDB_2019 (class name); bases src: the game's vtables
class TESActorBase : public TESBoundAnimObject, public TESActorBaseData, public TESContainer, public TESSpellList,
                     public TESAIForm, public TESFullName, public ActorValueOwner, public BGSDestructibleObjectForm,
                     public BGSSkinForm, public BGSKeywordForm, public BGSAttackDataForm, public BGSPerkRankArray,
                     public BGSPropertySheet {
public:
    // src: PC_PDB_2019 (bound name)
    TESActorBase();
    virtual ~TESActorBase();
};

class MenuOpenCloseEvent;
// The mod attach points of a form.  src: PC_PDB_2019 (class name)
class BGSAttachParentArray {
public:
    // src: PC_PDB_2019 (bound name)
    BGSAttachParentArray();
    uint8_t pad00[0x18];
};

class TESClass;
class BGSListForm;
class TESCombatStyle;
class TESRace;
class TESObjectARMO;
class TESFurniture;
class BGSOutfit;
class TESFaction;
class BGSHeadPart;

// A non-player character.  src: PC_PDB_2019 (class name, bases and field names)
class TESNPC : public TESActorBase, public TESRaceForm, public BGSOverridePackCollection, public BGSForcedLocRefType,
               public BGSNativeTerminalForm, public BSTEventSink<MenuOpenCloseEvent> {
public:
    // src: PC_PDB_2019 (bound name)
    TESNPC();
    virtual ~TESNPC();
    // src: PC_PDB_2019 (bound name)
    virtual void InitializeData();
    struct HeadRelatedData;

    BGSAttachParentArray AttachParents;     // +220
    // The NPC's data record.  src: PC_PDB_2019 (struct name); layout src: reasoned
    struct NPC_DATA {
        NPC_DATA() : value(0), value2(0), flag(true) {}
        uint32_t value;
        uint16_t value2;
        bool flag;
    } data;                                 // +238
    TESClass* pCl;                          // +240
    HeadRelatedData* pHeadRelatedData;      // +248
    BGSListForm* pGiftFilter;               // +250
    TESCombatStyle* pCombatStyle;           // +258
    unsigned int iFileOffset;               // +260
    TESRace* pOriginalRace;                 // +268
    TESNPC* pFaceNPC;                       // +270
    float MorphWeight[3];                   // +278  NiPoint3
    float fHeight;                          // +284
    float fHeightMax;                       // +288
    TESNPC* pSoundCreature;                 // +290
    BGSLocalizedString ShortName;           // +298
    TESObjectARMO* pFarSkin;                // +2A0
    TESFurniture* pPowerArmorFurn;          // +2A8
    BGSOutfit* pDefOutfit;                  // +2B0
    BGSOutfit* pSleepOutfit;                // +2B8
    BGSListForm* pDefaultPackList;          // +2C0
    TESFaction* pCrimeFaction;              // +2C8
    BGSHeadPart** pHeadPartsA;              // +2D0
    void* pMorphRegionSliderValuesA;        // +2D8
    void* pFacialBoneRegionSliderValues;    // +2E0
    unsigned char uiNumHeadParts;           // +2E8
    unsigned char ucSoundLevel;             // +2E9
    unsigned char uiBodyTintColorR;         // +2EA
    unsigned char uiBodyTintColorG;         // +2EB
    unsigned char uiBodyTintColorB;         // +2EC
    unsigned char uiBodyTintColorA;         // +2ED
    void* pRelationshipA;                   // +2F0
    void* pMorphSliderValues;               // +2F8
    void* pTintingData;                     // +300
};

// Builds an empty non-player character with the default data and AI settings.
// src: PC_PDB_2019 0x1405ae800
TESNPC::TESNPC()
    : pHeadRelatedData(0), pFarSkin(0), pHeadPartsA(0), uiNumHeadParts(0), pMorphSliderValues(0)
{
    formType = 0x2d;
    // The reduced vtable omits slots before InitializeData. The game
    // calls the NPC initializer directly during construction.
    TESNPC::InitializeData();
    SetAggression(0, false);
    SetConfidence(2, false);
    SetEnergyLevel(50, false);
    iFileOffset = 0;
    pRelationshipA = 0;
}
}   // namespace ns_TESNPC_ctor

// @f4 0x1405aece0  shared/tesforms/character/TESNPC.cpp:599
namespace ns_TESNPC_InitializeData {
struct Unk40 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
};

struct Unk200 {
    Unk40 unk000;
    Unk40 unk040;
    Unk40 unk080;
    Unk40 unk0C0;
    Unk40 unk100;
    Unk40 unk140;
    Unk40 unk180;
    Unk40 unk1C0;
};

class BSFixedStringCS {
public:
    BSFixedStringCS& operator=(const BSFixedStringCS& arOther);

    void* pData;
};

class BGSLocalizedString : public BSFixedStringCS {
public:
    BGSLocalizedString(const char* apString);
    ~BGSLocalizedString();
};

class ActorValueInfo {
public:
    bool QFlag1() const { return ((uiFlags >> 1) & 1) != 0; }

    Unk40 unk000;
    Unk40 unk040;
    Unk40 unk080;
    Unk40 unk0C0;
    Unk40 unk100;
    void* unk140;
    void* unk148;
    void* unk150;
    void* unk158;
    void* strAbbreviation_StringData_pData;
    uint32_t iOldActorValue;
    uint32_t uiFlags;
    int32_t eType;
};

class BGSPropertySheet {
public:
    void SetPropertyValue(const ActorValueInfo& arInfo, float afValue);

    void* unk00;
    void* pProperties;
};

class ActorValue {
public:
    ActorValueInfo* pABSORB_CHANCE;
    ActorValueInfo* pACTION_POINTS;
    Unk40 unk010;
    Unk40 unk050;
    Unk40 unk090;
    ActorValueInfo* pEXPERIENCE;
    ActorValueInfo* pHEALTH;
    Unk40 unk0E0;
    Unk40 unk120;
    Unk40 unk160;
    Unk40 unk1A0;
    Unk40 unk1E0;
    ActorValueInfo* pSHOUT_RECOVERY_MULT;
    ActorValueInfo* pSNEAK;
    ActorValueInfo* pSPEECHCRAFT;
    ActorValueInfo* pSPEED_MULT;
};


template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    class iterator {
    public:
        iterator(T* apItem) : pItem(apItem) {}
        T& operator*() const { return *pItem; }
        iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        bool operator!=(const iterator& arOther) const { return pItem != arOther.pItem; }

        T* pItem;
    };

    bool QEmpty() const { return size == 0; }
    iterator begin() { return iterator(QEmpty() ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(QEmpty() ? 0 : static_cast<T*>(this->data) + size); }
};

class TESDataHandler {
public:
    Unk200 unk000;
    Unk200 unk200;
    Unk200 unk400;
    Unk200 unk600;
    Unk40 unk800;
    Unk40 unk840;
    Unk40 unk880;
    Unk40 unk8C0;
    Unk40 unk900;
    Unk40 unk940;
    void* unk980;
    void* unk988;
    void* unk990;
    BSTArray<ActorValueInfo*> kActorValueInfos;
};

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

// the default morph weight: one third each
extern const NiPoint3 kDefaultMorphWeight;

// Copies a point one float at a time through references, as the function's code does
inline void CopyPoint(NiPoint3& arDest, const NiPoint3& arSrc)
{
    arDest.x = arSrc.x;
    arDest.y = arSrc.y;
    arDest.z = arSrc.z;
}

// Q14: the constant 100.0f in the image (__real@42c80000), which the shared symbol map does not name yet
extern const float real_42c80000;

// the empty string literal "" the static below is built from (the terminator of another literal in the image)
extern const char str_empty[];
extern uint32_t BGSLocalizedString_QEmptyString_local_static_guard;
extern BGSLocalizedString BGSLocalizedString_QEmptyString_empty;
void atexit_BGSLocalizedString_QEmptyString_empty();

class TESObjectARMO;
class TESFurniture;

// Q14: stand-in for the part of TESActorBase that lies before its BGSPropertySheet base
class TESActorBaseStart {
public:
    virtual void InitializeData();

    Unk40 unk008;
    Unk40 unk048;
    Unk40 unk088;
    Unk40 unk0C8;
    Unk40 unk108;
    Unk40 unk148;
    void* unk188;
    void* unk190;
    void* unk198;
};

class TESNPC : public TESActorBaseStart, public BGSPropertySheet {
public:
    struct HeadRelatedData {
        static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

        void* unk00;
    };

    virtual void InitializeData();

    void ClearHeadParts();
    void ResetMorphSliderValues();

    Unk40 unk1B0;
    Unk40 unk1F0;
    void* unk230;
    void* unk238;
    TESClass* pCl;
    HeadRelatedData* pHeadRelatedData;
    BGSListForm* pGiftFilter;
    TESCombatStyle* pCombatStyle;
    uint32_t iFileOffset;
    TESRace* pOriginalRace;
    TESNPC* pFaceNPC;
    NiPoint3 MorphWeight;
    float fHeight;
    float fHeightMax;
    TESNPC* pSoundCreature;
    BGSLocalizedString ShortName;
    TESObjectARMO* pFarSkin;
    TESFurniture* pPowerArmorFurn;
    BGSOutfit* pDefOutfit;
    BGSOutfit* pSleepOutfit;
    BGSListForm* pDefaultPackList;
    TESFaction* pCrimeFaction;
    BGSHeadPart** pHeadPartsA;
    void* pMorphRegionSliderValuesA;
    void* pFacialBoneRegionSliderValues;
    uint8_t uiNumHeadParts;
    uint8_t ucSoundLevel;
    uint8_t uiBodyTintColorR;
    uint8_t uiBodyTintColorG;
    uint8_t uiBodyTintColorB;
    uint8_t uiBodyTintColorA;
    void* pRelationshipA;
    void* pMorphSliderValues;
    void* pTintingData;
};

// src: PC_PDB_2019 0x1405aece0
void TESNPC::InitializeData()
{
    fHeight = 1.0f;
    fHeightMax = 1.0f;
    CopyPoint(MorphWeight, kDefaultMorphWeight);
    if (pHeadRelatedData) {
        delete pHeadRelatedData;
        pHeadRelatedData = 0;
    }
    pCl = 0;
    pGiftFilter = 0;
    pCombatStyle = 0;
    ClearHeadParts();
    pOriginalRace = 0;
    pFaceNPC = 0;
    ucSoundLevel = 1;
    pSoundCreature = 0;
    pPowerArmorFurn = 0;
    pDefOutfit = 0;
    pSleepOutfit = 0;
    pDefaultPackList = 0;
    pCrimeFaction = 0;
    // Q14: the function-local static "empty" written out by hand, because the shared symbol map has no name for its
    // guard yet
    if (!(BGSLocalizedString_QEmptyString_local_static_guard & 1)) {
        BGSLocalizedString_QEmptyString_local_static_guard |= 1;
        new (&BGSLocalizedString_QEmptyString_empty) BGSLocalizedString(str_empty);
        atexit(atexit_BGSLocalizedString_QEmptyString_empty);
    }
    ShortName = BGSLocalizedString_QEmptyString_empty;
    uiBodyTintColorR = 0;
    uiBodyTintColorG = 0;
    uiBodyTintColorB = 0;
    uiBodyTintColorA = 0;
    pMorphSliderValues = 0;
    ResetMorphSliderValues();
    pTintingData = 0;
    pMorphRegionSliderValuesA = 0;
    pFacialBoneRegionSliderValues = 0;
    BSTArray<ActorValueInfo*>& rInfos = BSTSingletonSDMBase_pinstanceS_TESDataHandler->kActorValueInfos;
    for (BSTArray<ActorValueInfo*>::iterator it = rInfos.begin(), itEnd = rInfos.end(); it != itEnd; ++it) {
        ActorValueInfo* pInfo = *it;
        if (pInfo && pInfo->eType == 1 && !pInfo->QFlag1())
            SetPropertyValue(*pInfo, 0.0f);
    }
    SetPropertyValue(*BSTSingletonImplicit<ActorValue>::QInstance().pHEALTH, 0.0f);
    SetPropertyValue(*BSTSingletonImplicit<ActorValue>::QInstance().pACTION_POINTS, 0.0f);
    SetPropertyValue(*BSTSingletonImplicit<ActorValue>::QInstance().pSPEED_MULT, real_42c80000);
}
}   // namespace ns_TESNPC_InitializeData

// @f4 0x1405b2250  shared/tesforms/character/TESNPC.cpp:6453
namespace ns_TESNPC_ScaleSkinBones_BSPointerHandle_TESObjectREFR {

class NiPoint3 {
public:
    NiPoint3() {}
    NiPoint3& operator=(const NiPoint3& other) {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

extern const NiPoint3 NiPoint3_ZERO;
extern const uint32_t BSTScatterTableKernel_deadbeef_BSFixedString_NiPoint3;




template <class T>
class NiPointer {
public:
    NiPointer() : pointer(0) {}

    T* pointer;
};

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle {
protected:
    uint32_t value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle(const BSPointerHandle& other) : Handle(other) {}
};

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

struct BSTDefaultScatterTable;
template <class Key> struct BSTScatterTableDefaultHashPolicy;

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int InitialSize>
struct BSTScatterTableTraits {
    typedef BSTScatterTableEntry<Key, Value, Storage> Entry;
};

template <class Traits>
class BSTScatterTableBase {
protected:
    typedef typename Traits::Entry Entry;
    BSTScatterTableBase()
        : capacity(0), freeCount(0), freeIndex(0), endOfChain(reinterpret_cast<const Entry*>(&BSTScatterTableKernel_deadbeef_BSFixedString_NiPoint3)), entries(0) {}
    ~BSTScatterTableBase();

private:
    uint32_t allocatorState;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    const Entry* endOfChain;
    uint64_t tableState;
    Entry* entries;
};

struct BSTHashMapHeader {
    uint64_t hashMapState;
};

template <class Key, class Value, class Table>
class BSTHashMap : private BSTHashMapHeader,
                   public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                       BSTScatterTableDefaultHashPolicy<Key>,
                       BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> > {};

class TESNPC {
    typedef BSPointerHandle<TESObjectREFR> ReferenceHandle;
    typedef BSTHashMap<BSFixedString, NiPoint3, BSTDefaultScatterTable> BoneScaleMap;

public:
    void ScaleSkinBones(ReferenceHandle reference, NiAVObject* root, const NiPoint3* weight) const;
    void ScaleSkinBones(ReferenceHandle reference, NiAVObject* root, const BoneScaleMap* scales, bool applyToChildren) const;
    void FillBoneScaleMap(NiAVObject* root, BoneScaleMap*& scales, const NiPoint3* weight) const;
    const NiPoint3& GetWeight(const TESObjectREFR& reference, NiPoint3& weight) const;
};

// src: PC_PDB_2019 0x1405b2250
void TESNPC::ScaleSkinBones(ReferenceHandle ahRequester, NiAVObject* apRoot, const NiPoint3* weight) const {
    BoneScaleMap kboneScaleMap;
    NiPointer<TESObjectREFR> sprequester;
    BoneScaleMap* scales = &kboneScaleMap;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahRequester, sprequester);
    TESObjectREFR* const object = sprequester.pointer;

    if (!weight && object) {
        NiPoint3 referenceWeight;
        referenceWeight = NiPoint3_ZERO;
        GetWeight(*object, referenceWeight);
        FillBoneScaleMap(apRoot, scales, &referenceWeight);
    } else {
        FillBoneScaleMap(apRoot, scales, weight);
    }
    ScaleSkinBones(ahRequester, apRoot, scales, false);
    if (object)
        object->DecRefCount();
}
}   // namespace ns_TESNPC_ScaleSkinBones_BSPointerHandle_TESObjectREFR

// @f4 0x1405b2380  shared/tesforms/character/TESNPC.cpp:6593
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
namespace ns_TESNPC_ScaleSkinBones_BSSkin {
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1405b2380 (function name, parameter names and the locals)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts; untouched ranges are gaps named by their offset)
// The body builds on another contributor's attempt at this row, rewritten with the PDB's names and layouts.

class NiAVObject;
class NiObjectNET;
class TESNPC;

// src: PDB 1.10.155 (namespace, GenerateCRC and its parameters)
namespace BSCRC32
{
    void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiValue, unsigned int auiSeed);
}

// src: PDB 1.10.155 (class, the member, DecRefCount reached through the base)
template <class TMember>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject) m_pObject->DecRefCount();
    }

    operator TMember*() const { return m_pObject; }
    TMember* operator->() const { return m_pObject; }

    TMember* m_pObject;   // 00
};

// src: PDB 1.10.155 (class template, operator[] and the members this function uses)
template <class TElement, class TAllocator>
class BSTArray : public TAllocator, public BSTArrayBase
{
public:
    TElement& operator[](unsigned int auiIndex) { return this->data[auiIndex]; }
    const TElement& operator[](unsigned int auiIndex) const { return static_cast<const TElement*>(this->data)[auiIndex]; }
};

// src: PDB 1.10.155 (entry struct and the storage members at their offsets)
template <class TMapKey, class TMapValue>
struct BSTScatterTableEntry
{
    TMapKey key;        // 00
    TMapValue value;    // 08
    BSTScatterTableEntry* pNext;   // 18
};

template <class TMapKey, class TMapValue>
struct BSTDefaultScatterTable;

template <class TMapKey, class TMapValue, template <class, class> class TTable>
class BSTHashMap
{
public:
    typedef BSTScatterTableEntry<TMapKey, TMapValue> Entry;

    Entry* GetAtEntry(Entry* apTable, unsigned int auiHash, const TMapKey& arKey) const
    {
        Entry* pFound = 0;
        if (apTable)
        {
            Entry* pEntry = &apTable[auiHash & (uiSize - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->key.pData == arKey.pData)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        return pFound;
    }

    bool GetAt(const TMapKey& arKey, TMapValue& arValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(arKey.pData), 0);
        Entry* pEntry = GetAtEntry(pTable, uiHash, arKey);
        bool bFound = pEntry != 0;
        if (bFound)
        {
            arValue.x = pEntry->value.x;
            arValue.y = pEntry->value.y;
            arValue.z = pEntry->value.z;
        }
        return bFound;
    }

    unsigned char unknown000[0xc];
    unsigned int uiSize;          // 0c
    unsigned char unknown010[0x4];
    Entry* pTerminator;           // 18
    unsigned char unknown020[0x8];
    Entry* pTable;                // 28
};

// the PDB has no operator== for BSFixedString: compare the interned pointers (RULING 66.4)
inline bool operator==(const BSFixedString& aLhs, const BSFixedString& aRhs) { return aLhs.pData == aRhs.pData; }

// src: PDB 1.10.155 (class, the member at 0x10, GetName)
class NiObjectNET : public NiRefObject
{
public:
    const BSFixedString& GetName() const { return m_kName; }

    BSFixedString m_kName;   // 10
    unsigned char unknown018[0x108];
};

class NiAVObject : public NiObjectNET
{
};

class BSFlattenedBoneRef;

// src: PDB 1.10.155 (class, nested struct FlattenedBone with its member, the members at their offsets, GetBoneByTransform)
class BSFlattenedBoneTree : public NiAVObject
{
public:
    struct FlattenedBone
    {
        unsigned char unknown000[0x90];
        BSFixedString Name;   // 90
        unsigned char unknown098[0x8];
    };

    static bool GetBoneByTransform(const NiAVObject* apRootParent, const NiTransform* const apTransform,
                                   BSFlattenedBoneRef& arRef);

    unsigned char unknown120[0x20];
    int iBoneCount;       // 140
    int iExpandedBoneCount;
    FlattenedBone* pBoneA;   // 148
    unsigned char unknown150[0x30];
};

// src: PDB 1.10.155 (function name; the shared empty interned string, built on first use)
inline const BSFixedString& BSShaderDataEmptyPath()
{
    static BSFixedString empty("");
    return empty;
}

// src: PDB 1.10.155 (class, members at their offsets, GetName)
class BSFlattenedBoneRef
{
public:
    BSFlattenedBoneRef() : iBone(-1) {}

    const BSFixedString& GetName() const
    {
        const BSFixedString* pName = &BSShaderDataEmptyPath();
        if (spBaseObj)
        {
            if (iBone >= 0)
                pName = &static_cast<BSFlattenedBoneTree*>(spBaseObj.m_pObject)->pBoneA[iBone].Name;
            else
                pName = &spBaseObj->GetName();
        }
        return *pName;
    }

    NiPointer<NiAVObject> spBaseObj;   // 00
    int iBone;                          // 08
};


// a .data global with no name in the shared map: the neck bone's name (cneckBoneName, src: PDB 1.10.155)
extern BSFixedString cneckBoneName;

namespace BSSkin
{
    class BoneData;

    // src: PDB 1.10.155 (class, members at their offsets, SetScales)
    class Instance : public NiRefObject
    {
    public:
        void SetScales(const NiPoint3A* apScales, unsigned int auiBoneCount);
        unsigned int QNumBones() const { return BoneTransA.size; }
        const BSTArray<const NiAVObject*, BSTArrayHeapAllocator>& QBones() const { return BoneA; }
        const BSTArray<const NiTransform*, BSTArrayHeapAllocator>& QBoneTransforms() const { return BoneTransA; }
        const NiAVObject* QRootParent() const { return pRootParent; }

        BSTArray<const NiAVObject*, BSTArrayHeapAllocator> BoneA;            // 10
        BSTArray<const NiTransform*, BSTArrayHeapAllocator> BoneTransA;      // 28
        NiPointer<BoneData> spBoneData;                                      // 40
        const NiAVObject* pRootParent;                                       // 48
        unsigned char unknown050[0x70];
    };
}

// src: PDB 1.10.155 (class, the static member)
class TESNPC
{
public:
    static void ScaleSkinBones(BSSkin::Instance* apTargetSkin,
                               const BSTHashMap<BSFixedString, NiPoint3, BSTDefaultScatterTable >* apBoneScaleMap,
                               const BSTHashMap<BSFixedString, NiPoint3, BSTDefaultScatterTable >* apScaleModifiers,
                               const NiPoint3* apNeckFatAdjustment);
};

typedef BSTHashMap<BSFixedString, NiPoint3, BSTDefaultScatterTable > BoneScaleMap;

// src: PC_PDB_2019 0x1405b2380
void TESNPC::ScaleSkinBones(BSSkin::Instance* apTargetSkin, const BoneScaleMap* apBoneScaleMap,
                            const BoneScaleMap* apScaleModifiers, const NiPoint3* apNeckFatAdjustment)
{
    unsigned int uiBoneCount = apTargetSkin->QNumBones();
    if (uiBoneCount && apBoneScaleMap)
    {
        MemoryManager::AutoScrapBuffer kscaleBuf(uiBoneCount * sizeof(NiPoint3A), 16);
        NiPoint3A* pScales = static_cast<NiPoint3A*>(kscaleBuf.pPtr);
        for (unsigned int uiBoneIndex = 0; uiBoneIndex < uiBoneCount; ++uiBoneIndex)
        {
            const NiAVObject* pBone = apTargetSkin->QBones()[uiBoneIndex];
            NiPoint3 kScale;
            kScale.x = 0.0f;
            kScale.y = 1.0f;
            kScale.z = 1.0f;

            BSFixedString name;
            if (pBone)
            {
                name = pBone->GetName();
            }
            else
            {
                BSFlattenedBoneRef ref;
                if (BSFlattenedBoneTree::GetBoneByTransform(apTargetSkin->QRootParent(), apTargetSkin->QBoneTransforms()[uiBoneIndex], ref))
                    name = ref.GetName();
            }

            if (name.QLength())
            {
                apBoneScaleMap->GetAt(name, kScale);
                if (apNeckFatAdjustment && name == cneckBoneName)
                {
                    kScale.y += apNeckFatAdjustment->y;
                    kScale.z += apNeckFatAdjustment->z;
                    kScale.x = 1.0f;
                }

                if (apScaleModifiers)
                {
                    NiPoint3 kModifier;
                    if (apScaleModifiers->GetAt(name, kModifier))
                    {
                        kScale.y += kModifier.y;
                        kScale.z += kModifier.z;
                        kScale.x = 1.0f;
                    }
                }
            }

            pScales[uiBoneIndex] = kScale;
        }
        apTargetSkin->SetScales(pScales, uiBoneCount);
    }
    else
    {
        apTargetSkin->SetScales(0, 0);
    }
}
}   // namespace ns_TESNPC_ScaleSkinBones_BSSkin
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")

// @f4 0x1405b26d0  shared/tesforms/character/TESNPC.cpp:6819
namespace ns_TESNPC_ScaleSkinBone {
// src: PC_PDB_2019 0x1405b26d0 (function name, parameter and local names)
// src: PDB 1.10.155 (class, struct, member, method and parameter names, bases, virtual slots and layouts of
// the stand-in types; untouched ranges are gaps named by their offset)

class NiAVObject;
class NiNode;
class NiSwitchNode;
class NiTriStrips;
class NiTriBasedGeom;
class NiTriShape;
class NiParticles;
class NiParticleSystem;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class NiStream;
class NiObjectGroup;
class NiUpdateData;
class PerformOpFunc;
class NiRTTI;
class NiTimeController;

namespace BSStringPool
{
    class Entry;
}


// src: PDB 1.10.155 (member, the assignment and its parameter)
template <class TObject>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(TObject* apObject) : m_pObject(apObject) { Acquire(apObject); }
    ~NiPointer() { Release(m_pObject); }

    TObject* operator->() const { return m_pObject; }
    TObject* getPtr() const { return m_pObject; }
    operator TObject*() const { return m_pObject; }

protected:
    TObject* Acquire(TObject* apObject)
    {
        if (apObject)
            apObject->IncRefCount();
        return apObject;
    }

    void Release(TObject* apObject)
    {
        if (apObject)
            apObject->DecRefCount();
    }

    TObject* m_pObject;
};

// src: PDB 1.10.155 (class, members, the assignment and its parameter)
class NiPoint4
{
public:
    const NiPoint4& operator=(const NiPoint4& arRhs)
    {
        float fw = arRhs.w;
        float fz = arRhs.z;
        float fy = arRhs.y;
        float fx = arRhs.x;
        x = fx;
        y = fy;
        z = fz;
        w = fw;
        return *this;
    }

    // align(16): measured need; the function differs on both unit flag sets without it
    __declspec(align(16)) float x;
    float y;
    float z;
    float w;
};

// src: PDB 1.10.155 (class, the copy constructor and its parameter, static members and the entry array; the size, 0x30)
class NiMatrix3
{
public:
    NiMatrix3(const NiMatrix3& aRhs)
    {
        _mm_store_ps(&m_pEntry[0].x, _mm_load_ps(&aRhs.m_pEntry[0].x));
        _mm_store_ps(&m_pEntry[1].x, _mm_load_ps(&aRhs.m_pEntry[1].x));
        _mm_store_ps(&m_pEntry[2].x, _mm_load_ps(&aRhs.m_pEntry[2].x));
    }

    static const NiMatrix3 ZERO;
    static const NiMatrix3 IDENTITY;

    NiPoint4 m_pEntry[3];
};

// src: PDB 1.10.155 (class, members m_Rotate, m_Translate and m_fScale; the size, 0x40)
class NiTransform
{
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};


// src: PDB 1.10.155 (base, virtual slots 40 to 57, members m_pkParent, m_kLocal and m_kWorld; the size, 0x120)
class NiAVObject : public NiObjectNET
{
public:
    virtual ~NiAVObject();
    virtual void UpdateControllers(NiUpdateData&);
    virtual void PerformOp(PerformOpFunc&);
    virtual void AttachProperty(NiAlphaProperty*);
    virtual void SetMaterialNeedsUpdate(bool);
    virtual void SetDefaultMaterialNeedsUpdateFlag(bool);
    virtual void SetAppCulled(bool);
    virtual NiAVObject* GetObjectByName(const BSFixedString&);
    virtual void SetSelectiveUpdateFlags(bool&, bool, bool&);
    virtual void UpdateDownwardPass(NiUpdateData&, unsigned int);
    virtual void UpdateSelectedDownwardPass(NiUpdateData&, unsigned int);
    virtual void UpdateRigidDownwardPass(NiUpdateData&, unsigned int);
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData(NiUpdateData*);
    virtual void UpdateTransformAndBounds(NiUpdateData&);
    virtual void UpdateTransforms(NiUpdateData&);
    virtual void PreAttachUpdate(NiNode*, NiUpdateData&);
    virtual void PostAttachUpdate();
    virtual void OnVisible(NiCullingProcess&);

    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    unsigned char unknown0b0[0x70];
};

// src: PDB 1.10.155 (members, the destructor, GetSize and GetAt and its parameter)
template <class T, class TInterface>
class NiTArray
{
public:
    virtual ~NiTArray();

    unsigned int GetSize() const { return m_usSize; }
    const T& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }

protected:
    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

template <class T>
class NiTNewInterface;

// src: PDB 1.10.155 (base)
template <class T>
class NiTObjectArray : public NiTArray<T, NiTNewInterface<T> >
{
};

// src: PDB 1.10.155 (base, virtual slots 58 to 66 with their parameters, overload pairs in descending slot
// order, member m_kChildren; the size, 0x140)
class NiNode : public NiAVObject
{
public:
    virtual ~NiNode();
    virtual void AttachChild(NiAVObject*, bool);
    virtual void InsertChildAt(unsigned int, NiAVObject*);
    virtual void DetachChild(NiAVObject*);
    virtual void DetachChild(NiAVObject*, NiPointer<NiAVObject>&);
    virtual void DetachChildAt(unsigned int);
    virtual void DetachChildAt(unsigned int, NiPointer<NiAVObject>&);
    virtual void SetAt(unsigned int, NiAVObject*);
    virtual void SetAt(unsigned int, NiAVObject*, NiPointer<NiAVObject>&);
    virtual void UpdateUpwardPass(NiUpdateData&);

    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
    unsigned char unknown138[0x8];
};

class BSFlattenedBoneRef;

// The identity rotation constant (src: PDB 1.10.155, the static member NiMatrix3::IDENTITY), which the shared
// map does not name
extern const NiMatrix3 NiMatrix3_IDENTITY;

// src: PDB 1.10.155 (class, base over NiNode, the nested FlattenedBone struct and its members, GetBoneByName
// and SetBoneRotate and their parameters, members iBoneCount, iExpandedBoneCount and pBoneA; the size, 0x180)
class BSFlattenedBoneTree : public NiNode
{
public:
    struct FlattenedBone
    {
        NiTransform Local;
        NiTransform World;
        short iParent;
        short iFirstChild;
        unsigned short uiChildCount;
        short iNextSibling;
        NiPointer<NiNode> spGBNode;
        BSFixedString Name;
        bool bDeferredAttach;
        unsigned char unknown099[0x7];
    };

    static bool GetBoneByName(NiAVObject* apRoot, const BSFixedString& arName, BSFlattenedBoneRef& arOutRef);
    void SetBoneRotate(int aiBone, const NiMatrix3& kRot);

    int iBoneCount;
    int iExpandedBoneCount;
    FlattenedBone* pBoneA;
    unsigned char unknown150[0x30];
};

// src: PDB 1.10.155 (class, members spBaseObj and iBone, the default constructor, GetRotate and SetRotate
// and their parameters; the size, 0x10)
class BSFlattenedBoneRef
{
public:
    BSFlattenedBoneRef() : spBaseObj(), iBone(-1) {}

    const NiMatrix3& GetRotate() const
    {
        const NiMatrix3* pRotate = &NiMatrix3_IDENTITY;
        if (spBaseObj)
        {
            if (iBone >= 0)
            {
                const BSFlattenedBoneTree::FlattenedBone& rBone = static_cast<BSFlattenedBoneTree*>(spBaseObj.getPtr())->pBoneA[iBone];
                if (rBone.spGBNode)
                    pRotate = &rBone.spGBNode->m_kLocal.m_Rotate;
                else
                    pRotate = &rBone.Local.m_Rotate;
            }
            else
                pRotate = &spBaseObj->m_kLocal.m_Rotate;
        }
        return *pRotate;
    }

    void SetRotate(const NiMatrix3& arRotate) const
    {
        if (spBaseObj)
        {
            if (iBone >= 0)
                static_cast<BSFlattenedBoneTree*>(spBaseObj.getPtr())->SetBoneRotate(iBone, arRotate);
            else
                spBaseObj->m_kLocal.m_Rotate = arRotate;
        }
    }

    NiPointer<NiAVObject> spBaseObj;
    int iBone;
};

// src: PDB 1.10.155 (class BSUtilities: GetFlattenedBoneTree and NonUniformScaleAVObject and their parameters)
class BSUtilities
{
public:
    static BSFlattenedBoneTree* GetFlattenedBoneTree(NiAVObject* apObj);
    static void NonUniformScaleAVObject(NiMatrix3& arRot, float afXMult, float afYMult, float afZMult);
};

// src: PDB 1.10.155 (class TESNPC: ScaleSkinBone and its parameters)
class TESNPC
{
public:
    static void ScaleSkinBone(NiAVObject* apRoot, const char* apBoneName, NiPoint3& arkScale);
};

// Scale the named bone's rotation by the given scale's Y and Z (its X stays): on a flattened bone tree the bone
// is reached by name through the tree's bone reference, and without one through the object's own named child.
void TESNPC::ScaleSkinBone(NiAVObject* apRoot, const char* apBoneName, NiPoint3& arkScale)
{
    BSFixedString cboneName(apBoneName);
    BSFlattenedBoneTree* pBoneTree = BSUtilities::GetFlattenedBoneTree(apRoot);
    if (pBoneTree && pBoneTree->iBoneCount != 0)
    {
        for (unsigned int uiBone = 0; uiBone < static_cast<unsigned int>(pBoneTree->iBoneCount); ++uiBone)
        {
            BSFlattenedBoneRef foundBone;
            if (BSFlattenedBoneTree::GetBoneByName(pBoneTree, cboneName, foundBone))
            {
                NiMatrix3 rot = foundBone.GetRotate();
                BSUtilities::NonUniformScaleAVObject(rot, 1.0f, arkScale.y, arkScale.z);
                foundBone.SetRotate(rot);
            }
        }
    }
    else
    {
        NiAVObject* pBone = apRoot->GetObjectByName(cboneName);
        if (pBone)
        {
            NiMatrix3 rot = pBone->m_kLocal.m_Rotate;
            BSUtilities::NonUniformScaleAVObject(rot, 1.0f, arkScale.y, arkScale.z);
            pBone->m_kLocal.m_Rotate = rot;
        }
    }
}
}   // namespace ns_TESNPC_ScaleSkinBone

// @f4 0x1405b3000  shared/tesforms/character/TESNPC.cpp:772
namespace ns_TESNPC_GetRootBehaviorGraphName_TESRace {
class TESRace {
public:
  char pad[0x2e8];
  TESModel behaviorGraph[2];
  BSFixedString rootBehaviorGraphName[2];
};
namespace FilePathUtilities {
bool SplitPath(const char *apFilePath, BSStaticStringT<260> &arsDirName,
               BSStaticStringT<260> &arsFileName);
}
namespace AnimationSystemUtils {
bool GetPotentialFirstPersonProject(const char *apRaceFormProject,
                                    BSFixedString &arFirstPersonProject);
bool GetRootBehaviorFilenameFromProject(const char *apRootDir,
                                        const char *apProjectFilename,
                                        BSStaticStringT<260> &arsFilePath);
}
class TESNPC {
public:
  static bool GetRootBehaviorGraphName(const TESRace &arRace, SEX aeSex,
                                       BSFixedString &arOutFileName,
                                       bool abFirst);
};
// src: PC_PDB_2019 0x1405b3000
bool TESNPC::GetRootBehaviorGraphName(const TESRace &arRace, SEX aeSex,
                                      BSFixedString &arOutFileName,
                                      bool abFirst) {
  bool result = false;
  if (!abFirst) {
    arOutFileName = arRace.rootBehaviorGraphName[aeSex];
    result = arOutFileName.QLength() != 0;
  }
  if (!result) {
    BSFixedString firstPersonProject;
    const char *project;
    if (abFirst && AnimationSystemUtils::GetPotentialFirstPersonProject(
                       arRace.behaviorGraph[aeSex].GetModel(),
                       firstPersonProject))
      project = firstPersonProject.QString();
    else
      project = arRace.behaviorGraph[aeSex].GetModel();
    BSStaticStringT<260> rootgraphname;
    BSStaticStringT<260> rootdir;
    BSStaticStringT<260> filename;
    FilePathUtilities::SplitPath(project, rootdir, filename);
    if (AnimationSystemUtils::GetRootBehaviorFilenameFromProject(
            rootdir.c_str(), filename.c_str(), rootgraphname)) {
      arOutFileName = BSFixedString(rootgraphname.c_str());
      result = true;
    }
  }
  return result;
}
}   // namespace ns_TESNPC_GetRootBehaviorGraphName_TESRace

// @f4 0x1405b3990  shared/tesforms/character/TESNPC.cpp:5536
namespace ns_TESNPC_AddRelationship {
class BGSRelationship;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);

inline MemoryManager& GetMemoryManager() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

struct PendingList;
void BSTArrayHeapAllocator_ctor(PendingList* list);
void BSTArrayBase_ctor(void* base);

// A heap-allocated BSTArray of pending items.  src: modding community (BSTArray)
struct PendingList {
    PendingList() {
        BSTArrayHeapAllocator_ctor(this);
        BSTArrayBase_ctor(&size);
    }

    void* data;
    uint32_t capacity;
    uint32_t unk0c;
    uint32_t size;
    uint32_t unk14;
};

void AddUnique_BGSRelationship_BSTArrayHeapAllocator(PendingList* list, void* const* item);

struct TESNPC {
    void TESNPC_AddRelationship(void* item);

    uint8_t unk00[0x2f0];
    PendingList* pRelationshipA;
};

// Queues item, creating the pending list on first use.
void TESNPC::TESNPC_AddRelationship(void* apRel) {
    if (!pRelationshipA) {
        void* memory = GetMemoryManager().Allocate(sizeof(PendingList), 0, false);
        pRelationshipA = memory ? new (memory) PendingList() : 0;
    }
    AddUnique_BGSRelationship_BSTArrayHeapAllocator(pRelationshipA, &apRel);
}
}   // namespace ns_TESNPC_AddRelationship

// @f4 0x1405b3f00  shared/tesforms/character/TESNPC.cpp:322
namespace ns_TESNPC_ClearUniqueActor {
// src: modding community, TESForm layout and record flags
class TESFile;
class TESForm {
public:
    virtual ~TESForm();

    TESFile** sourceFiles;
    enum RecordFlag : uint32_t {
        kTemporary = 1u << 14
    };

    uint32_t formFlags;
    uint32_t formID;

    bool IsTemporary() const
    {
        return (formFlags & kTemporary) != 0;
    }
};


// src: reasoned name, chained bucket with a key and mapped form
struct FormEditorIDEntry {
    const char* editorID;
    TESForm* form;
    FormEditorIDEntry* next;
};

extern uint32_t UniqueActorMap_uiSize;
extern uint32_t UniqueActorMap_uiFree;
extern FormEditorIDEntry* UniqueActorMap_pTerminator;
extern FormEditorIDEntry* UniqueActorMap_pTable;
extern BSReadWriteLock UniqueActorLock;

const char* TESObjectREFR_GetOriginalObjectReference(TESForm* form);
void BSReadWriteLock_LockForWrite(BSReadWriteLock* lock);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, const char* editorID, uint32_t seed);

// src: reasoned name, scopes a write lock around the lookup table update
class FormEditorIDWriteGuard {
public:
    explicit FormEditorIDWriteGuard(BSReadWriteLock& lock) : lock(lock)
    {
        BSReadWriteLock_LockForWrite(&lock);
    }

    ~FormEditorIDWriteGuard()
    {
        lock.UnlockWrite();
    }

private:
    BSReadWriteLock& lock;
};

// src: reasoned name, removes a form's editor ID from the lookup table
void RemoveFormEditorID(TESForm* form)
{
    if (!form || form->IsTemporary() || !form->formID) {
        return;
    }

    const char* editorID = TESObjectREFR_GetOriginalObjectReference(form);
    FormEditorIDWriteGuard guard(UniqueActorLock);

    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, editorID, 0);

        if (UniqueActorMap_pTable) {
            FormEditorIDEntry* entry = &UniqueActorMap_pTable[(UniqueActorMap_uiSize - 1) & hash];
            if (entry->next) {
                FormEditorIDEntry* end = UniqueActorMap_pTerminator;
                FormEditorIDEntry* previous = nullptr;
                do {
                    if (entry->editorID == editorID) {
                        FormEditorIDEntry* next = entry->next;
                        if (next == end) {
                            if (previous) {
                                previous->next = end;
                            }
                            entry->next = nullptr;
                        } else {
                            entry->next = nullptr;
                            memcpy_s(entry, sizeof(*entry), next, sizeof(*next));
                            next->next = nullptr;
                        }
                        ++UniqueActorMap_uiFree;
                        break;
                    }

                    previous = entry;
                    entry = entry->next;
                } while (entry != end);
            }
        }
    }
}
}   // namespace ns_TESNPC_ClearUniqueActor

// @f4 0x1405b4000  shared/tesforms/character/TESNPC.cpp:337
namespace ns_TESNPC_GetUniqueActor {
// src: RTTI (class key)
// src: RTTI (class key)
class TESNPC;


// Holds a read lock for its lifetime.  src: modding community (Buffout 4 PDB)
struct BSAutoReadLock {
    explicit BSAutoReadLock(BSReadWriteLock& lock) : lock(lock) { lock.LockForRead(); }
    ~BSAutoReadLock() { lock.UnlockRead(); }

    BSReadWriteLock& lock;
};

// CRC-32 hashes.  src: modding community (Buffout 4 PDB)
struct BSCRC32 {
    // BSCRC32::GenerateCRC(uint&, unsigned __int64, uint)  // src: modding community (Buffout 4 PDB)
    static void GenerateCRC(uint32_t& crc, uint64_t value, uint32_t start);
};

// One slot of the unique-actor hash table.  src: reasoned (key, value, next: 24 bytes)
struct UniqueActorEntry {
    const TESNPC* key;
    Actor* value;
    UniqueActorEntry* next;
};

// A hash table from actor base to its unique actor.  src: reasoned (the BSTScatterTable layout: capacity at +0x0C, the end
// marker at +0x18, the entries at +0x28)
struct UniqueActorMap {
    UniqueActorEntry* Find(const TESNPC* const& key) const
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(key), 0);
        if (!entries) {
            return 0;
        }
        UniqueActorEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry || !entry->next) {
            return 0;
        }
        while (entry && entry->key != key) {
            entry = entry->next;
            if (entry && entry == sentinel) {
                return 0;
            }
        }
        return entry;
    }

    uint64_t pad00;
    uint32_t pad08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    UniqueActorEntry* sentinel;
    uint64_t pad20;
    UniqueActorEntry* entries;
};

// The actor of each unique actor base.  src: reasoned (read by GetUniqueActor)
extern UniqueActorMap UniqueActorMap_2;
// The lock of the unique actor table.  src: reasoned (held while they are read)
extern BSReadWriteLock UniqueActorLock;

// An actor base.  src: RTTI
class TESNPC {
public:
    static Actor* GetUniqueActor(TESNPC* npc);
};

// The one actor made from a unique actor base, or none.  src: modding community (Buffout 4 PDB)
Actor* TESNPC::GetUniqueActor(TESNPC* apNPC)
{
    Actor* result = 0;
    if (apNPC) {
        BSAutoReadLock locker(UniqueActorLock);
        UniqueActorEntry* entry = UniqueActorMap_2.Find(apNPC);
        if (entry) {
            result = entry->value;
        }
    }
    return result;
}
}   // namespace ns_TESNPC_GetUniqueActor

// @f4 0x1405b58e0  shared/tesforms/character/TESNPC.cpp:5242
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_TESNPC_CalculateBodyTintColor {
#define BSTARRAY_SPECIAL_MEMBERS

namespace BGSCharacterTint {
namespace Template {
class Groups;
struct Entry {
    char description[0x18];
    unsigned eSlot;
};
} // namespace Template
class Entry {
  public:
    virtual ~Entry();
    Template::Entry *pTemplate;
    unsigned short usIDLink;
    unsigned char cTintingValue;
};

class PaletteEntry : public Entry {
  public:
    unsigned uiTintingColor;
};

class EntryArray : public BSTArrayHeapAllocator, public BSTArrayBase {
  public:
    EntryArray() { size = 0; }
    void Clear() {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
    struct iterator {
        Entry **p;
        iterator(Entry **v) : p(v) {}
        bool operator!=(const iterator &v) const { return p != v.p; }
        iterator &operator++() {
            ++p;
            return *this;
        }
        Entry *operator*() const { return *p; }
    };
    iterator begin() const { return !size ? 0 : static_cast<Entry **>(data); }
    iterator end() const { return !size ? 0 : static_cast<Entry **>(data) + size; }
    ~EntryArray() { Clear(); }
};

class Entries : public EntryArray {
  public:
    Entry *GetFirstEntryForSlot(unsigned slot) {
        for (auto it = begin(), last = end(); it != last; ++it) {
            Entry *e = *it;
            if (e->pTemplate && e->pTemplate->eSlot == slot) {
                return e;
            }
        }
        return 0;
    }

    void RemoveAll() {
        iterator first = begin();
        iterator last = end();
        for (; first != last; ++first)
            delete *first;
        Clear();
    }
    ~Entries() { RemoveAll(); }
};
} // namespace BGSCharacterTint
using BGSCharacterTint::Entries;
using BGSCharacterTint::Entry;

class NiColorA {
  public:
    float r, g, b, a;
    void Set(unsigned char red, unsigned char green, unsigned char blue, unsigned char alpha) {
        const float scale = 1.f / 255.f;
        r = red * scale;
        g = green * scale;
        b = blue * scale;
        a = alpha * scale;
    }
};

class TESRace {
  public:
    char raceData[0x698];
    struct FaceData {
        const BGSCharacterTint::Template::Groups *groups;
    };
    FaceData *pFaceRelatedData[2];
};

class PlayerCharacter {
  public:
    char actorState[0xd00];
    Entries *pTintingData;
};
extern PlayerCharacter *pPlayer_2;
extern bool BSFaceGenManager_bUseFaceGenPreprocessedHeads_uValue_str;
class TESActorBase : public TESForm {
  public:
    char components[0x1b8 - sizeof(TESForm)];
};

class TESNPC : public TESActorBase {
  public:
    TESRace *pRace;
    char npcData[0x2ea - 0x1c0];
    unsigned char uiBodyTintColorR, uiBodyTintColorG, uiBodyTintColorB, uiBodyTintColorA;
    char tintData[0x300 - 0x2ee];
    Entries *pTintingData;

    void CalculateBodyTintColor(NiColorA &, Entry *, bool, bool);
};
extern bool BSFaceGenManager_CheckNPCUsesPreCalcFace(TESNPC *);
extern void BGSCharacterTint_Entries_CopyFrom(Entries *, const Entries &);
extern SEX TESActorBase_GetSex(const TESActorBase *);
extern void BGSCharacterTint_Entries_MakeContiguous(Entries *, const BGSCharacterTint::Template::Groups *);

// src: PC_PDB_2019 0x1405b58e0
void TESNPC::CalculateBodyTintColor(NiColorA &arResult, Entry *apSkinToneTintingEntry, bool abForceCalculate,
                                    bool abAllowCheckout) {
    bool isPlayer = GetFormID() == 7;
    if (abForceCalculate || isPlayer || !BSFaceGenManager_bUseFaceGenPreprocessedHeads_uValue_str || !BSFaceGenManager_CheckNPCUsesPreCalcFace(this)) {
        Entries tintingArray;
        Entry *tint = 0;
        if (apSkinToneTintingEntry) {
            tint = apSkinToneTintingEntry;
        } else {
            if (pPlayer_2 && isPlayer)
                BGSCharacterTint_Entries_CopyFrom(&tintingArray, *pPlayer_2->pTintingData);
            else if (pTintingData)
                BGSCharacterTint_Entries_CopyFrom(&tintingArray, *pTintingData);
            TESRace *race = pRace;
            TESRace::FaceData *face = race ? race->pFaceRelatedData[TESActorBase_GetSex(this)] : 0;
            BGSCharacterTint_Entries_MakeContiguous(&tintingArray, face ? face->groups : 0);
            tint = tintingArray.GetFirstEntryForSlot(12);
        }

        if (tint) {
            unsigned color = static_cast<BGSCharacterTint::PaletteEntry *>(tint)->uiTintingColor;
            static const float inv255 = 1.f / 255.f;
            NiColorA tintColor = {float((unsigned char)color) * inv255,
                                  float((unsigned char)((unsigned short)color >> 8)) * inv255,
                                  float((unsigned char)(color >> 16)) * inv255, 1};
            uiBodyTintColorR = (unsigned char)(tintColor.r * 255.f);
            uiBodyTintColorG = (unsigned char)(tintColor.g * 255.f);
            uiBodyTintColorB = (unsigned char)(tintColor.b * 255.f);
            uiBodyTintColorA = (unsigned char)(tint->cTintingValue * .01f * 255.f);
        } else {
            uiBodyTintColorR = 128;
            uiBodyTintColorG = 128;
            uiBodyTintColorB = 128;
            uiBodyTintColorA = 255;
        }
    }
    arResult.Set(uiBodyTintColorR, uiBodyTintColorG, uiBodyTintColorB, uiBodyTintColorA);
}
}   // namespace ns_TESNPC_CalculateBodyTintColor
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1405b81b0  shared/tesforms/character/TESNPC.cpp:2876
namespace ns_TESNPC_CopyFromTemplateForms {
class BaseFormComponent;
class TESForm;
class TESActorBase;
class TESNPC;
class TESRace;
class TESClass;
class TESCombatStyle;
class TESFaction;
class TESFurniture;
class TESLevItem;
class TESObjectARMO;
class BGSVoiceType;
struct NPCHeadData;

// Component and form layout from their constructors and secondary vtables.
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
    virtual uint32_t GetComponentType() const;
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent(TESForm* owner);
    virtual void CopyComponent(BaseFormComponent* source);
    virtual void CopyComponent(BaseFormComponent* source, TESForm* owner);
};

class BSFixedStringCS {
public:
    BSFixedStringCS& operator=(const BSFixedStringCS& source);

private:
    const char* text;
};

class CreatureSounds {
public:
    void Copy(CreatureSounds* source);
};

class BGSSoundTagComponent : public BaseFormComponent {};

namespace BGSMod {
namespace Template {
class Items : public BaseFormComponent {
    uint8_t itemArray[0x18];
};
}
}

class TESForm {
public:
    struct VTable {
        uintptr_t beforeAddChange[0x68 / 8];
        bool (*AddChange)(TESForm*, int32_t);
        uintptr_t beforeObjectTemplateItems[(0x220 - 0x70) / 8];
        BGSMod::Template::Items* (*GetObjectTemplateItems)(TESForm*);
        uintptr_t beforeSoundTag[1];
        BGSSoundTagComponent* (*GetSoundTag)(TESForm*);
        uintptr_t beforeAutoCalc[(0x260 - 0x238) / 8];
        bool (*GetAutoCalc)(TESForm*);
        void (*SetAutoCalc)(TESForm*, bool);
        uintptr_t beforeCombatStyle[(0x340 - 0x270) / 8];
        TESCombatStyle* (*GetCombatStyle)(TESForm*);
        void (*SetCombatStyle)(TESForm*, TESCombatStyle*);
    };

    const VTable* Virtuals() const { return *reinterpret_cast<const VTable* const*>(this); }
    virtual ~TESForm();

    uint64_t sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFlags;
    uint8_t formType;
    uint8_t field1B[5];
};

class TESBoundObject : public TESForm {
public:
    void CopyBoundData(TESBoundObject* source);

    int16_t bounds[2][3];
    BGSMod::Template::Items objectTemplate;
    uint8_t previewTransform[0x10];
    BGSSoundTagComponent soundTag;
};

class TESBoundAnimObject : public TESBoundObject {};

void SetFormComponentWord7(void* data, uint16_t value);
void SetFormComponentWord8(void* data, uint16_t value);
void SetFormComponentWord9(void* data, uint16_t value);
void SetFormComponentWord10(void* data, uint16_t value);

class TESActorBaseData : public BaseFormComponent {
public:
    enum TEMPLATE_USE_FLAG {
        kTraits,
        kStats,
        kFactions,
        kSpellList,
        kAIData,
        kAIPackages,
        kModelAnimation,
        kBaseData,
        kInventory,
        kScript,
        kDefaultPackageList,
        kAttackData,
        kKeywords,
        kTemplateUseFlagCount
    };

    virtual void CopyFromTemplateForms(TESActorBase** templates);
    bool GetUsesTemplate() const;
    bool QCopiedTemplate();
    void SetCopiedTemplate(bool copied);
    bool GetTemplateUseFlag(TEMPLATE_USE_FLAG flag) const;
    static TESForm* GetLeveledTemplateForFlagInHierarchy(TESActorBase* actor, TEMPLATE_USE_FLAG flag);
    void SetTemplateForm(TESForm* form, TEMPLATE_USE_FLAG flag);
    void SetVoiceType(BGSVoiceType* voice);
    void SetFlags(int32_t flags);
    void SetFlagBit(int32_t flag, bool value, bool notify);
    void SetXPValueOffset(int16_t offset);
    void SetLevel(uint16_t value) { SetFormComponentWord7(this, value); }
    void SetCalcLevelMin(uint16_t value) { SetFormComponentWord8(this, value); }
    void SetCalcLevelMax(uint16_t value) { SetFormComponentWord9(this, value); }
    TESActorBaseData& GetActorBaseData() { return *this; }

    uint32_t actorFlags;
    int16_t xpValueOffset;
    uint16_t level;
    uint16_t calcLevelMin;
    uint16_t calcLevelMax;
    uint16_t dispositionBase;
    uint16_t templateUseFlags;
    uint16_t bleedoutOverride;
    uint8_t beforeDeathItem[6];
    TESLevItem* deathItem;
    BGSVoiceType* voiceType;
    uint8_t remainingActorData[0x38];

protected:
    bool HasCreatureSounds() const { return (actorFlags >> 8) & 1; }
    bool UsesPlayerLevel() const { return (actorFlags >> 7) & 1; }
    void CopyFactions(const TESActorBaseData& source);
};

class TESContainer : public BaseFormComponent { uint8_t items[0x10]; };
class TESSpellList : public BaseFormComponent {
public:
    virtual void CopyComponent(BaseFormComponent* source);
    uint64_t spellData;
};
class TESAIForm : public BaseFormComponent {
public:
    void CopyAIData(TESAIForm* source);
    void CopyAIPackageList(TESAIForm* source);
    uint8_t aiAndPackageData[0x20];
};
class TESFullName : public BaseFormComponent {
public:
    virtual void CopyComponent(BaseFormComponent* source);
    BSFixedStringCS fullName;
};
class BGSDestructibleObjectForm : public BaseFormComponent {
public:
    virtual void CopyComponent(BaseFormComponent* source);
    uint64_t destructionData;
};
class BGSSkinForm : public BaseFormComponent { public: TESObjectARMO* skin; };
class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase {
public:
    virtual void CopyComponent(BaseFormComponent* source);
    uint8_t keywords[0x10];
};
class BGSAttackDataForm : public BaseFormComponent {
public:
    virtual void CopyComponent(BaseFormComponent* source);
    void SetAttackDataMap(BGSAttackDataMap* map);
    BGSAttackDataMap* attackDataMap;
};
class BGSPerkRankArray : public BaseFormComponent {
public:
    virtual void CopyComponent(BaseFormComponent* source);
    uint8_t perks[0x10];
};
class BGSPropertySheet : public BaseFormComponent {
public:
    virtual void CopyComponent(BaseFormComponent* source, TESForm* owner);
    uint64_t properties;
};

class TESActorBase : public TESBoundAnimObject,
                     public TESActorBaseData,
                     public TESContainer,
                     public TESSpellList,
                     public TESAIForm,
                     public TESFullName,
                     public ActorValueOwner,
                     public BGSDestructibleObjectForm,
                     public BGSSkinForm,
                     public BGSKeywordForm,
                     public BGSAttackDataForm,
                     public BGSPerkRankArray,
                     public BGSPropertySheet {};

class TESRace : public TESForm {
public:
    uint8_t beforeAttackData[0x78];
    BGSAttackDataForm attackData;
};

class TESRaceForm : public BaseFormComponent { public: TESRace* race; };
class BGSOverridePackCollection : public BaseFormComponent {
public:
    virtual void CopyComponent(BaseFormComponent* source);
    uint8_t overridePackages[0x30];
};
class BGSForcedLocRefType : public BaseFormComponent { uint64_t forcedLocRefType; };
class BGSNativeTerminalForm : public BaseFormComponent {
public:
    virtual void CopyComponent(BaseFormComponent* source);
    uint64_t terminal;
};
class MenuOpenCloseEvent;

class BGSAttachParentArray : public BaseFormComponent {
    uint8_t attachKeywords[0x10];
};

class TESNPC : public TESActorBase,
               public TESRaceForm,
               public BGSOverridePackCollection,
               public BGSForcedLocRefType,
               public BGSNativeTerminalForm,
               public BSTEventSink<MenuOpenCloseEvent> {
public:
    virtual void CopyFromTemplateForms(TESActorBase** templates);
    void UpdateAttachPointsFromRace(TESRace* oldRace);
    void CopyHeadData(const TESNPC* source, bool copyMorphs);
    void AutoCalcSkillsAttributes();
    TESClass* GetClass() const { return npcClass; }
    void SetClass(TESClass* value)
    {
        npcClass = value;
        Virtuals()->AddChange(this, 0x400);
    }

    BGSAttachParentArray attachParents;
    uint32_t npcData;
    uint16_t npcValue;
    uint8_t inventoryFlags;
    TESClass* npcClass;
    NPCHeadData* headData;
    BGSListForm* aiPackageList;
    TESCombatStyle* combatStyle;
    uint8_t faceData[0x18];
    NiPoint3 weight;
    float heightMin;
    float heightMax;
    union {
        CreatureSounds* creatureSounds;
        TESNPC* soundCreature;
    };
    BSFixedStringCS shortName;
    TESObjectARMO* farSkin;
    TESFurniture* furniture;
    BGSOutfit* defaultOutfit;
    BGSOutfit* sleepingOutfit;
    BGSListForm* defaultPackList;
    TESFaction* crimeFaction;
    uint8_t headPartData[0x19];
    uint8_t traitFlags;

private:
    static void CopyTemplateSkin(TESActorBaseData& data, TESObjectARMO*& skin,
                                 TESObjectARMO*& farSkin, uint16_t& npcValue, const TESNPC& source)
    {
        TESObjectARMO* templateSkin = source.skin;
        const uint16_t disposition = data.dispositionBase;
        skin = templateSkin;
        farSkin = source.farSkin;
        npcValue = source.npcValue;
        SetFormComponentWord10(&data, disposition);
    }

    void RecalculateSkillsIfReady()
    {
        if (Virtuals()->GetAutoCalc(this) && race && GetClass()) {
            if (Virtuals()->GetAutoCalc(this)) {
                AutoCalcSkillsAttributes();
            }
            Virtuals()->AddChange(this, 0x208);
        }
    }

    void SetSoundCreature(TESNPC* source);
    CreatureSounds* GetOrCreateCreatureSounds();
};

struct NPCTemplateResolver {
    TESNPC* npc;
    TESNPC*& source;
    TESActorBase**& templates;

    // Selects the template for the requested flag and resolves its own template if needed.
    TESNPC* TESNPC_lambda_7de9b697_operator_call(TESActorBaseData::TEMPLATE_USE_FLAG flag);
};

namespace TESObjectREFR_Events {
void SendResolveNPCTemplatesEvent(uint32_t formID);
}

extern "C" BaseFormComponent* TESForm_GetFormComponent_2(TESForm* form, uint32_t componentType);
extern void* GetInitializedRegistryObject25();
extern "C" __declspec(thread) uint32_t etMemContextS;  // Current heap context.

class ScopedNPCHeapContext {
public:
    ScopedNPCHeapContext() : previous(etMemContextS) { etMemContextS = 0x62; }
    ~ScopedNPCHeapContext() { etMemContextS = previous; }

private:
    uint32_t previous;
};

// src: PC_PDB_2019 0x1405b81b0
void TESNPC::CopyFromTemplateForms(TESActorBase** appForceTemplateA)
{
    ScopedNPCHeapContext heapContext;
    if ((!GetUsesTemplate() && !appForceTemplateA) || QCopiedTemplate()) {
        return;
    }

    TESObjectREFR_Events::SendResolveNPCTemplatesEvent(formID);
    TESNPC* pactor = 0;
    NPCTemplateResolver getactortocopy = {this, pactor, appForceTemplateA};

    if ((pactor = getactortocopy.TESNPC_lambda_7de9b697_operator_call(kInventory)) && GetTemplateUseFlag(kInventory)) {
        const uint32_t containerComponent = 'TNCC';
        BaseFormComponent* container = TESForm_GetFormComponent_2(this, containerComponent);
        BaseFormComponent* sourceContainer = TESForm_GetFormComponent_2(pactor, containerComponent);
        container->CopyComponent(sourceContainer);
        furniture = pactor->furniture;
        defaultOutfit = pactor->defaultOutfit;
        sleepingOutfit = pactor->sleepingOutfit;
        inventoryFlags = pactor->inventoryFlags;
    }

    if ((pactor = getactortocopy.TESNPC_lambda_7de9b697_operator_call(kBaseData)) && GetTemplateUseFlag(kBaseData)) {
        TESFullName::CopyComponent(static_cast<TESFullName*>(pactor));
        shortName = pactor->shortName;
        SetFlags(actorFlags ^ ((pactor->actorFlags ^ actorFlags) & 0x90284a));
        BGSNativeTerminalForm::CopyComponent(static_cast<BGSNativeTerminalForm*>(pactor));
    }

    if ((pactor = getactortocopy.TESNPC_lambda_7de9b697_operator_call(kTraits)) && GetTemplateUseFlag(kTraits)) {
        deathItem = pactor->deathItem;
        SetVoiceType(pactor->voiceType);
        SetFlagBit(1, (pactor->actorFlags >> 0) & 1, true);
        SetFlagBit(0x80000, (pactor->actorFlags >> 19) & 1, true);

        TESRace* oldRace = race;
        race = pactor->race;
        if (oldRace != race && oldRace && oldRace->attackData.attackDataMap == attackDataMap) {
            SetAttackDataMap(race->attackData.attackDataMap);
        }
        UpdateAttachPointsFromRace(oldRace);

        heightMin = pactor->heightMin;
        heightMax = pactor->heightMax;
        weight = pactor->weight;
        CopyTemplateSkin(GetActorBaseData(), skin, farSkin, npcValue, *pactor);
        BGSDestructibleObjectForm::CopyComponent(static_cast<BGSDestructibleObjectForm*>(pactor));

        if (pactor->HasCreatureSounds() && pactor->creatureSounds) {
            CreatureSounds* sounds = GetOrCreateCreatureSounds();
            sounds->Copy(pactor->HasCreatureSounds() ? pactor->creatureSounds : nullptr);
        } else {
            SetSoundCreature(pactor->HasCreatureSounds() ? 0 : pactor->soundCreature);
        }

        traitFlags = pactor->traitFlags;
        soundTag.CopyComponent(pactor->Virtuals()->GetSoundTag(pactor), this);
        CopyBoundData(pactor);
        CopyHeadData(pactor, true);
        attachParents.CopyComponent(&pactor->attachParents, this);
        objectTemplate.CopyComponent(pactor->Virtuals()->GetObjectTemplateItems(pactor), this);
    }

    if (!creatureSounds) {
        if (pactor->HasCreatureSounds() && pactor->creatureSounds) {
            CreatureSounds* sounds = GetOrCreateCreatureSounds();
            sounds->Copy(pactor->HasCreatureSounds() ? pactor->creatureSounds : nullptr);
        } else {
            SetSoundCreature(pactor->HasCreatureSounds() ? 0 : pactor->soundCreature);
        }
    }

    if ((pactor = getactortocopy.TESNPC_lambda_7de9b697_operator_call(kKeywords)) && GetTemplateUseFlag(kKeywords)) {
        BGSKeywordForm::CopyComponent(static_cast<BGSKeywordForm*>(pactor));
    }

    if ((pactor = getactortocopy.TESNPC_lambda_7de9b697_operator_call(kStats)) && GetTemplateUseFlag(kStats)) {
        SetClass(pactor->GetClass());
        SetLevel(pactor->level);
        SetFlagBit(0x80, (pactor->actorFlags >> 7) & 1, true);
        SetCalcLevelMin(pactor->calcLevelMin);
        SetCalcLevelMax(pactor->calcLevelMax);
        SetXPValueOffset(pactor->xpValueOffset);
        BGSPropertySheet::CopyComponent(static_cast<BGSPropertySheet*>(pactor), this);
        if (UsesPlayerLevel()) {
            Virtuals()->SetAutoCalc(this, true);
        } else {
            Virtuals()->SetAutoCalc(this, pactor->Virtuals()->GetAutoCalc(pactor));
        }
        SetFlagBit(0x40000, (pactor->actorFlags >> 18) & 1, true);
        bleedoutOverride = pactor->bleedoutOverride;
    }

    if ((pactor = getactortocopy.TESNPC_lambda_7de9b697_operator_call(kFactions)) && GetTemplateUseFlag(kFactions)) {
        CopyFactions(*pactor);
        crimeFaction = pactor->crimeFaction;
    }

    if ((pactor = getactortocopy.TESNPC_lambda_7de9b697_operator_call(kSpellList)) && GetTemplateUseFlag(kSpellList)) {
        TESSpellList::CopyComponent(static_cast<TESSpellList*>(pactor));
        BGSPerkRankArray::CopyComponent(static_cast<BGSPerkRankArray*>(pactor));
    }

    if ((pactor = getactortocopy.TESNPC_lambda_7de9b697_operator_call(kAIData)) && GetTemplateUseFlag(kAIData)) {
        CopyAIData(pactor);
        Virtuals()->SetCombatStyle(this, pactor->Virtuals()->GetCombatStyle(pactor));
        aiPackageList = pactor->aiPackageList;
    }

    if ((pactor = getactortocopy.TESNPC_lambda_7de9b697_operator_call(kAIPackages)) && GetTemplateUseFlag(kAIPackages)) {
        CopyAIPackageList(pactor);
    }

    if ((pactor = getactortocopy.TESNPC_lambda_7de9b697_operator_call(kDefaultPackageList)) && GetTemplateUseFlag(kDefaultPackageList)) {
        defaultPackList = pactor->defaultPackList;
        BGSOverridePackCollection::CopyComponent(&static_cast<BGSOverridePackCollection&>(*pactor));
    }

    if ((pactor = getactortocopy.TESNPC_lambda_7de9b697_operator_call(kAttackData)) && GetTemplateUseFlag(kAttackData)) {
        if (pactor->attackDataMap != pactor->race->attackData.attackDataMap) {
            BGSAttackDataForm::CopyComponent(&static_cast<BGSAttackDataForm&>(*pactor));
        } else {
            SetAttackDataMap(pactor->attackDataMap);
        }
    }
    if (!attackDataMap) {
        SetAttackDataMap(race->attackData.attackDataMap);
    }

    RecalculateSkillsIfReady();

    for (unsigned flagIndex = 0; flagIndex < kTemplateUseFlagCount; ++flagIndex) {
        const TEMPLATE_USE_FLAG flag = static_cast<TEMPLATE_USE_FLAG>(flagIndex);
        if (GetTemplateUseFlag(flag)) {
            if (TESForm* form = GetLeveledTemplateForFlagInHierarchy(this, flag)) {
                SetTemplateForm(form, flag);
            }
        }
    }

    if (!Virtuals()->GetCombatStyle(this)) {
        Virtuals()->SetCombatStyle(this, static_cast<TESCombatStyle*>(GetInitializedRegistryObject25()));
    }
    SetCopiedTemplate(true);
}
}   // namespace ns_TESNPC_CopyFromTemplateForms

// @f4 0x1405b91a0  shared/tesforms/character/TESNPC.cpp:3405
namespace ns_TESNPC_InitWornObject {
extern const unsigned BGSEquipIndex_DEFAULT;
class BGSEquipIndex {
public:
  unsigned index;
  BGSEquipIndex() : index(BGSEquipIndex_DEFAULT) {}
  BGSEquipIndex(unsigned value) : index(value) {}
};
struct EquipSlotData {
  BGSEquipSlot *slot;
  void *slotData;
};
struct EquipSlots : BSTArrayHeapAllocator, BSTArrayBase {};
class TESForm;
class TBO_InstanceData;
extern BGSEquipSlot *BGSEquipType_GetEquipSlotForForm(TESForm *, const TBO_InstanceData *);
class TESRace {
public:
  char raceData[0x5d8];
  EquipSlots EquipSlotArray;
  BGSEquipIndex GetEquipIndexForForm(TESForm *object,
                                     const TBO_InstanceData *data) const {
    return GetEquipIndex(BGSEquipType_GetEquipSlotForForm(object, data));
  }
  BGSEquipIndex GetEquipIndex(BGSEquipSlot *slot) const {
    unsigned found = ~0u;
    for (unsigned i = 0; i < EquipSlotArray.size && found == ~0u; ++i) {
      if (static_cast<const EquipSlotData *>(EquipSlotArray.data)[i].slot ==
          slot)
        found = i;
    }
    return BGSEquipIndex(found);
  }
};
class TESForm {
public:
  enum { Armor = 29, Light = 34, Weapon = 43, Ammo = 44 };
  char header[0x1a];
  unsigned char cFormType;
};

class TESObjectLIGH : public TESForm {};
class TESAmmo : public TESForm {};
class BSIntrusiveRefCounted {
public:
  long refCount;
  long DecRef() {
    long remaining = _InterlockedExchangeAdd(&refCount, -1) - 1;
    return remaining;
  }
};
class TBO_InstanceData : public BSIntrusiveRefCounted {
public:
  virtual ~TBO_InstanceData();
};
class TESObjectARMO : public TESForm {
public:
  class InstanceData : public TBO_InstanceData {
  public:
    char properties[0x46];
    unsigned short usIndex;
  };
  char armorComponents[0x250 - sizeof(TESForm)];
  InstanceData data;
};
struct BSTSmartPointerIntrusiveRefCount {
  template <class T> static void Release(T *ptr) {
    if (!ptr->DecRef())
      delete ptr;
  }
};
template <class T, class Policy> class BSTSmartPointer {
public:
  T *pointer;
  ~BSTSmartPointer() {
    T *old = pointer;
    if (old)
      Policy::Release(old);
  }
  operator T *() const { return pointer; }
};
class BGSObjectInstance {
public:
  TESForm *pObject;
  BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount>
      spInstanceData;
  BGSObjectInstance(TESForm *, TBO_InstanceData *);
};
template <class T> class BGSObjectInstanceT : public BGSObjectInstance {
public:
  BGSObjectInstanceT(const BGSObjectInstance &source)
      : BGSObjectInstance(source.pObject, source.spInstanceData) {}
};
extern void BipedAnim_SetBipedAmmo(BipedAnim *, TESAmmo *);

extern void BipedAnim_SetBipedWeapon(BipedAnim *,
                          const BGSObjectInstanceT<TESObjectWEAP> &,
                          BGSEquipIndex);
extern void BipedAnim_SetBipedTorch(BipedAnim *, TESObjectLIGH *, BGSEquipIndex);
typedef BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> BipedPtr;
extern void TESObjectARMO_AddToBiped(const BGSObjectInstanceT<TESObjectARMO> &, TESRace *,
                          const BipedPtr &, int, unsigned short);

class TESNPC {
public:
  char actorBaseState[0x70];
  unsigned actorFlags;
  char npcState[0x144];
  TESRace *race;
  bool InitWornObject(const BipedPtr &aspBipedAnim,
                      const BGSObjectInstance &arObject);
};

// src: PC_PDB_2019 0x1405b91a0
bool TESNPC::InitWornObject(const BipedPtr &aspBipedAnim,
                            const BGSObjectInstance &arObject) {
  bool initialized = false;
  if (arObject.pObject) {
    switch (arObject.pObject->cFormType) {
    case TESForm::Armor: {
      BGSObjectInstanceT<TESObjectARMO> armor(arObject);
      unsigned short index =
          armor.spInstanceData
              ? static_cast<TESObjectARMO::InstanceData *>(
                    armor.spInstanceData.pointer)
                    ->usIndex
              : static_cast<TESObjectARMO *>(armor.pObject)->data.usIndex;
      TESObjectARMO_AddToBiped(armor, race, aspBipedAnim, actorFlags & 1, index);
      initialized = true;
      break;
    }
    case TESForm::Light: {
      BGSEquipIndex index =
          race ? race->GetEquipIndexForForm(arObject.pObject,
                                            arObject.spInstanceData)
               : BGSEquipIndex();
      BipedAnim_SetBipedTorch(aspBipedAnim.pointer,
                    static_cast<TESObjectLIGH *>(arObject.pObject), index);
      initialized = true;
      break;
    }
    case TESForm::Weapon: {
      BGSEquipIndex index =
          race ? race->GetEquipIndexForForm(arObject.pObject,
                                            arObject.spInstanceData)
               : BGSEquipIndex();
      BipedAnim_SetBipedWeapon(aspBipedAnim.pointer,
                    BGSObjectInstanceT<TESObjectWEAP>(arObject), index);
      initialized = true;
      break;
    }
    case TESForm::Ammo:
      BipedAnim_SetBipedAmmo(aspBipedAnim.pointer,
                    static_cast<TESAmmo *>(arObject.pObject));
      initialized = true;
      break;
    }
  }
  return initialized;
}
}   // namespace ns_TESNPC_InitWornObject

// @f4 0x1405b9e50  shared/tesforms/character/TESNPC.cpp:6069
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_TESNPC_RemoveHeadType {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() {}
    explicit BSTArray(uint32_t auiCount)
    {
        InitialReserve(BSTArrayAllocatorFunctor<Allocator>(this), auiCount, sizeof(T));
    }

    ~BSTArray()
    {
        if (data) {
            Allocator::Deallocate();
            size = 0;
        }
    }

    uint32_t Add(const T& aItem)
    {
        uint32_t index = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), capacity, sizeof(T));
        if (index != 0xFFFFFFFF) {
            T* pSlot = static_cast<T*>(data) + index;
            if (pSlot)
                *pSlot = aItem;
        }
        return index;
    }

    int GetItemIndex(const T& aItem, uint32_t auiStart = 0) const
    {
        int index = -1;
        for (uint32_t i = auiStart; i < size && index == -1; ++i) {
            if (static_cast<const T*>(data)[i] == aItem)
                index = i;
        }
        return index;
    }
};

class BGSHeadPart {
public:
    enum HeadPartType { kMisc = 0 };

    uint8_t unk00[0x74];
    HeadPartType eType;
    BSTArray<BGSHeadPart*, BSTArrayHeapAllocator> ExtraParts;
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    BSScrapArray() {}
    explicit BSScrapArray(uint32_t auiCount) : BSTArray<T, BSScrapArrayAllocator>(auiCount) {}
};

namespace TESNPCHelper {
struct MergeHeadPartsFunctor {
    BSContainer::ForEachResult operator()(BGSHeadPart* apPart) const;
    BSScrapArray<BGSHeadPart*>* parts;
    uint32_t* count;
};
}

class TESNPC {
public:
    void RemoveHeadType(BGSHeadPart::HeadPartType aeType);
    BGSHeadPart* GetHeadPart(BGSHeadPart::HeadPartType aeType);
    void ClearHeadParts();
    void CopyHeadPartsFrom(BGSHeadPart* const* apParts, uint32_t auiCount, BGSHeadPart**& arpOut, uint32_t& arCount);
    void CopyHeadPartsFrom(const BSScrapArray<BGSHeadPart*>& arParts);

    uint8_t unk00[0x2d0];
    BGSHeadPart** pHeadPartsA;
    uint8_t unk2d8[0x10];
    uint8_t uiNumHeadParts;
};

// @f4-second-body 0x1405b5730
inline BGSHeadPart* TESNPC::GetHeadPart(BGSHeadPart::HeadPartType aeType)
{
    BGSHeadPart* pPart = 0;
    uint32_t count = uiNumHeadParts;
    for (uint32_t i = 0; !pPart && i < count; ++i) {
        BGSHeadPart* pCurrent = pHeadPartsA[i];
        if (pCurrent && aeType == pCurrent->eType)
            pPart = pCurrent;
    }
    return pPart;
}

// @f4-second-body 0x1405b97c0
inline void TESNPC::ClearHeadParts()
{
    uint32_t count = uiNumHeadParts;
    BGSHeadPart** pParts = pHeadPartsA;
    if (pParts) {
        MemoryManager::Instance().Deallocate(pParts, false);
        pHeadPartsA = 0;
        count = 0;
    }
    uiNumHeadParts = static_cast<uint8_t>(count);
}

// @f4-second-body 0x1405b9ae0
inline void TESNPC::CopyHeadPartsFrom(const BSScrapArray<BGSHeadPart*>& arParts)
{
    if (arParts.size) {
        uint32_t count = uiNumHeadParts;
        CopyHeadPartsFrom(static_cast<BGSHeadPart* const*>(arParts.data), arParts.size, pHeadPartsA, count);
        uiNumHeadParts = static_cast<uint8_t>(count);
    }
}

// src: PC_PDB_2019 0x1405b9e50
void TESNPC::RemoveHeadType(BGSHeadPart::HeadPartType aeType)
{
    BGSHeadPart* pRemovedPart = GetHeadPart(aeType);

    BSScrapArray<BGSHeadPart*> temparray(uiNumHeadParts);
    for (uint32_t i = 0; i < uiNumHeadParts; ++i) {
        if (pRemovedPart && (pRemovedPart == pHeadPartsA[i] || pRemovedPart->ExtraParts.GetItemIndex(pHeadPartsA[i]) != -1))
            continue;
        temparray.Add(pHeadPartsA[i]);
    }

    uint32_t uiusedFlags = 0;
    BSScrapArray<BGSHeadPart*> flattenedHeadPartsA;
    {
        TESNPCHelper::MergeHeadPartsFunctor doMergeHeadParts = { &flattenedHeadPartsA, &uiusedFlags };
        BGSHeadPart** pBuffer = static_cast<BGSHeadPart**>(temparray.data);
        uint32_t uiCount = temparray.size;
        BGSHeadPart** it = uiCount == 0 ? 0 : pBuffer;
        BGSHeadPart** itEnd = 0;
        if (uiCount)
            itEnd = pBuffer + uiCount;
        for (; it != itEnd; ++it) {
            if (doMergeHeadParts(*it) != BSContainer::kContinue)
                break;
        }
    }

    ClearHeadParts();
    CopyHeadPartsFrom(flattenedHeadPartsA);
}
}   // namespace ns_TESNPC_RemoveHeadType
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1405ba2e0  shared/tesforms/character/TESNPC.cpp:7165
namespace ns_TESNPC_ReplaceInvalidFacePresets {
class TESNPC;
class TESRace;
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;

class MemoryManager {
public:
    static MemoryManager& GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Instance_cbuffer;
    }

    void Deallocate(void*, bool aligned);

protected:
    static void UpdateInitState(char* storage, unsigned* initializationState);
};


template <class Key>
struct BSTScatterTableDefaultHashPolicy;



template <class Key, class Value, class Storage, class Hash, class Allocator, unsigned Alignment>
struct BSTScatterTableTraits;


typedef BSTScatterTableDefaultKVStorage FacePresetStorage;
typedef BSTScatterTableEntry<unsigned, float, FacePresetStorage> FacePresetEntry;
typedef BSTScatterTableTraits<unsigned, float, FacePresetStorage, BSTScatterTableDefaultHashPolicy<unsigned>,
                              BSTScatterTableHeapAllocator<FacePresetEntry>, 8> FacePresetTraits;



class BGSCharacterMorph {
public:
    struct Group;
};

template <class Key, class Value, class Entry, class Allocator, unsigned NodeSize, unsigned Flags>
class BSTBTreePolicy : private Allocator {
    enum { kEntriesPerNode = 6 };

public:
    BSTBTreePolicy() : entriesUsed(0), capacity(kEntriesPerNode), root(nullptr), freeNodes(nullptr) {
        Node* node = new (this->Allocate(NodeSize)) Node;
        node->size = 0;
        node->children[0] = nullptr;
        root = node;
    }
    ~BSTBTreePolicy();

private:
    struct Node {
        Entry entries[kEntriesPerNode];
        Node* children[kEntriesPerNode + 1];
        unsigned size;
    };

    unsigned entriesUsed;
    unsigned capacity;
    Node* root;
    Node* freeNodes;
};

template <class T>
class BSTScrapSet {
public:
    struct Entry {
        T value;
    };

private:
    BSTBTreePolicy<T, T, Entry, BSTObjectArenaScrapAlloc, 128, 0> tree;
};

typedef BSTScrapSet<const BGSCharacterMorph::Group*> UsedMorphGroups;


class BitFlags32 {
public:
    bool Test(unsigned bit) const { return (static_cast<unsigned char>(bits >> bit) & 1u) != 0; }

private:
    unsigned bits;
};

class TESRace {
public:
    unsigned char unmodeledRaceData[0x1a0];
    enum { kFaceGenHeadBit = 1 };
    BitFlags32 raceFlags;
};

struct ReplaceFacePresetsVisitor {
    TESRace** race;
    SEX* sex;
    bool* useDefaultPresets;
    UsedMorphGroups* usedGroups;
    TESNPC* actor;
};

struct Table : BSTScatterTableBase<FacePresetTraits> {
    // The table traversal takes the visitor state as an opaque pointer.
    void ForEachRemovable(void* visitor);
    void ForEachRemovable(TESNPC* actor, TESRace*& race, SEX& sex, bool& useDefaultPresets,
                         UsedMorphGroups& usedGroups);
};

struct FacePresetData {
    unsigned char unmodeledMorphData[8];
    Table presets;

    static void operator delete(void* data) { MemoryManager::GetSingleton().Deallocate(data, false); }
};

inline void Table::ForEachRemovable(TESNPC* actor, TESRace*& race, SEX& sex, bool& useDefaultPresets,
                                           UsedMorphGroups& usedGroups) {
    ReplaceFacePresetsVisitor visitor = {&race, &sex, &useDefaultPresets, &usedGroups, actor};
    ForEachRemovable(&visitor);
}

class TESNPC {
public:
    SEX GetSex();
    void ReplaceInvalidFacePresets(bool useDefaultPresets);

private:
    unsigned char unmodeledActorData[0x1b8];
    TESRace* race;
    unsigned char unmodeledCustomizationData[0x138];
    FacePresetData* facePresetData;
};

// src: PC_PDB_2019 0x1405ba2e0
void TESNPC::ReplaceInvalidFacePresets(bool abWarn) {
    if (!facePresetData) {
        return;
    }

    TESRace* prace = race;
    if (!prace) {
        return;
    }

    if (prace->raceFlags.Test(TESRace::kFaceGenHeadBit)) {
        SEX esex = GetSex();
        UsedMorphGroups usedGroups;
        facePresetData->presets.ForEachRemovable(this, prace, esex, abWarn, usedGroups);
        return;
    }

    delete facePresetData;
    facePresetData = nullptr;
}
}   // namespace ns_TESNPC_ReplaceInvalidFacePresets

// @f4 0x1405ba4f0  shared/tesforms/character/TESNPC.cpp:1629
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_TESNPC_FillCharGenPresetList {
#define BSTARRAY_SPECIAL_MEMBERS

// src: modding community (BSTArray<T, Allocator>: the allocator, then the element count)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct iterator
    {
        iterator(T* apEntry) : pEntry(apEntry) {}
        bool operator!=(const iterator& arRhs) const { return pEntry != arRhs.pEntry; }
        iterator& operator++()
        {
            ++pEntry;
            return *this;
        }
        T& operator*() const { return *pEntry; }

        T* pEntry;
    };

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size); }
    uint32_t QSize() const { return size; }

    template <class U>
    uint32_t push_back(const U& arItem)
    {
        const uint32_t uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->QAllocSize(), sizeof(T));
        if (uiIndex != (uint32_t)-1)
            new (static_cast<T*>(this->QBuffer()) + uiIndex) T(arItem);
        return uiIndex;
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

// src: PC_PDB_2019 (the engine's array quicksort; out-of-line instances bound in the shared symbol map)
template <class T, class F, class A>
unsigned int ArrayPartitionRecursive(BSTArray<T, A>& arArray, F& aFunc, unsigned int auiLow, unsigned int auiHigh);

template <class T, class F, class A>
void ArrayQuickSortRecursive(BSTArray<T, A>& arArray, F& aFunc, unsigned int auiLow, unsigned int auiHigh)
{
    if (auiLow < auiHigh)
    {
        const unsigned int uiPivot = ArrayPartitionRecursive(arArray, aFunc, auiLow, auiHigh);
        if (uiPivot > auiLow)
            ArrayQuickSortRecursive(arArray, aFunc, auiLow, uiPivot - 1);
        if (uiPivot < arArray.QSize() - 1)
            ArrayQuickSortRecursive(arArray, aFunc, uiPivot + 1, auiHigh);
    }
}

// src: reasoned name (the sort entry point: the whole array when it has two or more elements)
template <class T, class F, class A>
void ArrayQuickSort(BSTArray<T, A>& arArray, F& aFunc)
{
    if (arArray.QSize() > 1)
        ArrayQuickSortRecursive(arArray, aFunc, 0, arArray.QSize() - 1);
}

class TESRace;


// src: PC_PDB_2019 (class TESNPC; only the members used here)
class TESNPC
{
public:
    SEX GetSex();
    // src: reasoned names (TESRaceForm's race at +0x1b8; actor base flag bit 2 marks a character-creation preset)
    TESRace* GetRace() const { return pFormRace; }
    bool IsCharGenFacePreset() const { return static_cast<bool>((uiActorBaseFlags >> 2) & 1); }

    static void FillCharGenPresetList(TESRace* apRace, SEX aeSex, BSScrapArray<TESNPC*>& arOutList);

    char pad00[0x70];
    uint32_t uiActorBaseFlags;   // 0x70
    char pad74[0x1b8 - 0x74];
    TESRace* pFormRace;          // 0x1b8
};

// src: PC_PDB_2019 (TESDataHandler; the NPC form array)
class TESDataHandler
{
public:
    // src: reasoned name (the form array of type NPC_)
    BSTArray<TESNPC*>& GetNPCArray() { return NPCArray; }

    char pad000[0x4a0];
    BSTArray<TESNPC*> NPCArray;   // 0x4a0
};

// src: PC_PDB_2019 (PlayerCharacter; its base object, TESObjectREFR::data.pObjectReference)
class PlayerCharacter
{
public:
    // src: reasoned name
    TESNPC* GetBaseObject() const { return pObjectReference; }

    char pad000[0xe0];
    TESNPC* pObjectReference;   // 0xe0
};

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;    // TESDataHandler singleton
extern PlayerCharacter* pPlayer_2;   // the player

int PresetIndexSortFunction(TESNPC* const& arA, TESNPC* const& arB);

// src: PC_PDB_2019 0x1405ba4f0
void TESNPC::FillCharGenPresetList(TESRace* apRace, SEX aeSex, BSScrapArray<TESNPC*>& arOutList)
{
    bool bRequirePreset = true;
    for (;;)
    {
        BSTArray<TESNPC*>& npcs = BSTSingletonSDMBase_pinstanceS_TESDataHandler->GetNPCArray();
        for (BSTArray<TESNPC*>::iterator it = npcs.begin(), itEnd = npcs.end(); it != itEnd; ++it)
        {
            TESNPC* pNPC = *it;
            if (pNPC && pNPC->GetRace() == apRace && pNPC->GetSex() == aeSex && (!bRequirePreset || pNPC->IsCharGenFacePreset()) &&
                pNPC != pPlayer_2->GetBaseObject())
                arOutList.push_back(pNPC);
        }
        if (arOutList.QSize() != 0 || !bRequirePreset)
            break;
        bRequirePreset = false;
    }

    ArrayQuickSort(arOutList, PresetIndexSortFunction);
}
}   // namespace ns_TESNPC_FillCharGenPresetList
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1405c20b0  shared/tesforms/character/TESNPC.cpp:5057
namespace ns_TESNPC_lambda_33965105_operator_call {

struct Entry
{
    void* vtable;
    BSFixedString name;     // 0x08
    char pad10[0x0c];
    uint32_t type;          // 0x1c
};

extern void* BSTSingletonSDMBase_pinstanceS_BSFaceGenManager;

Entry* TESRace_GetMorphPreset(void* source);
float TESNPC_GetMorphSliderValue(void* table, uint32_t type);
const char* TESNPC_GetMorphNameForSlider(void* table, uint32_t id, float value);
int BSFixedString_QLength(const BSFixedString* name);
void BSFaceGenManager_ApplyCharGenMorphToHeadPart(void* manager, void* a, void* b, const BSFixedString* name, float value);

struct Functor
{
    void** source;
    void* table;
    void** first;
    void** second;

    int TESNPC_lambda_33965105_operator_call(uint32_t id, float value);
};

int Functor::TESNPC_lambda_33965105_operator_call(uint32_t auiID, float afValue)
{
    Entry* entry = TESRace_GetMorphPreset(*source);
    if (entry) {
        float v = TESNPC_GetMorphSliderValue(table, entry->type);
        BSFaceGenManager_ApplyCharGenMorphToHeadPart(BSTSingletonSDMBase_pinstanceS_BSFaceGenManager, *first, *second, &entry->name, v);
    } else {
        BSFixedString cmorphName(TESNPC_GetMorphNameForSlider(table, auiID, afValue));
        if (BSFixedString_QLength(&cmorphName))
            BSFaceGenManager_ApplyCharGenMorphToHeadPart(BSTSingletonSDMBase_pinstanceS_BSFaceGenManager, *first, *second, &cmorphName, afValue < 0.0f ? -afValue : afValue);
    }
    return BSContainer::Continue;
}
}   // namespace ns_TESNPC_lambda_33965105_operator_call

// @f4 0x1405c63a0  shared/misc/BipedAnim.h:189
namespace ns_BipedAnim_ForEachBipedObject_lambda_b806f3b0 {
// addr: 0x1405c63a0
// src: public PC_PDB_2019 0x1405c63a0

class LocalNiAVObject
{
public:
    virtual ~LocalNiAVObject();
    virtual void DeleteThis();

    void IncRefCount()
    {
        _InterlockedIncrement(&m_uiRefCount);
    }

    void DecRefCount()
    {
        uint32_t uiNewCount = _InterlockedDecrement(&m_uiRefCount);
        if (uiNewCount == 0)
        {
            DeleteThis();
        }
    }

    bool IsCulledFlagSet() const
    {
        return (uiFlags >> 6) & 1;
    }

    volatile long m_uiRefCount; // +0x08
    uint32_t m_uiPad0C;         // +0x0c
    uint32_t uiFlags;           // +0x10
};


struct BIPOBJECT
{
    char m_pad00[0x18];
    LocalNiAVObject* pPart;        // +0x18
    char m_pad20[0x10];
    LocalNiAVObject* pPartClone;   // +0x30
    char m_pad38[0x20];
};

// BSTObjectArena<NiAVObject*, BSTObjectArenaScrapAlloc, 6>::Reserve
void* BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_6_Reserve(void* apArena);

struct CollectBipedObjectsFunctor
{
    LocalNiAVObject** ppTarget;    // +0x00
    LocalNiAVObject** ppOutMatch;  // +0x08
    void* pArena;                       // +0x10

    void operator()(const BIPOBJECT& arObject) const
    {
        if (!arObject.pPart)
        {
            return;
        }
        LocalNiAVObject* pTarget = *ppTarget;
        if (pTarget && arObject.pPart == pTarget)
        {
            if (*ppOutMatch == 0)
            {
                *ppOutMatch = arObject.pPartClone;
            }
            return;
        }
        if (arObject.pPart->IsCulledFlagSet())
        {
            return;
        }
        NiPointer<LocalNiAVObject> spClone(arObject.pPartClone);
        void* pSlot = BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_6_Reserve(pArena);
        if (pSlot)
        {
            *static_cast<LocalNiAVObject**>(pSlot) = spClone;
        }
    }
};

class BipedAnim
{
public:
    char m_pad00[0x10];
    BIPOBJECT object[44];     // +0x10

    void BipedAnim_ForEachBipedObject_lambda_b806f3b0(const CollectBipedObjectsFunctor& arVisitor) const;
};

void BipedAnim::BipedAnim_ForEachBipedObject_lambda_b806f3b0(const CollectBipedObjectsFunctor& visitor) const
{
    for (size_t i = 0; i < 44; ++i)
    {
        visitor(object[i]);
    }
}
}   // namespace ns_BipedAnim_ForEachBipedObject_lambda_b806f3b0

// @f4 0x1405c6650  gamebryo/corelibs/nimain/NiNode.inl:64
namespace ns_NiNode_ForEachChild_lambda_eff6b177 {
class NiRTTI;
class NiNode;
class BSTriShape;
struct BSTDefaultScatterTable;

namespace BSSkin
{
class Instance;
}

template <class K, class V, class Table>
class BSTHashMap;

namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}


// src: PC_PDB_2019 (NiObject: GetRTTI, the IsNode pair, then the type queries; IsTriShape at slot 10 is a reasoned name)
class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual void unresolved_vfunc_5();
    virtual void unresolved_vfunc_6();
    virtual void unresolved_vfunc_7();
    virtual void unresolved_vfunc_8();
    virtual void unresolved_vfunc_9();
    virtual BSTriShape* IsTriShape();   // slot 10 (+0x50)
};

class NiObjectNET : public NiObject
{
public:
    NiExtraData* GetExtraData(const BSFixedString& akKey) const;
};

class NiAVObject : public NiObjectNET
{
};

// src: PC_PDB_2019 (NiTObjectArray<NiPointer<NiAVObject> > at NiNode +0x120)
template <class T>
class NiTObjectArray
{
public:
    virtual ~NiTObjectArray();

    unsigned short GetSize() const { return m_usSize; }
    const T& GetAt(unsigned int auiIndex) const { return m_pBase[auiIndex]; }

    T* m_pBase;                   // 0x08
    unsigned short m_usMaxSize;   // 0x10
    unsigned short m_usSize;      // 0x12
    unsigned short m_usESize;     // 0x14
    unsigned short m_usGrowBy;    // 0x16
};

class BSGeometry : public NiAVObject
{
public:
    char cPad010[0x130];
    NiPointer<BSSkin::Instance> spSkinInstance;   // 0x140
};

class BSTriShape : public BSGeometry
{
public:
    unsigned short GetNumVertices() const { return usNumVertices; }

    char cPad148[0x1c];
    unsigned short usNumVertices;   // 0x164
};

class BSFaceGenBaseMorphExtraData
{
public:
    void ResetAllBaseVertices(BSTriShape* apGeometry);
};

class TESNPC
{
public:
    static void ScaleSkinBones(BSSkin::Instance* apSkinInstance, const BSTHashMap<BSFixedString, NiPoint3, BSTDefaultScatterTable>* apBoneScaleMap,
                               const BSTHashMap<BSFixedString, NiPoint3, BSTDefaultScatterTable>* apBoneScaleMapPrev, const NiPoint3* apScale);
};

namespace BSGraphics
{
namespace Utility
{
unsigned char* GetCustomizationRemapExtraData(BSTriShape* apGeometry);
bool ApplyExtraDataRemapBones(BSTriShape* apGeometry, bool& abScaleBones);
bool CreateCustomizationRemapData(BSTriShape* apSource, BSTriShape* apSkinned, unsigned char* apRemapData);
void BakeSkinningToSkinnedGeometry(BSTriShape* apSource, BSTriShape* apSkinned, unsigned char* apRemapData);
}
}

extern const BSFixedString BSFaceGenBaseMorphExtraData_sTag;   // the base-morph extra data's name (no map name)

// The closure of the inner lambda (captures the shape and the skinned geometry by reference).
struct lambda_3566300ad7e65a34460ec788c255b07d
{
    lambda_3566300ad7e65a34460ec788c255b07d(BSTriShape*& arpShape, BSTriShape*& arpSkinnedGeometry)
        : rpShape(arpShape), rpSkinnedGeometry(arpSkinnedGeometry)
    {
    }

    BSTriShape*& rpShape;
    BSTriShape*& rpSkinnedGeometry;
};

struct lambda_eff6b177c3625158bbdc37e2ee7911d3;

class NiNode : public NiAVObject
{
public:
    // Calls the functor on every child until it says stop.
    template <class F>
    BSContainer::ForEachResult ForEachChild(const F& aFunctor) const;

    BSContainer::ForEachResult ForEachChild(const lambda_3566300ad7e65a34460ec788c255b07d& aFunctor) const;   // NiNode::ForEachChild<lambda_3566...>

    char cPad010[0x110];
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;   // 0x120
};

// The closure of the TESNPC.cpp lambda this visit runs (captures the root node, an unused value and the bone scale map by reference).
struct lambda_eff6b177c3625158bbdc37e2ee7911d3
{
    BSContainer::ForEachResult operator()(NiAVObject* apChild) const
    {
        BSTriShape* pShape = apChild->IsTriShape();
        if (pShape && pShape->spSkinInstance)
        {
            BSTriShape* pSkinnedGeometry = 0;
            // Q14: the root is read into a local here; calling through rpRoot directly loads it after the closure stores.
            NiNode* pRoot = rpRoot;
            pRoot->ForEachChild(lambda_3566300ad7e65a34460ec788c255b07d(pShape, pSkinnedGeometry));
            if (pSkinnedGeometry)
            {
                unsigned char* pRemapData = BSGraphics::Utility::GetCustomizationRemapExtraData(pSkinnedGeometry);
                if (pRemapData)
                {
                    bool bScaleBones = false;
                    if (BSGraphics::Utility::ApplyExtraDataRemapBones(pSkinnedGeometry, bScaleBones))
                    {
                        if (bScaleBones)
                            TESNPC::ScaleSkinBones(pSkinnedGeometry->spSkinInstance, rpBoneScaleMap, 0, 0);
                        BSGraphics::Utility::BakeSkinningToSkinnedGeometry(pShape, pSkinnedGeometry, pRemapData);
                    }
                }
                else
                {
                    MemoryManager::AutoScrapBuffer kBuffer(pShape->GetNumVertices() * 12u, 8);
                    unsigned char* pData = static_cast<unsigned char*>(kBuffer.pPtr);
                    if (BSGraphics::Utility::CreateCustomizationRemapData(pShape, pSkinnedGeometry, pData))
                        BSGraphics::Utility::BakeSkinningToSkinnedGeometry(pShape, pSkinnedGeometry, pData);
                }
            }
            if (pShape)
            {
                BSFaceGenBaseMorphExtraData* pMorphData = reinterpret_cast<BSFaceGenBaseMorphExtraData*>(pShape->GetExtraData(BSFaceGenBaseMorphExtraData_sTag));
                if (pMorphData)
                    pMorphData->ResetAllBaseVertices(pShape);
            }
        }
        return BSContainer::kContinue;
    }

    NiNode*& rpRoot;
    void*& rpCapture08;   // captured by the closure but not read in this body (type unknown)
    const BSTHashMap<BSFixedString, NiPoint3, BSTDefaultScatterTable>*& rpBoneScaleMap;
};

template <class F>
BSContainer::ForEachResult NiNode::ForEachChild(const F& aFunctor) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    unsigned int i = 0;
    while (eResult == BSContainer::kContinue && i < m_kChildren.GetSize())
    {
        NiAVObject* pChild = m_kChildren.GetAt(i);
        if (pChild)
            eResult = aFunctor(pChild);
        ++i;
    }
    return eResult;
}

// src: PC_PDB_2019 0x1405c6650
template BSContainer::ForEachResult NiNode::ForEachChild<lambda_eff6b177c3625158bbdc37e2ee7911d3>(
    const lambda_eff6b177c3625158bbdc37e2ee7911d3& aFunctor) const;
}   // namespace ns_NiNode_ForEachChild_lambda_eff6b177

// @f4 0x1405c7a40  shared/extradata/BGSObjectInstanceExtra.h:200
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BGSObjectInstanceExtra_ForEachObjectModPropertyModAndRank_lambda_01f69bba {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class TESBoundObject;
class TESNPC {
public:
  class InstanceData;
};
struct BlockHeader {
  unsigned length : 24, id : 8;
};
template <unsigned N, class Alloc> class BSTDataBuffer {
public:
  char *pBuffer;
  unsigned uiSize;
  template <class T> unsigned Elements(unsigned id, const T *&values) const {
    const BlockHeader *headers =
        pBuffer ? reinterpret_cast<const BlockHeader *>(pBuffer + uiSize) : 0;
    if (headers) {
      unsigned offset = 0;
      for (unsigned i = 0; i < N; ++i, ++headers) {
        if (headers->id == id) {
          values = reinterpret_cast<const T *>(pBuffer + offset);
          return headers->length / sizeof(T);
        }
        if (headers->id == 255)
          break;
        offset += headers->length;
      }
    }
    values = 0;
    return 0;
  }
};

namespace BGSMod {
namespace Property {
struct Mod {
  uint64_t Data;
  unsigned uiTarget : 11, eOp : 2, eType : 3;
  short sStep;
};
} // namespace Property
class Container : public BSTDataBuffer<2, BSDataBufferHeapAllocator> {
public:
  template <class F> __forceinline int VisitProperties(const F &fn) const {
    const Property::Mod *props;
    unsigned count = Elements(1, props);
    int result = 1;
    for (unsigned i = 0; result == 1 && i < count; ++i)
      result = fn(props[i]);
    return result;
  }
};
namespace Template {
class Item {
public:
  char fullName[16];
  Container properties;
};
} // namespace Template
namespace Attachment {
class Mod : public TESForm {
public:
  bool HasFormFlag(unsigned bit) const { return (iFormFlags >> bit) & 1; }
  char descriptiveComponents[0x88 - 0x20];
  Container properties;
  char attachmentKeywords[0xc2 - 0x98];
  unsigned char cTargetFormType, cMaxRank, cLvlsPerTierScaledOffset;
  char cPriority;
};
} // namespace Attachment
} // namespace BGSMod

struct ObjectIndexData {
  unsigned objectID;
  unsigned char index, rank, disabled;
};
class PriorityArray : public BSTArray<char, BSScrapArrayAllocator> {
public:
  PriorityArray() {
    InitialReserve(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), 32,
                   1);
  }
  void Add(char value) {
    unsigned i = AddUninitialized(
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), capacity, 1);
    new (static_cast<char *>(data) + i) char(value);
  }
  ~PriorityArray() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
};
struct TESNPCModPriorityCollector {
  PriorityArray &priorities;
};
struct PriorityVisit {
  bool &skipFlagged;
  TESNPCModPriorityCollector &collector;
};
extern BGSMod::Attachment::Mod *BGSObjectInstanceExtra_GetModFromID(unsigned);
class BGSObjectInstanceExtra : public BSExtraData {
public:
  const BSTDataBuffer<1, BSDataBufferHeapAllocator> *pValues;
  unsigned short usItemIndex;
  const BGSMod::Template::Item *GetItem(const TESBoundObject &) const;
  template <class F> __forceinline void VisitModIndices(const F &fn) const {
    if (pValues) {
      const ObjectIndexData *mods;
      unsigned count = pValues->Elements(0, mods);
      for (unsigned i = 0; i < count; ++i) {
        BGSMod::Attachment::Mod *mod = BGSObjectInstanceExtra_GetModFromID(mods[i].objectID);
        if (mod && !fn(*mod, mods[i]))
          break;
      }
    }
  }
  template <class F> __forceinline void VisitMods(const F &fn) const {
    VisitModIndices(
        [&fn](BGSMod::Attachment::Mod &mod,
              const ObjectIndexData &entry) -> int { return fn(mod, entry); });
  }
  template <class F>
  __forceinline void VisitActiveMods(const F &fn, bool skipFlagged) const {
    VisitMods([&skipFlagged, &fn](BGSMod::Attachment::Mod &mod,
                                  const ObjectIndexData &entry) -> int {
      if (!entry.disabled && !(skipFlagged && mod.HasFormFlag(7)))
        return fn(mod, entry.rank);
      return 1;
    });
  }
  template <class Functor>
  void ForEachObjectModPropertyModAndRank(const Functor &arFunctor,
                                          const TESBoundObject *apObject,
                                          bool abInOpOrder) const;
};
extern void BGSObjectInstanceExtra_ForEachModIndexData_lambda_b05b8bcf(const BGSObjectInstanceExtra *,
                          PriorityVisit *const &);
extern BGSMod::Template::Item *BGSMod_Template_Item_GetParentItem(const BGSMod::Template::Item *);
struct NPCPropertyHandler {
  void (*apply)(TESNPC::InstanceData &, const BGSMod::Property::Mod &,
                const TESBoundObject *, unsigned char);
  char metadata[40];
};
extern NPCPropertyHandler BGSMod_Property_Bridge_TESNPC_InstanceData_PropertyA[];
struct ApplyNPCProperty {
  TESNPC::InstanceData *const &data;
  const TESBoundObject *const &object;
};
template <class Functor> struct PropertyVisitor {
  unsigned &filter;
  bool &foundAdd, &foundMul;
  const Functor &functor;
  const BGSMod::Attachment::Mod *&currentMod;
  unsigned char &currentRank;
  int operator()(const BGSMod::Property::Mod &prop) const {
    if (filter != 3) {
      if (prop.eOp == 1)
        foundAdd = true;
      else if (prop.eOp == 2)
        foundMul = true;
      if (filter != 3 && prop.eOp != filter)
        return 1;
    }
    unsigned char rank = currentRank;
    if (currentMod && currentMod->cTargetFormType &&
        currentMod->cTargetFormType != 45)
      return 1;
    unsigned target = prop.uiTarget;
    if (target < 6) {
      const NPCPropertyHandler &handler = BGSMod_Property_Bridge_TESNPC_InstanceData_PropertyA[target];
      if (handler.apply)
        handler.apply(*functor.data, prop, functor.object, rank);
    }
    return 1;
  }
};
extern int BGSMod_Container_ForEachPropertyMod_lambda_fee5c5e4(const BGSMod::Container *,
                         const PropertyVisitor<ApplyNPCProperty> &);
// The callable holds references to the instance-data and bound-object pointers.
// src: PC_PDB_2019 0x1405c7a40
template <>
void BGSObjectInstanceExtra::ForEachObjectModPropertyModAndRank<
    ApplyNPCProperty>(const ApplyNPCProperty &arFunctor,
                      const TESBoundObject *apObject, bool abInOpOrder) const {
  if (!pValues && usItemIndex == 0xffff)
    return;
  const BGSMod::Attachment::Mod *pcurrentmod = 0;
  unsigned char ccurrentrank = 1;
  bool bfoundadd = false, bfoundmul = false;
  unsigned efilter = abInOpOrder ? 0 : 3;
  PropertyVisitor<ApplyNPCProperty> propvisitor = {
      efilter, bfoundadd, bfoundmul, arFunctor, pcurrentmod, ccurrentrank};
  PriorityArray priorityA;
  priorityA.Add(0);
  if (abInOpOrder) {
    bool skipFlagged = true;
    TESNPCModPriorityCollector collector = {priorityA};
    PriorityVisit visit = {skipFlagged, collector};
    PriorityVisit *visitor = &visit;
    BGSObjectInstanceExtra_ForEachModIndexData_lambda_b05b8bcf(this, visitor);
  }
  for (unsigned i = 0; i < priorityA.size;) {
    char cpri = static_cast<const char *>(priorityA.data)[i++];
    efilter = abInOpOrder ? 0 : 3;
    for (unsigned pass = 0; pass < 3;) {
      if (apObject && !cpri) {
        for (const BGSMod::Template::Item *item = GetItem(*apObject); item;
             item = BGSMod_Template_Item_GetParentItem(item)) {
          item->properties.VisitProperties(propvisitor);
        }
      }
      VisitActiveMods(
          [&](BGSMod::Attachment::Mod &attachment,
              unsigned char newRank) -> int {
            if (!abInOpOrder || attachment.cPriority == cpri) {
              pcurrentmod = &attachment;
              ccurrentrank = newRank;
              BGSMod_Container_ForEachPropertyMod_lambda_fee5c5e4(&attachment.properties, propvisitor);
              pcurrentmod = 0;
              ccurrentrank = 1;
            }
            return 1;
          },
          false);
      if (!abInOpOrder)
        break;
      ++pass;
      if (pass == 1 && !bfoundadd)
        ++pass;
      if (pass == 1)
        efilter = 1;
      else if (pass == 2) {
        if (!bfoundmul)
          break;
        efilter = 2;
      }
    }
  }
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachObjectModPropertyModAndRank_lambda_01f69bba
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1405c85a0  shared/fileio/TESFile.h:638
namespace ns_TESFile_GetChunkDataStructStream_BGSCharacterMorph_Transform {
// Scrap-heap backed temporary buffer: the size is set first, then the storage is allocated.
struct ScrapBuffer
{
    ScrapBuffer(uint32_t a_size) :
        size(a_size)
    {
        BSStreamer_ScrapAllocator_Allocate();
    }
    ~ScrapBuffer() { BSStreamer_ScrapAllocator_Free(); }

    void BSStreamer_ScrapAllocator_Allocate();
    void BSStreamer_ScrapAllocator_Free();

    void* data;      // 00
    uint32_t size;   // 08
};

// Scrap buffer plus a write position and the format version it was filled with.
struct ScrapStreamer
{
    ScrapStreamer(uint32_t a_size) :
        buffer(a_size)
    {}

    ScrapBuffer buffer;   // 00
    void* pLoc;        // 10
    uint16_t version;     // 18
};

bool TESFile_GetChunkData_uint(SaveSource* a_source, void* a_data, uint32_t a_size);
void BGSCharacterMorph_Transform_LoadFrom(void* a_target, ScrapStreamer* a_buffer);

bool TESFile_GetChunkDataStructStream_BGSCharacterMorph_Transform(SaveSource* a_source, void* aStruct)
{
    ScrapStreamer buffer(a_source->dataSize);
    buffer.pLoc = buffer.buffer.data;
    buffer.version = a_source->version;
    const bool result = TESFile_GetChunkData_uint(a_source, buffer.buffer.data, buffer.buffer.size);
    if (result) {
        BGSCharacterMorph_Transform_LoadFrom(aStruct, &buffer);
    }
    return result;
}
}   // namespace ns_TESFile_GetChunkDataStructStream_BGSCharacterMorph_Transform

// @f4 0x1405c8620  shared/fileio/TESFile.h:638
namespace ns_TESFile_GetChunkDataStructStream_BGSCharacterTint_Entry {
// Scrap-heap backed temporary buffer: the size is set first, then the storage is allocated.
struct ScrapBuffer
{
    ScrapBuffer(uint32_t a_size) :
        size(a_size)
    {
        BSStreamer_ScrapAllocator_Allocate();
    }
    ~ScrapBuffer() { BSStreamer_ScrapAllocator_Free(); }

    void BSStreamer_ScrapAllocator_Allocate();
    void BSStreamer_ScrapAllocator_Free();

    void* data;      // 00
    uint32_t size;   // 08
};

// Scrap buffer plus a write position and the format version it was filled with.
struct ScrapStreamer
{
    ScrapStreamer(uint32_t a_size) :
        buffer(a_size)
    {}

    ScrapBuffer buffer;   // 00
    void* pLoc;        // 10
    uint16_t version;     // 18
};

bool TESFile_GetChunkData_uint(SaveSource* a_source, void* a_data, uint32_t a_size);
void BGSCharacterTint_Entry_LoadFrom(void* a_target, ScrapStreamer* a_buffer);

bool TESFile_GetChunkDataStructStream_BGSCharacterTint_Entry(SaveSource* a_source, void* aStruct)
{
    ScrapStreamer buffer(a_source->dataSize);
    buffer.pLoc = buffer.buffer.data;
    buffer.version = a_source->version;
    const bool result = TESFile_GetChunkData_uint(a_source, buffer.buffer.data, buffer.buffer.size);
    if (result) {
        BGSCharacterTint_Entry_LoadFrom(aStruct, &buffer);
    }
    return result;
}
}   // namespace ns_TESFile_GetChunkDataStructStream_BGSCharacterTint_Entry

// @f4 0x1405c9620  bscore/bstarrayalg.h:428
namespace ns_RemoveAllEqual_BGSHeadPart {
// src: PC_PDB_2019 (BSTArrayIterator<T>: a pointer to the element)
template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* apItem) : pItem(apItem) {}
    ~BSTArrayIterator() {}
    bool operator!=(const BSTArrayIterator& arRhs) const { return pItem != arRhs.pItem; }
    BSTArrayIterator& operator++()
    {
        ++pItem;
        return *this;
    }
    T& operator*() const { return *pItem; }

    T* pItem;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    uint32_t QSize() const { return size; }
    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(Allocator::data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(Allocator::data) + size); }

    // Empties the array, keeping its block.
    void clear()
    {
        if (Allocator::data)
            size = 0;
    }

    // Removes elements from the index on, moving the ones after them down.
    void Remove(uint32_t auiIndex, uint32_t auiCount)
    {
        if (size == auiCount)
            clear();
        else
        {
            MoveItems(Allocator::data, auiIndex, auiIndex + auiCount, size - auiIndex - auiCount, sizeof(T));
            size -= auiCount;
        }
    }

    // Removes the element and returns an iterator to the element now in its place.
    iterator RemoveAt(const iterator& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        Remove(uiIndex, 1);
        return iterator(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }
};

class BGSHeadPart;


// Removes every element the functor finds equal to the key; returns how many were removed.
// src: PC_PDB_2019 0x1405c9620
template <class T, class Functor, class Allocator, class Key>
unsigned int RemoveAllEqual(BSTArray<T, Allocator>& arArray, const Key& arValue, const Functor& arFunctor)
{
    const unsigned int uiOldSize = arArray.QSize();
    typename BSTArray<T, Allocator>::iterator it = arArray.begin();
    while (it != arArray.end())
    {
        if (arFunctor(*it, arValue))
            it = arArray.RemoveAt(it);
        else
            ++it;
    }
    return uiOldSize - arArray.QSize();
}

template unsigned int RemoveAllEqual<BGSHeadPart*, ArrayEqualFunctor<BGSHeadPart*, BGSHeadPart*>, BSScrapArrayAllocator, BGSHeadPart*>(
    BSTArray<BGSHeadPart*, BSScrapArrayAllocator>&, BGSHeadPart* const&, const ArrayEqualFunctor<BGSHeadPart*, BGSHeadPart*>&);
}   // namespace ns_RemoveAllEqual_BGSHeadPart

// @f4 0x1405c9bc0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BGSCharacterMorph_Transform_NoOpPreviousValueFunctor {
struct Transform { uint32_t v[9]; };
extern "C" void BGSCharacterMorph_Transform_operator_assign(Transform* dst, const Transform* src);
struct ScatterEntry;
struct ScatterTable;

extern "C" {
void BSTScatterTableKernel_ConstructEntry_Transform(ScatterEntry* dst, ScatterEntry* next, const uint32_t* key, const Transform* value);
}
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_Transform(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterEntry {
    uint32_t key;
    Transform value;
    ScatterEntry* next;

    __forceinline ScatterEntry(ScatterEntry* nextEntry, const uint32_t& newKey, const Transform& newValue) {
        key = newKey; for (int i = 0; i < 9; ++i) value.v[i] = newValue.v[i]; next = nextEntry;
    }
};

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    bool SetAt(ScatterEntry* entries, uint32_t hash, const uint32_t* key, const Transform* value);
};

// src: PC_PDB_2019 0x1405c9bc0
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t auiHashValue, const uint32_t* aKey, const Transform* aValue) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(sentinel, *aKey, *aValue);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    BGSCharacterMorph_Transform_operator_assign(&cur->value, aValue);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_Transform(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry_Transform(freeEntry, entry->next, aKey, aValue);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry_Transform(entry, sentinel, aKey, aValue);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSCharacterMorph_Transform_NoOpPreviousValueFunctor

// @f4 0x1405cb4d0  shared/formcomponents/TESForm.h:231
namespace ns_ConcreteObjectFormFactory_TESNPC_45_13_0_ctor {
// The constructor of ConcreteObjectFormFactory<TESNPC, 45, 13, 0>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 45 (0x2d); then it sets its own vtable.  src: RTTI (the vtables it stores)

class TESNPC;  // src: RTTI

// The base of every form factory: holds the factory's name.  src: RTTI (IFormFactory)
class __declspec(novtable) LocalIFormFactory {
public:
    LocalIFormFactory(const char* a_name) : name(a_name) {}
    virtual ~LocalIFormFactory();

    const char* name;  // 08
};

void IFormFactory_RegisterFormFactory(uint8_t a_formType, LocalIFormFactory* a_factory);  // registers the factory for a form type

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public LocalIFormFactory {
public:
    ConcreteFormFactory(const char* a_name) : LocalIFormFactory(a_name) { IFormFactory_RegisterFormFactory(FORM_TYPE, this); }
    virtual ~ConcreteFormFactory();
};

// A form factory for object forms.  src: RTTI
template <class T, uint32_t FORM_TYPE, uint32_t A, uint32_t B>
class ConcreteObjectFormFactory : public ConcreteFormFactory<T, FORM_TYPE> {
public:
    ConcreteObjectFormFactory(const char* a_name);
    virtual ~ConcreteObjectFormFactory();
};

template <class T, uint32_t FORM_TYPE, uint32_t A, uint32_t B>
ConcreteObjectFormFactory<T, FORM_TYPE, A, B>::ConcreteObjectFormFactory(const char* a_name)
    : ConcreteFormFactory<T, FORM_TYPE>(a_name)
{
}

template ConcreteObjectFormFactory<TESNPC, 45, 13, 0>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace ns_ConcreteObjectFormFactory_TESNPC_45_13_0_ctor

// @f4 0x1405cb880
namespace ns_TESActorBase_ctor {
// Reference: FNV tesobjectclot.cpp and local task-0981 component adapters. src: this target RTTI/vtables identify TESActorBase and each component.
// Inline constructor adapters invoke the separately verified original component constructors; novtable avoids duplicating their vptr initialization.
struct BGSKeyword;struct TBO_InstanceData;template<class T>struct BSScrapArray;
struct __declspec(novtable) BaseFormComponent {virtual ~BaseFormComponent();virtual unsigned int GetFormComponentType()const;virtual void InitializeDataComponent();virtual void ClearDataComponent();virtual void InitComponent();virtual void CopyComponent(BaseFormComponent*,TESForm*);virtual void CopyComponent(BaseFormComponent*);};
struct __declspec(novtable) TESBoundAnimObject:BaseFormComponent {virtual ~TESBoundAnimObject();unsigned __int64 field8,field10;unsigned short field18;unsigned char formType,field1b;unsigned int field1c;
unsigned __int64 field20;
unsigned __int64 field28;
unsigned __int64 field30;
unsigned __int64 ObjectTemplate_ItemA_pBuffer;
unsigned __int64 field40;
unsigned __int64 field48;
unsigned __int64 field50;
unsigned __int64 PreviewTransform_pTransform;
unsigned __int64 SoundTagComponent;
void TESBoundAnimObject_ctor();TESBoundAnimObject(){TESBoundAnimObject_ctor();}};
struct __declspec(novtable) BGSModelMaterialSwap:BaseFormComponent {virtual ~BGSModelMaterialSwap();
unsigned __int64 cModel_pData;
unsigned __int64 pTexturesA;
unsigned __int64 pMaterialsA;
unsigned __int64 pAddonsA;
unsigned __int64 field28;
unsigned __int64 pSwapForm;
unsigned __int64 field38;
void BGSModelMaterialSwap_ctor();BGSModelMaterialSwap(){BGSModelMaterialSwap_ctor();}};
struct __declspec(novtable) TESIcon:BaseFormComponent {virtual ~TESIcon();
unsigned __int64 TextureName_pData;
void TESIcon_ctor();TESIcon(){TESIcon_ctor();}};
struct __declspec(novtable) BGSMessageIcon:BaseFormComponent {virtual ~BGSMessageIcon();
unsigned __int64 field8;
unsigned __int64 Icon_TextureName_pData;
void BGSMessageIcon_ctor();BGSMessageIcon(){BGSMessageIcon_ctor();}};
struct __declspec(novtable) TESWeightForm:BaseFormComponent {virtual ~TESWeightForm();
unsigned __int64 field8;
void TESWeightForm_ctor();TESWeightForm(){TESWeightForm_ctor();}};
struct __declspec(novtable) TESValueForm:BaseFormComponent {virtual ~TESValueForm();
unsigned __int64 field8;
void TESValueForm_ctor();TESValueForm(){TESValueForm_ctor();}};
struct __declspec(novtable) BGSDestructibleObjectForm:BaseFormComponent {virtual ~BGSDestructibleObjectForm();
unsigned __int64 pData;
void BGSDestructibleObjectForm_ctor();BGSDestructibleObjectForm(){BGSDestructibleObjectForm_ctor();}};
struct __declspec(novtable) BGSEquipType:BaseFormComponent {virtual ~BGSEquipType();
unsigned __int64 pEquipSlot;
void BGSEquipType_ctor();BGSEquipType(){BGSEquipType_ctor();}};
struct BGSPropertySheet:BaseFormComponent {virtual ~BGSPropertySheet();void* field8;BGSPropertySheet():field8(0){}};
struct __declspec(novtable) IKeywordFormBase {virtual ~IKeywordFormBase();virtual bool HasKeyword(const BGSKeyword*,const TBO_InstanceData*)const;virtual void CollectAllKeywords(BSScrapArray<const BGSKeyword*>&,const TBO_InstanceData*)const;};
// BGSKeywordForm is a vptr-prefix view, not a complete class-size declaration.
// KeywordComponent holds the complete verified 0x20-byte layout and invokes its original constructor.
struct __declspec(novtable) BGSKeywordForm {virtual ~BGSKeywordForm();};
struct __declspec(novtable) KeywordComponent:BGSKeywordForm,IKeywordFormBase {void* keywords;unsigned int numKeywords,field1c;void BGSKeywordForm_ctor();KeywordComponent(){BGSKeywordForm_ctor();}};
struct LocalizedString {void* value;void BGSLocalizedString_ctor();void BGSLocalizedString_SetString(unsigned int);LocalizedString(){BGSLocalizedString_ctor();}};
struct TESFullName:BaseFormComponent {virtual ~TESFullName();LocalizedString name;TESFullName(){}};
struct __declspec(novtable) TESActorBaseData:BaseFormComponent {virtual ~TESActorBaseData();
unsigned __int64 field8;
unsigned __int64 field10;
unsigned __int64 field18;
unsigned __int64 pDeathItem;
unsigned __int64 pVoiceType;
unsigned __int64 pBaseTemplateForm;
unsigned __int64 ppTemplateFormA;
unsigned __int64 pLegendChance;
unsigned __int64 pLegendTemplate;
unsigned __int64 FactionsA_pBuffer;
unsigned __int64 field58;
unsigned __int64 field60;
void TESActorBaseData_ctor();TESActorBaseData(){TESActorBaseData_ctor();}};
struct __declspec(novtable) TESContainer:BaseFormComponent {virtual ~TESContainer();
unsigned __int64 pContainerObjectsA;
unsigned __int64 field10;
void TESContainer_ctor();TESContainer(){TESContainer_ctor();}};
struct __declspec(novtable) TESSpellList:BaseFormComponent {virtual ~TESSpellList();
unsigned __int64 pSpellData;
void TESSpellList_ctor();TESSpellList(){TESSpellList_ctor();}};
struct __declspec(novtable) TESAIForm:BaseFormComponent {virtual ~TESAIForm();
unsigned __int64 field8;
unsigned __int64 field10;
unsigned __int64 AIPackList_listPackages_m_item;
unsigned __int64 AIPackList_listPackages_m_pkNext;
void TESAIForm_ctor();TESAIForm(){TESAIForm_ctor();}};
struct __declspec(novtable) BGSSkinForm:BaseFormComponent {virtual ~BGSSkinForm();
unsigned __int64 pFormSkin;
void BGSSkinForm_ctor();BGSSkinForm(){BGSSkinForm_ctor();}};
struct __declspec(novtable) BGSAttackDataForm:BaseFormComponent {virtual ~BGSAttackDataForm();
unsigned __int64 spAttackDataMap_m_pObject;
void BGSAttackDataForm_ctor();BGSAttackDataForm(){BGSAttackDataForm_ctor();}};
struct __declspec(novtable) BGSPerkRankArray:BaseFormComponent {virtual ~BGSPerkRankArray();
unsigned __int64 pPerksA;
unsigned __int64 field10;
void BGSPerkRankArray_ctor();BGSPerkRankArray(){BGSPerkRankArray_ctor();}};
struct TESActorBase:TESBoundAnimObject,TESActorBaseData,TESContainer,TESSpellList,TESAIForm,TESFullName,ActorValueOwner,BGSDestructibleObjectForm,BGSSkinForm,KeywordComponent,BGSAttackDataForm,BGSPerkRankArray,BGSPropertySheet {TESActorBase();virtual ~TESActorBase();};
TESActorBase::TESActorBase(){}
}   // namespace ns_TESActorBase_ctor

// @f4 0x1405cc600
namespace ns_ConcreteBoundObjectFormFactory_TESNPC_45_13_0_dtor {
// The destructor of ConcreteFormFactory<TESNPC, 45>: clears the factory slot of form type 45 (0x2d), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class TESNPC;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    void ConcreteBoundObjectFormFactory_TESNPC_45_13_0_dtor();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::ConcreteBoundObjectFormFactory_TESNPC_45_13_0_dtor()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<TESNPC, 45>::ConcreteBoundObjectFormFactory_TESNPC_45_13_0_dtor();
}   // namespace ns_ConcreteBoundObjectFormFactory_TESNPC_45_13_0_dtor

// @f4 0x1405cc660
namespace ns_ConcreteObjectFormFactory_TESNPC_45_13_0_dtor {
// The destructor of ConcreteFormFactory<TESNPC, 45>: clears the factory slot of form type 45 (0x2d), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class TESNPC;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    void ConcreteObjectFormFactory_TESNPC_45_13_0_dtor();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::ConcreteObjectFormFactory_TESNPC_45_13_0_dtor()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<TESNPC, 45>::ConcreteObjectFormFactory_TESNPC_45_13_0_dtor();
}   // namespace ns_ConcreteObjectFormFactory_TESNPC_45_13_0_dtor

// @f4 0x1429d6400  shared/tesforms/character/TESNPC.cpp:370
namespace ns_init_bDisableGearedUp {
// src: PC_PDB_2019 0x1429d6400: bDisableGearedUp. One definition, two functions: its dynamic initializer 0x1429d6400 and its atexit
// destructor 0x142b6e700.
SettingT<INISettingCollection> bDisableGearedUp("bDisableGearedUp:General", true);
}   // namespace ns_init_bDisableGearedUp

// @f4 0x1429d6460  shared/tesforms/character/TESNPC.cpp:198
namespace ns_init_bWarnWhenReplacingInvalidHeadParts {
// src: PC_PDB_2019 0x1429d6460: bWarnWhenReplacingInvalidHeadParts. One definition, two functions: its dynamic initializer 0x1429d6460 and its atexit
// destructor 0x142b6e740.
SettingT<INISettingCollection> bWarnWhenReplacingInvalidHeadParts("bWarnWhenReplacingInvalidHeadParts:General", false);
}   // namespace ns_init_bWarnWhenReplacingInvalidHeadParts

// @f4 0x1429d64f0  shared/tesforms/character/TESNPC.cpp:381
namespace ns_init_fAttributeClassPrimaryBonus {
// src: PC_PDB_2019 0x1429d64f0: fAttributeClassPrimaryBonus. One definition, two functions: its dynamic initializer 0x1429d64f0 and its atexit
// destructor 0x142b6e790.
SettingT<GameSettingCollection> fAttributeClassPrimaryBonus("fAttributeClassPrimaryBonus", 5.0f);
}   // namespace ns_init_fAttributeClassPrimaryBonus

// @f4 0x1429d6560  shared/tesforms/character/TESNPC.cpp:382
// src: PC_PDB_2019 0x1429d6560: fAttributeClassSecondaryBonus. One definition, two functions: its dynamic initializer 0x1429d6560 and its atexit
// destructor 0x142b6e7d0.
SettingT<GameSettingCollection> fAttributeClassSecondaryBonus("fAttributeClassSecondaryBonus", 5.0f);

// @f4 0x1429d65f0  shared/tesforms/character/TESNPC.cpp:200
namespace ns_init_fDefaultNPCWeightMax {
// src: PC_PDB_2019 0x1429d65f0: fDefaultNPCWeightMax. One definition, two functions: its dynamic initializer 0x1429d65f0 and its atexit
// destructor 0x142b6e810.
SettingT<INISettingCollection> fDefaultNPCWeightMax("fDefaultNPCWeightMax:General", 25.0f);
}   // namespace ns_init_fDefaultNPCWeightMax

// @f4 0x1429d6660  shared/tesforms/character/TESNPC.cpp:199
namespace ns_init_fDefaultNPCWeightMin {
// src: PC_PDB_2019 0x1429d6660: fDefaultNPCWeightMin. One definition, two functions: its dynamic initializer 0x1429d6660 and its atexit
// destructor 0x142b6e850.
SettingT<INISettingCollection> fDefaultNPCWeightMin("fDefaultNPCWeightMin:General", 25.0f);
}   // namespace ns_init_fDefaultNPCWeightMin

// @f4 0x1429d6750  shared/tesforms/character/TESNPC.cpp:2515
namespace ns_init_iAVDAutoCalcSkillMax {
// src: PC_PDB_2019 0x1429d6750: iAVDAutoCalcSkillMax. One definition, two functions: its dynamic initializer 0x1429d6750 and its atexit
// destructor 0x142b6e890.
SettingT<GameSettingCollection> iAVDAutoCalcSkillMax("iAVDAutoCalcSkillMax", 100);
}   // namespace ns_init_iAVDAutoCalcSkillMax

// @f4 0x1429d67b0  shared/tesforms/character/TESNPC.cpp:2518
// src: PC_PDB_2019 0x1429d67b0: iAVDSkillStart. One definition, two functions: its dynamic initializer 0x1429d67b0 and its atexit
// destructor 0x142b6e8d0.
SettingT<GameSettingCollection> iAVDSkillStart("iAVDSkillStart", 15);

// @f4 0x1429d6810  shared/tesforms/character/TESNPC.cpp:2516
namespace ns_init_iAVDSkillsLevelUp {
// src: PC_PDB_2019 0x1429d6810: iAVDSkillsLevelUp. One definition, two functions: its dynamic initializer 0x1429d6810 and its atexit
// destructor 0x142b6e910.
SettingT<GameSettingCollection> iAVDSkillsLevelUp("iAVDSkillsLevelUp", 10);
}   // namespace ns_init_iAVDSkillsLevelUp

// @f4 0x1429d6870  shared/tesforms/character/TESNPC.cpp:2517
namespace ns_init_iAVDhmsLevelUp {
// src: PC_PDB_2019 0x1429d6870: iAVDhmsLevelUp. One definition, two functions: its dynamic initializer 0x1429d6870 and its atexit
// destructor 0x142b6e950.
SettingT<GameSettingCollection> iAVDhmsLevelUp("iAVDhmsLevelUp", 10);
}   // namespace ns_init_iAVDhmsLevelUp

// @f4 0x1429d68d0  shared/tesforms/character/TESNPC.cpp:194
namespace ns_init_iBrowMorphCount {
// src: PC_PDB_2019 0x1429d68d0: iBrowMorphCount. One definition, two functions: its dynamic initializer 0x1429d68d0 and its atexit
// destructor 0x142b6e990.
SettingT<GameSettingCollection> iBrowMorphCount("iBrowMorphCount", 10);
}   // namespace ns_init_iBrowMorphCount

// @f4 0x1429d6930  shared/tesforms/character/TESNPC.cpp:195
// src: PC_PDB_2019 0x1429d6930: iEyeMorphCount. One definition, two functions: its dynamic initializer 0x1429d6930 and its atexit
// destructor 0x142b6e9d0.
SettingT<GameSettingCollection> iEyeMorphCount("iEyeMorphCount", 10);

// @f4 0x1429d6990  shared/tesforms/character/TESNPC.cpp:196
namespace ns_init_iLipMorphCount {
// src: PC_PDB_2019 0x1429d6990: iLipMorphCount. One definition, two functions: its dynamic initializer 0x1429d6990 and its atexit
// destructor 0x142b6ea10.
SettingT<GameSettingCollection> iLipMorphCount("iLipMorphCount", 10);
}   // namespace ns_init_iLipMorphCount

// @f4 0x1429d69f0  shared/tesforms/character/TESNPC.cpp:193
namespace ns_init_iNoseMorphCount {
// src: PC_PDB_2019 0x1429d69f0: iNoseMorphCount. One definition, two functions: its dynamic initializer 0x1429d69f0 and its atexit
// destructor 0x142b6ea50.
SettingT<GameSettingCollection> iNoseMorphCount("iNoseMorphCount", 10);
}   // namespace ns_init_iNoseMorphCount

// @f4 0x142b6e700
namespace ns_atexit_bDisableGearedUp {
// src: PC_PDB_2019 0x1429d6400: bDisableGearedUp. One definition, two functions: its dynamic initializer 0x1429d6400 and its atexit
// destructor 0x142b6e700.
SettingT<INISettingCollection> bDisableGearedUp("bDisableGearedUp:General", true);
}   // namespace ns_atexit_bDisableGearedUp

// @f4 0x142b6e740
// src: PC_PDB_2019 0x1429d6460: bWarnWhenReplacingInvalidHeadParts. One definition, two functions: its dynamic initializer 0x1429d6460 and its atexit
// destructor 0x142b6e740.
SettingT<INISettingCollection> bWarnWhenReplacingInvalidHeadParts("bWarnWhenReplacingInvalidHeadParts:General", false);

// @f4 0x142b6e790
namespace ns_atexit_fAttributeClassPrimaryBonus {
// src: PC_PDB_2019 0x1429d64f0: fAttributeClassPrimaryBonus. One definition, two functions: its dynamic initializer 0x1429d64f0 and its atexit
// destructor 0x142b6e790.
SettingT<GameSettingCollection> fAttributeClassPrimaryBonus("fAttributeClassPrimaryBonus", 5.0f);
}   // namespace ns_atexit_fAttributeClassPrimaryBonus

// @f4 0x142b6e7d0
namespace ns_atexit_fAttributeClassSecondaryBonus {
// src: PC_PDB_2019 0x1429d6560: fAttributeClassSecondaryBonus. One definition, two functions: its dynamic initializer 0x1429d6560 and its atexit
// destructor 0x142b6e7d0.
SettingT<GameSettingCollection> fAttributeClassSecondaryBonus("fAttributeClassSecondaryBonus", 5.0f);
}   // namespace ns_atexit_fAttributeClassSecondaryBonus

// @f4 0x142b6e810
namespace ns_atexit_fDefaultNPCWeightMax {
// src: PC_PDB_2019 0x1429d65f0: fDefaultNPCWeightMax. One definition, two functions: its dynamic initializer 0x1429d65f0 and its atexit
// destructor 0x142b6e810.
SettingT<INISettingCollection> fDefaultNPCWeightMax("fDefaultNPCWeightMax:General", 25.0f);
}   // namespace ns_atexit_fDefaultNPCWeightMax

// @f4 0x142b6e850
// src: PC_PDB_2019 0x1429d6660: fDefaultNPCWeightMin. One definition, two functions: its dynamic initializer 0x1429d6660 and its atexit
// destructor 0x142b6e850.
SettingT<INISettingCollection> fDefaultNPCWeightMin("fDefaultNPCWeightMin:General", 25.0f);

// @f4 0x142b6e890
namespace ns_atexit_iAVDAutoCalcSkillMax {
// src: PC_PDB_2019 0x1429d6750: iAVDAutoCalcSkillMax. One definition, two functions: its dynamic initializer 0x1429d6750 and its atexit
// destructor 0x142b6e890.
SettingT<GameSettingCollection> iAVDAutoCalcSkillMax("iAVDAutoCalcSkillMax", 100);
}   // namespace ns_atexit_iAVDAutoCalcSkillMax

// @f4 0x142b6e8d0
namespace ns_atexit_iAVDSkillStart {
// src: PC_PDB_2019 0x1429d67b0: iAVDSkillStart. One definition, two functions: its dynamic initializer 0x1429d67b0 and its atexit
// destructor 0x142b6e8d0.
SettingT<GameSettingCollection> iAVDSkillStart("iAVDSkillStart", 15);
}   // namespace ns_atexit_iAVDSkillStart

// @f4 0x142b6e910
namespace ns_atexit_iAVDSkillsLevelUp {
// src: PC_PDB_2019 0x1429d6810: iAVDSkillsLevelUp. One definition, two functions: its dynamic initializer 0x1429d6810 and its atexit
// destructor 0x142b6e910.
SettingT<GameSettingCollection> iAVDSkillsLevelUp("iAVDSkillsLevelUp", 10);
}   // namespace ns_atexit_iAVDSkillsLevelUp

// @f4 0x142b6e950
// src: PC_PDB_2019 0x1429d6870: iAVDhmsLevelUp. One definition, two functions: its dynamic initializer 0x1429d6870 and its atexit
// destructor 0x142b6e950.
SettingT<GameSettingCollection> iAVDhmsLevelUp("iAVDhmsLevelUp", 10);

// @f4 0x142b6e990
namespace ns_atexit_iBrowMorphCount {
// src: PC_PDB_2019 0x1429d68d0: iBrowMorphCount. One definition, two functions: its dynamic initializer 0x1429d68d0 and its atexit
// destructor 0x142b6e990.
SettingT<GameSettingCollection> iBrowMorphCount("iBrowMorphCount", 10);
}   // namespace ns_atexit_iBrowMorphCount

// @f4 0x142b6e9d0
namespace ns_atexit_iEyeMorphCount {
// src: PC_PDB_2019 0x1429d6930: iEyeMorphCount. One definition, two functions: its dynamic initializer 0x1429d6930 and its atexit
// destructor 0x142b6e9d0.
SettingT<GameSettingCollection> iEyeMorphCount("iEyeMorphCount", 10);
}   // namespace ns_atexit_iEyeMorphCount

// @f4 0x142b6ea10
namespace ns_atexit_iLipMorphCount {
// src: PC_PDB_2019 0x1429d6990: iLipMorphCount. One definition, two functions: its dynamic initializer 0x1429d6990 and its atexit
// destructor 0x142b6ea10.
SettingT<GameSettingCollection> iLipMorphCount("iLipMorphCount", 10);
}   // namespace ns_atexit_iLipMorphCount

// @f4 0x142b6ea50
// src: PC_PDB_2019 0x1429d69f0: iNoseMorphCount. One definition, two functions: its dynamic initializer 0x1429d69f0 and its atexit
// destructor 0x142b6ea50.
SettingT<GameSettingCollection> iNoseMorphCount("iNoseMorphCount", 10);

// @f4 0x142b6ea90
namespace ns_atexit_sActorFactory {
// Destroys the global ConcreteFormFactory<TESNPC, 45>: clears the factory slot of form type 45 (0x2d), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class TESNPC;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The global factory for TESNPC (form type 45).
extern ConcreteFormFactory<TESNPC, 45> sActorFactory;

// Destroys the global factory at shutdown.
void atexit_sActorFactory()
{
    sActorFactory.ConcreteFormFactory<TESNPC, 45>::~ConcreteFormFactory();
}
}   // namespace ns_atexit_sActorFactory
