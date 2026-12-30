// Functions of shared/tesforms/objects/BGSConstructibleObject in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "Setting.h"
#include "shared/FormFactoryBase.h"
#include "BSReadWriteLock.h"
#include "types/BGSInventoryItem.h"

// @f4 0x1402e8810  shared/tesforms/objects/BGSConstructibleObject.cpp:503
namespace ns_ListHasItem {
class TESBoundObject;
class BGSInventoryList;

extern void BSReadWriteLock_LockForRead(BSReadWriteLock *self);
extern void BSReadWriteLock_UnlockRead(BSReadWriteLock *self);
extern int ComponentFinder_operator_call(void *self, const struct BGSInventoryItem &arItem);
extern unsigned int BGSInventoryList_GetCount(BGSInventoryList const *self, TESBoundObject const *apObject);
extern unsigned int BGSInventoryList_GetQuestItemCount(BGSInventoryList const *self, TESBoundObject const *apObject);
extern unsigned int BSTArray_Add_BSTTuple_TESBoundObject_uint_BSScrapArrayAllocator(void *self, TESBoundObject *aP0, unsigned int aP1);


class TESForm {
public:
  virtual void Unk_00();
  virtual void GetFormComponentType();
  virtual void InitializeDataComponent();
  virtual void ClearDataComponent();
  virtual void InitComponent();
  virtual void Unk_05();
  virtual void Unk_06();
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
  virtual bool IsBoundObject() const;
  uint8_t unk08[0x12];
  uint8_t formType;
};

struct BSReadLockedList {
  uint8_t unk00[0x58];
  BGSInventoryItem *data;
  uint32_t capacity;
  uint32_t unk64;
  uint32_t size;
  uint8_t unk6C[12];
  uint8_t lock[8];
  bool empty() const { return size == 0; }
  BGSInventoryItem *begin() const { return empty() ? 0 : data; }
  BGSInventoryItem *end() const { return empty() ? 0 : data + size; }
};

struct ItemIter {
  BGSInventoryItem *p;
  ItemIter(BGSInventoryItem *q) : p(q) {}
  BGSInventoryItem &operator*() const { return *p; }
  ItemIter &operator++() { ++p; return *this; }
  bool operator!=(BGSInventoryItem *e) const { return p != e; }
};

struct ReadLock {
  BSReadWriteLock *lock;
  explicit ReadLock(BSReadWriteLock *l) : lock(l) { BSReadWriteLock_LockForRead(lock); }
  ~ReadLock() {
    if (lock)
      BSReadWriteLock_UnlockRead(lock);
  }
};

struct ItemTuple {
  TESBoundObject *first;
  uint32_t second;
  ItemTuple(TESBoundObject *f, uint32_t s) : first(f), second(s) {}
  ItemTuple &operator=(const ItemTuple &o) {
    if (&o != this) {
      first = o.first;
      second = o.second;
    }
    return *this;
  }
};

struct ItemTupleArray {
  void *allocator;
  ItemTuple *data;
  uint32_t capacity;
  uint32_t pad;
  uint32_t size;
};

struct ComponentFinder {
  TESForm *form;
  ItemTupleArray *outItems;
  void *requiredItems;
  uint32_t count;
  uint32_t needed;
  bool firstPass;
};

static __forceinline void Scan(BGSInventoryList &list, ComponentFinder &invfunc, uint32_t &needed) {
  BSReadLockedList *l = reinterpret_cast<BSReadLockedList *>(&list);
  ReadLock lock(reinterpret_cast<BSReadWriteLock *>(l->lock));
  ItemIter it(l->begin());
  BGSInventoryItem *end = l->end();
  if (it != end) {
    for (; it != end; ++it) {
      if (ComponentFinder_operator_call(&invfunc, *it) != 1)
        break;
    }
    needed = invfunc.needed;
  }
}

// src: PC_PDB_2019 0x1402e8810
bool ListHasItem(BGSInventoryList &arList, TESForm *apForm, uint32_t auiCount,
                 ItemTupleArray *apOutItemA, uint32_t *apiOutNeedsMore,
                 void *apRequiredItemsA) {
  bool result = false;
  if (apForm->formType == 8) {
    ComponentFinder invfunc;
    invfunc.form = apForm;
    invfunc.outItems = apOutItemA;
    invfunc.requiredItems = apRequiredItemsA;
    invfunc.count = auiCount;
    invfunc.needed = auiCount;
    invfunc.firstPass = true;
    uint32_t needed = auiCount;
    Scan(arList, invfunc, needed);
    invfunc.firstPass = false;
    Scan(arList, invfunc, needed);
    result = needed == 0;
    if (!result && apiOutNeedsMore)
      *apiOutNeedsMore = needed;
  } else if (apForm->IsBoundObject()) {
    TESBoundObject *obj = reinterpret_cast<TESBoundObject *>(apForm);
    uint32_t have = BGSInventoryList_GetCount(&arList, obj) - BGSInventoryList_GetQuestItemCount(&arList, obj);
    if (have >= auiCount) {
      result = true;
      if (apOutItemA) {
        uint32_t idx = 0xFFFFFFFFu;
        uint32_t n = apOutItemA->size;
        for (uint32_t i = 0; i < n; ++i) {
          if (idx != 0xFFFFFFFFu)
            break;
          if (obj == apOutItemA->data[i].first)
            idx = i;
        }
        if (idx != 0xFFFFFFFFu) {
          ItemTuple &e = apOutItemA->data[idx];
          ItemTuple updated(apOutItemA->data[idx].first, auiCount);
          if (e.second < auiCount)
            e = updated;
        } else {
          BSTArray_Add_BSTTuple_TESBoundObject_uint_BSScrapArrayAllocator(apOutItemA, obj, auiCount);
        }
      }
    } else if (apiOutNeedsMore) {
      *apiOutNeedsMore = auiCount - have;
    }
  }
  return result;
}
}   // namespace ns_ListHasItem

// @f4 0x1402e9a00  shared/formcomponents/TESForm.h:231
namespace ns_ConcreteObjectFormFactory_BGSConstructibleObject_143_63_1_ctor {
// The constructor of ConcreteObjectFormFactory<BGSConstructibleObject, 143, 63, 1>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 143 (0x8f); then it sets its own vtable.  src: RTTI (the vtables it stores)

class BGSConstructibleObject;  // src: RTTI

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

template ConcreteObjectFormFactory<BGSConstructibleObject, 143, 63, 1>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace ns_ConcreteObjectFormFactory_BGSConstructibleObject_143_63_1_ctor

// @f4 0x1402e9c70
namespace ns_ConcreteObjectFormFactory_BGSConstructibleObject_143_63_1_dtor {
// The destructor of ConcreteFormFactory<BGSConstructibleObject, 143>: clears the factory slot of form type 143 (0x8f), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class BGSConstructibleObject;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    void ConcreteObjectFormFactory_BGSConstructibleObject_143_63_1_dtor();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::ConcreteObjectFormFactory_BGSConstructibleObject_143_63_1_dtor()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<BGSConstructibleObject, 143>::ConcreteObjectFormFactory_BGSConstructibleObject_143_63_1_dtor();
}   // namespace ns_ConcreteObjectFormFactory_BGSConstructibleObject_143_63_1_dtor

// @f4 0x1402ea4f0  shared/tesforms/character/BGSKeyword.h:422
namespace ns_BGSTypedKeywordValueArray_9_LoadData {
class TESFile {
public:
    uint8_t unk00[0x2b8];
    uint32_t uiChunkSize;
    bool GetChunkData(void* apBuffer, uint32_t auiMaxSize);
};

class TESForm {
public:
    virtual ~TESForm();
    TESFile* GetFile(int32_t aiIndex);
    static void AddCompileIndex(uint32_t& aruiFormID, TESFile* apFile);
    static TESForm* GetFormByNumericID(uint32_t auiFormID);
};

class BGSKeyword : public TESForm {
public:
    enum KeywordType { kType0 = 0, kTypeN = 9 };
    static uint16_t GetIndexForTypedKeyword(const BGSKeyword* apKeyword, KeywordType aeType);
};

class MemoryManager {
public:
    struct AutoScrapBuffer {
        void* pBuffer;
        AutoScrapBuffer(size_t auiSize, size_t auiAlign);
        ~AutoScrapBuffer();
    };
protected:
    static void UpdateInitState(char* apMem, uint32_t* apState);
    friend struct TypedKeywordValue;
public:
    void* Allocate(size_t auiSize, uint32_t auiAlign, bool abAlign);
};

extern "C" char MemoryManager_Instance_cbuffer[1];
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

struct TypedKeywordValue {
    uint16_t usKeywordIndex;
    __forceinline TypedKeywordValue() : usKeywordIndex(0xFFFF) {}
    void* operator new[](size_t auiSize) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager::UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer)->Allocate(auiSize, 0, false);
    }
};

static __forceinline BGSKeyword* ResolveKeyword(uint32_t auiFormID, TESForm* apForm) {
    if (auiFormID && apForm) {
        TESForm::AddCompileIndex(auiFormID, apForm->GetFile(-1));
        return dynamic_cast<BGSKeyword*>(TESForm::GetFormByNumericID(auiFormID));
    }
    return reinterpret_cast<BGSKeyword*>(static_cast<uintptr_t>(auiFormID));
}

template <int N>
class BGSTypedKeywordValueArray {
public:
    TypedKeywordValue* pArray;
    uint32_t uiSize;

    void LoadData(TESFile* apFile, TESForm* apForm);
};

// src: PC_PDB_2019 0x1402ea4f0
template <>
void BGSTypedKeywordValueArray<9>::LoadData(TESFile* apFile, TESForm* apOwner) {
    uiSize = apFile->uiChunkSize >> 2;
    if (uiSize) {
        pArray = new TypedKeywordValue[uiSize];
        MemoryManager::AutoScrapBuffer buff(static_cast<size_t>(uiSize) * 4, 8);
        uint32_t* pIDs = static_cast<uint32_t*>(buff.pBuffer);
        apFile->GetChunkData(pIDs, uiSize * 4);
        for (uint32_t i = 0; i < uiSize; ++i) {
            TypedKeywordValue* pDst = &pArray[i];
            BGSKeyword* pKw = ResolveKeyword(pIDs[i], apOwner);
            if (pKw) {
                pDst->usKeywordIndex = BGSKeyword::GetIndexForTypedKeyword(pKw, static_cast<BGSKeyword::KeywordType>(9));
            }
        }
    }
}
}   // namespace ns_BGSTypedKeywordValueArray_9_LoadData

// @f4 0x142b62b30
namespace ns_atexit_sConstructibleFactory {
// Destroys the global ConcreteFormFactory<BGSConstructibleObject, 143>: clears the factory slot of form type 143 (0x8f), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class BGSConstructibleObject;  // src: RTTI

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

// The global factory for BGSConstructibleObject (form type 143).
extern ConcreteFormFactory<BGSConstructibleObject, 143> sConstructibleFactory;

// Destroys the global factory at shutdown.
void atexit_sConstructibleFactory()
{
    sConstructibleFactory.ConcreteFormFactory<BGSConstructibleObject, 143>::~ConcreteFormFactory();
}
}   // namespace ns_atexit_sConstructibleFactory
