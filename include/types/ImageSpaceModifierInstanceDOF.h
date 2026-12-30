// ImageSpaceModifierInstanceDOF: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/ImageSpaceModData.h"
#include "types/ImageSpaceModifierInstanceTemp.h"

class NiAVObject;

class ImageSpaceModifierInstanceDOF : public ImageSpaceModifierInstanceTemp
{
public:
    virtual ~ImageSpaceModifierInstanceDOF();
    virtual void PrintInfo(char *);
    static ImageSpaceModifierInstanceDOF *Trigger(NiAVObject *, int, float, float);
    static ImageSpaceModifierInstanceDOF *Trigger(float, float, float, float, int, float, float);

    ImageSpaceModData kData;   // 0x30
};   // 0x80
