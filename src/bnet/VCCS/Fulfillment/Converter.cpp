// Functions of bnet/VCCS/Fulfillment/Converter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdlib.h>
#include <new>
#include "shared/StringView.h"

// @f4 0x1426e1b30
namespace ns_bnet_VCCS_Fulfillment_Converter_ConvertDetails {
// JSON-to-struct converter of the bnet layer: reads the "type" member of a
// details block, then fills the matching details record. Names are reasoned
// from the strings the function uses.

namespace bnet
{
    class ElementNode
    {
    public:
        enum Type { kNull = 6 };   // guess: a JSON null value

        int eType;
    };
}

struct ParseContext
{
    const char*         pName;
    bnet::ElementNode*  pNode;
    uint64_t*           pErrorOut;
    void*               pLog;
};

// Tagged union: one of two details records is built in place in the storage,
// eType says which one (0 or 1).
struct Details
{
    uint64_t aStorage[0x47];   // raw in-place storage for the active record (0x238 bytes)
    int eType;
};

typedef void (*TypeFn)();

void bnet_VCCS_Fulfillment_ItemDetailsTypeStringToEnum();
bool bnet_ConversionUtil_ConvertEnumT_operator_call_VCCS_Fulfillment_DetailsType_bool(ParseContext* apCtx, const char* apName, TypeFn apFn, int* apType, bool abQuiet);
int bnet_ElementNode_GetNode(bnet::ElementNode* apNode, const char* apName, bnet::ElementNode** appResult);
void* bnet_impl_Memory_PlacementNew_bnet_VCCS_Fulfillment_Entitlement(void* apStorage);   // builds record 0 in place
void* bnet_impl_Memory_PlacementNew_bnet_VCCS_Currency_Info(void* apStorage);   // builds record 1 in place
void bnet_VCCS_Fulfillment_Converter_ConvertEntitlement(const bnet::ElementNode* apNode, Details* apDetails, uint64_t* apErrorOut, void* apLog);
void bnet_VCCS_Currency_Converter_ConvertInfo(const bnet::ElementNode* apNode, Details* apDetails, uint64_t* apErrorOut, void* apLog);
void bnet_impl_detail_FixedString_format_512_0(void* apLog, const char* apFormat, const char* apA, const char* apB);

// src: exe string "ConvertDetails" (the name this function gives itself in its error log)
void ConvertDetails(bnet::ElementNode* apNode, Details* apDetails, uint64_t* apErrorOut, void* apLog)
{
    ParseContext kCtx;
    kCtx.pName = "ConvertDetails";
    kCtx.pNode = apNode;
    kCtx.pErrorOut = apErrorOut;
    kCtx.pLog = apLog;

    {
        int eType;
        if (!bnet_ConversionUtil_ConvertEnumT_operator_call_VCCS_Fulfillment_DetailsType_bool(&kCtx, "type", bnet_VCCS_Fulfillment_ItemDetailsTypeStringToEnum, &eType, false))
            return;
        apDetails->eType = eType;
    }

    bool bOk;
    switch (apDetails->eType)
    {
    case 0:
        {
            bnet_impl_Memory_PlacementNew_bnet_VCCS_Fulfillment_Entitlement(apDetails->aStorage);
            bnet::ElementNode* pDetails;
            if (bnet_ElementNode_GetNode(apNode, "details", &pDetails) == 0)
            {
                if (pDetails->eType == bnet::ElementNode::kNull)
                    return;
                bnet_VCCS_Fulfillment_Converter_ConvertEntitlement(pDetails, apDetails, apErrorOut, apLog);
                bOk = *apErrorOut == 0;
            }
            else
            {
                bnet_impl_detail_FixedString_format_512_0(apLog, "%s: \"%s\" not found in JSON", "ConvertDetails", "details");
                *apErrorOut = 0x2000000000005ull;
                return;
            }
        }
        break;
    case 1:
        {
            bnet_impl_Memory_PlacementNew_bnet_VCCS_Currency_Info(apDetails->aStorage);
            bnet::ElementNode* pDetails;
            if (bnet_ElementNode_GetNode(apNode, "details", &pDetails) == 0)
            {
                if (pDetails->eType == bnet::ElementNode::kNull)
                    return;
                bnet_VCCS_Currency_Converter_ConvertInfo(pDetails, apDetails, apErrorOut, apLog);
                bOk = *apErrorOut == 0;
            }
            else
            {
                bnet_impl_detail_FixedString_format_512_0(apLog, "%s: \"%s\" not found in JSON", "ConvertDetails", "details");
                *apErrorOut = 0x2000000000005ull;
                return;
            }
        }
        break;
    default:
        bOk = true;
        break;
    }
    if (bOk)
        *apErrorOut = 0;
}
}   // namespace ns_bnet_VCCS_Fulfillment_Converter_ConvertDetails

// @f4 0x1426e1c70
namespace ns_bnet_VCCS_Fulfillment_Converter_ConvertEntitlement {
namespace bnet {
class ElementNode;
class ErrorMessage;
enum BNetError : uint64_t { kSuccess = 0, kMissingField = 0x2000000000005ULL };
struct JsonSubString {
    const char* text;
    size_t length;
    JsonSubString() : text(0), length(0) {}
};
template <size_t N> struct EntitlementString {
    char* first;
    char* last;
    char* limit;
    size_t length;
    char local[N];
};
struct EntitlementsType {
    enum Status { kUnknown };
    uint64_t id;
    EntitlementString<56> name;
    Status status;
    EntitlementString<80> businessId;
    EntitlementString<240> inGameId;
    EntitlementString<40> categoryName;
    bool consumable, stackable;
};
template <class T, int> class Optional;
extern Optional<EntitlementsType::Status, 1> bnet_VCCS_Fulfillment_StatusStringToEnum(const char*);
struct Conversion {
    const char* name;
    const ElementNode* node;
    BNetError* result;
    ErrorMessage* errors;
};
extern bool bnet_ConversionUtil_ConvertEnumT_operator_call_EntitlementsType_Status_bool(const Conversion*, const char*, Optional<EntitlementsType::Status, 1> (*)(const char*), EntitlementsType::Status&, bool);
extern int bnet_ElementNode_GetString(const ElementNode*, const char*, JsonSubString*);
extern void bnet_JsonSubString_CopyTo_50_1(const JsonSubString*, EntitlementString<56>*);
extern void bnet_JsonSubString_CopyTo_80_1(const JsonSubString*, EntitlementString<80>*);
extern void bnet_JsonSubString_CopyTo_256_0(const JsonSubString*, EntitlementString<240>*);
extern void bnet_JsonSubString_CopyTo_40_1(const JsonSubString*, EntitlementString<40>*);
extern bool bnet_ConversionUtil_ConvertBoolT_operator_call(const Conversion*, const char*, bool&, bool);
extern bool bnet_ConversionUtil_ConvertUnsignedInteger64T_operator_call_bool(const Conversion*, const char*, uint64_t&, unsigned, bool);
extern ErrorMessage* bnet_impl_detail_FixedString_format_512_0(ErrorMessage*, const char*, ...);

static __forceinline void missing(ErrorMessage& errors, BNetError& result, const char* name, const char* key) {
    bnet_impl_detail_FixedString_format_512_0(&errors, "%s: \"%s\" not found in JSON", name, key);
    result = kMissingField;
}

// src: string "ConvertEntitlement"
void ConvertEntitlement(const ElementNode* node, EntitlementsType& entitlement, BNetError& result, ErrorMessage& errors) {
    const char* name = "ConvertEntitlement";
    Conversion convertBool;
    Conversion convertId;
    {
        Conversion convertEnum = { name, node, &result, &errors };
        convertBool = convertEnum;
        convertId = convertEnum;
        if (!bnet_ConversionUtil_ConvertEnumT_operator_call_EntitlementsType_Status_bool(&convertEnum, "status", bnet_VCCS_Fulfillment_StatusStringToEnum, entitlement.status, false))
            return;
    }

    {
        JsonSubString value;
        if (bnet_ElementNode_GetString(node, "name", &value) == 0)
            bnet_JsonSubString_CopyTo_50_1(&value, &entitlement.name);
        else
            return missing(errors, result, name, "name");
    }
    {
        JsonSubString value;
        if (!bnet_ElementNode_GetString(node, "business_id", &value))
            bnet_JsonSubString_CopyTo_80_1(&value, &entitlement.businessId);
    }
    {
        JsonSubString value;
        if (!bnet_ElementNode_GetString(node, "in_game_id", &value))
            bnet_JsonSubString_CopyTo_256_0(&value, &entitlement.inGameId);
    }
    if (!bnet_ConversionUtil_ConvertBoolT_operator_call(&convertBool, "stackable", entitlement.stackable, false) ||
        !bnet_ConversionUtil_ConvertBoolT_operator_call(&convertBool, "consumable", entitlement.consumable, false) ||
        !bnet_ConversionUtil_ConvertUnsignedInteger64T_operator_call_bool(&convertId, "id", entitlement.id, 0, false))
        return;
    {
        JsonSubString value;
        if (!bnet_ElementNode_GetString(node, "category_name", &value)) {
            bnet_JsonSubString_CopyTo_40_1(&value, &entitlement.categoryName);
            result = kSuccess;
        } else {
            missing(errors, result, name, "category_name");
        }
    }
}
}
}   // namespace ns_bnet_VCCS_Fulfillment_Converter_ConvertEntitlement

// @f4 0x1426e1e80
namespace ns_bnet_VCCS_Fulfillment_Converter_ConvertItem {
// JSON-to-struct converter of the bnet layer: fills an entitlement item record
// from its JSON node. Names are reasoned from the strings the function uses.

namespace bnet
{
    class ElementNode;
}

// What the field readers need to report errors: the converter name, the JSON
// node, the error code to set and the log.
struct ParseContext
{
    const char*         pName;
    bnet::ElementNode*  pNode;
    uint64_t*           pErrorOut;
    void*               pLog;
};


struct OptionalUInt64
{
    uint64_t uiValue;
    bool     bHasValue;

    void Set(uint64_t auiValue)
    {
        uiValue = auiValue;
        if (!bHasValue)
            bHasValue = true;
    }
};

// bnet fixed string with 16 bytes of inline storage.
struct FixedString16
{
    char*       pFirst;
    char*       pLast;
    char*       pEnd;
    uint64_t    uiSize;
    char        aStorage[16];   // inline buffer used for short strings
};

// Tagged union (same layout as the one ConvertDetails fills): one of two
// details records is built in place in the storage, eType says which one.
struct ItemDetails
{
    uint64_t aStorage[0x47];   // raw in-place storage for the active record (0x238 bytes)
    int eType;
};

struct Item
{
    uint64_t                    uiFulfillmentId;    // 0x000
    FixedString16     kDeliverableId;     // 0x008
    ItemDetails       kDetails;           // 0x038
    int32_t                     iQuantity;          // 0x278
    uint32_t                    uiUnknown27C;       // 0x27C: meaning unknown
    bool                        bRepeatable;        // 0x280
    OptionalUInt64    kDisplayPriority;   // 0x288
};

bool bnet_ConversionUtil_ConvertUnsignedInteger64T_operator_call_bool(ParseContext* apCtx, const char* apName, uint64_t* apValue, bool abOptional, bool abNullable);
bool bnet_ConversionUtil_ConvertIntegerT_operator_call(ParseContext* apCtx, const char* apName, int32_t* apValue, bool abOptional);
bool bnet_ConversionUtil_ConvertInteger64T_operator_call_bool(ParseContext* apCtx, const char* apName, int32_t* apValue, bool abOptional);
int bnet_ElementNode_GetString(bnet::ElementNode* apNode, const char* apName, StringView* apValue);
void bnet_JsonSubString_CopyTo_16_0(const StringView* apValue, FixedString16* apString);   // unescapes the JSON string
void bnet_VCCS_Fulfillment_Converter_ConvertDetails(bnet::ElementNode* apNode, ItemDetails* apDetails, uint64_t* apErrorOut, void* apLog);
void bnet_impl_detail_FixedString_format_512_0(void* apLog, const char* apFormat, const char* apA, const char* apB);

// src: exe string "ConvertItem" (the name this function gives itself in its error log)
void ConvertItem(bnet::ElementNode* apNode, Item* apItem, uint64_t* apErrorOut, void* apLog)
{
    // One reader context per value type read (bool, int, uint64).
    ParseContext kBoolCtx = { "ConvertItem", apNode, apErrorOut, apLog };
    ParseContext kIntCtx = { "ConvertItem", apNode, apErrorOut, apLog };
    ParseContext kCtx = { "ConvertItem", apNode, apErrorOut, apLog };

    if (!bnet_ConversionUtil_ConvertUnsignedInteger64T_operator_call_bool(&kCtx, "fulfillment_id", &apItem->uiFulfillmentId, false, false))
        return;

    StringView kDeliverableId = { 0, 0 };
    if (bnet_ElementNode_GetString(apNode, "deliverable_id", &kDeliverableId) == 0)
    {
        bnet_JsonSubString_CopyTo_16_0(&kDeliverableId, &apItem->kDeliverableId);

        bnet_VCCS_Fulfillment_Converter_ConvertDetails(apNode, &apItem->kDetails, apErrorOut, apLog);
        if (*apErrorOut != 0)
            return;

        int32_t iRepeatable;
        if (!bnet_ConversionUtil_ConvertIntegerT_operator_call(&kBoolCtx, "repeatable", &iRepeatable, false))
            return;
        apItem->bRepeatable = iRepeatable != 0;

        if (!bnet_ConversionUtil_ConvertInteger64T_operator_call_bool(&kIntCtx, "quantity", &apItem->iQuantity, false))
            return;

        uint64_t uiDisplayPriority;
        if (bnet_ConversionUtil_ConvertUnsignedInteger64T_operator_call_bool(&kCtx, "display_priority", &uiDisplayPriority, true, true))
            apItem->kDisplayPriority.Set(uiDisplayPriority);

        *apErrorOut = 0;
        return;
    }

    bnet_impl_detail_FixedString_format_512_0(apLog, "%s: \"%s\" not found in JSON", "ConvertItem", "deliverable_id");
    *apErrorOut = 0x2000000000005ull;
}
}   // namespace ns_bnet_VCCS_Fulfillment_Converter_ConvertItem
