// Functions of bnet/VCCS/Currency/Converter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include <algorithm>

// @f4 0x1426d83e0
struct Result
{
    uint64_t status;
};

struct ConvertInfo
{
    uint8_t name[0x30];
    uint8_t type[0x30];
    uint32_t currencyId;
    uint8_t pad64[4];
    uint8_t externalId[0x30];
};

struct JsonContext
{
    const char* objectName;
    void* json;
    Result* result;
    void* reporter;
};

struct JsonValue
{
    uint64_t data0;
    uint64_t data1;
    JsonContext context;
};

extern const char str_Currency_ConvertInfo[1];
extern const char str_currency_name[1];
extern const char str_currency_type[1];
extern const char str_currency_id[1];
extern const char str_Currency_ConvertInfo_currency_id_had_inv[1];
extern const char str_currency_external_id[1];
extern const char str_s_s_not_found_in_JSON[1];

extern "C" void bnet_impl_detail_FixedString_format_512_0(void* reporter, const char* format, ...);
extern "C" int bnet_ElementNode_GetString(void* json, const char* key, JsonValue* value);
extern "C" void bnet_JsonSubString_CopyTo_16_0(JsonValue* value, void* target);
extern "C" bool bnet_ConversionUtil_ConvertInteger64T_operator_call_bool(JsonContext* context, const char* key, uint64_t* out, int defaultValue);
extern "C" void bnet_JsonSubString_CopyTo_80_1(JsonValue* value, void* target);

void bnet_VCCS_Currency_Converter_ConvertInfo(void* json, ConvertInfo* info, Result* result, void* reporter)
{
    JsonValue value;
    value.context.objectName = str_Currency_ConvertInfo;
    value.context.json = json;
    value.context.result = result;
    value.context.reporter = reporter;
    value.data0 = 0;
    value.data1 = 0;

    if (bnet_ElementNode_GetString(json, str_currency_name, &value) == 0)
    {
        bnet_JsonSubString_CopyTo_16_0(&value, info->name);

        value.data0 = 0;
        value.data1 = 0;
        if (bnet_ElementNode_GetString(json, str_currency_type, &value) == 0)
        {
            bnet_JsonSubString_CopyTo_16_0(&value, (uint8_t*)info + 0x30);

            uint64_t currencyId = 0;
            if (bnet_ConversionUtil_ConvertInteger64T_operator_call_bool(&value.context, str_currency_id, &currencyId, 0))
            {
                if ((int64_t)currencyId < 0)
                {
                    result->status = 0x2000000000006ULL;
                    bnet_impl_detail_FixedString_format_512_0(reporter, str_Currency_ConvertInfo_currency_id_had_inv, (int64_t)currencyId);
                }
                else
                {
                    info->currencyId = (uint32_t)currencyId;

                    value.data0 = 0;
                    value.data1 = 0;
                    if (bnet_ElementNode_GetString(json, str_currency_external_id, &value) == 0)
                    {
                        bnet_JsonSubString_CopyTo_80_1(&value, (uint8_t*)info + 0x68);
                        result->status = 0;
                        return;
                    }
                    bnet_impl_detail_FixedString_format_512_0(reporter, str_s_s_not_found_in_JSON, str_Currency_ConvertInfo, str_currency_external_id);
                    result->status = 0x2000000000005ULL;
                    return;
                }
                return;
            }
            return;
        }
        bnet_impl_detail_FixedString_format_512_0(reporter, str_s_s_not_found_in_JSON, str_Currency_ConvertInfo, str_currency_type);
        result->status = 0x2000000000005ULL;
        return;
    }
    bnet_impl_detail_FixedString_format_512_0(reporter, str_s_s_not_found_in_JSON, str_Currency_ConvertInfo, str_currency_name);
    result->status = 0x2000000000005ULL;
}
