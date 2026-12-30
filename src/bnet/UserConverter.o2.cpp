// Functions of bnet/UserConverter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <memory>
#include <new>

// @f4 0x1426c61f0
// src: reasoned (a JSON value handle: document node and allocator, empty until a lookup fills it)
struct JsonValue
{
    JsonValue() : pNode(0), pDocument(0) {}

    void* pNode;
    void* pDocument;
};

struct JsonObject;
struct ErrorString;

// src: reasoned (the request result code: 0 is success)
typedef unsigned __int64 ResultCode;
const ResultCode RESULT_JSON_FIELD_MISSING = 0x2000000000005ULL;

// src: reasoned (account fields filled from the JSON; their string types are not known yet)
struct AccountInfo
{
    unsigned char id[0x48];             // 00
    unsigned char username[0x60];       // 48
    unsigned char emailAddress[0x80];   // a8
    bool verified;                      // 128
};

// src: reasoned (what the optional-field readers need to report an error)
struct ConvertContext
{
    const char* pFunction;
    const JsonObject* pJson;
    ResultCode* pResult;
    ErrorString* pError;
};

int bnet_ElementNode_GetString(const JsonObject* json, const char* key, JsonValue* value);   // finds a member
void bnet_JsonSubString_CopyTo_40_1(const JsonValue* value, void* id);
void bnet_JsonSubString_CopyTo_64_1(const JsonValue* value, void* username);
void bnet_JsonSubString_CopyTo_96_1(const JsonValue* value, void* emailAddress);
void bnet_ConversionUtil_ConvertBoolT_operator_call(const ConvertContext* context, const char* key, bool* value, bool required);
void bnet_impl_detail_FixedString_format_512_0(ErrorString* error, const char* format, ...);

// src: string in the executable ("ConvertAccountInfoResult", the function name its error messages carry)
// Converts the JSON answer of an account-info request into AccountInfo; a missing required field sets the error.
void ConvertAccountInfoResult(const JsonObject* json, AccountInfo* info, ResultCode* result, ErrorString* error)
{
    *result = 0;
    const char* function = "ConvertAccountInfoResult";
    ConvertContext context = { function, json, result, error };
    {
        JsonValue value;
        if (bnet_ElementNode_GetString(json, "id", &value) == 0)
            bnet_JsonSubString_CopyTo_40_1(&value, info->id);
        else
        {
            bnet_impl_detail_FixedString_format_512_0(error, "%s: \"%s\" not found in JSON", function, "id");
            *result = RESULT_JSON_FIELD_MISSING;
            return;
        }
    }
    {
        JsonValue value;
        if (bnet_ElementNode_GetString(json, "username", &value) == 0)
            bnet_JsonSubString_CopyTo_64_1(&value, info->username);
        else
        {
            bnet_impl_detail_FixedString_format_512_0(error, "%s: \"%s\" not found in JSON", function, "username");
            *result = RESULT_JSON_FIELD_MISSING;
            return;
        }
    }
    {
        JsonValue value;
        if (bnet_ElementNode_GetString(json, "email_address", &value) == 0)
            bnet_JsonSubString_CopyTo_96_1(&value, info->emailAddress);
        else
        {
            bnet_impl_detail_FixedString_format_512_0(error, "%s: \"%s\" not found in JSON", function, "email_address");
            *result = RESULT_JSON_FIELD_MISSING;
            return;
        }
    }
    bnet_ConversionUtil_ConvertBoolT_operator_call(&context, "verified", &info->verified, false);
}
