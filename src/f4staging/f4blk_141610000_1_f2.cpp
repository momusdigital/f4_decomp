// src/f4staging/f4blk_141610000_1_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"


// @f4 0x141611750
namespace f4m_141611750 {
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

extern const NiPoint3 DAT_145c08da0;      // NiPoint3::ZERO
extern const NiQuaternion DAT_143848c00;  // NiQuaternion::IDENTITY

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

// src: PC_PDB_2019 (class and member names).  Reasoned layout.
class BSScrapArrayAllocator {
public:
    void Deallocate();

    void* pAllocator;     // 00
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
    void FUN_141612c90(BSScrapArray<AnimBoundDataTemp>& arBoundAnimationDataA, const char* apAnimationName,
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
        if (arTranslationA.QSize() == 1 && arTranslationA[0].second == DAT_145c08da0)
            arTranslationA.Clear();
        if (arQuaternionA.QSize() == 1 && arQuaternionA[0].second == DAT_143848c00)
            arQuaternionA.Clear();
        FUN_141612c90(arBoundAnimationDataA, arAnimationName.QString(), aAnimLength, arTranslationA, arQuaternionA,
                      arEventA);
    }
}
}   // namespace f4m_141611750
