// Functions of bnet/CMS/ListMessagesRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <memory>
#include <vector>

// @f4 0x142693240
extern const char str_application_json[];
extern const char str_cms_message[];
extern const unsigned char bnet_CMS_ListMessagesRequest_vftable[];
extern const char str_cms_product_id[];
extern const char str_cms_type_id[];
extern const char str_cms_platform_id[];
extern const char str_cms_lang[];

void bnet_BaseHttpRequest_AddBNETKey(void*);
void bnet_BaseHttpRequest_AddFingerprint(void*);
void bnet_BaseHttpRequest_AddContentType(void*, const char*);
void bnet_impl_JsonBuilder_ObjectBegin(void*);
void bnet_impl_JsonBuilder_AddKeyValue_int(void*, const char*, int);
int bnet_GlobalInfo_GetLanguage(void*);
const char* bnet_LanguageEnumToString(int);
void bnet_impl_JsonBuilder_AddKeyValue_char(void*, const char*, const char*);
void bnet_impl_JsonBuilder_ObjectEnd(void*);

struct _bnet_HttpRequest_ctor_CMS
{
    const unsigned char* vftable;
    char pad[0x215D0];
    char json[8];

    _bnet_HttpRequest_ctor_CMS(int, void*, const char*, int, void*, char);
    ~_bnet_HttpRequest_ctor_CMS();
};

struct CmsListMessagesRequest : _bnet_HttpRequest_ctor_CMS
{
    CmsListMessagesRequest(void*, int, int, int, void*);  // src: PDB 1.10.155
};

CmsListMessagesRequest::CmsListMessagesRequest(void* info, int platform,
                                               int productId, int typeId,
                                               void* callback)
    : _bnet_HttpRequest_ctor_CMS(15, info, str_cms_message, 1, callback, 0)
{
    vftable = bnet_CMS_ListMessagesRequest_vftable;
    bnet_BaseHttpRequest_AddBNETKey(this);
    bnet_BaseHttpRequest_AddFingerprint(this);
    bnet_BaseHttpRequest_AddContentType(this, str_application_json);
    char* j = &json[0];
    bnet_impl_JsonBuilder_ObjectBegin(j);
    bnet_impl_JsonBuilder_AddKeyValue_int(j, str_cms_product_id, productId);
    bnet_impl_JsonBuilder_AddKeyValue_int(j, str_cms_type_id, typeId);
    int cmsPlatform = 0;
    switch (platform) { case 3: cmsPlatform = 0; break; case 2: --platform; cmsPlatform = 0; break; case 1: --platform; cmsPlatform = 0; break; case 0: cmsPlatform = 0; break; default: cmsPlatform = 0; break; }
    bnet_impl_JsonBuilder_AddKeyValue_int(j, str_cms_platform_id, cmsPlatform);
    const char* lang = bnet_LanguageEnumToString(bnet_GlobalInfo_GetLanguage(info));
    bnet_impl_JsonBuilder_AddKeyValue_char(j, str_cms_lang, lang);
    bnet_impl_JsonBuilder_ObjectEnd(j);
}

// @f4 0x142693900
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
