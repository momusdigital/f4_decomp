// Functions of shared/misc/VatsEffectControl in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <intrin.h>
#include "NiPointer.h"
#include "NiAVObject.h"
#include "shared/BSTArrayIteratorBase.h"

// @f4 0x1401e9a50  shared/misc/VatsEffectControl.cpp:412
namespace ns_VatsEffectControl_EnableVatsSegments {



class BSFixedString;
extern void BSFixedString_dtor(BSFixedString*) throw();
class BSFixedString {
    const char* entry;
public:
    ~BSFixedString() { BSFixedString_dtor(this); }
};

class SegmentMap;
extern void BSTScatterTableBase_dtor_uint_BSFixedString(SegmentMap*) throw();
class SegmentMap {
    unsigned char tableState[40];
public:
    ~SegmentMap() { BSTScatterTableBase_dtor_uint_BSFixedString(this); }
};

struct NamedSegment {
    unsigned char state[8];
    SegmentMap segment;
    BSFixedString name;
};

extern void BSTArrayBase_ctor(BSTArrayBase*) throw();
extern void BSTArrayBase_dtor(BSTArrayBase*) throw();
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, void*, unsigned int, unsigned int) throw();
extern bool BSTArrayBase_SetAllocSize(BSTArrayBase*, void*, unsigned int, unsigned int, unsigned int) throw();
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];

struct ArrayFunctor {
    const void** vtable;
    void* allocator;
};


template <class T>
struct BSTArrayIterator : BSTArrayIteratorBase {
    BSTArrayIterator(T* apItem) : pItem(apItem) {}
    T& operator*() const { return *pItem; }
    bool operator!=(T* apOther) const { return pItem != apOther; }
    BSTArrayIterator& operator++() {
        ++pItem;
        return *this;
    }
    T* pItem;
};

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    BSScrapArray(unsigned int auiReserve) {
        heap = 0;
        data = 0;
        capacity = 0;
        BSTArrayBase_ctor(this);
        ArrayFunctor functor = {BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, this};
        BSTArrayBase_InitialReserve(this, &functor, auiReserve, sizeof(T));
    }
    ~BSScrapArray() {
        if (data) {
            T* p = static_cast<T*>(data);
            if (size) {
                unsigned __int64 n = size;
                do {
                    p->~T();
                    ++p;
                } while (--n);
            }
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
    BSTArrayIterator<T> begin() const {
        T* p = static_cast<T*>(data);
        if (!size)
            p = 0;
        return p;
    }
    T* end() const {
        if (!size)
            return 0;
        return static_cast<T*>(data) + size;
    }
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    __forceinline void clear() {
        if (data) {
            unsigned int n = size;
            T* p = static_cast<T*>(data);
            for (unsigned int i = 0; i < n; ++i, ++p)
                p->~T();
            size = 0;
        }
    }
    void SetAllocSize(unsigned int auiNewAllocSize) {
        ArrayFunctor functor = {BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable, this};
        BSTArrayBase_SetAllocSize(this, &functor, capacity, auiNewAllocSize, sizeof(T));
    }
};

class VatsEffectTarget {
public:
    struct GeometrySegmentState {
        NiPointer<NiRefObject> spGeometry;
        NamedSegment segment;
    };

    volatile long refCount;
    char pad008[0x70 - 8];
    BSTArray<GeometrySegmentState> GeometrySegments;
    char pad088[0xa0 - 0x88];
    bool bHighlighted;
};

typedef BSScrapArray<NiPointer<NiAVObject> > SegmentArray;

struct CollectSegmentsFunctor {
    SegmentArray* pTargetSegmentData;
};
extern int BSVisit_TraverseScenegraphGeometries_lambda_5eba1d33(NiAVObject* apObject, CollectSegmentsFunctor& arFunctor);

struct EnableSegmentFunctor {
    VatsEffectTarget* pTarget;
    BSTArray<VatsEffectTarget::GeometrySegmentState>* pSegments;
    unsigned int* puidrawCount;
};
extern int VatsEffectControl_lambda_8cc7e57c_operator_call(EnableSegmentFunctor* apThis, NiPointer<NiAVObject>& arObject);

class VatsEffectControl {
    static unsigned int EnableVatsSegments(VatsEffectTarget& arTarget, NiAVObject& arCurrentObject);
};

// src: PC_PDB_2019 0x1401e9a50
unsigned int VatsEffectControl::EnableVatsSegments(VatsEffectTarget& arTarget, NiAVObject& arCurrentObject) {
    unsigned int uidrawCount = 0;
    SegmentArray targetSegmentData(4);
    CollectSegmentsFunctor collect = {&targetSegmentData};
    BSVisit_TraverseScenegraphGeometries_lambda_5eba1d33(&arCurrentObject, collect);
    BSTArray<VatsEffectTarget::GeometrySegmentState>& segments = arTarget.GeometrySegments;
    segments.clear();
    if (arTarget.bHighlighted)
        segments.SetAllocSize(targetSegmentData.size);
    EnableSegmentFunctor enable = {&arTarget, &segments, &uidrawCount};
    BSTArrayIterator<NiPointer<NiAVObject> > it = targetSegmentData.begin();
    NiPointer<NiAVObject>* end = targetSegmentData.end();
    for (; it != end; ++it) {
        if (VatsEffectControl_lambda_8cc7e57c_operator_call(&enable, *it) != 1)
            break;
    }
    return uidrawCount;
}
}   // namespace ns_VatsEffectControl_EnableVatsSegments
