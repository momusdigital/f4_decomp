// Functions of bnet/VCCS/Converter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include <algorithm>

// @f4 0x1426d8290
struct CallContext {
    const char* name;
    void* object;
    uint64_t* errorCode;
    void* errorContext;
};

struct JsonValue {
    uint64_t unk00;
    uint64_t unk08;
};

struct MediaResult {
    int32_t mediaId;
    uint8_t unk04[4];
    uint64_t unk08;
    uint8_t unk10[0xe0];
    uint64_t unkF0;
};

extern const char str_ConvertAssociatedMedia[];
extern const char str_media_id[];
extern const char str_ConvertAssociatedMedia_media_id_had_inva[];
extern const char str_tag[];
extern const char str_s_s_not_found_in_JSON[];
extern const char str_url[];

bool bnet_ConversionUtil_ConvertInteger64T_operator_call_bool(CallContext* context, const char* key, int64_t* value, int flags);
void bnet_impl_detail_FixedString_format_512_0(void* errorContext, const char* format, ...);
int bnet_ElementNode_GetString(void* object, const char* key, JsonValue* value);
void bnet_JsonSubString_CopyTo_200_1(JsonValue* value, uint64_t* out);
void bnet_JsonSubString_CopyTo_1000_0(JsonValue* value, uint64_t* out);

void bnet_VCCS_Converter_ConvertAssociatedMedia(void* object, MediaResult* result, uint64_t* errorCode, void* errorContext)
{
    CallContext context = { str_ConvertAssociatedMedia, object, errorCode, errorContext };
    *errorCode = 0;

    int64_t value = 0;
    if (!bnet_ConversionUtil_ConvertInteger64T_operator_call_bool(&context, str_media_id, &value, 0))
        return;

    if (value < 0) {
        *errorCode = 0x2000000000006ULL;
        bnet_impl_detail_FixedString_format_512_0(errorContext, str_ConvertAssociatedMedia_media_id_had_inva, value);
        return;
    }

    result->mediaId = (int32_t)value;

    JsonValue parsed = { 0, 0 };
    if (bnet_ElementNode_GetString(object, str_tag, &parsed) == 0) {
        bnet_JsonSubString_CopyTo_200_1(&parsed, &result->unk08);
    } else {
        bnet_impl_detail_FixedString_format_512_0(errorContext, str_s_s_not_found_in_JSON, str_ConvertAssociatedMedia, str_tag);
        *errorCode = 0x2000000000005ULL;
        return;
    }

    parsed.unk00 = 0;
    parsed.unk08 = 0;
    if (bnet_ElementNode_GetString(object, str_url, &parsed) == 0) {
        bnet_JsonSubString_CopyTo_1000_0(&parsed, &result->unkF0);
    } else {
        bnet_impl_detail_FixedString_format_512_0(errorContext, str_s_s_not_found_in_JSON, str_ConvertAssociatedMedia, str_url);
        *errorCode = 0x2000000000005ULL;
        return;
    }
}
