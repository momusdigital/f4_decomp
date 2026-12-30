// Functions of bnet/BaseHttpRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <string.h>
#include <algorithm>
#include <new>
#include <cstdint>
#include <xmemory>
#include <memory>
#include <vector>
#include <stdexcept>
#include <thr/xtimec.h>
#include <random>
#include <stdlib.h>
#include <windows.h>
#include <stdio.h>

// @f4 0x14260c030
namespace ns_bnet_BaseHttpRequest_dtor {
typedef void (*Deallocator)(void*);
extern Deallocator bnet_impl_detail_ToValue_ctor_helper_address;

void bnet_HttpConnection_Close(void*);
void bnet_impl_FixedVector_dtor_NetString(void*);
void bnet_HttpConnection_dtor(void*);

struct Buffer
{
    void* begin;
    void* end;
    void* capacity;

    ~Buffer()
    {
        if (begin != nullptr)
        {
            bnet_impl_detail_ToValue_ctor_helper_address(begin);
            begin = nullptr;
            end = nullptr;
            capacity = nullptr;
        }
    }
};

struct OptionalNumber
{
    unsigned value;
    bool flag;

    ~OptionalNumber()
    {
        if (flag)
            flag = false;
    }
};

struct OptionalText
{
    void* begin;
    void* end;
    void* capacity;
    char pad[0xa0 - 0x18];
    bool flag;
    char padA1[0xb0 - 0xa1];

    ~OptionalText()
    {
        if (flag)
        {
            reinterpret_cast<Buffer*>(this)->~Buffer();
            flag = false;
        }
    }
};

struct Connection
{
    char storage[0x28];

    ~Connection()
    {
        bnet_HttpConnection_dtor(this);
    }
};

struct Text
{
    Buffer data;
    char pad18[0x1160 - 0x1b8];
};

struct TailBuffer
{
    Buffer data;
    void* reserved;
    char pad20[0x1198 - 0x1180];

    ~TailBuffer()
    {
        if (data.begin != data.end)
            data.end = data.begin;
        reserved = nullptr;
    }
};

struct Headers
{
    char storage[0x40];

    ~Headers()
    {
        bnet_impl_FixedVector_dtor_NetString(this);
    }
};

struct HttpRequestLayout
{
    virtual ~HttpRequestLayout();

    OptionalNumber number08;
    OptionalText text10;
    OptionalText textC0;
    char pad170[0x178 - 0x170];
    Connection connection;
    Text text1A0;
    TailBuffer tail;
    Headers storage;
};

// src: PDB 1.10.155 bnet::BaseHttpRequest::~BaseHttpRequest
HttpRequestLayout::~HttpRequestLayout()
{
    bnet_HttpConnection_Close(&connection);
}
}   // namespace ns_bnet_BaseHttpRequest_dtor

// @f4 0x14260c9a0
struct SmallVec {
    uint64_t* first;
    uint64_t* last;
    uint64_t* end;
    uint64_t count;
    uint64_t inlineSlots[3];
};

void bnet_impl_FixedVector_CopyStaticToDynamic_wchar_t(SmallVec* v, uint64_t n);
void std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(SmallVec* v, uint64_t* value);

struct Owner {
    char pad[0x1160];
    SmallVec vec;
    void bnet_BaseHttpRequest_AddSupportedMedia(uint64_t value);
};

void Owner::bnet_BaseHttpRequest_AddSupportedMedia(uint64_t value) {
    SmallVec* v = &vec;
    if (v->first == v->last) {
        uint64_t n = v->count + 1;
        if (n > 3) {
            bnet_impl_FixedVector_CopyStaticToDynamic_wchar_t(v, n);
        } else {
            uint64_t* slot = &v->inlineSlots[n - 1];
            if (slot)
                *slot = value;
            ++v->count;
            return;
        }
    }
    std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(v, &value);
    v->count = v->last - v->first;
}

// @f4 0x14260e840
struct StringState
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    int64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint16_t* volatile data;
    uint64_t unk1a8;
    uint16_t* volatile end;
    uint64_t unk1b8;
    uint16_t inlineBuffer;
    StringState& operator=(const StringState& rhs_) { unk00 = rhs_.unk00; unk08 = rhs_.unk08; unk10 = rhs_.unk10; unk18 = rhs_.unk18; unk20 = rhs_.unk20; unk28 = rhs_.unk28; unk30 = rhs_.unk30; unk38 = rhs_.unk38; unk40 = rhs_.unk40; unk48 = rhs_.unk48; unk50 = rhs_.unk50; unk58 = rhs_.unk58; unk60 = rhs_.unk60; unk68 = rhs_.unk68; unk70 = rhs_.unk70; unk78 = rhs_.unk78; unk80 = rhs_.unk80; unk88 = rhs_.unk88; unk90 = rhs_.unk90; unk98 = rhs_.unk98; unka0 = rhs_.unka0; unka8 = rhs_.unka8; unkb0 = rhs_.unkb0; unkb8 = rhs_.unkb8; unkc0 = rhs_.unkc0; unkc8 = rhs_.unkc8; unkd0 = rhs_.unkd0; unkd8 = rhs_.unkd8; unke0 = rhs_.unke0; unke8 = rhs_.unke8; unkf0 = rhs_.unkf0; unkf8 = rhs_.unkf8; unk100 = rhs_.unk100; unk108 = rhs_.unk108; unk110 = rhs_.unk110; unk118 = rhs_.unk118; unk120 = rhs_.unk120; unk128 = rhs_.unk128; unk130 = rhs_.unk130; unk138 = rhs_.unk138; unk140 = rhs_.unk140; unk148 = rhs_.unk148; unk150 = rhs_.unk150; unk158 = rhs_.unk158; unk160 = rhs_.unk160; unk168 = rhs_.unk168; unk170 = rhs_.unk170; unk178 = rhs_.unk178; unk180 = rhs_.unk180; unk188 = rhs_.unk188; unk190 = rhs_.unk190; unk198 = rhs_.unk198; data = rhs_.data; unk1a8 = rhs_.unk1a8; end = rhs_.end; unk1b8 = rhs_.unk1b8; inlineBuffer = rhs_.inlineBuffer; return *this; }
};

uint16_t* bnet_BaseHttpRequest_GetEndpoint(StringState* self)
{
    uint16_t* data = self->data;
    int64_t size = self->end - data;
    return size ? data : &self->inlineBuffer;
}

// @f4 0x14260e970
namespace ns_bnet_BaseHttpRequest_GetSetupError {
namespace bnet {
class BaseHttpRequest;

int bnet_BaseHttpRequest_GetSetupError(const BaseHttpRequest*)
{
    return 0;
}
}
}   // namespace ns_bnet_BaseHttpRequest_GetSetupError

// @f4 0x14260f3b0
namespace ns_bnet_BaseHttpRequest_SetSetupError {
namespace bnet {
class BaseHttpRequest;

void bnet_BaseHttpRequest_SetSetupError(BaseHttpRequest*)
{
}
}
}   // namespace ns_bnet_BaseHttpRequest_SetSetupError

// @f4 0x14267e080
namespace ns_bnet_BaseHttpRequest_ctor_ushort {
extern "C" {
    extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* ptr) throw();
    void bnet_impl_detail_FixedString_Append_char_128(void* dst, const char* src) throw(...);
    void bnet_GlobalInfo_GetNetworkPlatformInfo(void* ctx);
    uint8_t* bnet_HttpConnection_ctor_2(void* p) throw(...);
    size_t bnet_impl_StringUtil_CodePointLength_char(const char* s);
    void bnet_impl_FixedWString_2000_1_1_bnet_impl_StdAllocator_wchar_t_Set_uint64(void* dst, const char* s, size_t lenWithNull) throw(...);
    void bnet_BaseHttpRequest_CheckForFailureOrDelay(void* self) throw(...);
}

struct BaseSub8 {
    uint32_t f0;
    uint8_t f4;
    uint8_t pad5[3];

    BaseSub8(uint8_t b) : f4(b) {}
    ~BaseSub8() throw() {
        if (f4) {
            f4 = 0;
        }
    }
};

struct FixedStr128Base {
    void* ptr;
    void* cur;
    void* cap;
    uint64_t len;
    char buf[0x80];

    FixedStr128Base() {
        for (int i = 0; i < 0x20; ++i) {
            reinterpret_cast<uint8_t*>(this)[i] = 0;
        }
    }
    ~FixedStr128Base() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
            ptr = 0;
            cur = 0;
            cap = 0;
        }
    }
};

struct FixedStr128 {
    FixedStr128Base base;
    FixedStr128(const char* s) : base() {
        base.buf[0] = 0;
        base.cur = base.ptr;
        bnet_impl_detail_FixedString_Append_char_128(this, s);
    }
    ~FixedStr128() {}
};

template <typename T>
struct Optional {
    uint8_t storage[sizeof(T)];
    uint8_t active;
    uint8_t pad[7];

    Optional() : active(0) {}
    template <typename Arg>
    Optional(const Arg& a) {
        active = 1;
        void* p = storage;
        ::new (p) T(a);
    }
    ~Optional() {
        if (active) {
            reinterpret_cast<T*>(storage)->~T();
            active = 0;
        }
    }
};

struct Sub178 {
    void* f0;
    void* f8;
    uint8_t f10;
    uint8_t pad11[7];

    Sub178(void* alloc) {
        bnet_HttpConnection_ctor_2(this);
    }
    ~Sub178() {
        if (f8) {
            bnet_impl_detail_ToValue_ctor_helper(f8);
            f8 = 0;
        }
        if (f0) {
            bnet_impl_detail_ToValue_ctor_helper(f0);
            f0 = 0;
        }
    }
};

struct FixedWStrBase {
    void* ptr;
    void* cur;
    void* cap;
    uint64_t len;
    uint16_t buf[0x7d0];

    FixedWStrBase() {
        for (int i = 0; i < 0x20; ++i) {
            reinterpret_cast<uint8_t*>(this)[i] = 0;
        }
    }
    ~FixedWStrBase() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
            ptr = 0;
            cur = 0;
            cap = 0;
        }
    }
};

struct FixedWStr : public FixedWStrBase {
    FixedWStr(const char* s) : FixedWStrBase() {
        buf[0] = 0;
        cur = ptr;
        bnet_impl_FixedWString_2000_1_1_bnet_impl_StdAllocator_wchar_t_Set_uint64(this, s, bnet_impl_StringUtil_CodePointLength_char(s) + 1);
    }
    ~FixedWStr() {}
};

struct FixedVec1160 {
    void* ptr;
    void* cur;
    void* cap;
    uint64_t len;
    uint8_t buf[0x18];

    FixedVec1160() : ptr(0), cur(0), cap(0), len(0) {}
    ~FixedVec1160() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
            ptr = 0;
            cur = 0;
            cap = 0;
        }
    }
};

struct FixedVec1198 {
    void* ptr;
    void* cur;
    void* cap;
    uint64_t len;
    uint8_t buf[0x20400];

    FixedVec1198() : ptr(0), cur(0), cap(0), len(0) {}
    ~FixedVec1198() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
            ptr = 0;
            cur = 0;
            cap = 0;
        }
    }
};

namespace bnet {
struct BaseHttpRequest {
    virtual void v0() {}

    BaseSub8 m8;
    Optional<FixedStr128> m10;
    uint16_t mB8;
    uint8_t padBA[6];
    Optional<FixedStr128> mC0;
    void* m168;
    uint8_t pad170[8];
    Sub178 m178;
    uint64_t m190;
    uint32_t m198;
    uint32_t pad19C;
    FixedWStr m1A0;
    FixedVec1160 m1160;
    FixedVec1198 m1198;
    uint8_t m215B8;
    uint8_t pad215B9[7];
    void* m215C0;
    uint16_t m215C8;
    uint8_t pad215CA[6];
    uint64_t m215D0;

    BaseHttpRequest(void* ctx, const char* host, uint16_t port, const char* path, uint32_t flags, bool b);
};
}

// Initializes a BaseHttpRequest with an explicit host, port, path, flags, and completion flag.
// src: PC_PDB_2019 0x14267e080
bnet::BaseHttpRequest::BaseHttpRequest(
    void* ctx, const char* host, uint16_t port, const char* path, uint32_t flags, bool b)
    : m8(0),
      m10(host),
      mB8(port),
      mC0(),
      m168(0),
      m178((bnet_GlobalInfo_GetNetworkPlatformInfo(ctx), (void*)0)),
      m190(0),
      m198(flags),
      m1A0(path),
      m1160(),
      m1198(),
      m215B8(b),
      m215C0(ctx),
      m215C8(0),
      m215D0(0)
{
    bnet_BaseHttpRequest_CheckForFailureOrDelay(this);
}
}   // namespace ns_bnet_BaseHttpRequest_ctor_ushort

// @f4 0x14267e1f0
namespace ns_bnet_BaseHttpRequest_ctor_FixedVector {
extern "C" {
    extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* ptr) throw();
    void* bnet_GlobalInfo_GetConnectionProvider(void* ctx);
    void bnet_GlobalInfo_GetNetworkPlatformInfo(void* ctx);
    uint8_t* bnet_HttpConnection_ctor_2(void* p) throw(...);
    void bnet_BaseHttpRequest_FullEndpointPath(void* dst, void* p, uint32_t a, const char* s) throw(...);
    void bnet_impl_FixedVector_operator_assign_wchar_t(void* dst, const void* arg) throw(...);
    void bnet_BaseHttpRequest_CheckForFailureOrDelay(void* self) throw(...);
}

struct BaseSub8 {
    uint32_t f0;
    uint8_t f4;
    uint8_t pad5[3];

    BaseSub8(uint32_t a, uint8_t b) : f4(b) { f0 = a; }
    ~BaseSub8() throw() {
        if (f4) {
            f4 = 0;
        }
    }
};

struct OptFixedStr128 {
    uint8_t storage[0xa0];
    uint8_t active;
    uint8_t padA1[7];

    OptFixedStr128() : active(0) {}
    ~OptFixedStr128() {
        if (active) {
            if (*storage) {
                bnet_impl_detail_ToValue_ctor_helper(*reinterpret_cast<void**>(storage));
                *storage = 0;
                storage[1] = 0;
                storage[2] = 0;
            }
            active = 0;
        }
    }
};

struct Sub178 {
    void* f0;
    void* f8;
    uint8_t f10;
    uint8_t pad11[7];

    Sub178(void* alloc) {
        bnet_HttpConnection_ctor_2(this);
    }
    ~Sub178() {
        if (f8) {
            bnet_impl_detail_ToValue_ctor_helper(f8);
            f8 = 0;
        }
        if (f0) {
            bnet_impl_detail_ToValue_ctor_helper(f0);
            f0 = 0;
        }
    }
};

struct FixedWStr {
    void* ptr;
    void* cur;
    void* cap;
    uint64_t len;
    uint16_t buf[0x7d0];

    FixedWStr(int) {}
    ~FixedWStr() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
            ptr = 0;
            cur = 0;
            cap = 0;
        }
    }
};

struct FixedVec1160Base {
    void* ptr;
    void* cur;
    void* cap;
    uint64_t len;
    uint8_t buf[0x18];

    FixedVec1160Base() : ptr(0), cur(0), cap(0), len(0) {}
    ~FixedVec1160Base() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
            ptr = 0;
            cur = 0;
            cap = 0;
        }
    }
};

struct FixedVec1160 : public FixedVec1160Base {
    FixedVec1160(const void* arg) : FixedVec1160Base() {
        bnet_impl_FixedVector_operator_assign_wchar_t(this, arg);
    }
    ~FixedVec1160() {}
};

struct FixedVec1198 {
    void* ptr;
    void* cur;
    void* cap;
    uint64_t len;
    uint8_t buf[0x20400];

    FixedVec1198() : ptr(0), cur(0), cap(0), len(0) {}
    ~FixedVec1198() {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper(ptr);
            ptr = 0;
            cur = 0;
            cap = 0;
        }
    }
};

namespace bnet {
struct BaseHttpRequest {
    virtual void v0() {}

    BaseSub8 m8;
    OptFixedStr128 m10;
    uint16_t mB8;
    uint8_t padBA[6];
    OptFixedStr128 mC0;
    void* m168;
    uint8_t pad170[8];
    Sub178 m178;
    uint64_t m190;
    uint32_t m198;
    uint32_t pad19C;
    FixedWStr m1A0;
    FixedVec1160 m1160;
    FixedVec1198 m1198;
    uint8_t m215B8;
    uint8_t pad215B9[7];
    void* m215C0;
    uint16_t m215C8;
    uint8_t pad215CA[6];
    uint64_t m215D0;

    BaseHttpRequest(void* ctx, uint32_t method, const char* path, uint32_t flags, const void* headers, bool b);
};
}

// Initializes a BaseHttpRequest from a context, method, path, flags, header list, and completion flag.
// src: PC_PDB_2019 0x14267e1f0
bnet::BaseHttpRequest::BaseHttpRequest(
    void* ctx, uint32_t method, const char* path, uint32_t flags, const void* headers, bool b)
    : m8(method, 1),
      m10(),
      mB8(0),
      mC0(),
      m168(bnet_GlobalInfo_GetConnectionProvider(ctx)),
      m178((bnet_GlobalInfo_GetNetworkPlatformInfo(ctx), (void*)0)),
      m190(0),
      m198(flags),
      m1A0((bnet_BaseHttpRequest_FullEndpointPath(&m1A0, bnet_GlobalInfo_GetConnectionProvider(ctx), method, path), 0)),
      m1160(headers),
      m1198(),
      m215B8(b),
      m215C0(ctx),
      m215C8(0),
      m215D0(0)
{
    bnet_BaseHttpRequest_CheckForFailureOrDelay(this);
}
}   // namespace ns_bnet_BaseHttpRequest_ctor_FixedVector

// @f4 0x14267e320
namespace ns_bnet_BaseHttpRequest_ctor_BNetServer {
unsigned char* InitializeFields0And8And10(unsigned char* pFields);

namespace bnet
{
    class Context;  // owner passed to every request (type name is a guess)

    // Field names are inferred from construction, append and destruction.
    template<class T, size_t N> struct FixedString
    {
        T* first;
        T* last;
        T* limit;
        size_t length;
        T local[N];  // Inline characters used until the string grows.

        ~FixedString();
    };

    template<class T, size_t N> struct FixedVector
    {
        T* first;
        T* last;
        T* limit;
        size_t length;
        T local[N];  // Inline elements used until the container grows.

        FixedVector() : first(0), last(0), limit(0), length(0) {}
        ~FixedVector();
    };

    template<class T> struct OptionalValue
    {
        T value;
        bool present;

        OptionalValue() : present(false) {}
        ~OptionalValue();
        OptionalValue(const T& kValue)
        {
            present = true;
            value = kValue;
        }
    };

    struct HttpHeader
    {
        FixedString<wchar_t, 48> name;
        FixedString<wchar_t, 4048> value;
    };

    // Open handles of the request; zeroed by its own out-of-line constructor.
    struct HttpConnection
    {
        void* session;
        void* connection;
        bool secure;

        HttpConnection() { InitializeFields0And8And10(reinterpret_cast<unsigned char*>(this)); }
        ~HttpConnection();
    };

    // Provider of the HTTP connection; the request notifies it when it is created.
    struct ProviderRef
    {
        void* pProvider;
        uint64_t uiUnknown08;  // meaning unknown

        ProviderRef(Context* pContext);
    };

    struct HttpStringBuffer
    {
        char* first;
        char* last;
        char* limit;
        size_t length;
        char local[128];  // Inline characters used until the string grows (real fixed buffer).
    };

    class BaseHttpRequest
    {
    public:
        BaseHttpRequest(Context* pContext, unsigned uiService, const char* pPath, unsigned uiUnknown, bool bUnknown);
        virtual ~BaseHttpRequest();

        OptionalValue<unsigned> service;
        OptionalValue<HttpStringBuffer> host;
        uint16_t port;
        OptionalValue<HttpStringBuffer> uiUnknownC0;  // meaning unknown
        ProviderRef kProvider;
        HttpConnection kConnection;
        uint64_t connectionResult;
        unsigned uiUnknown198;  // meaning unknown
        FixedString<wchar_t, 2000> url;
        FixedVector<const wchar_t*, 3> acceptedTypes;
        FixedVector<HttpHeader, 16> headers;
        bool uiUnknown215B8;  // meaning unknown
        Context* context;
        bool uiUnknown215C8;  // meaning unknown
        bool uiUnknown215C9;  // meaning unknown
        int64_t deadline;
    };
}

void* bnet_GlobalInfo_GetConnectionProvider(bnet::Context* pContext);
void bnet_GlobalInfo_GetNetworkPlatformInfo(bnet::Context* pContext);
bnet::FixedString<wchar_t, 2000> bnet_BaseHttpRequest_FullEndpointPath(void* pProvider, unsigned uiService, const char* pPath);
void bnet_BaseHttpRequest_CheckForFailureOrDelay(bnet::BaseHttpRequest* pRequest);

inline bnet::ProviderRef::ProviderRef(Context* pContext) :
    pProvider(bnet_GlobalInfo_GetConnectionProvider(pContext))
{
    bnet_GlobalInfo_GetNetworkPlatformInfo(pContext);
}

// src: RTTI bnet::BaseHttpRequest (vtable ??_7BaseHttpRequest@bnet@@6B@ stored here)
bnet::BaseHttpRequest::BaseHttpRequest(Context* pContext, unsigned uiService, const char* pPath, unsigned uiUnknown, bool bUnknown) :
    service(uiService),
    port(0),
    kProvider(pContext),
    connectionResult(0),
    uiUnknown198(uiUnknown),
    url(bnet_BaseHttpRequest_FullEndpointPath(bnet_GlobalInfo_GetConnectionProvider(pContext), uiService, pPath)),
    uiUnknown215B8(bUnknown),
    context(pContext),
    uiUnknown215C8(false),
    uiUnknown215C9(false),
    deadline(0)
{
    bnet_BaseHttpRequest_CheckForFailureOrDelay(this);
}
}   // namespace ns_bnet_BaseHttpRequest_ctor_BNetServer

// @f4 0x14267e710
namespace ns_bnet_BaseHttpRequest_AddApplicationId {
extern "C" void* bnet_GlobalInfo_GetProduct(void* self);
extern "C" void bnet_BaseHttpRequest_AddHeader_wchar_t_char_2(void* self, void* a, void* b);
extern "C" float bnet_APPLICATION_ID_HEADER;

struct Cls {
    uint8_t unk00[0x215c0];
    void* ptr215c0;
};

extern "C" void bnet_BaseHttpRequest_AddApplicationId(Cls* self)
{
    void* p = bnet_GlobalInfo_GetProduct(self->ptr215c0);
    if (*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 0x1f0) != nullptr) {
        void* q = bnet_GlobalInfo_GetProduct(self->ptr215c0);
        void* arg = reinterpret_cast<uint8_t*>(q) + 0x1f8;
        bnet_BaseHttpRequest_AddHeader_wchar_t_char_2(self, &bnet_APPLICATION_ID_HEADER, &arg);
    }
}
}   // namespace ns_bnet_BaseHttpRequest_AddApplicationId

// @f4 0x14267e760
namespace ns_bnet_BaseHttpRequest_AddBEAMKey {
struct ResourceQueue;
struct ResourceEntries;
struct ResourceCommand;

struct ResourceLoader
{
    ResourceQueue* Queue() const
    {
        const size_t queueOffset = 0x215c0;
        const char* storage = reinterpret_cast<const char*>(this);
        return *reinterpret_cast<ResourceQueue* const*>(storage + queueOffset);
    }

    void bnet_BaseHttpRequest_AddBEAMKey();
};

extern const ResourceCommand bnet_BEAM_KEY_HEADER;

bool bnet_GlobalInfo_HasBeamKey(ResourceQueue* queue);
ResourceEntries* bnet_GlobalInfo_GetBeamKey(ResourceQueue* queue);
void bnet_BaseHttpRequest_AddHeader_wchar_t_char_2(ResourceLoader* loader, const ResourceCommand& command, ResourceEntries* const& entries);

void ResourceLoader::bnet_BaseHttpRequest_AddBEAMKey()
{
    if (bnet_GlobalInfo_HasBeamKey(Queue()))
    {
        ResourceEntries* entries = bnet_GlobalInfo_GetBeamKey(Queue());
        bnet_BaseHttpRequest_AddHeader_wchar_t_char_2(this, bnet_BEAM_KEY_HEADER, entries);
    }
}
}   // namespace ns_bnet_BaseHttpRequest_AddBEAMKey

// @f4 0x14267e7b0
namespace ns_bnet_BaseHttpRequest_AddBEAMPlatform {
extern "C" int bnet_GetCurrentPlatform(void* self);
extern "C" void* bnet_PlatformEnumToString(int id);
extern "C" void bnet_BaseHttpRequest_AddHeader_wchar_t_char(void* self, void* key, void** value);
extern "C" char bnet_PLATFORM_HEADER;

extern "C" void bnet_BaseHttpRequest_AddBEAMPlatform(void* self)
{
    int id = bnet_GetCurrentPlatform(self);
    void* name;
    if (id == 3) {
        name = const_cast<char*>("Windows");
    } else if (id == 5) {
        name = const_cast<char*>("Linux");
    } else {
        name = bnet_PlatformEnumToString(id);
    }
    void* value = name;
    bnet_BaseHttpRequest_AddHeader_wchar_t_char(self, &bnet_PLATFORM_HEADER, &value);
}
}   // namespace ns_bnet_BaseHttpRequest_AddBEAMPlatform

// @f4 0x14267e800
namespace ns_bnet_BaseHttpRequest_AddBNETKey {
struct ResourceQueue;
struct ResourceEntries;
struct ResourceCommand;

struct ResourceLoader
{
    ResourceQueue* Queue() const
    {
        const size_t queueOffset = 0x215c0;
        const char* storage = reinterpret_cast<const char*>(this);
        return *reinterpret_cast<ResourceQueue* const*>(storage + queueOffset);
    }

    void bnet_BaseHttpRequest_AddBNETKey();
};

extern const ResourceCommand bnet_BNET_KEY_HEADER;

bool bnet_GlobalInfo_HasBNETKey(ResourceQueue* queue);
ResourceEntries* bnet_GlobalInfo_GetBNETKey(ResourceQueue* queue);
void bnet_BaseHttpRequest_AddHeader_wchar_t_char_2(ResourceLoader* loader, const ResourceCommand& command, ResourceEntries* const& entries);

void ResourceLoader::bnet_BaseHttpRequest_AddBNETKey()
{
    if (bnet_GlobalInfo_HasBNETKey(Queue()))
    {
        ResourceEntries* entries = bnet_GlobalInfo_GetBNETKey(Queue());
        bnet_BaseHttpRequest_AddHeader_wchar_t_char_2(this, bnet_BNET_KEY_HEADER, entries);
    }
}
}   // namespace ns_bnet_BaseHttpRequest_AddBNETKey

// @f4 0x14267e850
namespace ns_bnet_BaseHttpRequest_AddBNETorBEAMKey {
// Callee declarations by address (provenance: pack callee list).
extern "C" {
bool bnet_GlobalInfo_HasBNETKey(void* obj);
uint64_t bnet_GlobalInfo_GetBNETKey(void* obj);
bool bnet_GlobalInfo_HasBeamKey(void* obj);
uint64_t bnet_GlobalInfo_GetBeamKey(void* obj);
void bnet_BaseHttpRequest_AddHeader_wchar_t_char_2(void* self, const void* data, void* value);
}

extern char bnet_BNET_KEY_HEADER;
extern char bnet_BEAM_KEY_HEADER;

struct Inner;

struct Outer {
    char pad[0x215c0];
    Inner* ptr;
};

// bnet_BaseHttpRequest_AddBNETorBEAMKey: reports two state changes on the object at offset 0x215c0.
void bnet_BaseHttpRequest_AddBNETorBEAMKey(Outer* self)
{
    if (bnet_GlobalInfo_HasBNETKey(self->ptr))
    {
        uint64_t value = bnet_GlobalInfo_GetBNETKey(self->ptr);
        bnet_BaseHttpRequest_AddHeader_wchar_t_char_2(self, &bnet_BNET_KEY_HEADER, &value);
    }
    if (bnet_GlobalInfo_HasBeamKey(self->ptr))
    {
        uint64_t value = bnet_GlobalInfo_GetBeamKey(self->ptr);
        bnet_BaseHttpRequest_AddHeader_wchar_t_char_2(self, &bnet_BEAM_KEY_HEADER, &value);
    }
}
}   // namespace ns_bnet_BaseHttpRequest_AddBNETorBEAMKey

// @f4 0x14267e8d0
void bnet_BaseHttpRequest_AddHeader_wchar_t_char(void* object, const char* format, void** destination);

extern char bnet_CONTENT_TYPE_HEADER[];

void bnet_BaseHttpRequest_AddContentType(void* object, void* destination)
{
    bnet_BaseHttpRequest_AddHeader_wchar_t_char(object, bnet_CONTENT_TYPE_HEADER, &destination);
}

// @f4 0x14267e8f0
extern "C" void* bnet_GlobalInfo_GetFingerprint(void* self);
extern "C" void bnet_BaseHttpRequest_AddHeader_wchar_t_wchar_t(void* self, void* a, void* b);
extern "C" float bnet_FINGERPRINT_HEADER;

extern "C" void bnet_BaseHttpRequest_AddFingerprint(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    void* r = bnet_GlobalInfo_GetFingerprint(*reinterpret_cast<void**>(p + 0x215C0));
    uint64_t local = reinterpret_cast<uint64_t>(r);
    bnet_BaseHttpRequest_AddHeader_wchar_t_wchar_t(self, &bnet_FINGERPRINT_HEADER, &local);
}

// @f4 0x14267e930
void bnet_BaseHttpRequest_AddHeader_wchar_t_char(void* object, const char* format, void** destination);

extern char bnet_FIRST_PARTY_TOKEN_HEADER[];

void bnet_BaseHttpRequest_AddFirstPartyToken(void* object, void* destination)
{
    bnet_BaseHttpRequest_AddHeader_wchar_t_char(object, bnet_FIRST_PARTY_TOKEN_HEADER, &destination);
}

// @f4 0x14267e950
namespace ns_bnet_BaseHttpRequest_AddLanguage {
extern "C" uint32_t bnet_GlobalInfo_GetLanguage(void* self);
extern "C" uint64_t bnet_LanguageEnumToString(uint32_t value);
extern "C" void bnet_BaseHttpRequest_AddHeader_wchar_t_char_2(void* self, float* value, uint64_t* out);
extern "C" float bnet_LANGUAGE_HEADER;

extern "C" void bnet_BaseHttpRequest_AddLanguage(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    uint32_t r = bnet_GlobalInfo_GetLanguage(*reinterpret_cast<void**>(p + 0x215C0));
    uint64_t v = bnet_LanguageEnumToString(r);
    uint64_t out = v;
    bnet_BaseHttpRequest_AddHeader_wchar_t_char_2(self, &bnet_LANGUAGE_HEADER, &out);
}
}   // namespace ns_bnet_BaseHttpRequest_AddLanguage

// @f4 0x14267e990
void bnet_BaseHttpRequest_AddHeader_wchar_t_char(void* object, const char* format, void** destination);

extern char bnet_PLATFORM_HEADER[];

void bnet_BaseHttpRequest_AddPlatform_char(void* object, void* destination)
{
    bnet_BaseHttpRequest_AddHeader_wchar_t_char(object, bnet_PLATFORM_HEADER, &destination);
}

// @f4 0x14267e9b0
namespace ns_bnet_BaseHttpRequest_AddPlatform {
extern "C" uint32_t bnet_GetCurrentPlatform(void* self);
extern "C" void* bnet_PlatformEnumToString(uint32_t id);
extern "C" void bnet_BaseHttpRequest_AddHeader_wchar_t_char_2(void* self, void* a, void** b);
extern "C" float bnet_PLATFORM_HEADER;

extern "C" void bnet_BaseHttpRequest_AddPlatform(void* self)
{
    uint32_t id = bnet_GetCurrentPlatform(self);
    void* p = bnet_PlatformEnumToString(id);
    void* local = p;
    bnet_BaseHttpRequest_AddHeader_wchar_t_char_2(self, &bnet_PLATFORM_HEADER, &local);
}
}   // namespace ns_bnet_BaseHttpRequest_AddPlatform

// @f4 0x14267e9f0
namespace ns_bnet_BaseHttpRequest_AddServerToken {
extern "C" void* bnet_GlobalInfo_GetServerToken(void* self);
extern "C" void bnet_BaseHttpRequest_AddHeader_wchar_t_char(void* self, void* name, void** value);
extern "C" float bnet_AUTHORIZATION_HEADER;

struct Cls {
    uint8_t unk00[0x215c0];
    void* ptr215c0;
};

extern "C" void bnet_BaseHttpRequest_AddServerToken(Cls* self)
{
    void* result = bnet_GlobalInfo_GetServerToken(self->ptr215c0);
    if (result != nullptr && *static_cast<uint8_t*>(result) != 0) {
        bnet_BaseHttpRequest_AddHeader_wchar_t_char(self, &bnet_AUTHORIZATION_HEADER, &result);
    }
}
}   // namespace ns_bnet_BaseHttpRequest_AddServerToken

// @f4 0x14267eae0
namespace ns_bnet_BaseHttpRequest_AddStandardPlatform {
struct Platform
{
    void bnet_BaseHttpRequest_AddStandardPlatform();
};

int bnet_GetCurrentPlatform(Platform* self);
void bnet_BaseHttpRequest_AddHeader_wchar_t_char_2(Platform* self, void* key, const char** name);
extern char bnet_PLATFORM_HEADER;

void Platform::bnet_BaseHttpRequest_AddStandardPlatform()
{
    const char* name;
    switch (bnet_GetCurrentPlatform(this))
    {
    case 0:
        name = "GOOGLEPLAY";
        break;
    case 1:
        name = "XBOXLIVE";
        break;
    case 2:
        name = "PLAYSTATIONNETWORK";
        break;
    case 4:
        name = "APPLEGAMECENTER";
        break;
    case 7:
        name = "NINTENDONETWORK";
        break;
    default:
        name = "BNET";
        break;
    }
    bnet_BaseHttpRequest_AddHeader_wchar_t_char_2(this, &bnet_PLATFORM_HEADER, &name);
}
}   // namespace ns_bnet_BaseHttpRequest_AddStandardPlatform

// @f4 0x14267eb60
namespace ns_bnet_BaseHttpRequest_AddUserToken_InternalUser {
extern const char* bnet_BEAM_TOKEN_HEADER;
extern const char str_Access_token_or_Session_token_required_N[];

// Dynamic heap buffer backing a bnet FixedString when capacity is non-zero.
struct FixedStringHeap
{
    char* first;
    char* last;
    char* end;

    size_t Capacity() const
    {
        return static_cast<size_t>(end - first);
    }
};

// Small-buffer-optimized string storing inline text when heap capacity is zero.
struct FixedString
{
    FixedStringHeap heap;
    size_t length;
    char inlineBuffer[0x450];

    const char* CStr() const
    {
        if (heap.Capacity() != 0)
        {
            return heap.first;
        }
        return inlineBuffer;
    }
};

// Serializable record carrying a status code and an embedded message string.
struct ResponseRecord
{
    uint8_t header[0x100];
    FixedString message;
    int32_t statusCode;
};

// Streaming writer interface used to emit serialized response fields.
class ResponseWriter
{
public:
    virtual void Reset();
    virtual void BeginObject();
    virtual void EndObject();
    virtual void BeginArray();
    virtual void EndArray();
    virtual void WriteKey(const char* key);
    virtual void WriteString(const char* value);
    virtual void WriteInt(int32_t value);
    virtual void WriteUInt(uint32_t value);
    virtual void WriteInt64(int64_t value);
    virtual void WriteUInt64(uint64_t value);
    virtual void WriteDouble(double value);
    virtual void WriteBool(bool value);
    virtual void WriteRawTag(uint64_t tag);
};

void bnet_BaseHttpRequest_AddHeader_wchar_t_char_2(ResponseWriter* writer, const char* const& key, const char* const& value);

// Writes a response record as either a tagged sentinel string (for status 6)
// or a key-value pair holding the record's message string.
void bnet_BaseHttpRequest_AddUserToken_InternalUser(ResponseWriter* writer, const ResponseRecord* record)
{
    if (record->statusCode != 6)
    {
        bnet_BaseHttpRequest_AddHeader_wchar_t_char_2(writer, bnet_BEAM_TOKEN_HEADER, record->message.CStr());
        return;
    }

    writer->WriteRawTag(0x1000000000001ull);
    writer->WriteString(str_Access_token_or_Session_token_required_N);
}
}   // namespace ns_bnet_BaseHttpRequest_AddUserToken_InternalUser

// @f4 0x14267ebd0
namespace ns_bnet_BaseHttpRequest_AddUserToken_User {
struct TextSource;
struct TextLabel;

struct TextBuffer
{
    const char* heapBegin;
    const char* heapCursor;
    const char* heapEnd;
    size_t length;
    char inlineText[1];

    const char* GetText() const
    {
        const char* text = heapBegin;
        if (heapEnd == text)
            text = inlineText;
        return text;
    }
};

struct PrimaryText
{
    TextBuffer buffer;

    const char* GetText() const
    {
        const char* text = buffer.heapBegin;
        const size_t heapCapacity = reinterpret_cast<uintptr_t>(buffer.heapEnd) - reinterpret_cast<uintptr_t>(text);
        if (heapCapacity == 0)
            text = buffer.inlineText;
        return text;
    }

    uint32_t GetType() const
    {
        return *reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(this) + 0x470);
    }
};

struct TextOutput
{
    const uintptr_t* dispatch;

    void SetFormat(uint64_t format)
    {
        typedef void (*SetFormatFn)(TextOutput*, uint64_t);
        reinterpret_cast<SetFormatFn>(dispatch[13])(this, format);
    }

    void Write(const char* text)
    {
        typedef void (*WriteFn)(TextOutput*, const char*);
        return reinterpret_cast<WriteFn>(dispatch[6])(this, text);
    }
};

extern const TextLabel bnet_SESSION_TOKEN_HEADER;
extern const TextLabel bnet_BEAM_TOKEN_HEADER;
extern const char str_Access_token_or_Session_token_required_N[];
TextBuffer* bnet_User_GetSessionToken(TextSource* source);
PrimaryText* bnet_User_GetAccessToken(TextSource* source);
void bnet_BaseHttpRequest_AddHeader_wchar_t_char_2(TextOutput* output, const TextLabel* label, const char* const& text);

void bnet_BaseHttpRequest_AddUserToken_User(TextOutput* output, TextSource* source)
{
    if (bnet_User_GetSessionToken(source)->length > 0)
    {
        const char* text = bnet_User_GetSessionToken(source)->GetText();
        bnet_BaseHttpRequest_AddHeader_wchar_t_char_2(output, &bnet_SESSION_TOKEN_HEADER, text);
    }
    else if (bnet_User_GetAccessToken(source)->GetType() != 6)
    {
        const char* text = bnet_User_GetAccessToken(source)->GetText();
        bnet_BaseHttpRequest_AddHeader_wchar_t_char_2(output, &bnet_BEAM_TOKEN_HEADER, text);
    }
    else
    {
        const uint64_t textFormat = (uint64_t(1) << 48) | 1;
        output->SetFormat(textFormat);
        return output->Write(str_Access_token_or_Session_token_required_N);
    }
}
}   // namespace ns_bnet_BaseHttpRequest_AddUserToken_User

// @f4 0x14267eca0
namespace ns_bnet_BaseHttpRequest_AddUserToken_User_bool {
// src: reasoned names from the token storage and authentication error paths
struct AuthenticationContext;

struct AuthenticationToken
{
    const char* data;
    const char* storageLimit;
    const char* end;
    size_t length;
    char inlineStorage[0x450];
    int status;

    const char* GetString() const
    {
        const char* value = data;
        if (end - value == 0)
        {
            value = inlineStorage;
        }
        return value;
    }
};

// src: reasoned names from the header and error operations
struct AuthenticationRequest
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void SetErrorMessage(const char* message);
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void SetErrorCode(uint64_t code);

    void bnet_BaseHttpRequest_AddHeader_wchar_t_char_2(const char* const& header, const char* const& value);
    void bnet_BaseHttpRequest_AddUserToken_User_bool(AuthenticationContext* context, bool requireBeamToken);
};

extern const char* const bnet_SESSION_TOKEN_HEADER;
extern const char* const bnet_BEAM_TOKEN_HEADER;
extern const char str_Access_token_required_Need_Beam_authenti[]; // src: string "Access token required. Need Beam authentication"
extern const char str_Access_token_or_Session_token_required_N[];

const AuthenticationToken* bnet_User_GetAccessToken(AuthenticationContext* context);
const AuthenticationToken* bnet_User_GetSessionToken(AuthenticationContext* context);

void AuthenticationRequest::bnet_BaseHttpRequest_AddUserToken_User_bool(AuthenticationContext* context, bool requireBeamToken)
{
    // src: reasoned names from the token status checks and error report
    const int missingToken = 6;
    const uint64_t authenticationRequired = 0x1000000000001ULL;

    const char* errorMessage;
    if (requireBeamToken)
    {
        if (bnet_User_GetAccessToken(context)->status != missingToken)
        {
            goto useBeamToken;
        }
        SetErrorCode(authenticationRequired);
        errorMessage = str_Access_token_required_Need_Beam_authenti;
        goto reportError;
    }

    if (bnet_User_GetSessionToken(context)->length > 0)
    {
        const char* value = bnet_User_GetSessionToken(context)->GetString();
        bnet_BaseHttpRequest_AddHeader_wchar_t_char_2(bnet_SESSION_TOKEN_HEADER, value);
        return;
    }

    if (bnet_User_GetAccessToken(context)->status != missingToken)
    {
    useBeamToken:
        const char* value = bnet_User_GetAccessToken(context)->GetString();
        bnet_BaseHttpRequest_AddHeader_wchar_t_char_2(bnet_BEAM_TOKEN_HEADER, value);
        return;
    }

    SetErrorCode(authenticationRequired);
    errorMessage = str_Access_token_or_Session_token_required_N;
reportError:
    SetErrorMessage(errorMessage);
}
}   // namespace ns_bnet_BaseHttpRequest_AddUserToken_User_bool

// @f4 0x14267eda0
// bnet_BaseHttpRequest_AddUserToken_char: 43 bytes.
// Selector forwarder: calls bnet_BaseHttpRequest_AddHeader_wchar_t_char with the object, the
// address of the caller's value argument, and one of two
// neighbouring data entries -- bnet_SESSION_TOKEN_HEADER when the flag is
// clear, bnet_BEAM_TOKEN_HEADER when it is set. The data entries
// themselves are not modelled; the shared headers do not define
// them yet.

extern const char bnet_SESSION_TOKEN_HEADER;
extern const char bnet_BEAM_TOKEN_HEADER;

void bnet_BaseHttpRequest_AddHeader_wchar_t_char(void* object, const void* entry, void** valueAddress);

void bnet_BaseHttpRequest_AddUserToken_char(void* object, void* value, bool flag)
{
    if (!flag)
        bnet_BaseHttpRequest_AddHeader_wchar_t_char(object, &bnet_SESSION_TOKEN_HEADER, &value);
    else
        bnet_BaseHttpRequest_AddHeader_wchar_t_char(object, &bnet_BEAM_TOKEN_HEADER, &value);
}

// @f4 0x14267edd0
namespace ns_bnet_BaseHttpRequest_AddVCCSLanguage {
extern "C" uint32_t bnet_GlobalInfo_GetLanguage(void* self);
extern "C" uint64_t bnet_LanguageEnumToString(uint32_t value);
extern "C" void bnet_BaseHttpRequest_AddHeader_wchar_t_char_2(void* self, float* value, uint64_t* out);
extern "C" float bnet_VCCS_LANGUAGE_HEADER;

extern "C" void bnet_BaseHttpRequest_AddVCCSLanguage(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    uint32_t r = bnet_GlobalInfo_GetLanguage(*reinterpret_cast<void**>(p + 0x215C0));
    uint64_t v = bnet_LanguageEnumToString(r);
    uint64_t out = v;
    bnet_BaseHttpRequest_AddHeader_wchar_t_char_2(self, &bnet_VCCS_LANGUAGE_HEADER, &out);
}
}   // namespace ns_bnet_BaseHttpRequest_AddVCCSLanguage

// @f4 0x14267ee10
namespace ns_bnet_BaseHttpRequest_AddVCCSPlatform {
// src: PC_PDB_2019 0x14267ee10
// bnet::BaseHttpRequest::AddVCCSPlatform — map the platform id to its platform name.

extern "C" int bnet_GetCurrentPlatform();
extern "C" void bnet_BaseHttpRequest_AddHeader_wchar_t_char_2(void* self, const char* platformTag, const char** nameOut);
extern "C" const char str_BNET[];
extern "C" const char str_NINTENDONETWORK[];
extern "C" const char str_ANDROID[];
extern "C" const char str_XB1[];
extern "C" const char str_PS4[];
extern "C" const char str_IOS[];
extern "C" const char str_STEAM_2[];
extern "C" const char bnet_PLATFORM_HEADER[];

class BaseHttpRequest
{
public:
    void AddVCCSPlatform();
};

void BaseHttpRequest::AddVCCSPlatform()
{
    int platform = bnet_GetCurrentPlatform();
    const char* name;
    if (platform != 3)
    {
        switch (platform)
        {
        case 0:  name = str_ANDROID; break;
        case 1:  name = str_XB1; break;
        case 2:  name = str_PS4; break;
        case 4:  name = str_IOS; break;
        case 7:  name = str_NINTENDONETWORK; break;
        default: name = str_BNET; break;
        }
    }
    else
    {
        name = str_STEAM_2;
    }
    bnet_BaseHttpRequest_AddHeader_wchar_t_char_2(this, bnet_PLATFORM_HEADER, &name);
}
}   // namespace ns_bnet_BaseHttpRequest_AddVCCSPlatform

// @f4 0x14267f160
namespace ns_bnet_BaseHttpRequest_CheckForFailureOrDelay {
// Global timing settings; only the fields read here are named.
struct TimingSettings
{
    uint8_t headerData[0x1a7f8];
    bool enabled;              // 0x1a7f8
    uint8_t pad[7];
    double firstThreshold;     // 0x1a800
    double secondThreshold;    // 0x1a808
};

// Object whose timing state is refreshed.
struct TimedObject
{
    uint8_t headerData[0x215c8];
    bool firstReached;   // 0x215c8
    bool secondReached;  // 0x215c9
    uint8_t pad[6];
    long long deadline;  // 0x215d0
};

extern TimingSettings* bnet_g_bnet;

bool bnet_CheckRandom(double threshold);
long long bnet_GetDelayDuration();

// Re-evaluates both thresholds; when only the second is reached, schedules the next deadline.
void bnet_BaseHttpRequest_CheckForFailureOrDelay(TimedObject* object)
{
    if (bnet_g_bnet->enabled)
    {
        object->firstReached = bnet_CheckRandom(bnet_g_bnet->firstThreshold);
        if (!object->firstReached)
        {
            object->secondReached = bnet_CheckRandom(bnet_g_bnet->secondThreshold);
            if (object->secondReached)
                object->deadline = bnet_GetDelayDuration() * 10000 + _Xtime_get_ticks();
        }
    }
}
}   // namespace ns_bnet_BaseHttpRequest_CheckForFailureOrDelay

// @f4 0x14267f480
// bnet::BaseHttpRequest virtual slot 5: returns an empty C string.
const char* bnet_BaseHttpRequest_GetAdditionalInfo()
{
    return "";
}

// @f4 0x14267f590
// bnet_BaseHttpRequest_GetOperationId: returns all-ones (-1) â€” an invalid/index sentinel.
// src: reasoned â€” `or rax,-1; ret` is the canonical 64-bit return of -1.
long long bnet_BaseHttpRequest_GetOperationId(void* self) {
    return -1;
}

// @f4 0x14267f740
namespace ns_bnet_BaseHttpRequest_GetServerUrl {
namespace bnet_NetString_128_1_1_ctor_2
{
    struct BNetFixedString;
}

uint64_t bnet_impl_StringUtil_CodePointLength_char(const char* apStr);
void bnet_impl_FixedWString_128_1_1_bnet_impl_StdAllocator_wchar_t_Set_uint64(bnet_NetString_128_1_1_ctor_2::BNetFixedString* apStr, const char* apSrc, uint64_t auiLen);

namespace bnet_NetString_128_1_1_ctor_2
{
    struct BNetHeapBuffer
    {
        char* pFirst;
        char* pLast;
        char* pEnd;

        BNetHeapBuffer()
            : pFirst(0)
            , pLast(0)
            , pEnd(0)
        {
        }
    };

    // The empty string, complete before the text is copied in.
    struct BNetStorage
    {
        BNetHeapBuffer m_heap;
        void* pAlloc;
        uint16_t usInline;

        BNetStorage()
            : pAlloc(0)
            , usInline(0)
        {
            m_heap.pLast = m_heap.pFirst;
        }
        ~BNetStorage();
    };

    struct BNetFixedString : BNetStorage
    {

        BNetFixedString()
        {
        }

        BNetFixedString(const char* apStr)
        {
            uint64_t uiLen = bnet_impl_StringUtil_CodePointLength_char(apStr);
            bnet_impl_FixedWString_128_1_1_bnet_impl_StdAllocator_wchar_t_Set_uint64(this, apStr, uiLen + 1);
        }

        BNetFixedString(const BNetFixedString& arOther);
    };
}

class StringProvider
{
public:
    virtual ~StringProvider();
    virtual void VFunc1();
    virtual const bnet_NetString_128_1_1_ctor_2::BNetFixedString& GetString(uint32_t auiId) const;
};

struct OptionValue
{
    uint8_t pad00[0x08];
    uint32_t uiId;
    bool bHasId;
    uint8_t pad0D[0x03];
    const char* pStrBegin;
    uint8_t pad18[0x08];
    const char* pStrEnd;
    uint8_t pad28[0x08];
    char szInline[0x80];
    bool bHasInline;
    uint8_t padB1[0xB7];
    StringProvider* pProvider;

    bnet_NetString_128_1_1_ctor_2::BNetFixedString bnet_BaseHttpRequest_GetServerUrl() const;
};

bnet_NetString_128_1_1_ctor_2::BNetFixedString OptionValue::bnet_BaseHttpRequest_GetServerUrl() const
{
    if (bHasInline)
    {
        const char* pStr = (pStrEnd - pStrBegin != 0) ? pStrBegin : szInline;
        return bnet_NetString_128_1_1_ctor_2::BNetFixedString(pStr);
    }
    if (pProvider && bHasId)
    {
        return bnet_NetString_128_1_1_ctor_2::BNetFixedString(pProvider->GetString(uiId));
    }
    return bnet_NetString_128_1_1_ctor_2::BNetFixedString();
}
}   // namespace ns_bnet_BaseHttpRequest_GetServerUrl

// @f4 0x14267f810
namespace ns_bnet_BaseHttpRequest_HasBNETKey {
struct Object;

struct Object
{
	char pad00[0x215c0];
	unsigned __int64 u215c0;
};

void bnet_GlobalInfo_HasBNETKey(unsigned __int64);

void bnet_BaseHttpRequest_HasBNETKey(Object* apThis)
{
	bnet_GlobalInfo_HasBNETKey(apThis->u215c0);
}
}   // namespace ns_bnet_BaseHttpRequest_HasBNETKey

// @f4 0x14267f870
// Does nothing (an empty override or callback).
void bnet_BaseHttpRequest_LateSetup()
{
}

// @f4 0x14267f880
namespace ns_bnet_BaseHttpRequest_OnConnectionFailure {
extern "C" void bnet_Logger_Log_bnet_BdkNetworkLogT_char(int level, const char* message);
extern "C" void bnet_HttpConnection_Close(void* self);
extern "C" uint64_t bnet_BaseHttpRequest_GetOrCreateConnection(void* self, int a);
extern "C" void* bnet_Logger_s_logFct;
extern "C" int bnet_Logger_s_minSeverity;
extern "C" int bnet_Logger_s_maxDetail;

struct Cls {
    uint8_t unk00[8];
    uint32_t unk08;
    uint8_t unk0c;
    uint8_t unk0d[0xa3];
    uint8_t unk_b0;
    uint8_t unk_b1[0xb7];
    void* unk_168;
    uint8_t unk_170[8];
    uint8_t unk_178[0x18];
    uint64_t unk_190;
};

extern "C" uint64_t bnet_BaseHttpRequest_OnConnectionFailure(Cls* self, int a)
{
    void* provider = self->unk_168;
    if (provider != nullptr && self->unk0c != 0) {
        void** vtbl = *reinterpret_cast<void***>(provider);
        uint32_t r8d = self->unk08;
        return reinterpret_cast<uint64_t(*)(void*, int, uint32_t)>(vtbl[4])(provider, a, r8d);
    }
    if (self->unk_b0 == 0) {
        if (bnet_Logger_s_logFct != nullptr && bnet_Logger_s_minSeverity <= 5 && bnet_Logger_s_maxDetail >= 0) {
            bnet_Logger_Log_bnet_BdkNetworkLogT_char(5, "No connection provider or Url provided");
        }
        return 0x1000000000003ULL;
    }
    bnet_HttpConnection_Close(self->unk_178);
    self->unk_190 = 0;
    bnet_BaseHttpRequest_GetOrCreateConnection(self, a);
    return self->unk_190;
}
}   // namespace ns_bnet_BaseHttpRequest_OnConnectionFailure
