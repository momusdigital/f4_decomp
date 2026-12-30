// Functions of Umbra/SerializedTreeData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <stdint.h>

// @f4 0x1428a41d0
namespace ns_Umbra_SerializedTreeData_getMapWidth {
struct LocalS { int v00; };
int Umbra_SerializedTreeData_getMapWidth(LocalS* self) { return self->v00 & 0x1f; }
}   // namespace ns_Umbra_SerializedTreeData_getMapWidth

// @f4 0x1428a42d0
namespace ns_Umbra_SerializedTreeData_getNodeCount {
struct LocalS { unsigned int v00; };
int Umbra_SerializedTreeData_getNodeCount(LocalS* self) { return self->v00 >> 5; }
}   // namespace ns_Umbra_SerializedTreeData_getNodeCount

// @f4 0x1428ed7b0
namespace Umbra
{
int Umbra_KDTree_getLUTSize(int numNodes);

class DataPtr
{
 public:
    unsigned int m_offset;
};

class DataArray
{
 public:
    DataArray(const void* base, DataPtr ptr, int elemSize, int count)
        : m_base(base), m_ptr(ptr), m_elemSize(elemSize), m_count(count)
    {
    }

    const void* m_base;
    DataPtr m_ptr;
    int m_elemSize;
    int m_count;
};

class SerializedTreeData
{
 public:
    DataArray getTreeData(const void* base) const;

    int getTreeDataDwords() const
    {
        int numNodes = m_numNodes;
        return ((numNodes * 2 + 31) >> 5) + (Umbra_KDTree_getLUTSize(numNodes) >> 2);
    }

 private:
    unsigned int m_nodeWidth : 5;
    unsigned int m_numNodes : 27;
    DataPtr m_data;
};

// src: PDB 1.10.155 0x1428ed7b0 (Umbra::SerializedTreeData::getTreeData)
DataArray SerializedTreeData::getTreeData(const void* base) const
{
    return DataArray(base, m_data, 4, getTreeDataDwords());
}
}
