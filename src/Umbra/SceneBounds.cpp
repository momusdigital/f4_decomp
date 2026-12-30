// Functions of Umbra/SceneBounds in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <xmmintrin.h>
#include <float.h>
#include <new>
#include <stdint.h>
#include <emmintrin.h>

// @f4 0x1428a8560
namespace ns_Umbra_SceneBounds_ctor {
namespace Umbra {

class QueryContext;
class IndexList;

// src: reasoned
class Vector3 {
public:
    Vector3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    float x, y, z;
};

// src: reasoned
class AABB {
public:
    AABB() : m_min(FLT_MAX, FLT_MAX, FLT_MAX), m_max(-FLT_MAX, -FLT_MAX, -FLT_MAX) {}
    Vector3 m_min;
    Vector3 m_max;
};

// src: PDB 1.10.155
class SceneBounds {
public:
    SceneBounds(QueryContext& ctx, const IndexList* list, const Vector3* points, int count);

    void init(QueryContext& ctx, const IndexList* list, const Vector3* points, int count);

    AABB m_bounds;  // src: reasoned
};

SceneBounds::SceneBounds(QueryContext& ctx, const IndexList* list, const Vector3* points, int count)
{
    init(ctx, list, points, count);
}

}
}   // namespace ns_Umbra_SceneBounds_ctor

// @f4 0x1428b0330
namespace ns_Umbra_SceneBounds_init {
extern const float real_7f7fffff;
extern const float real_ff7fffff;

namespace Umbra {
struct Vector3 {
    float x, y, z;
    Vector3(float a, float b, float c) : x(a), y(b), z(c) {}
};
template<class T> inline const T& minimum(const T& a, const T& b) { return a <= b ? a : b; }
template<class T> inline const T& maximum(const T& a, const T& b) { return a >= b ? a : b; }

static inline Vector3 minComponents(const Vector3& incoming, const Vector3& previous) {
    const float x = minimum(incoming.x, previous.x);
    const float y = minimum(incoming.y, previous.y);
    const float z = minimum(incoming.z, previous.z);
    return Vector3(x, y, z);
}
static inline Vector3 maxComponents(const Vector3& incoming, const Vector3& previous) {
    const float x = maximum(incoming.x, previous.x);
    const float z = maximum(incoming.z, previous.z);
    const float y = maximum(incoming.y, previous.y);
    return Vector3(x, y, z);
}
struct AABB {
    Vector3 mn, mx;
    static void grow(Vector3& mn, Vector3& mx, const Vector3& low, const Vector3& high) {
        mn = minComponents(low, mn);
        mx = maxComponents(high, mx);
    }
};

struct IndexStorage { int* indices; int capacity, size; };
class IndexList {
public:
    int getSize() const {
        const uintptr_t aligned = (reinterpret_cast<uintptr_t>(this) + 7) & ~uintptr_t(7);
        const IndexStorage* storage = reinterpret_cast<const IndexStorage*>(aligned);
        return minimum(storage->size, storage->capacity);
    }
    const int* getPtr() const;
};

struct ImpTome {
    char header[64];
    int numObjects;
    unsigned objectBoundsOffset;
};

struct QueryState { const ImpTome* root; };
class StackAlloc { char storage[40]; };

struct TagManager { int first, next; };

struct Tag {
    TagManager* manager;
    int id;
    Tag(TagManager* tags) : manager(tags) {
        int index = tags->next;
        tags->next = index + 1;
        id = index;
    }
    ~Tag() { if (manager) manager->next = id; }
};

struct QueryContext {
    QueryState* state;
    StackAlloc allocator;
    int flags, error;
    char queryState[24];
    TagManager tags;
};

struct DataArray {
    const ImpTome* base;
    unsigned offset;
    int stride, size;
    const char* pointer() const {
        if (!offset) return 0;
        return reinterpret_cast<const char*>(base) + offset;
    }
};

struct ArrayMapper {
    StackAlloc* allocator;
    const char* data;
    void* cache;
    Tag tag;
    int stride;
    char pageState[8];
    int count;
    void init(size_t elementSize, size_t pageSize);
    ArrayMapper(QueryContext& ctx, const DataArray& array)
        : allocator(&ctx.allocator), tag(&ctx.tags) {
        init(array.stride, 512);
        const char* base = array.pointer();
        count = array.size;
        data = base;
    }
    ~ArrayMapper();
};

// Combine mapped object bounds with the boxes supplied by the caller.
void Umbra_SceneBounds_init(AABB& result, QueryContext& context, const IndexList* objects, const AABB* bounds,
                   int numBounds) {
    int numObjects = 0;
    if (objects) numObjects = objects->getSize();
    if (numObjects + numBounds == 0)
        return;
    Vector3 lower(real_7f7fffff, real_7f7fffff, real_7f7fffff);
    Vector3 upper(real_ff7fffff, real_ff7fffff, real_ff7fffff);
    const ImpTome* root = context.state->root;
    if (root->objectBoundsOffset) {
        DataArray array = { root, root->objectBoundsOffset, sizeof(AABB), root->numObjects };
        ArrayMapper mapper(context, array);
        const char* data = mapper.data;
        ptrdiff_t i = 0;
        if (i < numObjects) {
            const ptrdiff_t stride = mapper.stride;
            do {
                const int objectIndex = objects->getPtr()[i];
                const AABB box = *reinterpret_cast<const AABB*>(data + stride * objectIndex);
                lower = minComponents(box.mn, lower);
                const float x = maximum(box.mx.x, upper.x);
                const float y = maximum(box.mx.y, upper.y);
                const float z = maximum(box.mx.z, upper.z);
                upper = Vector3(x, y, z);
            } while (++i < numObjects);
        }
    }
    for (int i = 0; i < numBounds; ++i)
        AABB::grow(lower, upper, bounds[i].mn, bounds[i].mx);
    result.mn = lower;
    result.mx = upper;
}
}
}   // namespace ns_Umbra_SceneBounds_init
