// Functions of bnet/VCCS/Catalog/LocalizationData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <vector>
#include <type_traits>
#include <cstdint>
#include <string.h>

// @f4 0x14268bd40
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

extern "C" TargetStruct* bnet_VCCS_Catalog_LocalizationData_ctor(TargetStruct* self)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;
    self->unk18 = 0;

    return self;
}

// @f4 0x14268c260
namespace ns_bnet_VCCS_Catalog_LocalizationData_FieldData_scalar_deleting_dtor {
void FreeDefaultAlignedAllocation(void* block);

extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* block); // frees vector storage

// A vector's three pointers.
struct Vector
{
    void Free()
    {
        if (first)
        {
            bnet_impl_detail_ToValue_ctor_helper(first);
            first = NULL;
            last = NULL;
            end = NULL;
        }
    }

    void* first; // 0x00
    void* last;  // 0x08
    void* end;   // 0x10
};

struct Object
{
    Object* bnet_VCCS_Catalog_LocalizationData_FieldData_scalar_deleting_dtor(uint32_t flags);

    Vector first;  // 0x00
    uint8_t          unk18[0x30];
    Vector second; // 0x48
};

// Deleting destructor: frees both vectors, then the object when bit 0 is set.
Object* Object::bnet_VCCS_Catalog_LocalizationData_FieldData_scalar_deleting_dtor(uint32_t flags)
{
    second.Free();
    first.Free();
    if (flags & 1)
    {
        FreeDefaultAlignedAllocation(this);
    }
    return this;
}
}   // namespace ns_bnet_VCCS_Catalog_LocalizationData_FieldData_scalar_deleting_dtor

// @f4 0x14268f5c0
namespace ns_bnet_VCCS_Catalog_LocalizationData_ctor_2 {

void* bnet_impl_FixedVector_operator_assign_Catalog(void* arg1, void* arg2);

struct Storage {
	Storage() { first = 0; last = 0; end = 0; }
	~Storage();

	void* first;
	void* last;
	void* end;
};

struct Vector : Storage {
	__forceinline Vector(void* arg2) : size(0) { bnet_impl_FixedVector_operator_assign_Catalog(this, arg2); }

	void* size;
};

struct Object {
	__forceinline Object(void* arg2) : vector(arg2) {}

	Vector vector;
};

void* bnet_VCCS_Catalog_LocalizationData_ctor_2(void* arg1, void* arg2)
{
	static_cast<Object*>(arg1)->Object::Object(arg2);
	return arg1;
}

}   // namespace ns_bnet_VCCS_Catalog_LocalizationData_ctor_2
