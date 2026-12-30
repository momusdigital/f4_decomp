#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "hkMultiMap.h"
#include "types/hknpBodyIdBaseDiscriminant.h"
#include "types/hknpIslandIdDiscriminant.h"

// src: PDB 1.10.155 (the discriminant types, the handle bases and the id members)
typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant> hknpBodyIdBase;

// src: PDB 1.10.155 (struct hknpBodyId)
struct hknpBodyId : public hknpBodyIdBase
{
    hknpBodyId() {}
    explicit hknpBodyId(int i) : hknpBodyIdBase(i) {}
};

// src: PDB 1.10.155 (the discriminant type and the island handle)
typedef hkHandle<hkUint16, 0xffff, hknpIslandIdDiscriminant> hknpIslandId;

// src: PDB 1.10.155 (class, the read and write access members, the nested Accessor template)
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
    void acquireWriteAccess();
    void releaseWriteAccess();

    template <int MODE>
    struct Accessor;

    hkUint8 unknown000[0x38];
};

// src: PDB 1.10.155 (the read accessor: its constructor takes read access and its destructor releases it,
// the member is the owner reference)
template <>
struct hknpThreadSafetyCheck::Accessor<1>
{
    Accessor(hknpThreadSafetyCheck& owner) : m_owner(owner) { m_owner.acquireReadAccess(); }
    ~Accessor() { m_owner.releaseReadAccess(); }

    hknpThreadSafetyCheck& m_owner;
};

// src: PDB 1.10.155 (class, the member connecting deactivated islands)
class hknpDeactivationManager
{
public:
    void connectDeactivatedIslands(hknpIslandId islandA, hknpIslandId islandB);
};

// src: PDB 1.10.155 (struct, the base, the conversion to int)
struct hknpCollisionFlags : public hkFlags<void, int>
{
    operator int() const { return get(); }
};

// src: PDB 1.10.155 (class, the Flags enumerators, the flag accessors and the members used, at their offsets)
class hknpBody
{
public:
    enum Flags
    {
        IS_STATIC = 1 << 0,
        IS_DYNAMIC = 1 << 1,
        IS_KEYFRAMED = 1 << 2,
        IS_ACTIVE = 1 << 3
    };

    hkBool32 isStatic() const { return (int)m_flags & IS_STATIC; }
    hkBool32 isActive() const { return (int)m_flags & IS_ACTIVE; }
    unsigned int isAddedToWorld() const { return m_broadPhaseId + 1; }

    hkTransformf m_transform;
    hknpCollisionFlags m_flags;                         // 0x40
    hkUint8 unknown044[0x28];
    hkUint32 m_broadPhaseId;                            // 0x6c
    hkUint8 unknown070[8];
    unsigned int m_indexIntoActiveListOrDeactivatedIslandId; // 0x78
    hkUint8 unknown07c[0x14];
};

// src: PDB 1.10.155 (class, the bodies array member)
class hknpBodyManager
{
public:
    hkUint8 unknown000[0x10];
    hkArray<hknpBody, hkContainerHeapAllocator> m_bodies;   // 0x10
    hkUint8 unknown020[0xc8 - 0x20];
};

// src: PDB 1.10.155 (class, the body manager, the deactivation manager pointer and the thread safety check
// members, getBodyUnchecked and activateBody)
class hknpWorld : public hkReferencedObject
{
public:
    void activateBody(hknpBodyId bodyId);

    const hknpBody& getBodyUnchecked(hknpBodyId bodyId) const
    {
        hknpThreadSafetyCheck::Accessor<1> accessor(m_threadSafetyCheck);
        return m_bodyManager.m_bodies[static_cast<int>(bodyId.value())];
    }

protected:
    hknpBodyManager m_bodyManager;                      // 0x10
    hkUint8 unknown0d8[0x4a0 - 0x10 - sizeof(hknpBodyManager)];
    hknpDeactivationManager* m_deactivationManager;     // 0x4a0
    hkUint8 unknown4a8[0x1e8];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;  // 0x690
    hkUint8 unknown6c8[0x8];
};

// src: PDB 1.10.155 (class, the base, the constrained-bodies map member)
class hknpBSWorld : public hknpWorld
{
protected:
    void addBodyManageConstrainedActivation(hknpWorld*, hknpBodyId aBodyId);

    void* m_userData;                                   // 0x6d0
    hkUint8 unknown6d8[0x40];
    hkMultiMap<unsigned int, unsigned int> ConstrainedBodyFromBody; // 0x718
};

// src: Havok 2014.1.0 SDK, hkMultiMap.cxx (the two members matched here)
template <typename TMapKey, typename TMapValue, typename TMapOps, typename TMapAllocator>
typename hkMultiMap<TMapKey, TMapValue, TMapOps, TMapAllocator>::Iterator hkMultiMap<TMapKey, TMapValue, TMapOps, TMapAllocator>::findKey(TMapKey key) const
{
    for (unsigned i = TMapOps::hash(key, m_hashMod); TMapOps::isValid(m_elem[i].key); i = (i + 1) & m_hashMod)
    {
        if (TMapOps::equal(m_elem[i].key, key))
        {
            return HK_MULTI_MAP_INDEX_TO_ITERATOR(i);
        }
    }
    return HK_MULTI_MAP_INDEX_TO_ITERATOR(m_hashMod + 1);
}

template <typename TMapKey, typename TMapValue, typename TMapOps, typename TMapAllocator>
typename hkMultiMap<TMapKey, TMapValue, TMapOps, TMapAllocator>::Iterator hkMultiMap<TMapKey, TMapValue, TMapOps, TMapAllocator>::getNext(Iterator it, TMapKey key) const
{
    int i = HK_MULTI_MAP_ITERATOR_TO_INDEX(it);
    for (i = i + 1; ; i = 0)
    {
        for (; i <= m_hashMod; ++i)
        {
            if (!TMapOps::isValid(m_elem[i].key))
            {
                return HK_MULTI_MAP_INDEX_TO_ITERATOR(m_hashMod + 1);
            }
            if (TMapOps::equal(m_elem[i].key, key))
            {
                return HK_MULTI_MAP_INDEX_TO_ITERATOR(i);
            }
        }
    }
}

// src: PC_PDB_2019 0x141d6dc20
void hknpBSWorld::addBodyManageConstrainedActivation(hknpWorld*, hknpBodyId aBodyId)
{
    typedef hkMultiMap<unsigned int, unsigned int>::Iterator Iterator;

    const hknpBody& body = getBodyUnchecked(aBodyId);
    bool atLeastOneActive = body.isActive() != 0;

    if (!atLeastOneActive)
    {
        for (Iterator it = ConstrainedBodyFromBody.findKey(aBodyId.m_value); ConstrainedBodyFromBody.isValid(it);
             it = ConstrainedBodyFromBody.getNext(it, aBodyId.m_value))
        {
            const hknpBodyId otherId(ConstrainedBodyFromBody.getValue(it));
            const hknpBody& other = getBodyUnchecked(otherId);
            if (other.isAddedToWorld() && other.isActive())
            {
                atLeastOneActive = true;
                break;
            }
        }
    }

    if (atLeastOneActive)
    {
        if (0 == (body.m_flags & (hknpBody::IS_STATIC | hknpBody::IS_ACTIVE)))
        {
            activateBody(aBodyId);
        }
        for (Iterator it = ConstrainedBodyFromBody.findKey(aBodyId.m_value); ConstrainedBodyFromBody.isValid(it);
             it = ConstrainedBodyFromBody.getNext(it, aBodyId.m_value))
        {
            hknpBodyId otherId(ConstrainedBodyFromBody.getValue(it));
            const hknpBody& other = getBodyUnchecked(otherId);
            if (other.isAddedToWorld() && 0 == (other.m_flags & (hknpBody::IS_STATIC | hknpBody::IS_ACTIVE)))
            {
                activateBody(otherId);
            }
        }
    }
    else
    {
        for (Iterator it = ConstrainedBodyFromBody.findKey(aBodyId.m_value); ConstrainedBodyFromBody.isValid(it);
             it = ConstrainedBodyFromBody.getNext(it, aBodyId.m_value))
        {
            const hknpBodyId otherId(ConstrainedBodyFromBody.getValue(it));
            const hknpBody& other = getBodyUnchecked(otherId);
            if (other.isAddedToWorld() && !body.isStatic() && !other.isStatic())
            {
                m_deactivationManager->connectDeactivatedIslands(hknpIslandId(body.m_indexIntoActiveListOrDeactivatedIslandId),
                                                                 hknpIslandId(other.m_indexIntoActiveListOrDeactivatedIslandId));
            }
        }
    }
}
