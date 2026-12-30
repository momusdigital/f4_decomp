// Functions of shared/tesforms/gameplay/BGSSoundKeywordMapping in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "TESFileContainer.h"
#include "Setting.h"
#include "shared/FormFactoryBase.h"
#include "TESForm.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTSetKeyValuePolicy.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "types/ScrapHeap.h"
#include "types/BGSKeyword.h"

// @f4 0x1402daeb0  shared/tesforms/gameplay/BGSSoundKeywordMapping.cpp:188
namespace ns_BGSSoundKeywordMapping_GetSortedKeywordArray {

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 BSScrapArrayAllocator
class BSScrapArrayAllocator {
public:
    void Deallocate();

    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// The BSTArrayBase constructor, InitialReserve, SetAllocSize and destructor.  src: f4decomp_symbols.json
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, const Unknown_Functor& functor, uint32_t count, uint32_t itemSize);
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, const Unknown_Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);
void BSTArrayBase_dtor(BSTArrayBase* base) throw();

// src: f4decomp_symbols.json
namespace BSTArrayInternal {
void SwapElements(void* apA, void* apB, void* apTemp, uint32_t auiSize);
}

// A BSTArray on the scrap heap.  src: PC_PDB_2019 BSScrapArray
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    BSScrapArray(uint32_t auiReserve)
    {
        pScrapHeap = nullptr;
        pBuffer = nullptr;
        uiAllocSize = 0;
        BSTArrayBase_ctor(this);
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        BSTArrayBase_InitialReserve(this, functor, auiReserve, sizeof(T));
    }
    ~BSScrapArray()
    {
        if (pBuffer) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }

    T* GetData() { return static_cast<T*>(pBuffer); }

    void SetAllocSize(uint32_t auiCount)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        BSTArrayBase_SetAllocSize(this, functor, uiAllocSize, auiCount, sizeof(T));
    }

    T* begin()
    {
        T* first;
        if (size == 0) {
            first = nullptr;
        } else {
            first = static_cast<T*>(pBuffer);
        }
        return first;
    }
    T* end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(pBuffer) + size;
        }
        return last;
    }
};

// A keyword and its sort key.  src: PC_PDB_2019 BSTTuple<unsigned int,BGSKeyword const *>
struct Unknown_Tuple {
    uint32_t first;
    const BGSKeyword* second;
};

typedef BSScrapArray<Unknown_Tuple> Unknown_TupleArray;

// The lambda that adds each keyword of the set to the tuple array.
struct Unknown_AddFunctor {
    explicit Unknown_AddFunctor(Unknown_TupleArray* apTupleArray) : pTupleArray(apTupleArray) {}

    Unknown_TupleArray* pTupleArray;
};

// BSTSetBase<...>::SetForEachConstShimFunctor: calls the lambda with the key of each entry.
struct Unknown_Shim {
    explicit Unknown_Shim(const Unknown_AddFunctor& arFunctor) : pFunctor(&arFunctor) {}

    const Unknown_AddFunctor* pFunctor;
};

// The lambda that orders the tuples by their keys.
struct Unknown_Compare {
    int32_t operator()(const Unknown_Tuple& arA, const Unknown_Tuple& arB) const { return arA.first - arB.first; }
};

// ArrayQuickSortRecursive<BSTTuple<unsigned int,BGSKeyword const *>, lambda, BSScrapArrayAllocator>.
// src: PC_PDB_2019 0x1402dc0a0
void ArrayQuickSortRecursive_lambda_838ded05(Unknown_TupleArray& arArray, const Unknown_Compare& arFunctor, uint32_t aiLowIndex, uint32_t aiHighIndex);

// BSTScatterTableBase<BSTScatterTableTraits<BGSKeyword*, ...> >.  src: PC_PDB_2019 (BSTScatterTable layout)
class Unknown_ScatterTable {
public:
    uint32_t GetSize() const { return uiCapacity - uiFree; }

    // ForEachImpl<SetForEachConstShimFunctor<lambda> >.  src: PC_PDB_2019 0x1402dc450
    void BSTScatterTableBase_ForEachImpl_lambda_e2569c66(const Unknown_Shim& aFunctor) const;

    uint32_t uiPad00;
    uint32_t uiCapacity;
    uint32_t uiFree;
    uint32_t uiLastFree;
    void* pSentinel;
    void* pAllocatorPad;
    void* pEntries;
};

// BSTSet<BGSKeyword*, BSTScatterTableDefaultHashPolicy>.  src: PC_PDB_2019
class Unknown_KeywordSet {
public:
    template <class F>
    void ForEach(const F& aFunctor) const { kTable.BSTScatterTableBase_ForEachImpl_lambda_e2569c66(Unknown_Shim(aFunctor)); }

    void* pHashPolicyPad;
    Unknown_ScatterTable kTable;
};


// src: PC_PDB_2019 BGSSoundKeywordMapping (KeywordSet at 0x20)
class BGSSoundKeywordMapping : public TESForm {
public:
    void GetSortedKeywordArray(BSScrapArray<const BGSKeyword*>& arOutputArray) const;

    Unknown_KeywordSet KeywordSet;
};

// Fills arOutputArray with the keywords of the mapping, sorted by their keys.
// src: PC_PDB_2019 0x1402daeb0
void BGSSoundKeywordMapping::GetSortedKeywordArray(BSScrapArray<const BGSKeyword*>& arOutputArray) const
{
    if (arOutputArray.pBuffer) {
        arOutputArray.Deallocate();
        arOutputArray.size = 0;
    }
    arOutputArray.SetAllocSize(KeywordSet.kTable.GetSize());
    Unknown_TupleArray rankedKeywordA(KeywordSet.kTable.GetSize());
    {
        Unknown_AddFunctor kAdd(&rankedKeywordA);
        KeywordSet.ForEach(kAdd);
    }
    {
        Unknown_Compare kCompare = {};
        if (rankedKeywordA.size > 1) {
            uint32_t uiEnd = rankedKeywordA.size - 1;
            if (0 < uiEnd) {
                const Unknown_Tuple& kPivot = rankedKeywordA.GetData()[0];
                uint32_t i = 0;
                uint32_t j = uiEnd;
                while (i < j) {
                    while (i < j && kCompare(kPivot, rankedKeywordA.GetData()[j]) > 0) {
                        --j;
                    }
                    while (i < j && kCompare(kPivot, rankedKeywordA.GetData()[i]) <= 0) {
                        ++i;
                    }
                    if (i < j) {
                        Unknown_Tuple kTemp;
                        BSTArrayInternal::SwapElements(&rankedKeywordA.GetData()[i], &rankedKeywordA.GetData()[j], &kTemp, sizeof(Unknown_Tuple));
                    }
                }
                Unknown_Tuple kTemp;
                BSTArrayInternal::SwapElements(&rankedKeywordA.GetData()[0], &rankedKeywordA.GetData()[j], &kTemp, sizeof(Unknown_Tuple));
                uint32_t uiPivot = j;
                if (uiPivot > 0) {
                    ArrayQuickSortRecursive_lambda_838ded05(rankedKeywordA, kCompare, 0, uiPivot - 1);
                }
                if (uiPivot < rankedKeywordA.size - 1) {
                    ArrayQuickSortRecursive_lambda_838ded05(rankedKeywordA, kCompare, uiPivot + 1, uiEnd);
                }
            }
        }
    }
    for (Unknown_Tuple* it = rankedKeywordA.begin(), *last = rankedKeywordA.end(); it != last; ++it) {
        Unknown_Functor addFunctor;
        addFunctor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        addFunctor.allocator = &arOutputArray;
        uint32_t index = arOutputArray.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(addFunctor), arOutputArray.uiAllocSize, sizeof(const BGSKeyword*));
        addFunctor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            const BGSKeyword** slot = arOutputArray.GetData() + index;
            if (slot) {
                *slot = it->second;
            }
        }
    }
}
}   // namespace ns_BGSSoundKeywordMapping_GetSortedKeywordArray

// @f4 0x1402db780  shared/tesforms/gameplay/BGSSoundKeywordMapping.cpp:144
namespace ns_BGSSoundKeywordMapping_InitItemImpl {
class TESFile;
class BGSKeyword;
class BGSSoundDescriptorForm;

namespace BSCRC32
{
    void GenerateCRC(unsigned int& auiOutCRC, unsigned int auiData, unsigned int auiInit);
}

namespace BGSAudio
{
    BGSSoundDescriptorForm* GetSoundDescriptor(unsigned int auiFormID);
}

// TESForm: the shared header's layout, with the members this function calls
class TESForm
{
public:
    virtual ~TESForm();
    virtual void InitItemImpl();

    TESFile* GetFile(int aiIndex);
    static void AddCompileIndex(unsigned int& auiFormID, TESFile* apFile);
    void SetInitialized(bool abInitialized);
    bool IsInitialized() const { return (iFormFlags >> 3) & 1; }

    TESFileContainer SourceFiles;   // 0x8
    unsigned int iFormFlags;        // 0x10
    unsigned int iFormID;           // 0x14
    unsigned short sInGameFormFlags;   // 0x18
    unsigned char cFormType;        // 0x1a
    unsigned char unused001B[0x5];
};


template <class K, class V, class S> struct BSTScatterTableEntry;

// A set entry is its key; next stays null while the slot is empty
template <class K, class V> struct BSTScatterTableEntry<K, V, BSTSetKeyValuePolicy>
{
    K key;
    BSTScatterTableEntry* next;
    bool IsEmpty() const { return next == nullptr; }
};

template <class K, class V, class S> struct BSTScatterTableEntry
{
    K key;
    V value;
    BSTScatterTableEntry* next;
    bool IsEmpty() const { return next == nullptr; }
};

// The table's hash policy: a CRC of the key (InitItemImpl makes that call itself)
template <class K> struct BSTScatterTableDefaultHashPolicy {};


template <class K, class V, class S, class H, class A, unsigned int GROW = 8>
struct BSTScatterTableTraits
{
    typedef K key_type;
    typedef V value_type;
    typedef BSTScatterTableEntry<K, V, S> entry_type;
};

template <class T> inline void SwapValues(T& a_left, T& a_right)
{
    T temp = a_left;
    a_left = a_right;
    a_right = temp;
}

template <class Traits>
class BSTScatterTableKernel
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type Entry;

    struct NoOpPreviousValueFunctor {};

    template <class F>
    bool SetAt(Entry* a_table, unsigned int auiHash, const key_type& a_key, const value_type& a_value, F& a_functor);

    unsigned int unused000;          // 0x00
    unsigned int m_size;             // 0x04
    unsigned int m_freeCount;        // 0x08
    unsigned int m_growThreshold;    // 0x0C
    Entry* m_chainEnd;               // 0x10
    Entry* unused018;                // 0x18
    Entry* m_table;                  // 0x20
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>
{
    typedef BSTScatterTableKernel<Traits> Kernel;
public:
    struct iterator
    {
        Entry* m_entry;
        Entry* m_bufferEnd;

        iterator(Entry* a_entry, Entry* a_bufferEnd) : m_entry(a_entry), m_bufferEnd(a_bufferEnd) {}

        iterator& operator++()
        {
            do
            {
                ++m_entry;
            }
            while (m_entry < m_bufferEnd && m_entry->IsEmpty());
            return *this;
        }
        Entry& operator*() const { return *m_entry; }
        Entry* operator->() const { return m_entry; }
        bool operator!=(const iterator& a_other) const { return m_entry != a_other.m_entry; }
    };

    // Advance a_entry while it is inside the buffer and its slot is empty; false once it cannot advance
    static bool SkipEmpty(Entry*& a_entry, Entry* a_bufferEnd)
    {
        if (a_entry < a_bufferEnd && a_entry->IsEmpty())
        {
            ++a_entry;
            return true;
        }
        return false;
    }

    // The first occupied slot; past the buffer when every slot is empty
    iterator begin()
    {
        Entry* pEntry = nullptr;
        Entry* pBufferEnd = nullptr;
        if (m_table)
        {
            pBufferEnd = m_table + m_size;
            pEntry = m_table;
            while (SkipEmpty(pEntry, pBufferEnd)) {}
        }
        return iterator(pEntry, pBufferEnd);
    }

    iterator end()
    {
        Entry* pBufferEnd = m_table ? m_table + m_size : nullptr;
        return iterator(pBufferEnd, pBufferEnd);
    }

    unsigned int size() const { return m_size - m_freeCount; }

    // Exchange the entries of two tables
    static void Swap(BSTScatterTableBase& a_tableA, BSTScatterTableBase& a_tableB)
    {
        SwapValues(a_tableA.m_size, a_tableB.m_size);
        SwapValues(a_tableA.m_freeCount, a_tableB.m_freeCount);
        SwapValues(a_tableA.m_growThreshold, a_tableB.m_growThreshold);
        SwapValues(a_tableA.m_chainEnd, a_tableB.m_chainEnd);
        SwapValues(a_tableA.m_table, a_tableB.m_table);
    }

protected:
    BSTScatterTableBase(unsigned int auiSize);
    ~BSTScatterTableBase();

private:
    void Rehash();

public:
    // Store the pair under a hash the caller has already computed; grow and try again while the table has no room
    bool SetAt(const key_type& a_key, const value_type& a_value, NoOpPreviousValueFunctor& a_functor, unsigned int auiHash)
    {
        while (!Kernel::SetAt(m_table, auiHash, a_key, a_value, a_functor))
            Rehash();
        return true;
    }
};

// The 8 bytes a hash table container has in front of its scatter table (this function does not touch them)
struct BSTScatterTablePrefix
{
    void* unused000;
};

template <class K, class V>
struct BSTDefaultScatterTable
{
    typedef BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> Entry;
    typedef BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>, BSTScatterTableHeapAllocator<Entry> > Traits;
};

// The table a set keeps: every entry is its key, once
template <class K, class H>
struct BSTSetScatterTable
{
    typedef BSTScatterTableEntry<K, K, BSTSetKeyValuePolicy> Entry;
    typedef BSTScatterTableTraits<K, K, BSTSetKeyValuePolicy, H, BSTScatterTableHeapAllocator<Entry> > Traits;
};

template <class K, class V, template <class, class> class T = BSTDefaultScatterTable>
class BSTHashMap : public BSTScatterTablePrefix, public BSTScatterTableBase<typename T<K, V>::Traits>
{
    typedef BSTScatterTableBase<typename T<K, V>::Traits> Base;
public:
    typedef typename Base::key_type key_type;
    typedef typename Base::value_type value_type;
    typedef typename Base::NoOpPreviousValueFunctor NoOpPreviousValueFunctor;
    typedef typename Base::iterator iterator;

    BSTHashMap(unsigned int auiSize) : Base(auiSize) {}

    iterator begin() { return Base::begin(); }
    iterator end() { return Base::end(); }
    bool SetAt(const key_type& a_key, const value_type& a_value, NoOpPreviousValueFunctor& a_functor, unsigned int auiHash) { return Base::SetAt(a_key, a_value, a_functor, auiHash); }
    unsigned int size() const { return Base::size(); }

    static void Swap(BSTHashMap& a_mapA, BSTHashMap& a_mapB) { Base::Swap(a_mapA, a_mapB); }
};

template <class K, class H = BSTScatterTableDefaultHashPolicy<K> >
class BSTSet : public BSTScatterTablePrefix, public BSTScatterTableBase<typename BSTSetScatterTable<K, H>::Traits>
{
    typedef BSTScatterTableBase<typename BSTSetScatterTable<K, H>::Traits> Base;
public:
    typedef typename Base::key_type key_type;
    typedef typename Base::iterator iterator;

    BSTSet(unsigned int auiSize) : Base(auiSize) {}

    iterator begin() { return Base::begin(); }
    iterator end() { return Base::end(); }
    unsigned int size() const { return Base::size(); }

    static void Swap(BSTSet& a_setA, BSTSet& a_setB) { Base::Swap(a_setA, a_setB); }
};

class BGSSoundKeywordMapping : public TESForm
{
public:
    virtual void InitItemImpl();

    BSTSet<BGSKeyword*, BSTScatterTableDefaultHashPolicy<BGSKeyword*>> KeywordSet;   // 0x20
    BSTHashMap<unsigned int, BGSSoundDescriptorForm*, BSTDefaultScatterTable> ReverbDescMap;   // 0x50
    BGSSoundDescriptorForm* pDescriptor;         // 0x80
    BGSSoundDescriptorForm* pExteriorTail;       // 0x88
    BGSSoundDescriptorForm* pVATSDescriptor;     // 0x90
    float fVATSDescThreshold;                    // 0x98
};

// The keyword functor whose call operator is at 0x1402dbbf0
struct BGSKeywordInitFunctor
{
    BGSSoundKeywordMapping* pMapping;
    BSTSet<BGSKeyword*, BSTScatterTableDefaultHashPolicy<BGSKeyword*>>* pInitializedSet;
};

int BGSSoundKeywordMapping_lambda_40111c93_operator_call(BGSKeywordInitFunctor* a_functor, BGSKeyword* a_keyword);

// Until InitItem resolves them, the sound descriptor fields hold the form id in place of the pointer
static inline unsigned int GetPendingFormID(BGSSoundDescriptorForm* apForm)
{
    return reinterpret_cast<const unsigned int&>(apForm);
}

// src: PC_PDB_2019 0x1402db780
void BGSSoundKeywordMapping::InitItemImpl()
{
    if (!IsInitialized())
    {
        uint32_t uitempID = GetPendingFormID(pDescriptor);
        if (uitempID)
        {
            TESFile* pFile = GetFile(-1);
            AddCompileIndex(uitempID, pFile);
            pDescriptor = BGSAudio::GetSoundDescriptor(uitempID);
        }

        uitempID = GetPendingFormID(pExteriorTail);
        if (uitempID)
        {
            TESFile* pFile = GetFile(-1);
            AddCompileIndex(uitempID, pFile);
            pExteriorTail = BGSAudio::GetSoundDescriptor(uitempID);
        }

        uitempID = GetPendingFormID(pVATSDescriptor);
        if (uitempID)
        {
            TESFile* pFile = GetFile(-1);
            AddCompileIndex(uitempID, pFile);
            pVATSDescriptor = BGSAudio::GetSoundDescriptor(uitempID);
        }

        BSTSet<BGSKeyword*, BSTScatterTableDefaultHashPolicy<BGSKeyword*>> initializedSet(KeywordSet.size());
        {
            BGSKeywordInitFunctor functor = { this, &initializedSet };
            auto iter = KeywordSet.begin();
            auto iterEnd = KeywordSet.end();
            int iResult = 1;
            while (iter != iterEnd && iResult == 1)
            {
                iResult = BGSSoundKeywordMapping_lambda_40111c93_operator_call(&functor, iter->key);
                ++iter;
            }
        }
        BSTSet<BGSKeyword*, BSTScatterTableDefaultHashPolicy<BGSKeyword*>>::Swap(this->KeywordSet, initializedSet);

        BSTHashMap<unsigned int, BGSSoundDescriptorForm*, BSTDefaultScatterTable> initMap(ReverbDescMap.size());
        BSTHashMap<unsigned int, BGSSoundDescriptorForm*, BSTDefaultScatterTable>::NoOpPreviousValueFunctor noOpFunctor;
        for (auto iter = ReverbDescMap.begin(), iterEnd = ReverbDescMap.end(); iter != iterEnd; ++iter)
        {
            BGSSoundDescriptorForm* pValue = iter->value;
            unsigned int uiKey = iter->key;
            unsigned int uiStoredKey = uiKey;
            uitempID = GetPendingFormID(pValue);
            if (uitempID)
            {
                TESFile* pFile = GetFile(-1);
                AddCompileIndex(uitempID, pFile);
                pValue = BGSAudio::GetSoundDescriptor(uitempID);
                if (!pValue)
                    continue;
            }
            unsigned int uiHash;
            BSCRC32::GenerateCRC(uiHash, uiKey, 0);
            initMap.SetAt(uiStoredKey, pValue, noOpFunctor, uiHash);
        }
        BSTHashMap<unsigned int, BGSSoundDescriptorForm*, BSTDefaultScatterTable>::Swap(this->ReverbDescMap, initMap);

        SetInitialized(true);
    }
}
}   // namespace ns_BGSSoundKeywordMapping_InitItemImpl

// @f4 0x1402dd2f0  shared/formcomponents/TESForm.h:231
namespace ns_ConcreteObjectFormFactory_BGSSoundKeywordMapping_148_115_8_ctor {
// The constructor of ConcreteObjectFormFactory<BGSSoundKeywordMapping, 148, 115, 8>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 148 (0x94); then it sets its own vtable.  src: RTTI (the vtables it stores)

class BGSSoundKeywordMapping;  // src: RTTI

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

template ConcreteObjectFormFactory<BGSSoundKeywordMapping, 148, 115, 8>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace ns_ConcreteObjectFormFactory_BGSSoundKeywordMapping_148_115_8_ctor

// @f4 0x1402dd690
namespace ns_ConcreteObjectFormFactory_BGSSoundKeywordMapping_148_115_8_dtor {
// The destructor of ConcreteFormFactory<BGSSoundKeywordMapping, 148>: clears the factory slot of form type 148 (0x94), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class BGSSoundKeywordMapping;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    void ConcreteObjectFormFactory_BGSSoundKeywordMapping_148_115_8_dtor();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::ConcreteObjectFormFactory_BGSSoundKeywordMapping_148_115_8_dtor()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<BGSSoundKeywordMapping, 148>::ConcreteObjectFormFactory_BGSSoundKeywordMapping_148_115_8_dtor();
}   // namespace ns_ConcreteObjectFormFactory_BGSSoundKeywordMapping_148_115_8_dtor

// @f4 0x1429c0d60  shared/tesforms/gameplay/BGSSoundKeywordMapping.cpp:19
namespace ns_init_fDefaultVATSDescriptorThreshold {
// src: PC_PDB_2019 0x1429c0d60: fDefaultVATSDescriptorThreshold. One definition, two functions: its dynamic initializer 0x1429c0d60 and its atexit
// destructor 0x142b62660.
SettingT<INISettingCollection> fDefaultVATSDescriptorThreshold("fDefaultVATSDescriptorThreshold:Audio", 0.3f);
}   // namespace ns_init_fDefaultVATSDescriptorThreshold

// @f4 0x142b62660
// src: PC_PDB_2019 0x1429c0d60: fDefaultVATSDescriptorThreshold. One definition, two functions: its dynamic initializer 0x1429c0d60 and its atexit
// destructor 0x142b62660.
SettingT<INISettingCollection> fDefaultVATSDescriptorThreshold("fDefaultVATSDescriptorThreshold:Audio", 0.3f);

// @f4 0x142b626a0
namespace ns_atexit_sSoundKeywordMappingFactory {
// Destroys the global ConcreteFormFactory<BGSSoundKeywordMapping, 148>: clears the factory slot of form type 148 (0x94), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class BGSSoundKeywordMapping;  // src: RTTI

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

// The global factory for BGSSoundKeywordMapping (form type 148).
extern ConcreteFormFactory<BGSSoundKeywordMapping, 148> sSoundKeywordMappingFactory;

// Destroys the global factory at shutdown.
void atexit_sSoundKeywordMappingFactory()
{
    sSoundKeywordMappingFactory.ConcreteFormFactory<BGSSoundKeywordMapping, 148>::~ConcreteFormFactory();
}
}   // namespace ns_atexit_sSoundKeywordMappingFactory
