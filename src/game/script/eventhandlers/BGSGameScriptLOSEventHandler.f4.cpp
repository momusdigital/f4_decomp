// Functions of game/script/eventhandlers/BGSGameScriptLOSEventHandler in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <string.h>
#include <utility>
#include "shared/BSTArrayIteratorBase.h"
#include "shared/BSTIteratorBase.h"
#include "shared/VarType.h"
#include "shared/BSTArrayConstIterator.h"
#include "shared/BSTArrayIterator.h"
#include "shared/FixedLengthMemoryManagementPol.h"
#include "shared/BSStringT.h"
#include "shared/BSStorage.h"

// @f4 0x14132fea0  game/script/eventhandlers/BGSGameScriptLOSEventHandler.cpp:618
namespace ns_GameScript_LOSEventHandler_Update {
extern __declspec(thread) unsigned etMemContextS;

struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned auiContext) : previous(etMemContextS) { etMemContextS = auiContext; }
  ~MemoryContext() { etMemContextS = previous; }
};

extern const void *std_Func_impl_vftable_lambda_ec6ecb62;

namespace BSScript {

class IObjectHandlePolicy;

class IVirtualMachine {
public:
  virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
  virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
  virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
  virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
  virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
  virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
  virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
  virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
  virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44();
  virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49();
  virtual void v50();
  virtual IObjectHandlePolicy &GetObjectHandlePolicy();
};

} // namespace BSScript

namespace GameScript {

class LOSEventHandler;

// std::function stand-in (Q14): the lambda's _Func_impl vtable is named by a hashed lambda type, so the
// function object is built by hand in the shape of VS2012's _Do_alloc small-buffer path
class FunctionImpl {
public:
  virtual void Copy();
  virtual void Move();
  virtual void DoCall();
  virtual void TargetType();
  virtual void DeleteThis(bool abDeallocate);
};

struct BSTThreadScrapSTLAllocator {
  ~BSTThreadScrapSTLAllocator() {}
};

struct LOSLambda {
  LOSEventHandler *pthis;
};

struct LOSLambdaImpl {
  __forceinline LOSLambdaImpl(const LOSLambda &arLambda, BSTThreadScrapSTLAllocator aAllocator = BSTThreadScrapSTLAllocator())
      : methods(&std_Func_impl_vftable_lambda_ec6ecb62), pthis(arLambda.pthis) {}
  const void *methods;
  LOSEventHandler *pthis;
};

class LOSCallback {
public:
  __forceinline LOSCallback(const LOSLambda &arLambda) {
    void *pspace = storage;
    LOSLambdaImpl *pwrapper = ::new (pspace) LOSLambdaImpl(arLambda);
    pimpl = reinterpret_cast<FunctionImpl *>(pwrapper);
  }
  __forceinline ~LOSCallback() {
    if (pimpl)
      pimpl->DeleteThis(pimpl != reinterpret_cast<FunctionImpl *>(storage));
  }
  void *storage[3];
  FunctionImpl *pimpl;
};

namespace Internal {

class LOSEventData {
public:
  virtual ~LOSEventData();
  virtual bool Process(bool &arbDone, BSScript::IObjectHandlePolicy &arPolicy, const LOSCallback &arCallback);
  volatile long refCount;
};

} // namespace Internal

struct LOSEventPointer {
  Internal::LOSEventData *ptr;
  __forceinline LOSEventPointer(const LOSEventPointer &arRhs) : ptr(arRhs.ptr) { Attach(arRhs.ptr); }
  __forceinline ~LOSEventPointer() { Release(ptr); }
  static __forceinline void Attach(Internal::LOSEventData *apData) {
    if (apData)
      _InterlockedIncrement(&apData->refCount);
  }
  static __forceinline void Release(Internal::LOSEventData *apData) {
    if (apData && _InterlockedDecrement(&apData->refCount) == 0)
      delete apData;
  }
};

struct LOSEventArray : BSTArrayHeapAllocator, BSTArrayBase {
  LOSEventPointer &operator[](unsigned auiIndex) { return static_cast<LOSEventPointer *>(data)[auiIndex]; }
  __forceinline void RemoveFast(unsigned auiIndex) {
    unsigned uiTail = size - auiIndex - 1;
    unsigned uiCount = uiTail < 1 ? uiTail : 1;
    (*this)[auiIndex].~LOSEventPointer();
    MoveItems(data, auiIndex, size - uiCount, uiCount, sizeof(LOSEventPointer));
    --size;
  }
};

class LOSEventHandler {
public:
  virtual ~LOSEventHandler();
  void *singleton;
  BSScript::IVirtualMachine *pVM;
  BSSpinLock LOSLock;
  LOSEventArray LOSEventA;
  unsigned uiNextLOSEventToCheck;

  void Update(unsigned &aruiTotalLOSCount);
};

// src: PC_PDB_2019 0x14132fea0
void LOSEventHandler::Update(unsigned &aruiTotalLOSCount) {
  MemoryContext context(18);
  BSAutoLock<BSSpinLock> lock(LOSLock);
  aruiTotalLOSCount = LOSEventA.size;
  if (LOSEventA.size) {
    if (uiNextLOSEventToCheck >= LOSEventA.size)
      uiNextLOSEventToCheck = 0;
    unsigned uiStart = uiNextLOSEventToCheck;
    bool bdone = false;
    do {
      if (bdone)
        break;
      LOSEventPointer spevent(LOSEventA[uiNextLOSEventToCheck]);
      bool bremove = true;
      if (spevent.ptr) {
        LOSLambda lambda = {this};
        bremove = spevent.ptr->Process(bdone, pVM->GetObjectHandlePolicy(), LOSCallback(lambda));
      }
      if (bremove) {
        LOSEventA.RemoveFast(uiNextLOSEventToCheck);
        if (uiNextLOSEventToCheck >= LOSEventA.size)
          uiNextLOSEventToCheck = 0;
        if (uiStart >= LOSEventA.size)
          uiStart = LOSEventA.size - 1;
      } else {
        uiNextLOSEventToCheck = ++uiNextLOSEventToCheck % LOSEventA.size;
        bdone = bdone || uiNextLOSEventToCheck == uiStart;
      }
    } while (LOSEventA.size > 0);
  }
}

} // namespace GameScript
}   // namespace ns_GameScript_LOSEventHandler_Update

// @f4 0x141330130  game/script/eventhandlers/BGSGameScriptLOSEventHandler.cpp:673
namespace ns_GameScript_LOSEventHandler_DropAllRunningData {
// src: PC_PDB_2019 0x141330130
// GameScript::LOSEventHandler::DropAllRunningData -- releases all running LOS events

extern "C" __declspec(thread) unsigned int etMemContextS;

struct LOSEventData {
    virtual void Release(int flags) = 0;
    volatile long refCount;
};

// BSTArray<BSTSmartPointer<LOSEventData>, BSTArrayHeapAllocator> view: allocator, then size.
struct LOSEventArray : BSTArrayHeapAllocator {
    unsigned int size;
};

namespace GameScript {

class LOSEventHandler {
    char pad00[0x10];
    void* pVM;
    BSSpinLock LOSLock;
    LOSEventArray LOSEventA;
    unsigned int uiNextLOSEventToCheck;
    char pad38[0x40 - 0x38];

public:
    void DropAllRunningData();
};

struct TLSGuard {
    unsigned int saved;
    TLSGuard() throw() : saved(etMemContextS) { etMemContextS = 0x12; }
    ~TLSGuard() throw() { etMemContextS = saved; }
};

struct ScopedLockGuard {
    BSSpinLock* pLock;
    explicit ScopedLockGuard(BSSpinLock* p) throw() : pLock(p) { pLock->Lock(); }
    ~ScopedLockGuard() throw() { if (pLock) pLock->Unlock(); }
};

void LOSEventHandler::DropAllRunningData()
{
    TLSGuard tls;
    ScopedLockGuard guard(&LOSLock);

    LOSEventArray* pArray = &LOSEventA;
    LOSEventData** pItem = (LOSEventData**)pArray->data;
    if (pItem) {
        unsigned int n = pArray->size;
        for (unsigned int i = 0; i < n; ++i) {
            LOSEventData* item = pItem[i];
            if (item) {
                if (_InterlockedDecrement(&item->refCount) == 0)
                    item->Release(1);
            }
        }
        pArray->Deallocate();
        pArray->size = 0;
    }
}

} // namespace GameScript
}   // namespace ns_GameScript_LOSEventHandler_DropAllRunningData

// @f4 0x141330230  game/script/eventhandlers/BGSGameScriptLOSEventHandler.cpp:682
namespace ns_GameScript_LOSEventHandler_PreSave {
// GameScript::LOSEventHandler::PreSave: forwards PreSave to every LOS event under LOSLock in the script memory context.
// No exception frame in the game: builds without /EHsc. BSTArray begin()/end() are single-return ternaries with the
// empty test first (empty() ? 0 : data): the two-return if form swaps rbp/rsi.

enum MEM_CONTEXT { kScriptContext = 0x12 };
extern __declspec(thread) MEM_CONTEXT etMemContextS;
// src: PC_PDB_2019 (AutoMemContext)
class AutoMemContext {
    MEM_CONTEXT previous;
public:
    AutoMemContext(MEM_CONTEXT value) {
        previous = etMemContextS;
        etMemContextS = value;
    }
    ~AutoMemContext() { etMemContextS = previous; }
};

struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
    T* ptr;
public:
    T* operator->() const { return ptr; }
};


template<class T, class Allocator = BSTArrayHeapAllocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayConstIterator<T> const_iterator;
    bool empty() const { return size == 0; }
    const_iterator begin() const {
        return const_iterator(empty() ? 0 : static_cast<const T*>(this->data));
    }
    const_iterator end() const {
        return const_iterator(empty() ? 0 : static_cast<const T*>(this->data) + size);
    }
};

namespace BSScript {
class IVMSaveLoadInterface;
class IVirtualMachine;
}

namespace GameScript {
namespace Internal {
class LOSEventData {
public:
    virtual ~LOSEventData();
    virtual void Unk01() = 0;
    virtual void Unk02() = 0;
    virtual void PreSave(BSScript::IVMSaveLoadInterface&) const = 0;
};
}

class LOSEventHandler {
public:
    virtual ~LOSEventHandler();
    void PreSave(BSScript::IVMSaveLoadInterface& arSaveLoadInterface) const;
private:
    uint64_t singleton;
    BSTSmartPointer<BSScript::IVirtualMachine> pVM;
    mutable BSSpinLock LOSLock;
    BSTArray<BSTSmartPointer<Internal::LOSEventData> > LOSEventA;
    uint32_t uiNextLOSEventToCheck;
};
}

// src: PC_PDB_2019 0x141330230
void GameScript::LOSEventHandler::PreSave(BSScript::IVMSaveLoadInterface& arSaveLoadInterface) const {
    AutoMemContext kContext(kScriptContext);
    BSAutoLock<BSSpinLock> kLocker(LOSLock);
    for (auto& spEvent : LOSEventA)
        spEvent->PreSave(arSaveLoadInterface);
}
}   // namespace ns_GameScript_LOSEventHandler_PreSave

// @f4 0x141330320  game/script/eventhandlers/BGSGameScriptLOSEventHandler.cpp:695
namespace ns_GameScript_LOSEventHandler_SaveGame {
// GameScript::LOSEventHandler::SaveGame: under LOSLock in the script memory context, saves the event count, then each
// event's SaveGame until one fails. No exception frame in the game: builds without /EHsc.
// BSTArray begin()/end() are single-return ternaries with the empty test first; BSStorage::SaveData keeps one
// eResult and copies the stream buffer pointer to a local before writing.

enum MEM_CONTEXT { kScriptContext = 0x12 };
extern __declspec(thread) MEM_CONTEXT etMemContextS;
// src: PC_PDB_2019 (AutoMemContext)
class AutoMemContext {
    MEM_CONTEXT previous;
public:
    AutoMemContext(MEM_CONTEXT value) {
        previous = etMemContextS;
        etMemContextS = value;
    }
    ~AutoMemContext() { etMemContextS = previous; }
};

struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
    T* ptr;
public:
    T* operator->() const { return ptr; }
};


template<class T, class Allocator = BSTArrayHeapAllocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayConstIterator<T> const_iterator;
    bool empty() const { return size == 0; }
    const_iterator begin() const {
        return const_iterator(empty() ? 0 : static_cast<const T*>(this->data));
    }
    const_iterator end() const {
        return const_iterator(empty() ? 0 : static_cast<const T*>(this->data) + size);
    }
};

namespace BSScript {
class IVMSaveLoadInterface;
class IHandleReaderWriter;
class IVirtualMachine;
}

namespace BSStorageDefs {
enum ErrorCode { kSuccess = 0 };
struct StreamBuffer {
    char* pBuffer;
    unsigned __int64 uiSize;
    char* pCurrent;
};
}

// src: PC_PDB_2019 (class BSStorage, 0x20: BSIntrusiveRefCounted base at +8, upStreamBuffer +0x10, UseStreamBuffer +0x18)
class BSStorage {
public:
    virtual ~BSStorage();
    virtual void GetSize();
    virtual void GetPosition();
    virtual void Seek();
    virtual void Read();
    virtual BSStorageDefs::ErrorCode Write(unsigned __int64 auiNumBytes, const char* apBytes) = 0;

    template <class T>
    BSStorageDefs::ErrorCode SaveData(const T& aData) {
        BSStorageDefs::ErrorCode eResult;
        if (UseStreamBuffer && pStreamBuffer) {
            eResult = PrepareStreamBuffer(sizeof(T));
            if (eResult == BSStorageDefs::kSuccess) {
                BSStorageDefs::StreamBuffer* pBuffer = pStreamBuffer;
                *reinterpret_cast<T*>(pBuffer->pCurrent) = aData;
                pBuffer->pCurrent += sizeof(T);
            }
        } else {
            eResult = Write(sizeof(T), reinterpret_cast<const char*>(&aData));
        }
        return eResult;
    }

    volatile unsigned int uiRefCount;
    BSStorageDefs::StreamBuffer* pStreamBuffer;
    bool UseStreamBuffer;
protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(unsigned __int64 auiSize);
};

namespace GameScript {
namespace Internal {
class LOSEventData {
public:
    virtual ~LOSEventData();
    virtual void GetSize() = 0;
    virtual void GetPosition() = 0;
    virtual void PreSave(BSScript::IVMSaveLoadInterface&) const = 0;
    virtual bool SaveGame(BSStorage& arStorage, const BSScript::IVMSaveLoadInterface& aSaveLoadInterface, const BSScript::IHandleReaderWriter& aHandleReaderWriter) const = 0;
};
}

class LOSEventHandler {
public:
    virtual ~LOSEventHandler();
    bool SaveGame(const BSScript::IVMSaveLoadInterface& aSaveLoadInterface, const BSScript::IHandleReaderWriter& aHandleReaderWriter, BSStorage& arStorage) const;
private:
    uint64_t singleton;
    BSTSmartPointer<BSScript::IVirtualMachine> pVM;
    mutable BSSpinLock LOSLock;
    BSTArray<BSTSmartPointer<Internal::LOSEventData> > LOSEventA;
    uint32_t uiNextLOSEventToCheck;
};
}

// src: PC_PDB_2019 0x141330320
bool GameScript::LOSEventHandler::SaveGame(const BSScript::IVMSaveLoadInterface& aSaveLoadInterface, const BSScript::IHandleReaderWriter& aHandleReaderWriter, BSStorage& arStorage) const {
    AutoMemContext kContext(kScriptContext);
    BSAutoLock<BSSpinLock> kLocker(LOSLock);
    uint32_t uiCount = LOSEventA.size;
    bool bResult = arStorage.SaveData(uiCount) == BSStorageDefs::kSuccess;
    if (bResult) {
        for (auto& spEvent : LOSEventA) {
            bResult = spEvent->SaveGame(arStorage, aSaveLoadInterface, aHandleReaderWriter);
            if (!bResult)
                break;
        }
    }
    return bResult;
}
}   // namespace ns_GameScript_LOSEventHandler_SaveGame

// @f4 0x141330490  game/script/eventhandlers/BGSGameScriptLOSEventHandler.cpp:724
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_GameScript_LOSEventHandler_LoadGame {
#define BSTARRAY_SPECIAL_MEMBERS

enum MEM_CONTEXT { kScriptContext = 0x12 };
extern __declspec(thread) MEM_CONTEXT etMemContextS;
// src: PC_PDB_2019 (AutoMemContext)
class AutoMemContext {
    MEM_CONTEXT previous;
public:
    AutoMemContext(MEM_CONTEXT value) {
        previous = etMemContextS;
        etMemContextS = value;
    }
    ~AutoMemContext() { etMemContextS = previous; }
};

struct BSTSmartPointerIntrusiveRefCount;
// src: PC_PDB_2019 (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template<class T, class RefManager = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
    BSTSmartPointer() : pObject(0) {}
    BSTSmartPointer(const BSTSmartPointer& arOther) : pObject(arOther.pObject) {
        if (pObject)
            _InterlockedIncrement((long*)&pObject->uiRefCount);
    }
    ~BSTSmartPointer() {
        if (pObject && _InterlockedDecrement((long*)&pObject->uiRefCount) == 0)
            delete pObject;
    }
    T* operator->() const { return pObject; }
    T& operator*() const { return *pObject; }
    operator T*() const { return pObject; }
    T* pObject;
};

template<class T, class Allocator = BSTArrayHeapAllocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* QData() { return static_cast<T*>(this->data); }
    unsigned int AddUninitializedItem() {
        unsigned int uiCapacity = this->capacity;
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        return AddUninitialized(functor, uiCapacity, sizeof(T));
    }
    unsigned int Add(const T& arItem) {
        unsigned int uiIndex = AddUninitializedItem();
        if (uiIndex != (unsigned int)-1)
            new (QData() + uiIndex) T(arItem);
        return uiIndex;
    }
};

namespace BSStorageDefs {
enum ErrorCode { kSuccess = 0 };
struct StreamBuffer;
}

// src: PC_PDB_2019 (class BSStorage, 0x20: BSIntrusiveRefCounted base at +8, upStreamBuffer +0x10, UseStreamBuffer +0x18)
class BSStorage {
public:
    virtual ~BSStorage();
    virtual void GetSize();
    virtual void GetPosition();
    virtual void Seek();
    virtual BSStorageDefs::ErrorCode Read(unsigned __int64 auiNumBytes, char* apBytes) const = 0;

    template <class T>
    BSStorageDefs::ErrorCode LoadData(T& arData) const {
        T kData;
        BSStorageDefs::ErrorCode eResult = Read(sizeof(T), reinterpret_cast<char*>(&kData));
        if (eResult == BSStorageDefs::kSuccess)
            arData = kData;
        return eResult;
    }

    volatile unsigned int uiRefCount;
    BSStorageDefs::StreamBuffer* pStreamBuffer;
    bool UseStreamBuffer;
};

namespace BSScript {
class IVMSaveLoadInterface;
struct IHandleReaderWriter;
class IVirtualMachine;
}

namespace GameScript {
namespace Internal {
class LOSEventData {
public:
    virtual ~LOSEventData();
    // Q14: noalias on LoadAndCreate keeps spEvent in a register through the array add (no reload, no null test).
    __declspec(noalias) static bool LoadAndCreate(const BSStorage& aStorage, const BSScript::IVMSaveLoadInterface& aSaveLoadInterface, const BSScript::IHandleReaderWriter& aHandleReaderWriter, unsigned short aLoadedVersion, BSScript::IVirtualMachine& arVM, BSTSmartPointer<LOSEventData>& arspData);
    volatile unsigned int uiRefCount;
};
}

class LOSEventHandler {
public:
    virtual ~LOSEventHandler();
    bool LoadGame(const BSScript::IVMSaveLoadInterface& aSaveLoadInterface, const BSScript::IHandleReaderWriter& aHandleReaderWriter, unsigned short aLoadedVersion, const BSStorage& aStorage, bool& arDataValid);
private:
    uint64_t singleton;
    BSTSmartPointer<BSScript::IVirtualMachine> pVM;
    mutable BSSpinLock LOSLock;
    BSTArray<BSTSmartPointer<Internal::LOSEventData> > LOSEventA;
    uint32_t uiNextLOSEventToCheck;
};
}

// src: PC_PDB_2019 0x141330490
bool GameScript::LOSEventHandler::LoadGame(const BSScript::IVMSaveLoadInterface& aSaveLoadInterface, const BSScript::IHandleReaderWriter& aHandleReaderWriter, unsigned short aLoadedVersion, const BSStorage& aStorage, bool& arDataValid) {
    AutoMemContext kContext(kScriptContext);
    BSAutoLock<BSSpinLock> kLocker(LOSLock);
    uint32_t uiNumEvents = 0;
    bool bResult = aStorage.LoadData(uiNumEvents) == BSStorageDefs::kSuccess;
    for (uint32_t i = 0; i < uiNumEvents && bResult; ++i) {
        BSTSmartPointer<Internal::LOSEventData> spdata;
        bResult = Internal::LOSEventData::LoadAndCreate(aStorage, aSaveLoadInterface, aHandleReaderWriter, aLoadedVersion, *pVM, spdata);
        if (spdata)
            LOSEventA.Add(spdata);
        else
            arDataValid = false;
    }
    return bResult;
}
}   // namespace ns_GameScript_LOSEventHandler_LoadGame
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x141330690  game/script/eventhandlers/BGSGameScriptLOSEventHandler.cpp:754
namespace ns_GameScript_LOSEventHandler_RegisterForDetectGainLOSEvent {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

namespace BSScript { class Object; }
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class P>
class BSTSmartPointer
{
public:
    T* pPtr;
};

namespace GameScript {

class LOSEventHandler
{
public:
    void RegisterForDetectGainLOSEvent(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& apObject, unsigned __int64 aViewer, unsigned __int64 aTarget);

private:
    void RegisterForDetectLOSEventsImpl(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& apObject, unsigned __int64 aViewer, unsigned __int64 aTarget, unsigned char abLoseLOS);

    void* vtable;                   // 0x00
    char pad08[0x18 - 0x8];
    BSSpinLock LOSLock;             // 0x18
};

// src: PC_PDB_2019 0x141330690
void LOSEventHandler::RegisterForDetectGainLOSEvent(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& apObject, unsigned __int64 aViewer, unsigned __int64 aTarget)
{
    ScopedMemoryContext scope(0x12);
    BSAutoLock<BSSpinLock> guard(LOSLock);
    RegisterForDetectLOSEventsImpl(apObject, aViewer, aTarget, 0);
}

}
}   // namespace ns_GameScript_LOSEventHandler_RegisterForDetectGainLOSEvent

// @f4 0x141330750  game/script/eventhandlers/BGSGameScriptLOSEventHandler.cpp:765
namespace ns_GameScript_LOSEventHandler_RegisterForDetectLostLOSEvent {
extern __declspec(thread) uint32_t etMemContextS;

struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t a_context) : saved(etMemContextS) { etMemContextS = a_context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

namespace BSScript { class Object; }
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager> class BSTSmartPointer { public: T* ptr; };
typedef BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> ObjectPtr;

namespace GameScript {
class LOSEventHandler {
public:
    void RegisterForDetectLostLOSEvent(const ObjectPtr& apObject, uint64_t aViewer, uint64_t aTarget);

private:
    void RegisterForDetectLOSEventsImpl(const ObjectPtr& apObject, uint64_t a_viewer, uint64_t a_target, uint8_t a_kind);

public:
    uint8_t unk00[0x18];
    BSSpinLock lock;          // +0x18
};
}

// src: PC_PDB_2019 0x141330750
// Registers the object for "lost line of sight" events (kind 1), under the lock, with the memory context set to 0x12.
void GameScript::LOSEventHandler::RegisterForDetectLostLOSEvent(const ObjectPtr& apObject, uint64_t aViewer, uint64_t aTarget)
{
    MemoryContextScope context(0x12);
    BSAutoLock<BSSpinLock> guard(lock);
    RegisterForDetectLOSEventsImpl(apObject, aViewer, aTarget, 1);
}
}   // namespace ns_GameScript_LOSEventHandler_RegisterForDetectLostLOSEvent

// @f4 0x1413308f0  game/script/eventhandlers/BGSGameScriptLOSEventHandler.cpp:791
namespace ns_GameScript_LOSEventHandler_RegisterForDirectLostLOSEvent {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

// Sets the thread's memory context for its scope.
struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

// Holds the spin lock for its scope.
struct BSAutoLock
{
    explicit BSAutoLock(BSSpinLock* lock) throw() : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock() throw()
    {
        if (lock)
        {
            uint32_t expected = lock->lockCount;
            uint32_t count = expected - 1;
            if (count == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, count, expected);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

struct LOSEventHandler
{
    void* vtable;                   // 0x00
    char pad08[0x18 - 0x8];
    BSSpinLock lock;                // 0x18

    void GameScript_LOSEventHandler_RegisterForDirectLostLOSEvent(void* a, void* b, void* c, void* d, void* e);
};

void GameScript_LOSEventHandler_RegisterForDirectLOSEventsImpl(LOSEventHandler* self, void* a, void* b, void* c, void* d, void* e, bool flag);

void LOSEventHandler::GameScript_LOSEventHandler_RegisterForDirectLostLOSEvent(void* apObject, void* aViewer, void* asSourceNode, void* aTarget, void* asTargetNode)
{
    ScopedMemoryContext memoryContext(0x12);
    BSAutoLock guard(&lock);
    GameScript_LOSEventHandler_RegisterForDirectLOSEventsImpl(this, apObject, aViewer, asSourceNode, aTarget, asTargetNode, true);
}
}   // namespace ns_GameScript_LOSEventHandler_RegisterForDirectLostLOSEvent

// @f4 0x141330a90  game/script/eventhandlers/BGSGameScriptLOSEventHandler.cpp:815
namespace ns_GameScript_LOSEventHandler_UnregisterForAllLOSEvents {
extern __declspec(thread) uint32_t etMemContextS;

struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t a_context) : saved(etMemContextS) { etMemContextS = a_context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

struct Set {
    void BSTArray_ConditionalRemove_lambda_f551695a(void* const& a_match, bool a_flag);   // ConditionalRemove<lambda>
};

namespace BSScript { class Object; }
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager> class BSTSmartPointer { public: T* ptr; };

namespace GameScript {
class LOSEventHandler {
public:
    void UnregisterForAllLOSEvents(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& apObject);

    uint8_t unk00[0x18];
    BSSpinLock lock;          // +0x18
    Set entries;    // +0x20
};
}

// src: PC_PDB_2019 0x141330a90
// Removes every line-of-sight registration of the object, under the lock, with the memory context set to 0x12.
void GameScript::LOSEventHandler::UnregisterForAllLOSEvents(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& apObject)
{
    MemoryContextScope context(0x12);
    BSAutoLock<BSSpinLock> guard(lock);
    void* key = const_cast<void*>(static_cast<const void*>(&apObject));
    entries.BSTArray_ConditionalRemove_lambda_f551695a(key, true);
}
}   // namespace ns_GameScript_LOSEventHandler_UnregisterForAllLOSEvents

// @f4 0x141330b30  game/script/eventhandlers/BGSGameScriptLOSEventHandler.cpp:828
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_GameScript_LOSEventHandler_ForceReleaseObject {
// LOSEventHandler::ForceReleaseObject: drops every line-of-sight event that involves the object (an inlined ConditionalRemove with a lambda).
#define BSTARRAY_SPECIAL_MEMBERS

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }

    T* pPtr;
};

namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

template <class T>
class BSTArrayIterator : public BSTIteratorBase
{
public:
    explicit BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    // The iterator to an index (null in an empty array).
    template <class Array>
    BSTArrayIterator(Array& arArray, uint32_t auiIndex)
    {
        if (!arArray.size)
            pEntry = 0;
        else
            pEntry = static_cast<T*>(arArray.data) + auiIndex;
    }
    T& operator*() const { return *pEntry; }
    BSTArrayIterator& operator++()
    {
        ++pEntry;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pEntry != arOther.pEntry; }

    T* pEntry;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    void Remove(uint32_t auiIndex, uint32_t auiCount);   // out of line for this element type

    // Removes every item the functor marks, until it says stop.
    template <class F>
    void ConditionalRemove(F& aFunctor, bool abRemoveFast)
    {
        iterator it = begin();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        while (it != end() && eResult == BSContainer::kContinue)
        {
            bool bshouldDelete = false;
            eResult = aFunctor(*it, bshouldDelete);
            if (bshouldDelete)
            {
                if (abRemoveFast)
                    it = RemoveFast(it);
                else
                    it = RemoveAt(it);
            }
            else
            {
                ++it;
            }
        }
    }

    void RemoveFast(uint32_t auiIndex, uint32_t auiCount);   // out of line for this element type
    iterator RemoveFast(iterator aIter)
    {
        const uint32_t uiIndex = static_cast<uint32_t>(aIter.pEntry - static_cast<T*>(this->data));
        RemoveFast(uiIndex, 1);
        return iterator(*this, uiIndex);
    }

    // Removes the item at the iterator, keeping the order; gives the iterator to the item now at its place.
    iterator RemoveAt(iterator aIter)
    {
        const uint32_t uiIndex = static_cast<uint32_t>(aIter.pEntry - static_cast<T*>(this->data));
        Remove(uiIndex, 1);
        return iterator(*this, uiIndex);
    }
};

namespace BSScript
{
    class IVirtualMachine;
}

namespace GameScript
{
    namespace Internal
    {
        class LOSEventData
        {
        public:
            uint64_t uiUnk00;
            uint64_t uiUnk08;
            uint64_t uiUnk10;
            uint64_t uiObjectA;     // 18
            uint64_t uiObjectB;     // 20
        };
    }

    // The closure of the release lambda (captures the object by value).
    struct ReleaseObjectFunctor
    {
        uint64_t uiObject;

        BSContainer::ForEachResult operator()(BSTSmartPointer<Internal::LOSEventData>& aspData, bool& abShouldDelete) const
        {
            if (aspData && (aspData->uiObjectA == uiObject || aspData->uiObjectB == uiObject))
                abShouldDelete = true;
            return BSContainer::kContinue;
        }
    };

    // src: PC_PDB_2019 (class GameScript::LOSEventHandler, 0x40 bytes)
    class LOSEventHandler
    {
    public:
        virtual ~LOSEventHandler();

        void ForceReleaseObject(uint64_t aObject);

        char cSingletonBase;                                                        // 08 BSTSingletonSDM
        BSTSmartPointer<BSScript::IVirtualMachine> pVM;                             // 10
        BSSpinLock LOSLock;                                                    // 18
        BSTArray<BSTSmartPointer<Internal::LOSEventData>, BSTArrayHeapAllocator> LOSEventA;   // 20
        unsigned int uiNextLOSEventToCheck;                                         // 38
    };

    // src: PC_PDB_2019 0x141330b30
    void LOSEventHandler::ForceReleaseObject(uint64_t aObject)
    {
        BSAutoLock<BSSpinLock> kLock(LOSLock);
        ReleaseObjectFunctor kFunctor = { aObject };
        LOSEventA.ConditionalRemove(kFunctor, false);
    }
}
}   // namespace ns_GameScript_LOSEventHandler_ForceReleaseObject
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x141330c50  game/script/eventhandlers/BGSGameScriptLOSEventHandler.cpp:841
namespace ns_GameScript_LOSEventHandler_HandleChanged {

template <class T>
struct PtrArray {
    BSTArrayIterator<T> begin()
    {
        T* first = 0;
        if (size) {
            first = data;
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (!size) {
            last = 0;
        } else {
            last = data + size;
        }
        return BSTArrayIterator<T>(last);
    }

    T* data;
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;
};

struct Registration {
    uint8_t unk00[0x18];
    uint64_t first;     // +0x18
    uint64_t second;    // +0x20
};

namespace GameScript {
class LOSEventHandler {
public:
    void HandleChanged(uint64_t aOldHandle, uint64_t aNewHandle);

    uint8_t unk00[0x18];
    BSSpinLock lock;                                    // +0x18
    PtrArray<Registration*> registrations;   // +0x20
};
}

// src: PC_PDB_2019 0x141330c50
// Swaps every use of the old handle for the new one in the line-of-sight registrations, under the lock.
void GameScript::LOSEventHandler::HandleChanged(uint64_t aOldHandle, uint64_t aNewHandle)
{
    BSAutoLock<BSSpinLock> guard(lock);
    for (Registration* registration : registrations) {
        if (registration) {
            if (registration->first == aOldHandle) {
                registration->first = aNewHandle;
            }
            if (registration->second == aOldHandle) {
                registration->second = aNewHandle;
            }
        }
    }
}
}   // namespace ns_GameScript_LOSEventHandler_HandleChanged

// @f4 0x141330d20  game/script/eventhandlers/BGSGameScriptLOSEventHandler.cpp:854
namespace ns_GameScript_LOSEventHandler_DumpLOSInfoToLog {
// BSScript::ICachedErrorMessage built by hand: the lambda functor vtables are data.
struct CachedErrorMessage {
  const void *vftable;
  const void *Functor;
  BSFixedString sCachedValue;
};

extern void BSScript_ICachedErrorMessage_ctor(CachedErrorMessage *apThis); // ICachedErrorMessage ctor
extern void BSScript_ICachedErrorMessage_dtor(CachedErrorMessage *apThis); // ICachedErrorMessage dtor
extern void BSFixedString_ctor(BSFixedString *apThis);      // BSFixedString ctor
extern void BSFixedString_dtor(BSFixedString *apThis);      // BSFixedString dtor

// CachedErrorMessageImpl<const char*> vtable
extern const void *BSScript_Internal_CachedErrorMessageImpl_char_vftable;
// CachedErrorMessageImpl<lambda> vtable (one registration)
extern const void *BSScript_Internal_CachedErrorMessageImpl_lambda_5ae089e4_vftable;

struct IVirtualMachine {
  void **__vftable;
};

namespace GameScript {
namespace Internal {
struct LOSEventData;
}

struct LOSEventPtr {
  Internal::LOSEventData *pData;
};

struct LOSEventArray : BSTArrayHeapAllocator, BSTArrayBase {
  struct const_iterator {
    const LOSEventPtr *current;
    const_iterator(const LOSEventPtr *p) : current(p) {}
    const LOSEventPtr &operator*() const { return *current; }
    const_iterator &operator++() { ++current; return *this; }
    bool operator!=(const const_iterator &other) const { return current != other.current; }
  };
  const_iterator begin() const { return !size ? 0 : static_cast<LOSEventPtr *>(data); }
  const_iterator end() const { return !size ? 0 : static_cast<LOSEventPtr *>(data) + size; }
};

class LOSEventHandler {
public:
  virtual ~LOSEventHandler();
  void *singleton;
  IVirtualMachine *pVM;
  mutable BSSpinLock LOSLock;
  LOSEventArray LOSEventA;
  unsigned int uiNextLOSEventToCheck;

  void DumpLOSInfoToLog() const;
};

struct DumpClosure {
  const LOSEventPtr *pEvent;
  const LOSEventHandler *pHandler;
};

typedef void (*TraceFn)(IVirtualMachine *, const CachedErrorMessage *, int);

// src: PC_PDB_2019 0x141330d20
void LOSEventHandler::DumpLOSInfoToLog() const {
  BSAutoLock<BSSpinLock> locker(LOSLock);
  {
    IVirtualMachine *vm = pVM;
    CachedErrorMessage msg;
    BSScript_ICachedErrorMessage_ctor(&msg);
    msg.vftable = &BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    msg.Functor = "LOS registrations:";
    BSFixedString_ctor(&msg.sCachedValue);
    ((TraceFn)vm->__vftable[61])(vm, &msg, 0);
    BSFixedString_dtor(&msg.sCachedValue);
    BSScript_ICachedErrorMessage_dtor(&msg);
  }
  for (LOSEventArray::const_iterator it = LOSEventA.begin(), end = LOSEventA.end(); it != end; ++it) {
    if ((*it).pData) {
      IVirtualMachine *vm = pVM;
      DumpClosure closure;
      closure.pEvent = &*it;
      closure.pHandler = this;
      CachedErrorMessage msg;
      BSScript_ICachedErrorMessage_ctor(&msg);
      msg.vftable = &BSScript_Internal_CachedErrorMessageImpl_lambda_5ae089e4_vftable;
      msg.Functor = &closure;
      BSFixedString_ctor(&msg.sCachedValue);
      ((TraceFn)vm->__vftable[61])(vm, &msg, 0);
      BSFixedString_dtor(&msg.sCachedValue);
      BSScript_ICachedErrorMessage_dtor(&msg);
    }
  }
}
} // namespace GameScript
}   // namespace ns_GameScript_LOSEventHandler_DumpLOSInfoToLog

// @f4 0x141330eb0  game/script/eventhandlers/BGSGameScriptLOSEventHandler.cpp:875
#pragma push_macro("VSLOT")
namespace ns_GameScript_LOSEventHandler_DumpEventInformationToLog {
// GameScript::LOSEventHandler::DumpEventInformationToLog: builds the indented line prefix ("%s\t"), logs the
// handler line through a cached error message (severity kInfo), then under LOSLock asks every LOS event to dump
// itself with that prefix, the VM's object handle policy and the logger.
// No exception frame in the game: builds without /EHsc. Types follow the matched PreSave 0x141330230 (BSTArray
// iterators as single-return ternaries, empty test first).
// Q14: CachedErrorMessageImpl<lambda_072ca50fef522dae621eda4732773008>'s vtable cannot bind by name (VC2012 lambda
// hashes depend on the source path), so a novtable stand-in installs extern BSScript_Internal_CachedErrorMessageImpl_lambda_072ca50f_vftable as the vptr (user OK 2026-12-03).

namespace BSStringPool {
class Entry;
}

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();

    BSStringPool::Entry* pData;
};



struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
    T* ptr;
public:
    T* operator->() const { return ptr; }
    T& operator*() const { return *ptr; }
    operator bool() const { return ptr != 0; }
};


template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayConstIterator<T> const_iterator;
    bool empty() const { return size == 0; }
    const_iterator begin() const {
        return const_iterator(empty() ? 0 : static_cast<const T*>(this->data));
    }
    const_iterator end() const {
        return const_iterator(empty() ? 0 : static_cast<const T*>(this->data) + size);
    }
};

namespace BSScript {
class ICachedErrorMessage {
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMessage(BSFixedString& arMessage) const = 0;
};

namespace Internal {
template <class T>
class __declspec(novtable) CachedErrorMessageVtable : public ICachedErrorMessage {
protected:
    // Q14: stand-in vptr store for the lambda-named vtable (see file header)
    CachedErrorMessageVtable() { *reinterpret_cast<const void* const**>(this) = T::Vtable(); }
};

template <class T>
class __declspec(novtable) CachedErrorMessageImpl : public CachedErrorMessageVtable<T> {
public:
    CachedErrorMessageImpl(const T& arFunctor) : rFunctor(arFunctor) {}
    virtual void GetErrorMessage(BSFixedString& arMessage) const;

    const T& rFunctor;                     // 08
    mutable BSFixedString sCachedMessage;  // 10
};
}

class ErrorLogger {
public:
    enum Severity { kInfo = 0, kWarning, kError, kFatal };

    template <class T>
    void PostError(const T& arFunctor, Severity aeSeverity) {
        PostCachedError(Internal::CachedErrorMessageImpl<T>(arFunctor), aeSeverity);
    }

private:
    void PostCachedError(const ICachedErrorMessage& arError, Severity aeSeverity);
};

class IObjectHandlePolicy;

class IVirtualMachine {
public:
#define VSLOT(n) virtual void VirtualSlot##n();
    VSLOT(0) VSLOT(1) VSLOT(2) VSLOT(3) VSLOT(4) VSLOT(5) VSLOT(6) VSLOT(7) VSLOT(8) VSLOT(9)
    VSLOT(10) VSLOT(11) VSLOT(12) VSLOT(13) VSLOT(14) VSLOT(15) VSLOT(16) VSLOT(17) VSLOT(18) VSLOT(19)
    VSLOT(20) VSLOT(21) VSLOT(22) VSLOT(23) VSLOT(24) VSLOT(25) VSLOT(26) VSLOT(27) VSLOT(28) VSLOT(29)
    VSLOT(30) VSLOT(31) VSLOT(32) VSLOT(33) VSLOT(34) VSLOT(35) VSLOT(36) VSLOT(37) VSLOT(38) VSLOT(39)
    VSLOT(40) VSLOT(41) VSLOT(42) VSLOT(43) VSLOT(44) VSLOT(45) VSLOT(46) VSLOT(47) VSLOT(48) VSLOT(49)
    VSLOT(50)
#undef VSLOT
    virtual IObjectHandlePolicy& GetObjectHandlePolicy() const = 0;   // +0x198
};
}

extern const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_072ca50f_vftable[];   // vtable of CachedErrorMessageImpl<lambda_072ca50fef522dae621eda4732773008>

namespace GameScript {
namespace Internal {
class LOSEventData {
public:
    virtual ~LOSEventData();
    virtual void Unk01() = 0;
    virtual void Unk02() = 0;
    virtual void Unk03() = 0;
    virtual void Unk04() = 0;
    virtual void Unk05() = 0;
    virtual void DumpEventInformationToLog(const char* apLinePrefix, unsigned __int64 aObject, const BSFixedString& aScriptName,
                                           BSScript::IObjectHandlePolicy& arPolicy, BSScript::ErrorLogger& arLogger) const = 0;   // +0x30
};
}

class LOSEventHandler {
public:
    virtual ~LOSEventHandler();
    void DumpEventInformationToLog(const char* apLinePrefix, unsigned __int64 aObject, const BSFixedString& aScriptName, BSScript::ErrorLogger& arLogger) const;
private:
    uint64_t singleton;
    BSTSmartPointer<BSScript::IVirtualMachine> pVM;
    mutable BSSpinLock LOSLock;
    BSTArray<BSTSmartPointer<Internal::LOSEventData> > LOSEventA;
    uint32_t uiNextLOSEventToCheck;
};

// the log lambda's closure: [apLinePrefix]
struct DumpEventInformationClosure {
    const char* apLinePrefix;
    static const void* const* Vtable() { return BSScript_Internal_CachedErrorMessageImpl_lambda_072ca50f_vftable; }
};
}

// src: PC_PDB_2019 0x141330eb0
void GameScript::LOSEventHandler::DumpEventInformationToLog(const char* apLinePrefix, unsigned __int64 aObject, const BSFixedString& aScriptName, BSScript::ErrorLogger& arLogger) const {
    BSStringT<char, 64, FixedLengthMemoryManagementPol> indentedPrefix;
    indentedPrefix.SPrintF("%s\t", apLinePrefix);
    DumpEventInformationClosure kFunctor = { apLinePrefix };
    arLogger.PostError(kFunctor, BSScript::ErrorLogger::kInfo);
    BSAutoLock<BSSpinLock> kLocker(LOSLock);
    for (auto& spEvent : LOSEventA) {
        if (spEvent)
            spEvent->DumpEventInformationToLog(indentedPrefix.c_str(), aObject, aScriptName, pVM->GetObjectHandlePolicy(), arLogger);
    }
}
}   // namespace ns_GameScript_LOSEventHandler_DumpEventInformationToLog
#pragma pop_macro("VSLOT")

// @f4 0x141331080  game/script/eventhandlers/BGSGameScriptLOSEventHandler.cpp:903
namespace ns_GameScript_LOSEventHandler_RegisterForDetectLOSEventsImpl {
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" uint64_t MemoryManager_Instance_cbuffer;
extern "C" void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;

struct FuncObject {
    virtual void unk00(uint32_t freeMemory) = 0;
    long refCount;
};

struct ArrayHolder {
    FuncObject** items;
    uint32_t capacity;
    uint32_t unk0c;
    BSTArrayBase base;
};

struct LOSEventHandler {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t pVM;
    uint64_t LOSLock;
    ArrayHolder LOSEventA;
    void RegisterForDetectLOSEventsImpl(FuncObject* func, void* aViewer, void* aTarget, uint8_t aeType);
};

struct CallArgs {
    FuncObject* func;
    void** arg3;
    void** arg4;
    uint8_t* arg5;
    bool* handled;
};

struct AllocatorFunctor {
    void* unk00;
    BSTArrayHeapAllocator* allocator;
};

extern "C" void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
extern "C" void* MemoryManager_Allocate(uint64_t* heap, size_t size, uint32_t alignment, bool aligned);
extern "C" void BSTArray_ConditionalRemove_lambda_c89ef14c(ArrayHolder* holder, CallArgs* args, bool flag);
extern "C" FuncObject* GameScript_Internal_LOSDetectionEventData_ctor(void* memory, FuncObject* func,
                                               void* arg3, void* arg4, uint32_t arg5);

struct LocalRef {
    FuncObject* object;

    explicit LocalRef(FuncObject* obj) : object(obj) {
        if (object)
            _InterlockedIncrement(&object->refCount);
    }
    ~LocalRef() {
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            object->unk00(1);
    }
};

void LOSEventHandler::RegisterForDetectLOSEventsImpl(FuncObject* apObject,
                   void* aViewer, void* aTarget, uint8_t aeType)
{
    if (aeType >= 2)
        return;

    bool bfound = false;
    CallArgs args;
    args.func = apObject;
    args.arg3 = &aViewer;
    args.arg4 = &aTarget;
    args.arg5 = &aeType;
    args.handled = &bfound;

    ArrayHolder* holder = &LOSEventA;
    BSTArray_ConditionalRemove_lambda_c89ef14c(holder, &args, true);
    if (bfound)
        return;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x30, 0, false);
    FuncObject* created = memory ? GameScript_Internal_LOSDetectionEventData_ctor(memory, apObject, aViewer, aTarget, aeType) : 0;
    LocalRef localRef(created);

    AllocatorFunctor functor;
    functor.unk00 = &BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.allocator = reinterpret_cast<BSTArrayHeapAllocator*>(holder);
    uint32_t index = holder->base.AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&functor), holder->capacity, 8);

    if (index != (uint32_t)-1)
    {
        FuncObject** slot = &holder->items[index];
        if (slot)
        {
            *slot = created;
            if (created)
                _InterlockedIncrement(&created->refCount);
        }
    }
}
}   // namespace ns_GameScript_LOSEventHandler_RegisterForDetectLOSEventsImpl

// @f4 0x141331500  game/script/eventhandlers/BGSGameScriptLOSEventHandler.cpp:290
namespace ns_GameScript_Internal_LOSEventData_LoadAndCreate {
// src: PC_PDB_2019 0x141331500
// GameScript::Internal::LOSEventData::LoadAndCreate

extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_4713f507_vftable[];

void MemoryManager_UpdateInitState(void* manager, uint32_t* initState);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);
void BSScript_ICachedErrorMessage_ctor(void* message);
void BSScript_ICachedErrorMessage_dtor(void* message);
void BSFixedString_ctor(void* string);
void BSFixedString_dtor(void* string);

inline void* AllocateGameMemory(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}


// Reads one value; leaves it unchanged when the read fails.
template <class T>
inline bool LoadValue(const BSStorage& storage, T& value)
{
    T loaded;
    int32_t error = storage.Read(sizeof(T), &loaded);
    if (error == 0)
    {
        value = loaded;
    }
    return error == 0;
}

// A cached error message whose text is built on demand from a captured event type.
struct EventTypeErrorMessage
{
    const void* const* vftable;
    const uint8_t* const* eventType;
    BSFixedString text;
};

namespace BSScript
{
    class IVMSaveLoadInterface;
    struct IHandleReaderWriter;

    class IVirtualMachine
    {
    public:
        virtual void Unk000();
        virtual void Unk008();
        virtual void Unk010();
        virtual void Unk018();
        virtual void Unk020();
        virtual void Unk028();
        virtual void Unk030();
        virtual void Unk038();
        virtual void Unk040();
        virtual void Unk048();
        virtual void Unk050();
        virtual void Unk058();
        virtual void Unk060();
        virtual void Unk068();
        virtual void Unk070();
        virtual void Unk078();
        virtual void Unk080();
        virtual void Unk088();
        virtual void Unk090();
        virtual void Unk098();
        virtual void Unk0A0();
        virtual void Unk0A8();
        virtual void Unk0B0();
        virtual void Unk0B8();
        virtual void Unk0C0();
        virtual void Unk0C8();
        virtual void Unk0D0();
        virtual void Unk0D8();
        virtual void Unk0E0();
        virtual void Unk0E8();
        virtual void Unk0F0();
        virtual void Unk0F8();
        virtual void Unk100();
        virtual void Unk108();
        virtual void Unk110();
        virtual void Unk118();
        virtual void Unk120();
        virtual void Unk128();
        virtual void Unk130();
        virtual void Unk138();
        virtual void Unk140();
        virtual void Unk148();
        virtual void Unk150();
        virtual void Unk158();
        virtual void Unk160();
        virtual void Unk168();
        virtual void Unk170();
        virtual void Unk178();
        virtual void Unk180();
        virtual void Unk188();
        virtual void Unk190();
        virtual void Unk198();
        virtual void Unk1A0();
        virtual void Unk1A8();
        virtual void Unk1B0();
        virtual void Unk1B8();
        virtual void Unk1C0();
        virtual void Unk1C8();
        virtual void Unk1D0();
        virtual void Unk1D8();
        virtual void Unk1E0();
        virtual void PostError(const EventTypeErrorMessage& message, int32_t severity);
    };
}

class ScriptObject;

class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : refCount(0) {}

    long refCount;
};

template <class T>
struct BSTSmartPointer
{
    BSTSmartPointer() : pointer(0) {}

    T* pointer;

    void operator=(T* other)
    {
        T* previous = pointer;
        if (other != previous)
        {
            if (other)
            {
                _InterlockedIncrement(&other->refCount);
            }
            pointer = other;
            if (previous && _InterlockedDecrement(&previous->refCount) == 0)
            {
                previous->Destroy(1);
            }
        }
    }

    void Reset()
    {
        T* previous = pointer;
        if (previous)
        {
            pointer = 0;
            if (!_InterlockedDecrement(&previous->refCount))
            {
                previous->Destroy(1);
            }
        }
    }
};


namespace GameScript
{
    namespace Internal
    {
        class LOSEventData : public BSIntrusiveRefCounted
        {
        public:
            LOSEventData() : viewerHandle(0), targetHandle(0), eventType(0) {}

            virtual void Destroy(uint32_t flags);
            virtual void Unk08();
            virtual void Unk10();
            virtual void Unk18();
            virtual void Unk20();
            virtual void Unk28();
            virtual void Unk30();
            virtual bool Load(const BSStorage& storage, const BSScript::IVMSaveLoadInterface& saveLoadInterface,
                              const BSScript::IHandleReaderWriter& handleReaderWriter, uint16_t loadedVersion,
                              BSScript::IVirtualMachine& vm);

            static void* operator new(size_t size) { return AllocateGameMemory(size); }
            static void* operator new(size_t, void* memory) { return memory; }
            static void operator delete(void*, void*) {}
            static void operator delete(void* memory);

            BSTSmartPointer<ScriptObject> object;
            uint64_t viewerHandle;
            uint64_t targetHandle;
            int32_t eventType;

            static bool LoadAndCreate(const BSStorage& storage, const BSScript::IVMSaveLoadInterface& saveLoadInterface,
                                      const BSScript::IHandleReaderWriter& handleReaderWriter, uint16_t loadedVersion,
                                      BSScript::IVirtualMachine& vm, BSTSmartPointer<LOSEventData>& newData);
        };

        class LOSDetectionEventData : public LOSEventData
        {
        public:
            LOSDetectionEventData() {}

            virtual void Destroy(uint32_t flags);
            virtual bool Load(const BSStorage& storage, const BSScript::IVMSaveLoadInterface& saveLoadInterface,
                              const BSScript::IHandleReaderWriter& handleReaderWriter, uint16_t loadedVersion,
                              BSScript::IVirtualMachine& vm);
        };

        class LOSDirectEventData : public LOSEventData
        {
        public:
            LOSDirectEventData();

            virtual void Destroy(uint32_t flags);
            virtual bool Load(const BSStorage& storage, const BSScript::IVMSaveLoadInterface& saveLoadInterface,
                              const BSScript::IHandleReaderWriter& handleReaderWriter, uint16_t loadedVersion,
                              BSScript::IVirtualMachine& vm);

            uint64_t sourceHandle;
            uint64_t lineOfSight;
        };

        bool LOSEventData::LoadAndCreate(const BSStorage& aStorage, const BSScript::IVMSaveLoadInterface& aSaveLoadInterface,
                                         const BSScript::IHandleReaderWriter& aHandleReaderWriter, uint16_t aLoadedVersion,
                                         BSScript::IVirtualMachine& arVM, BSTSmartPointer<LOSEventData>& arNewData)
        {
            uint8_t uctype;
            bool result = LoadValue(aStorage, uctype);
            if (uctype >= 2)
            {
                const uint8_t* capturedType = &uctype;
                EventTypeErrorMessage message;
                BSScript_ICachedErrorMessage_ctor(&message);
                message.vftable = BSScript_Internal_CachedErrorMessageImpl_lambda_4713f507_vftable;
                message.eventType = &capturedType;
                BSFixedString_ctor(&message.text);
                arVM.PostError(message, 2);
                BSFixedString_dtor(&message.text);
                BSScript_ICachedErrorMessage_dtor(&message);
                result = false;
            }
            else if (result)
            {
                LOSEventData* created;
                if (uctype == 0)
                {
                    created = new LOSDetectionEventData;
                }
                else if (uctype == 1)
                {
                    if (MemoryManager_Instance_uiinitFence != 2)
                    {
                        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    }
                    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(LOSDirectEventData), 0, false);
                    created = new (memory) LOSDirectEventData;
                }
                else
                {
                    goto unknownType;
                }
                arNewData = created;
            unknownType:
                if (arNewData.pointer)
                {
                    result = arNewData.pointer->Load(aStorage, aSaveLoadInterface, aHandleReaderWriter, aLoadedVersion, arVM);
                    if (!arNewData.pointer->object.pointer)
                    {
                        arNewData.Reset();
                    }
                }
            }
            return result;
        }
    }
}
}   // namespace ns_GameScript_Internal_LOSEventData_LoadAndCreate

// @f4 0x141331780  game/script/eventhandlers/BGSGameScriptLOSEventHandler.cpp:334
namespace ns_GameScript_Internal_LOSEventData_Load {
// GameScript::Internal::LOSEventData::Load (0x141331780)
// src: PC_PDB_2019 (GameScript::Internal::LOSEventData::Load, GameScript::ReadFormIDFromSave,
//      GameScript::HandlePolicy::GetHandleForFormID, BSScript::Object, BSScript::ICachedErrorMessage,
//      BSScript::IVMSaveLoadInterface, BSScript::IHandleReaderWriter, BSScript::IVirtualMachine,
//      BSStorage, BSFixedString, MemoryManager)

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();

    void* pData;
};

class BSStorage {
public:
    virtual void v0();
    virtual void GetSize();
    virtual void GetPosition();
    virtual void Seek();
    virtual uint32_t Read(uint32_t a_numBytes, void* a_buf) const;
};

namespace BSScript {
    class Object {
    public:
        ~Object();
        uint32_t DecRef();
    };

    class ICachedErrorMessage {
    public:
        ICachedErrorMessage();
        virtual ~ICachedErrorMessage();
    };

    class IVMSaveLoadInterface {
    public:
        virtual void v0();
        virtual void GetSize();
        virtual void GetPosition();
        virtual void Seek();
        virtual void v4();
        virtual void v5();
        virtual void v6();
        virtual void v7();
        virtual void v8();
        virtual void v9();
        virtual void v10();
        virtual bool GetReadableObject(uint64_t a_handle, Object*& a_outObj) const;
    };

    struct IHandleReaderWriter {
        virtual void v0();
        virtual void GetSize();
        virtual void GetPosition();
        virtual bool ParseHandle(const BSStorage& a_storage, uint64_t& a_outHandle) const;
    };

    class IVirtualMachine {
    public:
        virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
        virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
        virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
        virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
        virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
        virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
        virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
        virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
        virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
        virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
        virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
        virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
        virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51();
        virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55();
        virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
        virtual void v60();
        virtual void ReportError(const ICachedErrorMessage& a_msg, uint32_t a_severity);
    };
}

extern "C" {
    // src: PC_PDB_2019 (BSScript::Internal::CachedErrorMessageImpl<lambda>::vftable)
    extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_89635543_vftable[];
}

namespace {
    struct HandleRefCapture {
        const uint64_t* handle;
    };

    struct CachedErrorMessageBase {
        BSScript::ICachedErrorMessage base;

        CachedErrorMessageBase()
            : base()
        {
            *reinterpret_cast<void**>(&base) = BSScript_Internal_CachedErrorMessageImpl_lambda_89635543_vftable;
        }
    };

    struct CachedErrorMessageStub {
        CachedErrorMessageBase base;
        const HandleRefCapture* capture;
        BSFixedString cachedMessage;

        CachedErrorMessageStub(const HandleRefCapture& a_capture)
            : base()
            , capture(&a_capture)
            , cachedMessage()
        {}
    };
}

namespace GameScript {
    bool ReadFormIDFromSave(const BSStorage& a_storage, uint32_t& a_formID);

    class HandlePolicy {
    public:
        static uint64_t GetHandleForFormID(uint32_t a_formID);
    };

    namespace Internal {
        class LOSEventData {
        public:
            uint64_t unk08;
            BSScript::Object* object;
            uint64_t viewerHandle;
            uint64_t targetHandle;
            uint32_t eventType;

        protected:
            virtual bool Load(
                const BSStorage& a_storage,
                const BSScript::IVMSaveLoadInterface& a_saveLoad,
                const BSScript::IHandleReaderWriter& a_handleRW,
                uint16_t a_version,
                BSScript::IVirtualMachine& a_vm);
        };
    }
}

static inline bool ReadUInt64(const BSStorage& a_storage, uint64_t& a_out)
{
    uint64_t tmp;
    uint32_t err = a_storage.Read(sizeof(tmp), &tmp);
    if (err == 0) {
        a_out = tmp;
    }
    return err == 0;
}

bool GameScript::Internal::LOSEventData::Load(
    const BSStorage& a_storage,
    const BSScript::IVMSaveLoadInterface& aSaveLoadInterface,
    const BSScript::IHandleReaderWriter& aHandleReaderWriter,
    uint16_t a_version,
    BSScript::IVirtualMachine& arVM)
{
    uint64_t objHandle = 0;
    bool ok = ReadUInt64(a_storage, objHandle);

    if (a_version < 13) {
        uint32_t viewerFormID = 0;
        uint32_t targetFormID = 0;
        if (ok &&
            GameScript::ReadFormIDFromSave(a_storage, viewerFormID) &&
            GameScript::ReadFormIDFromSave(a_storage, targetFormID)) {
            viewerHandle = GameScript::HandlePolicy::GetHandleForFormID(viewerFormID);
            targetHandle = GameScript::HandlePolicy::GetHandleForFormID(targetFormID);
        } else {
            ok = false;
        }
    } else {
        if (!ok ||
            !aHandleReaderWriter.ParseHandle(a_storage, viewerHandle) ||
            !aHandleReaderWriter.ParseHandle(a_storage, targetHandle)) {
            ok = false;
        }
    }

    {
        struct { uint8_t value; } rawType;
        if (ok && a_storage.Read(1, &rawType) == 0 && rawType.value < 2) {
            eventType = rawType.value;
            ok = true;
        } else {
            ok = false;
        }
    }

    if (!aSaveLoadInterface.GetReadableObject(objHandle, object)) {
        BSScript::Object* old = object;
        if (old) {
            object = 0;
            if (old->DecRef() == 0) {
                old->~Object();
                MemoryManager::Instance().Deallocate(old, false);
            }
        }

        HandleRefCapture cap = { &objHandle };
        CachedErrorMessageStub errMsg(cap);
        arVM.ReportError(errMsg.base.base, 2);
    }

    return ok;
}
}   // namespace ns_GameScript_Internal_LOSEventData_Load

// @f4 0x141331a40  game/script/eventhandlers/BGSGameScriptLOSEventHandler.cpp:423
namespace ns_GameScript_Internal_LOSDetectionEventData_ConvertToLogMessage {
// Writes a line-of-sight detection event as a log message: the script object, the two handles, and whether
// detection was gained or lost.

// An interned string.  src: RTTI / PC_PDB_2019 (BSFixedString)
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    BSFixedString& operator=(const char* string);
    const char* QString() const;

    const char* data;
};


// src: PC_PDB_2019 (BSStringT)
template <class T, uint32_t N, class Policy>
class BSStringT : public Policy {
public:
    BSStringT() : data(0), size(0), maxSize(0) {}
    ~BSStringT() { data = 0; }

    int SPrintF(const char* format, ...);
    const T* c_str() const { return data ? data : ""; }

    T buffer[N];
    T* data;
    uint16_t size;
    uint16_t maxSize;
};

namespace BSScript {

// src: PC_PDB_2019 (BSScript::Object)
class Object {
public:
    void CastToString(char* buffer, uint32_t bufferSize, bool quoted) const;
};

// Turns object handles into text, among other things.  src: RTTI (BSScript::IObjectHandlePolicy)
class IObjectHandlePolicy {
public:
    virtual ~IObjectHandlePolicy();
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
    // src: reasoned name
    virtual void ConvertHandleToString(uint64_t handle, BSFixedString& string) const;
};

}

extern const char str_s_Viewer_s_Target_s_Detection_LOS_s[];

namespace GameScript {
namespace Internal {

// src: RTTI (GameScript::Internal::LOSDetectionEventData)
class LOSDetectionEventData {
public:
    virtual void ConvertToLogMessage(BSFixedString& message, const BSScript::IObjectHandlePolicy& policy) const;

    uint64_t unk08;
    BSScript::Object* object;
    uint64_t viewerHandle;   // src: reasoned name
    uint64_t targetHandle;   // src: reasoned name
    int32_t lost;            // src: reasoned name
};

// src: PC_PDB_2019 0x141331a40
void LOSDetectionEventData::ConvertToLogMessage(BSFixedString& arsMessage, const BSScript::IObjectHandlePolicy& policy) const
{
    char sobjectName[1024];
    if (object) {
        object->CastToString(sobjectName, 1024, false);
    } else {
        strcpy_s(sobjectName, 1024, "<nullptr>");
    }
    BSFixedString viewerText;
    BSFixedString targetString;
    policy.ConvertHandleToString(viewerHandle, viewerText);
    policy.ConvertHandleToString(targetHandle, targetString);
    BSStringT<char, 1024, FixedLengthMemoryManagementPol> smessageBuffer;
    const int32_t state = lost;
    const char* targetName = targetString.QString();
    smessageBuffer.SPrintF(str_s_Viewer_s_Target_s_Detection_LOS_s, sobjectName, viewerText.QString(), targetName, state == 0 ? "gained" : "lost");
    arsMessage = smessageBuffer.c_str();
}

}
}
}   // namespace ns_GameScript_Internal_LOSDetectionEventData_ConvertToLogMessage

// @f4 0x141331e70  game/script/eventhandlers/BGSGameScriptLOSEventHandler.cpp:505
namespace ns_GameScript_Internal_LOSDirectEventData_ConvertToLogMessage {
namespace BSStringPool { class Entry; }

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    BSFixedString& operator=(const char* apText);
    const char* QString() const;

    BSStringPool::Entry* pData;
};

extern const char str_empty[];

template <class T, uint32_t N>
class FixedLengthMemoryManagementPol
{
public:
    T cBuffer[N];
};

template <class T, uint32_t N, template <class, uint32_t> class Pol>
class BSStringT : public Pol<T, N>
{
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
    ~BSStringT() { pString = 0; }
    int SPrintF(const T* apFormat, ...);
    const T* c_str() const { return pString ? pString : str_empty; }

    T* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

namespace BSScript
{
    class Object
    {
    public:
        void CastToString(char* apBuffer, uint32_t auiBufferSize, bool abUseHex) const;
    };

    struct IObjectHandlePolicy
    {
        virtual ~IObjectHandlePolicy();
        virtual bool HandleIsType(unsigned int auiType, unsigned __int64 auiHandle) const;
        virtual bool GetHandleType(unsigned __int64 auiHandle, unsigned int& auiType) const;
        virtual bool IsHandleLoaded(unsigned __int64 auiHandle) const;
        virtual bool IsHandleObjectAvailable(unsigned __int64 auiHandle) const;
        virtual bool ShouldAttemptToCleanHandle(unsigned __int64 auiHandle) const;
        virtual unsigned __int64 EmptyHandle() const;
        virtual void Unknown07() const;
        virtual void Unknown08() const;
        virtual void Unknown09() const;
        virtual void Unknown10() const;
        virtual void Unknown11() const;
        virtual void Unknown12() const;
        virtual void Unknown13() const;
        virtual void Unknown14() const;
        virtual void ConvertHandleToString(unsigned __int64 auiHandle, BSFixedString& arString) const;
    };
}

extern const char str_s_Viewer_s_Node_s_Target_s_Node_s_Direct[];
extern const char str_nullptr[];
extern const char str_gained[];
extern const char str_lost[];

namespace GameScript
{
namespace Internal
{
    class LOSEventData
    {
    public:
        virtual ~LOSEventData();

        void* pUnk08;
        BSScript::Object* pObject;          // 10
        unsigned __int64 uiViewerHandle;    // 18
        unsigned __int64 uiTargetHandle;    // 20
        uint32_t bLost;                   // 28
    };

    class LOSDirectEventData : public LOSEventData
    {
    public:
        virtual void ConvertToLogMessage(BSFixedString& arsMessage, const BSScript::IObjectHandlePolicy& aHandlePolicy) const;

        BSFixedString sViewerNode;          // 30
        BSFixedString sTargetNode;          // 38
    };

// src: PC_PDB_2019 0x141331e70
void LOSDirectEventData::ConvertToLogMessage(BSFixedString& arsMessage, const BSScript::IObjectHandlePolicy& aHandlePolicy) const
{
    char sobjectName[1024];
    if (pObject)
        pObject->CastToString(sobjectName, 1024, false);
    else
        strcpy_s(sobjectName, 1024, str_nullptr);

    BSFixedString viewerString;
    BSFixedString targetString;
    aHandlePolicy.ConvertHandleToString(uiViewerHandle, viewerString);
    aHandlePolicy.ConvertHandleToString(uiTargetHandle, targetString);

    BSStringT<char, 1024, FixedLengthMemoryManagementPol> smessageBuffer;
    uint32_t uiLost = bLost;
    const char* pTargetNode = sTargetNode.QString();
    const char* pTarget = targetString.QString();
    const char* pViewerNode = sViewerNode.QString();
    smessageBuffer.SPrintF(str_s_Viewer_s_Node_s_Target_s_Node_s_Direct, sobjectName, viewerString.QString(), pViewerNode, pTarget, pTargetNode,
                           uiLost == 0 ? str_gained : str_lost);
    arsMessage = smessageBuffer.c_str();
}

}
}
}   // namespace ns_GameScript_Internal_LOSDirectEventData_ConvertToLogMessage

// @f4 0x141332720  game/script/eventhandlers/BGSGameScriptLOSEventHandler.cpp:642
namespace ns_BGSGameScriptLOSEventHandler_lambda_5016f41b_operator_call {
struct LocalVM;
struct Variable;

struct TypeInfo
{
    union
    {
        uint32_t rawType;
        uint64_t data;
    };
};

struct LocalVariable
{
    void Swap(LocalVariable& other)
    {
        std::swap(type, other.type);
        std::swap(value, other.value);
    }

    TypeInfo type;    // 0x00
    uint64_t value;   // 0x08
};

struct ResultSlots
{
    LocalVariable first;    // 0x00
    LocalVariable second;   // 0x10
};

struct ResultBuffer
{
    uint64_t unk00;
    ResultSlots* slots;   // 0x08
};

struct VMOwner
{
    uint8_t pad00[0x10];
    LocalVM* vm;              // 0x10
};

struct Functor
{
    void** firstObject;             // 0x00
    VMOwner** owner;      // 0x08
    void** secondObject;            // 0x10
};

extern __declspec(thread) int32_t etMemContextS;  // this thread's allocation context

void BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(ResultBuffer* results, int32_t count);
void BSScript_Variable_Cleanup(Variable* variable);
LocalVariable* BindScriptObject(LocalVariable* out, void* object, LocalVM* vm);

struct ContextScope
{
    ContextScope(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    ~ContextScope() { etMemContextS = previous; }

    int32_t previous;
};

bool BGSGameScriptLOSEventHandler_lambda_5016f41b_operator_call(Functor* functor, ResultBuffer* arArgs)
{
    ContextScope scope(0x12);
    BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(arArgs, 2);

    LocalVariable bound;
    BindScriptObject(&bound, *functor->firstObject, (*functor->owner)->vm);
    bound.Swap(arArgs->slots->first);
    BSScript_Variable_Cleanup(reinterpret_cast<Variable*>(&bound));

    BindScriptObject(&bound, *functor->secondObject, (*functor->owner)->vm);
    bound.Swap(arArgs->slots->second);
    BSScript_Variable_Cleanup(reinterpret_cast<Variable*>(&bound));

    return true;
}
}   // namespace ns_BGSGameScriptLOSEventHandler_lambda_5016f41b_operator_call

// @f4 0x141332d00  bsscript/bsscripttypetraitsobject.inl:44
namespace ns_BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSGameScriptLOSEventHandler {
struct ObjectTypeInfo {
    virtual void DeleteThis(uint32_t flags);
    long uiRefCount;
};

struct TypePtr {
    ObjectTypeInfo* ptr;
    TypePtr() : ptr(0) {}
    ~TypePtr() {
        ObjectTypeInfo* p = ptr;
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

struct Variable {
    VarType type;
    uint64_t uiValue;
};

struct IObjectHandlePolicy {
    virtual void v0(); virtual void HandleIsType(); virtual void GetHandleType(); virtual void IsHandleLoaded();
    virtual void IsHandleObjectAvailable(); virtual void ShouldAttemptToCleanHandle(); virtual void EmptyHandle();
    virtual void* GetHandle(uint32_t kind, void* obj);
};

struct IVirtualMachine {
    virtual void v0(); virtual void SetLoader(); virtual void SetLinkedCallback(); virtual void Update();
    virtual void UpdateTasklets(); virtual void SetOverstressed(); virtual void IsCompletelyFrozen(); virtual void RegisterObjectType();
    virtual void v8();
    virtual bool ResolveType(uint32_t kind, ObjectTypeInfo** out);
    virtual void v10(); virtual void v11(); virtual void GetTypeIDForScriptObject(); virtual void GetScriptObjectsWithATypeID();
    virtual void GetParentNativeType(); virtual void TypeIsValid(); virtual void ReloadType(); virtual void TasksToJobs();
    virtual void CalculateFullReloadList(); virtual void GetScriptStructType(); virtual void GetScriptStructTypeNoLoad(); virtual void GetChildStructTypes();
    virtual void v22();
    virtual bool CreateObject(void* namePtr, void** outObj);
    virtual void CreateStruct(); virtual void v25(); virtual void v26(); virtual void BindNativeMethod();
    virtual void v28(); virtual void v29(); virtual void ForEachBoundObject();
    virtual bool FindBoundObject(void* handle, const char* name, uint32_t a, void** outObj, bool b);
    virtual void MoveBoundObjects(); virtual void ResetAllBoundObjects(); virtual void CastObject(); virtual void SetPropertyValue();
    virtual void GetPropertyValue(); virtual void v37(); virtual void v38(); virtual void HandleImplementsEvent();
    virtual void AddEventRelay(); virtual void RemoveEventRelay(); virtual void RemoveAllEventRelays(); virtual void SendEvent();
    virtual void DispatchStaticCall(); virtual void v45(); virtual void v46(); virtual void DispatchUnboundMethodCall();
    virtual void IsWaitingOnLatent(); virtual void ReturnFromLatent(); virtual void GetErrorLogger();
    virtual IObjectHandlePolicy* GetPolicy();
};

extern "C" {
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
VarType* BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(VarType* out, TypePtr* ptr, bool arr);
uint8_t* BSScript_TypeInfo_GetObjectTypeInfo(VarType* vt);
const char* BSFixedString_QString(void* p);
void BSScript_Internal_BindCObject_TESObjectREFR_BGSGameScriptLOSEventHandler(void** objPtr, void* obj, IObjectHandlePolicy* pol, IVirtualMachine* vm);
VarType* BSScript_TypeInfo_ctor_ObjectTypeInfo(VarType* out, uint8_t* info, bool arr);
void BSScript_Variable_Cleanup(Variable* v);
void BSScript_Variable_FromObject_BSScriptVariable(Variable* dst, void** objPtr);
int BSScript_Object_DecRef(void* p);
void BSScript_Object_dtor(void* p);
void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void MemoryManager_Deallocate(void* mgr, void* p, bool aligned);
}

static inline void* GetMemMgr() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct ObjPtr {
    void* ptr;
    ObjPtr() : ptr(0) {}
    ~ObjPtr() {
        void* p = ptr;
        if (p && BSScript_Object_DecRef(p) == 0) {
            BSScript_Object_dtor(p);
            MemoryManager_Deallocate(GetMemMgr(), p, false);
        }
    }
};

static inline void InitType(VarType* t) {
    t->raw64 = 0;
    t->raw = 0;
}

static inline void ResetVar(Variable* v, const VarType& t) {
    Variable old;
    old.type = v->type;
    v->type = t;
    old.uiValue = v->uiValue;
    v->uiValue = 0;
    BSScript_Variable_Cleanup(&old);
}

// Binds a script object of VM type 0x40 and stores it in the output variable.
// src: reasoned name
Variable* BindScriptObject(Variable* out, void* obj, IVirtualMachine* arVM) {
    InitType(&out->type);
    out->uiValue = 0;
    if (obj) {
        VarType vt;
        {
            TypePtr tp;
            VarType tmp;
            VarType def;
            VarType* p;
            if (arVM->ResolveType(0x40, &tp.ptr)) {
                p = BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(&tmp, &tp, false);
            } else {
                def.raw64 = 0;
                def.raw = 1;
                p = &def;
            }
            vt = *p;
        }
        uint8_t* info = BSScript_TypeInfo_GetObjectTypeInfo(&vt);
        ObjPtr objPtr;
        void* handle = arVM->GetPolicy()->GetHandle(0x40, obj);
        const char* clsName = BSFixedString_QString(info + 0x10);
        if (!arVM->FindBoundObject(handle, clsName, 0, &objPtr.ptr, false)) {
            if (arVM->CreateObject(info + 0x10, &objPtr.ptr) && objPtr.ptr) {
                BSScript_Internal_BindCObject_TESObjectREFR_BGSGameScriptLOSEventHandler(&objPtr.ptr, obj, arVM->GetPolicy(), arVM);
            }
        }
        if (objPtr.ptr) {
            VarType tmp2;
            ResetVar(out, *BSScript_TypeInfo_ctor_ObjectTypeInfo(&tmp2, info, false));
            BSScript_Variable_FromObject_BSScriptVariable(out, &objPtr.ptr);
        }
    }
    return out;
}
}   // namespace ns_BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSGameScriptLOSEventHandler

// @f4 0x1413334e0  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_lambda_280dec2a {
namespace GameScript {
namespace Internal {

class LOSEventData {
public:
    virtual ~LOSEventData();

    volatile long iRefCount;
    void* pObject;
    uint64_t ViewerHandle;
    uint64_t TargetHandle;
};

}
}

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Release(T* apObject) throw()
    {
        if (apObject && _InterlockedDecrement(&apObject->iRefCount) == 0)
            delete apObject;
    }
};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    ~BSTSmartPointer() throw() { RefCount::Release(pObject); }

    T* operator->() const { return pObject; }

    T* pObject;
};


template <class T>
class BSTArrayIterator : public BSTArrayIteratorBase {
public:
    explicit BSTArrayIterator(T* apCurrent) throw() : pCurrent(apCurrent) {}
    template <class Array>
    BSTArrayIterator(Array& arArray, uint32_t auiIndex) throw()
    {
        if (!arArray.size)
            pCurrent = 0;
        else
            pCurrent = arArray.QData() + auiIndex;
    }

    T& operator*() const throw() { return *pCurrent; }
    BSTArrayIterator& operator++() throw()
    {
        ++pCurrent;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const throw() { return pCurrent != arOther.pCurrent; }

    T* pCurrent;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;

    T* QData() { return static_cast<T*>(data); }

    __forceinline iterator begin()
    {
        T* first;
        if (!size)
            first = 0;
        else
            first = QData();
        return iterator(first);
    }

    __forceinline iterator end()
    {
        T* last;
        if (!size)
            last = 0;
        else
            last = QData() + size;
        return iterator(last);
    }

    __forceinline iterator IteratorAt(uint32_t auiIndex)
    {
        return iterator(*this, auiIndex);
    }

    void Remove(uint32_t auiIndex, uint32_t auiCount);

    __forceinline void RemoveFast(uint32_t auiIndex, uint32_t auiCount)
    {
        uint32_t uiAvailable = size - auiIndex - 1;
        if (uiAvailable < auiCount)
            auiCount = uiAvailable;
        QData()[auiIndex].~T();
        MoveItems(data, auiIndex, size - auiCount, auiCount, sizeof(T));
        --size;
    }

    __forceinline iterator RemoveFast(iterator aIter)
    {
        uint32_t uiIndex = static_cast<uint32_t>(aIter.pCurrent - QData());
        RemoveFast(uiIndex, 1);
        return IteratorAt(uiIndex);
    }

    __forceinline iterator Remove(iterator aIter)
    {
        uint32_t uiIndex = static_cast<uint32_t>(aIter.pCurrent - QData());
        Remove(uiIndex, 1);
        return IteratorAt(uiIndex);
    }

    template <class Functor>
    void ConditionalRemove(const Functor& aFunctor, bool abRemoveFast);
};

struct lambda_280dec2acf1189e614205bf97350180a {
    uint64_t uiHandle;

    bool operator()(const BSTSmartPointer<GameScript::Internal::LOSEventData>& arData) const throw()
    {
        return arData.pObject && (arData->ViewerHandle == uiHandle || arData->TargetHandle == uiHandle);
    }
};

// src: PC_PDB_2019 0x1413334e0
template <>
template <>
void BSTArray<BSTSmartPointer<GameScript::Internal::LOSEventData, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::ConditionalRemove<lambda_280dec2acf1189e614205bf97350180a>(const lambda_280dec2acf1189e614205bf97350180a& aFunctor, bool abRemoveFast)
{
    for (iterator curr = begin(); true && curr != end();) {
        if (aFunctor(*curr)) {
            if (abRemoveFast)
                curr = RemoveFast(curr);
            else
                curr = Remove(curr);
        } else {
            ++curr;
        }
    }
}
}   // namespace ns_BSTArray_ConditionalRemove_lambda_280dec2a

// @f4 0x141333890  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_lambda_b33633b4 {
namespace GameScript
{
namespace Internal
{

// Line-of-sight registration entry held by the script LOS event handler.
class LOSEventData
{
public:
    virtual ~LOSEventData();

    volatile long iRefCount;
    uint64_t uiObject;
    uint64_t ViewerHandle;
    uint64_t TargetHandle;
};

}
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Release(T* apObject)
    {
        if (apObject && _InterlockedDecrement(&apObject->iRefCount) == 0)
        {
            delete apObject;
        }
    }
};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        RefCount::Release(pObject);
    }

    T* operator->() const
    {
        return pObject;
    }

    T* pObject;
};

typedef BSTSmartPointer<GameScript::Internal::LOSEventData> LOSEventPointer;

// BSTArray<BSTSmartPointer<GameScript::Internal::LOSEventData>>::Remove(uint32_t, uint32_t)
extern "C" void BSTArray_Remove_LOSEventData(void* apArray, uint32_t auiIndex, uint32_t auiCount);

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        const_iterator() : pCurrent(nullptr) {}
        const_iterator(T* apCurrent) : pCurrent(apCurrent) {}
        const_iterator(const const_iterator& arOther) : pCurrent(arOther.pCurrent) {}
        ~const_iterator() {}

        const_iterator& operator=(const const_iterator& arOther)
        {
            pCurrent = arOther.pCurrent;
            return *this;
        }

        const T& operator*() const { return *pCurrent; }
        const_iterator& operator++() { ++pCurrent; return *this; }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }

        T* pCurrent;
    };

    class iterator : public const_iterator
    {
    public:
        iterator() : const_iterator(nullptr) {}
        iterator(T* apCurrent) : const_iterator(apCurrent) {}

        T& operator*() const { return *this->pCurrent; }
        iterator& operator++() { ++this->pCurrent; return *this; }
    };

    T* QData() { return static_cast<T*>(this->data); }

    iterator begin()
    {
        if (this->size == 0)
            return iterator(nullptr);
        return iterator(QData());
    }

    iterator end()
    {
        T* pEnd;
        if (!this->size)
            pEnd = nullptr;
        else
            pEnd = QData() + this->size;
        return iterator(pEnd);
    }

    iterator RemoveFast(const_iterator aIter)
    {
        uint32_t uiIndex = static_cast<uint32_t>(aIter.pCurrent - QData());
        uint32_t uiCount = 1;
        uint32_t uiRemaining = this->size - uiIndex - 1;
        if (uiRemaining < uiCount)
            uiCount = uiRemaining;
        QData()[uiIndex].~T();
        this->MoveItems(this->data, uiIndex, this->size - uiCount, uiCount, sizeof(T));
        this->size -= 1;
        if (this->size == 0)
            return iterator(nullptr);
        return iterator(QData() + uiIndex);
    }

    iterator Remove(const_iterator aIter)
    {
        uint32_t uiIndex = static_cast<uint32_t>(aIter.pCurrent - QData());
        BSTArray_Remove_LOSEventData(this, uiIndex, 1);
        if (this->size == 0)
            return iterator(nullptr);
        return iterator(QData() + uiIndex);
    }

    template <class Functor>
    void ConditionalRemove(const Functor& aFunctor, bool abRemoveFast);
};

// Matches a LOS event registration by owning script object, viewer handle, and target handle.
struct LOSEventMatchFunctor
{
    const uint64_t& uiObject;
    const uint64_t& uiViewer;
    const uint64_t& uiTarget;

    bool operator()(const LOSEventPointer& arData) const
    {
        return arData->uiObject == uiObject &&
               arData->ViewerHandle == uiViewer &&
               arData->TargetHandle == uiTarget;
    }
};

// Removes the first matching LOS event entry from the array, either by swap-with-last or in-order shift.
// src: PC_PDB_2019 0x141333890
template <class T, class Allocator>
template <class Functor>
void BSTArray<T, Allocator>::ConditionalRemove(const Functor& aFunctor, bool abRemoveFast)
{
    iterator curr = begin();
    BSContainer::ForEachResult eContinue = BSContainer::kContinue;
    while (curr != end() && eContinue == BSContainer::kContinue)
    {
        bool bRemove = aFunctor(*curr);
        eContinue = bRemove ? BSContainer::kStop : BSContainer::kContinue;
        if (bRemove)
        {
            if (abRemoveFast)
                curr = RemoveFast(curr);
            else
                curr = Remove(curr);
        }
        else
        {
            ++curr;
        }
    }
}

template void BSTArray<LOSEventPointer, BSTArrayHeapAllocator>::ConditionalRemove(const LOSEventMatchFunctor& aFunctor, bool abRemoveFast);
}   // namespace ns_BSTArray_ConditionalRemove_lambda_b33633b4

// @f4 0x141333c80  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_lambda_f551695a {
namespace GameScript {
namespace Internal {

class LOSEventData {
public:
    virtual ~LOSEventData();

    volatile long iRefCount;
    uint64_t uiObject;
    uint64_t ViewerHandle;
    uint64_t TargetHandle;
};

}
}

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Release(T* apObject) throw()
    {
        if (apObject && _InterlockedDecrement(&apObject->iRefCount) == 0)
            delete apObject;
    }
};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    ~BSTSmartPointer() throw() { RefCount::Release(pObject); }

    T* operator->() const { return pObject; }

    T* pObject;
};


template <class T>
class BSTArrayIterator : public BSTArrayIteratorBase {
public:
    explicit BSTArrayIterator(T* apCurrent) throw() : pCurrent(apCurrent) {}
    template <class Array>
    BSTArrayIterator(Array& arArray, uint32_t auiIndex) throw()
    {
        if (!arArray.size)
            pCurrent = 0;
        else
            pCurrent = arArray.QData() + auiIndex;
    }

    T& operator*() const throw() { return *pCurrent; }
    BSTArrayIterator& operator++() throw()
    {
        ++pCurrent;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const throw() { return pCurrent != arOther.pCurrent; }

    T* pCurrent;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;

    T* QData() { return static_cast<T*>(data); }

    __forceinline iterator begin()
    {
        T* first;
        if (!size)
            first = 0;
        else
            first = QData();
        return iterator(first);
    }

    __forceinline iterator end()
    {
        T* last;
        if (!size)
            last = 0;
        else
            last = QData() + size;
        return iterator(last);
    }

    __forceinline iterator IteratorAt(uint32_t auiIndex)
    {
        return iterator(*this, auiIndex);
    }

    void Remove(uint32_t auiIndex, uint32_t auiCount);

    __forceinline void RemoveFast(uint32_t auiIndex, uint32_t auiCount)
    {
        uint32_t uiAvailable = size - auiIndex - 1;
        if (uiAvailable < auiCount)
            auiCount = uiAvailable;
        QData()[auiIndex].~T();
        MoveItems(data, auiIndex, size - auiCount, auiCount, sizeof(T));
        --size;
    }

    __forceinline iterator RemoveFast(iterator aIter)
    {
        uint32_t uiIndex = static_cast<uint32_t>(aIter.pCurrent - QData());
        RemoveFast(uiIndex, 1);
        return IteratorAt(uiIndex);
    }

    __forceinline iterator Remove(iterator aIter)
    {
        uint32_t uiIndex = static_cast<uint32_t>(aIter.pCurrent - QData());
        Remove(uiIndex, 1);
        return IteratorAt(uiIndex);
    }

    template <class Functor>
    void ConditionalRemove(const Functor& aFunctor, bool abRemoveFast);
};

struct lambda_f551695a0412a81b75ba7d092da7d804 {
    const uint64_t& uiObject;

    bool operator()(const BSTSmartPointer<GameScript::Internal::LOSEventData>& arData) const throw()
    {
        return arData->uiObject == uiObject;
    }
};

// src: PC_PDB_2019 0x141333c80
template <>
template <>
void BSTArray<BSTSmartPointer<GameScript::Internal::LOSEventData, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::ConditionalRemove<lambda_f551695a0412a81b75ba7d092da7d804>(const lambda_f551695a0412a81b75ba7d092da7d804& aFunctor, bool abRemoveFast)
{
    for (iterator curr = begin(); true && curr != end();) {
        if (aFunctor(*curr)) {
            if (abRemoveFast)
                curr = RemoveFast(curr);
            else
                curr = Remove(curr);
        } else {
            ++curr;
        }
    }
}
}   // namespace ns_BSTArray_ConditionalRemove_lambda_f551695a
