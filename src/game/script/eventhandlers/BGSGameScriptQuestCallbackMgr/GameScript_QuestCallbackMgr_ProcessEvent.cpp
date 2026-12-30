#include "BSSpinLock.h"

#include <intrin.h>

#include "MemoryManager.h"
#include "TESForm.h"
#include "BSScrapArray.h"
#include "BSFixedString.h"
#include <functional>
#include "shared/BSTArrayIteratorBase.h"
#include "types/ScrapHeap.h"
#include "types/BGSBaseAlias.h"
#include "types/TESQuestStageItemDoneEvent.h"
class TESQuest;
namespace BSCRC32 {
void GenerateCRC(unsigned &, unsigned, unsigned) throw();
}

struct HeapObject {
  static void operator delete(void *p) throw() {
    MemoryManager::Instance().Deallocate(p, false);
  }
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T> void DestroyReference(T *p) { delete p; }
namespace BSScript {
class IVirtualMachine;
void DestroyReference(IVirtualMachine *);
} // namespace BSScript
template <class T, class Policy> class BSTSmartPointer {
public:
  T *ptr;
  BSTSmartPointer() throw() : ptr(0) {}
  BSTSmartPointer &operator=(const BSTSmartPointer &rhs) throw() {
    T *p = rhs.ptr;
    if (p != ptr) {
      T *old = ptr;
      ptr = p;
      if (p)
        _InterlockedIncrement(&p->references);
      if (old && !_InterlockedDecrement(&old->references))
        DestroyReference(old);
    }
    return *this;
  }
  BSTSmartPointer(const BSTSmartPointer &other) : ptr(0) { *this = other; }
  ~BSTSmartPointer() throw() {
    T *object = ptr;
    if (object && !_InterlockedDecrement(&object->references))
      DestroyReference(object);
  }
};

extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
  unsigned previous;
  MemoryContext() throw() : previous(etMemContextS) { etMemContextS = 18; }
  ~MemoryContext() throw() { etMemContextS = previous; }
};
extern void BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_dtor(void *);
namespace GameScript {
namespace QuestMgrInternal {
class WaitingOnQuestStartScripts : public HeapObject {
public:
  long references;
  unsigned uiQuestFormID;
  struct WaitingScripts {
    void *data[3];
  } scripts;
  ~WaitingOnQuestStartScripts() { BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_dtor(&scripts); }
  void ResumeAllScripts(TESQuest *, bool, bool);
};
} // namespace QuestMgrInternal
typedef QuestMgrInternal::WaitingOnQuestStartScripts Scripts;
typedef BSTSmartPointer<Scripts, BSTSmartPointerIntrusiveRefCount> ScriptPtr;
struct StageTable {
  struct Entry {
    unsigned key;
    ScriptPtr value;
    Entry *next;
  };
  unsigned policy, capacity, freeCount, freeIndex;
  Entry *sentinel;
  void *allocator;
  Entry *table;
  bool GetAt(const unsigned &key, ScriptPtr &out) {
    unsigned hash;
    BSCRC32::GenerateCRC(hash, key, 0);
    Entry *found = 0;
    if (table) {
      Entry *e = table + (hash & (capacity - 1));
      if (e && e->next)
        do {
          if (e->key == key) {
            found = e;
            break;
          }
          e = e->next;
        } while (e && e != sentinel);
    }
    bool ok = found != 0;
    if (ok)
      out = found->value;
    return ok;
  }
};
struct StageMap {
  void *traits;
  StageTable table;
  bool BSTHashMapBase_Remove_WaitingOnQuestStartScripts(const unsigned &aKey) throw();
};
} // namespace GameScript

enum BSEventNotifyControl { kContinue, kStop };
template <class E> class BSTEventSource;
template <class E> class BSTEventSink {
public:
  virtual ~BSTEventSink() {}
  virtual BSEventNotifyControl ProcessEvent(const E &arEvt,
                                            BSTEventSource<E> *) = 0;
};
struct TESQuestStartStopEvent {
  unsigned uiQuestFormID;
  bool bStarted, bFailed;
};
struct BGSEventProcessedEvent;

namespace GameScript {
class QuestCallbackMgr : public BSTEventSink<TESQuestStageItemDoneEvent>,
                         public BSTEventSink<TESQuestStartStopEvent>,
                         public BSTEventSink<BGSEventProcessedEvent> {
  char singleton[4];
  BSSpinLock kWaitingOnQuestStartLock;
  StageMap kWaitingOnQuestStart;
  BSSpinLock kWaitingOnQuestStageLock;
  StageMap kWaitingOnQuestStage;

public:
  BSEventNotifyControl
  ProcessEvent(const TESQuestStageItemDoneEvent &arEvt,
               BSTEventSource<TESQuestStageItemDoneEvent> *);
  BSEventNotifyControl ProcessEvent(const TESQuestStartStopEvent &,
                                    BSTEventSource<TESQuestStartStopEvent> *);
  BSEventNotifyControl ProcessEvent(const BGSEventProcessedEvent &,
                                    BSTEventSource<BGSEventProcessedEvent> *);
};

} // namespace GameScript
extern void *ScrapHeap_Allocate(ScrapHeap *, uint64_t, uint64_t);
template <class T> class BSTThreadScrapSTLAllocator : public std::allocator<T> {
public:
  template <class U> struct rebind {
    typedef BSTThreadScrapSTLAllocator<U> other;
  };
  BSTThreadScrapSTLAllocator() {}
  template <class U>
  BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U> &) {}
  ~BSTThreadScrapSTLAllocator() {}
  T *allocate(size_t count) {
    return static_cast<T *>(
        ScrapHeap_Allocate(MemoryManager::Instance().GetThreadScrapHeap(),
                      count * sizeof(T), __alignof(T)));
  }
  void deallocate(T *p, size_t) {
    MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(p);
  }
};
template <>
class BSTThreadScrapSTLAllocator<void> : public std::allocator<void> {
public:
  template <class U> struct rebind {
    typedef BSTThreadScrapSTLAllocator<U> other;
  };
};

template <class T> class BSScrapArray;
namespace BSScript {
class Variable;
}

template <class T> struct AliasIterator : BSTArrayIteratorBase {
  T *current;
  AliasIterator(T *value) : current(value) {}

  AliasIterator &operator++() {
    ++current;
    return *this;
  }
  bool operator!=(const AliasIterator &other) const {
    return current != other.current;
  }
  T &operator*() const { return *current; }
};
template <class T> struct AliasArray : BSTArrayHeapAllocator, BSTArrayBase {
  typedef AliasIterator<T> iterator;
  T *entries() const { return static_cast<T *>(data); }
  bool empty() const { return size == 0; }
  iterator begin() const { return empty() ? 0 : entries(); }
  iterator end() const { return empty() ? 0 : entries() + size; }
};

class TESQuest : public TESForm {
public:
  char questData[0x50];
  AliasArray<BGSBaseAlias *> pAliasesA;
};
class IObjectHandlePolicy {
public:
  struct Methods {
    void *preceding[7];
    unsigned __int64 (*GetHandleForObject)(IObjectHandlePolicy *, unsigned,
                                           const void *);
  } *methods;
};
namespace BSScript {
class IVirtualMachine {
public:
  struct VTable {
    void (*Destroy)(IVirtualMachine *, unsigned);
    void *precedingIObjectHandlePolicy[50];
    IObjectHandlePolicy *(*GetObjectHandlePolicy)(IVirtualMachine *);
  } *methods;
  void ReleaseStorage() { methods->Destroy(this, 1); }
  long references;
};
inline void DestroyReference(IVirtualMachine *p) { p->ReleaseStorage(); }
class Object;
class IStackCallbackFunctor {
public:
  virtual ~IStackCallbackFunctor();
  long references;
};
bool ZeroFunctionArguments(BSScrapArray<Variable> &);
} // namespace BSScript
typedef BSTSmartPointer<BSScript::IStackCallbackFunctor,
                        BSTSmartPointerIntrusiveRefCount>
    Callback;
template <class Signature>
class BSTThreadScrapFunction : public std::function<Signature> {
public:
  BSTThreadScrapFunction() {}
  template <class Callable>
  BSTThreadScrapFunction(Callable f)
      : std::function<Signature>(std::allocator_arg,
                                 BSTThreadScrapSTLAllocator<void>(), f) {}
};
typedef BSTThreadScrapFunction<bool(BSScrapArray<BSScript::Variable> &)>
    Arguments;
typedef BSTThreadScrapFunction<bool(
    const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>
        &)>
    Filter;
struct GameVM {
  char vmState[0xb0];
  BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount>
      spVM;
  void SendEventToObjectAndRelated(unsigned __int64, const BSFixedString &,
                                   const Arguments &, const Filter &,
                                   const Callback &) const;
  void UnregisterForAllEvents(unsigned __int64);
};
extern GameVM *BSTSingletonSDMBase_pinstanceS_GameVM;
extern const BSFixedString OnQuestShutdownEventC;
extern TESForm *TESForm_GetFormByNumericID(unsigned);
struct AliasVisitor {
  IObjectHandlePolicy &policy;
  GameVM &vm;
};
extern unsigned BGSGameScriptQuestCallbackMgr_lambda_718d91b1_operator_call(AliasVisitor *, BGSBaseAlias *);

// src: PC_PDB_2019 0x141349f00
BSEventNotifyControl GameScript::QuestCallbackMgr::ProcessEvent(
    const TESQuestStartStopEvent &aEvt,
    BSTEventSource<TESQuestStartStopEvent> *) {
  TESForm *form = TESForm_GetFormByNumericID(aEvt.uiQuestFormID);
  if (form && form->cFormType == 0x50) {
    TESQuest *quest = static_cast<TESQuest *>(form);
    if (!aEvt.bStarted) {
      GameVM *game = BSTSingletonSDMBase_pinstanceS_GameVM;
      BSTSmartPointer<BSScript::IVirtualMachine,
                      BSTSmartPointerIntrusiveRefCount>
          spVM;
      spVM = game->spVM;
      BSScript::IVirtualMachine *vm = spVM.ptr;
      IObjectHandlePolicy *policy = vm->methods->GetObjectHandlePolicy(vm);
      unsigned __int64 handle =
          policy->methods->GetHandleForObject(policy, quest->cFormType, quest);
      {
        Filter filter;
        Arguments arguments(&BSScript::ZeroFunctionArguments);
        game->SendEventToObjectAndRelated(handle, OnQuestShutdownEventC, arguments,
                                          filter, Callback());
      }
      AliasVisitor visitor = {*policy, *game};
      for (auto it = quest->pAliasesA.begin(), end = quest->pAliasesA.end();
           it != end; ++it)
        if (BGSGameScriptQuestCallbackMgr_lambda_718d91b1_operator_call(&visitor, *it) != 1)
          break;
      game->UnregisterForAllEvents(handle);
      for (auto it = quest->pAliasesA.begin(), end = quest->pAliasesA.end();
           it != end; ++it)
        if (*it)
          BSTSingletonSDMBase_pinstanceS_GameVM->UnregisterForAllEvents(
              policy->methods->GetHandleForObject(policy, 160, *it));
    }
    BSAutoLock<BSSpinLock> lock(kWaitingOnQuestStartLock);
    ScriptPtr waiting;
    if (kWaitingOnQuestStart.table.GetAt(aEvt.uiQuestFormID, waiting) &&
        waiting.ptr) {
      MemoryContext context;
      waiting.ptr->ResumeAllScripts(quest, aEvt.bStarted, aEvt.bFailed);
      kWaitingOnQuestStart.BSTHashMapBase_Remove_WaitingOnQuestStartScripts(aEvt.uiQuestFormID);
    }
  }
  return kContinue;
}
