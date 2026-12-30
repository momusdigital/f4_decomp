// Functions of Umbra/Quad in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include <xmmintrin.h>

// @f4 0x1428fbbf0
struct Umbra_Quad_ctor_Struct {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2c;
};

extern "C" Umbra_Quad_ctor_Struct* Umbra_Quad_ctor(Umbra_Quad_ctor_Struct* self, const Umbra_Quad_ctor_Struct* src)
{
    self->unk00 = src->unk00;
    self->unk04 = src->unk04;
    self->unk08 = src->unk08;
    self->unk0c = src->unk0c;
    self->unk10 = src->unk10;
    self->unk14 = src->unk14;
    self->unk18 = src->unk18;
    self->unk1c = src->unk1c;
    self->unk20 = src->unk20;
    self->unk24 = src->unk24;
    self->unk28 = src->unk28;
    self->unk2c = src->unk2c;
    return self;
}

// @f4 0x1428fbc40
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

extern "C" TargetStruct* Umbra_Quad_ctor_2(TargetStruct* self)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;
    self->unk18 = 0;
    self->unk20 = 0;
    self->unk28 = 0;

    return self;
}
