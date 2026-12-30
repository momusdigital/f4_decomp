// Functions of bspathfinding/BSPathingAvoidNode in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "BSTArray.h"
#include "shared/BSPathingStreamRead.h"
#include "types/BSPathingAvoidNode.h"

// @f4 0x142519600  bspathfinding/BSPathingAvoidNode.cpp:135
// The object the values are sent to.  src: reasoned name
struct ValueSink
{
    virtual void m_vfunc00();
    virtual void m_vfunc08(float value);
    virtual void m_vfunc10();
    virtual void m_vfunc18();
    virtual void m_vfunc20(int32_t value);
};

// The object holding the values.  src: reasoned name
struct ValueSource
{
    float m_afValues[8];  // 0x00
    int32_t m_uField20;   // 0x20
};

// src: reasoned name — sends the eight values and the trailing count.
void BSPathingAvoidNode_Write(ValueSource* self, ValueSink* sink)
{
    sink->m_vfunc08(self->m_afValues[0]);
    sink->m_vfunc08(self->m_afValues[1]);
    sink->m_vfunc08(self->m_afValues[2]);
    sink->m_vfunc08(self->m_afValues[3]);
    sink->m_vfunc08(self->m_afValues[4]);
    sink->m_vfunc08(self->m_afValues[5]);
    sink->m_vfunc08(self->m_afValues[6]);
    sink->m_vfunc08(self->m_afValues[7]);
    sink->m_vfunc20(self->m_uField20);
}

// @f4 0x1425196a0  bspathfinding/BSPathingAvoidNode.cpp:146
namespace ns_BSPathingAvoidNode_Read {
// src: PC_PDB_2019 0x1425196a0
// BSPathingAvoidNode::Read: reads the node's two points, radius, cost and type from a pathing stream.


inline void ReadPoint(BSPathingStreamRead& arStream, NiPoint3& arPoint)
{
    arStream.ReadFloat(arPoint.x);
    arStream.ReadFloat(arPoint.y);
    arStream.ReadFloat(arPoint.z);
}

class BSPathingAvoidNode
{
public:
    enum AVOID_NODE_TYPE
    {
        AVOID_SPHERE = 0
    };

    void Read(BSPathingStreamRead& arStream);

    NiPoint3 Point1;
    NiPoint3 Point2;
    float fRadius;
    float fCost;
    AVOID_NODE_TYPE eType;
};

void BSPathingAvoidNode::Read(BSPathingStreamRead& arStream)
{
    ReadPoint(arStream, Point1);
    ReadPoint(arStream, Point2);
    arStream.ReadFloat(fRadius);
    arStream.ReadFloat(fCost);
    unsigned int uiType;
    arStream.ReadUInt32(uiType);
    eType = (AVOID_NODE_TYPE)uiType;
}
}   // namespace ns_BSPathingAvoidNode_Read

// @f4 0x142519750  bspathfinding/BSPathingAvoidNode.cpp:60
namespace ns_BSPathingAvoidNodeArray_GetCostForPoint {
// src: PC_PDB_2019 0x142519750
// BSPathingAvoidNodeArray::GetCostForPoint (BSPathfinding/BSPathingAvoidNode.cpp): the avoidance cost of a point
// is the sum of the costs every avoid node in the array gives it.


// src: PC_PDB_2019 (BSTArrayRefCounted<T, Allocator>: a BSTArray with a reference count; reduced)
template <class T, class Allocator>
class BSTArrayRefCounted : public Allocator, public BSTArrayBase
{
public:
    uint32_t GetSize() const { return size; }
    const T& operator[](uint32_t index) const { return (data)[index]; }
    const T* begin() const { return (const T*)data; }
    const T* end() const { return data + size; }
};

class BSPathingAvoidNodeArray : public BSTArrayRefCounted<BSPathingAvoidNode, BSTArrayHeapAllocator>
{
public:
    float GetCostForPoint(const NiPoint3& arPoint) const;
};

float BSPathingAvoidNodeArray::GetCostForPoint(const NiPoint3& arPoint) const
{
    float fCost = 0.0f;
    uint32_t uiCount = GetSize();
    if (uiCount == 0)
        return fCost;
    const BSPathingAvoidNode* pNodes = begin();
    for (uint32_t i = 0; i < uiCount; ++i)
        fCost += pNodes[i].GetCostForPoint(arPoint);
    return fCost;
}
}   // namespace ns_BSPathingAvoidNodeArray_GetCostForPoint

// @f4 0x142519b10  bscore/BSTArray.inl:166
namespace ns_BSTArray_CopyTo_BSPathingAvoidNode {
struct NiPoint3
{
    NiPoint3& operator=(const NiPoint3& arOther)
    {
        x = arOther.x;
        y = arOther.y;
        z = arOther.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

class BSPathingAvoidNode
{
public:
    NiPoint3 kPointA;
    NiPoint3 kPointB;
    float fRadius;
    float fCost;
    uint32_t eType;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct const_iterator {
        const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}
        const T& operator*() const { return *pCurrent; }
        const_iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const T* pCurrent;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data) + size); }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::data)[auiIndex]; }

    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiSize);

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

// src: PC_PDB_2019 0x142519b10
template <>
template <>
bool BSTArray<BSPathingAvoidNode, BSTArrayHeapAllocator>::CopyTo<BSPathingAvoidNode, BSTArrayHeapAllocator>(BSTArray<BSPathingAvoidNode, BSTArrayHeapAllocator>& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= size)
    {
        uint32_t uiIndex = 0;
        for (auto& rItem : *this)
            arDestArray[uiIndex++] = rItem;
        arDestArray.SetSize(size);
        bResult = true;
    }
    else
    {
        const uint32_t uiCapacity = arDestArray.capacity;
        if (uiCapacity >= size || arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&arDestArray), uiCapacity, size, sizeof(BSPathingAvoidNode)))
        {
            const uint32_t uiDestSize = arDestArray.size;
            uint32_t uiIndex = 0;
            for (auto& rItem : *this)
            {
                if (uiIndex < uiDestSize)
                    arDestArray[uiIndex++] = rItem;
                else
                    arDestArray.Add(rItem);
            }
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace ns_BSTArray_CopyTo_BSPathingAvoidNode

// @f4 0x142519d00  bspathfinding/bspathingstream.h:142
// An object; slot 4 writes a 32-bit value and returns a status.
struct Source {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void* GetValue(uint32_t* value);
};

// Read the source's value into `*value` (through a local) and pass its status back.
void* BSPathingStreamRead_ReadEnum_BSPathingAvoidNode_AVOID_NODE_TYPE(Source* source, uint32_t* value)
{
    uint32_t result;
    void* status = source->GetValue(&result);
    *value = result;
    return status;
}
