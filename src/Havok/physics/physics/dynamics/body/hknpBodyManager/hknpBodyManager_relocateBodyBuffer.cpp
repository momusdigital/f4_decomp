#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "shared/hkSignal2.h"

class hknpWorld;
class hknpBodyManager;
class hknpMotionManager;
class hknpShape;

// The body buffer's non-overlapping copy helper forwards to memcpy.
extern "C" void hkString_memCpy(void* destination, const void* source, unsigned int numBytes);

struct hknpBodyId
{
    enum { INVALID = 0x7fffffff };
    int m_value;
};

struct __declspec(align(16)) hkAabb16
{
    void setEmpty()
    {
        m_min[0] = m_min[1] = m_min[2] = 0xffff;
        m_key = 0;
        m_max[0] = m_max[1] = m_max[2] = 0;
        m_key1 = 0;
    }

    hkUint16 m_min[3];
    hkUint16 m_key;
    hkUint16 m_max[3];
    hkUint16 m_key1;
};

namespace hkTrait
{
template <> struct IsPodType<hkAabb16> : public TypeIsPod {};
template <> struct IsPodType<hknpBodyId> : public TypeIsPod {};
}

class __declspec(align(16)) hknpBody
{
public:
    enum { IS_STATIC = 1, IS_DYNAMIC = 2, INVALID_BROAD_PHASE_ID = -1 };

    hknpBodyId m_nextFreeBodyId;
    hkUint8 m_transformRemainder[60];
    hkUint32 m_flags;
    hkUint8 m_collisionState[12];
    hkAabb16 m_aabb;
    const hknpShape* m_shape;
    int m_motionId;
    int m_broadPhaseId;
    hkUint8 m_motionState[32];
};

namespace hkTrait
{
template <> struct IsPodType<hknpBody> : public TypeIsPod {};
}


class hknpWorld
{
public:
    hkUint8 m_worldState[0x4c8];
    hkSignal2<hknpWorld*, hknpBodyManager*> m_bodyBufferChangedSignal;
};

class hknpBodyManager
{
public:
    hkBool relocateBodyBuffer(hknpBody* bodyBuffer, unsigned int capacity);
    int freeDestroyedBodyIds();
    void rebuildFreeList();

private:
    hknpWorld* m_world;
    hknpMotionManager* m_motionManager;
    hkArray<hknpBody> m_bodies;
    hkBool m_isUserBodyBuffer;
    hknpBodyId m_firstFreeBodyId;
    hkArray<hkAabb16> m_previousAabbs;
    hkUint8 m_bodyBookkeeping[48];
    hkArray<hknpBodyId> m_activeBodyIds;
    hkArray<hkUint8> m_bodyIdToCellIndex;
    hkUint8 m_scheduledBodyChanges[16];
    hkArray<int> m_bodyIdToScheduledChangeIndex;
};

static_assert(sizeof(hknpBody) == 144, "Unexpected body stride");
static_assert(sizeof(hkAabb16) == 16, "Unexpected AABB stride");

// src: reasoned name; body-manager symbols
hkBool hknpBodyManager::relocateBodyBuffer(hknpBody* buffer, unsigned int capacity)
{
    freeDestroyedBodyIds();
    const unsigned int oldCapacity = m_bodies.getCapacity();
    if (capacity == 0)
    {
        return false;
    }

    for (unsigned int bodyIndex = capacity; bodyIndex < oldCapacity; ++bodyIndex)
    {
        if (m_bodies.begin()[bodyIndex].m_flags & (hknpBody::IS_STATIC | hknpBody::IS_DYNAMIC))
        {
            return false;
        }
    }

    hknpBody* oldBodyBuffer = m_bodies.begin();
    const hknpBody* userBodyBuffer = buffer;
    if (!buffer)
    {
        buffer = hkAlignedAllocate<hknpBody>(128, static_cast<int>(capacity), 0);
    }

    if (oldBodyBuffer)
    {
        const unsigned int copyCapacity = hkMath::min2(oldCapacity, capacity);
        if (!m_isUserBodyBuffer)
        {
            hkString_memCpy(buffer, oldBodyBuffer, copyCapacity * sizeof(hknpBody));
            hkAlignedDeallocate(oldBodyBuffer);
        }
        else if (buffer != oldBodyBuffer)
        {
            hkString::memMove(buffer, oldBodyBuffer, static_cast<int>(copyCapacity * sizeof(hknpBody)));
        }
    }

    m_bodies.setDataUserFree(buffer, static_cast<int>(capacity), static_cast<int>(capacity));
    m_isUserBodyBuffer = userBodyBuffer != 0;
    m_previousAabbs.setSize(static_cast<int>(capacity));
    m_bodyIdToCellIndex.setSize(static_cast<int>(capacity));
    m_bodyIdToScheduledChangeIndex.setSize(static_cast<int>(capacity));
    m_activeBodyIds.reserve(static_cast<int>(capacity) + 4);

    if (capacity > oldCapacity)
    {
        for (unsigned int bodyIndex = oldCapacity; bodyIndex < capacity; ++bodyIndex)
        {
            hknpBody& body = m_bodies[static_cast<int>(bodyIndex)];
            body.m_nextFreeBodyId.m_value = static_cast<int>(bodyIndex + 1);
            body.m_flags = 0;
            body.m_broadPhaseId = hknpBody::INVALID_BROAD_PHASE_ID;
            m_previousAabbs[static_cast<int>(bodyIndex)].setEmpty();
            m_bodyIdToCellIndex[static_cast<int>(bodyIndex)] = 0xff;
            m_bodyIdToScheduledChangeIndex[static_cast<int>(bodyIndex)] = hknpBodyId::INVALID;
        }
        m_bodies[static_cast<int>(capacity - 1)].m_nextFreeBodyId.m_value = hknpBodyId::INVALID;

        if (oldCapacity != 0)
        {
            if (m_firstFreeBodyId.m_value == hknpBodyId::INVALID)
            {
                m_firstFreeBodyId.m_value = static_cast<int>(oldCapacity);
            }
            else
            {
                hknpBody* body = &m_bodies[m_firstFreeBodyId.m_value];
                while (body->m_nextFreeBodyId.m_value != hknpBodyId::INVALID)
                {
                    body = &m_bodies[body->m_nextFreeBodyId.m_value];
                }
                body->m_nextFreeBodyId.m_value = static_cast<int>(oldCapacity);
            }
        }
    }
    else
    {
        rebuildFreeList();
    }

    if (m_world)
    {
        m_world->m_bodyBufferChangedSignal.fire(m_world, this);
    }
    return true;
}
