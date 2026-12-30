// Functions of bnet/VCCS/Catalog/Converter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <memory>
#include <utility>
#include <type_traits>

// @f4 0x1426d1cf0
namespace bnet {

class ElementNode;
struct ErrorMessage;

struct JsonStringSlice {
    const char* data;
    uint64_t length;
};

struct JsonParseContext {
    JsonParseContext(
        const char* inFunctionName,
        ElementNode* inObject,
        uint64_t* inErrorCode,
        ErrorMessage* inErrorText)
        : functionName(inFunctionName),
          object(inObject),
          errorCode(inErrorCode),
          errorText(inErrorText) {}

    const char* functionName;
    ElementNode* object;
    uint64_t* errorCode;
    ErrorMessage* errorText;
};

namespace VCCS {

struct FixedString112 {
    uint64_t length;
    char text[0x70 - sizeof(uint64_t)];
};

struct FixedString88 {
    uint64_t length;
    char text[0x58 - sizeof(uint64_t)];
};

struct FixedString336 {
    uint64_t length;
    char text[0x150 - sizeof(uint64_t)];
};

struct FixedString72 {
    uint64_t length;
    char text[0x48 - sizeof(uint64_t)];
};

struct FixedString232 {
    uint64_t length;
    char text[0xE8 - sizeof(uint64_t)];
};

struct PriceList {
    uint64_t entries[0x38A0 / sizeof(uint64_t)];
};

struct FulfillmentList {
    uint64_t entries[0x2B8 / sizeof(uint64_t)];
};

struct AssociatedMediaList {
    uint64_t entries[0x518 / sizeof(uint64_t)];
};

struct LocalizedData {
    uint64_t head;
};

struct CatalogItem {
    uint32_t catalogItemId;
    FixedString112 externalId;
    FixedString88 name;
    FixedString336 description;
    FixedString72 sku;
    PriceList prices;
    FixedString232 image;
    FulfillmentList fulfillments;
    AssociatedMediaList associatedMedia;
    LocalizedData localizedData;
};

}  // namespace VCCS

}  // namespace bnet

typedef void (*JsonElementConverter)();

extern "C" {
bool bnet_ConversionUtil_ConvertInteger64T_operator_call_bool(
    bnet::JsonParseContext* context,
    const char* field,
    int64_t* value,
    uint32_t flags);
uint32_t bnet_ElementNode_GetString(
    bnet::ElementNode* object,
    const char* field,
    bnet::JsonStringSlice* value);
void bnet_impl_detail_FixedString_format_512_0(bnet::ErrorMessage* buffer, const char* format, ...);
void bnet_JsonSubString_CopyTo_80_1(bnet::JsonStringSlice* value, void* dest);
void bnet_JsonSubString_CopyTo_50_1(bnet::JsonStringSlice* value, void* dest);
void bnet_JsonSubString_CopyTo_300_1(bnet::JsonStringSlice* value, void* dest);
void bnet_JsonSubString_CopyTo_40_1(bnet::JsonStringSlice* value, void* dest);
void bnet_JsonSubString_CopyTo_200_1(bnet::JsonStringSlice* value, void* dest);
bool bnet_ConversionUtil_ConvertArrayT_operator_call_VCCS_Price_8_bool(
    bnet::JsonParseContext* context,
    const char* field,
    JsonElementConverter converter,
    void* dest,
    bool optional);
bool bnet_ConversionUtil_ConvertArrayT_operator_call_VCCS_Fulfillment_Item(
    bnet::JsonParseContext* context,
    const char* field,
    JsonElementConverter converter,
    void* dest,
    bool optional);
bool bnet_ConversionUtil_ConvertArrayT_operator_call_VCCS_AssociatedMedia(
    bnet::JsonParseContext* context,
    const char* field,
    JsonElementConverter converter,
    void* dest,
    bool optional);
uint32_t bnet_ElementNode_GetNode(
    bnet::ElementNode* object,
    const char* field,
    int64_t* value);
void bnet_VCCS_Catalog_Converter_ConvertLocalizationData(
    int64_t node,
    void* dest,
    uint64_t* errorCode,
    bnet::ErrorMessage* errorText);
void bnet_VCCS_Converter_ConvertPrice();
void bnet_VCCS_Fulfillment_Converter_ConvertItem();
void bnet_VCCS_Converter_ConvertAssociatedMedia();
}

namespace bnet {
namespace VCCS {

static const uint64_t kErrorMissingField = 0x2000000000005ULL;
static const uint64_t kErrorInvalidValue = 0x2000000000006ULL;

// src: string "ConvertItem"
void ConvertCatalogItem(
    ElementNode* object,
    CatalogItem* item,
    uint64_t* errorCode,
    ErrorMessage* errorText) {
    JsonParseContext idContext("ConvertItem", object, errorCode, errorText);
    JsonParseContext arrayContext("ConvertItem", object, errorCode, errorText);
    JsonStringSlice slice;
    int64_t value;

    *errorCode = 0;

    if (!bnet_ConversionUtil_ConvertInteger64T_operator_call_bool(&idContext, "catalog_item_id", &value, 0)) {
        return;
    }

    if (value < 0) {
        *errorCode = kErrorInvalidValue;
        bnet_impl_detail_FixedString_format_512_0(
            errorText,
            "ConvertItem: \"catalog_item_id\" had invalid value %lld",
            value);
        return;
    }
    item->catalogItemId = static_cast<uint32_t>(value);

    slice.data = 0;
    slice.length = 0;
    if (!bnet_ElementNode_GetString(object, "catalog_item_external_id", &slice)) {
        bnet_JsonSubString_CopyTo_80_1(&slice, &item->externalId);
    } else {
        bnet_impl_detail_FixedString_format_512_0(
            errorText,
            "%s: \"%s\" not found in JSON",
            "ConvertItem",
            "catalog_item_external_id");
        *errorCode = kErrorMissingField;
        return;
    }

    slice.data = 0;
    slice.length = 0;
    if (!bnet_ElementNode_GetString(object, "name", &slice)) {
        bnet_JsonSubString_CopyTo_50_1(&slice, &item->name);
    } else {
        bnet_impl_detail_FixedString_format_512_0(
            errorText,
            "%s: \"%s\" not found in JSON",
            "ConvertItem",
            "name");
        *errorCode = kErrorMissingField;
        return;
    }

    slice.data = 0;
    slice.length = 0;
    if (!bnet_ElementNode_GetString(object, "description", &slice)) {
        bnet_JsonSubString_CopyTo_300_1(&slice, &item->description);
    } else {
        bnet_impl_detail_FixedString_format_512_0(
            errorText,
            "%s: \"%s\" not found in JSON",
            "ConvertItem",
            "description");
        *errorCode = kErrorMissingField;
        return;
    }

    slice.data = 0;
    slice.length = 0;
    if (!bnet_ElementNode_GetString(object, "sku", &slice)) {
        bnet_JsonSubString_CopyTo_40_1(&slice, &item->sku);
    }

    slice.data = 0;
    slice.length = 0;
    if (!bnet_ElementNode_GetString(object, "image", &slice)) {
        bnet_JsonSubString_CopyTo_200_1(&slice, &item->image);
    }

    if (!bnet_ConversionUtil_ConvertArrayT_operator_call_VCCS_Price_8_bool(&arrayContext, "prices", bnet_VCCS_Converter_ConvertPrice, &item->prices, false)) {
        return;
    }

    bnet_ConversionUtil_ConvertArrayT_operator_call_VCCS_Fulfillment_Item(&arrayContext, "fulfillments", bnet_VCCS_Fulfillment_Converter_ConvertItem, &item->fulfillments, true);
    bnet_ConversionUtil_ConvertArrayT_operator_call_VCCS_AssociatedMedia(&arrayContext, "associated_media", bnet_VCCS_Converter_ConvertAssociatedMedia, &item->associatedMedia, true);

    if (bnet_ElementNode_GetNode(object, "localized_data", &value)) {
        return;
    }

    bnet_VCCS_Catalog_Converter_ConvertLocalizationData(value, &item->localizedData, errorCode, errorText);
}

}  // namespace VCCS
}  // namespace bnet
