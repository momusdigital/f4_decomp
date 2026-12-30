// Functions of Havok/geometry/internal/algorithms/gsk/hkcdGsk in the original source (src: PDB 1.10.155).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <windows.h>
#include <cstdint>
#include <intrin.h>
#include "hknpCollisionTypes.h"
#include "havok_base.h"
#include "types/hkcdGsk_Vector4Shape.h"

// @f4 0x14150e5d0  Havok/geometry/internal/algorithms/gsk/hkcdGsk.cpp:99
namespace ns_hkcdGsk_linearCast {
// src: RTTI hkcdGsk_Vector4ShapeInterface
extern void* hkcdGsk_Vector4ShapeInterface_vftable[];

// src: RTTI hkcdGsk_Vector4ShapeInterface
struct ShapeInterface {
    void** vtable;
    ShapeInterface() { vtable = hkcdGsk_Vector4ShapeInterface_vftable; }
};

// A vertex list.  src: reasoned name
struct Shape {
    const void* vertices;
    int32_t count;
};

// src: reasoned name
struct Result {
    char unknown000[0xb8];
};

// src: reasoned name
struct LinearCastOutput {
    char unknown000[0x10];
    char normal[0x10];
};

void hkcdGskImpl_hkcdGsk_Vector4ShapeInterface_linearCast_hkcdGsk_Cache(Result* result, ShapeInterface* shape, Shape* a, Shape* b, void* transform,
                   void* cache, LinearCastOutput* output, void* normal);

// Runs GSK between two vertex lists.  src: reasoned name
void hkcdGsk_linearCast(const hkcdVertex* vertsShape, int32_t numVertsShape, const hkcdVertex* vertsCast, int32_t numVertsCast,
                   void* input, void* cache, LinearCastOutput* output)
{
    ShapeInterface shape;
    Shape shapeA = { vertsShape, numVertsShape };
    Shape shapeB = { vertsCast, numVertsCast };
    Result gsk;
    hkcdGskImpl_hkcdGsk_Vector4ShapeInterface_linearCast_hkcdGsk_Cache(&gsk, &shape, &shapeA, &shapeB, input, cache, output, output->normal);
}
}   // namespace ns_hkcdGsk_linearCast

// @f4 0x14150e650  Havok/geometry/internal/algorithms/gsk/hkcdGsk.cpp:110
namespace ns_hkcdGsk_rayCast_hkcdVertex {
class hkcdVertex;
struct StackObj20
{
    void* m0; // +0x0
    int m8; // +0x8
};

struct RayCastOutput;

struct RayCastOutput
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void hkcdGskBase_castRay_hkcdGsk_Vector4Shape(void*, void*, void*, RayCastOutput*);

void hkcdGsk_rayCast(void* verts, int numVerts, void* input, RayCastOutput* output)
{
    StackObj20 shape;
    shape.m0 = verts;
    shape.m8 = numVerts;
    hkcdGskBase_castRay_hkcdGsk_Vector4Shape(&shape, input, &output->m10, output);
}
}   // namespace ns_hkcdGsk_rayCast_hkcdVertex

// @f4 0x14150e7d0  Havok/geometry/internal/algorithms/gsk/hkcdGskImpl.inl:79
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdGskBase_checkTriangleBoundaries_1 {
// hkcdGskBase::_checkTriangleBoundaries<1>  // src: PC_PDB_2019 0x14150e7d0
// Written after the Havok 2014.1.0 SDK: hkcdgskimpl.inl is not shipped, so the body follows the SDK's compiled
// hkcdInternal.lib (its debug build's line order and calls).
// Tests the point a against the three edges of triangle b: returns the mask of the edges a lies outside of and keeps the
// three edge dots. With the orientation check on, it also gives the triangle's normal in supportOut, and a point inside
// all three edges but behind the triangle flips the normal and swaps the first two vertices.
#define HK_DISABLE_MATH_CONSTRUCTORS   // this unit's own setting; the shared header asks such a unit to define it first


// src: PC_PDB_2019 0x14150e7d0 (class hkcdGskBase: its layout and the members this function uses); a private stand-in
// until include/ has the class
class hkcdGskBase
{
	protected:

		template <int CHECK_ORIENTATION>
		int _checkTriangleBoundaries( const hkVector4& a, hkVector4* __restrict b, hkVector4* __restrict supportOut );

		hkVector4 m_checkTriangleDots;   // src: PC_PDB_2019 0x14150e7d0
		uint8_t unknown010[0x10];
		hkcdVertex m_verticesA[4];   // src: PC_PDB_2019 0x14150e7d0
		hkcdVertex m_verticesBinA[4];   // src: PC_PDB_2019 0x14150e7d0
		uint8_t unknown0A0[0x20];
};

// src: PC_PDB_2019 0x14150e7d0 (parameter and local names)
template <int CHECK_ORIENTATION>
__forceinline int hkcdGskBase::_checkTriangleBoundaries( const hkVector4& a, hkVector4* __restrict b, hkVector4* __restrict supportOut )
{
	hkVector4 edge0; edge0.setSub( b[2], b[1] );
	hkVector4 edge1; edge1.setSub( b[0], b[2] );
	hkVector4 edge2; edge2.setSub( b[1], b[0] );

	hkVector4 support; support.setCross( edge0, edge1 );

	hkVector4 dots;
	{
		hkVector4 pt0; pt0.setSub( a, b[1] );
		hkVector4 pt1; pt1.setSub( a, b[2] );
		hkVector4 pt2; pt2.setSub( a, b[0] );
		hkVector4 a0; a0.setCross( pt0, edge0 );
		hkVector4 a1; a1.setCross( pt1, edge1 );
		hkVector4 a2; a2.setCross( pt2, edge2 );

		hkVector4Util::dot3_3vs3( a0, support, a1, support, a2, support, dots );
	}

	int mask = dots.lessZero().getMask<hkVector4ComparisonMask::MASK_XYZ>();

	if ( CHECK_ORIENTATION )
	{
		hkVector4 pt0; pt0.setSub( m_verticesA[0], m_verticesBinA[0] );
		if ( mask == hkVector4ComparisonMask::MASK_XYZ )
		{
			if ( support.dot<3>( pt0 ).isLessZero() )
			{
				support.setNeg<4>( support );
				hkMath::swapAligned( b[0], b[1] );
				dots.setPermutation<hkVectorPermutation::YXZW>( dots );
			}
		}
		*supportOut = support;
	}

	m_checkTriangleDots = dots;
	return mask;
}

template int hkcdGskBase::_checkTriangleBoundaries<1>( const hkVector4& a, hkVector4* __restrict b, hkVector4* __restrict supportOut );
}   // namespace ns_hkcdGskBase_checkTriangleBoundaries_1
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14150eb00  Havok/geometry/internal/algorithms/gsk/hkcdGskImpl.inl:1164
namespace ns_hkcdGskBase_castRay_hkcdGsk_Vector4Shape {

struct hkPadSpuInt { int m_value; unsigned char m_pad[12]; };

namespace hkcdGsk {
struct LinearCastInput { unsigned char m_pad[112]; };
struct RayCastInput : LinearCastInput { };
}


class hkcdGskBase {
public:
    hkVector4f m_checkTriangleDots;
    hkPadSpuInt m_lastDimB;
    hkcdVertex m_verticesA[4];
    hkcdVertex m_verticesBinA[4];
    hkVector4f m_support;
    hkVector4f m_closestPointOnEdgeA;

    template <typename SHAPE>
    struct RayCastShapeInterface {
        virtual void getSupportingVertices(const void*, const hkVector4f&, const hkVector4f&, const hkTransformf&, unsigned int*, hkcdVertex*, void*, void*) const;
        int m_x;
        unsigned char m_y;
    };

    template <typename SHAPE>
    static bool castRay(const SHAPE* shape, const hkcdGsk::RayCastInput& input, hkSimdFloat32& fractionInOut, hkVector4f& normalOut);
};

template <typename IFACE>
class hkcdGskImpl : public hkcdGskBase {
public:
    template <typename I>
    bool linearCast(const I* iface, const void* shapeA, const void* shapeB,
                    const hkcdGsk::LinearCastInput& input,
                    I* __restrict outIface,
                    hkSimdFloat32& fraction, hkVector4f& normal);
};

// src: PC_PDB_2019 0x14150eb00
template <typename SHAPE>
bool hkcdGskBase::castRay(const SHAPE* shape, const hkcdGsk::RayCastInput& input,
                          hkSimdFloat32& fractionInOut, hkVector4f& normalOut)
{
    typedef RayCastShapeInterface<SHAPE> Interface;
    hkcdGskImpl<Interface> gsk;
    Interface shapeInterface;
    shapeInterface.m_x = 0;
    shapeInterface.m_y = 0x41;

    bool hit = gsk.linearCast<Interface>(&shapeInterface, shape, 0, input, &shapeInterface, fractionInOut, normalOut);
    return hit && (_mm_ucomineq_ss(fractionInOut.m_real, _mm_setzero_ps()) != 0);
}

template bool hkcdGskBase::castRay<hkcdGsk_Vector4Shape>(const hkcdGsk_Vector4Shape*, const hkcdGsk::RayCastInput&, hkSimdFloat32&, hkVector4f&);
}   // namespace ns_hkcdGskBase_castRay_hkcdGsk_Vector4Shape

// @f4 0x1415161a0  Havok/common/base/container/localarray/hklocalarray.h:35
namespace ns_hkLocalArray_hkcdVertex_ctor {
// src: PC_PDB_2019 0x1415161a0
// hkLocalArray<hkcdVertex>::hkLocalArray(int)

extern "C" DWORD hkMemoryRouter_s_memoryRouter;


class hkLifoAllocator
{
public:
    char m_pad0[0x10];
    int m_stackCapacity;       // +0x10
    char m_pad14[4];
    char* m_stackPointer;      // +0x18
    char* m_stackEnd;          // +0x20
};

extern "C" void* hkLifoAllocator_allocateFromNewSlab(void* self, int size);

template <class T>
class hkLocalArray
{
public:
    T* m_data;                  // +0x00
    int m_size;                 // +0x08
    int m_capacityAndFlags;     // +0x0c
    T* m_localMemory;           // +0x10
    int m_initialCapacity;      // +0x18

    hkLocalArray(int capacity);
};

template <class T>
hkLocalArray<T>::hkLocalArray(int capacity)
{
    m_capacityAndFlags = 0x80000000;
    m_initialCapacity = capacity;
    m_data = 0;
    m_size = 0;

    T* mem = 0;
    if (capacity)
    {
        hkLifoAllocator* alloc = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        int bytes = capacity * sizeof(T);
        int aligned = (bytes + 0x7f) & ~0x7f;
        char* top = alloc->m_stackPointer;
        char* newTop = top + aligned;
        if (aligned <= alloc->m_stackCapacity && newTop <= alloc->m_stackEnd)
        {
            alloc->m_stackPointer = newTop;
        }
        else
        {
            top = (char*)hkLifoAllocator_allocateFromNewSlab(alloc, aligned);
        }
        mem = (T*)top;
    }
    m_data = mem;
    m_localMemory = mem;
    m_capacityAndFlags = capacity | 0x80000000;
}

template hkLocalArray<hkcdVertex>::hkLocalArray(int);
}   // namespace ns_hkLocalArray_hkcdVertex_ctor

// @f4 0x141516280  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkcdVertex_hkContainerHeapAllocator_dtor {
// The heap every array's block comes from: an object with a virtual free entry.
class hkMemoryAllocator
{
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* block, int bytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;


// A heap array: its block, the number of elements in use, and the capacity
// with the top bit set when the array does not own the block.
struct Object2
{
    hkcdVertex* data;
    int size;
    int capacityAndFlags;
};

// Empties the array and returns its block to the heap when the array owns it.
void hkArray_hkcdVertex_hkContainerHeapAllocator_dtor(Object2* array)
{
    int capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0)
    {
        int bytes = (capacityAndFlags & 0x3fffffff) * (int)sizeof(hkcdVertex);
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->bufFree(array->data, bytes);
    }
    array->data = 0;
    array->capacityAndFlags = (int)0x80000000;
}
}   // namespace ns_hkArray_hkcdVertex_hkContainerHeapAllocator_dtor

// @f4 0x1415162f0  Havok/common/base/container/localarray/hklocalarray.h:54
namespace ns_hkLocalArray_hkcdVertex_dtor {
// src: placeholder name for hkLocalArray destructor hkLocalArray_hkcdVertex_dtor (hkLifoAllocator inline blockFree; shape from local disassembly)
extern "C" __declspec(dllimport) void *__stdcall TlsGetValue(unsigned long index);
extern unsigned int hkMemoryRouter_s_memoryRouter;
struct hkMemoryAllocator {
    virtual void v0(); virtual void blockAlloc(); virtual void blockFree(); virtual void bufAlloc();
    virtual void bufFree(void *p, int numBytes);
};
struct hkContainerHeapAllocatorStub : hkMemoryAllocator { };
extern hkContainerHeapAllocatorStub hkContainerHeapAllocator_s_alloc;
class hkLifoAllocator {
public:
    void blockFree(void *p, int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && (char *)p + numBytes == m_cur && m_firstNonLifoEnd != p)
            m_cur = p;
        else
            slowBlockFree(p, numBytes);
    }
protected:
    void slowBlockFree(void *p, int numBytes);
    char pad0[0x10];
    int m_slabSize; int pad1;
    void *m_cur; char pad2[8];
    void *m_firstNonLifoEnd;
};
struct hkLocalArrayStub {
    char *m_data; int m_size; int m_capacityAndFlags; char *m_localMemory; int m_initialCapacity;
    ~hkLocalArrayStub();
};
hkLocalArrayStub::~hkLocalArrayStub()
{
    if (m_localMemory == m_data) m_size = 0;
    int numBytes = (m_initialCapacity * (1 << 4) + 127) & ~127;
    ((hkLifoAllocator *)TlsGetValue(hkMemoryRouter_s_memoryRouter))->blockFree(m_localMemory, numBytes);
    m_size = 0;
    if (m_capacityAndFlags >= 0)
        static_cast<hkMemoryAllocator &>(hkContainerHeapAllocator_s_alloc).bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (1 << 4));
    m_data = 0;
    m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkLocalArray_hkcdVertex_dtor

// @f4 0x1415163d0  Havok/geometry/internal/algorithms/gsk/hkcdGskImpl.h:94
namespace ns_hkcdGskBase_RayCastShapeInterface_hkcdGsk_Vector4Shape_operator_delete {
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

void hkcdGskBase_RayCastShapeInterface_hkcdGsk_Vector4Shape_operator_delete(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace ns_hkcdGskBase_RayCastShapeInterface_hkcdGsk_Vector4Shape_operator_delete

// @f4 0x141516410  Havok/geometry/internal/algorithms/gsk/hkcdGskImpl.h:84
namespace ns_hkcdGskBase_ShapeInterface_operator_delete {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkcdGskBase_ShapeInterface_operator_delete(int64_t p)
{
  int64_t value1;

  if (p != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(p), (uint64_t)(8));
  }
  return;
}
}   // namespace ns_hkcdGskBase_ShapeInterface_operator_delete

// @f4 0x141516490
namespace ns_hkcdGskBase_RayCastShapeInterface_scalar_deleting_dtor {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t hkcdGskBase_ShapeInterface_vftable[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hkcdGskBase_RayCastShapeInterface_scalar_deleting_dtor(uint64_t *self,uint64_t argument2)
{
  int64_t value1;

  *self = reinterpret_cast<uint64_t>(hkcdGskBase_ShapeInterface_vftable);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(self), (uint64_t)(0x10));
  }
  return self;
}
}   // namespace ns_hkcdGskBase_RayCastShapeInterface_scalar_deleting_dtor

// @f4 0x1415164d0
namespace ns_hkcdGskBase_ShapeInterface_scalar_deleting_dtor {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t hkcdGskBase_ShapeInterface_vftable[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hkcdGskBase_ShapeInterface_scalar_deleting_dtor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(hkcdGskBase_ShapeInterface_vftable);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(8));
  }
  return argument1;
}
}   // namespace ns_hkcdGskBase_ShapeInterface_scalar_deleting_dtor

// @f4 0x141516510
namespace ns_hkcdGsk_Vector4ShapeInterface_scalar_deleting_dtor {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t hkcdGskBase_ShapeInterface_vftable[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hkcdGsk_Vector4ShapeInterface_scalar_deleting_dtor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(hkcdGskBase_ShapeInterface_vftable);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(8));
  }
  return argument1;
}
}   // namespace ns_hkcdGsk_Vector4ShapeInterface_scalar_deleting_dtor

// @f4 0x141516550  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkcdVertex_clearAndDeallocate {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141516550)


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
}   // namespace ns_hkArrayBase_hkcdVertex_clearAndDeallocate

// @f4 0x1415170e0  Havok/geometry/internal/algorithms/gsk/hkcdGsk.cpp:58
namespace ns_hkcdGsk_Vector4ShapeInterface_unpackCache {



namespace hkcdGsk
{
    // src: Havok (hkcdGsk::Cache: the simplex vertex ids, then the packed dimensions)
    struct Cache
    {
        unsigned char m_vertexIds[4];   // 00
        unsigned char m_dimAb;          // 04
    };
}

// src: reasoned (the shapes this interface reads are vertex arrays)
struct hkcdGskVertexShape
{
    const hkcdVertex* m_vertices;   // 00
};

namespace hkcdGskBase
{
    // src: PC_PDB_2019 (hkcdGskBase::ShapeInterface)
    struct ShapeInterface
    {
        virtual ~ShapeInterface();
    };
}

// src: PC_PDB_2019 (hkcdGsk_Vector4ShapeInterface)
struct hkcdGsk_Vector4ShapeInterface : public hkcdGskBase::ShapeInterface
{
    void _unpackCache(const void* gskCache, const void* shapeA, const void* shapeB, hkPadSpu<int>& dimA, hkcdVertex* verticesOfAinA,
                      hkPadSpu<int>& dimB, hkcdVertex* verticesOfBinB) const;
};

// src: PC_PDB_2019 0x1415170e0
void hkcdGsk_Vector4ShapeInterface::_unpackCache(const void* gskCache, const void* shapeA, const void* shapeB, hkPadSpu<int>& dimA,
                                                 hkcdVertex* verticesOfAinA, hkPadSpu<int>& dimB, hkcdVertex* verticesOfBinB) const
{
    const hkcdGsk::Cache* cache = static_cast<const hkcdGsk::Cache*>(gskCache);
    const hkcdGskVertexShape* a = static_cast<const hkcdGskVertexShape*>(shapeA);
    const hkcdGskVertexShape* b = static_cast<const hkcdGskVertexShape*>(shapeB);

    const unsigned int dims = cache->m_dimAb;
    dimA = dims >> 6;
    dimB = dims & 3;
    {
        int n = dimA;
        hkcdVertex* dst = verticesOfAinA;
        const unsigned char* ids = cache->m_vertexIds;
        do
        {
            int id = *ids++;
            *dst++ = a->m_vertices[id];
        } while (--n);
    }
    {
        const unsigned char* ids = cache->m_vertexIds + (dims >> 6);
        hkcdVertex* dst = verticesOfBinB;
        int n = dimB;
        do
        {
            int id = *ids++;
            *dst++ = b->m_vertices[id];
        } while (--n);
    }
}
}   // namespace ns_hkcdGsk_Vector4ShapeInterface_unpackCache

// @f4 0x141517240  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hkcdVertex_hkContainerHeapAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x140060630 (twin 0x141517240)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[2];
};


template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkcdVertex_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x1415178b0  Havok/geometry/internal/algorithms/gsk/hkcdGskImpl.inl:31
namespace ns_hkcdGskBase_findClosestTriangleBackup {
extern const unsigned char hkVector4Comparison_maskToFirstIndex_2[];

class hkcdGskBase
{
protected:
    static int findClosestTriangleBackup(const hkVector4f& point, const hkVector4f* vertices,
                                         const hkVector4f& edgeTests, const hkSimdFloat32& tolerance);
};

// src: PC_PDB_2019 0x1415178b0
int hkcdGskBase::findClosestTriangleBackup(const hkVector4f& a0, const hkVector4f* tetra,
                                          const hkVector4f& oldDots, const hkSimdFloat32&)
{
    const hkLong vertexStride = sizeof(hkVector4f);
    int mask = oldDots.greaterEqualZero().getMask();
    unsigned secondBit = 2;
    hkLong thirdOffset = 2 * vertexStride;
    unsigned firstBit = 1;
    unsigned thirdBit = 4;
    hkLong secondOffset = vertexStride;
    hkLong firstOffset = 0;

    for (int pass = 0; pass != 3; ++pass)
    {
        if ((mask & firstBit) && (mask & secondBit))
        {
            const hkVector4f& origin = *hkAddByteOffsetConst(tetra, thirdOffset);
            hkVector4f edge0;
            edge0.setSub(*hkAddByteOffsetConst(tetra, firstOffset), origin);
            hkVector4f edge1;
            edge1.setSub(*hkAddByteOffsetConst(tetra, secondOffset), origin);
            hkVector4f diffA0;
            diffA0.setSub(a0, origin);
            hkVector4f diffT3;
            diffT3.setSub(tetra[3], origin);

            // Compare the projected directions without dividing by either projection.
            const hkSimdFloat32 firstPoint = diffA0.dot<3>(edge0);
            const hkSimdFloat32 secondPoint = diffA0.dot<3>(edge1);
            const hkSimdFloat32 firstOpposite = diffT3.dot<3>(edge0);
            const hkSimdFloat32 secondOpposite = diffT3.dot<3>(edge1);
            hkSimdFloat32 firstProduct;
            firstProduct.setMul(firstPoint, secondOpposite);
            hkSimdFloat32 secondProduct;
            secondProduct.setMul(firstOpposite, secondPoint);
            if (firstProduct.isLess(secondProduct))
                mask &= ~secondBit;
            else
                mask &= ~firstBit;
        }

        secondBit = thirdBit;
        thirdBit = firstBit;
        firstBit = _rotl(firstBit, 1);
        secondOffset = thirdOffset;
        thirdOffset = firstOffset;
        firstOffset += vertexStride;
    }

    if (mask & 7)
        return hkVector4Comparison_maskToFirstIndex_2[mask];
    return -1;
}
}   // namespace ns_hkcdGskBase_findClosestTriangleBackup

// @f4 0x14151a8f0  Havok/geometry/internal/algorithms/gsk/hkcdGsk.cpp:25
static inline void Help_1(__m128& v1019, __m128& v1018, __m128& v1020, __m128& v1021)
{
    v1019 = (__m128)(v1018);
    v1020 = (__m128)(v1018);
    v1021 = _mm_shuffle_ps(v1019, v1018, (int)85);
}

__forceinline void Help_2(__int64& v1005, __int64& v1003, __int64& v1015, __int64& v1002, __int64& v1016, __m128& v1017, __m128& v1001, __m128& v1018, __m128& v1019, __m128& v1020, __m128& v1021, __m128& v1022, __m128& v1023, __m128& v1024, __m128& v1025, float& t5001, float& t5002, __m128& v1014, unsigned int& v1006)
{
    if (v1005 < v1003) {
        v1015 = (__int64)(v1002 + (__int64)16);
        v1016 = (__int64)(v1003 - (__int64)1);
        do {
            v1017 = (__m128)(v1001);
            v1018 = _mm_mul_ps(v1017, *(__m128*)((char*)(v1015)));
            Help_1(v1019, v1018, v1020, v1021);
            v1022 = _mm_shuffle_ps(v1020, v1018, (int)0);
            v1023 = _mm_shuffle_ps(v1018, v1018, (int)170);
            v1024 = _mm_add_ps(v1021, v1022);
            v1025 = _mm_add_ps(v1024, v1023);
            t5001 = _mm_cvtss_f32(v1025);
            t5002 = _mm_cvtss_f32(v1014);
            if (_mm_ucomigt_ss(v1025, v1014)) {
                v1006 = (unsigned int)((unsigned int)(v1005));
                v1014 = (__m128)(v1025);
            }
            v1005 = (unsigned int)((unsigned int)(v1005) + (int)1);
            v1015 = (__int64)(v1015 + (__int64)16);
            v1016 = (__int64)(v1016 - (__int64)1);
        } while (v1016 != (__int64)0);
    }
}

__int64 hkcdGsk_Vector4Shape_getSupportingVertex(__int64 self, __int64 direction, __int64 vertexOut)
{
    __m128 v1001;
    __int64 v1002;
    __int64 v1003;
    __m128 v1004;
    __int64 v1005;
    unsigned int v1006;
    __m128 v1007;
    __m128 v1008;
    __m128 v1009;
    __m128 v1012;
    __m128 v1013;
    __m128 v1014;
    __int64 v1015;
    __int64 v1016;
    __m128 v1017;
    __m128 v1018;
    __m128 v1019;
    __m128 v1020;
    __m128 v1021;
    __m128 v1022;
    __m128 v1023;
    __m128 v1024;
    float t5002;
    __int64 v1026;
    __int64 v1027;
    __m128 v1025;
    {
      float t5001;
      __m128 v1028;
      v1004 = (__m128)(*(__m128*)((char*)((__int64)(direction))));
      v1001 = (__m128)(v1004);
      v1002 = (__int64)(*(__int64*)((char*)((__int64)(self))));
      v1003 = (__int64)(*(int*)((char*)((__int64)(self)) + 8));
      v1005 = (unsigned int)((int)1);
      v1006 = (unsigned int)((unsigned int)0);
      v1007 = _mm_mul_ps(v1004, *(__m128*)((char*)(v1002)));
      v1008 = (__m128)(v1007);
      v1009 = (__m128)(v1007);
      __m128 v1010;
      v1010 = _mm_shuffle_ps(v1008, v1007, (int)85);
      __m128 v1011 = _mm_shuffle_ps(v1009, v1007, (int)0);
      v1012 = _mm_shuffle_ps(v1007, v1007, (int)170);
      v1013 = _mm_add_ps(v1010, v1011);
      v1014 = _mm_add_ps(v1013, v1012);
      Help_2(v1005, v1003, v1015, v1002, v1016, v1017, v1001, v1018, v1019, v1020, v1021, v1022, v1023, v1024, v1025, t5001, t5002, v1014, v1006);
      v1026 = (__int64)((int)(v1006));
      v1027 = (__int64)(v1026 + v1026);
      v1028 = (__m128)(*(__m128*)((char*)(v1002) + (v1027)*8));
      *(__m128*)((char*)((__int64)(vertexOut))) = (__m128)(v1028);
    }
    return (__int64)(v1027);
}

// @f4 0x14151a980  Havok/geometry/internal/algorithms/gsk/hkcdGskImpl.inl:1130
// src: PC_PDB_2019 0x14151a980





class RayCastTarget
{
public:
	void hkcdGskBase_RayCastShapeInterface_getSupportingVertices(void const* shapeA, const hkVector4f& directionA, void const* shapeB,
	                   const hkTransformf& aTb, hkcdVertex* vertexAinAOut, hkcdVertex* vertexBinBOut,
	                   hkVector4f* vertexBinAout) const;
};

void RayCastTarget::hkcdGskBase_RayCastShapeInterface_getSupportingVertices(void const* shapeA, const hkVector4f& directionA, void const* shapeB,
                                  const hkTransformf& aTb, hkcdVertex* vertexAinAOut, hkcdVertex* vertexBinBOut,
                                  hkVector4f* vertexBinAout) const
{
	vertexBinBOut->setZero();
	vertexBinAout->setZero();
	static_cast<const hkcdGsk_Vector4Shape*>(shapeA)->getSupportingVertex(directionA, *vertexAinAOut);
}

// @f4 0x14151b7d0  Havok/geometry/internal/algorithms/closestpoint/hkcdClosestPointSegmentSegment.inl:11
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_2

// Closest points of two segments as fractions t (on A + t*dA) and u (on B + u*dB).
// src: PC_PDB_2019 0x14151b7d0
void hkcdClosestPointSegmentSegment(hkVector4Parameter A, hkVector4Parameter dA, hkVector4Parameter B, hkVector4Parameter dB,
                   hkSimdReal& tOut, hkSimdReal& uOut)
{
	hkVector4 d12; d12.setSub(B,A);
	hkSimdReal R = dA.dot<3>(dB);
	hkSimdReal S1 = dA.dot<3>(d12);
	hkSimdReal S2 = dB.dot<3>(d12);
	const hkSimdReal D1 = dA.lengthSquared<3>();
	const hkSimdReal D2 = dB.lengthSquared<3>();
	const hkSimdReal eps = hkSimdReal::getConstant<HK_QUADREAL_EPS>();

	hkSimdReal denom = D1 * D2 - R * R;
	denom.setMax(denom, eps);

	hkSimdReal invDenom; invDenom.setReciprocal(denom);
	hkSimdReal invD2; invD2.setReciprocal(D2);
	hkSimdReal invD1; invD1.setReciprocal(D1);

	hkSimdReal t;
	{
		t = (S1 * D2 - S2 * R);
		t.setClamped(t, hkSimdReal::getConstant<HK_QUADREAL_0>(), denom);
		t.mul( invDenom );
	}

	t.setSelect(denom.lessEqual(eps), hkSimdReal::getConstant<HK_QUADREAL_1>(), t);

	hkSimdReal u;
	{
		u = t * (invD2*R) - (invD2*S2);
		u.setClampedZeroOne(u);
	}

	{
		t = u * (invD1*R) + (invD1*S1);
		t.setClampedZeroOne(t);
	}

	uOut = u;
	tOut = t;
}
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x14151b9e0  Havok/geometry/internal/algorithms/intersect/hkcdIntersectPointTriangle.inl:21
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: PC_PDB_2019 0x14151b9e0
unsigned int hkcdIntersectPointTriangle(
    const hkVector4f& vP,
    const hkVector4f& vA,
    const hkVector4f& vB,
    const hkVector4f& vC,
    const hkVector4f& vN,
    const hkSimdFloat32& tolerance,
    hkVector4f* __restrict baryOut)
{
    hkVector4f vPA; vPA.setSub(vA, vP);
    hkVector4f vPB; vPB.setSub(vB, vP);
    hkVector4f vPC; vPC.setSub(vC, vP);

    hkVector4f nPAB, nPBC, nPCA;
    hkVector4fUtil::cross_3vs1(vPC, vPA, vPB, vN, nPBC, nPCA, nPAB);

    hkVector4f vDots;
    hkVector4fUtil::dot3_3vs3(nPBC, vPB, nPCA, vPC, nPAB, vPA, vDots);

    if (baryOut)
    {
        hkSimdFloat32 baryInvSum;
        baryInvSum.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(vDots.horizontalAdd<3>());
        baryOut->setMul(vDots, baryInvSum);
    }

    hkVector4f tolVec;
    tolVec.setAll(tolerance);
    return vDots.greater(tolVec).allAreSet<hkVector4ComparisonMask::MASK_XYZ>();
}
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14151bc20  Havok/geometry/internal/algorithms/supportingvertex/hkcdsupportingvertex.inl:320
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdSupportingVertexPoints2 {
// hkcdSupportingVertexPoints2  // src: PC_PDB_2019 0x14151bc20
// Written after the Havok 2014.1.0 SDK headers: Geometry/Internal/Algorithms/SupportingVertex/hkcdSupportingVertex.inl
// Finds, four vertices at a time, the vertex of A furthest along directionA and the vertex of B furthest
// along the inverse-rotated negated direction, then combines the four-subvector winners pairwise.
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// src: PDB 1.10.155 (class hkcdVertex: public base hkVector4f at 0x0, size 0x10; member names and prototypes below); a private stand-in until include/ has the class
class hkcdVertex : public hkVector4f
{
	public:

		const hkcdVertex& operator=( const hkcdVertex& p );

		void assign( const hkVector4f& p ) { m_quad = p.m_quad; }

		int getId() const;
};

// src: PC_PDB_2019 0x14151bc20
void hkcdSupportingVertexPoints2(
	const hkcdVertex* __restrict fvA, int numVerticesA,
	const hkcdVertex* __restrict fvB, int numVerticesB,
	const hkVector4f& directionA, const hkTransformf& aTb,
	hkcdVertex* __restrict vertexAinAOut,
	hkcdVertex* __restrict vertexBinBOut,
	hkVector4f* __restrict vertexBinAOut )
{
	hkVector4f negDir; negDir.setNeg<4>(directionA);
	hkVector4f directionB; directionB._setRotatedInverseDir( aTb.getRotation(), negDir );

	hkMxVectorf<4> bestVertA; bestVertA.moveLoad( fvA );
	hkMxVectorf<4> bestVertB; bestVertB.moveLoad( fvB );

	hkMxSinglef<4> directionAVec; directionAVec.setVector(directionA);
	hkMxSinglef<4> directionBVec; directionBVec.setVector(directionB);

	hkMxRealf<4> bestDotA; bestDotA.setDot<3>( directionAVec, bestVertA );
	hkMxRealf<4> bestDotB; bestDotB.setDot<3>( directionBVec, bestVertB );

	fvA += 4;
	fvB += 4;

	int a = numVerticesA-4;
	int b = numVerticesB-4;

	int maxNum = hkMath::min2( a, b );

	while ( maxNum > 0 )
	{
		hkMxVectorf<4> vertA; vertA.moveLoad(fvA);
		hkMxVectorf<4> vertB; vertB.moveLoad(fvB);

		hkMxRealf<4> dotA; dotA.setDot<3>( directionAVec, vertA );
		hkMxRealf<4> dotB; dotB.setDot<3>( directionBVec, vertB );

		hkMxVectorf<4> broadcastBestDotA; broadcastBestDotA.setBroadcast(bestDotA); // Q14: bestDotA broadcast into the four subvectors, kept for the bytes (2808 B with these locals, 2788 B without the broadcast and mask locals; the PDB lists no such local)
		hkMxVectorf<4> broadcastBestDotB; broadcastBestDotB.setBroadcast(bestDotB); // Q14: bestDotB broadcast into the four subvectors, kept for the bytes (2808 B with these locals, 2788 B without the broadcast and mask locals; the PDB lists no such local)

		hkMxMaskf<4> greaterMaskA; dotA.greater( broadcastBestDotA, greaterMaskA ); // Q14: the lanes of dotA greater than the broadcast best dot, kept for the bytes (2808 B with these locals, 2788 B without the broadcast and mask locals; the PDB lists no such local)
		hkMxMaskf<4> greaterMaskB; dotB.greater( broadcastBestDotB, greaterMaskB ); // Q14: the lanes of dotB greater than the broadcast best dot, kept for the bytes (2808 B with these locals, 2788 B without the broadcast and mask locals; the PDB lists no such local)

		bestDotA.setSelect( greaterMaskA, dotA, bestDotA );
		bestVertA.setSelect( greaterMaskA, vertA, bestVertA );
		bestDotB.setSelect( greaterMaskB, dotB, bestDotB );
		bestVertB.setSelect( greaterMaskB, vertB, bestVertB );

		fvA += 4;
		fvB += 4;
		a -= 4;
		b -= 4;
		maxNum -= 4;
	}

	while( a > 0 )
	{
		hkMxVectorf<4> vertA; vertA.moveLoad(fvA);
		hkMxRealf<4> dotA; dotA.setDot<3>( directionAVec, vertA );
		hkMxVectorf<4> broadcastBestDotA; broadcastBestDotA.setBroadcast(bestDotA); // Q14: bestDotA broadcast into the four subvectors, kept for the bytes (2808 B with these locals, 2788 B without the broadcast and mask locals; the PDB lists no such local)
		hkMxMaskf<4> greaterMaskA; dotA.greater( broadcastBestDotA, greaterMaskA ); // Q14: the lanes of dotA greater than the broadcast best dot, kept for the bytes (2808 B with these locals, 2788 B without the broadcast and mask locals; the PDB lists no such local)

		bestDotA.setSelect( greaterMaskA, dotA, bestDotA );
		bestVertA.setSelect( greaterMaskA, vertA, bestVertA );

		fvA += 4;
		a -= 4;
	}

	while( b > 0 )
	{
		hkMxVectorf<4> vertB; vertB.moveLoad(fvB);
		hkMxRealf<4> dotB; dotB.setDot<3>( directionBVec, vertB );
		hkMxVectorf<4> broadcastBestDotB; broadcastBestDotB.setBroadcast(bestDotB); // Q14: bestDotB broadcast into the four subvectors, kept for the bytes (2808 B with these locals, 2788 B without the broadcast and mask locals; the PDB lists no such local)
		hkMxMaskf<4> greaterMaskB; dotB.greater( broadcastBestDotB, greaterMaskB ); // Q14: the lanes of dotB greater than the broadcast best dot, kept for the bytes (2808 B with these locals, 2788 B without the broadcast and mask locals; the PDB lists no such local)
		bestDotB.setSelect( greaterMaskB, dotB, bestDotB );
		bestVertB.setSelect( greaterMaskB, vertB, bestVertB );

		fvB += 4;
		b -= 4;
	}

	hkVector4f bestA;
	{
		hkVector4fComparison cmp1gt0 = bestDotA.getReal<1>().greater( bestDotA.getReal<0>() );
		hkVector4fComparison cmp3gt2 = bestDotA.getReal<3>().greater( bestDotA.getReal<2>() );

		hkSimdFloat32 bestDotA01; bestDotA01.setSelect( cmp1gt0, bestDotA.getReal<1>(), bestDotA.getReal<0>() );
		hkVector4f bestVertA01; bestVertA01.setSelect( cmp1gt0, bestVertA.getVector<1>(), bestVertA.getVector<0>() );
		hkSimdFloat32 bestDotA23; bestDotA23.setSelect( cmp3gt2, bestDotA.getReal<3>(), bestDotA.getReal<2>() );
		hkVector4f bestVertA23; bestVertA23.setSelect( cmp3gt2, bestVertA.getVector<3>(), bestVertA.getVector<2>() );

		hkVector4fComparison a01GTa23 = bestDotA01.greater(bestDotA23);
		bestA.setSelect( a01GTa23, bestVertA01, bestVertA23 );
	}
	hkVector4f bestB;
	{
		hkVector4fComparison cmp1gt0 = bestDotB.getReal<1>().greater( bestDotB.getReal<0>() );
		hkVector4fComparison cmp3gt2 = bestDotB.getReal<3>().greater( bestDotB.getReal<2>() );

		hkSimdFloat32 bestDotB01; bestDotB01.setSelect( cmp1gt0, bestDotB.getReal<1>(), bestDotB.getReal<0>() );
		hkVector4f bestVertB01; bestVertB01.setSelect( cmp1gt0, bestVertB.getVector<1>(), bestVertB.getVector<0>() );
		hkSimdFloat32 bestDotB23; bestDotB23.setSelect( cmp3gt2, bestDotB.getReal<3>(), bestDotB.getReal<2>() );
		hkVector4f bestVertB23; bestVertB23.setSelect( cmp3gt2, bestVertB.getVector<3>(), bestVertB.getVector<2>() );

		hkVector4fComparison b01GTb23 = bestDotB01.greater(bestDotB23);
		bestB.setSelect( b01GTb23, bestVertB01, bestVertB23 );
	}

	vertexBinAOut->_setTransformedPos(aTb, bestB);
	vertexAinAOut->assign( bestA );
	vertexBinBOut->assign( bestB );
}
}   // namespace ns_hkcdSupportingVertexPoints2
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14151c870  Havok/geometry/internal/algorithms/gsk/hkcdgskdata.inl:33
void hkcdGsk_Cache_pack(uint8_t *self,int dimA,uint8_t dimB,uint8_t status,int64_t verticesOfAinA, int64_t verticesOfBinA)
{
  self[dimA - 2U & 3] = *(uint8_t *)(verticesOfBinA + 0x2c);
  *self = *(uint8_t *)(verticesOfAinA + 0xc);
  self[1] = *(uint8_t *)(verticesOfAinA + 0x1c);
  self[2] = *(uint8_t *)(verticesOfAinA + 0x2c);
  self[dimA] = *(uint8_t *)(verticesOfBinA + 0xc);
  self[(int64_t)dimA + 1] = *(uint8_t *)(verticesOfBinA + 0x1c);
  self[4] = ((((char)dimA << 4) | status) << 2) | dimB;
  return;
}
