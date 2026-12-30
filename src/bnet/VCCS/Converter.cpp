// Functions of bnet/VCCS/Converter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <algorithm>
#include <vector>

// @f4 0x1426d8560
// Strings and data the function reads.
extern const unsigned char str_empty[];
extern const char str_price_id[];  // "price_id"
extern const char str_associated_media[];  // "associated_media"
extern const char str_tag[];  // "tag"
extern const char str_ConvertPrice[];  // "ConvertPrice"
extern const char str_ConvertPrice_price_id_had_invalid_value[];  // "ConvertPrice: \"price_id\" had invalid value %lld"
extern const char str_amount[];  // "amount"
extern const char str_original_amount[];  // "original_amount"
extern const char str_sale[];  // "sale"
extern const char str_start_time[];  // "start_time"
extern const char str_end_time[];  // "end_time"

struct ElementNode;
struct AssociatedMedia;

// src: PDB 1.10.155 bnet::BNetError is a 64-bit error code.
struct BNetError
{
    unsigned __int64 code;
};

// src: PDB 1.10.155 bnet::_impl::FixedString<512,0,0,bnet::_impl::StdAllocator<char> >
struct ServerMessage
{
    __int64 m_begin;
    __int64 m_end;
    __int64 m_capacity;
    __int64 m_length;
    char m_buffer[512];
};

// A character range inside the parsed document.  // src: PDB 1.10.155 bnet::JsonSubString
struct JsonSubString
{
    const char* m_begin;
    const char* m_end;
};

// src: PDB 1.10.155 bnet::_impl::FixedString<16,1,0,bnet::_impl::StdAllocator<char> >
struct CurrencyString
{
    char* m_begin;
    char* m_end;
    char* m_capacity;
    size_t m_length;
    char m_buffer[16];

    CurrencyString() : m_begin(0), m_capacity(0)
    {
        m_length = 0;
        m_buffer[0] = 0;
        m_end = m_begin;
    }
};

// src: PDB 1.10.155 bnet::_impl::FixedString<80,1,1,bnet::_impl::StdAllocator<char> >
struct CurrencyExternalId
{
    char* m_begin;
    char* m_end;
    char* m_capacity;
    size_t m_length;
    char m_buffer[80];

    CurrencyExternalId() : m_begin(0), m_capacity(0)
    {
        m_length = 0;
        m_buffer[0] = 0;
        m_end = m_begin;
    }
};

// src: PDB 1.10.155 bnet::_impl::_detail::FixedString<char,512,0,0,...>::format
char bnet_impl_detail_FixedString_format_512_0(ServerMessage* message, const char* format, ...);
// src: PDB 1.10.155 bnet::VCCS::Currency::Info::~Info(void)
void bnet_VCCS_Currency_Info_dtor(void* self);

// src: PDB 1.10.155 bnet::VCCS::Currency::Info, 0x0d8 bytes
struct StringRecord
{
    CurrencyString m_currency;                // 0x000
    CurrencyString m_currencyType;            // 0x030
    int m_currencyId;                         // 0x060
    CurrencyExternalId m_currencyExternalId;  // 0x068

    StringRecord()
    {
    }

    // src: PDB 1.10.155 Info::Info(Info&) and Info::operator=(Info&)
    StringRecord(const StringRecord& other);
    StringRecord& operator=(const StringRecord& other);

    ~StringRecord()
    {
        bnet_VCCS_Currency_Info_dtor(this);
    }
};

typedef StringRecord CurrencyInfo;

// src: PDB 1.10.155 bnet::detail::Optional<bnet::VCCS::Currency::Info>
struct CurrencyInfoSlot
{
    unsigned char m_data[216];  // std::_Align_type<double,216>
    bool m_hasData;             // 0x0d8

    CurrencyInfo* Get()
    {
        return reinterpret_cast<CurrencyInfo*>(m_data);
    }

    void Set(CurrencyInfo& value)
    {
        if (m_hasData)
            *Get() = value;
        else
        {
            new (Get()) CurrencyInfo(value);
            m_hasData = true;
        }
    }
};

// src: PDB 1.10.155 bnet::_impl::FixedVector<bnet::VCCS::AssociatedMedia,1,1,...>
struct AssociatedMediaArray
{
    unsigned char m_data[0x518];
};

// src: PDB 1.10.155 bnet::_impl::FixedString<200,1,1,bnet::_impl::StdAllocator<char> >
struct PriceTag
{
    char* m_begin;
    char* m_end;
    char* m_capacity;
    __int64 m_length;
    char m_buffer[200];
};

// src: PDB 1.10.155 bnet::VCCS::Price
struct Price
{
    int m_id;                          // 0x000
    unsigned __int64 m_amount;         // 0x008
    unsigned __int64 m_originalAmount; // 0x010
    bool m_isOnSale;                   // 0x018
    PriceTag m_tag;                    // 0x020
    __int64 m_startTime;               // 0x108
    __int64 m_endTime;                 // 0x110
    AssociatedMediaArray m_media;      // 0x118
    CurrencyInfoSlot m_currencyInfo;   // 0x630
};

// The reader every conversion helper in this file carries: the name it reports errors under, the node it
// reads, where the error goes and where the message goes.  // src: PDB 1.10.155 bnet::ConversionUtil
struct ConvertBase
{
    const char* m_readerName;
    ElementNode* m_node;
    BNetError* m_error;
    ServerMessage* m_message;

    ConvertBase(const char* readerName, ElementNode& node, BNetError& error, ServerMessage& message)
        : m_readerName(readerName), m_node(&node), m_error(&error), m_message(&message)
    {
    }
};

bool bnet_ConversionUtil_ConvertInteger64T_operator_call_bool(ConvertBase* self, const char* fieldName, __int64& value, bool required);
bool bnet_ConversionUtil_ConvertSizeTypeT_operator_call(ConvertBase* self, const char* fieldName, unsigned __int64& value, bool required);
bool bnet_ConversionUtil_ConvertBoolT_operator_call(ConvertBase* self, const char* fieldName, bool& value, bool required);
void bnet_ConversionUtil_ConvertArrayT_operator_call_VCCS_AssociatedMedia(ConvertBase* self, const char* fieldName,
                   void (*convert)(ElementNode&, AssociatedMedia&, BNetError&, ServerMessage&),
                   AssociatedMediaArray& value, bool required);
// src: PDB 1.10.155 bnet::VCCS::Converter::ConvertAssociatedMedia
void bnet_VCCS_Converter_ConvertAssociatedMedia(ElementNode& node, AssociatedMedia& media, BNetError& error, ServerMessage& message);
// src: PDB 1.10.155 bnet::VCCS::Currency::Converter::ConvertInfo
void bnet_VCCS_Currency_Converter_ConvertInfo(ElementNode* node, CurrencyInfo* info, BNetError& error, ServerMessage& message);
// src: PDB 1.10.155 bnet::ElementNode::GetString
int bnet_ElementNode_GetString(ElementNode* self, const char* fieldName, JsonSubString& value);
// src: PDB 1.10.155 bnet::JsonSubString::CopyTo<bnet::_impl::FixedString<200,1,1,...> >
void bnet_JsonSubString_CopyTo_200_1(JsonSubString* self, PriceTag& value);
// src: PDB 1.10.155 bnet::ElementNode::GetInteger
int bnet_ElementNode_GetInteger(ElementNode* self, const char* fieldName, int& value);
// src: PDB 1.10.155 bnet::ElementNode::GetNode
int bnet_ElementNode_GetNode(ElementNode* self, const char* fieldName, ElementNode** value);

namespace bnet
{
namespace VCCS
{
struct Converter
{
    // src: PDB 1.10.155
    static void ConvertPrice(ElementNode& node, Price& price, BNetError& error, ServerMessage& message);
};
}
}

// src: PDB 1.10.155 (bnet::VCCS::Converter::ConvertPrice) 0x1426d8560
void bnet::VCCS::Converter::ConvertPrice(ElementNode& node, Price& price, BNetError& error,
                                         ServerMessage& message)
{
    ConvertBase priceIdConverter(str_ConvertPrice, node, error, message);
    ConvertBase amountConverter(str_ConvertPrice, node, error, message);
    ConvertBase saleConverter(str_ConvertPrice, node, error, message);
    ConvertBase mediaConverter(str_ConvertPrice, node, error, message);

    error.code = 0;

    {
        __int64 priceId = 0;
        if (!bnet_ConversionUtil_ConvertInteger64T_operator_call_bool(&priceIdConverter, str_price_id, priceId, false))
            return;

        if (priceId < 0)
        {
            error.code = 0x2000000000006ui64;
            bnet_impl_detail_FixedString_format_512_0(&message, str_ConvertPrice_price_id_had_invalid_value, priceId);
            return;
        }

        price.m_id = static_cast<int>(priceId);
    }

    if (!bnet_ConversionUtil_ConvertSizeTypeT_operator_call(&amountConverter, str_amount, price.m_amount, false))
        return;

    if (!bnet_ConversionUtil_ConvertSizeTypeT_operator_call(&amountConverter, str_original_amount, price.m_originalAmount, false))
        return;

    if (!bnet_ConversionUtil_ConvertBoolT_operator_call(&saleConverter, str_sale, price.m_isOnSale, false))
        return;

    {
        JsonSubString tag;
        tag.m_begin = 0;
        tag.m_end = 0;
        if (bnet_ElementNode_GetString(&node, str_tag, tag) == 0)
            bnet_JsonSubString_CopyTo_200_1(&tag, price.m_tag);
    }

    bnet_ConversionUtil_ConvertArrayT_operator_call_VCCS_AssociatedMedia(&mediaConverter, str_associated_media, bnet_VCCS_Converter_ConvertAssociatedMedia, price.m_media, true);

    int startTime = 0;
    if (bnet_ElementNode_GetInteger(&node, str_start_time, startTime) == 0)
        price.m_startTime = static_cast<__int64>(startTime) * 10000000;

    int endTime = 0;
    if (bnet_ElementNode_GetInteger(&node, str_end_time, endTime) == 0)
        price.m_endTime = static_cast<__int64>(endTime) * 10000000;

    {
        CurrencyInfo info;
        bool ok = false;
        {
            ElementNode* priceNode;
            if (bnet_ElementNode_GetNode(&node, reinterpret_cast<const char*>(str_empty), &priceNode) == 0)
            {
                bnet_VCCS_Currency_Converter_ConvertInfo(priceNode, &info, error, message);
                ok = error.code == 0;
            }
        }
        if (ok)
            price.m_currencyInfo.Set(info);
    }
}
