// Functions of bsplatform/BSEntitlement in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <vector>
#include <memory>
#include <utility>
#include <stdint.h>
#include <new>
#include <string.h>
#include <stddef.h>
#include <algorithm>
#include <cstring>
#include <xutility>
#include <cstdint>
#include <stdexcept>

// @f4 0x142663610
namespace ns_std_Alloc_construct_Fn_ExternalIdAccountInfo {
// The element type; its constructor from another element is bnet_ExternalIdAccountInfo_ctor.
struct Element;

Element* bnet_ExternalIdAccountInfo_ctor(Element* a_this, Element& a_source);

struct Element
{
    void* m_unk00;

    Element(Element&& a_source) { bnet_ExternalIdAccountInfo_ctor(this, a_source); }
};

// The element's allocator (stateless, without a construct member of its own).
struct ElementAllocator
{
};

// std::_Alloc_construct's default path for an allocator without construct: a placement new of the element at
// a_where from a_value (nothing when a_where is null). The tag and the allocator are not used.
void std_Alloc_construct_Fn_ExternalIdAccountInfo(std::_Wrap_int, ElementAllocator&, Element* a_where, Element&& a_value)
{
    ::new (a_where) Element(std::forward<Element>(a_value));
}
}   // namespace ns_std_Alloc_construct_Fn_ExternalIdAccountInfo

// @f4 0x142663b10
namespace ns_std_Med3_bnet_ExternalIdAccountInfo {
uint64_t bnet_impl_StringUtil_Compare_char(uint64_t, uint64_t);
void std_swap_bnet_ExternalIdAccountInfo(uint64_t, uint64_t);

void std_Med3_bnet_ExternalIdAccountInfo(int64_t argument1,int64_t argument2,int64_t argument3)

{
  int value1;
  int64_t value2;
  int64_t value3;

  value3 = *(int64_t *)(argument1 + 0x48);
  if (*(int64_t *)(argument1 + 0x58) == value3) {
    value3 = argument1 + 0x68;
  }
  value2 = *(int64_t *)(argument2 + 0x48);
  if (*(int64_t *)(argument2 + 0x58) == value2) {
    value2 = argument2 + 0x68;
  }
  value1 = (int)(bnet_impl_StringUtil_Compare_char((uint64_t)(value2),(uint64_t)(value3)));
  if (value1 < 0) {
    std_swap_bnet_ExternalIdAccountInfo((uint64_t)(argument2),(uint64_t)(argument1));
  }
  value3 = *(int64_t *)(argument2 + 0x48);
  if (*(int64_t *)(argument2 + 0x58) == value3) {
    value3 = argument2 + 0x68;
  }
  value2 = *(int64_t *)(argument3 + 0x48);
  if (*(int64_t *)(argument3 + 0x58) == value2) {
    value2 = argument3 + 0x68;
  }
  value1 = (int)(bnet_impl_StringUtil_Compare_char((uint64_t)(value2),(uint64_t)(value3)));
  if (value1 < 0) {
    std_swap_bnet_ExternalIdAccountInfo((uint64_t)(argument3),(uint64_t)(argument2));
    value3 = *(int64_t *)(argument1 + 0x48);
    if (*(int64_t *)(argument1 + 0x58) == value3) {
      value3 = argument1 + 0x68;
    }
    value2 = *(int64_t *)(argument2 + 0x48);
    if (*(int64_t *)(argument2 + 0x58) == value2) {
      value2 = argument2 + 0x68;
    }
    value1 = (int)(bnet_impl_StringUtil_Compare_char((uint64_t)(value2),(uint64_t)(value3)));
    if (value1 < 0) {
      std_swap_bnet_ExternalIdAccountInfo((uint64_t)(argument2),(uint64_t)(argument1));
    }
  }
  return;
}
}   // namespace ns_std_Med3_bnet_ExternalIdAccountInfo

// @f4 0x142663bd0
namespace ns_std_Median_bnet_ExternalIdAccountInfo {
void std_Med3_bnet_ExternalIdAccountInfo(void* first, void* last, void* result);

void std_Median_bnet_ExternalIdAccountInfo(void* first, void* middle, void* last)
{
    ptrdiff_t count = (static_cast<char*>(last) - static_cast<char*>(first)) / 0xa8;

    if (count > 0x28)
    {
        ptrdiff_t step = (count + 1) / 8;
        char* p1 = static_cast<char*>(first) + step * 0xa8;
        char* p2 = static_cast<char*>(first) + step * 0x150;

        std_Med3_bnet_ExternalIdAccountInfo(first, p1, p2);
        std_Med3_bnet_ExternalIdAccountInfo(static_cast<char*>(middle) - step * 0xa8, middle, static_cast<char*>(middle) + step * 0xa8);
        std_Med3_bnet_ExternalIdAccountInfo(static_cast<char*>(last) - step * 0x150, static_cast<char*>(last) - step * 0xa8, last);
        return std_Med3_bnet_ExternalIdAccountInfo(p1, middle, static_cast<char*>(last) - step * 0xa8);
    }

    return std_Med3_bnet_ExternalIdAccountInfo(first, middle, last);
}
}   // namespace ns_std_Median_bnet_ExternalIdAccountInfo

// @f4 0x142663ce0
namespace ns_std_Move_bnet_ExternalIdAccountInfo_bnet_ExternalIdAccountInfo {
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

// std::_Copy_impl<StringPair*, StringPair*>(_First, _Last, _Dest, _Nonscalar_ptr_iterator_tag)
LocalStringPair* std_Move_bnet_ExternalIdAccountInfo_bnet_ExternalIdAccountInfo(LocalStringPair* _First, LocalStringPair* _Last, LocalStringPair* _Dest)
{
	for (; _First != _Last; ++_Dest, ++_First)
		*_Dest = *_First;
	return (_Dest);
}
}   // namespace ns_std_Move_bnet_ExternalIdAccountInfo_bnet_ExternalIdAccountInfo

// @f4 0x142663dc0
namespace ns_std_Move_backward_bnet_ExternalIdAccountInfo_bnet_ExternalIdAccountInfo {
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
LocalStringPair* std_Move_backward_bnet_ExternalIdAccountInfo_bnet_ExternalIdAccountInfo(LocalStringPair* _First, LocalStringPair* _Last, LocalStringPair* _Dest)
{	// move [_First, _Last) backwards to [..., _Dest), arbitrary iterators
	while (_First != _Last)
		*--_Dest = std::move(*--_Last);
	return (_Dest);
}
}   // namespace ns_std_Move_backward_bnet_ExternalIdAccountInfo_bnet_ExternalIdAccountInfo

// @f4 0x142663eb0
struct ElemA8 {
    uint8_t data[0xa8];
};

extern void bnet_ExternalIdAccountInfo_operator_assign(void* a3, ElemA8* a1);
extern void std_Adjust_heap_ExternalIdAccountInfo(ElemA8* a1, uint64_t zero, int64_t idx, void* a4);

void insert_a8(ElemA8* a1, ElemA8* a2, void* a3, void* a4) {
    bnet_ExternalIdAccountInfo_operator_assign(a3, a1);
    std_Adjust_heap_ExternalIdAccountInfo(a1, 0, a2 - a1, a4);
}

// @f4 0x142664080
namespace ns_std_Push_heap_ExternalIdAccountInfo {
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

// std::_Push_heap<StringPair*, ptrdiff_t, StringPair>: percolate _Hole to _Top or where _Val belongs, using operator<
void std_Push_heap_ExternalIdAccountInfo(LocalStringPair* _First, ptrdiff_t _Hole, ptrdiff_t _Top, LocalStringPair&& _Val)
{
	for (ptrdiff_t _Idx = (_Hole - 1) / 2;
		_Top < _Hole && *(_First + _Idx) < _Val;
		_Idx = (_Hole - 1) / 2)
	{	// move _Hole up to parent
		*(_First + _Hole) = std::move(*(_First + _Idx));
		_Hole = _Idx;
	}

	*(_First + _Hole) = std::move(_Val);
}
}   // namespace ns_std_Push_heap_ExternalIdAccountInfo

// @f4 0x142664200
namespace ns_std_Sort_bnet_ExternalIdAccountInfo_int64 {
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

struct FixedString40
{
    std::vector<char, _impl::StdAllocator<char> > m_dynamicBuffer;
    unsigned __int64 m_length;
    char m_buffer[40];
};

struct FixedString64
{
    std::vector<char, _impl::StdAllocator<char> > m_dynamicBuffer;
    unsigned __int64 m_length;
    char m_buffer[64];
};

struct ExternalIdAccountInfo
{
    FixedString40 m_accountId;
    FixedString64 m_externalId;
};
}

typedef bnet::ExternalIdAccountInfo AccountInfoT;

std::pair<AccountInfoT*, AccountInfoT*> std_Unguarded_partition_bnet_ExternalIdAccountInfo(AccountInfoT* apFirst, AccountInfoT* apLast);
void std_Make_heap_ExternalIdAccountInfo(AccountInfoT* apFirst, AccountInfoT* apLast, __int64* apDiff, AccountInfoT* apValue);
void std_Sort_heap_bnet_ExternalIdAccountInfo(AccountInfoT* apFirst, AccountInfoT* apLast);
void std_Insertion_sort1_ExternalIdAccountInfo(AccountInfoT* apFirst, AccountInfoT* apLast, AccountInfoT* apValue);

void std_Sort_bnet_ExternalIdAccountInfo_int64(AccountInfoT* apFirst, AccountInfoT* apLast, __int64 aiIdeal)
{
    __int64 iCount;
    for (; 32 < (iCount = apLast - apFirst) && 0 < aiIdeal;) {
        std::pair<AccountInfoT*, AccountInfoT*> kMid = std_Unguarded_partition_bnet_ExternalIdAccountInfo(apFirst, apLast);
        aiIdeal /= 2;
        aiIdeal += aiIdeal / 2;
        if (kMid.first - apFirst < apLast - kMid.second) {
            std_Sort_bnet_ExternalIdAccountInfo_int64(apFirst, kMid.first, aiIdeal);
            apFirst = kMid.second;
        } else {
            std_Sort_bnet_ExternalIdAccountInfo_int64(kMid.second, apLast, aiIdeal);
            apLast = kMid.first;
        }
    }
    if (32 < iCount) {
        if (1 < apLast - apFirst)
            std_Make_heap_ExternalIdAccountInfo(apFirst, apLast, 0, 0);
        std_Sort_heap_bnet_ExternalIdAccountInfo(apFirst, apLast);
    } else if (1 < iCount) {
        std_Insertion_sort1_ExternalIdAccountInfo(apFirst, apLast, 0);
    }
}
}   // namespace ns_std_Sort_bnet_ExternalIdAccountInfo_int64

// @f4 0x1426643a0
namespace ns_std_Sort_heap_bnet_ExternalIdAccountInfo {
extern "C" void std_Pop_heap_0_bnet_ExternalIdAccountInfo_bnet_ExternalIdAccountInfo(void* a, void* b, uint32_t c);

extern "C" void std_Sort_heap_bnet_ExternalIdAccountInfo(uint8_t* self, uint8_t* end)
{
    uint8_t* rbx = end;
    uint8_t* rsi = self;
    int64_t count = (int64_t)((end - self) / 0xa8);
    if (count > 1) {
        int64_t rdi = -static_cast<int64_t>(reinterpret_cast<uintptr_t>(self));
        do {
            std_Pop_heap_0_bnet_ExternalIdAccountInfo_bnet_ExternalIdAccountInfo(rsi, rbx, 0);
            rbx -= 0xa8;
            int64_t c2 = (static_cast<int64_t>(reinterpret_cast<uintptr_t>(rbx)) + rdi) / 0xa8;
            if (c2 <= 1) {
                break;
            }
        } while (true);
    }
}
}   // namespace ns_std_Sort_heap_bnet_ExternalIdAccountInfo

// @f4 0x142664440
namespace ns_std_vector_Umove_ExternalIdAccountInfo {
struct Tag
{
};
void std_Uninit_move_ExternalIdAccountInfo(void* apA, void* apB, void* apC, Tag* apD, void* apE, Tag aTag);

void std_vector_Umove_ExternalIdAccountInfo(void* apThis, void* apA, void* apB, void* apC)
{
	Tag kTag;
	std_Uninit_move_ExternalIdAccountInfo(apA, apB, apC, &kTag, 0, kTag);
}
}   // namespace ns_std_vector_Umove_ExternalIdAccountInfo

// @f4 0x1426647d0
namespace ns_std_Uninit_def_fill_n_ExternalIdAccountInfo {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(char*);

namespace bnet
{
    // Local names for the string storage and its fields are inferred.
    struct CharVector
    {
        char* pBegin;
        char* pEnd;
        char* pCapacityEnd;

        CharVector() : pBegin(0), pEnd(0), pCapacityEnd(0) {}
        ~CharVector()
        {
            if (pBegin)
            {
                bnet_impl_detail_ToValue_ctor_helper(pBegin);
                pBegin = 0;
                pEnd = 0;
                pCapacityEnd = 0;
            }
        }
    };

    template <size_t Capacity>
    struct DynFixedString
    {
        CharVector storage;
        size_t uiLength;
        char acInline[Capacity];  // Inline string storage including the terminator.

        DynFixedString() : uiLength(0)
        {
            acInline[0] = '\0';
            storage.pEnd = storage.pBegin;
        }
    };

    // Name from RTTI (FixedVector<bnet::ExternalIdAccountInfo>); its vector code steps 0xa8 bytes per element.
    struct ExternalIdAccountInfo
    {
        DynFixedString<40> first;
        DynFixedString<64> second;
    };
}

void std_Wrap_alloc_destroy_ExternalIdAccountInfo(void* pAllocator, bnet::ExternalIdAccountInfo* pElement);

// src: reasoned name 0x1426647d0
void ConstructExternalIdAccountInfos(bnet::ExternalIdAccountInfo* pElement, size_t count,
                                     void* pAllocator)
{
    bnet::ExternalIdAccountInfo* pFirst = pElement;
    try
    {
        for (; count; --count, ++pElement)
            new (pElement) bnet::ExternalIdAccountInfo;
    }
    catch (...)
    {
        for (; pFirst != pElement; ++pFirst)
            std_Wrap_alloc_destroy_ExternalIdAccountInfo(pAllocator, pFirst);
        throw;
    }
}
}   // namespace ns_std_Uninit_def_fill_n_ExternalIdAccountInfo

// @f4 0x142664860
namespace ns_std_Uninit_move_ExternalIdAccountInfo {
// src: PDB 1.10.155
namespace bnet {
    class ExternalIdAccountInfo {
        // src: reasoned from the account record stride and pointer alignment
        std::aligned_storage<0xa8, 8>::type storage;

    public:
        ExternalIdAccountInfo(const ExternalIdAccountInfo& other);
        ~ExternalIdAccountInfo();
    };

    namespace _impl {
        template <class T>
        class StdAllocator : public std::allocator<T> {
        public:
            template <class U>
            struct rebind {
                typedef StdAllocator<U> other;
            };

            void destroy(T* element) { std_Wrap_alloc_destroy_ExternalIdAccountInfo(this, element); }
        };
    }
}

using bnet::ExternalIdAccountInfo;
typedef bnet::_impl::StdAllocator<ExternalIdAccountInfo> AccountAllocator;

void bnet_ExternalIdAccountInfo_ctor(ExternalIdAccountInfo* dst, const ExternalIdAccountInfo* src);
void std_Wrap_alloc_destroy_ExternalIdAccountInfo(AccountAllocator* allocator, ExternalIdAccountInfo* element);

inline bnet::ExternalIdAccountInfo::ExternalIdAccountInfo(const ExternalIdAccountInfo& other)
{
    bnet_ExternalIdAccountInfo_ctor(this, &other);
}

// src: PDB 1.10.155
template ExternalIdAccountInfo* std::_Uninit_move<ExternalIdAccountInfo*, ExternalIdAccountInfo*,
    AccountAllocator, ExternalIdAccountInfo>(ExternalIdAccountInfo*, ExternalIdAccountInfo*,
    ExternalIdAccountInfo*, std::_Wrap_alloc<AccountAllocator>&, ExternalIdAccountInfo*,
    std::_Nonscalar_ptr_iterator_tag);
}   // namespace ns_std_Uninit_move_ExternalIdAccountInfo

// @f4 0x1426648d0
namespace ns_std_Uninitialized_default_fill_n_ExternalIdAccountInfo {
struct Tag
{
};
void std_Uninit_def_fill_n_ExternalIdAccountInfo(void* apA, void* apB, void* apC, void* apD, Tag aTag);

void std_Uninitialized_default_fill_n_ExternalIdAccountInfo(void* apA, void* apB, void* apC)
{
	Tag kTag;
	std_Uninit_def_fill_n_ExternalIdAccountInfo(apA, apB, apC, 0, kTag);
}
}   // namespace ns_std_Uninitialized_default_fill_n_ExternalIdAccountInfo

// @f4 0x1426648f0
namespace ns_std_Uninitialized_move_ExternalIdAccountInfo {
// std_Uninitialized_move_ExternalIdAccountInfo: passes its four arguments on to std_Uninit_move_ExternalIdAccountInfo with a null fifth argument and an empty tag object
// (passed by value, which is why the call is not a tail jump).
// src: reasoned (name unknown)

struct Tag {
};

void std_Uninit_move_ExternalIdAccountInfo(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, void* a_extra, Tag a_tag);

void std_Uninitialized_move_ExternalIdAccountInfo(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4)
{
    Tag tag;
    std_Uninit_move_ExternalIdAccountInfo(a_arg1, a_arg2, a_arg3, a_arg4, 0, tag);
}
}   // namespace ns_std_Uninitialized_move_ExternalIdAccountInfo

// @f4 0x142664980
namespace ns_std_Wrap_alloc_construct_ExternalIdAccountInfo {
// src: PC_PDB_2019 0x142664980 (a std allocator construct<T> instantiation that copy-constructs in place; the PDB gives each one's exact name)
void bnet_ExternalIdAccountInfo_ctor(void *destination, const void *source);

struct Element {
    char storage[1];
    Element(const Element &other) { bnet_ExternalIdAccountInfo_ctor(this, &other); }
};

void std_Wrap_alloc_construct_ExternalIdAccountInfo(void *allocator, Element *where, const Element &value)
{
    (void)allocator;
    ::new (where) Element(value);
}
}   // namespace ns_std_Wrap_alloc_construct_ExternalIdAccountInfo

// @f4 0x1426649b0
// std_allocator_traits_construct_ExternalIdAccountInfo: constructs one value in storage the caller provides, the way
// an allocator's construct does: if the destination is non-null, placement-new
// a copy of the value there. The copy constructor is out of line at
// 0x142665030.
struct _bnet_ExternalIdAccountInfo_ctor
{
    unsigned char mBytes[0x90];

    _bnet_ExternalIdAccountInfo_ctor(const _bnet_ExternalIdAccountInfo_ctor &arOther);
};

void std_allocator_traits_construct_ExternalIdAccountInfo(void *apAlloc, _bnet_ExternalIdAccountInfo_ctor *apPtr, const _bnet_ExternalIdAccountInfo_ctor &arValue)
{
    new (apPtr) _bnet_ExternalIdAccountInfo_ctor(arValue);
}

// @f4 0x1426649e0
namespace ns_std_Wrap_alloc_destroy_ExternalIdAccountInfo {
typedef void (*DataReleaser)(void* data);

extern DataReleaser bnet_impl_detail_ToValue_ctor_helper;

struct ArrayBuffer
{
    void* data;
    uint64_t size;
    uint64_t capacity;
};

static inline void ReleaseBuffer(ArrayBuffer* buffer)
{
    if (buffer->data != NULL)
    {
        bnet_impl_detail_ToValue_ctor_helper(buffer->data);
        buffer->data = NULL;
        buffer->size = 0;
        buffer->capacity = 0;
    }
}

struct Object
{
    ArrayBuffer firstBuffer;
    uint8_t unknown018[0x30];
    ArrayBuffer secondBuffer;
};

void std_Wrap_alloc_destroy_ExternalIdAccountInfo(void* context, Object* object)
{
    if (object != NULL)
    {
        ReleaseBuffer(&object->secondBuffer);
        ReleaseBuffer(&object->firstBuffer);
    }
}
}   // namespace ns_std_Wrap_alloc_destroy_ExternalIdAccountInfo

// @f4 0x142664a40
extern "C" void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

struct std_Wrap_alloc_destroy_ExternalIdAccountInfo_Struct
{
    void* unk00;
    void* unk08;
    void* unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    void* unk48;
    void* unk50;
    void* unk58;
};

extern "C" void std_allocator_traits_destroy_ExternalIdAccountInfo(std_Wrap_alloc_destroy_ExternalIdAccountInfo_Struct* self, std_Wrap_alloc_destroy_ExternalIdAccountInfo_Struct* obj)
{
    if (obj == nullptr)
        return;

    void* p48 = obj->unk48;
    if (p48 != nullptr)
    {
        bnet_impl_detail_ToValue_ctor_helper(p48);
        obj->unk48 = nullptr;
        obj->unk50 = nullptr;
        obj->unk58 = nullptr;
    }

    void* p00 = obj->unk00;
    if (p00 != nullptr)
    {
        bnet_impl_detail_ToValue_ctor_helper(p00);
        obj->unk00 = nullptr;
        obj->unk08 = nullptr;
        obj->unk10 = nullptr;
    }
}

// @f4 0x142665580
namespace ns_std_vector_dtor_ExternalIdAccountInfo {
extern void (*bnet_impl_detail_ToValue_ctor_helper_address)(void* apMemory);
void std_vector_Destroy_ExternalIdAccountInfo(void* apThis, void* apFirst, void* apLast);

void std_vector_dtor_ExternalIdAccountInfo(void** apThis)
{
	if (apThis[0])
	{
		std_vector_Destroy_ExternalIdAccountInfo(apThis, apThis[0], apThis[1]);
		bnet_impl_detail_ToValue_ctor_helper_address(apThis[0]);
		apThis[0] = 0;
		apThis[1] = 0;
		apThis[2] = 0;
	}
}
}   // namespace ns_std_vector_dtor_ExternalIdAccountInfo

// @f4 0x1426667e0
// Does nothing (an empty override or callback).
void std_Vector_const_iterator_Compat_ExternalIdAccountInfo()
{
}

// @f4 0x1426667f0
namespace ns_std_vector_Destroy_ExternalIdAccountInfo {
struct Vec {
    void* first;
    void* last;
    void* end;
};

struct Elem {
    Vec a;
    uint8_t pad18[0x30];
    Vec b;
    uint8_t pad_tail[0x48];
};

extern "C" {
extern void (* const bnet_impl_detail_ToValue_ctor_helper)(void*);
}

static __forceinline void ClearVec(Vec* v) {
    if (v->first) {
        bnet_impl_detail_ToValue_ctor_helper(v->first);
        v->first = 0;
        v->last = 0;
        v->end = 0;
    }
}

static __forceinline void DestroyElem(Elem* e) {
    if (e) {
        ClearVec(&e->b);
        ClearVec(&e->a);
    }
}

// Destroys vector pairs across [0x48] stride 0xa8.
// src: reasoned name
void DestroyRange(void* unused, Elem* first, Elem* last) {
    for (; first != last; ++first) {
        DestroyElem(first);
    }
}
}   // namespace ns_std_vector_Destroy_ExternalIdAccountInfo

// @f4 0x142666890
namespace ns_std_vector_Grow_to_ExternalIdAccountInfo {
struct Elem168 { char data[168]; };

struct Vector168
{
    Elem168* pFirst;
    Elem168* pLast;
    Elem168* pEnd;

    size_t capacity() const { return pEnd - pFirst; }
    size_t max_size() const { return (size_t)-1 / sizeof(Elem168); }
    size_t std_vector_Grow_to_ExternalIdAccountInfo(size_t _Count) const;
};

size_t Vector168::std_vector_Grow_to_ExternalIdAccountInfo(size_t _Count) const
{
    size_t _Capacity = capacity();
    _Capacity = max_size() - _Capacity / 2 < _Capacity ? 0 : _Capacity + _Capacity / 2;
    if (_Capacity < _Count)
        _Capacity = _Count;
    return _Capacity;
}
}   // namespace ns_std_vector_Grow_to_ExternalIdAccountInfo

// @f4 0x1426668f0
namespace ns_std_vector_Inside_ExternalIdAccountInfo {
struct Obj {
    unsigned __int64 m_start;
    unsigned __int64 m_end;
};
bool std_vector_Inside_ExternalIdAccountInfo(Obj* self, unsigned __int64 v) { bool a = v < self->m_end; bool b = self->m_start <= v; return a && b; }
}   // namespace ns_std_vector_Inside_ExternalIdAccountInfo

// @f4 0x142666910
namespace ns_std_vector_Make_iter_ExternalIdAccountInfo {
// std_vector_Make_iter_ExternalIdAccountInfo: wraps the given pointer in a handle-sized result (returned through the caller's buffer).
// src: reasoned (name unknown)
struct Result {
    Result(void* a_value) : value(a_value) {}

    void* value;  // 00
};

struct Object {
    uint64_t unk00;  // 00

    Result std_vector_Make_iter_ExternalIdAccountInfo(void* a_value);
};

Result Object::std_vector_Make_iter_ExternalIdAccountInfo(void* a_value)
{
    return Result(a_value);
}
}   // namespace ns_std_vector_Make_iter_ExternalIdAccountInfo

// @f4 0x142666920
// Does nothing (an empty override or callback).
void std_vector_Orphan_range_ExternalIdAccountInfo()
{
}

// @f4 0x142666930
namespace ns_std_vector_Reallocate_ExternalIdAccountInfo {
// src: reasoned (VS2012 std::vector<T>::_Reallocate for a 0xA8-byte element, inlined into a bnet translation unit)
// Grows the storage: moves the elements into a new block from the unit's allocation hook, destroys the old ones and
// frees the old block.

extern void* (*bnet_impl_Memory_s_allocator)(size_t aSize);   // the unit's allocation hook
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* apBlock);    // the unit's free hook

// The 0xA8-byte element of the vector (layout not needed here).
struct Elem
{
    char bytes[0xa8];
};

// Destroys [first, last) of the vector (the vector's _Destroy member).
void DestroyRange(void* apVector, Elem* apFirst, Elem* apLast);

struct _Nonscalar_ptr_iterator_tag
{
};

// The allocator of the vector, forwarding to the hooks.
struct ElemA8Allocator
{
    Elem* allocate(size_t aCount) { return (Elem*)bnet_impl_Memory_s_allocator(aCount * sizeof(Elem)); }
    void deallocate(Elem* apBlock, size_t) { bnet_impl_detail_ToValue_ctor_helper(apBlock); }
};

inline _Nonscalar_ptr_iterator_tag _Ptr_cat(Elem*&, Elem*&)
{
    _Nonscalar_ptr_iterator_tag _Cat;
    return _Cat;
}

// std::_Uninit_move<_Elem*, _Elem*, ElemA8Allocator, _Elem>
Elem* std_Uninit_move_ExternalIdAccountInfo(Elem* _First, Elem* _Last, Elem* _Dest,
                               ElemA8Allocator& _Al, Elem* _Valty, _Nonscalar_ptr_iterator_tag _Tag);

class ElemA8Vector
{
public:
    void _Reallocate(size_t _Count);
    Elem* _Umove(Elem* _First, Elem* _Last, Elem* _Dest)
    {
        ElemA8Allocator _Al;
        return std_Uninit_move_ExternalIdAccountInfo(_First, _Last, _Dest, _Al, (Elem*)0, _Ptr_cat(_First, _Dest));
    }

    Elem* _Myfirst;   // 00
    Elem* _Mylast;    // 08
    Elem* _Myend;     // 10
};

void ElemA8Vector::_Reallocate(size_t _Count)
{
    ElemA8Allocator _Al;
    Elem* _Ptr = _Al.allocate(_Count);

    try {
        _Umove(_Myfirst, _Mylast, _Ptr);
    } catch (...) {
        _Al.deallocate(_Ptr, _Count);
        throw;
    }

    size_t _Size = _Mylast - _Myfirst;
    if (_Myfirst != 0) {
        DestroyRange(this, _Myfirst, _Mylast);
        _Al.deallocate(_Myfirst, _Myend - _Myfirst);
    }

    _Myend = _Ptr + _Count;
    _Mylast = _Ptr + _Size;
    _Myfirst = _Ptr;
}
}   // namespace ns_std_vector_Reallocate_ExternalIdAccountInfo

// @f4 0x142666a00
namespace ns_std_vector_Reserve_ExternalIdAccountInfo {
// std::vector<bnet::ExternalIdAccountInfo,bnet::_impl::StdAllocator<bnet::ExternalIdAccountInfo>>::_Reserve(unsigned___int64)  // src: modding community (Buffout 4 PDB)
struct bnet_ExternalIdAccountInfo_bnet_impl_StdAllocator_bnet_ExternalIdAccountInfo_Vector {
    // bnet::ExternalIdAccountInfo,bnet::_impl::StdAllocator<bnet::ExternalIdAccountInfo>: 168 bytes (from max_size()).  src: modding community (Buffout 4 PDB)
    struct Item {
        uint8_t bytes[168];
    };

    size_t size() const { return _Mylast - _Myfirst; }
    size_t max_size() const { return (size_t)-1 / sizeof(Item); }
    size_t _Unused_capacity() const { return _Myend - _Mylast; }
    size_t capacity() const { return _Myend - _Myfirst; }

    void _Reserve(size_t count);
    // std::vector::_Grow_to  // src: modding community (Buffout 4 PDB)
    size_t std_vector_Grow_to_ExternalIdAccountInfo(size_t count) const;
    // std::vector::_Reallocate  // src: modding community (Buffout 4 PDB)
    void std_vector_Reallocate_ExternalIdAccountInfo(size_t count);

    Item* _Myfirst;
    Item* _Mylast;
    Item* _Myend;
};

// Makes room for count more elements, growing the block exponentially.  src: modding community (Buffout 4 PDB)
void bnet_ExternalIdAccountInfo_bnet_impl_StdAllocator_bnet_ExternalIdAccountInfo_Vector::_Reserve(size_t count)
{
    if (_Unused_capacity() < count) {
        if (max_size() - size() < count)
            std::_Xlength_error("vector<T> too long");
        std_vector_Reallocate_ExternalIdAccountInfo(std_vector_Grow_to_ExternalIdAccountInfo(size() + count));
    }
}
}   // namespace ns_std_vector_Reserve_ExternalIdAccountInfo

// @f4 0x142666aa0
namespace ns_std_vector_Tidy_ExternalIdAccountInfo {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* apMemory);
void std_vector_Destroy_ExternalIdAccountInfo(void* apThis, void* apFirst, void* apLast);

void std_vector_Tidy_ExternalIdAccountInfo(void** apThis)
{
	if (apThis[0])
	{
		std_vector_Destroy_ExternalIdAccountInfo(apThis, apThis[0], apThis[1]);
		bnet_impl_detail_ToValue_ctor_helper(apThis[0]);
		apThis[0] = 0;
		apThis[1] = 0;
		apThis[2] = 0;
	}
}
}   // namespace ns_std_vector_Tidy_ExternalIdAccountInfo

// @f4 0x142666b10
// std_vector_Xlen_ExternalIdAccountInfo: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void std_vector_Xlen_ExternalIdAccountInfo()
{
    std::_Xlength_error("vector<T> too long");
}

// @f4 0x142666d00
extern "C" {
    void std_vector_Destroy_ExternalIdAccountInfo(void* param1, void* param2, void* param3);
}

struct TargetObject {
    void* unk_field_0;
    void* unk_field_1;
};

void std_vector_clear_ExternalIdAccountInfo(TargetObject* self, void* unk_arg1) {
    void* arg_r8 = self->unk_field_1;
    void* arg_rdx = self->unk_field_0;

    std_vector_Destroy_ExternalIdAccountInfo(self, arg_rdx, arg_r8);

    self->unk_field_0 = self->unk_field_0;

    self->unk_field_1 = self->unk_field_0;
}

// @f4 0x142666e70
namespace ns_std_vector_erase_ExternalIdAccountInfo {
struct Elem {
    uint8_t dummy;
};

struct EmptyTag {};

void DestroyRange(void* self, Elem* first, Elem* last);
Elem* std_Move_bnet_ExternalIdAccountInfo_bnet_ExternalIdAccountInfo(Elem* first, Elem* last, Elem* dest, EmptyTag tag);

struct VecIter {
    Elem* ptr;
    VecIter(Elem* p) : ptr(p) {}
};

struct Vec {
    Elem* first;
    Elem* last;

    VecIter erase(VecIter f, VecIter l);
};

// src: unknown
VecIter Vec::erase(VecIter f, VecIter l) {
    if (f.ptr == first && l.ptr == last) {
        DestroyRange(this, first, last);
        last = first;
    } else if (f.ptr != l.ptr) {
        EmptyTag tag;
        Elem* newLast = std_Move_bnet_ExternalIdAccountInfo_bnet_ExternalIdAccountInfo(l.ptr, last, f.ptr, tag);
        DestroyRange(this, newLast, last);
        last = newLast;
    }
    return f;
}
}   // namespace ns_std_vector_erase_ExternalIdAccountInfo

// @f4 0x142667000
namespace ns_std_vector_push_back_ExternalIdAccountInfo {
// src: PDB 1.10.155

struct Item;
void bnet_ExternalIdAccountInfo_ctor(Item* dst, const Item* src);

struct Item {
    uint8_t unk00[0xa8];
    Item(const Item& o) { bnet_ExternalIdAccountInfo_ctor(this, &o); }
};

struct bnet_ExternalIdAccountInfo_bnet_impl_StdAllocator_bnet_ExternalIdAccountInfo_Vector {
    Item* _Myfirst;
    Item* _Mylast;
    Item* _Myend;
    void _Reserve(size_t _Count);
    void construct(Item* _Ptr, const Item& _Val) {
        void* _Vptr = _Ptr;
        ::new (_Vptr) Item(_Val);
    }
    void push_back(const Item& _Val);
};

void bnet_ExternalIdAccountInfo_bnet_impl_StdAllocator_bnet_ExternalIdAccountInfo_Vector::push_back(const Item& _Val)
{
    if (&_Val < _Mylast && _Myfirst <= &_Val) {
        size_t _Idx = &_Val - _Myfirst;
        if (_Mylast == _Myend) {
            _Reserve(1);
        }
        const Item& _Ref = _Myfirst[_Idx];
        construct(_Mylast, _Ref);
    } else {
        if (_Mylast == _Myend) {
            _Reserve(1);
        }
        construct(_Mylast, _Val);
    }
    ++_Mylast;
}
}   // namespace ns_std_vector_push_back_ExternalIdAccountInfo

// @f4 0x142667140
namespace ns_std_vector_reserve_ExternalIdAccountInfo {
extern "C" void std_vector_Reallocate_ExternalIdAccountInfo(void* a_array, unsigned long long a_capacity);

// A reserve helper for an array of 168-byte records kept in three pointers: the
// first record, the end of the used range, and the end of the allocation.
struct RecordArray
{
	unsigned char* m_first;
	unsigned char* m_last;
	unsigned char* m_end;

	void std_vector_reserve_ExternalIdAccountInfo(unsigned long long a_capacity);
};

// Ensure room for a_capacity records; the caller builds the new storage.
void RecordArray::std_vector_reserve_ExternalIdAccountInfo(unsigned long long a_capacity)
{
	unsigned long long used = (m_end - m_first) / 168;
	if (used >= a_capacity)
		return;
	if (a_capacity > 0x186186186186186ULL)
		std::_Xlength_error("vector<T> too long");
	std_vector_Reallocate_ExternalIdAccountInfo(this, a_capacity);
}
}   // namespace ns_std_vector_reserve_ExternalIdAccountInfo

// @f4 0x1426673e0
namespace ns_std_vector_resize_ExternalIdAccountInfo {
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

    void construct(T* ptr, const T& value) { new (ptr) T(value); }
    void destroy(T* ptr) { ptr->~T(); }
    size_t max_size() const { return (size_t)-1 / sizeof(T); }
};

template <class T, class U>
bool operator==(const StdAllocator<T>&, const StdAllocator<U>&) { return true; }
template <class T, class U>
bool operator!=(const StdAllocator<T>&, const StdAllocator<U>&) { return false; }
}

struct FixedString40
{
    std::vector<char, _impl::StdAllocator<char> > m_dynamicBuffer;
    unsigned __int64 m_length;
    char m_buffer[40];
};

struct FixedString64
{
    std::vector<char, _impl::StdAllocator<char> > m_dynamicBuffer;
    unsigned __int64 m_length;
    char m_buffer[64];
};

struct ExternalIdAccountInfo
{
    FixedString40 m_accountId;
    FixedString64 m_externalId;
};
}

typedef std::vector<bnet::ExternalIdAccountInfo, bnet::_impl::StdAllocator<bnet::ExternalIdAccountInfo> > AccountVec;
typedef std::_Wrap_alloc<bnet::_impl::StdAllocator<bnet::ExternalIdAccountInfo> > AccountAlloc;

void std_Uninit_def_fill_n_ExternalIdAccountInfo(bnet::ExternalIdAccountInfo* first, size_t count, AccountAlloc& al, bnet::ExternalIdAccountInfo* val,
                   std::_Nonscalar_ptr_iterator_tag tag);

inline void UninitializedDefaultFillN(bnet::ExternalIdAccountInfo* first, size_t count, AccountAlloc& al)
{
    std_Uninit_def_fill_n_ExternalIdAccountInfo(first, count, al, std::_Val_type(first), std::_Ptr_cat(first, first));
}

struct AccountVector : AccountVec
{
    iterator std_vector_erase_ExternalIdAccountInfo(const_iterator first, const_iterator last);
    void std_vector_Reserve_ExternalIdAccountInfo(size_t count);
    void std_vector_Tidy_ExternalIdAccountInfo();
    void std_vector_resize_ExternalIdAccountInfo(size_t _Newsize);
};

void AccountVector::std_vector_resize_ExternalIdAccountInfo(size_t _Newsize)
{
    if (_Newsize < size())
        std_vector_erase_ExternalIdAccountInfo(begin() + _Newsize, end());
    else if (size() < _Newsize)
    {
        _Alty _Alval(this->_Getal());
        std_vector_Reserve_ExternalIdAccountInfo(_Newsize - size());
        try
        {
            UninitializedDefaultFillN(this->_Mylast, _Newsize - size(), _Alval);
        }
        catch (...)
        {
            std_vector_Tidy_ExternalIdAccountInfo();
            throw;
        }
        this->_Mylast += _Newsize - size();
    }
}
}   // namespace ns_std_vector_resize_ExternalIdAccountInfo

// @f4 0x142667500
namespace ns_std_vector_size {
// A 168-byte element.
struct Element168 {
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
};

// std_vector_size: std::vector::size for 168-byte elements.  src: reasoned name (placeholder kept)
size_t std_vector_size(const std::vector<Element168>* items)
{
    return items->size();
}
}   // namespace ns_std_vector_size

// @f4 0x142670020
namespace ns_std_Copy_impl_bnet_Platform_bnet_Platform {
// src: reasoned name - moves a range of 4-byte elements onto another buffer and returns the position after them.
unsigned int *std_Copy_impl_bnet_Platform_bnet_Platform(unsigned int *source, unsigned int *end, unsigned int *target)
{
    size_t count = (size_t)(end - source);
    memmove(target, source, count * sizeof(unsigned int));
    return target + count;
}
}   // namespace ns_std_Copy_impl_bnet_Platform_bnet_Platform

// @f4 0x142670060
// src: reasoned name - moves a range of 4-byte elements onto another buffer and returns the position after them.
unsigned int *std_Copy_impl_bnet_Platform_bnet_Platform_Scalar_ptr_iterator_tag(unsigned int *source, unsigned int *end, unsigned int *target)
{
    size_t count = (size_t)(end - source);
    memmove(target, source, count * sizeof(unsigned int));
    return target + count;
}

// @f4 0x1426700a0
namespace ns_std_Destroy_range_bnet_Entitlements_Item {
typedef uint8_t SlotStorage518[0x518];
extern void bnet_Entitlements_Item_dtor(SlotStorage518*);

// src: REASONED walks the slot range and calls the per-slot cleanup for each nonnull slot.
void DestroySlotRangeOfStride518(SlotStorage518* begin, SlotStorage518* end) {
    for (; begin != end; ++begin) {
        if (begin) {
            bnet_Entitlements_Item_dtor(begin);
        }
    }
}
}   // namespace ns_std_Destroy_range_bnet_Entitlements_Item

// @f4 0x1426700e0
namespace ns_std_Destroy_range_Entitlements_Item_Nonscalar_ptr_iterator_tag {
typedef uint8_t SlotStorage518[0x518];
extern void bnet_Entitlements_Item_dtor(SlotStorage518*);

// src: REASONED walks the slot range and calls the per-slot cleanup for each nonnull slot.
void DestroySlotRangeOfStride518(SlotStorage518* begin, SlotStorage518* end) {
    for (; begin != end; ++begin) {
        if (begin) {
            bnet_Entitlements_Item_dtor(begin);
        }
    }
}
}   // namespace ns_std_Destroy_range_Entitlements_Item_Nonscalar_ptr_iterator_tag

// @f4 0x142670140
namespace ns_std_Alloc_construct_Fn_Entitlements_Item {
// The element type; its constructor from another element is bnet_Entitlements_Item_ctor.
struct Element;

Element* bnet_Entitlements_Item_ctor(Element* a_this, Element& a_source);

struct Element
{
    void* m_unk00;

    Element(Element&& a_source) { bnet_Entitlements_Item_ctor(this, a_source); }
};

// The element's allocator (stateless, without a construct member of its own).
struct ElementAllocator
{
};

// std::_Alloc_construct's default path for an allocator without construct: a placement new of the element at
// a_where from a_value (nothing when a_where is null). The tag and the allocator are not used.
void std_Alloc_construct_Fn_Entitlements_Item(std::_Wrap_int, ElementAllocator&, Element* a_where, Element&& a_value)
{
    ::new (a_where) Element(std::forward<Element>(a_value));
}
}   // namespace ns_std_Alloc_construct_Fn_Entitlements_Item

// @f4 0x142670180
namespace ns_std_vector_Umove_Entitlements_Item {
struct Tag
{
};
void std_Uninit_move_Entitlements_Item(void* apA, void* apB, void* apC, Tag* apD, void* apE, Tag aTag);

void std_vector_Umove_Entitlements_Item(void* apThis, void* apA, void* apB, void* apC)
{
	Tag kTag;
	std_Uninit_move_Entitlements_Item(apA, apB, apC, &kTag, 0, kTag);
}
}   // namespace ns_std_vector_Umove_Entitlements_Item

// @f4 0x1426701c0
namespace ns_std_Uninit_move_Entitlements_Item {
// src: PDB 1.10.155

struct Elem {
    uint8_t unk00[0x518];
    __forceinline Elem(Elem& o);
    ~Elem();
};
void bnet_Entitlements_Item_ctor(Elem* dst, Elem* src);
inline Elem::Elem(Elem& o) { bnet_Entitlements_Item_ctor(this, &o); }

// src: exception rollback destroys a constructed element only when its slot is non-null.
void DestroyElement_bnet_Entitlements_Item_dtor(Elem* element);

struct Alloc {
    void destroy(Elem* p) { if (p) DestroyElement_bnet_Entitlements_Item_dtor(p); }
};

Elem* UninitMove(Elem* _First, Elem* _Last, Elem* _Dest, Alloc& _Al) {
    Elem* _Next = _Dest;
    try {
        for (; _First != _Last; ++_Dest, ++_First) {
            ::new (_Dest) Elem(*_First);
        }
    } catch (...) {
        for (; _Next != _Dest; ++_Next) {
            _Al.destroy(_Next);
        }
        throw;
    }
    return _Dest;
}
}   // namespace ns_std_Uninit_move_Entitlements_Item

// @f4 0x142670220
namespace ns_std_Uninitialized_move_Entitlements_Item {
// std_Uninitialized_move_Entitlements_Item: passes its four arguments on to std_Uninit_move_Entitlements_Item with a null fifth argument and an empty tag object
// (passed by value, which is why the call is not a tail jump).
// src: reasoned (name unknown)

struct Tag {
};

void std_Uninit_move_Entitlements_Item(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, void* a_extra, Tag a_tag);

void std_Uninitialized_move_Entitlements_Item(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4)
{
    Tag tag;
    std_Uninit_move_Entitlements_Item(a_arg1, a_arg2, a_arg3, a_arg4, 0, tag);
}
}   // namespace ns_std_Uninitialized_move_Entitlements_Item

// @f4 0x142670260
namespace ns_std_Wrap_alloc_construct_Entitlements_Item {
// src: placeholder name std_Wrap_alloc_construct_Entitlements_Item (no PDB entry for this address)
// allocator_traits<...>::construct for a 64-character fixed string: move-construct in place.
void bnet_Entitlements_Item_ctor(void *dst, void *src);

struct FixedString64 {
	FixedString64(FixedString64 &other) { bnet_Entitlements_Item_ctor(this, &other); }
};

void std_Wrap_alloc_construct_Entitlements_Item(void *allocator, FixedString64 *ptr, FixedString64 *value)
{
	::new (ptr) FixedString64(*value);
}
}   // namespace ns_std_Wrap_alloc_construct_Entitlements_Item

// @f4 0x142670290
namespace ns_std_allocator_traits_construct_Entitlements_Item {
// src: PC_PDB_2019 0x142670290 (a std allocator construct<T> instantiation that copy-constructs in place; the PDB gives each one's exact name)
void bnet_Entitlements_Item_ctor(void *destination, const void *source);

struct Element {
    char storage[1];
    Element(const Element &other) { bnet_Entitlements_Item_ctor(this, &other); }
};

void std_allocator_traits_construct_Entitlements_Item(void *allocator, Element *where, const Element &value)
{
    (void)allocator;
    ::new (where) Element(value);
}
}   // namespace ns_std_allocator_traits_construct_Entitlements_Item

// @f4 0x142670e40
namespace ns_std_vector_dtor_Entitlements_Item {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

struct Elem {
    uint64_t raw[0x518 / 8];
};

struct Vec {
    Elem* first;
    Elem* last;
    Elem* end;

    void std_vector_dtor_Entitlements_Item();
};

void bnet_Entitlements_Item_dtor(Elem* p);

// src: reasoned name (destroy and free element range)
void Vec::std_vector_dtor_Entitlements_Item() {
    Elem* p = first;
    if (p) {
        for (Elem* q = last; p != q; ++p) {
            if (p) {
                bnet_Entitlements_Item_dtor(p);
            }
        }
        bnet_impl_detail_ToValue_ctor_helper(first);
        first = 0;
        last = 0;
        end = 0;
    }
}
}   // namespace ns_std_vector_dtor_Entitlements_Item

// @f4 0x142671180
namespace ns_std_vector_operator_assign_Platform {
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

extern void* (*bnet_impl_Memory_s_allocator)(unsigned long long a_size);
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* a_ptr);

namespace bnet
{
enum Platform
{
    PlatformNone = 0
};
}

template <>
inline void bnet::_impl::StdAllocator<bnet::Platform>::deallocate(bnet::Platform* ptr, size_t)
{
    bnet_impl_detail_ToValue_ctor_helper(ptr);
}

typedef std::vector<bnet::Platform, bnet::_impl::StdAllocator<bnet::Platform> > PlatformVec;

bnet::Platform* std_Copy_impl_bnet_Platform_bnet_Platform(bnet::Platform* first, bnet::Platform* last, bnet::Platform* dest);

struct PlatformVectorAssign : PlatformVec
{
    bool std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_Buy(size_t count);
    void std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_Tidy();
    PlatformVectorAssign& std_vector_operator_assign_Platform(const PlatformVectorAssign& _Right);
};

// src: reasoned (std::vector<bnet::Platform, StdAllocator>::operator= with _Tidy std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_Tidy on unwind)
PlatformVectorAssign& PlatformVectorAssign::std_vector_operator_assign_Platform(const PlatformVectorAssign& _Right)
{
    if (this != &_Right)
    {
        if (_Right.empty())
        {
            clear();
        }
        else if (_Right.size() <= size())
        {
            std::_Copy_impl(_Right._Myfirst, _Right._Mylast, this->_Myfirst, std::_Ptr_cat(_Right._Myfirst, this->_Myfirst));
            this->_Mylast = this->_Myfirst + _Right.size();
        }
        else if (_Right.size() <= capacity())
        {
            bnet::Platform* _Ptr = _Right._Myfirst + size();
            std_Copy_impl_bnet_Platform_bnet_Platform(_Right._Myfirst, _Ptr, this->_Myfirst);
            _Alty _Alval(this->_Getal());
            this->_Mylast = std::_Uninit_copy(_Ptr, _Right._Mylast, this->_Mylast, _Alval, std::_Nonscalar_ptr_iterator_tag());
        }
        else
        {
            if (this->_Myfirst != 0)
            {
                _Alty _Alval(this->_Getal());
                _Alval.deallocate(this->_Myfirst, this->_Myend - this->_Myfirst);
            }
            if (std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_Buy(_Right.size()))
            {
                _Alty _Alval(this->_Getal());
                try
                {
                    this->_Mylast = std::_Uninit_copy(_Right._Myfirst, _Right._Mylast, this->_Myfirst, _Alval, std::_Nonscalar_ptr_iterator_tag());
                }
                catch (...)
                {
                    std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_Tidy();
                    throw;
                }
            }
        }
    }
    return *this;
}
}   // namespace ns_std_vector_operator_assign_Platform

// @f4 0x142671ec0
namespace ns_std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_Buy {
// A vector of 32-bit values whose storage comes from an allocation hook held in a global function pointer.
typedef void* (*AllocateHook)(unsigned long long a_size);
extern AllocateHook bnet_impl_Memory_s_allocator;

struct DwordVector
{
	unsigned int* m_first;
	unsigned int* m_last;
	unsigned int* m_end;

	bool std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_Buy(unsigned long long a_capacity);
};

// Buys fresh storage for a_capacity values (the vector starts empty); false when the capacity is zero.
bool DwordVector::std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_Buy(unsigned long long a_capacity)
{
	m_first = 0;
	m_last = 0;
	m_end = 0;
	if (a_capacity == 0)
		return false;
	if (a_capacity > 0x3fffffffffffffffULL)
		std::_Xlength_error("vector<T> too long");
	m_first = static_cast<unsigned int*>(bnet_impl_Memory_s_allocator(a_capacity * sizeof(unsigned int)));
	m_last = m_first;
	m_end = m_first + a_capacity;
	return true;
}
}   // namespace ns_std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_Buy

// @f4 0x142671f40
namespace ns_std_vector_Destroy_Entitlements_Item {
void bnet_Entitlements_Item_dtor(void* element);

// Destroys each element in the half-open range.  src: reasoned name
void destroy_entries(void* owner, unsigned char* first, unsigned char* last) {
    for (unsigned char* it = first; it != last; it += 0x518) {
        if (it != nullptr) {
            bnet_Entitlements_Item_dtor(it);
        }
    }
}
}   // namespace ns_std_vector_Destroy_Entitlements_Item

// @f4 0x142671f90
namespace ns_std_vector_Grow_to_Entitlements_Item {
size_t std_vector_Grow_to_Entitlements_Item(const uint8_t* const* vec, size_t count)
{
    size_t cap = static_cast<size_t>((vec[2] - vec[0]) / 1304);
    const size_t maxSize = 0x3241f693a1c451ULL;
    if (maxSize - cap / 2 < cap) {
        cap = 0;
    } else {
        cap += cap / 2;
    }
    if (cap < count) {
        cap = count;
    }
    return cap;
}
}   // namespace ns_std_vector_Grow_to_Entitlements_Item

// @f4 0x142671ff0
namespace ns_std_vector_Inside_Entitlements_Item {
struct Obj {
    unsigned __int64 m_start;
    unsigned __int64 m_end;
};
bool std_vector_Inside_Entitlements_Item(Obj* self, unsigned __int64 v) { bool a = v < self->m_end; bool b = self->m_start <= v; return a && b; }
}   // namespace ns_std_vector_Inside_Entitlements_Item

// @f4 0x142672010
// Does nothing (an empty override or callback).
void std_vector_Orphan_range_Entitlements_Item()
{
}

// @f4 0x142672020
namespace ns_std_vector_Reallocate_Entitlements_Item {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);
extern void (*bnet_impl_detail_ToValue_ctor_helper_address)(void*);


struct Elem_1426701c0 {
    unsigned long long storage[163];
    void bnet_Entitlements_Item_dtor();
    ~Elem_1426701c0() { bnet_Entitlements_Item_dtor(); }
};
typedef Elem_1426701c0 Element;
static_assert(sizeof(Element) == 0x518, "object stride");
struct ElementAllocator {};
struct MoveTag {};
Element* std_Uninit_move_Entitlements_Item(Element* first, Element* last,
    Element* destination, ElementAllocator& alloc, Element*, MoveTag);

inline Element* MoveRange(Element* begin, Element* end, Element* out) {
    ElementAllocator alloc;
    MoveTag tag;
    return std_Uninit_move_Entitlements_Item(begin, end, out, alloc, nullptr, tag);
}
struct Vector_142672020 {
    Element* first;
    Element* last;
    Element* limit;
    void std_vector_Reallocate_Entitlements_Item(size_t count);
};
// src: the range move and element destruction in this target establish the element stride and cleanup.
void Vector_142672020::std_vector_Reallocate_Entitlements_Item(size_t count) {
    Element* replacement = static_cast<Element*>(bnet_impl_Memory_s_allocator(count * sizeof(Element)));
    try {
        MoveRange(first, last, replacement);
    } catch (...) {
        bnet_impl_detail_ToValue_ctor_helper_address(replacement);
        throw;
    }
    size_t previousSize = last - first;
    if (first) {
        Element* stop = last;
        for (Element* item = first; item != stop; ++item)
            if (item) item->~Element();
        bnet_impl_detail_ToValue_ctor_helper_address(first);
    }
    limit = replacement + count;
    last = replacement + previousSize;
    first = replacement;
}
}   // namespace ns_std_vector_Reallocate_Entitlements_Item

// @f4 0x142672110
namespace ns_std_vector_Reserve_Entitlements_Item {
// std::vector<bnet::Entitlements::Item,bnet::_impl::StdAllocator<bnet::Entitlements::Item>>::_Reserve(unsigned___int64)  // src: modding community (Buffout 4 PDB)
struct bnet_Entitlements_Item_bnet_impl_StdAllocator_bnet_Entitlements_Item_Vector {
    // bnet::Entitlements::Item,bnet::_impl::StdAllocator<bnet::Entitlements::Item>: 1304 bytes (from max_size()).  src: modding community (Buffout 4 PDB)
    struct Item {
        uint8_t bytes[1304];
    };

    size_t size() const { return _Mylast - _Myfirst; }
    size_t max_size() const { return (size_t)-1 / sizeof(Item); }
    size_t _Unused_capacity() const { return _Myend - _Mylast; }
    size_t capacity() const { return _Myend - _Myfirst; }

    void _Reserve(size_t count);
    // std::vector::_Grow_to  // src: modding community (Buffout 4 PDB)
    size_t std_vector_Grow_to_Entitlements_Item(size_t count) const;
    // std::vector::_Reallocate  // src: modding community (Buffout 4 PDB)
    void std_vector_Reallocate_Entitlements_Item(size_t count);

    Item* _Myfirst;
    Item* _Mylast;
    Item* _Myend;
};

// Makes room for count more elements, growing the block exponentially.  src: modding community (Buffout 4 PDB)
void bnet_Entitlements_Item_bnet_impl_StdAllocator_bnet_Entitlements_Item_Vector::_Reserve(size_t count)
{
    if (_Unused_capacity() < count) {
        if (max_size() - size() < count)
            std::_Xlength_error("vector<T> too long");
        std_vector_Reallocate_Entitlements_Item(std_vector_Grow_to_Entitlements_Item(size() + count));
    }
}
}   // namespace ns_std_vector_Reserve_Entitlements_Item

// @f4 0x1426721b0
namespace ns_std_vector_Tidy_Entitlements_Item {
extern void (*bnet_impl_detail_ToValue_ctor_helper_address)(void*);

struct Elem_1426721b0 {
    uint64_t raw[0x518 / 8];
};

struct Vec_1426721b0 {
    Elem_1426721b0* first;
    Elem_1426721b0* last;
    Elem_1426721b0* end;

    void std_vector_Tidy_Entitlements_Item();
};

void bnet_Entitlements_Item_dtor(Elem_1426721b0* p);

// src: reasoned name (destroy and free element range)
void Vec_1426721b0::std_vector_Tidy_Entitlements_Item() {
    Elem_1426721b0* p = first;
    if (p) {
        for (Elem_1426721b0* q = last; p != q; ++p) {
            if (p) {
                bnet_Entitlements_Item_dtor(p);
            }
        }
        bnet_impl_detail_ToValue_ctor_helper_address(first);
        first = 0;
        last = 0;
        end = 0;
    }
}
}   // namespace ns_std_vector_Tidy_Entitlements_Item

// @f4 0x142672250
// std_vector_Xlen_Entitlements_Item: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void std_vector_Xlen_Entitlements_Item()
{
    std::_Xlength_error("vector<T> too long");
}

// @f4 0x142672420
namespace ns_std_vector_push_back_Entitlements_Item {
// src: PDB 1.10.155

struct Item_142672420;
void bnet_Entitlements_Item_ctor(Item_142672420* dst, const Item_142672420* src);

struct Item_142672420 {
    uint8_t unk00[0x518];
    Item_142672420(const Item_142672420& o) { bnet_Entitlements_Item_ctor(this, &o); }
};

struct bnet_Entitlements_Item_bnet_impl_StdAllocator_bnet_Entitlements_Item_Vector {
    Item_142672420* _Myfirst;
    Item_142672420* _Mylast;
    Item_142672420* _Myend;
    void _Reserve(size_t _Count);
    void construct(Item_142672420* _Ptr, const Item_142672420& _Val) {
        void* _Vptr = _Ptr;
        ::new (_Vptr) Item_142672420(_Val);
    }
    void push_back(const Item_142672420& _Val);
};

void bnet_Entitlements_Item_bnet_impl_StdAllocator_bnet_Entitlements_Item_Vector::push_back(const Item_142672420& _Val)
{
    if (&_Val < _Mylast && _Myfirst <= &_Val) {
        size_t _Idx = &_Val - _Myfirst;
        if (_Mylast == _Myend) {
            _Reserve(1);
        }
        const Item_142672420& _Ref = _Myfirst[_Idx];
        construct(_Mylast, _Ref);
    } else {
        if (_Mylast == _Myend) {
            _Reserve(1);
        }
        construct(_Mylast, _Val);
    }
    ++_Mylast;
}
}   // namespace ns_std_vector_push_back_Entitlements_Item

// @f4 0x142b437a0
namespace ns_init_std_Error_objects_int_System_object_19 {
void atexit_std_Error_objects_int_System_object_20();
int atexit_atonexit(void (*cleanup)());

int init_std_Error_objects_int_System_object_2()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_20);
}
}   // namespace ns_init_std_Error_objects_int_System_object_19

// @f4 0x142b437b0
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_19 {
extern void* std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_19()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_19

// @f4 0x142b437c0
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_19 {
struct Manager;

extern Manager* std_num_put_id_wchar_t;

// Static initializer: the global instance pointer starts out empty.
void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_19()
{
    std_num_put_id_wchar_t = 0;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_19

// @f4 0x142b437d0
namespace ns_init_std_Error_objects_int_Generic_object_17 {
void atexit_std_Error_objects_int_Generic_object_17();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_17);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_17

// @f4 0x142b437e0
namespace ns_init_std_Error_objects_int_Iostream_object_17 {
void atexit_std_Error_objects_int_Iostream_object_17();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_17);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_17

// @f4 0x142b437f0
namespace ns_init_std_Error_objects_int_System_object_20 {
void atexit_std_Error_objects_int_System_object_21();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_21);
}
}   // namespace ns_init_std_Error_objects_int_System_object_20

// @f4 0x142b43800
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_20 {
extern void* std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_20()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_20

// @f4 0x142b43810
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_20 {
extern void* std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_20()
{
    std_num_put_id_wchar_t = 0;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_20

// @f4 0x142b43820
namespace ns_init_std_Error_objects_int_Generic_object_18 {
void atexit_std_Error_objects_int_Generic_object_18();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_18);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_18

// @f4 0x142b43830
namespace ns_init_std_Error_objects_int_Iostream_object_18 {
void atexit_std_Error_objects_int_Iostream_object_18();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_18);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_18

// @f4 0x142b43840
namespace ns_init_std_Error_objects_int_System_object_21 {
void atexit_std_Error_objects_int_System_object_22();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_22);
}
}   // namespace ns_init_std_Error_objects_int_System_object_21

// @f4 0x142b43850
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_21 {
extern void* std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_21()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_21

// @f4 0x142b43860
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_21 {
extern uint64_t std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_21()
{
    std_num_put_id_wchar_t = 0;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_21

// @f4 0x142b43870
namespace ns_init_std_Error_objects_int_Generic_object_19 {
void atexit_std_Error_objects_int_Generic_object_19();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_19);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_19

// @f4 0x142b43880
namespace ns_init_std_Error_objects_int_Iostream_object_19 {
void atexit_std_Error_objects_int_Iostream_object_19();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_19);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_19

// @f4 0x142b43890
namespace ns_init_std_Error_objects_int_System_object_22 {
void atexit_std_Error_objects_int_System_object_23();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_23);
}
}   // namespace ns_init_std_Error_objects_int_System_object_22

// @f4 0x142b438a0
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_22 {
extern uint64_t std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_22()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_22

// @f4 0x142b438b0
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_22 {
extern uint64_t std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_22()
{
    std_num_put_id_wchar_t = 0;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_22

// @f4 0x142b438c0
namespace ns_init_std_Error_objects_int_Generic_object_20 {
void atexit_std_Error_objects_int_Generic_object_20();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_20);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_20

// @f4 0x142b438d0
namespace ns_init_std_Error_objects_int_Iostream_object_20 {
void atexit_std_Error_objects_int_Iostream_object_20();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_20);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_20

// @f4 0x142b438e0
namespace ns_init_std_Error_objects_int_System_object_23 {
void atexit_std_Error_objects_int_System_object_24();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_24);
}
}   // namespace ns_init_std_Error_objects_int_System_object_23

// @f4 0x142b438f0
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_23 {
extern uint64_t std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_23()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_23

// @f4 0x142b43900
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_23 {
extern uint64_t std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_23()
{
    std_num_put_id_wchar_t = 0;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_23

// @f4 0x142b43910
namespace ns_init_std_Error_objects_int_Generic_object_21 {
void atexit_std_Error_objects_int_Generic_object_21();
int atexit_atonexit(void (*cleanup)());

int init_std_Error_objects_int_Generic_object_3()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_21);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_21

// @f4 0x142b43920
namespace ns_init_std_Error_objects_int_Iostream_object_21 {
void atexit_std_Error_objects_int_Iostream_object_21();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_21);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_21

// @f4 0x142b43930
namespace ns_init_std_Error_objects_int_System_object_24 {
void atexit_std_Error_objects_int_System_object_25();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_25);
}
}   // namespace ns_init_std_Error_objects_int_System_object_24

// @f4 0x142b43940
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_24 {
extern uint64_t std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_24()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_24

// @f4 0x142b43950
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_24 {
extern uint64_t std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_24()
{
    std_num_put_id_wchar_t = 0;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_24

// @f4 0x142b43960
namespace ns_init_std_Error_objects_int_Generic_object_22 {
void atexit_std_Error_objects_int_Generic_object_22();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_22);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_22

// @f4 0x142b43970
namespace ns_init_std_Error_objects_int_Iostream_object_22 {
void atexit_std_Error_objects_int_Iostream_object_22();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_22);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_22

// @f4 0x142b43980
namespace ns_init_std_Error_objects_int_System_object_25 {
void atexit_std_Error_objects_int_System_object_26();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_26);
}
}   // namespace ns_init_std_Error_objects_int_System_object_25

// @f4 0x142b43990
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_25 {
struct RuntimeObject;
extern RuntimeObject* std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_25() {
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_25

// @f4 0x142b439a0
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_25 {
extern void* std_num_put_id_wchar_t;

// Static initialiser: starts the pointer out null.
void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_25()
{
    std_num_put_id_wchar_t = NULL;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_25

// @f4 0x142b439b0  bscore/bscoremath.h:46
namespace ns_init_DEG_10_BSEntitlement {
extern float       DEG_1_BSEntitlement;
extern const float real_41200000;
extern float       DEG_10_BSEntitlement;

// Static initialiser: a value scaled by a constant factor.
void init_DEG_10_BSEntitlement()
{
    DEG_10_BSEntitlement = real_41200000 * DEG_1_BSEntitlement;
}
}   // namespace ns_init_DEG_10_BSEntitlement

// @f4 0x142b439d0  bscore/bscoremath.h:53
namespace ns_init_DEG_120_BSEntitlement {
extern float DEG_1_BSEntitlement;
extern float real_42f00000;
extern float DEG_120_BSEntitlement;

void init_DEG_120_BSEntitlement()
{
	DEG_120_BSEntitlement = real_42f00000 * DEG_1_BSEntitlement;
}
}   // namespace ns_init_DEG_120_BSEntitlement

// @f4 0x142b439f0  bscore/bscoremath.h:54
namespace ns_init_DEG_135_BSEntitlement {
extern float DEG_1_BSEntitlement;
extern float real_43070000;
extern float DEG_135_BSEntitlement;

void init_DEG_135_BSEntitlement()
{
	DEG_135_BSEntitlement = real_43070000 * DEG_1_BSEntitlement;
}
}   // namespace ns_init_DEG_135_BSEntitlement

// @f4 0x142b43a10  bscore/bscoremath.h:55
namespace ns_init_DEG_150_BSEntitlement {
extern float DEG_1_BSEntitlement;
extern float real_43160000;
extern float DEG_150_BSEntitlement;

void init_DEG_150_BSEntitlement()
{
	DEG_150_BSEntitlement = real_43160000 * DEG_1_BSEntitlement;
}
}   // namespace ns_init_DEG_150_BSEntitlement

// @f4 0x142b43a30  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BSEntitlement {
extern float DEG_1_BSEntitlement;
extern float real_41700000;
extern float DEG_15_BSEntitlement;

void init_DEG_15_BSEntitlement()
{
	DEG_15_BSEntitlement = real_41700000 * DEG_1_BSEntitlement;
}
}   // namespace ns_init_DEG_15_BSEntitlement

// @f4 0x142b43a50  bscore/bscoremath.h:56
namespace ns_init_DEG_180_BSEntitlement {
extern float DEG_1_BSEntitlement;
extern float real_43340000;
extern float DEG_180_BSEntitlement;

void init_DEG_180_BSEntitlement()
{
	DEG_180_BSEntitlement = real_43340000 * DEG_1_BSEntitlement;
}
}   // namespace ns_init_DEG_180_BSEntitlement

// @f4 0x142b43a70  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BSEntitlement {
extern float DEG_TO_RAD_BSEntitlement;
extern float DEG_1_BSEntitlement;

void init_DEG_1_BSEntitlement()
{
    DEG_1_BSEntitlement = DEG_TO_RAD_BSEntitlement;
}
}   // namespace ns_init_DEG_1_BSEntitlement

// @f4 0x142b43a90  bscore/bscoremath.h:57
namespace ns_init_DEG_270_BSEntitlement {
extern float DEG_1_BSEntitlement;
extern float real_43870000;
extern float DEG_270_BSEntitlement;

void init_DEG_270_BSEntitlement()
{
	DEG_270_BSEntitlement = real_43870000 * DEG_1_BSEntitlement;
}
}   // namespace ns_init_DEG_270_BSEntitlement

// @f4 0x142b43ab0  bscore/bscoremath.h:48
namespace ns_init_DEG_30_BSEntitlement {
extern float DEG_1_BSEntitlement;
extern float real_41f00000;
extern float DEG_30_BSEntitlement;

void init_DEG_30_BSEntitlement()
{
	DEG_30_BSEntitlement = real_41f00000 * DEG_1_BSEntitlement;
}
}   // namespace ns_init_DEG_30_BSEntitlement

// @f4 0x142b43ad0  bscore/bscoremath.h:58
namespace ns_init_DEG_360_BSEntitlement {
extern float DEG_1_BSEntitlement;
extern float real_43b40000;
extern float DEG_360_BSEntitlement;

void init_DEG_360_BSEntitlement()
{
	DEG_360_BSEntitlement = real_43b40000 * DEG_1_BSEntitlement;
}
}   // namespace ns_init_DEG_360_BSEntitlement

// @f4 0x142b43af0  bscore/bscoremath.h:49
namespace ns_init_DEG_45_BSEntitlement {
extern float DEG_1_BSEntitlement;
extern float real_42340000;
extern float DEG_45_BSEntitlement;

void init_DEG_45_BSEntitlement()
{
	DEG_45_BSEntitlement = real_42340000 * DEG_1_BSEntitlement;
}
}   // namespace ns_init_DEG_45_BSEntitlement

// @f4 0x142b43b10  bscore/bscoremath.h:45
namespace ns_init_DEG_5_BSEntitlement {
extern float DEG_1_BSEntitlement;
extern float real_40a00000;
extern float DEG_5_BSEntitlement;

void init_DEG_5_BSEntitlement()
{
	DEG_5_BSEntitlement = real_40a00000 * DEG_1_BSEntitlement;
}
}   // namespace ns_init_DEG_5_BSEntitlement

// @f4 0x142b43b30  bscore/bscoremath.h:50
namespace ns_init_DEG_60_BSEntitlement {
extern float DEG_1_BSEntitlement;
extern float real_42700000;
extern float DEG_60_BSEntitlement;

void init_DEG_60_BSEntitlement()
{
	DEG_60_BSEntitlement = real_42700000 * DEG_1_BSEntitlement;
}
}   // namespace ns_init_DEG_60_BSEntitlement

// @f4 0x142b43b50  bscore/bscoremath.h:51
namespace ns_init_DEG_75_BSEntitlement {
extern float DEG_1_BSEntitlement;
extern float real_42960000;
extern float DEG_75_BSEntitlement;

void init_DEG_75_BSEntitlement()
{
	DEG_75_BSEntitlement = real_42960000 * DEG_1_BSEntitlement;
}
}   // namespace ns_init_DEG_75_BSEntitlement

// @f4 0x142b43b70  bscore/bscoremath.h:52
namespace ns_init_DEG_90_BSEntitlement {
extern float DEG_1_BSEntitlement;
extern float real_42b40000;
extern float DEG_90_BSEntitlement;

void init_DEG_90_BSEntitlement()
{
	DEG_90_BSEntitlement = real_42b40000 * DEG_1_BSEntitlement;
}
}   // namespace ns_init_DEG_90_BSEntitlement

// @f4 0x142b43b90
namespace ns_init_DEG_90_7 {
void atexit_DEG_90_9();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_DEG_90_9);
}
}   // namespace ns_init_DEG_90_7

// @f4 0x142b43ba0
void atexit_DEG_90_10();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_DEG_90_10);
}

// @f4 0x142b43bb0
namespace ns_init_std_Error_objects_int_System_object_26 {
void atexit_std_Error_objects_int_System_object_27();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_27);
}
}   // namespace ns_init_std_Error_objects_int_System_object_26

// @f4 0x142b43bc0
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_26 {
extern uint64_t std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_26()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_26

// @f4 0x142b43bd0
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_26 {
extern uint64_t std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_26()
{
    std_num_put_id_wchar_t = 0;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_26

// @f4 0x142b43be0
namespace ns_init_std_Error_objects_int_Generic_object_23 {
void atexit_std_Error_objects_int_Generic_object_23();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_23);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_23

// @f4 0x142b43bf0
namespace ns_init_std_Error_objects_int_Iostream_object_23 {
void atexit_std_Error_objects_int_Iostream_object_23();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_23);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_23

// @f4 0x142b43c00
namespace ns_init_std_Error_objects_int_System_object_27 {
void atexit_std_Error_objects_int_System_object_28();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_28);
}
}   // namespace ns_init_std_Error_objects_int_System_object_27

// @f4 0x142b43c10
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_27 {
extern void* std_num_put_id_char;

// Clears a global pointer.
void init_std_num_put_id_char_back_insert_iterator_basic_string_27()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_27

// @f4 0x142b43c20
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_27 {
extern uint64_t std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_27()
{
    std_num_put_id_wchar_t = 0;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_27

// @f4 0x142b43c30
namespace ns_init_std_Error_objects_int_Generic_object_24 {
void atexit_std_Error_objects_int_Generic_object_24();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_24);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_24

// @f4 0x142b43c40
namespace ns_init_std_Error_objects_int_Iostream_object_24 {
void atexit_std_Error_objects_int_Iostream_object_24();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_24);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_24

// @f4 0x142b43c50
namespace ns_init_std_Error_objects_int_System_object_28 {
void atexit_std_Error_objects_int_System_object_29();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_29);
}
}   // namespace ns_init_std_Error_objects_int_System_object_28

// @f4 0x142b43c60
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_28 {
extern uint64_t std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_28()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_28

// @f4 0x142b43c70
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_28 {
extern uint64_t std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_28()
{
    std_num_put_id_wchar_t = 0;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_28

// @f4 0x142b43c80
namespace ns_init_std_Error_objects_int_Generic_object_25 {
void atexit_std_Error_objects_int_Generic_object_25();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_25);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_25

// @f4 0x142b43c90
namespace ns_init_std_Error_objects_int_Iostream_object_25 {
void atexit_std_Error_objects_int_Iostream_object_25();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_25);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_25

// @f4 0x142b43ca0
namespace ns_init_std_Error_objects_int_System_object_29 {
void atexit_std_Error_objects_int_System_object_30();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_30);
}
}   // namespace ns_init_std_Error_objects_int_System_object_29

// @f4 0x142b43cb0
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_29 {
extern uint64_t std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_29()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_29

// @f4 0x142b43cc0
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_29 {
extern uint64_t std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_29()
{
    std_num_put_id_wchar_t = 0;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_29

// @f4 0x142b43cd0
namespace ns_init_std_Error_objects_int_Generic_object_26 {
void atexit_std_Error_objects_int_Generic_object_26();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_26);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_26

// @f4 0x142b43ce0
namespace ns_init_std_Error_objects_int_Iostream_object_26 {
void atexit_std_Error_objects_int_Iostream_object_26();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_26);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_26

// @f4 0x142b43cf0
namespace ns_init_std_Error_objects_int_System_object_30 {
void atexit_std_Error_objects_int_System_object_31();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_31);
}
}   // namespace ns_init_std_Error_objects_int_System_object_30

// @f4 0x142b43d00
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_30 {
extern uint64_t std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_30()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_30

// @f4 0x142b43d10
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_30 {
extern uint64_t std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_30()
{
    std_num_put_id_wchar_t = 0;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_30

// @f4 0x142b43d20
namespace ns_init_std_Error_objects_int_Generic_object_27 {
void atexit_std_Error_objects_int_Generic_object_27();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_27);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_27

// @f4 0x142b43d30
namespace ns_init_std_Error_objects_int_Iostream_object_27 {
void atexit_std_Error_objects_int_Iostream_object_27();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_27);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_27

// @f4 0x142b43d40
namespace ns_init_std_Error_objects_int_System_object_31 {
void atexit_std_Error_objects_int_System_object_32();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_32);
}
}   // namespace ns_init_std_Error_objects_int_System_object_31

// @f4 0x142b43d50
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_31 {
extern uint64_t std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_31()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_31

// @f4 0x142b43d60
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_31 {
extern uint64_t std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_31()
{
    std_num_put_id_wchar_t = 0;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_31

// @f4 0x142b43d70
namespace ns_init_std_Error_objects_int_Generic_object_28 {
void atexit_std_Error_objects_int_Generic_object_28();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_28);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_28

// @f4 0x142b43d80
namespace ns_init_std_Error_objects_int_Iostream_object_28 {
void atexit_std_Error_objects_int_Iostream_object_28();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_28);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_28

// @f4 0x142b43d90
namespace ns_init_std_Error_objects_int_System_object_32 {
void atexit_std_Error_objects_int_System_object_33();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_33);
}
}   // namespace ns_init_std_Error_objects_int_System_object_32

// @f4 0x142b43da0
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_32 {
extern uint64_t std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_32()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_32

// @f4 0x142b43db0
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_32 {
extern uint64_t std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_32()
{
    std_num_put_id_wchar_t = 0;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_32

// @f4 0x142b43dc0
namespace ns_init_std_Error_objects_int_Generic_object_29 {
void atexit_std_Error_objects_int_Generic_object_29();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_29);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_29

// @f4 0x142b43dd0
namespace ns_init_std_Error_objects_int_Iostream_object_29 {
void atexit_std_Error_objects_int_Iostream_object_29();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_29);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_29

// @f4 0x142b43de0
namespace ns_init_std_Error_objects_int_System_object_33 {
void atexit_std_Error_objects_int_System_object_34();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_34);
}
}   // namespace ns_init_std_Error_objects_int_System_object_33

// @f4 0x142b43df0
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_33 {
extern uint64_t std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_33()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_33

// @f4 0x142b43e00
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_33 {
extern uint64_t std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_33() { std_num_put_id_wchar_t = 0; }
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_33

// @f4 0x142b43e10
namespace ns_init_std_Error_objects_int_Generic_object_30 {
void atexit_std_Error_objects_int_Generic_object_30();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_30);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_30

// @f4 0x142b43e20
namespace ns_init_std_Error_objects_int_Iostream_object_30 {
void atexit_std_Error_objects_int_Iostream_object_30();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_30);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_30

// @f4 0x142b43e30
namespace ns_init_std_Error_objects_int_System_object_34 {
void atexit_std_Error_objects_int_System_object_35();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_35);
}
}   // namespace ns_init_std_Error_objects_int_System_object_34

// @f4 0x142b43e40
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_34 {
extern uint64_t std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_34()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_34

// @f4 0x142b43e50
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_34 {
extern uint64_t std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_34()
{
    std_num_put_id_wchar_t = 0;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_34

// @f4 0x142b43e60
namespace ns_init_std_Error_objects_int_Generic_object_31 {
void atexit_std_Error_objects_int_Generic_object_31();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_31);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_31

// @f4 0x142b43e70
namespace ns_init_std_Error_objects_int_Iostream_object_31 {
void atexit_std_Error_objects_int_Iostream_object_31();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_31);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_31

// @f4 0x142b43e80
namespace ns_init_std_Error_objects_int_System_object_35 {
void atexit_std_Error_objects_int_System_object_36();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_36);
}
}   // namespace ns_init_std_Error_objects_int_System_object_35

// @f4 0x142b43e90
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_35 {
extern uint64_t std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_35()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_35

// @f4 0x142b43ea0
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_35 {
extern uint64_t std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_35()
{
    std_num_put_id_wchar_t = 0;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_35

// @f4 0x142b43eb0
namespace ns_init_std_Error_objects_int_Generic_object_32 {
void atexit_std_Error_objects_int_Generic_object_32();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_32);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_32

// @f4 0x142b43ec0
namespace ns_init_std_Error_objects_int_Iostream_object_32 {
void atexit_std_Error_objects_int_Iostream_object_32();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_32);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_32

// @f4 0x142b43ed0
namespace ns_init_std_Error_objects_int_System_object_36 {
void atexit_std_Error_objects_int_System_object_37();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_37);
}
}   // namespace ns_init_std_Error_objects_int_System_object_36

// @f4 0x142b43ee0
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_36 {
extern uint64_t std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_36()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_36

// @f4 0x142b43ef0
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_36 {
extern uint64_t std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_36()
{
    std_num_put_id_wchar_t = 0;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_36

// @f4 0x142b43f00
namespace ns_init_std_Error_objects_int_Generic_object_33 {
void atexit_std_Error_objects_int_Generic_object_33();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_33);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_33

// @f4 0x142b43f10
namespace ns_init_std_Error_objects_int_Iostream_object_33 {
void atexit_std_Error_objects_int_Iostream_object_33();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_33);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_33

// @f4 0x142b43f20
namespace ns_init_std_Error_objects_int_System_object_37 {
void atexit_std_Error_objects_int_System_object_38();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_38);
}
}   // namespace ns_init_std_Error_objects_int_System_object_37

// @f4 0x142b43f30
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_37 {
extern uint64_t std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_37()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_37

// @f4 0x142b43f40
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_37 {
extern uint64_t std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_37()
{
    std_num_put_id_wchar_t = 0;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_37

// @f4 0x142b43f50
namespace ns_init_std_Error_objects_int_Generic_object_34 {
void atexit_std_Error_objects_int_Generic_object_34();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_34);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_34

// @f4 0x142b43f60
namespace ns_init_std_Error_objects_int_Iostream_object_34 {
void atexit_std_Error_objects_int_Iostream_object_34();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_34);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_34

// @f4 0x142b43f70
namespace ns_init_std_Error_objects_int_System_object_38 {
void atexit_std_Error_objects_int_System_object_39();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_39);
}
}   // namespace ns_init_std_Error_objects_int_System_object_38

// @f4 0x142b43f80
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_38 {
extern uint64_t std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_38()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_38

// @f4 0x142b43f90
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_38 {
extern uint64_t std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_38()
{
    std_num_put_id_wchar_t = 0;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_38

// @f4 0x142b43fa0
void atexit_std_Error_objects_int_Generic_object_35();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_35);
}

// @f4 0x142b43fb0
namespace ns_init_std_Error_objects_int_Iostream_object_35 {
void atexit_std_Error_objects_int_Iostream_object_35();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_35);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_35

// @f4 0x142b43fc0
namespace ns_init_std_Error_objects_int_System_object_39 {
void atexit_std_Error_objects_int_System_object_40();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_40);
}
}   // namespace ns_init_std_Error_objects_int_System_object_39

// @f4 0x142b43fd0
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_39 {
extern uint64_t std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_39()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_39

// @f4 0x142b43fe0
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_39 {
extern uint64_t std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_39()
{
    std_num_put_id_wchar_t = 0;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_39

// @f4 0x142b43ff0
namespace ns_init_std_Error_objects_int_Generic_object_36 {
void atexit_std_Error_objects_int_Generic_object_36();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_36);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_36

// @f4 0x142b44000
namespace ns_init_std_Error_objects_int_Iostream_object_36 {
void atexit_std_Error_objects_int_Iostream_object_36();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_36);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_36

// @f4 0x142b44010
namespace ns_init_std_Error_objects_int_System_object_40 {
void atexit_std_Error_objects_int_System_object_41();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_41);
}
}   // namespace ns_init_std_Error_objects_int_System_object_40

// @f4 0x142b44020
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_40 {
extern uint64_t std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_40()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_40

// @f4 0x142b44030
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_40 {
extern uint64_t std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_40()
{
    std_num_put_id_wchar_t = 0;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_40

// @f4 0x142b44040
namespace ns_init_std_Error_objects_int_Generic_object_37 {
void atexit_std_Error_objects_int_Generic_object_37();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_37);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_37

// @f4 0x142b44050
namespace ns_init_std_Error_objects_int_Iostream_object_37 {
void atexit_std_Error_objects_int_Iostream_object_37();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_37);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_37

// @f4 0x142b44060
namespace ns_init_std_Error_objects_int_System_object_41 {
void atexit_std_Error_objects_int_System_object_42();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_42);
}
}   // namespace ns_init_std_Error_objects_int_System_object_41

// @f4 0x142b44070
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_41 {
extern uint64_t std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_41()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_41

// @f4 0x142b44080
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_41 {
extern uint64_t std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_41()
{
    std_num_put_id_wchar_t = 0;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_41

// @f4 0x142b44090
namespace ns_init_std_Error_objects_int_Generic_object_38 {
void atexit_std_Error_objects_int_Generic_object_38();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_38);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_38

// @f4 0x142b440a0
namespace ns_init_std_Error_objects_int_Iostream_object_38 {
void atexit_std_Error_objects_int_Iostream_object_38();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_38);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_38

// @f4 0x142b440b0
namespace ns_init_std_Error_objects_int_System_object_42 {
void atexit_std_Error_objects_int_System_object_43();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_43);
}
}   // namespace ns_init_std_Error_objects_int_System_object_42

// @f4 0x142b440c0
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_42 {
extern uint64_t std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_42()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_42

// @f4 0x142b440d0
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_42 {
extern uint64_t std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_42()
{
    std_num_put_id_wchar_t = 0;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_42

// @f4 0x142b440e0
namespace ns_init_std_Error_objects_int_Generic_object_39 {
void atexit_std_Error_objects_int_Generic_object_39();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_39);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_39

// @f4 0x142b440f0
namespace ns_init_std_Error_objects_int_Iostream_object_39 {
void atexit_std_Error_objects_int_Iostream_object_39();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_39);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_39

// @f4 0x142b44100
namespace ns_init_std_Error_objects_int_System_object_43 {
void atexit_std_Error_objects_int_System_object_44();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_44);
}
}   // namespace ns_init_std_Error_objects_int_System_object_43

// @f4 0x142b44110
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_43 {
extern uint64_t std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_43()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_43

// @f4 0x142b44120
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_43 {
extern uint64_t std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_43()
{
    std_num_put_id_wchar_t = 0;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_43

// @f4 0x142b44130
namespace ns_init_std_Error_objects_int_Generic_object_40 {
void atexit_std_Error_objects_int_Generic_object_40();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_40);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_40

// @f4 0x142b44140
namespace ns_init_std_Error_objects_int_Iostream_object_40 {
void atexit_std_Error_objects_int_Iostream_object_40();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_40);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_40

// @f4 0x142b44150
namespace ns_init_std_Error_objects_int_System_object_44 {
void atexit_std_Error_objects_int_System_object_45();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_45);
}
}   // namespace ns_init_std_Error_objects_int_System_object_44

// @f4 0x142b44160
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_44 {
extern uint64_t std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_44()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_44

// @f4 0x142b44170
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_44 {
extern void* std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_44()
{
    std_num_put_id_wchar_t = 0;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_44

// @f4 0x142b44180
namespace ns_init_std_Error_objects_int_Generic_object_41 {
void atexit_std_Error_objects_int_Generic_object_41();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_41);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_41

// @f4 0x142b44190
namespace ns_init_std_Error_objects_int_Iostream_object_41 {
void atexit_std_Error_objects_int_Iostream_object_41();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_41);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_41

// @f4 0x142b441a0
namespace ns_init_std_Error_objects_int_System_object_45 {
void atexit_std_Error_objects_int_System_object_46();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_46);
}
}   // namespace ns_init_std_Error_objects_int_System_object_45

// @f4 0x142b441b0
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_45 {
extern void* std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_45()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_45

// @f4 0x142b441c0
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_45 {
extern void* std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_45()
{
    std_num_put_id_wchar_t = 0;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_45

// @f4 0x142b441d0
namespace ns_init_std_Error_objects_int_Generic_object_42 {
void atexit_std_Error_objects_int_Generic_object_42();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_42);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_42

// @f4 0x142b441e0
namespace ns_init_std_Error_objects_int_Iostream_object_42 {
void atexit_std_Error_objects_int_Iostream_object_42();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_42);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_42

// @f4 0x142b441f0
namespace ns_init_std_Error_objects_int_System_object_46 {
void atexit_std_Error_objects_int_System_object_47();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_47);
}
}   // namespace ns_init_std_Error_objects_int_System_object_46

// @f4 0x142b44200
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_46 {
extern void* std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_46()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_46

// @f4 0x142b44210
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_46 {
extern void* std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_46()
{
    std_num_put_id_wchar_t = 0;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_46

// @f4 0x142b44220
namespace ns_init_std_Error_objects_int_Generic_object_43 {
void atexit_std_Error_objects_int_Generic_object_43();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_43);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_43

// @f4 0x142b44230
namespace ns_init_std_Error_objects_int_Iostream_object_43 {
void atexit_std_Error_objects_int_Iostream_object_43();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_43);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_43

// @f4 0x142b44240
namespace ns_init_std_Error_objects_int_System_object_47 {
void atexit_std_Error_objects_int_System_object_48();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_48);
}
}   // namespace ns_init_std_Error_objects_int_System_object_47

// @f4 0x142b44250
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_47 {
extern void* std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_47()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_47

// @f4 0x142b44260
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_47 {
extern void* std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_47()
{
    std_num_put_id_wchar_t = 0;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_47

// @f4 0x142b44270
namespace ns_init_std_Error_objects_int_Generic_object_44 {
void atexit_std_Error_objects_int_Generic_object_44();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_44);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_44

// @f4 0x142b44280
namespace ns_init_std_Error_objects_int_Iostream_object_44 {
void atexit_std_Error_objects_int_Iostream_object_44();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_44);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_44

// @f4 0x142b44290
namespace ns_init_std_Error_objects_int_System_object_48 {
void atexit_std_Error_objects_int_System_object_49();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_49);
}
}   // namespace ns_init_std_Error_objects_int_System_object_48

// @f4 0x142b442a0
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_48 {
extern void* std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_48()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_48

// @f4 0x142b442b0
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_48 {
extern void* std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_48()
{
    std_num_put_id_wchar_t = 0;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_48

// @f4 0x142b442c0
namespace ns_init_std_Error_objects_int_Generic_object_45 {
void atexit_std_Error_objects_int_Generic_object_45();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_45);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_45

// @f4 0x142b442d0
namespace ns_init_std_Error_objects_int_Iostream_object_45 {
void atexit_std_Error_objects_int_Iostream_object_45();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_45);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_45

// @f4 0x142b442e0
namespace ns_init_std_Error_objects_int_System_object_49 {
void atexit_std_Error_objects_int_System_object_50();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_50);
}
}   // namespace ns_init_std_Error_objects_int_System_object_49

// @f4 0x142b442f0
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_49 {
extern void* std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_49()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_49

// @f4 0x142b44300
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_49 {
extern void* std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_49()
{
    std_num_put_id_wchar_t = 0;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_49

// @f4 0x142b44310
namespace ns_init_std_Error_objects_int_Generic_object_46 {
void atexit_std_Error_objects_int_Generic_object_46();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_46);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_46

// @f4 0x142b44320
namespace ns_init_std_Error_objects_int_Iostream_object_46 {
void atexit_std_Error_objects_int_Iostream_object_46();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_46);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_46

// @f4 0x142b44330
namespace ns_init_std_Error_objects_int_System_object_50 {
void atexit_std_Error_objects_int_System_object_51();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_51);
}
}   // namespace ns_init_std_Error_objects_int_System_object_50

// @f4 0x142b44340
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_50 {
extern void* std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_50()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_50

// @f4 0x142b44350
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_50 {
extern void* std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_50()
{
    std_num_put_id_wchar_t = 0;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_50

// @f4 0x142b44360
namespace ns_init_std_Error_objects_int_Generic_object_47 {
void atexit_std_Error_objects_int_Generic_object_47();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_47);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_47

// @f4 0x142b44370
namespace ns_init_std_Error_objects_int_Iostream_object_47 {
void atexit_std_Error_objects_int_Iostream_object_47();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_47);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_47

// @f4 0x142b44380
namespace ns_init_std_Error_objects_int_System_object_51 {
void atexit_std_Error_objects_int_System_object_52();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_52);
}
}   // namespace ns_init_std_Error_objects_int_System_object_51

// @f4 0x142b44390
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_51 {
extern void* std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_51()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_51

// @f4 0x142b443a0
extern void* std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_51()
{
    std_num_put_id_wchar_t = 0;
}

// @f4 0x142b443b0
namespace ns_init_std_Error_objects_int_Generic_object_48 {
void atexit_std_Error_objects_int_Generic_object_48();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_48);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_48

// @f4 0x142b443c0
namespace ns_init_std_Error_objects_int_Iostream_object_48 {
void atexit_std_Error_objects_int_Iostream_object_48();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_48);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_48

// @f4 0x142b443d0
namespace ns_init_std_Error_objects_int_System_object_52 {
void atexit_std_Error_objects_int_System_object_53();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_53);
}
}   // namespace ns_init_std_Error_objects_int_System_object_52

// @f4 0x142b443e0
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_52 {
extern void* std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_52()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_52

// @f4 0x142b443f0
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_52 {
extern void* std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_52()
{
    std_num_put_id_wchar_t = 0;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_52

// @f4 0x142b44400
namespace ns_init_std_Error_objects_int_Generic_object_49 {
void atexit_std_Error_objects_int_Generic_object_49();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_49);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_49

// @f4 0x142b44410
namespace ns_init_std_Error_objects_int_Iostream_object_49 {
void atexit_std_Error_objects_int_Iostream_object_49();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_49);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_49

// @f4 0x142b44420
namespace ns_init_std_Error_objects_int_System_object_53 {
void atexit_std_Error_objects_int_System_object_54();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_54);
}
}   // namespace ns_init_std_Error_objects_int_System_object_53

// @f4 0x142b44430
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_53 {
extern void* std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_53()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_53

// @f4 0x142b44440
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_53 {
extern void* std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_53()
{
    std_num_put_id_wchar_t = 0;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_53

// @f4 0x142b44450
namespace ns_init_std_Error_objects_int_Generic_object_50 {
void atexit_std_Error_objects_int_Generic_object_50();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_50);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_50

// @f4 0x142b44460
namespace ns_init_std_Error_objects_int_Iostream_object_50 {
void atexit_std_Error_objects_int_Iostream_object_50();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_50);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_50

// @f4 0x142b44470
namespace ns_init_std_Error_objects_int_System_object_54 {
void atexit_std_Error_objects_int_System_object_55();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_55);
}
}   // namespace ns_init_std_Error_objects_int_System_object_54

// @f4 0x142b44480
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_54 {
extern void* std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_54()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_54

// @f4 0x142b44490
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_54 {
extern void* std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_54()
{
    std_num_put_id_wchar_t = 0;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_54

// @f4 0x142b444a0
namespace ns_init_std_Error_objects_int_Generic_object_51 {
void atexit_std_Error_objects_int_Generic_object_51();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_51);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_51

// @f4 0x142b444b0
namespace ns_init_std_Error_objects_int_Iostream_object_51 {
void atexit_std_Error_objects_int_Iostream_object_51();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_51);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_51

// @f4 0x142b444c0
namespace ns_init_std_Error_objects_int_System_object_55 {
void atexit_std_Error_objects_int_System_object_56();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_56);
}
}   // namespace ns_init_std_Error_objects_int_System_object_55

// @f4 0x142b444d0
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_55 {
extern void* std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_55()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_55

// @f4 0x142b444e0
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_55 {
extern void* std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_55()
{
    std_num_put_id_wchar_t = 0;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_55

// @f4 0x142b444f0
namespace ns_init_std_Error_objects_int_Generic_object_52 {
void atexit_std_Error_objects_int_Generic_object_52();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_52);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_52

// @f4 0x142b44500
namespace ns_init_std_Error_objects_int_Iostream_object_52 {
void atexit_std_Error_objects_int_Iostream_object_52();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_52);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_52

// @f4 0x142b44510
namespace ns_init_std_Error_objects_int_System_object_56 {
void atexit_std_Error_objects_int_System_object_57();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_57);
}
}   // namespace ns_init_std_Error_objects_int_System_object_56

// @f4 0x142b44520
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_56 {
extern void* std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_56()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_56

// @f4 0x142b44530
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_56 {
extern void* std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_56()
{
    std_num_put_id_wchar_t = 0;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_56

// @f4 0x142b44540
namespace ns_init_std_Error_objects_int_Generic_object_53 {
void atexit_std_Error_objects_int_Generic_object_53();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_53);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_53

// @f4 0x142b44550
namespace ns_init_std_Error_objects_int_Iostream_object_53 {
void atexit_std_Error_objects_int_Iostream_object_53();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_53);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_53

// @f4 0x142b44560
namespace ns_init_std_Error_objects_int_System_object_57 {
void atexit_std_Error_objects_int_System_object_58();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_58);
}
}   // namespace ns_init_std_Error_objects_int_System_object_57

// @f4 0x142b44570
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_57 {
extern void* std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_57()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_57

// @f4 0x142b44580
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_57 {
extern void* std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_57()
{
    std_num_put_id_wchar_t = 0;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_57

// @f4 0x142b44590
namespace ns_init_std_Error_objects_int_Generic_object_54 {
void atexit_std_Error_objects_int_Generic_object_54();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_54);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_54

// @f4 0x142b445a0
namespace ns_init_std_Error_objects_int_Iostream_object_54 {
void atexit_std_Error_objects_int_Iostream_object_54();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_54);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_54

// @f4 0x142b445b0
namespace ns_init_std_Error_objects_int_System_object_58 {
void atexit_std_Error_objects_int_System_object_59();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_59);
}
}   // namespace ns_init_std_Error_objects_int_System_object_58

// @f4 0x142b445c0
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_58 {
extern void* std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_58()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_58

// @f4 0x142b445d0
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_58 {
extern void* std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_58()
{
    std_num_put_id_wchar_t = 0;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_58

// @f4 0x142b445e0
namespace ns_init_std_Error_objects_int_Generic_object_55 {
void atexit_std_Error_objects_int_Generic_object_55();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_55);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_55

// @f4 0x142b445f0
namespace ns_init_std_Error_objects_int_Iostream_object_55 {
void atexit_std_Error_objects_int_Iostream_object_55();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_55);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_55

// @f4 0x142b44600
namespace ns_init_std_Error_objects_int_System_object_59 {
void atexit_std_Error_objects_int_System_object_60();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_60);
}
}   // namespace ns_init_std_Error_objects_int_System_object_59

// @f4 0x142b44610
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_59 {
extern void* std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_59()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_59

// @f4 0x142b44620
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_59 {
extern void* std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_59()
{
    std_num_put_id_wchar_t = 0;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_59

// @f4 0x142b44630
namespace ns_init_std_Error_objects_int_Generic_object_56 {
void atexit_std_Error_objects_int_Generic_object_56();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_56);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_56

// @f4 0x142b44640
namespace ns_init_std_Error_objects_int_Iostream_object_56 {
void atexit_std_Error_objects_int_Iostream_object_56();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_56);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_56

// @f4 0x142b44650
namespace ns_init_std_Error_objects_int_System_object_60 {
void atexit_std_Error_objects_int_System_object_61();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_61);
}
}   // namespace ns_init_std_Error_objects_int_System_object_60

// @f4 0x142b44660
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_60 {
extern void* std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_60()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_60

// @f4 0x142b44670
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_60 {
extern void* std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_60()
{
    std_num_put_id_wchar_t = 0;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_60

// @f4 0x142b44680
namespace ns_init_std_Error_objects_int_Generic_object_57 {
void atexit_std_Error_objects_int_Generic_object_57();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_57);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_57

// @f4 0x142b44690
namespace ns_init_std_Error_objects_int_Iostream_object_57 {
void atexit_std_Error_objects_int_Iostream_object_57();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_57);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_57

// @f4 0x142b446a0
namespace ns_init_std_Error_objects_int_System_object_61 {
void atexit_std_Error_objects_int_System_object_62();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_62);
}
}   // namespace ns_init_std_Error_objects_int_System_object_61

// @f4 0x142b446b0
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_61 {
extern void* std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_61()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_61

// @f4 0x142b446c0
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_61 {
extern void* std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_61()
{
    std_num_put_id_wchar_t = 0;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_61

// @f4 0x142b446d0
namespace ns_init_std_Error_objects_int_Generic_object_58 {
void atexit_std_Error_objects_int_Generic_object_58();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_58);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_58

// @f4 0x142b446e0
namespace ns_init_std_Error_objects_int_Iostream_object_58 {
void atexit_std_Error_objects_int_Iostream_object_58();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_58);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_58

// @f4 0x142b446f0
namespace ns_init_std_Error_objects_int_System_object_62 {
void atexit_std_Error_objects_int_System_object_63();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_63);
}
}   // namespace ns_init_std_Error_objects_int_System_object_62

// @f4 0x142b44700
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_62 {
extern void* std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_62()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_62

// @f4 0x142b44710
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_62 {
extern void* std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_62()
{
    std_num_put_id_wchar_t = 0;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_62

// @f4 0x142b44720
namespace ns_init_std_Error_objects_int_Generic_object_59 {
void atexit_std_Error_objects_int_Generic_object_59();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_59);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_59

// @f4 0x142b44730
namespace ns_init_std_Error_objects_int_Iostream_object_59 {
void atexit_std_Error_objects_int_Iostream_object_59();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_59);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_59

// @f4 0x142b44740
namespace ns_init_std_Error_objects_int_System_object_63 {
void atexit_std_Error_objects_int_System_object_64();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_64);
}
}   // namespace ns_init_std_Error_objects_int_System_object_63

// @f4 0x142b44750
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_63 {
extern void* std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_63()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_63

// @f4 0x142b44760
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_63 {
extern void* std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_63()
{
    std_num_put_id_wchar_t = 0;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_63

// @f4 0x142b44770
namespace ns_init_std_Error_objects_int_Generic_object_60 {
void atexit_std_Error_objects_int_Generic_object_60();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_60);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_60

// @f4 0x142b44780
namespace ns_init_std_Error_objects_int_Iostream_object_60 {
void atexit_std_Error_objects_int_Iostream_object_60();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_60);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_60

// @f4 0x142b44790
namespace ns_init_std_Error_objects_int_System_object_64 {
void atexit_std_Error_objects_int_System_object_65();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_65);
}
}   // namespace ns_init_std_Error_objects_int_System_object_64

// @f4 0x142b447a0
extern void* std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_64()
{
    std_num_put_id_char = 0;
}

// @f4 0x142b447b0
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_64 {
extern void* std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_64()
{
    std_num_put_id_wchar_t = 0;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_64

// @f4 0x142b447c0
namespace ns_init_std_Error_objects_int_Generic_object_61 {
void atexit_std_Error_objects_int_Generic_object_61();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_61);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_61

// @f4 0x142b447d0
namespace ns_init_std_Error_objects_int_Iostream_object_61 {
void atexit_std_Error_objects_int_Iostream_object_61();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_61);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_61

// @f4 0x142b447e0
namespace ns_init_std_Error_objects_int_System_object_65 {
void atexit_std_Error_objects_int_System_object_66();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_66);
}
}   // namespace ns_init_std_Error_objects_int_System_object_65

// @f4 0x142b447f0
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_65 {
extern void* std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_65()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_65

// @f4 0x142b44800
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_65 {
extern void* std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_65()
{
    std_num_put_id_wchar_t = 0;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_65

// @f4 0x142b44810
namespace ns_init_std_Error_objects_int_Generic_object_62 {
void atexit_std_Error_objects_int_Generic_object_62();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_62);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_62

// @f4 0x142b44820
namespace ns_init_std_Error_objects_int_Iostream_object_62 {
void atexit_std_Error_objects_int_Iostream_object_62();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_62);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_62

// @f4 0x142b44830
namespace ns_init_std_Error_objects_int_System_object_66 {
void atexit_std_Error_objects_int_System_object_67();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_67);
}
}   // namespace ns_init_std_Error_objects_int_System_object_66

// @f4 0x142b44840
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_66 {
extern void* std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_66()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_66

// @f4 0x142b44850
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_66 {
extern void* std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_66()
{
    std_num_put_id_wchar_t = 0;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_66

// @f4 0x142b44860
namespace ns_init_std_Error_objects_int_Generic_object_63 {
void atexit_std_Error_objects_int_Generic_object_63();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_63);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_63

// @f4 0x142b44870
namespace ns_init_std_Error_objects_int_Iostream_object_63 {
void atexit_std_Error_objects_int_Iostream_object_63();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_63);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_63

// @f4 0x142b44880
namespace ns_init_std_Error_objects_int_System_object_67 {
void atexit_std_Error_objects_int_System_object_68();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_68);
}
}   // namespace ns_init_std_Error_objects_int_System_object_67

// @f4 0x142b44890
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_67 {
extern void* std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_67()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_67

// @f4 0x142b448a0
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_67 {
extern void* std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_67()
{
    std_num_put_id_wchar_t = 0;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_67

// @f4 0x142b448b0
namespace ns_init_std_Error_objects_int_Generic_object_64 {
void atexit_std_Error_objects_int_Generic_object_64();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_64);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_64

// @f4 0x142b448c0
namespace ns_init_std_Error_objects_int_Iostream_object_64 {
void atexit_std_Error_objects_int_Iostream_object_64();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_64);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_64

// @f4 0x142b448d0
namespace ns_init_std_Error_objects_int_System_object_68 {
void atexit_std_Error_objects_int_System_object_69();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_69);
}
}   // namespace ns_init_std_Error_objects_int_System_object_68

// @f4 0x142b448e0
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_68 {
extern void* std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_68()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_68

// @f4 0x142b448f0
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_68 {
extern void* std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_68()
{
    std_num_put_id_wchar_t = 0;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_68

// @f4 0x142b44900
namespace ns_init_std_Error_objects_int_Generic_object_65 {
void atexit_std_Error_objects_int_Generic_object_65();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_65);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_65

// @f4 0x142b44910
namespace ns_init_std_Error_objects_int_Iostream_object_65 {
void atexit_std_Error_objects_int_Iostream_object_65();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_65);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_65

// @f4 0x142b44920
namespace ns_init_std_Error_objects_int_System_object_69 {
void atexit_std_Error_objects_int_System_object_70();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_70);
}
}   // namespace ns_init_std_Error_objects_int_System_object_69

// @f4 0x142b44930
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_69 {
extern void* std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_69()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_69

// @f4 0x142b44940
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_69 {
extern void* std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_69()
{
    std_num_put_id_wchar_t = 0;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_69

// @f4 0x142b44950
namespace ns_init_std_Error_objects_int_Generic_object_66 {
void atexit_std_Error_objects_int_Generic_object_66();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_66);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_66

// @f4 0x142b44960
namespace ns_init_std_Error_objects_int_Iostream_object_66 {
void atexit_std_Error_objects_int_Iostream_object_66();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_66);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_66

// @f4 0x142b44970
namespace ns_init_std_Error_objects_int_System_object_70 {
void atexit_std_Error_objects_int_System_object_71();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_71);
}
}   // namespace ns_init_std_Error_objects_int_System_object_70

// @f4 0x142b44980
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_70 {
extern void* std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_70()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_70

// @f4 0x142b44990
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_70 {
extern void* std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_70()
{
    std_num_put_id_wchar_t = 0;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_70

// @f4 0x142b449a0
namespace ns_init_std_Error_objects_int_Generic_object_67 {
void atexit_std_Error_objects_int_Generic_object_67();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_67);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_67

// @f4 0x142b449b0
namespace ns_init_std_Error_objects_int_Iostream_object_67 {
void atexit_std_Error_objects_int_Iostream_object_67();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_67);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_67

// @f4 0x142b449c0
namespace ns_init_std_Error_objects_int_System_object_71 {
void atexit_std_Error_objects_int_System_object_72();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_72);
}
}   // namespace ns_init_std_Error_objects_int_System_object_71

// @f4 0x142b449d0
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_71 {
extern void* std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_71()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_71

// @f4 0x142b449e0
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_71 {
extern void* std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_71()
{
    std_num_put_id_wchar_t = 0;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_71

// @f4 0x142b449f0
namespace ns_init_std_Error_objects_int_Generic_object_68 {
void atexit_std_Error_objects_int_Generic_object_68();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_68);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_68

// @f4 0x142b44a00
namespace ns_init_std_Error_objects_int_Iostream_object_68 {
void atexit_std_Error_objects_int_Iostream_object_68();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_68);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_68

// @f4 0x142b44a10
namespace ns_init_std_Error_objects_int_System_object_72 {
void atexit_std_Error_objects_int_System_object_73();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_73);
}
}   // namespace ns_init_std_Error_objects_int_System_object_72

// @f4 0x142b44a20
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_72 {
extern void* std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_72()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_72

// @f4 0x142b44a30
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_72 {
extern void* std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_72()
{
    std_num_put_id_wchar_t = 0;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_72

// @f4 0x142b44a40
namespace ns_init_std_Error_objects_int_Generic_object_69 {
void atexit_std_Error_objects_int_Generic_object_69();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_69);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_69

// @f4 0x142b44a50
namespace ns_init_std_Error_objects_int_Iostream_object_69 {
void atexit_std_Error_objects_int_Iostream_object_69();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_69);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_69

// @f4 0x142b44a60
namespace ns_init_std_Error_objects_int_System_object_73 {
void atexit_std_Error_objects_int_System_object_74();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_74);
}
}   // namespace ns_init_std_Error_objects_int_System_object_73

// @f4 0x142b44a70
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_73 {
extern void* std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_73()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_73

// @f4 0x142b44a80
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_73 {
extern uint64_t std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_73()
{
    std_num_put_id_wchar_t = 0;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_73

// @f4 0x142b44a90
namespace ns_init_std_Error_objects_int_Generic_object_70 {
void atexit_std_Error_objects_int_Generic_object_70();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_70);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_70

// @f4 0x142b44aa0
namespace ns_init_std_Error_objects_int_Iostream_object_70 {
void atexit_std_Error_objects_int_Iostream_object_70();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_70);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_70

// @f4 0x142b44ab0
namespace ns_init_std_Error_objects_int_System_object_74 {
void atexit_std_Error_objects_int_System_object_75();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_75);
}
}   // namespace ns_init_std_Error_objects_int_System_object_74

// @f4 0x142b44ac0
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_74 {
extern uint64_t std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_74()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_74

// @f4 0x142b44ad0
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_74 {
extern uint64_t std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_74()
{
    std_num_put_id_wchar_t = 0;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_74

// @f4 0x142b44ae0
namespace ns_init_std_Error_objects_int_Generic_object_71 {
void atexit_std_Error_objects_int_Generic_object_71();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_71);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_71

// @f4 0x142b44af0
namespace ns_init_std_Error_objects_int_Iostream_object_71 {
void atexit_std_Error_objects_int_Iostream_object_71();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_71);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_71

// @f4 0x142b44b00
namespace ns_init_std_Error_objects_int_System_object_75 {
void atexit_std_Error_objects_int_System_object_76();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_76);
}
}   // namespace ns_init_std_Error_objects_int_System_object_75

// @f4 0x142b44b10
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_75 {
extern uint64_t std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_75()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_75

// @f4 0x142b44b20
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_75 {
extern uint64_t std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_75()
{
    std_num_put_id_wchar_t = 0;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_75

// @f4 0x142b44b30
namespace ns_init_std_Error_objects_int_Generic_object_72 {
void atexit_std_Error_objects_int_Generic_object_72();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_72);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_72

// @f4 0x142b44b40
namespace ns_init_std_Error_objects_int_Iostream_object_72 {
void atexit_std_Error_objects_int_Iostream_object_72();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_72);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_72

// @f4 0x142b44b50
namespace ns_init_std_Error_objects_int_System_object_76 {
void atexit_std_Error_objects_int_System_object_77();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_77);
}
}   // namespace ns_init_std_Error_objects_int_System_object_76

// @f4 0x142b44b60
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_76 {
extern uint64_t std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_76()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_76

// @f4 0x142b44b70
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_76 {
extern uint64_t std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_76()
{
    std_num_put_id_wchar_t = 0;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_76

// @f4 0x142b44b80
namespace ns_init_std_Error_objects_int_Generic_object_73 {
void atexit_std_Error_objects_int_Generic_object_73();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_73);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_73

// @f4 0x142b44b90
namespace ns_init_std_Error_objects_int_Iostream_object_73 {
void atexit_std_Error_objects_int_Iostream_object_73();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_73);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_73

// @f4 0x142b44ba0
void atexit_std_Error_objects_int_System_object_78();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_78);
}

// @f4 0x142b44bb0
namespace ns_init_std_Error_objects_int_Generic_object_74 {
void atexit_std_Error_objects_int_Generic_object_74();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_74);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_74

// @f4 0x142b44bc0
namespace ns_init_std_Error_objects_int_Iostream_object_74 {
void atexit_std_Error_objects_int_Iostream_object_74();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_74);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_74

// @f4 0x142b44bd0
namespace ns_init_std_Error_objects_int_System_object_78 {
void atexit_std_Error_objects_int_System_object_79();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_79);
}
}   // namespace ns_init_std_Error_objects_int_System_object_78

// @f4 0x142b44be0
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_77 {
extern uint64_t std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_77()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_77

// @f4 0x142b44bf0
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_77 {
extern uint64_t std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_77()
{
    std_num_put_id_wchar_t = 0;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_77

// @f4 0x142b44c00
namespace ns_init_std_Error_objects_int_Generic_object_75 {
void atexit_std_Error_objects_int_Generic_object_75();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_75);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_75

// @f4 0x142b44c10
namespace ns_init_std_Error_objects_int_Iostream_object_75 {
void atexit_std_Error_objects_int_Iostream_object_75();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_75);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_75

// @f4 0x142b44c20
namespace ns_init_std_Error_objects_int_System_object_79 {
void atexit_std_Error_objects_int_System_object_80();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_80);
}
}   // namespace ns_init_std_Error_objects_int_System_object_79

// @f4 0x142b44c30
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_78 {
extern uint64_t std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_78()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_78

// @f4 0x142b44c40
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_78 {
extern uint64_t std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_78()
{
    std_num_put_id_wchar_t = 0;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_78

// @f4 0x142b44c50
namespace ns_init_std_Error_objects_int_Generic_object_76 {
void atexit_std_Error_objects_int_Generic_object_76();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_76);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_76

// @f4 0x142b44c60
namespace ns_init_std_Error_objects_int_Iostream_object_76 {
void atexit_std_Error_objects_int_Iostream_object_76();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_76);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_76

// @f4 0x142b44c70
namespace ns_init_std_Error_objects_int_System_object_80 {
void atexit_std_Error_objects_int_System_object_81();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_81);
}
}   // namespace ns_init_std_Error_objects_int_System_object_80

// @f4 0x142b44c80
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_79 {
extern uint64_t std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_79()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_79

// @f4 0x142b44c90
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_79 {
extern uint64_t std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_79()
{
    std_num_put_id_wchar_t = 0;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_79

// @f4 0x142b44ca0
namespace ns_init_std_Error_objects_int_Generic_object_77 {
void atexit_std_Error_objects_int_Generic_object_77();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_77);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_77

// @f4 0x142b44cb0
namespace ns_init_std_Error_objects_int_Iostream_object_77 {
void atexit_std_Error_objects_int_Iostream_object_77();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_77);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_77

// @f4 0x142b44cc0
namespace ns_init_std_Error_objects_int_System_object_81 {
void atexit_std_Error_objects_int_System_object_82();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_82);
}
}   // namespace ns_init_std_Error_objects_int_System_object_81

// @f4 0x142b44cd0
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_80 {
extern uint64_t std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_80()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_80

// @f4 0x142b44ce0
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_80 {
extern uint64_t std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_80()
{
    std_num_put_id_wchar_t = 0;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_80

// @f4 0x142b44cf0
namespace ns_init_std_Error_objects_int_Generic_object_78 {
void atexit_std_Error_objects_int_Generic_object_78();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_78);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_78

// @f4 0x142b44d00
namespace ns_init_std_Error_objects_int_Iostream_object_78 {
void atexit_std_Error_objects_int_Iostream_object_78();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_78);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_78

// @f4 0x142b44d10
namespace ns_init_std_Error_objects_int_System_object_82 {
void atexit_std_Error_objects_int_System_object_83();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_83);
}
}   // namespace ns_init_std_Error_objects_int_System_object_82

// @f4 0x142b44d20
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_81 {
extern uint64_t std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_81()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_81

// @f4 0x142b44d30
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_81 {
extern uint64_t std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_81()
{
    std_num_put_id_wchar_t = 0;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_81

// @f4 0x142b44d40
namespace ns_init_std_Error_objects_int_Generic_object_79 {
void atexit_std_Error_objects_int_Generic_object_79();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_79);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_79

// @f4 0x142b44d50
namespace ns_init_std_Error_objects_int_Iostream_object_79 {
void atexit_std_Error_objects_int_Iostream_object_79();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_79);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_79

// @f4 0x142b44d60
namespace ns_init_std_Error_objects_int_System_object_83 {
void atexit_std_Error_objects_int_System_object_84();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_84);
}
}   // namespace ns_init_std_Error_objects_int_System_object_83

// @f4 0x142b44d70
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_82 {
extern uint64_t std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_82()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_82

// @f4 0x142b44d80
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_82 {
extern uint64_t std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_82()
{
    std_num_put_id_wchar_t = 0;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_82

// @f4 0x142b44d90
namespace ns_init_std_Error_objects_int_Generic_object_80 {
void atexit_std_Error_objects_int_Generic_object_80();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_80);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_80

// @f4 0x142b44da0
namespace ns_init_std_Error_objects_int_Iostream_object_80 {
void atexit_std_Error_objects_int_Iostream_object_80();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_80);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_80

// @f4 0x142b44db0
namespace ns_init_std_Error_objects_int_System_object_84 {
void atexit_std_Error_objects_int_System_object_85();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_85);
}
}   // namespace ns_init_std_Error_objects_int_System_object_84

// @f4 0x142b44dc0
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_83 {
extern uint64_t std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_83()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_83

// @f4 0x142b44dd0
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_83 {
extern uint64_t std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_83() { std_num_put_id_wchar_t = 0; }
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_83

// @f4 0x142b44de0
namespace ns_init_std_Error_objects_int_Generic_object_81 {
void atexit_std_Error_objects_int_Generic_object_81();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_81);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_81

// @f4 0x142b44df0
namespace ns_init_std_Error_objects_int_Iostream_object_81 {
void atexit_std_Error_objects_int_Iostream_object_81();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_81);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_81
