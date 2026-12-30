// src/f4staging/f4blk_1400c0000_5_o2_mbsscraparray-bstarrayheap-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSExtraData.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <new>

// @f4 0x1400c5560
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1400c5560 {
// ExtraKeywords::LoadGame: reads the saved keyword overrides back into the sorted override array under the write lock.
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class BSReadWriteLock
{
public:
    void LockForWrite();
    void UnlockWrite();

    uint32_t uiWriterThread;
    volatile uint32_t uiLock;
};

// holds a write lock for a scope
class BSAutoWriteLock
{
public:
    explicit BSAutoWriteLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock()
    {
        if (pLock)
            pLock->UnlockWrite();
    }

    BSReadWriteLock* pLock;
};

template <class T1, class T2>
struct BSTTuple
{
    BSTTuple(const T1& aFirst, const T2& aSecond) : first(aFirst), second(aSecond) {}
    BSTTuple(const BSTTuple& arOther) : first(arOther.first), second(arOther.second) {}

    T1 first;
    T2 second;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArray(uint32_t auiReserve)
    {
        InitialReserve(BSTArrayAllocatorFunctor<Allocator>(this), auiReserve, sizeof(T));
    }
    ~BSTArray()
    {
        if (this->QBuffer())
        {
            this->Deallocate();
            size = 0;
        }
    }

    uint32_t QSize() const { return size; }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
    T GetAt(uint32_t auiIndex) const { return static_cast<const T*>(this->data)[auiIndex]; }

    void Clear()
    {
        if (this->QBuffer())
            size = 0;
    }

    // sets the item count, growing the block when it is too small (the new items are not constructed)
    void SetSize(uint32_t auiSize)
    {
        if (auiSize && auiSize != size && auiSize > this->QAllocSize())
        {
            bool bResult = !this->QAllocSize() ? this->Allocate(auiSize, sizeof(T)) : this->Reallocate(auiSize, size, 0, 0, sizeof(T));
            if (!bResult)
                return;
        }
        size = auiSize;
    }

    uint32_t Add(const T& arItem)
    {
        uint32_t uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->QAllocSize(), sizeof(T));
        if (uiIndex != (uint32_t)-1)
        {
            T* pItem = static_cast<T*>(this->QBuffer()) + uiIndex;
            if (pItem)
                new (pItem) T(arItem);
        }
        return uiIndex;
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    BSScrapArray(uint32_t auiReserve) : BSTArray<T, BSScrapArrayAllocator>(auiReserve) {}
};

template <class T, class Compare, class Allocator>
uint32_t ArrayPartitionRecursive(BSTArray<T, Allocator>& arArray, const Compare& aCompare, uint32_t auiLow, uint32_t auiHigh);
template <class T, class Compare, class Allocator>
void ArrayQuickSortRecursive(BSTArray<T, Allocator>& arArray, const Compare& aCompare, uint32_t auiLow, uint32_t auiHigh);

// the top level of ArrayQuickSortRecursive, which the game's code inlines here
template <class T, class Compare, class Allocator>
inline void ArrayQuickSort(BSTArray<T, Allocator>& arArray, const Compare& aCompare)
{
    if (arArray.QSize() > 1)
    {
        uint32_t uiHigh = arArray.QSize() - 1;
        uint32_t uiLow = 0;
        if (uiLow < uiHigh)
        {
            uint32_t uiPivot = ArrayPartitionRecursive<T, Compare, Allocator>(arArray, aCompare, uiLow, uiHigh);
            if (uiPivot > uiLow)
                ArrayQuickSortRecursive<T, Compare, Allocator>(arArray, aCompare, uiLow, uiPivot - 1);
            if (uiPivot < arArray.QSize() - 1)
                ArrayQuickSortRecursive<T, Compare, Allocator>(arArray, aCompare, uiPivot + 1, uiHigh);
        }
    }
}

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class TESForm : public BaseFormComponent
{
public:
    static TESForm* GetFormByNumericID(uint32_t auiFormID);
};

class BGSKeyword : public TESForm
{
};

class BGSLoadGameBuffer
{
public:
    bool LoadFormID(uint32_t& auiFormID);
    uint32_t LoadVariableSizedValue();
    void LoadDataEndian(void* apData, uint32_t auiSize, uint32_t auiCount);

    // loads a form ID and looks the form up
    template <class T>
    void LoadFormPointer(T*& arpForm)
    {
        uint32_t uiFormID = 0;
        LoadFormID(uiFormID);
        arpForm = dynamic_cast<T*>(TESForm::GetFormByNumericID(uiFormID));
    }
};

typedef BSTTuple<const BGSKeyword*, bool> KeywordOverride;

// `anonymous namespace'::KeywordComparator
int FUN_1400c9980(const KeywordOverride& arLeft, const KeywordOverride& arRight);

class ExtraKeywords : public BSExtraData
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer) throw();

    BSTArray<KeywordOverride, BSTArrayHeapAllocator> Overrides;   // 18
    BSReadWriteLock KeywordLock;                                   // 30
};

// src: PC_PDB_2019 0x1400c5560
void ExtraKeywords::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer) throw()
{
    BSAutoWriteLock kLock(&KeywordLock);
    BSScrapArray<const BGSKeyword*> overrideKeywords(16);
    BSScrapArray<bool> overrideValues(16);
    Overrides.Clear();

    uint32_t uiKeywordCount = apLoadGameBuffer->LoadVariableSizedValue();
    overrideKeywords.SetSize(uiKeywordCount);
    for (uint32_t i = 0; i < uiKeywordCount; ++i)
        apLoadGameBuffer->LoadFormPointer(overrideKeywords[i]);

    uint32_t uiValueCount = apLoadGameBuffer->LoadVariableSizedValue();
    overrideValues.SetSize(uiValueCount);
    for (uint32_t i = 0; i < uiValueCount; ++i)
        apLoadGameBuffer->LoadDataEndian(&overrideValues[i], 1, 1);

    const BSScrapArray<const BGSKeyword*>& kKeywords = overrideKeywords;
    const BSScrapArray<bool>& kValues = overrideValues;
    uint32_t uiCount = kKeywords.QSize() < kValues.QSize() ? kKeywords.QSize() : kValues.QSize();
    for (uint32_t i = 0; i < uiCount; ++i)
    {
        const BGSKeyword* pKeyword = kKeywords.GetAt(i);
        if (pKeyword)
            Overrides.Add(KeywordOverride(pKeyword, kValues.GetAt(i)));
    }
    ArrayQuickSort(Overrides, FUN_1400c9980);
}
}   // namespace f4m_1400c5560
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
