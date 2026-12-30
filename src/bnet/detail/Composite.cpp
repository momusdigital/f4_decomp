// Functions of bnet/detail/Composite in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <utility>
#include <vector>
#include <intrin.h>
#include <type_traits>
#include <algorithm>
#include <cstring>

// @f4 0x1425ec2b0
namespace ns_bnet_detail_Composite_ctor_FixedVector {
extern void bnet_Job_dtor(void*);
extern void bnet_Job_ctor(void*);
extern void bnet_impl_FixedVector_operator_assign_UniquePtr(void*, const void*);
extern void bnet_impl_FixedVector_clear_UniquePtr(void*);
extern void std_vector_Tidy_Job(void*);
namespace bnet {
class __declspec(novtable) Job { public: unsigned __int64 field08,field10; Job(){bnet_Job_ctor(this);} virtual ~Job(){bnet_Job_dtor(this);} virtual void Execute()=0; };
class IJobCollection { public: virtual ~IJobCollection(){} };
namespace _detail {
struct CollectionStorage { unsigned __int64 data, end, capacity; CollectionStorage():data(0),end(0),capacity(0){} ~CollectionStorage(){std_vector_Tidy_Job(this);} };
struct Collection : CollectionStorage { unsigned __int64 allocator; Collection(const Collection& other):CollectionStorage(),allocator(0){bnet_impl_FixedVector_operator_assign_UniquePtr(this,&other);} ~Collection(){bnet_impl_FixedVector_clear_UniquePtr(this);} };
class Composite: public Job, public IJobCollection { public: Collection entries; Composite(const Collection&); virtual ~Composite(){} virtual void Execute(); };
}}
// src: RTTI Composite vtables and paired destructor, 0x1425ec2b0
bnet::_detail::Composite::Composite(const Collection& other):Job(),IJobCollection(),entries(other) {}
}   // namespace ns_bnet_detail_Composite_ctor_FixedVector

// @f4 0x1425ec320
namespace ns_bnet_detail_Composite_ctor {
struct Object
{
	void** pVtable;
	char pad08[0x10];
	void** pVtable18;
	unsigned __int64 u20;
	unsigned __int64 u28;
	unsigned __int64 u30;
	unsigned __int64 u38;
};
extern void* bnet_detail_Composite_vftable_Job[];
void bnet_Job_ctor(Object* apThis);
extern void* bnet_detail_Composite_vftable_IJobCollection[];

Object* bnet_detail_Composite_ctor(Object* apThis)
{
	bnet_Job_ctor(apThis);
	apThis->pVtable = bnet_detail_Composite_vftable_Job;
	apThis->pVtable18 = bnet_detail_Composite_vftable_IJobCollection;
	apThis->u20 = 0;
	apThis->u28 = 0;
	apThis->u30 = 0;
	apThis->u38 = 0;
	return apThis;
}
}   // namespace ns_bnet_detail_Composite_ctor

// @f4 0x1425ec3a0
namespace ns_bnet_detail_Composite_dtor {
extern void bnet_Job_dtor(void*);
extern void bnet_impl_FixedVector_clear_UniquePtr(void*);
extern void std_vector_Tidy_Job(void*);
namespace bnet {
class __declspec(novtable) Job { public: unsigned __int64 field08,field10; virtual ~Job(){bnet_Job_dtor(this);} virtual void Execute()=0; };
class IJobCollection { public: virtual ~IJobCollection(){} };
namespace _detail {
struct CollectionStorage { unsigned __int64 data, end, capacity, allocator; ~CollectionStorage(){std_vector_Tidy_Job(this);} };
struct Collection : CollectionStorage { ~Collection(){bnet_impl_FixedVector_clear_UniquePtr(this);} };
class Composite: public Job, public IJobCollection { public: Collection entries; virtual ~Composite(); virtual void Execute(); };
}}
// src: RTTI Composite vtables and destructor member/base cleanup, 0x1425ec3a0
bnet::_detail::Composite::~Composite() {}
}   // namespace ns_bnet_detail_Composite_dtor

// @f4 0x1425ec710
namespace ns_bnet_detail_Composite_AppendNewJobs {
// src: string "vector<T> too long".
extern const char str_vector_T_too_long[];

namespace bnet
{
class Job;

// src: reasoned from the owned job pointer and its destruction callback.
struct FinishedJob
{
    Job* job;
    void (*destroy)(Job*);

    FinishedJob(FinishedJob&& other)
        : job(other.job), destroy(other.destroy)
    {
        other.job = nullptr;
        other.destroy = nullptr;
    }

    ~FinishedJob()
    {
        if (destroy)
            destroy(job);
        job = nullptr;
    }
};

// src: reasoned from the null check before destroying a finished job.
template <class T>
struct FinishedJobAllocator : std::allocator<T>
{
    template <class U>
    struct rebind
    {
        typedef FinishedJobAllocator<U> other;
    };

    void destroy(T* entry)
    {
        if (entry)
            entry->~T();
    }
};

typedef std::vector<FinishedJob, FinishedJobAllocator<FinishedJob>> FinishedJobVector;

// src: reasoned from the begin, end, and capacity pointers.
struct FinishedJobRange
{
    FinishedJob* first;
    FinishedJob* last;
    FinishedJob* storageEnd;
};

// src: reasoned from the cached size and ten inline entries.
struct FinishedJobList : FinishedJobRange
{
    static const size_t InlineCapacity = 10;
    size_t count;
    FinishedJob inlineJobs[InlineCapacity];
};

// src: reasoned from virtual collection and access to finished jobs.
class FinishedJobSource
{
public:
    virtual void CollectFinished();
    virtual void ClearFinished();
    virtual FinishedJobVector& GetFinishedJobs();
};

namespace _detail
{
// src: RTTI Composite; the collection call and finished-job storage describe its role.
class Composite
{
public:
    virtual ~Composite();
    virtual void Start();
    virtual void Update();
    virtual void Cancel();
    virtual bool IsFinished() const;
    virtual void CollectFinished();
    virtual void OnStart();
    virtual void OnFinish();
    virtual FinishedJobSource* GetCollection();

    void bnet_detail_Composite_AppendNewJobs();

private:
    Job* parentJob;
    void* collectionInterface;
    FinishedJobSource* collection;
    FinishedJobList finishedJobs;
};
}
}

void bnet_impl_FixedVector_CopyStaticToDynamic_UniquePtr(bnet::FinishedJobList* jobs, size_t capacity);
void std_vector_Reallocate_Job(bnet::FinishedJobList* jobs, size_t capacity);
void std_vector_Reserve_Job(bnet::FinishedJobRange* jobs, size_t additional);
void std_vector_push_back_Job(bnet::FinishedJobRange* jobs, bnet::FinishedJob&& job);

// src: reasoned from gathering finished jobs and moving them into the composite.
void bnet::_detail::Composite::bnet_detail_Composite_AppendNewJobs()
{
    FinishedJobSource* source = GetCollection();
    source->CollectFinished();
    FinishedJobVector& incoming = source->GetFinishedJobs();
    FinishedJobList* jobs = &finishedJobs;

    const size_t required = jobs->count + incoming.size();
    const size_t capacity = jobs->first != jobs->last
        ? static_cast<size_t>(jobs->storageEnd - jobs->first)
        : FinishedJobList::InlineCapacity;
    if (required > capacity && static_cast<size_t>(jobs->storageEnd - jobs->first) < required)
    {
        if (required > static_cast<size_t>(-1) / sizeof(FinishedJob))
            std::_Xlength_error(str_vector_T_too_long);
        std_vector_Reallocate_Job(jobs, required);
    }

    for (auto job = incoming.begin(), end = incoming.end(); job != end; ++job)
    {
        FinishedJob* entry = &*job;
        if (jobs->first != jobs->last)
        {
            if (entry < jobs->last && jobs->first <= entry)
            {
                const ptrdiff_t index = entry - jobs->first;
                if (jobs->last == jobs->storageEnd)
                    std_vector_Reserve_Job(jobs, 1);
                // Q14: Resolve the source slot before constructing the new entry.
                FinishedJob* relocatedJob = jobs->first + index;
                new (jobs->last) FinishedJob(std::move(*relocatedJob));
            }
            else
            {
                if (jobs->last == jobs->storageEnd)
                    std_vector_Reserve_Job(jobs, 1);
                new (jobs->last) FinishedJob(std::move(*entry));
            }
            ++jobs->last;
            jobs->count = jobs->last - jobs->first;
        }
        else
        {
            const size_t nextCount = jobs->count + 1;
            if (nextCount > FinishedJobList::InlineCapacity)
            {
                bnet_impl_FixedVector_CopyStaticToDynamic_UniquePtr(jobs, nextCount);
                std_vector_push_back_Job(jobs, std::move(*entry));
                jobs->count = jobs->last - jobs->first;
            }
            else
            {
                // Q14: Reuse the checked count to compute the inline slot.
                new (&jobs->inlineJobs[nextCount - 1]) FinishedJob(std::move(*entry));
                ++jobs->count;
            }
        }
    }

    incoming.clear();
}
}   // namespace ns_bnet_detail_Composite_AppendNewJobs

// @f4 0x1425ec940
namespace ns_bnet_detail_Composite_ClearCompletedJobs {
namespace bnet {
class Job {
public:
    virtual ~Job();
    virtual void UnknownVirtual08();
    virtual void Tick();
    virtual void UnknownVirtual18();
    virtual void SetError(uint64_t error); // inferred from error propagation
    virtual bool IsFinished(); // inferred
    uint64_t error;
    uint32_t started;
    uint32_t errorReported;
};

class IJobCollection {
public:
    virtual void UnknownVirtual00();
};

template<class T> struct UniquePtr {
    T* ptr;
    void (*deleter)(T*); // guessed: second word swapped with the pointer
    void Swap(UniquePtr& kOther) {
        void (*pTempDeleter)(T*) = deleter; deleter = kOther.deleter; kOther.deleter = pTempDeleter;
        T* pTemp = ptr; ptr = kOther.ptr; kOther.ptr = pTemp;
    }
};

template<class T, size_t N> struct SmallVector { // inferred
    T* first;
    T* last;
    T* limit;
    size_t count;
    T local[N]; // ten jobs fit inline before the vector allocates

    T* begin() { return first != last ? first : local; }
    T& operator[](size_t i) { return first != last ? first[i] : local[i]; }
};

namespace _detail {
class Composite;
}
}

bnet::UniquePtr<bnet::Job>* bnet_detail_Composite_End(bnet::_detail::Composite* pThis); // end() of the job vector
void bnet_impl_FixedVector_resize_UniquePtr(bnet::SmallVector<bnet::UniquePtr<bnet::Job>, 10>* pVector, size_t uiCount); // resize

namespace bnet {
namespace _detail {
class Composite : public Job, public IJobCollection {
public:
    virtual void CollectFinished(); // inferred
    SmallVector<UniquePtr<Job>, 10> jobs;
};
}
}

// src: reasoned 0x1425ec940, Composite virtual slot 6: drop the finished jobs, keep the rest in order
void bnet::_detail::Composite::CollectFinished()
{
    bool bFoundFinished = false;
    size_t uiKept = 0;
    for (UniquePtr<Job>* pJob = jobs.begin(); pJob != bnet_detail_Composite_End(this); ++pJob) {
        if (pJob->ptr->IsFinished()) {
            bFoundFinished = true;
        } else {
            if (bFoundFinished) {
                jobs[uiKept].Swap(*pJob);
            }
            ++uiKept;
        }
    }
    bnet_impl_FixedVector_resize_UniquePtr(&jobs, uiKept);
}
}   // namespace ns_bnet_detail_Composite_ClearCompletedJobs

// @f4 0x1425ecbc0
namespace ns_bnet_detail_Composite_DoAbort {
struct HandlerEntry {
    void* handler;
    void* context;
};

// A vector that keeps its first elements inline; the heap pointer equals the marker while inline storage is used.
struct HandlerVector {
    HandlerEntry* heapData;
    HandlerEntry* inlineMarker;
    uint64_t capacity;
    uint64_t count;
    HandlerEntry inlineData[1];

    HandlerEntry* begin() { return heapData != inlineMarker ? heapData : inlineData; }
    HandlerEntry* end() { return heapData != inlineMarker ? heapData + count : inlineData + count; }
};

struct HandlerOwner;

void bnet_detail_Composite_AppendNewJobs(HandlerOwner* owner);
void bnet_Job_Abort(void* handler);

struct HandlerOwner {
    uint8_t pad00[0x20];
    HandlerVector handlers;

    void bnet_detail_Composite_DoAbort();
};

// Flushes pending work, then notifies every registered handler.
void HandlerOwner::bnet_detail_Composite_DoAbort() {
    bnet_detail_Composite_AppendNewJobs(this);
    HandlerVector& list = handlers;
    for (HandlerEntry* it = list.begin(), *last = list.end(); it != last; ++it) {
        bnet_Job_Abort(it->handler);
    }
}
}   // namespace ns_bnet_detail_Composite_DoAbort

// @f4 0x1425ecc30
namespace ns_bnet_detail_Composite_DoIsCompleted {
struct Inner
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual bool IsReady(); // slot 4
};

struct Object
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void unk05();
    virtual void unk06();
    virtual Inner* GetInner(); // slot 7

    bool bnet_detail_Composite_DoIsCompleted();

    uint8_t       unk08[8];
    volatile long active;  // 0x10
    uint8_t       unk14[0x24];
    void*         pending; // 0x38
};

bool Object::bnet_detail_Composite_DoIsCompleted()
{
    if (_InterlockedOr(&active, 0) && !pending && GetInner()->IsReady())
    {
        return true;
    }
    return false;
}
}   // namespace ns_bnet_detail_Composite_DoIsCompleted

// @f4 0x1425ecc80
void bnet_detail_Composite_AppendNewJobs();

void bnet_detail_Composite_DoPump(void)
{
    bnet_detail_Composite_AppendNewJobs();
    return;
}

// @f4 0x1425ecc90
namespace ns_bnet_detail_Composite_End {
// A 16-byte slot.
struct Slot {
    uint64_t unk00;
    uint64_t unk08;
};

// Storage that uses its inline slots when begin equals end.
struct SlotStorage {
    Slot* begin;
    Slot* end;
    uint64_t unk10;
    uint64_t index;
    Slot inlineSlots[1];
};

struct Owner {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    SlotStorage storage;
};

// bnet_detail_Composite_End: returns the slot at the storage's current index.  src: reasoned name (placeholder kept)
Slot* bnet_detail_Composite_End(Owner* self)
{
    SlotStorage* storage = &self->storage;
    if (storage->begin != storage->end)
        return &storage->begin[storage->index];
    return &storage->inlineSlots[storage->index];
}
}   // namespace ns_bnet_detail_Composite_End

// @f4 0x1425ecd40
struct Cleanup;

struct ActionTable
{
    char pad[0x18];
    void (*invoke)(void*, Cleanup*);
};

struct Action
{
    ActionTable* table;
};

struct SourceTable
{
    char pad[0x40];
    Action* (*get)(void*);
};

struct Source
{
    SourceTable* table;
};

struct Cleanup
{
    void* object;
    void (*release)(void*);
    ~Cleanup()
    {
        if (release)
            release(object);
        object = 0;
    }
};

void bnet_detail_Composite_Push(Source* source, Cleanup cleanup)
{
    Source* base = reinterpret_cast<Source*>(reinterpret_cast<char*>(source) - 0x18);
    Action* action = base->table->get(base);
    action->table->invoke(action, &cleanup);
}

// @f4 0x1425fab50
class bnet_detail_Composite_Count_Part
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual int64_t GetSize(); // 0x28
};

// Reasoned: the part's size (virtual 0x38 then 0x28) plus the extra size (0x38).
class bnet_detail_Composite_Count_Object
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual bnet_detail_Composite_Count_Part* GetPart(); // 0x38

    int64_t bnet_detail_Composite_Count();

    uint8_t unk08[0x30];
    int64_t extra; // 0x38
};

int64_t bnet_detail_Composite_Count_Object::bnet_detail_Composite_Count()
{
    bnet_detail_Composite_Count_Part* part = GetPart();
    int64_t e = extra;
    return part->GetSize() + e;
}
