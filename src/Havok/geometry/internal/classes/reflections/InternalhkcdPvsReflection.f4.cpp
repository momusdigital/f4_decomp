// Functions of Havok/geometry/internal/classes/reflections/InternalhkcdPvsReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141def170
namespace ns_hkcdStaticPvs_dtor {
// Havok: the potentially-visible-set data of a static scene.

// src: Havok (class name)
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;



// src: Havok (class name)
class hkcdStaticPvs {
public:
    // A six-byte record of the first array.
    struct Unk00Entry {
        uint16_t unk0;
        uint16_t unk2;
        uint16_t unk4;
    };

    // src: PC_PDB_2019 0x141def170
    ~hkcdStaticPvs();

    hkArray<Unk00Entry> unk00;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    hkArray<uint8_t> unk38;
    hkArray<uint16_t> unk48;
    hkArray<uint64_t> unk58;
};

// src: PC_PDB_2019 0x141def170
hkcdStaticPvs::~hkcdStaticPvs()
{
}
}   // namespace ns_hkcdStaticPvs_dtor
