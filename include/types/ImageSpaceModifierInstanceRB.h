// ImageSpaceModifierInstanceRB: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/ImageSpaceModData.h"
#include "types/ImageSpaceModifierInstanceTemp.h"

class NiAVObject;
class NiPoint2;

class ImageSpaceModifierInstanceRB : public ImageSpaceModifierInstanceTemp
{
public:
    virtual ~ImageSpaceModifierInstanceRB();
    static ImageSpaceModifierInstanceRB *Trigger(float, float, float, float, float, const NiPoint2 &, float);
    static ImageSpaceModifierInstanceRB *Trigger(float, float, float, float, float, NiAVObject *, float);

    ImageSpaceModData kData;   // 0x30
};   // 0x80
