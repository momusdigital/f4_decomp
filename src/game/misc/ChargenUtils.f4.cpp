// Functions of game/misc/ChargenUtils in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <new>
#include <stdlib.h>
#include <string.h>
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "Setting.h"
#include "shared/FixedStr.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include "SEX.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/NiBinaryStream.h"
#include "shared/BGSLocalizedString.h"
#include "NiPointer.h"
#include "types/BGSHeadPart.h"
#include "types/BGSListForm.h"
#include "types/TESConditionItem.h"
#include "shared/TESCondition.h"
#include "types/BSFixedStringCS.h"

// @f4 0x140cab620  game/misc/ChargenUtils.cpp:1991
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BGSChargenUtils_Initialize {
#define BSTARRAY_SPECIAL_MEMBERS

class Actor;
class BGSColorForm;
class BGSTextureSet;
class BSResourceNiBinaryStream;
class PlayerCharacter;
class TESNPC;

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long auiMilliseconds);
namespace BSCRC32
{
void GenerateCRC(unsigned& aiCRC, unsigned aiValue, unsigned aiSeed);
void GenerateCRC(unsigned& aiCRC, unsigned __int64 aiValue, unsigned aiSeed);
}
int FormatTextBuffer(char* apBuffer, size_t auiSize, const char* apFormat, ...);
char* BSstristr(char* apString, const char* apFind);

// ---- arrays
class IteratorBase { public: ~IteratorBase() {} };
template <class T> class BSTArrayIterator : public IteratorBase
{
public:
    BSTArrayIterator(T* apItem) : pItem(apItem) {}
    BSTArrayIterator(const BSTArrayIterator& aOther) : pItem(aOther.pItem) {}
    ~BSTArrayIterator() {}
    T& operator*() const { return *pItem; }
    BSTArrayIterator& operator++() { ++pItem; return *this; }
    bool operator!=(const BSTArrayIterator& aOther) const { return pItem != aOther.pItem; }
    T* pItem;
};
template <class T> class ConstIterator
{
public:
    ConstIterator(const T* apItem) : pItem(apItem) {}
    const T& operator*() const { return *pItem; }
    ConstIterator& operator++() { ++pItem; return *this; }
    bool operator!=(const ConstIterator& aOther) const { return pItem != aOther.pItem; }
    const T* pItem;
};
namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }
template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;
    T* QItems() { return static_cast<T*>(this->data); }
    const T* QItems() const { return static_cast<const T*>(this->data); }
    T& operator[](unsigned auiIndex) { return QItems()[auiIndex]; }
    const T& operator[](unsigned auiIndex) const { return QItems()[auiIndex]; }
    bool empty() const { return size == 0; }
    iterator begin() const { return iterator(size == 0 ? nullptr : const_cast<T*>(QItems())); }
    iterator end() const { return iterator(size == 0 ? nullptr : const_cast<T*>(QItems()) + size); }
    ConstIterator<T> cbegin() const { return ConstIterator<T>(size == 0 ? nullptr : QItems()); }
    ConstIterator<T> cend() const { return ConstIterator<T>(size == 0 ? nullptr : QItems() + size); }
    T GetAt(unsigned auiIndex) const { return auiIndex < size ? QItems()[auiIndex] : nullptr; }
    void Clear()
    {
        if (this->data) {
            this->Deallocate();
            size = 0;
        }
    }
    void Add(const T& aItem)
    {
        const unsigned uiindex = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, sizeof(T));
        if (uiindex != 0xFFFFFFFF)
            new (&QItems()[uiindex]) T(aItem);
    }
    template <class F> void ForEach(F& aFunction) const
    {
        iterator it = begin();
        const iterator last = end();
        for (; it != last; ++it)
            if (aFunction(*it) != BSContainer::kContinue)
                break;
    }
    static void* operator new(size_t aSize) { return MemoryManager::Instance().Allocate(aSize, 0, false); }
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }
};
template <class T> inline void SwapItems(T& aLeft, T& aRight)
{
    T const temp = aLeft;
    aLeft = aRight;
    aRight = temp;
}
template <class T, class F> __forceinline unsigned PartitionArray(BSTArray<T, BSTArrayHeapAllocator>& aArray, const F& aCompare, unsigned auiStart, unsigned auiEnd)
{
    T& pivot = aArray[auiStart];
    unsigned uileft = auiStart;
    unsigned uiright = auiEnd;
    do {
        while (aCompare(aArray[uiright], pivot) > 0 && uileft < --uiright)
            ;
        while (uileft < uiright && aCompare(aArray[uileft], pivot) <= 0)
            ++uileft;
        if (uileft < uiright) {
            T& left = aArray[uileft];
            T& right = aArray[uiright];
            T const temp = left;
            left = right;
            right = temp;
        }
    } while (uileft < uiright);
    SwapItems(aArray[auiStart], aArray[uiright]);
    return uiright;
}

// ---- hash maps
inline void GenerateHash(unsigned& aHash, unsigned aiKey) { BSCRC32::GenerateCRC(aHash, aiKey, 0); }
template <class T> inline void GenerateHash(unsigned& aHash, const T* apKey) { BSCRC32::GenerateCRC(aHash, reinterpret_cast<unsigned __int64>(apKey), 0); }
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
        GenerateHash(hash, arKey);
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
    struct NoOpPreviousValueFunctor
    {
        void operator()(const Value&) const {}
    };
    static void NoOpFunctor(const Key& arKey, const Value& arValue);
    // Adds or replaces the value of a key; false when the table has no free entry.
    template <class F> bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, F& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* const pentry = &apEntries[auiHash & (uiSize - 1)];
        if (!pentry->pNext) {
            pentry->key = arKey;
            pentry->value = arValue;
            pentry->pNext = static_cast<Entry*>(pSentinel);
            --uiFree;
            return true;
        }
        for (Entry* psame = pentry; psame != pSentinel; psame = psame->pNext) {
            if (psame->key == arKey) {
                arFunctor(psame->value);
                psame->value = arValue;
                return true;
            }
        }
        Entry* const pfree = GetFreeEntry(apEntries);
        if (!pfree)
            return false;
        Entry* pprevious = &apEntries[Traits::HashPolicy::Hash(pentry->key) & (uiSize - 1)];
        if (pprevious == pentry) {
            pfree->key = arKey;
            pfree->value = arValue;
            pfree->pNext = pentry->pNext;
            pentry->pNext = pfree;
        } else {
            while (pprevious->pNext != pentry)
                pprevious = pprevious->pNext;
            memcpy_s(pfree, sizeof(Entry), pentry, sizeof(Entry));
            pprevious->pNext = pfree;
            pentry->key = arKey;
            pentry->value = arValue;
            pentry->pNext = static_cast<Entry*>(pSentinel);
        }
        return true;
    }
    Entry* GetFreeEntry(Entry* apEntries);
    BSTScatterTableKernel() : uiSize(0), uiFree(0), uiHint(0), pSentinel(Traits::Sentinel()) {}

    uint32_t uiPolicy;
    uint32_t uiSize, uiFree, uiHint;
    void* pSentinel;
};

template <class Traits> class BSTScatterTableBase : public BSTScatterTableKernel<Traits>
{
public:
    BSTScatterTableBase() { allocator.pEntries = 0; }
    __forceinline void SetAt(const typename Traits::Key& arKey, const typename Traits::Value& arValue)
    {
        NoOpPreviousValueFunctor functor;
        unsigned __int64 hash = Traits::HashPolicy::Hash(arKey);
        while (!BSTScatterTableKernel<Traits>::SetAt(allocator.pEntries, static_cast<uint32_t>(hash), arKey, arValue, functor))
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
                    BSTScatterTableKernel<Traits>::NoOpFunctor(entry->key, entry->value);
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


// ---- tints
namespace BGSCharacterTint
{
enum EntryType { kTypeNone = 0, kTypePalette = 1 };
enum EntrySlot { kSlotFirstExtra = 7, kSlotSkinTone = 12, kSlotFacePart = 23, kSlotLastExtra = 24 };
EntryType GetEntryType(EntrySlot aeSlot);
class Entries
{
public:
    void CopyFrom(const Entries& aOther);
};
namespace Template
{
class Entry
{
public:
    virtual ~Entry();
    static Entry* Clone(const Entry& aEntry, TESForm* apForm);
    bool IsFaceExtra() const
    {
        switch (eSlot) {
        case 7: case 8: case 9: case 10: case 11: case 12: case 13: case 14: case 15:
        case 16: case 17: case 18: case 19: case 20: case 21: case 22: case 23: case 24:
            return true;
        default:
            return false;
        }
    }
    bool IsFlagSet(unsigned aiFlag) const { return (usFlags & aiFlag) > 0; }
    const char* pName;
    TESCondition Conditions;
    EntrySlot eSlot;
    unsigned short usIndex;
    unsigned short usFlags;
};
class Palette : public Entry
{
public:
    void RemoveNullColorValues();
    bool HasColors() const
    {
        if (ColorsA.size != 0)
            return true;
        return false;
    }
    unsigned unknown020[4];
    BSTArray<void*, BSTArrayHeapAllocator> ColorsA;
};
class Group
{
public:
    const char* pName;
    unsigned uiID;
    unsigned uiOrder;
    BSTArray<Entry*, BSTArrayHeapAllocator> EntriesA;
};
class Groups
{
public:
    BSTArray<Group*, BSTArrayHeapAllocator> GroupsA;
};
}
}
typedef BSTArray<const BGSCharacterTint::Template::Entry*, BSTArrayHeapAllocator> TintEntryArray;
extern char BSTScatterTableKernel_deadbeef_BGSCharacterTint_Template_Entry;     // marks the end of a bucket's chain
typedef BSTDefaultTraits<const TintEntryArray*, const BGSCharacterTint::Template::Group*>::type TintGroupTraits;
template <> inline void* TintGroupTraits::Sentinel() { return &BSTScatterTableKernel_deadbeef_BGSCharacterTint_Template_Entry; }

class BGSColorForm
{
public:
    bool QPlayable() const { return (uiFlags & 1) != 0; }
    unsigned char unknown000[0x38];
    TESCondition Conditions;
    unsigned char uiFlags;
};
namespace BGSCharacterMorph
{
class Group;
class FacialBoneRegion
{
public:
    unsigned QID() const { return uiID; }
    unsigned char unknown000[0x88];
    unsigned uiID;
};
}
// What a race offers for the faces of one sex.
struct FaceRelatedData
{
    void* pTintingTemplate;
    const BSTArray<BGSTextureSet*, BSTArrayHeapAllocator>* pFaceDetailsTextureSetsA;
    void* pDefaultFaceDetailsTextureSet;
    const BSTArray<TESNPC*, BSTArrayHeapAllocator>* pPresetNPCsA;
    const BSTArray<BGSColorForm*, BSTArrayHeapAllocator>* pAvailableHairColorsA;
    void* unknown028[2];
    const BSTArray<BGSCharacterMorph::FacialBoneRegion*, BSTArrayHeapAllocator>* pFacialBoneRegionsA;
    const BSTArray<BGSCharacterMorph::Group*, BSTArrayHeapAllocator>* pMorphGroupsA;
};
class TESRace
{
public:
    virtual ~TESRace();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void Unknown32();
    virtual void Unknown33();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual const char* GetFormEditorID() const;
    BGSCharacterMorph::FacialBoneRegion* GetFacialBoneRegion(unsigned aiID) const;
    const BSTArray<BGSTextureSet*, BSTArrayHeapAllocator>* GetComplexions(SEX aeSex) const { return pFaceData[aeSex] ? pFaceData[aeSex]->pFaceDetailsTextureSetsA : nullptr; }
    const BSTArray<TESNPC*, BSTArrayHeapAllocator>* GetPresets(SEX aeSex) const { return pFaceData[aeSex] ? pFaceData[aeSex]->pPresetNPCsA : nullptr; }
    const BSTArray<BGSColorForm*, BSTArrayHeapAllocator>* GetHairColors(SEX aeSex) const { return pFaceData[aeSex] ? pFaceData[aeSex]->pAvailableHairColorsA : nullptr; }
    template <class F> void ForEachFacialBoneRegion(SEX aeSex, F& aFunction) const
    {
        if (pFaceData[aeSex] && pFaceData[aeSex]->pFacialBoneRegionsA)
            pFaceData[aeSex]->pFacialBoneRegionsA->ForEach(aFunction);
    }
    template <class F> void ForEachMorphGroup(SEX aeSex, F& aFunction) const
    {
        if (pFaceData[aeSex] && pFaceData[aeSex]->pMorphGroupsA)
            pFaceData[aeSex]->pMorphGroupsA->ForEach(aFunction);
    }
    unsigned char unknown008[0x690];
    FaceRelatedData* pFaceData[2];
};
class TESNPC
{
public:
    SEX GetSex();
    void CopyMorphAndHeadDataFromNPC(const TESNPC* apOther);
    const BGSCharacterTint::Template::Groups* GetTintingTemplate() const;
    unsigned char unknown000[0x1b8];
    TESRace* pRace;
    unsigned char unknown1C0[0x140];
    BGSCharacterTint::Entries* pTintingData;
};
class Actor
{
public:
    TESNPC* GetNPC() const;
};
class PlayerCharacter : public Actor
{
public:
    void FreeTintingData();
    unsigned char unknown000[0xd00];
    BGSCharacterTint::Entries* pTintingData;
};
class TESDataHandler
{
public:
    unsigned char unknown000[0x1d0];
    BSTArray<BGSHeadPart*, BSTArrayHeapAllocator> HeadPartsA;
};
extern PlayerCharacter* pPlayer_2;
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern const BGSListForm* ChargenOptionSortedList_DO_pForm;     // the sort order of hair colours and head parts

// ---- resources
namespace BSResource
{
class Location;
struct EntryBase
{
    void* unknown000[3];
    EntryBase* pNext;
};
struct EntryDBBaseUtil { static bool ReleaseEntryAction(EntryBase* apEntry); };
}
class BSResourceNiBinaryStream
{
public:
    BSResourceNiBinaryStream(const char* apFileName, bool abWrite, BSResource::Location* apLocation, bool abFull);
    virtual ~BSResourceNiBinaryStream();
    virtual operator bool() const;
    unsigned GetLine(char* apBuffer, unsigned auiSize, int aiDelimiter);
    void* unknown008[6];
};
class TextureLock
{
public:
    void Lock()
    {
        unsigned uispins = 0;
        while (_InterlockedCompareExchange(&iLock, 1, 0) != 0) {
            if (uispins < 10000) {
                ++uispins;
                Sleep(0);
            } else
                Sleep(1);
        }
        _mm_mfence();
    }
    void Unlock()
    {
        _mm_mfence();
        _InterlockedExchange(&iLock, 0);
    }
    volatile long iLock;
};
class TextureAutoLock
{
public:
    explicit TextureAutoLock(TextureLock& aLock) : pLock(&aLock) { pLock->Lock(); }
    ~TextureAutoLock()
    {
        if (pLock)
            pLock->Unlock();
    }
    TextureLock* pLock;
};
struct ReleaseQueue
{
    void Add(BSResource::EntryBase* apEntry)
    {
        TextureAutoLock lock(Lock);
        *ppTail = apEntry;
        ppTail = &apEntry->pNext;
    }
    TextureLock Lock;
    BSResource::EntryBase* pHead;
    BSResource::EntryBase** ppTail;
};
class TextureEntryDB
{
public:
    void Release(BSResource::EntryBase* apEntry)
    {
        if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(apEntry))
            GetQueue(true).Add(apEntry);
    }
    ReleaseQueue& GetQueue(bool abOldest) { return Queues[(abOldest ? uiFrame + 63 : uiFrame) & 63]; }
    unsigned char unknown000[0x22700];
    ReleaseQueue Queues[64];
    unsigned uiFrame;
};
extern TextureEntryDB* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
class TextureHandle
{
public:
    ~TextureHandle()
    {
        if (pEntry)
            BSTSingletonSDMBase_pinstanceS_BSTextureDB->Release(pEntry);
    }
    BSResource::EntryBase* pEntry;
};
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    unsigned DecRefCount()
    {
        const unsigned uicount = _InterlockedDecrement(&iRefCount);
        if (uicount == 0)
            DeleteThis();
        return uicount;
    }
    volatile long iRefCount;
};
class TexturePtr
{
public:
    ~TexturePtr()
    {
        if (pObject)
            pObject->DecRefCount();
    }
    NiRefObject* pObject;
};
namespace BSFaceGenUtils
{
class FaceGenData
{
public:
    FaceGenData();
    ~FaceGenData() {}
    static void* operator new(size_t aSize) { return MemoryManager::Instance().Allocate(aSize, 0, false); }
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }
    void IncRef() { _InterlockedIncrement(&iRefCount); }
    void DecRef()
    {
        if (_InterlockedDecrement(&iRefCount) == 0)
            delete this;
    }
    volatile long iRefCount;
    TexturePtr Textures[4];
    TextureHandle Handle;
    unsigned char unknown030[0x208];
};
}
struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class P> class BSTSmartPointer
{
public:
    BSTSmartPointer& operator=(T* apObject)
    {
        T* const pold = pObject;
        if (apObject != pold) {
            if (apObject)
                _InterlockedIncrement(&apObject->iRefCount);
            pObject = apObject;
            if (pold && _InterlockedDecrement(&pold->iRefCount) == 0) {
                pold->~T();
                T::operator delete(pold);
            }
        }
        return *this;
    }
    T* pObject;
};
namespace LooksMenuEvent { enum EventType {}; }

class BGSChargenUtils
{
public:
    enum EditMode : unsigned { kEditFull = 0, kEditFace = 1, kEditHair = 2, kEditBody = 3 };
    struct AxisRemappingData { int iAxis[6]; };
    void Initialize(TESObjectREFR* apVendor, EditMode aMode);
    void ClearMetadata();
private:
    void GenerateCharacterCustomizationTextureArrays();
public:
    unsigned char unknown000[0x58];
    Actor& rTargetActor;
    TESNPC* pTargetNPC;
    TESNPC* pCacheNPC;
    const BSTArray<TESNPC*, BSTArrayHeapAllocator>* pCharacterPresetsA;
    BSTArray<BGSColorForm*, BSTArrayHeapAllocator> HairColorsA;
    const BSTArray<BGSTextureSet*, BSTArrayHeapAllocator>* pComplexionsA;
    BSTArray<BGSHeadPart*, BSTArrayHeapAllocator> HeadPartsA[10];
    BSTHashMap<unsigned, AxisRemappingData, BSTDefaultScatterTable> FacialBoneRegionAxisRemapping;
    BSTHashMap<unsigned, unsigned, BSTDefaultScatterTable> TextureValueToFacialBoneRegionMap;
    BSTHashMap<unsigned, int, BSTDefaultScatterTable> SliderAxisMapping;
    BSTHashMap<unsigned, const void*, BSTDefaultScatterTable> RegionIDToMorphGroupMap;
    BSTHashMap<unsigned, const void*, BSTDefaultScatterTable> RegionIDToTintGroupMap;
    BSTHashMap<unsigned, unsigned, BSTDefaultScatterTable> HeadPartTypeToRegionIDMap;
    BSTHashMap<unsigned, LooksMenuEvent::EventType, BSTDefaultScatterTable> RegionIDToEventTypeMap;
    BSTArray<const void*, BSTArrayHeapAllocator> MorphGroupsA;
    BSTHashMap<const void*, void*, BSTDefaultScatterTable> MorphPresets;
    BSTArray<const BGSCharacterTint::Template::Group*, BSTArrayHeapAllocator> FacePartCustomizationGroupsA;
    BSTArray<TintEntryArray*, BSTArrayHeapAllocator> FacePartCustomizationGroupEntriesA;
    const BGSCharacterTint::Template::Palette* pSkinToneCustomizationPalette;
    BSTArray<const BGSCharacterTint::Template::Group*, BSTArrayHeapAllocator> FaceExtraGroupsA;
    BSTArray<TintEntryArray*, BSTArrayHeapAllocator> FaceExtraEntriesA;
    unsigned uiTempFaceExtra;
    unsigned char unknown38C[0x18c];
    bool bNeedsFullUpdate;
    bool bPlayableOnly;
    void* CustomizationTextureHandles[4];
    BSTSmartPointer<BSFaceGenUtils::FaceGenData, BSTSmartPointerIntrusiveRefCount> spCustomizationData;
};

// ---- the visitors and orders of Initialize
// Adds a head part the edited character can wear.
struct AddHeadPart
{
    AddHeadPart(TESRace*& aRace, SEX& aeSex, BGSChargenUtils* apUtils, TESObjectREFR*& aVendor) : rRace(aRace), reSex(aeSex), pUtils(apUtils), rVendor(aVendor) {}
    BSContainer::ForEachResult ChargenUtils_lambda_ba2194f8_operator_call(BGSHeadPart* apPart) const;
    TESRace*& rRace;
    SEX& reSex;
    BGSChargenUtils* pUtils;
    TESObjectREFR*& rVendor;
};
struct AddFacialBoneRegion
{
    explicit AddFacialBoneRegion(BGSChargenUtils* apUtils) : pUtils(apUtils) {}
    BSContainer::ForEachResult ChargenUtils_lambda_5214f09a_operator_call(BGSCharacterMorph::FacialBoneRegion* apRegion) const;
    BSContainer::ForEachResult operator()(BGSCharacterMorph::FacialBoneRegion* apRegion) const { return ChargenUtils_lambda_5214f09a_operator_call(apRegion); }
    BGSChargenUtils* pUtils;
};
struct AddMorphGroup
{
    AddMorphGroup(unsigned& aCount, BGSChargenUtils* apUtils) : rCount(aCount), pUtils(apUtils) {}
    BSContainer::ForEachResult ChargenUtils_lambda_8c000339_operator_call(BGSCharacterMorph::Group* apGroup) const;
    BSContainer::ForEachResult operator()(BGSCharacterMorph::Group* apGroup) const { return ChargenUtils_lambda_8c000339_operator_call(apGroup); }
    unsigned& rCount;
    BGSChargenUtils* pUtils;
};
struct OptionOrder
{
    explicit OptionOrder(const BGSListForm*& aList) : rList(aList) {}
    const BGSListForm*& rList;
};
struct GroupOrder
{
    int operator()(const BGSCharacterTint::Template::Group* apLeft, const BGSCharacterTint::Template::Group* apRight) const
    {
        if (apLeft->uiOrder < apRight->uiOrder)
            return -1;
        if (apLeft->uiOrder > apRight->uiOrder)
            return 1;
        return 0;
    }
};
typedef BSTHashMap<const TintEntryArray*, const BGSCharacterTint::Template::Group*, BSTDefaultScatterTable> ArrayToGroupMap;
struct EntryOrder
{
    explicit EntryOrder(ArrayToGroupMap& aMap) : rMap(aMap) {}
    ArrayToGroupMap& rMap;
};
unsigned ArrayPartitionRecursive_BGSColorForm(BSTArray<BGSColorForm*, BSTArrayHeapAllocator>& aArray, const OptionOrder& aCompare, unsigned auiStart, unsigned auiEnd);
void ArrayQuickSortRecursive_BGSColorForm(BSTArray<BGSColorForm*, BSTArrayHeapAllocator>& aArray, const OptionOrder& aCompare, unsigned auiStart, unsigned auiEnd);
unsigned ArrayPartitionRecursive_BGSHeadPart(BSTArray<BGSHeadPart*, BSTArrayHeapAllocator>& aArray, const OptionOrder& aCompare, unsigned auiStart, unsigned auiEnd);
void ArrayQuickSortRecursive_BGSHeadPart(BSTArray<BGSHeadPart*, BSTArrayHeapAllocator>& aArray, const OptionOrder& aCompare, unsigned auiStart, unsigned auiEnd);
void ArrayQuickSortRecursive_Group(BSTArray<const BGSCharacterTint::Template::Group*, BSTArrayHeapAllocator>& aArray, const GroupOrder& aCompare, unsigned auiStart, unsigned auiEnd);
unsigned ArrayPartitionRecursive_lambda_1d5dc46a(BSTArray<TintEntryArray*, BSTArrayHeapAllocator>& aArray, const EntryOrder& aCompare, unsigned auiStart, unsigned auiEnd);
void ArrayQuickSortRecursive_lambda_1d5dc46a(BSTArray<TintEntryArray*, BSTArrayHeapAllocator>& aArray, const EntryOrder& aCompare, unsigned auiStart, unsigned auiEnd);

template <class T, class F> struct SortSteps;
template <> struct SortSteps<BGSColorForm*, OptionOrder>
{
    typedef BSTArray<BGSColorForm*, BSTArrayHeapAllocator> Array;
    static unsigned Partition(Array& aArray, const OptionOrder& aCompare, unsigned auiStart, unsigned auiEnd) { return ArrayPartitionRecursive_BGSColorForm(aArray, aCompare, auiStart, auiEnd); }
    static void Recurse(Array& aArray, const OptionOrder& aCompare, unsigned auiStart, unsigned auiEnd) { ArrayQuickSortRecursive_BGSColorForm(aArray, aCompare, auiStart, auiEnd); }
};
template <> struct SortSteps<BGSHeadPart*, OptionOrder>
{
    typedef BSTArray<BGSHeadPart*, BSTArrayHeapAllocator> Array;
    static unsigned Partition(Array& aArray, const OptionOrder& aCompare, unsigned auiStart, unsigned auiEnd) { return ArrayPartitionRecursive_BGSHeadPart(aArray, aCompare, auiStart, auiEnd); }
    static void Recurse(Array& aArray, const OptionOrder& aCompare, unsigned auiStart, unsigned auiEnd) { ArrayQuickSortRecursive_BGSHeadPart(aArray, aCompare, auiStart, auiEnd); }
};
template <> struct SortSteps<const BGSCharacterTint::Template::Group*, GroupOrder>
{
    typedef BSTArray<const BGSCharacterTint::Template::Group*, BSTArrayHeapAllocator> Array;
    static __forceinline unsigned Partition(Array& aArray, const GroupOrder& aCompare, unsigned auiStart, unsigned auiEnd) { return PartitionArray(aArray, aCompare, auiStart, auiEnd); }
    static void Recurse(Array& aArray, const GroupOrder& aCompare, unsigned auiStart, unsigned auiEnd) { ArrayQuickSortRecursive_Group(aArray, aCompare, auiStart, auiEnd); }
};
template <> struct SortSteps<TintEntryArray*, EntryOrder>
{
    typedef BSTArray<TintEntryArray*, BSTArrayHeapAllocator> Array;
    static unsigned Partition(Array& aArray, const EntryOrder& aCompare, unsigned auiStart, unsigned auiEnd) { return ArrayPartitionRecursive_lambda_1d5dc46a(aArray, aCompare, auiStart, auiEnd); }
    static void Recurse(Array& aArray, const EntryOrder& aCompare, unsigned auiStart, unsigned auiEnd) { ArrayQuickSortRecursive_lambda_1d5dc46a(aArray, aCompare, auiStart, auiEnd); }
};
template <class T, class F> __forceinline void QuickSort(BSTArray<T, BSTArrayHeapAllocator>& aArray, const F& aCompare)
{
    if (aArray.size > 1) {
        const unsigned uiend = aArray.size - 1;
        if (uiend > 0) {
            const unsigned uimiddle = SortSteps<T, F>::Partition(aArray, aCompare, 0, uiend);
            if (uimiddle > 0)
                SortSteps<T, F>::Recurse(aArray, aCompare, 0, uimiddle - 1);
            if (uimiddle < aArray.size - 1)
                SortSteps<T, F>::Recurse(aArray, aCompare, uimiddle + 1, uiend);
        }
    }
}

// Collects what the character editor offers for the edited actor: presets, colours, head parts, face regions and tints.
// src: PC_PDB_2019 0x140cab620
void BGSChargenUtils::Initialize(TESObjectREFR* apVendor, EditMode aMode)
{
    const BGSListForm* psortedOptionList = ChargenOptionSortedList_DO_pForm;
    pTargetNPC = rTargetActor.GetNPC();
    TESRace* prace = pTargetNPC->pRace;
    SEX esex = pTargetNPC->GetSex();
    TESNPC* const pcache = pCacheNPC;
    pcache->CopyMorphAndHeadDataFromNPC(pTargetNPC);
    if (pcache == pPlayer_2->GetNPC()) {
        if (pcache->pTintingData)
            pPlayer_2->pTintingData->CopyFrom(*pcache->pTintingData);
        else
            pPlayer_2->FreeTintingData();
    }
    const OptionOrder fnsortOptions(psortedOptionList);
    ClearMetadata();
    if (aMode <= kEditFace)
        pCharacterPresetsA = prace->GetPresets(esex);
    if (aMode <= kEditHair) {
        HairColorsA.Clear();
        const BSTArray<BGSColorForm*, BSTArrayHeapAllocator>* const pcolors = prace->GetHairColors(esex);
        if (pcolors) {
            for (BSTArrayIterator<BGSColorForm*> it = pcolors->begin(), last = pcolors->end(); it != last; ++it) {
                BGSColorForm* pcolor = *it;
                if (!bPlayableOnly || (pcolor->QPlayable() && (!psortedOptionList || aMode == kEditHair || psortedOptionList->GetItemIndex(reinterpret_cast<TESForm*>(pcolor)) >= 0) && pcolor->Conditions.IsTrue(reinterpret_cast<TESObjectREFR*>(&rTargetActor), apVendor)))
                    HairColorsA.Add(pcolor);
            }
        }
        if (psortedOptionList)
            QuickSort(HairColorsA, fnsortOptions);
    }
    if (aMode <= kEditFace)
        pComplexionsA = prace->GetComplexions(esex);
    for (unsigned i = 0; i < 10; ++i)
        HeadPartsA[i].Clear();
    if (aMode <= kEditBody) {
        const AddHeadPart addHeadPart(prace, esex, this, apVendor);
        const BSTArray<BGSHeadPart*, BSTArrayHeapAllocator>& rparts = BSTSingletonSDMBase_pinstanceS_TESDataHandler->HeadPartsA;
        for (BSTArrayIterator<BGSHeadPart*> it = rparts.begin(), last = rparts.end(); it != last; ++it)
            if (*it && addHeadPart.ChargenUtils_lambda_ba2194f8_operator_call(*it) == BSContainer::kStop)
                break;
        HeadPartsA[4].Add(nullptr);
        if (psortedOptionList)
            for (unsigned i = 0; i < 10; ++i)
                QuickSort(HeadPartsA[i], fnsortOptions);
    }
    if (aMode == kEditFull || aMode == kEditFace || aMode == kEditBody) {
        FacialBoneRegionAxisRemapping.Clear();
        char cremappingFileNameBuf[260];
        FormatTextBuffer(cremappingFileNameBuf, sizeof(cremappingFileNameBuf), "Meshes\\Actors\\Character\\CharacterAssets\\%sFacialBoneRegionUIRemapping%s.txt", prace->GetFormEditorID(), esex == SEX_MALE ? "Male" : "Female");
        BSResourceNiBinaryStream stream(cremappingFileNameBuf, false, nullptr, false);
        if (stream) {
            char pbufferA[1024] = "";
            while (stream.GetLine(pbufferA, sizeof(pbufferA), '\n')) {
                char delim[] = "\t";
                char* pnextTok;
                char* ptok = strtok_s(pbufferA, delim, &pnextTok);
                if (ptok && *ptok != ';') {
                    if (BSstristr(ptok, "Slider") == ptok) {
                        char* psliderTok = strtok_s(nullptr, delim, &pnextTok);
                        if (psliderTok) {
                            const unsigned uisliderID = atoi(psliderTok);
                            char* paxisTok = strtok_s(nullptr, delim, &pnextTok);
                            if (paxisTok)
                                SliderAxisMapping.SetAt(uisliderID, atoi(paxisTok));
                        }
                    } else if (BSstristr(ptok, "Region") == ptok) {
                        char* pregionTok = strtok_s(nullptr, delim, &pnextTok);
                        if (pregionTok) {
                            const unsigned uiregion = atoi(pregionTok);
                            AxisRemappingData ard = { { 1, 2, 3, 4, 5, 6 } };
                            const BGSCharacterMorph::FacialBoneRegion* pregion = prace->GetFacialBoneRegion(uiregion);
                            if (pregion) {
                                bool bremapped = false;
                                char* paxisTok = pregionTok;
                                for (int i = 0; paxisTok && static_cast<unsigned>(i) <= 5; ++i) {
                                    paxisTok = strtok_s(nullptr, delim, &pnextTok);
                                    if (paxisTok && *paxisTok) {
                                        const unsigned uinegative = *paxisTok == '-';
                                        const char ctok = paxisTok[uinegative];
                                        char caxis = ctok > 'a' ? ctok - 'x' : ctok - 'X';
                                        int iaxis = caxis;
                                        if (i >= 3)
                                            iaxis += 3;
                                        ++iaxis;
                                        if (uinegative == 1)
                                            iaxis = -iaxis;
                                        ard.iAxis[i] = iaxis;
                                        bremapped = iaxis != i + 1 ? true : bremapped;
                                    } else
                                        ard.iAxis[i] = i;
                                }
                                char* pvalueTok = strtok_s(nullptr, delim, &pnextTok);
                                if (pvalueTok && *pvalueTok >= '0' && *pvalueTok <= '9') {
                                    TextureValueToFacialBoneRegionMap.SetAt(atoi(pvalueTok), pregion->QID());
                                    pvalueTok = strtok_s(nullptr, delim, &pnextTok);
                                }
                                if (pvalueTok && *pvalueTok && *pvalueTok != ';')
                                    RegionIDToEventTypeMap.SetAt(pregion->QID(), static_cast<LooksMenuEvent::EventType>(atoi(pvalueTok)));
                                if (bremapped)
                                    FacialBoneRegionAxisRemapping.SetAt(pregion->QID(), ard);
                            }
                        }
                    }
                }
            }
        }
        AddFacialBoneRegion addRegion(this);
        prace->ForEachFacialBoneRegion(esex, addRegion);
        unsigned uigroupCount = MorphGroupsA.size;
        AddMorphGroup addGroup(uigroupCount, this);
        TESRace* const ptargetRace = pTargetNPC->pRace;
        ptargetRace->ForEachMorphGroup(pTargetNPC->GetSex(), addGroup);
    }
    FaceExtraEntriesA.Clear();
    if (aMode == kEditFull || aMode == kEditFace || aMode == kEditBody) {
        const BSTArray<BGSCharacterTint::Template::Group*, BSTArrayHeapAllocator>& rgroups = pTargetNPC->GetTintingTemplate()->GroupsA;
        for (unsigned i = 0; i < rgroups.size; ++i) {
            BGSCharacterTint::Template::Group* const pgroup = rgroups.GetAt(i);
            TintEntryArray* pentriesA = nullptr;
            const BSTArray<BGSCharacterTint::Template::Entry*, BSTArrayHeapAllocator>& rentries = pgroup->EntriesA;
            for (ConstIterator<BGSCharacterTint::Template::Entry*> it = rentries.cbegin(), last = rentries.cend(); it != last; ++it) {
                BGSCharacterTint::Template::Entry* const pentry = *it;
                BGSCharacterTint::EntrySlot eslot = pentry->eSlot;
                bool bvalid = BGSCharacterTint::GetEntryType(eslot) != BGSCharacterTint::kTypeNone;
                if (bvalid && aMode > kEditFace) {
                    bvalid = false;
                    if (pentry->IsFaceExtra())
                        bvalid = aMode == kEditBody;
                }
                if (!bvalid)
                    continue;
                if (eslot == BGSCharacterTint::kSlotSkinTone) {
                    pSkinToneCustomizationPalette = static_cast<BGSCharacterTint::Template::Palette*>(pentry);
                    continue;
                }
                if ((eslot == BGSCharacterTint::kSlotFacePart || pentry->IsFlagSet(2)) && pentry->Conditions.IsTrue(reinterpret_cast<TESObjectREFR*>(&rTargetActor), apVendor)) {
                    if (!pentriesA) {
                        pentriesA = new TintEntryArray;
                        if (eslot == BGSCharacterTint::kSlotFacePart) {
                            FacePartCustomizationGroupsA.Add(pgroup);
                            FacePartCustomizationGroupEntriesA.Add(pentriesA);
                        } else {
                            FaceExtraGroupsA.Add(pgroup);
                            FaceExtraEntriesA.Add(pentriesA);
                        }
                    }
                    BGSCharacterTint::Template::Entry* const pclone = BGSCharacterTint::Template::Entry::Clone(*pentry, nullptr);
                    bool bkeep = true;
                    eslot = pclone->eSlot;
                    if (BGSCharacterTint::GetEntryType(eslot) == BGSCharacterTint::kTypePalette) {
                        BGSCharacterTint::Template::Palette& rpalette = *static_cast<BGSCharacterTint::Template::Palette*>(pclone);
                        rpalette.RemoveNullColorValues();
                        bkeep = rpalette.ColorsA.size != 0;
                        if (!bkeep)
                            delete &rpalette;
                    }
                    if (bkeep)
                        pentriesA->Add(pclone);
                }
            }
        }
        ArrayToGroupMap arrayToGroupMap;
        for (unsigned i = 0; i < FaceExtraGroupsA.size; ++i)
            arrayToGroupMap.SetAt(FaceExtraEntriesA[i], FaceExtraGroupsA[i]);
        QuickSort(FaceExtraGroupsA, GroupOrder());
        QuickSort(FaceExtraEntriesA, EntryOrder(arrayToGroupMap));
    }
    spCustomizationData = new BSFaceGenUtils::FaceGenData;
    GenerateCharacterCustomizationTextureArrays();
}
}   // namespace ns_BGSChargenUtils_Initialize
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140cb1d90  game/misc/ChargenUtils.cpp:2198
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_ChargenUtils_lambda_5214f09a_operator_call {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS

class BGSTextureSet;

namespace BGSCharacterMorph {
struct Preset {
  BGSLocalizedString Name;
  BSFixedString cMorph;
  BGSTextureSet *pTextureSet;
  unsigned char cFlags;
  unsigned uiID;
};
} // namespace BGSCharacterMorph
template <class T> struct MorphArray : BSTArrayHeapAllocator, BSTArrayBase {
  bool empty() const { return size == 0; }
  T *begin() const { return empty() ? 0 : static_cast<T *>(data); }
  T *end() const { return empty() ? 0 : static_cast<T *>(data) + size; }
};
namespace BGSCharacterMorph {
struct Group {
  BSFixedString Name;
  MorphArray<Preset> PresetsA;
  MorphArray<unsigned> SlidersA;
  unsigned short usPresetMaskID;
};
} // namespace BGSCharacterMorph
typedef BGSCharacterMorph::Group Group;
typedef BGSCharacterMorph::Preset Preset;
struct PresetArray : MorphArray<Preset> {
  void *operator new(size_t size) throw() {
    return MemoryManager::Instance().Allocate(size, 0, false);
  }
  __forceinline explicit PresetArray(unsigned count) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    InitialReserve(allocator, count, sizeof(Preset));
  }
  unsigned BSTArray_BGSCharacterMorph_Preset_BSTArrayHeapAllocator_Add(const Preset &);
};
struct GroupMap {
  void *policy;
  unsigned capacity, freeCount, lastFree;
  void *sentinel;
  void *entries;
  bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BGSCharacterMorph_Group_ChargenUtils(void *, unsigned, const Group *const &,
                     PresetArray *const &, struct KeepPrevious &);
  void BSTScatterTableBase_Rehash_Preset();
};
struct KeepPrevious {};
extern void BSCRC32_GenerateCRC_uint64(unsigned &, uint64_t, unsigned);
inline unsigned HashGroup(const Group *group) {
  unsigned hash;
  BSCRC32_GenerateCRC_uint64(hash, reinterpret_cast<uint64_t>(group), 0);
  return hash;
}
struct ChargenMorphs {
  char characterData[0x2d8];
  MorphArray<const Group *> groups;
  void *mapPolicy;
  GroupMap presets;
};
struct CollectPresets {
  ChargenMorphs *morphs;
  struct SelectedGroup {
    // SetAt takes the original key by reference. Both passes read the same group.
    const Group *const &key;
    const Group &group;
    explicit SelectedGroup(const Group *const &source) : key(source), group(*source) {}
    __forceinline void Store(ChargenMorphs *const &morphs, PresetArray *ppresets) const {
      PresetArray *destination = ppresets;
      for (const Preset &preset : group.PresetsA)
        if (preset.cFlags & 1)
          destination->BSTArray_BGSCharacterMorph_Preset_BSTArrayHeapAllocator_Add(preset);
      GroupMap &map = morphs->presets;
      unsigned hash = HashGroup(&group);
      KeepPrevious handler;
      while (!map.BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BGSCharacterMorph_Group_ChargenUtils(map.entries, hash, key, ppresets, handler))
        map.BSTScatterTableBase_Rehash_Preset();
    }
  };
  unsigned operator()(const Group *apGroup) const;
};
// The callback receives its capture in the first argument and the group in the second.
// ChargenUtils <lambda_5214f09a63670a28d3049fe4f54db03c>::operator()
// src: PC_PDB_2019 0x140cb1d90
unsigned CollectPresets::operator()(const Group *apGroup) const {
  const SelectedGroup selected(apGroup);
  bool display = selected.group.SlidersA.size > 0;
  unsigned count = 0;
  for (const Preset &preset : selected.group.PresetsA) {
    if (preset.cFlags & 1) {
      display = true;
      ++count;
    }
  }
  if (display) {
    MorphArray<const Group *> &groups = morphs->groups;
    {
      BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&groups);
      unsigned index =
          groups.AddUninitialized(allocator, groups.capacity, sizeof(apGroup));
      if (index != ~0u)
        new (static_cast<const Group **>(groups.data) + index)
            const Group *(&selected.group);
    }
    if (count) {
      selected.Store(morphs, new PresetArray(count));
    }
  }
  return 1;
}
}   // namespace ns_ChargenUtils_lambda_5214f09a_operator_call
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140cb3ce0  bsresource/BSResourceEntryDB.h:1641
namespace ns_BSResource_EntryDB_BSTextureDB_DBTraits_DemandUserCreate_lambda_baecf9f4 {

extern unsigned int uiMaxNumberFaceGenDetailsTextures_uValue_str;


class NiTexture : public NiRefObject {
};

namespace BSTextureArray {
    class StaticTextureIndexed : public NiTexture {
    public:
        StaticTextureIndexed(unsigned int auiSize, unsigned int auiCount, bool abFlag);

        static void* operator new(size_t auiSize) {
            return MemoryManager::Instance().Allocate(auiSize, 0, false);
        }

        uint8_t pad10[0x78 - sizeof(NiTexture)];
    };
}

namespace BSTextureDB {
    struct DBTraits {
    };
}

namespace BSResource {
    struct EntryBase {
        uint8_t pad00[0x20];
    };

    struct EntryDBBaseUtil {
        enum RequestAction {
            kRequestAction_None = 0,
            kRequestAction_Create = 1
        };

        static RequestAction DemandUserCreateAction(EntryBase* apEntry);
        static void PostDemandEntryAction(EntryBase* apEntry);
    };

    template <class TData, class TCArgs>
    class Entry : public EntryBase {
    public:
        TData data;
    };

    template <class TTraits>
    class EntryDB {
    };

    template <class TTraits, class TDB>
    struct EntryDBTraits {
        struct CArgs {
        };
    };

    template <class TEntry, class TDB>
    class RHandleType {
    public:
        TEntry* pEntry;
    };
}

struct CreateStaticTextureLambda {
    int iType;

    BSTextureArray::StaticTextureIndexed* operator()() const {
        return new BSTextureArray::StaticTextureIndexed(uiMaxNumberFaceGenDetailsTextures_uValue_str, 1, iType == 1);
    }
};

// src: PC_PDB_2019 0x140cb3ce0
bool BSResource_EntryDB_BSTextureDB_DBTraits_DemandUserCreate_lambda_baecf9f4(
    BSResource::EntryDB<BSTextureDB::DBTraits>*,
    const BSResource::RHandleType<
        BSResource::Entry<
            NiPointer<NiTexture>,
            BSResource::EntryDBTraits<
                BSTextureDB::DBTraits,
                BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>,
        BSResource::EntryDB<BSTextureDB::DBTraits> >& arHandle,
    const CreateStaticTextureLambda& arCreate)
{
    bool bResult = false;
    if (arHandle.pEntry) {
        if (BSResource::EntryDBBaseUtil::DemandUserCreateAction(arHandle.pEntry) ==
            BSResource::EntryDBBaseUtil::kRequestAction_Create) {
            NiPointer<NiTexture> spData;
            spData = new BSTextureArray::StaticTextureIndexed(uiMaxNumberFaceGenDetailsTextures_uValue_str, 1, arCreate.iType == 1);
            arHandle.pEntry->data = spData;
            BSResource::EntryDBBaseUtil::PostDemandEntryAction(arHandle.pEntry);
            bResult = true;
        }
    }
    return bResult;
}

}   // namespace ns_BSResource_EntryDB_BSTextureDB_DBTraits_DemandUserCreate_lambda_baecf9f4

// @f4 0x140cb51c0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSFixedString_float_NoOpPreviousValueFunctor {
struct ScatterEntry {
    const FixedStr* key;
    uint32_t value;
    ScatterEntry* next;
    ScatterEntry(const FixedStr* newKey, const uint32_t& newValue, ScatterEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSFixedString_float(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, void* key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;
    bool SetAt(ScatterEntry* entries, uint32_t hash, const FixedStr* key, const uint32_t* value);
};

// src: PC_PDB_2019 0x140cb51c0
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t auiHashValue, const FixedStr* aKey, const uint32_t* aValue) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key->pData == aKey->pData) {
                    cur->value = *aValue;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSFixedString_float(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key->pData, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry(aKey, *aValue, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        new (entry) ScatterEntry(aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSFixedString_float_NoOpPreviousValueFunctor

// @f4 0x140cb5620  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BGSChargenUtils_AxisRemappingData_NoOpPreviousValueFunctor {
struct AxisRemappingData {
    uint32_t a, b, c, d, e, f;
};

struct ScatterEntry;
extern "C" void BSTScatterTableKernel_ConstructEntry_BGSChargenUtils(ScatterEntry* dst, ScatterEntry* next, const uint32_t* key, const AxisRemappingData* value);

struct ScatterEntry {
    uint32_t key;
    AxisRemappingData value;
    ScatterEntry* next;
    __forceinline ScatterEntry(ScatterEntry* nextEntry, const uint32_t& newKey, const AxisRemappingData& newValue)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BGSChargenUtils(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;
    bool SetAt(ScatterEntry* entries, uint32_t hash, const uint32_t* key, const AxisRemappingData* value);
};

// src: PC_PDB_2019 0x140cb5620
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t auiHashValue, const uint32_t* aKey, const AxisRemappingData* aValue) {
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
                    cur->value = *aValue;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSChargenUtils(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry_BGSChargenUtils(freeEntry, entry->next, aKey, aValue);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry_BGSChargenUtils(entry, sentinel, aKey, aValue);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSChargenUtils_AxisRemappingData_NoOpPreviousValueFunctor

// @f4 0x142a9b210  game/misc/ChargenUtils.cpp:27
namespace ns_init_uiMaxNumberFaceGenDetailsTextures {
// src: PC_PDB_2019 0x142a9b210: uiMaxNumberFaceGenDetailsTextures. One definition, two functions: its dynamic initializer 0x142a9b210 and its atexit
// destructor 0x142bd75f0.
SettingT<INISettingCollection> uiMaxNumberFaceGenDetailsTextures("uiMaxNumberFaceGenDetailsTextures:FaceGen", 128u);
}   // namespace ns_init_uiMaxNumberFaceGenDetailsTextures

// @f4 0x142bd75f0
// src: PC_PDB_2019 0x142a9b210: uiMaxNumberFaceGenDetailsTextures. One definition, two functions: its dynamic initializer 0x142a9b210 and its atexit
// destructor 0x142bd75f0.
SettingT<INISettingCollection> uiMaxNumberFaceGenDetailsTextures("uiMaxNumberFaceGenDetailsTextures:FaceGen", 128u);
