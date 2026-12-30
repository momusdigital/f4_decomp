// Functions of bnet/Ugc/RefreshEntitlementRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "shared/Params.h"

// @f4 0x14263fab0
// src: PC_PDB_2019 0x14260aed0
struct _bnet_HttpRequest_ctor_bnet_std
{
    _bnet_HttpRequest_ctor_bnet_std(unsigned, const void*, const void*, unsigned, const void*, bool);
    virtual ~_bnet_HttpRequest_ctor_bnet_std();
};

// A declared-only destructor gives the construction an unwind state.
struct UnwindBase { ~UnwindBase(); };

// src: PC_PDB_2019 0x142674f30
struct ToValue
{
    const char* data;
    unsigned char gap08[8];
    const char* inlineEnd;
    unsigned char gap18[8];
    char inlineBuffer[0x10];
    unsigned char tail[0x700];

};

struct ArrayView
{
    const char** data;
    size_t count;
    ArrayView(const ArrayView&);
};


namespace bnet { namespace Ugc {

// src: PC_PDB_2019 0x14263fab0
struct RefreshEntitlementRequest : UnwindBase, _bnet_HttpRequest_ctor_bnet_std
{
    unsigned char pad[0x215d0];
    Params params;

    RefreshEntitlementRequest(const void* user, const void* global,
                              ArrayView products, const void* callback);
};

}}

extern "C" void bnet_BaseHttpRequest_AddBNETKey(void*);
extern "C" void bnet_BaseHttpRequest_AddFingerprint(void*);
extern "C" void bnet_BaseHttpRequest_AddUserToken_InternalUser(void*, const void*);
extern "C" void bnet_BaseHttpRequest_AddContentType(void*, const char*);
extern "C" void bnet_impl_JsonBuilder_ObjectBegin(void*);
extern "C" void bnet_impl_JsonBuilder_ArrayBegin_char(void*, const char*);
extern "C" void bnet_impl_JsonBuilder_AddSeparator(void*);
extern "C" void* bnet_impl_detail_ToValue_ctor_char(void*, const char*);
extern "C" size_t bnet_impl_StringUtil_CodePointLength_char(const char*);
extern "C" void bnet_impl_detail_FixedString_Append_4096_uint64(void*, const char*, size_t);
extern "C" void bnet_impl_JsonBuilder_ArrayEnd(void*);
extern "C" void bnet_impl_JsonBuilder_ObjectEnd(void*);
extern "C" void bnet_Logger_Log_bnet_BdkMemoryLogT(int, const char*, const char*);
extern void* bnet_Logger_s_logFct;
extern int bnet_Logger_s_minSeverity;
extern int bnet_Logger_s_maxDetail;
extern char str_FixedString_Warning_s_Add_BNET_FIXED_STR[];
extern void (*bnet_impl_detail_ToValue_ctor_helper)(const char*);
extern unsigned char bnet_Ugc_RefreshEntitlementRequest_vftable[];

bnet::Ugc::RefreshEntitlementRequest::RefreshEntitlementRequest(
    const void* user, const void* global, ArrayView products, const void* callback)
    : UnwindBase(),
      _bnet_HttpRequest_ctor_bnet_std(6, global, "/ugc-content/refresh-entitlement", 2, callback, false)
{
    *(void**)this = bnet_Ugc_RefreshEntitlementRequest_vftable;
    bnet_BaseHttpRequest_AddBNETKey(this);
    bnet_BaseHttpRequest_AddFingerprint(this);
    bnet_BaseHttpRequest_AddUserToken_InternalUser(this, user);
    bnet_BaseHttpRequest_AddContentType(this, "application/json");
    void* json = &this->params;
    bnet_impl_JsonBuilder_ObjectBegin(json);
    bnet_impl_JsonBuilder_ArrayBegin_char(json, "products");

    const char** item = products.data;
    const char** end = item + products.count;
    while (item != end)
    {
        const char* productId = *item;
        bnet_impl_JsonBuilder_AddSeparator(json);
        ToValue value;
        ToValue* str = (ToValue*)bnet_impl_detail_ToValue_ctor_char(&value, productId);
        __nop();
        const char* text = str->data;
        if (str->inlineEnd == text)
            text = str->inlineBuffer;
        if (text == 0)
        {
            if (bnet_Logger_s_logFct != 0 && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0)
                bnet_Logger_Log_bnet_BdkMemoryLogT((int)(size_t)text + 4, str_FixedString_Warning_s_Add_BNET_FIXED_STR, "Appending FixedString with nullptr");
        }
        else
        {
            size_t hash = bnet_impl_StringUtil_CodePointLength_char(text);
            bnet_impl_detail_FixedString_Append_4096_uint64(json, text, hash);
            __nop();
        }
        if (value.data)
            bnet_impl_detail_ToValue_ctor_helper(value.data);
        ++item;
    }
    bnet_impl_JsonBuilder_ArrayEnd(json);
    bnet_impl_JsonBuilder_ObjectEnd(json);
    __nop();
}
