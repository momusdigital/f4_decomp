// src/f4staging/f4blk_140370000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiAVObject.h"
#include "NiRefObject.h"
#include <intrin.h>
#include <windows.h>

// @f4 0x140372380
namespace f4m_140372380 {
// Shared/TESForms/World/BGSCombinedCellGeometryDB.cpp
// src: PC_PDB_2019 0x140372380
// void BGSCombinedCellGeometryDB::Unpacker::Update(unsigned int aTimeoutMS)

// Gamebryo's reference-counted pointer (NiPointer<T>): null by default, releases its object on destruction.
template <class T>
class NiRefPtr
{
public:
    NiRefPtr() : _ptr(0) {}
    ~NiRefPtr() { T* ptr = _ptr; if (ptr) ptr->DecRefCount(); }
    operator T*() const { return _ptr; }
    T* operator->() const { return _ptr; }

    T* _ptr;
};

namespace BSVisit
{
    enum BSVisitControl { kVisitContinue, kVisitStop };

    template <class Visitor>
    BSVisitControl TraverseScenegraphGeometries(NiAVObject* apObject, Visitor& aVisitor);
}

namespace BGSCombinedCellGeometryDB { class LoadTask; }

// The functor the game's 0x140372270 and the worker thread pass to BSVisit::TraverseScenegraphGeometries.
struct Lambda_140361ff0
{
    BGSCombinedCellGeometryDB::LoadTask* task;

    BSVisit::BSVisitControl operator()(NiAVObject* apObject);
};

namespace BGSCombinedCellGeometryDB
{
    // A load of combined-cell geometry: owns the unpacked scenegraph and the counters the unpacker advances.
    class LoadTask
    {
    public:
        virtual ~LoadTask();

        void DecRefCount() { if (_InterlockedDecrement(&refCount) == 0) delete this; }

        unsigned char unk008[0x30 - 0x8];   // QueuedFile (vtable at 0), BSQueuedResourceCollectionBase
        volatile long refCount;       // 0x30
        long state;                   // 0x34
        unsigned char unk038[0x12c - 0x38];
        volatile long remaining;      // 0x12c
        volatile long processed;      // 0x130
        long priority;                // 0x134
        long unk138;                  // 0x138
    };

    namespace ModelDB
    {
        struct DBTraits
        {
            struct StorageType
            {
                NiRefPtr<NiAVObject> object;
                NiRefPtr<LoadTask> task;
            };
        };
    }

    typedef ModelDB::DBTraits::StorageType StorageType;

    // A fixed-capacity lock-free message queue (BSTCommonMessageQueue<T> is its interface).
    template <class T, unsigned int N>
    class BSTCommonStaticMessageQueue
    {
    public:
        virtual ~BSTCommonStaticMessageQueue();
        virtual bool Push(const T& arMessage);
        virtual bool TryPush(const T& arMessage);
        virtual bool Pop(T& arMessage);
        virtual bool TryPop(T& arMessage);
    };

    class Unpacker
    {
    public:
        void Update(unsigned int aTimeoutMS);

        unsigned char unk000[0x8];   // BSTSingletonSDM<Unpacker, BSTSingletonSDMOpStaticBuffer>
        // BSThread (0x50 B) with the owning ThreadData at +0x50; created as "UnpackTrishapeThread"
        class Thread
        {
        public:
            unsigned char unk000[0x50];
            void* data;
        };
        Thread Threads[1];            // 0x08
        unsigned char unk060[0x20];   // 0x60
        class ThreadData : public BSTCommonStaticMessageQueue<StorageType, 10>
        {
        public:
            unsigned char unk008[0x60500 - 0x8];   // the queue (ObjQueueBase at +0x80), its storage and book-keeping
            HANDLE workSemaphore;       // 0x60500: AddTask releases it, the worker thread and Update wait for it
            HANDLE freeSlotSemaphore;   // 0x60508: released when a queue entry is free again, AddTask waits for it
            HANDLE unk60510;
            HANDLE unk60518;
            CRITICAL_SECTION unk60520;
            volatile long unk60548;
            volatile long unk6054c;
            volatile long unk60550;
            bool unk60554;
            bool unk60555;
        };
        ThreadData Data;              // 0x80
    };
}

void BGSCombinedCellGeometryDB::Unpacker::Update(unsigned int aTimeoutMS)
{
    StorageType data;
    ULONGLONG startTime = GetTickCount64();
    ULONGLONG timeout = aTimeoutMS;

    // Q14: a single-trip outer loop around the time slice; it compiles away and keeps the frame of the original
    int once = 1;
    while (once--)
    {
        do
        {
            if (!Data.TryPop(data))
                break;

            WaitForSingleObject(Data.workSemaphore, 0);
            ReleaseSemaphore(Data.freeSlotSemaphore, 1, NULL);

            LoadTask* task = data.task;
            Lambda_140361ff0 functor;
            functor.task = task;
            BSVisit::TraverseScenegraphGeometries(data.object._ptr, functor);
            _mm_mfence();
            InterlockedIncrement(&task->processed);
            InterlockedDecrement(&task->remaining);
        } while (GetTickCount64() - startTime <= timeout);
    }
}
}   // namespace f4m_140372380
