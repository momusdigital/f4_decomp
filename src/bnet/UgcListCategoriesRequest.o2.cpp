// Functions of bnet/UgcListCategoriesRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <utility>
#include <new>
#include <stdexcept>
#include <vector>
#include <memory>

// @f4 0x14262fa10
struct Member {
    ~Member();   // 0x14260c2a0
};

struct Base {
    virtual ~Base();   // 0x14260c030
};

struct HttpRequest : public Base {
    char unk08[0x215d0];
    Member m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest();
};

// src: PDB 1.10.155
HttpRequest::~HttpRequest() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}

// @f4 0x142630230
// bnet::Url, named after its destructor.
class bnet_Url_dtor;
typedef bnet_Url_dtor Url;

void bnet_Url_ctor_char(Url* url, const char* text);
void bnet_Url_AppendQuery(Url* url, const char* key, const char* value);
extern const char* bnet_UgcListCategoriesRequest_ENDPOINT;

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

namespace bnet
{
class GlobalInfo;
}

const char* bnet_GlobalInfo_GetProduct(const bnet::GlobalInfo& info);

namespace bnet
{
class UgcListCategoriesRequest
{
private:
    static Url GenerateUrl(const GlobalInfo& info, bool ccMod);
};
}

// src: PDB 1.10.155 0x142630230
Url bnet::UgcListCategoriesRequest::GenerateUrl(const GlobalInfo& info, bool ccMod)
{
    Url url(bnet_UgcListCategoriesRequest_ENDPOINT);
    bnet_Url_AppendQuery(&url, "product", bnet_GlobalInfo_GetProduct(info));
    if (ccMod)
        bnet_Url_AppendQuery(&url, "cc_mod", "true");
    return url;
}
