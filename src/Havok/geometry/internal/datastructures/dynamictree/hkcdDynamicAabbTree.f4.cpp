// Functions of Havok/geometry/internal/datastructures/dynamictree/hkcdDynamicAabbTree in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "hkcdRay.h"

// @f4 0x141f37da0  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.inl:420
namespace ns_hkcdTreeQueries_closest_DefaultTree48Storage {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" const __m128 g_vectorfConstants_18_m128_f32_0;

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int elemSize);
};


struct hkContainerHeapAllocator {
    struct Allocator : public hkMemoryAllocator {};
    __forceinline hkMemoryAllocator& get() const;
};

extern "C" hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

__forceinline hkMemoryAllocator& hkContainerHeapAllocator::get() const
{
    return hkContainerHeapAllocator_s_alloc;
}


template <typename T, typename Allocator = hkContainerHeapAllocator>
class hkArray : public hkArrayBase<T> {
public:
    __forceinline hkArray() : hkArrayBase<T>() {}
    __forceinline ~hkArray()
    {
        int capFlags = this->m_capacityAndFlags;
        this->m_size = 0;
        if (capFlags >= 0) {
            Allocator().get().bufFree(this->m_data, (capFlags & 0x3fffffff) * static_cast<int>(sizeof(T)));
        }
    }
};

template <typename T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator> {
public:
    T* m_localMemory;
    int m_initialCapacity;

    __forceinline explicit hkLocalArray(int capacity)
        : hkArray<T, hkContainerHeapAllocator>(), m_initialCapacity(capacity)
    {
        hkLifoAllocator* alloc = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int bytes = (capacity * static_cast<int>(sizeof(T)) + 127) & ~127;
        T* mem = static_cast<T*>(alloc->fastBlockAlloc(bytes));
        this->m_data = mem;
        m_localMemory = mem;
        this->m_capacityAndFlags = capacity | static_cast<int>(0x80000000u);
    }

    __forceinline ~hkLocalArray()
    {
        T* localMem = m_localMemory;
        if (localMem == this->m_data) {
            this->m_size = 0;
        }
        int bytes = (m_initialCapacity * static_cast<int>(sizeof(T)) + 127) & ~127;
        hkLifoAllocator* alloc = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        alloc->fastBlockFree(localMem, bytes);
    }
};




namespace hkcdTreeQueriesStacks {
    template <int N, typename T>
    struct Dynamic {
        hkLocalArray<T> m_stack;
        __forceinline Dynamic() : m_stack(N) {}
        __forceinline ~Dynamic() {}
    };
}

namespace hkcdDynamicTree { class DefaultTree48Storage { public: typedef unsigned int NodeHandle; }; }
template <class T> struct WrappedClosestPointQuery {};

template <template <int, typename> class STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries {
    template <class QUERY>
    struct ClosestFromPointWrapper {
        QUERY* m_query;
        hkVector4f m_point;
        hkSimdFloat32 m_bestDistanceSquared;
        uint32_t m_hasHit;

        __forceinline ClosestFromPointWrapper(const hkVector4f& point, QUERY& query, const hkSimdFloat32& initDistSq)
            : m_query(&query), m_hasHit(0)
        {
            m_point = point;
            m_bestDistanceSquared = initDistSq;
        }
    };

    template <class TREE, class STACK_INST, class WRAPPER>
    static void unary(const TREE& tree, STACK_INST& stack, WRAPPER& wrapper);

    template <class TREE, class WRAPPER>
    static __forceinline void unary(const TREE& tree, WRAPPER& wrapper)
    {
        STACK<STACK_SIZE, typename TREE::NodeHandle> stack;
        unary(tree, stack, wrapper);
    }

    template <class TREE, class QUERY>
    static hkSimdFloat32 closest(
        const TREE& tree,
        const hkVector4f& point,
        QUERY& query,
        const hkSimdFloat32& initialDistanceSquared);
};

// src: PC_PDB_2019 0x141f37da0
template <>
template <>
hkSimdFloat32 hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::closest<
    hkcdDynamicTree::DefaultTree48Storage,
    WrappedClosestPointQuery<hkcdDynamicTree::DefaultTree48Storage> >(
    const hkcdDynamicTree::DefaultTree48Storage& tree,
    const hkVector4f& point,
    WrappedClosestPointQuery<hkcdDynamicTree::DefaultTree48Storage>& query,
    const hkSimdFloat32& initialDistanceSquared)
{
    ClosestFromPointWrapper<WrappedClosestPointQuery<hkcdDynamicTree::DefaultTree48Storage> > masterQuery(point, query, initialDistanceSquared);
    unary(tree, masterQuery);
    return masterQuery.m_bestDistanceSquared;
}
}   // namespace ns_hkcdTreeQueries_closest_DefaultTree48Storage

// @f4 0x141f38400  Havok/geometry/internal/algorithms/treequeries/hkcdaabbtreeinternals.h:135
namespace ns_hkcdAabbTree_queryAabbHits_hkcdDynamicTree_DefaultTree48Storage {
// hkcdTreeQueriesStacks::Dynamic<64, unsigned int>  // src: PDB 1.10.155
// A scratch array that keeps its first buffer on the thread's lifo stack.
template <int SIZE, typename T>
class TreeQueryStack : public hkArray<T, hkContainerHeapAllocator>
{
public:
	__forceinline TreeQueryStack() : m_initialCapacity(SIZE)
	{
		T* memory = (hkAllocateStack<T>(SIZE));
		m_data = memory;
		m_localMemory = memory;
		m_capacityAndFlags = SIZE | hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
	}

	__forceinline ~TreeQueryStack()
	{
		if (m_localMemory == begin())
		{
			clear();
		}
		hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
	}

	T* m_localMemory;
	int m_initialCapacity;
};

// WrappedAabbHitsQuery: appends the key of every leaf that overlaps the box.  // src: PDB 1.10.155
class WrappedAabbHitsQuery
{
public:
	WrappedAabbHitsQuery(hkArray<unsigned int, hkContainerTempAllocator>& hits, hkResult& resultOut)
		: m_hits(&hits), m_resultOut(&resultOut)
	{
	}

	hkArray<unsigned int, hkContainerTempAllocator>* m_hits;
	hkResult* m_resultOut;
};

// AabbOverlapsNoEarlyExitWrapper: the box and the callback the query walks with.  // src: PDB 1.10.155
class AabbOverlapsNoEarlyExitWrapper
{
public:
	AabbOverlapsNoEarlyExitWrapper(WrappedAabbHitsQuery& queryContext, const hkAabb& aabb)
		: m_query(&queryContext), m_aabb(aabb)
	{
	}

	WrappedAabbHitsQuery* m_query;
	hkAabb m_aabb;
};

namespace hkcdDynamicTree
{
	class DefaultTree48Storage;
}

extern "C" void hkcdTreeQueries_unary_DefaultTree48Storage_WrappedAabbHitsQuery(const void* treePtr, TreeQueryStack<64, unsigned int>& stackInstance,
                              AabbOverlapsNoEarlyExitWrapper& query);

// hkcdAabbTree_queryAabbHits<hkcdDynamicTree::DefaultTree48Storage>  // src: PC_PDB_2019 0x141f38400
// Collects the keys of all leaves of the dynamic tree that overlap the box.
template <class TREE>
hkResult hkcdAabbTree_queryAabbHits(const void* treePtr, const hkAabb& aabb,
                                   hkArray<unsigned int, hkContainerTempAllocator>& hits)
{
	hkResult result = HK_SUCCESS;
	WrappedAabbHitsQuery wahq(hits, result);
	AabbOverlapsNoEarlyExitWrapper query(wahq, aabb);
	TreeQueryStack<64, unsigned int> stackInstance;
	hkcdTreeQueries_unary_DefaultTree48Storage_WrappedAabbHitsQuery(treePtr, stackInstance, query);
	return result;
}

template hkResult hkcdAabbTree_queryAabbHits<hkcdDynamicTree::DefaultTree48Storage>(
	const void* treePtr, const hkAabb& aabb, hkArray<unsigned int, hkContainerTempAllocator>& hits);
}   // namespace ns_hkcdAabbTree_queryAabbHits_hkcdDynamicTree_DefaultTree48Storage

// @f4 0x141f38e80  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.inl:322
namespace ns_hkcdTreeQueries_rayCast_hkcdDynamicTree_DefaultTree48Storage_hkcdRay {
namespace hkcdDynamicTree
{
class DefaultTree48Storage;
}


template <class Storage>
struct WrappedRaycastQuery;

template <class T>
class hkLocalArray : public hkArray<T>
{
public:
    explicit __forceinline hkLocalArray(int capacity) : m_localCapacity(capacity)
    {
        this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
        m_localMemory = this->m_data;
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
    }

    __forceinline ~hkLocalArray()
    {
        if (m_localMemory == this->m_data) {
            this->clear();
        }
        hkDeallocateStack(m_localMemory, m_localCapacity);
    }

private:
    T* m_localMemory;
    int m_localCapacity;
};

struct hkcdTreeQueriesStacks
{
    template <int Capacity, class T>
    struct Dynamic : hkLocalArray<T>
    {
        __forceinline Dynamic() : hkLocalArray<T>(Capacity) {}
        __forceinline ~Dynamic() {}
    };
};

template <template <int, class> class Stacks, int Capacity, int Options>
class hkcdTreeQueries
{
public:
    template <class Query>
    struct RayCastWrapper
    {
        Query& m_query;
        hkcdRay m_ray;
        hkUint32 m_hitNode;

        __forceinline RayCastWrapper(Query& query, const hkcdRay& ray) : m_query(query), m_ray(ray), m_hitNode(-1) {}
    };

    template <class Tree, class Stack, class Query>
    static void unary(const Tree& tree, Stack& stack, Query& query);

    template <class Tree, class Query>
    static hkSimdFloat32 rayCast(const Tree& tree, const hkcdRay& ray, Query& query);
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> TreeQueries;
typedef hkcdDynamicTree::DefaultTree48Storage TreeStorage;
typedef WrappedRaycastQuery<TreeStorage> RaycastQuery;

// src: PC_PDB_2019 0x141f38e80
template <>
template <>
hkSimdFloat32 TreeQueries::rayCast(const TreeStorage& tree, const hkcdRay& ray, RaycastQuery& query)
{
    RayCastWrapper<RaycastQuery> masterQuery(query, ray);
    {
        hkcdTreeQueriesStacks::Dynamic<64, hkUint32> stack;
        unary(tree, stack, masterQuery);
    }
    return masterQuery.m_ray.m_direction.getComponent<3>();
}
}   // namespace ns_hkcdTreeQueries_rayCast_hkcdDynamicTree_DefaultTree48Storage_hkcdRay

// @f4 0x141f390e0  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.inl:381
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdTreeQueries_sphereCast_hkcdDynamicTree {
// src: PC_PDB_2019 0x141f390e0
// hkcdTreeQueries<Dynamic,64,0>::sphereCast<DefaultTree48Storage, WrappedRaycastQuery<DefaultTree48Storage>>: wrap the
// query in a SphereCastWrapper (masterQuery), run the stack-based unary walk with a 64-entry local stack and return
// the hit fraction left in the ray direction's w.
// Havok 2014.1 unit (hkcdDynamicAabbTree.obj): /Ox /Ob1 /Oi /Ot /GF /MD /GS- /fp:fast /GR.
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hkcdRay
{
    __forceinline const hkSimdReal getFraction() const { return m_direction.getComponent<3>(); }

    hkVector4 m_origin;
    hkVector4 m_direction;
    hkVector4 m_invDirection;
};

// Private stand-in for hkLocalArray: an hkArray whose initial storage comes from the LIFO stack allocator.
template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
    __forceinline hkLocalArray(int capacity) : m_initialCapacity(capacity)
    {
        this->m_data = hkAllocateStack<T>(capacity, "hkLocalArray");
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }

    __forceinline ~hkLocalArray()
    {
        if (m_localMemory == this->m_data)
        {
            this->m_size = 0;
        }
        hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
    }

    T* m_localMemory;
    int m_initialCapacity;
};

class hkcdDynamicTree
{
public:
    struct DynamicStorage32
    {
        typedef hkUint32 Index;
        hkUint8 m_pad0[0x28];
    };

    template <typename STORAGE>
    struct Tree : public STORAGE
    {
    };

    class DefaultTree48Storage : public Tree<DynamicStorage32>
    {
    };
};

namespace hkcdAabbTreeQueries
{
    class RaycastCollector;
}

template <typename TREE>
struct WrappedRaycastQuery
{
    hkcdAabbTreeQueries::RaycastCollector* m_collector;
    hkUint32 m_hasHit;
};

struct hkcdTreeQueriesStacks
{
    template <int N, typename T>
    struct Dynamic : public hkLocalArray<T>
    {
        __forceinline Dynamic() : hkLocalArray<T>(N) {}
        __forceinline ~Dynamic() {}
    };
};

template <template <int, typename> class STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
    template <typename QUERY>
    struct BaseWrapper
    {
        __forceinline BaseWrapper(QUERY* query) : m_query(query) {}

        QUERY* m_query;
    };

    template <typename QUERY>
    struct SphereCastWrapper : public BaseWrapper<QUERY>
    {
        __forceinline SphereCastWrapper(QUERY* query, const hkcdRay& ray, hkSimdRealParameter radius)
            : BaseWrapper<QUERY>(query), m_ray(ray), m_selectResult(-1)
        {
            m_radius.setAll(radius);
        }

        __forceinline const hkSimdReal getFraction() const { return m_ray.getFraction(); }

        hkcdRay m_ray;
        hkVector4 m_radius;
        int m_selectResult;
    };

    template <typename TREE, typename STACK_T, typename QUERY>
    static void unary(const TREE& tree, STACK_T& stack, QUERY& query);

    template <typename TREE, typename QUERY>
    static __forceinline void unary(const TREE& tree, QUERY& query)
    {
        STACK<STACK_SIZE, typename TREE::Index> stack;
        unary(tree, stack, query);
    }

    template <typename TREE, typename QUERY>
    static hkSimdReal sphereCast(const TREE& tree, const hkcdRay& ray, hkSimdRealParameter radius, QUERY& query);
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicQueries64;

template <>
template <>
hkSimdReal hkcdDynamicQueries64::sphereCast<hkcdDynamicTree::DefaultTree48Storage, WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage> >(
    const hkcdDynamicTree::DefaultTree48Storage& tree, const hkcdRay& ray, hkSimdRealParameter radius,
    WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage>& query)
{
    SphereCastWrapper<WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage> > masterQuery(&query, ray, radius);
    unary(tree, masterQuery);
    return masterQuery.getFraction();
}
}   // namespace ns_hkcdTreeQueries_sphereCast_hkcdDynamicTree
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f3a9c0  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.inl:84
namespace ns_hkcdTreeQueries_unary_hkcdDynamicTree_DefaultTree48Storage_RayCastWrapper {
extern "C" {
    __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
    extern unsigned long hkMemoryRouter_s_memoryRouter;
}

struct hkMemoryAllocator {
    virtual void unused0();
    virtual void unused1();
    virtual void unused2();
    virtual void unused3();
    virtual void blockFree(void* p, int numBytes);
};

struct hkContainerHeapAllocatorObj : public hkMemoryAllocator {};
extern "C" hkContainerHeapAllocatorObj hkContainerHeapAllocator_s_alloc;


namespace hkcdDynamicTree {
    class DefaultTree48Storage {};
}

template <typename Storage>
struct WrappedRaycastQuery {};

namespace hkcdTreeQueriesStacks {
    template <int SIZE, typename T>
    struct Dynamic {
        T* m_data;
        int m_size;
        int m_capacityAndFlags;
        void* m_initialMemory;
        int m_initialCapacity;

        __forceinline Dynamic() {
            m_data = 0;
            m_size = 0;
            m_capacityAndFlags = (int)0x80000000;
            m_initialCapacity = SIZE;
            hkLifoAllocator* alloc = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
            void* mem = alloc->fastBlockAlloc(SIZE * (int)sizeof(T));
            m_data = (T*)mem;
            m_initialMemory = mem;
            m_capacityAndFlags = (int)(0x80000000 | SIZE);
        }

        __forceinline ~Dynamic() {
            void* p = m_initialMemory;
            if (p == m_data) {
                m_size = 0;
            }
            int numBytes = ((m_initialCapacity * (int)sizeof(T)) + 0x7f) & ~0x7f;
            hkLifoAllocator* alloc = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
            alloc->fastBlockFree(p, numBytes);
            m_size = 0;
            if ((m_capacityAndFlags & (int)0x80000000) == 0) {
                ((hkMemoryAllocator*)&hkContainerHeapAllocator_s_alloc)->blockFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (int)sizeof(T));
            }
        }
    };
}

template <template <int, typename> class STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries {
    template <typename QUERY>
    struct RayCastWrapper {};

    template <typename TREE, typename STACK_TYPE, typename QUERY>
    static void unary(const TREE& tree, STACK_TYPE& stack, QUERY& query);

    template <typename TREE, typename QUERY>
    static void unary(const TREE& tree, QUERY& query);
};

// src: PC_PDB_2019 0x141f3a9c0
template <>
template <>
void hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::unary<
    hkcdDynamicTree::DefaultTree48Storage,
    hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::RayCastWrapper<
        WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage> > >(
    const hkcdDynamicTree::DefaultTree48Storage& tree,
    hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::RayCastWrapper<
        WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage> >& query)
{
    hkcdTreeQueriesStacks::Dynamic<64, unsigned int> stack;
    unary(tree, stack, query);
}
}   // namespace ns_hkcdTreeQueries_unary_hkcdDynamicTree_DefaultTree48Storage_RayCastWrapper

// @f4 0x141f3aea0  Havok/geometry/internal/datastructures/dynamictree/hkcddynamictree.h:519
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace ns_hkcdDynamicTree_DefaultTree48Storage_ctor {
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_2

namespace hkcdDynamicTree {

    struct Codec32 {
        char pad[48];
    };

    struct DynamicStorage32 {
        hkArray<Codec32> m_nodes;
        unsigned int m_firstFree;

        inline DynamicStorage32() : m_firstFree(0) {}

        inline void clear() {
            m_nodes.clearAndDeallocate();
            m_firstFree = 0;
        }
    };

    template <typename Storage>
    struct Tree : public Storage {
        unsigned int m_numLeaves;
        unsigned int m_root;
        unsigned int m_path;
        unsigned int m_pad;

        __forceinline Tree() { clear(); }
        inline void clear() {
            Storage::clear();
            m_path = 0;
            m_root = 0;
            m_numLeaves = 0;
        }
    };

    class DefaultTree48Storage : public Tree<DynamicStorage32> {
    public:
        DefaultTree48Storage();
    };

    // src: PC_PDB_2019 0x141f3aea0
    DefaultTree48Storage::DefaultTree48Storage() {
    }
}
}   // namespace ns_hkcdDynamicTree_DefaultTree48Storage_ctor
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x141f3af10  Havok/geometry/internal/algorithms/treequeries/hkcdTreeQueriesStacks.inl:62
namespace ns_hkcdTreeQueriesStacks_Dynamic_dtor_DefaultTree48Storage {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
template <typename T>
inline void hkDeallocateStack(T* p, int n) {
    hkMemoryRouter::getInstance().stack().fastBlockFree(p, (n * static_cast<int>(sizeof(T)) + 127) & ~127);
}
template <typename T>
class hkLocalArray : public hkArray<T> {
public:
    __forceinline ~hkLocalArray() {
        if (m_localMemory == this->m_data)
            this->m_size = 0;
        hkDeallocateStack(m_localMemory, m_initialCapacity);
    }
    T* m_localMemory;        // 10
    int m_initialCapacity;   // 18
};
namespace hkcdDynamicTree { struct DefaultTree48Storage; }
template <template <int, class> class STACK, int N, int M>
struct hkcdTreeQueries {
    template <class A, class B>
    struct SlotPair { int m_a; int m_b; };
};
namespace hkcdTreeQueriesStacks {
template <int N, class T>
struct Dynamic {
    ~Dynamic();
    hkLocalArray<T> m_stack;   // 00
};
}
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::SlotPair<hkcdDynamicTree::DefaultTree48Storage, hkcdDynamicTree::DefaultTree48Storage> SlotPair48;

// src: PC_PDB_2019 0x141f3af10
template <>
hkcdTreeQueriesStacks::Dynamic<64, SlotPair48>::~Dynamic() {}
}   // namespace ns_hkcdTreeQueriesStacks_Dynamic_dtor_DefaultTree48Storage

// @f4 0x141f3b040  Havok/common/base/container/localarray/hklocalarray.h:54
namespace ns_hkLocalArray_dtor_DefaultTree48Storage {
extern "C" void* (__stdcall* __imp_TlsGetValue)(unsigned long dwTlsIndex);

// src: PC_PDB_2019 0x141f3b040
extern unsigned int hkMemoryRouter_s_memoryRouter;


extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

class hkLifoAllocator
{
public:
	static void hkDeallocateStack(void* p, int numBytes)
	{
		int iSize = (numBytes + 0x7F) & ~0x7F;
		hkLifoAllocator* pAlloc = (hkLifoAllocator*)__imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
		int iSize16 = (iSize + 0xF) & ~0xF;
		if (iSize <= pAlloc->m_iBlockSize
			&& (char*)p + iSize16 == pAlloc->m_pCur
			&& pAlloc->m_pBlockStart != p)
		{
			pAlloc->m_pCur = (char*)p;
			return;
		}
		pAlloc->slowBlockFree(p, iSize16);
	}

	char m_pad0[0x10];
	int m_iBlockSize;
	char m_pad1[4];
	char* m_pCur;
	char m_pad2[8];
	void* m_pBlockStart;

protected:
	void slowBlockFree(void* p, int numBytes);
};

struct Elem
{
	char m_pad[8];
};


template <typename T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator>
{
public:
	T* m_pLocal;
	int m_iLocalSize;

	~hkLocalArray()
	{
		if (m_pLocal == this->m_data)
			this->m_size = 0;

		hkLifoAllocator::hkDeallocateStack(m_pLocal, m_iLocalSize * (int)sizeof(T));
	}
};

template class hkLocalArray<Elem>;
}   // namespace ns_hkLocalArray_dtor_DefaultTree48Storage
