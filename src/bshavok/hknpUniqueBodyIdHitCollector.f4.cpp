// Functions of bshavok/hknpUniqueBodyIdHitCollector in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <new>
#include "shared/hkTypeIsClass.h"
#include "shared/hkTypeIsPod.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "shared/hkSignal.h"

// @f4 0x141db48f0  bshavok/hknpUniqueBodyIdHitCollector.cpp:14
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hknpUniqueBodyIdHitCollector_dtor {
// Havok's forced inlining.  src: modding community (Havok headers)
#define HK_FORCE_INLINE __forceinline

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (blockAlloc is slot 1)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* buffer, int numBytes);
};
// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator hkArray grows through)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct hkResult {
    hkResult(hkResultEnum b) : m_enum(b) {}
    hkResultEnum m_enum;
};
// Havok's stack-like allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator : public hkMemoryAllocator {
protected:
    // src: PC_PDB_2019 (bound name)
    void* allocateFromNewSlab(int nbytes);
    // src: PC_PDB_2019 (bound name)
    void slowBlockFree(void* p, int nbytes);
public:

    // Takes the next block of the current slab when it fits.  src: modding community (Havok headers)
    HK_FORCE_INLINE void* fastBlockAlloc(int numBytesIn)
    {
        const int numBytes = (numBytesIn + 15) & ~15;
        void* ret = m_cur;
        void* nextPtr = static_cast<char*>(ret) + numBytes;
        if (numBytes <= m_slabSize && nextPtr <= m_end) {
            m_cur = nextPtr;
            return ret;
        }
        return allocateFromNewSlab(numBytes);
    }
    // Gives back the top block of the current slab by moving the top back.  src: modding community (Havok headers)
    HK_FORCE_INLINE void fastBlockFree(void* p, int numBytesIn)
    {
        const int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && static_cast<char*>(p) + numBytes == m_cur && m_firstNonLifoEnd != p) {
            m_cur = p;
        } else {
            slowBlockFree(p, numBytes);
        }
    }

    void* m_impl;               // +08
    int m_slabSize;             // +10
    void* m_cur;                // +18
    void* m_end;                // +20
    void* m_firstNonLifoEnd;    // +28
};
// The thread-local slot of the thread's memory router.  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;
// The allocators of one thread.  src: modding community (Buffout 4 PDB)
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkLifoAllocator& stack() { return m_stack; }
    hkLifoAllocator m_stack;    // +00
};
// Stack blocks for n elements, in 128-byte steps.  src: modding community (Havok headers)
template <class T>
HK_FORCE_INLINE T* hkAllocateStack(int n)
{
    return (hkMemoryRouter::getInstance().stack().fastBlockAlloc((n * (int)sizeof(T) + 127) & ~127));
}
template <class T>
HK_FORCE_INLINE void hkDeallocateStack(T* p, int n)
{
    hkMemoryRouter::getInstance().stack().fastBlockFree(p, (n * (int)sizeof(T) + 127) & ~127);
}




template <class T> struct hkIsPodType { typedef hkTypeIsClass type; };

template <typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkIsPodType<hkHandle<TYPE, INVALID_VALUE, DISCRIMINANT> > { typedef hkTypeIsPod type; };

struct hknpConstraintIdDiscriminant;
struct hknpBodyIdDiscriminant;
// src: modding community (Havok headers)
typedef hkHandle<unsigned int, 0x7fffffff, hknpConstraintIdDiscriminant> hknpConstraintId;
// src: modding community (Havok headers)
struct hknpBodyId : public hkHandle<unsigned int, 0x7fffffff, hknpBodyIdDiscriminant> {
};


// Havok's string pointer (the low bit marks an owned copy).  src: modding community (Buffout 4 PDB)
class hkStringPtr {
public:
    // src: PC_PDB_2019 (bound name)
    ~hkStringPtr();
    const char* m_stringAndFlag;
};

// Havok's four-float vector.  src: modding community (Buffout 4 PDB)
class hkVector4f {
public:
    __m128 m_quad;
};



// The physics world.  src: modding community (Buffout 4 PDB); the signal's name and offset src: reasoned
class hknpWorld : public hkReferencedObject {
public:
    unsigned char pad10[0x4d8];
    hkSignal m_bodiesDestroyedSignal;    // +4E8
};
// Bethesda's physics world.  src: PC_PDB_2019 (class name)
class hknpBSWorld : public hknpWorld {
};
// One query result.  src: modding community (Buffout 4 PDB); fields not needed here
class __declspec(align(16)) hknpCollisionResult {
public:
    unsigned char pad00[0x60];
};
// The base of collectors of query results.  src: modding community (Buffout 4 PDB)
class hknpCollisionQueryCollector : public hkBaseObject {
public:
    virtual void reset() = 0;
    int m_hints;                                 // +08
    __m128 m_earlyOutThreshold;                  // +10
};
// The vector of HK_REAL_HIGH in all four lanes, from Havok's constant table.  src: reasoned
extern const __m128 g_vectorfConstants_34_m128_f32_0;
// Keeps every hit.  src: modding community (Buffout 4 PDB)
class hknpAllHitsCollector : public hknpCollisionQueryCollector {
public:
    HK_FORCE_INLINE virtual ~hknpAllHitsCollector() { reset(); }
    // Forgets the hits and opens the threshold again.  src: modding community (Havok headers)
    virtual void reset()
    {
        m_earlyOutThreshold = g_vectorfConstants_34_m128_f32_0;
        m_hits.clear();
    }
    hkInplaceArray<hknpCollisionResult, 10> m_hits;    // +20
};
// Collects each body once.  src: PC_PDB_2019 0x141db48f0 (class, base, field name and type)
class hknpUniqueBodyIdHitCollector : public hknpAllHitsCollector {
public:
    // src: PC_PDB_2019 (bound name)
    virtual ~hknpUniqueBodyIdHitCollector();

    hkRefPtr<hknpBSWorld> spLatentWorld;    // +3F0
};

// Stops listening to the world; the reference releases it.  src: PC_PDB_2019 0x141db48f0
hknpUniqueBodyIdHitCollector::~hknpUniqueBodyIdHitCollector()
{
    if (spLatentWorld) {
        spLatentWorld->m_bodiesDestroyedSignal.unsubscribeAll(this);
    }
}
}   // namespace ns_hknpUniqueBodyIdHitCollector_dtor
#pragma pop_macro("HK_FORCE_INLINE")
