// Functions of bnet/ConversionUtil/ConvertSizeTypeT in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <algorithm>
#include <utility>

// @f4 0x1426de990
int bnet_ElementNode_GetSizeType(void* json, const char* key, void* value);              // 0 when found
void bnet_impl_detail_FixedString_format_512_0(void* log, const char* format, ...);

// Reads named values from a JSON object, logging missing required keys.
class JsonReader
{
public:
    bool bnet_ConversionUtil_ConvertSizeTypeT_operator_call(const char* key, void* value, bool optional);

    const char* name;       // 0x00
    void* json;             // 0x08
    uint64_t* error;        // 0x10
    void* log;              // 0x18
};

// True when the key was read; a missing required key logs and sets error 0x0002000000000005.
bool JsonReader::bnet_ConversionUtil_ConvertSizeTypeT_operator_call(const char* key, void* value, bool optional)
{
    if (bnet_ElementNode_GetSizeType(json, key, value) == 0)
        return true;
    if (!optional)
    {
        bnet_impl_detail_FixedString_format_512_0(log, "%s: \"%s\" not found in JSON", name, key);
        *error = 0x0002000000000005ULL;
    }
    return false;
}
