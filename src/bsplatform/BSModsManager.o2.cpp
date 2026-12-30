// Functions of bsplatform/BSModsManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <functional>
#include <algorithm>
#include <cstring>
#include <cstdint>
#include <vector>
#include <intrin.h>
#include <atomic>
#include <xutility>
#include <stdexcept>
#include <type_traits>
#include <new>
#include <string.h>
#include <utility>
#include <stdarg.h>
#include <string>
#include <wchar.h>
#include <stdio.h>
#include <assert.h>
#include <ctype.h>
#include <windows.h>
#include "Setting.h"
#include <stdlib.h>
#include "shared/CallbackMove.h"
#include "shared/CallbackSlot.h"
#include "shared/DeleterPtrStub.h"
#include "shared/SettingLifetime.h"
#include "shared/bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor.h"
#include "shared/NonscalarPtrIteratorTag.h"

// @f4 0x142592060  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/FixedString.h:78
namespace ns_bnet_impl_FixedString_64_1_1_bnet_impl_StdAllocator_char_operator_assign_BSModsManager {
// The C++ runtime's container base, as the game's DLL runtime exports it (iterator debugging off: no state).
namespace std
{
	struct _Container_base0
	{
		__declspec(dllimport) void _Orphan_all();
	};
}

// A byte vector laid out as the runtime's vector: first, last, end of storage.
struct ByteVector : std::_Container_base0
{
	char* m_first;  // 00
	char* m_last;   // 08
	char* m_end;    // 10

	void clear()
	{
		_Orphan_all();
		m_last = m_first;
	}
};

// A read position in the buffer: a byte pointer with an assignment.
struct ByteCursor
{
	char* m_ptr;  // 00

	ByteCursor& operator=(char* a_ptr)
	{
		m_ptr = a_ptr;
		return *this;
	}
};

// A byte buffer: the vector, a read position and a flag after it.
struct ByteBuffer
{
	ByteVector m_data;  // 00
	ByteCursor m_cursor; // 18
	bool m_flag;                  // 20

	ByteBuffer& bnet_impl_FixedString_64_1_1_bnet_impl_StdAllocator_char_operator_assign_BSModsManager(const char* a_string);
	void bnet_impl_detail_FixedString_Append_char_64(const char* a_string);
};

// Assignment from text: no cursor, flag clear, the vector emptied, then the text appended (bnet_impl_detail_FixedString_Append_char_64); returns
// *this.
ByteBuffer& ByteBuffer::bnet_impl_FixedString_64_1_1_bnet_impl_StdAllocator_char_operator_assign_BSModsManager(const char* ptr)
{
	m_cursor = 0;
	m_flag = false;
	m_data.clear();
	bnet_impl_detail_FixedString_Append_char_64(ptr);
	return *this;
}
}   // namespace ns_bnet_impl_FixedString_64_1_1_bnet_impl_StdAllocator_char_operator_assign_BSModsManager

// @f4 0x1425920b0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/FixedString.h:78
namespace ns_bnet_impl_FixedString_operator_assign_128_BSModsManager {
// The C++ runtime's container base, as the game's DLL runtime exports it (iterator debugging off: no state).
namespace std
{
	struct _Container_base0
	{
		__declspec(dllimport) void _Orphan_all();
	};
}

// A byte vector laid out as the runtime's vector: first, last, end of storage.
struct ByteVector : std::_Container_base0
{
	char* m_first;  // 00
	char* m_last;   // 08
	char* m_end;    // 10

	void clear()
	{
		_Orphan_all();
		m_last = m_first;
	}
};

// A read position in the buffer: a byte pointer with an assignment.
struct ByteCursor
{
	char* m_ptr;  // 00

	ByteCursor& operator=(char* a_ptr)
	{
		m_ptr = a_ptr;
		return *this;
	}
};

// A byte buffer: the vector, a read position and a flag after it.
struct ByteBuffer
{
	ByteVector m_data;  // 00
	ByteCursor m_cursor; // 18
	bool m_flag;                  // 20

	ByteBuffer& bnet_impl_FixedString_operator_assign_BSModsManager(const char* a_string);
	void bnet_impl_detail_FixedString_Append_char_128(const char* a_string);
};

// Assignment from text: no cursor, flag clear, the vector emptied, then the text appended (bnet_impl_detail_FixedString_Append_char_128); returns
// *this.
ByteBuffer& ByteBuffer::bnet_impl_FixedString_operator_assign_BSModsManager(const char* ptr)
{
	m_cursor = 0;
	m_flag = false;
	m_data.clear();
	bnet_impl_detail_FixedString_Append_char_128(ptr);
	return *this;
}
}   // namespace ns_bnet_impl_FixedString_operator_assign_128_BSModsManager

// @f4 0x142592100  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/detail/FixedString.h:146
namespace ns_bnet_impl_detail_FixedString_operator_assign_char_10_BSModsManager {
// The C++ runtime's container base, as the game's DLL runtime exports it (iterator debugging off: no state).
namespace std
{
	struct _Container_base0
	{
		__declspec(dllimport) void _Orphan_all();
	};
}

// A byte vector laid out as the runtime's vector: first, last, end of storage.
struct ByteVector : std::_Container_base0
{
	char* m_first;  // 00
	char* m_last;   // 08
	char* m_end;    // 10

	void clear()
	{
		_Orphan_all();
		m_last = m_first;
	}
};

// A read position in the buffer: a byte pointer with an assignment.
struct ByteCursor
{
	char* m_ptr;  // 00

	ByteCursor& operator=(char* a_ptr)
	{
		m_ptr = a_ptr;
		return *this;
	}
};

// A byte buffer: the vector, a read position and a flag after it.
struct ByteBuffer
{
	ByteVector m_data;  // 00
	ByteCursor m_cursor; // 18
	bool m_flag;                  // 20

	ByteBuffer& bnet_impl_detail_FixedString_operator_assign_char_10_BSModsManager(const char* a_string);
	void bnet_impl_detail_FixedString_Append_char_10(const char* a_string);
};

// Assignment from text: no cursor, flag clear, the vector emptied, then the text appended (bnet_impl_detail_FixedString_Append_char_10); returns
// *this.
ByteBuffer& ByteBuffer::bnet_impl_detail_FixedString_operator_assign_char_10_BSModsManager(const char* other)
{
	m_cursor = 0;
	m_flag = false;
	m_data.clear();
	bnet_impl_detail_FixedString_Append_char_10(other);
	return *this;
}
}   // namespace ns_bnet_impl_detail_FixedString_operator_assign_char_10_BSModsManager

// @f4 0x142592150  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/detail/FixedString.h:146
namespace ns_bnet_impl_detail_FixedString_operator_assign_char_256 {
// The C++ runtime's container base, as the game's DLL runtime exports it (iterator debugging off: no state).
namespace std
{
	struct _Container_base0
	{
		__declspec(dllimport) void _Orphan_all();
	};
}

// A byte vector laid out as the runtime's vector: first, last, end of storage.
struct ByteVector : std::_Container_base0
{
	char* m_first;  // 00
	char* m_last;   // 08
	char* m_end;    // 10

	void clear()
	{
		_Orphan_all();
		m_last = m_first;
	}
};

// A read position in the buffer: a byte pointer with an assignment.
struct ByteCursor
{
	char* m_ptr;  // 00

	ByteCursor& operator=(char* a_ptr)
	{
		m_ptr = a_ptr;
		return *this;
	}
};

// A byte buffer: the vector, a read position and a flag after it.
struct ByteBuffer
{
	ByteVector m_data;  // 00
	ByteCursor m_cursor; // 18
	bool m_flag;                  // 20

	ByteBuffer& bnet_impl_detail_FixedString_operator_assign_char_256(const char* a_string);
	void bnet_impl_detail_FixedString_Append_char_256(const char* a_string);
};

// Assignment from text: no cursor, flag clear, the vector emptied, then the text appended (bnet_impl_detail_FixedString_Append_char_256); returns
// *this.
ByteBuffer& ByteBuffer::bnet_impl_detail_FixedString_operator_assign_char_256(const char* other)
{
	m_cursor = 0;
	m_flag = false;
	m_data.clear();
	bnet_impl_detail_FixedString_Append_char_256(other);
	return *this;
}
}   // namespace ns_bnet_impl_detail_FixedString_operator_assign_char_256

// @f4 0x1425921a0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/detail/FixedString.h:146
namespace ns_bnet_impl_detail_FixedString_operator_assign_char_512_BSModsManager {
// The game's STL orphaning hook, declared with its import name so the call goes through the IAT.
namespace std {
struct _Container_base0 {
    __declspec(dllimport) void _Orphan_all();
};
}  // namespace std

// Appends a C string to the collection's text.  // src: callee at 0x142594780
void bnet_impl_detail_FixedString_Append_char_512_1_0(void* self, const char* text);

// Collection with its array at the front and a trailing count and dirty flag.
struct bnet_impl_detail_FixedString_operator_assign_char_512_1_0_T : std::_Container_base0 {
    void* first;    // 0x00
    void* last;     // 0x08
    void* end;      // 0x10
    size_t count;   // 0x18
    bool dirty;     // 0x20
};

// Clears the collection and appends the supplied text.  // src: reasoned name from callee and field layout
bnet_impl_detail_FixedString_operator_assign_char_512_1_0_T* bnet_impl_detail_FixedString_operator_assign_char_512_1_0(bnet_impl_detail_FixedString_operator_assign_char_512_1_0_T* self, const char* other) {
    size_t* countOut = &self->count;
    *countOut = 0;
    self->dirty = false;
    self->_Orphan_all();
    self->last = self->first;
    bnet_impl_detail_FixedString_Append_char_512_1_0(self, other);
    return self;
}
}   // namespace ns_bnet_impl_detail_FixedString_operator_assign_char_512_BSModsManager

// @f4 0x1425921f0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/detail/FixedString.h:146
namespace ns_bnet_impl_detail_FixedString_operator_assign_char_64_BSModsManager {
// The C++ runtime's container base, as the game's DLL runtime exports it (iterator debugging off: no state).
namespace std
{
	struct _Container_base0
	{
		__declspec(dllimport) void _Orphan_all();
	};
}

// A byte vector laid out as the runtime's vector: first, last, end of storage.
struct ByteVector : std::_Container_base0
{
	char* m_first;  // 00
	char* m_last;   // 08
	char* m_end;    // 10

	void clear()
	{
		_Orphan_all();
		m_last = m_first;
	}
};

// A read position in the buffer: a byte pointer with an assignment.
struct ByteCursor
{
	char* m_ptr;  // 00

	ByteCursor& operator=(char* a_ptr)
	{
		m_ptr = a_ptr;
		return *this;
	}
};

// A byte buffer: the vector, a read position and a flag after it.
struct ByteBuffer
{
	ByteVector m_data;  // 00
	ByteCursor m_cursor; // 18
	bool m_flag;                  // 20

	ByteBuffer& bnet_impl_detail_FixedString_operator_assign_char_64_BSModsManager(const char* a_string);
	void bnet_impl_detail_FixedString_Append_char_64(const char* a_string);
};

// Assignment from text: no cursor, flag clear, the vector emptied, then the text appended (bnet_impl_detail_FixedString_Append_char_64); returns
// *this.
ByteBuffer& ByteBuffer::bnet_impl_detail_FixedString_operator_assign_char_64_BSModsManager(const char* other)
{
	m_cursor = 0;
	m_flag = false;
	m_data.clear();
	bnet_impl_detail_FixedString_Append_char_64(other);
	return *this;
}
}   // namespace ns_bnet_impl_detail_FixedString_operator_assign_char_64_BSModsManager

// @f4 0x142592240  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/detail/FixedString.h:146
namespace ns_bnet_impl_detail_FixedString_operator_assign_char_128_BSModsManager {
// The C++ runtime's container base, as the game's DLL runtime exports it (iterator debugging off: no state).
namespace std
{
	struct _Container_base0
	{
		__declspec(dllimport) void _Orphan_all();
	};
}

// A byte vector laid out as the runtime's vector: first, last, end of storage.
struct ByteVector : std::_Container_base0
{
	char* m_first;  // 00
	char* m_last;   // 08
	char* m_end;    // 10

	void clear()
	{
		_Orphan_all();
		m_last = m_first;
	}
};

// A read position in the buffer: a byte pointer with an assignment.
struct ByteCursor
{
	char* m_ptr;  // 00

	ByteCursor& operator=(char* a_ptr)
	{
		m_ptr = a_ptr;
		return *this;
	}
};

// A byte buffer: the vector, a read position and a flag after it.
struct ByteBuffer
{
	ByteVector m_data;  // 00
	ByteCursor m_cursor; // 18
	bool m_flag;                  // 20

	ByteBuffer& bnet_impl_detail_FixedString_operator_assign_char_128_BSModsManager(const char* a_string);
	void bnet_impl_detail_FixedString_Append_char_128(const char* a_string);
};

// Assignment from text: no cursor, flag clear, the vector emptied, then the text appended (bnet_impl_detail_FixedString_Append_char_128); returns
// *this.
ByteBuffer& ByteBuffer::bnet_impl_detail_FixedString_operator_assign_char_128_BSModsManager(const char* other)
{
	m_cursor = 0;
	m_flag = false;
	m_data.clear();
	bnet_impl_detail_FixedString_Append_char_128(other);
	return *this;
}
}   // namespace ns_bnet_impl_detail_FixedString_operator_assign_char_128_BSModsManager

// @f4 0x142592290  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:212
namespace ns_bnet_UniquePtr_operator_assign_10_16 {
typedef void (*ReleaseFunc)(void*);

struct Handle
{
    void* object;
    ReleaseFunc release;
};

Handle* bnet_UniquePtr_operator_assign(Handle* left, Handle* other)
{
    ReleaseFunc oldRightRelease = other->release;
    ReleaseFunc oldLeftRelease = left->release;
    left->release = oldRightRelease;

    void* oldRightObject = other->object;
    other->release = oldLeftRelease;
    void* oldLeftObject = left->object;
    left->object = oldRightObject;
    other->object = oldLeftObject;

    if (other->release != NULL)
        other->release(other->object);

    other->object = NULL;

    return left;
}
}   // namespace ns_bnet_UniquePtr_operator_assign_10_16

// @f4 0x142592300  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:212
namespace ns_bnet_UniquePtr_operator_assign_UgcContent {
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
}   // namespace ns_bnet_UniquePtr_operator_assign_UgcContent

// @f4 0x142592370  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:212
namespace ns_bnet_UniquePtr_bnet_FileChunk_operator_assign {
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
}   // namespace ns_bnet_UniquePtr_bnet_FileChunk_operator_assign

// @f4 0x1425923e0  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:212
// An owned data pointer together with the routine that frees it.  src: reasoned from code
struct Owned {
    void* data;
    void (*release)(void*);
};

// Give the first object the second object's contents and free the first object's old data.  src: reasoned from code
Owned& takeOver(Owned& a, Owned& b) {
    void (*oldRelease)(void*) = a.release;
    a.release = b.release;
    b.release = oldRelease;
    void* oldData = a.data;
    a.data = b.data;
    b.data = oldData;
    if (b.release) {
        b.release(b.data);
        b.data = nullptr;
        return a;
    }
    b.data = nullptr;
    return a;
}

// @f4 0x142592450  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:212
namespace ns_bnet_UniquePtr_bnet_UgcContent_operator_assign {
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
}   // namespace ns_bnet_UniquePtr_bnet_UgcContent_operator_assign

// @f4 0x1425924c0  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:212
namespace ns_bnet_UniquePtr_bnet_UgcCreationResult_operator_assign {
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
}   // namespace ns_bnet_UniquePtr_bnet_UgcCreationResult_operator_assign

// @f4 0x142592530  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:212
namespace ns_bnet_UniquePtr_bnet_UgcListCategoriesResult_operator_assign {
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
}   // namespace ns_bnet_UniquePtr_bnet_UgcListCategoriesResult_operator_assign

// @f4 0x1425925a0  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:212
struct CompletionContext
{
    typedef void (*Cleanup)(void* context);

    void* context;
    Cleanup cleanup;

    CompletionContext& bnet_UniquePtr_bnet_UgcPagedContentListResult_operator_assign(CompletionContext&& incoming);
};

CompletionContext& CompletionContext::bnet_UniquePtr_bnet_UgcPagedContentListResult_operator_assign(CompletionContext&& incoming)
{
    Cleanup previousCleanup = cleanup;
    cleanup = incoming.cleanup;
    void* nextContext = incoming.context;
    incoming.cleanup = previousCleanup;
    void* previousContext = context;
    context = nextContext;
    Cleanup release = incoming.cleanup;
    incoming.context = previousContext;
    if (release)
        release(previousContext);
    incoming.context = 0;
    return *this;
}

// @f4 0x142592610  VC/Memory:1517
namespace ns_std_unique_ptr_operator_assign_uchar {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager*, uint32_t*) throw();

struct Holder
{
    void* data;

    Holder* std_unique_ptr_operator_assign_uchar(Holder* other);
};

Holder* Holder::std_unique_ptr_operator_assign_uchar(Holder* _Right)
{
    if (this != _Right)
    {
        void* incoming = _Right->data;
        _Right->data = 0;
        void* old = data;
        if (incoming != old)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Instance_cbuffer.Deallocate(old, false);
            data = incoming;
        }
    }
    return this;
}
}   // namespace ns_std_unique_ptr_operator_assign_uchar

// @f4 0x142592690  VC/Memory:1381
namespace ns_std_unique_ptr_BSStorage_std_default_delete_BSStorage_operator_assign_BSModsManager {
struct BSStorage {
    virtual void* ScalarDtor(uint32_t flags) = 0;
};

struct Ptr {
    BSStorage* p;

    // src: reasoned name
    Ptr* __fastcall MoveAssign(Ptr* rhs);
};

Ptr* __fastcall Ptr::MoveAssign(Ptr* _Right) {
    if (this != _Right) {
        BSStorage* np = _Right->p;
        _Right->p = 0;
        BSStorage* cur = p;
        if (np != cur) {
            if (cur) {
                cur->ScalarDtor(1);
            }
            p = np;
        }
    }
    return this;
}
}   // namespace ns_std_unique_ptr_BSStorage_std_default_delete_BSStorage_operator_assign_BSModsManager

// @f4 0x1425926e0  VC/vector:803
namespace ns_std_vector_char_bnet_impl_StdAllocator_char_operator_assign {
extern "C" void* imp_Orphan_all_Container_base0_std_QEAAXXZ;
extern "C" void* imp_Swap_all_Container_base0_std_QEAAXAEAU12_Z;
extern "C" void* bnet_impl_detail_ToValue_ctor_helper;

struct Container {
    void* first;
    void* last;
    void* end;
};

extern "C" Container* std_vector_char_bnet_impl_StdAllocator_char_operator_assign(Container* self, Container* _Right)
{
    if (self != _Right) {
        if (self->first != nullptr) {
            reinterpret_cast<void(*)(Container*)>(imp_Orphan_all_Container_base0_std_QEAAXXZ)(self);
            reinterpret_cast<void(*)(void*)>(bnet_impl_detail_ToValue_ctor_helper)(self->first);
            self->first = nullptr;
            self->last = nullptr;
            self->end = nullptr;
        }
        reinterpret_cast<void(*)(Container*, Container*)>(imp_Swap_all_Container_base0_std_QEAAXAEAU12_Z)(self, _Right);
        self->first = _Right->first;
        self->last = _Right->last;
        self->end = _Right->end;
        _Right->first = nullptr;
        _Right->last = nullptr;
        _Right->end = nullptr;
    }
    return self;
}
}   // namespace ns_std_vector_char_bnet_impl_StdAllocator_char_operator_assign

// @f4 0x142592a20  VC/functional:516
namespace ns_std_Func_class_operator_call_BSStringT {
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

void std_Func_class_operator_call_BSStringT(char* apThis, int _Vx0, void* _Vx1)
{
	Virtual3* pImpl = *reinterpret_cast<Virtual3**>(apThis + 0x18);
	if (!pImpl)
		std::_Xbad_function_call();
	pImpl->_Do_call(&_Vx0, &_Vx1);
}
}   // namespace ns_std_Func_class_operator_call_BSStringT

// @f4 0x142592a60  VC/functional:516
namespace ns_std_Func_class_operator_call_BSTArray_BSUserContent {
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

void std_Func_class_operator_call_BSTArray_BSUserContent(char* apThis, int _Vx0, void* _Vx1)
{
	Virtual3* pImpl = *reinterpret_cast<Virtual3**>(apThis + 0x18);
	if (!pImpl)
		std::_Xbad_function_call();
	pImpl->_Do_call(&_Vx0, &_Vx1);
}
}   // namespace ns_std_Func_class_operator_call_BSTArray_BSUserContent

// @f4 0x142592aa0  VC/functional:516
namespace ns_std_Func_class_operator_call_BSPlatform_BSUserContent {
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

void std_Func_class_operator_call_BSPlatform_BSUserContent(char* apThis, int _Vx0, void* _Vx1)
{
	Virtual3* pImpl = *reinterpret_cast<Virtual3**>(apThis + 0x18);
	if (!pImpl)
		std::_Xbad_function_call();
	pImpl->_Do_call(&_Vx0, &_Vx1);
}
}   // namespace ns_std_Func_class_operator_call_BSPlatform_BSUserContent

// @f4 0x142592ae0  VC/functional:516
// The callable behind a std::function: slot 2 invokes it with each argument by reference.
struct Callable
{
    virtual void unk00();
    virtual void unk01();
    virtual void Invoke(uint32_t& a, void*& b, void*& c); // slot 2
};

struct Function
{
    void std_Func_class_operator_call_BSModsManager(uint32_t a, void* b, void* c);

    uint8_t             unk00[0x18];
    Callable* impl; // 0x18
};

// std::function call operator: throws bad_function_call when empty.
void Function::std_Func_class_operator_call_BSModsManager(uint32_t a, void* b, void* c)
{
    if (!impl)
    {
        std::_Xbad_function_call();
    }
    impl->Invoke(a, b, c);
}

// @f4 0x142592b20  VC/functional:516
namespace ns_std_Func_class_operator_call_BSPlatform_BNetResult {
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

void std_Func_class_operator_call_BSPlatform_BNetResult(char* apThis, int _Vx0, void* _Vx1)
{
	Virtual3* pImpl = *reinterpret_cast<Virtual3**>(apThis + 0x18);
	if (!pImpl)
		std::_Xbad_function_call();
	pImpl->_Do_call(&_Vx0, &_Vx1);
}
}   // namespace ns_std_Func_class_operator_call_BSPlatform_BNetResult

// @f4 0x142592b60  VC/functional:1269
namespace ns_std_Pmf_wrap_operator_call_BSStringT_char_1_DynamicMemoryManagementPol {
struct CallbackContext;
struct RequestData;
struct CallbackData;
struct CallbackResult;
struct CompletionData;

struct Callback
{
    typedef void (*Handler)(CallbackContext*, uint32_t, const RequestData*,
                            const CallbackData*, CallbackResult*, const CompletionData*);
    Handler invoke;
};

void std_Pmf_wrap_operator_call_BSStringT_char_1_DynamicMemoryManagementPol(const Callback* callback, CallbackContext* _Pfnobj, uint32_t _V0,
                   const RequestData* _V1, const CallbackData* _V2,
                   CallbackResult* _V3, const CompletionData* _V4)
{
    callback->invoke(_Pfnobj, _V0, _V1, _V2, _V3, _V4);
}
}   // namespace ns_std_Pmf_wrap_operator_call_BSStringT_char_1_DynamicMemoryManagementPol

// @f4 0x142592bb0  VC/functional:1269
extern "C" void std_Pmf_wrap_operator_call_BSTArray_BSUserContent(void* self, void* _Pfnobj, uint32_t _V0, void* _V1, void* _V2, void* _V3, void* _V4)
{
    typedef void (*Fn)(void*, uint32_t, void*, void*, void*, void*);
    Fn fn = *reinterpret_cast<Fn*>(self);
    fn(_Pfnobj, _V0, _V1, _V2, _V3, _V4);
}

// @f4 0x142592c00  VC/functional:1269
typedef void (*std_Pmf_wrap_operator_call_BSModsManager_BSUserContent_Function)(void* first, uint32_t second, void* third, void* fourth, void* fifth, void* sixth);

struct std_Pmf_wrap_operator_call_BSModsManager_BSUserContent_Callable {
    std_Pmf_wrap_operator_call_BSModsManager_BSUserContent_Function function;
};

// Invokes the stored function with the arguments, dropping the callable itself.
void std_Pmf_wrap_operator_call_BSModsManager_BSUserContent(std_Pmf_wrap_operator_call_BSModsManager_BSUserContent_Callable* callable, void* first, uint32_t second, void* third, void* fourth, void* fifth, void* sixth)
{
    callable->function(first, second, third, fourth, fifth, sixth);
}

// @f4 0x142592c50  VC/functional:1269
struct Dispatcher
{
    void (*invoke)(void* context, uint32_t value, void* data, void* extra);
};

void std_Pmf_wrap_operator_call_BSModsManager(Dispatcher* object, void* context, uint32_t value, void* data, void* extra)
{
    object->invoke(context, value, data, extra);
}

// @f4 0x142592c80  VC/functional:1269
struct DispatchObject
{
    void (*handler)(void* target, int index, void* arg4, void* arg5, void* arg6);
};

void std_Pmf_wrap_operator_call_BSModsManager_char(DispatchObject* self, void* target, int index, void* _V1, void* _V2, void* _V3)
{
    self->handler(target, index, _V1, _V2, _V3);
}

// @f4 0x142592cc0  VC/functional:1269
namespace ns_std_Pmf_wrap_operator_call_char_BSStringT_1_DynamicMemoryManagementPol {
// Holds a callback invoked with the six arguments following the holder pointer.
struct Callback {
    void* fn;
};

// Forwards args 2-7 of the call to the callback stored at offset 0 of the holder.
int std_Pmf_wrap_operator_call_char_BSStringT_1_DynamicMemoryManagementPol(Callback* self, void* _Pfnobj, int _V0, void* _V1,
                  void* _V2, void* _V3, void* _V4) {
    typedef int (*Fn)(void* _Pfnobj, int _V0, void* _V1, void* _V2, void* _V3, void* _V4);
    return ((Fn)self->fn)(_Pfnobj, _V0, _V1, _V2, _V3, _V4);
}
}   // namespace ns_std_Pmf_wrap_operator_call_char_BSStringT_1_DynamicMemoryManagementPol

// @f4 0x142592d90
namespace ns_BSPlatform_BSAsyncRequest_scalar_deleting_dtor_BSModsManager {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSPlatform_BSAsyncRequest_dtor_BSModsManager(void*, int);

void* BSPlatform_BSAsyncRequest_scalar_deleting_dtor_BSModsManager(void* apArg1, int apArg2)
{
    BSPlatform_BSAsyncRequest_dtor_BSModsManager(apArg1, apArg2);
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
}   // namespace ns_BSPlatform_BSAsyncRequest_scalar_deleting_dtor_BSModsManager

// @f4 0x142592df0
namespace ns_BSPlatform_BSAsyncRequest_scalar_deleting_dtor_BSStringT {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSPlatform_BSAsyncRequest_dtor_BSStringT(void*, int);

void* BSPlatform_BSAsyncRequest_scalar_deleting_dtor_BSStringT(void* apArg1, int apArg2)
{
    BSPlatform_BSAsyncRequest_dtor_BSStringT(apArg1, apArg2);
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
}   // namespace ns_BSPlatform_BSAsyncRequest_scalar_deleting_dtor_BSStringT

// @f4 0x142592e50
namespace ns_BSPlatform_BSAsyncRequest_scalar_deleting_dtor_BSTArray_BSUserContent {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSPlatform_BSAsyncRequest_dtor_BSTArray_BSUserContent(void*, int);

void* BSPlatform_BSAsyncRequest_scalar_deleting_dtor_BSTArray_BSUserContent(void* apArg1, int apArg2)
{
    BSPlatform_BSAsyncRequest_dtor_BSTArray_BSUserContent(apArg1, apArg2);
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
}   // namespace ns_BSPlatform_BSAsyncRequest_scalar_deleting_dtor_BSTArray_BSUserContent

// @f4 0x142592eb0
namespace ns_BSPlatform_BSAsyncRequest_scalar_deleting_dtor_BSUserContent {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSPlatform_BSAsyncRequest_dtor_BSUserContent(void*, int);

void* BSPlatform_BSAsyncRequest_scalar_deleting_dtor_BSUserContent(void* apArg1, int apArg2)
{
    BSPlatform_BSAsyncRequest_dtor_BSUserContent(apArg1, apArg2);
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
}   // namespace ns_BSPlatform_BSAsyncRequest_scalar_deleting_dtor_BSUserContent

// @f4 0x142592f10
namespace ns_BSPlatform_BSAsyncRequest_scalar_deleting_dtor_char {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSPlatform_BSAsyncRequest_dtor_char(void*, int);

void* BSPlatform_BSAsyncRequest_scalar_deleting_dtor_char(void* apArg1, int apArg2)
{
    BSPlatform_BSAsyncRequest_dtor_char(apArg1, apArg2);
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
}   // namespace ns_BSPlatform_BSAsyncRequest_scalar_deleting_dtor_char

// @f4 0x142592f70
namespace ns_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_scalar_deleting_dtor {
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t      MemoryManager_Instance_uiinitFence; // 2 once the heap is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned); // frees a block

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

namespace bnet
{
    // src: RTTI
    class BaseCallback
    {
    public:
        virtual ~BaseCallback() {}

        BaseCallback* bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_scalar_deleting_dtor(uint32_t flags);
    };

    // Deleting destructor: runs the destructor and frees the callback when bit 0 is set.
    BaseCallback* BaseCallback::bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_scalar_deleting_dtor(uint32_t flags)
    {
        this->BaseCallback::~BaseCallback();
        if (flags & 1)
        {
            MemoryManager_Deallocate(&MemoryManager::GetSingleton(), this, false);
        }
        return this;
    }
}
}   // namespace ns_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_scalar_deleting_dtor

// @f4 0x142594070  sdk/bethesdanet/bnet-sdk-cpp/include/ugc/UgcEditInfo.h:293
namespace ns_bnet_UgcEditInfo_AddCategory {
namespace std
{
	struct _Container_base0
	{
		__declspec(dllimport) void _Orphan_all();
	};
}

extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

// The heap half of the string: frees its block when anything after it fails.
struct CharBlock_std_vector_char_bnet_impl_StdAllocator_char_dtor_BSModsManager : std::_Container_base0
{
    CharBlock_std_vector_char_bnet_impl_StdAllocator_char_dtor_BSModsManager() : m_begin(0), m_end(0), m_limit(0) {}
    ~CharBlock_std_vector_char_bnet_impl_StdAllocator_char_dtor_BSModsManager()
    {
        if (m_begin)
        {
            _Orphan_all();
            bnet_impl_detail_ToValue_ctor_helper(m_begin);
        }
    }
    void Clear()
    {
        _Orphan_all();
        m_end = m_begin;
    }

    char* m_begin;
    char* m_end;
    char* m_limit;
};

namespace bnet
{
	enum LoggerSeverity
	{
		kSeverityError = 4
	};

	class BdkMemoryLogT;

	struct Logger
	{
		template <class T>
		static void Log(LoggerSeverity a_severity, const char* a_tag, ...);
	};

namespace _impl
{
template <class T>
class StdAllocator
{
public:
    StdAllocator() {}
};
}
}

struct LoggerState
{
	int unk00;
	int unk04;
};

extern void* bnet_Logger_s_logFct;
extern const char str_FixedString_Warning_s_Add_BNET_FIXED_STR[];
extern LoggerState bnet_Logger_s_minSeverity;
unsigned long long bnet_impl_StringUtil_CodePointLength_char(const char* a_text);
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

namespace bnet
{
namespace _impl
{
namespace _detail
{
template <class C, int N, int A, int B, class Alloc>
class FixedString
{
public:
    CharBlock_std_vector_char_bnet_impl_StdAllocator_char_dtor_BSModsManager m_block;
    unsigned long long m_length;
    C m_buffer[N];

    FixedString(const C* apData) : m_length(0)
    {
        m_buffer[0] = 0;
        m_block.Clear();
        if (apData == 0) {
            if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity.unk00 <= 4 && bnet_Logger_s_minSeverity.unk04 >= 0)
                bnet::Logger::Log<bnet::BdkMemoryLogT>(bnet::kSeverityError, str_FixedString_Warning_s_Add_BNET_FIXED_STR, "Appending FixedString with nullptr");
        } else {
            Append(apData, bnet_impl_StringUtil_CodePointLength_char(apData));
        }
    }

    ~FixedString() {}

private:
    void Append(const C* apData, size_t auiCount);
};
}

template <int N, int A, int B, class Alloc>
class FixedString : public _detail::FixedString<char, N, A, B, Alloc>
{
public:
    FixedString(const char* apData) : _detail::FixedString<char, N, A, B, Alloc>(apData) {}
    ~FixedString() {}
};

template <class T, int N, int A, class Alloc>
class FixedVector
{
public:
    char* m_first;
    char* m_last;
    char* m_end;
    unsigned __int64 m_size;
    unsigned char m_buffer[N * sizeof(T)];

    void push_back(T&& arValue);
};
}

class UgcEditInfo
{
public:
    _impl::FixedString<128, 1, 1, _impl::StdAllocator<char> > m_title;
    bool m_titleSet;
    _impl::FixedString<512, 1, 0, _impl::StdAllocator<char> > m_description;
    bool m_descriptionSet;
    _impl::FixedVector<_impl::FixedString<64, 1, 1, _impl::StdAllocator<char> >, 40, 1, _impl::StdAllocator<_impl::FixedString<64, 1, 1, _impl::StdAllocator<char> > > > m_categories;
    bool m_categoriesSet;

    void AddCategory(const char* category);
};
}

void bnet::UgcEditInfo::AddCategory(const char* category)
{
    m_categories.push_back(_impl::FixedString<64, 1, 1, _impl::StdAllocator<char> >(category));
    m_categoriesSet = true;
}
}   // namespace ns_bnet_UgcEditInfo_AddCategory

// @f4 0x142594150  sdk/bethesdanet/bnet-sdk-cpp/include/ugc/detail/UgcFilterInfo.h:144
namespace ns_bnet_detail_UgcFilterInfo_AddCategory {
namespace std
{
struct _Container_base0
{
    __declspec(dllimport) void _Orphan_all();
};
}

extern void (*bnet_impl_detail_ToValue_ctor_helper)(char*);

// The heap half of the string: frees its block when anything after it fails.
struct CharBlock_std_vector_char_bnet_impl_StdAllocator_char_dtor_BSModsManager : std::_Container_base0
{
    CharBlock_std_vector_char_bnet_impl_StdAllocator_char_dtor_BSModsManager() : m_begin(0), m_end(0), m_limit(0) {}
    ~CharBlock_std_vector_char_bnet_impl_StdAllocator_char_dtor_BSModsManager()
    {
        if (m_begin)
        {
            _Orphan_all();
            bnet_impl_detail_ToValue_ctor_helper(m_begin);
        }
    }
    void Clear()
    {
        _Orphan_all();
        m_end = m_begin;
    }

    char* m_begin;
    char* m_end;
    char* m_limit;
};

namespace bnet
{
namespace _impl
{
template<class T> class StdAllocator;
namespace _detail
{
// Layout from Append (0x142594c00): heap vector at 0x00, length at 0x18, inline text at 0x20.
// Field names, Assign and ClearBuffer are inferred names.
template<class Char, int Capacity, bool AllowOverflow, bool NullTerminate, class Allocator>
class FixedString
{
public:
    FixedString() : m_length(0)
    {
        m_buffer[0] = 0;
        m_block.Clear();
    }

    ~FixedString() {}

    void Assign(const Char* value)
    {
        m_length = 0;
        m_buffer[0] = 0;
        m_block.Clear();
        Append(value);
    }

private:
    void Append(const Char* value);

    CharBlock_std_vector_char_bnet_impl_StdAllocator_char_dtor_BSModsManager m_block;
    size_t m_length;          // characters in m_buffer (Append keeps it)
    Char m_buffer[Capacity];  // inline text, used while m_limit == m_begin
};
}

template<int Capacity, bool AllowOverflow, bool NullTerminate, class Allocator>
class FixedString : public _detail::FixedString<char, Capacity, AllowOverflow, NullTerminate, Allocator>
{
};

template<class T, int N, bool B, class A>
class FixedVector
{
public:
    bool UsesHeap() const { return pFirst != pLast; }
    T& back() { return UsesHeap() ? pFirst[uiSize - 1] : ((T*)aStorage)[uiSize - 1]; }

    void push_back(T&& arValue);

    T* pFirst;
    T* pLast;
    T* pEnd;
    uint64_t uiSize;
    char aStorage[N * sizeof(T)];   // inline storage for the first N items
};
}

namespace _detail
{
class UgcFilterInfo
{
public:
    void AddCategory(const char* category);

private:
    typedef _impl::FixedString<64, true, true, _impl::StdAllocator<char> > Category;
    typedef _impl::FixedVector<Category, 40, true, _impl::StdAllocator<Category> > Categories;

    _impl::FixedString<256, true, true, _impl::StdAllocator<char> > m_searchText;
    Categories m_categories;
};

// src: PC_PDB_2019 0x142594150
void UgcFilterInfo::AddCategory(const char* category)
{
    m_categories.push_back(Category());
    m_categories.back().Assign(category);
}
}
}
}   // namespace ns_bnet_detail_UgcFilterInfo_AddCategory

// @f4 0x142594230  sdk/bethesdanet/bnet-sdk-cpp/include/ugc/UgcEditInfo.h:155
namespace ns_bnet_UgcEditInfo_AddPublicPlatform {
struct ArrayList
{
    uint8_t* begin;
    uint8_t* end;
    uint8_t* capacity;
    union
    {
        uint64_t count;
        struct
        {
            uint32_t countLow;
            uint32_t slots[11];
        } storage;
    };
};

struct UgcEditInfo
{
    uint8_t unk00[0x1fa8];
    ArrayList list;
    uint8_t changed;
    void AddPublicPlatform(uint32_t value);
};

void bnet_impl_FixedVector_CopyStaticToDynamic_Platform_10(ArrayList* list, uint64_t count);
void std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_push_back_BSModsManager_2(ArrayList* list, uint32_t* value);

void UgcEditInfo::AddPublicPlatform(uint32_t platform)
{
    ArrayList* list = &this->list;

    if (list->begin == list->end)
    {
        uint64_t index = list->count + 1;
        if (index > 10)
            bnet_impl_FixedVector_CopyStaticToDynamic_Platform_10(list, index);
        else
        {
            uint32_t* slot = &list->storage.slots[index];
            if (slot != 0)
                *slot = platform;
            ++list->count;
            changed = 1;
            return;
        }
    }

    std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_push_back_BSModsManager_2(list, &platform);
    list->count = (list->end - list->begin) >> 2;
    changed = 1;
}
}   // namespace ns_bnet_UgcEditInfo_AddPublicPlatform

// @f4 0x1425942c0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/detail/FixedString.h:562
namespace ns_bnet_impl_detail_FixedString_Append_char_10 {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char str_FixedString_Warning_s_Add_BNET_FIXED_STR[];
void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* file, const char* msg);
size_t bnet_impl_StringUtil_CodePointLength_char(const char* str);
void bnet_impl_detail_FixedString_Append_10_uint64(void* self, const char* src, size_t count);
}

void bnet_impl_detail_FixedString_Append_char_10(void* self, const char* pSrc) {
    if (!pSrc) {
        if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
            bnet_Logger_Log_bnet_BdkMemoryLogT(4, str_FixedString_Warning_s_Add_BNET_FIXED_STR, "Appending FixedString with nullptr");
        }
        return;
    }
    size_t len = bnet_impl_StringUtil_CodePointLength_char(pSrc);
    bnet_impl_detail_FixedString_Append_10_uint64(self, pSrc, len);
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_char_10

// @f4 0x142594330  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/detail/FixedString.h:573
namespace ns_bnet_impl_detail_FixedString_Append_10_uint64 {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char str_FixedString_Warning_s_Add_BNET_FIXED_STR[];
extern const char str_FixedString_size_exceeded_original_capac[];
void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* file, const char* msg);
void std_vector_char_bnet_impl_StdAllocator_char_resize(void* self, size_t newCap);
}

static inline void LogMsg(const char* msg) {
    if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
        bnet_Logger_Log_bnet_BdkMemoryLogT(4, str_FixedString_Warning_s_Add_BNET_FIXED_STR, msg);
    }
}

static inline const size_t& MinSize(const size_t& a, const size_t& b) {
    return (b < a) ? b : a;
}

class FixedString {
public:
    size_t GetCapacity() const {
        size_t diff = static_cast<size_t>(heapEnd - heapStart);
        return diff ? (diff - 1) : 9;
    }

    void bnet_impl_detail_FixedString_Append_10_uint64(const char* src, size_t count);

    char* heapStart;
    uint64_t unk08;
    char* heapEnd;
    size_t length;
    char inlineBuf[16];
};

void FixedString::bnet_impl_detail_FixedString_Append_10_uint64(const char* src, size_t count) {
    if (src) {
        if (count) {
            size_t newLen = length + count;
            bool isHeap = (heapEnd - heapStart) != 0;
            if (isHeap || newLen > GetCapacity()) {
                std_vector_char_bnet_impl_StdAllocator_char_resize(this, newLen + 1);
                if (!isHeap) {
                    LogMsg(str_FixedString_size_exceeded_original_capac);
                    memcpy(heapStart, inlineBuf, length + 1);
                    inlineBuf[0] = '\0';
                }
                memcpy(heapStart + length, src, count);
                heapStart[newLen] = '\0';
                length = newLen;
            } else {
                if (GetCapacity() < newLen) {
                    LogMsg("Source is bigger than available space on buffer");
                }
                size_t avail = GetCapacity() - length;
                size_t toCopy = MinSize(avail, count);
                memcpy(inlineBuf + length, src, toCopy);
                length += toCopy;
                inlineBuf[length] = '\0';
            }
        }
    } else if (count) {
        LogMsg("Appending FixedString with nullptr");
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_10_uint64

// @f4 0x142594520  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/detail/FixedString.h:562
namespace ns_bnet_impl_detail_FixedString_Append_char_256 {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char str_FixedString_Warning_s_Add_BNET_FIXED_STR[];
void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* file, const char* msg);
size_t bnet_impl_StringUtil_CodePointLength_char(const char* str);
void bnet_impl_detail_FixedString_Append_256_uint64(void* self, const char* src, size_t count);
}

void bnet_impl_detail_FixedString_Append_char_256(void* self, const char* pSrc) {
    if (!pSrc) {
        if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
            bnet_Logger_Log_bnet_BdkMemoryLogT(4, str_FixedString_Warning_s_Add_BNET_FIXED_STR, "Appending FixedString with nullptr");
        }
        return;
    }
    size_t len = bnet_impl_StringUtil_CodePointLength_char(pSrc);
    bnet_impl_detail_FixedString_Append_256_uint64(self, pSrc, len);
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_char_256

// @f4 0x142594590  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/detail/FixedString.h:573
namespace ns_bnet_impl_detail_FixedString_Append_256_uint64 {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char str_FixedString_Warning_s_Add_BNET_FIXED_STR[];
extern const char str_FixedString_size_exceeded_original_capac[];
void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* file, const char* msg);
void std_vector_char_bnet_impl_StdAllocator_char_resize(void* self, size_t newCap);
}

static inline void LogMsg(const char* msg) {
    if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
        bnet_Logger_Log_bnet_BdkMemoryLogT(4, str_FixedString_Warning_s_Add_BNET_FIXED_STR, msg);
    }
}

static inline const size_t& MinSize(const size_t& a, const size_t& b) {
    return (b < a) ? b : a;
}

class FixedString {
public:
    size_t GetCapacity() const {
        size_t diff = static_cast<size_t>(heapEnd - heapStart);
        return diff ? (diff - 1) : 255;
    }

    void bnet_impl_detail_FixedString_Append_256_uint64(const char* src, size_t count);

    char* heapStart;
    uint64_t unk08;
    char* heapEnd;
    size_t length;
    char inlineBuf[256];
};

void FixedString::bnet_impl_detail_FixedString_Append_256_uint64(const char* src, size_t count) {
    if (src) {
        if (count) {
            size_t newLen = length + count;
            bool isHeap = (heapEnd - heapStart) != 0;
            if (isHeap || newLen > GetCapacity()) {
                std_vector_char_bnet_impl_StdAllocator_char_resize(this, newLen + 1);
                if (!isHeap) {
                    LogMsg(str_FixedString_size_exceeded_original_capac);
                    memcpy(heapStart, inlineBuf, length + 1);
                    inlineBuf[0] = '\0';
                }
                memcpy(heapStart + length, src, count);
                heapStart[newLen] = '\0';
                length = newLen;
            } else {
                if (GetCapacity() < newLen) {
                    LogMsg("Source is bigger than available space on buffer");
                }
                size_t avail = GetCapacity() - length;
                size_t toCopy = MinSize(avail, count);
                memcpy(inlineBuf + length, src, toCopy);
                length += toCopy;
                inlineBuf[length] = '\0';
            }
        }
    } else if (count) {
        LogMsg("Appending FixedString with nullptr");
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_256_uint64

// @f4 0x142594780  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/detail/FixedString.h:562
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char str_FixedString_Warning_s_Add_BNET_FIXED_STR[];
void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* file, const char* msg);
size_t bnet_impl_StringUtil_CodePointLength_char(const char* str);
void bnet_impl_detail_FixedString_Append_char_512_1(void* self, const char* src, size_t count);
}

void bnet_impl_detail_FixedString_Append_char_512_1_0(void* self, const char* src) {
    if (!src) {
        if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
            bnet_Logger_Log_bnet_BdkMemoryLogT(4, str_FixedString_Warning_s_Add_BNET_FIXED_STR, "Appending FixedString with nullptr");
        }
        return;
    }
    size_t len = bnet_impl_StringUtil_CodePointLength_char(src);
    bnet_impl_detail_FixedString_Append_char_512_1(self, src, len);
}

// @f4 0x142594930  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/detail/FixedString.h:562
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char str_FixedString_Warning_s_Add_BNET_FIXED_STR[];
void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* file, const char* msg);
size_t bnet_impl_StringUtil_CodePointLength_char(const char* str);
void bnet_impl_detail_FixedString_Append_50_uint64(void* self, const char* src, size_t count);
}

void bnet_impl_detail_FixedString_Append_char_50(void* self, const char* src) {
    if (!src) {
        if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
            bnet_Logger_Log_bnet_BdkMemoryLogT(4, str_FixedString_Warning_s_Add_BNET_FIXED_STR, "Appending FixedString with nullptr");
        }
        return;
    }
    size_t len = bnet_impl_StringUtil_CodePointLength_char(src);
    bnet_impl_detail_FixedString_Append_50_uint64(self, src, len);
}

// @f4 0x1425949a0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/detail/FixedString.h:573
namespace ns_bnet_impl_detail_FixedString_Append_50_uint64 {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char str_FixedString_Warning_s_Add_BNET_FIXED_STR[];
extern const char str_FixedString_size_exceeded_original_capac[];
void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* file, const char* msg);
void std_vector_char_bnet_impl_StdAllocator_char_resize(void* self, size_t newCap);
}

static inline void LogMsg(const char* msg) {
    if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
        bnet_Logger_Log_bnet_BdkMemoryLogT(4, str_FixedString_Warning_s_Add_BNET_FIXED_STR, msg);
    }
}

static inline const size_t& MinSize(const size_t& a, const size_t& b) {
    return (b < a) ? b : a;
}

class FixedString {
public:
    size_t GetCapacity() const {
        size_t diff = static_cast<size_t>(heapEnd - heapStart);
        return diff ? (diff - 1) : 49;
    }

    void bnet_impl_detail_FixedString_Append_50_uint64(const char* src, size_t count);

    char* heapStart;
    uint64_t unk08;
    char* heapEnd;
    size_t length;
    char inlineBuf[50];
};

void FixedString::bnet_impl_detail_FixedString_Append_50_uint64(const char* src, size_t count) {
    if (src) {
        if (count) {
            size_t newLen = length + count;
            bool isHeap = (heapEnd - heapStart) != 0;
            if (isHeap || newLen > GetCapacity()) {
                std_vector_char_bnet_impl_StdAllocator_char_resize(this, newLen + 1);
                if (!isHeap) {
                    LogMsg(str_FixedString_size_exceeded_original_capac);
                    memcpy(heapStart, inlineBuf, length + 1);
                    inlineBuf[0] = '\0';
                }
                memcpy(heapStart + length, src, count);
                heapStart[newLen] = '\0';
                length = newLen;
            } else {
                if (GetCapacity() < newLen) {
                    LogMsg("Source is bigger than available space on buffer");
                }
                size_t avail = GetCapacity() - length;
                size_t toCopy = MinSize(avail, count);
                memcpy(inlineBuf + length, src, toCopy);
                length += toCopy;
                inlineBuf[length] = '\0';
            }
        }
    } else if (count) {
        LogMsg("Appending FixedString with nullptr");
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_50_uint64

// @f4 0x142594b90  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/detail/FixedString.h:562
namespace ns_bnet_impl_detail_FixedString_Append_char_64 {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char str_FixedString_Warning_s_Add_BNET_FIXED_STR[];
void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* file, const char* msg);
size_t bnet_impl_StringUtil_CodePointLength_char(const char* str);
void bnet_impl_detail_FixedString_Append_64_uint64(void* self, const char* src, size_t count);
}

void bnet_impl_detail_FixedString_Append_char_64(void* self, const char* pSrc) {
    if (!pSrc) {
        if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
            bnet_Logger_Log_bnet_BdkMemoryLogT(4, str_FixedString_Warning_s_Add_BNET_FIXED_STR, "Appending FixedString with nullptr");
        }
        return;
    }
    size_t len = bnet_impl_StringUtil_CodePointLength_char(pSrc);
    bnet_impl_detail_FixedString_Append_64_uint64(self, pSrc, len);
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_char_64

// @f4 0x142594c00  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/detail/FixedString.h:573
namespace ns_bnet_impl_detail_FixedString_Append_64_uint64 {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char str_FixedString_Warning_s_Add_BNET_FIXED_STR[];
extern const char str_FixedString_size_exceeded_original_capac[];
void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* file, const char* msg);
void std_vector_char_bnet_impl_StdAllocator_char_resize(void* self, size_t newCap);
}

static inline void LogMsg(const char* msg) {
    if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
        bnet_Logger_Log_bnet_BdkMemoryLogT(4, str_FixedString_Warning_s_Add_BNET_FIXED_STR, msg);
    }
}

static inline const size_t& MinSize(const size_t& a, const size_t& b) {
    return (b < a) ? b : a;
}

class FixedString {
public:
    size_t GetCapacity() const {
        size_t diff = static_cast<size_t>(heapEnd - heapStart);
        return diff ? (diff - 1) : 63;
    }

    void bnet_impl_detail_FixedString_Append_64_uint64(const char* src, size_t count);

    char* heapStart;
    uint64_t unk08;
    char* heapEnd;
    size_t length;
    char inlineBuf[64];
};

void FixedString::bnet_impl_detail_FixedString_Append_64_uint64(const char* src, size_t count) {
    if (src) {
        if (count) {
            size_t newLen = length + count;
            bool isHeap = (heapEnd - heapStart) != 0;
            if (isHeap || newLen > GetCapacity()) {
                std_vector_char_bnet_impl_StdAllocator_char_resize(this, newLen + 1);
                if (!isHeap) {
                    LogMsg(str_FixedString_size_exceeded_original_capac);
                    memcpy(heapStart, inlineBuf, length + 1);
                    inlineBuf[0] = '\0';
                }
                memcpy(heapStart + length, src, count);
                heapStart[newLen] = '\0';
                length = newLen;
            } else {
                if (GetCapacity() < newLen) {
                    LogMsg("Source is bigger than available space on buffer");
                }
                size_t avail = GetCapacity() - length;
                size_t toCopy = MinSize(avail, count);
                memcpy(inlineBuf + length, src, toCopy);
                length += toCopy;
                inlineBuf[length] = '\0';
            }
        }
    } else if (count) {
        LogMsg("Appending FixedString with nullptr");
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_64_uint64

// @f4 0x142594df0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/detail/FixedString.h:562
namespace ns_bnet_impl_detail_FixedString_Append_char_128 {
struct FixedString;
struct StringLog;
extern StringLog* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char str_FixedString_Warning_s_Add_BNET_FIXED_STR[];

size_t bnet_impl_StringUtil_CodePointLength_char(const char* text);
void bnet_impl_detail_FixedString_Append_128_uint64(FixedString* destination, const char* text, size_t length);
void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* category, const char* message, ...);

void bnet_impl_detail_FixedString_Append_char_128(FixedString* destination, const char* pSrc)
{
    if (!pSrc)
    {
        if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0)
            bnet_Logger_Log_bnet_BdkMemoryLogT(4, str_FixedString_Warning_s_Add_BNET_FIXED_STR, "Appending FixedString with nullptr");
    }
    else
    {
        const size_t length = bnet_impl_StringUtil_CodePointLength_char(pSrc);
        bnet_impl_detail_FixedString_Append_128_uint64(destination, pSrc, length);
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_char_128

// @f4 0x142594e60  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/detail/FixedString.h:573
namespace ns_bnet_impl_detail_FixedString_Append_128_uint64 {
extern "C" {
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char str_FixedString_Warning_s_Add_BNET_FIXED_STR[];
extern const char str_FixedString_size_exceeded_original_capac[];
void bnet_Logger_Log_bnet_BdkMemoryLogT(int32_t level, const char* file, const char* msg);
void std_vector_char_bnet_impl_StdAllocator_char_resize(void* self, size_t newCap);
}

static inline void LogMsg(const char* msg) {
    if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0) {
        bnet_Logger_Log_bnet_BdkMemoryLogT(4, str_FixedString_Warning_s_Add_BNET_FIXED_STR, msg);
    }
}

static inline const size_t& MinSize(const size_t& a, const size_t& b) {
    return (b < a) ? b : a;
}

class FixedString {
public:
    size_t GetCapacity() const {
        size_t diff = static_cast<size_t>(heapEnd - heapStart);
        return diff ? (diff - 1) : 127;
    }

    void bnet_impl_detail_FixedString_Append_128_uint64(const char* src, size_t count);

    char* heapStart;
    uint64_t unk08;
    char* heapEnd;
    size_t length;
    char inlineBuf[128];
};

void FixedString::bnet_impl_detail_FixedString_Append_128_uint64(const char* src, size_t count) {
    if (src) {
        if (count) {
            size_t newLen = length + count;
            bool isHeap = (heapEnd - heapStart) != 0;
            if (isHeap || newLen > GetCapacity()) {
                std_vector_char_bnet_impl_StdAllocator_char_resize(this, newLen + 1);
                if (!isHeap) {
                    LogMsg(str_FixedString_size_exceeded_original_capac);
                    memcpy(heapStart, inlineBuf, length + 1);
                    inlineBuf[0] = '\0';
                }
                memcpy(heapStart + length, src, count);
                heapStart[newLen] = '\0';
                length = newLen;
            } else {
                if (GetCapacity() < newLen) {
                    LogMsg("Source is bigger than available space on buffer");
                }
                size_t avail = GetCapacity() - length;
                size_t toCopy = MinSize(avail, count);
                memcpy(inlineBuf + length, src, toCopy);
                length += toCopy;
                inlineBuf[length] = '\0';
            }
        }
    } else if (count) {
        LogMsg("Appending FixedString with nullptr");
    }
}
}   // namespace ns_bnet_impl_detail_FixedString_Append_128_uint64

// @f4 0x1425951d0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:112
namespace ns_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_BaseClone {
// src: PC_PDB_2019 0x1425951d0

namespace bnet_std {
    struct void_t {};
}

namespace bnet {

class HttpResponseInfo {
    uint8_t pad[0x428];
};

class BNetError {
    uint8_t pad[8];
};

template <class T>
class UniquePtr {
public:
    typedef void (*Deleter)(void*);

    template <class U>
    UniquePtr(UniquePtr<U>&& other)
        : m_ptr(other.m_ptr)
        , m_deleter(other.m_deleter) {
        other.m_ptr = nullptr;
        other.m_deleter = nullptr;
    }

    ~UniquePtr() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
    }

    T* m_ptr;
    Deleter m_deleter;
};

class BaseCallback {
public:
    virtual ~BaseCallback();
    virtual void Slot1();
    virtual UniquePtr<BaseCallback> BaseClone() const = 0;
    virtual void Slot3();
};

template <class T, class U>
class Callback : public BaseCallback {
public:
    virtual UniquePtr<BaseCallback> BaseClone() const;
    virtual UniquePtr<Callback<T, U>> Clone() const = 0;

    uint64_t m_operationId;
    bool m_dataSet;
    T m_data;
    BNetError m_error;
    U m_status;
};

template <class T, class U>
UniquePtr<BaseCallback> Callback<T, U>::BaseClone() const {
    return Clone();
}

template UniquePtr<BaseCallback> Callback<bnet_std::void_t, HttpResponseInfo>::BaseClone() const;

} // namespace bnet
}   // namespace ns_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_BaseClone

// @f4 0x142595240  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:112
namespace ns_bnet_Callback_BaseClone_10_16 {
// src: PC_PDB_2019 0x142595240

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
}   // namespace ns_bnet_Callback_BaseClone_10_16

// @f4 0x1425952b0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:112
namespace ns_bnet_Callback_BaseClone_UgcContent_25 {
// src: PC_PDB_2019 0x1425952b0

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
}   // namespace ns_bnet_Callback_BaseClone_UgcContent_25

// @f4 0x142595320  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:112
namespace ns_bnet_Callback_BaseClone_FileChunk {
// src: PC_PDB_2019 0x142595320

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
}   // namespace ns_bnet_Callback_BaseClone_FileChunk

// @f4 0x142595390  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:112
namespace ns_bnet_Callback_BaseClone_UgcChunkUploadResult {
// src: PC_PDB_2019 0x142595390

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
}   // namespace ns_bnet_Callback_BaseClone_UgcChunkUploadResult

// @f4 0x142595400  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:112
namespace ns_bnet_Callback_BaseClone_UniquePtr_UgcContent {
// src: PC_PDB_2019 0x142595400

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
}   // namespace ns_bnet_Callback_BaseClone_UniquePtr_UgcContent

// @f4 0x142595470  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:112
namespace ns_bnet_Callback_BaseClone_UgcCreationResult {
// src: PC_PDB_2019 0x142595470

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
}   // namespace ns_bnet_Callback_BaseClone_UgcCreationResult

// @f4 0x1425954e0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:112
namespace ns_bnet_Callback_BaseClone_UgcListCategoriesResult {
// src: PC_PDB_2019 0x1425954e0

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
}   // namespace ns_bnet_Callback_BaseClone_UgcListCategoriesResult

// @f4 0x142595550  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:112
namespace ns_bnet_Callback_BaseClone_UgcPagedContentListResult {
// src: PC_PDB_2019 0x142595550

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
}   // namespace ns_bnet_Callback_BaseClone_UgcPagedContentListResult

// @f4 0x1425955c0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:59
namespace ns_bnet_CallbackBind_Call_bnet_std_BSModsManager {
bool bnet_impl_OnAssertFail(const char* apExpression, const char* apMessage, const char* apFile, int aiLine);

namespace BSPlatform { class BSModsManager; }

struct ModsCallbackBind
{
    void* vtable;
    int64_t iOperationId;
    char cPad10;
    char kResult[7];
    void* pUserData;
    char kResponse[0x448 - 0x20];
    BSPlatform::BSModsManager* pTarget;
    void (*pfnCallback)(BSPlatform::BSModsManager* apTarget, int64_t aiOperationId, const char* apResult, void* apUserData, const char* apResponse);

    void bnet_CallbackBind_Call_BSModsManager();
};

void ModsCallbackBind::bnet_CallbackBind_Call_BSModsManager()
{
    if (iOperationId == -1)
    {
        if (bnet_impl_OnAssertFail("this->GetOperationId() != INVALID_OPERATION_ID", "OperationId not set.", "g:\\_f4\\code\\gamesln\\sdk\\bethesdanet\\bnet-sdk-cpp\\include\\Callback/CallbackBind.h", 0x3c))
            __debugbreak();
    }
    pfnCallback(pTarget, iOperationId, kResult, pUserData, kResponse);
}
}   // namespace ns_bnet_CallbackBind_Call_bnet_std_BSModsManager

// @f4 0x142595620  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:59
namespace ns_bnet_CallbackBind_Call_10_16 {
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

// src: PC_PDB_2019 0x142595620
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
}   // namespace ns_bnet_CallbackBind_Call_10_16

// @f4 0x1425956e0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:59
namespace ns_bnet_CallbackBind_Call_UniquePtr_FixedVector_UgcContent_25_1_HttpResponseInfo_BSPlatform_BSModsManager {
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

// src: PC_PDB_2019 0x1425956e0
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
}   // namespace ns_bnet_CallbackBind_Call_UniquePtr_FixedVector_UgcContent_25_1_HttpResponseInfo_BSPlatform_BSModsManager

// @f4 0x1425957a0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:59
namespace ns_bnet_CallbackBind_Call_FileChunk_BSModsManager {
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

// src: PC_PDB_2019 0x1425957a0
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
}   // namespace ns_bnet_CallbackBind_Call_FileChunk_BSModsManager

// @f4 0x142595860  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:59
namespace ns_bnet_CallbackBind_Call_UgcChunkUploadResult {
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

// src: PC_PDB_2019 0x142595860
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
}   // namespace ns_bnet_CallbackBind_Call_UgcChunkUploadResult

// @f4 0x142595920  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:59
namespace ns_bnet_CallbackBind_Call_UgcContent_BSModsManager {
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

// src: PC_PDB_2019 0x142595920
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
}   // namespace ns_bnet_CallbackBind_Call_UgcContent_BSModsManager

// @f4 0x1425959e0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:59
namespace ns_bnet_CallbackBind_Call_UgcCreationResult_BSModsManager {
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

// src: PC_PDB_2019 0x1425959e0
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
}   // namespace ns_bnet_CallbackBind_Call_UgcCreationResult_BSModsManager

// @f4 0x142595aa0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:59
namespace ns_bnet_CallbackBind_Call_UgcListCategoriesResult_BSModsManager {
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

// src: PC_PDB_2019 0x142595aa0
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
}   // namespace ns_bnet_CallbackBind_Call_UgcListCategoriesResult_BSModsManager

// @f4 0x142595b60  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:59
namespace ns_bnet_CallbackBind_Call_UgcPagedContentListResult_BSModsManager {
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

// src: PC_PDB_2019 0x142595b60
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
}   // namespace ns_bnet_CallbackBind_Call_UgcPagedContentListResult_BSModsManager

// @f4 0x142595c20  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/FixedVector.h:635
namespace ns_bnet_impl_FixedVector_ClearStaticBuffer_10_16 {
// The C++ runtime's container base, as the game's DLL runtime exports it (iterator debugging off: no state).
namespace std
{
	struct _Container_base0
	{
		__declspec(dllimport) void _Orphan_all();
	};
}

// The release hook the vectors' storage goes back through (a global function pointer).
typedef void (*FreeHook)(void* a_block);
extern FreeHook bnet_impl_detail_ToValue_ctor_helper;

// A vector laid out as the runtime's vector: first, last, end of storage.
struct HookVector : std::_Container_base0
{
	void** m_first;  // 00
	void** m_last;   // 08
	void** m_end;    // 10

	void Tidy()
	{
		if (m_first) {
			_Orphan_all();
			bnet_impl_detail_ToValue_ctor_helper(m_first);
			m_first = 0;
			m_last = 0;
			m_end = 0;
		}
	}
};

// One entry: a vector and three more words.
struct Entry
{
	HookVector m_vector;  // 00
	void* m_unk18;                  // 18
	void* m_unk20;                  // 20
	void* m_unk28;                  // 28
};

// A count of entries followed by the entries themselves (the capacity is not known here).
struct EntryTable
{
	void* m_unk00;                  // 00
	void* m_unk08;                  // 08
	void* m_unk10;                  // 10
	unsigned long long m_count;     // 18
	Entry m_entries[1];   // 20

	void bnet_impl_FixedVector_ClearStaticBuffer_10_16();
};

// Frees every entry's vector storage (the count is left as it is).
void EntryTable::bnet_impl_FixedVector_ClearStaticBuffer_10_16()
{
	for (unsigned long long i = 0; i < m_count; ++i)
		m_entries[i].m_vector.Tidy();
}
}   // namespace ns_bnet_impl_FixedVector_ClearStaticBuffer_10_16

// @f4 0x142595c90  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/FixedVector.h:635
namespace ns_bnet_impl_FixedVector_ClearStaticBuffer_32_16 {
extern "C" void* imp_Orphan_all_Container_base0_std_QEAAXXZ;
extern "C" void* bnet_impl_detail_ToValue_ctor_helper;

struct Cls {
    uint8_t unk00[0x18];
    uint64_t count;
    uint8_t unk20[0x40];
};

struct Sub {
    void* ptr;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void bnet_impl_FixedVector_ClearStaticBuffer_32_16(Cls* self)
{
    uint64_t i = 0;
    if (self->count > 0) {
        uint8_t* p = reinterpret_cast<uint8_t*>(self) + 0x20;
        do {
            Sub* sub = reinterpret_cast<Sub*>(p);
            if (sub->ptr != nullptr) {
                reinterpret_cast<void(*)(void*)>(imp_Orphan_all_Container_base0_std_QEAAXXZ)(sub);
                reinterpret_cast<void(*)(void*)>(bnet_impl_detail_ToValue_ctor_helper)(sub->ptr);
                sub->ptr = nullptr;
                sub->unk08 = 0;
                sub->unk10 = 0;
            }
            ++i;
            p += 0x40;
        } while (i < self->count);
    }
}
}   // namespace ns_bnet_impl_FixedVector_ClearStaticBuffer_32_16

// @f4 0x142595d00  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/FixedVector.h:635
namespace ns_bnet_impl_FixedVector_ClearStaticBuffer_64_40 {
// The C++ runtime's container base, as the game's DLL runtime exports it (iterator debugging off: no state).
namespace std
{
	struct _Container_base0
	{
		__declspec(dllimport) void _Orphan_all();
	};
}

// The release hook the vectors' storage goes back through (a global function pointer).
typedef void (*FreeHook)(void* a_block);
extern FreeHook bnet_impl_detail_ToValue_ctor_helper;

// A vector laid out as the runtime's vector: first, last, end of storage.
struct HookVector : std::_Container_base0
{
	void** m_first;  // 00
	void** m_last;   // 08
	void** m_end;    // 10

	void Tidy()
	{
		if (m_first) {
			_Orphan_all();
			bnet_impl_detail_ToValue_ctor_helper(m_first);
			m_first = 0;
			m_last = 0;
			m_end = 0;
		}
	}
};

// One entry: a vector and nine more words.
struct Entry
{
	HookVector m_vector;  // 00
	void* m_unk18;                  // 18
	void* m_unk20;                  // 20
	void* m_unk28;                  // 28
	void* m_unk30;                  // 30
	void* m_unk38;                  // 38
	void* m_unk40;                  // 40
	void* m_unk48;                  // 48
	void* m_unk50;                  // 50
	void* m_unk58;                  // 58
};

// A count of entries followed by the entries themselves (the capacity is not known here).
struct EntryTable
{
	void* m_unk00;                  // 00
	void* m_unk08;                  // 08
	void* m_unk10;                  // 10
	unsigned long long m_count;     // 18
	Entry m_entries[1];   // 20

	void bnet_impl_FixedVector_ClearStaticBuffer_64_40();
};

// Frees every entry's vector storage (the count is left as it is).
void EntryTable::bnet_impl_FixedVector_ClearStaticBuffer_64_40()
{
	for (unsigned long long i = 0; i < m_count; ++i)
		m_entries[i].m_vector.Tidy();
}
}   // namespace ns_bnet_impl_FixedVector_ClearStaticBuffer_64_40

// @f4 0x142595d70  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/FixedVector.h:635
namespace ns_bnet_impl_FixedVector_ClearStaticBuffer_128_16 {
// Frees the buffer of the vector at the start of every entry (through the module's free hook) and leaves each vector
// empty.

extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* a_memory);  // free hook

namespace std
{
	// The C++ runtime's container base as the game links it: _Orphan_all comes from the runtime DLL.
	struct __declspec(dllimport) _Container_base0
	{
		void _Orphan_all();
	};
}

// The storage part of a std::vector with the module's allocator.
struct HookedVector : std::_Container_base0
{
	void Tidy()
	{
		if (first) {
			_Orphan_all();
			bnet_impl_detail_ToValue_ctor_helper(first);
			first = 0;
			last = 0;
			end = 0;
		}
	}

	void* first;  // 00
	void* last;   // 08
	void* end;    // 10
};

struct VectorEntry
{
	HookedVector values;  // 00
	uint64_t unk18;  // 18
	uint64_t unk20;  // 20
	uint64_t unk28;  // 28
	uint64_t unk30;  // 30
	uint64_t unk38;  // 38
	uint64_t unk40;  // 40
	uint64_t unk48;  // 48
	uint64_t unk50;  // 50
	uint64_t unk58;  // 58
	uint64_t unk60;  // 60
	uint64_t unk68;  // 68
	uint64_t unk70;  // 70
	uint64_t unk78;  // 78
	uint64_t unk80;  // 80
	uint64_t unk88;  // 88
	uint64_t unk90;  // 90
	uint64_t unk98;  // 98
};

struct VectorEntryTable
{
	void bnet_impl_FixedVector_ClearStaticBuffer_128_16();

	uint64_t unk00;          // 00
	uint64_t unk08;          // 08
	uint64_t unk10;          // 10
	uint64_t count;          // 18
	VectorEntry entries[1];  // 20 (count entries)
};

void VectorEntryTable::bnet_impl_FixedVector_ClearStaticBuffer_128_16()
{
	for (uint64_t i = 0; i < count; ++i)
		entries[i].values.Tidy();
}
}   // namespace ns_bnet_impl_FixedVector_ClearStaticBuffer_128_16

// @f4 0x142595df0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:68
namespace ns_bnet_CallbackBind_Clone_bnet_std_BSModsManager {
class LocalCallbackBind;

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

CallbackBind_Ptr bnet_CallbackFactory_Create_CallbackBind_Callback_bnet_std_BSModsManager(const LocalCallbackBind& source);
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor bnet_impl_UniquePtrFactory_StaticCast_bnet_std_BSModsManager(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x142595df0.
class LocalCallbackBind
{
public:
    virtual bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor Clone() const;
};

// src: PC_PDB_2019 0x142595df0
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor LocalCallbackBind::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_bnet_std_BSModsManager(bnet_CallbackFactory_Create_CallbackBind_Callback_bnet_std_BSModsManager(*this));
}
}   // namespace ns_bnet_CallbackBind_Clone_bnet_std_BSModsManager

// @f4 0x142595e50  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:68
namespace ns_bnet_CallbackBind_Clone_10_16 {
class LocalCallbackBind;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_Callback_FixedVector_FixedString_10
{
public:
    ~bnet_UniquePtr_dtor_Callback_FixedVector_FixedString_10();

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

CallbackBind_Ptr bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSModsManager(const LocalCallbackBind& source);
bnet_UniquePtr_dtor_Callback_FixedVector_FixedString_10 bnet_impl_UniquePtrFactory_StaticCast_FixedVector(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x142595e50.
class LocalCallbackBind
{
public:
    virtual bnet_UniquePtr_dtor_Callback_FixedVector_FixedString_10 Clone() const;
};

// src: PC_PDB_2019 0x142595e50
bnet_UniquePtr_dtor_Callback_FixedVector_FixedString_10 LocalCallbackBind::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_FixedVector(bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSModsManager(*this));
}
}   // namespace ns_bnet_CallbackBind_Clone_10_16

// @f4 0x142595eb0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:68
namespace ns_bnet_CallbackBind_Clone_UniquePtr_FixedVector_UgcContent_25_1_HttpResponseInfo_BSPlatform_BSModsManager {
class LocalCallbackBind;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_Callback_FixedVector_UgcContent
{
public:
    ~bnet_UniquePtr_dtor_Callback_FixedVector_UgcContent();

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

CallbackBind_Ptr bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSModsManager_3(const LocalCallbackBind& source);
bnet_UniquePtr_dtor_Callback_FixedVector_UgcContent bnet_impl_UniquePtrFactory_StaticCast_UgcContent_25_BSModsManager(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x142595eb0.
class LocalCallbackBind
{
public:
    virtual bnet_UniquePtr_dtor_Callback_FixedVector_UgcContent Clone() const;
};

// src: PC_PDB_2019 0x142595eb0
bnet_UniquePtr_dtor_Callback_FixedVector_UgcContent LocalCallbackBind::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_UgcContent_25_BSModsManager(bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSModsManager_3(*this));
}
}   // namespace ns_bnet_CallbackBind_Clone_UniquePtr_FixedVector_UgcContent_25_1_HttpResponseInfo_BSPlatform_BSModsManager

// @f4 0x142595f10  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:68
namespace ns_bnet_CallbackBind_Clone_FileChunk_BSModsManager {
class LocalCallbackBind;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_FileChunk_HttpResponseInfo
{
public:
    ~bnet_UniquePtr_dtor_FileChunk_HttpResponseInfo();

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

CallbackBind_Ptr bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSModsManager_5(const LocalCallbackBind& source);
bnet_UniquePtr_dtor_FileChunk_HttpResponseInfo bnet_impl_UniquePtrFactory_StaticCast_FileChunk_BSModsManager(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x142595f10.
class LocalCallbackBind
{
public:
    virtual bnet_UniquePtr_dtor_FileChunk_HttpResponseInfo Clone() const;
};

// src: PC_PDB_2019 0x142595f10
bnet_UniquePtr_dtor_FileChunk_HttpResponseInfo LocalCallbackBind::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_FileChunk_BSModsManager(bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSModsManager_5(*this));
}
}   // namespace ns_bnet_CallbackBind_Clone_FileChunk_BSModsManager

// @f4 0x142595f70  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:68
namespace ns_bnet_CallbackBind_Clone_UgcChunkUploadResult {
class LocalCallbackBind;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_UgcChunkUploadResult_HttpResponseInfo
{
public:
    ~bnet_UniquePtr_dtor_UgcChunkUploadResult_HttpResponseInfo();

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

CallbackBind_Ptr bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSModsManager_7(const LocalCallbackBind& source);
bnet_UniquePtr_dtor_UgcChunkUploadResult_HttpResponseInfo bnet_impl_UniquePtrFactory_StaticCast_UgcChunkUploadResult_BSModsManager(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x142595f70.
class LocalCallbackBind
{
public:
    virtual bnet_UniquePtr_dtor_UgcChunkUploadResult_HttpResponseInfo Clone() const;
};

// src: PC_PDB_2019 0x142595f70
bnet_UniquePtr_dtor_UgcChunkUploadResult_HttpResponseInfo LocalCallbackBind::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_UgcChunkUploadResult_BSModsManager(bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSModsManager_7(*this));
}
}   // namespace ns_bnet_CallbackBind_Clone_UgcChunkUploadResult

// @f4 0x142595fd0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:68
namespace ns_bnet_CallbackBind_Clone_UgcContent_BSModsManager {
namespace BSPlatform {
class BSModsManager;
}

namespace bnet {

class UgcContent;
class HttpResponseInfo;

template <class T>
class UniquePtr {
public:
    ~UniquePtr() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }

    T* m_ptr;
    void (*m_deleter)(T*);
};

template <class A, class B>
class Callback {
public:
    virtual UniquePtr<Callback<A, B> > Clone() const = 0;
};

namespace _impl {
class UniquePtrFactory {
public:
    template <class To, class From>
    static UniquePtr<To> StaticCast(UniquePtr<From>&& src);
};
}

class CallbackFactory {
public:
    template <class T, class Arg>
    static UniquePtr<T> Create(Arg arg);
};

template <class Cb, class Listener>
class CallbackBind : public Cb {
public:
    virtual UniquePtr<Cb> Clone() const;
};

// src: PC_PDB_2019 0x142595fd0
template <class Cb, class Listener>
UniquePtr<Cb> CallbackBind<Cb, Listener>::Clone() const {
    return _impl::UniquePtrFactory::StaticCast<Cb, CallbackBind<Cb, Listener> >(
        CallbackFactory::Create<CallbackBind<Cb, Listener>, const CallbackBind<Cb, Listener>&>(*this));
}

template UniquePtr<Callback<UniquePtr<UgcContent>, HttpResponseInfo> >
CallbackBind<Callback<UniquePtr<UgcContent>, HttpResponseInfo>, BSPlatform::BSModsManager>::Clone() const;

}
}   // namespace ns_bnet_CallbackBind_Clone_UgcContent_BSModsManager

// @f4 0x142596030  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:68
namespace ns_bnet_CallbackBind_Clone_UgcCreationResult_BSModsManager {
namespace BSPlatform {
class BSModsManager;
}

namespace bnet {

class UgcCreationResult;
class HttpResponseInfo;

template <class T>
class UniquePtr {
public:
    ~UniquePtr() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }

    T* m_ptr;
    void (*m_deleter)(T*);
};

template <class A, class B>
class Callback {
public:
    virtual UniquePtr<Callback<A, B> > Clone() const = 0;
};

namespace _impl {
class UniquePtrFactory {
public:
    template <class To, class From>
    static UniquePtr<To> StaticCast(UniquePtr<From>&& src);
};
}

class CallbackFactory {
public:
    template <class T, class Arg>
    static UniquePtr<T> Create(Arg arg);
};

template <class Cb, class Listener>
class CallbackBind : public Cb {
public:
    virtual UniquePtr<Cb> Clone() const;
};

// src: PC_PDB_2019 0x142596030
template <class Cb, class Listener>
UniquePtr<Cb> CallbackBind<Cb, Listener>::Clone() const {
    return _impl::UniquePtrFactory::StaticCast<Cb, CallbackBind<Cb, Listener> >(
        CallbackFactory::Create<CallbackBind<Cb, Listener>, const CallbackBind<Cb, Listener>&>(*this));
}

template UniquePtr<Callback<UniquePtr<UgcCreationResult>, HttpResponseInfo> >
CallbackBind<Callback<UniquePtr<UgcCreationResult>, HttpResponseInfo>, BSPlatform::BSModsManager>::Clone() const;

}
}   // namespace ns_bnet_CallbackBind_Clone_UgcCreationResult_BSModsManager

// @f4 0x142596090  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:68
namespace ns_bnet_CallbackBind_Clone_UgcListCategoriesResult_BSModsManager {
class LocalCallbackBind;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_UgcListCategoriesResult_HttpResponseInfo
{
public:
    ~bnet_UniquePtr_dtor_UgcListCategoriesResult_HttpResponseInfo();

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

CallbackBind_Ptr bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSModsManager_13(const LocalCallbackBind& source);
bnet_UniquePtr_dtor_UgcListCategoriesResult_HttpResponseInfo bnet_impl_UniquePtrFactory_StaticCast_UgcListCategoriesResult_BSModsManager(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x142596090.
class LocalCallbackBind
{
public:
    virtual bnet_UniquePtr_dtor_UgcListCategoriesResult_HttpResponseInfo Clone() const;
};

// src: PC_PDB_2019 0x142596090
bnet_UniquePtr_dtor_UgcListCategoriesResult_HttpResponseInfo LocalCallbackBind::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_UgcListCategoriesResult_BSModsManager(bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSModsManager_13(*this));
}
}   // namespace ns_bnet_CallbackBind_Clone_UgcListCategoriesResult_BSModsManager

// @f4 0x1425960f0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:68
namespace ns_bnet_CallbackBind_Clone_UgcPagedContentListResult_BSModsManager {
class LocalCallbackBind;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_UgcPagedContentListResult_HttpResponseInfo
{
public:
    ~bnet_UniquePtr_dtor_UgcPagedContentListResult_HttpResponseInfo();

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

CallbackBind_Ptr bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSModsManager_15(const LocalCallbackBind& source);
bnet_UniquePtr_dtor_UgcPagedContentListResult_HttpResponseInfo bnet_impl_UniquePtrFactory_StaticCast_UgcPagedContentListResult_BSModsManager(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x1425960f0.
class LocalCallbackBind
{
public:
    virtual bnet_UniquePtr_dtor_UgcPagedContentListResult_HttpResponseInfo Clone() const;
};

// src: PC_PDB_2019 0x1425960f0
bnet_UniquePtr_dtor_UgcPagedContentListResult_HttpResponseInfo LocalCallbackBind::Clone() const
{
    return bnet_impl_UniquePtrFactory_StaticCast_UgcPagedContentListResult_BSModsManager(bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSModsManager_15(*this));
}
}   // namespace ns_bnet_CallbackBind_Clone_UgcPagedContentListResult_BSModsManager

// @f4 0x142596150  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/FixedVector.h:641
namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_64_40 {
namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);
    struct _Container_base0 {
        __declspec(dllimport) void _Orphan_all();
    };
}

extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* ptr);

struct VecMember : std::_Container_base0 {
    void* ptr;
    void* last;
    void* end;
};
struct Elem {
    VecMember vec;
    uint8_t post[0x48];
};

struct DynArray;
extern void std_vector_Reallocate_FixedString_64(DynArray* self, size_t count);
extern void std_vector_push_back_FixedString_64(DynArray* self, const Elem& val);

struct DynArray {
    Elem* m_first;
    Elem* m_last;
    Elem* m_end;
    size_t m_inlineSize;
    Elem m_inlineBuf[1];

    // src: reasoned name (migrate inline element buffer to dynamic vector storage)
    void MigrateToDynamic(size_t newCap);
};

void DynArray::MigrateToDynamic(size_t newSize) {
    if (static_cast<size_t>(m_end - m_first) < newSize) {
        if (newSize > static_cast<size_t>(0x2aaaaaaaaaaaaaaULL)) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_FixedString_64(this, newSize);
    }
    for (size_t i = 0; i < m_inlineSize; ++i) {
        std_vector_push_back_FixedString_64(this, m_inlineBuf[i]);
    }
    for (size_t i = 0; i < m_inlineSize; ++i) {
        if (m_inlineBuf[i].vec.ptr) {
            m_inlineBuf[i].vec._Orphan_all();
            bnet_impl_detail_ToValue_ctor_helper(m_inlineBuf[i].vec.ptr);
            m_inlineBuf[i].vec.ptr = 0;
            m_inlineBuf[i].vec.last = 0;
            m_inlineBuf[i].vec.end = 0;
        }
    }
}
}   // namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_64_40

// @f4 0x142596240  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/FixedVector.h:641
namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_Platform_10 {
struct Holder {
    uint32_t* myfirst;
    uint32_t* mylast;
    uint32_t* myend;
    size_t count;
    uint32_t items[1];

    // src: reasoned name
    void ReserveAndCopy(size_t cap);
};


extern "C" void __fastcall std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_Reallocate(Holder* self, size_t n);
extern "C" void __fastcall std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_Reserve(Holder* self, size_t n);

// Reserves vector capacity and appends each stored item into the buffer.
void Holder::ReserveAndCopy(size_t newSize) {
    if ((size_t)(myend - myfirst) < newSize) {
        if (newSize > 0x3fffffffffffffffULL) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_Reallocate(this, newSize);
    }
    for (size_t i = 0; i < count; ++i) {
        const uint32_t* ptr = &items[i];
        uint32_t* last = mylast;
        if (ptr < last && myfirst <= ptr) {
            size_t off = ptr - myfirst;
            if (last == myend) {
                std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_Reserve(this, 1);
            }
            if (mylast) {
                *mylast = myfirst[off];
            }
        } else {
            if (last == myend) {
                std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_Reserve(this, 1);
            }
            if (mylast) {
                *mylast = *ptr;
            }
        }
        ++mylast;
    }
}
}   // namespace ns_bnet_impl_FixedVector_CopyStaticToDynamic_Platform_10

// @f4 0x142596330  sdk/bethesdanet/bnet-sdk-cpp/include/Optional.h:341
namespace ns_bnet_detail_Optional_bool_DestroyData {
// The optional value: a flag in its second byte.
struct Optional
{
    unsigned char pad00;
    unsigned char hasData;  // 0x01
};

extern "C" bool bnet_impl_OnAssertFail(const char* expression, const char* message,
                              const char* file, uint32_t line);

static const char* const kExpression = "HasData()";
static const char* const kMessage = "Optional did not have valid data, fix the implementation!";
static const char* const kFile = "g:\\_f4\\code\\gamesln\\sdk\\bethesdanet\\bnet-sdk-cpp\\include\\Optional.h";

// Asserts that the optional still holds data, then clears the flag.
extern "C" void bnet_detail_Optional_bool_DestroyData(Optional* self)
{
    if (self->hasData == 0)
    {
        if (bnet_impl_OnAssertFail(kExpression, kMessage, kFile, 0x156))
            __debugbreak();
    }

    if (self->hasData == 0)
    {
        if (bnet_impl_OnAssertFail(kExpression, kMessage, kFile, 0x142))
            __debugbreak();
    }

    if (self->hasData == 0)
    {
        if (bnet_impl_OnAssertFail(kExpression, kMessage, kFile, 0x147))
            __debugbreak();
    }

    self->hasData = 0;
}
}   // namespace ns_bnet_detail_Optional_bool_DestroyData

// @f4 0x142596440  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:136
namespace ns_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_GetError {
// Accessor for the callback object (RTTI: bnet::Callback<bnet_std::void_t,
// bnet::HttpResponseInfo>, virtual slot 3): returns the pointer held at offset 0x18.
class Unk {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_GetError();
};

void* Unk::bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_GetError() {
    return unk18;
}
}   // namespace ns_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_GetError

// @f4 0x142596450  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:136
// The object whose pointer field this accessor returns.
struct LinkedObject {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
};

// Return the pointer stored at offset 0x28 of the object.
void* bnet_Callback_GetError_10_16(LinkedObject* self)
{
    return self->unk28;
}

// @f4 0x142596460  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:136
// A linked node whose forward link sits at offset 0x28.
struct LinkedObjectB {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
};

// Returns the node's link field.
void* bnet_Callback_GetError_UgcContent_25(LinkedObjectB* self)
{
    return self->unk28;
}

// @f4 0x142596470  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:136
namespace ns_bnet_Callback_GetError_FileChunk {
struct Getter {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    void* value28;
};

void* bnet_Callback_GetError_FileChunk(Getter* self) {
    return self->value28;
}
}   // namespace ns_bnet_Callback_GetError_FileChunk

// @f4 0x142596480  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:136
namespace ns_bnet_Callback_GetError_UgcChunkUploadResult {
struct Getter {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    void* value28;
};

void* bnet_Callback_GetError_UgcChunkUploadResult(Getter* self) {
    return self->value28;
}
}   // namespace ns_bnet_Callback_GetError_UgcChunkUploadResult

// @f4 0x142596490  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:136
namespace ns_bnet_Callback_GetError_UniquePtr_UgcContent {
struct Getter {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    void* value28;
};

void* bnet_Callback_GetError_UniquePtr_UgcContent(Getter* self) {
    return self->value28;
}
}   // namespace ns_bnet_Callback_GetError_UniquePtr_UgcContent

// @f4 0x1425964a0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:136
namespace ns_bnet_Callback_GetError_UgcCreationResult {
struct Getter {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    void* value28;
};

void* bnet_Callback_GetError_UgcCreationResult(Getter* self) {
    return self->value28;
}
}   // namespace ns_bnet_Callback_GetError_UgcCreationResult

// @f4 0x1425964b0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:136
namespace ns_bnet_Callback_GetError_UgcListCategoriesResult {
struct Getter {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    void* value28;
};

void* bnet_Callback_GetError_UgcListCategoriesResult(Getter* self) {
    return self->value28;
}
}   // namespace ns_bnet_Callback_GetError_UgcListCategoriesResult

// @f4 0x1425964c0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:136
namespace ns_bnet_Callback_GetError_UgcPagedContentListResult {
// src: RTTI (bnet::Callback<...> virtual slot); returns the member at offset 0x28.

struct UgcPagedContentListCallback {
    void* m_vftable;   // 0x00
    void* m_state;     // 0x08
    void* m_request;   // 0x10
    void* m_owner;     // 0x18
    void* m_context;   // 0x20
    void* m_result;    // 0x28
};

void* bnet_Callback_GetError_UgcPagedContentListResult(UgcPagedContentListCallback* self) {
    return self->m_result;
}
}   // namespace ns_bnet_Callback_GetError_UgcPagedContentListResult

// @f4 0x1425964d0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:187
namespace ns_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_GetOperationId {
// src: reasoned name: accessor returning the pointer stored at offset 0x08.

struct UgcPagedContentListCallback {
    void* m_vftable;  // 0x00
    void* m_value;    // 0x08
};

void* bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_GetOperationId(UgcPagedContentListCallback* self) {
    return self->m_value;
}
}   // namespace ns_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_GetOperationId

// @f4 0x1425964e0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:187
namespace ns_bnet_Callback_GetOperationId_10_16 {
// src: reasoned name: accessor returning the pointer stored at offset 0x08.

struct UgcPagedContentListCallback {
    void* m_vftable;  // 0x00
    void* m_value;    // 0x08
};

void* bnet_Callback_GetOperationId_10_16(UgcPagedContentListCallback* self) {
    return self->m_value;
}
}   // namespace ns_bnet_Callback_GetOperationId_10_16

// @f4 0x1425964f0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:187
namespace ns_bnet_Callback_GetOperationId_UgcContent_25 {
// src: reasoned name: accessor returning the pointer stored at offset 0x08.

struct UgcPagedContentListCallback {
    void* m_vftable;  // 0x00
    void* m_value;    // 0x08
};

void* bnet_Callback_GetOperationId_UgcContent_25(UgcPagedContentListCallback* self) {
    return self->m_value;
}
}   // namespace ns_bnet_Callback_GetOperationId_UgcContent_25

// @f4 0x142596500  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:187
namespace ns_bnet_Callback_GetOperationId_FileChunk {
// src: reasoned name: accessor returning the pointer stored at offset 0x08.

struct UgcPagedContentListCallback {
    void* m_vftable;  // 0x00
    void* m_value;    // 0x08
};

void* bnet_Callback_GetOperationId_FileChunk(UgcPagedContentListCallback* self) {
    return self->m_value;
}
}   // namespace ns_bnet_Callback_GetOperationId_FileChunk

// @f4 0x142596510  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:187
namespace ns_bnet_Callback_GetOperationId_UgcChunkUploadResult {
// src: reasoned name: accessor returning the pointer stored at offset 0x08.

struct UgcPagedContentListCallback {
    void* m_vftable;  // 0x00
    void* m_value;    // 0x08
};

void* bnet_Callback_GetOperationId_UgcChunkUploadResult(UgcPagedContentListCallback* self) {
    return self->m_value;
}
}   // namespace ns_bnet_Callback_GetOperationId_UgcChunkUploadResult

// @f4 0x142596520  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:187
namespace ns_bnet_Callback_GetOperationId_UniquePtr_UgcContent {
// src: reasoned name: accessor returning the pointer stored at offset 0x08.

struct UgcPagedContentListCallback {
    void* m_vftable;  // 0x00
    void* m_value;    // 0x08
};

void* bnet_Callback_GetOperationId_UniquePtr_UgcContent(UgcPagedContentListCallback* self) {
    return self->m_value;
}
}   // namespace ns_bnet_Callback_GetOperationId_UniquePtr_UgcContent

// @f4 0x142596530  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:187
namespace ns_bnet_Callback_GetOperationId_UgcCreationResult {
// src: reasoned name: accessor returning the pointer stored at offset 0x08.

struct UgcPagedContentListCallback {
    void* m_vftable;  // 0x00
    void* m_value;    // 0x08
};

void* bnet_Callback_GetOperationId_UgcCreationResult(UgcPagedContentListCallback* self) {
    return self->m_value;
}
}   // namespace ns_bnet_Callback_GetOperationId_UgcCreationResult

// @f4 0x142596540  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:187
namespace ns_bnet_Callback_GetOperationId_UgcListCategoriesResult {
// src: reasoned name: accessor returning the pointer stored at offset 0x08.

struct UgcPagedContentListCallback {
    void* m_vftable;  // 0x00
    void* m_value;    // 0x08
};

void* bnet_Callback_GetOperationId_UgcListCategoriesResult(UgcPagedContentListCallback* self) {
    return self->m_value;
}
}   // namespace ns_bnet_Callback_GetOperationId_UgcListCategoriesResult

// @f4 0x142596550  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:187
namespace ns_bnet_Callback_GetOperationId_UgcPagedContentListResult {
// Stand-in for the object this getter reads; only the first two pointer
// slots are known so far.
struct Unk {
    void* unk00;
    void* unk08;
};

// Returns the pointer stored in the object's second slot.
void* bnet_Callback_GetOperationId_UgcPagedContentListResult(Unk* obj) {
    return obj->unk08;
}
}   // namespace ns_bnet_Callback_GetOperationId_UgcPagedContentListResult

// @f4 0x142596560  sdk/bethesdanet/bnet-sdk-cpp/include/AsyncOperationProxy.h:39
// src: reasoned name: accessor returning the pointer stored at offset 0x18.

struct AsyncOperationProxy {
    void* m_observer_m_observable;  // 0x00
    void* m_observer_m_terminationState;  // 0x08
    void* m_observer_m_mutex;  // 0x10
    void* m_operationId;  // 0x18
    void* GetOperationId();
};

void* AsyncOperationProxy::GetOperationId() {
    return m_operationId;
}

// @f4 0x142596570  sdk/bethesdanet/bnet-sdk-cpp/include/ugc/UgcContent.h:69
namespace ns_bnet_UgcContent_GetProduct {
// src: reasoned name
struct Item {
    char unknown000[1];
};

// Two item pointers and inline storage.  src: reasoned name
struct UgcContent {
    char unknown000[0x2f0];
    Item* m_product_m_dynamicBuffer__Myfirst;
    char unknown2f8[0x8];
    Item* m_product_m_dynamicBuffer__Myend;
    char unknown308[0x8];
    Item storage;

    Item* bnet_UgcContent_GetProduct();
};

// The first item, or the inline storage when both pointers agree.
Item* UgcContent::bnet_UgcContent_GetProduct()
{
    return m_product_m_dynamicBuffer__Myend != m_product_m_dynamicBuffer__Myfirst ? m_product_m_dynamicBuffer__Myfirst : &storage;
}
}   // namespace ns_bnet_UgcContent_GetProduct

// @f4 0x142596590  sdk/bethesdanet/bnet-sdk-cpp/include/Optional.h:321
namespace ns_bnet_detail_Optional_bool_GetRefData_BSModsManager {
extern const char str_Optional_did_not_have_valid_data_fix_the[];
extern const char str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s[];
bool bnet_impl_OnAssertFail(const char* expression, const char* file, const char* function, int32_t line);

struct OptionalValue {
    OptionalValue* bnet_detail_Optional_bool_GetRefData_BSModsManager();

    uint8_t unk00;
    bool hasData;
};

// Asserts the value is present (twice, from two inlined accessors).
OptionalValue* OptionalValue::bnet_detail_Optional_bool_GetRefData_BSModsManager() {
    if (!hasData && bnet_impl_OnAssertFail("HasData()", str_Optional_did_not_have_valid_data_fix_the, str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s, 0x142)) {
        __debugbreak();
    }
    if (!hasData && bnet_impl_OnAssertFail("HasData()", str_Optional_did_not_have_valid_data_fix_the, str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s, 0x147)) {
        __debugbreak();
    }
    return this;
}
}   // namespace ns_bnet_detail_Optional_bool_GetRefData_BSModsManager

// @f4 0x142596600  sdk/bethesdanet/bnet-sdk-cpp/include/Optional.h:326
namespace ns_bnet_detail_Optional_bool_GetRefData_BSModsManager_2 {
extern char str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s;
extern char str_Optional_did_not_have_valid_data_fix_the;

bool bnet_impl_OnAssertFail(const char* expression, const char* file, const char* message, int line);

struct DataHolder {
    uint8_t unk00;
    uint8_t hasData;
};

DataHolder* bnet_detail_Optional_bool_GetRefData_BSModsManager_2(DataHolder* holder)
{
    if (holder->hasData == 0) {
        if (bnet_impl_OnAssertFail("HasData()", &str_Optional_did_not_have_valid_data_fix_the, &str_g_f4_code_gamesln_sdk_bethesdanet_bnet_s, 0x147)) {
            __debugbreak();
        }
    }
    return holder;
}
}   // namespace ns_bnet_detail_Optional_bool_GetRefData_BSModsManager_2

// @f4 0x1425967e0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:114
namespace ns_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_MakePtr {
// bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_MakePtr: virtual function 4 with its last argument 0, returning its result by value.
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

    Result bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_MakePtr(void* a_arg1, void* a_arg2);
};

Result Object::bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_MakePtr(void* a_arg1, void* a_arg2)
{
    return Clone(a_arg1, a_arg2, 0);
}
}   // namespace ns_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_MakePtr

// @f4 0x142596800  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:114
namespace ns_bnet_Callback_MakePtr_10_16 {
// bnet_Callback_MakePtr_10_16: virtual function 4 with its last argument 0, returning its result by value.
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

    Result bnet_Callback_MakePtr_10_16(void* a_arg1, void* a_arg2);
};

Result Object::bnet_Callback_MakePtr_10_16(void* a_arg1, void* a_arg2)
{
    return Clone(a_arg1, a_arg2, 0);
}
}   // namespace ns_bnet_Callback_MakePtr_10_16

// @f4 0x142596820  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:114
// Virtual interface of the HTTP response callback; slots 0 to 4 are implemented elsewhere.
class HttpResponseCallback {
public:
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4(void* first, void* second, void* third, int flags) = 0;
    virtual void* bnet_Callback_MakePtr_UgcContent_25(void* first, void* second, void* third);
};

void* HttpResponseCallback::bnet_Callback_MakePtr_UgcContent_25(void* first, void* second, void* third)
{
    Slot4(first, second, third, 0);
    return first;
}

// @f4 0x142596840  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:114
namespace ns_bnet_Callback_MakePtr_FileChunk {
// bnet_Callback_MakePtr_FileChunk: virtual function 4 with its last argument 0, returning its result by value.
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

    Result bnet_Callback_MakePtr_FileChunk(void* a_arg1, void* a_arg2);
};

Result Object::bnet_Callback_MakePtr_FileChunk(void* a_arg1, void* a_arg2)
{
    return Clone(a_arg1, a_arg2, 0);
}
}   // namespace ns_bnet_Callback_MakePtr_FileChunk

// @f4 0x142596860  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:114
namespace ns_bnet_Callback_MakePtr_UgcChunkUploadResult {
// bnet_Callback_MakePtr_UgcChunkUploadResult: virtual function 4 with its last argument 0, returning its result by value.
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

    Result bnet_Callback_MakePtr_UgcChunkUploadResult(void* a_arg1, void* a_arg2);
};

Result Object::bnet_Callback_MakePtr_UgcChunkUploadResult(void* a_arg1, void* a_arg2)
{
    return Clone(a_arg1, a_arg2, 0);
}
}   // namespace ns_bnet_Callback_MakePtr_UgcChunkUploadResult

// @f4 0x142596880  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:114
namespace ns_bnet_Callback_MakePtr_UniquePtr_UgcContent {
// bnet_Callback_MakePtr_UniquePtr_UgcContent: virtual function 4 with its last argument 0, returning its result by value.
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

    Result bnet_Callback_MakePtr_UniquePtr_UgcContent(void* a_arg1, void* a_arg2);
};

Result Object::bnet_Callback_MakePtr_UniquePtr_UgcContent(void* a_arg1, void* a_arg2)
{
    return Clone(a_arg1, a_arg2, 0);
}
}   // namespace ns_bnet_Callback_MakePtr_UniquePtr_UgcContent

// @f4 0x1425968a0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:114
namespace ns_bnet_Callback_MakePtr_UgcCreationResult {
// bnet_Callback_MakePtr_UgcCreationResult: virtual function 4 with its last argument 0, returning its result by value.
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

    Result bnet_Callback_MakePtr_UgcCreationResult(void* a_arg1, void* a_arg2);
};

Result Object::bnet_Callback_MakePtr_UgcCreationResult(void* a_arg1, void* a_arg2)
{
    return Clone(a_arg1, a_arg2, 0);
}
}   // namespace ns_bnet_Callback_MakePtr_UgcCreationResult

// @f4 0x1425968c0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:114
namespace ns_bnet_Callback_MakePtr_UgcListCategoriesResult {
// bnet_Callback_MakePtr_UgcListCategoriesResult: virtual function 4 with its last argument 0, returning its result by value.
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

    Result bnet_Callback_MakePtr_UgcListCategoriesResult(void* a_arg1, void* a_arg2);
};

Result Object::bnet_Callback_MakePtr_UgcListCategoriesResult(void* a_arg1, void* a_arg2)
{
    return Clone(a_arg1, a_arg2, 0);
}
}   // namespace ns_bnet_Callback_MakePtr_UgcListCategoriesResult

// @f4 0x1425968e0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:114
namespace ns_bnet_Callback_MakePtr_UgcPagedContentListResult {
// bnet_Callback_MakePtr_UgcPagedContentListResult: virtual function 4 with its last argument 0, returning its result by value.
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

    Result bnet_Callback_MakePtr_UgcPagedContentListResult(void* a_arg1, void* a_arg2);
};

Result Object::bnet_Callback_MakePtr_UgcPagedContentListResult(void* a_arg1, void* a_arg2)
{
    return Clone(a_arg1, a_arg2, 0);
}
}   // namespace ns_bnet_Callback_MakePtr_UgcPagedContentListResult

// @f4 0x142596900  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:76
namespace ns_bnet_CallbackBind_MakePtr_bnet_std_BSModsManager {
class LocalCallbackBind;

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

CallbackBind_Ptr bnet_CallbackFactory_Create_CallbackBind_Callback_bnet_std_BSModsManager_2(LocalCallbackBind& source);
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor bnet_impl_UniquePtrFactory_StaticCast_bnet_std_BSModsManager(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x142596900.
class LocalCallbackBind
{
public:
    virtual bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor MakePtr();
};

// src: PC_PDB_2019 0x142596900
bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_dtor LocalCallbackBind::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_bnet_std_BSModsManager(bnet_CallbackFactory_Create_CallbackBind_Callback_bnet_std_BSModsManager_2(*this));
}
}   // namespace ns_bnet_CallbackBind_MakePtr_bnet_std_BSModsManager

// @f4 0x142596960  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:76
namespace ns_bnet_CallbackBind_MakePtr_10_16 {
class LocalCallbackBind;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_Callback_FixedVector_FixedString_10
{
public:
    ~bnet_UniquePtr_dtor_Callback_FixedVector_FixedString_10();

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

CallbackBind_Ptr bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSModsManager_2(LocalCallbackBind& source);
bnet_UniquePtr_dtor_Callback_FixedVector_FixedString_10 bnet_impl_UniquePtrFactory_StaticCast_FixedVector(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x142596960.
class LocalCallbackBind
{
public:
    virtual bnet_UniquePtr_dtor_Callback_FixedVector_FixedString_10 MakePtr();
};

// src: PC_PDB_2019 0x142596960
bnet_UniquePtr_dtor_Callback_FixedVector_FixedString_10 LocalCallbackBind::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_FixedVector(bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSModsManager_2(*this));
}
}   // namespace ns_bnet_CallbackBind_MakePtr_10_16

// @f4 0x1425969c0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:76
namespace ns_bnet_CallbackBind_MakePtr_UniquePtr_FixedVector_UgcContent_25_1_HttpResponseInfo_BSPlatform_BSModsManager {
class LocalCallbackBind;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_Callback_FixedVector_UgcContent
{
public:
    ~bnet_UniquePtr_dtor_Callback_FixedVector_UgcContent();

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

CallbackBind_Ptr bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSModsManager_4(LocalCallbackBind& source);
bnet_UniquePtr_dtor_Callback_FixedVector_UgcContent bnet_impl_UniquePtrFactory_StaticCast_UgcContent_25_BSModsManager(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x1425969c0.
class LocalCallbackBind
{
public:
    virtual bnet_UniquePtr_dtor_Callback_FixedVector_UgcContent MakePtr();
};

// src: PC_PDB_2019 0x1425969c0
bnet_UniquePtr_dtor_Callback_FixedVector_UgcContent LocalCallbackBind::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_UgcContent_25_BSModsManager(bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSModsManager_4(*this));
}
}   // namespace ns_bnet_CallbackBind_MakePtr_UniquePtr_FixedVector_UgcContent_25_1_HttpResponseInfo_BSPlatform_BSModsManager

// @f4 0x142596a20  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:76
namespace ns_bnet_CallbackBind_MakePtr_FileChunk_BSModsManager {
class LocalCallbackBind;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_FileChunk_HttpResponseInfo
{
public:
    ~bnet_UniquePtr_dtor_FileChunk_HttpResponseInfo();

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

CallbackBind_Ptr bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSModsManager_6(LocalCallbackBind& source);
bnet_UniquePtr_dtor_FileChunk_HttpResponseInfo bnet_impl_UniquePtrFactory_StaticCast_FileChunk_BSModsManager(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x142596a20.
class LocalCallbackBind
{
public:
    virtual bnet_UniquePtr_dtor_FileChunk_HttpResponseInfo MakePtr();
};

// src: PC_PDB_2019 0x142596a20
bnet_UniquePtr_dtor_FileChunk_HttpResponseInfo LocalCallbackBind::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_FileChunk_BSModsManager(bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSModsManager_6(*this));
}
}   // namespace ns_bnet_CallbackBind_MakePtr_FileChunk_BSModsManager

// @f4 0x142596a80  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:76
namespace ns_bnet_CallbackBind_MakePtr_UgcChunkUploadResult {
class LocalCallbackBind;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_UgcChunkUploadResult_HttpResponseInfo
{
public:
    ~bnet_UniquePtr_dtor_UgcChunkUploadResult_HttpResponseInfo();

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

CallbackBind_Ptr bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSModsManager_8(LocalCallbackBind& source);
bnet_UniquePtr_dtor_UgcChunkUploadResult_HttpResponseInfo bnet_impl_UniquePtrFactory_StaticCast_UgcChunkUploadResult_BSModsManager(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x142596a80.
class LocalCallbackBind
{
public:
    virtual bnet_UniquePtr_dtor_UgcChunkUploadResult_HttpResponseInfo MakePtr();
};

// src: PC_PDB_2019 0x142596a80
bnet_UniquePtr_dtor_UgcChunkUploadResult_HttpResponseInfo LocalCallbackBind::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_UgcChunkUploadResult_BSModsManager(bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSModsManager_8(*this));
}
}   // namespace ns_bnet_CallbackBind_MakePtr_UgcChunkUploadResult

// @f4 0x142596ae0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:76
namespace ns_bnet_CallbackBind_MakePtr_UgcContent_BSModsManager {
namespace BSPlatform {
class BSModsManager;
}

namespace bnet {

class UgcContent;
class HttpResponseInfo;

template <class T>
class UniquePtr {
public:
    ~UniquePtr() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }

    T* m_ptr;
    void (*m_deleter)(T*);
};

template <class A, class B>
class Callback {
public:
    virtual UniquePtr<Callback<A, B> > MakePtr() = 0;
};

namespace _impl {
class UniquePtrFactory {
public:
    template <class To, class From>
    static UniquePtr<To> StaticCast(UniquePtr<From>&& src);
};
}

class CallbackFactory {
public:
    template <class T, class Arg>
    static UniquePtr<T> Create(Arg&& arg);
};

template <class Cb, class Listener>
class CallbackBind : public Cb {
public:
    virtual UniquePtr<Cb> MakePtr();
};

// src: PC_PDB_2019 0x142596ae0
template <class Cb, class Listener>
UniquePtr<Cb> CallbackBind<Cb, Listener>::MakePtr() {
    return _impl::UniquePtrFactory::StaticCast<Cb, CallbackBind<Cb, Listener> >(
        CallbackFactory::Create<CallbackBind<Cb, Listener>, CallbackBind<Cb, Listener> >(
            static_cast<CallbackBind<Cb, Listener>&&>(*this)));
}

template UniquePtr<Callback<UniquePtr<UgcContent>, HttpResponseInfo> >
CallbackBind<Callback<UniquePtr<UgcContent>, HttpResponseInfo>, BSPlatform::BSModsManager>::MakePtr();

}
}   // namespace ns_bnet_CallbackBind_MakePtr_UgcContent_BSModsManager

// @f4 0x142596b40  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:76
namespace ns_bnet_CallbackBind_MakePtr_UgcCreationResult_BSModsManager {
namespace BSPlatform {
class BSModsManager;
}

namespace bnet {

class UgcCreationResult;
class HttpResponseInfo;

template <class T>
class UniquePtr {
public:
    ~UniquePtr() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }

    T* m_ptr;
    void (*m_deleter)(T*);
};

template <class A, class B>
class Callback {
public:
    virtual UniquePtr<Callback<A, B> > MakePtr() = 0;
};

namespace _impl {
class UniquePtrFactory {
public:
    template <class To, class From>
    static UniquePtr<To> StaticCast(UniquePtr<From>&& src);
};
}

class CallbackFactory {
public:
    template <class T, class Arg>
    static UniquePtr<T> Create(Arg&& arg);
};

template <class Cb, class Listener>
class CallbackBind : public Cb {
public:
    virtual UniquePtr<Cb> MakePtr();
};

// src: PC_PDB_2019 0x142596b40
template <class Cb, class Listener>
UniquePtr<Cb> CallbackBind<Cb, Listener>::MakePtr() {
    return _impl::UniquePtrFactory::StaticCast<Cb, CallbackBind<Cb, Listener> >(
        CallbackFactory::Create<CallbackBind<Cb, Listener>, CallbackBind<Cb, Listener> >(
            static_cast<CallbackBind<Cb, Listener>&&>(*this)));
}

template UniquePtr<Callback<UniquePtr<UgcCreationResult>, HttpResponseInfo> >
CallbackBind<Callback<UniquePtr<UgcCreationResult>, HttpResponseInfo>, BSPlatform::BSModsManager>::MakePtr();

}
}   // namespace ns_bnet_CallbackBind_MakePtr_UgcCreationResult_BSModsManager

// @f4 0x142596ba0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:76
namespace ns_bnet_CallbackBind_MakePtr_UgcListCategoriesResult_BSModsManager {
class LocalCallbackBind;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_UgcListCategoriesResult_HttpResponseInfo
{
public:
    ~bnet_UniquePtr_dtor_UgcListCategoriesResult_HttpResponseInfo();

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

CallbackBind_Ptr bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSModsManager_14(LocalCallbackBind& source);
bnet_UniquePtr_dtor_UgcListCategoriesResult_HttpResponseInfo bnet_impl_UniquePtrFactory_StaticCast_UgcListCategoriesResult_BSModsManager(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x142596ba0.
class LocalCallbackBind
{
public:
    virtual bnet_UniquePtr_dtor_UgcListCategoriesResult_HttpResponseInfo MakePtr();
};

// src: PC_PDB_2019 0x142596ba0
bnet_UniquePtr_dtor_UgcListCategoriesResult_HttpResponseInfo LocalCallbackBind::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_UgcListCategoriesResult_BSModsManager(bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSModsManager_14(*this));
}
}   // namespace ns_bnet_CallbackBind_MakePtr_UgcListCategoriesResult_BSModsManager

// @f4 0x142596c00  sdk/bethesdanet/bnet-sdk-cpp/include/callback/CallbackBind.h:76
namespace ns_bnet_CallbackBind_MakePtr_UgcPagedContentListResult_BSModsManager {
class LocalCallbackBind;

// bnet::UniquePtr of the callback interface, named after its destructor.
class bnet_UniquePtr_dtor_UgcPagedContentListResult_HttpResponseInfo
{
public:
    ~bnet_UniquePtr_dtor_UgcPagedContentListResult_HttpResponseInfo();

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

CallbackBind_Ptr bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSModsManager_16(LocalCallbackBind& source);
bnet_UniquePtr_dtor_UgcPagedContentListResult_HttpResponseInfo bnet_impl_UniquePtrFactory_StaticCast_UgcPagedContentListResult_BSModsManager(CallbackBind_Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x142596c00.
class LocalCallbackBind
{
public:
    virtual bnet_UniquePtr_dtor_UgcPagedContentListResult_HttpResponseInfo MakePtr();
};

// src: PC_PDB_2019 0x142596c00
bnet_UniquePtr_dtor_UgcPagedContentListResult_HttpResponseInfo LocalCallbackBind::MakePtr()
{
    return bnet_impl_UniquePtrFactory_StaticCast_UgcPagedContentListResult_BSModsManager(bnet_CallbackFactory_Create_CallbackBind_Callback_UniquePtr_BSModsManager_16(*this));
}
}   // namespace ns_bnet_CallbackBind_MakePtr_UgcPagedContentListResult_BSModsManager

// @f4 0x142596c70  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:121
namespace ns_bnet_Callback_MoveData_10_16 {
namespace bnet
{
namespace _impl
{
template <class T> struct StdAllocator { };
template <int N, int A, int B, class Alloc> struct FixedString { char data[N]; };
template <class T, int N, int A, class Alloc> struct FixedVector { T items[N]; };
}

template <class U>
inline U&& Move(U& u) { return static_cast<U&&>(u); }

template <class T>
class UniquePtr
{
public:
    typedef void (*Deleter)(T*);

    UniquePtr() : m_ptr(0), m_deleter(0) {}
    __forceinline void Take(UniquePtr& other)
    {
        auto takenDeleter = other.m_deleter;
        other.m_deleter = 0;
        m_deleter = takenDeleter;
        auto takenPtr = other.m_ptr;
        other.m_ptr = 0;
        m_ptr = takenPtr;
    }
    ~UniquePtr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }
    void Reset()
    {
        if (m_deleter)
            m_deleter(m_ptr);
        m_ptr = 0;
    }

    T* m_ptr;
    Deleter m_deleter;
};

struct HttpResponseInfo { char pad[0x420]; };

template <class T, class S>
class Callback
{
public:
    T&& MoveData();

    void* vtable;
    uint64_t m_operationId;     // 0x08
    bool m_dataSet;             // 0x10
    T m_data;                   // 0x18
};

typedef _impl::FixedString<10, 1, 1, _impl::StdAllocator<char> > Str;
typedef _impl::FixedVector<Str, 16, 1, _impl::StdAllocator<Str> > Vec;

// src: PC_PDB_2019 0x142596c70
template <>
UniquePtr<const Vec>&& Callback<UniquePtr<const Vec>, HttpResponseInfo>::MoveData()
{
    if (!m_dataSet)
    {
        UniquePtr<const Vec> old;
        old.Take(m_data);
        old.Reset();
    }
    return Move(m_data);
}
}
}   // namespace ns_bnet_Callback_MoveData_10_16

// @f4 0x142596cd0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:121
namespace ns_bnet_Callback_MoveData_UgcContent_25 {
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

DeleterPtrStub *bnet_Callback_MoveData_UgcContent(CallbackStub *self)
{
	if (!self->dataSet) {
		DeleterPtrStub local;
		local.deleter = Take(self->owned.deleter);
		local.ptr = Take(self->owned.ptr);
		local.reset();
	}
	return &self->owned;
}
}   // namespace ns_bnet_Callback_MoveData_UgcContent_25

// @f4 0x142596d30  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:121
namespace ns_bnet_Callback_MoveData_FileChunk {
// src: PC_PDB_2019 0x142596d30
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

DeleterPtrStub *bnet_Callback_MoveData_FileChunk(CallbackStub *self)
{
	if (!self->dataSet) {
		DeleterPtrStub local;
		local.deleter = Take(self->owned.deleter);
		local.ptr = Take(self->owned.ptr);
		local.reset();
	}
	return &self->owned;
}
}   // namespace ns_bnet_Callback_MoveData_FileChunk

// @f4 0x142596d90  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:121
namespace ns_bnet_Callback_MoveData_UgcChunkUploadResult {
// src: PC_PDB_2019 0x142596d90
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

DeleterPtrStub *bnet_Callback_MoveData_UgcChunkUploadResult(CallbackStub *self)
{
	if (!self->dataSet) {
		DeleterPtrStub local;
		local.deleter = Take(self->owned.deleter);
		local.ptr = Take(self->owned.ptr);
		local.reset();
	}
	return &self->owned;
}
}   // namespace ns_bnet_Callback_MoveData_UgcChunkUploadResult

// @f4 0x142596df0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:121
namespace ns_bnet_Callback_MoveData_UniquePtr_UgcContent {
namespace bnet
{
struct UgcContent;

template <class U>
inline U&& Move(U& u) { return static_cast<U&&>(u); }

template <class T>
class UniquePtr
{
public:
    typedef void (*Deleter)(T*);

    UniquePtr() : m_ptr(0), m_deleter(0) {}
    __forceinline void Take(UniquePtr& other)
    {
        auto takenDeleter = other.m_deleter;
        other.m_deleter = 0;
        m_deleter = takenDeleter;
        auto takenPtr = other.m_ptr;
        other.m_ptr = 0;
        m_ptr = takenPtr;
    }
    ~UniquePtr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }
    void Reset()
    {
        if (m_deleter)
            m_deleter(m_ptr);
        m_ptr = 0;
    }

    T* m_ptr;
    Deleter m_deleter;
};

struct HttpResponseInfo { char pad[0x420]; };

template <class T, class S>
class Callback
{
public:
    T&& MoveData();

    void* vtable;
    uint64_t m_operationId;     // 0x08
    bool m_dataSet;             // 0x10
    T m_data;                   // 0x18
};

// src: PC_PDB_2019 0x142596df0
template <>
UniquePtr<UgcContent>&& Callback<UniquePtr<UgcContent>, HttpResponseInfo>::MoveData()
{
    if (!m_dataSet)
    {
        UniquePtr<UgcContent> old;
        old.Take(m_data);
        old.Reset();
    }
    return Move(m_data);
}
}
}   // namespace ns_bnet_Callback_MoveData_UniquePtr_UgcContent

// @f4 0x142596e50  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:121
namespace ns_bnet_Callback_MoveData_UgcCreationResult {
// src: PC_PDB_2019 0x142596e50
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

DeleterPtrStub *bnet_Callback_MoveData_UgcCreationResult(CallbackStub *self)
{
	if (!self->dataSet) {
		DeleterPtrStub local;
		local.deleter = Take(self->owned.deleter);
		local.ptr = Take(self->owned.ptr);
		local.reset();
	}
	return &self->owned;
}
}   // namespace ns_bnet_Callback_MoveData_UgcCreationResult

// @f4 0x142596eb0  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:121
namespace ns_bnet_Callback_MoveData_UgcListCategoriesResult {
// src: PC_PDB_2019 0x142596eb0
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

DeleterPtrStub *bnet_Callback_MoveData_UgcListCategoriesResult(CallbackStub *self)
{
	if (!self->dataSet) {
		DeleterPtrStub local;
		local.deleter = Take(self->owned.deleter);
		local.ptr = Take(self->owned.ptr);
		local.reset();
	}
	return &self->owned;
}
}   // namespace ns_bnet_Callback_MoveData_UgcListCategoriesResult

// @f4 0x142596f10  sdk/bethesdanet/bnet-sdk-cpp/include/callback/callback.h:121
namespace ns_bnet_Callback_MoveData_UgcPagedContentListResult {
// src: PC_PDB_2019 0x142596f10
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

DeleterPtrStub *bnet_Callback_MoveData_UgcPagedContentListResult(CallbackStub *self)
{
	if (!self->dataSet) {
		DeleterPtrStub local;
		local.deleter = Take(self->owned.deleter);
		local.ptr = Take(self->owned.ptr);
		local.reset();
	}
	return &self->owned;
}
}   // namespace ns_bnet_Callback_MoveData_UgcPagedContentListResult

// @f4 0x142596f70  sdk/bethesdanet/bnet-sdk-cpp/include/impl/pattern/Observer.h:272
namespace ns_bnet_impl_Observable_OnObserverDestruction {
struct SharedMutex
{
    char pad00[0x10];
    char lock10[8];
};

void bnet_impl_Mutex_lock(void* lock) throw();
void bnet_impl_Mutex_unlock(void* lock) throw();

struct Obj
{
    void bnet_impl_Observable_OnObserverDestruction();
    char pad00[0x10];
    void* field10;
    SharedMutex* guard;     // 0x18
};

void Obj::bnet_impl_Observable_OnObserverDestruction()
{
    SharedMutex* g = guard;
    if (g)
        bnet_impl_Mutex_lock(&g->lock10);
    field10 = 0;
    if (g)
        bnet_impl_Mutex_unlock(&g->lock10);
}
}   // namespace ns_bnet_impl_Observable_OnObserverDestruction

// @f4 0x142596fb0  sdk/bethesdanet/bnet-sdk-cpp/include/platform.h:62
namespace ns_bnet_PlatformEnumToString {
bool bnet_impl_OnAssertFail(const char* expression, const char* message, const char* file, int32_t line);

enum Platform
{
    kAndroid,
    kXboxOne,
    kPlayStation4,
    kWindows,
    kIOS,
    kLinux,
    kBethesdaNet,
    kNintendoNetwork,
    kUnspecified
};

const char* bnet_PlatformEnumToString(Platform platform)
{
    switch (platform)
    {
        case kAndroid: return "ANDROID";
        case kXboxOne: return "XB1";
        case kPlayStation4: return "PS4";
        case kWindows: return "WINDOWS";
        case kIOS: return "iOS";
        case kLinux: return "LINUX";
        case kBethesdaNet: return "BNET";
        case kNintendoNetwork: return "NINTENDONETWORK";
        case kUnspecified: break;
        default:
            if (bnet_impl_OnAssertFail("false", "Invalid platform specified",
                              "g:\\_f4\\code\\gamesln\\sdk\\bethesdanet\\bnet-sdk-cpp\\include\\Platform.h", 83))
            {
                __debugbreak();
            }
            break;
    }
    return "";
}
}   // namespace ns_bnet_PlatformEnumToString

// @f4 0x1425970d0  bsplatform/BSUserContent.h:422
// Same code as 0x14014c150 (matched). Original name unknown.

int BSPlatform_BSSearchParams_QSearchOrder(int* record)
{
    return record[2];
}

// @f4 0x142597100  sdk/bethesdanet/bnet-sdk-cpp/include/impl/pattern/Observer.h:180
namespace ns_bnet_impl_Observer_Release {
namespace bnet
{

enum BNetError
{
};

namespace _impl
{

class Mutex;
class SharedMutex;
class AsyncOperation;

void bnet_impl_Mutex_lock(Mutex *mutex);
void bnet_impl_Mutex_unlock(Mutex *mutex);

// The game's allocator entry points live in a table of function pointers.
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void *block);

class Mutex
{
public:
    void lock() { bnet_impl_Mutex_lock(this); }
    void unlock() { bnet_impl_Mutex_unlock(this); }

private:
    unsigned char m_criticalSection[0x28];
};

class RefCount
{
public:
    // Virtual destructor slot: the object is torn down, then its block is returned separately.
    virtual void dtr_RefCount(unsigned int flags); // src: PDB 1.10.155

    std::atomic<int> m_counter;
};

class SharedMutex : public RefCount
{
public:
    Mutex m_mutex;
};

// Holds a shared mutex for the duration of a scope.
template <class T>
class ScopedMutex
{
public:
    explicit ScopedMutex(T *mutex) : m_mutex(mutex)
    {
        if (m_mutex != nullptr)
            m_mutex->m_mutex.lock();
    }

    ~ScopedMutex()
    {
        if (m_mutex != nullptr)
            m_mutex->m_mutex.unlock();
    }

private:
    T *m_mutex;
};

class AsyncOperation
{
public:
    virtual void Cancel();
    virtual float GetProgress();
    virtual ~AsyncOperation();

    unsigned __int64 m_operationId;
};

template <class T, class E>
class Observable;

template <class O>
class Observer
{
public:
    void Release();

    O *m_observable;
    BNetError m_terminationState;
    SharedMutex *m_mutex;
};

template <class T, class E>
class Observable : public T
{
public:
    Observer<Observable<T, E> > *m_observer;
    SharedMutex *m_mutex;
    E m_terminationState;
};

typedef Observable<AsyncOperation, BNetError> AsyncObservable;
typedef Observer<AsyncObservable> AsyncObserver;

// src: PC_PDB_2019 0x142597100
void AsyncObserver::Release()
{
    if (m_mutex != nullptr)
    {
        {
            ScopedMutex<SharedMutex> lock(m_mutex);
            AsyncObservable *observable = m_observable;
            if (observable != nullptr)
            {
                ScopedMutex<SharedMutex> observableLock(observable->m_mutex);
                observable->m_observer = nullptr;
            }
            m_observable = nullptr;
        }
        SharedMutex *mutex = m_mutex;
        if (--mutex->m_counter <= 0 && mutex != nullptr)
        {
            mutex->dtr_RefCount(0);
            bnet_impl_detail_ToValue_ctor_helper(mutex);
        }
        m_mutex = nullptr;
    }
}

} // namespace _impl
} // namespace bnet
}   // namespace ns_bnet_impl_Observer_Release

// @f4 0x1425971c0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/pattern/RefCount.h:41
namespace ns_bnet_impl_RefCount_Release {
extern "C" long _InterlockedDecrement(long* value);

struct RefCount
{
    virtual void unknown000(int flag);
    long m_counter;
    void Release();
};

extern "C" void (*bnet_impl_detail_ToValue_ctor_helper)(RefCount* object);

void RefCount::Release()
{
    if (_InterlockedDecrement(&m_counter) > 0)
        return;
    if (this != NULL)
    {
        unknown000(0);
        bnet_impl_detail_ToValue_ctor_helper(this);
    }
}
}   // namespace ns_bnet_impl_RefCount_Release

// @f4 0x142597200  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/detail/FixedString.h:425
namespace ns_bnet_impl_detail_FixedString_Reset_10 {
// The C++ runtime's container base, as the game's DLL runtime exports it (iterator debugging off: no state).
namespace std
{
	struct _Container_base0
	{
		__declspec(dllimport) void _Orphan_all();
	};
}

// A byte vector laid out as the runtime's vector: first, last, end of storage.
struct ByteVector : std::_Container_base0
{
	char* m_first;  // 00
	char* m_last;   // 08
	char* m_end;    // 10

	void clear()
	{
		_Orphan_all();
		m_last = m_first;
	}
};

// A read position in the buffer: a byte pointer with an assignment.
struct ByteCursor
{
	char* m_ptr;  // 00

	ByteCursor& operator=(char* a_ptr)
	{
		m_ptr = a_ptr;
		return *this;
	}
};

// A byte buffer: the vector, a read position and a flag after it.
struct ByteBuffer
{
	ByteVector m_data;  // 00
	ByteCursor m_cursor; // 18
	bool m_flag;                  // 20

	void bnet_impl_detail_FixedString_Reset_10();
};

// Resets the buffer: no cursor, flag clear, the vector emptied.
void ByteBuffer::bnet_impl_detail_FixedString_Reset_10()
{
	m_cursor = 0;
	m_flag = false;
	m_data.clear();
}
}   // namespace ns_bnet_impl_detail_FixedString_Reset_10

// @f4 0x142597230  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/detail/FixedString.h:425
namespace ns_bnet_impl_detail_FixedString_Reset_256 {
// The C++ runtime's container base, as the game's DLL runtime exports it (iterator debugging off: no state).
namespace std
{
	struct _Container_base0
	{
		__declspec(dllimport) void _Orphan_all();
	};
}

// A byte vector laid out as the runtime's vector: first, last, end of storage.
struct ByteVector : std::_Container_base0
{
	char* m_first;  // 00
	char* m_last;   // 08
	char* m_end;    // 10

	void clear()
	{
		_Orphan_all();
		m_last = m_first;
	}
};

// A read position in the buffer: a byte pointer with an assignment.
struct ByteCursor
{
	char* m_ptr;  // 00

	ByteCursor& operator=(char* a_ptr)
	{
		m_ptr = a_ptr;
		return *this;
	}
};

// A byte buffer: the vector, a read position and a flag after it.
struct ByteBuffer
{
	ByteVector m_data;  // 00
	ByteCursor m_cursor; // 18
	bool m_flag;                  // 20

	void bnet_impl_detail_FixedString_Reset_256();
};

// Resets the buffer: no cursor, flag clear, the vector emptied.
void ByteBuffer::bnet_impl_detail_FixedString_Reset_256()
{
	m_cursor = 0;
	m_flag = false;
	m_data.clear();
}
}   // namespace ns_bnet_impl_detail_FixedString_Reset_256

// @f4 0x142597260  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/detail/FixedString.h:425
namespace ns_bnet_impl_detail_FixedString_Reset_512_0 {
// The C++ runtime's container base, as the game's DLL runtime exports it (iterator debugging off: no state).
namespace std
{
	struct _Container_base0
	{
		__declspec(dllimport) void _Orphan_all();
	};
}

// A byte vector laid out as the runtime's vector: first, last, end of storage.
struct ByteVector : std::_Container_base0
{
	char* m_first;  // 00
	char* m_last;   // 08
	char* m_end;    // 10

	void clear()
	{
		_Orphan_all();
		m_last = m_first;
	}
};

// A read position in the buffer: a byte pointer with an assignment.
struct ByteCursor
{
	char* m_ptr;  // 00

	ByteCursor& operator=(char* a_ptr)
	{
		m_ptr = a_ptr;
		return *this;
	}
};

// A byte buffer: the vector, a read position and a flag after it.
struct ByteBuffer
{
	ByteVector m_data;  // 00
	ByteCursor m_cursor; // 18
	bool m_flag;                  // 20

	void bnet_impl_detail_FixedString_Reset_512_0();
};

// Resets the buffer: no cursor, flag clear, the vector emptied.
void ByteBuffer::bnet_impl_detail_FixedString_Reset_512_0()
{
	m_cursor = 0;
	m_flag = false;
	m_data.clear();
}
}   // namespace ns_bnet_impl_detail_FixedString_Reset_512_0

// @f4 0x142597290  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/detail/FixedString.h:425
namespace ns_bnet_impl_detail_FixedString_Reset_50 {
// The C++ runtime's container base, as the game's DLL runtime exports it (iterator debugging off: no state).
namespace std
{
	struct _Container_base0
	{
		__declspec(dllimport) void _Orphan_all();
	};
}

// A byte vector laid out as the runtime's vector: first, last, end of storage.
struct ByteVector : std::_Container_base0
{
	char* m_first;  // 00
	char* m_last;   // 08
	char* m_end;    // 10

	void clear()
	{
		_Orphan_all();
		m_last = m_first;
	}
};

// A read position in the buffer: a byte pointer with an assignment.
struct ByteCursor
{
	char* m_ptr;  // 00

	ByteCursor& operator=(char* a_ptr)
	{
		m_ptr = a_ptr;
		return *this;
	}
};

// A byte buffer: the vector, a read position and a flag after it.
struct ByteBuffer
{
	ByteVector m_data;  // 00
	ByteCursor m_cursor; // 18
	bool m_flag;                  // 20

	void bnet_impl_detail_FixedString_Reset_50();
};

// Resets the buffer: no cursor, flag clear, the vector emptied.
void ByteBuffer::bnet_impl_detail_FixedString_Reset_50()
{
	m_cursor = 0;
	m_flag = false;
	m_data.clear();
}
}   // namespace ns_bnet_impl_detail_FixedString_Reset_50

// @f4 0x1425972c0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/detail/FixedString.h:425
namespace ns_bnet_impl_detail_FixedString_Reset_64 {
// The C++ runtime's container base, as the game's DLL runtime exports it (iterator debugging off: no state).
namespace std
{
	struct _Container_base0
	{
		__declspec(dllimport) void _Orphan_all();
	};
}

// A byte vector laid out as the runtime's vector: first, last, end of storage.
struct ByteVector : std::_Container_base0
{
	char* m_first;  // 00
	char* m_last;   // 08
	char* m_end;    // 10

	void clear()
	{
		_Orphan_all();
		m_last = m_first;
	}
};

// A read position in the buffer: a byte pointer with an assignment.
struct ByteCursor
{
	char* m_ptr;  // 00

	ByteCursor& operator=(char* a_ptr)
	{
		m_ptr = a_ptr;
		return *this;
	}
};

// A byte buffer: the vector, a read position and a flag after it.
struct ByteBuffer
{
	ByteVector m_data;  // 00
	ByteCursor m_cursor; // 18
	bool m_flag;                  // 20

	void bnet_impl_detail_FixedString_Reset_64();
};

// Resets the buffer: no cursor, flag clear, the vector emptied.
void ByteBuffer::bnet_impl_detail_FixedString_Reset_64()
{
	m_cursor = 0;
	m_flag = false;
	m_data.clear();
}
}   // namespace ns_bnet_impl_detail_FixedString_Reset_64

// @f4 0x1425972f0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/detail/FixedString.h:425
namespace ns_bnet_impl_detail_FixedString_Reset_96 {
// The C++ runtime's container base, as the game's DLL runtime exports it (iterator debugging off: no state).
namespace std
{
	struct _Container_base0
	{
		__declspec(dllimport) void _Orphan_all();
	};
}

// A byte vector laid out as the runtime's vector: first, last, end of storage.
struct ByteVector : std::_Container_base0
{
	char* m_first;  // 00
	char* m_last;   // 08
	char* m_end;    // 10

	void clear()
	{
		_Orphan_all();
		m_last = m_first;
	}
};

// A read position in the buffer: a byte pointer with an assignment.
struct ByteCursor
{
	char* m_ptr;  // 00

	ByteCursor& operator=(char* a_ptr)
	{
		m_ptr = a_ptr;
		return *this;
	}
};

// A byte buffer: the vector, a read position and a flag after it.
struct ByteBuffer
{
	ByteVector m_data;  // 00
	ByteCursor m_cursor; // 18
	bool m_flag;                  // 20

	void bnet_impl_detail_FixedString_Reset_96();
};

// Resets the buffer: no cursor, flag clear, the vector emptied.
void ByteBuffer::bnet_impl_detail_FixedString_Reset_96()
{
	m_cursor = 0;
	m_flag = false;
	m_data.clear();
}
}   // namespace ns_bnet_impl_detail_FixedString_Reset_96

// @f4 0x142597320  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/detail/FixedString.h:425
namespace ns_bnet_impl_detail_FixedString_Reset_128 {
// The C++ runtime's container base, as the game's DLL runtime exports it (iterator debugging off: no state).
namespace std
{
	struct _Container_base0
	{
		__declspec(dllimport) void _Orphan_all();
	};
}

// A byte vector laid out as the runtime's vector: first, last, end of storage.
struct ByteVector : std::_Container_base0
{
	char* m_first;  // 00
	char* m_last;   // 08
	char* m_end;    // 10

	void clear()
	{
		_Orphan_all();
		m_last = m_first;
	}
};

// A read position in the buffer: a byte pointer with an assignment.
struct ByteCursor
{
	char* m_ptr;  // 00

	ByteCursor& operator=(char* a_ptr)
	{
		m_ptr = a_ptr;
		return *this;
	}
};

// A byte buffer: the vector, a read position and a flag after it.
struct ByteBuffer
{
	ByteVector m_data;  // 00
	ByteCursor m_cursor; // 18
	bool m_flag;                  // 20

	void bnet_impl_detail_FixedString_Reset_128();
};

// Resets the buffer: no cursor, flag clear, the vector emptied.
void ByteBuffer::bnet_impl_detail_FixedString_Reset_128()
{
	m_cursor = 0;
	m_flag = false;
	m_data.clear();
}
}   // namespace ns_bnet_impl_detail_FixedString_Reset_128

// @f4 0x142597350  sdk/bethesdanet/bnet-sdk-cpp/include/ugc/detail/UgcAuthorFilterInfo.h:48
namespace ns_bnet_detail_UgcAuthorFilterInfo_SetAuthorName {
namespace std {
// The container base of the standard vector (internal MSVC type).  src: reasoned name
class _Container_base0 {
public:
    __declspec(dllimport) void _Orphan_all();
};
}

// The object holding the container.  src: reasoned name
struct UgcAuthorFilterInfo {
    void* m_authorName_m_dynamicBuffer__Myfirst;     // +0x00
    void* m_authorName_m_dynamicBuffer__Mylast;       // +0x08
    char pad10[0x08];
    void* m_authorName_m_length;   // +0x18
    uint8_t field20; // +0x20
    void SetAuthorName(void* arg);
};

void bnet_impl_detail_FixedString_Append_char_64(void* self, void* arg);

// Resets the container and forwards to the assignment helper.  src: reasoned name
void UgcAuthorFilterInfo::SetAuthorName(void* authorName)
{
    void*& slot = m_authorName_m_length;
    slot = NULL;
    field20 = 0;

    ((std::_Container_base0*)this)->_Orphan_all();

    m_authorName_m_dynamicBuffer__Mylast = m_authorName_m_dynamicBuffer__Myfirst;
    bnet_impl_detail_FixedString_Append_char_64(this, authorName);
}
}   // namespace ns_bnet_detail_UgcAuthorFilterInfo_SetAuthorName

// @f4 0x142597390  sdk/bethesdanet/bnet-sdk-cpp/include/ugc/UgcEditInfo.h:288
namespace ns_bnet_UgcEditInfo_SetDescription {
struct FixedString512
{
    char* pBegin;
    char* pEnd;
    char* pCapacity;
    uint64_t uiLength;
    char acBuffer[512];
};

extern void (*imp_Orphan_all_Container_base0_std_QEAAXXZ)(FixedString512* apContainer);
void bnet_impl_detail_FixedString_Append_char_512_1_0(FixedString512* apString, const char* apText);

namespace bnet {
class UgcEditInfo
{
public:
    void SetDescription(const char* description);

    char pad0[0xa8];
    FixedString512 kDescription;
    bool bDescriptionSet;
};

// src: PC_PDB_2019 0x142597390
void UgcEditInfo::SetDescription(const char* description)
{
    FixedString512* pString = &kDescription;
    pString->uiLength = 0;
    pString->acBuffer[0] = 0;
    imp_Orphan_all_Container_base0_std_QEAAXXZ(pString);
    pString->pEnd = pString->pBegin;
    bnet_impl_detail_FixedString_Append_char_512_1_0(pString, description);
    bDescriptionSet = true;
}
}
}   // namespace ns_bnet_UgcEditInfo_SetDescription

// @f4 0x1425973f0  sdk/bethesdanet/bnet-sdk-cpp/include/ugc/detail/UgcFilterInfo.h:157
namespace ns_bnet_detail_UgcFilterInfo_SetPlatform {
namespace std {
struct _Container_base0 {
    __declspec(dllimport) void _Orphan_all();
};
}

namespace bnet {
enum Platform {};
const char* PlatformEnumToString(Platform platform);
}

struct CharVector : public std::_Container_base0 {
    void clear() { _Orphan_all(); _Mylast = _Myfirst; }

    char* _Myfirst;     // 0x00
    char* _Mylast;      // 0x08
    char* _Myend;       // 0x10
};

struct FixedString10 {
    void bnet_impl_detail_FixedString_Append_char_10(const char* text);

    CharVector m_data;   // 0x00
    uint64_t m_length;             // 0x18
    char m_buffer[16];             // 0x20
};

struct UgcFilterInfo {
    void bnet_detail_UgcFilterInfo_SetPlatform(bnet::Platform platform);

    uint8_t pad00[0x1180];
    FixedString10 m_platform;    // 0x1180
};

// src: PC_PDB_2019 0x1425973f0 (bnet::_detail::UgcFilterInfo::SetPlatform)
void UgcFilterInfo::bnet_detail_UgcFilterInfo_SetPlatform(bnet::Platform platform)
{
    const char* text = bnet::PlatformEnumToString(platform);
    FixedString10& s = m_platform;
    s.m_length = 0;
    s.m_buffer[0] = 0;
    s.m_data.clear();
    s.bnet_impl_detail_FixedString_Append_char_10(text);
}
}   // namespace ns_bnet_detail_UgcFilterInfo_SetPlatform

// @f4 0x142597440  sdk/bethesdanet/bnet-sdk-cpp/include/ugc/detail/UgcFilterInfo.h:161
namespace ns_bnet_detail_UgcFilterInfo_SetProduct {
extern "C" void* imp_Orphan_all_Container_base0_std_QEAAXXZ;
extern "C" void bnet_impl_detail_FixedString_Append_char_128(void* self, void* arg);

struct Container {
    void* unk00;
    void* unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint8_t unk20;
};

extern "C" void bnet_detail_UgcFilterInfo_SetProduct(void* self, void* product)
{
    Container* c = reinterpret_cast<Container*>(reinterpret_cast<uint8_t*>(self) + 0x11B0);
    c->unk18 = 0;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    c->unk20 = 0;
    reinterpret_cast<void(__fastcall*)(void*)>(imp_Orphan_all_Container_base0_std_QEAAXXZ)(c);
    c->unk08 = c->unk00;
    bnet_impl_detail_FixedString_Append_char_128(c, product);
}
}   // namespace ns_bnet_detail_UgcFilterInfo_SetProduct

// @f4 0x142597490  sdk/bethesdanet/bnet-sdk-cpp/include/ugc/UgcCreationInfo.h:208
namespace ns_bnet_UgcCreationInfo_SetProductName {
namespace std {
    struct _Container_base0 {
        __declspec(dllimport) void _Orphan_all();
    };
}

struct VectorData : std::_Container_base0 {
    void* first;
    void* last;
    uint64_t unk10;
    void* storage;
    uint8_t flag;
};

struct UgcCreationInfo {
    uint8_t unk000[0x1368];
    uint8_t m_productNameSet;
    uint8_t unk369[7];
    VectorData m_productName;
    void SetProductName(void* arg);
};

void bnet_impl_detail_FixedString_Append_char_128(VectorData* self, void* arg);

void UgcCreationInfo::SetProductName(void* productName)
{
    VectorData* vec = &m_productName;
    m_productNameSet = 1;
    vec->storage = 0;
    (&vec->flag)[0] = 0;
    vec->_Orphan_all();
    vec->last = vec->first;
    bnet_impl_detail_FixedString_Append_char_128(vec, productName);
}
}   // namespace ns_bnet_UgcCreationInfo_SetProductName

// @f4 0x1425974e0  sdk/bethesdanet/bnet-sdk-cpp/include/ugc/detail/UgcFilterInfo.h:140
namespace ns_bnet_detail_UgcFilterInfo_SetSearchText {
extern "C" void* imp_Orphan_all_Container_base0_std_QEAAXXZ;
extern "C" void bnet_impl_detail_FixedString_Append_char_256(void* self, void* arg);

struct UgcFilterInfo {
    void* m_searchText_m_dynamicBuffer__Myfirst;
    void* m_searchText_m_dynamicBuffer__Mylast;
    uint8_t unk10[8];
    void* m_searchText_m_length;
    uint8_t unk20;
};

extern "C" void bnet_detail_UgcFilterInfo_SetSearchText(UgcFilterInfo* self, void* searchText)
{
    self->m_searchText_m_length = 0;
    (&self->unk20)[0] = 0;
    reinterpret_cast<void(__fastcall*)(void*)>(imp_Orphan_all_Container_base0_std_QEAAXXZ)(self);
    self->m_searchText_m_dynamicBuffer__Mylast = self->m_searchText_m_dynamicBuffer__Myfirst;
    bnet_impl_detail_FixedString_Append_char_256(self, searchText);
}
}   // namespace ns_bnet_detail_UgcFilterInfo_SetSearchText

// @f4 0x142597520  sdk/bethesdanet/bnet-sdk-cpp/include/ugc/UgcEditInfo.h:283
namespace ns_bnet_UgcEditInfo_SetTitle {
namespace std {
struct _Container_base0 {
    __declspec(dllimport) void _Orphan_all();
};
}

// Vector of pointers (std::vector layout): first, last, end.
struct PtrVectorStandIn : std::_Container_base0 {
    void **first;  // +0x00
    void **last;   // +0x08
    void **end;    // +0x10

    void clear()
    {
        this->_Orphan_all();
        last = first;
    }
};

struct UgcEditInfo {
    PtrVectorStandIn m_title;  // +0x00
    size_t m_title_m_length;            // +0x18
    volatile bool dirty;     // +0x20
    void *unk28;             // +0x28
    void *unk30;             // +0x30
    void *unk38;             // +0x38
    void *unk40;             // +0x40
    void *unk48;             // +0x48
    void *unk50;             // +0x50
    void *unk58;             // +0x58
    void *unk60;             // +0x60
    void *unk68;             // +0x68
    void *unk70;             // +0x70
    void *unk78;             // +0x78
    void *unk80;             // +0x80
    void *unk88;             // +0x88
    void *unk90;             // +0x90
    void *unk98;             // +0x98
    bool m_titleSet;              // +0xa0
    void SetTitle(void *arg);
};

void bnet_impl_detail_FixedString_Append_char_128(UgcEditInfo *self, void *arg);

// Empty the list, rebuild it from the argument, then mark it ready.
void UgcEditInfo::SetTitle(void *title)
{
    m_title_m_length = 0;
    dirty = false;
    m_title.clear();
    bnet_impl_detail_FixedString_Append_char_128(this, title);
    m_titleSet = true;
}
}   // namespace ns_bnet_UgcEditInfo_SetTitle

// @f4 0x1425975d0  bscore/BSTArray.inl:1300
namespace ns_BSTArray_Swap_BSStringT {
struct Record16 {
    uint8_t unknown000[0x10];
};

struct RecordArray {
    Record16* elements;
};

void BSTArrayInternal_SwapElements(Record16* first, Record16* second, Record16* result, uint64_t size);

void BSTArray_Swap_BSStringT(RecordArray* object, uint32_t aiIndex1, uint32_t aiIndex2)
{
    Record16 result;
    BSTArrayInternal_SwapElements(object->elements + aiIndex1, object->elements + aiIndex2, &result, sizeof(Record16));
}
}   // namespace ns_BSTArray_Swap_BSStringT

// @f4 0x142597610  bscore/BSTArray.inl:1231
namespace ns_BSTArrayInternal_SwapItems_Swap_BSStringT {
struct Arg;

// The helper's scratch space.  src: reasoned name
struct Scratch {
    void* value;
    void* extra;
};

void BSTArrayInternal_SwapElements(Arg* a, Arg* b, Scratch* scratch, uint32_t count);

// Forwards both arguments with scratch space and a fixed count.
void BSTArrayInternal_SwapItems_Swap_BSStringT(Arg* apItem1, Arg* apItem2)
{
    Scratch tempBuffer;
    BSTArrayInternal_SwapElements(apItem1, apItem2, &tempBuffer, 16);
}
}   // namespace ns_BSTArrayInternal_SwapItems_Swap_BSStringT

// @f4 0x142597630  VC/vector:824
namespace ns_std_vector_char_bnet_impl_StdAllocator_char_Assign_rv {
namespace std {
struct __declspec(dllimport) _Container_base0 {
    void _Swap_all(_Container_base0& right);
};
}

// A std::vector of pointers, as laid out by the C++ library.
struct PointerVector : std::_Container_base0 {
    void** first;
    void** last;
    void** end;

    void AssignMove(PointerVector& right);
};

// src: reasoned name (std::vector move assignment: takes over the other vector's storage)
void PointerVector::AssignMove(PointerVector& _Right)
{
    _Swap_all(_Right);
    first = _Right.first;
    last = _Right.last;
    end = _Right.end;
    _Right.first = 0;
    _Right.last = 0;
    _Right.end = 0;
}
}   // namespace ns_std_vector_char_bnet_impl_StdAllocator_char_Assign_rv

// @f4 0x142597740  VC/functional:239
namespace ns_std_Func_impl_Copy_Callable_obj_Bind_1_BSModsManager {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
namespace std
{
	__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	char pad20[0x18];
	unsigned __int64 u38;
	char pad40[0x8];
};
extern void* std_Func_impl_vftable_Callable_obj_Bind_1_4[];

Object* std_Func_impl_Copy_Callable_obj_Bind_1_BSModsManager(Object* apThis, void* _Where)
{
	if (!_Where)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		_Where = MemoryManager_Instance_cbuffer.Allocate(0x48, 0, false);
		if (!_Where)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(_Where);
	pObject->pVtable = std_Func_impl_vftable_Callable_obj_Bind_1_4;
	pObject->u8 = apThis->u8;
	pObject->u10 = apThis->u10;
	pObject->u18 = apThis->u18;
	pObject->u38 = apThis->u38;
	return pObject;
}
}   // namespace ns_std_Func_impl_Copy_Callable_obj_Bind_1_BSModsManager

// @f4 0x1425977d0  VC/functional:239
namespace ns_std_Func_impl_Copy_Callable_obj_Bind_1_BSModsManager_2 {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
namespace std
{
	__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	char pad20[0x18];
	unsigned __int64 u38;
	char pad40[0x8];
};
extern void* std_Func_impl_vftable_Callable_obj_Bind_1_3[];

Object* std_Func_impl_Copy_BSModsManager_BSUserContent(Object* apThis, void* _Where)
{
	if (!_Where)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		_Where = MemoryManager_Instance_cbuffer.Allocate(0x48, 0, false);
		if (!_Where)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(_Where);
	pObject->pVtable = std_Func_impl_vftable_Callable_obj_Bind_1_3;
	pObject->u8 = apThis->u8;
	pObject->u10 = apThis->u10;
	pObject->u18 = apThis->u18;
	pObject->u38 = apThis->u38;
	return pObject;
}
}   // namespace ns_std_Func_impl_Copy_Callable_obj_Bind_1_BSModsManager_2

// @f4 0x142597860  VC/functional:239
namespace ns_std_Func_impl_Copy_Callable_obj_Bind_1_BSModsManager_3 {
// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
// Initialise the heap singleton.
void MemoryManager_UpdateInitState(void* heap, int* state);
// Allocate from the heap: size, alignment, aligned.
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);

// vftable of std::_Func_impl<_Callable_obj<_Bind<..., BSPlatform::BSModsManager ...>>> (src: RTTI)
extern const void* const std_Func_impl_vftable_Callable_obj_Bind_1_2[];

// Stand-in for the std::function implementation object holding
// std::bind(&BSPlatform::BSModsManager::<callback>, manager, _1, _2, _3, result, content).
struct ModsManagerBoundCallback
{
    const void* const* vftable;  // 00
    void* method;                // 08 member function pointer
    void* methodAdjust;          // 10
    void* manager;               // 18
    void* placeholders[3];       // 20
    void* boundArg;              // 38
    void* unused40;              // 40

    ModsManagerBoundCallback* Copy(void* where) const;
};

// src: RTTI - std::_Func_impl<...>::_Copy, virtual slot 0: copy the callable into `where`, or a new heap block.
ModsManagerBoundCallback* ModsManagerBoundCallback::Copy(void* _Where) const
{
    if (_Where == NULL)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        _Where = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(ModsManagerBoundCallback), 0, false);
        if (_Where == NULL)
        {
            std::_Xbad_alloc();
        }
    }
    ModsManagerBoundCallback* copy = static_cast<ModsManagerBoundCallback*>(_Where);
    copy->vftable = std_Func_impl_vftable_Callable_obj_Bind_1_2;
    copy->method = method;
    copy->methodAdjust = methodAdjust;
    copy->manager = manager;
    copy->boundArg = boundArg;
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_Callable_obj_Bind_1_BSModsManager_3

// @f4 0x1425978f0  VC/functional:239
namespace ns_std_Func_impl_Copy_Pmf_wrap_BSModsManager {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
namespace std
{
	__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned __int64 u10;
	char pad18[0x10];
	unsigned __int64 u28;
	char pad30[0x8];
};
extern void* std_Func_impl_vftable_Pmf_wrap_BSModsManager[];

Object* std_Func_impl_Copy_Pmf_wrap_BSModsManager(Object* apThis, void* _Where)
{
	if (!_Where)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		_Where = MemoryManager_Instance_cbuffer.Allocate(0x38, 0, false);
		if (!_Where)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(_Where);
	pObject->pVtable = std_Func_impl_vftable_Pmf_wrap_BSModsManager;
	pObject->u8 = apThis->u8;
	pObject->u10 = apThis->u10;
	pObject->u28 = apThis->u28;
	return pObject;
}
}   // namespace ns_std_Func_impl_Copy_Pmf_wrap_BSModsManager

// @f4 0x142597970  VC/functional:239
namespace ns_std_Func_impl_Copy_BSModsManager_3 {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
namespace std
{
	__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned __int64 u10;
	char pad18[0x18];
	unsigned __int64 u30;
	char pad38[0x8];
};
extern void* std_Func_impl_vftable_BSModsManager_3[];

Object* std_Func_impl_Copy_BSModsManager_3(Object* apThis, void* _Where)
{
	if (!_Where)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		_Where = MemoryManager_Instance_cbuffer.Allocate(0x40, 0, false);
		if (!_Where)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(_Where);
	pObject->pVtable = std_Func_impl_vftable_BSModsManager_3;
	pObject->u8 = apThis->u8;
	pObject->u10 = apThis->u10;
	pObject->u30 = apThis->u30;
	return pObject;
}
}   // namespace ns_std_Func_impl_Copy_BSModsManager_3

// @f4 0x1425979f0  VC/functional:239
namespace ns_std_Func_impl_Copy_Callable_obj_Bind_1_BSModsManager_4 {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
namespace std
{
	__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	char pad20[0x18];
	unsigned __int64 u38;
	char pad40[0x8];
};
extern void* std_Func_impl_vftable_Callable_obj_Bind_1[];

Object* std_Func_impl_Copy_Callable_obj_Bind_1_BSModsManager_2(Object* apThis, void* _Where)
{
	if (!_Where)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		_Where = MemoryManager_Instance_cbuffer.Allocate(0x48, 0, false);
		if (!_Where)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(_Where);
	pObject->pVtable = std_Func_impl_vftable_Callable_obj_Bind_1;
	pObject->u8 = apThis->u8;
	pObject->u10 = apThis->u10;
	pObject->u18 = apThis->u18;
	pObject->u38 = apThis->u38;
	return pObject;
}
}   // namespace ns_std_Func_impl_Copy_Callable_obj_Bind_1_BSModsManager_4

// @f4 0x142597ae0  VC/functional:239
namespace ns_std_Func_impl_Delete_this_Callable_obj_Bind_1_BSModsManager {
// src: RTTI. std::_Func_impl<std::_Callable_obj<std::_Bind<..., BSPlatform::BSModsManager member function, ...>>,
// std::allocator<std::function<void (BSPlatform::BNetResult, unsigned __int64, const BSTArray<BSStringT<char>>&)>>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block
// through the MemoryManager).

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

struct ModsManagerStringArrayBindFuncImpl
{
    virtual ModsManagerStringArrayBindFuncImpl* _Copy(void* where) = 0;
    virtual ModsManagerStringArrayBindFuncImpl* _Move(void* where) = 0;
    virtual void _Do_call(int result, unsigned __int64 context, const void* strings) = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~ModsManagerStringArrayBindFuncImpl() {}

    MemoryManagerAllocator allocator;
};

void ModsManagerStringArrayBindFuncImpl::_Delete_this(bool _Deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_Callable_obj_Bind_1_BSModsManager

// @f4 0x142597b40  VC/functional:239
namespace ns_std_Func_impl_Delete_this_Callable_obj_Bind_1_BSModsManager_2 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<std::_Bind<..., BSPlatform::BSModsManager member function, ...>>,
// std::allocator<std::function<void (BSPlatform::BNetResult, unsigned __int64, const BSTArray<BSPlatform::BSUserContent>&)>>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block
// through the MemoryManager).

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

struct ModsManagerUserContentArrayBindFuncImpl
{
    virtual ModsManagerUserContentArrayBindFuncImpl* _Copy(void* where) = 0;
    virtual ModsManagerUserContentArrayBindFuncImpl* _Move(void* where) = 0;
    virtual void _Do_call(int result, unsigned __int64 context, const void* contents) = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~ModsManagerUserContentArrayBindFuncImpl() {}

    MemoryManagerAllocator allocator;
};

void ModsManagerUserContentArrayBindFuncImpl::_Delete_this(bool _Deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_Callable_obj_Bind_1_BSModsManager_2

// @f4 0x142597ba0  VC/functional:239
namespace ns_std_Func_impl_Delete_this_Callable_obj_Bind_1_BSModsManager_3 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<std::_Bind<..., BSPlatform::BSModsManager member function, ...>>,
// std::allocator<std::function<void (BSPlatform::BNetResult, unsigned __int64, const BSPlatform::BSUserContent&)>>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block
// through the MemoryManager).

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

struct ModsManagerUserContentBindFuncImpl
{
    virtual ModsManagerUserContentBindFuncImpl* _Copy(void* where) = 0;
    virtual ModsManagerUserContentBindFuncImpl* _Move(void* where) = 0;
    virtual void _Do_call(int result, unsigned __int64 context, const void* content) = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~ModsManagerUserContentBindFuncImpl() {}

    MemoryManagerAllocator allocator;
};

void ModsManagerUserContentBindFuncImpl::_Delete_this(bool _Deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_Callable_obj_Bind_1_BSModsManager_3

// @f4 0x142597c00  VC/functional:239
namespace ns_std_Func_impl_Delete_this_Pmf_wrap_BSModsManager {
// src: RTTI. std::_Func_impl<std::_Callable_obj<std::_Bind<..., BSPlatform::BSModsManager member function, ...>>,
// std::allocator<std::function<void (BSPlatform::BNetResult, unsigned __int64)>>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block
// through the MemoryManager).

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

struct ModsManagerResultBindFuncImpl
{
    virtual ModsManagerResultBindFuncImpl* _Copy(void* where) = 0;
    virtual ModsManagerResultBindFuncImpl* _Move(void* where) = 0;
    virtual void _Do_call(int result, unsigned __int64 context) = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~ModsManagerResultBindFuncImpl() {}

    MemoryManagerAllocator allocator;
};

void ModsManagerResultBindFuncImpl::_Delete_this(bool _Deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_Pmf_wrap_BSModsManager

// @f4 0x142597c60  VC/functional:239
namespace ns_std_Func_impl_Delete_this_BSModsManager_3 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<std::_Bind<..., BSPlatform::BSModsManager member function, ...>>,
// std::allocator<std::function<void (BSPlatform::BNetResult, unsigned __int64, const char*)>>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block
// through the MemoryManager).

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

struct ModsManagerStringBindFuncImpl
{
    virtual ModsManagerStringBindFuncImpl* _Copy(void* where) = 0;
    virtual ModsManagerStringBindFuncImpl* _Move(void* where) = 0;
    virtual void _Do_call(int result, unsigned __int64 context, const char* text) = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~ModsManagerStringBindFuncImpl() {}

    MemoryManagerAllocator allocator;
};

void ModsManagerStringBindFuncImpl::_Delete_this(bool _Deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_BSModsManager_3

// @f4 0x142597cc0  VC/functional:239
namespace ns_std_Func_impl_Delete_this_Callable_obj_Bind_1_BSModsManager_4 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<std::_Bind<..., BSModsManager member function, ...>>,
// std::allocator<std::function<void (BSPlatform::BNetResult, unsigned __int64, const char*)>>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block
// through the MemoryManager).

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

struct ModsManagerStringResultOutBindFuncImpl
{
    virtual ModsManagerStringResultOutBindFuncImpl* _Copy(void* where) = 0;
    virtual ModsManagerStringResultOutBindFuncImpl* _Move(void* where) = 0;
    virtual void _Do_call(int result, unsigned __int64 context, const char* text) = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~ModsManagerStringResultOutBindFuncImpl() {}

    MemoryManagerAllocator allocator;
};

void ModsManagerStringResultOutBindFuncImpl::_Delete_this(bool _Deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_Callable_obj_Bind_1_BSModsManager_4

// @f4 0x142597d30  VC/vector:1478
namespace ns_std_vector_Destroy_FixedString_10 {
extern "C" {
    extern void (*imp_Orphan_all_Container_base0_std_QEAAXXZ)(void* p);
    extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* p);
}

struct Elem {
    void* buf;
    void* last;
    void* end;
    uint8_t pad18[0x18];

    void Destroy() {
        if (buf) {
            imp_Orphan_all_Container_base0_std_QEAAXXZ(this);
            bnet_impl_detail_ToValue_ctor_helper(buf);
            buf = NULL;
            last = NULL;
            end = NULL;
        }
    }
};


// src: reasoned name
void DestroyRange(void* unused, Elem* cur, Elem* end);


// Destroys and frees element buffers across [cur, end) with stride 0x30.
void DestroyRange(void* unused, Elem* _First, Elem* _Last)
{
    for (; _First != _Last; ++_First) {
        if (_First) {
            _First->Destroy();
        }
    }
}
}   // namespace ns_std_vector_Destroy_FixedString_10

// @f4 0x142597da0  VC/vector:1478
namespace ns_std_vector_Destroy_FixedString_32 {
extern "C" {
    extern void (*imp_Orphan_all_Container_base0_std_QEAAXXZ)(void* p);
    extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* p);
}

struct Elem {
    void* buf;
    void* last;
    void* end;
    uint8_t pad18[0x28];

    void Destroy() {
        if (buf) {
            imp_Orphan_all_Container_base0_std_QEAAXXZ(this);
            bnet_impl_detail_ToValue_ctor_helper(buf);
            buf = NULL;
            last = NULL;
            end = NULL;
        }
    }
};


// src: reasoned name
void DestroyRange(void* unused, Elem* cur, Elem* end);


// Destroys and frees element buffers across [cur, end) with stride 0x40.
void DestroyRange(void* unused, Elem* _First, Elem* _Last)
{
    for (; _First != _Last; ++_First) {
        if (_First) {
            _First->Destroy();
        }
    }
}
}   // namespace ns_std_vector_Destroy_FixedString_32

// @f4 0x142597e10  VC/vector:1478
namespace ns_std_vector_Destroy_FixedString_64 {
extern "C" {
    extern void (*imp_Orphan_all_Container_base0_std_QEAAXXZ)(void* p);
    extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* p);
}

struct Elem {
    void* buf;
    void* last;
    void* end;
    uint8_t pad18[0x48];

    void Destroy() {
        if (buf) {
            imp_Orphan_all_Container_base0_std_QEAAXXZ(this);
            bnet_impl_detail_ToValue_ctor_helper(buf);
            buf = NULL;
            last = NULL;
            end = NULL;
        }
    }
};


// src: reasoned name
void DestroyRange(void* unused, Elem* cur, Elem* end);


// Destroys and frees element buffers across [cur, end) with stride 0x60.
void DestroyRange(void* unused, Elem* _First, Elem* _Last)
{
    for (; _First != _Last; ++_First) {
        if (_First) {
            _First->Destroy();
        }
    }
}
}   // namespace ns_std_vector_Destroy_FixedString_64

// @f4 0x142597e80  VC/vector:1478
namespace ns_std_vector_Destroy_FixedString_128 {
extern "C" {
    extern void (*imp_Orphan_all_Container_base0_std_QEAAXXZ)(void* p);
    extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* p);
}

struct Elem {
    void* buf;
    void* last;
    void* end;
    uint8_t pad18[0x88];

    void Destroy() {
        if (buf) {
            imp_Orphan_all_Container_base0_std_QEAAXXZ(this);
            bnet_impl_detail_ToValue_ctor_helper(buf);
            buf = NULL;
            last = NULL;
            end = NULL;
        }
    }
};


// src: reasoned name
void DestroyRange(void* unused, Elem* cur, Elem* end);


// Destroys and frees element buffers across [cur, end) with stride 0xa0.
void DestroyRange(void* unused, Elem* _First, Elem* _Last)
{
    for (; _First != _Last; ++_First) {
        if (_First) {
            _First->Destroy();
        }
    }
}
}   // namespace ns_std_vector_Destroy_FixedString_128

// @f4 0x142597f00  VC/functional:239
namespace ns_std_Func_impl_Do_call_Callable_obj_Bind_1_BSModsManager {
struct Object {
    uint8_t unknown000[8];
    void (*unknown008)(void*, uint32_t, void*, void*, uint64_t, uint64_t);
    uint64_t unknown010;
    uint64_t unknown018;
    uint8_t unknown020[0x18];
    void* unknown038;
};

void std_Func_impl_Do_call_Callable_obj_Bind_1_BSModsManager(Object* object, const uint32_t& _V0, void* const& _V1, void* _V2)
{
    object->unknown008(object->unknown038, _V0, _V1, _V2, object->unknown018, object->unknown010);
}
}   // namespace ns_std_Func_impl_Do_call_Callable_obj_Bind_1_BSModsManager

// @f4 0x142597f30  VC/functional:239
namespace ns_std_Func_impl_Do_call_Callable_obj_Bind_1_BSModsManager_2 {
struct Object {
    uint8_t unknown000[8];
    void (*unknown008)(void*, uint32_t, void*, void*, uint64_t, uint64_t);
    uint64_t unknown010;
    uint64_t unknown018;
    uint8_t unknown020[0x18];
    void* unknown038;
};

void std_Func_impl_Do_call_Callable_obj_Bind_1_BSModsManager_2(Object* object, const uint32_t& _V0, void* const& _V1, void* _V2)
{
    object->unknown008(object->unknown038, _V0, _V1, _V2, object->unknown018, object->unknown010);
}
}   // namespace ns_std_Func_impl_Do_call_Callable_obj_Bind_1_BSModsManager_2

// @f4 0x142597f60  VC/functional:239
namespace ns_std_Func_impl_Do_call_Callable_obj_Bind_1_BSModsManager_3 {
struct Object {
    uint8_t unknown000[8];
    void (*unknown008)(void*, uint32_t, void*, void*, uint64_t, uint64_t);
    uint64_t unknown010;
    uint64_t unknown018;
    uint8_t unknown020[0x18];
    void* unknown038;
};

void std_Func_impl_Do_call_Callable_obj_Bind_1_BSModsManager_3(Object* object, const uint32_t& _V0, void* const& _V1, void* _V2)
{
    object->unknown008(object->unknown038, _V0, _V1, _V2, object->unknown018, object->unknown010);
}
}   // namespace ns_std_Func_impl_Do_call_Callable_obj_Bind_1_BSModsManager_3

// @f4 0x142597f90  VC/functional:239
extern "C" {
}

void std_Func_impl_Do_call_Pmf_wrap_BSModsManager(void* rcx, void* rdx, void* r8) {
    void* r9 = *(void**)((uint8_t*)rcx + 0x10);
    void* r8_ptr = *(void**)(r8);
    uint32_t edx = *(uint32_t*)(rdx);
    void* rax = rcx;
    void* rcx_new = *(void**)((uint8_t*)rcx + 0x28);

    void (*vtable_call)(void*, uint32_t, void*, void*) = (void (*)(void*, uint32_t, void*, void*))(*(void**)((uint8_t*)rax + 8));
    vtable_call(rcx_new, edx, r8_ptr, r9);
}

// @f4 0x142597fb0  VC/functional:239
typedef void (*std_Func_impl_Do_call_BSModsManager_3_Fn)(void* target, uint32_t a, void* b, void* c, void* user);

// Reasoned: a bound callback; invokes it on the target (0x30) with the user data (0x10).
struct std_Func_impl_Do_call_BSModsManager_3_Callback
{
    void std_Func_impl_Do_call_BSModsManager_3(const uint32_t* a, void* const* b, void* const* c);

    uint64_t         unk00;
    std_Func_impl_Do_call_BSModsManager_3_Fn fn;     // 0x08
    void*            user;   // 0x10
    uint8_t          unk18[0x18];
    void*            target; // 0x30
};

void std_Func_impl_Do_call_BSModsManager_3_Callback::std_Func_impl_Do_call_BSModsManager_3(const uint32_t* a, void* const* b, void* const* c)
{
    fn(target, *a, *b, *c, user);
}

// @f4 0x142597fe0  VC/functional:239
namespace ns_std_Func_impl_Do_call_Callable_obj_Bind_1_BSModsManager_4 {
struct Object {
    uint8_t unknown000[8];
    void (*unknown008)(void*, uint32_t, void*, void*, uint64_t, uint64_t);
    uint64_t unknown010;
    uint64_t unknown018;
    uint8_t unknown020[0x18];
    void* unknown038;
};

void std_Func_impl_Do_call_Callable_obj_Bind_1_BSModsManager_4(Object* object, const uint32_t& _V0, void* const& _V1, void* const& _V2)
{
    object->unknown008(object->unknown038, _V0, _V1, _V2, object->unknown018, object->unknown010);
}
}   // namespace ns_std_Func_impl_Do_call_Callable_obj_Bind_1_BSModsManager_4

// @f4 0x142598160  VC/functional:239
// A linked node whose second link field sits at offset 0x08.
struct LinkedObjectC {
    void* unk00;
    void* unk08;
};

// Returns the address of the node's second link field.
void** std_Func_impl_Get_Callable_obj_Bind_1_BSModsManager(LinkedObjectC* self)
{
    return &self->unk08;
}

// @f4 0x142598170  VC/functional:239
// A linked node whose forward link sits at offset 0x08.
struct LinkedObjectD {
    void* unk00;
    void* unk08;
};

// Returns the address of the node's link field.
void** std_Func_impl_Get_Callable_obj_Bind_1_BSModsManager_2(LinkedObjectD* self)
{
    return &self->unk08;
}

// @f4 0x142598180  VC/functional:239
namespace ns_std_Func_impl_Get_Callable_obj_Bind_1_BSModsManager_3 {
// src: reasoned name: accessor returning the address of the member at offset 0x08.

struct StdFuncImpl {
    void* m_vftable;  // 0x00
    void* m_value;    // 0x08
};

void** std_Func_impl_Get_Callable_obj_Bind_1_BSModsManager_3(StdFuncImpl* self) {
    return &self->m_value;
}
}   // namespace ns_std_Func_impl_Get_Callable_obj_Bind_1_BSModsManager_3

// @f4 0x142598190  VC/functional:239
namespace ns_std_Func_impl_Get_Pmf_wrap_BSModsManager {
// src: reasoned name: accessor returning the address of the member at offset 0x08.

struct StdFuncImpl {
    void* m_vftable;  // 0x00
    void* m_value;    // 0x08
};

void** std_Func_impl_Get_Pmf_wrap_BSModsManager(StdFuncImpl* self) {
    return &self->m_value;
}
}   // namespace ns_std_Func_impl_Get_Pmf_wrap_BSModsManager

// @f4 0x1425981a0  VC/functional:239
// The callable node whose data pointer sits at offset 0x08.
struct FuncImplHolder {
    void* unk00;
    void* unk08;
};

// Returns the address of the node's second field.
void** std_Func_impl_Get_BSModsManager_3(FuncImplHolder* self)
{
    return &self->unk08;
}

// @f4 0x1425981b0  VC/functional:239
namespace ns_std_Func_impl_Get_Callable_obj_Bind_1_BSModsManager_4 {
// src: reasoned name: accessor returning the address of the member at offset 0x08.

struct StdFuncImpl {
    void* m_vftable;  // 0x00
    void* m_value;  // 0x08
};

void** std_Func_impl_Get_Callable_obj_Bind_1_BSModsManager_4(StdFuncImpl* self) {
    return &self->m_value;
}
}   // namespace ns_std_Func_impl_Get_Callable_obj_Bind_1_BSModsManager_4

// @f4 0x1425981c0  VC/tuple:521
void* std_tuple_Get_rest_BSStringT_char_1_BSModsManager(void* value)
{
    return value;
}

// @f4 0x1425981d0  VC/tuple:521
void* std_tuple_Get_rest_BSStringT_char_1_BSModsManager_2(void* value)
{
    return value;
}

// @f4 0x1425981e0  VC/tuple:521
// Returns its argument unchanged.
void* std_tuple_Get_rest_BSTArray_BSStringT_char_BSModsManager(void* object)
{
    return object;
}

// @f4 0x1425981f0  VC/tuple:521
void* std_tuple_Get_rest_BSTArray_BSStringT_char_BSModsManager_2(void* value)
{
    return value;
}

// @f4 0x142598200  VC/tuple:521
void* std_tuple_Get_rest_BSTArray_BSPlatform_BSUserContent_BSModsManager(void* value)
{
    return value;
}

// @f4 0x142598210  VC/tuple:521
void* std_tuple_Get_rest_BSTArray_BSPlatform_BSUserContent_BSModsManager_2(void* value)
{
    return value;
}

// @f4 0x142598220  VC/tuple:521
// Returns its argument unchanged.
void* std_tuple_Get_rest_BSPlatform_BSModsManager_Ph_BSModsManager(void* object)
{
    return object;
}

// @f4 0x142598230  VC/tuple:521
// Returns its argument unchanged.
void* std_tuple_Get_rest_BSPlatform_BSModsManager_Ph_BSModsManager_2(void* object)
{
    return object;
}

// @f4 0x142598240  VC/tuple:521
// Returns its argument unchanged.
void* std_tuple_Get_rest_BSPlatform_BSModsManager_Ph_BSModsManager_3(void* object)
{
    return object;
}

// @f4 0x142598250  VC/tuple:521
// Returns its argument unchanged.
void* std_tuple_Get_rest_BSPlatform_BSModsManager_Ph_BSModsManager_4(void* object)
{
    return object;
}

// @f4 0x142598260  VC/tuple:521
// Returns its argument unchanged.
void* std_tuple_Get_rest_BSPlatform_BSModsManager_Ph_BSModsManager_5(void* object)
{
    return object;
}

// @f4 0x142598270  VC/tuple:521
void* std_tuple_Get_rest_BSPlatform_BSModsManager_Ph_BSModsManager_6(void* value)
{
    return value;
}

// @f4 0x142598280  VC/tuple:521
void* std_tuple_Get_rest_BSPlatform_BSModsManager_Ph_BSModsManager_7(void* value)
{
    return value;
}

// @f4 0x142598290  VC/tuple:521
void* std_tuple_Get_rest_BSPlatform_BSModsManager_Ph_BSModsManager_8(void* value)
{
    return value;
}

// @f4 0x1425982a0  VC/tuple:521
// Returns its argument unchanged.
void* std_tuple_Get_rest_BSPlatform_BSModsManager_Ph_BSModsManager_9(void* object)
{
    return object;
}

// @f4 0x1425982b0  VC/tuple:521
void* std_tuple_Get_rest_BSPlatform_BSModsManager_Ph_BSModsManager_10(void* value)
{
    return value;
}

// @f4 0x1425982c0  VC/tuple:521
void* std_tuple_Get_rest_BSPlatform_BSModsManager_Ph_BSModsManager_11(void* value)
{
    return value;
}

// @f4 0x1425982d0  VC/tuple:521
void* std_tuple_Get_rest_BSPlatform_BSModsManager_Ph_BSModsManager_12(void* value)
{
    return value;
}

// @f4 0x1425982e0  VC/tuple:521
// Returns its argument unchanged.
void* std_tuple_Get_rest_BSPlatform_BSUserContent_BSModsManager(void* object)
{
    return object;
}

// @f4 0x1425982f0  VC/tuple:521
void* std_tuple_Get_rest_BSPlatform_BSUserContent_BSModsManager_2(void* value)
{
    return value;
}

// @f4 0x142598300  VC/tuple:521
void* std_tuple_Get_rest_BSPlatform_BNetResult_BSStringT_BSModsManager(void* value)
{
    return value;
}

// @f4 0x142598310  VC/tuple:521
// Returns its argument unchanged.
void* std_tuple_Get_rest_BSPlatform_BNetResult_BSStringT_BSModsManager_2(void* object)
{
    return object;
}

// @f4 0x142598320  VC/tuple:521
void* std_tuple_Get_rest_BSPlatform_BNetResult_BSTArray_BSModsManager(void* value)
{
    return value;
}

// @f4 0x142598330  VC/tuple:521
void* std_tuple_Get_rest_BSPlatform_BNetResult_BSTArray_BSModsManager_2(void* value)
{
    return value;
}

// @f4 0x142598340  VC/tuple:521
void* std_tuple_Get_rest_BSPlatform_BNetResult_BSTArray_BSModsManager_3(void* value)
{
    return value;
}

// @f4 0x142598350  VC/tuple:521
// Returns its argument unchanged.
void* std_tuple_Get_rest_BSPlatform_BNetResult_BSTArray_BSModsManager_4(void* object)
{
    return object;
}

// @f4 0x142598360  VC/tuple:521
void* std_tuple_Get_rest_BSPlatform_BNetResult_BSUserContent_BSModsManager(void* value)
{
    return value;
}

// @f4 0x142598370  VC/tuple:521
void* std_tuple_Get_rest_BSPlatform_BNetResult_BSUserContent_BSModsManager_2(void* value)
{
    return value;
}

// @f4 0x142598380  VC/tuple:521
void* std_tuple_Get_rest_BSPlatform_BNetResult_BSModsManager(void* value)
{
    return value;
}

// @f4 0x142598390  VC/tuple:521
// Returns its argument unchanged.
void* std_tuple_Get_rest_BSPlatform_BNetResult_BSModsManager_2(void* object)
{
    return object;
}

// @f4 0x1425983a0  VC/tuple:521
void* std_tuple_Get_rest_Ph_1_2_BSModsManager(void* value)
{
    return value;
}

// @f4 0x1425983b0  VC/tuple:521
void* std_tuple_Get_rest_Ph_1_2_BSModsManager_2(void* value)
{
    return value;
}

// @f4 0x1425983c0  VC/tuple:521
void* std_tuple_Get_rest_Ph_1_2_BSModsManager_3(void* value)
{
    return value;
}

// @f4 0x1425983d0  VC/tuple:521
// Returns its argument unchanged.
void* std_tuple_Get_rest_Ph_1_2_BSModsManager_4(void* object)
{
    return object;
}

// @f4 0x1425983e0  VC/tuple:521
void* std_tuple_Get_rest_Ph_1_2_BSModsManager_5(void* value)
{
    return value;
}

// @f4 0x1425983f0  VC/tuple:521
void* std_tuple_Get_rest_Ph_1_2_BSModsManager_6(void* value)
{
    return value;
}

// @f4 0x142598400  VC/tuple:521
// Returns its argument unchanged.
void* std_tuple_Get_rest_Ph_1_2_BSModsManager_7(void* object)
{
    return object;
}

// @f4 0x142598410  VC/tuple:521
void* std_tuple_Get_rest_Ph_1_2_BSModsManager_8(void* value)
{
    return value;
}

// @f4 0x142598420  VC/tuple:521
void* std_tuple_Get_rest_Ph_1_2_BSModsManager_9(void* value)
{
    return value;
}

// @f4 0x142598430  VC/tuple:521
void* std_tuple_Get_rest_Ph_1_2_BSModsManager_10(void* value)
{
    return value;
}

// @f4 0x142598440  VC/tuple:521
// Returns its argument unchanged.
void* std_tuple_Get_rest_Ph_1_2_BSModsManager_11(void* object)
{
    return object;
}

// @f4 0x142598450  VC/tuple:521
void* std_tuple_Get_rest_Ph_1_2_BSModsManager_12(void* value)
{
    return value;
}

// @f4 0x142598460  VC/tuple:521
void* std_tuple_Get_rest_Ph_2_BSPlatform_BSModsManager(void* value)
{
    return value;
}

// @f4 0x142598470  VC/tuple:521
void* std_tuple_Get_rest_Ph_2_BSPlatform_BSModsManager_2(void* value)
{
    return value;
}

// @f4 0x142598480  VC/tuple:521
// Returns its argument unchanged.
void* std_tuple_Get_rest_Ph_2_3_BSModsManager(void* object)
{
    return object;
}

// @f4 0x142598490  VC/tuple:521
void* std_tuple_Get_rest_Ph_2_3_BSModsManager_2(void* value)
{
    return value;
}

// @f4 0x1425984a0  VC/tuple:521
void* std_tuple_Get_rest_Ph_2_3_BSModsManager_3(void* value)
{
    return value;
}

// @f4 0x1425984b0  VC/tuple:521
void* std_tuple_Get_rest_Ph_2_3_BSModsManager_4(void* value)
{
    return value;
}

// @f4 0x1425984c0  VC/tuple:521
// Returns its argument unchanged.
void* std_tuple_Get_rest_Ph_2_3_BSModsManager_5(void* object)
{
    return object;
}

// @f4 0x1425984d0  VC/tuple:521
void* std_tuple_Get_rest_Ph_2_3_BSModsManager_6(void* value)
{
    return value;
}

// @f4 0x1425984e0  VC/tuple:521
void* std_tuple_Get_rest_Ph_2_3_BSModsManager_7(void* value)
{
    return value;
}

// @f4 0x1425984f0  VC/tuple:521
// Returns its argument unchanged.
void* std_tuple_Get_rest_Ph_2_3_BSModsManager_8(void* object)
{
    return object;
}

// @f4 0x142598500  VC/tuple:521
void* std_tuple_Get_rest_Ph_2_3_BSModsManager_9(void* value)
{
    return value;
}

// @f4 0x142598510  VC/tuple:521
void* std_tuple_Get_rest_Ph_2_3_BSModsManager_10(void* value)
{
    return value;
}

// @f4 0x142598520  VC/tuple:521
void* std_tuple_Get_rest_Ph_3_BSPlatform_BSModsManager(void* value)
{
    return value;
}

// @f4 0x142598530  VC/tuple:521
// Returns its argument unchanged.
void* std_tuple_Get_rest_Ph_3_BSPlatform_BSModsManager_2(void* object)
{
    return object;
}

// @f4 0x142598540  VC/tuple:521
void* std_tuple_Get_rest_Ph_3_BSPlatform_BSModsManager_3(void* value)
{
    return value;
}

// @f4 0x142598550  VC/tuple:521
void* std_tuple_Get_rest_Ph_3_BSPlatform_BSModsManager_4(void* value)
{
    return value;
}

// @f4 0x142598560  VC/tuple:521
void* std_tuple_Get_rest_Ph_3_BSPlatform_BSModsManager_5(void* value)
{
    return value;
}

// @f4 0x142598570  VC/tuple:521
// Returns its argument unchanged.
void* std_tuple_Get_rest_Ph_3_BSPlatform_BSModsManager_6(void* object)
{
    return object;
}

// @f4 0x142598580  VC/tuple:521
void* std_tuple_Get_rest_Ph_3_BSPlatform_BSModsManager_7(void* value)
{
    return value;
}

// @f4 0x142598590  VC/tuple:521
void* std_tuple_Get_rest_Ph_3_BSPlatform_BSModsManager_8(void* value)
{
    return value;
}

// @f4 0x1425985a0  VC/tuple:521
void* std_tuple_Get_rest_Ph_3_BSPlatform_BSModsManager_9(void* value)
{
    return value;
}

// @f4 0x1425985b0  VC/tuple:521
// Returns its argument unchanged.
void* std_tuple_Get_rest_Ph_3_BSPlatform_BSModsManager_10(void* object)
{
    return object;
}

// @f4 0x1425985c0  VC/vector:646
void* std_Vector_alloc_Getal_char(const void* context, void* value)
{
    return value;
}

// @f4 0x1425985d0  VC/vector:646
void* std_Vector_alloc_Getal_FixedString_10(const void* context, void* value)
{
    return value;
}

// @f4 0x1425985e0  VC/vector:646
// Returns its second argument unchanged.
void* std_Vector_alloc_Getal_FixedString_32(void* object, void* value)
{
    return value;
}

// @f4 0x1425985f0  VC/vector:646
void* std_Vector_alloc_Getal_FixedString_64(const void* context, void* value)
{
    return value;
}

// @f4 0x142598600  VC/vector:646
void* std_Vector_alloc_Getal_FixedString_128(const void* context, void* value)
{
    return value;
}

// @f4 0x142598610  VC/vector:646
void* std_Vector_alloc_Getal_Platform(const void* context, void* value)
{
    return value;
}

// @f4 0x142598620  VC/vector:1484
namespace ns_std_vector_char_bnet_impl_StdAllocator_char_Grow_to {
struct ByteBuffer
{
    const unsigned char* begin;
    const unsigned char* end;
    const unsigned char* limit;

    size_t std_vector_char_bnet_impl_StdAllocator_char_Grow_to(size_t minimum) const;
};

size_t ByteBuffer::std_vector_char_bnet_impl_StdAllocator_char_Grow_to(size_t _Count) const
{
    size_t capacity = static_cast<size_t>(limit - begin);
    const size_t extra = capacity / 2;
    capacity = size_t(-1) - extra < capacity ? 0 : capacity + extra;
    if (capacity < _Count)
        capacity = _Count;
    return capacity;
}
}   // namespace ns_std_vector_char_bnet_impl_StdAllocator_char_Grow_to

// @f4 0x142598660  VC/vector:1484
namespace ns_std_vector_Grow_to_FixedString_64 {
size_t std_vector_Grow_to_FixedString_64(const uint8_t* const* vec, size_t _Count)
{
    size_t cap = static_cast<size_t>((vec[2] - vec[0]) / 96);
    const size_t maxSize = 0x2aaaaaaaaaaaaaaULL;
    if (maxSize - cap / 2 < cap) {
        cap = 0;
    } else {
        cap += cap / 2;
    }
    if (cap < _Count) {
        cap = _Count;
    }
    return cap;
}
}   // namespace ns_std_vector_Grow_to_FixedString_64

// @f4 0x1425986c0  VC/vector:1484
struct Buffer
{
    uint32_t* begin;
    uint8_t unknown008[0x8];
    uint32_t* end;
};

uint64_t std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_Grow_to(const Buffer* buffer, uint64_t value)
{
    uint64_t capacity = buffer->end - buffer->begin;
    uint64_t half = capacity >> 1;
    uint64_t limit = 0x3fffffffffffffffULL - half;
    if (limit < capacity)
        capacity = 0;
    else
        capacity += half;
    if (capacity < value)
        capacity = value;
    return capacity;
}

// @f4 0x142598700  VC/vector:1495
struct Range
{
    uint64_t lower;
    uint64_t upper;
};

bool std_vector_Inside_FixedString_64(const Range* range, uint64_t value)
{
    if (value < range->upper && range->lower <= value)
        return true;
    return false;
}

// @f4 0x142598720  VC/vector:1495
namespace ns_std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_Inside {
struct Obj {
    unsigned __int64 m_start;
    unsigned __int64 m_end;
};
bool std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_Inside(Obj* self, unsigned __int64 _Ptr) { bool a = _Ptr < self->m_end; bool b = self->m_start <= _Ptr; return a && b; }
}   // namespace ns_std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_Inside

// @f4 0x142598740  VC/vector:1001
namespace ns_std_vector_char_bnet_impl_StdAllocator_char_Make_iter {
// An eight-byte result returned through memory.
struct Result
{
    Result(void* value) : value(value) {}

    void* value;
};

struct Object
{
    Result std_vector_char_bnet_impl_StdAllocator_char_Make_iter(void* value);
};

// Wraps the value.
Result Object::std_vector_char_bnet_impl_StdAllocator_char_Make_iter(void* _Where)
{
    return Result(_Where);
}
}   // namespace ns_std_vector_char_bnet_impl_StdAllocator_char_Make_iter

// @f4 0x142598750  VC/vector:1001
namespace ns_std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_Make_iter {
// Opaque handle wrapping a single pointer.
struct Handle
{
    void* value;
};

struct HandleFactory
{
    Handle std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_Make_iter(void* value);
};

// Wraps the given pointer in a handle.
Handle HandleFactory::std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_Make_iter(void* _Where)
{
    Handle handle;
    handle.value = _Where;
    return handle;
}
}   // namespace ns_std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_Make_iter

// @f4 0x142598760  VC/functional:239
namespace ns_std_Func_impl_Move_Callable_obj_Bind_1_BSModsManager {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
namespace std
{
	__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	char pad20[0x18];
	unsigned __int64 u38;
	char pad40[0x8];
};
extern void* std_Func_impl_vftable_Callable_obj_Bind_1_4[];

Object* std_Func_impl_Move_Callable_obj_Bind_1_BSModsManager(Object* apThis, void* _Where)
{
	if (!_Where)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		_Where = MemoryManager_Instance_cbuffer.Allocate(0x48, 0, false);
		if (!_Where)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(_Where);
	pObject->pVtable = std_Func_impl_vftable_Callable_obj_Bind_1_4;
	pObject->u8 = apThis->u8;
	pObject->u10 = apThis->u10;
	pObject->u18 = apThis->u18;
	pObject->u38 = apThis->u38;
	return pObject;
}
}   // namespace ns_std_Func_impl_Move_Callable_obj_Bind_1_BSModsManager

// @f4 0x1425987f0  VC/functional:239
namespace ns_std_Func_impl_Move_Callable_obj_Bind_1_BSModsManager_2 {
namespace std
{
    __declspec(dllimport) __declspec(noreturn) void _Xbad_alloc(void);
}

extern const unsigned char std_Func_impl_vftable_Callable_obj_Bind_1_3[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* cbuffer, unsigned* initFence);                         // MemoryManager::UpdateInitState  // src: PDB 1.10.155
void* MemoryManager_Allocate(void* cbuffer, size_t size, unsigned int align, bool zeroed); // MemoryManager::Allocate       // src: PDB 1.10.155

// Layout of the callable object stored by a std::function wrapper.
struct BoundCallable
{
    const void* vftable;          // 0x00
    const void* memberFunction;   // 0x08
    const void* firstBoundArg;    // 0x10
    const void* secondBoundArg;   // 0x18
    unsigned char reserved[0x18]; // 0x20 - 0x37
    const void* thirdBoundArg;    // 0x38
};

// Moves the wrapped callable into a heap storage block, allocating one when needed.
void* std_Func_impl_Move_Callable_obj_Bind_1_BSModsManager_2(BoundCallable* self, BoundCallable* _Where)
{
    if (_Where == nullptr)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        _Where = (BoundCallable*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x48, 0, false);
        if (_Where == nullptr)
        {
            std::_Xbad_alloc();
            __debugbreak();
        }
    }
    _Where->vftable = std_Func_impl_vftable_Callable_obj_Bind_1_3;
    _Where->memberFunction = self->memberFunction;
    _Where->firstBoundArg = self->firstBoundArg;
    _Where->secondBoundArg = self->secondBoundArg;
    _Where->thirdBoundArg = self->thirdBoundArg;
    return _Where;
}
}   // namespace ns_std_Func_impl_Move_Callable_obj_Bind_1_BSModsManager_2

// @f4 0x142598880  VC/functional:239
namespace ns_std_Func_impl_Move_Callable_obj_Bind_1_BSModsManager_3 {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
namespace std
{
	__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	char pad20[0x18];
	unsigned __int64 u38;
	char pad40[0x8];
};
extern void* std_Func_impl_vftable_Callable_obj_Bind_1_2[];

Object* std_Func_impl_Move_Callable_obj_Bind_1_BSModsManager_3(Object* apThis, void* _Where)
{
	if (!_Where)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		_Where = MemoryManager_Instance_cbuffer.Allocate(0x48, 0, false);
		if (!_Where)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(_Where);
	pObject->pVtable = std_Func_impl_vftable_Callable_obj_Bind_1_2;
	pObject->u8 = apThis->u8;
	pObject->u10 = apThis->u10;
	pObject->u18 = apThis->u18;
	pObject->u38 = apThis->u38;
	return pObject;
}
}   // namespace ns_std_Func_impl_Move_Callable_obj_Bind_1_BSModsManager_3

// @f4 0x142598910  VC/functional:239
namespace ns_std_Func_impl_Move_Pmf_wrap_BSModsManager {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
namespace std
{
	__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned __int64 u10;
	char pad18[0x10];
	unsigned __int64 u28;
	char pad30[0x8];
};
extern void* std_Func_impl_vftable_Pmf_wrap_BSModsManager[];

Object* std_Func_impl_Move_Pmf_wrap_BSModsManager(Object* apThis, void* _Where)
{
	if (!_Where)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		_Where = MemoryManager_Instance_cbuffer.Allocate(0x38, 0, false);
		if (!_Where)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(_Where);
	pObject->pVtable = std_Func_impl_vftable_Pmf_wrap_BSModsManager;
	pObject->u8 = apThis->u8;
	pObject->u10 = apThis->u10;
	pObject->u28 = apThis->u28;
	return pObject;
}
}   // namespace ns_std_Func_impl_Move_Pmf_wrap_BSModsManager

// @f4 0x142598990  VC/functional:239
namespace ns_std_Func_impl_Move_BSModsManager_3 {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
namespace std
{
	__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned __int64 u10;
	char pad18[0x18];
	unsigned __int64 u30;
	char pad38[0x8];
};
extern void* std_Func_impl_vftable_BSModsManager_3[];

Object* std_Func_impl_Move_BSModsManager_3(Object* apThis, void* _Where)
{
	if (!_Where)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		_Where = MemoryManager_Instance_cbuffer.Allocate(0x40, 0, false);
		if (!_Where)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(_Where);
	pObject->pVtable = std_Func_impl_vftable_BSModsManager_3;
	pObject->u8 = apThis->u8;
	pObject->u10 = apThis->u10;
	pObject->u30 = apThis->u30;
	return pObject;
}
}   // namespace ns_std_Func_impl_Move_BSModsManager_3

// @f4 0x142598a10  VC/functional:239
namespace ns_std_Func_impl_Move_Callable_obj_Bind_1_BSModsManager_4 {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
namespace std
{
	__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	char pad20[0x18];
	unsigned __int64 u38;
	char pad40[0x8];
};
extern void* std_Func_impl_vftable_Callable_obj_Bind_1[];

Object* std_Func_impl_Move_Callable_obj_Bind_1_BSModsManager_4(Object* apThis, void* _Where)
{
	if (!_Where)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		_Where = MemoryManager_Instance_cbuffer.Allocate(0x48, 0, false);
		if (!_Where)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(_Where);
	pObject->pVtable = std_Func_impl_vftable_Callable_obj_Bind_1;
	pObject->u8 = apThis->u8;
	pObject->u10 = apThis->u10;
	pObject->u18 = apThis->u18;
	pObject->u38 = apThis->u38;
	return pObject;
}
}   // namespace ns_std_Func_impl_Move_Callable_obj_Bind_1_BSModsManager_4

// @f4 0x142598ad0  VC/vector:1500
namespace ns_std_vector_char_bnet_impl_StdAllocator_char_Reallocate_BSModsManager {
extern char* (*bnet_impl_Memory_s_allocator)(unsigned __int64 count);
extern void (*bnet_impl_detail_ToValue_ctor_helper)(char* block);

namespace bnet { namespace _impl {
    template <class T> class StdAllocator {
    public:
        T* allocate(unsigned __int64 count) { return bnet_impl_Memory_s_allocator(count); }
        void deallocate(T* block, unsigned __int64) { bnet_impl_detail_ToValue_ctor_helper(block); }
    };
}}

namespace std {
    struct _Container_base0 {
        __declspec(dllimport) void _Orphan_all();
    };
    struct _Nonscalar_ptr_iterator_tag {};
    template <class A> struct _Wrap_alloc : public A {};

    template <class InIt, class FwdIt, class Alloc, class Val>
    FwdIt _Uninit_move(InIt first, InIt last, FwdIt dest, _Wrap_alloc<Alloc>& al, Val*, _Nonscalar_ptr_iterator_tag);

    template <class T, class A> class vector;

    template <> class vector<char, bnet::_impl::StdAllocator<char> > : public _Container_base0 {
    public:
        void _Reallocate(unsigned __int64 _Count);
    private:
        char* _Myfirst;
        char* _Mylast;
        char* _Myend;
    };
}

// src: PC_PDB_2019 0x142598ad0
void std::vector<char, bnet::_impl::StdAllocator<char> >::_Reallocate(unsigned __int64 _Count)
{
    _Wrap_alloc<bnet::_impl::StdAllocator<char> > _Alval;
    char* _Ptr = _Alval.allocate(_Count);
    try {
        std::_Uninit_move<char*, char*, bnet::_impl::StdAllocator<char>, char>(_Myfirst, _Mylast, _Ptr, _Alval, (char*)0, std::_Nonscalar_ptr_iterator_tag());
    } catch (...) {
        _Alval.deallocate(_Ptr, _Count);
        throw;
    }
    unsigned __int64 _Size = _Mylast - _Myfirst;
    if (_Myfirst != 0)
        _Alval.deallocate(_Myfirst, _Myend - _Myfirst);
    _Orphan_all();
    _Myend = _Ptr + _Count;
    _Mylast = _Ptr + _Size;
    _Myfirst = _Ptr;
}
}   // namespace ns_std_vector_char_bnet_impl_StdAllocator_char_Reallocate_BSModsManager

// @f4 0x142598b60  VC/vector:1500
namespace ns_std_vector_Reallocate_FixedString_64 {
namespace std
{
// src: PDB 1.10.155
class __declspec(dllimport) _Container_base0
{
public:
    void _Orphan_all();
};
}  // namespace std

namespace bnet
{
namespace _impl
{
// src: PDB 1.10.155
class StdAllocator
{
};

// src: PDB 1.10.155
template <unsigned int Size, unsigned int FlagA, unsigned int FlagB, class Allocator>
class FixedString
{
public:
    char storage[96];   // inline text buffer plus its length bookkeeping
};
}  // namespace _impl
}  // namespace bnet

typedef bnet::_impl::FixedString<64, 1, 1, bnet::_impl::StdAllocator> FixedString64;

// std::_Wrap_alloc<bnet::_impl::StdAllocator<FixedString64> >, an empty allocator wrapper  // src: PDB 1.10.155
struct VectorAllocator
{
};


// The vector's three-past-the-store layout.  // src: PDB 1.10.155
class FixedStringVector : public std::_Container_base0
{
public:
    FixedString64* _Myfirst;
    FixedString64* _Mylast;
    FixedString64* _Myend;
};

typedef unsigned __int64 (*AllocateFn)(unsigned __int64 size);
typedef void (__cdecl* DeallocateFn)(void* pBlock);

extern AllocateFn bnet_impl_Memory_s_allocator;      // allocator entry that hands out raw blocks
extern DeallocateFn bnet_impl_detail_ToValue_ctor_helper;    // allocator entry that takes them back

extern "C"
{
// std::_Uninit_move<FixedString64 *, FixedString64 *, StdAllocator<FixedString64>, FixedString64>
FixedString64* std_Uninit_move_FixedString_64(FixedString64* first, FixedString64* last, FixedString64* dest,
    void* allocator, FixedString64* valueType, NonscalarPtrIteratorTag tag);

// std::vector<FixedString64>::_Destroy
void std_vector_Destroy_FixedString_64(FixedStringVector* self, FixedString64* first, FixedString64* last);
}

// std::_Ptr_cat: pointers to elements that are not scalars report the non-scalar category.
inline NonscalarPtrIteratorTag PtrCategory(FixedString64* first, FixedString64* dest)
{
    NonscalarPtrIteratorTag category;
    return category;
}

// std::_Umove: moves an element range into raw storage using the vector's allocator.
inline FixedString64* Umove(FixedString64* first, FixedString64* last, FixedString64* dest,
    VectorAllocator& allocator)
{
    return std_Uninit_move_FixedString_64(first, last, dest, &allocator, nullptr, PtrCategory(first, dest));
}

// Grows the vector to a store of count elements: the live range is moved into a fresh block,
// the old block is destroyed and freed, and the vector is repointed at the new one.
void std_vector_Reallocate_FixedString_64(FixedStringVector* self, unsigned __int64 count)
{
    FixedString64* newBlock = (FixedString64*)bnet_impl_Memory_s_allocator(count * sizeof(FixedString64));
    VectorAllocator allocator;
    try
    {
        Umove(self->_Myfirst, self->_Mylast, newBlock, allocator);
    }
    catch (...)
    {
        bnet_impl_detail_ToValue_ctor_helper(newBlock);
        throw;
    }

    __int64 liveCount = self->_Mylast - self->_Myfirst;
    if (self->_Myfirst != nullptr)
    {
        std_vector_Destroy_FixedString_64(self, self->_Myfirst, self->_Mylast);
        bnet_impl_detail_ToValue_ctor_helper(self->_Myfirst);
    }
    self->_Orphan_all();
    self->_Myend = newBlock + count;
    self->_Mylast = newBlock + liveCount;
    self->_Myfirst = newBlock;
}
}   // namespace ns_std_vector_Reallocate_FixedString_64

// @f4 0x142598c40  VC/vector:1500
namespace ns_std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_Reallocate {
namespace std {
struct _Container_base0
{
    __declspec(dllimport) void _Orphan_all();
};
}

namespace bnet {
enum Platform {};
}

extern void* (*bnet_impl_Memory_s_allocator)(size_t);
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

struct PlatformAllocator {};
struct NonscalarPointerIteratorTag {};

bnet::Platform* std_Uninit_move_Platform(bnet::Platform* first, bnet::Platform* last,
    bnet::Platform* destination, PlatformAllocator& allocator, bnet::Platform*,
    NonscalarPointerIteratorTag);

class PlatformVector : public std::_Container_base0
{
public:
    void std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_Reallocate(size_t count);

private:
    bnet::Platform* first;
    bnet::Platform* last;
    bnet::Platform* capacityEnd;
};

// src: PC_PDB_2019 0x142598c40
void PlatformVector::std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_Reallocate(size_t count)
{
    bnet::Platform* storage = static_cast<bnet::Platform*>(bnet_impl_Memory_s_allocator(count * sizeof(bnet::Platform)));
    try {
        PlatformAllocator allocator;
        std_Uninit_move_Platform(first, last, storage, allocator, 0, NonscalarPointerIteratorTag());
    } catch (...) {
        bnet_impl_detail_ToValue_ctor_helper(storage);
        throw;
    }

    const size_t size = last - first;
    if (first)
        bnet_impl_detail_ToValue_ctor_helper(first);
    _Orphan_all();
    capacityEnd = storage + count;
    last = storage + size;
    first = storage;
}
}   // namespace ns_std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_Reallocate

// @f4 0x142598ce0  VC/vector:1525
namespace ns_std_vector_char_bnet_impl_StdAllocator_char_Reserve_BSModsManager {
// std::vector<char,bnet::_impl::StdAllocator<char>>::_Reserve(unsigned___int64)  // src: modding community (Buffout 4 PDB)
struct char_bnet_impl_StdAllocator_char_Vector {
    // char,bnet::_impl::StdAllocator<char>: 1 bytes (from max_size()).  src: modding community (Buffout 4 PDB)
    struct Item {
        uint8_t bytes[1];
    };

    size_t size() const { return _Mylast - _Myfirst; }
    size_t max_size() const { return (size_t)-1 / sizeof(Item); }
    size_t _Unused_capacity() const { return _Myend - _Mylast; }
    size_t capacity() const { return _Myend - _Myfirst; }

    void _Reserve(size_t count);
    // Grows by half, or at least to count.  src: modding community (Buffout 4 PDB)
    size_t _Grow_to(size_t count) const
    {
        size_t newCapacity = capacity();
        newCapacity = max_size() - newCapacity / 2 < newCapacity ? 0 : newCapacity + newCapacity / 2;
        if (newCapacity < count)
            newCapacity = count;
        return newCapacity;
    }
    // std::vector::_Reallocate  // src: modding community (Buffout 4 PDB)
    void std_vector_char_bnet_impl_StdAllocator_char_Reallocate_BSModsManager(size_t count);

    Item* _Myfirst;
    Item* _Mylast;
    Item* _Myend;
};

// Makes room for count more elements, growing the block exponentially.  src: modding community (Buffout 4 PDB)
void char_bnet_impl_StdAllocator_char_Vector::_Reserve(size_t _Count)
{
    if (_Unused_capacity() < _Count) {
        if (max_size() - size() < _Count)
            std::_Xlength_error("vector<T> too long");
        std_vector_char_bnet_impl_StdAllocator_char_Reallocate_BSModsManager(_Grow_to(size() + _Count));
    }
}
}   // namespace ns_std_vector_char_bnet_impl_StdAllocator_char_Reserve_BSModsManager

// @f4 0x142598d60  VC/vector:1525
namespace ns_std_vector_Reserve_FixedString_64 {
// std::vector<bnet::_impl::FixedString<64,1,1,bnet::_impl::StdAllocator<char>>,bnet::_impl::StdAllocator<bnet::_impl::FixedString<64,1,1,bnet::_impl::StdAllocator<char>>>>::_Reserve(unsigned___int64)  // src: modding community (Buffout 4 PDB)
struct bnet_impl_FixedString_64_1_1_bnet_impl_StdAllocator_char_bnet_impl_StdAllocator_bnet_impl_FixedString_64_1_1_bnet_impl_StdAllocator_char_Vector {
    // bnet::_impl::FixedString<64,1,1,bnet::_impl::StdAllocator<char>>,bnet::_impl::StdAllocator<bnet::_impl::FixedString<64,1,1,bnet::_impl::StdAllocator<char>>>: 96 bytes (from max_size()).  src: modding community (Buffout 4 PDB)
    struct Item {
        uint8_t bytes[96];
    };

    size_t size() const { return _Mylast - _Myfirst; }
    size_t max_size() const { return (size_t)-1 / sizeof(Item); }
    size_t _Unused_capacity() const { return _Myend - _Mylast; }
    size_t capacity() const { return _Myend - _Myfirst; }

    void _Reserve(size_t count);
    // std::vector::_Grow_to  // src: modding community (Buffout 4 PDB)
    size_t std_vector_Grow_to_FixedString_64(size_t count) const;
    // std::vector::_Reallocate  // src: modding community (Buffout 4 PDB)
    void std_vector_Reallocate_FixedString_64(size_t count);

    Item* _Myfirst;
    Item* _Mylast;
    Item* _Myend;
};

// Makes room for count more elements, growing the block exponentially.  src: modding community (Buffout 4 PDB)
void bnet_impl_FixedString_64_1_1_bnet_impl_StdAllocator_char_bnet_impl_StdAllocator_bnet_impl_FixedString_64_1_1_bnet_impl_StdAllocator_char_Vector::_Reserve(size_t _Count)
{
    if (_Unused_capacity() < _Count) {
        if (max_size() - size() < _Count)
            std::_Xlength_error("vector<T> too long");
        std_vector_Reallocate_FixedString_64(std_vector_Grow_to_FixedString_64(size() + _Count));
    }
}
}   // namespace ns_std_vector_Reserve_FixedString_64

// @f4 0x142598e00  VC/vector:1525
namespace ns_std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_Reserve {
extern "C" void std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_Reallocate(void* vec, uint64_t newCap);

struct VectorBuffer {
    uint32_t* first;
    uint32_t* last;
    uint32_t* end;

    void ReserveCapacity(uint64_t count);
};

// Ensures vector buffer has space for at least count additional elements.
// src: reasoned name
void VectorBuffer::ReserveCapacity(uint64_t _Count) {
    if ((uint64_t)(end - last) < _Count) {
        if (0x3fffffffffffffffULL - (uint64_t)(last - first) < _Count) {
            std::_Xlength_error("vector<T> too long");
        }
        uint64_t needed = (uint64_t)(last - first) + _Count;
        uint64_t cap = (uint64_t)(end - first);
        if (0x3fffffffffffffffULL - (cap >> 1) < cap) {
            cap = 0;
        } else {
            cap = cap + (cap >> 1);
        }
        if (cap < needed) {
            cap = needed;
        }
        std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_Reallocate(this, cap);
    }
}
}   // namespace ns_std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_Reserve

// @f4 0x142598e90  VC/functional:516
namespace ns_std_Func_class_Resetm_BSStringT {
struct Node {
    virtual Node* U0();
    virtual Node* Clone(Node* parent);
    virtual void U10();
    virtual void U18();
    virtual void Destroy(bool freeSelf);
    uint64_t u8;
    uint64_t u10;
    Node* child;
};
void std_Func_class_Resetm_BSStringT(Node* dst, Node* _Right) {
    Node* c = _Right->child;
    if (!c) {
        dst->child = 0;
        return;
    }
    if (c == _Right) {
        dst->child = c->Clone(dst);
        Node* sc = _Right->child;
        if (sc) {
            sc->Destroy(sc != _Right);
            _Right->child = 0;
        }
        return;
    }
    dst->child = c;
    _Right->child = 0;
}
}   // namespace ns_std_Func_class_Resetm_BSStringT

// @f4 0x142598f10  VC/functional:516
namespace ns_std_Func_class_Resetm_BSTArray_BSUserContent {
struct Node {
    virtual Node* U0();
    virtual Node* Clone(Node* parent);
    virtual void U10();
    virtual void U18();
    virtual void Destroy(bool freeSelf);
    uint64_t u8;
    uint64_t u10;
    Node* child;
};
void std_Func_class_Resetm_BSTArray_BSUserContent(Node* dst, Node* _Right) {
    Node* c = _Right->child;
    if (!c) {
        dst->child = 0;
        return;
    }
    if (c == _Right) {
        dst->child = c->Clone(dst);
        Node* sc = _Right->child;
        if (sc) {
            sc->Destroy(sc != _Right);
            _Right->child = 0;
        }
        return;
    }
    dst->child = c;
    _Right->child = 0;
}
}   // namespace ns_std_Func_class_Resetm_BSTArray_BSUserContent

// @f4 0x142598f90  VC/functional:516
namespace ns_std_Func_class_Resetm_BSPlatform_BSUserContent {
struct Node {
    virtual Node* U0();
    virtual Node* Clone(Node* parent);
    virtual void U10();
    virtual void U18();
    virtual void Destroy(bool freeSelf);
    uint64_t u8;
    uint64_t u10;
    Node* child;
};
void std_Func_class_Resetm_BSPlatform_BSUserContent(Node* dst, Node* _Right) {
    Node* c = _Right->child;
    if (!c) {
        dst->child = 0;
        return;
    }
    if (c == _Right) {
        dst->child = c->Clone(dst);
        Node* sc = _Right->child;
        if (sc) {
            sc->Destroy(sc != _Right);
            _Right->child = 0;
        }
        return;
    }
    dst->child = c;
    _Right->child = 0;
}
}   // namespace ns_std_Func_class_Resetm_BSPlatform_BSUserContent

// @f4 0x142599010  VC/functional:516
namespace ns_std_Func_class_Resetm_BSPlatform_char {
struct Node {
    virtual Node* U0();
    virtual Node* Clone(Node* parent);
    virtual void U10();
    virtual void U18();
    virtual void Destroy(bool freeSelf);
    uint64_t u8;
    uint64_t u10;
    Node* child;
};
void std_Func_class_Resetm_BSPlatform_char(Node* dst, Node* _Right) {
    Node* c = _Right->child;
    if (!c) {
        dst->child = 0;
        return;
    }
    if (c == _Right) {
        dst->child = c->Clone(dst);
        Node* sc = _Right->child;
        if (sc) {
            sc->Destroy(sc != _Right);
            _Right->child = 0;
        }
        return;
    }
    dst->child = c;
    _Right->child = 0;
}
}   // namespace ns_std_Func_class_Resetm_BSPlatform_char

// @f4 0x142599090  VC/functional:516
namespace ns_std_Func_class_Resetm_BSPlatform_BNetResult {
struct Node {
    virtual Node* U0();
    virtual Node* Clone(Node* parent);
    virtual void U10();
    virtual void U18();
    virtual void Destroy(bool freeSelf);
    uint64_t u8;
    uint64_t u10;
    Node* child;
};
void std_Func_class_Resetm_BSPlatform_BNetResult(Node* dst, Node* _Right) {
    Node* c = _Right->child;
    if (!c) {
        dst->child = 0;
        return;
    }
    if (c == _Right) {
        dst->child = c->Clone(dst);
        Node* sc = _Right->child;
        if (sc) {
            sc->Destroy(sc != _Right);
            _Right->child = 0;
        }
        return;
    }
    dst->child = c;
    _Right->child = 0;
}
}   // namespace ns_std_Func_class_Resetm_BSPlatform_BNetResult

// @f4 0x142599110  VC/functional:239
// src: reasoned name

extern unsigned char std_Bind_BSStringT_char_DynamicMemoryManagementPol[];

void* std_Func_impl_Target_type_Callable_obj_Bind_1_BSModsManager()
{
    return std_Bind_BSStringT_char_DynamicMemoryManagementPol;
}

// @f4 0x142599120  VC/functional:239
// src: reasoned name

extern unsigned char std_Bind_BSTArray_BSUserContent[];

void* std_Func_impl_Target_type_Callable_obj_Bind_1_BSModsManager_2()
{
    return std_Bind_BSTArray_BSUserContent;
}

// @f4 0x142599130  VC/functional:239
// src: reasoned name

extern unsigned char std_Bind_BSModsManager_BSUserContent[];

void* std_Func_impl_Target_type_Callable_obj_Bind_1_BSModsManager_3()
{
    return std_Bind_BSModsManager_BSUserContent;
}

// @f4 0x142599140  VC/functional:239
// src: reasoned name

extern unsigned char std_Bind_Pmf_wrap_BSModsManager[];

void* std_Func_impl_Target_type_Pmf_wrap_BSModsManager()
{
    return std_Bind_Pmf_wrap_BSModsManager;
}

// @f4 0x142599150  VC/functional:239
// src: reasoned name

extern unsigned char std_Bind_BSModsManager_char[];

void* std_Func_impl_Target_type_BSModsManager_3()
{
    return std_Bind_BSModsManager_char;
}

// @f4 0x142599160  VC/functional:239
// src: reasoned name

extern unsigned char std_Bind_char_BSStringT_DynamicMemoryManagementPol[];

void* std_Func_impl_Target_type_Callable_obj_Bind_1_BSModsManager_4()
{
    return std_Bind_char_BSStringT_DynamicMemoryManagementPol;
}

// @f4 0x142599170  VC/vector:1535
namespace ns_std_vector_char_bnet_impl_StdAllocator_char_Tidy_BSModsManager {
namespace std
{
	struct _Container_base0
	{
		__declspec(dllimport) void _Orphan_all();
	};
}
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* apMemory);

struct Vector3P : std::_Container_base0
{
	void* pFirst;
	void* pLast;
	void* pEnd;
};

void std_vector_char_bnet_impl_StdAllocator_char_Tidy_BSModsManager(Vector3P* apThis)
{
	if (apThis->pFirst)
	{
		apThis->_Orphan_all();
		bnet_impl_detail_ToValue_ctor_helper(apThis->pFirst);
		apThis->pFirst = 0;
		apThis->pLast = 0;
		apThis->pEnd = 0;
	}
}
}   // namespace ns_std_vector_char_bnet_impl_StdAllocator_char_Tidy_BSModsManager

// @f4 0x1425991b0  VC/vector:1535
namespace ns_std_vector_Tidy_FixedString_10 {
extern "C" void std_vector_Destroy_FixedString_10(void* self, void* ptr, void* end);
extern "C" void* imp_Orphan_all_Container_base0_std_QEAAXXZ;
extern "C" void* bnet_impl_detail_ToValue_ctor_helper;

struct Container {
    void* begin;
    void* end;
    void* capacity;
};

extern "C" void std_vector_Tidy_FixedString_10(Container* self)
{
    if (self->begin != nullptr) {
        reinterpret_cast<void(*)(Container*)>(imp_Orphan_all_Container_base0_std_QEAAXXZ)(self);
        std_vector_Destroy_FixedString_10(self, self->begin, self->end);
        reinterpret_cast<void(*)(void*)>(bnet_impl_detail_ToValue_ctor_helper)(self->begin);
        self->begin = nullptr;
        self->end = nullptr;
        self->capacity = nullptr;
    }
}
}   // namespace ns_std_vector_Tidy_FixedString_10

// @f4 0x1425991f0  VC/vector:1535
namespace ns_std_vector_Tidy_FixedString_32 {
extern "C" void std_vector_Destroy_FixedString_32(void* self, void* ptr, void* end);
extern "C" void* imp_Orphan_all_Container_base0_std_QEAAXXZ;
extern "C" void* bnet_impl_detail_ToValue_ctor_helper;

struct Container {
    void* begin;
    void* end;
    void* capacity;
};

extern "C" void std_vector_Tidy_FixedString_32(Container* self)
{
    if (self->begin != nullptr) {
        reinterpret_cast<void(*)(Container*)>(imp_Orphan_all_Container_base0_std_QEAAXXZ)(self);
        std_vector_Destroy_FixedString_32(self, self->begin, self->end);
        reinterpret_cast<void(*)(void*)>(bnet_impl_detail_ToValue_ctor_helper)(self->begin);
        self->begin = nullptr;
        self->end = nullptr;
        self->capacity = nullptr;
    }
}
}   // namespace ns_std_vector_Tidy_FixedString_32

// @f4 0x142599230  VC/vector:1535
namespace ns_std_vector_Tidy_FixedString_64 {
extern "C" void std_vector_Destroy_FixedString_64(void* self, void* ptr, void* end);
extern "C" void* imp_Orphan_all_Container_base0_std_QEAAXXZ;
extern "C" void* bnet_impl_detail_ToValue_ctor_helper;

struct Container {
    void* begin;
    void* end;
    void* capacity;
};

extern "C" void std_vector_Tidy_FixedString_64(Container* self)
{
    if (self->begin != nullptr) {
        reinterpret_cast<void(*)(Container*)>(imp_Orphan_all_Container_base0_std_QEAAXXZ)(self);
        std_vector_Destroy_FixedString_64(self, self->begin, self->end);
        reinterpret_cast<void(*)(void*)>(bnet_impl_detail_ToValue_ctor_helper)(self->begin);
        self->begin = nullptr;
        self->end = nullptr;
        self->capacity = nullptr;
    }
}
}   // namespace ns_std_vector_Tidy_FixedString_64

// @f4 0x142599270  VC/vector:1535
namespace ns_std_vector_Tidy_FixedString_128 {
namespace std {
// The container base of the standard vector (internal MSVC type).  src: reasoned name
class _Container_base0 {
public:
    __declspec(dllimport) void _Orphan_all();
};
}

// Destroys a range of vector elements.  src: reasoned name
extern "C" void std_vector_Destroy_FixedString_128(void* self, void* first, void* last);

// The allocator's block free entry point.  src: reasoned name
extern "C" void (*bnet_impl_detail_ToValue_ctor_helper)(void* block);

// The three pointers of a growable element array.  src: reasoned name
struct ElementArray {
    void* first;  // +0x00
    void* last;   // +0x08
    void* end;    // +0x10
};

// Destroys the elements, frees the storage and leaves the array empty.
void std_vector_Tidy_FixedString_128(ElementArray* self)
{
    if (self->first != NULL) {
        ((std::_Container_base0*)self)->_Orphan_all();
        std_vector_Destroy_FixedString_128(self, self->first, self->last);
        bnet_impl_detail_ToValue_ctor_helper(self->first);
        self->first = NULL;
        self->last = NULL;
        self->end = NULL;
    }
}
}   // namespace ns_std_vector_Tidy_FixedString_128

// @f4 0x1425992b0  VC/vector:1535
namespace ns_std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_Tidy {
namespace std
{
	struct _Container_base0
	{
		__declspec(dllimport) void _Orphan_all();
	};
}
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* apMemory);

struct Vector3P : std::_Container_base0
{
	void* pFirst;
	void* pLast;
	void* pEnd;
};

void std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_Tidy(Vector3P* apThis)
{
	if (apThis->pFirst)
	{
		apThis->_Orphan_all();
		bnet_impl_detail_ToValue_ctor_helper(apThis->pFirst);
		apThis->pFirst = 0;
		apThis->pLast = 0;
		apThis->pEnd = 0;
	}
}
}   // namespace ns_std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_Tidy

// @f4 0x142599340  VC/vector:1666
// std_vector_char_bnet_impl_StdAllocator_char_Xlen_BSModsManager: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void std_vector_char_bnet_impl_StdAllocator_char_Xlen_BSModsManager()
{
    std::_Xlength_error("vector<T> too long");
}

// @f4 0x142599360  VC/vector:1666
// std_vector_Xlen_FixedString_64: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void std_vector_Xlen_FixedString_64()
{
    std::_Xlength_error("vector<T> too long");
}

// @f4 0x142599380  VC/vector:1666
// std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_Xlen: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_Xlen()
{
    std::_Xlength_error("vector<T> too long");
}

// @f4 0x142599400  VC/xmemory0:590
namespace ns_std_allocator_allocate_Func_impl_Callable_obj_Bind_BSModsManager {
// std_allocator_allocate_Func_impl_Callable_obj_Bind_BSModsManager: allocates room for a_count 72-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap
extern int32_t MemoryManager_Instance_uiinitFence;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate(size_t a_size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(a_size, 0, false);
}

// The allocator object; this function does not use it.
struct Allocator {
    Item* std_allocator_allocate_Func_impl_Callable_obj_Bind_BSModsManager(size_t a_count);
};

Item* Allocator::std_allocator_allocate_Func_impl_Callable_obj_Bind_BSModsManager(size_t _Count)
{
    void* block = 0;
    if (_Count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item) < _Count ||
               (block = HeapAllocate(_Count * sizeof(Item))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item*>(block);
}
}   // namespace ns_std_allocator_allocate_Func_impl_Callable_obj_Bind_BSModsManager

// @f4 0x142599470  VC/xmemory0:590
namespace ns_std_allocator_allocate_Func_impl_Callable_obj_Bind_BSModsManager_2 {
struct MemoryManager;
struct Allocator;
typedef std::aligned_storage<0x48, 8>::type AllocatedEntry;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

inline void* Allocate(size_t bytes)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, bytes, 0, false);
}

AllocatedEntry* std_allocator_allocate_Func_impl_Callable_obj_Bind_BSModsManager_2(Allocator*, size_t _Count)
{
    AllocatedEntry* entries = 0;
    if (_Count)
    {
        if (_Count > SIZE_MAX / sizeof(AllocatedEntry) ||
            !(entries = static_cast<AllocatedEntry*>(Allocate(_Count * sizeof(AllocatedEntry)))))
        {
            std::_Xbad_alloc();
        }
    }
    return entries;
}
}   // namespace ns_std_allocator_allocate_Func_impl_Callable_obj_Bind_BSModsManager_2

// @f4 0x1425994e0  VC/xmemory0:590
namespace ns_std_allocator_allocate_Func_impl_Callable_obj_Bind_BSModsManager_3 {
// std_allocator_allocate_Func_impl_Callable_obj_Bind_BSModsManager_3: allocates room for a_count 72-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap
extern int32_t MemoryManager_Instance_uiinitFence;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate(size_t a_size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(a_size, 0, false);
}

// The allocator object; this function does not use it.
struct Allocator {
    Item* std_allocator_allocate_Func_impl_Callable_obj_Bind_BSModsManager_3(size_t a_count);
};

Item* Allocator::std_allocator_allocate_Func_impl_Callable_obj_Bind_BSModsManager_3(size_t _Count)
{
    void* block = 0;
    if (_Count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item) < _Count ||
               (block = HeapAllocate(_Count * sizeof(Item))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item*>(block);
}
}   // namespace ns_std_allocator_allocate_Func_impl_Callable_obj_Bind_BSModsManager_3

// @f4 0x142599550  VC/xmemory0:590
namespace ns_std_allocator_allocate_Bind_BSModsManager {
// std_allocator_allocate_Bind_BSModsManager: allocates room for a_count 56-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap
extern int32_t MemoryManager_Instance_uiinitFence;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate(size_t a_size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(a_size, 0, false);
}

// The allocator object; this function does not use it.
struct Allocator {
    Item* std_allocator_allocate_Bind_BSModsManager(size_t a_count);
};

Item* Allocator::std_allocator_allocate_Bind_BSModsManager(size_t _Count)
{
    void* block = 0;
    if (_Count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item) < _Count ||
               (block = HeapAllocate(_Count * sizeof(Item))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item*>(block);
}
}   // namespace ns_std_allocator_allocate_Bind_BSModsManager

// @f4 0x1425995c0  VC/xmemory0:590
namespace ns_std_allocator_allocate_BSModsManager_3 {
// std_allocator_allocate_BSModsManager_3: allocates room for a_count 64-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap
extern int32_t MemoryManager_Instance_uiinitFence;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate(size_t a_size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(a_size, 0, false);
}

// The allocator object; this function does not use it.
struct Allocator {
    Item* std_allocator_allocate_BSModsManager_3(size_t a_count);
};

Item* Allocator::std_allocator_allocate_BSModsManager_3(size_t _Count)
{
    void* block = 0;
    if (_Count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item) < _Count ||
               (block = HeapAllocate(_Count * sizeof(Item))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item*>(block);
}
}   // namespace ns_std_allocator_allocate_BSModsManager_3

// @f4 0x142599630  VC/xmemory0:590
namespace ns_std_allocator_allocate_Func_impl_Callable_obj_Bind_BSModsManager_4 {
// std_allocator_allocate_Func_impl_Callable_obj_Bind_BSModsManager_4: allocates room for a_count 72-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap
extern int32_t MemoryManager_Instance_uiinitFence;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate(size_t a_size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(a_size, 0, false);
}

// The allocator object; this function does not use it.
struct Allocator {
    Item* std_allocator_allocate_Func_impl_Callable_obj_Bind_BSModsManager_4(size_t a_count);
};

Item* Allocator::std_allocator_allocate_Func_impl_Callable_obj_Bind_BSModsManager_4(size_t _Count)
{
    void* block = 0;
    if (_Count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item) < _Count ||
               (block = HeapAllocate(_Count * sizeof(Item))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item*>(block);
}
}   // namespace ns_std_allocator_allocate_Func_impl_Callable_obj_Bind_BSModsManager_4

// @f4 0x142599910  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/FixedVector.h:287
namespace ns_bnet_impl_FixedVector_clear_FixedString_16 {
struct Object
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint8_t unknown010[0x8];
    uint64_t unknown018;
};

void bnet_impl_FixedVector_ClearStaticBuffer_10_16(Object* object);
void std_vector_clear_FixedString_10(Object* object);

void bnet_impl_FixedVector_clear_FixedString_16(Object* object)
{
    uint64_t value = object->unknown008;
    if (object->unknown000 == value)
    {
        bnet_impl_FixedVector_ClearStaticBuffer_10_16(object);
    }
    else
    {
        std_vector_clear_FixedString_10(object);
    }
    object->unknown018 = 0;
}
}   // namespace ns_bnet_impl_FixedVector_clear_FixedString_16

// @f4 0x142599950  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/FixedVector.h:287
namespace ns_bnet_impl_FixedVector_clear_32_16 {
void bnet_impl_FixedVector_ClearStaticBuffer_32_16();
void std_vector_clear_FixedString_32(void* a1);

void bnet_impl_FixedVector_clear_32_16(void* self)
{
    void* ptr1 = *(void**)((char*)self + 8);
    void* ptr2 = self;
    if (*(void**)self == ptr1)
    {
        bnet_impl_FixedVector_ClearStaticBuffer_32_16();
        *(void**)((char*)ptr2 + 0x18) = nullptr;
    }
    else
    {
        std_vector_clear_FixedString_32(ptr2);
        *(void**)((char*)ptr2 + 0x18) = nullptr;
    }
}
}   // namespace ns_bnet_impl_FixedVector_clear_32_16

// @f4 0x142599990  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/FixedVector.h:287
namespace ns_bnet_impl_FixedVector_clear_64_40 {
void bnet_impl_FixedVector_ClearStaticBuffer_64_40();
void std_vector_clear_FixedString_64(void* a1);

void bnet_impl_FixedVector_clear_64_40(void* self)
{
    void* ptr1 = *(void**)((char*)self + 8);
    void* ptr2 = self;
    if (*(void**)self == ptr1)
    {
        bnet_impl_FixedVector_ClearStaticBuffer_64_40();
        *(void**)((char*)ptr2 + 0x18) = nullptr;
    }
    else
    {
        std_vector_clear_FixedString_64(ptr2);
        *(void**)((char*)ptr2 + 0x18) = nullptr;
    }
}
}   // namespace ns_bnet_impl_FixedVector_clear_64_40

// @f4 0x1425999d0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/FixedVector.h:287
void bnet_impl_FixedVector_ClearStaticBuffer_128_16();
void std_vector_clear_FixedString_128(void* a1);

void bnet_impl_FixedVector_clear_128_16(void* self)
{
    void* ptr1 = *(void**)((char*)self + 8);
    void* ptr2 = self;
    if (*(void**)self == ptr1)
    {
        bnet_impl_FixedVector_ClearStaticBuffer_128_16();
        *(void**)((char*)ptr2 + 0x18) = nullptr;
    }
    else
    {
        std_vector_clear_FixedString_128(ptr2);
        *(void**)((char*)ptr2 + 0x18) = nullptr;
    }
}

// @f4 0x142599a10  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/FixedVector.h:287
namespace ns_bnet_impl_FixedVector_clear_Platform {
extern "C" void* imp_Orphan_all_Container_base0_std_QEAAXXZ;

struct Container {
    void* begin;
    void* end;
    uint64_t unk10;
    uint64_t unk18;
};

extern "C" void bnet_impl_FixedVector_clear_Platform(Container* self)
{
    if (self->begin != self->end) {
        reinterpret_cast<void(*)(void*)>(imp_Orphan_all_Container_base0_std_QEAAXXZ)(self);
        void* begin = self->begin;
        self->unk18 = 0;
        self->end = begin;
    } else {
        self->unk18 = 0;
    }
}
}   // namespace ns_bnet_impl_FixedVector_clear_Platform

// @f4 0x142599a50  VC/vector:1413
namespace ns_std_vector_char_bnet_impl_StdAllocator_char_clear {
// std::_Container_base0 is the empty base of MSVC's non-debug STL containers.
// Declaring it dllimport keeps the _Orphan_all call that invalidates iterators.
namespace std {
    struct __declspec(dllimport) _Container_base0 {
        void _Orphan_all();
    };
}

// The three pointers of a release-mode vector: first element, one-past-last,
// and one-past-the-allocated-end.
struct VectorData {
    void* first;
    void* last;
    void* end;
};

// std_vector_char_bnet_impl_StdAllocator_char_clear: release-mode vector clear -- drop every element without
// destroying storage, then point last back at first.
void std_vector_char_bnet_impl_StdAllocator_char_clear(VectorData* v)
{
    ((std::_Container_base0*)v)->_Orphan_all();
    v->last = v->first;
}
}   // namespace ns_std_vector_char_bnet_impl_StdAllocator_char_clear

// @f4 0x142599a70  VC/vector:1413
namespace ns_std_vector_clear_FixedString_10 {
extern "C" void* imp_Orphan_all_Container_base0_std_QEAAXXZ;
extern "C" void* bnet_impl_detail_ToValue_ctor_helper;

struct Element {
    void* unk00;
    void* unk08;
    void* unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

struct Container {
    Element* begin;
    Element* end;
};

extern "C" void std_vector_clear_FixedString_10(Container* self)
{
    reinterpret_cast<void(*)(void*)>(imp_Orphan_all_Container_base0_std_QEAAXXZ)(self);
    Element* end = self->end;
    Element* it = self->begin;
    if (it != end) {
        do {
            if (it != nullptr && it->unk00 != nullptr) {
                reinterpret_cast<void(*)(void*)>(imp_Orphan_all_Container_base0_std_QEAAXXZ)(it);
                reinterpret_cast<void(*)(void*)>(bnet_impl_detail_ToValue_ctor_helper)(it->unk00);
                it->unk00 = nullptr;
                it->unk08 = nullptr;
                it->unk10 = nullptr;
            }
            it += 1;
        } while (it != end);
        self->end = self->begin;
    } else {
        self->end = it;
    }
}
}   // namespace ns_std_vector_clear_FixedString_10

// @f4 0x142599b00  VC/vector:1413
namespace ns_std_vector_clear_FixedString_32 {
extern "C" void* imp_Orphan_all_Container_base0_std_QEAAXXZ;
extern "C" void* bnet_impl_detail_ToValue_ctor_helper;

struct Cls {
    uint8_t* begin;
    uint8_t* end;
};

extern "C" void std_vector_clear_FixedString_32(Cls* self)
{
    reinterpret_cast<void(__fastcall*)(void*)>(imp_Orphan_all_Container_base0_std_QEAAXXZ)(self);
    uint8_t* rsi = self->end;
    uint8_t* rbx = self->begin;
    if (rbx != rsi) {
        do {
            if (rbx != nullptr && *reinterpret_cast<void**>(rbx) != nullptr) {
                reinterpret_cast<void(__fastcall*)(void*)>(imp_Orphan_all_Container_base0_std_QEAAXXZ)(rbx);
                reinterpret_cast<void(__fastcall*)(void*)>(bnet_impl_detail_ToValue_ctor_helper)(*reinterpret_cast<void**>(rbx));
                *reinterpret_cast<void**>(rbx) = nullptr;
                *reinterpret_cast<void**>(rbx + 8) = nullptr;
                *reinterpret_cast<void**>(rbx + 0x10) = nullptr;
            }
            rbx += 0x40;
        } while (rbx != rsi);
        self->end = self->begin;
    } else {
        self->end = rbx;
    }
}
}   // namespace ns_std_vector_clear_FixedString_32

// @f4 0x142599b90  VC/vector:1413
namespace ns_std_vector_clear_FixedString_64 {
namespace std {
    struct _Container_base0 {
        __declspec(dllimport) void _Orphan_all();
    };
}

extern "C" void (*bnet_impl_detail_ToValue_ctor_helper)(void* p);

struct Elem {
    void* first;
    void* last;
    void* end;
};

struct Vec {
    Elem* first;
    Elem* last;
};

void std_vector_clear_FixedString_64(Vec* v)
{
    ((std::_Container_base0*)v)->_Orphan_all();
    Elem* end = v->last;
    Elem* it = v->first;
    while (it != end)
    {
        if (it && it->first != nullptr)
        {
            ((std::_Container_base0*)it)->_Orphan_all();
            bnet_impl_detail_ToValue_ctor_helper(it->first);
            it->first = nullptr;
            it->last = nullptr;
            it->end = nullptr;
        }
        it = (Elem*)((uint8_t*)it + 0x60);
    }
    v->last = v->first;
}
}   // namespace ns_std_vector_clear_FixedString_64

// @f4 0x142599c20  VC/vector:1413
namespace ns_std_vector_clear_FixedString_128 {
extern "C" void* imp_Orphan_all_Container_base0_std_QEAAXXZ;
extern "C" void* bnet_impl_detail_ToValue_ctor_helper;

struct Elem {
    void* unk00;
    void* unk08;
    void* unk10;
    uint8_t unk18[0x88];
};

struct Cls {
    Elem* begin;
    Elem* end;
};

extern "C" void std_vector_clear_FixedString_128(Cls* self)
{
    reinterpret_cast<void(*)(void*)>(imp_Orphan_all_Container_base0_std_QEAAXXZ)(self);
    Elem* rsi = self->end;
    Elem* rbx = self->begin;
    if (rbx != rsi) {
        do {
            if (rbx != nullptr && rbx->unk00 != nullptr) {
                reinterpret_cast<void(*)(void*)>(imp_Orphan_all_Container_base0_std_QEAAXXZ)(rbx);
                reinterpret_cast<void(*)(void*)>(bnet_impl_detail_ToValue_ctor_helper)(rbx->unk00);
                rbx->unk00 = nullptr;
                rbx->unk08 = nullptr;
                rbx->unk10 = nullptr;
            }
            rbx = reinterpret_cast<Elem*>(reinterpret_cast<uint8_t*>(rbx) + 0xa0);
        } while (rbx != rsi);
        self->end = self->begin;
        return;
    }
    self->end = rbx;
}
}   // namespace ns_std_vector_clear_FixedString_128

// @f4 0x142599cc0  VC/vector:1413
namespace ns_std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_clear {
namespace std {
struct _Container_base0 {
    __declspec(dllimport) void _Orphan_all();
};
}

struct Vector : public std::_Container_base0 {
    void* first;
    void* last;
};

// Empties the vector: orphans its iterators and moves its end back to its start.
void std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_clear(Vector* vector)
{
    vector->_Orphan_all();
    vector->last = vector->first;
}
}   // namespace ns_std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_clear

// @f4 0x142599cf0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/StdAllocator.h:89
namespace ns_bnet_impl_StdAllocator_construct_FixedString_64 {
// src: PC_PDB_2019 0x142599cf0
// allocator_traits<...>::construct for a 64-character fixed string: move-construct in place.
void bnet_impl_detail_FixedString_ctor_char_64(void *dst, void *src);

struct FixedString64 {
	FixedString64(FixedString64 &other) { bnet_impl_detail_FixedString_ctor_char_64(this, &other); }
};

void bnet_impl_StdAllocator_construct_FixedString_64(void *allocator, FixedString64 *ptr, FixedString64 *other)
{
	::new (ptr) FixedString64(*other);
}
}   // namespace ns_bnet_impl_StdAllocator_construct_FixedString_64

// @f4 0x142599e70  VC/xmemory0:585
namespace ns_std_allocator_deallocate_Func_impl_Callable_obj_Bind_BSModsManager {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_Func_impl_Callable_obj_Bind_BSModsManager(void*, void* _Ptr)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, _Ptr, false);
}
}   // namespace ns_std_allocator_deallocate_Func_impl_Callable_obj_Bind_BSModsManager

// @f4 0x142599eb0  VC/xmemory0:585
namespace ns_std_allocator_deallocate_Func_impl_Callable_obj_Bind_BSModsManager_2 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_Func_impl_Callable_obj_Bind_BSModsManager_2(void*, void* _Ptr)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, _Ptr, false);
}
}   // namespace ns_std_allocator_deallocate_Func_impl_Callable_obj_Bind_BSModsManager_2

// @f4 0x142599ef0  VC/xmemory0:585
namespace ns_std_allocator_deallocate_Func_impl_Callable_obj_Bind_BSModsManager_3 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_Func_impl_Callable_obj_Bind_BSModsManager_3(void*, void* _Ptr)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, _Ptr, false);
}
}   // namespace ns_std_allocator_deallocate_Func_impl_Callable_obj_Bind_BSModsManager_3

// @f4 0x142599f30  VC/xmemory0:585
namespace ns_std_allocator_deallocate_Bind_BSModsManager {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_Bind_BSModsManager(void*, void* _Ptr)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, _Ptr, false);
}
}   // namespace ns_std_allocator_deallocate_Bind_BSModsManager

// @f4 0x142599f70  VC/xmemory0:585
namespace ns_std_allocator_deallocate_BSModsManager_3 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_BSModsManager_3(void*, void* _Ptr)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, _Ptr, false);
}
}   // namespace ns_std_allocator_deallocate_BSModsManager_3

// @f4 0x142599fb0  VC/xmemory0:585
namespace ns_std_allocator_deallocate_Func_impl_Callable_obj_Bind_BSModsManager_4 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_Func_impl_Callable_obj_Bind_BSModsManager_4(void*, void* _Ptr)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, _Ptr, false);
}
}   // namespace ns_std_allocator_deallocate_Func_impl_Callable_obj_Bind_BSModsManager_4

// @f4 0x14259a000  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/StdAllocator.h:93
namespace ns_bnet_impl_StdAllocator_destroy_FixedString_10 {
namespace std {
struct __declspec(dllimport) _Container_base0 {
    void _Orphan_all();
};
}

struct PointerVector : std::_Container_base0 {
    void* first;
    void* last;
    void* end;
};

extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* block);

// src: reasoned name (releases a vector's storage and resets it to empty)
void bnet_impl_StdAllocator_destroy_FixedString_10(void* owner, PointerVector* ptr) {
    if (ptr) {
        if (ptr->first) {
            ptr->_Orphan_all();
            bnet_impl_detail_ToValue_ctor_helper(ptr->first);
            ptr->first = 0;
            ptr->last = 0;
            ptr->end = 0;
        }
    }
}
}   // namespace ns_bnet_impl_StdAllocator_destroy_FixedString_10

// @f4 0x14259a040  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/StdAllocator.h:93
namespace ns_bnet_impl_StdAllocator_destroy_FixedString_32 {
namespace std {
struct __declspec(dllimport) _Container_base0 {
    void _Orphan_all();
};
}

struct PointerVector : std::_Container_base0 {
    void* first;
    void* last;
    void* end;
};

extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* block);

// src: reasoned name (releases a vector's storage and resets it to empty)
void bnet_impl_StdAllocator_destroy_FixedString_32(void* owner, PointerVector* ptr) {
    if (ptr) {
        if (ptr->first) {
            ptr->_Orphan_all();
            bnet_impl_detail_ToValue_ctor_helper(ptr->first);
            ptr->first = 0;
            ptr->last = 0;
            ptr->end = 0;
        }
    }
}
}   // namespace ns_bnet_impl_StdAllocator_destroy_FixedString_32

// @f4 0x14259a080  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/StdAllocator.h:93
namespace ns_bnet_impl_StdAllocator_destroy_FixedString_64 {
namespace std {
struct __declspec(dllimport) _Container_base0 {
    void _Orphan_all();
};
}

struct PointerVector : std::_Container_base0 {
    void* first;
    void* last;
    void* end;
};

extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* block);

// src: reasoned name (releases a vector's storage and resets it to empty)
void bnet_impl_StdAllocator_destroy_FixedString_64(void* owner, PointerVector* ptr) {
    if (ptr) {
        if (ptr->first) {
            ptr->_Orphan_all();
            bnet_impl_detail_ToValue_ctor_helper(ptr->first);
            ptr->first = 0;
            ptr->last = 0;
            ptr->end = 0;
        }
    }
}
}   // namespace ns_bnet_impl_StdAllocator_destroy_FixedString_64

// @f4 0x14259a0c0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/StdAllocator.h:93
namespace ns_bnet_impl_StdAllocator_destroy_FixedString_128 {
namespace std {
struct __declspec(dllimport) _Container_base0 {
    void _Orphan_all();
};
}

struct PointerVector : std::_Container_base0 {
    void* first;
    void* last;
    void* end;
};

extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* block);

// src: reasoned name (releases a vector's storage and resets it to empty)
void bnet_impl_StdAllocator_destroy_FixedString_128(void* owner, PointerVector* ptr) {
    if (ptr) {
        if (ptr->first) {
            ptr->_Orphan_all();
            bnet_impl_detail_ToValue_ctor_helper(ptr->first);
            ptr->first = 0;
            ptr->last = 0;
            ptr->end = 0;
        }
    }
}
}   // namespace ns_bnet_impl_StdAllocator_destroy_FixedString_128

// @f4 0x14259a190  VC/vector:1381
namespace ns_std_vector_char_bnet_impl_StdAllocator_char_erase {
// std::_Container_base0 is the empty base of MSVC's non-debug STL containers.
// Declaring it dllimport keeps the _Orphan_all call that invalidates iterators.
namespace std {
    struct __declspec(dllimport) _Container_base0 {
        void _Orphan_all();
    };
}

// A one-pointer iterator, as returned by vector::erase.
struct Iter { char* p; };

// The two live pointers of the byte vector: first element and one-past-the-last.
struct ByteVec : std::_Container_base0 {
    char* first;
    char* last;
};

// ByteVectorErase -- src: reasoned name; this is the release-mode
// std::vector<char>::erase(first, last) body: erase everything, else copy the
// tail down over the hole, and hand the returned iterator back through ret.
Iter* ByteVectorErase(ByteVec* v, Iter* ret, Iter _First_arg, Iter _Last_arg)
{
    char* f = _First_arg.p;
    char* l = _Last_arg.p;
    if (f == v->first && l == v->last) {
        v->_Orphan_all();
        v->last = v->first;
    } else if (f != l) {
        size_t count = (size_t)(v->last - l);
        memmove(f, l, count);
        v->last = f + count;
    }
    ret->p = _First_arg.p;
    return ret;
}
}   // namespace ns_std_vector_char_bnet_impl_StdAllocator_char_erase

// @f4 0x14259a240  VC/vector:1381
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

struct ValueList;
extern void (*const imp_Orphan_all_Container_base0_std_QEAAXXZ)(ValueList*);

struct ValueIterator
{
    uint32_t* current;

    explicit ValueIterator(uint32_t* value) : current(value) {}
};

struct ValueList
{
    uint32_t* begin;
    uint32_t* end;
    uint32_t* allocationEnd;

    ValueIterator std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_erase(ValueIterator first, ValueIterator last);
};

// std::vector<enum bnet::Platform,bnet::_impl::StdAllocator<enum bnet::Platform> >::erase in the 2019 PC symbols; placeholder name kept (template: std::vector<enum bnet::Platform,bnet::_impl::StdAllocator<enum bnet::Platform> >::erase)
ValueIterator ValueList::std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_erase(ValueIterator first, ValueIterator last)
{
    if (first.current == begin && last.current == end)
    {
        // Orphan iterators before clearing the complete range.
        imp_Orphan_all_Container_base0_std_QEAAXXZ(this);
        end = begin;
    }
    else if (first.current != last.current)
    {
        uint32_t* destination = first.current;
        uint32_t* source = last.current;
        const ptrdiff_t remaining = end - source;
        const size_t bytes = static_cast<size_t>(remaining) * sizeof(uint32_t);
        memmove(destination, source, bytes);
        end = destination + remaining;
    }

    return first;
}

// @f4 0x14259a4d0  VC/chrono:705
extern "C" __declspec(dllimport) long long __cdecl _Xtime_get_ticks();

// Initialises the time stamp with the current tick count and returns it.
long long* std_chrono_system_clock_now(long long* stamp)
{
    *stamp = _Xtime_get_ticks();
    return stamp;
}

// @f4 0x14259a5f0  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/FixedVector.h:361
namespace ns_bnet_impl_FixedVector_push_back_Platform_10_1_BSModsManager {
extern "C" void bnet_impl_FixedVector_CopyStaticToDynamic_Platform_10(void* self, uint64_t count);
extern "C" void std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_push_back_BSModsManager(void* self, void* value);

struct Container {
    uint64_t* begin;
    uint64_t* end;
    uint64_t unk10;
    int64_t count;
    uint32_t inlineData[10];
};

extern "C" void bnet_impl_FixedVector_push_back_Platform_10(Container* self, void* val)
{
    uint64_t* end = self->end;
    if (self->begin == end) {
        uint64_t newCount = self->count + 1;
        if (newCount > 10) {
            bnet_impl_FixedVector_CopyStaticToDynamic_Platform_10(self, newCount);
            std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_push_back_BSModsManager(self, val);
            self->count = ((uint8_t*)self->end - (uint8_t*)self->begin) >> 2;
            return;
        }
        uint32_t* slot = (uint32_t*)((uint8_t*)self + 0x1c + newCount * 4);
        if (slot != nullptr) {
            *slot = *(uint32_t*)val;
        }
        ++self->count;
        return;
    }
    std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_push_back_BSModsManager(self, val);
    self->count = ((uint8_t*)self->end - (uint8_t*)self->begin) >> 2;
}
}   // namespace ns_bnet_impl_FixedVector_push_back_Platform_10_1_BSModsManager

// @f4 0x14259a670  sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/FixedVector.h:388
struct InlineIntVector {
    int* heapBegin;
    int* heapEnd;
    int* heapCapacityEnd;
    size_t inlineSize;
    int inlineValues[10];

    void bnet_impl_FixedVector_CopyStaticToDynamic_Platform_10(size_t capacity);
    void std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_push_back_BSModsManager_2(const int& value);
    void PushBack(const int& value);
};

// src: reasoned name from inline insertion and fallback to heap storage.
void InlineIntVector::PushBack(const int& value) {
    if (heapBegin == heapEnd) {
        size_t newSize = inlineSize + 1;
        if (newSize > 10) {
            bnet_impl_FixedVector_CopyStaticToDynamic_Platform_10(newSize);
            std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_push_back_BSModsManager_2(value);
            inlineSize = heapEnd - heapBegin;
        } else {
            new (inlineValues + newSize - 1) int(value);
            ++inlineSize;
        }
    } else {
        std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_push_back_BSModsManager_2(value);
        inlineSize = heapEnd - heapBegin;
    }
}

// @f4 0x14259a6f0  VC/vector:836
namespace ns_std_vector_push_back_FixedString_64 {
// The Bethesda.net client's fixed-capacity string.  src: PC_PDB_2019 (class names)
namespace bnet {
    namespace _impl {
        template <class T>
        class StdAllocator {
        public:
            template <class U, class Arg>
            void construct(U* p, Arg&& a_arg)
            {
                ::new (p) U(std::forward<Arg>(a_arg));
            }
        };

        namespace _detail {
            template <class Char, int Capacity, int A, int B, class Allocator>
            class FixedString {
            public:
                FixedString(FixedString&& a_rhs);

                uint8_t unk00[0x60];
            };
        }

        template <int Capacity, int A, int B, class Allocator>
        class FixedString : public _detail::FixedString<char, Capacity, A, B, Allocator> {
        public:
            typedef _detail::FixedString<char, Capacity, A, B, Allocator> Base;

            FixedString(FixedString&& a_rhs) : Base(std::move(static_cast<Base&>(a_rhs))) {}
        };
    }
}

typedef bnet::_impl::FixedString<64, 1, 1, bnet::_impl::StdAllocator<char> > ModString;

// std::vector<ModString, StdAllocator<ModString> > (first, last, end of storage).  src: PC_PDB_2019 (class name)
class ModStringVector {
public:
    // The allocator wrapper's construct, which forwards to the allocator's (std::_Wrap_alloc).
    struct WrapAlloc {
        template <class Arg>
        void construct(ModString* _Ptr, Arg&& _Arg)
        {
            bnet::_impl::StdAllocator<ModString> al;
            al.construct(_Ptr, std::forward<Arg>(_Arg));
        }
    };

    WrapAlloc _Getal() const { return WrapAlloc(); }

    void push_back(ModString&& _Val);

    bool _Inside(const ModString* _Ptr) const { return _Ptr < _Mylast && _Myfirst <= _Ptr; }

    ModString* _Myfirst;
    ModString* _Mylast;
    ModString* _Myend;
};

// std::vector<ModString>::_Reserve (bound in the shared symbol map)
void std_vector_Reserve_FixedString_64(ModStringVector* vector, size_t _Count);

// src: PC_PDB_2019 0x14259a6f0 (std::vector<ModString>::push_back(ModString&&))
void ModStringVector::push_back(ModString&& _Val)
{
    if (_Inside(&_Val)) {
        const size_t _Idx = &_Val - _Myfirst;
        if (_Mylast == _Myend) {
            std_vector_Reserve_FixedString_64(this, 1);
        }
        _Getal().construct(_Mylast, std::forward<ModString>(_Myfirst[_Idx]));
        ++_Mylast;
    } else {
        if (_Mylast == _Myend) {
            std_vector_Reserve_FixedString_64(this, 1);
        }
        _Getal().construct(_Mylast, std::forward<ModString>(_Val));
        ++_Mylast;
    }
}
}   // namespace ns_std_vector_push_back_FixedString_64

// @f4 0x14259a7c0  VC/vector:836
namespace ns_std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_push_back_BSModsManager {
// A std::vector<uint32_t> (VC11 layout: first, last, end).
struct UIntVector {
    uint32_t* first;  // 00
    uint32_t* last;   // 08
    uint32_t* end;    // 10

    void std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_push_back_BSModsManager(const uint32_t& value);
};
// vector::_Reserve(count).
void std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_Reserve(UIntVector* vector, size_t count);

// src: VC11 <vector> - std::vector<uint32_t>::push_back (handles a value that lives inside the vector).
void UIntVector::std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_push_back_BSModsManager(const uint32_t& _Val)
{
    if (&_Val < last && first <= &_Val)
    {
        size_t index = &_Val - first;
        if (last == end)
        {
            std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_Reserve(this, 1);
        }
        new (last) uint32_t(first[index]);
        ++last;
    }
    else
    {
        if (last == end)
        {
            std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_Reserve(this, 1);
        }
        new (last) uint32_t(_Val);
        ++last;
    }
}
}   // namespace ns_std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_push_back_BSModsManager

// @f4 0x14259a850  VC/vector:1184
namespace ns_std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_push_back_BSModsManager_2 {
// A std::vector<uint32_t> (VC11 layout: first, last, end).
struct UIntVector {
    uint32_t* first;  // 00
    uint32_t* last;   // 08
    uint32_t* end;    // 10

    void std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_push_back_BSModsManager_2(const uint32_t& value);
};
// vector::_Reserve(count).
void std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_Reserve(UIntVector* vector, size_t count);

// src: VC11 <vector> - std::vector<uint32_t>::push_back (handles a value that lives inside the vector).
void UIntVector::std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_push_back_BSModsManager_2(const uint32_t& _Val)
{
    if (&_Val < last && first <= &_Val)
    {
        size_t index = &_Val - first;
        if (last == end)
        {
            std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_Reserve(this, 1);
        }
        new (last) uint32_t(first[index]);
        ++last;
    }
    else
    {
        if (last == end)
        {
            std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_Reserve(this, 1);
        }
        new (last) uint32_t(_Val);
        ++last;
    }
}
}   // namespace ns_std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_push_back_BSModsManager_2

// @f4 0x14259a920  VC/vector:956
namespace ns_std_vector_reserve_FixedString_64 {
struct Item {
    uint8_t data[0x60];
};

extern "C" void __fastcall std_vector_Reallocate_FixedString_64(void* v, size_t n);


struct Vec {
    Item* first;
    Item* last;
    Item* end;

    // src: reasoned name
    void Reserve(size_t n);
};


// Reserves capacity for at least n elements if below current capacity.
void Vec::Reserve(size_t _Count) {
    if (static_cast<size_t>(end - first) < _Count) {
        if (_Count > 0x2aaaaaaaaaaaaaaull) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_FixedString_64(this, _Count);
    }
}
}   // namespace ns_std_vector_reserve_FixedString_64

// @f4 0x14259a980  VC/vector:956
uint64_t std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_Reallocate();

extern unsigned char str_vector_T_too_long[];

uint64_t std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_reserve(uint64_t self, uint64_t _Count)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x10);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self);
    if (!(static_cast<uint64_t>((static_cast<int64_t>((value1 - value2)) >> 2)) >= _Count)) {
        if (!(_Count <= 0x3fffffffffffffffULL)) {
            std::_Xlength_error(reinterpret_cast<const char*>(reinterpret_cast<uintptr_t>(str_vector_T_too_long)));
        }
        return std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_Reallocate();
    }
    return static_cast<uint64_t>((static_cast<int64_t>((value1 - value2)) >> 2));
}

// @f4 0x14259a9c0  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:196
void bnet_UniquePtr_reset_BSModsManager(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}

// @f4 0x14259aa00  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:196
void bnet_UniquePtr_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_reset(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}

// @f4 0x14259aa40  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:196
void bnet_UniquePtr_reset_Callback_FixedVector_FixedString_10(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}

// @f4 0x14259aa80  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:196
void bnet_UniquePtr_reset_Callback_FixedVector_UgcContent(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}

// @f4 0x14259aac0  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:196
void bnet_UniquePtr_reset_FileChunk_HttpResponseInfo(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}

// @f4 0x14259ab00  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:196
void bnet_UniquePtr_reset_UgcChunkUploadResult_HttpResponseInfo(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}

// @f4 0x14259ab40  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:196
// bnet_UniquePtr_reset_UgcContent_HttpResponseInfo: frees the held pointer with its stored release callback, then clears it.
struct ReleaseHandle
{
	void* ptr;                      // 00
	void (*release)(void* ptr);     // 08

	void bnet_UniquePtr_reset_UgcContent_HttpResponseInfo();
};

void ReleaseHandle::bnet_UniquePtr_reset_UgcContent_HttpResponseInfo()
{
	if (release)
		release(ptr);
	ptr = 0;
}

// @f4 0x14259ab80  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:196
void bnet_UniquePtr_reset_UgcCreationResult_HttpResponseInfo(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}

// @f4 0x14259abc0  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:196
void bnet_UniquePtr_reset_UgcListCategoriesResult_HttpResponseInfo(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}

// @f4 0x14259ac00  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:196
void bnet_UniquePtr_reset_UgcPagedContentListResult_HttpResponseInfo(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}

// @f4 0x14259ac40  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:196
void bnet_UniquePtr_reset_bnet_std_BSModsManager(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}

// @f4 0x14259ac80  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:196
void bnet_UniquePtr_reset_10_16_BSModsManager(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}

// @f4 0x14259acc0  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:196
namespace ns_bnet_UniquePtr_reset_UgcContent_25_BSModsManager {
struct OwnedResource
{
    void* resource;
    void (*release)(void* resource);

    void bnet_UniquePtr_reset_UgcContent_25_BSModsManager();
};

void OwnedResource::bnet_UniquePtr_reset_UgcContent_25_BSModsManager()
{
    if (release)
        release(resource);
    resource = 0;
}
}   // namespace ns_bnet_UniquePtr_reset_UgcContent_25_BSModsManager

// @f4 0x14259ad00  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:196
void bnet_UniquePtr_reset_FileChunk_BSModsManager(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}

// @f4 0x14259ad40  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:196
void bnet_UniquePtr_reset_UgcChunkUploadResult_BSModsManager(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}

// @f4 0x14259ad80  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:196
void bnet_UniquePtr_reset_UgcContent_BSModsManager(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}

// @f4 0x14259adc0  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:196
namespace ns_bnet_UniquePtr_reset_UgcCreationResult_BSModsManager {
struct OwnedResource
{
    void* resource;
    void (*release)(void* resource);

    void bnet_UniquePtr_reset_UgcCreationResult_BSModsManager();
};

void OwnedResource::bnet_UniquePtr_reset_UgcCreationResult_BSModsManager()
{
    if (release)
        release(resource);
    resource = 0;
}
}   // namespace ns_bnet_UniquePtr_reset_UgcCreationResult_BSModsManager

// @f4 0x14259ae00  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:196
void bnet_UniquePtr_reset_UgcListCategoriesResult_BSModsManager(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}

// @f4 0x14259ae40  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:196
void bnet_UniquePtr_reset_UgcPagedContentListResult_BSModsManager(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}

// @f4 0x14259ae80  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:196
void bnet_UniquePtr_reset_FixedVector_UgcContent(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}

// @f4 0x14259aec0  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:196
void bnet_UniquePtr_bnet_FileChunk_reset(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}

// @f4 0x14259af00  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:196
void bnet_UniquePtr_bnet_UgcChunkUploadResult_reset(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}

// @f4 0x14259af40  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:196
void bnet_UniquePtr_bnet_UgcContent_reset(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}

// @f4 0x14259af80  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:196
void bnet_UniquePtr_bnet_UgcCreationResult_reset(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}

// @f4 0x14259afc0  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:196
void bnet_UniquePtr_bnet_UgcListCategoriesResult_reset(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}

// @f4 0x14259b000  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:196
void bnet_UniquePtr_bnet_UgcPagedContentListResult_reset(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}

// @f4 0x14259b040  VC/Memory:1584
namespace ns_std_unique_ptr_unsigned_char_0_std_default_delete_unsigned_char_0_reset {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct Cls {
    void* ptr;
};

extern "C" void std_unique_ptr_unsigned_char_0_std_default_delete_unsigned_char_0_reset(Cls* self, void* _Ptr)
{
    void* old = self->ptr;
    if (_Ptr != old) {
        if (MemoryManager_Instance_uiinitFence != 2U) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, old, false);
        self->ptr = _Ptr;
    }
}
}   // namespace ns_std_unique_ptr_unsigned_char_0_std_default_delete_unsigned_char_0_reset

// @f4 0x14259b0a0  VC/Memory:1432
struct Deletable
{
	virtual void* Dtor(unsigned int auiFlags);
};

void std_unique_ptr_BSStorage_std_default_delete_BSStorage_reset(Deletable** apThis, Deletable* apObject)
{
	if (apObject != *apThis)
	{
		if (*apThis)
			(*apThis)->Dtor(1);
		*apThis = apObject;
	}
}

// @f4 0x14259b0e0  VC/vector:1059
namespace ns_std_vector_char_bnet_impl_StdAllocator_char_resize {
namespace bnet
{
namespace _impl
{
template <class T>
class StdAllocator
{
public:
    typedef T value_type;
    typedef T* pointer;
    typedef const T* const_pointer;
    typedef T& reference;
    typedef const T& const_reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;

    template <class U>
    struct rebind
    {
        typedef StdAllocator<U> other;
    };

    StdAllocator() {}
    template <class U>
    StdAllocator(const StdAllocator<U>&) {}

    T* allocate(size_t count);
    void deallocate(T* ptr, size_t count);

    void construct(T* ptr, const T& value) { ::new (ptr) T(value); }
    void destroy(T* ptr) { ptr->~T(); }
    size_t max_size() const { return (size_t)-1 / sizeof(T); }
};

template <class T, class U>
bool operator==(const StdAllocator<T>&, const StdAllocator<U>&) { return true; }
template <class T, class U>
bool operator!=(const StdAllocator<T>&, const StdAllocator<U>&) { return false; }
}
}

typedef std::vector<char, bnet::_impl::StdAllocator<char> > ByteVec;
typedef std::_Wrap_alloc<bnet::_impl::StdAllocator<char> > ByteAlloc;

struct ByteIter
{
    char* m_ptr;
};

struct ByteVector;
ByteIter* std_vector_char_bnet_impl_StdAllocator_char_erase(ByteVector* a_vector, ByteIter* a_result, ByteIter a_first, ByteIter a_last);

void std_Uninit_def_fill_n_char_Nonscalar_ptr_iterator_tag(char* first, size_t count, ByteAlloc& al, char* val, std::_Nonscalar_ptr_iterator_tag tag);

inline void UninitDefFillN(char* first, size_t count, ByteAlloc& al, char* val, std::_Scalar_ptr_iterator_tag)
{
    std_Uninit_def_fill_n_char_Nonscalar_ptr_iterator_tag(first, count, al, val, std::_Nonscalar_ptr_iterator_tag());
}

struct ByteVector : ByteVec
{
    void std_vector_char_bnet_impl_StdAllocator_char_Reallocate_BSModsManager(size_t count);
    void std_vector_char_bnet_impl_StdAllocator_char_resize(size_t _Newsize);
};

void ByteVector::std_vector_char_bnet_impl_StdAllocator_char_resize(size_t _Newsize)
{
    if (_Newsize < size())
    {
        ByteIter result;
        ByteIter first = { this->_Myfirst + _Newsize };
        ByteIter last = { this->_Mylast };
        std_vector_char_bnet_impl_StdAllocator_char_erase(this, &result, first, last);
    }
    else if (size() < _Newsize)
    {
        _Alty _Alval(this->_Getal());
        size_t _Count = _Newsize - size();
        if (_Unused_capacity() < _Count)
        {
            if (max_size() - size() < _Count)
                _Xlen();
            size_t wanted = size() + _Count;
            size_t capacity = this->capacity();
            capacity = max_size() - capacity / 2 < capacity ? 0 : capacity + capacity / 2;
            if (capacity < wanted)
                capacity = wanted;
            std_vector_char_bnet_impl_StdAllocator_char_Reallocate_BSModsManager(capacity);
        }
        try
        {
            UninitDefFillN(this->_Mylast, _Newsize - size(), _Alval, std::_Val_type(this->_Mylast), std::_Ptr_cat(this->_Mylast, this->_Mylast));
        }
        catch (...)
        {
            _Tidy();
            throw;
        }
        this->_Mylast += _Newsize - size();
    }
}
}   // namespace ns_std_vector_char_bnet_impl_StdAllocator_char_resize

// @f4 0x14259b3a0
namespace ns_compress2 {
// zlib 1.2.7 (the version string "1.2.7" is passed to deflateInit_ here), compress.c.

typedef unsigned char Bytef;
typedef unsigned int uInt;
typedef unsigned long uLong;
typedef unsigned long uLongf;
typedef void* voidpf;
typedef voidpf (*alloc_func)(voidpf opaque, uInt items, uInt size);
typedef void (*free_func)(voidpf opaque, voidpf address);

struct internal_state;

// src: zlib.h
struct z_stream
{
    const Bytef* next_in;
    uInt avail_in;
    uLong total_in;
    Bytef* next_out;
    uInt avail_out;
    uLong total_out;
    const char* msg;
    internal_state* state;
    alloc_func zalloc;
    free_func zfree;
    voidpf opaque;
    int data_type;
    uLong adler;
    uLong reserved;
};

enum { Z_OK = 0, Z_STREAM_END = 1, Z_FINISH = 4, Z_BUF_ERROR = -5 };

int deflateInit_2(z_stream* strm, int level, const char* version, int stream_size);  // deflateInit_
int deflate_2(z_stream* strm, int flush);                                       // deflate
int deflateEnd_2(z_stream* strm);                                                  // deflateEnd

// src: zlib 1.2.7 compress.c
int compress2(Bytef* dest, uLongf* destLen, const Bytef* source, uLong sourceLen, int level)
{
    z_stream stream;
    int err;

    stream.next_in = source;
    stream.avail_in = (uInt)sourceLen;
    stream.next_out = dest;
    stream.avail_out = (uInt)*destLen;
    if ((uLong)stream.avail_out != *destLen) return Z_BUF_ERROR;

    stream.zalloc = (alloc_func)0;
    stream.zfree = (free_func)0;
    stream.opaque = (voidpf)0;

    err = deflateInit_2(&stream, level, "1.2.7", (int)sizeof(z_stream));
    if (err != Z_OK) return err;

    err = deflate_2(&stream, Z_FINISH);
    if (err != Z_STREAM_END) {
        deflateEnd_2(&stream);
        return err == Z_OK ? Z_BUF_ERROR : err;
    }
    *destLen = stream.total_out;

    err = deflateEnd_2(&stream);
    return err;
}
}   // namespace ns_compress2

// @f4 0x14259b450
// src: REASONED 0x14259b450
//
// Forwards its four arguments to the worker at 0x14259b3a0 with a trailing -1
// flag. Neither this function nor the worker it calls is named in the build's
// symbols, so both keep their addresses as names.

void compress2_2(void* a_p1, void* a_p2, void* a_p3, void* a_p4, int a_flag);

void compress_2(void* a_p1, void* a_p2, void* a_p3, void* a_p4)
{
	compress2_2(a_p1, a_p2, a_p3, a_p4, -1);
}

// @f4 0x142b41460  bscore/bscoremath.h:46
namespace ns_init_DEG_10_BSModsManager {
extern float DEG_1_BSModsManager;
extern float DEG_10_BSModsManager;

// Derives one global setting from another at startup.
void init_DEG_10_BSModsManager()
{
    DEG_10_BSModsManager = DEG_1_BSModsManager * 10.0f;
}
}   // namespace ns_init_DEG_10_BSModsManager

// @f4 0x142b41480  bscore/bscoremath.h:53
namespace ns_init_DEG_120_BSModsManager {
extern float DEG_1_BSModsManager;
extern float DEG_120_BSModsManager;

// Derives one global setting from another at startup.
void init_DEG_120_BSModsManager()
{
    DEG_120_BSModsManager = DEG_1_BSModsManager * 120.0f;
}
}   // namespace ns_init_DEG_120_BSModsManager

// @f4 0x142b414a0  bscore/bscoremath.h:54
namespace ns_init_DEG_135_BSModsManager {
extern float DEG_1_BSModsManager;
extern float DEG_135_BSModsManager;

// Derives one global setting from another at startup.
void init_DEG_135_BSModsManager()
{
    DEG_135_BSModsManager = DEG_1_BSModsManager * 135.0f;
}
}   // namespace ns_init_DEG_135_BSModsManager

// @f4 0x142b414c0  bscore/bscoremath.h:55
namespace ns_init_DEG_150_BSModsManager {
extern float DEG_1_BSModsManager;
extern float DEG_150_BSModsManager;

// Derives one global setting from another at startup.
void init_DEG_150_BSModsManager()
{
    DEG_150_BSModsManager = DEG_1_BSModsManager * 150.0f;
}
}   // namespace ns_init_DEG_150_BSModsManager

// @f4 0x142b414e0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BSModsManager {
extern float DEG_1_BSModsManager;
extern float DEG_15_BSModsManager;

// Derives one global setting from another at startup.
void init_DEG_15_BSModsManager()
{
    DEG_15_BSModsManager = DEG_1_BSModsManager * 15.0f;
}
}   // namespace ns_init_DEG_15_BSModsManager

// @f4 0x142b41500  bscore/bscoremath.h:56
namespace ns_init_DEG_180_BSModsManager {
extern float DEG_1_BSModsManager;
extern float DEG_180_BSModsManager;

// Derives one global setting from another at startup.
void init_DEG_180_BSModsManager()
{
    DEG_180_BSModsManager = DEG_1_BSModsManager * 180.0f;
}
}   // namespace ns_init_DEG_180_BSModsManager

// @f4 0x142b41520  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BSModsManager {
extern "C" float DEG_TO_RAD_BSModsManager;
extern "C" float DEG_1_BSModsManager;

void init_DEG_1_BSModsManager()
{
    float val = DEG_TO_RAD_BSModsManager;
    DEG_1_BSModsManager = val;
}
}   // namespace ns_init_DEG_1_BSModsManager

// @f4 0x142b41540  bscore/bscoremath.h:57
extern float DEG_1_BSModsManager;
extern float DEG_270_BSModsManager;

// Derives one global setting from another at startup.
void init_DEG_270_BSModsManager()
{
    DEG_270_BSModsManager = DEG_1_BSModsManager * 270.0f;
}

// @f4 0x142b41560  bscore/bscoremath.h:48
namespace ns_init_DEG_30_BSModsManager {
extern float DEG_1_BSModsManager;
extern float DEG_30_BSModsManager;

// Derives one global setting from another at startup.
void init_DEG_30_BSModsManager()
{
    DEG_30_BSModsManager = DEG_1_BSModsManager * 30.0f;
}
}   // namespace ns_init_DEG_30_BSModsManager

// @f4 0x142b41580  bscore/bscoremath.h:58
namespace ns_init_DEG_360_BSModsManager {
extern float DEG_1_BSModsManager;
extern float DEG_360_BSModsManager;

// Derives one global setting from another at startup.
void init_DEG_360_BSModsManager()
{
    DEG_360_BSModsManager = DEG_1_BSModsManager * 360.0f;
}
}   // namespace ns_init_DEG_360_BSModsManager

// @f4 0x142b415a0  bscore/bscoremath.h:49
namespace ns_init_DEG_45_BSModsManager {
extern float DEG_1_BSModsManager;
extern float DEG_45_BSModsManager;

// Derives one global setting from another at startup.
void init_DEG_45_BSModsManager()
{
    DEG_45_BSModsManager = DEG_1_BSModsManager * 45.0f;
}
}   // namespace ns_init_DEG_45_BSModsManager

// @f4 0x142b415c0  bscore/bscoremath.h:45
namespace ns_init_DEG_5_BSModsManager {
extern float DEG_1_BSModsManager;
extern float DEG_5_BSModsManager;

// Derives one global setting from another at startup.
void init_DEG_5_BSModsManager()
{
    DEG_5_BSModsManager = DEG_1_BSModsManager * 5.0f;
}
}   // namespace ns_init_DEG_5_BSModsManager

// @f4 0x142b415e0  bscore/bscoremath.h:50
namespace ns_init_DEG_60_BSModsManager {
extern float DEG_1_BSModsManager;
extern float DEG_60_BSModsManager;

// Derives one global setting from another at startup.
void init_DEG_60_BSModsManager()
{
    DEG_60_BSModsManager = DEG_1_BSModsManager * 60.0f;
}
}   // namespace ns_init_DEG_60_BSModsManager

// @f4 0x142b41600  bscore/bscoremath.h:51
namespace ns_init_DEG_75_BSModsManager {
extern float DEG_1_BSModsManager;
extern float DEG_75_BSModsManager;

// Derives one global setting from another at startup.
void init_DEG_75_BSModsManager()
{
    DEG_75_BSModsManager = DEG_1_BSModsManager * 75.0f;
}
}   // namespace ns_init_DEG_75_BSModsManager

// @f4 0x142b41620  bscore/bscoremath.h:52
namespace ns_init_DEG_90_BSModsManager {
extern float DEG_1_BSModsManager;
extern float DEG_90_BSModsManager;

// Derives one global setting from another at startup.
void init_DEG_90_BSModsManager()
{
    DEG_90_BSModsManager = DEG_1_BSModsManager * 90.0f;
}
}   // namespace ns_init_DEG_90_BSModsManager

// @f4 0x142b41640  bsplatform/BSModsManager.cpp:37
namespace ns_init_uiDefaultNumSearchResults {
// src: placeholder name init_uiDefaultNumSearchResults (dynamic initializer for 'bEnableBNetPlatform', PC_PDB_2019 0x142b41640)

extern SettingT<INISettingCollection> uiDefaultNumSearchResults;
extern void atexit_uiDefaultNumSearchResults();

struct IniSettingAccess : SettingT<INISettingCollection> {
    static void AddToCollection(Setting *setting)
    {
        InitCollection();
        pCollection->Add(setting);
    }
};

struct ContextScope {
    uint32_t previous;
    ContextScope(uint32_t value) : previous(etMemContextS) { etMemContextS = value; }
    ~ContextScope() { etMemContextS = previous; }
};


struct SettingInit : SettingLifetime {
    __forceinline SettingInit()
    {
        ContextScope scope(99);
        IniSettingAccess::AddToCollection(&uiDefaultNumSearchResults);
    }
};

int init_uiDefaultNumSearchResults()
{
    reinterpret_cast<SettingInit &>(uiDefaultNumSearchResults).SettingInit::SettingInit();
    return atexit(atexit_uiDefaultNumSearchResults);
}
}   // namespace ns_init_uiDefaultNumSearchResults

// @f4 0x142b416b0  bsplatform/BSModsManager.cpp:36
namespace ns_init_uiDownloadBufferSize {
// src: placeholder name init_uiDownloadBufferSize (dynamic initializer for 'bEnableBNetPlatform', PC_PDB_2019 0x142b416b0)

extern SettingT<INISettingCollection> uiDownloadBufferSize;
extern void atexit_uiDownloadBufferSize();

struct IniSettingAccess : SettingT<INISettingCollection> {
    static void AddToCollection(Setting *setting)
    {
        InitCollection();
        pCollection->Add(setting);
    }
};

struct ContextScope {
    uint32_t previous;
    ContextScope(uint32_t value) : previous(etMemContextS) { etMemContextS = value; }
    ~ContextScope() { etMemContextS = previous; }
};


struct SettingInit : SettingLifetime {
    __forceinline SettingInit()
    {
        ContextScope scope(99);
        IniSettingAccess::AddToCollection(&uiDownloadBufferSize);
    }
};

int init_uiDownloadBufferSize()
{
    reinterpret_cast<SettingInit &>(uiDownloadBufferSize).SettingInit::SettingInit();
    return atexit(atexit_uiDownloadBufferSize);
}
}   // namespace ns_init_uiDownloadBufferSize

// @f4 0x142b41720  bsplatform/BSModsManager.cpp:35
namespace ns_init_uiUploadBufferSize {
// src: placeholder name init_uiUploadBufferSize (dynamic initializer for 'bEnableBNetPlatform', PC_PDB_2019 0x142b41720)

extern SettingT<INISettingCollection> uiUploadBufferSize;
extern void atexit_uiUploadBufferSize();

struct IniSettingAccess : SettingT<INISettingCollection> {
    static void AddToCollection(Setting *setting)
    {
        InitCollection();
        pCollection->Add(setting);
    }
};

struct ContextScope {
    uint32_t previous;
    ContextScope(uint32_t value) : previous(etMemContextS) { etMemContextS = value; }
    ~ContextScope() { etMemContextS = previous; }
};


struct SettingInit : SettingLifetime {
    __forceinline SettingInit()
    {
        ContextScope scope(99);
        IniSettingAccess::AddToCollection(&uiUploadBufferSize);
    }
};

int init_uiUploadBufferSize()
{
    reinterpret_cast<SettingInit &>(uiUploadBufferSize).SettingInit::SettingInit();
    return atexit(atexit_uiUploadBufferSize);
}
}   // namespace ns_init_uiUploadBufferSize

// @f4 0x142c04200
// src: placeholder name atexit_uiDefaultNumSearchResults (dynamic atexit destructor of an INI setting; PC_PDB_2019 0x142c04200)

extern SettingT<INISettingCollection> uiDefaultNumSearchResults;

void atexit_uiDefaultNumSearchResults()
{
    uiDefaultNumSearchResults.~SettingT();
}

// @f4 0x142c04250
namespace ns_atexit_uiDownloadBufferSize {
extern SettingT<INISettingCollection> uiDownloadBufferSize;

// Atexit destructor of the INI setting uiDownloadBufferSize (BSModsManager.cpp).
// src: PC_PDB_2019 0x142c04250
void atexit_uiDownloadBufferSize()
{
    uiDownloadBufferSize.~SettingT();
}
}   // namespace ns_atexit_uiDownloadBufferSize

// @f4 0x142c042a0
namespace ns_atexit_uiUploadBufferSize {
// `dynamic atexit destructor for 'uiUploadBufferSize'' (BSModsManager.cpp)
// src: PC_PDB_2019 0x142c042a0
// The object (key "uiUploadBufferSize:Bethesda.net") is not in the shared symbol map yet, so it is referenced by address.
extern SettingT<INISettingCollection> uiUploadBufferSize;

void atexit_uiUploadBufferSize()
{
    uiUploadBufferSize.~SettingT<INISettingCollection>();
}
}   // namespace ns_atexit_uiUploadBufferSize
