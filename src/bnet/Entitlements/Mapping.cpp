// Functions of bnet/Entitlements/Mapping in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <utility>
#include <vector>

// @f4 0x1426cf2b0
struct Object {
    char pad00[0x728];
    void* extra;  // 728
};
void bnet_EntitlementsType_BaseMapping_ctor_2(Object* object, Object* other);

// Copies through bnet_EntitlementsType_BaseMapping_ctor_2, then the pointer at +0x728.
Object* bnet_Entitlements_Mapping_ctor(Object* object, Object* other)
{
    bnet_EntitlementsType_BaseMapping_ctor_2(object, other);
    object->extra = other->extra;
    return object;
}

// @f4 0x1426cf2f0
void bnet_EntitlementsType_BaseMapping_ctor(void* apThis);

void* bnet_Entitlements_Mapping_ctor_2(void* apThis)
{
	bnet_EntitlementsType_BaseMapping_ctor(apThis);
	return apThis;
}
