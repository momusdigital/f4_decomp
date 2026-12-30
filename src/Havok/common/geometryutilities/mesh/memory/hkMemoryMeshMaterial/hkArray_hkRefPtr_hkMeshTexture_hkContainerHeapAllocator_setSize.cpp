// src: PC_PDB_2019 0x141f5b1d0
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "types/hkMeshTexture.h"

extern "C" hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;


template <>
class hkArray<hkRefPtr<hkMeshTexture>, hkContainerHeapAllocator>
    : public hkArrayBase<hkRefPtr<hkMeshTexture> > {
public:
    void setSize(int size, const hkRefPtr<hkMeshTexture>& fill);
};

void hkArray<hkRefPtr<hkMeshTexture>, hkContainerHeapAllocator>::setSize(
    int size, const hkRefPtr<hkMeshTexture>& fill) {
    hkArrayBase<hkRefPtr<hkMeshTexture> >::_setSize(hkContainerHeapAllocator_s_alloc, size, fill);
}
