// Functions of Havok/animation/physicsbridge/ragdollutils/hknpRagdollUtils in the original source (src: PDB 1.10.155).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hknpCollisionTypes.h"
#include "types/hkLocalFrame.h"
#include "types/hkpConstraintData.h"

// @f4 0x1419c2220  Havok/animation/physicsbridge/ragdollutils/hknpRagdollUtils.cpp:71
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
namespace ns_hknpRagdollUtils_reorderPhysicsSystem {
#define HK_DISABLE_MATH_CONSTRUCTORS 1
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION 1
#define HK_DISABLE_OLD_VECTOR4_INTERFACE 1


int hkError_messageWarning(int id, const char* description, const char* file, int line);
void hkQueue_hknpRagdollUtils_ConstraintTreeNode_ctor(void* q);
void hkQueue_hknpRagdollUtils_ConstraintTreeNode_ctor(void* q)
{
    hkUint64* p = reinterpret_cast<hkUint64*>(q);
    p[0] = 0;
    p[1] = 0;
    p[2] = 0;
}
extern const char str_Cyclic_constraint_graph_detected_in_ragd[];
extern const char str_empty_42[];
extern const char str_RagdollUtils_hknpRagdollUtils_cpp[];
extern const char str_A_body_has_been_dropped_from_Physics_Sys[];
extern const char str_bodies_have_been_dropped_from_Physics_Sy[];

template <typename T>
class hkQueueBase
{
protected:
    T* m_data;
    int m_capacity;
    int m_head;
    int m_tail;
    int m_elementsInUse;
};

template <typename T>
class hkQueue : public hkQueueBase<T>
{
    using hkQueueBase<T>::m_data;
    using hkQueueBase<T>::m_capacity;
    using hkQueueBase<T>::m_head;
    using hkQueueBase<T>::m_tail;
    using hkQueueBase<T>::m_elementsInUse;

public:
    inline hkQueue() { hkQueue_hknpRagdollUtils_ConstraintTreeNode_ctor(this); }
    ~hkQueue();
    void setCapacity(int n);
    inline void enqueue(const T& element)
    {
        if (m_elementsInUse >= m_capacity)
            increaseCapacity();
        if (m_tail == m_capacity)
            m_tail = 0;
        m_data[m_tail++] = element;
        m_elementsInUse++;
    }
    inline void dequeue(T& data)
    {
        data = m_data[m_head];
        if (++m_head == m_capacity)
            m_head = 0;
        m_elementsInUse--;
    }
    inline bool isEmpty() const { return m_elementsInUse == 0; }

private:
    inline void increaseCapacity()
    {
        if (m_capacity == 0)
            setCapacity(8);
        else
            setCapacity(m_capacity * 2);
    }
};

template <typename T>
hkQueue<T>::~hkQueue()
{
    if (m_capacity)
        hkDeallocateChunk<T>(m_data, m_capacity, HK_MEMORY_CLASS_ARRAY);
}

template <typename T>
void hkQueue<T>::setCapacity(int n)
{
    if (m_capacity < n)
    {
        if (m_capacity * 2 >= n)
            n = m_capacity * 2;
        T* newData = hkAllocateChunk<T>(n, HK_MEMORY_CLASS_ARRAY);
        if (newData && m_data)
        {
            if (m_elementsInUse)
            {
                if (m_head < m_tail)
                {
                    hkString::memCpy(newData, m_data + m_head, m_elementsInUse * sizeof(T));
                }
                else
                {
                    const int numHead = m_capacity - m_head;
                    hkString::memCpy(newData, m_data + m_head, numHead * sizeof(T));
                    hkString::memCpy(newData + numHead, m_data, m_tail * sizeof(T));
                }
            }
            m_head = 0;
            m_tail = m_elementsInUse;
        }
        if (m_capacity)
            hkDeallocateChunk<T>(m_data, m_capacity, HK_MEMORY_CLASS_ARRAY);
        m_data = newData;
        m_capacity = n;
    }
}

struct hknpBodyId
{
    inline hknpBodyId() {}
    inline hknpBodyId(int v) : m_serialAndIndex(v) {}
    inline operator int() const { return m_serialAndIndex; }
    int m_serialAndIndex;
};

struct hknpMotionCinfo;

// src: PC_PDB_2019 (member layout)
struct hknpBodyCinfo
{
    hknpBodyCinfo(const hknpBodyCinfo& other);
    hknpBodyCinfo& operator=(const hknpBodyCinfo& other);

    const hknpShape* m_shape;
    int m_reservedBodyId;
    int m_motionId;
    hkUint8 m_qualityId;
    hkUint16 m_materialId;
    hkUint32 m_collisionFilterInfo;
    int m_flags;
    float m_collisionLookAheadDistance;
    hkStringPtr m_name;
    hkUint64 m_userData;
    hkVector4f m_position;
    hkQuaternionf m_orientation;
    hkUint8 m_spuFlags;
    hkRefPtr<hkLocalFrame> m_localFrame;
};

// src: PC_PDB_2019 (member layout)
class hknpConstraintCinfo
{
public:
    hknpConstraintCinfo& operator=(const hknpConstraintCinfo& other);

    hkRefPtr<hkpConstraintData> m_constraintData;
    hknpBodyId m_bodyA;
    hknpBodyId m_bodyB;
    hkFlags<int, hkUint8> m_flags;
};

// src: PC_PDB_2019 (member layout)
class hknpPhysicsSystemData : public hkReferencedObject
{
public:
    void collapse();

    hkArray<hknpMaterial, hkContainerHeapAllocator> m_materials;
    hkArray<hknpMotionProperties, hkContainerHeapAllocator> m_motionProperties;
    hkArray<hknpMotionCinfo, hkContainerHeapAllocator> m_motionCinfos;
    hkArray<hknpBodyCinfo, hkContainerHeapAllocator> m_bodyCinfos;
    hkArray<hknpConstraintCinfo, hkContainerHeapAllocator> m_constraintCinfos;
    hkArray<hkRefPtr<const hkReferencedObject>, hkContainerHeapAllocator> m_referencedObjects;
    hkStringPtr m_name;
};

namespace hknpRagdollUtils
{
namespace
{
// src: PC_PDB_2019 (class layout)
struct ConstraintTreeNode
{
    ~ConstraintTreeNode();
    int m_bodyId;
    hkArray<int, hkContainerHeapAllocator> m_constraintIndices;
    ConstraintTreeNode* m_parent;
    hkArray<ConstraintTreeNode*, hkContainerHeapAllocator> m_children;
};

// src: PC_PDB_2019 (class layout)
struct ConstraintTree
{
    ConstraintTree(const hknpPhysicsSystemData* system);
    ~ConstraintTree();

    ConstraintTreeNode* m_root;
    hkArray<ConstraintTreeNode*, hkContainerHeapAllocator> m_nodes;
};
}

// src: PC_PDB_2019 0x1419c2220
hkBool reorderPhysicsSystem(hknpPhysicsSystemData* system, bool dropExtraBodies)
{
    hkBool valid = !system->m_bodyCinfos.isEmpty() && !system->m_constraintCinfos.isEmpty();
    for (int i = 0; valid && i < system->m_constraintCinfos.getSize(); ++i)
    {
        int bodyB = system->m_constraintCinfos[i].m_bodyB;
        valid = (bodyB < system->m_bodyCinfos.getSize() || bodyB == -1);
    }
    if (valid)
    {
        ConstraintTree tree(system);
        const ConstraintTreeNode* root = tree.m_root;
        if (!root)
            return true;

        hkArray<int, hkContainerHeapAllocator> reorderedBodyIds;
        hkArray<hknpConstraintCinfo, hkContainerHeapAllocator> reorderedConstraintInfos;
        hkQueue<const ConstraintTreeNode*> queue;

        queue.enqueue(root);
        while (!queue.isEmpty())
        {
            const ConstraintTreeNode* node;
            queue.dequeue(node);
            if (reorderedBodyIds.indexOf(node->m_bodyId) != -1)
            {
                {
                    char assertBuf[512];
                    hkErrStream ostr(assertBuf, 512);
                    ostr << str_Cyclic_constraint_graph_detected_in_ragd;
                    hkError_messageWarning(0xabba3529, assertBuf, str_RagdollUtils_hknpRagdollUtils_cpp, 103);
                }
                return false;
            }
            reorderedBodyIds.pushBack(node->m_bodyId);
            const int prevNumConstraints = reorderedConstraintInfos.getSize();
            for (int i = 0; i < node->m_children.getSize(); ++i)
            {
                hknpConstraintCinfo constraint = system->m_constraintCinfos[node->m_constraintIndices[i]];
                constraint.m_bodyB = reorderedBodyIds.getSize() - 1;
                constraint.m_bodyA = prevNumConstraints + 1 + i;
                reorderedConstraintInfos.pushBack(constraint);
                queue.enqueue(node->m_children[i]);
            }
        }

        int numMissingBodies = system->m_bodyCinfos.getSize() - reorderedBodyIds.getSize();
        if (numMissingBodies > 0)
        {
            hkArray<int, hkContainerHeapAllocator> missingBodyIds;
            for (int bodyId = 0; bodyId < system->m_bodyCinfos.getSize(); ++bodyId)
            {
                if (reorderedBodyIds.indexOf(bodyId) == -1)
                    missingBodyIds.pushBack(bodyId);
            }
            if (dropExtraBodies)
            {
                if (numMissingBodies == 1)
                {
                    char assertBuf[512];
                    hkErrStream ostr(assertBuf, 512);
                    ostr << str_A_body_has_been_dropped_from_Physics_Sys << system->m_name << str_empty_42;
                    hkError_messageWarning(0xabba54e, assertBuf, str_RagdollUtils_hknpRagdollUtils_cpp, 147);
                }
                else
                {
                    char assertBuf[512];
                    hkErrStream ostr(assertBuf, 512);
                    ostr << numMissingBodies << str_bodies_have_been_dropped_from_Physics_Sy << system->m_name << str_empty_42;
                    hkError_messageWarning(0xabba54ef, assertBuf, str_RagdollUtils_hknpRagdollUtils_cpp, 151);
                }
            }
            else
            {
                reorderedBodyIds.append(missingBodyIds.begin(), missingBodyIds.getSize());
            }
        }

        hkArray<hknpBodyCinfo, hkContainerHeapAllocator> reorderedBodyInfos;
        for (int i = 0; i < reorderedBodyIds.getSize(); ++i)
            reorderedBodyInfos.pushBack(system->m_bodyCinfos[reorderedBodyIds[i]]);
        system->m_bodyCinfos = reorderedBodyInfos;
        hkArray<hknpConstraintCinfo, hkContainerHeapAllocator>& constraintCinfos = system->m_constraintCinfos;
        constraintCinfos = reorderedConstraintInfos;
        system->collapse();
    }
    return valid;
}
}
}   // namespace ns_hknpRagdollUtils_reorderPhysicsSystem
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
