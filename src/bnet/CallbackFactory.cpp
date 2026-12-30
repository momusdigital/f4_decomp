// Functions of bnet/CallbackFactory in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <bitset>
#include <new>
#include <memory>
#include <atomic>
#include <intrin.h>
#include <stdint.h>
#include <type_traits>
#include <chrono>
#include <vector>
#include <stdarg.h>
#include <cstdint>
#include <string.h>
#include <utility>
#include <algorithm>
#include <cstdarg>
#include <xmmintrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <windows.h>
#include <Windows.h>
#include "shared/RespText.h"

// @f4 0x1425aebe0
namespace ns_bnet_CallbackFactory_Create_EmptyTerminationCB {
extern "C" {
    extern const void* const bnet_Callback_bnet_BNetError_bnet_HttpResponseInfo_vftable[];
    extern const void* const bnet_EmptyTerminationCB_vftable[];
    extern void* (__fastcall *bnet_impl_Memory_s_allocator)(size_t, const void*, void*, void*, uint32_t);
    void bnet_impl_UniquePtrFactory_Create_bnet_EmptyTerminationCB(void* self, void* cb);
}

struct HttpResp {
    size_t status;
    uint64_t state;
    RespText<0x208> textBuf;
    RespText<0x200> headerBuf;

    void Reset()
    {
        status = (size_t)-1;
        textBuf.Clear();
        headerBuf.Clear();
    }
};

struct CallbackBase {
    const void* vtbl;
    uint64_t context;
    uint8_t enabled;
    uint8_t pad11[0xf];
    uint64_t m20;
    HttpResp resp;

    CallbackBase(const CallbackBase& o)
        : vtbl(bnet_Callback_bnet_BNetError_bnet_HttpResponseInfo_vftable), context(o.context), enabled(o.enabled), m20(0)
    {
        resp.Reset();
    }
};

struct DerivedCB : CallbackBase {
    DerivedCB(const CallbackBase& o)
        : CallbackBase(o)
    {
        vtbl = bnet_EmptyTerminationCB_vftable;
    }

    void* operator new(size_t sz, const void* a2, void* a3, void* a4, uint32_t z)
    {
        return bnet_impl_Memory_s_allocator(sz, a2, a3, a4, z);
    }

    void operator delete(void*, const void*, void*, void*, uint32_t) {}
};

struct CallbackHandle {
    void* cb;

    // src: reasoned name
    CallbackHandle(const CallbackBase* src, void* a3, void* a4);
};

// Allocates and copy-constructs a bnet EmptyTerminationCB wrapper, then registers it.
CallbackHandle::CallbackHandle(const CallbackBase* src, void* a3, void* a4)
{
    bnet_impl_UniquePtrFactory_Create_bnet_EmptyTerminationCB(this, new (src, a3, a4, 0) DerivedCB(*src));
}
}   // namespace ns_bnet_CallbackFactory_Create_EmptyTerminationCB

// @f4 0x1425aec80
namespace ns_bnet_CallbackFactory_Create_EmptyTerminationCB_2 {
extern "C" {
    extern const void* const bnet_Callback_bnet_BNetError_bnet_HttpResponseInfo_vftable[];
    extern const void* const bnet_EmptyTerminationCB_vftable[];
    extern void* (__fastcall *bnet_impl_Memory_s_allocator)(size_t, const void*, void*, void*, uint32_t);
    void bnet_impl_UniquePtrFactory_Create_bnet_EmptyTerminationCB(void* self, void* cb);
}

struct HttpResp {
    size_t status;
    uint64_t state;
    RespText<0x208> textBuf;
    RespText<0x200> headerBuf;

    void Reset()
    {
        status = (size_t)-1;
        textBuf.Clear();
        headerBuf.Clear();
    }
};

struct CallbackBase {
    const void* vtbl;
    uint64_t context;
    uint8_t enabled;
    uint8_t pad11[0xf];
    uint64_t m20;
    HttpResp resp;

    CallbackBase(const CallbackBase& o)
        : vtbl(bnet_Callback_bnet_BNetError_bnet_HttpResponseInfo_vftable), context(o.context), enabled(o.enabled), m20(0)
    {
        resp.Reset();
    }
};

struct DerivedCB : CallbackBase {
    DerivedCB(const CallbackBase& o)
        : CallbackBase(o)
    {
        vtbl = bnet_EmptyTerminationCB_vftable;
    }

    void* operator new(size_t sz, const void* a2, void* a3, void* a4, uint32_t z)
    {
        return bnet_impl_Memory_s_allocator(sz, a2, a3, a4, z);
    }

    void operator delete(void*, const void*, void*, void*, uint32_t) {}
};

struct CallbackHandle {
    void* cb;

    // src: reasoned name
    CallbackHandle(const CallbackBase* src, void* a3, void* a4);
};

// Allocates and copy-constructs a bnet EmptyTerminationCB wrapper, then registers it.
CallbackHandle::CallbackHandle(const CallbackBase* src, void* a3, void* a4)
{
    bnet_impl_UniquePtrFactory_Create_bnet_EmptyTerminationCB(this, new (src, a3, a4, 0) DerivedCB(*src));
}
}   // namespace ns_bnet_CallbackFactory_Create_EmptyTerminationCB_2

// @f4 0x1425de230
namespace ns_bnet_CallbackFactory_Create_CallbackWrapper_Callback_bnet_std {
extern "C" {
    extern const void* const bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable[];
    extern const void* const bnet_CallbackWrapper_vftable_lambda_bcae189c[];
    extern void* (__fastcall *bnet_impl_Memory_s_allocator)(size_t, const void*, void*, void*, uint32_t);
    void bnet_impl_UniquePtrFactory_Create_lambda_bcae189c(void* self, void* cb);
}

struct HttpResp {
    size_t status;
    uint64_t state;
    RespText<0x208> textBuf;
    RespText<0x208> headerBuf;

    void Reset()
    {
        status = (size_t)-1;
        textBuf.Clear();
        headerBuf.Clear();
    }
};

struct CallbackBase {
    const void* vtbl;
    uint64_t context;
    uint8_t enabled;
    uint8_t pad11[0x7];
    uint64_t m20;
    HttpResp resp;

    CallbackBase(const CallbackBase& o)
        : vtbl(bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable), context(o.context), enabled(o.enabled), m20(0)
    {
        resp.Reset();
    }
};

struct DerivedCB : CallbackBase {
    DerivedCB(const CallbackBase& o)
        : CallbackBase(o)
    {
        vtbl = bnet_CallbackWrapper_vftable_lambda_bcae189c;
    }

    void* operator new(size_t sz, const void* a2, void* a3, void* a4, uint32_t z)
    {
        return bnet_impl_Memory_s_allocator(sz, a2, a3, a4, z);
    }

    void operator delete(void*, const void*, void*, void*, uint32_t) {}
};

struct CallbackHandle {
    void* cb;

    // src: reasoned name
    CallbackHandle(const CallbackBase* src, void* a3, void* a4);
};

// Allocates and copy-constructs a bnet EmptyTerminationCB wrapper, then registers it.
CallbackHandle::CallbackHandle(const CallbackBase* src, void* a3, void* a4)
{
    bnet_impl_UniquePtrFactory_Create_lambda_bcae189c(this, new (src, a3, a4, 0) DerivedCB(*src));
}
}   // namespace ns_bnet_CallbackFactory_Create_CallbackWrapper_Callback_bnet_std

// @f4 0x1425de2d0
namespace ns_bnet_CallbackFactory_Create_CallbackWrapper_Callback_bnet_std_2 {
extern "C" {
    extern const void* const bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable[];
    extern const void* const bnet_CallbackWrapper_vftable_lambda_bcae189c[];
    extern void* (__fastcall *bnet_impl_Memory_s_allocator)(size_t, const void*, void*, void*, uint32_t);
    void bnet_impl_UniquePtrFactory_Create_lambda_bcae189c(void* self, void* cb);
}

struct HttpResp {
    size_t status;
    uint64_t state;
    RespText<0x208> textBuf;
    RespText<0x208> headerBuf;

    void Reset()
    {
        status = (size_t)-1;
        textBuf.Clear();
        headerBuf.Clear();
    }
};

struct CallbackBase {
    const void* vtbl;
    uint64_t context;
    uint8_t enabled;
    uint8_t pad11[7];
    uint64_t fn;
    HttpResp resp;

    CallbackBase(const CallbackBase& o)
        : vtbl(bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable), context(o.context), enabled(o.enabled), fn(o.fn)
    {
        resp.Reset();
    }
};

struct DerivedCB : CallbackBase {
    DerivedCB(const CallbackBase& o)
        : CallbackBase(o)
    {
        vtbl = bnet_CallbackWrapper_vftable_lambda_bcae189c;
    }

    void* operator new(size_t sz, const void* a2, void* a3, void* a4, uint32_t z)
    {
        return bnet_impl_Memory_s_allocator(sz, a2, a3, a4, z);
    }

    void operator delete(void*, const void*, void*, void*, uint32_t) {}
};

struct CallbackHandle {
    void* cb;

    // src: reasoned name
    CallbackHandle(const CallbackBase* src, void* a3, void* a4);
};

// Allocates and copy-constructs a bnet CallbackWrapper, then registers it.
CallbackHandle::CallbackHandle(const CallbackBase* src, void* a3, void* a4)
{
    bnet_impl_UniquePtrFactory_Create_lambda_bcae189c(this, new (src, a3, a4, 0) DerivedCB(*src));
}
}   // namespace ns_bnet_CallbackFactory_Create_CallbackWrapper_Callback_bnet_std_2

// @f4 0x1425de3a0
namespace ns_bnet_CallbackFactory_Create_CallbackWrapper_Callback_bnet_std_3 {
extern "C" {
    extern const void* const bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable[];
    extern const void* const bnet_CallbackWrapper_vftable_lambda_c211967a[];
    extern void* (__fastcall *bnet_impl_Memory_s_allocator)(size_t, const void*, void*, void*, uint32_t);
    void bnet_impl_UniquePtrFactory_Create_lambda_c211967a(void* self, void* cb);
}

struct HttpResp {
    size_t status;
    uint64_t state;
    RespText<0x208> textBuf;
    RespText<0x208> headerBuf;

    void Reset()
    {
        status = (size_t)-1;
        textBuf.Clear();
        headerBuf.Clear();
    }
};

struct CallbackBase {
    const void* vtbl;
    uint64_t context;
    uint8_t enabled;
    uint8_t pad11[0x7];
    uint64_t m20;
    HttpResp resp;

    CallbackBase(const CallbackBase& o)
        : vtbl(bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable), context(o.context), enabled(o.enabled), m20(0)
    {
        resp.Reset();
    }
};

struct DerivedCB : CallbackBase {
    DerivedCB(const CallbackBase& o)
        : CallbackBase(o)
    {
        vtbl = bnet_CallbackWrapper_vftable_lambda_c211967a;
    }

    void* operator new(size_t sz, const void* a2, void* a3, void* a4, uint32_t z)
    {
        return bnet_impl_Memory_s_allocator(sz, a2, a3, a4, z);
    }

    void operator delete(void*, const void*, void*, void*, uint32_t) {}
};

struct CallbackHandle {
    void* cb;

    // src: reasoned name
    CallbackHandle(const CallbackBase* src, void* a3, void* a4);
};

// Allocates and copy-constructs a bnet EmptyTerminationCB wrapper, then registers it.
CallbackHandle::CallbackHandle(const CallbackBase* src, void* a3, void* a4)
{
    bnet_impl_UniquePtrFactory_Create_lambda_c211967a(this, new (src, a3, a4, 0) DerivedCB(*src));
}
}   // namespace ns_bnet_CallbackFactory_Create_CallbackWrapper_Callback_bnet_std_3

// @f4 0x1425de440
namespace ns_bnet_CallbackFactory_Create_CallbackWrapper_Callback_bnet_std_4 {
extern "C" {
    extern const void* const bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable[];
    extern const void* const bnet_CallbackWrapper_vftable_lambda_c211967a[];
    extern void* (__fastcall *bnet_impl_Memory_s_allocator)(size_t, const void*, void*, void*, uint32_t);
    void bnet_impl_UniquePtrFactory_Create_lambda_c211967a(void* self, void* cb);
}

struct HdrBuf {
    size_t len;
    char text[0x208];

    HdrBuf() : len(0) {
        text[0] = '\0';
    }
};

struct CallbackBase {
    const void* vtbl;
    uint64_t context;
    uint8_t enabled;
    uint8_t pad11[7];
    uint64_t m18;
    struct Resp {
        size_t status;
        uint64_t state;
        RespText<0x208> textBuf;

        void Reset() {
            status = (size_t)-1;
            textBuf.Clear();
        }
    } resp;

    CallbackBase(const CallbackBase& o)
        : vtbl(bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable), context(o.context), enabled(o.enabled), m18(o.m18)
    {
        resp.Reset();
    }
};

struct DerivedCB : CallbackBase {
    HdrBuf headerBuf;

    DerivedCB(const CallbackBase& o)
        : CallbackBase(o)
    {
        vtbl = bnet_CallbackWrapper_vftable_lambda_c211967a;
    }
};

struct CallbackHandle {
    void* cb;

    // src: reasoned name
    CallbackHandle(const CallbackBase* src, void* a3, void* a4);
};

// Allocates and constructs a callback wrapper object, then registers it.
CallbackHandle::CallbackHandle(const CallbackBase* src, void* a3, void* a4) {
    void* mem = bnet_impl_Memory_s_allocator(sizeof(DerivedCB), src, a3, a4, 0);
    DerivedCB* p = mem ? new (mem) DerivedCB(*src) : 0;
    bnet_impl_UniquePtrFactory_Create_lambda_c211967a(this, p);
}
}   // namespace ns_bnet_CallbackFactory_Create_CallbackWrapper_Callback_bnet_std_4

// @f4 0x1425ee200
namespace ns_bnet_CallbackFactory_Create_CallbackWrapper_Callback_bnet_std_5 {
extern "C" {
    extern const void* const bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable[];
    extern const void* const bnet_CallbackWrapper_vftable_lambda_9399aef1[];
    extern void* (__fastcall *bnet_impl_Memory_s_allocator)(size_t, const void*, void*, void*, uint32_t);
    void bnet_impl_UniquePtrFactory_Create_lambda_9399aef1(void* self, void* cb);
}

struct HttpResp {
    size_t status;
    uint64_t state;
    RespText<0x208> textBuf;
    RespText<0x208> headerBuf;

    void Reset()
    {
        status = (size_t)-1;
        textBuf.Clear();
        headerBuf.Clear();
    }
};

struct CallbackBase {
    const void* vtbl;
    uint64_t context;
    uint8_t enabled;
    uint8_t pad11[0x7];
    uint64_t m20;
    HttpResp resp;

    CallbackBase(const CallbackBase& o)
        : vtbl(bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable), context(o.context), enabled(o.enabled), m20(0)
    {
        resp.Reset();
    }
};

struct DerivedCB : CallbackBase {
    DerivedCB(const CallbackBase& o)
        : CallbackBase(o)
    {
        vtbl = bnet_CallbackWrapper_vftable_lambda_9399aef1;
    }

    void* operator new(size_t sz, const void* a2, void* a3, void* a4, uint32_t z)
    {
        return bnet_impl_Memory_s_allocator(sz, a2, a3, a4, z);
    }

    void operator delete(void*, const void*, void*, void*, uint32_t) {}
};

struct CallbackHandle {
    void* cb;

    // src: reasoned name
    CallbackHandle(const CallbackBase* src, void* a3, void* a4);
};

// Allocates and copy-constructs a bnet EmptyTerminationCB wrapper, then registers it.
CallbackHandle::CallbackHandle(const CallbackBase* src, void* a3, void* a4)
{
    bnet_impl_UniquePtrFactory_Create_lambda_9399aef1(this, new (src, a3, a4, 0) DerivedCB(*src));
}
}   // namespace ns_bnet_CallbackFactory_Create_CallbackWrapper_Callback_bnet_std_5

// @f4 0x1425ee2a0
namespace ns_bnet_CallbackFactory_Create_CallbackWrapper_Callback_bnet_std_6 {
extern "C" {
    extern const void* const bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable[];
    extern const void* const bnet_CallbackWrapper_vftable_lambda_9399aef1[];
    extern void* (__fastcall *bnet_impl_Memory_s_allocator)(size_t, const void*, void*, void*, uint32_t);
    void bnet_impl_UniquePtrFactory_Create_lambda_9399aef1(void* self, void* cb);
}

struct HdrBuf {
    size_t len;
    char text[0x208];

    HdrBuf() : len(0) {
        text[0] = '\0';
    }
};

struct CallbackBase {
    const void* vtbl;
    uint64_t context;
    uint8_t enabled;
    uint8_t pad11[7];
    uint64_t m18;
    struct Resp {
        size_t status;
        uint64_t state;
        RespText<0x208> textBuf;

        void Reset() {
            status = (size_t)-1;
            textBuf.Clear();
        }
    } resp;

    CallbackBase(const CallbackBase& o)
        : vtbl(bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable), context(o.context), enabled(o.enabled), m18(o.m18)
    {
        resp.Reset();
    }
};

struct DerivedCB : CallbackBase {
    HdrBuf headerBuf;

    DerivedCB(const CallbackBase& o)
        : CallbackBase(o)
    {
        vtbl = bnet_CallbackWrapper_vftable_lambda_9399aef1;
    }
};

struct CallbackHandle {
    void* cb;

    // src: reasoned name
    CallbackHandle(const CallbackBase* src, void* a3, void* a4);
};

// Allocates and constructs a callback wrapper object, then registers it.
CallbackHandle::CallbackHandle(const CallbackBase* src, void* a3, void* a4) {
    void* mem = bnet_impl_Memory_s_allocator(sizeof(DerivedCB), src, a3, a4, 0);
    DerivedCB* p = mem ? new (mem) DerivedCB(*src) : 0;
    bnet_impl_UniquePtrFactory_Create_lambda_9399aef1(this, p);
}
}   // namespace ns_bnet_CallbackFactory_Create_CallbackWrapper_Callback_bnet_std_6

// @f4 0x1425ee370
namespace ns_bnet_CallbackFactory_Create_CallbackWrapper_Callback_bnet_std_7 {
extern "C" {
    extern const void* const bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable[];
    extern const void* const bnet_CallbackWrapper_vftable_lambda_d7c73fab[];
    extern void* (__fastcall *bnet_impl_Memory_s_allocator)(size_t, const void*, void*, void*, uint32_t);
    void bnet_impl_UniquePtrFactory_Create_lambda_d7c73fab(void* self, void* cb);
}

struct HttpResp {
    size_t status;
    uint64_t state;
    RespText<0x208> textBuf;
    RespText<0x208> headerBuf;

    void Reset()
    {
        status = (size_t)-1;
        textBuf.Clear();
        headerBuf.Clear();
    }
};

struct CallbackBase {
    const void* vtbl;
    uint64_t context;
    uint8_t enabled;
    uint8_t pad11[0x7];
    uint64_t m20;
    HttpResp resp;

    CallbackBase(const CallbackBase& o)
        : vtbl(bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable), context(o.context), enabled(o.enabled), m20(0)
    {
        resp.Reset();
    }
};

struct DerivedCB : CallbackBase {
    DerivedCB(const CallbackBase& o)
        : CallbackBase(o)
    {
        vtbl = bnet_CallbackWrapper_vftable_lambda_d7c73fab;
    }

    void* operator new(size_t sz, const void* a2, void* a3, void* a4, uint32_t z)
    {
        return bnet_impl_Memory_s_allocator(sz, a2, a3, a4, z);
    }

    void operator delete(void*, const void*, void*, void*, uint32_t) {}
};

struct CallbackHandle {
    void* cb;

    // src: reasoned name
    CallbackHandle(const CallbackBase* src, void* a3, void* a4);
};

// Allocates and copy-constructs a bnet EmptyTerminationCB wrapper, then registers it.
CallbackHandle::CallbackHandle(const CallbackBase* src, void* a3, void* a4)
{
    bnet_impl_UniquePtrFactory_Create_lambda_d7c73fab(this, new (src, a3, a4, 0) DerivedCB(*src));
}
}   // namespace ns_bnet_CallbackFactory_Create_CallbackWrapper_Callback_bnet_std_7

// @f4 0x1425ee410
namespace ns_bnet_CallbackFactory_Create_CallbackWrapper_Callback_bnet_std_8 {
extern "C" {
    extern const void* const bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable[];
    extern const void* const bnet_CallbackWrapper_vftable_lambda_d7c73fab[];
    extern void* (__fastcall *bnet_impl_Memory_s_allocator)(size_t, const void*, void*, void*, uint32_t);
    void bnet_impl_UniquePtrFactory_Create_lambda_d7c73fab(void* self, void* cb);
}

struct HdrBuf {
    size_t len;
    char text[0x208];

    HdrBuf() : len(0) {
        text[0] = '\0';
    }
};

struct CallbackBase {
    const void* vtbl;
    uint64_t context;
    uint8_t enabled;
    uint8_t pad11[7];
    uint64_t m18;
    struct Resp {
        size_t status;
        uint64_t state;
        RespText<0x208> textBuf;

        void Reset() {
            status = (size_t)-1;
            textBuf.Clear();
        }
    } resp;

    CallbackBase(const CallbackBase& o)
        : vtbl(bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable), context(o.context), enabled(o.enabled), m18(o.m18)
    {
        resp.Reset();
    }
};

struct DerivedCB : CallbackBase {
    HdrBuf headerBuf;

    DerivedCB(const CallbackBase& o)
        : CallbackBase(o)
    {
        vtbl = bnet_CallbackWrapper_vftable_lambda_d7c73fab;
    }
};

struct CallbackHandle {
    void* cb;

    // src: reasoned name
    CallbackHandle(const CallbackBase* src, void* a3, void* a4);
};

// Allocates and constructs a callback wrapper object, then registers it.
CallbackHandle::CallbackHandle(const CallbackBase* src, void* a3, void* a4) {
    void* mem = bnet_impl_Memory_s_allocator(sizeof(DerivedCB), src, a3, a4, 0);
    DerivedCB* p = mem ? new (mem) DerivedCB(*src) : 0;
    bnet_impl_UniquePtrFactory_Create_lambda_d7c73fab(this, p);
}
}   // namespace ns_bnet_CallbackFactory_Create_CallbackWrapper_Callback_bnet_std_8

// @f4 0x1425f8c00
namespace ns_bnet_CallbackFactory_Create_CallbackWrapper_Callback_bnet_std_9 {
extern "C" {
    extern const void* const bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable[];
    extern const void* const bnet_CallbackWrapper_vftable_lambda_ede56f28[];
    extern void* (__fastcall *bnet_impl_Memory_s_allocator)(size_t, const void*, void*, void*, uint32_t);
    void bnet_impl_UniquePtrFactory_Create_lambda_ede56f28(void* self, void* cb);
}

struct HttpResp {
    size_t status;
    uint64_t state;
    RespText<0x208> textBuf;
    RespText<0x208> headerBuf;

    void Reset()
    {
        status = (size_t)-1;
        textBuf.Clear();
        headerBuf.Clear();
    }
};

struct CallbackBase {
    const void* vtbl;
    uint64_t context;
    uint8_t enabled;
    uint8_t pad11[0x7];
    uint64_t m20;
    HttpResp resp;

    CallbackBase(const CallbackBase& o)
        : vtbl(bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable), context(o.context), enabled(o.enabled), m20(0)
    {
        resp.Reset();
    }
};

struct DerivedCB : CallbackBase {
    DerivedCB(const CallbackBase& o)
        : CallbackBase(o)
    {
        vtbl = bnet_CallbackWrapper_vftable_lambda_ede56f28;
    }

    void* operator new(size_t sz, const void* a2, void* a3, void* a4, uint32_t z)
    {
        return bnet_impl_Memory_s_allocator(sz, a2, a3, a4, z);
    }

    void operator delete(void*, const void*, void*, void*, uint32_t) {}
};

struct CallbackHandle {
    void* cb;

    // src: reasoned name
    CallbackHandle(const CallbackBase* src, void* a3, void* a4);
};

// Allocates and copy-constructs a bnet EmptyTerminationCB wrapper, then registers it.
CallbackHandle::CallbackHandle(const CallbackBase* src, void* a3, void* a4)
{
    bnet_impl_UniquePtrFactory_Create_lambda_ede56f28(this, new (src, a3, a4, 0) DerivedCB(*src));
}
}   // namespace ns_bnet_CallbackFactory_Create_CallbackWrapper_Callback_bnet_std_9

// @f4 0x1425f8ca0
namespace ns_bnet_CallbackFactory_Create_CallbackWrapper_Callback_bnet_std_10 {
extern "C" {
    extern const void* const bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable[];
    extern const void* const bnet_CallbackWrapper_vftable_lambda_ede56f28[];
    extern void* (__fastcall *bnet_impl_Memory_s_allocator)(size_t, const void*, void*, void*, uint32_t);
    void bnet_impl_UniquePtrFactory_Create_lambda_ede56f28(void* self, void* cb);
}

struct HdrBuf {
    size_t len;
    char text[0x208];

    HdrBuf() : len(0) {
        text[0] = '\0';
    }
};

struct CallbackBase {
    const void* vtbl;
    uint64_t context;
    uint8_t enabled;
    uint8_t pad11[7];
    uint64_t m18;
    struct Resp {
        size_t status;
        uint64_t state;
        RespText<0x208> textBuf;

        void Reset() {
            status = (size_t)-1;
            textBuf.Clear();
        }
    } resp;

    CallbackBase(const CallbackBase& o)
        : vtbl(bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable), context(o.context), enabled(o.enabled), m18(o.m18)
    {
        resp.Reset();
    }
};

struct DerivedCB : CallbackBase {
    HdrBuf headerBuf;

    DerivedCB(const CallbackBase& o)
        : CallbackBase(o)
    {
        vtbl = bnet_CallbackWrapper_vftable_lambda_ede56f28;
    }
};

struct CallbackHandle {
    void* cb;

    // src: reasoned name
    CallbackHandle(const CallbackBase* src, void* a3, void* a4);
};

// Allocates and constructs a callback wrapper object, then registers it.
CallbackHandle::CallbackHandle(const CallbackBase* src, void* a3, void* a4) {
    void* mem = bnet_impl_Memory_s_allocator(sizeof(DerivedCB), src, a3, a4, 0);
    DerivedCB* p = mem ? new (mem) DerivedCB(*src) : 0;
    bnet_impl_UniquePtrFactory_Create_lambda_ede56f28(this, p);
}
}   // namespace ns_bnet_CallbackFactory_Create_CallbackWrapper_Callback_bnet_std_10

// @f4 0x1425fd290
namespace ns_bnet_CallbackFactory_Create_CallbackWrapper_Callback_bnet_std_11 {
extern const void* const bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable[];
extern const void* const bnet_CallbackWrapper_vftable_lambda_4a6a5efa[];

struct CallbackState {
    const void* const* dispatch;
    void* callbackData;
    uint8_t callbackFlags;

    CallbackState(const CallbackState& source)
        : dispatch(bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable), callbackData(source.callbackData),
          callbackFlags(source.callbackFlags)
    {
    }
};

struct ResponseString {
    size_t length;
    char buffer[512];

    ResponseString() : length(0) { buffer[0] = '\0'; }
};

struct HttpResponseCallback;

extern void* (*bnet_impl_Memory_s_allocator)(size_t size, const HttpResponseCallback* source,
                              void* allocatorContext, void* allocationTag, unsigned int flags);

struct HttpResponseCallback : CallbackState {
    void* responseBuffer;
    int64_t expectedLength;
    void* responseHeaders;
    ResponseString responseText;
    void* completionContext;
    ResponseString requestUrl;
    void* completion;

    HttpResponseCallback(const HttpResponseCallback& source)
        : CallbackState(source), responseBuffer(0), expectedLength(-1)
    {
        dispatch = bnet_CallbackWrapper_vftable_lambda_4a6a5efa;
        completion = source.completion;
    }

    static void* operator new(size_t size, const HttpResponseCallback* source,
                              void* allocatorContext, void* allocationTag)
    {
        return bnet_impl_Memory_s_allocator(size, source, allocatorContext, allocationTag, 0);
    }

    static void operator delete(void* memory, const HttpResponseCallback* source,
                                void* allocatorContext, void* allocationTag);
};

struct ResponseHandler;

void bnet_impl_UniquePtrFactory_Create_lambda_4a6a5efa(ResponseHandler* handler, HttpResponseCallback* callback);

ResponseHandler* bnet_CallbackFactory_Create_CallbackWrapper_Callback_bnet_std_11(ResponseHandler* handler, const HttpResponseCallback* source,
                              void* allocatorContext, void* allocationTag)
{
    HttpResponseCallback* callback =
        new (source, allocatorContext, allocationTag) HttpResponseCallback(*source);
    bnet_impl_UniquePtrFactory_Create_lambda_4a6a5efa(handler, callback);
    return handler;
}
}   // namespace ns_bnet_CallbackFactory_Create_CallbackWrapper_Callback_bnet_std_11

// @f4 0x1425fd340
namespace ns_bnet_CallbackFactory_Create_CallbackWrapper_Callback_bnet_std_12 {
namespace bnet_std {
struct void_t {};
}

namespace bnet {
class HttpResponseInfo {};

struct FixedBuffer512 {
    FixedBuffer512() : length(0) {
        buf[0] = 0;
    }
    uint64_t length;
    char buf[0x200];
};

struct CallbackHeader {
    CallbackHeader(const CallbackHeader& other)
        : f08(other.f08), f10(other.f10), f18(other.f18) {}

    uint64_t f08;
    uint8_t f10;
    uint8_t pad11[7];
    uint64_t f18;
};

struct InitMinusOne {
    InitMinusOne() : value(-1) {}
    int64_t value;
};

template <class T, class U>
class Callback {
public:
    virtual ~Callback() {}

    CallbackHeader header;
    InitMinusOne f20;
    uint64_t pad28;
    FixedBuffer512 f30;
    uint64_t pad238;
    FixedBuffer512 f240;

    Callback(const Callback& other)
        : header(other.header) {}
};
}

extern "C" {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);
extern void* bnet_CallbackWrapper_vftable_lambda_4a6a5efa[];
void bnet_impl_UniquePtrFactory_Create_lambda_4a6a5efa(void* outHandle, void* cb);
}

struct HttpResponseCallback : public bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo> {
    uint64_t f448;

    HttpResponseCallback(const HttpResponseCallback& other)
        : bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo>(other) {
        *reinterpret_cast<void***>(this) = bnet_CallbackWrapper_vftable_lambda_4a6a5efa;
        f448 = other.f448;
    }

    static void* operator new(size_t size) {
        return bnet_impl_Memory_s_allocator(size);
    }
};

struct CallbackHandle {
    ~CallbackHandle();
    uint64_t ptr;
    uint64_t ctrl;
};

// src: reasoned name 0x1425fd340
CallbackHandle CloneHttpResponseCallback(const HttpResponseCallback* src) {
    HttpResponseCallback* copy = new HttpResponseCallback(*src);
    CallbackHandle out;
    bnet_impl_UniquePtrFactory_Create_lambda_4a6a5efa(&out, copy);
    return out;
}
}   // namespace ns_bnet_CallbackFactory_Create_CallbackWrapper_Callback_bnet_std_12

// @f4 0x1425fd420
namespace ns_bnet_CallbackFactory_Create_CallbackWrapper_Callback_bnet_std_13 {
extern const void* const bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable[];
extern const void* const bnet_CallbackWrapper_vftable_lambda_934f5db8[];

struct CallbackState {
    const void* const* dispatch;
    void* callbackData;
    uint8_t callbackFlags;

    CallbackState(const CallbackState& source)
        : dispatch(bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable), callbackData(source.callbackData),
          callbackFlags(source.callbackFlags)
    {
    }
};

struct ResponseString {
    size_t length;
    char buffer[512];

    ResponseString() : length(0) { buffer[0] = '\0'; }
};

struct HttpResponseCallback;

extern void* (*bnet_impl_Memory_s_allocator)(size_t size, const HttpResponseCallback* source,
                              void* allocatorContext, void* allocationTag, unsigned int flags);

struct HttpResponseCallback : CallbackState {
    void* responseBuffer;
    int64_t expectedLength;
    void* responseHeaders;
    ResponseString responseText;
    void* completionContext;
    ResponseString requestUrl;
    void* completion;

    HttpResponseCallback(const HttpResponseCallback& source)
        : CallbackState(source), responseBuffer(0), expectedLength(-1)
    {
        dispatch = bnet_CallbackWrapper_vftable_lambda_934f5db8;
        completion = source.completion;
    }

    static void* operator new(size_t size, const HttpResponseCallback* source,
                              void* allocatorContext, void* allocationTag)
    {
        return bnet_impl_Memory_s_allocator(size, source, allocatorContext, allocationTag, 0);
    }

    static void operator delete(void* memory, const HttpResponseCallback* source,
                                void* allocatorContext, void* allocationTag);
};

struct ResponseHandler;

void bnet_impl_UniquePtrFactory_Create_lambda_934f5db8(ResponseHandler* handler, HttpResponseCallback* callback);

ResponseHandler* bnet_CallbackFactory_Create_CallbackWrapper_Callback_bnet_std_13(ResponseHandler* handler, const HttpResponseCallback* source,
                              void* allocatorContext, void* allocationTag)
{
    HttpResponseCallback* callback =
        new (source, allocatorContext, allocationTag) HttpResponseCallback(*source);
    bnet_impl_UniquePtrFactory_Create_lambda_934f5db8(handler, callback);
    return handler;
}
}   // namespace ns_bnet_CallbackFactory_Create_CallbackWrapper_Callback_bnet_std_13

// @f4 0x1425fd4d0
namespace ns_bnet_CallbackFactory_Create_CallbackWrapper_Callback_bnet_std_14 {
// bnet::CallbackFactory::Create<CallbackWrapper<Callback<void_t, HttpResponseInfo>, lambda>, const CallbackWrapper&>:
// heap-copies a callback wrapper (vtables from the RTTI names in the exe) and hands it to UniquePtrFactory::Create.
// The lambda type cannot be named, so the instance is written as a plain function.

extern void* (*bnet_impl_Memory_s_allocator)(unsigned __int64 size);   // allocator
extern const void* const bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable[];               // ??_7?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@6B@
extern const void* const bnet_CallbackWrapper_vftable_lambda_934f5db8[];               // ??_7?$CallbackWrapper@...<lambda_934f5db8ee421f65975536d028146cb7>@@@bnet@@6B@

namespace bnet_std
{
    struct void_t
    {
        __int64 m_value;
    };
}

namespace bnet
{

    class HttpResponseInfo
    {
    public:
        HttpResponseInfo()
        {
            m_statusCode = -1;
            m_headersLength = 0;
            m_headers[0] = 0;
            m_bodyLength = 0;
            m_body[0] = 0;
        }

        __int64 m_statusCode;               // 000
        __int64 m_contentLength;            // 008
        unsigned __int64 m_headersLength;   // 010
        char m_headers[0x208];              // 018
        unsigned __int64 m_bodyLength;      // 220
        char m_body[0x200];                 // 228
    };

    template <class T>
    class UniquePtr
    {
    public:
        ~UniquePtr()
        {
            if (m_ptr)
                m_deleter(m_ptr);
        }

        T* m_ptr;
        void (*m_deleter)(T*);
    };

    struct VoidHttpCallback
    {
        VoidHttpCallback(const VoidHttpCallback& other)
            : m_vtable(bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable), m_context(other.m_context), m_dataSet(other.m_dataSet), m_result(other.m_result)
        {
        }

        const void* const* m_vtable;        // 000
        void* m_context;                    // 008
        bool m_dataSet;                     // 010
        bnet_std::void_t m_result;          // 018
        HttpResponseInfo m_info;            // 020
    };

    struct HttpResponseLambda
    {
        void* m_capture;
    };

    struct VoidHttpCallbackWrapper : public VoidHttpCallback
    {
        VoidHttpCallbackWrapper(const VoidHttpCallbackWrapper& other) : VoidHttpCallback(other)
        {
            m_vtable = bnet_CallbackWrapper_vftable_lambda_934f5db8;
            m_lambda = other.m_lambda;
        }

        HttpResponseLambda m_lambda;        // 448
    };

    UniquePtr<VoidHttpCallbackWrapper> bnet_impl_UniquePtrFactory_Create_lambda_934f5db8(VoidHttpCallbackWrapper* ptr);   // _impl::UniquePtrFactory::Create<T>

    UniquePtr<VoidHttpCallbackWrapper> bnet_CallbackFactory_Create_CallbackWrapper_Callback_bnet_std_14(const VoidHttpCallbackWrapper& arg1)
    {
        return bnet_impl_UniquePtrFactory_Create_lambda_934f5db8(new (bnet_impl_Memory_s_allocator(sizeof(VoidHttpCallbackWrapper))) VoidHttpCallbackWrapper(arg1));
    }
}
}   // namespace ns_bnet_CallbackFactory_Create_CallbackWrapper_Callback_bnet_std_14

// @f4 0x1425fd5b0
namespace ns_bnet_CallbackFactory_Create_CallbackWrapper_Callback_SessionAuthResult {
// bnet::CallbackWrapper<Callback<SessionAuthResult, HttpResponseInfo>, lambda> (vtable names from RTTI), as far as used here.
struct LocalCallbackWrapper
{
	void* m_vtable;
};

typedef void* (*AllocateHook)(unsigned long long a_size);
extern AllocateHook bnet_impl_Memory_s_allocator;

typedef std::unique_ptr<LocalCallbackWrapper, void (*)(LocalCallbackWrapper*)> CallbackPtr;

LocalCallbackWrapper* bnet_CallbackWrapper_ctor_3(void* a_memory, const LocalCallbackWrapper& a_other);
CallbackPtr bnet_impl_UniquePtrFactory_Create_lambda_2a3d0974(LocalCallbackWrapper* a_wrapper);

// Copies the callback wrapper into a block from the allocation hook and hands it back owned by a unique_ptr
// whose deleter destroys it and frees the block.
CallbackPtr bnet_CallbackFactory_Create_CallbackWrapper_Callback_SessionAuthResult(const LocalCallbackWrapper& a_other)
{
	void* memory = bnet_impl_Memory_s_allocator(0xe88);
	return bnet_impl_UniquePtrFactory_Create_lambda_2a3d0974(memory ? bnet_CallbackWrapper_ctor_3(memory, a_other) : 0);
}
}   // namespace ns_bnet_CallbackFactory_Create_CallbackWrapper_Callback_SessionAuthResult

// @f4 0x1425fd610
namespace ns_bnet_CallbackFactory_Create_CallbackWrapper_Callback_SessionAuthResult_2 {
// bnet::CallbackFactory::Create<CallbackWrapper<Callback<SessionAuthResult, HttpResponseInfo>, lambda>,
// const CallbackWrapper&>: copies the wrapper into memory from the bnet allocator and hands it to a UniquePtr.
// The lambda's type cannot be named in C++, so the copy is spelled out and the wrapper's vtable is data.

namespace bnet
{
	extern void* (*bnet_impl_Memory_s_allocator)(unsigned __int64 size);   // bnet allocator
	extern const void* const bnet_CallbackWrapper_vftable_lambda_2a3d0974;                  // vtable of CallbackWrapper<Callback<SessionAuthResult, HttpResponseInfo>, lambda>

	// src: RTTI (bnet::SessionAuthResult)
	class SessionAuthResult
	{
	public:
		char m_data[0xa28];
	};

	// src: RTTI (bnet::HttpResponseInfo)
	class HttpResponseInfo
	{
	public:
		__int64 m_statusCode;
		__int64 m_contentLength;
		__int64 m_bytesReceived;
		unsigned __int64 m_headersLength;
		char m_headers[0x208];
		unsigned __int64 m_bodyLength;
		char m_body[0x200];
	};

	template <class T>
	class UniquePtr
	{
	public:
		~UniquePtr()
		{
			if (m_ptr)
				m_deleter(m_ptr);
		}

		T* m_ptr;
		void (*m_deleter)(T*);
	};

	// src: RTTI (bnet::Callback<SessionAuthResult, HttpResponseInfo>)
	class SessionAuthCallback
	{
	public:
		const void* m_vftable;        // 000
		void* m_context;              // 008
		bool m_dataSet;               // 010
		SessionAuthResult m_result;   // 018
		HttpResponseInfo m_info;      // A40
	};

	class SessionAuthCallbackWrapper;
	void bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(SessionAuthCallbackWrapper* self, const SessionAuthCallbackWrapper* other);   // Callback copy constructor
	UniquePtr<SessionAuthCallbackWrapper> bnet_impl_UniquePtrFactory_Create_lambda_2a3d0974(SessionAuthCallbackWrapper* ptr);           // _impl::UniquePtrFactory::Create

	// src: RTTI (bnet::CallbackWrapper<Callback<SessionAuthResult, HttpResponseInfo>, lambda>)
	class SessionAuthCallbackWrapper : public SessionAuthCallback
	{
	public:
		SessionAuthCallbackWrapper(const SessionAuthCallbackWrapper& other)
		{
			bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(this, &other);
			m_vftable = &bnet_CallbackWrapper_vftable_lambda_2a3d0974;
			m_owner = other.m_owner;
			m_listener = other.m_listener;
			m_function = other.m_function;
		}

		// the lambda's captures
		void* m_owner;      // E70
		void* m_listener;   // E78
		void* m_function;   // E80
	};

	UniquePtr<SessionAuthCallbackWrapper> bnet_CallbackFactory_Create_CallbackWrapper_Callback_SessionAuthResult_2(const SessionAuthCallbackWrapper& arg1)
	{
		return bnet_impl_UniquePtrFactory_Create_lambda_2a3d0974(new (bnet_impl_Memory_s_allocator(sizeof(SessionAuthCallbackWrapper))) SessionAuthCallbackWrapper(arg1));
	}
}
}   // namespace ns_bnet_CallbackFactory_Create_CallbackWrapper_Callback_SessionAuthResult_2

// @f4 0x142608230
namespace ns_bnet_CallbackFactory_Create_CallbackWrapper_Callback_bnet_std_15 {
extern "C" {
    extern const void* const bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable[];
    extern const void* const bnet_CallbackWrapper_vftable_lambda_761a9567[];
    extern void* (__fastcall *bnet_impl_Memory_s_allocator)(size_t, const void*, void*, void*, uint32_t);
    void bnet_impl_UniquePtrFactory_Create_lambda_761a9567(void* self, void* cb);
}

struct HttpResp {
    size_t status;
    uint64_t state;
    RespText<0x208> textBuf;
    RespText<0x208> headerBuf;

    void Reset()
    {
        status = (size_t)-1;
        textBuf.Clear();
        headerBuf.Clear();
    }
};

struct CallbackBase {
    const void* vtbl;
    uint64_t context;
    uint8_t enabled;
    uint8_t pad11[0x7];
    uint64_t m20;
    HttpResp resp;

    CallbackBase(const CallbackBase& o)
        : vtbl(bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable), context(o.context), enabled(o.enabled), m20(0)
    {
        resp.Reset();
    }
};

struct DerivedCB : CallbackBase {
    DerivedCB(const CallbackBase& o)
        : CallbackBase(o)
    {
        vtbl = bnet_CallbackWrapper_vftable_lambda_761a9567;
    }

    void* operator new(size_t sz, const void* a2, void* a3, void* a4, uint32_t z)
    {
        return bnet_impl_Memory_s_allocator(sz, a2, a3, a4, z);
    }

    void operator delete(void*, const void*, void*, void*, uint32_t) {}
};

struct CallbackHandle {
    void* cb;

    // src: reasoned name
    CallbackHandle(const CallbackBase* src, void* a3, void* a4);
};

// Allocates and copy-constructs a bnet EmptyTerminationCB wrapper, then registers it.
CallbackHandle::CallbackHandle(const CallbackBase* src, void* a3, void* a4)
{
    bnet_impl_UniquePtrFactory_Create_lambda_761a9567(this, new (src, a3, a4, 0) DerivedCB(*src));
}
}   // namespace ns_bnet_CallbackFactory_Create_CallbackWrapper_Callback_bnet_std_15

// @f4 0x1426082d0
namespace ns_bnet_CallbackFactory_Create_CallbackWrapper_Callback_bnet_std_16 {
extern "C" {
    extern const void* const bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable[];
    extern const void* const bnet_CallbackWrapper_vftable_lambda_761a9567[];
    extern void* (__fastcall *bnet_impl_Memory_s_allocator)(size_t, const void*, void*, void*, uint32_t);
    void bnet_impl_UniquePtrFactory_Create_lambda_761a9567(void* self, void* cb);
}

struct HdrBuf {
    size_t len;
    char text[0x208];

    HdrBuf() : len(0) {
        text[0] = '\0';
    }
};

struct CallbackBase {
    const void* vtbl;
    uint64_t context;
    uint8_t enabled;
    uint8_t pad11[7];
    uint64_t m18;
    struct Resp {
        size_t status;
        uint64_t state;
        RespText<0x208> textBuf;

        void Reset() {
            status = (size_t)-1;
            textBuf.Clear();
        }
    } resp;

    CallbackBase(const CallbackBase& o)
        : vtbl(bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable), context(o.context), enabled(o.enabled), m18(o.m18)
    {
        resp.Reset();
    }
};

struct DerivedCB : CallbackBase {
    HdrBuf headerBuf;

    DerivedCB(const CallbackBase& o)
        : CallbackBase(o)
    {
        vtbl = bnet_CallbackWrapper_vftable_lambda_761a9567;
    }
};

struct CallbackHandle {
    void* cb;

    // src: reasoned name
    CallbackHandle(const CallbackBase* src, void* a3, void* a4);
};

// Allocates and constructs a callback wrapper object, then registers it.
CallbackHandle::CallbackHandle(const CallbackBase* src, void* a3, void* a4) {
    void* mem = bnet_impl_Memory_s_allocator(sizeof(DerivedCB), src, a3, a4, 0);
    DerivedCB* p = mem ? new (mem) DerivedCB(*src) : 0;
    bnet_impl_UniquePtrFactory_Create_lambda_761a9567(this, p);
}
}   // namespace ns_bnet_CallbackFactory_Create_CallbackWrapper_Callback_bnet_std_16

// @f4 0x1426083a0
namespace ns_bnet_CallbackFactory_Create_CallbackWrapper_Callback_bnet_std_17 {
extern "C" {
    extern const void* const bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable[];
    extern const void* const bnet_CallbackWrapper_vftable_lambda_b03e91aa[];
    extern void* (__fastcall *bnet_impl_Memory_s_allocator)(size_t, const void*, void*, void*, uint32_t);
    void bnet_impl_UniquePtrFactory_Create_lambda_b03e91aa(void* self, void* cb);
}

struct HttpResp {
    size_t status;
    uint64_t state;
    RespText<0x208> textBuf;
    RespText<0x208> headerBuf;

    void Reset()
    {
        status = (size_t)-1;
        textBuf.Clear();
        headerBuf.Clear();
    }
};

struct CallbackBase {
    const void* vtbl;
    uint64_t context;
    uint8_t enabled;
    uint8_t pad11[0x7];
    uint64_t m20;
    HttpResp resp;

    CallbackBase(const CallbackBase& o)
        : vtbl(bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable), context(o.context), enabled(o.enabled), m20(0)
    {
        resp.Reset();
    }
};

struct DerivedCB : CallbackBase {
    DerivedCB(const CallbackBase& o)
        : CallbackBase(o)
    {
        vtbl = bnet_CallbackWrapper_vftable_lambda_b03e91aa;
    }

    void* operator new(size_t sz, const void* a2, void* a3, void* a4, uint32_t z)
    {
        return bnet_impl_Memory_s_allocator(sz, a2, a3, a4, z);
    }

    void operator delete(void*, const void*, void*, void*, uint32_t) {}
};

struct CallbackHandle {
    void* cb;

    // src: reasoned name
    CallbackHandle(const CallbackBase* src, void* a3, void* a4);
};

// Allocates and copy-constructs a bnet EmptyTerminationCB wrapper, then registers it.
CallbackHandle::CallbackHandle(const CallbackBase* src, void* a3, void* a4)
{
    bnet_impl_UniquePtrFactory_Create_lambda_b03e91aa(this, new (src, a3, a4, 0) DerivedCB(*src));
}
}   // namespace ns_bnet_CallbackFactory_Create_CallbackWrapper_Callback_bnet_std_17

// @f4 0x142608440
namespace ns_bnet_CallbackFactory_Create_CallbackWrapper_Callback_bnet_std_18 {
extern "C" {
    extern const void* const bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable[];
    extern const void* const bnet_CallbackWrapper_vftable_lambda_b03e91aa[];
    extern void* (__fastcall *bnet_impl_Memory_s_allocator)(size_t, const void*, void*, void*, uint32_t);
    void bnet_impl_UniquePtrFactory_Create_lambda_b03e91aa(void* self, void* cb);
}

struct HdrBuf {
    size_t len;
    char text[0x208];

    HdrBuf() : len(0) {
        text[0] = '\0';
    }
};

struct CallbackBase {
    const void* vtbl;
    uint64_t context;
    uint8_t enabled;
    uint8_t pad11[7];
    uint64_t m18;
    struct Resp {
        size_t status;
        uint64_t state;
        RespText<0x208> textBuf;

        void Reset() {
            status = (size_t)-1;
            textBuf.Clear();
        }
    } resp;

    CallbackBase(const CallbackBase& o)
        : vtbl(bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable), context(o.context), enabled(o.enabled), m18(o.m18)
    {
        resp.Reset();
    }
};

struct DerivedCB : CallbackBase {
    HdrBuf headerBuf;

    DerivedCB(const CallbackBase& o)
        : CallbackBase(o)
    {
        vtbl = bnet_CallbackWrapper_vftable_lambda_b03e91aa;
    }
};

struct CallbackHandle {
    void* cb;

    // src: reasoned name
    CallbackHandle(const CallbackBase* src, void* a3, void* a4);
};

// Allocates and constructs a callback wrapper object, then registers it.
CallbackHandle::CallbackHandle(const CallbackBase* src, void* a3, void* a4) {
    void* mem = bnet_impl_Memory_s_allocator(sizeof(DerivedCB), src, a3, a4, 0);
    DerivedCB* p = mem ? new (mem) DerivedCB(*src) : 0;
    bnet_impl_UniquePtrFactory_Create_lambda_b03e91aa(this, p);
}
}   // namespace ns_bnet_CallbackFactory_Create_CallbackWrapper_Callback_bnet_std_18

// @f4 0x142608510
namespace ns_bnet_CallbackFactory_Create_CallbackWrapper_Callback_bnet_std_19 {
extern "C" {
    extern const void* const bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable[];
    extern const void* const bnet_CallbackWrapper_vftable_lambda_cb01a838[];
    extern void* (__fastcall *bnet_impl_Memory_s_allocator)(size_t, const void*, void*, void*, uint32_t);
    void bnet_impl_UniquePtrFactory_Create_lambda_cb01a838(void* self, void* cb);
}

struct HttpResp {
    size_t status;
    uint64_t state;
    RespText<0x208> textBuf;
    RespText<0x208> headerBuf;

    void Reset()
    {
        status = (size_t)-1;
        textBuf.Clear();
        headerBuf.Clear();
    }
};

struct CallbackBase {
    const void* vtbl;
    uint64_t context;
    uint8_t enabled;
    uint8_t pad11[0x7];
    uint64_t m20;
    HttpResp resp;

    CallbackBase(const CallbackBase& o)
        : vtbl(bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable), context(o.context), enabled(o.enabled), m20(0)
    {
        resp.Reset();
    }
};

struct DerivedCB : CallbackBase {
    DerivedCB(const CallbackBase& o)
        : CallbackBase(o)
    {
        vtbl = bnet_CallbackWrapper_vftable_lambda_cb01a838;
    }

    void* operator new(size_t sz, const void* a2, void* a3, void* a4, uint32_t z)
    {
        return bnet_impl_Memory_s_allocator(sz, a2, a3, a4, z);
    }

    void operator delete(void*, const void*, void*, void*, uint32_t) {}
};

struct CallbackHandle {
    void* cb;

    // src: reasoned name
    CallbackHandle(const CallbackBase* src, void* a3, void* a4);
};

// Allocates and copy-constructs a bnet EmptyTerminationCB wrapper, then registers it.
CallbackHandle::CallbackHandle(const CallbackBase* src, void* a3, void* a4)
{
    bnet_impl_UniquePtrFactory_Create_lambda_cb01a838(this, new (src, a3, a4, 0) DerivedCB(*src));
}
}   // namespace ns_bnet_CallbackFactory_Create_CallbackWrapper_Callback_bnet_std_19

// @f4 0x1426085b0
namespace ns_bnet_CallbackFactory_Create_CallbackWrapper_Callback_bnet_std_20 {
extern "C" {
    extern const void* const bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable[];
    extern const void* const bnet_CallbackWrapper_vftable_lambda_cb01a838[];
    extern void* (__fastcall *bnet_impl_Memory_s_allocator)(size_t, const void*, void*, void*, uint32_t);
    void bnet_impl_UniquePtrFactory_Create_lambda_cb01a838(void* self, void* cb);
}

struct HdrBuf {
    size_t len;
    char text[0x208];

    HdrBuf() : len(0) {
        text[0] = '\0';
    }
};

struct CallbackBase {
    const void* vtbl;
    uint64_t context;
    uint8_t enabled;
    uint8_t pad11[7];
    uint64_t m18;
    struct Resp {
        size_t status;
        uint64_t state;
        RespText<0x208> textBuf;

        void Reset() {
            status = (size_t)-1;
            textBuf.Clear();
        }
    } resp;

    CallbackBase(const CallbackBase& o)
        : vtbl(bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable), context(o.context), enabled(o.enabled), m18(o.m18)
    {
        resp.Reset();
    }
};

struct DerivedCB : CallbackBase {
    HdrBuf headerBuf;

    DerivedCB(const CallbackBase& o)
        : CallbackBase(o)
    {
        vtbl = bnet_CallbackWrapper_vftable_lambda_cb01a838;
    }
};

struct CallbackHandle {
    void* cb;

    // src: reasoned name
    CallbackHandle(const CallbackBase* src, void* a3, void* a4);
};

// Allocates and constructs a callback wrapper object, then registers it.
CallbackHandle::CallbackHandle(const CallbackBase* src, void* a3, void* a4) {
    void* mem = bnet_impl_Memory_s_allocator(sizeof(DerivedCB), src, a3, a4, 0);
    DerivedCB* p = mem ? new (mem) DerivedCB(*src) : 0;
    bnet_impl_UniquePtrFactory_Create_lambda_cb01a838(this, p);
}
}   // namespace ns_bnet_CallbackFactory_Create_CallbackWrapper_Callback_bnet_std_20

// @f4 0x142614450
namespace ns_bnet_CallbackFactory_Create_CallbackWrapper_Callback_bnet_std_21 {
extern const void* const bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable[];
extern const void* const bnet_CallbackWrapper_vftable_lambda_52f20290[];

struct CallbackState {
    const void* const* dispatch;
    void* callbackData;
    uint8_t callbackFlags;

    CallbackState(const CallbackState& source)
        : dispatch(bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable), callbackData(source.callbackData),
          callbackFlags(source.callbackFlags)
    {
    }
};

struct ResponseString {
    size_t length;
    char buffer[512];

    ResponseString() : length(0) { buffer[0] = '\0'; }
};

struct HttpResponseCallback;

extern void* (*bnet_impl_Memory_s_allocator)(size_t size, const HttpResponseCallback* source,
                              void* allocatorContext, void* allocationTag, unsigned int flags);

struct HttpResponseCallback : CallbackState {
    void* responseBuffer;
    int64_t expectedLength;
    void* responseHeaders;
    ResponseString responseText;
    void* completionContext;
    ResponseString requestUrl;
    void* completion;

    HttpResponseCallback(const HttpResponseCallback& source)
        : CallbackState(source), responseBuffer(0), expectedLength(-1)
    {
        dispatch = bnet_CallbackWrapper_vftable_lambda_52f20290;
        completion = source.completion;
    }

    static void* operator new(size_t size, const HttpResponseCallback* source,
                              void* allocatorContext, void* allocationTag)
    {
        return bnet_impl_Memory_s_allocator(size, source, allocatorContext, allocationTag, 0);
    }

    static void operator delete(void* memory, const HttpResponseCallback* source,
                                void* allocatorContext, void* allocationTag);
};

struct ResponseHandler;

void bnet_impl_UniquePtrFactory_Create_lambda_52f20290(ResponseHandler* handler, HttpResponseCallback* callback);

ResponseHandler* bnet_CallbackFactory_Create_CallbackWrapper_Callback_bnet_std_21(ResponseHandler* handler, const HttpResponseCallback* source,
                              void* allocatorContext, void* allocationTag)
{
    HttpResponseCallback* callback =
        new (source, allocatorContext, allocationTag) HttpResponseCallback(*source);
    bnet_impl_UniquePtrFactory_Create_lambda_52f20290(handler, callback);
    return handler;
}
}   // namespace ns_bnet_CallbackFactory_Create_CallbackWrapper_Callback_bnet_std_21

// @f4 0x142614500
namespace ns_bnet_CallbackFactory_Create_CallbackWrapper_Callback_bnet_std_22 {
namespace bnet_std {
struct void_t {};
}

namespace bnet {
class HttpResponseInfo {};

struct FixedBuffer512 {
    FixedBuffer512() : length(0) {
        buf[0] = 0;
    }
    uint64_t length;
    char buf[0x200];
};

struct CallbackHeader {
    CallbackHeader(const CallbackHeader& other)
        : f08(other.f08), f10(other.f10), f18(other.f18) {}

    uint64_t f08;
    uint8_t f10;
    uint8_t pad11[7];
    uint64_t f18;
};

struct InitMinusOne {
    InitMinusOne() : value(-1) {}
    int64_t value;
};

template <class T, class U>
class Callback {
public:
    virtual ~Callback() {}

    CallbackHeader header;
    InitMinusOne f20;
    uint64_t pad28;
    FixedBuffer512 f30;
    uint64_t pad238;
    FixedBuffer512 f240;

    Callback(const Callback& other)
        : header(other.header) {}
};
}

extern "C" {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);
extern void* bnet_CallbackWrapper_vftable_lambda_52f20290[];
void bnet_impl_UniquePtrFactory_Create_lambda_52f20290(void* outHandle, void* cb);
}

struct HttpResponseCallback : public bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo> {
    uint64_t f448;

    HttpResponseCallback(const HttpResponseCallback& other)
        : bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo>(other) {
        *reinterpret_cast<void***>(this) = bnet_CallbackWrapper_vftable_lambda_52f20290;
        f448 = other.f448;
    }

    static void* operator new(size_t size) {
        return bnet_impl_Memory_s_allocator(size);
    }
};

struct CallbackHandle {
    ~CallbackHandle();
    uint64_t ptr;
    uint64_t ctrl;
};

// src: placeholder name
CallbackHandle bnet_CallbackFactory_Create_CallbackWrapper_Callback_bnet_std_22(const HttpResponseCallback* src) {
    HttpResponseCallback* copy = new HttpResponseCallback(*src);
    CallbackHandle out;
    bnet_impl_UniquePtrFactory_Create_lambda_52f20290(&out, copy);
    return out;
}
}   // namespace ns_bnet_CallbackFactory_Create_CallbackWrapper_Callback_bnet_std_22

// @f4 0x1426153c0
namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_bnet_std {
extern void* (*bnet_impl_Memory_s_allocator)(size_t size);

namespace bnet_std
{
    struct void_t
    {
    };
}

namespace bnet
{
    class HttpResponseInfo;
    class ChunkedUploadFlow;

    template <class R, class A>
    class Callback
    {
    public:
        static void* operator new(size_t size) { return bnet_impl_Memory_s_allocator(size); }
        static void operator delete(void* ptr);

        Callback(const Callback& other) :
            unk08(other.unk08),
            unk10(other.unk10),
            unk18(0),
            unk20(-1),
            unk30(0)
        {
            buffer38[0] = 0;
            unk240 = 0;
            buffer248[0] = 0;
        }
        virtual ~Callback();
        virtual R Invoke(const A& arg) = 0;

        uint64_t unk08;
        uint8_t unk10;
        uint64_t unk18;
        int64_t unk20;
        uint64_t unk28;
        uint64_t unk30;
        char buffer38[0x208];
        uint64_t unk240;
        char buffer248[0x200];
    };

    template <class Base, class T>
    class CallbackBind : public Base
    {
    public:
        virtual bnet_std::void_t Invoke(const HttpResponseInfo& arg);

        T* object;
        uint64_t method;
        uint64_t methodAdjust;
    };

    typedef Callback<bnet_std::void_t, HttpResponseInfo> HttpResponseCallback;
    typedef CallbackBind<HttpResponseCallback, ChunkedUploadFlow> ChunkedUploadCallback;
}

// Owning handle: the callback plus the function that destroys and frees it.
struct CallbackHandle
{
    ~CallbackHandle();

    bnet::HttpResponseCallback* callback;
    void (*release)(bnet::HttpResponseCallback* callback);
};

CallbackHandle bnet_impl_UniquePtrFactory_Create_bnet_std_ChunkedUploadFlow(bnet::HttpResponseCallback* callback);

// Copies a bound ChunkedUploadFlow response callback to the heap and wraps it in an owning handle.
CallbackHandle bnet_CallbackFactory_Create_CallbackBind_Callback_bnet_std(const bnet::ChunkedUploadCallback& callback)
{
    return bnet_impl_UniquePtrFactory_Create_bnet_std_ChunkedUploadFlow(new bnet::ChunkedUploadCallback(callback));
}
}   // namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_bnet_std

// @f4 0x142615480
namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_bnet_std_2 {
struct UploadCallback;
struct CallbackAllocator;
struct CallbackStorage;

struct CallbackBinding
{
    UploadCallback* callback;
    void (*destroy)(UploadCallback*);
};

UploadCallback* bnet_impl_Memory_New_CallbackBind_Callback_bnet_std_2(const UploadCallback* source, const UploadCallback* prototype,
                             CallbackAllocator* allocator, CallbackStorage* storage, uint32_t flags);
CallbackBinding* bnet_impl_UniquePtrFactory_Create_bnet_std_ChunkedUploadFlow(CallbackBinding* binding, UploadCallback* callback);

CallbackBinding* bnet_CallbackFactory_Create_CallbackBind_Callback_bnet_std_2(CallbackBinding* binding, const UploadCallback* source,
                             CallbackAllocator* allocator, CallbackStorage* storage)
{
    UploadCallback* callback = bnet_impl_Memory_New_CallbackBind_Callback_bnet_std_2(source, source, allocator, storage, 0);
    bnet_impl_UniquePtrFactory_Create_bnet_std_ChunkedUploadFlow(binding, callback);
    return binding;
}
}   // namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_bnet_std_2

// @f4 0x1426154e0
namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_uint64 {
extern void* (*bnet_impl_Memory_s_allocator)(size_t size);

namespace bnet {

class HttpResponseInfo;
class ChunkedUploadFlow;

template <class TKey, class TValue>
class Callback {
public:
    Callback(const Callback& other)
        : id(other.id),
          active(other.active),
          request(0),
          status(-1),
          body(0),
          hasBody(false),
          headers(0),
          hasHeaders(false) {}
    virtual ~Callback();

    uint64_t id;
    bool active;
    uint8_t pad11[0xf];
    void* request;
    int64_t status;
    uint64_t pad30;
    void* body;
    bool hasBody;
    uint8_t pad41[0x207];
    void* headers;
    bool hasHeaders;
    uint8_t pad251[0x1ff];
};

template <class TBase, class TOwner>
class CallbackBind : public TBase {
public:
    CallbackBind(const CallbackBind& other)
        : TBase(other), owner(other.owner), method(other.method), adjust(other.adjust) {}
    virtual ~CallbackBind();

    TOwner* owner;
    void* method;
    uint64_t adjust;
};

}

typedef bnet::CallbackBind<bnet::Callback<unsigned __int64, bnet::HttpResponseInfo>, bnet::ChunkedUploadFlow> UploadCallback;

struct CallbackPtr {
    ~CallbackPtr();

    void* callback;
    void (*destroy)(void* callback);
};

CallbackPtr bnet_impl_UniquePtrFactory_Create_uint64_ChunkedUploadFlow(UploadCallback* callback);

// Clones a bound upload-progress callback into a new heap object and wraps it.
CallbackPtr bnet_CallbackFactory_Create_CallbackBind_Callback_uint64(const UploadCallback& source) {
    void* memory = bnet_impl_Memory_s_allocator(sizeof(UploadCallback));
    UploadCallback* copy = memory ? new (memory) UploadCallback(source) : 0;
    return bnet_impl_UniquePtrFactory_Create_uint64_ChunkedUploadFlow(copy);
}
}   // namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_uint64

// @f4 0x1426155a0
void* bnet_impl_Memory_New_CallbackBind_Callback_uint64_2(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void bnet_impl_UniquePtrFactory_Create_uint64_ChunkedUploadFlow(void* self, void* value);

void* bnet_CallbackFactory_Create_CallbackBind_Callback_uint64_2(void* self, void* input, void* settings, void* extra)
{
    void* value = bnet_impl_Memory_New_CallbackBind_Callback_uint64_2(input, input, settings, extra, 0);
    bnet_impl_UniquePtrFactory_Create_uint64_ChunkedUploadFlow(self, value);
    return self;
}

// @f4 0x142618e20
namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_bnet_std_3 {
extern void* (*bnet_impl_Memory_s_allocator)(size_t size);

namespace bnet_std
{
    struct void_t
    {
    };
}

namespace bnet
{
    class HttpResponseInfo;
    class DownloadFlow;

    template <class R, class A>
    class Callback
    {
    public:
        static void* operator new(size_t size) { return bnet_impl_Memory_s_allocator(size); }
        static void operator delete(void* ptr);

        Callback(const Callback& other) :
            unk08(other.unk08),
            unk10(other.unk10),
            unk18(0),
            unk20(-1),
            unk30(0)
        {
            buffer38[0] = 0;
            unk240 = 0;
            buffer248[0] = 0;
        }
        virtual ~Callback();
        virtual R Invoke(const A& arg) = 0;

        uint64_t unk08;
        uint8_t unk10;
        uint64_t unk18;
        int64_t unk20;
        uint64_t unk28;
        uint64_t unk30;
        char buffer38[0x208];
        uint64_t unk240;
        char buffer248[0x200];
    };

    template <class Base, class T>
    class CallbackBind : public Base
    {
    public:
        virtual bnet_std::void_t Invoke(const HttpResponseInfo& arg);

        T* object;
        uint64_t method;
        uint64_t methodAdjust;
    };

    typedef Callback<bnet_std::void_t, HttpResponseInfo> HttpResponseCallback;
    typedef CallbackBind<HttpResponseCallback, DownloadFlow> ChunkedUploadCallback;
}

// Owning handle: the callback plus the function that destroys and frees it.
struct CallbackHandle
{
    ~CallbackHandle();

    bnet::HttpResponseCallback* callback;
    void (*release)(bnet::HttpResponseCallback* callback);
};

CallbackHandle bnet_impl_UniquePtrFactory_Create_bnet_std_DownloadFlow(bnet::HttpResponseCallback* callback);

// Copies a bound DownloadFlow response callback to the heap and wraps it in an owning handle.
CallbackHandle bnet_CallbackFactory_Create_CallbackBind_Callback_bnet_std_3(const bnet::ChunkedUploadCallback& callback)
{
    return bnet_impl_UniquePtrFactory_Create_bnet_std_DownloadFlow(new bnet::ChunkedUploadCallback(callback));
}
}   // namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_bnet_std_3

// @f4 0x142618ee0
void* bnet_impl_Memory_New_CallbackBind_Callback_bnet_std_4(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void bnet_impl_UniquePtrFactory_Create_bnet_std_DownloadFlow(void* self, void* value);

void* bnet_CallbackFactory_Create_CallbackBind_Callback_bnet_std_4(void* self, void* input, void* settings, void* extra)
{
    void* value = bnet_impl_Memory_New_CallbackBind_Callback_bnet_std_4(input, input, settings, extra, 0);
    bnet_impl_UniquePtrFactory_Create_bnet_std_DownloadFlow(self, value);
    return self;
}

// @f4 0x142618f40
void* bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void bnet_impl_UniquePtrFactory_Create_CdpFileInfoResult(void* self, void* value);

void* bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr(void* self, void* input, void* settings, void* extra)
{
    void* value = bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr(input, input, settings, extra, 0);
    bnet_impl_UniquePtrFactory_Create_CdpFileInfoResult(self, value);
    return self;
}

// @f4 0x142618f70
void* bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_2(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void bnet_impl_UniquePtrFactory_Create_CdpFileInfoResult(void* self, void* value);

void* bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_2(void* self, void* input, void* settings, void* extra)
{
    void* value = bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_2(input, input, settings, extra, 0);
    bnet_impl_UniquePtrFactory_Create_CdpFileInfoResult(self, value);
    return self;
}

// @f4 0x142618fd0
void* bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_3(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void bnet_impl_UniquePtrFactory_Create_CdpKeyResult(void* self, void* value);

void* bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_3(void* self, void* input, void* settings, void* extra)
{
    void* value = bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_3(input, input, settings, extra, 0);
    bnet_impl_UniquePtrFactory_Create_CdpKeyResult(self, value);
    return self;
}

// @f4 0x142619000
void* bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_4(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void bnet_impl_UniquePtrFactory_Create_CdpKeyResult(void* self, void* value);

void* bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_4(void* self, void* input, void* settings, void* extra)
{
    void* value = bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_4(input, input, settings, extra, 0);
    bnet_impl_UniquePtrFactory_Create_CdpKeyResult(self, value);
    return self;
}

// @f4 0x142619060
void* bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_5(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void bnet_impl_UniquePtrFactory_Create_FileChunk_DownloadFlow(void* self, void* value);

void* bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_5(void* self, void* input, void* settings, void* extra)
{
    void* value = bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_5(input, input, settings, extra, 0);
    bnet_impl_UniquePtrFactory_Create_FileChunk_DownloadFlow(self, value);
    return self;
}

// @f4 0x142619090
void* bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_6(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void bnet_impl_UniquePtrFactory_Create_FileChunk_DownloadFlow(void* self, void* value);

void* bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_6(void* self, void* input, void* settings, void* extra)
{
    void* value = bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_6(input, input, settings, extra, 0);
    bnet_impl_UniquePtrFactory_Create_FileChunk_DownloadFlow(self, value);
    return self;
}

// @f4 0x142649be0
namespace ns_bnet_CallbackFactory_Create_CallbackWrapper_Callback_SessionAuthResult_3 {
// A bnet callback wrapper (a Callback with its handler), as far as used here.
struct CallbackWrapper
{
	void* m_vtable;
};

typedef void* (*AllocateHook)(unsigned long long a_size);
extern AllocateHook bnet_impl_Memory_s_allocator_address;

typedef std::unique_ptr<CallbackWrapper, void (*)(CallbackWrapper*)> CallbackPtr;

CallbackWrapper* bnet_CallbackWrapper_ctor_5(void* a_memory, const CallbackWrapper& a_other);
CallbackPtr bnet_impl_UniquePtrFactory_Create_lambda_588386b9(CallbackWrapper* a_wrapper);

// Copies the callback wrapper into a block from the allocation hook and hands it back owned by a unique_ptr
// whose deleter destroys it and frees the block.
CallbackPtr bnet_CallbackFactory_Create_CallbackWrapper_Callback_SessionAuthResult_3(const CallbackWrapper& a_other)
{
	void* memory = bnet_impl_Memory_s_allocator_address(0xe88);
	return bnet_impl_UniquePtrFactory_Create_lambda_588386b9(memory ? bnet_CallbackWrapper_ctor_5(memory, a_other) : 0);
}
}   // namespace ns_bnet_CallbackFactory_Create_CallbackWrapper_Callback_SessionAuthResult_3

// @f4 0x142649c40
namespace ns_bnet_CallbackFactory_Create_CallbackWrapper_Callback_SessionAuthResult_4 {
// bnet::CallbackFactory::Create<CallbackWrapper<Callback<SessionAuthResult, HttpResponseInfo>, lambda>,
// const CallbackWrapper&>: copies the wrapper into memory from the bnet allocator and hands it to a UniquePtr.
// The lambda's type cannot be named in C++, so the copy is spelled out and the wrapper's vtable is data.

namespace bnet
{
	extern void* (*bnet_impl_Memory_s_allocator_address)(unsigned __int64 size);   // bnet allocator
	extern const void* const bnet_CallbackWrapper_vftable_lambda_588386b9;                  // vtable of CallbackWrapper<Callback<SessionAuthResult, HttpResponseInfo>, lambda>

	// src: RTTI (bnet::SessionAuthResult)
	class SessionAuthResult
	{
	public:
		char m_data[0xa28];
	};

	// src: RTTI (bnet::HttpResponseInfo)
	class HttpResponseInfo
	{
	public:
		__int64 m_statusCode;
		__int64 m_contentLength;
		__int64 m_bytesReceived;
		unsigned __int64 m_headersLength;
		char m_headers[0x208];
		unsigned __int64 m_bodyLength;
		char m_body[0x200];
	};

	template <class T>
	class UniquePtr
	{
	public:
		~UniquePtr()
		{
			if (m_ptr)
				m_deleter(m_ptr);
		}

		T* m_ptr;
		void (*m_deleter)(T*);
	};

	// src: RTTI (bnet::Callback<SessionAuthResult, HttpResponseInfo>)
	class SessionAuthCallback
	{
	public:
		const void* m_vftable;        // 000
		void* m_context;              // 008
		bool m_dataSet;               // 010
		SessionAuthResult m_result;   // 018
		HttpResponseInfo m_info;      // A40
	};

	class SessionAuthCallbackWrapper;
	void bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(SessionAuthCallbackWrapper* self, const SessionAuthCallbackWrapper* other);   // Callback copy constructor
	UniquePtr<SessionAuthCallbackWrapper> bnet_impl_UniquePtrFactory_Create_lambda_588386b9(SessionAuthCallbackWrapper* ptr);           // _impl::UniquePtrFactory::Create

	// src: RTTI (bnet::CallbackWrapper<Callback<SessionAuthResult, HttpResponseInfo>, lambda>)
	class SessionAuthCallbackWrapper : public SessionAuthCallback
	{
	public:
		SessionAuthCallbackWrapper(const SessionAuthCallbackWrapper& other)
		{
			bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(this, &other);
			m_vftable = &bnet_CallbackWrapper_vftable_lambda_588386b9;
			m_owner = other.m_owner;
			m_listener = other.m_listener;
			m_function = other.m_function;
		}

		// the lambda's captures
		void* m_owner;      // E70
		void* m_listener;   // E78
		void* m_function;   // E80
	};

	UniquePtr<SessionAuthCallbackWrapper> bnet_CallbackFactory_Create_CallbackWrapper_Callback_SessionAuthResult_4(const SessionAuthCallbackWrapper& arg1)
	{
		return bnet_impl_UniquePtrFactory_Create_lambda_588386b9(new (bnet_impl_Memory_s_allocator_address(sizeof(SessionAuthCallbackWrapper))) SessionAuthCallbackWrapper(arg1));
	}
}
}   // namespace ns_bnet_CallbackFactory_Create_CallbackWrapper_Callback_SessionAuthResult_4

// @f4 0x14264d050
namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_bnet_std_5 {
extern void* (*bnet_impl_Memory_s_allocator)(size_t size);

namespace bnet_std
{
    struct void_t
    {
    };
}

namespace bnet
{
    class HttpResponseInfo;
    class ListLegalDocumentsFlow;

    template <class R, class A>
    class Callback
    {
    public:
        static void* operator new(size_t size) { return bnet_impl_Memory_s_allocator(size); }
        static void operator delete(void* ptr);

        Callback(const Callback& other) :
            unk08(other.unk08),
            unk10(other.unk10),
            unk18(0),
            unk20(-1),
            unk30(0)
        {
            buffer38[0] = 0;
            unk240 = 0;
            buffer248[0] = 0;
        }
        virtual ~Callback();
        virtual R Invoke(const A& arg) = 0;

        uint64_t unk08;
        uint8_t unk10;
        uint64_t unk18;
        int64_t unk20;
        uint64_t unk28;
        uint64_t unk30;
        char buffer38[0x208];
        uint64_t unk240;
        char buffer248[0x200];
    };

    template <class Base, class T>
    class CallbackBind : public Base
    {
    public:
        virtual bnet_std::void_t Invoke(const HttpResponseInfo& arg);

        T* object;
        uint64_t method;
        uint64_t methodAdjust;
    };

    typedef Callback<bnet_std::void_t, HttpResponseInfo> HttpResponseCallback;
    typedef CallbackBind<HttpResponseCallback, ListLegalDocumentsFlow> ChunkedUploadCallback;
}

// Owning handle: the callback plus the function that destroys and frees it.
struct CallbackHandle
{
    ~CallbackHandle();

    bnet::HttpResponseCallback* callback;
    void (*release)(bnet::HttpResponseCallback* callback);
};

CallbackHandle bnet_impl_UniquePtrFactory_Create_bnet_std_ListLegalDocumentsFlow(bnet::HttpResponseCallback* callback);

// Copies a bound ListLegalDocumentsFlow response callback to the heap and wraps it in an owning handle.
CallbackHandle bnet_CallbackFactory_Create_CallbackBind_Callback_bnet_std_5(const bnet::ChunkedUploadCallback& callback)
{
    return bnet_impl_UniquePtrFactory_Create_bnet_std_ListLegalDocumentsFlow(new bnet::ChunkedUploadCallback(callback));
}
}   // namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_bnet_std_5

// @f4 0x14264d110
void* bnet_impl_Memory_New_CallbackBind_Callback_bnet_std_6(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void bnet_impl_UniquePtrFactory_Create_bnet_std_ListLegalDocumentsFlow(void* self, void* value);

void* bnet_CallbackFactory_Create_CallbackBind_Callback_bnet_std_6(void* self, void* input, void* settings, void* extra)
{
    void* value = bnet_impl_Memory_New_CallbackBind_Callback_bnet_std_6(input, input, settings, extra, 0);
    bnet_impl_UniquePtrFactory_Create_bnet_std_ListLegalDocumentsFlow(self, value);
    return self;
}

// @f4 0x14264d170
void* bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_7(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void bnet_impl_UniquePtrFactory_Create_LegalDocument_ListLegalDocumentsFlow(void* self, void* value);

void* bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_7(void* self, void* input, void* settings, void* extra)
{
    void* value = bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_7(input, input, settings, extra, 0);
    bnet_impl_UniquePtrFactory_Create_LegalDocument_ListLegalDocumentsFlow(self, value);
    return self;
}

// @f4 0x14264d1a0
void* bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_8(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void bnet_impl_UniquePtrFactory_Create_LegalDocument_ListLegalDocumentsFlow(void* self, void* value);

void* bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_8(void* self, void* input, void* settings, void* extra)
{
    void* value = bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_8(input, input, settings, extra, 0);
    bnet_impl_UniquePtrFactory_Create_LegalDocument_ListLegalDocumentsFlow(self, value);
    return self;
}

// @f4 0x1426512d0
void* bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_9(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void bnet_impl_UniquePtrFactory_Create_LegalDocument_AccountQuickCreateFlow(void* self, void* value);

void* bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_9(void* self, void* input, void* settings, void* extra)
{
    void* value = bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_9(input, input, settings, extra, 0);
    bnet_impl_UniquePtrFactory_Create_LegalDocument_AccountQuickCreateFlow(self, value);
    return self;
}

// @f4 0x142651300
void* bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_10(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void bnet_impl_UniquePtrFactory_Create_LegalDocument_AccountQuickCreateFlow(void* self, void* value);

void* bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_10(void* self, void* input, void* settings, void* extra)
{
    void* value = bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_10(input, input, settings, extra, 0);
    bnet_impl_UniquePtrFactory_Create_LegalDocument_AccountQuickCreateFlow(self, value);
    return self;
}

// @f4 0x142651360
void* bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_11(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void bnet_impl_UniquePtrFactory_Create_BeamUserData(void* self, void* value);

void* bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_11(void* self, void* input, void* settings, void* extra)
{
    void* value = bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_11(input, input, settings, extra, 0);
    bnet_impl_UniquePtrFactory_Create_BeamUserData(self, value);
    return self;
}

// @f4 0x142651390
void* bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_12(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void bnet_impl_UniquePtrFactory_Create_BeamUserData(void* self, void* value);

void* bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_12(void* self, void* input, void* settings, void* extra)
{
    void* value = bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_12(input, input, settings, extra, 0);
    bnet_impl_UniquePtrFactory_Create_BeamUserData(self, value);
    return self;
}

// @f4 0x142653c60
namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_SessionAuthResult {
// The SDK's allocation hook; the creator's extra arguments are handed on to it.  src: reasoned name
extern void* (*bnet_impl_Memory_s_allocator_address)(size_t size, void* first, void* second, void* third, int flags);

// The argument passed on to the new object.  src: reasoned name
struct Source {
    char unknown000[1];
};

// The object being created.  src: reasoned name
struct Created {
    char unknown000[0xe88];
};

// Constructs the object in the given memory.  src: reasoned name
Created* bnet_CallbackBind_ctor_AnonymousAuthenticationFlow(void* memory, Source* source);

// An owning pointer to the created object.  src: reasoned name
struct OwnedPtr {
    char unknown000[8];
};

// Takes ownership of the created object.  src: reasoned name
OwnedPtr* bnet_impl_UniquePtrFactory_Create_AnonymousAuthenticationFlow(OwnedPtr* owner, Created* created);

// Allocates and constructs the object, then hands it to an owning pointer.
OwnedPtr* bnet_CallbackFactory_Create_CallbackBind_Callback_SessionAuthResult(OwnedPtr* result, Source* source, void* second, void* third)
{
    void* memory = bnet_impl_Memory_s_allocator_address(sizeof(Created), source, second, third, 0);
    Created* created = memory ? bnet_CallbackBind_ctor_AnonymousAuthenticationFlow(memory, source) : nullptr;
    bnet_impl_UniquePtrFactory_Create_AnonymousAuthenticationFlow(result, created);
    return result;
}
}   // namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_SessionAuthResult

// @f4 0x142653cc0
namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_SessionAuthResult_2 {
// src: PDB 1.10.155

extern "C" void* (*bnet_impl_Memory_s_allocator_address)(size_t);

struct BaseCb;
void bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(BaseCb* self, const BaseCb* other);

struct __declspec(novtable) BaseCb {
    virtual ~BaseCb();
    uint8_t unk08[0xe68];
    __forceinline BaseCb(const BaseCb& o) {
        bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(this, &o);
    }
};

namespace bnet {
class SessionAuthResult;
class HttpResponseInfo;
class AnonymousAuthenticationFlow;
template <class A, class B> class Callback {};
template <class Cb, class Flow>
class CallbackBind : public BaseCb {
public:
    uint64_t f0;
    uint64_t f1;
    uint64_t f2;
    __forceinline CallbackBind(const CallbackBind& o)
        : BaseCb(o), f0(o.f0), f1(o.f1), f2(o.f2) {}
    virtual ~CallbackBind();
};
}
typedef bnet::CallbackBind<bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>, bnet::AnonymousAuthenticationFlow> BindT;

struct SharedPtr;
void bnet_impl_UniquePtrFactory_Create_AnonymousAuthenticationFlow(SharedPtr* self, BindT* ptr);

struct SharedPtr {
    void* p;
    SharedPtr(BindT* ptr) { bnet_impl_UniquePtrFactory_Create_AnonymousAuthenticationFlow(this, ptr); }
    ~SharedPtr();
};

SharedPtr Create(const BindT& src)
{
    void* mem = bnet_impl_Memory_s_allocator_address(sizeof(BindT));
    return SharedPtr(new (mem) BindT(src));
}
}   // namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_SessionAuthResult_2

// @f4 0x142654740
namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_SessionAuthResult_3 {
// The SDK's allocation hook; the creator's extra arguments are handed on to it.  src: reasoned name
extern void* (*bnet_impl_Memory_s_allocator_address)(size_t size, void* first, void* second, void* third, int flags);

// The argument passed on to the new object.  src: reasoned name
struct Source {
    char unknown000[1];
};

// The object being created.  src: reasoned name
struct Created {
    char unknown000[0xe88];
};

// Constructs the object in the given memory.  src: reasoned name
Created* bnet_CallbackBind_ctor_SessionAnonymousCreateFlow(void* memory, Source* source);

// An owning pointer to the created object.  src: reasoned name
struct OwnedPtr {
    char unknown000[8];
};

// Takes ownership of the created object.  src: reasoned name
OwnedPtr* bnet_impl_UniquePtrFactory_Create_SessionAnonymousCreateFlow(OwnedPtr* owner, Created* created);

// Allocates and constructs the object, then hands it to an owning pointer.
OwnedPtr* bnet_CallbackFactory_Create_CallbackBind_Callback_SessionAuthResult_3(OwnedPtr* result, Source* source, void* second, void* third)
{
    void* memory = bnet_impl_Memory_s_allocator_address(sizeof(Created), source, second, third, 0);
    Created* created = memory ? bnet_CallbackBind_ctor_SessionAnonymousCreateFlow(memory, source) : nullptr;
    bnet_impl_UniquePtrFactory_Create_SessionAnonymousCreateFlow(result, created);
    return result;
}
}   // namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_SessionAuthResult_3

// @f4 0x1426547a0
namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_SessionAuthResult_4 {
// src: PDB 1.10.155

extern "C" void* (*bnet_impl_Memory_s_allocator_address)(size_t);

struct BaseCb;
void bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(BaseCb* self, const BaseCb* other);

struct __declspec(novtable) BaseCb {
    virtual ~BaseCb();
    uint8_t unk08[0xe68];
    __forceinline BaseCb(const BaseCb& o) {
        bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(this, &o);
    }
};

namespace bnet {
class SessionAuthResult;
class HttpResponseInfo;
class SessionAnonymousCreateFlow;
template <class A, class B> class Callback {};
template <class Cb, class Flow>
class CallbackBind : public BaseCb {
public:
    uint64_t f0;
    uint64_t f1;
    uint64_t f2;
    __forceinline CallbackBind(const CallbackBind& o)
        : BaseCb(o), f0(o.f0), f1(o.f1), f2(o.f2) {}
    virtual ~CallbackBind();
};
}
typedef bnet::CallbackBind<bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>, bnet::SessionAnonymousCreateFlow> BindT;

struct SharedPtr;
void bnet_impl_UniquePtrFactory_Create_SessionAnonymousCreateFlow(SharedPtr* self, BindT* ptr);

struct SharedPtr {
    void* p;
    SharedPtr(BindT* ptr) { bnet_impl_UniquePtrFactory_Create_SessionAnonymousCreateFlow(this, ptr); }
    ~SharedPtr();
};

SharedPtr Create(const BindT& src)
{
    void* mem = bnet_impl_Memory_s_allocator_address(sizeof(BindT));
    return SharedPtr(new (mem) BindT(src));
}
}   // namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_SessionAuthResult_4

// @f4 0x142655130
namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_SessionAuthResult_5 {
// A bnet callback wrapper (a Callback with its handler), as far as used here.
struct CallbackWrapper
{
	void* m_vtable;
};

typedef void* (*AllocateHook)(unsigned long long a_size);
extern AllocateHook bnet_impl_Memory_s_allocator_address;

typedef std::unique_ptr<CallbackWrapper, void (*)(CallbackWrapper*)> CallbackPtr;

CallbackWrapper* bnet_CallbackBind_ctor_SessionQuickCreateFlow(void* a_memory, const CallbackWrapper& a_other);
CallbackPtr bnet_impl_UniquePtrFactory_Create_SessionQuickCreateFlow(CallbackWrapper* a_wrapper);

// Copies the callback wrapper into a block from the allocation hook and hands it back owned by a unique_ptr
// whose deleter destroys it and frees the block.
CallbackPtr bnet_CallbackFactory_Create_CallbackBind_Callback_SessionAuthResult_5(const CallbackWrapper& a_other)
{
	void* memory = bnet_impl_Memory_s_allocator_address(0xe88);
	return bnet_impl_UniquePtrFactory_Create_SessionQuickCreateFlow(memory ? bnet_CallbackBind_ctor_SessionQuickCreateFlow(memory, a_other) : 0);
}
}   // namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_SessionAuthResult_5

// @f4 0x142655190
namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_SessionAuthResult_6 {
// src: PDB 1.10.155

extern "C" void* (*bnet_impl_Memory_s_allocator_address)(size_t);

struct BaseCb;
void bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(BaseCb* self, const BaseCb* other);

struct __declspec(novtable) BaseCb {
    virtual ~BaseCb();
    uint8_t unk08[0xe68];
    __forceinline BaseCb(const BaseCb& o) {
        bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(this, &o);
    }
};

namespace bnet {
class SessionAuthResult;
class HttpResponseInfo;
class SessionQuickCreateFlow;
template <class A, class B> class Callback {};
template <class Cb, class Flow>
class CallbackBind : public BaseCb {
public:
    uint64_t f0;
    uint64_t f1;
    uint64_t f2;
    __forceinline CallbackBind(const CallbackBind& o)
        : BaseCb(o), f0(o.f0), f1(o.f1), f2(o.f2) {}
    virtual ~CallbackBind();
};
}
typedef bnet::CallbackBind<bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>, bnet::SessionQuickCreateFlow> BindT;

struct SharedPtr;
void bnet_impl_UniquePtrFactory_Create_SessionQuickCreateFlow(SharedPtr* self, BindT* ptr);

struct SharedPtr {
    void* p;
    SharedPtr(BindT* ptr) { bnet_impl_UniquePtrFactory_Create_SessionQuickCreateFlow(this, ptr); }
    ~SharedPtr();
};

SharedPtr Create(const BindT& src)
{
    void* mem = bnet_impl_Memory_s_allocator_address(sizeof(BindT));
    return SharedPtr(new (mem) BindT(src));
}
}   // namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_SessionAuthResult_6

// @f4 0x142656540
void* bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_13(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void bnet_impl_UniquePtrFactory_Create_BeamAuthResult_UserCredentialsAuthenticationFlow(void* self, void* value);

void* bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_13(void* self, void* input, void* settings, void* extra)
{
    void* value = bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_13(input, input, settings, extra, 0);
    bnet_impl_UniquePtrFactory_Create_BeamAuthResult_UserCredentialsAuthenticationFlow(self, value);
    return self;
}

// @f4 0x142656570
void* bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_14(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void bnet_impl_UniquePtrFactory_Create_BeamAuthResult_UserCredentialsAuthenticationFlow(void* self, void* value);

void* bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_14(void* self, void* input, void* settings, void* extra)
{
    void* value = bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_14(input, input, settings, extra, 0);
    bnet_impl_UniquePtrFactory_Create_BeamAuthResult_UserCredentialsAuthenticationFlow(self, value);
    return self;
}

// @f4 0x1426565d0
namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_SessionAuthResult_7 {
// The SDK's allocation hook; the creator's extra arguments are handed on to it.  src: reasoned name
extern void* (*bnet_impl_Memory_s_allocator_address)(size_t size, void* first, void* second, void* third, int flags);

// The argument passed on to the new object.  src: reasoned name
struct Source {
    char unknown000[1];
};

// The object being created.  src: reasoned name
struct Created {
    char unknown000[0xe88];
};

// Constructs the object in the given memory.  src: reasoned name
Created* bnet_CallbackBind_ctor_UserCredentialsAuthenticationFlow(void* memory, Source* source);

// An owning pointer to the created object.  src: reasoned name
struct OwnedPtr {
    char unknown000[8];
};

// Takes ownership of the created object.  src: reasoned name
OwnedPtr* bnet_impl_UniquePtrFactory_Create_SessionAuthResult_UserCredentialsAuthenticationFlow(OwnedPtr* owner, Created* created);

// Allocates and constructs the object, then hands it to an owning pointer.
OwnedPtr* bnet_CallbackFactory_Create_CallbackBind_Callback_SessionAuthResult_7(OwnedPtr* result, Source* source, void* second, void* third)
{
    void* memory = bnet_impl_Memory_s_allocator_address(sizeof(Created), source, second, third, 0);
    Created* created = memory ? bnet_CallbackBind_ctor_UserCredentialsAuthenticationFlow(memory, source) : nullptr;
    bnet_impl_UniquePtrFactory_Create_SessionAuthResult_UserCredentialsAuthenticationFlow(result, created);
    return result;
}
}   // namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_SessionAuthResult_7

// @f4 0x142656630
namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_SessionAuthResult_8 {
// src: PDB 1.10.155

extern "C" void* (*bnet_impl_Memory_s_allocator_address)(size_t);

struct BaseCb;
void bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(BaseCb* self, const BaseCb* other);

struct __declspec(novtable) BaseCb {
    virtual ~BaseCb();
    uint8_t unk08[0xe68];
    __forceinline BaseCb(const BaseCb& o) {
        bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(this, &o);
    }
};

namespace bnet {
class SessionAuthResult;
class HttpResponseInfo;
class UserCredentialsAuthenticationFlow;
template <class A, class B> class Callback {};
template <class Cb, class Flow>
class CallbackBind : public BaseCb {
public:
    uint64_t f0;
    uint64_t f1;
    uint64_t f2;
    __forceinline CallbackBind(const CallbackBind& o)
        : BaseCb(o), f0(o.f0), f1(o.f1), f2(o.f2) {}
    virtual ~CallbackBind();
};
}
typedef bnet::CallbackBind<bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>, bnet::UserCredentialsAuthenticationFlow> BindT;

struct SharedPtr;
void bnet_impl_UniquePtrFactory_Create_SessionAuthResult_UserCredentialsAuthenticationFlow(SharedPtr* self, BindT* ptr);

struct SharedPtr {
    void* p;
    SharedPtr(BindT* ptr) { bnet_impl_UniquePtrFactory_Create_SessionAuthResult_UserCredentialsAuthenticationFlow(this, ptr); }
    ~SharedPtr();
};

SharedPtr Create(const BindT& src)
{
    void* mem = bnet_impl_Memory_s_allocator_address(sizeof(BindT));
    return SharedPtr(new (mem) BindT(src));
}
}   // namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_SessionAuthResult_8

// @f4 0x142657eb0
namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_bnet_std_7 {
extern void* (*bnet_impl_Memory_s_allocator)(size_t size);

namespace bnet_std
{
    struct void_t
    {
    };
}

namespace bnet
{
    class HttpResponseInfo;
    class ExternalAuthenticationFlow;

    template <class R, class A>
    class Callback
    {
    public:
        static void* operator new(size_t size) { return bnet_impl_Memory_s_allocator(size); }
        static void operator delete(void* ptr);

        Callback(const Callback& other) :
            unk08(other.unk08),
            unk10(other.unk10),
            unk18(0),
            unk20(-1),
            unk30(0)
        {
            buffer38[0] = 0;
            unk240 = 0;
            buffer248[0] = 0;
        }
        virtual ~Callback();
        virtual R Invoke(const A& arg) = 0;

        uint64_t unk08;
        uint8_t unk10;
        uint64_t unk18;
        int64_t unk20;
        uint64_t unk28;
        uint64_t unk30;
        char buffer38[0x208];
        uint64_t unk240;
        char buffer248[0x200];
    };

    template <class Base, class T>
    class CallbackBind : public Base
    {
    public:
        virtual bnet_std::void_t Invoke(const HttpResponseInfo& arg);

        T* object;
        uint64_t method;
        uint64_t methodAdjust;
    };

    typedef Callback<bnet_std::void_t, HttpResponseInfo> HttpResponseCallback;
    typedef CallbackBind<HttpResponseCallback, ExternalAuthenticationFlow> ChunkedUploadCallback;
}

// Owning handle: the callback plus the function that destroys and frees it.
struct CallbackHandle
{
    ~CallbackHandle();

    bnet::HttpResponseCallback* callback;
    void (*release)(bnet::HttpResponseCallback* callback);
};

CallbackHandle bnet_impl_UniquePtrFactory_Create_bnet_std_ExternalAuthenticationFlow(bnet::HttpResponseCallback* callback);

// Copies a bound ExternalAuthenticationFlow response callback to the heap and wraps it in an owning handle.
CallbackHandle bnet_CallbackFactory_Create_CallbackBind_Callback_bnet_std_7(const bnet::ChunkedUploadCallback& callback)
{
    return bnet_impl_UniquePtrFactory_Create_bnet_std_ExternalAuthenticationFlow(new bnet::ChunkedUploadCallback(callback));
}
}   // namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_bnet_std_7

// @f4 0x142657f70
void* bnet_impl_Memory_New_CallbackBind_Callback_bnet_std_8(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void bnet_impl_UniquePtrFactory_Create_bnet_std_ExternalAuthenticationFlow(void* self, void* value);

void* bnet_CallbackFactory_Create_CallbackBind_Callback_bnet_std_8(void* self, void* input, void* settings, void* extra)
{
    void* value = bnet_impl_Memory_New_CallbackBind_Callback_bnet_std_8(input, input, settings, extra, 0);
    bnet_impl_UniquePtrFactory_Create_bnet_std_ExternalAuthenticationFlow(self, value);
    return self;
}

// @f4 0x142657fd0
void* bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_15(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void bnet_impl_UniquePtrFactory_Create_BeamAuthResult_ExternalAuthenticationFlow(void* self, void* value);

void* bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_15(void* self, void* input, void* settings, void* extra)
{
    void* value = bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_15(input, input, settings, extra, 0);
    bnet_impl_UniquePtrFactory_Create_BeamAuthResult_ExternalAuthenticationFlow(self, value);
    return self;
}

// @f4 0x142658000
void* bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_16(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void bnet_impl_UniquePtrFactory_Create_BeamAuthResult_ExternalAuthenticationFlow(void* self, void* value);

void* bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_16(void* self, void* input, void* settings, void* extra)
{
    void* value = bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_16(input, input, settings, extra, 0);
    bnet_impl_UniquePtrFactory_Create_BeamAuthResult_ExternalAuthenticationFlow(self, value);
    return self;
}

// @f4 0x142658060
namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_SessionAuthResult_9 {
// The SDK's allocation hook; the creator's extra arguments are handed on to it.  src: reasoned name
extern void* (*bnet_impl_Memory_s_allocator_address)(size_t size, void* first, void* second, void* third, int flags);

// The argument passed on to the new object.  src: reasoned name
struct Source {
    char unknown000[1];
};

// The object being created.  src: reasoned name
struct Created {
    char unknown000[0xe88];
};

// Constructs the object in the given memory.  src: reasoned name
Created* bnet_CallbackBind_ctor_ExternalAuthenticationFlow(void* memory, Source* source);

// An owning pointer to the created object.  src: reasoned name
struct OwnedPtr {
    char unknown000[8];
};

// Takes ownership of the created object.  src: reasoned name
OwnedPtr* bnet_impl_UniquePtrFactory_Create_SessionAuthResult_ExternalAuthenticationFlow(OwnedPtr* owner, Created* created);

// Allocates and constructs the object, then hands it to an owning pointer.
OwnedPtr* bnet_CallbackFactory_Create_CallbackBind_Callback_SessionAuthResult_9(OwnedPtr* result, Source* source, void* second, void* third)
{
    void* memory = bnet_impl_Memory_s_allocator_address(sizeof(Created), source, second, third, 0);
    Created* created = memory ? bnet_CallbackBind_ctor_ExternalAuthenticationFlow(memory, source) : nullptr;
    bnet_impl_UniquePtrFactory_Create_SessionAuthResult_ExternalAuthenticationFlow(result, created);
    return result;
}
}   // namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_SessionAuthResult_9

// @f4 0x1426580c0
namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_SessionAuthResult_10 {
// src: PDB 1.10.155

extern "C" void* (*bnet_impl_Memory_s_allocator_address)(size_t);

struct BaseCb;
void bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(BaseCb* self, const BaseCb* other);

struct __declspec(novtable) BaseCb {
    virtual ~BaseCb();
    uint8_t unk08[0xe68];
    __forceinline BaseCb(const BaseCb& o) {
        bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(this, &o);
    }
};

namespace bnet {
class SessionAuthResult;
class HttpResponseInfo;
class ExternalAuthenticationFlow;
template <class A, class B> class Callback {};
template <class Cb, class Flow>
class CallbackBind : public BaseCb {
public:
    uint64_t f0;
    uint64_t f1;
    uint64_t f2;
    __forceinline CallbackBind(const CallbackBind& o)
        : BaseCb(o), f0(o.f0), f1(o.f1), f2(o.f2) {}
    virtual ~CallbackBind();
};
}
typedef bnet::CallbackBind<bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>, bnet::ExternalAuthenticationFlow> BindT;

struct SharedPtr;
void bnet_impl_UniquePtrFactory_Create_SessionAuthResult_ExternalAuthenticationFlow(SharedPtr* self, BindT* ptr);

struct SharedPtr {
    void* p;
    SharedPtr(BindT* ptr) { bnet_impl_UniquePtrFactory_Create_SessionAuthResult_ExternalAuthenticationFlow(this, ptr); }
    ~SharedPtr();
};

SharedPtr Create(const BindT& src)
{
    void* mem = bnet_impl_Memory_s_allocator_address(sizeof(BindT));
    return SharedPtr(new (mem) BindT(src));
}
}   // namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_SessionAuthResult_10

// @f4 0x14265a1c0
namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_SessionAuthResult_11 {
// The SDK's allocation hook; the creator's extra arguments are handed on to it.  src: reasoned name
extern void* (*bnet_impl_Memory_s_allocator_address)(size_t size, void* first, void* second, void* third, int flags);

// The argument passed on to the new object.  src: reasoned name
struct Source {
    char unknown000[1];
};

// The object being created.  src: reasoned name
struct Created {
    char unknown000[0xe88];
};

// Constructs the object in the given memory.  src: reasoned name
Created* bnet_CallbackBind_ctor_GameCodeAuthenticationFlow(void* memory, Source* source);

// An owning pointer to the created object.  src: reasoned name
struct OwnedPtr {
    char unknown000[8];
};

// Takes ownership of the created object.  src: reasoned name
OwnedPtr* bnet_impl_UniquePtrFactory_Create_GameCodeAuthenticationFlow(OwnedPtr* owner, Created* created);

// Allocates and constructs the object, then hands it to an owning pointer.
OwnedPtr* bnet_CallbackFactory_Create_CallbackBind_Callback_SessionAuthResult_11(OwnedPtr* result, Source* source, void* second, void* third)
{
    void* memory = bnet_impl_Memory_s_allocator_address(sizeof(Created), source, second, third, 0);
    Created* created = memory ? bnet_CallbackBind_ctor_GameCodeAuthenticationFlow(memory, source) : nullptr;
    bnet_impl_UniquePtrFactory_Create_GameCodeAuthenticationFlow(result, created);
    return result;
}
}   // namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_SessionAuthResult_11

// @f4 0x14265a220
namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_SessionAuthResult_12 {
// src: PDB 1.10.155

extern "C" void* (*bnet_impl_Memory_s_allocator_address)(size_t);

struct BaseCb;
void bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(BaseCb* self, const BaseCb* other);

struct __declspec(novtable) BaseCb {
    virtual ~BaseCb();
    uint8_t unk08[0xe68];
    __forceinline BaseCb(const BaseCb& o) {
        bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(this, &o);
    }
};

namespace bnet {
class SessionAuthResult;
class HttpResponseInfo;
class GameCodeAuthenticationFlow;
template <class A, class B> class Callback {};
template <class Cb, class Flow>
class CallbackBind : public BaseCb {
public:
    uint64_t f0;
    uint64_t f1;
    uint64_t f2;
    __forceinline CallbackBind(const CallbackBind& o)
        : BaseCb(o), f0(o.f0), f1(o.f1), f2(o.f2) {}
    virtual ~CallbackBind();
};
}
typedef bnet::CallbackBind<bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>, bnet::GameCodeAuthenticationFlow> BindT;

struct SharedPtr;
void bnet_impl_UniquePtrFactory_Create_GameCodeAuthenticationFlow(SharedPtr* self, BindT* ptr);

struct SharedPtr {
    void* p;
    SharedPtr(BindT* ptr) { bnet_impl_UniquePtrFactory_Create_GameCodeAuthenticationFlow(this, ptr); }
    ~SharedPtr();
};

SharedPtr Create(const BindT& src)
{
    void* mem = bnet_impl_Memory_s_allocator_address(sizeof(BindT));
    return SharedPtr(new (mem) BindT(src));
}
}   // namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_SessionAuthResult_12

// @f4 0x14265aca0
namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_bnet_std_9 {
extern void* (*bnet_impl_Memory_s_allocator_address)(size_t a_size);  // bnet SDK allocator hook

namespace bnet_std
{
	struct void_t
	{
	};
}

namespace bnet
{
	class HttpResponseInfo;
	class __virtual_inheritance UnlinkAccountFlow;

	template <class R, class A>
	class Callback;

	// Owning handle to a heap callback.
	template <class R, class A>
	class CallbackPtr
	{
	public:
		~CallbackPtr();

		Callback<R, A>* callback;  // 00
	};

	// A fixed text buffer with its length.
	template <size_t N>
	struct FixedText
	{
		FixedText() : length(0) { text[0] = 0; }

		uint64_t length;   // 00
		char     text[N];  // 08
	};

	template <class R, class A>
	class Callback  // src: RTTI
	{
	public:
		Callback(const Callback& a_rhs) :
			context(a_rhs.context),
			enabled(a_rhs.enabled),
			unk18(0),
			requestID(static_cast<uint64_t>(-1))
		{
		}

		virtual ~Callback();
		virtual R Invoke(const A& a_arg) = 0;
		virtual CallbackPtr<R, A> Clone() const = 0;

		static void* operator new(size_t a_size) throw() { return bnet_impl_Memory_s_allocator_address(a_size); }
		static void operator delete(void* a_ptr);

		uint64_t       context;    // 008
		bool           enabled;    // 010
		uint64_t       unk18;      // 018
		uint64_t       requestID;  // 020
		uint64_t       unk28;      // 028
		FixedText<0x208> name;     // 030
		FixedText<0x200> detail;   // 240
	};

	template <class CB, class T>
	class CallbackBind;

	template <class R, class A, class T>
	class CallbackBind<Callback<R, A>, T> : public Callback<R, A>  // src: RTTI
	{
	public:
		typedef R (T::*Method)(const A&);

		CallbackBind(const CallbackBind& a_rhs) :
			Callback<R, A>(a_rhs),
			target(a_rhs.target),
			method(a_rhs.method)
		{
		}

		virtual R Invoke(const A& a_arg);
		virtual CallbackPtr<R, A> Clone() const;

		T*     target;  // 448
		Method method;  // 450
	};

	// Wraps a heap callback in an owning handle.
	CallbackPtr<bnet_std::void_t, HttpResponseInfo> bnet_impl_UniquePtrFactory_Create_bnet_std_UnlinkAccountFlow(Callback<bnet_std::void_t, HttpResponseInfo>* a_callback);

	typedef CallbackBind<Callback<bnet_std::void_t, HttpResponseInfo>, UnlinkAccountFlow> UnlinkResponseCallback;

	// src: reasoned - heap copy of an UnlinkAccountFlow HTTP response callback (RTTI names the classes)
	CallbackPtr<bnet_std::void_t, HttpResponseInfo> bnet_CallbackFactory_Create_CallbackBind_Callback_bnet_std_9(const UnlinkResponseCallback& a_callback)
	{
		return bnet_impl_UniquePtrFactory_Create_bnet_std_UnlinkAccountFlow(new UnlinkResponseCallback(a_callback));
	}
}
}   // namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_bnet_std_9

// @f4 0x14265ad60
void* bnet_impl_Memory_New_CallbackBind_Callback_bnet_std_10(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void bnet_impl_UniquePtrFactory_Create_bnet_std_UnlinkAccountFlow(void* self, void* value);

void* bnet_CallbackFactory_Create_CallbackBind_Callback_bnet_std_10(void* self, void* input, void* settings, void* extra)
{
    void* value = bnet_impl_Memory_New_CallbackBind_Callback_bnet_std_10(input, input, settings, extra, 0);
    bnet_impl_UniquePtrFactory_Create_bnet_std_UnlinkAccountFlow(self, value);
    return self;
}

// @f4 0x14265adc0
void* bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_17(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void bnet_impl_UniquePtrFactory_Create_UpgradeTokenResult(void* self, void* value);

void* bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_17(void* self, void* input, void* settings, void* extra)
{
    void* value = bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_17(input, input, settings, extra, 0);
    bnet_impl_UniquePtrFactory_Create_UpgradeTokenResult(self, value);
    return self;
}

// @f4 0x14265adf0
void* bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_18(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void bnet_impl_UniquePtrFactory_Create_UpgradeTokenResult(void* self, void* value);

void* bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_18(void* self, void* input, void* settings, void* extra)
{
    void* value = bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_18(input, input, settings, extra, 0);
    bnet_impl_UniquePtrFactory_Create_UpgradeTokenResult(self, value);
    return self;
}

// @f4 0x142661040
namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_19 {
void* bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_19(void* first, void* second, void* third, void* fourth, int flags);

struct Value
{
    Value(void* first, void* second, void* third);

    void* data;
};

void bnet_impl_UniquePtrFactory_Create_ExternalAccountInfo(Value* value, void* source);

// Initialises the value from bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_19 of the arguments (the first is passed for both leading parameters).
Value::Value(void* first, void* second, void* third)
{
    bnet_impl_UniquePtrFactory_Create_ExternalAccountInfo(this, bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_19(first, first, second, third, 0));
}
}   // namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_19

// @f4 0x142661070
void* bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_20(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void bnet_impl_UniquePtrFactory_Create_ExternalAccountInfo(void* self, void* value);

void* bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_20(void* self, void* input, void* settings, void* extra)
{
    void* value = bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_20(input, input, settings, extra, 0);
    bnet_impl_UniquePtrFactory_Create_ExternalAccountInfo(self, value);
    return self;
}

// @f4 0x1426686d0
namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_SessionAuthResult_13 {
// A bnet callback wrapper (a Callback with its handler), as far as used here.
struct CallbackWrapper
{
	void* m_vtable;
};

typedef void* (*AllocateHook)(unsigned long long a_size);
extern AllocateHook bnet_impl_Memory_s_allocator_address;

typedef std::unique_ptr<CallbackWrapper, void (*)(CallbackWrapper*)> CallbackPtr;

CallbackWrapper* bnet_CallbackBind_ctor_GameAccountLinkFlow(void* a_memory, const CallbackWrapper& a_other);
CallbackPtr bnet_impl_UniquePtrFactory_Create_GameAccountLinkFlow(CallbackWrapper* a_wrapper);

// Copies the callback wrapper into a block from the allocation hook and hands it back owned by a unique_ptr
// whose deleter destroys it and frees the block.
CallbackPtr bnet_CallbackFactory_Create_CallbackBind_Callback_SessionAuthResult_13(const CallbackWrapper& a_other)
{
	void* memory = bnet_impl_Memory_s_allocator_address(0xe88);
	return bnet_impl_UniquePtrFactory_Create_GameAccountLinkFlow(memory ? bnet_CallbackBind_ctor_GameAccountLinkFlow(memory, a_other) : 0);
}
}   // namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_SessionAuthResult_13

// @f4 0x142668730
namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_SessionAuthResult_14 {
// src: PDB 1.10.155

extern "C" void* (*bnet_impl_Memory_s_allocator_address)(size_t);

struct BaseCb;
void bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(BaseCb* self, const BaseCb* other);

struct __declspec(novtable) BaseCb {
    virtual ~BaseCb();
    uint8_t unk08[0xe68];
    __forceinline BaseCb(const BaseCb& o) {
        bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(this, &o);
    }
};

namespace bnet {
class SessionAuthResult;
class HttpResponseInfo;
class GameAccountLinkFlow;
template <class A, class B> class Callback {};
template <class Cb, class Flow>
class CallbackBind : public BaseCb {
public:
    uint64_t f0;
    uint64_t f1;
    uint64_t f2;
    __forceinline CallbackBind(const CallbackBind& o)
        : BaseCb(o), f0(o.f0), f1(o.f1), f2(o.f2) {}
    virtual ~CallbackBind();
};
}
typedef bnet::CallbackBind<bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>, bnet::GameAccountLinkFlow> BindT;

struct SharedPtr;
void bnet_impl_UniquePtrFactory_Create_GameAccountLinkFlow(SharedPtr* self, BindT* ptr);

struct SharedPtr {
    void* p;
    SharedPtr(BindT* ptr) { bnet_impl_UniquePtrFactory_Create_GameAccountLinkFlow(this, ptr); }
    ~SharedPtr();
};

SharedPtr Create(const BindT& src)
{
    void* mem = bnet_impl_Memory_s_allocator_address(sizeof(BindT));
    return SharedPtr(new (mem) BindT(src));
}
}   // namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_SessionAuthResult_14

// @f4 0x142669190
namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_SessionAuthResult_15 {
// The SDK's allocation hook; the creator's extra arguments are handed on to it.  src: reasoned name
extern void* (*bnet_impl_Memory_s_allocator_address)(size_t size, void* first, void* second, void* third, int flags);

// The argument passed on to the new object.  src: reasoned name
struct Source {
    char unknown000[1];
};

// The object being created.  src: reasoned name
struct Created {
    char unknown000[0xe88];
};

// Constructs the object in the given memory.  src: reasoned name
Created* bnet_CallbackBind_ctor_GameAccountLinkConflictResolveFlow(void* memory, Source* source);

// An owning pointer to the created object.  src: reasoned name
struct OwnedPtr {
    char unknown000[8];
};

// Takes ownership of the created object.  src: reasoned name
OwnedPtr* bnet_impl_UniquePtrFactory_Create_SessionAuthResult_GameAccountLinkConflictResolveFlow(OwnedPtr* owner, Created* created);

// Allocates and constructs the object, then hands it to an owning pointer.
OwnedPtr* bnet_CallbackFactory_Create_CallbackBind_Callback_SessionAuthResult_15(OwnedPtr* result, Source* source, void* second, void* third)
{
    void* memory = bnet_impl_Memory_s_allocator_address(sizeof(Created), source, second, third, 0);
    Created* created = memory ? bnet_CallbackBind_ctor_GameAccountLinkConflictResolveFlow(memory, source) : nullptr;
    bnet_impl_UniquePtrFactory_Create_SessionAuthResult_GameAccountLinkConflictResolveFlow(result, created);
    return result;
}
}   // namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_SessionAuthResult_15

// @f4 0x1426691f0
namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_SessionAuthResult_16 {
// src: PDB 1.10.155

extern "C" void* (*bnet_impl_Memory_s_allocator_address)(size_t);

struct BaseCb;
void bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(BaseCb* self, const BaseCb* other);

struct __declspec(novtable) BaseCb {
    virtual ~BaseCb();
    uint8_t unk08[0xe68];
    __forceinline BaseCb(const BaseCb& o) {
        bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(this, &o);
    }
};

namespace bnet {
class SessionAuthResult;
class HttpResponseInfo;
class GameAccountLinkConflictResolveFlow;
template <class A, class B> class Callback {};
template <class Cb, class Flow>
class CallbackBind : public BaseCb {
public:
    uint64_t f0;
    uint64_t f1;
    uint64_t f2;
    __forceinline CallbackBind(const CallbackBind& o)
        : BaseCb(o), f0(o.f0), f1(o.f1), f2(o.f2) {}
    virtual ~CallbackBind();
};
}
typedef bnet::CallbackBind<bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>, bnet::GameAccountLinkConflictResolveFlow> BindT;

struct SharedPtr;
void bnet_impl_UniquePtrFactory_Create_SessionAuthResult_GameAccountLinkConflictResolveFlow(SharedPtr* self, BindT* ptr);

struct SharedPtr {
    void* p;
    SharedPtr(BindT* ptr) { bnet_impl_UniquePtrFactory_Create_SessionAuthResult_GameAccountLinkConflictResolveFlow(this, ptr); }
    ~SharedPtr();
};

SharedPtr Create(const BindT& src)
{
    void* mem = bnet_impl_Memory_s_allocator_address(sizeof(BindT));
    return SharedPtr(new (mem) BindT(src));
}
}   // namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_SessionAuthResult_16

// @f4 0x142669c00
namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_SessionAuthResult_17 {
// The engine allocator the callback object is taken from.  src: reasoned name
extern "C" void* (*bnet_impl_Memory_s_allocator_address)(size_t size);

// A holder that owns one callback object together with its release function.
// src: reasoned name
struct CallbackHolder {
    void* object;
    void (*release)(void*);
};

// The state word published while the callback is being attached.  src: reasoned name
struct AttachState {
    volatile int32_t state;
    char pad[0x0c];
};

// Builds the bound callback and installs it on the holder.  src: reasoned name
extern "C" void* bnet_CallbackBind_ctor_GameAccountExternalLinkConflictResolveFlow(void* memory, void* source);
extern "C" CallbackHolder* bnet_impl_UniquePtrFactory_Create_SessionAuthResult_GameAccountExternalLinkConflictResolveFlow(CallbackHolder* holder, void* callback);

extern "C" CallbackHolder* bnet_CallbackFactory_Create_CallbackBind_Callback_SessionAuthResult_17(CallbackHolder* holder, void* source)
{
    AttachState state = { 0 };
    void* callback = 0;
    void* memory = bnet_impl_Memory_s_allocator_address(0xe88);
    if (memory)
        callback = bnet_CallbackBind_ctor_GameAccountExternalLinkConflictResolveFlow(memory, source);
    bnet_impl_UniquePtrFactory_Create_SessionAuthResult_GameAccountExternalLinkConflictResolveFlow(holder, callback);
    return holder;
}
}   // namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_SessionAuthResult_17

// @f4 0x142669c60
namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_SessionAuthResult_18 {
// src: PDB 1.10.155

extern "C" void* (*bnet_impl_Memory_s_allocator_address)(size_t);

struct BaseCb;
void bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(BaseCb* self, const BaseCb* other);

struct __declspec(novtable) BaseCb {
    virtual ~BaseCb();
    uint8_t unk08[0xe68];
    __forceinline BaseCb(const BaseCb& o) {
        bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(this, &o);
    }
};

namespace bnet {
class SessionAuthResult;
class HttpResponseInfo;
class GameAccountExternalLinkConflictResolveFlow;
template <class A, class B> class Callback {};
template <class Cb, class Flow>
class CallbackBind : public BaseCb {
public:
    uint64_t f0;
    uint64_t f1;
    uint64_t f2;
    __forceinline CallbackBind(const CallbackBind& o)
        : BaseCb(o), f0(o.f0), f1(o.f1), f2(o.f2) {}
    virtual ~CallbackBind();
};
}
typedef bnet::CallbackBind<bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>, bnet::GameAccountExternalLinkConflictResolveFlow> BindT;

struct SharedPtr;
void bnet_impl_UniquePtrFactory_Create_SessionAuthResult_GameAccountExternalLinkConflictResolveFlow(SharedPtr* self, BindT* ptr);

struct SharedPtr {
    void* p;
    SharedPtr(BindT* ptr) { bnet_impl_UniquePtrFactory_Create_SessionAuthResult_GameAccountExternalLinkConflictResolveFlow(this, ptr); }
    ~SharedPtr();
};

SharedPtr Create(const BindT& src)
{
    void* mem = bnet_impl_Memory_s_allocator_address(sizeof(BindT));
    return SharedPtr(new (mem) BindT(src));
}
}   // namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_SessionAuthResult_18

// @f4 0x14266a680
void* bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_21(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void bnet_impl_UniquePtrFactory_Create_BeamAuthResult_GameAccountUserCredentialsAuthenticationFlow(void* self, void* value);

void* bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_21(void* self, void* input, void* settings, void* extra)
{
    void* value = bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_21(input, input, settings, extra, 0);
    bnet_impl_UniquePtrFactory_Create_BeamAuthResult_GameAccountUserCredentialsAuthenticationFlow(self, value);
    return self;
}

// @f4 0x14266a6b0
void* bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_22(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void bnet_impl_UniquePtrFactory_Create_BeamAuthResult_GameAccountUserCredentialsAuthenticationFlow(void* self, void* value);

void* bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_22(void* self, void* input, void* settings, void* extra)
{
    void* value = bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_22(input, input, settings, extra, 0);
    bnet_impl_UniquePtrFactory_Create_BeamAuthResult_GameAccountUserCredentialsAuthenticationFlow(self, value);
    return self;
}

// @f4 0x14266a710
namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_SessionAuthResult_19 {
// The SDK's allocation hook; the creator's extra arguments are handed on to it.  src: reasoned name
extern void* (*bnet_impl_Memory_s_allocator_address)(size_t size, void* first, void* second, void* third, int flags);

// The argument passed on to the new object.  src: reasoned name
struct Source {
    char unknown000[1];
};

// The object being created.  src: reasoned name
struct Created {
    char unknown000[0xe88];
};

// Constructs the object in the given memory.  src: reasoned name
Created* bnet_CallbackBind_ctor_SessionAuthResult_GameAccountUserCredentialsAuthenticationFlow(void* memory, Source* source);

// An owning pointer to the created object.  src: reasoned name
struct OwnedPtr {
    char unknown000[8];
};

// Takes ownership of the created object.  src: reasoned name
OwnedPtr* bnet_impl_UniquePtrFactory_Create_SessionAuthResult_GameAccountUserCredentialsAuthenticationFlow(OwnedPtr* owner, Created* created);

// Allocates and constructs the object, then hands it to an owning pointer.
OwnedPtr* bnet_CallbackFactory_Create_CallbackBind_Callback_SessionAuthResult_19(OwnedPtr* result, Source* source, void* second, void* third)
{
    void* memory = bnet_impl_Memory_s_allocator_address(sizeof(Created), source, second, third, 0);
    Created* created = memory ? bnet_CallbackBind_ctor_SessionAuthResult_GameAccountUserCredentialsAuthenticationFlow(memory, source) : nullptr;
    bnet_impl_UniquePtrFactory_Create_SessionAuthResult_GameAccountUserCredentialsAuthenticationFlow(result, created);
    return result;
}
}   // namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_SessionAuthResult_19

// @f4 0x14266a770
namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_SessionAuthResult_20 {
// src: PDB 1.10.155

extern "C" void* (*bnet_impl_Memory_s_allocator_address)(size_t);

struct BaseCb;
void bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(BaseCb* self, const BaseCb* other);

struct __declspec(novtable) BaseCb {
    virtual ~BaseCb();
    uint8_t unk08[0xe68];
    __forceinline BaseCb(const BaseCb& o) {
        bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(this, &o);
    }
};

namespace bnet {
class SessionAuthResult;
class HttpResponseInfo;
class GameAccountUserCredentialsAuthenticationFlow;
template <class A, class B> class Callback {};
template <class Cb, class Flow>
class CallbackBind : public BaseCb {
public:
    uint64_t f0;
    uint64_t f1;
    uint64_t f2;
    __forceinline CallbackBind(const CallbackBind& o)
        : BaseCb(o), f0(o.f0), f1(o.f1), f2(o.f2) {}
    virtual ~CallbackBind();
};
}
typedef bnet::CallbackBind<bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>, bnet::GameAccountUserCredentialsAuthenticationFlow> BindT;

struct SharedPtr;
void bnet_impl_UniquePtrFactory_Create_SessionAuthResult_GameAccountUserCredentialsAuthenticationFlow(SharedPtr* self, BindT* ptr);

struct SharedPtr {
    void* p;
    SharedPtr(BindT* ptr) { bnet_impl_UniquePtrFactory_Create_SessionAuthResult_GameAccountUserCredentialsAuthenticationFlow(this, ptr); }
    ~SharedPtr();
};

SharedPtr Create(const BindT& src)
{
    void* mem = bnet_impl_Memory_s_allocator_address(sizeof(BindT));
    return SharedPtr(new (mem) BindT(src));
}
}   // namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_SessionAuthResult_20

// @f4 0x14266ba60
namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_bnet_std_11 {
extern void* (*bnet_impl_Memory_s_allocator_address)(size_t size);

namespace bnet_std
{
    struct void_t
    {
    };
}

namespace bnet
{
    class HttpResponseInfo;
    class GameAccountExternalAuthenticationFlow;

    template <class R, class A>
    class Callback
    {
    public:
        static void* operator new(size_t size) { return bnet_impl_Memory_s_allocator_address(size); }
        static void operator delete(void* ptr);

        Callback(const Callback& other) :
            unk08(other.unk08),
            unk10(other.unk10),
            unk18(0),
            unk20(-1),
            unk30(0)
        {
            buffer38[0] = 0;
            unk240 = 0;
            buffer248[0] = 0;
        }
        virtual ~Callback();
        virtual R Invoke(const A& arg) = 0;

        uint64_t unk08;
        uint8_t unk10;
        uint64_t unk18;
        int64_t unk20;
        uint64_t unk28;
        uint64_t unk30;
        char buffer38[0x208];
        uint64_t unk240;
        char buffer248[0x200];
    };

    template <class Base, class T>
    class CallbackBind : public Base
    {
    public:
        virtual bnet_std::void_t Invoke(const HttpResponseInfo& arg);

        T* object;
        uint64_t method;
        uint64_t methodAdjust;
    };

    typedef Callback<bnet_std::void_t, HttpResponseInfo> HttpResponseCallback;
    typedef CallbackBind<HttpResponseCallback, GameAccountExternalAuthenticationFlow> ChunkedUploadCallback;
}

// Owning handle: the callback plus the function that destroys and frees it.
struct CallbackHandle
{
    ~CallbackHandle();

    bnet::HttpResponseCallback* callback;
    void (*release)(bnet::HttpResponseCallback* callback);
};

CallbackHandle bnet_impl_UniquePtrFactory_Create_bnet_std_GameAccountExternalAuthenticationFlow(bnet::HttpResponseCallback* callback);

// Copies a bound GameAccountExternalAuthenticationFlow response callback to the heap and wraps it in an owning handle.
CallbackHandle bnet_CallbackFactory_Create_CallbackBind_Callback_bnet_std_11(const bnet::ChunkedUploadCallback& callback)
{
    return bnet_impl_UniquePtrFactory_Create_bnet_std_GameAccountExternalAuthenticationFlow(new bnet::ChunkedUploadCallback(callback));
}
}   // namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_bnet_std_11

// @f4 0x14266bb20
struct HttpResponseCallback;
struct CallbackHandle;
struct CallbackStorage;
struct CallbackContext;

HttpResponseCallback* bnet_impl_Memory_New_CallbackBind_Callback_bnet_std_12(const HttpResponseCallback* callback,
                                    const HttpResponseCallback* source,
                                    CallbackStorage* storage, CallbackContext* context,
                                    uint32_t flags);
CallbackHandle* bnet_impl_UniquePtrFactory_Create_bnet_std_GameAccountExternalAuthenticationFlow(CallbackHandle* handle, HttpResponseCallback* callback);

CallbackHandle* bnet_CallbackFactory_Create_CallbackBind_Callback_bnet_std_12(CallbackHandle* handle, const HttpResponseCallback* source,
                              CallbackStorage* storage, CallbackContext* context)
{
    HttpResponseCallback* callback = bnet_impl_Memory_New_CallbackBind_Callback_bnet_std_12(source, source, storage, context, 0);
    bnet_impl_UniquePtrFactory_Create_bnet_std_GameAccountExternalAuthenticationFlow(handle, callback);
    return handle;
}

// @f4 0x14266bb80
// src: Reasoned allocator interface forwarding the caller's allocation context.
extern void* (*bnet_impl_Memory_s_allocator_address)(size_t size, const void* source, void* allocationContext, void* allocationTag, unsigned flags);
extern void* bnet_CallbackBind_ctor_GameAccountExternalAuthenticationFlow(void* storage, const void* source);
extern void bnet_impl_UniquePtrFactory_Create_SessionAuthResult_GameAccountExternalAuthenticationFlow(void* destination, void* value);

// src: Reasoned allocation and initialization of a wrapper.
void* bnet_CallbackFactory_Create_CallbackBind_Callback_SessionAuthResult_21(void* destination, const void* source, void* allocationContext, void* allocationTag)
{
    void* value = 0;
    void* storage = bnet_impl_Memory_s_allocator_address(0xE88, source, allocationContext, allocationTag, 0);
    if (storage)
        value = bnet_CallbackBind_ctor_GameAccountExternalAuthenticationFlow(storage, source);
    bnet_impl_UniquePtrFactory_Create_SessionAuthResult_GameAccountExternalAuthenticationFlow(destination, value);
    return destination;
}

// @f4 0x14266bbe0
namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_SessionAuthResult_22 {
extern "C" {
    extern void* (*const bnet_impl_Memory_s_allocator_address)(size_t);
    void bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(void* self, void const* src) throw(...);
    char bnet_CallbackBind_vftable_SessionAuthResult_GameAccountExternalAuthenticationFlow[];
}

class HookedObject {};
namespace std {
template <class T, class D> class unique_ptr {
    T* m_p; D m_d;
public:
    unique_ptr() : m_p(0), m_d(0) {}
    unique_ptr(unique_ptr const& o) : m_p(o.m_p), m_d(o.m_d) {}
    ~unique_ptr() { if (m_p) m_d(m_p); }
    unique_ptr& operator=(unique_ptr const& o) { m_p=o.m_p; m_d=o.m_d; return *this; }
};
}
typedef std::unique_ptr<HookedObject, void(__cdecl*)(HookedObject*)> UniqueObjPtr;
UniqueObjPtr MakeHookedObjectUniquePtr(HookedObject* p) throw(...);

namespace bnet {
struct CB {
    char m_pad[0xe70];
    void* f_e70; void* f_e78; void* f_e80;
    CB(CB const& src) throw(...)
    {
        bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(this, &src);
        *(void**)this = bnet_CallbackBind_vftable_SessionAuthResult_GameAccountExternalAuthenticationFlow;
        f_e70 = src.f_e70; f_e78 = src.f_e78; f_e80 = src.f_e80;
    }
};
}

UniqueObjPtr bnet_CallbackFactory_Create_CallbackBind_Callback_SessionAuthResult_22(bnet::CB const& src)
{
    bnet::CB* obj = new (bnet_impl_Memory_s_allocator_address(0xe88)) bnet::CB(src);
    return MakeHookedObjectUniquePtr((HookedObject*)obj);
}
}   // namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_SessionAuthResult_22

// @f4 0x14266cfe0
namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_SessionAuthResult_23 {
// The SDK's allocation hook; the creator's extra arguments are handed on to it.  src: reasoned name
extern void* (*bnet_impl_Memory_s_allocator)(size_t size, void* first, void* second, void* third, int flags);

// The argument passed on to the new object.  src: reasoned name
struct Source {
    char unknown000[1];
};

// The object being created.  src: reasoned name
struct Created {
    char unknown000[0xe88];
};

// Constructs the object in the given memory.  src: reasoned name
Created* bnet_CallbackBind_ctor_GameAccountExternalLinkFlow(void* memory, Source* source);

// An owning pointer to the created object.  src: reasoned name
struct OwnedPtr {
    char unknown000[8];
};

// Takes ownership of the created object.  src: reasoned name
OwnedPtr* bnet_impl_UniquePtrFactory_Create_GameAccountExternalLinkFlow(OwnedPtr* owner, Created* created);

// Allocates and constructs the object, then hands it to an owning pointer.
OwnedPtr* bnet_CallbackFactory_Create_CallbackBind_Callback_SessionAuthResult_23(OwnedPtr* result, Source* source, void* second, void* third)
{
    void* memory = bnet_impl_Memory_s_allocator(sizeof(Created), source, second, third, 0);
    Created* created = memory ? bnet_CallbackBind_ctor_GameAccountExternalLinkFlow(memory, source) : nullptr;
    bnet_impl_UniquePtrFactory_Create_GameAccountExternalLinkFlow(result, created);
    return result;
}
}   // namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_SessionAuthResult_23

// @f4 0x14266d040
namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_SessionAuthResult_24 {
// src: PDB 1.10.155

extern "C" void* (*bnet_impl_Memory_s_allocator_address)(size_t);

struct BaseCb;
void bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(BaseCb* self, const BaseCb* other);

struct __declspec(novtable) BaseCb {
    virtual ~BaseCb();
    uint8_t unk08[0xe68];
    __forceinline BaseCb(const BaseCb& o) {
        bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(this, &o);
    }
};

namespace bnet {
class SessionAuthResult;
class HttpResponseInfo;
class GameAccountExternalLinkFlow;
template <class A, class B> class Callback {};
template <class Cb, class Flow>
class CallbackBind : public BaseCb {
public:
    uint64_t f0;
    uint64_t f1;
    uint64_t f2;
    __forceinline CallbackBind(const CallbackBind& o)
        : BaseCb(o), f0(o.f0), f1(o.f1), f2(o.f2) {}
    virtual ~CallbackBind();
};
}
typedef bnet::CallbackBind<bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>, bnet::GameAccountExternalLinkFlow> BindT;

struct SharedPtr;
void bnet_impl_UniquePtrFactory_Create_GameAccountExternalLinkFlow(SharedPtr* self, BindT* ptr);

struct SharedPtr {
    void* p;
    SharedPtr(BindT* ptr) { bnet_impl_UniquePtrFactory_Create_GameAccountExternalLinkFlow(this, ptr); }
    ~SharedPtr();
};

SharedPtr Create(const BindT& src)
{
    void* mem = bnet_impl_Memory_s_allocator_address(sizeof(BindT));
    return SharedPtr(new (mem) BindT(src));
}
}   // namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_SessionAuthResult_24

// @f4 0x14266dad0
namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_SessionAuthResult_25 {
// A bnet callback wrapper (a Callback with its handler), as far as used here.
struct CallbackWrapper
{
	void* m_vtable;
};

typedef void* (*AllocateHook)(unsigned long long a_size);
extern AllocateHook bnet_impl_Memory_s_allocator_address;

typedef std::unique_ptr<CallbackWrapper, void (*)(CallbackWrapper*)> CallbackPtr;

CallbackWrapper* bnet_CallbackBind_ctor_GameAccountGameCodeAuthenticationFlow(void* a_memory, const CallbackWrapper& a_other);
CallbackPtr bnet_impl_UniquePtrFactory_Create_SessionAuthResult_GameAccountGameCodeAuthenticationFlow(CallbackWrapper* a_wrapper);

// Copies the callback wrapper into a block from the allocation hook and hands it back owned by a unique_ptr
// whose deleter destroys it and frees the block.
CallbackPtr bnet_CallbackFactory_Create_CallbackBind_Callback_SessionAuthResult_25(const CallbackWrapper& a_other)
{
	void* memory = bnet_impl_Memory_s_allocator_address(0xe88);
	return bnet_impl_UniquePtrFactory_Create_SessionAuthResult_GameAccountGameCodeAuthenticationFlow(memory ? bnet_CallbackBind_ctor_GameAccountGameCodeAuthenticationFlow(memory, a_other) : 0);
}
}   // namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_SessionAuthResult_25

// @f4 0x14266db30
namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_SessionAuthResult_26 {
// src: PDB 1.10.155

extern "C" void* (*bnet_impl_Memory_s_allocator_address)(size_t);

struct BaseCb;
void bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(BaseCb* self, const BaseCb* other);

struct __declspec(novtable) BaseCb {
    virtual ~BaseCb();
    uint8_t unk08[0xe68];
    __forceinline BaseCb(const BaseCb& o) {
        bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(this, &o);
    }
};

namespace bnet {
class SessionAuthResult;
class HttpResponseInfo;
class GameAccountGameCodeAuthenticationFlow;
template <class A, class B> class Callback {};
template <class Cb, class Flow>
class CallbackBind : public BaseCb {
public:
    uint64_t f0;
    uint64_t f1;
    uint64_t f2;
    __forceinline CallbackBind(const CallbackBind& o)
        : BaseCb(o), f0(o.f0), f1(o.f1), f2(o.f2) {}
    virtual ~CallbackBind();
};
}
typedef bnet::CallbackBind<bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>, bnet::GameAccountGameCodeAuthenticationFlow> BindT;

struct SharedPtr;
void bnet_impl_UniquePtrFactory_Create_SessionAuthResult_GameAccountGameCodeAuthenticationFlow(SharedPtr* self, BindT* ptr);

struct SharedPtr {
    void* p;
    SharedPtr(BindT* ptr) { bnet_impl_UniquePtrFactory_Create_SessionAuthResult_GameAccountGameCodeAuthenticationFlow(this, ptr); }
    ~SharedPtr();
};

SharedPtr Create(const BindT& src)
{
    void* mem = bnet_impl_Memory_s_allocator_address(sizeof(BindT));
    return SharedPtr(new (mem) BindT(src));
}
}   // namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_SessionAuthResult_26

// @f4 0x14266e560
namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_SessionAuthResult_27 {
// The SDK's allocation hook; the creator's extra arguments are handed on to it.  src: reasoned name
extern void* (*bnet_impl_Memory_s_allocator_address)(size_t size, void* first, void* second, void* third, int flags);

// The argument passed on to the new object.  src: reasoned name
struct Source {
    char unknown000[1];
};

// The object being created.  src: reasoned name
struct Created {
    char unknown000[0xe88];
};

// Constructs the object in the given memory.  src: reasoned name
Created* bnet_CallbackBind_ctor_SessionResumeFlow(void* memory, Source* source);

// An owning pointer to the created object.  src: reasoned name
struct OwnedPtr {
    char unknown000[8];
};

// Takes ownership of the created object.  src: reasoned name
OwnedPtr* bnet_impl_UniquePtrFactory_Create_SessionResumeFlow(OwnedPtr* owner, Created* created);

// Allocates and constructs the object, then hands it to an owning pointer.
OwnedPtr* bnet_CallbackFactory_Create_CallbackBind_Callback_SessionAuthResult_27(OwnedPtr* result, Source* source, void* second, void* third)
{
    void* memory = bnet_impl_Memory_s_allocator_address(sizeof(Created), source, second, third, 0);
    Created* created = memory ? bnet_CallbackBind_ctor_SessionResumeFlow(memory, source) : nullptr;
    bnet_impl_UniquePtrFactory_Create_SessionResumeFlow(result, created);
    return result;
}
}   // namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_SessionAuthResult_27

// @f4 0x14266e5c0
namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_SessionAuthResult_28 {
// src: PDB 1.10.155

extern "C" void* (*bnet_impl_Memory_s_allocator_address)(size_t);

struct BaseCb;
void bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(BaseCb* self, const BaseCb* other);

struct __declspec(novtable) BaseCb {
    virtual ~BaseCb();
    uint8_t unk08[0xe68];
    __forceinline BaseCb(const BaseCb& o) {
        bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_ctor(this, &o);
    }
};

namespace bnet {
class SessionAuthResult;
class HttpResponseInfo;
class SessionResumeFlow;
template <class A, class B> class Callback {};
template <class Cb, class Flow>
class CallbackBind : public BaseCb {
public:
    uint64_t f0;
    uint64_t f1;
    uint64_t f2;
    __forceinline CallbackBind(const CallbackBind& o)
        : BaseCb(o), f0(o.f0), f1(o.f1), f2(o.f2) {}
    virtual ~CallbackBind();
};
}
typedef bnet::CallbackBind<bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>, bnet::SessionResumeFlow> BindT;

struct SharedPtr;
void bnet_impl_UniquePtrFactory_Create_SessionResumeFlow(SharedPtr* self, BindT* ptr);

struct SharedPtr {
    void* p;
    SharedPtr(BindT* ptr) { bnet_impl_UniquePtrFactory_Create_SessionResumeFlow(this, ptr); }
    ~SharedPtr();
};

SharedPtr Create(const BindT& src)
{
    void* mem = bnet_impl_Memory_s_allocator_address(sizeof(BindT));
    return SharedPtr(new (mem) BindT(src));
}
}   // namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_SessionAuthResult_28

// @f4 0x14266efe0
namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_bnet_std_13 {
// The base and bound vtables of the callback, and the engine callback allocator.
// src: RTTI, and the allocator is shared by every bnet callback clone
extern "C" char bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable[];
extern "C" char bnet_CallbackBind_vftable_NewGameSessionFlow[];
extern "C" void* (*bnet_impl_Memory_s_allocator_address)(size_t size);

// The stack scratch the callback factory keeps while it builds the clone.
// src: reasoned name
struct CallbackAllocState {
    volatile int32_t state;   // 0x00
    uint8_t pad04[12];        // 0x04
};

// The base half of the callback object: its vtable, the handler it copies from
// the source and the fields a fresh clone clears.  src: RTTI (bnet::Callback)
struct CallbackBase {
    void* vptr;                        // 0x000
    void* field008;                    // 0x008
    bool field010;                     // 0x010
    uint8_t pad011[7];                 // 0x011
    void* field018;                    // 0x018
    uint64_t field020;                 // 0x020
    uint8_t pad028[8];                 // 0x028
    void* field030;                    // 0x030
    bool field038;                     // 0x038
    uint8_t pad039[0x240 - 0x039];     // 0x039
    void* field240;                    // 0x240
    bool field248;                     // 0x248
    uint8_t pad249[0x448 - 0x249];     // 0x249

    CallbackBase(const CallbackBase& source)
        : vptr(bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable)
        , field008(source.field008)
        , field010(source.field010)
        , field018(0)
        , field020(0xFFFFFFFFFFFFFFFFull)
        , field030(0)
        , field038(0)
        , field240(0)
        , field248(0)
    {
    }
};

// The bound callback: the base half plus the three pointers that bind it to the
// flow object.  src: RTTI (bnet::CallbackBind)
struct CallbackBind : CallbackBase {
    void* field448;   // 0x448
    void* field450;   // 0x450
    void* field458;   // 0x458

    CallbackBind(const CallbackBind& source)
        : CallbackBase(source)
    {
        vptr = bnet_CallbackBind_vftable_NewGameSessionFlow;
        field448 = source.field448;
        field450 = source.field450;
        field458 = source.field458;
    }

    // The clone is taken from the engine's callback allocator.  src: reasoned name
    static void* operator new(size_t size) { return bnet_impl_Memory_s_allocator_address(size); }
};

// Installs a callback object into the holder.  src: reasoned name
extern "C" void* bnet_impl_UniquePtrFactory_Create_NewGameSessionFlow(void* holder, void* object);

// Clones the source callback and installs the clone in the holder.
// src: reasoned name
void* bnet_CallbackFactory_Create_CallbackBind_Callback_bnet_std_13(void* self, const CallbackBind* source)
{
    CallbackAllocState state;
    state.state = 0;

    CallbackBind* copy = new CallbackBind(*source);

    bnet_impl_UniquePtrFactory_Create_NewGameSessionFlow(self, copy);
    return self;
}
}   // namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_bnet_std_13

// @f4 0x14266f0a0
void* bnet_impl_Memory_New_CallbackBind_Callback_bnet_std_14(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void bnet_impl_UniquePtrFactory_Create_NewGameSessionFlow(void* self, void* value);

void* bnet_CallbackFactory_Create_CallbackBind_Callback_bnet_std_14(void* self, void* input, void* settings, void* extra)
{
    void* value = bnet_impl_Memory_New_CallbackBind_Callback_bnet_std_14(input, input, settings, extra, 0);
    bnet_impl_UniquePtrFactory_Create_NewGameSessionFlow(self, value);
    return self;
}

// @f4 0x142686b00
namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_bnet_std_15 {
extern void* (*bnet_impl_Memory_s_allocator)(size_t size);

namespace bnet_std
{
    struct void_t
    {
    };
}

namespace bnet
{
    class HttpResponseInfo;
    class UgcMtxPurchaseFlow;

    template <class R, class A>
    class Callback
    {
    public:
        static void* operator new(size_t size) { return bnet_impl_Memory_s_allocator(size); }
        static void operator delete(void* ptr);

        Callback(const Callback& other) :
            unk08(other.unk08),
            unk10(other.unk10),
            unk18(0),
            unk20(-1),
            unk30(0)
        {
            buffer38[0] = 0;
            unk240 = 0;
            buffer248[0] = 0;
        }
        virtual ~Callback();
        virtual R Invoke(const A& arg) = 0;

        uint64_t unk08;
        uint8_t unk10;
        uint64_t unk18;
        int64_t unk20;
        uint64_t unk28;
        uint64_t unk30;
        char buffer38[0x208];
        uint64_t unk240;
        char buffer248[0x200];
    };

    template <class Base, class T>
    class CallbackBind : public Base
    {
    public:
        virtual bnet_std::void_t Invoke(const HttpResponseInfo& arg);

        T* object;
        uint64_t method;
        uint64_t methodAdjust;
    };

    typedef Callback<bnet_std::void_t, HttpResponseInfo> HttpResponseCallback;
    typedef CallbackBind<HttpResponseCallback, UgcMtxPurchaseFlow> ChunkedUploadCallback;
}

// Owning handle: the callback plus the function that destroys and frees it.
struct CallbackHandle
{
    ~CallbackHandle();

    bnet::HttpResponseCallback* callback;
    void (*release)(bnet::HttpResponseCallback* callback);
};

CallbackHandle bnet_impl_UniquePtrFactory_Create_bnet_std_UgcMtxPurchaseFlow(bnet::HttpResponseCallback* callback);

// Copies a bound UgcMtxPurchaseFlow response callback to the heap and wraps it in an owning handle.
CallbackHandle bnet_CallbackFactory_Create_CallbackBind_Callback_bnet_std_15(const bnet::ChunkedUploadCallback& callback)
{
    return bnet_impl_UniquePtrFactory_Create_bnet_std_UgcMtxPurchaseFlow(new bnet::ChunkedUploadCallback(callback));
}
}   // namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_bnet_std_15

// @f4 0x142686bc0
void* bnet_impl_Memory_New_CallbackBind_Callback_bnet_std_16(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void bnet_impl_UniquePtrFactory_Create_bnet_std_UgcMtxPurchaseFlow(void* self, void* value);

void* bnet_CallbackFactory_Create_CallbackBind_Callback_bnet_std_16(void* self, void* input, void* settings, void* extra)
{
    void* value = bnet_impl_Memory_New_CallbackBind_Callback_bnet_std_16(input, input, settings, extra, 0);
    bnet_impl_UniquePtrFactory_Create_bnet_std_UgcMtxPurchaseFlow(self, value);
    return self;
}

// @f4 0x142686c20
void* bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_23(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void bnet_impl_UniquePtrFactory_Create_PurchaseResult_UgcMtxPurchaseFlow(void* self, void* value);

void* bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_23(void* self, void* input, void* settings, void* extra)
{
    void* value = bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_23(input, input, settings, extra, 0);
    bnet_impl_UniquePtrFactory_Create_PurchaseResult_UgcMtxPurchaseFlow(self, value);
    return self;
}

// @f4 0x142686c50
void* bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_24(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void bnet_impl_UniquePtrFactory_Create_PurchaseResult_UgcMtxPurchaseFlow(void* self, void* value);

void* bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_24(void* self, void* input, void* settings, void* extra)
{
    void* value = bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_24(input, input, settings, extra, 0);
    bnet_impl_UniquePtrFactory_Create_PurchaseResult_UgcMtxPurchaseFlow(self, value);
    return self;
}

// @f4 0x1426ba590
namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_25 {
extern "C" void* (*bnet_impl_Memory_s_allocator)(size_t);
extern "C" void bnet_impl_UniquePtrFactory_Create_FileChunk_LegalDocument(void* dst, void* ptr);

namespace bnet {

class FileChunk;
class HttpResponseInfo;
class LegalDocument;

template <class T>
class UniquePtr {
public:
    T* ptr;
    UniquePtr(T* p);
    ~UniquePtr();
};

struct SubStruct {
    uint64_t unk00;
    uint8_t unk08;
    uint8_t pad[0x1ff];

    SubStruct() : unk00(0), unk08(0) {}
};

struct TimerStruct {
    uint64_t unk18;  // +0x18
    uint64_t unk20;  // +0x20
    uint64_t unk28;  // +0x28
    int64_t unk30;   // +0x30
    uint64_t pad38;

    TimerStruct() : unk18(0), unk20(0), unk28(0), unk30(-1) {}
};

template <class R, class Arg>
class Callback {
public:
    virtual ~Callback() {}

    uint64_t unk08;  // +0x08
    uint8_t unk10;   // +0x10
    uint8_t pad11[7];
    TimerStruct timer; // +0x18
    SubStruct sub1;  // +0x40
    uint64_t pad248;
    SubStruct sub2;  // +0x250

    Callback(const Callback& other)
        : unk08(other.unk08),
          unk10(other.unk10) {}
};

template <class Base, class T>
class CallbackBind : public Base {
public:
    uint64_t unk458; // +0x458
    uint64_t unk460; // +0x460

    CallbackBind(const CallbackBind& other)
        : Base(other), unk458(other.unk458), unk460(other.unk460) {}

    void* operator new(size_t sz) {
        return bnet_impl_Memory_s_allocator(sz);
    }
    void operator delete(void*) {}
};

} // namespace bnet

typedef bnet::Callback<bnet::UniquePtr<bnet::FileChunk>, bnet::HttpResponseInfo> CallbackType;
typedef bnet::CallbackBind<CallbackType, bnet::LegalDocument> CallbackBindType;

template <>
bnet::UniquePtr<CallbackType>::UniquePtr(CallbackType* p) {
    bnet_impl_UniquePtrFactory_Create_FileChunk_LegalDocument(this, p);
}

// src: placeholder (unknown symbol)
bnet::UniquePtr<CallbackType> bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_25(const CallbackBindType* src) {
    return bnet::UniquePtr<CallbackType>(new CallbackBindType(*src));
}
}   // namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_25

// @f4 0x1426ba650
void* bnet_impl_Memory_New_FileChunk_LegalDocument(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void bnet_impl_UniquePtrFactory_Create_FileChunk_LegalDocument(void* self, void* value);

void* bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_26(void* self, void* input, void* settings, void* extra)
{
    void* value = bnet_impl_Memory_New_FileChunk_LegalDocument(input, input, settings, extra, 0);
    bnet_impl_UniquePtrFactory_Create_FileChunk_LegalDocument(self, value);
    return self;
}

// @f4 0x1426bca20
void* bnet_impl_Memory_New_40_AuthenticationFlow(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void bnet_impl_UniquePtrFactory_Create_40_AuthenticationFlow(void* self, void* value);

void* bnet_CallbackFactory_Create_CallbackBind_Callback_FixedString(void* self, void* input, void* settings, void* extra)
{
    void* value = bnet_impl_Memory_New_40_AuthenticationFlow(input, input, settings, extra, 0);
    bnet_impl_UniquePtrFactory_Create_40_AuthenticationFlow(self, value);
    return self;
}

// @f4 0x1426bca50
namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_FixedString_2 {
// src: PDB 1.10.155

extern "C" void* (*bnet_impl_Memory_s_allocator)(size_t);

struct BaseCb;
void bnet_Callback_ctor_FixedString_40(BaseCb* self, const BaseCb* other);

struct __declspec(novtable) BaseCb {
    virtual ~BaseCb();
    uint8_t unk08[0x488];
    __forceinline BaseCb(const BaseCb& o) {
        bnet_Callback_ctor_FixedString_40(this, &o);
    }
};

namespace bnet {
namespace _impl {
template <class T> class StdAllocator {};
template <int N, int A, int B, class Alloc> class FixedString {};
}
class HttpResponseInfo;
class AuthenticationFlow;
template <class A, class B> class Callback {};
template <class Cb, class Flow>
class CallbackBind : public BaseCb {
public:
    uint64_t f0;
    uint64_t f1;
    uint64_t f2;
    __forceinline CallbackBind(const CallbackBind& o)
        : BaseCb(o), f0(o.f0), f1(o.f1), f2(o.f2) {}
    virtual ~CallbackBind();
};
}
typedef bnet::CallbackBind<bnet::Callback<bnet::_impl::FixedString<40, 1, 1, bnet::_impl::StdAllocator<char> >, bnet::HttpResponseInfo>, bnet::AuthenticationFlow> BindT;

struct SharedPtr;
void bnet_impl_UniquePtrFactory_Create_40_AuthenticationFlow(SharedPtr* self, BindT* ptr);

struct SharedPtr {
    void* p;
    SharedPtr(BindT* ptr) { bnet_impl_UniquePtrFactory_Create_40_AuthenticationFlow(this, ptr); }
    ~SharedPtr();
};

SharedPtr Create(const BindT& src)
{
    void* mem = bnet_impl_Memory_s_allocator(sizeof(BindT));
    return SharedPtr(new (mem) BindT(src));
}
}   // namespace ns_bnet_CallbackFactory_Create_CallbackBind_Callback_FixedString_2

// @f4 0x1426bcb30
void* bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_25(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void bnet_impl_UniquePtrFactory_Create_LegalDocument_AuthenticationFlow(void* self, void* value);

void* bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_27(void* self, void* input, void* settings, void* extra)
{
    void* value = bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_25(input, input, settings, extra, 0);
    bnet_impl_UniquePtrFactory_Create_LegalDocument_AuthenticationFlow(self, value);
    return self;
}

// @f4 0x1426bcb60
void* bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_26(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void bnet_impl_UniquePtrFactory_Create_LegalDocument_AuthenticationFlow(void* self, void* value);

void* bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_28(void* self, void* input, void* settings, void* extra)
{
    void* value = bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_26(input, input, settings, extra, 0);
    bnet_impl_UniquePtrFactory_Create_LegalDocument_AuthenticationFlow(self, value);
    return self;
}

// @f4 0x1426bcbc0
void* bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_27(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void bnet_impl_UniquePtrFactory_Create_CdpAuthenticationResult(void* self, void* value);

void* bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_29(void* self, void* input, void* settings, void* extra)
{
    void* value = bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_27(input, input, settings, extra, 0);
    bnet_impl_UniquePtrFactory_Create_CdpAuthenticationResult(self, value);
    return self;
}

// @f4 0x1426bcbf0
void* bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_28(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void bnet_impl_UniquePtrFactory_Create_CdpAuthenticationResult(void* self, void* value);

void* bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_30(void* self, void* input, void* settings, void* extra)
{
    void* value = bnet_impl_Memory_New_CallbackBind_Callback_UniquePtr_28(input, input, settings, extra, 0);
    bnet_impl_UniquePtrFactory_Create_CdpAuthenticationResult(self, value);
    return self;
}

// @f4 0x1426bcc50
namespace ns_bnet_CallbackFactory_Create_CallbackWrapper_Callback_bnet_std_23 {
extern "C" {
    extern const void* const bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable[];
    extern const void* const bnet_CallbackWrapper_vftable_lambda_bfa368bf[];
    extern void* (__fastcall *bnet_impl_Memory_s_allocator)(size_t, const void*, void*, void*, uint32_t);
    void bnet_impl_UniquePtrFactory_Create_lambda_bfa368bf(void* self, void* cb);
}

struct HttpResp {
    size_t status;
    uint64_t state;
    RespText<0x208> textBuf;
    RespText<0x208> headerBuf;

    void Reset()
    {
        status = (size_t)-1;
        textBuf.Clear();
        headerBuf.Clear();
    }
};

struct CallbackBase {
    const void* vtbl;
    uint64_t context;
    uint8_t enabled;
    uint8_t pad11[0x7];
    uint64_t m20;
    HttpResp resp;

    CallbackBase(const CallbackBase& o)
        : vtbl(bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable), context(o.context), enabled(o.enabled), m20(0)
    {
        resp.Reset();
    }
};

struct DerivedCB : CallbackBase {
    DerivedCB(const CallbackBase& o)
        : CallbackBase(o)
    {
        vtbl = bnet_CallbackWrapper_vftable_lambda_bfa368bf;
    }

    void* operator new(size_t sz, const void* a2, void* a3, void* a4, uint32_t z)
    {
        return bnet_impl_Memory_s_allocator(sz, a2, a3, a4, z);
    }

    void operator delete(void*, const void*, void*, void*, uint32_t) {}
};

struct CallbackHandle {
    void* cb;

    // src: reasoned name
    CallbackHandle(const CallbackBase* src, void* a3, void* a4);
};

// Allocates and copy-constructs a bnet EmptyTerminationCB wrapper, then registers it.
CallbackHandle::CallbackHandle(const CallbackBase* src, void* a3, void* a4)
{
    bnet_impl_UniquePtrFactory_Create_lambda_bfa368bf(this, new (src, a3, a4, 0) DerivedCB(*src));
}
}   // namespace ns_bnet_CallbackFactory_Create_CallbackWrapper_Callback_bnet_std_23

// @f4 0x1426bccf0
namespace ns_bnet_CallbackFactory_Create_CallbackWrapper_Callback_bnet_std_24 {
extern "C" {
    extern const void* const bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable[];
    extern const void* const bnet_CallbackWrapper_vftable_lambda_bfa368bf[];
    extern void* (__fastcall *bnet_impl_Memory_s_allocator)(size_t, const void*, void*, void*, uint32_t);
    void bnet_impl_UniquePtrFactory_Create_lambda_bfa368bf(void* self, void* cb);
}

struct HdrBuf {
    size_t len;
    char text[0x208];

    HdrBuf() : len(0) {
        text[0] = '\0';
    }
};

struct CallbackBase {
    const void* vtbl;
    uint64_t context;
    uint8_t enabled;
    uint8_t pad11[7];
    uint64_t m18;
    struct Resp {
        size_t status;
        uint64_t state;
        RespText<0x208> textBuf;

        void Reset() {
            status = (size_t)-1;
            textBuf.Clear();
        }
    } resp;

    CallbackBase(const CallbackBase& o)
        : vtbl(bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_vftable), context(o.context), enabled(o.enabled), m18(o.m18)
    {
        resp.Reset();
    }
};

struct DerivedCB : CallbackBase {
    HdrBuf headerBuf;

    DerivedCB(const CallbackBase& o)
        : CallbackBase(o)
    {
        vtbl = bnet_CallbackWrapper_vftable_lambda_bfa368bf;
    }
};

struct CallbackHandle {
    void* cb;

    // src: reasoned name
    CallbackHandle(const CallbackBase* src, void* a3, void* a4);
};

// Allocates and constructs a callback wrapper object, then registers it.
CallbackHandle::CallbackHandle(const CallbackBase* src, void* a3, void* a4) {
    void* mem = bnet_impl_Memory_s_allocator(sizeof(DerivedCB), src, a3, a4, 0);
    DerivedCB* p = mem ? new (mem) DerivedCB(*src) : 0;
    bnet_impl_UniquePtrFactory_Create_lambda_bfa368bf(this, p);
}
}   // namespace ns_bnet_CallbackFactory_Create_CallbackWrapper_Callback_bnet_std_24
