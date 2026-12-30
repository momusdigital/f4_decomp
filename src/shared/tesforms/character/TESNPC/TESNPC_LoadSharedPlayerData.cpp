#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "TESForm.h"
#include <new>
#include "SEX.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "types/BGSColorForm.h"

// The engine routes every heap allocation through its memory manager.
inline void* operator new(size_t uiSize) { return MemoryManager::Instance().Allocate(uiSize, 0, false); }
inline void* operator new[](size_t uiSize) { return MemoryManager::Instance().Allocate(uiSize, 0, false); }
inline void operator delete(void* pMemory) { MemoryManager::Instance().Deallocate(pMemory, false); }
inline void operator delete[](void* pMemory) { MemoryManager::Instance().Deallocate(pMemory, false); }

extern uint32_t BSTScatterTableKernel_deadbeef_Transform;
extern uint32_t BSTScatterTableKernel_deadbeef_uint_float;


namespace BSCRC32
{
    void GenerateCRC(unsigned int& auiCRC, unsigned int auiValue, unsigned int auiSeed);
}

namespace BSStreamer
{
    // Stand-in: the streamer over a scrap buffer (0x20 bytes).
    class ScrapStreamer
    {
    public:
        // Q14: the byte-wise typed read of the streamer; the one-based count places the unrolled store offsets
        template <class T>
        void Read(T& arValue) const
        {
            char* pDest = reinterpret_cast<char*>(&arValue);
            for (unsigned int i = 1; i <= sizeof(T); ++i)
            {
                pDest[i - 1] = *pCursor;
                ++pCursor;
            }
        }

        uint64_t unk00;
        uint64_t unk08;
        mutable const char* pCursor;
        uint64_t unk18;
    };

    // Stand-in: the form streamer (0x58 bytes).
    class BGSFormStreamer
    {
    public:
        void ReadForm(TESForm*& arpForm) const;

        // Q14: typed form read through a temporary
        template <class T>
        void ReadFormT(T*& arpForm) const
        {
            TESForm* pForm = 0;
            ReadForm(pForm);
            arpForm = static_cast<T*>(pForm);
        }

        ScrapStreamer Streamer;
        uint64_t unk20;
        uint64_t unk28;
        uint64_t unk30;
        uint64_t unk38;
        uint64_t unk40;
        uint64_t unk48;
        bool bMissingFiles;
    };
}

class BGSTextureSet : public TESForm {};
class BGSHeadPart : public TESForm {};

namespace BGSCharacterMorph
{
    struct Transform
    {
        Transform() : Position(NiPoint3::ZERO), Rotation(NiPoint3::ZERO), Scale(NiPoint3::ZERO) {}
        void LoadFrom(const BSStreamer::ScrapStreamer& arStreamer);

        NiPoint3 Position;
        NiPoint3 Rotation;
        NiPoint3 Scale;
    };
}

namespace BGSCharacterTint
{
    class Entry;
    namespace Template
    {
        class Groups;
    }
}

template <class T, class TAllocator>
class BSTArray : public TAllocator, public BSTArrayBase
{
public:
    BSTArray() {}
    ~BSTArray() { Clear(true); }

    void Clear(bool abFreeMemory)
    {
        if (this->data)
        {
            if (abFreeMemory)
                this->Deallocate();
            size = 0;
        }
    }

    void Add(const T& arItem)
    {
        unsigned int uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<TAllocator>(this), this->capacity, sizeof(T));
        if (uiIndex != 0xFFFFFFFF)
            new (&static_cast<T*>(this->data)[uiIndex]) T(arItem);
    }
};

namespace BGSCharacterTint
{
    class Entries
    {
    public:
        // Q14: the constructor resets the array it owns
        Entries()
        {
            EntriesA.Clear(false);
            EntriesA.size = 0;
        }
        void LoadFromBuffer(const Template::Groups* apGroups, const BSStreamer::ScrapStreamer& arStreamer, unsigned int auiCount);

        BSTArray<Entry*, BSTArrayHeapAllocator> EntriesA;
    };
}

template <class Key> struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& arKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, arKey, 0);
        return uiHash;
    }
};
template <class Key, class Value, class Storage> struct BSTScatterTableEntry
{
    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};
template <class Key, class Value, class Storage, class Hash, class Allocator, unsigned int N> struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
};

// Q14: the sentinel entry of each table instance
template <class Traits> void* ScatterTableSentinel();
template <> inline void* ScatterTableSentinel<BSTScatterTableTraits<unsigned int, float, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, float, BSTScatterTableDefaultKVStorage> >, 8> >() { return &BSTScatterTableKernel_deadbeef_uint_float; }
template <> inline void* ScatterTableSentinel<BSTScatterTableTraits<unsigned int, BGSCharacterMorph::Transform, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSCharacterMorph::Transform, BSTScatterTableDefaultKVStorage> >, 8> >() { return &BSTScatterTableKernel_deadbeef_Transform; }

template <class Traits>
class BSTScatterTableKernel
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    struct NoOpPreviousValueFunctor {};

    BSTScatterTableKernel() : uiSize(0), uiFree(0), uiLastFree(0), pSentinel(static_cast<entry_type*>(ScatterTableSentinel<Traits>())), pEntries(0) {}

    static void NoOpFunctor(const key_type& arKey, const value_type& arValue);
    template <class Functor>
    bool SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& arKey, const value_type& arValue, Functor& arFunctor);

    // Q14: clearing takes the per-entry release functor, the out-of-line NoOpFunctor by default
    typedef void (*ClearFunctor)(const key_type&, const value_type&);

    void Clear(ClearFunctor afnFunctor = NoOpFunctor)
    {
        if (pEntries)
        {
            entry_type* pEntry = pEntries;
            unsigned int uiCount = uiSize;
            while (uiCount)
            {
                --uiCount;
                if (pEntry->pNext)
                {
                    afnFunctor(pEntry->key, pEntry->value);
                    pEntry->pNext = 0;
                }
                ++pEntry;
            }
        }
        else
        {
            uiSize = 0;
        }
        uiFree = uiSize;
        uiLastFree = uiSize;
    }

    unsigned int unk00;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    entry_type* pSentinel;
    uint64_t unk18;
    entry_type* pEntries;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>
{
public:
    void Insert(const typename Traits::key_type& arKey, const typename Traits::value_type& arValue)
    {
        const unsigned int uiHash = BSTScatterTableDefaultHashPolicy<typename Traits::key_type>()(arKey);
        typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor kFunctor;
        while (!this->SetAt(this->pEntries, uiHash, arKey, arValue, kFunctor))
            Rehash();
    }

protected:
    ~BSTScatterTableBase();

private:
    void Rehash();
};

template <class Key, class Value>
struct BSTDefaultScatterTable
{
    typedef BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<Key>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> > type;
};

// Stand-in: the leading member block of a hash map.
struct BSTHashMapHeader
{
    uint64_t unk00;
};

template <class Key, class Value, template <class, class> class Table>
class BSTHashMap : public BSTHashMapHeader, public Table<Key, Value>::type
{
};

// Stand-in: the race's per-sex face data.
struct FaceRelatedData
{
    const BGSCharacterTint::Template::Groups* pTintingTemplate;
};

// Stand-in: TESRace up to its face data.
class TESRace : public TESForm
{
public:
    uint64_t unk020, unk028, unk030, unk038, unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078, unk080, unk088, unk090, unk098, unk0a0, unk0a8, unk0b0, unk0b8, unk0c0, unk0c8, unk0d0, unk0d8, unk0e0, unk0e8, unk0f0, unk0f8, unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138, unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178, unk180, unk188, unk190, unk198, unk1a0, unk1a8, unk1b0, unk1b8, unk1c0, unk1c8, unk1d0, unk1d8, unk1e0, unk1e8, unk1f0, unk1f8, unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238, unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278, unk280, unk288, unk290, unk298, unk2a0, unk2a8, unk2b0, unk2b8, unk2c0, unk2c8, unk2d0, unk2d8, unk2e0, unk2e8, unk2f0, unk2f8, unk300, unk308, unk310, unk318, unk320, unk328, unk330, unk338, unk340, unk348, unk350, unk358, unk360, unk368, unk370, unk378, unk380, unk388, unk390, unk398, unk3a0, unk3a8, unk3b0, unk3b8, unk3c0, unk3c8, unk3d0, unk3d8, unk3e0, unk3e8, unk3f0, unk3f8, unk400, unk408, unk410, unk418, unk420, unk428, unk430, unk438, unk440, unk448, unk450, unk458, unk460, unk468, unk470, unk478, unk480, unk488, unk490, unk498, unk4a0, unk4a8, unk4b0, unk4b8, unk4c0, unk4c8, unk4d0, unk4d8, unk4e0, unk4e8, unk4f0, unk4f8, unk500, unk508, unk510, unk518, unk520, unk528, unk530, unk538, unk540, unk548, unk550, unk558, unk560, unk568, unk570, unk578, unk580, unk588, unk590, unk598, unk5a0, unk5a8, unk5b0, unk5b8, unk5c0, unk5c8, unk5d0, unk5d8, unk5e0, unk5e8, unk5f0, unk5f8, unk600, unk608, unk610, unk618, unk620, unk628, unk630, unk638, unk640, unk648, unk650, unk658, unk660, unk668, unk670, unk678, unk680, unk688, unk690;
    FaceRelatedData* pFaceRelatedData[SEX_COUNT];

    // Q14: stand-in accessor for the tint template of one sex
    const BGSCharacterTint::Template::Groups* GetTintingTemplate(SEX eSex) const
    {
        const FaceRelatedData* pFaceData = pFaceRelatedData[eSex];
        return pFaceData ? pFaceData->pTintingTemplate : 0;
    }
};

// Stand-in: the actor base data component.
class TESActorBaseData
{
public:
    void SetFlag(unsigned int auiFlag, bool abValue, bool abChange);

    uint64_t unk00;
};

// Stand-in: TESNPC with the PDB's field offsets for the members used here.
class TESNPC : public TESForm
{
public:
    struct HeadRelatedData
    {
        HeadRelatedData() : pHairColor(0), unk08(0), pFaceDetails(0) {}

        BGSColorForm* pHairColor;
        uint64_t unk08;
        BGSTextureSet* pFaceDetails;
    };

    SEX GetSex();
    void ClearHeadParts();
    void LoadSharedPlayerData(const BSStreamer::BGSFormStreamer& arStreamer);

    uint64_t unk020, unk028, unk030, unk038, unk040, unk048, unk050, unk058, unk060;
    TESActorBaseData kActorBaseData;                                                       // 068
    uint64_t unk070, unk078, unk080, unk088, unk090, unk098, unk0a0, unk0a8, unk0b0, unk0b8, unk0c0, unk0c8, unk0d0, unk0d8, unk0e0, unk0e8, unk0f0, unk0f8, unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138, unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178, unk180, unk188, unk190, unk198, unk1a0, unk1a8, unk1b0;
    TESRace* pFormRace;                                                                    // 1b8
    uint64_t unk1c0, unk1c8, unk1d0, unk1d8, unk1e0, unk1e8, unk1f0, unk1f8, unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238, unk240;
    HeadRelatedData* pHeadRelatedData;                                                     // 248
    uint64_t unk250, unk258, unk260, unk268, unk270;
    NiPoint3 MorphWeight;                                                                  // 278
    float fHeight;                                                                         // 284
    float fHeightMax;                                                                      // 288
    uint32_t unk28c;
    uint64_t unk290, unk298, unk2a0, unk2a8, unk2b0, unk2b8, unk2c0, unk2c8;
    BGSHeadPart** pHeadPartsA;                                                             // 2d0
    BSTArray<float, BSTArrayHeapAllocator>* pMorphRegionSliderValuesA;                     // 2d8
    BSTHashMap<unsigned int, BGSCharacterMorph::Transform, BSTDefaultScatterTable>* pFacialBoneRegionSliderValues;   // 2e0
    unsigned char uiNumHeadParts;                                                          // 2e8
    unsigned char ucSoundLevel;
    unsigned char uiBodyTintColorR;
    unsigned char uiBodyTintColorG;
    unsigned char uiBodyTintColorB;
    unsigned char uiBodyTintColorA;
    uint16_t unk2ee;
    uint64_t pRelationshipA;                                                               // 2f0
    BSTHashMap<unsigned int, float, BSTDefaultScatterTable>* pMorphSliderValues;           // 2f8
    BGSCharacterTint::Entries* pTintingData;                                               // 300
};

void BSTScatterTableKernel_NoOpFunctor_uint_float(const unsigned int& arKey, const float& arValue);

// src: PC_PDB_2019 0x1405bd020
void TESNPC::LoadSharedPlayerData(const BSStreamer::BGSFormStreamer& arStreamer)
{
    bool bFlag;
    arStreamer.Streamer.Read(bFlag);
    kActorBaseData.SetFlag(1, bFlag, true);
    AddChange(0x1000000);

    bool bHasHeadData;
    arStreamer.Streamer.Read(bHasHeadData);
    if (bHasHeadData)
    {
        if (!pHeadRelatedData)
            pHeadRelatedData = new HeadRelatedData;
        arStreamer.ReadFormT(pHeadRelatedData->pHairColor);
        unsigned int uibodyTint = 0;
        arStreamer.Streamer.Read(uibodyTint);
        uiBodyTintColorR = static_cast<unsigned char>(uibodyTint);
        uiBodyTintColorG = static_cast<unsigned char>(uibodyTint >> 8);
        uiBodyTintColorB = static_cast<unsigned char>(uibodyTint >> 16);
        uiBodyTintColorA = static_cast<unsigned char>(uibodyTint >> 24);
        arStreamer.ReadFormT(pHeadRelatedData->pFaceDetails);
    }

    ClearHeadParts();
    arStreamer.Streamer.Read(uiNumHeadParts);
    pHeadPartsA = new BGSHeadPart*[uiNumHeadParts];
    for (unsigned int i = 0; i < uiNumHeadParts; ++i)
        arStreamer.ReadFormT(pHeadPartsA[i]);

    bool bHasSliders;
    arStreamer.Streamer.Read(bHasSliders);
    if (bHasSliders)
    {
        if (pMorphSliderValues)
            // Q14: the game calls its folded copy of the no-op release functor here
            pMorphSliderValues->Clear(BSTScatterTableKernel_NoOpFunctor_uint_float);
        else
            pMorphSliderValues = new BSTHashMap<unsigned int, float, BSTDefaultScatterTable>;
        unsigned int uisliderCount = 0;
        arStreamer.Streamer.Read(uisliderCount);
        for (unsigned int i = 0; i < uisliderCount; ++i)
        {
            unsigned int uiid = 0;
            float fvalue = 0.0f;
            arStreamer.Streamer.Read(uiid);
            arStreamer.Streamer.Read(fvalue);
            pMorphSliderValues->Insert(uiid, fvalue);
        }
    }

    unsigned int uifacialBoneRegionDataCount = 0;
    arStreamer.Streamer.Read(uifacialBoneRegionDataCount);
    if (uifacialBoneRegionDataCount)
    {
        if (!pFacialBoneRegionSliderValues)
            pFacialBoneRegionSliderValues = new BSTHashMap<unsigned int, BGSCharacterMorph::Transform, BSTDefaultScatterTable>;
        else
            pFacialBoneRegionSliderValues->Clear();
        for (unsigned int i = 0; i < uifacialBoneRegionDataCount; ++i)
        {
            unsigned int uiid = 0;
            arStreamer.Streamer.Read(uiid);
            BGSCharacterMorph::Transform ktransform;
            ktransform.LoadFrom(arStreamer.Streamer);
            pFacialBoneRegionSliderValues->Insert(uiid, ktransform);
        }
    }
    else
    {
        delete pFacialBoneRegionSliderValues;
        pFacialBoneRegionSliderValues = 0;
    }

    unsigned int numEntries = 0;
    arStreamer.Streamer.Read(numEntries);
    if (numEntries)
    {
        // Q14: the race is read before the sex
        TESRace* pRace = pFormRace;
        const BGSCharacterTint::Template::Groups* pGroups = pRace->GetTintingTemplate(GetSex());
        if (!pTintingData)
            pTintingData = new BGSCharacterTint::Entries;
        pTintingData->LoadFromBuffer(pGroups, arStreamer.Streamer, numEntries);
    }
    AddChange(0x800);

    unsigned int uinumScales = 0;
    arStreamer.Streamer.Read(uinumScales);
    if (uinumScales)
    {
        if (!pMorphRegionSliderValuesA)
            pMorphRegionSliderValuesA = new BSTArray<float, BSTArrayHeapAllocator>;
        else
            pMorphRegionSliderValuesA->Clear(true);
        for (unsigned int i = 0; i < uinumScales; ++i)
        {
            float fvalue = 0.0f;
            arStreamer.Streamer.Read(fvalue);
            pMorphRegionSliderValuesA->Add(fvalue);
        }
    }
    else
    {
        delete pMorphRegionSliderValuesA;
        pMorphRegionSliderValuesA = 0;
    }

    arStreamer.Streamer.Read(MorphWeight);
}
