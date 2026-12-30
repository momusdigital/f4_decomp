// Functions of bnet/BeamUserData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <memory>
#include <new>

// @f4 0x1426c02a0
namespace ns_bnet_BeamUserData_MoveAccessToken {
struct Object;

void bnet_impl_detail_FixedString_ctor_char_1100(Object* destination, const Object* source, void* unk3, void* unk4, uint32_t flags); // base copy

struct Object
{
    Object* bnet_BeamUserData_MoveAccessToken(Object* destination, void* unk3, void* unk4) const;

    uint8_t  unk000[0x470];
    uint32_t unk470; // 0x470
};

// Copies this object into the destination: the base part, then the field at 0x470.
Object* Object::bnet_BeamUserData_MoveAccessToken(Object* destination, void* unk3, void* unk4) const
{
    bnet_impl_detail_FixedString_ctor_char_1100(destination, this, unk3, unk4, 0);
    destination->unk470 = unk470;
    return destination;
}
}   // namespace ns_bnet_BeamUserData_MoveAccessToken

// @f4 0x1426c0440
namespace ns_bnet_BeamUserData_MoveUserId {
struct Object {
    char pad00[0x478];
    char member[1];  // 478
};
void bnet_impl_detail_FixedString_ctor_char_40(void* result, void* member, void* a, void* b, uint32_t c);

// Builds the result from the member at +0x478.
void* bnet_BeamUserData_MoveUserId(Object* object, void* result, void* a, void* b)
{
    bnet_impl_detail_FixedString_ctor_char_40(result, object->member, a, b, 0);
    return result;
}
}   // namespace ns_bnet_BeamUserData_MoveUserId

// @f4 0x1426c0470
namespace ns_bnet_BeamUserData_MoveUsername {
struct Object {
    char pad00[0x4c0];
    char member[1];  // 4C0
};
void bnet_impl_detail_FixedString_ctor_char_64(void* result, void* member, void* a, void* b, uint32_t c);

// Builds the result from the member at +0x4c0.
void* bnet_BeamUserData_MoveUsername(Object* object, void* result, void* a, void* b)
{
    bnet_impl_detail_FixedString_ctor_char_64(result, object->member, a, b, 0);
    return result;
}
}   // namespace ns_bnet_BeamUserData_MoveUsername

// @f4 0x1426c6120
extern uint64_t (*bnet_impl_detail_ToValue_ctor_helper)(uint64_t);

void bnet_BeamUserData_dtor(uint64_t arg1)
{
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arg1 + 0x4c0);
    if (!(value131 == 0)) {
        bnet_impl_detail_ToValue_ctor_helper(value131);
        *reinterpret_cast<uint64_t*>(arg1 + 0x4c0) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x4c8) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x4d0) = static_cast<uint64_t>(0);
    }
    const uint64_t value541 = *reinterpret_cast<const uint64_t*>(arg1 + 0x478);
    if (!(value541 == 0)) {
        bnet_impl_detail_ToValue_ctor_helper(value541);
        *reinterpret_cast<uint64_t*>(arg1 + 0x478) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x480) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x488) = static_cast<uint64_t>(0);
    }
    const uint64_t value931 = *reinterpret_cast<const uint64_t*>(arg1);
    if (!(value931 == 0)) {
        bnet_impl_detail_ToValue_ctor_helper(value931);
        *reinterpret_cast<uint64_t*>(arg1) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x10) = static_cast<uint64_t>(0);
    }
}
