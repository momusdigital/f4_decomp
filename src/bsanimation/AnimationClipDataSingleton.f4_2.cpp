// Functions of bsanimation/AnimationClipDataSingleton in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <utility>
#include <intrin.h>
#include "NiPoint3.h"
#include "shared/NiQuaternion.h"

// @f4 0x141613660  bscore/BSTArray.inl:1408
class BSFixedString;
extern void BSFixedString_ctor_char(BSFixedString*, const char*);
extern void BSTArrayBase_ctor(BSTArrayBase*);

class BSFixedString {
    const char* data;
public:
    explicit BSFixedString(const char* name) { BSFixedString_ctor_char(this, name); }
};

class ScrapHeap;
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    unsigned uiAllocSize;
    BSScrapArrayAllocator() : pScrapHeap(0), pBuffer(0), uiAllocSize(0) {}
};

template<class T, class A>
class BSTArray : public A, public BSTArrayBase {
    template<class P0, class P1, class P2, class P3, class P4>
    void ConstructItems(unsigned, unsigned, P0, P1, P2, P3, P4);
public:
    BSTArray() { BSTArrayBase_ctor(this); }
};

template<class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    void Swap(BSScrapArray& other) {
        std::swap(this->size, other.size);
        std::swap(this->pScrapHeap, other.pScrapHeap);
        std::swap(this->pBuffer, other.pBuffer);
        std::swap(this->uiAllocSize, other.uiAllocSize);
    }
};

template<class K, class V> struct BSTTuple;

namespace {
typedef BSScrapArray<BSTTuple<float, NiPoint3> > Translations;
typedef BSScrapArray<BSTTuple<float, NiQuaternion> > Rotations;
typedef BSScrapArray<BSTTuple<float, BSFixedString> > Events;

struct AnimBoundDataTemp {
    BSFixedString name;
    float duration;
    Translations translations;
    Rotations rotations;
    Events events;

    AnimBoundDataTemp(const char* clipName, float clipDuration, Translations& positions,
                      Rotations& orientations, Events& annotations)
        : name(clipName), duration(clipDuration) {
        translations.Swap(positions);
        rotations.Swap(orientations);
        events.Swap(annotations);
    }
};
}

template<> template<>
// src: PC_PDB_2019 0x141613660
void BSTArray<AnimBoundDataTemp, BSScrapArrayAllocator>::ConstructItems<
    const char*, float, Translations&, Rotations&, Events&>(
        unsigned aiStartIndex, unsigned aiCount, const char* aP0, float aP1,
        Translations& aP2, Rotations& aP3, Events& aP4)
{
    AnimBoundDataTemp* next = static_cast<AnimBoundDataTemp*>(pBuffer) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) AnimBoundDataTemp(aP0, aP1, aP2, aP3, aP4);
}
