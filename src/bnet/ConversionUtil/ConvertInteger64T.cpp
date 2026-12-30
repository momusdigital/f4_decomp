// Functions of bnet/ConversionUtil/ConvertInteger64T in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <ctype.h>
#include <windows.h>
#include <new>
#include <algorithm>
#include <utility>

// @f4 0x1426caff0
namespace ns_bnet_ConversionUtil_ConvertInteger64T_operator_call_OptionalT {
struct Reference { void *value; };
void bnet_ConversionUtil_ConvertInteger64T_operator_call_bool(void *a, void *b, void *c, bool flag);

void bnet_ConversionUtil_ConvertInteger64T_operator_call_OptionalT(void *a, Reference unused, void *c)
{
    bnet_ConversionUtil_ConvertInteger64T_operator_call_bool(a, unused.value, c, true);
}
}   // namespace ns_bnet_ConversionUtil_ConvertInteger64T_operator_call_OptionalT

// @f4 0x1426de890
namespace ns_bnet_ConversionUtil_ConvertInteger64T_operator_call_bool {
extern "C" int bnet_ElementNode_GetLongLong(void* self);
extern "C" void bnet_impl_detail_FixedString_format_512_0(void* self, const char* fmt, void* arg1, void* arg2);

struct Obj {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
};

extern "C" bool bnet_ConversionUtil_ConvertInteger64T_operator_call_bool(Obj* self, void* arg_rdx, void* arg_r8, uint8_t arg_r9b)
{
    if (bnet_ElementNode_GetLongLong(self->unk08) == 0) {
        return true;
    }
    if (arg_r9b == 0) {
        bnet_impl_detail_FixedString_format_512_0(self->unk18, "%s: \"%s\" not found in JSON", self->unk00, arg_rdx);
        uint64_t* p = static_cast<uint64_t*>(self->unk10);
        *p = 0x2000000000005ULL;
    }
    return false;
}
}   // namespace ns_bnet_ConversionUtil_ConvertInteger64T_operator_call_bool
