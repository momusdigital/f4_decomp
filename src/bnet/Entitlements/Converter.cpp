// Functions of bnet/Entitlements/Converter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <vector>

// @f4 0x1426cb070
namespace bnet {
class ElementNode;
class ErrorMessage;
enum BNetError : uint64_t { kSuccess = 0, kMissingField = 0x2000000000005ULL };
struct JsonSubString {
    const char* text;
    size_t length;
    JsonSubString() : text(0), length(0) {}
};
template<size_t N> struct MappingString {
    char *first, *last, *limit;
    size_t length;
    char local[N];
};
struct Publisher { uint64_t details[12]; };
struct Entitlement { uint64_t details[154]; };
struct EntitlementsType { enum Status { kUnknown }; };
struct BaseMapping {
    EntitlementsType::Status status;
    Publisher publisher;
    Entitlement entitlement;
    MappingString<40> buid;
    unsigned entitlementMappingID;
    MappingString<40> creationDate, modifyDate;
    MappingString<240> annotation;
};
template<class T, int> class Optional;
extern Optional<EntitlementsType::Status, 1> bnet_EntitlementsType_StatusStringToEnum(const char*);
struct Conversion {
    const char* name;
    const ElementNode* node;
    BNetError* result;
    ErrorMessage* errors;
};
extern bool bnet_ConversionUtil_ConvertEnumT_operator_call_EntitlementsType_Status_bool(const Conversion*, const char*, Optional<EntitlementsType::Status,1> (*)(const char*), EntitlementsType::Status&, bool);
extern int bnet_ElementNode_GetNode(const ElementNode*, const char*, const ElementNode**);
extern bool bnet_Entitlements_Converter_ConvertData(const ElementNode*, Publisher*, const char*, BNetError*, ErrorMessage*);
extern int bnet_ElementNode_GetString(const ElementNode*, const char*, JsonSubString*);
extern void bnet_JsonSubString_CopyTo_33_1(const JsonSubString*, MappingString<40>*);
extern void bnet_JsonSubString_CopyTo_40_1(const JsonSubString*, MappingString<40>*);
extern bool bnet_ConversionUtil_ConvertIntegerT_operator_call(const Conversion*, const char*, unsigned&, bool);
extern void bnet_JsonSubString_CopyTo_256_0(const JsonSubString*, MappingString<240>*);
extern bool bnet_Entitlements_Converter_ConvertEntitlement(const ElementNode*, Entitlement*, BNetError*, ErrorMessage*);
extern ErrorMessage* bnet_impl_detail_FixedString_format_512_0(ErrorMessage*, const char*, ...);
static inline bool missing(ErrorMessage& errors, BNetError& result, const char* name, const char* key) {
    bnet_impl_detail_FixedString_format_512_0(&errors, "%s: \"%s\" not found in JSON", name, key);
    result = kMissingField;
    return false;
}

// src: STRING "ConvertBaseMapping"
bool ConvertBaseMapping(const ElementNode* node, BaseMapping& mapping, BNetError& result, ErrorMessage& errors) {
    const char* name = "ConvertBaseMapping";
    Conversion convertID;
    {
        Conversion convertEnum = {name, node, &result, &errors};
        convertID = convertEnum;
        if (!bnet_ConversionUtil_ConvertEnumT_operator_call_EntitlementsType_Status_bool(&convertEnum, "status", bnet_EntitlementsType_StatusStringToEnum, mapping.status, false))
            return false;
    }
    const ElementNode* child;
    {
        if (!bnet_ElementNode_GetNode(node, "publisher", &child)) {
            if (!bnet_Entitlements_Converter_ConvertData(child, &mapping.publisher, "publisherID", &result, &errors))
                return false;
        } else {
            return missing(errors, result, name, "publisher");
        }
    }
    {
        JsonSubString value;
        if (!bnet_ElementNode_GetString(node, "creationDate", &value))
            bnet_JsonSubString_CopyTo_33_1(&value, &mapping.creationDate);
        else
            return missing(errors, result, name, "creationDate");
    }
    {
        JsonSubString value;
        if (!bnet_ElementNode_GetString(node, "modifyDate", &value))
            bnet_JsonSubString_CopyTo_33_1(&value, &mapping.modifyDate);
    }
    {
        JsonSubString value;
        if (!bnet_ElementNode_GetString(node, "buid", &value))
            bnet_JsonSubString_CopyTo_40_1(&value, &mapping.buid);
        else
            return missing(errors, result, name, "buid");
    }
    if (!bnet_ConversionUtil_ConvertIntegerT_operator_call(&convertID, "entitlementMappingID", mapping.entitlementMappingID, false))
        return false;
    {
        JsonSubString value;
        if (!bnet_ElementNode_GetString(node, "annotation", &value))
            bnet_JsonSubString_CopyTo_256_0(&value, &mapping.annotation);
    }
    if (!bnet_ElementNode_GetNode(node, "entitlement", &child))
        bnet_Entitlements_Converter_ConvertEntitlement(child, &mapping.entitlement, &result, &errors);
    else
        missing(errors, result, name, "entitlement");
    result = kSuccess;
    return true;
}
}

// @f4 0x1426cb2e0
namespace ns_bnet_Entitlements_Converter_ConvertCategory {
// Reads the "categoryID" field from a JSON object into the caller's output.
// src: string "categoryID" in the executable; generic reader at 0x1426cb430.
extern "C" bool bnet_Entitlements_Converter_ConvertData(void* context, void* record, const char* key, void* outValue, void* error);

bool ReadCategoryID(void* context, void* record, void* outValue, void* error) {
    return bnet_Entitlements_Converter_ConvertData(context, record, "categoryID", outValue, error);
}
}   // namespace ns_bnet_Entitlements_Converter_ConvertCategory

// @f4 0x1426cb300
namespace ns_bnet_Entitlements_Converter_ConvertConsumeResponse {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x728];
    unsigned char m728;
    uint8_t pad729[0x7];
    unsigned char m730;
    uint8_t pad731[0x47];
    unsigned char m778;
};

struct Object2
{
    void* m0;
};

struct StackObj20
{
    void* m0;
    void* m8;
};

struct StackObj30
{
    const char* m0;
    void* m8;
    void* m10;
    void* m18;
};

void bnet_JsonSubString_CopyTo_40_1(void*, void*);
void bnet_impl_detail_FixedString_format_512_0(void*, const char*, const char*, const char*);
int bnet_ElementNode_GetString(void*, const char*, void*);
void bnet_JsonSubString_CopyTo_33_1(void*, void*);
unsigned char bnet_Entitlements_Converter_ConvertBaseMapping(void*, void*, void*, void*);
unsigned char bnet_ConversionUtil_ConvertBoolT_operator_call(void*, const char*, void*, int);

void bnet_Entitlements_Converter_ConvertConsumeResponse(void* apArg1, Object* apArg2, Object2* apArg3, void* apArg4, unsigned char apArg5)
{
    StackObj30 tmp;
    StackObj20 tmp2;
    tmp.m8 = apArg1;
    tmp.m0 = "ConvertConsumeResponse";
    tmp.m10 = apArg3;
    tmp.m18 = apArg4;
    if ((bnet_Entitlements_Converter_ConvertBaseMapping(apArg1, apArg2, apArg3, apArg4)) != 0)
    {
        if (apArg5 == 0)
        {
            tmp2.m0 = 0;
            tmp2.m8 = 0;
            if ((bnet_ElementNode_GetString(apArg1, "consumptionDate", &tmp2)) == 0)
            {
                bnet_JsonSubString_CopyTo_33_1(&tmp2, &apArg2->m730);
            }
            else
            {
                bnet_impl_detail_FixedString_format_512_0(apArg4, "%s: \"%s\" not found in JSON", "ConvertConsumeResponse", "consumptionDate");
                apArg3->m0 = (void*)0x2000000000005;
                return;
            }
        }
        if ((bnet_ConversionUtil_ConvertBoolT_operator_call(&tmp, "consumed", &apArg2->m728, 0)) != 0)
        {
            tmp2.m0 = 0;
            tmp2.m8 = 0;
            if ((bnet_ElementNode_GetString(apArg1, "consumptionSource", &tmp2)) == 0)
            {
                bnet_JsonSubString_CopyTo_40_1(&tmp2, &apArg2->m778);
                apArg3->m0 = 0;
            }
            else
            {
                bnet_impl_detail_FixedString_format_512_0(apArg4, "%s: \"%s\" not found in JSON", "ConvertConsumeResponse", "consumptionSource");
                apArg3->m0 = (void*)0x2000000000005;
            }
        }
    }
}
}   // namespace ns_bnet_Entitlements_Converter_ConvertConsumeResponse

// @f4 0x1426cb430
namespace ns_bnet_Entitlements_Converter_ConvertData {
struct InputData {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
};

struct ConvertPair {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
    void* unk18;
};

struct ConvertContext {
    ConvertPair first;
    ConvertPair second;
};

typedef void (*ConvertCallback)();

extern const char str_ConvertData[];
extern const char str_status[];
extern const char str_name[];
extern const char str_s_s_not_found_in_JSON[];
extern "C" char bnet_EntitlementsType_StatusStringToEnum_address;

extern "C" bool bnet_ConversionUtil_ConvertEnumT_operator_call_EntitlementsType_Status_bool(ConvertPair* context, const char* key, ConvertCallback callback, InputData* input, bool flag);
extern "C" bool bnet_ConversionUtil_ConvertIntegerT_operator_call(ConvertPair* context, void* value, InputData* input, int flag);
extern "C" int bnet_ElementNode_GetString(void* object, const char* key, ConvertPair* context);
extern "C" void bnet_JsonSubString_CopyTo_50_0(ConvertPair* context, InputData* input);
extern "C" void bnet_impl_detail_FixedString_format_512_0(void* reporter, const char* format, const char* first, const char* second);

bool bnet_Entitlements_Converter_ConvertData(void* object, InputData* input, void* value, uint64_t* result, void* reporter)
{
    ConvertContext context;
    const char* convertData = str_ConvertData;

    context.second.unk00 = (uint64_t)convertData;
    context.first.unk00 = (uint64_t)convertData;
    context.second.unk10 = result;
    context.first.unk10 = result;
    context.second.unk08 = (uint64_t)object;
    context.first.unk08 = (uint64_t)object;
    context.second.unk18 = reporter;
    context.first.unk18 = reporter;

    if (!bnet_ConversionUtil_ConvertEnumT_operator_call_EntitlementsType_Status_bool(&context.first, str_status, (ConvertCallback)&bnet_EntitlementsType_StatusStringToEnum_address, input, false))
        return false;

    if (!bnet_ConversionUtil_ConvertIntegerT_operator_call(&context.second, value, (InputData *)(&input->unk04), 0))
        return false;

    memset(&context.first, 0, 16);
    if (bnet_ElementNode_GetString(object, str_name, &context.first) == 0) {
        bnet_JsonSubString_CopyTo_50_0(&context.first, (InputData *)(&input->unk08));
        return true;
    }

    bnet_impl_detail_FixedString_format_512_0(reporter, str_s_s_not_found_in_JSON, convertData, str_name);
    *result = 0x2000000000005ull;
    return false;
}
}   // namespace ns_bnet_Entitlements_Converter_ConvertData

// @f4 0x1426cb540
namespace ns_bnet_Entitlements_Converter_ConvertEntitlement {
// src: Reasoned names from the text fields and their spacing.
template <size_t InlineCapacity>
struct EntitlementText
{
    char* data;
    size_t length;
    size_t capacity;
    void* allocator;
    char inlineText[InlineCapacity];
};

// src: Reasoned layout for the platform collection.
struct EntitlementPlatformIDs
{
    uint64_t* data;
    size_t count;
    size_t capacity;
    void* allocator;
    uint64_t inlineIDs[4];
};

struct EntitlementPlatforms
{
    void* data;
    size_t count;
    size_t capacity;
};

// src: JSON keys identify the members of the entitlement record.
struct Entitlement
{
    EntitlementText<64> entitlementID;
    EntitlementText<200> description;
    EntitlementText<64> categoryID;
    EntitlementText<64> publisherID;
    EntitlementText<64> productID;
    EntitlementText<64> franchiseID;
    EntitlementText<80> businessID;
    EntitlementText<240> inGameID;
    uint32_t consolidatedStatus;
    bool stackable;
    bool consumable;
    bool expired;
    EntitlementPlatformIDs platformIDs;
    EntitlementPlatforms platforms;
};

struct JsonNode;
struct ConversionLogger;

// src: Reasoned name for the parsed text passed to the string converters.
struct JsonText
{
    const char* data;
    size_t length;
};

// src: Reasoned names for the two forms of a parsed field.
union JsonField
{
    const JsonNode* node;
    JsonText text;
};

struct ConversionSource
{
    const char* name;
    const JsonNode* json;
};

// src: Reasoned name for the shared context passed to field converters.
struct EntitlementConversion
{
    union
    {
        ConversionSource source;
        JsonText text;
    };
    uint64_t* error;
    ConversionLogger* logger;

    bool bnet_ConversionUtil_ConvertEnumT_operator_call_EntitlementsType_Status_bool(const char* key, void (*converter)(), uint32_t& status, bool required) const;
    bool bnet_ConversionUtil_ConvertBoolT_operator_call(const char* key, bool* value, bool required) const;
    bool bnet_ConversionUtil_ConvertArrayT_operator_call_int_8(const char* key, void (*converter)(), EntitlementPlatformIDs* ids, bool required) const;
};

void bnet_EntitlementsType_StatusStringToEnum();
void bnet_Entitlements_ConvertPlatformId();

void bnet_impl_detail_FixedString_format_512_0(ConversionLogger* logger, const char* format, const char* functionName, const char* key);
bool bnet_Entitlements_Converter_ConvertData(const JsonNode* json, EntitlementText<64>* id, const char* key, uint64_t* error,
                   ConversionLogger* logger);
int bnet_ElementNode_GetNode(const JsonNode* json, const char* key, const JsonNode** child);
int bnet_ElementNode_GetString(const JsonNode* json, const char* key, JsonText* text);
void bnet_JsonSubString_CopyTo_200_1(const JsonText* text, EntitlementText<200>* description);
void bnet_JsonSubString_CopyTo_80_1(const JsonText* text, EntitlementText<80>* id);
void bnet_JsonSubString_CopyTo_256_0(const JsonText* text, EntitlementText<240>* id);
void bnet_Entitlements_ParsePlatformsOld_8(const JsonText* text, EntitlementPlatforms* platforms);

// src: Reasoned name from the diagnostic and error assignment.
static inline void ReportMissingEntitlementField(ConversionLogger* logger, const char* functionName,
                                                  const char* key, uint64_t* error)
{
    bnet_impl_detail_FixedString_format_512_0(logger, "%s: \"%s\" not found in JSON", functionName, key);
    *error = 0x2000000000005ULL;
}

// src: String "ConvertEntitlement".
void bnet_Entitlements_Converter_ConvertEntitlement(const JsonNode* json, Entitlement* result, uint64_t* error, ConversionLogger* logger)
{
    if (!bnet_Entitlements_Converter_ConvertData(json, &result->entitlementID, "entitlementID", error, logger))
        return;

    JsonField field;
    const char* functionName = "ConvertEntitlement";
    EntitlementConversion statusConversion;
    EntitlementConversion boolConversion;
    EntitlementConversion platformIDConversion;

    statusConversion.source.json = json;
    statusConversion.source.name = functionName;
    boolConversion.source.name = functionName;
    platformIDConversion.source.name = functionName;
    statusConversion.error = error;
    statusConversion.logger = logger;
    boolConversion.source.json = json;
    boolConversion.error = error;
    boolConversion.logger = logger;
    platformIDConversion.source.json = json;
    platformIDConversion.error = error;
    platformIDConversion.logger = logger;

    if (bnet_ElementNode_GetNode(json, "category", &field.node) == 0) {
        if (!bnet_Entitlements_Converter_ConvertData(field.node, &result->categoryID, "categoryID", error, logger))
            return;
    } else {
        ReportMissingEntitlementField(logger, functionName, "category", error);
        return;
    }

    if (bnet_ElementNode_GetNode(json, "publisher", &field.node) == 0) {
        if (!bnet_Entitlements_Converter_ConvertData(field.node, &result->publisherID, "publisherID", error, logger))
            return;
    } else {
        ReportMissingEntitlementField(logger, functionName, "publisher", error);
        return;
    }

    if (bnet_ElementNode_GetNode(json, "product", &field.node) == 0) {
        if (!bnet_Entitlements_Converter_ConvertData(field.node, &result->productID, "productID", error, logger))
            return;
    } else {
        ReportMissingEntitlementField(logger, functionName, "product", error);
        return;
    }

    if (bnet_ElementNode_GetNode(json, "franchise", &field.node) == 0) {
        if (!bnet_Entitlements_Converter_ConvertData(field.node, &result->franchiseID, "franchiseID", error, logger))
            return;
    } else {
        ReportMissingEntitlementField(logger, functionName, "franchise", error);
        return;
    }

    const uint64_t success = 0;

    field.text.data = nullptr;
    field.text.length = success;
    if (bnet_ElementNode_GetString(json, "description", &field.text) == 0) {
        bnet_JsonSubString_CopyTo_200_1(&field.text, &result->description);
    } else {
        ReportMissingEntitlementField(logger, functionName, "description", error);
        return;
    }

    field.text.data = nullptr;
    field.text.length = success;
    if (bnet_ElementNode_GetString(json, "businessID", &field.text) == 0)
        bnet_JsonSubString_CopyTo_80_1(&field.text, &result->businessID);

    field.text.data = nullptr;
    field.text.length = success;
    if (bnet_ElementNode_GetString(json, "inGameID", &field.text) == 0)
        bnet_JsonSubString_CopyTo_256_0(&field.text, &result->inGameID);

    if (!statusConversion.bnet_ConversionUtil_ConvertEnumT_operator_call_EntitlementsType_Status_bool("consolidatedStatus", &bnet_EntitlementsType_StatusStringToEnum, result->consolidatedStatus, false))
        return;
    if (!boolConversion.bnet_ConversionUtil_ConvertBoolT_operator_call("stackable", &result->stackable, false))
        return;
    if (!boolConversion.bnet_ConversionUtil_ConvertBoolT_operator_call("consumable", &result->consumable, false))
        return;
    if (!boolConversion.bnet_ConversionUtil_ConvertBoolT_operator_call("expired", &result->expired, false))
        return;

    platformIDConversion.bnet_ConversionUtil_ConvertArrayT_operator_call_int_8("platformIDs", &bnet_Entitlements_ConvertPlatformId, &result->platformIDs, true);

    field.text.data = nullptr;
    field.text.length = success;
    if (bnet_ElementNode_GetString(json, "platforms", &field.text) == 0) {
        statusConversion.text.data = field.text.data;
        statusConversion.text.length = field.text.length;
        bnet_Entitlements_ParsePlatformsOld_8(&statusConversion.text, &result->platforms);
    }

    *error = success;
}
}   // namespace ns_bnet_Entitlements_Converter_ConvertEntitlement

// @f4 0x1426cb8f0
void bnet_Entitlements_Converter_ConvertData(void* object, void* data, const char* fieldName, void* source, void* context);

void bnet_Entitlements_Converter_ConvertFranchise(void* object, void* data, void* source, void* context)
{
    bnet_Entitlements_Converter_ConvertData(object, data, "franchiseID", source, context);
}

// @f4 0x1426cbdd0
namespace ns_bnet_Entitlements_Converter_ConvertMapping {
uint64_t bnet_Entitlements_Converter_ConvertBaseMapping();
uint64_t bnet_ConversionUtil_ConvertInteger64T_operator_call_bool(uint64_t, uint64_t, uint64_t, uint32_t);

extern unsigned char str_ConvertItem[];
extern unsigned char str_quantity[];

uint64_t bnet_Entitlements_Converter_ConvertMapping(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
        uint64_t value3;
        uint64_t value4;
    };
    LocalHelperState1 localState1;
    localState1.value2 = arg1;
    localState1.value3 = arg3;
    localState1.value4 = arg4;
    localState1.value1 = reinterpret_cast<uintptr_t>(str_ConvertItem);
    const uint64_t callResult1 = bnet_Entitlements_Converter_ConvertBaseMapping();
    if (static_cast<uint8_t>(callResult1) == 0) {
        return callResult1;
    }
    const uint64_t callResult2 = bnet_ConversionUtil_ConvertInteger64T_operator_call_bool(reinterpret_cast<uintptr_t>(&localState1), reinterpret_cast<uintptr_t>(str_quantity), arg2 + 0x728, 0);
    return callResult2;
}
}   // namespace ns_bnet_Entitlements_Converter_ConvertMapping

// @f4 0x1426cbe70
extern char str_productID[];
void bnet_Entitlements_Converter_ConvertData(unsigned __int64, unsigned __int64, void*, unsigned __int64, unsigned __int64);

void bnet_Entitlements_Converter_ConvertProduct(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	bnet_Entitlements_Converter_ConvertData(auiArg0, auiArg1, str_productID, auiArg2, auiArg3);
}

// @f4 0x1426cbe90
namespace ns_bnet_Entitlements_Converter_ConvertPublisher {
void* bnet_Entitlements_Converter_ConvertData(void* a, void* b, const char* name, void* c, void* d);

// Calls bnet_Entitlements_Converter_ConvertData for the "publisherID" field.
void* bnet_Entitlements_Converter_ConvertPublisher(void* a, void* b, void* c, void* d)
{
    return bnet_Entitlements_Converter_ConvertData(a, b, "publisherID", c, d);
}
}   // namespace ns_bnet_Entitlements_Converter_ConvertPublisher
