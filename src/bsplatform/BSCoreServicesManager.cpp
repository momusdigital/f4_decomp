// Functions of bsplatform/BSCoreServicesManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <cstdint>
#include <utility>
#include "MemoryManager.h"
#include <xmemory>
#include <stdint.h>
#include <memory>
#include <new>
#include "Setting.h"
#include <stdlib.h>
#include "shared/CallbackBase.h"
#include "shared/CallbackMove.h"
#include "shared/DeleterPtrStub.h"

// @f4 0x1425dc180  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:41
namespace ns_bnet_CallbackBind_ctor_CMS {
extern "C" extern const void* bnet_CallbackBind_vftable_CMS[];

struct Obj {
    const void** vptr;
    uint64_t unk08[0x8a];
    uint64_t unk458;
    uint64_t unk460;
};

extern "C" void bnet_Callback_ctor_CMS(Obj* self, Obj* other);

Obj* bnet_CallbackBind_ctor_CMS(Obj* self, Obj* other) {
    bnet_Callback_ctor_CMS(self, other);
    self->vptr = bnet_CallbackBind_vftable_CMS;
    self->unk458 = other->unk458;
    self->unk460 = other->unk460;
    return self;
}
}   // namespace ns_bnet_CallbackBind_ctor_CMS

// @f4 0x1425dc2c0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:41
namespace ns_bnet_CallbackBind_ctor_Status {
extern "C" extern const void* bnet_CallbackBind_vftable_Status[];

struct Obj {
    const void** vptr;
    uint64_t unk08[0x8a];
    uint64_t unk458;
    uint64_t unk460;
};

extern "C" void bnet_Callback_ctor_Status(Obj* self, Obj* other);

Obj* bnet_CallbackBind_ctor_Status(Obj* self, Obj* other) {
    bnet_Callback_ctor_Status(self, other);
    self->vptr = bnet_CallbackBind_vftable_Status;
    self->unk458 = other->unk458;
    self->unk460 = other->unk460;
    return self;
}
}   // namespace ns_bnet_CallbackBind_ctor_Status

// @f4 0x1425dc310  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/FixedString.h:57
namespace ns_bnet_impl_FixedString_50_1_1_bnet_impl_StdAllocator_char_ctor_BSCoreServicesManager {
// src: PC_PDB_2019 0x1425dc310

namespace std {
class __declspec(dllimport) _Container_base0
{
public:
    void _Orphan_all();
};
}  // namespace std

// The growing part of the string. Only this has a destructor, so only this is undone when a
// constructor fails.
struct TextBuffer : std::_Container_base0
{
    TextBuffer() : first(0), last(0), end(0) {}
    ~TextBuffer();

    void Clear() { _Orphan_all(); last = first; }

    char* first;
    char* last;
    char* end;
};

namespace bnet {
namespace _impl {
template <class T> class StdAllocator {};

template <int N, int A, int B, class Alloc>
class FixedString
{
public:
    FixedString(const FixedString& other) : m_length(0)
    {
        m_buffer[0] = 0;
        m_data.Clear();
        Append(other.c_str(), other.length());
    }
    size_t capacity() const { return m_data.end - m_data.first; }
    const char* c_str() const { return capacity() ? &m_data.first[0] : m_buffer; }
    uint64_t length() const { return m_length; }
    void Append(const char* text, uint64_t length);

    TextBuffer m_data;      // +0x0
    uint64_t m_length;      // +0x18
    char m_buffer[N];       // +0x20
};

template FixedString<50, 1, 1, StdAllocator<char>>::FixedString(const FixedString<50, 1, 1, StdAllocator<char>>&);
}  // namespace _impl
}  // namespace bnet

}   // namespace ns_bnet_impl_FixedString_50_1_1_bnet_impl_StdAllocator_char_ctor_BSCoreServicesManager

// @f4 0x1425dc380  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/FixedString.h:57
namespace ns_bnet_impl_FixedString_64_1_1_bnet_impl_StdAllocator_char_ctor_BSCoreServicesManager {

namespace std {
class __declspec(dllimport) _Container_base0
{
public:
    void _Orphan_all();
};
}  // namespace std

// The growing part of the string. Only this has a destructor, so only this is undone when a
// constructor fails.
struct TextBuffer : std::_Container_base0
{
    TextBuffer() : first(0), last(0), end(0) {}
    ~TextBuffer();

    void Clear() { _Orphan_all(); last = first; }

    char* first;
    char* last;
    char* end;
};

namespace bnet {
namespace _impl {
template <class T> class StdAllocator {};

template <int N, int A, int B, class Alloc>
class FixedString
{
public:
    FixedString(const FixedString& other) : m_length(0)
    {
        m_buffer[0] = 0;
        m_data.Clear();
        Append(other.c_str(), other.length());
    }
    size_t capacity() const { return m_data.end - m_data.first; }
    const char* c_str() const { return capacity() ? &m_data.first[0] : m_buffer; }
    uint64_t length() const { return m_length; }
    void Append(const char* text, uint64_t length);

    TextBuffer m_data;      // +0x0
    uint64_t m_length;      // +0x18
    char m_buffer[N];       // +0x20
};

template FixedString<64, 1, 1, StdAllocator<char>>::FixedString(const FixedString<64, 1, 1, StdAllocator<char>>&);
}  // namespace _impl
}  // namespace bnet

}   // namespace ns_bnet_impl_FixedString_64_1_1_bnet_impl_StdAllocator_char_ctor_BSCoreServicesManager

// @f4 0x1425dc3f0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/detail/FixedString.h:92
namespace ns_bnet_impl_detail_FixedString_ctor_char_50_BSCoreServicesManager {

namespace std {
class __declspec(dllimport) _Container_base0
{
public:
    void _Orphan_all();
};
}  // namespace std

// The growing part of the string. Only this has a destructor, so only this is undone when a
// constructor fails.
struct TextBuffer : std::_Container_base0
{
    TextBuffer() : first(0), last(0), end(0) {}
    ~TextBuffer();

    void Clear() { _Orphan_all(); last = first; }

    char* first;
    char* last;
    char* end;
};

namespace bnet {
namespace _impl {
template <class T> class StdAllocator {};

namespace _detail {
template <class C, int N, int A, int B, class Alloc>
class FixedString
{
public:
    FixedString(const FixedString& other) : m_length(0)
    {
        m_buffer[0] = 0;
        m_data.Clear();
        Append(other.c_str(), other.length());
    }
    size_t capacity() const { return m_data.end - m_data.first; }
    const char* c_str() const { return capacity() ? &m_data.first[0] : m_buffer; }
    uint64_t length() const { return m_length; }
    void Append(const char* text, uint64_t length);

    TextBuffer m_data;      // +0x0
    uint64_t m_length;      // +0x18
    char m_buffer[N];       // +0x20
};

template FixedString<char, 50, 1, 1, StdAllocator<char>>::FixedString(const FixedString<char, 50, 1, 1, StdAllocator<char>>&);
}  // namespace _detail
}  // namespace _impl
}  // namespace bnet

}   // namespace ns_bnet_impl_detail_FixedString_ctor_char_50_BSCoreServicesManager

// @f4 0x1425dc460  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/detail/FixedString.h:92
namespace ns_bnet_impl_detail_FixedString_ctor_char_64_BSCoreServicesManager {
// src: PC_PDB_2019 0x1425dc460

namespace std {
class __declspec(dllimport) _Container_base0
{
public:
    void _Orphan_all();
};
}  // namespace std

// The growing part of the string. Only this has a destructor, so only this is undone when a
// constructor fails.
struct TextBuffer : std::_Container_base0
{
    TextBuffer() : first(0), last(0), end(0) {}
    ~TextBuffer();

    void Clear() { _Orphan_all(); last = first; }

    char* first;
    char* last;
    char* end;
};

namespace bnet {
namespace _impl {
template <class T> class StdAllocator {};

namespace _detail {
template <class C, int N, int A, int B, class Alloc>
class FixedString
{
public:
    FixedString(const FixedString& other) : m_length(0)
    {
        m_buffer[0] = 0;
        m_data.Clear();
        Append(other.c_str(), other.length());
    }
    size_t capacity() const { return m_data.end - m_data.first; }
    const char* c_str() const { return capacity() ? &m_data.first[0] : m_buffer; }
    uint64_t length() const { return m_length; }
    void Append(const char* text, uint64_t length);

    TextBuffer m_data;      // +0x0
    uint64_t m_length;      // +0x18
    char m_buffer[N];       // +0x20
};

template FixedString<char, 64, 1, 1, StdAllocator<char>>::FixedString(const FixedString<char, 64, 1, 1, StdAllocator<char>>&);
}  // namespace _detail
}  // namespace _impl
}  // namespace bnet

}   // namespace ns_bnet_impl_detail_FixedString_ctor_char_64_BSCoreServicesManager

// @f4 0x1425dc530  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/UniquePtrFactory.h:89
namespace ns_bnet_UniquePtr_ctor_CMS {
extern "C" {
    extern const char str_m_ptr_nullptr_m_deleter_nullptr[];
    extern const char str_Expected_no_deleter_with_null_pointer[];
    extern const char str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s_2[];
    bool bnet_impl_OnAssertFail(const char* a, const char* b, const char* c, int line);
}

struct Pair {
    void* a;
    void* b;
};

Pair* bnet_UniquePtr_ctor_CMS(Pair* self, void* ptr, void* deleter) {
    self->a = ptr;
    self->b = deleter;
    if (ptr && !deleter && bnet_impl_OnAssertFail(str_m_ptr_nullptr_m_deleter_nullptr, str_Expected_no_deleter_with_null_pointer, str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s_2, 0x5a)) {
        __debugbreak();
    }
    return self;
}
}   // namespace ns_bnet_UniquePtr_ctor_CMS

// @f4 0x1425dc580  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/UniquePtrFactory.h:89
namespace ns_bnet_UniquePtr_ctor_Status {
extern "C" {
    extern const char str_m_ptr_nullptr_m_deleter_nullptr[];
    extern const char str_Expected_no_deleter_with_null_pointer[];
    extern const char str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s_2[];
    bool bnet_impl_OnAssertFail(const char* a, const char* b, const char* c, int line);
}

struct Pair {
    void* a;
    void* b;
};

Pair* bnet_UniquePtr_ctor_Status(Pair* self, void* ptr, void* deleter) {
    self->a = ptr;
    self->b = deleter;
    if (ptr && !deleter && bnet_impl_OnAssertFail(str_m_ptr_nullptr_m_deleter_nullptr, str_Expected_no_deleter_with_null_pointer, str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s_2, 0x5a)) {
        __debugbreak();
    }
    return self;
}
}   // namespace ns_bnet_UniquePtr_ctor_Status

// @f4 0x1425dc7b0
namespace ns_bnet_Status_ExtServerStatusResult_StatusEntry_ctor {
namespace std {
struct _Container_base0 {
    __declspec(dllimport) void _Orphan_all();
};
}

namespace bnet {
namespace _impl {

template <class T> class StdAllocator {};

template <int N, int A, int B, class Alloc> class FixedString;

namespace _detail {

template <class C, int N, int A, int B, class Alloc>
class FixedString
{
    friend class bnet::_impl::FixedString<N, A, B, Alloc>;

    struct Vec : public std::_Container_base0
    {
        Vec() : _Myfirst(0), _Mylast(0), _Myend(0) {}
        ~Vec();
        void clear() { _Orphan_all(); _Mylast = _Myfirst; }
        size_t capacity() const { return _Myend - _Myfirst; }
        const C& operator[](size_t pos) const { return _Myfirst[pos]; }
        C* _Myfirst;        // 0x00
        C* _Mylast;         // 0x08
        C* _Myend;          // 0x10
    };

    FixedString(const FixedString& that) : m_length(0)
    {
        m_buffer[0] = 0;
        m_data.clear();
        Append(that.c_str(), that.length());
    }
    ~FixedString() throw();
    void Append(const C* ptr, size_t len);
    const C* c_str() const { return m_data.capacity() ? &m_data[0] : m_buffer; }
    size_t length() const { return m_length; }

    Vec m_data;             // 0x00
    uint64_t m_length;      // 0x18
    C m_buffer[N];          // 0x20
};

}

template <int N, int A, int B, class Alloc>
class FixedString : public _detail::FixedString<char, N, A, B, Alloc>
{
public:
    FixedString(const FixedString& that) : _detail::FixedString<char, N, A, B, Alloc>(that)
    {
    }
    ~FixedString();
};

}

namespace Status {

class ExtServerStatusResult
{
public:
    class StatusEntry
    {
    public:
        StatusEntry(const StatusEntry& __that);

        _impl::FixedString<50, 1, 1, _impl::StdAllocator<char> > m_name;                // 0x00
        uint32_t m_value;                                                              // 0x58
        _impl::FixedString<64, 1, 1, _impl::StdAllocator<char> > m_valueRepresentation; // 0x60
    };
};

// src: PC_PDB_2019 0x1425dc7b0
ExtServerStatusResult::StatusEntry::StatusEntry(const StatusEntry& __that)
    : m_name(__that.m_name), m_value(__that.m_value), m_valueRepresentation(__that.m_valueRepresentation)
{
}

}
}
}   // namespace ns_bnet_Status_ExtServerStatusResult_StatusEntry_ctor

// @f4 0x1425dc880
namespace ns_BSPlatform_BSAsyncRequest_dtor_BSExternalServerStatusInfo {
// src: placeholder name BSPlatform_BSAsyncRequest_dtor_BSExternalServerStatusInfo (BSPlatform::BSAsyncRequest<std::function<...> >::~BSAsyncRequest; PC_PDB_2019 0x1425dc880)
// Destructor: reset the stored callback, destroy it as a member, then the base destructor: store the base
// vtable, destroy the name string and release the observer.
void bnet_impl_Observer_Release(void *observer);

class BSFixedString {
public:
    ~BSFixedString();
    void *data;
};

namespace bnet {
enum BNetError { BNetErrorNone };
namespace _impl {
class AsyncOperation;
template <class Operation, int Error> class Observable;
template <class Subject> class Observer {
public:
    ~Observer() { bnet_impl_Observer_Release(this); }
    char storage[0x28];
};
}
}

struct FunctionImpl {
    virtual void Copy();
    virtual void Move();
    virtual void Call();
    virtual void Type();
    virtual void DeleteThis(bool deallocate);
};

struct FunctionBox {
    char space[0x18];
    FunctionImpl *impl;
    void Reset()
    {
        if (impl) {
            impl->DeleteThis(impl != reinterpret_cast<FunctionImpl *>(this));
            impl = 0;
        }
    }
    ~FunctionBox() { Reset(); }
};

namespace BSPlatform {
class BSAsyncRequestBase {
public:
    virtual ~BSAsyncRequestBase() {}
    bnet::_impl::Observer<bnet::_impl::Observable<bnet::_impl::AsyncOperation, 0> > observer;
    BSFixedString name;
    void *pad;
};

class BSAsyncRequestDerived : public BSAsyncRequestBase {
public:
    FunctionBox callback;
};
}

void BSPlatform_BSAsyncRequest_dtor_BSExternalServerStatusInfo(BSPlatform::BSAsyncRequestDerived *self)
{
    self->callback.Reset();
    self->callback.~FunctionBox();
    self->BSPlatform::BSAsyncRequestBase::~BSAsyncRequestBase();
}
}   // namespace ns_BSPlatform_BSAsyncRequest_dtor_BSExternalServerStatusInfo

// @f4 0x1425dc900  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:107
namespace ns_bnet_Callback_dtor_CMS {

struct Callback : public CallbackBase {
    virtual ~Callback();
};

// src: PC_PDB_2019 0x1425dc900
Callback::~Callback() {
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace ns_bnet_Callback_dtor_CMS

// @f4 0x1425dc950  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:107
namespace ns_bnet_Callback_dtor_Status {

struct Callback : public CallbackBase {
    virtual ~Callback();
};

// src: PC_PDB_2019 0x1425dc950
Callback::~Callback() {
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace ns_bnet_Callback_dtor_Status

// @f4 0x1425dc9a0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:52
namespace ns_bnet_CallbackBind_dtor_CMS {

struct Callback : public CallbackBase {
    virtual ~Callback();
};

// src: PC_PDB_2019 0x1425dc9a0
Callback::~Callback() {
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace ns_bnet_CallbackBind_dtor_CMS

// @f4 0x1425dc9f0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:52
namespace ns_bnet_CallbackBind_dtor_Status {

struct Callback : public CallbackBase {
    virtual ~Callback();
};

// src: PC_PDB_2019 0x1425dc9f0
Callback::~Callback() {
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace ns_bnet_CallbackBind_dtor_Status

// @f4 0x1425dca40  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:53
namespace ns_bnet_UniquePtr_dtor_Callback_FixedVector_CMS {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor_Callback_FixedVector_CMS(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_dtor_Callback_FixedVector_CMS

// @f4 0x1425dca80  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:53
namespace ns_bnet_UniquePtr_dtor_Status_ExtServerStatusResult_HttpResponseInfo {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor_Status_ExtServerStatusResult_HttpResponseInfo(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_dtor_Status_ExtServerStatusResult_HttpResponseInfo

// @f4 0x1425dcac0  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:53
namespace ns_bnet_UniquePtr_dtor_CMS_BSCoreServicesManager {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor_CMS_BSCoreServicesManager(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_dtor_CMS_BSCoreServicesManager

// @f4 0x1425dcb00  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:53
namespace ns_bnet_UniquePtr_dtor_Status_ExtServerStatusResult_BSCoreServicesManager {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor_Status_ExtServerStatusResult_BSCoreServicesManager(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_dtor_Status_ExtServerStatusResult_BSCoreServicesManager

// @f4 0x1425dcb40  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:53
// Releases the held handle through its release callback, when one is set, and clears the handle.

struct CallbackHandle
{
	void bnet_UniquePtr_dtor_FixedVector_CMS();

	void* handle;                     // 00
	void (*release)(void* a_handle);  // 08
};

void CallbackHandle::bnet_UniquePtr_dtor_FixedVector_CMS()
{
	if (release)
		release(handle);
	handle = 0;
}

// @f4 0x1425dcb80  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:53
namespace ns_bnet_UniquePtr_bnet_Status_ExtServerStatusResult_dtor {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_bnet_Status_ExtServerStatusResult_dtor(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_bnet_Status_ExtServerStatusResult_dtor

// @f4 0x1425dcbf0
extern "C" void* imp_Orphan_all_Container_base0_std_QEAAXXZ;
extern "C" void* bnet_impl_detail_ToValue_ctor_helper;

struct Cls {
    void* unk00;
    void* unk08;
    void* unk10;
    uint8_t unk18[0x48];
    void* unk60;
    void* unk68;
    void* unk70;
};

extern "C" void bnet_Status_ExtServerStatusResult_StatusEntry_dtor(Cls* self)
{
    if (self->unk60 != nullptr) {
        reinterpret_cast<void(*)(void*)>(imp_Orphan_all_Container_base0_std_QEAAXXZ)(&self->unk60);
        reinterpret_cast<void(*)(void*)>(bnet_impl_detail_ToValue_ctor_helper)(self->unk60);
        self->unk60 = nullptr;
        self->unk68 = nullptr;
        self->unk70 = nullptr;
    }
    if (self->unk00 != nullptr) {
        reinterpret_cast<void(*)(void*)>(imp_Orphan_all_Container_base0_std_QEAAXXZ)(self);
        reinterpret_cast<void(*)(void*)>(bnet_impl_detail_ToValue_ctor_helper)(self->unk00);
        self->unk00 = nullptr;
        self->unk08 = nullptr;
        self->unk10 = nullptr;
    }
}

// @f4 0x1425dcc60  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:212
namespace ns_bnet_UniquePtr_operator_assign_CMS {
struct CallbackOwnedPointer {
    typedef void (*Release)(void*);

    void* object;
    Release release;
};

// src: reasoned name from moving both ownership fields and releasing the old object.
CallbackOwnedPointer* MoveCallbackOwnedPointer(CallbackOwnedPointer* destination, CallbackOwnedPointer* other)
{
    const CallbackOwnedPointer::Release sourceRelease = other->release;
    const CallbackOwnedPointer::Release previousRelease = destination->release;
    destination->release = sourceRelease;

    void* incoming = other->object;
    other->release = previousRelease;
    void* previous = destination->object;
    destination->object = incoming;

    const CallbackOwnedPointer::Release release = other->release;
    other->object = previous;
    if (release) {
        release(previous);
    }
    other->object = nullptr;
    return destination;
}
}   // namespace ns_bnet_UniquePtr_operator_assign_CMS

// @f4 0x1425dccd0  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:212
namespace ns_bnet_UniquePtr_bnet_Status_ExtServerStatusResult_operator_assign {
struct CallbackOwnedPointer {
    typedef void (*Release)(void*);

    void* object;
    Release release;
};

// src: reasoned name from moving both ownership fields and releasing the old object.
CallbackOwnedPointer* MoveCallbackOwnedPointer(CallbackOwnedPointer* destination, CallbackOwnedPointer* other)
{
    const CallbackOwnedPointer::Release sourceRelease = other->release;
    const CallbackOwnedPointer::Release previousRelease = destination->release;
    destination->release = sourceRelease;

    void* incoming = other->object;
    other->release = previousRelease;
    void* previous = destination->object;
    destination->object = incoming;

    const CallbackOwnedPointer::Release release = other->release;
    other->object = previous;
    if (release) {
        release(previous);
    }
    other->object = nullptr;
    return destination;
}
}   // namespace ns_bnet_UniquePtr_bnet_Status_ExtServerStatusResult_operator_assign

// @f4 0x1425dcd90  VC/functional:516
namespace ns_std_Func_class_operator_call_BSExternalServerStatusInfo {
namespace std
{
	__declspec(dllimport) __declspec(noreturn) void _Xbad_function_call();
}
struct Virtual3
{
	virtual void _Copy();
	virtual void _Move();
	virtual void _Do_call(void* apA, void* apB);
};

void std_Func_class_operator_call_BSExternalServerStatusInfo(char* apThis, int _Vx0, void* _Vx1)
{
	Virtual3* pImpl = *reinterpret_cast<Virtual3**>(apThis + 0x18);
	if (!pImpl)
		std::_Xbad_function_call();
	pImpl->_Do_call(&_Vx0, &_Vx1);
}
}   // namespace ns_std_Func_class_operator_call_BSExternalServerStatusInfo

// @f4 0x1425dcdd0
namespace ns_BSPlatform_BSAsyncRequest_scalar_deleting_dtor_BSExternalServerStatusInfo {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSPlatform_BSAsyncRequest_dtor_BSExternalServerStatusInfo(void*, int);

void* BSPlatform_BSAsyncRequest_scalar_deleting_dtor_BSExternalServerStatusInfo(void* apArg1, int apArg2)
{
    BSPlatform_BSAsyncRequest_dtor_BSExternalServerStatusInfo(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSPlatform_BSAsyncRequest_scalar_deleting_dtor_BSExternalServerStatusInfo

// @f4 0x1425dce30
namespace ns_bnet_Callback_scalar_deleting_dtor_CMS {
extern "C" {
    extern int MemoryManager_Instance_uiinitFence;
    extern void* MemoryManager_Instance_cbuffer;
    void MemoryManager_UpdateInitState(void* mgr, int* state);
    void MemoryManager_Deallocate(void* mgr, void* p, int zero);
}


struct Callback : public CallbackBase {
    virtual ~Callback() {
        if (m_fn) {
            m_fn(m_ctx);
        }
        m_ctx = 0;
    }
};

// src: PC_PDB_2019 0x1425dce30
void* scalar_dtor(Callback* p, unsigned int flags) {
    p->Callback::~Callback();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, 0);
    }
    return p;
}
}   // namespace ns_bnet_Callback_scalar_deleting_dtor_CMS

// @f4 0x1425dcec0
namespace ns_bnet_Callback_scalar_deleting_dtor_Status {
extern "C" {
    extern int MemoryManager_Instance_uiinitFence;
    extern void* MemoryManager_Instance_cbuffer;
    void MemoryManager_UpdateInitState(void* mgr, int* state);
    void MemoryManager_Deallocate(void* mgr, void* p, int zero);
}


struct Callback : public CallbackBase {
    virtual ~Callback() {
        if (m_fn) {
            m_fn(m_ctx);
        }
        m_ctx = 0;
    }
};

// src: PC_PDB_2019 0x1425dcec0
void* scalar_dtor(Callback* p, unsigned int flags) {
    p->Callback::~Callback();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, 0);
    }
    return p;
}
}   // namespace ns_bnet_Callback_scalar_deleting_dtor_Status

// @f4 0x1425dcf50
namespace ns_bnet_CallbackBind_scalar_deleting_dtor_CMS {
extern "C" {
    extern int MemoryManager_Instance_uiinitFence;
    extern void* MemoryManager_Instance_cbuffer;
    void MemoryManager_UpdateInitState(void* mgr, int* state);
    void MemoryManager_Deallocate(void* mgr, void* p, int zero);
}


struct Callback : public CallbackBase {
    virtual ~Callback() {
        if (m_fn) {
            m_fn(m_ctx);
        }
        m_ctx = 0;
    }
};

// src: PC_PDB_2019 0x1425dcf50
void* scalar_dtor(Callback* p, unsigned int flags) {
    p->Callback::~Callback();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, 0);
    }
    return p;
}
}   // namespace ns_bnet_CallbackBind_scalar_deleting_dtor_CMS

// @f4 0x1425dcfe0
namespace ns_bnet_CallbackBind_scalar_deleting_dtor_Status {
// bnet::CallbackBind binds a response callback to a listener object. This file holds the scalar
// deleting destructor the compiler writes for that class: it destroys the callback base and, when
// the delete flag is set, hands the storage back to the game's memory manager.

namespace bnet {

namespace Status {
class ExtServerStatusResult;
}

class HttpResponseInfo;

template <class T>
class UniquePtr {
public:
    T* m_pObject;
};

// The root of the callback hierarchy: the last destructor to run, so the vtable the object keeps.
class BaseCallback {
public:
    virtual ~BaseCallback() { }

    void* m_pOwner;   // +0x08
    void* m_pLink;    // +0x10
};

// A response callback: while it lives it owns a cleanup function (and the context it is called
// with), which the destructor releases once the request is over.
template <class T, class R>
class Callback : public BaseCallback {
public:
    typedef void (*CleanupFunction)(void*);

    virtual ~Callback() {
        if (m_pCleanup)
            m_pCleanup(m_pContext);
        m_pContext = 0;
    }

    void* m_pContext;             // +0x18
    CleanupFunction m_pCleanup;   // +0x20
};

}

namespace BSPlatform {
class BSCoreServicesManager;
}

namespace bnet {

// The callback above, bound to the manager object that receives the result.
template <class CallbackT, class ListenerT>
class CallbackBind : public CallbackT {
};

typedef CallbackBind<Callback<UniquePtr<Status::ExtServerStatusResult>, HttpResponseInfo>, BSPlatform::BSCoreServicesManager>
    ExtServerStatusCallbackBind;

}

// The game's memory manager and the operator delete that returns memory to it. The manager's
// init-state helper is protected: it is the allocation entry points, declared friends, that call it.
class MemoryManager {
public:
    void Deallocate(void* p, bool aligned);

    friend void* operator new(size_t size);
    friend void operator delete(void* p);

protected:
    static void UpdateInitState(char* pBuffer, unsigned int* pFence);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

inline void operator delete(void* p) {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager::UpdateInitState((char*)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Instance_cbuffer.Deallocate(p, false);
}

// src: PC_PDB_2019 0x1425dcfe0
// Destroys the bound callback, then returns the object to the memory manager when the caller asked
// for the storage to be freed (flag bit 0); the object's address is always returned.
void* bnet_CallbackBind_scalar_deleting_dtor_Status(bnet::ExtServerStatusCallbackBind* self, unsigned int flags)
{
    self->bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>, bnet::HttpResponseInfo>::~Callback();
    if (flags & 1)
        operator delete(self);
    return self;
}
}   // namespace ns_bnet_CallbackBind_scalar_deleting_dtor_Status

// @f4 0x1425dd070
namespace ns_std_Func_base_scalar_deleting_dtor_BSCoreServicesManager {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_BSPlatform_BNetResult_uint64_21[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_base_scalar_deleting_dtor_BSCoreServicesManager(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_BSPlatform_BNetResult_uint64_21;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_base_scalar_deleting_dtor_BSCoreServicesManager

// @f4 0x1425dd0c0
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_b868380e {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_BSPlatform_BNetResult_uint64_12[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_lambda_b868380e(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_BSPlatform_BNetResult_uint64_12;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_b868380e

// @f4 0x1425dd110
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_d63480f7 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_BSPlatform_BNetResult_uint64_21[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_lambda_d63480f7(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_BSPlatform_BNetResult_uint64_21;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_d63480f7

// @f4 0x1425dd160  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:112
namespace ns_bnet_Callback_BaseClone_CMS {
// src: PC_PDB_2019 0x1425dd160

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
}   // namespace ns_bnet_Callback_BaseClone_CMS

// @f4 0x1425dd1d0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:112
namespace ns_bnet_Callback_BaseClone_Status {
// src: PC_PDB_2019 0x1425dd1d0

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
}   // namespace ns_bnet_Callback_BaseClone_Status

// @f4 0x1425dd240  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:59
namespace ns_bnet_CallbackBind_Call_CMS {
extern "C" {
    extern const char str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s_3[];
    extern const char str_OperationId_not_set[];
    extern const char str_this_GetOperationId_INVALID_OPERATION_ID[];
    bool bnet_impl_OnAssertFail(const char* cond, const char* file, const char* func, int line);
}


struct CallbackBind {
    void* vftable;
    long long m_id;
    unsigned char m_called;
    char unk11[7];
    void* m_ctx;
    void (*m_fn)(void*);
    void* m_arg28;
    char m_arg30[0x428];
    void* m_target;
    void (*m_invoke)(void* target, long long id, void* cb, void* arg28, void* arg30);

    void Call();
};

// src: PC_PDB_2019 0x1425dd240
void CallbackBind::Call() {
    bool valid = (m_id != -1);
    if (!valid && bnet_impl_OnAssertFail(str_this_GetOperationId_INVALID_OPERATION_ID, str_OperationId_not_set, str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s_3, 0x3c)) {
        __debugbreak();
    }
    void* a28 = m_arg28;
    if (!m_called) {
        CallbackMove tmp;
        tmp.Take(m_ctx, m_fn);
        if (tmp.m_fn) {
            tmp.m_fn(tmp.m_ctx);
        }
    }
    m_invoke(m_target, m_id, &m_ctx, a28, m_arg30);
}
}   // namespace ns_bnet_CallbackBind_Call_CMS

// @f4 0x1425dd300  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:59
namespace ns_bnet_CallbackBind_Call_Status {
extern "C" {
    extern const char str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s_3[];
    extern const char str_OperationId_not_set[];
    extern const char str_this_GetOperationId_INVALID_OPERATION_ID[];
    bool bnet_impl_OnAssertFail(const char* cond, const char* file, const char* func, int line);
}

struct CallbackMove {
    void* m_ctx;
    void (*m_fn)(void*);

    CallbackMove() : m_ctx(0), m_fn(0) {}
    void Take(void*& ctx, void (*&fn)(void*)) {
        void (*tmp_fn)(void*) = fn;
        fn = 0;
        m_fn = tmp_fn;
        void* tmp_ctx = ctx;
        ctx = 0;
        m_ctx = tmp_ctx;
    }
    ~CallbackMove() {
        if (m_fn) {
            m_fn(0);
        }
    }
};

struct CallbackBind {
    void* vftable;
    long long m_id;
    unsigned char m_called;
    char unk11[7];
    void* m_ctx;
    void (*m_fn)(void*);
    void* m_arg28;
    char m_arg30[0x428];
    void* m_target;
    void (*m_invoke)(void* target, long long id, void* cb, void* arg28, void* arg30);

    void Call();
};

// src: PC_PDB_2019 0x1425dd300
void CallbackBind::Call() {
    bool valid = (m_id != -1);
    if (!valid && bnet_impl_OnAssertFail(str_this_GetOperationId_INVALID_OPERATION_ID, str_OperationId_not_set, str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s_3, 0x3c)) {
        __debugbreak();
    }
    void* a28 = m_arg28;
    if (!m_called) {
        CallbackMove tmp;
        tmp.Take(m_ctx, m_fn);
        if (tmp.m_fn) {
            tmp.m_fn(tmp.m_ctx);
        }
    }
    m_invoke(m_target, m_id, &m_ctx, a28, m_arg30);
}
}   // namespace ns_bnet_CallbackBind_Call_Status

// @f4 0x1425dd3c0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:68
namespace ns_bnet_CallbackBind_Clone_CMS {
class LocalCallbackBind;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_Callback_FixedVector_CMS
{
public:
    ~bnet_UniquePtr_dtor_Callback_FixedVector_CMS();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    LocalCallbackBind* m_ptr;
    void (*m_deleter)(LocalCallbackBind*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSCoreServicesManager(const LocalCallbackBind& source);
bnet_UniquePtr_dtor_Callback_FixedVector_CMS bnet_impl_UniquePtrFactory_StaticCast_CMS_Message_BSCoreServicesManager(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x1425dd3c0.
class LocalCallbackBind
{
public:
    virtual bnet_UniquePtr_dtor_Callback_FixedVector_CMS Clone() const;
};

// src: PC_PDB_2019 0x1425dd3c0
bnet_UniquePtr_dtor_Callback_FixedVector_CMS LocalCallbackBind::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_CMS_Message_BSCoreServicesManager(bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSCoreServicesManager(*this));
}
}   // namespace ns_bnet_CallbackBind_Clone_CMS

// @f4 0x1425dd420  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:68
namespace ns_bnet_CallbackBind_Clone_Status {
class LocalCallbackBind;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_Status_ExtServerStatusResult_HttpResponseInfo
{
public:
    ~bnet_UniquePtr_dtor_Status_ExtServerStatusResult_HttpResponseInfo();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    LocalCallbackBind* m_ptr;
    void (*m_deleter)(LocalCallbackBind*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSCoreServicesManager_3(const LocalCallbackBind& source);
bnet_UniquePtr_dtor_Status_ExtServerStatusResult_HttpResponseInfo bnet_impl_UniquePtrFactory_StaticCast_Status_ExtServerStatusResult_BSCoreServicesManager(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x1425dd420.
class LocalCallbackBind
{
public:
    virtual bnet_UniquePtr_dtor_Status_ExtServerStatusResult_HttpResponseInfo Clone() const;
};

// src: PC_PDB_2019 0x1425dd420
bnet_UniquePtr_dtor_Status_ExtServerStatusResult_HttpResponseInfo LocalCallbackBind::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_Status_ExtServerStatusResult_BSCoreServicesManager(bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSCoreServicesManager_3(*this));
}
}   // namespace ns_bnet_CallbackBind_Clone_Status

// @f4 0x1425dd4a0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:136
// The block whose pointer field at offset 0x28 this accessor reads.
struct OwnedBlockP {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
};

// Returns the pointer stored at offset 0x28 of the block.
void* bnet_Callback_GetError_CMS(OwnedBlockP* self)
{
    return self->unk28;
}

// @f4 0x1425dd4b0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:136
struct ObjectWithPointer28 {
  void *unk00;
  void *unk08;
  void *unk10;
  void *unk18;
  void *unk20;
  void *pointer28;
};

void *bnet_Callback_GetError_Status(ObjectWithPointer28 *object) { return object->pointer28; }

// @f4 0x1425dd4c0  sdk/bethesdanet/bnet-sdk-cpp/include/status/ExtServerStatusResult.h:32
struct StandInStruct {
    void* field0;
    uint8_t pad8[0x8];
    void* field10;
    uint8_t pad18[0x8];
    void* field20;
};

void* bnet_Status_ExtServerStatusResult_StatusEntry_GetName(StandInStruct* obj)
{
    void* rax = obj->field0;
    if (obj->field10 != rax) {
        return rax;
    }
    return &obj->field20;
}

// @f4 0x1425dd4d0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:187
// Answers the block's secondary link.
void* bnet_Callback_GetOperationId_CMS(void** block)
{
    return block[1];
}

// @f4 0x1425dd4e0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:187
// Answers the block's secondary link.
void* bnet_Callback_GetOperationId_Status(void** block)
{
    return block[1];
}

// @f4 0x1425dd4f0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/FixedVector.h:620
void* bnet_impl_FixedVector_GetRefDynamicBuffer_CMS_Message_5_BSCoreServicesManager(void* value)
{
    return value;
}

// @f4 0x1425dd500  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/FixedVector.h:621
void* bnet_impl_FixedVector_GetRefDynamicBuffer_CMS_Message_5_BSCoreServicesManager_2(void* value)
{
    return value;
}

// @f4 0x1425dd510  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/FixedVector.h:621
// Returns its argument unchanged.
void* bnet_impl_FixedVector_GetRefDynamicBuffer_Status_BSCoreServicesManager(void* object)
{
    return object;
}

// @f4 0x1425dd520  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:182
namespace ns_bnet_Callback_GetStatus_CMS {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
};

void* bnet_Callback_GetStatus_CMS(UnkObject* self) {
    return &self->unk30;
}
}   // namespace ns_bnet_Callback_GetStatus_CMS

// @f4 0x1425dd530  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:182
namespace ns_bnet_Callback_GetStatus_Status {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
};

void* bnet_Callback_GetStatus_Status(UnkObject* self) {
    return &self->unk30;
}
}   // namespace ns_bnet_Callback_GetStatus_Status

// @f4 0x1425dd540  sdk/bethesdanet/bnet-sdk-cpp/include/status/ExtServerStatusResult.h:55
namespace ns_bnet_Status_ExtServerStatusResult_GetStatuses {
struct Object
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint8_t unknown010[8];
    uint64_t unknown018;
    uint8_t unknown020;
};

struct Result
{
    uint64_t unknown000;
    uint64_t unknown008;
};

Result* bnet_Status_ExtServerStatusResult_GetStatuses(Object* object, Result* result)
{
    uint64_t first = object->unknown000;
    uint64_t third = object->unknown018;
    Result value = { first, third };
    if (first == object->unknown008)
        value.unknown000 = (uint64_t)&object->unknown020;
    *result = value;
    return result;
}
}   // namespace ns_bnet_Status_ExtServerStatusResult_GetStatuses

// @f4 0x1425dd560  sdk/bethesdanet/bnet-sdk-cpp/include/status/ExtServerStatusResult.h:36
struct Record
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    int unk50;
    int unk54;
    int unk58;
};
int bnet_Status_ExtServerStatusResult_StatusEntry_GetValue(const Record* record)
{
    return record->unk58;
}

// @f4 0x1425dd570  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/detail/FixedString.h:451
// Two cursor positions.  src: reasoned name
struct Cursor {
    char* start;
    char unknown008[0x8];
    char* current;

    bool bnet_impl_detail_FixedString_IsUsingDynamicBuffer_char_500() const;
};

// True once the cursor has moved from where it started.
bool Cursor::bnet_impl_detail_FixedString_IsUsingDynamicBuffer_char_500() const
{
    return current - start != 0;
}

// @f4 0x1425dd580  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/FixedVector.h:651
namespace ns_bnet_impl_FixedVector_IsUsingDynamicBuffer_CMS {
class TESFileArray;
class TESForm {
public:
    bool bnet_impl_FixedVector_IsUsingDynamicBuffer_CMS();

    void* vtable;
    TESFileArray* SourceFiles_pArray;
};

bool TESForm::bnet_impl_FixedVector_IsUsingDynamicBuffer_CMS()
{
    return vtable != SourceFiles_pArray;
}
}   // namespace ns_bnet_impl_FixedVector_IsUsingDynamicBuffer_CMS

// @f4 0x1425dd590  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/FixedVector.h:651
namespace ns_bnet_impl_FixedVector_IsUsingDynamicBuffer_Status {
class TESFileArray;
class TESForm {
public:
    bool bnet_impl_FixedVector_IsUsingDynamicBuffer_Status();

    void* vtable;
    TESFileArray* SourceFiles_pArray;
};

bool TESForm::bnet_impl_FixedVector_IsUsingDynamicBuffer_Status()
{
    return vtable != SourceFiles_pArray;
}
}   // namespace ns_bnet_impl_FixedVector_IsUsingDynamicBuffer_Status

// @f4 0x1425dd5a0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:114
namespace ns_bnet_Callback_MakePtr_CMS {
// bnet_Callback_MakePtr_CMS: virtual function 4 with its last argument 0, returning its result by value.
// src: reasoned (name unknown)
struct Result {
    Result();
    Result(const Result& a_other);

    uint64_t unk00;  // 00
};

class Object {
public:
    virtual void Unk00();
    virtual void Call();
    virtual void BaseClone();
    virtual void GetError();
    virtual Result Clone(void* a_arg1, void* a_arg2, uint32_t a_arg3);  // 20

    Result bnet_Callback_MakePtr_CMS(void* a_arg1, void* a_arg2);
};

Result Object::bnet_Callback_MakePtr_CMS(void* a_arg1, void* a_arg2)
{
    return Clone(a_arg1, a_arg2, 0);
}
}   // namespace ns_bnet_Callback_MakePtr_CMS

// @f4 0x1425dd5c0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:114
namespace ns_bnet_Callback_MakePtr_Status {
// bnet_Callback_MakePtr_Status: virtual function 4 with its last argument 0, returning its result by value.
// src: reasoned (name unknown)
struct Result {
    Result();
    Result(const Result& a_other);

    uint64_t unk00;  // 00
};

class Object {
public:
    virtual void Unk00();
    virtual void Call();
    virtual void BaseClone();
    virtual void GetError();
    virtual Result Clone(void* a_arg1, void* a_arg2, uint32_t a_arg3);  // 20

    Result bnet_Callback_MakePtr_Status(void* a_arg1, void* a_arg2);
};

Result Object::bnet_Callback_MakePtr_Status(void* a_arg1, void* a_arg2)
{
    return Clone(a_arg1, a_arg2, 0);
}
}   // namespace ns_bnet_Callback_MakePtr_Status

// @f4 0x1425dd5e0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:76
namespace ns_bnet_CallbackBind_MakePtr_CMS {
class LocalCallbackBind;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_Callback_FixedVector_CMS
{
public:
    ~bnet_UniquePtr_dtor_Callback_FixedVector_CMS();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    LocalCallbackBind* m_ptr;
    void (*m_deleter)(LocalCallbackBind*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSCoreServicesManager_2(LocalCallbackBind& source);
bnet_UniquePtr_dtor_Callback_FixedVector_CMS bnet_impl_UniquePtrFactory_StaticCast_CMS_Message_BSCoreServicesManager(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x1425dd5e0.
class LocalCallbackBind
{
public:
    virtual bnet_UniquePtr_dtor_Callback_FixedVector_CMS MakePtr();
};

// src: PC_PDB_2019 0x1425dd5e0
bnet_UniquePtr_dtor_Callback_FixedVector_CMS LocalCallbackBind::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_CMS_Message_BSCoreServicesManager(bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSCoreServicesManager_2(*this));
}
}   // namespace ns_bnet_CallbackBind_MakePtr_CMS

// @f4 0x1425dd640  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:76
namespace ns_bnet_CallbackBind_MakePtr_Status {
class LocalCallbackBind;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_Status_ExtServerStatusResult_HttpResponseInfo
{
public:
    ~bnet_UniquePtr_dtor_Status_ExtServerStatusResult_HttpResponseInfo();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_Ptr
{
public:
    ~CallbackBind_Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    LocalCallbackBind* m_ptr;
    void (*m_deleter)(LocalCallbackBind*);
};

CallbackBind_Ptr bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSCoreServicesManager_4(LocalCallbackBind& source);
bnet_UniquePtr_dtor_Status_ExtServerStatusResult_HttpResponseInfo bnet_impl_UniquePtrFactory_StaticCast_Status_ExtServerStatusResult_BSCoreServicesManager(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x1425dd640.
class LocalCallbackBind
{
public:
    virtual bnet_UniquePtr_dtor_Status_ExtServerStatusResult_HttpResponseInfo MakePtr();
};

// src: PC_PDB_2019 0x1425dd640
bnet_UniquePtr_dtor_Status_ExtServerStatusResult_HttpResponseInfo LocalCallbackBind::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_Status_ExtServerStatusResult_BSCoreServicesManager(bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSCoreServicesManager_4(*this));
}
}   // namespace ns_bnet_CallbackBind_MakePtr_Status

// @f4 0x1425dd6a0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:121
namespace ns_bnet_Callback_MoveData_CMS {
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

DeleterPtrStub *bnet_Callback_MoveData_CMS(CallbackStub *self)
{
	if (!self->dataSet) {
		DeleterPtrStub local;
		local.deleter = Take(self->owned.deleter);
		local.ptr = Take(self->owned.ptr);
		local.reset();
	}
	return &self->owned;
}
}   // namespace ns_bnet_Callback_MoveData_CMS

// @f4 0x1425dd700  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:121
namespace ns_bnet_Callback_MoveData_Status {
namespace bnet {
class HttpResponseInfo {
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
    uint64_t unka0;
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
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3a0;
    uint64_t unk3a8;
    uint64_t unk3b0;
    uint64_t unk3b8;
    uint64_t unk3c0;
    uint64_t unk3c8;
    uint64_t unk3d0;
    uint64_t unk3d8;
    uint64_t unk3e0;
    uint64_t unk3e8;
    uint64_t unk3f0;
    uint64_t unk3f8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
};
template <class T>
class UniquePtr {
public:
    typedef void (*Deleter)(T*);
    UniquePtr() : m_ptr(0), m_deleter(0) {}
    __forceinline void Take(UniquePtr& o)
    {
        auto takenDeleter = o.m_deleter;
        o.m_deleter = 0;
        m_deleter = takenDeleter;
        auto takenPtr = o.m_ptr;
        o.m_ptr = 0;
        m_ptr = takenPtr;
    }
    ~UniquePtr() {
        if (m_deleter)
            m_deleter(m_ptr);
        m_ptr = 0;
    }
    T* m_ptr;          // 00
    Deleter m_deleter; // 08
};
class BaseCallback {
public:
    virtual ~BaseCallback() {}
    uint64_t m_operationId;   // 08
};
template <class T, class S>
class Callback : public BaseCallback {
public:
    virtual ~Callback() {}
    T&& MoveData();
    bool m_dataSet;     // 10
    T m_data;           // 18
    uint64_t m_error;   // 28
    S m_status;         // 30
};
}

namespace bnet { namespace Status { class ExtServerStatusResult; } }

typedef bnet::UniquePtr<bnet::Status::ExtServerStatusResult> StatusPtr;

// src: PC_PDB_2019 0x1425dd700
template <>
StatusPtr&& bnet::Callback<StatusPtr, bnet::HttpResponseInfo>::MoveData() {
    if (!m_dataSet) {
        StatusPtr kTemp;
        kTemp.Take(m_data);
        if (kTemp.m_deleter)
            kTemp.m_deleter(kTemp.m_ptr);
        kTemp.m_ptr = 0;
    }
    return std::move(m_data);
}
}   // namespace ns_bnet_Callback_MoveData_Status

// @f4 0x1425dd780  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_b868380e {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char std_Func_impl_vftable_lambda_b868380e;
extern void MemoryManager_UpdateInitState(char* scratch, int* flag);
extern void* MemoryManager_Allocate(char* scratch, size_t size, size_t align, size_t hint);

namespace std
{
	__declspec(noreturn) __declspec(dllimport) void _Xbad_alloc();
}

struct FuncImpl
{
	void* vftable;
	void* field08;
	void* field10;

	FuncImpl* std_Func_impl_Copy_lambda_b868380e(FuncImpl* dest);
};

FuncImpl* FuncImpl::std_Func_impl_Copy_lambda_b868380e(FuncImpl* _Where)
{
	if (_Where == 0)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

		_Where = (FuncImpl*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, 0);
		if (_Where == 0)
			std::_Xbad_alloc();
	}

	_Where->vftable = &std_Func_impl_vftable_lambda_b868380e;
	_Where->field08 = this->field08;
	_Where->field10 = this->field10;
	return _Where;
}
}   // namespace ns_std_Func_impl_Copy_lambda_b868380e

// @f4 0x1425dd800  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_d63480f7 {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char std_Func_impl_vftable_lambda_d63480f7;
extern void MemoryManager_UpdateInitState(char* scratch, int* flag);
extern void* MemoryManager_Allocate(char* scratch, size_t size, size_t align, size_t hint);

namespace std
{
	__declspec(noreturn) __declspec(dllimport) void _Xbad_alloc();
}

struct FuncImpl
{
	void* vftable;
	void* field08;
	void* field10;

	FuncImpl* std_Func_impl_Copy_lambda_d63480f7(FuncImpl* dest);
};

FuncImpl* FuncImpl::std_Func_impl_Copy_lambda_d63480f7(FuncImpl* _Where)
{
	if (_Where == 0)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

		_Where = (FuncImpl*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, 0);
		if (_Where == 0)
			std::_Xbad_alloc();
	}

	_Where->vftable = &std_Func_impl_vftable_lambda_d63480f7;
	_Where->field08 = this->field08;
	_Where->field10 = this->field10;
	return _Where;
}
}   // namespace ns_std_Func_impl_Copy_lambda_d63480f7

// @f4 0x1425dd880  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_b868380e {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_b868380e...>, std::allocator<...>, ...>, virtual slot 4:
// _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block through
// the MemoryManager).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }
};

struct Lambdab868380eFuncImpl
{
    virtual Lambdab868380eFuncImpl* _Copy(void* where) = 0;
    virtual Lambdab868380eFuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdab868380eFuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambdab868380eFuncImpl::_Delete_this(bool _Deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_b868380e

// @f4 0x1425dd8e0  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_d63480f7 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_d63480f7...>, std::allocator<...>, ...>, virtual slot 4:
// _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block through
// the MemoryManager).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }
};

struct Lambdad63480f7FuncImpl
{
    virtual Lambdad63480f7FuncImpl* _Copy(void* where) = 0;
    virtual Lambdad63480f7FuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdad63480f7FuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambdad63480f7FuncImpl::_Delete_this(bool _Deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_d63480f7

// @f4 0x1425dd940  VC/functional:239
namespace ns_std_Func_impl_Do_call_lambda_b868380e {
struct BSFixedString
{
	void BSStringT_char_1_DynamicMemoryManagementPol_Set(const char* a_text, void* a_unk);

	BSFixedString& operator=(const char* a_text)
	{
		BSStringT_char_1_DynamicMemoryManagementPol_Set(a_text, 0);
		return *this;
	}

	const char* data;  // 00
};

struct NameResult
{
	void std_Func_impl_Do_call_lambda_b868380e(const uint32_t& a_id, void* a_unused, const char* const& a_name);

	uint64_t       unk00;   // 00
	uint32_t*      idOut;   // 08
	BSFixedString* nameOut; // 10
};

void NameResult::std_Func_impl_Do_call_lambda_b868380e(const uint32_t& _V0, void*, const char* const& _V2)
{
	const char* name = _V2;
	uint32_t id = _V0;
	*idOut = id;
	if (id == 0 && name && name[0] != 0)
		*nameOut = name;
}
}   // namespace ns_std_Func_impl_Do_call_lambda_b868380e

// @f4 0x1425dd970  VC/functional:239
struct Captures {
    void* vtable;
    int* result;
    void** value;
};

// Stores the result code; on success (0) also stores the value it is given.
void std_Func_impl_Do_call_lambda_d63480f7(Captures* captures, const int* code, void* unused, void* const* value)
{
    int result = *code;
    *captures->result = result;
    if (result == 0) {
        *captures->value = *value;
    }
}

// @f4 0x1425dd990  VC/functional:516
class NiRefObject {
public:
    bool std_Func_class_Empty_BSExternalServerStatusInfo();

    void* vtable;
    uint8_t pad8[0x10];
    void* reference;
};

bool NiRefObject::std_Func_class_Empty_BSExternalServerStatusInfo()
{
    return reference == 0;
}

// @f4 0x1425dd9a0  VC/xrefwrap:326
void* std_Callable_base_lambda_b868380e_0_Get_BSCoreServicesManager(void* value)
{
    return value;
}

// @f4 0x1425dd9b0  VC/xrefwrap:321
void* std_Callable_base_lambda_b868380e_0_Get_BSCoreServicesManager_2(void* value)
{
    return value;
}

// @f4 0x1425dd9c0  VC/xrefwrap:326
// Returns its argument unchanged.
void* std_Callable_base_lambda_d63480f7_0_Get_BSCoreServicesManager(void* object)
{
    return object;
}

// @f4 0x1425dd9d0  VC/xrefwrap:321
void* std_Callable_base_lambda_d63480f7_0_Get_BSCoreServicesManager_2(void* value)
{
    return value;
}

// @f4 0x1425dd9e0  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_b868380e {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_b868380e(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_b868380e

// @f4 0x1425dd9f0  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_d63480f7 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_d63480f7(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_d63480f7

// @f4 0x1425dda00  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_b868380e {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char std_Func_impl_vftable_lambda_b868380e;
extern void MemoryManager_UpdateInitState(char* scratch, int* flag);
extern void* MemoryManager_Allocate(char* scratch, size_t size, size_t align, size_t hint);

namespace std
{
	__declspec(noreturn) __declspec(dllimport) void _Xbad_alloc();
}

struct FuncImpl
{
	void* vftable;
	void* field08;
	void* field10;

	FuncImpl* std_Func_impl_Move_lambda_b868380e(FuncImpl* dest);
};

FuncImpl* FuncImpl::std_Func_impl_Move_lambda_b868380e(FuncImpl* _Where)
{
	if (_Where == 0)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

		_Where = (FuncImpl*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, 0);
		if (_Where == 0)
			std::_Xbad_alloc();
	}

	_Where->vftable = &std_Func_impl_vftable_lambda_b868380e;
	_Where->field08 = this->field08;
	_Where->field10 = this->field10;
	return _Where;
}
}   // namespace ns_std_Func_impl_Move_lambda_b868380e

// @f4 0x1425dda80  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_d63480f7 {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char std_Func_impl_vftable_lambda_d63480f7;
extern void MemoryManager_UpdateInitState(char* scratch, int* flag);
extern void* MemoryManager_Allocate(char* scratch, size_t size, size_t align, size_t hint);

namespace std
{
	__declspec(noreturn) __declspec(dllimport) void _Xbad_alloc();
}

struct FuncImpl
{
	void* vftable;
	void* field08;
	void* field10;

	FuncImpl* std_Func_impl_Move_lambda_d63480f7(FuncImpl* dest);
};

FuncImpl* FuncImpl::std_Func_impl_Move_lambda_d63480f7(FuncImpl* _Where)
{
	if (_Where == 0)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

		_Where = (FuncImpl*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, 0);
		if (_Where == 0)
			std::_Xbad_alloc();
	}

	_Where->vftable = &std_Func_impl_vftable_lambda_d63480f7;
	_Where->field08 = this->field08;
	_Where->field10 = this->field10;
	return _Where;
}
}   // namespace ns_std_Func_impl_Move_lambda_d63480f7

// @f4 0x1425ddb00  VC/functional:516
namespace ns_std_Func_class_Resetm_BSExternalServerStatusInfo {
struct Obj;

typedef Obj* (*VFunc_8)(Obj*, Obj*);
typedef void (*VFunc_20)(Obj*, bool);

struct Obj {
    void** vtable;
    uint64_t unk08;
    uint64_t unk10;
    Obj* unk18;
};

extern "C" void std_Func_class_Resetm_BSExternalServerStatusInfo(Obj* self, Obj* _Right)
{
    Obj* src = _Right->unk18;
    if (src == nullptr) {
        self->unk18 = src;
        return;
    }
    if (src == _Right) {
        Obj* result = reinterpret_cast<VFunc_8>(src->vtable[1])(src, self);
        self->unk18 = result;
        Obj* p = _Right->unk18;
        if (p != nullptr) {
            bool flag = (p != _Right);
            reinterpret_cast<VFunc_20>(p->vtable[4])(p, flag);
            _Right->unk18 = nullptr;
        }
        return;
    }
    self->unk18 = src;
    _Right->unk18 = nullptr;
}
}   // namespace ns_std_Func_class_Resetm_BSExternalServerStatusInfo

// @f4 0x1425ddb80  VC/functional:239
// src: reasoned name

extern unsigned char lambda_b868380e_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_b868380e()
{
    return lambda_b868380e_RTTI_Type_Descriptor;
}

// @f4 0x1425ddb90  VC/functional:239
// src: reasoned name

extern unsigned char lambda_d63480f7_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_d63480f7()
{
    return lambda_d63480f7_RTTI_Type_Descriptor;
}

// @f4 0x1425ddba0  VC/xmemory0:590
namespace ns_std_allocator_allocate_lambda_b868380e {
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
extern "C" void MemoryManager_UpdateInitState(MemoryManager* mm, int* state);
static inline void* Alloc32(size_t n) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(n * 32, 0, false);
}
void* std_allocator_allocate_lambda_b868380e(void* self, size_t _Count) {
    void* ptr = 0;
    if (_Count) {
        if (_Count > 0x7ffffffffffffffULL || (ptr = Alloc32(_Count)) == 0) {
            std::_Xbad_alloc();
        }
    }
    return ptr;
}
}   // namespace ns_std_allocator_allocate_lambda_b868380e

// @f4 0x1425ddc10  VC/xmemory0:590
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
extern "C" void MemoryManager_UpdateInitState(MemoryManager* mm, int* state);
static inline void* Alloc32(size_t n) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(n * 32, 0, false);
}
void* std_allocator_allocate_BSExternalServerStatusInfo(void* self, size_t count) {
    void* ptr = 0;
    if (count) {
        if (count > 0x7ffffffffffffffULL || (ptr = Alloc32(count)) == 0) {
            std::_Xbad_alloc();
        }
    }
    return ptr;
}

// @f4 0x1425ddce0  VC/xmemory0:585
namespace ns_std_allocator_deallocate_lambda_b868380e {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_lambda_b868380e(void*, void* _Ptr)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, _Ptr, false);
}
}   // namespace ns_std_allocator_deallocate_lambda_b868380e

// @f4 0x1425ddd20  VC/xmemory0:585
namespace ns_std_allocator_deallocate_lambda_d63480f7 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_lambda_d63480f7(void*, void* _Ptr)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, _Ptr, false);
}
}   // namespace ns_std_allocator_deallocate_lambda_d63480f7

// @f4 0x1425dddc0  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:196
namespace ns_bnet_UniquePtr_reset_Callback_FixedVector_CMS {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_Callback_FixedVector_CMS(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_reset_Callback_FixedVector_CMS

// @f4 0x1425dde00  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:196
namespace ns_bnet_UniquePtr_reset_Status_ExtServerStatusResult_HttpResponseInfo {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_Status_ExtServerStatusResult_HttpResponseInfo(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_reset_Status_ExtServerStatusResult_HttpResponseInfo

// @f4 0x1425dde40  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:196
namespace ns_bnet_UniquePtr_reset_CMS_BSCoreServicesManager {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_CMS_BSCoreServicesManager(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_reset_CMS_BSCoreServicesManager

// @f4 0x1425dde80  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:196
namespace ns_bnet_UniquePtr_reset_Status_ExtServerStatusResult_BSCoreServicesManager {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_Status_ExtServerStatusResult_BSCoreServicesManager(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_reset_Status_ExtServerStatusResult_BSCoreServicesManager

// @f4 0x1425ddec0  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:196
namespace ns_bnet_UniquePtr_reset_FixedVector_CMS {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_FixedVector_CMS(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_reset_FixedVector_CMS

// @f4 0x1425ddf00  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:196
namespace ns_bnet_UniquePtr_bnet_Status_ExtServerStatusResult_reset {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_bnet_Status_ExtServerStatusResult_reset(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_bnet_Status_ExtServerStatusResult_reset

// @f4 0x1425df4a0
namespace ns_std_shared_ptr_bnet_InternalUser_dtor {
struct RefCounted
{
    virtual void unknown000();
    virtual void unknown008();
    long refCount;
    long weakCount;
};

struct RefHolder
{
    uint8_t unknown000[8];
    RefCounted* object;
};

void std_shared_ptr_bnet_InternalUser_dtor(RefHolder* holder)
{
    RefCounted* object = holder->object;
    if (object != NULL)
    {
        if (_InterlockedDecrement(&object->refCount) == 0)
        {
            object->unknown000();
            if (_InterlockedDecrement(&object->weakCount) == 0)
                object->unknown008();
        }
    }
}
}   // namespace ns_std_shared_ptr_bnet_InternalUser_dtor

// @f4 0x1425dfff0
namespace ns_std_Ptr_base_bnet_InternalUser_Decref {
struct RefCounted
{
    virtual void unknown000();
    virtual void unknown008();
    long refCount;
    long weakCount;
};

struct RefHolder
{
    uint8_t unknown000[8];
    RefCounted* object;
};

void std_Ptr_base_bnet_InternalUser_Decref(RefHolder* holder)
{
    RefCounted* object = holder->object;
    if (object != NULL)
    {
        if (_InterlockedDecrement(&object->refCount) == 0)
        {
            object->unknown000();
            if (_InterlockedDecrement(&object->weakCount) == 0)
                object->unknown008();
        }
    }
}
}   // namespace ns_std_Ptr_base_bnet_InternalUser_Decref

// @f4 0x1425e0030
namespace ns_std_Ref_count_base_Decref {
struct RefCounted {
    virtual void FUN_0000();
    virtual void FUN_0008();
    volatile long refCount08;
    volatile long refCount0c;
};

extern "C" void std_Ref_count_base_Decref(RefCounted* self)
{
    if (_InterlockedDecrement(&self->refCount08) == 0) {
        self->FUN_0000();
        if (_InterlockedDecrement(&self->refCount0c) == 0) {
            self->FUN_0008();
        }
    }
}
}   // namespace ns_std_Ref_count_base_Decref

// @f4 0x142b42f90  bscore/bscoremath.h:46
namespace ns_init_DEG_10_BSCoreServicesManager {
extern float DEG_1_BSCoreServicesManager;
extern float real_41200000;
extern float DEG_10_BSCoreServicesManager;

void init_DEG_10_BSCoreServicesManager()
{
	DEG_10_BSCoreServicesManager = real_41200000 * DEG_1_BSCoreServicesManager;
}
}   // namespace ns_init_DEG_10_BSCoreServicesManager

// @f4 0x142b42fb0  bscore/bscoremath.h:53
extern float DEG_1_BSCoreServicesManager;
extern float real_42f00000;
extern float DEG_120_BSCoreServicesManager;

void init_DEG_120_BSCoreServicesManager()
{
	DEG_120_BSCoreServicesManager = real_42f00000 * DEG_1_BSCoreServicesManager;
}

// @f4 0x142b42fd0  bscore/bscoremath.h:54
namespace ns_init_DEG_135_BSCoreServicesManager {
extern float DEG_1_BSCoreServicesManager;
extern float real_43070000;
extern float DEG_135_BSCoreServicesManager;

void init_DEG_135_BSCoreServicesManager()
{
	DEG_135_BSCoreServicesManager = real_43070000 * DEG_1_BSCoreServicesManager;
}
}   // namespace ns_init_DEG_135_BSCoreServicesManager

// @f4 0x142b42ff0  bscore/bscoremath.h:55
namespace ns_init_DEG_150_BSCoreServicesManager {
extern float DEG_1_BSCoreServicesManager;
extern float real_43160000;
extern float DEG_150_BSCoreServicesManager;

void init_DEG_150_BSCoreServicesManager()
{
	DEG_150_BSCoreServicesManager = real_43160000 * DEG_1_BSCoreServicesManager;
}
}   // namespace ns_init_DEG_150_BSCoreServicesManager

// @f4 0x142b43010  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BSCoreServicesManager {
extern float DEG_1_BSCoreServicesManager;
extern float real_41700000;
extern float DEG_15_BSCoreServicesManager;

void init_DEG_15_BSCoreServicesManager()
{
	DEG_15_BSCoreServicesManager = real_41700000 * DEG_1_BSCoreServicesManager;
}
}   // namespace ns_init_DEG_15_BSCoreServicesManager

// @f4 0x142b43030  bscore/bscoremath.h:56
extern float DEG_1_BSCoreServicesManager;
extern float real_43340000;
extern float DEG_180_BSCoreServicesManager;

void init_DEG_180_BSCoreServicesManager()
{
	DEG_180_BSCoreServicesManager = real_43340000 * DEG_1_BSCoreServicesManager;
}

// @f4 0x142b43050  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BSCoreServicesManager {
extern float DEG_TO_RAD_BSCoreServicesManager;
extern float DEG_1_BSCoreServicesManager;

void init_DEG_1_BSCoreServicesManager()
{
    DEG_1_BSCoreServicesManager = DEG_TO_RAD_BSCoreServicesManager;
}
}   // namespace ns_init_DEG_1_BSCoreServicesManager

// @f4 0x142b43070  bscore/bscoremath.h:57
namespace ns_init_DEG_270_BSCoreServicesManager {
extern float DEG_1_BSCoreServicesManager;
extern float real_43870000;
extern float DEG_270_BSCoreServicesManager;

void init_DEG_270_BSCoreServicesManager()
{
	DEG_270_BSCoreServicesManager = real_43870000 * DEG_1_BSCoreServicesManager;
}
}   // namespace ns_init_DEG_270_BSCoreServicesManager

// @f4 0x142b43090  bscore/bscoremath.h:48
namespace ns_init_DEG_30_BSCoreServicesManager {
extern float DEG_1_BSCoreServicesManager;
extern float real_41f00000;
extern float DEG_30_BSCoreServicesManager;

void init_DEG_30_BSCoreServicesManager()
{
	DEG_30_BSCoreServicesManager = real_41f00000 * DEG_1_BSCoreServicesManager;
}
}   // namespace ns_init_DEG_30_BSCoreServicesManager

// @f4 0x142b430b0  bscore/bscoremath.h:58
extern float DEG_1_BSCoreServicesManager;
extern float real_43b40000;
extern float DEG_360_BSCoreServicesManager;

void init_DEG_360_BSCoreServicesManager()
{
	DEG_360_BSCoreServicesManager = real_43b40000 * DEG_1_BSCoreServicesManager;
}

// @f4 0x142b430d0  bscore/bscoremath.h:49
namespace ns_init_DEG_45_BSCoreServicesManager {
extern float DEG_1_BSCoreServicesManager;
extern float real_42340000;
extern float DEG_45_BSCoreServicesManager;

void init_DEG_45_BSCoreServicesManager()
{
	DEG_45_BSCoreServicesManager = real_42340000 * DEG_1_BSCoreServicesManager;
}
}   // namespace ns_init_DEG_45_BSCoreServicesManager

// @f4 0x142b430f0  bscore/bscoremath.h:45
namespace ns_init_DEG_5_BSCoreServicesManager {
extern float DEG_1_BSCoreServicesManager;
extern float real_40a00000;
extern float DEG_5_BSCoreServicesManager;

void init_DEG_5_BSCoreServicesManager()
{
	DEG_5_BSCoreServicesManager = real_40a00000 * DEG_1_BSCoreServicesManager;
}
}   // namespace ns_init_DEG_5_BSCoreServicesManager

// @f4 0x142b43110  bscore/bscoremath.h:50
namespace ns_init_DEG_60_BSCoreServicesManager {
extern float DEG_1_BSCoreServicesManager;
extern float real_42700000;
extern float DEG_60_BSCoreServicesManager;

void init_DEG_60_BSCoreServicesManager()
{
	DEG_60_BSCoreServicesManager = real_42700000 * DEG_1_BSCoreServicesManager;
}
}   // namespace ns_init_DEG_60_BSCoreServicesManager

// @f4 0x142b43130  bscore/bscoremath.h:51
extern float DEG_1_BSCoreServicesManager;
extern float real_42960000;
extern float DEG_75_BSCoreServicesManager;

void init_DEG_75_BSCoreServicesManager()
{
	DEG_75_BSCoreServicesManager = real_42960000 * DEG_1_BSCoreServicesManager;
}

// @f4 0x142b43150  bscore/bscoremath.h:52
namespace ns_init_DEG_90_BSCoreServicesManager {
extern float DEG_1_BSCoreServicesManager;
extern float real_42b40000;
extern float DEG_90_BSCoreServicesManager;

void init_DEG_90_BSCoreServicesManager()
{
	DEG_90_BSCoreServicesManager = real_42b40000 * DEG_1_BSCoreServicesManager;
}
}   // namespace ns_init_DEG_90_BSCoreServicesManager

// @f4 0x142b43170
namespace ns_init_DEG_90_3 {
void atexit_DEG_90_5();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_DEG_90_5);
}
}   // namespace ns_init_DEG_90_3

// @f4 0x142b43180
namespace ns_init_DEG_90_4 {
void atexit_DEG_90_6();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_DEG_90_6);
}
}   // namespace ns_init_DEG_90_4

// @f4 0x142b43190
void atexit_std_Error_objects_int_System_object_7();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_7);
}

// @f4 0x142b431a0
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_6 {
extern void* std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_6()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_6

// @f4 0x142b431b0
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_6 {
extern void* std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_6()
{
    std_num_put_id_wchar_t = 0;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_6

// @f4 0x142b431c0
extern unsigned char bnet_impl_Memory_s_allocator[];
void bnet_Allocator_ctor_2(void*);

void bnet_Allocator_ctor_caller()
{
    bnet_Allocator_ctor_2(bnet_impl_Memory_s_allocator);
}

// @f4 0x142b431d0
void atexit_std_Error_objects_int_Generic_object_5();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_5);
}

// @f4 0x142b431e0
namespace ns_init_std_Error_objects_int_Iostream_object_5 {
void atexit_std_Error_objects_int_Iostream_object_5();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_5);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_5

// @f4 0x142b431f0
namespace ns_init_std_Error_objects_int_System_object_7 {
void atexit_std_Error_objects_int_System_object_8();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_8);
}
}   // namespace ns_init_std_Error_objects_int_System_object_7

// @f4 0x142b43200
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_7 {
extern void* std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_7()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_7

// @f4 0x142b43210
extern void* std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_7()
{
    std_num_put_id_wchar_t = 0;
}

// @f4 0x142b43220
namespace ns_init_std_Error_objects_int_Generic_object_6 {
void atexit_std_Error_objects_int_Generic_object_6();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_6);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_6

// @f4 0x142b43230
namespace ns_init_std_Error_objects_int_Iostream_object_6 {
void atexit_std_Error_objects_int_Iostream_object_6();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_6);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_6

// @f4 0x142b43240
namespace ns_init_std_Error_objects_int_System_object_8 {
void atexit_std_Error_objects_int_System_object_9();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_std_Error_objects_int_System_object()
{
    atexit_atonexit(atexit_std_Error_objects_int_System_object_9);
}
}   // namespace ns_init_std_Error_objects_int_System_object_8

// @f4 0x142b43250
extern void* std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_8()
{
    std_num_put_id_char = 0;
}

// @f4 0x142b43260
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_8 {
extern void* std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_8()
{
    std_num_put_id_wchar_t = 0;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_8

// @f4 0x142b43270
namespace ns_init_std_Error_objects_int_Generic_object_7 {
void atexit_std_Error_objects_int_Generic_object_7();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_7);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_7

// @f4 0x142b43280
namespace ns_init_std_Error_objects_int_Iostream_object_7 {
void atexit_std_Error_objects_int_Iostream_object_7();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_7);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_7

// @f4 0x142c04c00
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Generic_object;

void atexit_DEG_90_5()
{
    std_Error_objects_int_Generic_object = &std_error_category_vftable;
}

// @f4 0x142c04c10
namespace ns_atexit_DEG_90_6 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Iostream_object;

void atexit_DEG_90_6()
{
    std_Error_objects_int_Iostream_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_DEG_90_6

// @f4 0x142c04c20
namespace ns_atexit_std_Error_objects_int_System_object_7 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_System_object;

void atexit_std_Error_objects_int_System_object_7()
{
    std_Error_objects_int_System_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_System_object_7

// @f4 0x142c04c30
namespace ns_atexit_std_Error_objects_int_Generic_object_5 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Generic_object;

void atexit_std_Error_objects_int_Generic_object_5()
{
    std_Error_objects_int_Generic_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Generic_object_5

// @f4 0x142c04c40
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Iostream_object;

void atexit_std_Error_objects_int_Iostream_object_5()
{
    std_Error_objects_int_Iostream_object = &std_error_category_vftable;
}

// @f4 0x142c04c50
namespace ns_atexit_std_Error_objects_int_System_object_8 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_System_object;

void atexit_std_Error_objects_int_System_object_8()
{
    std_Error_objects_int_System_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_System_object_8

// @f4 0x142c04c60
namespace ns_atexit_std_Error_objects_int_Generic_object_6 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Generic_object;

void atexit_std_Error_objects_int_Generic_object_6()
{
    std_Error_objects_int_Generic_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Generic_object_6

// @f4 0x142c04c70
namespace ns_atexit_std_Error_objects_int_Iostream_object_6 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Iostream_object;

void atexit_std_Error_objects_int_Iostream_object_6()
{
    std_Error_objects_int_Iostream_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Iostream_object_6

// @f4 0x142c04c80
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_System_object;

void atexit_std_Error_objects_int_System_object_9()
{
    std_Error_objects_int_System_object = &std_error_category_vftable;
}

// @f4 0x142c04c90
namespace ns_atexit_std_Error_objects_int_Generic_object_7 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Generic_object;

void atexit_std_Error_objects_int_Generic_object_7()
{
    std_Error_objects_int_Generic_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Generic_object_7

// @f4 0x142c04ca0
namespace ns_atexit_std_Error_objects_int_Iostream_object_7 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Iostream_object;

void atexit_std_Error_objects_int_Iostream_object_7()
{
    std_Error_objects_int_Iostream_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Iostream_object_7
