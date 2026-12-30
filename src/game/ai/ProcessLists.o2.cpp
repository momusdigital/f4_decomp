// Functions of game/ai/ProcessLists in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "NiPointer.h"
#include <stdint.h>
#include "BSTArray.h"
#include <new>
#include <xmmintrin.h>
#include "NiAVObject.h"

// @f4 0x140f125d0  game/ai/ProcessLists.cpp:1541
namespace ns_ProcessListJobs_AddMuzzleFlashJob {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

class MuzzleFlash;

// What a queued muzzle flash job works on.
struct Unknown_JobData {
    Unknown_JobData(MuzzleFlash* apFlash, float afDeltaTime, bool abRemoved)
        : pFlash(apFlash), fDeltaTime(afDeltaTime), bRemoved(abRemoved)
    {
    }

    MuzzleFlash* pFlash;
    float fDeltaTime;
    bool bRemoved;
};

// A BSTArray of muzzle flash job data on the heap allocator.
struct Unknown_Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// The muzzle flashes the queued jobs update.
extern Unknown_Array ProcessListJobs_MFJobDataA;

// Updates the muzzle flash queued at the index it is given.
void ProcessListJobs_MuzzleFlashJob(void* apData);

namespace BSJobs {

// A list of jobs run together.  src: PC_PDB_2019 BSJobs::JobList
class JobList {
public:
    void AddJob(void (*apFunction)(void*), void* apData, const char* apName);
};

} // namespace BSJobs

namespace ProcessListJobs {

void AddMuzzleFlashJob(BSJobs::JobList& arJobList, MuzzleFlash* apFlash, float afDeltaTime, bool abRemoved);

// Queues apFlash and adds a job that updates it.  src: PC_PDB_2019 0x140f125d0
void AddMuzzleFlashJob(BSJobs::JobList& arJobList, MuzzleFlash* apFlash, float afDeltaTime, bool abRemoved)
{
    Unknown_Functor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.allocator = &ProcessListJobs_MFJobDataA.allocator;
    uint32_t index = ProcessListJobs_MFJobDataA.base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor),
                                                         ProcessListJobs_MFJobDataA.allocator.capacity, sizeof(Unknown_JobData));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != 0xffffffff) {
        new (static_cast<Unknown_JobData*>(ProcessListJobs_MFJobDataA.allocator.data) + index) Unknown_JobData(apFlash, afDeltaTime, abRemoved);
    }
    arJobList.AddJob(ProcessListJobs_MuzzleFlashJob, reinterpret_cast<void*>(static_cast<uintptr_t>(index)), nullptr);
}

} // namespace ProcessListJobs
}   // namespace ns_ProcessListJobs_AddMuzzleFlashJob

// @f4 0x140f12690  game/ai/ProcessLists.cpp:1553
namespace ns_ProcessListJobs_AddRagdollVelocityUpdateJob {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};



// A BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator>.
struct Unknown_Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// The objects whose ragdoll velocities the queued jobs update.
extern Unknown_Array ProcessListJobs_RagdollVelUpdateDataA;

namespace BSJobs {

// A list of jobs run together.  src: PC_PDB_2019 BSJobs::JobList
class JobList {
public:
    void AddJob(void (*apFunction)(void*), void* apData, const char* apName);
};

} // namespace BSJobs

namespace ProcessListJobs {

void RagdollVelocityUpdateJob(void* apData);
void AddRagdollVelocityUpdateJob(BSJobs::JobList& arJobList, NiAVObject* apObj);

// Queues apObj and adds a job for it that updates its ragdoll velocity.  src: PC_PDB_2019 0x140f12690
void AddRagdollVelocityUpdateJob(BSJobs::JobList& arJobList, NiAVObject* apObj)
{
    Unknown_Functor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.allocator = &ProcessListJobs_RagdollVelUpdateDataA.allocator;
    uint32_t index = ProcessListJobs_RagdollVelUpdateDataA.base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor),
                                                         ProcessListJobs_RagdollVelUpdateDataA.allocator.capacity, sizeof(NiPointer<NiAVObject>));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != 0xffffffff) {
        new (static_cast<NiPointer<NiAVObject>*>(ProcessListJobs_RagdollVelUpdateDataA.allocator.data) + index) NiPointer<NiAVObject>(apObj);
    }
    arJobList.AddJob(RagdollVelocityUpdateJob, reinterpret_cast<void*>(static_cast<uintptr_t>(index)), nullptr);
}

} // namespace ProcessListJobs
}   // namespace ns_ProcessListJobs_AddRagdollVelocityUpdateJob
