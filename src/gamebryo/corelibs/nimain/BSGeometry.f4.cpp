// Functions of gamebryo/corelibs/nimain/BSGeometry in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include <intrin.h>
#include "NiPointer.h"
#include "NiAVObject.h"
#include "types/NiProperty.h"

// @f4 0x141bb0ca0  gamebryo/corelibs/nimain/BSGeometry.cpp:75




class BSGeometry : public NiAVObject
{
public:
    virtual ~BSGeometry();

    float kModelBound[4];
    NiPointer<NiProperty> spProperties[2];
    NiPointer<NiRefObject> spSkinInstance;
};

// src: PC_PDB_2019 0x141bb0ca0
BSGeometry::~BSGeometry()
{
}
