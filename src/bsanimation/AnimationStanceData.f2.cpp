// Functions of bsanimation/AnimationStanceData in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include "NiTransform.h"
#include "NiPointer.h"
#include "NiObjectNET.h"
#include "NiAVObject.h"
#include "shared/NiQuaternion.h"
#include "types/AnimationBoneTransform.h"
#include "types/NiTimeController.h"
#include "types/NiExtraDataContainer.h"
#include "types/NiNode.h"

// @f4 0x1416ae1d0  bsanimation/AnimationStanceData.cpp:79
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS







namespace AnimationStanceDataUtils
{
// src: PC_PDB_2019 0x1416ae1d0
void TransformData(const AnimationBoneTransform& arInput, const NiAVObject* apSkeleton,
                   const NiPoint3& arOffset, NiPoint3& arOutput)
{
    if (NiPoint3::ZERO == arOffset)
    {
        const float scale = apSkeleton ? apSkeleton->m_kLocal.m_fScale : 1.0f;
        arOutput = arInput.Translation * scale;
    }
    else
    {
        NiMatrix3 rotation;
        arInput.Rotation.ToRotation(rotation);
        const float scale = apSkeleton ? apSkeleton->m_kLocal.m_fScale : 1.0f;
        NiPoint3 transformedOffset = rotation * arOffset;
        NiPoint3 scaledTranslation = arInput.Translation * scale;  // Q14: Keep a separate accumulator for X and Y.
        scaledTranslation.x += transformedOffset.x;  // Q14: Accumulate into the scaled X component for register allocation.
        scaledTranslation.y += transformedOffset.y;  // Q14: Accumulate into the scaled Y component for register allocation.
        transformedOffset.z += scaledTranslation.z;  // Q14: Accumulate into the rotated Z component for register allocation.
        arOutput = NiPoint3(scaledTranslation.x, scaledTranslation.y, transformedOffset.z);  // Q14: Combine the separately accumulated components.
    }
}
}
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
