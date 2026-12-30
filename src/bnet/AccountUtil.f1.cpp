// Functions of bnet/AccountUtil in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <utility>

// @f4 0x1426bc800
// bnet::Url, named after its destructor.
class bnet_Url_dtor;
typedef bnet_Url_dtor Url;

void bnet_Url_ctor_char(Url* url, const char* text);
void bnet_Url_AppendPath(Url* url, const char* segment);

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
size_t bnet_impl_StringUtil_CodePointLength_wchar_t(const wchar_t* text);

struct ConvertedSegment {
    char* first;
    char* last;
    char* limit;
    size_t length;
    char local[128];
    explicit ConvertedSegment(const wchar_t* name) : first(nullptr), limit(nullptr), length(0) {
        local[0] = 0;
        last = first;
        bnet_impl_FixedString_128_1_1_bnet_impl_StdAllocator_char_Set_uint64(name, bnet_impl_StringUtil_CodePointLength_wchar_t(name) + 1);
    }
    ~ConvertedSegment() {
        if (first) bnet_impl_detail_ToValue_ctor_helper(first);
    }
    const char* Data() const { return limit - first ? first : local; }
    void bnet_impl_FixedString_128_1_1_bnet_impl_StdAllocator_char_Set_uint64(const wchar_t*, size_t);
};
namespace bnet
{
class AccountUtil
{
public:
    static Url GenerateVerifyFingerprintUrl(const char* basePath, const wchar_t* account);
};
}

// src: PDB 1.10.155 0x1426bc800
Url bnet::AccountUtil::GenerateVerifyFingerprintUrl(const char* basePath, const wchar_t* account)
{
    Url url(basePath);
    ConvertedSegment segment(account);
    bnet_Url_AppendPath(&url, segment.Data());
    bnet_Url_AppendPath(&url, "verify");
    return url;
}
