#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include <new>
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSSimpleList.h"
#include "TESForm.h"
#include "MemoryManager.h"
#include "shared/BSIntToType.h"

static inline size_t BSstrlen(const char* apString)
{
    return strlen(apString);
}

static inline int BSstrcpy(char* apDest, size_t auiSize, const char* apSrc)
{
    return strcpy_s(apDest, auiSize, apSrc);
}

static inline int BSstrcat(char* apDest, size_t auiSize, const char* apSrc)
{
    return strcat_s(apDest, auiSize, apSrc);
}

static inline int BSstrnicmp(const char* apStr1, const char* apStr2, size_t auiCount)
{
    return _strnicmp(apStr1, apStr2, auiCount);
}

int BSsprintf(char* apBuffer, unsigned __int64 auiSize, const char* apFormat, ...);
enum PROCESS_TYPE
{
    PROCESS_TYPE_NONE = -1,
    PROCESS_TYPE_HIGH = 0,
    PROCESS_TYPE_MIDDLE_HIGH = 1,
    PROCESS_TYPE_MIDDLE_LOW = 2,
    PROCESS_TYPE_LOW = 3,
    PROCESS_TYPE_COUNT = 4
};

class TESBoundObject : public TESForm
{
};

class TESObjectREFR : public TESForm
{
public:
    TESBoundObject* GetOriginalObjectReference() const;
};

class Actor : public TESObjectREFR
{
public:
    PROCESS_TYPE Actor_GetProcessLevel_() const;
};

static inline Actor* FormIsActor(TESForm* apForm)
{
    return apForm->cFormType == 0x41 ? reinterpret_cast<Actor*>(apForm) : 0;
}

class BGSChangeFlags
{
public:
    BGSChangeFlags() : iFlags(0) {}
    BGSChangeFlags(int aiFlags) : iFlags(aiFlags) {}
    bool CheckFlags(int aiFlags) const { return (iFlags & aiFlags) != 0; }
    void AddFlags(int aiFlags) { iFlags |= aiFlags; }
    operator int() const { return iFlags; }
    static const char* GetFlagName(int aiFlag, unsigned int auiFormType, bool abLongName);

    int iFlags;
};

enum INITIAL_DATA_TYPE {};

enum SAVE_GAME_DEBUG_FLAGS
{
    SAVE_GAME_DEBUG_STANDARD = 1,
    SAVE_GAME_DEBUG_UNLOADED_FORMS = 2,
    SAVE_GAME_DEBUG_BASE_OBJECTS = 4
};

class BGSSaveFormBuffer;

class BGSSaveLoadInitialData
{
public:
    static INITIAL_DATA_TYPE SaveInitialData(BGSSaveFormBuffer* apBuffer, TESForm* apForm, BGSChangeFlags aChangeFlags);
};


namespace BSCRC32
{
    void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiValue, unsigned int auiStartValue);

    template <class T>
    unsigned int CRC(const T& arData, unsigned int auiStartValue, BSIntToType<8>)
    {
        unsigned int uiCRC;
        GenerateCRC(uiCRC, reinterpret_cast<const unsigned __int64&>(arData), auiStartValue);
        return uiCRC;
    }

    template <class T>
    unsigned int CRC(const T& arData, unsigned int auiStartValue = 0)
    {
        return CRC(arData, auiStartValue, BSIntToType<sizeof(T)>());
    }
}

namespace BSTArrayInternal
{
    void SwapElements(void* apFirst, void* apSecond, void* apTemp, unsigned int auiSize);
}

class NiBinaryStream
{
public:
    virtual ~NiBinaryStream();
    virtual operator bool() const = 0;
    virtual void Seek(__int64 aiNumBytes) = 0;
    virtual unsigned __int64 GetPosition() const;
    virtual void GetBufferInfo(void* arInfo);
    virtual unsigned __int64 DoRead(void* apvBuffer, unsigned __int64 auiBytes) = 0;
    virtual unsigned __int64 DoWrite(const void* apvBuffer, unsigned __int64 auiBytes) = 0;

    unsigned __int64 Write(const void* apvBuffer, unsigned __int64 auiBytes)
    {
        unsigned __int64 uiBytesWritten = DoWrite(apvBuffer, auiBytes);
        m_uiAbsoluteCurrentPos += uiBytesWritten;
        return uiBytesWritten;
    }

    unsigned __int64 m_uiAbsoluteCurrentPos;
};

class BSFile : public NiBinaryStream
{
};

struct BGSSaveLoadFormHeader
{
    unsigned char cFormIDIndex[3];
    BGSChangeFlags iChangeFlags;
    unsigned char cFormInfo;
    unsigned char cVersion;
};

class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();
    virtual TESForm* GetForm();
    virtual TESObjectREFR* GetReference();
    virtual Actor* GetActor();

    void ClearPosition() { iBufferPosition = 0; }
    unsigned int GetBufferPosition() const { return iBufferPosition; }

    void* pBuffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    BGSSaveFormBuffer();
    void SetHeader(unsigned int auiFormID, BGSChangeFlags aChangeFlags, ENUM_FORM_ID aeFormType, unsigned char acVersion);
    void SetForm(TESForm* apForm) { pForm = apForm; }

    BGSSaveLoadFormHeader Header;
    TESForm* pForm;
};

class BGSSaveLoadManager
{
public:
    unsigned char GetMinorVersion();
};

extern BGSSaveLoadManager* pSaveLoadManager_;

struct SavedFormData
{
    unsigned int iFormID;
    BGSChangeFlags iChangeFlags;
    unsigned int iSize;
    unsigned int uiCompressedSize;
    unsigned int iOverhead;
    unsigned int iDebugOverhead;
    TESForm* pForm;
    unsigned char cVersion;
    bool bUnloaded;

    unsigned int GetTotalSize() const { return iSize + (iOverhead + iDebugOverhead); }
    unsigned int GetTotalCompressedSize() const { return uiCompressedSize + (iOverhead + iDebugOverhead); }
    void GetFormName(char* apBuffer, unsigned int auiSize);
};

struct MiscSaveStat
{
    char pName[260];
    unsigned int iSize;
    unsigned int iDebugOverhead;

    unsigned int GetTotalSize() const { return iDebugOverhead + iSize; }
};

class SizeTracker
{
public:
    SizeTracker()
        : iCount(0)
        , iTotalDataSize(0)
        , iTotalCompressedSize(0)
        , iTotalOverhead(0)
        , iTotalDebugOverhead(0)
        , iMinSize(0xffffffff)
        , iMaxSize(0)
    {
    }

    void AddSize(unsigned int aiDataSize, unsigned int aiCompressedSize, unsigned int aiOverhead, unsigned int aiDebugOverhead)
    {
        ++iCount;
        iTotalDataSize += aiDataSize;
        iTotalCompressedSize += aiCompressedSize;
        iTotalOverhead += aiOverhead;
        iTotalDebugOverhead += aiDebugOverhead;
        unsigned int uiSize = aiCompressedSize + aiOverhead + aiDebugOverhead;
        if (uiSize < iMinSize)
            iMinSize = uiSize;
        if (uiSize > iMaxSize)
            iMaxSize = uiSize;
    }

    unsigned int GetTotalSize() const { return iTotalDataSize + iTotalOverhead + iTotalDebugOverhead; }
    unsigned int GetTotalCompressedSize() const { return iTotalCompressedSize + iTotalOverhead + iTotalDebugOverhead; }
    float GetAverageSize() const { return static_cast<float>(GetTotalSize()) / static_cast<float>(iCount); }

    unsigned int iCount;
    unsigned int iTotalDataSize;
    unsigned int iTotalCompressedSize;
    unsigned int iTotalOverhead;
    unsigned int iTotalDebugOverhead;
    unsigned int iMinSize;
    unsigned int iMaxSize;
};

struct BGSChangeFlagStats
{
    BGSChangeFlagStats(unsigned int auiFlag = 0) : uiFlag(auiFlag), uiCount(0), uiSize(0) {}
    bool operator>(const BGSChangeFlagStats& arOther) const { return uiSize > arOther.uiSize; }

    unsigned int uiFlag;
    unsigned int uiCount;
    unsigned int uiSize;
};

struct BGSSaveLoadBaseObjectStats
{
    BGSSaveLoadBaseObjectStats(TESForm* apBaseObject = 0)
        : pBaseObject(apBaseObject), uiCount(0), uiSize(0), iChangeFlags(0) {}
    bool operator>(const BGSSaveLoadBaseObjectStats& arOther) const { return uiSize > arOther.uiSize; }

    TESForm* pBaseObject;
    unsigned int uiCount;
    unsigned int uiSize;
    BGSChangeFlags iChangeFlags;
};

template <class TElement, class TArrayAllocator>
class BSTArray : public TArrayAllocator, public BSTArrayBase
{
public:
    BSTArray() {}
    BSTArray(unsigned int auiReserveSize)
    {
        InitialReserve(auiReserveSize);
    }
    ~BSTArray() { Clear(true); }

    TElement& operator[](unsigned int auiIndex) { return static_cast<TElement*>(this->QBuffer())[auiIndex]; }
    const TElement& operator[](unsigned int auiIndex) const { return this->QBuffer()[auiIndex]; }
    const TElement& GetAt(unsigned int auiIndex) const { return static_cast<const TElement*>(this->QBuffer())[auiIndex]; }

    void Swap(unsigned int auiIndex1, unsigned int auiIndex2)
    {
        unsigned char temp[sizeof(TElement)];
        TElement* pData = static_cast<TElement*>(this->QBuffer());
        BSTArrayInternal::SwapElements(&pData[auiIndex1], &pData[auiIndex2], temp, sizeof(TElement));
    }

    void DestructItems(unsigned int auiStartIndex, unsigned int auiCount)
    {
        TElement* pItems = static_cast<TElement*>(this->QBuffer()) + auiStartIndex;
        for (unsigned int i = 0; i < auiCount; ++i)
            pItems[i].~TElement();
    }

    void Clear(bool abFreeMemory)
    {
        if (this->QBuffer())
        {
            DestructItems(0, this->size);
            if (abFreeMemory)
                this->Deallocate();
            this->size = 0;
        }
    }

    bool InitialReserve(unsigned int auiCount)
    {
        BSTArrayAllocatorFunctor<TArrayAllocator> functor(this);
        return BSTArrayBase::InitialReserve(functor, auiCount, sizeof(TElement));
    }

    unsigned int AddUninitialized()
    {
        BSTArrayAllocatorFunctor<TArrayAllocator> functor(this);
        return BSTArrayBase::AddUninitialized(functor, this->QAllocSize(), sizeof(TElement));
    }

    unsigned int Add(TElement&& amValue)
    {
        unsigned int uiIndex = AddUninitialized();
        TElement* pSlot = static_cast<TElement*>(this->QBuffer()) + uiIndex;
        if (pSlot)
            new (pSlot) TElement(amValue);
        return uiIndex;
    }

    unsigned int Add(const TElement& arValue)
    {
        unsigned int uiIndex = AddUninitialized();
        if (uiIndex != 0xffffffff)
        {
            TElement* pSlot = static_cast<TElement*>(this->QBuffer()) + uiIndex;
            if (pSlot)
                new (pSlot) TElement(arValue);
        }
        return uiIndex;
    }
};

template <class TElement>
class BSScrapArray : public BSTArray<TElement, BSScrapArrayAllocator>
{
public:
    BSScrapArray() {}
    BSScrapArray(unsigned int auiReserveSize) : BSTArray<TElement, BSScrapArrayAllocator>(auiReserveSize) {}
};

template <class TElement>
struct ArrayQuickSortFunctor
{
    bool operator()(const TElement& arLeft, const TElement& arRight) const { return arLeft > arRight; }
};

template <class TElement, class TSortFunctor, class TArrayAllocator>
unsigned int ArrayQuickSortPartition(BSTArray<TElement, TArrayAllocator>& arArray, const TSortFunctor& arFunctor, unsigned int auiLo, unsigned int auiHi);

template <class TElement, class TSortFunctor, class TArrayAllocator>
void ArrayQuickSortRecursive(BSTArray<TElement, TArrayAllocator>& arArray, const TSortFunctor& arFunctor, unsigned int auiLo, unsigned int auiHi)
{
    if (auiLo < auiHi)
    {
        unsigned int uiPivot = ArrayQuickSortPartition(arArray, arFunctor, auiLo, auiHi);
        if (uiPivot != 0)
            ArrayQuickSortRecursive(arArray, arFunctor, auiLo, uiPivot - 1);
        if (uiPivot < arArray.size - 1)
            ArrayQuickSortRecursive(arArray, arFunctor, uiPivot + 1, auiHi);
    }
}

template <class TElement, class TSortFunctor, class TArrayAllocator>
inline unsigned int ArrayQuickSortPartition(BSTArray<TElement, TArrayAllocator>& arArray, const TSortFunctor& arFunctor, unsigned int auiLo, unsigned int auiHi)
{
    const TElement& pivot = arArray[auiLo];
    unsigned int uiLo = auiLo;
    unsigned int uiHi = auiHi;
    while (uiLo < uiHi)
    {
        while (uiLo < uiHi && arFunctor(pivot, arArray[uiHi]))
            --uiHi;
        while (uiLo < uiHi && !arFunctor(pivot, arArray[uiLo]))
            ++uiLo;
        if (uiLo < uiHi)
            arArray.Swap(uiLo, uiHi);
    }
    arArray.Swap(auiLo, uiHi);
    return uiHi;
}

template <class TElement, class TSortFunctor, class TArrayAllocator>
inline void QuickSort(BSTArray<TElement, TArrayAllocator>& arArray, const TSortFunctor& arFunctor)
{
    if (arArray.size > 1)
        ArrayQuickSortRecursive(arArray, arFunctor, 0, arArray.size - 1);
}

template <class TElement, class TArrayAllocator>
inline void QuickSort(BSTArray<TElement, TArrayAllocator>& arArray)
{
    QuickSort(arArray, ArrayQuickSortFunctor<TElement>());
}

class BGSSaveLoadHistory
{
public:
    unsigned int GetCount() const { return Notes.size; }
    const char* GetNote(unsigned int auiIndex) const { return Notes.GetAt(auiIndex); }

    BSTArray<char*, BSTArrayHeapAllocator> Notes;
};

class BGSSaveLoadGame
{
public:
    BGSSaveLoadHistory* GetHistory() { return &History; }

    unsigned char pad_0000[0x320];
    BGSSaveLoadHistory History;
};

extern BGSSaveLoadGame* pSaveLoadGame_;

template <class TMapKey, class TMapValue>
struct NiTMapItem
{
    NiTMapItem* m_pkNext;
    TMapKey m_key;
    TMapValue m_val;
};

template <class TMapKey, class TMapValue>
class NiTMapBase
{
public:
    virtual ~NiTMapBase();
    virtual unsigned int KeyToHashIndex(TMapKey aeKey) const;
    virtual bool IsKeysEqual(TMapKey aeFirst, TMapKey aeSecond) const;
    virtual void SetValue(NiTMapItem<TMapKey, TMapValue>* apItem, TMapKey aeKey, TMapValue aValue);
    virtual void ClearValue(NiTMapItem<TMapKey, TMapValue>* apItem);
    virtual NiTMapItem<TMapKey, TMapValue>* NewItem();
    virtual void DeleteItem(NiTMapItem<TMapKey, TMapValue>* apItem);

    void* GetFirstPos() const
    {
        for (unsigned int i = 0; i < m_uiHashSize; ++i)
        {
            if (m_ppkHashTable[i])
                return m_ppkHashTable[i];
        }
        return 0;
    }

    void GetNext(void*& arPos, TMapKey& arKey, TMapValue& arVal) const
    {
        NiTMapItem<TMapKey, TMapValue>* pkItem = static_cast<NiTMapItem<TMapKey, TMapValue>*>(arPos);
        arKey = pkItem->m_key;
        arVal = pkItem->m_val;
        if (pkItem->m_pkNext != 0)
        {
            arPos = pkItem->m_pkNext;
            return;
        }
        unsigned int uiIndex = KeyToHashIndex(pkItem->m_key) + 1;
        for (; uiIndex < m_uiHashSize; ++uiIndex)
        {
            arPos = m_ppkHashTable[uiIndex];
            if (arPos != 0)
                return;
        }
        arPos = 0;
    }

    unsigned int m_uiHashSize;
    NiTMapItem<TMapKey, TMapValue>** m_ppkHashTable;
    unsigned int m_uiCount;
};

template <class TMapKey, class TMapValue>
class NiTMap : public NiTMapBase<TMapKey, TMapValue>
{
};

extern unsigned char BSTScatterTableKernel_deadbeef_BGSSaveLoadBaseObjectStats_[4];

template <class TKey, class TValue>
struct BSTScatterTableDefaultKVStorage
{
    const TKey& QKey() const { return Key; }
    const TValue& QValue() const { return Value; }

    TKey Key;
    TValue Value;
};

template <class TKey, class TValue, template <class, class> class TKVStorage>
struct BSTScatterTableEntry : public TKVStorage<TKey, TValue>
{
    BSTScatterTableEntry* pNext;
};

template <class TKey>
struct BSTScatterTableDefaultHashPolicy
{
    static unsigned int Hash(const TKey& arKey)
    {
        return BSCRC32::CRC(arKey);
    }
};

template <class TEntry>
struct BSTScatterTableHeapAllocator
{
    static TEntry* AllocateTable(unsigned int auiSize)
    {
        return static_cast<TEntry*>(MemoryManager::Instance().Allocate(static_cast<uint64_t>(auiSize) * sizeof(TEntry), 0, false));
    }
    static void DeallocateTable(TEntry* apTable)
    {
        MemoryManager::Instance().Deallocate(apTable, false);
    }
};

template <class TKey, class TValue, template <class, class> class TKVStorage, class THashPolicy, class TAllocator, unsigned int uiMinSize>
struct BSTScatterTableTraits
{
    typedef TKey KeyType;
    typedef TValue ValueType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;
    typedef BSTScatterTableEntry<TKey, TValue, TKVStorage> EntryType;
};

template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;

    struct NoOpPreviousValueFunctor
    {
    };

    static EntryType* QTerminatorAddr()
    {
        return reinterpret_cast<EntryType*>(&BSTScatterTableKernel_deadbeef_BGSSaveLoadBaseObjectStats_);
    }

    BSTScatterTableKernel()
        : uiSize(0)
        , uiFree(0)
        , uiLastFree(0)
        , pTerminator(QTerminatorAddr())
    {
    }

    unsigned int HashToIndex(unsigned int auiHash) const
    {
        return auiHash & (uiSize - 1);
    }

    const EntryType* GetAt(const EntryType* apTable, unsigned int auiHash, const KeyType& arKey) const
    {
        const EntryType* pResult = 0;
        if (apTable)
        {
            const EntryType* pEntry = &apTable[HashToIndex(auiHash)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->Key == arKey)
                    {
                        pResult = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        return pResult;
    }

    template <class TValueOut>
    bool GetAt(const EntryType* apTable, unsigned int auiHash, const KeyType& arKey, TValueOut& arValue) const
    {
        const EntryType* pEntry = GetAt(apTable, auiHash, arKey);
        if (pEntry)
        {
            arValue = pEntry->QValue();
            return true;
        }
        return false;
    }

    static void NoOpFunctor(const KeyType&, const ValueType&) {}
    EntryType* GetNewEntry(EntryType* apTable)
    {
        if (uiFree == 0)
            return 0;
        do
        {
            --uiLastFree;
            uiLastFree &= (uiSize - 1);
        } while (apTable[uiLastFree].pNext != 0);
        --uiFree;
        return &apTable[uiLastFree];
    }
    template <class TFunctor>
    bool SetAt(EntryType* apTable, unsigned int auiHash, const KeyType& arKey, const ValueType& arValue, TFunctor& arFunctor)
    {
        if (!apTable)
            return false;
        EntryType* pEntry = &apTable[HashToIndex(auiHash)];
        if (pEntry->pNext == 0)
        {
            pEntry->Key = arKey;
            pEntry->Value = arValue;
            pEntry->pNext = pTerminator;
            --uiFree;
            return true;
        }
        for (EntryType* pCurr = pEntry; pCurr && pCurr != pTerminator; pCurr = pCurr->pNext)
        {
            if (pCurr->Key == arKey)
            {
                pCurr->Value = arValue;
                return true;
            }
        }
        EntryType* pNew = GetNewEntry(apTable);
        if (!pNew)
            return false;
        unsigned int uiExistingHash = this->Hash(pEntry->Key);
        EntryType* pHome = &apTable[HashToIndex(uiExistingHash)];
        if (pHome != pEntry)
        {
            while (pHome->pNext != pEntry)
                pHome = pHome->pNext;
            *pNew = *pEntry;
            pHome->pNext = pNew;
            pEntry->Key = arKey;
            pEntry->Value = arValue;
            pEntry->pNext = pTerminator;
        }
        else
        {
            pNew->Key = arKey;
            pNew->Value = arValue;
            pNew->pNext = pEntry->pNext;
            pEntry->pNext = pNew;
        }
        return true;
    }

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

template <class TTraits>
class BSTScatterTableBase : public BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef BSTScatterTableKernel<TTraits> Kernel;
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;

    struct ConstIterator
    {
        ConstIterator() : pCurr(0), pEnd(0) {}
        ConstIterator(EntryType* apTable, unsigned int auiSize) : pCurr(0), pEnd(0)
        {
            if (apTable)
            {
                pEnd = apTable + auiSize;
                pCurr = apTable;
                bool bFound = false;
                while (!bFound && pCurr < pEnd)
                {
                    if (pCurr->pNext)
                        bFound = true;
                    else
                        ++pCurr;
                }
            }
        }
        ConstIterator(EntryType* apCurr, const EntryType* apEnd) : pCurr(apCurr), pEnd(apEnd) {}

        bool operator!=(const ConstIterator& arOther) const { return pCurr != arOther.pCurr; }

        const ConstIterator& operator++()
        {
            do
            {
                ++pCurr;
            } while (pCurr < pEnd && pCurr->pNext == 0);
            return *this;
        }

        EntryType* pCurr;
        const EntryType* pEnd;
    };

protected:
    BSTScatterTableBase() : pTable(0) {}
    ~BSTScatterTableBase()
    {
        KillTable(Kernel::NoOpFunctor, true);
    }

    unsigned int QSizeImpl() const { return this->uiSize - this->uiFree; }

    bool GetAtImpl(const KeyType& arKey, ValueType& arValue) const
    {
        unsigned int uiHash = this->Hash(arKey);
        return Kernel::GetAt(pTable, uiHash, arKey, arValue);
    }

    bool SetAtImpl(const KeyType& arKey, const ValueType& arValue)
    {
        unsigned int uiHash = this->Hash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(pTable, uiHash, arKey, arValue, functor))
            Rehash();
        return true;
    }

    void GetValueImpl(const ConstIterator& arIter, ValueType& arValue) const
    {
        if (arIter.pCurr)
            arValue = arIter.pCurr->QValue();
    }

    ConstIterator beginImpl() const
    {
        return ConstIterator(pTable, this->uiSize);
    }

    ConstIterator endImpl() const
    {
        EntryType* pEnd = pTable ? pTable + this->uiSize : 0;
        return ConstIterator(pEnd, pEnd);
    }

private:
    template <class TFunctor>
    void KillTable(TFunctor& arFunctor, bool abFreeMemory)
    {
        if (pTable)
        {
            EntryType* pCurr = pTable;
            unsigned int uiRemaining = this->uiSize;
            while (uiRemaining)
            {
                --uiRemaining;
                if (pCurr->pNext)
                {
                    arFunctor(pCurr->Key, pCurr->Value);
                    pCurr->~EntryType();
                    pCurr->pNext = 0;
                }
                ++pCurr;
            }
            if (abFreeMemory)
            {
                this->DeallocateTable(pTable);
                pTable = 0;
            }
        }
        this->uiSize = 0;
        this->uiFree = 0;
        this->uiLastFree = 0;
    }

    void Rehash()
    {
        unsigned int uiOldSize = this->uiSize;
        EntryType* pOldTable = pTable;
        unsigned int uiNewSize = uiOldSize ? (uiOldSize << 1) : 8;
        EntryType* pNewTable = this->AllocateTable(uiNewSize);
        this->uiSize = uiNewSize;
        this->uiFree = uiNewSize;
        this->uiLastFree = uiNewSize;
        pTable = pNewTable;
        if (pNewTable)
        {
            for (unsigned int i = 0; i < uiNewSize; ++i)
                pNewTable[i].pNext = 0;
        }
        if (pOldTable)
        {
            typename Kernel::NoOpPreviousValueFunctor f;
            for (unsigned int i = 0; i < uiOldSize; ++i)
            {
                if (pOldTable[i].pNext)
                    Kernel::SetAt(pNewTable, this->Hash(pOldTable[i].Key), pOldTable[i].Key, pOldTable[i].Value, f);
            }
            this->DeallocateTable(pOldTable);
        }
    }

public:
    EntryType* pTable;
};

template <class TKey, class TValue, template <class, class> class TKVStorage, template <class> class THashPolicy, template <class> class TAllocator, unsigned int uiMinSize>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<TKey, TValue, TKVStorage, THashPolicy<TKey>, TAllocator<BSTScatterTableEntry<TKey, TValue, TKVStorage> >, uiMinSize> >
{
};

template <class TKey, class TValue>
struct BSTDefaultScatterTable : public BSTScatterTable<TKey, TValue, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>
{
};

template <class TKey, class TValue, class TTable>
struct BSTHashMapTraits
{
    typedef TKey KeyType;
    typedef TValue ValueType;
    typedef TTable TableType;
};

template <class TTraits>
class BSTHashMapBase : public TTraits, public TTraits::TableType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::TableType::ConstIterator ConstIterator;

    unsigned int QSize() const { return this->QSizeImpl(); }
    bool GetAt(const KeyType& arKey, ValueType& arValue) const { return this->GetAtImpl(arKey, arValue); }
    bool SetAt(const KeyType& arKey, const ValueType& arValue) { return this->SetAtImpl(arKey, arValue); }
    void GetValue(const ConstIterator& arIter, ValueType& arValue) const { this->GetValueImpl(arIter, arValue); }
    ConstIterator begin() const { return this->beginImpl(); }
    ConstIterator end() const { return this->endImpl(); }
};

template <class TKey, class TValue, template <class, class> class TTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<TKey, TValue, TTable<TKey, TValue> > >
{
};

struct FORM_ENUM_STRING
{
    unsigned char cFormID;
    const char* pFormString;
    unsigned int iFormString;
};

extern FORM_ENUM_STRING formEnumString_[159];

class BGSSaveLoadStatsMap : public NiTMap<ENUM_FORM_ID, BSSimpleList<SavedFormData*>*>
{
public:
    bool CheckOutputStats(SAVE_GAME_DEBUG_FLAGS aeFlag) const
    {
        return (uiOutputStats & aeFlag) != 0;
    }

    void WriteFile(const char* apString)
    {
        if (pFile)
            pFile->Write(apString, static_cast<unsigned int>(BSstrlen(apString)));
    }

    void SaveForm(TESForm* apForm, BGSChangeFlags aiChangeFlags, BGSSaveFormBuffer* apSaveFormBuffer)
    {
        apSaveFormBuffer->ClearPosition();
        ENUM_FORM_ID eType = static_cast<ENUM_FORM_ID>(apForm->cFormType);
        unsigned int uiID = apForm->GetFormID();
        apSaveFormBuffer->SetHeader(uiID, aiChangeFlags, eType, pSaveLoadManager_->GetMinorVersion());
        apSaveFormBuffer->SetForm(apForm);
        BGSSaveLoadInitialData::SaveInitialData(apSaveFormBuffer, apForm, aiChangeFlags);
        apForm->SaveGame(apSaveFormBuffer);
    }

protected:
    void OutputStats();

public:
    BSSimpleList<MiscSaveStat*> MiscSaveStats;
    BSFile* pFile;
    unsigned int uiOutputStats;
};

// src: PC_PDB_2019 0x140d00920
void BGSSaveLoadStatsMap::OutputStats()
{
    BGSSaveFormBuffer saveFormBuffer;
    SizeTracker totalSize;
    char pstring[1000];
    BSsprintf(pstring, sizeof(pstring), "  %-8s %-11s %-8s %3s %-40s  %s\r\n\r\n",
        "Form ID", "Size", "Flags", "Ver", "Name", "Changes");
    WriteFile(pstring);

    void* pos = GetFirstPos();
    while (pos)
    {
        SizeTracker formSize;
        ENUM_FORM_ID eFormType;
        BSSimpleList<SavedFormData*>* pList;
        GetNext(pos, eFormType, pList);

        BSsprintf(pstring, sizeof(pstring), "%ss:\r\n\r\n", formEnumString_[eFormType].pFormString);
        WriteFile(pstring);

        BSTArray<BGSChangeFlagStats, BSTArrayHeapAllocator> changeFlagStatsArray(33);
        for (unsigned int i = 0; i < 33; ++i)
            changeFlagStatsArray.Add(BGSChangeFlagStats(i ? (1u << (i - 1)) : 0));

        BSTHashMap<TESForm*, BGSSaveLoadBaseObjectStats, BSTDefaultScatterTable> baseObjectStatsMap;

        while (pList)
        {
            SavedFormData* pSavedFormData = pList->m_item;
            if (pSavedFormData)
            {
                char ptempString[1000];
                char ptempString2[1000];
                char pname[1000];
                char pchangeString[1000] = "";

                unsigned int uiBaseSize = 0;
                if (pSavedFormData->pForm)
                {
                    SaveForm(pSavedFormData->pForm, BGSChangeFlags(0), &saveFormBuffer);
                    uiBaseSize = saveFormBuffer.GetBufferPosition();

                    TESObjectREFR* pReference = pSavedFormData->pForm->IsReference();
                    if (uiBaseSize)
                    {
                        BSstrcpy(pname, sizeof(pname), "Base");
                        Actor* pActor = pReference ? FormIsActor(pReference) : 0;
                        if (pActor)
                        {
                            switch (pActor->Actor_GetProcessLevel_())
                            {
                            case PROCESS_TYPE_NONE:
                                BSstrcpy(pname, sizeof(pname), "None");
                                break;
                            case PROCESS_TYPE_LOW:
                                BSstrcpy(pname, sizeof(pname), "Low");
                                break;
                            case PROCESS_TYPE_MIDDLE_LOW:
                                BSstrcpy(pname, sizeof(pname), "Mid Low");
                                break;
                            case PROCESS_TYPE_MIDDLE_HIGH:
                                BSstrcpy(pname, sizeof(pname), "Mid High");
                                break;
                            case PROCESS_TYPE_HIGH:
                                BSstrcpy(pname, sizeof(pname), "High");
                                break;
                            }
                        }
                        changeFlagStatsArray[0].uiCount++;
                        changeFlagStatsArray[0].uiSize += uiBaseSize;

                        BSsprintf(ptempString, sizeof(ptempString), "%s(%u)", pname, uiBaseSize);
                        BSsprintf(ptempString2, sizeof(ptempString2), "%-25s", ptempString);
                        BSstrcat(pchangeString, sizeof(pchangeString), ptempString2);
                    }

                    if (pReference)
                    {
                        BGSSaveLoadBaseObjectStats baseObjectStats(pReference->GetOriginalObjectReference());
                        baseObjectStatsMap.GetAt(baseObjectStats.pBaseObject, baseObjectStats);
                        baseObjectStats.uiCount++;
                        baseObjectStats.uiSize += pSavedFormData->iSize;
                        baseObjectStats.iChangeFlags.AddFlags(pSavedFormData->iChangeFlags);
                        baseObjectStatsMap.SetAt(baseObjectStats.pBaseObject, baseObjectStats);
                    }
                }

                for (unsigned int i = 0; i < 32; ++i)
                {
                    int iFlag = 1 << i;
                    if (pSavedFormData->iChangeFlags.CheckFlags(iFlag))
                    {
                        BSstrcpy(pname, sizeof(pname), BGSChangeFlags::GetFlagName(iFlag, static_cast<unsigned int>(eFormType), true));
                        if (pSavedFormData->pForm)
                        {
                            SaveForm(pSavedFormData->pForm, BGSChangeFlags(iFlag), &saveFormBuffer);
                            BSsprintf(ptempString, sizeof(ptempString), "%s(%u)", pname, saveFormBuffer.GetBufferPosition() - uiBaseSize);
                            changeFlagStatsArray[i + 1].uiCount++;
                            changeFlagStatsArray[i + 1].uiSize += saveFormBuffer.GetBufferPosition() - uiBaseSize;
                        }
                        else
                        {
                            BSsprintf(ptempString, sizeof(ptempString), "%s", pname);
                        }
                        BSsprintf(ptempString2, sizeof(ptempString2), "%-25s", ptempString);
                        BSstrcat(pchangeString, sizeof(pchangeString), ptempString2);
                    }
                }

                BSstrcpy(pname, sizeof(pname), "");
                pSavedFormData->GetFormName(pname, sizeof(pname));
                BSsprintf(pstring, sizeof(pstring), "  %08X %5u/%-5u %08X %3u %-40s- %s\r\n",
                    pSavedFormData->iFormID,
                    pSavedFormData->GetTotalCompressedSize(),
                    pSavedFormData->GetTotalSize(),
                    static_cast<int>(pSavedFormData->iChangeFlags),
                    pSavedFormData->cVersion,
                    pname, pchangeString);
                WriteFile(pstring);

                formSize.AddSize(pSavedFormData->iSize, pSavedFormData->uiCompressedSize, pSavedFormData->iOverhead, pSavedFormData->iDebugOverhead);
                totalSize.AddSize(pSavedFormData->iSize, pSavedFormData->uiCompressedSize, pSavedFormData->iOverhead, pSavedFormData->iDebugOverhead);
            }
            pList = pList->m_pkNext;
        }

        BSsprintf(pstring, sizeof(pstring),
            "\r\nTotal %s Count: %u  Total %s Size: %u/%u - Data: %u/%u Overhead: %u Debug: %u Min %s Size: %u  Max %s Size: %u  Average %s Size: %.2f\r\n\r\n",
            formEnumString_[eFormType].pFormString, formSize.iCount,
            formEnumString_[eFormType].pFormString, formSize.GetTotalCompressedSize(), formSize.GetTotalSize(),
            formSize.iTotalCompressedSize, formSize.iTotalDataSize, formSize.iTotalOverhead, formSize.iTotalDebugOverhead,
            formEnumString_[eFormType].pFormString, formSize.iMinSize,
            formEnumString_[eFormType].pFormString, formSize.iMaxSize,
            formEnumString_[eFormType].pFormString, formSize.GetAverageSize());
        WriteFile(pstring);

        QuickSort(changeFlagStatsArray);

        BSsprintf(pstring, sizeof(pstring), "%s Change Flag Data:\r\n\r\n", formEnumString_[eFormType].pFormString);
        WriteFile(pstring);
        for (unsigned int i = 0; i < 33; ++i)
        {
            if (changeFlagStatsArray[i].uiCount > 0)
            {
                BSsprintf(pstring, sizeof(pstring), "%-60s %10u %8u %8.2f\r\n",
                    changeFlagStatsArray[i].uiFlag ? BGSChangeFlags::GetFlagName(changeFlagStatsArray[i].uiFlag, static_cast<unsigned int>(eFormType), false) : "BASE",
                    changeFlagStatsArray[i].uiSize,
                    changeFlagStatsArray[i].uiCount,
                    static_cast<float>(changeFlagStatsArray[i].uiSize) / static_cast<float>(changeFlagStatsArray[i].uiCount));
                WriteFile(pstring);
            }
        }
        WriteFile("\r\n\r\n");

        if (baseObjectStatsMap.QSize() && CheckOutputStats(SAVE_GAME_DEBUG_BASE_OBJECTS))
        {
            BSScrapArray<BGSSaveLoadBaseObjectStats> baseObjectStatsArray(baseObjectStatsMap.QSize());
            BSTHashMap<TESForm*, BGSSaveLoadBaseObjectStats, BSTDefaultScatterTable>::ConstIterator iter = baseObjectStatsMap.begin();
            while (iter != baseObjectStatsMap.end())
            {
                BGSSaveLoadBaseObjectStats baseObjectStats(0);
                baseObjectStatsMap.GetValue(iter, baseObjectStats);
                baseObjectStatsArray.Add(baseObjectStats);
                ++iter;
            }

            QuickSort(baseObjectStatsArray);

            BSsprintf(pstring, sizeof(pstring), "%s Base Object Data:\r\n\r\n", formEnumString_[eFormType].pFormString);
            WriteFile(pstring);
            for (unsigned int i = 0; i < baseObjectStatsArray.size; ++i)
            {
                char pname[1000];
                BSsprintf(pname, sizeof(pname), "%s(%08X)",
                    baseObjectStatsArray[i].pBaseObject->GetFormEditorID(),
                    baseObjectStatsArray[i].pBaseObject->GetFormID());
                BSsprintf(pstring, sizeof(pstring), "%-60s %10u %8u %8.2f - ",
                    pname,
                    baseObjectStatsArray[i].uiSize,
                    baseObjectStatsArray[i].uiCount,
                    static_cast<float>(baseObjectStatsArray[i].uiSize) / static_cast<float>(baseObjectStatsArray[i].uiCount));
                for (unsigned int j = 0; j < 32; ++j)
                {
                    int iFlag = 1 << j;
                    if (baseObjectStatsArray[i].iChangeFlags.CheckFlags(iFlag))
                    {
                        BSsprintf(pname, sizeof(pname), "%-20s", BGSChangeFlags::GetFlagName(iFlag, static_cast<unsigned int>(eFormType), true));
                        BSstrcat(pstring, sizeof(pstring), pname);
                    }
                }
                BSstrcat(pstring, sizeof(pstring), "\r\n");
                WriteFile(pstring);
            }
            WriteFile("\r\n\r\n");
        }
    }

    BSsprintf(pstring, sizeof(pstring),
        "\r\nTotal Form Count: %u  Total Form Size: %u/%u - Data: %u/%u Overhead: %u Debug: %u  Min Form Size: %u  Max Form Size: %u  Average Form Size: %.2f\r\n\r\n",
        totalSize.iCount, totalSize.GetTotalCompressedSize(), totalSize.GetTotalSize(),
        totalSize.iTotalCompressedSize, totalSize.iTotalDataSize, totalSize.iTotalOverhead, totalSize.iTotalDebugOverhead,
        totalSize.iMinSize, totalSize.iMaxSize, totalSize.GetAverageSize());
    WriteFile(pstring);

    SizeTracker miscSize;
    WriteFile("\r\nMisc Stats:\r\n\r\n");
    BSSimpleList<MiscSaveStat*>* pMiscNode = &MiscSaveStats;
    while (pMiscNode)
    {
        MiscSaveStat* pMiscStat = pMiscNode->m_item;
        if (pMiscStat)
        {
            BSsprintf(pstring, sizeof(pstring), "  %8u      %s\r\n", pMiscStat->GetTotalSize(), pMiscStat->pName);
            WriteFile(pstring);
            miscSize.AddSize(pMiscStat->iSize, 0, 0, pMiscStat->iDebugOverhead);
        }
        pMiscNode = pMiscNode->m_pkNext;
    }
    BSsprintf(pstring, sizeof(pstring),
        "\r\nTotal Misc Count: %u  Total Misc Size: %u - Data: %u Overhead: %u Debug: %u  Min Misc Size: %u  Max Misc Size: %u  Average Misc Size: %.2f\r\n\r\n",
        miscSize.iCount, miscSize.GetTotalSize(),
        miscSize.iTotalDataSize, miscSize.iTotalOverhead, miscSize.iTotalDebugOverhead,
        miscSize.iMinSize, miscSize.iMaxSize, miscSize.GetAverageSize());
    WriteFile(pstring);

    BGSSaveLoadHistory* pHistory = pSaveLoadGame_->GetHistory();
    int iIndent = 0;
    unsigned int uiHistoryCount = pHistory->GetCount();
    if (uiHistoryCount)
        WriteFile("\r\n\r\nSave Game History:\r\n\r\n");
    for (unsigned int i = 0; i < uiHistoryCount; ++i)
    {
        const char* pNote = pHistory->GetNote(i);
        int iIndentChange = 0;
        if (BSstrnicmp(pNote, "***", 3) == 0)
        {
            iIndentChange = 1;
        }
        else if (BSstrnicmp(pNote, "---", 3) == 0)
        {
            iIndentChange = -1;
            --iIndent;
        }
        for (int j = 0; j < iIndent; ++j)
            WriteFile("  ");
        if (iIndentChange)
            pNote += 3;
        WriteFile(pNote);
        WriteFile("\r\n");
        if (iIndentChange == 1)
            ++iIndent;
    }
}
