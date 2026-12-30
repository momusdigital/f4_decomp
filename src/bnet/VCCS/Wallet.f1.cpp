// Functions of bnet/VCCS/Wallet in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <vector>

// @f4 0x142685690
// bnet::Url, named after its destructor.
class bnet_Url_dtor;
typedef bnet_Url_dtor Url;

void bnet_Url_ctor_char(Url* url, const char* text);
void bnet_Url_AppendQuery(Url* url, const char* key, const char* value);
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
    char local[32];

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
    const char* Data() const { return limit == first ? local : first; }
    NumberText& bnet_impl_detail_FixedString_format_32_1(const char* format, ...);
};

namespace bnet
{
namespace VCCS
{
namespace Currency
{
enum Id : int;
}
}
}

namespace bnet
{
namespace VCCS
{
namespace Wallet
{
// The original function is local to its source file; this namespace stands in for that file.
namespace WalletBalanceFile
{
// src: PDB 1.10.155 0x142685690
Url BuildUrl(Currency::Id currencyId)
{
    Url url("/wallet/balance");
    bnet_Url_AppendQuery(&url, "currency_id", NumberText().bnet_impl_detail_FixedString_format_32_1(str_d, currencyId).Data());
    return url;
}
}
}
}
}
