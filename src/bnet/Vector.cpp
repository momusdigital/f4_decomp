// Functions of bnet/Vector in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <vector>
#include <new>
#include <string.h>
#include <memory>
#include <utility>
#include <type_traits>

// @f4 0x142628060
namespace ns_bnet_impl_Vector_unsigned_char_dtor {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_impl_Vector_unsigned_char_dtor(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_bnet_impl_Vector_unsigned_char_dtor

// @f4 0x142670dd0
namespace ns_bnet_impl_Vector_bnet_Entitlements_Item_dtor {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

struct Elem {
    uint64_t raw[0x518 / 8];
};

struct Vec {
    Elem* first;
    Elem* last;
    Elem* end;

    void bnet_impl_Vector_bnet_Entitlements_Item_dtor();
};

void bnet_Entitlements_Item_dtor(Elem* p);

// src: reasoned name (destroy and free element range)
void Vec::bnet_impl_Vector_bnet_Entitlements_Item_dtor() {
    Elem* p = first;
    if (p) {
        for (Elem* q = last; p != q; ++p) {
            if (p) {
                bnet_Entitlements_Item_dtor(p);
            }
        }
        bnet_impl_detail_ToValue_ctor_helper(first);
        first = 0;
        last = 0;
        end = 0;
    }
}
}   // namespace ns_bnet_impl_Vector_bnet_Entitlements_Item_dtor

// @f4 0x14268f7e0
namespace ns_bnet_impl_Vector_bnet_ElementNode_dtor {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_impl_Vector_bnet_ElementNode_dtor(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_bnet_impl_Vector_bnet_ElementNode_dtor

// @f4 0x14268f810
namespace ns_bnet_impl_Vector_bnet_VCCS_Catalog_Item_dtor {
extern void (*bnet_impl_detail_ToValue_ctor_helper_address)(void*);

struct Elem {
    uint64_t raw[0x4bd8 / 8];
};

struct Vec {
    Elem* first;
    Elem* last;
    Elem* end;

    void bnet_impl_Vector_bnet_VCCS_Catalog_Item_dtor();
};

void bnet_VCCS_Catalog_Item_dtor(Elem* p);

// src: reasoned name (destroy and free element range)
void Vec::bnet_impl_Vector_bnet_VCCS_Catalog_Item_dtor() {
    Elem* p = first;
    if (p) {
        for (Elem* q = last; p != q; ++p) {
            if (p) {
                bnet_VCCS_Catalog_Item_dtor(p);
            }
        }
        bnet_impl_detail_ToValue_ctor_helper_address(first);
        first = 0;
        last = 0;
        end = 0;
    }
}
}   // namespace ns_bnet_impl_Vector_bnet_VCCS_Catalog_Item_dtor
