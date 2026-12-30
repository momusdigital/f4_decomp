// Functions of bnet/ConversionUtil/ConvertDoubleT in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <algorithm>
#include <utility>

// @f4 0x1426de7d0
// Reads one named value out of a JSON object and records a diagnostic on failure.
// The context pointer is forwarded to the lookup helper.

int bnet_ElementNode_GetDouble(void* value, const char* name, void* context);
void bnet_impl_detail_FixedString_format_512_0(void* errorLog, const char* format, const char* owner, const char* name);

struct JSONField
{
    const char* owner;   // 0x00
    void* value;         // 0x08
    uint64_t* result;    // 0x10
    void* errorLog;      // 0x18
};

bool bnet_ConversionUtil_ConvertDoubleT_operator_call(JSONField* field, const char* name, void* context, bool optional, bool allowNull)
{
    int status = bnet_ElementNode_GetDouble(field->value, name, context);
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
