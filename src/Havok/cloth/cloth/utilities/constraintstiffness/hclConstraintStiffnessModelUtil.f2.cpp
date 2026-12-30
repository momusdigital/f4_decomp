// Functions of Havok/cloth/cloth/utilities/constraintstiffness/hclConstraintStiffnessModelUtil in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "havok_base.h"
#include <math.h>

// @f4 0x141dd9bb0  Havok/cloth/cloth/utilities/constraintstiffness/hclConstraintStiffnessModelUtil.cpp:19
enum hclConstraintSetType
{
};

class hclConstraintSet : public hkReferencedObject
{
 public:
    const char* m_name;     // hkStringPtr
    unsigned int m_type;    // hkEnum<hclConstraintSetType, unsigned int>
};

class hclConstraintStiffnessModelUtil
{
 public:
    enum Type
    {
        TYPE_0 = 0,
        TYPE_1 = 1,
        TYPE_2 = 2
    };

    static float getStiffness(hclConstraintSet const* constraintSet, Type stiffnessModel, int subStepIndex, int numSubSteps, float slowMotionFactor, float worldSteppingFactor);
};

// src: PC_PDB_2019 0x141dd9bb0
float hclConstraintStiffnessModelUtil::getStiffness(hclConstraintSet const* constraintSet, Type stiffnessModel, int subStepIndex, int numSubSteps, float slowMotionFactor, float worldSteppingFactor)
{
    if (stiffnessModel != TYPE_2)
    {
        return 1.0f;
    }

    if (numSubSteps == 1 && slowMotionFactor == 1.0f && worldSteppingFactor == 1.0f)
    {
        return 1.0f;
    }

    const float steps = (float)numSubSteps;
    float stiffness = powf(steps * slowMotionFactor * worldSteppingFactor, -1.725f);

    switch (constraintSet->m_type)
    {
    case 5:
    case 10:
        stiffness = (subStepIndex == numSubSteps - 1) ? 1.0f : 0.0f;
        break;
    case 8:
        stiffness = (float)(subStepIndex + 1) / steps;
        break;
    }
    return stiffness;
}
