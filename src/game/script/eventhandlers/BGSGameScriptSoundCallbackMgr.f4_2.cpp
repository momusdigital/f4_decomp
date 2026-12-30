// Functions of game/script/eventhandlers/BGSGameScriptSoundCallbackMgr in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include <cstdint>
#include "shared/AlwaysMatchFunctor.h"
#include "BSTArray_inst.h"
#include "shared/BSStorage.h"
#include "BSTSingletonSDM.h"

// @f4 0x141356070  game/script/eventhandlers/BGSGameScriptSoundCallbackMgr.cpp:184
namespace ns_GameScript_SoundCallbackMgr_LoadGame {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator *);
extern void BSTArrayBase_ctor(BSTArrayBase *);
extern void BSScript_Variable_Cleanup(void *self);

namespace BSScript {
class TypeInfo {
public:
  enum RawType { kNone, kObject, kString, kInt, kFloat, kBool };
  union {
    size_t bits;
    unsigned raw;
  };
  explicit TypeInfo(RawType aType) {
    bits = 0;
    raw = aType;
  }
  RawType GetRawType() const;
};
class Variable {
public:
  TypeInfo VarType;
  size_t uiValue;
  explicit Variable(const TypeInfo &type) : VarType(type), uiValue(0) {}
  ~Variable() { BSScript_Variable_Cleanup(this); }
  void SetBool(bool abValue) {
    if (VarType.GetRawType() == TypeInfo::kBool)
      uiValue = abValue;
  }
};
class IVirtualMachine {
public:
  virtual ~IVirtualMachine();
  long refCount;
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual void v7();
  virtual void v8();
  virtual void v9();
  virtual void v10();
  virtual void v11();
  virtual void v12();
  virtual void v13();
  virtual void v14();
  virtual void v15();
  virtual void v16();
  virtual void v17();
  virtual void v18();
  virtual void v19();
  virtual void v20();
  virtual void v21();
  virtual void v22();
  virtual void v23();
  virtual void v24();
  virtual void v25();
  virtual void v26();
  virtual void v27();
  virtual void v28();
  virtual void v29();
  virtual void v30();
  virtual void v31();
  virtual void v32();
  virtual void v33();
  virtual void v34();
  virtual void v35();
  virtual void v36();
  virtual void v37();
  virtual void v38();
  virtual void v39();
  virtual void v40();
  virtual void v41();
  virtual void v42();
  virtual void v43();
  virtual void v44();
  virtual void v45();
  virtual void v46();
  virtual void v47();
  virtual void v48();
  virtual void ReturnFromLatent(unsigned auiStackID, const Variable &aReturn);
};
}

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  BSTSmartPointer() : ptr(0) {}
  BSTSmartPointer &operator=(const BSTSmartPointer &o) {
    T *old = ptr;
    T *next = o.ptr;
    if (old != next) {
      ptr = next;
      if (next)
        _InterlockedIncrement(&next->refCount);
      if (old && _InterlockedDecrement(&old->refCount) == 0)
        delete old;
    }
    return *this;
  }
  ~BSTSmartPointer() {
    T *object = ptr;
    if (object && _InterlockedDecrement(&object->refCount) == 0)
      delete object;
  }
  T *operator->() const { return ptr; }
  T *ptr;
};

namespace GameScript {
struct SuspendedScript {
  unsigned uiStackID;
  BSTSmartPointer<BSScript::IVirtualMachine> pVM;
};
}

template <>
class BSTArray<GameScript::SuspendedScript, BSTArrayHeapAllocator>
    : public BSTArrayHeapAllocator,
      public BSTArrayBase {
public:
  typedef GameScript::SuspendedScript Item;
  BSTArray() {
    BSTArrayHeapAllocator_ctor(this);
    BSTArrayBase_ctor(this);
  }
  ~BSTArray();
  Item &operator[](unsigned i) { return static_cast<Item *>(data)[i]; }
  void clear() {
    Item *items = static_cast<Item *>(data);
    if (items) {
      const unsigned total = size;
      for (unsigned i = 0; i < total; ++i)
        items[i].~Item();
      Deallocate();
      size = 0;
    }
  }
};


namespace GameScript {
bool LoadSuspendedScriptArray(
    const BSStorage &akStorage,
    BSTArray<SuspendedScript, BSTArrayHeapAllocator> &arkSuspendedScripts);

namespace SoundMgrInternal {
struct BSIntrusiveRefCounted {
  unsigned uiRefCount;
  BSIntrusiveRefCounted() : uiRefCount(0) {}
};
struct WaitingOnSoundScripts : public BSIntrusiveRefCounted {
  BSTArray<SuspendedScript, BSTArrayHeapAllocator> SuspendedScripts;
};
}

class GameVM {
public:
  char pad0[0xb0];
  BSTSmartPointer<BSScript::IVirtualMachine> spVM;
};

class SoundCallbackMgr {
public:
  bool LoadGame(const BSStorage &akStorage);
};
}
extern GameScript::GameVM *BSTSingletonSDMBase_pinstanceS_GameVM;

namespace GameScript {
// src: PC_PDB_2019 0x141356070
bool SoundCallbackMgr::LoadGame(const BSStorage &akStorage) {
  BSTSmartPointer<BSScript::IVirtualMachine> spVM;
  spVM = BSTSingletonSDMBase_pinstanceS_GameVM->spVM;
  unsigned uiCount;
  const int iError = akStorage.Read(4, (unsigned char *)&uiCount);
  unsigned uiNumSounds = iError == 0 ? uiCount : 0;
  bool bResult = iError == 0;
  for (unsigned i = 0; i < uiNumSounds && bResult; ++i) {
    unsigned uiSoundID;
    bResult = akStorage.Read(4, (unsigned char *)&uiSoundID) == 0;
    if (bResult) {
      SoundMgrInternal::WaitingOnSoundScripts tempCallbacks;
      bResult = LoadSuspendedScriptArray(akStorage, tempCallbacks.SuspendedScripts);
      if (bResult) {
        BSScript::Variable kReturn((BSScript::TypeInfo(BSScript::TypeInfo::kBool)));
        kReturn.SetBool(false);
        for (unsigned j = 0; j < tempCallbacks.SuspendedScripts.size; ++j) {
          SuspendedScript &kScript = tempCallbacks.SuspendedScripts[j];
          kScript.pVM->ReturnFromLatent(kScript.uiStackID, kReturn);
        }
        tempCallbacks.SuspendedScripts.clear();
      }
    }
  }
  return bResult;
}
}
}   // namespace ns_GameScript_SoundCallbackMgr_LoadGame

// @f4 0x141356380  game/script/eventhandlers/BGSGameScriptSoundCallbackMgr.cpp:137
namespace ns_GameScript_SoundCallbackMgr_HandleSoundCompletion {
class MemoryManager {
public:
    void Deallocate(void* pMemory, bool abAligned);
protected:
    static void UpdateInitState(char* buffer, uint32_t* fence);
public:
    static MemoryManager& GetSingleton();
};

extern char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
}

// The memory context of the calling thread: allocations are tagged with it.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for the lifetime of the scope.
class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

    uint32_t uiPrevious;
};

namespace BSCRC32 {
    void GenerateCRC(uint32_t& arCRC, uint32_t auiData, uint32_t auiSeed);
}

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* apPtr) { apPtr->IncRef(); }
    template <class T>
    static void Release(T* apPtr) { apPtr->DecRef(); }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arRhs) {
        T* p = arRhs.pPtr;
        pPtr = 0;
        if (p) {
            pPtr = p;
            RefManager::Acquire(p);
        }
    }
    ~BSTSmartPointer()
    {
        T* p = pPtr;
        if (p)
            RefManager::Release(p);
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& arRhs)
    {
        T* pNew = arRhs.pPtr;
        if (pPtr != pNew) {
            if (pNew)
                RefManager::Acquire(pNew);
            T* pOld = pPtr;
            pPtr = pNew;
            if (pOld)
                RefManager::Release(pOld);
        }
        return *this;
    }
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }

    T* pPtr;
};

namespace BSScript {

class TypeInfo {
public:
    enum RawType { kNone = 0, kObject = 1, kString = 2, kInt = 3, kFloat = 4, kBool = 5 };

    TypeInfo(RawType aType) : data(0) { rawType = aType; }

    RawType GetRawType() const;

    union {
        RawType rawType;
        uint64_t data;
    };
};

class Variable {
public:
    Variable(const TypeInfo& aType) : varType(aType), uiValue(0) {}
    ~Variable() { Cleanup(); }

    void SetBool(bool abValue)
    {
        if (varType.GetRawType() == TypeInfo::kBool)
            uiValue = abValue ? 1 : 0;
    }

private:
    void Cleanup();

public:
    TypeInfo varType;
    uint64_t uiValue;
};

class IVirtualMachine {
public:
    virtual ~IVirtualMachine();

    void IncRef() { _InterlockedIncrement((long*)&uiRefCount); }
    void DecRef()
    {
        if (_InterlockedDecrement((long*)&uiRefCount) == 0)
            delete this;
    }

    uint32_t uiRefCount;
};

}

class GameVM {
public:
    char pad00[0xb0];
    BSTSmartPointer<BSScript::IVirtualMachine> spVirtualMachine;
};

extern GameVM* BSTSingletonSDMBase_pinstanceS_GameVM;

template <class Key, class Value>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};

template <class Key, class Value>
class BSTScatterTableKernel {
public:
    typedef BSTScatterTableEntry<Key, Value> Entry;

    const Entry* GetAt(const Entry* apTable, unsigned int aHashValue, const Key& aKey) const
    {
        const Entry* result = 0;
        if (apTable) {
            const Entry* entry = &apTable[aHashValue & (uiSize - 1)];
            if (entry && entry->pNext) {
                do {
                    if (entry->key == aKey) {
                        result = entry;
                        break;
                    }
                    entry = entry->pNext;
                } while (entry && entry != pTerminator);
            }
        }
        return result;
    }
    bool ConditionalRemoveAt(Entry* apTable, unsigned int aHashValue, const Key& aKey, AlwaysMatchFunctor& arFunctor);

    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    Entry* pTerminator;
    uint64_t unk18;
    Entry* pTable;
};

template <class Key, class Value>
class BSTScatterTable : public BSTScatterTableKernel<Key, Value> {
public:
    typedef BSTScatterTableKernel<Key, Value> Kernel;

    static unsigned int CalculateHash(const Key& aKey)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, aKey, 0);
        return hash;
    }
    bool GetAt(Key aKey, Value& arValue) const
    {
        unsigned int hash = CalculateHash(aKey);
        const typename Kernel::Entry* entry = Kernel::GetAt(this->pTable, hash, aKey);
        bool found = entry != 0;
        if (found)
            arValue = entry->value;
        return found;
    }
    bool RemoveAt(const Key& aKey)
    {
        unsigned int hash = CalculateHash(aKey);
        AlwaysMatchFunctor functor;
        return this->ConditionalRemoveAt(this->pTable, hash, aKey, functor);
    }
};

struct BSTHashMapHeader {
    uint64_t unk00;
};

template <class Key, class Value>
class BSTHashMap : public BSTHashMapHeader, public BSTScatterTable<Key, Value> {
};



namespace GameScript {

struct SuspendedScript;

void BSTArray_GameScript_SuspendedScript_BSTArrayHeapAllocator_dtor(void* apArray);

namespace SoundMgrInternal {

class WaitingOnSoundScripts {
public:
    ~WaitingOnSoundScripts() { BSTArray_GameScript_SuspendedScript_BSTArrayHeapAllocator_dtor(&kScripts); }
    void operator delete(void* pMemory) { MemoryManager::GetSingleton().Deallocate(pMemory, false); }

    void IncRef() { _InterlockedIncrement((long*)&uiRefCount); }
    void DecRef()
    {
        if (_InterlockedDecrement((long*)&uiRefCount) == 0)
            delete this;
    }

    void ResumeAllScripts(const BSScript::Variable& akResult);

    uint32_t uiRefCount;
    BSTArrayHeapAllocator kScripts;
    BSTArrayBase kScriptsBase;
};

}

class SoundCallbackMgr : public BSTSingletonSDM<SoundCallbackMgr, BSTSingletonSDMOpStaticBuffer> {
public:
    virtual ~SoundCallbackMgr();

private:
    void HandleSoundCompletion(unsigned int auiSoundHandleID, bool abSucceeded);

    BSSpinLock kWaitingOnSoundFinishedLock;
    BSTHashMap<unsigned int, BSTSmartPointer<SoundMgrInternal::WaitingOnSoundScripts> > kWaitingOnSoundFinished;
};

// src: PC_PDB_2019 0x141356380
void SoundCallbackMgr::HandleSoundCompletion(unsigned int auiSoundHandleID, bool abSucceeded)
{
    const unsigned int uiID = auiSoundHandleID;
    BSAutoLock<BSSpinLock> lock(kWaitingOnSoundFinishedLock);
    BSTSmartPointer<SoundMgrInternal::WaitingOnSoundScripts> spscripts;
    if (kWaitingOnSoundFinished.GetAt(uiID, spscripts) && spscripts) {
        MemoryContextScope context(0x12);
        BSTSmartPointer<BSScript::IVirtualMachine> spvm(BSTSingletonSDMBase_pinstanceS_GameVM->spVirtualMachine);
        {
            BSScript::Variable kresult((BSScript::TypeInfo(BSScript::TypeInfo::kBool)));
            kresult.SetBool(abSucceeded);
            spscripts->ResumeAllScripts(kresult);
        }
        kWaitingOnSoundFinished.RemoveAt(auiSoundHandleID);
    }
}

}
}   // namespace ns_GameScript_SoundCallbackMgr_HandleSoundCompletion
