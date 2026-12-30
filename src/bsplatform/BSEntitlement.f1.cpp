// Functions of bsplatform/BSEntitlement in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <vector>
#include <new>
#include <algorithm>
#include <string.h>
#include <stdlib.h>
#include <atomic>
#include <chrono>
#include <memory>
#include <utility>
#include <assert.h>

// @f4 0x1425f8900
namespace ns_std_this_thread_sleep_until {
// src: MSVC 2012 <thread> std::this_thread::sleep_until

struct xtime {
    long long sec;
    long nsec;
};

extern "C" {
__declspec(dllimport) int __cdecl xtime_get(xtime*, int);
__declspec(dllimport) long __cdecl _Xtime_diff_to_millis2(const xtime*, const xtime*);
__declspec(dllimport) void __cdecl _Thrd_sleep(const xtime*);
}

namespace Concurrency {
namespace details {
struct _CurrentScheduler {
    __declspec(dllimport) static unsigned int __cdecl _Id();
};
}
__declspec(dllimport) void __cdecl wait(unsigned int);
}

void std_this_thread_sleep_until(const xtime* abs_time) {
    if (Concurrency::details::_CurrentScheduler::_Id() != (unsigned int)-1) {
        xtime now;
        xtime_get(&now, 1);
        Concurrency::wait(_Xtime_diff_to_millis2(abs_time, &now));
        return;
    }
    _Thrd_sleep(abs_time);
}
}   // namespace ns_std_this_thread_sleep_until

// @f4 0x1425ff790
namespace ns_bnet_CallbackWrapper_Call_helper {
// bnet_CallbackWrapper_Call_helper: bnet request completion step (reasoned: bnet unit, works on a request result
// that holds a 2000-character message plus two status words).

extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

struct Result
{
    Result() : pFirst(0), pEnd(0), uiSize(0)
    {
        aStorage[0] = 0;
        pLast = pFirst;
        pUnknown7F0 = 0;
        pUnknown7F8 = 0;
    }
    ~Result()
    {
        if (pFirst)
            bnet_impl_detail_ToValue_ctor_helper(pFirst);
    }

    char* pFirst;
    char* pLast;
    char* pEnd;
    uint64_t uiSize;
    char aStorage[2000];   // inline text buffer
    void* pUnknown7F0;     // meaning unknown
    void* pUnknown7F8;     // meaning unknown
};

struct Handler
{
    virtual void UnknownVirtual00();
    virtual void UnknownVirtual08();
    virtual void UnknownVirtual10();
    virtual void* UnknownVirtual18();

    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    void* pTarget;          // meaning unknown

    void bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_SetStatus(void* pArg);
};


struct Context;
void bnet_InternalUser_SetSessionToken_bnet_Session_Token(Context* pContext, const Result* pResult);

struct State
{
    char aUnknown000[0x148];   // fields not used here
    Handler* pHandler;
    Handler* GetHandler() const { return pHandler; }
    uint64_t uiUnknown150;     // meaning unknown
    uint64_t uiUnknown158;     // meaning unknown
    float fTime;               // name is a guess
    float fStep;               // name is a guess
    long lPending;             // name is a guess (counter dropped by one)
};

struct Extra
{
    char aUnknown000[0x190];   // fields not used here
    uint64_t uiValue;
};

struct Network
{
    char aUnknown00000[0x1a5cc];   // fields not used here
    long lShutdown;                // name is a guess (non-zero skips the work)
};

extern Network* bnet_g_bnet;

struct Request
{
    State* pState;
    Extra* pExtra;
    Context* pContext;

    void bnet_CallbackWrapper_Call_helper(void* pUnused, const Result* pResult, void* pTarget, void* pArg);
};

void Request::bnet_CallbackWrapper_Call_helper(void* pUnused, const Result* pResult, void* pTarget, void* pArg)
{
    long lValue = _InterlockedOr(&bnet_g_bnet->lShutdown, 0);

    if (lValue == 0)
    {
        if (pTarget)
        {
            if (pState->GetHandler()->UnknownVirtual18() == 0)
            {
                pState->GetHandler()->pTarget = pTarget;
                pState->GetHandler()->bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_SetStatus(pArg);
            }
            Result kResult;
            bnet_InternalUser_SetSessionToken_bnet_Session_Token(pContext, &kResult);
        }
        else
        {
            bnet_InternalUser_SetSessionToken_bnet_Session_Token(pContext, pResult);
        }
        pExtra->uiValue = 0;
    }

    _InterlockedExchangeAdd(&pState->lPending, -1);
    pState->fTime += pState->fStep;
}
}   // namespace ns_bnet_CallbackWrapper_Call_helper

// @f4 0x142633270
namespace ns_bnet_JsonSubString_str_caller {
extern "C" void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

namespace bnet
{

struct HeapCharBuffer
{
    char* m_first;
    char* m_last;
    char* m_end;

    ~HeapCharBuffer()
    {
        if (m_first)
        {
            bnet_impl_detail_ToValue_ctor_helper(m_first);
        }
    }

    size_t Capacity() const
    {
        return static_cast<size_t>(m_end - m_first);
    }
};

struct FixedString128
{
    HeapCharBuffer m_heap;
    size_t m_length;
    char m_inline[0x80];

    const char* CStr() const
    {
        return m_heap.Capacity() ? m_heap.m_first : m_inline;
    }
};

struct StringSlice
{
    const char* m_data;
    size_t m_length;

    FixedString128 bnet_JsonSubString_str() const;
};

}

uint32_t bnet_PlatformStringToEnum(const char* apPlatformName);

uint32_t bnet_JsonSubString_str_caller(const bnet::StringSlice& arSlice)
{
    return bnet_PlatformStringToEnum(bnet::StringSlice(arSlice).bnet_JsonSubString_str().CStr());
}
}   // namespace ns_bnet_JsonSubString_str_caller

// @f4 0x142633720
namespace ns_std_Transform_bnet_JsonSubString_bnet_Platform_lambda_30ad5363 {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

namespace bnet { namespace _impl {
template <class T> class StdAllocator;

namespace _detail {
// Template name and arguments from Append. Field names are inferred.
template <class Char, size_t Capacity, int, int, class Allocator>
class FixedString
{
public:
    Char* pBegin;
    Char* pEnd;
    Char* pCapacityEnd;
    size_t length;
    Char inlineText[Capacity]; // Character storage used when there is no heap capacity.

    ~FixedString()
    {
        if (pBegin)
            bnet_impl_detail_ToValue_ctor_helper(pBegin);
    }

    const Char* c_str() const
    {
        return pCapacityEnd == pBegin ? inlineText : pBegin;
    }
};
}
}}

typedef bnet::_impl::_detail::FixedString<char, 128, 1, 1, bnet::_impl::StdAllocator<char> > PlatformString;

// Inferred from the pointer and length forwarded to Append.
struct TextRange
{
    const char* data;
    size_t length;
    TextRange(const TextRange& other) : data(other.data), length(other.length) {}
    PlatformString bnet_JsonSubString_str() const;
};

int bnet_PlatformStringToEnum(const char* name);

struct ParsePlatformName
{
    int operator()(TextRange name) const
    {
        return bnet_PlatformStringToEnum(name.bnet_JsonSubString_str().c_str());
    }
};

// src: reasoned from the platform-name conversion loop
int* TransformPlatformNames(const TextRange* first, const TextRange* last,
                            int* output, ParsePlatformName parse)
{
    for (; first != last; ++first, ++output)
        *output = parse(*first);
    return output;
}
}   // namespace ns_std_Transform_bnet_JsonSubString_bnet_Platform_lambda_30ad5363

// @f4 0x142633d20
namespace ns_bnet_JsonSubString_str_caller_2 {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);     // bnet free hook

namespace bnet {
namespace _impl {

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

    template <class U> struct rebind { typedef StdAllocator<U> other; };

    StdAllocator() {}
    template <class U> StdAllocator(const StdAllocator<U>&) {}

    pointer allocate(size_type n);
    void deallocate(pointer p, size_type) { bnet_impl_detail_ToValue_ctor_helper(p); }
    void construct(pointer p, const T& v) { ::new (p) T(v); }
    template <class U> void destroy(U* p) { p->~U(); }
    size_type max_size() const { return (size_t)-1 / sizeof(T); }
};

template <class T, class U> bool operator==(const StdAllocator<T>&, const StdAllocator<U>&) { return true; }
template <class T, class U> bool operator!=(const StdAllocator<T>&, const StdAllocator<U>&) { return false; }

namespace _detail {

template <class C, int N, int A, int B, class Alloc>
class FixedString
{
public:
    const C* c_str() const { return m_data.capacity() ? &m_data[0] : m_buffer; }

    std::vector<C, Alloc> m_data;   // 0x00
    size_t m_length;                // 0x18
    C m_buffer[N];                  // 0x20
};

}

template <int N, int A, int B, class Alloc>
class FixedString : public _detail::FixedString<char, N, A, B, Alloc>
{
};

}
}

typedef bnet::_impl::FixedString<128, 1, 1, bnet::_impl::StdAllocator<char> > FixedString128;

struct Source
{
    FixedString128 bnet_JsonSubString_str() const;
};

int bnet_PlatformStringToEnum(const char* apString);

struct Owner
{
    int bnet_JsonSubString_str_caller_2(const Source& arSource);
};

int Owner::bnet_JsonSubString_str_caller_2(const Source& arSource)
{
    return bnet_PlatformStringToEnum(arSource.bnet_JsonSubString_str().c_str());
}
}   // namespace ns_bnet_JsonSubString_str_caller_2

// @f4 0x142635280
namespace ns_std_Transform {
struct FixedString;
struct Context;

struct JsonSubString
{
    const char* begin;
    const char* end;
    JsonSubString(const JsonSubString& rhs_) { begin = rhs_.begin; end = rhs_.end; }
    JsonSubString() {}
};

extern "C" void (*bnet_impl_detail_ToValue_ctor_helper)(void*) throw();
extern "C" void bnet_impl_detail_FixedString_Append_128_uint64(FixedString*, const char*, uint64_t);
extern "C" FixedString* std_Transform_helper(Context*, FixedString*, JsonSubString*) throw();

static auto convert = [](Context* context, FixedString* temporary, JsonSubString* __restrict substring) -> FixedString*
{
    return std_Transform_helper(context, temporary, substring);
};

typedef decltype(convert) Lambda;

struct Context
{
    Lambda callable;
    JsonSubString substring;

    explicit Context(const Lambda& functor) : callable(functor) {}
};

struct FixedString
{
    char* data;
    char* end;
    union
    {
        char* storage;
        char* volatile storageForCompare;
    };
    uint64_t length;
    char buffer[128];

    void MoveFrom(FixedString& other)
    {
        length = 0;
        buffer[0] = '\0';
        char* oldData = data;
        end = oldData;

        char* otherStorage = other.storageForCompare;
        if (otherStorage != other.data)
        {
            if (this != &other)
            {
                if (oldData)
                {
                    bnet_impl_detail_ToValue_ctor_helper(oldData);
                    data = nullptr;
                    end = nullptr;
                    storage = nullptr;
                }

                data = other.data;
                end = other.end;
                storage = other.storage;
                other.data = nullptr;
                other.end = nullptr;
                other.storage = nullptr;
            }

            length = other.length;
        }
        else
        {
            auto t1 = other.buffer;
            bnet_impl_detail_FixedString_Append_128_uint64(this, t1, (other.length));
        }

        other.length = 0;
        other.buffer[0] = '\0';
        other.end = other.data;
    }

    ~FixedString() throw()
    {
        char* allocated = data;
        if (allocated != nullptr)
            bnet_impl_detail_ToValue_ctor_helper(allocated);
    }
};

FixedString* std_Transform(JsonSubString* first, JsonSubString* last, FixedString* result, Lambda functor)
{
    Context context(functor);

    for (; first != last; ++first, result += 1)
    {
        (&context.substring)[0] = *first;
        FixedString temporary;
        FixedString* value = functor(&context, &temporary, &context.substring);
        result->MoveFrom(*value);
    }

    return result;
}
}   // namespace ns_std_Transform

// @f4 0x142639c90
namespace ns_std_Insertion_sort1_FixedString {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

int bnet_impl_StringUtil_Compare_char_uint64(const char* left, const char* right, size_t count);

namespace bnet {
namespace _impl {

template <class T>
class StdAllocator // src: allocator type in the vector move assignment symbol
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

    void deallocate(T* memory, size_t)
    {
        bnet_impl_detail_ToValue_ctor_helper(memory);
    }

    T* allocate(size_t count);
    size_t max_size() const { return size_t(-1) / sizeof(T); }

    template <class U>
    bool operator==(const StdAllocator<U>&) const { return true; }

    template <class U>
    bool operator!=(const StdAllocator<U>&) const { return false; }
};

namespace _detail {

template <class Char, size_t Capacity, bool Terminated, bool CanGrow, class Allocator>
class FixedString // src: type in the Append symbol
{
public:
    FixedString(FixedString&& source)
    {
        Clear();
        MoveFrom(source);
    }

    FixedString& operator=(FixedString&& source)
    {
        Clear();
        MoveFrom(source);
        return *this;
    }

    bool operator<(const FixedString& right) const
    {
        return bnet_impl_StringUtil_Compare_char_uint64(Data(), right.Data(), (std::min)(length + 1, right.length + 1)) < 0;
    }

private:
    void Append(const Char* text, size_t count); // src: Append symbol

    const Char* Data() const
    {
        return UsesHeap() ? storage.data() : inlineText;
    }

    bool UsesHeap() const
    {
        return storage.capacity() != 0;
    }

    void Clear()
    {
        length = 0;
        inlineText[0] = Char();
        storage.clear();
    }

    void MoveFrom(FixedString& source)
    {
        if (source.UsesHeap())
        {
            storage = std::move(source.storage);
            length = source.length;
        }
        else
        {
            Append(source.Data(), source.length);
        }
        source.Clear();
    }

    std::vector<Char, Allocator> storage;
    size_t length;
    Char inlineText[Capacity];
};

} // namespace _detail
} // namespace _impl
} // namespace bnet

// src: specialization in the Append symbol
typedef bnet::_impl::_detail::FixedString<char, 10, true, true, bnet::_impl::StdAllocator<char> > String;

String* std_Move_backward_bnet(String* first, String* last, String* result, std::bidirectional_iterator_tag);

// src: reasoned insertion sort over a range of fixed strings
void std_Insertion_sort1_FixedString(String* first, String* last)
{
    if (first == last)
        return;

    for (String* next = first; ++next != last;)
    {
        String* hole = next;
        String value = std::move(*next);
        if (value < *first)
        {
            std_Move_backward_bnet(first, next, ++hole, std::bidirectional_iterator_tag());
            *first = std::move(value);
        }
        else
        {
            for (String* previous = hole; value < *--previous; hole = previous)
                *hole = std::move(*previous);
            *hole = std::move(value);
        }
    }
}
}   // namespace ns_std_Insertion_sort1_FixedString

// @f4 0x14263a020
namespace ns_std_Make_heap_FixedString {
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

namespace _detail
{
template <class C, int N, int A, int B, class Alloc>
class FixedString
{
public:
    std::vector<C, Alloc> m_dynamicBuffer;
    unsigned __int64 m_length;
    C m_buffer[N];

    FixedString(FixedString&& arOther) : m_length(0)
    {
        m_buffer[0] = 0;
        m_dynamicBuffer.clear();
        if (arOther.UsesDynamicBuffer()) {
            m_dynamicBuffer = std::move(arOther.m_dynamicBuffer);
            m_length = arOther.m_length;
        } else if (arOther.UsesInlineBuffer()) {
            Append(arOther.m_buffer, arOther.m_length);
        }
        arOther.Clear();
    }

    FixedString& operator=(FixedString&& arOther)
    {
        Clear();
        if (arOther.UsesDynamicBuffer()) {
            m_dynamicBuffer = std::move(arOther.m_dynamicBuffer);
            m_length = arOther.m_length;
        } else if (arOther.UsesInlineBuffer()) {
            Append(arOther.m_buffer, arOther.m_length);
        }
        arOther.Clear();
        return *this;
    }

    bool UsesDynamicBuffer() const { return m_dynamicBuffer.capacity() != 0; }
    bool UsesInlineBuffer() const { return m_dynamicBuffer.capacity() == 0; }

    void Clear()
    {
        m_length = 0;
        m_buffer[0] = 0;
        m_dynamicBuffer.clear();
    }

private:
    void Append(const C* apData, size_t auiCount);
};
}

template <int N, int A, int B, class Alloc>
class FixedString : public _detail::FixedString<char, N, A, B, Alloc>
{
};
}
}

extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

template <class T>
void bnet::_impl::StdAllocator<T>::deallocate(T* ptr, size_t count)
{
    bnet_impl_detail_ToValue_ctor_helper(ptr);
}

typedef bnet::_impl::_detail::FixedString<char, 10, 1, 1, bnet::_impl::StdAllocator<char> > FixedStringT;

void std_Adjust_heap_FixedString(FixedStringT* apFirst, __int64 aiHole, __int64 aiBottom, FixedStringT&& arValue);

void std_Make_heap_FixedString(FixedStringT* apFirst, FixedStringT* apLast, __int64* apDiff, FixedStringT* apValue)
{
    __int64 iBottom = apLast - apFirst;
    for (__int64 iHole = iBottom / 2; 0 < iHole;) {
        --iHole;
        FixedStringT kValue(std::move(*(apFirst + iHole)));
        std_Adjust_heap_FixedString(apFirst, iHole, iBottom, std::move(kValue));
    }
}
}   // namespace ns_std_Make_heap_FixedString

// @f4 0x14263a560
namespace ns_std_Pop_heap_0_FixedString {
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

namespace _detail
{
template <class C, int N, int A, int B, class Alloc>
class FixedString
{
public:
    std::vector<C, Alloc> m_dynamicBuffer;
    unsigned __int64 m_length;
    C m_buffer[N];

    FixedString(FixedString&& arOther) : m_length(0)
    {
        m_buffer[0] = 0;
        m_dynamicBuffer.clear();
        if (arOther.m_dynamicBuffer.capacity() != 0) {
            m_dynamicBuffer = std::move(arOther.m_dynamicBuffer);
            m_length = arOther.m_length;
        } else {
            Append(arOther.m_buffer, arOther.m_length);
        }
        arOther.Clear();
    }

    FixedString& operator=(FixedString&& arOther)
    {
        Clear();
        if (arOther.m_dynamicBuffer.capacity() != 0) {
            m_dynamicBuffer = std::move(arOther.m_dynamicBuffer);
            m_length = arOther.m_length;
        } else {
            Append(arOther.m_buffer, arOther.m_length);
        }
        arOther.Clear();
        return *this;
    }

    void Clear()
    {
        m_length = 0;
        m_buffer[0] = 0;
        m_dynamicBuffer.clear();
    }

private:
    void Append(const C* apData, size_t auiCount);
};
}

template <int N, int A, int B, class Alloc>
class FixedString : public _detail::FixedString<char, N, A, B, Alloc>
{
};
}
}

extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

template <class T>
void bnet::_impl::StdAllocator<T>::deallocate(T* ptr, size_t count)
{
    bnet_impl_detail_ToValue_ctor_helper(ptr);
}

typedef bnet::_impl::_detail::FixedString<char, 10, 1, 1, bnet::_impl::StdAllocator<char> > FixedStringT;

void std_Adjust_heap_FixedString(FixedStringT* apFirst, __int64 aiHole, __int64 aiBottom, FixedStringT&& arValue);

void std_Pop_heap_0_FixedString(FixedStringT* apFirst, FixedStringT* apLast, FixedStringT* apValue)
{
    FixedStringT kValue(std::move(*(apLast - 1)));
    *(apLast - 1) = std::move(*apFirst);
    std_Adjust_heap_FixedString(apFirst, 0, (apLast - 1) - apFirst, std::move(kValue));
}
}   // namespace ns_std_Pop_heap_0_FixedString

// @f4 0x14263b140
namespace ns_std_swap_bnet_impl_FixedString_10_1_1_bnet_impl_StdAllocator_char {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

namespace bnet {
namespace _impl {
template <class T> class StdAllocator;
}
}

namespace std {
template <class T, class Allocator>
class vector
{
public:
    vector() : first(0), capacityEnd(0) {}

    ~vector()
    {
        if (first)
            bnet_impl_detail_ToValue_ctor_helper(first);
    }

    vector& operator=(vector&& other);

    bool HasStorage() const { return capacityEnd - first != 0; }
    void clear() { last = first; }

private:
    T* first;
    T* last;
    T* capacityEnd;
};
}

namespace bnet {
namespace _impl {
namespace _detail {
template <class T, unsigned int Capacity, bool Grow, bool Terminate, class Allocator>
class FixedString
{
public:
    FixedString(FixedString&& other)
    {
        Clear();
        MoveFrom(other);
        other.Clear();
    }

    __forceinline void Swap(FixedString& other)
    {
        FixedString temporary(static_cast<FixedString&&>(*this));
        const unsigned __int64 savedLength = temporary.length;

        Clear();
        MoveFrom(other);
        other.Clear();

        other.Clear();
        if (temporary.storage.HasStorage())
        {
            other.storage = static_cast<std::vector<T, Allocator>&&>(temporary.storage);
            other.length = temporary.length;
        }
        else
        {
            other.Append(temporary.local, savedLength);
        }
    }

private:
    void Append(const T* text, unsigned __int64 count);

    void Clear()
    {
        length = 0;
        local[0] = 0;
        storage.clear();
    }

    void MoveFrom(FixedString& other)
    {
        if (other.storage.HasStorage())
        {
            storage = static_cast<std::vector<T, Allocator>&&>(other.storage);
            length = other.length;
        }
        else
        {
            Append(other.local, other.length);
        }
    }

    std::vector<T, Allocator> storage;
    unsigned __int64 length;
    T local[Capacity];
};
}
}
}

typedef bnet::_impl::_detail::FixedString<char, 10, true, true,
    bnet::_impl::StdAllocator<char> > String;

void std_swap_bnet_impl_FixedString_10_1_1_bnet_impl_StdAllocator_char(String& first, String& second)
{
    first.Swap(second);
}
}   // namespace ns_std_swap_bnet_impl_FixedString_10_1_1_bnet_impl_StdAllocator_char

// @f4 0x14263d430
namespace ns_bnet_BuildUrl_helper {
extern const char str_u[];
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* ptr);

struct EntryRecord {
    uint32_t value;
    uint32_t extra;
};

template <class T>
struct BNetAllocator {
    typedef T value_type;
    typedef T* pointer;
    typedef const T* const_pointer;
    typedef T& reference;
    typedef const T& const_reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;

    template <class U>
    struct rebind {
        typedef BNetAllocator<U> other;
    };

    BNetAllocator() {}
    template <class U>
    BNetAllocator(const BNetAllocator<U>&) {}

    pointer allocate(size_type count);
    void deallocate(pointer ptr, size_type)
    {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
    }

    void construct(pointer ptr, const T& val) { new (ptr) T(val); }
    void destroy(pointer ptr) { ptr->~T(); }
    size_type max_size() const { return static_cast<size_type>(-1) / sizeof(T); }
};

template <size_t BufferSize>
class DynFixedString {
public:
    DynFixedString()
        : heapBuffer(), length(0)
    {
        buffer[0] = '\0';
        heapBuffer.clear();
    }

    const char* CStr() const
    {
        return (heapBuffer.capacity() == 0) ? buffer : &heapBuffer[0];
    }

    std::vector<char, BNetAllocator<char>> heapBuffer;
    size_t length;
    char buffer[BufferSize];
};

struct JsonWriter;
void bnet_QueryArray_Open(JsonWriter* writer);
void bnet_QueryArray_Close(JsonWriter* writer);
void bnet_QueryArray_Push_bool(JsonWriter* writer, const char* text, bool escape);
DynFixedString<0x20>* bnet_impl_detail_FixedString_format_32_1(DynFixedString<0x20>* out, const char* format, ...);

struct JsonWriter {
    JsonWriter()
        : text(), depth(0), needComma(true), compact(true)
    {}

    DynFixedString<500> text;
    uint64_t depth;
    bool needComma;
    bool compact;
};

struct EntryList {
    EntryRecord* items;
    size_t count;

    JsonWriter bnet_BuildUrl_helper() const;
};

JsonWriter EntryList::bnet_BuildUrl_helper() const
{
    JsonWriter writer;
    bnet_QueryArray_Open(&writer);

    EntryRecord* current = items;
    EntryRecord* finish = current + count;
    for (; current != finish; ++current) {
        DynFixedString<0x20> formatted;
        DynFixedString<0x20>* result = bnet_impl_detail_FixedString_format_32_1(&formatted, str_u, current->value);
        bnet_QueryArray_Push_bool(&writer, result->CStr(), false);
    }

    bnet_QueryArray_Close(&writer);
    return writer;
}
}   // namespace ns_bnet_BuildUrl_helper

// @f4 0x142640190
namespace ns_sha256_test {
// src: reasoned  (SHA-256 self test over two known vectors)
union hash_state {
    struct {
        unsigned __int64 length;
        unsigned int state[8];
        unsigned int curlen;
        unsigned char buf[0x40];
    } sha256;
    unsigned char pad[0x110];
};
struct Sha256Vec {
    const char* in;
    unsigned char digest[32];
};
extern Sha256Vec sha256_test_data[2];
void sha256_process(hash_state* c, const char* data, unsigned __int64 len);
int sha256_done(hash_state* c, unsigned char* out);

int sha256_test()
{
    for (int i = 0; i < 2; ++i) {
        hash_state ctx;
        unsigned char out[32];
        ctx.sha256.curlen = 0;
        ctx.sha256.length = 0;
        ctx.sha256.state[0] = 0x6a09e667;
        ctx.sha256.state[1] = 0xbb67ae85;
        ctx.sha256.state[2] = 0x3c6ef372;
        ctx.sha256.state[3] = 0xa54ff53a;
        ctx.sha256.state[4] = 0x510e527f;
        ctx.sha256.state[5] = 0x9b05688c;
        ctx.sha256.state[6] = 0x1f83d9ab;
        ctx.sha256.state[7] = 0x5be0cd19;
        sha256_process(&ctx, sha256_test_data[i].in, strlen(sha256_test_data[i].in));
        sha256_done(&ctx, out);
        if (memcmp(out, sha256_test_data[i].digest, 32) != 0)
            return 5;
    }
    return 0;
}
}   // namespace ns_sha256_test

// @f4 0x1426402c0
#pragma push_macro("Ch")
#pragma push_macro("Gamma0")
#pragma push_macro("Gamma1")
#pragma push_macro("Maj")
#pragma push_macro("RND")
#pragma push_macro("Sigma0")
#pragma push_macro("Sigma1")
namespace ns_sha256_compress {
extern "C" {

struct sha256_state {
    uint64_t length;
    uint32_t state[8];
    uint32_t curlen;
    unsigned char buf[64];
};

union hash_state {
    struct sha256_state sha256;
};

static __forceinline uint32_t ror32(uint32_t word, int i) {
    return _lrotr(word, i);
}

#define Ch(x,y,z) ((z) ^ ((x) & ((y) ^ (z))))

#define Maj(x,y,z) ((((x) | (y)) & (z)) | ((x) & (y)))

#define Sigma0(x) (_lrotr(x, 2) ^ _lrotr(x, 13) ^ _lrotr(x, 22))

#define Sigma1(x) (_lrotr(x, 6) ^ _lrotr(x, 11) ^ _lrotr(x, 25))

#define Gamma0(x) (_lrotr(x, 7) ^ _lrotr(x, 18) ^ ((x) >> 3))

#define Gamma1(x) (_lrotr(x, 17) ^ _lrotr(x, 19) ^ ((x) >> 10))

#define RND(a,b,c,d,e,f,g,h,i,ki) do { t0 = (h) + Sigma1(e) + Ch(e,f,g) + (ki) + W[i]; t1 = Sigma0(a) + Maj(a,b,c); (d) += t0; (h) = t0 + t1; } while (0)

// src: LibTomCrypt sha256_compress 0x1426402c0
int sha256_compress(hash_state* md, unsigned char* buf) {
    uint32_t S[8], W[64], t0, t1;
    int i;

    for (i = 0; i < 8; i++) {
        S[i] = md->sha256.state[i];
    }

    for (i = 0; i < 16; i++) {
        const unsigned char* p = buf + (4 * i);
        W[i] = (static_cast<uint32_t>(p[0]) << 24) |
               (static_cast<uint32_t>(p[1]) << 16) |
               (static_cast<uint32_t>(p[2]) << 8) |
               static_cast<uint32_t>(p[3]);
    }

    for (i = 16; i < 64; i++) {
        W[i] = Gamma1(W[i - 2]) + Gamma0(W[i - 15]) + W[i - 16] + W[i - 7];
    }

    RND(S[0], S[1], S[2], S[3], S[4], S[5], S[6], S[7], 0, 0x428a2f98u);
    RND(S[7], S[0], S[1], S[2], S[3], S[4], S[5], S[6], 1, 0x71374491u);
    RND(S[6], S[7], S[0], S[1], S[2], S[3], S[4], S[5], 2, 0xb5c0fbcfu);
    RND(S[5], S[6], S[7], S[0], S[1], S[2], S[3], S[4], 3, 0xe9b5dba5u);
    RND(S[4], S[5], S[6], S[7], S[0], S[1], S[2], S[3], 4, 0x3956c25bu);
    RND(S[3], S[4], S[5], S[6], S[7], S[0], S[1], S[2], 5, 0x59f111f1u);
    RND(S[2], S[3], S[4], S[5], S[6], S[7], S[0], S[1], 6, 0x923f82a4u);
    RND(S[1], S[2], S[3], S[4], S[5], S[6], S[7], S[0], 7, 0xab1c5ed5u);
    RND(S[0], S[1], S[2], S[3], S[4], S[5], S[6], S[7], 8, 0xd807aa98u);
    RND(S[7], S[0], S[1], S[2], S[3], S[4], S[5], S[6], 9, 0x12835b01u);
    RND(S[6], S[7], S[0], S[1], S[2], S[3], S[4], S[5], 10, 0x243185beu);
    RND(S[5], S[6], S[7], S[0], S[1], S[2], S[3], S[4], 11, 0x550c7dc3u);
    RND(S[4], S[5], S[6], S[7], S[0], S[1], S[2], S[3], 12, 0x72be5d74u);
    RND(S[3], S[4], S[5], S[6], S[7], S[0], S[1], S[2], 13, 0x80deb1feu);
    RND(S[2], S[3], S[4], S[5], S[6], S[7], S[0], S[1], 14, 0x9bdc06a7u);
    RND(S[1], S[2], S[3], S[4], S[5], S[6], S[7], S[0], 15, 0xc19bf174u);
    RND(S[0], S[1], S[2], S[3], S[4], S[5], S[6], S[7], 16, 0xe49b69c1u);
    RND(S[7], S[0], S[1], S[2], S[3], S[4], S[5], S[6], 17, 0xefbe4786u);
    RND(S[6], S[7], S[0], S[1], S[2], S[3], S[4], S[5], 18, 0x0fc19dc6u);
    RND(S[5], S[6], S[7], S[0], S[1], S[2], S[3], S[4], 19, 0x240ca1ccu);
    RND(S[4], S[5], S[6], S[7], S[0], S[1], S[2], S[3], 20, 0x2de92c6fu);
    RND(S[3], S[4], S[5], S[6], S[7], S[0], S[1], S[2], 21, 0x4a7484aau);
    RND(S[2], S[3], S[4], S[5], S[6], S[7], S[0], S[1], 22, 0x5cb0a9dcu);
    RND(S[1], S[2], S[3], S[4], S[5], S[6], S[7], S[0], 23, 0x76f988dau);
    RND(S[0], S[1], S[2], S[3], S[4], S[5], S[6], S[7], 24, 0x983e5152u);
    RND(S[7], S[0], S[1], S[2], S[3], S[4], S[5], S[6], 25, 0xa831c66du);
    RND(S[6], S[7], S[0], S[1], S[2], S[3], S[4], S[5], 26, 0xb00327c8u);
    RND(S[5], S[6], S[7], S[0], S[1], S[2], S[3], S[4], 27, 0xbf597fc7u);
    RND(S[4], S[5], S[6], S[7], S[0], S[1], S[2], S[3], 28, 0xc6e00bf3u);
    RND(S[3], S[4], S[5], S[6], S[7], S[0], S[1], S[2], 29, 0xd5a79147u);
    RND(S[2], S[3], S[4], S[5], S[6], S[7], S[0], S[1], 30, 0x06ca6351u);
    RND(S[1], S[2], S[3], S[4], S[5], S[6], S[7], S[0], 31, 0x14292967u);
    RND(S[0], S[1], S[2], S[3], S[4], S[5], S[6], S[7], 32, 0x27b70a85u);
    RND(S[7], S[0], S[1], S[2], S[3], S[4], S[5], S[6], 33, 0x2e1b2138u);
    RND(S[6], S[7], S[0], S[1], S[2], S[3], S[4], S[5], 34, 0x4d2c6dfcu);
    RND(S[5], S[6], S[7], S[0], S[1], S[2], S[3], S[4], 35, 0x53380d13u);
    RND(S[4], S[5], S[6], S[7], S[0], S[1], S[2], S[3], 36, 0x650a7354u);
    RND(S[3], S[4], S[5], S[6], S[7], S[0], S[1], S[2], 37, 0x766a0abbu);
    RND(S[2], S[3], S[4], S[5], S[6], S[7], S[0], S[1], 38, 0x81c2c92eu);
    RND(S[1], S[2], S[3], S[4], S[5], S[6], S[7], S[0], 39, 0x92722c85u);
    RND(S[0], S[1], S[2], S[3], S[4], S[5], S[6], S[7], 40, 0xa2bfe8a1u);
    RND(S[7], S[0], S[1], S[2], S[3], S[4], S[5], S[6], 41, 0xa81a664bu);
    RND(S[6], S[7], S[0], S[1], S[2], S[3], S[4], S[5], 42, 0xc24b8b70u);
    RND(S[5], S[6], S[7], S[0], S[1], S[2], S[3], S[4], 43, 0xc76c51a3u);
    RND(S[4], S[5], S[6], S[7], S[0], S[1], S[2], S[3], 44, 0xd192e819u);
    RND(S[3], S[4], S[5], S[6], S[7], S[0], S[1], S[2], 45, 0xd6990624u);
    RND(S[2], S[3], S[4], S[5], S[6], S[7], S[0], S[1], 46, 0xf40e3585u);
    RND(S[1], S[2], S[3], S[4], S[5], S[6], S[7], S[0], 47, 0x106aa070u);
    RND(S[0], S[1], S[2], S[3], S[4], S[5], S[6], S[7], 48, 0x19a4c116u);
    RND(S[7], S[0], S[1], S[2], S[3], S[4], S[5], S[6], 49, 0x1e376c08u);
    RND(S[6], S[7], S[0], S[1], S[2], S[3], S[4], S[5], 50, 0x2748774cu);
    RND(S[5], S[6], S[7], S[0], S[1], S[2], S[3], S[4], 51, 0x34b0bcb5u);
    RND(S[4], S[5], S[6], S[7], S[0], S[1], S[2], S[3], 52, 0x391c0cb3u);
    RND(S[3], S[4], S[5], S[6], S[7], S[0], S[1], S[2], 53, 0x4ed8aa4au);
    RND(S[2], S[3], S[4], S[5], S[6], S[7], S[0], S[1], 54, 0x5b9cca4fu);
    RND(S[1], S[2], S[3], S[4], S[5], S[6], S[7], S[0], 55, 0x682e6ff3u);
    RND(S[0], S[1], S[2], S[3], S[4], S[5], S[6], S[7], 56, 0x748f82eeu);
    RND(S[7], S[0], S[1], S[2], S[3], S[4], S[5], S[6], 57, 0x78a5636fu);
    RND(S[6], S[7], S[0], S[1], S[2], S[3], S[4], S[5], 58, 0x84c87814u);
    RND(S[5], S[6], S[7], S[0], S[1], S[2], S[3], S[4], 59, 0x8cc70208u);
    RND(S[4], S[5], S[6], S[7], S[0], S[1], S[2], S[3], 60, 0x90befffau);
    RND(S[3], S[4], S[5], S[6], S[7], S[0], S[1], S[2], 61, 0xa4506cebu);
    RND(S[2], S[3], S[4], S[5], S[6], S[7], S[0], S[1], 62, 0xbef9a3f7u);
    RND(S[1], S[2], S[3], S[4], S[5], S[6], S[7], S[0], 63, 0xc67178f2u);

    for (i = 0; i < 8; i++) {
        md->sha256.state[i] = md->sha256.state[i] + S[i];
    }

    return 0;
}

}
}   // namespace ns_sha256_compress
#pragma pop_macro("Ch")
#pragma pop_macro("Gamma0")
#pragma pop_macro("Gamma1")
#pragma pop_macro("Maj")
#pragma pop_macro("RND")
#pragma pop_macro("Sigma0")
#pragma pop_macro("Sigma1")

// @f4 0x142641c20
struct hash_state;

extern "C" void crypt_argchk(const char *expr, const char *file, int line);
extern "C" int sha256_done_2(hash_state *, unsigned char *);

int sha224_done(hash_state *md, unsigned char *out) {
    unsigned char tmp[28];
    if (md == 0)
        crypt_argchk("md != NULL", "src\\hashes\\sha2\\sha224.c", 0x48);
    if (out == 0)
        crypt_argchk("out != NULL", "src\\hashes\\sha2\\sha224.c", 0x49);
    int result = sha256_done_2(md, tmp);
    *(unsigned __int64 *)(out) = *(unsigned __int64 *)(tmp);
    *(unsigned __int64 *)(out + 8) = *(unsigned __int64 *)(tmp + 8);
    *(unsigned __int64 *)(out + 0x10) = *(unsigned __int64 *)(tmp + 0x10);
    *(unsigned int *)(out + 0x18) = *(unsigned int *)(tmp + 0x18);
    return result;
}

// @f4 0x142641cc0
namespace ns_sha224_test {
struct hash_state {
    uint64_t count;
    uint32_t state[8];
    uint32_t unk28;
    uint8_t unk2c[0xe4];
};

struct HashCheckEntry {
    const char* text;
    uint8_t expected[0x1c];
    uint32_t unk24;
};

extern HashCheckEntry sha224_test_data[];

void sha256_process(hash_state* state, const char* data, size_t length);
int sha256_done_2(hash_state* state, uint8_t* digest);

int sha224_test()
{
    HashCheckEntry* entries = sha224_test_data;
    HashCheckEntry* entry = entries;
    int index = 0;
    for (; index < 2; ++index, ++entry) {
        const char* text = entry->text;
        uint8_t digest[0x20];
        uint8_t computed[0x1c];
        hash_state state;
        state.unk28 = 0;
        state.count = 0;
        state.state[0] = 0xc1059ed8;
        state.state[1] = 0x367cd507;
        state.state[2] = 0x3070dd17;
        state.state[3] = 0xf70e5939;
        state.state[4] = 0xffc00b31;
        state.state[5] = 0x68581511;
        state.state[6] = 0x64f98fa7;
        state.state[7] = 0xbefa4fa4;
        sha256_process(&state, text, strlen(text));
        sha256_done_2(&state, digest);
        memcpy(computed, digest, 0x1c);
        if (memcmp(computed, entries[index].expected, 0x1c) != 0)
            return 5;
    }
    return 0;
}
}   // namespace ns_sha224_test

// @f4 0x142642140
namespace ns_sha1_test {
// src: reasoned  (SHA-1 self test over two known vectors)
struct Sha1Ctx {
    unsigned __int64 count;
    unsigned int h[5];
    unsigned int pos;
    unsigned char buf[0xf0];
};
struct Sha1Vec {
    const char* in;
    unsigned char digest[20];
    unsigned char pad[4];
};
extern Sha1Vec sha1_test_data[2];
void sha1_process(Sha1Ctx* c, const char* data, unsigned __int64 len);
void sha1_done(Sha1Ctx* c, unsigned char* out);

int sha1_test()
{
    for (int i = 0; i < 2; ++i) {
        Sha1Ctx ctx;
        unsigned char out[20];
        ctx.h[0] = 0x67452301;
        ctx.h[1] = 0xefcdab89;
        ctx.h[2] = 0x98badcfe;
        ctx.h[3] = 0x10325476;
        ctx.h[4] = 0xc3d2e1f0;
        ctx.pos = 0;
        ctx.count = 0;
        sha1_process(&ctx, sha1_test_data[i].in, strlen(sha1_test_data[i].in));
        sha1_done(&ctx, out);
        if (memcmp(out, sha1_test_data[i].digest, 20) != 0)
            return 5;
    }
    return 0;
}
}   // namespace ns_sha1_test

// @f4 0x142642260
namespace ns_sha1_compress {
extern "C" {

struct sha1_state {
    uint64_t length;
    uint32_t state[5];
    uint32_t curlen;
    unsigned char buf[64];
};

union hash_state {
    struct sha1_state sha1;
};

static __forceinline uint32_t rol32(uint32_t word, int i) {
    return _lrotl(word, i);
}

static __forceinline uint32_t F0(uint32_t x, uint32_t y, uint32_t z) {
    return z ^ (x & (y ^ z));
}

static __forceinline uint32_t F1(uint32_t x, uint32_t y, uint32_t z) {
    return x ^ y ^ z;
}

static __forceinline uint32_t F2(uint32_t x, uint32_t y, uint32_t z) {
    return (x & y) | (z & (x | y));
}

static __forceinline uint32_t F3(uint32_t x, uint32_t y, uint32_t z) {
    return x ^ y ^ z;
}

static __forceinline void FF0(uint32_t a, uint32_t& b, uint32_t c, uint32_t d, uint32_t& e, uint32_t wi) {
    e = rol32(a, 5) + F0(b, c, d) + e + wi + 0x5a827999u;
    b = rol32(b, 30);
}

static __forceinline void FF1(uint32_t a, uint32_t& b, uint32_t c, uint32_t d, uint32_t& e, uint32_t wi) {
    e = rol32(a, 5) + F1(b, c, d) + e + wi + 0x6ed9eba1u;
    b = rol32(b, 30);
}

static __forceinline void FF2(uint32_t a, uint32_t& b, uint32_t c, uint32_t d, uint32_t& e, uint32_t wi) {
    e = rol32(a, 5) + F2(b, c, d) + e + wi + 0x8f1bbcdcu;
    b = rol32(b, 30);
}

static __forceinline void FF3(uint32_t a, uint32_t& b, uint32_t c, uint32_t d, uint32_t& e, uint32_t wi) {
    e = rol32(a, 5) + F3(b, c, d) + e + wi + 0xca62c1d6u;
    b = rol32(b, 30);
}

// src: LibTomCrypt sha1_compress 0x142642260
int sha1_compress(hash_state* md, unsigned char* buf) {
    uint32_t a, b, c, d, e;
    uint32_t W[80];
    uint32_t i;

    for (i = 0; i < 16; i++) {
        const unsigned char* p = buf + (4 * i);
        W[i] = (static_cast<uint32_t>(p[0]) << 24) |
               (static_cast<uint32_t>(p[1]) << 16) |
               (static_cast<uint32_t>(p[2]) << 8) |
               static_cast<uint32_t>(p[3]);
    }

    a = md->sha1.state[0];
    b = md->sha1.state[1];
    c = md->sha1.state[2];
    d = md->sha1.state[3];
    e = md->sha1.state[4];

    for (i = 16; i < 80; i++) {
        W[i] = rol32(W[i - 3] ^ W[i - 8] ^ W[i - 14] ^ W[i - 16], 1);
    }

    for (i = 0; i < 20; ) {
        FF0(a, b, c, d, e, W[i++]);
        FF0(e, a, b, c, d, W[i++]);
        FF0(d, e, a, b, c, W[i++]);
        FF0(c, d, e, a, b, W[i++]);
        FF0(b, c, d, e, a, W[i++]);
    }

    for (; i < 40; ) {
        FF1(a, b, c, d, e, W[i++]);
        FF1(e, a, b, c, d, W[i++]);
        FF1(d, e, a, b, c, W[i++]);
        FF1(c, d, e, a, b, W[i++]);
        FF1(b, c, d, e, a, W[i++]);
    }

    for (; i < 60; ) {
        FF2(a, b, c, d, e, W[i++]);
        FF2(e, a, b, c, d, W[i++]);
        FF2(d, e, a, b, c, W[i++]);
        FF2(c, d, e, a, b, W[i++]);
        FF2(b, c, d, e, a, W[i++]);
    }

    for (; i < 80; ) {
        FF3(a, b, c, d, e, W[i++]);
        FF3(e, a, b, c, d, W[i++]);
        FF3(d, e, a, b, c, W[i++]);
        FF3(c, d, e, a, b, W[i++]);
        FF3(b, c, d, e, a, W[i++]);
    }

    md->sha1.state[0] = md->sha1.state[0] + a;
    md->sha1.state[1] = md->sha1.state[1] + b;
    md->sha1.state[2] = md->sha1.state[2] + c;
    md->sha1.state[3] = md->sha1.state[3] + d;
    md->sha1.state[4] = md->sha1.state[4] + e;

    return 0;
}

}
}   // namespace ns_sha1_compress

// @f4 0x14264a3a0
namespace ns_bnet_CallbackWrapper_Call_helper_3 {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* apBlock);   // the library's deallocator
extern void* (*bnet_impl_Memory_s_allocator)(size_t auiSize);   // the library's allocator

namespace bnet {
namespace _impl {

// The library's allocator: the deallocator above and its allocator counterpart.
template <class T>
class StdAllocator {
public:
    typedef T value_type;
    typedef T* pointer;
    typedef const T* const_pointer;
    typedef T& reference;
    typedef const T& const_reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;
    template <class U> struct rebind { typedef StdAllocator<U> other; };

    StdAllocator() {}
    template <class U> StdAllocator(const StdAllocator<U>&) {}

    pointer address(reference arValue) const { return &arValue; }
    pointer allocate(size_type auiCount) { return static_cast<pointer>(bnet_impl_Memory_s_allocator(auiCount * sizeof(T))); }
    void deallocate(pointer apBlock, size_type) { bnet_impl_detail_ToValue_ctor_helper(apBlock); }
    size_type max_size() const { return size_t(-1) / sizeof(T); }
    template <class U, class A> void construct(U* apWhere, A&& arValue) { ::new (apWhere) U(std::forward<A>(arValue)); }
    template <class U> void destroy(U* apWhere) { apWhere->~U(); }
};

template <class T, class U>
bool operator==(const StdAllocator<T>&, const StdAllocator<U>&) { return true; }
template <class T, class U>
bool operator!=(const StdAllocator<T>&, const StdAllocator<U>&) { return false; }

// Text with inline storage for N chars: the heap vector, the length and the characters in place.
template <unsigned N>
class FixedString {
public:
    FixedString() : uiLength(0)
    {
        acBuffer[0] = 0;
        Clear();
    }
    void Clear()
    {
        uiLength = 0;
        acBuffer[0] = 0;
        kHeap.clear();
    }

    std::vector<char, StdAllocator<char> > kHeap;
    unsigned __int64 uiLength;
    char acBuffer[N];
};

// Text with inline storage only.
template <unsigned N>
class InlineString {
public:
    InlineString() : uiLength(0) { acBuffer[0] = 0; }
    void bnet_impl_detail_FixedString_Append_char_256_0(const void* apText);   // assigns another string's text

    unsigned __int64 uiReserved;
    unsigned __int64 uiLength;
    char acBuffer[N];
};

}  // namespace _impl

// An error code with its message.
struct BNetErrorInfo {
    explicit BNetErrorInfo(unsigned __int64 auiCode) : uiCode(auiCode) {}

    unsigned __int64 uiCode;
    _impl::InlineString<0x100> kMessage;
};

// The result of a session authentication: the session token and two values that come with it.
struct SessionAuthResult {
    SessionAuthResult() : pValue0(0), pValue1(0) {}

    _impl::FixedString<0x7d0> kToken;
    const void* pValue0;
    const void* pValue1;
};

// What a request reports back (only the text read here).
struct HttpResponseInfo {
    unsigned char acReserved[0x18];
    unsigned char acText[1];   // 0x18
};

}  // namespace bnet

// The listener told about the session refresh.
class SessionListener {
public:
    void bnet_UserProcessor_SetUserSessionToken_bnet_Session_Token(const bnet::SessionAuthResult& arResult);   // takes the refreshed session
};

// The user processor (only the members used here).
class UserProcessor {
public:
    std::shared_ptr<SessionListener> bnet_UserProcessor_GetUser();   // the session listener

    unsigned char acReserved[0x1a8];
    unsigned char acObservers[8];           // 0x1a8: who is told about errors
    unsigned int uiFlags;                   // 0x1b0: bit 0 while a refresh runs
};

// The session (only the member used here).
struct Session {
    void UpdateRefreshTime() { kLastRefresh = std::chrono::system_clock::now(); }

    unsigned char acReserved[0x1628];
    std::chrono::system_clock::time_point kLastRefresh;   // 0x1628
};

// The session processor (only the member used here).
struct SessionProcessor {
    __int64 iDue;   // when the next refresh is due
};

// The library's global state (only the member read here).
struct Core {
    unsigned char acReserved[0x1a5cc];
    std::atomic<int> kShuttingDown;   // 0x1a5cc
};

extern Core* bnet_g_bnet;

void bnet_OnInternalError_operator_call(void* apObservers, const bnet::BNetErrorInfo& arError);   // tells the observers about an error

// What the refresh callback captures.
struct RefreshClosure {
    SessionProcessor* pProcessor;
    UserProcessor* pUser;
    Session* pSession;
};

// src: reasoned name 0x14264a3a0: the session refresh's completion, called with the result, the error and the reply.
void bnet_CallbackWrapper_Call_helper_3(const RefreshClosure* apThis, void* apOperation, const bnet::SessionAuthResult& arResult,
    unsigned __int64 auiError, const bnet::HttpResponseInfo& arInfo)
{
    if (bnet_g_bnet->kShuttingDown.fetch_or(0) == 0) {
        if (auiError) {
            const void* pMessage = arInfo.acText;
            bnet::BNetErrorInfo kError(auiError);
            kError.kMessage.bnet_impl_detail_FixedString_Append_char_256_0(pMessage);
            bnet_OnInternalError_operator_call(apThis->pUser->acObservers, kError);
            std::shared_ptr<SessionListener> spListener = apThis->pUser->bnet_UserProcessor_GetUser();
            if (spListener)
                spListener->bnet_UserProcessor_SetUserSessionToken_bnet_Session_Token(bnet::SessionAuthResult());
        } else {
            std::shared_ptr<SessionListener> spListener = apThis->pUser->bnet_UserProcessor_GetUser();
            if (spListener)
                spListener->bnet_UserProcessor_SetUserSessionToken_bnet_Session_Token(arResult);
        }
        apThis->pProcessor->iDue = 0;
        apThis->pSession->UpdateRefreshTime();
    }
    apThis->pUser->uiFlags &= ~1u;
}
}   // namespace ns_bnet_CallbackWrapper_Call_helper_3

// @f4 0x14264a550
namespace ns_bnet_impl_StringUtil_CodePointLength_caller {
struct Report
{
    uint64_t flags;
    uint64_t text;
    uint64_t unk10;
    uint8_t unk18;
};

struct Reporter
{
    uint8_t unk00;
};

struct Manager
{
    uint8_t pad00[0x1a8];
    Reporter reporter;
};

struct Flags
{
    uint64_t value;
    uint8_t expired;
};

struct Context
{
    Flags* flags;
    Manager* manager;
};

extern "C" const char str_Session_was_expired_before_it_could_refr[];

extern "C" uint64_t bnet_impl_StringUtil_CodePointLength_char(const char* text);
extern "C" void bnet_OnInternalError_operator_call(Reporter* reporter, Report* report);
extern "C" void bnet_impl_detail_FixedString_Append_char_256_0_uint64(void* fixedString, const char* text, uint64_t value);

// src: PC_PDB_2019 0x14264a550
void bnet_impl_StringUtil_CodePointLength_caller(Context* context, int64_t threshold, int64_t value)
{
    char storage[0x120];

    if (value < threshold)
    {
        Report* report = (Report*)storage;
        report->flags = 0x2000000000004ULL;
        report->unk10 = 0;
        report->unk18 = 0;

        uint64_t result = bnet_impl_StringUtil_CodePointLength_char(str_Session_was_expired_before_it_could_refr);
        bnet_impl_detail_FixedString_Append_char_256_0_uint64((uint8_t*)report + 8, str_Session_was_expired_before_it_could_refr, result);
        bnet_OnInternalError_operator_call((Reporter*)((uint8_t*)context->manager + 0x1a8), report);
        context->flags->expired = 1;
    }
    else
    {
        context->flags->value = (uint64_t)value;
    }
}
}   // namespace ns_bnet_impl_StringUtil_CodePointLength_caller

// @f4 0x142663640
namespace ns_std_Insertion_sort1_ExternalIdAccountInfo {
// bnet heap free hook (StdAllocator::deallocate)
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* ptr);

namespace bnet
{
	template <class T>
	class StdAllocator : public std::allocator<T>
	{
	public:
		template <class U> struct rebind { typedef StdAllocator<U> other; };
		StdAllocator() {}
		template <class U> StdAllocator(const StdAllocator<U>&) {}
		void deallocate(T* ptr, size_t) { bnet_impl_detail_ToValue_ctor_helper(ptr); }
	};
}

// bnet::DynFixedString<40>: heap vector, length, inline buffer (0x48 bytes); Append is bnet_impl_detail_FixedString_Append_40_uint64.
class LocalDynFixedString
{
public:
	LocalDynFixedString(const LocalDynFixedString& rhs) : m_length(0)
	{
		m_buffer[0] = 0;
		m_heap.clear();
		bnet_impl_detail_FixedString_Append_40_uint64(rhs.c_str(), rhs.size());
	}

	LocalDynFixedString& operator=(const LocalDynFixedString& rhs)
	{
		m_length = 0;
		m_buffer[0] = 0;
		m_heap.clear();
		bnet_impl_detail_FixedString_Append_40_uint64(rhs.c_str(), rhs.size());
		return *this;
	}

	void bnet_impl_detail_FixedString_Append_40_uint64(const char* text, size_t length);   // Append

	const char* c_str() const { return m_heap.capacity() ? m_heap.data() : m_buffer; }
	size_t size() const { return m_length; }

private:
	std::vector<char, bnet::StdAllocator<char> > m_heap;   // 00
	size_t m_length;                                        // 18
	char m_buffer[40];                                      // 20
};

// bnet::DynFixedString<64> (0x60 bytes).
class DynFixedStringCopy
{
public:
	DynFixedStringCopy(const DynFixedStringCopy& rhs) : m_length(0)
	{
		m_buffer[0] = 0;
		m_heap.clear();
		Append(rhs.c_str(), rhs.size());
	}

	DynFixedStringCopy& operator=(const DynFixedStringCopy& rhs)
	{
		m_length = 0;
		m_buffer[0] = 0;
		m_heap.clear();
		Append(rhs.c_str(), rhs.size());
		return *this;
	}

	void Append(const char* text, size_t length);

	const char* c_str() const { return m_heap.capacity() ? m_heap.data() : m_buffer; }
	size_t size() const { return m_length; }

private:
	std::vector<char, bnet::StdAllocator<char> > m_heap;   // 00
	size_t m_length;                                        // 18
	char m_buffer[64];                                      // 20
};

int bnet_impl_StringUtil_Compare_char(const char* lhs, const char* rhs);   // string compare

// Element of the heap (0xa8 bytes): two strings, ordered by the second.
struct LocalStringPair
{
	bool operator<(const LocalStringPair& rhs) const
	{
		return bnet_impl_StringUtil_Compare_char(second.c_str(), rhs.second.c_str()) < 0;
	}

	LocalDynFixedString first;     // 00
	DynFixedStringCopy second;    // 48
};

// std::_Move_backward<StringPair*, StringPair*>(_First, _Last, _Dest, _Nonscalar_ptr_iterator_tag)
LocalStringPair* std_Move_backward_bnet_ExternalIdAccountInfo_bnet_ExternalIdAccountInfo(LocalStringPair* _First, LocalStringPair* _Last, LocalStringPair* _Dest, std::_Nonscalar_ptr_iterator_tag);

// std::_Insertion_sort1<StringPair*, StringPair>: insertion sort [_First, _Last), using operator<
void std_Insertion_sort1_ExternalIdAccountInfo(LocalStringPair* _First, LocalStringPair* _Last)
{
	if (_First != _Last)
		for (LocalStringPair* _Next = _First; ++_Next != _Last; )
		{	// order next element
			LocalStringPair* _Next1 = _Next;
			LocalStringPair _Val = std::move(*_Next);

			if (_Val < *_First)
			{	// found new earliest element, move to front
				++_Next1;
				std_Move_backward_bnet_ExternalIdAccountInfo_bnet_ExternalIdAccountInfo(_First, _Next, _Next1, std::_Ptr_cat(_First, _Next1));
				*_First = std::move(_Val);
			}
			else
			{	// look for insertion point after first
				for (LocalStringPair* _First1 = _Next1;
					_Val < *--_First1;
					_Next1 = _First1)
					*_Next1 = std::move(*_First1);	// move hole down
				*_Next1 = std::move(_Val);	// insert element in hole
			}
		}
}
}   // namespace ns_std_Insertion_sort1_ExternalIdAccountInfo

// @f4 0x142663960
namespace ns_std_Make_heap_ExternalIdAccountInfo {
// bnet heap free hook (StdAllocator::deallocate)
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* ptr);

namespace bnet
{
	template <class T>
	class StdAllocator : public std::allocator<T>
	{
	public:
		template <class U> struct rebind { typedef StdAllocator<U> other; };
		StdAllocator() {}
		template <class U> StdAllocator(const StdAllocator<U>&) {}
		void deallocate(T* ptr, size_t) { bnet_impl_detail_ToValue_ctor_helper(ptr); }
	};
}

// bnet::DynFixedString<40>: heap vector, length, inline buffer (0x48 bytes); Append is bnet_impl_detail_FixedString_Append_40_uint64.
class LocalDynFixedString
{
public:
	LocalDynFixedString(const LocalDynFixedString& rhs) : m_length(0)
	{
		m_buffer[0] = 0;
		m_heap.clear();
		bnet_impl_detail_FixedString_Append_40_uint64(rhs.c_str(), rhs.size());
	}

	void bnet_impl_detail_FixedString_Append_40_uint64(const char* text, size_t length);   // Append

	const char* c_str() const { return m_heap.capacity() ? m_heap.data() : m_buffer; }
	size_t size() const { return m_length; }

private:
	std::vector<char, bnet::StdAllocator<char> > m_heap;   // 00
	size_t m_length;                                        // 18
	char m_buffer[40];                                      // 20
};

// bnet::DynFixedString<64> (0x60 bytes).
class DynFixedStringCopy
{
public:
	DynFixedStringCopy(const DynFixedStringCopy& rhs) : m_length(0)
	{
		m_buffer[0] = 0;
		m_heap.clear();
		Append(rhs.c_str(), rhs.size());
	}

	void Append(const char* text, size_t length);

	const char* c_str() const { return m_heap.capacity() ? m_heap.data() : m_buffer; }
	size_t size() const { return m_length; }

private:
	std::vector<char, bnet::StdAllocator<char> > m_heap;   // 00
	size_t m_length;                                        // 18
	char m_buffer[64];                                      // 20
};

// Element of the heap (0xa8 bytes): two strings.
struct LocalStringPair
{
	LocalDynFixedString first;     // 00
	DynFixedStringCopy second;    // 48
};

// std::_Adjust_heap<StringPair*, ptrdiff_t, StringPair>
void std_Adjust_heap_ExternalIdAccountInfo(LocalStringPair* _First, ptrdiff_t _Hole, ptrdiff_t _Bottom, LocalStringPair&& _Val);

// std::_Make_heap<StringPair*, ptrdiff_t, StringPair>: make [_First, _Last) into a heap, using operator<
void std_Make_heap_ExternalIdAccountInfo(LocalStringPair* _First, LocalStringPair* _Last)
{
	ptrdiff_t _Bottom = _Last - _First;
	for (ptrdiff_t _Hole = _Bottom / 2; 0 < _Hole; )
	{
		--_Hole;
		LocalStringPair _Val = std::move(*(_First + _Hole));
		std_Adjust_heap_ExternalIdAccountInfo(_First, _Hole, _Bottom, std::move(_Val));
	}
}
}   // namespace ns_std_Make_heap_ExternalIdAccountInfo

// @f4 0x142663f10
namespace ns_std_Pop_heap_0_bnet_ExternalIdAccountInfo_bnet_ExternalIdAccountInfo {
// bnet heap free hook (StdAllocator::deallocate)
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* ptr);

namespace bnet
{
	template <class T>
	class StdAllocator : public std::allocator<T>
	{
	public:
		template <class U> struct rebind { typedef StdAllocator<U> other; };
		StdAllocator() {}
		template <class U> StdAllocator(const StdAllocator<U>&) {}
		void deallocate(T* ptr, size_t) { bnet_impl_detail_ToValue_ctor_helper(ptr); }
	};
}

// bnet::DynFixedString<40>: heap vector, length, inline buffer (0x48 bytes); Append is bnet_impl_detail_FixedString_Append_40_uint64.
class LocalDynFixedString
{
public:
	LocalDynFixedString(const LocalDynFixedString& rhs) : m_length(0)
	{
		m_buffer[0] = 0;
		m_heap.clear();
		bnet_impl_detail_FixedString_Append_40_uint64(rhs.c_str(), rhs.size());
	}

	LocalDynFixedString& operator=(const LocalDynFixedString& rhs)
	{
		m_length = 0;
		m_buffer[0] = 0;
		m_heap.clear();
		bnet_impl_detail_FixedString_Append_40_uint64(rhs.c_str(), rhs.size());
		return *this;
	}

	void bnet_impl_detail_FixedString_Append_40_uint64(const char* text, size_t length);   // Append

	const char* c_str() const { return m_heap.capacity() ? m_heap.data() : m_buffer; }
	size_t size() const { return m_length; }

private:
	std::vector<char, bnet::StdAllocator<char> > m_heap;   // 00
	size_t m_length;                                        // 18
	char m_buffer[40];                                      // 20
};

// bnet::DynFixedString<64> (0x60 bytes).
class DynFixedStringCopy
{
public:
	DynFixedStringCopy(const DynFixedStringCopy& rhs) : m_length(0)
	{
		m_buffer[0] = 0;
		m_heap.clear();
		Append(rhs.c_str(), rhs.size());
	}

	DynFixedStringCopy& operator=(const DynFixedStringCopy& rhs)
	{
		m_length = 0;
		m_buffer[0] = 0;
		m_heap.clear();
		Append(rhs.c_str(), rhs.size());
		return *this;
	}

	void Append(const char* text, size_t length);

	const char* c_str() const { return m_heap.capacity() ? m_heap.data() : m_buffer; }
	size_t size() const { return m_length; }

private:
	std::vector<char, bnet::StdAllocator<char> > m_heap;   // 00
	size_t m_length;                                        // 18
	char m_buffer[64];                                      // 20
};

int bnet_impl_StringUtil_Compare_char(const char* lhs, const char* rhs);   // string compare

// Element of the heap (0xa8 bytes): two strings, ordered by the second.
struct LocalStringPair
{
	bool operator<(const LocalStringPair& rhs) const
	{
		return bnet_impl_StringUtil_Compare_char(second.c_str(), rhs.second.c_str()) < 0;
	}

	LocalStringPair& bnet_ExternalIdAccountInfo_operator_assign(const LocalStringPair& rhs);   // operator= (out of line)

	LocalDynFixedString first;     // 00
	DynFixedStringCopy second;    // 48
};

// std::_Adjust_heap<StringPair*, ptrdiff_t, StringPair>
void std_Adjust_heap_ExternalIdAccountInfo(LocalStringPair* _First, ptrdiff_t _Hole, ptrdiff_t _Bottom, LocalStringPair&& _Val);

// std::_Pop_heap_0<StringPair*, StringPair>: pop *_First to *(_Last - 1) and reheap, using operator<
void std_Pop_heap_0_bnet_ExternalIdAccountInfo_bnet_ExternalIdAccountInfo(LocalStringPair* _First, LocalStringPair* _Last)
{
	LocalStringPair _Val = std::move(*(_Last - 1));
	// _Pop_heap(_First, _Last - 1, _Last - 1, _STD move(_Val), _Dist_type(_First)), inlined
	LocalStringPair* _Dest = _Last - 1;
	_Dest->bnet_ExternalIdAccountInfo_operator_assign(std::move(*_First));
	std_Adjust_heap_ExternalIdAccountInfo(_First, ptrdiff_t(0), ptrdiff_t((_Last - 1) - _First), std::move(_Val));
}
}   // namespace ns_std_Pop_heap_0_bnet_ExternalIdAccountInfo_bnet_ExternalIdAccountInfo

// @f4 0x142664bc0
namespace ns_std_swap_bnet_ExternalIdAccountInfo {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);   // bnet allocation hook (called by vector _Reallocate)
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);     // bnet free hook

namespace bnet { namespace _impl {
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
    template <class U> struct rebind { typedef StdAllocator<U> other; };

    StdAllocator() {}

    pointer allocate(size_type uiCount) { return (pointer)bnet_impl_Memory_s_allocator(uiCount * sizeof(T)); }
    void deallocate(pointer p, size_type) { bnet_impl_detail_ToValue_ctor_helper(p); }
};
}}

typedef std::vector<char, bnet::_impl::StdAllocator<char> > FixedStringBuffer;

struct FixedString40;
void bnet_impl_detail_FixedString_Append_40_uint64(FixedString40* pString, const char* pText, uint64_t uiLength);   // FixedString40 append

// bnet fixed string with 40 inline characters; its append routine has no symbol.
struct FixedString40
{
    FixedStringBuffer kBuffer;   // heap storage once the text outgrows aStorage
    uint64_t uiSize;
    char aStorage[40];           // real inline text buffer (append caps at 39 characters)

    FixedString40(const FixedString40& kOther) { *this = kOther; }
    FixedString40& operator=(const FixedString40& kOther)
    {
        uiSize = 0;
        aStorage[0] = 0;
        kBuffer.clear();
        bnet_impl_detail_FixedString_Append_40_uint64(this, kOther.c_str(), kOther.uiSize);
        return *this;
    }
    const char* c_str() const { return kBuffer.capacity() != 0 ? kBuffer.data() : aStorage; }
};


// bnet fixed string with 64 inline characters (name from the symbol map).
struct DynFixedString
{
    FixedStringBuffer kBuffer;   // heap storage once the text outgrows aStorage
    uint64_t uiSize;
    char aStorage[64];           // real inline text buffer (append caps at 63 characters)

    DynFixedString(const DynFixedString& kOther) { *this = kOther; }
    DynFixedString& operator=(const DynFixedString& kOther)
    {
        uiSize = 0;
        aStorage[0] = 0;
        kBuffer.clear();
        Append(kOther.c_str(), kOther.uiSize);
        return *this;
    }
    const char* c_str() const { return kBuffer.capacity() != 0 ? kBuffer.data() : aStorage; }
    void Append(const char* pText, uint64_t uiLength);
};

// Two bnet strings copied as one record (field meaning unknown).
struct StringPair
{
    FixedString40 kFirst;
    DynFixedString kSecond;
};

void bnet_ExternalIdAccountInfo_operator_assign(StringPair* pThis, const StringPair& kOther);   // StringPair assignment

// src: reasoned (swaps two string records through a temporary copy)
void std_swap_bnet_ExternalIdAccountInfo(StringPair& kLeft, StringPair& kRight)
{
    StringPair kTemp(kLeft);
    bnet_ExternalIdAccountInfo_operator_assign(&kLeft, kRight);
    kRight.kFirst = kTemp.kFirst;
    kRight.kSecond = kTemp.kSecond;
}
}   // namespace ns_std_swap_bnet_ExternalIdAccountInfo
