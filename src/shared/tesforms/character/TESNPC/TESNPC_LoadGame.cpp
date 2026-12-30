#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "BaseFormComponent.h"
#include <new>
#include "SEX.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "types/BGSAttackDataMap.h"

class TESNPC;
class TESRace;
class BGSColorForm;
class BGSTextureSet;
class BGSLoadFormBuffer;
class TESFileArray;
class TESForm : public BaseFormComponent
{
public:
    virtual ~TESForm();
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
    static TESForm* GetFormByNumericID(unsigned int auiFormID);

    TESFileArray* pSourceFiles;                 // 0x08
    uint32_t iFormFlags;                // 0x10
    uint32_t iFormID;                   // 0x14
    uint16_t sInGameFormFlags;          // 0x18
    unsigned char cFormType;            // 0x1A
};
class TESClass : public TESForm {};
class BGSHeadPart : public TESForm {};
class BGSOutfit : public TESForm {};

namespace BSCRC32 { void GenerateCRC(uint32_t& arHash, uint32_t auiValue, uint32_t auiSeed); }

enum EngineHeap { ENGINE_HEAP };
inline void* operator new[](size_t aSize, EngineHeap) { return MemoryManager::Instance().Allocate(aSize, 0, false); }

// Walks an array; begin and end are null for an empty one.
template <class T> class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apItem) : p(apItem) {}
    T& operator*() const { return *p; }
    BSTArrayIterator& operator++() { ++p; return *this; }
    bool operator!=(const BSTArrayIterator& arOther) const { return p != arOther.p; }
    T* p;
};
template <class T, class TAllocator>
class BSTArray : public TAllocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;
    BSTArray() {}
    explicit BSTArray(uint32_t auiReserve)
    {
        InitialReserve(BSTArrayAllocatorFunctor<TAllocator>(this), auiReserve, sizeof(T));
    }
    ~BSTArray() { Free(); }
    static void* operator new(size_t aSize) { return MemoryManager::Instance().Allocate(aSize, 0, false); }
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    T* Buffer() const { return static_cast<T*>(this->data); }
    iterator begin() const { return iterator(size == 0 ? 0 : Buffer()); }
    iterator end() const { return iterator(size == 0 ? 0 : Buffer() + size); }
    T& operator[](uint32_t auiIndex) { return Buffer()[auiIndex]; }
    void Free()
    {
        if (this->data)
        {
            this->Deallocate();
            size = 0;
        }
    }
    void Clear()
    {
        if (this->data)
        {
            for (uint32_t i = 0; i < size; ++i)
                Buffer()[i].~T();
            size = 0;
        }
    }
    bool Reserve(uint32_t auiCount)
    {
        if (auiCount <= this->capacity)
            return true;
        return this->capacity == 0 ? this->Allocate(auiCount, sizeof(T))
                                   : this->Reallocate(auiCount, size, 0, 0, sizeof(T));
    }
    void SetSize(uint32_t auiCount)
    {
        if (auiCount == 0 || auiCount == size || Reserve(auiCount))
            size = auiCount;
    }
    void Add(const T& arItem)
    {
        uint32_t index = AddUninitialized(BSTArrayAllocatorFunctor<TAllocator>(this), this->capacity, sizeof(T));
        if (index != 0xFFFFFFFF)
            new (&Buffer()[index]) T(arItem);
    }
    uint32_t Find(const T& arItem) const
    {
        uint32_t found = 0xFFFFFFFF;
        uint32_t count = size;
        for (uint32_t i = 0; i < count && found == 0xFFFFFFFF; ++i)
            if (Buffer()[i] == arItem)
                found = i;
        return found;
    }
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount)
    {
        uint32_t tail = size - auiIndex - auiCount;
        uint32_t move = tail < auiCount ? tail : auiCount;
        MoveItems(this->data, auiIndex, size - move, move, sizeof(T));
        size -= auiCount;
    }
    iterator Erase(iterator aIt)
    {
        uint32_t index = static_cast<uint32_t>(aIt.p - Buffer());
        if (size == 1)
        {
            if (this->data)
                size = 0;
        }
        else
        {
            MoveItems(this->data, index, index + 1, size - index - 1, sizeof(T));
            --size;
        }
        return iterator(size == 0 ? 0 : Buffer() + index);
    }
};

// The load buffer: the raw reader, and the change form's header behind it.
class BGSLoadGameBuffer
{
public:
    virtual ~BGSLoadGameBuffer();
    virtual unsigned char QVersion() const;
    bool LoadFormID(uint32_t& aruiFormID);
    uint32_t LoadVariableSizedValue();
    void LoadDataEndian(void* apData, uint32_t auiSize, uint32_t auiElementSize);
    template <class T> bool LoadFormID(T*& arpForm);
    template <class T> void LoadData(T& arValue) { LoadDataEndian(&arValue, sizeof(T), __alignof(T)); }
    template <class T> __forceinline bool LoadForm(T*& arpForm)
    {
        uint32_t uiid = 0;
        bool bresult = LoadFormID(uiid);
        arpForm = dynamic_cast<T*>(TESForm::GetFormByNumericID(uiid));
        return bresult;
    }

    unsigned char bufferData[0x20];     // 0x08
};
class BGSLoadFormData
{
public:
    unsigned char headerData[0x18];     // 0x00
    uint32_t uiChangeFlags;             // 0x18
    uint32_t uiOldChangeFlags;          // 0x1C
    uint16_t usFlags;                   // 0x20
    bool QChangeFlag(uint32_t auiBit) const { return (uiChangeFlags & (1u << auiBit)) != 0; }
    bool QFlag(uint32_t auiBit) const { return (usFlags & (1u << auiBit)) != 0; }
};
class BGSLoadFormBuffer : public BGSLoadGameBuffer, public BGSLoadFormData {};

template <class K, class V, class S> struct BSTScatterTableEntry
{
    K key;
    V value;
    BSTScatterTableEntry* pNext;
};
template <class K> struct BSTScatterTableDefaultHashPolicy
{
    static uint32_t Hash(const K& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, arKey, 0);
        return hash;
    }
};
template <class E> struct BSTScatterTableHeapAllocator { void* pUnused; E* pEntries; };
template <class K, class V, class S, class H, class A, int N> struct BSTScatterTableTraits
{
    typedef K Key;
    typedef V Value;
    typedef H HashPolicy;
    typedef A Allocator;
    typedef BSTScatterTableEntry<K, V, S> Entry;
    static void* Sentinel();
};
template <class Traits> class BSTScatterTableKernel
{
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;
    struct NoOpPreviousValueFunctor {};
    static void NoOpFunctor(const Key& arKey, const Value& arValue);
    template <class F> bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, F& arFunctor);
    BSTScatterTableKernel() : uiSize(0), uiFree(0), uiHint(0), pSentinel(Traits::Sentinel()) {}

    uint32_t uiPolicy;
    uint32_t uiSize, uiFree, uiHint;
    void* pSentinel;
};
extern char BSTScatterTableKernel_deadbeef_Transform, BSTScatterTableKernel_deadbeef_uint_float;
void BSTScatterTableKernel_NoOpFunctor_uint_float(const uint32_t& arKey, const float& arValue);

template <class Traits> class BSTScatterTableBase : public BSTScatterTableKernel<Traits>
{
public:
    BSTScatterTableBase() { allocator.pEntries = 0; }
    void SetAt(const typename Traits::Key& arKey, const typename Traits::Value& arValue)
    {
        NoOpPreviousValueFunctor functor;
        uint32_t hash = Traits::HashPolicy::Hash(arKey);
        while (!BSTScatterTableKernel<Traits>::SetAt(allocator.pEntries, hash, arKey, arValue, functor))
            Rehash();
    }
    void Clear()
    {
        if (allocator.pEntries)
        {
            Entry* entry = allocator.pEntries;
            uint32_t count = uiSize;
            while (count)
            {
                --count;
                if (entry->pNext)
                {
                    Visit(entry->key, entry->value);
                    entry->pNext = 0;
                }
                ++entry;
            }
        }
        else
            uiSize = 0;
        uiFree = uiSize;
        uiHint = uiSize;
    }
protected:
    ~BSTScatterTableBase();
private:
    static void Visit(const typename Traits::Key& k, const typename Traits::Value& v);
    void Rehash();
public:
    typename Traits::Allocator allocator;
};
template <class K, class V> struct BSTDefaultTraits
{
    typedef BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> type;
};
template <class K, class V> struct BSTDefaultScatterTable : public BSTScatterTableBase<typename BSTDefaultTraits<K, V>::type> {};
struct BSTHashMapBase { uint64_t uiUnused; };
template <class K, class V, template <class, class> class TTable> class BSTHashMap : public BSTHashMapBase, public TTable<K, V>
{
public:
    static void* operator new(size_t aSize) { return MemoryManager::Instance().Allocate(aSize, 0, false); }
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }
};

namespace BGSCharacterMorph
{
    struct Transform
    {
        Transform(const NiPoint3& arInit)
            : Position(arInit.x, arInit.y, arInit.z), Rotation(arInit.x, arInit.y, arInit.z), Scale(arInit.x, arInit.y, arInit.z) {}
        NiPoint3 Position, Rotation, Scale;
    };
}
extern NiPoint3 NiPoint3_ZERO;

template <> inline void* BSTDefaultTraits<uint32_t, float>::type::Sentinel() { return &BSTScatterTableKernel_deadbeef_uint_float; }
template <> inline void* BSTDefaultTraits<uint32_t, BGSCharacterMorph::Transform>::type::Sentinel() { return &BSTScatterTableKernel_deadbeef_Transform; }
template <> __forceinline void BSTScatterTableBase<BSTDefaultTraits<uint32_t, float>::type>::Visit(const uint32_t& k, const float& v) { BSTScatterTableKernel_NoOpFunctor_uint_float(k, v); }
template <> __forceinline void BSTScatterTableBase<BSTDefaultTraits<uint32_t, BGSCharacterMorph::Transform>::type>::Visit(const uint32_t& k, const BGSCharacterMorph::Transform& v) { NoOpFunctor(k, v); }

class BGSCharacterTint
{
public:
    class Entry;
    class Template { public: class Groups; };
    class Entries
    {
    public:
        Entries() { EntriesA.Clear(); EntriesA.size = 0; }
        static void* operator new(size_t aSize) { return MemoryManager::Instance().Allocate(aSize, 0, false); }
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }
        void LoadGame(const Template::Groups* apGroups, BGSLoadFormBuffer* apBuffer, uint32_t auiCount);
        BSTArray<Entry*, BSTArrayHeapAllocator> EntriesA;
    };
};

class TESActorBaseData : public BaseFormComponent
{
public:
    enum TEMPLATE_USE_FLAG { TEMPLATE_USE_COUNT = 13 };
    virtual void CopyFromTemplateForms(TESActorBaseData* apTemplate);
    TESForm* GetTemplateForm(TEMPLATE_USE_FLAG aeFlag) const;
    void SetCopiedTemplate(bool abCopied);
    void SetFlagBit(int aiBit, bool abSet, bool abNotify);
    bool QFemale() const { return (uiFlags & 1) != 0; }

    uint32_t uiFlags;                   // 0x08
    unsigned char baseData[0x104];
};
class BGSAttackDataForm : public BaseFormComponent
{
public:
    void SetAttackDataMap(BGSAttackDataMap* apMap);
    BGSAttackDataMap* pAttackDataMap;   // 0x08
};
class TESRaceForm : public BaseFormComponent
{
public:
    virtual void SetFormRace(TESRace* apRace);
    TESRace* pFormRace;                 // 0x08
};
struct FaceRelatedData { const BGSCharacterTint::Template::Groups* pTintGroups; };
class TESRace : public TESForm
{
public:
    unsigned char raceData[0x78];
    BGSAttackDataForm AttackData;       // 0x98
    unsigned char raceData2[0xF8];
    uint32_t uiFlags;                   // 0x1A0
    unsigned char raceData3[0x4F4];
    FaceRelatedData* pFaceRelatedData[2];  // 0x698
    const BGSCharacterTint::Template::Groups* QTintGroups(int aeSex) const
    {
        return pFaceRelatedData[aeSex] ? pFaceRelatedData[aeSex]->pTintGroups : 0;
    }
    bool QFlag(uint32_t auiBit) const { return (uiFlags & (1u << auiBit)) != 0; }
};
class TESBoundObject : public TESForm { unsigned char boundData[0x48]; };
struct TESActorBaseMiddle { unsigned char data[8]; };
class ActorComponents { unsigned char data[0x28]; };
class TESActorBase : public TESBoundObject, public TESActorBaseData, public BGSAttackDataForm, public ActorComponents
{
public:
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
    SEX GetSex() const;
    void Reset3DForLoadedActors(unsigned char aucFlags);
};
class BGSListForm;
class TESCombatStyle;
class CreatureSounds;
class TESObjectARMO;
class TESFurniture;
class TESFaction;
class TESNPC : public TESActorBase, public TESRaceForm
{
public:
    struct HeadRelatedData
    {
        HeadRelatedData() : pHairColor(0), pFacialHairColor(0), pFaceDetails(0) {}
        static void* operator new(size_t aSize) { return MemoryManager::Instance().Allocate(aSize, 0, false); }
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }
        BGSColorForm* pHairColor;
        BGSColorForm* pFacialHairColor;
        BGSTextureSet* pFaceDetails;
    };
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
    static void SetAlternateHeadPartList(const TESNPC* apNPC, BGSHeadPart** apHeadPartsA, uint32_t auiCount);

    BGSColorForm* QHairColor() const { return pHeadRelatedData ? pHeadRelatedData->pHairColor : 0; }
    BGSColorForm* QFacialHairColor() const { return pHeadRelatedData ? pHeadRelatedData->pFacialHairColor : 0; }
    void LoadSex(BGSLoadFormBuffer* apBuffer, unsigned char& arucReset)
    {
        bool bfemale = false;
        apBuffer->LoadData(bfemale);
        if (QFemale() != bfemale)
        {
            SetFlagBit(1, bfemale, true);
            arucReset |= 0x3B;
        }
    }

    unsigned char npcData[0x78];
    uint64_t data;                      // 0x238
    TESClass* pCl;                      // 0x240
    HeadRelatedData* pHeadRelatedData;  // 0x248
    BGSListForm* pGiftFilter;
    TESCombatStyle* pCombatStyle;
    uint32_t iFileOffset;
    TESRace* pOriginalRace;             // 0x268
    TESNPC* pFaceNPC;
    NiPoint3 MorphWeight;               // 0x278
    float fHeight, fHeightMax;          // 0x284
    CreatureSounds* pSoundCreature;               // 0x290
    void* pShortName;
    TESObjectARMO* pFarSkin;
    TESFurniture* pPowerArmorFurn;
    BGSOutfit* pDefOutfit;              // 0x2B0
    BGSOutfit* pSleepOutfit;
    BGSListForm* pDefaultPackList;
    TESFaction* pCrimeFaction;
    BGSHeadPart** pHeadPartsA;          // 0x2D0
    BSTArray<float, BSTArrayHeapAllocator>* pMorphRegionSliderValuesA;
    BSTHashMap<uint32_t, BGSCharacterMorph::Transform, BSTDefaultScatterTable>* pFacialBoneRegionSliderValues;
    unsigned char uiNumHeadParts, ucSoundLevel;
    unsigned char uiBodyTintColorR, uiBodyTintColorG, uiBodyTintColorB, uiBodyTintColorA;
    void* pRelationshipA;               // 0x2F0
    BSTHashMap<uint32_t, float, BSTDefaultScatterTable>* pMorphSliderValues;
    BGSCharacterTint::Entries* pTintingData;
};
static_assert(offsetof(TESNPC, pCl) == 0x240 && offsetof(TESNPC, pTintingData) == 0x300, "TESNPC layout");

class TESDataHandler
{
public:
    unsigned char formArrays[0x4A0];
    BSTArray<TESForm*, BSTArrayHeapAllocator> NPCsA;
};
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

inline TESNPC* CastToNPC(TESForm* apForm) { return apForm->cFormType == 0x2D ? static_cast<TESNPC*>(apForm) : 0; }

inline void FreeHeadParts(BGSHeadPart**& arpHeadPartsA, uint32_t& aruiCount)
{
    BGSHeadPart** pheadPartsA = arpHeadPartsA;
    if (pheadPartsA)
    {
        MemoryManager::Instance().Deallocate(pheadPartsA, false);
        arpHeadPartsA = 0;
        aruiCount = 0;
    }
}

// src: PC_PDB_2019 0x1405bb9c0
void TESNPC::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    TESActorBase::LoadGame(apLoadGameBuffer);

    unsigned char ucreset = 0;
    if (apLoadGameBuffer->QVersion() >= 32 && apLoadGameBuffer->QChangeFlag(24))
        LoadSex(apLoadGameBuffer, ucreset);
    if (apLoadGameBuffer->QChangeFlag(9))
        apLoadGameBuffer->LoadDataEndian(&data, 8, 1);
    if (apLoadGameBuffer->QChangeFlag(10))
        apLoadGameBuffer->LoadForm(pCl);
    if (apLoadGameBuffer->QFlag(3))
        ucreset |= 0x3B;

    TESRace* pnewRace = 0;
    if (apLoadGameBuffer->QChangeFlag(25))
    {
        apLoadGameBuffer->LoadForm(pnewRace);
        if (pnewRace != pFormRace)
        {
            SetAlternateHeadPartList(this, 0, 0);
            ucreset |= 0x3B;
        }
        else
            pnewRace = 0;
        apLoadGameBuffer->LoadForm(pOriginalRace);
    }
    if (fHeight == 0.0f)
        fHeight = 1.0f;
    if (fHeightMax == 0.0f)
        fHeightMax = 1.0f;

    if (apLoadGameBuffer->QChangeFlag(11))
    {
        BGSColorForm* poldHairColor = QHairColor();
        BGSColorForm* poldFacialHairColor = QFacialHairColor();
        bool bloadheadData = false;
        apLoadGameBuffer->LoadData(bloadheadData);
        if (bloadheadData)
        {
            if (!pHeadRelatedData)
                pHeadRelatedData = new HeadRelatedData;
            apLoadGameBuffer->LoadFormID(pHeadRelatedData->pHairColor);
            if (apLoadGameBuffer->QVersion() >= 64)
                apLoadGameBuffer->LoadFormID(pHeadRelatedData->pFacialHairColor);
            uint32_t uibodyTint = 0;
            apLoadGameBuffer->LoadData(uibodyTint);
            uiBodyTintColorR = static_cast<unsigned char>(uibodyTint);
            uiBodyTintColorG = static_cast<unsigned char>(uibodyTint >> 8);
            uiBodyTintColorB = static_cast<unsigned char>(uibodyTint >> 16);
            uiBodyTintColorA = static_cast<unsigned char>(uibodyTint >> 24);
            apLoadGameBuffer->LoadFormID(pHeadRelatedData->pFaceDetails);
        }

        BSTArray<BGSHeadPart*, BSScrapArrayAllocator> oldHeadParts(uiNumHeadParts);
        for (uint32_t i = 0; i < uiNumHeadParts; ++i)
            oldHeadParts.Add(pHeadPartsA[i]);
        uint32_t uioldCount = uiNumHeadParts;
        FreeHeadParts(pHeadPartsA, uioldCount);
        uiNumHeadParts = static_cast<unsigned char>(uioldCount);

        BSTArray<BGSHeadPart*, BSScrapArrayAllocator> newHeadPartsA;
        uint32_t uicount = apLoadGameBuffer->LoadVariableSizedValue();
        newHeadPartsA.SetSize(uicount);
        for (uint32_t i = 0; i < uicount; ++i)
            apLoadGameBuffer->LoadForm(newHeadPartsA[i]);

        bool bchanged = false;
        for (auto it = newHeadPartsA.begin(), last = newHeadPartsA.end(); it != last; ++it)
        {
            BGSHeadPart* ppart = *it;
            if (ppart)
            {
                uint32_t uiindex = oldHeadParts.Find(ppart);
                if (uiindex == 0xFFFFFFFF)
                {
                    bchanged = true;
                    break;
                }
                oldHeadParts.RemoveFast(uiindex, 1);
            }
        }
        for (auto it = newHeadPartsA.begin(); it != newHeadPartsA.end();)
        {
            if (*it == 0)
                it = newHeadPartsA.Erase(it);
            else
                ++it;
        }
        if (newHeadPartsA.size != 0)
        {
            uiNumHeadParts = static_cast<unsigned char>(newHeadPartsA.size);
            pHeadPartsA = new (ENGINE_HEAP) BGSHeadPart*[uiNumHeadParts];
            for (uint32_t i = 0; i < newHeadPartsA.size; ++i)
                pHeadPartsA[i] = newHeadPartsA[i];
        }
        if (bchanged || oldHeadParts.size != 0 ||
            (pHeadRelatedData && poldHairColor != pHeadRelatedData->pHairColor) ||
            (pHeadRelatedData && poldFacialHairColor != pHeadRelatedData->pFacialHairColor))
            ucreset |= 8;

        bool bloadSliders = false;
        apLoadGameBuffer->LoadData(bloadSliders);
        if (bloadSliders)
        {
            if (pMorphSliderValues)
                pMorphSliderValues->Clear();
            else
                pMorphSliderValues = new BSTHashMap<uint32_t, float, BSTDefaultScatterTable>;
            uint32_t uisliderCount = 0;
            apLoadGameBuffer->LoadData(uisliderCount);
            for (uint32_t i = 0; i < uisliderCount; ++i)
            {
                uint32_t uiid = 0;
                float fvalue = 0.0f;
                apLoadGameBuffer->LoadData(uiid);
                apLoadGameBuffer->LoadData(fvalue);
                pMorphSliderValues->SetAt(uiid, fvalue);
            }
        }

        uint32_t uifacialBoneRegionDataCount = 0;
        apLoadGameBuffer->LoadData(uifacialBoneRegionDataCount);
        if (uifacialBoneRegionDataCount)
        {
            if (!pFacialBoneRegionSliderValues)
                pFacialBoneRegionSliderValues = new BSTHashMap<uint32_t, BGSCharacterMorph::Transform, BSTDefaultScatterTable>;
            else
                pFacialBoneRegionSliderValues->Clear();
            for (uint32_t i = 0; i < uifacialBoneRegionDataCount; ++i)
            {
                uint32_t uiid = 0;
                apLoadGameBuffer->LoadData(uiid);
                BGSCharacterMorph::Transform ktransform(NiPoint3_ZERO);
                apLoadGameBuffer->LoadDataEndian(&ktransform, sizeof(ktransform), 1);
                pFacialBoneRegionSliderValues->SetAt(uiid, ktransform);
            }
        }
        else
        {
            delete pFacialBoneRegionSliderValues;
            pFacialBoneRegionSliderValues = 0;
        }

        uint32_t numEntries = 0;
        apLoadGameBuffer->LoadData(numEntries);
        if (numEntries)
        {
            TESRace* prace = pFormRace;
            const BGSCharacterTint::Template::Groups* pgroups = prace->QTintGroups(GetSex());
            if (!pTintingData)
                pTintingData = new BGSCharacterTint::Entries;
            pTintingData->LoadGame(pgroups, apLoadGameBuffer, numEntries);
        }
    }

    if (apLoadGameBuffer->QChangeFlag(14))
    {
        uint32_t uinumScales = 0;
        apLoadGameBuffer->LoadData(uinumScales);
        if (uinumScales)
        {
            if (!pMorphRegionSliderValuesA)
                pMorphRegionSliderValuesA = new BSTArray<float, BSTArrayHeapAllocator>;
            else
                pMorphRegionSliderValuesA->Free();
            for (uint32_t i = 0; i < uinumScales; ++i)
            {
                float fvalue = 0.0f;
                apLoadGameBuffer->LoadData(fvalue);
                pMorphRegionSliderValuesA->Add(fvalue);
            }
        }
        else
        {
            delete pMorphRegionSliderValuesA;
            pMorphRegionSliderValuesA = 0;
        }
        apLoadGameBuffer->LoadDataEndian(&MorphWeight, sizeof(MorphWeight), 4);
        ucreset |= 0x10;
    }
    if (apLoadGameBuffer->QVersion() < 32 && apLoadGameBuffer->QChangeFlag(24))
        LoadSex(apLoadGameBuffer, ucreset);

    if (pnewRace)
    {
        if (pnewRace->QFlag(27) || pnewRace->QFlag(26))
            SetFormRace(pnewRace);
        else
        {
            if (pFormRace && pFormRace->AttackData.pAttackDataMap == pAttackDataMap)
                SetAttackDataMap(pnewRace->AttackData.pAttackDataMap);
            pFormRace = pnewRace;
        }
    }
    if (apLoadGameBuffer->QChangeFlag(12))
        apLoadGameBuffer->LoadForm(pDefOutfit);
    if (apLoadGameBuffer->QChangeFlag(13))
        apLoadGameBuffer->LoadForm(pSleepOutfit);
    if (ucreset)
        Reset3DForLoadedActors(ucreset);

    if ((apLoadGameBuffer->uiChangeFlags & 0x1004800) || (apLoadGameBuffer->uiOldChangeFlags & 0x1004800))
    {
        BSTArray<TESForm*, BSTArrayHeapAllocator>& npcsA = BSTSingletonSDMBase_pinstanceS_TESDataHandler->NPCsA;
        for (auto it = npcsA.begin(), last = npcsA.end(); it != last; ++it)
        {
            if (*it)
            {
                TESNPC* pnpc = CastToNPC(*it);
                for (uint32_t i = 0; i < TESActorBaseData::TEMPLATE_USE_COUNT; ++i)
                {
                    if (pnpc->GetTemplateForm(static_cast<TESActorBaseData::TEMPLATE_USE_FLAG>(i)) == this)
                    {
                        pnpc->SetCopiedTemplate(false);
                        pnpc->CopyFromTemplateForms(0);
                        break;
                    }
                }
            }
        }
    }
}
