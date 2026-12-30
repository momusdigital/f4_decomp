// Functions of Havok/common/visualize/serialize/hkDisplaySerializeOStream in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include "hkPlanarPrelude.h"
#include <new>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "havok_base.h"
#include "types/hkGeometry.h"

// @f4 0x141a90cf0  Havok/common/visualize/serialize/hkDisplaySerializeOStream.cpp:39
// src: PC_PDB_2019 0x141a90cf0

extern "C" { extern unsigned char hkDisplaySerializeOStream_vftable; }

class hkOArchive : public hkReferencedObject
{
public:
    hkOArchive(hkStreamWriter* writer, hkBool byteswap = false);
    hkStreamWriter* m_writer;
    hkBool m_byteSwap;
};

class hkBufferedStreamWriter : public hkStreamWriter
{
public:
    hkBufferedStreamWriter(hkStreamWriter* stream, int bufSize);
    virtual hkBool isOk() const;
    virtual int write(const void* buf, int nbytes);
};

// Writer interface view: isOk is the tenth virtual function in the game's stream-writer layout.
class LocalWriter : public hkReferencedObject
{
public:
    virtual void v04() {}
    virtual void v05() {}
    virtual void v06() {}
    virtual void v07() {}
    virtual void v08() {}
    virtual void v09() {}
    virtual hkBool isOk() const;
};

class hkDisplaySerializeOStream : public hkOArchive
{
public:
    hkDisplaySerializeOStream(hkStreamWriter* writer) throw();
};

hkDisplaySerializeOStream::hkDisplaySerializeOStream(hkStreamWriter* writer) throw()
  : hkOArchive(0)
{
    *(void**)this = &hkDisplaySerializeOStream_vftable;
    if (((LocalWriter*)writer)->isOk())
    {
        writer->addReference();
        hkStreamWriter* prev = m_writer;
        if (prev) prev->removeReference();
    }
    else
    {
        void* mem = hkMemoryRouter::getInstance().heap().blockAlloc(0x30);
        hkStreamWriter* wrapped = mem ? new (mem) hkBufferedStreamWriter(writer, 0x2000) : 0;
        writer = wrapped;
        hkStreamWriter* prev = m_writer;
        if (prev && prev != writer) prev->removeReference();
    }
    m_writer = writer;
}

// @f4 0x141a90e20  Havok/common/visualize/serialize/hkDisplaySerializeOStream.cpp:52
namespace ns_hkDisplaySerializeOStream_ctor_hkArray {
struct hkDisplaySerializeOStream;

struct hkDisplaySerializeOStream
{
    void* m0; // +0x0
};

extern unsigned char hkDisplaySerializeOStream_vftable[];
void hkOArchive_ctor_hkArray(void*, void*, int);

void* hkDisplaySerializeOStream_ctor_hkArray(hkDisplaySerializeOStream* apArg1, void* buf)
{
    hkOArchive_ctor_hkArray(apArg1, buf, 0);
    apArg1->m0 = hkDisplaySerializeOStream_vftable;
    return apArg1;
}
}   // namespace ns_hkDisplaySerializeOStream_ctor_hkArray

// @f4 0x141a90e50  Havok/common/visualize/serialize/hkDisplaySerializeOStream.cpp:56
void hkOArchive_writeArrayFloat32(void*, void*, int);

void hkDisplaySerializeOStream_writeQuadVector4(void* apArg1, void* apArg2)
{
    hkOArchive_writeArrayFloat32(apArg1, apArg2, 3);
}

// @f4 0x141a90e70  Havok/common/visualize/serialize/hkDisplaySerializeOStream.cpp:61
namespace ns_hkDisplaySerializeOStream_writeTransform {
class hkMatrix3f;
class hkRotationf;
class hkQuaternionf;
class hkVector4f;
class hkTransformf;

class hkVector4f {
public:
    __m128 m_quad;
};

class hkMatrix3f {
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

class hkRotationf : public hkMatrix3f {
public:
    void renormalize();
};

class hkQuaternionf {
public:
    hkVector4f m_vec;
    void set(hkRotationf const& r);
};

class hkTransformf {
public:
    hkRotationf m_rotation;
    hkVector4f m_translation;
};

extern "C" void hkOArchive_writeArrayFloat32(void* archive, const void* data, int numElements);

class hkOArchive {};

class hkDisplaySerializeOStream : public hkOArchive {
public:
    // src: PC_PDB_2019 0x141a90e70
    void writeTransform(hkTransformf const& t);
};

void hkDisplaySerializeOStream::writeTransform(hkTransformf const& t)
{
    hkVector4f position = t.m_translation;
    hkRotationf rotation = t.m_rotation;
    rotation.renormalize();
    hkQuaternionf orientation;
    orientation.set(rotation);
    hkOArchive_writeArrayFloat32(this, &position, 3);
    hkOArchive_writeArrayFloat32(this, &orientation, 4);
}
}   // namespace ns_hkDisplaySerializeOStream_writeTransform

// @f4 0x141a90ef0  Havok/common/visualize/serialize/hkDisplaySerializeOStream.cpp:81
namespace ns_hkDisplaySerializeOStream_writeTriangle {
struct Triangle;

struct Triangle
{
    int m_a; // +0x0
    int m_b; // +0x4
    int m_c; // +0x8
};

void hkOArchive_write32(void*, int);

void hkDisplaySerializeOStream_writeTriangle(hkDisplaySerializeOStream* apArg1, Triangle* ti)
{
    hkOArchive_write32(apArg1, ti->m_a);
    hkOArchive_write32(apArg1, ti->m_b);
    hkOArchive_write32(apArg1, ti->m_c);
}
}   // namespace ns_hkDisplaySerializeOStream_writeTriangle

// @f4 0x141a90f30  Havok/common/visualize/serialize/hkDisplaySerializeOStream.cpp:101
namespace ns_hkDisplaySerializeOStream_writeGeometry {
struct Triangle {
    uint64_t unk00;
    uint64_t unk08;
};

struct hkGeometry {
    uint8_t unk00[0x10];
    uint8_t unk10[0x10];
    Triangle* m_triangles_m_data;
    int m_triangles_m_size;
};

void hkDisplaySerializeOStream_writeVectorArray(void* dest, void* source);
void hkOArchive_write32(void* dest, uint32_t count);
void hkDisplaySerializeOStream_writeTriangle(void* dest, Triangle* element);

void hkDisplaySerializeOStream_writeGeometry(hkDisplaySerializeOStream* dest, hkGeometry* g)
{
    hkDisplaySerializeOStream_writeVectorArray(dest, &g->unk10);
    int count = g->m_triangles_m_size;
    hkOArchive_write32(dest, count);
    for (int i = 0; i < count; i++)
        hkDisplaySerializeOStream_writeTriangle(dest, &g->m_triangles_m_data[i]);
}
}   // namespace ns_hkDisplaySerializeOStream_writeGeometry

// @f4 0x141a90fb0  Havok/common/visualize/serialize/hkDisplaySerializeOStream.cpp:88
namespace ns_hkDisplaySerializeOStream_writeVectorArray {


class hkDisplaySerializeOStream
{
public:
	void hkOArchive_write32(int i);
	void writeQuadVector4(const hkVector4f& v);
	void writeVectorArray(const hkArrayBase<hkVector4f>& v);
};

// src: PC_PDB_2019 0x141a90fb0
void hkDisplaySerializeOStream::writeVectorArray(const hkArrayBase<hkVector4f>& v)
{
	const int size = v.getSize();
	hkOArchive_write32(size);
	for (int i = 0; i < size; ++i)
		writeQuadVector4(v[i]);
}
}   // namespace ns_hkDisplaySerializeOStream_writeVectorArray

// @f4 0x141a91020  Havok/common/visualize/serialize/hkDisplaySerializeOStream.cpp:132
namespace ns_hkDisplaySerializeOStream_writeDisplayGeometry {
class hkOArchive {
public:
    hkUint8 m_pad[0x20];
    void write8u(hkUint8 u);
    int writeRaw(const void* buf, int nbytes);
};

extern "C" void hkOArchive_writeFloat32(hkOArchive* ar, float f);
extern "C" void hkOArchive_write32(hkOArchive* ar, int v);


class hkDisplayGeometry : public hkReferencedObject {
public:
    hkGeometry* m_geometry;   // +0x10
    hkUint8 m_pad0[8];
    hkTransformf m_transform; // +0x20
    int m_type;               // +0x60
    hkUint8 m_pad1[0x0c];
};

class hkDisplaySphere : public hkDisplayGeometry {
public:
    hkVector4f m_sphere;      // +0x70
    int m_xRes;               // +0x80
};

class hkDisplayCapsule : public hkDisplayGeometry {
public:
    hkVector4f m_top;         // +0x70
    hkVector4f m_bottom;      // +0x80
    float m_radius;           // +0x90
    int m_numSides;           // +0x94
    int m_numHeightSegments;  // +0x98
};

class hkDisplayTaperedCapsule : public hkDisplayGeometry {
public:
    hkVector4f m_top;         // +0x70
    hkVector4f m_bottom;      // +0x80
    float m_bottomRadius;     // +0x90
    float m_topRadius;        // +0x94
    int m_numSides;           // +0x98
    int m_numHeightSegments;  // +0x9c
};

class hkDisplayBox : public hkDisplayGeometry {
public:
    hkVector4f m_halfExtents; // +0x70
};

class hkDisplayAABB : public hkDisplayGeometry {
public:
    const hkVector4f& getMinExtent();
    const hkVector4f& getMaxExtent();
};

class hkDisplayCone : public hkDisplayGeometry {
public:
    hkVector4f getPosition();
    hkVector4f getAxis();
    int getNumSegments();
};

extern "C" float hkDisplayCone_getAngle(hkDisplayCone* c);
extern "C" float hkDisplayCone_getHeight(hkDisplayCone* c);

class hkDisplaySemiCircle : public hkDisplayGeometry {
public:
    hkVector4f getNormal();
    float getThetaMax();
    int getNumSegments();
};

extern "C" hkVector4f* hkDisplaySemiCircle_getCenter(hkDisplaySemiCircle* sc, hkVector4f* out);
extern "C" hkVector4f* hkDisplaySemiCircle_getPerp(hkDisplaySemiCircle* sc, hkVector4f* out);
extern "C" float hkDisplaySemiCircle_getRadius(hkDisplaySemiCircle* sc);
extern "C" float hkDisplaySemiCircle_getThetaMin(hkDisplaySemiCircle* sc);

class hkDisplayPlane : public hkDisplayGeometry {
public:
    hkVector4f& getCenter();
};

extern "C" const hkVector4f* hkDisplayPlane_getNormal(hkDisplayPlane* p);
extern "C" const hkVector4f* hkDisplayPlane_getPerpToNormal(hkDisplayPlane* p);
extern "C" const float* hkDisplayPlane_getExtents(hkDisplayPlane* p);

class hkDisplayMesh : public hkDisplayGeometry {
public:
    int getSeriaizedMeshDataSize() const;
    const char* getSeriaizedMeshData() const;
    void freeSerializedMeshData();
};

class hkDisplayWireframe : public hkDisplayGeometry {
public:
    hkArray<hkVector4f> m_lines; // +0x70
};

class hkDisplaySerializeOStream : public hkOArchive {
public:
    void writeTransform(const hkTransformf& t);
    void writeGeometry(const hkGeometry& g);
    void writeQuadVector4(const hkVector4f& v);
    void writeVectorArray(const hkArrayBase<hkVector4f>& a);

    void writeDisplayGeometry(hkDisplayGeometry* dg);
};

void hkDisplaySerializeOStream::writeDisplayGeometry(hkDisplayGeometry* dg) {
    int type = dg->m_type;
    write8u((hkUint8)type);
    hkVector4f tmp1, tmp3;
    switch (type) {
    case 6:
        writeTransform(dg->m_transform);
        writeGeometry(*dg->m_geometry);
        break;
    case 1: {
        hkDisplaySphere* s = (hkDisplaySphere*)dg;
        writeTransform(s->m_transform);
        hkVector4f pos = s->m_sphere;
        hkOArchive_writeFloat32(this, s->m_sphere.getComponent<3>().getReal());
        writeQuadVector4(pos);
        hkOArchive_write32(this, s->m_xRes);
        hkOArchive_write32(this, 0);
        break;
    }
    case 8:
    case 9: {
        hkDisplayCapsule* c = (hkDisplayCapsule*)dg;
        writeTransform(c->m_transform);
        hkOArchive_writeFloat32(this, c->m_radius);
        writeQuadVector4(c->m_top);
        writeQuadVector4(c->m_bottom);
        hkOArchive_write32(this, c->m_numSides);
        hkOArchive_write32(this, c->m_numHeightSegments);
        break;
    }
    case 10: {
        hkDisplayTaperedCapsule* tc = (hkDisplayTaperedCapsule*)dg;
        writeTransform(tc->m_transform);
        hkOArchive_writeFloat32(this, tc->m_topRadius);
        hkOArchive_writeFloat32(this, tc->m_bottomRadius);
        writeQuadVector4(tc->m_top);
        writeQuadVector4(tc->m_bottom);
        hkOArchive_write32(this, tc->m_numSides);
        hkOArchive_write32(this, tc->m_numHeightSegments);
        break;
    }
    case 2: {
        hkDisplayBox* b = (hkDisplayBox*)dg;
        writeTransform(b->m_transform);
        writeQuadVector4(b->m_halfExtents);
        break;
    }
    case 3: {
        hkDisplayAABB* a = (hkDisplayAABB*)dg;
        writeQuadVector4(a->getMinExtent());
        writeQuadVector4(a->getMaxExtent());
        break;
    }
    case 4: {
        hkDisplayCone* cone = (hkDisplayCone*)dg;
        writeQuadVector4(cone->getPosition());
        writeQuadVector4(cone->getAxis());
        hkOArchive_writeFloat32(this, hkDisplayCone_getAngle(cone));
        hkOArchive_writeFloat32(this, hkDisplayCone_getHeight(cone));
        hkOArchive_write32(this, cone->getNumSegments());
        break;
    }
    case 5: {
        hkDisplaySemiCircle* sc = (hkDisplaySemiCircle*)dg;
        writeQuadVector4(*hkDisplaySemiCircle_getCenter(sc, &tmp1));
        writeQuadVector4(sc->getNormal());
        writeQuadVector4(*hkDisplaySemiCircle_getPerp(sc, &tmp3));
        hkOArchive_writeFloat32(this, hkDisplaySemiCircle_getRadius(sc));
        hkOArchive_writeFloat32(this, hkDisplaySemiCircle_getThetaMin(sc));
        hkOArchive_writeFloat32(this, sc->getThetaMax());
        hkOArchive_write32(this, sc->getNumSegments());
        break;
    }
    case 7: {
        hkDisplayPlane* p = (hkDisplayPlane*)dg;
        writeQuadVector4(p->getCenter());
        writeQuadVector4(*hkDisplayPlane_getNormal(p));
        writeQuadVector4(*hkDisplayPlane_getPerpToNormal(p));
        hkOArchive_writeFloat32(this, *hkDisplayPlane_getExtents(p));
        break;
    }
    case 11: {
        hkDisplayMesh* m = (hkDisplayMesh*)dg;
        hkOArchive_write32(this, m->getSeriaizedMeshDataSize());
        int sz = m->getSeriaizedMeshDataSize();
        writeRaw(m->getSeriaizedMeshData(), sz);
        m->freeSerializedMeshData();
        break;
    }
    case 12: {
        hkDisplayWireframe* wf = (hkDisplayWireframe*)dg;
        writeTransform(wf->m_transform);
        writeVectorArray(wf->m_lines);
        break;
    }
    default:
        break;
    }
}
}   // namespace ns_hkDisplaySerializeOStream_writeDisplayGeometry

// @f4 0x141a913d0  Havok/common/visualize/serialize/hkDisplaySerializeOStream.cpp:417
struct Object;

struct Object
{
    void* m0; // +0x0
};

void hkOArchive_write64u(void*, void*);

void hkDisplaySerializeOStream_writeHash(hkDisplaySerializeOStream* apArg1, Object* apArg2)
{
    hkOArchive_write64u(apArg1, apArg2->m0);
}

// @f4 0x141a913e0  Havok/common/visualize/serialize/hkDisplaySerializeOStream.cpp:422
namespace ns_hkDisplaySerializeOStream_writeAabb {
struct hkAabb;

struct hkAabb
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void hkDisplaySerializeOStream_writeQuadVector4(void*, void*);

void hkDisplaySerializeOStream_writeAabb(void* apArg1, hkAabb* aabb)
{
    hkDisplaySerializeOStream_writeQuadVector4(apArg1, aabb);
    hkDisplaySerializeOStream_writeQuadVector4(apArg1, &aabb->m10);
}
}   // namespace ns_hkDisplaySerializeOStream_writeAabb

// @f4 0x141a91420  Havok/common/visualize/serialize/hkDisplaySerializeOStream.cpp:117
extern uint64_t hkDisplaySerializeOStream_computeBytesRequired_hkArrayBase(uint64_t);

int hkDisplaySerializeOStream_computeBytesRequired_hkGeometry(int64_t g)
{
  int hkArrayBase;

  hkArrayBase = (int)hkDisplaySerializeOStream_computeBytesRequired_hkArrayBase((uint64_t)(g + 0x10));
  return hkArrayBase + *(int *)(g + 0x28) * 0xc + 4;
}

// @f4 0x141a91450  Havok/common/visualize/serialize/hkDisplaySerializeOStream.cpp:125
namespace ns_hkDisplaySerializeOStream_computeBytesRequired_hkArrayBase {
struct Container
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t count;
};

uint32_t hkDisplaySerializeOStream_computeBytesRequired_hkArrayBase(const Container* v)
{
    return v->count * 12 + 4;
}
}   // namespace ns_hkDisplaySerializeOStream_computeBytesRequired_hkArrayBase

// @f4 0x141a91470  Havok/common/visualize/serialize/hkDisplaySerializeOStream.cpp:269
namespace ns_hkDisplaySerializeOStream_computeBytesRequired_hkDisplayGeometry {
// src: PC_PDB_2019 0x141a91470







enum hkDisplayGeometryType
{
    HK_DISPLAY_INVALID = 0,
    HK_DISPLAY_POINT = 1,
    HK_DISPLAY_LINE = 2,
    HK_DISPLAY_TRIANGLE = 3,
    HK_DISPLAY_BOX = 4,
    HK_DISPLAY_NODE = 5,
    HK_DISPLAY_GEOMETRY = 6,
    HK_DISPLAY_SPHERE = 7,
    HK_DISPLAY_CAPSULE = 8,
    HK_DISPLAY_PLANE = 9,
    HK_DISPLAY_CYLINDER = 10,
    HK_DISPLAY_MESH = 11,
    HK_DISPLAY_SPLINE = 12
};

class hkDisplayGeometry : public hkReferencedObject
{
public:
    hkGeometry* m_geometry;
    hkTransformf m_transform;
    hkDisplayGeometryType m_type;
};

class hkDisplayMesh : public hkDisplayGeometry
{
};

class hkDisplaySplineGeometry : public hkDisplayGeometry
{
public:
    hkArray<hkVector4f> m_points;
};

class hkDisplaySerializeOStream
{
public:
    static unsigned int computeBytesRequired(hkDisplayGeometry* dg);
};

unsigned int hkDisplaySerializeOStream_computeBytesRequired_hkGeometry(const hkGeometry& geometry);
unsigned int hkDisplaySerializeOStream_computeBytesRequired_hkArrayBase(const hkArrayBase<hkVector4f>& array);
void hkDisplayMesh_serializeMeshData(hkDisplayGeometry* mesh);
int hkDisplayMesh_getSeriaizedMeshDataSize(const hkDisplayGeometry* mesh);

unsigned int hkDisplaySerializeOStream::computeBytesRequired(hkDisplayGeometry* dg)
{
    unsigned int bytesRequired = 1;
    switch (dg->m_type)
    {
    case HK_DISPLAY_GEOMETRY:
        bytesRequired = hkDisplaySerializeOStream_computeBytesRequired_hkGeometry(*dg->m_geometry) + 0x1d;
        break;
    case HK_DISPLAY_POINT:
        bytesRequired = 0x35;
        break;
    case HK_DISPLAY_CAPSULE:
    case HK_DISPLAY_PLANE:
        bytesRequired = 0x41;
        break;
    case HK_DISPLAY_CYLINDER:
        bytesRequired = 0x45;
        break;
    case HK_DISPLAY_LINE:
    case HK_DISPLAY_SPHERE:
        bytesRequired = 0x29;
        break;
    case HK_DISPLAY_TRIANGLE:
        bytesRequired = 0x19;
        break;
    case HK_DISPLAY_BOX:
        bytesRequired = 0x25;
        break;
    case HK_DISPLAY_NODE:
        bytesRequired = 0x35;
        break;
    case HK_DISPLAY_MESH:
        hkDisplayMesh_serializeMeshData(dg);
        bytesRequired = hkDisplayMesh_getSeriaizedMeshDataSize(dg) + 5;
        break;
    case HK_DISPLAY_SPLINE:
        bytesRequired = hkDisplaySerializeOStream_computeBytesRequired_hkArrayBase(((hkDisplaySplineGeometry*)dg)->m_points) + 0x1d;
        break;
    }
    return bytesRequired;
}
}   // namespace ns_hkDisplaySerializeOStream_computeBytesRequired_hkDisplayGeometry

// @f4 0x141a91580  Havok/common/visualize/serialize/hkDisplaySerializeOStream.h:27
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkDisplaySerializeOStream_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141a915d0
namespace ns_hkDisplaySerializeOStream_scalar_deleting_dtor {
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;




extern void hkOArchive_dtor(hkReferencedObject* self);

void* hkDisplaySerializeOStream_scalar_deleting_dtor(hkReferencedObject* self, unsigned int flags)
{
    hkOArchive_dtor(self);
    if (flags & 1)
    {
        hkReferencedObject::operator delete(self, 0x20);
    }
    return self;
}
}   // namespace ns_hkDisplaySerializeOStream_scalar_deleting_dtor
