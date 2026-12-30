// Functions of bnet/Callback in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <memory>
#include <new>
#include <stdarg.h>
#include <stdint.h>
#include <type_traits>
#include <cstdint>
#include <string.h>
#include <intrin.h>
#include <vector>
#include <atomic>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <utility>
#include <cstdarg>
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>
#include <math.h>
#include <stdexcept>
#include <xutility>
#include <windows.h>
#include <winhttp.h>
#include <algorithm>
#include <cstring>
#include <xmemory0>
#include <xmemory>
#include "shared/CallbackBase.h"
#include "shared/CallbackStub.h"
#include "shared/DeleterPtrStub.h"
#include "shared/PointerPair.h"

// @f4 0x1425eeca0
namespace ns_bnet_Callback_SetData_BNetErrorResult {
// src: PC_PDB_2019 0x1425eeca0

namespace bnet {

template <class T, class Status>
class Callback;

namespace _impl {

template <class T>
class StdAllocator {};

namespace _detail {

template <class C, unsigned N, unsigned P0, unsigned P1, class Alloc>
class FixedString {
    template <class, class> friend class bnet::Callback;

public:
    void Clear()
    {
        m_length = 0;
        m_buffer[0] = 0;
    }

private:
    void Append(const C* text, uint64_t length);

    uint64_t m_reserved;
    uint64_t m_length;
    C m_buffer[N];
};

} // namespace _detail
} // namespace _impl

struct BNetErrorResult {
    uint64_t code;
    uint64_t reserved;
    uint64_t length;
    char text[0x100];
};

struct EmptyStatus {};

template <class T, class Status>
class Callback {
public:
    template <class U>
    void SetData(U&& result)
    {
        m_hasData = true;
        m_code = result.code;
        m_text.Clear();
        m_text.Append(result.text, result.length);
        result.length = 0;
        result.text[0] = 0;
    }

private:
    uint64_t m_owner;
    uint64_t m_userData;
    bool m_hasData;
    uint64_t m_code;
    _impl::_detail::FixedString<char, 0x100, 0, 0, _impl::StdAllocator<char> > m_text;
};

} // namespace bnet

template void bnet::Callback<bnet::BNetErrorResult, bnet::EmptyStatus>::SetData<bnet::BNetErrorResult>(bnet::BNetErrorResult&&);
}   // namespace ns_bnet_Callback_SetData_BNetErrorResult

// @f4 0x1425fdff0
namespace ns_bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor {
namespace bnet
{
    // only names the callback's result type (it appears in the vtable's name)
    class SessionAuthResult;

    // the stored session result; its out-of-line copy constructor (0x1425fe900) has no map name
    class bnet_SessionAuthResult_ctor_
    {
    public:
        bnet_SessionAuthResult_ctor_(const bnet_SessionAuthResult_ctor_& rhs);
        ~bnet_SessionAuthResult_ctor_();

        void* pAlign;
        char data[0xa20];
    };

    template <unsigned N>
    struct TextBuffer
    {
        TextBuffer() : uiLength(0) { cBuffer[0] = 0; }
        ~TextBuffer() {}

        unsigned __int64 uiLength;
        char cBuffer[N];
    };

    class HttpResponseInfo
    {
    public:
        HttpResponseInfo() : iStatus(-1) {}

        __int64 iStatus;
        __int64 iUnk08;
        TextBuffer<0x208> kHeaders;
        TextBuffer<0x208> kBody;
    };

    class __declspec(novtable) CallbackBase
    {
    public:
        CallbackBase() {}
        virtual ~CallbackBase();
    };

    template <class Result>
    struct CallbackResult;

    template <>
    struct CallbackResult<SessionAuthResult>
    {
        typedef bnet_SessionAuthResult_ctor_ Type;
    };

    template <class Result, class Response>
    class Callback : public CallbackBase
    {
    public:
        Callback(const Callback& rhs);
        virtual void Invoke();

        void* pOwner;
        bool bActive;
        typename CallbackResult<Result>::Type kResult;
        void* pUserData;
        Response kResponse;
    };
}

// 0x1425fdff0: Callback<SessionAuthResult, HttpResponseInfo> copy constructor
template <>
bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>::Callback(const Callback& rhs)
    : pOwner(rhs.pOwner), bActive(rhs.bActive), kResult(rhs.kResult), pUserData(rhs.pUserData)
{
}
}   // namespace ns_bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor

// @f4 0x1425fe080
namespace ns_bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor_2 {
// vftable of bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>.  src: RTTI
extern const void* const bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable[];

struct PendingResult {
    void Reset()
    {
        result = NULL;
        id = -1;
    }

    void* result;  // 00
    int64_t id;    // 08
};

struct Request {
    char data[0xa28];
};
// The request's constructor.
void bnet_SessionAuthResult_ctor_2(Request* request);

// Stand-in for bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>.
struct AuthCallback {
    const void* const* vftable;  // 000
    void* context;               // 008
    bool enabled;                // 010
    char pad011[7];
    Request request;    // 018
    PendingResult pending;  // A40
    char padA50[8];
    void* bufferA58;             // A58
    bool flagA60;                // A60
    char padA61[0x207];
    void* bufferC68;             // C68
    bool flagC70;                // C70

    AuthCallback* bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor_2(const AuthCallback& other);
};

// Constructor from another callback's target (context and enabled flag); the request and results start empty.
AuthCallback* AuthCallback::bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor_2(const AuthCallback& other)
{
    vftable = bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable;
    context = other.context;
    enabled = other.enabled;
    bnet_SessionAuthResult_ctor_2(&request);
    pending.Reset();
    bufferA58 = NULL;
    flagA60 = false;
    bufferC68 = NULL;
    flagC70 = false;
    return this;
}
}   // namespace ns_bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor_2

// @f4 0x1425fe0f0
namespace ns_bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor_3 {
struct Object;

struct Object
{
    void* m0; // +0x0
    __int64 m8; // +0x8
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    unsigned char m18; // +0x18
    uint8_t pad19[0xa27];
    void* ma40; // +0xa40
    __int64 ma48; // +0xa48
    uint8_t pada50[0x8];
    void* ma58; // +0xa58
    unsigned char ma60; // +0xa60
    uint8_t pada61[0x207];
    void* mc68; // +0xc68
    unsigned char mc70; // +0xc70
};

extern unsigned char bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable[];
void bnet_SessionAuthResult_ctor_2(void*);

void* bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor_3(Object* apArg1)
{
    apArg1->m8 = -1;
    apArg1->m10 = 0;
    apArg1->m0 = bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_vftable;
    bnet_SessionAuthResult_ctor_2(&apArg1->m18);
    apArg1->ma40 = 0;
    (&apArg1->ma48)[0] = -1;
    apArg1->ma58 = 0;
    apArg1->ma60 = 0;
    apArg1->mc68 = 0;
    apArg1->mc70 = 0;
    return apArg1;
}
}   // namespace ns_bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor_3

// @f4 0x1425fedb0
namespace ns_bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_dtor {
// src: PDB 1.10.155 0x1425fedb0
// src: PDB 1.10.155 0x1425ff040

namespace bnet {

class SessionAuthResult {
public:
    void bnet_SessionAuthResult_dtor();
};

class HttpResponseInfo {
};

class BaseCallback {
public:
    virtual ~BaseCallback() {}
    void* m_userData;
    void* m_callback;
};

template <class Result, class Response>
class Callback : public BaseCallback {
public:
    virtual ~Callback() { m_result.bnet_SessionAuthResult_dtor(); }
    Result m_result;
};

}

void bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_dtor(bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>* self) {
    self->bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>::~Callback();
}
}   // namespace ns_bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_dtor

// @f4 0x1425ffce0
namespace ns_bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_BaseClone {
// src: PC_PDB_2019 0x1425ffce0

namespace bnet
{
    template <typename T>
    class UniquePtr
    {
    public:
        T* ptr;
        void (*deleter)(void*);

        template <typename U>
        UniquePtr(UniquePtr<U>&& o) : ptr(o.ptr), deleter(o.deleter)
        {
            o.ptr = nullptr;
            o.deleter = nullptr;
        }

        ~UniquePtr()
        {
            if (deleter) {
                deleter(ptr);
            }
        }
    };

    class BaseCallback
    {
    public:
        virtual ~BaseCallback();
        virtual void V1();
        virtual void V2();
        virtual UniquePtr<BaseCallback> BaseClone() const;
    };
}

class Callback : public bnet::BaseCallback
{
public:
    virtual bnet::UniquePtr<Callback> Clone() const = 0;
    bnet::UniquePtr<bnet::BaseCallback> BaseClone() const;
};

bnet::UniquePtr<bnet::BaseCallback> Callback::BaseClone() const
{
    return Clone();
}
}   // namespace ns_bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_BaseClone

// @f4 0x142600090
namespace ns_bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_GetError {
struct Obj {
    char m_pad_0x0[0xa40];
    void* m_value;
};

void* bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_GetError(Obj* self) { return self->m_value; }
}   // namespace ns_bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_GetError

// @f4 0x1426000a0
// Answers the block's secondary link.
void* bnet_Callback_GetOperationId_SessionAuthResult(void** block)
{
    return block[1];
}

// @f4 0x1426000f0
namespace ns_bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_GetStatus {
struct Obj { char m_pad[1]; };
Obj* bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_GetStatus(Obj* self) { return (Obj*)(self + 0xa48); }
}   // namespace ns_bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_GetStatus

// @f4 0x142600210
namespace ns_bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_MakePtr {
// bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_MakePtr: virtual function 4 with its last argument 0, returning its result by value.
// src: reasoned (name unknown)
struct Result {
    Result();
    Result(const Result& a_other);

    uint64_t unk00;  // 00
};

class Object {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual Result Unk04(void* a_arg1, void* a_arg2, uint32_t a_arg3);  // 20

    Result bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_MakePtr(void* a_arg1, void* a_arg2);
};

Result Object::bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_MakePtr(void* a_arg1, void* a_arg2)
{
    return Unk04(a_arg1, a_arg2, 0);
}
}   // namespace ns_bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_MakePtr

// @f4 0x142600350
namespace ns_bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_MoveData {
extern "C" {
    void bnet_Callback_DefaultData_SessionAuthResult(void* self);
}

struct TargetObject {
    uint64_t unk_field_00;
    uint64_t unk_field_08;
    uint8_t flag_10;
    uint32_t unk_field_1;
    uint16_t unk_field_2;
    uint8_t unk_field_3;
    uint64_t unk_field_18;
};

void* bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_MoveData(TargetObject* self) {
    if (self->flag_10 == 0) {
        bnet_Callback_DefaultData_SessionAuthResult(self);
        return (void*)((uint8_t*)self + 0x18);
    }
    return (void*)((uint8_t*)self + 0x18);
}
}   // namespace ns_bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_MoveData

// @f4 0x1426005f0
namespace ns_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_SetStatus {
// The copied block: {meta-ish f00, f08 zeroed, f10 byte zeroed} (0x18 bytes).
struct Sub {
    uint64_t f00;
    uint64_t f08;
    uint8_t f10;
};

// Source side: two blocks with a qword meta just before each.
struct Src {
    uint32_t f00;           // +0x00
    uint32_t f04;           // +0x04
    char pad1[8];           // Q4 debt
    uint64_t f10;           // +0x10 meta1
    Sub f18;       // +0x18 block1
    char pad2[0x1F0];       // Q4 debt (0x30..0x21F)
    uint64_t f220;          // +0x220 meta2
    Sub f228;      // +0x228 block2
};

// Destination stand-in (Q5 flagged).
class Cls {
public:
    char pad1[0x20];        // Q4 debt
    uint32_t f20;           // +0x20
    uint32_t f24;           // +0x24
    Sub f28;       // +0x28
    char pad2[0x1F8];       // Q4 debt (0x40..0x237)
    Sub f238;      // +0x238

    void bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_SetStatus(Src* p2);
};

extern void bnet_impl_detail_FixedString_Append_char_512_0_uint64(Sub*, Sub*, uint64_t);

void Cls::bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_SetStatus(Src* p2)
{
    f20 = p2->f00;
    uint32_t f042 = p2->f04;
    Sub* d = &f28;
    *((int*)d - 1) = f042;
    d->f08 = 0;
    d->f10 = 0;
    bnet_impl_detail_FixedString_Append_char_512_0_uint64(d, &p2->f18, p2->f10);
    Sub* d2 = &f238;
    Sub* s2 = &p2->f228;
    d2->f08 = 0;
    d2->f10 = 0;
    bnet_impl_detail_FixedString_Append_char_512_0_uint64(d2, s2, p2->f220);
}
}   // namespace ns_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_SetStatus

// @f4 0x142615f30
namespace ns_bnet_Callback_SetData_UgcChunkUploadResult {
// Move-assign a payload-and-destroyer pair into this object and release the
// pair the argument was holding. src: reasoned name (34 byte-identical copies)

struct Inner {
    void* object;                 // 0x00
    void (*destroy)(void*);       // 0x08
};

struct Outer {
    uint64_t unknown0;            // 0x00
    uint64_t unknown8;            // 0x08
    bool     hasValue;            // 0x10
    uint32_t unknown14;           // 0x14
    Inner inner;         // 0x18
};

void bnet_Callback_SetData_UgcChunkUploadResult(Outer* self, Inner* other)
{
    self->hasValue = true;

    Inner& mine = self->inner;
    void (*selfDestroy)(void*) = mine.destroy;
    void (*otherDestroy)(void*) = other->destroy;
    Inner* src = other;
    mine.destroy = otherDestroy;
    src->destroy = selfDestroy;

    void* selfObject = mine.object;
    void* otherObject = src->object;
    mine.object = otherObject;
    src->object = selfObject;

    if (src->destroy)
        src->destroy(src->object);
    src->object = 0;
}
}   // namespace ns_bnet_Callback_SetData_UgcChunkUploadResult

// @f4 0x142617080
namespace ns_bnet_Callback_unsigned_int64_bnet_HttpResponseInfo_BaseClone {
// src: PC_PDB_2019 0x142617080

namespace bnet
{
    template <typename T>
    class UniquePtr
    {
    public:
        T* ptr;
        void (*deleter)(void*);

        template <typename U>
        UniquePtr(UniquePtr<U>&& o) : ptr(o.ptr), deleter(o.deleter)
        {
            o.ptr = nullptr;
            o.deleter = nullptr;
        }

        ~UniquePtr()
        {
            if (deleter) {
                deleter(ptr);
            }
        }
    };

    class BaseCallback
    {
    public:
        virtual ~BaseCallback();
        virtual void V1();
        virtual void V2();
        virtual UniquePtr<BaseCallback> BaseClone() const;
    };
}

class Callback_142617080 : public bnet::BaseCallback
{
public:
    virtual bnet::UniquePtr<Callback_142617080> Clone() const = 0;
    bnet::UniquePtr<bnet::BaseCallback> BaseClone() const;
};

bnet::UniquePtr<bnet::BaseCallback> Callback_142617080::BaseClone() const
{
    return Clone();
}
}   // namespace ns_bnet_Callback_unsigned_int64_bnet_HttpResponseInfo_BaseClone

// @f4 0x1426176d0
namespace ns_bnet_Callback_unsigned_int64_bnet_HttpResponseInfo_GetError {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

void* bnet_Callback_unsigned_int64_bnet_HttpResponseInfo_GetError(UnkObject* self) {
    return self->unk20;
}
}   // namespace ns_bnet_Callback_unsigned_int64_bnet_HttpResponseInfo_GetError

// @f4 0x1426176e0
// Answers the block's secondary link.
void* bnet_Callback_unsigned_int64_bnet_HttpResponseInfo_GetOperationId(void** block)
{
    return block[1];
}

// @f4 0x142617ae0
// bnet_Callback_unsigned_int64_bnet_HttpResponseInfo_MakePtr: virtual function 4 with its last argument 0, returning its result by value.
// src: reasoned (name unknown)
struct Result_142617ae0 {
    Result_142617ae0();
    Result_142617ae0(const Result_142617ae0& a_other);

    uint64_t unk00;  // 00
};

class Object_142617ae0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual Result_142617ae0 Unk04(void* a_arg1, void* a_arg2, uint32_t a_arg3);  // 20

    Result_142617ae0 bnet_Callback_unsigned_int64_bnet_HttpResponseInfo_MakePtr(void* a_arg1, void* a_arg2);
};

Result_142617ae0 Object_142617ae0::bnet_Callback_unsigned_int64_bnet_HttpResponseInfo_MakePtr(void* a_arg1, void* a_arg2)
{
    return Unk04(a_arg1, a_arg2, 0);
}

// @f4 0x142618980
namespace ns_bnet_Callback_SetStatus_UgcChunkUploadResult {
// A string in a fixed buffer: its length, then the characters.  src: reasoned name
struct FixedString;

// Replaces the string's contents with the given characters.  src: reasoned name
void bnet_impl_detail_FixedString_Append_char_512_0_uint64(FixedString* string, const char* text, size_t length);

// src: reasoned name
struct FixedString {
    void InitFrom(const FixedString& other)
    {
        length = 0;
        text[0] = 0;
        bnet_impl_detail_FixedString_Append_char_512_0_uint64(this, other.text, other.length);
    }

    char unknown000[8];
    size_t length;
    char text[0x200];
};


// A pair of ids with two strings.  src: reasoned name
struct EntryInfo {
    uint32_t first;
    uint32_t second;
    FixedString name;
    FixedString value;
};

// An object holding a copy of an entry.  src: reasoned name
struct EntryHolder {
    char unknown000[0x30];
    EntryInfo info;

    void bnet_Callback_SetStatus_UgcChunkUploadResult(const EntryInfo* source);
};

// Copies the entry in.
void EntryHolder::bnet_Callback_SetStatus_UgcChunkUploadResult(const EntryInfo* source)
{
    info.first = source->first;
    info.second = source->second;
    info.name.InitFrom(source->name);
    info.value.InitFrom(source->value);
}
}   // namespace ns_bnet_Callback_SetStatus_UgcChunkUploadResult

// @f4 0x142619160
template <class T>
inline T Take(T &slot)
{
	T taken = slot;
	slot = 0;
	return taken;
}

void bnet_Callback_DefaultData_CdpFileInfoResult(CallbackStub *self)
{
	DeleterPtrStub local;
	local.deleter = Take(self->owned.deleter);
	local.ptr = Take(self->owned.ptr);
	local.reset();
}

// @f4 0x1426191b0
namespace ns_bnet_Callback_DefaultData_CdpKeyResult {
// src: placeholder name bnet_Callback_DefaultData_CdpKeyResult (no PDB entry for this address)
// A Bethesda.net callback object's reset of its owning pointer (custom deleter): move the pointer and its
// deleter into a local, release the pointer through the deleter, and let the local's destructor run the
// deleter once more on the now-null pointer.
struct DeleterPtrStub {
	void *ptr;
	void (*deleter)(void *);

	DeleterPtrStub() : ptr(0), deleter(0) {}
	~DeleterPtrStub()
	{
		if (deleter) {
			deleter(ptr);
		}
	}
	void reset()
	{
		if (deleter) {
			deleter(ptr);
		}
		ptr = 0;
	}
};

template <class T>
inline T Take(T &slot)
{
	T taken = slot;
	slot = 0;
	return taken;
}

struct CallbackStub {
	char pad[0x18];
	DeleterPtrStub owned;
};

void bnet_Callback_DefaultData_CdpKeyResult(CallbackStub *self)
{
	DeleterPtrStub local;
	local.deleter = Take(self->owned.deleter);
	local.ptr = Take(self->owned.ptr);
	local.reset();
}
}   // namespace ns_bnet_Callback_DefaultData_CdpKeyResult

// @f4 0x142619de0
namespace ns_bnet_Callback_SetData_FileChunk {
// Move-assign a payload-and-destroyer pair into this object and release the
// pair the argument was holding. src: reasoned name (34 byte-identical copies)

struct Inner {
    void* object;                 // 0x00
    void (*destroy)(void*);       // 0x08
};

struct Outer {
    uint64_t unknown0;            // 0x00
    uint64_t unknown8;            // 0x08
    bool     hasValue;            // 0x10
    uint32_t unknown14;           // 0x14
    Inner inner;         // 0x18
};

void bnet_Callback_SetData_FileChunk(Outer* self, Inner* other)
{
    self->hasValue = true;

    Inner& mine = self->inner;
    void (*selfDestroy)(void*) = mine.destroy;
    void (*otherDestroy)(void*) = other->destroy;
    Inner* src = other;
    mine.destroy = otherDestroy;
    src->destroy = selfDestroy;

    void* selfObject = mine.object;
    void* otherObject = src->object;
    mine.object = otherObject;
    src->object = selfObject;

    if (src->destroy)
        src->destroy(src->object);
    src->object = 0;
}
}   // namespace ns_bnet_Callback_SetData_FileChunk

// @f4 0x14261b570
namespace ns_bnet_Callback_dtor_CdpFileInfoResult {

struct Callback : public CallbackBase {
    virtual ~Callback();
};

// src: PDB 1.10.155
Callback::~Callback() {
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace ns_bnet_Callback_dtor_CdpFileInfoResult

// @f4 0x14261b5c0
namespace ns_bnet_Callback_dtor_CdpKeyResult {

struct Callback : public CallbackBase {
    virtual ~Callback();
};

// src: PDB 1.10.155
Callback::~Callback() {
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace ns_bnet_Callback_dtor_CdpKeyResult

// @f4 0x14261c290
namespace ns_bnet_Callback_BaseClone_CdpFileInfoResult {
// src: PC_PDB_2019 0x14261c290

namespace bnet
{
    template <typename T>
    class UniquePtr
    {
    public:
        T* ptr;
        void (*deleter)(void*);

        template <typename U>
        UniquePtr(UniquePtr<U>&& o) : ptr(o.ptr), deleter(o.deleter)
        {
            o.ptr = nullptr;
            o.deleter = nullptr;
        }

        ~UniquePtr()
        {
            if (deleter) {
                deleter(ptr);
            }
        }
    };

    class BaseCallback
    {
    public:
        virtual ~BaseCallback();
        virtual void V1();
        virtual void V2();
        virtual UniquePtr<BaseCallback> BaseClone() const;
    };
}

class Callback : public bnet::BaseCallback
{
public:
    virtual bnet::UniquePtr<Callback> Clone() const = 0;
    bnet::UniquePtr<bnet::BaseCallback> BaseClone() const;
};

bnet::UniquePtr<bnet::BaseCallback> Callback::BaseClone() const
{
    return Clone();
}
}   // namespace ns_bnet_Callback_BaseClone_CdpFileInfoResult

// @f4 0x14261c300
namespace ns_bnet_Callback_BaseClone_CdpKeyResult {
// src: PC_PDB_2019 0x14261c300

namespace bnet
{
    template <typename T>
    class UniquePtr
    {
    public:
        T* ptr;
        void (*deleter)(void*);

        template <typename U>
        UniquePtr(UniquePtr<U>&& o) : ptr(o.ptr), deleter(o.deleter)
        {
            o.ptr = nullptr;
            o.deleter = nullptr;
        }

        ~UniquePtr()
        {
            if (deleter) {
                deleter(ptr);
            }
        }
    };

    class BaseCallback
    {
    public:
        virtual ~BaseCallback();
        virtual void V1();
        virtual void V2();
        virtual UniquePtr<BaseCallback> BaseClone() const;
    };
}

class Callback : public bnet::BaseCallback
{
public:
    virtual bnet::UniquePtr<Callback> Clone() const = 0;
    bnet::UniquePtr<bnet::BaseCallback> BaseClone() const;
};

bnet::UniquePtr<bnet::BaseCallback> Callback::BaseClone() const
{
    return Clone();
}
}   // namespace ns_bnet_Callback_BaseClone_CdpKeyResult

// @f4 0x14261d2f0
// A node whose link field sits at offset 0x28.
struct LinkedNodeA {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
};

// Returns the node's link field.
void* bnet_Callback_GetError_CdpFileInfoResult(LinkedNodeA* self)
{
    return self->unk28;
}

// @f4 0x14261d300
// A node whose link field sits at offset 0x28.
struct LinkedNodeB {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
};

// Returns the node's link field.
void* bnet_Callback_GetError_CdpKeyResult(LinkedNodeB* self)
{
    return self->unk28;
}

// @f4 0x14261d5f0
namespace ns_bnet_Callback_GetStatus_CdpFileInfoResult {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
};

void* bnet_Callback_GetStatus_CdpFileInfoResult(UnkObject* self) {
    return &self->unk30;
}
}   // namespace ns_bnet_Callback_GetStatus_CdpFileInfoResult

// @f4 0x14261d600
namespace ns_bnet_Callback_GetStatus_CdpKeyResult {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
};

void* bnet_Callback_GetStatus_CdpKeyResult(UnkObject* self) {
    return &self->unk30;
}
}   // namespace ns_bnet_Callback_GetStatus_CdpKeyResult

// @f4 0x14261d6b0
namespace ns_bnet_Callback_MakePtr_CdpFileInfoResult {
// A 16-byte result returned through memory.
struct Result
{
    uint64_t unk00;
    uint64_t unk08;
};

struct Object
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual Result Query(uint64_t a, uint64_t b, uint32_t flags); // slot 4

    Result bnet_Callback_MakePtr_CdpFileInfoResult(uint64_t a, uint64_t b);
};

// Queries with no flags.
Result Object::bnet_Callback_MakePtr_CdpFileInfoResult(uint64_t a, uint64_t b)
{
    return Query(a, b, 0);
}
}   // namespace ns_bnet_Callback_MakePtr_CdpFileInfoResult

// @f4 0x14261d6d0
namespace ns_bnet_Callback_MakePtr_CdpKeyResult {
// bnet_Callback_MakePtr_CdpKeyResult: virtual function 4 with its last argument 0, returning its result by value.
// src: reasoned (name unknown)
struct Result {
    Result();
    Result(const Result& a_other);

    uint64_t unk00;  // 00
};

class Object {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual Result Unk04(void* a_arg1, void* a_arg2, uint32_t a_arg3);  // 20

    Result bnet_Callback_MakePtr_CdpKeyResult(void* a_arg1, void* a_arg2);
};

Result Object::bnet_Callback_MakePtr_CdpKeyResult(void* a_arg1, void* a_arg2)
{
    return Unk04(a_arg1, a_arg2, 0);
}
}   // namespace ns_bnet_Callback_MakePtr_CdpKeyResult

// @f4 0x14261d870
namespace ns_bnet_Callback_MoveData_CdpFileInfoResult {
typedef void (*CallbackFn)(void*);

struct Callback {
	void*      data;
	CallbackFn fn;
	Callback() : data(0), fn(0) {}
	__forceinline void Take(Callback& o)
	{
		auto takenDeleter = o.fn;
		o.fn = 0;
		fn = takenDeleter;
		auto takenPtr = o.data;
		o.data = 0;
		data = takenPtr;
	}
	~Callback() { if (fn) fn(0); }
};

struct Owner {
	char              pad[0x10];
	bool              done;
	char              pad2[7];
	Callback cb;
};

Callback* bnet_Callback_MoveData_CdpFileInfoResult(Owner* self)
{
	if (!self->done) {
		Callback moved;
		moved.Take(self->cb);
		if (moved.fn)
			moved.fn(moved.data);
	}
	return &self->cb;
}
}   // namespace ns_bnet_Callback_MoveData_CdpFileInfoResult

// @f4 0x14261d8d0
namespace ns_bnet_Callback_MoveData_CdpKeyResult {
// src: placeholder name bnet_Callback_MoveData_CdpKeyResult (no PDB entry for this address)
// A Bethesda.net callback object's data accessor: when no data has been set it first clears the owning pointer
// (pointer and custom deleter moved into a local, released through the deleter, destructor runs it once more on
// null), then returns a reference to the owned pointer.
struct DeleterPtrStub {
	void *ptr;
	void (*deleter)(void *);

	DeleterPtrStub() : ptr(0), deleter(0) {}
	~DeleterPtrStub()
	{
		if (deleter) {
			deleter(ptr);
		}
	}
	void reset()
	{
		if (deleter) {
			deleter(ptr);
		}
		ptr = 0;
	}
};

template <class T>
inline T Take(T &slot)
{
	T taken = slot;
	slot = 0;
	return taken;
}

struct CallbackStub {
	char pad[0x10];
	bool dataSet;
	char pad2[7];
	DeleterPtrStub owned;
};

DeleterPtrStub *bnet_Callback_MoveData_CdpKeyResult(CallbackStub *self)
{
	if (!self->dataSet) {
		DeleterPtrStub local;
		local.deleter = Take(self->owned.deleter);
		local.ptr = Take(self->owned.ptr);
		local.reset();
	}
	return &self->owned;
}
}   // namespace ns_bnet_Callback_MoveData_CdpKeyResult

// @f4 0x14261e400
namespace ns_bnet_Callback_SetStatus_FileChunk {
namespace bnet
{
    // Fixed-capacity string of the Bethesda.net client ("Appending FixedString with nullptr" in the executable).
    template <uint64_t N>
    class FixedString
    {
    public:
        virtual ~FixedString();

        FixedString& operator=(const FixedString& rhs)
        {
            Clear();
            Append(this, rhs.buffer, rhs.length);
            return *this;
        }

        void Clear()
        {
            length = 0;
            buffer[0] = '\0';
        }

        static void Append(FixedString* str, const char* text, uint64_t count);

        uint64_t length;    // 08
        char     buffer[N]; // 10
    };
}

// A pair of ids and two fixed strings, copied as a whole.
struct BnetEntryInfo
{
    uint32_t                id;     // 00
    uint32_t                type;   // 04
    bnet::FixedString<512>  name;   // 08
    bnet::FixedString<512>  value;  // 218
};

class BnetEntryOwner
{
public:
    void SetEntryInfo(const BnetEntryInfo& entryInfo);

    char          header[0x30];
    BnetEntryInfo info;  // 30
};

// src: reasoned name (the whole body is one assignment of the info record).
void BnetEntryOwner::SetEntryInfo(const BnetEntryInfo& entryInfo)
{
    info = entryInfo;
}
}   // namespace ns_bnet_Callback_SetStatus_FileChunk

// @f4 0x142620fb0
namespace ns_bnet_Callback_SetData_UgcPagedContentListResult {
// Move-assign a payload-and-destroyer pair into this object and release the
// pair the argument was holding. src: reasoned name (34 byte-identical copies)

struct Inner {
    void* object;                 // 0x00
    void (*destroy)(void*);       // 0x08
};

struct Outer {
    uint64_t unknown0;            // 0x00
    uint64_t unknown8;            // 0x08
    bool     hasValue;            // 0x10
    uint32_t unknown14;           // 0x14
    Inner inner;         // 0x18
};

void bnet_Callback_SetData_UgcPagedContentListResult(Outer* self, Inner* other)
{
    self->hasValue = true;

    Inner& mine = self->inner;
    void (*selfDestroy)(void*) = mine.destroy;
    void (*otherDestroy)(void*) = other->destroy;
    Inner* src = other;
    mine.destroy = otherDestroy;
    src->destroy = selfDestroy;

    void* selfObject = mine.object;
    void* otherObject = src->object;
    mine.object = otherObject;
    src->object = selfObject;

    if (src->destroy)
        src->destroy(src->object);
    src->object = 0;
}
}   // namespace ns_bnet_Callback_SetData_UgcPagedContentListResult

// @f4 0x142623b20
namespace ns_bnet_Callback_SetError_UgcPagedContentListResult {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void bnet_Callback_SetError_UgcPagedContentListResult(UnkObject* self, void* value) {
    self->unk28 = value;
}
}   // namespace ns_bnet_Callback_SetError_UgcPagedContentListResult

// @f4 0x142623ce0
namespace ns_bnet_Callback_SetStatus_UgcPagedContentListResult {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
};

void bnet_HttpResponseInfo_operator_assign(void*);

void bnet_Callback_SetStatus_UgcPagedContentListResult(Object* apArg1)
{
    bnet_HttpResponseInfo_operator_assign(&apArg1->m30);
}
}   // namespace ns_bnet_Callback_SetStatus_UgcPagedContentListResult

// @f4 0x142625050
namespace ns_bnet_Callback_SetData_Count {
// Move-assign a payload-and-destroyer pair into this object and release the
// pair the argument was holding. src: reasoned name (34 byte-identical copies)

struct Inner {
    void* object;                 // 0x00
    void (*destroy)(void*);       // 0x08
};

struct Outer {
    uint64_t unknown0;            // 0x00
    uint64_t unknown8;            // 0x08
    bool     hasValue;            // 0x10
    uint32_t unknown14;           // 0x14
    Inner inner;         // 0x18
};

void bnet_Callback_SetData_Count(Outer* self, Inner* other)
{
    self->hasValue = true;

    Inner& mine = self->inner;
    void (*selfDestroy)(void*) = mine.destroy;
    void (*otherDestroy)(void*) = other->destroy;
    Inner* src = other;
    mine.destroy = otherDestroy;
    src->destroy = selfDestroy;

    void* selfObject = mine.object;
    void* otherObject = src->object;
    mine.object = otherObject;
    src->object = selfObject;

    if (src->destroy)
        src->destroy(src->object);
    src->object = 0;
}
}   // namespace ns_bnet_Callback_SetData_Count

// @f4 0x1426266c0
// Answers the block's secondary link.
void* bnet_Callback_GetOperationId_Count(void** block)
{
    return block[1];
}

// @f4 0x142626730
namespace ns_bnet_Callback_GetStatus_Count {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
};

void* bnet_Callback_GetStatus_Count(UnkObject* self) {
    return &self->unk30;
}
}   // namespace ns_bnet_Callback_GetStatus_Count

// @f4 0x1426267d0
namespace ns_bnet_Callback_SetError_Count {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void bnet_Callback_SetError_Count(UnkObject* self, void* value) {
    self->unk28 = value;
}
}   // namespace ns_bnet_Callback_SetError_Count

// @f4 0x142626990
namespace ns_bnet_Callback_SetStatus_Count {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
};

void bnet_HttpResponseInfo_operator_assign(void*);

void bnet_Callback_SetStatus_Count(Object* apArg1)
{
    bnet_HttpResponseInfo_operator_assign(&apArg1->m30);
}
}   // namespace ns_bnet_Callback_SetStatus_Count

// @f4 0x142628710
// Answers the block's secondary link.
void* bnet_Callback_GetOperationId_UgcType(void** block)
{
    return block[1];
}

// @f4 0x142628740
namespace ns_bnet_Callback_bnet_UgcType_UploadStatus_bnet_HttpResponseInfo_GetStatus {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint8_t unk20;
};

void* bnet_Callback_bnet_UgcType_UploadStatus_bnet_HttpResponseInfo_GetStatus(UnkObject* self) {
    return &self->unk20;
}
}   // namespace ns_bnet_Callback_bnet_UgcType_UploadStatus_bnet_HttpResponseInfo_GetStatus

// @f4 0x1426289b0
namespace ns_bnet_Callback_bnet_UgcType_UploadStatus_bnet_HttpResponseInfo_SetError {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

void bnet_Callback_bnet_UgcType_UploadStatus_bnet_HttpResponseInfo_SetError(UnkObject* self, void* value) {
    self->unk18 = value;
}
}   // namespace ns_bnet_Callback_bnet_UgcType_UploadStatus_bnet_HttpResponseInfo_SetError

// @f4 0x142628b70
namespace ns_bnet_Callback_bnet_UgcType_UploadStatus_bnet_HttpResponseInfo_SetStatus {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

void bnet_HttpResponseInfo_operator_assign(void*);

void bnet_Callback_bnet_UgcType_UploadStatus_bnet_HttpResponseInfo_SetStatus(Object* apArg1)
{
    bnet_HttpResponseInfo_operator_assign(&apArg1->m20);
}
}   // namespace ns_bnet_Callback_bnet_UgcType_UploadStatus_bnet_HttpResponseInfo_SetStatus

// @f4 0x142629260
namespace ns_bnet_Callback_SetData_UniquePtr_UgcContent {
// Move-assign a payload-and-destroyer pair into this object and release the
// pair the argument was holding. src: reasoned name (34 byte-identical copies)

struct Inner {
    void* object;                 // 0x00
    void (*destroy)(void*);       // 0x08
};

struct Outer {
    uint64_t unknown0;            // 0x00
    uint64_t unknown8;            // 0x08
    bool     hasValue;            // 0x10
    uint32_t unknown14;           // 0x14
    Inner inner;         // 0x18
};

void bnet_Callback_SetData_UniquePtr_UgcContent(Outer* self, Inner* other)
{
    self->hasValue = true;

    Inner& mine = self->inner;
    void (*selfDestroy)(void*) = mine.destroy;
    void (*otherDestroy)(void*) = other->destroy;
    Inner* src = other;
    mine.destroy = otherDestroy;
    src->destroy = selfDestroy;

    void* selfObject = mine.object;
    void* otherObject = src->object;
    mine.object = otherObject;
    src->object = selfObject;

    if (src->destroy)
        src->destroy(src->object);
    src->object = 0;
}
}   // namespace ns_bnet_Callback_SetData_UniquePtr_UgcContent

// @f4 0x14262a100
namespace ns_bnet_Callback_SetError_UniquePtr_UgcContent {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void bnet_Callback_SetError_UniquePtr_UgcContent(UnkObject* self, void* value) {
    self->unk28 = value;
}
}   // namespace ns_bnet_Callback_SetError_UniquePtr_UgcContent

// @f4 0x14262a2c0
namespace ns_bnet_Callback_SetStatus_UniquePtr_UgcContent {
void* __cdecl bnet_HttpResponseInfo_operator_assign(void* destination, const void* source);

struct HttpRequestHolder {
    __int64 unk0;
    __int64 unk8;
    __int64 unk10;
    __int64 unk18;
    __int64 unk20;
    __int64 unk28;
    __int64 payload;
};

// src: reasoned forwarder to the payload copy at 0x1425fc200
void* __cdecl ForwardHttpRequestPayload(HttpRequestHolder* holder, const void* source)
{
    return bnet_HttpResponseInfo_operator_assign(&holder->payload, source);
}
}   // namespace ns_bnet_Callback_SetStatus_UniquePtr_UgcContent

// @f4 0x14262a3d0
namespace ns_bnet_Callback_SetData_UgcUploadDetails {
// Move-assign a payload-and-destroyer pair into this object and release the
// pair the argument was holding. src: reasoned name (34 byte-identical copies)

struct Inner {
    void* object;                 // 0x00
    void (*destroy)(void*);       // 0x08
};

struct Outer {
    uint64_t unknown0;            // 0x00
    uint64_t unknown8;            // 0x08
    bool     hasValue;            // 0x10
    uint32_t unknown14;           // 0x14
    Inner inner;         // 0x18
};

void bnet_Callback_SetData_UgcUploadDetails(Outer* self, Inner* other)
{
    self->hasValue = true;

    Inner& mine = self->inner;
    void (*selfDestroy)(void*) = mine.destroy;
    void (*otherDestroy)(void*) = other->destroy;
    Inner* src = other;
    mine.destroy = otherDestroy;
    src->destroy = selfDestroy;

    void* selfObject = mine.object;
    void* otherObject = src->object;
    mine.object = otherObject;
    src->object = selfObject;

    if (src->destroy)
        src->destroy(src->object);
    src->object = 0;
}
}   // namespace ns_bnet_Callback_SetData_UgcUploadDetails

// @f4 0x14262ae30
// Answers the block's secondary link.
void* bnet_Callback_GetOperationId_UgcUploadDetails(void** block)
{
    return block[1];
}

// @f4 0x14262af80
namespace ns_bnet_Callback_GetStatus_UgcUploadDetails {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
};

void* bnet_Callback_GetStatus_UgcUploadDetails(UnkObject* self) {
    return &self->unk30;
}
}   // namespace ns_bnet_Callback_GetStatus_UgcUploadDetails

// @f4 0x14262afd0
namespace ns_bnet_Callback_SetError_UgcUploadDetails {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void bnet_Callback_SetError_UgcUploadDetails(UnkObject* self, void* value) {
    self->unk28 = value;
}
}   // namespace ns_bnet_Callback_SetError_UgcUploadDetails

// @f4 0x14262b190
namespace ns_bnet_Callback_SetStatus_UgcUploadDetails {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
};

void bnet_HttpResponseInfo_operator_assign(void*);

void bnet_Callback_SetStatus_UgcUploadDetails(Object* apArg1)
{
    bnet_HttpResponseInfo_operator_assign(&apArg1->m30);
}
}   // namespace ns_bnet_Callback_SetStatus_UgcUploadDetails

// @f4 0x14262b930
namespace ns_bnet_Callback_SetData_UgcCreationResult {
// Move-assign a payload-and-destroyer pair into this object and release the
// pair the argument was holding. src: reasoned name (34 byte-identical copies)

struct Inner {
    void* object;                 // 0x00
    void (*destroy)(void*);       // 0x08
};

struct Outer {
    uint64_t unknown0;            // 0x00
    uint64_t unknown8;            // 0x08
    bool     hasValue;            // 0x10
    uint32_t unknown14;           // 0x14
    Inner inner;         // 0x18
};

void bnet_Callback_SetData_UgcCreationResult(Outer* self, Inner* other)
{
    self->hasValue = true;

    Inner& mine = self->inner;
    void (*selfDestroy)(void*) = mine.destroy;
    void (*otherDestroy)(void*) = other->destroy;
    Inner* src = other;
    mine.destroy = otherDestroy;
    src->destroy = selfDestroy;

    void* selfObject = mine.object;
    void* otherObject = src->object;
    mine.object = otherObject;
    src->object = selfObject;

    if (src->destroy)
        src->destroy(src->object);
    src->object = 0;
}
}   // namespace ns_bnet_Callback_SetData_UgcCreationResult

// @f4 0x14262d120
namespace ns_bnet_Callback_SetError_UgcCreationResult {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void bnet_Callback_SetError_UgcCreationResult(UnkObject* self, void* value) {
    self->unk28 = value;
}
}   // namespace ns_bnet_Callback_SetError_UgcCreationResult

// @f4 0x14262d2e0
namespace ns_bnet_Callback_SetStatus_UgcCreationResult {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
};

void bnet_HttpResponseInfo_operator_assign(void*);

void bnet_Callback_SetStatus_UgcCreationResult(Object* apArg1)
{
    bnet_HttpResponseInfo_operator_assign(&apArg1->m30);
}
}   // namespace ns_bnet_Callback_SetStatus_UgcCreationResult

// @f4 0x14262e3c0
namespace ns_bnet_Callback_SetData_UgcContent_25 {
struct ExchangeState
{
    unsigned char pad00[0x10];
    uint8_t flag10;
    unsigned char pad11[0x07];
    void* value18;
    void* value20;
};

struct ExchangeOther
{
    void* value00;
    void* deleter08;
};

// src: reasoned name (no PDB entry for 0x1426dbf10)
void bnet_Callback_SetData_UgcContent_25(ExchangeState* state, ExchangeOther* other)
{
    state->flag10 = 1;

    void* temp20;
    temp20 = (&other->deleter08)[0];
    void* __restrict old20 = (&state->value20)[0];
    (&state->value20)[0] = temp20;
    (&other->deleter08)[0] = old20;

    void* __restrict old18;
    old18 = (&state->value18)[0];
    auto t1 = other->value00;
    (&state->value18)[0] = (t1);
    void* deleter;
    deleter = (&other->deleter08)[0];
    (&other->value00)[0] = old18;

    if (deleter)
        reinterpret_cast<void (*)(void*)>(deleter)(old18);

    other->value00 = nullptr;
}
}   // namespace ns_bnet_Callback_SetData_UgcContent_25

// @f4 0x14262eb70
namespace ns_bnet_Callback_SetError_UgcContent_25 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void bnet_Callback_SetError_UgcContent_25(UnkObject* self, void* value) {
    self->unk28 = value;
}
}   // namespace ns_bnet_Callback_SetError_UgcContent_25

// @f4 0x14262ed30
namespace ns_bnet_Callback_SetStatus_UgcContent_25 {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
};

void bnet_HttpResponseInfo_operator_assign(void*);

void bnet_Callback_SetStatus_UgcContent(Object* apArg1)
{
    bnet_HttpResponseInfo_operator_assign(&apArg1->m30);
}
}   // namespace ns_bnet_Callback_SetStatus_UgcContent_25

// @f4 0x14262f120
namespace ns_bnet_Callback_SetData_UgcListCategoriesResult {
struct MovePair {
    void* ptr;
    void (*fn)(void*);

    void swap_with(MovePair& other) {
        void (*t_fn)(void*) = other.fn;
        other.fn = fn;
        fn = t_fn;
        void* t_ptr = other.ptr;
        other.ptr = ptr;
        ptr = t_ptr;
    }
};

struct Target {
    uint64_t unk00;
    uint64_t unk08;
    bool flag;
    MovePair pair;

    void bnet_Callback_SetData_UgcListCategoriesResult(MovePair* other);
};

// src: reasoned name (swaps callback pair and invokes old callback)
void Target::bnet_Callback_SetData_UgcListCategoriesResult(MovePair* other) {
    flag = true;
    other->swap_with(pair);
    if (other->fn) {
        other->fn(other->ptr);
    }
    other->ptr = 0;
}
}   // namespace ns_bnet_Callback_SetData_UgcListCategoriesResult

// @f4 0x1426303e0
namespace ns_bnet_Callback_SetError_UgcListCategoriesResult {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void bnet_Callback_SetError_UgcListCategoriesResult(UnkObject* self, void* value) {
    self->unk28 = value;
}
}   // namespace ns_bnet_Callback_SetError_UgcListCategoriesResult

// @f4 0x1426305a0
namespace ns_bnet_Callback_SetStatus_UgcListCategoriesResult {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
};

void bnet_HttpResponseInfo_operator_assign(void*);

void bnet_Callback_SetStatus_UgcListCategoriesResult(Object* apArg1)
{
    bnet_HttpResponseInfo_operator_assign(&apArg1->m30);
}
}   // namespace ns_bnet_Callback_SetStatus_UgcListCategoriesResult

// @f4 0x142631380
namespace ns_bnet_Callback_SetData_32_16 {
struct MovePair {
    void* ptr;
    void (*fn)(void*);

    void swap_with(MovePair& other) {
        void (*t_fn)(void*) = other.fn;
        other.fn = fn;
        fn = t_fn;
        void* t_ptr = other.ptr;
        other.ptr = ptr;
        ptr = t_ptr;
    }
};

struct Target {
    uint64_t unk00;
    uint64_t unk08;
    bool flag;
    MovePair pair;

    void bnet_Callback_SetData_32_16(MovePair* other);
};

// src: reasoned name (swaps callback pair and invokes old callback)
void Target::bnet_Callback_SetData_32_16(MovePair* other) {
    flag = true;
    other->swap_with(pair);
    if (other->fn) {
        other->fn(other->ptr);
    }
    other->ptr = 0;
}
}   // namespace ns_bnet_Callback_SetData_32_16

// @f4 0x142632650
// Answers the block's secondary link.
void* bnet_Callback_GetOperationId_32_16(void** block)
{
    return block[1];
}

// @f4 0x1426326a0
namespace ns_bnet_Callback_GetStatus_32_16 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
};

void* bnet_Callback_GetStatus_32_16(UnkObject* self) {
    return &self->unk30;
}
}   // namespace ns_bnet_Callback_GetStatus_32_16

// @f4 0x142632720
namespace ns_bnet_Callback_SetError_32_16 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void bnet_Callback_SetError_32_16(UnkObject* self, void* value) {
    self->unk28 = value;
}
}   // namespace ns_bnet_Callback_SetError_32_16

// @f4 0x1426328e0
namespace ns_bnet_Callback_SetStatus_32_16 {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
};

void bnet_HttpResponseInfo_operator_assign(void*);

void bnet_Callback_SetStatus_32_16(Object* apArg1)
{
    bnet_HttpResponseInfo_operator_assign(&apArg1->m30);
}
}   // namespace ns_bnet_Callback_SetStatus_32_16

// @f4 0x142633660
namespace ns_bnet_Callback_SetData_Platform {
struct MovePair {
    void* ptr;
    void (*fn)(void*);

    void swap_with(MovePair& other) {
        void (*t_fn)(void*) = other.fn;
        other.fn = fn;
        fn = t_fn;
        void* t_ptr = other.ptr;
        other.ptr = ptr;
        ptr = t_ptr;
    }
};

struct Target {
    uint64_t unk00;
    uint64_t unk08;
    bool flag;
    MovePair pair;

    void bnet_Callback_SetData_Platform(MovePair* other);
};

// src: reasoned name (swaps callback pair and invokes old callback)
void Target::bnet_Callback_SetData_Platform(MovePair* other) {
    flag = true;
    other->swap_with(pair);
    if (other->fn) {
        other->fn(other->ptr);
    }
    other->ptr = 0;
}
}   // namespace ns_bnet_Callback_SetData_Platform

// @f4 0x1426343b0
// Answers the block's secondary link.
void* bnet_Callback_GetOperationId_Platform(void** block)
{
    return block[1];
}

// @f4 0x142634400
namespace ns_bnet_Callback_GetStatus_Platform {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
};

void* bnet_Callback_GetStatus_Platform(UnkObject* self) {
    return &self->unk30;
}
}   // namespace ns_bnet_Callback_GetStatus_Platform

// @f4 0x1426345f0
namespace ns_bnet_Callback_SetError_Platform {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void bnet_Callback_SetError_Platform(UnkObject* self, void* value) {
    self->unk28 = value;
}
}   // namespace ns_bnet_Callback_SetError_Platform

// @f4 0x1426347b0
namespace ns_bnet_Callback_SetStatus_Platform {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
};

void bnet_HttpResponseInfo_operator_assign(void*);

void bnet_Callback_SetStatus_Platform(Object* apArg1)
{
    bnet_HttpResponseInfo_operator_assign(&apArg1->m30);
}
}   // namespace ns_bnet_Callback_SetStatus_Platform

// @f4 0x142634ee0
namespace ns_bnet_Callback_SetData_128_8 {
struct MovePair {
    void* ptr;
    void (*fn)(void*);

    void swap_with(MovePair& other) {
        void (*t_fn)(void*) = other.fn;
        other.fn = fn;
        fn = t_fn;
        void* t_ptr = other.ptr;
        other.ptr = ptr;
        ptr = t_ptr;
    }
};

struct Target {
    uint64_t unk00;
    uint64_t unk08;
    bool flag;
    MovePair pair;

    void bnet_Callback_SetData_128_8(MovePair* other);
};

// src: reasoned name (swaps callback pair and invokes old callback)
void Target::bnet_Callback_SetData_128_8(MovePair* other) {
    flag = true;
    other->swap_with(pair);
    if (other->fn) {
        other->fn(other->ptr);
    }
    other->ptr = 0;
}
}   // namespace ns_bnet_Callback_SetData_128_8

// @f4 0x142636300
// Answers the block's secondary link.
void* bnet_Callback_GetOperationId_128_8(void** block)
{
    return block[1];
}

// @f4 0x142636350
namespace ns_bnet_Callback_GetStatus_128_8 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
};

void* bnet_Callback_GetStatus_128_8(UnkObject* self) {
    return &self->unk30;
}
}   // namespace ns_bnet_Callback_GetStatus_128_8

// @f4 0x1426363c0
namespace ns_bnet_Callback_SetError_128_8 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void bnet_Callback_SetError_128_8(UnkObject* self, void* value) {
    self->unk28 = value;
}
}   // namespace ns_bnet_Callback_SetError_128_8

// @f4 0x142636580
namespace ns_bnet_Callback_SetStatus_128_8 {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
};

void bnet_HttpResponseInfo_operator_assign(void*);

void bnet_Callback_SetStatus_128_8(Object* apArg1)
{
    bnet_HttpResponseInfo_operator_assign(&apArg1->m30);
}
}   // namespace ns_bnet_Callback_SetStatus_128_8

// @f4 0x1426370c0
namespace ns_bnet_Callback_SetData_UgcAuthor {
struct MovePair {
    void* ptr;
    void (*fn)(void*);

    void swap_with(MovePair& other) {
        void (*t_fn)(void*) = other.fn;
        other.fn = fn;
        fn = t_fn;
        void* t_ptr = other.ptr;
        other.ptr = ptr;
        ptr = t_ptr;
    }
};

struct Target {
    uint64_t unk00;
    uint64_t unk08;
    bool flag;
    MovePair pair;

    void bnet_Callback_SetData_UgcAuthor(MovePair* other);
};

// src: reasoned name (swaps callback pair and invokes old callback)
void Target::bnet_Callback_SetData_UgcAuthor(MovePair* other) {
    flag = true;
    other->swap_with(pair);
    if (other->fn) {
        other->fn(other->ptr);
    }
    other->ptr = 0;
}
}   // namespace ns_bnet_Callback_SetData_UgcAuthor

// @f4 0x142637cb0
// Answers the block's secondary link.
void* bnet_Callback_GetOperationId_UgcAuthor(void** block)
{
    return block[1];
}

// @f4 0x142637d00
namespace ns_bnet_Callback_GetStatus_UgcAuthor {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
};

void* bnet_Callback_GetStatus_UgcAuthor(UnkObject* self) {
    return &self->unk30;
}
}   // namespace ns_bnet_Callback_GetStatus_UgcAuthor

// @f4 0x142637d60
namespace ns_bnet_Callback_SetError_UgcAuthor {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void bnet_Callback_SetError_UgcAuthor(UnkObject* self, void* value) {
    self->unk28 = value;
}
}   // namespace ns_bnet_Callback_SetError_UgcAuthor

// @f4 0x142637f20
namespace ns_bnet_Callback_SetStatus_UgcAuthor {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
};

void bnet_HttpResponseInfo_operator_assign(void*);

void bnet_Callback_SetStatus_UgcAuthor(Object* apArg1)
{
    bnet_HttpResponseInfo_operator_assign(&apArg1->m30);
}
}   // namespace ns_bnet_Callback_SetStatus_UgcAuthor

// @f4 0x142638320
namespace ns_bnet_Callback_SetData_UgcNotification {
struct MovePair {
    void* ptr;
    void (*fn)(void*);

    void swap_with(MovePair& other) {
        void (*t_fn)(void*) = other.fn;
        other.fn = fn;
        fn = t_fn;
        void* t_ptr = other.ptr;
        other.ptr = ptr;
        ptr = t_ptr;
    }
};

struct Target {
    uint64_t unk00;
    uint64_t unk08;
    bool flag;
    MovePair pair;

    void bnet_Callback_SetData_UgcNotification(MovePair* other);
};

// src: reasoned name (swaps callback pair and invokes old callback)
void Target::bnet_Callback_SetData_UgcNotification(MovePair* other) {
    flag = true;
    other->swap_with(pair);
    if (other->fn) {
        other->fn(other->ptr);
    }
    other->ptr = 0;
}
}   // namespace ns_bnet_Callback_SetData_UgcNotification

// @f4 0x1426390f0
struct StorageView
{
    const void* owner;
    void* data;

    void* bnet_Callback_GetOperationId_UgcNotification() const;
};

void* StorageView::bnet_Callback_GetOperationId_UgcNotification() const
{
    return data;
}

// @f4 0x142639240
namespace ns_bnet_Callback_GetStatus_UgcNotification {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
};

void* bnet_Callback_GetStatus_UgcNotification(UnkObject* self) {
    return &self->unk30;
}
}   // namespace ns_bnet_Callback_GetStatus_UgcNotification

// @f4 0x1426392a0
namespace ns_bnet_Callback_SetError_UgcNotification {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void bnet_Callback_SetError_UgcNotification(UnkObject* self, void* value) {
    self->unk28 = value;
}
}   // namespace ns_bnet_Callback_SetError_UgcNotification

// @f4 0x142639460
namespace ns_bnet_Callback_SetStatus_UgcNotification {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
};

void bnet_HttpResponseInfo_operator_assign(void*);

void bnet_Callback_SetStatus_UgcNotification(Object* apArg1)
{
    bnet_HttpResponseInfo_operator_assign(&apArg1->m30);
}
}   // namespace ns_bnet_Callback_SetStatus_UgcNotification

// @f4 0x142639900
namespace ns_bnet_Callback_SetData_10_16 {
typedef void (*Callback)(void*);

struct Guard
{
    Callback first;
    Callback second;
    Guard() : first(NULL), second(NULL) {}

    ~Guard()
    {
        if (second != NULL)
            second(NULL);
    }
};

struct Object
{
    uint8_t unknown000[0x10];
    uint8_t flag010;
    uint8_t unknown011[0x7];
    Callback unknown018;
    Callback unknown020;
};

struct Entry
{
    Callback unknown000;
    Callback unknown008;
};

void bnet_Callback_SetData_10_16(Object* object, Entry* entry)
{
    object->flag010 = 1;
    Callback newFirst = entry->unknown000;
    Callback newSecond = entry->unknown008;
    entry->unknown000 = NULL;
    entry->unknown008 = NULL;
    Guard guard;
    Callback oldSecond = object->unknown020;
    object->unknown020 = newSecond;
    guard.second = oldSecond;
    Callback oldFirst = object->unknown018;
    object->unknown018 = newFirst;
    guard.first = oldFirst;
    if (guard.second != NULL)
        guard.second(guard.first);
}
}   // namespace ns_bnet_Callback_SetData_10_16

// @f4 0x14263bed0
namespace ns_bnet_Callback_SetError_10_16 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void bnet_Callback_SetError_10_16(UnkObject* self, void* value) {
    self->unk28 = value;
}
}   // namespace ns_bnet_Callback_SetError_10_16

// @f4 0x14263c090
namespace ns_bnet_Callback_SetStatus_10_16 {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
};

void bnet_HttpResponseInfo_operator_assign(void*);

void bnet_Callback_SetStatus_10_16(Object* apArg1)
{
    bnet_HttpResponseInfo_operator_assign(&apArg1->m30);
}
}   // namespace ns_bnet_Callback_SetStatus_10_16

// @f4 0x14263f290
// Answers the block's secondary link.
void* bnet_Callback_bnet_UgcReleaseNote_bnet_HttpResponseInfo_GetOperationId(void** block)
{
    return block[1];
}

// @f4 0x14263f2c0
namespace ns_bnet_Callback_bnet_UgcReleaseNote_bnet_HttpResponseInfo_GetStatus {
struct Obj { char m_pad[1]; };
Obj* bnet_Callback_bnet_UgcReleaseNote_bnet_HttpResponseInfo_GetStatus(Obj* self) { return (Obj*)(self + 0x350); }
}   // namespace ns_bnet_Callback_bnet_UgcReleaseNote_bnet_HttpResponseInfo_GetStatus

// @f4 0x14263f310
namespace ns_bnet_Callback_bnet_UgcReleaseNote_bnet_HttpResponseInfo_SetError {
struct Obj {
    char m_pad_0x0[0x348];
    void* m_value;
};

void bnet_Callback_bnet_UgcReleaseNote_bnet_HttpResponseInfo_SetError(Obj* self, void* v) { self->m_value = v; }
}   // namespace ns_bnet_Callback_bnet_UgcReleaseNote_bnet_HttpResponseInfo_SetError

// @f4 0x14263f4e0
namespace ns_bnet_Callback_bnet_UgcReleaseNote_bnet_HttpResponseInfo_SetStatus {
struct Object;

struct Object
{
    uint8_t pad0[0x350];
    unsigned char m350; // +0x350
};

void bnet_HttpResponseInfo_operator_assign(void*);

void bnet_Callback_bnet_UgcReleaseNote_bnet_HttpResponseInfo_SetStatus(Object* apArg1)
{
    bnet_HttpResponseInfo_operator_assign(&apArg1->m350);
}
}   // namespace ns_bnet_Callback_bnet_UgcReleaseNote_bnet_HttpResponseInfo_SetStatus

// @f4 0x14264ce10
namespace ns_bnet_Callback_bool_bnet_HttpResponseInfo_SetError {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

void bnet_Callback_bool_bnet_HttpResponseInfo_SetError(UnkObject* self, void* value) {
    self->unk18 = value;
}
}   // namespace ns_bnet_Callback_bool_bnet_HttpResponseInfo_SetError

// @f4 0x14264cfd0
namespace ns_bnet_Callback_bool_bnet_HttpResponseInfo_SetStatus {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

void bnet_HttpResponseInfo_operator_assign(void*);

void bnet_Callback_bool_bnet_HttpResponseInfo_SetStatus(Object* apArg1)
{
    bnet_HttpResponseInfo_operator_assign(&apArg1->m20);
}
}   // namespace ns_bnet_Callback_bool_bnet_HttpResponseInfo_SetStatus

// @f4 0x14264d990
namespace ns_bnet_Callback_SetData_LegalDocument {
struct MovePair {
    void* ptr;
    void (*fn)(void*);

    void swap_with(MovePair& other) {
        void (*t_fn)(void*) = other.fn;
        other.fn = fn;
        fn = t_fn;
        void* t_ptr = other.ptr;
        other.ptr = ptr;
        ptr = t_ptr;
    }
};

struct Target {
    uint64_t unk00;
    uint64_t unk08;
    bool flag;
    MovePair pair;

    void bnet_Callback_SetData_LegalDocument(MovePair* other);
};

// src: reasoned name (swaps callback pair and invokes old callback)
void Target::bnet_Callback_SetData_LegalDocument(MovePair* other) {
    flag = true;
    other->swap_with(pair);
    if (other->fn) {
        other->fn(other->ptr);
    }
    other->ptr = 0;
}
}   // namespace ns_bnet_Callback_SetData_LegalDocument

// @f4 0x14264f7f0
namespace ns_bnet_Callback_SetStatus_UniquePtr_FixedVector_LegalDocument {
// A string in a fixed buffer: its length, then the characters.  src: reasoned name
struct FixedString;

// Replaces the string's contents with the given characters.  src: reasoned name
void bnet_impl_detail_FixedString_Append_char_512_0_uint64(FixedString* string, const char* text, size_t length);

// src: reasoned name
struct FixedString {
    void InitFrom(const FixedString& other)
    {
        length = 0;
        text[0] = 0;
        bnet_impl_detail_FixedString_Append_char_512_0_uint64(this, other.text, other.length);
    }

    char unknown000[8];
    size_t length;
    char text[0x200];
};


// A pair of ids with two strings.  src: reasoned name
struct EntryInfo {
    uint32_t first;
    uint32_t second;
    FixedString name;
    FixedString value;
};

// An object holding a copy of an entry.  src: reasoned name
struct EntryHolder {
    char unknown000[0x30];
    EntryInfo info;

    void bnet_Callback_SetStatus_UniquePtr_FixedVector_LegalDocument(const EntryInfo* source);
};

// Copies the entry in.
void EntryHolder::bnet_Callback_SetStatus_UniquePtr_FixedVector_LegalDocument(const EntryInfo* source)
{
    info.first = source->first;
    info.second = source->second;
    info.name.InitFrom(source->name);
    info.value.InitFrom(source->value);
}
}   // namespace ns_bnet_Callback_SetStatus_UniquePtr_FixedVector_LegalDocument

// @f4 0x14264fcf0
namespace ns_bnet_Callback_SetData_AccountLinkingResult {
struct MovePair {
    void* ptr;
    void (*fn)(void*);

    void swap_with(MovePair& other) {
        void (*t_fn)(void*) = other.fn;
        other.fn = fn;
        fn = t_fn;
        void* t_ptr = other.ptr;
        other.ptr = ptr;
        ptr = t_ptr;
    }
};

struct Target {
    uint64_t unk00;
    uint64_t unk08;
    bool flag;
    MovePair pair;

    void bnet_Callback_SetData_AccountLinkingResult(MovePair* other);
};

// src: reasoned name (swaps callback pair and invokes old callback)
void Target::bnet_Callback_SetData_AccountLinkingResult(MovePair* other) {
    flag = true;
    other->swap_with(pair);
    if (other->fn) {
        other->fn(other->ptr);
    }
    other->ptr = 0;
}
}   // namespace ns_bnet_Callback_SetData_AccountLinkingResult

// @f4 0x1426511b0
namespace ns_bnet_Callback_SetStatus_AccountLinkingResult {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
};

void bnet_HttpResponseInfo_operator_assign(void*);

void bnet_Callback_SetStatus_AccountLinkingResult(Object* apArg1)
{
    bnet_HttpResponseInfo_operator_assign(&apArg1->m30);
}
}   // namespace ns_bnet_Callback_SetStatus_AccountLinkingResult

// @f4 0x142651470
namespace ns_bnet_Callback_DefaultData_BeamUserData {
// src: placeholder name bnet_Callback_DefaultData_BeamUserData (no PDB entry for this address)
// A Bethesda.net callback object's reset of its owning pointer (custom deleter): move the pointer and its
// deleter into a local, release the pointer through the deleter, and let the local's destructor run the
// deleter once more on the now-null pointer.
struct DeleterPtrStub {
	void *ptr;
	void (*deleter)(void *);

	DeleterPtrStub() : ptr(0), deleter(0) {}
	~DeleterPtrStub()
	{
		if (deleter) {
			deleter(ptr);
		}
	}
	void reset()
	{
		if (deleter) {
			deleter(ptr);
		}
		ptr = 0;
	}
};

template <class T>
inline T Take(T &slot)
{
	T taken = slot;
	slot = 0;
	return taken;
}

struct CallbackStub {
	char pad[0x18];
	DeleterPtrStub owned;
};

void bnet_Callback_DefaultData_BeamUserData(CallbackStub *self)
{
	DeleterPtrStub local;
	local.deleter = Take(self->owned.deleter);
	local.ptr = Take(self->owned.ptr);
	local.reset();
}
}   // namespace ns_bnet_Callback_DefaultData_BeamUserData

// @f4 0x1426527a0
namespace ns_bnet_Callback_dtor_BeamUserData {

struct Callback : public CallbackBase {
    virtual ~Callback();
};

// src: PDB 1.10.155
Callback::~Callback() {
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace ns_bnet_Callback_dtor_BeamUserData

// @f4 0x142652f90
namespace ns_bnet_Callback_BaseClone_BeamUserData {
// src: PC_PDB_2019 0x142652f90

namespace bnet
{
    template <typename T>
    class UniquePtr
    {
    public:
        T* ptr;
        void (*deleter)(void*);

        template <typename U>
        UniquePtr(UniquePtr<U>&& o) : ptr(o.ptr), deleter(o.deleter)
        {
            o.ptr = nullptr;
            o.deleter = nullptr;
        }

        ~UniquePtr()
        {
            if (deleter) {
                deleter(ptr);
            }
        }
    };

    class BaseCallback
    {
    public:
        virtual ~BaseCallback();
        virtual void V1();
        virtual void V2();
        virtual UniquePtr<BaseCallback> BaseClone() const;
    };
}

class Callback : public bnet::BaseCallback
{
public:
    virtual bnet::UniquePtr<Callback> Clone() const = 0;
    bnet::UniquePtr<bnet::BaseCallback> BaseClone() const;
};

bnet::UniquePtr<bnet::BaseCallback> Callback::BaseClone() const
{
    return Clone();
}
}   // namespace ns_bnet_Callback_BaseClone_BeamUserData

// @f4 0x142653240
// A block whose fifth pointer slot sits at offset 0x28.
struct OwnedBlockH {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
};

// Returns the block's pointer field at 0x28.
void* bnet_Callback_GetError_BeamUserData(OwnedBlockH* self)
{
    return self->unk28;
}

// @f4 0x142653250
// Answers the block's secondary link.
void* bnet_Callback_GetOperationId_BeamUserData(void** block)
{
    return block[1];
}

// @f4 0x142653310
struct QueryResult;
struct QueryRequest;
struct QueryOptions;

struct QueryProvider
{
    virtual void Destroy();
    virtual void Start();
    virtual void Cancel();
    virtual void Reset();
    virtual void Query(QueryResult* result, const QueryRequest& request,
                       const QueryOptions& options, uint32_t flags);

    QueryResult* bnet_Callback_MakePtr_BeamUserData(QueryResult* result, const QueryRequest& request, const QueryOptions& options);
};

QueryResult* QueryProvider::bnet_Callback_MakePtr_BeamUserData(QueryResult* result, const QueryRequest& request, const QueryOptions& options)
{
    Query(result, request, options, 0);
    return result;
}

// @f4 0x1426533f0
namespace ns_bnet_Callback_MoveData_BeamUserData {
// src: placeholder name bnet_Callback_MoveData_BeamUserData (no PDB entry for this address)
// A Bethesda.net callback object's data accessor: when no data has been set it first clears the owning pointer
// (pointer and custom deleter moved into a local, released through the deleter, destructor runs it once more on
// null), then returns a reference to the owned pointer.
struct DeleterPtrStub {
	void *ptr;
	void (*deleter)(void *);

	DeleterPtrStub() : ptr(0), deleter(0) {}
	~DeleterPtrStub()
	{
		if (deleter) {
			deleter(ptr);
		}
	}
	void reset()
	{
		if (deleter) {
			deleter(ptr);
		}
		ptr = 0;
	}
};

template <class T>
inline T Take(T &slot)
{
	T taken = slot;
	slot = 0;
	return taken;
}

struct CallbackStub {
	char pad[0x10];
	bool dataSet;
	char pad2[7];
	DeleterPtrStub owned;
};

DeleterPtrStub *bnet_Callback_MoveData_BeamUserData(CallbackStub *self)
{
	if (!self->dataSet) {
		DeleterPtrStub local;
		local.deleter = Take(self->owned.deleter);
		local.ptr = Take(self->owned.ptr);
		local.reset();
	}
	return &self->owned;
}
}   // namespace ns_bnet_Callback_MoveData_BeamUserData

// @f4 0x142656100
namespace ns_bnet_Callback_bool_bnet_HttpResponseInfo_SetData_bool {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x10];
	unsigned char u10;
	unsigned char u11;
};

struct Arg1
{
	unsigned char u0;
};

void bnet_Callback_bool_bnet_HttpResponseInfo_SetData_bool(Object* apThis, Arg1* apArg1)
{
	apThis->u10 = 1;
	unsigned char v0 = apArg1->u0;
	apThis->u11 = (unsigned char)v0;
}
}   // namespace ns_bnet_Callback_bool_bnet_HttpResponseInfo_SetData_bool

// @f4 0x142656710
namespace ns_bnet_Callback_DefaultData_BeamAuthResult {
// src: placeholder name bnet_Callback_DefaultData_BeamAuthResult (no PDB entry for this address)
// A Bethesda.net callback object's reset of its owning pointer (custom deleter): move the pointer and its
// deleter into a local, release the pointer through the deleter, and let the local's destructor run the
// deleter once more on the now-null pointer.
struct DeleterPtrStub {
	void *ptr;
	void (*deleter)(void *);

	DeleterPtrStub() : ptr(0), deleter(0) {}
	~DeleterPtrStub()
	{
		if (deleter) {
			deleter(ptr);
		}
	}
	void reset()
	{
		if (deleter) {
			deleter(ptr);
		}
		ptr = 0;
	}
};

template <class T>
inline T Take(T &slot)
{
	T taken = slot;
	slot = 0;
	return taken;
}

struct CallbackStub {
	char pad[0x18];
	DeleterPtrStub owned;
};

void bnet_Callback_DefaultData_BeamAuthResult(CallbackStub *self)
{
	DeleterPtrStub local;
	local.deleter = Take(self->owned.deleter);
	local.ptr = Take(self->owned.ptr);
	local.reset();
}
}   // namespace ns_bnet_Callback_DefaultData_BeamAuthResult

// @f4 0x142657610
namespace ns_bnet_Callback_dtor_BeamAuthResult {

struct Callback : public CallbackBase {
    virtual ~Callback();
};

// src: PDB 1.10.155
Callback::~Callback() {
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace ns_bnet_Callback_dtor_BeamAuthResult

// @f4 0x1426579a0
namespace ns_bnet_Callback_BaseClone_BeamAuthResult {
// src: PC_PDB_2019 0x1426579a0

namespace bnet
{
    template <typename T>
    class UniquePtr
    {
    public:
        T* ptr;
        void (*deleter)(void*);

        template <typename U>
        UniquePtr(UniquePtr<U>&& o) : ptr(o.ptr), deleter(o.deleter)
        {
            o.ptr = nullptr;
            o.deleter = nullptr;
        }

        ~UniquePtr()
        {
            if (deleter) {
                deleter(ptr);
            }
        }
    };

    class BaseCallback
    {
    public:
        virtual ~BaseCallback();
        virtual void V1();
        virtual void V2();
        virtual UniquePtr<BaseCallback> BaseClone() const;
    };
}

class Callback : public bnet::BaseCallback
{
public:
    virtual bnet::UniquePtr<Callback> Clone() const = 0;
    bnet::UniquePtr<bnet::BaseCallback> BaseClone() const;
};

bnet::UniquePtr<bnet::BaseCallback> Callback::BaseClone() const
{
    return Clone();
}
}   // namespace ns_bnet_Callback_BaseClone_BeamAuthResult

// @f4 0x142657bc0
// The block whose pointer field at offset 0x28 this accessor reads.
struct OwnedBlockI {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
};

// Returns the pointer stored at offset 0x28 of the block.
void* bnet_Callback_GetError_BeamAuthResult(OwnedBlockI* self)
{
    return self->unk28;
}

// @f4 0x142657bd0
// Answers the block's secondary link.
void* bnet_Callback_GetOperationId_BeamAuthResult(void** block)
{
    return block[1];
}

// @f4 0x142657be0
namespace ns_bnet_Callback_GetStatus_BeamAuthResult {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
};

void* bnet_Callback_GetStatus_BeamAuthResult(UnkObject* self) {
    return &self->unk30;
}
}   // namespace ns_bnet_Callback_GetStatus_BeamAuthResult

// @f4 0x142657bf0
namespace ns_bnet_Callback_MakePtr_BeamAuthResult {
// bnet_Callback_MakePtr_BeamAuthResult: virtual function 4 with its last argument 0, returning its result by value.
// src: reasoned (name unknown)
struct Result {
    Result();
    Result(const Result& a_other);

    uint64_t unk00;  // 00
};

class Object {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual Result Unk04(void* a_arg1, void* a_arg2, uint32_t a_arg3);  // 20

    Result bnet_Callback_MakePtr_BeamAuthResult(void* a_arg1, void* a_arg2);
};

Result Object::bnet_Callback_MakePtr_BeamAuthResult(void* a_arg1, void* a_arg2)
{
    return Unk04(a_arg1, a_arg2, 0);
}
}   // namespace ns_bnet_Callback_MakePtr_BeamAuthResult

// @f4 0x142657cd0
namespace ns_bnet_Callback_MoveData_BeamAuthResult {
// src: placeholder name bnet_Callback_MoveData_BeamAuthResult (no PDB entry for this address)
// A Bethesda.net callback object's data accessor: when no data has been set it first clears the owning pointer
// (pointer and custom deleter moved into a local, released through the deleter, destructor runs it once more on
// null), then returns a reference to the owned pointer.
struct DeleterPtrStub {
	void *ptr;
	void (*deleter)(void *);

	DeleterPtrStub() : ptr(0), deleter(0) {}
	~DeleterPtrStub()
	{
		if (deleter) {
			deleter(ptr);
		}
	}
	void reset()
	{
		if (deleter) {
			deleter(ptr);
		}
		ptr = 0;
	}
};

template <class T>
inline T Take(T &slot)
{
	T taken = slot;
	slot = 0;
	return taken;
}

struct CallbackStub {
	char pad[0x10];
	bool dataSet;
	char pad2[7];
	DeleterPtrStub owned;
};

DeleterPtrStub *bnet_Callback_MoveData_BeamAuthResult(CallbackStub *self)
{
	if (!self->dataSet) {
		DeleterPtrStub local;
		local.deleter = Take(self->owned.deleter);
		local.ptr = Take(self->owned.ptr);
		local.reset();
	}
	return &self->owned;
}
}   // namespace ns_bnet_Callback_MoveData_BeamAuthResult

// @f4 0x14265ae50
namespace ns_bnet_Callback_DefaultData_UpgradeTokenResult {
// src: placeholder name bnet_Callback_DefaultData_UpgradeTokenResult (no PDB entry for this address)
// A Bethesda.net callback object's reset of its owning pointer (custom deleter): move the pointer and its
// deleter into a local, release the pointer through the deleter, and let the local's destructor run the
// deleter once more on the now-null pointer.
struct DeleterPtrStub {
	void *ptr;
	void (*deleter)(void *);

	DeleterPtrStub() : ptr(0), deleter(0) {}
	~DeleterPtrStub()
	{
		if (deleter) {
			deleter(ptr);
		}
	}
	void reset()
	{
		if (deleter) {
			deleter(ptr);
		}
		ptr = 0;
	}
};

template <class T>
inline T Take(T &slot)
{
	T taken = slot;
	slot = 0;
	return taken;
}

struct CallbackStub {
	char pad[0x18];
	DeleterPtrStub owned;
};

void bnet_Callback_DefaultData_UpgradeTokenResult(CallbackStub *self)
{
	DeleterPtrStub local;
	local.deleter = Take(self->owned.deleter);
	local.ptr = Take(self->owned.ptr);
	local.reset();
}
}   // namespace ns_bnet_Callback_DefaultData_UpgradeTokenResult

// @f4 0x14265beb0
namespace ns_bnet_Callback_dtor_UpgradeTokenResult {

struct Callback : public CallbackBase {
    virtual ~Callback();
};

// src: PDB 1.10.155
Callback::~Callback() {
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace ns_bnet_Callback_dtor_UpgradeTokenResult

// @f4 0x14265c310
namespace ns_bnet_Callback_BaseClone_UpgradeTokenResult {
// src: PC_PDB_2019 0x14265c310

namespace bnet
{
    template <typename T>
    class UniquePtr
    {
    public:
        T* ptr;
        void (*deleter)(void*);

        template <typename U>
        UniquePtr(UniquePtr<U>&& o) : ptr(o.ptr), deleter(o.deleter)
        {
            o.ptr = nullptr;
            o.deleter = nullptr;
        }

        ~UniquePtr()
        {
            if (deleter) {
                deleter(ptr);
            }
        }
    };

    class BaseCallback
    {
    public:
        virtual ~BaseCallback();
        virtual void V1();
        virtual void V2();
        virtual UniquePtr<BaseCallback> BaseClone() const;
    };
}

class Callback : public bnet::BaseCallback
{
public:
    virtual bnet::UniquePtr<Callback> Clone() const = 0;
    bnet::UniquePtr<bnet::BaseCallback> BaseClone() const;
};

bnet::UniquePtr<bnet::BaseCallback> Callback::BaseClone() const
{
    return Clone();
}
}   // namespace ns_bnet_Callback_BaseClone_UpgradeTokenResult

// @f4 0x14265c560
namespace ns_bnet_Callback_GetError_UpgradeTokenResult {
// bnet_Callback_GetError_UpgradeTokenResult: 8-byte field getter at offset 0x28.
// src: reasoned â€” plain qword getter shape.
struct Self {
    long long f00, f08, f10, f18, f20;
    long long value;
};

long long bnet_Callback_GetError_UpgradeTokenResult(Self* self) {
    return self->value;
}
}   // namespace ns_bnet_Callback_GetError_UpgradeTokenResult

// @f4 0x14265c570
// Answers the block's secondary link.
void* bnet_Callback_GetOperationId_UpgradeTokenResult(void** block)
{
    return block[1];
}

// @f4 0x14265c5d0
namespace ns_bnet_Callback_MakePtr_UpgradeTokenResult {
// bnet_Callback_MakePtr_UpgradeTokenResult: virtual function 4 with its last argument 0, returning its result by value.
// src: reasoned (name unknown)
struct Result {
    Result();
    Result(const Result& a_other);

    uint64_t unk00;  // 00
};

class Object {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual Result Unk04(void* a_arg1, void* a_arg2, uint32_t a_arg3);  // 20

    Result bnet_Callback_MakePtr_UpgradeTokenResult(void* a_arg1, void* a_arg2);
};

Result Object::bnet_Callback_MakePtr_UpgradeTokenResult(void* a_arg1, void* a_arg2)
{
    return Unk04(a_arg1, a_arg2, 0);
}
}   // namespace ns_bnet_Callback_MakePtr_UpgradeTokenResult

// @f4 0x14265c6b0
namespace ns_bnet_Callback_MoveData_UpgradeTokenResult {
// src: placeholder name bnet_Callback_MoveData_UpgradeTokenResult (no PDB entry for this address)
// A Bethesda.net callback object's data accessor: when no data has been set it first clears the owning pointer
// (pointer and custom deleter moved into a local, released through the deleter, destructor runs it once more on
// null), then returns a reference to the owned pointer.
struct DeleterPtrStub {
	void *ptr;
	void (*deleter)(void *);

	DeleterPtrStub() : ptr(0), deleter(0) {}
	~DeleterPtrStub()
	{
		if (deleter) {
			deleter(ptr);
		}
	}
	void reset()
	{
		if (deleter) {
			deleter(ptr);
		}
		ptr = 0;
	}
};

template <class T>
inline T Take(T &slot)
{
	T taken = slot;
	slot = 0;
	return taken;
}

struct CallbackStub {
	char pad[0x10];
	bool dataSet;
	char pad2[7];
	DeleterPtrStub owned;
};

DeleterPtrStub *bnet_Callback_MoveData_UpgradeTokenResult(CallbackStub *self)
{
	if (!self->dataSet) {
		DeleterPtrStub local;
		local.deleter = Take(self->owned.deleter);
		local.ptr = Take(self->owned.ptr);
		local.reset();
	}
	return &self->owned;
}
}   // namespace ns_bnet_Callback_MoveData_UpgradeTokenResult

// @f4 0x14265d8d0
namespace ns_bnet_Callback_SetData_TwitchAccountInfoResult {
struct MovePair {
    void* ptr;
    void (*fn)(void*);

    void swap_with(MovePair& other) {
        void (*t_fn)(void*) = other.fn;
        other.fn = fn;
        fn = t_fn;
        void* t_ptr = other.ptr;
        other.ptr = ptr;
        ptr = t_ptr;
    }
};

struct Target {
    uint64_t unk00;
    uint64_t unk08;
    bool flag;
    MovePair pair;

    void bnet_Callback_SetData_TwitchAccountInfoResult(MovePair* other);
};

// src: reasoned name (swaps callback pair and invokes old callback)
void Target::bnet_Callback_SetData_TwitchAccountInfoResult(MovePair* other) {
    flag = true;
    other->swap_with(pair);
    if (other->fn) {
        other->fn(other->ptr);
    }
    other->ptr = 0;
}
}   // namespace ns_bnet_Callback_SetData_TwitchAccountInfoResult

// @f4 0x14265e3b0
// Answers the block's secondary link.
void* bnet_Callback_GetOperationId_TwitchAccountInfoResult(void** block)
{
    return block[1];
}

// @f4 0x14265e3e0
namespace ns_bnet_Callback_GetStatus_TwitchAccountInfoResult {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
};

void* bnet_Callback_GetStatus_TwitchAccountInfoResult(UnkObject* self) {
    return &self->unk30;
}
}   // namespace ns_bnet_Callback_GetStatus_TwitchAccountInfoResult

// @f4 0x14265e480
namespace ns_bnet_Callback_SetError_TwitchAccountInfoResult {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void bnet_Callback_SetError_TwitchAccountInfoResult(UnkObject* self, void* value) {
    self->unk28 = value;
}
}   // namespace ns_bnet_Callback_SetError_TwitchAccountInfoResult

// @f4 0x14265e640
namespace ns_bnet_Callback_SetStatus_TwitchAccountInfoResult {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
};

void bnet_HttpResponseInfo_operator_assign(void*);

void bnet_Callback_SetStatus_TwitchAccountInfoResult(Object* apArg1)
{
    bnet_HttpResponseInfo_operator_assign(&apArg1->m30);
}
}   // namespace ns_bnet_Callback_SetStatus_TwitchAccountInfoResult

// @f4 0x14265f330
namespace ns_bnet_Callback_SetData_SessionValidateResult {
struct MovePair {
    void* ptr;
    void (*fn)(void*);

    void swap_with(MovePair& other) {
        void (*t_fn)(void*) = other.fn;
        other.fn = fn;
        fn = t_fn;
        void* t_ptr = other.ptr;
        other.ptr = ptr;
        ptr = t_ptr;
    }
};

struct Target {
    uint64_t unk00;
    uint64_t unk08;
    bool flag;
    MovePair pair;

    void bnet_Callback_SetData_SessionValidateResult(MovePair* other);
};

// src: reasoned name (swaps callback pair and invokes old callback)
void Target::bnet_Callback_SetData_SessionValidateResult(MovePair* other) {
    flag = true;
    other->swap_with(pair);
    if (other->fn) {
        other->fn(other->ptr);
    }
    other->ptr = 0;
}
}   // namespace ns_bnet_Callback_SetData_SessionValidateResult

// @f4 0x14265fe70
// Answers the block's secondary link.
void* bnet_Callback_GetOperationId_SessionValidateResult(void** block)
{
    return block[1];
}

// @f4 0x14265fea0
namespace ns_bnet_Callback_GetStatus_SessionValidateResult {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
};

void* bnet_Callback_GetStatus_SessionValidateResult(UnkObject* self) {
    return &self->unk30;
}
}   // namespace ns_bnet_Callback_GetStatus_SessionValidateResult

// @f4 0x14265fef0
namespace ns_bnet_Callback_SetError_SessionValidateResult {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void bnet_Callback_SetError_SessionValidateResult(UnkObject* self, void* value) {
    self->unk28 = value;
}
}   // namespace ns_bnet_Callback_SetError_SessionValidateResult

// @f4 0x1426600b0
namespace ns_bnet_Callback_SetStatus_SessionValidateResult {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
};

void bnet_HttpResponseInfo_operator_assign(void*);

void bnet_Callback_SetStatus_SessionValidateResult(Object* apArg1)
{
    bnet_HttpResponseInfo_operator_assign(&apArg1->m30);
}
}   // namespace ns_bnet_Callback_SetStatus_SessionValidateResult

// @f4 0x1426602f0
namespace ns_bnet_Callback_SetData_AccountInfoResult {
struct MovePair {
    void* ptr;
    void (*fn)(void*);

    void swap_with(MovePair& other) {
        void (*t_fn)(void*) = other.fn;
        other.fn = fn;
        fn = t_fn;
        void* t_ptr = other.ptr;
        other.ptr = ptr;
        ptr = t_ptr;
    }
};

struct Target {
    uint64_t unk00;
    uint64_t unk08;
    bool flag;
    MovePair pair;

    void bnet_Callback_SetData_AccountInfoResult(MovePair* other);
};

// src: reasoned name (swaps callback pair and invokes old callback)
void Target::bnet_Callback_SetData_AccountInfoResult(MovePair* other) {
    flag = true;
    other->swap_with(pair);
    if (other->fn) {
        other->fn(other->ptr);
    }
    other->ptr = 0;
}
}   // namespace ns_bnet_Callback_SetData_AccountInfoResult

// @f4 0x142660cb0
// Stand-in for the object this getter reads; only the two leading pointers are known.
class Unk {
public:
    void* bnet_Callback_GetOperationId_AccountInfoResult();

    void* unk00;
    void* unk08;
};

// Returns the pointer stored at offset 8.
void* Unk::bnet_Callback_GetOperationId_AccountInfoResult()
{
    return unk08;
}

// @f4 0x142660ce0
namespace ns_bnet_Callback_GetStatus_AccountInfoResult {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
};

void* bnet_Callback_GetStatus_AccountInfoResult(UnkObject* self) {
    return &self->unk30;
}
}   // namespace ns_bnet_Callback_GetStatus_AccountInfoResult

// @f4 0x142660d30
namespace ns_bnet_Callback_SetError_AccountInfoResult {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void bnet_Callback_SetError_AccountInfoResult(UnkObject* self, void* value) {
    self->unk28 = value;
}
}   // namespace ns_bnet_Callback_SetError_AccountInfoResult

// @f4 0x142660ef0
namespace ns_bnet_Callback_SetStatus_AccountInfoResult {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
};

void bnet_HttpResponseInfo_operator_assign(void*);

void bnet_Callback_SetStatus_AccountInfoResult(Object* apArg1)
{
    bnet_HttpResponseInfo_operator_assign(&apArg1->m30);
}
}   // namespace ns_bnet_Callback_SetStatus_AccountInfoResult

// @f4 0x142661100
namespace ns_bnet_Callback_DefaultData_ExternalAccountInfo {
// src: placeholder name bnet_Callback_DefaultData_ExternalAccountInfo (no PDB entry for this address)
// A Bethesda.net callback object's reset of its owning pointer (custom deleter): move the pointer and its
// deleter into a local, release the pointer through the deleter, and let the local's destructor run the
// deleter once more on the now-null pointer.
struct DeleterPtrStub {
	void *ptr;
	void (*deleter)(void *);

	DeleterPtrStub() : ptr(0), deleter(0) {}
	~DeleterPtrStub()
	{
		if (deleter) {
			deleter(ptr);
		}
	}
	void reset()
	{
		if (deleter) {
			deleter(ptr);
		}
		ptr = 0;
	}
};

template <class T>
inline T Take(T &slot)
{
	T taken = slot;
	slot = 0;
	return taken;
}

struct CallbackStub {
	char pad[0x18];
	DeleterPtrStub owned;
};

void bnet_Callback_DefaultData_ExternalAccountInfo(CallbackStub *self)
{
	DeleterPtrStub local;
	local.deleter = Take(self->owned.deleter);
	local.ptr = Take(self->owned.ptr);
	local.reset();
}
}   // namespace ns_bnet_Callback_DefaultData_ExternalAccountInfo

// @f4 0x1426614d0
namespace ns_bnet_Callback_SetData_ExternalAccountInfo {
struct MovePair {
    void* ptr;
    void (*fn)(void*);

    void swap_with(MovePair& other) {
        void (*t_fn)(void*) = other.fn;
        other.fn = fn;
        fn = t_fn;
        void* t_ptr = other.ptr;
        other.ptr = ptr;
        ptr = t_ptr;
    }
};

struct Target {
    uint64_t unk00;
    uint64_t unk08;
    bool flag;
    MovePair pair;

    void bnet_Callback_SetData_ExternalAccountInfo(MovePair* other);
};

// src: reasoned name (swaps callback pair and invokes old callback)
void Target::bnet_Callback_SetData_ExternalAccountInfo(MovePair* other) {
    flag = true;
    other->swap_with(pair);
    if (other->fn) {
        other->fn(other->ptr);
    }
    other->ptr = 0;
}
}   // namespace ns_bnet_Callback_SetData_ExternalAccountInfo

// @f4 0x142661c80
namespace ns_bnet_Callback_dtor_ExternalAccountInfo {

struct Callback : public CallbackBase {
    virtual ~Callback();
};

// src: PDB 1.10.155
Callback::~Callback() {
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace ns_bnet_Callback_dtor_ExternalAccountInfo

// @f4 0x1426620e0
namespace ns_bnet_Callback_BaseClone_ExternalAccountInfo {
// src: PC_PDB_2019 0x1426620e0

namespace bnet
{
    template <typename T>
    class UniquePtr
    {
    public:
        T* ptr;
        void (*deleter)(void*);

        template <typename U>
        UniquePtr(UniquePtr<U>&& o) : ptr(o.ptr), deleter(o.deleter)
        {
            o.ptr = nullptr;
            o.deleter = nullptr;
        }

        ~UniquePtr()
        {
            if (deleter) {
                deleter(ptr);
            }
        }
    };

    class BaseCallback
    {
    public:
        virtual ~BaseCallback();
        virtual void V1();
        virtual void V2();
        virtual UniquePtr<BaseCallback> BaseClone() const;
    };
}

class Callback : public bnet::BaseCallback
{
public:
    virtual bnet::UniquePtr<Callback> Clone() const = 0;
    bnet::UniquePtr<bnet::BaseCallback> BaseClone() const;
};

bnet::UniquePtr<bnet::BaseCallback> Callback::BaseClone() const
{
    return Clone();
}
}   // namespace ns_bnet_Callback_BaseClone_ExternalAccountInfo

// @f4 0x142662450
namespace ns_bnet_Callback_GetError_ExternalAccountInfo {
// bnet_Callback_GetError_ExternalAccountInfo: 8-byte field getter at offset 0x28.
// src: reasoned â€” plain qword getter shape.
struct Self {
    long long f00, f08, f10, f18, f20;
    long long value;
};

long long bnet_Callback_GetError_ExternalAccountInfo(Self* self) {
    return self->value;
}
}   // namespace ns_bnet_Callback_GetError_ExternalAccountInfo

// @f4 0x142662460

// Returns the second pointer.
void* bnet_Callback_GetOperationId_ExternalAccountInfo(const PointerPair* pair)
{
    return pair->second;
}

// @f4 0x142662540
namespace ns_bnet_Callback_MakePtr_ExternalAccountInfo {
// bnet_Callback_MakePtr_ExternalAccountInfo: virtual function 4 with its last argument 0, returning its result by value.
// src: reasoned (name unknown)
struct Result {
    Result();
    Result(const Result& a_other);

    uint64_t unk00;  // 00
};

class Object {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual Result Unk04(void* a_arg1, void* a_arg2, uint32_t a_arg3);  // 20

    Result bnet_Callback_MakePtr_ExternalAccountInfo(void* a_arg1, void* a_arg2);
};

Result Object::bnet_Callback_MakePtr_ExternalAccountInfo(void* a_arg1, void* a_arg2)
{
    return Unk04(a_arg1, a_arg2, 0);
}
}   // namespace ns_bnet_Callback_MakePtr_ExternalAccountInfo

// @f4 0x1426625c0
namespace ns_bnet_Callback_MoveData_ExternalAccountInfo {
// src: placeholder name bnet_Callback_MoveData_ExternalAccountInfo (no PDB entry for this address)
// A Bethesda.net callback object's data accessor: when no data has been set it first clears the owning pointer
// (pointer and custom deleter moved into a local, released through the deleter, destructor runs it once more on
// null), then returns a reference to the owned pointer.
struct DeleterPtrStub {
	void *ptr;
	void (*deleter)(void *);

	DeleterPtrStub() : ptr(0), deleter(0) {}
	~DeleterPtrStub()
	{
		if (deleter) {
			deleter(ptr);
		}
	}
	void reset()
	{
		if (deleter) {
			deleter(ptr);
		}
		ptr = 0;
	}
};

template <class T>
inline T Take(T &slot)
{
	T taken = slot;
	slot = 0;
	return taken;
}

struct CallbackStub {
	char pad[0x10];
	bool dataSet;
	char pad2[7];
	DeleterPtrStub owned;
};

DeleterPtrStub *bnet_Callback_MoveData_ExternalAccountInfo(CallbackStub *self)
{
	if (!self->dataSet) {
		DeleterPtrStub local;
		local.deleter = Take(self->owned.deleter);
		local.ptr = Take(self->owned.ptr);
		local.reset();
	}
	return &self->owned;
}
}   // namespace ns_bnet_Callback_MoveData_ExternalAccountInfo

// @f4 0x1426627c0
namespace ns_bnet_Callback_SetStatus_UniquePtr_ExternalAccountInfo {
// A string in a fixed buffer: its length, then the characters.  src: reasoned name
struct FixedString;

// Replaces the string's contents with the given characters.  src: reasoned name
void bnet_impl_detail_FixedString_Append_char_512_0_uint64(FixedString* string, const char* text, size_t length);

// src: reasoned name
struct FixedString {
    void InitFrom(const FixedString& other)
    {
        length = 0;
        text[0] = 0;
        bnet_impl_detail_FixedString_Append_char_512_0_uint64(this, other.text, other.length);
    }

    char unknown000[8];
    size_t length;
    char text[0x200];
};


// A pair of ids with two strings.  src: reasoned name
struct EntryInfo {
    uint32_t first;
    uint32_t second;
    FixedString name;
    FixedString value;
};

// An object holding a copy of an entry.  src: reasoned name
struct EntryHolder {
    char unknown000[0x30];
    EntryInfo info;

    void bnet_Callback_SetStatus_UniquePtr_ExternalAccountInfo(const EntryInfo* source);
};

// Copies the entry in.
void EntryHolder::bnet_Callback_SetStatus_UniquePtr_ExternalAccountInfo(const EntryInfo* source)
{
    info.first = source->first;
    info.second = source->second;
    info.name.InitFrom(source->name);
    info.value.InitFrom(source->value);
}
}   // namespace ns_bnet_Callback_SetStatus_UniquePtr_ExternalAccountInfo

// @f4 0x142662ef0
namespace ns_bnet_Callback_SetData_ExternalIdAccountInfo {
struct MovePair {
    void* ptr;
    void (*fn)(void*);

    void swap_with(MovePair& other) {
        void (*t_fn)(void*) = other.fn;
        other.fn = fn;
        fn = t_fn;
        void* t_ptr = other.ptr;
        other.ptr = ptr;
        ptr = t_ptr;
    }
};

struct Target {
    uint64_t unk00;
    uint64_t unk08;
    bool flag;
    MovePair pair;

    void bnet_Callback_SetData_ExternalIdAccountInfo(MovePair* other);
};

// src: reasoned name (swaps callback pair and invokes old callback)
void Target::bnet_Callback_SetData_ExternalIdAccountInfo(MovePair* other) {
    flag = true;
    other->swap_with(pair);
    if (other->fn) {
        other->fn(other->ptr);
    }
    other->ptr = 0;
}
}   // namespace ns_bnet_Callback_SetData_ExternalIdAccountInfo

// @f4 0x142666480
struct PointerView
{
    void *field00;
    void *value;
};

void *bnet_Callback_GetOperationId_ExternalIdAccountInfo(const PointerView *object)
{
    return object->value;
}

// @f4 0x1426664f0
namespace ns_bnet_Callback_GetStatus_ExternalIdAccountInfo {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
};

void* bnet_Callback_GetStatus_ExternalIdAccountInfo(UnkObject* self) {
    return &self->unk30;
}
}   // namespace ns_bnet_Callback_GetStatus_ExternalIdAccountInfo

// @f4 0x1426665b0
namespace ns_bnet_Callback_SetError_ExternalIdAccountInfo {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void bnet_Callback_SetError_ExternalIdAccountInfo(UnkObject* self, void* value) {
    self->unk28 = value;
}
}   // namespace ns_bnet_Callback_SetError_ExternalIdAccountInfo

// @f4 0x142666770
namespace ns_bnet_Callback_SetStatus_ExternalIdAccountInfo {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
};

void bnet_HttpResponseInfo_operator_assign(void*);

void bnet_Callback_SetStatus_ExternalIdAccountInfo(Object* apArg1)
{
    bnet_HttpResponseInfo_operator_assign(&apArg1->m30);
}
}   // namespace ns_bnet_Callback_SetStatus_ExternalIdAccountInfo

// @f4 0x142667690
namespace ns_bnet_Callback_SetData_FixedString_2000 {
// A text buffer with 2000 bytes of inline storage; a heap block replaces it when the text outgrows it.
struct TextBuffer667690
{
	char* m_heapBegin;
	char* m_cursor;
	char* m_heapEnd;
	unsigned long long m_length;
	char m_inline[2000];

	unsigned long long HeapCapacity() const { return m_heapEnd - m_heapBegin; }
	void Clear()
	{
		m_length = 0;
		m_inline[0] = 0;
		m_cursor = m_heapBegin;
	}
};

// Takes over the other buffer's heap block.
void std_vector_char_bnet_impl_StdAllocator_char_operator_assign(TextBuffer667690* a_buffer, TextBuffer667690* a_other);
// Appends a_length bytes of text.
void bnet_impl_detail_FixedString_Append_2000_uint64(TextBuffer667690* a_buffer, const char* a_text, unsigned long long a_length);

// An object with a flag at +0x10 and a text buffer at +0x18.
struct TextHolder667690
{
	void*             unk00;   // 00
	void*             unk08;   // 08
	bool              m_set;   // 10
	TextBuffer667690  m_text;  // 18

	void bnet_Callback_SetData_FixedString_2000(TextBuffer667690* a_other);
};

// Marks the holder set and moves the other buffer's text into its own: a heap block is taken over (with the length),
// inline text is copied; the other buffer is left empty.
void TextHolder667690::bnet_Callback_SetData_FixedString_2000(TextBuffer667690* a_other)
{
	m_set = true;
	TextBuffer667690& text = m_text;
	text.Clear();
	if (a_other->HeapCapacity()) {
		std_vector_char_bnet_impl_StdAllocator_char_operator_assign(&text, a_other);
		text.m_length = a_other->m_length;
	} else {
		bnet_impl_detail_FixedString_Append_2000_uint64(&text, a_other->m_inline, a_other->m_length);
	}
	a_other->Clear();
}
}   // namespace ns_bnet_Callback_SetData_FixedString_2000

// @f4 0x142668350
// Answers the block's secondary link.
void* bnet_Callback_GetOperationId_FixedString_2000(void** block)
{
    return block[1];
}

// @f4 0x142668380
namespace ns_bnet_Callback_GetStatus_FixedString_2000 {
struct Obj { char m_pad[1]; };
Obj* bnet_Callback_GetStatus_FixedString_2000(Obj* self) { return (Obj*)(self + 0x810); }
}   // namespace ns_bnet_Callback_GetStatus_FixedString_2000

// @f4 0x1426683d0
namespace ns_bnet_Callback_SetError_FixedString_2000 {
struct Obj {
    char m_pad_0x0[0x808];
    void* m_value;
};

void bnet_Callback_SetError_FixedString_2000(Obj* self, void* v) { self->m_value = v; }
}   // namespace ns_bnet_Callback_SetError_FixedString_2000

// @f4 0x1426685a0
namespace ns_bnet_Callback_SetStatus_FixedString_2000 {
struct Object;

struct Object
{
    uint8_t pad0[0x810];
    unsigned char m810; // +0x810
};

void bnet_HttpResponseInfo_operator_assign(void*);

void bnet_Callback_SetStatus_FixedString_2000(Object* apArg1)
{
    bnet_HttpResponseInfo_operator_assign(&apArg1->m810);
}
}   // namespace ns_bnet_Callback_SetStatus_FixedString_2000

// @f4 0x14266ff70
namespace ns_bnet_Callback_SetData_Vector {
struct MovePair {
    void* ptr;
    void (*fn)(void*);

    void swap_with(MovePair& other) {
        void (*t_fn)(void*) = other.fn;
        other.fn = fn;
        fn = t_fn;
        void* t_ptr = other.ptr;
        other.ptr = ptr;
        ptr = t_ptr;
    }
};

struct Target {
    uint64_t unk00;
    uint64_t unk08;
    bool flag;
    MovePair pair;

    void bnet_Callback_SetData_Vector(MovePair* other);
};

// src: reasoned name (swaps callback pair and invokes old callback)
void Target::bnet_Callback_SetData_Vector(MovePair* other) {
    flag = true;
    other->swap_with(pair);
    if (other->fn) {
        other->fn(other->ptr);
    }
    other->ptr = 0;
}
}   // namespace ns_bnet_Callback_SetData_Vector

// @f4 0x142671cb0
namespace ns_bnet_Callback_SetError_Vector {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void bnet_Callback_SetError_Vector(UnkObject* self, void* value) {
    self->unk28 = value;
}
}   // namespace ns_bnet_Callback_SetError_Vector

// @f4 0x142671e70
namespace ns_bnet_Callback_SetStatus_Vector {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
};

void bnet_HttpResponseInfo_operator_assign(void*);

void bnet_Callback_SetStatus_Vector(Object* apArg1)
{
    bnet_HttpResponseInfo_operator_assign(&apArg1->m30);
}
}   // namespace ns_bnet_Callback_SetStatus_Vector

// @f4 0x1426741e0
// Answers the block's secondary link.
void* bnet_Callback_GetOperationId_ConsumeResponse(void** block)
{
    return block[1];
}

// @f4 0x142674210
namespace ns_bnet_Callback_GetStatus_Entitlements {
struct Obj { char m_pad[1]; };
Obj* bnet_Callback_GetStatus_Entitlements(Obj* self) { return (Obj*)(self + 0x7e0); }
}   // namespace ns_bnet_Callback_GetStatus_Entitlements

// @f4 0x142674290
namespace ns_bnet_Callback_SetError_ConsumeResponse {
struct Obj {
    char m_pad_0x0[0x7d8];
    void* m_value;
};

void bnet_Callback_SetError_ConsumeResponse(Obj* self, void* v) { self->m_value = v; }
}   // namespace ns_bnet_Callback_SetError_ConsumeResponse

// @f4 0x142674460
namespace ns_bnet_Callback_SetStatus_ConsumeResponse {
struct Object;

struct Object
{
    uint8_t pad0[0x7e0];
    unsigned char m7e0; // +0x7e0
};

void bnet_HttpResponseInfo_operator_assign(void*);

void bnet_Callback_SetStatus_ConsumeResponse(Object* apArg1)
{
    bnet_HttpResponseInfo_operator_assign(&apArg1->m7e0);
}
}   // namespace ns_bnet_Callback_SetStatus_ConsumeResponse

// @f4 0x142684cf0
namespace ns_bnet_Callback_SetData_Balance {
// A callback: the object it is called with and the function to call.  src: reasoned name
struct Callback {
    void* object;              // 0x00
    void (*fn)(void*);         // 0x08
};

// Holds one callback together with the flag that marks it as handed over.
// src: reasoned name
struct Owner {
    unsigned char unknown00[0x10];  // 0x00
    bool active;                    // 0x10
    unsigned char unknown11[7];     // 0x11
    Callback callback;              // 0x18
};

// Swaps the owner's callback with the target's, then calls the callback the owner
// held and clears the target's object.  src: reasoned name
void HandOverCallback(Owner* self, Callback* target)
{
    self->active = true;
    Callback& cb = self->callback;
    void (*fn)(void*) = target->fn;
    void (*mine)(void*) = cb.fn;
    cb.fn = fn;
    target->fn = mine;
    void* theirs = target->object;
    void* ours = cb.object;
    cb.object = theirs;
    target->object = ours;
    if (target->fn)
        target->fn(target->object);
    target->object = 0;
}
}   // namespace ns_bnet_Callback_SetData_Balance

// @f4 0x142685820
namespace ns_bnet_Callback_SetError_Balance {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void bnet_Callback_SetError_Balance(UnkObject* self, void* value) {
    self->unk28 = value;
}
}   // namespace ns_bnet_Callback_SetError_Balance

// @f4 0x1426859e0
namespace ns_bnet_Callback_SetStatus_Balance {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
};

void bnet_HttpResponseInfo_operator_assign(void*);

void bnet_Callback_SetStatus_Balance(Object* apArg1)
{
    bnet_HttpResponseInfo_operator_assign(&apArg1->m30);
}
}   // namespace ns_bnet_Callback_SetStatus_Balance

// @f4 0x142685ce0
namespace ns_bnet_Callback_SetData_PurchaseResult {
struct MovePair {
    void* ptr;
    void (*fn)(void*);

    void swap_with(MovePair& other) {
        void (*t_fn)(void*) = other.fn;
        other.fn = fn;
        fn = t_fn;
        void* t_ptr = other.ptr;
        other.ptr = ptr;
        ptr = t_ptr;
    }
};

struct Target {
    uint64_t unk00;
    uint64_t unk08;
    bool flag;
    MovePair pair;

    void bnet_Callback_SetData_Wallet(MovePair* other);
};

// src: reasoned name (swaps callback pair and invokes old callback)
void Target::bnet_Callback_SetData_Wallet(MovePair* other) {
    flag = true;
    other->swap_with(pair);
    if (other->fn) {
        other->fn(other->ptr);
    }
    other->ptr = 0;
}
}   // namespace ns_bnet_Callback_SetData_PurchaseResult

// @f4 0x142686840
namespace ns_bnet_Callback_SetError_PurchaseResult {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void bnet_Callback_SetError_PurchaseResult(UnkObject* self, void* value) {
    self->unk28 = value;
}
}   // namespace ns_bnet_Callback_SetError_PurchaseResult

// @f4 0x142686a00
namespace ns_bnet_Callback_SetStatus_UniquePtr_VCCS_Wallet {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
};

void bnet_HttpResponseInfo_operator_assign(void*);

void bnet_Callback_SetStatus_UniquePtr_VCCS_Wallet(Object* apArg1)
{
    bnet_HttpResponseInfo_operator_assign(&apArg1->m30);
}
}   // namespace ns_bnet_Callback_SetStatus_UniquePtr_VCCS_Wallet

// @f4 0x142689c30
namespace ns_bnet_Callback_SetStatus_UniquePtr_VCCS_Wallet_2 {
// A string in a fixed buffer: its length, then the characters.  src: reasoned name
struct FixedString;

// Replaces the string's contents with the given characters.  src: reasoned name
void bnet_impl_detail_FixedString_Append_char_512_0_uint64(FixedString* string, const char* text, size_t length);

// src: reasoned name
struct FixedString {
    void InitFrom(const FixedString& other)
    {
        length = 0;
        text[0] = 0;
        bnet_impl_detail_FixedString_Append_char_512_0_uint64(this, other.text, other.length);
    }

    char unknown000[8];
    size_t length;
    char text[0x200];
};


// A pair of ids with two strings.  src: reasoned name
struct EntryInfo {
    uint32_t first;
    uint32_t second;
    FixedString name;
    FixedString value;
};

// An object holding a copy of an entry.  src: reasoned name
struct EntryHolder {
    char unknown000[0x30];
    EntryInfo info;

    void bnet_Callback_SetStatus_UniquePtr_VCCS_Wallet_2(const EntryInfo* source);
};

// Copies the entry in.
void EntryHolder::bnet_Callback_SetStatus_UniquePtr_VCCS_Wallet_2(const EntryInfo* source)
{
    info.first = source->first;
    info.second = source->second;
    info.name.InitFrom(source->name);
    info.value.InitFrom(source->value);
}
}   // namespace ns_bnet_Callback_SetStatus_UniquePtr_VCCS_Wallet_2

// @f4 0x14268aeb0
namespace ns_bnet_Callback_SetData_Catalog_Item {
struct MovePair {
    void* ptr;
    void (*fn)(void*);

    void swap_with(MovePair& other) {
        void (*t_fn)(void*) = other.fn;
        other.fn = fn;
        fn = t_fn;
        void* t_ptr = other.ptr;
        other.ptr = ptr;
        ptr = t_ptr;
    }
};

struct Target {
    uint64_t unk00;
    uint64_t unk08;
    bool flag;
    MovePair pair;

    void bnet_Callback_SetData_Catalog_Item(MovePair* other);
};

// src: reasoned name (swaps callback pair and invokes old callback)
void Target::bnet_Callback_SetData_Catalog_Item(MovePair* other) {
    flag = true;
    other->swap_with(pair);
    if (other->fn) {
        other->fn(other->ptr);
    }
    other->ptr = 0;
}
}   // namespace ns_bnet_Callback_SetData_Catalog_Item

// @f4 0x14268cb90
namespace ns_bnet_Callback_SetError_Catalog_Item {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void bnet_Callback_SetError_Catalog_Item(UnkObject* self, void* value) {
    self->unk28 = value;
}
}   // namespace ns_bnet_Callback_SetError_Catalog_Item

// @f4 0x14268cd50
namespace ns_bnet_Callback_SetStatus_Catalog_Item {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
};

void bnet_HttpResponseInfo_operator_assign(void*);

void bnet_Callback_SetStatus_Catalog_Item(Object* apArg1)
{
    bnet_HttpResponseInfo_operator_assign(&apArg1->m30);
}
}   // namespace ns_bnet_Callback_SetStatus_Catalog_Item

// @f4 0x14268d880
namespace ns_bnet_Callback_SetData_ListItemsResult {
struct Object;
struct Object2;

struct Object
{
    char pad0[0x10];
    unsigned char m10; // +0x10
    bool pad11[0x7];
    void* m18; // +0x18
    void* m20; // +0x20
    void* m28; // +0x28
    void* m30; // +0x30
    void bnet_Callback_SetData_ListItemsResult(Object2* apArg2) throw();
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
};


void Object::bnet_Callback_SetData_ListItemsResult(Object2* apArg2)
{
    this->m10 = 1;
    void* value = (&this->m20)[0];
    (&this->m20)[0] = apArg2->m8;
    void* value2 = (&apArg2->m0)[0];
    (&apArg2->m8)[0] = value;
    void* value3 = this->m18;
    this->m18 = value2;
    void* value4 = (&apArg2->m8)[0];
    (&apArg2->m0)[0] = value3;
    if (0 != value4)
    {
        ((void* (*)(void*, Object2*, void*))value4)(value3, apArg2, value);
    }
    apArg2->m0 = 0;
    this->m28 = (&apArg2->m10)[0];
    this->m30 = apArg2->m18;
}
}   // namespace ns_bnet_Callback_SetData_ListItemsResult

// @f4 0x142691730
class Class
{
public:
    void *bnet_Callback_GetOperationId_ListItemsResult(void);

    void *unk00;
    void *ptr08;
};

static_assert(offsetof(Class, ptr08) == 8, "");

// Getters for the object's second field: the leaf at 0x142691730 loads the
// pointer at offset 8 and returns it.
void *Class::bnet_Callback_GetOperationId_ListItemsResult(void)
{
    return this->ptr08;
}

// @f4 0x142691780
namespace ns_bnet_Callback_GetStatus_ListItemsResult {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint8_t unk40;
};

void* bnet_Callback_GetStatus_ListItemsResult(UnkObject* self) {
    return &self->unk40;
}
}   // namespace ns_bnet_Callback_GetStatus_ListItemsResult

// @f4 0x142691800
namespace ns_bnet_Callback_SetError_ListItemsResult {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    void* unk38;
};

void bnet_Callback_SetError_ListItemsResult(UnkObject* self, void* value) {
    self->unk38 = value;
}
}   // namespace ns_bnet_Callback_SetError_ListItemsResult

// @f4 0x1426919c0
namespace ns_bnet_Callback_SetStatus_ListItemsResult {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void bnet_HttpResponseInfo_operator_assign(void*);

void bnet_Callback_SetStatus_ListItemsResult(Object* apArg1)
{
    bnet_HttpResponseInfo_operator_assign(&apArg1->m40);
}
}   // namespace ns_bnet_Callback_SetStatus_ListItemsResult

// @f4 0x142692ce0
namespace ns_bnet_Callback_SetData_CMS {
struct MovePair {
    void* ptr;
    void (*fn)(void*);

    void swap_with(MovePair& other) {
        void (*t_fn)(void*) = other.fn;
        other.fn = fn;
        fn = t_fn;
        void* t_ptr = other.ptr;
        other.ptr = ptr;
        ptr = t_ptr;
    }
};

struct Target {
    uint64_t unk00;
    uint64_t unk08;
    bool flag;
    MovePair pair;

    void bnet_Callback_SetData_CMS(MovePair* other);
};

// src: reasoned name (swaps callback pair and invokes old callback)
void Target::bnet_Callback_SetData_CMS(MovePair* other) {
    flag = true;
    other->swap_with(pair);
    if (other->fn) {
        other->fn(other->ptr);
    }
    other->ptr = 0;
}
}   // namespace ns_bnet_Callback_SetData_CMS

// @f4 0x1426942b0
namespace ns_bnet_Callback_SetError_CMS {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void bnet_Callback_SetError_CMS(UnkObject* self, void* value) {
    self->unk28 = value;
}
}   // namespace ns_bnet_Callback_SetError_CMS

// @f4 0x142694470
namespace ns_bnet_Callback_SetStatus_CMS {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
};

void bnet_HttpResponseInfo_operator_assign(void*);

void bnet_Callback_SetStatus_CMS(Object* apArg1)
{
    bnet_HttpResponseInfo_operator_assign(&apArg1->m30);
}
}   // namespace ns_bnet_Callback_SetStatus_CMS

// @f4 0x142695180
// A value owned together with the routine that releases it.
struct OwnedValue {
    void Swap(OwnedValue& other)
    {
        void (*savedRelease)(void*) = release;
        release = other.release;
        other.release = savedRelease;
        void* savedValue = value;
        value = other.value;
        other.value = savedValue;
    }

    void Reset()
    {
        if (release) {
            release(value);
        }
        value = 0;
    }

    void* value;
    void (*release)(void* value);
};

struct ValueSlot {
    void bnet_Callback_SetData_Status(OwnedValue& incoming);

    uint64_t unk00;
    uint64_t unk08;
    bool filled;
    OwnedValue held;
};

// Takes over the incoming value: the slot is marked filled, the two change places, and what the slot held before
// is released.
void ValueSlot::bnet_Callback_SetData_Status(OwnedValue& incoming)
{
    filled = true;
    held.Swap(incoming);
    incoming.Reset();
}

// @f4 0x142696680
namespace ns_bnet_Callback_SetError_Status {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void bnet_Callback_SetError_Status(UnkObject* self, void* value) {
    self->unk28 = value;
}
}   // namespace ns_bnet_Callback_SetError_Status

// @f4 0x142696840
namespace ns_bnet_Callback_SetStatus_Status {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
};

void bnet_HttpResponseInfo_operator_assign(void*);

void bnet_Callback_SetStatus_Status(Object* apArg1)
{
    bnet_HttpResponseInfo_operator_assign(&apArg1->m30);
}
}   // namespace ns_bnet_Callback_SetStatus_Status

// @f4 0x1426980e0
namespace ns_bnet_Callback_unsigned_int64_bnet_HttpResponseInfo_SetError {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

void bnet_Callback_unsigned_int64_bnet_HttpResponseInfo_SetError(UnkObject* self, void* value) {
    self->unk20 = value;
}
}   // namespace ns_bnet_Callback_unsigned_int64_bnet_HttpResponseInfo_SetError

// @f4 0x1426982a0
namespace ns_bnet_Callback_unsigned_int64_bnet_HttpResponseInfo_SetStatus {
struct Object;

struct Object
{
    uint8_t pad0[0x28];
    unsigned char m28; // +0x28
};

void bnet_HttpResponseInfo_operator_assign(void*);

void bnet_Callback_unsigned_int64_bnet_HttpResponseInfo_SetStatus(Object* apArg1)
{
    bnet_HttpResponseInfo_operator_assign(&apArg1->m28);
}
}   // namespace ns_bnet_Callback_unsigned_int64_bnet_HttpResponseInfo_SetStatus

// @f4 0x142699b40
namespace ns_bnet_Callback_SetData_CdpFileInfoResult {
struct MovePair {
    void* ptr;
    void (*fn)(void*);

    void swap_with(MovePair& other) {
        void (*t_fn)(void*) = other.fn;
        other.fn = fn;
        fn = t_fn;
        void* t_ptr = other.ptr;
        other.ptr = ptr;
        ptr = t_ptr;
    }
};

struct Target {
    uint64_t unk00;
    uint64_t unk08;
    bool flag;
    MovePair pair;

    void bnet_Callback_SetData_CdpFileInfoResult(MovePair* other);
};

// src: reasoned name (swaps callback pair and invokes old callback)
void Target::bnet_Callback_SetData_CdpFileInfoResult(MovePair* other) {
    flag = true;
    other->swap_with(pair);
    if (other->fn) {
        other->fn(other->ptr);
    }
    other->ptr = 0;
}
}   // namespace ns_bnet_Callback_SetData_CdpFileInfoResult

// @f4 0x14269bc40
namespace ns_bnet_Callback_SetError_CdpFileInfoResult {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void bnet_Callback_SetError_CdpFileInfoResult(UnkObject* self, void* value) {
    self->unk28 = value;
}
}   // namespace ns_bnet_Callback_SetError_CdpFileInfoResult

// @f4 0x14269be00
namespace ns_bnet_Callback_SetStatus_CdpFileInfoResult {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
};

void bnet_HttpResponseInfo_operator_assign(void*);

void bnet_Callback_SetStatus_CdpFileInfoResult(Object* apArg1)
{
    bnet_HttpResponseInfo_operator_assign(&apArg1->m30);
}
}   // namespace ns_bnet_Callback_SetStatus_CdpFileInfoResult

// @f4 0x14269ce00
namespace ns_bnet_Callback_SetData_CdpKeyResult {
struct MovePair {
    void* ptr;
    void (*fn)(void*);

    void swap_with(MovePair& other) {
        void (*t_fn)(void*) = other.fn;
        other.fn = fn;
        fn = t_fn;
        void* t_ptr = other.ptr;
        other.ptr = ptr;
        ptr = t_ptr;
    }
};

struct Target {
    uint64_t unk00;
    uint64_t unk08;
    bool flag;
    MovePair pair;

    void bnet_Callback_SetData_CdpKeyResult(MovePair* other);
};

// src: reasoned name (swaps callback pair and invokes old callback)
void Target::bnet_Callback_SetData_CdpKeyResult(MovePair* other) {
    flag = true;
    other->swap_with(pair);
    if (other->fn) {
        other->fn(other->ptr);
    }
    other->ptr = 0;
}
}   // namespace ns_bnet_Callback_SetData_CdpKeyResult

// @f4 0x14269dec0
namespace ns_bnet_Callback_SetError_CdpKeyResult {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void bnet_Callback_SetError_CdpKeyResult(UnkObject* self, void* value) {
    self->unk28 = value;
}
}   // namespace ns_bnet_Callback_SetError_CdpKeyResult

// @f4 0x14269e080
namespace ns_bnet_Callback_SetStatus_CdpKeyResult {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
};

void bnet_HttpResponseInfo_operator_assign(void*);

void bnet_Callback_SetStatus_CdpKeyResult(Object* apArg1)
{
    bnet_HttpResponseInfo_operator_assign(&apArg1->m30);
}
}   // namespace ns_bnet_Callback_SetStatus_CdpKeyResult

// @f4 0x1426b9e30
namespace ns_bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_SetError {
struct Obj {
    char m_pad_0x0[0xa40];
    void* m_value;
};

void bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_SetError(Obj* self, void* v) { self->m_value = v; }
}   // namespace ns_bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_SetError

// @f4 0x1426bc5a0
namespace ns_bnet_Callback_SetStatus_UniquePtr_FixedVector_LegalDocument_2 {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
};

void bnet_HttpResponseInfo_operator_assign(void*);

void bnet_Callback_SetStatus_UniquePtr_FixedVector_LegalDocument_2(Object* apArg1)
{
    bnet_HttpResponseInfo_operator_assign(&apArg1->m30);
}
}   // namespace ns_bnet_Callback_SetStatus_UniquePtr_FixedVector_LegalDocument_2

// @f4 0x1426bcf00
namespace ns_bnet_Callback_DefaultData_CdpAuthenticationResult {
// src: placeholder name bnet_Callback_DefaultData_CdpAuthenticationResult (no PDB entry for this address)
// A Bethesda.net callback object's reset of its owning pointer (custom deleter): move the pointer and its
// deleter into a local, release the pointer through the deleter, and let the local's destructor run the
// deleter once more on the now-null pointer.
struct DeleterPtrStub {
	void *ptr;
	void (*deleter)(void *);

	DeleterPtrStub() : ptr(0), deleter(0) {}
	~DeleterPtrStub()
	{
		if (deleter) {
			deleter(ptr);
		}
	}
	void reset()
	{
		if (deleter) {
			deleter(ptr);
		}
		ptr = 0;
	}
};

template <class T>
inline T Take(T &slot)
{
	T taken = slot;
	slot = 0;
	return taken;
}

struct CallbackStub {
	char pad[0x18];
	DeleterPtrStub owned;
};

void bnet_Callback_DefaultData_CdpAuthenticationResult(CallbackStub *self)
{
	DeleterPtrStub local;
	local.deleter = Take(self->owned.deleter);
	local.ptr = Take(self->owned.ptr);
	local.reset();
}
}   // namespace ns_bnet_Callback_DefaultData_CdpAuthenticationResult

// @f4 0x1426bdae0
namespace ns_bnet_Callback_SetData_AccountResult {
struct MovePair {
    void* ptr;
    void (*fn)(void*);

    void swap_with(MovePair& other) {
        void (*t_fn)(void*) = other.fn;
        other.fn = fn;
        fn = t_fn;
        void* t_ptr = other.ptr;
        other.ptr = ptr;
        ptr = t_ptr;
    }
};

struct Target {
    uint64_t unk00;
    uint64_t unk08;
    bool flag;
    MovePair pair;

    void bnet_Callback_SetData_AccountResult(MovePair* other);
};

// src: reasoned name (swaps callback pair and invokes old callback)
void Target::bnet_Callback_SetData_AccountResult(MovePair* other) {
    flag = true;
    other->swap_with(pair);
    if (other->fn) {
        other->fn(other->ptr);
    }
    other->ptr = 0;
}
}   // namespace ns_bnet_Callback_SetData_AccountResult

// @f4 0x1426be020
namespace ns_bnet_Callback_ctor_FixedString_40 {
struct ResponseInfo;
void bnet_impl_detail_FixedString_ctor_char_40(ResponseInfo* info, const ResponseInfo* other);

// src: RTTI bnet::Callback<FixedString, HttpResponseInfo>

// src: RTTI bnet::HttpResponseInfo
struct ResponseInfo {
    void* unknown000[9];
    ResponseInfo(const ResponseInfo& other) { bnet_impl_detail_FixedString_ctor_char_40(this, &other); }
};

// A fixed-capacity string.  src: RTTI bnet::FixedString
struct FixedString {
    uint64_t length;
    char data[0x208];
    FixedString() : length(0) { data[0] = 0; }
};

// src: RTTI bnet::Callback
struct CallbackHead {
    CallbackHead() {}
    virtual ~CallbackHead();
};

// src: RTTI bnet::Callback
struct Callback : CallbackHead {
    void* function;
    bool enabled;
    ResponseInfo info;
    void* context;
    int64_t id;
    char unknown070[8];
    FixedString text;
    FixedString error;

    Callback(const Callback& other);
    virtual ~Callback();
};

Callback::Callback(const Callback& other)
    : function(other.function), enabled(other.enabled), info(other.info), context(other.context),
      id(-1)
{
}
}   // namespace ns_bnet_Callback_ctor_FixedString_40

// @f4 0x1426bebc0
namespace ns_bnet_Callback_dtor_FixedString_40 {
extern "C" void* bnet_Callback_vftable_FixedString_40;
extern "C" void* bnet_BaseCallback_vftable;
extern "C" void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

struct Callback {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
    void* unk20;
    void* unk28;
};

extern "C" void bnet_Callback_dtor_FixedString(Callback* self)
{
    self->vtable = &bnet_Callback_vftable_FixedString_40;
    void* p = self->unk18;
    if (p != nullptr) {
        bnet_impl_detail_ToValue_ctor_helper(p);
        self->unk18 = nullptr;
        self->unk20 = nullptr;
        self->unk28 = nullptr;
    }
    self->vtable = &bnet_BaseCallback_vftable;
}
}   // namespace ns_bnet_Callback_dtor_FixedString_40

// @f4 0x1426bec00
namespace ns_bnet_Callback_dtor_CdpAuthenticationResult {

struct Callback : public CallbackBase {
    virtual ~Callback();
};

// src: PDB 1.10.155
Callback::~Callback() {
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace ns_bnet_Callback_dtor_CdpAuthenticationResult

// @f4 0x1426bfa30
namespace ns_bnet_Callback_BaseClone_FixedString_40 {
// src: PC_PDB_2019 0x1426bfa30

namespace bnet
{
    template <typename T>
    class UniquePtr
    {
    public:
        T* ptr;
        void (*deleter)(void*);

        template <typename U>
        UniquePtr(UniquePtr<U>&& o) : ptr(o.ptr), deleter(o.deleter)
        {
            o.ptr = nullptr;
            o.deleter = nullptr;
        }

        ~UniquePtr()
        {
            if (deleter) {
                deleter(ptr);
            }
        }
    };

    class BaseCallback
    {
    public:
        virtual ~BaseCallback();
        virtual void V1();
        virtual void V2();
        virtual UniquePtr<BaseCallback> BaseClone() const;
    };
}

class Callback : public bnet::BaseCallback
{
public:
    virtual bnet::UniquePtr<Callback> Clone() const = 0;
    bnet::UniquePtr<bnet::BaseCallback> BaseClone() const;
};

bnet::UniquePtr<bnet::BaseCallback> Callback::BaseClone() const
{
    return Clone();
}
}   // namespace ns_bnet_Callback_BaseClone_FixedString_40

// @f4 0x1426bfaa0
namespace ns_bnet_Callback_BaseClone_CdpAuthenticationResult {
// src: PC_PDB_2019 0x1426bfaa0

namespace bnet
{
    template <typename T>
    class UniquePtr
    {
    public:
        T* ptr;
        void (*deleter)(void*);

        template <typename U>
        UniquePtr(UniquePtr<U>&& o) : ptr(o.ptr), deleter(o.deleter)
        {
            o.ptr = nullptr;
            o.deleter = nullptr;
        }

        ~UniquePtr()
        {
            if (deleter) {
                deleter(ptr);
            }
        }
    };

    class BaseCallback
    {
    public:
        virtual ~BaseCallback();
        virtual void V1();
        virtual void V2();
        virtual UniquePtr<BaseCallback> BaseClone() const;
    };
}

class Callback : public bnet::BaseCallback
{
public:
    virtual bnet::UniquePtr<Callback> Clone() const = 0;
    bnet::UniquePtr<bnet::BaseCallback> BaseClone() const;
};

bnet::UniquePtr<bnet::BaseCallback> Callback::BaseClone() const
{
    return Clone();
}
}   // namespace ns_bnet_Callback_BaseClone_CdpAuthenticationResult

// @f4 0x1426bff60
namespace ns_bnet_Callback_GetData {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
};

void* bnet_Callback_GetData(UnkObject* self) {
    return &self->unk18;
}
}   // namespace ns_bnet_Callback_GetData

// @f4 0x1426bff70
namespace ns_bnet_Callback_GetError_FixedString_40 {
struct UnkObject {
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
    void* unk60;
};

void* bnet_Callback_GetError_FixedString_40(UnkObject* self) {
    return self->unk60;
}
}   // namespace ns_bnet_Callback_GetError_FixedString_40

// @f4 0x1426bff80
struct CallbackView
{
    void *field00;
    void *field08;
    void *field10;
    void *field18;
    void *field20;
    void *value;
};

void *bnet_Callback_GetError_CdpAuthenticationResult(const CallbackView *callback)
{
    return callback->value;
}

// @f4 0x1426bffe0
// Stand-in for the object whose field at +0x08 is handed back.
struct RefTarget {
    void* unk00;    // +0x00
    void* ptr08;    // +0x08
};

void* bnet_Callback_GetOperationId_FixedString_40(RefTarget* self)
{
    return self->ptr08;
}

// @f4 0x1426bfff0
namespace ns_bnet_Callback_GetOperationId_CdpAuthenticationResult {
// bnet_Callback_GetOperationId_CdpAuthenticationResult: 8-byte field getter at offset 0x8.
// src: reasoned â€” plain qword getter shape.
struct Self {
    void* f00;
    long long value;
};

long long bnet_Callback_GetOperationId_CdpAuthenticationResult(Self* self) {
    return self->value;
}
}   // namespace ns_bnet_Callback_GetOperationId_CdpAuthenticationResult

// @f4 0x1426c00e0
namespace ns_bnet_Callback_MakePtr_FixedString_40 {
// bnet_Callback_MakePtr_FixedString_40: virtual function 4 with its last argument 0, returning its result by value.
// src: reasoned (name unknown)
struct Result {
    Result();
    Result(const Result& a_other);

    uint64_t unk00;  // 00
};

class Object {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual Result Unk04(void* a_arg1, void* a_arg2, uint32_t a_arg3);  // 20

    Result bnet_Callback_MakePtr_FixedString_40(void* a_arg1, void* a_arg2);
};

Result Object::bnet_Callback_MakePtr_FixedString_40(void* a_arg1, void* a_arg2)
{
    return Unk04(a_arg1, a_arg2, 0);
}
}   // namespace ns_bnet_Callback_MakePtr_FixedString_40

// @f4 0x1426c0100
namespace ns_bnet_Callback_MakePtr_CdpAuthenticationResult {
// bnet_Callback_MakePtr_CdpAuthenticationResult: virtual function 4 with its last argument 0, returning its result by value.
// src: reasoned (name unknown)
struct Result {
    Result();
    Result(const Result& a_other);

    uint64_t unk00;  // 00
};

class Object {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual Result Unk04(void* a_arg1, void* a_arg2, uint32_t a_arg3);  // 20

    Result bnet_Callback_MakePtr_CdpAuthenticationResult(void* a_arg1, void* a_arg2);
};

Result Object::bnet_Callback_MakePtr_CdpAuthenticationResult(void* a_arg1, void* a_arg2)
{
    return Unk04(a_arg1, a_arg2, 0);
}
}   // namespace ns_bnet_Callback_MakePtr_CdpAuthenticationResult

// @f4 0x1426c0340
namespace ns_bnet_Callback_MoveData_FixedString_40 {
extern "C" {
    void bnet_Callback_DefaultData_FixedString_40(void* self);
}

struct TargetObject {
    uint64_t unk_field_00;
    uint64_t unk_field_08;
    uint8_t flag_10;
    uint32_t unk_field_1;
    uint16_t unk_field_2;
    uint8_t unk_field_3;
    uint64_t unk_field_18;
};

void* bnet_Callback_MoveData_FixedString(TargetObject* self) {
    if (self->flag_10 == 0) {
        bnet_Callback_DefaultData_FixedString_40(self);
        return (void*)((uint8_t*)self + 0x18);
    }
    return (void*)((uint8_t*)self + 0x18);
}
}   // namespace ns_bnet_Callback_MoveData_FixedString_40

// @f4 0x1426c0370
namespace ns_bnet_Callback_MoveData_CdpAuthenticationResult {
// src: placeholder name bnet_Callback_MoveData_CdpAuthenticationResult (no PDB entry for this address)
// A Bethesda.net callback object's data accessor: when no data has been set it first clears the owning pointer
// (pointer and custom deleter moved into a local, released through the deleter, destructor runs it once more on
// null), then returns a reference to the owned pointer.
struct DeleterPtrStub {
	void *ptr;
	void (*deleter)(void *);

	DeleterPtrStub() : ptr(0), deleter(0) {}
	~DeleterPtrStub()
	{
		if (deleter) {
			deleter(ptr);
		}
	}
	void reset()
	{
		if (deleter) {
			deleter(ptr);
		}
		ptr = 0;
	}
};

template <class T>
inline T Take(T &slot)
{
	T taken = slot;
	slot = 0;
	return taken;
}

struct CallbackStub {
	char pad[0x10];
	bool dataSet;
	char pad2[7];
	DeleterPtrStub owned;
};

DeleterPtrStub *bnet_Callback_MoveData_CdpAuthenticationResult(CallbackStub *self)
{
	if (!self->dataSet) {
		DeleterPtrStub local;
		local.deleter = Take(self->owned.deleter);
		local.ptr = Take(self->owned.ptr);
		local.reset();
	}
	return &self->owned;
}
}   // namespace ns_bnet_Callback_MoveData_CdpAuthenticationResult

// @f4 0x1426c19a0
namespace ns_bnet_Callback_SetData_BeamUserData {
struct MovePair {
    void* ptr;
    void (*fn)(void*);

    void swap_with(MovePair& other) {
        void (*t_fn)(void*) = other.fn;
        other.fn = fn;
        fn = t_fn;
        void* t_ptr = other.ptr;
        other.ptr = ptr;
        ptr = t_ptr;
    }
};

struct Target {
    uint64_t unk00;
    uint64_t unk08;
    bool flag;
    MovePair pair;

    void bnet_Callback_SetData_BeamUserData(MovePair* other);
};

// src: reasoned name (swaps callback pair and invokes old callback)
void Target::bnet_Callback_SetData_BeamUserData(MovePair* other) {
    flag = true;
    other->swap_with(pair);
    if (other->fn) {
        other->fn(other->ptr);
    }
    other->ptr = 0;
}
}   // namespace ns_bnet_Callback_SetData_BeamUserData

// @f4 0x1426c2350
// Stand-in for the object holding the pointer at +0x28.
struct SlotTarget28 {
    void* unk00;    // +0x00
    void* unk08;    // +0x08
    void* unk10;    // +0x10
    void* unk18;    // +0x18
    void* unk20;    // +0x20
    void* ptr28;    // +0x28
};

void bnet_Callback_SetError_BeamUserData(SlotTarget28* self, void* value)
{
    self->ptr28 = value;
}

// @f4 0x1426c2510
namespace ns_bnet_Callback_SetStatus_BeamUserData {
void* __cdecl bnet_HttpResponseInfo_operator_assign(void* destination, const void* source);

struct RequestPayloadHolder {
    __int64 unk0;
    __int64 unk8;
    __int64 unk10;
    __int64 unk18;
    __int64 unk20;
    __int64 unk28;
    __int64 payload;
};

// src: reasoned forwarder to the payload copy at 0x1425fc200
void* __cdecl ForwardRequestPayload(RequestPayloadHolder* holder, const void* source)
{
    return bnet_HttpResponseInfo_operator_assign(&holder->payload, source);
}
}   // namespace ns_bnet_Callback_SetStatus_BeamUserData

// @f4 0x1426c3390
namespace ns_bnet_Callback_SetError_BeamAuthResult {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void bnet_Callback_SetError_BeamAuthResult(UnkObject* self, void* value) {
    self->unk28 = value;
}
}   // namespace ns_bnet_Callback_SetError_BeamAuthResult

// @f4 0x1426c3d30
namespace ns_bnet_Callback_SetData_UpgradeTokenResult {
struct MovePair {
    void* ptr;
    void (*fn)(void*);

    void swap_with(MovePair& other) {
        void (*t_fn)(void*) = other.fn;
        other.fn = fn;
        fn = t_fn;
        void* t_ptr = other.ptr;
        other.ptr = ptr;
        ptr = t_ptr;
    }
};

struct Target {
    uint64_t unk00;
    uint64_t unk08;
    bool flag;
    MovePair pair;

    void bnet_Callback_SetData_UpgradeTokenResult(MovePair* other);
};

// src: reasoned name (swaps callback pair and invokes old callback)
void Target::bnet_Callback_SetData_UpgradeTokenResult(MovePair* other) {
    flag = true;
    other->swap_with(pair);
    if (other->fn) {
        other->fn(other->ptr);
    }
    other->ptr = 0;
}
}   // namespace ns_bnet_Callback_SetData_UpgradeTokenResult

// @f4 0x1426c4880
namespace ns_bnet_Callback_SetError_UpgradeTokenResult {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void bnet_Callback_SetError_UpgradeTokenResult(UnkObject* self, void* value) {
    self->unk28 = value;
}
}   // namespace ns_bnet_Callback_SetError_UpgradeTokenResult

// @f4 0x1426c4a40
namespace ns_bnet_Callback_SetStatus_UpgradeTokenResult {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
};

void bnet_HttpResponseInfo_operator_assign(void*);

void bnet_Callback_SetStatus_UpgradeTokenResult(Object* apArg1)
{
    bnet_HttpResponseInfo_operator_assign(&apArg1->m30);
}
}   // namespace ns_bnet_Callback_SetStatus_UpgradeTokenResult

// @f4 0x1426c74e0
namespace ns_bnet_Callback_SetStatus_UniquePtr_ExternalAccountInfo_2 {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
};

void bnet_HttpResponseInfo_operator_assign(void*);

void bnet_Callback_SetStatus_UniquePtr_ExternalAccountInfo_2(Object* apArg1)
{
    bnet_HttpResponseInfo_operator_assign(&apArg1->m30);
}
}   // namespace ns_bnet_Callback_SetStatus_UniquePtr_ExternalAccountInfo_2

// @f4 0x1426dbf10
namespace ns_bnet_Callback_SetData_CdpAuthenticationResult {
struct ExchangeState
{
    unsigned char pad00[0x10];
    uint8_t flag10;
    unsigned char pad11[0x07];
    void* value18;
    void* value20;
};

struct ExchangeOther
{
    void* value00;
    void* deleter08;
};

// src: reasoned name (no PDB entry for 0x1426dbf10)
void bnet_Callback_SetData_CdpAuthenticationResult(ExchangeState* state, ExchangeOther* other)
{
    state->flag10 = 1;

    void* temp20;
    temp20 = (&other->deleter08)[0];
    void* __restrict old20 = (&state->value20)[0];
    (&state->value20)[0] = temp20;
    (&other->deleter08)[0] = old20;

    void* __restrict old18;
    old18 = (&state->value18)[0];
    auto t1 = other->value00;
    (&state->value18)[0] = (t1);
    void* deleter;
    deleter = (&other->deleter08)[0];
    (&other->value00)[0] = old18;

    if (deleter)
        reinterpret_cast<void (*)(void*)>(deleter)(old18);

    other->value00 = nullptr;
}
}   // namespace ns_bnet_Callback_SetData_CdpAuthenticationResult

// @f4 0x1426dca70
namespace ns_bnet_Callback_SetError_CdpAuthenticationResult {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void bnet_Callback_SetError_CdpAuthenticationResult(UnkObject* self, void* value) {
    self->unk28 = value;
}
}   // namespace ns_bnet_Callback_SetError_CdpAuthenticationResult

// @f4 0x1426dcc30
namespace ns_bnet_Callback_SetStatus_CdpAuthenticationResult {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
};

void bnet_HttpResponseInfo_operator_assign(void*);

void bnet_Callback_SetStatus_CdpAuthenticationResult(Object* apArg1)
{
    bnet_HttpResponseInfo_operator_assign(&apArg1->m30);
}
}   // namespace ns_bnet_Callback_SetStatus_CdpAuthenticationResult

// @f4 0x1426dd4d0
namespace ns_bnet_Callback_SetData_FixedString_40 {
// A text buffer with 40 bytes of inline storage; a heap block replaces it when the text outgrows it.
struct TextBuffer6dd4d0
{
	char* m_heapBegin;
	char* m_cursor;
	char* m_heapEnd;
	unsigned long long m_length;
	char m_inline[40];

	unsigned long long HeapCapacity() const { return m_heapEnd - m_heapBegin; }
	void Clear()
	{
		m_length = 0;
		m_inline[0] = 0;
		m_cursor = m_heapBegin;
	}
};

// Takes over the other buffer's heap block.
void std_vector_char_bnet_impl_StdAllocator_char_operator_assign(TextBuffer6dd4d0* a_buffer, TextBuffer6dd4d0* a_other);
// Appends a_length bytes of text.
void bnet_impl_detail_FixedString_Append_40_uint64(TextBuffer6dd4d0* a_buffer, const char* a_text, unsigned long long a_length);

// An object with a flag at +0x10 and a text buffer at +0x18.
struct TextHolder6dd4d0
{
	void*             unk00;   // 00
	void*             unk08;   // 08
	bool              m_set;   // 10
	TextBuffer6dd4d0  m_text;  // 18

	void bnet_Callback_SetData_FixedString_40(TextBuffer6dd4d0* a_other);
};

// Marks the holder set and moves the other buffer's text into its own: a heap block is taken over (with the length),
// inline text is copied; the other buffer is left empty.
void TextHolder6dd4d0::bnet_Callback_SetData_FixedString_40(TextBuffer6dd4d0* a_other)
{
	m_set = true;
	TextBuffer6dd4d0& text = m_text;
	text.Clear();
	if (a_other->HeapCapacity()) {
		std_vector_char_bnet_impl_StdAllocator_char_operator_assign(&text, a_other);
		text.m_length = a_other->m_length;
	} else {
		bnet_impl_detail_FixedString_Append_40_uint64(&text, a_other->m_inline, a_other->m_length);
	}
	a_other->Clear();
}
}   // namespace ns_bnet_Callback_SetData_FixedString_40

// @f4 0x1426ddbe0
// Stand-in for the object holding the pointer at +0x60.
struct SlotTarget60 {
    void* unk00;    // +0x00
    void* unk08;    // +0x08
    void* unk10;    // +0x10
    void* unk18;    // +0x18
    void* unk20;    // +0x20
    void* unk28;    // +0x28
    void* unk30;    // +0x30
    void* unk38;    // +0x38
    void* unk40;    // +0x40
    void* unk48;    // +0x48
    void* unk50;    // +0x50
    void* unk58;    // +0x58
    void* ptr60;    // +0x60
};

void bnet_Callback_SetError_FixedString_40(SlotTarget60* self, void* value)
{
    self->ptr60 = value;
}

// @f4 0x1426ddda0
namespace ns_bnet_Callback_SetStatus_FixedString_40 {
extern "C" void bnet_HttpResponseInfo_operator_assign(void* dst, void* src);

namespace bnet
{
    struct HttpResponseHolder
    {
        char m_pad[0x68];
        char m_responseInfo;

        void MoveResponseInfo(void* src);
    };

    // src: reasoned name (adjusts this by +0x68 to the embedded HttpResponseInfo and forwards to bnet_HttpResponseInfo_operator_assign, adjacent to OnHttpError at 0x1426ddc40)
    void HttpResponseHolder::MoveResponseInfo(void* src)
    {
        bnet_HttpResponseInfo_operator_assign(&m_responseInfo, src);
    }
}
}   // namespace ns_bnet_Callback_SetStatus_FixedString_40

// @f4 0x1426dddd0
namespace ns_bnet_Callback_SetData_BeamAuthResult {
struct MovePair {
    void* ptr;
    void (*fn)(void*);

    void swap_with(MovePair& other) {
        void (*t_fn)(void*) = other.fn;
        other.fn = fn;
        fn = t_fn;
        void* t_ptr = other.ptr;
        other.ptr = ptr;
        ptr = t_ptr;
    }
};

struct Target {
    uint64_t unk00;
    uint64_t unk08;
    bool flag;
    MovePair pair;

    void bnet_Callback_SetData_BeamAuthResult(MovePair* other);
};

// src: reasoned name (swaps callback pair and invokes old callback)
void Target::bnet_Callback_SetData_BeamAuthResult(MovePair* other) {
    flag = true;
    other->swap_with(pair);
    if (other->fn) {
        other->fn(other->ptr);
    }
    other->ptr = 0;
}
}   // namespace ns_bnet_Callback_SetData_BeamAuthResult
