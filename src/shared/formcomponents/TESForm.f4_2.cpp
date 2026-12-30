// Functions of shared/formcomponents/TESForm in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "TESForm.h"
#include "MemoryManager.h"

// @f4 0x1401556a0  shared/formcomponents/TESForm.cpp:6762
namespace ns_BGSTypedFormValuePair_Load {
// MemoryManager::GetSingleton's storage and its initialization fence.
extern char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void* Allocate(uint64_t auiSize, uint32_t auiAlignment, bool abAligned);

    // A scratch block that lives as long as the object.
    class AutoScrapBuffer
    {
    public:
        AutoScrapBuffer(uint64_t auiSize, uint64_t auiAlignment);
        ~AutoScrapBuffer();

        void* GetPtr() const { return pData; }

        void* pData;
    };

protected:
    static void UpdateInitState(char* apBuffer, uint32_t* apFence);
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* apAllocator);
void BSTArrayBase_ctor(uint32_t* apSize);
bool BSTArrayBase_SetAllocSize(uint32_t* apSize, const BSTArrayBase::IAllocatorFunctor& arFunctor, uint32_t auiCapacity, uint32_t auiNewSize, uint32_t auiItemSize);

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    static void* operator new(size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 0, false); }
    static void operator delete(void* pvMem);

    BSTArray()
    {
        BSTArrayHeapAllocator_ctor(this);
        BSTArrayBase_ctor(&size);
    }

    bool SetAllocSize(uint32_t auiNewSize) { return BSTArrayBase_SetAllocSize(&size, BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, auiNewSize, sizeof(T)); }
};

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};


// A form record header.
struct FORM
{
    uint32_t form;            // 00
    uint32_t length;          // 04
    uint32_t flags;           // 08
    uint32_t formID;          // 0C
    uint32_t versionControl;  // 10
    uint16_t formVersion;     // 14
    uint16_t vcVersion;       // 16
};

class TESFile
{
public:
    bool GetChunkData(void* apData, uint32_t auiMaxSize);

    char pad000[0x29C];
    FORM m_currentform;          // 29C
    uint32_t m_currentchunkID;   // 2B4
    uint32_t m_actualChunkSize;  // 2B8
};

namespace BGSTypedFormValuePair
{
union SharedVal
{
    uint32_t i;
    float f;
};

typedef BSTArray<BSTTuple<TESForm*, SharedVal> > ValueArray;

void Clear(ValueArray*& arpArray);
void SetFormValue(ValueArray*& arpArray, const TESForm* apForm, uint32_t auiValue);
void Load(ValueArray*& arpArray, TESFile* apFile);

// One pair as the file stores it.
struct FileData
{
    uint32_t formID;
    uint32_t value;
};

// One pair as files before form version 94 stored it.
struct OldFileData
{
    uint32_t formID;
    uint16_t value;
    uint16_t pad06;
};
}

// src: PC_PDB_2019 0x1401556a0
void BGSTypedFormValuePair::Load(ValueArray*& arpPairs, TESFile* apFile)
{
    Clear(arpPairs);
    uint32_t count = apFile->m_actualChunkSize / sizeof(FileData);
    if (apFile->m_currentform.formVersion >= 0x5E)
    {
        if (count)
        {
            if (!arpPairs)
            {
                arpPairs = new ValueArray;
            }
            arpPairs->SetAllocSize(count);
            MemoryManager::AutoScrapBuffer buff(apFile->m_actualChunkSize, 8);
            FileData* data = static_cast<FileData*>(buff.GetPtr());
            apFile->GetChunkData(data, count * sizeof(FileData));
            for (uint32_t i = 0; i < count; ++i)
            {
                const TESForm* form = reinterpret_cast<const TESForm*>(static_cast<uintptr_t>(data[i].formID));
                if (form)
                {
                    SetFormValue(arpPairs, form, data[i].value);
                }
            }
        }
    }
    else
    {
        if (count)
        {
            if (!arpPairs)
            {
                arpPairs = new ValueArray;
            }
            arpPairs->SetAllocSize(count);
            MemoryManager::AutoScrapBuffer buff(apFile->m_actualChunkSize, 8);
            OldFileData* data = static_cast<OldFileData*>(buff.GetPtr());
            apFile->GetChunkData(data, count * sizeof(OldFileData));
            for (uint32_t i = 0; i < count; ++i)
            {
                const TESForm* form = reinterpret_cast<const TESForm*>(static_cast<uintptr_t>(data[i].formID));
                if (form)
                {
                    SetFormValue(arpPairs, form, data[i].value);
                }
            }
        }
    }
}
}   // namespace ns_BGSTypedFormValuePair_Load

// @f4 0x1401558d0  shared/formcomponents/TESForm.cpp:6819
namespace ns_BGSTypedFormValuePair_InitItem {
struct TESFile;
class TESForm {
public:
  void *methods;
  struct Files {
    TESFile **data;
    int count;
  } *sourceFiles;
};
extern TESFile *TESFile_GetIndexFile(TESFile *, unsigned);
extern void TESFile_AdjustFormIDFileIndex(const TESFile *, unsigned &);
extern TESForm *TESForm_GetFormByNumericID(unsigned);
extern __declspec(thread) unsigned etMemContextS;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char *, unsigned *);
extern void MemoryManager_Deallocate(MemoryManager *, void *, bool);
extern void BSTArrayBase_dtor(BSTArrayBase *);
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator *);
namespace BGSTypedFormValuePair {
union SharedVal {
  float value;
  TESForm *form;
};
} // namespace BGSTypedFormValuePair
template <class K, class V> struct BSTTuple {
  K first;
  V second;
};
template <class T, class A> class BSTArray : public A, public BSTArrayBase {
public:
  bool empty() const { return size == 0; }
  T *entries() const { return static_cast<T *>(data); }
  struct IteratorBase {
    ~IteratorBase() {}
  };
  struct iterator : IteratorBase {
    T *value;
    iterator(T *p) : value(p) {}
    T &operator*() const { return *value; }
    bool operator!=(const iterator &other) const {
      return value != other.value;
    }
    T *operator->() const { return value; }
    iterator &operator++() {
      ++value;
      return *this;
    }
  };
  iterator begin() const { return empty() ? 0 : entries(); }
  iterator end() const { return empty() ? 0 : entries() + size; }
  T *erase(T *it) {
    unsigned index = static_cast<unsigned>(it - entries());
    if (size == 1) {
      if (data)
        size = 0;
    } else {
      MoveItems(data, index, index + 1, size - index - 1, sizeof(T));
      --size;
    }
    if (!size)
      return 0;
    return entries() + index;
  }
  ~BSTArray() {
    if (data) {
      Deallocate();
      size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
  }
  static void operator delete(void *p) {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(reinterpret_cast<char *>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
  }
};
namespace BGSTypedFormValuePair {
typedef BSTTuple<TESForm *, SharedVal> Pair;
typedef BSTArray<Pair, BSTArrayHeapAllocator> Pairs;
struct MemoryContext {
  unsigned previous;
  MemoryContext() : previous(etMemContextS) { etMemContextS = 0x62; }
  ~MemoryContext() { etMemContextS = previous; }
};
static inline TESForm *resolve(unsigned &uitempint, TESForm *apOwner) {
  TESFile *file = apOwner->sourceFiles && apOwner->sourceFiles->count > 0
                      ? apOwner->sourceFiles
                            ->data[unsigned(apOwner->sourceFiles->count) - 1]
                      : 0;
  if (uitempint > 0x7ff && file) {
    TESFile *indexed = TESFile_GetIndexFile(file, (uitempint >> 24) + 1);
    if (!indexed)
      indexed = file;
    TESFile_AdjustFormIDFileIndex(indexed, uitempint);
  }
  return TESForm_GetFormByNumericID(uitempint);
}
// src: PC_PDB_2019 0x1401558d0
void InitItem(Pairs *&arpPairs, TESForm *apOwner) {
  MemoryContext context;
  if (arpPairs) {
    bool missing = false;
    for (Pair &pair : *arpPairs) {
      Pair *p = &pair;
      unsigned uitempint = unsigned(reinterpret_cast<size_t>(p->first));
      if ((uitempint && apOwner && !(p->first = resolve(uitempint, apOwner))) ||
          !p->first)
        missing = true;
    }
    if (missing) {
      Pairs *a = arpPairs;
      for (auto p = a->begin(); (a && p != a->end());) {
        if (!p->first)
          p = a->erase(p.value);
        else
          ++p;
      }
      if (!arpPairs->size) {
        delete arpPairs;
        arpPairs = 0;
      }
    }
  }
}
} // namespace BGSTypedFormValuePair
}   // namespace ns_BGSTypedFormValuePair_InitItem
