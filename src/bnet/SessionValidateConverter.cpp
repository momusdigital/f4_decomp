// Functions of bnet/SessionValidateConverter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSSimpleList.h"
#include <intrin.h>
#include "Setting.h"
#include <chrono>

// @f4 0x1426c5510
// The SDK's free hook (StdAllocator::deallocate calls through it).
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

namespace bnet {
namespace _impl {

template <class T> class StdAllocator;

// A string with a fixed buffer.
template <size_t Capacity>
class TextBuffer {
public:
    TextBuffer& operator=(const char* apText)
    {
        m_uiSize = 0;
        m_acBuffer[0] = 0;
        bnet_impl_detail_FixedString_Append_char_512_0_uint64(apText, bnet_impl_StringUtil_CodePointLength_char(apText));
        return *this;
    }

    // Appends text (FixedString::Append).
    void bnet_impl_detail_FixedString_Append_char_512_0_uint64(const char* apText, size_t auiLength);
    // char_traits length.
    static size_t bnet_impl_StringUtil_CodePointLength_char(const char* apText);

    uint64_t m_uiUnused;
    size_t m_uiSize;
    char m_acBuffer[Capacity];
};

namespace _detail {

template <class T, int Capacity, int A, int B, class Allocator> class FixedString;

}  // namespace _detail

typedef _detail::FixedString<char, 32, 1, 1, StdAllocator<char> > ShortString;

}  // namespace _impl

struct StringRef;

}  // namespace bnet

// Parses a \u escape at the text into the string; returns how many characters it used.
size_t bnet_impl_StringUtil_UTF16toUTF8_32_1(const char* apText, int aiLength, bnet::_impl::ShortString* apString);
// The character an escape letter stands for.
char bnet_JsonSubString_GetSpecialChar(char acLetter);

namespace bnet {
namespace _impl {
namespace _detail {

// A string with inline room; longer text goes to the heap part.  src: bnet SDK (mangled names)
template <class T, int Capacity, int A, int B, class Allocator>
class FixedString {
public:
    FixedString() : m_pFirst(0), m_pEnd(0), m_uiSize(0)
    {
        m_acBuffer[0] = 0;
        m_pLast = 0;
    }
    FixedString(FixedString& arOther);
    FixedString(FixedString&& arOther);
    ~FixedString() throw()
    {
        if (m_pFirst) {
            bnet_impl_detail_ToValue_ctor_helper(m_pFirst);
        }
    }

    size_t capacity() const { return m_pEnd - m_pFirst; }
    const T* c_str() const { return capacity() != 0 ? m_pFirst : m_acBuffer; }

    friend void UnescapeInto(const StringRef& arView, ShortString& arString);

private:
    void Append(const T* apText, size_t auiLength);

    T* m_pFirst;
    T* m_pLast;
    T* m_pEnd;
    size_t m_uiSize;
    T m_acBuffer[Capacity];
};

}  // namespace _detail

typedef _detail::FixedString<char, 64, 1, 1, StdAllocator<char> > NameString;

}  // namespace _impl
}  // namespace bnet

// An id string.  src: f4decomp_symbols.json (its move constructor)
struct LocalFixedString {
    LocalFixedString(LocalFixedString& arOther);
    LocalFixedString(LocalFixedString&& arOther);
    ~LocalFixedString()
    {
        if (m_pFirst) {
            bnet_impl_detail_ToValue_ctor_helper(m_pFirst);
        }
    }

    char* m_pFirst;
    char* m_pLast;
    char* m_pEnd;
    size_t m_uiSize;
    char m_acBuffer[0x28];
};

namespace bnet {

// A view of a string in the reply.
struct StringRef {
    StringRef() : pText(0), uiLength(0) {}
    void clear()
    {
        pText = 0;
        uiLength = 0;
    }

    // Copies into an id string.
    void bnet_JsonSubString_CopyTo_40_1(LocalFixedString* apString) const;
    // Copies into a name string.
    void bnet_JsonSubString_CopyTo_64_1(_impl::NameString* apString) const;
    // The text as a name string.
    _impl::NameString bnet_JsonSubString_str_64_1() const;
    // The text as a short string.
    _impl::ShortString bnet_JsonSubString_str_32_1() const;
    // The text as an id string.
    LocalFixedString bnet_JsonSubString_str_40_1() const;

    const char* pText;
    size_t uiLength;
};

namespace _impl {
namespace _detail {

// Unescapes the text into the string (UnescapeString for this string type).
__forceinline void UnescapeInto(const StringRef& arView, ShortString& arString)
{
    const char* pText = arView.pText;
    const char* pEnd = arView.pText + arView.uiLength;
    bool bEscaped = false;
    for (; pText != pEnd; ++pText) {
        char cChar;
        if (bEscaped) {
            if (*pText == 'u') {
                pText += bnet_impl_StringUtil_UTF16toUTF8_32_1(pText - 1, 6, &arString) - 2;
                bEscaped = false;
                continue;
            }
            bEscaped = false;
            cChar = bnet_JsonSubString_GetSpecialChar(*pText);
        } else if (*pText == '\\') {
            bEscaped = true;
            continue;
        } else {
            cChar = *pText;
        }
        arString.Append(&cChar, 1);
    }
}

}  // namespace _detail
}  // namespace _impl

// One element of a parsed reply.
class ElementNode {
public:
    enum ErrorCode {
        kOK = 0
    };

    // Reads the named object child.
    ErrorCode GetNode(const char* apName, const ElementNode** appNode) const;
    // Reads the named string child.
    ErrorCode GetString(const char* apName, StringRef* apValue) const;
};

typedef _impl::TextBuffer<0x200> ErrorText;

}  // namespace bnet

// A point in time, in ticks.
class Unknown_Time {
public:
    int64_t Ticks() const { return m_iTicks; }

private:
    int64_t m_iTicks;
};

// Reads times from the reply, reporting a missing one.
struct Unknown_ConvertTime {
    // Reads the named seconds-from-now child as a time; zero when it is missing.
    Unknown_Time bnet_SessionValidateConverter_CreateValidateSessionData_helper(const char* apName) const;

    const bnet::ElementNode* pNode;
    bnet::ErrorText* pErrorText;
};

// An external account: name, platform, id and secondary id.  src: layout from the code
class Unknown_ExternalAccount {
public:
    // Builds the account from its strings (the constructor).
    static Unknown_ExternalAccount bnet_SessionExternalAccountInfo_ctor_FixedString(bnet::_impl::NameString aName, bnet::_impl::ShortString aPlatform,
        LocalFixedString aId, LocalFixedString aSecondaryId);
    __forceinline ~Unknown_ExternalAccount() { bnet_SessionExternalAccountInfo_dtor(); }

    // Copies the account (operator=).
    void bnet_SessionExternalAccountInfo_operator_assign(const Unknown_ExternalAccount& arOther);
    // Destroys the strings.
    void bnet_SessionExternalAccountInfo_dtor();

private:
    char acData[0x130];
};

// Reads the named time's ticks.
__forceinline int64_t GetTicks(const Unknown_ConvertTime& arConvert, const char* apName)
{
    Unknown_Time kTime = arConvert.bnet_SessionValidateConverter_CreateValidateSessionData_helper(apName);
    return kTime.Ticks();
}

// A validated session.  src: layout from the code
struct Unknown_Session {
    LocalFixedString kToken;                   // 000
    LocalFixedString kMasterAccountId;         // 048
    bnet::_impl::NameString kUsername;              // 090
    bnet::_impl::NameString kApplicationId;         // 0f0
    char acUnk150[0x18];                            // 150
    int iLanguage;                                  // 168
    int iScope;                                     // 16c
    Unknown_ExternalAccount kExternal;            // 170
};

// Formats into the error text.
void bnet_impl_detail_FixedString_format_512_0(bnet::ErrorText* apText, const char* apFormat, ...);
// The scope flags of a scope string.
int bnet_SessionType_AccountScopeStringToEnum(const char* apScope);
// The language code of a language name.
int bnet_LanguageStringToEnum(const char* apLanguage);

// The field names, the caller's name, the "not found" formats.
extern const char str_ConvertValidateSession[];
extern const char str_application_id[];
extern const char str_external_account_id[];
extern const char str_external_account[];
extern const char str_external_platform[];
extern const char str_external_secondary_id[];
extern const char str_external_username[];
extern const char str_lang[];
extern const char str_master_account_id[];
extern const char str_scope[];
extern const char str_time_to_expire[];
extern const char str_time_to_refresh[];
extern const char str_username[];
extern const char str_s_s_not_found_in_JSON[];
extern const char str_external_account_not_found_in_Json[];
extern const char str_id[];
extern const char str_exp[];
extern const char str_Expiration_point_was_set_before_the_refr[];

// Reads a validated session: token, names, scope, language, the external account and the times.
// src: reasoned from the code (bnet SDK ConvertValidateSession, named by its own error text)
void bnet_SessionValidateConverter_CreateValidateSessionData(const bnet::ElementNode* apNode, Unknown_Session* apSession, uint64_t* apError,
    bnet::ErrorText* apErrorText)
{
    {
        bnet::StringRef kValue;
        if (apNode->GetString(str_id, &kValue) == bnet::ElementNode::kOK) {
            kValue.bnet_JsonSubString_CopyTo_40_1(&apSession->kToken);
            kValue.clear();
            if (apNode->GetString(str_username, &kValue) == bnet::ElementNode::kOK) {
                kValue.bnet_JsonSubString_CopyTo_64_1(&apSession->kUsername);
                kValue.clear();
                if (apNode->GetString(str_application_id, &kValue) == bnet::ElementNode::kOK) {
                    kValue.bnet_JsonSubString_CopyTo_64_1(&apSession->kApplicationId);
                } else {
                    bnet_impl_detail_FixedString_format_512_0(apErrorText, str_s_s_not_found_in_JSON, str_ConvertValidateSession, str_application_id);
                    *apError = 0x0002000000000005ull;
                    return;
                }
            } else {
                bnet_impl_detail_FixedString_format_512_0(apErrorText, str_s_s_not_found_in_JSON, str_ConvertValidateSession, str_username);
                *apError = 0x0002000000000005ull;
                return;
            }
        } else {
            bnet_impl_detail_FixedString_format_512_0(apErrorText, str_s_s_not_found_in_JSON, str_ConvertValidateSession, str_id);
            *apError = 0x0002000000000005ull;
            return;
        }
        kValue.clear();
        if (apNode->GetString(str_master_account_id, &kValue) == bnet::ElementNode::kOK) {
            kValue.bnet_JsonSubString_CopyTo_40_1(&apSession->kMasterAccountId);
        } else {
            bnet_impl_detail_FixedString_format_512_0(apErrorText, str_s_s_not_found_in_JSON, str_ConvertValidateSession, str_master_account_id);
            *apError = 0x0002000000000005ull;
        }
        {
            bnet::_impl::ShortString kScope;
            kValue.clear();
            if (apNode->GetString(str_scope, &kValue) == bnet::ElementNode::kOK) {
                UnescapeInto(kValue, kScope);
                apSession->iScope = bnet_SessionType_AccountScopeStringToEnum(kScope.c_str());
            } else {
                bnet_impl_detail_FixedString_format_512_0(apErrorText, str_s_s_not_found_in_JSON, str_ConvertValidateSession, str_scope);
                *apError = 0x0002000000000005ull;
                return;
            }
        }
        {
            bnet::_impl::ShortString kLanguage;
            kValue.clear();
            if (apNode->GetString(str_lang, &kValue) == bnet::ElementNode::kOK) {
                UnescapeInto(kValue, kLanguage);
            } else {
                bnet_impl_detail_FixedString_format_512_0(apErrorText, str_s_s_not_found_in_JSON, str_ConvertValidateSession, str_lang);
                *apError = 0x0002000000000005ull;
            }
            apSession->iLanguage = bnet_LanguageStringToEnum(kLanguage.c_str());
        }
    }
    {
        const bnet::ElementNode* pExternal;
        if (apNode->GetNode(str_external_account, &pExternal) != bnet::ElementNode::kOK) {
            *apError = 0x0002000000000005ull;
            *apErrorText = str_external_account_not_found_in_Json;
        }
        bnet::StringRef kUsername;
        pExternal->GetString(str_external_username, &kUsername);
        bnet::StringRef kPlatform;
        pExternal->GetString(str_external_platform, &kPlatform);
        bnet::StringRef kAccountId;
        pExternal->GetString(str_external_account_id, &kAccountId);
        bnet::StringRef kSecondaryId;
        pExternal->GetString(str_external_secondary_id, &kSecondaryId);
        Unknown_ExternalAccount kAccount = Unknown_ExternalAccount::bnet_SessionExternalAccountInfo_ctor_FixedString(
            kUsername.bnet_JsonSubString_str_64_1(), kPlatform.bnet_JsonSubString_str_32_1(), kAccountId.bnet_JsonSubString_str_40_1(), kSecondaryId.bnet_JsonSubString_str_40_1());
        apSession->kExternal.bnet_SessionExternalAccountInfo_operator_assign(kAccount);
        {
            Unknown_ConvertTime kConvertTime = { apNode, apErrorText };
            int64_t iExpire = GetTicks(kConvertTime, str_time_to_expire);
            if (iExpire == 0) {
                *apError = 0x0002000000000005ull;
            } else if (GetTicks(kConvertTime, str_exp) == 0) {
                *apError = 0x0002000000000005ull;
            } else {
                int64_t iRefresh = GetTicks(kConvertTime, str_time_to_refresh);
                if (iRefresh == 0) {
                    *apError = 0x0002000000000005ull;
                } else if (iExpire < iRefresh) {
                    *apErrorText = str_Expiration_point_was_set_before_the_refr;
                    *apError = 0x0002000000000006ull;
                } else {
                    *apError = 0;
                }
            }
        }
    }
}
