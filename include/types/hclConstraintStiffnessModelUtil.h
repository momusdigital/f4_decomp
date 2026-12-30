// hclConstraintStiffnessModelUtil: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hclClothInstance;
class hclConstraintSet;
class hclSimClothInstance;

class hclConstraintStiffnessModelUtil
{
public:
    // src: PC_PDB_2019
    enum Type
    {
        NONE = 1,
        DEFAULT,
        CUSTOM,
    };

    static float getStiffness(const hclConstraintSet *, int, int, int, float, float);
    static void setStiffnessModel(hclClothInstance *, int, float, float);
    static void setStiffnessModel(hclSimClothInstance *, int, float, float);
};   // 0x1
