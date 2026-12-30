// Functions of shared/tesforms/gameplay/BGSListForm in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "NiPoint3.h"
#include <intrin.h>
#include "NiRefObject.h"
#include <string.h>
#include "TESForm.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "Setting.h"
#include "shared/BSTSmallArrayHeapAllocatorCore.h"
#include "MemoryManager.h"

// @f4 0x1404b0270  shared/tesforms/gameplay/BGSListForm.cpp:51
namespace ns_BGSListForm_dtor {
// src: PC_PDB_2019 0x1404b0270
// BGSListForm::~BGSListForm() (Shared/TESForms/Gameplay/BGSListForm.cpp): clears the list data, frees the form array,
// then the TESForm part.

// BSTArrayBase / BSTArrayHeapAllocator destructors (not declared by the shared header yet).
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);


// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// Storage access and allocator teardown for each allocator kind.
inline void* GetArrayBuffer(const BSTArrayHeapAllocator& arAllocator)
{
    return arAllocator.data;
}

template <unsigned int N>
inline void* GetArrayBuffer(const BSTSmallArrayHeapAllocator<N>& arAllocator)
{
    return arAllocator.GetBuffer();
}

inline void DestroyAllocator(BSTArrayHeapAllocator* apAllocator)
{
    BSTArrayHeapAllocator_dtor(apAllocator);
}

template <unsigned int N>
inline void DestroyAllocator(BSTSmallArrayHeapAllocator<N>*)
{
}

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (GetArrayBuffer(*this)) {
            unsigned int count = this->size;
            T* items = (T*)GetArrayBuffer(*this);
            for (unsigned int i = 0; i < count; ++i) {
                items->~T();
                ++items;
            }
            this->Deallocate();
            this->size = 0;
        }
        BSTArrayBase_dtor(this);
        DestroyAllocator(this);
    }
};

// src: PC_PDB_2019 (BSTSmallArray<T, N>)
template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
};


// src: PC_PDB_2019 (BGSListForm)
class BGSListForm : public TESForm
{
public:
    virtual ~BGSListForm();
    virtual void ClearData();

    BSTArray<TESForm*, BSTArrayHeapAllocator> ArrayOfForms;                 // 20
    BSTArray<unsigned int, BSTArrayHeapAllocator>* pScriptAddedTempFormA;    // 38
    unsigned int iScriptAddedFormCount;                                      // 40
};

BGSListForm::~BGSListForm()
{
    BGSListForm::ClearData();
}
}   // namespace ns_BGSListForm_dtor

// @f4 0x1404b0ac0  shared/tesforms/gameplay/BGSListForm.cpp:288
namespace ns_BGSListForm_AddScriptAddedForm {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char *, unsigned *);
extern void *MemoryManager_Allocate(MemoryManager *, size_t, unsigned, bool);
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator *);
extern void BSTArrayBase_ctor(BSTArrayBase *);
class TESForm;
extern bool TESForm_IsCreated(TESForm const *self);
extern unsigned BSTArray_TESForm_BSTArrayHeapAllocator_Add_ExtraDataList(void *self, TESForm *const &aValue);
class TESFileArray;
class TESForm {
public:
  struct Dispatch {
    void *beforeMark[13];
    void (*MarkAsModified)(TESForm *, unsigned);
    void *beforeReference[37];
    class TESObjectREFR *(*AsReference)(TESForm *);
  };
  Dispatch *vtable;
  TESFileArray* SourceFiles;
  unsigned iFormFlags, iFormID;
  unsigned short sInGameFormFlags;
  unsigned char cFormType;
};

template <class T> class BSTArray {
public:
  BSTArrayHeapAllocator allocator;
  BSTArrayBase base;

  BSTArray() {
    BSTArrayHeapAllocator_ctor(&allocator);
    BSTArrayBase_ctor(&base);
  }
  unsigned Find(const T &value) const {
    unsigned found = ~0u;
    for (unsigned i = 0; i < base.size && found == ~0u; ++i) {
      if (static_cast<T *>(allocator.data)[i] == value)
        found = i;
    }
    return found;
  }
  void Add(T value) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    unsigned index =
        base.AddUninitialized(functor, allocator.capacity, sizeof(T));
    new (static_cast<T *>(allocator.data) + index) T(value);
  }
  static void *operator new(size_t size) {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer), size,
                         0, false);
  }
};
class BGSListForm : public TESForm {
  BSTArray<TESForm *> ArrayOfForms;
  BSTArray<unsigned> *pScriptAddedTempFormA;
  unsigned iScriptAddedFormCount;

public:
  void AddScriptAddedForm(TESForm *apAddedForm);
};

// src: PC_PDB_2019 0x1404b0ac0
void BGSListForm::AddScriptAddedForm(TESForm *apAddedForm) {
  TESForm *form = apAddedForm;
  if (!form)
    return;
  if (!form->vtable->AsReference(form) && !TESForm_IsCreated(form)) {
    if (ArrayOfForms.Find(form) != ~0u)
      return;
    BSTArray_TESForm_BSTArrayHeapAllocator_Add_ExtraDataList(&ArrayOfForms, apAddedForm);
    ++iScriptAddedFormCount;
    vtable->MarkAsModified(this, 0x80000000);
    return;
  } else {
    if (pScriptAddedTempFormA) {
      const unsigned id = form->iFormID;
      if (pScriptAddedTempFormA->Find(id) != ~0u)
        return;
    }
    if (!pScriptAddedTempFormA)
      pScriptAddedTempFormA = new BSTArray<unsigned>;
    pScriptAddedTempFormA->Add(form->iFormID);
  }
  ++iScriptAddedFormCount;
  vtable->MarkAsModified(this, 0x80000000);
}
}   // namespace ns_BGSListForm_AddScriptAddedForm

// @f4 0x1404b15a0  shared/formcomponents/TESForm.h:210
namespace ns_ConcreteFormFactory_BGSListForm_94_Create {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager*, int*);
extern void* MemoryManager_Allocate(MemoryManager*, size_t, unsigned, bool);

class TESForm;
extern void TESForm_ctor(TESForm*);

class TESFileArray;
class __declspec(novtable) TESForm {
public:
    TESForm() { TESForm_ctor(this); }
    virtual ~TESForm();
    TESFileArray* SourceFiles;
    unsigned iFormFlags;
    unsigned iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
extern void BSTArrayBase_ctor(BSTArrayBase*);
extern void TESForm_InitializeData(TESForm*);


template<class T, class Allocator> class BSTArray {
    Allocator allocator;
    BSTArrayBase arrayBase;
public:
    BSTArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&arrayBase);
    }
};

class BGSListForm : public TESForm {
    BSTArray<TESForm*, BSTArrayHeapAllocator> ArrayOfForms;
    BSTArray<unsigned, BSTArrayHeapAllocator>* pScriptAddedTempFormA;
    unsigned iScriptAddedFormCount;
public:
    BGSListForm() {
        TESForm_InitializeData(this);
        cFormType = 94;
        iScriptAddedFormCount = 0;
        pScriptAddedTempFormA = nullptr;
    }
    virtual ~BGSListForm();
};

class IFormFactory {
public:
    virtual TESForm* Create() = 0;
};

template<class Form, int FormID>
class ConcreteFormFactory : public IFormFactory {
    const char* pName;
public:
    virtual TESForm* Create();
};

template<>
// src: PC_PDB_2019 0x1404b15a0
TESForm* ConcreteFormFactory<BGSListForm, 94>::Create()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(BGSListForm), 0, false);
    return new (storage) BGSListForm;
}
}   // namespace ns_ConcreteFormFactory_BGSListForm_94_Create
