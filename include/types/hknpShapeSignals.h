// hknpShapeSignals: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkClass;
class hknpShapeSignals
{
public:
    __declspec(align(8)) uint8_t m_shapeMutated[0x8];   // hknpShapeSignals::ShapeMutatedSignal, 0x0
    __declspec(align(8)) uint8_t m_shapeDestroyed[0x8];   // hknpShapeSignals::ShapeDestroyedSignal, 0x8

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const hkClass &staticClass();
};   // 0x10
