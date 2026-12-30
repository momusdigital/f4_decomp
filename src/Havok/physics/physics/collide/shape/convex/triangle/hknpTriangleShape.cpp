// Functions of Havok/physics/physics/collide/shape/convex/triangle/hknpTriangleShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"
#include "shared/hkDiagonalizedMassProperties.h"

// @f4 0x14151e670  Havok/physics/physics/collide/shape/convex/triangle/hknpTriangleShape.cpp:73
namespace ns_hknpTriangleShape_createEmptyTriangleShape {
// src: PC_PDB_2019 0x14151e670

extern "C" DWORD hkMemoryRouter_s_memoryRouter;


typedef struct {
    char pad[0x58];
    hkMemoryAllocator* m_heap;
} hkMemoryRouter;

typedef struct {
    char pad[0x10];
    __m128 m_triangleShapePrototype[15];
} hknpGlobals;

extern "C" hknpGlobals* hkSingleton_hknpGlobals_s_instance;

class hknpTriangleShape {
public:
    char pad[0x14];
    float m_radius;

    static hknpTriangleShape* createEmptyTriangleShape(float radius);
};

hknpTriangleShape* hknpTriangleShape::createEmptyTriangleShape(float radius) {
    hkMemoryRouter* router = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    hknpTriangleShape* shape = (hknpTriangleShape*)router->m_heap->blockAlloc(0xf0);

    const __m128* src = hkSingleton_hknpGlobals_s_instance->m_triangleShapePrototype;
    int i = 15;
    __m128* dst = (__m128*)shape;
    for (; i > 0; --i) {
        *dst++ = *src++;
    }

    shape->m_radius = radius;
    return shape;
}
}   // namespace ns_hknpTriangleShape_createEmptyTriangleShape

// @f4 0x14151e6e0  Havok/physics/physics/collide/shape/convex/triangle/hknpTriangleShape.cpp:30
namespace ns_hknpTriangleShape_ctor_hkFinishLoadedObjectFlag {

class hknpShape
{
public:
    virtual ~hknpShape();
    uint16_t m_memSizeAndFlags;     // 0x08
    int16_t m_referenceCount;       // 0x0a
    char pad0c[4];
    uint16_t m_flags;               // 0x10
    char pad12[0x40 - 0x12];
};

class hknpConvexShape : public hknpShape
{
public:
    virtual ~hknpConvexShape();
};

class hknpConvexPolytopeShape : public hknpConvexShape
{
public:
    hknpConvexPolytopeShape(hkFinishLoadedObjectFlag flag) throw();
    virtual ~hknpConvexPolytopeShape();

    int m_planes;       // 0x40
    int m_faces;        // 0x44
    int m_indices;      // 0x48
};

class hknpTriangleShape : public hknpConvexPolytopeShape
{
public:
    hknpTriangleShape(hkFinishLoadedObjectFlag flag) throw();
    virtual ~hknpTriangleShape();
};

// src: PC_PDB_2019 0x14151e6e0
hknpTriangleShape::hknpTriangleShape(hkFinishLoadedObjectFlag flag) throw()
    : hknpConvexPolytopeShape(flag)
{
    if (flag.m_finishing)
        m_flags |= 0x9c3;
}
}   // namespace ns_hknpTriangleShape_ctor_hkFinishLoadedObjectFlag

// @f4 0x14151e860  Havok/physics/physics/collide/shape/convex/triangle/hknpTriangleShape.cpp:103
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hknpTriangleShape_setVertices_2 {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#undef hkSse_floatHalf
#undef hkSse_floatThree

template <class T>
struct hkRelArray
{
    hkUint16 m_size;
    hkUint16 m_offset;

    __forceinline T* begin()
    {
        return reinterpret_cast<T*>(reinterpret_cast<char*>(this) + m_offset);
    }
};

class hknpShape : public hkReferencedObject
{
    char m_shapeData[0x20];
};

class hknpConvexShape : public hknpShape
{
protected:
    hkRelArray<hkVector4f> m_vertices;
};

class hknpConvexPolytopeShape : public hknpConvexShape
{
    char m_vertexArrayPadding[8];

protected:
    hkRelArray<hkVector4f> m_planes;
};

class hknpTriangleShape : public hknpConvexPolytopeShape
{
public:
    void setVertices(const hkVector4f& a, const hkVector4f& b, const hkVector4f& c, const hkVector4f& d);
};

// src: PC_PDB_2019 0x14151e860
void hknpTriangleShape::setVertices(const hkVector4f& a, const hkVector4f& b, const hkVector4f& c,
                                  const hkVector4f& d)
{
    hkVector4f* vertices = m_vertices.begin();
    hkVector4f* planes = m_planes.begin();

    hkVector4f ac = c;
    hkVector4f ab = b;
    hkVector4f plane;
    ab.sub(a);
    ac.sub(a);
    plane.setCross(ab, ac);
    const hkSimdFloat32 inverseLength = plane.lengthInverse<3>();
    plane.setPlaneConstant(a);
    plane.mul(inverseLength);

    vertices[0] = a;
    vertices[1] = b;
    vertices[2] = c;
    vertices[3] = d;
    vertices[0].setInt24W(0);
    vertices[1].setInt24W(1);
    vertices[2].setInt24W(2);
    vertices[3].setInt24W(3);

    planes[0] = plane;
    planes[2] = plane;
    planes[3] = plane;
    planes[1].setNeg<4>(plane);
}
}   // namespace ns_hknpTriangleShape_setVertices_2
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x14151e9b0  Havok/physics/physics/collide/shape/convex/triangle/hknpTriangleShape.cpp:86
struct Obj
{
    int hknpTriangleShape_calcSize();
};

int Obj::hknpTriangleShape_calcSize()
{
    return 0xf0;
}

// @f4 0x14151e9c0  Havok/physics/physics/collide/shape/convex/triangle/hknpTriangleShape.cpp:53
namespace ns_hknpTriangleShape_buildMassProperties {
class hknpShape:public hkReferencedObject {
public:
 struct MassConfig { unsigned int m_quality; float m_inertiaFactor,m_massOrNegativeDensity; };
 unsigned int m_flags; float m_convexRadius; unsigned __int64 field18,field20,field28;
 virtual void buildMassProperties(const MassConfig&,hkDiagonalizedMassProperties&) const;
};
struct TriangleVertexBlock { hkVector4f vertex0,vertex1,vertex2; float vertex3x,vertex3y,vertex3z; unsigned short kind,flags; };
struct RelativeVertices { unsigned short size,offset; const TriangleVertexBlock* get() const {return reinterpret_cast<const TriangleVertexBlock*>(reinterpret_cast<const char*>(this)+offset);} };
class hknpConvexPolytopeShape:public hknpShape { public: RelativeVertices vertices; };
class hknpTriangleShape:public hknpConvexPolytopeShape { public: virtual void buildMassProperties(const MassConfig&,hkDiagonalizedMassProperties&) const; };
class hknpShapeUtil { public:
 static hkResult buildQuadMassProperties(const hknpShape::MassConfig&,const hkVector4f*,float,hkDiagonalizedMassProperties&);
 static hkResult buildTriangleMassProperties(const hknpShape::MassConfig&,const hkVector4f*,float,hkDiagonalizedMassProperties&);
};
// src: PC_PDB_2019 0x14151e9c0
void hknpTriangleShape::buildMassProperties(const MassConfig& massConfig,hkDiagonalizedMassProperties& massPropertiesOut) const {
 unsigned int offset=vertices.offset; const TriangleVertexBlock* data=reinterpret_cast<const TriangleVertexBlock*>(reinterpret_cast<const char*>(&vertices)+offset);
 hkResult result;
 if(data->kind==3) result=hknpShapeUtil::buildQuadMassProperties(massConfig,reinterpret_cast<const hkVector4f*>(data),m_convexRadius,massPropertiesOut);
 else result=hknpShapeUtil::buildTriangleMassProperties(massConfig,reinterpret_cast<const hkVector4f*>(data),m_convexRadius,massPropertiesOut);
 if(result==HK_FAILURE) hknpShape::buildMassProperties(massConfig,massPropertiesOut);
}
}   // namespace ns_hknpTriangleShape_buildMassProperties

// @f4 0x14151ea40  Havok/physics/physics/collide/shape/convex/triangle/hknpTriangleShape.cpp:20
namespace ns_hknpInplaceTriangleShape_ctor_float {
// src: PC_PDB_2019 0x14151ea40

struct __declspec(align(16)) Element
{
    float m_values[4];
};

struct Source
{
    Element header;
    Element items[15];
};

struct hknpInplaceTriangleShape
{
    Element elements[15];
};

extern Source* hkSingleton_hknpGlobals_s_instance;

hknpInplaceTriangleShape* hknpInplaceTriangleShape_ctor(hknpInplaceTriangleShape* object, float radius)
{
    __m128* source = (__m128*)hkSingleton_hknpGlobals_s_instance->items;
    int count = 15;
    __m128* destination = (__m128*)object->elements;
    for (; count > 0; --count)
        *destination++ = *source++;

    object->elements[1].m_values[1] = radius;
    return object;
}
}   // namespace ns_hknpInplaceTriangleShape_ctor_float

// @f4 0x14151ea90  Havok/physics/physics/collide/shape/convex/triangle/hknpTriangleShape.cpp:39
namespace ns_hknpInplaceTriangleShape_ctor_bool {
class hknpShape : public hkReferencedObject
{
public:
    hknpShape()
    {
        m_userData = 0;
        m_flagsAndType = 0x1000103;
        m_properties = 0;
        m_convexRadius = 0.01f;
    }
    unsigned int m_flagsAndType;   // 0x10
    float m_convexRadius;          // 0x14
    unsigned long long m_properties;   // 0x18
    unsigned long long m_userData;     // 0x20
};

template <class T>
struct hkRelArray
{
    T* begin() { return reinterpret_cast<T*>(reinterpret_cast<char*>(this) + m_offset); }
    unsigned short m_size;
    unsigned short m_offset;
};

struct hknpConvexPolytopeShapeFace
{
    unsigned short m_firstIndex;
    unsigned char m_numIndices;
    unsigned char m_minHalfAngle;
};

class hknpConvexShape : public hknpShape
{
public:
    hknpConvexShape()
    {
        m_vertices.m_size = 4;
        m_vertices.m_offset = 0x20;
    }
    unsigned char pad28[0x30 - 0x28];
    hkRelArray<float> m_vertices;   // 0x30
    unsigned char pad34[0x40 - 0x34];
};

class hknpConvexPolytopeShape : public hknpConvexShape
{
public:
    hknpConvexPolytopeShape()
    {
        m_planes.m_size = 4;
        m_planes.m_offset = 0x50;
        m_faces.m_offset = 0x8c;
        m_faces.m_size = 4;
        m_indices.m_offset = 0x98;
        m_indices.m_size = 8;
    }
    hkRelArray<float> m_planes;   // 0x40
    hkRelArray<hknpConvexPolytopeShapeFace> m_faces;    // 0x44
    hkRelArray<unsigned char> m_indices;  // 0x48
};

class hknpTriangleShape : public hknpConvexPolytopeShape
{
public:
    hknpTriangleShape();
    virtual ~hknpTriangleShape() {}
};

__forceinline hknpTriangleShape::hknpTriangleShape()
{
    *reinterpret_cast<unsigned short*>(&m_flagsAndType) = 0x9c3;
    hknpConvexPolytopeShapeFace* pFaces = m_faces.begin();
    pFaces[0].m_firstIndex = 0;
    pFaces[0].m_numIndices = 4;
    pFaces[0].m_minHalfAngle = 0x7f;
    pFaces[1].m_firstIndex = 4;
    pFaces[1].m_numIndices = 4;
    pFaces[1].m_minHalfAngle = 0x7f;
    pFaces[2].m_firstIndex = 0;
    pFaces[2].m_numIndices = 4;
    pFaces[2].m_minHalfAngle = 0x7f;
    pFaces[3].m_firstIndex = 0;
    pFaces[3].m_numIndices = 4;
    pFaces[3].m_minHalfAngle = 0x7f;
    unsigned char* pIndices = m_indices.begin();
    pIndices[0] = 0; pIndices[1] = 1; pIndices[2] = 2; pIndices[3] = 3;
    pIndices[4] = 2; pIndices[5] = 1; pIndices[6] = 0; pIndices[7] = 3;
}

class hknpInplaceTriangleShape
{
public:
    hknpInplaceTriangleShape(bool dummy);
    unsigned char m_buffer[240];
};

// src: PC_PDB_2019 0x14151ea90
hknpInplaceTriangleShape::hknpInplaceTriangleShape(bool dummy)
{
    hknpTriangleShape* pShape = new (m_buffer) hknpTriangleShape();
    long* pFlags = reinterpret_cast<long*>(reinterpret_cast<unsigned char*>(pShape) + 8);
    long lOld;
    do
    {
        lOld = *pFlags;
    } while (_InterlockedCompareExchange(pFlags, (unsigned short)lOld | 0xf00000, lOld) != lOld);
}
}   // namespace ns_hknpInplaceTriangleShape_ctor_bool

// @f4 0x14151eb70  Havok/common/base/types/hkBaseTypes.h:967
namespace ns_hkResult_ctor {
// src: PC_PDB_2019 0x14151eb70  hkResult::hkResult
struct hkResult
{
    hkResult();
};

hkResult::hkResult()
{
}
}   // namespace ns_hkResult_ctor

// @f4 0x14151eb80  Havok/physics/physics/collide/shape/convex/triangle/hknpTriangleShape.inl:21
namespace ns_hknpTriangleShape_ctor_float {

template <typename T>
class hkRelArray
{
public:
    __forceinline hkRelArray() {}

    __forceinline void setOffset(int offset) { m_offset = static_cast<uint16_t>(offset); }
    __forceinline void setSize(int size) { m_size = static_cast<uint16_t>(size); }

    __forceinline T* begin()
    {
        return reinterpret_cast<T*>(reinterpret_cast<hkUlong>(this) + static_cast<hkLong>(m_offset));
    }

    uint16_t m_size;
    uint16_t m_offset;
};

struct hknpShapeProperties;

class hknpShape : public hkReferencedObject
{
public:
    enum FlagsEnum
    {
        IS_CONVEX_SHAPE = 1 << 0,
        IS_CONVEX_POLYTOPE_SHAPE = 1 << 1,
        SUPPORTS_COLLISIONS_WITH_INTERIOR_TRIANGLES = 1 << 6,
        USE_NORMAL_TO_FIND_SUPPORT_PLANE = 1 << 7,
        USE_SMALL_FACE_INDICES = 1 << 8,
        IS_TRIANGLE_OR_QUAD_SHAPE = 1 << 11
    };

    __forceinline hknpShape(uint16_t flags, uint8_t dispatchType, float convexRadius)
        : m_flags(flags)
        , m_numShapeKeyBits(0)
        , m_dispatchType(dispatchType)
        , m_convexRadius(convexRadius)
        , m_properties(0)
    {
        m_userData = 0;
    }

    uint16_t m_flags;
    uint8_t m_numShapeKeyBits;
    uint8_t m_dispatchType;
    float m_convexRadius;
    uint64_t m_userData;
    hknpShapeProperties* m_properties;
    uint64_t m_unk28;
};

class hknpConvexShape : public hknpShape
{
public:
    __forceinline hknpConvexShape(int numVertices, int baseSize, float radius)
        : hknpShape(IS_CONVEX_SHAPE, 1, radius)
    {
        int verticesOffset = (baseSize + 15) & ~15;
        m_vertices.setOffset(verticesOffset - static_cast<int>(offsetof(hknpConvexShape, m_vertices)));
        m_vertices.setSize(numVertices);
    }

    hkRelArray<hkVector4f> m_vertices;
    uint32_t m_unk34;
    uint32_t m_unk38;
    uint32_t m_unk3c;
};

class hknpConvexPolytopeShape : public hknpConvexShape
{
public:
    struct Face
    {
        uint16_t m_firstIndex;
        uint8_t m_numIndices;
        uint8_t m_minHalfAngle;
    };

    __forceinline hknpConvexPolytopeShape(int numVertices, int numFaces, int numIndices, int baseSize, float radius)
        : hknpConvexShape(numVertices, baseSize, radius)
    {
        m_flags |= IS_CONVEX_POLYTOPE_SHAPE;
        if (numFaces < 256)
        {
            m_flags |= USE_SMALL_FACE_INDICES;
        }
        int numPlanes = (numFaces + 3) & ~3;
        int verticesOffset = (baseSize + 15) & ~15;
        int planesOffset = (verticesOffset + numVertices * 16 + 15) & ~15;
        int facesOffset = (planesOffset + numPlanes * 16 + 15) & ~15;
        int indicesOffset = (facesOffset + numFaces * 4 + 15) & ~15;

        m_planes.setOffset(planesOffset - static_cast<int>(offsetof(hknpConvexPolytopeShape, m_planes)));
        m_planes.setSize(numPlanes);
        m_faces.setOffset(facesOffset - static_cast<int>(offsetof(hknpConvexPolytopeShape, m_faces)));
        m_faces.setSize(numFaces);
        m_indices.setOffset(indicesOffset - static_cast<int>(offsetof(hknpConvexPolytopeShape, m_indices)));
        m_indices.setSize(numIndices);
    }

    hkRelArray<hkVector4f> m_planes;
    hkRelArray<Face> m_faces;
    hkRelArray<uint8_t> m_indices;
    uint32_t m_unk4c;
};

class hknpTriangleShape : public hknpConvexPolytopeShape
{
protected:
    hknpTriangleShape(float radius);
};

// src: PC_PDB_2019 0x14151eb80
hknpTriangleShape::hknpTriangleShape(float radius)
    : hknpConvexPolytopeShape(4, 4, 8, sizeof(hknpTriangleShape), radius)
{
    m_flags |= SUPPORTS_COLLISIONS_WITH_INTERIOR_TRIANGLES | USE_NORMAL_TO_FIND_SUPPORT_PLANE | IS_TRIANGLE_OR_QUAD_SHAPE;

    // Q14: __restrict (HK_RESTRICT) allows the scheduler to interleave index stores with the face stores.
    Face* __restrict faces = m_faces.begin();
    for (int i = 0; i < 4; ++i)
    {
        faces[i].m_firstIndex = 0;
        faces[i].m_numIndices = 4;
        faces[i].m_minHalfAngle = 0x7f;
    }
    faces[1].m_firstIndex = 4;

    uint8_t* indices = m_indices.begin();
    indices[0] = 0;
    indices[1] = 1;
    indices[2] = 2;
    indices[3] = 3;
    indices[4] = 2;
    indices[5] = 1;
    indices[6] = 0;
    indices[7] = 3;
}
}   // namespace ns_hknpTriangleShape_ctor_float

// @f4 0x14151ec30
void hknpShape_dtor();

void hknpTriangleShape_dtor(void)
{
    hknpShape_dtor();
    return;
}

// @f4 0x14151ec40  Havok/physics/physics/collide/shape/convex/triangle/hknpTriangleShape.h:55
// src: PC_PDB_2019 0x14151ec40  hknpTriangleShape::operator new
void* hknpTriangleShape_operator_new(unsigned __int64 size, void* p)
{
    return p;
}

// @f4 0x14151ec50  Havok/physics/physics/collide/shape/convex/triangle/hknpTriangleShape.h:55
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hknpTriangleShape_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x14151eca0
namespace ns_hknpTriangleShape_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpShape_dtor(void* self);

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hknpShape_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x50 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hknpTriangleShape_scalar_deleting_dtor

// @f4 0x14151ed40  Havok/physics/physics/collide/shape/convex/triangle/hknpTriangleShape.h:90
// Fixed result: always reports four.
int hknpTriangleShape_getType()
{
    return 4;
}
