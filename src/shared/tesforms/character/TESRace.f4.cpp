// Functions of shared/tesforms/character/TESRace in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "MemoryManager.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include "BSFixedString.h"
#include <new>
#include "BSScrapArray.h"
#include "NiRefObject.h"
#include "Setting.h"
#include "shared/FormFactoryBase.h"
#include "SEX.h"
#include "shared/BSIntToType.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "NiPointer.h"
#include "types/BGSBodyPartData.h"
#include "types/BGSMaterialType.h"
#include "types/BGSSoundDescriptorForm.h"
#include "shared/TESObjectWEAP.h"
#include "shared/BGSLocalizedString.h"
#include "types/BGSKeywordForm.h"

// @f4 0x140602d10  shared/tesforms/character/TESRace.cpp:2799
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_TESRace_AddDefaultHeadPartSimple {
#define BSTARRAY_SPECIAL_MEMBERS

class BGSHeadPart;
class BGSTextureSet;
class TESNPC;
class BGSColorForm;
namespace BGSCharacterTint { namespace Template { class Groups; } }
namespace BGSCharacterMorph { class Group; class FacialBoneRegion; }


// The body of the game's kept copy Find<BGSHeadPart*,BSTArrayHeapAllocator,BGSHeadPart*> (0x140609b70, TESRace.obj)
template <class T, class Allocator, class U>
uint32_t Find(const BSTArray<T, Allocator>& arArray, const U& arValue)
{
    uint32_t uiIndex = static_cast<uint32_t>(-1);
    for (uint32_t ui = 0; ui < arArray.size && uiIndex == static_cast<uint32_t>(-1); ++ui)
    {
        if (*(static_cast<T*>(arArray.data) + ui) == arValue)
            uiIndex = ui;
    }
    return uiIndex;
}

// The body of the game's kept copy BSTArray<BGSHeadPart*,BSTArrayHeapAllocator>::Add(const T&) (0x140567480)
template <class T>
uint32_t AddToArray(BSTArray<T, BSTArrayHeapAllocator>& arArray, const T& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kFunctor(&arArray);
    const uint32_t uiIndex = arArray.AddUninitialized(kFunctor, arArray.capacity, sizeof(T));
    if (uiIndex != static_cast<uint32_t>(-1))
        new (&static_cast<T*>(arArray.data)[uiIndex]) T(aValue);
    return uiIndex;
}

// src: PC_PDB_2019 TESRace (1752 bytes); only pFaceRelatedData (+0x698) is accessed here
class TESObjectARMO;
class BGSAttackDataMap;
class BGSExplosion;
class BGSDebris;
class BGSImpactDataSet;
class BGSBodyPartData;
class BGSMaterialType;
class BGSArtObject;
class BGSSoundDescriptorForm;
class TESObjectWEAP;
class TESQuest;
class TESRace : public TESForm
{
public:
    // src: PC_PDB_2019 TESRace::FaceRelatedData (104 bytes)
    struct FaceRelatedData
    {
        FaceRelatedData();                                                                   // 0x14060c450
        void* operator new(size_t aSize) { return MemoryManager::Instance().Allocate(aSize, 0, false); }

        BGSCharacterTint::Template::Groups* pTintingTemplate;                                // 0x00
        BSTArray<BGSTextureSet*, BSTArrayHeapAllocator>* pFaceDetailsTextureSetsA;           // 0x08
        BGSTextureSet* pDefaultFaceDetailsTextureSet;                                        // 0x10
        BSTArray<TESNPC*, BSTArrayHeapAllocator>* pPresetNPCsA;                              // 0x18
        BSTArray<BGSColorForm*, BSTArrayHeapAllocator>* pAvailableHairColorsA;               // 0x20
        BGSColorForm* pDefaultHairColor;                                                     // 0x28
        BSTArray<BGSHeadPart*, BSTArrayHeapAllocator>* pHeadPartsA;                          // 0x30
        BSTArray<BGSCharacterMorph::Group*, BSTArrayHeapAllocator>* pMorphGroupsA;           // 0x38
        BSTArray<BGSCharacterMorph::FacialBoneRegion*, BSTArrayHeapAllocator>* pFacialBoneRegionsA;  // 0x40
        BGSCharacterMorph::FacialBoneRegion* pNeckFatFacialBoneRegion;                       // 0x48
        NiPoint3 kNeckFatAdjustmentScales;                                                   // 0x50
        BSFixedString WrinkleMapPath;                                                        // 0x60
    };

    bool AddDefaultHeadPartSimple(SEX aeSex, BGSHeadPart* apPart);

    void* unk020;
    void* strFullName_StringData_pData;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* pSpellData;
    void* unk058;
    TESObjectARMO* pFormSkin;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* pKeywordsA;
    void* unk090;
    void* unk098;
    BGSAttackDataMap* spAttackDataMap_m_pObject;
    void* unk0A8;
    void* pProperties;
    void* unk0B8;
    void* unk0C0;
    void* unk0C8;
    void* unk0D0;
    void* unk0D8;
    void* unk0E0;
    void* unk0E8;
    void* unk0F0;
    void* unk0F8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    void* unk158;
    void* unk160;
    void* unk168;
    void* unk170;
    void* unk178;
    void* Data_fHeight;
    void* unk188;
    void* unk190;
    void* unk198;
    void* unk1A0;
    void* unk1A8;
    void* unk1B0;
    void* unk1B8;
    void* unk1C0;
    void* unk1C8;
    void* unk1D0;
    void* unk1D8;
    void* unk1E0;
    void* unk1E8;
    void* unk1F0;
    void* unk1F8;
    void* unk200;
    BGSExplosion* Data_pOnCrippleExplosion;
    BGSDebris* Data_pOnCrippleGenericDebris;
    BGSImpactDataSet* Data_pOnCrippleImpactDataSet;
    void* unk220;
    BGSExplosion* Data_pDismemberExplosion;
    BGSDebris* Data_pDismemberGenericDebris;
    BGSImpactDataSet* Data_pDismemberImpactDataSet;
    void* unk240;
    BGSExplosion* Data_pExplosion;
    BGSDebris* Data_pExplosionGenericDebris;
    BGSImpactDataSet* Data_pExplosionImpactDataSet;
    void* unk260;
    BGSExplosion* Data_pSubsegmentExplosion;
    void* unk270;
    void* unk278;
    void* unk280;
    void* unk288;
    void* unk290;
    void* unk298;
    void* unk2A0;
    void* unk2A8;
    void* unk2B0;
    void* unk2B8;
    void* unk2C0;
    void* unk2C8;
    void* unk2D0;
    void* unk2D8;
    void* unk2E0;
    void* unk2E8;
    void* unk2F0;
    void* unk2F8;
    void* unk300;
    void* unk308;
    void* unk310;
    void* unk318;
    void* unk320;
    void* unk328;
    void* unk330;
    void* unk338;
    void* unk340;
    void* unk348;
    void* unk350;
    void* unk358;
    void* unk360;
    void* unk368;
    void* unk370;
    BGSBodyPartData* pBodyPartData;
    void* SoundTagComponent;
    void* unk388;
    void* AttachParents_pArray;
    void* unk398;
    void* cFormEditorID_pData;
    BGSMaterialType* pBloodImpactMaterial;
    BGSArtObject* pDismemberBlood;
    BGSTextureSet* pMeatCapTextureSet;
    BGSTextureSet* pMeatCollarTextureSet;
    BGSSoundDescriptorForm* pCorpseOpenSound;
    BGSSoundDescriptorForm* pCorpseCloseSound;
    void* unk3D8;
    void* unk3E0;
    void* unk3E8;
    void* unk3F0;
    void* unk3F8;
    void* unk400;
    void* unk408;
    void* unk410;
    void* unk418;
    void* unk420;
    void* unk428;
    void* unk430;
    void* unk438;
    void* unk440;
    void* unk448;
    void* unk450;
    void* unk458;
    void* unk460;
    void* unk468;
    void* unk470;
    void* unk478;
    void* unk480;
    void* unk488;
    void* unk490;
    void* unk498;
    void* unk4A0;
    void* unk4A8;
    void* unk4B0;
    void* unk4B8;
    void* unk4C0;
    void* unk4C8;
    void* unk4D0;
    void* unk4D8;
    void* unk4E0;
    void* unk4E8;
    void* unk4F0;
    void* unk4F8;
    void* unk500;
    void* unk508;
    void* unk510;
    void* unk518;
    void* unk520;
    void* unk528;
    void* unk530;
    void* unk538;
    void* unk540;
    void* unk548;
    void* unk550;
    void* unk558;
    void* unk560;
    void* unk568;
    void* unk570;
    void* unk578;
    void* unk580;
    void* unk588;
    void* unk590;
    void* unk598;
    void* unk5A0;
    void* unk5A8;
    void* unk5B0;
    void* unk5B8;
    void* unk5C0;
    void* unk5C8;
    void* unk5D0;
    void* EquipSlotArray_pBuffer;
    void* unk5E0;
    void* unk5E8;
    void* unk5F0;
    TESObjectWEAP* pUnarmedWeapon;
    TESRace* pMorphRace;
    TESRace* pArmorParentRace;
    TESQuest* pDialogueQuest;
    void* SpeedOverrideA_pBuffer;
    void* unk620;
    void* unk628;
    void* pPhonemeTargetsA_pBuffer;
    void* unk638;
    void* unk640;
    void* unk648;
    void* unk650;
    void* unk658;
    void* MorphSliders_pTerminator;
    void* unk668;
    void* MorphSliders_pTable;
    void* unk678;
    void* unk680;
    void* unk688;
    void* unk690;
    FaceRelatedData* pFaceRelatedData[SEX_COUNT];                                           // 0x698
};

// src: PC_PDB_2019 0x140602d10
bool TESRace::AddDefaultHeadPartSimple(SEX aeSex, BGSHeadPart* apPart)
{
    bool bAdded = false;
    if (apPart)
    {
        bAdded = true;
        if (pFaceRelatedData[aeSex])
        {
            if (pFaceRelatedData[aeSex]->pHeadPartsA)
            {
                bAdded = Find(*pFaceRelatedData[aeSex]->pHeadPartsA, apPart) == static_cast<uint32_t>(-1);
            }
        }
        else
        {
            pFaceRelatedData[aeSex] = new FaceRelatedData;
        }
        if (bAdded)
        {
            FaceRelatedData* pData = pFaceRelatedData[aeSex];
            if (!pData->pHeadPartsA)
            {
                void* pMemory = MemoryManager::Instance().Allocate(sizeof(BSTArray<BGSHeadPart*, BSTArrayHeapAllocator>), 0, false);
                pData->pHeadPartsA = pMemory ? new (pMemory) BSTArray<BGSHeadPart*, BSTArrayHeapAllocator>() : 0;
            }
            AddToArray(*pData->pHeadPartsA, apPart);
        }
    }
    return bAdded;
}
}   // namespace ns_TESRace_AddDefaultHeadPartSimple
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140604280  shared/tesforms/character/TESRace.cpp:3805
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace ns_TESRace_CreateMorphSlider {
#define BSFIXEDSTRING_SPECIAL_MEMBERS


namespace BSCRC32
{
    void GenerateCRC(unsigned int& auiCRC, unsigned int auiData, unsigned int auiInit);

    template <class T>
    inline unsigned int CRC(const T& arData, unsigned int auiSeed, BSIntToType<4>)
    {
        unsigned int uiHash;
        GenerateCRC(uiHash, reinterpret_cast<const unsigned int&>(arData), auiSeed);
        return uiHash;
    }

    template <class T>
    inline unsigned int CRC(const T& arData, unsigned int auiSeed = 0)
    {
        return CRC(arData, auiSeed, BSIntToType<sizeof(T)>());
    }
}

namespace BGSCharacterMorph
{
    // src: PC_PDB_2019 (24 bytes)
    struct Slider
    {
        BSFixedString pMorphNamesA[2];
        const unsigned int uiUniqueID;

        explicit Slider(unsigned int auiID) : uiUniqueID(auiID) {}

        unsigned int QUniqueID() const
        {
            return uiUniqueID;
        }

        static void* operator new(size_t auiSize) throw()
        {
            return MemoryManager::Instance().Allocate(auiSize, 0, false);
        }
    };
}

// src: PC_PDB_2019 (BSTScatterTable / BSTHashMap)
template <class TKey>
struct BSTScatterTableDefaultHashPolicy
{
    inline unsigned int operator()(const TKey& arKey) const
    {
        return BSCRC32::CRC(arKey);
    }
};


template <class TKey, class TValue, class TStorage>
struct BSTScatterTableEntry
{
    BSTScatterTableEntry(BSTScatterTableEntry* apNext, const TKey& arKey, const TValue& arValue)
        : Key(arKey), Value(arValue), pNext(apNext)
    {}

    TKey Key;
    TValue Value;
    BSTScatterTableEntry* pNext;
};

template <class TEntry>
struct BSTScatterTableHeapAllocator
{
    size_t uiReserved;
    TEntry* pEntries;
};

template <class TKey, class TValue, class TStorage, class THashPolicy, class TAllocator, unsigned int NMinCap>
struct BSTScatterTableTraits
{
    typedef TKey KeyType;
    typedef TValue ValueType;
    typedef BSTScatterTableEntry<TKey, TValue, TStorage> EntryType;
    typedef THashPolicy HashPolicy;
    typedef TAllocator AllocatorType;
};

template <class TTraits>
struct BSTScatterTableKernel
{
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;

    struct NoOpPreviousValueFunctor
    {
        void operator()(const ValueType&) {}
    };

    static void ConstructEntry(EntryType* apEntry, EntryType* apNext, const KeyType& arKey, const ValueType& arValue)
    {
        new (apEntry) EntryType(apNext, arKey, arValue);
    }

    EntryType* GetNewEntry(EntryType* apEntries)
    {
        EntryType* pFreeEntry = nullptr;
        if (this->uiFreeCount)
        {
            do
            {
                this->uiFreeOffset = (this->uiFreeOffset - 1) & (this->uiSize - 1);
                EntryType* pCandidate = &apEntries[this->uiFreeOffset];
                if (!pCandidate->pNext)
                    pFreeEntry = pCandidate;
            } while (!pFreeEntry);
            --this->uiFreeCount;
        }
        return pFreeEntry;
    }

    template <class TPreviousValueFunctor>
    bool SetAt(EntryType* apEntries, unsigned int auiHash, const KeyType& arKey, const ValueType& arValue,
        TPreviousValueFunctor& arPreviousValue);

    unsigned int uiReserved;
    unsigned int uiSize;
    unsigned int uiFreeCount;
    unsigned int uiFreeOffset;
    EntryType* pSentinel;
};

template <class TTraits>
template <class TPreviousValueFunctor>
bool BSTScatterTableKernel<TTraits>::SetAt(EntryType* apEntries, unsigned int auiHash, const KeyType& arKey,
    const ValueType& arValue, TPreviousValueFunctor& arPreviousValue)
{
    if (!apEntries || !this->uiSize)
        return false;

    EntryType* pBucket = &apEntries[auiHash & (this->uiSize - 1)];
    if (!pBucket->pNext)
    {
        ConstructEntry(pBucket, this->pSentinel, arKey, arValue);
        --this->uiFreeCount;
        return true;
    }

    EntryType* pEntry = pBucket;
    do
    {
        if (pEntry->Key == arKey)
        {
            arPreviousValue(pEntry->Value);
            pEntry->Value = arValue;
            return true;
        }
        pEntry = pEntry->pNext;
    } while (pEntry != this->pSentinel);

    EntryType* pFreeEntry = GetNewEntry(apEntries);
    if (!pFreeEntry)
        return false;

    const unsigned int uiHomeHash = typename TTraits::HashPolicy()(pBucket->Key);
    EntryType* pHome = &apEntries[uiHomeHash & (this->uiSize - 1)];
    if (pBucket == pHome)
    {
        ConstructEntry(pFreeEntry, pBucket->pNext, arKey, arValue);
        pBucket->pNext = pFreeEntry;
    }
    else
    {
        EntryType* pPrevious = pHome;
        while (pPrevious && pPrevious->pNext != pBucket && pPrevious->pNext != this->pSentinel)
            pPrevious = pPrevious->pNext;
        if (memcpy_s(pFreeEntry, sizeof(EntryType), pBucket, sizeof(EntryType)) != 0)
            return false;
        pPrevious->pNext = pFreeEntry;
        ConstructEntry(pBucket, this->pSentinel, arKey, arValue);
    }
    return true;
}

template <class TTraits>
struct BSTScatterTableBase : public BSTScatterTableKernel<TTraits>
{
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename BSTScatterTableKernel<TTraits>::NoOpPreviousValueFunctor NoOpPreviousValueFunctor;

    typename TTraits::AllocatorType Allocator;

    __forceinline bool SetAtImpl(const KeyType& arKey, const ValueType& arValue)
    {
        NoOpPreviousValueFunctor previousValue;
        return SetAtImpl(arKey, arValue, previousValue);
    }

    template <class TFunctor>
    __forceinline bool SetAtImpl(const KeyType& arKey, const ValueType& arValue, TFunctor& arPreviousValue)
    {
        unsigned int uiHash = typename TTraits::HashPolicy()(arKey);
        while (!this->SetAt(this->Allocator.pEntries, uiHash, arKey, arValue, arPreviousValue))
            this->Rehash();
        return true;
    }

private:
    void Rehash();
};

template <class TKey, class TValue>
struct BSTDefaultScatterTable
    : public BSTScatterTableBase<
        BSTScatterTableTraits<
            TKey,
            TValue,
            BSTScatterTableDefaultKVStorage,
            BSTScatterTableDefaultHashPolicy<TKey>,
            BSTScatterTableHeapAllocator<
                BSTScatterTableEntry<TKey, TValue, BSTScatterTableDefaultKVStorage>
            >,
            8
        >
    >
{
};

template <class TKey, class TValue, template <class, class> class TTable>
class BSTHashMap
{
public:
    void* pPad00;
    TTable<TKey, TValue> Table;

    __forceinline bool SetAt(const TKey& arKey, const TValue& arValue)
    {
        return Table.SetAtImpl(arKey, arValue);
    }
};

// src: PC_PDB_2019 (TESRace, 1752 bytes; MorphSliders at +0x648)
class BGSArtObject;
class BGSTextureSet;
class TESQuest;
class TESRace : public TESForm
{
public:
    BGSCharacterMorph::Slider& CreateMorphSlider(unsigned int auiSpecifyID);

    uint64_t unk020; uint64_t unk028;                                            // TESFullName (+0x020)
    uint64_t unk030; uint64_t unk038; uint64_t unk040;                           // TESDescription (+0x030)
    uint64_t unk048; uint64_t unk050;                                            // TESSpellList (+0x048)
    uint64_t unk058; uint64_t unk060;                                            // BGSSkinForm (+0x058)
    uint64_t unk068; uint64_t unk070;                                            // BGSBipedObjectForm (+0x068)
    uint64_t unk078; uint64_t unk080; uint64_t unk088; uint64_t unk090;          // BGSKeywordForm (+0x078)
    uint64_t unk098; uint64_t unk0a0;                                            // BGSAttackDataForm (+0x098)
    uint64_t unk0a8; uint64_t unk0b0;                                            // BGSPropertySheet (+0x0a8)
    uint64_t unk0b8;                                                             // BGSPreloadable (+0x0b8)
    uint64_t pSkeletonModel[12];                                                 // +0x0c0 (96 B)
    uint64_t pSkeletonChargenModel[12];                                          // +0x120 (96 B)
    uint64_t Data[32];                                                           // +0x180 (256 B)
    float fClampFaceGeoValue;                                                    // +0x280
    float fClampFaceGeoValue2;                                                   // +0x284
    uint64_t pBodyTextureModels[12];                                             // +0x288 (96 B)
    uint64_t pBehaviorGraph[12];                                                 // +0x2e8 (96 B)
    BSFixedString pRootBehaviorGraphName[2];                                     // +0x348 (16 B)
    BSFixedString pBehaviorGraphProjectName[2];                                  // +0x358 (16 B)
    void* pDefaultVoiceType[2];                                                  // +0x368 (16 B)
    BGSBodyPartData* pBodyPartData;                                                         // +0x378
    uint64_t SoundTagComponent;                                                  // +0x380
    uint64_t AttachParents[3];                                                   // +0x388 (24 B)
    BSFixedString cFormEditorID;                                                 // +0x3a0
    BGSMaterialType* pBloodImpactMaterial;                                                  // +0x3a8
    BGSArtObject* pDismemberBlood;                                                       // +0x3b0
    BGSTextureSet* pMeatCapTextureSet;                                                    // +0x3b8
    BGSTextureSet* pMeatCollarTextureSet;                                                 // +0x3c0
    BGSSoundDescriptorForm* pCorpseOpenSound;                                                      // +0x3c8
    BGSSoundDescriptorForm* pCorpseCloseSound;                                                     // +0x3d0
    BSFixedString cBipedObjectNameA[32];                                         // +0x3d8 (256 B)
    void* pBipedObjectConditionA[32];                                            // +0x4d8 (256 B)
    uint64_t EquipSlotArray[3];                                                  // +0x5d8 (24 B)
    unsigned int uiValidEquipTypes;                                              // +0x5f0
    unsigned int unk5f4;                                                         // +0x5f4
    TESObjectWEAP* pUnarmedWeapon;                                                        // +0x5f8
    TESRace* pMorphRace;                                                         // +0x600
    TESRace* pArmorParentRace;                                                   // +0x608
    TESQuest* pDialogueQuest;                                                        // +0x610
    uint64_t SpeedOverrideA[3];                                                  // +0x618 (24 B)
    uint64_t pPhonemeTargetsA[3];                                                // +0x630 (24 B)
    BSTHashMap<unsigned int, BGSCharacterMorph::Slider*, BSTDefaultScatterTable> MorphSliders; // +0x648 (48 B)
    void* pBaseMoveTypesA[4];                                                    // +0x678 (32 B)
    void* pFaceRelatedData[2];                                                   // +0x698 (16 B)
    void* pBodyMorphData[2];                                                     // +0x6a8 (16 B)
    uint64_t HairColorLookupTexture[2];                                          // +0x6b8 (16 B)
    uint64_t HairColorLookupTextureExt[2];                                       // +0x6c8 (16 B)
};

// src: PC_PDB_2019 0x140604280
BGSCharacterMorph::Slider& TESRace::CreateMorphSlider(unsigned int auiSpecifyID)
{
    // Q14: copy auiSpecifyID at entry so its home slot is available for NoOpPreviousValueFunctor
    unsigned int uiID = auiSpecifyID;
    BGSCharacterMorph::Slider* pslider = new BGSCharacterMorph::Slider(uiID);
    MorphSliders.SetAt(pslider->QUniqueID(), pslider);
    return *pslider;
}
}   // namespace ns_TESRace_CreateMorphSlider
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")

// @f4 0x140604b60  shared/tesforms/character/TESRace.cpp:4290
namespace ns_TESRace_RemoveFacialBoneRegion {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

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
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + size); }

    // Removes elements and closes the gap, keeping the order.
    void Remove(uint32_t auiIndex, uint32_t auiCount)
    {
        if (size == auiCount)
        {
            if (Allocator::data)
                size = 0;
        }
        else
        {
            MoveItems(Allocator::data, auiIndex, auiIndex + auiCount, size - auiIndex - auiCount, sizeof(T));
            size -= auiCount;
        }
    }
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount);

    // The iterator forms: remove the element and return an iterator to the element now in its place.
    BSTArrayIterator<T> RemoveAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        Remove(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }
    BSTArrayIterator<T> RemoveFastAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        RemoveFast(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : Allocator::data + uiIndex);
    }

    // Removes the elements the functor marks, until the functor stops.
    template <class F>
    void ConditionalRemove(const F& aFunctor, bool abRemoveFast)
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        BSTArrayIterator<T> it = begin();
        while (it != end() && eResult == BSContainer::Continue)
        {
            bool bRemove = false;
            eResult = aFunctor(*it, bRemove);
            if (bRemove)
            {
                if (abRemoveFast)
                    it = RemoveFastAt(it);
                else
                    it = RemoveAt(it);
            }
            else
                ++it;
        }
    }
};

// src: PC_PDB_2019 (BGSFacialBoneRegion: its id at 0x88; name assumed)
class BGSFacialBoneRegion
{
public:
    char cData00[0x88];
    unsigned int uiID;   // 0x88
};

// src: PC_PDB_2019 (TESRace::FaceRelatedData: the facial bone regions at 0x40)
struct FaceRelatedData
{
    char cData00[0x40];
    BSTArray<BGSFacialBoneRegion*>* pFacialBoneRegions;   // 0x40
};

// src: PC_PDB_2019 (TESRace: the face data of each sex at 0x698)
class TESRace
{
public:
    bool RemoveFacialBoneRegion(unsigned int auiID);

    char cData00[0x698];
    FaceRelatedData* pFaceRelatedData[2];   // 0x698
};

// Removes the facial bone region with the id from the first sex that has it; whether one was removed.
// src: PC_PDB_2019 0x140604b60
bool TESRace::RemoveFacialBoneRegion(unsigned int auiID)
{
    bool bRemoved = false;
    for (unsigned int uiSex = 0; !bRemoved && uiSex < 2; ++uiSex)
    {
        FaceRelatedData* pData = pFaceRelatedData[uiSex];
        if (pData && pData->pFacialBoneRegions)
        {
            BSTArray<BGSFacialBoneRegion*>& rRegions = *pData->pFacialBoneRegions;
            BSTArrayIterator<BGSFacialBoneRegion*> it = rRegions.begin();
            BSContainer::ForEachResult eResult = BSContainer::Continue;
            while (it != rRegions.end() && eResult == BSContainer::Continue)
            {
                bRemoved = (*it)->uiID == auiID;
                eResult = bRemoved ? BSContainer::Stop : BSContainer::Continue;
                if (bRemoved)
                    it = rRegions.RemoveAt(it);
                else
                    ++it;
            }
        }
    }
    return bRemoved;
}
}   // namespace ns_TESRace_RemoveFacialBoneRegion

// @f4 0x140604f90  shared/tesforms/character/TESRace.cpp:3854
namespace ns_TESRace_ImportBodyMorphBoneModifiers {
namespace Json {
enum ValueType { nullValue };
class Value {
  unsigned __int64 value;
  unsigned typeAndFlags;
  void *comments;
  size_t start, limit;

public:
  explicit Value(ValueType = nullValue) throw();
  Value(const Value &) throw();
  ~Value() throw();
  unsigned size() const throw();
  Value &operator[](unsigned) throw();
  Value &operator[](const char *) throw();
  const char *asCString() const throw();
  float asFloat() const throw();
};
} // namespace Json
extern bool ReadJSONFile(const char *, Json::Value &) throw();
extern int FormatTextBuffer(char *, size_t, const char *, ...) throw();
class BSFixedString {
public:
  const char *data;
  BSFixedString(const char *) throw();
  BSFixedString(const BSFixedString &) throw();
  ~BSFixedString() throw();
};
extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char *, unsigned *) throw();
extern void *MemoryManager_Allocate(MemoryManager *, size_t, unsigned, bool) throw();
extern void MemoryManager_Deallocate(MemoryManager *, void *, bool) throw();
static inline MemoryManager *GetMemoryManager() {
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
  return reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer);
}
template <class T> static inline T *Allocate() {
  return static_cast<T *>(
      MemoryManager_Allocate(GetMemoryManager(), sizeof(T), 0, false));
}
namespace BGSCharacterMorph {
struct BONE_MODIFIER_MIN_MAX {
  float minY, minZ, maxY, maxZ;
  BONE_MODIFIER_MIN_MAX(float y0, float z0, float y1, float z1)
      : minY(y0), minZ(z0), maxY(y1), maxZ(z1) {}
};
} // namespace BGSCharacterMorph
typedef BGSCharacterMorph::BONE_MODIFIER_MIN_MAX Modifier;
struct BoneEntry {
  BSFixedString key;
  Modifier *value;
  BoneEntry *next;
  BoneEntry(const BSFixedString &k, Modifier *v, BoneEntry *n)
      : key(k), value(v), next(n) {}
};
struct BoneTable;
extern void BSTScatterTableBase_Rehash_BONE_MODIFIER_MIN_MAX(BoneTable *) throw();
extern void BSCRC32_GenerateCRC_uint64(unsigned &, size_t, unsigned) throw();
struct BoneTable {
  unsigned policy, capacity, freeCount, lastFree;
  bool Empty() const { return capacity - freeCount == 0; }
  BoneEntry *sentinel;
  void *allocator;
  BoneEntry *entries;
  explicit BoneTable(void *s)
      : capacity(0), freeCount(0), lastFree(0),
        sentinel(static_cast<BoneEntry *>(s)), entries(0) {}
  static unsigned Hash(const BSFixedString &key) {
    unsigned hash;
    BSCRC32_GenerateCRC_uint64(hash, reinterpret_cast<size_t>(key.data), 0);
    return hash;
  }
  __forceinline bool Insert(BoneEntry *table, unsigned hash,
                            const BSFixedString &key, Modifier *value) {
    if (!table)
      return false;
    unsigned mask = capacity - 1;
    BoneEntry *target = &table[hash & (capacity - 1)];
    if (!target->next) {
      new (target) BoneEntry(key, value, sentinel);
      --freeCount;
      return true;
    }
    BoneEntry *slot = target;
    do {
      if (slot->key.data == key.data) {
        slot->value = value;
        return true;
      }
      slot = slot->next;
    } while (slot != sentinel);
    BoneEntry *fresh = 0;
    unsigned available = freeCount;
    if (!available)
      return false;
    while (!fresh) {
      lastFree = (lastFree - 1) & size_t(mask);
      if (!table[lastFree].next)
        fresh = &table[lastFree];
    }
    freeCount = available - 1;
    BoneEntry *home = &table[Hash(target->key) & (capacity - 1)];
    if (target == home) {
      new (fresh) BoneEntry(key, value, target->next);
      target->next = fresh;
    } else {
      while (home->next != target)
        home = home->next;
      memcpy_s(fresh, sizeof(*fresh), target, sizeof(*target));
      home->next = fresh;
      new (target) BoneEntry(key, value, sentinel);
    }
    return true;
  }
  __forceinline void Set(const BSFixedString &key, Modifier *value) {
    unsigned hash = Hash(key);
    while (!Insert(entries, hash, key, value))
      BSTScatterTableBase_Rehash_BONE_MODIFIER_MIN_MAX(this);
  }
};
struct MorphMap {
  void *traits;
  BoneTable table;
  explicit MorphMap(void *end) : table(end) {}
};
extern char BSTScatterTableKernel_deadbeef_BoneBaseScales, BSTScatterTableKernel_deadbeef_BONE_MODIFIER_MIN_MAX;
class TESRace;
struct ClearMap {
  TESRace *race;
  SEX &sex;
};
extern void TESRace_lambda_f9b0a358_operator_call(const ClearMap *) throw();
extern const char *sexName[];
class TESRace {
public:
  struct BodyMorphData {
    MorphMap morphs, modifiers;
    BodyMorphData() : morphs(&BSTScatterTableKernel_deadbeef_BoneBaseScales), modifiers(&BSTScatterTableKernel_deadbeef_BONE_MODIFIER_MIN_MAX) {}
    ~BodyMorphData() throw();
  };
  struct Methods {
    void *formMethods[58];
    const char *(*GetEditorID)(const TESRace *);
  };
  Methods *methods;
  char formAndRaceData[0x6a0];
  BodyMorphData *pBodyMorphData[2];
  bool ImportBodyMorphBoneModifiers(SEX aeSex, bool aClearIfNotFound);
};

static __forceinline Json::Value ReadBoneModifiers(TESRace *race, SEX &aeSex,
                                                   bool aClearIfNotFound,
                                                   bool &read, bool &imported) {
  ClearMap fnClearMap = {race, aeSex};
  if (aClearIfNotFound)
    TESRace_lambda_f9b0a358_operator_call(&fnClearMap);
  imported = false;
  char cfile[260];
  FormatTextBuffer(
      cfile, sizeof(cfile),
      "Meshes\\Actors\\Character\\CharacterAssets\\%sBoneModifiers%s.txt",
      race->methods->GetEditorID(race), sexName[aeSex]);
  Json::Value kdata;
  read = ReadJSONFile(cfile, kdata);
  if (read)
    TESRace_lambda_f9b0a358_operator_call(&fnClearMap);
  return kdata;
}

// src: PC_PDB_2019 0x140604f90
bool TESRace::ImportBodyMorphBoneModifiers(SEX aeSex, bool aClearIfNotFound) {
  bool imported, read;
  Json::Value kdata =
      ReadBoneModifiers(this, aeSex, aClearIfNotFound, read, imported);
  if (read) {
    if (!pBodyMorphData[aeSex])
      pBodyMorphData[aeSex] = new (Allocate<BodyMorphData>()) BodyMorphData;
    for (unsigned i = 0; i < kdata.size(); ++i) {
      Json::Value &entry = kdata[i];
      float minY = entry["miny"].asFloat();
      float minZ = entry["minz"].asFloat();
      float maxY = entry["maxy"].asFloat();
      float maxZ = entry["maxz"].asFloat();
      BSFixedString cbone(entry["bone"].asCString());
      Modifier *modifier =
          new (Allocate<Modifier>()) Modifier(minY, minZ, maxY, maxZ);
      pBodyMorphData[aeSex]->modifiers.table.Set(cbone, modifier);
    }
    imported = true;
  } else {
    BodyMorphData *data = pBodyMorphData[aeSex];
    if (data && data->morphs.table.Empty()) {
      data->~BodyMorphData();
      MemoryManager_Deallocate(GetMemoryManager(), data, false);
      pBodyMorphData[aeSex] = 0;
    }
  }
  return imported;
}
}   // namespace ns_TESRace_ImportBodyMorphBoneModifiers

// @f4 0x1406054f0  shared/tesforms/character/TESRace.cpp:3920
namespace ns_TESRace_ImportBodyMorphBoneBaseScales {
enum SEX { Male, Female, SexCount };

namespace Json {
enum ValueType { nullValue };

class Value {
public:
    Value(ValueType type);
    ~Value();
    unsigned size() const;
    Value& operator[](unsigned index);
    const Value& operator[](const char* key) const;
    const char* asCString() const;
    float asFloat() const;

private:
    uint64_t value_;
    unsigned type_;
    void* comments_;
    size_t start_;
    size_t limit_;
};
}


class MemoryManager {
public:
    void* Allocate(size_t auiSize, unsigned auiAlignment, bool abAligned);
    void Deallocate(void* apMemory, bool abAligned);
protected:
    static void UpdateInitState(char* apBuffer, unsigned* apFence);
public:
    static MemoryManager& GetSingleton();
};

extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
}

namespace BSCRC32 {
    void GenerateCRC(unsigned& arCRC, uint64_t auiData, unsigned auiSeed);
}

bool ReadJSONFile(const char* apFilename, Json::Value& arRoot);
int FormatTextBuffer(char* apBuffer, size_t auiSize, const char* apFormat, ...);
const char* GetBodyMorphName(int aiRegion);

extern "C" {
extern const char* sexName[];
extern const char str_Meshes_Actors_Character_CharacterAssets[], str_Name[], str_Scale[], str_y[], str_z[];
extern unsigned BSTScatterTableKernel_deadbeef_BoneBaseScales, BSTScatterTableKernel_deadbeef_BONE_MODIFIER_MIN_MAX;
void BSTScatterTableBase_Rehash_BoneBaseScales(void* apTable);
}

struct BoneBaseScales {
    struct Point3 {
        float x, y, z;
    };
    Point3 Scales[3];
};

template <class T>
struct StringMapEntry {
    StringMapEntry(const BSFixedString& arKey, T aValue, StringMapEntry* apNext) : Key(arKey), Value(aValue), pNext(apNext) {}

    BSFixedString Key;
    T Value;
    StringMapEntry* pNext;
};

template <class T>
struct StringTable {
    typedef StringMapEntry<T> Entry;

    const Entry* GetAt(const Entry* apTable, unsigned auiHash, const BSFixedString& arKey) const
    {
        const Entry* result = 0;
        if (apTable) {
            const Entry* entry = &apTable[auiHash & (uiSize - 1)];
            if (entry && entry->pNext) {
                do {
                    if (entry->Key.pData == arKey.pData) {
                        result = entry;
                        break;
                    }
                    entry = entry->pNext;
                } while (entry && entry != pTerminator);
            }
        }
        return result;
    }

    __forceinline bool Insert(Entry* apTable, unsigned auiHash, const BSFixedString& arKey, T aValue)
    {
        if (!apTable)
            return false;
        unsigned mask = uiSize - 1;
        Entry* entry = &apTable[auiHash & mask];
        if (!entry->pNext) {
            new (entry) Entry(arKey, aValue, pTerminator);
            --uiFree;
            return true;
        }
        Entry* current = entry;
        do {
            if (current->Key.pData == arKey.pData) {
                current->Value = aValue;
                return true;
            }
            current = current->pNext;
        } while (current != pTerminator);
        unsigned freeCount = uiFree;
        Entry* freeEntry = 0;
        if (!freeCount)
            return false;
        do {
            uiLastFree = (uiLastFree - 1) & mask;
            if (!apTable[uiLastFree].pNext)
                freeEntry = &apTable[uiLastFree];
        } while (!freeEntry);
        uiFree = freeCount - 1;

        unsigned hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)entry->Key.pData, 0);
        Entry* home = &apTable[hash & (uiSize - 1)];
        if (entry == home) {
            new (freeEntry) Entry(arKey, aValue, entry->pNext);
            entry->pNext = freeEntry;
        } else {
            while (home->pNext != entry)
                home = home->pNext;
            memcpy_s(freeEntry, sizeof(Entry), entry, sizeof(Entry));
            home->pNext = freeEntry;
            new (entry) Entry(arKey, aValue, pTerminator);
        }
        return true;
    }

    unsigned uiPad;
    unsigned uiSize;
    unsigned uiFree;
    unsigned uiLastFree;
    Entry* pTerminator;
    void* pAllocator;
    Entry* pTable;
};

template <class T, unsigned* SENTINEL>
struct StringMap : StringTable<T> {
    typedef StringTable<T> Table;

    static unsigned CalculateHash(const BSFixedString& arKey)
    {
        unsigned hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey.pData, 0);
        return hash;
    }

    StringMap()
    {
        this->uiSize = 0;
        this->uiFree = 0;
        this->uiLastFree = 0;
        this->pTerminator = reinterpret_cast<typename Table::Entry*>(SENTINEL);
        this->pTable = 0;
    }

    __forceinline bool GetAt(const BSFixedString& arKey, T& arValue) const
    {
        unsigned hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey.pData, 0);
        const typename Table::Entry* entry = Table::GetAt(this->pTable, hash, arKey);
        bool found = entry != 0;
        if (found)
            arValue = entry->Value;
        return found;
    }
    __forceinline void SetAt(const BSFixedString& arKey, T aValue)
    {
        unsigned hash = CalculateHash(arKey);
        while (!this->Insert(this->pTable, hash, arKey, aValue))
            BSTScatterTableBase_Rehash_BoneBaseScales(this);
    }
    bool Empty() const { return this->uiSize - this->uiFree == 0; }
};

struct HashMapHeader {
    uint64_t uiPad;
};

template <class T, unsigned* SENTINEL>
struct HashMap : HashMapHeader, StringMap<T, SENTINEL> {
};

class TESRace {
public:
    struct BodyMorphData {
        ~BodyMorphData();

        HashMap<BoneBaseScales*, &BSTScatterTableKernel_deadbeef_BoneBaseScales> BoneBaseScalesMap;
        HashMap<void*, &BSTScatterTableKernel_deadbeef_BONE_MODIFIER_MIN_MAX> BoneModifiersMap;
    };

    struct ClearMapFunctor {
        TESRace* pRace;
        SEX* peSex;
    };

    virtual void VirtualSlots00();
    virtual void VirtualSlots01();
    virtual void VirtualSlots02();
    virtual void VirtualSlots03();
    virtual void VirtualSlots04();
    virtual void VirtualSlots05();
    virtual void VirtualSlots06();
    virtual void VirtualSlots07();
    virtual void VirtualSlots08();
    virtual void VirtualSlots09();
    virtual void VirtualSlots10();
    virtual void VirtualSlots11();
    virtual void VirtualSlots12();
    virtual void VirtualSlots13();
    virtual void VirtualSlots14();
    virtual void VirtualSlots15();
    virtual void VirtualSlots16();
    virtual void VirtualSlots17();
    virtual void VirtualSlots18();
    virtual void VirtualSlots19();
    virtual void VirtualSlots20();
    virtual void VirtualSlots21();
    virtual void VirtualSlots22();
    virtual void VirtualSlots23();
    virtual void VirtualSlots24();
    virtual void VirtualSlots25();
    virtual void VirtualSlots26();
    virtual void VirtualSlots27();
    virtual void VirtualSlots28();
    virtual void VirtualSlots29();
    virtual void VirtualSlots30();
    virtual void VirtualSlots31();
    virtual void VirtualSlots32();
    virtual void VirtualSlots33();
    virtual void VirtualSlots34();
    virtual void VirtualSlots35();
    virtual void VirtualSlots36();
    virtual void VirtualSlots37();
    virtual void VirtualSlots38();
    virtual void VirtualSlots39();
    virtual void VirtualSlots40();
    virtual void VirtualSlots41();
    virtual void VirtualSlots42();
    virtual void VirtualSlots43();
    virtual void VirtualSlots44();
    virtual void VirtualSlots45();
    virtual void VirtualSlots46();
    virtual void VirtualSlots47();
    virtual void VirtualSlots48();
    virtual void VirtualSlots49();
    virtual void VirtualSlots50();
    virtual void VirtualSlots51();
    virtual void VirtualSlots52();
    virtual void VirtualSlots53();
    virtual void VirtualSlots54();
    virtual void VirtualSlots55();
    virtual void VirtualSlots56();
    virtual void VirtualSlots57();
    virtual const char* GetFormEditorID() const;

    void GetBodyMorphBoneBaseScalesFilename(SEX aeSex, int aeComponent, char* apBuffer, size_t auiBufferSize) const
    {
        FormatTextBuffer(apBuffer, auiBufferSize, str_Meshes_Actors_Character_CharacterAssets, GetFormEditorID(), sexName[aeSex], GetBodyMorphName(aeComponent));
    }
    bool ImportBodyMorphBoneBaseScales(SEX aeSex, bool aClearIfNotFound);

    unsigned char OtherFormData[0x6a0];
    BodyMorphData* pBodyMorphData[SexCount];
};

extern "C" void TESRace_lambda_310336ca_operator_call(TESRace::ClearMapFunctor* apFunctor);

// src: PC_PDB_2019 0x1406054f0
bool TESRace::ImportBodyMorphBoneBaseScales(SEX aeSex, bool aClearIfNotFound)
{
    char cfile[260];
    ClearMapFunctor fnClearMap = { this, &aeSex };
    bool bCleared = aClearIfNotFound;
    if (bCleared)
        TESRace_lambda_310336ca_operator_call(&fnClearMap);

    bool bImported = false;
    for (unsigned region = 0; region < 3; ++region) {
        GetBodyMorphBoneBaseScalesFilename(aeSex, region, cfile, sizeof(cfile));
        Json::Value kdata(Json::nullValue);
        if (ReadJSONFile(cfile, kdata)) {
            if (!bCleared) {
                TESRace_lambda_310336ca_operator_call(&fnClearMap);
                bCleared = true;
            }
            if (!pBodyMorphData[aeSex]) {
                void* memory = MemoryManager::GetSingleton().Allocate(sizeof(BodyMorphData), 0, false);
                pBodyMorphData[aeSex] = memory ? new (memory) BodyMorphData : 0;
            }
            for (unsigned bone = 0; bone < kdata.size(); ++bone) {
                const Json::Value& kentry = kdata[bone];
                BSFixedString cbone(kentry[str_Name].asCString());
                BoneBaseScales* pScales;
                if (!pBodyMorphData[aeSex]->BoneBaseScalesMap.GetAt(cbone, pScales)) {

                    pScales = static_cast<BoneBaseScales*>(MemoryManager::GetSingleton().Allocate(sizeof(BoneBaseScales), 0, false));
                    pBodyMorphData[aeSex]->BoneBaseScalesMap.SetAt(cbone, pScales);
                }
                const Json::Value& kscale = kentry[str_Scale];
                pScales->Scales[region].x = 1.0f;
                pScales->Scales[region].y = kscale[str_y].asFloat();
                pScales->Scales[region].z = kscale[str_z].asFloat();
            }
            bImported = true;
        } else {
            BodyMorphData* pData = pBodyMorphData[aeSex];
            if (pData && pData->BoneModifiersMap.Empty() && pData->BoneBaseScalesMap.Empty()) {
                pData->~BodyMorphData();
                MemoryManager::GetSingleton().Deallocate(pData, false);
                pBodyMorphData[aeSex] = 0;
            }
        }
    }
    return bImported;
}
}   // namespace ns_TESRace_ImportBodyMorphBoneBaseScales

// @f4 0x140605ad0  shared/tesforms/character/TESRace.cpp:4010
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_TESRace_ReadFacialBoneRegions {
#define BSTARRAY_SPECIAL_MEMBERS

namespace Json {
enum ValueType { nullValue };
// The 40-byte JsonCpp value.
class Value {
  unsigned __int64 value;
  unsigned typeAndFlags;
  void *comments;
  size_t start, limit;

public:
  explicit Value(ValueType type = nullValue);
  ~Value();
  unsigned size() const;
  Value &operator[](unsigned index);
  const Value &operator[](unsigned index) const;
  const Value &operator[](const char *key) const;
  bool isMember(const char *key) const;
  unsigned asUInt() const;
  const char *asCString() const;
  float asFloat() const;
};
} // namespace Json

extern bool ReadJSONFile(const char *apFilename, Json::Value &arkData);
extern int FormatTextBuffer(char *apDest, size_t auiSize, const char *apFormat, ...);
extern const char *GetFaceTintCategoryName(int aSlot);



namespace BSCRC32 {
void GenerateCRC(unsigned &aiCRC, unsigned __int64 auiData, unsigned aInitialValue);
}

class BGSHeadPart {
public:
  enum HeadPartType { HEAD_PART_TYPE_COUNT = 10 };
  static const char *QHeadPartTypeName(HeadPartType aeType);
};


template <class T> static inline T *AllocateObject() {
  return static_cast<T *>(MemoryManager::Instance().Allocate(sizeof(T), 0, false));
}

static inline void DeallocateObject(void *apObject) { MemoryManager::Instance().Deallocate(apObject, false); }

template <class T> struct ArrayIterator {
  T *pItem;
  ArrayIterator(T *apItem) : pItem(apItem) {}
  bool operator!=(const ArrayIterator &arOther) const { return pItem != arOther.pItem; }
  void operator++() { ++pItem; }
  T &operator*() const { return *pItem; }
};

template <class T> __forceinline T *ArrayBegin(BSTArray<T, BSTArrayHeapAllocator> &array) {
  return array.size == 0 ? 0 : static_cast<T *>(array.data);
}

template <class T> __forceinline T *ArrayEnd(BSTArray<T, BSTArrayHeapAllocator> &array) {
  return array.size == 0 ? 0 : static_cast<T *>(array.data) + array.size;
}

template <class T> __forceinline unsigned ArrayAdd(BSTArray<T, BSTArrayHeapAllocator> &array, const T &item) {
  unsigned uiCapacity = array.capacity;
  unsigned index = array.AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&array), uiCapacity,
                                          sizeof(T));
  if (index != 0xffffffff)
    new (&static_cast<T *>(array.data)[index]) T(item);
  return index;
}

namespace BGSCharacterMorph {
struct Transform {
  NiPoint3 Position;
  NiPoint3 Rotation;
  NiPoint3 Scale;
};

struct TransformMinMax {
  Transform Minima;
  Transform Maxima;
};

struct BoneEntry {
  BSFixedString key;
  TransformMinMax *value;
  BoneEntry *next;
};

// The scatter table of a BSTHashMap<BSFixedString, TransformMinMax *>.
struct BoneTable {
  void *traits;
  unsigned policy, capacity, freeCount, lastFree;
  BoneEntry *sentinel;
  void *allocator;
  BoneEntry *entries;

  __forceinline BoneEntry *FindEntry(const BSFixedString &key) const {
    unsigned hash;
    BSCRC32::GenerateCRC(hash, (unsigned __int64)key.pData, 0);
    BoneEntry *match = 0;
    if (entries) {
      BoneEntry *entry = &entries[hash & (capacity - 1)];
      if (entry && entry->next) {
        do {
          if (entry->key.pData == key.pData) {
            match = entry;
            break;
          }
          entry = entry->next;
        } while (entry && entry != sentinel);
      }
    }
    return match;
  }
  __forceinline bool Get(const BSFixedString &key, TransformMinMax *&out) const {
    BoneEntry *found = FindEntry(key);
    bool valid = found != 0;
    if (valid)
      out = found->value;
    return valid;
  }
};

class FacialBoneRegion {
public:
  void RemoveAllBones();
  void AddBone(const BSFixedString &arcBone);

  Transform DefaultTransform;                              // 0x00
  BGSLocalizedString Name;                                 // 0x28
  BSFixedString AssociatedMorphGroup;                      // 0x30
  int AssociatedTintGroup;                                 // 0x38
  int AssociatedHeadPartType;                              // 0x3c
  BoneTable BoneMinMaxMap;                                 // 0x40
  BSTArray<unsigned, BSTArrayHeapAllocator> MorphSliders;  // 0x70
  unsigned uiID;                                           // 0x88
};
} // namespace BGSCharacterMorph

struct MorphTable {
  void *traits;
  unsigned policy, capacity, freeCount, lastFree;
  void *sentinel;
  void *allocator;
  void *entries;
  bool Empty() const { return capacity - freeCount == 0; }
};

extern const char *sexName[];

class TESRace : public TESForm {
public:
  struct FaceRelatedData {
    FaceRelatedData();
    void *pTintingTemplate;
    void *pFaceDetailsTextureSetsA;
    void *pDefaultFaceDetailsTextureSet;
    void *pPresetNPCsA;
    void *pAvailableHairColorsA;
    void *pDefaultHairColor;
    void *pHeadPartsA;
    void *pMorphGroupsA;
    BSTArray<BGSCharacterMorph::FacialBoneRegion *, BSTArrayHeapAllocator> *pFacialBoneRegionsA;
    BGSCharacterMorph::FacialBoneRegion *pNeckFatFacialBoneRegion;
    NiPoint3 kNeckFatAdjustmentScales;
    BSFixedString WrinkleMapPath;
  };
  struct BodyMorphData {
    ~BodyMorphData();
    MorphTable BoneBaseScales;
    MorphTable BoneModifiers;
  };

  bool ReadFacialBoneRegions(SEX aeSex);
  BGSCharacterMorph::FacialBoneRegion *CreateFacialBoneRegion(SEX aeSex, unsigned auiID);

  __forceinline BGSCharacterMorph::FacialBoneRegion *GetFacialBoneRegion(unsigned auiID) {
    BGSCharacterMorph::FacialBoneRegion *pregion = 0;
    unsigned i = 0;
    FaceRelatedData **ppdata = pFaceRelatedData;
    for (; !pregion && i < SEX_COUNT; ++i, ++ppdata) {
      FaceRelatedData *pdata = *ppdata;
      if (pdata && pdata->pFacialBoneRegionsA) {
        BSTArray<BGSCharacterMorph::FacialBoneRegion *, BSTArrayHeapAllocator> *pregions = pdata->pFacialBoneRegionsA;
        ArrayIterator<BGSCharacterMorph::FacialBoneRegion *> it(ArrayBegin(*pregions));
        ArrayIterator<BGSCharacterMorph::FacialBoneRegion *> end(ArrayEnd(*pregions));
        for (; it != end; ++it) {
          if ((*it)->uiID == auiID)
            pregion = *it;
          if (pregion)
            break;
        }
      }
    }
    return pregion;
  }

  char raceData[0x698 - sizeof(TESForm)];
  FaceRelatedData *pFaceRelatedData[2];  // 0x698
  BodyMorphData *pBodyMorphData[2];      // 0x6a8
};

static __forceinline void ReadPoint(const Json::Value &arkPoint, NiPoint3 &arPoint) {
  arPoint.x = arkPoint["x"].asFloat();
  arPoint.y = arkPoint["y"].asFloat();
  arPoint.z = arkPoint["z"].asFloat();
}

static __forceinline void ReadTransform(const Json::Value &arkTransform, BGSCharacterMorph::Transform &arTransform) {
  ReadPoint(arkTransform["Position"], arTransform.Position);
  ReadPoint(arkTransform["Rotation"], arTransform.Rotation);
  ReadPoint(arkTransform["Scale"], arTransform.Scale);
}

// src: PC_PDB_2019 0x140605ad0
bool TESRace::ReadFacialBoneRegions(SEX aeSex) {
  bool bresult = false;
  char cfile[260];
  FormatTextBuffer(cfile, sizeof(cfile), "Meshes\\Actors\\Character\\CharacterAssets\\%sFacialBoneRegions%s.txt",
                   GetFormEditorID(), sexName[aeSex]);
  Json::Value kdata;
  if (ReadJSONFile(cfile, kdata)) {
    if (!pFaceRelatedData[aeSex])
      pFaceRelatedData[aeSex] = new (AllocateObject<FaceRelatedData>()) FaceRelatedData;
    if (!pFaceRelatedData[aeSex]->pFacialBoneRegionsA)
      pFaceRelatedData[aeSex]->pFacialBoneRegionsA =
          new (AllocateObject<BSTArray<BGSCharacterMorph::FacialBoneRegion *, BSTArrayHeapAllocator> >())
              BSTArray<BGSCharacterMorph::FacialBoneRegion *, BSTArrayHeapAllocator>;
    for (unsigned i = 0; i < kdata.size(); ++i) {
      const Json::Value &kregion = kdata[i];
      const Json::Value &kname = kregion["Name"];
      const Json::Value &kid = kregion["ID"];
      BGSCharacterMorph::FacialBoneRegion *pregion = GetFacialBoneRegion(kid.asUInt());
      if (pregion) {
        pregion->RemoveAllBones();
      } else {
        pregion = CreateFacialBoneRegion(aeSex, kid.asUInt());
        pregion->Name.SetString(kname.asCString());
      }
      const Json::Value &kbones = kregion["BonesA"];
      for (unsigned j = 0; j < kbones.size(); ++j) {
        BGSCharacterMorph::TransformMinMax *pminMax = 0;
        const Json::Value &kbone = kbones[j];
        BSFixedString cbone(kbone["Bone"].asCString());
        pregion->AddBone(cbone);
        pregion->BoneMinMaxMap.Get(cbone, pminMax);
        ReadTransform(kbone["Minima"], pminMax->Minima);
        ReadTransform(kbone["Maxima"], pminMax->Maxima);
      }
      ReadTransform(kregion["Defaults"], pregion->DefaultTransform);
      if (kregion.isMember("AssociatedMorphGroup"))
        pregion->AssociatedMorphGroup = kregion["AssociatedMorphGroup"].asCString();
      if (kregion.isMember("AssociatedTintGroup")) {
        const char *pgroup = kregion["AssociatedTintGroup"].asCString();
        for (unsigned k = 0; k < 26; ++k) {
          if (_stricmp(pgroup, GetFaceTintCategoryName(k)) == 0) {
            pregion->AssociatedTintGroup = k;
            break;
          }
        }
      }
      if (kregion.isMember("AssociatedHeadPartType")) {
        const char *ptype = kregion["AssociatedHeadPartType"].asCString();
        for (unsigned k = 0; k < BGSHeadPart::HEAD_PART_TYPE_COUNT; ++k) {
          if (_stricmp(ptype, BGSHeadPart::QHeadPartTypeName(static_cast<BGSHeadPart::HeadPartType>(k))) == 0) {
            pregion->AssociatedHeadPartType = k;
            break;
          }
        }
      }
      if (kregion.isMember("AssociatedMorphSliders")) {
        const Json::Value &ksliders = kregion["AssociatedMorphSliders"];
        for (unsigned k = 0; k < ksliders.size(); ++k) {
          unsigned uislider = ksliders[k].asUInt();
          ArrayAdd(pregion->MorphSliders, uislider);
        }
      }
      if (kregion.isMember("IsNeckRegion"))
        pFaceRelatedData[aeSex]->pNeckFatFacialBoneRegion = pregion;
    }
    bresult = true;
  } else {
    BodyMorphData *pdata = pBodyMorphData[aeSex];
    if (pdata && pdata->BoneModifiers.Empty() && pdata->BoneBaseScales.Empty()) {
      pdata->~BodyMorphData();
      DeallocateObject(pdata);
      pBodyMorphData[aeSex] = 0;
    }
  }
  return bresult;
}
}   // namespace ns_TESRace_ReadFacialBoneRegions
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140606ba0  shared/tesforms/character/TESRace.cpp:2371
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_TESRace_CalculateMeleeAttackTime {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

// Average melee attack length for a race holding a weapon, from the attack animations the race can play.




class BGSAttackData : public NiRefObject {
public:
    BSFixedString strEventName;   // 0x10
    uint32_t uiPad18;
    float fDamageMult;            // 0x1c
    float fAttackChance;          // 0x20
    float fAttackSpeedMult;       // 0x24
    uint32_t uiFlags;             // 0x28
};

class BGSAttackDataMap : public NiRefObject {
public:
    bool FindAttackData(const BSFixedString& arEventName, NiPointer<BGSAttackData>& arspAttackData) const;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() {}
    ~BSTArray()
    {
        if (data) {
            T* pItems = static_cast<T*>(data);
            uint32_t uiSize = size;
            for (uint32_t i = 0; i < uiSize; ++i)
                pItems[i].~T();
            Allocator::Deallocate();
            size = 0;
        }
    }
    template <class U>
    void Add(const U& arItem)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        uint32_t uiIndex = AddUninitialized(functor, capacity, sizeof(T));
        if (uiIndex != (uint32_t)-1)
            new (&static_cast<T*>(data)[uiIndex]) T(arItem);
    }
    uint32_t GetSize() const { return size; }
    T& operator[](uint32_t i) { return static_cast<T*>(data)[i]; }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
};

namespace AnimationClipDataSingleton {
    struct ClipInfo {
        uint8_t unk00[0x30];
        float fDuration;
    };
    class AnimationClipData {
    public:
        bool GetEventTime(const BSFixedString& arEventName, float& arfTime) const;
        void* pUnk00;
        ClipInfo* pClipInfo;
        void* pUnk10;
    };
}

namespace InteractionUtils {
    struct InteractionCombatData {
        AnimationClipDataSingleton::AnimationClipData ClipData;
        BSFixedString strAttackEvent;
        void* pUnk20;
    };
}


class TESRace;

namespace InteractionUtils {
    bool CollectCombatData(const TESRace& arRace, SEX aeSex, const IKeywordFormBase* apKeywordForm,
                           const BSScrapArray<const IKeywordFormBase*>& arEquipment,
                           BSScrapArray<InteractionCombatData>& arCombatData);
}

class TESRaceBase_ {
public:
    virtual ~TESRaceBase_();
    uint8_t unk08[0x70];
};

class BGSKeywordForm_ {
public:
    virtual ~BGSKeywordForm_();
};


class BGSAttackDataForm {
public:
    virtual ~BGSAttackDataForm();
    NiPointer<BGSAttackDataMap> spAttackDataMap;
};

class TESObjectWEAPBase_ {
public:
    virtual ~TESObjectWEAPBase_();
    uint8_t unk08[0x148];
};

class TESObjectWEAP : public TESObjectWEAPBase_, public BGSKeywordForm {
};

class TESRace : public TESRaceBase_, public BGSKeywordForm, public BGSAttackDataForm {
public:
    float CalculateMeleeAttackTime(const TESObjectWEAP* apWeapon) const;
};

extern BSFixedString FixedStrings_strAttackWinStart;
extern float real_bf800000;

// src: PC_PDB_2019 0x140606ba0
float TESRace::CalculateMeleeAttackTime(const TESObjectWEAP* apWeapon) const
{
    float fTotal = 0.0f;
    BSScrapArray<const IKeywordFormBase*> equipmentArray;
    equipmentArray.Add(apWeapon);

    BSScrapArray<InteractionUtils::InteractionCombatData> attackArray;
    InteractionUtils::CollectCombatData(*this, SEX_MALE, this, equipmentArray, attackArray);

    uint32_t uiCount = 0;
    for (uint32_t i = 0; i < attackArray.GetSize(); ++i) {
        InteractionUtils::InteractionCombatData& rData = attackArray[i];
        NiPointer<BGSAttackData> spattackData;
        if (spAttackDataMap->FindAttackData(rData.strAttackEvent, spattackData)
            && !(0.0f >= spattackData->fDamageMult)
            && !(static_cast<uint8_t>(spattackData->uiFlags >> 2) & 1)
            && !(static_cast<uint8_t>(spattackData->uiFlags >> 1) & 1)) {
            float fattackLength = rData.ClipData.pClipInfo->fDuration;
            rData.ClipData.GetEventTime(FixedStrings_strAttackWinStart, fattackLength);
            fTotal += fattackLength;
            ++uiCount;
        }
    }

    if (uiCount)
        return fTotal / uiCount;
    return real_bf800000;
}
}   // namespace ns_TESRace_CalculateMeleeAttackTime
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140609120  bscore/BSTObjectArena.h:195
// Appends a BSFixedString built from a C string to an owner's string array and returns the new element's index.


struct FixedStringArrayOwner
{
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    BSTArrayHeapAllocator stringsAllocator;
    BSTArrayBase strings;
};

void* BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_32_Reserve(FixedStringArrayOwner* a_owner);

int BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_32_Add_char(FixedStringArrayOwner* a_owner, const char* a_string)
{
    void* slot = BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_32_Reserve(a_owner);
    new (slot) BSFixedString(a_string);
    return a_owner->strings.size - 1;
}

// @f4 0x14060c2a0  shared/formcomponents/TESForm.h:231
namespace ns_ConcreteObjectFormFactory_TESRace_17_50_5_ctor {
// The constructor of ConcreteObjectFormFactory<TESRace, 17, 50, 5>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 17 (0x11); then it sets its own vtable.  src: RTTI (the vtables it stores)

class TESRace;  // src: RTTI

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

template ConcreteObjectFormFactory<TESRace, 17, 50, 5>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace ns_ConcreteObjectFormFactory_TESRace_17_50_5_ctor

// @f4 0x14060d390
namespace ns_ConcreteObjectFormFactory_TESRace_17_50_5_dtor {
// The destructor of ConcreteFormFactory<TESRace, 17>: clears the factory slot of form type 17 (0x11), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class TESRace;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    void ConcreteObjectFormFactory_TESRace_17_50_5_dtor();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::ConcreteObjectFormFactory_TESRace_17_50_5_dtor()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<TESRace, 17>::ConcreteObjectFormFactory_TESRace_17_50_5_dtor();
}   // namespace ns_ConcreteObjectFormFactory_TESRace_17_50_5_dtor

// @f4 0x1429d7c80  shared/tesforms/character/TESRace.cpp:142
namespace ns_init_fDefaultActionPoints {
// src: PC_PDB_2019 0x1429d7c80: fDefaultActionPoints. One definition, two functions: its dynamic initializer 0x1429d7c80 and its atexit
// destructor 0x142b6f5b0.
SettingT<GameSettingCollection> fDefaultActionPoints("fDefaultActionPoints", 50.0f);
}   // namespace ns_init_fDefaultActionPoints

// @f4 0x1429d7cf0  shared/tesforms/character/TESRace.cpp:141
namespace ns_init_fDefaultHealth {
// src: PC_PDB_2019 0x1429d7cf0: fDefaultHealth. One definition, two functions: its dynamic initializer 0x1429d7cf0 and its atexit
// destructor 0x142b6f5f0.
SettingT<GameSettingCollection> fDefaultHealth("fDefaultHealth", 50.0f);
}   // namespace ns_init_fDefaultHealth

// @f4 0x1429d7d60  shared/tesforms/character/TESRace.cpp:144
namespace ns_init_fDefaultMass {
// src: PC_PDB_2019 0x1429d7d60: fDefaultMass. One definition, two functions: its dynamic initializer 0x1429d7d60 and its atexit
// destructor 0x142b6f630.
SettingT<GameSettingCollection> fDefaultMass("fDefaultMass", 1.0f);
}   // namespace ns_init_fDefaultMass

// @f4 0x1429d7dd0  shared/tesforms/character/TESRace.cpp:143
namespace ns_init_fDefaultStamina {
// src: PC_PDB_2019 0x1429d7dd0: fDefaultStamina. One definition, two functions: its dynamic initializer 0x1429d7dd0 and its atexit
// destructor 0x142b6f670.
SettingT<GameSettingCollection> fDefaultStamina("fDefaultStamina", 50.0f);
}   // namespace ns_init_fDefaultStamina

// @f4 0x142b6f5b0
namespace ns_atexit_fDefaultActionPoints {
// src: PC_PDB_2019 0x1429d7c80: fDefaultActionPoints. One definition, two functions: its dynamic initializer 0x1429d7c80 and its atexit
// destructor 0x142b6f5b0.
SettingT<GameSettingCollection> fDefaultActionPoints("fDefaultActionPoints", 50.0f);
}   // namespace ns_atexit_fDefaultActionPoints

// @f4 0x142b6f5f0
namespace ns_atexit_fDefaultHealth {
// src: PC_PDB_2019 0x1429d7cf0: fDefaultHealth. One definition, two functions: its dynamic initializer 0x1429d7cf0 and its atexit
// destructor 0x142b6f5f0.
SettingT<GameSettingCollection> fDefaultHealth("fDefaultHealth", 50.0f);
}   // namespace ns_atexit_fDefaultHealth

// @f4 0x142b6f630
namespace ns_atexit_fDefaultMass {
// src: PC_PDB_2019 0x1429d7d60: fDefaultMass. One definition, two functions: its dynamic initializer 0x1429d7d60 and its atexit
// destructor 0x142b6f630.
SettingT<GameSettingCollection> fDefaultMass("fDefaultMass", 1.0f);
}   // namespace ns_atexit_fDefaultMass

// @f4 0x142b6f670
// src: PC_PDB_2019 0x1429d7dd0: fDefaultStamina. One definition, two functions: its dynamic initializer 0x1429d7dd0 and its atexit
// destructor 0x142b6f670.
SettingT<GameSettingCollection> fDefaultStamina("fDefaultStamina", 50.0f);

// @f4 0x142b6f6b0
namespace ns_atexit_sRaceFactory {
// Destroys the global ConcreteFormFactory<TESRace, 17>: clears the factory slot of form type 17 (0x11), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class TESRace;  // src: RTTI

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

// The global factory for TESRace (form type 17).
extern ConcreteFormFactory<TESRace, 17> sRaceFactory;

// Destroys the global factory at shutdown.
void atexit_sRaceFactory()
{
    sRaceFactory.ConcreteFormFactory<TESRace, 17>::~ConcreteFormFactory();
}
}   // namespace ns_atexit_sRaceFactory
