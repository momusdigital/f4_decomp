// src/f4staging/f4blk_141370000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Actor.h"
#include "BSFixedString.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <functional>
#include "BSSpinLock.h"
#include <new>

// @f4 0x141375060
namespace f4m_141375060 {
namespace BSScript {
class Object;
class Variable;
class IStackCallbackFunctor {
public:
  virtual ~IStackCallbackFunctor() throw();
  virtual void operator()(BSScript::Variable);
  virtual bool CanSave() const;
  virtual void BeginMultiDispatch();
  virtual void EndMultiDispatch();
  long refCount;
};
} // namespace BSScript
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <class T> class BSScrapArray;
template <class F> class BSTThreadScrapFunction;
typedef BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>
    ScriptObject;
typedef BSTThreadScrapFunction<bool(BSScrapArray<BSScript::Variable> &)>
    EventArgs;
typedef BSTThreadScrapFunction<bool(const ScriptObject &)> EventFilter;
template <>
class BSTSmartPointer<BSScript::IStackCallbackFunctor,
                      BSTSmartPointerIntrusiveRefCount> {
public:
  BSScript::IStackCallbackFunctor *pPtr;
  BSTSmartPointer(const BSTSmartPointer &rhs) : pPtr(rhs.pPtr) {
    if (pPtr)
      _InterlockedIncrement(&pPtr->refCount);
  }
  ~BSTSmartPointer() {
    BSScript::IStackCallbackFunctor *callback = pPtr;
    if (callback && !_InterlockedDecrement(&callback->refCount))
      delete callback;
  }
};
typedef BSTSmartPointer<BSScript::IStackCallbackFunctor,
                        BSTSmartPointerIntrusiveRefCount>
    CallbackPtr;
class HandlePolicy {
public:
  struct Methods {
    void *handleQueries[12];
    TESObjectREFR *(*GetObjectForHandle)(HandlePolicy *, unsigned, uint64_t);
  } *methods;
  TESObjectREFR *resolve(uint64_t handle) {
    return methods->GetObjectForHandle(this, 64, handle);
  }
};
namespace BSScript {
class IVirtualMachine {
public:
  struct Methods {
    void *scriptOperations[51];
    HandlePolicy *(*GetObjectHandlePolicy)(IVirtualMachine *);
  } *methods;
  HandlePolicy *policy() { return methods->GetObjectHandlePolicy(this); }
};
} // namespace BSScript
extern bool FUN_1403f7930(const TESObjectREFR *) throw();
extern void FUN_141b41d70(BSFixedString *, const BSFixedString &) throw();
extern void FUN_141b41e60(BSFixedString *) throw();
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryContext {
  unsigned previous;
  MemoryContext() : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = 18; }
  ~MemoryContext() { DAT_146a8c9c0 = previous; }
};
struct EventName : BSFixedString {
  EventName(const BSFixedString &name) { FUN_141b41d70(this, name); }
  ~EventName() { FUN_141b41e60(this); }
};
class BGSRefAlias;
class IAliasFunctor {
public:
  virtual int operator()(const BGSRefAlias &) = 0;
};
extern void FUN_1403f7960(TESObjectREFR *, IAliasFunctor *) throw();
namespace {
class EventRelayFunctor : public IAliasFunctor {
public:
  virtual int operator()(const BGSRefAlias &);
  EventName name;
  const EventArgs &args;
  TESObjectREFR *source;
  BSScript::IVirtualMachine *vm;
  const EventFilter &filter;
  CallbackPtr callback;
  EventRelayFunctor(const BSFixedString &n, const EventArgs &a,
                    TESObjectREFR *s, BSScript::IVirtualMachine *v,
                    const EventFilter &f, const CallbackPtr &c)
      : name(n), args(a), source(s), vm(v), filter(f), callback(c) {}
};
class EffectEventRelayFunctor {
public:
  EventName name;
  const EventArgs &args;
  BSScript::IVirtualMachine *vm;
  const EventFilter &filter;
  CallbackPtr callback;
  EffectEventRelayFunctor(const BSFixedString &n, const EventArgs &a,
                          BSScript::IVirtualMachine *v, const EventFilter &f,
                          const CallbackPtr &c)
      : name(n), args(a), vm(v), filter(f), callback(c) {}
};
} // namespace
struct ActiveEffectList {
  BSTArray<BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>,
           BSTArrayHeapAllocator>
      entries;
  unsigned char iterating;
};
// The magic target returns its active effect list through this interface.
struct EffectAccess {
  struct Methods {
    void *targetOperations[7];
    ActiveEffectList *(*GetActiveEffectList)(EffectAccess *);
  } *methods;
  ActiveEffectList *effects() { return methods->GetActiveEffectList(this); }
};
extern int FUN_141379e90(ActiveEffectList *, EffectEventRelayFunctor &) throw();
class GameVM {
public:
  char eventSources[176];
  BSScript::IVirtualMachine *pImpl;
  void SendEventToRelated(uint64_t, const BSFixedString &, const EventArgs &,
                          const EventFilter &, const CallbackPtr &) const
      throw();
};
// src: PC_PDB_2019 0x141375060
void GameVM::SendEventToRelated(uint64_t ahObject,
                                const BSFixedString &asEventName,
                                const EventArgs &aArgs,
                                const EventFilter &aFilter,
                                const CallbackPtr &apCallback) const throw() {
  if (apCallback.pPtr)
    apCallback.pPtr->BeginMultiDispatch();
  TESObjectREFR *ref = pImpl->policy()->resolve(ahObject);
  if (ref) {
    if (FUN_1403f7930(ref)) {
      MemoryContext context;
      EventRelayFunctor functor(asEventName, aArgs, ref, pImpl, aFilter,
                                apCallback);
      FUN_1403f7960(ref, &functor);
    }
    Actor *actor = ref->cFormType == 65 ? static_cast<Actor *>(ref) : 0;
    if (actor) {
      EffectEventRelayFunctor functor(asEventName, aArgs, pImpl, aFilter,
                                      apCallback);
      EffectAccess *target =
          reinterpret_cast<EffectAccess *>(static_cast<MagicTarget *>(actor));
      ActiveEffectList *effects = target->effects();
      if (effects) {
        ++effects->iterating;
        FUN_141379e90(effects, functor);
        --effects->iterating;
      }
    }
  }
  if (apCallback.pPtr)
    apCallback.pPtr->EndMultiDispatch();
}
}   // namespace f4m_141375060

// @f4 0x141375610
#pragma push_macro("BS_NOVTABLE")
namespace f4m_141375610 {
// the engine's interfaces have no vftable of their own
#define BS_NOVTABLE __declspec(novtable)

class ScrapHeap
{
public:
    void* Allocate(uint64_t auiSize, uint64_t auiAlignment);
};

template <class T>
class BSTThreadScrapSTLAllocator
{
public:
    typedef T value_type;
    typedef T* pointer;
    typedef const T* const_pointer;
    typedef T& reference;
    typedef const T& const_reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;
    template <class U> struct rebind { typedef BSTThreadScrapSTLAllocator<U> other; };

    BSTThreadScrapSTLAllocator() {}
    template <class U> BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U>&) {}
    ~BSTThreadScrapSTLAllocator() {}

    pointer allocate(size_type n) { return (pointer)MemoryManager::Instance().GetThreadScrapHeap()->Allocate(n * sizeof(T), 8); }
    void deallocate(pointer p, size_type n);
    template <class U> void destroy(U* p) { p->~U(); }
    size_type max_size() const { return (size_t)-1 / sizeof(T); }
};

template <>
class BSTThreadScrapSTLAllocator<void>
{
public:
    typedef void value_type;
    typedef void* pointer;
    typedef const void* const_pointer;
    template <class U> struct rebind { typedef BSTThreadScrapSTLAllocator<U> other; };

    BSTThreadScrapSTLAllocator() {}
    template <class U> BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U>&) {}
};

template <class F>
class BSTThreadScrapFunction : public std::function<F>
{
public:
    BSTThreadScrapFunction() {}
    template <class T>
    BSTThreadScrapFunction(T&& aFunctor) : std::function<F>(std::forward<T>(aFunctor), BSTThreadScrapSTLAllocator<void>())
    {
    }
};

template <class T>
class BSScrapArray;

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Acquire(T* apObject) { apObject->IncRef(); }
    template <class T>
    static void Release(T* apObject)
    {
        if (apObject->DecRef() == 0)
            delete apObject;
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    T* operator->() const { return pObject; }

    BSTSmartPointer& operator=(T* apObject)
    {
        BSTSmartPointer kTemp(apObject);
        if (pObject != kTemp.pObject)
        {
            T* pTemp = pObject;
            pObject = kTemp.pObject;
            kTemp.pObject = pTemp;
        }
        return *this;
    }

    BSTSmartPointer(const BSTSmartPointer& arRhs) : pObject(arRhs.pObject)
    {
        if (arRhs.pObject)
            RefManager::Acquire(arRhs.pObject);
    }
    BSTSmartPointer(T* apObject) : pObject(apObject)
    {
        if (pObject)
            RefManager::Acquire(pObject);
    }
    ~BSTSmartPointer()
    {
        T* p = pObject;
        if (p)
            RefManager::Release(p);
    }

    T* pObject;
};

// an intrusive reference count
class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : uiRefCount(0) {}

    uint32_t IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    uint32_t DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    uint32_t uiRefCount;    // +0x00
};

namespace BSScript
{
    class Variable;

    // the callback of a stack: interface
    class BS_NOVTABLE IStackCallbackFunctor : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IStackCallbackFunctor();

        static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
        static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }
    };

    class TypeInfo
    {
    public:
        enum RawType
        {
            kNone = 0
        };

        TypeInfo() : uiData(0) { SetRawType(kNone); }
        void SetRawType(RawType aeType) { *reinterpret_cast<uint32_t*>(&uiData) = aeType; }

        uint64_t uiData;
    };

    class Variable
    {
    public:
        Variable() : uiValue(0) {}

        TypeInfo kType;     // +0x00
        uint64_t uiValue;   // +0x08
    };

    namespace ErrorLogger
    {
        enum Severity
        {
            kInfo = 0,
            kWarning = 1,
            kError = 2,
            kFatal = 3
        };
    }

    // an error message built only when it is shown
    class ICachedErrorMessage
    {
    public:
        ICachedErrorMessage();
        virtual ~ICachedErrorMessage();
        virtual void GetErrorMsg(BSFixedString& arMessage) const = 0;
    };

    class IVirtualMachine : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IVirtualMachine();
        virtual void Unk01();
        virtual void Unk02();
        virtual void Unk03();
        virtual void Unk04();
        virtual void Unk05();
        virtual void Unk06();
        virtual void Unk07();
        virtual void Unk08();
        virtual void Unk09();
        virtual void Unk0A();
        virtual void Unk0B();
        virtual void Unk0C();
        virtual void Unk0D();
        virtual void Unk0E();
        virtual void Unk0F();
        virtual void Unk10();
        virtual void Unk11();
        virtual void Unk12();
        virtual void Unk13();
        virtual void Unk14();
        virtual void Unk15();
        virtual void Unk16();
        virtual void Unk17();
        virtual void Unk18();
        virtual void Unk19();
        virtual void Unk1A();
        virtual void Unk1B();
        virtual void Unk1C();
        virtual void Unk1D();
        virtual void Unk1E();
        virtual void Unk1F();
        virtual void Unk20();
        virtual void Unk21();
        virtual void Unk22();
        virtual void Unk23();
        virtual void Unk24();
        virtual void Unk25();
        virtual void Unk26();
        virtual void Unk27();
        virtual void Unk28();
        virtual void Unk29();
        virtual void Unk2A();
        virtual void Unk2B();
        virtual bool DispatchStaticCall(const BSFixedString& arClassName, const BSFixedString& arFunctionName, const BSTThreadScrapFunction<bool(BSScrapArray<Variable>&)>& arArgs, const BSTSmartPointer<IStackCallbackFunctor>& arCallback);    // 0x2c
        virtual void Unk2D();
        virtual void Unk2E();
        virtual void Unk2F();
        virtual void Unk30();
        virtual void Unk31();
        virtual void Unk32();
        virtual void Unk33();
        virtual void Unk34();
        virtual void Unk35();
        virtual void Unk36();
        virtual void Unk37();
        virtual void Unk38();
        virtual void Unk39();
        virtual void Unk3A();
        virtual void Unk3B();
        virtual void PostError(const ICachedErrorMessage& arMessage, uint32_t auiStackID, ErrorLogger::Severity aeSeverity);    // 0x3c
    };
}

// a spin lock as the callback adapters build it
struct CallbackLock
{
    CallbackLock() : uiOwningThread(0), uiLockCount(0) {}

    uint32_t uiOwningThread;
    volatile uint32_t uiLockCount;
};


namespace REFREventCallbacks
{
    // a reference's event callback
    class IEventCallback : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IEventCallback();
    };
}

class TESQuest;

// the per-thread memory context id
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// sets the thread's memory context for a scope
struct MemoryContextScope
{
    explicit MemoryContextScope(uint32_t auiContext) : uiSaved(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiSaved; }

    uint32_t uiSaved;
};

namespace
{
    // BaseCallbackAdapter: keeps the call's result
    class BaseCallbackAdapter : public BSScript::IStackCallbackFunctor
    {
    public:
        BaseCallbackAdapter() : uiState(0) {}
        virtual ~BaseCallbackAdapter();

        CallbackLock kLock;                 // +0x10
        uint32_t uiState;                   // +0x18
        BSScript::Variable kResult;         // +0x20
    };

    // EventCallbackAdapter: hands the result to a reference's event callback
    class EventCallbackAdapter : public BaseCallbackAdapter
    {
    public:
        explicit EventCallbackAdapter(const BSTSmartPointer<REFREventCallbacks::IEventCallback>& arspCallback) : spCallback(arspCallback) {}
        virtual ~EventCallbackAdapter();

        BSTSmartPointer<REFREventCallbacks::IEventCallback> spCallback;    // +0x30
    };
}

class GameVM
{
public:
    void SetQuestStage(const TESQuest* apQuest, uint16_t aStageToSet, const BSTSmartPointer<REFREventCallbacks::IEventCallback>& aspCallback, const BSTThreadScrapFunction<void(BSFixedString&)>& aLogFunctor);

private:
    void SetQuestStageImpl(const TESQuest* apQuest, uint16_t aStageToSet, BSTSmartPointer<BSScript::IStackCallbackFunctor>& aspCallback, const BSTThreadScrapFunction<void(BSFixedString&)>& aLogFunctor);
};

// src: PC_PDB_2019 0x141375610
void GameVM::SetQuestStage(const TESQuest* apQuest, uint16_t aStageToSet, const BSTSmartPointer<REFREventCallbacks::IEventCallback>& aspCallback, const BSTThreadScrapFunction<void(BSFixedString&)>& aLogFunctor) throw()
{
    MemoryContextScope kContext(0x12);
    BSTSmartPointer<BSScript::IStackCallbackFunctor> spStackCallback;
    if (aspCallback.pObject)
        spStackCallback = new EventCallbackAdapter(aspCallback);
    SetQuestStageImpl(apQuest, aStageToSet, spStackCallback, aLogFunctor);
}
}   // namespace f4m_141375610
#pragma pop_macro("BS_NOVTABLE")

// @f4 0x141375790
#pragma push_macro("BS_NOVTABLE")
namespace f4m_141375790 {
// the engine's interfaces have no vftable of their own
#define BS_NOVTABLE __declspec(novtable)

class ScrapHeap
{
public:
    void* Allocate(uint64_t auiSize, uint64_t auiAlignment);
};

class BSFixedString;

template <class T>
class BSTThreadScrapSTLAllocator
{
public:
    typedef T value_type;
    typedef T* pointer;
    typedef const T* const_pointer;
    typedef T& reference;
    typedef const T& const_reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;
    template <class U> struct rebind { typedef BSTThreadScrapSTLAllocator<U> other; };

    BSTThreadScrapSTLAllocator() {}
    template <class U> BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U>&) {}
    ~BSTThreadScrapSTLAllocator() {}

    pointer allocate(size_type n) { return (pointer)MemoryManager::Instance().GetThreadScrapHeap()->Allocate(n * sizeof(T), 8); }
    void deallocate(pointer p, size_type n);
    template <class U> void destroy(U* p) { p->~U(); }
    size_type max_size() const { return (size_t)-1 / sizeof(T); }
};

template <>
class BSTThreadScrapSTLAllocator<void>
{
public:
    typedef void value_type;
    typedef void* pointer;
    typedef const void* const_pointer;
    template <class U> struct rebind { typedef BSTThreadScrapSTLAllocator<U> other; };

    BSTThreadScrapSTLAllocator() {}
    template <class U> BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U>&) {}
};

template <class F>
class BSTThreadScrapFunction : public std::function<F>
{
public:
    BSTThreadScrapFunction() {}
    template <class T>
    BSTThreadScrapFunction(T&& aFunctor) : std::function<F>(std::forward<T>(aFunctor), BSTThreadScrapSTLAllocator<void>())
    {
    }
};

template <class T>
class BSScrapArray;

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    void* pData;
};

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Acquire(T* apObject) { apObject->IncRef(); }
    template <class T>
    static void Release(T* apObject)
    {
        if (apObject->DecRef() == 0)
            delete apObject;
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    T* operator->() const { return pObject; }

    BSTSmartPointer(const BSTSmartPointer& arRhs) : pObject(arRhs.pObject)
    {
        if (arRhs.pObject)
            RefManager::Acquire(arRhs.pObject);
    }
    BSTSmartPointer(T* apObject) : pObject(apObject)
    {
        if (pObject)
            RefManager::Acquire(pObject);
    }
    ~BSTSmartPointer()
    {
        T* p = pObject;
        if (p)
            RefManager::Release(p);
    }

    T* pObject;
};

// an intrusive reference count
class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : uiRefCount(0) {}

    uint32_t IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    uint32_t DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    uint32_t uiRefCount;    // +0x00
};

namespace BSScript
{
    class Variable;

    // the callback of a stack: interface
    class BS_NOVTABLE IStackCallbackFunctor : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IStackCallbackFunctor();

        static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
        static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }
    };

    class TypeInfo
    {
    public:
        enum RawType
        {
            kNone = 0
        };

        TypeInfo() : uiData(0) { SetRawType(kNone); }
        void SetRawType(RawType aeType) { *reinterpret_cast<uint32_t*>(&uiData) = aeType; }

        uint64_t uiData;
    };

    class Variable
    {
    public:
        Variable() : uiValue(0) {}

        TypeInfo kType;     // +0x00
        uint64_t uiValue;   // +0x08
    };

    namespace ErrorLogger
    {
        enum Severity
        {
            kInfo = 0,
            kWarning = 1,
            kError = 2,
            kFatal = 3
        };
    }

    // an error message built only when it is shown
    class ICachedErrorMessage
    {
    public:
        ICachedErrorMessage();
        virtual ~ICachedErrorMessage();
        virtual void GetErrorMsg(BSFixedString& arMessage) const = 0;
    };

    class IVirtualMachine : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IVirtualMachine();
        virtual void Unk01();
        virtual void Unk02();
        virtual void Unk03();
        virtual void Unk04();
        virtual void Unk05();
        virtual void Unk06();
        virtual void Unk07();
        virtual void Unk08();
        virtual void Unk09();
        virtual void Unk0A();
        virtual void Unk0B();
        virtual void Unk0C();
        virtual void Unk0D();
        virtual void Unk0E();
        virtual void Unk0F();
        virtual void Unk10();
        virtual void Unk11();
        virtual void Unk12();
        virtual void Unk13();
        virtual void Unk14();
        virtual void Unk15();
        virtual void Unk16();
        virtual void Unk17();
        virtual void Unk18();
        virtual void Unk19();
        virtual void Unk1A();
        virtual void Unk1B();
        virtual void Unk1C();
        virtual void Unk1D();
        virtual void Unk1E();
        virtual void Unk1F();
        virtual void Unk20();
        virtual void Unk21();
        virtual void Unk22();
        virtual void Unk23();
        virtual void Unk24();
        virtual void Unk25();
        virtual void Unk26();
        virtual void Unk27();
        virtual void Unk28();
        virtual void Unk29();
        virtual void Unk2A();
        virtual void Unk2B();
        virtual bool DispatchStaticCall(const BSFixedString& arClassName, const BSFixedString& arFunctionName, const BSTThreadScrapFunction<bool(BSScrapArray<Variable>&)>& arArgs, const BSTSmartPointer<IStackCallbackFunctor>& arCallback);    // 0x2c
        virtual void Unk2D();
        virtual void Unk2E();
        virtual void Unk2F();
        virtual void Unk30();
        virtual void Unk31();
        virtual void Unk32();
        virtual void Unk33();
        virtual void Unk34();
        virtual void Unk35();
        virtual void Unk36();
        virtual void Unk37();
        virtual void Unk38();
        virtual void Unk39();
        virtual void Unk3A();
        virtual void Unk3B();
        virtual void PostError(const ICachedErrorMessage& arMessage, uint32_t auiStackID, ErrorLogger::Severity aeSeverity);    // 0x3c
    };
}

// a spin lock as the callback adapters build it
struct CallbackLock
{
    CallbackLock() : uiOwningThread(0), uiLockCount(0) {}

    uint32_t uiOwningThread;
    volatile uint32_t uiLockCount;
};

// vftable of the CachedErrorMessageImpl holding the error lambda
extern const void* const DAT_142d93410[];

namespace
{
    // BaseCallbackAdapter: keeps the call's result
    class BaseCallbackAdapter : public BSScript::IStackCallbackFunctor
    {
    public:
        BaseCallbackAdapter() : uiState(0) {}
        virtual ~BaseCallbackAdapter();

        CallbackLock kLock;                 // +0x10
        uint32_t uiState;                   // +0x18
        BSScript::Variable kResult;         // +0x20
    };

    // LatentCallback: returns the result to the latent stack
    class LatentCallback : public BaseCallbackAdapter
    {
    public:
        LatentCallback(const BSTSmartPointer<BSScript::IVirtualMachine>& arpVM, uint32_t auiStackID) : pVM(arpVM), uiStackID(auiStackID), bLatent(true) {}
        virtual ~LatentCallback();

        BSTSmartPointer<BSScript::IVirtualMachine> pVM;    // +0x30
        uint32_t uiStackID;                                 // +0x38
        bool bLatent;                                       // +0x3c
    };
}

// the error message lambda: captures the script and function names
struct CallGlobalErrorLambda
{
    CallGlobalErrorLambda(const BSFixedString& arScriptName, const BSFixedString& arFuncName) : rScriptName(arScriptName), rFuncName(arFuncName) {}

    const BSFixedString& rScriptName;
    const BSFixedString& rFuncName;
};

namespace BSScript
{
    namespace Internal
    {
        // the ICachedErrorMessage whose vftable is set by hand
        class __declspec(novtable) CachedErrorMessageBase : public ICachedErrorMessage
        {
        protected:
            explicit CachedErrorMessageBase(const void* const* apVftable) { *(const void* const**)this = apVftable; }
        };

        // CachedErrorMessageImpl<lambda>: builds the message with the lambda
        class __declspec(novtable) CallGlobalErrorMessage : public CachedErrorMessageBase
        {
        public:
            explicit CallGlobalErrorMessage(const CallGlobalErrorLambda& arFunctor) : CachedErrorMessageBase(DAT_142d93410), rFunctor(arFunctor) {}

            virtual void GetErrorMsg(BSFixedString& arMessage) const;

            const CallGlobalErrorLambda& rFunctor;    // +0x08
            BSFixedString sMessage;                   // +0x10
        };
    }
}

class GameVM
{
public:
    void CallGlobalFunctionLatent(const BSFixedString& aScriptName, const BSFixedString& aFuncName, const BSTThreadScrapFunction<bool(BSScrapArray<BSScript::Variable>&)>& aArgs, uint32_t auiStackID);

    uint64_t uiUnk00;    // +0x00
    uint64_t uiUnk08;    // +0x08
    uint64_t uiUnk10;    // +0x10
    uint64_t uiUnk18;    // +0x18
    uint64_t uiUnk20;    // +0x20
    uint64_t uiUnk28;    // +0x28
    uint64_t uiUnk30;    // +0x30
    uint64_t uiUnk38;    // +0x38
    uint64_t uiUnk40;    // +0x40
    uint64_t uiUnk48;    // +0x48
    uint64_t uiUnk50;    // +0x50
    uint64_t uiUnk58;    // +0x58
    uint64_t uiUnk60;    // +0x60
    uint64_t uiUnk68;    // +0x68
    uint64_t uiUnk70;    // +0x70
    uint64_t uiUnk78;    // +0x78
    uint64_t uiUnk80;    // +0x80
    uint64_t uiUnk88;    // +0x88
    uint64_t uiUnk90;    // +0x90
    uint64_t uiUnk98;    // +0x98
    uint64_t uiUnkA0;    // +0xa0
    uint64_t uiUnkA8;    // +0xa8
    BSTSmartPointer<BSScript::IVirtualMachine> pImpl;    // +0xb0
};

// src: PC_PDB_2019 0x141375790
void GameVM::CallGlobalFunctionLatent(const BSFixedString& aScriptName, const BSFixedString& aFuncName, const BSTThreadScrapFunction<bool(BSScrapArray<BSScript::Variable>&)>& aArgs, uint32_t auiStackID) throw()
{
    if (!pImpl->DispatchStaticCall(aScriptName, aFuncName, aArgs, BSTSmartPointer<BSScript::IStackCallbackFunctor>(new LatentCallback(pImpl, auiStackID))))
        pImpl->PostError(BSScript::Internal::CallGlobalErrorMessage(CallGlobalErrorLambda(aScriptName, aFuncName)), auiStackID, BSScript::ErrorLogger::kError);
}
}   // namespace f4m_141375790
#pragma pop_macro("BS_NOVTABLE")

// @f4 0x141375930
#pragma push_macro("BS_NOVTABLE")
namespace f4m_141375930 {
// the engine's interfaces have no vftable of their own
#define BS_NOVTABLE __declspec(novtable)

class ScrapHeap
{
public:
    void* Allocate(uint64_t auiSize, uint64_t auiAlignment);
};

class BSFixedString;

template <class T>
class BSTThreadScrapSTLAllocator
{
public:
    typedef T value_type;
    typedef T* pointer;
    typedef const T* const_pointer;
    typedef T& reference;
    typedef const T& const_reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;
    template <class U> struct rebind { typedef BSTThreadScrapSTLAllocator<U> other; };

    BSTThreadScrapSTLAllocator() {}
    template <class U> BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U>&) {}
    ~BSTThreadScrapSTLAllocator() {}

    pointer allocate(size_type n) { return (pointer)MemoryManager::Instance().GetThreadScrapHeap()->Allocate(n * sizeof(T), 8); }
    void deallocate(pointer p, size_type n);
    template <class U> void destroy(U* p) { p->~U(); }
    size_type max_size() const { return (size_t)-1 / sizeof(T); }
};

template <>
class BSTThreadScrapSTLAllocator<void>
{
public:
    typedef void value_type;
    typedef void* pointer;
    typedef const void* const_pointer;
    template <class U> struct rebind { typedef BSTThreadScrapSTLAllocator<U> other; };

    BSTThreadScrapSTLAllocator() {}
    template <class U> BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U>&) {}
};

template <class F>
class BSTThreadScrapFunction : public std::function<F>
{
public:
    BSTThreadScrapFunction() {}
    template <class T>
    BSTThreadScrapFunction(T&& aFunctor) : std::function<F>(std::forward<T>(aFunctor), BSTThreadScrapSTLAllocator<void>())
    {
    }
};

template <class T>
class BSScrapArray;

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    void* pData;
};

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Acquire(T* apObject) { apObject->IncRef(); }
    template <class T>
    static void Release(T* apObject)
    {
        if (apObject->DecRef() == 0)
            delete apObject;
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    T* operator->() const { return pObject; }

    BSTSmartPointer(const BSTSmartPointer& arRhs) : pObject(arRhs.pObject)
    {
        if (arRhs.pObject)
            RefManager::Acquire(arRhs.pObject);
    }
    BSTSmartPointer(T* apObject) : pObject(apObject)
    {
        if (pObject)
            RefManager::Acquire(pObject);
    }
    ~BSTSmartPointer()
    {
        T* p = pObject;
        if (p)
            RefManager::Release(p);
    }

    T* pObject;
};

// an intrusive reference count
class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : uiRefCount(0) {}

    uint32_t IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    uint32_t DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    uint32_t uiRefCount;    // +0x00
};

namespace BSScript
{
    class Object;
    class Variable;

    // the callback of a stack: interface
    class BS_NOVTABLE IStackCallbackFunctor : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IStackCallbackFunctor();

        static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
        static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }
    };

    class TypeInfo
    {
    public:
        enum RawType
        {
            kNone = 0
        };

        TypeInfo() : uiData(0) { SetRawType(kNone); }
        void SetRawType(RawType aeType) { *reinterpret_cast<uint32_t*>(&uiData) = aeType; }

        uint64_t uiData;
    };

    class Variable
    {
    public:
        Variable() : uiValue(0) {}

        TypeInfo kType;     // +0x00
        uint64_t uiValue;   // +0x08
    };

    namespace ErrorLogger
    {
        enum Severity
        {
            kInfo = 0,
            kWarning = 1,
            kError = 2,
            kFatal = 3
        };
    }

    // an error message built only when it is shown
    class ICachedErrorMessage
    {
    public:
        ICachedErrorMessage();
        virtual ~ICachedErrorMessage();
        virtual void GetErrorMsg(BSFixedString& arMessage) const = 0;
    };

    class IVirtualMachine : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IVirtualMachine();
        virtual void Unk01();
        virtual void Unk02();
        virtual void Unk03();
        virtual void Unk04();
        virtual void Unk05();
        virtual void Unk06();
        virtual void Unk07();
        virtual void Unk08();
        virtual void Unk09();
        virtual void Unk0A();
        virtual void Unk0B();
        virtual void Unk0C();
        virtual void Unk0D();
        virtual void Unk0E();
        virtual void Unk0F();
        virtual void Unk10();
        virtual void Unk11();
        virtual void Unk12();
        virtual void Unk13();
        virtual void Unk14();
        virtual void Unk15();
        virtual void Unk16();
        virtual void Unk17();
        virtual void Unk18();
        virtual void Unk19();
        virtual void Unk1A();
        virtual void Unk1B();
        virtual void Unk1C();
        virtual void Unk1D();
        virtual void Unk1E();
        virtual void Unk1F();
        virtual void Unk20();
        virtual void Unk21();
        virtual void Unk22();
        virtual void Unk23();
        virtual void Unk24();
        virtual void Unk25();
        virtual void Unk26();
        virtual void Unk27();
        virtual void Unk28();
        virtual void Unk29();
        virtual void Unk2A();
        virtual void Unk2B();
        virtual bool DispatchStaticCall(const BSFixedString& arClassName, const BSFixedString& arFunctionName, const BSTThreadScrapFunction<bool(BSScrapArray<Variable>&)>& arArgs, const BSTSmartPointer<IStackCallbackFunctor>& arCallback);    // 0x2c
        virtual bool DispatchMethodCall(const BSTSmartPointer<Object>& arSelf, const BSFixedString& arFunctionName, const BSTThreadScrapFunction<bool(BSScrapArray<Variable>&)>& arArgs, const BSTSmartPointer<IStackCallbackFunctor>& arCallback);    // 0x2d
        virtual void Unk2E();
        virtual void Unk2F();
        virtual void Unk30();
        virtual void Unk31();
        virtual void Unk32();
        virtual void Unk33();
        virtual void Unk34();
        virtual void Unk35();
        virtual void Unk36();
        virtual void Unk37();
        virtual void Unk38();
        virtual void Unk39();
        virtual void Unk3A();
        virtual void Unk3B();
        virtual void PostError(const ICachedErrorMessage& arMessage, uint32_t auiStackID, ErrorLogger::Severity aeSeverity);    // 0x3c
    };
}

// a spin lock as the callback adapters build it
struct CallbackLock
{
    CallbackLock() : uiOwningThread(0), uiLockCount(0) {}

    uint32_t uiOwningThread;
    volatile uint32_t uiLockCount;
};

// vftable of the CachedErrorMessageImpl holding the error lambda
extern const void* const DAT_142d93428[];

namespace
{
    // BaseCallbackAdapter: keeps the call's result
    class BaseCallbackAdapter : public BSScript::IStackCallbackFunctor
    {
    public:
        BaseCallbackAdapter() : uiState(0) {}
        virtual ~BaseCallbackAdapter();

        CallbackLock kLock;                 // +0x10
        uint32_t uiState;                   // +0x18
        BSScript::Variable kResult;         // +0x20
    };

    // LatentCallback: returns the result to the latent stack
    class LatentCallback : public BaseCallbackAdapter
    {
    public:
        LatentCallback(const BSTSmartPointer<BSScript::IVirtualMachine>& arpVM, uint32_t auiStackID) : pVM(arpVM), uiStackID(auiStackID), bLatent(true) {}
        virtual ~LatentCallback();

        BSTSmartPointer<BSScript::IVirtualMachine> pVM;    // +0x30
        uint32_t uiStackID;                                 // +0x38
        bool bLatent;                                       // +0x3c
    };
}

// the error message lambda: captures the object and the function name
struct CallMemberErrorLambda
{
    CallMemberErrorLambda(const BSTSmartPointer<BSScript::Object>& arspObject, const BSFixedString& arFuncName) : rspObject(arspObject), rFuncName(arFuncName) {}

    const BSTSmartPointer<BSScript::Object>& rspObject;
    const BSFixedString& rFuncName;
};

namespace BSScript
{
    namespace Internal
    {
        // the ICachedErrorMessage whose vftable is set by hand
        class __declspec(novtable) CachedErrorMessageBase : public ICachedErrorMessage
        {
        protected:
            explicit CachedErrorMessageBase(const void* const* apVftable) { *(const void* const**)this = apVftable; }
        };

        // CachedErrorMessageImpl<lambda>: builds the message with the lambda
        class __declspec(novtable) CallMemberErrorMessage : public CachedErrorMessageBase
        {
        public:
            explicit CallMemberErrorMessage(const CallMemberErrorLambda& arFunctor) : CachedErrorMessageBase(DAT_142d93428), rFunctor(arFunctor) {}

            virtual void GetErrorMsg(BSFixedString& arMessage) const;

            const CallMemberErrorLambda& rFunctor;    // +0x08
            BSFixedString sMessage;                   // +0x10
        };
    }
}

class GameVM
{
public:
    void CallMemberFunctionLatent(const BSTSmartPointer<BSScript::Object>& aspObject, const BSFixedString& aFuncName, const BSTThreadScrapFunction<bool(BSScrapArray<BSScript::Variable>&)>& aArgs, uint32_t auiStackID);

    uint64_t uiUnk00;    // +0x00
    uint64_t uiUnk08;    // +0x08
    uint64_t uiUnk10;    // +0x10
    uint64_t uiUnk18;    // +0x18
    uint64_t uiUnk20;    // +0x20
    uint64_t uiUnk28;    // +0x28
    uint64_t uiUnk30;    // +0x30
    uint64_t uiUnk38;    // +0x38
    uint64_t uiUnk40;    // +0x40
    uint64_t uiUnk48;    // +0x48
    uint64_t uiUnk50;    // +0x50
    uint64_t uiUnk58;    // +0x58
    uint64_t uiUnk60;    // +0x60
    uint64_t uiUnk68;    // +0x68
    uint64_t uiUnk70;    // +0x70
    uint64_t uiUnk78;    // +0x78
    uint64_t uiUnk80;    // +0x80
    uint64_t uiUnk88;    // +0x88
    uint64_t uiUnk90;    // +0x90
    uint64_t uiUnk98;    // +0x98
    uint64_t uiUnkA0;    // +0xa0
    uint64_t uiUnkA8;    // +0xa8
    BSTSmartPointer<BSScript::IVirtualMachine> pImpl;    // +0xb0
};

// src: PC_PDB_2019 0x141375930
void GameVM::CallMemberFunctionLatent(const BSTSmartPointer<BSScript::Object>& aspObject, const BSFixedString& aFuncName, const BSTThreadScrapFunction<bool(BSScrapArray<BSScript::Variable>&)>& aArgs, uint32_t auiStackID) throw()
{
    if (!pImpl->DispatchMethodCall(aspObject, aFuncName, aArgs, BSTSmartPointer<BSScript::IStackCallbackFunctor>(new LatentCallback(pImpl, auiStackID))))
        pImpl->PostError(BSScript::Internal::CallMemberErrorMessage(CallMemberErrorLambda(aspObject, aFuncName)), auiStackID, BSScript::ErrorLogger::kError);
}
}   // namespace f4m_141375930
#pragma pop_macro("BS_NOVTABLE")

// @f4 0x141375c80
namespace f4m_141375c80 {

namespace BSScript
{
    class Object;
    class IComplexType;
    class IVirtualMachine;
    class IStackCallbackFunctor;
    class ICachedErrorMessage;
}

class GameVM;

// Script string helpers the shared headers do not declare yet.  src: PDB 1.10.155
extern "C" void FUN_141b41ca0(BSFixedString* apThis);                 // BSFixedString::BSFixedString
extern "C" void FUN_141b41e60(BSFixedString* apThis);                 // BSFixedString::~BSFixedString
extern "C" const char* FUN_141b41fe0(const BSFixedString* apThis);    // BSFixedString::QString

// The script VM's cached error message.  src: PDB 1.10.155
extern "C" void FUN_14270a120(BSScript::ICachedErrorMessage* apThis);   // ICachedErrorMessage ctor
extern "C" void FUN_14270a140(BSScript::ICachedErrorMessage* apThis);   // ICachedErrorMessage dtor

// The message this call logs when the property cannot be read.  src: PDB 1.10.155
extern const unsigned char DAT_142d93458[];

// BSTSmartPointer: one owning pointer.  src: PDB 1.10.155
template<class T0> class BSTSmartPointer
{
public:
    T0* pPtr;   // 0x00
};

// The engine's intrusive reference count; the owning class keeps its table first.
// src: PDB 1.10.155
class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : uiRefCount(0) {}

    long uiRefCount;   // 0x00
};

namespace BSScript
{
    // One script value's type tag: a built-in type or a complex type pointer.  src: PDB 1.10.155
    class TypeInfo
    {
    public:
        enum RawType : unsigned int
        {
            kNone = 0
        };

        union UData
        {
            RawType eRawType;
            IComplexType* pComplexTypeInfo;
        };

        TypeInfo() { uData.pComplexTypeInfo = 0; uData.eRawType = kNone; }

        UData uData;   // 0x00
    };

    // One script value: its type tag and a 64-bit payload.  src: PDB 1.10.155
    class Variable
    {
    public:
        Variable() : uiValue(0) {}

        TypeInfo VarType;           // 0x00
        unsigned __int64 uiValue;   // 0x08
    };

    // The severity a message is logged with.  src: PDB 1.10.155
    class ErrorLogger
    {
    public:
        enum Severity : unsigned int
        {
            ERR_INFO = 0,
            ERR_WARNING = 1,
            ERR_ERROR = 2,
            ERR_FATAL = 3,
            ERR_COUNT = 4
        };
    };

    // A callback a stack waits on once the VM has handed it its value.  src: PDB 1.10.155
    class IStackCallbackFunctor : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IStackCallbackFunctor();                     // 0x00
        virtual void CallQueued();                            // 0x08
        virtual void CallCanceled();                          // 0x10
        virtual void StartMultiDispatch();                    // 0x18
        virtual void EndMultiDispatch();                      // 0x20
        virtual void operator()(Variable aValue);             // 0x28
        virtual bool CanSave();                               // 0x30
        virtual unsigned int GetCallbackType();               // 0x38
        virtual bool HasCallback();                           // 0x40
        virtual bool SaveImpl(void* apStorage);               // 0x48
        virtual bool LoadImpl(const void* apStorage);         // 0x50
        virtual void CallImpl(const Variable* apResult);      // 0x58
    };

    // Refcounting of a callback, as the engine's smart pointer does it.
    inline void ReleaseFunctor(IStackCallbackFunctor* apFunctor)
    {
        if (apFunctor != 0 && _InterlockedDecrement(&apFunctor->uiRefCount) == 0)
            delete apFunctor;
    }

    // A message the VM's error logger renders only when it logs it.  src: PDB 1.10.155
    class ICachedErrorMessage
    {
    public:
        const void* vftable;   // 0x00
    };

    // A message whose text a callable builds on demand.  src: PDB 1.10.155
    class CachedErrorMessageImpl : public ICachedErrorMessage
    {
    public:
        const void* apCallable;      // 0x08
        BSFixedString sCachedValue;  // 0x10
    };

    // The Papyrus virtual machine.  src: PDB 1.10.155
    class IVirtualMachine : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IVirtualMachine();                                                  // 0x000
        virtual void SetLoader(void* apLoader);                                      // 0x008
        virtual void SetLinkedCallback(void* apCallback);                            // 0x010
        virtual void Update(float afInterval);                                       // 0x018
        virtual void UpdateTasklets(float afInterval);                               // 0x020
        virtual void SetOverstressed(bool abOverstressed);                           // 0x028
        virtual bool IsCompletelyFrozen();                                           // 0x030
        virtual bool RegisterObjectType(unsigned int auiType, const char* apName);   // 0x038
        virtual void Unk08();                                                        // 0x040
        virtual void Unk09();                                                        // 0x048
        virtual void Unk0A();                                                        // 0x050
        virtual void Unk0B();                                                        // 0x058
        virtual void Unk0C();                                                        // 0x060
        virtual void Unk0D();                                                        // 0x068
        virtual void Unk0E();                                                        // 0x070
        virtual void Unk0F();                                                        // 0x078
        virtual void Unk10();                                                        // 0x080
        virtual void Unk11();                                                        // 0x088
        virtual void Unk12();                                                        // 0x090
        virtual void Unk13();                                                        // 0x098
        virtual void Unk14();                                                        // 0x0A0
        virtual void Unk15();                                                        // 0x0A8
        virtual void Unk16();                                                        // 0x0B0
        virtual void Unk17();                                                        // 0x0B8
        virtual void Unk18();                                                        // 0x0C0
        virtual void Unk19();                                                        // 0x0C8
        virtual void Unk1A();                                                        // 0x0D0
        virtual void Unk1B();                                                        // 0x0D8
        virtual void Unk1C();                                                        // 0x0E0
        virtual void Unk1D();                                                        // 0x0E8
        virtual void Unk1E();                                                        // 0x0F0
        virtual void Unk1F();                                                        // 0x0F8
        virtual void Unk20();                                                        // 0x100
        virtual void Unk21();                                                        // 0x108
        virtual void Unk22();                                                        // 0x110
        virtual void Unk23();                                                        // 0x118
        virtual bool GetPropertyValue(const BSTSmartPointer<Object>& arObject,
                                      const char* apName,
                                      const BSTSmartPointer<IStackCallbackFunctor>& arCallback);  // 0x120
        virtual void Unk25();                                                        // 0x128
        virtual void Unk26();                                                        // 0x130
        virtual void Unk27();                                                        // 0x138
        virtual void Unk28();                                                        // 0x140
        virtual void Unk29();                                                        // 0x148
        virtual void Unk2A();                                                        // 0x150
        virtual void Unk2B();                                                        // 0x158
        virtual void Unk2C();                                                        // 0x160
        virtual void Unk2D();                                                        // 0x168
        virtual void Unk2E();                                                        // 0x170
        virtual void Unk2F();                                                        // 0x178
        virtual void Unk30();                                                        // 0x180
        virtual void Unk31();                                                        // 0x188
        virtual void Unk32();                                                        // 0x190
        virtual void Unk33();                                                        // 0x198
        virtual void Unk34();                                                        // 0x1A0
        virtual void Unk35();                                                        // 0x1A8
        virtual void Unk36();                                                        // 0x1B0
        virtual void Unk37();                                                        // 0x1B8
        virtual void Unk38();                                                        // 0x1C0
        virtual void Unk39();                                                        // 0x1C8
        virtual void Unk3A();                                                        // 0x1D0
        virtual void Unk3B();                                                        // 0x1D8
        virtual void PostCachedErrorToLogger(const ICachedErrorMessage* apError,
                                             unsigned int auiStackID,
                                             ErrorLogger::Severity aeSeverity);   // 0x1E0
    };
}

namespace
{
    // The base of every callback a stack waits on: a lock, its pending calls and the value the
    // stack gets back.  src: PDB 1.10.155
    class BaseCallbackAdapter : public BSScript::IStackCallbackFunctor
    {
    public:
        BaseCallbackAdapter() : WaitingCalls(0) {}

        // The adapter's lock: built unlocked, then read back whole.
        struct AdapterLock
        {
            AdapterLock()
            {
                kLock.owningThread = 0;
                kLock.lockCount = 0;
                (void)uiPair;
            }

            union
            {
                BSSpinLock kLock;
                volatile unsigned __int64 uiPair;
            };
        } DataLock;                                   // 0x10
        unsigned int WaitingCalls;           // 0x18
        BSScript::Variable ValueToReturn;    // 0x20
    };
}

// The game side of the script VM.  src: PDB 1.10.155
class GameVM
{
public:
    void GetPropertyValueLatent(const BSTSmartPointer<BSScript::Object>& aspObject,
                                const BSFixedString& aPropName,
                                unsigned int auiStackID);

    char reserved000[0xB0];                                // 0x00
    BSTSmartPointer<BSScript::IVirtualMachine> pImpl;      // 0xB0
};

namespace
{
    // The callback of a latent property get: it holds the VM and the stack that waits, so the
    // property's value can be handed to that stack when it arrives.  src: PDB 1.10.155
    class LatentCallback : public BaseCallbackAdapter
    {
    public:
        LatentCallback(GameVM* apVM, unsigned int auiStackID)
        {
            spVM.pPtr = apVM->pImpl.pPtr;
            if (apVM->pImpl.pPtr != 0)
                _InterlockedIncrement(&apVM->pImpl.pPtr->uiRefCount);
            StackID = auiStackID;
            ReturnAValue = true;
        }

        BSTSmartPointer<BSScript::IVirtualMachine> spVM;   // 0x30
        unsigned int StackID;                             // 0x38
        bool ReturnAValue;                                // 0x3C
    };
}

// GameVM::GetPropertyValueLatent: asks the property system for a property and, when the value
// arrives later, resumes the waiting stack through the callback built here.
// src: PC_PDB_2019 0x141375c80
void GameVM::GetPropertyValueLatent(const BSTSmartPointer<BSScript::Object>& aspObject,
                                    const BSFixedString& aPropName,
                                    unsigned int auiStackID)
{
    LatentCallback* pCallback = new (MemoryManager::Instance().Allocate(sizeof(LatentCallback), 0, false))
        LatentCallback(this, auiStackID);

    BSScript::IVirtualMachine* pVM = pImpl.pPtr;
    BSTSmartPointer<BSScript::IStackCallbackFunctor> spCallback;
    spCallback.pPtr = pCallback;
    if (pCallback != 0)
        _InterlockedIncrement(&pCallback->uiRefCount);

    const char* pPropName = FUN_141b41fe0(&aPropName);
    bool bFailed = !pVM->GetPropertyValue(aspObject, pPropName, spCallback);

    BSScript::ReleaseFunctor(spCallback.pPtr);

    if (bFailed)
    {
        BSScript::IVirtualMachine* pLoggerVM = pImpl.pPtr;

        // The message reads the property and its object back when the logger renders it.
        struct PropertyErrorArgs
        {
            const BSTSmartPointer<BSScript::Object>* pObject;   // 0x00
            const BSFixedString* pName;                        // 0x08
        };

        PropertyErrorArgs args;
        args.pObject = &aspObject;
        args.pName = &aPropName;

        BSScript::CachedErrorMessageImpl errorMessage;
        FUN_14270a120(&errorMessage);
        errorMessage.vftable = DAT_142d93458;
        errorMessage.apCallable = &args;
        FUN_141b41ca0(&errorMessage.sCachedValue);

        pLoggerVM->PostCachedErrorToLogger(&errorMessage, auiStackID, BSScript::ErrorLogger::ERR_ERROR);

        FUN_141b41e60(&errorMessage.sCachedValue);
        FUN_14270a140(&errorMessage);
    }
}
}   // namespace f4m_141375c80
