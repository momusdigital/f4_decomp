// Functions of shared/formcomponents/TESForm in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "Setting.h"
#include "BaseFormComponent.h"
#include "TESFileContainer.h"
#include "MemoryManager.h"
#include <cstring>
#include "BSTArray.h"
#include <new>
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/NoOpPreviousValueFunctor.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/TESDataHandler.h"
#include "TESForm.h"
#include "types/TESFullName.h"
#include "types/TESValueForm.h"
#include "types/TESWeightForm.h"

// @f4 0x140151e30  shared/formcomponents/TESForm.cpp:526
namespace ns_TESForm_ctor {

// The engine's CRC-32.  src: PC_PDB_2019 (namespace name)
namespace BSCRC32 {
    // src: PC_PDB_2019 (bound name); parameter names src: reasoned
    void GenerateCRC(unsigned int& auiCRC, unsigned int auiValue, unsigned int auiSeed);
}

template <class Key>
struct BSTScatterTableDefaultHashPolicy {
    // src: reasoned
    static unsigned int GetHash(const Key& arKey)
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, arKey, 0);
        return uiCRC;
    }
};
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int MaxProbe>
struct BSTScatterTableTraits {
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
    typedef HashPolicy HashPolicyType;
};

template <class Traits>
class BSTScatterTableKernel;
// The storage of a scatter table: one block of entries with chains through it.  src: PC_PDB_2019 (class name);
// layout src: modding community (CommonLibF4)
template <class Traits>
class BSTScatterTableBase {
    friend class BSTScatterTableKernel<Traits>;
public:
    typedef typename Traits::EntryType EntryType;
    uint32_t uiPad00;
    uint32_t uiCapacity;
    uint32_t uiFree;
    uint32_t uiLastFree;
    void* pSentinel;
    void* pAllocator;
    EntryType* pEntries;
private:
    // src: PC_PDB_2019 (bound name)
    void Rehash();
};
// The insertion and lookup code of a scatter table.  src: PC_PDB_2019 (class name)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits> {
public:
    typedef typename Traits::KeyType KeyType;
    typedef typename Traits::ValueType ValueType;
    typedef typename Traits::EntryType EntryType;
    // Keeps nothing of a replaced value.  src: PC_PDB_2019 (struct name)
    struct NoOpPreviousValueFunctor {
    };
    // src: PC_PDB_2019 (bound name); parameter names src: reasoned
    template <class Functor>
    bool SetAt(EntryType* apEntries, unsigned int auiHash, const KeyType& arKey, const ValueType& arValue,
               Functor& arFunctor);
    // Adds or replaces a key, growing the table until it fits.  src: reasoned
    void Insert(const KeyType& arKey, const ValueType& arValue)
    {
        unsigned int uiHash = Traits::HashPolicyType::GetHash(arKey);
        NoOpPreviousValueFunctor kFunctor;
        while (!SetAt(this->pEntries, uiHash, arKey, arValue, kFunctor))
            this->Rehash();
    }
};

class TESForm;
class TESFile;
// The table of all forms by ID.  src: reasoned
struct AllFormsMap {
    void* pUnk00;
    BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, TESForm*, BSTScatterTableDefaultKVStorage,
        BSTScatterTableDefaultHashPolicy<unsigned int>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, TESForm*, BSTScatterTableDefaultKVStorage> >,
        8> > kTable;
};
// The table of all forms and its lock.  src: reasoned
extern AllFormsMap* TESForm_pAllForms;
extern BSReadWriteLock TESForm_AllFormsMapLock;

// The data files and everything loaded from them.  src: PC_PDB_2019 (class name); layout src: reasoned
class TESDataHandler {
public:
    // src: PC_PDB_2019 (bound name)
    unsigned int GetNextID();
    uint8_t pad0000[0xfa8];
    TESFile* pActiveFile;          // +FA8
    uint8_t padFB0[0x60];
    bool bClearingData;            // +1010
};
// The data handler (TESDataHandler::pinstanceS).  src: PC_PDB_2019 (data name)
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
// Set on a thread that builds forms that do not get IDs.  src: reasoned
extern __declspec(thread) bool TESDataHandler_bConstructingObject;

// Sets the thread's memory context for its lifetime.  src: reasoned
class MemoryContextScope {
public:
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// One form type's name and record signature.  src: reasoned
struct FORM_ENUM_STRING {
    const char* pFormString;
    unsigned int uiFormCode;
    const char* pDescription;
};
extern FORM_ENUM_STRING formEnumString_0_pFormString[];
// bEnumStringsChecked: set once the signatures are filled in.  src: PC_PDB_2019 (data name)
extern bool bEnumStringsChecked;
// The count of forms built.  src: reasoned
extern int TESForm_iTotalFormCount;

// A game object loaded from the data files.  src: PC_PDB_2019 (class name); layout src: modding community
// (CommonLibF4); field names src: PC_PDB_2019
class TESFileArray;
class TESForm {
public:
    // src: PC_PDB_2019 (bound name)
    TESForm();
    virtual ~TESForm();
    // src: PC_PDB_2019 (bound name)
    virtual void SetFormID(unsigned int auiID, bool abUpdateFile);
    // src: PC_PDB_2019 (bound name)
    void SetFile(TESFile* apFile);
private:
    // src: PC_PDB_2019 (bound name)
    static void InitializeFormDataStructures();
public:
    TESFileArray* SourceFiles;             // +08  TESFileContainer: the files that define the form
    unsigned int iFormFlags;      // +10
    unsigned int iFormID;         // +14
    uint16_t sInGameFormFlags;    // +18
    uint8_t cFormType;            // +1A
};

// Builds an empty form, fills in the form signatures the first time, and gives the form the next ID of the active
// file and adds it to the table of all forms.
// src: PC_PDB_2019 0x140151e30
TESForm::TESForm() : SourceFiles(0)
{
    MemoryContextScope context(0x62);
    if (!TESForm_iTotalFormCount)
        InitializeFormDataStructures();
    ++TESForm_iTotalFormCount;
    if (!bEnumStringsChecked) {
        for (unsigned int i = 0; i < 0x9f; ++i) {
            const char* pName = formEnumString_0_pFormString[i].pFormString;
            formEnumString_0_pFormString[i].uiFormCode = (((((pName[3] << 8) | pName[2]) << 8) | pName[1]) << 8) | pName[0];
        }
        bEnumStringsChecked = true;
    }
    cFormType = 0;
    iFormFlags = 8;
    iFormID = 0;
    sInGameFormFlags = 0;
    if (BSTSingletonSDMBase_pinstanceS_TESDataHandler && !BSTSingletonSDMBase_pinstanceS_TESDataHandler->bClearingData && !TESDataHandler_bConstructingObject) {
        iFormID = BSTSingletonSDMBase_pinstanceS_TESDataHandler->GetNextID();
        if (BSTSingletonSDMBase_pinstanceS_TESDataHandler->pActiveFile)
            SetFile(BSTSingletonSDMBase_pinstanceS_TESDataHandler->pActiveFile);
        if (iFormID <= 0x7ff)
            TESForm::SetFormID(0x800, true);
    }
    if (iFormID) {
        TESForm_AllFormsMapLock.LockForWrite();
        TESForm_pAllForms->kTable.Insert(iFormID, this);
        TESForm_AllFormsMapLock.UnlockWrite();
    }
}
}   // namespace ns_TESForm_ctor

// @f4 0x140152150  shared/formcomponents/TESForm.cpp:725
namespace ns_TESForm_InitializeDataAllComponents {
// src: PDB 1.10.155 (names and layouts of this function and its classes)


class TESForm : public BaseFormComponent
{
public:
    void InitializeDataAllComponents(void);
    uint8_t GetFormComponentType[0x12];
    uint8_t cFormType;
    uint8_t unknown01b[5];
};


class FullNameForm : public TESForm
{
public:
    TESFullName fullName;
};

class FormComponentCollection
{
public:
    FormComponentCollection();
    ~FormComponentCollection();
    void InitFormComponentArray(TESForm* form);
    BaseFormComponent* pFCArray[46];
};

void FormComponentCollection_InitializeDataAllComponents(FormComponentCollection* components);

void TESForm::InitializeDataAllComponents(void)
{
    switch (cFormType)
    {
    case 0x16:
    case 0x40:
    case 0x41:
    case 0x42:
    case 0x43:
    case 0x44:
    case 0x45:
    case 0x46:
    case 0x47:
    case 0x48:
    case 0x49:
    case 0x4b:
    case 0x4c:
    case 0x52:
        break;
    case 0x3f:
        static_cast<FullNameForm*>(this)->fullName.TESFullName::InitializeDataComponent();
        break;
    default:
        {
            FormComponentCollection components;
            components.InitFormComponentArray(this);
            FormComponentCollection_InitializeDataAllComponents(&components);
        }
        break;
    }
}
}   // namespace ns_TESForm_InitializeDataAllComponents

// @f4 0x1401523a0  shared/formcomponents/TESForm.cpp:4359
namespace ns_TESForm_LoadData {
class TESFile
{
public:
    bool GetChunkData(void* apData, unsigned int auiMaxSize);
    uint8_t aPrefix[0x2b8];
    unsigned int m_actualChunkSize;
};


class TESHealthForm : public BaseFormComponent
{
public:
    unsigned int iHealth;
};


class TESAttackDamageForm : public BaseFormComponent
{
public:
    unsigned short sAttackDamage;
};

class TESForm : public BaseFormComponent
{
public:
    void LoadData(TESFile* apFile, void* apData, unsigned short asSize);
    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
    unsigned char aPad[5];
};

// src: PC_PDB_2019 0x1401523a0
void TESForm::LoadData(TESFile* apFile, void* apData, unsigned short asSize)
{
    unsigned short sChunkSize = static_cast<unsigned short>(apFile->m_actualChunkSize);
    unsigned int uiOffset = asSize;
    MemoryManager::AutoScrapBuffer buff(sChunkSize, 8);
    char* pTemp = static_cast<char*>(buff.pPtr);
    unsigned int uiChunkLen = sChunkSize;
    apFile->GetChunkData(pTemp, sChunkSize);

    if (apData) {
        if (sChunkSize < asSize)
            asSize = sChunkSize;
        memcpy(apData, pTemp, asSize);
    }

    TESValueForm* pVal = dynamic_cast<TESValueForm*>(this);
    TESHealthForm* pHealth = dynamic_cast<TESHealthForm*>(this);
    TESWeightForm* pWeight = dynamic_cast<TESWeightForm*>(this);
    TESAttackDamageForm* pDamage = dynamic_cast<TESAttackDamageForm*>(this);

    if (pVal && uiOffset < uiChunkLen) {
        int iVal;
        memcpy(&iVal, pTemp + uiOffset, sizeof(int));
        uiOffset += sizeof(int);
        pVal->SetFormValue(iVal);
    }
    if (uiOffset < uiChunkLen && pHealth) {
        unsigned int uiHealth;
        memcpy(&uiHealth, pTemp + uiOffset, sizeof(unsigned int));
        uiOffset += sizeof(unsigned int);
        pHealth->iHealth = uiHealth;
    }
    if (pWeight && uiOffset < uiChunkLen) {
        float fWeight;
        // Q14: the size goes through a variable; with a literal size the four bytes travel through another register
        unsigned int uiSize = sizeof(float);
        memcpy(&fWeight, pTemp + uiOffset, uiSize);
        uiOffset += uiSize;
        pWeight->fWeight = fWeight;
    }
    if (pDamage && uiOffset < uiChunkLen) {
        unsigned short sDmg;
        memcpy(&sDmg, pTemp + uiOffset, sizeof(unsigned short));
        pDamage->sAttackDamage = sDmg;
    }
}
}   // namespace ns_TESForm_LoadData

// @f4 0x140153090  shared/formcomponents/TESForm.cpp:7747
namespace ns_TESForm_IsUnloadedFormID {
struct BSReadWriteLock
{
    void BSReadWriteLock_LockForRead() throw();     // LockForWrite
    void BSReadWriteLock_UnlockRead() throw();     // UnlockWrite

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

struct BSAutoWriteLock
{
    explicit BSAutoWriteLock(BSReadWriteLock* lock) throw() : lock(lock) { lock->BSReadWriteLock_LockForRead(); }
    ~BSAutoWriteLock() throw()
    {
        if (lock)
            lock->BSReadWriteLock_UnlockRead();
    }

    BSReadWriteLock* lock;
};

struct HashEntry
{
    uint32_t key;                     // 0x00
    char pad04[4];
    HashEntry* next;        // 0x08: null when the slot is empty
};

extern BSReadWriteLock ReservedUnloadedFormSetLock;
extern HashEntry* ReservedUnloadedFormSet_pTable;   // entries
extern uint32_t ReservedUnloadedFormSet_uiSize;               // capacity
extern HashEntry* ReservedUnloadedFormSet_pTerminator;   // sentinel

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

static inline HashEntry* Find(HashEntry* entries, uint32_t hash, uint32_t key)
{
    HashEntry* result = 0;
    if (entries)
    {
        HashEntry* entry = &entries[hash & (ReservedUnloadedFormSet_uiSize - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != ReservedUnloadedFormSet_pTerminator);
        }
    }
    return result;
}

bool TESForm_IsUnloadedFormID(uint32_t aID)
{
    BSAutoWriteLock guard(&ReservedUnloadedFormSetLock);
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, aID, 0);
    HashEntry* entry = Find(ReservedUnloadedFormSet_pTable, hash, aID);
    return entry != 0;
}
}   // namespace ns_TESForm_IsUnloadedFormID

// @f4 0x140154550  shared/formcomponents/TESForm.cpp:2298
// src: PC_PDB_2019 0x140154550
// Shared/FormComponents/TESForm.cpp

// The memory context a form copy runs in, and the form flag bit that belongs to
// the destination form and is therefore not copied from the source form.
const uint32_t kContextFormCopy = 0x62;
const unsigned int kFormFlagDestination = 0x4000;



// Runs the enclosed code in a memory context and restores the thread's previous
// context on the way out.
class BSMemoryContext
{
public:
    BSMemoryContext(uint32_t auiContext) : m_uiPrevious(etMemContextS)
    {
        etMemContextS = auiContext;
    }

    ~BSMemoryContext()
    {
        etMemContextS = m_uiPrevious;
    }

private:
    uint32_t m_uiPrevious;
};

void TESForm::CopyComponent(BaseFormComponent* apCopyFC)
{
    BSMemoryContext context(kContextFormCopy);

    TESForm* pForm = dynamic_cast<TESForm*>(apCopyFC);
    if (pForm)
    {
        bool bSrcAltered = (pForm->iFormFlags >> 1) & 1;
        bool bDstAltered = (iFormFlags >> 1) & 1;
        if (bDstAltered != bSrcAltered)
            SetAltered(bSrcAltered);

        cFormType = pForm->cFormType;
        iFormFlags = (pForm->iFormFlags & ~kFormFlagDestination) | (iFormFlags & kFormFlagDestination);
    }
}

// @f4 0x140154800  shared/formcomponents/TESForm.cpp:3949
namespace ns_TESForm_SetFormID {
class TESForm;

extern void BSReadWriteLock_LockForWrite(BSReadWriteLock *self);
extern void BSReadWriteLock_UnlockWrite(BSReadWriteLock *self);
extern void BSCRC32_GenerateCRC_2(unsigned int &aiCRC, unsigned int auiData, unsigned int aInitialValue);
extern void TESDataHandler_RemoveIDFromDataHandler(TESDataHandler *self, unsigned int aiID);

extern __declspec(thread) unsigned etMemContextS;

struct MemoryContextScope {
  unsigned prev;
  explicit MemoryContextScope(unsigned n) : prev(etMemContextS) { etMemContextS = n; }
  ~MemoryContextScope() { etMemContextS = prev; }
};

struct BSAutoWriteLock {
  BSReadWriteLock *lock;
  explicit BSAutoWriteLock(BSReadWriteLock &l) : lock(&l) { BSReadWriteLock_LockForWrite(lock); }
  ~BSAutoWriteLock() { BSReadWriteLock_UnlockWrite(lock); }
};

struct FormMapEntry {
  unsigned key;
  TESForm *value;
  FormMapEntry *next;
};

struct FormMapKernel;
struct AlwaysMatchExtractValueFunctor {
  TESForm **value;
};
extern bool BSTScatterTableKernel_ConditionalRemoveAt_TESForm_AlwaysMatchExtractValueFunctor(FormMapKernel *self, FormMapEntry *apTable, unsigned int auiHashValue, unsigned int const &arKey,
                          AlwaysMatchExtractValueFunctor &arFunctor);
extern bool BSTScatterTableKernel_SetAt_TESForm(FormMapKernel *self, FormMapEntry *apTable, unsigned int auiHashValue, unsigned int const &aKey,
                          TESForm *const &aValue, NoOpPreviousValueFunctor &arPreviousValueHandler);
extern void BSTScatterTableBase_Rehash_uint_TESForm(FormMapKernel *self);

struct FormMapKernel {
  unsigned pad0;
  unsigned capacity;
  unsigned free;
  unsigned good;
  const void *sentinel;
  void *allocator;
  FormMapEntry *entries;

  static unsigned Hash(unsigned key) {
    unsigned crc;
    BSCRC32_GenerateCRC_2(crc, key, 0);
    return crc;
  }
  __forceinline bool RemoveAt(const unsigned &key, TESForm *&value) {
    unsigned hash = Hash(key);
    AlwaysMatchExtractValueFunctor functor = {&value};
    return BSTScatterTableKernel_ConditionalRemoveAt_TESForm_AlwaysMatchExtractValueFunctor(this, entries, hash, key, functor);
  }
  __forceinline void SetAt(const unsigned &key, TESForm *const &value) {
    unsigned hash = Hash(key);
    NoOpPreviousValueFunctor previous;
    while (!BSTScatterTableKernel_SetAt_TESForm(this, entries, hash, key, value, previous))
      BSTScatterTableBase_Rehash_uint_TESForm(this);
  }
};

struct FormMap {
  void *hashPolicy;
  FormMapKernel kernel;
};

extern FormMap *TESForm_pAllForms;
extern BSReadWriteLock TESForm_AllFormsMapLock;
extern TESDataHandler *BSTSingletonSDMBase_pinstanceS_TESDataHandler;

class TESFileArray;
class TESForm {
public:
  virtual ~TESForm();
  TESFileArray* SourceFiles;
  unsigned iFormFlags;
  unsigned iFormID;
  unsigned short sInGameFormFlags;
  unsigned char cFormType;
  virtual void SetFormID(unsigned aiID, bool abUpdateFile);
  bool GetFormFlag(unsigned bit) const { return ((iFormFlags >> bit) & 1) != 0; }
};

// src: PC_PDB_2019 0x140154800
void TESForm::SetFormID(unsigned aiID, bool abUpdateFile) {
  MemoryContextScope context(98);
  if (aiID != iFormID) {
    if (!GetFormFlag(14)) {
      TESForm *apOldForm = 0;
      if (iFormID) {
        BSAutoWriteLock lock(TESForm_AllFormsMapLock);
        TESForm_pAllForms->kernel.RemoveAt(iFormID, apOldForm);
      }
      apOldForm = 0;
      if (abUpdateFile && iFormID)
        TESDataHandler_RemoveIDFromDataHandler(BSTSingletonSDMBase_pinstanceS_TESDataHandler, iFormID);
      iFormID = aiID;
      if (aiID) {
        BSAutoWriteLock lock(TESForm_AllFormsMapLock);
        TESForm_pAllForms->kernel.SetAt(iFormID, this);
      }
    } else {
      iFormID = aiID;
    }
  }
}
}   // namespace ns_TESForm_SetFormID

// @f4 0x140155000  shared/formcomponents/TESForm.cpp:6569
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BGSTypedFormValuePair_SetFormValue {
#define BSTARRAY_SPECIAL_MEMBERS


template <class T1, class T2>
struct BSTTuple {
    BSTTuple(T1 aFirst, unsigned int aSecond) : first(aFirst)
    {
        second.i = aSecond;
    }

    T1 first;
    T2 second;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    void* operator new(size_t aSize)
    {
        return MemoryManager::Instance().Allocate(aSize, 0, false);
    }

    T* begin()
    {
        return !size ? 0 : static_cast<T*>(this->data);
    }

    T* end()
    {
        return !size ? 0 : static_cast<T*>(this->data) + size;
    }

    T* AddUninitializedSlot()
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        uint32_t idx = AddUninitialized(functor, this->capacity, static_cast<uint32_t>(sizeof(T)));
        if (idx != static_cast<uint32_t>(-1)) {
            return static_cast<T*>(this->data) + idx;
        }
        return 0;
    }
};

namespace BGSTypedFormValuePair {

union SharedVal {
    unsigned int i;
    float f;
};

typedef BSTTuple<TESForm*, SharedVal> Pair;
typedef BSTArray<Pair, BSTArrayHeapAllocator> PairArray;

static inline Pair* FindPair(PairArray* apPairs, const TESForm* apForm)
{
    Pair* found = 0;
    if (apPairs) {
        Pair* it = apPairs->begin();
        Pair* end = apPairs->end();
        for (; it != end; ++it) {
            if (it->first == apForm) {
                found = it;
                break;
            }
        }
    }
    return found;
}

// src: PC_PDB_2019 0x140155000
void SetFormValue(PairArray*& arpPairs, const TESForm* apForm, unsigned int auiValue)
{
    Pair* found = FindPair(arpPairs, apForm);
    if (found) {
        found->second.i = auiValue;
        return;
    }

    if (!arpPairs) {
        arpPairs = new PairArray();
    }

    Pair* slot = arpPairs->AddUninitializedSlot();
    if (slot) {
        new (slot) Pair(const_cast<TESForm*>(apForm), auiValue);
    }
}

} // namespace BGSTypedFormValuePair
}   // namespace ns_BGSTypedFormValuePair_SetFormValue
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140155140  shared/formcomponents/TESForm.cpp:6592
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BGSTypedFormValuePair_SetFormValueFloat {
#define BSTARRAY_SPECIAL_MEMBERS


// src: PC_PDB_2019 (BSTTuple<A,B>: two members)
template <class A, class B>
struct BSTTuple
{
    BSTTuple() {}
    BSTTuple(const A& arFirst, const B& arSecond) : first(arFirst), second(arSecond) {}
    BSTTuple(const BSTTuple& arOther) : first(arOther.first), second(arOther.second) {}

    A first;    // 0x0
    B second;   // 0x8
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // src: reasoned (the engine's heap new, inline: the game calls MemoryManager::Allocate(size, 0, false) directly)
    static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }

    // null at both ends when empty (the game tests the size for each)
    T* begin() { return size == 0 ? 0 : static_cast<T*>(data); }
    T* end() { return size == 0 ? 0 : static_cast<T*>(data) + size; }

    // src: reasoned (BSTArray::Add: AddUninitialized, then copy-construct the item in place)
    void Add(const T& arItem)
    {
        const unsigned int uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), capacity, sizeof(T));
        if (uiIndex != 0xFFFFFFFF)
        {
            T* pItem = static_cast<T*>(data) + uiIndex;
            if (pItem)
                ::new (pItem) T(arItem);
        }
    }
};

namespace BGSTypedFormValuePair
{
// src: PC_PDB_2019 (BGSTypedFormValuePair::SharedVal: the value as a float or an integer)
union SharedVal
{
    float fValue;
    unsigned int uiValue;
};

typedef BSTTuple<TESForm*, SharedVal> Pair;
typedef BSTArray<Pair, BSTArrayHeapAllocator> PairArray;

void SetFormValueFloat(PairArray*& arpPairs, const TESForm* apForm, float afValue);

// src: reasoned name (the pair for a form, or none)
inline Pair* FindPair(PairArray* apPairs, const TESForm* apForm)
{
    Pair* pResult = 0;
    if (apPairs)
    {
        for (Pair* pPair = apPairs->begin(), *pEnd = apPairs->end(); pPair != pEnd; ++pPair)
        {
            if (pPair->first == apForm)
            {
                pResult = pPair;
                break;
            }
        }
    }
    return pResult;
}
}

// src: PC_PDB_2019 0x140155140
void BGSTypedFormValuePair::SetFormValueFloat(PairArray*& arpPairs, const TESForm* apForm, float afValue)
{
    Pair* pPair = FindPair(arpPairs, apForm);
    if (pPair)
        pPair->second.fValue = afValue;
    else
    {
        if (!arpPairs)
            arpPairs = new PairArray;
        // Q14: the pair is filled member by member (the float goes into the union through memory and is copied as an
        // integer, as in the game; building it with the two-argument constructor from a SharedVal adds a second temporary)
        Pair pair;
        pair.first = const_cast<TESForm*>(apForm);
        pair.second.fValue = afValue;
        arpPairs->Add(pair);
    }
}
}   // namespace ns_BGSTypedFormValuePair_SetFormValueFloat
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1401560c0  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_TESForm {
struct Elem { void* ptr; uint64_t pad; };
struct Ctx {
    int operator()(const Elem& e, bool& remove) const {
        remove = (e.ptr == 0); return 1;
    }
};

struct Array : public BSTArrayHeapAllocator, public BSTArrayBase {
    Elem* Data() const { return static_cast<Elem*>(data); }

    struct Iter {
        Elem* ptr;
        Iter(Elem* p) : ptr(p) {}
        ~Iter() {}
        bool operator!=(const Iter& o) const { return ptr != o.ptr; }
    };

    Iter begin() const { return Iter(size == 0 ? 0 : Data()); }
    Iter end() const { return Iter(size == 0 ? 0 : Data() + size); }

    void ForEachRemovable(Ctx& ctx, bool fastRemove);
};

// Iterates array entries and removes null pointer elements.
// src: PC_PDB_2019 0x1401560c0
void Array::ForEachRemovable(Ctx& aFunctor, bool abRemoveFast) {
    Iter it = begin();
    int res = 1;
    while (it != end() && res == 1) {
        bool remove = false;
        res = aFunctor(*it.ptr, remove);
        if (remove) {
            uint32_t idx = static_cast<uint32_t>(it.ptr - Data());
            if (abRemoveFast) {
                uint32_t count = 1;
                uint32_t remain = size - idx - 1;
                if (remain < count) {
                    count = remain;
                }
                MoveItems(data, idx, size - count, count, sizeof(Elem));
                it.ptr = (--size == 0) ? 0 : (Data() + idx);
            } else {
                if (size == 1) {
                    if (data) {
                        size = 0;
                        it.ptr = 0;
                        continue;
                    }
                } else {
                    MoveItems(data, idx, idx + 1, size - idx - 1, sizeof(Elem));
                    --size;
                }
                it.ptr = (size == 0) ? 0 : (Data() + idx);
            }
        } else {
            ++it.ptr;
        }
    }
}
}   // namespace ns_BSTArray_ConditionalRemove_TESForm

// @f4 0x1429abf20  shared/formcomponents/TESForm.cpp:2013
namespace ns_init_bBackgroundLoadVMData {
// src: PC_PDB_2019 0x1429abf20: bBackgroundLoadVMData. One definition, two functions: its dynamic initializer 0x1429abf20 and its atexit
// destructor 0x142b57cd0.
SettingT<INISettingCollection> bBackgroundLoadVMData("bBackgroundLoadVMData:General", true);
}   // namespace ns_init_bBackgroundLoadVMData

// @f4 0x142b57cd0
// src: PC_PDB_2019 0x1429abf20: bBackgroundLoadVMData. One definition, two functions: its dynamic initializer 0x1429abf20 and its atexit
// destructor 0x142b57cd0.
SettingT<INISettingCollection> bBackgroundLoadVMData("bBackgroundLoadVMData:General", true);
