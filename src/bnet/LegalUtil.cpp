// Functions of bnet/LegalUtil in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <vector>
#include <new>

// @f4 0x1426ba070
namespace ns_bnet_LegalUtil_GenerateAcceptUrl {
// bnet::Url, named after its destructor.
class bnet_Url_dtor;
typedef bnet_Url_dtor Url;

void bnet_Url_ctor_char(Url* url, const char* text);
void bnet_Url_AppendPath(Url* url, const char* segment);
extern const char str_d[];

class bnet_Url_dtor
{
public:
    bnet_Url_dtor(const char* text) { bnet_Url_ctor_char(this, text); }
    ~bnet_Url_dtor();

    char* first;
    char* last;
    char* limit;
    uint64_t length;
    char local[4000];
    char delimiters[2];
};

extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

// A number formatted as text.
struct NumberText
{
    char* first;
    char* last;
    char* limit;
    uint64_t length;
    char local[16];

    NumberText() : first(nullptr), limit(nullptr), length(0)
    {
        local[0] = 0;
        last = first;
    }
    ~NumberText()
    {
        if (first)
            bnet_impl_detail_ToValue_ctor_helper(first);
    }
    const char* Data() const { return limit - first ? first : local; }
    NumberText& bnet_impl_detail_FixedString_format_16_1(const char* format, ...);
};

namespace bnet
{
class LegalUtil
{
public:
    static Url GenerateAcceptUrl(const char* basePath, int documentId);
};
}

// src: PDB 1.10.155 0x1426ba070
Url bnet::LegalUtil::GenerateAcceptUrl(const char* basePath, int documentId)
{
    Url url(basePath);
    NumberText number;
    number.bnet_impl_detail_FixedString_format_16_1(str_d, documentId);
    bnet_Url_AppendPath(&url, number.Data());
    return url;
}
}   // namespace ns_bnet_LegalUtil_GenerateAcceptUrl

// @f4 0x1426ba130
namespace ns_bnet_LegalUtil_GenerateListRequiredUrl_GlobalInfo {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* apBlock);   // the library's deallocator

namespace bnet {
namespace _impl {

template <class T>
class StdAllocator {
};

namespace _detail {

// The heap part of a FixedString: it frees the block the characters moved to once they outgrew the buffer.
template <class T, class Allocator>
class FixedStringStorage {
public:
    FixedStringStorage() : pBegin(0), pCapacity(0) {}
    ~FixedStringStorage() {
        if (pBegin)
            bnet_impl_detail_ToValue_ctor_helper(pBegin);
    }

protected:
    T* pBegin;
    T* pEnd;
    T* pCapacity;
};

// src: the shared map's FixedString<char,32,1,1,StdAllocator<char> >::Append.
template <class T, int N, int A, int B, class Allocator>
class FixedString : public FixedStringStorage<T, Allocator> {
public:
    explicit FixedString(const T* apText) {
        Clear();
        Append(apText);
    }
    void Clear() {
        uiLength = 0;
        acBuffer[0] = 0;
        this->pEnd = this->pBegin;
    }

private:
    void Append(const T* apText);

    unsigned __int64 uiLength;
    T acBuffer[N];
};

}  // namespace _detail
}  // namespace _impl

namespace Legal {

// A document format name held in a fixed-size string.
class DocumentFormat {
public:
    explicit DocumentFormat(const char* customFormat)
        : m_format(customFormat) {}

private:
    _impl::_detail::FixedString<char, 32, 1, 1, _impl::StdAllocator<char> > m_format;
};

}  // namespace Legal

enum Platform {
    PlatformNone
};

enum Country {
    CountryNone
};

enum Language {
    LanguageNone
};

// The result handed back: a built url with its length and capacity.
class Url {
public:
    ~Url();

    void* pData;
    unsigned __int64 uiSize;
    unsigned __int64 uiCapacity;
};

// The account's global settings: whether a default document format is in use, and the language.
class GlobalInfo {
};

class LegalUtil {
public:
    static Url GenerateListRequiredUrl(const GlobalInfo& arInfo, const char* apSource, Platform aiPlatform,
                                       Country aiCountry);
};

}  // namespace bnet

bool bnet_GlobalInfo_HasDefaultLegalDocumentFormat(const bnet::GlobalInfo* apInfo);         // whether a default document format is in use
const char* bnet_GlobalInfo_GetDefaultLegalDocumentFormat(const bnet::GlobalInfo* apInfo);   // the default document format
int bnet_GlobalInfo_GetLanguage(const bnet::GlobalInfo* apInfo);           // the account's language
const char* bnet_LanguageEnumToString(int aiLanguage);                   // the language's code
bnet::Url bnet_ListRequiredUrl_Legal(const char* apSource, int aiPlatform, const char* apLanguage,
                        const bnet::Legal::DocumentFormat& arFormat, int aiCountry);
bnet::Url bnet_ListRequiredUrl(const char* apSource, int aiPlatform, const char* apLanguage, int aiCountry);

// src: PDB 1.10.155 0x1426ba130
bnet::Url bnet::LegalUtil::GenerateListRequiredUrl(const GlobalInfo& arInfo, const char* apSource,
                                                   Platform aiPlatform, Country aiCountry) {
    if (bnet_GlobalInfo_HasDefaultLegalDocumentFormat(&arInfo)) {
        bnet::Legal::DocumentFormat format(bnet_GlobalInfo_GetDefaultLegalDocumentFormat(&arInfo));
        const char* language = bnet_LanguageEnumToString(bnet_GlobalInfo_GetLanguage(&arInfo));
        return bnet_ListRequiredUrl_Legal(apSource, (int)aiPlatform, language, format, (int)aiCountry);
    }
    const char* language = bnet_LanguageEnumToString(bnet_GlobalInfo_GetLanguage(&arInfo));
    return bnet_ListRequiredUrl(apSource, (int)aiPlatform, language, (int)aiCountry);
}
}   // namespace ns_bnet_LegalUtil_GenerateListRequiredUrl_GlobalInfo

// @f4 0x1426ba250
namespace ns_bnet_LegalUtil_GenerateListRequiredUrl_GlobalInfo_Language {
extern int RemapCodes8And11(int language);

namespace bnet {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

namespace _impl {
template <class T> class StdAllocator : public std::allocator<T> {
public:
    template<class U> struct rebind { typedef StdAllocator<U> other; };
    void deallocate(T* data, size_t) { bnet_impl_detail_ToValue_ctor_helper(data); }
    T* allocate(size_t);
};
namespace _detail {
template<class Char, size_t Capacity, int Grow, int Flags, class Allocator>
class FixedString {
public:
    FixedString(const Char* text) : length(0) {
        buffer[0] = 0;
        overflow.clear();
        Append(text);
    }
private:
    void Append(const Char* text);
    std::vector<Char, Allocator> overflow;
    size_t length;
    Char buffer[Capacity];
};
}
}

typedef _impl::_detail::FixedString<char, 32, 1, 1, _impl::StdAllocator<char> > FormatString;
namespace Legal {
class DocumentFormat {
public:
    DocumentFormat(const char* text) : name(text) {}
    FormatString name;
};
}
class Url {
public:
    ~Url();
private:
    _impl::_detail::FixedString<char, 4000, 1, 1, _impl::StdAllocator<char> > text;
    bool hasParameters;
    char separator;
};
class ClientContext;
enum Platform : int;
enum Country : int;
extern bool bnet_GlobalInfo_HasDefaultLegalDocumentFormat(const ClientContext* context);
extern const char* bnet_GlobalInfo_GetDefaultLegalDocumentFormat(const ClientContext* context);
extern const char* bnet_LanguageEnumToString(int language);
extern Url bnet_ListRequiredUrl_Legal(const char* path, Platform platform, const char* language,
                         const Legal::DocumentFormat& format, Country country);
extern Url bnet_ListRequiredUrl(const char* path, Platform platform, const char* language, Country country);

Url bnet_LegalUtil_GenerateListRequiredUrl_GlobalInfo_Language(const ClientContext* context, const char* path, Platform platform, int language, Country country)
{
    if (bnet_GlobalInfo_HasDefaultLegalDocumentFormat(context)) {
        Legal::DocumentFormat format(bnet_GlobalInfo_GetDefaultLegalDocumentFormat(context));
        const char* locale = bnet_LanguageEnumToString(RemapCodes8And11(language));
        return bnet_ListRequiredUrl_Legal(path, platform, locale, format, country);
    }
    const char* locale = bnet_LanguageEnumToString(RemapCodes8And11(language));
    return bnet_ListRequiredUrl(path, platform, locale, country);
}
}
}   // namespace ns_bnet_LegalUtil_GenerateListRequiredUrl_GlobalInfo_Language
