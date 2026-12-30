// src/f4staging/f4blk_1400c0000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSExtraData.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSScrapArray.h"
#include "TESForm.h"
#include "BSSpinLock.h"
#include "NiRefObject.h"
#include <intrin.h>

// @f4 0x1400c5250
namespace f4m_1400c5250 {
class BGSKeyword;

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

    unsigned int uiWriterThread;
    unsigned int uiLock;
};

class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock) {
            pLock->UnlockRead();
        }
    }

    BSReadWriteLock* pLock;
};

typedef BSTTuple<const BGSKeyword*, bool> KeywordOverride;

// `anonymous namespace'::KeywordComparator in ExtraDataObjects.cpp
int FUN_1400c99c0(const BGSKeyword* apKeyword, const KeywordOverride& arOverride);

class ExtraKeywords : public BSExtraData {
public:
    bool GetOverride(const BGSKeyword& arKeyword, bool& arKeywordAdded) const;

    BSTArray<KeywordOverride, BSTArrayHeapAllocator> Overrides;
    mutable BSReadWriteLock KeywordLock;
};

// Index of the first element not less than the key; abFound tells whether that element equals the key.
template <class T, class Allocator, class Key, class Compare>
inline uint32_t SortedSearch(const BSTArray<T, Allocator>& arArray, const Key& aKey, Compare aCompare, bool& abFound)
{
    int iFound = -1;
    abFound = false;
    int iLow = 0;
    if (arArray.size) {
        int iHigh = arArray.size - 1;
        while (iLow <= iHigh && iFound == -1) {
            int iMid = iLow + ((iHigh - iLow) >> 1);
            int iCompare = aCompare(aKey, static_cast<const T*>(arArray.data)[static_cast<uint32_t>(iMid)]);
            if (iCompare > 0) {
                iLow = iMid + 1;
            } else if (iCompare < 0) {
                iHigh = iMid - 1;
            } else {
                iFound = iMid;
                abFound = true;
            }
        }
    }
    if (iFound == -1) {
        iFound = iLow;
    }
    return iFound;
}

// src: PC_PDB_2019 0x1400c5250
bool ExtraKeywords::GetOverride(const BGSKeyword& arKeyword, bool& arKeywordAdded) const
{
    BSAutoReadLock kLock(&KeywordLock);

    bool bFound;
    const uint32_t uiLow = SortedSearch(Overrides, &arKeyword, FUN_1400c99c0, bFound);
    // The index of the entry, or 0xFFFFFFFF. The test below is on the expression itself, not on uiIndex.
    const uint32_t uiIndex = (bFound ? uiLow : 0xFFFFFFFF);
    if ((bFound ? uiLow : 0xFFFFFFFF) != 0xFFFFFFFF) {
        arKeywordAdded = !static_cast<const KeywordOverride*>(Overrides.data)[uiIndex].second;
        return uiIndex != 0xFFFFFFFF;
    }
    return uiIndex != 0xFFFFFFFF;
}
}   // namespace f4m_1400c5250

// @f4 0x1400c5350
namespace f4m_1400c5350 {
struct Object_1400c5350
{
    uint64_t unk00;                      
};

struct OverrideEntry_1400c5350
{
    void* keyword;                       
    bool applied;                        
};

struct OverrideArray_1400c5350
{
    OverrideEntry_1400c5350* data;       
    uint64_t unk08;                      
    uint32_t size;                       
    uint32_t unk14;                      
};

struct ExtraKeywordsState_1400c5350
{
    uint64_t unk00;                      
    uint64_t unk08;                      
    uint64_t unk10;                      
    OverrideArray_1400c5350 overrides;   
    Object_1400c5350 lock;        
};

void FUN_141b10930(Object_1400c5350* lock);
void FUN_141b10bf0(Object_1400c5350* lock);
int FUN_1400c99c0(void* keyword, const OverrideEntry_1400c5350* entry);

struct ReadLockGuard_1400c5350
{
    Object_1400c5350* lock;

    explicit ReadLockGuard_1400c5350(Object_1400c5350& target) : lock(&target)
    {
        FUN_141b10930(lock);
    }

    ~ReadLockGuard_1400c5350()
    {
        if (lock)
            FUN_141b10bf0(lock);
    }
};


// src: PC_PDB_2019 0x1400c5350
bool FUN_1400c5350(ExtraKeywordsState_1400c5350* self, void* arKeyword, bool aAlreadyFound)
{
    ReadLockGuard_1400c5350 guard(self->lock);

    uint32_t size = self->overrides.size;
    int index = -1;
    bool found = false;
    int low = 0;

    if (size != 0)
    {
        int high = (int)size - 1;
        {
            while (low <= high && index == -1)
            {
                int mid = low + ((high - low) >> 1);
                int compare = FUN_1400c99c0(arKeyword, &self->overrides.data[(uint32_t)mid]);
                if (compare > 0)
                    low = mid + 1;
                else if (compare < 0)
                    high = mid - 1;
                else
                {
                    index = mid;
                    found = true;
                }
            }
        }
    }
    if (index == -1)
        index = low;

    unsigned int match = found ? index : -1;
    if (match == -1)
    {
        if (aAlreadyFound)
            return true;
    }
    else if (!(&self->overrides.data[match].applied)[0])
    {
        return true;
    }
    return false;
}
}   // namespace f4m_1400c5350

// @f4 0x1400c5450
namespace f4m_1400c5450 {
class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

    uint32_t writerThread;
    uint32_t lockCount;
};

class BSAutoReadLock {
public:
    BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    struct const_iterator {
        const T* ptr;
        const_iterator(const T* p) : ptr(p) {}
        bool operator!=(const const_iterator& o) const { return ptr != o.ptr; }
        const_iterator& operator++() { ++ptr; return *this; }
        const T* operator->() const { return ptr; }
    };

    const_iterator begin() const
    {
        const T* p = 0;
        if (this->size)
            p = static_cast<const T*>(this->data);
        return const_iterator(p);
    }

    const_iterator end() const
    {
        return const_iterator(!this->size ? 0 : static_cast<const T*>(this->data) + this->size);
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
};

template <class T, class Allocator>
unsigned int AddUnique(BSTArray<T, Allocator>& arArray, const T& arItem);

template <class T, class Allocator, class U>
bool RemoveFirstEqualFast(BSTArray<T, Allocator>& arArray, const U& arItem);

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

class BGSKeyword;

class ExtraKeywords : public BSExtraData {
public:
    BSTArray<BSTTuple<const BGSKeyword*, bool>, BSTArrayHeapAllocator> Overrides;
    mutable BSReadWriteLock KeywordLock;

    void ApplyOverrides(BSScrapArray<const BGSKeyword*>& arOutKeywords) const;
};

// src: PC_PDB_2019 0x1400c5450
void ExtraKeywords::ApplyOverrides(BSScrapArray<const BGSKeyword*>& arOutKeywords) const
{
    BSAutoReadLock lock(&KeywordLock);
    BSTArray<BSTTuple<const BGSKeyword*, bool>, BSTArrayHeapAllocator>::const_iterator it = Overrides.begin();
    BSTArray<BSTTuple<const BGSKeyword*, bool>, BSTArrayHeapAllocator>::const_iterator end = Overrides.end();
    for (; it != end; ++it) {
        if (it->first) {
            if (it->second)
                RemoveFirstEqualFast(arOutKeywords, it->first);
            else
                AddUnique(arOutKeywords, it->first);
        }
    }
}
}   // namespace f4m_1400c5450

// @f4 0x1400c58a0
namespace f4m_1400c58a0 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

class BGSKeyword : public TESForm {
};

class ScrapHeap;

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 BSScrapArrayAllocator
class BSScrapArrayAllocator {
public:
    void Deallocate();

    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown1400c58a0Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// BSTArrayBase constructor, InitialReserve and destructor.  src: f4decomp_symbols.json
void FUN_141b10d00(BSTArrayBase* base) throw();
bool FUN_141b10d50(BSTArrayBase* base, Unknown1400c58a0Functor& functor, uint32_t count, uint32_t itemSize) throw();
void FUN_141b10fc0(BSTArrayBase* base) throw();

// A BSScrapArray<T> reserved for a number of items.  src: PC_PDB_2019 (BSScrapArray layout)
template <class T>
struct Unknown1400c58a0ScrapArray {
    explicit Unknown1400c58a0ScrapArray(uint32_t count)
    {
        allocator.pScrapHeap = nullptr;
        allocator.pBuffer = nullptr;
        allocator.uiAllocSize = 0;
        FUN_141b10d00(&base);
        Unknown1400c58a0Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &allocator;
        FUN_141b10d50(&base, functor, count, sizeof(T));
    }
    ~Unknown1400c58a0ScrapArray()
    {
        if (allocator.pBuffer) {
            allocator.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
    }

    T* Data() const { return static_cast<T*>(allocator.pBuffer); }

    void Add(const T& item)
    {
        Unknown1400c58a0Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.uiAllocSize, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = Data() + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// The engine's reader/writer lock.  src: PC_PDB_2019 BSReadWriteLock, f4decomp_symbols.json
class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

    uint32_t uiWriterThread;
    uint32_t uiLock;
};

// Locks a BSReadWriteLock for reading.  src: PC_PDB_2019 (BSAutoLockReadLockPolicy)
template <class T>
struct BSAutoLockReadLockPolicy {
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};

// The block a save buffer writes into.  src: PC_PDB_2019 BGSSaveLoadBuffer
struct BGSSaveLoadBuffer {
    uint8_t* pBuffer;
};

// The buffer one form's save data is written to.  src: PC_PDB_2019 BGSSaveGameBuffer
class BGSSaveGameBuffer {
public:
    virtual ~BGSSaveGameBuffer();

    void SaveVariableSizedValue(uint32_t auiValue);
    void SaveFormID(const TESForm* apForm, uint32_t auiFlags);

    void SaveByte(uint8_t value)
    {
        uint32_t newPosition = iBufferPosition + 1;
        if (newPosition > iBufferSize) {
            ExpandBuffer(newPosition);
        }
        Buffer.pBuffer[iBufferPosition] = value;
        iBufferPosition = newPosition;
    }

    BGSSaveLoadBuffer Buffer;
    uint32_t iBufferSize;
    uint32_t iBufferPosition;

protected:
    void ExpandBuffer(uint32_t auiSize);
};

// A pair.  src: PC_PDB_2019 BSTTuple
template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

// The keywords of a heap BSTArray.  src: PC_PDB_2019 (BSTArray layout)
struct Unknown1400c58a0KeywordArray {
    BSTTuple<const BGSKeyword*, bool>* Data() const { return static_cast<BSTTuple<const BGSKeyword*, bool>*>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// src: PC_PDB_2019 ExtraKeywords
class ExtraKeywords : public BSExtraData {
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    Unknown1400c58a0KeywordArray Overrides;
    mutable BSReadWriteLock KeywordLock;
};

// Saves the overridden keywords: their count and form ids, then the count and the value of each.
// src: PC_PDB_2019 0x1400c58a0
void ExtraKeywords::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
{
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> guard(KeywordLock);
    Unknown1400c58a0ScrapArray<const BGSKeyword*> overrideKeywords(Overrides.base.size);
    Unknown1400c58a0ScrapArray<bool> overrideValues(Overrides.base.size);
    for (uint32_t i = 0; i < Overrides.base.size; ++i) {
        if (Overrides.Data()[i].first) {
            overrideKeywords.Add(Overrides.Data()[i].first);
            overrideValues.Add(Overrides.Data()[i].second);
        }
    }
    uint32_t keywordCount = overrideKeywords.base.size;
    apSaveGameBuffer->SaveVariableSizedValue(keywordCount);
    for (uint32_t i = 0; i < keywordCount; ++i) {
        apSaveGameBuffer->SaveFormID(overrideKeywords.Data()[i], 0);
    }
    uint32_t valueCount = overrideValues.base.size;
    apSaveGameBuffer->SaveVariableSizedValue(valueCount);
    for (uint32_t i = 0; i < valueCount; ++i) {
        apSaveGameBuffer->SaveByte(overrideValues.Data()[i]);
    }
}
}   // namespace f4m_1400c58a0

// @f4 0x1400c5d10
namespace f4m_1400c5d10 {
// src: PC_PDB_2019 0x1400c5d10 (function name, parameter name)
// src: PDB 1.10.155 (class, member, method and parameter names, slots, bases, layouts, the save helpers' layering)

class TESObjectREFR;

// src: PDB 1.10.155 (IncRefCount, DecRefCount, QHandleEntryIndex): the low ten bits of the count word are the
// references, which the game's own copy of DecRefCount (0x14000aa20) tests, the bits from 11 up the object's handle entry
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    unsigned int QHandleEntryIndex() const { return m_uiRefCount >> 11; }

    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3FF) == 0)
            DeleteThis();
    }
};

// src: PDB 1.10.155 (member, the constructor, the destructor, operator= and its parameter, the conversion and
// operator->)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    // takes a reference to the new object before it lets go of the old one
    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PDB 1.10.155 (member, IsBitwiseNull, SetBitwiseNull, QIndex, QAge): the index in the low bits, the age above it
template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    bool IsBitwiseNull() const { return iBits == 0; }
    void SetBitwiseNull() { iBits = 0; }
    unsigned int QIndex() const { return iBits & ((1 << IndexBits) - 1); }
    unsigned int QAge() const { return iBits & (((1 << AgeBits) - 1) << IndexBits); }

    unsigned int iBits;
};

template <class T, class Untyped>
class BSPointerHandle : public Untyped
{
};

// src: PDB 1.10.155 (Entry with its members, IsValid, IsInUse, QAge)
template <class Handle>
class BSPointerHandleManager
{
public:
    class Entry
    {
    public:
        // in use (bit 26) and of the handle's age
        bool IsValid(unsigned int auiAge) const { return IsInUse() && QAge() == auiAge; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3E00000; }

        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5>>::HandleEntries (src: PDB 1.10.155), the handle table: one
// instance of a class-template static the shared map does not name, read through its placeholder
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

class HandleManager;

// src: PDB 1.10.155 (GetSmartPointer and its parameters)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // the object a handle names, counted; a handle whose entry is free, of another age or of another object is
    // cleared
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle,
                                NiPointer<T>& spSmartPointerOut)
    {
        if (!aHandle.IsBitwiseNull())
        {
            unsigned int uiIndex = aHandle.QIndex();
            unsigned int uiAge = aHandle.QAge();
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[uiIndex];
            spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
            if (!rEntry.IsValid(uiAge) || spSmartPointerOut->QHandleEntryIndex() != uiIndex)
            {
                aHandle.SetBitwiseNull();
                spSmartPointerOut = 0;
            }
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
};

// src: PDB 1.10.155 (base, the constructor from a handle and its parameter): the reference the handle names, or none
template <class Interface>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR>
{
public:
    BSPointerHandleSmartPointer(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        Interface::GetSmartPointer(ahHandle, *this);
    }
};

// src: PDB 1.10.155 (the virtual destructor; the size, 0x20)
class TESForm
{
public:
    virtual ~TESForm();

private:
    uint8_t unknown008[0x18];
};

// src: PDB 1.10.155 (bases)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: PDB 1.10.155 (member)
class BGSSaveLoadBuffer
{
public:
    char* pBuffer;
};

// src: PDB 1.10.155 (members, the virtual destructor, SaveDataEndian, ExpandBuffer, SaveFormID, the SaveFormID template
// for a handle with its local spForm, the SaveData overload used here and SaveSimpleData, with their parameters);
// SaveData writes a value of its own size directly and hands any other size to SaveDataEndian, and SaveSimpleData grows
// the buffer when needed; the handle overload resolves the handle and saves the form it names, as the game's own copies
// of them do (SaveData for char 0x1400b5790; SaveSimpleData<char> 0x1400a7910; SaveFormID<TESObjectREFR,
// BSUntypedPointerHandle<21,5> > 0x140009fb0)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiElementSize,
                        unsigned int aiUnusuedMetaDataArg);

    void SaveData(const char* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(char))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(char), aiUnusuedMetaDataArg);
    }
    void SaveFormID(const TESForm* apForm, unsigned int aiUnusuedMetaDataArg);

    template <class T, class Untyped>
    void SaveFormID(BSPointerHandle<T, Untyped> ahHandle, unsigned int aiUnusuedMetaDataArg)
    {
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<T, HandleManager> > spForm(ahHandle);
        SaveFormID(spForm, aiUnusuedMetaDataArg);
    }

    template <class T>
    void SaveSimpleData(T aData)
    {
        unsigned int newPosition = iBufferPosition + sizeof(T);
        if (newPosition > iBufferSize)
            ExpandBuffer(newPosition);
        *reinterpret_cast<T*>(Buffer.pBuffer + iBufferPosition) = aData;
        iBufferPosition = newPosition;
    }

protected:
    void ExpandBuffer(unsigned int);

    BGSSaveLoadBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

// src: PDB 1.10.155 (base)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
};

class TESRace;

// src: PDB 1.10.155 (base, members, SaveGame; the size, 0x30)
class ExtraPowerArmor : public BSExtraData
{
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

private:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hArmorFurniture;
    unsigned int uiArmorFurnitureCollisionGroup;
    TESRace* pArmorRace;
    char cState;
    bool bAllowExit;
};

// Saves the power armor furniture the extra data's handle names (none when the handle is stale), then the armor's
// state. The metadata argument is unused by these writes and the game's code shows no value for it: written 0.
void ExtraPowerArmor::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    apSaveGameBuffer->SaveFormID(hArmorFurniture, 0);
    apSaveGameBuffer->SaveData(&cState, sizeof(cState), 0);
}
}   // namespace f4m_1400c5d10
