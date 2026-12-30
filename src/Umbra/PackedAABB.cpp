// Functions of Umbra/PackedAABB in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>

// @f4 0x1428a4260
namespace ns_Umbra_PackedAABB_getMnx {
struct UnkObject {
    uint16_t unk00;
    uint16_t unk02;
};

unsigned int Umbra_PackedAABB_getMnx(UnkObject* self) {
    return self->unk02;
}
}   // namespace ns_Umbra_PackedAABB_getMnx

// @f4 0x1428a4270
namespace ns_Umbra_PackedAABB_getMny {
struct UnkObject {
    uint16_t unk00;
};

unsigned int Umbra_PackedAABB_getMny(UnkObject* self) {
    return self->unk00;
}
}   // namespace ns_Umbra_PackedAABB_getMny

// @f4 0x1428a4280
namespace ns_Umbra_PackedAABB_getMnz {
// The object this accessor reads from; the 16-bit value it returns sits at 0x06.
struct Rec {
    uint32_t unk00;   // 0x00
    uint16_t unk04;   // 0x04
    uint16_t unk06;   // 0x06
};

uint16_t Umbra_PackedAABB_getMnz(Rec* self)
{
    return self->unk06;
}
}   // namespace ns_Umbra_PackedAABB_getMnz

// @f4 0x1428a4290
namespace ns_Umbra_PackedAABB_getMxx {
// The object this accessor reads from; the 16-bit value it returns sits at 0x04.
struct Rec {
    uint32_t unk00;   // 0x00
    uint16_t unk04;   // 0x04
};

uint16_t Umbra_PackedAABB_getMxx(Rec* self)
{
    return self->unk04;
}
}   // namespace ns_Umbra_PackedAABB_getMxx

// @f4 0x1428a42a0
namespace ns_Umbra_PackedAABB_getMxy {
struct UnkObject {
    uint64_t unk00;
    uint16_t unk08;
    uint16_t unk0A;
};

unsigned int Umbra_PackedAABB_getMxy(UnkObject* self) {
    return self->unk0A;
}
}   // namespace ns_Umbra_PackedAABB_getMxy

// @f4 0x1428a42b0
namespace ns_Umbra_PackedAABB_getMxz {
// The object this accessor reads from; the 16-bit value it returns sits at 0x08.
struct Rec {
    uint64_t unk00;   // 0x00
    uint16_t unk08;   // 0x08
};

uint16_t Umbra_PackedAABB_getMxz(Rec* self)
{
    return self->unk08;
}
}   // namespace ns_Umbra_PackedAABB_getMxz
