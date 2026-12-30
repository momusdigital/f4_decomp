#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include "shared/TESChildCell.h"

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& aItem)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        uint32_t uiIndex = AddUninitialized(functor, this->capacity, sizeof(T));
        if (uiIndex != 0xFFFFFFFF) {
            T* pSlot = static_cast<T*>(this->data) + uiIndex;
            if (pSlot)
                new (pSlot) T(aItem);
        }
        return uiIndex;
    }
};

struct BSNavmeshInfo;
class BSNavmesh;
BSNavmeshInfo* BSNavmesh_QNavmeshInfo(BSNavmesh* pNavmesh);

class BSIntrusiveRefCounted {
public:
    long uiRefCount;
};

class BSNavmesh : public BSIntrusiveRefCounted {
public:
    virtual ~BSNavmesh();
    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    void DecRefCount()
    {
        if (_InterlockedDecrement(&uiRefCount) == 0)
            delete this;
    }
};

class TESForm {
public:
    virtual ~TESForm();
    uint64_t uiUnknown08;      // meaning unknown
    uint32_t uiFormFlags;
    uint32_t uiFormID;
    uint64_t uiUnknown18;      // meaning unknown

    bool IsDeleted() const { return (uiFormFlags >> 5) & 1; }
};


class NavMesh : public TESForm, public TESChildCell, public BSNavmesh {
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    template <class U>
    BSTSmartPointer(const BSTSmartPointer<U, RefManager>& aOther) : pPtr(aOther.pPtr)
    {
        if (aOther.pPtr)
            aOther.pPtr->IncRefCount();
    }
    T* operator->() const { return pPtr; }
    ~BSTSmartPointer()
    {
        if (pPtr)
            pPtr->DecRefCount();
    }
    T* pPtr;
};

namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

namespace {
template <class Allocator>
struct FetchNavmeshInfo {
    BSTArray<BSNavmeshInfo*, Allocator>& rInfos;
};
}

namespace NavMeshArray {
template <class Functor>
struct NonDeletedWrapper {
    BSContainer::ForEachResult operator()(BSTSmartPointer<NavMesh>& aspNavmesh);
    Functor& rFunctor;
};
}

// src: PC_PDB_2019 0x140773a50
template <>
BSContainer::ForEachResult NavMeshArray::NonDeletedWrapper<FetchNavmeshInfo<BSTArrayHeapAllocator> >::operator()(BSTSmartPointer<NavMesh>& aspNavmesh)
{
    if (!aspNavmesh.pPtr->IsDeleted()) {
        BSTSmartPointer<BSNavmesh> spNavmesh(aspNavmesh);
        FetchNavmeshInfo<BSTArrayHeapAllocator>& rInfo = rFunctor;
        BSNavmeshInfo* pInfo = BSNavmesh_QNavmeshInfo(spNavmesh.pPtr);
        rInfo.rInfos.Add(pInfo);
    }
    return BSContainer::kContinue;
}
