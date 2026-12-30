// Functions of shared/animation/SimpleAnimationGraphManagerHolder in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "Setting.h"
#include <intrin.h>
#include <cstring>
#include "shared/FixedLengthMemoryManagementPol.h"
#include "shared/BSStringT.h"
#include "shared/BSStaticStringT.h"
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include "IAnimationGraphManagerHolder.h"
#include "types/ScrapHeap.h"
#include "types/QueuedChildren.h"
#include "types/BSAnimationGraphManager.h"
#include "types/SimpleAnimationGraphManagerHolder.h"

// @f4 0x1408217b0  shared/animation/SimpleAnimationGraphManagerHolder.cpp:80
namespace ns_SimpleAnimationGraphManagerHolder_CreateBackgroundSimpleManager_BSScrapArray {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
class MemoryManager {
public:
    static MemoryManager& GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
    void* Allocate(size_t size, unsigned alignment, bool aligned);
protected:
    static void UpdateInitState(char*, unsigned*);
};

enum MEM_CONTEXT {};
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bUnknown, const char* pFile, int iLine)
        : eOldContext(static_cast<MEM_CONTEXT>(etMemContextS))
    {
        etMemContextS = eContext;
    }
    ~AutoMemContext() { etMemContextS = eOldContext; }

    MEM_CONTEXT eOldContext;
};

enum IO_TASK_PRIORITY {};
enum BS_TASK_STATE {};
template<class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {};

template<class T> class NiPointer {
public:
    T* m_pObject;
    void operator=(T* task) {
        T* old = m_pObject;
        if (old != task) {
            if (task)
                _InterlockedIncrement(&task->iRefCount);
            m_pObject = task;
            if (old)
                old->DecRefCount();
        }
    }
};
class IOTask {
public:
    virtual ~IOTask();
    long DecRefCount() {
        long count = _InterlockedDecrement(&iRefCount);
        if (count == 0)
            delete this;
        return count;
    }
    uint64_t iKey;
    IOTask* pLeft;
    IOTask* pRight;
    IOTask** ppRoot;
    uint64_t uiParentAndBlack;
    volatile long iRefCount; // 32-bit interlocked counter
    BS_TASK_STATE eState;
    const bool bPausable;
};
class QueuedFile : public IOTask {
public:
    void QueueMe();
    MEM_CONTEXT eContext;
    NiPointer<QueuedFile> spParent;
    QueuedChildren* pChildren;
    volatile unsigned uiState;
};
namespace BSResource {
class IEntryDB {
public:
    class PostFlushNotify {
    public:
        virtual ~PostFlushNotify();
        unsigned uiUnknown08; // meaning unknown
        PostFlushNotify* uiUnknown10; // meaning unknown
    };
};
template<class Traits> class EntryDB;
}
class BSQueuedResourceCollectionBase : public QueuedFile, public BSResource::IEntryDB::PostFlushNotify {
    unsigned uiUnknown78; // meaning unknown
    unsigned uiUnknown7C; // meaning unknown
    bool uiUnknown80; // meaning unknown
};
template<unsigned Bytes> class BSTSmallArrayHeapAllocator {
    unsigned uiCapacity;
    union { void* pHeapBuffer; char buffer[Bytes]; }; // inline storage for handle entries
};
namespace BSStringPool { class Entry; }
template<class DB, unsigned Count> class BSQueuedResourceCollection : public BSQueuedResourceCollectionBase {
    struct HandleEntry {
        void* Handle;
        BSFixedString Name;
        unsigned NextBusy;
    };
    BSTArray<HandleEntry, BSTSmallArrayHeapAllocator<sizeof(HandleEntry)*Count> > handles;
    unsigned uiUnknownC8; // meaning unknown
};
namespace BShkbHkxDB {
struct DBTraits;
class QueuedHandles : public BSQueuedResourceCollection<BSResource::EntryDB<DBTraits>, 2> {
    void* pArg;
    void (*pCallback)(void*);
};
}

typedef BSScrapArray<BSStaticStringT<260> > ProjectFiles;
class IAnimationGraphManagerLoadingTask : public BShkbHkxDB::QueuedHandles {
protected:
    IAnimationGraphManagerLoadingTask(const ProjectFiles&, IO_TASK_PRIORITY);
    BSStaticStringT<260> projectFiles[2]; // holds up to two project paths
    unsigned loadingState; // inferred from cancellation and completion tests
};
class SimpleAnimationGraphManagerHolder;
class SimpleAnimationGraphManagerLoadingTask : public IAnimationGraphManagerLoadingTask {
public:
    SimpleAnimationGraphManagerLoadingTask(const ProjectFiles& files, IO_TASK_PRIORITY priority,
                                          SimpleAnimationGraphManagerHolder* holder)
        : IAnimationGraphManagerLoadingTask(files, priority), holder(holder) {}
    virtual ~SimpleAnimationGraphManagerLoadingTask();
    static void* operator new(size_t size) {
        return MemoryManager::GetSingleton().Allocate(size, 0, false);
    }
private:
    SimpleAnimationGraphManagerHolder* holder;
};
struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy> class BSTSmartPointer { T* pPtr; };
class SimpleAnimationGraphManagerHolder : public IAnimationGraphManagerHolder {
protected:
    bool CreateBackgroundSimpleManager(const ProjectFiles& arProjectFilenameA, IO_TASK_PRIORITY aePriority);
private:
    void ClearLoadingTask();
    BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> spAnimationGraphManager;
    NiPointer<SimpleAnimationGraphManagerLoadingTask> spLoadingTask;
};

// src: PC_PDB_2019 0x1408217b0
bool SimpleAnimationGraphManagerHolder::CreateBackgroundSimpleManager(
    const ProjectFiles& arProjectFilenameA, IO_TASK_PRIORITY aePriority)
{
    AutoMemContext context(static_cast<MEM_CONTEXT>(115), false, 0, 0);
    if (arProjectFilenameA.size > 0) {
        ClearLoadingTask();
        spLoadingTask = new SimpleAnimationGraphManagerLoadingTask(arProjectFilenameA, aePriority, this);
        if (spLoadingTask.m_pObject) {
            spLoadingTask.m_pObject->QueueMe();
            return spLoadingTask.m_pObject->eState != 0;
        }
    }
    return false;
}
}   // namespace ns_SimpleAnimationGraphManagerHolder_CreateBackgroundSimpleManager_BSScrapArray

// @f4 0x1408218e0  shared/animation/SimpleAnimationGraphManagerHolder.cpp:101
namespace ns_SimpleAnimationGraphManagerHolder_CreateBackgroundSimpleManager_NiAVObject {
extern "C" unsigned tls_index;                    // _tls_index
extern "C" __declspec(thread) int etMemContextS;      // src: PDB 1.10.155

extern "C" const unsigned char BSTArrayBase_IAllocatorFunctor_vftable[];       // BSTArrayBase::IAllocatorFunctor vftable  // src: PDB 1.10.155
extern "C" const unsigned char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];       // BSTArrayAllocatorFunctor<BSScrapArrayAllocator> vftable  // src: PDB 1.10.155

struct BSScrapArrayAllocator                          // src: PDB 1.10.155
{
    ScrapHeap* pScrapHeap;       // +0x00
    void* pBuffer;               // +0x08
    uint32_t uiAllocSize;        // +0x10
};

// BSStaticStringT<char, 260, FixedLengthMemoryManagementPol>.  src: PDB 1.10.155
struct StaticString260
{
    char text[0x104];            // +0x000
    uint32_t length;             // +0x104
    void* dynamicData;           // +0x108
    uint32_t flags;              // +0x110
    uint32_t pad;                // +0x114
};

// BSTArray<BSStaticStringT<260>, BSScrapArrayAllocator>.  src: PDB 1.10.155
struct StaticStringArray : BSScrapArrayAllocator, BSTArrayBase
{
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>.  src: PDB 1.10.155
struct ScrapAllocatorFunctor
{
    const unsigned char* vftable;
    BSScrapArrayAllocator* pAllocator;

    ScrapAllocatorFunctor(BSScrapArrayAllocator* allocator)
        : vftable(BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable), pAllocator(allocator) {}
};

// Saves and restores the thread-local allocation tag.  src: PDB 1.10.155
struct TagGuard
{
    int saved;
    TagGuard() : saved(etMemContextS) { etMemContextS = 0x73; }
    ~TagGuard() { etMemContextS = saved; }
};

extern "C" void BSFixedString_ctor(BSFixedString* str);                       // BSFixedString::BSFixedString  // src: PDB 1.10.155
extern "C" void BSTArrayBase_ctor(BSTArrayBase* base);                       // BSTArrayBase::BSTArrayBase  // src: PDB 1.10.155
extern "C" bool AnimationSystemUtils_RetrieveBehaviorGraphDataFrom3D(void* ar3DForInfo, int, BSFixedString* strPath);  // AnimationSystemUtils::RetrieveBehaviorGraphDataFrom3D  // src: PDB 1.10.155
extern "C" const char* BSFixedString_QString(BSFixedString* str);                // BSFixedString::QString  // src: PDB 1.10.155
extern "C" void BSStringT_char_260_FixedLengthMemoryManagementPol_Set(StaticString260* dest, const char* src, int);  // BSStringT::Set  // src: PDB 1.10.155
extern "C" bool SimpleAnimationGraphManagerHolder_CreateBackgroundSimpleManager_BSScrapArray(void* holder, StaticStringArray* paths, int priority);  // CreateBackgroundSimpleManager  // src: PDB 1.10.155
extern "C" void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator* allocator);        // BSScrapArrayAllocator::Deallocate  // src: PDB 1.10.155
extern "C" void BSTArrayBase_dtor(BSTArrayBase* base);                       // BSTArrayBase::~BSTArrayBase  // src: PDB 1.10.155
extern "C" void BSFixedString_dtor(BSFixedString* str);                       // BSFixedString::~BSFixedString  // src: PDB 1.10.155

// SimpleAnimationGraphManagerHolder::CreateBackgroundSimpleManager  src: PDB 1.10.155
bool SimpleAnimationGraphManagerHolder_CreateBackgroundSimpleManager_NiAVObject(SimpleAnimationGraphManagerHolder* holder, void* ar3DForInfo, int aePriority)
{
    TagGuard guard;
    bool result = false;

    BSFixedString strPath;
    BSFixedString_ctor(&strPath);

    StaticStringArray filePathA;
    filePathA.pScrapHeap = nullptr;
    filePathA.pBuffer = nullptr;
    filePathA.uiAllocSize = 0;
    BSTArrayBase_ctor(&filePathA);

    if (AnimationSystemUtils_RetrieveBehaviorGraphDataFrom3D(ar3DForInfo, 0, &strPath))
    {
        ScrapAllocatorFunctor functor(&filePathA);
        uint32_t index = filePathA.AddUninitialized(
            *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&functor),
            filePathA.uiAllocSize, 0x118u);
        functor.vftable = BSTArrayBase_IAllocatorFunctor_vftable;

        if (index != 0xFFFFFFFFu)
        {
            StaticString260* slot = reinterpret_cast<StaticString260*>(filePathA.pBuffer) + index;
            if (slot != nullptr)
            {
                const char* pathText = BSFixedString_QString(&strPath);
                slot->dynamicData = nullptr;
                slot->flags = 0;
                BSStringT_char_260_FixedLengthMemoryManagementPol_Set(slot, pathText, 0);
            }
        }

        result = SimpleAnimationGraphManagerHolder_CreateBackgroundSimpleManager_BSScrapArray(holder, &filePathA, aePriority);
    }

    if (filePathA.pBuffer != nullptr)
    {
        uint32_t count = filePathA.size;
        if (count != 0)
        {
            __int64 remaining = count;
            StaticString260* element = reinterpret_cast<StaticString260*>(filePathA.pBuffer);
            do
            {
                if (element->dynamicData != nullptr)
                    element->dynamicData = nullptr;
                ++element;
            } while (--remaining != 0);
        }
        BSScrapArrayAllocator_Deallocate(&filePathA);
        filePathA.size = 0;
    }

    BSTArrayBase_dtor(&filePathA);
    BSFixedString_dtor(&strPath);
    return result;
}
}   // namespace ns_SimpleAnimationGraphManagerHolder_CreateBackgroundSimpleManager_NiAVObject
