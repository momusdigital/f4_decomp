// Functions of Umbra/QueryExt in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <xmmintrin.h>
#include <float.h>
#include <new>
#include <stdint.h>
#include <emmintrin.h>
#include <algorithm>
#include <math.h>
#include <cmath>
#include <cstdint>
#include "NiPoint3.h"

// @f4 0x1428a8310
void Umbra_Query_ctor_Tome(void* apThis);

void* Umbra_QueryExt_ctor_Tome(void* apThis)
{
	Umbra_Query_ctor_Tome(apThis);
	return apThis;
}

// @f4 0x1428a8330
void Umbra_Query_init_TomeCollection(void* apThis);

void* Umbra_QueryExt_ctor_TomeCollection(void* apThis)
{
	Umbra_Query_init_TomeCollection(apThis);
	return apThis;
}

// @f4 0x1428a8350
void Umbra_Query_ctor(void* apThis);

void* Umbra_QueryExt_ctor(void* apThis)
{
	Umbra_Query_ctor(apThis);
	return apThis;
}

// @f4 0x1428aa810
namespace ns_Umbra_QueryExt_buildMaskShadowCuller {
// Umbra occlusion runtime: builds the shadow culler state in the caller's work memory
// (16-byte aligned) and runs the shadow-caster query on it.
// Name unknown in this build (no string or export), so it keeps its placeholder.

namespace Umbra_ImpShadowCuller_ctor
{
    // Culler working state; begins with an Umbra::ReceiverMaskCuller.
    struct ShadowCullerState
    {
        ShadowCullerState();
    };
}
using Umbra_ImpShadowCuller_ctor::ShadowCullerState;

int Umbra_QueryExt_buildMaskShadowCuller_helper(void* query, ShadowCullerState* state, void* visibility, void* receiverMask,
                  void* objects, void* cascades, int cascadeCount, void* frustums, int frustumCount,
                  void* output, int flags);

int Umbra_QueryExt_buildMaskShadowCuller(void* query, void* workMem, void* visibility, void* objects, void* cascades,
                  int cascadeCount, void* frustums, int frustumCount, void* output, int flags)
{
    void* aligned = !workMem ? 0 : (void*)(((unsigned __int64)workMem + 15) & ~(unsigned __int64)15);
    ShadowCullerState* state = new (aligned) ShadowCullerState();
    return Umbra_QueryExt_buildMaskShadowCuller_helper(query, state, visibility, 0, objects, cascades, cascadeCount, frustums,
                         frustumCount, output, flags);
}
}   // namespace ns_Umbra_QueryExt_buildMaskShadowCuller

// @f4 0x1428aa8e0
namespace ns_Umbra_QueryExt_buildPlaneShadowCuller {
namespace Umbra_ImpShadowCuller_ctor {
struct Obj {
    Obj();
};
}

extern "C" void Umbra_QueryExt_buildMaskShadowCuller_helper(void* a1, void* culler, void* z0, void* a3,
                              void* a4, size_t z1, unsigned int z2,
                              size_t p5, unsigned int p6, size_t p7,
                              unsigned int p8);

void Umbra_QueryExt_buildPlaneShadowCuller(void* a1, void* buffer, void* a3, void* a4,
                   size_t p5, unsigned int p6, size_t p7, unsigned int p8)
{
    size_t av = !buffer ? 0 : (((size_t)buffer + 15) & ~(size_t)15);
    void* p = (void*)av;
    Umbra_ImpShadowCuller_ctor::Obj* culler;
    culler = new (p) Umbra_ImpShadowCuller_ctor::Obj();
    Umbra_QueryExt_buildMaskShadowCuller_helper(a1, culler, 0, a3, a4, 0, 0, p5, p6, p7, p8);
}
}   // namespace ns_Umbra_QueryExt_buildPlaneShadowCuller

// @f4 0x1428abbb0
namespace ns_Umbra_QueryExt_clusterPortals {
class Block {
public:
    unsigned int GetEnd() const;
};

namespace Umbra {

class IndexList;

class Query {
public:
    enum ErrorCode { ERROR_OK = 0, ERROR_OUT_OF_MEMORY = 2, ERROR_NO_TOME = 6 };
    ErrorCode queryClusterPortals(IndexList& portals, int cluster);
};

template<class Impl, class Storage>
Impl* implementation(Storage* storage)
{
    if (!storage)
        return 0;
    const uintptr_t mask = __alignof(Impl) - 1;
    return reinterpret_cast<Impl*>((reinterpret_cast<uintptr_t>(storage) + mask) & ~mask);
}

template<class T>
struct List {
    bool pushBack(T value)
    {
        bool fits = size < capacity;
        if (fits)
            data[size] = value;
        // Keep counting after the buffer fills so the caller can resize it.
        ++size;
        return fits;
    }

    T* data;
    int capacity;
    int size;
};

class Offset {
public:
    Offset(unsigned int value = 0) : offset(value) {}
    operator unsigned int() const { return offset; }
    unsigned int offset;
};

class DataArray {
public:
    DataArray() : base(0), offset(0), elementSize(0), count(0) {}
    DataArray(const void* address, Offset byteOffset, int stride, int length)
        : base(address), offset(byteOffset), elementSize(stride), count(length) {}

    const unsigned char* getPtr() const
    {
        if (!offset)
            return 0;
        return static_cast<const unsigned char*>(base) + offset;
    }

    const void* base;
    Offset offset;
    int elementSize;
    int count;
};

class StackAlloc {
public:
    StackAlloc* parent;
    void* begin;
    void* end;
    void* current;
    size_t available;
};

class TagManager {
public:
    int acquire() { return nextTag++; }

    int firstTag;
    int nextTag;
};

struct Cluster {
    int first;
    int count;
    unsigned int bounds[3];

    int getFirst() const { return first; }
    int getCount() const { return count; }
};

struct ExternalCluster {
    ExternalCluster() : first(0), count(0) {}
    int first;
    int count;

    int getFirst() const { return first; }
    int getCount() const { return count; }
};

class Portal {
public:
    bool isOutside() const { return ((link >> 28) & 1) != 0; }

    unsigned int link;
    unsigned int bounds[3];
};

class ImpTome : public Block {
public:
    DataArray getClusters() const
    {
        return DataArray(this, clusterOffset, sizeof(Cluster), clusterCount);
    }

    DataArray getPortals() const
    {
        return DataArray(this, portalOffset, sizeof(Portal), GetEnd());
    }

    int getClusterCount() const { return clusterCount; }

    int getPortalCount() const
    {
        const unsigned char* base = reinterpret_cast<const unsigned char*>(this);
        if (clusterStarts) {
            const int* starts = reinterpret_cast<const int*>(base + portalStarts);
            return starts[tomeCount];
        }
        const Cluster* clusters = reinterpret_cast<const Cluster*>(base + clusterOffset);
        Cluster last = clusters[clusterCount - 1];
        return last.getFirst() + last.getCount();
    }

    unsigned char pad_0000[0x7c];
    int clusterCount;
    Offset clusterOffset;
    Offset portalOffset;
    unsigned char pad_0088[0x28];
    int tomeCount;
    Offset clusterStarts;
    Offset portalStarts;
};

class ExternalTome {
public:
    unsigned char pad_0000[0x14];
    Offset clusterOffset;
    Offset portalOffset;
};

class MappedTome {
public:
    MappedTome() : index(-1), external(0), tome(0), collectionBase(0) {}

    int toLocalCluster(int cluster) const
    {
        if (external)
            cluster -= clusterStart;
        return cluster;
    }

    int toGlobalPortal(int portal) const
    {
        if (external)
            portal += portalStart;
        return portal;
    }

    DataArray getExternalClusters() const
    {
        if (getExternal() && getExternal()->clusterOffset) {
            // Q14: Read the local count and collection base before taking the offset.
            int count = tome->clusterCount;
            const void* base = collectionBase;
            return DataArray(base, external->clusterOffset, sizeof(ExternalCluster), count);
        }
        return DataArray();
    }

    const ExternalTome* getExternal() const { return external; }

    int index;
    const ExternalTome* external;
    const ImpTome* tome;
    const void* collectionBase;
    int clusterStart;
    int portalStart;
    int portalCount;
};

struct ImpTomeCollection {
    unsigned char pad_0000[0x30];
    bool hasExternalData;
};

struct QueryState {
    int findTomeByCluster(int cluster);
    void mapTome(MappedTome& mapped, int index);

    const ImpTome* root;
    const ImpTomeCollection* collection;
    unsigned char pad_0010[0xa0];
    MappedTome mapped;
};

class QueryContext {
public:
    QueryContext(QueryState* state, unsigned int flags);
    ~QueryContext();

    QueryState* state;
    StackAlloc allocator;
    int queryStatus;
    Query::ErrorCode error;
    unsigned int flags;
    void* mappedTome;
    int tomeIndex;
    unsigned char pad_004c[4];
    TagManager tags;
    void* tagStorage;
    void* debugRenderer;
    void* debugData;
};

static_assert(sizeof(QueryContext) == 0x70, "query context size");

class MapperTag {
public:
    MapperTag(TagManager* pool) : manager(pool), tag(pool->acquire()) {}
    ~MapperTag() { if (manager) manager->nextTag = tag; }

    TagManager* manager;
    int tag;
};

class ArrayMapper;
void Umbra_ArrayMapper_init(ArrayMapper* mapper, size_t stride, size_t bytes);

class ArrayMapper {
public:
    ArrayMapper(QueryContext* context, const DataArray& array, size_t bytes)
        : allocator(&context->allocator), tag(&context->tags)
    {
        Umbra_ArrayMapper_init(this, array.elementSize, bytes);
        setData(array);
    }

    ~ArrayMapper();

    template<class T>
    T get(int index) const
    {
        return *reinterpret_cast<const T*>(data + ptrdiff_t(index) * elementSize);
    }

    void setData(const DataArray& array)
    {
        // Q14: Resolve the offset before updating the mapper.
        const unsigned char* start = array.getPtr();
        count = array.count;
        data = start;
    }

    StackAlloc* allocator;
    const unsigned char* data;
    void* buffer;
    MapperTag tag;
    int elementSize;
    int elementsPerBlock;
    int firstIndex;
    int count;
};

// src: inferred from QueryState::mapTome and the per-cluster portal ranges
Query::ErrorCode Query::queryClusterPortals(IndexList& portals, int cluster)
{
    QueryContext context(implementation<QueryState>(this), 0);
    if (!context.state->root)
        return ERROR_NO_TOME;

    List<int>* output = implementation<List<int>>(&portals);
    output->size = 0;

    MappedTome mapped;
    if (context.state->collection && context.state->collection->hasExternalData) {
        auto _ha79d3a = context.state->findTomeByCluster(cluster); context.state->mapTome(mapped, _ha79d3a);
        cluster = mapped.toLocalCluster(cluster);
    } else {
        mapped = context.state->mapped;
    }

    if (cluster >= 0 && cluster < mapped.tome->getClusterCount()) {
        ArrayMapper clusters(&context, mapped.tome->getClusters(), 512);
        ArrayMapper externalClusters(&context, mapped.getExternalClusters(), 512);
        ArrayMapper links(&context, mapped.tome->getPortals(), 512);

        Cluster local = clusters.get<Cluster>(cluster);
        for (int i = 0; i < local.getCount(); ++i) {
            int index = local.getFirst() + i;
            Portal portal = links.get<Portal>(index);
            if (!portal.isOutside())
                output->pushBack(mapped.toGlobalPortal(index));
        }

        // A collection stores links between tomes after the local portals.
        ExternalCluster external;
        if (externalClusters.count)
            external = externalClusters.get<ExternalCluster>(cluster);
        for (int i = 0; i < external.getCount(); ++i) {
            int index = mapped.tome->getPortalCount() + external.getFirst() + i;
            output->pushBack(mapped.toGlobalPortal(index));
        }
    }
    if (output->size > output->capacity)
        context.error = ERROR_OUT_OF_MEMORY;
    return context.error;
}
}
}   // namespace ns_Umbra_QueryExt_clusterPortals

// @f4 0x1428ae5f0
namespace ns_Umbra_QueryExt_getPortalInfo {
extern "C" const __m128 Umbra_g_intScale;

namespace Umbra {

class PortalInfo;

class Query {
public:
    enum ErrorCode { ERROR_OK = 0, ERROR_OUT_OF_MEMORY = 2, ERROR_NO_TOME = 6 };
};

class QueryExt : public Query {
public:
    ErrorCode getPortalInfo(PortalInfo& info, int portal);
};

template<class Impl, class Storage>
Impl* implementation(Storage* storage)
{
    if (!storage)
        return 0;
    const uintptr_t mask = __alignof(Impl) - 1;
    return reinterpret_cast<Impl*>((reinterpret_cast<uintptr_t>(storage) + mask) & ~mask);
}

class Offset {
public:
    Offset(unsigned int value = 0) : offset(value) {}
    operator unsigned int() const { return offset; }
    unsigned int offset;
};

class DataArray {
public:
    DataArray() : base(0), offset(0), elementSize(0), count(0) {}
    DataArray(const void* address, Offset byteOffset, int stride, int length)
        : base(address), offset(byteOffset), elementSize(stride), count(length) {}

    template<class T>
    const T* getPtr() const
    {
        return reinterpret_cast<const T*>(reinterpret_cast<uintptr_t>(base) + offset);
    }

    const void* base;
    Offset offset;
    int elementSize;
    int count;
};

class StackAlloc {
public:
    StackAlloc* parent;
    void* begin;
    void* end;
    void* current;
    size_t available;
};

class TagManager {
public:
    int acquire() { return nextTag++; }

    int firstTag;
    int nextTag;
};

class Vector3 {
public:
    Vector3() {}
    Vector3(const Vector3& p) : x(p.x), y(p.y), z(p.z) {}
    Vector3(float x, float y, float z) : x(x), y(y), z(z) {}
    float& operator[](int axis) { return (&x)[axis]; }
    const float& operator[](int axis) const { return (&x)[axis]; }
    Vector3 operator+(const Vector3& other) const
    {
        return Vector3(x + other.x, y + other.y, z + other.z);
    }
    Vector3 operator*(float scale) const
    {
        return Vector3(x * scale, y * scale, z * scale);
    }
    float x, y, z;
};

class AABB {
public:
    Vector3 getCenter() const { return (mn + mx) * 0.5f; }
    void set(Vector3 lower, Vector3 upper)
    {
        mn.x = lower.x;
        mn.y = lower.y;
        mn.z = lower.z;
        mx.x = upper.x;
        mx.y = upper.y;
        mx.z = upper.z;
    }
    float interpolate(int axis, float t) const
    {
        return (1.0f - t) * mn[axis] + t * mx[axis];
    }

    Vector3 mn;
    Vector3 mx;
};

struct __declspec(align(16)) Vector4 {
    Vector4() : x(0), y(0), z(0), w(0) {}
    float x, y, z, w;
};

class Portal {
public:
    enum { UserPortal = 1 };
    int getTarget() const { return link & 0x3ffffff; }
    unsigned int getFlags() const { return link >> 27; }
    int getAxis() const { return (getFace() & 6) >> 1; }
    int getFace() const { return int(link >> 29); }
    int getGateCount() const { return first & 0xfff; }
    int getGateOffset() const { return first >> 12; }
    int getVertexCount() const { return second & 0xfff; }
    unsigned int getVertexOffset() const { return second >> 12; }

    __forceinline void getBounds(AABB& box, const AABB& parent, float expansion) const
    {
        int axis = getAxis();
        __m128 depth = _mm_mul_ps(_mm_cvtepi32_ps(_mm_set1_epi32(plane & 0xffff)), Umbra_g_intScale);
        __m128i packed = _mm_set_epi32(second & 0xffff, second >> 16, first & 0xffff, first >> 16);
        __m128 rect = _mm_mul_ps(_mm_cvtepi32_ps(packed), Umbra_g_intScale);
        Vector4 coordinates;
        _mm_store_ps(&coordinates.x, rect);
        float t;
        _mm_store_ss(&t, depth);
        box.mn[axis] = box.mx[axis] = parent.interpolate(axis, t);
        axis = (axis + 1) % 3;
        box.mn[axis] = parent.interpolate(axis, coordinates.x) - expansion;
        box.mx[axis] = parent.interpolate(axis, coordinates.y) + expansion;
        axis = (axis + 1) % 3;
        box.mn[axis] = parent.interpolate(axis, coordinates.z) - expansion;
        box.mx[axis] = parent.interpolate(axis, coordinates.w) + expansion;
    }

    unsigned int link;
    unsigned int plane;
    unsigned int first;
    unsigned int second;
};

struct Range {
    int start;
    int count;
};

struct ClusterData {
    Range getPortals() const { Range r = { portalStart, portalCount }; return r; }
    int portalStart;
    int portalCount;
    unsigned int unk08, unk0c, unk10;
};

}

class Block {
public:
    unsigned int GetEnd() const;

    unsigned int unk00, unk04, unk08, unk0c, unk10;
    Umbra::AABB bounds;
    unsigned int unk2c, unk30, unk34, unk38, unk3c, unk40, unk44, unk48, unk4c, unk50, unk54, unk58, unk5c, unk60, unk64, unk68, unk6c;
    Umbra::Offset vertices;
    unsigned int vertexCount;
    Umbra::Offset gateIndices;
    int clusterCount;
    Umbra::Offset clusterOffset;
    Umbra::Offset portalOffset;
    unsigned int unk88, unk8c, unk90, unk94, unk98, unk9c, unka0, unka4, unka8, unkac;
    int portalCountIndex;
    int hasPortalCounts;
    Umbra::Offset portalCountOffset;
};

// @f4-second-body 0x1428a4310
unsigned int Block::GetEnd() const
{
    if (hasPortalCounts != 0)
        return reinterpret_cast<const unsigned int*>(reinterpret_cast<uintptr_t>(this) + portalCountOffset)[portalCountIndex];
    const Umbra::ClusterData* clusters = reinterpret_cast<const Umbra::ClusterData*>(reinterpret_cast<uintptr_t>(this) + clusterOffset);
    Umbra::ClusterData last = clusters[clusterCount - 1];
    Umbra::Range r = last.getPortals();
    return r.start + r.count;
}

namespace Umbra {

class ImpTome : public Block {
public:
    template<class T>
    const T* data(unsigned int offset) const
    {
        return reinterpret_cast<const T*>(reinterpret_cast<uintptr_t>(this) + offset);
    }

    int getPortalCount() const { return GetEnd(); }
    const Portal* getPortals() const { return data<Portal>(portalOffset); }
    const int* getGateIndices() const { return data<int>(gateIndices); }
    const Vector3* getVertices() const { uintptr_t ofs = vertices.offset; return reinterpret_cast<const Vector3*>(ofs + reinterpret_cast<uintptr_t>(this)); }

};

class ExternalTome {
public:
    unsigned int unk00, unk04, unk08, unk0c;
    Offset gateMap;
    Offset clusterOffset;
    Offset portalOffset;
};

class MappedTome {
public:
    MappedTome() : index(-1), external(0), tome(0), collectionBase(0) {}

    int toLocalPortal(int portal) const
    {
        if (external)
            portal -= portalStart;
        return portal;
    }

    int toGlobalGate(int gate) const
    {
        if (!external)
            return gate;
        uintptr_t base = reinterpret_cast<uintptr_t>(collectionBase);
        const int* map = reinterpret_cast<const int*>(base + external->gateMap);
        return map[gate];
    }

    static DataArray getExternalPortals(const void* collectionBase, const ExternalTome* external,
                                        const ImpTome* tome, const int& portalCount)
    {
        if (!external)
            return DataArray();
        DataArray portals(collectionBase, external->portalOffset, sizeof(Portal), 0);
        portals.count = portalCount - tome->getPortalCount();
        return portals;
    }

    int index;
    const ExternalTome* external;
    const ImpTome* tome;
    const void* collectionBase;
    int clusterStart;
    int portalStart;
    int portalCount;
};

struct ImpTomeCollection {
    unsigned int unk00, unk04, unk08, unk0c, unk10, unk14, unk18, unk1c, unk20, unk24, unk28, unk2c;
    bool hasExternalData;
};

struct QueryState {
    int findTomeByClusterPortal(int portal);
    void mapTome(MappedTome& mapped, int index);

    const ImpTome* root;
    const ImpTomeCollection* collection;
    const void *unk10, *unk18, *unk20, *unk28, *unk30, *unk38, *unk40, *unk48, *unk50, *unk58, *unk60, *unk68, *unk70, *unk78, *unk80, *unk88, *unk90, *unk98, *unka0, *unka8;
    MappedTome mapped;
};

class QueryContext {
public:
    QueryContext(QueryState* state, unsigned int flags);
    ~QueryContext();

    QueryState* state;
    StackAlloc allocator;
    int queryStatus;
    Query::ErrorCode error;
    unsigned int flags;
    void* mappedTome;
    int tomeIndex;
    int unk4c;
    TagManager tags;
    void* tagStorage;
    void* debugRenderer;
    void* debugData;
};

static_assert(sizeof(QueryContext) == 0x70, "query context size");

class ImpPortalInfo {
public:
    enum { MaxGates = 16 };
    const ImpTome* tome;
    int target;
    int gateCount;
    AABB bounds;
    Vector3 center;
    AABB gateBounds;
    int vertexCount;
    int vertexOffset;
    int gates[MaxGates];
    bool user;
};

// src: inferred from Umbra::QueryExt::getMemoryRequirement (0x1428ae240), Umbra::PortalInfo::getAABB (0x1428ad130), and Umbra::QueryState::findTomeByClusterPortal
Query::ErrorCode QueryExt::getPortalInfo(PortalInfo& info, int portal)
{
    QueryContext context(implementation<QueryState>(this), 0);
    if (!context.state->root)
        return ERROR_NO_TOME;

    ImpPortalInfo* output = implementation<ImpPortalInfo>(&info);
    MappedTome mapped;
    if (context.state->collection && context.state->collection->hasExternalData) {
        int tomeIndex = context.state->findTomeByClusterPortal(portal);
        context.state->mapTome(mapped, tomeIndex);
        portal = mapped.toLocalPortal(portal);
    } else {
        mapped = context.state->mapped;
    }

    QueryState& state = *context.state;
    const ImpTome* tome = mapped.tome;
    int count = tome->getPortalCount();
    Portal link;
    if (portal < count) {
        const Portal* const entries = tome->getPortals();
        link = entries[portal];
    } else {
        const DataArray& external = MappedTome::getExternalPortals(
            mapped.collectionBase, mapped.external, tome, mapped.portalCount);
        const Portal* entries = external.getPtr<Portal>();
        link = entries[portal - count];
    }

    output->target = link.getTarget();
    output->tome = state.mapped.tome;
    const unsigned int userFlags = link.getFlags();
    output->gateCount = 0;
    if (userFlags & Portal::UserPortal) {
        output->user = true;
        for (int i = 0; i < link.getGateCount(); ++i) {
            if (i < ImpPortalInfo::MaxGates) {
                int start = link.getGateOffset();
                int* gate = output->gates + output->gateCount;
                const int* values = mapped.tome->getGateIndices();
                *gate = values[start + i];
                output->gates[output->gateCount] = mapped.toGlobalGate(output->gates[output->gateCount]);
                ++output->gateCount;
            } else {
                context.error = ERROR_OUT_OF_MEMORY;
            }
        }

        output->vertexCount = link.getVertexCount() - 3;
        int first = link.getVertexOffset();
        output->vertexOffset = first + 3;
        const Vector3* vertices = output->tome->getVertices();
        const Vector3& c = vertices[static_cast<unsigned int>(first)];
        output->center.x = c.x; output->center.y = c.y; output->center.z = c.z;
        Vector3 lower = vertices[(((first + 1) >= 0) ? (first + 1) : (first + 1))];
        Vector3 upper;
        upper = vertices[(((first + 2) >= 0) ? (first + 2) : (first + 2))];
        output->gateBounds.set(lower, upper);
    } else {
        output->user = false;
        output->vertexCount = 0;
        link.getBounds(output->bounds, tome->bounds, 0.0f);
        output->center = output->bounds.getCenter();
    }
    return context.error;
}
}
}   // namespace ns_Umbra_QueryExt_getPortalInfo

// @f4 0x1428b3250
namespace ns_Umbra_QueryExt_queryClusterForPoint {
namespace Umbra
{
class Vector3;
class QueryState
{
 public:
    const void* m_tome;
    unsigned char m_pad8[0xb0];
    const void* m_collection;
    unsigned char m_padc0[0x10];
    int m_clusterOffset;
};

class QueryContext
{
 public:
    QueryContext(QueryState* state, unsigned int flags)
    {
        Umbra_QueryContext_ctor(state, flags);
    }

    ~QueryContext()
    {
        Umbra_QueryContext_dtor();
    }

    void Umbra_QueryContext_ctor(QueryState* state, unsigned int flags);
    void Umbra_QueryContext_dtor();
    int findCluster(const Vector3& point);

    QueryState* getState() const
    {
        return m_state;
    }

    int getError() const
    {
        return m_error;
    }

 private:
    QueryState* m_state;
    unsigned char m_pad8[0x2c];
    int m_error;
    unsigned char m_pad38[0x38];
};

class Query
{
 public:
    enum ErrorCode
    {
        ERROR_OK = 0,
        ERROR_GENERIC_ERROR = 1,
        ERROR_OUT_OF_MEMORY = 2,
        ERROR_INVALID_INPUT = 3,
        ERROR_SLOTDATA_UNAVAILABLE = 4,
        ERROR_OUTSIDE_SCENE = 5,
        ERROR_NO_TOME = 6
    };
};

class QueryExt
{
 public:
    Query::ErrorCode queryClusterForPoint(const Vector3& point, int& cluster);

 private:
    unsigned char m_mem[0x19000];
};

// src: PDB 1.10.155 0x1428b3250 (Umbra::QueryExt::queryClusterForPoint)
Query::ErrorCode QueryExt::queryClusterForPoint(const Vector3& point, int& cluster)
{
    QueryState* state = !this ? 0 : (QueryState*)(((uintptr_t)this + 7) & ~(uintptr_t)7);
    QueryContext context(state, 0);
    if (!context.getState()->m_tome)
        return Query::ERROR_NO_TOME;
    int c = context.findCluster(point);
    cluster = c;
    cluster = (context.getState()->m_collection && c != -1) ? c + context.getState()->m_clusterOffset : c;
    c = cluster;
    Query::ErrorCode error = (Query::ErrorCode)context.getError();
    if (error == Query::ERROR_OK && c == -1)
        return Query::ERROR_OUTSIDE_SCENE;
    return error;
}
}
}   // namespace ns_Umbra_QueryExt_queryClusterForPoint

// @f4 0x1428b3300
namespace ns_Umbra_QueryExt_queryConnectedRegion {
class Object {
public:
    ~Object();
};

namespace Umbra {

class Query {
public:
    enum ErrorCode {
        ERROR_OK = 0,
        ERROR_OUT_OF_MEMORY = 2,
        ERROR_OUTSIDE_SCENE = 5,
        ERROR_NO_TOME = 6
    };
};

class Vector3 {
public:
    float x, y, z;
};

class MappedTome {
public:
    MappedTome() : index(-1), mapping(0), tome(0), root(0) {}

    int index;
    const void* mapping;
    const void* tome;
    const void* root;
    int clusterStart;
    int portalStart;
    int portalCount;
};

struct QueryState {
    const void* tome;
    int findTomeByCluster(int cluster);
    void mapTome(MappedTome& mapped, int index);
};

class StackAlloc {
public:
    void* allocate(size_t size, const char* description);
    void deallocate(void* ptr);

    StackAlloc* parent;
    void* begin;
    void* end;
    void* current;
    size_t available;
};

struct QueryContext {
    QueryContext(QueryState* state, unsigned int flags);
    ~QueryContext();
    int findCluster(const Vector3& point);

    QueryState* state;
    StackAlloc stack;
    int queryStatus;
    Query::ErrorCode error;
    unsigned int flags;
    void* mappedTome;
    int tomeIndex;
    void* tagManager;
    void* tagStorage;
    void* debugRenderer;
    void* debugData;
};

class IndexList;
class FloatList;

template <class T>
struct List {
    T* data;
    int capacity;
    int size;
};

template <class Impl>
Impl* alignedPointer(void* storage) {
    const uintptr_t address = reinterpret_cast<uintptr_t>(storage);
    return reinterpret_cast<Impl*>((address + 7) & ~uintptr_t(7));
}

template <class Impl, class User>
Impl* getImplementation(User* storage) {
    if (!storage)
        return 0;
    return alignedPointer<Impl>(storage);
}

struct QueryStatePtr {
    QueryState* p;
    operator QueryState*() const { return p; }
};
inline QueryStatePtr getQueryStateBox(void* storage) {
    QueryStatePtr r;
    if (!storage) r.p = 0; else r.p = alignedPointer<QueryState>(storage);
    return r;
}

class QueryStorage {
public:
    ~QueryStorage();
};

class DepthFirstRegionFinder : public QueryStorage {
public:
    DepthFirstRegionFinder(QueryContext* context, unsigned int flags);
    void execute(List<int>* output, int tome, int cluster, const Vector3& point,
                       float distance, float* confidence);
    static const size_t StorageSize = 80192;
};

class PathDistanceFinder_Umbra_RegionFinder_ctor : public Object {
public:
    PathDistanceFinder_Umbra_RegionFinder_ctor(QueryContext* context, int cluster, const Vector3& point,
                                    float distance, bool useCosts);
    void Umbra_RegionFinder_execute(List<int>* output, List<float>* distances, List<float>* modifiers, List<int>* portals);
    static const size_t StorageSize = 24304;
};

typedef PathDistanceFinder_Umbra_RegionFinder_ctor PathDistanceFinder;

// Q14: The option mask, cluster index and distance limit use distinct value types.
struct RegionFlags {
    unsigned int bits;
};

struct ClusterIndex {
    int index;
};

struct DistanceLimit {
    float radius;
};

class QueryExt : public Query {
public:
    enum Flags { PATH_DISTANCE = 1, USE_COSTS = 2 };
    ErrorCode queryConnectedRegion(RegionFlags flags, IndexList& output, ClusterIndex startCluster,
                                   const Vector3& point, DistanceLimit distance, float* confidence,
                                   FloatList* distances, FloatList* modifiers, IndexList* portals);
};

// src: reasoned from the region finder and the cluster query
Query::ErrorCode QueryExt::queryConnectedRegion(RegionFlags flags, IndexList& output, ClusterIndex startCluster,
                                                const Vector3& point, DistanceLimit distance, float* confidence,
                                                FloatList* distances, FloatList* modifiers, IndexList* portals)
{
    QueryContext context(getQueryStateBox(this), flags.bits);
    if (!context.state->tome)
        return ERROR_NO_TOME;

    List<int>* clusters = getImplementation<List<int>>(&output);
    List<float>* pathDistances = getImplementation<List<float>>(distances);
    List<float>* pathModifiers = getImplementation<List<float>>(modifiers);
    List<int>* entryPortals = getImplementation<List<int>>(portals);

    // Q14: The point search and the tome mapping share this assignment.
    int localCluster;
    if (startCluster.index == -1) {
        localCluster = context.findCluster(point);
    } else {
        MappedTome mapped;
        context.state->mapTome(mapped, context.state->findTomeByCluster(startCluster.index));
        localCluster = mapped.mapping ? startCluster.index - mapped.clusterStart : startCluster.index;
    }
    startCluster.index = localCluster;
    if (startCluster.index == -1)
        return ERROR_OUTSIDE_SCENE;

    clusters->size = 0;
    if ((flags.bits & PATH_DISTANCE) && distance.radius >= 0.0f) {
        PathDistanceFinder* finder = new (context.stack.allocate(PathDistanceFinder::StorageSize, 0))
            PathDistanceFinder(&context, startCluster.index, point, distance.radius, (flags.bits & USE_COSTS) != 0);
        if (!finder)
            return ERROR_OUT_OF_MEMORY;
        if (context.error == ERROR_OK)
            finder->Umbra_RegionFinder_execute(clusters, pathDistances, pathModifiers, entryPortals);
        finder->~PathDistanceFinder();
        context.stack.deallocate(finder);
    } else {
        DepthFirstRegionFinder* finder = new (context.stack.allocate(DepthFirstRegionFinder::StorageSize, 0))
            DepthFirstRegionFinder(&context, flags.bits);
        if (!finder)
            return ERROR_OUT_OF_MEMORY;
        if (context.error == ERROR_OK)
            finder->execute(clusters, 0, startCluster.index, point, distance.radius, confidence);
        finder->~DepthFirstRegionFinder();
        context.stack.deallocate(finder);
    }

    if (clusters->size > clusters->capacity)
        return ERROR_OUT_OF_MEMORY;
    return context.error;
}

}
}   // namespace ns_Umbra_QueryExt_queryConnectedRegion

// @f4 0x1428b5090
namespace ns_Umbra_QueryExt_queryLineSegment {
namespace Umbra
{
struct ImpTome;
struct ImpTomeCollection;
struct LineSegmentQuery;

// src: QueryContext constructor signature and the required scene data.
struct QueryState
{
    const ImpTome* tome;
};

// src: StackAlloc allocation and deallocation symbols.
class StackAlloc
{
public:
    void* allocate(size_t size, const char* description);
    void deallocate(void* block);

private:
    // src: Inferred stack allocator state layout.
    void* buffer;
    void* cursor;
    void* limit;
    void* fallbackAllocator;
    unsigned allocationCount;
    unsigned highWaterMark;
};

// src: QueryContext constructor symbol and query state, allocator, and result accesses.
class QueryContext
{
public:
    QueryContext(QueryState* state, unsigned flags);
    ~QueryContext();

    QueryState* state;
    StackAlloc allocator;
    unsigned flags;
    unsigned error;

private:
    // src: Inferred query context layout for scene data and traversal state.
    const ImpTome* tome;
    const ImpTomeCollection* collection;
    void* mappedTile;
    void* mappedCluster;
    void* debugRenderer;
    void* tileMapper;
    void* tagManager;
};

void Umbra_QueryContext_dtor(QueryContext*);
inline QueryContext::~QueryContext()
{
    Umbra_QueryContext_dtor(this);
}

// src: LineSegmentFinder destructor symbol and constructor call.
class Umbra_LineSegmentFinder_ctor_;
typedef Umbra_LineSegmentFinder_ctor_ LineSegmentFinder;

void callDestructor(LineSegmentFinder* finder);

class Umbra_LineSegmentFinder_ctor_
{
public:
    explicit Umbra_LineSegmentFinder_ctor_(QueryContext* context);
    ~Umbra_LineSegmentFinder_ctor_() { callDestructor(this); }

    static const size_t AllocationSize = 0x11b0;
};

void Umbra_LineSegmentFinder_execute(LineSegmentFinder*, LineSegmentQuery*, unsigned);
}

using namespace Umbra;

// src: Reasoned names for the query inputs and error codes.
enum QueryError
{
    QuerySuccess = 0,
    QueryOutOfMemory = 2,
    QueryInvalidArgument = 3,
    QueryNoSceneData = 6
};

// src: The entry point validates a batch and runs a line segment finder.
QueryError Umbra_QueryExt_queryLineSegment(void* queryStorage, LineSegmentQuery* queries, unsigned count)
{
    if (!queries || !count)
        return QueryInvalidArgument;

    uintptr_t alignedStorage;
    if (!queryStorage)
        alignedStorage = 0;
    else
        alignedStorage = (reinterpret_cast<uintptr_t>(queryStorage) + 7) & ~uintptr_t(7);

    QueryContext context(reinterpret_cast<QueryState*>(alignedStorage), 0);
    if (!context.state->tome)
        return QueryNoSceneData;

    void* storage = context.allocator.allocate(LineSegmentFinder::AllocationSize, 0);
    LineSegmentFinder* finder = new (storage) LineSegmentFinder(&context);
    if (!finder)
        return QueryOutOfMemory;

    Umbra_LineSegmentFinder_execute(finder, queries, count);
    finder->~LineSegmentFinder();
    context.allocator.deallocate(finder);
    return static_cast<QueryError>(context.error);
}
}   // namespace ns_Umbra_QueryExt_queryLineSegment

// @f4 0x1428b5190
namespace ns_Umbra_QueryExt_queryLocalLights {
// Umbra region query: keeps the spheres that a path search accepts.
// Field names are inferred from their uses.
namespace Umbra
{
class Tome;

struct QueryState
{
    const Tome* tome;
};

class StackAlloc
{
public:
    void* allocate(size_t size, const char* name);
    void deallocate(void* ptr);

    StackAlloc* parent;    // 00
    void* start;           // 08
    void* end;             // 10
    void* current;         // 18
    size_t capacity;       // 20
};

struct QueryContext;
void Umbra_QueryContext_dtor(QueryContext* context);

struct QueryContext
{
    QueryContext(QueryState* state, unsigned flags);
    ~QueryContext() { Umbra_QueryContext_dtor(this); }

    QueryState* state;     // 00
    StackAlloc allocator;  // 08
    int iUnknown30;        // meaning unknown
    int error;             // 34
    unsigned flags;        // 38
    void* savedTagManager; // 40
    int savedTag;          // 48
    int tag;               // 4C
    int nextTag;           // 50
    unsigned savedFPState; // 54
    uint64_t uiUnknown58;  // meaning unknown
    void* uiUnknown60;     // meaning unknown
    int* statistics;       // 68
};

struct Vector3
{
    float x;
    float y;
    float z;
};

struct Sphere
{
    Vector3 center;        // 00
    float radius;          // 0C
};

template <class T> inline const T& min2(const T& a, const T& b)
{
    return a <= b ? a : b;
}

struct ImpIndexList
{
    int* list;             // 00
    int capacity;          // 08
    int size;              // 0C

    bool pushBack(int value)
    {
        bool fits = size < capacity;
        if (fits)
            list[size] = value;
        size++;
        return fits;
    }
};

class IndexList
{
public:
    int getSize() const
    {
        const ImpIndexList* imp = reinterpret_cast<const ImpIndexList*>((reinterpret_cast<uintptr_t>(this) + 7) & ~uintptr_t(7));
        return min2(imp->size, imp->capacity);
    }
};

class ArrayMapper
{
public:
    ~ArrayMapper();

    uint64_t uiUnknown00;  // meaning unknown
    uint64_t uiUnknown08;  // meaning unknown
    uint64_t uiUnknown10;  // meaning unknown
    uint64_t uiUnknown18;  // meaning unknown
    uint64_t uiUnknown20;  // meaning unknown
    uint64_t uiUnknown28;  // meaning unknown
    uint64_t uiUnknown30;  // meaning unknown
};

// Path search state built from the query context.
struct _Umbra_DepthFirstRegionFinder_ctor
{
    _Umbra_DepthFirstRegionFinder_ctor(QueryContext* context, void* reserved);
    ~_Umbra_DepthFirstRegionFinder_ctor()
    {
        if (buffer)
            context->allocator.deallocate(reinterpret_cast<char*>(buffer) - 16);
    }

    QueryContext* context;          // 00
    uint64_t uiUnknown08;           // meaning unknown
    ArrayMapper first;              // 10
    ArrayMapper second;             // 48
    uint8_t storage[0x138b8];       // 80, meaning unknown
    int* buffer;                    // 13938
};
}

using namespace Umbra;

int* Umbra_IndexList_getPtr(const IndexList* list);
int* Umbra_QueryContext_bitVectorFromIndexList(QueryContext* context, int cellCount, const void* params);
int Umbra_QueryContext_findCluster(QueryContext* context, const Vector3& point);
bool Umbra_DepthFirstRegionFinder_execute(_Umbra_DepthFirstRegionFinder_ctor* finder, void* reserved, int* path, int cell, const Vector3& point,
                   float radius, void* output);

int Umbra_QueryExt_queryLocalLights(void* query, ImpIndexList* result, const void* reserved, const Sphere* spheres,
                  int sphereCount, const void* params, const IndexList* indices)
{
    QueryContext context(!query ? 0 : reinterpret_cast<QueryState*>((reinterpret_cast<uintptr_t>(query) + 7) & ~uintptr_t(7)), 0);
    if (!context.state->tome)
        return 6;

    result->size = 0;
    int* path = Umbra_QueryContext_bitVectorFromIndexList(&context, *reinterpret_cast<const int*>(reinterpret_cast<const char*>(context.state->tome) + 0x7c), params);
    _Umbra_DepthFirstRegionFinder_ctor* finder = new (context.allocator.allocate(sizeof(_Umbra_DepthFirstRegionFinder_ctor), 0)) _Umbra_DepthFirstRegionFinder_ctor(&context, 0);

    if (!path || !finder)
    {
        context.error = 2;
    }
    else if (!context.error)
    {
        int count;
        if (indices)
            count = indices->getSize();
        else
            count = sphereCount;
        for (int i = 0; i < count; i++)
        {
            int index = i;
            if (indices)
            {
                index = Umbra_IndexList_getPtr(indices)[i];
                if (index < 0 || index >= sphereCount)
                {
                    context.error = 3;
                    break;
                }
            }
            const Sphere& sphere = spheres[index];
            int cell = Umbra_QueryContext_findCluster(&context, sphere.center);
            if (cell == -1 || Umbra_DepthFirstRegionFinder_execute(finder, 0, path, cell, sphere.center, sphere.radius, 0))
            {
                result->pushBack(index);
            }
        }
        context.error = result->size > result->capacity ? 2 : context.error;
    }

    if (finder)
    {
        finder->~_Umbra_DepthFirstRegionFinder_ctor();
        context.allocator.deallocate(finder);
    }
    if (path)
        context.allocator.deallocate(reinterpret_cast<char*>(path) - 16);
    return context.error;
}
}   // namespace ns_Umbra_QueryExt_queryLocalLights

// @f4 0x1428b5800
namespace ns_Umbra_QueryExt_queryShortestPath {
typedef int32_t S32;
typedef uint32_t U32;
typedef intptr_t IntPtr;

namespace Umbra { struct QueryContext; }
void Umbra_QueryContext_dtor(Umbra::QueryContext* context);
namespace Umbra {

struct QueryState {};

class Vector3 {
public:
    float x, y, z;
};

class StackAlloc {
public:
    void* allocate(size_t size, const char* info);
    void deallocate(void* ptr);
    uint8_t pad0[0x2c];
};

struct QueryContext {
public:
    QueryContext(QueryState* state, U32 flags);
    ~QueryContext() { Umbra_QueryContext_dtor(this); }
    void** m_imp;        // +0x00
    StackAlloc m_alloc;  // +0x08
    S32 m_error;         // +0x34
    uint8_t pad1[0x38];  // +0x38 .. +0x70
};

class ImpPath {
public:
    uint8_t pad0[0xc];
    S32 m_status;        // +0x0c
};

class Path : public ImpPath {
public:
};

class TraversalStorage {
public:
    TraversalStorage(QueryContext& ctx);
    uint8_t pad0[0x20];
};

class PathFinder : public TraversalStorage {
public:
    uint32_t m_init;
    ~PathFinder();
    void find(ImpPath& path, const Vector3& from, const Vector3& to, float maxDist);
};

}

// src: PC_PDB_2019 0x1428b5800
S32 Umbra_QueryExt_queryShortestPath(void* ext, U32 flags, Umbra::Path* path, const Umbra::Vector3* from, const Umbra::Vector3* to, float maxDist)
{
    Umbra::QueryState* state;
    if (!ext)
        state = (Umbra::QueryState*)0;
    else
        state = (Umbra::QueryState*)(((IntPtr)ext + 7) & ~(IntPtr)7);
    Umbra::QueryContext ctx(state, flags);
    if (!*ctx.m_imp)
        return 6;
    Umbra::Path* p;
    if (!path)
        p = (Umbra::Path*)0;
    else
        p = (Umbra::Path*)(((IntPtr)path + 7) & ~(IntPtr)7);
    p->m_status = 0;
    Umbra::PathFinder* pf = (Umbra::PathFinder*)new (ctx.m_alloc.allocate(0x5ed8, 0)) Umbra::TraversalStorage(ctx);
    if (!pf)
        return 2;
    if (ctx.m_error == 0)
        pf->find(*p, *from, *to, maxDist);
    pf->~PathFinder();
    ctx.m_alloc.deallocate(pf);
    return ctx.m_error;
}
}   // namespace ns_Umbra_QueryExt_queryShortestPath

// @f4 0x1428b8a30
struct Object;
void Umbra_QueryState_setWorkMem(Object* object, char* buffer, size_t size);

// Sets up the object stored (8-aligned) in storage over the buffer; 3 when a buffer comes without a size, else 0.
int Umbra_QueryExt_setWorkMem(char* storage, char* buffer, size_t size)
{
    if (buffer && !size) {
        return 3;
    }
    Object* object;
    if (!storage) {
        object = 0;
    } else {
        object = reinterpret_cast<Object*>((reinterpret_cast<uintptr_t>(storage) + 7) & ~static_cast<uintptr_t>(7));
    }
    Umbra_QueryState_setWorkMem(object, buffer, size);
    return 0;
}
