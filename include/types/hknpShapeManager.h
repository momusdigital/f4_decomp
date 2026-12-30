// hknpShapeManager: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkBool.h"

class hkBool;
class hknpBody;
class hknpWorld;

class hknpShapeManager
{
public:
    void registerBodyWithMutableShape(hknpBody &);
    void deregisterBodyWithMutableShape(hknpBody &);
    hkBool isAnyShapeMutated() const;
    void processMutatedShapes(hknpWorld *);

    __declspec(align(8)) uint8_t m_mutableShapeInfos[0x10];   // hkArray<hknpShapeManager::MutableShapeInfo *,hkContainerHeapAllocator>, 0x0
    __declspec(align(8)) uint8_t m_freeMutableShapeInfos[0x10];   // hkArray<hknpShapeManager::MutableShapeInfo *,hkContainerHeapAllocator>, 0x10
    hkBool m_isAnyShapeMutated;   // 0x20
};   // 0x28
