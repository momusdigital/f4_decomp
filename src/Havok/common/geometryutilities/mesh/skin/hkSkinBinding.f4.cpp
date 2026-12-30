// Functions of Havok/common/geometryutilities/mesh/skin/hkSkinBinding in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141f62510  Havok/common/geometryutilities/mesh/skin/hkSkinBinding.cpp:18
namespace ns_hkSkinBinding_ctor_hkMeshShape {
extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;


class hkSkinBinding;
struct hkaSkeleton;
void hkArrayBase_hkMatrix4f_append(hkArray<int16_t>* array, hkContainerHeapAllocator* allocator, const int16_t* data, int32_t count);
void hkArrayBase_hkStringPtr_append(hkArray<void*>* array, hkContainerHeapAllocator* allocator, const void* data, int32_t count);


class __declspec(novtable) hkRefObject : public hkBaseObject {
public:
    __forceinline hkRefObject() : memSizeAndRefCount(0xffff0001) {}

    uint32_t memSizeAndRefCount;
};

typedef volatile long hkAtomicCount;

struct hkaSkeleton {
    __forceinline void addReference() {
        if (memSize != 0) {
            long old;
            long next;
            do {
                old = memSizeAndRefCount;
                next = ((old + 1) ^ old) & 0xffff ^ old;
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, next, old) != old);
        }
    }

    uint64_t vtable;
    union {
        hkAtomicCount memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

template <class T>
struct hkRefPtr {
    __forceinline hkRefPtr(T* object) {
        if (object) {
            object->addReference();
        }
        this->object = object;
    }

    T* object;
};

class hkSkinBinding : public hkRefObject {
public:
    __forceinline hkSkinBinding(hkaSkeleton* skeleton, const int16_t* mapping, const void* transforms, int32_t count) : skeleton(skeleton) {
        hkArrayBase_hkMatrix4f_append(&boneMapping, &hkContainerHeapAllocator_s_alloc, mapping, count);
        hkArrayBase_hkStringPtr_append(&this->transforms, &hkContainerHeapAllocator_s_alloc, transforms, count);
    }
    virtual ~hkSkinBinding();

    hkRefPtr<hkaSkeleton> skeleton;
    hkArray<int16_t> boneMapping;
    hkArray<void*> transforms;
};

// src: RTTI (hkSkinBinding ctor)
hkSkinBinding hkSkinBinding_ctor_hkMeshShape(hkaSkeleton* skinnedMesh, const int16_t* worldFromBoneTransforms, const void* boneNames, int32_t numBones) {
    return hkSkinBinding(skinnedMesh, worldFromBoneTransforms, boneNames, numBones);
}
}   // namespace ns_hkSkinBinding_ctor_hkMeshShape
