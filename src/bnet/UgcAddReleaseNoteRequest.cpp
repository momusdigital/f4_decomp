// Functions of bnet/UgcAddReleaseNoteRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <new>

// @f4 0x14263e490
// bnet::UgcAddReleaseNoteRequest constructor: sets up the "add release note" UGC
// request and serialises content_id, note and platform into the JSON body.
// src: RTTI (vftable ??_7UgcAddReleaseNoteRequest@bnet@@6B@)

namespace bnet
{
    enum Platform
    {
        PLATFORM_UNKNOWN
    };

    const char* PlatformEnumToString(Platform platform);
}

void bnet_BaseHttpRequest_AddBNETKey(void* request);
void bnet_BaseHttpRequest_AddFingerprint(void* request);
void bnet_BaseHttpRequest_AddContentType(void* request, const char* contentType);
void bnet_BaseHttpRequest_AddUserToken_User_bool(void* request, const void* session, bool authenticate);
void bnet_impl_JsonBuilder_ObjectBegin(void* json);
void bnet_impl_JsonBuilder_AddKeyValue_char(void* json, const char* name, const char* value);
void bnet_impl_JsonBuilder_ObjectEnd(void* json);

extern void* bnet_UgcAddReleaseNoteRequest_vftable[];              // the request object's vftable
extern const char str_ugc_content_add_release_note[];         // "/ugc-content/add-release-note"
extern const char str_application_json[];         // "application/json"
extern const char str_content_id[];         // "content_id"
extern const char str_note[];         // "note"
extern const char str_platform[];         // "platform"

class _bnet_HttpRequest_ctor_UgcReleaseNote
{
public:
    _bnet_HttpRequest_ctor_UgcReleaseNote(int method, void* callback, const char* path, int version,
                   void* platform, bool authenticate);
    ~_bnet_HttpRequest_ctor_UgcReleaseNote();

    void* m_vftable;                           // +0x0000
    unsigned char m_requestState[0x215D0];     // +0x0008
    unsigned char m_jsonWriter[0x1070];        // +0x215D8
    void* m_completionContext;                 // +0x22648
};

namespace bnet
{
    class UgcAddReleaseNoteRequest : public _bnet_HttpRequest_ctor_UgcReleaseNote
    {
    public:
        UgcAddReleaseNoteRequest(const void* session, void* callback, const char* contentId,
                                 const char* note, Platform platform, void* platformInterface);
    };
}

bnet::UgcAddReleaseNoteRequest::UgcAddReleaseNoteRequest(const void* session, void* callback,
                                                         const char* contentId, const char* note,
                                                         Platform platform, void* platformInterface)
    : _bnet_HttpRequest_ctor_UgcReleaseNote(6, callback, str_ugc_content_add_release_note, 2, platformInterface, false)
{
    m_vftable = bnet_UgcAddReleaseNoteRequest_vftable;
    bnet_BaseHttpRequest_AddBNETKey(this);
    bnet_BaseHttpRequest_AddFingerprint(this);
    bnet_BaseHttpRequest_AddContentType(this, str_application_json);
    bnet_BaseHttpRequest_AddUserToken_User_bool(this, session, true);
    bnet_impl_JsonBuilder_ObjectBegin(m_jsonWriter);
    bnet_impl_JsonBuilder_AddKeyValue_char(m_jsonWriter, str_content_id, contentId);
    bnet_impl_JsonBuilder_AddKeyValue_char(m_jsonWriter, str_note, note);
    bnet_impl_JsonBuilder_AddKeyValue_char(m_jsonWriter, str_platform, bnet::PlatformEnumToString(platform));
    bnet_impl_JsonBuilder_ObjectEnd(m_jsonWriter);
}

// @f4 0x14263e640
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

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
