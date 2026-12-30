// Functions of bnet/VCCS/Wallet/Converter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <utility>
#include <vector>

// @f4 0x1426cf8c0
namespace ns_bnet_VCCS_Wallet_Converter_ConvertBalance {
// src: string "VCCS::Wallet::ConvertBalance"

struct JsonValue;
struct Logger;

// Result code written back to the caller: the error number in the low half and its category in the high half; 0 on success.
typedef uint64_t ErrorCode;
static const ErrorCode ERROR_FIELD_NOT_FOUND = (0x20000ull << 32) | 5;

// A string returned by the JSON lookup.
struct JsonString {
    JsonString() : data(0), length(0) {}
    const char* data;
    size_t length;
};

// A wallet entry of the virtual currency service.
struct Wallet {
    uint32_t currencyId;
    uint32_t pad04;
    uint8_t externalId[0x70];
    int64_t balance;
};

// Field reader that reports missing fields against the parsing function's name.
struct JsonFieldReader {
    const char* functionName;
    const JsonValue* json;
    ErrorCode* result;
    Logger* log;
};

bool bnet_ConversionUtil_ConvertIntegerT_operator_call(JsonFieldReader* reader, const char* key, void* value, bool optional);
int bnet_ElementNode_GetString(const JsonValue* json, const char* key, JsonString* value);
void bnet_JsonSubString_CopyTo_80_1(JsonString* value, void* destination);
void bnet_impl_detail_FixedString_format_512_0(Logger* log, const char* format, ...);

// Reads a wallet entry (currency id, external id, balance) from its JSON object.
void bnet_VCCS_Wallet_Converter_ConvertBalance(const JsonValue* json, Wallet* wallet, ErrorCode* result, Logger* log)
{
    const char* functionName = "VCCS::Wallet::ConvertBalance";
    JsonFieldReader reader = { functionName, json, result, log };
    if (!bnet_ConversionUtil_ConvertIntegerT_operator_call(&reader, "currency_id", &wallet->currencyId, false))
        return;

    JsonString externalId;
    if (bnet_ElementNode_GetString(json, "currency_external_id", &externalId) == 0) {
        bnet_JsonSubString_CopyTo_80_1(&externalId, wallet->externalId);
        if (bnet_ConversionUtil_ConvertIntegerT_operator_call(&reader, "balance", &wallet->balance, false))
            *result = 0;
    } else {
        bnet_impl_detail_FixedString_format_512_0(log, "%s: \"%s\" not found in JSON", functionName, "currency_external_id");
        *result = ERROR_FIELD_NOT_FOUND;
    }
}
}   // namespace ns_bnet_VCCS_Wallet_Converter_ConvertBalance

// @f4 0x1426cf9c0
namespace ns_bnet_VCCS_Wallet_Converter_ConvertPurchaseResult {
namespace std {
// src: MSVC 2012 runtime
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);
}

// The SDK's free hook (StdAllocator::deallocate calls through it).
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

namespace bnet {
namespace _impl {

// Inline element storage: raw bytes, or a plain array for pointers.
template <class T, int N>
struct FixedStorage {
    __declspec(align(8)) char acBytes[N * sizeof(T)];
    T* Get() { return acBytes; }
    const T* Get() const { return acBytes; }
};

template <class T> class StdAllocator;

// A vector with room for N elements inline; past that it moves into its heap vector.  src: bnet SDK (mangled names)
template <class T, int N, int A, class Allocator>
class FixedVector {
public:
    FixedVector() : m_pFirst(0), m_pLast(0), m_pEnd(0), m_uiSize(0) {}
    ~FixedVector()
    {
        if (m_pFirst) {
            bnet_impl_detail_ToValue_ctor_helper(m_pFirst);
        }
    }

    __forceinline size_t size() const { return m_uiSize; }
    __forceinline bool UsesFixed() const { return m_pFirst == m_pLast; }
    __forceinline T* Fixed() { return m_acFixed; }
    __forceinline const T* Fixed() const { return m_acFixed; }
    __forceinline size_t HeapCapacity() const { return m_pEnd - m_pFirst; }
    __forceinline size_t capacity() const { return !UsesFixed() ? HeapCapacity() : N; }

    __forceinline const T* begin() const { return UsesFixed() ? Fixed() : m_pFirst; }
    __forceinline const T* end() const { return !UsesFixed() ? m_pFirst + m_uiSize : Fixed() + m_uiSize; }

    __forceinline T& operator[](size_t auiIndex) { return !UsesFixed() ? m_pFirst[auiIndex] : Fixed()[auiIndex]; }

    // Resizes to the count.
    void bnet_impl_FixedVector_resize_CdpChunk(size_t auiCount);

    T* m_pFirst;        // 00
    T* m_pLast;         // 08
    T* m_pEnd;          // 10
    size_t m_uiSize;    // 18
    char m_acFixed[N * sizeof(T)];  // 20
};


// The SDK's allocation hook (StdAllocator::allocate calls through it).
extern void* (*bnet_impl_Memory_s_allocator)(size_t);

// A fixed vector of pointers; every operation is written here, as the SDK headers define them.
template <class T, int N, int A, class Allocator>
class FixedVector<T*, N, A, Allocator> {
public:
    FixedVector() : m_pFirst(0), m_pLast(0), m_pEnd(0), m_uiSize(0) {}
    ~FixedVector()
    {
        if (m_pFirst) {
            bnet_impl_detail_ToValue_ctor_helper(m_pFirst);
        }
    }

    size_t size() const { return m_uiSize; }
    bool UsesFixed() const { return m_pFirst == m_pLast; }
    T** Fixed() { return m_acFixed; }
    T* const* Fixed() const { return m_acFixed; }
    size_t HeapCapacity() const { return m_pEnd - m_pFirst; }
    size_t capacity() const { return !UsesFixed() ? HeapCapacity() : N; }
    T* const* begin() const { return UsesFixed() ? Fixed() : m_pFirst; }
    T* const* end() const { return !UsesFixed() ? m_pFirst + m_uiSize : Fixed() + m_uiSize; }
    T* const& operator[](size_t auiIndex) const { return !UsesFixed() ? m_pFirst[auiIndex] : Fixed()[auiIndex]; }

    void clear()
    {
        if (!UsesFixed()) {
            m_pLast = m_pFirst;
        }
        m_uiSize = 0;
    }

    void Reallocate(size_t auiCount)
    {
        T** pNew = (bnet_impl_Memory_s_allocator(auiCount * sizeof(T*)));
        size_t uiUsed = m_pLast - m_pFirst;
        for (size_t i = 0; i < uiUsed; ++i) {
            pNew[i] = m_pFirst[i];
        }
        if (m_pFirst) {
            bnet_impl_detail_ToValue_ctor_helper(m_pFirst);
        }
        m_pFirst = pNew;
        m_pLast = pNew + uiUsed;
        m_pEnd = pNew + auiCount;
    }

    void reserve(size_t auiCount)
    {
        if (auiCount > capacity() && HeapCapacity() < auiCount) {
            if (auiCount > (size_t)-1 / sizeof(T*)) {
                std::_Xlength_error("vector<T> too long");
            }
            Reallocate(auiCount);
        }
    }

    void HeapPushBack(T* apValue)
    {
        if (m_pLast == m_pEnd) {
            Reallocate((m_pEnd - m_pFirst) * 2 + 1);
        }
        *m_pLast++ = apValue;
        m_uiSize = m_pLast - m_pFirst;
    }

    void push_back(T* apValue)
    {
        if (!UsesFixed()) {
            HeapPushBack(apValue);
        } else if (m_uiSize + 1 > N) {
            Reallocate(m_uiSize + 1);
            for (size_t i = 0; i < m_uiSize; ++i) {
                *m_pLast++ = Fixed()[i];
            }
            HeapPushBack(apValue);
        } else {
            Fixed()[m_uiSize++] = apValue;
        }
    }

    T** m_pFirst;       // 00
    T** m_pLast;        // 08
    T** m_pEnd;         // 10
    size_t m_uiSize;    // 18
    char m_acFixed[N * sizeof(T*)];    // 20
};

// A string with inline room; longer text goes to the heap part.  src: bnet SDK (mangled names)
template <size_t Capacity>
class HeapString {
public:
    HeapString() : m_pFirst(0), m_pEnd(0), m_uiSize(0)
    {
        m_acBuffer[0] = 0;
        m_pLast = 0;
    }
    ~HeapString() throw()
    {
        if (m_pFirst) {
            bnet_impl_detail_ToValue_ctor_helper(m_pFirst);
        }
    }

    char* m_pFirst;
    char* m_pLast;
    char* m_pEnd;
    size_t m_uiSize;
    char m_acBuffer[Capacity];
};

// A string with a fixed buffer.
template <size_t Capacity>
class TextBuffer {
public:
    // Appends text (FixedString::Append).
    void bnet_impl_detail_FixedString_Append_char_512_0_uint64(const char* apText, size_t auiLength);

    TextBuffer& operator=(const char* apText)
    {
        m_uiSize = 0;
        m_acBuffer[0] = 0;
        bnet_impl_detail_FixedString_Append_char_512_0_uint64(apText, bnet_impl_StringUtil_CodePointLength_char(apText));
        return *this;
    }

    // char_traits length.
    static size_t bnet_impl_StringUtil_CodePointLength_char(const char* apText);

    uint64_t m_uiUnused;
    size_t m_uiSize;
    char m_acBuffer[Capacity];
};

}  // namespace _impl

class ElementNode {
public:
    enum ErrorCode {
        kOK = 0
    };

    template <class Vector>
    __declspec(noalias) ErrorCode GetElementNodeArray(const char* apName, Vector& arNodes) const;

    // Reads the named int child.
    ErrorCode bnet_ElementNode_GetInteger(const char* apName, int* apValue) const;
    // Reads the named string child.
    ErrorCode bnet_ElementNode_GetString(const char* apName, struct StringRef* apValue) const;
    // Reads the named unsigned 64-bit child.
    ErrorCode bnet_ElementNode_GetUnsignedLongLong(const char* apName, uint64_t* apValue) const;

    char acHeader[0x30];
    size_t m_uiChildCount;          // 30
    const ElementNode* m_pChildren; // 38
    uint64_t m_uiUnused40;
};

// The SDK's error codes.
enum BNetError : unsigned __int64 {
    BNET_OK = 0
};

// A view of a string in the reply.
struct StringRef {
    StringRef() : pText(0), uiLength(0) {}

    // Copies into the transaction id.
    void bnet_JsonSubString_CopyTo_37_1(_impl::TextBuffer<0x40>* apText) const;

    const char* pText;
    size_t uiLength;
};

// Owns an object and the function that deletes it.  src: bnet SDK (mangled names: bnet::UniquePtr)
template <class T>
class UniquePtr {
public:
    typedef void (*Deleter)(T*);

    // Takes the object, with the SDK's default deleter.
    explicit UniquePtr(T* apObject);
    ~UniquePtr()
    {
        if (m_pDeleter) {
            m_pDeleter(m_pObject);
        }
    }

    UniquePtr& operator=(UniquePtr&& arOther)
    {
        Swap(arOther);
        arOther.reset();
        return *this;
    }

    void Swap(UniquePtr& arOther)
    {
        Deleter pDeleter = m_pDeleter;
        m_pDeleter = arOther.m_pDeleter;
        arOther.m_pDeleter = pDeleter;
        T* pObject = m_pObject;
        m_pObject = arOther.m_pObject;
        arOther.m_pObject = pObject;
    }

    void reset()
    {
        if (m_pDeleter) {
            m_pDeleter(m_pObject);
        }
        m_pObject = 0;
    }

    T& operator*() const { return *m_pObject; }

    T* m_pObject;
    Deleter m_pDeleter;
};

// A unique pointer built by the SDK's out-of-line constructor.
template <class T>
class UniquePtrTemp_bnet_impl_UniquePtrFactory_Create_Mapping : public UniquePtr<T> {
public:
    explicit UniquePtrTemp_bnet_impl_UniquePtrFactory_Create_Mapping(T* apObject);
};

namespace VCCS {
namespace Wallet {

// One entitlement mapping of a purchase (layout opaque here: filled by its parser).
struct EntitlementMapping {
    char acData[0x170];
};

typedef _impl::FixedVector<EntitlementMapping, 5, 1, _impl::StdAllocator<EntitlementMapping> > EntitlementMappingArray;

// The result of a purchase.  src: f4decomp_symbols.json (UniquePtr<PurchaseResult>), layout from the code
struct PurchaseResult {
    UniquePtr<EntitlementMappingArray> spMappings;     // 00
    _impl::TextBuffer<0x40> kTransactionId;             // 10
};

}  // namespace Wallet
}  // namespace VCCS

}  // namespace bnet

typedef bnet::_impl::TextBuffer<0x200> Unknown_ErrorText;

// What a reply parser carries: the reply's name, its root, the error and its text.
struct Unknown_Context {
    const char* pName;
    const bnet::ElementNode* pRoot;
    bnet::BNetError* pError;
    Unknown_ErrorText* pErrorText;
};

// "%s: \"%s\" not found in JSON".
extern const char str_s_s_not_found_in_JSON[];

// Formats into the error text.
void bnet_impl_detail_FixedString_format_512_0(Unknown_ErrorText* apText, const char* apFormat, ...);

typedef bool (*Unknown_Parser)(const bnet::ElementNode* apNode, bnet::VCCS::Wallet::EntitlementMapping* apItem,
    bnet::BNetError* apError, Unknown_ErrorText* apErrorText);

// Parses one entitlement mapping.
bool bnet_Entitlements_Converter_ConvertMapping(const bnet::ElementNode* apNode, bnet::VCCS::Wallet::EntitlementMapping* apItem,
    bnet::BNetError* apError, Unknown_ErrorText* apErrorText);

// Parses the named array of the reply with the given element parser.
bool bnet_ConversionUtil_ConvertArrayT_operator_call_Entitlements_Mapping_bool(const Unknown_Context& arContext, const char* apName, Unknown_Parser apParse,
    bnet::VCCS::Wallet::EntitlementMappingArray& arItems, bool abOptional);

// "VCCS::Wallet::ConvertPurchaseResult", "mtx_transaction_id", "entitlement_mappings".
extern const char str_VCCS_Wallet_ConvertPurchaseResult[];
extern const char str_mtx_transaction_id[];
extern const char str_entitlement_mappings[];

// Reads the transaction id into the result.
inline bool ReadTransactionId(const bnet::ElementNode* apRoot, bnet::VCCS::Wallet::PurchaseResult* apResult)
{
    bnet::StringRef kTransactionId;
    if (apRoot->bnet_ElementNode_GetString(str_mtx_transaction_id, &kTransactionId) != bnet::ElementNode::kOK) {
        return false;
    }
    kTransactionId.bnet_JsonSubString_CopyTo_37_1(&apResult->kTransactionId);
    return true;
}

// Reads a purchase result: its transaction id and its entitlement mappings.
// src: reasoned from the code (bnet SDK VCCS::Wallet::ConvertPurchaseResult, named by its own error text)
void bnet_VCCS_Wallet_Converter_ConvertPurchaseResult(const bnet::ElementNode* apRoot, bnet::VCCS::Wallet::PurchaseResult* apResult,
    bnet::BNetError* apError, Unknown_ErrorText* apErrorText)
{
    Unknown_Context kContext = { str_VCCS_Wallet_ConvertPurchaseResult, apRoot, apError, apErrorText };
    if (ReadTransactionId(apRoot, apResult)) {
        apResult->spMappings = bnet::UniquePtrTemp_bnet_impl_UniquePtrFactory_Create_Mapping<bnet::VCCS::Wallet::EntitlementMappingArray>(
            new (bnet::_impl::bnet_impl_Memory_s_allocator(sizeof(bnet::VCCS::Wallet::EntitlementMappingArray))) bnet::VCCS::Wallet::EntitlementMappingArray);
        if (bnet_ConversionUtil_ConvertArrayT_operator_call_Entitlements_Mapping_bool(kContext, str_entitlement_mappings, bnet_Entitlements_Converter_ConvertMapping, *apResult->spMappings, false)) {
            *apError = bnet::BNET_OK;
        }
    } else {
        bnet_impl_detail_FixedString_format_512_0(apErrorText, str_s_s_not_found_in_JSON, str_VCCS_Wallet_ConvertPurchaseResult, str_mtx_transaction_id);
        *apError = static_cast<bnet::BNetError>(0x0002000000000005ull);
    }
}
}   // namespace ns_bnet_VCCS_Wallet_Converter_ConvertPurchaseResult
