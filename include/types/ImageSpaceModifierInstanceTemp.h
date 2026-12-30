// ImageSpaceModifierInstanceTemp: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/ImageSpaceModifierInstance.h"

class ImageSpaceModifierInstanceTemp : public ImageSpaceModifierInstance
{
public:
    virtual ~ImageSpaceModifierInstanceTemp();
    virtual void PrintInfo(char *);

    float fDuration;   // 0x28
};   // 0x30
