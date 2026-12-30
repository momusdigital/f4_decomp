// BSFaceGenMorphDataHair: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BSFaceGenMorphData.h"

class BSTriShape;
class NiRTTI;

class BSFaceGenMorphDataHair : public BSFaceGenMorphData
{
public:
    virtual ~BSFaceGenMorphDataHair();
    virtual const NiRTTI *GetRTTI() const;
    void ApplyMorph(BSTriShape *, float);

    unsigned int uiHairMorphIndex;   // 0x18
};   // 0x20
