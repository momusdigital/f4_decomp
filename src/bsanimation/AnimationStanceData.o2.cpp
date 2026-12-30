// Functions of bsanimation/AnimationStanceData in the original source (src: PDB 1.10.155).
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_AnimationStanceData
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "hkPlanarPrelude.h"
extern "C" __declspec(align(16)) const int HK_MASKTOCMP_F[16 * 4];

// @f4 0x1416adec0  bsanimation/AnimationStanceData.cpp:41
#pragma push_macro("HK_MASKTOCMP_F")
#pragma push_macro("g_vectorfConstants")
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_AnimationStanceData

#define g_vectorfConstants g_vectorfConstants_2
#undef g_vectorfConstants

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    struct ConstIterator {
        const T* item;
        ConstIterator(const T* item = nullptr) : item(item) {}
        bool operator!=(ConstIterator other) const { return item != other.item; }
        const T& operator*() const { return *item; }
        ConstIterator& operator++() { ++item; return *this; }
    };

    ConstIterator begin() const {
        ConstIterator first;
        if (this->size)
            first.item = static_cast<const T*>(this->data);
        return first;
    }

    ConstIterator end() const {
        return this->size ? static_cast<const T*>(this->data) + this->size : nullptr;
    }
};


struct NiQuaternion {
    float w;
    float x;
    float y;
    float z;

    void Set(const hkQuaternionf& rotation) {
        x = rotation.m_vec(0);
        y = rotation.m_vec(1);
        z = rotation.m_vec(2);
        w = rotation.m_vec(3);
    }
};

struct AnimationBoneTransformData {
    BSTArray<hkQsTransformf> transforms;
};

struct AnimationBoneTransform {
    NiQuaternion rotation;
    NiPoint3 translation;
};

namespace AnimationStanceDataUtils {
// src: PC_PDB_2019 0x1416adec0
void ConvertTransformData(const AnimationBoneTransformData& arTransformData, AnimationBoneTransform& arTransform)
{
    hkQsTransformf transform;
    transform.setIdentity();
    auto bone = arTransformData.transforms.begin();
    const auto end = arTransformData.transforms.end();
    for (; bone != end; ++bone)
        transform.setMulEq(*bone);

    const hkVector4f& translation = transform.getTranslation();
    arTransform.translation.x = translation.getComponent(0).getReal();
    arTransform.translation.y = translation.getComponent(1).getReal();
    arTransform.translation.z = translation.getComponent(2).getReal();
    arTransform.rotation.Set(transform.getRotation());
}
}
#pragma pop_macro("HK_MASKTOCMP_F")
#pragma pop_macro("g_vectorfConstants")
