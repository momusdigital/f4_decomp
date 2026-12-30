// Functions of shared/animation/IAnimationGraphManagerHolder in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkcdRay.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include <string.h>
#include <cstdint>
#include <cstring>
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include "NiAVObject.h"
#include "BSTEventSink.h"
#include "shared/NiQuaternion.h"
#include "types/ScrapHeap.h"
#include "types/BSAnimationGraphEvent.h"

// @f4 0x14081ce00  shared/animation/IAnimationGraphManagerHolder.cpp:48
namespace ns_IAnimationGraphManagerHolder_GetAnimationGraphProjectName {
typedef uint64_t vfunc_t(...);

class IAnimationGraphManagerHolder;
class IAnimationGraphManagerHolder {
public:
    void GetAnimationGraphProjectName(BSFixedString & arProjectName) const;
};

extern __declspec(thread) uint32_t etMemContextS;
void BSAnimationGraphManager_VisitActiveGraph_GetNameFunctor(uint8_t *, uint8_t *);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
inline void decref_14(uint8_t * v1, uint8_t * home_8)
{
    if (_InterlockedDecrement((long *)&*v1) == 0) {
        ((void (*)(uint8_t *, uint64_t))((vfunc_t *)**(uint64_t **)home_8))(home_8,1);
    }
}

// src: PC_PDB_2019 0x14081ce00
void IAnimationGraphManagerHolder::GetAnimationGraphProjectName(BSFixedString & arProjectName) const
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)&arProjectName;
    uint8_t *v1;
    char v3;
    uint8_t *spmanager;
    uint8_t *getNameFunctor;

    spmanager = (uint8_t *)0x0;
    MemoryContextScope ctx0(0x73);
    getNameFunctor = a1;
    v3 = (*(char (**)(uint8_t *, uint8_t * *))(*(int64_t *)self + 0x20))(self,&spmanager);
    if (v3 != '\0') {
        BSAnimationGraphManager_VisitActiveGraph_GetNameFunctor (spmanager,(uint8_t *)&getNameFunctor);
    }
    if (spmanager != (uint8_t *)0x0) {
        v1 = spmanager + 8;
        decref_14(v1, spmanager);
    }
    return;
}
}   // namespace ns_IAnimationGraphManagerHolder_GetAnimationGraphProjectName

// @f4 0x14081cf50  shared/animation/IAnimationGraphManagerHolder.cpp:336
class RefCounted {
public:
    virtual ~RefCounted();

    volatile long refCount;
};

template <class T>
struct SmartPointer {
    SmartPointer() : object(0) {}
    ~SmartPointer() {
        T* current = object;
        if (current && _InterlockedDecrement(&current->refCount) == 0) {
            delete current;
        }
    }

    T* object;
};

struct TESForm {
    uint8_t unk00[0x1a];
    uint8_t formType;
};

void BSAnimationGraphManager_Update(RefCounted* package, TESForm* form);

class PackageBuilder {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Begin(SmartPointer<RefCounted>* package);
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0a();
    virtual void Unk0b();
    virtual void Unk0c();
    virtual void Unk0d();
    virtual bool IsReady();
    virtual void Unk0f();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Prepare(SmartPointer<RefCounted>* package);
    virtual void Finish(SmartPointer<RefCounted>* package);

    bool IAnimationGraphManagerHolder_UpdateAnimationGraphManager_BSAnimationUpdateData(TESForm* form);
};

// Builds a package for form.
bool PackageBuilder::IAnimationGraphManagerHolder_UpdateAnimationGraphManager_BSAnimationUpdateData(TESForm* form) {
    bool result = false;
    SmartPointer<RefCounted> package;
    if ((form->formType != 0 || IsReady()) && Begin(&package)) {
        Prepare(&package);
        BSAnimationGraphManager_Update(package.object, form);
        Finish(&package);
        result = true;
    }
    return result;
}

// @f4 0x14081d5f0  shared/animation/IAnimationGraphManagerHolder.cpp:60
namespace ns_IAnimationGraphManagerHolder_CreateAnimationGraphManager_char {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// The thread's memory context.
extern __declspec(thread) uint32_t etMemContextS;

// Files the allocations of its scope under one memory context.
class Unknown_ContextScope {
public:
    explicit Unknown_ContextScope(uint32_t value) : saved(etMemContextS) { etMemContextS = value; }
    ~Unknown_ContextScope() { etMemContextS = saved; }

    uint32_t saved;
};

// The scrap-heap block of a BSScrapArray.  src: f4decomp_symbols.json (BSScrapArrayAllocator::Deallocate)
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : pAllocator(nullptr), data(nullptr), capacity(0) {}
    void Deallocate();

    ScrapHeap* pAllocator;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// The BSTArrayBase constructor, destructor and InitialReserve.  src: f4decomp_symbols.json
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
void BSTArrayBase_dtor(BSTArrayBase* base) throw();
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, const Unknown_Functor& functor, uint32_t count, uint32_t itemSize);

// A fixed-size string.  src: PC_PDB_2019 BSStaticStringT<260>
template <int N>
class BSStaticStringT {
public:
    BSStaticStringT(const char* apString);
    BSStaticStringT(const BSStaticStringT& other);
    ~BSStaticStringT()
    {
        if (pString) {
            pString = nullptr;
        }
    }

    const char* c_str() const { return pString ? pString : ""; }

    char cBuffer[N];
    char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

// BSStringT<char,260,FixedLengthMemoryManagementPol>::Set.  src: f4decomp_symbols.json
bool BSStringT_char_260_FixedLengthMemoryManagementPol_Set(BSStaticStringT<260>* string, const char* apString, size_t auiLength);

template <>
inline BSStaticStringT<260>::BSStaticStringT(const char* apString) : pString(nullptr), sLen(0), sMaxLen(0)
{
    BSStringT_char_260_FixedLengthMemoryManagementPol_Set(this, apString, 0);
}

template <>
inline BSStaticStringT<260>::BSStaticStringT(const BSStaticStringT& other) : pString(nullptr), sLen(0), sMaxLen(0)
{
    BSStringT_char_260_FixedLengthMemoryManagementPol_Set(this, other.c_str(), 0);
}

// A BSTArray on the scrap heap.  src: PC_PDB_2019 0x14081d5f0 (callee parameter type)
template <class T>
class BSScrapArray {
public:
    BSScrapArray() { BSTArrayBase_ctor(&base); }
    ~BSScrapArray()
    {
        if (allocator.data) {
            T* item = static_cast<T*>(allocator.data);
            uint32_t count = base.size;
            for (uint32_t i = 0; i < count; ++i) {
                item->~T();
                ++item;
            }
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    void InitialReserve(uint32_t count)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = &allocator;
        BSTArrayBase_InitialReserve(&base, functor, count, sizeof(T));
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (static_cast<T*>(allocator.data) + index) T(item);
        }
    }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Holds an animation graph manager.  src: PC_PDB_2019 IAnimationGraphManagerHolder
class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();

protected:
    bool CreateAnimationGraphManager(const char* apProjectFilename);
    bool CreateAnimationGraphManager(const BSScrapArray<BSStaticStringT<260> >& arFiles);
};

// Creates the animation graph manager from one behaviour project file.  src: PC_PDB_2019 0x14081d5f0
bool IAnimationGraphManagerHolder::CreateAnimationGraphManager(const char* apProjectFilename)
{
    Unknown_ContextScope scope(0x73);
    BSScrapArray<BSStaticStringT<260> > fileA;
    fileA.InitialReserve(1);
    BSStaticStringT<260> filePath(apProjectFilename);
    fileA.Add(filePath);
    return CreateAnimationGraphManager(fileA);
}
}   // namespace ns_IAnimationGraphManagerHolder_CreateAnimationGraphManager_char

// @f4 0x14081dbb0  shared/animation/IAnimationGraphManagerHolder.cpp:156
namespace ns_IAnimationGraphManagerHolder_SetAnimationGraphTargets_NiAVObject {
// The thread's current memory context id (a field of the thread-local block).
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.  Reasoned name.
struct MemoryContextScope {
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// BSTArrayBase constructor, InitialReserve and destructor (not declared by the shared header yet).
void BSTArrayBase_ctor(BSTArrayBase* base);
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);
void BSTArrayBase_dtor(BSTArrayBase* base);

// src: PC_PDB_2019 (BSScrapArrayAllocator)
class ScrapHeap;
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : pScrapHeap(0), pData(0), uiCapacity(0) {}
    void* GetBuffer() const { return pData; }
    void Deallocate();

    ScrapHeap* pScrapHeap;           // 00
    void* pData;                // 08
    unsigned int uiCapacity;    // 10
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() { BSTArrayBase_ctor(this); }
    ~BSTArray()
    {
        if (this->GetBuffer()) {
            this->Deallocate();
            this->size = 0;
        }
        BSTArrayBase_dtor(this);
    }

    void Reserve(uint32_t auiCount)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        BSTArrayBase_InitialReserve(this, functor, auiCount, sizeof(T));
    }

    void PushBack(const T& arItem)
    {
        uint32_t capacity = this->uiCapacity;
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(T));
        new (&((T*)this->pData)[index]) T(arItem);
    }
};

// src: PC_PDB_2019 (BSScrapArray<T>)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
};


// src: PC_PDB_2019 (BSAnimationGraphManager, BSIntrusiveRefCounted at +08)
class BSAnimationGraphManager {
public:
    // slot 0: the scalar deleting destructor
    virtual void* DeleteThis(unsigned int auiFlags);

    bool SetTargets(const BSScrapArray<NiAVObject*>& arTargets, bool abMapBonesC);

    void DecRef()
    {
        if (_InterlockedDecrement(&uiRefCount) == 0)
            DeleteThis(1);
    }

    volatile long uiRefCount;   // 08
};

// src: PC_PDB_2019 (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer()
    {
        if (pObject)
            pObject->DecRef();
    }
    T* operator->() const { return pObject; }

    T* pObject;
};

// src: PC_PDB_2019 (IAnimationGraphManagerHolder; slots 0-3 not needed here)
class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager>& arspManager) const = 0;

    bool SetAnimationGraphTargets(NiAVObject& arNodeToAnimate, bool abMapBonesC);
};

// src: PC_PDB_2019 0x14081dbb0
bool IAnimationGraphManagerHolder::SetAnimationGraphTargets(NiAVObject& arNodeToAnimate, bool abMapBonesC)
{
    MemoryContextScope kContext(0x73);
    BSScrapArray<NiAVObject*> nodesToAnimateA;
    nodesToAnimateA.Reserve(1);
    nodesToAnimateA.PushBack(&arNodeToAnimate);

    bool bResult = false;
    {
        MemoryContextScope kGetContext(0x73);
        BSTSmartPointer<BSAnimationGraphManager> spManager;
        if (GetAnimationGraphManagerImpl(spManager))
            bResult = spManager->SetTargets(nodesToAnimateA, abMapBonesC);
    }
    return bResult;
}
}   // namespace ns_IAnimationGraphManagerHolder_SetAnimationGraphTargets_NiAVObject

// @f4 0x14081df00  shared/animation/IAnimationGraphManagerHolder.cpp:369
namespace ns_IAnimationGraphManagerHolder_SetAndReinitializeGraphManager {
class BSAnimationGraphManager
{
public:
    virtual void Destroy(uint32_t flags) throw();
    volatile long refCount;         // 0x08
};

struct ObjectRef
{
    BSAnimationGraphManager* ptr;
    ObjectRef() throw() : ptr(0) {}
    ~ObjectRef() throw()
    {
        BSAnimationGraphManager* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0)
            p->Destroy(1);
    }
};

struct Target
{
    BSAnimationGraphManager* object;
};

class IAnimationGraphManagerHolder
{
public:
    virtual void v00(); virtual void NotifyAnimationGraphImpl(); virtual void EventSuccessfullyProcessed(); virtual void ModifyInitialAnimationStateImpl();
    virtual void Get(ObjectRef* out);                                  // 0x20
    virtual bool Check(Target* target);                                // 0x28
    virtual void PopulateGraphNodesToTarget(); virtual void ConstructAnimationGraph(); virtual void InitializeAnimationGraphVariables(); virtual void SetupAnimEventSinks();
    virtual void DoFailedToLoadGraph(); virtual void CreateAnimationChannels(); virtual void PostCreateAnimationGraphManager();
    virtual void Apply(Target* target, ObjectRef* ref);     // 0x68

    bool IAnimationGraphManagerHolder_SetAndReinitializeGraphManager(Target* target);
};

void BSAnimationGraphManager_Deactivate(BSAnimationGraphManager* object);
void BSAnimationGraphManager_ForEachAnimationGraph_lambda_181c3e48(BSAnimationGraphManager* object, IAnimationGraphManagerHolder** owner);
void IAnimationGraphManagerHolder_InitializeGraphManager(IAnimationGraphManagerHolder* owner, Target* target);

bool IAnimationGraphManagerHolder::IAnimationGraphManagerHolder_SetAndReinitializeGraphManager(Target* target)
{
    ObjectRef spoldManager;
    Get(&spoldManager);
    if (target->object)
    {
        BSAnimationGraphManager_Deactivate(target->object);
        IAnimationGraphManagerHolder* self = this;
        BSAnimationGraphManager_ForEachAnimationGraph_lambda_181c3e48(target->object, &self);
        IAnimationGraphManagerHolder_InitializeGraphManager(this, target);
    }
    bool result = Check(target);
    if (result && target->object != spoldManager.ptr)
        Apply(target, &spoldManager);
    return result;
}
}   // namespace ns_IAnimationGraphManagerHolder_SetAndReinitializeGraphManager

// @f4 0x14081dfc0  shared/animation/IAnimationGraphManagerHolder.cpp:184
namespace ns_IAnimationGraphManagerHolder_NotifyAnimationGraphImpl {


struct BSIntrusiveRefCounted
{
    mutable long refCount;
    unsigned int DecRef() const { return _InterlockedDecrement(&refCount); }
};

struct BSTSmartPointerIntrusiveRefCount
{
    template<class T> static void Release(T* ptr)
    {
        if (ptr && ptr->DecRef() == 0)
            delete ptr;
    }
};

template<class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer() { Policy::Release(pPtr); }
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }

private:
    T* pPtr;
};

class BSAnimationGraphManager : public BSTEventSink<BSAnimationGraphEvent>, public BSIntrusiveRefCounted
{
public:
    virtual ~BSAnimationGraphManager();
    static void operator delete(void* object);
    unsigned int ProcessGraphEvent(const BSFixedString& eventName);
};

class IAnimationGraphManagerHolder
{
public:
    typedef BSTSmartPointer<BSAnimationGraphManager> ManagerPtr;
    bool GetAnimationGraphManager(ManagerPtr& manager) const { return GetAnimationGraphManagerImpl(manager); }

protected:
    virtual ~IAnimationGraphManagerHolder();
    virtual bool NotifyAnimationGraphImpl(const BSFixedString& eventName);
    virtual void EventSuccessfullyProcessed();
    virtual void EventNotProcessed();
    virtual bool GetAnimationGraphManagerImpl(ManagerPtr& manager) const = 0;
};

// src: PC_PDB_2019 0x14081dfc0
bool IAnimationGraphManagerHolder::NotifyAnimationGraphImpl(const BSFixedString& arEventName)
{
    ManagerPtr spanimGraphMgr;
    bool processed = GetAnimationGraphManager(spanimGraphMgr);
    if (spanimGraphMgr) {
        processed = spanimGraphMgr->ProcessGraphEvent(arEventName) != 0;
        if (processed)
            EventSuccessfullyProcessed();
    }
    return processed;
}
}   // namespace ns_IAnimationGraphManagerHolder_NotifyAnimationGraphImpl

// @f4 0x14081e330  shared/animation/IAnimationGraphManagerHolder.cpp:783
namespace ns_IAnimationGraphManagerLoadingTask_Process {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// The scrap-heap block of a BSScrapArray.  src: f4decomp_symbols.json (BSScrapArrayAllocator::Deallocate)
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : pAllocator(nullptr), data(nullptr), capacity(0) {}
    void Deallocate();

    ScrapHeap* pAllocator;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// The BSTArrayBase constructor, destructor and InitialReserve.  src: f4decomp_symbols.json
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
void BSTArrayBase_dtor(BSTArrayBase* base) throw();
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, const Unknown_Functor& functor, uint32_t count, uint32_t itemSize);

// A fixed-size string.  src: PC_PDB_2019 BSStaticStringT<260>
template <int N>
class BSStaticStringT {
public:
    BSStaticStringT(const BSStaticStringT& other);
    ~BSStaticStringT()
    {
        if (pString) {
            pString = nullptr;
        }
    }

    const char* c_str() const { return pString ? pString : ""; }
    uint32_t GetLength() const
    {
        uint32_t length;
        if (sLen == 0xffff) {
            length = static_cast<uint32_t>(strlen(pString));
        } else {
            length = sLen;
        }
        return length;
    }

    char cBuffer[N];
    char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

// BSStringT<char,260,FixedLengthMemoryManagementPol>::Set.  src: f4decomp_symbols.json
bool BSStringT_char_260_FixedLengthMemoryManagementPol_Set(BSStaticStringT<260>* string, const char* apString, size_t auiLength);

template <>
inline BSStaticStringT<260>::BSStaticStringT(const BSStaticStringT& other) : pString(nullptr), sLen(0), sMaxLen(0)
{
    BSStringT_char_260_FixedLengthMemoryManagementPol_Set(this, other.c_str(), 0);
}

// A BSTArray on the scrap heap.  src: PC_PDB_2019 (BSScrapArray)
template <class T>
class BSScrapArray {
public:
    BSScrapArray() { BSTArrayBase_ctor(&base); }
    ~BSScrapArray()
    {
        if (allocator.data) {
            T* item = static_cast<T*>(allocator.data);
            uint32_t count = base.size;
            for (uint32_t i = 0; i < count; ++i) {
                item->~T();
                ++item;
            }
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    void InitialReserve(uint32_t count)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = &allocator;
        BSTArrayBase_InitialReserve(&base, functor, count, sizeof(T));
    }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

class IAnimationGraphManagerLoadingTask;

// Holds an animation graph manager.  src: PC_PDB_2019 IAnimationGraphManagerHolder
class IAnimationGraphManagerHolder {
    friend class IAnimationGraphManagerLoadingTask;

public:
    virtual ~IAnimationGraphManagerHolder();

protected:
    bool CreateAnimationGraphManager(const BSScrapArray<BSStaticStringT<260> >& arFiles);
};

// A queued I/O task.  src: PC_PDB_2019 (IOTask layout)
class Unknown_IOTask {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual void Unk48();
    virtual void Unk50();
    virtual void Unk58();
    virtual void Unk60();
    virtual void Unk68();
    virtual void Unk70();
    virtual void Unk78();
    virtual void Unk80();
    virtual void Unk88();
    virtual void Unk90();
    virtual void Unk98();
    virtual void UnkA0();
    virtual void UnkA8();
    virtual IAnimationGraphManagerHolder* UnkB0();
    virtual void UnkB8();

    uint64_t iKey;
    Unknown_IOTask* pLeft;
    Unknown_IOTask* pRight;
    Unknown_IOTask** ppRoot;
    uint64_t uiParentAndBlack;
    int32_t iRefCount;
    int32_t eState;
    bool bPausable;
};

// A queued file.  src: PC_PDB_2019 (QueuedFile layout)
class Unknown_QueuedFile : public Unknown_IOTask {
public:
    int32_t eContext;
    void* spParent;
    void* pChildren;
    uint32_t uiState;
};

// src: PC_PDB_2019 (BSResource::IEntryDB::PostFlushNotify layout)
class Unknown_PostFlushNotify {
public:
    virtual ~Unknown_PostFlushNotify();

    uint32_t State;
    Unknown_PostFlushNotify* pNext;
};

// src: PC_PDB_2019 (BSQueuedResourceCollectionBase layout)
class Unknown_CollectionBase : public Unknown_QueuedFile, public Unknown_PostFlushNotify {
public:
    uint32_t uiBusyCount;
    int32_t ePreviousPriority;
    bool bWarnOnError;
};

// One queued handle.
struct Unknown_HandleEntry {
    void* pEntry;
    void* pHandle;
    uint64_t uiData;
};

// A BSTSmallArray<HandleEntry, 2>.
struct Unknown_HandleArray {
    uint32_t capacityAndFlag;
    union {
        Unknown_HandleEntry* heap;
        Unknown_HandleEntry local[2];
    };
    BSTArrayBase base;
};

// src: PC_PDB_2019 (BShkbHkxDB::QueuedHandles layout)
class Unknown_QueuedHandles : public Unknown_CollectionBase {
public:
    Unknown_HandleArray HandlesA;
    uint32_t BusyList;
    void* pArg;
    void* pCallback;
};

// Loads the behaviour projects of an animation graph manager holder.  src: PC_PDB_2019 IAnimationGraphManagerLoadingTask
class IAnimationGraphManagerLoadingTask : public Unknown_QueuedHandles {
public:
    virtual bool Process();

    BSStaticStringT<260> ProjectFilenameA[2];
    uint32_t uiState;
};

// src: PC_PDB_2019 0x14081e330
bool IAnimationGraphManagerLoadingTask::Process()
{
    if (uiState == 1 && _InterlockedCompareExchange(reinterpret_cast<long*>(&uiState), 2, 1) == 1) {
        IAnimationGraphManagerHolder* holder = UnkB0();
        BSScrapArray<BSStaticStringT<260> > projectA;
        projectA.InitialReserve(2);
        for (uint32_t i = 0; i < 2; ++i) {
            if (ProjectFilenameA[i].GetLength()) {
                Unknown_Functor functor;
                functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
                functor.allocator = &projectA.allocator;
                uint32_t index = projectA.base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), projectA.allocator.capacity, sizeof(BSStaticStringT<260>));
                functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
                if (index != 0xffffffff) {
                    new (static_cast<BSStaticStringT<260>*>(projectA.allocator.data) + index) BSStaticStringT<260>(ProjectFilenameA[i]);
                }
            }
        }
        holder->CreateAnimationGraphManager(projectA);
        UnkB8();
        uiState = 3;
    }
    return false;
}
}   // namespace ns_IAnimationGraphManagerLoadingTask_Process

// @f4 0x14081e550  shared/animation/IAnimationGraphManagerHolder.cpp:800
namespace ns_IAnimationGraphManagerLoadingTask_AttemptForceProcess {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// The scrap-heap block of a BSScrapArray.  src: f4decomp_symbols.json (BSScrapArrayAllocator::Deallocate)
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : pAllocator(nullptr), data(nullptr), capacity(0) {}
    void Deallocate();

    ScrapHeap* pAllocator;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// The BSTArrayBase constructor, destructor and InitialReserve.  src: f4decomp_symbols.json
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
void BSTArrayBase_dtor(BSTArrayBase* base) throw();
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, const Unknown_Functor& functor, uint32_t count, uint32_t itemSize);

// A fixed-size string.  src: PC_PDB_2019 BSStaticStringT<260>
template <int N>
class BSStaticStringT {
public:
    BSStaticStringT(const BSStaticStringT& other);
    ~BSStaticStringT()
    {
        if (pString) {
            pString = nullptr;
        }
    }

    const char* c_str() const { return pString ? pString : ""; }
    uint32_t GetLength() const
    {
        uint32_t length;
        if (sLen == 0xffff) {
            length = static_cast<uint32_t>(strlen(pString));
        } else {
            length = sLen;
        }
        return length;
    }

    char cBuffer[N];
    char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

// BSStringT<char,260,FixedLengthMemoryManagementPol>::Set.  src: f4decomp_symbols.json
bool BSStringT_char_260_FixedLengthMemoryManagementPol_Set(BSStaticStringT<260>* string, const char* apString, size_t auiLength);

template <>
inline BSStaticStringT<260>::BSStaticStringT(const BSStaticStringT& other) : pString(nullptr), sLen(0), sMaxLen(0)
{
    BSStringT_char_260_FixedLengthMemoryManagementPol_Set(this, other.c_str(), 0);
}

// A BSTArray on the scrap heap.  src: PC_PDB_2019 (BSScrapArray)
template <class T>
class BSScrapArray {
public:
    BSScrapArray() { BSTArrayBase_ctor(&base); }
    ~BSScrapArray()
    {
        if (allocator.data) {
            T* item = static_cast<T*>(allocator.data);
            uint32_t count = base.size;
            for (uint32_t i = 0; i < count; ++i) {
                item->~T();
                ++item;
            }
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    void InitialReserve(uint32_t count)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = &allocator;
        BSTArrayBase_InitialReserve(&base, functor, count, sizeof(T));
    }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

class IAnimationGraphManagerLoadingTask;

// Holds an animation graph manager.  src: PC_PDB_2019 IAnimationGraphManagerHolder
class IAnimationGraphManagerHolder {
    friend class IAnimationGraphManagerLoadingTask;

public:
    virtual ~IAnimationGraphManagerHolder();

protected:
    bool CreateAnimationGraphManager(const BSScrapArray<BSStaticStringT<260> >& arFiles);
};

// A queued I/O task.  src: PC_PDB_2019 (IOTask layout)
class Unknown_IOTask {
public:
    virtual void Unk00();
    virtual void GetDescription();
    virtual void Run();
    virtual void Finish();
    virtual void Cancel();
    virtual void Process();
    virtual void PostProcess();
    virtual void Requeue();
    virtual void GenerateKey();
    virtual void TryCompleteTask();
    virtual void DoOnQueueMe();
    virtual void DoOnChildrenFinished();
    virtual void DoOnTaskFinished();
    virtual void DoOnCanceled();
    virtual void DoOnCollectionFinished();
    virtual void DoRequestHandles();
    virtual void DoRegisterPostFlush();
    virtual void DoClearHandles();
    virtual void DoOnRequeue();
    virtual void DoGetBusyHandleCount();
    virtual void DoForceLoad();
    virtual void OnErrorImpl();
    virtual IAnimationGraphManagerHolder* GetGraphManagerToLoad();
    virtual void ReportTaskFinished();

    uint64_t iKey;
    Unknown_IOTask* pLeft;
    Unknown_IOTask* pRight;
    Unknown_IOTask** ppRoot;
    uint64_t uiParentAndBlack;
    int32_t iRefCount;
    int32_t eState;
    bool bPausable;
};

// A queued file.  src: PC_PDB_2019 (QueuedFile layout)
class Unknown_QueuedFile : public Unknown_IOTask {
public:
    int32_t eContext;
    void* spParent;
    void* pChildren;
    uint32_t uiState;
};

// src: PC_PDB_2019 (BSResource::IEntryDB::PostFlushNotify layout)
class Unknown_PostFlushNotify {
public:
    virtual ~Unknown_PostFlushNotify();

    uint32_t State;
    Unknown_PostFlushNotify* pNext;
};

// src: PC_PDB_2019 (BSQueuedResourceCollectionBase layout)
class Unknown_CollectionBase : public Unknown_QueuedFile, public Unknown_PostFlushNotify {
public:
    uint32_t uiBusyCount;
    int32_t ePreviousPriority;
    bool bWarnOnError;
};

// One queued handle.
struct Unknown_HandleEntry {
    void* pEntry;
    void* pHandle;
    uint64_t uiData;
};

// A BSTSmallArray<HandleEntry, 2>.
struct Unknown_HandleArray {
    uint32_t capacityAndFlag;
    union {
        Unknown_HandleEntry* heap;
        Unknown_HandleEntry local[2];
    };
    BSTArrayBase base;
};

// src: PC_PDB_2019 (BShkbHkxDB::QueuedHandles layout)
class Unknown_QueuedHandles : public Unknown_CollectionBase {
public:
    Unknown_HandleArray HandlesA;
    uint32_t BusyList;
    void* pArg;
    void* pCallback;
};

// Loads the behaviour projects of an animation graph manager holder.  src: PC_PDB_2019 IAnimationGraphManagerLoadingTask
class IAnimationGraphManagerLoadingTask : public Unknown_QueuedHandles {
public:
    bool AttemptForceProcess();

    BSStaticStringT<260> ProjectFilenameA[2];
    uint32_t uiState;
};

// src: PC_PDB_2019 0x14081e550
bool IAnimationGraphManagerLoadingTask::AttemptForceProcess()
{
    bool result = false;
    if (uiState == 0 && _InterlockedCompareExchange(reinterpret_cast<long*>(&uiState), 2, 0) == 0) {
        IAnimationGraphManagerHolder* holder = GetGraphManagerToLoad();
        BSScrapArray<BSStaticStringT<260> > projectA;
        projectA.InitialReserve(2);
        for (uint32_t i = 0; i < 2; ++i) {
            if (ProjectFilenameA[i].GetLength()) {
                Unknown_Functor functor;
                functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
                functor.allocator = &projectA.allocator;
                uint32_t index = projectA.base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), projectA.allocator.capacity, sizeof(BSStaticStringT<260>));
                functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
                if (index != 0xffffffff) {
                    new (static_cast<BSStaticStringT<260>*>(projectA.allocator.data) + index) BSStaticStringT<260>(ProjectFilenameA[i]);
                }
            }
        }
        holder->CreateAnimationGraphManager(projectA);
        ReportTaskFinished();
        uiState = 3;
        result = true;
    }
    return result;
}
}   // namespace ns_IAnimationGraphManagerLoadingTask_AttemptForceProcess

// @f4 0x14081ea20  shared/animation/IAnimationGraphManagerHolder.cpp:765
namespace ns_IAnimationGraphManagerLoadingTask_DoRequestHandles {
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    const char* data;
};

namespace BShkbHkxDB {
    class QueuedHandles;
}

namespace AnimationSystemUtils {
    bool QueueAnimationsForProject(const char* projectName, BShkbHkxDB::QueuedHandles& handles, BSFixedString& outStr);
}

struct ProjectSlot {
    const char* name;
    uint16_t length;
    uint8_t pad0A[0x10E];

    uint32_t GetLength() const {
        if (length == 0xFFFF) {
            return static_cast<uint32_t>(std::strlen(name));
        }
        return length;
    }
};

namespace BShkbHkxDB {
    class QueuedHandles {
    public:
        uint8_t pad00[0x1E8];
        ProjectSlot slots[2];
    };
}

void IAnimationGraphManagerLoadingTask_DoRequestHandles(BShkbHkxDB::QueuedHandles* self) {
    bool done = false;
    for (uint32_t i = 0; i < 2 && !done; ++i) {
        if (self->slots[i].GetLength() != 0) {
            BSFixedString fixedStringProject;
            const char* name = self->slots[i].name;
            AnimationSystemUtils::QueueAnimationsForProject(name ? name : "", *self, fixedStringProject);
        } else {
            done = true;
        }
    }
}
}   // namespace ns_IAnimationGraphManagerLoadingTask_DoRequestHandles

// @f4 0x14081ece0  bsanimation/BSAnimationGraphManager.h:157
namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_int {
struct GraphObject;

// Per-call functor: the value to set and an accumulated result flag.
struct SetValueFunctor {
    uint64_t field_00;
    int value;
    bool changed;
};

// Small array of object pointers with inline storage for one element.
struct SmallPtrArray {
    uint32_t capacityFlags;
    uint32_t pad;
    GraphObject** heapData;
    uint32_t size;

    GraphObject** begin() {
        if (capacityFlags & 0x80000000) {
            return reinterpret_cast<GraphObject**>(&heapData);
        }
        return heapData;
    }
};

struct BSAnimationGraphManager {
    char pad0[0x40];
    SmallPtrArray spGraphA;
    char pad1[0xc8 - 0x40 - sizeof(SmallPtrArray)];
    BSSpinLock lock;
    void ForEachAnimationGraph(SetValueFunctor* functor);
};

extern __declspec(thread) int etMemContextS;
bool BShkbAnimationGraph_SetVariableImpl_int(GraphObject* graph, SetValueFunctor* functor, int value);

struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

struct ContextScope {
    ContextScope() : saved(etMemContextS) { etMemContextS = 0x73; }
    ~ContextScope() { etMemContextS = saved; }
    int saved;
};

void BSAnimationGraphManager::ForEachAnimationGraph(SetValueFunctor* arFunctor) {
    ContextScope scope;
    LockGuard guard(&lock);
    for (uint32_t i = 0; i < spGraphA.size; ++i) {
        GraphObject* graph = spGraphA.begin()[i];
        if (graph) {
            bool result = BShkbAnimationGraph_SetVariableImpl_int(graph, arFunctor, arFunctor->value);
            arFunctor->changed = result || arFunctor->changed;
        }
    }
}
}   // namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_int

// @f4 0x14081edf0  bsanimation/BSAnimationGraphManager.h:157
namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_float {
extern __declspec(thread) uint32_t etMemContextS;

struct MemTagGuard {
    uint32_t oldTag;
    explicit MemTagGuard(uint32_t tag) : oldTag(etMemContextS) { etMemContextS = tag; }
    ~MemTagGuard() { etMemContextS = oldTag; }
};

struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

struct SmallArr_81edf0 {
    uint32_t capacity;
    uint32_t unk04;
    union {
        void** ptr;
        void* inlineBuf[1];
    };
    uint32_t size;

    void** Data() { return (capacity & 0x80000000) ? inlineBuf : ptr; }
};

struct Functor_81edf0 {
    void* name;
    float val;
    bool anySet;
};

struct Obj {
    uint8_t unk00[0x40];
    SmallArr_81edf0 arr40;
    uint8_t unk54[0x70];
    BSSpinLock lock_c8;

    void TargetFunc(Functor_81edf0* fn);
};

extern "C" bool BShkbAnimationGraph_SetVariableImpl_float(void* graph, void* name, float val);

void Obj::TargetFunc(Functor_81edf0* arFunctor) {
    MemTagGuard tag(0x73);
    LockGuard guard(&lock_c8);
    for (uint32_t i = 0; i < arr40.size; ++i) {
        void* graph = arr40.Data()[i];
        if (graph) {
            bool ok = BShkbAnimationGraph_SetVariableImpl_float(graph, arFunctor, arFunctor->val);
            arFunctor->anySet = ok || arFunctor->anySet;
        }
    }
}
}   // namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_float

// @f4 0x14081f9e0  shared/animation/IAnimationGraphManagerHolder.cpp:657
namespace ns_IAnimationGraphManagerHolder_SetGraphVariableHelper_float {
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    void* data;
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    volatile long refCount;
};

struct GraphPointer {
    __forceinline GraphPointer() : object(0) {}
    __forceinline ~GraphPointer() {
        NiRefObject* current = object;
        if (current) {
            if (_InterlockedDecrement(&current->refCount) == 0) {
                delete current;
            }
        }
    }
    NiRefObject* object;
};

struct VariableRequest {
    __forceinline VariableRequest(const BSFixedString& name, const float& value) : name(name), value(value), result(true) {}

    BSFixedString name;
    float value;
    bool result;
};

void BSAnimationGraphManager_ForEachAnimationGraph_float(NiRefObject* graph, VariableRequest& request);

class IAnimationGraphManagerHolder {
public:
    virtual void v00();
    virtual void NotifyAnimationGraphImpl();
    virtual void EventSuccessfullyProcessed();
    virtual void ModifyInitialAnimationStateImpl();
    virtual bool GetGraph(GraphPointer& out);

    bool IAnimationGraphManagerHolder_SetGraphVariableHelper_float(const BSFixedString& name, const float& value);
};

// Sets a float graph variable; returns whether it succeeded.
bool IAnimationGraphManagerHolder::IAnimationGraphManagerHolder_SetGraphVariableHelper_float(const BSFixedString& arVariable, const float& arValue) {
    bool result = false;
    GraphPointer spmanager;
    if (GetGraph(spmanager)) {
        VariableRequest setFunctor(arVariable, arValue);
        BSAnimationGraphManager_ForEachAnimationGraph_float(spmanager.object, setFunctor);
        result = setFunctor.result;
    }
    return result;
}
}   // namespace ns_IAnimationGraphManagerHolder_SetGraphVariableHelper_float

// @f4 0x14081fa80  shared/animation/IAnimationGraphManagerHolder.cpp:657
namespace ns_IAnimationGraphManagerHolder_SetGraphVariableHelper_NiPoint3 {
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    void* pData;
};

class NiPoint3 {
public:
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}

    float x;
    float y;
    float z;
};

class BSAnimationGraphManager {
public:
    virtual void DeleteThis(uint32_t flags) = 0;

    volatile long refCount;

    void DecRefCount() {
        if (_InterlockedDecrement(&refCount) == 0) {
            DeleteThis(1);
        }
    }
};

struct BSTSmartPointer {
    BSAnimationGraphManager* ptr;

    BSTSmartPointer() : ptr(0) {}
    ~BSTSmartPointer() {
        if (ptr) {
            ptr->DecRefCount();
        }
    }
};

struct SetGraphVariableFunctor {
    SetGraphVariableFunctor(const BSFixedString& arVariable, const NiPoint3& arValue)
        : variable(arVariable), value(arValue), result(true) {}

    BSFixedString variable;
    NiPoint3 value;
    bool result;
};

void BSAnimationGraphManager_ForEachAnimationGraph_NiPoint3(BSAnimationGraphManager* manager, SetGraphVariableFunctor& functor);

class IAnimationGraphManagerHolder {
public:
    virtual void unk00() = 0;
    virtual void NotifyAnimationGraphImpl() = 0;
    virtual void EventSuccessfullyProcessed() = 0;
    virtual void ModifyInitialAnimationStateImpl() = 0;
    virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer& arOut) const = 0;

private:
    template <class T>
    bool SetGraphVariableHelper(const BSFixedString& arVariable, const T& arValue);
};

// src: PC_PDB_2019 0x14081fa80
template <>
bool IAnimationGraphManagerHolder::SetGraphVariableHelper<NiPoint3>(const BSFixedString& arVariable,
                                                                    const NiPoint3& arValue) {
    bool result = false;
    BSTSmartPointer spmanager;
    if (GetAnimationGraphManagerImpl(spmanager)) {
        SetGraphVariableFunctor setFunctor(arVariable, arValue);
        BSAnimationGraphManager_ForEachAnimationGraph_NiPoint3(spmanager.ptr, setFunctor);
        result = setFunctor.result;
    }
    return result;
}
}   // namespace ns_IAnimationGraphManagerHolder_SetGraphVariableHelper_NiPoint3

// @f4 0x14081fb30  shared/animation/IAnimationGraphManagerHolder.cpp:657
namespace ns_IAnimationGraphManagerHolder_SetGraphVariableHelper_NiQuaternion {
// src: PC_PDB_2019 0x14081fb30
namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }

class BSFixedString
{
public:
    BSFixedString(const BSFixedString& rhs);
    ~BSFixedString();
    const char* pData;
};


namespace AnimationSystemUtils {
template <class T> struct SetGraphVariableFunctor
{
    SetGraphVariableFunctor(const BSFixedString& asName, const T& aValue) : sName(asName), kValue(aValue), bResult(true) {}
    BSFixedString sName;  // +0x00
    T kValue;             // +0x08
    bool bResult;         // +0x18
};
}

class BSAnimationGraphManager
{
public:
    virtual ~BSAnimationGraphManager();
    volatile long iRefCount; // +0x08
    BSContainer::ForEachResult ForEachAnimationGraph(AnimationSystemUtils::SetGraphVariableFunctor<NiQuaternion>& arFunctor); // ForEachAnimationGraph<SetGraphVariableFunctor<NiQuaternion> >
};

struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class R = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        T* p = pPtr;
        if (p && _InterlockedDecrement(&p->iRefCount) == 0)
            delete p;
    }
    T* operator->() const { return pPtr; }
    T* pPtr;
};

class IAnimationGraphManagerHolder
{
public:
    virtual void vf00(); virtual void NotifyAnimationGraphImpl(); virtual void EventSuccessfullyProcessed(); virtual void ModifyInitialAnimationStateImpl();
    virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager>& arspManager) const; // slot 4
private:
    template <class T> bool SetGraphVariableHelper(const BSFixedString& asName, const T& aValue);
public:
    void Instantiate(const BSFixedString& a, const NiQuaternion& b) { SetGraphVariableHelper(a, b); }
};

template <class T> bool IAnimationGraphManagerHolder::SetGraphVariableHelper(const BSFixedString& arVariable, const T& arValue)
{
    bool bResult = false;
    BSTSmartPointer<BSAnimationGraphManager> spmanager;
    if (GetAnimationGraphManagerImpl(spmanager))
    {
        AnimationSystemUtils::SetGraphVariableFunctor<T> setFunctor(arVariable, arValue);
        spmanager->ForEachAnimationGraph(setFunctor);
        bResult = setFunctor.bResult;
    }
    return bResult;
}

template bool IAnimationGraphManagerHolder::SetGraphVariableHelper<NiQuaternion>(const BSFixedString&, const NiQuaternion&);
}   // namespace ns_IAnimationGraphManagerHolder_SetGraphVariableHelper_NiQuaternion

// @f4 0x14081fbe0  shared/animation/IAnimationGraphManagerHolder.cpp:657
namespace ns_IAnimationGraphManagerHolder_SetGraphVariableHelper_bool {
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& source);
    ~BSFixedString();
private:
    const char* m_data;
};
struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class Policy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : m_pointer(0) {}
    ~BSTSmartPointer()
    {
        T* pointer = m_pointer;
        if (pointer && _InterlockedDecrement(&pointer->m_refCount) == 0)
            delete pointer;
    }
    T* operator->() const { return m_pointer; }
private:
    T* m_pointer;
};
namespace AnimationSystemUtils
{
    template <class T>
    struct SetGraphVariableFunctor
    {
        BSFixedString variable;
        T value;
        bool success;
    };
}
class BSAnimationGraphManager
{
public:
    virtual ~BSAnimationGraphManager();
    volatile long m_refCount;
    template <class Functor> void ForEachAnimationGraph(Functor& functor);
};
class IAnimationGraphManagerHolder
{
    template <class T>
    bool SetGraphVariableHelper(const BSFixedString& arVariable, const T& arValue);
};

// src: PC_PDB_2019 0x14081fbe0
template <>
bool IAnimationGraphManagerHolder::SetGraphVariableHelper<bool>(const BSFixedString& arVariable,
                                                               const bool& arValue)
{
    typedef BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> ManagerPointer;
    typedef bool (*GetManager)(IAnimationGraphManagerHolder*, ManagerPointer&);
    bool result = false;
    ManagerPointer spmanager;
    const GetManager* methods = *reinterpret_cast<const GetManager* const*>(this);
    if (methods[4](this, spmanager))
    {
        AnimationSystemUtils::SetGraphVariableFunctor<bool> setFunctor = {arVariable, arValue, true};
        spmanager->ForEachAnimationGraph(setFunctor);
        result = setFunctor.success;
    }
    return result;
}
}   // namespace ns_IAnimationGraphManagerHolder_SetGraphVariableHelper_bool

// @f4 0x14081fd60  bsanimation/BSAnimationGraphManager.h:183
namespace ns_BSAnimationGraphManager_VisitActiveGraph_GetGraphVariableFunctor_float {
extern __declspec(thread) uint32_t etMemContextS;

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);
bool BShkbAnimationGraph_GetVariableImpl_float(void* entry, uint64_t first, uint64_t second);

struct BSAnimationGraphManager {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t spBoundChannelA_pBuffer;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t spBumpedChannelA_pBuffer;
    uint64_t unk30;
    uint64_t unk38;
    uint32_t capacityAndFlags;
    uint32_t unk44;
    union {
        void** spGraphA_ExtendedBuffer_Core_Buffer;
        void* localEntries[1];
    };
    uint32_t spGraphA_iSize;
    uint32_t unk54;
    uint64_t spSubManagersA_pBuffer;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t EventQueueA_pBuffer;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t VariableCache_VariableCacheA_pBuffer;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t VariableCache_VariableQuickLookupA_pBuffer;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t VariableCache_rLock;
    uint64_t VariableCache_spGraphToCacheFor;
    BSSpinLock lock;
    uint64_t slDependentManagerLock;
    uint32_t uiActiveGraph;
};

struct Query {
    uint64_t first;
    uint64_t second;
    bool result;
};

struct ContextScope {
    ContextScope(uint32_t value) : saved(etMemContextS) { etMemContextS = value; }
    ~ContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

struct Locker {
    Locker(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~Locker()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t next = count - 1;
            if (next == 0) {
                lock->owningThread = next;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, next, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }
    BSSpinLock* lock;
};

void BSAnimationGraphManager_VisitActiveGraph_GetGraphVariableFunctor_float(BSAnimationGraphManager* self, Query* arFunctorC)
{
    ContextScope context(0x73);
    Locker locker(&self->lock);
    uint32_t index = self->uiActiveGraph;
    if (index < self->spGraphA_iSize) {
        void** entries = (self->capacityAndFlags & 0x80000000) ? self->localEntries : self->spGraphA_ExtendedBuffer_Core_Buffer;
        void* entry = entries[index];
        if (entry) {
            arFunctorC->result = BShkbAnimationGraph_GetVariableImpl_float(entry, arFunctorC->first, arFunctorC->second);
        }
    }
}
}   // namespace ns_BSAnimationGraphManager_VisitActiveGraph_GetGraphVariableFunctor_float

// @f4 0x14081fe30  bsanimation/BSAnimationGraphManager.h:183
namespace ns_BSAnimationGraphManager_VisitActiveGraph_GetGraphVariableFunctor {
extern __declspec(thread) uint32_t etMemContextS;

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);
bool BShkbAnimationGraph_GetVariableImpl_NiPoint3(void* entry, uint64_t first, uint64_t second);

struct BSAnimationGraphManager {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t spBoundChannelA_pBuffer;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t spBumpedChannelA_pBuffer;
    uint64_t unk30;
    uint64_t unk38;
    uint32_t capacityAndFlags;
    uint32_t unk44;
    union {
        void** spGraphA_ExtendedBuffer_Core_Buffer;
        void* localEntries[1];
    };
    uint32_t spGraphA_iSize;
    uint32_t unk54;
    uint64_t spSubManagersA_pBuffer;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t EventQueueA_pBuffer;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t VariableCache_VariableCacheA_pBuffer;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t VariableCache_VariableQuickLookupA_pBuffer;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t VariableCache_rLock;
    uint64_t VariableCache_spGraphToCacheFor;
    BSSpinLock lock;
    uint64_t slDependentManagerLock;
    uint32_t uiActiveGraph;
};

struct Query {
    uint64_t first;
    uint64_t second;
    bool result;
};

struct ContextScope {
    ContextScope(uint32_t value) : saved(etMemContextS) { etMemContextS = value; }
    ~ContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

struct Locker {
    Locker(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~Locker()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t next = count - 1;
            if (next == 0) {
                lock->owningThread = next;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, next, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }
    BSSpinLock* lock;
};

void BSAnimationGraphManager_VisitActiveGraph_GetGraphVariableFunctor(BSAnimationGraphManager* self, Query* arFunctorC)
{
    ContextScope context(0x73);
    Locker locker(&self->lock);
    uint32_t index = self->uiActiveGraph;
    if (index < self->spGraphA_iSize) {
        void** entries = (self->capacityAndFlags & 0x80000000) ? self->localEntries : self->spGraphA_ExtendedBuffer_Core_Buffer;
        void* entry = entries[index];
        if (entry) {
            arFunctorC->result = BShkbAnimationGraph_GetVariableImpl_NiPoint3(entry, arFunctorC->first, arFunctorC->second);
        }
    }
}
}   // namespace ns_BSAnimationGraphManager_VisitActiveGraph_GetGraphVariableFunctor

// @f4 0x14081ff00  bsanimation/BSAnimationGraphManager.h:183
namespace ns_BSAnimationGraphManager_VisitActiveGraph_GetGraphVariableFunctor_bool {
extern __declspec(thread) uint32_t etMemContextS;

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);
bool BShkbAnimationGraph_GetVariableImpl_bool(void* entry, uint64_t first, uint64_t second);

struct BSAnimationGraphManager {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t spBoundChannelA_pBuffer;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t spBumpedChannelA_pBuffer;
    uint64_t unk30;
    uint64_t unk38;
    uint32_t capacityAndFlags;
    uint32_t unk44;
    union {
        void** spGraphA_ExtendedBuffer_Core_Buffer;
        void* localEntries[1];
    };
    uint32_t spGraphA_iSize;
    uint32_t unk54;
    uint64_t spSubManagersA_pBuffer;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t EventQueueA_pBuffer;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t VariableCache_VariableCacheA_pBuffer;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t VariableCache_VariableQuickLookupA_pBuffer;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t VariableCache_rLock;
    uint64_t VariableCache_spGraphToCacheFor;
    BSSpinLock lock;
    uint64_t slDependentManagerLock;
    uint32_t uiActiveGraph;
};

struct Query {
    uint64_t first;
    uint64_t second;
    bool result;
};

struct ContextScope {
    ContextScope(uint32_t value) : saved(etMemContextS) { etMemContextS = value; }
    ~ContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

struct Locker {
    Locker(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~Locker()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t next = count - 1;
            if (next == 0) {
                lock->owningThread = next;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, next, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }
    BSSpinLock* lock;
};

void BSAnimationGraphManager_VisitActiveGraph_GetGraphVariableFunctor_bool(BSAnimationGraphManager* self, Query* arFunctorC)
{
    ContextScope context(0x73);
    Locker locker(&self->lock);
    uint32_t index = self->uiActiveGraph;
    if (index < self->spGraphA_iSize) {
        void** entries = (self->capacityAndFlags & 0x80000000) ? self->localEntries : self->spGraphA_ExtendedBuffer_Core_Buffer;
        void* entry = entries[index];
        if (entry) {
            arFunctorC->result = BShkbAnimationGraph_GetVariableImpl_bool(entry, arFunctorC->first, arFunctorC->second);
        }
    }
}
}   // namespace ns_BSAnimationGraphManager_VisitActiveGraph_GetGraphVariableFunctor_bool

// @f4 0x14081ffd0  bsanimation/BSAnimationGraphManager.h:183
namespace ns_BSAnimationGraphManager_VisitActiveGraph_GetNameFunctor {
extern __declspec(thread) uint32_t etMemContextS;

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);
void AnimationSystemUtils_GetNameFunctor_operator_call(void* target, uint64_t* entry);

struct BSAnimationGraphManager {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t spBoundChannelA_pBuffer;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t spBumpedChannelA_pBuffer;
    uint64_t unk30;
    uint64_t unk38;
    uint32_t capacityAndFlags;
    uint32_t unk44;
    union {
        uint64_t* spGraphA_ExtendedBuffer_Core_Buffer;
        uint64_t localEntries[1];
    };
    uint32_t spGraphA_iSize;
    uint32_t unk54;
    uint64_t spSubManagersA_pBuffer;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t EventQueueA_pBuffer;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t VariableCache_VariableCacheA_pBuffer;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t VariableCache_VariableQuickLookupA_pBuffer;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t VariableCache_rLock;
    uint64_t VariableCache_spGraphToCacheFor;
    BSSpinLock lock;
    uint64_t slDependentManagerLock;
    uint32_t uiActiveGraph;
};

struct ContextScope {
    ContextScope(uint32_t value) : saved(etMemContextS) { etMemContextS = value; }
    ~ContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

struct Locker {
    Locker(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~Locker()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t next = count - 1;
            if (next == 0) {
                lock->owningThread = next;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, next, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }
    BSSpinLock* lock;
};

void BSAnimationGraphManager_VisitActiveGraph_GetNameFunctor(BSAnimationGraphManager* self, void* arFunctorC)
{
    ContextScope context(0x73);
    Locker locker(&self->lock);
    uint32_t index = self->uiActiveGraph;
    if (index < self->spGraphA_iSize) {
        uint64_t* entries = (self->capacityAndFlags & 0x80000000) ? self->localEntries : self->spGraphA_ExtendedBuffer_Core_Buffer;
        AnimationSystemUtils_GetNameFunctor_operator_call(arFunctorC, &entries[index]);
    }
}
}   // namespace ns_BSAnimationGraphManager_VisitActiveGraph_GetNameFunctor
