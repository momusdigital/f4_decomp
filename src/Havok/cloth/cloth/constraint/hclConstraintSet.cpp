// Functions of Havok/cloth/cloth/constraint/hclConstraintSet in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141f78270  Havok/cloth/cloth/constraint/hclConstraintSet.cpp:14
namespace ns_hclConstraintSet_ctor_hclConstraintSetType {
extern "C" void* hclConstraintSet_vftable;
extern "C" const char str_Unnamed[];
extern "C" void hkStringPtr_ctor_char(void* self, const char* name);

struct hclConstraintSet {
    void* vtable;
    uint32_t m_memSizeAndRefCount;
    uint32_t unk0c;
    uint64_t m_name;
    uint32_t m_type;
};

extern "C" hclConstraintSet* hclConstraintSet_ctor_hclConstraintSetType(hclConstraintSet* self, uint32_t type)
{
    self->m_memSizeAndRefCount = 0xFFFF0001;
    self->vtable = &hclConstraintSet_vftable;
    hkStringPtr_ctor_char(reinterpret_cast<uint8_t*>(self) + 0x10, str_Unnamed);
    self->m_type = type;
    return self;
}
}   // namespace ns_hclConstraintSet_ctor_hclConstraintSetType

// @f4 0x141f782c0  Havok/cloth/cloth/constraint/hclConstraintSet.cpp:19
namespace ns_hclConstraintSet_dtor {
struct hkStringPtr
{
	char data[0x8];
};

struct hclConstraintSet
{
	void** pVtable;
	char pad08[0x8];
	hkStringPtr m_name;
};
extern void* hclConstraintSet_vftable[];
void hkStringPtr_dtor(void* apThis);
extern void* hkBaseObject_vftable[];

void hclConstraintSet_dtor(hclConstraintSet* apThis)
{
	apThis->pVtable = hclConstraintSet_vftable;
	hkStringPtr_dtor(&apThis->m_name);
	apThis->pVtable = hkBaseObject_vftable;
}
}   // namespace ns_hclConstraintSet_dtor

// @f4 0x141f78300  Havok/cloth/cloth/constraint/hclConstraintSet.cpp:24
class hclConstraintSet;

int hclConstraintSet_createInstanceData(const hclConstraintSet*)
{
    return 0;
}

// @f4 0x141f78310  Havok/cloth/cloth/constraint/hclConstraintSet.cpp:34
unsigned char* hclConstraintSet_spuSupported(const void* context, unsigned char* value)
{
    *value = 0x1u;
    return value;
}

// @f4 0x141f78320  Havok/cloth/cloth/constraint/hclConstraintSet.cpp:29
class hclConstraintSet;

int hclConstraintSet_spuElfsSupported(const hclConstraintSet*)
{
    return 0;
}

// @f4 0x141f78330  Havok/cloth/cloth/constraint/hclConstraintSet.cpp:39
class hclConstraintSet;

// src: RTTI (slot 7 of hclConstraintSet's vtable, shared with 13 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void hclConstraintSet_getBufferUsage(hclConstraintSet* object)
{
}

// @f4 0x141f78340  Havok/cloth/cloth/constraint/hclConstraintSet.cpp:44
class hclConstraintSet;

// src: RTTI (slot 8 of hclConstraintSet's vtable, shared with 15 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void hclConstraintSet_getTransformSetUsage(hclConstraintSet* object)
{
}

// @f4 0x141f78350  Havok/common/base/types/hkBaseTypes.h:753
struct Self141f78350 {
    int value;
};

// src: reasoned - stores a dword and returns the object
Self141f78350* hkEnum_hclConstraintSetType_unsigned_int_ctor(Self141f78350* self, int value)
{
    self->value = value;
    return self;
}
