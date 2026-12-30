// Functions of bnet/HttpRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <vector>
#include <algorithm>
#include <intrin.h>
#include <emmintrin.h>
#include <utility>
#include <stdexcept>
#include <stdlib.h>
#include <type_traits>
#include <stddef.h>
#include <chrono>
#include "shared/HttpResp.h"
#include "shared/RawBody.h"

// @f4 0x14260ca10
namespace ns_bnet_HttpRequest_AddUserAgentHeader_bnet_std {
extern "C" {
    extern const wchar_t str_X_BNET_Agent[];
    extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
    unsigned long long bnet_impl_StringUtil_CodePointLength_wchar_t(const wchar_t* s);
}
void bnet_impl_detail_FixedString_Append_wchar_t_48_uint64(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetStringBase {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase() : ptr(0), len(0) {}
    ~NetStringBase() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetString48 : NetStringBase {
    wchar_t buf[48];

    NetString48(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = bnet_impl_StringUtil_CodePointLength_wchar_t(s);
        bnet_impl_detail_FixedString_Append_wchar_t_48_uint64(this, s, l);
    }
    ~NetString48() {}
};

NetString2000 bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(const void* globalInfo);
void bnet_BaseHttpRequest_AddHeader(void* req, const NetString48& name, const NetString2000& val);

struct HttpRequest {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest::AddUserAgentHeader(const void* globalInfo) {
    bnet_BaseHttpRequest_AddHeader(this, NetString48(str_X_BNET_Agent), bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(globalInfo));
}
}   // namespace ns_bnet_HttpRequest_AddUserAgentHeader_bnet_std

// @f4 0x14260f250
namespace ns_bnet_HttpRequest_SetResponseInfo_bnet_std {
struct FixedStr;
extern "C" void bnet_impl_detail_FixedString_Append_char_512_0_uint64(FixedStr* dst, const char* src, size_t len);

struct FixedStr {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr& o) {
        len = 0;
        buf[0] = 0;
        bnet_impl_detail_FixedString_Append_char_512_0_uint64(this, o.buf, o.len);
    }
};

struct ErrorBlock {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr msg;
    FixedStr detail;
};

struct ResultObj {
    uint8_t pad[0x20];
    ErrorBlock err;
};

struct ReqHandler {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj* result;

    void OnHttpError(HttpResp* resp);
};

extern "C" RawBody* bnet_HttpResponse_GetErrorMessage(HttpResp* resp, RawBody* out);
extern "C" void bnet_JsonSubString_CopyTo_512(RawBody* body, FixedStr* out);
extern "C" uint32_t bnet_HttpResponse_GetCode(HttpResp* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler::OnHttpError(HttpResp* resp) {
    RawBody rawBody;
    RawBody* bodyPtr = bnet_HttpResponse_GetErrorMessage(resp, &rawBody);
    FixedStr bodyStr;
    bodyStr.Clear();
    bnet_JsonSubString_CopyTo_512(bodyPtr, &bodyStr);

    ErrorBlock err;
    err.statusCode = resp->statusCode;
    err.errorCode = bnet_HttpResponse_GetCode(resp);
    err.msg.Assign(bodyStr);

    ResultObj* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    bnet_impl_detail_FixedString_Append_char_512_0_uint64(dm, err.msg.buf, mlen);

    FixedStr* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    bnet_impl_detail_FixedString_Append_char_512_0_uint64(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = bnet_HttpResponse_GetCode(resp);
    void* mapped = ((void* (*)(ReqHandler*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler*, void*))vt[6])(this, mapped);
}
}   // namespace ns_bnet_HttpRequest_SetResponseInfo_bnet_std

// @f4 0x142623100
namespace ns_bnet_HttpRequest_AddUserAgentHeader_UgcPagedContentListResult {
extern "C" {
    extern const wchar_t str_X_BNET_Agent[];
    extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
    unsigned long long bnet_impl_StringUtil_CodePointLength_wchar_t(const wchar_t* s);
}
void bnet_impl_detail_FixedString_Append_wchar_t_48_uint64(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetStringBase {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase() : ptr(0), len(0) {}
    ~NetStringBase() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetString48 : NetStringBase {
    wchar_t buf[48];

    NetString48(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = bnet_impl_StringUtil_CodePointLength_wchar_t(s);
        bnet_impl_detail_FixedString_Append_wchar_t_48_uint64(this, s, l);
    }
    ~NetString48() {}
};

NetString2000 bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(const void* globalInfo);
void bnet_BaseHttpRequest_AddHeader(void* req, const NetString48& name, const NetString2000& val);

struct HttpRequest {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest::AddUserAgentHeader(const void* globalInfo) {
    bnet_BaseHttpRequest_AddHeader(this, NetString48(str_X_BNET_Agent), bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(globalInfo));
}
}   // namespace ns_bnet_HttpRequest_AddUserAgentHeader_UgcPagedContentListResult

// @f4 0x142623b80
namespace ns_bnet_HttpRequest_SetResponseInfo_UgcPagedContentListResult {
struct FixedStr;
extern "C" void bnet_impl_detail_FixedString_Append_char_512_0_uint64(FixedStr* dst, const char* src, size_t len);

struct FixedStr {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr& o) {
        len = 0;
        buf[0] = 0;
        bnet_impl_detail_FixedString_Append_char_512_0_uint64(this, o.buf, o.len);
    }
};

struct ErrorBlock {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr msg;
    FixedStr detail;
};

struct ResultObj {
    uint8_t pad[0x30];
    ErrorBlock err;
};

struct ReqHandler {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj* result;

    void OnHttpError(HttpResp* resp);
};

extern "C" RawBody* bnet_HttpResponse_GetErrorMessage(HttpResp* resp, RawBody* out);
extern "C" void bnet_JsonSubString_CopyTo_512(RawBody* body, FixedStr* out);
extern "C" uint32_t bnet_HttpResponse_GetCode(HttpResp* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler::OnHttpError(HttpResp* resp) {
    RawBody rawBody;
    RawBody* bodyPtr = bnet_HttpResponse_GetErrorMessage(resp, &rawBody);
    FixedStr bodyStr;
    bodyStr.Clear();
    bnet_JsonSubString_CopyTo_512(bodyPtr, &bodyStr);

    ErrorBlock err;
    err.statusCode = resp->statusCode;
    err.errorCode = bnet_HttpResponse_GetCode(resp);
    err.msg.Assign(bodyStr);

    ResultObj* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    bnet_impl_detail_FixedString_Append_char_512_0_uint64(dm, err.msg.buf, mlen);

    FixedStr* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    bnet_impl_detail_FixedString_Append_char_512_0_uint64(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = bnet_HttpResponse_GetCode(resp);
    void* mapped = ((void* (*)(ReqHandler*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler*, void*))vt[6])(this, mapped);
}
}   // namespace ns_bnet_HttpRequest_SetResponseInfo_UgcPagedContentListResult

// @f4 0x142625ff0
namespace ns_bnet_HttpRequest_AddUserAgentHeader_Count {
extern "C" {
    extern const wchar_t str_X_BNET_Agent[];
    extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
    unsigned long long bnet_impl_StringUtil_CodePointLength_wchar_t(const wchar_t* s);
}
void bnet_impl_detail_FixedString_Append_wchar_t_48_uint64(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetStringBase {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase() : ptr(0), len(0) {}
    ~NetStringBase() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetString48 : NetStringBase {
    wchar_t buf[48];

    NetString48(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = bnet_impl_StringUtil_CodePointLength_wchar_t(s);
        bnet_impl_detail_FixedString_Append_wchar_t_48_uint64(this, s, l);
    }
    ~NetString48() {}
};

NetString2000 bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(const void* globalInfo);
void bnet_BaseHttpRequest_AddHeader(void* req, const NetString48& name, const NetString2000& val);

struct HttpRequest {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest::AddUserAgentHeader(const void* globalInfo) {
    bnet_BaseHttpRequest_AddHeader(this, NetString48(str_X_BNET_Agent), bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(globalInfo));
}
}   // namespace ns_bnet_HttpRequest_AddUserAgentHeader_Count

// @f4 0x142626830
namespace ns_bnet_HttpRequest_SetResponseInfo_Count {
struct FixedStr;
extern "C" void bnet_impl_detail_FixedString_Append_char_512_0_uint64(FixedStr* dst, const char* src, size_t len);

struct FixedStr {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr& o) {
        len = 0;
        buf[0] = 0;
        bnet_impl_detail_FixedString_Append_char_512_0_uint64(this, o.buf, o.len);
    }
};

struct ErrorBlock {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr msg;
    FixedStr detail;
};

struct ResultObj {
    uint8_t pad[0x30];
    ErrorBlock err;
};

struct ReqHandler {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj* result;

    void OnHttpError(HttpResp* resp);
};

extern "C" RawBody* bnet_HttpResponse_GetErrorMessage(HttpResp* resp, RawBody* out);
extern "C" void bnet_JsonSubString_CopyTo_512(RawBody* body, FixedStr* out);
extern "C" uint32_t bnet_HttpResponse_GetCode(HttpResp* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler::OnHttpError(HttpResp* resp) {
    RawBody rawBody;
    RawBody* bodyPtr = bnet_HttpResponse_GetErrorMessage(resp, &rawBody);
    FixedStr bodyStr;
    bodyStr.Clear();
    bnet_JsonSubString_CopyTo_512(bodyPtr, &bodyStr);

    ErrorBlock err;
    err.statusCode = resp->statusCode;
    err.errorCode = bnet_HttpResponse_GetCode(resp);
    err.msg.Assign(bodyStr);

    ResultObj* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    bnet_impl_detail_FixedString_Append_char_512_0_uint64(dm, err.msg.buf, mlen);

    FixedStr* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    bnet_impl_detail_FixedString_Append_char_512_0_uint64(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = bnet_HttpResponse_GetCode(resp);
    void* mapped = ((void* (*)(ReqHandler*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler*, void*))vt[6])(this, mapped);
}
}   // namespace ns_bnet_HttpRequest_SetResponseInfo_Count

// @f4 0x1426282b0
namespace ns_bnet_HttpRequest_AddUserAgentHeader_UgcType {
extern "C" {
    extern const wchar_t str_X_BNET_Agent[];
    extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
    unsigned long long bnet_impl_StringUtil_CodePointLength_wchar_t(const wchar_t* s);
}
void bnet_impl_detail_FixedString_Append_wchar_t_48_uint64(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetStringBase {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase() : ptr(0), len(0) {}
    ~NetStringBase() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetString48 : NetStringBase {
    wchar_t buf[48];

    NetString48(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = bnet_impl_StringUtil_CodePointLength_wchar_t(s);
        bnet_impl_detail_FixedString_Append_wchar_t_48_uint64(this, s, l);
    }
    ~NetString48() {}
};

NetString2000 bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(const void* globalInfo);
void bnet_BaseHttpRequest_AddHeader(void* req, const NetString48& name, const NetString2000& val);

struct HttpRequest {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest::AddUserAgentHeader(const void* globalInfo) {
    bnet_BaseHttpRequest_AddHeader(this, NetString48(str_X_BNET_Agent), bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(globalInfo));
}
}   // namespace ns_bnet_HttpRequest_AddUserAgentHeader_UgcType

// @f4 0x142628a10
namespace ns_bnet_HttpRequest_SetResponseInfo_UgcType {
struct FixedStr;
extern "C" void bnet_impl_detail_FixedString_Append_char_512_0_uint64(FixedStr* dst, const char* src, size_t len);

struct FixedStr {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr& o) {
        len = 0;
        buf[0] = 0;
        bnet_impl_detail_FixedString_Append_char_512_0_uint64(this, o.buf, o.len);
    }
};

struct ErrorBlock {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr msg;
    FixedStr detail;
};

struct ResultObj {
    uint8_t pad[0x20];
    ErrorBlock err;
};

struct ReqHandler {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj* result;

    void OnHttpError(HttpResp* resp);
};

extern "C" RawBody* bnet_HttpResponse_GetErrorMessage(HttpResp* resp, RawBody* out);
extern "C" void bnet_JsonSubString_CopyTo_512(RawBody* body, FixedStr* out);
extern "C" uint32_t bnet_HttpResponse_GetCode(HttpResp* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler::OnHttpError(HttpResp* resp) {
    RawBody rawBody;
    RawBody* bodyPtr = bnet_HttpResponse_GetErrorMessage(resp, &rawBody);
    FixedStr bodyStr;
    bodyStr.Clear();
    bnet_JsonSubString_CopyTo_512(bodyPtr, &bodyStr);

    ErrorBlock err;
    err.statusCode = resp->statusCode;
    err.errorCode = bnet_HttpResponse_GetCode(resp);
    err.msg.Assign(bodyStr);

    ResultObj* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    bnet_impl_detail_FixedString_Append_char_512_0_uint64(dm, err.msg.buf, mlen);

    FixedStr* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    bnet_impl_detail_FixedString_Append_char_512_0_uint64(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = bnet_HttpResponse_GetCode(resp);
    void* mapped = ((void* (*)(ReqHandler*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler*, void*))vt[6])(this, mapped);
}
}   // namespace ns_bnet_HttpRequest_SetResponseInfo_UgcType

// @f4 0x142629ce0
namespace ns_bnet_HttpRequest_AddUserAgentHeader_UniquePtr_UgcContent {
extern "C" {
    extern const wchar_t str_X_BNET_Agent[];
    extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
    unsigned long long bnet_impl_StringUtil_CodePointLength_wchar_t(const wchar_t* s);
}
void bnet_impl_detail_FixedString_Append_wchar_t_48_uint64(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetStringBase {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase() : ptr(0), len(0) {}
    ~NetStringBase() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetString48 : NetStringBase {
    wchar_t buf[48];

    NetString48(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = bnet_impl_StringUtil_CodePointLength_wchar_t(s);
        bnet_impl_detail_FixedString_Append_wchar_t_48_uint64(this, s, l);
    }
    ~NetString48() {}
};

NetString2000 bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(const void* globalInfo);
void bnet_BaseHttpRequest_AddHeader(void* req, const NetString48& name, const NetString2000& val);

struct HttpRequest {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest::AddUserAgentHeader(const void* globalInfo) {
    bnet_BaseHttpRequest_AddHeader(this, NetString48(str_X_BNET_Agent), bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(globalInfo));
}
}   // namespace ns_bnet_HttpRequest_AddUserAgentHeader_UniquePtr_UgcContent

// @f4 0x14262a160
namespace ns_bnet_HttpRequest_SetResponseInfo_UniquePtr_UgcContent {
struct FixedStr;
extern "C" void bnet_impl_detail_FixedString_Append_char_512_0_uint64(FixedStr* dst, const char* src, size_t len);

struct FixedStr {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr& o) {
        len = 0;
        buf[0] = 0;
        bnet_impl_detail_FixedString_Append_char_512_0_uint64(this, o.buf, o.len);
    }
};

struct ErrorBlock {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr msg;
    FixedStr detail;
};

struct ResultObj {
    uint8_t pad[0x30];
    ErrorBlock err;
};

struct ReqHandler {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj* result;

    void OnHttpError(HttpResp* resp);
};

extern "C" RawBody* bnet_HttpResponse_GetErrorMessage(HttpResp* resp, RawBody* out);
extern "C" void bnet_JsonSubString_CopyTo_512(RawBody* body, FixedStr* out);
extern "C" uint32_t bnet_HttpResponse_GetCode(HttpResp* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler::OnHttpError(HttpResp* resp) {
    RawBody rawBody;
    RawBody* bodyPtr = bnet_HttpResponse_GetErrorMessage(resp, &rawBody);
    FixedStr bodyStr;
    bodyStr.Clear();
    bnet_JsonSubString_CopyTo_512(bodyPtr, &bodyStr);

    ErrorBlock err;
    err.statusCode = resp->statusCode;
    err.errorCode = bnet_HttpResponse_GetCode(resp);
    err.msg.Assign(bodyStr);

    ResultObj* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    bnet_impl_detail_FixedString_Append_char_512_0_uint64(dm, err.msg.buf, mlen);

    FixedStr* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    bnet_impl_detail_FixedString_Append_char_512_0_uint64(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = bnet_HttpResponse_GetCode(resp);
    void* mapped = ((void* (*)(ReqHandler*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler*, void*))vt[6])(this, mapped);
}
}   // namespace ns_bnet_HttpRequest_SetResponseInfo_UniquePtr_UgcContent

// @f4 0x14262ab10
namespace ns_bnet_HttpRequest_AddUserAgentHeader_UgcUploadDetails {
extern "C" {
    extern const wchar_t str_X_BNET_Agent[];
    extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
    unsigned long long bnet_impl_StringUtil_CodePointLength_wchar_t(const wchar_t* s);
}
void bnet_impl_detail_FixedString_Append_wchar_t_48_uint64(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetStringBase {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase() : ptr(0), len(0) {}
    ~NetStringBase() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetString48 : NetStringBase {
    wchar_t buf[48];

    NetString48(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = bnet_impl_StringUtil_CodePointLength_wchar_t(s);
        bnet_impl_detail_FixedString_Append_wchar_t_48_uint64(this, s, l);
    }
    ~NetString48() {}
};

NetString2000 bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(const void* globalInfo);
void bnet_BaseHttpRequest_AddHeader(void* req, const NetString48& name, const NetString2000& val);

struct HttpRequest {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest::AddUserAgentHeader(const void* globalInfo) {
    bnet_BaseHttpRequest_AddHeader(this, NetString48(str_X_BNET_Agent), bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(globalInfo));
}
}   // namespace ns_bnet_HttpRequest_AddUserAgentHeader_UgcUploadDetails

// @f4 0x14262b030
namespace ns_bnet_HttpRequest_SetResponseInfo_UgcUploadDetails {
struct FixedStr;
extern "C" void bnet_impl_detail_FixedString_Append_char_512_0_uint64(FixedStr* dst, const char* src, size_t len);

struct FixedStr {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr& o) {
        len = 0;
        buf[0] = 0;
        bnet_impl_detail_FixedString_Append_char_512_0_uint64(this, o.buf, o.len);
    }
};

struct ErrorBlock {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr msg;
    FixedStr detail;
};

struct ResultObj {
    uint8_t pad[0x30];
    ErrorBlock err;
};

struct ReqHandler {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj* result;

    void OnHttpError(HttpResp* resp);
};

extern "C" RawBody* bnet_HttpResponse_GetErrorMessage(HttpResp* resp, RawBody* out);
extern "C" void bnet_JsonSubString_CopyTo_512(RawBody* body, FixedStr* out);
extern "C" uint32_t bnet_HttpResponse_GetCode(HttpResp* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler::OnHttpError(HttpResp* resp) {
    RawBody rawBody;
    RawBody* bodyPtr = bnet_HttpResponse_GetErrorMessage(resp, &rawBody);
    FixedStr bodyStr;
    bodyStr.Clear();
    bnet_JsonSubString_CopyTo_512(bodyPtr, &bodyStr);

    ErrorBlock err;
    err.statusCode = resp->statusCode;
    err.errorCode = bnet_HttpResponse_GetCode(resp);
    err.msg.Assign(bodyStr);

    ResultObj* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    bnet_impl_detail_FixedString_Append_char_512_0_uint64(dm, err.msg.buf, mlen);

    FixedStr* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    bnet_impl_detail_FixedString_Append_char_512_0_uint64(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = bnet_HttpResponse_GetCode(resp);
    void* mapped = ((void* (*)(ReqHandler*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler*, void*))vt[6])(this, mapped);
}
}   // namespace ns_bnet_HttpRequest_SetResponseInfo_UgcUploadDetails

// @f4 0x14262cc50
namespace ns_bnet_HttpRequest_AddUserAgentHeader_UgcCreationResult {
extern "C" {
    extern const wchar_t str_X_BNET_Agent[];
    extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
    unsigned long long bnet_impl_StringUtil_CodePointLength_wchar_t(const wchar_t* s);
}
void bnet_impl_detail_FixedString_Append_wchar_t_48_uint64(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetStringBase {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase() : ptr(0), len(0) {}
    ~NetStringBase() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetString48 : NetStringBase {
    wchar_t buf[48];

    NetString48(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = bnet_impl_StringUtil_CodePointLength_wchar_t(s);
        bnet_impl_detail_FixedString_Append_wchar_t_48_uint64(this, s, l);
    }
    ~NetString48() {}
};

NetString2000 bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(const void* globalInfo);
void bnet_BaseHttpRequest_AddHeader(void* req, const NetString48& name, const NetString2000& val);

struct HttpRequest {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest::AddUserAgentHeader(const void* globalInfo) {
    bnet_BaseHttpRequest_AddHeader(this, NetString48(str_X_BNET_Agent), bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(globalInfo));
}
}   // namespace ns_bnet_HttpRequest_AddUserAgentHeader_UgcCreationResult

// @f4 0x14262d180
namespace ns_bnet_HttpRequest_SetResponseInfo_UgcCreationResult {
struct FixedStr;
extern "C" void bnet_impl_detail_FixedString_Append_char_512_0_uint64(FixedStr* dst, const char* src, size_t len);

struct FixedStr {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr& o) {
        len = 0;
        buf[0] = 0;
        bnet_impl_detail_FixedString_Append_char_512_0_uint64(this, o.buf, o.len);
    }
};

struct ErrorBlock {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr msg;
    FixedStr detail;
};

struct ResultObj {
    uint8_t pad[0x30];
    ErrorBlock err;
};

struct ReqHandler {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj* result;

    void OnHttpError(HttpResp* resp);
};

extern "C" RawBody* bnet_HttpResponse_GetErrorMessage(HttpResp* resp, RawBody* out);
extern "C" void bnet_JsonSubString_CopyTo_512(RawBody* body, FixedStr* out);
extern "C" uint32_t bnet_HttpResponse_GetCode(HttpResp* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler::OnHttpError(HttpResp* resp) {
    RawBody rawBody;
    RawBody* bodyPtr = bnet_HttpResponse_GetErrorMessage(resp, &rawBody);
    FixedStr bodyStr;
    bodyStr.Clear();
    bnet_JsonSubString_CopyTo_512(bodyPtr, &bodyStr);

    ErrorBlock err;
    err.statusCode = resp->statusCode;
    err.errorCode = bnet_HttpResponse_GetCode(resp);
    err.msg.Assign(bodyStr);

    ResultObj* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    bnet_impl_detail_FixedString_Append_char_512_0_uint64(dm, err.msg.buf, mlen);

    FixedStr* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    bnet_impl_detail_FixedString_Append_char_512_0_uint64(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = bnet_HttpResponse_GetCode(resp);
    void* mapped = ((void* (*)(ReqHandler*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler*, void*))vt[6])(this, mapped);
}
}   // namespace ns_bnet_HttpRequest_SetResponseInfo_UgcCreationResult

// @f4 0x14262e7e0
namespace ns_bnet_HttpRequest_AddUserAgentHeader_UgcContent_25 {
extern "C" {
    extern const wchar_t str_X_BNET_Agent[];
    extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
    unsigned long long bnet_impl_StringUtil_CodePointLength_wchar_t(const wchar_t* s);
}
void bnet_impl_detail_FixedString_Append_wchar_t_48_uint64(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetStringBase {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase() : ptr(0), len(0) {}
    ~NetStringBase() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetString48 : NetStringBase {
    wchar_t buf[48];

    NetString48(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = bnet_impl_StringUtil_CodePointLength_wchar_t(s);
        bnet_impl_detail_FixedString_Append_wchar_t_48_uint64(this, s, l);
    }
    ~NetString48() {}
};

NetString2000 bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(const void* globalInfo);
void bnet_BaseHttpRequest_AddHeader(void* req, const NetString48& name, const NetString2000& val);

struct HttpRequest {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest::AddUserAgentHeader(const void* globalInfo) {
    bnet_BaseHttpRequest_AddHeader(this, NetString48(str_X_BNET_Agent), bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(globalInfo));
}
}   // namespace ns_bnet_HttpRequest_AddUserAgentHeader_UgcContent_25

// @f4 0x14262ebd0
namespace ns_bnet_HttpRequest_SetResponseInfo_UgcContent_25 {
struct FixedStr;
extern "C" void bnet_impl_detail_FixedString_Append_char_512_0_uint64(FixedStr* dst, const char* src, size_t len);

struct FixedStr {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr& o) {
        len = 0;
        buf[0] = 0;
        bnet_impl_detail_FixedString_Append_char_512_0_uint64(this, o.buf, o.len);
    }
};

struct ErrorBlock {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr msg;
    FixedStr detail;
};

struct ResultObj {
    uint8_t pad[0x30];
    ErrorBlock err;
};

struct ReqHandler {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj* result;

    void OnHttpError(HttpResp* resp);
};

extern "C" RawBody* bnet_HttpResponse_GetErrorMessage(HttpResp* resp, RawBody* out);
extern "C" void bnet_JsonSubString_CopyTo_512(RawBody* body, FixedStr* out);
extern "C" uint32_t bnet_HttpResponse_GetCode(HttpResp* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler::OnHttpError(HttpResp* resp) {
    RawBody rawBody;
    RawBody* bodyPtr = bnet_HttpResponse_GetErrorMessage(resp, &rawBody);
    FixedStr bodyStr;
    bodyStr.Clear();
    bnet_JsonSubString_CopyTo_512(bodyPtr, &bodyStr);

    ErrorBlock err;
    err.statusCode = resp->statusCode;
    err.errorCode = bnet_HttpResponse_GetCode(resp);
    err.msg.Assign(bodyStr);

    ResultObj* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    bnet_impl_detail_FixedString_Append_char_512_0_uint64(dm, err.msg.buf, mlen);

    FixedStr* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    bnet_impl_detail_FixedString_Append_char_512_0_uint64(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = bnet_HttpResponse_GetCode(resp);
    void* mapped = ((void* (*)(ReqHandler*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler*, void*))vt[6])(this, mapped);
}
}   // namespace ns_bnet_HttpRequest_SetResponseInfo_UgcContent_25

// @f4 0x14262fde0
namespace ns_bnet_HttpRequest_AddUserAgentHeader_UgcListCategoriesResult {
extern "C" {
    extern const wchar_t str_X_BNET_Agent[];
    extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
    unsigned long long bnet_impl_StringUtil_CodePointLength_wchar_t(const wchar_t* s);
}
void bnet_impl_detail_FixedString_Append_wchar_t_48_uint64(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetStringBase {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase() : ptr(0), len(0) {}
    ~NetStringBase() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetString48 : NetStringBase {
    wchar_t buf[48];

    NetString48(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = bnet_impl_StringUtil_CodePointLength_wchar_t(s);
        bnet_impl_detail_FixedString_Append_wchar_t_48_uint64(this, s, l);
    }
    ~NetString48() {}
};

NetString2000 bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(const void* globalInfo);
void bnet_BaseHttpRequest_AddHeader(void* req, const NetString48& name, const NetString2000& val);

struct HttpRequest {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest::AddUserAgentHeader(const void* globalInfo) {
    bnet_BaseHttpRequest_AddHeader(this, NetString48(str_X_BNET_Agent), bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(globalInfo));
}
}   // namespace ns_bnet_HttpRequest_AddUserAgentHeader_UgcListCategoriesResult

// @f4 0x142630440
namespace ns_bnet_HttpRequest_SetResponseInfo_UgcListCategoriesResult {
struct FixedStr;
extern "C" void bnet_impl_detail_FixedString_Append_char_512_0_uint64(FixedStr* dst, const char* src, size_t len);

struct FixedStr {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr& o) {
        len = 0;
        buf[0] = 0;
        bnet_impl_detail_FixedString_Append_char_512_0_uint64(this, o.buf, o.len);
    }
};

struct ErrorBlock {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr msg;
    FixedStr detail;
};

struct ResultObj {
    uint8_t pad[0x30];
    ErrorBlock err;
};

struct ReqHandler {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj* result;

    void OnHttpError(HttpResp* resp);
};

extern "C" RawBody* bnet_HttpResponse_GetErrorMessage(HttpResp* resp, RawBody* out);
extern "C" void bnet_JsonSubString_CopyTo_512(RawBody* body, FixedStr* out);
extern "C" uint32_t bnet_HttpResponse_GetCode(HttpResp* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler::OnHttpError(HttpResp* resp) {
    RawBody rawBody;
    RawBody* bodyPtr = bnet_HttpResponse_GetErrorMessage(resp, &rawBody);
    FixedStr bodyStr;
    bodyStr.Clear();
    bnet_JsonSubString_CopyTo_512(bodyPtr, &bodyStr);

    ErrorBlock err;
    err.statusCode = resp->statusCode;
    err.errorCode = bnet_HttpResponse_GetCode(resp);
    err.msg.Assign(bodyStr);

    ResultObj* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    bnet_impl_detail_FixedString_Append_char_512_0_uint64(dm, err.msg.buf, mlen);

    FixedStr* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    bnet_impl_detail_FixedString_Append_char_512_0_uint64(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = bnet_HttpResponse_GetCode(resp);
    void* mapped = ((void* (*)(ReqHandler*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler*, void*))vt[6])(this, mapped);
}
}   // namespace ns_bnet_HttpRequest_SetResponseInfo_UgcListCategoriesResult

// @f4 0x142632090
namespace ns_bnet_HttpRequest_AddUserAgentHeader_32_16 {
extern "C" {
    extern const wchar_t str_X_BNET_Agent[];
    extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
    unsigned long long bnet_impl_StringUtil_CodePointLength_wchar_t(const wchar_t* s);
}
void bnet_impl_detail_FixedString_Append_wchar_t_48_uint64(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetStringBase {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase() : ptr(0), len(0) {}
    ~NetStringBase() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetString48 : NetStringBase {
    wchar_t buf[48];

    NetString48(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = bnet_impl_StringUtil_CodePointLength_wchar_t(s);
        bnet_impl_detail_FixedString_Append_wchar_t_48_uint64(this, s, l);
    }
    ~NetString48() {}
};

NetString2000 bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(const void* globalInfo);
void bnet_BaseHttpRequest_AddHeader(void* req, const NetString48& name, const NetString2000& val);

struct HttpRequest {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest::AddUserAgentHeader(const void* globalInfo) {
    bnet_BaseHttpRequest_AddHeader(this, NetString48(str_X_BNET_Agent), bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(globalInfo));
}
}   // namespace ns_bnet_HttpRequest_AddUserAgentHeader_32_16

// @f4 0x142632780
namespace ns_bnet_HttpRequest_SetResponseInfo_32_16 {
struct FixedStr;
extern "C" void bnet_impl_detail_FixedString_Append_char_512_0_uint64(FixedStr* dst, const char* src, size_t len);

struct FixedStr {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr& o) {
        len = 0;
        buf[0] = 0;
        bnet_impl_detail_FixedString_Append_char_512_0_uint64(this, o.buf, o.len);
    }
};

struct ErrorBlock {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr msg;
    FixedStr detail;
};

struct ResultObj {
    uint8_t pad[0x30];
    ErrorBlock err;
};

struct ReqHandler {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj* result;

    void OnHttpError(HttpResp* resp);
};

extern "C" RawBody* bnet_HttpResponse_GetErrorMessage(HttpResp* resp, RawBody* out);
extern "C" void bnet_JsonSubString_CopyTo_512(RawBody* body, FixedStr* out);
extern "C" uint32_t bnet_HttpResponse_GetCode(HttpResp* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler::OnHttpError(HttpResp* resp) {
    RawBody rawBody;
    RawBody* bodyPtr = bnet_HttpResponse_GetErrorMessage(resp, &rawBody);
    FixedStr bodyStr;
    bodyStr.Clear();
    bnet_JsonSubString_CopyTo_512(bodyPtr, &bodyStr);

    ErrorBlock err;
    err.statusCode = resp->statusCode;
    err.errorCode = bnet_HttpResponse_GetCode(resp);
    err.msg.Assign(bodyStr);

    ResultObj* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    bnet_impl_detail_FixedString_Append_char_512_0_uint64(dm, err.msg.buf, mlen);

    FixedStr* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    bnet_impl_detail_FixedString_Append_char_512_0_uint64(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = bnet_HttpResponse_GetCode(resp);
    void* mapped = ((void* (*)(ReqHandler*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler*, void*))vt[6])(this, mapped);
}
}   // namespace ns_bnet_HttpRequest_SetResponseInfo_32_16

// @f4 0x142633f00
namespace ns_bnet_HttpRequest_AddUserAgentHeader_Platform {
extern "C" {
    extern const wchar_t str_X_BNET_Agent[];
    extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
    unsigned long long bnet_impl_StringUtil_CodePointLength_wchar_t(const wchar_t* s);
}
void bnet_impl_detail_FixedString_Append_wchar_t_48_uint64(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetStringBase {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase() : ptr(0), len(0) {}
    ~NetStringBase() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetString48 : NetStringBase {
    wchar_t buf[48];

    NetString48(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = bnet_impl_StringUtil_CodePointLength_wchar_t(s);
        bnet_impl_detail_FixedString_Append_wchar_t_48_uint64(this, s, l);
    }
    ~NetString48() {}
};

NetString2000 bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(const void* globalInfo);
void bnet_BaseHttpRequest_AddHeader(void* req, const NetString48& name, const NetString2000& val);

struct HttpRequest {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest::AddUserAgentHeader(const void* globalInfo) {
    bnet_BaseHttpRequest_AddHeader(this, NetString48(str_X_BNET_Agent), bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(globalInfo));
}
}   // namespace ns_bnet_HttpRequest_AddUserAgentHeader_Platform

// @f4 0x142634650
namespace ns_bnet_HttpRequest_SetResponseInfo_Platform {
struct FixedStr;
extern "C" void bnet_impl_detail_FixedString_Append_char_512_0_uint64(FixedStr* dst, const char* src, size_t len);

struct FixedStr {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr& o) {
        len = 0;
        buf[0] = 0;
        bnet_impl_detail_FixedString_Append_char_512_0_uint64(this, o.buf, o.len);
    }
};

struct ErrorBlock {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr msg;
    FixedStr detail;
};

struct ResultObj {
    uint8_t pad[0x30];
    ErrorBlock err;
};

struct ReqHandler {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj* result;

    void OnHttpError(HttpResp* resp);
};

extern "C" RawBody* bnet_HttpResponse_GetErrorMessage(HttpResp* resp, RawBody* out);
extern "C" void bnet_JsonSubString_CopyTo_512(RawBody* body, FixedStr* out);
extern "C" uint32_t bnet_HttpResponse_GetCode(HttpResp* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler::OnHttpError(HttpResp* resp) {
    RawBody rawBody;
    RawBody* bodyPtr = bnet_HttpResponse_GetErrorMessage(resp, &rawBody);
    FixedStr bodyStr;
    bodyStr.Clear();
    bnet_JsonSubString_CopyTo_512(bodyPtr, &bodyStr);

    ErrorBlock err;
    err.statusCode = resp->statusCode;
    err.errorCode = bnet_HttpResponse_GetCode(resp);
    err.msg.Assign(bodyStr);

    ResultObj* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    bnet_impl_detail_FixedString_Append_char_512_0_uint64(dm, err.msg.buf, mlen);

    FixedStr* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    bnet_impl_detail_FixedString_Append_char_512_0_uint64(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = bnet_HttpResponse_GetCode(resp);
    void* mapped = ((void* (*)(ReqHandler*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler*, void*))vt[6])(this, mapped);
}
}   // namespace ns_bnet_HttpRequest_SetResponseInfo_Platform

// @f4 0x142635e10
namespace ns_bnet_HttpRequest_AddUserAgentHeader_128_8 {
extern "C" {
    extern const wchar_t str_X_BNET_Agent[];
    extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
    unsigned long long bnet_impl_StringUtil_CodePointLength_wchar_t(const wchar_t* s);
}
void bnet_impl_detail_FixedString_Append_wchar_t_48_uint64(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetStringBase {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase() : ptr(0), len(0) {}
    ~NetStringBase() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetString48 : NetStringBase {
    wchar_t buf[48];

    NetString48(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = bnet_impl_StringUtil_CodePointLength_wchar_t(s);
        bnet_impl_detail_FixedString_Append_wchar_t_48_uint64(this, s, l);
    }
    ~NetString48() {}
};

NetString2000 bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(const void* globalInfo);
void bnet_BaseHttpRequest_AddHeader(void* req, const NetString48& name, const NetString2000& val);

struct HttpRequest {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest::AddUserAgentHeader(const void* globalInfo) {
    bnet_BaseHttpRequest_AddHeader(this, NetString48(str_X_BNET_Agent), bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(globalInfo));
}
}   // namespace ns_bnet_HttpRequest_AddUserAgentHeader_128_8

// @f4 0x142636420
namespace ns_bnet_HttpRequest_SetResponseInfo_128_8 {
struct FixedStr;
extern "C" void bnet_impl_detail_FixedString_Append_char_512_0_uint64(FixedStr* dst, const char* src, size_t len);

struct FixedStr {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr& o) {
        len = 0;
        buf[0] = 0;
        bnet_impl_detail_FixedString_Append_char_512_0_uint64(this, o.buf, o.len);
    }
};

struct ErrorBlock {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr msg;
    FixedStr detail;
};

struct ResultObj {
    uint8_t pad[0x30];
    ErrorBlock err;
};

struct ReqHandler {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj* result;

    void OnHttpError(HttpResp* resp);
};

extern "C" RawBody* bnet_HttpResponse_GetErrorMessage(HttpResp* resp, RawBody* out);
extern "C" void bnet_JsonSubString_CopyTo_512(RawBody* body, FixedStr* out);
extern "C" uint32_t bnet_HttpResponse_GetCode(HttpResp* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler::OnHttpError(HttpResp* resp) {
    RawBody rawBody;
    RawBody* bodyPtr = bnet_HttpResponse_GetErrorMessage(resp, &rawBody);
    FixedStr bodyStr;
    bodyStr.Clear();
    bnet_JsonSubString_CopyTo_512(bodyPtr, &bodyStr);

    ErrorBlock err;
    err.statusCode = resp->statusCode;
    err.errorCode = bnet_HttpResponse_GetCode(resp);
    err.msg.Assign(bodyStr);

    ResultObj* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    bnet_impl_detail_FixedString_Append_char_512_0_uint64(dm, err.msg.buf, mlen);

    FixedStr* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    bnet_impl_detail_FixedString_Append_char_512_0_uint64(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = bnet_HttpResponse_GetCode(resp);
    void* mapped = ((void* (*)(ReqHandler*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler*, void*))vt[6])(this, mapped);
}
}   // namespace ns_bnet_HttpRequest_SetResponseInfo_128_8

// @f4 0x142637930
namespace ns_bnet_HttpRequest_AddUserAgentHeader_UgcAuthor {
extern "C" {
    extern const wchar_t str_X_BNET_Agent[];
    extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
    unsigned long long bnet_impl_StringUtil_CodePointLength_wchar_t(const wchar_t* s);
}
void bnet_impl_detail_FixedString_Append_wchar_t_48_uint64(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetStringBase {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase() : ptr(0), len(0) {}
    ~NetStringBase() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetString48 : NetStringBase {
    wchar_t buf[48];

    NetString48(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = bnet_impl_StringUtil_CodePointLength_wchar_t(s);
        bnet_impl_detail_FixedString_Append_wchar_t_48_uint64(this, s, l);
    }
    ~NetString48() {}
};

NetString2000 bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(const void* globalInfo);
void bnet_BaseHttpRequest_AddHeader(void* req, const NetString48& name, const NetString2000& val);

struct HttpRequest {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest::AddUserAgentHeader(const void* globalInfo) {
    bnet_BaseHttpRequest_AddHeader(this, NetString48(str_X_BNET_Agent), bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(globalInfo));
}
}   // namespace ns_bnet_HttpRequest_AddUserAgentHeader_UgcAuthor

// @f4 0x142637dc0
namespace ns_bnet_HttpRequest_SetResponseInfo_UgcAuthor {
struct FixedStr;
extern "C" void bnet_impl_detail_FixedString_Append_char_512_0_uint64(FixedStr* dst, const char* src, size_t len);

struct FixedStr {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr& o) {
        len = 0;
        buf[0] = 0;
        bnet_impl_detail_FixedString_Append_char_512_0_uint64(this, o.buf, o.len);
    }
};

struct ErrorBlock {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr msg;
    FixedStr detail;
};

struct ResultObj {
    uint8_t pad[0x30];
    ErrorBlock err;
};

struct ReqHandler {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj* result;

    void OnHttpError(HttpResp* resp);
};

extern "C" RawBody* bnet_HttpResponse_GetErrorMessage(HttpResp* resp, RawBody* out);
extern "C" void bnet_JsonSubString_CopyTo_512(RawBody* body, FixedStr* out);
extern "C" uint32_t bnet_HttpResponse_GetCode(HttpResp* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler::OnHttpError(HttpResp* resp) {
    RawBody rawBody;
    RawBody* bodyPtr = bnet_HttpResponse_GetErrorMessage(resp, &rawBody);
    FixedStr bodyStr;
    bodyStr.Clear();
    bnet_JsonSubString_CopyTo_512(bodyPtr, &bodyStr);

    ErrorBlock err;
    err.statusCode = resp->statusCode;
    err.errorCode = bnet_HttpResponse_GetCode(resp);
    err.msg.Assign(bodyStr);

    ResultObj* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    bnet_impl_detail_FixedString_Append_char_512_0_uint64(dm, err.msg.buf, mlen);

    FixedStr* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    bnet_impl_detail_FixedString_Append_char_512_0_uint64(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = bnet_HttpResponse_GetCode(resp);
    void* mapped = ((void* (*)(ReqHandler*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler*, void*))vt[6])(this, mapped);
}
}   // namespace ns_bnet_HttpRequest_SetResponseInfo_UgcAuthor

// @f4 0x142638d80
namespace ns_bnet_HttpRequest_AddUserAgentHeader_UgcNotification {
extern "C" {
    extern const wchar_t str_X_BNET_Agent[];
    extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
    unsigned long long bnet_impl_StringUtil_CodePointLength_wchar_t(const wchar_t* s);
}
void bnet_impl_detail_FixedString_Append_wchar_t_48_uint64(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetStringBase {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase() : ptr(0), len(0) {}
    ~NetStringBase() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetString48 : NetStringBase {
    wchar_t buf[48];

    NetString48(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = bnet_impl_StringUtil_CodePointLength_wchar_t(s);
        bnet_impl_detail_FixedString_Append_wchar_t_48_uint64(this, s, l);
    }
    ~NetString48() {}
};

NetString2000 bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(const void* globalInfo);
void bnet_BaseHttpRequest_AddHeader(void* req, const NetString48& name, const NetString2000& val);

struct HttpRequest {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest::AddUserAgentHeader(const void* globalInfo) {
    bnet_BaseHttpRequest_AddHeader(this, NetString48(str_X_BNET_Agent), bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(globalInfo));
}
}   // namespace ns_bnet_HttpRequest_AddUserAgentHeader_UgcNotification

// @f4 0x142639300
namespace ns_bnet_HttpRequest_SetResponseInfo_UgcNotification {
struct FixedStr;
extern "C" void bnet_impl_detail_FixedString_Append_char_512_0_uint64(FixedStr* dst, const char* src, size_t len);

struct FixedStr {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr& o) {
        len = 0;
        buf[0] = 0;
        bnet_impl_detail_FixedString_Append_char_512_0_uint64(this, o.buf, o.len);
    }
};

struct ErrorBlock {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr msg;
    FixedStr detail;
};

struct ResultObj {
    uint8_t pad[0x30];
    ErrorBlock err;
};

struct ReqHandler {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj* result;

    void OnHttpError(HttpResp* resp);
};

extern "C" RawBody* bnet_HttpResponse_GetErrorMessage(HttpResp* resp, RawBody* out);
extern "C" void bnet_JsonSubString_CopyTo_512(RawBody* body, FixedStr* out);
extern "C" uint32_t bnet_HttpResponse_GetCode(HttpResp* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler::OnHttpError(HttpResp* resp) {
    RawBody rawBody;
    RawBody* bodyPtr = bnet_HttpResponse_GetErrorMessage(resp, &rawBody);
    FixedStr bodyStr;
    bodyStr.Clear();
    bnet_JsonSubString_CopyTo_512(bodyPtr, &bodyStr);

    ErrorBlock err;
    err.statusCode = resp->statusCode;
    err.errorCode = bnet_HttpResponse_GetCode(resp);
    err.msg.Assign(bodyStr);

    ResultObj* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    bnet_impl_detail_FixedString_Append_char_512_0_uint64(dm, err.msg.buf, mlen);

    FixedStr* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    bnet_impl_detail_FixedString_Append_char_512_0_uint64(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = bnet_HttpResponse_GetCode(resp);
    void* mapped = ((void* (*)(ReqHandler*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler*, void*))vt[6])(this, mapped);
}
}   // namespace ns_bnet_HttpRequest_SetResponseInfo_UgcNotification

// @f4 0x14263b850
namespace ns_bnet_HttpRequest_AddUserAgentHeader_10_16 {
// bnet_HttpRequest_AddUserAgentHeader_FixedVector: HttpRequest::AddUserAgentHeader(GlobalInfo const&).
// Adds the "User-Agent" header, built from the client global info, to the request.

struct GlobalInfo;

extern char str_X_BNET_Agent[];              // header name text
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);      // operator delete

extern unsigned long long bnet_impl_StringUtil_CodePointLength_wchar_t(const wchar_t* text);
extern void bnet_impl_detail_FixedString_Append_wchar_t_48_uint64(void* string, const wchar_t* text, unsigned long long length);

// Fixed-capacity wide string with inline storage, as used by the HTTP layer.
struct HttpHeaderValue
{
    void* mData;                 // +0x00
    wchar_t mBuffer[4058];       // +0x08

    ~HttpHeaderValue()
    {
        if (mData)
            bnet_impl_detail_ToValue_ctor_helper(mData);
    }
};

extern HttpHeaderValue bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(const GlobalInfo& info);

// The heap block of the header's name.
struct WideBlock
{
    void* mFirst;
    void* mLast;
    void* mEnd;

    WideBlock() : mFirst(0), mLast(0), mEnd(0) {}
    ~WideBlock()
    {
        if (mFirst)
            bnet_impl_detail_ToValue_ctor_helper(mFirst);
    }
};

struct HttpHeaderName
{
    WideBlock mData;
    unsigned long long mLength;
    wchar_t mBuffer[48];

    explicit HttpHeaderName(const wchar_t* text) : mLength(0)
    {
        mBuffer[0] = 0;
        mData.mLast = mData.mFirst;
        bnet_impl_detail_FixedString_Append_wchar_t_48_uint64(this, text, bnet_impl_StringUtil_CodePointLength_wchar_t(text));
    }
};

extern void bnet_BaseHttpRequest_AddHeader(void* request, HttpHeaderName&& key, HttpHeaderValue&& value);

void bnet_HttpRequest_AddUserAgentHeader_FixedVector(void* self, const GlobalInfo& info)
{
    bnet_BaseHttpRequest_AddHeader(self, HttpHeaderName((const wchar_t*)str_X_BNET_Agent), bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(info));
}
}   // namespace ns_bnet_HttpRequest_AddUserAgentHeader_10_16

// @f4 0x14263bf30
namespace ns_bnet_HttpRequest_SetResponseInfo_10_16 {
struct FixedStr;
extern "C" void bnet_impl_detail_FixedString_Append_char_512_0_uint64(FixedStr* dst, const char* src, size_t len);

struct FixedStr {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr& o) {
        len = 0;
        buf[0] = 0;
        bnet_impl_detail_FixedString_Append_char_512_0_uint64(this, o.buf, o.len);
    }
};

struct ErrorBlock {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr msg;
    FixedStr detail;
};

struct ResultObj {
    uint8_t pad[0x30];
    ErrorBlock err;
};

struct ReqHandler {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj* result;

    void OnHttpError(HttpResp* resp);
};

extern "C" RawBody* bnet_HttpResponse_GetErrorMessage(HttpResp* resp, RawBody* out);
extern "C" void bnet_JsonSubString_CopyTo_512(RawBody* body, FixedStr* out);
extern "C" uint32_t bnet_HttpResponse_GetCode(HttpResp* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler::OnHttpError(HttpResp* resp) {
    RawBody rawBody;
    RawBody* bodyPtr = bnet_HttpResponse_GetErrorMessage(resp, &rawBody);
    FixedStr bodyStr;
    bodyStr.Clear();
    bnet_JsonSubString_CopyTo_512(bodyPtr, &bodyStr);

    ErrorBlock err;
    err.statusCode = resp->statusCode;
    err.errorCode = bnet_HttpResponse_GetCode(resp);
    err.msg.Assign(bodyStr);

    ResultObj* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    bnet_impl_detail_FixedString_Append_char_512_0_uint64(dm, err.msg.buf, mlen);

    FixedStr* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    bnet_impl_detail_FixedString_Append_char_512_0_uint64(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = bnet_HttpResponse_GetCode(resp);
    void* mapped = ((void* (*)(ReqHandler*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler*, void*))vt[6])(this, mapped);
}
}   // namespace ns_bnet_HttpRequest_SetResponseInfo_10_16

// @f4 0x14263eb00
namespace ns_bnet_HttpRequest_AddUserAgentHeader_UgcReleaseNote {
extern "C" {
    extern const wchar_t str_X_BNET_Agent[];
    extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
    unsigned long long bnet_impl_StringUtil_CodePointLength_wchar_t(const wchar_t* s);
}
void bnet_impl_detail_FixedString_Append_wchar_t_48_uint64(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetStringBase {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase() : ptr(0), len(0) {}
    ~NetStringBase() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetString48 : NetStringBase {
    wchar_t buf[48];

    NetString48(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = bnet_impl_StringUtil_CodePointLength_wchar_t(s);
        bnet_impl_detail_FixedString_Append_wchar_t_48_uint64(this, s, l);
    }
    ~NetString48() {}
};

NetString2000 bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(const void* globalInfo);
void bnet_BaseHttpRequest_AddHeader(void* req, const NetString48& name, const NetString2000& val);

struct HttpRequest {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest::AddUserAgentHeader(const void* globalInfo) {
    bnet_BaseHttpRequest_AddHeader(this, NetString48(str_X_BNET_Agent), bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(globalInfo));
}
}   // namespace ns_bnet_HttpRequest_AddUserAgentHeader_UgcReleaseNote

// @f4 0x14263f380
namespace ns_bnet_HttpRequest_SetResponseInfo_UgcReleaseNote {
struct FixedStr;
extern "C" void bnet_impl_detail_FixedString_Append_char_512_0_uint64(FixedStr* dst, const char* src, size_t len);

struct FixedStr {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr& o) {
        len = 0;
        buf[0] = 0;
        bnet_impl_detail_FixedString_Append_char_512_0_uint64(this, o.buf, o.len);
    }
};

struct ErrorBlock {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr msg;
    FixedStr detail;
};

struct ResultObj {
    uint8_t pad[0x350];
    ErrorBlock err;
};

struct ReqHandler {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj* result;

    void OnHttpError(HttpResp* resp);
};

extern "C" RawBody* bnet_HttpResponse_GetErrorMessage(HttpResp* resp, RawBody* out);
extern "C" void bnet_JsonSubString_CopyTo_512(RawBody* body, FixedStr* out);
extern "C" uint32_t bnet_HttpResponse_GetCode(HttpResp* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler::OnHttpError(HttpResp* resp) {
    RawBody rawBody;
    RawBody* bodyPtr = bnet_HttpResponse_GetErrorMessage(resp, &rawBody);
    FixedStr bodyStr;
    bodyStr.Clear();
    bnet_JsonSubString_CopyTo_512(bodyPtr, &bodyStr);

    ErrorBlock err;
    err.statusCode = resp->statusCode;
    err.errorCode = bnet_HttpResponse_GetCode(resp);
    err.msg.Assign(bodyStr);

    ResultObj* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    bnet_impl_detail_FixedString_Append_char_512_0_uint64(dm, err.msg.buf, mlen);

    FixedStr* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    bnet_impl_detail_FixedString_Append_char_512_0_uint64(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = bnet_HttpResponse_GetCode(resp);
    void* mapped = ((void* (*)(ReqHandler*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler*, void*))vt[6])(this, mapped);
}
}   // namespace ns_bnet_HttpRequest_SetResponseInfo_UgcReleaseNote

// @f4 0x14264cb30
namespace ns_bnet_HttpRequest_AddUserAgentHeader_bool {
extern "C" {
    extern const wchar_t str_X_BNET_Agent[];
    extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
    unsigned long long bnet_impl_StringUtil_CodePointLength_wchar_t(const wchar_t* s);
}
void bnet_impl_detail_FixedString_Append_wchar_t_48_uint64(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetStringBase {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase() : ptr(0), len(0) {}
    ~NetStringBase() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetString48 : NetStringBase {
    wchar_t buf[48];

    NetString48(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = bnet_impl_StringUtil_CodePointLength_wchar_t(s);
        bnet_impl_detail_FixedString_Append_wchar_t_48_uint64(this, s, l);
    }
    ~NetString48() {}
};

NetString2000 bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(const void* globalInfo);
void bnet_BaseHttpRequest_AddHeader(void* req, const NetString48& name, const NetString2000& val);

struct HttpRequest {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest::AddUserAgentHeader(const void* globalInfo) {
    bnet_BaseHttpRequest_AddHeader(this, NetString48(str_X_BNET_Agent), bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(globalInfo));
}
}   // namespace ns_bnet_HttpRequest_AddUserAgentHeader_bool

// @f4 0x14264ce70
namespace ns_bnet_HttpRequest_SetResponseInfo_bool {
struct FixedStr;
extern "C" void bnet_impl_detail_FixedString_Append_char_512_0_uint64(FixedStr* dst, const char* src, size_t len);

struct FixedStr {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr& o) {
        len = 0;
        buf[0] = 0;
        bnet_impl_detail_FixedString_Append_char_512_0_uint64(this, o.buf, o.len);
    }
};

struct ErrorBlock {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr msg;
    FixedStr detail;
};

struct ResultObj {
    uint8_t pad[0x20];
    ErrorBlock err;
};

struct ReqHandler {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj* result;

    void OnHttpError(HttpResp* resp);
};

extern "C" RawBody* bnet_HttpResponse_GetErrorMessage(HttpResp* resp, RawBody* out);
extern "C" void bnet_JsonSubString_CopyTo_512(RawBody* body, FixedStr* out);
extern "C" uint32_t bnet_HttpResponse_GetCode(HttpResp* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler::OnHttpError(HttpResp* resp) {
    RawBody rawBody;
    RawBody* bodyPtr = bnet_HttpResponse_GetErrorMessage(resp, &rawBody);
    FixedStr bodyStr;
    bodyStr.Clear();
    bnet_JsonSubString_CopyTo_512(bodyPtr, &bodyStr);

    ErrorBlock err;
    err.statusCode = resp->statusCode;
    err.errorCode = bnet_HttpResponse_GetCode(resp);
    err.msg.Assign(bodyStr);

    ResultObj* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    bnet_impl_detail_FixedString_Append_char_512_0_uint64(dm, err.msg.buf, mlen);

    FixedStr* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    bnet_impl_detail_FixedString_Append_char_512_0_uint64(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = bnet_HttpResponse_GetCode(resp);
    void* mapped = ((void* (*)(ReqHandler*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler*, void*))vt[6])(this, mapped);
}
}   // namespace ns_bnet_HttpRequest_SetResponseInfo_bool

// @f4 0x1426508a0
namespace ns_bnet_HttpRequest_AddUserAgentHeader_AccountLinkingResult {
extern "C" {
    extern const wchar_t str_X_BNET_Agent[];
    extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
    unsigned long long bnet_impl_StringUtil_CodePointLength_wchar_t(const wchar_t* s);
}
void bnet_impl_detail_FixedString_Append_wchar_t_48_uint64(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetStringBase {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase() : ptr(0), len(0) {}
    ~NetStringBase() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetString48 : NetStringBase {
    wchar_t buf[48];

    NetString48(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = bnet_impl_StringUtil_CodePointLength_wchar_t(s);
        bnet_impl_detail_FixedString_Append_wchar_t_48_uint64(this, s, l);
    }
    ~NetString48() {}
};

NetString2000 bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(const void* globalInfo);
void bnet_BaseHttpRequest_AddHeader(void* req, const NetString48& name, const NetString2000& val);

struct HttpRequest {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest::AddUserAgentHeader(const void* globalInfo) {
    bnet_BaseHttpRequest_AddHeader(this, NetString48(str_X_BNET_Agent), bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(globalInfo));
}
}   // namespace ns_bnet_HttpRequest_AddUserAgentHeader_AccountLinkingResult

// @f4 0x142651050
namespace ns_bnet_HttpRequest_SetResponseInfo_AccountLinkingResult {
struct FixedStr;
extern "C" void bnet_impl_detail_FixedString_Append_char_512_0_uint64(FixedStr* dst, const char* src, size_t len);

struct FixedStr {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr& o) {
        len = 0;
        buf[0] = 0;
        bnet_impl_detail_FixedString_Append_char_512_0_uint64(this, o.buf, o.len);
    }
};

struct ErrorBlock {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr msg;
    FixedStr detail;
};

struct ResultObj {
    uint8_t pad[0x30];
    ErrorBlock err;
};

struct ReqHandler {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj* result;

    void OnHttpError(HttpResp* resp);
};

extern "C" RawBody* bnet_HttpResponse_GetErrorMessage(HttpResp* resp, RawBody* out);
extern "C" void bnet_JsonSubString_CopyTo_512(RawBody* body, FixedStr* out);
extern "C" uint32_t bnet_HttpResponse_GetCode(HttpResp* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler::OnHttpError(HttpResp* resp) {
    RawBody rawBody;
    RawBody* bodyPtr = bnet_HttpResponse_GetErrorMessage(resp, &rawBody);
    FixedStr bodyStr;
    bodyStr.Clear();
    bnet_JsonSubString_CopyTo_512(bodyPtr, &bodyStr);

    ErrorBlock err;
    err.statusCode = resp->statusCode;
    err.errorCode = bnet_HttpResponse_GetCode(resp);
    err.msg.Assign(bodyStr);

    ResultObj* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    bnet_impl_detail_FixedString_Append_char_512_0_uint64(dm, err.msg.buf, mlen);

    FixedStr* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    bnet_impl_detail_FixedString_Append_char_512_0_uint64(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = bnet_HttpResponse_GetCode(resp);
    void* mapped = ((void* (*)(ReqHandler*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler*, void*))vt[6])(this, mapped);
}
}   // namespace ns_bnet_HttpRequest_SetResponseInfo_AccountLinkingResult

// @f4 0x14265e020
namespace ns_bnet_HttpRequest_AddUserAgentHeader_TwitchAccountInfoResult {
extern "C" {
    extern const wchar_t str_X_BNET_Agent[];
    extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
    unsigned long long bnet_impl_StringUtil_CodePointLength_wchar_t(const wchar_t* s);
}
void bnet_impl_detail_FixedString_Append_wchar_t_48_uint64(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetStringBase {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase() : ptr(0), len(0) {}
    ~NetStringBase() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetString48 : NetStringBase {
    wchar_t buf[48];

    NetString48(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = bnet_impl_StringUtil_CodePointLength_wchar_t(s);
        bnet_impl_detail_FixedString_Append_wchar_t_48_uint64(this, s, l);
    }
    ~NetString48() {}
};

NetString2000 bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(const void* globalInfo);
void bnet_BaseHttpRequest_AddHeader(void* req, const NetString48& name, const NetString2000& val);

struct HttpRequest {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest::AddUserAgentHeader(const void* globalInfo) {
    bnet_BaseHttpRequest_AddHeader(this, NetString48(str_X_BNET_Agent), bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(globalInfo));
}
}   // namespace ns_bnet_HttpRequest_AddUserAgentHeader_TwitchAccountInfoResult

// @f4 0x14265e4e0
namespace ns_bnet_HttpRequest_SetResponseInfo_TwitchAccountInfoResult {
struct FixedStr;
extern "C" void bnet_impl_detail_FixedString_Append_char_512_0_uint64(FixedStr* dst, const char* src, size_t len);

struct FixedStr {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr& o) {
        len = 0;
        buf[0] = 0;
        bnet_impl_detail_FixedString_Append_char_512_0_uint64(this, o.buf, o.len);
    }
};

struct ErrorBlock {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr msg;
    FixedStr detail;
};

struct ResultObj {
    uint8_t pad[0x30];
    ErrorBlock err;
};

struct ReqHandler {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj* result;

    void OnHttpError(HttpResp* resp);
};

extern "C" RawBody* bnet_HttpResponse_GetErrorMessage(HttpResp* resp, RawBody* out);
extern "C" void bnet_JsonSubString_CopyTo_512(RawBody* body, FixedStr* out);
extern "C" uint32_t bnet_HttpResponse_GetCode(HttpResp* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler::OnHttpError(HttpResp* resp) {
    RawBody rawBody;
    RawBody* bodyPtr = bnet_HttpResponse_GetErrorMessage(resp, &rawBody);
    FixedStr bodyStr;
    bodyStr.Clear();
    bnet_JsonSubString_CopyTo_512(bodyPtr, &bodyStr);

    ErrorBlock err;
    err.statusCode = resp->statusCode;
    err.errorCode = bnet_HttpResponse_GetCode(resp);
    err.msg.Assign(bodyStr);

    ResultObj* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    bnet_impl_detail_FixedString_Append_char_512_0_uint64(dm, err.msg.buf, mlen);

    FixedStr* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    bnet_impl_detail_FixedString_Append_char_512_0_uint64(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = bnet_HttpResponse_GetCode(resp);
    void* mapped = ((void* (*)(ReqHandler*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler*, void*))vt[6])(this, mapped);
}
}   // namespace ns_bnet_HttpRequest_SetResponseInfo_TwitchAccountInfoResult

// @f4 0x14265fb00
namespace ns_bnet_HttpRequest_AddUserAgentHeader_SessionValidateResult {
extern "C" {
    extern const wchar_t str_X_BNET_Agent[];
    extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
    unsigned long long bnet_impl_StringUtil_CodePointLength_wchar_t(const wchar_t* s);
}
void bnet_impl_detail_FixedString_Append_wchar_t_48_uint64(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetStringBase {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase() : ptr(0), len(0) {}
    ~NetStringBase() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetString48 : NetStringBase {
    wchar_t buf[48];

    NetString48(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = bnet_impl_StringUtil_CodePointLength_wchar_t(s);
        bnet_impl_detail_FixedString_Append_wchar_t_48_uint64(this, s, l);
    }
    ~NetString48() {}
};

NetString2000 bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(const void* globalInfo);
void bnet_BaseHttpRequest_AddHeader(void* req, const NetString48& name, const NetString2000& val);

struct HttpRequest {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest::AddUserAgentHeader(const void* globalInfo) {
    bnet_BaseHttpRequest_AddHeader(this, NetString48(str_X_BNET_Agent), bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(globalInfo));
}
}   // namespace ns_bnet_HttpRequest_AddUserAgentHeader_SessionValidateResult

// @f4 0x14265ff50
namespace ns_bnet_HttpRequest_SetResponseInfo_SessionValidateResult {
struct FixedStr;
extern "C" void bnet_impl_detail_FixedString_Append_char_512_0_uint64(FixedStr* dst, const char* src, size_t len);

struct FixedStr {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr& o) {
        len = 0;
        buf[0] = 0;
        bnet_impl_detail_FixedString_Append_char_512_0_uint64(this, o.buf, o.len);
    }
};

struct ErrorBlock {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr msg;
    FixedStr detail;
};

struct ResultObj {
    uint8_t pad[0x30];
    ErrorBlock err;
};

struct ReqHandler {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj* result;

    void OnHttpError(HttpResp* resp);
};

extern "C" RawBody* bnet_HttpResponse_GetErrorMessage(HttpResp* resp, RawBody* out);
extern "C" void bnet_JsonSubString_CopyTo_512(RawBody* body, FixedStr* out);
extern "C" uint32_t bnet_HttpResponse_GetCode(HttpResp* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler::OnHttpError(HttpResp* resp) {
    RawBody rawBody;
    RawBody* bodyPtr = bnet_HttpResponse_GetErrorMessage(resp, &rawBody);
    FixedStr bodyStr;
    bodyStr.Clear();
    bnet_JsonSubString_CopyTo_512(bodyPtr, &bodyStr);

    ErrorBlock err;
    err.statusCode = resp->statusCode;
    err.errorCode = bnet_HttpResponse_GetCode(resp);
    err.msg.Assign(bodyStr);

    ResultObj* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    bnet_impl_detail_FixedString_Append_char_512_0_uint64(dm, err.msg.buf, mlen);

    FixedStr* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    bnet_impl_detail_FixedString_Append_char_512_0_uint64(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = bnet_HttpResponse_GetCode(resp);
    void* mapped = ((void* (*)(ReqHandler*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler*, void*))vt[6])(this, mapped);
}
}   // namespace ns_bnet_HttpRequest_SetResponseInfo_SessionValidateResult

// @f4 0x142660960
namespace ns_bnet_HttpRequest_AddUserAgentHeader_AccountInfoResult {
extern "C" {
    extern const wchar_t str_X_BNET_Agent[];
    extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
    unsigned long long bnet_impl_StringUtil_CodePointLength_wchar_t(const wchar_t* s);
}
void bnet_impl_detail_FixedString_Append_wchar_t_48_uint64(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetStringBase {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase() : ptr(0), len(0) {}
    ~NetStringBase() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetString48 : NetStringBase {
    wchar_t buf[48];

    NetString48(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = bnet_impl_StringUtil_CodePointLength_wchar_t(s);
        bnet_impl_detail_FixedString_Append_wchar_t_48_uint64(this, s, l);
    }
    ~NetString48() {}
};

NetString2000 bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(const void* globalInfo);
void bnet_BaseHttpRequest_AddHeader(void* req, const NetString48& name, const NetString2000& val);

struct HttpRequest {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest::AddUserAgentHeader(const void* globalInfo) {
    bnet_BaseHttpRequest_AddHeader(this, NetString48(str_X_BNET_Agent), bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(globalInfo));
}
}   // namespace ns_bnet_HttpRequest_AddUserAgentHeader_AccountInfoResult

// @f4 0x142660d90
namespace ns_bnet_HttpRequest_SetResponseInfo_AccountInfoResult {
struct FixedStr;
extern "C" void bnet_impl_detail_FixedString_Append_char_512_0_uint64(FixedStr* dst, const char* src, size_t len);

struct FixedStr {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr& o) {
        len = 0;
        buf[0] = 0;
        bnet_impl_detail_FixedString_Append_char_512_0_uint64(this, o.buf, o.len);
    }
};

struct ErrorBlock {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr msg;
    FixedStr detail;
};

struct ResultObj {
    uint8_t pad[0x30];
    ErrorBlock err;
};

struct ReqHandler {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj* result;

    void OnHttpError(HttpResp* resp);
};

extern "C" RawBody* bnet_HttpResponse_GetErrorMessage(HttpResp* resp, RawBody* out);
extern "C" void bnet_JsonSubString_CopyTo_512(RawBody* body, FixedStr* out);
extern "C" uint32_t bnet_HttpResponse_GetCode(HttpResp* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler::OnHttpError(HttpResp* resp) {
    RawBody rawBody;
    RawBody* bodyPtr = bnet_HttpResponse_GetErrorMessage(resp, &rawBody);
    FixedStr bodyStr;
    bodyStr.Clear();
    bnet_JsonSubString_CopyTo_512(bodyPtr, &bodyStr);

    ErrorBlock err;
    err.statusCode = resp->statusCode;
    err.errorCode = bnet_HttpResponse_GetCode(resp);
    err.msg.Assign(bodyStr);

    ResultObj* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    bnet_impl_detail_FixedString_Append_char_512_0_uint64(dm, err.msg.buf, mlen);

    FixedStr* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    bnet_impl_detail_FixedString_Append_char_512_0_uint64(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = bnet_HttpResponse_GetCode(resp);
    void* mapped = ((void* (*)(ReqHandler*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler*, void*))vt[6])(this, mapped);
}
}   // namespace ns_bnet_HttpRequest_SetResponseInfo_AccountInfoResult

// @f4 0x142665ad0
namespace ns_bnet_HttpRequest_AddUserAgentHeader_ExternalIdAccountInfo {
extern "C" {
    extern const wchar_t str_X_BNET_Agent[];
    extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
    unsigned long long bnet_impl_StringUtil_CodePointLength_wchar_t(const wchar_t* s);
}
void bnet_impl_detail_FixedString_Append_wchar_t_48_uint64(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetStringBase {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase() : ptr(0), len(0) {}
    ~NetStringBase() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetString48 : NetStringBase {
    wchar_t buf[48];

    NetString48(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = bnet_impl_StringUtil_CodePointLength_wchar_t(s);
        bnet_impl_detail_FixedString_Append_wchar_t_48_uint64(this, s, l);
    }
    ~NetString48() {}
};

NetString2000 bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(const void* globalInfo);
void bnet_BaseHttpRequest_AddHeader(void* req, const NetString48& name, const NetString2000& val);

struct HttpRequest {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest::AddUserAgentHeader(const void* globalInfo) {
    bnet_BaseHttpRequest_AddHeader(this, NetString48(str_X_BNET_Agent), bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(globalInfo));
}
}   // namespace ns_bnet_HttpRequest_AddUserAgentHeader_ExternalIdAccountInfo

// @f4 0x142666610
namespace ns_bnet_HttpRequest_SetResponseInfo_ExternalIdAccountInfo {
struct FixedStr;
extern "C" void bnet_impl_detail_FixedString_Append_char_512_0_uint64(FixedStr* dst, const char* src, size_t len);

struct FixedStr {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr& o) {
        len = 0;
        buf[0] = 0;
        bnet_impl_detail_FixedString_Append_char_512_0_uint64(this, o.buf, o.len);
    }
};

struct ErrorBlock {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr msg;
    FixedStr detail;
};

struct ResultObj {
    uint8_t pad[0x30];
    ErrorBlock err;
};

struct ReqHandler {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj* result;

    void OnHttpError(HttpResp* resp);
};

extern "C" RawBody* bnet_HttpResponse_GetErrorMessage(HttpResp* resp, RawBody* out);
extern "C" void bnet_JsonSubString_CopyTo_512(RawBody* body, FixedStr* out);
extern "C" uint32_t bnet_HttpResponse_GetCode(HttpResp* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler::OnHttpError(HttpResp* resp) {
    RawBody rawBody;
    RawBody* bodyPtr = bnet_HttpResponse_GetErrorMessage(resp, &rawBody);
    FixedStr bodyStr;
    bodyStr.Clear();
    bnet_JsonSubString_CopyTo_512(bodyPtr, &bodyStr);

    ErrorBlock err;
    err.statusCode = resp->statusCode;
    err.errorCode = bnet_HttpResponse_GetCode(resp);
    err.msg.Assign(bodyStr);

    ResultObj* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    bnet_impl_detail_FixedString_Append_char_512_0_uint64(dm, err.msg.buf, mlen);

    FixedStr* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    bnet_impl_detail_FixedString_Append_char_512_0_uint64(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = bnet_HttpResponse_GetCode(resp);
    void* mapped = ((void* (*)(ReqHandler*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler*, void*))vt[6])(this, mapped);
}
}   // namespace ns_bnet_HttpRequest_SetResponseInfo_ExternalIdAccountInfo

// @f4 0x1426680d0
namespace ns_bnet_HttpRequest_AddUserAgentHeader_FixedString_2000 {
extern "C" {
    extern const wchar_t str_X_BNET_Agent[];
    extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
    unsigned long long bnet_impl_StringUtil_CodePointLength_wchar_t(const wchar_t* s);
}
void bnet_impl_detail_FixedString_Append_wchar_t_48_uint64(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetStringBase {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase() : ptr(0), len(0) {}
    ~NetStringBase() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetString48 : NetStringBase {
    wchar_t buf[48];

    NetString48(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = bnet_impl_StringUtil_CodePointLength_wchar_t(s);
        bnet_impl_detail_FixedString_Append_wchar_t_48_uint64(this, s, l);
    }
    ~NetString48() {}
};

NetString2000 bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(const void* globalInfo);
void bnet_BaseHttpRequest_AddHeader(void* req, const NetString48& name, const NetString2000& val);

struct HttpRequest {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest::AddUserAgentHeader(const void* globalInfo) {
    bnet_BaseHttpRequest_AddHeader(this, NetString48(str_X_BNET_Agent), bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(globalInfo));
}
}   // namespace ns_bnet_HttpRequest_AddUserAgentHeader_FixedString_2000

// @f4 0x142668440
namespace ns_bnet_HttpRequest_SetResponseInfo_FixedString_2000 {
struct FixedStr;
extern "C" void bnet_impl_detail_FixedString_Append_char_512_0_uint64(FixedStr* dst, const char* src, size_t len);

struct FixedStr {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr& o) {
        len = 0;
        buf[0] = 0;
        bnet_impl_detail_FixedString_Append_char_512_0_uint64(this, o.buf, o.len);
    }
};

struct ErrorBlock {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr msg;
    FixedStr detail;
};

struct ResultObj {
    uint8_t pad[0x810];
    ErrorBlock err;
};

struct ReqHandler {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj* result;

    void OnHttpError(HttpResp* resp);
};

extern "C" RawBody* bnet_HttpResponse_GetErrorMessage(HttpResp* resp, RawBody* out);
extern "C" void bnet_JsonSubString_CopyTo_512(RawBody* body, FixedStr* out);
extern "C" uint32_t bnet_HttpResponse_GetCode(HttpResp* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler::OnHttpError(HttpResp* resp) {
    RawBody rawBody;
    RawBody* bodyPtr = bnet_HttpResponse_GetErrorMessage(resp, &rawBody);
    FixedStr bodyStr;
    bodyStr.Clear();
    bnet_JsonSubString_CopyTo_512(bodyPtr, &bodyStr);

    ErrorBlock err;
    err.statusCode = resp->statusCode;
    err.errorCode = bnet_HttpResponse_GetCode(resp);
    err.msg.Assign(bodyStr);

    ResultObj* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    bnet_impl_detail_FixedString_Append_char_512_0_uint64(dm, err.msg.buf, mlen);

    FixedStr* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    bnet_impl_detail_FixedString_Append_char_512_0_uint64(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = bnet_HttpResponse_GetCode(resp);
    void* mapped = ((void* (*)(ReqHandler*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler*, void*))vt[6])(this, mapped);
}
}   // namespace ns_bnet_HttpRequest_SetResponseInfo_FixedString_2000

// @f4 0x142671510
namespace ns_bnet_HttpRequest_AddUserAgentHeader_Vector {
extern "C" {
    extern const wchar_t str_X_BNET_Agent[];
    extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
    unsigned long long bnet_impl_StringUtil_CodePointLength_wchar_t(const wchar_t* s);
}
void bnet_impl_detail_FixedString_Append_wchar_t_48_uint64(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetStringBase {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase() : ptr(0), len(0) {}
    ~NetStringBase() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetString48 : NetStringBase {
    wchar_t buf[48];

    NetString48(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = bnet_impl_StringUtil_CodePointLength_wchar_t(s);
        bnet_impl_detail_FixedString_Append_wchar_t_48_uint64(this, s, l);
    }
    ~NetString48() {}
};

NetString2000 bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(const void* globalInfo);
void bnet_BaseHttpRequest_AddHeader(void* req, const NetString48& name, const NetString2000& val);

struct HttpRequest {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest::AddUserAgentHeader(const void* globalInfo) {
    bnet_BaseHttpRequest_AddHeader(this, NetString48(str_X_BNET_Agent), bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(globalInfo));
}
}   // namespace ns_bnet_HttpRequest_AddUserAgentHeader_Vector

// @f4 0x142671d10
namespace ns_bnet_HttpRequest_SetResponseInfo_Vector {
struct FixedStr;
extern "C" void bnet_impl_detail_FixedString_Append_char_512_0_uint64(FixedStr* dst, const char* src, size_t len);

struct FixedStr {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr& o) {
        len = 0;
        buf[0] = 0;
        bnet_impl_detail_FixedString_Append_char_512_0_uint64(this, o.buf, o.len);
    }
};

struct ErrorBlock {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr msg;
    FixedStr detail;
};

struct ResultObj {
    uint8_t pad[0x30];
    ErrorBlock err;
};

struct ReqHandler {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj* result;

    void OnHttpError(HttpResp* resp);
};

extern "C" RawBody* bnet_HttpResponse_GetErrorMessage(HttpResp* resp, RawBody* out);
extern "C" void bnet_JsonSubString_CopyTo_512(RawBody* body, FixedStr* out);
extern "C" uint32_t bnet_HttpResponse_GetCode(HttpResp* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler::OnHttpError(HttpResp* resp) {
    RawBody rawBody;
    RawBody* bodyPtr = bnet_HttpResponse_GetErrorMessage(resp, &rawBody);
    FixedStr bodyStr;
    bodyStr.Clear();
    bnet_JsonSubString_CopyTo_512(bodyPtr, &bodyStr);

    ErrorBlock err;
    err.statusCode = resp->statusCode;
    err.errorCode = bnet_HttpResponse_GetCode(resp);
    err.msg.Assign(bodyStr);

    ResultObj* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    bnet_impl_detail_FixedString_Append_char_512_0_uint64(dm, err.msg.buf, mlen);

    FixedStr* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    bnet_impl_detail_FixedString_Append_char_512_0_uint64(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = bnet_HttpResponse_GetCode(resp);
    void* mapped = ((void* (*)(ReqHandler*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler*, void*))vt[6])(this, mapped);
}
}   // namespace ns_bnet_HttpRequest_SetResponseInfo_Vector

// @f4 0x142673b20
namespace ns_bnet_HttpRequest_AddUserAgentHeader_ConsumeResponse {
extern "C" {
    extern const wchar_t str_X_BNET_Agent[];
    extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
    unsigned long long bnet_impl_StringUtil_CodePointLength_wchar_t(const wchar_t* s);
}
void bnet_impl_detail_FixedString_Append_wchar_t_48_uint64(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetStringBase {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase() : ptr(0), len(0) {}
    ~NetStringBase() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetString48 : NetStringBase {
    wchar_t buf[48];

    NetString48(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = bnet_impl_StringUtil_CodePointLength_wchar_t(s);
        bnet_impl_detail_FixedString_Append_wchar_t_48_uint64(this, s, l);
    }
    ~NetString48() {}
};

NetString2000 bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(const void* globalInfo);
void bnet_BaseHttpRequest_AddHeader(void* req, const NetString48& name, const NetString2000& val);

struct HttpRequest {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest::AddUserAgentHeader(const void* globalInfo) {
    bnet_BaseHttpRequest_AddHeader(this, NetString48(str_X_BNET_Agent), bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(globalInfo));
}
}   // namespace ns_bnet_HttpRequest_AddUserAgentHeader_ConsumeResponse

// @f4 0x142674300
namespace ns_bnet_HttpRequest_SetResponseInfo_ConsumeResponse {
struct FixedStr;
extern "C" void bnet_impl_detail_FixedString_Append_char_512_0_uint64(FixedStr* dst, const char* src, size_t len);

struct FixedStr {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr& o) {
        len = 0;
        buf[0] = 0;
        bnet_impl_detail_FixedString_Append_char_512_0_uint64(this, o.buf, o.len);
    }
};

struct ErrorBlock {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr msg;
    FixedStr detail;
};

struct ResultObj {
    uint8_t pad[0x7e0];
    ErrorBlock err;
};

struct ReqHandler {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj* result;

    void OnHttpError(HttpResp* resp);
};

extern "C" RawBody* bnet_HttpResponse_GetErrorMessage(HttpResp* resp, RawBody* out);
extern "C" void bnet_JsonSubString_CopyTo_512(RawBody* body, FixedStr* out);
extern "C" uint32_t bnet_HttpResponse_GetCode(HttpResp* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler::OnHttpError(HttpResp* resp) {
    RawBody rawBody;
    RawBody* bodyPtr = bnet_HttpResponse_GetErrorMessage(resp, &rawBody);
    FixedStr bodyStr;
    bodyStr.Clear();
    bnet_JsonSubString_CopyTo_512(bodyPtr, &bodyStr);

    ErrorBlock err;
    err.statusCode = resp->statusCode;
    err.errorCode = bnet_HttpResponse_GetCode(resp);
    err.msg.Assign(bodyStr);

    ResultObj* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    bnet_impl_detail_FixedString_Append_char_512_0_uint64(dm, err.msg.buf, mlen);

    FixedStr* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    bnet_impl_detail_FixedString_Append_char_512_0_uint64(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = bnet_HttpResponse_GetCode(resp);
    void* mapped = ((void* (*)(ReqHandler*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler*, void*))vt[6])(this, mapped);
}
}   // namespace ns_bnet_HttpRequest_SetResponseInfo_ConsumeResponse

// @f4 0x142685350
namespace ns_bnet_HttpRequest_AddUserAgentHeader_Balance {
extern "C" {
    extern const wchar_t str_X_BNET_Agent[];
    extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
    unsigned long long bnet_impl_StringUtil_CodePointLength_wchar_t(const wchar_t* s);
}
void bnet_impl_detail_FixedString_Append_wchar_t_48_uint64(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetStringBase {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase() : ptr(0), len(0) {}
    ~NetStringBase() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetString48 : NetStringBase {
    wchar_t buf[48];

    NetString48(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = bnet_impl_StringUtil_CodePointLength_wchar_t(s);
        bnet_impl_detail_FixedString_Append_wchar_t_48_uint64(this, s, l);
    }
    ~NetString48() {}
};

NetString2000 bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(const void* globalInfo);
void bnet_BaseHttpRequest_AddHeader(void* req, const NetString48& name, const NetString2000& val);

struct HttpRequest {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest::AddUserAgentHeader(const void* globalInfo) {
    bnet_BaseHttpRequest_AddHeader(this, NetString48(str_X_BNET_Agent), bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(globalInfo));
}
}   // namespace ns_bnet_HttpRequest_AddUserAgentHeader_Balance

// @f4 0x142685880
namespace ns_bnet_HttpRequest_SetResponseInfo_Balance {
struct FixedStr;
extern "C" void bnet_impl_detail_FixedString_Append_char_512_0_uint64(FixedStr* dst, const char* src, size_t len);

struct FixedStr {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr& o) {
        len = 0;
        buf[0] = 0;
        bnet_impl_detail_FixedString_Append_char_512_0_uint64(this, o.buf, o.len);
    }
};

struct ErrorBlock {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr msg;
    FixedStr detail;
};

struct ResultObj {
    uint8_t pad[0x30];
    ErrorBlock err;
};

struct ReqHandler {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj* result;

    void OnHttpError(HttpResp* resp);
};

extern "C" RawBody* bnet_HttpResponse_GetErrorMessage(HttpResp* resp, RawBody* out);
extern "C" void bnet_JsonSubString_CopyTo_512(RawBody* body, FixedStr* out);
extern "C" uint32_t bnet_HttpResponse_GetCode(HttpResp* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler::OnHttpError(HttpResp* resp) {
    RawBody rawBody;
    RawBody* bodyPtr = bnet_HttpResponse_GetErrorMessage(resp, &rawBody);
    FixedStr bodyStr;
    bodyStr.Clear();
    bnet_JsonSubString_CopyTo_512(bodyPtr, &bodyStr);

    ErrorBlock err;
    err.statusCode = resp->statusCode;
    err.errorCode = bnet_HttpResponse_GetCode(resp);
    err.msg.Assign(bodyStr);

    ResultObj* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    bnet_impl_detail_FixedString_Append_char_512_0_uint64(dm, err.msg.buf, mlen);

    FixedStr* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    bnet_impl_detail_FixedString_Append_char_512_0_uint64(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = bnet_HttpResponse_GetCode(resp);
    void* mapped = ((void* (*)(ReqHandler*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler*, void*))vt[6])(this, mapped);
}
}   // namespace ns_bnet_HttpRequest_SetResponseInfo_Balance

// @f4 0x142686440
namespace ns_bnet_HttpRequest_AddUserAgentHeader_PurchaseResult {
extern "C" {
    extern const wchar_t str_X_BNET_Agent[];
    extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
    unsigned long long bnet_impl_StringUtil_CodePointLength_wchar_t(const wchar_t* s);
}
void bnet_impl_detail_FixedString_Append_wchar_t_48_uint64(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetStringBase {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase() : ptr(0), len(0) {}
    ~NetStringBase() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetString48 : NetStringBase {
    wchar_t buf[48];

    NetString48(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = bnet_impl_StringUtil_CodePointLength_wchar_t(s);
        bnet_impl_detail_FixedString_Append_wchar_t_48_uint64(this, s, l);
    }
    ~NetString48() {}
};

NetString2000 bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(const void* globalInfo);
void bnet_BaseHttpRequest_AddHeader(void* req, const NetString48& name, const NetString2000& val);

struct HttpRequest {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest::AddUserAgentHeader(const void* globalInfo) {
    bnet_BaseHttpRequest_AddHeader(this, NetString48(str_X_BNET_Agent), bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(globalInfo));
}
}   // namespace ns_bnet_HttpRequest_AddUserAgentHeader_PurchaseResult

// @f4 0x1426868a0
namespace ns_bnet_HttpRequest_SetResponseInfo_PurchaseResult {
struct FixedStr;
extern "C" void bnet_impl_detail_FixedString_Append_char_512_0_uint64(FixedStr* dst, const char* src, size_t len);

struct FixedStr {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr& o) {
        len = 0;
        buf[0] = 0;
        bnet_impl_detail_FixedString_Append_char_512_0_uint64(this, o.buf, o.len);
    }
};

struct ErrorBlock {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr msg;
    FixedStr detail;
};

struct ResultObj {
    uint8_t pad[0x30];
    ErrorBlock err;
};

struct ReqHandler {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj* result;

    void OnHttpError(HttpResp* resp);
};

extern "C" RawBody* bnet_HttpResponse_GetErrorMessage(HttpResp* resp, RawBody* out);
extern "C" void bnet_JsonSubString_CopyTo_512(RawBody* body, FixedStr* out);
extern "C" uint32_t bnet_HttpResponse_GetCode(HttpResp* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler::OnHttpError(HttpResp* resp) {
    RawBody rawBody;
    RawBody* bodyPtr = bnet_HttpResponse_GetErrorMessage(resp, &rawBody);
    FixedStr bodyStr;
    bodyStr.Clear();
    bnet_JsonSubString_CopyTo_512(bodyPtr, &bodyStr);

    ErrorBlock err;
    err.statusCode = resp->statusCode;
    err.errorCode = bnet_HttpResponse_GetCode(resp);
    err.msg.Assign(bodyStr);

    ResultObj* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    bnet_impl_detail_FixedString_Append_char_512_0_uint64(dm, err.msg.buf, mlen);

    FixedStr* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    bnet_impl_detail_FixedString_Append_char_512_0_uint64(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = bnet_HttpResponse_GetCode(resp);
    void* mapped = ((void* (*)(ReqHandler*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler*, void*))vt[6])(this, mapped);
}
}   // namespace ns_bnet_HttpRequest_SetResponseInfo_PurchaseResult

// @f4 0x14268c3f0
namespace ns_bnet_HttpRequest_AddUserAgentHeader_Catalog_Item {
extern "C" {
    extern const wchar_t str_X_BNET_Agent[];
    extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
    unsigned long long bnet_impl_StringUtil_CodePointLength_wchar_t(const wchar_t* s);
}
void bnet_impl_detail_FixedString_Append_wchar_t_48_uint64(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetStringBase {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase() : ptr(0), len(0) {}
    ~NetStringBase() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetString48 : NetStringBase {
    wchar_t buf[48];

    NetString48(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = bnet_impl_StringUtil_CodePointLength_wchar_t(s);
        bnet_impl_detail_FixedString_Append_wchar_t_48_uint64(this, s, l);
    }
    ~NetString48() {}
};

NetString2000 bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(const void* globalInfo);
void bnet_BaseHttpRequest_AddHeader(void* req, const NetString48& name, const NetString2000& val);

struct HttpRequest {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest::AddUserAgentHeader(const void* globalInfo) {
    bnet_BaseHttpRequest_AddHeader(this, NetString48(str_X_BNET_Agent), bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(globalInfo));
}
}   // namespace ns_bnet_HttpRequest_AddUserAgentHeader_Catalog_Item

// @f4 0x14268cbf0
namespace ns_bnet_HttpRequest_SetResponseInfo_Catalog_Item {
struct FixedStr;
extern "C" void bnet_impl_detail_FixedString_Append_char_512_0_uint64(FixedStr* dst, const char* src, size_t len);

struct FixedStr {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr& o) {
        len = 0;
        buf[0] = 0;
        bnet_impl_detail_FixedString_Append_char_512_0_uint64(this, o.buf, o.len);
    }
};

struct ErrorBlock {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr msg;
    FixedStr detail;
};

struct ResultObj {
    uint8_t pad[0x30];
    ErrorBlock err;
};

struct ReqHandler {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj* result;

    void OnHttpError(HttpResp* resp);
};

extern "C" RawBody* bnet_HttpResponse_GetErrorMessage(HttpResp* resp, RawBody* out);
extern "C" void bnet_JsonSubString_CopyTo_512(RawBody* body, FixedStr* out);
extern "C" uint32_t bnet_HttpResponse_GetCode(HttpResp* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler::OnHttpError(HttpResp* resp) {
    RawBody rawBody;
    RawBody* bodyPtr = bnet_HttpResponse_GetErrorMessage(resp, &rawBody);
    FixedStr bodyStr;
    bodyStr.Clear();
    bnet_JsonSubString_CopyTo_512(bodyPtr, &bodyStr);

    ErrorBlock err;
    err.statusCode = resp->statusCode;
    err.errorCode = bnet_HttpResponse_GetCode(resp);
    err.msg.Assign(bodyStr);

    ResultObj* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    bnet_impl_detail_FixedString_Append_char_512_0_uint64(dm, err.msg.buf, mlen);

    FixedStr* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    bnet_impl_detail_FixedString_Append_char_512_0_uint64(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = bnet_HttpResponse_GetCode(resp);
    void* mapped = ((void* (*)(ReqHandler*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler*, void*))vt[6])(this, mapped);
}
}   // namespace ns_bnet_HttpRequest_SetResponseInfo_Catalog_Item

// @f4 0x142690e70
namespace ns_bnet_HttpRequest_AddUserAgentHeader_ListItemsResult {
extern "C" {
    extern const wchar_t str_X_BNET_Agent[];
    extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
    unsigned long long bnet_impl_StringUtil_CodePointLength_wchar_t(const wchar_t* s);
}
void bnet_impl_detail_FixedString_Append_wchar_t_48_uint64(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetStringBase {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase() : ptr(0), len(0) {}
    ~NetStringBase() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetString48 : NetStringBase {
    wchar_t buf[48];

    NetString48(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = bnet_impl_StringUtil_CodePointLength_wchar_t(s);
        bnet_impl_detail_FixedString_Append_wchar_t_48_uint64(this, s, l);
    }
    ~NetString48() {}
};

NetString2000 bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(const void* globalInfo);
void bnet_BaseHttpRequest_AddHeader(void* req, const NetString48& name, const NetString2000& val);

struct HttpRequest {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest::AddUserAgentHeader(const void* globalInfo) {
    bnet_BaseHttpRequest_AddHeader(this, NetString48(str_X_BNET_Agent), bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(globalInfo));
}
}   // namespace ns_bnet_HttpRequest_AddUserAgentHeader_ListItemsResult

// @f4 0x142691860
namespace ns_bnet_HttpRequest_SetResponseInfo_ListItemsResult {
struct FixedStr;
extern "C" void bnet_impl_detail_FixedString_Append_char_512_0_uint64(FixedStr* dst, const char* src, size_t len);

struct FixedStr {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr& o) {
        len = 0;
        buf[0] = 0;
        bnet_impl_detail_FixedString_Append_char_512_0_uint64(this, o.buf, o.len);
    }
};

struct ErrorBlock {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr msg;
    FixedStr detail;
};

struct ResultObj {
    uint8_t pad[0x40];
    ErrorBlock err;
};

struct ReqHandler {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj* result;

    void OnHttpError(HttpResp* resp);
};

extern "C" RawBody* bnet_HttpResponse_GetErrorMessage(HttpResp* resp, RawBody* out);
extern "C" void bnet_JsonSubString_CopyTo_512(RawBody* body, FixedStr* out);
extern "C" uint32_t bnet_HttpResponse_GetCode(HttpResp* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler::OnHttpError(HttpResp* resp) {
    RawBody rawBody;
    RawBody* bodyPtr = bnet_HttpResponse_GetErrorMessage(resp, &rawBody);
    FixedStr bodyStr;
    bodyStr.Clear();
    bnet_JsonSubString_CopyTo_512(bodyPtr, &bodyStr);

    ErrorBlock err;
    err.statusCode = resp->statusCode;
    err.errorCode = bnet_HttpResponse_GetCode(resp);
    err.msg.Assign(bodyStr);

    ResultObj* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    bnet_impl_detail_FixedString_Append_char_512_0_uint64(dm, err.msg.buf, mlen);

    FixedStr* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    bnet_impl_detail_FixedString_Append_char_512_0_uint64(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = bnet_HttpResponse_GetCode(resp);
    void* mapped = ((void* (*)(ReqHandler*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler*, void*))vt[6])(this, mapped);
}
}   // namespace ns_bnet_HttpRequest_SetResponseInfo_ListItemsResult

// @f4 0x142693ca0
namespace ns_bnet_HttpRequest_AddUserAgentHeader_CMS {
extern "C" {
    extern const wchar_t str_X_BNET_Agent[];
    extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
    unsigned long long bnet_impl_StringUtil_CodePointLength_wchar_t(const wchar_t* s);
}
void bnet_impl_detail_FixedString_Append_wchar_t_48_uint64(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetStringBase {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase() : ptr(0), len(0) {}
    ~NetStringBase() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetString48 : NetStringBase {
    wchar_t buf[48];

    NetString48(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = bnet_impl_StringUtil_CodePointLength_wchar_t(s);
        bnet_impl_detail_FixedString_Append_wchar_t_48_uint64(this, s, l);
    }
    ~NetString48() {}
};

NetString2000 bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(const void* globalInfo);
void bnet_BaseHttpRequest_AddHeader(void* req, const NetString48& name, const NetString2000& val);

struct HttpRequest {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest::AddUserAgentHeader(const void* globalInfo) {
    bnet_BaseHttpRequest_AddHeader(this, NetString48(str_X_BNET_Agent), bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(globalInfo));
}
}   // namespace ns_bnet_HttpRequest_AddUserAgentHeader_CMS

// @f4 0x142694310
namespace ns_bnet_HttpRequest_SetResponseInfo_CMS {
struct FixedStr;
extern "C" void bnet_impl_detail_FixedString_Append_char_512_0_uint64(FixedStr* dst, const char* src, size_t len);

struct FixedStr {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr& o) {
        len = 0;
        buf[0] = 0;
        bnet_impl_detail_FixedString_Append_char_512_0_uint64(this, o.buf, o.len);
    }
};

struct ErrorBlock {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr msg;
    FixedStr detail;
};

struct ResultObj {
    uint8_t pad[0x30];
    ErrorBlock err;
};

struct ReqHandler {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj* result;

    void OnHttpError(HttpResp* resp);
};

extern "C" RawBody* bnet_HttpResponse_GetErrorMessage(HttpResp* resp, RawBody* out);
extern "C" void bnet_JsonSubString_CopyTo_512(RawBody* body, FixedStr* out);
extern "C" uint32_t bnet_HttpResponse_GetCode(HttpResp* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler::OnHttpError(HttpResp* resp) {
    RawBody rawBody;
    RawBody* bodyPtr = bnet_HttpResponse_GetErrorMessage(resp, &rawBody);
    FixedStr bodyStr;
    bodyStr.Clear();
    bnet_JsonSubString_CopyTo_512(bodyPtr, &bodyStr);

    ErrorBlock err;
    err.statusCode = resp->statusCode;
    err.errorCode = bnet_HttpResponse_GetCode(resp);
    err.msg.Assign(bodyStr);

    ResultObj* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    bnet_impl_detail_FixedString_Append_char_512_0_uint64(dm, err.msg.buf, mlen);

    FixedStr* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    bnet_impl_detail_FixedString_Append_char_512_0_uint64(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = bnet_HttpResponse_GetCode(resp);
    void* mapped = ((void* (*)(ReqHandler*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler*, void*))vt[6])(this, mapped);
}
}   // namespace ns_bnet_HttpRequest_SetResponseInfo_CMS

// @f4 0x142695cb0
namespace ns_bnet_HttpRequest_AddUserAgentHeader_Status {
extern "C" {
    extern const wchar_t str_X_BNET_Agent[];
    extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
    unsigned long long bnet_impl_StringUtil_CodePointLength_wchar_t(const wchar_t* s);
}
void bnet_impl_detail_FixedString_Append_wchar_t_48_uint64(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetStringBase {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase() : ptr(0), len(0) {}
    ~NetStringBase() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetString48 : NetStringBase {
    wchar_t buf[48];

    NetString48(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = bnet_impl_StringUtil_CodePointLength_wchar_t(s);
        bnet_impl_detail_FixedString_Append_wchar_t_48_uint64(this, s, l);
    }
    ~NetString48() {}
};

NetString2000 bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(const void* globalInfo);
void bnet_BaseHttpRequest_AddHeader(void* req, const NetString48& name, const NetString2000& val);

struct HttpRequest {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest::AddUserAgentHeader(const void* globalInfo) {
    bnet_BaseHttpRequest_AddHeader(this, NetString48(str_X_BNET_Agent), bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(globalInfo));
}
}   // namespace ns_bnet_HttpRequest_AddUserAgentHeader_Status

// @f4 0x1426966e0
namespace ns_bnet_HttpRequest_SetResponseInfo_Status {
struct FixedStr;
extern "C" void bnet_impl_detail_FixedString_Append_char_512_0_uint64(FixedStr* dst, const char* src, size_t len);

struct FixedStr {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr& o) {
        len = 0;
        buf[0] = 0;
        bnet_impl_detail_FixedString_Append_char_512_0_uint64(this, o.buf, o.len);
    }
};

struct ErrorBlock {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr msg;
    FixedStr detail;
};

struct ResultObj {
    uint8_t pad[0x30];
    ErrorBlock err;
};

struct ReqHandler {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj* result;

    void OnHttpError(HttpResp* resp);
};

extern "C" RawBody* bnet_HttpResponse_GetErrorMessage(HttpResp* resp, RawBody* out);
extern "C" void bnet_JsonSubString_CopyTo_512(RawBody* body, FixedStr* out);
extern "C" uint32_t bnet_HttpResponse_GetCode(HttpResp* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler::OnHttpError(HttpResp* resp) {
    RawBody rawBody;
    RawBody* bodyPtr = bnet_HttpResponse_GetErrorMessage(resp, &rawBody);
    FixedStr bodyStr;
    bodyStr.Clear();
    bnet_JsonSubString_CopyTo_512(bodyPtr, &bodyStr);

    ErrorBlock err;
    err.statusCode = resp->statusCode;
    err.errorCode = bnet_HttpResponse_GetCode(resp);
    err.msg.Assign(bodyStr);

    ResultObj* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    bnet_impl_detail_FixedString_Append_char_512_0_uint64(dm, err.msg.buf, mlen);

    FixedStr* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    bnet_impl_detail_FixedString_Append_char_512_0_uint64(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = bnet_HttpResponse_GetCode(resp);
    void* mapped = ((void* (*)(ReqHandler*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler*, void*))vt[6])(this, mapped);
}
}   // namespace ns_bnet_HttpRequest_SetResponseInfo_Status

// @f4 0x142697e20
namespace ns_bnet_HttpRequest_AddUserAgentHeader_uint64 {
extern "C" {
    extern const wchar_t str_X_BNET_Agent[];
    extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
    unsigned long long bnet_impl_StringUtil_CodePointLength_wchar_t(const wchar_t* s);
}
void bnet_impl_detail_FixedString_Append_wchar_t_48_uint64(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetStringBase {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase() : ptr(0), len(0) {}
    ~NetStringBase() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetString48 : NetStringBase {
    wchar_t buf[48];

    NetString48(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = bnet_impl_StringUtil_CodePointLength_wchar_t(s);
        bnet_impl_detail_FixedString_Append_wchar_t_48_uint64(this, s, l);
    }
    ~NetString48() {}
};

NetString2000 bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(const void* globalInfo);
void bnet_BaseHttpRequest_AddHeader(void* req, const NetString48& name, const NetString2000& val);

struct HttpRequest {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest::AddUserAgentHeader(const void* globalInfo) {
    bnet_BaseHttpRequest_AddHeader(this, NetString48(str_X_BNET_Agent), bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(globalInfo));
}
}   // namespace ns_bnet_HttpRequest_AddUserAgentHeader_uint64

// @f4 0x142698140
namespace ns_bnet_HttpRequest_SetResponseInfo_uint64 {
struct FixedStr;
extern "C" void bnet_impl_detail_FixedString_Append_char_512_0_uint64(FixedStr* dst, const char* src, size_t len);

struct FixedStr {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr& o) {
        len = 0;
        buf[0] = 0;
        bnet_impl_detail_FixedString_Append_char_512_0_uint64(this, o.buf, o.len);
    }
};

struct ErrorBlock {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr msg;
    FixedStr detail;
};

struct ResultObj {
    uint8_t pad[0x28];
    ErrorBlock err;
};

struct ReqHandler {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj* result;

    void OnHttpError(HttpResp* resp);
};

extern "C" RawBody* bnet_HttpResponse_GetErrorMessage(HttpResp* resp, RawBody* out);
extern "C" void bnet_JsonSubString_CopyTo_512(RawBody* body, FixedStr* out);
extern "C" uint32_t bnet_HttpResponse_GetCode(HttpResp* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler::OnHttpError(HttpResp* resp) {
    RawBody rawBody;
    RawBody* bodyPtr = bnet_HttpResponse_GetErrorMessage(resp, &rawBody);
    FixedStr bodyStr;
    bodyStr.Clear();
    bnet_JsonSubString_CopyTo_512(bodyPtr, &bodyStr);

    ErrorBlock err;
    err.statusCode = resp->statusCode;
    err.errorCode = bnet_HttpResponse_GetCode(resp);
    err.msg.Assign(bodyStr);

    ResultObj* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    bnet_impl_detail_FixedString_Append_char_512_0_uint64(dm, err.msg.buf, mlen);

    FixedStr* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    bnet_impl_detail_FixedString_Append_char_512_0_uint64(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = bnet_HttpResponse_GetCode(resp);
    void* mapped = ((void* (*)(ReqHandler*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler*, void*))vt[6])(this, mapped);
}
}   // namespace ns_bnet_HttpRequest_SetResponseInfo_uint64

// @f4 0x14269af80
namespace ns_bnet_HttpRequest_AddUserAgentHeader_CdpFileInfoResult {
extern "C" {
    extern const wchar_t str_X_BNET_Agent[];
    extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
    unsigned long long bnet_impl_StringUtil_CodePointLength_wchar_t(const wchar_t* s);
}
void bnet_impl_detail_FixedString_Append_wchar_t_48_uint64(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetStringBase {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase() : ptr(0), len(0) {}
    ~NetStringBase() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetString48 : NetStringBase {
    wchar_t buf[48];

    NetString48(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = bnet_impl_StringUtil_CodePointLength_wchar_t(s);
        bnet_impl_detail_FixedString_Append_wchar_t_48_uint64(this, s, l);
    }
    ~NetString48() {}
};

NetString2000 bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(const void* globalInfo);
void bnet_BaseHttpRequest_AddHeader(void* req, const NetString48& name, const NetString2000& val);

struct HttpRequest {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest::AddUserAgentHeader(const void* globalInfo) {
    bnet_BaseHttpRequest_AddHeader(this, NetString48(str_X_BNET_Agent), bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(globalInfo));
}
}   // namespace ns_bnet_HttpRequest_AddUserAgentHeader_CdpFileInfoResult

// @f4 0x14269bca0
namespace ns_bnet_HttpRequest_SetResponseInfo_CdpFileInfoResult {
struct FixedStr;
extern "C" void bnet_impl_detail_FixedString_Append_char_512_0_uint64(FixedStr* dst, const char* src, size_t len);

struct FixedStr {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr& o) {
        len = 0;
        buf[0] = 0;
        bnet_impl_detail_FixedString_Append_char_512_0_uint64(this, o.buf, o.len);
    }
};

struct ErrorBlock {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr msg;
    FixedStr detail;
};

struct ResultObj {
    uint8_t pad[0x30];
    ErrorBlock err;
};

struct ReqHandler {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj* result;

    void OnHttpError(HttpResp* resp);
};

extern "C" RawBody* bnet_HttpResponse_GetErrorMessage(HttpResp* resp, RawBody* out);
extern "C" void bnet_JsonSubString_CopyTo_512(RawBody* body, FixedStr* out);
extern "C" uint32_t bnet_HttpResponse_GetCode(HttpResp* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler::OnHttpError(HttpResp* resp) {
    RawBody rawBody;
    RawBody* bodyPtr = bnet_HttpResponse_GetErrorMessage(resp, &rawBody);
    FixedStr bodyStr;
    bodyStr.Clear();
    bnet_JsonSubString_CopyTo_512(bodyPtr, &bodyStr);

    ErrorBlock err;
    err.statusCode = resp->statusCode;
    err.errorCode = bnet_HttpResponse_GetCode(resp);
    err.msg.Assign(bodyStr);

    ResultObj* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    bnet_impl_detail_FixedString_Append_char_512_0_uint64(dm, err.msg.buf, mlen);

    FixedStr* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    bnet_impl_detail_FixedString_Append_char_512_0_uint64(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = bnet_HttpResponse_GetCode(resp);
    void* mapped = ((void* (*)(ReqHandler*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler*, void*))vt[6])(this, mapped);
}
}   // namespace ns_bnet_HttpRequest_SetResponseInfo_CdpFileInfoResult

// @f4 0x14269d520
namespace ns_bnet_HttpRequest_AddUserAgentHeader_CdpKeyResult {
extern "C" {
    extern const wchar_t str_X_BNET_Agent[];
    extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
    unsigned long long bnet_impl_StringUtil_CodePointLength_wchar_t(const wchar_t* s);
}
void bnet_impl_detail_FixedString_Append_wchar_t_48_uint64(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetStringBase {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase() : ptr(0), len(0) {}
    ~NetStringBase() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetString48 : NetStringBase {
    wchar_t buf[48];

    NetString48(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = bnet_impl_StringUtil_CodePointLength_wchar_t(s);
        bnet_impl_detail_FixedString_Append_wchar_t_48_uint64(this, s, l);
    }
    ~NetString48() {}
};

NetString2000 bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(const void* globalInfo);
void bnet_BaseHttpRequest_AddHeader(void* req, const NetString48& name, const NetString2000& val);

struct HttpRequest {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest::AddUserAgentHeader(const void* globalInfo) {
    bnet_BaseHttpRequest_AddHeader(this, NetString48(str_X_BNET_Agent), bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(globalInfo));
}
}   // namespace ns_bnet_HttpRequest_AddUserAgentHeader_CdpKeyResult

// @f4 0x14269df20
namespace ns_bnet_HttpRequest_SetResponseInfo_CdpKeyResult {
struct FixedStr;
extern "C" void bnet_impl_detail_FixedString_Append_char_512_0_uint64(FixedStr* dst, const char* src, size_t len);

struct FixedStr {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr& o) {
        len = 0;
        buf[0] = 0;
        bnet_impl_detail_FixedString_Append_char_512_0_uint64(this, o.buf, o.len);
    }
};

struct ErrorBlock {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr msg;
    FixedStr detail;
};

struct ResultObj {
    uint8_t pad[0x30];
    ErrorBlock err;
};

struct ReqHandler {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj* result;

    void OnHttpError(HttpResp* resp);
};

extern "C" RawBody* bnet_HttpResponse_GetErrorMessage(HttpResp* resp, RawBody* out);
extern "C" void bnet_JsonSubString_CopyTo_512(RawBody* body, FixedStr* out);
extern "C" uint32_t bnet_HttpResponse_GetCode(HttpResp* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler::OnHttpError(HttpResp* resp) {
    RawBody rawBody;
    RawBody* bodyPtr = bnet_HttpResponse_GetErrorMessage(resp, &rawBody);
    FixedStr bodyStr;
    bodyStr.Clear();
    bnet_JsonSubString_CopyTo_512(bodyPtr, &bodyStr);

    ErrorBlock err;
    err.statusCode = resp->statusCode;
    err.errorCode = bnet_HttpResponse_GetCode(resp);
    err.msg.Assign(bodyStr);

    ResultObj* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    bnet_impl_detail_FixedString_Append_char_512_0_uint64(dm, err.msg.buf, mlen);

    FixedStr* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    bnet_impl_detail_FixedString_Append_char_512_0_uint64(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = bnet_HttpResponse_GetCode(resp);
    void* mapped = ((void* (*)(ReqHandler*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler*, void*))vt[6])(this, mapped);
}
}   // namespace ns_bnet_HttpRequest_SetResponseInfo_CdpKeyResult

// @f4 0x1426bbfe0
namespace ns_bnet_HttpRequest_AddUserAgentHeader_LegalDocument {
extern "C" {
    extern const wchar_t str_X_BNET_Agent[];
    extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
    unsigned long long bnet_impl_StringUtil_CodePointLength_wchar_t(const wchar_t* s);
}
void bnet_impl_detail_FixedString_Append_wchar_t_48_uint64(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetStringBase {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase() : ptr(0), len(0) {}
    ~NetStringBase() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetString48 : NetStringBase {
    wchar_t buf[48];

    NetString48(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = bnet_impl_StringUtil_CodePointLength_wchar_t(s);
        bnet_impl_detail_FixedString_Append_wchar_t_48_uint64(this, s, l);
    }
    ~NetString48() {}
};

NetString2000 bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(const void* globalInfo);
void bnet_BaseHttpRequest_AddHeader(void* req, const NetString48& name, const NetString2000& val);

struct HttpRequest {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest::AddUserAgentHeader(const void* globalInfo) {
    bnet_BaseHttpRequest_AddHeader(this, NetString48(str_X_BNET_Agent), bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(globalInfo));
}
}   // namespace ns_bnet_HttpRequest_AddUserAgentHeader_LegalDocument

// @f4 0x1426bc440
namespace ns_bnet_HttpRequest_SetResponseInfo_LegalDocument {
struct FixedStr;
extern "C" void bnet_impl_detail_FixedString_Append_char_512_0_uint64(FixedStr* dst, const char* src, size_t len);

struct FixedStr {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr& o) {
        len = 0;
        buf[0] = 0;
        bnet_impl_detail_FixedString_Append_char_512_0_uint64(this, o.buf, o.len);
    }
};

struct ErrorBlock {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr msg;
    FixedStr detail;
};

struct ResultObj {
    uint8_t pad[0x30];
    ErrorBlock err;
};

struct ReqHandler {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj* result;

    void OnHttpError(HttpResp* resp);
};

extern "C" RawBody* bnet_HttpResponse_GetErrorMessage(HttpResp* resp, RawBody* out);
extern "C" void bnet_JsonSubString_CopyTo_512(RawBody* body, FixedStr* out);
extern "C" uint32_t bnet_HttpResponse_GetCode(HttpResp* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler::OnHttpError(HttpResp* resp) {
    RawBody rawBody;
    RawBody* bodyPtr = bnet_HttpResponse_GetErrorMessage(resp, &rawBody);
    FixedStr bodyStr;
    bodyStr.Clear();
    bnet_JsonSubString_CopyTo_512(bodyPtr, &bodyStr);

    ErrorBlock err;
    err.statusCode = resp->statusCode;
    err.errorCode = bnet_HttpResponse_GetCode(resp);
    err.msg.Assign(bodyStr);

    ResultObj* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    bnet_impl_detail_FixedString_Append_char_512_0_uint64(dm, err.msg.buf, mlen);

    FixedStr* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    bnet_impl_detail_FixedString_Append_char_512_0_uint64(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = bnet_HttpResponse_GetCode(resp);
    void* mapped = ((void* (*)(ReqHandler*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler*, void*))vt[6])(this, mapped);
}
}   // namespace ns_bnet_HttpRequest_SetResponseInfo_LegalDocument

// @f4 0x1426c1fd0
namespace ns_bnet_HttpRequest_AddUserAgentHeader_BeamUserData {
extern "C" {
    extern const wchar_t str_X_BNET_Agent[];
    extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
    unsigned long long bnet_impl_StringUtil_CodePointLength_wchar_t(const wchar_t* s);
}
void bnet_impl_detail_FixedString_Append_wchar_t_48_uint64(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetStringBase {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase() : ptr(0), len(0) {}
    ~NetStringBase() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetString48 : NetStringBase {
    wchar_t buf[48];

    NetString48(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = bnet_impl_StringUtil_CodePointLength_wchar_t(s);
        bnet_impl_detail_FixedString_Append_wchar_t_48_uint64(this, s, l);
    }
    ~NetString48() {}
};

NetString2000 bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(const void* globalInfo);
void bnet_BaseHttpRequest_AddHeader(void* req, const NetString48& name, const NetString2000& val);

struct HttpRequest {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest::AddUserAgentHeader(const void* globalInfo) {
    bnet_BaseHttpRequest_AddHeader(this, NetString48(str_X_BNET_Agent), bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(globalInfo));
}
}   // namespace ns_bnet_HttpRequest_AddUserAgentHeader_BeamUserData

// @f4 0x1426c23b0
namespace ns_bnet_HttpRequest_SetResponseInfo_BeamUserData {
struct FixedStr;
extern "C" void bnet_impl_detail_FixedString_Append_char_512_0_uint64(FixedStr* dst, const char* src, size_t len);

struct FixedStr {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr& o) {
        len = 0;
        buf[0] = 0;
        bnet_impl_detail_FixedString_Append_char_512_0_uint64(this, o.buf, o.len);
    }
};

struct ErrorBlock {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr msg;
    FixedStr detail;
};

struct ResultObj {
    uint8_t pad[0x30];
    ErrorBlock err;
};

struct ReqHandler {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj* result;

    void OnHttpError(HttpResp* resp);
};

extern "C" RawBody* bnet_HttpResponse_GetErrorMessage(HttpResp* resp, RawBody* out);
extern "C" void bnet_JsonSubString_CopyTo_512(RawBody* body, FixedStr* out);
extern "C" uint32_t bnet_HttpResponse_GetCode(HttpResp* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler::OnHttpError(HttpResp* resp) {
    RawBody rawBody;
    RawBody* bodyPtr = bnet_HttpResponse_GetErrorMessage(resp, &rawBody);
    FixedStr bodyStr;
    bodyStr.Clear();
    bnet_JsonSubString_CopyTo_512(bodyPtr, &bodyStr);

    ErrorBlock err;
    err.statusCode = resp->statusCode;
    err.errorCode = bnet_HttpResponse_GetCode(resp);
    err.msg.Assign(bodyStr);

    ResultObj* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    bnet_impl_detail_FixedString_Append_char_512_0_uint64(dm, err.msg.buf, mlen);

    FixedStr* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    bnet_impl_detail_FixedString_Append_char_512_0_uint64(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = bnet_HttpResponse_GetCode(resp);
    void* mapped = ((void* (*)(ReqHandler*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler*, void*))vt[6])(this, mapped);
}
}   // namespace ns_bnet_HttpRequest_SetResponseInfo_BeamUserData

// @f4 0x1426c4310
namespace ns_bnet_HttpRequest_AddUserAgentHeader_UpgradeTokenResult {
extern "C" {
    extern const wchar_t str_X_BNET_Agent[];
    extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
    unsigned long long bnet_impl_StringUtil_CodePointLength_wchar_t(const wchar_t* s);
}
void bnet_impl_detail_FixedString_Append_wchar_t_48_uint64(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetStringBase {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase() : ptr(0), len(0) {}
    ~NetStringBase() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetString48 : NetStringBase {
    wchar_t buf[48];

    NetString48(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = bnet_impl_StringUtil_CodePointLength_wchar_t(s);
        bnet_impl_detail_FixedString_Append_wchar_t_48_uint64(this, s, l);
    }
    ~NetString48() {}
};

NetString2000 bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(const void* globalInfo);
void bnet_BaseHttpRequest_AddHeader(void* req, const NetString48& name, const NetString2000& val);

struct HttpRequest {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest::AddUserAgentHeader(const void* globalInfo) {
    bnet_BaseHttpRequest_AddHeader(this, NetString48(str_X_BNET_Agent), bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(globalInfo));
}
}   // namespace ns_bnet_HttpRequest_AddUserAgentHeader_UpgradeTokenResult

// @f4 0x1426c48e0
namespace ns_bnet_HttpRequest_SetResponseInfo_UpgradeTokenResult {
struct FixedStr;
extern "C" void bnet_impl_detail_FixedString_Append_char_512_0_uint64(FixedStr* dst, const char* src, size_t len);

struct FixedStr {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr& o) {
        len = 0;
        buf[0] = 0;
        bnet_impl_detail_FixedString_Append_char_512_0_uint64(this, o.buf, o.len);
    }
};

struct ErrorBlock {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr msg;
    FixedStr detail;
};

struct ResultObj {
    uint8_t pad[0x30];
    ErrorBlock err;
};

struct ReqHandler {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj* result;

    void OnHttpError(HttpResp* resp);
};

extern "C" RawBody* bnet_HttpResponse_GetErrorMessage(HttpResp* resp, RawBody* out);
extern "C" void bnet_JsonSubString_CopyTo_512(RawBody* body, FixedStr* out);
extern "C" uint32_t bnet_HttpResponse_GetCode(HttpResp* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler::OnHttpError(HttpResp* resp) {
    RawBody rawBody;
    RawBody* bodyPtr = bnet_HttpResponse_GetErrorMessage(resp, &rawBody);
    FixedStr bodyStr;
    bodyStr.Clear();
    bnet_JsonSubString_CopyTo_512(bodyPtr, &bodyStr);

    ErrorBlock err;
    err.statusCode = resp->statusCode;
    err.errorCode = bnet_HttpResponse_GetCode(resp);
    err.msg.Assign(bodyStr);

    ResultObj* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    bnet_impl_detail_FixedString_Append_char_512_0_uint64(dm, err.msg.buf, mlen);

    FixedStr* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    bnet_impl_detail_FixedString_Append_char_512_0_uint64(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = bnet_HttpResponse_GetCode(resp);
    void* mapped = ((void* (*)(ReqHandler*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler*, void*))vt[6])(this, mapped);
}
}   // namespace ns_bnet_HttpRequest_SetResponseInfo_UpgradeTokenResult

// @f4 0x1426c6ee0
namespace ns_bnet_HttpRequest_AddUserAgentHeader_ExternalAccountInfo {
extern "C" {
    extern const wchar_t str_X_BNET_Agent[];
    extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
    unsigned long long bnet_impl_StringUtil_CodePointLength_wchar_t(const wchar_t* s);
}
void bnet_impl_detail_FixedString_Append_wchar_t_48_uint64(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetStringBase {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase() : ptr(0), len(0) {}
    ~NetStringBase() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetString48 : NetStringBase {
    wchar_t buf[48];

    NetString48(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = bnet_impl_StringUtil_CodePointLength_wchar_t(s);
        bnet_impl_detail_FixedString_Append_wchar_t_48_uint64(this, s, l);
    }
    ~NetString48() {}
};

NetString2000 bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(const void* globalInfo);
void bnet_BaseHttpRequest_AddHeader(void* req, const NetString48& name, const NetString2000& val);

struct HttpRequest {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest::AddUserAgentHeader(const void* globalInfo) {
    bnet_BaseHttpRequest_AddHeader(this, NetString48(str_X_BNET_Agent), bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(globalInfo));
}
}   // namespace ns_bnet_HttpRequest_AddUserAgentHeader_ExternalAccountInfo

// @f4 0x1426c7380
namespace ns_bnet_HttpRequest_SetResponseInfo_ExternalAccountInfo {
struct FixedStr;
extern "C" void bnet_impl_detail_FixedString_Append_char_512_0_uint64(FixedStr* dst, const char* src, size_t len);

struct FixedStr {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr& o) {
        len = 0;
        buf[0] = 0;
        bnet_impl_detail_FixedString_Append_char_512_0_uint64(this, o.buf, o.len);
    }
};

struct ErrorBlock {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr msg;
    FixedStr detail;
};

struct ResultObj {
    uint8_t pad[0x30];
    ErrorBlock err;
};

struct ReqHandler {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj* result;

    void OnHttpError(HttpResp* resp);
};

extern "C" RawBody* bnet_HttpResponse_GetErrorMessage(HttpResp* resp, RawBody* out);
extern "C" void bnet_JsonSubString_CopyTo_512(RawBody* body, FixedStr* out);
extern "C" uint32_t bnet_HttpResponse_GetCode(HttpResp* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler::OnHttpError(HttpResp* resp) {
    RawBody rawBody;
    RawBody* bodyPtr = bnet_HttpResponse_GetErrorMessage(resp, &rawBody);
    FixedStr bodyStr;
    bodyStr.Clear();
    bnet_JsonSubString_CopyTo_512(bodyPtr, &bodyStr);

    ErrorBlock err;
    err.statusCode = resp->statusCode;
    err.errorCode = bnet_HttpResponse_GetCode(resp);
    err.msg.Assign(bodyStr);

    ResultObj* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    bnet_impl_detail_FixedString_Append_char_512_0_uint64(dm, err.msg.buf, mlen);

    FixedStr* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    bnet_impl_detail_FixedString_Append_char_512_0_uint64(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = bnet_HttpResponse_GetCode(resp);
    void* mapped = ((void* (*)(ReqHandler*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler*, void*))vt[6])(this, mapped);
}
}   // namespace ns_bnet_HttpRequest_SetResponseInfo_ExternalAccountInfo

// @f4 0x1426da1c0
namespace ns_bnet_HttpRequest_AddUserAgentHeader_SessionAuthResult {
extern "C" {
    extern const wchar_t str_X_BNET_Agent[];
    extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
    unsigned long long bnet_impl_StringUtil_CodePointLength_wchar_t(const wchar_t* s);
}
void bnet_impl_detail_FixedString_Append_wchar_t_48_uint64(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetStringBase {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase() : ptr(0), len(0) {}
    ~NetStringBase() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetString48 : NetStringBase {
    wchar_t buf[48];

    NetString48(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = bnet_impl_StringUtil_CodePointLength_wchar_t(s);
        bnet_impl_detail_FixedString_Append_wchar_t_48_uint64(this, s, l);
    }
    ~NetString48() {}
};

NetString2000 bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(const void* globalInfo);
void bnet_BaseHttpRequest_AddHeader(void* req, const NetString48& name, const NetString2000& val);

struct HttpRequest {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest::AddUserAgentHeader(const void* globalInfo) {
    bnet_BaseHttpRequest_AddHeader(this, NetString48(str_X_BNET_Agent), bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(globalInfo));
}
}   // namespace ns_bnet_HttpRequest_AddUserAgentHeader_SessionAuthResult

// @f4 0x1426da8a0
namespace ns_bnet_HttpRequest_SetResponseInfo_SessionAuthResult {
struct FixedStr;
extern "C" void bnet_impl_detail_FixedString_Append_char_512_0_uint64(FixedStr* dst, const char* src, size_t len);

struct FixedStr {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr& o) {
        len = 0;
        buf[0] = 0;
        bnet_impl_detail_FixedString_Append_char_512_0_uint64(this, o.buf, o.len);
    }
};

struct ErrorBlock {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr msg;
    FixedStr detail;
};

struct ResultObj {
    uint8_t pad[0xa48];
    ErrorBlock err;
};

struct ReqHandler {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj* result;

    void OnHttpError(HttpResp* resp);
};

extern "C" RawBody* bnet_HttpResponse_GetErrorMessage(HttpResp* resp, RawBody* out);
extern "C" void bnet_JsonSubString_CopyTo_512(RawBody* body, FixedStr* out);
extern "C" uint32_t bnet_HttpResponse_GetCode(HttpResp* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler::OnHttpError(HttpResp* resp) {
    RawBody rawBody;
    RawBody* bodyPtr = bnet_HttpResponse_GetErrorMessage(resp, &rawBody);
    FixedStr bodyStr;
    bodyStr.Clear();
    bnet_JsonSubString_CopyTo_512(bodyPtr, &bodyStr);

    ErrorBlock err;
    err.statusCode = resp->statusCode;
    err.errorCode = bnet_HttpResponse_GetCode(resp);
    err.msg.Assign(bodyStr);

    ResultObj* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    bnet_impl_detail_FixedString_Append_char_512_0_uint64(dm, err.msg.buf, mlen);

    FixedStr* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    bnet_impl_detail_FixedString_Append_char_512_0_uint64(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = bnet_HttpResponse_GetCode(resp);
    void* mapped = ((void* (*)(ReqHandler*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler*, void*))vt[6])(this, mapped);
}
}   // namespace ns_bnet_HttpRequest_SetResponseInfo_SessionAuthResult

// @f4 0x1426dc6f0
namespace ns_bnet_HttpRequest_AddUserAgentHeader_CdpAuthenticationResult {
extern "C" {
    extern const wchar_t str_X_BNET_Agent[];
    extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
    unsigned long long bnet_impl_StringUtil_CodePointLength_wchar_t(const wchar_t* s);
}
void bnet_impl_detail_FixedString_Append_wchar_t_48_uint64(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetStringBase {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase() : ptr(0), len(0) {}
    ~NetStringBase() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetString48 : NetStringBase {
    wchar_t buf[48];

    NetString48(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = bnet_impl_StringUtil_CodePointLength_wchar_t(s);
        bnet_impl_detail_FixedString_Append_wchar_t_48_uint64(this, s, l);
    }
    ~NetString48() {}
};

NetString2000 bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(const void* globalInfo);
void bnet_BaseHttpRequest_AddHeader(void* req, const NetString48& name, const NetString2000& val);

struct HttpRequest {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest::AddUserAgentHeader(const void* globalInfo) {
    bnet_BaseHttpRequest_AddHeader(this, NetString48(str_X_BNET_Agent), bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(globalInfo));
}
}   // namespace ns_bnet_HttpRequest_AddUserAgentHeader_CdpAuthenticationResult

// @f4 0x1426dcad0
namespace ns_bnet_HttpRequest_SetResponseInfo_CdpAuthenticationResult {
struct FixedStr;
extern "C" void bnet_impl_detail_FixedString_Append_char_512_0_uint64(FixedStr* dst, const char* src, size_t len);

struct FixedStr {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr& o) {
        len = 0;
        buf[0] = 0;
        bnet_impl_detail_FixedString_Append_char_512_0_uint64(this, o.buf, o.len);
    }
};

struct ErrorBlock {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr msg;
    FixedStr detail;
};

struct ResultObj {
    uint8_t pad[0x30];
    ErrorBlock err;
};

struct ReqHandler {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj* result;

    void OnHttpError(HttpResp* resp);
};

extern "C" RawBody* bnet_HttpResponse_GetErrorMessage(HttpResp* resp, RawBody* out);
extern "C" void bnet_JsonSubString_CopyTo_512(RawBody* body, FixedStr* out);
extern "C" uint32_t bnet_HttpResponse_GetCode(HttpResp* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler::OnHttpError(HttpResp* resp) {
    RawBody rawBody;
    RawBody* bodyPtr = bnet_HttpResponse_GetErrorMessage(resp, &rawBody);
    FixedStr bodyStr;
    bodyStr.Clear();
    bnet_JsonSubString_CopyTo_512(bodyPtr, &bodyStr);

    ErrorBlock err;
    err.statusCode = resp->statusCode;
    err.errorCode = bnet_HttpResponse_GetCode(resp);
    err.msg.Assign(bodyStr);

    ResultObj* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    bnet_impl_detail_FixedString_Append_char_512_0_uint64(dm, err.msg.buf, mlen);

    FixedStr* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    bnet_impl_detail_FixedString_Append_char_512_0_uint64(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = bnet_HttpResponse_GetCode(resp);
    void* mapped = ((void* (*)(ReqHandler*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler*, void*))vt[6])(this, mapped);
}
}   // namespace ns_bnet_HttpRequest_SetResponseInfo_CdpAuthenticationResult

// @f4 0x1426dd900
namespace ns_bnet_HttpRequest_AddUserAgentHeader_FixedString_40 {
extern "C" {
    extern const wchar_t str_X_BNET_Agent[];
    extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
    unsigned long long bnet_impl_StringUtil_CodePointLength_wchar_t(const wchar_t* s);
}
void bnet_impl_detail_FixedString_Append_wchar_t_48_uint64(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetStringBase {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase() : ptr(0), len(0) {}
    ~NetStringBase() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetString48 : NetStringBase {
    wchar_t buf[48];

    NetString48(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = bnet_impl_StringUtil_CodePointLength_wchar_t(s);
        bnet_impl_detail_FixedString_Append_wchar_t_48_uint64(this, s, l);
    }
    ~NetString48() {}
};

NetString2000 bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(const void* globalInfo);
void bnet_BaseHttpRequest_AddHeader(void* req, const NetString48& name, const NetString2000& val);

struct HttpRequest {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest::AddUserAgentHeader(const void* globalInfo) {
    bnet_BaseHttpRequest_AddHeader(this, NetString48(str_X_BNET_Agent), bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(globalInfo));
}
}   // namespace ns_bnet_HttpRequest_AddUserAgentHeader_FixedString_40

// @f4 0x1426ddc40
namespace ns_bnet_HttpRequest_SetResponseInfo_FixedString_40 {
struct FixedStr;
extern "C" void bnet_impl_detail_FixedString_Append_char_512_0_uint64(FixedStr* dst, const char* src, size_t len);

struct FixedStr {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr& o) {
        len = 0;
        buf[0] = 0;
        bnet_impl_detail_FixedString_Append_char_512_0_uint64(this, o.buf, o.len);
    }
};

struct ErrorBlock {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr msg;
    FixedStr detail;
};

struct ResultObj {
    uint8_t pad[0x68];
    ErrorBlock err;
};

struct ReqHandler {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj* result;

    void OnHttpError(HttpResp* resp);
};

extern "C" RawBody* bnet_HttpResponse_GetErrorMessage(HttpResp* resp, RawBody* out);
extern "C" void bnet_JsonSubString_CopyTo_512(RawBody* body, FixedStr* out);
extern "C" uint32_t bnet_HttpResponse_GetCode(HttpResp* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler::OnHttpError(HttpResp* resp) {
    RawBody rawBody;
    RawBody* bodyPtr = bnet_HttpResponse_GetErrorMessage(resp, &rawBody);
    FixedStr bodyStr;
    bodyStr.Clear();
    bnet_JsonSubString_CopyTo_512(bodyPtr, &bodyStr);

    ErrorBlock err;
    err.statusCode = resp->statusCode;
    err.errorCode = bnet_HttpResponse_GetCode(resp);
    err.msg.Assign(bodyStr);

    ResultObj* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    bnet_impl_detail_FixedString_Append_char_512_0_uint64(dm, err.msg.buf, mlen);

    FixedStr* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    bnet_impl_detail_FixedString_Append_char_512_0_uint64(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = bnet_HttpResponse_GetCode(resp);
    void* mapped = ((void* (*)(ReqHandler*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler*, void*))vt[6])(this, mapped);
}
}   // namespace ns_bnet_HttpRequest_SetResponseInfo_FixedString_40

// @f4 0x1426de020
namespace ns_bnet_HttpRequest_AddUserAgentHeader_BeamAuthResult {
extern "C" {
    extern const wchar_t str_X_BNET_Agent[];
    extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
    unsigned long long bnet_impl_StringUtil_CodePointLength_wchar_t(const wchar_t* s);
}
void bnet_impl_detail_FixedString_Append_wchar_t_48_uint64(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetStringBase {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase() : ptr(0), len(0) {}
    ~NetStringBase() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
        }
    }
};

struct NetString48 : NetStringBase {
    wchar_t buf[48];

    NetString48(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = bnet_impl_StringUtil_CodePointLength_wchar_t(s);
        bnet_impl_detail_FixedString_Append_wchar_t_48_uint64(this, s, l);
    }
    ~NetString48() {}
};

NetString2000 bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(const void* globalInfo);
void bnet_BaseHttpRequest_AddHeader(void* req, const NetString48& name, const NetString2000& val);

struct HttpRequest {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest::AddUserAgentHeader(const void* globalInfo) {
    bnet_BaseHttpRequest_AddHeader(this, NetString48(str_X_BNET_Agent), bnet_MakeUserAgentValue_bnet_NetString_4048_1_1(globalInfo));
}
}   // namespace ns_bnet_HttpRequest_AddUserAgentHeader_BeamAuthResult

// @f4 0x1426de500
namespace ns_bnet_HttpRequest_SetResponseInfo_BeamAuthResult {
struct FixedStr;
extern "C" void bnet_impl_detail_FixedString_Append_char_512_0_uint64(FixedStr* dst, const char* src, size_t len);

struct FixedStr {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr& o) {
        len = 0;
        buf[0] = 0;
        bnet_impl_detail_FixedString_Append_char_512_0_uint64(this, o.buf, o.len);
    }
};

struct ErrorBlock {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr msg;
    FixedStr detail;
};

struct ResultObj {
    uint8_t pad[0x30];
    ErrorBlock err;
};

struct ReqHandler {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj* result;

    void OnHttpError(HttpResp* resp);
};

extern "C" RawBody* bnet_HttpResponse_GetErrorMessage(HttpResp* resp, RawBody* out);
extern "C" void bnet_JsonSubString_CopyTo_512(RawBody* body, FixedStr* out);
extern "C" uint32_t bnet_HttpResponse_GetCode(HttpResp* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler::OnHttpError(HttpResp* resp) {
    RawBody rawBody;
    RawBody* bodyPtr = bnet_HttpResponse_GetErrorMessage(resp, &rawBody);
    FixedStr bodyStr;
    bodyStr.Clear();
    bnet_JsonSubString_CopyTo_512(bodyPtr, &bodyStr);

    ErrorBlock err;
    err.statusCode = resp->statusCode;
    err.errorCode = bnet_HttpResponse_GetCode(resp);
    err.msg.Assign(bodyStr);

    ResultObj* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    bnet_impl_detail_FixedString_Append_char_512_0_uint64(dm, err.msg.buf, mlen);

    FixedStr* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    bnet_impl_detail_FixedString_Append_char_512_0_uint64(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = bnet_HttpResponse_GetCode(resp);
    void* mapped = ((void* (*)(ReqHandler*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler*, void*))vt[6])(this, mapped);
}
}   // namespace ns_bnet_HttpRequest_SetResponseInfo_BeamAuthResult
