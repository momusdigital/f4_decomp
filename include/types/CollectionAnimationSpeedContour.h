// CollectionAnimationSpeedContour: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/AnimationSpeedContour.h"

class NiBinaryStream;

class CollectionAnimationSpeedContour : public AnimationSpeedContour
{
public:
    virtual ~CollectionAnimationSpeedContour();
    virtual void LoadBinaryImpl(NiBinaryStream &, const unsigned int);

    __declspec(align(8)) uint8_t ContourA[0x18];   // BSTArray<BSTSmartPointer<AnimationSpeedContour,BSTSmartPointerIntrusiveRefCount>,BSTArrayH, 0x58
    bool bDirectionCollection;   // 0x70
};   // 0x78
