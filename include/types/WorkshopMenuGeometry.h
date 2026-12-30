// WorkshopMenuGeometry: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include "NiPointer.h"
#include "types/SimpleAnimationGraphManagerHolder.h"

class NiNode;

class WorkshopMenuGeometry : public SimpleAnimationGraphManagerHolder, public BSIntrusiveRefCounted
{
public:
    virtual ~WorkshopMenuGeometry();
    void Update(float);
    void SetGeometryAlpha(const char *, float);

    NiPointer<NiNode> spdbGlass;   // 0x20
    NiPointer<NiNode> spDisplay3DRoot;   // 0x28
};   // 0x30
