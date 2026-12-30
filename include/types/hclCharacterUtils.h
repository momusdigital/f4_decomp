// hclCharacterUtils: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hclClothInstance;
class hclClothState;
class hclSimClothInstance;
class hkBitField;
class hkBool;
class hkQsTransformf;
class hkTransformf;

class hclCharacterUtils
{
public:
    static void repositionPerInstanceCollidables(hclClothInstance *, hclSimClothInstance *);
    static void repositionPerInstanceCollidables(hclClothInstance *);
    static void transferMotionPrevBufferOnly(hclSimClothInstance *, hkQsTransformf &, hkQsTransformf &, float, float);
    static void resetPreviousTransferMotionTransform(hclClothInstance *, hclSimClothInstance *);
    static void resetPreviousTransferMotionTransform(hclSimClothInstance *, hkTransformf &);
    static void teleport(hclSimClothInstance *, const hkQsTransformf &, const hkQsTransformf &, hkBool);
    static void teleport(hclClothInstance *, const hkQsTransformf &, const hkQsTransformf &, hkQsTransformf &, hkBool);
    static hkBool getTransformSetTransformUsage(const hclClothState *, unsigned int, hkBitField &, hkBitField &, hkBitField &);
    static hkBool getTransformSetTransformUsage(hclClothInstance *, unsigned int, hkBitField &, hkBitField &, hkBitField &);
    static void _calculateWorldDelta(const hkQsTransformf &, const hkQsTransformf &, hkQsTransformf &);
    static void _calculateWorldDelta(hkQsTransformf &, hkQsTransformf &, float, float, hkQsTransformf &);
    static void _teleport(hclSimClothInstance *, hkQsTransformf &, hkBool);

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static void transferMotion(hclSimClothInstance *, hkQsTransformf &, hkQsTransformf &, float, float);
    static void transferMotion(hclClothInstance *, hkQsTransformf &, hkQsTransformf &, float, float);
};   // 0x1
