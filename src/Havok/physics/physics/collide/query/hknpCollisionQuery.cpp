// Functions of Havok/physics/physics/collide/query/hknpCollisionQuery in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include "shared/hknpThreadSafetyCheck.h"
#include "types/hknpShapeTagCodec.h"

// @f4 0x1416582c0  Havok/physics/physics/collide/query/hknpCollisionQuery.cpp:23
void* hknpTriangleShape_createEmptyTriangleShape(float value);

struct FunctionState
{
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
    void* unk18;
    uint32_t unk20;
};

FunctionState* hknpCollisionQueryContext_ctor(FunctionState* self)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk20 = 0;
    self->unk10 = hknpTriangleShape_createEmptyTriangleShape(0.0f);
    self->unk18 = hknpTriangleShape_createEmptyTriangleShape(0.0f);
    return self;
}

// @f4 0x141658300  Havok/physics/physics/collide/query/hknpCollisionQuery.cpp:36
namespace ns_hknpCollisionQueryContext_initializeFromWorld {
// src: PC_PDB_2019 0x141658300 (declaration types; members are read and written at byte offsets)

class hknpShapeTagCodec;
class hknpCollisionQueryDispatcherBase;


// Holds read access to a world for its lifetime.
class hknpReadAccess {
public:
    hknpReadAccess(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireReadAccess(); }
    ~hknpReadAccess() { m_check.releaseReadAccess(); }

    hknpThreadSafetyCheck& m_check;
};

class hknpWorld {
public:
    hknpShapeTagCodec* getShapeTagCodec()
    {
        hknpReadAccess access(m_threadSafetyCheck);
        return m_shapeTagCodec;
    }

    uint8_t unk000[0x200];
    hknpCollisionQueryDispatcherBase* m_collisionQueryDispatcher;  // 200
    uint8_t unk208[0x638 - 0x208];
    hknpShapeTagCodec* m_shapeTagCodec;  // 638
    uint8_t unk640[0x690 - 0x640];
    hknpThreadSafetyCheck m_threadSafetyCheck;  // 690
};

class hknpCollisionQueryContext {
public:
    void initializeFromWorld(hknpWorld* world);

    hknpCollisionQueryDispatcherBase* m_queryDispatcher;  // 00
    hknpShapeTagCodec* m_shapeTagCodec;                   // 08
};

void hknpCollisionQueryContext::initializeFromWorld(hknpWorld* world)
{
    m_shapeTagCodec = world->getShapeTagCodec();
    m_queryDispatcher = world->m_collisionQueryDispatcher;
}
}   // namespace ns_hknpCollisionQueryContext_initializeFromWorld

// @f4 0x141658360  Havok/physics/physics/dynamics/world/hknpWorld.inl:199
namespace ns_hknpWorld_getShapeTagCodec {


class hknpWorld
{
public:
    hknpShapeTagCodec const* getShapeTagCodec() const;

    unsigned char m_pad_0000[0x638];                        // +0x000
    hknpShapeTagCodec* m_shapeTagCodec;                     // +0x638
    unsigned char m_pad_0640[0x690 - 0x640];                // +0x640
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;      // +0x690
};

namespace
{
class ReadAccess
{
public:
    ReadAccess(hknpThreadSafetyCheck& rCheck) : m_rCheck(rCheck) { m_rCheck.acquireReadAccess(); }
    ~ReadAccess() { m_rCheck.releaseReadAccess(); }

private:
    hknpThreadSafetyCheck& m_rCheck;
};
}

// src: PC_PDB_2019 0x141658360
hknpShapeTagCodec const* hknpWorld::getShapeTagCodec() const
{
    ReadAccess kAccess(m_threadSafetyCheck);

    return m_shapeTagCodec;
}
}   // namespace ns_hknpWorld_getShapeTagCodec
