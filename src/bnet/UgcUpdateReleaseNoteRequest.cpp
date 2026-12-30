// Functions of bnet/UgcUpdateReleaseNoteRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <string.h>
#include "shared/Input.h"

// @f4 0x14263f580
struct OptionalCharPtr {
    const char* value;
    bool has;
    OptionalCharPtr();
    OptionalCharPtr(const OptionalCharPtr&);
    ~OptionalCharPtr() { if (has) has = false; }
};

// src: PC_PDB_2019 0x14260aed0
struct _bnet_HttpRequest_ctor_bnet_std
{
    _bnet_HttpRequest_ctor_bnet_std(unsigned, const void*, const void*, unsigned, const void*, bool);
    virtual ~_bnet_HttpRequest_ctor_bnet_std();
};

// The first declared-only destructor gives the construction an unwind state.
struct UnwindBase { ~UnwindBase(); };

namespace bnet {
// src: PC_PDB_2019 0x14263f580
struct UgcUpdateReleaseNoteRequest : UnwindBase, _bnet_HttpRequest_ctor_bnet_std
{
    unsigned char pad[0x215d0];
    struct Params {} params;
    UgcUpdateReleaseNoteRequest(const void* user, const void* global, const char* contentId,
                                const char* noteId, const char* note, OptionalCharPtr version,
                                const void* callback);
};
}

extern "C" void bnet_BaseHttpRequest_AddBNETKey(void*);
extern "C" void bnet_BaseHttpRequest_AddFingerprint(void*);
extern "C" void bnet_BaseHttpRequest_AddContentType(void*, const char*);
extern "C" void bnet_BaseHttpRequest_AddUserToken_User_bool(void*, const void*, bool);
extern "C" void bnet_impl_JsonBuilder_ObjectBegin(void*);
extern "C" void bnet_impl_JsonBuilder_AddKeyValue_char(void*, const char*, const void*);
extern "C" unsigned bnet_ConversionUtil_ToInt(const void*);
extern "C" void bnet_impl_JsonBuilder_AddKeyValue_int(void*, const char*, unsigned);
extern "C" void bnet_impl_JsonBuilder_ObjectEnd(void*);
extern unsigned char bnet_UgcUpdateReleaseNoteRequest_vftable[];

bnet::UgcUpdateReleaseNoteRequest::UgcUpdateReleaseNoteRequest(
    const void* user, const void* global, const char* contentId,
    const char* noteId, const char* note, OptionalCharPtr version, const void* callback)
    : UnwindBase(),
      _bnet_HttpRequest_ctor_bnet_std(6, global, "/ugc-content/update-release-note", 2, callback, false)
{
    __nop();
    *(void**)this = bnet_UgcUpdateReleaseNoteRequest_vftable;
    bnet_BaseHttpRequest_AddBNETKey(this);
    bnet_BaseHttpRequest_AddFingerprint(this);
    bnet_BaseHttpRequest_AddContentType(this, "application/json");
    bnet_BaseHttpRequest_AddUserToken_User_bool(this, user, true);
    void* params = &this->params;
    bnet_impl_JsonBuilder_ObjectBegin(params);
    bnet_impl_JsonBuilder_AddKeyValue_char(params, "content_id", contentId);
    bnet_impl_JsonBuilder_AddKeyValue_int(params, "note_id", bnet_ConversionUtil_ToInt(noteId));
    bnet_impl_JsonBuilder_AddKeyValue_char(params, "note", note);
    if (version.has)
        bnet_impl_JsonBuilder_AddKeyValue_char(params, "version_name", version.value);
    bnet_impl_JsonBuilder_ObjectEnd(params);
    __nop();
}

// @f4 0x14263f6b0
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

// @f4 0x14263f790
struct Target
{
    uint8_t field_0[0x18];
    void* field_18;
};

struct Owner
{
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void slot_4(void* output, void* value);
    uint8_t field_8[0x22640];
    Target* target;
};

void bnet_HttpRequest_SetResponseInfo_bnet_std(Owner* owner, Input* input, Input* again, void* extra, int flags);
uint32_t bnet_HttpResponse_GetCode(Input* input);
void* bnet_StatusCodeToUslError(uint32_t first, uint32_t second);
char bnet_HttpResponse_HasError(Input* input);
void bnet_impl_UniquePtrFactory_StaticCast_bnet_std_void_t(void* output, Target** target);

// Reads an input record, derives a value from it, then hands it to a virtual call or stores it in the target.
void* bnet_UgcUpdateReleaseNoteRequest_ApplyResponse(Owner* owner, void* output, Input* input, void* extra)
{
    bnet_HttpRequest_SetResponseInfo_bnet_std(owner, input, input, extra, 0);
    uint32_t first = input->field_4;
    uint32_t second = bnet_HttpResponse_GetCode(input);
    void* value = bnet_StatusCodeToUslError(first, second);
    if (bnet_HttpResponse_HasError(input))
    {
        owner->slot_4(output, value);
    }
    else
    {
        owner->target->field_18 = value;
        bnet_impl_UniquePtrFactory_StaticCast_bnet_std_void_t(output, &owner->target);
    }
    return output;
}
