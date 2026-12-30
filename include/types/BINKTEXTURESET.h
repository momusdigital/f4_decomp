// BINKTEXTURESET: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "NiPointer.h"

class BSTriShape;

struct BINKTEXTURESET
{
public:
    unsigned int pixel_size;   // 0x0
    unsigned int width;   // 0x4
    unsigned int height;   // 0x8
    unsigned int texture_count;   // 0xc
    int lin_texture;   // 0x10
    unsigned int pitch;   // 0x14
    unsigned int total_textures;   // 0x18
    unsigned int textures_across;   // 0x1c
    unsigned int textures_down;   // 0x20
    unsigned int remnant_width;   // 0x24
    unsigned int remnant_height;   // 0x28
    unsigned int remnant_input_width;   // 0x2c
    unsigned int remnant_input_height;   // 0x30
    unsigned int maximum_texture_size;   // 0x34
    void **d3d_textures;   // 0x38
    BSTArray<NiPointer<BSTriShape>,BSTArrayHeapAllocator> ShapesA;   // 0x40
    void *texture;   // BSGraphics::Texture *, 0x58
};   // 0x60
