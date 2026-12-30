// BSTransCon: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/NiMultiTargetTransformController.h"

class NiAVObject;

class BSTransCon : public NiMultiTargetTransformController
{
public:
    virtual ~BSTransCon();
    void UpdateTarget(unsigned short, float);
    void UpdateAllButTarget(float, bool);
    void RemoveControlledItems(NiAVObject *);
    void RemoveTreadControlledItems(NiAVObject *);
};   // 0x60
