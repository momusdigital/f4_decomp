// Functions of bnet/ConversionUtil/ConvertUnsignedInteger64T in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <algorithm>
#include <utility>
#include <stdlib.h>
#include <new>

// @f4 0x1426dea10
namespace ns_bnet_ConversionUtil_ConvertUnsignedInteger64T_operator_call_bool {
// Reads one named value out of a JSON object and records a diagnostic on failure.
// The context pointer is forwarded to the lookup helper.

int bnet_ElementNode_GetUnsignedLongLong(void* value, const char* name, void* context);
void bnet_impl_detail_FixedString_format_512_0(void* errorLog, const char* format, const char* owner, const char* name);

struct JSONField
{
    const char* owner;   // 0x00
    void* value;         // 0x08
    uint64_t* result;    // 0x10
    void* errorLog;      // 0x18
};

bool bnet_ConversionUtil_ConvertUnsignedInteger64T_operator_call_bool(JSONField* field, const char* name, void* context, bool optional, bool allowNull)
{
    int status = bnet_ElementNode_GetUnsignedLongLong(field->value, name, context);
    if (status == 0)
        return true;
    if (status == 0x22) {
        if (!allowNull) {
            bnet_impl_detail_FixedString_format_512_0(field->errorLog, "%s: \"%s\" was null in JSON", field->owner, name);
            *field->result = 0x2000000000006;
        }
    } else if (!optional) {
        if (status == 0x21) {
            bnet_impl_detail_FixedString_format_512_0(field->errorLog, "%s: \"%s\" not found in JSON", field->owner, name);
            *field->result = 0x2000000000005;
        } else {
            bnet_impl_detail_FixedString_format_512_0(field->errorLog, "%s: \"%s\" was invalid in JSON", field->owner, name);
            *field->result = 0x2000000000006;
        }
    }
    return false;
}
}   // namespace ns_bnet_ConversionUtil_ConvertUnsignedInteger64T_operator_call_bool

// @f4 0x1426e1a50
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

extern "C" TargetStruct* bnet_ConversionUtil_ConvertUnsignedInteger64T_ctor(TargetStruct* self, void* arg1, void* arg2, uint64_t arg3, void* arg4)
{
    self->unk00 = reinterpret_cast<uint64_t>(arg1);
    self->unk08 = reinterpret_cast<uint64_t>(arg2);
    self->unk10 = arg3;
    self->unk18 = reinterpret_cast<uint64_t>(arg4);

    return self;
}

// @f4 0x1426e1b10
void* bnet_ConversionUtil_ConvertUnsignedInteger64T_operator_call_bool(void* a, void* b, void* c, void* d, bool flag);

// Calls bnet_ConversionUtil_ConvertUnsignedInteger64T_operator_call_bool with a null fourth argument and the flag clear.
void* bnet_ConversionUtil_ConvertUnsignedInteger64T_operator_call(void* a, void* b, void* c)
{
    return bnet_ConversionUtil_ConvertUnsignedInteger64T_operator_call_bool(a, b, c, 0, false);
}
