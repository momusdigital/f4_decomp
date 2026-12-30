// Functions of Havok/physics/physics/collide/shape/composite/mesh/compressed/hknpCompressedMeshShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"

// @f4 0x141e13f10  Havok/physics/physics/collide/shape/composite/mesh/compressed/hknpCompressedMeshShape.cpp:70
namespace ns_hknpCompressedMeshShape_calcAabb {
class hkTransformf;
class hkAabb;

namespace hkAabbUtil
{
    void calcAabb(const hkTransformf& transform, const hkAabb& aabbIn, hkAabb& aabbOut);
}

class hknpCompressedMeshShape
{
public:
    virtual void calcAabb(const hkTransformf& transform, hkAabb& aabbOut) const;

protected:
    const hkAabb& getAabb() const;
};

// src: PC_PDB_2019 0x141e13f10
void hknpCompressedMeshShape::calcAabb(const hkTransformf& transform, hkAabb& aabbOut) const
{
    hkAabbUtil::calcAabb(transform, getAabb(), aabbOut);
}
}   // namespace ns_hknpCompressedMeshShape_calcAabb

// @f4 0x141e13f50  Havok/physics/physics/collide/shape/composite/mesh/compressed/hknpCompressedMeshShape.cpp:65
namespace ns_hknpCompressedMeshShape_calcSize {
class hknpCompressedMeshShape { public: virtual int calcSize() const; };
// src: PC_PDB_2019 0x141e13f50
int hknpCompressedMeshShape::calcSize() const { return 160; }
}   // namespace ns_hknpCompressedMeshShape_calcSize

// @f4 0x141e13f60  Havok/physics/physics/collide/shape/composite/mesh/compressed/hknpCompressedMeshShape.h:53
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hknpCompressedMeshShape_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141e13fb0
namespace ns_hknpCompressedMeshShape_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpCompressedMeshShape_dtor(void* self);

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
    hknpCompressedMeshShape_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xa0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hknpCompressedMeshShape_scalar_deleting_dtor

// @f4 0x141e14010  Havok/physics/physics/collide/shape/composite/mesh/compressed/hknpCompressedMeshShape.h:87
namespace ns_hknpCompressedMeshShape_getType {
// src: PC_PDB_2019 0x141e14010
// hknpCompressedMeshShape, virtual function slot 4: the shape reports its
// type to the collision system.

class hknpShapeType
{
public:
    enum Enum
    {
        eCompressedMesh = 5,
    };
};

class hknpCompressedMeshShape
{
public:
    virtual hknpShapeType::Enum getType() const;
};

hknpShapeType::Enum hknpCompressedMeshShape::getType() const
{
    return hknpShapeType::eCompressedMesh;
}
}   // namespace ns_hknpCompressedMeshShape_getType
