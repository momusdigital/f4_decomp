// Functions of bnet/UgcAuthor in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <new>
#include <utility>
#include <vector>

// @f4 0x142637660
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_UgcAuthor_dtor(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}

// @f4 0x1426a9a10
void bnet_impl_detail_FixedString_ctor_char_40(void* apThis);

void* bnet_UgcAuthor_ctor(void* apThis)
{
	bnet_impl_detail_FixedString_ctor_char_40(apThis);
	return apThis;
}

// @f4 0x1426b0830
// Returns its argument unchanged.
void* bnet_UgcAuthor_GetRefId(void* object)
{
    return object;
}
