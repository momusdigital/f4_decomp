#include "f4_common.h"
#include <new>
#include "BSTArray.h"

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    // Appends one element and returns its index.  src: PC_PDB_2019 (member name)
    uint32_t Add(const T& item)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        uint32_t index = AddUninitialized(functor, this->capacity, sizeof(T));
        if (index != 0xFFFFFFFF) {
            new (static_cast<T*>(this->data) + index) T(item);
        }
        return index;
    }
};

// One triangle of a navmesh.  src: reasoned name
struct NavMeshTriangle {
    uint16_t vertices[3];   // src: reasoned name
    uint16_t neighbors[3];  // src: reasoned name (0xFFFF when the edge has no triangle)
    uint32_t unk0C;
    uint32_t flags;         // src: reasoned name (bits 0-2: edge leads to another navmesh; bit 11: visited)
    uint32_t unk14;
};

// src: PC_PDB_2019 (class name)
class NavMesh {
private:
    template <class Allocator>
    void FloodFillTrianglesRecursive_Priv(uint16_t triangle, BSTArray<uint16_t, Allocator>* visited);

public:

    uint64_t unk00;
    uint64_t SourceFiles_pArray;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t Vertices_pBuffer;
    uint64_t unk40;
    uint64_t unk48;
    BSTArray<NavMeshTriangle, BSTArrayHeapAllocator> triangles;  // src: reasoned name
};

// Marks a triangle and every triangle reachable from it through inner edges as visited, collecting their indices.
// src: PC_PDB_2019 0x140743fd0
template <>
void NavMesh::FloodFillTrianglesRecursive_Priv<BSTArrayHeapAllocator>(uint16_t triangle, BSTArray<uint16_t, BSTArrayHeapAllocator>* visited)
{
    if (triangle > triangles.size) {
        return;
    }
    bool alreadyVisited = (static_cast<NavMeshTriangle*>(triangles.data)[triangle].flags >> 11) & 1;
    if (alreadyVisited) {
        return;
    }
    if (visited) {
        visited->Add(triangle);
    }
    NavMeshTriangle* triangleData = static_cast<NavMeshTriangle*>(triangles.data);
    triangleData[triangle].flags |= 0x800;
    for (uint32_t edge = 0; edge < 3; ++edge) {
        uint16_t neighbor = static_cast<NavMeshTriangle*>(triangles.data)[triangle].neighbors[edge];
        if (neighbor != 0xFFFF && !(static_cast<NavMeshTriangle*>(triangles.data)[triangle].flags & (1 << edge))) {
            FloodFillTrianglesRecursive_Priv(neighbor, visited);
        }
    }
}