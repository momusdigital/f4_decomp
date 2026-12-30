// Functions of bspathfinding/BSNavmeshHandles in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <atomic>
#include <intrin.h>
#include <stdint.h>
#include "types/BSNavmeshInfo.h"
#include "types/BSNavmeshTriHandle.h"
#include "types/BSNavmesh.h"

// @f4 0x1425552f0  bspathfinding/BSNavmeshHandles.cpp:61
namespace ns_BSNavmeshVertHandle_ctor {
extern "C" uint64_t BSNavmesh_QNavmeshInfo(uint64_t value);

struct Src {
    uint64_t unk00;
    uint16_t unk08;
};

extern "C" Src* BSNavmeshVertHandle_ctor(Src* out, Src* aFastVertHandle)
{
    out->unk00 = BSNavmesh_QNavmeshInfo(aFastVertHandle->unk00);
    out->unk08 = aFastVertHandle->unk08;
    return out;
}
}   // namespace ns_BSNavmeshVertHandle_ctor

// @f4 0x142555330  bspathfinding/BSNavmeshHandles.cpp:28
namespace ns_BSNavmeshVertHandle_Print {
extern "C" int BSsprintf_char_uint64(char* buffer, uint64_t size, const char* format, ...);
extern "C" const char str_Nav_0x_08x_Vert_u[];

struct BSNavmeshVertHandle {
    uint32_t* pNavMeshInfo;
    uint16_t usVertex;
    uint16_t unk0a;
    uint32_t unk0c;
};

extern "C" int BSNavmeshVertHandle_Print(const BSNavmeshVertHandle* self, char* apBuffer, uint32_t aiSize)
{
    uint32_t* p = self->pNavMeshInfo;
    uint32_t nav;
    if (p != nullptr) {
        nav = *p;
    } else {
        nav = 0;
    }
    uint32_t vert = self->usVertex;
    return BSsprintf_char_uint64(apBuffer, aiSize, str_Nav_0x_08x_Vert_u, nav, vert);
}
}   // namespace ns_BSNavmeshVertHandle_Print

// @f4 0x142555370  bspathfinding/BSNavmeshHandles.cpp:68
namespace ns_BSNavmeshTriHandle_ctor {
extern "C" uint64_t BSNavmesh_QNavmeshInfo(uint64_t value);

struct Src {
    uint64_t unk00;
    uint16_t unk08;
};

extern "C" Src* BSNavmeshTriHandle_ctor(Src* out, Src* aFastTriHandle)
{
    out->unk00 = BSNavmesh_QNavmeshInfo(aFastTriHandle->unk00);
    out->unk08 = aFastTriHandle->unk08;
    return out;
}
}   // namespace ns_BSNavmeshTriHandle_ctor

// @f4 0x1425553b0  bspathfinding/BSNavmeshHandles.cpp:34
namespace ns_BSNavmeshTriHandle_Print {
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

struct BSNavmeshTriHandle {
    const uint32_t* pNavMeshInfo;
    uint16_t usTriangle;
    int Print(char* buffer, uint32_t size) const;
};

// Prints a navmesh triangle location as "(Nav <id>, Tri <index>)" into the buffer.
int BSNavmeshTriHandle::Print(char* apBuffer, uint32_t aiSize) const
{
    return FormatTextBuffer(apBuffer, aiSize, "(Nav 0x%08x, Tri %u)", pNavMeshInfo ? *pNavMeshInfo : 0, usTriangle);
}
}   // namespace ns_BSNavmeshTriHandle_Print

// @f4 0x1425553f0  bspathfinding/BSNavmeshHandles.cpp:75
void* BSNavmesh_QNavmeshInfo(void* navmesh);

// Copies a navmesh location: the navmesh through BSNavmesh_QNavmeshInfo, the 16-bit index at +0x8 and the 32-bit value at +0x10.
char* BSNavmeshEdgeHandle_ctor(char* target, const char* source)
{
    *reinterpret_cast<void**>(target) = BSNavmesh_QNavmeshInfo(*reinterpret_cast<void* const*>(source));
    *reinterpret_cast<uint16_t*>(target + 8) = *reinterpret_cast<const uint16_t*>(source + 8);
    *reinterpret_cast<uint32_t*>(target + 0x10) = *reinterpret_cast<const uint32_t*>(source + 0x10);
    return target;
}

// @f4 0x142555430  bspathfinding/BSNavmeshHandles.cpp:40
extern const char str_Nav_0x_08x_Tri_u_Edge_d[];  // "(Nav 0x%08x, Tri %u, Edge %d)"

int BSsprintf_char_uint64(char* apBuffer, unsigned __int64 aiSize, char* apFormat, ...);  // BSsprintf(char*,unsigned __int64,char*,...)  // src: F4SE address library



struct BSNavmeshEdgeHandle : BSNavmeshTriHandle {  // src: PDB 1.10.155
    int iEdgeIndex;
    void Print(char* apBuffer, unsigned int aiSize);  // BSNavmeshEdgeHandle::Print  // src: PDB 1.10.155
};

// BSNavmeshEdgeHandle::Print  // src: PDB 1.10.155
void BSNavmeshEdgeHandle::Print(char* apBuffer, unsigned int aiSize)
{
    unsigned int navMeshID = pNavMeshInfo != nullptr ? pNavMeshInfo->NavMeshID : 0;
    char* buffer = apBuffer;
    unsigned int bufferSize = aiSize;
    BSsprintf_char_uint64(buffer, bufferSize, (char*)str_Nav_0x_08x_Tri_u_Edge_d, navMeshID, usTriangle, iEdgeIndex);
}

// @f4 0x142555480  bspathfinding/BSNavmeshHandles.cpp:84
namespace ns_BSNavmeshTriLocation_ctor {
extern "C" void* BSNavmesh_QNavmeshInfo(void* self);

struct BSFastNavmeshTriLocation {
    void* pNavMesh;
    uint16_t usTriangle;
    uint16_t unk0a;
    uint32_t unk0c;
    uint32_t Location_x;
    uint32_t Location_y;
    uint32_t Location_z;
};

struct BSNavmeshTriLocation {
    void* pNavMeshInfo;
    uint16_t usTriangle;
    uint16_t unk0a;
    uint32_t unk0c;
    uint32_t Location_x;
    uint32_t Location_y;
    uint32_t Location_z;
};

extern "C" BSNavmeshTriLocation* BSNavmeshTriLocation_ctor(BSNavmeshTriLocation* dst, const BSFastNavmeshTriLocation& aFastTriLocation)
{
    dst->pNavMeshInfo = BSNavmesh_QNavmeshInfo(aFastTriLocation.pNavMesh);
    dst->usTriangle = aFastTriLocation.usTriangle;
    dst->Location_x = aFastTriLocation.Location_x;
    dst->Location_y = aFastTriLocation.Location_y;
    dst->Location_z = aFastTriLocation.Location_z;
    return dst;
}
}   // namespace ns_BSNavmeshTriLocation_ctor

// @f4 0x1425554d0  bspathfinding/BSNavmeshHandles.cpp:46
namespace ns_BSNavmeshTriLocation_Print {
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

struct BSNavmeshInfo { uint32_t formID; };

struct BSNavmeshTriLocation
{
    BSNavmeshInfo* nav;  // 0x00
    uint16_t usTriangle;            // 0x08
    char pad[6];
    float Location_x;                 // 0x10
    float Location_y;                 // 0x14
    float Location_z;                 // 0x18

    void BSNavmeshTriLocation_Print(char* buffer, uint32_t size);
};

void BSNavmeshTriLocation::BSNavmeshTriLocation_Print(char* apBuffer, uint32_t aiSize)
{
    uint32_t id = nav ? nav->formID : 0;
    FormatTextBuffer(apBuffer, aiSize, "(Nav 0x%08x, Tri %u, (%g, %g, %g)", id, usTriangle, Location_x, Location_y, Location_z);
}
}   // namespace ns_BSNavmeshTriLocation_Print

// @f4 0x142555540  bspathfinding/BSNavmeshHandles.cpp:91
namespace ns_BSNavmeshEdgeLocation_ctor {
void* BSNavmesh_QNavmeshInfo(void* source); // copies the shared data

// src: reasoned
struct Record
{
    Record(const Record& other);

    void*    shared; // 0x00
    uint16_t flags;  // 0x08
    uint8_t  unk0A[6];
    uint32_t a;      // 0x10
    uint32_t unk14;
    uint32_t b;      // 0x18
    uint32_t c;      // 0x1C
    uint32_t d;      // 0x20
};

// Copy constructor.
Record::Record(const Record& aFastEdgeLocation)
{
    shared = BSNavmesh_QNavmeshInfo(aFastEdgeLocation.shared);
    flags = aFastEdgeLocation.flags;
    a = aFastEdgeLocation.a;
    b = aFastEdgeLocation.b;
    c = aFastEdgeLocation.c;
    d = aFastEdgeLocation.d;
}
}   // namespace ns_BSNavmeshEdgeLocation_ctor

// @f4 0x142555590  bspathfinding/BSNavmeshHandles.cpp:52
namespace ns_BSNavmeshEdgeLocation_Print {
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

struct NavMeshInfo {
    uint32_t formID;
};

struct BSNavmeshEdgeLocation {
    void BSNavmeshEdgeLocation_Print(char* buffer, uint32_t size);

    NavMeshInfo* navMesh;
    uint16_t usTriangle;
    uint8_t unk0a[6];
    int32_t iEdgeIndex;
    uint32_t unk14;
    float Location_x;
    float Location_y;
    float Location_z;
};

// Formats the edge for debug output.
void BSNavmeshEdgeLocation::BSNavmeshEdgeLocation_Print(char* apBuffer, uint32_t aiSize) {
    uint32_t navID = navMesh ? navMesh->formID : 0;
    FormatTextBuffer(apBuffer, aiSize, "(Nav 0x%08x, Tri %u, Edge %d, (%g, %g, %g))", navID, usTriangle, iEdgeIndex, Location_x, Location_y, Location_z);
}
}   // namespace ns_BSNavmeshEdgeLocation_Print
