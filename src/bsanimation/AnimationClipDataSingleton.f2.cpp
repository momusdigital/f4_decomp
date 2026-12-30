// Functions of bsanimation/AnimationClipDataSingleton in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <stdint.h>
#include "BSFixedString.h"
#include "types/ScrapHeap.h"

// @f4 0x141611750  bsanimation/AnimationClipDataSingleton.cpp:1086
namespace ns_AddDataToBoundAnimArray {
// src: PC_PDB_2019 (class names)
class NiPoint3 {
public:
    bool operator==(const NiPoint3& arPt) const { return x == arPt.x && y == arPt.y && z == arPt.z; }

    float x, y, z;
};

class NiQuaternion {
public:
    bool operator==(const NiQuaternion& arQ) const { return w == arQ.w && x == arQ.x && y == arQ.y && z == arQ.z; }

    float w, x, y, z;
};

extern const NiPoint3 NiPoint3_ZERO;      // NiPoint3::ZERO
extern const NiQuaternion NiQuaternion_IDENTITY;  // NiQuaternion::IDENTITY

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

// src: PC_PDB_2019 (class and member names).  Reasoned layout.
class BSScrapArrayAllocator {
public:
    void Deallocate();

    ScrapHeap* pAllocator;     // 00
    void* pBuffer;        // 08
    unsigned int uiCapacity;  // 10
};

template <class T>
class BSScrapArray : public BSScrapArrayAllocator {
public:
    unsigned int QSize() const { return uiSize; }
    T& operator[](unsigned int i) { return static_cast<T*>(pBuffer)[i]; }

    void Clear()
    {
        if (pBuffer) {
            Deallocate();
            uiSize = 0;
        }
    }

    unsigned int uiSize;  // 18
};

namespace {
    struct AnimBoundDataTemp;

    // The overload that takes the animation name as text.
    void BSTArray_Add_AnimBoundDataTemp(BSScrapArray<AnimBoundDataTemp>& arBoundAnimationDataA, const char* apAnimationName,
                       float aAnimLength, BSScrapArray<BSTTuple<float, NiPoint3> >& arTranslationA,
                       BSScrapArray<BSTTuple<float, NiQuaternion> >& arQuaternionA,
                       BSScrapArray<BSTTuple<float, BSFixedString> >& arEventA);

    // src: PC_PDB_2019 0x141611750
    void AddDataToBoundAnimArray(const BSFixedString& arAnimationName, float aAnimLength,
                                 BSScrapArray<BSTTuple<float, NiPoint3> >& arTranslationA,
                                 BSScrapArray<BSTTuple<float, NiQuaternion> >& arQuaternionA,
                                 BSScrapArray<BSTTuple<float, BSFixedString> >& arEventA,
                                 BSScrapArray<AnimBoundDataTemp>& arBoundAnimationDataA)
    {
        if (arTranslationA.QSize() == 1 && arTranslationA[0].second == NiPoint3_ZERO)
            arTranslationA.Clear();
        if (arQuaternionA.QSize() == 1 && arQuaternionA[0].second == NiQuaternion_IDENTITY)
            arQuaternionA.Clear();
        BSTArray_Add_AnimBoundDataTemp(arBoundAnimationDataA, arAnimationName.QString(), aAnimLength, arTranslationA, arQuaternionA,
                      arEventA);
    }
}
}   // namespace ns_AddDataToBoundAnimArray

// @f4 0x141612d80  bscore/bstarrayalg.inl:49
namespace ns_ArrayPartitionRecursive_BSFixedString_FirstObjectSortingFunctor {

template <class K, class V>
struct BSTTuple {
    K first;
    V second;
};

namespace TupleUtils {
    template <class K, class V>
    struct FirstObjectSortingFunctor {
        bool operator()(const BSTTuple<K, V>& value, const BSTTuple<K, V>& pivot) const {
            return value.first > pivot.first;
        }
    };
}

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
public:
    T& operator[](unsigned index) { return static_cast<T*>(this->data)[index]; }
};

extern void BSTArrayInternal_SwapElements(void* apBuffer1, void* apBuffer2, void* apBufferTemp, unsigned int aiElemSize);

template <class T, class F, class A>
unsigned ArrayPartitionRecursive(BSTArray<T, A>&, const F&, unsigned, unsigned);

typedef BSTTuple<float, BSFixedString> StringEntry;
typedef TupleUtils::FirstObjectSortingFunctor<float, BSFixedString> StringOrder;

template <>
// src: PC_PDB_2019 0x141612d80
unsigned ArrayPartitionRecursive(BSTArray<StringEntry, BSScrapArrayAllocator>& arArray,
                                 const StringOrder& arFunctor, unsigned aiLowIndex, unsigned aiHighIndex)
{
    unsigned left = aiLowIndex;
    const StringEntry& pivot = arArray[aiLowIndex];
    unsigned char temporary[sizeof(StringEntry)];
    unsigned last = aiHighIndex;
    while (left < last) {
        while (left < last && arFunctor(arArray[last], pivot))
            --last;
        while (left < last && !arFunctor(arArray[left], pivot))
            ++left;
        if (left < last)
            BSTArrayInternal_SwapElements(&arArray[left], &arArray[last], temporary, sizeof(temporary));
    }
    BSTArrayInternal_SwapElements(&arArray[aiLowIndex], &arArray[last], temporary, sizeof(temporary));
    return last;
}
}   // namespace ns_ArrayPartitionRecursive_BSFixedString_FirstObjectSortingFunctor

// @f4 0x141617170  gamebryo/corelibs/nimain/NiQuaternion.inl:141
// True when the four floats of both values are equal, compared in order.
// Written after the matched Skyrim SE source of a function with the same shape (skyrim_decomp, CC0).


// Private stand-in until include/ has the type; the field names are our own words.
struct Float4
{
    float x;
    float y;
    float z;
    float w;
};

bool NiQuaternion_operator_eq(const Float4& left, const Float4& right)
{
    return left.x == right.x && left.y == right.y && left.z == right.z && left.w == right.w;
}
