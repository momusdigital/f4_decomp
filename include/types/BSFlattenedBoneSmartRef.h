// BSFlattenedBoneSmartRef: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BSFlattenedBoneRef.h"

class NiMatrix3;
class NiPoint3;

class BSFlattenedBoneSmartRef
{
public:
    const NiPoint3 &GetWorldTranslate() const;
    const NiMatrix3 &GetWorldRotate() const;
    void IncRef();
    void ClearRef();

    BSFlattenedBoneRef BaseRef;   // 0x0
};   // 0x10
