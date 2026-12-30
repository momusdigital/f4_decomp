#include "BSFixedString.h"
#include "MemoryManager.h"
#include <functional>
#include <memory>
#include <new>
#include "TESObjectREFR.h"
#include "BSTEventSource.h"
#include "BSTEventSink.h"
extern void BSFixedString_ctor(BSFixedString *) throw();
extern void BSFixedString_dtor(BSFixedString *) throw();
namespace REFREventCallbacks {
class IEventCallback;
}
struct TerminalMenuItemRunEvent {
  struct Callback {
    REFREventCallbacks::IEventCallback *pObject;
  } spCallback;
  TESObjectREFR &rTargetRef;
  unsigned uiTerminalFormID;
  unsigned short usMenuItemID;
};
enum BSEventNotifyControl { kContinue };
class TESQuest;
extern unsigned short TESQuestStage_usInvalidStageIndexC;
extern BSFixedString OnMenuItemRunEventC;
extern __declspec(thread) unsigned etMemContextS;
enum MEM_CONTEXT { kScript = 18 };
class AutoMemContext {
  MEM_CONTEXT iOldMemContext;

public:
  AutoMemContext(MEM_CONTEXT ctx, bool, const char *, int)
      : iOldMemContext(static_cast<MEM_CONTEXT>(etMemContextS)) {
    etMemContextS = ctx;
  }
  ~AutoMemContext() { etMemContextS = iOldMemContext; }
};
class ScrapHeap;
extern void *ScrapHeap_Allocate(ScrapHeap *, size_t, size_t);
struct FunctionMethods;
struct FunctionBody {
  FunctionMethods *methods;
};
struct FunctionMethods {
  void *callMethods[4];
  void (*Delete)(FunctionBody *, bool);
};
extern FunctionMethods std_Func_impl_vftable_lambda_099db766, std_Func_impl_vftable_lambda_44d85ecd;
class GameVM;
namespace GameScript {
class FragmentEventHandler;
}
namespace BSScript {
class Variable;
}
template <class T> class BSScrapArray;
typedef BSScrapArray<BSScript::Variable> EventArray;
struct Captures {

  const TerminalMenuItemRunEvent *evt;
  GameScript::FragmentEventHandler *handler;
};
template <class T> class BSTThreadScrapSTLAllocator : public std::allocator<T> {
public:
  template <class U> struct rebind {
    typedef BSTThreadScrapSTLAllocator<U> other;
  };
  BSTThreadScrapSTLAllocator() {}
  template <class U>
  BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U> &) {}
  ~BSTThreadScrapSTLAllocator() {}
  T *allocate(size_t n) {
    return static_cast<T *>(ScrapHeap_Allocate(
        MemoryManager::Instance().GetThreadScrapHeap(), n * sizeof(T), 8));
  }
  void deallocate(T *, size_t);
};
template <>
class BSTThreadScrapSTLAllocator<void> : public std::allocator<void> {
public:
  template <class U> struct rebind {
    typedef BSTThreadScrapSTLAllocator<U> other;
  };
  BSTThreadScrapSTLAllocator() {}
  template <class U>
  BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U> &) {}
  ~BSTThreadScrapSTLAllocator() {}
};
struct EventArguments;
struct QuestSetter;
static inline FunctionMethods *tableOf(const EventArguments &) {
  return &std_Func_impl_vftable_lambda_099db766;
}
static inline FunctionMethods *tableOf(const Captures &) {
  return &std_Func_impl_vftable_lambda_44d85ecd;
}
template <class F> struct BoundFunction {
  union {
    void *storage[3];
    char bytes[24];
    long double alignment;
  } space;
  FunctionBody *impl;
  BoundFunction() : impl(0) {}
  void set(FunctionBody *v) { impl = v; }
  template <class Fn, class Alloc> struct Implementation {
    FunctionMethods *methods;
    struct Callable {
      Fn value;
      Callable(Fn &f) : value(f) {}
    } closure;
    Alloc allocator;
    Implementation(Fn &fn) : methods(tableOf(fn)), closure(fn) {}
    Implementation(Fn &fn, const Alloc &alloc)
        : methods(tableOf(fn)), closure(fn), allocator(alloc) {}
  };
  template <class Fn, class A> void reset(Fn &fn, A alloc) {
    typedef Implementation<Fn, A> Stored;
    Stored *p;
    if (sizeof(Stored) <= sizeof(space))
      p = ::new (&space) Stored(fn);
    else {
      typename A::template rebind<Stored>::other rebound(alloc);
      void *mem = rebound.allocate(1);
      p = ::new (mem) Stored(fn, rebound);
    }
    set(reinterpret_cast<FunctionBody *>(p));
  }
  template <class Fn, class A>
  BoundFunction(std::allocator_arg_t, const A &alloc, Fn fn) {
    reset(fn, alloc);
  }
  ~BoundFunction() {
    if (impl) {
      impl->methods->Delete(impl, static_cast<void *>(impl) != &space);
      impl = 0;
    }
  }
};
template <class F> struct BSTThreadScrapFunction {
  BoundFunction<F> Functor;
  BSTThreadScrapFunction() {}
  template <class Fn>
  BSTThreadScrapFunction(const Fn &fn)
      : Functor(std::allocator_arg, BSTThreadScrapSTLAllocator<void>(), fn) {}
};
typedef BSTThreadScrapFunction<bool(EventArray &)> EventFunction;
typedef BSTThreadScrapFunction<void(BSFixedString &)> SetterFunction;
struct EventArguments {
  const Captures *info, *fragment;
  EventArguments(const Captures &i, const Captures &f)
      : info(&i), fragment(&f) {}
};
extern void GameVM_DispatchFragment(GameVM *, unsigned, const BSFixedString &,
                          const BSFixedString &, const EventFunction &,
                          const BSFixedString &, const EventFunction &,
                          const TESQuest *, unsigned short,
                          const TerminalMenuItemRunEvent::Callback &,
                          const SetterFunction &);
struct TESPerkEntryRunEvent;
struct TESPackageEvent;
struct TESSceneActionEvent;
struct TESQuestStageEvent;
struct TESSceneEvent;
struct TESScenePhaseEvent;
struct TESTopicInfoEvent;
namespace GameScript {
class HandlePolicy;
class FragmentSystem {
public:
  bool GetTerminalMenuItemFragment(unsigned, unsigned, BSFixedString &,
                                   BSFixedString &) const;
};
class FragmentEventHandler : public BSTEventSink<TerminalMenuItemRunEvent>,
                             public BSTEventSink<TESPackageEvent>,
                             public BSTEventSink<TESPerkEntryRunEvent>,
                             public BSTEventSink<TESQuestStageEvent>,
                             public BSTEventSink<TESSceneActionEvent>,
                             public BSTEventSink<TESSceneEvent>,
                             public BSTEventSink<TESScenePhaseEvent>,
                             public BSTEventSink<TESTopicInfoEvent> {
  char singleton;
  GameVM &rGameVM;
  FragmentSystem &rFragmentSystem;
  HandlePolicy &rHandlePolicy;
  void *spVM;

public:
  virtual BSEventNotifyControl
  ProcessEvent(const TerminalMenuItemRunEvent &,
               BSTEventSource<TerminalMenuItemRunEvent> *) throw();
};
// src: PC_PDB_2019 0x141307950
BSEventNotifyControl FragmentEventHandler::ProcessEvent(
    const TerminalMenuItemRunEvent &aEvt,
    BSTEventSource<TerminalMenuItemRunEvent> *) throw() {
  AutoMemContext current(kScript, true, 0, 0);
  BSFixedString objName, funcName;
  BSFixedString_ctor(&objName);
  BSFixedString_ctor(&funcName);
  rFragmentSystem.GetTerminalMenuItemFragment(
      aEvt.uiTerminalFormID, aEvt.usMenuItemID, objName, funcName);
  {
    Captures fragmentArgs = {&aEvt, this}, infoArgs = {&aEvt, this};
    SetterFunction setter;
    EventFunction eventArgs((EventArguments(infoArgs, fragmentArgs)));
    EventFunction args(fragmentArgs);
    GameVM_DispatchFragment(&rGameVM, aEvt.uiTerminalFormID, objName, funcName, args,
                  OnMenuItemRunEventC, eventArgs, 0, TESQuestStage_usInvalidStageIndexC, aEvt.spCallback,
                  setter);
  }
  BSFixedString_dtor(&funcName);
  BSFixedString_dtor(&objName);
  return kContinue;
}
} // namespace GameScript
