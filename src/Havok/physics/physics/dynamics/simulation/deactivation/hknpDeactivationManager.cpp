// Functions of Havok/physics/physics/dynamics/simulation/deactivation/hknpDeactivationManager in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <new>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "hknpSolverInfo.h"
#include <windows.h>
#include <cstdint>
#include "BSTArray.h"
#include <stdint.h>
#include <emmintrin.h>
#include "shared/ValueBuffer.h"
#include "shared/hkBitFieldBase.h"
#include "shared/hkBitFieldStorage.h"
#include "shared/hkPtrAndInt.h"
#include "shared/hkSlot.h"
#include "shared/hkTypeIsClass.h"
#include "shared/hkTypeIsPod.h"
#include "shared/hknpBroadPhase.h"
#include "shared/hknpConstraintIdDiscriminant.h"
#include "shared/hknpDeactivationState.h"
#include "shared/hknpSimulation.h"
#include "shared/hknpStepInput.h"
#include "shared/hknpThreadSafetyCheck.h"
#include "shared/hkpSolverResults.h"
#include "shared/hkFixedArray.h"
#include "hknpCollisionTypes.h"
#include "hkAabb16.h"
#include "shared/hkSignal.h"
#include "fields/hknpDeactivatedIsland.h"
#include "fields/hknpCollisionCache.h"
#include "types/hknpIslandIdDiscriminant.h"
#include "types/hkThreadLocalBlockStreamAllocator.h"
#include "types/hknpBodyIdBaseDiscriminant.h"
#include "types/hknpBodyIdPair.h"
#include "types/hkBlockStreamAllocator.h"
#include "types/hknpSolverIdDiscriminant.h"
#include "types/hknpIdxRange.h"
#include "types/hkUnionFind.h"

// @f4 0x141754e40  Havok/physics/physics/dynamics/simulation/deactivation/hknpDeactivationManager.cpp:115
// src: PC_PDB_2019 0x141754e40 (declaration types; members are read and written at byte offsets)

uint64_t hknpDeactivatedIsland_ctor(uint8_t* self)
{
    *(uint32_t *)&((fields::hknpDeactivatedIsland *)self)->m_inactiveChildCaches_m_numElements = 0;
    *(uint64_t *)&((fields::hknpDeactivatedIsland *)self)->m_bodyIds_m_data = (uint64_t)0;
    *(uint32_t *)&((fields::hknpDeactivatedIsland *)self)->m_bodyIds_m_size = 0;
    ((uint32_t*)(self + 0x2c))[0] = 0x80000000u;
    *(uint64_t *)&((fields::hknpDeactivatedIsland *)self)->m_activationListeners_m_data = (uint64_t)0;
    *(uint32_t *)&((fields::hknpDeactivatedIsland *)self)->m_activationListeners_m_size = 0;
    ((uint32_t*)(self + 0x3c))[0] = 0x80000000u;
    *(uint64_t *)&((fields::hknpDeactivatedIsland *)self)->m_bodyPairsWithoutCache_m_data = (uint64_t)0;
    *(uint32_t *)&((fields::hknpDeactivatedIsland *)self)->m_bodyPairsWithoutCache_m_size = 0;
    ((uint64_t*)(self + 0x4c))[0] = 0xffffffff80000000ull;
    *(uint64_t*)(self) = (uint64_t)0;
    *(uint32_t *)&((fields::hknpDeactivatedIsland *)self)->m_inactiveCaches_m_numElements = 0;
    *(uint16_t*)(self + 0x58) = (uint16_t)0;
    ((fields::hknpDeactivatedIsland *)self)->m_garbageIndex = (uint16_t)0xffff;
    ((fields::hknpDeactivatedIsland *)self)->m_headConnectedIslandId_m_value = (uint16_t)0xffff;
    return (uint64_t)self;
}

// @f4 0x141754e90  Havok/physics/physics/dynamics/simulation/deactivation/hknpDeactivationManager.cpp:126
namespace ns_hknpDeactivatedIsland_deleteAllCaches {
struct hknpDeactivatedIsland;

struct hknpDeactivatedIsland
{
    void* m_inactiveCaches_m_startBlock; // +0x0
    uint8_t pad8[0x4];
    int m_inactiveCaches_m_numElements; // +0xc
    uint8_t pad10[0x38];
    int m_bodyPairsWithoutCache_m_size; // +0x48
    int deleteAllCaches();
};


int hknpDeactivatedIsland::deleteAllCaches()
{
    m_inactiveCaches_m_startBlock = 0;
    m_inactiveCaches_m_numElements = 0;
    m_bodyPairsWithoutCache_m_size = 0;
    return 0;
}
}   // namespace ns_hknpDeactivatedIsland_deleteAllCaches

// @f4 0x141754eb0  Havok/physics/physics/dynamics/simulation/deactivation/hknpDeactivationManager.cpp:132
namespace ns_hknpDeactivatedIsland_findActivationInfo {
struct ActivationInfo
{
    uint64_t first;
    uint64_t second;
};

struct Key
{
    uint64_t first;
    uint64_t second;
};

struct hknpDeactivatedIsland
{
    uint64_t m_inactiveCaches_m_startBlock;
    uint64_t unk08;
    uint64_t m_inactiveChildCaches_m_startBlock;
    uint64_t unk18;
    uint64_t m_bodyIds_m_data;
    uint64_t unk28;
    ActivationInfo* m_activationListeners_m_data;
    int32_t m_activationListeners_m_size;
    uint32_t findActivationInfo(const Key* key);
};

uint32_t hknpDeactivatedIsland::findActivationInfo(const Key* ref)
{
    int64_t count = m_activationListeners_m_size;
    uint32_t index = 0;
    for (int64_t i = 0; i < count; ++i)
    {
        if (m_activationListeners_m_data[i].first == ref->first && m_activationListeners_m_data[i].second == ref->second)
            return index;
        ++index;
    }
    return UINT32_MAX;
}
}   // namespace ns_hknpDeactivatedIsland_findActivationInfo

// @f4 0x141754f00  Havok/physics/physics/dynamics/simulation/deactivation/hknpDeactivationManager.cpp:81
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hknpDeactivationManager_ctor {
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

    // Takes a buffer for at least reqNumInOut elements and gives back how many fit.  src: modding community
    // (Havok headers)
    template <class T>
    HK_FORCE_INLINE T* _bufAlloc(int& reqNumInOut)
    {
        int n = reqNumInOut * (int)sizeof(T);
        T* p = bufAlloc(n);
        reqNumInOut = n / (int)sizeof(T);
        return p;
    }
};
// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator hkArray grows through)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
// The result of a Havok operation.  src: modding community (Buffout 4 PDB)
enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };
struct hkResult {
    hkResult(hkResultEnum b) : m_enum(b) {}
    hkResultEnum m_enum;
};
// The thread-local slot of the thread's memory router.  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;
// The allocators of one thread.  src: modding community (Buffout 4 PDB)
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkLifoAllocator& stack() { return m_stack; }
    hkMemoryAllocator& heap() { return *m_heap; }
    hkLifoAllocator m_stack;    // +00
    // The temp and solver allocators before the heap.  src: reasoned
    unsigned char pad30[0x28];
    hkMemoryAllocator* m_heap;  // +58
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

// The root of Havok's classes with virtual functions.  src: modding community (Buffout 4 PDB)
class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

// The base of Havok's reference-counted objects.  src: modding community (Buffout 4 PDB)
class hkReferencedObject : public hkBaseObject {
public:
    // Slot order: src: reasoned (deleteThisReferencedObject is slot 3)
    virtual ~hkReferencedObject() {}
    virtual void* getClassType();
    virtual void* __first_virtual_table_function__();
    virtual void deleteThisReferencedObject() const;

    // A new object holds one reference and has no size of its own until the heap gives one.  src: reasoned
    HK_FORCE_INLINE hkReferencedObject() : m_memSizeAndRefCount(0xffff0001) {}

    // Adds one reference (the count is the low 16 bits; objects with no size are static and never counted).
    // src: reasoned
    HK_FORCE_INLINE void addReference() const
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_memSizeAndRefCount), newValue, oldValue) != oldValue);
        }
    }

    // Drops one reference (the count is the low 16 bits; objects with no size are static and never counted).
    // src: reasoned
    HK_FORCE_INLINE void removeReference() const
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_memSizeAndRefCount), newValue, oldValue) != oldValue);
            if ((newValue & 0xFFFF) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    union {
        long m_memSizeAndRefCount;
        struct {
            unsigned short m_referenceCount;
            unsigned short m_memSize;
        };
    };
};

// A counted reference to a Havok object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkRefPtr {
public:
    hkRefPtr() : m_pntr(0) {}
    HK_FORCE_INLINE hkRefPtr(T* e)
    {
        if (e)
            e->addReference();
        m_pntr = e;
    }
    HK_FORCE_INLINE hkRefPtr(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
            rp.m_pntr->addReference();
        m_pntr = rp.m_pntr;
    }
    HK_FORCE_INLINE hkRefPtr& operator=(T* e)
    {
        if (e)
            e->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = e;
        return *this;
    }
    HK_FORCE_INLINE hkRefPtr& operator=(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
            rp.m_pntr->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = rp.m_pntr;
        return *this;
    }
    HK_FORCE_INLINE void setAndDontIncrementRefCount(T* e)
    {
        if (m_pntr && m_pntr != e)
            m_pntr->removeReference();
        m_pntr = e;
    }
    HK_FORCE_INLINE ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }
    T* val() const { return m_pntr; }
    T* operator->() const { return m_pntr; }
    operator T*() const { return m_pntr; }
    T* m_pntr;
};

template <class T> struct hkIsPodType { typedef hkTypeIsClass type; };
template <> struct hkIsPodType<char> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<unsigned char> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<short> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<unsigned short> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<int> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<unsigned int> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<float> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<double> { typedef hkTypeIsPod type; };
template <class T> struct hkIsPodType<T*> { typedef hkTypeIsPod type; };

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
    // src: PC_PDB_2019 (bound name)
    hkStringPtr();
    // src: PC_PDB_2019 (bound name)
    hkStringPtr& operator=(const char* s);
    const char* m_stringAndFlag;
};

// Havok's four-float vector.  src: modding community (Buffout 4 PDB)
class hkVector4f {
public:
    __m128 m_quad;
};

// A counted reference to any Havok object.  src: modding community (Buffout 4 PDB)
class hkRefVariant : public hkRefPtr<hkReferencedObject> {
};


// A hash map from pointer-sized keys to values.  src: modding community (Buffout 4 PDB); fields src: modding
// community (Havok headers)
template <class K, class V, class Allocator = hkContainerHeapAllocator>
class hkPointerMap {
public:
    HK_FORCE_INLINE hkPointerMap() : m_elem(0), m_numElems(0), m_hashMod(-1) {}
    void* m_elem;      // +00
    int m_numElems;    // +08
    int m_hashMod;     // +0C
};
class hknpWorld;
// How long a body has been resting.  src: PC_PDB_2019 (type name); fields not needed here
struct hknpDeactivationState {
    unsigned char pad00[0x10];
};
class hknpDeactivatedIsland;
struct hknpIslandIdDiscriminant;
// A run of collision caches in a stream.  src: PC_PDB_2019 (type name); fields not needed here
struct hknpCollisionCacheRange {
    unsigned char pad00[0x10];
};
// The body ids of a pair.  src: PC_PDB_2019 (type name); fields src: reasoned
struct hknpBodyIdPair {
    hknpBodyId m_bodyA;
    hknpBodyId m_bodyB;
};
typedef hkHandle<unsigned short, 65535, hknpIslandIdDiscriminant> hknpIslandId;
// Puts resting groups of bodies to sleep and wakes them.  src: PC_PDB_2019 0x141754f00 (class, fields)
class hknpDeactivationManager {
public:
    // src: PC_PDB_2019 (bound name)
    hknpDeactivationManager(int largeIslandSize);

    hknpWorld* m_world;                                                                    // +00
    hkArray<hknpDeactivationState, hkContainerHeapAllocator> m_deactivationStates;         // +08
    hkArray<hknpDeactivatedIsland*, hkContainerHeapAllocator> m_deactivatedIslands;        // +18
    hkArray<hknpIslandId, hkContainerHeapAllocator> m_freeIslandIds;                       // +28
    hkPointerMap<unsigned __int64, int, hkContainerHeapAllocator> m_bodyLinks;             // +38
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_bodiesMarkedForDeactivation;           // +48
    hkArray<hknpIslandId, hkContainerHeapAllocator> m_islandsMarkedForActivation;          // +58
    hkArray<hknpDeactivatedIsland*, hkContainerHeapAllocator> m_newlyDeactivatedIslands;   // +68
    hkArray<hknpIslandId, hkContainerHeapAllocator> m_inactiveIslands;                     // +78
    int m_totalGarbage;                                                                    // +88
    int m_garbageIterator;                                                                 // +8C
    int m_garbageIteratorEnd;                                                              // +90
    int m_largeIslandSize;                                                                 // +94
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_newActivatedBodyIds;                   // +98
    hkArray<hknpBodyIdPair, hkContainerHeapAllocator> m_activatedBodyPairsWithoutCache;    // +A8
    hkArray<hknpCollisionCacheRange, hkContainerHeapAllocator> m_newActivatedCacheRanges;  // +B8
};

// Starts with no world, no islands and no garbage.  src: PC_PDB_2019 0x141754f00
hknpDeactivationManager::hknpDeactivationManager(int largeIslandSize)
{
    m_world = 0;
    m_largeIslandSize = largeIslandSize;
    m_totalGarbage = 0;
    m_garbageIterator = -1;
    m_garbageIteratorEnd = 0;
}
}   // namespace ns_hknpDeactivationManager_ctor
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x141755340  Havok/physics/physics/dynamics/simulation/deactivation/hknpDeactivationManager.cpp:151

extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

class hknpDeactivationManager {
public:
    void addBodyLink(hknpBodyId bodyA, hknpBodyId bodyB);

private:
    unsigned char m_deactivationState[0x38];
    hkMapBase<hkUint64, hkUint64, hkMapOperations<hkUint64>> m_bodyLinks;
};

// src: PC_PDB_2019 0x141755340
void hknpDeactivationManager::addBodyLink(hknpBodyId bodyA, hknpBodyId bodyB)
{
    hkUint64 low;
    hkUint64 high;
    if (bodyA < bodyB) {
        low = bodyA.value();
        high = bodyB.value();
    } else {
        low = bodyB.value();
        high = bodyA.value();
    }
    const hkUint64 key = (low << 32) + high;
    const int count = static_cast<int>(m_bodyLinks.getWithDefault(key, 0));
    m_bodyLinks.insert(hkContainerHeapAllocator_s_alloc, key, count + 1);
}

// @f4 0x1417553a0  Havok/physics/physics/dynamics/simulation/deactivation/hknpDeactivationManager.cpp:159
namespace ns_hknpDeactivationManager_removeBodyLink {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};



template <class K, class V, class Ops>
class hkMapBase
{
public:
    V getWithDefault(K key, V def) const;
    unsigned int insert(hkMemoryAllocator& alloc, K key, V value);
    hkResult remove(K key);
};

typedef hkMapBase<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64> > hkMap64;

struct hknpBodyId
{
    unsigned int m_serialAndIndex;
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

class hknpDeactivationManager
{
public:
    void removeBodyLink(hknpBodyId i, hknpBodyId d);

    char pad00[0x38];
    hkMap64 m_bodyLinks;
};

// src: PC_PDB_2019 0x1417553a0
void hknpDeactivationManager::removeBodyLink(hknpBodyId i, hknpBodyId d)
{
    unsigned int a = i.m_serialAndIndex;
    unsigned int b = d.m_serialAndIndex;
    unsigned __int64 key = a < b ? ((unsigned __int64)a << 32) + b : ((unsigned __int64)b << 32) + a;
    int count = (int)m_bodyLinks.getWithDefault(key, 0) - 1;
    if (count != 0)
        m_bodyLinks.insert(hkContainerHeapAllocator_s_alloc, key, count);
    else
        m_bodyLinks.remove(key);
}
}   // namespace ns_hknpDeactivationManager_removeBodyLink

// @f4 0x141755730  Havok/physics/physics/dynamics/simulation/deactivation/hknpDeactivationManager.cpp:706
namespace ns_hknpDeactivationManager_clearAndTrackIslandForDeactivatingCaches {
typedef hkHandle<hkUint16, 65535, hknpIslandIdDiscriminant> hknpIslandId;

struct hknpDeactivatedIsland  // src: PDB 1.10.155
{
	char m_unused0[0x50];
	hknpIslandId m_islandId;
	char m_unused52[4];
	hkInt16 m_garbageIndex;
};

class hknpWorld;
struct hknpDeactivationManager  // src: PDB 1.10.155
{
	hknpWorld* m_world;
	hkArray<hkUchar, hkContainerHeapAllocator> m_deactivationStates;
	hkArray<hkUchar, hkContainerHeapAllocator> m_deactivatedIslands;
	hkArray<hkUchar, hkContainerHeapAllocator> m_freeIslandIds;
	hkPointerMap<hkUint64, int, hkContainerHeapAllocator> m_bodyLinks;
	hkArray<hkUchar, hkContainerHeapAllocator> m_bodiesMarkedForDeactivation;
	hkArray<hkUchar, hkContainerHeapAllocator> m_islandsMarkedForActivation;
	hkArray<hknpDeactivatedIsland*, hkContainerHeapAllocator> m_newlyDeactivatedIslands;
	hkArray<hknpIslandId, hkContainerHeapAllocator> m_inactiveIslands;
	hkInt32 m_totalGarbage;
	hkInt32 m_garbageIterator;
	hkInt32 m_garbageIteratorEnd;
	hkInt32 m_largeIslandSize;
	hkArray<hkUchar, hkContainerHeapAllocator> m_newActivatedBodyIds;
	hkArray<hkUchar, hkContainerHeapAllocator> m_activatedBodyPairsWithoutCache;
	hkArray<hkUchar, hkContainerHeapAllocator> m_newActivatedCacheRanges;

	void clearAndTrackIslandForDeactivatingCaches();
};

void hknpDeactivationManager::clearAndTrackIslandForDeactivatingCaches()  // src: PC_PDB_2019 0x141755730
{
	int const islandCount = m_newlyDeactivatedIslands.getSize();
	for (int i = 0; i < islandCount; ++i) {
		hknpDeactivatedIsland* island = m_newlyDeactivatedIslands[i];
		if (island != nullptr) {
			island->m_garbageIndex = static_cast<hkInt16>(m_inactiveIslands.getSize() - m_garbageIteratorEnd);
			m_inactiveIslands.pushBack(m_newlyDeactivatedIslands[i]->m_islandId);
		}
	}
	m_newlyDeactivatedIslands.clear();
}
}   // namespace ns_hknpDeactivationManager_clearAndTrackIslandForDeactivatingCaches

// @f4 0x141755810  Havok/physics/physics/dynamics/simulation/deactivation/hknpDeactivationManager.cpp:1939
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpDeactivationManager_deactivateCaches {
// src: rebuilt from the listing and PDB layouts (PC_PDB_2019 0x141755810); hkl_ReadCheck idiom from work/141755e60 match; Havok 2014 SDK Common/Base/Container/BlockStream/hkBlockStreamBaseIterators.inl:82 (Writer::advance) and :112 (Writer::reserveBytes), hkBlockStream.inl:45 (write16 shape, expanded by hand)
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?deactivateCaches@hknpDeactivationManager@@SAXAEBVhknpSimulationThreadContext@@AEBVhknpModifierSharedData@@_NPEBUhknpCollisionCache@@AEAVhknpCollisionCacheStream@@AEAVhknpCollisionCacheWriter@@5AEAV?$hkArray@UhknpBodyIdPair@@UhkContainerHeapAllocator@@@@@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Physics/hknpPhysics.h -Gd -TP
// source: Havok/Physics/Physics/Dynamics/Simulation/Deactivation/hknpDeactivationManager.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
template<class T0> class hkBlockStream;
template<class T0> class hknpGrid;
template<class T0> struct hkSignal1;
template<class T0, class T1> struct hkSignal2;
template<class T0, class T1, class T2> struct hkSignal3;
template<class T0, class T1, int V2, class T3> struct hkFreeListArray;
template<class T0> struct hkFreeListArrayElement;
struct _LIST_ENTRY;
struct _RTL_CRITICAL_SECTION;
struct _RTL_CRITICAL_SECTION_DEBUG;
class hkBitField;
class hkBlockStreamAllocator;
namespace hkBlockStreamBase {
	struct Block;
}
namespace hkBlockStreamBase {
	class LinkedRange;
}
namespace hkBlockStreamBase {
	class Range;
}
namespace hkBlockStreamBase {
	class Stream;
}
namespace hkBlockStreamBase {
	class Writer;
}
class hkBlockStreamCommandWriter;
class hkCommand;
class hkCriticalSection;
class hkIntSpaceUtil;
class hkLocalFrame;
class hkPrimaryCommandDispatcher;
class hkRefCountedProperties;
class hkSecondaryCommandDispatcher;
struct hkSignal0;
class hkTask;
struct hkTaskGraph;
class hkThreadLocalBlockStreamAllocator;
class hkUnionFind;
class hknpAction;
class hknpActionManager;
class hknpActivationListener;
class hknpBody;
struct hknpBodyCinfo;
struct hknpBodyId;
struct hknpBodyIdBaseDiscriminant;
struct hknpBodyIdPair;
class hknpBodyManager;
class hknpBodyQuality;
struct hknpBodyQualityId;
struct hknpBodyQualityIdBaseDiscriminant;
class hknpBodyQualityLibrary;
class hknpBroadPhaseConfig;
struct hknpClosestPointsQuery;
struct hknpCollisionCache;
class hknpCollisionCacheManager;
class hknpCollisionCacheRange;
class hknpCollisionCacheStream;
struct hknpCollisionCacheType;
class hknpCollisionCacheWriter;
class hknpCollisionDetector;
struct hknpCollisionDispatchType;
class hknpCollisionDispatcher;
class hknpCollisionFilter;
struct hknpCollisionFlags;
class hknpCollisionQueryCollector;
struct hknpCollisionQueryContext;
class hknpCollisionQueryDispatcherBase;
class hknpCommandGrid;
class hknpConstraint;
class hknpConstraintAtomSolver;
class hknpConstraintCinfo;
class hknpConstraintManager;
class hknpConstraintSolver;
class hknpContactConstraintSolver;
struct hknpContactSolverType;
class hknpConvexPolytopeShape;
class hknpConvexShape;
class hknpCsAbstractJacGrid;
class hknpCsAtomJacGrid;
class hknpCsAtomJacRange;
class hknpCsContactJacGrid;
struct hknpCsContactJacInjector;
class hknpCsContactJacRange;
class hknpCsContactJacWriter;
class hknpCsJacAndTempsRange;
class hknpCsJacRange;
class hknpDeactivatedIsland;
class hknpDeactivationManager;
class hknpDeactivationStepInfo;
struct hknpDeactivationThreadData;
class hknpEventDispatcher;
struct hknpIdxRange;
struct hknpImmediateConstraintIdDiscriminant;
class hknpInplaceTriangleShape;
class hknpInternalCommandProcessor;
struct hknpIslandIdDiscriminant;
class hknpMaterial;
struct hknpMaterialId;
struct hknpMaterialIdBaseDiscriminant;
class hknpMaterialLibrary;
class hknpModifier;
class hknpModifierManager;
class hknpModifierSharedData;
class hknpMotion;
struct hknpMotionCinfo;
struct hknpMotionId;
struct hknpMotionIdBaseDiscriminant;
class hknpMotionManager;
class hknpMotionProperties;
struct hknpMotionPropertiesId;
struct hknpMotionPropertiesIdBaseDiscriminant;
class hknpMotionPropertiesLibrary;
class hknpNullShapeTagCodec;
class hknpPostCollideTask;
class hknpPostSolveTask;
struct hknpQueryFilterData;
class hknpShape;
struct hknpShapeCastQuery;
class hknpShapeManager;
struct hknpShapeQueryInfo;
class hknpShapeSignals;
class hknpShapeTagCodec;
class hknpSimulationContext;
class hknpSimulationThreadContext;
class hknpSolverData;
struct hknpSolverIdDiscriminant;
class hknpSolverStepInfo;
class hknpSolverSumVelocity;
class hknpSolverVelocity;
class hknpSpaceSplitter;
struct hknpSpaceSplitterData;
struct hknpStepInput;
class hknpSurfaceVelocity;
class hknpThreadSafetyCheck;
class hknpTriangleShape;
class hknpWeldingModifier;
class hknpWorld;
struct hknpWorldCinfo;
struct hknpWorldSignals;
struct hkpConstraintAtom;
class hkpConstraintData;
struct hkpConstraintRuntime;
class hknpDeactivationManager
{
public:
	static void deactivateCaches(hknpSimulationThreadContext const & tl, hknpModifierSharedData const & sharedData, bool deleteCaches, hknpCollisionCache const * cache, hknpCollisionCacheStream & inactiveChildCacheStreamIn, hknpCollisionCacheWriter & inactiveCacheWriter, hknpCollisionCacheWriter & inactiveChildCacheWriter, hkArray<hknpBodyIdPair,hkContainerHeapAllocator> & bodyPairsWithoutCacheOut);
	hknpWorld* m_world;
	hkArray<hknpDeactivationState,hkContainerHeapAllocator> m_deactivationStates;
	hkArray<hknpDeactivatedIsland *,hkContainerHeapAllocator> m_deactivatedIslands;
	hkArray<hkHandle<unsigned short,65535,hknpIslandIdDiscriminant>,hkContainerHeapAllocator> m_freeIslandIds;
	hkPointerMap<unsigned __int64,int,hkContainerHeapAllocator> m_bodyLinks;
	hkArray<hknpBodyId,hkContainerHeapAllocator> m_bodiesMarkedForDeactivation;
	hkArray<hkHandle<unsigned short,65535,hknpIslandIdDiscriminant>,hkContainerHeapAllocator> m_islandsMarkedForActivation;
	hkArray<hknpDeactivatedIsland *,hkContainerHeapAllocator> m_newlyDeactivatedIslands;
	hkArray<hkHandle<unsigned short,65535,hknpIslandIdDiscriminant>,hkContainerHeapAllocator> m_inactiveIslands;
	int m_totalGarbage;
	int m_garbageIterator;
	int m_garbageIteratorEnd;
	int m_largeIslandSize;
	hkArray<hknpBodyId,hkContainerHeapAllocator> m_newActivatedBodyIds;
	hkArray<hknpBodyIdPair,hkContainerHeapAllocator> m_activatedBodyPairsWithoutCache;
	hkArray<hknpCollisionCacheRange,hkContainerHeapAllocator> m_newActivatedCacheRanges;
};
class hkBitField : public hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > >
{
public:
};
namespace hkBlockStreamBase {
	class Stream
	{
	public:
		hkBlockStreamAllocator* m_allocator;
		int m_numTotalElements;
		hkBlockStreamBase::Stream* m_blockStreamPpu;
		hkBool m_partiallyFreed;
		hkBool m_zeroNewBlocks;
		hkBool m_isLocked;
		hkBool m_spuWronglySentConsumedBlockStreamBack;
		hkInplaceArrayAligned16<hkBlockStreamBase::Block *,24,hkContainerHeapAllocator> m_blocks;
	};
}
template<> class hkBlockStream<char> : public hkBlockStreamBase::Stream
{
public:
};
class hkIntSpaceUtil
{
public:
	hkVector4f m_bitOffsetLow;
	hkVector4f m_bitOffsetHigh;
	hkVector4f m_bitScale;
	hkVector4f m_bitScaleInv;
	hkAabb m_aabb;
};
struct hknpBodyId : public hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>
{
	hknpBodyId() {}
	explicit hknpBodyId(int value) : hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>(value) {}
	hknpBodyId(const hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>& handle) : hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>(handle) {}
};
class hknpBodyManager
{
public:
	struct PropertyBuffer;
	struct ScheduledBodyChange;
	enum ScheduledBodyFlagsEnum {};
	struct PropertyBuffer
	{
		int m_bufferSize;
		int m_propertySize;
		hkBitField m_occupancy;
		void* m_properties;
	};
	struct ScheduledBodyChange
	{
		hknpBodyId m_bodyId;
		hkFlags<hknpBodyManager::ScheduledBodyFlagsEnum,unsigned short> m_scheduledBodyFlags;
		unsigned int m_pendingAddIndex;
	};
	hknpWorld* m_world;
	hknpMotionManager* m_motionManager;
	hkArray<hknpBody,hkContainerHeapAllocator> m_bodies;
	hkBool m_bodyBufferIsUserOwned;
	hknpBodyId m_firstFreeBodyId;
	hkArray<hkAabb16,hkContainerHeapAllocator> m_previousAabbs;
	hkArray<hkStringPtr,hkContainerHeapAllocator> m_bodyNames;
	hkMap<unsigned short,hknpBodyManager::PropertyBuffer *,hkMapOperations<unsigned short>,hkContainerHeapAllocator> m_propertyMap;
	unsigned int m_numAllocatedBodies;
	unsigned int m_numMarkedBodies;
	unsigned int m_peakBodyIndex;
	hkArray<hknpBodyId,hkContainerHeapAllocator> m_activeBodyIds;
	hkArray<unsigned char,hkContainerHeapAllocator> m_bodyIdToCellIndexMap;
	hkArray<hknpBodyManager::ScheduledBodyChange,hkContainerHeapAllocator> m_scheduledBodyChanges;
	hkArray<unsigned int,hkContainerHeapAllocator> m_scheduledBodyChangeIndices;
	hkArray<hknpBodyId,hkContainerHeapAllocator> m_bodiesToAddAsActive;
	hkArray<hknpBodyId,hkContainerHeapAllocator> m_bodiesToAddAsInactive;
};
class hknpConstraintManager
{
public:
	hknpWorld* m_world;
	hknpConstraint* m_constraintBuffer;
	unsigned int m_capacity;
	hkBool m_constraintBufferIsUserOwned;
	hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> m_firstDestroyedConstraintId;
	hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> m_firstFreeConstraintId;
	unsigned int m_numAllocatedConstraints;
	unsigned int m_numDestroyedConstraints;
	hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> m_peakConstraintId;
};
struct hknpContactSolverType
{
	enum Enum {};
};
struct hknpMotionId : public hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>
{
	hknpMotionId() {}
	explicit hknpMotionId(int value) : hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>(value) {}
	hknpMotionId(const hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>& handle) : hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>(handle) {}
};
class hknpMotionManager
{
public:
	struct CellData;
	struct CellData
	{
		hkArray<hknpMotionId,hkContainerHeapAllocator> m_solverIdToMotionId;
	};
	hknpBodyManager* m_bodyManager;
	hkArray<hknpMotion,hkContainerHeapAllocator> m_motions;
	hkBool m_motionBufferIsUserOwned;
	hknpMotionId m_firstFreeMotionId;
	hknpMotionId m_firstMarkedMotionId;
	unsigned int m_numAllocatedMotions;
	unsigned int m_numMarkedMotions;
	unsigned int m_peakMotionIndex;
	hkArray<hknpMotionManager::CellData,hkContainerHeapAllocator> m_activeMotionGrid;
	hkBool m_isLocked;
};
struct hkSignal0 : public hkSignal
{
};
template<class T0> struct hkSignal1 : public hkSignal
{
};
class hknpShapeSignals
{
public:
	struct ShapeDestroyedSignal;
	struct ShapeMutatedSignal;
	enum MutationFlagsEnum {};
	struct ShapeMutatedSignal : public hkSignal1<unsigned char>
	{
	};
	struct ShapeDestroyedSignal : public hkSignal0
	{
	};
	hknpShapeSignals::ShapeMutatedSignal m_shapeMutated;
	hknpShapeSignals::ShapeDestroyedSignal m_shapeDestroyed;
};
class hknpShapeManager
{
public:
	struct MutableShapeInfo;
	struct MutableShapeInfo
	{
		hknpShapeManager* m_shapeManager;
		const hknpShape* m_shape;
		hkArray<hknpBodyId,hkContainerHeapAllocator> m_bodyIds;
		hkFlags<hknpShapeSignals::MutationFlagsEnum,unsigned char> m_mutations;
	};
	hkArray<hknpShapeManager::MutableShapeInfo *,hkContainerHeapAllocator> m_mutableShapeInfos;
	hkArray<hknpShapeManager::MutableShapeInfo *,hkContainerHeapAllocator> m_freeMutableShapeInfos;
	hkBool m_isAnyShapeMutated;
};
struct _RTL_CRITICAL_SECTION
{
	_RTL_CRITICAL_SECTION_DEBUG* DebugInfo;
	long LockCount;
	long RecursionCount;
	void* OwningThread;
	void* LockSemaphore;
	unsigned __int64 SpinCount;
};
class hkCriticalSection
{
public:
	_RTL_CRITICAL_SECTION m_section;
};
class hknpThreadSafetyCheck
{
public:
	struct State;
	struct State
	{
		unsigned int m_numReaders : 5;
		unsigned int m_numWriters : 3;
		unsigned int m_writerThreadId : 24;
	};
	void acquireReadAccess();
	void releaseReadAccess();
	hknpThreadSafetyCheck::State m_state;
	hkCriticalSection m_criticalSection;
	hkBool m_enabled;
};
struct hknpWorldCinfo
{
	enum LeavingBroadPhaseBehavior {};
	enum SimulationType {};
	int m_bodyBufferCapacity;
	hknpBody* m_userBodyBuffer;
	int m_motionBufferCapacity;
	hknpMotion* m_userMotionBuffer;
	int m_constraintBufferCapacity;
	hknpConstraint* m_userConstraintBuffer;
	hkBlockStreamAllocator* m_persistentStreamAllocator;
	hkRefPtr<hknpMaterialLibrary> m_materialLibrary;
	hkRefPtr<hknpMotionPropertiesLibrary> m_motionPropertiesLibrary;
	hkRefPtr<hknpBodyQualityLibrary> m_qualityLibrary;
	hkEnum<hknpWorldCinfo::SimulationType,unsigned char> m_simulationType;
	int m_numSplitterCells;
	hkVector4f m_gravity;
	hkBool m_enableContactCaching;
	hkBool m_mergeEventsBeforeDispatch;
	hkEnum<hknpWorldCinfo::LeavingBroadPhaseBehavior,unsigned char> m_leavingBroadPhaseBehavior;
	hkAabb m_broadPhaseAabb;
	hkRefPtr<hknpBroadPhaseConfig> m_broadPhaseConfig;
	hkRefPtr<hknpCollisionFilter> m_collisionFilter;
	hkRefPtr<hknpShapeTagCodec> m_shapeTagCodec;
	float m_collisionTolerance;
	float m_relativeCollisionAccuracy;
	hkBool m_enableWeldingForDefaultObjects;
	hkBool m_enableWeldingForCriticalObjects;
	float m_solverTau;
	float m_solverDamp;
	int m_solverIterations;
	int m_solverMicrosteps;
	float m_defaultSolverTimestep;
	float m_maxApproachSpeedForHighQualitySolver;
	hkBool m_enableDeactivation;
	hkBool m_deleteCachesOnDeactivation;
	int m_largeIslandSize;
	hkBool m_enableSolverDynamicScheduling;
	hknpContactSolverType::Enum m_contactSolverType;
	float m_unitScale;
	hkBool m_applyUnitScaleToStaticConstants;
};
template<class T0, class T1> struct hkSignal2 : public hkSignal
{
};
template<class T0, class T1, class T2> struct hkSignal3 : public hkSignal
{
};
struct hknpWorldSignals
{
	struct BodyAddedSignal;
	struct BodyAttachToCompoundSignal;
	struct BodyBufferChangedSignal;
	struct BodyBufferFullSignal;
	struct BodyChangedSignal;
	struct BodyCreatedSignal;
	struct BodyDestroyedSignal;
	struct BodyDetachToCompoundSignal;
	struct BodyRemovedSignal;
	struct BodyShapeSetSignal;
	struct BodySwitchStaticDynamicSignal;
	struct ConstraintBufferChangedSignal;
	struct ConstraintBufferFullSignal;
	struct ConstraintCreatedSignal;
	struct ConstraintDestroyedSignal;
	struct ConstraintDisabledSignal;
	struct ConstraintEnabledSignal;
	struct ImmediateConstraintAddedSignal;
	struct MotionBufferChangedSignal;
	struct MotionBufferFullSignal;
	struct MotionCreatedSignal;
	struct MotionDestroyedSignal;
	struct PostCollideSignal;
	struct PostSolveSignal;
	struct PreCollideSignal;
	struct PreSolveSignal;
	struct StaticBodyMovedSignal;
	struct WorldDestroyedSignal;
	struct WorldShiftedSignal;
	struct WorldDestroyedSignal : public hkSignal1<hknpWorld *>
	{
	};
	struct WorldShiftedSignal : public hkSignal2<hknpWorld *,hkVector4f const &>
	{
	};
	struct BodyBufferFullSignal : public hkSignal2<hknpWorld *,hknpBodyManager *>
	{
	};
	struct BodyBufferChangedSignal : public hkSignal2<hknpWorld *,hknpBodyManager *>
	{
	};
	struct BodyCreatedSignal : public hkSignal3<hknpWorld *,hknpBodyCinfo const *,hknpBodyId>
	{
	};
	struct BodyAddedSignal : public hkSignal2<hknpWorld *,hknpBodyId>
	{
	};
	struct BodyRemovedSignal : public hkSignal2<hknpWorld *,hknpBodyId>
	{
	};
	struct BodyDestroyedSignal : public hkSignal2<hknpWorld *,hknpBodyId>
	{
	};
	struct MotionBufferFullSignal : public hkSignal2<hknpWorld *,hknpMotionManager *>
	{
	};
	struct MotionBufferChangedSignal : public hkSignal2<hknpWorld *,hknpMotionManager *>
	{
	};
	struct MotionCreatedSignal : public hkSignal3<hknpWorld *,hknpMotionCinfo const *,hknpMotionId>
	{
	};
	struct MotionDestroyedSignal : public hkSignal2<hknpWorld *,hknpMotionId>
	{
	};
	struct StaticBodyMovedSignal : public hkSignal2<hknpWorld *,hknpBodyId>
	{
	};
	struct BodySwitchStaticDynamicSignal : public hkSignal3<hknpWorld *,hknpBodyId,bool>
	{
	};
	struct BodyAttachToCompoundSignal : public hkSignal3<hknpWorld *,hknpBodyId,hknpBodyId>
	{
	};
	struct BodyDetachToCompoundSignal : public hkSignal3<hknpWorld *,hknpBodyId,hknpMotionId>
	{
	};
	struct BodyShapeSetSignal : public hkSignal3<hknpWorld *,hknpBodyId,hkRefPtr<hknpShape const > &>
	{
	};
	struct BodyChangedSignal : public hkSignal2<hknpWorld *,hknpBodyId>
	{
	};
	struct ConstraintBufferFullSignal : public hkSignal2<hknpWorld *,hknpConstraintManager *>
	{
	};
	struct ConstraintBufferChangedSignal : public hkSignal2<hknpWorld *,hknpConstraintManager *>
	{
	};
	struct ConstraintCreatedSignal : public hkSignal3<hknpWorld *,hknpConstraintCinfo const *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >
	{
	};
	struct ConstraintDestroyedSignal : public hkSignal2<hknpWorld *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >
	{
	};
	struct ConstraintEnabledSignal : public hkSignal2<hknpWorld *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >
	{
	};
	struct ConstraintDisabledSignal : public hkSignal2<hknpWorld *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >
	{
	};
	struct ImmediateConstraintAddedSignal : public hkSignal2<hknpWorld *,hknpConstraint *>
	{
	};
	struct PreCollideSignal : public hkSignal2<hknpWorld *,hknpStepInput const &>
	{
	};
	struct PostCollideSignal : public hkSignal2<hknpWorld *,hknpSolverData *>
	{
	};
	struct PreSolveSignal : public hkSignal2<hknpWorld *,hknpSolverData *>
	{
	};
	struct PostSolveSignal : public hkSignal1<hknpWorld *>
	{
	};
	hknpWorldSignals::WorldDestroyedSignal m_worldDestroyed;
	hknpWorldSignals::WorldShiftedSignal m_worldShifted;
	hknpWorldSignals::BodyBufferFullSignal m_bodyBufferFull;
	hknpWorldSignals::BodyBufferChangedSignal m_bodyBufferChanged;
	hknpWorldSignals::BodyCreatedSignal m_bodyCreated;
	hknpWorldSignals::BodyAddedSignal m_bodyAdded;
	hknpWorldSignals::BodyRemovedSignal m_bodyRemoved;
	hknpWorldSignals::BodyDestroyedSignal m_bodyDestroyed;
	hknpWorldSignals::MotionBufferFullSignal m_motionBufferFull;
	hknpWorldSignals::MotionBufferChangedSignal m_motionBufferChanged;
	hknpWorldSignals::MotionCreatedSignal m_motionCreated;
	hknpWorldSignals::MotionDestroyedSignal m_motionDestroyed;
	hknpWorldSignals::StaticBodyMovedSignal m_staticBodyMoved;
	hknpWorldSignals::BodySwitchStaticDynamicSignal m_bodySwitchStaticDynamic;
	hknpWorldSignals::BodyAttachToCompoundSignal m_bodyAttached;
	hknpWorldSignals::BodyDetachToCompoundSignal m_bodyDetached;
	hknpWorldSignals::BodyShapeSetSignal m_bodyShapeChanged;
	hknpWorldSignals::BodyChangedSignal m_bodyChanged;
	hknpWorldSignals::ConstraintBufferFullSignal m_constraintBufferFull;
	hknpWorldSignals::ConstraintBufferChangedSignal m_constraintBufferChanged;
	hknpWorldSignals::ConstraintCreatedSignal m_constraintCreated;
	hknpWorldSignals::ConstraintDestroyedSignal m_constraintDestroyed;
	hknpWorldSignals::ConstraintEnabledSignal m_constraintEnabled;
	hknpWorldSignals::ConstraintDisabledSignal m_constraintDisabled;
	hknpWorldSignals::ImmediateConstraintAddedSignal m_immediateConstraintAdded;
	hknpWorldSignals::PreCollideSignal m_preCollide;
	hknpWorldSignals::PostCollideSignal m_postCollide;
	hknpWorldSignals::PreSolveSignal m_preSolve;
	hknpWorldSignals::PostSolveSignal m_postSolve;
};
class hknpWorld : public hkReferencedObject
{
public:
	enum SimulationStage {};
	virtual ~hknpWorld();
	hknpBodyManager m_bodyManager;
	hknpMotionManager m_motionManager;
	hknpConstraintManager m_constraintManager;
	hknpModifierManager* m_modifierManager;
	hkRefPtr<hkBlockStreamAllocator> m_persistentStreamAllocator;
	hkBlockStreamAllocator* m_stepLocalStreamAllocator;
	hknpSimulation* m_simulation;
	hknpSpaceSplitter* m_spaceSplitter;
	hknpBroadPhase* m_broadPhase;
	hkIntSpaceUtil m_intSpaceUtil;
	hkSimdFloat32 m_collisionTolerance;
	hknpCollisionCacheManager* m_collisionCacheManager;
	hknpCollisionDispatcher* m_collisionDispatcher;
	hknpCollisionQueryDispatcherBase* m_collisionQueryDispatcher;
	hkBool m_contactCachingEnabled;
	hkBlockStream<char> m_lastFrameContactData;
	hknpContactSolverType::Enum m_contactSolverType;
	hknpContactConstraintSolver* m_contactSolver;
	hknpConstraintAtomSolver* m_constraintAtomSolver;
	hknpSolverInfo m_solverInfo;
	hkBool m_enableSolverDynamicScheduling;
	hkArray<hknpSolverVelocity,hkContainerHeapAllocator> m_solverVelocities;
	hkArray<hknpSolverSumVelocity,hkContainerHeapAllocator> m_solverSumVelocities;
	hkBool m_deactivationEnabled;
	hknpDeactivationManager* m_deactivationManager;
	hkBool m_deleteCachesOnDeactivation;
	hknpWorldSignals m_signals;
	hkPrimaryCommandDispatcher* m_commandDispatcher;
	hkRefPtr<hkSecondaryCommandDispatcher> m_traceDispatcher;
	unsigned __int64 m_userData;
	hkVector4f m_gravity;
	hkRefPtr<hkReferencedObject> m_defaultModifierSet;
	hkRefPtr<hknpMaterialLibrary> m_materialLibrary;
	hkRefPtr<hknpMotionPropertiesLibrary> m_motionPropertiesLibrary;
	hkRefPtr<hknpBodyQualityLibrary> m_qualityLibrary;
	hkBitField m_dirtyMaterials;
	hkBitField m_dirtyQualities;
	hknpShapeManager m_shapeManager;
	hkRefPtr<hknpShapeTagCodec> m_shapeTagCodec;
	hknpNullShapeTagCodec* m_nullShapeTagCodec;
	hkRefPtr<hknpEventDispatcher> m_eventDispatcher;
	hkRefPtr<hknpInternalCommandProcessor> m_internalPhysicsCommandDispatcher;
	hkBool m_consistencyChecksEnabled;
	hknpPostCollideTask* m_postCollideTask;
	hknpPostSolveTask* m_postSolveTask;
	hkEnum<hknpWorld::SimulationStage,unsigned int> m_simulationStage;
	hknpSimulationContext* m_simulationContext;
	hknpActionManager* m_actionManager;
	hkEnum<hknpWorldCinfo::SimulationType,unsigned char> m_simulationType;
	hkBool m_mergeEventsBeforeDispatch;
	hkEnum<hknpWorldCinfo::LeavingBroadPhaseBehavior,unsigned char> m_leavingBroadPhaseBehavior;
	hknpThreadSafetyCheck m_threadSafetyCheck;
};
struct hknpBodyQualityId : public hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>
{
	hknpBodyQualityId() {}
	explicit hknpBodyQualityId(int value) : hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>(value) {}
	hknpBodyQualityId(const hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>& handle) : hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>(handle) {}
};
struct hknpCollisionFlags : public hkFlags<void,int>
{
};
struct hknpMaterialId : public hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>
{
	hknpMaterialId() {}
	explicit hknpMaterialId(int value) : hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>(value) {}
	hknpMaterialId(const hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>& handle) : hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>(handle) {}
};
class hknpBody
{
public:
	enum SpuFlagsEnum {};
	hkTransformf m_transform;
	hknpCollisionFlags m_flags;
	unsigned int m_collisionFilterInfo;
	const hknpShape* m_shape;
	hkAabb16 m_aabb;
	hknpBodyId m_id;
	hknpBodyId m_nextAttachedBodyId;
	hknpMotionId m_motionId;
	unsigned int m_broadPhaseId;
	hknpMaterialId m_materialId;
	hknpBodyQualityId m_qualityId;
	unsigned char m_timAngle;
	unsigned short m_maxTimDistance;
	unsigned short m_maxContactDistance;
	unsigned int m_indexIntoActiveListOrDeactivatedIslandId;
	hkHalf m_radiusOfComCenteredBoundingSphere;
	hkFlags<hknpBody::SpuFlagsEnum,unsigned char> m_spuFlags;
	unsigned char m_shapeSizeDiv16;
	hkPackedUnitVector<4> m_motionToBodyRotation;
	unsigned __int64 m_userData;
};
struct hknpBodyIdBaseDiscriminant
{
};
struct hknpMotionPropertiesId : public hkHandle<unsigned short,65535,hknpMotionPropertiesIdBaseDiscriminant>
{
	hknpMotionPropertiesId() {}
	explicit hknpMotionPropertiesId(int value) : hkHandle<unsigned short,65535,hknpMotionPropertiesIdBaseDiscriminant>(value) {}
	hknpMotionPropertiesId(const hkHandle<unsigned short,65535,hknpMotionPropertiesIdBaseDiscriminant>& handle) : hkHandle<unsigned short,65535,hknpMotionPropertiesIdBaseDiscriminant>(handle) {}
};
class hknpMotion
{
public:
	hkVector4f m_centerOfMassAndMassFactor;
	hkQuaternionf m_orientation;
	hkHalf m_inverseInertia[4];
	hknpBodyId m_firstAttachedBodyId;
	hkHandle<unsigned int,2147483647,hknpSolverIdDiscriminant> m_solverId;
	hkHalf m_linearVelocityCage[3];
	hkHalf m_integrationFactor;
	hknpMotionPropertiesId m_motionPropertiesId;
	hkHalf m_maxLinearAccelerationDistancePerStep;
	hkHalf m_maxRotationToPreventTunneling;
	unsigned char m_cellIndex;
	unsigned char m_spaceSplitterWeight;
	hkVector4f m_linearVelocity;
	hkVector4f m_angularVelocity;
	hkVector4f m_previousStepLinearVelocity;
	hkVector4f m_previousStepAngularVelocity;
};
struct hknpMotionIdBaseDiscriminant
{
};
class hkpConstraintData : public hkReferencedObject
{
public:
	enum ConstraintType {};
	unsigned __int64 m_userData;
};
class hknpConstraint
{
public:
	enum FlagsEnum {};
	hknpBodyId m_bodyIdA;
	hknpBodyId m_bodyIdB;
	hkRefPtr<hkpConstraintData> m_data;
	hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> m_id;
	hkHandle<unsigned short,65535,hknpImmediateConstraintIdDiscriminant> m_immediateId;
	hkFlags<hknpConstraint::FlagsEnum,unsigned char> m_flags;
	hkEnum<hkpConstraintData::ConstraintType,unsigned char> m_type;
	const hkpConstraintAtom* m_atoms;
	unsigned short m_sizeOfAtoms;
	unsigned short m_sizeOfSchemas;
	unsigned char m_numSolverResults;
	unsigned char m_numSolverElemTemps;
	unsigned short m_runtimeSize;
	hkpConstraintRuntime* m_runtime;
	unsigned __int64 m_userData;
};
class hknpModifierManager
{
public:
	struct ModifierEntries;
	struct ModifierEntry;
	struct ModifierEntry
	{
		hknpCollisionFlags m_enablingFlags;
		hknpModifier* m_modifier;
	};
	struct ModifierEntries
	{
		int m_allEnablingFlags;
		int m_numModifiers;
		hknpModifierManager::ModifierEntry m_entries[8];
	};
	hknpModifierManager::ModifierEntries m_modifiersPerFunction[10];
	hknpWeldingModifier* m_neighborWeldingModifier;
	hknpWeldingModifier* m_motionWeldingModifier;
	hknpWeldingModifier* m_triangleWeldingModifier;
	hknpConstraintSolver* m_constraintSolvers[8];
	hknpCollisionDetector* m_collisionDetectors[8];
	hkRefPtr<hknpCollisionFilter> m_collisionFilter;
	hknpCollisionFlags m_globalBodyFlags;
	unsigned char m_globalBodyFlagCounts[32];
};
class hkBlockStreamAllocator : public hkReferencedObject
{
public:
};
class hknpSpaceSplitter : public hkBaseObject
{
public:
	struct Link;
	hkArray<hknpSpaceSplitter::Link,hkContainerHeapAllocator> m_linksSortedForMultithreadedSolving;
	hkPadSpu<unsigned int> m_type;
	hkPadSpu<int> m_numGridCells;
	hkPadSpu<int> m_numLinks;
};
namespace hkBlockStreamBase {
	class Range
	{
	public:
		hkBlockStreamBase::Block* m_startBlock;
		unsigned short m_startByteLocation;
		unsigned short m_startBlockNumElements;
		int m_numElements;
	};
}
namespace hkBlockStreamBase {
	class Writer
	{
	public:
	protected:
		void * allocateAndAccessNewBlock();
	public:
		void* reserveBytes(int numBytes);
		void advance(int numBytes);
		hkBlockStreamBase::Stream* m_blockStream;
		hkBlockStreamBase::Block* m_currentBlock;
		int m_currentByteLocation;
		int m_currentBlockNumElems;
		hkThreadLocalBlockStreamAllocator* m_tlAllocator;
		hkBool m_finalized;
		int m_accessSize;
	};
}
template<> class hkBlockStream<hknpCollisionCache> : public hkBlockStreamBase::Stream
{
public:
	class Writer;
	class Writer : public hkBlockStreamBase::Writer
	{
	public:
		hknpCollisionCache* write16(const hknpCollisionCache* data, int numBytes);
	};
};
class hknpBodyQuality
{
public:
	enum FlagsEnum {};
	int m_priority;
	hkFlags<hknpBodyQuality::FlagsEnum,unsigned int> m_supportedFlags;
	hkFlags<hknpBodyQuality::FlagsEnum,unsigned int> m_requestedFlags;
	float m_contactCachingRelativeMovementThreshold;
};
struct hknpCollisionCacheType
{
	enum Enum {};
};
struct hknpCollisionCache
{
	hknpBodyId m_bodyA;
	hknpBodyId m_bodyB;
	hkEnum<hknpCollisionCacheType::Enum,unsigned char> m_type;
	unsigned char m_sizeDiv16;
	__declspec(align(2)) unsigned char m_scratch[0x2];
	unsigned short m_linearTim;
	hkFlags<hknpBodyQuality::FlagsEnum,unsigned short> m_qualityFlagsOrTriggerFlags;
	int getSizeInBytes() const { return m_sizeDiv16 << 4; }
};
class hknpCollisionCacheStream : public hkBlockStream<hknpCollisionCache>
{
public:
};
template<class T0> class hknpGrid
{
public:
	hkArray<T0,hkContainerHeapAllocator> m_entries;
};
class hknpCollisionCacheManager
{
public:
	hknpCollisionCacheStream m_cacheStream;
	hknpCollisionCacheStream m_childCacheStream;
	hknpCollisionCacheStream m_mergeCacheStream;
	hknpCollisionCacheStream m_mergeChildCacheStream;
	hknpCollisionCacheStream m_newCacheStream;
	hknpCollisionCacheStream m_newChildCacheStream;
	hknpCollisionCacheStream m_inactiveCacheStream;
	hknpCollisionCacheStream m_inactiveChildCacheStream;
	hknpCollisionCacheStream m_newUserCacheStream;
	hknpCollisionCacheStream m_newUserChildCacheStream;
	hknpCollisionCacheStream m_crossGridCacheStream;
	hknpCollisionCacheStream m_crossGridChildCacheStream;
	hkArray<hknpBodyIdPair,hkContainerHeapAllocator> m_forcedNewBodyPairs;
	hknpGrid<hkBlockStreamBase::Range> m_cacheGrid;
	hknpGrid<hkBlockStreamBase::Range> m_mergeCacheGrid;
	hknpGrid<hkBlockStreamBase::Range> m_inactiveCacheGrid;
};
class hknpCollisionDispatcher
{
public:
	hknpCollisionFlags m_keyframeCacheCreationMask;
	void* m_dispatchTable[5][5];
};
class hknpCollisionQueryDispatcherBase
{
public:
	enum BaseType {};
	template<class T0> struct DispatchTable
	{
		void* m_dispatchTable[11][11];
	};
	hknpCollisionQueryDispatcherBase::BaseType m_baseTypeMap[20];
	hknpCollisionQueryDispatcherBase::DispatchTable<void (__cdecl*)(hknpCollisionQueryContext *,hknpClosestPointsQuery const &,hknpShapeQueryInfo const &,hknpShape const *,hknpQueryFilterData const &,hknpShapeQueryInfo const &,hkTransformf const &,bool,hknpCollisionQueryCollector *)> m_closestPointsDispatchTable;
	hknpCollisionQueryDispatcherBase::DispatchTable<void (__cdecl*)(hknpCollisionQueryContext *,hknpShapeCastQuery const &,hknpShapeQueryInfo const &,hknpShape const *,hknpQueryFilterData const &,hknpShapeQueryInfo const &,hkTransformf const &,bool,hknpCollisionQueryCollector *,hknpCollisionQueryCollector *)> m_shapeCastDispatchTable;
};
namespace hkBlockStreamBase {
	struct Block
	{
		unsigned int m_numElementsAndBytesUsed;
		int m_blockIndexInStream;
		hkBlockStreamBase::Block* m_next;
		hkBlockStreamAllocator* m_allocator;
		hkBlockStreamBase::Stream* m_blockStream;
		unsigned char m_data[4064];
	};
}
class hknpConstraintSolver : public hkReferencedObject
{
public:
};
class hknpContactConstraintSolver : public hknpConstraintSolver
{
public:
};
class hknpConstraintAtomSolver : public hknpConstraintSolver
{
public:
};
class hknpSolverVelocity
{
public:
	float m_linearVelocity[3];
	float m_angularVelocity[3];
	hkHalf m_invInertiaTensor[3];
	hkHalf m_invMassIntertia;
};
class hknpSolverSumVelocity
{
public:
	float m_linearVelocity[3];
	float m_angularVelocity[3];
	hknpMotionId m_originalMotionId;
	hknpMotionPropertiesId m_motionPropertiesId;
	hkHalf m_angularSpeedLimit;
};
struct hknpBodyCinfo
{
	const hknpShape* m_shape;
	hknpBodyId m_reservedBodyId;
	hknpMotionId m_motionId;
	hknpBodyQualityId m_qualityId;
	hknpMaterialId m_materialId;
	unsigned int m_collisionFilterInfo;
	hknpCollisionFlags m_flags;
	float m_collisionLookAheadDistance;
	hkStringPtr m_name;
	unsigned __int64 m_userData;
	hkVector4f m_position;
	hkQuaternionf m_orientation;
	hkFlags<hknpBody::SpuFlagsEnum,unsigned char> m_spuFlags;
	hkRefPtr<hkLocalFrame> m_localFrame;
};
struct hknpMotionCinfo
{
	hknpMotionPropertiesId m_motionPropertiesId;
	hkBool m_enableDeactivation;
	float m_inverseMass;
	float m_massFactor;
	float m_maxLinearAccelerationDistancePerStep;
	float m_maxRotationToPreventTunneling;
	hkVector4f m_inverseInertiaLocal;
	hkVector4f m_centerOfMassWorld;
	hkQuaternionf m_orientation;
	hkVector4f m_linearVelocity;
	hkVector4f m_angularVelocity;
};
struct hknpCollisionDispatchType
{
	enum Enum {};
};
class hknpShape : public hkReferencedObject
{
public:
	enum FlagsEnum {};
	hkFlags<hknpShape::FlagsEnum,unsigned short> m_flags;
	unsigned char m_numShapeKeyBits;
	hkEnum<hknpCollisionDispatchType::Enum,unsigned char> m_dispatchType;
	float m_convexRadius;
	unsigned __int64 m_userData;
	hkRefCountedProperties* m_properties;
	unsigned char pad_0028[0x8];
};
class hknpConstraintCinfo
{
public:
	hkRefPtr<hkpConstraintData> m_constraintData;
	hknpBodyId m_bodyA;
	hknpBodyId m_bodyB;
	hkFlags<hknpConstraint::FlagsEnum,unsigned char> m_flags;
};
struct hknpStepInput
{
	float m_deltaTime;
	hkBlockStreamAllocator* m_stepLocalStreamAllocator;
	int m_numCpuThreads;
	int m_numSpuThreads;
};
template<> class hkBlockStream<unsigned char> : public hkBlockStreamBase::Stream
{
public:
	class Writer;
	class Writer : public hkBlockStreamBase::Writer
	{
	public:
	};
};
namespace hkBlockStreamBase {
	class LinkedRange : public hkBlockStreamBase::Range
	{
	public:
		hkBlockStreamBase::LinkedRange* m_next;
		unsigned char pad_0018[0x8];
	};
}
class hknpCsJacRange : public hkBlockStreamBase::LinkedRange
{
public:
	unsigned char m_solverId;
	unsigned char pad_0021[0xf];
};
class hknpCsJacAndTempsRange : public hknpCsJacRange
{
public:
	hkBlockStreamBase::Range m_tempsRange;
};
class hknpCsAtomJacRange : public hknpCsJacAndTempsRange
{
public:
};
class hknpCsAtomJacGrid : public hknpGrid<hknpCsAtomJacRange>
{
public:
};
class hknpCsContactJacWriter : public hkBlockStream<unsigned char>::Writer
{
public:
	struct SolveStateInfo;
	struct SolveStateInfo
	{
		int totalBytes;
		int maxNumPoints;
	};
	hknpCsContactJacWriter::SolveStateInfo m_solveStateInfo;
};
class hknpCsContactJacRange : public hknpCsJacAndTempsRange
{
public:
	hknpCsContactJacWriter::SolveStateInfo m_solveStateInfo;
	unsigned char pad_0048[0x8];
};
class hknpCsContactJacGrid : public hknpGrid<hknpCsContactJacRange>
{
public:
};
class hknpSolverData : public hkBaseObject
{
public:
	struct ThreadData;
	unsigned char pad_0008[0x8];
	hknpCsContactJacGrid m_jacMovingGrid;
	hknpCsContactJacGrid m_jacFixedGrid;
	hknpCsAtomJacGrid m_jacConstraintsGrid;
	hkBlockStream<unsigned char> m_contactSolverTempsStream;
	hkArray<hknpSolverData::ThreadData,hkContainerHeapAllocator> m_threadData;
	hknpSimulationContext* m_simulationContext;
	unsigned char pad_0158[0x8];
};
class hkPrimaryCommandDispatcher
{
public:
	hkRefPtr<hkSecondaryCommandDispatcher> m_commandDispatcher[7];
};
class hkSecondaryCommandDispatcher : public hkReferencedObject
{
public:
};
template<class T0, class T1, int V2, class T3> struct hkFreeListArray
{
	hkArray<hkFreeListArrayElement<T0>,hkContainerHeapAllocator> m_elements;
	int m_firstFree;
};
class hknpMaterial
{
public:
	struct FreeListArrayOperations;
	enum CombinePolicy {};
	enum MassChangerCategory {};
	enum TriggerType {};
	struct FreeListArrayOperations
	{
	};
	hkStringPtr m_name;
	unsigned int m_isExclusive;
	hknpCollisionFlags m_flags;
	hkEnum<hknpMaterial::TriggerType,unsigned char> m_triggerType;
	hkUFloat8 m_triggerManifoldTolerance;
	hkHalf m_dynamicFriction;
	hkHalf m_staticFriction;
	hkHalf m_restitution;
	hkEnum<hknpMaterial::CombinePolicy,unsigned char> m_frictionCombinePolicy;
	hkEnum<hknpMaterial::CombinePolicy,unsigned char> m_restitutionCombinePolicy;
	hkHalf m_weldingTolerance;
	float m_maxContactImpulse;
	float m_fractionOfClippedImpulseToApply;
	hkEnum<hknpMaterial::MassChangerCategory,unsigned char> m_massChangerCategory;
	hkHalf m_massChangerHeavyObjectFactor;
	hkHalf m_softContactForceFactor;
	hkHalf m_softContactDampFactor;
	hkUFloat8 m_softContactSeperationVelocity;
	hknpSurfaceVelocity* m_surfaceVelocity;
	hkHalf m_disablingCollisionsBetweenCvxCvxDynamicObjectsDistance;
	unsigned __int64 m_userData;
	hkBool m_isShared;
};
class hknpMaterialLibrary : public hkReferencedObject
{
public:
	struct MaterialAddedSignal;
	struct MaterialModifiedSignal;
	struct MaterialRemovedSignal;
	struct MaterialAddedSignal : public hkSignal1<hknpMaterialId>
	{
	};
	struct MaterialModifiedSignal : public hkSignal1<hknpMaterialId>
	{
	};
	struct MaterialRemovedSignal : public hkSignal1<hknpMaterialId>
	{
	};
	hknpMaterialLibrary::MaterialAddedSignal m_materialAddedSignal;
	hknpMaterialLibrary::MaterialModifiedSignal m_materialModifiedSignal;
	hknpMaterialLibrary::MaterialRemovedSignal m_materialRemovedSignal;
	hkFreeListArray<hknpMaterial,hknpMaterialId,8,hknpMaterial::FreeListArrayOperations> m_entries;
};
class hknpMotionProperties
{
public:
	struct FreeListArrayOperations;
	enum FlagsEnum {};
	struct FreeListArrayOperations
	{
	};
	unsigned int m_isExclusive;
	hkFlags<hknpMotionProperties::FlagsEnum,unsigned int> m_flags;
	float m_gravityFactor;
	float m_timeFactor;
	float m_maxLinearSpeed;
	float m_maxAngularSpeed;
	float m_linearDamping;
	float m_angularDamping;
	float m_solverStabilizationSpeedThreshold;
	float m_solverStabilizationSpeedReduction;
	float m_maxDistSqrd;
	float m_maxRotSqrd;
	float m_invBlockSize;
	short m_pathingUpperThreshold;
	short m_pathingLowerThreshold;
	unsigned char m_numDeactivationFrequencyPasses;
	unsigned char m_deactivationVelocityScaleSquare;
	unsigned char m_minimumPathingVelocityScaleSquare;
	unsigned char m_spikingVelocityScaleThresholdSquared;
	unsigned char m_minimumSpikingVelocityScaleSquared;
};
class hknpMotionPropertiesLibrary : public hkReferencedObject
{
public:
	struct MotionPropertiesAddedSignal;
	struct MotionPropertiesModifiedSignal;
	struct MotionPropertiesRemovedSignal;
	struct MotionPropertiesAddedSignal : public hkSignal1<hknpMotionPropertiesId>
	{
	};
	struct MotionPropertiesModifiedSignal : public hkSignal1<hknpMotionPropertiesId>
	{
	};
	struct MotionPropertiesRemovedSignal : public hkSignal1<hknpMotionPropertiesId>
	{
	};
	hknpMotionPropertiesLibrary::MotionPropertiesAddedSignal m_entryAddedSignal;
	hknpMotionPropertiesLibrary::MotionPropertiesModifiedSignal m_entryModifiedSignal;
	hknpMotionPropertiesLibrary::MotionPropertiesRemovedSignal m_entryRemovedSignal;
	hkFreeListArray<hknpMotionProperties,hknpMotionPropertiesId,8,hknpMotionProperties::FreeListArrayOperations> m_entries;
};
class hknpBodyQualityLibrary : public hkReferencedObject
{
public:
	struct QualityModifiedSignal;
	struct QualityModifiedSignal : public hkSignal1<hknpBodyQualityId>
	{
	};
	hknpBodyQualityLibrary::QualityModifiedSignal m_qualityModifiedSignal;
	unsigned char pad_0018[0x8];
	hknpBodyQuality m_qualities[32];
};
class hknpShapeTagCodec : public hkReferencedObject
{
public:
	enum Type {};
	hkEnum<hknpShapeTagCodec::Type,unsigned char> m_type;
};
class hknpNullShapeTagCodec : public hknpShapeTagCodec
{
public:
};
template<> class hkBlockStream<hkCommand> : public hkBlockStreamBase::Stream
{
public:
	class Writer;
	class Writer : public hkBlockStreamBase::Writer
	{
	public:
	};
};
class hknpEventDispatcher : public hkSecondaryCommandDispatcher
{
public:
	struct Entry;
	hknpWorld* m_world;
	hknpSolverData* m_solverData;
	hkBlockStream<hkCommand>::Writer* m_commandWriter;
	hknpSimulationThreadContext* m_simulationThreadContext;
	unsigned short m_firstFreeElement;
	hkArray<hknpEventDispatcher::Entry,hkContainerHeapAllocator> m_entryPool;
	hkArray<unsigned short,hkContainerHeapAllocator> m_bodyToEntryMap;
};
class hknpInternalCommandProcessor : public hkSecondaryCommandDispatcher
{
public:
	hknpWorld* m_world;
	hknpSolverData* m_solverData;
	hknpSimulationThreadContext* m_simulationThreadContext;
};
class hkTask : public hkReferencedObject
{
public:
};
class hknpPostCollideTask : public hkTask
{
public:
	const hknpWorld* m_world;
	hknpSolverData* m_solverData;
};
class hknpPostSolveTask : public hkTask
{
public:
	const hknpWorld* m_world;
	hknpSolverData* m_solverData;
};
class hkCommand
{
public:
	enum PrimaryType {};
	unsigned short m_sizePaddedTo16;
	unsigned char m_filterBits;
	hkEnum<hkCommand::PrimaryType,unsigned char> m_primaryType;
	unsigned short m_secondaryType;
};
class hknpCommandGrid : public hknpGrid<hkBlockStreamBase::LinkedRange>
{
public:
};
class hknpInplaceTriangleShape
{
public:
	unsigned char m_buffer[240];
};
class hknpSimulationThreadContext
{
public:
	hkPadSpu<hknpWorld *> m_world;
	hkPadSpu<hknpBodyQuality const *> m_qualities;
	hkPadSpu<unsigned int> m_numQualities;
	hkPadSpu<hknpMaterial const *> m_materials;
	hkPadSpu<unsigned int> m_numMaterials;
	hkPadSpu<hknpMotionProperties const *> m_motionProperties;
	hkPadSpu<hknpModifierManager *> m_modifierManager;
	hkPadSpu<hknpShapeTagCodec const *> m_shapeTagCodec;
	hknpContactSolverType::Enum m_contactSolverType;
	unsigned char pad_0044[0xc];
	hknpInplaceTriangleShape m_triangleShapePrototype0;
	hknpInplaceTriangleShape m_triangleShapePrototype1;
	hkPadSpu<hknpTriangleShape *> m_triangleShapePrototypes[2];
	hkPadSpu<hknpDeactivationThreadData *> m_deactivationData;
	hkPadSpu<hknpSolverStepInfo *> m_solverStepInfo;
	hkPadSpu<hknpDeactivationStepInfo *> m_deactivationStepInfo;
	hkPadSpu<hknpGrid<hknpIdxRange> *> m_cellIdxToGlobalSolverId;
	hkPadSpu<hknpSpaceSplitterData *> m_spaceSplitterData;
	hkPadSpu<bool> m_useHeapMemoryForJacobians;
	hkPadSpu<hkThreadLocalBlockStreamAllocator *> m_tempAllocator;
	hkPadSpu<hkThreadLocalBlockStreamAllocator *> m_heapAllocator;
	hkPadSpu<hkThreadLocalBlockStreamAllocator *> m_jacobianAllocator;
	hknpCsContactJacInjector* m_jacInjectors[3];
	hkBlockStream<hkCommand> m_commandBlockStream;
	hkPadSpu<hkBlockStreamCommandWriter *> m_commandWriter;
	hkPadSpu<hknpCommandGrid *> m_commandGrid;
	hkBlockStreamBase::LinkedRange m_currentGridEntryRange;
	int m_currentGridEntryDebug;
	unsigned char pad_03d4[0xc];
};
class hknpSimulationContext
{
public:
	hkTaskGraph* m_taskGraph;
	int m_numCpuThreads;
	int m_numSpuThreads;
	hknpSimulationThreadContext m_threadContexts[12];
	hknpCommandGrid m_commandGrid;
	hkBlockStream<hkCommand> m_deferredCommandStream;
	hkThreadLocalBlockStreamAllocator* m_deferredCommandStreamAllocator;
	unsigned char pad_2fa8[0x8];
};
class hknpActionManager : public hkReferencedObject
{
public:
	struct ActionAddedSignal;
	struct ActionRemovedSignal;
	struct Signals;
	struct ActionAddedSignal : public hkSignal1<hknpAction *>
	{
	};
	struct ActionRemovedSignal : public hkSignal1<hknpAction *>
	{
	};
	struct Signals
	{
		hknpActionManager::ActionAddedSignal m_actionAdded;
		hknpActionManager::ActionRemovedSignal m_actionRemoved;
	};
	hknpWorld* m_world;
	hkArray<hkRefPtr<hknpAction>,hkContainerHeapAllocator> m_actions;
	hkBitField m_bodies;
	hknpActionManager::Signals m_signals;
};
class hknpBroadPhaseConfig : public hkReferencedObject
{
public:
};
class hknpCollisionFilter : public hkReferencedObject
{
public:
	enum Type {};
	hkEnum<hknpCollisionFilter::Type,unsigned char> m_type;
};
struct _LIST_ENTRY
{
	_LIST_ENTRY* Flink;
	_LIST_ENTRY* Blink;
};
struct _RTL_CRITICAL_SECTION_DEBUG
{
	unsigned short Type;
	unsigned short CreatorBackTraceIndex;
	_RTL_CRITICAL_SECTION* CriticalSection;
	_LIST_ENTRY ProcessLocksList;
	unsigned long EntryCount;
	unsigned long ContentionCount;
	unsigned long Flags;
	unsigned short CreatorBackTraceIndexHigh;
	unsigned short SpareWORD;
};
class hknpCollisionCacheRange : public hkBlockStreamBase::Range
{
public:
};
class hknpDeactivatedIsland
{
public:
	struct ActivationInfo;
	struct ActivationInfo
	{
		hknpActivationListener* m_activationListener;
		void* m_userData;
	};
	hknpCollisionCacheRange m_inactiveCaches;
	hknpCollisionCacheRange m_inactiveChildCaches;
	hkArray<hknpBodyId,hkContainerHeapAllocator> m_bodyIds;
	hkArray<hknpDeactivatedIsland::ActivationInfo,hkContainerHeapAllocator> m_activationListeners;
	hkArray<hknpBodyIdPair,hkContainerHeapAllocator> m_bodyPairsWithoutCache;
	hkHandle<unsigned short,65535,hknpIslandIdDiscriminant> m_islandId;
	hkHandle<unsigned short,65535,hknpIslandIdDiscriminant> m_nextConnectedIslandId;
	hkHandle<unsigned short,65535,hknpIslandIdDiscriminant> m_headConnectedIslandId;
	unsigned short m_garbageIndex;
	hkBool m_useExclusiveCacheRanges;
	hkBool m_isMarkedForActivation;
};
struct hknpBodyIdPair
{
	hknpBodyId m_bodyA;
	hknpBodyId m_bodyB;
};
struct hknpIslandIdDiscriminant
{
};
class hknpActivationListener
{
public:
	virtual ~hknpActivationListener();
};
class hknpConvexShape : public hknpShape
{
public:
	hkRelArray<hkcdVertex> m_vertices;
	unsigned char pad_0034[0xc];
};
class hknpConvexPolytopeShape : public hknpConvexShape
{
public:
	struct Face;
	struct Face
	{
		unsigned short m_firstIndex;
		unsigned char m_numIndices;
		unsigned char m_minHalfAngle;
	};
	hkRelArray<hkVector4f> m_planes;
	hkRelArray<hknpConvexPolytopeShape::Face> m_faces;
	hkRelArray<unsigned char> m_indices;
};
class hknpTriangleShape : public hknpConvexPolytopeShape
{
public:
};
struct hknpDeactivationThreadData
{
	hkBitField m_solverVelOkToDeactivate;
	unsigned char pad_0018[0x8];
};
class hknpSolverStepInfo
{
public:
	hkPadSpu<hkBlockStreamAllocator *> m_tempAllocator;
	hkPadSpu<hkBlockStreamAllocator *> m_heapAllocator;
	hknpSimulationContext* m_simulationContext;
	hknpSolverData* m_solverData;
	hkPadSpu<hkBool> m_updateBodiesOnLastSubIntegrationStep;
	hkPadSpu<hknpSolverInfo const *> m_solverInfo;
	hkPadSpu<hknpSpaceSplitter const *> m_spaceSplitter;
	hkPadSpu<hkIntSpaceUtil const *> m_intSpaceUtil;
	hkPadSpu<hknpIdxRange *> m_motionGridEntriesStart;
	hkPadSpu<hknpBody *> m_bodies;
	hkPadSpu<hknpMotion *> m_motions;
	hkPadSpu<hknpBodyQuality const *> m_qualities;
	hkPadSpu<hknpSolverVelocity *> m_solverVelocities;
	hkPadSpu<hknpConstraint const *> m_constraints;
	hkPadSpu<hknpCsAbstractJacGrid *> m_jacGrids[3];
	hkPadSpu<hknpSolverSumVelocity *> m_solverSumVelocities;
	hkPadSpu<hknpDeactivationState *> m_deactivationStates;
	hkPadSpu<hknpMotionProperties const *> m_motionProperties;
	hkPadSpu<unsigned int> m_numMotionProperties;
	hkPadSpu<hknpBodyId const *> m_dynamicBodyIds;
	hkPadSpu<unsigned int> m_numDynamicBodyIds;
	hkPadSpu<unsigned int *> m_numBodyChunksUpdated;
	unsigned int m_numBodyChunksUpdatedVar;
	unsigned char pad_00c4[0xc];
};
class hknpDeactivationStepInfo
{
public:
	hkUnionFind* m_unionFind;
	hkFixedArray<int>* m_buffer;
	hknpDeactivationThreadData m_data[12];
	int m_numBodies;
	int m_numThreads;
	bool m_canAddEdges;
};
struct hknpIdxRange
{
	int m_start;
	int m_numElements;
};
struct hknpSpaceSplitterData
{
	class Int64Vector4;
	class Int64Vector4
	{
	public:
		__int64 m_values[4];
	};
	hknpSpaceSplitterData::Int64Vector4 m_cellCenter[16];
};
class hkThreadLocalBlockStreamAllocator
{
public:
	int m_threadId;
	hkPadSpu<hkBlockStreamAllocator *> m_blockStreamAllocator;
	hkPadSpu<int> m_numFreeBlocks;
	hkBlockStreamBase::Block* m_freeBlocks[8];
};
class hkBlockStreamCommandWriter : public hkSecondaryCommandDispatcher
{
public:
	hkBlockStream<hkCommand>::Writer m_writer;
};
class hknpModifierSharedData
{
public:
	hkPadSpu<hkBlockStream<char> *> m_lastFrameContactData;
	hkPadSpu<hknpSpaceSplitter *> m_spaceSplitter;
	hkPadSpu<unsigned int> m_spaceSplitterSize;
	hkPadSpu<hknpSolverInfo const *> m_solverInfo;
	hkSimdFloat32 m_collisionTolerance;
};
class hknpCollisionCacheWriter : public hkBlockStream<hknpCollisionCache>::Writer
{
public:
};
// ---- end of layout header; hand-written part follows
struct hknpCdBodyBase
{
	const hknpBody* m_body;
	const hknpBodyQuality* m_quality;
	const hknpMotion* m_motion;
	const hknpShape* m_rootShape;
	const hknpMaterial* m_material;
	unsigned int m_shapeKey;
};
struct hknpCollisionCacheDestructReason
{
	enum Enum { DUMMY = 0 };
};
struct hknpCdBody;
struct hknpInternalCollideSharedData;
struct hknpJacobianConsumer;
struct hknpCollideTimers;
struct hknpCompositeCollisionCache : public hknpCollisionCache
{
	unsigned int m_numHits;
	unsigned char m_nmpTimeToLive;
	unsigned char m_contactCacheAngularTim;
	unsigned short m_contactCacheLinearTim;
	unsigned char m_levelOfDetail;
	unsigned char m_padding6[7];
	hknpCollisionCacheRange m_childCacheRange;
	struct NmpBuffer { unsigned char m_buffer[32]; } m_nmpBuffer;
};
class hknpCollisionDetector
{
public:
	virtual ~hknpCollisionDetector();
	virtual void collide(const hknpSimulationThreadContext& tl, const hknpModifierSharedData& sharedData, hknpCdBody* cdBodyA, const hknpShape* shapeA, hknpCdBody* cdBodyB, const hknpShape* shapeB, hknpCollisionCache* cache, hknpCsContactJacInjector* jacInjector);
	virtual void destructCollisionCache(const hknpSimulationThreadContext& tl, const hknpModifierSharedData& sharedData, hknpCollisionCache* cache, hknpCollisionCacheStream* cacheStream, hknpCollisionCacheStream* childCacheStream, hknpCdBodyBase* cdBodyA, hknpCdBodyBase* cdBodyB, hknpCollisionCacheDestructReason::Enum reason) = 0;
	virtual void destructAndKillJacobian(const hknpSimulationThreadContext& tl, const hknpModifierSharedData& sharedData, hknpCollisionCache* cache, hknpCollisionCacheStream* cacheStream, hknpCollisionCacheStream* childCacheStream, hknpCdBodyBase* cdBodyA, hknpCdBodyBase* cdBodyB, hknpCollisionCacheDestructReason::Enum reason) = 0;
	unsigned int m_useChildCaches;
};
class hknpCompositeCollisionDetector : public hknpCollisionDetector
{
public:
	virtual void collideWithChildren(const hknpSimulationThreadContext& tl, const hknpInternalCollideSharedData& sharedData, hknpCdBody* cdBodyA, const hknpShape* shapeA, hknpCdBody* cdBodyB, const hknpShape* shapeB, hknpCompositeCollisionCache* cache, hknpCollisionCacheStream* cacheStream, hknpCollisionCacheStream* childCacheStream, hknpCollisionCacheWriter* childWriter, hknpJacobianConsumer* jc, hknpCsContactJacInjector* jacInjector, hknpCollideTimers* timers) = 0;
	virtual void moveAndConsumeChildCachesZeroJacobianPointers(const hknpSimulationThreadContext& tl, hknpCompositeCollisionCache* cache, hknpCollisionCacheStream* streamIn, hknpCollisionCacheStream* childStreamIn, hknpCollisionCacheWriter* childWriter);
	virtual void moveChildCachesWithoutConsuming(const hknpSimulationThreadContext& tl, hknpCompositeCollisionCache* cache, hknpCollisionCacheWriter* childWriter);
};
inline void* hkBlockStreamBase::Writer::reserveBytes(int numBytes)
{
	int nextLocation = m_currentByteLocation + numBytes;
	if (nextLocation <= 4064)
	{
		return m_currentBlock->m_data + m_currentByteLocation;
	}
	return allocateAndAccessNewBlock();
}
inline void hkBlockStreamBase::Writer::advance(int numBytes)
{
	int nextLocation = m_currentByteLocation + numBytes;
	int numElements = m_currentBlockNumElems + 1;
	m_currentByteLocation = nextLocation;
	m_currentBlockNumElems = numElements;
}
struct hkl_ReadCheck
{
    hknpThreadSafetyCheck* m_check;
    hkl_ReadCheck(const hknpThreadSafetyCheck* check) : m_check(const_cast<hknpThreadSafetyCheck*>(check)) { m_check->acquireReadAccess(); }
    ~hkl_ReadCheck() throw() { m_check->releaseReadAccess(); }
};

void hknpDeactivationManager::deactivateCaches(const hknpSimulationThreadContext& tl, const hknpModifierSharedData& sharedData, bool deleteCaches, const hknpCollisionCache* cache, hknpCollisionCacheStream& inactiveChildCacheStreamIn, hknpCollisionCacheWriter& inactiveCacheWriter, hknpCollisionCacheWriter& inactiveChildCacheWriter, hkArray<hknpBodyIdPair,hkContainerHeapAllocator>& bodyPairsWithoutCacheOut)
{
	hknpWorld* const world = tl.m_world;
	if (deleteCaches)
	{
		hknpBodyIdPair& pair = bodyPairsWithoutCacheOut.expandOne();
		pair.m_bodyA = cache->m_bodyA;
		pair.m_bodyB = cache->m_bodyB;
		hknpBodyId idA = cache->m_bodyA;
		const hknpBody* bodyA;
		{
			hkl_ReadCheck readCheck(&world->m_threadSafetyCheck);
			bodyA = &world->m_bodyManager.m_bodies[idA.value()];
		}
		hknpBodyId idB = cache->m_bodyB;
		const hknpBody* bodyB;
		{
			hkl_ReadCheck readCheck(&world->m_threadSafetyCheck);
			bodyB = &world->m_bodyManager.m_bodies[idB.value()];
		}
		const hknpMotion* motions = tl.m_world->m_motionManager.m_motions.begin();
		hknpCdBodyBase cdBodyB;
		hknpCdBodyBase cdBodyA;
		cdBodyA.m_body = bodyA;
		cdBodyA.m_rootShape = bodyA->m_shape;
		cdBodyA.m_motion = motions + bodyA->m_motionId.value();
		cdBodyA.m_material = tl.m_materials.val() + bodyA->m_materialId.value();
		cdBodyA.m_shapeKey = 0xffffffff;
		cdBodyB.m_body = bodyB;
		cdBodyB.m_rootShape = bodyB->m_shape;
		cdBodyB.m_motion = motions + bodyB->m_motionId.value();
		cdBodyB.m_material = tl.m_materials.val() + bodyB->m_materialId.value();
		cdBodyB.m_shapeKey = 0xffffffff;
		if (cache->m_type == 1)
		{
			cdBodyB.m_shapeKey = cache->m_bodyA.value();
		}
		else if (cache->m_type == 2)
		{
			cdBodyA.m_shapeKey = cache->m_bodyA.value();
		}
		hknpCollisionCache* c = const_cast<hknpCollisionCache*>(cache);
		if (cache->m_type == 1)
		{
			c->m_qualityFlagsOrTriggerFlags.orWith(0x4000);
		}
		tl.m_modifierManager.val()->m_collisionDetectors[cache->m_type]->destructCollisionCache(tl, sharedData, c, &inactiveChildCacheStreamIn, 0, &cdBodyA, &cdBodyB, (hknpCollisionCacheDestructReason::Enum)5);
		c->m_qualityFlagsOrTriggerFlags.andWith(0xbfff);
	}
	else
	{
		hknpCollisionCache* dst = (hknpCollisionCache*)inactiveCacheWriter.reserveBytes(cache->getSizeInBytes());
		hkString::memCpy16NonEmpty(dst, cache, cache->getSizeInBytes() >> 4);
		hknpCompositeCollisionDetector* detector = (hknpCompositeCollisionDetector*)tl.m_modifierManager.val()->m_collisionDetectors[dst->m_type];
		if (dst->m_type == 1 && dst->m_sizeDiv16 > 2)
		{
			hknpCompositeCollisionCache* cc = (hknpCompositeCollisionCache*)dst;
			cc->m_childCacheRange.m_startByteLocation = 0;
			cc->m_childCacheRange.m_startBlockNumElements = 0;
			cc->m_childCacheRange.m_numElements = 0;
			cc->m_nmpBuffer.m_buffer[0] = 0;
			cc->m_nmpBuffer.m_buffer[1] = 0;
		}
		if (detector->m_useChildCaches)
		{
			detector->moveAndConsumeChildCachesZeroJacobianPointers(tl, (hknpCompositeCollisionCache*)dst, &inactiveChildCacheStreamIn, 0, &inactiveChildCacheWriter);
		}
		inactiveCacheWriter.advance(dst->getSizeInBytes());
	}
}
}   // namespace ns_hknpDeactivationManager_deactivateCaches
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141755af0  Havok/physics/physics/dynamics/simulation/deactivation/hknpDeactivationManager.cpp:674
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpDeactivationManager_markBodyForActivation {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?markBodyForActivation@hknpDeactivationManager@@QEAAXUhknpBodyId@@@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Physics/hknpPhysics.h -Gd -TP
// source: Havok/Physics/Physics/Dynamics/Simulation/Deactivation/hknpDeactivationManager.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
template<class T0> struct hkBitFieldStorage;
template<class T0> class hkBitFieldBase;
template<class T0> class hkBlockStream;
template<class T0> struct hkSignal1;
template<class T0, class T1, int V2> class hkPtrAndInt;
template<class T0, class T1> struct hkSignal2;
template<class T0, class T1, class T2> struct hkSignal3;
template<class T0> class hknpGrid;
template<class T0, class T1, int V2, class T3> struct hkFreeListArray;
template<class T0> struct hkFreeListArrayElement;
struct _LIST_ENTRY;
struct _RTL_CRITICAL_SECTION;
struct _RTL_CRITICAL_SECTION_DEBUG;
struct hkAabb16;
class hkBitField;
namespace hkBlockStreamBase {
	struct Block;
}
namespace hkBlockStreamBase {
	class LinkedRange;
}
namespace hkBlockStreamBase {
	class Range;
}
namespace hkBlockStreamBase {
	class Stream;
}
namespace hkBlockStreamBase {
	class Writer;
}
class hkBlockStreamCommandWriter;
class hkCommand;
class hkCriticalSection;
class hkIntSpaceUtil;
class hkLocalFrame;
class hkPrimaryCommandDispatcher;
class hkRefCountedProperties;
class hkSecondaryCommandDispatcher;
struct hkSignal;
struct hkSignal0;
struct hkSlot;
class hkTask;
struct hkTaskGraph;
class hkThreadLocalBlockStreamAllocator;
class hknpAction;
class hknpActionManager;
class hknpActivationListener;
class hknpBody;
struct hknpBodyCinfo;
struct hknpBodyId;
struct hknpBodyIdBaseDiscriminant;
struct hknpBodyIdPair;
class hknpBodyManager;
class hknpBodyQuality;
struct hknpBodyQualityId;
struct hknpBodyQualityIdBaseDiscriminant;
class hknpBodyQualityLibrary;
class hknpBroadPhase;
class hknpBroadPhaseConfig;
struct hknpClosestPointsQuery;
struct hknpCollisionCache;
class hknpCollisionCacheManager;
class hknpCollisionCacheRange;
class hknpCollisionCacheStream;
struct hknpCollisionCacheType;
class hknpCollisionDetector;
struct hknpCollisionDispatchType;
class hknpCollisionDispatcher;
class hknpCollisionFilter;
struct hknpCollisionFlags;
class hknpCollisionQueryCollector;
struct hknpCollisionQueryContext;
class hknpCollisionQueryDispatcherBase;
class hknpCommandGrid;
class hknpConstraint;
class hknpConstraintAtomSolver;
class hknpConstraintCinfo;
class hknpConstraintManager;
class hknpConstraintSolver;
class hknpContactConstraintSolver;
struct hknpContactSolverType;
class hknpCsAtomJacGrid;
class hknpCsAtomJacRange;
class hknpCsContactJacGrid;
struct hknpCsContactJacInjector;
class hknpCsContactJacRange;
class hknpCsContactJacWriter;
class hknpCsJacAndTempsRange;
class hknpCsJacRange;
class hknpDeactivatedIsland;
class hknpDeactivationManager;
class hknpDeactivationStepInfo;
struct hknpDeactivationThreadData;
class hknpEventDispatcher;
struct hknpIdxRange;
struct hknpImmediateConstraintIdDiscriminant;
class hknpInplaceTriangleShape;
class hknpInternalCommandProcessor;
struct hknpIslandIdDiscriminant;
class hknpMaterial;
struct hknpMaterialId;
struct hknpMaterialIdBaseDiscriminant;
class hknpMaterialLibrary;
class hknpModifier;
class hknpModifierManager;
class hknpMotion;
struct hknpMotionCinfo;
struct hknpMotionId;
struct hknpMotionIdBaseDiscriminant;
class hknpMotionManager;
class hknpMotionProperties;
struct hknpMotionPropertiesId;
struct hknpMotionPropertiesIdBaseDiscriminant;
class hknpMotionPropertiesLibrary;
class hknpNullShapeTagCodec;
class hknpPostCollideTask;
class hknpPostSolveTask;
struct hknpQueryFilterData;
class hknpShape;
struct hknpShapeCastQuery;
class hknpShapeManager;
struct hknpShapeQueryInfo;
class hknpShapeSignals;
class hknpShapeTagCodec;
class hknpSimulation;
class hknpSimulationContext;
class hknpSimulationThreadContext;
class hknpSolverData;
struct hknpSolverIdDiscriminant;
class hknpSolverStepInfo;
class hknpSolverSumVelocity;
class hknpSolverVelocity;
class hknpSpaceSplitter;
struct hknpSpaceSplitterData;
class hknpSurfaceVelocity;
class hknpThreadSafetyCheck;
class hknpTriangleShape;
class hknpWeldingModifier;
class hknpWorld;
struct hknpWorldCinfo;
struct hknpWorldSignals;
struct hkpConstraintAtom;
class hkpConstraintData;
struct hkpConstraintRuntime;
class hknpDeactivationManager
{
public:
	void markBodyForActivation(hknpBodyId bodyId);
	hknpWorld* m_world;
	hkArray<hknpDeactivationState,hkContainerHeapAllocator> m_deactivationStates;
	hkArray<hknpDeactivatedIsland *,hkContainerHeapAllocator> m_deactivatedIslands;
	hkArray<hkHandle<unsigned short,65535,hknpIslandIdDiscriminant>,hkContainerHeapAllocator> m_freeIslandIds;
	hkPointerMap<unsigned __int64,int,hkContainerHeapAllocator> m_bodyLinks;
	hkArray<hknpBodyId,hkContainerHeapAllocator> m_bodiesMarkedForDeactivation;
	hkArray<hkHandle<unsigned short,65535,hknpIslandIdDiscriminant>,hkContainerHeapAllocator> m_islandsMarkedForActivation;
	hkArray<hknpDeactivatedIsland *,hkContainerHeapAllocator> m_newlyDeactivatedIslands;
	hkArray<hkHandle<unsigned short,65535,hknpIslandIdDiscriminant>,hkContainerHeapAllocator> m_inactiveIslands;
	int m_totalGarbage;
	int m_garbageIterator;
	int m_garbageIteratorEnd;
	int m_largeIslandSize;
	hkArray<hknpBodyId,hkContainerHeapAllocator> m_newActivatedBodyIds;
	hkArray<hknpBodyIdPair,hkContainerHeapAllocator> m_activatedBodyPairsWithoutCache;
	hkArray<hknpCollisionCacheRange,hkContainerHeapAllocator> m_newActivatedCacheRanges;
};
template<> struct hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> >
{
	hkArray<unsigned int,hkContainerHeapAllocator> m_words;
	int m_numBits;
};
template<> class hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > >
{
public:
	hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > m_storage;
};
class hkBitField : public hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > >
{
public:
};
namespace hkBlockStreamBase {
	class Stream
	{
	public:
		hkBlockStreamAllocator* m_allocator;
		int m_numTotalElements;
		hkBlockStreamBase::Stream* m_blockStreamPpu;
		hkBool m_partiallyFreed;
		hkBool m_zeroNewBlocks;
		hkBool m_isLocked;
		hkBool m_spuWronglySentConsumedBlockStreamBack;
		hkInplaceArrayAligned16<hkBlockStreamBase::Block *,24,hkContainerHeapAllocator> m_blocks;
	};
}
template<> class hkBlockStream<char> : public hkBlockStreamBase::Stream
{
public:
};
class hkIntSpaceUtil
{
public:
	hkVector4f m_bitOffsetLow;
	hkVector4f m_bitOffsetHigh;
	hkVector4f m_bitScale;
	hkVector4f m_bitScaleInv;
	hkAabb m_aabb;
};
struct hknpBodyId : public hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>
{
	hknpBodyId() {}
	explicit hknpBodyId(int value) : hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>(value) {}
	hknpBodyId(const hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>& handle) : hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>(handle) {}
};
class hknpBodyManager
{
public:
	struct PropertyBuffer;
	struct ScheduledBodyChange;
	enum ScheduledBodyFlagsEnum {};
	hknpWorld* m_world;
	hknpMotionManager* m_motionManager;
	hkArray<hknpBody,hkContainerHeapAllocator> m_bodies;
	hkBool m_bodyBufferIsUserOwned;
	hknpBodyId m_firstFreeBodyId;
	hkArray<hkAabb16,hkContainerHeapAllocator> m_previousAabbs;
	hkArray<hkStringPtr,hkContainerHeapAllocator> m_bodyNames;
	hkMap<unsigned short,hknpBodyManager::PropertyBuffer *,hkMapOperations<unsigned short>,hkContainerHeapAllocator> m_propertyMap;
	unsigned int m_numAllocatedBodies;
	unsigned int m_numMarkedBodies;
	unsigned int m_peakBodyIndex;
	hkArray<hknpBodyId,hkContainerHeapAllocator> m_activeBodyIds;
	hkArray<unsigned char,hkContainerHeapAllocator> m_bodyIdToCellIndexMap;
	hkArray<hknpBodyManager::ScheduledBodyChange,hkContainerHeapAllocator> m_scheduledBodyChanges;
	hkArray<unsigned int,hkContainerHeapAllocator> m_scheduledBodyChangeIndices;
	hkArray<hknpBodyId,hkContainerHeapAllocator> m_bodiesToAddAsActive;
	hkArray<hknpBodyId,hkContainerHeapAllocator> m_bodiesToAddAsInactive;
};
class hknpConstraintManager
{
public:
	hknpWorld* m_world;
	hknpConstraint* m_constraintBuffer;
	unsigned int m_capacity;
	hkBool m_constraintBufferIsUserOwned;
	hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> m_firstDestroyedConstraintId;
	hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> m_firstFreeConstraintId;
	unsigned int m_numAllocatedConstraints;
	unsigned int m_numDestroyedConstraints;
	hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> m_peakConstraintId;
};
struct hknpContactSolverType
{
	enum Enum {};
};
struct hknpMotionId : public hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>
{
	hknpMotionId() {}
	explicit hknpMotionId(int value) : hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>(value) {}
	hknpMotionId(const hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>& handle) : hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>(handle) {}
};
class hknpMotionManager
{
public:
	struct CellData;
	hknpBodyManager* m_bodyManager;
	hkArray<hknpMotion,hkContainerHeapAllocator> m_motions;
	hkBool m_motionBufferIsUserOwned;
	hknpMotionId m_firstFreeMotionId;
	hknpMotionId m_firstMarkedMotionId;
	unsigned int m_numAllocatedMotions;
	unsigned int m_numMarkedMotions;
	unsigned int m_peakMotionIndex;
	hkArray<hknpMotionManager::CellData,hkContainerHeapAllocator> m_activeMotionGrid;
	hkBool m_isLocked;
};
class hknpShapeManager
{
public:
	struct MutableShapeInfo;
	hkArray<hknpShapeManager::MutableShapeInfo *,hkContainerHeapAllocator> m_mutableShapeInfos;
	hkArray<hknpShapeManager::MutableShapeInfo *,hkContainerHeapAllocator> m_freeMutableShapeInfos;
	hkBool m_isAnyShapeMutated;
};
struct _RTL_CRITICAL_SECTION
{
	_RTL_CRITICAL_SECTION_DEBUG* DebugInfo;
	long LockCount;
	long RecursionCount;
	void* OwningThread;
	void* LockSemaphore;
	unsigned __int64 SpinCount;
};
class hkCriticalSection
{
public:
	_RTL_CRITICAL_SECTION m_section;
};
class hknpThreadSafetyCheck
{
public:
	struct State;
	struct State
	{
		unsigned int m_numReaders : 5;
		unsigned int m_numWriters : 3;
		unsigned int m_writerThreadId : 24;
	};
	void acquireReadAccess();
	void releaseReadAccess();
	hknpThreadSafetyCheck::State m_state;
	hkCriticalSection m_criticalSection;
	hkBool m_enabled;
};
struct hknpWorldCinfo
{
	enum LeavingBroadPhaseBehavior {};
	enum SimulationType {};
	int m_bodyBufferCapacity;
	hknpBody* m_userBodyBuffer;
	int m_motionBufferCapacity;
	hknpMotion* m_userMotionBuffer;
	int m_constraintBufferCapacity;
	hknpConstraint* m_userConstraintBuffer;
	hkBlockStreamAllocator* m_persistentStreamAllocator;
	hkRefPtr<hknpMaterialLibrary> m_materialLibrary;
	hkRefPtr<hknpMotionPropertiesLibrary> m_motionPropertiesLibrary;
	hkRefPtr<hknpBodyQualityLibrary> m_qualityLibrary;
	hkEnum<hknpWorldCinfo::SimulationType,unsigned char> m_simulationType;
	int m_numSplitterCells;
	hkVector4f m_gravity;
	hkBool m_enableContactCaching;
	hkBool m_mergeEventsBeforeDispatch;
	hkEnum<hknpWorldCinfo::LeavingBroadPhaseBehavior,unsigned char> m_leavingBroadPhaseBehavior;
	hkAabb m_broadPhaseAabb;
	hkRefPtr<hknpBroadPhaseConfig> m_broadPhaseConfig;
	hkRefPtr<hknpCollisionFilter> m_collisionFilter;
	hkRefPtr<hknpShapeTagCodec> m_shapeTagCodec;
	float m_collisionTolerance;
	float m_relativeCollisionAccuracy;
	hkBool m_enableWeldingForDefaultObjects;
	hkBool m_enableWeldingForCriticalObjects;
	float m_solverTau;
	float m_solverDamp;
	int m_solverIterations;
	int m_solverMicrosteps;
	float m_defaultSolverTimestep;
	float m_maxApproachSpeedForHighQualitySolver;
	hkBool m_enableDeactivation;
	hkBool m_deleteCachesOnDeactivation;
	int m_largeIslandSize;
	hkBool m_enableSolverDynamicScheduling;
	hknpContactSolverType::Enum m_contactSolverType;
	float m_unitScale;
	hkBool m_applyUnitScaleToStaticConstants;
};
template<> class hkPtrAndInt<hkSlot,unsigned int,3>
{
public:
	unsigned __int64 m_ptrAndInt;
};
struct hkSlot
{
	virtual ~hkSlot();
	hkPtrAndInt<hkSlot,unsigned int,3> m_next;
	void* m_object;
};
struct hkSignal
{
	hkPtrAndInt<hkSlot,unsigned int,3> m_slots;
};
template<> struct hkSignal1<hknpWorld *> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> > : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hkVector4f const &> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpBodyId> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpBodyManager *> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpConstraint *> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpConstraintManager *> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpMotionId> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpMotionManager *> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpSolverData *> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpStepInput const &> : public hkSignal
{
};
template<> struct hkSignal3<hknpWorld *,hknpBodyCinfo const *,hknpBodyId> : public hkSignal
{
};
template<> struct hkSignal3<hknpWorld *,hknpBodyId,bool> : public hkSignal
{
};
template<> struct hkSignal3<hknpWorld *,hknpBodyId,hkRefPtr<hknpShape const > &> : public hkSignal
{
};
template<> struct hkSignal3<hknpWorld *,hknpBodyId,hknpBodyId> : public hkSignal
{
};
template<> struct hkSignal3<hknpWorld *,hknpBodyId,hknpMotionId> : public hkSignal
{
};
template<> struct hkSignal3<hknpWorld *,hknpConstraintCinfo const *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> > : public hkSignal
{
};
template<> struct hkSignal3<hknpWorld *,hknpMotionCinfo const *,hknpMotionId> : public hkSignal
{
};
struct hknpWorldSignals
{
	struct BodyAddedSignal;
	struct BodyAttachToCompoundSignal;
	struct BodyBufferChangedSignal;
	struct BodyBufferFullSignal;
	struct BodyChangedSignal;
	struct BodyCreatedSignal;
	struct BodyDestroyedSignal;
	struct BodyDetachToCompoundSignal;
	struct BodyRemovedSignal;
	struct BodyShapeSetSignal;
	struct BodySwitchStaticDynamicSignal;
	struct ConstraintBufferChangedSignal;
	struct ConstraintBufferFullSignal;
	struct ConstraintCreatedSignal;
	struct ConstraintDestroyedSignal;
	struct ConstraintDisabledSignal;
	struct ConstraintEnabledSignal;
	struct ImmediateConstraintAddedSignal;
	struct MotionBufferChangedSignal;
	struct MotionBufferFullSignal;
	struct MotionCreatedSignal;
	struct MotionDestroyedSignal;
	struct PostCollideSignal;
	struct PostSolveSignal;
	struct PreCollideSignal;
	struct PreSolveSignal;
	struct StaticBodyMovedSignal;
	struct WorldDestroyedSignal;
	struct WorldShiftedSignal;
	struct WorldDestroyedSignal : public hkSignal1<hknpWorld *>
	{
	};
	struct WorldShiftedSignal : public hkSignal2<hknpWorld *,hkVector4f const &>
	{
	};
	struct BodyBufferFullSignal : public hkSignal2<hknpWorld *,hknpBodyManager *>
	{
	};
	struct BodyBufferChangedSignal : public hkSignal2<hknpWorld *,hknpBodyManager *>
	{
	};
	struct BodyCreatedSignal : public hkSignal3<hknpWorld *,hknpBodyCinfo const *,hknpBodyId>
	{
	};
	struct BodyAddedSignal : public hkSignal2<hknpWorld *,hknpBodyId>
	{
	};
	struct BodyRemovedSignal : public hkSignal2<hknpWorld *,hknpBodyId>
	{
	};
	struct BodyDestroyedSignal : public hkSignal2<hknpWorld *,hknpBodyId>
	{
	};
	struct MotionBufferFullSignal : public hkSignal2<hknpWorld *,hknpMotionManager *>
	{
	};
	struct MotionBufferChangedSignal : public hkSignal2<hknpWorld *,hknpMotionManager *>
	{
	};
	struct MotionCreatedSignal : public hkSignal3<hknpWorld *,hknpMotionCinfo const *,hknpMotionId>
	{
	};
	struct MotionDestroyedSignal : public hkSignal2<hknpWorld *,hknpMotionId>
	{
	};
	struct StaticBodyMovedSignal : public hkSignal2<hknpWorld *,hknpBodyId>
	{
	};
	struct BodySwitchStaticDynamicSignal : public hkSignal3<hknpWorld *,hknpBodyId,bool>
	{
	};
	struct BodyAttachToCompoundSignal : public hkSignal3<hknpWorld *,hknpBodyId,hknpBodyId>
	{
	};
	struct BodyDetachToCompoundSignal : public hkSignal3<hknpWorld *,hknpBodyId,hknpMotionId>
	{
	};
	struct BodyShapeSetSignal : public hkSignal3<hknpWorld *,hknpBodyId,hkRefPtr<hknpShape const > &>
	{
	};
	struct BodyChangedSignal : public hkSignal2<hknpWorld *,hknpBodyId>
	{
	};
	struct ConstraintBufferFullSignal : public hkSignal2<hknpWorld *,hknpConstraintManager *>
	{
	};
	struct ConstraintBufferChangedSignal : public hkSignal2<hknpWorld *,hknpConstraintManager *>
	{
	};
	struct ConstraintCreatedSignal : public hkSignal3<hknpWorld *,hknpConstraintCinfo const *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >
	{
	};
	struct ConstraintDestroyedSignal : public hkSignal2<hknpWorld *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >
	{
	};
	struct ConstraintEnabledSignal : public hkSignal2<hknpWorld *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >
	{
	};
	struct ConstraintDisabledSignal : public hkSignal2<hknpWorld *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >
	{
	};
	struct ImmediateConstraintAddedSignal : public hkSignal2<hknpWorld *,hknpConstraint *>
	{
	};
	struct PreCollideSignal : public hkSignal2<hknpWorld *,hknpStepInput const &>
	{
	};
	struct PostCollideSignal : public hkSignal2<hknpWorld *,hknpSolverData *>
	{
	};
	struct PreSolveSignal : public hkSignal2<hknpWorld *,hknpSolverData *>
	{
	};
	struct PostSolveSignal : public hkSignal1<hknpWorld *>
	{
	};
	hknpWorldSignals::WorldDestroyedSignal m_worldDestroyed;
	hknpWorldSignals::WorldShiftedSignal m_worldShifted;
	hknpWorldSignals::BodyBufferFullSignal m_bodyBufferFull;
	hknpWorldSignals::BodyBufferChangedSignal m_bodyBufferChanged;
	hknpWorldSignals::BodyCreatedSignal m_bodyCreated;
	hknpWorldSignals::BodyAddedSignal m_bodyAdded;
	hknpWorldSignals::BodyRemovedSignal m_bodyRemoved;
	hknpWorldSignals::BodyDestroyedSignal m_bodyDestroyed;
	hknpWorldSignals::MotionBufferFullSignal m_motionBufferFull;
	hknpWorldSignals::MotionBufferChangedSignal m_motionBufferChanged;
	hknpWorldSignals::MotionCreatedSignal m_motionCreated;
	hknpWorldSignals::MotionDestroyedSignal m_motionDestroyed;
	hknpWorldSignals::StaticBodyMovedSignal m_staticBodyMoved;
	hknpWorldSignals::BodySwitchStaticDynamicSignal m_bodySwitchStaticDynamic;
	hknpWorldSignals::BodyAttachToCompoundSignal m_bodyAttached;
	hknpWorldSignals::BodyDetachToCompoundSignal m_bodyDetached;
	hknpWorldSignals::BodyShapeSetSignal m_bodyShapeChanged;
	hknpWorldSignals::BodyChangedSignal m_bodyChanged;
	hknpWorldSignals::ConstraintBufferFullSignal m_constraintBufferFull;
	hknpWorldSignals::ConstraintBufferChangedSignal m_constraintBufferChanged;
	hknpWorldSignals::ConstraintCreatedSignal m_constraintCreated;
	hknpWorldSignals::ConstraintDestroyedSignal m_constraintDestroyed;
	hknpWorldSignals::ConstraintEnabledSignal m_constraintEnabled;
	hknpWorldSignals::ConstraintDisabledSignal m_constraintDisabled;
	hknpWorldSignals::ImmediateConstraintAddedSignal m_immediateConstraintAdded;
	hknpWorldSignals::PreCollideSignal m_preCollide;
	hknpWorldSignals::PostCollideSignal m_postCollide;
	hknpWorldSignals::PreSolveSignal m_preSolve;
	hknpWorldSignals::PostSolveSignal m_postSolve;
};
class hknpWorld : public hkReferencedObject
{
public:
	enum SimulationStage {};
	hknpBodyManager m_bodyManager;
	hknpMotionManager m_motionManager;
	hknpConstraintManager m_constraintManager;
	hknpModifierManager* m_modifierManager;
	hkRefPtr<hkBlockStreamAllocator> m_persistentStreamAllocator;
	hkBlockStreamAllocator* m_stepLocalStreamAllocator;
	hknpSimulation* m_simulation;
	hknpSpaceSplitter* m_spaceSplitter;
	hknpBroadPhase* m_broadPhase;
	hkIntSpaceUtil m_intSpaceUtil;
	hkSimdFloat32 m_collisionTolerance;
	hknpCollisionCacheManager* m_collisionCacheManager;
	hknpCollisionDispatcher* m_collisionDispatcher;
	hknpCollisionQueryDispatcherBase* m_collisionQueryDispatcher;
	hkBool m_contactCachingEnabled;
	hkBlockStream<char> m_lastFrameContactData;
	hknpContactSolverType::Enum m_contactSolverType;
	hknpContactConstraintSolver* m_contactSolver;
	hknpConstraintAtomSolver* m_constraintAtomSolver;
	hknpSolverInfo m_solverInfo;
	hkBool m_enableSolverDynamicScheduling;
	hkArray<hknpSolverVelocity,hkContainerHeapAllocator> m_solverVelocities;
	hkArray<hknpSolverSumVelocity,hkContainerHeapAllocator> m_solverSumVelocities;
	hkBool m_deactivationEnabled;
	hknpDeactivationManager* m_deactivationManager;
	hkBool m_deleteCachesOnDeactivation;
	hknpWorldSignals m_signals;
	hkPrimaryCommandDispatcher* m_commandDispatcher;
	hkRefPtr<hkSecondaryCommandDispatcher> m_traceDispatcher;
	unsigned __int64 m_userData;
	hkVector4f m_gravity;
	hkRefPtr<hkReferencedObject> m_defaultModifierSet;
	hkRefPtr<hknpMaterialLibrary> m_materialLibrary;
	hkRefPtr<hknpMotionPropertiesLibrary> m_motionPropertiesLibrary;
	hkRefPtr<hknpBodyQualityLibrary> m_qualityLibrary;
	hkBitField m_dirtyMaterials;
	hkBitField m_dirtyQualities;
	hknpShapeManager m_shapeManager;
	hkRefPtr<hknpShapeTagCodec> m_shapeTagCodec;
	hknpNullShapeTagCodec* m_nullShapeTagCodec;
	hkRefPtr<hknpEventDispatcher> m_eventDispatcher;
	hkRefPtr<hknpInternalCommandProcessor> m_internalPhysicsCommandDispatcher;
	hkBool m_consistencyChecksEnabled;
	hknpPostCollideTask* m_postCollideTask;
	hknpPostSolveTask* m_postSolveTask;
	hkEnum<hknpWorld::SimulationStage,unsigned int> m_simulationStage;
	hknpSimulationContext* m_simulationContext;
	hknpActionManager* m_actionManager;
	hkEnum<hknpWorldCinfo::SimulationType,unsigned char> m_simulationType;
	hkBool m_mergeEventsBeforeDispatch;
	hkEnum<hknpWorldCinfo::LeavingBroadPhaseBehavior,unsigned char> m_leavingBroadPhaseBehavior;
	hknpThreadSafetyCheck m_threadSafetyCheck;
};
struct hkAabb16
{
	unsigned short m_min[3];
	unsigned short m_key;
	unsigned short m_max[3];
	unsigned short m_key1;
};
struct hknpBodyQualityId : public hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>
{
	hknpBodyQualityId() {}
	explicit hknpBodyQualityId(int value) : hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>(value) {}
	hknpBodyQualityId(const hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>& handle) : hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>(handle) {}
};
struct hknpCollisionFlags : public hkFlags<void,int>
{
};
struct hknpMaterialId : public hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>
{
	hknpMaterialId() {}
	explicit hknpMaterialId(int value) : hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>(value) {}
	hknpMaterialId(const hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>& handle) : hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>(handle) {}
};
class hknpBody
{
public:
	enum SpuFlagsEnum {};
	hkTransformf m_transform;
	hknpCollisionFlags m_flags;
	unsigned int m_collisionFilterInfo;
	const hknpShape* m_shape;
	hkAabb16 m_aabb;
	hknpBodyId m_id;
	hknpBodyId m_nextAttachedBodyId;
	hknpMotionId m_motionId;
	unsigned int m_broadPhaseId;
	hknpMaterialId m_materialId;
	hknpBodyQualityId m_qualityId;
	unsigned char m_timAngle;
	unsigned short m_maxTimDistance;
	unsigned short m_maxContactDistance;
	unsigned int m_indexIntoActiveListOrDeactivatedIslandId;
	hkHalf m_radiusOfComCenteredBoundingSphere;
	hkFlags<hknpBody::SpuFlagsEnum,unsigned char> m_spuFlags;
	unsigned char m_shapeSizeDiv16;
	hkPackedUnitVector<4> m_motionToBodyRotation;
	unsigned __int64 m_userData;
};
struct hknpBodyIdBaseDiscriminant
{
};
struct hknpMotionPropertiesId : public hkHandle<unsigned short,65535,hknpMotionPropertiesIdBaseDiscriminant>
{
	hknpMotionPropertiesId() {}
	explicit hknpMotionPropertiesId(int value) : hkHandle<unsigned short,65535,hknpMotionPropertiesIdBaseDiscriminant>(value) {}
	hknpMotionPropertiesId(const hkHandle<unsigned short,65535,hknpMotionPropertiesIdBaseDiscriminant>& handle) : hkHandle<unsigned short,65535,hknpMotionPropertiesIdBaseDiscriminant>(handle) {}
};
struct hknpMotionIdBaseDiscriminant
{
};
class hkpConstraintData : public hkReferencedObject
{
public:
	enum ConstraintType {};
	unsigned __int64 m_userData;
};
class hknpConstraint
{
public:
	enum FlagsEnum {};
	hknpBodyId m_bodyIdA;
	hknpBodyId m_bodyIdB;
	hkRefPtr<hkpConstraintData> m_data;
	hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> m_id;
	hkHandle<unsigned short,65535,hknpImmediateConstraintIdDiscriminant> m_immediateId;
	hkFlags<hknpConstraint::FlagsEnum,unsigned char> m_flags;
	hkEnum<hkpConstraintData::ConstraintType,unsigned char> m_type;
	const hkpConstraintAtom* m_atoms;
	unsigned short m_sizeOfAtoms;
	unsigned short m_sizeOfSchemas;
	unsigned char m_numSolverResults;
	unsigned char m_numSolverElemTemps;
	unsigned short m_runtimeSize;
	hkpConstraintRuntime* m_runtime;
	unsigned __int64 m_userData;
};
namespace hkBlockStreamBase {
	class Range
	{
	public:
		hkBlockStreamBase::Block* m_startBlock;
		unsigned short m_startByteLocation;
		unsigned short m_startBlockNumElements;
		int m_numElements;
	};
}
struct hknpBodyCinfo
{
	const hknpShape* m_shape;
	hknpBodyId m_reservedBodyId;
	hknpMotionId m_motionId;
	hknpBodyQualityId m_qualityId;
	hknpMaterialId m_materialId;
	unsigned int m_collisionFilterInfo;
	hknpCollisionFlags m_flags;
	float m_collisionLookAheadDistance;
	hkStringPtr m_name;
	unsigned __int64 m_userData;
	hkVector4f m_position;
	hkQuaternionf m_orientation;
	hkFlags<hknpBody::SpuFlagsEnum,unsigned char> m_spuFlags;
	hkRefPtr<hkLocalFrame> m_localFrame;
};
struct hknpMotionCinfo
{
	hknpMotionPropertiesId m_motionPropertiesId;
	hkBool m_enableDeactivation;
	float m_inverseMass;
	float m_massFactor;
	float m_maxLinearAccelerationDistancePerStep;
	float m_maxRotationToPreventTunneling;
	hkVector4f m_inverseInertiaLocal;
	hkVector4f m_centerOfMassWorld;
	hkQuaternionf m_orientation;
	hkVector4f m_linearVelocity;
	hkVector4f m_angularVelocity;
};
struct hknpCollisionDispatchType
{
	enum Enum {};
};
class hknpShape : public hkReferencedObject
{
public:
	enum FlagsEnum {};
	hkFlags<hknpShape::FlagsEnum,unsigned short> m_flags;
	unsigned char m_numShapeKeyBits;
	hkEnum<hknpCollisionDispatchType::Enum,unsigned char> m_dispatchType;
	float m_convexRadius;
	unsigned __int64 m_userData;
	hkRefCountedProperties* m_properties;
	unsigned char pad_0028[0x8];
};
class hknpConstraintCinfo
{
public:
	hkRefPtr<hkpConstraintData> m_constraintData;
	hknpBodyId m_bodyA;
	hknpBodyId m_bodyB;
	hkFlags<hknpConstraint::FlagsEnum,unsigned char> m_flags;
};
namespace hkBlockStreamBase {
	class Writer
	{
	public:
		hkBlockStreamBase::Stream* m_blockStream;
		hkBlockStreamBase::Block* m_currentBlock;
		int m_currentByteLocation;
		int m_currentBlockNumElems;
		hkThreadLocalBlockStreamAllocator* m_tlAllocator;
		hkBool m_finalized;
		int m_accessSize;
	};
}
template<> class hkBlockStream<unsigned char> : public hkBlockStreamBase::Stream
{
public:
	class Writer;
	class Writer : public hkBlockStreamBase::Writer
	{
	public:
	};
};
namespace hkBlockStreamBase {
	class LinkedRange : public hkBlockStreamBase::Range
	{
	public:
		hkBlockStreamBase::LinkedRange* m_next;
		unsigned char pad_0018[0x8];
	};
}
class hknpCsJacRange : public hkBlockStreamBase::LinkedRange
{
public:
	unsigned char m_solverId;
	unsigned char pad_0021[0xf];
};
class hknpCsJacAndTempsRange : public hknpCsJacRange
{
public:
	hkBlockStreamBase::Range m_tempsRange;
};
class hknpCsAtomJacRange : public hknpCsJacAndTempsRange
{
public:
};
template<> class hknpGrid<hknpCsAtomJacRange>
{
public:
	hkArray<hknpCsAtomJacRange,hkContainerHeapAllocator> m_entries;
};
class hknpCsAtomJacGrid : public hknpGrid<hknpCsAtomJacRange>
{
public:
};
class hknpCsContactJacWriter : public hkBlockStream<unsigned char>::Writer
{
public:
	struct SolveStateInfo;
	struct SolveStateInfo
	{
		int totalBytes;
		int maxNumPoints;
	};
	hknpCsContactJacWriter::SolveStateInfo m_solveStateInfo;
};
class hknpCsContactJacRange : public hknpCsJacAndTempsRange
{
public:
	hknpCsContactJacWriter::SolveStateInfo m_solveStateInfo;
	unsigned char pad_0048[0x8];
};
template<> class hknpGrid<hknpCsContactJacRange>
{
public:
	hkArray<hknpCsContactJacRange,hkContainerHeapAllocator> m_entries;
};
class hknpCsContactJacGrid : public hknpGrid<hknpCsContactJacRange>
{
public:
};
class hknpSolverData : public hkBaseObject
{
public:
	struct ThreadData;
	unsigned char pad_0008[0x8];
	hknpCsContactJacGrid m_jacMovingGrid;
	hknpCsContactJacGrid m_jacFixedGrid;
	hknpCsAtomJacGrid m_jacConstraintsGrid;
	hkBlockStream<unsigned char> m_contactSolverTempsStream;
	hkArray<hknpSolverData::ThreadData,hkContainerHeapAllocator> m_threadData;
	hknpSimulationContext* m_simulationContext;
	unsigned char pad_0158[0x8];
};
class hknpCollisionCacheRange : public hkBlockStreamBase::Range
{
public:
};
class hknpDeactivatedIsland
{
public:
	struct ActivationInfo;
	hknpCollisionCacheRange m_inactiveCaches;
	hknpCollisionCacheRange m_inactiveChildCaches;
	hkArray<hknpBodyId,hkContainerHeapAllocator> m_bodyIds;
	hkArray<hknpDeactivatedIsland::ActivationInfo,hkContainerHeapAllocator> m_activationListeners;
	hkArray<hknpBodyIdPair,hkContainerHeapAllocator> m_bodyPairsWithoutCache;
	hkHandle<unsigned short,65535,hknpIslandIdDiscriminant> m_islandId;
	hkHandle<unsigned short,65535,hknpIslandIdDiscriminant> m_nextConnectedIslandId;
	hkHandle<unsigned short,65535,hknpIslandIdDiscriminant> m_headConnectedIslandId;
	unsigned short m_garbageIndex;
	hkBool m_useExclusiveCacheRanges;
	hkBool m_isMarkedForActivation;
};
struct hknpIslandIdDiscriminant
{
};
struct hkl_ReadCheck
{
    hknpThreadSafetyCheck* m_check;
    hkl_ReadCheck(hknpThreadSafetyCheck* check) : m_check(check) { m_check->acquireReadAccess(); }
    ~hkl_ReadCheck() { m_check->releaseReadAccess(); }
};

inline const hknpBody& hkl_getBody(hknpWorld* world, hknpBodyId bodyId)
{
    hkl_ReadCheck check(&world->m_threadSafetyCheck);
    return world->m_bodyManager.m_bodies[(int)bodyId.value()];
}

void hknpDeactivationManager::markBodyForActivation(hknpBodyId bodyId)
{
    const hknpBody& body = hkl_getBody(m_world, bodyId);
    if (body.m_flags.get() & 1)
    {
        return;
    }
    if (body.m_flags.get() & 8)
    {
        hknpDeactivationState& state = m_deactivationStates[(int)body.m_motionId.value()];
        if (state.m_numDeactivationChecks != 0xff)
        {
            state.m_numDeactivationChecks = 0;
        }
        return;
    }
    hknpDeactivatedIsland* island = m_deactivatedIslands[(unsigned short)body.m_indexIntoActiveListOrDeactivatedIslandId];
    hkHandle<unsigned short,65535,hknpIslandIdDiscriminant> islandId = island->m_headConnectedIslandId;
    do
    {
        island = m_deactivatedIslands[(int)islandId.value()];
        if (!island->m_isMarkedForActivation)
        {
            island->m_isMarkedForActivation = true;
            m_islandsMarkedForActivation.pushBack(islandId);
        }
        islandId = island->m_nextConnectedIslandId;
    } while (islandId.value() != 0xffff);
}
}   // namespace ns_hknpDeactivationManager_markBodyForActivation
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141755c00  Havok/physics/physics/dynamics/simulation/deactivation/hknpDeactivationManager.cpp:694
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpDeactivationManager_forceIslandOfBodyToDeactivate {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?forceIslandOfBodyToDeactivate@hknpDeactivationManager@@QEAAXUhknpBodyId@@@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Physics/hknpPhysics.h -Gd -TP
// source: Havok/Physics/Physics/Dynamics/Simulation/Deactivation/hknpDeactivationManager.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
template<class T0> struct hkBitFieldStorage;
template<class T0> class hkBitFieldBase;
template<class T0> class hkBlockStream;
template<class T0> struct hkSignal1;
template<class T0, class T1, int V2> class hkPtrAndInt;
template<class T0, class T1> struct hkSignal2;
template<class T0, class T1, class T2> struct hkSignal3;
template<class T0> class hknpGrid;
template<class T0, class T1, int V2, class T3> struct hkFreeListArray;
template<class T0> struct hkFreeListArrayElement;
struct _LIST_ENTRY;
struct _RTL_CRITICAL_SECTION;
struct _RTL_CRITICAL_SECTION_DEBUG;
struct hkAabb16;
class hkBitField;
namespace hkBlockStreamBase {
	struct Block;
}
namespace hkBlockStreamBase {
	class LinkedRange;
}
namespace hkBlockStreamBase {
	class Range;
}
namespace hkBlockStreamBase {
	class Stream;
}
namespace hkBlockStreamBase {
	class Writer;
}
class hkBlockStreamCommandWriter;
class hkCommand;
class hkCriticalSection;
class hkIntSpaceUtil;
class hkLocalFrame;
class hkPrimaryCommandDispatcher;
class hkRefCountedProperties;
class hkSecondaryCommandDispatcher;
struct hkSignal;
struct hkSignal0;
struct hkSlot;
class hkTask;
struct hkTaskGraph;
class hkThreadLocalBlockStreamAllocator;
class hknpAction;
class hknpActionManager;
class hknpActivationListener;
class hknpBody;
struct hknpBodyCinfo;
struct hknpBodyId;
struct hknpBodyIdBaseDiscriminant;
struct hknpBodyIdPair;
class hknpBodyManager;
class hknpBodyQuality;
struct hknpBodyQualityId;
struct hknpBodyQualityIdBaseDiscriminant;
class hknpBodyQualityLibrary;
class hknpBroadPhase;
class hknpBroadPhaseConfig;
struct hknpClosestPointsQuery;
struct hknpCollisionCache;
class hknpCollisionCacheManager;
class hknpCollisionCacheRange;
class hknpCollisionCacheStream;
struct hknpCollisionCacheType;
class hknpCollisionDetector;
struct hknpCollisionDispatchType;
class hknpCollisionDispatcher;
class hknpCollisionFilter;
struct hknpCollisionFlags;
class hknpCollisionQueryCollector;
struct hknpCollisionQueryContext;
class hknpCollisionQueryDispatcherBase;
class hknpCommandGrid;
class hknpConstraint;
class hknpConstraintAtomSolver;
class hknpConstraintCinfo;
class hknpConstraintManager;
class hknpConstraintSolver;
class hknpContactConstraintSolver;
struct hknpContactSolverType;
class hknpCsAtomJacGrid;
class hknpCsAtomJacRange;
class hknpCsContactJacGrid;
struct hknpCsContactJacInjector;
class hknpCsContactJacRange;
class hknpCsContactJacWriter;
class hknpCsJacAndTempsRange;
class hknpCsJacRange;
class hknpDeactivatedIsland;
class hknpDeactivationManager;
struct hknpDeactivationState;
class hknpDeactivationStepInfo;
struct hknpDeactivationThreadData;
class hknpEventDispatcher;
struct hknpIdxRange;
struct hknpImmediateConstraintIdDiscriminant;
class hknpInplaceTriangleShape;
class hknpInternalCommandProcessor;
struct hknpIslandIdDiscriminant;
class hknpMaterial;
struct hknpMaterialId;
struct hknpMaterialIdBaseDiscriminant;
class hknpMaterialLibrary;
class hknpModifier;
class hknpModifierManager;
class hknpMotion;
struct hknpMotionCinfo;
struct hknpMotionId;
struct hknpMotionIdBaseDiscriminant;
class hknpMotionManager;
class hknpMotionProperties;
struct hknpMotionPropertiesId;
struct hknpMotionPropertiesIdBaseDiscriminant;
class hknpMotionPropertiesLibrary;
class hknpNullShapeTagCodec;
class hknpPostCollideTask;
class hknpPostSolveTask;
struct hknpQueryFilterData;
class hknpShape;
struct hknpShapeCastQuery;
class hknpShapeManager;
struct hknpShapeQueryInfo;
class hknpShapeSignals;
class hknpShapeTagCodec;
class hknpSimulation;
class hknpSimulationContext;
class hknpSimulationThreadContext;
class hknpSolverData;
struct hknpSolverIdDiscriminant;
class hknpSolverStepInfo;
class hknpSolverSumVelocity;
class hknpSolverVelocity;
class hknpSpaceSplitter;
struct hknpSpaceSplitterData;
class hknpSurfaceVelocity;
class hknpThreadSafetyCheck;
class hknpTriangleShape;
class hknpWeldingModifier;
class hknpWorld;
struct hknpWorldCinfo;
struct hknpWorldSignals;
struct hkpConstraintAtom;
class hkpConstraintData;
struct hkpConstraintRuntime;
class hknpDeactivationManager
{
public:
	void forceIslandOfBodyToDeactivate(hknpBodyId bodyId);
	hknpWorld* m_world;
	hkArray<hknpDeactivationState,hkContainerHeapAllocator> m_deactivationStates;
	hkArray<hknpDeactivatedIsland *,hkContainerHeapAllocator> m_deactivatedIslands;
	hkArray<hkHandle<unsigned short,65535,hknpIslandIdDiscriminant>,hkContainerHeapAllocator> m_freeIslandIds;
	hkPointerMap<unsigned __int64,int,hkContainerHeapAllocator> m_bodyLinks;
	hkArray<hknpBodyId,hkContainerHeapAllocator> m_bodiesMarkedForDeactivation;
	hkArray<hkHandle<unsigned short,65535,hknpIslandIdDiscriminant>,hkContainerHeapAllocator> m_islandsMarkedForActivation;
	hkArray<hknpDeactivatedIsland *,hkContainerHeapAllocator> m_newlyDeactivatedIslands;
	hkArray<hkHandle<unsigned short,65535,hknpIslandIdDiscriminant>,hkContainerHeapAllocator> m_inactiveIslands;
	int m_totalGarbage;
	int m_garbageIterator;
	int m_garbageIteratorEnd;
	int m_largeIslandSize;
	hkArray<hknpBodyId,hkContainerHeapAllocator> m_newActivatedBodyIds;
	hkArray<hknpBodyIdPair,hkContainerHeapAllocator> m_activatedBodyPairsWithoutCache;
	hkArray<hknpCollisionCacheRange,hkContainerHeapAllocator> m_newActivatedCacheRanges;
};
template<> struct hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> >
{
	hkArray<unsigned int,hkContainerHeapAllocator> m_words;
	int m_numBits;
};
template<> class hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > >
{
public:
	hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > m_storage;
};
class hkBitField : public hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > >
{
public:
};
namespace hkBlockStreamBase {
	class Stream
	{
	public:
		hkBlockStreamAllocator* m_allocator;
		int m_numTotalElements;
		hkBlockStreamBase::Stream* m_blockStreamPpu;
		hkBool m_partiallyFreed;
		hkBool m_zeroNewBlocks;
		hkBool m_isLocked;
		hkBool m_spuWronglySentConsumedBlockStreamBack;
		hkInplaceArrayAligned16<hkBlockStreamBase::Block *,24,hkContainerHeapAllocator> m_blocks;
	};
}
template<> class hkBlockStream<char> : public hkBlockStreamBase::Stream
{
public:
};
class hkIntSpaceUtil
{
public:
	hkVector4f m_bitOffsetLow;
	hkVector4f m_bitOffsetHigh;
	hkVector4f m_bitScale;
	hkVector4f m_bitScaleInv;
	hkAabb m_aabb;
};
struct hknpBodyId : public hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>
{
	hknpBodyId() {}
	explicit hknpBodyId(int value) : hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>(value) {}
	hknpBodyId(const hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>& handle) : hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>(handle) {}
};
class hknpBodyManager
{
public:
	struct PropertyBuffer;
	struct ScheduledBodyChange;
	enum ScheduledBodyFlagsEnum {};
	hknpWorld* m_world;
	hknpMotionManager* m_motionManager;
	hkArray<hknpBody,hkContainerHeapAllocator> m_bodies;
	hkBool m_bodyBufferIsUserOwned;
	hknpBodyId m_firstFreeBodyId;
	hkArray<hkAabb16,hkContainerHeapAllocator> m_previousAabbs;
	hkArray<hkStringPtr,hkContainerHeapAllocator> m_bodyNames;
	hkMap<unsigned short,hknpBodyManager::PropertyBuffer *,hkMapOperations<unsigned short>,hkContainerHeapAllocator> m_propertyMap;
	unsigned int m_numAllocatedBodies;
	unsigned int m_numMarkedBodies;
	unsigned int m_peakBodyIndex;
	hkArray<hknpBodyId,hkContainerHeapAllocator> m_activeBodyIds;
	hkArray<unsigned char,hkContainerHeapAllocator> m_bodyIdToCellIndexMap;
	hkArray<hknpBodyManager::ScheduledBodyChange,hkContainerHeapAllocator> m_scheduledBodyChanges;
	hkArray<unsigned int,hkContainerHeapAllocator> m_scheduledBodyChangeIndices;
	hkArray<hknpBodyId,hkContainerHeapAllocator> m_bodiesToAddAsActive;
	hkArray<hknpBodyId,hkContainerHeapAllocator> m_bodiesToAddAsInactive;
};
class hknpConstraintManager
{
public:
	hknpWorld* m_world;
	hknpConstraint* m_constraintBuffer;
	unsigned int m_capacity;
	hkBool m_constraintBufferIsUserOwned;
	hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> m_firstDestroyedConstraintId;
	hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> m_firstFreeConstraintId;
	unsigned int m_numAllocatedConstraints;
	unsigned int m_numDestroyedConstraints;
	hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> m_peakConstraintId;
};
struct hknpContactSolverType
{
	enum Enum {};
};
struct hknpMotionId : public hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>
{
	hknpMotionId() {}
	explicit hknpMotionId(int value) : hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>(value) {}
	hknpMotionId(const hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>& handle) : hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>(handle) {}
};
class hknpMotionManager
{
public:
	struct CellData;
	hknpBodyManager* m_bodyManager;
	hkArray<hknpMotion,hkContainerHeapAllocator> m_motions;
	hkBool m_motionBufferIsUserOwned;
	hknpMotionId m_firstFreeMotionId;
	hknpMotionId m_firstMarkedMotionId;
	unsigned int m_numAllocatedMotions;
	unsigned int m_numMarkedMotions;
	unsigned int m_peakMotionIndex;
	hkArray<hknpMotionManager::CellData,hkContainerHeapAllocator> m_activeMotionGrid;
	hkBool m_isLocked;
};
class hknpShapeManager
{
public:
	struct MutableShapeInfo;
	hkArray<hknpShapeManager::MutableShapeInfo *,hkContainerHeapAllocator> m_mutableShapeInfos;
	hkArray<hknpShapeManager::MutableShapeInfo *,hkContainerHeapAllocator> m_freeMutableShapeInfos;
	hkBool m_isAnyShapeMutated;
};
struct _RTL_CRITICAL_SECTION
{
	_RTL_CRITICAL_SECTION_DEBUG* DebugInfo;
	long LockCount;
	long RecursionCount;
	void* OwningThread;
	void* LockSemaphore;
	unsigned __int64 SpinCount;
};
class hkCriticalSection
{
public:
	_RTL_CRITICAL_SECTION m_section;
};
class hknpThreadSafetyCheck
{
public:
	struct State;
	struct State
	{
		unsigned int m_numReaders : 5;
		unsigned int m_numWriters : 3;
		unsigned int m_writerThreadId : 24;
	};
	void acquireReadAccess();
	void releaseReadAccess();
	hknpThreadSafetyCheck::State m_state;
	hkCriticalSection m_criticalSection;
	hkBool m_enabled;
};
struct hknpWorldCinfo
{
	enum LeavingBroadPhaseBehavior {};
	enum SimulationType {};
	int m_bodyBufferCapacity;
	hknpBody* m_userBodyBuffer;
	int m_motionBufferCapacity;
	hknpMotion* m_userMotionBuffer;
	int m_constraintBufferCapacity;
	hknpConstraint* m_userConstraintBuffer;
	hkBlockStreamAllocator* m_persistentStreamAllocator;
	hkRefPtr<hknpMaterialLibrary> m_materialLibrary;
	hkRefPtr<hknpMotionPropertiesLibrary> m_motionPropertiesLibrary;
	hkRefPtr<hknpBodyQualityLibrary> m_qualityLibrary;
	hkEnum<hknpWorldCinfo::SimulationType,unsigned char> m_simulationType;
	int m_numSplitterCells;
	hkVector4f m_gravity;
	hkBool m_enableContactCaching;
	hkBool m_mergeEventsBeforeDispatch;
	hkEnum<hknpWorldCinfo::LeavingBroadPhaseBehavior,unsigned char> m_leavingBroadPhaseBehavior;
	hkAabb m_broadPhaseAabb;
	hkRefPtr<hknpBroadPhaseConfig> m_broadPhaseConfig;
	hkRefPtr<hknpCollisionFilter> m_collisionFilter;
	hkRefPtr<hknpShapeTagCodec> m_shapeTagCodec;
	float m_collisionTolerance;
	float m_relativeCollisionAccuracy;
	hkBool m_enableWeldingForDefaultObjects;
	hkBool m_enableWeldingForCriticalObjects;
	float m_solverTau;
	float m_solverDamp;
	int m_solverIterations;
	int m_solverMicrosteps;
	float m_defaultSolverTimestep;
	float m_maxApproachSpeedForHighQualitySolver;
	hkBool m_enableDeactivation;
	hkBool m_deleteCachesOnDeactivation;
	int m_largeIslandSize;
	hkBool m_enableSolverDynamicScheduling;
	hknpContactSolverType::Enum m_contactSolverType;
	float m_unitScale;
	hkBool m_applyUnitScaleToStaticConstants;
};
template<> class hkPtrAndInt<hkSlot,unsigned int,3>
{
public:
	unsigned __int64 m_ptrAndInt;
};
struct hkSlot
{
	virtual ~hkSlot();
	hkPtrAndInt<hkSlot,unsigned int,3> m_next;
	void* m_object;
};
struct hkSignal
{
	hkPtrAndInt<hkSlot,unsigned int,3> m_slots;
};
template<> struct hkSignal1<hknpWorld *> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> > : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hkVector4f const &> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpBodyId> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpBodyManager *> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpConstraint *> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpConstraintManager *> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpMotionId> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpMotionManager *> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpSolverData *> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpStepInput const &> : public hkSignal
{
};
template<> struct hkSignal3<hknpWorld *,hknpBodyCinfo const *,hknpBodyId> : public hkSignal
{
};
template<> struct hkSignal3<hknpWorld *,hknpBodyId,bool> : public hkSignal
{
};
template<> struct hkSignal3<hknpWorld *,hknpBodyId,hkRefPtr<hknpShape const > &> : public hkSignal
{
};
template<> struct hkSignal3<hknpWorld *,hknpBodyId,hknpBodyId> : public hkSignal
{
};
template<> struct hkSignal3<hknpWorld *,hknpBodyId,hknpMotionId> : public hkSignal
{
};
template<> struct hkSignal3<hknpWorld *,hknpConstraintCinfo const *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> > : public hkSignal
{
};
template<> struct hkSignal3<hknpWorld *,hknpMotionCinfo const *,hknpMotionId> : public hkSignal
{
};
struct hknpWorldSignals
{
	struct BodyAddedSignal;
	struct BodyAttachToCompoundSignal;
	struct BodyBufferChangedSignal;
	struct BodyBufferFullSignal;
	struct BodyChangedSignal;
	struct BodyCreatedSignal;
	struct BodyDestroyedSignal;
	struct BodyDetachToCompoundSignal;
	struct BodyRemovedSignal;
	struct BodyShapeSetSignal;
	struct BodySwitchStaticDynamicSignal;
	struct ConstraintBufferChangedSignal;
	struct ConstraintBufferFullSignal;
	struct ConstraintCreatedSignal;
	struct ConstraintDestroyedSignal;
	struct ConstraintDisabledSignal;
	struct ConstraintEnabledSignal;
	struct ImmediateConstraintAddedSignal;
	struct MotionBufferChangedSignal;
	struct MotionBufferFullSignal;
	struct MotionCreatedSignal;
	struct MotionDestroyedSignal;
	struct PostCollideSignal;
	struct PostSolveSignal;
	struct PreCollideSignal;
	struct PreSolveSignal;
	struct StaticBodyMovedSignal;
	struct WorldDestroyedSignal;
	struct WorldShiftedSignal;
	struct WorldDestroyedSignal : public hkSignal1<hknpWorld *>
	{
	};
	struct WorldShiftedSignal : public hkSignal2<hknpWorld *,hkVector4f const &>
	{
	};
	struct BodyBufferFullSignal : public hkSignal2<hknpWorld *,hknpBodyManager *>
	{
	};
	struct BodyBufferChangedSignal : public hkSignal2<hknpWorld *,hknpBodyManager *>
	{
	};
	struct BodyCreatedSignal : public hkSignal3<hknpWorld *,hknpBodyCinfo const *,hknpBodyId>
	{
	};
	struct BodyAddedSignal : public hkSignal2<hknpWorld *,hknpBodyId>
	{
	};
	struct BodyRemovedSignal : public hkSignal2<hknpWorld *,hknpBodyId>
	{
	};
	struct BodyDestroyedSignal : public hkSignal2<hknpWorld *,hknpBodyId>
	{
	};
	struct MotionBufferFullSignal : public hkSignal2<hknpWorld *,hknpMotionManager *>
	{
	};
	struct MotionBufferChangedSignal : public hkSignal2<hknpWorld *,hknpMotionManager *>
	{
	};
	struct MotionCreatedSignal : public hkSignal3<hknpWorld *,hknpMotionCinfo const *,hknpMotionId>
	{
	};
	struct MotionDestroyedSignal : public hkSignal2<hknpWorld *,hknpMotionId>
	{
	};
	struct StaticBodyMovedSignal : public hkSignal2<hknpWorld *,hknpBodyId>
	{
	};
	struct BodySwitchStaticDynamicSignal : public hkSignal3<hknpWorld *,hknpBodyId,bool>
	{
	};
	struct BodyAttachToCompoundSignal : public hkSignal3<hknpWorld *,hknpBodyId,hknpBodyId>
	{
	};
	struct BodyDetachToCompoundSignal : public hkSignal3<hknpWorld *,hknpBodyId,hknpMotionId>
	{
	};
	struct BodyShapeSetSignal : public hkSignal3<hknpWorld *,hknpBodyId,hkRefPtr<hknpShape const > &>
	{
	};
	struct BodyChangedSignal : public hkSignal2<hknpWorld *,hknpBodyId>
	{
	};
	struct ConstraintBufferFullSignal : public hkSignal2<hknpWorld *,hknpConstraintManager *>
	{
	};
	struct ConstraintBufferChangedSignal : public hkSignal2<hknpWorld *,hknpConstraintManager *>
	{
	};
	struct ConstraintCreatedSignal : public hkSignal3<hknpWorld *,hknpConstraintCinfo const *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >
	{
	};
	struct ConstraintDestroyedSignal : public hkSignal2<hknpWorld *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >
	{
	};
	struct ConstraintEnabledSignal : public hkSignal2<hknpWorld *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >
	{
	};
	struct ConstraintDisabledSignal : public hkSignal2<hknpWorld *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >
	{
	};
	struct ImmediateConstraintAddedSignal : public hkSignal2<hknpWorld *,hknpConstraint *>
	{
	};
	struct PreCollideSignal : public hkSignal2<hknpWorld *,hknpStepInput const &>
	{
	};
	struct PostCollideSignal : public hkSignal2<hknpWorld *,hknpSolverData *>
	{
	};
	struct PreSolveSignal : public hkSignal2<hknpWorld *,hknpSolverData *>
	{
	};
	struct PostSolveSignal : public hkSignal1<hknpWorld *>
	{
	};
	hknpWorldSignals::WorldDestroyedSignal m_worldDestroyed;
	hknpWorldSignals::WorldShiftedSignal m_worldShifted;
	hknpWorldSignals::BodyBufferFullSignal m_bodyBufferFull;
	hknpWorldSignals::BodyBufferChangedSignal m_bodyBufferChanged;
	hknpWorldSignals::BodyCreatedSignal m_bodyCreated;
	hknpWorldSignals::BodyAddedSignal m_bodyAdded;
	hknpWorldSignals::BodyRemovedSignal m_bodyRemoved;
	hknpWorldSignals::BodyDestroyedSignal m_bodyDestroyed;
	hknpWorldSignals::MotionBufferFullSignal m_motionBufferFull;
	hknpWorldSignals::MotionBufferChangedSignal m_motionBufferChanged;
	hknpWorldSignals::MotionCreatedSignal m_motionCreated;
	hknpWorldSignals::MotionDestroyedSignal m_motionDestroyed;
	hknpWorldSignals::StaticBodyMovedSignal m_staticBodyMoved;
	hknpWorldSignals::BodySwitchStaticDynamicSignal m_bodySwitchStaticDynamic;
	hknpWorldSignals::BodyAttachToCompoundSignal m_bodyAttached;
	hknpWorldSignals::BodyDetachToCompoundSignal m_bodyDetached;
	hknpWorldSignals::BodyShapeSetSignal m_bodyShapeChanged;
	hknpWorldSignals::BodyChangedSignal m_bodyChanged;
	hknpWorldSignals::ConstraintBufferFullSignal m_constraintBufferFull;
	hknpWorldSignals::ConstraintBufferChangedSignal m_constraintBufferChanged;
	hknpWorldSignals::ConstraintCreatedSignal m_constraintCreated;
	hknpWorldSignals::ConstraintDestroyedSignal m_constraintDestroyed;
	hknpWorldSignals::ConstraintEnabledSignal m_constraintEnabled;
	hknpWorldSignals::ConstraintDisabledSignal m_constraintDisabled;
	hknpWorldSignals::ImmediateConstraintAddedSignal m_immediateConstraintAdded;
	hknpWorldSignals::PreCollideSignal m_preCollide;
	hknpWorldSignals::PostCollideSignal m_postCollide;
	hknpWorldSignals::PreSolveSignal m_preSolve;
	hknpWorldSignals::PostSolveSignal m_postSolve;
};
class hknpWorld : public hkReferencedObject
{
public:
	enum SimulationStage {};
	hknpBodyManager m_bodyManager;
	hknpMotionManager m_motionManager;
	hknpConstraintManager m_constraintManager;
	hknpModifierManager* m_modifierManager;
	hkRefPtr<hkBlockStreamAllocator> m_persistentStreamAllocator;
	hkBlockStreamAllocator* m_stepLocalStreamAllocator;
	hknpSimulation* m_simulation;
	hknpSpaceSplitter* m_spaceSplitter;
	hknpBroadPhase* m_broadPhase;
	hkIntSpaceUtil m_intSpaceUtil;
	hkSimdFloat32 m_collisionTolerance;
	hknpCollisionCacheManager* m_collisionCacheManager;
	hknpCollisionDispatcher* m_collisionDispatcher;
	hknpCollisionQueryDispatcherBase* m_collisionQueryDispatcher;
	hkBool m_contactCachingEnabled;
	hkBlockStream<char> m_lastFrameContactData;
	hknpContactSolverType::Enum m_contactSolverType;
	hknpContactConstraintSolver* m_contactSolver;
	hknpConstraintAtomSolver* m_constraintAtomSolver;
	hknpSolverInfo m_solverInfo;
	hkBool m_enableSolverDynamicScheduling;
	hkArray<hknpSolverVelocity,hkContainerHeapAllocator> m_solverVelocities;
	hkArray<hknpSolverSumVelocity,hkContainerHeapAllocator> m_solverSumVelocities;
	hkBool m_deactivationEnabled;
	hknpDeactivationManager* m_deactivationManager;
	hkBool m_deleteCachesOnDeactivation;
	hknpWorldSignals m_signals;
	hkPrimaryCommandDispatcher* m_commandDispatcher;
	hkRefPtr<hkSecondaryCommandDispatcher> m_traceDispatcher;
	unsigned __int64 m_userData;
	hkVector4f m_gravity;
	hkRefPtr<hkReferencedObject> m_defaultModifierSet;
	hkRefPtr<hknpMaterialLibrary> m_materialLibrary;
	hkRefPtr<hknpMotionPropertiesLibrary> m_motionPropertiesLibrary;
	hkRefPtr<hknpBodyQualityLibrary> m_qualityLibrary;
	hkBitField m_dirtyMaterials;
	hkBitField m_dirtyQualities;
	hknpShapeManager m_shapeManager;
	hkRefPtr<hknpShapeTagCodec> m_shapeTagCodec;
	hknpNullShapeTagCodec* m_nullShapeTagCodec;
	hkRefPtr<hknpEventDispatcher> m_eventDispatcher;
	hkRefPtr<hknpInternalCommandProcessor> m_internalPhysicsCommandDispatcher;
	hkBool m_consistencyChecksEnabled;
	hknpPostCollideTask* m_postCollideTask;
	hknpPostSolveTask* m_postSolveTask;
	hkEnum<hknpWorld::SimulationStage,unsigned int> m_simulationStage;
	hknpSimulationContext* m_simulationContext;
	hknpActionManager* m_actionManager;
	hkEnum<hknpWorldCinfo::SimulationType,unsigned char> m_simulationType;
	hkBool m_mergeEventsBeforeDispatch;
	hkEnum<hknpWorldCinfo::LeavingBroadPhaseBehavior,unsigned char> m_leavingBroadPhaseBehavior;
	hknpThreadSafetyCheck m_threadSafetyCheck;
};
struct hkAabb16
{
	unsigned short m_min[3];
	unsigned short m_key;
	unsigned short m_max[3];
	unsigned short m_key1;
};
struct hknpBodyQualityId : public hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>
{
	hknpBodyQualityId() {}
	explicit hknpBodyQualityId(int value) : hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>(value) {}
	hknpBodyQualityId(const hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>& handle) : hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>(handle) {}
};
struct hknpCollisionFlags : public hkFlags<void,int>
{
};
struct hknpMaterialId : public hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>
{
	hknpMaterialId() {}
	explicit hknpMaterialId(int value) : hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>(value) {}
	hknpMaterialId(const hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>& handle) : hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>(handle) {}
};
class hknpBody
{
public:
	enum SpuFlagsEnum {};
	hkTransformf m_transform;
	hknpCollisionFlags m_flags;
	unsigned int m_collisionFilterInfo;
	const hknpShape* m_shape;
	hkAabb16 m_aabb;
	hknpBodyId m_id;
	hknpBodyId m_nextAttachedBodyId;
	hknpMotionId m_motionId;
	unsigned int m_broadPhaseId;
	hknpMaterialId m_materialId;
	hknpBodyQualityId m_qualityId;
	unsigned char m_timAngle;
	unsigned short m_maxTimDistance;
	unsigned short m_maxContactDistance;
	unsigned int m_indexIntoActiveListOrDeactivatedIslandId;
	hkHalf m_radiusOfComCenteredBoundingSphere;
	hkFlags<hknpBody::SpuFlagsEnum,unsigned char> m_spuFlags;
	unsigned char m_shapeSizeDiv16;
	hkPackedUnitVector<4> m_motionToBodyRotation;
	unsigned __int64 m_userData;
};
struct hknpBodyIdBaseDiscriminant
{
};
struct hknpMotionPropertiesId : public hkHandle<unsigned short,65535,hknpMotionPropertiesIdBaseDiscriminant>
{
	hknpMotionPropertiesId() {}
	explicit hknpMotionPropertiesId(int value) : hkHandle<unsigned short,65535,hknpMotionPropertiesIdBaseDiscriminant>(value) {}
	hknpMotionPropertiesId(const hkHandle<unsigned short,65535,hknpMotionPropertiesIdBaseDiscriminant>& handle) : hkHandle<unsigned short,65535,hknpMotionPropertiesIdBaseDiscriminant>(handle) {}
};
struct hknpMotionIdBaseDiscriminant
{
};
class hkpConstraintData : public hkReferencedObject
{
public:
	enum ConstraintType {};
	unsigned __int64 m_userData;
};
class hknpConstraint
{
public:
	enum FlagsEnum {};
	hknpBodyId m_bodyIdA;
	hknpBodyId m_bodyIdB;
	hkRefPtr<hkpConstraintData> m_data;
	hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> m_id;
	hkHandle<unsigned short,65535,hknpImmediateConstraintIdDiscriminant> m_immediateId;
	hkFlags<hknpConstraint::FlagsEnum,unsigned char> m_flags;
	hkEnum<hkpConstraintData::ConstraintType,unsigned char> m_type;
	const hkpConstraintAtom* m_atoms;
	unsigned short m_sizeOfAtoms;
	unsigned short m_sizeOfSchemas;
	unsigned char m_numSolverResults;
	unsigned char m_numSolverElemTemps;
	unsigned short m_runtimeSize;
	hkpConstraintRuntime* m_runtime;
	unsigned __int64 m_userData;
};
namespace hkBlockStreamBase {
	class Range
	{
	public:
		hkBlockStreamBase::Block* m_startBlock;
		unsigned short m_startByteLocation;
		unsigned short m_startBlockNumElements;
		int m_numElements;
	};
}
struct hknpBodyCinfo
{
	const hknpShape* m_shape;
	hknpBodyId m_reservedBodyId;
	hknpMotionId m_motionId;
	hknpBodyQualityId m_qualityId;
	hknpMaterialId m_materialId;
	unsigned int m_collisionFilterInfo;
	hknpCollisionFlags m_flags;
	float m_collisionLookAheadDistance;
	hkStringPtr m_name;
	unsigned __int64 m_userData;
	hkVector4f m_position;
	hkQuaternionf m_orientation;
	hkFlags<hknpBody::SpuFlagsEnum,unsigned char> m_spuFlags;
	hkRefPtr<hkLocalFrame> m_localFrame;
};
struct hknpMotionCinfo
{
	hknpMotionPropertiesId m_motionPropertiesId;
	hkBool m_enableDeactivation;
	float m_inverseMass;
	float m_massFactor;
	float m_maxLinearAccelerationDistancePerStep;
	float m_maxRotationToPreventTunneling;
	hkVector4f m_inverseInertiaLocal;
	hkVector4f m_centerOfMassWorld;
	hkQuaternionf m_orientation;
	hkVector4f m_linearVelocity;
	hkVector4f m_angularVelocity;
};
struct hknpCollisionDispatchType
{
	enum Enum {};
};
class hknpShape : public hkReferencedObject
{
public:
	enum FlagsEnum {};
	hkFlags<hknpShape::FlagsEnum,unsigned short> m_flags;
	unsigned char m_numShapeKeyBits;
	hkEnum<hknpCollisionDispatchType::Enum,unsigned char> m_dispatchType;
	float m_convexRadius;
	unsigned __int64 m_userData;
	hkRefCountedProperties* m_properties;
	unsigned char pad_0028[0x8];
};
class hknpConstraintCinfo
{
public:
	hkRefPtr<hkpConstraintData> m_constraintData;
	hknpBodyId m_bodyA;
	hknpBodyId m_bodyB;
	hkFlags<hknpConstraint::FlagsEnum,unsigned char> m_flags;
};
namespace hkBlockStreamBase {
	class Writer
	{
	public:
		hkBlockStreamBase::Stream* m_blockStream;
		hkBlockStreamBase::Block* m_currentBlock;
		int m_currentByteLocation;
		int m_currentBlockNumElems;
		hkThreadLocalBlockStreamAllocator* m_tlAllocator;
		hkBool m_finalized;
		int m_accessSize;
	};
}
template<> class hkBlockStream<unsigned char> : public hkBlockStreamBase::Stream
{
public:
	class Writer;
	class Writer : public hkBlockStreamBase::Writer
	{
	public:
	};
};
namespace hkBlockStreamBase {
	class LinkedRange : public hkBlockStreamBase::Range
	{
	public:
		hkBlockStreamBase::LinkedRange* m_next;
		unsigned char pad_0018[0x8];
	};
}
class hknpCsJacRange : public hkBlockStreamBase::LinkedRange
{
public:
	unsigned char m_solverId;
	unsigned char pad_0021[0xf];
};
class hknpCsJacAndTempsRange : public hknpCsJacRange
{
public:
	hkBlockStreamBase::Range m_tempsRange;
};
class hknpCsAtomJacRange : public hknpCsJacAndTempsRange
{
public:
};
template<> class hknpGrid<hknpCsAtomJacRange>
{
public:
	hkArray<hknpCsAtomJacRange,hkContainerHeapAllocator> m_entries;
};
class hknpCsAtomJacGrid : public hknpGrid<hknpCsAtomJacRange>
{
public:
};
class hknpCsContactJacWriter : public hkBlockStream<unsigned char>::Writer
{
public:
	struct SolveStateInfo;
	struct SolveStateInfo
	{
		int totalBytes;
		int maxNumPoints;
	};
	hknpCsContactJacWriter::SolveStateInfo m_solveStateInfo;
};
class hknpCsContactJacRange : public hknpCsJacAndTempsRange
{
public:
	hknpCsContactJacWriter::SolveStateInfo m_solveStateInfo;
	unsigned char pad_0048[0x8];
};
template<> class hknpGrid<hknpCsContactJacRange>
{
public:
	hkArray<hknpCsContactJacRange,hkContainerHeapAllocator> m_entries;
};
class hknpCsContactJacGrid : public hknpGrid<hknpCsContactJacRange>
{
public:
};
class hknpSolverData : public hkBaseObject
{
public:
	struct ThreadData;
	unsigned char pad_0008[0x8];
	hknpCsContactJacGrid m_jacMovingGrid;
	hknpCsContactJacGrid m_jacFixedGrid;
	hknpCsAtomJacGrid m_jacConstraintsGrid;
	hkBlockStream<unsigned char> m_contactSolverTempsStream;
	hkArray<hknpSolverData::ThreadData,hkContainerHeapAllocator> m_threadData;
	hknpSimulationContext* m_simulationContext;
	unsigned char pad_0158[0x8];
};
struct hkl_ReadCheck
{
    hknpThreadSafetyCheck* m_check;
    hkl_ReadCheck(hknpThreadSafetyCheck* check) : m_check(check) { m_check->acquireReadAccess(); }
    ~hkl_ReadCheck() { m_check->releaseReadAccess(); }
};

inline const hknpBody& hkl_getBody(hknpWorld* world, hknpBodyId bodyId)
{
    hkl_ReadCheck check(&world->m_threadSafetyCheck);
    return world->m_bodyManager.m_bodies[(int)bodyId.value()];
}

void hknpDeactivationManager::forceIslandOfBodyToDeactivate(hknpBodyId bodyId)
{
    const hknpBody& body = hkl_getBody(m_world, bodyId);
    if (body.m_flags.get() & 8)
    {
        m_bodiesMarkedForDeactivation.pushBack(bodyId);
    }
}
}   // namespace ns_hknpDeactivationManager_forceIslandOfBodyToDeactivate
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141755cb0  Havok/physics/physics/dynamics/simulation/deactivation/hknpDeactivationManager.cpp:1143
namespace ns_hknpDeactivationManager_removeInvalidBodiesScheduledForDeactivation {

typedef hkHandle<unsigned int, 0x7fffffff, hknpConstraintIdDiscriminant> hknpConstraintId;

namespace hknpModifier
{
    struct ConstraintSolverCallbackInput
    {
        hknpConstraintId m_constraintId;   // 0x00
        uint16_t m_immediateId;    // 0x04
    };
}

struct _RTL_CRITICAL_SECTION_DEBUG;
struct _RTL_CRITICAL_SECTION
{
    _RTL_CRITICAL_SECTION_DEBUG* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned long long SpinCount;
};

class hkCriticalSection
{
public:
    _RTL_CRITICAL_SECTION m_section;
};

struct hknpThreadSafetyCheck
{
    struct State
    {
        unsigned int m_numReaders : 5;
        unsigned int m_numWriters : 3;
        unsigned int m_writerThreadId : 24;
    };
    State m_state;
    hkCriticalSection m_criticalSection;
    hkBool m_enabled;

    void acquireReadAccess();
    void releaseReadAccess();
    void acquireWriteAccess();
    void releaseWriteAccess();

    template <int MODE>
    struct Accessor {
        hknpThreadSafetyCheck& m_owner;
        explicit Accessor(hknpThreadSafetyCheck& owner) : m_owner(owner) { if (MODE) m_owner.acquireWriteAccess(); else m_owner.acquireReadAccess(); }
        ~Accessor() { if (MODE) m_owner.releaseWriteAccess(); else m_owner.releaseReadAccess(); }
    };
};

class hkpConstraintData;
class hkpConstraintAtom;
struct hknpConstraint
{
    unsigned int m_bodyIdA;
    unsigned int m_bodyIdB;
    hkpConstraintData* m_data;
    hknpConstraintId m_id;
    unsigned short m_immediateId;
    unsigned char m_flags;
    unsigned char m_type;
    const hkpConstraintAtom* m_atoms;
    unsigned short m_sizeOfAtoms;
    unsigned short m_sizeOfSchemas;
    unsigned char m_numSolverResults;
    unsigned char m_numSolverElemTemps;
    unsigned short m_runtimeSize;
    void* m_runtime;
    unsigned long long m_userData;
};

class hkBlockStreamAllocator;
class hkCommand;

class hkBlockStreamBase
{
public:
    class Block;
    class Range
    {
    public:
        Block* m_startBlock;
        unsigned short m_startByteLocation;
        unsigned short m_startBlockNumElements;
        int m_numElements;
    };
    class Stream
    {
    public:
        hkBlockStreamAllocator* m_allocator;
        int m_numTotalElements;
        Stream* m_blockStreamPpu;
        hkBool m_partiallyFreed;
        hkBool m_zeroNewBlocks;
        hkBool m_isLocked;
        hkBool m_spuWronglySentConsumedBlockStreamBack;
        hkInplaceArrayAligned16<Block*, 24, hkContainerHeapAllocator> m_blocks;
    };
};

template <class T> class hkBlockStream : public hkBlockStreamBase::Stream {};

struct hknpWorldSignals {
    struct WorldDestroyedSignal : hkSignal {};
    WorldDestroyedSignal m_worldDestroyed;
    struct WorldShiftedSignal : hkSignal {};
    WorldShiftedSignal m_worldShifted;
    struct BodyBufferFullSignal : hkSignal {};
    BodyBufferFullSignal m_bodyBufferFull;
    struct BodyBufferChangedSignal : hkSignal {};
    BodyBufferChangedSignal m_bodyBufferChanged;
    struct BodyCreatedSignal : hkSignal {};
    BodyCreatedSignal m_bodyCreated;
    struct BodyAddedSignal : hkSignal {};
    BodyAddedSignal m_bodyAdded;
    struct BodyRemovedSignal : hkSignal {};
    BodyRemovedSignal m_bodyRemoved;
    struct BodyDestroyedSignal : hkSignal {};
    BodyDestroyedSignal m_bodyDestroyed;
    struct MotionBufferFullSignal : hkSignal {};
    MotionBufferFullSignal m_motionBufferFull;
    struct MotionBufferChangedSignal : hkSignal {};
    MotionBufferChangedSignal m_motionBufferChanged;
    struct MotionCreatedSignal : hkSignal {};
    MotionCreatedSignal m_motionCreated;
    struct MotionDestroyedSignal : hkSignal {};
    MotionDestroyedSignal m_motionDestroyed;
    struct StaticBodyMovedSignal : hkSignal {};
    StaticBodyMovedSignal m_staticBodyMoved;
    struct BodySwitchStaticDynamicSignal : hkSignal {};
    BodySwitchStaticDynamicSignal m_bodySwitchStaticDynamic;
    struct BodyAttachToCompoundSignal : hkSignal {};
    BodyAttachToCompoundSignal m_bodyAttached;
    struct BodyDetachToCompoundSignal : hkSignal {};
    BodyDetachToCompoundSignal m_bodyDetached;
    struct BodyShapeSetSignal : hkSignal {};
    BodyShapeSetSignal m_bodyShapeChanged;
    struct BodyChangedSignal : hkSignal {};
    BodyChangedSignal m_bodyChanged;
    struct ConstraintBufferFullSignal : hkSignal {};
    ConstraintBufferFullSignal m_constraintBufferFull;
    struct ConstraintBufferChangedSignal : hkSignal {};
    ConstraintBufferChangedSignal m_constraintBufferChanged;
    struct ConstraintCreatedSignal : hkSignal {};
    ConstraintCreatedSignal m_constraintCreated;
    struct ConstraintDestroyedSignal : hkSignal {};
    ConstraintDestroyedSignal m_constraintDestroyed;
    struct ConstraintEnabledSignal : hkSignal {};
    ConstraintEnabledSignal m_constraintEnabled;
    struct ConstraintDisabledSignal : hkSignal {};
    ConstraintDisabledSignal m_constraintDisabled;
    struct ImmediateConstraintAddedSignal : hkSignal {};
    ImmediateConstraintAddedSignal m_immediateConstraintAdded;
    struct PreCollideSignal : hkSignal {};
    PreCollideSignal m_preCollide;
    struct PostCollideSignal : hkSignal {};
    PostCollideSignal m_postCollide;
    struct PreSolveSignal : hkSignal {};
    PreSolveSignal m_preSolve;
    struct PostSolveSignal : hkSignal {};
    PostSolveSignal m_postSolve;
};

struct hknpWorld;

struct hknpConstraintManager
{
    hknpWorld* m_world;
    hknpConstraint* m_constraintBuffer;
    unsigned int m_capacity;
    bool m_constraintBufferIsUserOwned;
    unsigned int m_firstDestroyedConstraintId;
    unsigned int m_firstFreeConstraintId;
    unsigned int m_numAllocatedConstraints;
    unsigned int m_numDestroyedConstraints;
    unsigned int m_peakConstraintId;
};

class hknpBody;
class hknpBodyIdBaseDiscriminant;
class hknpMotionIdBaseDiscriminant;
class hknpBodyManager;
class hknpMotionManager;

struct hknpMaterialIdBaseDiscriminant;
struct hknpBodyQualityIdBaseDiscriminant;
class hknpBody
{
public:
    __forceinline hkBool32 isValid() const { return m_flags.anyIsSet(3); }
    hkTransformf m_transform;
    hknpCollisionFlags m_flags;
    unsigned int m_collisionFilterInfo;
    const hknpShape* m_shape;
    hkAabb16 m_aabb;
    hknpBodyId m_id;
    hknpBodyId m_nextAttachedBodyId;
    hknpMotionId m_motionId;
    unsigned int m_broadPhaseId;
    hknpMaterialId m_materialId;
    hknpBodyQualityId m_qualityId;
    unsigned char m_timAngle;
    unsigned short m_maxTimDistance;
    unsigned short m_maxContactDistance;
    unsigned int m_indexIntoActiveListOrDeactivatedIslandId;
    hkHalf m_radiusOfComCenteredBoundingSphere;
    unsigned char m_spuFlags;
    unsigned char m_shapeSizeDiv16;
    hkPackedUnitVector<4> m_motionToBodyRotation;
    unsigned long long m_userData;
};


class hknpBodyManager
{
public:
    class PropertyBuffer;
    struct ScheduledBodyChange;
    __forceinline hkBool32 isBodyValid(hknpBodyId bodyId) const
    {
        return bodyId.value() < hkUint32(m_bodies.getCapacity()) && m_bodies[bodyId.value()].isValid();
    }
    hknpWorld* m_world;
    hknpMotionManager* m_motionManager;
    hkArray<hknpBody, hkContainerHeapAllocator> m_bodies;
    hkBool m_bodyBufferIsUserOwned;
    hknpBodyId m_firstFreeBodyId;
    hkArray<hkAabb16, hkContainerHeapAllocator> m_previousAabbs;
    hkArray<hkStringPtr, hkContainerHeapAllocator> m_bodyNames;
    hkMap<unsigned short, PropertyBuffer*, hkMapOperations<unsigned short>, hkContainerHeapAllocator> m_propertyMap;
    unsigned int m_numAllocatedBodies;
    unsigned int m_numMarkedBodies;
    unsigned int m_peakBodyIndex;
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_activeBodyIds;
    hkArray<unsigned char, hkContainerHeapAllocator> m_bodyIdToCellIndexMap;
    hkArray<ScheduledBodyChange, hkContainerHeapAllocator> m_scheduledBodyChanges;
    hkArray<unsigned int, hkContainerHeapAllocator> m_scheduledBodyChangeIndices;
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_bodiesToAddAsActive;
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_bodiesToAddAsInactive;
};

class hknpMotionManager
{
public:
    struct CellData;
    hknpBodyManager* m_bodyManager;
    hkArray<hknpMotion, hkContainerHeapAllocator> m_motions;
    hkBool m_motionBufferIsUserOwned;
    hknpMotionId m_firstFreeMotionId;
    hknpMotionId m_firstMarkedMotionId;
    unsigned int m_numAllocatedMotions;
    unsigned int m_numMarkedMotions;
    unsigned int m_peakMotionIndex;
    hkArray<CellData, hkContainerHeapAllocator> m_activeMotionGrid;
    hkBool m_isLocked;
};

class hkIntSpaceUtil
{
public:
    hkVector4f m_bitOffsetLow;
    hkVector4f m_bitOffsetHigh;
    hkVector4f m_bitScale;
    hkVector4f m_bitScaleInv;
    hkAabb m_aabb;
};

class hkBitField : public hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator> > > {};

class hknpShapeManager
{
public:
    struct MutableShapeInfo;
    hkArray<MutableShapeInfo*, hkContainerHeapAllocator> m_mutableShapeInfos;
    hkArray<MutableShapeInfo*, hkContainerHeapAllocator> m_freeMutableShapeInfos;
    hkBool m_isAnyShapeMutated;
};

class hknpSpaceSplitter;
class hknpCollisionCacheManager;
class hknpCollisionDispatcher;
class hknpCollisionQueryDispatcherBase;
class hknpContactConstraintSolver;
class hknpConstraintAtomSolver;
class hknpSolverVelocity;
class hknpSolverSumVelocity;
class hknpDeactivationManager;
class hkPrimaryCommandDispatcher;
class hkSecondaryCommandDispatcher;
class hknpMaterialLibrary;
class hknpMotionPropertiesLibrary;
class hknpBodyQualityLibrary;
class hknpShapeTagCodec;
class hknpNullShapeTagCodec;
class hknpEventDispatcher;
class hknpInternalCommandProcessor;
class hknpPostCollideTask;
class hknpPostSolveTask;
class hknpSimulationContext;
class hknpActionManager;
namespace hknpContactSolverType { enum Enum { DEFAULT_SOLVER }; }

struct hknpIslandIdDiscriminant;
typedef hkHandle<unsigned short, 0xffff, hknpIslandIdDiscriminant> hknpIslandId;
class hknpCollisionCacheRange : public hkBlockStreamBase::Range {};
struct hknpBodyIdPair;

class hknpDeactivatedIsland
{
public:
    struct ActivationInfo;
    hknpCollisionCacheRange m_inactiveCaches;
    hknpCollisionCacheRange m_inactiveChildCaches;
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_bodyIds;
    hkArray<ActivationInfo, hkContainerHeapAllocator> m_activationListeners;
    hkArray<hknpBodyIdPair, hkContainerHeapAllocator> m_bodyPairsWithoutCache;
    hknpIslandId m_islandId;
    hknpIslandId m_nextConnectedIslandId;
    hknpIslandId m_headConnectedIslandId;
    unsigned short m_garbageIndex;
    hkBool m_useExclusiveCacheRanges;
    hkBool m_isMarkedForActivation;
};

class hknpDeactivationManager
{
public:
    void removeInvalidBodiesScheduledForDeactivation();
    hknpWorld* m_world;
    hkArray<hknpDeactivationState, hkContainerHeapAllocator> m_deactivationStates;
    hkArray<hknpDeactivatedIsland*, hkContainerHeapAllocator> m_deactivatedIslands;
    hkArray<hknpIslandId, hkContainerHeapAllocator> m_freeIslandIds;
    hkPointerMap<unsigned long long, int, hkContainerHeapAllocator> m_bodyLinks;
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_bodiesMarkedForDeactivation;
    hkArray<hknpIslandId, hkContainerHeapAllocator> m_islandsMarkedForActivation;
    hkArray<hknpDeactivatedIsland*, hkContainerHeapAllocator> m_newlyDeactivatedIslands;
    hkArray<hknpIslandId, hkContainerHeapAllocator> m_inactiveIslands;
    int m_totalGarbage;
    int m_garbageIterator;
    int m_garbageIteratorEnd;
    int m_largeIslandSize;
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_newActivatedBodyIds;
    hkArray<hknpBodyIdPair, hkContainerHeapAllocator> m_activatedBodyPairsWithoutCache;
    hkArray<hknpCollisionCacheRange, hkContainerHeapAllocator> m_newActivatedCacheRanges;
};

struct hknpWorld : public hkReferencedObject
{
    __forceinline hkBool32 isDeactivationEnabled() const
    {
        hknpThreadSafetyCheck::Accessor<0> access(m_threadSafetyCheck);
        return m_deactivationEnabled;
    }

    hknpBodyManager m_bodyManager;
    hknpMotionManager m_motionManager;
    hknpConstraintManager m_constraintManager;
    hknpModifierManager* m_modifierManager;
    hkRefPtr<hkBlockStreamAllocator> m_persistentStreamAllocator;
    hkBlockStreamAllocator* m_stepLocalStreamAllocator;
    hknpSimulation* m_simulation;
    hknpSpaceSplitter* m_spaceSplitter;
    hknpBroadPhase* m_broadPhase;
    hkIntSpaceUtil m_intSpaceUtil;
    hkSimdFloat32 m_collisionTolerance;
    hknpCollisionCacheManager* m_collisionCacheManager;
    hknpCollisionDispatcher* m_collisionDispatcher;
    hknpCollisionQueryDispatcherBase* m_collisionQueryDispatcher;
    hkBool m_contactCachingEnabled;
    hkBlockStream<char> m_lastFrameContactData;
    hknpContactSolverType::Enum m_contactSolverType;
    hknpContactConstraintSolver* m_contactSolver;
    hknpConstraintAtomSolver* m_constraintAtomSolver;
    hknpSolverInfo m_solverInfo;
    hkBool m_enableSolverDynamicScheduling;
    hkArray<hknpSolverVelocity, hkContainerHeapAllocator> m_solverVelocities;
    hkArray<hknpSolverSumVelocity, hkContainerHeapAllocator> m_solverSumVelocities;
    hkBool m_deactivationEnabled;
    hknpDeactivationManager* m_deactivationManager;
    hkBool m_deleteCachesOnDeactivation;
    hknpWorldSignals m_signals;
    hkPrimaryCommandDispatcher* m_commandDispatcher;
    hkRefPtr<hkSecondaryCommandDispatcher> m_traceDispatcher;
    unsigned long long m_userData;
    hkVector4f m_gravity;
    hkRefPtr<hkReferencedObject> m_defaultModifierSet;
    hkRefPtr<hknpMaterialLibrary> m_materialLibrary;
    hkRefPtr<hknpMotionPropertiesLibrary> m_motionPropertiesLibrary;
    hkRefPtr<hknpBodyQualityLibrary> m_qualityLibrary;
    hkBitField m_dirtyMaterials;
    hkBitField m_dirtyQualities;
    hknpShapeManager m_shapeManager;
    hkRefPtr<hknpShapeTagCodec> m_shapeTagCodec;
    hknpNullShapeTagCodec* m_nullShapeTagCodec;
    hkRefPtr<hknpEventDispatcher> m_eventDispatcher;
    hkRefPtr<hknpInternalCommandProcessor> m_internalPhysicsCommandDispatcher;
    hkBool m_consistencyChecksEnabled;
    hknpPostCollideTask* m_postCollideTask;
    hknpPostSolveTask* m_postSolveTask;
    unsigned int m_simulationStage;
    hknpSimulationContext* m_simulationContext;
    hknpActionManager* m_actionManager;
    unsigned char m_simulationType;
    hkBool m_mergeEventsBeforeDispatch;
    unsigned char m_leavingBroadPhaseBehavior;
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;

    __forceinline const hknpBody& getBody(hknpBodyId bodyId) const
    {
        hknpThreadSafetyCheck::Accessor<0> access(m_threadSafetyCheck);
        return m_bodyManager.m_bodies[bodyId.value()];
    }

    __forceinline hkBool32 isBodyValid(hknpBodyId bodyId) const
    {
        hknpThreadSafetyCheck::Accessor<0> access(m_threadSafetyCheck);
        return bodyId.isValid() && m_bodyManager.isBodyValid(bodyId);
    }

    __forceinline const hknpMotion& getMotion(hknpMotionId motionId) const
    {
        hknpThreadSafetyCheck::Accessor<0> access(m_threadSafetyCheck);
        return m_motionManager.m_motions[static_cast<int>(motionId.m_value)];
    }
};

// src: PC_PDB_2019 0x141755cb0
void hknpDeactivationManager::removeInvalidBodiesScheduledForDeactivation()
{
    int index = 0;
    while (index < m_bodiesMarkedForDeactivation.getSize()) {
        if (!m_world->isBodyValid(m_bodiesMarkedForDeactivation[index]))
            m_bodiesMarkedForDeactivation.removeAt(index);
        else
            ++index;
    }
}
}   // namespace ns_hknpDeactivationManager_removeInvalidBodiesScheduledForDeactivation

// @f4 0x141755d80  Havok/physics/physics/dynamics/simulation/deactivation/hknpDeactivationManager.cpp:1157
namespace ns_hknpDeactivationManager_removeInvalidBodiesFromNewActivatedBodiesList {
struct hknpBodyId {
    int m_serialAndIndex;

    bool isValid() const {
        return m_serialAndIndex != 0x7fffffff;
    }

    unsigned int getIndex() const {
        return static_cast<unsigned int>(m_serialAndIndex);
    }
};

struct hknpBody {
    uint64_t f00[8];
    uint32_t m_flags;
    uint32_t m_collisionFilterInfo;
    uint64_t f48[9];
};

struct hknpReadAccessLock {
    hknpThreadSafetyCheck* m_check;

    hknpReadAccessLock(hknpThreadSafetyCheck* check) : m_check(check) {
        m_check->acquireReadAccess();
    }

    ~hknpReadAccessLock() {
        m_check->releaseReadAccess();
    }
};

class hknpWorld {
public:
    uint64_t f00[4];
    hkArray<hknpBody> m_bodies;
    uint8_t pad30[0x690 - 0x30];
    hknpThreadSafetyCheck m_threadSafetyCheck;

    uint32_t isBodyValid(hknpBodyId bodyId) {
        hknpReadAccessLock lock(&m_threadSafetyCheck);
        uint32_t isValid =
            bodyId.isValid() &&
            bodyId.getIndex() < static_cast<unsigned int>(m_bodies.getCapacity()) &&
            (m_bodies[bodyId.m_serialAndIndex].m_flags & 3) != 0;
        return isValid;
    }
};

class hknpDeactivationManager {
public:
    hknpWorld* m_world;
    uint8_t pad08[0x98 - 0x08];
    hkArray<hknpBodyId> m_newActivatedBodyIds;

    void removeInvalidBodiesFromNewActivatedBodiesList();
};

// src: PC_PDB_2019 0x141755d80
void hknpDeactivationManager::removeInvalidBodiesFromNewActivatedBodiesList() {
    for (int i = 0; i < m_newActivatedBodyIds.getSize(); ) {
        hknpBodyId bodyId = m_newActivatedBodyIds[i];
        if (!m_world->isBodyValid(bodyId)) {
            m_newActivatedBodyIds.removeAt(i);
        } else {
            ++i;
        }
    }
}
}   // namespace ns_hknpDeactivationManager_removeInvalidBodiesFromNewActivatedBodiesList

// @f4 0x141755e60  Havok/physics/physics/dynamics/simulation/deactivation/hknpDeactivationManager.cpp:257
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpDeactivationManager_markIslandsForActivationFromNewPairs {
// src: rebuilt from the listing and PDB layouts (PC_PDB_2019 0x141755e60); hkl_ReadCheck idiom from work/141757ac0 match
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?markIslandsForActivationFromNewPairs@hknpDeactivationManager@@QEAAXPEAVReader@?$hkBlockStream@UhknpBodyIdPair@@@@@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Physics/hknpPhysics.h -Gd -TP
// source: Havok/Physics/Physics/Dynamics/Simulation/Deactivation/hknpDeactivationManager.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
template<class T0> struct hkBitFieldStorage;
template<class T0> class hkBitFieldBase;
template<class T0> class hkBlockStream;
template<class T0> struct hkSignal1;
template<class T0, class T1, int V2> class hkPtrAndInt;
template<class T0, class T1> struct hkSignal2;
template<class T0, class T1, class T2> struct hkSignal3;
template<class T0> class hknpGrid;
template<class T0, class T1, int V2, class T3> struct hkFreeListArray;
template<class T0> struct hkFreeListArrayElement;
struct _LIST_ENTRY;
struct _RTL_CRITICAL_SECTION;
struct _RTL_CRITICAL_SECTION_DEBUG;
struct hkAabb16;
class hkBitField;
namespace hkBlockStreamBase {
	struct Block;
}
namespace hkBlockStreamBase {
	class LinkedRange;
}
namespace hkBlockStreamBase {
	class Range;
}
namespace hkBlockStreamBase {
	class Reader;
}
namespace hkBlockStreamBase {
	class Stream;
}
namespace hkBlockStreamBase {
	class Writer;
}
class hkBlockStreamCommandWriter;
class hkCommand;
class hkCriticalSection;
class hkIntSpaceUtil;
class hkLocalFrame;
class hkPrimaryCommandDispatcher;
class hkRefCountedProperties;
class hkSecondaryCommandDispatcher;
struct hkSignal;
struct hkSignal0;
struct hkSlot;
class hkTask;
struct hkTaskGraph;
class hkThreadLocalBlockStreamAllocator;
class hknpAction;
class hknpActionManager;
class hknpActivationListener;
class hknpBody;
struct hknpBodyCinfo;
struct hknpBodyId;
struct hknpBodyIdBaseDiscriminant;
struct hknpBodyIdPair;
class hknpBodyManager;
class hknpBodyQuality;
struct hknpBodyQualityId;
struct hknpBodyQualityIdBaseDiscriminant;
class hknpBodyQualityLibrary;
class hknpBroadPhase;
class hknpBroadPhaseConfig;
struct hknpClosestPointsQuery;
struct hknpCollisionCache;
class hknpCollisionCacheManager;
class hknpCollisionCacheRange;
class hknpCollisionCacheStream;
struct hknpCollisionCacheType;
class hknpCollisionDetector;
struct hknpCollisionDispatchType;
class hknpCollisionDispatcher;
class hknpCollisionFilter;
struct hknpCollisionFlags;
class hknpCollisionQueryCollector;
struct hknpCollisionQueryContext;
class hknpCollisionQueryDispatcherBase;
class hknpCommandGrid;
class hknpConstraint;
class hknpConstraintAtomSolver;
class hknpConstraintCinfo;
class hknpConstraintManager;
class hknpConstraintSolver;
class hknpContactConstraintSolver;
struct hknpContactSolverType;
class hknpCsAtomJacGrid;
class hknpCsAtomJacRange;
class hknpCsContactJacGrid;
struct hknpCsContactJacInjector;
class hknpCsContactJacRange;
class hknpCsContactJacWriter;
class hknpCsJacAndTempsRange;
class hknpCsJacRange;
class hknpDeactivatedIsland;
class hknpDeactivationManager;
struct hknpDeactivationState;
class hknpDeactivationStepInfo;
struct hknpDeactivationThreadData;
class hknpEventDispatcher;
struct hknpIdxRange;
struct hknpImmediateConstraintIdDiscriminant;
class hknpInplaceTriangleShape;
class hknpInternalCommandProcessor;
struct hknpIslandIdDiscriminant;
class hknpMaterial;
struct hknpMaterialId;
struct hknpMaterialIdBaseDiscriminant;
class hknpMaterialLibrary;
class hknpModifier;
class hknpModifierManager;
class hknpMotion;
struct hknpMotionCinfo;
struct hknpMotionId;
struct hknpMotionIdBaseDiscriminant;
class hknpMotionManager;
class hknpMotionProperties;
struct hknpMotionPropertiesId;
struct hknpMotionPropertiesIdBaseDiscriminant;
class hknpMotionPropertiesLibrary;
class hknpNullShapeTagCodec;
class hknpPostCollideTask;
class hknpPostSolveTask;
struct hknpQueryFilterData;
class hknpShape;
struct hknpShapeCastQuery;
class hknpShapeManager;
struct hknpShapeQueryInfo;
class hknpShapeSignals;
class hknpShapeTagCodec;
class hknpSimulation;
class hknpSimulationContext;
class hknpSimulationThreadContext;
class hknpSolverData;
struct hknpSolverIdDiscriminant;
class hknpSolverStepInfo;
class hknpSolverSumVelocity;
class hknpSolverVelocity;
class hknpSpaceSplitter;
struct hknpSpaceSplitterData;
class hknpSurfaceVelocity;
class hknpThreadSafetyCheck;
class hknpTriangleShape;
class hknpWeldingModifier;
class hknpWorld;
struct hknpWorldCinfo;
struct hknpWorldSignals;
struct hkpConstraintAtom;
class hkpConstraintData;
struct hkpConstraintRuntime;
namespace hkBlockStreamBase {
	class Reader
	{
	public:
	protected:
	friend class hknpDeactivationManager;
		void const * advanceToNewBlock();
	public:
		const hkBlockStreamBase::Block* m_currentBlock;
		const char* m_currentByteLocation;
		int m_numElementsToReadInOtherBlocks;
		int m_numElementsToReadInThisBlock;
	};
}
namespace hkBlockStreamBase {
	class Stream
	{
	public:
		hkBlockStreamAllocator* m_allocator;
		int m_numTotalElements;
		hkBlockStreamBase::Stream* m_blockStreamPpu;
		hkBool m_partiallyFreed;
		hkBool m_zeroNewBlocks;
		hkBool m_isLocked;
		hkBool m_spuWronglySentConsumedBlockStreamBack;
		hkInplaceArrayAligned16<hkBlockStreamBase::Block *,24,hkContainerHeapAllocator> m_blocks;
	};
}
template<> class hkBlockStream<hknpBodyIdPair> : public hkBlockStreamBase::Stream
{
public:
	class Reader;
	class Reader : public hkBlockStreamBase::Reader
	{
	public:
	};
};
class hknpDeactivationManager
{
public:
	void markIslandsForActivationFromNewPairs(hkBlockStream<hknpBodyIdPair>::Reader * newPairsReader);
	hknpWorld* m_world;
	hkArray<hknpDeactivationState,hkContainerHeapAllocator> m_deactivationStates;
	hkArray<hknpDeactivatedIsland *,hkContainerHeapAllocator> m_deactivatedIslands;
	hkArray<hkHandle<unsigned short,65535,hknpIslandIdDiscriminant>,hkContainerHeapAllocator> m_freeIslandIds;
	hkPointerMap<unsigned __int64,int,hkContainerHeapAllocator> m_bodyLinks;
	hkArray<hknpBodyId,hkContainerHeapAllocator> m_bodiesMarkedForDeactivation;
	hkArray<hkHandle<unsigned short,65535,hknpIslandIdDiscriminant>,hkContainerHeapAllocator> m_islandsMarkedForActivation;
	hkArray<hknpDeactivatedIsland *,hkContainerHeapAllocator> m_newlyDeactivatedIslands;
	hkArray<hkHandle<unsigned short,65535,hknpIslandIdDiscriminant>,hkContainerHeapAllocator> m_inactiveIslands;
	int m_totalGarbage;
	int m_garbageIterator;
	int m_garbageIteratorEnd;
	int m_largeIslandSize;
	hkArray<hknpBodyId,hkContainerHeapAllocator> m_newActivatedBodyIds;
	hkArray<hknpBodyIdPair,hkContainerHeapAllocator> m_activatedBodyPairsWithoutCache;
	hkArray<hknpCollisionCacheRange,hkContainerHeapAllocator> m_newActivatedCacheRanges;
};
template<> struct hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> >
{
	hkArray<unsigned int,hkContainerHeapAllocator> m_words;
	int m_numBits;
};
template<> class hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > >
{
public:
	hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > m_storage;
};
class hkBitField : public hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > >
{
public:
};
template<> class hkBlockStream<char> : public hkBlockStreamBase::Stream
{
public:
};
class hkIntSpaceUtil
{
public:
	hkVector4f m_bitOffsetLow;
	hkVector4f m_bitOffsetHigh;
	hkVector4f m_bitScale;
	hkVector4f m_bitScaleInv;
	hkAabb m_aabb;
};
struct hknpBodyId : public hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>
{
	hknpBodyId() {}
	explicit hknpBodyId(int value) : hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>(value) {}
	hknpBodyId(const hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>& handle) : hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>(handle) {}
};
class hknpBodyManager
{
public:
	struct PropertyBuffer;
	struct ScheduledBodyChange;
	enum ScheduledBodyFlagsEnum {};
	hknpWorld* m_world;
	hknpMotionManager* m_motionManager;
	hkArray<hknpBody,hkContainerHeapAllocator> m_bodies;
	hkBool m_bodyBufferIsUserOwned;
	hknpBodyId m_firstFreeBodyId;
	hkArray<hkAabb16,hkContainerHeapAllocator> m_previousAabbs;
	hkArray<hkStringPtr,hkContainerHeapAllocator> m_bodyNames;
	hkMap<unsigned short,hknpBodyManager::PropertyBuffer *,hkMapOperations<unsigned short>,hkContainerHeapAllocator> m_propertyMap;
	unsigned int m_numAllocatedBodies;
	unsigned int m_numMarkedBodies;
	unsigned int m_peakBodyIndex;
	hkArray<hknpBodyId,hkContainerHeapAllocator> m_activeBodyIds;
	hkArray<unsigned char,hkContainerHeapAllocator> m_bodyIdToCellIndexMap;
	hkArray<hknpBodyManager::ScheduledBodyChange,hkContainerHeapAllocator> m_scheduledBodyChanges;
	hkArray<unsigned int,hkContainerHeapAllocator> m_scheduledBodyChangeIndices;
	hkArray<hknpBodyId,hkContainerHeapAllocator> m_bodiesToAddAsActive;
	hkArray<hknpBodyId,hkContainerHeapAllocator> m_bodiesToAddAsInactive;
};
class hknpConstraintManager
{
public:
	hknpWorld* m_world;
	hknpConstraint* m_constraintBuffer;
	unsigned int m_capacity;
	hkBool m_constraintBufferIsUserOwned;
	hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> m_firstDestroyedConstraintId;
	hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> m_firstFreeConstraintId;
	unsigned int m_numAllocatedConstraints;
	unsigned int m_numDestroyedConstraints;
	hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> m_peakConstraintId;
};
struct hknpContactSolverType
{
	enum Enum {};
};
struct hknpMotionId : public hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>
{
	hknpMotionId() {}
	explicit hknpMotionId(int value) : hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>(value) {}
	hknpMotionId(const hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>& handle) : hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>(handle) {}
};
class hknpMotionManager
{
public:
	struct CellData;
	hknpBodyManager* m_bodyManager;
	hkArray<hknpMotion,hkContainerHeapAllocator> m_motions;
	hkBool m_motionBufferIsUserOwned;
	hknpMotionId m_firstFreeMotionId;
	hknpMotionId m_firstMarkedMotionId;
	unsigned int m_numAllocatedMotions;
	unsigned int m_numMarkedMotions;
	unsigned int m_peakMotionIndex;
	hkArray<hknpMotionManager::CellData,hkContainerHeapAllocator> m_activeMotionGrid;
	hkBool m_isLocked;
};
class hknpShapeManager
{
public:
	struct MutableShapeInfo;
	hkArray<hknpShapeManager::MutableShapeInfo *,hkContainerHeapAllocator> m_mutableShapeInfos;
	hkArray<hknpShapeManager::MutableShapeInfo *,hkContainerHeapAllocator> m_freeMutableShapeInfos;
	hkBool m_isAnyShapeMutated;
};
struct _RTL_CRITICAL_SECTION
{
	_RTL_CRITICAL_SECTION_DEBUG* DebugInfo;
	long LockCount;
	long RecursionCount;
	void* OwningThread;
	void* LockSemaphore;
	unsigned __int64 SpinCount;
};
class hkCriticalSection
{
public:
	_RTL_CRITICAL_SECTION m_section;
};
class hknpThreadSafetyCheck
{
public:
	struct State;
	struct State
	{
		unsigned int m_numReaders : 5;
		unsigned int m_numWriters : 3;
		unsigned int m_writerThreadId : 24;
	};
	void acquireReadAccess();
	void releaseReadAccess();
	hknpThreadSafetyCheck::State m_state;
	hkCriticalSection m_criticalSection;
	hkBool m_enabled;
};
struct hknpWorldCinfo
{
	enum LeavingBroadPhaseBehavior {};
	enum SimulationType {};
	int m_bodyBufferCapacity;
	hknpBody* m_userBodyBuffer;
	int m_motionBufferCapacity;
	hknpMotion* m_userMotionBuffer;
	int m_constraintBufferCapacity;
	hknpConstraint* m_userConstraintBuffer;
	hkBlockStreamAllocator* m_persistentStreamAllocator;
	hkRefPtr<hknpMaterialLibrary> m_materialLibrary;
	hkRefPtr<hknpMotionPropertiesLibrary> m_motionPropertiesLibrary;
	hkRefPtr<hknpBodyQualityLibrary> m_qualityLibrary;
	hkEnum<hknpWorldCinfo::SimulationType,unsigned char> m_simulationType;
	int m_numSplitterCells;
	hkVector4f m_gravity;
	hkBool m_enableContactCaching;
	hkBool m_mergeEventsBeforeDispatch;
	hkEnum<hknpWorldCinfo::LeavingBroadPhaseBehavior,unsigned char> m_leavingBroadPhaseBehavior;
	hkAabb m_broadPhaseAabb;
	hkRefPtr<hknpBroadPhaseConfig> m_broadPhaseConfig;
	hkRefPtr<hknpCollisionFilter> m_collisionFilter;
	hkRefPtr<hknpShapeTagCodec> m_shapeTagCodec;
	float m_collisionTolerance;
	float m_relativeCollisionAccuracy;
	hkBool m_enableWeldingForDefaultObjects;
	hkBool m_enableWeldingForCriticalObjects;
	float m_solverTau;
	float m_solverDamp;
	int m_solverIterations;
	int m_solverMicrosteps;
	float m_defaultSolverTimestep;
	float m_maxApproachSpeedForHighQualitySolver;
	hkBool m_enableDeactivation;
	hkBool m_deleteCachesOnDeactivation;
	int m_largeIslandSize;
	hkBool m_enableSolverDynamicScheduling;
	hknpContactSolverType::Enum m_contactSolverType;
	float m_unitScale;
	hkBool m_applyUnitScaleToStaticConstants;
};
template<> class hkPtrAndInt<hkSlot,unsigned int,3>
{
public:
	unsigned __int64 m_ptrAndInt;
};
struct hkSlot
{
	virtual ~hkSlot();
	hkPtrAndInt<hkSlot,unsigned int,3> m_next;
	void* m_object;
};
struct hkSignal
{
	hkPtrAndInt<hkSlot,unsigned int,3> m_slots;
};
template<> struct hkSignal1<hknpWorld *> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> > : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hkVector4f const &> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpBodyId> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpBodyManager *> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpConstraint *> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpConstraintManager *> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpMotionId> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpMotionManager *> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpSolverData *> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpStepInput const &> : public hkSignal
{
};
template<> struct hkSignal3<hknpWorld *,hknpBodyCinfo const *,hknpBodyId> : public hkSignal
{
};
template<> struct hkSignal3<hknpWorld *,hknpBodyId,bool> : public hkSignal
{
};
template<> struct hkSignal3<hknpWorld *,hknpBodyId,hkRefPtr<hknpShape const > &> : public hkSignal
{
};
template<> struct hkSignal3<hknpWorld *,hknpBodyId,hknpBodyId> : public hkSignal
{
};
template<> struct hkSignal3<hknpWorld *,hknpBodyId,hknpMotionId> : public hkSignal
{
};
template<> struct hkSignal3<hknpWorld *,hknpConstraintCinfo const *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> > : public hkSignal
{
};
template<> struct hkSignal3<hknpWorld *,hknpMotionCinfo const *,hknpMotionId> : public hkSignal
{
};
struct hknpWorldSignals
{
	struct BodyAddedSignal;
	struct BodyAttachToCompoundSignal;
	struct BodyBufferChangedSignal;
	struct BodyBufferFullSignal;
	struct BodyChangedSignal;
	struct BodyCreatedSignal;
	struct BodyDestroyedSignal;
	struct BodyDetachToCompoundSignal;
	struct BodyRemovedSignal;
	struct BodyShapeSetSignal;
	struct BodySwitchStaticDynamicSignal;
	struct ConstraintBufferChangedSignal;
	struct ConstraintBufferFullSignal;
	struct ConstraintCreatedSignal;
	struct ConstraintDestroyedSignal;
	struct ConstraintDisabledSignal;
	struct ConstraintEnabledSignal;
	struct ImmediateConstraintAddedSignal;
	struct MotionBufferChangedSignal;
	struct MotionBufferFullSignal;
	struct MotionCreatedSignal;
	struct MotionDestroyedSignal;
	struct PostCollideSignal;
	struct PostSolveSignal;
	struct PreCollideSignal;
	struct PreSolveSignal;
	struct StaticBodyMovedSignal;
	struct WorldDestroyedSignal;
	struct WorldShiftedSignal;
	struct WorldDestroyedSignal : public hkSignal1<hknpWorld *>
	{
	};
	struct WorldShiftedSignal : public hkSignal2<hknpWorld *,hkVector4f const &>
	{
	};
	struct BodyBufferFullSignal : public hkSignal2<hknpWorld *,hknpBodyManager *>
	{
	};
	struct BodyBufferChangedSignal : public hkSignal2<hknpWorld *,hknpBodyManager *>
	{
	};
	struct BodyCreatedSignal : public hkSignal3<hknpWorld *,hknpBodyCinfo const *,hknpBodyId>
	{
	};
	struct BodyAddedSignal : public hkSignal2<hknpWorld *,hknpBodyId>
	{
	};
	struct BodyRemovedSignal : public hkSignal2<hknpWorld *,hknpBodyId>
	{
	};
	struct BodyDestroyedSignal : public hkSignal2<hknpWorld *,hknpBodyId>
	{
	};
	struct MotionBufferFullSignal : public hkSignal2<hknpWorld *,hknpMotionManager *>
	{
	};
	struct MotionBufferChangedSignal : public hkSignal2<hknpWorld *,hknpMotionManager *>
	{
	};
	struct MotionCreatedSignal : public hkSignal3<hknpWorld *,hknpMotionCinfo const *,hknpMotionId>
	{
	};
	struct MotionDestroyedSignal : public hkSignal2<hknpWorld *,hknpMotionId>
	{
	};
	struct StaticBodyMovedSignal : public hkSignal2<hknpWorld *,hknpBodyId>
	{
	};
	struct BodySwitchStaticDynamicSignal : public hkSignal3<hknpWorld *,hknpBodyId,bool>
	{
	};
	struct BodyAttachToCompoundSignal : public hkSignal3<hknpWorld *,hknpBodyId,hknpBodyId>
	{
	};
	struct BodyDetachToCompoundSignal : public hkSignal3<hknpWorld *,hknpBodyId,hknpMotionId>
	{
	};
	struct BodyShapeSetSignal : public hkSignal3<hknpWorld *,hknpBodyId,hkRefPtr<hknpShape const > &>
	{
	};
	struct BodyChangedSignal : public hkSignal2<hknpWorld *,hknpBodyId>
	{
	};
	struct ConstraintBufferFullSignal : public hkSignal2<hknpWorld *,hknpConstraintManager *>
	{
	};
	struct ConstraintBufferChangedSignal : public hkSignal2<hknpWorld *,hknpConstraintManager *>
	{
	};
	struct ConstraintCreatedSignal : public hkSignal3<hknpWorld *,hknpConstraintCinfo const *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >
	{
	};
	struct ConstraintDestroyedSignal : public hkSignal2<hknpWorld *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >
	{
	};
	struct ConstraintEnabledSignal : public hkSignal2<hknpWorld *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >
	{
	};
	struct ConstraintDisabledSignal : public hkSignal2<hknpWorld *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >
	{
	};
	struct ImmediateConstraintAddedSignal : public hkSignal2<hknpWorld *,hknpConstraint *>
	{
	};
	struct PreCollideSignal : public hkSignal2<hknpWorld *,hknpStepInput const &>
	{
	};
	struct PostCollideSignal : public hkSignal2<hknpWorld *,hknpSolverData *>
	{
	};
	struct PreSolveSignal : public hkSignal2<hknpWorld *,hknpSolverData *>
	{
	};
	struct PostSolveSignal : public hkSignal1<hknpWorld *>
	{
	};
	hknpWorldSignals::WorldDestroyedSignal m_worldDestroyed;
	hknpWorldSignals::WorldShiftedSignal m_worldShifted;
	hknpWorldSignals::BodyBufferFullSignal m_bodyBufferFull;
	hknpWorldSignals::BodyBufferChangedSignal m_bodyBufferChanged;
	hknpWorldSignals::BodyCreatedSignal m_bodyCreated;
	hknpWorldSignals::BodyAddedSignal m_bodyAdded;
	hknpWorldSignals::BodyRemovedSignal m_bodyRemoved;
	hknpWorldSignals::BodyDestroyedSignal m_bodyDestroyed;
	hknpWorldSignals::MotionBufferFullSignal m_motionBufferFull;
	hknpWorldSignals::MotionBufferChangedSignal m_motionBufferChanged;
	hknpWorldSignals::MotionCreatedSignal m_motionCreated;
	hknpWorldSignals::MotionDestroyedSignal m_motionDestroyed;
	hknpWorldSignals::StaticBodyMovedSignal m_staticBodyMoved;
	hknpWorldSignals::BodySwitchStaticDynamicSignal m_bodySwitchStaticDynamic;
	hknpWorldSignals::BodyAttachToCompoundSignal m_bodyAttached;
	hknpWorldSignals::BodyDetachToCompoundSignal m_bodyDetached;
	hknpWorldSignals::BodyShapeSetSignal m_bodyShapeChanged;
	hknpWorldSignals::BodyChangedSignal m_bodyChanged;
	hknpWorldSignals::ConstraintBufferFullSignal m_constraintBufferFull;
	hknpWorldSignals::ConstraintBufferChangedSignal m_constraintBufferChanged;
	hknpWorldSignals::ConstraintCreatedSignal m_constraintCreated;
	hknpWorldSignals::ConstraintDestroyedSignal m_constraintDestroyed;
	hknpWorldSignals::ConstraintEnabledSignal m_constraintEnabled;
	hknpWorldSignals::ConstraintDisabledSignal m_constraintDisabled;
	hknpWorldSignals::ImmediateConstraintAddedSignal m_immediateConstraintAdded;
	hknpWorldSignals::PreCollideSignal m_preCollide;
	hknpWorldSignals::PostCollideSignal m_postCollide;
	hknpWorldSignals::PreSolveSignal m_preSolve;
	hknpWorldSignals::PostSolveSignal m_postSolve;
};
class hknpWorld : public hkReferencedObject
{
public:
	enum SimulationStage {};
	hknpBodyManager m_bodyManager;
	hknpMotionManager m_motionManager;
	hknpConstraintManager m_constraintManager;
	hknpModifierManager* m_modifierManager;
	hkRefPtr<hkBlockStreamAllocator> m_persistentStreamAllocator;
	hkBlockStreamAllocator* m_stepLocalStreamAllocator;
	hknpSimulation* m_simulation;
	hknpSpaceSplitter* m_spaceSplitter;
	hknpBroadPhase* m_broadPhase;
	hkIntSpaceUtil m_intSpaceUtil;
	hkSimdFloat32 m_collisionTolerance;
	hknpCollisionCacheManager* m_collisionCacheManager;
	hknpCollisionDispatcher* m_collisionDispatcher;
	hknpCollisionQueryDispatcherBase* m_collisionQueryDispatcher;
	hkBool m_contactCachingEnabled;
	hkBlockStream<char> m_lastFrameContactData;
	hknpContactSolverType::Enum m_contactSolverType;
	hknpContactConstraintSolver* m_contactSolver;
	hknpConstraintAtomSolver* m_constraintAtomSolver;
	hknpSolverInfo m_solverInfo;
	hkBool m_enableSolverDynamicScheduling;
	hkArray<hknpSolverVelocity,hkContainerHeapAllocator> m_solverVelocities;
	hkArray<hknpSolverSumVelocity,hkContainerHeapAllocator> m_solverSumVelocities;
	hkBool m_deactivationEnabled;
	hknpDeactivationManager* m_deactivationManager;
	hkBool m_deleteCachesOnDeactivation;
	hknpWorldSignals m_signals;
	hkPrimaryCommandDispatcher* m_commandDispatcher;
	hkRefPtr<hkSecondaryCommandDispatcher> m_traceDispatcher;
	unsigned __int64 m_userData;
	hkVector4f m_gravity;
	hkRefPtr<hkReferencedObject> m_defaultModifierSet;
	hkRefPtr<hknpMaterialLibrary> m_materialLibrary;
	hkRefPtr<hknpMotionPropertiesLibrary> m_motionPropertiesLibrary;
	hkRefPtr<hknpBodyQualityLibrary> m_qualityLibrary;
	hkBitField m_dirtyMaterials;
	hkBitField m_dirtyQualities;
	hknpShapeManager m_shapeManager;
	hkRefPtr<hknpShapeTagCodec> m_shapeTagCodec;
	hknpNullShapeTagCodec* m_nullShapeTagCodec;
	hkRefPtr<hknpEventDispatcher> m_eventDispatcher;
	hkRefPtr<hknpInternalCommandProcessor> m_internalPhysicsCommandDispatcher;
	hkBool m_consistencyChecksEnabled;
	hknpPostCollideTask* m_postCollideTask;
	hknpPostSolveTask* m_postSolveTask;
	hkEnum<hknpWorld::SimulationStage,unsigned int> m_simulationStage;
	hknpSimulationContext* m_simulationContext;
	hknpActionManager* m_actionManager;
	hkEnum<hknpWorldCinfo::SimulationType,unsigned char> m_simulationType;
	hkBool m_mergeEventsBeforeDispatch;
	hkEnum<hknpWorldCinfo::LeavingBroadPhaseBehavior,unsigned char> m_leavingBroadPhaseBehavior;
	hknpThreadSafetyCheck m_threadSafetyCheck;
};
struct hkAabb16
{
	unsigned short m_min[3];
	unsigned short m_key;
	unsigned short m_max[3];
	unsigned short m_key1;
};
struct hknpBodyQualityId : public hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>
{
	hknpBodyQualityId() {}
	explicit hknpBodyQualityId(int value) : hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>(value) {}
	hknpBodyQualityId(const hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>& handle) : hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>(handle) {}
};
struct hknpCollisionFlags : public hkFlags<void,int>
{
};
struct hknpMaterialId : public hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>
{
	hknpMaterialId() {}
	explicit hknpMaterialId(int value) : hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>(value) {}
	hknpMaterialId(const hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>& handle) : hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>(handle) {}
};
class hknpBody
{
public:
	enum SpuFlagsEnum {};
	hkTransformf m_transform;
	hknpCollisionFlags m_flags;
	unsigned int m_collisionFilterInfo;
	const hknpShape* m_shape;
	hkAabb16 m_aabb;
	hknpBodyId m_id;
	hknpBodyId m_nextAttachedBodyId;
	hknpMotionId m_motionId;
	unsigned int m_broadPhaseId;
	hknpMaterialId m_materialId;
	hknpBodyQualityId m_qualityId;
	unsigned char m_timAngle;
	unsigned short m_maxTimDistance;
	unsigned short m_maxContactDistance;
	unsigned int m_indexIntoActiveListOrDeactivatedIslandId;
	hkHalf m_radiusOfComCenteredBoundingSphere;
	hkFlags<hknpBody::SpuFlagsEnum,unsigned char> m_spuFlags;
	unsigned char m_shapeSizeDiv16;
	hkPackedUnitVector<4> m_motionToBodyRotation;
	unsigned __int64 m_userData;
};
struct hknpBodyIdBaseDiscriminant
{
};
struct hknpMotionPropertiesId : public hkHandle<unsigned short,65535,hknpMotionPropertiesIdBaseDiscriminant>
{
	hknpMotionPropertiesId() {}
	explicit hknpMotionPropertiesId(int value) : hkHandle<unsigned short,65535,hknpMotionPropertiesIdBaseDiscriminant>(value) {}
	hknpMotionPropertiesId(const hkHandle<unsigned short,65535,hknpMotionPropertiesIdBaseDiscriminant>& handle) : hkHandle<unsigned short,65535,hknpMotionPropertiesIdBaseDiscriminant>(handle) {}
};
struct hknpMotionIdBaseDiscriminant
{
};
class hkpConstraintData : public hkReferencedObject
{
public:
	enum ConstraintType {};
	unsigned __int64 m_userData;
};
class hknpConstraint
{
public:
	enum FlagsEnum {};
	hknpBodyId m_bodyIdA;
	hknpBodyId m_bodyIdB;
	hkRefPtr<hkpConstraintData> m_data;
	hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> m_id;
	hkHandle<unsigned short,65535,hknpImmediateConstraintIdDiscriminant> m_immediateId;
	hkFlags<hknpConstraint::FlagsEnum,unsigned char> m_flags;
	hkEnum<hkpConstraintData::ConstraintType,unsigned char> m_type;
	const hkpConstraintAtom* m_atoms;
	unsigned short m_sizeOfAtoms;
	unsigned short m_sizeOfSchemas;
	unsigned char m_numSolverResults;
	unsigned char m_numSolverElemTemps;
	unsigned short m_runtimeSize;
	hkpConstraintRuntime* m_runtime;
	unsigned __int64 m_userData;
};
template<> class hkBlockStream<hknpCollisionCache> : public hkBlockStreamBase::Stream
{
public:
};
namespace hkBlockStreamBase {
	class Range
	{
	public:
		hkBlockStreamBase::Block* m_startBlock;
		unsigned short m_startByteLocation;
		unsigned short m_startBlockNumElements;
		int m_numElements;
	};
}
struct hknpBodyCinfo
{
	const hknpShape* m_shape;
	hknpBodyId m_reservedBodyId;
	hknpMotionId m_motionId;
	hknpBodyQualityId m_qualityId;
	hknpMaterialId m_materialId;
	unsigned int m_collisionFilterInfo;
	hknpCollisionFlags m_flags;
	float m_collisionLookAheadDistance;
	hkStringPtr m_name;
	unsigned __int64 m_userData;
	hkVector4f m_position;
	hkQuaternionf m_orientation;
	hkFlags<hknpBody::SpuFlagsEnum,unsigned char> m_spuFlags;
	hkRefPtr<hkLocalFrame> m_localFrame;
};
struct hknpMotionCinfo
{
	hknpMotionPropertiesId m_motionPropertiesId;
	hkBool m_enableDeactivation;
	float m_inverseMass;
	float m_massFactor;
	float m_maxLinearAccelerationDistancePerStep;
	float m_maxRotationToPreventTunneling;
	hkVector4f m_inverseInertiaLocal;
	hkVector4f m_centerOfMassWorld;
	hkQuaternionf m_orientation;
	hkVector4f m_linearVelocity;
	hkVector4f m_angularVelocity;
};
struct hknpCollisionDispatchType
{
	enum Enum {};
};
class hknpShape : public hkReferencedObject
{
public:
	enum FlagsEnum {};
	hkFlags<hknpShape::FlagsEnum,unsigned short> m_flags;
	unsigned char m_numShapeKeyBits;
	hkEnum<hknpCollisionDispatchType::Enum,unsigned char> m_dispatchType;
	float m_convexRadius;
	unsigned __int64 m_userData;
	hkRefCountedProperties* m_properties;
	unsigned char pad_0028[0x8];
};
class hknpConstraintCinfo
{
public:
	hkRefPtr<hkpConstraintData> m_constraintData;
	hknpBodyId m_bodyA;
	hknpBodyId m_bodyB;
	hkFlags<hknpConstraint::FlagsEnum,unsigned char> m_flags;
};
namespace hkBlockStreamBase {
	class Writer
	{
	public:
		hkBlockStreamBase::Stream* m_blockStream;
		hkBlockStreamBase::Block* m_currentBlock;
		int m_currentByteLocation;
		int m_currentBlockNumElems;
		hkThreadLocalBlockStreamAllocator* m_tlAllocator;
		hkBool m_finalized;
		int m_accessSize;
	};
}
template<> class hkBlockStream<unsigned char> : public hkBlockStreamBase::Stream
{
public:
	class Writer;
	class Writer : public hkBlockStreamBase::Writer
	{
	public:
	};
};
namespace hkBlockStreamBase {
	class LinkedRange : public hkBlockStreamBase::Range
	{
	public:
		hkBlockStreamBase::LinkedRange* m_next;
		unsigned char pad_0018[0x8];
	};
}
class hknpCsJacRange : public hkBlockStreamBase::LinkedRange
{
public:
	unsigned char m_solverId;
	unsigned char pad_0021[0xf];
};
class hknpCsJacAndTempsRange : public hknpCsJacRange
{
public:
	hkBlockStreamBase::Range m_tempsRange;
};
class hknpCsAtomJacRange : public hknpCsJacAndTempsRange
{
public:
};
template<> class hknpGrid<hknpCsAtomJacRange>
{
public:
	hkArray<hknpCsAtomJacRange,hkContainerHeapAllocator> m_entries;
};
class hknpCsAtomJacGrid : public hknpGrid<hknpCsAtomJacRange>
{
public:
};
class hknpCsContactJacWriter : public hkBlockStream<unsigned char>::Writer
{
public:
	struct SolveStateInfo;
	struct SolveStateInfo
	{
		int totalBytes;
		int maxNumPoints;
	};
	hknpCsContactJacWriter::SolveStateInfo m_solveStateInfo;
};
class hknpCsContactJacRange : public hknpCsJacAndTempsRange
{
public:
	hknpCsContactJacWriter::SolveStateInfo m_solveStateInfo;
	unsigned char pad_0048[0x8];
};
template<> class hknpGrid<hknpCsContactJacRange>
{
public:
	hkArray<hknpCsContactJacRange,hkContainerHeapAllocator> m_entries;
};
class hknpCsContactJacGrid : public hknpGrid<hknpCsContactJacRange>
{
public:
};
class hknpSolverData : public hkBaseObject
{
public:
	struct ThreadData;
	unsigned char pad_0008[0x8];
	hknpCsContactJacGrid m_jacMovingGrid;
	hknpCsContactJacGrid m_jacFixedGrid;
	hknpCsAtomJacGrid m_jacConstraintsGrid;
	hkBlockStream<unsigned char> m_contactSolverTempsStream;
	hkArray<hknpSolverData::ThreadData,hkContainerHeapAllocator> m_threadData;
	hknpSimulationContext* m_simulationContext;
	unsigned char pad_0158[0x8];
};
template<> class hkBlockStream<hkCommand> : public hkBlockStreamBase::Stream
{
public:
	class Writer;
};
class hknpCollisionCacheRange : public hkBlockStreamBase::Range
{
public:
};
class hknpDeactivatedIsland
{
public:
	struct ActivationInfo;
	hknpCollisionCacheRange m_inactiveCaches;
	hknpCollisionCacheRange m_inactiveChildCaches;
	hkArray<hknpBodyId,hkContainerHeapAllocator> m_bodyIds;
	hkArray<hknpDeactivatedIsland::ActivationInfo,hkContainerHeapAllocator> m_activationListeners;
	hkArray<hknpBodyIdPair,hkContainerHeapAllocator> m_bodyPairsWithoutCache;
	hkHandle<unsigned short,65535,hknpIslandIdDiscriminant> m_islandId;
	hkHandle<unsigned short,65535,hknpIslandIdDiscriminant> m_nextConnectedIslandId;
	hkHandle<unsigned short,65535,hknpIslandIdDiscriminant> m_headConnectedIslandId;
	unsigned short m_garbageIndex;
	hkBool m_useExclusiveCacheRanges;
	hkBool m_isMarkedForActivation;
};
struct hknpBodyIdPair
{
	hknpBodyId m_bodyA;
	hknpBodyId m_bodyB;
};
struct hknpIslandIdDiscriminant
{
};

struct hkl_ReadCheck
{
    hknpThreadSafetyCheck* m_check;
    hkl_ReadCheck(const hknpThreadSafetyCheck* check) : m_check(const_cast<hknpThreadSafetyCheck*>(check)) { m_check->acquireReadAccess(); }
    ~hkl_ReadCheck() throw() { m_check->releaseReadAccess(); }
};

void hknpDeactivationManager::markIslandsForActivationFromNewPairs(hkBlockStream<hknpBodyIdPair>::Reader * newPairsReader)
{
    hknpWorld* const world = m_world;
    const hknpBodyIdPair* pair = (const hknpBodyIdPair*)newPairsReader->m_currentByteLocation;
    while (pair)
    {
        hknpBodyId idA = pair->m_bodyA;

        const hknpBody* bodyA;
        {
            hkl_ReadCheck readCheck(&world->m_threadSafetyCheck);
            bodyA = &world->m_bodyManager.m_bodies[idA.value()];
        }
        hknpBodyId idB = pair->m_bodyB;
        const hknpBody* bodyB;
        {
            hkl_ReadCheck readCheck(&world->m_threadSafetyCheck);
            bodyB = &world->m_bodyManager.m_bodies[idB.value()];
        }
        if (0 == (bodyA->m_flags.get() & 9))
        {
            hkHandle<unsigned short,65535,hknpIslandIdDiscriminant> id = m_deactivatedIslands[(unsigned short)bodyA->m_indexIntoActiveListOrDeactivatedIslandId]->m_headConnectedIslandId;
            do
            {
                hknpDeactivatedIsland* island = m_deactivatedIslands[id.value()];
                if (!island->m_isMarkedForActivation)
                {
                    island->m_isMarkedForActivation = true;
                    m_islandsMarkedForActivation.pushBack(id);
                }
                id = island->m_nextConnectedIslandId;
            } while (id.value() != 0xffff);
        }
        if (0 == (bodyB->m_flags.get() & 9))
        {
            hkHandle<unsigned short,65535,hknpIslandIdDiscriminant> id = m_deactivatedIslands[(unsigned short)bodyB->m_indexIntoActiveListOrDeactivatedIslandId]->m_headConnectedIslandId;
            do
            {
                hknpDeactivatedIsland* island = m_deactivatedIslands[id.value()];
                if (!island->m_isMarkedForActivation)
                {
                    island->m_isMarkedForActivation = true;
                    m_islandsMarkedForActivation.pushBack(id);
                }
                id = island->m_nextConnectedIslandId;
            } while (id.value() != 0xffff);
        }
        if (--newPairsReader->m_numElementsToReadInThisBlock > 0)
        {
            const char* p = newPairsReader->m_currentByteLocation + 8;
            newPairsReader->m_currentByteLocation = p;
            pair = (const hknpBodyIdPair*)p;
        }
        else
        {
            pair = (const hknpBodyIdPair*)newPairsReader->advanceToNewBlock();
        }
    }
}
}   // namespace ns_hknpDeactivationManager_markIslandsForActivationFromNewPairs
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141756030  Havok/physics/physics/dynamics/simulation/deactivation/hknpDeactivationManager.cpp:279
struct IslandEntry
{
    uint64_t value;
};

struct Manager
{
    uint8_t unknown000[0x18];
    void** table;
    uint8_t unknown020[0x38];
    uint16_t* indices;
    int32_t outerCount;
    uint8_t unknown064[0x4];
    IslandEntry* islands;
    int32_t innerCount;
};

bool hknpDeactivationManager_isNewlyDeactivatedIslandScheduledForActivation(Manager* object)
{
    int64_t outerCount = object->outerCount;
    int64_t outerIndex = 0;
    if (outerCount > 0)
    {
        int64_t innerCount = object->innerCount;
        do
        {
            int64_t innerIndex = 0;
            if (innerCount > 0)
            {
                uint16_t index = object->indices[outerIndex];
                void* target = object->table[index];
                IslandEntry* islands = object->islands;
                do
                {
                    if (islands->value == (uint64_t)target)
                        return true;
                    ++innerIndex;
                    ++islands;
                } while (innerIndex < innerCount);
            }
            ++outerIndex;
        } while (outerIndex < outerCount);
    }
    return false;
}

// @f4 0x1417565f0  Havok/physics/physics/dynamics/simulation/deactivation/hknpDeactivationManager.cpp:616
namespace ns_hknpDeactivationManager_moveActivatedCaches {
struct hknpBodyId {
  int m_value;
};
class hkBlockStreamBase {
public:
  class Stream {
  public:
    void fixupConsumedBlocks(hkThreadLocalBlockStreamAllocator *__restrict);
  };
};
template <class T> class hkBlockStream : public hkBlockStreamBase::Stream {};
class hknpCollisionCacheStream : public hkBlockStreamBase::Stream {};
class hknpCollisionCacheRange {
  void *block;
  int start, count;
};
struct hknpEventDispatcher {
  struct Entry {
    unsigned short m_nextEntry, m_eventType;
    size_t m_signal;
  };
  char dispatchState[56];
  hkArray<Entry> m_entryPool;
  hkArray<unsigned short> m_bodyToEntryMap;
  bool hasActivationSignal(hknpBodyId id) const {
    if ((unsigned)id.m_value < (unsigned)m_bodyToEntryMap.getSize()) {
      unsigned short index = m_bodyToEntryMap[id.m_value];
      while (index != 0xffff) {
        const Entry &entry = m_entryPool[index];
        if (entry.m_eventType == 11)
          return (entry.m_signal & ~size_t(3)) != 0;
        index = entry.m_nextEntry;
      }
    }
    return false;
  }
};
struct hknpCollisionCacheManager {
  char streams[1792];
  hknpCollisionCacheStream m_inactiveChildCacheStream;
};
struct WorldReadAccess {
  hknpThreadSafetyCheck &owner;
  WorldReadAccess(hknpThreadSafetyCheck &check) : owner(check) {
    owner.acquireReadAccess();
  }
  ~WorldReadAccess() { owner.releaseReadAccess(); }
};
class hknpWorld {
public:
  char simulationState[496];
  hknpCollisionCacheManager *m_collisionCacheManager;
  char worldState[1608 - 504];
  hknpEventDispatcher *m_eventDispatcher;
  char eventState[1680 - 1616];
  hknpThreadSafetyCheck m_threadSafetyCheck;
  hknpEventDispatcher *getEventDispatcher() {
    WorldReadAccess access(m_threadSafetyCheck);
    return m_eventDispatcher;
  }
};
struct hknpBodyActivationEvent {
  unsigned short m_sizePaddedTo16;
  unsigned char m_filterBits, m_primaryType;
  unsigned short m_secondaryType;
  hknpBodyId m_bodyId;
  bool m_activated;
  hknpBodyActivationEvent(hknpBodyId id)
      : m_sizePaddedTo16(16), m_filterBits(0), m_primaryType(3),
        m_secondaryType(11), m_bodyId(id), m_activated(true) {}
};
class hkBlockStreamCommandWriter {
public:
  virtual ~hkBlockStreamCommandWriter();
  virtual void slot1();
  virtual void getClassType();
  virtual void deleteThisReferencedObject();
  virtual void exec(const hknpBodyActivationEvent &);
};
class hknpSimulationThreadContext {
public:
  char collisionState[624];
  hkThreadLocalBlockStreamAllocator *m_tempAllocator, *m_heapAllocator;
  char commandState[928 - 640];
  hkBlockStreamCommandWriter *m_commandWriter;
};
extern void hknpCollisionCacheManager_filterBodyPairs(hknpWorld *, void *);
extern void hknpCollisionCacheManager_appendBodyPairsToStream(hkThreadLocalBlockStreamAllocator *, void *, void *);
extern void activateCollisionCacheRange(const hknpSimulationThreadContext &,
                          const hknpCollisionCacheRange &,
                          hknpCollisionCacheStream *,
                          hknpCollisionCacheStream *,
                          hknpCollisionCacheStream *,
                          hkArray<hknpCollisionCacheRange> *);
class hknpDeactivationManager {
  hknpWorld *m_world;
  char islandState[144];
  hkArray<hknpBodyId> m_newActivatedBodyIds;
  hkArray<hknpBodyIdPair> m_activatedBodyPairsWithoutCache;
  hkArray<hknpCollisionCacheRange> m_newActivatedCacheRanges;

public:
  void moveActivatedCaches(const hknpSimulationThreadContext &,
                           hknpCollisionCacheStream *,
                           hknpCollisionCacheStream *,
                           hkBlockStream<hknpBodyIdPair> *,
                           hkArray<hknpCollisionCacheRange> *);
};
// src: PC_PDB_2019 0x1417565f0
void hknpDeactivationManager::moveActivatedCaches(
    const hknpSimulationThreadContext &tl,
    hknpCollisionCacheStream *activatedCacheStreamOut,
    hknpCollisionCacheStream *activatedChildCacheStreamOut,
    hkBlockStream<hknpBodyIdPair> *activatedBodyPairStreamOut,
    hkArray<hknpCollisionCacheRange> *activatedCacheRangesOut) {
  if (m_newActivatedBodyIds.getSize()) {
    hknpBodyId global = {0};
    bool all = m_world->getEventDispatcher()->hasActivationSignal(global);
    int count = m_newActivatedBodyIds.getSize();
    for (int i = 0; i < count; ++i) {
      if (all || m_world->getEventDispatcher()->hasActivationSignal(
                     m_newActivatedBodyIds[i])) {
        hknpBodyActivationEvent event(m_newActivatedBodyIds[i]);
        tl.m_commandWriter->exec(event);
      }
    }
    m_newActivatedBodyIds.clear();
  }
  hknpCollisionCacheManager_filterBodyPairs(m_world, &m_activatedBodyPairsWithoutCache);
  if (m_activatedBodyPairsWithoutCache.getSize()) {
    hknpCollisionCacheManager_appendBodyPairsToStream(tl.m_tempAllocator, &m_activatedBodyPairsWithoutCache,
                  activatedBodyPairStreamOut);
    m_activatedBodyPairsWithoutCache.clear();
  }
  int count = m_newActivatedCacheRanges.getSize();
  for (int i = 0; i < count; ++i)
    activateCollisionCacheRange(tl, m_newActivatedCacheRanges[i],
                  &m_world->m_collisionCacheManager->m_inactiveChildCacheStream,
                  activatedCacheStreamOut, activatedChildCacheStreamOut,
                  activatedCacheRangesOut);
  m_newActivatedCacheRanges.clear();
  m_world->m_collisionCacheManager->m_inactiveChildCacheStream
      .fixupConsumedBlocks(tl.m_heapAllocator);
}
}   // namespace ns_hknpDeactivationManager_moveActivatedCaches

// @f4 0x141756870  Havok/physics/physics/dynamics/simulation/deactivation/hknpDeactivationManager.cpp:748
namespace ns_hknpDeactivationManager_garbageCollectInactiveCaches {
// hknpDeactivationManager::garbageCollectInactiveCaches: compacts the collision caches of the inactive islands. When
// enough garbage has built up (or when forced), it walks the inactive islands, copies each island's caches and child
// caches to the end of the two inactive streams (or moves an island's exclusive ranges there), then frees the blocks
// in front of the first island that still holds caches, or resets a stream that holds none.
// src: PC_PDB_2019 0x141756870 (function name, parameter and local names)
// src: PDB 1.10.155 (hknp class, member and method names, layouts)


// src: Havok 2014.1.0 SDK, Common/Base/Container/BlockStream/hkBlockStreamBaseBlock.h, hkBlockStreamBaseStream.h,
// hkBlockStreamBaseIterators.h, hkBlockStreamBaseRange.h and their .inl files
namespace hkBlockStreamBase
{
    class Stream;
    class Range;

    struct Block
    {
    public:
        enum
        {
            BLOCK_TOTAL_SIZE = 1024 * 4,
            BLOCK_HEADER_SIZE = 32,
            BLOCK_DATA_SIZE = BLOCK_TOTAL_SIZE - BLOCK_HEADER_SIZE,
            BLOCK_ALIGNMENT = 128,
        };

        typedef hkUint16 CountType;

        __forceinline void* begin();

    protected:
        hkUint32 m_numElementsAndBytesUsed;

    public:
        int m_blockIndexInStream;
        Block* m_next;
        hkBlockStreamAllocator* m_allocator;
        Stream* m_blockStream;
        hkUint8 m_data[BLOCK_DATA_SIZE];
    };

    class Stream
    {
    public:
        typedef hkThreadLocalBlockStreamAllocator Allocator;

        friend class Reader;
        friend class Writer;
        friend class Range;

        enum { INPLACE_PBLOCK_STORAGE = 24 };

    public:
        void reset(Allocator* __restrict tlAllocator);
        void freeAllBlocksBeforeRange(Allocator* __restrict tlAllocator, const Range* range);
        void moveExclusiveRangeToBack(Allocator* __restrict tlAllocator, const Range* rangeInOut);

        __forceinline int getTotalNumElems() const;

    protected:
        hkBlockStreamAllocator* m_allocator;
        int m_numTotalElements;
        Stream* m_blockStreamPpu;
        hkBool m_partiallyFreed;
        hkBool m_zeroNewBlocks;
        hkBool m_isLocked;
        hkBool m_spuWronglySentConsumedBlockStreamBack;

    private:
        hkInplaceArrayAligned16<Block*, INPLACE_PBLOCK_STORAGE> m_blocks;
    };

    class Reader
    {
    public:
        __forceinline Reader();
        __forceinline ~Reader();

        void setToRange(const Range* range);

    protected:
        __forceinline const void* advanceAndAccessNext(int thisElemSize);
        __forceinline const void* access();
        const void* advanceToNewBlock();

    protected:
        friend class Range;

        const Block* m_currentBlock;
        const char* m_currentByteLocation;
        int m_numElementsToReadInOtherBlocks;
        int m_numElementsToReadInThisBlock;
    };

    class Writer
    {
    public:
        friend class Range;

    public:
        __forceinline Writer();
        __forceinline ~Writer();

        void setToEndOfStream(Stream::Allocator* allocator, Stream* blockStreamPpu);

        __forceinline void advance(int numBytes);

        void finalize();

    public:
        __forceinline void* reserveBytes(int numBytes);

    protected:
        void* allocateAndAccessNewBlock();

    public:
        Stream* m_blockStream;

    protected:
        Block* m_currentBlock;
        int m_currentByteLocation;
        int m_currentBlockNumElems;
        Stream::Allocator* m_tlAllocator;
        hkBool m_finalized;
        int m_accessSize;
    };

    class Range
    {
    public:
        __forceinline int getNumElements() const { return m_numElements; }
        __forceinline bool isEmpty() const;
        __forceinline void setStartPoint(const Writer* __restrict writer);
        void setEndPoint(const Writer* __restrict it);

    public:
        Block* m_startBlock;
        Block::CountType m_startByteLocation;
        Block::CountType m_startBlockNumElements;
        int m_numElements;
    };

    __forceinline void* Block::begin()
    {
        return m_data;
    }

    __forceinline int Stream::getTotalNumElems() const
    {
        return m_numTotalElements;
    }

    __forceinline Reader::Reader() {}
    __forceinline Reader::~Reader() {}

    __forceinline const void* Reader::advanceAndAccessNext(int thisElemSize)
    {
        m_numElementsToReadInThisBlock = m_numElementsToReadInThisBlock - 1;
        if (m_numElementsToReadInThisBlock > 0)
        {
            const char* nextLocation = hkAddByteOffsetConst(m_currentByteLocation, thisElemSize);
            m_currentByteLocation = nextLocation;
            return nextLocation;
        }
        else
        {
            const void* data = advanceToNewBlock();
            return data;
        }
    }

    __forceinline const void* Reader::access()
    {
        return m_currentByteLocation;
    }

    __forceinline Writer::Writer()
    {
        m_blockStream = 0;
    }

    __forceinline Writer::~Writer() {}

    __forceinline void Writer::advance(int numBytes)
    {
        int nextLocation = m_currentByteLocation + numBytes;
        int numElements = m_currentBlockNumElems + 1;
        m_currentByteLocation = nextLocation;
        m_currentBlockNumElems = numElements;
    }

    __forceinline void* Writer::reserveBytes(int numBytes)
    {
        int nextLocation = m_currentByteLocation + numBytes;
        if (nextLocation <= Block::BLOCK_DATA_SIZE)
        {
            return hkAddByteOffset(m_currentBlock->begin(), m_currentByteLocation);
        }
        else
        {
            return allocateAndAccessNewBlock();
        }
    }

    __forceinline bool Range::isEmpty() const
    {
        return m_numElements == 0;
    }

    __forceinline void Range::setStartPoint(const Writer* __restrict writer)
    {
        Block* currentBlock = writer->m_currentBlock;
        Block::CountType startByteLocation = Block::CountType(writer->m_currentByteLocation);
        Block::CountType startBlockNumElements = Block::CountType(writer->m_currentBlockNumElems);
        int numElements = -(writer->m_blockStream->m_numTotalElements + writer->m_currentBlockNumElems);
        m_startBlock = currentBlock;
        m_startByteLocation = startByteLocation;
        m_startBlockNumElements = startBlockNumElements;
        m_numElements = numElements;
    }
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/BlockStream/hkBlockStream.h and .inl
template <typename T>
class hkBlockStream : public hkBlockStreamBase::Stream
{
public:
    class Writer : public hkBlockStreamBase::Writer
    {
    public:
        __forceinline T* reserve(int numBytes);
    };

    class Reader : public hkBlockStreamBase::Reader
    {
    public:
        __forceinline const T* advanceAndAccessNext(int thisElemSize);
        __forceinline const T* advanceAndAccessNext(const T* __restrict data);
        __forceinline const T* access();
    };
};

template <typename T>
__forceinline T* hkBlockStream<T>::Writer::reserve(int numBytes)
{
    return (T*)hkBlockStreamBase::Writer::reserveBytes(numBytes);
}

template <typename T>
__forceinline const T* hkBlockStream<T>::Reader::advanceAndAccessNext(int thisElemSize)
{
    return (const T*)hkBlockStreamBase::Reader::advanceAndAccessNext(thisElemSize);
}

template <typename T>
__forceinline const T* hkBlockStream<T>::Reader::access()
{
    return (T*)hkBlockStreamBase::Reader::access();
}

template <typename T>
__forceinline const T* hkBlockStream<T>::Reader::advanceAndAccessNext(const T* __restrict data)
{
    return advanceAndAccessNext(data->getSizeInBytes());
}

class hknpSimulationThreadContext;
class hknpCollisionCacheWriter;
class hknpCollisionCacheStream;
class hknpInternalCollideSharedData;
class hknpCsContactJacInjector;
class hknpJacobianConsumer;
struct hknpCollideTimers;


// src: PDB 1.10.155 (members, getSizeInBytes, moveChildCachesWithoutConsuming and its parameters)
struct hknpCollisionCache
{
    int getSizeInBytes() const { return m_sizeDiv16 << 4; }
    void moveChildCachesWithoutConsuming(const hknpSimulationThreadContext& tl, hknpCollisionCacheWriter* childCacheWriter);

    hkUint8 unknown000[0x8];
    hkUint8 m_type;
    hkUint8 m_sizeDiv16;
    hkUint8 unknown00a[0x6];
};

// src: PDB 1.10.155 (base)
struct hknpCompositeCollisionCache : public hknpCollisionCache
{
    hkUint8 unknown010[0x40];
};

// src: PDB 1.10.155 (base)
class hknpCollisionCacheStream : public hkBlockStream<hknpCollisionCache>
{
};

// src: PDB 1.10.155 (base)
class hknpCollisionCacheWriter : public hkBlockStream<hknpCollisionCache>::Writer
{
};

// src: PDB 1.10.155 (base)
class hknpCollisionCacheReader : public hkBlockStream<hknpCollisionCache>::Reader
{
};

// src: PDB 1.10.155 (base)
class hknpCollisionCacheRange : public hkBlockStreamBase::Range
{
};

// src: PDB 1.10.155 (the destructor in slot 0, collide, destructCollisionCache, destructAndKillJacobian, member)
class hknpCollisionDetector
{
public:
    virtual ~hknpCollisionDetector();
    virtual void collide(const hknpSimulationThreadContext&, const hknpModifierSharedData&, hknpCdBody*, const hknpShape*, hknpCdBody*, const hknpShape*, hknpCollisionCache*, hknpCsContactJacInjector*);
    virtual void destructCollisionCache(const hknpSimulationThreadContext&, const hknpModifierSharedData&, hknpCollisionCache*, hknpCollisionCacheStream*, hknpCollisionCacheStream*, hknpCdBodyBase*, hknpCdBodyBase*, hknpCollisionCacheDestructReason::Enum) = 0;
    virtual void destructAndKillJacobian(const hknpSimulationThreadContext&, const hknpModifierSharedData&, hknpCollisionCache*, hknpCollisionCacheStream*, hknpCollisionCacheStream*, hknpCdBodyBase*, hknpCdBodyBase*, hknpCollisionCacheDestructReason::Enum) = 0;

    hkUint32 m_useChildCaches;
};

// src: PDB 1.10.155 (base, collideWithChildren, moveAndConsumeChildCachesZeroJacobianPointers,
// moveChildCachesWithoutConsuming)
class hknpCompositeCollisionDetector : public hknpCollisionDetector
{
public:
    virtual void collideWithChildren(const hknpSimulationThreadContext&, const hknpInternalCollideSharedData&, hknpCdBody*, const hknpShape*, hknpCdBody*, const hknpShape*, hknpCompositeCollisionCache*, hknpCollisionCacheStream*, hknpCollisionCacheStream*, hknpCollisionCacheWriter*, hknpJacobianConsumer*, hknpCsContactJacInjector*, hknpCollideTimers*) = 0;
    virtual void moveAndConsumeChildCachesZeroJacobianPointers(const hknpSimulationThreadContext&, hknpCompositeCollisionCache*, hknpCollisionCacheStream*, hknpCollisionCacheStream*, hknpCollisionCacheWriter*);
    virtual void moveChildCachesWithoutConsuming(const hknpSimulationThreadContext&, hknpCompositeCollisionCache*, hknpCollisionCacheWriter*);
};

// src: PDB 1.10.155 (member)
class hknpModifierManager
{
public:
    hkUint8 unknown000[0x5A8];
    hknpCollisionDetector* m_collisionDetectors[8];
    hkUint8 unknown5e8[0x30];
};

// src: PDB 1.10.155 (members)
class hknpSimulationThreadContext
{
public:
    hkUint8 unknown000[0x30];
    hkPadSpu<hknpModifierManager*> m_modifierManager;
    hkUint8 unknown038[0x240];
    hkPadSpu<hkThreadLocalBlockStreamAllocator*> m_heapAllocator;
    hkUint8 unknown280[0x160];
};

inline void hknpCollisionCache::moveChildCachesWithoutConsuming(const hknpSimulationThreadContext& tl, hknpCollisionCacheWriter* childCacheWriter)
{
    hknpCollisionDetector* detector = tl.m_modifierManager->m_collisionDetectors[m_type];
    if (detector->m_useChildCaches)
    {
        static_cast<hknpCompositeCollisionDetector*>(detector)->moveChildCachesWithoutConsuming(tl, static_cast<hknpCompositeCollisionCache*>(this), childCacheWriter);
    }
}

typedef hkHandle<hkUint16, 0xFFFF, hknpIslandIdDiscriminant> hknpIslandId;

// src: PDB 1.10.155 (members)
class hknpDeactivatedIsland
{
public:
    hknpCollisionCacheRange m_inactiveCaches;
    hknpCollisionCacheRange m_inactiveChildCaches;
    hkUint8 unknown020[0x36];
    hkUint16 m_garbageIndex;
    hkBool m_useExclusiveCacheRanges;
    hkUint8 unknown059[0x7];
};

// src: PDB 1.10.155 (members)
class hknpDeactivationManager
{
public:
    void garbageCollectInactiveCaches(const hknpSimulationThreadContext& tl, hknpCollisionCacheStream* inactiveStreamInOut, hknpCollisionCacheStream* inactiveChildStreamInOut, bool forceGarbageCollection);

    hkUint8 unknown000[0x18];
    hkArray<hknpDeactivatedIsland*> m_deactivatedIslands;
    hkUint8 unknown028[0x50];
    hkArray<hknpIslandId> m_inactiveIslands;
    int m_totalGarbage;
    int m_garbageIterator;
    int m_garbageIteratorEnd;
    hkUint8 unknown094[0x34];
};

// src: PC_PDB_2019 0x141756870
void hknpDeactivationManager::garbageCollectInactiveCaches(const hknpSimulationThreadContext& tl, hknpCollisionCacheStream* inactiveStreamInOut, hknpCollisionCacheStream* inactiveChildStreamInOut, bool forceGarbageCollection)
{
    int numCachesCopied = 0;

    if (m_garbageIterator == -1)
    {
        // Start a new pass only with at least 64 garbage caches, making up at least a tenth of the stream.
        if (m_totalGarbage < 64 && !forceGarbageCollection)
        {
            return;
        }
        if (m_totalGarbage * 100 < inactiveStreamInOut->getTotalNumElems() * 10 && !forceGarbageCollection)
        {
            return;
        }
        m_totalGarbage = 0;
        m_garbageIterator = 0;
        m_garbageIteratorEnd = m_inactiveIslands.getSize();
    }

    if (m_garbageIterator >= m_garbageIteratorEnd)
    {
        // The pass is done: drop the islands it visited from the front of the list.
        m_garbageIterator = -1;
        if (m_garbageIteratorEnd > 0)
        {
            m_inactiveIslands.removeAtAndCopy(0, m_garbageIteratorEnd);
            m_garbageIteratorEnd = 0;
        }
        return;
    }

    hknpCollisionCacheWriter dstWriter;
    dstWriter.setToEndOfStream(tl.m_heapAllocator, inactiveStreamInOut);
    hknpCollisionCacheWriter dstChildWriter;
    dstChildWriter.setToEndOfStream(tl.m_heapAllocator, inactiveChildStreamInOut);

    while (m_garbageIterator < m_garbageIteratorEnd)
    {
        // Copy at most 16 caches per call, unless forced.
        if (!forceGarbageCollection && numCachesCopied >= 16)
        {
            break;
        }

        hknpIslandId islandId = m_inactiveIslands[m_garbageIterator++];
        if (!islandId.isValid())
        {
            continue;
        }

        hknpDeactivatedIsland* island = m_deactivatedIslands[islandId.value()];
        if (island->m_useExclusiveCacheRanges)
        {
            dstWriter.finalize();
            dstChildWriter.finalize();
            inactiveStreamInOut->moveExclusiveRangeToBack(tl.m_heapAllocator, &island->m_inactiveCaches);
            inactiveChildStreamInOut->moveExclusiveRangeToBack(tl.m_heapAllocator, &island->m_inactiveChildCaches);
            dstWriter.setToEndOfStream(tl.m_heapAllocator, inactiveStreamInOut);
            dstChildWriter.setToEndOfStream(tl.m_heapAllocator, inactiveChildStreamInOut);
        }
        else
        {
            hknpCollisionCacheReader srcReader;
            srcReader.setToRange(&island->m_inactiveCaches);

            island->m_inactiveCaches.setStartPoint(&dstWriter);
            island->m_inactiveChildCaches.setStartPoint(&dstChildWriter);

            for (const hknpCollisionCache* src = srcReader.access(); src; src = srcReader.advanceAndAccessNext(src))
            {
                const int size = src->getSizeInBytes();
                hknpCollisionCache* dst = dstWriter.reserve(size);
                hkString::memCpy16NonEmpty(dst, src, size >> 4);
                dst->moveChildCachesWithoutConsuming(tl, &dstChildWriter);
                dstWriter.advance(size);
            }

            island->m_inactiveCaches.setEndPoint(&dstWriter);
            island->m_inactiveChildCaches.setEndPoint(&dstChildWriter);
        }

        island->m_garbageIndex = hkUint16(m_inactiveIslands.getSize() - m_garbageIteratorEnd);
        m_inactiveIslands.pushBack(islandId);
        numCachesCopied += island->m_inactiveCaches.getNumElements() + island->m_inactiveChildCaches.getNumElements();
    }

    dstWriter.finalize();
    dstChildWriter.finalize();

    // Free the blocks in front of the first island still holding caches; a stream with none left is reset.
    bool freedCaches = false;
    bool freedChildCaches = false;
    for (int i = m_garbageIterator; i < m_inactiveIslands.getSize(); i++)
    {
        hknpIslandId islandId = m_inactiveIslands[i];
        if (!islandId.isValid())
        {
            continue;
        }

        hknpDeactivatedIsland* island = m_deactivatedIslands[islandId.value()];
        if (!freedCaches && !island->m_inactiveCaches.isEmpty())
        {
            inactiveStreamInOut->freeAllBlocksBeforeRange(tl.m_heapAllocator, &island->m_inactiveCaches);
            freedCaches = true;
            if (freedChildCaches)
            {
                break;
            }
        }
        if (!freedChildCaches && !island->m_inactiveChildCaches.isEmpty())
        {
            inactiveChildStreamInOut->freeAllBlocksBeforeRange(tl.m_heapAllocator, &island->m_inactiveChildCaches);
            freedChildCaches = true;
            if (freedCaches)
            {
                break;
            }
        }
    }

    if (!freedCaches)
    {
        inactiveStreamInOut->reset(tl.m_heapAllocator);
    }
    if (!freedChildCaches)
    {
        inactiveChildStreamInOut->reset(tl.m_heapAllocator);
    }
}
}   // namespace ns_hknpDeactivationManager_garbageCollectInactiveCaches

// @f4 0x141756d60  Havok/physics/physics/dynamics/simulation/deactivation/hknpDeactivationManager.cpp:733
namespace ns_hknpDeactivationManager_garbageCollectAllInactiveCaches {
class hknpCollisionCacheStream;

struct hknpDeactivationManager;

struct hknpDeactivationManager
{
    // src: PC_PDB_2019 0x141756870
    void garbageCollectInactiveCaches(const hknpSimulationThreadContext&, hknpCollisionCacheStream*, hknpCollisionCacheStream*, bool);

    void garbageCollectAllInactiveCaches(const hknpSimulationThreadContext&, hknpCollisionCacheStream*, hknpCollisionCacheStream*);

    uint8_t unknown000[0x8c];
    int m_garbageIterator;
};

// src: PC_PDB_2019 0x141756d60 (function name)
// src: PDB 1.10.155 (parameter names, class names, member names)
void hknpDeactivationManager::garbageCollectAllInactiveCaches(const hknpSimulationThreadContext& tl, hknpCollisionCacheStream* inactiveStreamInOut, hknpCollisionCacheStream* inactiveChildStreamInOut)
{
    int value;

    value = this->m_garbageIterator;
    while (value != -1)
    {
        garbageCollectInactiveCaches(tl, inactiveStreamInOut, inactiveChildStreamInOut, true);
        value = this->m_garbageIterator;
    }
    garbageCollectInactiveCaches(tl, inactiveStreamInOut, inactiveChildStreamInOut, true);
}
}   // namespace ns_hknpDeactivationManager_garbageCollectAllInactiveCaches

// @f4 0x1417574e0  Havok/physics/physics/dynamics/simulation/deactivation/hknpDeactivationManager.cpp:884
namespace ns_hknpDeactivationManager_connectDeactivatedIslands {

typedef hkHandle<unsigned int, 0x7fffffff, hknpConstraintIdDiscriminant> hknpConstraintId;

namespace hknpModifier
{
    struct ConstraintSolverCallbackInput
    {
        hknpConstraintId m_constraintId;   // 0x00
        uint16_t m_immediateId;    // 0x04
    };
}

struct _RTL_CRITICAL_SECTION_DEBUG;
struct _RTL_CRITICAL_SECTION
{
    _RTL_CRITICAL_SECTION_DEBUG* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned long long SpinCount;
};

class hkCriticalSection
{
public:
    _RTL_CRITICAL_SECTION m_section;
};

struct hknpThreadSafetyCheck
{
    struct State
    {
        unsigned int m_numReaders : 5;
        unsigned int m_numWriters : 3;
        unsigned int m_writerThreadId : 24;
    };
    State m_state;
    hkCriticalSection m_criticalSection;
    hkBool m_enabled;

    void acquireReadAccess();
    void releaseReadAccess();
    void acquireWriteAccess();
    void releaseWriteAccess();

    template <int MODE>
    struct Accessor {
        hknpThreadSafetyCheck& m_owner;
        explicit Accessor(hknpThreadSafetyCheck& owner) : m_owner(owner) { if (MODE) m_owner.acquireWriteAccess(); else m_owner.acquireReadAccess(); }
        ~Accessor() { if (MODE) m_owner.releaseWriteAccess(); else m_owner.releaseReadAccess(); }
    };
};

class hkpConstraintData;
class hkpConstraintAtom;
struct hknpConstraint
{
    unsigned int m_bodyIdA;
    unsigned int m_bodyIdB;
    hkpConstraintData* m_data;
    hknpConstraintId m_id;
    unsigned short m_immediateId;
    unsigned char m_flags;
    unsigned char m_type;
    const hkpConstraintAtom* m_atoms;
    unsigned short m_sizeOfAtoms;
    unsigned short m_sizeOfSchemas;
    unsigned char m_numSolverResults;
    unsigned char m_numSolverElemTemps;
    unsigned short m_runtimeSize;
    void* m_runtime;
    unsigned long long m_userData;
};

class hkBlockStreamAllocator;
class hkCommand;

class hkBlockStreamBase
{
public:
    class Block;
    class Range
    {
    public:
        Block* m_startBlock;
        unsigned short m_startByteLocation;
        unsigned short m_startBlockNumElements;
        int m_numElements;
    };
    class Stream
    {
    public:
        hkBlockStreamAllocator* m_allocator;
        int m_numTotalElements;
        Stream* m_blockStreamPpu;
        hkBool m_partiallyFreed;
        hkBool m_zeroNewBlocks;
        hkBool m_isLocked;
        hkBool m_spuWronglySentConsumedBlockStreamBack;
        hkInplaceArrayAligned16<Block*, 24, hkContainerHeapAllocator> m_blocks;
    };
};

template <class T> class hkBlockStream : public hkBlockStreamBase::Stream {};

struct hknpWorldSignals {
    struct WorldDestroyedSignal : hkSignal {};
    WorldDestroyedSignal m_worldDestroyed;
    struct WorldShiftedSignal : hkSignal {};
    WorldShiftedSignal m_worldShifted;
    struct BodyBufferFullSignal : hkSignal {};
    BodyBufferFullSignal m_bodyBufferFull;
    struct BodyBufferChangedSignal : hkSignal {};
    BodyBufferChangedSignal m_bodyBufferChanged;
    struct BodyCreatedSignal : hkSignal {};
    BodyCreatedSignal m_bodyCreated;
    struct BodyAddedSignal : hkSignal {};
    BodyAddedSignal m_bodyAdded;
    struct BodyRemovedSignal : hkSignal {};
    BodyRemovedSignal m_bodyRemoved;
    struct BodyDestroyedSignal : hkSignal {};
    BodyDestroyedSignal m_bodyDestroyed;
    struct MotionBufferFullSignal : hkSignal {};
    MotionBufferFullSignal m_motionBufferFull;
    struct MotionBufferChangedSignal : hkSignal {};
    MotionBufferChangedSignal m_motionBufferChanged;
    struct MotionCreatedSignal : hkSignal {};
    MotionCreatedSignal m_motionCreated;
    struct MotionDestroyedSignal : hkSignal {};
    MotionDestroyedSignal m_motionDestroyed;
    struct StaticBodyMovedSignal : hkSignal {};
    StaticBodyMovedSignal m_staticBodyMoved;
    struct BodySwitchStaticDynamicSignal : hkSignal {};
    BodySwitchStaticDynamicSignal m_bodySwitchStaticDynamic;
    struct BodyAttachToCompoundSignal : hkSignal {};
    BodyAttachToCompoundSignal m_bodyAttached;
    struct BodyDetachToCompoundSignal : hkSignal {};
    BodyDetachToCompoundSignal m_bodyDetached;
    struct BodyShapeSetSignal : hkSignal {};
    BodyShapeSetSignal m_bodyShapeChanged;
    struct BodyChangedSignal : hkSignal {};
    BodyChangedSignal m_bodyChanged;
    struct ConstraintBufferFullSignal : hkSignal {};
    ConstraintBufferFullSignal m_constraintBufferFull;
    struct ConstraintBufferChangedSignal : hkSignal {};
    ConstraintBufferChangedSignal m_constraintBufferChanged;
    struct ConstraintCreatedSignal : hkSignal {};
    ConstraintCreatedSignal m_constraintCreated;
    struct ConstraintDestroyedSignal : hkSignal {};
    ConstraintDestroyedSignal m_constraintDestroyed;
    struct ConstraintEnabledSignal : hkSignal {};
    ConstraintEnabledSignal m_constraintEnabled;
    struct ConstraintDisabledSignal : hkSignal {};
    ConstraintDisabledSignal m_constraintDisabled;
    struct ImmediateConstraintAddedSignal : hkSignal {};
    ImmediateConstraintAddedSignal m_immediateConstraintAdded;
    struct PreCollideSignal : hkSignal {};
    PreCollideSignal m_preCollide;
    struct PostCollideSignal : hkSignal {};
    PostCollideSignal m_postCollide;
    struct PreSolveSignal : hkSignal {};
    PreSolveSignal m_preSolve;
    struct PostSolveSignal : hkSignal {};
    PostSolveSignal m_postSolve;
};

struct hknpWorld;

struct hknpConstraintManager
{
    hknpWorld* m_world;
    hknpConstraint* m_constraintBuffer;
    unsigned int m_capacity;
    bool m_constraintBufferIsUserOwned;
    unsigned int m_firstDestroyedConstraintId;
    unsigned int m_firstFreeConstraintId;
    unsigned int m_numAllocatedConstraints;
    unsigned int m_numDestroyedConstraints;
    unsigned int m_peakConstraintId;
};

class hknpBody;
class hknpBodyIdBaseDiscriminant;
class hknpMotionIdBaseDiscriminant;
class hknpBodyManager;
class hknpMotionManager;

struct hknpMaterialIdBaseDiscriminant;
struct hknpBodyQualityIdBaseDiscriminant;
class hknpBody
{
public:
    __forceinline hkBool32 isValid() const { return m_flags.anyIsSet(3); }
    hkTransformf m_transform;
    hknpCollisionFlags m_flags;
    unsigned int m_collisionFilterInfo;
    const hknpShape* m_shape;
    hkAabb16 m_aabb;
    hknpBodyId m_id;
    hknpBodyId m_nextAttachedBodyId;
    hknpMotionId m_motionId;
    unsigned int m_broadPhaseId;
    hknpMaterialId m_materialId;
    hknpBodyQualityId m_qualityId;
    unsigned char m_timAngle;
    unsigned short m_maxTimDistance;
    unsigned short m_maxContactDistance;
    unsigned int m_indexIntoActiveListOrDeactivatedIslandId;
    hkHalf m_radiusOfComCenteredBoundingSphere;
    unsigned char m_spuFlags;
    unsigned char m_shapeSizeDiv16;
    hkPackedUnitVector<4> m_motionToBodyRotation;
    unsigned long long m_userData;
};


class hknpBodyManager
{
public:
    class PropertyBuffer;
    struct ScheduledBodyChange;
    __forceinline hkBool32 isBodyValid(hknpBodyId bodyId) const
    {
        return bodyId.value() < hkUint32(m_bodies.getCapacity()) && m_bodies[bodyId.value()].isValid();
    }
    hknpWorld* m_world;
    hknpMotionManager* m_motionManager;
    hkArray<hknpBody, hkContainerHeapAllocator> m_bodies;
    hkBool m_bodyBufferIsUserOwned;
    hknpBodyId m_firstFreeBodyId;
    hkArray<hkAabb16, hkContainerHeapAllocator> m_previousAabbs;
    hkArray<hkStringPtr, hkContainerHeapAllocator> m_bodyNames;
    hkMap<unsigned short, PropertyBuffer*, hkMapOperations<unsigned short>, hkContainerHeapAllocator> m_propertyMap;
    unsigned int m_numAllocatedBodies;
    unsigned int m_numMarkedBodies;
    unsigned int m_peakBodyIndex;
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_activeBodyIds;
    hkArray<unsigned char, hkContainerHeapAllocator> m_bodyIdToCellIndexMap;
    hkArray<ScheduledBodyChange, hkContainerHeapAllocator> m_scheduledBodyChanges;
    hkArray<unsigned int, hkContainerHeapAllocator> m_scheduledBodyChangeIndices;
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_bodiesToAddAsActive;
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_bodiesToAddAsInactive;
};

class hknpMotionManager
{
public:
    struct CellData;
    hknpBodyManager* m_bodyManager;
    hkArray<hknpMotion, hkContainerHeapAllocator> m_motions;
    hkBool m_motionBufferIsUserOwned;
    hknpMotionId m_firstFreeMotionId;
    hknpMotionId m_firstMarkedMotionId;
    unsigned int m_numAllocatedMotions;
    unsigned int m_numMarkedMotions;
    unsigned int m_peakMotionIndex;
    hkArray<CellData, hkContainerHeapAllocator> m_activeMotionGrid;
    hkBool m_isLocked;
};

class hkIntSpaceUtil
{
public:
    hkVector4f m_bitOffsetLow;
    hkVector4f m_bitOffsetHigh;
    hkVector4f m_bitScale;
    hkVector4f m_bitScaleInv;
    hkAabb m_aabb;
};

class hkBitField : public hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator> > > {};

class hknpShapeManager
{
public:
    struct MutableShapeInfo;
    hkArray<MutableShapeInfo*, hkContainerHeapAllocator> m_mutableShapeInfos;
    hkArray<MutableShapeInfo*, hkContainerHeapAllocator> m_freeMutableShapeInfos;
    hkBool m_isAnyShapeMutated;
};

class hknpSpaceSplitter;
class hknpCollisionCacheManager;
class hknpCollisionDispatcher;
class hknpCollisionQueryDispatcherBase;
class hknpContactConstraintSolver;
class hknpConstraintAtomSolver;
class hknpSolverVelocity;
class hknpSolverSumVelocity;
class hknpDeactivationManager;
class hkPrimaryCommandDispatcher;
class hkSecondaryCommandDispatcher;
class hknpMaterialLibrary;
class hknpMotionPropertiesLibrary;
class hknpBodyQualityLibrary;
class hknpShapeTagCodec;
class hknpNullShapeTagCodec;
class hknpEventDispatcher;
class hknpInternalCommandProcessor;
class hknpPostCollideTask;
class hknpPostSolveTask;
class hknpSimulationContext;
class hknpActionManager;
namespace hknpContactSolverType { enum Enum { DEFAULT_SOLVER }; }

struct hknpIslandIdDiscriminant;
typedef hkHandle<unsigned short, 0xffff, hknpIslandIdDiscriminant> hknpIslandId;
class hknpCollisionCacheRange : public hkBlockStreamBase::Range {};
struct hknpBodyIdPair;

class hknpDeactivatedIsland
{
public:
    struct ActivationInfo;
    hknpCollisionCacheRange m_inactiveCaches;
    hknpCollisionCacheRange m_inactiveChildCaches;
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_bodyIds;
    hkArray<ActivationInfo, hkContainerHeapAllocator> m_activationListeners;
    hkArray<hknpBodyIdPair, hkContainerHeapAllocator> m_bodyPairsWithoutCache;
    hknpIslandId m_islandId;
    hknpIslandId m_nextConnectedIslandId;
    hknpIslandId m_headConnectedIslandId;
    unsigned short m_garbageIndex;
    hkBool m_useExclusiveCacheRanges;
    hkBool m_isMarkedForActivation;
};

class hknpDeactivationManager
{
public:
    void markIslandForActivation(hknpIslandId islandId);
    void connectDeactivatedIslands(hknpIslandId islandA, hknpIslandId islandB);
    hknpWorld* m_world;
    hkArray<hknpDeactivationState, hkContainerHeapAllocator> m_deactivationStates;
    hkArray<hknpDeactivatedIsland*, hkContainerHeapAllocator> m_deactivatedIslands;
    hkArray<hknpIslandId, hkContainerHeapAllocator> m_freeIslandIds;
    hkPointerMap<unsigned long long, int, hkContainerHeapAllocator> m_bodyLinks;
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_bodiesMarkedForDeactivation;
    hkArray<hknpIslandId, hkContainerHeapAllocator> m_islandsMarkedForActivation;
    hkArray<hknpDeactivatedIsland*, hkContainerHeapAllocator> m_newlyDeactivatedIslands;
    hkArray<hknpIslandId, hkContainerHeapAllocator> m_inactiveIslands;
    int m_totalGarbage;
    int m_garbageIterator;
    int m_garbageIteratorEnd;
    int m_largeIslandSize;
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_newActivatedBodyIds;
    hkArray<hknpBodyIdPair, hkContainerHeapAllocator> m_activatedBodyPairsWithoutCache;
    hkArray<hknpCollisionCacheRange, hkContainerHeapAllocator> m_newActivatedCacheRanges;
};

struct hknpWorld : public hkReferencedObject
{
    __forceinline hkBool32 isDeactivationEnabled() const
    {
        hknpThreadSafetyCheck::Accessor<0> access(m_threadSafetyCheck);
        return m_deactivationEnabled;
    }

    hknpBodyManager m_bodyManager;
    hknpMotionManager m_motionManager;
    hknpConstraintManager m_constraintManager;
    hknpModifierManager* m_modifierManager;
    hkRefPtr<hkBlockStreamAllocator> m_persistentStreamAllocator;
    hkBlockStreamAllocator* m_stepLocalStreamAllocator;
    hknpSimulation* m_simulation;
    hknpSpaceSplitter* m_spaceSplitter;
    hknpBroadPhase* m_broadPhase;
    hkIntSpaceUtil m_intSpaceUtil;
    hkSimdFloat32 m_collisionTolerance;
    hknpCollisionCacheManager* m_collisionCacheManager;
    hknpCollisionDispatcher* m_collisionDispatcher;
    hknpCollisionQueryDispatcherBase* m_collisionQueryDispatcher;
    hkBool m_contactCachingEnabled;
    hkBlockStream<char> m_lastFrameContactData;
    hknpContactSolverType::Enum m_contactSolverType;
    hknpContactConstraintSolver* m_contactSolver;
    hknpConstraintAtomSolver* m_constraintAtomSolver;
    hknpSolverInfo m_solverInfo;
    hkBool m_enableSolverDynamicScheduling;
    hkArray<hknpSolverVelocity, hkContainerHeapAllocator> m_solverVelocities;
    hkArray<hknpSolverSumVelocity, hkContainerHeapAllocator> m_solverSumVelocities;
    hkBool m_deactivationEnabled;
    hknpDeactivationManager* m_deactivationManager;
    hkBool m_deleteCachesOnDeactivation;
    hknpWorldSignals m_signals;
    hkPrimaryCommandDispatcher* m_commandDispatcher;
    hkRefPtr<hkSecondaryCommandDispatcher> m_traceDispatcher;
    unsigned long long m_userData;
    hkVector4f m_gravity;
    hkRefPtr<hkReferencedObject> m_defaultModifierSet;
    hkRefPtr<hknpMaterialLibrary> m_materialLibrary;
    hkRefPtr<hknpMotionPropertiesLibrary> m_motionPropertiesLibrary;
    hkRefPtr<hknpBodyQualityLibrary> m_qualityLibrary;
    hkBitField m_dirtyMaterials;
    hkBitField m_dirtyQualities;
    hknpShapeManager m_shapeManager;
    hkRefPtr<hknpShapeTagCodec> m_shapeTagCodec;
    hknpNullShapeTagCodec* m_nullShapeTagCodec;
    hkRefPtr<hknpEventDispatcher> m_eventDispatcher;
    hkRefPtr<hknpInternalCommandProcessor> m_internalPhysicsCommandDispatcher;
    hkBool m_consistencyChecksEnabled;
    hknpPostCollideTask* m_postCollideTask;
    hknpPostSolveTask* m_postSolveTask;
    unsigned int m_simulationStage;
    hknpSimulationContext* m_simulationContext;
    hknpActionManager* m_actionManager;
    unsigned char m_simulationType;
    hkBool m_mergeEventsBeforeDispatch;
    unsigned char m_leavingBroadPhaseBehavior;
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;

    __forceinline const hknpBody& getBody(hknpBodyId bodyId) const
    {
        hknpThreadSafetyCheck::Accessor<0> access(m_threadSafetyCheck);
        return m_bodyManager.m_bodies[bodyId.value()];
    }

    __forceinline hkBool32 isBodyValid(hknpBodyId bodyId) const
    {
        hknpThreadSafetyCheck::Accessor<0> access(m_threadSafetyCheck);
        return m_bodyManager.isBodyValid(bodyId);
    }

    __forceinline const hknpMotion& getMotion(hknpMotionId motionId) const
    {
        hknpThreadSafetyCheck::Accessor<0> access(m_threadSafetyCheck);
        return m_motionManager.m_motions[static_cast<int>(motionId.m_value)];
    }
};

__forceinline void hknpDeactivationManager::markIslandForActivation(hknpIslandId islandId)
{
    hknpIslandId current = m_deactivatedIslands[islandId.value()]->m_headConnectedIslandId;
    do {
        hknpDeactivatedIsland* island = m_deactivatedIslands[current.value()];
        if (!island->m_isMarkedForActivation) {
            island->m_isMarkedForActivation = true;
            m_islandsMarkedForActivation.pushBack(current);
        }
        current = island->m_nextConnectedIslandId;
    } while (current.isValid());
}

// src: PC_PDB_2019 0x1417574e0
void hknpDeactivationManager::connectDeactivatedIslands(hknpIslandId islandA, hknpIslandId islandB)
{
    islandA = m_deactivatedIslands[islandA.value()]->m_headConnectedIslandId;
    islandB = m_deactivatedIslands[islandB.value()]->m_headConnectedIslandId;
    if (islandA == islandB)
        return;

    hknpIslandId tail = islandA;
    hknpIslandId current = m_deactivatedIslands[tail.value()]->m_nextConnectedIslandId;
    while (current.isValid()) {
        tail = current;
        current = m_deactivatedIslands[tail.value()]->m_nextConnectedIslandId;
    }
    m_deactivatedIslands[tail.value()]->m_nextConnectedIslandId = islandB;

    hknpDeactivatedIsland* island = m_deactivatedIslands[islandB.value()];
    island->m_headConnectedIslandId = islandA;
    current = island->m_nextConnectedIslandId;
    while (current.isValid()) {
        island = m_deactivatedIslands[current.value()];
        island->m_headConnectedIslandId = islandA;
        current = island->m_nextConnectedIslandId;
    }
    if (island->m_isMarkedForActivation || m_deactivatedIslands[islandA.value()]->m_isMarkedForActivation)
        markIslandForActivation(islandA);
}
}   // namespace ns_hknpDeactivationManager_connectDeactivatedIslands

// @f4 0x141757690  Havok/physics/physics/dynamics/simulation/deactivation/hknpDeactivationManager.cpp:145
namespace ns_hknpDeactivationManager_sortIslandsMarkedForActivation {
typedef hkHandle<unsigned short, 65535, hknpIslandIdDiscriminant> hknpIslandId;
namespace hkAlgorithm {
template <class T> class less { public: bool operator()(const T& a, const T& b) const { return a.m_value < b.m_value; } };
template <class T, class L> void quickSortRecursive(T* pArr, int d, int h, L cmpLess);
template <class T, class L> inline void quickSort(T* pArr, int n, L cmpLess) {
    if (n > 1)
        quickSortRecursive(pArr, 0, n - 1, cmpLess);
}
template <class T> inline void quickSort(T* pArr, int n) {
    quickSort(pArr, n, less<T>());
}
}
template <class T>
class hkArray {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
class hknpDeactivationManager {
public:
    void sortIslandsMarkedForActivation();
    uint64_t m_world;
    uint64_t m_deactivationStates_m_data;
    uint64_t unk10;
    uint64_t m_deactivatedIslands_m_data;
    uint64_t unk20;
    uint64_t m_freeIslandIds_m_data;
    uint64_t unk30;
    uint64_t m_bodyLinks_m_map_m_elem;
    uint64_t unk40;
    uint64_t m_bodiesMarkedForDeactivation_m_data;
    uint64_t unk50;
    hkArray<hknpIslandId> m_islandsMarkedForActivation;   // 58
};

// src: PC_PDB_2019 0x141757690
void hknpDeactivationManager::sortIslandsMarkedForActivation() {
    hkAlgorithm::quickSort(m_islandsMarkedForActivation.m_data, m_islandsMarkedForActivation.m_size);
}
}   // namespace ns_hknpDeactivationManager_sortIslandsMarkedForActivation

// @f4 0x1417578c0  Havok/physics/physics/dynamics/simulation/deactivation/hknpDeactivationManager.cpp:1193
namespace ns_hknpDeactivationStepInfo_getThreadData {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct hknpDeactivationThreadData
{
    uint8_t unknown000[0x20];
};

struct hknpDeactivationStepInfo
{
    uint8_t unknown000[0x10];
    hknpDeactivationThreadData threadData[1];
    hknpDeactivationThreadData& getThreadData(int index);
};

hknpDeactivationThreadData& hknpDeactivationStepInfo::getThreadData(int threadIdx)
{
    return threadData[threadIdx];
}
}   // namespace ns_hknpDeactivationStepInfo_getThreadData

// @f4 0x1417578e0  Havok/physics/physics/dynamics/simulation/deactivation/hknpDeactivationManager.cpp:1206
namespace ns_hknpDeactivationStepInfo_addBodyPair {
struct hknpMotionIdDiscriminant;




class hknpWorld;
class hknpMotionManager;
class hknpBodyManager {
public:
    hknpWorld* m_world;
    hknpMotionManager* m_motionManager;
    hkArray<hknpBody> m_bodies;
    // Body ownership, broad-phase history, properties and scheduled changes.
    hkUint8 m_bodyManagementState[0xa8];
};

class hknpMotionManager {
public:
    hknpBodyManager* m_bodyManager;
    hkArray<hknpMotion> m_motions;
    // Ownership, allocation and active-motion grids.
    hkUint8 m_motionManagementState[0x30];
};


class hknpWorld : public hkReferencedObject {
public:
    const hknpBody& getBody(hknpBodyId id) const
    {
        const ReadAccess readAccess(m_threadSafetyCheck);
        return m_bodyManager.m_bodies[id.value()];
    }

    const hknpMotion& getMotion(hknpMotionId id) const
    {
        const ReadAccess readAccess(m_threadSafetyCheck);
        return m_motionManager.m_motions[id.value()];
    }

private:
    class ReadAccess {
    public:
        explicit ReadAccess(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireReadAccess(); }
        ~ReadAccess() { m_check.releaseReadAccess(); }

    private:
        hknpThreadSafetyCheck& m_check;
    };

    hknpBodyManager m_bodyManager;
    hknpMotionManager m_motionManager;
    // Constraint manager through the world's broad-phase behavior settings.
    hkUint8 m_simulationState[0x570];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
};


template <class T>
class hknpGrid {
public:
    const T& operator[](int index) const { return m_entries[index]; }

private:
    hkArray<T> m_entries;
};


class hkUnionFind {
public:
    void addEdge(int a, int b);
    void setNotCollapsed() { m_isCollapsed = 0; }

private:
    hkFixedArray<int>& m_parents;
    int m_numNodes;
    unsigned int m_isCollapsed;
    int m_numRoots;
    hkDebugOnlyMember<unsigned int> m_isAddingEdges;
};

class hknpDeactivationStepInfo {
public:
    void addBodyPair(const hknpWorld& world, hknpBodyId aIdx, hknpBodyId bIdx,
                     const hknpGrid<hknpIdxRange>& cellIdxToGlobalSolverId);

private:
    hkUnionFind* m_unionFind;
};

// src: PC_PDB_2019 0x1417578e0
void hknpDeactivationStepInfo::addBodyPair(const hknpWorld& world, hknpBodyId aIdx, hknpBodyId bIdx,
                                          const hknpGrid<hknpIdxRange>& cellIdxToGlobalSolverId)
{
    const hknpBody& bodyA = world.getBody(aIdx);
    const hknpBody& bodyB = world.getBody(bIdx);
    const hknpMotion& motionA = world.getMotion(bodyA.m_motionId);
    const hknpMotion& motionB = world.getMotion(bodyB.m_motionId);
    const int solverIdA = cellIdxToGlobalSolverId[motionA.m_cellIndex].m_start + motionA.m_solverId.value();
    const int solverIdB = cellIdxToGlobalSolverId[motionB.m_cellIndex].m_start + motionB.m_solverId.value();
    m_unionFind->setNotCollapsed();
    m_unionFind->addEdge(solverIdA, solverIdB);
}
}   // namespace ns_hknpDeactivationStepInfo_addBodyPair

// @f4 0x1417579e0  Havok/physics/physics/dynamics/simulation/deactivation/hknpDeactivationManager.cpp:1230
namespace ns_hknpDeactivationStepInfo_addBodyPairSt {
// src: PC_PDB_2019 0x1417579e0  hknpDeactivationStepInfo::addBodyPairSt (Havok 2014.1, hknpDeactivationManager)




class hknpMotion
{
public:
    hkUint8 m_pad0[0x2c];
    int m_solverId;
    hkUint8 m_pad30[0x80 - 0x30];
};

class hkUnionFind
{
public:
    void addEdge(int i, int j);

    hkUint8 m_pad0[0xc];
    int m_isCollapsed;
};


struct hknpReadScope
{
    __forceinline hknpReadScope(hknpThreadSafetyCheck& check) : m_check(&check) { m_check->acquireReadAccess(); }
    __forceinline ~hknpReadScope() { m_check->releaseReadAccess(); }
    hknpThreadSafetyCheck* m_check;
};

class hknpBodyManager
{
public:
    __forceinline const hknpBody& getBody(hknpBodyId id) const { return m_bodies[id.value()]; }

    hkUint8 m_pad0[0x10];
    hkArray<hknpBody> m_bodies;
};

class hknpMotionManager
{
public:
    __forceinline const hknpMotion& getMotion(hknpMotionId id) const { return m_motions[id.value()]; }

    hkUint8 m_pad0[0x8];
    hkArray<hknpMotion> m_motions;
};

class hknpWorld
{
public:
    __forceinline const hknpBody& getBody(hknpBodyId bodyId) const
    {
        hknpBodyId id = bodyId;
        hknpReadScope scope(m_threadSafetyCheck);
        return m_bodyManager.getBody(id);
    }

    __forceinline const hknpMotion& getMotion(hknpMotionId motionId) const
    {
        hknpReadScope scope(m_threadSafetyCheck);
        return m_motionManager.getMotion(motionId);
    }

    hkUint8 m_pad0[0x10];
    hknpBodyManager m_bodyManager;
    hkUint8 m_pad1[0xd8 - 0x10 - sizeof(hknpBodyManager)];
    hknpMotionManager m_motionManager;
    hkUint8 m_pad2[0x690 - 0xd8 - sizeof(hknpMotionManager)];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
};

class hknpDeactivationStepInfo
{
public:
    void addBodyPairSt(const hknpWorld& world, hknpBodyId aIdx, hknpBodyId bIdx);

    hkUnionFind* m_unionFind;
};

void hknpDeactivationStepInfo::addBodyPairSt(const hknpWorld& world, hknpBodyId aIdx, hknpBodyId bIdx)
{
    const hknpBody& bodyA = world.getBody(aIdx);
    const hknpBody& bodyB = world.getBody(bIdx);
    const hknpMotion& motionA = world.getMotion(bodyA.m_motionId);
    const hknpMotion& motionB = world.getMotion(bodyB.m_motionId);
    int solverIdA = motionA.m_solverId;
    int solverIdB = motionB.m_solverId;
    m_unionFind->m_isCollapsed = 0;
    m_unionFind->addEdge(solverIdA, solverIdB);
}
}   // namespace ns_hknpDeactivationStepInfo_addBodyPairSt

// @f4 0x141757ac0  Havok/physics/physics/dynamics/simulation/deactivation/hknpDeactivationManager.cpp:1257
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpDeactivationStepInfo_addAllBodyLinks {
// src: layouts from PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout; function body rebuilt from the listing and PDB line map; iteration uses the prelude's hkMapBase iterator API
// target: ?addAllBodyLinks@hknpDeactivationStepInfo@@QEAAXAEBVhknpWorld@@AEBV?$hkPointerMap@_KHUhkContainerHeapAllocator@@@@AEBV?$hknpGrid@UhknpIdxRange@@@@@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Physics/hknpPhysics.h -Gd -TP
// source: Havok/Physics/Physics/Dynamics/Simulation/Deactivation/hknpDeactivationManager.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
template<class T0> struct hkBitFieldStorage;
template<class T0> class hkBitFieldBase;
template<class T0> class hknpGrid;
template<class T0> class hkBlockStream;
template<class T0> struct hkSignal1;
template<class T0, class T1, int V2> class hkPtrAndInt;
template<class T0, class T1> struct hkSignal2;
template<class T0, class T1, class T2> struct hkSignal3;
template<class T0> class hkFixedArray;
template<class T0, class T1, int V2, class T3> struct hkFreeListArray;
template<class T0> struct hkFreeListArrayElement;
struct _LIST_ENTRY;
struct _RTL_CRITICAL_SECTION;
struct _RTL_CRITICAL_SECTION_DEBUG;
struct hkAabb16;
class hkBitField;
namespace hkBlockStreamBase {
	struct Block;
}
namespace hkBlockStreamBase {
	class LinkedRange;
}
namespace hkBlockStreamBase {
	class Range;
}
namespace hkBlockStreamBase {
	class Stream;
}
namespace hkBlockStreamBase {
	class Writer;
}
class hkBlockStreamCommandWriter;
class hkCommand;
class hkCriticalSection;
class hkIntSpaceUtil;
class hkLocalFrame;
class hkPrimaryCommandDispatcher;
class hkRefCountedProperties;
class hkSecondaryCommandDispatcher;
struct hkSignal;
struct hkSignal0;
struct hkSlot;
class hkTask;
struct hkTaskGraph;
class hkThreadLocalBlockStreamAllocator;
class hkUnionFind;
class hknpAction;
class hknpActionManager;
class hknpBody;
struct hknpBodyCinfo;
struct hknpBodyId;
struct hknpBodyIdBaseDiscriminant;
struct hknpBodyIdPair;
class hknpBodyManager;
class hknpBodyQuality;
struct hknpBodyQualityId;
struct hknpBodyQualityIdBaseDiscriminant;
class hknpBodyQualityLibrary;
class hknpBroadPhase;
class hknpBroadPhaseConfig;
struct hknpClosestPointsQuery;
struct hknpCollisionCache;
class hknpCollisionCacheManager;
class hknpCollisionCacheRange;
class hknpCollisionCacheStream;
struct hknpCollisionCacheType;
class hknpCollisionDetector;
struct hknpCollisionDispatchType;
class hknpCollisionDispatcher;
class hknpCollisionFilter;
struct hknpCollisionFlags;
class hknpCollisionQueryCollector;
struct hknpCollisionQueryContext;
class hknpCollisionQueryDispatcherBase;
class hknpCommandGrid;
class hknpConstraint;
class hknpConstraintAtomSolver;
class hknpConstraintCinfo;
class hknpConstraintManager;
class hknpConstraintSolver;
class hknpContactConstraintSolver;
struct hknpContactSolverType;
class hknpCsAtomJacGrid;
class hknpCsAtomJacRange;
class hknpCsContactJacGrid;
struct hknpCsContactJacInjector;
class hknpCsContactJacRange;
class hknpCsContactJacWriter;
class hknpCsJacAndTempsRange;
class hknpCsJacRange;
class hknpDeactivatedIsland;
class hknpDeactivationManager;
struct hknpDeactivationState;
class hknpDeactivationStepInfo;
struct hknpDeactivationThreadData;
class hknpEventDispatcher;
struct hknpIdxRange;
struct hknpImmediateConstraintIdDiscriminant;
class hknpInplaceTriangleShape;
class hknpInternalCommandProcessor;
struct hknpIslandIdDiscriminant;
class hknpMaterial;
struct hknpMaterialId;
struct hknpMaterialIdBaseDiscriminant;
class hknpMaterialLibrary;
class hknpModifier;
class hknpModifierManager;
class hknpMotion;
struct hknpMotionCinfo;
struct hknpMotionId;
struct hknpMotionIdBaseDiscriminant;
class hknpMotionManager;
class hknpMotionProperties;
struct hknpMotionPropertiesId;
struct hknpMotionPropertiesIdBaseDiscriminant;
class hknpMotionPropertiesLibrary;
class hknpNullShapeTagCodec;
class hknpPostCollideTask;
class hknpPostSolveTask;
struct hknpQueryFilterData;
class hknpShape;
struct hknpShapeCastQuery;
class hknpShapeManager;
struct hknpShapeQueryInfo;
class hknpShapeSignals;
class hknpShapeTagCodec;
class hknpSimulation;
class hknpSimulationContext;
class hknpSimulationThreadContext;
class hknpSolverData;
struct hknpSolverIdDiscriminant;
struct hknpSolverInfo;
class hknpSolverStepInfo;
class hknpSolverSumVelocity;
class hknpSolverVelocity;
class hknpSpaceSplitter;
struct hknpSpaceSplitterData;
class hknpSurfaceVelocity;
class hknpThreadSafetyCheck;
class hknpTriangleShape;
class hknpWeldingModifier;
class hknpWorld;
struct hknpWorldCinfo;
struct hknpWorldSignals;
struct hkpConstraintAtom;
class hkpConstraintData;
struct hkpConstraintRuntime;
template<> struct hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> >
{
	hkArray<unsigned int,hkContainerHeapAllocator> m_words;
	int m_numBits;
};
template<> class hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > >
{
public:
	hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > m_storage;
};
class hkBitField : public hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > >
{
public:
};
struct hknpDeactivationThreadData
{
	hkBitField m_solverVelOkToDeactivate;
	unsigned char pad_0018[0x8];
};
class hknpDeactivationStepInfo
{
public:
	void addAllBodyLinks(hknpWorld const & world, hkPointerMap<unsigned __int64,int,hkContainerHeapAllocator> const & bodyLinks, hknpGrid<hknpIdxRange> const & cellIdxToGlobalSolverId);
	void addBodyPair(hknpWorld const & world, hknpBodyId aIdx, hknpBodyId bIdx, hknpGrid<hknpIdxRange> const & cellIdxToGlobalSolverId);
	hkUnionFind* m_unionFind;
	hkFixedArray<int>* m_buffer;
	hknpDeactivationThreadData m_data[12];
	int m_numBodies;
	int m_numThreads;
	bool m_canAddEdges;
};
namespace hkBlockStreamBase {
	class Stream
	{
	public:
		hkBlockStreamAllocator* m_allocator;
		int m_numTotalElements;
		hkBlockStreamBase::Stream* m_blockStreamPpu;
		hkBool m_partiallyFreed;
		hkBool m_zeroNewBlocks;
		hkBool m_isLocked;
		hkBool m_spuWronglySentConsumedBlockStreamBack;
		hkInplaceArrayAligned16<hkBlockStreamBase::Block *,24,hkContainerHeapAllocator> m_blocks;
	};
}
template<> class hkBlockStream<char> : public hkBlockStreamBase::Stream
{
public:
};
class hkIntSpaceUtil
{
public:
	hkVector4f m_bitOffsetLow;
	hkVector4f m_bitOffsetHigh;
	hkVector4f m_bitScale;
	hkVector4f m_bitScaleInv;
	hkAabb m_aabb;
};
struct hknpBodyId : public hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>
{
	hknpBodyId() {}
	explicit hknpBodyId(int value) : hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>(value) {}
	hknpBodyId(const hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>& handle) : hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>(handle) {}
};
class hknpBodyManager
{
public:
	struct PropertyBuffer;
	struct ScheduledBodyChange;
	enum ScheduledBodyFlagsEnum {};
	hknpWorld* m_world;
	hknpMotionManager* m_motionManager;
	hkArray<hknpBody,hkContainerHeapAllocator> m_bodies;
	hkBool m_bodyBufferIsUserOwned;
	hknpBodyId m_firstFreeBodyId;
	hkArray<hkAabb16,hkContainerHeapAllocator> m_previousAabbs;
	hkArray<hkStringPtr,hkContainerHeapAllocator> m_bodyNames;
	hkMap<unsigned short,hknpBodyManager::PropertyBuffer *,hkMapOperations<unsigned short>,hkContainerHeapAllocator> m_propertyMap;
	unsigned int m_numAllocatedBodies;
	unsigned int m_numMarkedBodies;
	unsigned int m_peakBodyIndex;
	hkArray<hknpBodyId,hkContainerHeapAllocator> m_activeBodyIds;
	hkArray<unsigned char,hkContainerHeapAllocator> m_bodyIdToCellIndexMap;
	hkArray<hknpBodyManager::ScheduledBodyChange,hkContainerHeapAllocator> m_scheduledBodyChanges;
	hkArray<unsigned int,hkContainerHeapAllocator> m_scheduledBodyChangeIndices;
	hkArray<hknpBodyId,hkContainerHeapAllocator> m_bodiesToAddAsActive;
	hkArray<hknpBodyId,hkContainerHeapAllocator> m_bodiesToAddAsInactive;
};
class hknpConstraintManager
{
public:
	hknpWorld* m_world;
	hknpConstraint* m_constraintBuffer;
	unsigned int m_capacity;
	hkBool m_constraintBufferIsUserOwned;
	hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> m_firstDestroyedConstraintId;
	hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> m_firstFreeConstraintId;
	unsigned int m_numAllocatedConstraints;
	unsigned int m_numDestroyedConstraints;
	hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> m_peakConstraintId;
};
struct hknpContactSolverType
{
	enum Enum {};
};
struct hknpMotionId : public hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>
{
	hknpMotionId() {}
	explicit hknpMotionId(int value) : hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>(value) {}
	hknpMotionId(const hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>& handle) : hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>(handle) {}
};
class hknpMotionManager
{
public:
	struct CellData;
	hknpBodyManager* m_bodyManager;
	hkArray<hknpMotion,hkContainerHeapAllocator> m_motions;
	hkBool m_motionBufferIsUserOwned;
	hknpMotionId m_firstFreeMotionId;
	hknpMotionId m_firstMarkedMotionId;
	unsigned int m_numAllocatedMotions;
	unsigned int m_numMarkedMotions;
	unsigned int m_peakMotionIndex;
	hkArray<hknpMotionManager::CellData,hkContainerHeapAllocator> m_activeMotionGrid;
	hkBool m_isLocked;
};
class hknpShapeManager
{
public:
	struct MutableShapeInfo;
	hkArray<hknpShapeManager::MutableShapeInfo *,hkContainerHeapAllocator> m_mutableShapeInfos;
	hkArray<hknpShapeManager::MutableShapeInfo *,hkContainerHeapAllocator> m_freeMutableShapeInfos;
	hkBool m_isAnyShapeMutated;
};
struct hknpSolverInfo
{
	float m_tau;
	float m_frictionTau;
	hkSimdFloat32 m_damping;
	hkSimdFloat32 m_deltaTime;
	hkSimdFloat32 m_invDeltaTime;
	hkSimdFloat32 m_subStepDeltaTime;
	hkSimdFloat32 m_subStepInvDeltaTime;
	hkSimdFloat32 m_distanceToLinearTim;
	hkSimdFloat32 m_linearTimToDistance;
	hkSimdFloat32 m_collisionTolerance;
	hkSimdFloat32 m_unitScale;
	hkSimdFloat32 m_collisionAccuracy;
	float m_maxApproachSpeedForHighQualitySolver;
	int m_numSteps;
	float m_invNumSteps;
	int m_numMicroSteps;
	float m_invNumMicroSteps;
	float m_nominalGravityLength;
	float m_expectedDeltaTime;
	unsigned int m_stepSolveCount;
	hkVector4f m_globalAccelerationPerSubStep;
	hkVector4f m_globalAccelerationPerStep;
	hkVector4f m_integrateVelocityFactor;
	hkVector4f m_invIntegrateVelocityFactor;
	hkSimdFloat32 m_rhsFactor;
	hkSimdFloat32 m_frictionRhsFactor;
	float m_dampDivTau;
	float m_tauDivDamp;
	float m_dampDivFrictionTau;
	float m_frictionTauDivDamp;
};
struct _RTL_CRITICAL_SECTION
{
	_RTL_CRITICAL_SECTION_DEBUG* DebugInfo;
	long LockCount;
	long RecursionCount;
	void* OwningThread;
	void* LockSemaphore;
	unsigned __int64 SpinCount;
};
class hkCriticalSection
{
public:
	_RTL_CRITICAL_SECTION m_section;
};
class hknpThreadSafetyCheck
{
public:
	struct State;
	struct State
	{
		unsigned int m_numReaders : 5;
		unsigned int m_numWriters : 3;
		unsigned int m_writerThreadId : 24;
	};
	void acquireReadAccess();
	void releaseReadAccess();
	hknpThreadSafetyCheck::State m_state;
	hkCriticalSection m_criticalSection;
	hkBool m_enabled;
};
struct hknpWorldCinfo
{
	enum LeavingBroadPhaseBehavior {};
	enum SimulationType {};
	int m_bodyBufferCapacity;
	hknpBody* m_userBodyBuffer;
	int m_motionBufferCapacity;
	hknpMotion* m_userMotionBuffer;
	int m_constraintBufferCapacity;
	hknpConstraint* m_userConstraintBuffer;
	hkBlockStreamAllocator* m_persistentStreamAllocator;
	hkRefPtr<hknpMaterialLibrary> m_materialLibrary;
	hkRefPtr<hknpMotionPropertiesLibrary> m_motionPropertiesLibrary;
	hkRefPtr<hknpBodyQualityLibrary> m_qualityLibrary;
	hkEnum<hknpWorldCinfo::SimulationType,unsigned char> m_simulationType;
	int m_numSplitterCells;
	hkVector4f m_gravity;
	hkBool m_enableContactCaching;
	hkBool m_mergeEventsBeforeDispatch;
	hkEnum<hknpWorldCinfo::LeavingBroadPhaseBehavior,unsigned char> m_leavingBroadPhaseBehavior;
	hkAabb m_broadPhaseAabb;
	hkRefPtr<hknpBroadPhaseConfig> m_broadPhaseConfig;
	hkRefPtr<hknpCollisionFilter> m_collisionFilter;
	hkRefPtr<hknpShapeTagCodec> m_shapeTagCodec;
	float m_collisionTolerance;
	float m_relativeCollisionAccuracy;
	hkBool m_enableWeldingForDefaultObjects;
	hkBool m_enableWeldingForCriticalObjects;
	float m_solverTau;
	float m_solverDamp;
	int m_solverIterations;
	int m_solverMicrosteps;
	float m_defaultSolverTimestep;
	float m_maxApproachSpeedForHighQualitySolver;
	hkBool m_enableDeactivation;
	hkBool m_deleteCachesOnDeactivation;
	int m_largeIslandSize;
	hkBool m_enableSolverDynamicScheduling;
	hknpContactSolverType::Enum m_contactSolverType;
	float m_unitScale;
	hkBool m_applyUnitScaleToStaticConstants;
};
template<> class hkPtrAndInt<hkSlot,unsigned int,3>
{
public:
	unsigned __int64 m_ptrAndInt;
};
struct hkSlot
{
	virtual ~hkSlot();
	hkPtrAndInt<hkSlot,unsigned int,3> m_next;
	void* m_object;
};
struct hkSignal
{
	hkPtrAndInt<hkSlot,unsigned int,3> m_slots;
};
template<> struct hkSignal1<hknpWorld *> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> > : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hkVector4f const &> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpBodyId> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpBodyManager *> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpConstraint *> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpConstraintManager *> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpMotionId> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpMotionManager *> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpSolverData *> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpStepInput const &> : public hkSignal
{
};
template<> struct hkSignal3<hknpWorld *,hknpBodyCinfo const *,hknpBodyId> : public hkSignal
{
};
template<> struct hkSignal3<hknpWorld *,hknpBodyId,bool> : public hkSignal
{
};
template<> struct hkSignal3<hknpWorld *,hknpBodyId,hkRefPtr<hknpShape const > &> : public hkSignal
{
};
template<> struct hkSignal3<hknpWorld *,hknpBodyId,hknpBodyId> : public hkSignal
{
};
template<> struct hkSignal3<hknpWorld *,hknpBodyId,hknpMotionId> : public hkSignal
{
};
template<> struct hkSignal3<hknpWorld *,hknpConstraintCinfo const *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> > : public hkSignal
{
};
template<> struct hkSignal3<hknpWorld *,hknpMotionCinfo const *,hknpMotionId> : public hkSignal
{
};
struct hknpWorldSignals
{
	struct BodyAddedSignal;
	struct BodyAttachToCompoundSignal;
	struct BodyBufferChangedSignal;
	struct BodyBufferFullSignal;
	struct BodyChangedSignal;
	struct BodyCreatedSignal;
	struct BodyDestroyedSignal;
	struct BodyDetachToCompoundSignal;
	struct BodyRemovedSignal;
	struct BodyShapeSetSignal;
	struct BodySwitchStaticDynamicSignal;
	struct ConstraintBufferChangedSignal;
	struct ConstraintBufferFullSignal;
	struct ConstraintCreatedSignal;
	struct ConstraintDestroyedSignal;
	struct ConstraintDisabledSignal;
	struct ConstraintEnabledSignal;
	struct ImmediateConstraintAddedSignal;
	struct MotionBufferChangedSignal;
	struct MotionBufferFullSignal;
	struct MotionCreatedSignal;
	struct MotionDestroyedSignal;
	struct PostCollideSignal;
	struct PostSolveSignal;
	struct PreCollideSignal;
	struct PreSolveSignal;
	struct StaticBodyMovedSignal;
	struct WorldDestroyedSignal;
	struct WorldShiftedSignal;
	struct WorldDestroyedSignal : public hkSignal1<hknpWorld *>
	{
	};
	struct WorldShiftedSignal : public hkSignal2<hknpWorld *,hkVector4f const &>
	{
	};
	struct BodyBufferFullSignal : public hkSignal2<hknpWorld *,hknpBodyManager *>
	{
	};
	struct BodyBufferChangedSignal : public hkSignal2<hknpWorld *,hknpBodyManager *>
	{
	};
	struct BodyCreatedSignal : public hkSignal3<hknpWorld *,hknpBodyCinfo const *,hknpBodyId>
	{
	};
	struct BodyAddedSignal : public hkSignal2<hknpWorld *,hknpBodyId>
	{
	};
	struct BodyRemovedSignal : public hkSignal2<hknpWorld *,hknpBodyId>
	{
	};
	struct BodyDestroyedSignal : public hkSignal2<hknpWorld *,hknpBodyId>
	{
	};
	struct MotionBufferFullSignal : public hkSignal2<hknpWorld *,hknpMotionManager *>
	{
	};
	struct MotionBufferChangedSignal : public hkSignal2<hknpWorld *,hknpMotionManager *>
	{
	};
	struct MotionCreatedSignal : public hkSignal3<hknpWorld *,hknpMotionCinfo const *,hknpMotionId>
	{
	};
	struct MotionDestroyedSignal : public hkSignal2<hknpWorld *,hknpMotionId>
	{
	};
	struct StaticBodyMovedSignal : public hkSignal2<hknpWorld *,hknpBodyId>
	{
	};
	struct BodySwitchStaticDynamicSignal : public hkSignal3<hknpWorld *,hknpBodyId,bool>
	{
	};
	struct BodyAttachToCompoundSignal : public hkSignal3<hknpWorld *,hknpBodyId,hknpBodyId>
	{
	};
	struct BodyDetachToCompoundSignal : public hkSignal3<hknpWorld *,hknpBodyId,hknpMotionId>
	{
	};
	struct BodyShapeSetSignal : public hkSignal3<hknpWorld *,hknpBodyId,hkRefPtr<hknpShape const > &>
	{
	};
	struct BodyChangedSignal : public hkSignal2<hknpWorld *,hknpBodyId>
	{
	};
	struct ConstraintBufferFullSignal : public hkSignal2<hknpWorld *,hknpConstraintManager *>
	{
	};
	struct ConstraintBufferChangedSignal : public hkSignal2<hknpWorld *,hknpConstraintManager *>
	{
	};
	struct ConstraintCreatedSignal : public hkSignal3<hknpWorld *,hknpConstraintCinfo const *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >
	{
	};
	struct ConstraintDestroyedSignal : public hkSignal2<hknpWorld *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >
	{
	};
	struct ConstraintEnabledSignal : public hkSignal2<hknpWorld *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >
	{
	};
	struct ConstraintDisabledSignal : public hkSignal2<hknpWorld *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >
	{
	};
	struct ImmediateConstraintAddedSignal : public hkSignal2<hknpWorld *,hknpConstraint *>
	{
	};
	struct PreCollideSignal : public hkSignal2<hknpWorld *,hknpStepInput const &>
	{
	};
	struct PostCollideSignal : public hkSignal2<hknpWorld *,hknpSolverData *>
	{
	};
	struct PreSolveSignal : public hkSignal2<hknpWorld *,hknpSolverData *>
	{
	};
	struct PostSolveSignal : public hkSignal1<hknpWorld *>
	{
	};
	hknpWorldSignals::WorldDestroyedSignal m_worldDestroyed;
	hknpWorldSignals::WorldShiftedSignal m_worldShifted;
	hknpWorldSignals::BodyBufferFullSignal m_bodyBufferFull;
	hknpWorldSignals::BodyBufferChangedSignal m_bodyBufferChanged;
	hknpWorldSignals::BodyCreatedSignal m_bodyCreated;
	hknpWorldSignals::BodyAddedSignal m_bodyAdded;
	hknpWorldSignals::BodyRemovedSignal m_bodyRemoved;
	hknpWorldSignals::BodyDestroyedSignal m_bodyDestroyed;
	hknpWorldSignals::MotionBufferFullSignal m_motionBufferFull;
	hknpWorldSignals::MotionBufferChangedSignal m_motionBufferChanged;
	hknpWorldSignals::MotionCreatedSignal m_motionCreated;
	hknpWorldSignals::MotionDestroyedSignal m_motionDestroyed;
	hknpWorldSignals::StaticBodyMovedSignal m_staticBodyMoved;
	hknpWorldSignals::BodySwitchStaticDynamicSignal m_bodySwitchStaticDynamic;
	hknpWorldSignals::BodyAttachToCompoundSignal m_bodyAttached;
	hknpWorldSignals::BodyDetachToCompoundSignal m_bodyDetached;
	hknpWorldSignals::BodyShapeSetSignal m_bodyShapeChanged;
	hknpWorldSignals::BodyChangedSignal m_bodyChanged;
	hknpWorldSignals::ConstraintBufferFullSignal m_constraintBufferFull;
	hknpWorldSignals::ConstraintBufferChangedSignal m_constraintBufferChanged;
	hknpWorldSignals::ConstraintCreatedSignal m_constraintCreated;
	hknpWorldSignals::ConstraintDestroyedSignal m_constraintDestroyed;
	hknpWorldSignals::ConstraintEnabledSignal m_constraintEnabled;
	hknpWorldSignals::ConstraintDisabledSignal m_constraintDisabled;
	hknpWorldSignals::ImmediateConstraintAddedSignal m_immediateConstraintAdded;
	hknpWorldSignals::PreCollideSignal m_preCollide;
	hknpWorldSignals::PostCollideSignal m_postCollide;
	hknpWorldSignals::PreSolveSignal m_preSolve;
	hknpWorldSignals::PostSolveSignal m_postSolve;
};
class hknpWorld : public hkReferencedObject
{
public:
	enum SimulationStage {};
	hknpBodyManager m_bodyManager;
	hknpMotionManager m_motionManager;
	hknpConstraintManager m_constraintManager;
	hknpModifierManager* m_modifierManager;
	hkRefPtr<hkBlockStreamAllocator> m_persistentStreamAllocator;
	hkBlockStreamAllocator* m_stepLocalStreamAllocator;
	hknpSimulation* m_simulation;
	hknpSpaceSplitter* m_spaceSplitter;
	hknpBroadPhase* m_broadPhase;
	hkIntSpaceUtil m_intSpaceUtil;
	hkSimdFloat32 m_collisionTolerance;
	hknpCollisionCacheManager* m_collisionCacheManager;
	hknpCollisionDispatcher* m_collisionDispatcher;
	hknpCollisionQueryDispatcherBase* m_collisionQueryDispatcher;
	hkBool m_contactCachingEnabled;
	hkBlockStream<char> m_lastFrameContactData;
	hknpContactSolverType::Enum m_contactSolverType;
	hknpContactConstraintSolver* m_contactSolver;
	hknpConstraintAtomSolver* m_constraintAtomSolver;
	hknpSolverInfo m_solverInfo;
	hkBool m_enableSolverDynamicScheduling;
	hkArray<hknpSolverVelocity,hkContainerHeapAllocator> m_solverVelocities;
	hkArray<hknpSolverSumVelocity,hkContainerHeapAllocator> m_solverSumVelocities;
	hkBool m_deactivationEnabled;
	hknpDeactivationManager* m_deactivationManager;
	hkBool m_deleteCachesOnDeactivation;
	hknpWorldSignals m_signals;
	hkPrimaryCommandDispatcher* m_commandDispatcher;
	hkRefPtr<hkSecondaryCommandDispatcher> m_traceDispatcher;
	unsigned __int64 m_userData;
	hkVector4f m_gravity;
	hkRefPtr<hkReferencedObject> m_defaultModifierSet;
	hkRefPtr<hknpMaterialLibrary> m_materialLibrary;
	hkRefPtr<hknpMotionPropertiesLibrary> m_motionPropertiesLibrary;
	hkRefPtr<hknpBodyQualityLibrary> m_qualityLibrary;
	hkBitField m_dirtyMaterials;
	hkBitField m_dirtyQualities;
	hknpShapeManager m_shapeManager;
	hkRefPtr<hknpShapeTagCodec> m_shapeTagCodec;
	hknpNullShapeTagCodec* m_nullShapeTagCodec;
	hkRefPtr<hknpEventDispatcher> m_eventDispatcher;
	hkRefPtr<hknpInternalCommandProcessor> m_internalPhysicsCommandDispatcher;
	hkBool m_consistencyChecksEnabled;
	hknpPostCollideTask* m_postCollideTask;
	hknpPostSolveTask* m_postSolveTask;
	hkEnum<hknpWorld::SimulationStage,unsigned int> m_simulationStage;
	hknpSimulationContext* m_simulationContext;
	hknpActionManager* m_actionManager;
	hkEnum<hknpWorldCinfo::SimulationType,unsigned char> m_simulationType;
	hkBool m_mergeEventsBeforeDispatch;
	hkEnum<hknpWorldCinfo::LeavingBroadPhaseBehavior,unsigned char> m_leavingBroadPhaseBehavior;
	hknpThreadSafetyCheck m_threadSafetyCheck;
};
struct hkAabb16
{
	unsigned short m_min[3];
	unsigned short m_key;
	unsigned short m_max[3];
	unsigned short m_key1;
};
struct hknpBodyQualityId : public hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>
{
	hknpBodyQualityId() {}
	explicit hknpBodyQualityId(int value) : hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>(value) {}
	hknpBodyQualityId(const hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>& handle) : hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>(handle) {}
};
struct hknpCollisionFlags : public hkFlags<void,int>
{
};
struct hknpMaterialId : public hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>
{
	hknpMaterialId() {}
	explicit hknpMaterialId(int value) : hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>(value) {}
	hknpMaterialId(const hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>& handle) : hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>(handle) {}
};
class hknpBody
{
public:
	enum SpuFlagsEnum {};
	hkTransformf m_transform;
	hknpCollisionFlags m_flags;
	unsigned int m_collisionFilterInfo;
	const hknpShape* m_shape;
	hkAabb16 m_aabb;
	hknpBodyId m_id;
	hknpBodyId m_nextAttachedBodyId;
	hknpMotionId m_motionId;
	unsigned int m_broadPhaseId;
	hknpMaterialId m_materialId;
	hknpBodyQualityId m_qualityId;
	unsigned char m_timAngle;
	unsigned short m_maxTimDistance;
	unsigned short m_maxContactDistance;
	unsigned int m_indexIntoActiveListOrDeactivatedIslandId;
	hkHalf m_radiusOfComCenteredBoundingSphere;
	hkFlags<hknpBody::SpuFlagsEnum,unsigned char> m_spuFlags;
	unsigned char m_shapeSizeDiv16;
	hkPackedUnitVector<4> m_motionToBodyRotation;
	unsigned __int64 m_userData;
};
struct hknpBodyIdBaseDiscriminant
{
};
struct hknpMotionPropertiesId : public hkHandle<unsigned short,65535,hknpMotionPropertiesIdBaseDiscriminant>
{
	hknpMotionPropertiesId() {}
	explicit hknpMotionPropertiesId(int value) : hkHandle<unsigned short,65535,hknpMotionPropertiesIdBaseDiscriminant>(value) {}
	hknpMotionPropertiesId(const hkHandle<unsigned short,65535,hknpMotionPropertiesIdBaseDiscriminant>& handle) : hkHandle<unsigned short,65535,hknpMotionPropertiesIdBaseDiscriminant>(handle) {}
};
struct hknpMotionIdBaseDiscriminant
{
};
class hkpConstraintData : public hkReferencedObject
{
public:
	enum ConstraintType {};
	unsigned __int64 m_userData;
};
class hknpConstraint
{
public:
	enum FlagsEnum {};
	hknpBodyId m_bodyIdA;
	hknpBodyId m_bodyIdB;
	hkRefPtr<hkpConstraintData> m_data;
	hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> m_id;
	hkHandle<unsigned short,65535,hknpImmediateConstraintIdDiscriminant> m_immediateId;
	hkFlags<hknpConstraint::FlagsEnum,unsigned char> m_flags;
	hkEnum<hkpConstraintData::ConstraintType,unsigned char> m_type;
	const hkpConstraintAtom* m_atoms;
	unsigned short m_sizeOfAtoms;
	unsigned short m_sizeOfSchemas;
	unsigned char m_numSolverResults;
	unsigned char m_numSolverElemTemps;
	unsigned short m_runtimeSize;
	hkpConstraintRuntime* m_runtime;
	unsigned __int64 m_userData;
};
namespace hkBlockStreamBase {
	class Range
	{
	public:
		hkBlockStreamBase::Block* m_startBlock;
		unsigned short m_startByteLocation;
		unsigned short m_startBlockNumElements;
		int m_numElements;
	};
}
template<> class hknpGrid<hkBlockStreamBase::Range>
{
public:
	hkArray<hkBlockStreamBase::Range,hkContainerHeapAllocator> m_entries;
};
struct hknpBodyCinfo
{
	const hknpShape* m_shape;
	hknpBodyId m_reservedBodyId;
	hknpMotionId m_motionId;
	hknpBodyQualityId m_qualityId;
	hknpMaterialId m_materialId;
	unsigned int m_collisionFilterInfo;
	hknpCollisionFlags m_flags;
	float m_collisionLookAheadDistance;
	hkStringPtr m_name;
	unsigned __int64 m_userData;
	hkVector4f m_position;
	hkQuaternionf m_orientation;
	hkFlags<hknpBody::SpuFlagsEnum,unsigned char> m_spuFlags;
	hkRefPtr<hkLocalFrame> m_localFrame;
};
struct hknpMotionCinfo
{
	hknpMotionPropertiesId m_motionPropertiesId;
	hkBool m_enableDeactivation;
	float m_inverseMass;
	float m_massFactor;
	float m_maxLinearAccelerationDistancePerStep;
	float m_maxRotationToPreventTunneling;
	hkVector4f m_inverseInertiaLocal;
	hkVector4f m_centerOfMassWorld;
	hkQuaternionf m_orientation;
	hkVector4f m_linearVelocity;
	hkVector4f m_angularVelocity;
};
struct hknpCollisionDispatchType
{
	enum Enum {};
};
class hknpShape : public hkReferencedObject
{
public:
	enum FlagsEnum {};
	hkFlags<hknpShape::FlagsEnum,unsigned short> m_flags;
	unsigned char m_numShapeKeyBits;
	hkEnum<hknpCollisionDispatchType::Enum,unsigned char> m_dispatchType;
	float m_convexRadius;
	unsigned __int64 m_userData;
	hkRefCountedProperties* m_properties;
	unsigned char pad_0028[0x8];
};
class hknpConstraintCinfo
{
public:
	hkRefPtr<hkpConstraintData> m_constraintData;
	hknpBodyId m_bodyA;
	hknpBodyId m_bodyB;
	hkFlags<hknpConstraint::FlagsEnum,unsigned char> m_flags;
};
namespace hkBlockStreamBase {
	class Writer
	{
	public:
		hkBlockStreamBase::Stream* m_blockStream;
		hkBlockStreamBase::Block* m_currentBlock;
		int m_currentByteLocation;
		int m_currentBlockNumElems;
		hkThreadLocalBlockStreamAllocator* m_tlAllocator;
		hkBool m_finalized;
		int m_accessSize;
	};
}
template<> class hkBlockStream<unsigned char> : public hkBlockStreamBase::Stream
{
public:
	class Writer;
	class Writer : public hkBlockStreamBase::Writer
	{
	public:
	};
};
namespace hkBlockStreamBase {
	class LinkedRange : public hkBlockStreamBase::Range
	{
	public:
		hkBlockStreamBase::LinkedRange* m_next;
		unsigned char pad_0018[0x8];
	};
}
class hknpCsJacRange : public hkBlockStreamBase::LinkedRange
{
public:
	unsigned char m_solverId;
	unsigned char pad_0021[0xf];
};
class hknpCsJacAndTempsRange : public hknpCsJacRange
{
public:
	hkBlockStreamBase::Range m_tempsRange;
};
class hknpCsAtomJacRange : public hknpCsJacAndTempsRange
{
public:
};
template<> class hknpGrid<hknpCsAtomJacRange>
{
public:
	hkArray<hknpCsAtomJacRange,hkContainerHeapAllocator> m_entries;
};
class hknpCsAtomJacGrid : public hknpGrid<hknpCsAtomJacRange>
{
public:
};
class hknpCsContactJacWriter : public hkBlockStream<unsigned char>::Writer
{
public:
	struct SolveStateInfo;
	struct SolveStateInfo
	{
		int totalBytes;
		int maxNumPoints;
	};
	hknpCsContactJacWriter::SolveStateInfo m_solveStateInfo;
};
class hknpCsContactJacRange : public hknpCsJacAndTempsRange
{
public:
	hknpCsContactJacWriter::SolveStateInfo m_solveStateInfo;
	unsigned char pad_0048[0x8];
};
template<> class hknpGrid<hknpCsContactJacRange>
{
public:
	hkArray<hknpCsContactJacRange,hkContainerHeapAllocator> m_entries;
};
class hknpCsContactJacGrid : public hknpGrid<hknpCsContactJacRange>
{
public:
};
class hknpSolverData : public hkBaseObject
{
public:
	struct ThreadData;
	unsigned char pad_0008[0x8];
	hknpCsContactJacGrid m_jacMovingGrid;
	hknpCsContactJacGrid m_jacFixedGrid;
	hknpCsAtomJacGrid m_jacConstraintsGrid;
	hkBlockStream<unsigned char> m_contactSolverTempsStream;
	hkArray<hknpSolverData::ThreadData,hkContainerHeapAllocator> m_threadData;
	hknpSimulationContext* m_simulationContext;
	unsigned char pad_0158[0x8];
};
template<> class hknpGrid<hkBlockStreamBase::LinkedRange>
{
public:
	hkArray<hkBlockStreamBase::LinkedRange,hkContainerHeapAllocator> m_entries;
};
struct hknpIdxRange
{
	int m_start;
	int m_numElements;
};
template<> class hknpGrid<hknpIdxRange>
{
public:
	hkArray<hknpIdxRange,hkContainerHeapAllocator> m_entries;
};
struct hkl_ReadCheck
{
    hknpThreadSafetyCheck* m_check;
    hkl_ReadCheck(const hknpThreadSafetyCheck* check) : m_check(const_cast<hknpThreadSafetyCheck*>(check)) { m_check->acquireReadAccess(); }
    ~hkl_ReadCheck() throw() { m_check->releaseReadAccess(); }
};

void hknpDeactivationStepInfo::addAllBodyLinks(hknpWorld const & world, hkPointerMap<unsigned __int64,int,hkContainerHeapAllocator> const & bodyLinks, hknpGrid<hknpIdxRange> const & cellIdxToGlobalSolverId)
{
    for (hkPointerMap<unsigned __int64,int,hkContainerHeapAllocator>::Iterator it = bodyLinks.getIterator(); bodyLinks.isValid(it); it = bodyLinks.getNext(it))
    {
        unsigned __int64 key = bodyLinks.getKey(it);
        hknpBodyId idA((int)(key >> 32));
        hknpBodyId idB((int)key);
        const hknpBody* bodyA;
        {
            hkl_ReadCheck readCheck(&world.m_threadSafetyCheck);
            bodyA = &world.m_bodyManager.m_bodies[idA.value()];
        }
        const hknpBody* bodyB;
        {
            hkl_ReadCheck readCheck(&world.m_threadSafetyCheck);
            bodyB = &world.m_bodyManager.m_bodies[idB.value()];
        }
        if ((bodyA->m_flags.get() & 8) && (bodyB->m_flags.get() & 8))
        {
            addBodyPair(world, idA, idB, cellIdxToGlobalSolverId);
        }
    }
}
}   // namespace ns_hknpDeactivationStepInfo_addAllBodyLinks
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141757c20  Havok/physics/physics/dynamics/simulation/deactivation/hknpDeactivationManager.cpp:1279
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpDeactivationStepInfo_addAllBodyLinksSt {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?addAllBodyLinksSt@hknpDeactivationStepInfo@@QEAAXAEBVhknpWorld@@AEBV?$hkPointerMap@_KHUhkContainerHeapAllocator@@@@@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Physics/hknpPhysics.h -Gd -TP
// source: Havok/Physics/Physics/Dynamics/Simulation/Deactivation/hknpDeactivationManager.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
template<class T0> struct hkBitFieldStorage;
template<class T0> class hkBitFieldBase;
template<class T0> class hkBlockStream;
template<class T0> struct hkSignal1;
template<class T0, class T1, int V2> class hkPtrAndInt;
template<class T0, class T1> struct hkSignal2;
template<class T0, class T1, class T2> struct hkSignal3;
template<class T0> class hknpGrid;
template<class T0> class hkFixedArray;
template<class T0, class T1, int V2, class T3> struct hkFreeListArray;
template<class T0> struct hkFreeListArrayElement;
struct _LIST_ENTRY;
struct _RTL_CRITICAL_SECTION;
struct _RTL_CRITICAL_SECTION_DEBUG;
struct hkAabb16;
class hkBitField;
namespace hkBlockStreamBase {
	struct Block;
}
namespace hkBlockStreamBase {
	class LinkedRange;
}
namespace hkBlockStreamBase {
	class Range;
}
namespace hkBlockStreamBase {
	class Stream;
}
namespace hkBlockStreamBase {
	class Writer;
}
class hkBlockStreamCommandWriter;
class hkCommand;
class hkCriticalSection;
class hkIntSpaceUtil;
class hkLocalFrame;
class hkPrimaryCommandDispatcher;
class hkRefCountedProperties;
class hkSecondaryCommandDispatcher;
struct hkSignal;
struct hkSignal0;
struct hkSlot;
class hkTask;
struct hkTaskGraph;
class hkThreadLocalBlockStreamAllocator;
class hkUnionFind;
class hknpAction;
class hknpActionManager;
class hknpBody;
struct hknpBodyCinfo;
struct hknpBodyId;
struct hknpBodyIdBaseDiscriminant;
struct hknpBodyIdPair;
class hknpBodyManager;
class hknpBodyQuality;
struct hknpBodyQualityId;
struct hknpBodyQualityIdBaseDiscriminant;
class hknpBodyQualityLibrary;
class hknpBroadPhase;
class hknpBroadPhaseConfig;
struct hknpClosestPointsQuery;
struct hknpCollisionCache;
class hknpCollisionCacheManager;
class hknpCollisionCacheRange;
class hknpCollisionCacheStream;
struct hknpCollisionCacheType;
class hknpCollisionDetector;
struct hknpCollisionDispatchType;
class hknpCollisionDispatcher;
class hknpCollisionFilter;
struct hknpCollisionFlags;
class hknpCollisionQueryCollector;
struct hknpCollisionQueryContext;
class hknpCollisionQueryDispatcherBase;
class hknpCommandGrid;
class hknpConstraint;
class hknpConstraintAtomSolver;
class hknpConstraintCinfo;
class hknpConstraintManager;
class hknpConstraintSolver;
class hknpContactConstraintSolver;
struct hknpContactSolverType;
class hknpCsAtomJacGrid;
class hknpCsAtomJacRange;
class hknpCsContactJacGrid;
struct hknpCsContactJacInjector;
class hknpCsContactJacRange;
class hknpCsContactJacWriter;
class hknpCsJacAndTempsRange;
class hknpCsJacRange;
class hknpDeactivatedIsland;
class hknpDeactivationManager;
struct hknpDeactivationState;
class hknpDeactivationStepInfo;
struct hknpDeactivationThreadData;
class hknpEventDispatcher;
struct hknpIdxRange;
struct hknpImmediateConstraintIdDiscriminant;
class hknpInplaceTriangleShape;
class hknpInternalCommandProcessor;
struct hknpIslandIdDiscriminant;
class hknpMaterial;
struct hknpMaterialId;
struct hknpMaterialIdBaseDiscriminant;
class hknpMaterialLibrary;
class hknpModifier;
class hknpModifierManager;
class hknpMotion;
struct hknpMotionCinfo;
struct hknpMotionId;
struct hknpMotionIdBaseDiscriminant;
class hknpMotionManager;
class hknpMotionProperties;
struct hknpMotionPropertiesId;
struct hknpMotionPropertiesIdBaseDiscriminant;
class hknpMotionPropertiesLibrary;
class hknpNullShapeTagCodec;
class hknpPostCollideTask;
class hknpPostSolveTask;
struct hknpQueryFilterData;
class hknpShape;
struct hknpShapeCastQuery;
class hknpShapeManager;
struct hknpShapeQueryInfo;
class hknpShapeSignals;
class hknpShapeTagCodec;
class hknpSimulation;
class hknpSimulationContext;
class hknpSimulationThreadContext;
class hknpSolverData;
struct hknpSolverIdDiscriminant;
class hknpSolverStepInfo;
class hknpSolverSumVelocity;
class hknpSolverVelocity;
class hknpSpaceSplitter;
struct hknpSpaceSplitterData;
class hknpSurfaceVelocity;
class hknpThreadSafetyCheck;
class hknpTriangleShape;
class hknpWeldingModifier;
class hknpWorld;
struct hknpWorldCinfo;
struct hknpWorldSignals;
struct hkpConstraintAtom;
class hkpConstraintData;
struct hkpConstraintRuntime;
template<> struct hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> >
{
	hkArray<unsigned int,hkContainerHeapAllocator> m_words;
	int m_numBits;
};
template<> class hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > >
{
public:
	hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > m_storage;
};
class hkBitField : public hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > >
{
public:
};
struct hknpDeactivationThreadData
{
	hkBitField m_solverVelOkToDeactivate;
	unsigned char pad_0018[0x8];
};
class hknpDeactivationStepInfo
{
public:
	void addAllBodyLinksSt(hknpWorld const & world, hkPointerMap<unsigned __int64,int,hkContainerHeapAllocator> const & bodyLinks);
	void addBodyPairSt(hknpWorld const & world, hknpBodyId aIdx, hknpBodyId bIdx);
	hkUnionFind* m_unionFind;
	hkFixedArray<int>* m_buffer;
	hknpDeactivationThreadData m_data[12];
	int m_numBodies;
	int m_numThreads;
	bool m_canAddEdges;
};
namespace hkBlockStreamBase {
	class Stream
	{
	public:
		hkBlockStreamAllocator* m_allocator;
		int m_numTotalElements;
		hkBlockStreamBase::Stream* m_blockStreamPpu;
		hkBool m_partiallyFreed;
		hkBool m_zeroNewBlocks;
		hkBool m_isLocked;
		hkBool m_spuWronglySentConsumedBlockStreamBack;
		hkInplaceArrayAligned16<hkBlockStreamBase::Block *,24,hkContainerHeapAllocator> m_blocks;
	};
}
template<> class hkBlockStream<char> : public hkBlockStreamBase::Stream
{
public:
};
class hkIntSpaceUtil
{
public:
	hkVector4f m_bitOffsetLow;
	hkVector4f m_bitOffsetHigh;
	hkVector4f m_bitScale;
	hkVector4f m_bitScaleInv;
	hkAabb m_aabb;
};
struct hknpBodyId : public hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>
{
	hknpBodyId() {}
	explicit hknpBodyId(int value) : hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>(value) {}
	hknpBodyId(const hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>& handle) : hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>(handle) {}
};
class hknpBodyManager
{
public:
	struct PropertyBuffer;
	struct ScheduledBodyChange;
	enum ScheduledBodyFlagsEnum {};
	hknpWorld* m_world;
	hknpMotionManager* m_motionManager;
	hkArray<hknpBody,hkContainerHeapAllocator> m_bodies;
	hkBool m_bodyBufferIsUserOwned;
	hknpBodyId m_firstFreeBodyId;
	hkArray<hkAabb16,hkContainerHeapAllocator> m_previousAabbs;
	hkArray<hkStringPtr,hkContainerHeapAllocator> m_bodyNames;
	hkMap<unsigned short,hknpBodyManager::PropertyBuffer *,hkMapOperations<unsigned short>,hkContainerHeapAllocator> m_propertyMap;
	unsigned int m_numAllocatedBodies;
	unsigned int m_numMarkedBodies;
	unsigned int m_peakBodyIndex;
	hkArray<hknpBodyId,hkContainerHeapAllocator> m_activeBodyIds;
	hkArray<unsigned char,hkContainerHeapAllocator> m_bodyIdToCellIndexMap;
	hkArray<hknpBodyManager::ScheduledBodyChange,hkContainerHeapAllocator> m_scheduledBodyChanges;
	hkArray<unsigned int,hkContainerHeapAllocator> m_scheduledBodyChangeIndices;
	hkArray<hknpBodyId,hkContainerHeapAllocator> m_bodiesToAddAsActive;
	hkArray<hknpBodyId,hkContainerHeapAllocator> m_bodiesToAddAsInactive;
};
class hknpConstraintManager
{
public:
	hknpWorld* m_world;
	hknpConstraint* m_constraintBuffer;
	unsigned int m_capacity;
	hkBool m_constraintBufferIsUserOwned;
	hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> m_firstDestroyedConstraintId;
	hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> m_firstFreeConstraintId;
	unsigned int m_numAllocatedConstraints;
	unsigned int m_numDestroyedConstraints;
	hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> m_peakConstraintId;
};
struct hknpContactSolverType
{
	enum Enum {};
};
struct hknpMotionId : public hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>
{
	hknpMotionId() {}
	explicit hknpMotionId(int value) : hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>(value) {}
	hknpMotionId(const hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>& handle) : hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>(handle) {}
};
class hknpMotionManager
{
public:
	struct CellData;
	hknpBodyManager* m_bodyManager;
	hkArray<hknpMotion,hkContainerHeapAllocator> m_motions;
	hkBool m_motionBufferIsUserOwned;
	hknpMotionId m_firstFreeMotionId;
	hknpMotionId m_firstMarkedMotionId;
	unsigned int m_numAllocatedMotions;
	unsigned int m_numMarkedMotions;
	unsigned int m_peakMotionIndex;
	hkArray<hknpMotionManager::CellData,hkContainerHeapAllocator> m_activeMotionGrid;
	hkBool m_isLocked;
};
class hknpShapeManager
{
public:
	struct MutableShapeInfo;
	hkArray<hknpShapeManager::MutableShapeInfo *,hkContainerHeapAllocator> m_mutableShapeInfos;
	hkArray<hknpShapeManager::MutableShapeInfo *,hkContainerHeapAllocator> m_freeMutableShapeInfos;
	hkBool m_isAnyShapeMutated;
};
struct _RTL_CRITICAL_SECTION
{
	_RTL_CRITICAL_SECTION_DEBUG* DebugInfo;
	long LockCount;
	long RecursionCount;
	void* OwningThread;
	void* LockSemaphore;
	unsigned __int64 SpinCount;
};
class hkCriticalSection
{
public:
	_RTL_CRITICAL_SECTION m_section;
};
class hknpThreadSafetyCheck
{
public:
	struct State;
	struct State
	{
		unsigned int m_numReaders : 5;
		unsigned int m_numWriters : 3;
		unsigned int m_writerThreadId : 24;
	};
	void acquireReadAccess();
	void releaseReadAccess();
	hknpThreadSafetyCheck::State m_state;
	hkCriticalSection m_criticalSection;
	hkBool m_enabled;
};
struct hknpWorldCinfo
{
	enum LeavingBroadPhaseBehavior {};
	enum SimulationType {};
	int m_bodyBufferCapacity;
	hknpBody* m_userBodyBuffer;
	int m_motionBufferCapacity;
	hknpMotion* m_userMotionBuffer;
	int m_constraintBufferCapacity;
	hknpConstraint* m_userConstraintBuffer;
	hkBlockStreamAllocator* m_persistentStreamAllocator;
	hkRefPtr<hknpMaterialLibrary> m_materialLibrary;
	hkRefPtr<hknpMotionPropertiesLibrary> m_motionPropertiesLibrary;
	hkRefPtr<hknpBodyQualityLibrary> m_qualityLibrary;
	hkEnum<hknpWorldCinfo::SimulationType,unsigned char> m_simulationType;
	int m_numSplitterCells;
	hkVector4f m_gravity;
	hkBool m_enableContactCaching;
	hkBool m_mergeEventsBeforeDispatch;
	hkEnum<hknpWorldCinfo::LeavingBroadPhaseBehavior,unsigned char> m_leavingBroadPhaseBehavior;
	hkAabb m_broadPhaseAabb;
	hkRefPtr<hknpBroadPhaseConfig> m_broadPhaseConfig;
	hkRefPtr<hknpCollisionFilter> m_collisionFilter;
	hkRefPtr<hknpShapeTagCodec> m_shapeTagCodec;
	float m_collisionTolerance;
	float m_relativeCollisionAccuracy;
	hkBool m_enableWeldingForDefaultObjects;
	hkBool m_enableWeldingForCriticalObjects;
	float m_solverTau;
	float m_solverDamp;
	int m_solverIterations;
	int m_solverMicrosteps;
	float m_defaultSolverTimestep;
	float m_maxApproachSpeedForHighQualitySolver;
	hkBool m_enableDeactivation;
	hkBool m_deleteCachesOnDeactivation;
	int m_largeIslandSize;
	hkBool m_enableSolverDynamicScheduling;
	hknpContactSolverType::Enum m_contactSolverType;
	float m_unitScale;
	hkBool m_applyUnitScaleToStaticConstants;
};
template<> class hkPtrAndInt<hkSlot,unsigned int,3>
{
public:
	unsigned __int64 m_ptrAndInt;
};
struct hkSlot
{
	virtual ~hkSlot();
	hkPtrAndInt<hkSlot,unsigned int,3> m_next;
	void* m_object;
};
struct hkSignal
{
	hkPtrAndInt<hkSlot,unsigned int,3> m_slots;
};
template<> struct hkSignal1<hknpWorld *> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> > : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hkVector4f const &> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpBodyId> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpBodyManager *> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpConstraint *> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpConstraintManager *> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpMotionId> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpMotionManager *> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpSolverData *> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpStepInput const &> : public hkSignal
{
};
template<> struct hkSignal3<hknpWorld *,hknpBodyCinfo const *,hknpBodyId> : public hkSignal
{
};
template<> struct hkSignal3<hknpWorld *,hknpBodyId,bool> : public hkSignal
{
};
template<> struct hkSignal3<hknpWorld *,hknpBodyId,hkRefPtr<hknpShape const > &> : public hkSignal
{
};
template<> struct hkSignal3<hknpWorld *,hknpBodyId,hknpBodyId> : public hkSignal
{
};
template<> struct hkSignal3<hknpWorld *,hknpBodyId,hknpMotionId> : public hkSignal
{
};
template<> struct hkSignal3<hknpWorld *,hknpConstraintCinfo const *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> > : public hkSignal
{
};
template<> struct hkSignal3<hknpWorld *,hknpMotionCinfo const *,hknpMotionId> : public hkSignal
{
};
struct hknpWorldSignals
{
	struct BodyAddedSignal;
	struct BodyAttachToCompoundSignal;
	struct BodyBufferChangedSignal;
	struct BodyBufferFullSignal;
	struct BodyChangedSignal;
	struct BodyCreatedSignal;
	struct BodyDestroyedSignal;
	struct BodyDetachToCompoundSignal;
	struct BodyRemovedSignal;
	struct BodyShapeSetSignal;
	struct BodySwitchStaticDynamicSignal;
	struct ConstraintBufferChangedSignal;
	struct ConstraintBufferFullSignal;
	struct ConstraintCreatedSignal;
	struct ConstraintDestroyedSignal;
	struct ConstraintDisabledSignal;
	struct ConstraintEnabledSignal;
	struct ImmediateConstraintAddedSignal;
	struct MotionBufferChangedSignal;
	struct MotionBufferFullSignal;
	struct MotionCreatedSignal;
	struct MotionDestroyedSignal;
	struct PostCollideSignal;
	struct PostSolveSignal;
	struct PreCollideSignal;
	struct PreSolveSignal;
	struct StaticBodyMovedSignal;
	struct WorldDestroyedSignal;
	struct WorldShiftedSignal;
	struct WorldDestroyedSignal : public hkSignal1<hknpWorld *>
	{
	};
	struct WorldShiftedSignal : public hkSignal2<hknpWorld *,hkVector4f const &>
	{
	};
	struct BodyBufferFullSignal : public hkSignal2<hknpWorld *,hknpBodyManager *>
	{
	};
	struct BodyBufferChangedSignal : public hkSignal2<hknpWorld *,hknpBodyManager *>
	{
	};
	struct BodyCreatedSignal : public hkSignal3<hknpWorld *,hknpBodyCinfo const *,hknpBodyId>
	{
	};
	struct BodyAddedSignal : public hkSignal2<hknpWorld *,hknpBodyId>
	{
	};
	struct BodyRemovedSignal : public hkSignal2<hknpWorld *,hknpBodyId>
	{
	};
	struct BodyDestroyedSignal : public hkSignal2<hknpWorld *,hknpBodyId>
	{
	};
	struct MotionBufferFullSignal : public hkSignal2<hknpWorld *,hknpMotionManager *>
	{
	};
	struct MotionBufferChangedSignal : public hkSignal2<hknpWorld *,hknpMotionManager *>
	{
	};
	struct MotionCreatedSignal : public hkSignal3<hknpWorld *,hknpMotionCinfo const *,hknpMotionId>
	{
	};
	struct MotionDestroyedSignal : public hkSignal2<hknpWorld *,hknpMotionId>
	{
	};
	struct StaticBodyMovedSignal : public hkSignal2<hknpWorld *,hknpBodyId>
	{
	};
	struct BodySwitchStaticDynamicSignal : public hkSignal3<hknpWorld *,hknpBodyId,bool>
	{
	};
	struct BodyAttachToCompoundSignal : public hkSignal3<hknpWorld *,hknpBodyId,hknpBodyId>
	{
	};
	struct BodyDetachToCompoundSignal : public hkSignal3<hknpWorld *,hknpBodyId,hknpMotionId>
	{
	};
	struct BodyShapeSetSignal : public hkSignal3<hknpWorld *,hknpBodyId,hkRefPtr<hknpShape const > &>
	{
	};
	struct BodyChangedSignal : public hkSignal2<hknpWorld *,hknpBodyId>
	{
	};
	struct ConstraintBufferFullSignal : public hkSignal2<hknpWorld *,hknpConstraintManager *>
	{
	};
	struct ConstraintBufferChangedSignal : public hkSignal2<hknpWorld *,hknpConstraintManager *>
	{
	};
	struct ConstraintCreatedSignal : public hkSignal3<hknpWorld *,hknpConstraintCinfo const *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >
	{
	};
	struct ConstraintDestroyedSignal : public hkSignal2<hknpWorld *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >
	{
	};
	struct ConstraintEnabledSignal : public hkSignal2<hknpWorld *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >
	{
	};
	struct ConstraintDisabledSignal : public hkSignal2<hknpWorld *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >
	{
	};
	struct ImmediateConstraintAddedSignal : public hkSignal2<hknpWorld *,hknpConstraint *>
	{
	};
	struct PreCollideSignal : public hkSignal2<hknpWorld *,hknpStepInput const &>
	{
	};
	struct PostCollideSignal : public hkSignal2<hknpWorld *,hknpSolverData *>
	{
	};
	struct PreSolveSignal : public hkSignal2<hknpWorld *,hknpSolverData *>
	{
	};
	struct PostSolveSignal : public hkSignal1<hknpWorld *>
	{
	};
	hknpWorldSignals::WorldDestroyedSignal m_worldDestroyed;
	hknpWorldSignals::WorldShiftedSignal m_worldShifted;
	hknpWorldSignals::BodyBufferFullSignal m_bodyBufferFull;
	hknpWorldSignals::BodyBufferChangedSignal m_bodyBufferChanged;
	hknpWorldSignals::BodyCreatedSignal m_bodyCreated;
	hknpWorldSignals::BodyAddedSignal m_bodyAdded;
	hknpWorldSignals::BodyRemovedSignal m_bodyRemoved;
	hknpWorldSignals::BodyDestroyedSignal m_bodyDestroyed;
	hknpWorldSignals::MotionBufferFullSignal m_motionBufferFull;
	hknpWorldSignals::MotionBufferChangedSignal m_motionBufferChanged;
	hknpWorldSignals::MotionCreatedSignal m_motionCreated;
	hknpWorldSignals::MotionDestroyedSignal m_motionDestroyed;
	hknpWorldSignals::StaticBodyMovedSignal m_staticBodyMoved;
	hknpWorldSignals::BodySwitchStaticDynamicSignal m_bodySwitchStaticDynamic;
	hknpWorldSignals::BodyAttachToCompoundSignal m_bodyAttached;
	hknpWorldSignals::BodyDetachToCompoundSignal m_bodyDetached;
	hknpWorldSignals::BodyShapeSetSignal m_bodyShapeChanged;
	hknpWorldSignals::BodyChangedSignal m_bodyChanged;
	hknpWorldSignals::ConstraintBufferFullSignal m_constraintBufferFull;
	hknpWorldSignals::ConstraintBufferChangedSignal m_constraintBufferChanged;
	hknpWorldSignals::ConstraintCreatedSignal m_constraintCreated;
	hknpWorldSignals::ConstraintDestroyedSignal m_constraintDestroyed;
	hknpWorldSignals::ConstraintEnabledSignal m_constraintEnabled;
	hknpWorldSignals::ConstraintDisabledSignal m_constraintDisabled;
	hknpWorldSignals::ImmediateConstraintAddedSignal m_immediateConstraintAdded;
	hknpWorldSignals::PreCollideSignal m_preCollide;
	hknpWorldSignals::PostCollideSignal m_postCollide;
	hknpWorldSignals::PreSolveSignal m_preSolve;
	hknpWorldSignals::PostSolveSignal m_postSolve;
};
class hknpWorld : public hkReferencedObject
{
public:
	enum SimulationStage {};
	hknpBodyManager m_bodyManager;
	hknpMotionManager m_motionManager;
	hknpConstraintManager m_constraintManager;
	hknpModifierManager* m_modifierManager;
	hkRefPtr<hkBlockStreamAllocator> m_persistentStreamAllocator;
	hkBlockStreamAllocator* m_stepLocalStreamAllocator;
	hknpSimulation* m_simulation;
	hknpSpaceSplitter* m_spaceSplitter;
	hknpBroadPhase* m_broadPhase;
	hkIntSpaceUtil m_intSpaceUtil;
	hkSimdFloat32 m_collisionTolerance;
	hknpCollisionCacheManager* m_collisionCacheManager;
	hknpCollisionDispatcher* m_collisionDispatcher;
	hknpCollisionQueryDispatcherBase* m_collisionQueryDispatcher;
	hkBool m_contactCachingEnabled;
	hkBlockStream<char> m_lastFrameContactData;
	hknpContactSolverType::Enum m_contactSolverType;
	hknpContactConstraintSolver* m_contactSolver;
	hknpConstraintAtomSolver* m_constraintAtomSolver;
	hknpSolverInfo m_solverInfo;
	hkBool m_enableSolverDynamicScheduling;
	hkArray<hknpSolverVelocity,hkContainerHeapAllocator> m_solverVelocities;
	hkArray<hknpSolverSumVelocity,hkContainerHeapAllocator> m_solverSumVelocities;
	hkBool m_deactivationEnabled;
	hknpDeactivationManager* m_deactivationManager;
	hkBool m_deleteCachesOnDeactivation;
	hknpWorldSignals m_signals;
	hkPrimaryCommandDispatcher* m_commandDispatcher;
	hkRefPtr<hkSecondaryCommandDispatcher> m_traceDispatcher;
	unsigned __int64 m_userData;
	hkVector4f m_gravity;
	hkRefPtr<hkReferencedObject> m_defaultModifierSet;
	hkRefPtr<hknpMaterialLibrary> m_materialLibrary;
	hkRefPtr<hknpMotionPropertiesLibrary> m_motionPropertiesLibrary;
	hkRefPtr<hknpBodyQualityLibrary> m_qualityLibrary;
	hkBitField m_dirtyMaterials;
	hkBitField m_dirtyQualities;
	hknpShapeManager m_shapeManager;
	hkRefPtr<hknpShapeTagCodec> m_shapeTagCodec;
	hknpNullShapeTagCodec* m_nullShapeTagCodec;
	hkRefPtr<hknpEventDispatcher> m_eventDispatcher;
	hkRefPtr<hknpInternalCommandProcessor> m_internalPhysicsCommandDispatcher;
	hkBool m_consistencyChecksEnabled;
	hknpPostCollideTask* m_postCollideTask;
	hknpPostSolveTask* m_postSolveTask;
	hkEnum<hknpWorld::SimulationStage,unsigned int> m_simulationStage;
	hknpSimulationContext* m_simulationContext;
	hknpActionManager* m_actionManager;
	hkEnum<hknpWorldCinfo::SimulationType,unsigned char> m_simulationType;
	hkBool m_mergeEventsBeforeDispatch;
	hkEnum<hknpWorldCinfo::LeavingBroadPhaseBehavior,unsigned char> m_leavingBroadPhaseBehavior;
	hknpThreadSafetyCheck m_threadSafetyCheck;
};
struct hkAabb16
{
	unsigned short m_min[3];
	unsigned short m_key;
	unsigned short m_max[3];
	unsigned short m_key1;
};
struct hknpBodyQualityId : public hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>
{
	hknpBodyQualityId() {}
	explicit hknpBodyQualityId(int value) : hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>(value) {}
	hknpBodyQualityId(const hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>& handle) : hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>(handle) {}
};
struct hknpCollisionFlags : public hkFlags<void,int>
{
};
struct hknpMaterialId : public hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>
{
	hknpMaterialId() {}
	explicit hknpMaterialId(int value) : hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>(value) {}
	hknpMaterialId(const hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>& handle) : hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>(handle) {}
};
class hknpBody
{
public:
	enum SpuFlagsEnum {};
	hkTransformf m_transform;
	hknpCollisionFlags m_flags;
	unsigned int m_collisionFilterInfo;
	const hknpShape* m_shape;
	hkAabb16 m_aabb;
	hknpBodyId m_id;
	hknpBodyId m_nextAttachedBodyId;
	hknpMotionId m_motionId;
	unsigned int m_broadPhaseId;
	hknpMaterialId m_materialId;
	hknpBodyQualityId m_qualityId;
	unsigned char m_timAngle;
	unsigned short m_maxTimDistance;
	unsigned short m_maxContactDistance;
	unsigned int m_indexIntoActiveListOrDeactivatedIslandId;
	hkHalf m_radiusOfComCenteredBoundingSphere;
	hkFlags<hknpBody::SpuFlagsEnum,unsigned char> m_spuFlags;
	unsigned char m_shapeSizeDiv16;
	hkPackedUnitVector<4> m_motionToBodyRotation;
	unsigned __int64 m_userData;
};
struct hknpBodyIdBaseDiscriminant
{
};
struct hknpMotionPropertiesId : public hkHandle<unsigned short,65535,hknpMotionPropertiesIdBaseDiscriminant>
{
	hknpMotionPropertiesId() {}
	explicit hknpMotionPropertiesId(int value) : hkHandle<unsigned short,65535,hknpMotionPropertiesIdBaseDiscriminant>(value) {}
	hknpMotionPropertiesId(const hkHandle<unsigned short,65535,hknpMotionPropertiesIdBaseDiscriminant>& handle) : hkHandle<unsigned short,65535,hknpMotionPropertiesIdBaseDiscriminant>(handle) {}
};
struct hknpMotionIdBaseDiscriminant
{
};
class hkpConstraintData : public hkReferencedObject
{
public:
	enum ConstraintType {};
	unsigned __int64 m_userData;
};
class hknpConstraint
{
public:
	enum FlagsEnum {};
	hknpBodyId m_bodyIdA;
	hknpBodyId m_bodyIdB;
	hkRefPtr<hkpConstraintData> m_data;
	hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> m_id;
	hkHandle<unsigned short,65535,hknpImmediateConstraintIdDiscriminant> m_immediateId;
	hkFlags<hknpConstraint::FlagsEnum,unsigned char> m_flags;
	hkEnum<hkpConstraintData::ConstraintType,unsigned char> m_type;
	const hkpConstraintAtom* m_atoms;
	unsigned short m_sizeOfAtoms;
	unsigned short m_sizeOfSchemas;
	unsigned char m_numSolverResults;
	unsigned char m_numSolverElemTemps;
	unsigned short m_runtimeSize;
	hkpConstraintRuntime* m_runtime;
	unsigned __int64 m_userData;
};
namespace hkBlockStreamBase {
	class Range
	{
	public:
		hkBlockStreamBase::Block* m_startBlock;
		unsigned short m_startByteLocation;
		unsigned short m_startBlockNumElements;
		int m_numElements;
	};
}
struct hknpBodyCinfo
{
	const hknpShape* m_shape;
	hknpBodyId m_reservedBodyId;
	hknpMotionId m_motionId;
	hknpBodyQualityId m_qualityId;
	hknpMaterialId m_materialId;
	unsigned int m_collisionFilterInfo;
	hknpCollisionFlags m_flags;
	float m_collisionLookAheadDistance;
	hkStringPtr m_name;
	unsigned __int64 m_userData;
	hkVector4f m_position;
	hkQuaternionf m_orientation;
	hkFlags<hknpBody::SpuFlagsEnum,unsigned char> m_spuFlags;
	hkRefPtr<hkLocalFrame> m_localFrame;
};
struct hknpMotionCinfo
{
	hknpMotionPropertiesId m_motionPropertiesId;
	hkBool m_enableDeactivation;
	float m_inverseMass;
	float m_massFactor;
	float m_maxLinearAccelerationDistancePerStep;
	float m_maxRotationToPreventTunneling;
	hkVector4f m_inverseInertiaLocal;
	hkVector4f m_centerOfMassWorld;
	hkQuaternionf m_orientation;
	hkVector4f m_linearVelocity;
	hkVector4f m_angularVelocity;
};
struct hknpCollisionDispatchType
{
	enum Enum {};
};
class hknpShape : public hkReferencedObject
{
public:
	enum FlagsEnum {};
	hkFlags<hknpShape::FlagsEnum,unsigned short> m_flags;
	unsigned char m_numShapeKeyBits;
	hkEnum<hknpCollisionDispatchType::Enum,unsigned char> m_dispatchType;
	float m_convexRadius;
	unsigned __int64 m_userData;
	hkRefCountedProperties* m_properties;
	unsigned char pad_0028[0x8];
};
class hknpConstraintCinfo
{
public:
	hkRefPtr<hkpConstraintData> m_constraintData;
	hknpBodyId m_bodyA;
	hknpBodyId m_bodyB;
	hkFlags<hknpConstraint::FlagsEnum,unsigned char> m_flags;
};
namespace hkBlockStreamBase {
	class Writer
	{
	public:
		hkBlockStreamBase::Stream* m_blockStream;
		hkBlockStreamBase::Block* m_currentBlock;
		int m_currentByteLocation;
		int m_currentBlockNumElems;
		hkThreadLocalBlockStreamAllocator* m_tlAllocator;
		hkBool m_finalized;
		int m_accessSize;
	};
}
template<> class hkBlockStream<unsigned char> : public hkBlockStreamBase::Stream
{
public:
	class Writer;
	class Writer : public hkBlockStreamBase::Writer
	{
	public:
	};
};
namespace hkBlockStreamBase {
	class LinkedRange : public hkBlockStreamBase::Range
	{
	public:
		hkBlockStreamBase::LinkedRange* m_next;
		unsigned char pad_0018[0x8];
	};
}
class hknpCsJacRange : public hkBlockStreamBase::LinkedRange
{
public:
	unsigned char m_solverId;
	unsigned char pad_0021[0xf];
};
class hknpCsJacAndTempsRange : public hknpCsJacRange
{
public:
	hkBlockStreamBase::Range m_tempsRange;
};
class hknpCsAtomJacRange : public hknpCsJacAndTempsRange
{
public:
};
template<> class hknpGrid<hknpCsAtomJacRange>
{
public:
	hkArray<hknpCsAtomJacRange,hkContainerHeapAllocator> m_entries;
};
class hknpCsAtomJacGrid : public hknpGrid<hknpCsAtomJacRange>
{
public:
};
class hknpCsContactJacWriter : public hkBlockStream<unsigned char>::Writer
{
public:
	struct SolveStateInfo;
	struct SolveStateInfo
	{
		int totalBytes;
		int maxNumPoints;
	};
	hknpCsContactJacWriter::SolveStateInfo m_solveStateInfo;
};
class hknpCsContactJacRange : public hknpCsJacAndTempsRange
{
public:
	hknpCsContactJacWriter::SolveStateInfo m_solveStateInfo;
	unsigned char pad_0048[0x8];
};
template<> class hknpGrid<hknpCsContactJacRange>
{
public:
	hkArray<hknpCsContactJacRange,hkContainerHeapAllocator> m_entries;
};
class hknpCsContactJacGrid : public hknpGrid<hknpCsContactJacRange>
{
public:
};
class hknpSolverData : public hkBaseObject
{
public:
	struct ThreadData;
	unsigned char pad_0008[0x8];
	hknpCsContactJacGrid m_jacMovingGrid;
	hknpCsContactJacGrid m_jacFixedGrid;
	hknpCsAtomJacGrid m_jacConstraintsGrid;
	hkBlockStream<unsigned char> m_contactSolverTempsStream;
	hkArray<hknpSolverData::ThreadData,hkContainerHeapAllocator> m_threadData;
	hknpSimulationContext* m_simulationContext;
	unsigned char pad_0158[0x8];
};
struct hkl_ReadCheck
{
    hknpThreadSafetyCheck* m_check;
    hkl_ReadCheck(hknpThreadSafetyCheck* check) : m_check(check) { m_check->acquireReadAccess(); }
    ~hkl_ReadCheck() { m_check->releaseReadAccess(); }
};

inline const hknpBody& hkl_getBody(const hknpWorld* world, const hknpBodyId& bodyId)
{
    hkl_ReadCheck check(&const_cast<hknpWorld*>(world)->m_threadSafetyCheck);
    return world->m_bodyManager.m_bodies[(int)bodyId.value()];
}

void hknpDeactivationStepInfo::addAllBodyLinksSt(hknpWorld const & world, hkPointerMap<unsigned __int64,int,hkContainerHeapAllocator> const & bodyLinks)
{
    for (hkPointerMap<unsigned __int64,int,hkContainerHeapAllocator>::Iterator it = bodyLinks.getIterator(); bodyLinks.isValid(it); it = bodyLinks.getNext(it))
    {
        unsigned __int64 key = bodyLinks.getKey(it);
        hknpBodyId idA = hknpBodyId((int)(key >> 32));
        hknpBodyId idB = hknpBodyId((int)key);
        const hknpBody& a = hkl_getBody(&world, idA);
        const hknpBody& b = hkl_getBody(&world, idB);
        if (a.m_flags.get() & 8)
        {
            if (b.m_flags.get() & 8)
            {
                addBodyPairSt(world, idA, idB);
            }
        }
    }
}
}   // namespace ns_hknpDeactivationStepInfo_addAllBodyLinksSt
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141757d70  Havok/physics/physics/dynamics/simulation/deactivation/hknpDeactivationManager.cpp:1301
namespace ns_hknpDeactivationStepInfo_addActiveBodyPairsBegin {
struct hknpDeactivationStepInfo;

struct hknpDeactivationStepInfo
{
    hkUnionFind* m_unionFind; // +0x0
    void* addActiveBodyPairsBegin();
};



void* hknpDeactivationStepInfo::addActiveBodyPairsBegin()
{
    void* value = m_unionFind;
    m_unionFind->m_isCollapsed = 0;
    return value;
}
}   // namespace ns_hknpDeactivationStepInfo_addActiveBodyPairsBegin

// @f4 0x141757d90  Havok/physics/physics/dynamics/simulation/deactivation/hknpDeactivationManager.cpp:1313
namespace ns_hknpDeactivationStepInfo_addActiveBodyPairs_hknpDeactivationManager {
struct Object;
struct hknpDeactivationStepInfo;
struct Object3;

struct Object
{
    int m0;
    uint32_t m4;
};

struct hknpDeactivationStepInfo
{
    void* __restrict m0;
    Object* hknpDeactivationStepInfo_addActiveBodyPairs_hknpDeactivationManager();
};

struct Object3
{
    uint8_t pad0[0xc];
    unsigned char mc;
};

struct StackObj20
{
    uint8_t pad0[0x8];
    Object3* m8;
    uint8_t pad10[0x4];
    int m14;
};

void* hkBlockStreamBase_Reader_setToStartOfStream(void*);
void* hkBlockStreamBase_Reader_advanceToNewBlock(void*);
void* hkUnionFind_addEdge(void*, unsigned int, int);

Object* hknpDeactivationStepInfo::hknpDeactivationStepInfo_addActiveBodyPairs_hknpDeactivationManager()
{
    StackObj20 reader;
    hkBlockStreamBase_Reader_setToStartOfStream(&reader);
    void* value2;
    value2 = reader.m8;
    Object* cur;
    cur = (Object*)value2;
    while (cur)
    {
        hkUnionFind_addEdge(this->m0, cur->m0, (&cur->m4)[0]);
        reader.m14 = (&reader.m14)[0] - 1;
        void* __restrict value6;
        if (reader.m14 > 0)
        {
            value6 = &reader.m8->mc;
            reader.m8 = (Object3*)&reader.m8->mc;
        }
        else
        {
            value6 = (hkBlockStreamBase_Reader_advanceToNewBlock(&reader));
        }
        cur = (Object*)value6;
    }
    return cur;
}
}   // namespace ns_hknpDeactivationStepInfo_addActiveBodyPairs_hknpDeactivationManager

// @f4 0x141757e00  Havok/physics/physics/dynamics/simulation/deactivation/hknpDeactivationManager.cpp:1326
namespace ns_hknpDeactivationStepInfo_addActiveBodyPairs_hknpGrid {
void hkBlockStreamBase_Reader_setToStartOfStream(__int64);
__int64 hkBlockStreamBase_Reader_advanceToNewBlock(__int64);
void hkUnionFind_addEdge(__int64, int, int, __int64);

__int64 hknpDeactivationStepInfo_addActiveBodyPairs_hknpGrid(__int64 obj, __int64 stream, __int64 cellInfo)
{
    struct Locals {
        __int64 first;
        __int64 second;
        int third;
        int fourth;
    } reader;
    __int64 ptr;
    unsigned int value;
    hkBlockStreamBase_Reader_setToStartOfStream((__int64)&reader);
    __int64 result = reader.second;
    if (result != 0) {
        do {
            ptr = *(__int64*)cellInfo;
            hkUnionFind_addEdge(*(__int64*)obj, (unsigned int)*(int*)(ptr + (__int64)(unsigned int)*(unsigned char*)(result + 8) * 8) + *(int*)result, (unsigned int)*(int*)(ptr + (__int64)(unsigned int)*(unsigned char*)(result + 9) * 8) + *(int*)(result + 4), ptr);
            value = (unsigned int)reader.fourth - 1;
            reader.fourth = value;
            if ((int)value > 0) {
                result = (__int64)reader.second + 12;
                reader.second = result;
            } else {
                result = hkBlockStreamBase_Reader_advanceToNewBlock((__int64)&reader);
            }
        } while (result != 0);
    }
    return result;
}
}   // namespace ns_hknpDeactivationStepInfo_addActiveBodyPairs_hknpGrid

// @f4 0x141757e90  Havok/physics/physics/dynamics/simulation/deactivation/hknpDeactivationManager.cpp:1306
namespace ns_hknpDeactivationStepInfo_addActiveBodyPairsEnd {
struct hknpDeactivationStepInfo;

struct hknpDeactivationStepInfo
{
    uint8_t pad0[0x198];
    unsigned char m_canAddEdges; // +0x198
    void addActiveBodyPairsEnd();
};


void hknpDeactivationStepInfo::addActiveBodyPairsEnd()
{
    m_canAddEdges = 0;
}
}   // namespace ns_hknpDeactivationStepInfo_addActiveBodyPairsEnd

// @f4 0x141757ea0  Havok/physics/physics/dynamics/simulation/deactivation/hknpDeactivationManager.cpp:1343
namespace ns_hknpDeactivationStepInfo_combineActivityBitFields {
class hkUnionFind;


template <typename Storage>
class hkBitFieldBase
{
public:
    void setSizeAndFill(int start, int numBits, int fillValue);
    inline int getSize() const { return m_storage.m_numBits; }

    Storage m_storage;
};

class hkBitField : public hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator> > >
{
};

struct hknpDeactivationThreadData
{
    hkBitField m_activityBitField;
    hkUint64 unk18;
};

class hknpDeactivationStepInfo
{
public:
    void combineActivityBitFields(hkBitField& out);

    hkUnionFind* m_unionFind;
    hkFixedArray<int>* m_buffer;
    hknpDeactivationThreadData m_data[12];
    int m_numBodies;
    int m_numThreads;
    bool m_canAddEdges;
};

// src: PC_PDB_2019 0x141757ea0
void hknpDeactivationStepInfo::combineActivityBitFields(hkBitField& out)
{
    out.setSizeAndFill(0, m_data[0].m_activityBitField.getSize(), 0);
    for (int t = 0; t < m_numThreads; ++t)
    {
        int numWords = out.m_storage.m_words.getSize();
        int aligned = numWords & ~3;
        // Q14: __restrict lets MSVC hoist numWords, aligned, and dst into the outer loop preheader.
        hkUint32* __restrict dst = out.m_storage.m_words.begin();
        int i = 0;
        // Q14: Advancing d with hkGetByteOffset/hkAddByteOffsetConst places mov rcx, r15 before the aligned test and preserves r13/r15 allocation.
        __m128i* __restrict d = reinterpret_cast<__m128i*>(dst);
        for (; i < aligned; i += 4, ++d)
        {
            hkLong diff = hkGetByteOffset(dst, m_data[t].m_activityBitField.m_storage.m_words.begin());
            __m128i s = _mm_load_si128(hkAddByteOffsetConst(d, diff));
            __m128i dv = _mm_load_si128(d);
            _mm_store_si128(d, _mm_or_si128(s, dv));
        }
        // Q14: __restrict on the tail destination pointer matches the auto-vectorized load order.
        hkUint32* __restrict a = dst + i;
        const hkUint32* b = m_data[t].m_activityBitField.m_storage.m_words.begin() + i;
        for (; i < numWords; ++i)
        {
            *a++ |= *b++;
        }
    }
}
}   // namespace ns_hknpDeactivationStepInfo_combineActivityBitFields

// @f4 0x1417587d0  Havok/physics/physics/dynamics/simulation/deactivation/hknpDeactivationManager.cpp:479
namespace ns_activateCollisionCacheRange {
struct hknpBodyId {
  int m_value;
  operator int() const { return m_value; }
};
struct hknpMaterial {
  char m_identity[12];
  unsigned m_flags;
  char m_properties[64];
};
class hknpShape;
struct hknpBody {
  hkTransformf m_transform;
  unsigned m_flags, m_collisionFilterInfo;
  const hknpShape* m_shape;
  char m_boundsAndIds[24];
  unsigned m_motionId, m_broadPhaseId;
  hkBool32 isAddedToWorld() const { return m_broadPhaseId + 1; }
  unsigned short m_materialId;
  char m_qualityAndProperties[30];
};
class hknpSpaceSplitter;
struct hknpWorld {
  char m_bodyManagerState[32];
  hknpBody *m_bodies;
  char m_managerState[0xe0 - 40];
  hknpMotion *m_motions;
  char m_simulationState[0x170 - 0xe8];
  const hknpSpaceSplitter* m_spaceSplitter;
  char m_broadPhaseState[0x1e0 - 0x178];
  hkSimdFloat32 m_collisionTolerance;
  char m_solverState[0x330 - 0x1f0];
  hknpSolverInfo m_solverInfo;
};
struct hknpCdBodyBase {
  const hknpBody *m_body;
  const hknpBodyQuality* m_quality;
  const hknpMotion *m_motion;
  const hknpShape* m_rootShape;
  const hknpMaterial *m_material;
  unsigned m_shapeKey;
};
struct hknpCollisionCache {
  hknpBodyId m_bodyA, m_bodyB;
  unsigned char m_type, m_sizeDiv16, m_scratch, m_properties;
  unsigned short m_linearTim;
  enum QualityFlag { DEACTIVATED = 0x4000 };
  hkFlags<QualityFlag, unsigned short> m_qualityFlags;
  int getSizeInBytes() const { return m_sizeDiv16 * 16; }
};
struct hknpManifoldCollisionCache : hknpCollisionCache {
  char m_contactData[24];
  void *m_contactJacobianBlock;
  unsigned short m_contactJacobianOffset;
};
class hknpSimulationThreadContext;
struct hknpModifierSharedData {
  const void *m_collisionFilter;
  const hknpSpaceSplitter* m_spaceSplitter;
  const void *m_intSpaceUtil;
  const hknpSolverInfo *m_solverInfo;
  hkSimdFloat32 m_collisionTolerance;
};
namespace hkBlockStreamBase {
class Stream {
public:
  void *m_allocator;
  int m_numTotalElements;
};
class Writer {
public:
  Stream *m_blockStream;
  struct Block {
    char header[32], data[4064];
  } *m_currentBlock;
  int m_currentByteLocation, m_currentBlockNumElems;
  hkThreadLocalBlockStreamAllocator *m_tlAllocator;
  hkBool m_finalized;
  int m_accessSize;
  Writer() : m_blockStream(0) {}
  void setToEndOfStream(hkThreadLocalBlockStreamAllocator *, Stream *);
  void finalize();
  void *reserve(int bytes) {
    return m_currentByteLocation + bytes <= 4064
               ? m_currentBlock->data + m_currentByteLocation
               : allocateAndAccessNewBlock();
  }
  void advance(int bytes) {
    m_currentByteLocation += bytes;
    ++m_currentBlockNumElems;
  }

protected:
  void *allocateAndAccessNewBlock();
};
class Range {
public:
  Writer::Block *m_startBlock;
  unsigned short m_startByteLocation, m_startBlockNumElements;
  int m_numElements;
  Range() : m_numElements(0) {}
  void setStartPoint(const Writer *__restrict writer) {
    Writer::Block *block = writer->m_currentBlock;
    unsigned short location = (unsigned short)writer->m_currentByteLocation;
    unsigned short count = (unsigned short)writer->m_currentBlockNumElems;
    int numElements = -(writer->m_blockStream->m_numTotalElements +
                        writer->m_currentBlockNumElems);
    m_startBlock = block;
    m_startByteLocation = location;
    m_startBlockNumElements = count;
    m_numElements = numElements;
  }
  void setEndPoint(const Writer *__restrict);
};
class Reader {
public:
  const Writer::Block *m_currentBlock;
  const char *m_currentByteLocation;
  int m_numElementsToReadInOtherBlocks, m_numElementsToReadInThisBlock;
  void setToRange(const Range *);
  const void *advance(int bytes) {
    if (--m_numElementsToReadInThisBlock > 0) {
      const char *next = m_currentByteLocation + bytes;
      m_currentByteLocation = next;
      return next;
    }
    return advanceToNewBlock();
  }

protected:
  const void *advanceToNewBlock();
};
} // namespace hkBlockStreamBase
class hknpCollisionCacheStream : public hkBlockStreamBase::Stream {};
class hknpCollisionCacheRange : public hkBlockStreamBase::Range {};
class hknpCollisionCacheWriter : public hkBlockStreamBase::Writer {};
class hknpCollisionDetector {
public:
  virtual ~hknpCollisionDetector();
  virtual void createCache();
  virtual void destruct(const hknpSimulationThreadContext &,
                        const hknpModifierSharedData &,
                        const hknpCollisionCache *, hknpCollisionCacheStream &,
                        void *, const hknpCdBodyBase &, const hknpCdBodyBase &,
                        int);
  virtual void collide();
  virtual void moveCache();
  virtual void moveAndConsumeChildCaches(const hknpSimulationThreadContext &,
                                         hknpCollisionCache *,
                                         hknpCollisionCacheStream &, void *,
                                         hknpCollisionCacheWriter &);
  int m_childCacheType;
};
class hknpModifier {
public:
  virtual ~hknpModifier();
  virtual void callback1();
  virtual void callback2();
  virtual void callback3();
  virtual void callback4();
  virtual void callback5();
  virtual void callback6();
  virtual void callback7();
  virtual void callback8();
  virtual void callback9();
  virtual void callback10();
  virtual void callback11();
  virtual void callback12();
  virtual void cacheReactivatedCallback(const hknpSimulationThreadContext &,
                                        const hknpModifierSharedData &,
                                        const hknpCdBodyBase &,
                                        const hknpCdBodyBase &,
                                        const hknpCollisionCache *);
};
class hknpCollisionFilter;
struct hknpModifierManager {
  struct ModifierEntry {
    unsigned m_flags;
    hknpModifier *m_modifier;
  };
  struct ModifierList {
    unsigned m_combinedFlags;
    int m_numModifiers;
    ModifierEntry m_modifiers[8];
  };
  ModifierList m_modifiersPerFunction[10];
  char m_solverState[0x5a8 - 0x550];
  hknpCollisionDetector *m_collisionDetectors[8];
  hknpCollisionFilter* m_collisionFilter;
  unsigned m_globalBodyFlags;
  void fireCacheReactivated(const hknpSimulationThreadContext &tl,
                            const hknpModifierSharedData &shared,
                            const hknpCdBodyBase &cdBodyA,
                            const hknpCdBodyBase &cdBodyB,
                            const hknpCollisionCache *cache) const {
    enum ModifierFlag { NONE = 0 };
    const hkFlags<ModifierFlag, unsigned> enabled(
        m_globalBodyFlags | cdBodyB.m_material->m_flags |
        cdBodyA.m_material->m_flags | cdBodyB.m_body->m_flags |
        cdBodyA.m_body->m_flags);
    const hknpModifierManager::ModifierList &list = m_modifiersPerFunction[9];
    if (enabled.anyIsSet(list.m_combinedFlags)) {
      int i = 0;
      do {
        const hknpModifierManager::ModifierEntry &entry = list.m_modifiers[i];
        if (enabled.anyIsSet(entry.m_flags))
          entry.m_modifier->cacheReactivatedCallback(tl, shared, cdBodyA,
                                                     cdBodyB, cache);
      } while (++i < list.m_numModifiers);
    }
  }
};
class hknpSimulationThreadContext {
public:
  hknpWorld *m_world;
  char worldState[16];
  hknpMaterial *m_materials;
  char materialState[16];
  hknpModifierManager *m_modifierManager;
  char m_contextState[0x278 - 0x38];
  hkThreadLocalBlockStreamAllocator *m_heapAllocator;
};
void activateCollisionCacheRange(const hknpSimulationThreadContext &tl,
                   const hknpCollisionCacheRange &inactiveCacheRange,
                   hknpCollisionCacheStream *inactiveChildCacheStream,
                   hknpCollisionCacheStream *activatedCacheStream,
                   hknpCollisionCacheStream *activatedChildCacheStream,
                   hkArray<hknpCollisionCacheRange> *activatedCacheRanges) {
  if (!inactiveCacheRange.m_numElements)
    return;
  hkBlockStreamBase::Reader pairReader;
  pairReader.setToRange(&inactiveCacheRange);
  hknpCollisionCacheWriter newPairWriter;
  newPairWriter.setToEndOfStream(tl.m_heapAllocator, activatedCacheStream);
  hknpWorld *world = tl.m_world;
  hknpModifierSharedData sharedData;
  sharedData.m_spaceSplitter = world->m_spaceSplitter;
  sharedData.m_solverInfo = &world->m_solverInfo;
  sharedData.m_collisionTolerance = world->m_collisionTolerance;
  const hkQuadFloat32 *srcQuad =
      reinterpret_cast<const hkQuadFloat32 *>(pairReader.m_currentByteLocation);
  const hknpCollisionCache *cache =
      reinterpret_cast<const hknpCollisionCache *>(srcQuad);
  hknpCollisionCacheWriter childCdCacheWriter;
  childCdCacheWriter.setToEndOfStream(tl.m_heapAllocator,
                               activatedChildCacheStream);
  for (; cache; cache = static_cast<const hknpCollisionCache *>(
                    pairReader.advance(cache->getSizeInBytes()))) {
    if (cache->m_bodyA == 0x7fffffff || cache->m_bodyB == 0x7fffffff)
      continue;
    const hknpBody &a = world->m_bodies[cache->m_bodyA];
    const hknpBody &b = world->m_bodies[cache->m_bodyB];
    bool deleteCache = false;
    enum DestructionReason {
      NONE,
      BODY_REMOVED = 2,
      COLLISION_DISABLED = 6,
      BOTH_STATIC = 8
    };
    DestructionReason reason = NONE;
    if (!a.isAddedToWorld() || !b.isAddedToWorld()) {
      reason = BODY_REMOVED;
      deleteCache = true;
    }
    if ((a.m_flags | b.m_flags) & 0x400) {
      reason = COLLISION_DISABLED;
      deleteCache = true;
    }
    if ((a.m_flags & 1) && (b.m_flags & 1)) {
      reason = BOTH_STATIC;
      deleteCache = true;
    }
    const hknpMotion *motions = world->m_motions;
    hknpCdBodyBase cdBodyA, cdBodyB;
    cdBodyA.m_body = &a;
    cdBodyA.m_rootShape = a.m_shape;
    cdBodyA.m_motion = a.m_motionId != 0x7fffffff ? &motions[a.m_motionId] : 0;
    cdBodyA.m_material = &tl.m_materials[a.m_materialId];
    cdBodyA.m_shapeKey = ~0u;
    cdBodyB.m_body = &b;
    cdBodyB.m_rootShape = b.m_shape;
    cdBodyB.m_motion = b.m_motionId != 0x7fffffff ? &motions[b.m_motionId] : 0;
    cdBodyB.m_material = &tl.m_materials[b.m_materialId];
    cdBodyB.m_shapeKey = ~0u;
    if (cache->m_type == 1)
      cdBodyB.m_shapeKey = cache->m_bodyA;
    else if (cache->m_type == 2)
      cdBodyA.m_shapeKey = cache->m_bodyA;
    if (deleteCache) {
      hknpCollisionCache *mutableCache =
          const_cast<hknpCollisionCache *>(cache);
      if (cache->m_type == 1)
        mutableCache->m_qualityFlags.orWith(hknpCollisionCache::DEACTIVATED);
      tl.m_modifierManager->m_collisionDetectors[cache->m_type]->destruct(
          tl, sharedData, cache, *inactiveChildCacheStream,
          inactiveChildCacheStream, cdBodyA, cdBodyB, reason);
      mutableCache->m_qualityFlags.clear(hknpCollisionCache::DEACTIVATED);
    } else {
      const hknpModifierManager &manager = *tl.m_modifierManager;
      manager.fireCacheReactivated(tl, sharedData, cdBodyA, cdBodyB, cache);
      hknpCollisionCacheRange *outRange = 0;
      if (activatedCacheRanges) {
        outRange = &activatedCacheRanges->expandOne();
        outRange->setStartPoint(&newPairWriter);
      }
      hknpCollisionCache *dest = static_cast<hknpCollisionCache *>(
          newPairWriter.reserve(cache->getSizeInBytes()));
      srcQuad = reinterpret_cast<const hkQuadFloat32 *>(cache);
      hkQuadFloat32 *dstQuad = reinterpret_cast<hkQuadFloat32 *>(dest);
      int numQuads = cache->getSizeInBytes() >> 4;
      do {
        *dstQuad++ = *srcQuad++;
      } while (--numQuads > 0);
      hknpCollisionDetector *detector =
          tl.m_modifierManager->m_collisionDetectors[dest->m_type];
      if (dest->m_type == 1 && dest->m_sizeDiv16 > 2) {
        hknpManifoldCollisionCache *manifold =
            static_cast<hknpManifoldCollisionCache *>(dest);
        manifold->m_contactJacobianBlock = 0;
        manifold->m_contactJacobianOffset = 0;
      }
      if (detector->m_childCacheType)
        detector->moveAndConsumeChildCaches(tl, dest, *inactiveChildCacheStream,
                                            inactiveChildCacheStream,
                                            childCdCacheWriter);
      newPairWriter.advance(dest->getSizeInBytes());
      if (activatedCacheRanges)
        outRange->setEndPoint(&newPairWriter);
    }
  }
  childCdCacheWriter.finalize();
  newPairWriter.finalize();
}
}   // namespace ns_activateCollisionCacheRange

// @f4 0x141758d20  Havok/physics/physics/dynamics/simulation/deactivation/hknpDeactivationManager.cpp:1449
namespace ns_getMotionIdFromGlobalSolverId {
struct Range { int start; int count; };
struct RangeTable { Range* data; int size; };
struct Chunk { int* ptr; long long unk08; };
struct Source { char unk00[0x30]; Chunk* chunks; };
struct Elem { int value; };
// src: PC_PDB_2019 0x141758d20
Elem* getMotionIdFromGlobalSolverId(Elem* pOut, int globalSolverId, bool useIdxGrid, Source* motionManager, RangeTable* idxGrid)
{
    if (!useIdxGrid)
    {
        pOut->value = (*(int**)motionManager->chunks)[globalSolverId];
        return pOut;
    }
    int hi = idxGrid->size;
    int lo = 0;
    hi--;
    int mid;
    for (;;)
    {
        if (lo > hi)
        {
            mid = -1;
            break;
        }
        mid = (lo + hi) / 2;
        Range& r = idxGrid->data[mid];
        if (r.start > globalSolverId)
            hi = mid - 1;
        else if (globalSolverId < r.start + r.count)
            break;
        else
            lo = mid + 1;
    }
    pOut->value = motionManager->chunks[mid].ptr[globalSolverId - idxGrid->data[mid].start];
    return pOut;
}
}   // namespace ns_getMotionIdFromGlobalSolverId

// @f4 0x141758f70  Havok/common/base/memory/router/hkMemoryRouter.h:320
namespace ns_hkAllocateChunk_int {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

extern uint32_t hkMemoryRouter_s_memoryRouter;

class hkMemoryAllocator
{
public:
    virtual void unknown000();
    virtual int* blockAlloc(int size);
};

struct ThreadLocalStorage
{
    uint8_t unknown000[0x58];
    hkMemoryAllocator* Pool_staminaPair_pPrev;
};

int* hkAllocateChunk_int(int numberOfObjects, int cl)
{
    ThreadLocalStorage* storage = (ThreadLocalStorage*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    return storage->Pool_staminaPair_pPrev->blockAlloc(numberOfObjects * 4);
}
}   // namespace ns_hkAllocateChunk_int

// @f4 0x141758fa0  Havok/common/base/memory/router/hkMemoryRouter.h:327
namespace ns_hkDeallocateChunk_int {
extern uint32_t hkMemoryRouter_s_memoryRouter;

class hkMemoryAllocator
{
public:
    virtual void unknown000();
    virtual void blockAlloc();
    virtual void blockFree(int* address, uint32_t size);
};

struct ThreadData
{
    uint8_t unknown000[0x58];
    hkMemoryAllocator* allocator;
};

void hkDeallocateChunk_int(int* ptr, int numberOfObjects, int cl)
{
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    hkMemoryAllocator* allocator = data->allocator;
    allocator->blockFree(ptr, numberOfObjects * 4);
}
}   // namespace ns_hkDeallocateChunk_int

// @f4 0x141759010  Havok/common/base/algorithm/sort/hkSort.inl:143
namespace ns_hkAlgorithm_quickSort_hknpDeactivatedIsland_CompareIslands {
// src: PC_PDB_2019 0x141759010

struct IslandIdHandle;

namespace hkAlgorithm
{
template <typename T>
struct less
{
};
}

// The recursion step's instantiation is reached by its address.
void hkAlgorithm_quickSortRecursive_hknpDeactivatedIsland_CompareIslands(IslandIdHandle* pArr, int lo, int hi, hkAlgorithm::less<IslandIdHandle> cmpLess);

void hkAlgorithm_quickSort_hknpDeactivatedIsland_CompareIslands(IslandIdHandle* pArr, int iSize, hkAlgorithm::less<IslandIdHandle> cmpLess)
{
    if (iSize > 1)
    {
        hkAlgorithm_quickSortRecursive_hknpDeactivatedIsland_CompareIslands(pArr, 0, iSize - 1, cmpLess);
    }
}
}   // namespace ns_hkAlgorithm_quickSort_hknpDeactivatedIsland_CompareIslands

// @f4 0x141759050  Havok/common/base/algorithm/sort/hkSort.inl:143
namespace ns_hkAlgorithm_quickSort_ushort {
typedef hkHandle<unsigned short, 0xffff, hknpIslandIdDiscriminant> IslandId;
namespace hkAlgorithm {
template <class T>
class less {
public:
    bool operator()(const T& a, const T& b) const { return a.m_value < b.m_value; }
};
template <class T, class L>
void quickSortRecursive(T* pArr, int d, int h, L cmpLess);
template <class T, class L>
void quickSort(T* pArr, int iSize, L cmpLess);
}

// src: PC_PDB_2019 0x141759050
template <>
void hkAlgorithm::quickSort<IslandId, hkAlgorithm::less<IslandId> >(IslandId* pArr, int iSize, less<IslandId> cmpLess) {
    if (iSize > 1)
        quickSortRecursive(pArr, 0, iSize - 1, cmpLess);
}
}   // namespace ns_hkAlgorithm_quickSort_ushort

// @f4 0x141759070  Havok/common/base/algorithm/sort/hkSort.inl:92
namespace ns_hkAlgorithm_quickSortRecursive_hknpDeactivatedIsland_CompareIslands {
struct hknpDeactivatedIsland
{
    char unknown00[0x50];
    uint16_t sortKey;
};

struct CompareIslands
{
    bool operator()(const hknpDeactivatedIsland* a, const hknpDeactivatedIsland* b) const
    {
        return a->sortKey < b->sortKey;
    }
};

// hkAlgorithm::quickSortRecursive<hknpDeactivatedIsland*, CompareIslands>
void hkAlgorithm_quickSortRecursive_hknpDeactivatedIsland_CompareIslands(hknpDeactivatedIsland** pArr, int d, int h, CompareIslands cmpLess)
{
setRecursive:
    int i = d;
    int j = h;
    hknpDeactivatedIsland* pivot = pArr[(d + h) >> 1];
    do
    {
        while (cmpLess(pArr[i], pivot))
            i++;
        while (cmpLess(pivot, pArr[j]))
            j--;
        if (j >= i)
        {
            if (j != i)
            {
                hknpDeactivatedIsland* tmp = pArr[j];
                pArr[j] = pArr[i];
                pArr[i] = tmp;
            }
            j--;
            i++;
        }
    } while (i <= j);

    if (d < j)
        hkAlgorithm_quickSortRecursive_hknpDeactivatedIsland_CompareIslands(pArr, d, j, cmpLess);
    if (i < h)
    {
        d = i;
        goto setRecursive;
    }
}
}   // namespace ns_hkAlgorithm_quickSortRecursive_hknpDeactivatedIsland_CompareIslands

// @f4 0x141759150  Havok/common/base/algorithm/sort/hkSort.inl:92
namespace ns_hkAlgorithm_quickSortRecursive_hknpIslandIdDiscriminant {

struct hknpIslandIdDiscriminant;

namespace hkAlgorithm
{
    template<typename T>
    inline void swap(T& x, T& y)
    {
        T t(x);
        x = y;
        y = t;
    }

    template<typename T>
    class less
    {
    public:
        bool operator()(const T& a, const T& b) { return a < b; }
    };

    // Sorts pArr[d..h] (inclusive): partition around the middle element, recurse left, loop right.
    // src: PC_PDB_2019 0x141759150
    template<typename T, typename L>
    void quickSortRecursive(T* pArr, int d, int h, L cmpLess)
    {
        int i;
        int j;
        T str;
    begin:
        i = d;
        j = h;
        str = pArr[(d + h) >> 1];
        do
        {
            while (cmpLess(pArr[i], str))
            {
                i++;
            }
            while (cmpLess(str, pArr[j]))
            {
                j--;
            }
            if (j >= i)
            {
                if (j != i)
                {
                    swap(pArr[j], pArr[i]);
                }
                j--;
                i++;
            }
        } while (i <= j);

        if (d < j)
        {
            quickSortRecursive(pArr, d, j, cmpLess);
        }
        if (i < h)
        {
            d = i;
            goto begin;
        }
    }

    typedef hkHandle<unsigned short, 65535, hknpIslandIdDiscriminant> hknpIslandId;
    template void quickSortRecursive<hknpIslandId, less<hknpIslandId> >(hknpIslandId* pArr, int d, int h, less<hknpIslandId> cmpLess);
}
}   // namespace ns_hkAlgorithm_quickSortRecursive_hknpIslandIdDiscriminant

// @f4 0x141759500  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hknpDeactivatedIsland_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141759500)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hknpDeactivatedIsland_hkContainerHeapAllocator_dtor

// @f4 0x141759560  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_hknpIslandIdDiscriminant {
// src: PC_PDB_2019 0x141759560
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void Free(void* p, int numBytes);
};


extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

class Unnamed;

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
	void clearAndDeallocate();
};

// src: PC_PDB_2019 0x141759560
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 2);
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

// src: PC_PDB_2019 0x141759560
template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 2);
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template hkArray<Unnamed, hkContainerHeapAllocator>::~hkArray();
}   // namespace ns_hkArray_dtor_hknpIslandIdDiscriminant

// @f4 0x1417595c0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_hknpDeactivatedIsland {
// src: PC_PDB_2019 0x140060630 (twin 0x1417595c0)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[2];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_dtor_hknpDeactivatedIsland

// @f4 0x141759620  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hknpDeactivationState_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141759620)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[2];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hknpDeactivationState_hkContainerHeapAllocator_dtor

// @f4 0x141759680  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hknpCollisionCacheRange_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141759680)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[2];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hknpCollisionCacheRange_hkContainerHeapAllocator_dtor

// @f4 0x141759730  Havok/common/base/container/array/hkarray.h:389
namespace ns_hkInplaceArray_int_5_hkContainerHeapAllocator_dtor {
// The heap every buffer's block comes from: an object with a virtual free entry.
class hkMemoryAllocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// Frees the buffer's block and marks the buffer empty.
void hkInplaceArray_int_5_hkContainerHeapAllocator_dtor(ValueBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkInplaceArray_int_5_hkContainerHeapAllocator_dtor

// @f4 0x141759790  Havok/common/base/container/array/hkarray.h:389
namespace ns_hkInplaceArray_int_256_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141759790)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint32_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkInplaceArray_int_256_hkContainerHeapAllocator_dtor

// @f4 0x1417597f0  Havok/common/base/container/pointermap/hkpointermap.h:123
namespace ns_hkPointerMap_unsigned_int64_int_hkContainerHeapAllocator_dtor {
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor_uint64(void*);
void hkMapBase_clearAndDeallocate_uint64(void*, void*);

void hkPointerMap_unsigned_int64_int_hkContainerHeapAllocator_dtor(void* apArg1)
{
    hkMapBase_clearAndDeallocate_uint64(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor_uint64(apArg1);
}
}   // namespace ns_hkPointerMap_unsigned_int64_int_hkContainerHeapAllocator_dtor

// @f4 0x141759890
namespace ns_hknpDeactivatedIsland_dtor {
struct hkMemoryAllocator {
    virtual void f0() {}
    virtual void blockAlloc() {}
    virtual void blockFree() {}
    virtual void bufAlloc() {}
    virtual void Free(void* ptr, int size) {}
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

template <typename T>
struct hkArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if (m_capacityAndFlags >= 0) {
            ((hkMemoryAllocator*)&hkContainerHeapAllocator_s_alloc)->Free(m_data, (m_capacityAndFlags & 0x3fffffff) * (int)sizeof(T));
        }
        m_data = 0;
        m_capacityAndFlags = (int32_t)0x80000000;
    }
};

struct Elem4 { uint8_t d[4]; };
struct Elem16 { uint8_t d[16]; };
struct Elem8 { uint8_t d[8]; };

struct hknpDeactivatedIsland {
    uint8_t pad0[0x20];
    hkArray<Elem4> a20;
    hkArray<Elem16> a30;
    hkArray<Elem8> a40;

    void hknpDeactivatedIsland_dtor();
};

void hknpDeactivatedIsland::hknpDeactivatedIsland_dtor()
{
    a40.clearAndDeallocate();
    a30.clearAndDeallocate();
    a20.clearAndDeallocate();
}
}   // namespace ns_hknpDeactivatedIsland_dtor

// @f4 0x141759950
namespace ns_hknpDeactivationThreadData_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141759950)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint32_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hknpDeactivationThreadData_dtor

// @f4 0x1417599b0  Havok/common/base/container/localarray/hklocalbuffer.h:17
namespace ns_hkFixedArray_int_operator_new {
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;




void* hkFixedArray_int_operator_new()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x10);
}
}   // namespace ns_hkFixedArray_int_operator_new

// @f4 0x1417599e0  Havok/common/base/algorithm/unionfind/hkUnionFind.h:27
namespace ns_hkUnionFind_operator_new {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkUnionFind_operator_new(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x18));
  return;
}
}   // namespace ns_hkUnionFind_operator_new

// @f4 0x141759a10  Havok/physics/physics/dynamics/simulation/deactivation/hknpDeactivationManager.h:40
namespace ns_hknpDeactivatedIsland_operator_new {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hknpDeactivatedIsland_operator_new(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x60));
  return;
}
}   // namespace ns_hknpDeactivatedIsland_operator_new

// @f4 0x141759a40  Havok/common/base/container/localarray/hklocalbuffer.h:17
namespace ns_hkFixedArray_int_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);



extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;



class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void hkFixedArray_int_operator_delete(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace ns_hkFixedArray_int_operator_delete

// @f4 0x141759a80  Havok/common/base/algorithm/unionfind/hkUnionFind.h:27
namespace ns_hkUnionFind_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);



extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;


void hkUnionFind_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace ns_hkUnionFind_operator_delete

// @f4 0x141759ac0  Havok/physics/physics/dynamics/simulation/deactivation/hknpDeactivationManager.h:40
namespace ns_hknpDeactivatedIsland_operator_delete {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hknpDeactivatedIsland_operator_delete(int64_t p)
{
  int64_t value1;

  if (p != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(p), (uint64_t)(0x60));
  }
  return;
}
}   // namespace ns_hknpDeactivatedIsland_operator_delete

// @f4 0x141759c40
namespace ns_hkUnionFind_scalar_deleting_dtor {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

int64_t hkUnionFind_scalar_deleting_dtor(int64_t argument1,uint64_t argument2)
{
  int64_t value1;

  if (((argument2 & 1) != 0) && (argument1 != 0)) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x18));
  }
  return argument1;
}
}   // namespace ns_hkUnionFind_scalar_deleting_dtor

// @f4 0x141759c80
namespace ns_hknpDeactivatedIsland_scalar_deleting_dtor {
extern int hkMemoryRouter_s_memoryRouter;

void hknpDeactivatedIsland_dtor(void* arg, uint32_t flags);

struct hkMemoryAllocator {
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree(void* arg, uint32_t size);
};

struct TlsData {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    hkMemoryAllocator* unk58;
};

void* hknpDeactivatedIsland_scalar_deleting_dtor(void* arg, uint32_t flags)
{
    hknpDeactivatedIsland_dtor(arg, flags);
    if ((flags & 1) != 0 && arg != 0) {
        TlsData* tls = (TlsData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        tls->unk58->blockFree(arg, 0x60);
    }
    return arg;
}
}   // namespace ns_hknpDeactivatedIsland_scalar_deleting_dtor

// @f4 0x141759d70  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hknpDeactivatedIsland_clearAndDeallocate {
// addr: 0x141505ed0
// src: reasoned name

class hkMemoryAllocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

void hkArrayBase_hknpDeactivatedIsland_clearAndDeallocate(ValueBuffer* buffer, hkMemoryAllocator* alloc)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        alloc->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArrayBase_hknpDeactivatedIsland_clearAndDeallocate

// @f4 0x141759dd0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_clearAndDeallocate_hknpIslandIdDiscriminant {
// src: PC_PDB_2019 0x141759dd0
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void Free(void* p, int numBytes);
};

struct StandIn
{
	unsigned short m_value;
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x141759dd0
template <typename T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template class hkArrayBase<StandIn>;
}   // namespace ns_hkArrayBase_clearAndDeallocate_hknpIslandIdDiscriminant

// @f4 0x141759e30  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hknpDeactivatedIsland_ActivationInfo_clearAndDeallocate {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141759e30)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem {
    uint64_t f[2];
};

template <typename T>
struct hkArrayBase {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator& alloc) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            alloc.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase<Elem>;
}   // namespace ns_hkArrayBase_hknpDeactivatedIsland_ActivationInfo_clearAndDeallocate

// @f4 0x141759e90  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hknpDeactivationState_clearAndDeallocate {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141759e90)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem {
    uint64_t f[2];
};

template <typename T>
struct hkArrayBase {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator& alloc) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            alloc.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase<Elem>;
}   // namespace ns_hkArrayBase_hknpDeactivationState_clearAndDeallocate

// @f4 0x141759ef0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hknpCollisionCacheRange_clearAndDeallocate {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141759ef0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem {
    uint64_t f[2];
};

template <typename T>
struct hkArrayBase {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator& alloc) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            alloc.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase<Elem>;
}   // namespace ns_hkArrayBase_hknpCollisionCacheRange_clearAndDeallocate

// @f4 0x141759f50  Havok/common/base/container/array/hkarray.inl:361
namespace ns_hkArrayBase_hknpBodyIdPair_expandOne {
// src: PC_PDB_2019 0x141759f50
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
};

class hkArrayUtil
{
public:
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

struct hknpBodyIdPair
{
	char m_pad[8];
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	T& _expandOne(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x141759f50
template <typename T>
T& hkArrayBase<T>::_expandOne(hkMemoryAllocator& alloc)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
	T& ref = m_data[m_size];
	++m_size;
	return ref;
}

template class hkArrayBase<hknpBodyIdPair>;
}   // namespace ns_hkArrayBase_hknpBodyIdPair_expandOne

// @f4 0x141759fa0  Havok/common/base/container/array/hkarray.inl:361
namespace ns_hkArrayBase_hknpCollisionCacheRange_expandOne {
struct QwordArray;

struct hknpCollisionCacheRange
{
    uint64_t m_startBlock;
    uint32_t unk08;
    uint32_t m_numElements;
};

struct EntryArray
{
    hknpCollisionCacheRange* data;
    int32_t size;
    uint32_t flags;
};
void hkArrayUtil_reserveMore(void*,QwordArray*,uint32_t);

hknpCollisionCacheRange* hkArrayBase_hknpCollisionCacheRange_expandOne(EntryArray* array, void* alloc)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(alloc, (QwordArray*)array, 0x10);

    hknpCollisionCacheRange* entry = array->data + array->size;
    if (entry != 0)
        entry->m_numElements = 0;

    return array->data + array->size++;
}
}   // namespace ns_hkArrayBase_hknpCollisionCacheRange_expandOne

// @f4 0x14175a000  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hknpDeactivatedIsland_pushBack {

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

class hknpDeactivatedIsland;

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x14175a000
    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<hknpDeactivatedIsland*>::_pushBack(hkMemoryAllocator& alloc, hknpDeactivatedIsland* const& t);
}   // namespace ns_hkArrayBase_hknpDeactivatedIsland_pushBack

// @f4 0x14175a050  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hknpCollisionCacheRange_pushBack {
// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Container/Array/hkArrayUtil.h and hkArrayUtil.inl
// src: PC_PDB_2019 0x14175a050 (the real name: void hkArrayBase<class hknpCollisionCacheRange>::_pushBack(class hkMemoryAllocator &,class hknpCollisionCacheRange const &)); 0x1414d7200 (hkArrayUtil::_reserveMore)

class hkBlockStreamBase
{
public:
    class Block;

    // src: Havok 2014.1.0 SDK, Common/Base/Container/BlockStream/hkBlockStreamBaseRange.h (HK_ALIGN16 on m_startBlock)
    class Range
    {
    public:
        __declspec(align(16)) Block* m_startBlock;
        unsigned short m_startByteLocation;
        unsigned short m_startBlockNumElements;
        int m_numElements;
    };
};

// src: PDB 1.10.155 (hknpCollisionCacheRange derives from hkBlockStreamBase::Range)
class hknpCollisionCacheRange : public hkBlockStreamBase::Range
{
};


namespace hkTrait
{
    struct TypeIsClass
    {
    };
}

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);

    template <typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy, hkTrait::TypeIsClass)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T(tcopy);
        }
    }
};

template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = int(0x3FFFFFFF) };

    int getCapacity() const { return (m_capacityAndFlags & static_cast<int>(CAPACITY_MASK)); }
    void _pushBack(hkMemoryAllocator& alloc, const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// hkArrayBase<T>::_pushBack (src: PC_PDB_2019 0x14175a050); f4check binds no target at this address under the map's name, so the function keeps its placeholder.
template <typename T>
void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
    if (m_size == getCapacity())
    {
        hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
    }
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t, hkTrait::TypeIsClass());
    m_size++;
}

template void hkArrayBase<hknpCollisionCacheRange>::_pushBack(hkMemoryAllocator& alloc, const hknpCollisionCacheRange& t);
}   // namespace ns_hkArrayBase_hknpCollisionCacheRange_pushBack

// @f4 0x14175a260  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hknpDeactivatedIsland_hkContainerHeapAllocator {
// src: PC_PDB_2019 0x140060630 (twin 0x14175a260)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_clearAndDeallocate_hknpDeactivatedIsland_hkContainerHeapAllocator

// @f4 0x14175a2c0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hknpIslandIdDiscriminant {
// src: PC_PDB_2019 0x14175a2c0



class hkMemoryRouter
{
public:
	virtual void* allocateChunk(int numBytes, int memoryClass);
	virtual void  deallocateChunk(void* p, int memoryClass);
	virtual void* blockAlloc(int numBytes);
	virtual void  blockFree(void* p);
	virtual void  deallocate(void* p, int numBytes);
};

extern hkMemoryRouter hkContainerHeapAllocator_s_alloc;

inline hkMemoryRouter& router()
{
	return hkContainerHeapAllocator_s_alloc;
}


class hkContainerHeapAllocator
{
public:
	static void deallocate(void* p, int numBytes)
	{
		hkMemoryRouter* r = &router();
		r->deallocate(p, numBytes);
	}
};

template <typename T, typename A>
class hkArray : public hkArrayBase<T>
{
public:
	void clearAndDeallocate();
};

template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
{
	this->m_size = 0;
	if ((this->m_capacityAndFlags & 0x80000000) == 0)
	{
		A::deallocate(this->m_data, (this->m_capacityAndFlags & 0x3fffffff) * (int)sizeof(T));
	}
	this->m_data = 0;
	this->m_capacityAndFlags = (int)0x80000000;
}

template class hkArray<hkHandle<unsigned short, 65535, hknpIslandIdDiscriminant>, hkContainerHeapAllocator>;
}   // namespace ns_hkArray_clearAndDeallocate_hknpIslandIdDiscriminant

// @f4 0x14175a320  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_ActivationInfo {
class hkContainerHeapAllocator {
public:
    virtual void slot0();
    virtual void blockAlloc();
    virtual void slot2();
    virtual void bufAlloc();
    virtual void blockFree(void* ptr, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

namespace hknpDeactivatedIsland {

class ActivationInfo;

}


template <typename T, typename A>
class hkArray : public hkArrayBase<T> {
public:
    void clearAndDeallocate();
};

// src: PC_PDB_2019 0x14175a320
template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
{
    this->m_size = 0;
    if (this->m_capacityAndFlags >= 0) {
        hkContainerHeapAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->blockFree(this->m_data, (this->m_capacityAndFlags & 0x3fffffff) * 16);
    }
    this->m_data = nullptr;
    this->m_capacityAndFlags = static_cast<int>(0x80000000u);
}

template class hkArray<hknpDeactivatedIsland::ActivationInfo, hkContainerHeapAllocator>;
}   // namespace ns_hkArray_clearAndDeallocate_ActivationInfo

// @f4 0x14175a380  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hknpDeactivationState {
// src: PC_PDB_2019 0x140060630 (twin 0x14175a380)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[2];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_clearAndDeallocate_hknpDeactivationState

// @f4 0x14175a3e0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hknpCollisionCacheRange {
// src: PC_PDB_2019 0x140060630 (twin 0x14175a3e0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[2];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_clearAndDeallocate_hknpCollisionCacheRange

// @f4 0x14175a440  Havok/physics/physics/collide/narrowphase/detector/hknpCollisionCache.inl:36
struct IndexSource
{
    uint64_t unk00;
    uint8_t selector;
};

struct Target;

struct HandlerBlock
{
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098, unk0a0, unk0a8, unk0b0, unk0b8;
    uint64_t unk0c0, unk0c8, unk0d0, unk0d8, unk0e0, unk0e8, unk0f0, unk0f8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1a0, unk1a8, unk1b0, unk1b8;
    uint64_t unk1c0, unk1c8, unk1d0, unk1d8, unk1e0, unk1e8, unk1f0, unk1f8;
    uint64_t unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2a0, unk2a8, unk2b0, unk2b8;
    uint64_t unk2c0, unk2c8, unk2d0, unk2d8, unk2e0, unk2e8, unk2f0, unk2f8;
    uint64_t unk300, unk308, unk310, unk318, unk320, unk328, unk330, unk338;
    uint64_t unk340, unk348, unk350, unk358, unk360, unk368, unk370, unk378;
    uint64_t unk380, unk388, unk390, unk398, unk3a0, unk3a8, unk3b0, unk3b8;
    uint64_t unk3c0, unk3c8, unk3d0, unk3d8, unk3e0, unk3e8, unk3f0, unk3f8;
    uint64_t unk400, unk408, unk410, unk418, unk420, unk428, unk430, unk438;
    uint64_t unk440, unk448, unk450, unk458, unk460, unk468, unk470, unk478;
    uint64_t unk480, unk488, unk490, unk498, unk4a0, unk4a8, unk4b0, unk4b8;
    uint64_t unk4c0, unk4c8, unk4d0, unk4d8, unk4e0, unk4e8, unk4f0, unk4f8;
    uint64_t unk500, unk508, unk510, unk518, unk520, unk528, unk530, unk538;
    uint64_t unk540, unk548, unk550, unk558, unk560, unk568, unk570, unk578;
    uint64_t unk580, unk588, unk590, unk598, unk5a0;
    Target* handlers[1];
};

struct Holder
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    HandlerBlock* block;
};

struct Target
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10(Holder* holder, void* third, IndexSource* first, void* fourth, void* ninth, void* tenth, void* eleventh, uint32_t twelfth) = 0;
};

void hknpCollisionCache_destruct(IndexSource* first, Holder* second, void* third, void* fourth, void* ninth, void* tenth, void* eleventh, uint32_t twelfth)
{
    Target* target = second->block->handlers[first->selector];
    target->unk10(second, third, first, fourth, ninth, tenth, eleventh, twelfth);
}

// @f4 0x14175a4b0  Havok/common/base/container/array/hkarray.h:351
namespace ns_hkArray_hknpBodyIdPair_hkContainerHeapAllocator_expandOne {
struct QwordArray {
    uint64_t* data;
    int32_t size;
    uint32_t flags;
};

extern uint32_t hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(void* lockBase, QwordArray* array, uint32_t itemSize);

uint64_t* hkArray_hknpBodyIdPair_hkContainerHeapAllocator_expandOne(QwordArray* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 8);

    uint64_t* slot = &array->data[array->size];
    array->size++;
    return slot;
}
}   // namespace ns_hkArray_hknpBodyIdPair_hkContainerHeapAllocator_expandOne

// @f4 0x14175a500  Havok/common/base/container/array/hkarray.h:351
namespace ns_hkArray_hknpCollisionCacheRange_hkContainerHeapAllocator_expandOne {
struct QwordArray;

struct hknpCollisionCacheRange
{
    uint64_t m_startBlock;
    uint32_t unk08;
    uint32_t m_numElements;
};

struct EntryArray
{
    hknpCollisionCacheRange* data;
    int32_t size;
    uint32_t flags;
};

extern uint32_t hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*,QwordArray*,uint32_t);

hknpCollisionCacheRange* hkArray_hknpCollisionCacheRange_hkContainerHeapAllocator_expandOne(EntryArray* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, (QwordArray*)array, 0x10);

    hknpCollisionCacheRange* entry = array->data + array->size;
    if (entry != 0)
        entry->m_numElements = 0;

    return array->data + array->size++;
}
}   // namespace ns_hkArray_hknpCollisionCacheRange_hkContainerHeapAllocator_expandOne

// @f4 0x14175a770  Havok/physics/physics/collide/narrowphase/detector/hknpcollisioncacheutils.h:22
typedef void (*Callback6V)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

void hknpCollisionCacheUtils_moveAndConsumeChildCachesZeroJacobianPointers(int64_t cache,int64_t tl,uint64_t childCdCacheStream,uint64_t childCdCacheStreamPpu, uint64_t childCdCacheWriter)
{
  int64_t *value1;

  value1 = *(int64_t **)
            (*(int64_t *)(tl + 0x30) + 0x5a8 + (uint64_t)((fields::hknpCollisionCache *)cache)->m_type_m_storage * 8);
  if ((((fields::hknpCollisionCache *)cache)->m_type_m_storage == 1) && (2 < ((fields::hknpCollisionCache *)cache)->m_sizeDiv16)) {
    *(uint64_t *)(cache + 0x28) = 0;
    *(uint16_t *)(cache + 0x30) = 0;
  }
  if ((int)value1[1] != 0) {
    ((Callback6V)(*(uint64_t *)(*value1 + 0x28)))((uint64_t)(value1), (uint64_t)(tl), (uint64_t)(cache), (uint64_t)(childCdCacheStream), (uint64_t)(childCdCacheStreamPpu), (uint64_t)(childCdCacheWriter));
  }
  return;
}

// @f4 0x14175a820  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hknpDeactivatedIsland_hkContainerHeapAllocator_pushBack {
// pushBack: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void pushBack(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::pushBack(const T& e)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, e);
    m_size++;
}

template void hkArray<uint64_t>::pushBack(const uint64_t& t);
}   // namespace ns_hkArray_hknpDeactivatedIsland_hkContainerHeapAllocator_pushBack

// @f4 0x14175a880  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hknpCollisionCacheRange_hkContainerHeapAllocator_pushBack {
// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Container/Array/hkArrayUtil.h and hkArrayUtil.inl,
// Common/Base/Container/hkContainerAllocators.h
// src: PC_PDB_2019 0x14175a880 (the real name: void hkArray<class hknpCollisionCacheRange,struct hkContainerHeapAllocator>::pushBack(class hknpCollisionCacheRange const &)); 0x1414d7200 (hkArrayUtil::_reserveMore)

class hkBlockStreamBase
{
public:
    class Block;

    // src: Havok 2014.1.0 SDK, Common/Base/Container/BlockStream/hkBlockStreamBaseRange.h (HK_ALIGN16 on m_startBlock)
    class Range
    {
    public:
        __declspec(align(16)) Block* m_startBlock;
        unsigned short m_startByteLocation;
        unsigned short m_startBlockNumElements;
        int m_numElements;
    };
};

// src: PDB 1.10.155 (hknpCollisionCacheRange derives from hkBlockStreamBase::Range)
class hknpCollisionCacheRange : public hkBlockStreamBase::Range
{
};

class hkMemoryAllocator;

namespace hkTrait
{
    struct TypeIsClass
    {
    };
}

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);

    template <typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy, hkTrait::TypeIsClass)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T(tcopy);
        }
    }
};

template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = int(0x3FFFFFFF) };

    int getCapacity() const { return (m_capacityAndFlags & static_cast<int>(CAPACITY_MASK)); }
    void _pushBack(hkMemoryAllocator& alloc, const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T>
void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
    if (m_size == getCapacity())
    {
        hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
    }
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t, hkTrait::TypeIsClass());
    m_size++;
}

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }
};

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    typedef Allocator AllocatorType;

    void pushBack(const T& e);
};

// hkArray<T, Allocator>::pushBack (src: PC_PDB_2019 0x14175a880); f4check binds no target at this address under the map's name, so the function keeps its placeholder.
template <typename T, typename Allocator>
void hkArray<T, Allocator>::pushBack(const T& e)
{
    hkArrayBase<T>::_pushBack(AllocatorType().get(this), e);
}

template void hkArray<hknpCollisionCacheRange, hkContainerHeapAllocator>::pushBack(const hknpCollisionCacheRange& e);
}   // namespace ns_hkArray_hknpCollisionCacheRange_hkContainerHeapAllocator_pushBack

// @f4 0x14175a8e0  Havok/common/base/container/pointermap/hkpointermap.h:209
void hkMapBase_remove_uint64_hkMapOperations(void*, void*);

void* hkPointerMap_unsigned_int64_int_hkContainerHeapAllocator_remove_hknpDeactivationManager(void* apArg1, void* apArg2)
{
    hkMapBase_remove_uint64_hkMapOperations(apArg1, apArg2);
    return apArg2;
}
