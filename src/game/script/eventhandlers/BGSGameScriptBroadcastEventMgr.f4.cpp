// Functions of game/script/eventhandlers/BGSGameScriptBroadcastEventMgr in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include <intrin.h>
#include "BSTArray_inst.h"
#include "MemoryManager.h"
#include <new>
#include "enums/BSContainer.h"

// @f4 0x1412e8980  game/script/eventhandlers/BGSGameScriptBroadcastEventMgr.cpp:34
namespace ns_GameScript_Internal_BroadcastEventManager_DropAllRunningData {
namespace BSScript { class Object; }
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager>
class BSTSmartPointer {
public:
    T* ptr;
};

template <class T, class Allocator>
class BSTArray {
public:
    void Clear(bool a_freeMemory);

    void* data;
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;
};

namespace GameScript { namespace Internal {
class BroadcastEventManager {
public:
    void DropAllRunningData();

    BSSpinLock lock;
    BSTArray<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> objects;   // +0x08
};
} }

extern __declspec(thread) uint32_t etMemContextS;

struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t a_context) : saved(etMemContextS) { etMemContextS = a_context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// src: PC_PDB_2019 0x1412e8980
// Clears the running-data list under its lock, with the thread's memory context set to 0x12 meanwhile.
void GameScript::Internal::BroadcastEventManager::DropAllRunningData()
{
    MemoryContextScope context(0x12);
    BSAutoLock<BSSpinLock> guard(lock);
    objects.Clear(true);
}
}   // namespace ns_GameScript_Internal_BroadcastEventManager_DropAllRunningData

// @f4 0x1412e8b10  game/script/eventhandlers/BGSGameScriptBroadcastEventMgr.cpp:73
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_GameScript_Internal_BroadcastEventManager_LoadGame {
#define BSTARRAY_SPECIAL_MEMBERS

class BSStorage {
public:
  virtual ~BSStorage();
  virtual size_t GetSize() const = 0;
  virtual size_t GetPosition() const = 0;
  virtual int Seek(size_t, int) const = 0;
  virtual int Read(size_t, void *) const = 0;
  template <class T> int ReadValue(T &value) const {
    T saved;
    int error = Read(sizeof(T), &saved);
    if (!error)
      value = saved;
    return error;
  }
};
namespace BSScript {
class Object {
public:
  void IncRef();
  unsigned DecRef();
  ~Object();
  static void operator delete(void *object) {
    MemoryManager::Instance().Deallocate(object, false);
  }
};
} // namespace BSScript

template <class T> struct BSTSmartPointerIntrusiveRefCount {
  static void Acquire(T *object) {
    if (object)
      object->IncRef();
  }
  static void Release(T *object) {
    if (object && !object->DecRef())
      delete object;
  }
};
template <class T,
          template <class> class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  T *pPtr;
  BSTSmartPointer() : pPtr(0) {}
  BSTSmartPointer(const BSTSmartPointer &other) : pPtr(other.pPtr) {
    Policy<T>::Acquire(other.pPtr);
  }
  ~BSTSmartPointer() { Policy<T>::Release(pPtr); }
};
namespace BSScript {
typedef BSTSmartPointer<Object> ObjectPtr;
class IVMSaveLoadInterface {
public:
  struct Methods {
    void *preceding[11];
    bool (*ResolveObject)(const IVMSaveLoadInterface *, unsigned long long,
                          ObjectPtr &);
  } *methods;
};
struct ErrorContext {
  const unsigned long long &objectID;
  const char *const &eventType;
};
struct CachedError {
  struct Header {
    const void *methods;
    const ErrorContext *text;
    explicit Header(const ErrorContext &message);
    ~Header();
  } header;
  struct Text : BSFixedString {
    Text();
    ~Text();
  } cachedString;
  explicit CachedError(const ErrorContext &message) : header(message) {}
};

class IVirtualMachine {
public:
  struct Methods {
    void *preceding[61];
    void (*PostError)(const IVirtualMachine *, const CachedError &, unsigned);
  } *methods;
};
} // namespace BSScript
extern void BSScript_ICachedErrorMessage_ctor(BSScript::CachedError::Header *);
extern void BSScript_ICachedErrorMessage_dtor(BSScript::CachedError::Header *);
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_b9860220_vftable[];
extern void BSFixedString_ctor(BSFixedString *);
extern void BSFixedString_dtor(BSFixedString *);

namespace BSScript {
inline CachedError::Header::Header(const ErrorContext &message) {
  BSScript_ICachedErrorMessage_ctor(this);
  methods = BSScript_Internal_CachedErrorMessageImpl_lambda_b9860220_vftable;
  text = &message;
}
inline CachedError::Header::~Header() { BSScript_ICachedErrorMessage_dtor(this); }
inline CachedError::Text::Text() { BSFixedString_ctor(this); }
inline CachedError::Text::~Text() { BSFixedString_dtor(this); }
} // namespace BSScript
namespace GameScript {
namespace Internal {
struct EventArray : BSTArray<BSScript::ObjectPtr, BSTArrayHeapAllocator> {
  bool Contains(const BSScript::ObjectPtr &object) const {
    unsigned index = ~0u;
    for (unsigned i = 0; i < size && index == ~0u; ++i)
      if (static_cast<BSScript::ObjectPtr *>(data)[i].pPtr == object.pPtr)
        index = i;
    return index != ~0u;
  }
  void Add(const BSScript::ObjectPtr &object) {
    unsigned index =
        AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(this),
                         capacity, sizeof(object));
    if (index != ~0u)
      new (static_cast<BSScript::ObjectPtr *>(data) + index)
          BSScript::ObjectPtr(object);
  }
};
class BroadcastEventManager {
  BSSpinLock EventLock;
  EventArray WantsEvents;

public:
  bool LoadGame(const BSScript::IVMSaveLoadInterface &, const BSStorage &,
                bool &, const char *, const BSScript::IVirtualMachine &);
};

// src: PC_PDB_2019 0x1412e8b10
bool BroadcastEventManager::LoadGame(
    const BSScript::IVMSaveLoadInterface &aSaveLoadInterface,
    const BSStorage &aStorage, bool &arDataValid, const char *aEventType,
    const BSScript::IVirtualMachine &aVM) {
  BSAutoLock<BSSpinLock> lock(EventLock);
  unsigned count = 0;
  bool success = !aStorage.ReadValue(count);
  unsigned long long objectID = 0;
  BSScript::ObjectPtr spobject;
  for (unsigned i = 0; i < count && success; ++i) {
    success = !aStorage.ReadValue(objectID);
    if (success) {
      if (aSaveLoadInterface.methods->ResolveObject(&aSaveLoadInterface,
                                                    objectID, spobject)) {
        if (!WantsEvents.Contains(spobject))
          WantsEvents.Add(spobject);
      } else {
        arDataValid = false;
        BSScript::ErrorContext message = {objectID, aEventType};
        BSScript::CachedError error(message);
        aVM.methods->PostError(&aVM, error, 2);
      }
    }
  }
  return success;
}
} // namespace Internal
} // namespace GameScript
}   // namespace ns_GameScript_Internal_BroadcastEventManager_LoadGame
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1412e8d80  game/script/eventhandlers/BGSGameScriptBroadcastEventMgr.cpp:111
namespace ns_GameScript_Internal_BroadcastEventManager_Register {
// src: PC_PDB_2019 0x1412e8d80
extern __declspec(thread) uint32_t etMemContextS; // the calling thread's current memory context

struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = previous; }
    uint32_t previous;
};

namespace BSScript { class Object; }
struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class R = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer
{
public:
    bool operator==(const BSTSmartPointer& rhs) const { return pPtr == rhs.pPtr; }
    T* pPtr;
};

template <class T> class ObjectArray
{
public:
    unsigned int Find(const T& arItem) const
    {
        unsigned int uiIndex = 0xFFFFFFFF;
        for (unsigned int i = 0; i < uiSize && uiIndex == 0xFFFFFFFF; ++i)
        {
            if (pData[i] == arItem)
                uiIndex = i;
        }
        return uiIndex;
    }
    unsigned int BSTArray_Add_BGSGameScriptBroadcastEventMgr(const T& arItem); // Add, BSTArray<BSTSmartPointer<BSScript::Object>,BSTArrayHeapAllocator>::Add
    T* pData;
    unsigned int uiCapacity;
    unsigned int pad0c;
    unsigned int uiSize;
};

namespace GameScript { namespace Internal {

class BroadcastEventManager
{
public:
    void Register(const BSTSmartPointer<BSScript::Object>& apObject);
    BSSpinLock kLock;                                              // +0x00
    ObjectArray<BSTSmartPointer<BSScript::Object> > kObjects; // +0x08
};

void BroadcastEventManager::Register(const BSTSmartPointer<BSScript::Object>& apObject)
{
    MemoryContextScope kContext(0x12);
    BSAutoLock<BSSpinLock> kLocker(kLock);
    if (kObjects.Find(apObject) == 0xFFFFFFFF)
        kObjects.BSTArray_Add_BGSGameScriptBroadcastEventMgr(apObject);
}

} }
}   // namespace ns_GameScript_Internal_BroadcastEventManager_Register

// @f4 0x1412e8e60  game/script/eventhandlers/BGSGameScriptBroadcastEventMgr.cpp:120
namespace ns_GameScript_Internal_BroadcastEventManager_Unregister {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

// Saves the thread's memory context for the scope.
struct MemoryContextScope
{
    explicit MemoryContextScope(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() throw() { etMemContextS = saved; }

    uint32_t saved;
};

namespace BSScript { class Object; }

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class Policy>
class BSTSmartPointer
{
public:
    T* pPtr;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t GetSize() const { return size; }
};

void BSTArray_RemoveFast_BSScript_Object(void* array, uint32_t index, uint32_t count);

namespace GameScript {
namespace Internal {

typedef BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> ObjectPtr;

class BroadcastEventManager
{
public:
    void Unregister(const ObjectPtr& apObject);

    BSSpinLock EventLock;                                   // 0x00
    BSTArray<ObjectPtr, BSTArrayHeapAllocator> WantsEvents; // 0x08
};

// src: PC_PDB_2019 0x1412e8e60
void BroadcastEventManager::Unregister(const ObjectPtr& apObject)
{
    MemoryContextScope context(0x12);
    BSAutoLock<BSSpinLock> guard(EventLock);

    uint32_t i = 0;
    BSTArray<ObjectPtr, BSTArrayHeapAllocator>* pWantsEvents = &WantsEvents;
    uint32_t index = (uint32_t)-1;
    unsigned __int64 byteOffset;
    const uint32_t count = pWantsEvents->GetSize();
    if (count != 0)
    {
        byteOffset = 0;
        for (; i < count && index == (uint32_t)-1; ++i)
        {
            BSScript::Object* candidate = *(BSScript::Object**)((char*)pWantsEvents->data + byteOffset);
            if (candidate == apObject.pPtr)
                index = i;
            byteOffset += sizeof(ObjectPtr);
        }
        if (index != (uint32_t)-1)
            BSTArray_RemoveFast_BSScript_Object(pWantsEvents, index, 1);
    }
    (void)guard;
}

} // namespace Internal
} // namespace GameScript
}   // namespace ns_GameScript_Internal_BroadcastEventManager_Unregister

// @f4 0x1412e8f40  game/script/eventhandlers/BGSGameScriptBroadcastEventMgr.cpp:133
namespace ns_GameScript_Internal_BroadcastEventManager_Broadcast {
struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T** appPtr) { _InterlockedIncrement(&(*appPtr)->uiRefCount); }
    template <class T>
    static void Release(T** appPtr)
    {
        if (_InterlockedDecrement(&(*appPtr)->uiRefCount) == 0)
            delete *appPtr;
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr)
    {
        if (arOther.pPtr)
            RefManager::Acquire(&pPtr);
    }
    ~BSTSmartPointer()
    {
        if (pPtr)
            RefManager::Release(&pPtr);
    }
    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }

    T* pPtr;
};

template <class T>
class BSScrapArray;

template <class F>
class BSTThreadScrapFunction;

namespace BSScript {
class Variable;
class IVirtualMachine;

class IStackCallbackFunctor {
public:
    virtual ~IStackCallbackFunctor();
    virtual void CallQueued();
    virtual void CallCanceled();
    virtual void StartMultiDispatch();  // +0x18
    virtual void EndMultiDispatch();    // +0x20

    volatile long uiRefCount;  // +0x08
};
}

namespace GameScript {
namespace Internal {
class BroadcastEventManager {
public:
    struct BroadcastFunctor {
        BSScript::IVirtualMachine* pVM;
        const BSFixedString* pEventName;
        const BSTThreadScrapFunction<bool(BSScrapArray<BSScript::Variable>&)>* pArgs;
        const BSTSmartPointer<BSScript::IStackCallbackFunctor>* pCallback;
    };

    void Broadcast(BSScript::IVirtualMachine& arVM, const BSFixedString& aEventName,
                   const BSTThreadScrapFunction<bool(BSScrapArray<BSScript::Variable>&)>& aArguments,
                   const BSTSmartPointer<BSScript::IStackCallbackFunctor>& aspCallback) const;

    mutable BSSpinLock EventLock;  // +0x00
    uint64_t WantsEvents;
};
}
}

void BSTArray_ForEach_lambda_0f4e478a(const uint64_t* apMap, GameScript::Internal::BroadcastEventManager::BroadcastFunctor& arFunctor);

// src: PC_PDB_2019 0x1412e8f40
void GameScript::Internal::BroadcastEventManager::Broadcast(BSScript::IVirtualMachine& arVM, const BSFixedString& aEventName,
                                                            const BSTThreadScrapFunction<bool(BSScrapArray<BSScript::Variable>&)>& aArguments,
                                                            const BSTSmartPointer<BSScript::IStackCallbackFunctor>& aspCallback) const
{
    BSTSmartPointer<BSScript::IStackCallbackFunctor> autoCallback(aspCallback);
    if (autoCallback)
        autoCallback->StartMultiDispatch();
    {
        BSAutoLock<BSSpinLock> kAutoLock(EventLock);
        BroadcastFunctor kFunctor = { &arVM, &aEventName, &aArguments, &aspCallback };
        BSTArray_ForEach_lambda_0f4e478a(&WantsEvents, kFunctor);
    }
    if (autoCallback)
        autoCallback->EndMultiDispatch();
}
}   // namespace ns_GameScript_Internal_BroadcastEventManager_Broadcast

// @f4 0x1412e9710  bscore/BSTArray.h:712
namespace ns_BSTArray_ForEach_lambda_0f4e478a {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

struct Element
{
    void* value;
};

class IVirtualMachine
{
public:
    virtual void Slot0();
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void GetTypeIDForScriptObject();
    virtual void GetScriptObjectsWithATypeID();
    virtual void GetParentNativeType();
    virtual void TypeIsValid();
    virtual void ReloadType();
    virtual void TasksToJobs();
    virtual void CalculateFullReloadList();
    virtual void GetScriptStructType();
    virtual void GetScriptStructTypeNoLoad();
    virtual void GetChildStructTypes();
    virtual void Slot22();
    virtual void Slot23();
    virtual void CreateStruct();
    virtual void Slot25();
    virtual void Slot26();
    virtual void BindNativeMethod();
    virtual void Slot28();
    virtual void Slot29();
    virtual void ForEachBoundObject();
    virtual void FindBoundObject();
    virtual void MoveBoundObjects();
    virtual void ResetAllBoundObjects();
    virtual void CastObject();
    virtual void SetPropertyValue();
    virtual void GetPropertyValue();
    virtual void Slot37();
    virtual void Slot38();
    virtual void HandleImplementsEvent();
    virtual void AddEventRelay();
    virtual void RemoveEventRelay();
    virtual void RemoveAllEventRelays();
    virtual void SendEvent();
    virtual void DispatchStaticCall();
    virtual void Process(Element* element, void* a, void* b, void* c);   // 0x168
};

struct Context
{
    IVirtualMachine* handler;     // 0x00
    void* a;                        // 0x08
    void* b;                        // 0x10
    void* c;                        // 0x18
};

struct List
{
    Element* data;        // 0x00
    char pad08[8];
    uint32_t size;                  // 0x10

    Element* begin() { return size == 0 ? 0 : data; }
    Element* end() { return size == 0 ? 0 : data + size; }

    int BSTArray_ForEach_lambda_0f4e478a(Context* ctx);
};

int List::BSTArray_ForEach_lambda_0f4e478a(Context* functor)
{
    for (Element* it = begin(), *last = end(); it != last; ++it)
    {
        ScopedMemoryContext scope(0x12);
        functor->handler->Process(it, functor->a, functor->b, functor->c);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_lambda_0f4e478a
