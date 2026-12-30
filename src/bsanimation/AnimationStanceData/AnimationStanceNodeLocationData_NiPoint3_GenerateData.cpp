#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiTransform.h"
#include "NiPoint3.h"
#include "NiAVObject.h"

extern const NiPoint3 NiPoint3_ZERO;   // NiPoint3::ZERO



// src: PC_PDB_2019 (AnimationStanceNodeLocationData<T>: one location per stance)
template <class T>
class AnimationStanceNodeLocationData
{
public:
    enum
    {
        STANCE_COUNT = 3
    };

    void GenerateData(const NiAVObject* apSkeleton, AnimationStanceNodeLocationData& arNodeLocationData) const;

    T NodeLocationArray[STANCE_COUNT];   // 0x00
};

// The node locations scaled by the skeleton's local scale (1 without a skeleton).
// src: PC_PDB_2019 0x1416b11a0
template <class T>
void AnimationStanceNodeLocationData<T>::GenerateData(const NiAVObject* apSkeleton,
                                                      AnimationStanceNodeLocationData& arNodeLocationData) const
{
    for (int i = 0; i < STANCE_COUNT; ++i)
    {
        const float fScale = apSkeleton ? apSkeleton->m_kLocal.m_fScale : 1.0f;
        const T& kLocation = NodeLocationArray[i];
        T& kResult = arNodeLocationData.NodeLocationArray[i];
        kResult = NiPoint3_ZERO + kLocation * fScale;
    }
}

template class AnimationStanceNodeLocationData<NiPoint3>;
