// Functions of bshavok/hknpBSBroadPhaseConfig in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <emmintrin.h>
#include "havok_base.h"
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/AllocatorVtable.h"

// @f4 0x141dcdaf0  bshavok/hknpBSBroadPhaseConfig.cpp:17
namespace ns_hknpBSBroadPhaseConfig_ctor {


class hknpBroadPhaseConfig : public hkReferencedObject
{
public:
    struct Layer
    {
        uint32_t m_collideWithLayerMask;
        hkBool m_isVolatile;
    };

    virtual ~hknpBroadPhaseConfig();
};

class hknpBSBroadPhaseConfig : public hknpBroadPhaseConfig
{
public:
    enum
    {
        NUM_LAYERS = 7
    };

    hknpBSBroadPhaseConfig();
    virtual ~hknpBSBroadPhaseConfig();

    static bool LayersCollide(int layerA, int layerB)
    {
        int upper = layerB;
        int lower = layerA;
        if (layerA > layerB)
        {
            lower = layerB;
            upper = layerA;
        }
        bool result = false;
        switch (lower)
        {
        case 0:
            if ((upper >= 0 && upper <= 4) || upper == 6)
            {
                result = true;
            }
            break;
        case 1:
            if (upper == 2 || upper == 4)
            {
                result = true;
            }
            break;
        case 2:
            if (upper == 4)
            {
                result = true;
            }
            break;
        case 3:
            if (upper == 4)
            {
                result = true;
            }
            break;
        case 4:
            if (upper == 6)
            {
                result = true;
            }
            break;
        }
        return result;
    }

    Layer m_layers[NUM_LAYERS];
};

// src: PC_PDB_2019 0x141dcdaf0
hknpBSBroadPhaseConfig::hknpBSBroadPhaseConfig()
{
    for (int i = 0; i < NUM_LAYERS; ++i)
    {
        m_layers[i].m_collideWithLayerMask = 0;
        for (int j = i; j < NUM_LAYERS; ++j)
        {
            if (LayersCollide(i, j))
            {
                m_layers[i].m_collideWithLayerMask |= 1 << j;
            }
        }
    }
    m_layers[0].m_isVolatile = true;
    m_layers[2].m_isVolatile = true;
    m_layers[4].m_isVolatile = true;
    m_layers[1].m_isVolatile = false;
    m_layers[3].m_isVolatile = false;
    m_layers[6].m_isVolatile = false;
    m_layers[5].m_isVolatile = true;
}
}   // namespace ns_hknpBSBroadPhaseConfig_ctor

// @f4 0x141dcdbe0  bshavok/hknpBSBroadPhaseConfig.cpp:44
namespace ns_hknpBSBroadPhaseConfig_getNumLayers {
class hknpBSBroadPhaseConfig { public: virtual int getNumLayers() const; };
// src: PC_PDB_2019 0x141dcdbe0
int hknpBSBroadPhaseConfig::getNumLayers() const { return 7; }
}   // namespace ns_hknpBSBroadPhaseConfig_getNumLayers

// @f4 0x141dcdbf0  bshavok/hknpBSBroadPhaseConfig.cpp:54
uint64_t* hknpBSBroadPhaseConfig_getLayer(uint64_t* base, uint8_t index)
{
    return base + (uint64_t)index + 2;
}

// @f4 0x141dcdc10  bshavok/hknpBSBroadPhaseConfig.cpp:68
namespace ns_hknpBSBroadPhaseConfig_getLayerIndices {
struct hknpBodyId {
    uint32_t m_serialAndIndex;
};

class hknpShape;
class hknpBody {
public:
    float m_transform[16];
    uint32_t m_flags;
    uint32_t m_collisionFilterInfo;
    const hknpShape* m_shape;
    uint16_t m_aabb[8];
    hknpBodyId m_id;
    hknpBodyId m_nextAttachedBodyId;
    uint32_t m_motionId;
    uint32_t m_broadPhaseId;
    uint16_t m_materialId;
    uint8_t m_qualityId;
    uint8_t m_timAngle;
    uint16_t m_maxTimDistance;
    uint16_t m_maxContactDistance;
    uint32_t m_indexIntoActiveListOrDeactivatedIslandId;
    uint16_t m_radiusOfComCenteredBoundingSphere;
    uint8_t m_spuFlags;
    uint8_t m_shapeSizeDiv16;
    uint8_t m_motionToBodyRotation[8];
    uint64_t m_userData;
};

class hknpBroadPhaseConfig {
public:
    virtual ~hknpBroadPhaseConfig();
};

class hknpBSBroadPhaseConfig : public hknpBroadPhaseConfig {
public:
    virtual void getLayerIndices(const hknpBodyId* bodyIds, int numBodyIds, hknpBody* bodies, unsigned char* layerIndicesOut) const;
};

// src: PC_PDB_2019 0x141dcdc10
void hknpBSBroadPhaseConfig::getLayerIndices(const hknpBodyId* bodyIds, int numBodyIds, hknpBody* bodies, unsigned char* layerIndicesOut) const
{
    for (int i = 0; i < numBodyIds; ++i) {
        uint32_t flags = bodies[bodyIds[i].m_serialAndIndex].m_flags;
        unsigned char layer;
        if (flags & 0x100) {
            layer = 5;
        } else if (flags & 2) {
            if (!(flags & 4)) {
                layer = ((unsigned char)flags & 8) == 0;
            } else if (flags & 8) {
                layer = ((flags & 0x4000000) == 0) ? 2 : 4;
            } else {
                layer = 3;
            }
        } else {
            layer = 6;
        }
        layerIndicesOut[i] = layer;
    }
}
}   // namespace ns_hknpBSBroadPhaseConfig_getLayerIndices

// @f4 0x141dcdc90  bshavok/hknpBSBroadPhaseConfig.cpp:80
namespace ns_hknpBSBroadPhaseConfigUtil_isCollisionEnabled {
namespace hknpBSBroadPhaseConfigUtil {

// src: PC_PDB_2019 0x141dcdc90
bool isCollisionEnabled(int layerIndexA, int layerIndexB) {
    if (layerIndexA > layerIndexB) {
        int tmp = layerIndexA;
        layerIndexA = layerIndexB;
        layerIndexB = tmp;
    }

    bool enabled = false;
    switch (layerIndexA) {
    case 0:
        if ((layerIndexB >= 0 && layerIndexB <= 4) || layerIndexB == 6) {
            enabled = true;
        }
        break;
    case 1:
        if (layerIndexB == 2 || layerIndexB == 4) {
            enabled = true;
        }
        break;
    case 2:
        if (layerIndexB == 4) {
            enabled = true;
        }
        break;
    case 3:
        if (layerIndexB == 4) {
            enabled = true;
        }
        break;
    case 4:
        if (layerIndexB == 6) {
            enabled = true;
        }
        break;
    }
    return enabled;
}

} // namespace hknpBSBroadPhaseConfigUtil
}   // namespace ns_hknpBSBroadPhaseConfigUtil_isCollisionEnabled

// @f4 0x141dcdce0  bshavok/hknpBSBroadPhaseConfig.cpp:138
namespace ns_hknpBSBroadPhaseConfigUtil_getBroadphaseLayer {
class hknpBody
{
public:
    uint8_t pad0[0x40];
    uint32_t m_flags;       // 0x40
    uint8_t pad1[0x90 - 0x44];
};

namespace hknpBSBroadPhaseConfigUtil {
    unsigned char getBroadphaseLayer(const hknpBody& body);
}

// src: PC_PDB_2019 0x141dcdce0
unsigned char hknpBSBroadPhaseConfigUtil::getBroadphaseLayer(const hknpBody& body)
{
    uint32_t flags = body.m_flags;
    if (flags & 0x100)
        return 5;
    if (flags & 2)
    {
        if (!(flags & 4))
        {
            unsigned char lowFlags = (unsigned char)flags;
            return !(lowFlags & 8);
        }
        if (flags & 8)
        {
            return (flags & 0x04000000) == 0 ? 2 : 4;
        }
        return 3;
    }
    return 6;
}
}   // namespace ns_hknpBSBroadPhaseConfigUtil_getBroadphaseLayer

// @f4 0x141dcdd20  bshavok/hknpBSBroadPhaseConfig.cpp:187
namespace ns_hknpBSBroadPhaseConfigUtil_getBroadphaseLayerAsActive {
struct hknpCollisionFlags
{
    uint32_t m_storage;
};

class hknpBody
{
public:
    unsigned char unk00[64];
    hknpCollisionFlags m_flags;
    unsigned char unk44[76];
};

namespace hknpBSBroadPhaseConfigUtil
{

inline unsigned char getBroadphaseLayer(const hknpBody& body)
{
    uint32_t flags = body.m_flags.m_storage;
    if (flags & 0x100)
        return 5;
    if (flags & 2)
    {
        if (!(flags & 4))
            return (static_cast<unsigned char>(flags) & 8) ? 0 : 1;
        if (flags & 8)
            return !(flags & 0x4000000) ? static_cast<unsigned char>(2) : static_cast<unsigned char>(4);
        return 3;
    }
    return 6;
}

// src: PC_PDB_2019 0x141dcdd20
unsigned char getBroadphaseLayerAsActive(const hknpBody& body)
{
    unsigned char layer = getBroadphaseLayer(body);
    switch (layer)
    {
    case 1:
        layer = 0;
        break;
    case 3:
        layer = !(body.m_flags.m_storage & 0x4000000) ? 2 : 4;
        break;
    default:
        break;
    }
    return layer;
}

}
}   // namespace ns_hknpBSBroadPhaseConfigUtil_getBroadphaseLayerAsActive

// @f4 0x141dcdd90
namespace ns_hknpBSBroadPhaseConfig_dtor {
struct hknpBSBroadPhaseConfig;

struct hknpBSBroadPhaseConfig
{
    void* m0; // +0x0
};

extern unsigned char hkBaseObject_vftable[];

void* hknpBSBroadPhaseConfig_dtor(hknpBSBroadPhaseConfig* apArg1)
{
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hknpBSBroadPhaseConfig_dtor

// @f4 0x141dcdda0  bshavok/hknpBSBroadPhaseConfig.h:75
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hknpBSBroadPhaseConfig_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141dcddf0
namespace ns_hknpBSBroadPhaseConfig_scalar_deleting_dtor {
// hknpBSBroadPhaseConfig::`scalar deleting destructor'  // src: PC_PDB_2019 0x141dcddf0

extern const unsigned char hkBaseObject_vftable[];  // base class vftable
extern unsigned hkMemoryRouter_s_memoryRouter;  // hkMemoryRouter::s_memoryRouter.m_slotID

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);


// Allocator object (vtable pointer + implementation data)
struct Allocator
{
    AllocatorVtable* vtable;
};

// hknpBSBroadPhaseConfig base layout  // src: PDB 1.10.155
struct hknpBSBroadPhaseConfig
{
    const unsigned char* vftable;           // +0x00
    char pad[2];                            // +0x08
    unsigned short m_memSizeAndFlags;       // +0x0a (high word of the dword at 0x8)
};

// Destroys the object and, when the flags ask for it, returns its storage to the thread's heap.
hknpBSBroadPhaseConfig* hknpBSBroadPhaseConfig_scalar_deleting_dtor(hknpBSBroadPhaseConfig* self, unsigned int flags)
{
    self->vftable = hkBaseObject_vftable;
    if ((flags & 1) != 0)
    {
        unsigned int size = 0x48;
        if (self->m_memSizeAndFlags != (unsigned short)0xffff)
            size = self->m_memSizeAndFlags;

        Allocator** router = (Allocator**)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        Allocator* allocator = router[11];
        allocator->vtable->deallocate(allocator, self, size);
    }
    return self;
}
}   // namespace ns_hknpBSBroadPhaseConfig_scalar_deleting_dtor
