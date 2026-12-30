// Functions of bsscript/BSScriptObjectBindPolicy in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <vector>
#include <stdint.h>
#include <string.h>
#include <new>
#include <stdarg.h>
#include <cstdint>
#include <cstdarg>
#include <stdlib.h>
#include <algorithm>
#include <thr/xtimec.h>
#include <random>
#include <stdexcept>
#include <windows.h>
#include <stdio.h>
#include <intrin.h>
#include <cstring>
#include <wchar.h>
#include <math.h>
#include <memory>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <utility>
#include <xutility>
#include <xmemory>
#include <type_traits>
#include <stddef.h>
#include <iterator>
#include "shared/Details.h"
#include "shared/NonscalarPtrIteratorTag.h"
#include "shared/Alloc.h"

// @f4 0x142674990
namespace ns_std_vector_Umove_JsonBuilder {
struct Tag
{
};
void std_Uninit_move_JsonBuilder(void* apA, void* apB, void* apC, Tag* apD, void* apE, Tag aTag);

void std_vector_Umove_JsonBuilder(void* apThis, void* apA, void* apB, void* apC)
{
	Tag kTag;
	std_Uninit_move_JsonBuilder(apA, apB, apC, &kTag, 0, kTag);
}
}   // namespace ns_std_vector_Umove_JsonBuilder

// @f4 0x1426749d0
namespace ns_std_Uninit_move_JsonBuilder {
// addr: 0x1425e85f0
// src: Fallout copy helper

void* std_Uninit_move_JsonBuilder(const uint64_t* begin, const uint64_t* end, uint64_t* output)
{
    try {
        if (begin != end) {
            do {
                if (output != nullptr) {
                    *output = *begin;
                }
                output++;
                begin++;
            } while (begin != end);
        }
    } catch (...) {
        throw;
    }
    return output;
}
}   // namespace ns_std_Uninit_move_JsonBuilder

// @f4 0x142674a10
namespace ns_std_Uninitialized_move_JsonBuilder {
struct Entry;
struct EntryAllocator;
struct ElementwiseCopy {};

Entry** std_Uninit_move_JsonBuilder(Entry* const* first, Entry* const* last, Entry** destination,
                      EntryAllocator& allocator, Entry** iteratorTag, ElementwiseCopy category);

Entry** std_Uninitialized_move_JsonBuilder(Entry* const* first, Entry* const* last, Entry** destination,
                      EntryAllocator& allocator)
{
    ElementwiseCopy category;
    return std_Uninit_move_JsonBuilder(first, last, destination, allocator, 0, category);
}
}   // namespace ns_std_Uninitialized_move_JsonBuilder

// @f4 0x142676490
namespace ns_std_vector_Reallocate_JsonBuilder {
// std::vector<8-byte bnet element, bnet allocator>::_Reallocate
struct Elem { void* p; };
typedef Elem StatusEntry;

extern void* (*bnet_impl_Memory_s_allocator)(unsigned __int64 auiSize); // bnet allocate
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* apMem);              // bnet free

struct Alloc
{
    StatusEntry* allocate(unsigned __int64 _Count) { return (StatusEntry*)bnet_impl_Memory_s_allocator(_Count * sizeof(StatusEntry)); }
    void deallocate(StatusEntry* _Ptr, unsigned __int64) { bnet_impl_detail_ToValue_ctor_helper(_Ptr); }
};
struct NonscalarTag {};
inline NonscalarTag Ptr_cat(StatusEntry*, StatusEntry*)
{
    NonscalarTag _Cat;
    return _Cat;
}

class StatusEntryVector;
StatusEntry* std_Uninit_move_JsonBuilder(StatusEntry* _First, StatusEntry* _Last, StatusEntry* _Dest, Alloc& _Al, StatusEntry* _Pval, NonscalarTag _Tag); // _Uninitialized_move
inline StatusEntry* Uninitialized_move(StatusEntry* _First, StatusEntry* _Last, StatusEntry* _Dest, Alloc& _Al)
{
    return std_Uninit_move_JsonBuilder(_First, _Last, _Dest, _Al, (StatusEntry*)0, Ptr_cat(_First, _Dest));
}

class StatusEntryVector
{
public:
    Alloc _Getal() const { return Alloc(); }
    unsigned __int64 size() const { return _Mylast - _Myfirst; }
    StatusEntry* _Umove(StatusEntry* _First, StatusEntry* _Last, StatusEntry* _Ptr)
    {
        return Uninitialized_move(_First, _Last, _Ptr, _Getal());
    }
    void std_vector_Reallocate_JsonBuilder(unsigned __int64 _Count); // _Reallocate

    StatusEntry* _Myfirst;
    StatusEntry* _Mylast;
    StatusEntry* _Myend;
};

void StatusEntryVector::std_vector_Reallocate_JsonBuilder(unsigned __int64 _Count)
{
    Alloc _Al = _Getal();
    StatusEntry* _Ptr = _Al.allocate(_Count);
    try
    {
        _Umove(_Myfirst, _Mylast, _Ptr);
    }
    catch (...)
    {
        _Al.deallocate(_Ptr, _Count);
        throw;
    }
    unsigned __int64 _Size = size();
    if (_Myfirst != 0)
    {
        _Al.deallocate(_Myfirst, _Myend - _Myfirst);
    }
    _Myend = _Ptr + _Count;
    _Mylast = _Ptr + _Size;
    _Myfirst = _Ptr;
}
}   // namespace ns_std_vector_Reallocate_JsonBuilder

// @f4 0x142676530
// Pointer vector: make room for count more elements (std::vector::_Reserve pattern), growing by half.

void std_vector_Reallocate_JsonBuilder(std::vector<void*>* vec, unsigned __int64 newCapacity);

void std_vector_Reserve_JsonBuilder(std::vector<void*>* vec, unsigned __int64 count)
{
    if ((unsigned __int64)(vec->_Myend - vec->_Mylast) < count)
    {
        if (vec->max_size() - vec->size() < count)
            std::_Xlength_error("vector<T> too long");
        unsigned __int64 needed = vec->size() + count;
        unsigned __int64 cap = vec->capacity();
        cap = vec->max_size() - cap / 2 < cap ? 0 : cap + cap / 2;
        if (cap < needed)
            cap = needed;
        std_vector_Reallocate_JsonBuilder(vec, cap);
    }
}

// @f4 0x1426765d0
// std_vector_Xlen_JsonBuilder: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void std_vector_Xlen_JsonBuilder()
{
    std::_Xlength_error("vector<T> too long");
}

// @f4 0x142676870
namespace ns_std_vector_push_back_JsonBuilder {
struct PointerVector {
    void** first;
    void** last;
    void** end;
};

void std_vector_Reserve_JsonBuilder(PointerVector* vector, size_t count);

// Appends a copy of an element, handling a source that lies inside the vector.
void std_vector_push_back_JsonBuilder(PointerVector* vector, void** value)
{
    if (value < vector->last && vector->first <= value) {
        size_t index = value - vector->first;
        if (vector->last == vector->end)
            std_vector_Reserve_JsonBuilder(vector, 1);
        void** slot = vector->last;
        if (slot)
            *slot = vector->first[index];
    } else {
        if (vector->last == vector->end)
            std_vector_Reserve_JsonBuilder(vector, 1);
        void** slot = vector->last;
        if (slot)
            *slot = *value;
    }
    ++vector->last;
}
}   // namespace ns_std_vector_push_back_JsonBuilder

// @f4 0x1426769a0
namespace ns_std_vector_reserve_JsonBuilder {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Vector {
    void** first;
    void** last;
    void** end;
};
void std_vector_Reallocate_JsonBuilder(Vector* vector, size_t count);

// Reserves room for count pointers.
void std_vector_reserve_JsonBuilder(Vector* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->first) < count) {
        if (count > 0x1FFFFFFFFFFFFFFF) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_JsonBuilder(vector, count);
    }
}
}   // namespace ns_std_vector_reserve_JsonBuilder

// @f4 0x14267d4b0
namespace ns_std_uniform_real_double_operator_call {
namespace std {
    __declspec(dllimport) unsigned int _Random_device();
}

extern "C" {
    extern const double real_41efffffffe00000;
    extern const double real_3ff0000000000000;
}

struct RandomRange {
    double minValue;
    double maxValue;
};

double std_uniform_real_double_operator_call(RandomRange* self)
{
    const unsigned int r = std::_Random_device();
    const double divisor = real_41efffffffe00000 - 0.0 + real_3ff0000000000000;
    return self->minValue + (self->maxValue - self->minValue) * (static_cast<double>(r) / divisor);
}
}   // namespace ns_std_uniform_real_double_operator_call

// @f4 0x14267d990
extern void* (*imp_memmove)(void* destination, const void* source, uint64_t count);

uint64_t* std_Copy_impl_wchar_t_wchar_t(uint64_t* sourceBegin, uint64_t* sourceEnd, uint64_t* destination)
{
    uint64_t count = sourceEnd - sourceBegin;
    imp_memmove(destination, sourceBegin, count * sizeof(uint64_t));
    return destination + count;
}

// @f4 0x14267d9d0
extern void* (*imp_memmove)(void* dest, const void* src, size_t n);

uint64_t* std_Copy_impl_wchar_t_wchar_t_Scalar_ptr_iterator_tag(uint64_t* first, uint64_t* last, uint64_t* dest)
{
    size_t count = last - first;
    imp_memmove(dest, first, count * sizeof(uint64_t));
    return dest + count;
}

// @f4 0x14267dab0
namespace ns_std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_Ucopy_wchar_t {
// The result block the callee fills in; this caller does not read it.
struct Result7dab0
{
	void* m_first;   // 00
	void* m_second;  // 08
};

// An empty tag passed by value.
struct Tag7dab0
{
};

int std_Uninit_copy_wchar_t_wchar_t_bnet_impl_StdAllocator_wchar_t_Nonscalar_ptr_iterator_tag(void* a_first, void* a_second, void* a_third, Result7dab0* a_result, Tag7dab0 a_tag);

// Drops its first argument and calls std_Uninit_copy_wchar_t_wchar_t_bnet_impl_StdAllocator_wchar_t_Nonscalar_ptr_iterator_tag with the other three, a local result block and a tag.
int std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_Ucopy_wchar_t(void* a_context, void* a_first, void* a_second, void* a_third)
{
	Result7dab0 result;
	return std_Uninit_copy_wchar_t_wchar_t_bnet_impl_StdAllocator_wchar_t_Nonscalar_ptr_iterator_tag(a_first, a_second, a_third, &result, Tag7dab0());
}
}   // namespace ns_std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_Ucopy_wchar_t

// @f4 0x14267dae0
// addr: 0x1425e85f0
// src: Fallout copy helper

void* std_Uninit_copy_wchar_t_wchar_t_bnet_impl_StdAllocator_wchar_t_Nonscalar_ptr_iterator_tag(const uint64_t* begin, const uint64_t* end, uint64_t* output)
{
    try {
        if (begin != end) {
            do {
                if (output != nullptr) {
                    *output = *begin;
                }
                output++;
                begin++;
            } while (begin != end);
        }
    } catch (...) {
        throw;
    }
    return output;
}

// @f4 0x14267db20
namespace ns_std_Uninit_copy_wchar_t_wchar_t_bnet_impl_StdAllocator_wchar_t_Scalar_ptr_iterator_tag {
struct Tag
{
};
void std_Uninit_copy_wchar_t_wchar_t_bnet_impl_StdAllocator_wchar_t_Nonscalar_ptr_iterator_tag(void* apA, void* apB, void* apC, void* apD, Tag aTag);

void std_Uninit_copy_wchar_t_wchar_t_bnet_impl_StdAllocator_wchar_t_Scalar_ptr_iterator_tag(void* apA, void* apB, void* apC, void* apD)
{
	std_Uninit_copy_wchar_t_wchar_t_bnet_impl_StdAllocator_wchar_t_Nonscalar_ptr_iterator_tag(apA, apB, apC, apD, Tag());
}
}   // namespace ns_std_Uninit_copy_wchar_t_wchar_t_bnet_impl_StdAllocator_wchar_t_Scalar_ptr_iterator_tag

// @f4 0x14267db40
namespace ns_std_Uninitialized_copy_wchar_t_bnet {
struct Tag
{
};
void std_Uninit_copy_wchar_t_wchar_t_bnet_impl_StdAllocator_wchar_t_Nonscalar_ptr_iterator_tag(void* apA, void* apB, void* apC, void* apD, Tag aTag);

void std_Uninitialized_copy_wchar_t_bnet(void* apA, void* apB, void* apC, void* apD)
{
	std_Uninit_copy_wchar_t_wchar_t_bnet_impl_StdAllocator_wchar_t_Nonscalar_ptr_iterator_tag(apA, apB, apC, apD, Tag());
}
}   // namespace ns_std_Uninitialized_copy_wchar_t_bnet

// @f4 0x14267e450
namespace ns_std_random_device_ctor {
namespace std{__declspec(dllimport) unsigned _Random_device();}struct Object{Object* std_random_device_ctor();};Object* Object::std_random_device_ctor(){std::_Random_device();return this;}
}   // namespace ns_std_random_device_ctor

// @f4 0x14267e580
namespace ns_std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_operator_assign_2 {
// src: PDB 1.10.155
namespace bnet {
namespace _impl {
    template <class T> class StdAllocator {};
}
}

namespace std {
    template <class T, class Alloc> class vector;
}

typedef const wchar_t* StringPtr;
typedef bnet::_impl::StdAllocator<StringPtr> StringAlloc;
typedef std::vector<StringPtr, StringAlloc> StringVector;

// src: reasoned from the uninitialized copy arguments
struct CopyTag {};

extern "C" {
    extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
    StringPtr* std_Copy_impl_wchar_t_wchar_t(StringPtr*, StringPtr*, StringPtr*) throw(...);
    StringPtr* std_Uninit_copy_wchar_t_wchar_t_bnet_impl_StdAllocator_wchar_t_Nonscalar_ptr_iterator_tag(StringPtr*, StringPtr*, StringPtr*, const StringAlloc&, CopyTag) throw(...);
    void std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_Tidy_2(StringVector*);  // src: reasoned from _Tidy on copy failure
    bool std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_Buy(StringVector*, size_t) throw(...);
}

// src: PDB 1.10.155
namespace std {
    template <> class vector<StringPtr, StringAlloc> {
    public:
        vector& operator=(const vector& _Right);

    private:
        StringPtr* _Myfirst;
        StringPtr* _Mylast;
        StringPtr* _Myend;

        size_t size() const { return _Mylast - _Myfirst; }
        size_t capacity() const { return _Myend - _Myfirst; }
        bool empty() const { return _Myfirst == _Mylast; }
        void clear() { _Mylast = _Myfirst; }
        StringAlloc _Getal() const { return StringAlloc(); }

    };
}

inline StringPtr* copy_impl(StringPtr* _First, StringPtr* _Last, StringPtr* _Dest) {
    ptrdiff_t _Count = _Last - _First;
    memmove(_Dest, _First, _Count * sizeof(StringPtr));
    return _Dest + _Count;
}

// src: PDB 1.10.155
StringVector& StringVector::operator=(const StringVector& _Right) {
    if (this != &_Right) {
        if (_Right.empty()) {
            clear();
        } else {
            size_t rsize = _Right.size();
            if (rsize <= size()) {
                copy_impl(_Right._Myfirst, _Right._Mylast, _Myfirst);
                _Mylast = _Myfirst + _Right.size();
            } else if (rsize <= capacity()) {
                StringPtr* _Ptr = _Right._Myfirst + size();
                std_Copy_impl_wchar_t_wchar_t(_Right._Myfirst, _Ptr, _Myfirst);
                _Mylast = std_Uninit_copy_wchar_t_wchar_t_bnet_impl_StdAllocator_wchar_t_Nonscalar_ptr_iterator_tag(_Ptr, _Right._Mylast, _Mylast, _Getal(), CopyTag());
            } else {
                if (_Myfirst != 0) {
                    bnet_impl_detail_ToValue_ctor_helper(_Myfirst);
                }
                if (std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_Buy(this, _Right.size())) {
                    try {
                        _Mylast = std_Uninit_copy_wchar_t_wchar_t_bnet_impl_StdAllocator_wchar_t_Nonscalar_ptr_iterator_tag(_Right._Myfirst, _Right._Mylast, _Myfirst, _Getal(), CopyTag());
                    } catch (...) {
                        std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_Tidy_2(this);
                        throw;
                    }
                }
            }
        }
    }
    return *this;
}
}   // namespace ns_std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_operator_assign_2

// @f4 0x14267fa60
namespace ns_std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_Buy {
// A vector of pointers whose storage comes from an allocation hook held in a global function pointer.
typedef void* (*AllocateHook)(unsigned long long a_size);
extern AllocateHook bnet_impl_Memory_s_allocator;

struct PointerVector
{
	void** m_first;
	void** m_last;
	void** m_end;

	bool std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_Buy(unsigned long long a_capacity);
};

// Buys fresh storage for a_capacity pointers (the vector starts empty); false when the capacity is zero.
bool PointerVector::std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_Buy(unsigned long long a_capacity)
{
	m_first = 0;
	m_last = 0;
	m_end = 0;
	if (a_capacity == 0)
		return false;
	if (a_capacity > 0x1fffffffffffffffULL)
		std::_Xlength_error("vector<T> too long");
	m_first = static_cast<void**>(bnet_impl_Memory_s_allocator(a_capacity * sizeof(void*)));
	m_last = m_first;
	m_end = m_first + a_capacity;
	return true;
}
}   // namespace ns_std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_Buy

// @f4 0x142680660
namespace ns_std_Lower_bound_HttpHeader {
struct Elem { char data[32]; };

typedef bool (*Pred)(const Elem&, void*);

Elem* std_Lower_bound_HttpHeader(Elem* first, Elem* last, void** value, Pred pred)
{
    int64_t count = last - first;
    while (count > 0) {
        int64_t half = count / 2;
        Elem* mid = first + half;
        if (pred(*mid, *value)) {
            first = mid + 1;
            count -= half + 1;
        } else {
            count = half;
        }
    }
    return first;
}
}   // namespace ns_std_Lower_bound_HttpHeader

// @f4 0x1426806f0
namespace ns_std_Make_heap_HttpHeader {
// src: PDB 1.10.155

int bnet_impl_StringUtil_Compare_char_uint64(const void* apFirst, const void* apSecond, size_t auiCount);

namespace bnet {
	template <class T>
	class BasicSubString {
	public:
		const T* m_pData;
		size_t m_uiLength;

		BasicSubString& operator=(const BasicSubString& arOther)
		{
			m_pData = arOther.m_pData;
			m_uiLength = arOther.m_uiLength;
			return *this;
		}

		size_t GetLength() const { return m_uiLength; }

		int LengthOrder(const BasicSubString& arOther) const
		{
			int iOrder = 0;
			if (m_uiLength != arOther.m_uiLength)
				iOrder = m_uiLength > arOther.m_uiLength ? 1 : -1;
			return iOrder;
		}

		int Compare(const BasicSubString& arOther) const
		{
			int iResult = bnet_impl_StringUtil_Compare_char_uint64(m_pData, arOther.m_pData, std::min(GetLength(), arOther.GetLength()));
			if (iResult == 0)
				iResult = LengthOrder(arOther);
			return iResult;
		}
	};

	template <class Name, class Value>
	class HttpHeader {
	public:
		Name m_kName;
		Value m_kValue;

		HttpHeader(const HttpHeader& arOther)
		{
			m_kName = arOther.m_kName;
			m_kValue = arOther.m_kValue;
		}

		bool operator<(const HttpHeader& arOther) const { return m_kName.Compare(arOther.m_kName) < 0; }
	};
}

typedef bnet::HttpHeader<bnet::BasicSubString<char>, bnet::BasicSubString<char> > HttpHeaderT;

void std_Adjust_heap_HttpHeader(HttpHeaderT* apFirst, __int64 aiHole, __int64 aiBottom, HttpHeaderT&& arValue);

void std_Make_heap_HttpHeader(HttpHeaderT* apFirst, HttpHeaderT* apLast, __int64* apDiff, HttpHeaderT* apValue)
{
	__int64 iBottom = apLast - apFirst;
	for (__int64 iHole = iBottom / 2; 0 < iHole;) {
		--iHole;
		HttpHeaderT kValue = std::move(*(apFirst + iHole));
		std_Adjust_heap_HttpHeader(apFirst, iHole, iBottom, std::move(kValue));
	}
}
}   // namespace ns_std_Make_heap_HttpHeader

// @f4 0x142680790
namespace ns_std_Med3_HttpHeader {
// src: PDB 1.10.155

namespace bnet {
	template <class T>
	class BasicSubString {
	public:
		const T* m_pData;
		size_t m_uiLength;

		BasicSubString& operator=(const BasicSubString& arOther)
		{
			m_pData = arOther.m_pData;
			m_uiLength = arOther.m_uiLength;
			return *this;
		}
	};

	int bnet_BasicSubString_char_Compare(const BasicSubString<char>* apFirst, const BasicSubString<char>* apSecond);

	template <class Name, class Value>
	class HttpHeader {
	public:
		Name m_kName;
		Value m_kValue;

		HttpHeader(const HttpHeader& arOther)
		{
			m_kName = arOther.m_kName;
			m_kValue = arOther.m_kValue;
		}

		bool operator<(const HttpHeader& arOther) const { return bnet_BasicSubString_char_Compare(&m_kName, &arOther.m_kName) < 0; }
	};
}

template void std::_Med3<bnet::HttpHeader<bnet::BasicSubString<char>, bnet::BasicSubString<char> >*>(bnet::HttpHeader<bnet::BasicSubString<char>, bnet::BasicSubString<char> >*, bnet::HttpHeader<bnet::BasicSubString<char>, bnet::BasicSubString<char> >*, bnet::HttpHeader<bnet::BasicSubString<char>, bnet::BasicSubString<char> >*);
}   // namespace ns_std_Med3_HttpHeader

// @f4 0x1426808a0
namespace ns_std_Median_HttpHeader {
struct Entry {
    unsigned __int64 unk00, unk08, unk10, unk18;
};
void std_Med3_HttpHeader(Entry*, Entry*, Entry*);

void std_Median_HttpHeader(Entry* first, Entry* middle, Entry* last)
{
    if (last - first > 40) {
        __int64 step = (last - first + 1) / 8;
        std_Med3_HttpHeader(first, first + step, first + 2 * step);
        std_Med3_HttpHeader(middle - step, middle, middle + step);
        std_Med3_HttpHeader(last - 2 * step, last - step, last);
        std_Med3_HttpHeader(first + step, middle, last - step);
    } else {
        std_Med3_HttpHeader(first, middle, last);
    }
}
}   // namespace ns_std_Median_HttpHeader

// @f4 0x142680a30
namespace ns_std_Pop_heap_HttpHeader {
extern "C" void std_Adjust_heap_HttpHeader(void* self, void* a, void* b, void* c);

extern "C" void std_Pop_heap_HttpHeader(void* self, uint8_t* ptr)
{
    uint64_t tmp[4];
    tmp[0] = *reinterpret_cast<uint64_t*>(ptr - 0x20);
    tmp[1] = *reinterpret_cast<uint64_t*>(ptr - 0x18);
    tmp[2] = *reinterpret_cast<uint64_t*>(ptr - 0x10);
    tmp[3] = *reinterpret_cast<uint64_t*>(ptr - 0x08);
    *reinterpret_cast<uint64_t*>(ptr - 0x20) = *reinterpret_cast<uint64_t*>(self);
    *reinterpret_cast<uint64_t*>(ptr - 0x18) = *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(self) + 0x08);
    *reinterpret_cast<uint64_t*>(ptr - 0x10) = *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(self) + 0x10);
    *reinterpret_cast<uint64_t*>(ptr - 0x08) = *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(self) + 0x18);
    int64_t diff = reinterpret_cast<int64_t>(ptr) - reinterpret_cast<int64_t>(self);
    int64_t count = (diff - 0x20) >> 5;
    std_Adjust_heap_HttpHeader(self, nullptr, reinterpret_cast<void*>(count), tmp);
}
}   // namespace ns_std_Pop_heap_HttpHeader

// @f4 0x142680ad0
extern "C" void std_Adjust_heap_HttpHeader(void* self, void* a, void* b, void* c);

extern "C" void std_Pop_heap_0_HttpHeader(void* self, uint8_t* ptr)
{
    uint64_t tmp[4];
    tmp[0] = *reinterpret_cast<uint64_t*>(ptr - 0x20);
    tmp[1] = *reinterpret_cast<uint64_t*>(ptr - 0x18);
    tmp[2] = *reinterpret_cast<uint64_t*>(ptr - 0x10);
    tmp[3] = *reinterpret_cast<uint64_t*>(ptr - 0x08);
    *reinterpret_cast<uint64_t*>(ptr - 0x20) = *reinterpret_cast<uint64_t*>(self);
    *reinterpret_cast<uint64_t*>(ptr - 0x18) = *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(self) + 0x08);
    *reinterpret_cast<uint64_t*>(ptr - 0x10) = *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(self) + 0x10);
    *reinterpret_cast<uint64_t*>(ptr - 0x08) = *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(self) + 0x18);
    int64_t diff = reinterpret_cast<int64_t>(ptr) - reinterpret_cast<int64_t>(self);
    int64_t count = (diff - 0x20) >> 5;
    std_Adjust_heap_HttpHeader(self, nullptr, reinterpret_cast<void*>(count), tmp);
}

// @f4 0x142680c80
namespace ns_std_Sort_HttpHeader {
// src: PDB 1.10.155

int bnet_impl_StringUtil_Compare_char_uint64(const void* apFirst, const void* apSecond, size_t auiCount);

namespace bnet {
	template <class T>
	class BasicSubString {
	public:
		const T* m_pData;
		size_t m_uiLength;

		BasicSubString& operator=(const BasicSubString& arOther)
		{
			m_pData = arOther.m_pData;
			m_uiLength = arOther.m_uiLength;
			return *this;
		}

		size_t GetLength() const { return m_uiLength; }

		int LengthOrder(const BasicSubString& arOther) const
		{
			int iOrder = 0;
			if (m_uiLength != arOther.m_uiLength)
				iOrder = m_uiLength > arOther.m_uiLength ? 1 : -1;
			return iOrder;
		}

		int Compare(const BasicSubString& arOther) const
		{
			int iResult = bnet_impl_StringUtil_Compare_char_uint64(m_pData, arOther.m_pData, std::min(GetLength(), arOther.GetLength()));
			if (iResult == 0)
				iResult = LengthOrder(arOther);
			return iResult;
		}
	};

	template <class Name, class Value>
	class HttpHeader {
	public:
		Name m_kName;
		Value m_kValue;

		HttpHeader(const HttpHeader& arOther)
		{
			m_kName.m_uiLength = arOther.m_kName.m_uiLength;
			m_kName.m_pData = arOther.m_kName.m_pData;
			m_kValue.m_pData = arOther.m_kValue.m_pData;
			m_kValue.m_uiLength = arOther.m_kValue.m_uiLength;
		}

		bool operator<(const HttpHeader& arOther) const { return m_kName.Compare(arOther.m_kName) < 0; }
	};
}

typedef bnet::HttpHeader<bnet::BasicSubString<char>, bnet::BasicSubString<char> > HttpHeaderT;

std::pair<HttpHeaderT*, HttpHeaderT*> std_Unguarded_partition_HttpHeader(HttpHeaderT* apFirst, HttpHeaderT* apLast);
void std_Make_heap_HttpHeader(HttpHeaderT* apFirst, HttpHeaderT* apLast, __int64* apDiff, HttpHeaderT* apValue);
void std_Sort_heap_HttpHeader(HttpHeaderT* apFirst, HttpHeaderT* apLast);
void std_Insertion_sort1_HttpHeader(HttpHeaderT* apFirst, HttpHeaderT* apLast, HttpHeaderT* apValue);

void std_Sort_HttpHeader(HttpHeaderT* apFirst, HttpHeaderT* apLast, __int64 aiIdeal)
{
	__int64 iCount;
	for (; 32 < (iCount = apLast - apFirst) && 0 < aiIdeal;) {
		std::pair<HttpHeaderT*, HttpHeaderT*> kMid = std_Unguarded_partition_HttpHeader(apFirst, apLast);
		aiIdeal /= 2;
		aiIdeal += aiIdeal / 2;
		if (kMid.first - apFirst < apLast - kMid.second) {
			std_Sort_HttpHeader(apFirst, kMid.first, aiIdeal);
			apFirst = kMid.second;
		} else {
			std_Sort_HttpHeader(kMid.second, apLast, aiIdeal);
			apLast = kMid.first;
		}
	}
	if (32 < iCount) {
		if (1 < apLast - apFirst)
			std_Make_heap_HttpHeader(apFirst, apLast, 0, 0);
		std_Sort_heap_HttpHeader(apFirst, apLast);
	} else if (1 < iCount) {
		std_Insertion_sort1_HttpHeader(apFirst, apLast, 0);
	}
}
}   // namespace ns_std_Sort_HttpHeader

// @f4 0x142680e70
namespace ns_std_vector_Umove_HttpHeader_BasicSubString {
struct Tag
{
};
void std_Uninit_move_HttpHeader_BasicSubString(void* apA, void* apB, void* apC, Tag* apD, void* apE, Tag aTag);

void std_vector_Umove_HttpHeader_BasicSubString(void* apThis, void* apA, void* apB, void* apC)
{
	Tag kTag;
	std_Uninit_move_HttpHeader_BasicSubString(apA, apB, apC, &kTag, 0, kTag);
}
}   // namespace ns_std_vector_Umove_HttpHeader_BasicSubString

// @f4 0x1426814b0
namespace ns_std_Uninitialized_move_HttpHeader_BasicSubString {
// std_Uninitialized_move_HttpHeader_BasicSubString: passes its four arguments on to std_Uninit_move_HttpHeader_BasicSubString with a null fifth argument and an empty tag object
// (passed by value, which is why the call is not a tail jump).
// src: reasoned (name unknown)

struct Tag {
};

void std_Uninit_move_HttpHeader_BasicSubString(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, void* a_extra, Tag a_tag);

void std_Uninitialized_move_HttpHeader_BasicSubString(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4)
{
    Tag tag;
    std_Uninit_move_HttpHeader_BasicSubString(a_arg1, a_arg2, a_arg3, a_arg4, 0, tag);
}
}   // namespace ns_std_Uninitialized_move_HttpHeader_BasicSubString

// @f4 0x142681630
namespace ns_std_lower_bound_HttpHeader {
void* std_Lower_bound_HttpHeader(void* a, void* b, void* c, void* d, void* e);

// Calls std_Lower_bound_HttpHeader with a null fifth argument.
void* std_lower_bound_HttpHeader(void* a, void* b, void* c, void* d)
{
    return std_Lower_bound_HttpHeader(a, b, c, d, 0);
}
}   // namespace ns_std_lower_bound_HttpHeader

// @f4 0x142681e60
namespace ns_std_vector_dtor_HttpHeader_BasicSubString {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void std_vector_dtor_HttpHeader_BasicSubString(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_std_vector_dtor_HttpHeader_BasicSubString

// @f4 0x142683650
// Does nothing (an empty override or callback).
void std_vector_Destroy_BasicSubString()
{
}

// @f4 0x142683660
// Returns its second argument unchanged.
void* std_Vector_alloc_Getal_HttpHeader(void* object, void* value)
{
    return value;
}

// @f4 0x142683670
namespace ns_std_vector_Grow_to_BasicSubString {
struct Element {
    char data[0x20];
};
struct Vector {
    Element* first;
    Element* last;
    Element* end;
};

// The capacity to grow to for count 32-byte elements (half again, at least count).
size_t std_vector_Grow_to_BasicSubString(const Vector* vector, size_t count)
{
    size_t capacity = vector->end - vector->first;
    capacity = 0x7FFFFFFFFFFFFFF - capacity / 2 < capacity ? 0 : capacity + capacity / 2;
    if (capacity < count) {
        capacity = count;
    }
    return capacity;
}
}   // namespace ns_std_vector_Grow_to_BasicSubString

// @f4 0x1426836b0
namespace ns_std_vector_Inside_BasicSubString {
struct Obj {
    unsigned __int64 m_start;
    unsigned __int64 m_end;
};
bool std_vector_Inside_BasicSubString(Obj* self, unsigned __int64 v) { bool a = v < self->m_end; bool b = self->m_start <= v; return a && b; }
}   // namespace ns_std_vector_Inside_BasicSubString

// @f4 0x1426836d0
// Does nothing (an empty override or callback).
void std_vector_Orphan_range_BasicSubString()
{
}

// @f4 0x1426836e0
namespace ns_std_vector_Reallocate_HttpHeader_BasicSubString {
// src: reasoned name (VS2012 std::vector<T, bnet::_impl::StdAllocator<T>>::_Reallocate for a 32-byte element): moves the
// elements into a new block of the requested capacity and frees the old one.

namespace bnet
{
    extern void* (*bnet_impl_Memory_s_allocator)(unsigned __int64 size);   // bnet allocation hook
    extern void (*bnet_impl_detail_ToValue_ctor_helper_address)(void* p);                  // bnet free hook

    namespace _impl
    {
        // src: reasoned (bnet::_impl::StdAllocator<T>: forwards to the bnet allocation hooks)
        template <class T>
        struct StdAllocator
        {
            T* allocate(size_t count) { return (T*)bnet_impl_Memory_s_allocator(count * sizeof(T)); }
            void deallocate(T* p, size_t) { bnet_impl_detail_ToValue_ctor_helper_address(p); }
        };
    }
}

struct _Nonscalar_ptr_iterator_tag
{
};

// std::_Ptr_cat: the iterator category of a pointer pair (an empty tag object)
template <class T1, class T2>
inline _Nonscalar_ptr_iterator_tag _Ptr_cat(T1&, T2&)
{
    _Nonscalar_ptr_iterator_tag _Cat;
    return _Cat;
}

// 32-byte bnet record (contents not used here)
struct Record32
{
    Record32(const Record32& other);
    ~Record32() {}

    unsigned __int64 words[4];
};

typedef bnet::_impl::StdAllocator<Record32> Record32Allocator;

// std::_Uninit_move<Record32*, Record32*, Record32Allocator, Record32>
Record32* std_Uninit_move_HttpHeader_BasicSubString(Record32* first, Record32* last, Record32* dest, Record32Allocator& al, Record32* valType,
                        _Nonscalar_ptr_iterator_tag tag);

class Record32Vector
{
public:
    Record32Allocator _Getal() const { return Record32Allocator(); }

    void _Reallocate(size_t _Count);

    Record32* _Myfirst;   // 00
    Record32* _Mylast;    // 08
    Record32* _Myend;     // 10
};

void Record32Vector::_Reallocate(size_t _Count)
{
    Record32* _Ptr = _Getal().allocate(_Count);

    try
    {
        Record32Allocator al = _Getal();
        std_Uninit_move_HttpHeader_BasicSubString(_Myfirst, _Mylast, _Ptr, al, (Record32*)0, _Ptr_cat(_Myfirst, _Ptr));
    }
    catch (...)
    {
        _Getal().deallocate(_Ptr, _Count);
        throw;
    }

    size_t _Size = _Mylast - _Myfirst;
    if (_Myfirst != 0)
        _Getal().deallocate(_Myfirst, _Myend - _Myfirst);

    _Myend = _Ptr + _Count;
    _Mylast = _Ptr + _Size;
    _Myfirst = _Ptr;
}
}   // namespace ns_std_vector_Reallocate_HttpHeader_BasicSubString

// @f4 0x142683780
namespace ns_std_vector_Reserve_HttpHeader_BasicSubString {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Element {
    char data[0x20];
};
struct Vector {
    Element* first;
    Element* last;
    Element* end;
};
void std_vector_Reallocate_HttpHeader_BasicSubString(Vector* vector, size_t capacity);

// The capacity to grow to for count elements (half again, at least count).
inline size_t GrowTo(const Vector* vector, size_t count)
{
    size_t capacity = vector->end - vector->first;
    capacity = 0x7FFFFFFFFFFFFFF - capacity / 2 < capacity ? 0 : capacity + capacity / 2;
    if (capacity < count) {
        capacity = count;
    }
    return capacity;
}

// Makes room for count more 0x20-byte elements (reallocation by std_vector_Reallocate_HttpHeader_BasicSubString).
void std_vector_Reserve_HttpHeader(Vector* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->last) < count) {
        size_t size = vector->last - vector->first;
        if (0x7FFFFFFFFFFFFFF - size < count) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_HttpHeader_BasicSubString(vector, GrowTo(vector, size + count));
    }
}
}   // namespace ns_std_vector_Reserve_HttpHeader_BasicSubString

// @f4 0x142683810
namespace ns_std_vector_Tidy_HttpHeader_BasicSubString {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void std_vector_Tidy_HttpHeader_BasicSubString(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_std_vector_Tidy_HttpHeader_BasicSubString

// @f4 0x142683850
// std_vector_Xlen_HttpHeader_BasicSubString: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void std_vector_Xlen_HttpHeader_BasicSubString()
{
    std::_Xlength_error("vector<T> too long");
}

// @f4 0x142683bd0
namespace ns_std_vector_push_back_HttpHeader_BasicSubString {
extern "C" void std_vector_Reserve_HttpHeader(void* self, int a);

struct Cls {
    void* begin;
    void* end;
    void* capacityEnd;
};

extern "C" void std_vector_push_back_HttpHeader_BasicSubString(Cls* self, uint64_t index)
{
    void* rax = self->end;
    void* rdi = reinterpret_cast<void*>(index);
    if (index < reinterpret_cast<uint64_t>(rax) &&
        reinterpret_cast<uint64_t>(self->begin) <= index) {
        rdi = reinterpret_cast<void*>(index - reinterpret_cast<uint64_t>(self->begin));
        if (rax == self->capacityEnd) {
            std_vector_Reserve_HttpHeader(self, 1);
        }
        rdi = reinterpret_cast<void*>(reinterpret_cast<uint64_t>(rdi) & 0xffffffffffffffe0ULL);
        rdi = reinterpret_cast<void*>(reinterpret_cast<uint64_t>(rdi) + reinterpret_cast<uint64_t>(self->begin));
    } else {
        if (rax == self->capacityEnd) {
            std_vector_Reserve_HttpHeader(self, 1);
        }
    }
    void* rcx = self->end;
    if (rcx != nullptr) {
        *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(rcx) + 0) = *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(rdi) + 0);
        *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(rcx) + 8) = *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(rdi) + 8);
        *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(rcx) + 0x10) = *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(rdi) + 0x10);
        *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(rcx) + 0x18) = *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(rdi) + 0x18);
    }
    self->end = reinterpret_cast<uint8_t*>(self->end) + 0x20;
}
}   // namespace ns_std_vector_push_back_HttpHeader_BasicSubString

// @f4 0x142683de0
namespace ns_std_vector_reserve_HttpHeader_BasicSubString {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Element {
    char data[0x20];
};
struct Vector {
    Element* first;
    Element* last;
    Element* end;
};
void std_vector_Reallocate_HttpHeader_BasicSubString(Vector* vector, size_t count);

// Reserves room for count 32-byte elements.
void std_vector_reserve_HttpHeader(Vector* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->first) < count) {
        if (count > 0x7FFFFFFFFFFFFFF) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_HttpHeader_BasicSubString(vector, count);
    }
}
}   // namespace ns_std_vector_reserve_HttpHeader_BasicSubString

// @f4 0x142684a50
typedef uint64_t vfunc_t(...);

extern uint8_t hmac_memory_data;
uint8_t crypt_argchk(char *, char *, uint32_t);
uint64_t hash_is_valid(int);
uint32_t hmac_init(uint8_t *, int, int64_t, uint32_t);
uint32_t hmac_process(uint8_t *, int64_t, uint32_t);
uint32_t hmac_done(uint8_t *, int64_t, int64_t);

uint32_t hmac_memory(int a1,int64_t a2,uint32_t a3,int64_t a4, uint32_t a5,int64_t a6,int64_t a7)
{
    uint32_t v1;
    uint64_t v2;
    uint8_t *_Memory;

    if (a2 == 0) {
        crypt_argchk("key != NULL","src\\mac\\hmac\\hmac_memory.c",0x27);
    }
    if (a4 == 0) {
        crypt_argchk("in != NULL","src\\mac\\hmac\\hmac_memory.c",0x28);
    }
    if (a6 == 0) {
        crypt_argchk("out != NULL","src\\mac\\hmac\\hmac_memory.c",0x29);
    }
    if (a7 == 0) {
        crypt_argchk("outlen != NULL","src\\mac\\hmac\\hmac_memory.c",0x2a);
    }
    v2 = hash_is_valid(a1);
    if ((int)v2 == 0) {
        if (*(vfunc_t **)(&hmac_memory_data + (int64_t)a1 * 0x80) != (vfunc_t *)0x0) {
            v2 = (**(vfunc_t **)(&hmac_memory_data + (int64_t)a1 * 0x80)) (a2,a3,a4,a5,a6,a7);
        }
        else {
            _Memory = (uint8_t *)(malloc(0x230));
            if (_Memory == (uint8_t *)0x0) {
                v2 = 0xd;
            }
            else {
                v1 = hmac_init(_Memory,a1,a2,a3);
                v2 = (uint64_t)v1;
                if (v1 == 0) {
                    v1 = hmac_process(_Memory,a4,a5);
                    v2 = (uint64_t)v1;
                    if (v1 == 0) {
                        v1 = hmac_done(_Memory,a6,a7);
                        v2 = (uint64_t)v1;
                    }
                }
                free(_Memory);
            }
        }
    }
    return (uint32_t)(v2);
}

// @f4 0x142687330
namespace ns_std_Destroy_range_bnet_FixedString {
extern "C" void (__fastcall* bnet_impl_detail_ToValue_ctor_helper)(void* p);

struct Item {
    void* a;
    void* b;
    void* c;
    uint8_t tail[0x28];
};

// src: reasoned name
void __fastcall DestroyRange(Item* first, Item* last) {
    for (Item* it = first; it != last; ++it) {
        if (it && it->a) {
            bnet_impl_detail_ToValue_ctor_helper(it->a);
            it->a = 0;
            it->b = 0;
            it->c = 0;
        }
    }
}
}   // namespace ns_std_Destroy_range_bnet_FixedString

// @f4 0x142687390
namespace ns_std_Destroy_range_bnet_FixedString_32_1_0_char_Nonscalar_ptr_iterator_tag {
extern "C" void (__fastcall* bnet_impl_detail_ToValue_ctor_helper)(void* p);

struct Item {
    void* a;
    void* b;
    void* c;
    uint8_t tail[0x28];
};

// src: reasoned name
void __fastcall DestroyRange(Item* first, Item* last) {
    for (Item* it = first; it != last; ++it) {
        if (it && it->a) {
            bnet_impl_detail_ToValue_ctor_helper(it->a);
            it->a = 0;
            it->b = 0;
            it->c = 0;
        }
    }
}
}   // namespace ns_std_Destroy_range_bnet_FixedString_32_1_0_char_Nonscalar_ptr_iterator_tag

// @f4 0x142687480
namespace ns_std_Alloc_destroy_Fn_32_0 {
struct ArrayBuffer
{
    void* data;
    uint64_t unknown008;
    uint64_t unknown010;
};

typedef void (*DataReleaser)(void* data);

extern DataReleaser bnet_impl_detail_ToValue_ctor_helper;

void std_Alloc_destroy_Fn_32_0(void* object, void* context, ArrayBuffer* buffer)
{
    if (buffer != NULL)
    {
        if (buffer->data != NULL)
        {
            bnet_impl_detail_ToValue_ctor_helper(buffer->data);
            buffer->data = NULL;
            buffer->unknown008 = 0;
            buffer->unknown010 = 0;
        }
    }
}
}   // namespace ns_std_Alloc_destroy_Fn_32_0

// @f4 0x1426874b0
namespace ns_std_Alloc_construct_Fn_32_0_Wrap_int {

extern void bnet_impl_detail_FixedString_Append_char_32_0(void* object, void* value);

struct TextStorage {
    TextStorage() : first(0), last(0), end(0) {}
    ~TextStorage();

    char* first;
    char* last;
    char* end;
};

struct Text {
    Text(void* value)
    {
        length = 0;
        local[0] = 0;
        storage.last = storage.first;
        bnet_impl_detail_FixedString_Append_char_32_0(this, value);
    }

    TextStorage storage;
    size_t length;
    char local[8];
};

void std_Alloc_construct_Fn_32_0_Wrap_int(void* a1, void* a2, void* dest, void* src)
{
    ::new (dest) Text(*(void**)src);
}

}   // namespace ns_std_Alloc_construct_Fn_32_0_Wrap_int

// @f4 0x142687500
namespace ns_std_Alloc_construct_Fn_FixedString_32_0 {
// A bnet fixed-buffer string; its move constructor is bnet_impl_detail_FixedString_ctor_32_0.
struct FixedString;

FixedString* bnet_impl_detail_FixedString_ctor_32_0(FixedString* a_this, FixedString& a_source);

struct FixedString {
    char* m_begin;
    char* m_end;
    char* m_capacityEnd;
    uint64_t m_size;
    char m_buffer;

    FixedString(FixedString&& a_source) { bnet_impl_detail_FixedString_ctor_32_0(this, a_source); }
};

// The string's allocator (stateless, without a construct member of its own).
struct StringAllocator
{
};

// std::_Alloc_construct's default path for an allocator without construct: a placement new of the string at
// a_where, moved from a_value (nothing when a_where is null). The tag and the allocator are not used.
void std_Alloc_construct_Fn_FixedString_32_0(std::_Wrap_int, StringAllocator&, FixedString* a_where, FixedString&& a_value)
{
    ::new (a_where) FixedString(std::forward<FixedString>(a_value));
}
}   // namespace ns_std_Alloc_construct_Fn_FixedString_32_0

// @f4 0x142687530
namespace ns_std_vector_Insert_32_0 {
// 64-byte element stored by the vector this insert works on.
struct Element64
{
    void* value[8];
};

// Iterator category of the inserted range; it carries no state.
struct ForwardTag
{
};

// Position handed to the insert; it holds the element to insert in front of.
struct ConstIterator
{
    Element64* target;
};

// Allocator handed to the element copy helpers; it carries no state, so its
// temporary is a single byte that nothing writes.
struct ElementAlloc
{
};

extern unsigned __int64 bnet_impl_Memory_s_allocator;
extern unsigned __int64 bnet_impl_detail_ToValue_ctor_helper;
extern const char str_vector_T_too_long[];

struct Element64Vector;

Element64* std_Uninit_move_32_0(Element64* first, Element64* last, Element64* dest,
                         ElementAlloc* alloc, void* reserved, ElementAlloc tag);
Element64* std_Uninit_copy_32_0(char** first, char** last, Element64* dest,
                         ElementAlloc* alloc, ElementAlloc tag);
void std_Rotate_32_0(Element64* first, Element64* mid, Element64* last,
                   __int64* distance, Element64* value);
void std_vector_Destroy_32_0(Element64Vector* owner, Element64* first, Element64* last);

struct Element64Vector
{
    Element64* first;
    Element64* last;
    Element64* end;

    unsigned __int64 size() const
    {
        return last - first;
    }

    unsigned __int64 capacity() const
    {
        return end - first;
    }

    unsigned __int64 unused() const
    {
        return end - last;
    }

    unsigned __int64 maxSize() const
    {
        return (unsigned __int64)-1 / sizeof(Element64);
    }

    unsigned __int64 growTo(unsigned __int64 count) const
    {
        unsigned __int64 cap = capacity();

        cap = maxSize() - cap / 2 < cap ? 0 : cap + cap / 2;
        if (cap < count)
            cap = count;
        return cap;
    }

    Element64* allocate(unsigned __int64 count) const
    {
        return (Element64*)((void* (*)(unsigned __int64))bnet_impl_Memory_s_allocator)(count * sizeof(Element64));
    }

    void deallocate(Element64* block) const
    {
        ((void (*)(Element64*))bnet_impl_detail_ToValue_ctor_helper)(block);
    }

    Element64* moveRange(Element64* from, Element64* to, Element64* dest, ElementAlloc* alloc) const
    {
        return std_Uninit_move_32_0(from, to, dest, alloc, 0, *alloc);
    }

    Element64* copyRange(char** from, char** to, Element64* dest, ElementAlloc* alloc) const
    {
        return std_Uninit_copy_32_0(from, to, dest, alloc, *alloc);
    }

    void std_vector_Insert_32_0(ConstIterator where, char** from, char** to, ForwardTag tag);
};

// Inserts the pointers of [from, to) in front of where.  The elements they name
// are appended past the end and rotated into place when the spare capacity is
// enough, otherwise a bigger block is built and the old one released.
// src: PDB 1.10.155
void Element64Vector::std_vector_Insert_32_0(ConstIterator where, char** from, char** to, ForwardTag tag)
{
    unsigned __int64 count = to - from;
    ElementAlloc alloc;

    if (count == 0)
        return;

    if (unused() < count)
    {
        if (maxSize() - size() < count)
            std::_Xlength_error(str_vector_T_too_long);

        unsigned __int64 newCapacity = growTo(size() + count);
        Element64* newvec = allocate(newCapacity);
        Element64* pos = newvec;

        try
        {
            pos = moveRange(first, where.target, newvec, &alloc);
            pos = copyRange(from, to, pos, &alloc);
            moveRange(where.target, last, pos, &alloc);
        }
        catch (...)
        {
            std_vector_Destroy_32_0(this, newvec, pos);
            deallocate(newvec);
            throw;
        }

        count += size();
        if (first != 0)
        {
            std_vector_Destroy_32_0(this, first, last);
            deallocate(first);
        }

        end = newvec + newCapacity;
        last = newvec + count;
        first = newvec;
    }
    else
    {
        copyRange(from, to, last, &alloc);

        Element64* newLast = last + count;
        if (where.target != last && last != newLast)
            std_Rotate_32_0(where.target, last, newLast, 0, 0);
        last += count;
    }
}
}   // namespace ns_std_vector_Insert_32_0

// @f4 0x142687770
namespace ns_std_Move_32_0 {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

struct DynamicCharacters {
    char* first;
    char* last;
    char* limit;

    void Release() {
        if (first) {
            bnet_impl_detail_ToValue_ctor_helper(first);
            first = nullptr;
            last = nullptr;
            limit = nullptr;
        }
    }
    DynamicCharacters& operator=(DynamicCharacters&& source) {
        if (this != &source) {
            Release();
            first = source.first;
            last = source.last;
            limit = source.limit;
            source.first = nullptr;
            source.last = nullptr;
            source.limit = nullptr;
        }
        return *this;
    }
};
struct DynFixedString {
    DynamicCharacters heap;
    size_t length;
    char local[32];
    void Append(const char*, size_t);
    size_t Capacity() const { return heap.limit - heap.first; }
    const char* Data() const { return Capacity() ? heap.first : local; }
    void Clear() {
        length = 0;
        local[0] = 0;
        heap.last = heap.first;
    }
    DynFixedString& operator=(DynFixedString&& source) {
        Clear();
        if (source.Capacity()) {
            heap = std::move(source.heap);
            length = source.length;
        } else {
            Append(source.Data(), source.length);
        }
        source.Clear();
        return *this;
    }
};
typedef DynFixedString String;
static_assert(sizeof(String) == 64, "fixed string stride");

// src: the bound append helper and the forward traversal of consecutive string objects.
String* std_Move_32_0(String* first, String* last, String* destination)
{
    for (; first != last; ++first, ++destination)
        *destination = std::move(*first);
    return destination;
}
}   // namespace ns_std_Move_32_0

// @f4 0x142687870
void std_Rotate_32_0(void* apA, void* apB, void* apC, int aiD, void* apE);

void std_Rotate_bnet_impl_FixedString_32_1_0_bnet_impl_StdAllocator_char(void* apA, void* apB, void* apC)
{
	std_Rotate_32_0(apA, apB, apC, 0, 0);
}

// @f4 0x142687890
namespace ns_std_Rotate_32_0 {
namespace stub64 {
struct Elem64 { char data[64]; };
}
void std_swap_bnet_impl_FixedString_32_1_0_bnet_impl_StdAllocator_char(stub64::Elem64* a, stub64::Elem64* b);
namespace stub64 {
inline void swap(Elem64& a, Elem64& b) { std_swap_bnet_impl_FixedString_32_1_0_bnet_impl_StdAllocator_char(&a, &b); }
}

// src: PC_PDB_2019 0x142687890
template void std::_Rotate<stub64::Elem64*, __int64, stub64::Elem64>(stub64::Elem64*, stub64::Elem64*, stub64::Elem64*, __int64*, stub64::Elem64*);
}   // namespace ns_std_Rotate_32_0

// @f4 0x142687970
namespace ns_std_vector_Ucopy_32_0 {
struct Element;

// The vector's allocator (empty, returned by value) and the iterator-category tag (empty, passed by value).
struct ElementAllocator
{
};

struct NonscalarTag
{
};

inline NonscalarTag PointerCategory(Element*, Element*)
{
	NonscalarTag category;
	return category;
}

Element* std_Uninit_copy_32_0(Element* a_first, Element* a_last, Element* a_dest,
	ElementAllocator& a_allocator, NonscalarTag a_tag);

// A vector of elements (VC2012 std::vector shape): copies a range into raw storage.
struct ElementVector
{
	Element* m_first;
	Element* m_last;
	Element* m_end;

	ElementAllocator GetAllocator() const { return ElementAllocator(); }

	Element* std_vector_Ucopy_32_0(Element* a_first, Element* a_last, Element* a_dest);
};

// Copies [a_first, a_last) into the uninitialised storage at a_dest with the vector's allocator (the shape of
// std::vector::_Ucopy) and returns the end of the copy.
Element* ElementVector::std_vector_Ucopy_32_0(Element* a_first, Element* a_last,
	Element* a_dest)
{
	ElementAllocator allocator = GetAllocator();
	return std_Uninit_copy_32_0(a_first, a_last, a_dest, allocator, PointerCategory(a_first, a_dest));
}
}   // namespace ns_std_vector_Ucopy_32_0

// @f4 0x1426879a0
namespace ns_std_vector_char_bnet_impl_StdAllocator_char_Umove_char {
extern __int64 std_Uninit_move_char_char_bnet_impl_StdAllocator_char_char(char** first, char** last, char** dest,
                             void* alloc, char** constructed,
                             std::_Nonscalar_ptr_iterator_tag scalarTag);

// Moves a null-terminated range of pointers to uninitialized storage.
// The wrapped allocator handed along keeps no per-instance state, so its
// temporary starts uninitialized; the scalar path is reported with no
// pre-constructed element.  // src: reasoned
__int64 std_vector_char_bnet_impl_StdAllocator_char_Umove_char(__int64 context, char** first, char** last, char** dest)
{
    char wrapState[16];
    return std_Uninit_move_char_char_bnet_impl_StdAllocator_char_char(first, last, dest, wrapState, (char**)0,
                         std::_Nonscalar_ptr_iterator_tag());
}
}   // namespace ns_std_vector_char_bnet_impl_StdAllocator_char_Umove_char

// @f4 0x1426879d0
namespace ns_std_vector_Umove_32_0 {
struct Tag
{
};
void std_Uninit_move_32_0(void* apA, void* apB, void* apC, Tag* apD, void* apE, Tag aTag);

void std_vector_Umove_32_0(void* apThis, void* apA, void* apB, void* apC)
{
	Tag kTag;
	std_Uninit_move_32_0(apA, apB, apC, &kTag, 0, kTag);
}
}   // namespace ns_std_vector_Umove_32_0

// @f4 0x142687a20
namespace ns_std_Uninit_copy_32_0 {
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
extern "C" void std_Wrap_alloc_destroy_32_0(void* alloc, void* elem);

struct Vec
{
    unsigned long long unk00;
    unsigned long long unk08;
    unsigned long long unk10;

    Vec() : unk00(0), unk08(0), unk10(0) {}
    ~Vec();
    void clear() { unk08 = unk00; }
};

struct DynFixedString
{
    DynFixedString(const char* a_text) : vec(), len(0)
    {
        unk20 = 0;
        vec.clear();
        if (a_text == 0) {
            if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity.unk00 <= 4 && bnet_Logger_s_minSeverity.unk04 >= 0)
                bnet::Logger::Log<bnet::BdkMemoryLogT>(bnet::kSeverityError, str_FixedString_Warning_s_Add_BNET_FIXED_STR, "Appending FixedString with nullptr");
        } else {
            Append(a_text, bnet_impl_StringUtil_CodePointLength_char(a_text));
        }
    }

    void Append(const char* a_text, unsigned long long a_size);

    Vec vec;
    unsigned long long len;
    unsigned char unk20;
    unsigned char unk21;
    unsigned char unk22;
    unsigned char unk23;
    unsigned int unk24;
    unsigned long long unk28;
    unsigned long long unk30;
    unsigned long long unk38;
};

struct Allocator
{
    void destroy(DynFixedString* a_string) { std_Wrap_alloc_destroy_32_0(this, a_string); }
};

DynFixedString* std_Uninit_copy_32_0(const char* const* first, const char* const* last, DynFixedString* output, Allocator& a_alloc)
{
    DynFixedString* next = output;
    try {
        for (; first != last; ++output, ++first)
            new (output) DynFixedString(*first);
    } catch (...) {
        for (; next != output; ++next)
            a_alloc.destroy(next);
        throw;
    }
    return output;
}
}   // namespace ns_std_Uninit_copy_32_0

// @f4 0x142687af0
// addr: 0x1425e85f0
// src: Fallout copy helper

void* std_Uninit_move_char_char_bnet_impl_StdAllocator_char_char(const uint64_t* begin, const uint64_t* end, uint64_t* output)
{
    try {
        if (begin != end) {
            do {
                if (output != nullptr) {
                    *output = *begin;
                }
                output++;
                begin++;
            } while (begin != end);
        }
    } catch (...) {
        throw;
    }
    return output;
}

// @f4 0x142687b30
namespace ns_std_Uninit_move_char_char_bnet_impl_StdAllocator_char_char_Scalar_ptr_iterator_tag {
void* std_Uninit_move_char_char_bnet_impl_StdAllocator_char_char(void* first, void* last, void* dest, void* allocator, void* category, NonscalarPtrIteratorTag tag);

// src: reasoned name (std::_Uninitialized_copy: forwards to the range copy with its iterator-category arguments)
void* UninitializedCopy(void* first, void* last, void* dest, void* allocator)
{
    return std_Uninit_move_char_char_bnet_impl_StdAllocator_char_char(first, last, dest, allocator, 0, NonscalarPtrIteratorTag());
}
}   // namespace ns_std_Uninit_move_char_char_bnet_impl_StdAllocator_char_char_Scalar_ptr_iterator_tag

// @f4 0x142687b50
namespace ns_std_Uninit_move_32_0 {
// src: shared symbol map (move constructor)
class FixedStringMove
{
public:
    FixedStringMove(FixedStringMove&& other);

private:
    uint64_t storage[8];
};

typedef FixedStringMove FixedString;

struct StringRangeAllocator;
void std_Wrap_alloc_destroy_32_0(StringRangeAllocator* allocator, FixedString* value);

inline void ConstructMovedString(FixedString* where, FixedString&& value)
{
    ::new (where) FixedString(static_cast<FixedString&&>(value));
}

// Move-constructs a range, rolling back the constructed prefix if a move throws.
FixedString* std_Uninit_move_32_0(FixedString* first, FixedString* last, FixedString* dest,
                           StringRangeAllocator& allocator)
{
    FixedString* next = dest;
    try {
        for (; first != last; ++dest, ++first)
            ConstructMovedString(dest, static_cast<FixedString&&>(*first));
    } catch (...) {
        for (; next != dest; ++next)
            std_Wrap_alloc_destroy_32_0(&allocator, next);
        throw;
    }
    return dest;
}
}   // namespace ns_std_Uninit_move_32_0

// @f4 0x142687bb0
namespace ns_std_Uninitialized_copy_32_0 {
struct Tag
{
};
void std_Uninit_copy_32_0(void* apA, void* apB, void* apC, void* apD, Tag aTag);

void std_Uninitialized_copy_32_0(void* apA, void* apB, void* apC, void* apD)
{
	Tag kTag;
	std_Uninit_copy_32_0(apA, apB, apC, apD, kTag);
}
}   // namespace ns_std_Uninitialized_copy_32_0

// @f4 0x142687bd0
void* std_Uninit_move_char_char_bnet_impl_StdAllocator_char_char(void* first, void* last, void* dest, void* allocator, void* category, NonscalarPtrIteratorTag tag);

// src: reasoned name (std::_Uninitialized_copy: forwards to the range copy with its iterator-category arguments)
void* UninitializedCopy(void* first, void* last, void* dest, void* allocator)
{
    return std_Uninit_move_char_char_bnet_impl_StdAllocator_char_char(first, last, dest, allocator, 0, NonscalarPtrIteratorTag());
}

// @f4 0x142687bf0
namespace ns_std_Uninitialized_move_32_0 {
// std_Uninitialized_move_32_0: passes its four arguments on to std_Uninit_move_32_0 with a null fifth argument and an empty tag object
// (passed by value, which is why the call is not a tail jump).
// src: reasoned (name unknown)

struct Tag {
};

void std_Uninit_move_32_0(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, void* a_extra, Tag a_tag);

void std_Uninitialized_move_32_0(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4)
{
    Tag tag;
    std_Uninit_move_32_0(a_arg1, a_arg2, a_arg3, a_arg4, 0, tag);
}
}   // namespace ns_std_Uninitialized_move_32_0

// @f4 0x142687da0
namespace ns_std_vector_assign_32_0 {
struct Element64;
struct ForwardTag
{
};

struct Element64Vector
{
    Element64* first;
    Element64* last;
    Element64* end;

    void std_vector_clear_32_0();
    void std_vector_Insert_32_0(Element64* where, const void* from, const void* to, ForwardTag tag);
    void std_vector_assign_32_0(const void* from, const void* to);
};

void Element64Vector::std_vector_assign_32_0(const void* from, const void* to)
{
    std_vector_clear_32_0();
    ForwardTag tag;
    std_vector_Insert_32_0(first, from, to, tag);
}
}   // namespace ns_std_vector_assign_32_0

// @f4 0x142687e10
namespace ns_std_Wrap_alloc_construct_bnet_FixedString_32 {
namespace bnet
{
namespace _impl
{
template <class T>
struct StdAllocator : public std::allocator<T>
{
    template <class U>
    struct rebind
    {
        typedef StdAllocator<U> other;
    };
};
}
}

class DynFixedString
{
public:
    DynFixedString(const char* str);

    std::vector<char, bnet::_impl::StdAllocator<char> > m_heap;
    size_t m_inlineSize;
    char m_inlineBuf[32];
};

void bnet_impl_detail_FixedString_Append_char_32_0(void* self, const char* str);

DynFixedString::DynFixedString(const char* str)
    : m_heap()
    , m_inlineSize(0)
{
    m_inlineBuf[0] = 0;
    m_heap.clear();
    bnet_impl_detail_FixedString_Append_char_32_0(this, str);
}

struct Allocator
{
    void construct(DynFixedString* ptr, const char* const& str);
};

// src: REASONED 0x142687e10
void Allocator::construct(DynFixedString* ptr, const char* const& str)
{
    ::new (ptr) DynFixedString(str);
}

void std_Wrap_alloc_construct_bnet_FixedString_32(Allocator* alloc, DynFixedString* ptr, const char* const& str)
{
    alloc->construct(ptr, str);
}
}   // namespace ns_std_Wrap_alloc_construct_bnet_FixedString_32

// @f4 0x142687e60
namespace ns_std_allocator_traits_construct_bnet_FixedString_32 {
// bnet-style fixed string (same shape as bnet::_impl::_detail::FixedString, PC_PDB_2019 0x1425dc310):
// std::vector<char> storage + length + inline buffer. Neutral stand-in name: this instantiation's
// Append(const char*) (bnet_impl_detail_FixedString_Append_char_32_0) is not in the symbol map, so the buffer size is unknown.
class LocalFixedString
{
public:
    LocalFixedString(const char* s) : m_length(0)
    {
        m_buffer[0] = 0;
        m_data.clear();
        bnet_impl_detail_FixedString_Append_char_32_0(s);
    }

private:
    void bnet_impl_detail_FixedString_Append_char_32_0(const char* s);     // Append

    std::vector<char> m_data;       // 0x00
    size_t m_length;                // 0x18
    char m_buffer[1];               // 0x20
};

// allocator construct (std allocator interface): placement-new an element from a C string
class Allocator
{
public:
    void std_allocator_traits_construct_bnet_FixedString_32(LocalFixedString* p, const char* const& s);
};

void Allocator::std_allocator_traits_construct_bnet_FixedString_32(LocalFixedString* p, const char* const& s)
{
    ::new (p) LocalFixedString(s);
}
}   // namespace ns_std_allocator_traits_construct_bnet_FixedString_32

// @f4 0x142687eb0
namespace ns_std_Wrap_alloc_construct_bnet_FixedString_32_2 {
// src: PC_PDB_2019 0x142687eb0 (a std allocator construct<T> instantiation that copy-constructs in place; the PDB gives each one's exact name)
void bnet_impl_detail_FixedString_ctor_32_0(void *destination, const void *source);

struct Element {
    char storage[1];
    Element(const Element &other) { bnet_impl_detail_FixedString_ctor_32_0(this, &other); }
};

void std_Wrap_alloc_construct_bnet_FixedString_32_2(void *allocator, Element *where, const Element &value)
{
    (void)allocator;
    ::new (where) Element(value);
}
}   // namespace ns_std_Wrap_alloc_construct_bnet_FixedString_32_2

// @f4 0x142687ee0
namespace ns_std_allocator_traits_construct_bnet_FixedString_32_2 {
// src: PC_PDB_2019 0x142687ee0 (a std allocator construct<T> instantiation that copy-constructs in place; the PDB gives each one's exact name)
void bnet_impl_detail_FixedString_ctor_32_0(void *destination, const void *source);

struct Element {
    char storage[1];
    Element(const Element &other) { bnet_impl_detail_FixedString_ctor_32_0(this, &other); }
};

void std_allocator_traits_construct_bnet_FixedString_32_2(void *allocator, Element *where, const Element &value)
{
    (void)allocator;
    ::new (where) Element(value);
}
}   // namespace ns_std_allocator_traits_construct_bnet_FixedString_32_2

// @f4 0x142687f40
namespace ns_std_Wrap_alloc_destroy_32_0 {
extern void* bnet_impl_detail_ToValue_ctor_helper;

void std_Wrap_alloc_destroy_32_0(void* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        void* value = *((void**)((uintptr_t)apArg2));
        if (value != 0)
        {
            typedef void (*FuncType)(void*);
            FuncType func = reinterpret_cast<FuncType>(bnet_impl_detail_ToValue_ctor_helper);
            func(value);
            *((void**)((uintptr_t)apArg2)) = nullptr;
            *((void**)((uintptr_t)apArg2 + 8)) = nullptr;
            *((void**)((uintptr_t)apArg2 + 0x10)) = nullptr;
        }
    }
}
}   // namespace ns_std_Wrap_alloc_destroy_32_0

// @f4 0x142687f70
namespace ns_std_allocator_traits_destroy_32_0 {
extern void* bnet_impl_detail_ToValue_ctor_helper;

void std_allocator_traits_destroy_32_0(void* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        void* value = *((void**)((uintptr_t)apArg2));
        if (value != 0)
        {
            typedef void (*FuncType)(void*);
            FuncType func = reinterpret_cast<FuncType>(bnet_impl_detail_ToValue_ctor_helper);
            func(value);
            *((void**)((uintptr_t)apArg2)) = nullptr;
            *((void**)((uintptr_t)apArg2 + 8)) = nullptr;
            *((void**)((uintptr_t)apArg2 + 0x10)) = nullptr;
        }
    }
}
}   // namespace ns_std_allocator_traits_destroy_32_0

// @f4 0x142688040
namespace ns_std_vector_insert_32_0 {
struct Element {
    uint8_t bytes[0x40];
};

struct InsertTag {};

struct Iterator {
    Element* ptr;
    Iterator(Element* p) : ptr(p) {}
};

struct Vector;
void std_vector_Insert_32_0(Vector* self, Iterator where, void* a, void* b, InsertTag tag);

struct Vector {
    Element* first;
    Element* last;
    Element* end;

    Iterator std_vector_insert_32_0(Iterator where, void* a, void* b);
};

// src: reasoned
Iterator Vector::std_vector_insert_32_0(Iterator where, void* a, void* b) {
    ptrdiff_t offset = where.ptr - first;
    InsertTag tag;
    std_vector_Insert_32_0(this, where, a, b, tag);
    return Iterator(first + offset);
}
}   // namespace ns_std_vector_insert_32_0

// @f4 0x142688100
namespace ns_std_rotate_bnet_impl_FixedString_32_1_0_bnet_impl_StdAllocator_char {
struct Element {
    char data[0x40];
};
void std_Rotate_32_0(Element* first, Element* middle, Element* last, void* a, void* b);

// Rotates [first, last) at middle (std_Rotate_32_0), returning where first's element ends up.
Element* std_rotate_bnet_impl_FixedString_32_1_0_bnet_impl_StdAllocator_char(Element* first, Element* middle, Element* last)
{
    if (first != middle && middle != last) {
        std_Rotate_32_0(first, middle, last, 0, 0);
    }
    return first + (last - middle);
}
}   // namespace ns_std_rotate_bnet_impl_FixedString_32_1_0_bnet_impl_StdAllocator_char

// @f4 0x142688d80
namespace ns_std_vector_char_bnet_impl_StdAllocator_char_dtor {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void std_vector_char_bnet_impl_StdAllocator_char_dtor(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_std_vector_char_bnet_impl_StdAllocator_char_dtor

// @f4 0x142688db0
namespace ns_std_vector_dtor_32_0 {
void std_vector_Tidy_32_0();

void std_vector_dtor_32_0(void)
{
    std_vector_Tidy_32_0();
    return;
}
}   // namespace ns_std_vector_dtor_32_0

// @f4 0x142689ce0
namespace ns_std_vector_Destroy_32_0 {
extern "C" void (__fastcall* bnet_impl_detail_ToValue_ctor_helper_address)(void* p);

struct Item {
    void* a;
    void* b;
    void* c;
    uint8_t tail[0x28];
};

// src: reasoned name
void __fastcall DestroyRange(Item* unused, Item* first, Item* last) {
    for (Item* it = first; it != last; ++it) {
        if (it && it->a) {
            bnet_impl_detail_ToValue_ctor_helper_address(it->a);
            it->a = 0;
            it->b = 0;
            it->c = 0;
        }
    }
}
}   // namespace ns_std_vector_Destroy_32_0

// @f4 0x142689e30
namespace ns_std_vector_char_bnet_impl_StdAllocator_char_Reallocate {
// Reallocates a vector of pointers to hold exactly the requested capacity, moving the existing elements into the
// new block through the module's allocation hooks (std::vector::_Reallocate shape).

extern "C" void* (*bnet_impl_Memory_s_allocator)(size_t byteCount); // allocation hook
extern "C" void (*bnet_impl_detail_ToValue_ctor_helper_address)(void* block);       // free hook

struct PointerAllocator
{
    void** allocate(size_t count) { return (void**)bnet_impl_Memory_s_allocator(count * sizeof(void*)); }
    void deallocate(void** block, size_t) { bnet_impl_detail_ToValue_ctor_helper_address(block); }
};

struct MoveIteratorTag
{
};

inline MoveIteratorTag PointerCategory(void**, void**)
{
    return MoveIteratorTag();
}

// Uninitialized move of [first, last) into dest; returns the end of the destination range.
void** std_Uninit_move_char_char_bnet_impl_StdAllocator_char_char(void** first, void** last, void** dest, PointerAllocator& allocator, void** valueType,
                     MoveIteratorTag category);

struct PointerVector
{
    void** first;
    void** last;
    void** end;

    void std_vector_char_bnet_impl_StdAllocator_char_Reallocate(size_t newCapacity);
};

void PointerVector::std_vector_char_bnet_impl_StdAllocator_char_Reallocate(size_t newCapacity)
{
    PointerAllocator allocator;
    void** newBlock = allocator.allocate(newCapacity);
    try
    {
        std_Uninit_move_char_char_bnet_impl_StdAllocator_char_char(first, last, newBlock, allocator, (void**)0, PointerCategory(first, newBlock));
    }
    catch (...)
    {
        allocator.deallocate(newBlock, newCapacity);
        throw;
    }
    size_t oldSize = last - first;
    if (first != 0)
        allocator.deallocate(first, end - first);
    end = newBlock + newCapacity;
    last = newBlock + oldSize;
    first = newBlock;
}
}   // namespace ns_std_vector_char_bnet_impl_StdAllocator_char_Reallocate

// @f4 0x142689ec0
namespace ns_std_vector_char_bnet_impl_StdAllocator_char_Reserve {
struct PointerVector
{
    void** first;
    void** last;
    void** limit;

    size_t Size() const { return last - first; }
    size_t Capacity() const { return limit - first; }
    size_t UnusedCapacity() const { return limit - last; }
    size_t MaxSize() const { return SIZE_MAX / sizeof(void*); }

    size_t GrowthCapacity(size_t required) const
    {
        size_t capacity = Capacity();
        capacity = MaxSize() - capacity / 2 < capacity ? 0 : capacity + capacity / 2;
        if (capacity < required)
            capacity = required;
        return capacity;
    }

    void std_vector_char_bnet_impl_StdAllocator_char_Reallocate(size_t capacity);
    void std_vector_char_bnet_impl_StdAllocator_char_Reserve(size_t additional);
};

void PointerVector::std_vector_char_bnet_impl_StdAllocator_char_Reserve(size_t additional)
{
    if (UnusedCapacity() < additional)
    {
        if (MaxSize() - Size() < additional)
            std::_Xlength_error("vector<T> too long");

        return std_vector_char_bnet_impl_StdAllocator_char_Reallocate(GrowthCapacity(Size() + additional));
    }
}
}   // namespace ns_std_vector_char_bnet_impl_StdAllocator_char_Reserve

// @f4 0x142689f50
namespace ns_std_vector_char_bnet_impl_StdAllocator_char_Tidy {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void std_vector_char_bnet_impl_StdAllocator_char_Tidy(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_std_vector_char_bnet_impl_StdAllocator_char_Tidy

// @f4 0x142689f80
namespace ns_std_vector_Tidy_32_0 {
extern "C" void* bnet_impl_detail_ToValue_ctor_helper_address;

struct Cls {
    uint8_t* begin;
    uint8_t* end;
    uint8_t* unk10;
};

extern "C" void std_vector_Tidy_32_0(Cls* self)
{
    uint8_t* rbx = self->begin;
    if (rbx != nullptr) {
        uint8_t* rsi = self->end;
        if (rbx != rsi) {
            do {
                if (rbx != nullptr) {
                    void* rcx = *reinterpret_cast<void**>(rbx);
                    if (rcx != nullptr) {
                        reinterpret_cast<void(*)(void*)>(bnet_impl_detail_ToValue_ctor_helper_address)(rcx);
                        *reinterpret_cast<void**>(rbx) = nullptr;
                        *reinterpret_cast<void**>(rbx + 8) = nullptr;
                        *reinterpret_cast<void**>(rbx + 0x10) = nullptr;
                    }
                }
                rbx += 0x40;
            } while (rbx != rsi);
        }
        reinterpret_cast<void(*)(void*)>(bnet_impl_detail_ToValue_ctor_helper_address)(self->begin);
        self->begin = nullptr;
        self->end = nullptr;
        self->unk10 = nullptr;
    }
}
}   // namespace ns_std_vector_Tidy_32_0

// @f4 0x14268a020
// std_vector_char_bnet_impl_StdAllocator_char_Xlen: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void std_vector_char_bnet_impl_StdAllocator_char_Xlen()
{
    std::_Xlength_error("vector<T> too long");
}

// @f4 0x14268a040
// std_vector_Xlen_32_0: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void std_vector_Xlen_32_0()
{
    std::_Xlength_error("vector<T> too long");
}

// @f4 0x14268a1c0
namespace ns_std_vector_clear_32_0 {
struct Element64
{
    void* text;
    unsigned __int64 length;
    unsigned __int64 capacity;
    char pad[0x28];
};

struct Element64Vector
{
    Element64* first;
    Element64* last;
    Element64* end;

    void std_vector_clear_32_0();  // std::vector<FixedString>::clear  // src: PDB 1.10.155
};

extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* text);

void Element64Vector::std_vector_clear_32_0()
{
    Element64* const lastElement = last;
    if (first != lastElement)
    {
        Element64* element = first;
        do
        {
            if (element != nullptr && element->text != nullptr)
            {
                bnet_impl_detail_ToValue_ctor_helper(element->text);
                element->text = nullptr;
                element->length = 0;
                element->capacity = 0;
            }
            ++element;
        } while (element != lastElement);
        last = first;
    }
    else
    {
        last = first;
    }
}
}   // namespace ns_std_vector_clear_32_0

// @f4 0x14268a380
namespace ns_std_vector_erase_32_0 {
struct Entry {
    void* object;
    void (*release)(void*);
};

struct IteratorTag {};

struct Iterator : IteratorTag {
    Entry* position;
    Iterator() : position(0) {}
    Iterator(Entry* start) : position(start) {}
};

struct EntryArray {
    Entry* first;
    Entry* last;
    Iterator std_vector_erase_32_0(Iterator from, Iterator to);
};

Entry* std_Move_32_0(Entry* from, Entry* to, Entry* dest, IteratorTag tag);
void std_vector_Destroy_32_0(EntryArray* array, Entry* from, Entry* to);
void std_vector_clear_32_0(EntryArray* array);

// Removes the entries in [from, to) and returns an iterator to the entry now at 'from'.
Iterator EntryArray::std_vector_erase_32_0(Iterator from, Iterator to)
{
    if (from.position == first && to.position == last) {
        std_vector_clear_32_0(this);
        return from;
    }
    if (from.position != to.position) {
        Entry* newLast = std_Move_32_0(to.position, last, from.position, from);
        std_vector_Destroy_32_0(this, newLast, last);
        last = newLast;
        return from;
    }
    return from;
}
}   // namespace ns_std_vector_erase_32_0

// @f4 0x14268a530
namespace ns_std_vector_char_bnet_impl_StdAllocator_char_push_back {
struct PointerVector {
    void** first;
    void** last;
    void** end;
};

void std_vector_char_bnet_impl_StdAllocator_char_Reserve(PointerVector* vector, size_t count);

// Appends a copy of an element, handling a source that lies inside the vector.
void std_vector_char_bnet_impl_StdAllocator_char_push_back(PointerVector* vector, void** value)
{
    if (value < vector->last && vector->first <= value) {
        size_t index = value - vector->first;
        if (vector->last == vector->end)
            std_vector_char_bnet_impl_StdAllocator_char_Reserve(vector, 1);
        void** slot = vector->last;
        if (slot)
            *slot = vector->first[index];
    } else {
        if (vector->last == vector->end)
            std_vector_char_bnet_impl_StdAllocator_char_Reserve(vector, 1);
        void** slot = vector->last;
        if (slot)
            *slot = *value;
    }
    ++vector->last;
}
}   // namespace ns_std_vector_char_bnet_impl_StdAllocator_char_push_back

// @f4 0x14268a5c0
namespace ns_std_vector_char_bnet_impl_StdAllocator_char_reserve_2 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Vector {
    void** first;
    void** last;
    void** end;
};
void std_vector_char_bnet_impl_StdAllocator_char_Reallocate(Vector* vector, size_t count);

// Reserves room for count pointers.
void std_vector_char_bnet_impl_StdAllocator_char_reserve_2(Vector* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->first) < count) {
        if (count > 0x1FFFFFFFFFFFFFFF) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_char_bnet_impl_StdAllocator_char_Reallocate(vector, count);
    }
}
}   // namespace ns_std_vector_char_bnet_impl_StdAllocator_char_reserve_2

// @f4 0x14268af70
namespace ns_std_Destroy_range_LocalizationData {
struct Vec {
    void* first;
    void* last;
    void* end;
};

struct Elem {
    Vec a;
    uint8_t pad18[0x30];
    Vec b;
    uint8_t pad_tail[0x138];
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

// Destroys vector pairs across [0x48] stride 0x198.
// src: reasoned name
void DestroyRange(Elem* first, Elem* last) {
    for (; first != last; ++first) {
        DestroyElem(first);
    }
}
}   // namespace ns_std_Destroy_range_LocalizationData

// @f4 0x14268b010
namespace ns_std_Destroy_range_Fulfillment {

extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* handle);


struct HandleBuffer {
    ~HandleBuffer()
    {
        if (handle) {
            bnet_impl_detail_ToValue_ctor_helper(handle);
            handle = 0;
            end = 0;
            capacity = 0;
        }
    }

    void* handle;
    void* end;
    void* capacity;
};

struct Element {
    ~Element()
    {
        if (active)
            active = false;
    }

    uint64_t unk00;
    HandleBuffer buffer;    // +0x8
    char unk20[0x18];
    Details details;        // +0x38
    char unk288[8];
    bool active;            // +0x290
};

void std_Destroy_range_Fulfillment(Element* first, Element* last)
{
    for (; first != last; ++first) {
        if (first)
            first->~Element();
    }
}

}   // namespace ns_std_Destroy_range_Fulfillment

// @f4 0x14268b0a0
namespace ns_std_Alloc_destroy_Fn_Catalog {
extern "C" void* bnet_impl_detail_ToValue_ctor_helper;

struct Cls {
    void* p00;
    void* p08;
    void* p10;
    uint8_t unk18[0x30];
    void* p48;
    void* p50;
    void* p58;
};

extern "C" void std_Alloc_destroy_Fn_Catalog(Cls* self, void* a2, Cls* a3)
{
    if (a3 == nullptr) {
        return;
    }
    void* p = a3->p48;
    if (p != nullptr) {
        reinterpret_cast<void(*)(void*)>(bnet_impl_detail_ToValue_ctor_helper)(p);
        a3->p48 = nullptr;
        a3->p50 = nullptr;
        a3->p58 = nullptr;
    }
    void* q = a3->p00;
    if (q != nullptr) {
        reinterpret_cast<void(*)(void*)>(bnet_impl_detail_ToValue_ctor_helper)(q);
        a3->p00 = nullptr;
        a3->p08 = nullptr;
        a3->p10 = nullptr;
    }
}
}   // namespace ns_std_Alloc_destroy_Fn_Catalog

// @f4 0x14268b100
namespace ns_std_Alloc_destroy_Fn_Fulfillment {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* handle);

class Member_bnet_VCCS_Fulfillment_Details_dtor
{
public:
    ~Member_bnet_VCCS_Fulfillment_Details_dtor();
    char data[0x250];
};

struct HandleHolder
{
    ~HandleHolder()
    {
        if (handle)
        {
            bnet_impl_detail_ToValue_ctor_helper(handle);
            handle = 0;
            res10 = 0;
            res18 = 0;
        }
    }
    void* handle;                       // 0x08
    void* res10;                        // 0x10
    void* res18;                        // 0x18
};

class Elem
{
public:
    ~Elem()
    {
        if (active)
            active = false;
    }
    char pad00[8];
    HandleHolder holder;      // 0x08
    char pad20[0x38 - 0x20];
    Member_bnet_VCCS_Fulfillment_Details_dtor member;        // 0x38
    char pad288[0x290 - 0x38 - 0x250];
    bool active;                        // 0x290
};

void std_Alloc_destroy_Fn_Fulfillment(void* unused0, void* unused1, Elem* p)
{
    if (p)
        p->~Elem();
}
}   // namespace ns_std_Alloc_destroy_Fn_Fulfillment

// @f4 0x14268b180
namespace ns_std_Wrap_alloc_destroy_Catalog {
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

extern "C" void std_Wrap_alloc_destroy_Catalog(std_Wrap_alloc_destroy_ExternalIdAccountInfo_Struct* self, std_Wrap_alloc_destroy_ExternalIdAccountInfo_Struct* obj)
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
}   // namespace ns_std_Wrap_alloc_destroy_Catalog

// @f4 0x14268b1e0
namespace ns_std_allocator_traits_destroy_Catalog {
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

extern "C" void std_allocator_traits_destroy_Catalog(std_Wrap_alloc_destroy_ExternalIdAccountInfo_Struct* self, std_Wrap_alloc_destroy_ExternalIdAccountInfo_Struct* obj)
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
}   // namespace ns_std_allocator_traits_destroy_Catalog

// @f4 0x14268b240
namespace ns_std_Wrap_alloc_destroy_Fulfillment {

extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* handle);


struct HandleBuffer {
    ~HandleBuffer()
    {
        if (handle) {
            bnet_impl_detail_ToValue_ctor_helper(handle);
            handle = 0;
            end = 0;
            capacity = 0;
        }
    }

    void* handle;
    void* end;
    void* capacity;
};

struct Element {
    ~Element()
    {
        if (active)
            active = false;
    }

    uint64_t unk00;
    HandleBuffer buffer;    // +0x8
    char unk20[0x18];
    Details details;        // +0x38
    char unk288[8];
    bool active;            // +0x290
};

// std_Wrap_alloc_destroy_Fulfillment: forwards a request to the object's subobject, then releases
// the object's held data pointers. // src: reasoned name (cleanup path).
void std_Wrap_alloc_destroy_Fulfillment(void* unused, Element* object, uint64_t arg3, uint64_t arg4)
{
    if (object)
        object->~Element();
}

}   // namespace ns_std_Wrap_alloc_destroy_Fulfillment

// @f4 0x14268b2a0
namespace ns_std_allocator_traits_destroy_Fulfillment {

extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* handle);


struct HandleBuffer {
    ~HandleBuffer()
    {
        if (handle) {
            bnet_impl_detail_ToValue_ctor_helper(handle);
            handle = 0;
            end = 0;
            capacity = 0;
        }
    }

    void* handle;
    void* end;
    void* capacity;
};

struct Element {
    ~Element()
    {
        if (active)
            active = false;
    }

    uint64_t unk00;
    HandleBuffer buffer;    // +0x8
    char unk20[0x18];
    Details details;        // +0x38
    char unk288[8];
    bool active;            // +0x290
};

// std_allocator_traits_destroy_Fulfillment: forwards a request to the object's subobject, then releases
// the object's held data pointers. // src: reasoned name (cleanup path).
void std_allocator_traits_destroy_Fulfillment(void* unused, Element* object, uint64_t arg3, uint64_t arg4)
{
    if (object)
        object->~Element();
}

}   // namespace ns_std_allocator_traits_destroy_Fulfillment

// @f4 0x14268bf00
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* apMemory);
void std_vector_Destroy_LocalizationData(void* apThis, void* apFirst, void* apLast);

void std_vector_dtor_LocalizationData(void** apThis)
{
	if (apThis[0])
	{
		std_vector_Destroy_LocalizationData(apThis, apThis[0], apThis[1]);
		bnet_impl_detail_ToValue_ctor_helper(apThis[0]);
		apThis[0] = 0;
		apThis[1] = 0;
		apThis[2] = 0;
	}
}

// @f4 0x14268bf40
namespace ns_std_vector_dtor_Fulfillment {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* apMemory);
void std_vector_Destroy_Fulfillment(void* apThis, void* apFirst, void* apLast);

void std_vector_dtor_Fulfillment(void** apThis)
{
	if (apThis[0])
	{
		std_vector_Destroy_Fulfillment(apThis, apThis[0], apThis[1]);
		bnet_impl_detail_ToValue_ctor_helper(apThis[0]);
		apThis[0] = 0;
		apThis[1] = 0;
		apThis[2] = 0;
	}
}
}   // namespace ns_std_vector_dtor_Fulfillment

// @f4 0x14268cd80
namespace ns_std_vector_Destroy_LocalizationData {
struct Vec {
    void* first;
    void* last;
    void* end;
};

struct Elem {
    Vec a;
    uint8_t pad18[0x30];
    Vec b;
    uint8_t pad_tail[0x138];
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

// Destroys vector pairs across [0x48] stride 0x198.
// src: reasoned name
void DestroyRange(void* unused, Elem* first, Elem* last) {
    for (; first != last; ++first) {
        DestroyElem(first);
    }
}
}   // namespace ns_std_vector_Destroy_LocalizationData

// @f4 0x14268ce10
namespace ns_std_vector_Destroy_Fulfillment {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* a_handle);
void bnet_VCCS_Fulfillment_Details_dtor(void* a_object);

struct Handle
{
	void* m_handle;
	unsigned long long unk08;
	unsigned long long unk10;

	~Handle()
	{
		if (m_handle) {
			bnet_impl_detail_ToValue_ctor_helper(m_handle);
			m_handle = 0;
			unk08 = 0;
			unk10 = 0;
		}
	}
};

struct Inner
{
	~Inner() { bnet_VCCS_Fulfillment_Details_dtor(this); }

	unsigned long long unk00;
	unsigned long long unk08;
	unsigned long long unk10;
	unsigned long long unk18;
	unsigned long long unk20;
	unsigned long long unk28;
	unsigned long long unk30;
	unsigned long long unk38;
	unsigned long long unk40;
	unsigned long long unk48;
	unsigned long long unk50;
	unsigned long long unk58;
	unsigned long long unk60;
	unsigned long long unk68;
	unsigned long long unk70;
	unsigned long long unk78;
	unsigned long long unk80;
	unsigned long long unk88;
	unsigned long long unk90;
	unsigned long long unk98;
	unsigned long long unkA0;
	unsigned long long unkA8;
	unsigned long long unkB0;
	unsigned long long unkB8;
	unsigned long long unkC0;
	unsigned long long unkC8;
	unsigned long long unkD0;
	unsigned long long unkD8;
	unsigned long long unkE0;
	unsigned long long unkE8;
	unsigned long long unkF0;
	unsigned long long unkF8;
	unsigned long long unk100;
	unsigned long long unk108;
	unsigned long long unk110;
	unsigned long long unk118;
	unsigned long long unk120;
	unsigned long long unk128;
	unsigned long long unk130;
	unsigned long long unk138;
	unsigned long long unk140;
	unsigned long long unk148;
	unsigned long long unk150;
	unsigned long long unk158;
	unsigned long long unk160;
	unsigned long long unk168;
	unsigned long long unk170;
	unsigned long long unk178;
	unsigned long long unk180;
	unsigned long long unk188;
	unsigned long long unk190;
	unsigned long long unk198;
	unsigned long long unk1A0;
	unsigned long long unk1A8;
	unsigned long long unk1B0;
	unsigned long long unk1B8;
	unsigned long long unk1C0;
	unsigned long long unk1C8;
	unsigned long long unk1D0;
	unsigned long long unk1D8;
	unsigned long long unk1E0;
	unsigned long long unk1E8;
	unsigned long long unk1F0;
	unsigned long long unk1F8;
	unsigned long long unk200;
	unsigned long long unk208;
	unsigned long long unk210;
	unsigned long long unk218;
	unsigned long long unk220;
	unsigned long long unk228;
	unsigned long long unk230;
	unsigned long long unk238;
	unsigned long long unk240;
	unsigned long long unk248;
};

struct Item
{
	unsigned long long unk00;
	Handle unk08;
	unsigned long long unk20;
	unsigned long long unk28;
	unsigned long long unk30;
	Inner unk38;
	unsigned long long unk288;
	unsigned char unk290;
	unsigned char unk291;
	unsigned char unk292;
	unsigned char unk293;
	unsigned char unk294;
	unsigned char unk295;
	unsigned char unk296;
	unsigned char unk297;

	~Item()
	{
		if (unk290)
			unk290 = 0;
	}
};

struct Allocator
{
};

void std_vector_Destroy_Fulfillment(Allocator* a_alloc, Item* first, Item* last)
{
	for (Item* current = first; current != last; ++current) {
		if (current)
			current->~Item();
	}
}
}   // namespace ns_std_vector_Destroy_Fulfillment

// @f4 0x14268cec0
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* apMemory);
void std_vector_Destroy_LocalizationData(void* apThis, void* apFirst, void* apLast);

void std_vector_Tidy_LocalizationData(void** apThis)
{
	if (apThis[0])
	{
		std_vector_Destroy_LocalizationData(apThis, apThis[0], apThis[1]);
		bnet_impl_detail_ToValue_ctor_helper(apThis[0]);
		apThis[0] = 0;
		apThis[1] = 0;
		apThis[2] = 0;
	}
}

// @f4 0x14268cf00
namespace ns_std_vector_Tidy_Fulfillment {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* apMemory);
void std_vector_Destroy_Fulfillment(void* apThis, void* apFirst, void* apLast);

void std_vector_Tidy_Fulfillment(void** apThis)
{
	if (apThis[0])
	{
		std_vector_Destroy_Fulfillment(apThis, apThis[0], apThis[1]);
		bnet_impl_detail_ToValue_ctor_helper(apThis[0]);
		apThis[0] = 0;
		apThis[1] = 0;
		apThis[2] = 0;
	}
}
}   // namespace ns_std_vector_Tidy_Fulfillment

// @f4 0x14268cfe0
namespace ns_std_vector_clear_Catalog {
extern "C" {
    void std_vector_Destroy_LocalizationData(void* param1, void* param2, void* param3);
}

struct TargetObject {
    void* unk_field_0;
    void* unk_field_1;
};

void std_vector_clear_Catalog(TargetObject* self, void* unk_arg1) {
    void* arg_r8 = self->unk_field_1;
    void* arg_rdx = self->unk_field_0;

    std_vector_Destroy_LocalizationData(self, arg_rdx, arg_r8);

    self->unk_field_0 = self->unk_field_0;

    self->unk_field_1 = self->unk_field_0;
}
}   // namespace ns_std_vector_clear_Catalog

// @f4 0x14268d010
namespace ns_std_vector_clear_Fulfillment {
extern "C" {
    void std_vector_Destroy_Fulfillment(void* param1, void* param2, void* param3);
}

struct TargetObject {
    void* unk_field_0;
    void* unk_field_1;
};

void std_vector_clear_Fulfillment(TargetObject* self, void* unk_arg1) {
    void* arg_r8 = self->unk_field_1;
    void* arg_rdx = self->unk_field_0;

    std_vector_Destroy_Fulfillment(self, arg_rdx, arg_r8);

    self->unk_field_0 = self->unk_field_0;

    self->unk_field_1 = self->unk_field_0;
}
}   // namespace ns_std_vector_clear_Fulfillment

// @f4 0x14268d950
namespace ns_std_Copy_impl_bnet_VCCS_AssociatedMedia_bnet_VCCS_AssociatedMedia {
// src: PC_PDB_2019 0x14268d950
// Copies a range of entries that each hold a key and two fixed-capacity strings.
template<unsigned long long N>
struct FixedStr
{
    char* pStart;
    char* pCur;
    char* pAlloc;
    unsigned long long uiLen;
    char acBuf[N];

    const char* Data() const { const char* p = pStart; if (pAlloc != p) return p; return acBuf; }
    void Clear() { uiLen = 0; acBuf[0] = 0; pCur = pStart; }
    void Append(const char* apData, unsigned long long auiLen);
    FixedStr& operator=(const FixedStr& arOther)
    {
        Clear();
        unsigned long long uiOtherLen = arOther.uiLen;
        Append(arOther.Data(), uiOtherLen);
        return *this;
    }
};

void bnet_impl_detail_FixedString_Append_200_uint64(FixedStr<200>* apThis, const char* apData, unsigned long long auiLen);
void bnet_impl_detail_FixedString_Append_1000_0(FixedStr<1000>* apThis, const char* apData, unsigned long long auiLen);

template<> inline void FixedStr<200>::Append(const char* apData, unsigned long long auiLen) { bnet_impl_detail_FixedString_Append_200_uint64(this, apData, auiLen); }
template<> inline void FixedStr<1000>::Append(const char* apData, unsigned long long auiLen) { bnet_impl_detail_FixedString_Append_1000_0(this, apData, auiLen); }

struct Entry
{
    int iKey;
    FixedStr<200> kName;
    FixedStr<1000> kValue;
};

Entry* std_Copy_impl_bnet_VCCS_AssociatedMedia_bnet_VCCS_AssociatedMedia(const Entry* apFirst, const Entry* apLast, Entry* apDest)
{
    for (; apFirst != apLast; ++apDest, ++apFirst)
        *apDest = *apFirst;
    return apDest;
}
}   // namespace ns_std_Copy_impl_bnet_VCCS_AssociatedMedia_bnet_VCCS_AssociatedMedia

// @f4 0x14268da50
namespace ns_std_Copy_impl {
void bnet_impl_detail_FixedString_Append_40_uint64(void*, const void*, void*);
void bnet_impl_detail_FixedString_Append_300_uint64(void*, const char*, size_t);

struct StringMember
{
    void* data;
    void* size;
    void* limit;
    void* length;
    char buffer[0x28];

    StringMember& operator=(const StringMember& rhs)
    {
        length = 0;
        buffer[0] = 0;
        size = data;
        bnet_impl_detail_FixedString_Append_40_uint64(this, rhs.limit == rhs.data ? rhs.buffer : rhs.data, rhs.length);
        return *this;
    }
};

struct BufferMember
{
    void* data;
    void* size;
    void* limit;
    void* length;
    char buffer[0x18];

    BufferMember& operator=(const BufferMember& rhs)
    {
        length = 0;
        buffer[0] = 0;
        size = data;
        void* pData = rhs.data;
        void* pLength = rhs.length;
        bnet_impl_detail_FixedString_Append_300_uint64(this, rhs.limit == pData ? rhs.buffer : (const char*)rhs.data, (size_t)pLength);
        return *this;
    }
};

struct FieldData
{
    StringMember name;
    BufferMember value;
    char rest[0x118];

    FieldData& operator=(const FieldData& rhs)
    {
        name = rhs.name;
        value = rhs.value;
        return *this;
    }
};

FieldData* std_Copy_impl(FieldData* first, FieldData* last, FieldData* dest)
{
    for (; first != last; ++dest, ++first)
        *dest = *first;
    return dest;
}
}   // namespace ns_std_Copy_impl

// @f4 0x14268db30
namespace ns_std_Copy_impl_bnet_VCCS_Fulfillment_Item_bnet_VCCS_Fulfillment_Item {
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
    template <class U, class A> void construct(U* apWhere, A&& arValue) { ::new (static_cast<void*>(apWhere)) U(std::forward<A>(arValue)); }
    template <class U> void destroy(U* apWhere) { apWhere->~U(); }
};

template <class T, class U>
bool operator==(const StdAllocator<T>&, const StdAllocator<U>&) { return true; }
template <class T, class U>
bool operator!=(const StdAllocator<T>&, const StdAllocator<U>&) { return false; }

}  // namespace _impl
}  // namespace bnet

typedef std::vector<char, bnet::_impl::StdAllocator<char> > CharVector;

// The map's DynFixedString: a FixedString of 16 characters (heap vector, length, characters in place).
class DynFixedString {
public:
    DynFixedString& operator=(const DynFixedString& arOther) {
        Clear();
        Append(arOther.c_str(), arOther.size());
        return *this;
    }
    void Clear() {
        uiLength = 0;
        acBuffer[0] = 0;
        kHeap.clear();
    }
    const char* c_str() const { return kHeap.capacity() ? &*kHeap.begin() : acBuffer; }
    unsigned __int64 size() const { return uiLength; }
    void Append(const char* apText, unsigned __int64 auiLength);

private:
    CharVector kHeap;
    unsigned __int64 uiLength;
    char acBuffer[16];
};

// An optional value: the value and whether it holds one.
template <class T>
struct Optional {
    Optional& operator=(const Optional& arOther) {
        if (bEngaged) {
            if (arOther.bEngaged) {
                Value() = arOther.Value();
            } else {
                Value().~T();
                bEngaged = false;
            }
        } else if (arOther.bEngaged) {
            ::new (&Value()) T(arOther.Value());
            bEngaged = true;
        }
        return *this;
    }
    T& Value() { return *reinterpret_cast<T*>(acValue); }
    const T& Value() const { return *reinterpret_cast<const T*>(acValue); }

    __declspec(align(8)) unsigned char acValue[sizeof(T)];
    bool bEngaged;
};

// The part of a record assigned out of line (0x240 bytes).
struct Details {
    Details& bnet_VCCS_Fulfillment_Details_operator_assign_2(const Details& arOther);   // its copy assignment

    unsigned char acData[0x240];
};

// One 0x298-byte record, assigned member by member.
struct Record {
    Record& operator=(const Record& arOther) {
        iId = arOther.iId;
        kName = arOther.kName;
        kDetails.bnet_VCCS_Fulfillment_Details_operator_assign_2(arOther.kDetails);
        iValue = arOther.iValue;
        bFlag = arOther.bFlag;
        kOptional = arOther.kOptional;
        return *this;
    }

    __int64 iId;                                   // 0x000
    DynFixedString kName;                // 0x008
    Details kDetails;                    // 0x038
    __int64 iValue;                                // 0x278
    bool bFlag;                                    // 0x280
    Optional<unsigned __int64> kOptional;  // 0x288
};

// src: reasoned name 0x14268db30: std::copy's loop over 0x298-byte records (each assigned member by member).
Record* std_Copy_impl_bnet_VCCS_Fulfillment_Item_bnet_VCCS_Fulfillment_Item(const Record* apFirst, const Record* apLast, Record* apDest) {
    for (; apFirst != apLast; ++apDest, ++apFirst)
        *apDest = *apFirst;
    return apDest;
}
}   // namespace ns_std_Copy_impl_bnet_VCCS_Fulfillment_Item_bnet_VCCS_Fulfillment_Item

// @f4 0x14268dc60
namespace ns_std_Copy_impl_bnet_VCCS_Price_bnet_VCCS_Price {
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

}  // namespace _impl
}  // namespace bnet

typedef std::vector<char, bnet::_impl::StdAllocator<char> > CharVector;

// A FixedString of 200 characters: the heap vector, the length and the characters in place.
struct Name {
    Name& operator=(const Name& arOther) {
        Clear();
        bnet_impl_detail_FixedString_Append_200_uint64(arOther.c_str(), arOther.size());
        return *this;
    }
    void Clear() {
        uiLength = 0;
        acBuffer[0] = 0;
        kHeap.clear();
    }
    const char* c_str() const {
        return kHeap.capacity() ? &*kHeap.begin() : acBuffer;
    }
    unsigned __int64 size() const { return uiLength; }
    void bnet_impl_detail_FixedString_Append_200_uint64(const char* apText, unsigned __int64 auiLength);   // Append

    CharVector kHeap;
    unsigned __int64 uiLength;
    char acBuffer[200];
};

// The map's StringRecord: three fixed strings (only their heap vectors matter to its destructor).
struct LocalStringRecord {
    LocalStringRecord(const LocalStringRecord& arOther);
    LocalStringRecord& operator=(const LocalStringRecord& arOther);

    CharVector kFirst;              // 0x00
    unsigned __int64 uiFirstLength;
    char acFirst[0x10];
    CharVector kSecond;             // 0x30
    unsigned __int64 uiSecondLength;
    char acSecond[0x18];
    CharVector kThird;              // 0x68
    unsigned __int64 uiThirdLength;
    char acThird[0x50];
};

// The map's Optional: a StringRecord and whether it holds one.
struct Optional {
    Optional& operator=(const Optional& arOther) {
        if (bEngaged) {
            if (arOther.bEngaged) {
                Value() = arOther.Value();
            } else {
                Value().LocalStringRecord::~LocalStringRecord();
                bEngaged = false;
            }
        } else if (arOther.bEngaged) {
            ::new (&Value()) LocalStringRecord(arOther.Value());
            bEngaged = true;
        }
        return *this;
    }
    LocalStringRecord& Value() { return *reinterpret_cast<LocalStringRecord*>(acValue); }
    const LocalStringRecord& Value() const { return *reinterpret_cast<const LocalStringRecord*>(acValue); }

    unsigned char acValue[sizeof(LocalStringRecord)];
    bool bEngaged;
};

// The part of a record assigned out of line (0x518 bytes).
struct Details {
    Details& bnet_impl_FixedVector_operator_assign_AssociatedMedia(const Details& arOther);   // its copy assignment

    unsigned char acData[0x518];
};

// The common head of a record: its kind and the fields every record carries.
struct RecordHeader {
    int iKind;
    __int64 iFirst;
    __int64 iSecond;
    bool bFlag;
};

// The map's RequestRecord (0x710 bytes), assigned member by member.
class RequestRecord : public RecordHeader {
public:
    RequestRecord(const RequestRecord& arOther);
    RequestRecord& operator=(const RequestRecord& arOther) {
        iKind = arOther.iKind;
        iFirst = arOther.iFirst;
        iSecond = arOther.iSecond;
        bFlag = arOther.bFlag;
        kName = arOther.kName;
        iThird = arOther.iThird;
        iFourth = arOther.iFourth;
        kDetails.bnet_impl_FixedVector_operator_assign_AssociatedMedia(arOther.kDetails);
        kOptional = arOther.kOptional;
        return *this;
    }

    Name kName;           // 0x020
    __int64 iThird;                 // 0x108
    __int64 iFourth;                // 0x110
    Details kDetails;     // 0x118
    Optional kOptional;   // 0x630
};

// src: reasoned name 0x14268dc60: std::copy's loop over the map's RequestRecords (each assigned member by member).
RequestRecord* std_Copy_impl_bnet_VCCS_Price_bnet_VCCS_Price(const RequestRecord* apFirst, const RequestRecord* apLast, RequestRecord* apDest) {
    for (; apFirst != apLast; ++apDest, ++apFirst)
        *apDest = *apFirst;
    return apDest;
}
}   // namespace ns_std_Copy_impl_bnet_VCCS_Price_bnet_VCCS_Price

// @f4 0x14268de10
namespace ns_std_Destroy_range_bnet_VCCS_Catalog_Item {
typedef uint8_t SlotStorage4BD8[0x4bd8];
extern void bnet_VCCS_Catalog_Item_dtor(SlotStorage4BD8*);

// src: REASONED walks the slot range and calls the per-slot cleanup for each nonnull slot.
void DestroySlotRangeOfStride4BD8(SlotStorage4BD8* begin, SlotStorage4BD8* end) {
    for (; begin != end; ++begin) {
        if (begin) {
            bnet_VCCS_Catalog_Item_dtor(begin);
        }
    }
}
}   // namespace ns_std_Destroy_range_bnet_VCCS_Catalog_Item

// @f4 0x14268de50
namespace ns_std_Destroy_range_VCCS_Catalog_Item_Nonscalar_ptr_iterator_tag {
typedef uint8_t SlotStorage4BD8[0x4bd8];
extern void bnet_VCCS_Catalog_Item_dtor(SlotStorage4BD8*);

// src: REASONED walks the slot range and calls the per-slot cleanup for each nonnull slot.
void DestroySlotRangeOfStride4BD8(SlotStorage4BD8* begin, SlotStorage4BD8* end) {
    for (; begin != end; ++begin) {
        if (begin) {
            bnet_VCCS_Catalog_Item_dtor(begin);
        }
    }
}
}   // namespace ns_std_Destroy_range_VCCS_Catalog_Item_Nonscalar_ptr_iterator_tag

// @f4 0x14268dea0
struct Arg;

struct Obj_bnet_VCCS_AssociatedMedia_ctor
{
    Obj_bnet_VCCS_AssociatedMedia_ctor(Arg* arg);
    void* data[2];
};

void std_Alloc_construct_Fn_bnet_VCCS_AssociatedMedia(void* alloc, void* unused, Obj_bnet_VCCS_AssociatedMedia_ctor* dest, Arg* arg)
{
    new (dest) Obj_bnet_VCCS_AssociatedMedia_ctor(arg);
}

// @f4 0x14268dee0
namespace ns_std_Alloc_construct_Fn_bnet_VCCS_Catalog {
class Object_bnet_VCCS_Catalog_LocalizationData_FieldData_ctor
{
public:
    Object_bnet_VCCS_Catalog_LocalizationData_FieldData_ctor(void* arg);
    static void* operator new(size_t, void* p) throw() { return p; }
    char pad[8];
};

void operator delete(void*, void*) throw();

void std_Alloc_construct_Fn_bnet_VCCS_Catalog(void* unused0, void* unused1, void* mem, void* arg)
{
    new (mem) Object_bnet_VCCS_Catalog_LocalizationData_FieldData_ctor(arg);
}
}   // namespace ns_std_Alloc_construct_Fn_bnet_VCCS_Catalog

// @f4 0x14268df30
namespace ns_std_Alloc_construct_Fn_Catalog_Item {
// The element type; its constructor from another element is bnet_VCCS_Catalog_Item_ctor_2.
struct Element;

Element* bnet_VCCS_Catalog_Item_ctor_2(Element* a_this, Element& a_source);

struct Element
{
    void* m_unk00;

    Element(Element&& a_source) { bnet_VCCS_Catalog_Item_ctor_2(this, a_source); }
};

// The element's allocator (stateless, without a construct member of its own).
struct ElementAllocator
{
};

// std::_Alloc_construct's default path for an allocator without construct: a placement new of the element at
// a_where from a_value (nothing when a_where is null). The tag and the allocator are not used.
void std_Alloc_construct_Fn_Catalog_Item(std::_Wrap_int, ElementAllocator&, Element* a_where, Element&& a_value)
{
    ::new (a_where) Element(std::forward<Element>(a_value));
}
}   // namespace ns_std_Alloc_construct_Fn_Catalog_Item

// @f4 0x14268df70
namespace ns_std_Alloc_construct_Fn_bnet_VCCS_Fulfillment {
// The element type; its constructor from another element is bnet_VCCS_Fulfillment_Item_ctor.
struct Element;

Element* bnet_VCCS_Fulfillment_Item_ctor(Element* a_this, Element& a_source);

struct Element
{
    void* m_unk00;

    Element(Element&& a_source) { bnet_VCCS_Fulfillment_Item_ctor(this, a_source); }
};

// The element's allocator (stateless, without a construct member of its own).
struct ElementAllocator
{
};

// std::_Alloc_construct's default path for an allocator without construct: a placement new of the element at
// a_where from a_value (nothing when a_where is null). The tag and the allocator are not used.
void std_Alloc_construct_Fn_bnet_VCCS_Fulfillment(std::_Wrap_int, ElementAllocator&, Element* a_where, Element&& a_value)
{
    ::new (a_where) Element(std::forward<Element>(a_value));
}
}   // namespace ns_std_Alloc_construct_Fn_bnet_VCCS_Fulfillment

// @f4 0x14268dfb0
namespace ns_std_Alloc_construct_Fn_bnet_VCCS_Price {
// The element type; its constructor from another element is bnet_VCCS_Price_ctor.
struct Element;

Element* bnet_VCCS_Price_ctor(Element* a_this, Element& a_source);

struct Element
{
    void* m_unk00;

    Element(Element&& a_source) { bnet_VCCS_Price_ctor(this, a_source); }
};

// The element's allocator (stateless, without a construct member of its own).
struct ElementAllocator
{
};

// std::_Alloc_construct's default path for an allocator without construct: a placement new of the element at
// a_where from a_value (nothing when a_where is null). The tag and the allocator are not used.
void std_Alloc_construct_Fn_bnet_VCCS_Price(std::_Wrap_int, ElementAllocator&, Element* a_where, Element&& a_value)
{
    ::new (a_where) Element(std::forward<Element>(a_value));
}
}   // namespace ns_std_Alloc_construct_Fn_bnet_VCCS_Price

// @f4 0x14268dff0
namespace ns_std_vector_Ucopy_AssociatedMedia {
struct CopiedRecord;
typedef std::_Wrap_alloc<std::allocator<CopiedRecord> > RecordAllocator;
extern CopiedRecord *std_Uninit_copy_AssociatedMedia(const CopiedRecord *first,
    const CopiedRecord *last, CopiedRecord *destination,
    RecordAllocator &allocator, std::_Nonscalar_ptr_iterator_tag tag);
class UninitializedRangeCopier {
public:
  CopiedRecord *std_vector_Ucopy_AssociatedMedia(const CopiedRecord *first,
      const CopiedRecord *last, CopiedRecord *destination);
};
// src: reasoned allocator-aware non-scalar range-copy dispatch.
CopiedRecord *UninitializedRangeCopier::std_vector_Ucopy_AssociatedMedia(
    const CopiedRecord *first, const CopiedRecord *last,
    CopiedRecord *destination) {
  RecordAllocator allocator;
  std::_Nonscalar_ptr_iterator_tag tag;
  return std_Uninit_copy_AssociatedMedia(first, last, destination, allocator,
                     tag);
}
}   // namespace ns_std_vector_Ucopy_AssociatedMedia

// @f4 0x14268e020
namespace ns_std_vector_Ucopy_Catalog {
struct CopiedRecord;
typedef std::_Wrap_alloc<std::allocator<CopiedRecord> > RecordAllocator;
extern CopiedRecord *std_Uninit_copy_Catalog(const CopiedRecord *first,
    const CopiedRecord *last, CopiedRecord *destination,
    RecordAllocator &allocator, std::_Nonscalar_ptr_iterator_tag tag);
class UninitializedRangeCopier {
public:
  CopiedRecord *std_vector_Ucopy_Catalog(const CopiedRecord *first,
      const CopiedRecord *last, CopiedRecord *destination);
};
// src: reasoned allocator-aware non-scalar range-copy dispatch.
CopiedRecord *UninitializedRangeCopier::std_vector_Ucopy_Catalog(
    const CopiedRecord *first, const CopiedRecord *last,
    CopiedRecord *destination) {
  RecordAllocator allocator;
  std::_Nonscalar_ptr_iterator_tag tag;
  return std_Uninit_copy_Catalog(first, last, destination, allocator,
                     tag);
}
}   // namespace ns_std_vector_Ucopy_Catalog

// @f4 0x14268e050
namespace ns_std_vector_Ucopy_Fulfillment {
struct CopiedRecord;
typedef std::_Wrap_alloc<std::allocator<CopiedRecord> > RecordAllocator;
extern CopiedRecord *std_Uninit_copy_Fulfillment(const CopiedRecord *first,
    const CopiedRecord *last, CopiedRecord *destination,
    RecordAllocator &allocator, std::_Nonscalar_ptr_iterator_tag tag);
class UninitializedRangeCopier {
public:
  CopiedRecord *std_vector_Ucopy_Fulfillment(const CopiedRecord *first,
      const CopiedRecord *last, CopiedRecord *destination);
};
// src: reasoned allocator-aware non-scalar range-copy dispatch.
CopiedRecord *UninitializedRangeCopier::std_vector_Ucopy_Fulfillment(
    const CopiedRecord *first, const CopiedRecord *last,
    CopiedRecord *destination) {
  RecordAllocator allocator;
  std::_Nonscalar_ptr_iterator_tag tag;
  return std_Uninit_copy_Fulfillment(first, last, destination, allocator,
                     tag);
}
}   // namespace ns_std_vector_Ucopy_Fulfillment

// @f4 0x14268e080
namespace ns_std_vector_Ucopy_VCCS {
struct CopiedRecord;
typedef std::_Wrap_alloc<std::allocator<CopiedRecord> > RecordAllocator;
extern CopiedRecord *std_Uninit_copy_VCCS_Price_Nonscalar_ptr_iterator_tag(const CopiedRecord *first,
    const CopiedRecord *last, CopiedRecord *destination,
    RecordAllocator &allocator, std::_Nonscalar_ptr_iterator_tag tag);
class UninitializedRangeCopier {
public:
  CopiedRecord *std_vector_Ucopy_VCCS(const CopiedRecord *first,
      const CopiedRecord *last, CopiedRecord *destination);
};
// src: reasoned allocator-aware non-scalar range-copy dispatch.
CopiedRecord *UninitializedRangeCopier::std_vector_Ucopy_VCCS(
    const CopiedRecord *first, const CopiedRecord *last,
    CopiedRecord *destination) {
  RecordAllocator allocator;
  std::_Nonscalar_ptr_iterator_tag tag;
  return std_Uninit_copy_VCCS_Price_Nonscalar_ptr_iterator_tag(first, last, destination, allocator,
                     tag);
}
}   // namespace ns_std_vector_Ucopy_VCCS

// @f4 0x14268e0b0
void std_Uninit_move_Catalog_Item(uintptr_t a, uintptr_t b, uintptr_t c, uint8_t* d, uint64_t e, uint8_t f);

void std_vector_Umove_Catalog_Item(uintptr_t a, uintptr_t b, uintptr_t c, uintptr_t d)
{
    uint64_t holder;
    uint8_t* p = reinterpret_cast<uint8_t*>(&holder);
    std_Uninit_move_Catalog_Item(b, c, d, p, 0, *p);
}

// @f4 0x14268e0f0
namespace ns_std_Uninit_copy_AssociatedMedia {
void bnet_VCCS_AssociatedMedia_ctor(void* dst, void* src);
extern "C" void std_Wrap_alloc_destroy_AssociatedMedia(void* alloc, void* elem);

struct Elem {
    uint8_t unk00[0x4f8];
    __forceinline Elem(Elem& o) { bnet_VCCS_AssociatedMedia_ctor(this, &o); }
};

struct Alloc {
    void destroy(Elem* p) { std_Wrap_alloc_destroy_AssociatedMedia(this, p); }
};

Elem* std_Uninit_copy_AssociatedMedia(Elem* _First, Elem* _Last, Elem* _Dest, Alloc& _Al) {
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
}   // namespace ns_std_Uninit_copy_AssociatedMedia

// @f4 0x14268e160
namespace ns_std_Uninit_copy_Catalog {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* p);   // the Bethesda.net free function

// src: unknown helper called by the original cleanup funclet (no name in f4decomp_symbols.json)
void std_Wrap_alloc_destroy_Catalog(void* alloc, void* value);

namespace bnet
{
namespace _impl
{
    // src: RTTI (bnet::_impl::StdAllocator<T>, reduced)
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
        void deallocate(T* p, size_t) { bnet_impl_detail_ToValue_ctor_helper(p); }

        void destroy(T* p) { std_Wrap_alloc_destroy_Catalog(this, p); }
    };

    // src: RTTI (bnet::_impl::FixedString<N, ..., Alloc>, reduced)
    template <unsigned int N>
    class FixedString
    {
    public:
        ~FixedString()
        {
            if (m_begin)
            {
                bnet_impl_detail_ToValue_ctor_helper(m_begin);
                m_begin = 0;
                m_end = 0;
                m_capacity = 0;
            }
        }

        char* m_begin;      // 00 heap text once it no longer fits m_local
        char* m_end;        // 08
        char* m_capacity;   // 10
        size_t m_length;    // 18
        char m_local[N];    // 20
    };
}
}

// src: placeholder for the 0x14268ed30 copy constructor (its real symbol is bound to that address)
struct bnet_VCCS_Catalog_LocalizationData_FieldData_ctor
{
    bnet_VCCS_Catalog_LocalizationData_FieldData_ctor(const bnet_VCCS_Catalog_LocalizationData_FieldData_ctor& other);

    bnet::_impl::FixedString<40> m_name;     // 000
    bnet::_impl::FixedString<304> m_value;   // 048
};

namespace bnet
{
    class HttpField : public bnet_VCCS_Catalog_LocalizationData_FieldData_ctor
    {
    };
}

template bnet::HttpField* std::_Uninit_copy<const bnet::HttpField*, bnet::HttpField*, bnet::_impl::StdAllocator<bnet::HttpField> >(
    const bnet::HttpField*, const bnet::HttpField*, bnet::HttpField*, std::_Wrap_alloc<bnet::_impl::StdAllocator<bnet::HttpField> >&,
    std::_Nonscalar_ptr_iterator_tag);
}   // namespace ns_std_Uninit_copy_Catalog

// @f4 0x14268e1d0
namespace ns_std_Uninit_copy_Fulfillment {
void bnet_VCCS_Fulfillment_Item_ctor(void* dst, void* src);
extern "C" void std_Wrap_alloc_destroy_Fulfillment(void* alloc, void* elem);

struct Elem {
    uint8_t unk00[0x298];
    __forceinline Elem(Elem& o) { bnet_VCCS_Fulfillment_Item_ctor(this, &o); }
};

struct Alloc {
    void destroy(Elem* p) { std_Wrap_alloc_destroy_Fulfillment(this, p); }
};

Elem* std_Uninit_copy_Fulfillment(Elem* _First, Elem* _Last, Elem* _Dest, Alloc& _Al) {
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
}   // namespace ns_std_Uninit_copy_Fulfillment

// @f4 0x14268e240
namespace ns_std_Uninit_copy_VCCS_Price_Nonscalar_ptr_iterator_tag {
// src: Copy constructor symbol and element stride. Record contents are opaque.
class RequestRecord
{
public:
    RequestRecord(const RequestRecord&);
    ~RequestRecord();

private:
    std::aligned_storage<0x710, 8>::type data;
};

void bnet_VCCS_Price_dtor(RequestRecord* record);

// src: PDB 1.10.155
// std::_Uninit_copy for non-scalar pointers. The copy constructor identifies RequestRecord.
RequestRecord* std_Uninit_copy_VCCS_Price_Nonscalar_ptr_iterator_tag(RequestRecord* first, RequestRecord* last,
    RequestRecord* destination, std::_Wrap_alloc<std::allocator<RequestRecord> >& allocator,
    std::_Nonscalar_ptr_iterator_tag)
{
    RequestRecord* begin = destination;
    try
    {
        // Q14: Advance the constructed range before advancing the source.
        for (; first != last; ++destination, ++first)
            allocator.construct(destination, *first);
    }
    catch (...)
    {
        for (; begin != destination; ++begin)
            if (begin)
                bnet_VCCS_Price_dtor(begin);
        throw;
    }
    return destination;
}
}   // namespace ns_std_Uninit_copy_VCCS_Price_Nonscalar_ptr_iterator_tag

// @f4 0x14268e2a0
namespace ns_std_Uninit_move_Catalog_Item {
extern "C" void bnet_VCCS_Catalog_Item_dtor(void*);

namespace bnet_VCCS_Catalog_Item_ctor_2 {
struct Elem {
    uint8_t data[0x4bd8];
    Elem(const Elem& other);
    ~Elem() { bnet_VCCS_Catalog_Item_dtor(this); }
};
} // namespace bnet_VCCS_Catalog_Item_ctor_2

bnet_VCCS_Catalog_Item_ctor_2::Elem* std_Uninit_move_Catalog_Item(
    bnet_VCCS_Catalog_Item_ctor_2::Elem* first,
    bnet_VCCS_Catalog_Item_ctor_2::Elem* last,
    bnet_VCCS_Catalog_Item_ctor_2::Elem* dest) {
    bnet_VCCS_Catalog_Item_ctor_2::Elem* next = dest;
    try {
        for (; first != last; ++dest, ++first) {
            ::new (dest) bnet_VCCS_Catalog_Item_ctor_2::Elem(*first);
        }
    } catch (...) {
        for (; next != dest; ++next) {
            if (next) {
                next->~Elem();
            }
        }
        throw;
    }
    return dest;
}
}   // namespace ns_std_Uninit_move_Catalog_Item

// @f4 0x14268e300
namespace ns_std_Uninitialized_copy_AssociatedMedia {
struct Tag
{
};
void std_Uninit_copy_AssociatedMedia(void* apA, void* apB, void* apC, void* apD, Tag aTag);

void std_Uninitialized_copy_AssociatedMedia(void* apA, void* apB, void* apC, void* apD)
{
	Tag kTag;
	std_Uninit_copy_AssociatedMedia(apA, apB, apC, apD, kTag);
}
}   // namespace ns_std_Uninitialized_copy_AssociatedMedia

// @f4 0x14268e320
namespace ns_std_Uninitialized_copy_Catalog {
struct Tag
{
};
void std_Uninit_copy_Catalog(void* apA, void* apB, void* apC, void* apD, Tag aTag);

void std_Uninitialized_copy_Catalog(void* apA, void* apB, void* apC, void* apD)
{
	Tag kTag;
	std_Uninit_copy_Catalog(apA, apB, apC, apD, kTag);
}
}   // namespace ns_std_Uninitialized_copy_Catalog

// @f4 0x14268e340
namespace ns_std_Uninitialized_copy_Fulfillment {
struct Tag
{
};
void std_Uninit_copy_Fulfillment(void* apA, void* apB, void* apC, void* apD, Tag aTag);

void std_Uninitialized_copy_Fulfillment(void* apA, void* apB, void* apC, void* apD)
{
	Tag kTag;
	std_Uninit_copy_Fulfillment(apA, apB, apC, apD, kTag);
}
}   // namespace ns_std_Uninitialized_copy_Fulfillment

// @f4 0x14268e360
namespace ns_std_Uninitialized_copy_bnet_VCCS_Price {
struct Tag
{
};
void std_Uninit_copy_VCCS_Price_Nonscalar_ptr_iterator_tag(void* apA, void* apB, void* apC, void* apD, Tag aTag);

void std_Uninitialized_copy_bnet_VCCS_Price(void* apA, void* apB, void* apC, void* apD)
{
	Tag kTag;
	std_Uninit_copy_VCCS_Price_Nonscalar_ptr_iterator_tag(apA, apB, apC, apD, kTag);
}
}   // namespace ns_std_Uninitialized_copy_bnet_VCCS_Price

// @f4 0x14268e380
namespace ns_std_Uninitialized_move_Catalog_Item {
// std_Uninitialized_move_Catalog_Item: passes its four arguments on to std_Uninit_move_Catalog_Item with a null fifth argument and an empty tag object
// (passed by value, which is why the call is not a tail jump).
// src: reasoned (name unknown)

struct Tag {
};

void std_Uninit_move_Catalog_Item(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, void* a_extra, Tag a_tag);

void std_Uninitialized_move_Catalog_Item(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4)
{
    Tag tag;
    std_Uninit_move_Catalog_Item(a_arg1, a_arg2, a_arg3, a_arg4, 0, tag);
}
}   // namespace ns_std_Uninitialized_move_Catalog_Item

// @f4 0x14268e3c0
namespace ns_std_Wrap_alloc_construct_bnet_VCCS_AssociatedMedia {
// addr: 0x1426d1710
// src: reasoned

struct S_bnet_VCCS_AssociatedMedia_ctor
{
    S_bnet_VCCS_AssociatedMedia_ctor(const S_bnet_VCCS_AssociatedMedia_ctor& other);
};

void std_Wrap_alloc_construct_bnet_VCCS_AssociatedMedia(void* unused, S_bnet_VCCS_AssociatedMedia_ctor* ptr, const S_bnet_VCCS_AssociatedMedia_ctor& val)
{
    ::new (ptr) S_bnet_VCCS_AssociatedMedia_ctor(val);
}
}   // namespace ns_std_Wrap_alloc_construct_bnet_VCCS_AssociatedMedia

// @f4 0x14268e3f0
namespace ns_std_allocator_traits_construct_bnet_VCCS_AssociatedMedia {
// addr: 0x1426d1710
// src: reasoned

struct S_bnet_VCCS_AssociatedMedia_ctor
{
    S_bnet_VCCS_AssociatedMedia_ctor(const S_bnet_VCCS_AssociatedMedia_ctor& other);
};

void std_allocator_traits_construct_bnet_VCCS_AssociatedMedia(void* unused, S_bnet_VCCS_AssociatedMedia_ctor* ptr, const S_bnet_VCCS_AssociatedMedia_ctor& val)
{
    ::new (ptr) S_bnet_VCCS_AssociatedMedia_ctor(val);
}
}   // namespace ns_std_allocator_traits_construct_bnet_VCCS_AssociatedMedia

// @f4 0x14268e420
namespace ns_std_Wrap_alloc_construct_bnet_VCCS_Catalog {
// src: PC_PDB_2019 0x14268e420 (a std allocator construct<T> instantiation that copy-constructs in place; the PDB gives each one's exact name)
void bnet_VCCS_Catalog_LocalizationData_FieldData_ctor(void *destination, const void *source);

struct Element {
    char storage[1];
    Element(const Element &other) { bnet_VCCS_Catalog_LocalizationData_FieldData_ctor(this, &other); }
};

void std_Wrap_alloc_construct_bnet_VCCS_Catalog(void *allocator, Element *where, const Element &value)
{
    (void)allocator;
    ::new (where) Element(value);
}
}   // namespace ns_std_Wrap_alloc_construct_bnet_VCCS_Catalog

// @f4 0x14268e450
namespace ns_std_allocator_traits_construct_bnet_VCCS_Catalog {
// src: PC_PDB_2019 0x14268e450 (a std allocator construct<T> instantiation that copy-constructs in place; the PDB gives each one's exact name)
void bnet_VCCS_Catalog_LocalizationData_FieldData_ctor(void *destination, const void *source);

struct Element {
    char storage[1];
    Element(const Element &other) { bnet_VCCS_Catalog_LocalizationData_FieldData_ctor(this, &other); }
};

void std_allocator_traits_construct_bnet_VCCS_Catalog(void *allocator, Element *where, const Element &value)
{
    (void)allocator;
    ::new (where) Element(value);
}
}   // namespace ns_std_allocator_traits_construct_bnet_VCCS_Catalog

// @f4 0x14268e480
namespace ns_std_Wrap_alloc_construct_Catalog_Item {
// src: PC_PDB_2019 0x14268e480 (a std allocator construct<T> instantiation that copy-constructs in place; the PDB gives each one's exact name)
void bnet_VCCS_Catalog_Item_ctor_2(void *destination, const void *source);

struct Element {
    char storage[1];
    Element(const Element &other) { bnet_VCCS_Catalog_Item_ctor_2(this, &other); }
};

void std_Wrap_alloc_construct_Catalog_Item(void *allocator, Element *where, const Element &value)
{
    (void)allocator;
    ::new (where) Element(value);
}
}   // namespace ns_std_Wrap_alloc_construct_Catalog_Item

// @f4 0x14268e4b0
namespace ns_std_allocator_traits_construct_Catalog_Item {
// src: PC_PDB_2019 0x14268e4b0 (a std allocator construct<T> instantiation that copy-constructs in place; the PDB gives each one's exact name)
void bnet_VCCS_Catalog_Item_ctor_2(void *destination, const void *source);

struct Element {
    char storage[1];
    Element(const Element &other) { bnet_VCCS_Catalog_Item_ctor_2(this, &other); }
};

void std_allocator_traits_construct_Catalog_Item(void *allocator, Element *where, const Element &value)
{
    (void)allocator;
    ::new (where) Element(value);
}
}   // namespace ns_std_allocator_traits_construct_Catalog_Item

// @f4 0x14268e4e0
namespace ns_std_Wrap_alloc_construct_bnet_VCCS_Fulfillment {
class Element_bnet_VCCS_Fulfillment_Item_ctor
{
public:
    Element_bnet_VCCS_Fulfillment_Item_ctor(const Element_bnet_VCCS_Fulfillment_Item_ctor& other);
    char data[0x10];
};

class Allocator
{
public:
    void std_Wrap_alloc_construct_bnet_VCCS_Fulfillment(Element_bnet_VCCS_Fulfillment_Item_ctor* ptr, const Element_bnet_VCCS_Fulfillment_Item_ctor& value);
};

void Allocator::std_Wrap_alloc_construct_bnet_VCCS_Fulfillment(Element_bnet_VCCS_Fulfillment_Item_ctor* ptr, const Element_bnet_VCCS_Fulfillment_Item_ctor& value)
{
    ::new (ptr) Element_bnet_VCCS_Fulfillment_Item_ctor(value);
}
}   // namespace ns_std_Wrap_alloc_construct_bnet_VCCS_Fulfillment

// @f4 0x14268e510
namespace ns_std_allocator_traits_construct_bnet_VCCS_Fulfillment {
// src: PC_PDB_2019 0x14268e510 (a std allocator construct<T> instantiation that copy-constructs in place; the PDB gives each one's exact name)
void bnet_VCCS_Fulfillment_Item_ctor(void *destination, const void *source);

struct Element {
    char storage[1];
    Element(const Element &other) { bnet_VCCS_Fulfillment_Item_ctor(this, &other); }
};

void std_allocator_traits_construct_bnet_VCCS_Fulfillment(void *allocator, Element *where, const Element &value)
{
    (void)allocator;
    ::new (where) Element(value);
}
}   // namespace ns_std_allocator_traits_construct_bnet_VCCS_Fulfillment

// @f4 0x14268e540
namespace ns_std_Wrap_alloc_construct_bnet_VCCS_Price {
// src: PC_PDB_2019 0x14268e540 (a std allocator construct<T> instantiation that copy-constructs in place; the PDB gives each one's exact name)
void bnet_VCCS_Price_ctor(void *destination, const void *source);

struct Element {
    char storage[1];
    Element(const Element &other) { bnet_VCCS_Price_ctor(this, &other); }
};

void std_Wrap_alloc_construct_bnet_VCCS_Price(void *allocator, Element *where, const Element &value)
{
    (void)allocator;
    ::new (where) Element(value);
}
}   // namespace ns_std_Wrap_alloc_construct_bnet_VCCS_Price

// @f4 0x14268e570
namespace ns_std_allocator_traits_construct_bnet_VCCS_Price {
class Elem_bnet_VCCS_Price_ctor
{
public:
    Elem_bnet_VCCS_Price_ctor(const Elem_bnet_VCCS_Price_ctor& other);
    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}
    char data[0x710];
};

void std_allocator_traits_construct_bnet_VCCS_Price(void* unused, Elem_bnet_VCCS_Price_ctor* dest, const Elem_bnet_VCCS_Price_ctor& src)
{
    new (dest) Elem_bnet_VCCS_Price_ctor(src);
}
}   // namespace ns_std_allocator_traits_construct_bnet_VCCS_Price

// @f4 0x14268f880
namespace ns_std_vector_dtor_Catalog_Item {
extern void (*bnet_impl_detail_ToValue_ctor_helper_address)(void*);

struct Elem {
    uint64_t raw[0x4bd8 / 8];
};

struct Vec {
    Elem* first;
    Elem* last;
    Elem* end;

    void std_vector_dtor_Catalog_Item();
};

void bnet_VCCS_Catalog_Item_dtor(Elem* p);

// src: reasoned name (destroy and free element range)
void Vec::std_vector_dtor_Catalog_Item() {
    Elem* p = first;
    if (p) {
        for (Elem* q = last; p != q; ++p) {
            if (p) {
                bnet_VCCS_Catalog_Item_dtor(p);
            }
        }
        bnet_impl_detail_ToValue_ctor_helper_address(first);
        first = 0;
        last = 0;
        end = 0;
    }
}
}   // namespace ns_std_vector_dtor_Catalog_Item

// @f4 0x142690050
namespace ns_std_vector_operator_assign_AssociatedMedia {
// src: PDB 1.10.155
namespace bnet {
namespace VCCS {
    class AssociatedMedia {
        // Only the size of the media record is known here.
        uint8_t data[1272];
    };
}

namespace _impl {
template <class T> class StdAllocator {};
}
}

typedef bnet::VCCS::AssociatedMedia Media;
typedef bnet::_impl::StdAllocator<Media> MediaAllocator;

namespace std {
template <class T, class Allocator> class vector;

template <> class vector<Media, MediaAllocator> {
public:
    vector& operator=(const vector& rhs);

private:
    Media* first;
    Media* last;
    Media* end;
};
}

typedef std::vector<Media, MediaAllocator> MediaVector;

extern "C" {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* ptr);
void std_vector_Destroy_AssociatedMedia(MediaVector* self, Media* first, Media* last);
void std_vector_Tidy_AssociatedMedia(MediaVector* self);
Media* std_Copy_impl_bnet_VCCS_AssociatedMedia_bnet_VCCS_AssociatedMedia(Media* first, Media* last, Media* dst, MediaAllocator tag) throw(...);
Media* std_Uninit_copy_AssociatedMedia(Media* first, Media* last, Media* dst, MediaAllocator* alloc, MediaAllocator tag) throw(...);
bool std_vector_Buy_AssociatedMedia(MediaVector* self, size_t count) throw(...);
}

// src: PDB 1.10.155
MediaVector& MediaVector::operator=(const MediaVector& rhs) {
    if (this != &rhs) {
        if (rhs.first == rhs.last) {
            std_vector_Destroy_AssociatedMedia(this, first, last);
            last = first;
        } else if (static_cast<size_t>(rhs.last - rhs.first) <= static_cast<size_t>(last - first)) {
            MediaAllocator tag;
            Media* copyEnd = std_Copy_impl_bnet_VCCS_AssociatedMedia_bnet_VCCS_AssociatedMedia(rhs.first, rhs.last, first, tag);
            std_vector_Destroy_AssociatedMedia(this, copyEnd, last);
            last = first + (rhs.last - rhs.first);
        } else if (static_cast<size_t>(rhs.last - rhs.first) <= static_cast<size_t>(end - first)) {
            MediaAllocator tag;
            Media* mid = rhs.first + (last - first);
            std_Copy_impl_bnet_VCCS_AssociatedMedia_bnet_VCCS_AssociatedMedia(rhs.first, mid, first, tag);
            last = std_Uninit_copy_AssociatedMedia(mid, rhs.last, last, &tag, tag);
        } else {
            if (first) {
                std_vector_Destroy_AssociatedMedia(this, first, last);
                bnet_impl_detail_ToValue_ctor_helper(first);
            }
            if (std_vector_Buy_AssociatedMedia(this, static_cast<size_t>(rhs.last - rhs.first))) {
                try {
                    MediaAllocator tag;
                    MediaAllocator alloc;
                    last = std_Uninit_copy_AssociatedMedia(rhs.first, rhs.last, first, &alloc, tag);
                } catch (...) {
                    std_vector_Tidy_AssociatedMedia(this);
                    throw;
                }
            }
        }
    }
    return *this;
}
}   // namespace ns_std_vector_operator_assign_AssociatedMedia

// @f4 0x142690220
namespace ns_std_vector_operator_assign_Catalog {
// std::vector<char,bnet::_impl::StdAllocator<char> >, the dynamic tail of a FixedString.  // src: PDB 1.10.155
struct LocalizationCharVector
{
    char* _Myfirst;     // start of the text
    char* _Mylast;      // end of the text
    char* _Myend;       // end of the allocated storage
};

// bnet::_impl::_detail::FixedString<char,40,1,1,bnet::_impl::StdAllocator<char> >  // src: PDB 1.10.155
struct LocalizationKeyString
{
    LocalizationCharVector m_dynamicBuffer;
    unsigned __int64 m_length;
    char m_buffer[40];
};

// bnet::_impl::_detail::FixedString<char,300,1,1,bnet::_impl::StdAllocator<char> >  // src: PDB 1.10.155
struct LocalizationValueString
{
    LocalizationCharVector m_dynamicBuffer;
    unsigned __int64 m_length;
    char m_buffer[300];
};

// bnet::VCCS::Catalog::LocalizationData::FieldData: the key and the value of one table row.
// src: PDB 1.10.155
struct LocalizationFieldData
{
    LocalizationKeyString m_key;
    LocalizationValueString m_value;
};

// bnet::_impl::StdAllocator<FieldData>: no state, so it takes no room in the vector.
struct LocalizationFieldDataAllocator
{
    LocalizationFieldDataAllocator() {}
};

// The tag whose type selects the element-by-element copy over a plain block copy.
struct LocalizationNonScalarTag
{
    LocalizationNonScalarTag() {}
};

class LocalizationFieldDataVector;

// std::vector<FieldData>::_Destroy, the destructor of a range of elements.
void std_vector_Destroy_LocalizationData(LocalizationFieldDataVector* apVector, LocalizationFieldData* apFirst,
                   LocalizationFieldData* apLast);
// std::_Copy_impl<FieldData*, FieldData*>: assignment copy over elements that already exist.
LocalizationFieldData* std_Copy_impl(LocalizationFieldData* apFirst, LocalizationFieldData* apLast,
                                     LocalizationFieldData* apDest, LocalizationNonScalarTag aTag);
// std::_Uninit_copy<FieldData*, FieldData*, StdAllocator>: copy construction of new elements.
LocalizationFieldData* std_Uninit_copy_Catalog(LocalizationFieldData* apFirst, LocalizationFieldData* apLast,
                                     LocalizationFieldData* apDest, LocalizationFieldDataAllocator& arAllocator,
                                     LocalizationNonScalarTag aTag);
// std::vector<FieldData>::_Buy: takes storage for the given number of elements.
bool std_vector_Buy_Catalog(LocalizationFieldDataVector* apVector, unsigned __int64 auiCapacity);
// std::vector<FieldData>::_Tidy: releases the elements and their storage.
void std_vector_Tidy_LocalizationData(LocalizationFieldDataVector* apVector);

// bnet's own deallocator, called with the block to release.
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* apBlock);

// std::vector<bnet::VCCS::Catalog::LocalizationData::FieldData,
//            bnet::_impl::StdAllocator<bnet::VCCS::Catalog::LocalizationData::FieldData> >  // src: PDB 1.10.155
class LocalizationFieldDataVector
{
public:
    typedef LocalizationFieldData* pointer;
    typedef unsigned __int64 size_type;

    size_type size() const { return _Mylast - _Myfirst; }
    size_type capacity() const { return _Myend - _Myfirst; }

    LocalizationFieldDataVector& operator=(const LocalizationFieldDataVector& arRight);

    pointer _Myfirst;   // start of the used elements
    pointer _Mylast;    // end of the used elements
    pointer _Myend;     // end of the allocated storage
};

// Copy assignment: assign over the elements that fit the storage the vector already has, and only take new
// storage when the source is longer than the capacity.  // src: PDB 1.10.155
LocalizationFieldDataVector& LocalizationFieldDataVector::operator=(const LocalizationFieldDataVector& arRight)
{
    if (this == &arRight)
        return *this;

    pointer pSourceBegin = arRight._Myfirst;
    pointer pSourceEnd = arRight._Mylast;
    if (pSourceBegin == pSourceEnd)
    {   // nothing to copy: drop the elements, keep the storage
        std_vector_Destroy_LocalizationData(this, _Myfirst, _Mylast);
        _Mylast = _Myfirst;
    }
    else if (arRight.size() <= size())
    {   // enough elements in place: assign over them, then destroy the tail
        pointer pCopied = std_Copy_impl(arRight._Myfirst, arRight._Mylast, _Myfirst, LocalizationNonScalarTag());
        std_vector_Destroy_LocalizationData(this, pCopied, _Mylast);
        _Mylast = _Myfirst + arRight.size();
    }
    else if (arRight.size() <= capacity())
    {   // the storage is long enough: assign over the elements in place, build the rest at the end
        pointer pMiddle = arRight._Myfirst + size();
        std_Copy_impl(arRight._Myfirst, pMiddle, _Myfirst, LocalizationNonScalarTag());
        _Mylast = std_Uninit_copy_Catalog(pMiddle, arRight._Mylast, _Mylast, LocalizationFieldDataAllocator(),
                                LocalizationNonScalarTag());
    }
    else
    {   // too long for the storage: give the old block back, take a new one and build every element in it
        if (_Myfirst != 0)
        {
            std_vector_Destroy_LocalizationData(this, _Myfirst, _Mylast);
            bnet_impl_detail_ToValue_ctor_helper(_Myfirst);
        }

        if (std_vector_Buy_Catalog(this, arRight.size()))
        {
            try
            {
                _Mylast = std_Uninit_copy_Catalog(arRight._Myfirst, arRight._Mylast, _Myfirst,
                                        LocalizationFieldDataAllocator(), LocalizationNonScalarTag());
            }
            catch (...)
            {   // an element could not be built: give the new storage back
                std_vector_Tidy_LocalizationData(this);
                throw;
            }
        }
    }

    return *this;
}
}   // namespace ns_std_vector_operator_assign_Catalog

// @f4 0x1426903f0
namespace ns_std_vector_operator_assign_Fulfillment {
// src: PDB 1.10.155
namespace bnet {
    namespace VCCS {
        class Fulfillment {
        public:
            class Item {
                // Only the item stride is known. Copies and destruction use the range helpers.
                std::aligned_storage<664, 8>::type storage;
            };
        };
    }

    namespace _impl {
        template <class T> class StdAllocator {};
    }
}

typedef bnet::VCCS::Fulfillment::Item Item;
typedef bnet::_impl::StdAllocator<Item> ItemAllocator;

// src: PDB 1.10.155
namespace std {
    template <class T, class Allocator> class vector;

    template <> class vector<Item, ItemAllocator> {
        Item* first;
        Item* last;
        Item* end;

    public:
        vector& operator=(const vector& rhs);
    };
}

typedef std::vector<Item, ItemAllocator> ItemVector;

extern "C" {
    extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* ptr);
    void std_vector_Destroy_Fulfillment(ItemVector* self, Item* first, Item* last);
    void std_vector_Tidy_Fulfillment(ItemVector* self);
    Item* std_Copy_impl_bnet_VCCS_Fulfillment_Item_bnet_VCCS_Fulfillment_Item(Item* first, Item* last, Item* dst, ItemAllocator tag);
    Item* std_Uninit_copy_Fulfillment(Item* first, Item* last, Item* dst, ItemAllocator* alloc, ItemAllocator tag);
    bool std_vector_Buy_Fulfillment(ItemVector* self, size_t count);
}

// src: PDB 1.10.155
ItemVector& ItemVector::operator=(const ItemVector& rhs) {
    if (this != &rhs) {
        if (rhs.first == rhs.last) {
            std_vector_Destroy_Fulfillment(this, first, last);
            last = first;
        } else if (static_cast<size_t>(rhs.last - rhs.first) <= static_cast<size_t>(last - first)) {
            ItemAllocator tag;
            Item* copyEnd = std_Copy_impl_bnet_VCCS_Fulfillment_Item_bnet_VCCS_Fulfillment_Item(rhs.first, rhs.last, first, tag);
            std_vector_Destroy_Fulfillment(this, copyEnd, last);
            last = first + (rhs.last - rhs.first);
        } else if (static_cast<size_t>(rhs.last - rhs.first) <= static_cast<size_t>(end - first)) {
            ItemAllocator tag;
            Item* mid = rhs.first + (last - first);
            std_Copy_impl_bnet_VCCS_Fulfillment_Item_bnet_VCCS_Fulfillment_Item(rhs.first, mid, first, tag);
            last = std_Uninit_copy_Fulfillment(mid, rhs.last, last, &tag, tag);
        } else {
            if (first) {
                std_vector_Destroy_Fulfillment(this, first, last);
                bnet_impl_detail_ToValue_ctor_helper(first);
            }
            if (std_vector_Buy_Fulfillment(this, static_cast<size_t>(rhs.last - rhs.first))) {
                try {
                    ItemAllocator tag;
                    ItemAllocator allocator;
                    last = std_Uninit_copy_Fulfillment(rhs.first, rhs.last, first, &allocator, tag);
                } catch (...) {
                    std_vector_Tidy_Fulfillment(this);
                    throw;
                }
            }
        }
    }
    return *this;
}
}   // namespace ns_std_vector_operator_assign_Fulfillment

// @f4 0x1426905c0
namespace ns_std_vector_operator_assign_VCCS_Price {
// src: PDB 1.10.155
namespace bnet {
    class VCCS {
    public:
        class Price {
            uint8_t data[1808];
        };
    };

    namespace _impl {
        template <class T> class StdAllocator {};
    }
}

typedef bnet::VCCS::Price Price;
typedef bnet::_impl::StdAllocator<Price> PriceAllocator;

namespace std {
    template <class T, class Alloc> class vector;
    template <> class vector<Price, PriceAllocator> {
    public:
        Price* first;
        Price* last;
        Price* end;

        vector& operator=(const vector& rhs);
    };
}

typedef std::vector<Price, PriceAllocator> PriceVector;

extern "C" {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* ptr);
void std_Destroy_range_std_Wrap_alloc_bnet_impl_StdAllocator_bnet_VCCS_Price(Price* first, Price* last, PriceAllocator* alloc, PriceAllocator tag);
Price* std_Copy_impl_bnet_VCCS_Price_bnet_VCCS_Price(Price* first, Price* last, Price* dst, PriceAllocator tag);
Price* std_Uninit_copy_VCCS_Price_Nonscalar_ptr_iterator_tag(Price* first, Price* last, Price* dst, PriceAllocator* alloc, PriceAllocator tag);
void std_vector_bnet_VCCS_Price_bnet_impl_StdAllocator_bnet_VCCS_Price_Tidy(PriceVector* self);
bool std_vector_bnet_VCCS_Price_bnet_impl_StdAllocator_bnet_VCCS_Price_Buy(PriceVector* self, size_t count);
}

// src: PDB 1.10.155
PriceVector& PriceVector::operator=(const PriceVector& rhs) {
    if (this != &rhs) {
        if (rhs.first == rhs.last) {
            PriceAllocator alloc;
            std_Destroy_range_std_Wrap_alloc_bnet_impl_StdAllocator_bnet_VCCS_Price(first, last, &alloc, alloc);
            last = first;
        } else if (static_cast<size_t>(rhs.last - rhs.first) <= static_cast<size_t>(last - first)) {
            PriceAllocator alloc;
            Price* ptr = std_Copy_impl_bnet_VCCS_Price_bnet_VCCS_Price(rhs.first, rhs.last, first, alloc);
            std_Destroy_range_std_Wrap_alloc_bnet_impl_StdAllocator_bnet_VCCS_Price(ptr, last, &alloc, alloc);
            last = first + (rhs.last - rhs.first);
        } else if (static_cast<size_t>(rhs.last - rhs.first) <= static_cast<size_t>(end - first)) {
            PriceAllocator alloc;
            Price* mid = rhs.first + (last - first);
            std_Copy_impl_bnet_VCCS_Price_bnet_VCCS_Price(rhs.first, mid, first, alloc);
            last = std_Uninit_copy_VCCS_Price_Nonscalar_ptr_iterator_tag(mid, rhs.last, last, &alloc, alloc);
        } else {
            if (first) {
                PriceAllocator alloc;
                PriceAllocator rangeAlloc;
                std_Destroy_range_std_Wrap_alloc_bnet_impl_StdAllocator_bnet_VCCS_Price(first, last, &rangeAlloc, alloc);
                bnet_impl_detail_ToValue_ctor_helper(first);
            }
            if (std_vector_bnet_VCCS_Price_bnet_impl_StdAllocator_bnet_VCCS_Price_Buy(this, static_cast<size_t>(rhs.last - rhs.first))) {
                try {
                    PriceAllocator alloc;
                    PriceAllocator rangeAlloc;
                    last = std_Uninit_copy_VCCS_Price_Nonscalar_ptr_iterator_tag(rhs.first, rhs.last, first, &rangeAlloc, alloc);
                } catch (...) {
                    std_vector_bnet_VCCS_Price_bnet_impl_StdAllocator_bnet_VCCS_Price_Tidy(this);
                    throw;
                }
            }
        }
    }
    return *this;
}
}   // namespace ns_std_vector_operator_assign_VCCS_Price

// @f4 0x142691a10
namespace ns_std_vector_Buy_AssociatedMedia {
// Reports a vector length over the allocator's maximum; lives in msvcp110.dll.
namespace std {
	__declspec(noreturn) __declspec(dllimport) void __cdecl _Xlength_error(char const *);
}

// bnet::VCCS::AssociatedMedia  // src: PDB 1.10.155
struct AssociatedMedia {
	char pad[1272];
};

// Storage of std::vector<bnet::VCCS::AssociatedMedia, bnet::_impl::StdAllocator<bnet::VCCS::AssociatedMedia> >.
struct AssociatedMediaVector {
	typedef AssociatedMedia* pointer;

	pointer _Myfirst;	// beginning of used elements
	pointer _Mylast;	// end of used elements
	pointer _Myend;		// end of allocated storage

	// std::vector<bnet::VCCS::AssociatedMedia, bnet::_impl::StdAllocator<bnet::VCCS::AssociatedMedia> >::_Buy  // src: PDB 1.10.155
	bool std_vector_Buy_AssociatedMedia(unsigned __int64 _Capacity);
};

extern const char str_vector_T_too_long[];	// "vector<T> too long"
extern unsigned __int64 bnet_impl_Memory_s_allocator;	// bnet allocator hook, called with the byte count

typedef void* (*AllocateFn)(unsigned __int64);

bool AssociatedMediaVector::std_vector_Buy_AssociatedMedia(unsigned __int64 _Capacity)
{	// allocate array with _Capacity elements
	this->_Myfirst = pointer();
	this->_Mylast = pointer();
	this->_Myend = pointer();

	if (_Capacity == 0)
		return (false);
	else if (((unsigned __int64)-1) / sizeof(AssociatedMedia) < _Capacity)
		std::_Xlength_error(str_vector_T_too_long);
	else
	{	// nonempty array, allocate storage
		this->_Myfirst = (pointer)((AllocateFn)bnet_impl_Memory_s_allocator)(_Capacity * sizeof(AssociatedMedia));
		this->_Mylast = this->_Myfirst;
		this->_Myend = this->_Myfirst + _Capacity;
	}
	return (true);
}
}   // namespace ns_std_vector_Buy_AssociatedMedia

// @f4 0x142691a80
namespace ns_std_vector_Buy_Catalog {
extern uint64_t (*bnet_impl_Memory_s_allocator)(uint64_t);

extern unsigned char str_vector_T_too_long[];

bool std_vector_Buy_Catalog(uint64_t arg1, uint64_t arg2)
{
    *reinterpret_cast<uint64_t*>(arg1) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = static_cast<uint64_t>(0);
    if (!(arg2 == 0)) {
        if (!(arg2 <= 0xa0a0a0a0a0a0a0ULL)) {
            std::_Xlength_error(reinterpret_cast<const char*>(reinterpret_cast<uintptr_t>(str_vector_T_too_long)));
        }
        const uint64_t callResult1 = bnet_impl_Memory_s_allocator((arg2 * 0x198));
        *reinterpret_cast<uint64_t*>(arg1) = callResult1;
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = callResult1;
        *reinterpret_cast<uint64_t*>(arg1 + 0x10) = (callResult1 + (arg2 * 0x198));
        return static_cast<bool>(1);
    }
    return static_cast<bool>(0);
}
}   // namespace ns_std_vector_Buy_Catalog

// @f4 0x142691af0
namespace ns_std_vector_Buy_Fulfillment {
struct VectorElement
{
    unsigned char storage[0x298];
};

extern void* (*bnet_impl_Memory_s_allocator)(size_t bytes);

struct ElementVector
{
    VectorElement* first;
    VectorElement* last;
    VectorElement* limit;

    bool std_vector_Buy_Fulfillment(size_t count);
};

bool ElementVector::std_vector_Buy_Fulfillment(size_t count)
{
    first = 0;
    last = 0;
    limit = 0;

    if (count == 0)
        return false;

    if (count > SIZE_MAX / sizeof(VectorElement))
        std::_Xlength_error("vector<T> too long");

    const size_t bytes = count * sizeof(VectorElement);
    unsigned char* storage = static_cast<unsigned char*>(bnet_impl_Memory_s_allocator(bytes));
    first = reinterpret_cast<VectorElement*>(storage);
    last = first;
    limit = reinterpret_cast<VectorElement*>(storage + bytes);
    return true;
}
}   // namespace ns_std_vector_Buy_Fulfillment

// @f4 0x142691b60
namespace ns_std_vector_bnet_VCCS_Price_bnet_impl_StdAllocator_bnet_VCCS_Price_Buy {
extern "C" void* imp_Xlength_error_std_YAXPEBD_Z;
extern "C" void* bnet_impl_Memory_s_allocator;
extern "C" char str_vector_T_too_long[];

struct Vec {
    void* begin;
    void* end;
    void* capacity;
};

extern "C" bool std_vector_bnet_VCCS_Price_bnet_impl_StdAllocator_bnet_VCCS_Price_Buy(Vec* self, uint64_t count)
{
    self->begin = nullptr;
    self->end = nullptr;
    self->capacity = nullptr;
    if (count == 0) {
        return false;
    }
    if (count > 0x243f6f0243f6f0ULL) {
        reinterpret_cast<void(*)(const char*)>(imp_Xlength_error_std_YAXPEBD_Z)(str_vector_T_too_long);
        __debugbreak();
    }
    uint64_t bytes = count * 0x710;
    void* mem = reinterpret_cast<void*(*)(uint64_t)>(bnet_impl_Memory_s_allocator)(bytes);
    self->begin = mem;
    self->end = mem;
    self->capacity = reinterpret_cast<uint8_t*>(mem) + bytes;
    return true;
}
}   // namespace ns_std_vector_bnet_VCCS_Price_bnet_impl_StdAllocator_bnet_VCCS_Price_Buy

// @f4 0x142691c20
namespace ns_std_vector_Destroy_Catalog_Item {
struct Element {
    char data[0x4bd8];
};
void bnet_VCCS_Catalog_Item_dtor(Element* element);

// Destroys the element (when there is one).
inline void Destroy(Element* element)
{
    if (element) {
        bnet_VCCS_Catalog_Item_dtor(element);
    }
}

// Destroys the elements of [first, last).
void std_vector_Destroy_Catalog_Item(void* allocator, Element* first, Element* last)
{
    for (; first != last; ++first) {
        Destroy(first);
    }
}
}   // namespace ns_std_vector_Destroy_Catalog_Item

// @f4 0x142691c70
namespace ns_std_vector_Grow_to_Catalog_Item {
// bnet::VCCS::Catalog::Item storage, 19416 bytes per element.  // src: PDB 1.10.155
struct CatalogItem
{
    unsigned char bytes[19416];
};

// std::vector<CatalogItem, StdAllocator<CatalogItem>>  // src: PDB 1.10.155
struct CatalogVector
{
    CatalogItem* first;
    CatalogItem* last;
    CatalogItem* endOfStorage;
};

// Grow the vector's capacity by 50%, or to the requested count, whichever is
// larger.  std::vector<CatalogItem>::_Grow_to  // src: PDB 1.10.155
size_t std_vector_Grow_to_Catalog_Item(CatalogVector* vec, size_t requested)
{
    size_t capacity = (size_t)(vec->endOfStorage - vec->first);
    const size_t maxCapacity = (size_t)-1 / sizeof(CatalogItem);
    capacity = maxCapacity - capacity / 2 < capacity ? 0 : capacity + capacity / 2;
    if (capacity < requested)
        capacity = requested;
    return capacity;
}
}   // namespace ns_std_vector_Grow_to_Catalog_Item

// @f4 0x142691cd0
namespace ns_std_vector_Inside_Catalog_Item {
struct Obj {
    unsigned __int64 m_start;
    unsigned __int64 m_end;
};
bool std_vector_Inside_Catalog_Item(Obj* self, unsigned __int64 v) { bool a = v < self->m_end; bool b = self->m_start <= v; return a && b; }
}   // namespace ns_std_vector_Inside_Catalog_Item

// @f4 0x142691cf0
// Does nothing (an empty override or callback).
void std_vector_Orphan_range_Catalog_Item()
{
}

// @f4 0x142691d00
namespace ns_std_vector_Reallocate_Catalog_Item {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);


struct Elem {
    unsigned long long storage[2427];
    void bnet_VCCS_Catalog_Item_dtor();
    ~Elem() { bnet_VCCS_Catalog_Item_dtor(); }
};
typedef Elem Element;
static_assert(sizeof(Element) == 0x4bd8, "object stride");
struct ElementAllocator {};
struct MoveTag {};
Element* std_Uninit_move_Catalog_Item(Element* first, Element* last,
    Element* destination, ElementAllocator& alloc, Element*, MoveTag);

inline Element* MoveRange(Element* begin, Element* end, Element* out) {
    ElementAllocator alloc;
    MoveTag tag;
    return std_Uninit_move_Catalog_Item(begin, end, out, alloc, nullptr, tag);
}
struct Vector {
    Element* first;
    Element* last;
    Element* limit;
    void std_vector_Reallocate_Catalog_Item(size_t count);
};
// src: the range move and element destruction in this target establish the element stride and cleanup.
void Vector::std_vector_Reallocate_Catalog_Item(size_t count) {
    Element* replacement = static_cast<Element*>(bnet_impl_Memory_s_allocator(count * sizeof(Element)));
    try {
        MoveRange(first, last, replacement);
    } catch (...) {
        bnet_impl_detail_ToValue_ctor_helper(replacement);
        throw;
    }
    size_t previousSize = last - first;
    if (first) {
        Element* stop = last;
        for (Element* item = first; item != stop; ++item)
            if (item) item->~Element();
        bnet_impl_detail_ToValue_ctor_helper(first);
    }
    limit = replacement + count;
    last = replacement + previousSize;
    first = replacement;
}
}   // namespace ns_std_vector_Reallocate_Catalog_Item

// @f4 0x142691df0
namespace ns_std_vector_Reserve_Catalog_Item {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Element {
    char data[0x4bd8];
};
struct Vector {
    Element* first;
    Element* last;
    Element* end;
};
size_t std_vector_Grow_to_Catalog_Item(Vector* vector, size_t count);
void std_vector_Reallocate_Catalog_Item(Vector* vector, size_t capacity);

// Makes room for count more 0x4bd8-byte elements (growth from std_vector_Grow_to_Catalog_Item, reallocation by std_vector_Reallocate_Catalog_Item).
void std_vector_Reserve_Catalog_Item(Vector* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->last) < count) {
        size_t size = vector->last - vector->first;
        if (0x36017A0A56485 - size < count) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_Catalog_Item(vector, std_vector_Grow_to_Catalog_Item(vector, size + count));
    }
}
}   // namespace ns_std_vector_Reserve_Catalog_Item

// @f4 0x142691e90
namespace ns_std_vector_Tidy_Catalog_Item {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

struct Elem {
    uint64_t raw[0x4bd8 / 8];
};

struct Vec {
    Elem* first;
    Elem* last;
    Elem* end;

    void std_vector_Tidy_Catalog_Item();
};

void bnet_VCCS_Catalog_Item_dtor(Elem* p);

// src: reasoned name (destroy and free element range)
void Vec::std_vector_Tidy_Catalog_Item() {
    Elem* p = first;
    if (p) {
        for (Elem* q = last; p != q; ++p) {
            if (p) {
                bnet_VCCS_Catalog_Item_dtor(p);
            }
        }
        bnet_impl_detail_ToValue_ctor_helper(first);
        first = 0;
        last = 0;
        end = 0;
    }
}
}   // namespace ns_std_vector_Tidy_Catalog_Item

// @f4 0x142691f30
// std_vector_Xlen_AssociatedMedia: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void std_vector_Xlen_AssociatedMedia()
{
    std::_Xlength_error("vector<T> too long");
}

// @f4 0x142691f50
// std_vector_Xlen_LocalizationData: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void std_vector_Xlen_LocalizationData()
{
    std::_Xlength_error("vector<T> too long");
}

// @f4 0x142691f70
// std_vector_Xlen_Catalog_Item: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void std_vector_Xlen_Catalog_Item()
{
    std::_Xlength_error("vector<T> too long");
}

// @f4 0x142691f90
// std_vector_Xlen_Fulfillment: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void std_vector_Xlen_Fulfillment()
{
    std::_Xlength_error("vector<T> too long");
}

// @f4 0x142691fb0
// std_vector_bnet_VCCS_Price_bnet_impl_StdAllocator_bnet_VCCS_Price_Xlen: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void std_vector_bnet_VCCS_Price_bnet_impl_StdAllocator_bnet_VCCS_Price_Xlen()
{
    std::_Xlength_error("vector<T> too long");
}

// @f4 0x142692520
namespace ns_std_vector_push_back_Catalog_Item {
// src: PDB 1.10.155

struct Item;
void bnet_VCCS_Catalog_Item_ctor_2(Item* dst, const Item* src);
void std_vector_Reserve_Catalog_Item(void* self, size_t count);

struct Item {
    uint8_t unk00[0x4bd8];
    Item(const Item& o) { bnet_VCCS_Catalog_Item_ctor_2(this, &o); }
};

struct Vec {
    Item* _Myfirst;
    Item* _Mylast;
    Item* _Myend;

    void construct(Item* _Ptr, const Item& _Val) {
        void* _Vptr = _Ptr;
        ::new (_Vptr) Item(_Val);
    }
    void push_back(const Item& _Val);
};

void Vec::push_back(const Item& _Val)
{
    if (&_Val < _Mylast && _Myfirst <= &_Val) {
        size_t _Idx = &_Val - _Myfirst;
        if (_Mylast == _Myend) {
            std_vector_Reserve_Catalog_Item(this, 1);
        }
        const Item& _Ref = _Myfirst[_Idx];
        construct(_Mylast, _Ref);
    } else {
        if (_Mylast == _Myend) {
            std_vector_Reserve_Catalog_Item(this, 1);
        }
        construct(_Mylast, _Val);
    }
    ++_Mylast;
}
}   // namespace ns_std_vector_push_back_Catalog_Item

// @f4 0x142692600
namespace ns_std_vector_reserve_Catalog_Item {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Element {
    char data[0x4bd8];
};
struct Vector {
    Element* first;
    Element* last;
    Element* end;
};
void std_vector_Reallocate_Catalog_Item(Vector* vector, size_t count);

// Reserves room for count 0x4bd8-byte elements.
void std_vector_reserve_Catalog_Item(Vector* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->first) < count) {
        if (count > 0x36017A0A56485) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_Catalog_Item(vector, count);
    }
}
}   // namespace ns_std_vector_reserve_Catalog_Item

// @f4 0x142692d90
namespace ns_std_Destroy_range_std_Wrap_alloc_bnet_impl_StdAllocator_bnet_CMS_Message {
typedef uint8_t SlotStorage448[0x448];
extern void bnet_CMS_Message_dtor(SlotStorage448*);

// src: REASONED walks the slot range and calls the per-slot cleanup for each nonnull slot.
void DestroySlotRangeOfStride448(SlotStorage448* begin, SlotStorage448* end) {
    for (; begin != end; ++begin) {
        if (begin) {
            bnet_CMS_Message_dtor(begin);
        }
    }
}
}   // namespace ns_std_Destroy_range_std_Wrap_alloc_bnet_impl_StdAllocator_bnet_CMS_Message

// @f4 0x142692dd0
namespace ns_std_Destroy_range_std_Wrap_alloc_bnet_impl_StdAllocator_bnet_CMS_Message_Nonscalar_ptr_iterator_tag {
typedef uint8_t SlotStorage448[0x448];
extern void bnet_CMS_Message_dtor(SlotStorage448*);

// src: REASONED walks the slot range and calls the per-slot cleanup for each nonnull slot.
void DestroySlotRangeOfStride448(SlotStorage448* begin, SlotStorage448* end) {
    for (; begin != end; ++begin) {
        if (begin) {
            bnet_CMS_Message_dtor(begin);
        }
    }
}
}   // namespace ns_std_Destroy_range_std_Wrap_alloc_bnet_impl_StdAllocator_bnet_CMS_Message_Nonscalar_ptr_iterator_tag

// @f4 0x142692e20
namespace ns_std_Alloc_construct_Fn_CMS_Message_Wrap_int {
struct Empty {};

void bnet_CMS_Message_ctor_2(void*);

void std_Alloc_construct_Fn_CMS_Message_Wrap_int(void* a, void* b, void* c, Empty d)
{
    if (c != 0)
    {
        bnet_CMS_Message_ctor_2(c);
    }
}
}   // namespace ns_std_Alloc_construct_Fn_CMS_Message_Wrap_int

// @f4 0x142692e50
namespace ns_std_Alloc_construct_Fn_CMS_Message_int {
// The element type; its constructor from another element is bnet_CMS_Message_ctor.
struct Element;

Element* bnet_CMS_Message_ctor(Element* a_this, Element& a_source);

struct Element
{
    void* m_unk00;

    Element(Element&& a_source) { bnet_CMS_Message_ctor(this, a_source); }
};

// The element's allocator (stateless, without a construct member of its own).
struct ElementAllocator
{
};

// std::_Alloc_construct's default path for an allocator without construct: a placement new of the element at
// a_where from a_value (nothing when a_where is null). The tag and the allocator are not used.
void std_Alloc_construct_Fn_CMS_Message_int(std::_Wrap_int, ElementAllocator&, Element* a_where, Element&& a_value)
{
    ::new (a_where) Element(std::forward<Element>(a_value));
}
}   // namespace ns_std_Alloc_construct_Fn_CMS_Message_int

// @f4 0x142692e90
namespace ns_std_vector_Umove_CMS {
struct Tag
{
};
void std_Uninit_move_CMS(void* apA, void* apB, void* apC, Tag* apD, void* apE, Tag aTag);

void std_vector_Umove_CMS(void* apThis, void* apA, void* apB, void* apC)
{
	Tag kTag;
	std_Uninit_move_CMS(apA, apB, apC, &kTag, 0, kTag);
}
}   // namespace ns_std_vector_Umove_CMS

// @f4 0x142692ed0
namespace ns_std_Uninit_move_CMS {
// src: PDB 1.10.155

struct Elem {
    uint8_t unk00[0x448];
    __forceinline Elem(Elem& o);
    ~Elem();
};
void bnet_CMS_Message_ctor(Elem* dst, Elem* src);
inline Elem::Elem(Elem& o) { bnet_CMS_Message_ctor(this, &o); }

// src: exception rollback destroys a constructed element only when its slot is non-null.
void DestroyElement_bnet_CMS_Message_dtor(Elem* element);

struct Alloc {
    void destroy(Elem* p) { if (p) DestroyElement_bnet_CMS_Message_dtor(p); }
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
}   // namespace ns_std_Uninit_move_CMS

// @f4 0x142692f30
namespace ns_std_Uninitialized_move_CMS {
// std_Uninitialized_move_CMS: passes its four arguments on to std_Uninit_move_CMS with a null fifth argument and an empty tag object
// (passed by value, which is why the call is not a tail jump).
// src: reasoned (name unknown)

struct Tag {
};

void std_Uninit_move_CMS(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, void* a_extra, Tag a_tag);

void std_Uninitialized_move_CMS(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4)
{
    Tag tag;
    std_Uninit_move_CMS(a_arg1, a_arg2, a_arg3, a_arg4, 0, tag);
}
}   // namespace ns_std_Uninitialized_move_CMS

// @f4 0x142692f80
namespace ns_std_Wrap_alloc_construct_CMS {
// src: placeholder name std_Wrap_alloc_construct_CMS (no PDB entry for this address)
// allocator_traits<...>::construct for a 64-character fixed string: move-construct in place.
void bnet_CMS_Message_ctor(void *dst, void *src);

struct FixedString64 {
	FixedString64(FixedString64 &other) { bnet_CMS_Message_ctor(this, &other); }
};

void std_Wrap_alloc_construct_CMS(void *allocator, FixedString64 *ptr, FixedString64 *value)
{
	::new (ptr) FixedString64(*value);
}
}   // namespace ns_std_Wrap_alloc_construct_CMS

// @f4 0x142692fb0
namespace ns_std_allocator_traits_construct_CMS {
// src: PC_PDB_2019 0x142692fb0 (a std allocator construct<T> instantiation that copy-constructs in place; the PDB gives each one's exact name)
void bnet_CMS_Message_ctor(void *destination, const void *source);

struct Element {
    char storage[1];
    Element(const Element &other) { bnet_CMS_Message_ctor(this, &other); }
};

void std_allocator_traits_construct_CMS(void *allocator, Element *where, const Element &value)
{
    (void)allocator;
    ::new (where) Element(value);
}
}   // namespace ns_std_allocator_traits_construct_CMS

// @f4 0x142693890
namespace ns_std_vector_bnet_CMS_Message_bnet_impl_StdAllocator_bnet_CMS_Message_dtor {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

struct Elem {
    uint64_t raw[0x448 / 8];
};

struct Vec {
    Elem* first;
    Elem* last;
    Elem* end;

    void std_vector_bnet_CMS_Message_bnet_impl_StdAllocator_bnet_CMS_Message_dtor();
};

void bnet_CMS_Message_dtor(Elem* p);

// src: reasoned name (destroy and free element range)
void Vec::std_vector_bnet_CMS_Message_bnet_impl_StdAllocator_bnet_CMS_Message_dtor() {
    Elem* p = first;
    if (p) {
        for (Elem* q = last; p != q; ++p) {
            if (p) {
                bnet_CMS_Message_dtor(p);
            }
        }
        bnet_impl_detail_ToValue_ctor_helper(first);
        first = 0;
        last = 0;
        end = 0;
    }
}
}   // namespace ns_std_vector_bnet_CMS_Message_bnet_impl_StdAllocator_bnet_CMS_Message_dtor

// @f4 0x1426944a0
namespace ns_std_vector_Destroy_CMS {
struct Element {
    char data[0x448];
};
void bnet_CMS_Message_dtor(Element* element);

// Destroys the element (when there is one).
inline void Destroy(Element* element)
{
    if (element) {
        bnet_CMS_Message_dtor(element);
    }
}

// Destroys the elements of [first, last).
void std_vector_Destroy_CMS(void* allocator, Element* first, Element* last)
{
    for (; first != last; ++first) {
        Destroy(first);
    }
}
}   // namespace ns_std_vector_Destroy_CMS

// @f4 0x1426944f0
namespace ns_std_vector_Grow_to_CMS {
struct Element {
    char data[0x448];
};
struct Vector {
    Element* first;
    Element* last;
    Element* end;
};

// The capacity to grow to for count 0x448-byte elements (half again, at least count).
size_t std_vector_Grow_to_CMS(Vector* vector, size_t count)
{
    size_t capacity = vector->end - vector->first;
    capacity = 0x3BCBADC7F10D14 - capacity / 2 < capacity ? 0 : capacity + capacity / 2;
    if (capacity < count) {
        capacity = count;
    }
    return capacity;
}
}   // namespace ns_std_vector_Grow_to_CMS

// @f4 0x142694550
namespace ns_std_vector_Inside_CMS {
struct Obj {
    unsigned __int64 m_start;
    unsigned __int64 m_end;
};
bool std_vector_Inside_CMS(Obj* self, unsigned __int64 v) { bool a = v < self->m_end; bool b = self->m_start <= v; return a && b; }
}   // namespace ns_std_vector_Inside_CMS

// @f4 0x142694570
// Does nothing (an empty override or callback).
void std_vector_Orphan_range_CMS()
{
}

// @f4 0x142694580
namespace ns_std_vector_Reallocate_CMS {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);


struct Elem {
    unsigned long long storage[137];
    void bnet_CMS_Message_dtor();
    ~Elem() { bnet_CMS_Message_dtor(); }
};
typedef Elem Element;
static_assert(sizeof(Element) == 0x448, "object stride");
struct ElementAllocator {};
struct MoveTag {};
Element* std_Uninit_move_CMS(Element* first, Element* last,
    Element* destination, ElementAllocator& alloc, Element*, MoveTag);

inline Element* MoveRange(Element* begin, Element* end, Element* out) {
    ElementAllocator alloc;
    MoveTag tag;
    return std_Uninit_move_CMS(begin, end, out, alloc, nullptr, tag);
}
struct Vector {
    Element* first;
    Element* last;
    Element* limit;
    void std_vector_Reallocate_CMS(size_t count);
};
// src: the range move and element destruction in this target establish the element stride and cleanup.
void Vector::std_vector_Reallocate_CMS(size_t count) {
    Element* replacement = static_cast<Element*>(bnet_impl_Memory_s_allocator(count * sizeof(Element)));
    try {
        MoveRange(first, last, replacement);
    } catch (...) {
        bnet_impl_detail_ToValue_ctor_helper(replacement);
        throw;
    }
    size_t previousSize = last - first;
    if (first) {
        Element* stop = last;
        for (Element* item = first; item != stop; ++item)
            if (item) item->~Element();
        bnet_impl_detail_ToValue_ctor_helper(first);
    }
    limit = replacement + count;
    last = replacement + previousSize;
    first = replacement;
}
}   // namespace ns_std_vector_Reallocate_CMS

// @f4 0x142694670
namespace ns_std_vector_Reserve_CMS {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Element {
    char data[0x448];
};
struct Vector {
    Element* first;
    Element* last;
    Element* end;
};
size_t std_vector_Grow_to_CMS(Vector* vector, size_t count);
void std_vector_Reallocate_CMS(Vector* vector, size_t capacity);

// Makes room for count more 0x448-byte elements (growth from std_vector_Grow_to_CMS, reallocation by std_vector_Reallocate_CMS).
void std_vector_Reserve_CMS(Vector* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->last) < count) {
        size_t size = vector->last - vector->first;
        if (0x3BCBADC7F10D14 - size < count) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_CMS(vector, std_vector_Grow_to_CMS(vector, size + count));
    }
}
}   // namespace ns_std_vector_Reserve_CMS

// @f4 0x142694710
namespace ns_std_vector_bnet_CMS_Message_bnet_impl_StdAllocator_bnet_CMS_Message_Tidy {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

struct Elem {
    uint64_t raw[0x448 / 8];
};

struct Vec {
    Elem* first;
    Elem* last;
    Elem* end;

    void std_vector_bnet_CMS_Message_bnet_impl_StdAllocator_bnet_CMS_Message_Tidy();
};

void bnet_CMS_Message_dtor(Elem* p);

// src: reasoned name (destroy and free element range)
void Vec::std_vector_bnet_CMS_Message_bnet_impl_StdAllocator_bnet_CMS_Message_Tidy() {
    Elem* p = first;
    if (p) {
        for (Elem* q = last; p != q; ++p) {
            if (p) {
                bnet_CMS_Message_dtor(p);
            }
        }
        bnet_impl_detail_ToValue_ctor_helper(first);
        first = 0;
        last = 0;
        end = 0;
    }
}
}   // namespace ns_std_vector_bnet_CMS_Message_bnet_impl_StdAllocator_bnet_CMS_Message_Tidy

// @f4 0x1426947b0
// Reports that a vector would grow beyond its maximum size.
void std_vector_bnet_CMS_Message_bnet_impl_StdAllocator_bnet_CMS_Message_Xlen()
{
    std::_Xlength_error("vector<T> too long");
}

// @f4 0x142694840
namespace ns_std_vector_bnet_CMS_Message_bnet_impl_StdAllocator_bnet_CMS_Message_back {
struct Object {
    char pad00[8];
    char* member;  // 08
};

// Returns the object that holds the member at +8 (the member sits 0x448 bytes into it).
void* std_vector_bnet_CMS_Message_bnet_impl_StdAllocator_bnet_CMS_Message_back(Object* object)
{
    return object->member - 0x448;
}
}   // namespace ns_std_vector_bnet_CMS_Message_bnet_impl_StdAllocator_bnet_CMS_Message_back

// @f4 0x1426948b0
namespace ns_std_vector_capacity_CMS {
// A 1096-byte element.
struct Element1096 {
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
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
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
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
};

// std_vector_capacity_CMS: std::vector::capacity for 1096-byte elements.  src: reasoned name (placeholder kept)
size_t std_vector_capacity_CMS(const std::vector<Element1096>* items)
{
    return items->capacity();
}
}   // namespace ns_std_vector_capacity_CMS

// @f4 0x1426949b0
namespace ns_std_vector_clear_CMS {
struct Elem
{
    uint8_t data[0x448];
    void bnet_CMS_Message_dtor();
};

struct ElemVector
{
    Elem* first;  // 0x00
    Elem* last;   // 0x08

    void std_vector_clear_CMS();
};

void ElemVector::std_vector_clear_CMS()
{
    Elem* end = last;
    for (Elem* p = first; p != end; ++p)
    {
        if (p)
            p->bnet_CMS_Message_dtor();
    }
    last = first;
}
}   // namespace ns_std_vector_clear_CMS

// @f4 0x142694b70
namespace ns_std_vector_emplace_back_CMS {
extern "C" void std_vector_Reserve_CMS(void* self, int flag);
extern "C" void bnet_CMS_Message_ctor_2(void* self);

struct Container {
    uint64_t unk00;
    uint8_t* current;
    uint8_t* end;
};

extern "C" void std_vector_emplace_back_CMS(Container* self)
{
    if (self->current == self->end) {
        std_vector_Reserve_CMS(self, 1);
    }
    if (self->current != nullptr) {
        bnet_CMS_Message_ctor_2(self->current);
    }
    self->current += 0x448;
}
}   // namespace ns_std_vector_emplace_back_CMS

// @f4 0x142694cc0
namespace ns_std_vector_push_back_CMS {
// 0x448-byte element; bnet_CMS_Message_ctor is its copy ctor.
class Elem_bnet_CMS_Message_ctor
{
public:
    Elem_bnet_CMS_Message_ctor(const Elem_bnet_CMS_Message_ctor& other);
    char data[0x448];
};

// Stand-in for the std::vector<Elem> instantiation (MSVC 2012 <vector> layout): its _Reserve
// (std_vector_Reserve_CMS) is not in the symbol map, so the real <vector> push_back cannot bind it.
// push_back is the verbatim VS2012 <vector> body.
class Vec
{
public:
    typedef Elem_bnet_CMS_Message_ctor value_type;

    void std_vector_push_back_CMS(const value_type& _Val);     // push_back
    void std_vector_Reserve_CMS(size_t _Count);              // _Reserve

private:
    bool _Inside(const value_type* _Ptr) const
    {
        return (_Ptr < _Mylast && _Myfirst <= _Ptr);
    }
    std::_Wrap_alloc<std::allocator<value_type> > _Getal() const
    {
        return std::_Wrap_alloc<std::allocator<value_type> >();
    }

    value_type* _Myfirst;       // 0x00
    value_type* _Mylast;        // 0x08
    value_type* _Myend;         // 0x10
};

void Vec::std_vector_push_back_CMS(const value_type& _Val)
{
    if (_Inside(&_Val))
    {
        size_t _Idx = &_Val - _Myfirst;
        if (_Mylast == _Myend)
            std_vector_Reserve_CMS(1);
        _Getal().construct(_Mylast, _Myfirst[_Idx]);
        ++_Mylast;
    }
    else
    {
        if (_Mylast == _Myend)
            std_vector_Reserve_CMS(1);
        _Getal().construct(_Mylast, _Val);
        ++_Mylast;
    }
}
}   // namespace ns_std_vector_push_back_CMS

// @f4 0x142694e60
namespace ns_std_vector_reserve_CMS {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Element {
    char data[0x448];
};
struct Vector {
    Element* first;
    Element* last;
    Element* end;
};
void std_vector_Reallocate_CMS(Vector* vector, size_t count);

// Reserves room for count 0x448-byte elements.
void std_vector_reserve_CMS(Vector* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->first) < count) {
        if (count > 0x3BCBADC7F10D14) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_CMS(vector, count);
    }
}
}   // namespace ns_std_vector_reserve_CMS

// @f4 0x142695240
namespace ns_std_Destroy_range_Status {
struct Vec {
    void* first;
    void* last;
    void* end;
};

struct Elem {
    Vec a;
    uint8_t pad18[0x48];
    Vec b;
    uint8_t pad_tail[0x48];
};

extern "C" {
extern void (* const bnet_impl_detail_ToValue_ctor_helper_address)(void*);
}

static __forceinline void ClearVec(Vec* v) {
    if (v->first) {
        bnet_impl_detail_ToValue_ctor_helper_address(v->first);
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

// Destroys vector pairs across [0x60] stride 0xc0.
// src: reasoned name
void DestroyRange(Elem* first, Elem* last) {
    for (; first != last; ++first) {
        DestroyElem(first);
    }
}
}   // namespace ns_std_Destroy_range_Status

// @f4 0x1426952e0
namespace ns_std_Alloc_destroy_Fn_Status {
extern "C" void (__fastcall *bnet_impl_detail_ToValue_ctor_helper_address)(void* ptr);

struct Vec {
    void* ptr;
    void* end;
    void* cap;
};

struct Pair {
    Vec a;
    uint8_t pad18[0x48];
    Vec b;
};

// Releases both vector buffers in the pair if non-null and zeroes their bounds.
// src: reasoned name
void FreePair(void* unused1, void* unused2, Pair* p) {
    if (p) {
        if (p->b.ptr) {
            bnet_impl_detail_ToValue_ctor_helper_address(p->b.ptr);
            p->b.ptr = 0;
            p->b.end = 0;
            p->b.cap = 0;
        }
        if (p->a.ptr) {
            bnet_impl_detail_ToValue_ctor_helper_address(p->a.ptr);
            p->a.ptr = 0;
            p->a.end = 0;
            p->a.cap = 0;
        }
    }
}
}   // namespace ns_std_Alloc_destroy_Fn_Status

// @f4 0x142695340
namespace ns_std_Alloc_construct_Fn_Status {
namespace bnet {
namespace Status {

class ExtServerStatusResult
{
public:
    class StatusEntry
    {
    public:
        StatusEntry(const StatusEntry& a_rhs);
    };
};

}  // namespace Status
}  // namespace bnet

// The allocator of a container of status entries (stateless, without a construct member of its own).
struct StatusEntryAllocator
{
};

// std::_Alloc_construct's default path for an allocator without construct: copy-constructs a_value into the
// memory at a_where (nothing when a_where is null). The tag and the allocator are not used.
void std_Alloc_construct_Fn_Status(std::_Wrap_int, StatusEntryAllocator&, bnet::Status::ExtServerStatusResult::StatusEntry* a_where, const bnet::Status::ExtServerStatusResult::StatusEntry& a_value)
{
    ::new (a_where) bnet::Status::ExtServerStatusResult::StatusEntry(a_value);
}
}   // namespace ns_std_Alloc_construct_Fn_Status

// @f4 0x142695380
namespace ns_std_vector_Umove_Status {
struct Tag
{
};
void std_Uninit_move_Status(void* apA, void* apB, void* apC, Tag* apD, void* apE, Tag aTag);

void std_vector_Umove_Status(void* apThis, void* apA, void* apB, void* apC)
{
	Tag kTag;
	std_Uninit_move_Status(apA, apB, apC, &kTag, 0, kTag);
}
}   // namespace ns_std_vector_Umove_Status

// @f4 0x1426953c0
namespace ns_std_Uninit_move_Status {
// src: PDB 1.10.155

namespace bnet {
namespace Status {
struct ExtServerStatusResult {
    class StatusEntry {
    public:
        uint8_t unk00[0xc0];
        StatusEntry(const StatusEntry&);
        ~StatusEntry();
    };
};
}
}

struct Alloc {
    // src: rollback invokes the allocator with the element slot.
    void std_Wrap_alloc_destroy_Status_(bnet::Status::ExtServerStatusResult::StatusEntry* p);
};

bnet::Status::ExtServerStatusResult::StatusEntry* UninitMove(
    bnet::Status::ExtServerStatusResult::StatusEntry* _First,
    bnet::Status::ExtServerStatusResult::StatusEntry* _Last,
    bnet::Status::ExtServerStatusResult::StatusEntry* _Dest,
    Alloc& _Al)
{
    bnet::Status::ExtServerStatusResult::StatusEntry* _Next = _Dest;
    try {
        for (; _First != _Last; ++_Dest, ++_First) {
            ::new (_Dest) bnet::Status::ExtServerStatusResult::StatusEntry(*_First);
        }
    } catch (...) {
        for (; _Next != _Dest; ++_Next) {
            _Al.std_Wrap_alloc_destroy_Status_(_Next);
        }
        throw;
    }
    return _Dest;
}
}   // namespace ns_std_Uninit_move_Status

// @f4 0x142695430
namespace ns_std_Uninitialized_move_Status {
// std_Uninitialized_move_Status: passes its four arguments on to std_Uninit_move_Status with a null fifth argument and an empty tag object
// (passed by value, which is why the call is not a tail jump).
// src: reasoned (name unknown)

struct Tag {
};

void std_Uninit_move_Status(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, void* a_extra, Tag a_tag);

void std_Uninitialized_move_Status(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4)
{
    Tag tag;
    std_Uninit_move_Status(a_arg1, a_arg2, a_arg3, a_arg4, 0, tag);
}
}   // namespace ns_std_Uninitialized_move_Status

// @f4 0x142695470
namespace ns_std_Wrap_alloc_construct_Status {
namespace bnet {
namespace Status {

class ExtServerStatusResult
{
public:
    class StatusEntry
    {
    public:
        StatusEntry(const StatusEntry& a_rhs);
    };
};

}  // namespace Status
}  // namespace bnet

// The allocator of a container of status entries (it holds no state).
struct StatusEntryAllocator {
    void std_Wrap_alloc_construct_Status(bnet::Status::ExtServerStatusResult::StatusEntry* a_where, const bnet::Status::ExtServerStatusResult::StatusEntry& a_value);
};

// Copy-constructs a_value into the memory at a_where (nothing when a_where is null).
void StatusEntryAllocator::std_Wrap_alloc_construct_Status(bnet::Status::ExtServerStatusResult::StatusEntry* a_where, const bnet::Status::ExtServerStatusResult::StatusEntry& a_value)
{
    ::new (a_where) bnet::Status::ExtServerStatusResult::StatusEntry(a_value);
}
}   // namespace ns_std_Wrap_alloc_construct_Status

// @f4 0x1426954a0
namespace ns_std_allocator_traits_construct_Status {
// src: placeholder name std_allocator_traits_construct_Status (no PDB entry for this address)
// allocator_traits<...>::construct for a 64-character fixed string: move-construct in place.
void bnet_Status_ExtServerStatusResult_StatusEntry_ctor(void *dst, void *src);

struct FixedString64 {
	FixedString64(FixedString64 &other) { bnet_Status_ExtServerStatusResult_StatusEntry_ctor(this, &other); }
};

void std_allocator_traits_construct_Status(void *allocator, FixedString64 *ptr, FixedString64 *value)
{
	::new (ptr) FixedString64(*value);
}
}   // namespace ns_std_allocator_traits_construct_Status

// @f4 0x1426954d0
namespace ns_std_Wrap_alloc_destroy_Status {
extern "C" void (__fastcall *bnet_impl_detail_ToValue_ctor_helper_address)(void* ptr);

struct Vec {
    void* ptr;
    void* end;
    void* cap;
};

struct Pair {
    Vec a;
    uint8_t pad18[0x48];
    Vec b;
};

// Releases both vector buffers in the pair if non-null and zeroes their bounds.
// src: reasoned name
void FreePair(void* unused, Pair* p) {
    if (p) {
        if (p->b.ptr) {
            bnet_impl_detail_ToValue_ctor_helper_address(p->b.ptr);
            p->b.ptr = 0;
            p->b.end = 0;
            p->b.cap = 0;
        }
        if (p->a.ptr) {
            bnet_impl_detail_ToValue_ctor_helper_address(p->a.ptr);
            p->a.ptr = 0;
            p->a.end = 0;
            p->a.cap = 0;
        }
    }
}
}   // namespace ns_std_Wrap_alloc_destroy_Status

// @f4 0x142695530
namespace ns_std_allocator_traits_destroy_Status {
extern "C" void (__fastcall *bnet_impl_detail_ToValue_ctor_helper_address)(void* ptr);

struct Vec {
    void* ptr;
    void* end;
    void* cap;
};

struct Pair {
    Vec a;
    uint8_t pad18[0x48];
    Vec b;
};

// Releases both vector buffers in the pair if non-null and zeroes their bounds.
// src: reasoned name
void FreePair(void* unused, Pair* p) {
    if (p) {
        if (p->b.ptr) {
            bnet_impl_detail_ToValue_ctor_helper_address(p->b.ptr);
            p->b.ptr = 0;
            p->b.end = 0;
            p->b.cap = 0;
        }
        if (p->a.ptr) {
            bnet_impl_detail_ToValue_ctor_helper_address(p->a.ptr);
            p->a.ptr = 0;
            p->a.end = 0;
            p->a.cap = 0;
        }
    }
}
}   // namespace ns_std_allocator_traits_destroy_Status

// @f4 0x142695a30
extern void (*bnet_impl_detail_ToValue_ctor_helper_address)(void* apMemory);
void std_vector_Destroy_Status(void* apThis, void* apFirst, void* apLast);

void std_vector_dtor_Status(void** apThis)
{
	if (apThis[0])
	{
		std_vector_Destroy_Status(apThis, apThis[0], apThis[1]);
		bnet_impl_detail_ToValue_ctor_helper_address(apThis[0]);
		apThis[0] = 0;
		apThis[1] = 0;
		apThis[2] = 0;
	}
}

// @f4 0x142696860
namespace ns_std_vector_Destroy_Status {
struct Vec {
    void* first;
    void* last;
    void* end;
};

struct Elem {
    Vec a;
    uint8_t pad18[0x48];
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

// Destroys vector pairs across [0x60] stride 0xc0.
// src: reasoned name
void DestroyRange(void* unused, Elem* first, Elem* last) {
    for (; first != last; ++first) {
        DestroyElem(first);
    }
}
}   // namespace ns_std_vector_Destroy_Status

// @f4 0x142696900
namespace ns_std_vector_Grow_to_Status {
size_t std_vector_Grow_to_Status(const uint8_t* const* vec, size_t count)
{
    size_t cap = static_cast<size_t>((vec[2] - vec[0]) / 192);
    const size_t maxSize = 0x155555555555555ULL;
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
}   // namespace ns_std_vector_Grow_to_Status

// @f4 0x142696960
namespace ns_std_vector_Inside_Status {
struct Obj {
    unsigned __int64 m_start;
    unsigned __int64 m_end;
};
bool std_vector_Inside_Status(Obj* self, unsigned __int64 v) { bool a = v < self->m_end; bool b = self->m_start <= v; return a && b; }
}   // namespace ns_std_vector_Inside_Status

// @f4 0x142696980
// Does nothing (an empty override or callback).
void std_vector_Orphan_range_Status()
{
}

// @f4 0x142696990
namespace ns_std_vector_Reallocate_Status {
// std::vector<bnet::Status::ExtServerStatusResult::StatusEntry, bnet allocator>::_Reallocate
namespace bnet { namespace Status { class ExtServerStatusResult {
public:
    class StatusEntry
    {
    public:
        char data[0xc0];
    };
}; } }

typedef bnet::Status::ExtServerStatusResult::StatusEntry StatusEntry;

extern void* (*bnet_impl_Memory_s_allocator)(unsigned __int64 auiSize); // bnet allocate
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* apMem);              // bnet free

struct Alloc
{
    StatusEntry* allocate(unsigned __int64 _Count) { return (StatusEntry*)bnet_impl_Memory_s_allocator(_Count * sizeof(StatusEntry)); }
    void deallocate(StatusEntry* _Ptr, unsigned __int64) { bnet_impl_detail_ToValue_ctor_helper(_Ptr); }
};
struct NonscalarTag {};
inline NonscalarTag Ptr_cat(StatusEntry*, StatusEntry*)
{
    NonscalarTag _Cat;
    return _Cat;
}

class StatusEntryVector;
StatusEntry* std_Uninit_move_Status(StatusEntry* _First, StatusEntry* _Last, StatusEntry* _Dest, Alloc& _Al, StatusEntry* _Pval, NonscalarTag _Tag); // _Uninitialized_move
inline StatusEntry* Uninitialized_move(StatusEntry* _First, StatusEntry* _Last, StatusEntry* _Dest, Alloc& _Al)
{
    return std_Uninit_move_Status(_First, _Last, _Dest, _Al, (StatusEntry*)0, Ptr_cat(_First, _Dest));
}
void std_vector_Destroy_Status(StatusEntryVector* apThis, StatusEntry* _First, StatusEntry* _Last) throw(); // _Destroy

class StatusEntryVector
{
public:
    Alloc _Getal() const { return Alloc(); }
    unsigned __int64 size() const { return _Mylast - _Myfirst; }
    StatusEntry* _Umove(StatusEntry* _First, StatusEntry* _Last, StatusEntry* _Ptr)
    {
        return Uninitialized_move(_First, _Last, _Ptr, _Getal());
    }
    void std_vector_Reallocate_Status(unsigned __int64 _Count); // _Reallocate

    StatusEntry* _Myfirst;
    StatusEntry* _Mylast;
    StatusEntry* _Myend;
};

void StatusEntryVector::std_vector_Reallocate_Status(unsigned __int64 _Count)
{
    Alloc _Al = _Getal();
    StatusEntry* _Ptr = _Al.allocate(_Count);
    try
    {
        _Umove(_Myfirst, _Mylast, _Ptr);
    }
    catch (...)
    {
        _Al.deallocate(_Ptr, _Count);
        throw;
    }
    unsigned __int64 _Size = size();
    if (_Myfirst != 0)
    {
        std_vector_Destroy_Status(this, _Myfirst, _Mylast);
        _Al.deallocate(_Myfirst, _Myend - _Myfirst);
    }
    _Myend = _Ptr + _Count;
    _Mylast = _Ptr + _Size;
    _Myfirst = _Ptr;
}
}   // namespace ns_std_vector_Reallocate_Status

// @f4 0x142696a60
namespace ns_std_vector_Reserve_Status {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Element {
    char data[0xc0];
};
struct Vector {
    Element* first;
    Element* last;
    Element* end;
};
size_t std_vector_Grow_to_Status(Vector* vector, size_t count);
void std_vector_Reallocate_Status(Vector* vector, size_t capacity);

// Makes room for count more 0xc0-byte elements (growth from std_vector_Grow_to_Status, reallocation by std_vector_Reallocate_Status).
void std_vector_Reserve_Status(Vector* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->last) < count) {
        size_t size = vector->last - vector->first;
        if (0x155555555555555 - size < count) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_Status(vector, std_vector_Grow_to_Status(vector, size + count));
    }
}
}   // namespace ns_std_vector_Reserve_Status

// @f4 0x142696b00
namespace ns_std_vector_Tidy_Status {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* apMemory);
void std_vector_Destroy_Status(void* apThis, void* apFirst, void* apLast);

void std_vector_Tidy_Status(void** apThis)
{
	if (apThis[0])
	{
		std_vector_Destroy_Status(apThis, apThis[0], apThis[1]);
		bnet_impl_detail_ToValue_ctor_helper(apThis[0]);
		apThis[0] = 0;
		apThis[1] = 0;
		apThis[2] = 0;
	}
}
}   // namespace ns_std_vector_Tidy_Status

// @f4 0x142696b70
// std_vector_Xlen_Status: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void std_vector_Xlen_Status()
{
    std::_Xlength_error("vector<T> too long");
}

// @f4 0x142696cf0
namespace ns_std_vector_clear_Status {
extern "C" {
    void std_vector_Destroy_Status(void* param1, void* param2, void* param3);
}

struct TargetObject {
    void* unk_field_0;
    void* unk_field_1;
};

void std_vector_clear_Status(TargetObject* self, void* unk_arg1) {
    void* arg_r8 = self->unk_field_1;
    void* arg_rdx = self->unk_field_0;

    std_vector_Destroy_Status(self, arg_rdx, arg_r8);

    self->unk_field_0 = self->unk_field_0;

    self->unk_field_1 = self->unk_field_0;
}
}   // namespace ns_std_vector_clear_Status

// @f4 0x142696f30
namespace ns_std_vector_push_back_Status {
// std::vector<bnet::Status::ExtServerStatusResult::StatusEntry>::push_back
namespace bnet { namespace Status { class ExtServerStatusResult {
public:
    class StatusEntry
    {
    public:
        StatusEntry(const StatusEntry& rhs);
        char data[0xc0];
    };
}; } }

typedef bnet::Status::ExtServerStatusResult::StatusEntry StatusEntry;

class StatusEntryVector
{
public:
    bool _Inside(const StatusEntry* _Ptr) const
    {
        return (_Ptr < _Mylast && _Myfirst <= _Ptr);
    }
    std::allocator<StatusEntry> _Getal() const { return std::allocator<StatusEntry>(); }
    void std_vector_Reserve_Status(unsigned __int64 _Count); // _Reserve
    void std_vector_push_back_Status(const StatusEntry& _Val);  // push_back

    StatusEntry* _Myfirst;
    StatusEntry* _Mylast;
    StatusEntry* _Myend;
};

void StatusEntryVector::std_vector_push_back_Status(const StatusEntry& _Val)
{
    if (_Inside(&_Val))
    {
        unsigned __int64 _Idx = &_Val - _Myfirst;
        if (_Mylast == _Myend)
            std_vector_Reserve_Status(1);
        _Getal().construct(_Mylast, _Myfirst[_Idx]);
        ++_Mylast;
    }
    else
    {
        if (_Mylast == _Myend)
            std_vector_Reserve_Status(1);
        _Getal().construct(_Mylast, _Val);
        ++_Mylast;
    }
}
}   // namespace ns_std_vector_push_back_Status

// @f4 0x1426970e0
namespace ns_std_vector_reserve_Status {
// A 192-byte element.  src: reasoned name
struct Element {
    uint8_t m_pad00[0xc0];
};

// A vector of 96-byte elements.  src: reasoned name
struct ElementVector {
    uint8_t* m_begin;     // +0x00
    uint8_t* m_end;       // +0x08
    uint8_t* m_capacity;  // +0x10
};

// Reallocates the vector for the requested element count.  src: reasoned name
extern "C" void std_vector_Reallocate_Status(void* vector, size_t count);

// The standard library's length-error reporter.  src: CRT
namespace std {
__declspec(dllimport) __declspec(noreturn) void _Xlength_error(const char*);
}

// Grows the vector so it can hold count elements.  src: reasoned name
void ReserveElements(ElementVector* self, size_t count)
{
    ptrdiff_t capacity = (self->m_capacity - self->m_begin) / (ptrdiff_t)sizeof(Element);
    if ((size_t)capacity >= count)
        return;

    if (count > (size_t)-1 / sizeof(Element))
        std::_Xlength_error("vector<T> too long");

    std_vector_Reallocate_Status(self, count);
}
}   // namespace ns_std_vector_reserve_Status

// @f4 0x142698a40
namespace ns_std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_reserve_2 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Vector {
    uint16_t* first;
    uint16_t* last;
    uint16_t* end;
};
void std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_Reallocate_2(Vector* vector, size_t count);

// Reserves room for count 16-bit elements.
void std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_reserve_2(Vector* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->first) < count) {
        if (count > 0x7FFFFFFFFFFFFFFF) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_Reallocate_2(vector, count);
    }
}
}   // namespace ns_std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_reserve_2

// @f4 0x142698b70
struct SHA256State {
    unsigned digest[8];
    unsigned __int64 byteCount;
    unsigned char block[64];

    void reset() {
        digest[0] = 0x6a09e667;
        digest[1] = 0xbb67ae85;
        digest[2] = 0x3c6ef372;
        digest[3] = 0xa54ff53a;
        digest[4] = 0x510e527f;
        digest[5] = 0x9b05688c;
        digest[6] = 0x1f83d9ab;
        digest[7] = 0x5be0cd19;
        byteCount = 0;
    }
};

extern void Sha256_Final_helper(SHA256State *);

void Sha256_Final(SHA256State &state, unsigned char *output) {
    unsigned index = static_cast<unsigned>(state.byteCount) & 63;
    unsigned __int64 bitCount = state.byteCount * 8;
    state.block[index++] = 0x80;
    while (index != 56) {
        index &= 63;
        if (!index)
            Sha256_Final_helper(&state);
        state.block[index++] = 0;
    }
    for (unsigned i = 0; i < 8; ++i) {
        state.block[index++] = static_cast<unsigned char>(bitCount >> 56);
        bitCount <<= 8;
    }
    Sha256_Final_helper(&state);
    for (unsigned i = 0; i < 8; ++i) {
        *output++ = static_cast<unsigned char>(state.digest[i] >> 24);
        *output++ = static_cast<unsigned char>(state.digest[i] >> 16);
        *output++ = static_cast<unsigned char>(state.digest[i] >> 8);
        *output++ = static_cast<unsigned char>(state.digest[i]);
    }
    state.reset();
}

// @f4 0x142698d90
// Initialise a SHA-256 context: the eight IV words, then clear the bit counter.
// src: reasoned name (the constants are the FIPS 180-2 SHA-256 initial hash values)

struct Sha256Ctx {
    uint32_t state[8];   // 0x00
    uint64_t bitCount;   // 0x20
};

void Sha256_Init(Sha256Ctx* self)
{
    self->state[0] = 0x6a09e667;
    self->state[1] = 0xbb67ae85;
    self->state[2] = 0x3c6ef372;
    self->state[3] = 0xa54ff53a;
    self->state[4] = 0x510e527f;
    self->state[5] = 0x9b05688c;
    self->state[6] = 0x1f83d9ab;
    self->state[7] = 0x5be0cd19;
    self->bitCount = 0;
}

// @f4 0x142699d70
struct std_Destroy_range_std_Wrap_alloc_bnet_impl_StdAllocator_bnet_CdpChunk_Element {
    uint8_t base[0x10];
    void* buffer;
    uint64_t size;
    uint64_t capacity;
    uint8_t rest[0x48];
};

extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* block);

// Destroys the elements in [first, last): frees each element's buffer and clears its size fields.
void std_Destroy_range_std_Wrap_alloc_bnet_impl_StdAllocator_bnet_CdpChunk(std_Destroy_range_std_Wrap_alloc_bnet_impl_StdAllocator_bnet_CdpChunk_Element* first, std_Destroy_range_std_Wrap_alloc_bnet_impl_StdAllocator_bnet_CdpChunk_Element* last)
{
    for (; first != last; ++first) {
        if (first && first->buffer) {
            bnet_impl_detail_ToValue_ctor_helper(first->buffer);
            first->buffer = 0;
            first->size = 0;
            first->capacity = 0;
        }
    }
}

// @f4 0x142699dd0
namespace ns_std_Destroy_range_std_Wrap_alloc_bnet_impl_StdAllocator_bnet_CdpChunk_Nonscalar_ptr_iterator_tag {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* storage);

struct BufferStorage
{
    uint8_t* begin;
    uint8_t* end;
    uint8_t* capacityEnd;

    void Release()
    {
        if (begin)
        {
            bnet_impl_detail_ToValue_ctor_helper(begin);
            begin = 0;
            end = 0;
            capacityEnd = 0;
        }
    }
};

struct BufferedEntry
{
    uint64_t key;
    uint64_t state;
    BufferStorage storage;
    uint8_t inlineBuffer[0x48];
};

void std_Destroy_range_std_Wrap_alloc_bnet_impl_StdAllocator_bnet_CdpChunk_Nonscalar_ptr_iterator_tag(BufferedEntry* first, BufferedEntry* last)
{
    for (; first != last; ++first)
    {
        if (first)
            first->storage.Release();
    }
}
}   // namespace ns_std_Destroy_range_std_Wrap_alloc_bnet_impl_StdAllocator_bnet_CdpChunk_Nonscalar_ptr_iterator_tag

// @f4 0x142699e70
namespace ns_std_Alloc_destroy_Fn_bnet_impl_StdAllocator_bnet_CdpChunk_bnet_CdpChunk {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* block);
struct Object {
    char pad00[0x10];
    void* first;  // 10
    void* last;   // 18
    void* end;    // 20
};

// Frees the object's block at +0x10 through the function at 0x1465a34c0 and clears it.
void std_Alloc_destroy_Fn_bnet_impl_StdAllocator_bnet_CdpChunk_bnet_CdpChunk(void* a, void* b, Object* object)
{
    if (object) {
        if (object->first) {
            bnet_impl_detail_ToValue_ctor_helper(object->first);
            object->first = 0;
            object->last = 0;
            object->end = 0;
        }
    }
}
}   // namespace ns_std_Alloc_destroy_Fn_bnet_impl_StdAllocator_bnet_CdpChunk_bnet_CdpChunk

// @f4 0x142699eb0
namespace ns_std_Alloc_construct_Fn_CdpChunk {
namespace bnet {
namespace _impl {

template <class T>
class StdAllocator {};

namespace _detail {

template <class CharT, int N, int A, int B, class Alloc>
class FixedString
{
public:
    FixedString();
    FixedString(const FixedString& other);
    FixedString(FixedString&& other);
    ~FixedString();
    CharT data[N];
};

} // namespace _detail
} // namespace _impl
} // namespace bnet

typedef bnet::_impl::_detail::FixedString<char, 64, 1, 1, bnet::_impl::StdAllocator<char> > FixedString64;

struct Wrapper
{
    uint64_t field0;
    uint64_t field8;
    FixedString64 field10;

    Wrapper(Wrapper&& other)
        : field0(other.field0), field8(other.field8),
          field10(static_cast<FixedString64&&>(((char*)&field10) ? other.field10 : other.field10))
    {
    }
};

void std_Alloc_construct_Fn_CdpChunk(void* unused1, void* unused2, Wrapper* destination, Wrapper* source)
{
    ::new (destination) Wrapper(static_cast<Wrapper&&>(*source));
}
}   // namespace ns_std_Alloc_construct_Fn_CdpChunk

// @f4 0x142699f00
namespace ns_std_Move_bnet_CdpChunk_bnet_CdpChunk {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* apBlock);   // the library's deallocator
extern void* (*bnet_impl_Memory_s_allocator)(size_t auiSize);   // the library's allocator

namespace bnet {

enum LoggerSeverity {
    kLoggerSeverity_Error = 4
};

class BdkMemoryLogT;

// The library's logger.
class Logger {
public:
    template <class T>
    static void Log(LoggerSeverity aeSeverity, const char* apCategory, ...);
};

}  // namespace bnet

extern void* bnet_Logger_s_logFct;          // the log sink, when one is set
extern int bnet_Logger_s_minSeverity;            // the most severe level that is logged
extern int bnet_Logger_s_maxDetail;            // the logging threshold
extern const char str_FixedString_Warning_s_Add_BNET_FIXED_STR[];   // the library's log category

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
    template <class U> void destroy(U* apWhere) { if (apWhere)
            apWhere->~U(); }
};

template <class T, class U>
bool operator==(const StdAllocator<T>&, const StdAllocator<U>&) { return true; }
template <class T, class U>
bool operator!=(const StdAllocator<T>&, const StdAllocator<U>&) { return false; }

namespace _detail {

// FixedString<char,N,1,1>: the heap vector, the length and the characters in place.
template <class T, int N, int B1, int B2, class TAllocator>
class FixedString {
public:
    FixedString& operator=(FixedString&& arOther) {
        Clear();
        if (arOther.kHeap.capacity()) {
            kHeap = std::move(arOther.kHeap);
            uiLength = arOther.size();
        } else {
            Append(arOther.c_str(), arOther.size());
        }
        arOther.Clear();
        return *this;
    }
    unsigned __int64 size() const { return uiLength; }
    const T* c_str() const { return kHeap.capacity() ? &*kHeap.begin() : acBuffer; }
    void Clear() {
        uiLength = 0;
        acBuffer[0] = 0;
        kHeap.clear();
    }

private:
    void Append(const T* apText, unsigned __int64 auiLength);

    std::vector<T, TAllocator> kHeap;
    unsigned __int64 uiLength;
    T acBuffer[N];
};

}  // namespace _detail
}  // namespace _impl
}  // namespace bnet

// A named record (0x70 bytes): two values and a name.
struct NamedRecord {
    NamedRecord& operator=(NamedRecord&& arOther) {
        uiFirst = arOther.uiFirst;
        uiSecond = arOther.uiSecond;
        kName = std::move(arOther.kName);
        return *this;
    }

    unsigned __int64 uiFirst;                   // 0x00
    unsigned __int64 uiSecond;                  // 0x08
    bnet::_impl::_detail::FixedString<char, 64, 1, 1, bnet::_impl::StdAllocator<char> > kName;   // 0x10
};

// src: reasoned name 0x142699f00: std::_Move over the records: move-assigns [first, last) to dest, returns the end of dest.
NamedRecord* std_Move_bnet_CdpChunk_bnet_CdpChunk(NamedRecord* apFirst, NamedRecord* apLast, NamedRecord* apDest)
{
    for (; apFirst != apLast; ++apDest, ++apFirst)
        *apDest = std::move(*apFirst);
    return apDest;
}
}   // namespace ns_std_Move_bnet_CdpChunk_bnet_CdpChunk

// @f4 0x14269a030
namespace ns_std_vector_Umove_CdpChunk {
struct Tag
{
};
void std_Uninit_move_CdpChunk(void* apA, void* apB, void* apC, Tag* apD, void* apE, Tag aTag);

void std_vector_Umove_CdpChunk(void* apThis, void* apA, void* apB, void* apC)
{
	Tag kTag;
	std_Uninit_move_CdpChunk(apA, apB, apC, &kTag, 0, kTag);
}
}   // namespace ns_std_vector_Umove_CdpChunk

// @f4 0x14269a070
namespace ns_std_Uninit_def_fill_n_CdpChunk {
struct NamedCountEntry;
void std_Wrap_alloc_destroy_CdpChunk(void* apThis, NamedCountEntry* apItem);

namespace bnet
{
namespace _impl
{

template <class T>
class StdAllocator
{
public:
    template <class U>
    void construct(U* apItem)
    {
        ::new (apItem) U();
    }
    void destroy(T* apItem)
    {
        std_Wrap_alloc_destroy_CdpChunk(this, apItem);
    }
};

namespace _detail
{

// The heap block a FixedString moves to once its text outgrows the local buffer.
template <class CharT>
struct HeapCharVector
{
    HeapCharVector() : pFirst(0), pLast(0), pEnd(0) {}
    ~HeapCharVector();

    void Clear() { pLast = pFirst; }

    CharT* pFirst;
    CharT* pLast;
    CharT* pEnd;
};

// A string that keeps short text in its own buffer and moves to the heap when it grows.
template <class CharT, size_t LocalSize, bool abGrow, bool abTerminate, class Allocator>
class FixedString
{
public:
    FixedString() : m_heap(), m_length(0)
    {
        m_local[0] = 0;
        m_heap.Clear();
    }

private:
    HeapCharVector<CharT> m_heap;
    size_t m_length;
    CharT m_local[LocalSize];
};

}
}
}

typedef bnet::_impl::_detail::FixedString<char, 64, true, true, bnet::_impl::StdAllocator<char> > NameString;

// A named entry with two counters ahead of its name.
struct NamedCountEntry
{
    NamedCountEntry() : uiCount(0), uiTotal(0), kName() {}
    ~NamedCountEntry();

    uint64_t uiCount;
    uint64_t uiTotal;
    NameString kName;
};

// src: reasoned name; the standard library's default-construct-n over raw storage (std::_Uninit_def_fill_n shape)
// Default-constructs aCount entries in raw storage, destroying the ones already built if a constructor throws.
void std_Uninit_def_fill_n_CdpChunk(NamedCountEntry* apFirst, size_t aCount, bnet::_impl::StdAllocator<NamedCountEntry>& arAllocator)
{
    NamedCountEntry* pNext = apFirst;
    try
    {
        for (; 0 < aCount; --aCount, ++apFirst)
            arAllocator.construct(apFirst);
    }
    catch (...)
    {
        for (; pNext != apFirst; ++pNext)
            arAllocator.destroy(pNext);
        throw;
    }
}
}   // namespace ns_std_Uninit_def_fill_n_CdpChunk

// @f4 0x14269a0e0
namespace ns_std_Uninit_move_CdpChunk {
// Destroys one element through the allocator.
void std_Wrap_alloc_destroy_CdpChunk(void* allocator, void* element);

namespace bnet {
namespace _impl {
template <class T>
class StdAllocator : public std::allocator<T> {
public:
    StdAllocator() throw() {}
    void destroy(T* p) { std_Wrap_alloc_destroy_CdpChunk(this, p); }
};

namespace _detail {
template <class Char, int N1, int N2, int N3, class Alloc>
class FixedString {
public:
    char pad[0x60];
    FixedString(FixedString&&);
    ~FixedString();
};
}

template <int N1, int N2, int N3, class Alloc>
class FixedString : public _detail::FixedString<char, N1, N2, N3, Alloc> {
public:
    FixedString(FixedString&& o) : _detail::FixedString<char, N1, N2, N3, Alloc>((_detail::FixedString<char, N1, N2, N3, Alloc>&&)o) {}
};
}

typedef _impl::FixedString<64, 1, 1, _impl::StdAllocator<char> > FixedString64;

class CdpChunk {
public:
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    FixedString64 unk10;
    CdpChunk(CdpChunk&& o) : unk00(o.unk00), unk08(o.unk08), unk10((FixedString64&&)o.unk10) {}
    ~CdpChunk() {}
};
}

typedef bnet::CdpChunk TargetElement;
typedef bnet::_impl::StdAllocator<TargetElement> TargetAlloc;

// src: PDB 1.10.155 0x14269a0e0

template TargetElement* std::_Uninit_move<TargetElement*, TargetElement*, TargetAlloc, TargetElement>(
    TargetElement*, TargetElement*, TargetElement*, std::_Wrap_alloc<TargetAlloc>&, TargetElement*, std::_Nonscalar_ptr_iterator_tag);
}   // namespace ns_std_Uninit_move_CdpChunk

// @f4 0x14269a150
namespace ns_std_Uninitialized_default_fill_n_CdpChunk {
struct Tag
{
};
void std_Uninit_def_fill_n_CdpChunk(void* apA, void* apB, void* apC, void* apD, Tag aTag);

void std_Uninitialized_default_fill_n_CdpChunk(void* apA, void* apB, void* apC)
{
	Tag kTag;
	std_Uninit_def_fill_n_CdpChunk(apA, apB, apC, 0, kTag);
}
}   // namespace ns_std_Uninitialized_default_fill_n_CdpChunk

// @f4 0x14269a170
namespace ns_std_Uninitialized_move_CdpChunk {
// std_Uninitialized_move_CdpChunk: passes its four arguments on to std_Uninit_move_CdpChunk with a null fifth argument and an empty tag object
// (passed by value, which is why the call is not a tail jump).
// src: reasoned (name unknown)

struct Tag {
};

void std_Uninit_move_CdpChunk(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, void* a_extra, Tag a_tag);

void std_Uninitialized_move_CdpChunk(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4)
{
    Tag tag;
    std_Uninit_move_CdpChunk(a_arg1, a_arg2, a_arg3, a_arg4, 0, tag);
}
}   // namespace ns_std_Uninitialized_move_CdpChunk

// @f4 0x14269a1e0
namespace ns_std_Wrap_alloc_construct_CdpChunk {
class Field
{
public:
    void* m_a;
    void* m_b;
    void* m_c;
    void* m_d;
    char m_buf[64];
    Field() { }
    Field(Field&& other);
};

void bnet_impl_detail_FixedString_ctor_char_64(void* dst, void* src);

class Obj
{
public:
    void* m_f0;
    void* m_f1;
    Field m_field;
    Obj(Obj&& other, Obj* target)
    {
        if (target)
        {
            m_f0 = other.m_f0;
            m_f1 = other.m_f1;
            void* d = &m_field;
            void* s = &other.m_field;
            bnet_impl_detail_FixedString_ctor_char_64(d, s);
        }
    }
};

// src: PC_PDB_2019 0x14269a1e0
void std_Wrap_alloc_construct_CdpChunk(void* self, Obj* dst, Obj& src)
{
    new (dst) Obj(static_cast<Obj&&>(src), dst);
}
}   // namespace ns_std_Wrap_alloc_construct_CdpChunk

// @f4 0x14269a220
namespace ns_std_allocator_traits_construct_CdpChunk {
class Field
{
public:
    void* m_a;
    void* m_b;
    void* m_c;
    void* m_d;
    char m_buf[64];
    Field() { }
    Field(Field&& other);
};

void bnet_impl_detail_FixedString_ctor_char_64(void* dst, void* src);

class Obj
{
public:
    void* m_f0;
    void* m_f1;
    Field m_field;
    Obj(Obj&& other, Obj* target)
    {
        if (target)
        {
            m_f0 = other.m_f0;
            m_f1 = other.m_f1;
            void* d = &m_field;
            void* s = &other.m_field;
            bnet_impl_detail_FixedString_ctor_char_64(d, s);
        }
    }
};

// src: PC_PDB_2019 0x14269a220
void std_allocator_traits_construct_CdpChunk(void* self, Obj* dst, Obj& src)
{
    new (dst) Obj(static_cast<Obj&&>(src), dst);
}
}   // namespace ns_std_allocator_traits_construct_CdpChunk

// @f4 0x14269a260
namespace ns_std_Wrap_alloc_destroy_CdpChunk {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* block);
struct Object {
    char pad00[0x10];
    void* first;  // 10
    void* last;   // 18
    void* end;    // 20
};

// Frees the object's block at +0x10 through the function at 0x1465a34c0 and clears it.
void std_Wrap_alloc_destroy_CdpChunk(void* self, Object* object)
{
    if (object) {
        if (object->first) {
            bnet_impl_detail_ToValue_ctor_helper(object->first);
            object->first = 0;
            object->last = 0;
            object->end = 0;
        }
    }
}
}   // namespace ns_std_Wrap_alloc_destroy_CdpChunk

// @f4 0x14269a2a0
namespace ns_std_allocator_traits_destroy_CdpChunk {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* block);
struct Object {
    char pad00[0x10];
    void* first;  // 10
    void* last;   // 18
    void* end;    // 20
};

// Frees the object's block at +0x10 through the function at 0x1465a34c0 and clears it.
void std_allocator_traits_destroy_CdpChunk(void* self, Object* object)
{
    if (object) {
        if (object->first) {
            bnet_impl_detail_ToValue_ctor_helper(object->first);
            object->first = 0;
            object->last = 0;
            object->end = 0;
        }
    }
}
}   // namespace ns_std_allocator_traits_destroy_CdpChunk

// @f4 0x14269ab00
namespace ns_std_vector_bnet_CdpChunk_bnet_impl_StdAllocator_bnet_CdpChunk_dtor {
void std_vector_bnet_CdpChunk_bnet_impl_StdAllocator_bnet_CdpChunk_Tidy();

void std_vector_bnet_CdpChunk_bnet_impl_StdAllocator_bnet_CdpChunk_dtor(void)
{
    std_vector_bnet_CdpChunk_bnet_impl_StdAllocator_bnet_CdpChunk_Tidy();
    return;
}
}   // namespace ns_std_vector_bnet_CdpChunk_bnet_impl_StdAllocator_bnet_CdpChunk_dtor

// @f4 0x14269be30
// Does nothing (an empty override or callback).
void std_Vector_const_iterator_Compat_CdpChunk()
{
}

// @f4 0x14269be40
namespace ns_std_vector_bnet_CdpChunk_bnet_impl_StdAllocator_bnet_CdpChunk_Destroy {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* handle);

struct ArrayRecord
{
    uint64_t unk00;
    uint64_t unk08;
    void* handle;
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
};

void std_vector_bnet_CdpChunk_bnet_impl_StdAllocator_bnet_CdpChunk_Destroy(ArrayRecord* unused, ArrayRecord* first, ArrayRecord* last)
{
    if (first == last)
        return;

    for (ArrayRecord* record = first; record != last; ++record)
    {
        if (record && record->handle)
        {
            bnet_impl_detail_ToValue_ctor_helper(record->handle);
            record->handle = 0;
            record->unk18 = 0;
            record->unk20 = 0;
        }
    }
}
}   // namespace ns_std_vector_bnet_CdpChunk_bnet_impl_StdAllocator_bnet_CdpChunk_Destroy

// @f4 0x14269beb0
namespace ns_std_vector_bnet_CdpChunk_bnet_impl_StdAllocator_bnet_CdpChunk_Grow_to {
size_t std_vector_bnet_CdpChunk_bnet_impl_StdAllocator_bnet_CdpChunk_Grow_to(const uint8_t* const* vec, size_t count)
{
    size_t cap = static_cast<size_t>((vec[2] - vec[0]) / 112);
    const size_t maxSize = 0x249249249249249ULL;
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
}   // namespace ns_std_vector_bnet_CdpChunk_bnet_impl_StdAllocator_bnet_CdpChunk_Grow_to

// @f4 0x14269bf10
namespace ns_std_vector_bnet_CdpChunk_bnet_impl_StdAllocator_bnet_CdpChunk_Inside {
struct Obj {
    unsigned __int64 m_start;
    unsigned __int64 m_end;
};
bool std_vector_bnet_CdpChunk_bnet_impl_StdAllocator_bnet_CdpChunk_Inside(Obj* self, unsigned __int64 v) { bool a = v < self->m_end; bool b = self->m_start <= v; return a && b; }
}   // namespace ns_std_vector_bnet_CdpChunk_bnet_impl_StdAllocator_bnet_CdpChunk_Inside

// @f4 0x14269bf30
namespace ns_std_vector_bnet_CdpChunk_bnet_impl_StdAllocator_bnet_CdpChunk_Make_iter {
// std_vector_bnet_CdpChunk_bnet_impl_StdAllocator_bnet_CdpChunk_Make_iter: wraps the given pointer in a handle-sized result (returned through the caller's buffer).
// src: reasoned (name unknown)
struct Result {
    Result(void* a_value) : value(a_value) {}

    void* value;  // 00
};

struct Object {
    uint64_t unk00;  // 00

    Result std_vector_bnet_CdpChunk_bnet_impl_StdAllocator_bnet_CdpChunk_Make_iter(void* a_value);
};

Result Object::std_vector_bnet_CdpChunk_bnet_impl_StdAllocator_bnet_CdpChunk_Make_iter(void* a_value)
{
    return Result(a_value);
}
}   // namespace ns_std_vector_bnet_CdpChunk_bnet_impl_StdAllocator_bnet_CdpChunk_Make_iter

// @f4 0x14269bf40
// Does nothing (an empty override or callback).
void std_vector_Orphan_range_CdpChunk()
{
}

// @f4 0x14269bf50
namespace ns_std_vector_bnet_CdpChunk_bnet_impl_StdAllocator_bnet_CdpChunk_Reallocate {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

namespace bnet { namespace _impl {
template<class T> class StdAllocator;
namespace _detail {
template<class C, size_t N, bool Grow, bool Terminate, class Alloc>
class FixedString {
public:
    C* first;
    C* last;
    C* limit;
    size_t size;
    C local[N];
    FixedString(FixedString&& source);

    ~FixedString() {
        if (first) {
            bnet_impl_detail_ToValue_ctor_helper(first);
            first = nullptr;
            last = nullptr;
            limit = nullptr;
        }
    }

};
}
template<size_t N, bool Grow, bool Terminate, class Alloc>
class FixedString : public _detail::FixedString<char,N,Grow,Terminate,Alloc> {
    typedef _detail::FixedString<char,N,Grow,Terminate,Alloc> Base;
public:
    FixedString(FixedString&& other) : Base(std::move(other)) {}
};
}}
typedef bnet::_impl::FixedString<64,true,true,bnet::_impl::StdAllocator<char> > NameString;

struct RecordWithName {
    unsigned long long field0;
    unsigned long long field8;
    NameString value;
};
typedef RecordWithName Element;
static_assert(sizeof(Element) == 112, "record stride");
namespace bnet { namespace _impl {
template<class T> class StdAllocator : public std::allocator<T> {
public:
    template<class U> struct rebind { typedef StdAllocator<U> other; };
};
}}
typedef std::_Wrap_alloc<bnet::_impl::StdAllocator<Element> > RangeAllocator;
Element* std_Uninit_move_CdpChunk(Element* first, Element* last, Element* out,
                       RangeAllocator& alloc, Element*, std::_Nonscalar_ptr_iterator_tag);
inline Element* MoveRange(Element* first, Element* last, Element* out) {
    RangeAllocator alloc;
    std::_Nonscalar_ptr_iterator_tag tag;
    return std_Uninit_move_CdpChunk(first, last, out, alloc, nullptr, tag);
}
struct Vector {
    Element* first;
    Element* last;
    Element* limit;
    void std_vector_bnet_CdpChunk_bnet_impl_StdAllocator_bnet_CdpChunk_Reallocate(size_t count);
};
// src: the range move and element destruction in this target establish the element stride and cleanup.
void Vector::std_vector_bnet_CdpChunk_bnet_impl_StdAllocator_bnet_CdpChunk_Reallocate(size_t count) {
    Element* replacement = static_cast<Element*>(bnet_impl_Memory_s_allocator(count * sizeof(Element)));
    try {
        MoveRange(first,last,replacement);
    } catch (...) {
        bnet_impl_detail_ToValue_ctor_helper(replacement);
        throw;
    }
    size_t previousSize = last - first;
    if (first) {
        Element* stop = last;
        for (Element* item = first; item != stop; ++item)
            if (item) item->~Element();
        bnet_impl_detail_ToValue_ctor_helper(first);
    }
    limit = replacement + count;
    last = replacement + previousSize;
    first = replacement;
}
}   // namespace ns_std_vector_bnet_CdpChunk_bnet_impl_StdAllocator_bnet_CdpChunk_Reallocate

// @f4 0x14269c050
namespace ns_std_vector_bnet_CdpChunk_bnet_impl_StdAllocator_bnet_CdpChunk_Reserve {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Element {
    char data[0x70];
};
struct Vector {
    Element* first;
    Element* last;
    Element* end;
};
size_t std_vector_bnet_CdpChunk_bnet_impl_StdAllocator_bnet_CdpChunk_Grow_to(Vector* vector, size_t count);
void std_vector_bnet_CdpChunk_bnet_impl_StdAllocator_bnet_CdpChunk_Reallocate(Vector* vector, size_t capacity);

// Makes room for count more 0x70-byte elements (growth from std_vector_bnet_CdpChunk_bnet_impl_StdAllocator_bnet_CdpChunk_Grow_to, reallocation by std_vector_bnet_CdpChunk_bnet_impl_StdAllocator_bnet_CdpChunk_Reallocate).
void std_vector_bnet_CdpChunk_bnet_impl_StdAllocator_bnet_CdpChunk_Reserve(Vector* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->last) < count) {
        size_t size = vector->last - vector->first;
        if (0x249249249249249 - size < count) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_bnet_CdpChunk_bnet_impl_StdAllocator_bnet_CdpChunk_Reallocate(vector, std_vector_bnet_CdpChunk_bnet_impl_StdAllocator_bnet_CdpChunk_Grow_to(vector, size + count));
    }
}
}   // namespace ns_std_vector_bnet_CdpChunk_bnet_impl_StdAllocator_bnet_CdpChunk_Reserve

// @f4 0x14269c0f0
namespace ns_std_vector_bnet_CdpChunk_bnet_impl_StdAllocator_bnet_CdpChunk_Tidy {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* memory);

// The game's std::vector layout (VS2012).
struct VectorStorage {
    void* first;
    void* last;
    void* end;
};

struct TrackedEntry {
    uint8_t unk00[0x10];
    VectorStorage samples;
    uint8_t unk28[0x48];
};

struct TrackedEntryVector {
    void std_vector_bnet_CdpChunk_bnet_impl_StdAllocator_bnet_CdpChunk_Tidy();

    TrackedEntry* first;
    TrackedEntry* last;
    TrackedEntry* end;
};

// Frees every entry's samples and then the entries themselves.
void TrackedEntryVector::std_vector_bnet_CdpChunk_bnet_impl_StdAllocator_bnet_CdpChunk_Tidy() {
    if (first) {
        TrackedEntry* stop = last;
        for (TrackedEntry* entry = first; entry != stop; ++entry) {
            if (entry && entry->samples.first) {
                bnet_impl_detail_ToValue_ctor_helper(entry->samples.first);
                entry->samples.first = 0;
                entry->samples.last = 0;
                entry->samples.end = 0;
            }
        }
        bnet_impl_detail_ToValue_ctor_helper(first);
        first = 0;
        last = 0;
        end = 0;
    }
}
}   // namespace ns_std_vector_bnet_CdpChunk_bnet_impl_StdAllocator_bnet_CdpChunk_Tidy

// @f4 0x14269c1b0
// std_vector_bnet_CdpChunk_bnet_impl_StdAllocator_bnet_CdpChunk_Xlen: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void std_vector_bnet_CdpChunk_bnet_impl_StdAllocator_bnet_CdpChunk_Xlen()
{
    std::_Xlength_error("vector<T> too long");
}

// @f4 0x14269c350
namespace ns_std_vector_bnet_CdpChunk_bnet_impl_StdAllocator_bnet_CdpChunk_clear {
extern void* bnet_impl_detail_ToValue_ctor_helper;

struct PooledItem {
    uint64_t unk00;
    uint64_t unk08;
    void* handle;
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
};

struct ItemPool {
    PooledItem* begin;
    PooledItem* end;
};

void std_vector_bnet_CdpChunk_bnet_impl_StdAllocator_bnet_CdpChunk_clear(ItemPool* pool)
{
    PooledItem* end = pool->end;
    PooledItem* item = pool->begin;

    if (item != end)
    {
        do
        {
            if (item != nullptr && item->handle != nullptr)
            {
                ((void (*)(void*))bnet_impl_detail_ToValue_ctor_helper)(item->handle);
                item->handle = nullptr;
                item->unk18 = 0;
                item->unk20 = 0;
            }
            item = (PooledItem*)((char*)item + 0x70);
        } while (item != end);

        pool->begin = pool->begin;
    }
    pool->end = pool->begin;
}
}   // namespace ns_std_vector_bnet_CdpChunk_bnet_impl_StdAllocator_bnet_CdpChunk_clear

// @f4 0x14269c4b0
namespace ns_std_vector_bnet_CdpChunk_bnet_impl_StdAllocator_bnet_CdpChunk_erase {
struct Entry {
    void* object;
    void (*release)(void*);
};

struct IteratorTag {};

struct Iterator : IteratorTag {
    Entry* position;
    Iterator() : position(0) {}
    Iterator(Entry* start) : position(start) {}
};

struct EntryArray {
    Entry* first;
    Entry* last;
    Iterator std_vector_bnet_CdpChunk_bnet_impl_StdAllocator_bnet_CdpChunk_erase(Iterator from, Iterator to);
};

Entry* std_Move_bnet_CdpChunk_bnet_CdpChunk(Entry* from, Entry* to, Entry* dest, IteratorTag tag);
void std_vector_bnet_CdpChunk_bnet_impl_StdAllocator_bnet_CdpChunk_Destroy(EntryArray* array, Entry* from, Entry* to);
void std_vector_bnet_CdpChunk_bnet_impl_StdAllocator_bnet_CdpChunk_clear(EntryArray* array);

// Removes the entries in [from, to) and returns an iterator to the entry now at 'from'.
Iterator EntryArray::std_vector_bnet_CdpChunk_bnet_impl_StdAllocator_bnet_CdpChunk_erase(Iterator from, Iterator to)
{
    if (from.position == first && to.position == last) {
        std_vector_bnet_CdpChunk_bnet_impl_StdAllocator_bnet_CdpChunk_clear(this);
        return from;
    }
    if (from.position != to.position) {
        Entry* newLast = std_Move_bnet_CdpChunk_bnet_CdpChunk(to.position, last, from.position, from);
        std_vector_bnet_CdpChunk_bnet_impl_StdAllocator_bnet_CdpChunk_Destroy(this, newLast, last);
        last = newLast;
        return from;
    }
    return from;
}
}   // namespace ns_std_vector_bnet_CdpChunk_bnet_impl_StdAllocator_bnet_CdpChunk_erase

// @f4 0x14269c620
namespace ns_std_vector_bnet_CdpChunk_bnet_impl_StdAllocator_bnet_CdpChunk_push_back {
namespace bnet { namespace _impl {
template<class T> class StdAllocator;
namespace _detail {
template<class C, size_t N, bool Grow, bool Terminate, class Alloc>
class FixedString {
public:
    C* first;
    C* last;
    C* limit;
    size_t size;
    C local[N];
    FixedString(FixedString&& source);
};
}
template<size_t N, bool Grow, bool Terminate, class Alloc>
class FixedString : public _detail::FixedString<char,N,Grow,Terminate,Alloc> {
    typedef _detail::FixedString<char,N,Grow,Terminate,Alloc> Base;
public:
    FixedString(FixedString&& other) : Base(std::move(other)) {}
};
}}
typedef bnet::_impl::FixedString<64,true,true,bnet::_impl::StdAllocator<char> > NameString;

struct NameRecord {
    unsigned long long field0;
    unsigned long long field8;
    NameString name;
    NameRecord(NameRecord&& source)
        : field0(source.field0), field8(source.field8), name(std::move(source.name)) {}
};
static_assert(sizeof(NameRecord) == 112, "record stride");
typedef NameRecord Element;
class NameRecordVector {
public:
    Element* first;
    Element* last;
    Element* limit;

    void std_vector_bnet_CdpChunk_bnet_impl_StdAllocator_bnet_CdpChunk_Reserve(size_t extra);
    void std_vector_bnet_CdpChunk_bnet_impl_StdAllocator_bnet_CdpChunk_push_back(Element&& entry);
};

// src: vector storage, reserve call, alias handling and placement construction verified against the target.
void NameRecordVector::std_vector_bnet_CdpChunk_bnet_impl_StdAllocator_bnet_CdpChunk_push_back(Element&& entry)
{
    std::allocator<Element> allocator;
    if (&entry < last && first <= &entry) {
        size_t index = &entry - first;
        if (last == limit)
            std_vector_bnet_CdpChunk_bnet_impl_StdAllocator_bnet_CdpChunk_Reserve(1);
        std::allocator_traits<std::allocator<Element> >::construct(allocator, last, std::move(first[index]));
    } else {
        if (last == limit)
            std_vector_bnet_CdpChunk_bnet_impl_StdAllocator_bnet_CdpChunk_Reserve(1);
        std::allocator_traits<std::allocator<Element> >::construct(allocator, last, std::move(entry));
    }
    ++last;
}
}   // namespace ns_std_vector_bnet_CdpChunk_bnet_impl_StdAllocator_bnet_CdpChunk_push_back

// @f4 0x14269c770
namespace ns_std_vector_bnet_CdpChunk_bnet_impl_StdAllocator_bnet_CdpChunk_reserve {
// A 0x70-byte vector element.
struct VectorItem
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
};

// The three pointers of a std::vector of those elements.
struct VectorItemList
{
    VectorItem* first;
    VectorItem* last;
    VectorItem* end;

    void std_vector_bnet_CdpChunk_bnet_impl_StdAllocator_bnet_CdpChunk_Reallocate(size_t count);
    void std_vector_bnet_CdpChunk_bnet_impl_StdAllocator_bnet_CdpChunk_reserve(size_t count);
};

// Grows the storage to hold at least count elements (std::vector::reserve).
void VectorItemList::std_vector_bnet_CdpChunk_bnet_impl_StdAllocator_bnet_CdpChunk_reserve(size_t count)
{
    if (static_cast<size_t>(end - first) < count) {
        if (static_cast<size_t>(-1) / sizeof(VectorItem) < count)
            std::_Xlength_error("vector<T> too long");
        std_vector_bnet_CdpChunk_bnet_impl_StdAllocator_bnet_CdpChunk_Reallocate(count);
    }
}
}   // namespace ns_std_vector_bnet_CdpChunk_bnet_impl_StdAllocator_bnet_CdpChunk_reserve

// @f4 0x14269c940
namespace ns_std_vector_bnet_CdpChunk_bnet_impl_StdAllocator_bnet_CdpChunk_resize {
namespace bnet
{
struct CdpChunk
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned __int64 unk58;
    unsigned __int64 unk60;
    unsigned __int64 unk68;
};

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

typedef std::vector<bnet::CdpChunk, bnet::_impl::StdAllocator<bnet::CdpChunk> > ChunkVec;
typedef std::_Wrap_alloc<bnet::_impl::StdAllocator<bnet::CdpChunk> > ChunkAlloc;

bnet::CdpChunk* std_Move_bnet_CdpChunk_bnet_CdpChunk(bnet::CdpChunk* first, bnet::CdpChunk* last, bnet::CdpChunk* dest,
                              std::_Nonscalar_ptr_iterator_tag tag);
void std_Uninit_def_fill_n_CdpChunk(bnet::CdpChunk* first, size_t count, ChunkAlloc& al, bnet::CdpChunk* val,
                   std::_Nonscalar_ptr_iterator_tag tag);

inline void UninitializedDefaultFillN(bnet::CdpChunk* first, size_t count, ChunkAlloc& al)
{
    std_Uninit_def_fill_n_CdpChunk(first, count, al, std::_Val_type(first), std::_Ptr_cat(first, first));
}

struct ChunkVector : ChunkVec
{
    void std_vector_bnet_CdpChunk_bnet_impl_StdAllocator_bnet_CdpChunk_clear();
    void std_vector_bnet_CdpChunk_bnet_impl_StdAllocator_bnet_CdpChunk_Destroy(bnet::CdpChunk* first, bnet::CdpChunk* last);
    void std_vector_bnet_CdpChunk_bnet_impl_StdAllocator_bnet_CdpChunk_Reserve(size_t count);
    void std_vector_bnet_CdpChunk_bnet_impl_StdAllocator_bnet_CdpChunk_Tidy();
    void std_vector_bnet_CdpChunk_bnet_impl_StdAllocator_bnet_CdpChunk_resize(size_t _Newsize);
};

// src: reasoned (std::vector<bnet::CdpChunk, StdAllocator>::resize with _Tidy std_vector_bnet_CdpChunk_bnet_impl_StdAllocator_bnet_CdpChunk_Tidy on unwind)
void ChunkVector::std_vector_bnet_CdpChunk_bnet_impl_StdAllocator_bnet_CdpChunk_resize(size_t _Newsize)
{
    if (_Newsize < size())
    {
        bnet::CdpChunk* newLast = this->_Myfirst + _Newsize;
        if (newLast == this->_Myfirst)
            std_vector_bnet_CdpChunk_bnet_impl_StdAllocator_bnet_CdpChunk_clear();
        else if (newLast != this->_Mylast)
        {
            bnet::CdpChunk* ptr = std_Move_bnet_CdpChunk_bnet_CdpChunk(this->_Mylast, this->_Mylast, newLast, std::_Ptr_cat(this->_Mylast, newLast));
            std_vector_bnet_CdpChunk_bnet_impl_StdAllocator_bnet_CdpChunk_Destroy(ptr, this->_Mylast);
            this->_Mylast = ptr;
        }
    }
    else if (size() < _Newsize)
    {
        _Alty _Alval(this->_Getal());
        std_vector_bnet_CdpChunk_bnet_impl_StdAllocator_bnet_CdpChunk_Reserve(_Newsize - size());
        try
        {
            UninitializedDefaultFillN(this->_Mylast, _Newsize - size(), _Alval);
        }
        catch (...)
        {
            std_vector_bnet_CdpChunk_bnet_impl_StdAllocator_bnet_CdpChunk_Tidy();
            throw;
        }
        this->_Mylast += _Newsize - size();
    }
}
}   // namespace ns_std_vector_bnet_CdpChunk_bnet_impl_StdAllocator_bnet_CdpChunk_resize

// @f4 0x14269ee10
int bnet_impl_StringUtil_Compare_char_uint64(__int64, __int64, __int64);

static inline const uint64_t& min_id(const uint64_t& a, const uint64_t& b)
{
    return b < a ? b : a;
}

__int64 std_Find_if_bnet_ElementNode_bnet_KeyIs(__int64 first, __int64 last, __int64 key)
{
    __int64 cursor;
    unsigned int r;
    __int64 nodekey2;
    __int64 keyValue2;
    __int64 result;
    __int64 node = first;
    if (first != last) {
        cursor = first + 16;
        do {
            if (*(uint64_t*)cursor == *(uint64_t*)((char*)key + 8)) {
                uint64_t keyValue = *(uint64_t*)(key + 8);
                uint64_t nodekey = *(uint64_t*)cursor;
                auto t1 = *(__int64*)(cursor - 8);
                r = bnet_impl_StringUtil_Compare_char_uint64(t1, *(__int64*)key, min_id(nodekey, keyValue));
                if ((uint64_t)r <= 0) {
                    nodekey2 = *(__int64*)cursor;
                    keyValue2 = *(__int64*)(key + 8);
                    if (nodekey2 != keyValue2) {
                        r = (unsigned __int64)nodekey2 > (unsigned __int64)keyValue2 ? 1 : -1;
                    }
                    if (r == 0) {
                        result = node;
                        return result;
                    }
                }
            }
            node += 72;
            cursor += 72;
        } while (node != last);
        result = node;
        return result;
    }
    else {
    return first;
}
}

// @f4 0x14269ef30
namespace ns_std_vector_Umove_BasicSubString_char {
struct Tag
{
};
void std_Uninit_move_BasicSubString_char(void* apA, void* apB, void* apC, Tag* apD, void* apE, Tag aTag);

void std_vector_Umove_BasicSubString_char(void* apThis, void* apA, void* apB, void* apC)
{
	Tag kTag;
	std_Uninit_move_BasicSubString_char(apA, apB, apC, &kTag, 0, kTag);
}
}   // namespace ns_std_vector_Umove_BasicSubString_char

// @f4 0x14269ef80
namespace ns_std_Uninit_move_BasicSubString_char {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

struct Elem16
{
    uint64_t a;
    uint64_t b;
};


Elem16* std_Uninit_move_BasicSubString_char(Elem16* first, Elem16* last, Elem16* dest, Alloc& al)
{
    Elem16* start = dest;
    try
    {
        for (; first != last; ++dest, ++first)
        {
            if (dest)
                *dest = *first;
        }
    }
    catch (...)
    {
        for (; start != dest; ++start)
            ;
        throw;
    }
    return dest;
}
}   // namespace ns_std_Uninit_move_BasicSubString_char

// @f4 0x14269efc0
namespace ns_std_Uninitialized_move_BasicSubString_char {
// std_Uninitialized_move_BasicSubString_char: passes its four arguments on to std_Uninit_move_BasicSubString_char with a null fifth argument and an empty tag object
// (passed by value, which is why the call is not a tail jump).
// src: reasoned (name unknown)

struct Tag {
};

void std_Uninit_move_BasicSubString_char(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, void* a_extra, Tag a_tag);

void std_Uninitialized_move_BasicSubString_char(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4)
{
    Tag tag;
    std_Uninit_move_BasicSubString_char(a_arg1, a_arg2, a_arg3, a_arg4, 0, tag);
}
}   // namespace ns_std_Uninitialized_move_BasicSubString_char

// @f4 0x14269f060
namespace ns_std_find_if_bnet_ElementNode_bnet_KeyIs {
uint64_t std_Find_if_bnet_ElementNode_bnet_KeyIs(uint64_t, uint64_t, uint64_t);

uint64_t std_find_if_bnet_ElementNode_bnet_KeyIs(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg3);
    localState1.value1 = value1;
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg3 + 0x8);
    localState1.value2 = value3;
    const uint64_t callResult1 = std_Find_if_bnet_ElementNode_bnet_KeyIs(arg1, arg2, reinterpret_cast<uintptr_t>(&localState1));
    return callResult1;
}
}   // namespace ns_std_find_if_bnet_ElementNode_bnet_KeyIs

// @f4 0x14269f220
namespace ns_std_vector_dtor_BasicSubString_char {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void std_vector_dtor_BasicSubString_char(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_std_vector_dtor_BasicSubString_char

// @f4 0x1426a0500
namespace ns_std_vector_Reallocate_BasicSubString_char {
// The VS2012 std::vector<T>::_Reallocate of a 16-byte element, with the unit's allocation hooks (reasoned name pending).
extern void* (*bnet_impl_Memory_s_allocator)(size_t aSize);   // the unit's allocation hook
extern void (*bnet_impl_detail_ToValue_ctor_helper_address)(void* apBlock);    // the unit's free hook

// An owning pointer with its deleter (bnet).
// A 16-byte element of the vector (two pointer-sized words, no destructor).
struct VectorItem
{
    void* first;
    void* second;
};

struct _Nonscalar_ptr_iterator_tag
{
};

// The allocator of the vector, forwarding to the hooks.
struct ItemAllocator
{
    VectorItem* allocate(size_t aCount) { return (VectorItem*)bnet_impl_Memory_s_allocator(aCount * sizeof(VectorItem)); }
    void deallocate(VectorItem* apBlock, size_t) { bnet_impl_detail_ToValue_ctor_helper_address(apBlock); }
    void destroy(VectorItem*) {}
};

inline _Nonscalar_ptr_iterator_tag _Ptr_cat(VectorItem*&, VectorItem*&)
{
    _Nonscalar_ptr_iterator_tag _Cat;
    return _Cat;
}

// std::_Uninit_move<VectorItem*, VectorItem*, ItemAllocator, VectorItem>
VectorItem* std_Uninit_move_BasicSubString_char(VectorItem* _First, VectorItem* _Last, VectorItem* _Dest,
                            ItemAllocator& _Al, VectorItem* _Valty, _Nonscalar_ptr_iterator_tag _Tag);

class ItemVector
{
public:
    void std_vector_Reallocate_BasicSubString_char(size_t _Count);

    void _Destroy(VectorItem* _First, VectorItem* _Last)
    {
        ItemAllocator _Al;
        for (; _First != _Last; ++_First)
            _Al.destroy(_First);
    }

    VectorItem* _Myfirst;   // 00
    VectorItem* _Mylast;    // 08
    VectorItem* _Myend;     // 10
};

void ItemVector::std_vector_Reallocate_BasicSubString_char(size_t _Count)
{
    ItemAllocator _Al;
    VectorItem* _Ptr = _Al.allocate(_Count);

    try {
        std_Uninit_move_BasicSubString_char(_Myfirst, _Mylast, _Ptr, _Al, (VectorItem*)0, _Ptr_cat(_Myfirst, _Ptr));
    } catch (...) {
        _Al.deallocate(_Ptr, _Count);
        throw;
    }

    size_t _Size = _Mylast - _Myfirst;
    if (_Myfirst != 0) {
        _Destroy(_Myfirst, _Mylast);
        _Al.deallocate(_Myfirst, _Myend - _Myfirst);
    }

    _Myend = _Ptr + _Count;
    _Mylast = _Ptr + _Size;
    _Myfirst = _Ptr;
}
}   // namespace ns_std_vector_Reallocate_BasicSubString_char

// @f4 0x1426a05a0
namespace ns_std_vector_Reserve_BasicSubString_char {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Element {
    char data[0x10];
};
struct Vector {
    Element* first;
    Element* last;
    Element* end;
};
void std_vector_Reallocate_BasicSubString_char(Vector* vector, size_t capacity);

// The capacity to grow to for count elements (half again, at least count).
inline size_t GrowTo(const Vector* vector, size_t count)
{
    size_t capacity = vector->end - vector->first;
    capacity = 0xFFFFFFFFFFFFFFF - capacity / 2 < capacity ? 0 : capacity + capacity / 2;
    if (capacity < count) {
        capacity = count;
    }
    return capacity;
}

// Makes room for count more 0x10-byte elements (reallocation by std_vector_Reallocate_BasicSubString_char).
void std_vector_Reserve_BasicSubString_char(Vector* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->last) < count) {
        size_t size = vector->last - vector->first;
        if (0xFFFFFFFFFFFFFFF - size < count) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_BasicSubString_char(vector, GrowTo(vector, size + count));
    }
}
}   // namespace ns_std_vector_Reserve_BasicSubString_char

// @f4 0x1426a0630
namespace ns_std_vector_Tidy_BasicSubString_char {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void std_vector_Tidy_BasicSubString_char(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_std_vector_Tidy_BasicSubString_char

// @f4 0x1426a0670
// std_vector_Xlen_BasicSubString_char: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void std_vector_Xlen_BasicSubString_char()
{
    std::_Xlength_error("vector<T> too long");
}

// @f4 0x1426a0990
namespace ns_std_vector_push_back_BasicSubString_char {
extern "C" void std_vector_Reserve_BasicSubString_char(void* self, int flag);

struct Cls {
    uint8_t* begin;
    uint8_t* end;
    uint8_t* capacity;
};

extern "C" void std_vector_push_back_BasicSubString_char(Cls* self, uint8_t* pos)
{
    uint8_t* rax = self->end;
    uint8_t* rdi = pos;
    if (pos < rax && self->begin <= pos) {
        uint64_t diff = static_cast<uint64_t>(pos - self->begin);
        if (rax == self->capacity) {
            std_vector_Reserve_BasicSubString_char(self, 1);
        }
        rdi = reinterpret_cast<uint8_t*>((diff & 0xfffffffffffffff0ULL) + reinterpret_cast<uint64_t>(self->begin));
    } else {
        if (rax == self->capacity) {
            std_vector_Reserve_BasicSubString_char(self, 1);
        }
    }
    uint8_t* rcx = self->end;
    if (rcx != nullptr) {
        *reinterpret_cast<uint64_t*>(rcx) = *reinterpret_cast<uint64_t*>(rdi);
        *reinterpret_cast<uint64_t*>(rcx + 8) = *reinterpret_cast<uint64_t*>(rdi + 8);
    }
    self->end += 0x10;
}
}   // namespace ns_std_vector_push_back_BasicSubString_char

// @f4 0x1426a0a60
namespace ns_std_vector_reserve_BasicSubString_char {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Element {
    char data[0x10];
};
struct Vector {
    Element* first;
    Element* last;
    Element* end;
};
void std_vector_Reallocate_BasicSubString_char(Vector* vector, size_t count);

// Reserves room for count 16-byte elements.
void std_vector_reserve_BasicSubString_char(Vector* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->first) < count) {
        if (count > 0xFFFFFFFFFFFFFFF) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_BasicSubString_char(vector, count);
    }
}
}   // namespace ns_std_vector_reserve_BasicSubString_char

// @f4 0x1426a2a00
namespace ns_std_Copy_impl_bnet_MediaImageFile_bnet_MediaImageFile {
struct Storage
{
	void* unk00;
	unsigned long long unk08;
	unsigned char unk10;
	unsigned long long unk18;
	unsigned long long unk20;
	unsigned long long unk28;
	unsigned long long unk30;
	unsigned long long unk38;
	unsigned long long unk40;
	unsigned long long unk48;
	unsigned long long unk50;
	unsigned long long unk58;
	unsigned long long unk60;
	unsigned long long unk68;
	unsigned long long unk70;
	unsigned long long unk78;
	unsigned long long unk80;
	unsigned long long unk88;
	unsigned long long unk90;
	unsigned long long unk98;
	unsigned long long unkA0;
	unsigned long long unkA8;
	unsigned long long unkB0;
	unsigned long long unkB8;
	unsigned long long unkC0;
	unsigned long long unkC8;
	unsigned long long unkD0;
	unsigned long long unkD8;
	unsigned long long unkE0;
	unsigned long long unkE8;
	unsigned long long unkF0;
	unsigned long long unkF8;
	unsigned long long unk100;
	unsigned long long unk108;
	unsigned long long unk110;
	unsigned long long unk118;
	unsigned long long unk120;
	unsigned long long unk128;
	unsigned long long unk130;
	unsigned long long unk138;
	unsigned int unk140;
	unsigned long long unk148;
	unsigned int unk150;
	unsigned long long unk158;
	unsigned long long unk160;
};

struct Element
{
	void* unk00;
	void* unk08;
	Storage storage;
};

void bnet_impl_detail_FixedString_Append_300_uint64(Element* destination, void* buffer, unsigned long long size);

Element* std_Copy_impl_bnet_MediaImageFile_bnet_MediaImageFile(Element* first, Element* last, Element* destination)
{
	for (; first != last; ++first, ++destination) {
		destination->storage.unk08 = 0;
		destination->storage.unk10 = 0;
		destination->unk08 = (&destination->unk00)[0];

		unsigned long long size = first->storage.unk08;
		void* buffer = first->storage.unk00 == first->unk00 ? &first->storage.unk10 : first->unk00;
		bnet_impl_detail_FixedString_Append_300_uint64(destination, buffer, size);
		destination->storage.unk140 = first->storage.unk140;
		destination->storage.unk148 = first->storage.unk148;
		destination->storage.unk150 = first->storage.unk150;
		destination->storage.unk158 = first->storage.unk158;
		destination->storage.unk160 = first->storage.unk160;
	}
	return destination;
}
}   // namespace ns_std_Copy_impl_bnet_MediaImageFile_bnet_MediaImageFile

// @f4 0x1426a2ad0
namespace ns_std_Destroy_range_std_Wrap_alloc_bnet_impl_StdAllocator_bnet_UgcComment {
typedef uint8_t SlotStorage4A0[0x4a0];
extern void bnet_UgcComment_dtor(SlotStorage4A0*);

// src: REASONED walks the slot range and calls the per-slot cleanup for each nonnull slot.
void DestroySlotRangeOfStride4A0(SlotStorage4A0* begin, SlotStorage4A0* end) {
    for (; begin != end; ++begin) {
        if (begin) {
            bnet_UgcComment_dtor(begin);
        }
    }
}
}   // namespace ns_std_Destroy_range_std_Wrap_alloc_bnet_impl_StdAllocator_bnet_UgcComment

// @f4 0x1426a2b10
namespace ns_std_Destroy_range_std_Wrap_alloc_bnet_impl_StdAllocator_bnet_UgcComment_Nonscalar_ptr_iterator_tag {
typedef uint8_t SlotStorage4A0[0x4a0];
extern void bnet_UgcComment_dtor(SlotStorage4A0*);

// src: REASONED walks the slot range and calls the per-slot cleanup for each nonnull slot.
void DestroySlotRangeOfStride4A0(SlotStorage4A0* begin, SlotStorage4A0* end) {
    for (; begin != end; ++begin) {
        if (begin) {
            bnet_UgcComment_dtor(begin);
        }
    }
}
}   // namespace ns_std_Destroy_range_std_Wrap_alloc_bnet_impl_StdAllocator_bnet_UgcComment_Nonscalar_ptr_iterator_tag

// @f4 0x1426a3100
namespace ns_std_Alloc_construct_Fn_MediaImage {
// std_Alloc_construct_Fn_MediaImage: allocator construct of a (FixedString, vector) pair by move
struct LocalFixedString
{
    LocalFixedString(LocalFixedString&& arOther);
    ~LocalFixedString();
    char data[0x68];
};

struct VectorVal
{
    VectorVal() : pAlloc(0), pFirst(0), pLast(0) {}
    ~VectorVal();
    void* pAlloc;
    void* pFirst;
    void* pLast;
};

struct Vector : VectorVal
{
    Vector(Vector&& arOther) : pEnd(0)
    {
        bnet_impl_FixedVector_operator_assign_MediaImageFile_3_1_2(arOther);
    }
    void bnet_impl_FixedVector_operator_assign_MediaImageFile_3_1_2(Vector& arOther); // _Assign_rv

    void* pEnd;
};

struct Pair
{
    Pair(Pair&& arOther) : first(std::move(arOther.first)), second(std::move(arOther.second)) {}
    LocalFixedString first;   // +0x00
    Vector second;       // +0x68
};

struct Allocator
{
    void std_Alloc_construct_Fn_MediaImage(void* apUnused, Pair* apWhere, Pair&& arValue);
};

void Allocator::std_Alloc_construct_Fn_MediaImage(void* apUnused, Pair* apWhere, Pair&& arValue)
{
    ::new (apWhere) Pair(std::move(arValue));
}
}   // namespace ns_std_Alloc_construct_Fn_MediaImage

// @f4 0x1426a3180
namespace ns_std_Alloc_construct_Fn_bnet_MediaImageFile_int {
// The element type; its constructor from another element is bnet_MediaImageFile_ctor_2.
struct Element;

Element* bnet_MediaImageFile_ctor_2(Element* a_this, Element& a_source);

struct Element
{
    void* m_unk00;

    Element(Element&& a_source) { bnet_MediaImageFile_ctor_2(this, a_source); }
};

// The element's allocator (stateless, without a construct member of its own).
struct ElementAllocator
{
};

// std::_Alloc_construct's default path for an allocator without construct: a placement new of the element at
// a_where from a_value (nothing when a_where is null). The tag and the allocator are not used.
void std_Alloc_construct_Fn_bnet_MediaImageFile_int(std::_Wrap_int, ElementAllocator&, Element* a_where, Element&& a_value)
{
    ::new (a_where) Element(std::forward<Element>(a_value));
}
}   // namespace ns_std_Alloc_construct_Fn_bnet_MediaImageFile_int

// @f4 0x1426a31b0
namespace ns_std_Alloc_construct_Fn_bnet_MediaImageFile_int_2 {
// The element type; its constructor from another element is bnet_MediaImageFile_ctor.
struct Element;

Element* bnet_MediaImageFile_ctor(Element* a_this, Element& a_source);

struct Element
{
    void* m_unk00;

    Element(Element&& a_source) { bnet_MediaImageFile_ctor(this, a_source); }
};

// The element's allocator (stateless, without a construct member of its own).
struct ElementAllocator
{
};

// std::_Alloc_construct's default path for an allocator without construct: a placement new of the element at
// a_where from a_value (nothing when a_where is null). The tag and the allocator are not used.
void std_Alloc_construct_Fn_bnet_MediaImageFile_int_2(std::_Wrap_int, ElementAllocator&, Element* a_where, Element&& a_value)
{
    ::new (a_where) Element(std::forward<Element>(a_value));
}
}   // namespace ns_std_Alloc_construct_Fn_bnet_MediaImageFile_int_2

// @f4 0x1426a31f0
namespace ns_std_Alloc_construct_Fn_MediaLink {
struct Base_bnet_impl_detail_FixedString_ctor_char_70
{
    Base_bnet_impl_detail_FixedString_ctor_char_70(const Base_bnet_impl_detail_FixedString_ctor_char_70& src);
    ~Base_bnet_impl_detail_FixedString_ctor_char_70();
    char data[0x68];
};

struct Member;
void bnet_impl_detail_FixedString_ctor_char_300(Member* self, const Member& src);

struct Member
{
    char data[0x80];
};

struct Elem : Base_bnet_impl_detail_FixedString_ctor_char_70
{
    Elem(const Elem& src) : Base_bnet_impl_detail_FixedString_ctor_char_70(src), a68(src.a68)
    {
        Member* d = &m70;
        const Member* s = &src.m70;
        bnet_impl_detail_FixedString_ctor_char_300(d, *s);
    }

    int a68;
    char pad6c[4];
    Member m70;
};

struct Allocator
{
    void std_Alloc_construct_Fn_MediaLink(void* unused, Elem* where, const Elem& src);
};

void Allocator::std_Alloc_construct_Fn_MediaLink(void* unused, Elem* where, const Elem& src)
{
    new (where) Elem(src);
}
}   // namespace ns_std_Alloc_construct_Fn_MediaLink

// @f4 0x1426a3250
// std_Alloc_construct_Fn_bnet_VCCS_Price_2: placement copy-constructs an object into storage the caller
// provides. The copy constructor is out of line at 0x14268f600.
struct _bnet_VCCS_Price_ctor
{
    int unk00;

    _bnet_VCCS_Price_ctor(const _bnet_VCCS_Price_ctor& src);
};

void std_Alloc_construct_Fn_bnet_VCCS_Price_2(void* unused, void* unused2, _bnet_VCCS_Price_ctor* dest, const _bnet_VCCS_Price_ctor* src)
{
    new (dest) _bnet_VCCS_Price_ctor(*src);
}

// @f4 0x1426a3290
namespace ns_std_Alloc_construct_Fn_UgcAuthor {
// A bnet fixed-buffer string; its move constructor is bnet_impl_detail_FixedString_ctor_char_40.
struct FixedString;

FixedString* bnet_impl_detail_FixedString_ctor_char_40(FixedString* a_this, FixedString& a_source);

struct FixedString {
    char* m_begin;
    char* m_end;
    char* m_capacityEnd;
    uint64_t m_size;
    char m_buffer;

    FixedString(FixedString&& a_source) { bnet_impl_detail_FixedString_ctor_char_40(this, a_source); }
};

// The string's allocator (stateless, without a construct member of its own).
struct StringAllocator
{
};

// std::_Alloc_construct's default path for an allocator without construct: a placement new of the string at
// a_where, moved from a_value (nothing when a_where is null). The tag and the allocator are not used.
void std_Alloc_construct_Fn_UgcAuthor(std::_Wrap_int, StringAllocator&, FixedString* a_where, FixedString&& a_value)
{
    ::new (a_where) FixedString(std::forward<FixedString>(a_value));
}
}   // namespace ns_std_Alloc_construct_Fn_UgcAuthor

// @f4 0x1426a32e0
namespace ns_std_Alloc_construct_Fn_UgcComment {
// The element type; its constructor from another element is bnet_UgcComment_ctor.
struct Element;

Element* bnet_UgcComment_ctor(Element* a_this, Element& a_source);

struct Element
{
    void* m_unk00;

    Element(Element&& a_source) { bnet_UgcComment_ctor(this, a_source); }
};

// The element's allocator (stateless, without a construct member of its own).
struct ElementAllocator
{
};

// std::_Alloc_construct's default path for an allocator without construct: a placement new of the element at
// a_where from a_value (nothing when a_where is null). The tag and the allocator are not used.
void std_Alloc_construct_Fn_UgcComment(std::_Wrap_int, ElementAllocator&, Element* a_where, Element&& a_value)
{
    ::new (a_where) Element(std::forward<Element>(a_value));
}
}   // namespace ns_std_Alloc_construct_Fn_UgcComment

// @f4 0x1426a3320
namespace ns_std_Alloc_construct_Fn_UgcContent {
// The element type; its constructor from another element is bnet_UgcContent_ctor_2.
struct Element;

Element* bnet_UgcContent_ctor_2(Element* a_this, Element& a_source);

struct Element
{
    void* m_unk00;

    Element(Element&& a_source) { bnet_UgcContent_ctor_2(this, a_source); }
};

// The element's allocator (stateless, without a construct member of its own).
struct ElementAllocator
{
};

// std::_Alloc_construct's default path for an allocator without construct: a placement new of the element at
// a_where from a_value (nothing when a_where is null). The tag and the allocator are not used.
void std_Alloc_construct_Fn_UgcContent(std::_Wrap_int, ElementAllocator&, Element* a_where, Element&& a_value)
{
    ::new (a_where) Element(std::forward<Element>(a_value));
}
}   // namespace ns_std_Alloc_construct_Fn_UgcContent

// @f4 0x1426a3360
namespace ns_std_Alloc_construct_Fn_UgcNotification {
// src: placeholder name std_Alloc_construct_Fn_UgcNotification (no PDB entry for this address)
// Construct one element in place (placement new, so the slot is null-tested).
void bnet_UgcNotification_ctor(void *dst, void *src);

struct Element {
	Element(Element &other) { bnet_UgcNotification_ctor(this, &other); }
};

void std_Alloc_construct_Fn_UgcNotification(void *allocator, void *unused, Element *ptr, Element *value)
{
	::new (ptr) Element(*value);
}
}   // namespace ns_std_Alloc_construct_Fn_UgcNotification

// @f4 0x1426a33a0
namespace ns_std_Alloc_construct_Fn_UgcReleaseNote {
// src: placeholder name std_Alloc_construct_Fn_UgcReleaseNote (no PDB entry for this address)
// Construct one element in place (placement new, so the slot is null-tested).
void bnet_UgcReleaseNote_ctor(void *dst, void *src);

struct Element {
	Element(Element &other) { bnet_UgcReleaseNote_ctor(this, &other); }
};

void std_Alloc_construct_Fn_UgcReleaseNote(void *allocator, void *unused, Element *ptr, Element *value)
{
	::new (ptr) Element(*value);
}
}   // namespace ns_std_Alloc_construct_Fn_UgcReleaseNote

// @f4 0x1426a33d0
namespace ns_std_vector_Insert_FixedString_10 {
// src: reasoned - VC11 std::vector<bnet::_impl::element (48 bytes)>::_Insert(where, first, last, forward_iterator_tag)
struct FixedString64 { char data[48]; };  // src: reasoned (element stride 48)
struct FixedStringAlloc { };              // src: reasoned (stateless StdAllocator)
struct NonscalarPtrTag { };               // src: reasoned
inline NonscalarPtrTag PtrCat(FixedString64*&, FixedString64*&) { NonscalarPtrTag cat; return cat; }  // src: reasoned (VC11 _Ptr_cat)
inline FixedString64* ValType(FixedString64*) { return 0; }  // src: reasoned (VC11 _Val_type)
struct FixedStringIter { FixedString64* ptr; };  // src: reasoned (vector iterator)
struct FixedStringVector { FixedString64* first; FixedString64* last; FixedString64* end; };
extern void* (*bnet_impl_Memory_s_allocator)(size_t);
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

size_t std_vector_Grow_to_FixedString_10(FixedStringVector* self, size_t count);
FixedString64* std_Uninit_move_FixedString_10(FixedString64* first, FixedString64* last, FixedString64* dest, FixedStringAlloc& al, FixedString64* valType, NonscalarPtrTag tag);
FixedString64* std_Uninit_copy_FixedString_10(FixedStringIter first, FixedStringIter last, FixedString64* dest, FixedStringAlloc& al, NonscalarPtrTag tag);
void std_rotate_bnet_impl_FixedString_10_1_1_bnet_impl_StdAllocator_char(FixedString64* first, FixedString64* mid, FixedString64* last);
void std_vector_Destroy_FixedString_10(FixedStringVector* self, FixedString64* first, FixedString64* last);
namespace std { __declspec(noreturn) __declspec(dllimport) void __cdecl _Xlength_error(const char*); }

void std_vector_Insert_FixedString_10(FixedStringVector* self, FixedStringIter where, FixedStringIter first, FixedStringIter last)
{
  size_t count = last.ptr - first.ptr;
  if (count == 0)
    ;
  else if ((size_t)(self->end - self->last) < count)
  {
    if (0x555555555555555ull - (size_t)(self->last - self->first) < count)
      std::_Xlength_error("vector<T> too long");
    size_t capacity = std_vector_Grow_to_FixedString_10(self, (size_t)(self->last - self->first) + count);
    FixedString64* newvec = (FixedString64*)bnet_impl_Memory_s_allocator(capacity * sizeof(FixedString64));
    FixedString64* ptr = newvec;
    try
    {
      FixedStringAlloc al;
      ptr = std_Uninit_move_FixedString_10(self->first, where.ptr, newvec, al, ValType(self->first), PtrCat(self->first, newvec));
      ptr = std_Uninit_copy_FixedString_10(first, last, ptr, al, PtrCat(first.ptr, ptr));
      std_Uninit_move_FixedString_10(where.ptr, self->last, ptr, al, ValType(where.ptr), PtrCat(where.ptr, ptr));
    }
    catch (...)
    {
      std_vector_Destroy_FixedString_10(self, newvec, ptr);
      bnet_impl_detail_ToValue_ctor_helper(newvec);
      throw;
    }
    count += self->last - self->first;
    if (self->first != 0)
    {
      std_vector_Destroy_FixedString_10(self, self->first, self->last);
      bnet_impl_detail_ToValue_ctor_helper(self->first);
    }
    self->end = newvec + capacity;
    self->last = newvec + count;
    self->first = newvec;
  }
  else
  {
    FixedStringAlloc al;
    std_Uninit_copy_FixedString_10(first, last, self->last, al, PtrCat(first.ptr, self->last));
    std_rotate_bnet_impl_FixedString_10_1_1_bnet_impl_StdAllocator_char(where.ptr, self->last, self->last + count);
    self->last += count;
  }
}
}   // namespace ns_std_vector_Insert_FixedString_10

// @f4 0x1426a35f0
namespace ns_std_vector_Insert_FixedString_64 {
// src: reasoned - VC11 std::vector<bnet::_impl::FixedString<64,1,1,StdAllocator<char>>>::_Insert(where, first, last, forward_iterator_tag)
struct FixedString64 { char data[96]; };  // src: reasoned (element stride 96)
struct FixedStringAlloc { };              // src: reasoned (stateless StdAllocator)
struct NonscalarPtrTag { };               // src: reasoned
inline NonscalarPtrTag PtrCat(FixedString64*&, FixedString64*&) { NonscalarPtrTag cat; return cat; }  // src: reasoned (VC11 _Ptr_cat)
inline FixedString64* ValType(FixedString64*) { return 0; }  // src: reasoned (VC11 _Val_type)
struct FixedStringIter { FixedString64* ptr; };  // src: reasoned (vector iterator)
struct FixedStringVector { FixedString64* first; FixedString64* last; FixedString64* end; };
extern void* (*bnet_impl_Memory_s_allocator)(size_t);
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

size_t std_vector_Grow_to_FixedString_64(FixedStringVector* self, size_t count);
FixedString64* std_Uninit_move_FixedString_64(FixedString64* first, FixedString64* last, FixedString64* dest, FixedStringAlloc& al, FixedString64* valType, NonscalarPtrTag tag);
FixedString64* std_Uninit_copy_FixedString_64(FixedStringIter first, FixedStringIter last, FixedString64* dest, FixedStringAlloc& al, NonscalarPtrTag tag);
void std_rotate_bnet_impl_FixedString_64_1_1_bnet_impl_StdAllocator_char(FixedString64* first, FixedString64* mid, FixedString64* last);
void std_vector_Destroy_FixedString_64(FixedStringVector* self, FixedString64* first, FixedString64* last);
namespace std { __declspec(noreturn) __declspec(dllimport) void __cdecl _Xlength_error(const char*); }

void std_vector_Insert_FixedString_64(FixedStringVector* self, FixedStringIter where, FixedStringIter first, FixedStringIter last)
{
  size_t count = last.ptr - first.ptr;
  if (count == 0)
    ;
  else if ((size_t)(self->end - self->last) < count)
  {
    if (0x2aaaaaaaaaaaaaaull - (size_t)(self->last - self->first) < count)
      std::_Xlength_error("vector<T> too long");
    size_t capacity = std_vector_Grow_to_FixedString_64(self, (size_t)(self->last - self->first) + count);
    FixedString64* newvec = (FixedString64*)bnet_impl_Memory_s_allocator(capacity * sizeof(FixedString64));
    FixedString64* ptr = newvec;
    try
    {
      FixedStringAlloc al;
      ptr = std_Uninit_move_FixedString_64(self->first, where.ptr, newvec, al, ValType(self->first), PtrCat(self->first, newvec));
      ptr = std_Uninit_copy_FixedString_64(first, last, ptr, al, PtrCat(first.ptr, ptr));
      std_Uninit_move_FixedString_64(where.ptr, self->last, ptr, al, ValType(where.ptr), PtrCat(where.ptr, ptr));
    }
    catch (...)
    {
      std_vector_Destroy_FixedString_64(self, newvec, ptr);
      bnet_impl_detail_ToValue_ctor_helper(newvec);
      throw;
    }
    count += self->last - self->first;
    if (self->first != 0)
    {
      std_vector_Destroy_FixedString_64(self, self->first, self->last);
      bnet_impl_detail_ToValue_ctor_helper(self->first);
    }
    self->end = newvec + capacity;
    self->last = newvec + count;
    self->first = newvec;
  }
  else
  {
    FixedStringAlloc al;
    std_Uninit_copy_FixedString_64(first, last, self->last, al, PtrCat(first.ptr, self->last));
    std_rotate_bnet_impl_FixedString_64_1_1_bnet_impl_StdAllocator_char(where.ptr, self->last, self->last + count);
    self->last += count;
  }
}
}   // namespace ns_std_vector_Insert_FixedString_64

// @f4 0x1426a3810
namespace ns_std_vector_Insert_FixedString_128 {
// src: reasoned - VC11 std::vector<bnet::_impl::FixedString<128,1,1,StdAllocator<char>>>::_Insert(where, first, last, forward_iterator_tag)
struct FixedString64 { char data[160]; };  // src: reasoned (element stride 160)
struct FixedStringAlloc { };              // src: reasoned (stateless StdAllocator)
struct NonscalarPtrTag { };               // src: reasoned
inline NonscalarPtrTag PtrCat(FixedString64*&, FixedString64*&) { NonscalarPtrTag cat; return cat; }  // src: reasoned (VC11 _Ptr_cat)
inline FixedString64* ValType(FixedString64*) { return 0; }  // src: reasoned (VC11 _Val_type)
struct FixedStringIter { FixedString64* ptr; };  // src: reasoned (vector iterator)
struct FixedStringVector { FixedString64* first; FixedString64* last; FixedString64* end; };
extern void* (*bnet_impl_Memory_s_allocator)(size_t);
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

size_t std_vector_Grow_to_FixedString_128(FixedStringVector* self, size_t count);
FixedString64* std_Uninit_move_FixedString_128(FixedString64* first, FixedString64* last, FixedString64* dest, FixedStringAlloc& al, FixedString64* valType, NonscalarPtrTag tag);
FixedString64* std_Uninit_copy_FixedString_128(FixedStringIter first, FixedStringIter last, FixedString64* dest, FixedStringAlloc& al, NonscalarPtrTag tag);
void std_rotate_bnet_impl_FixedString_128_1_1_bnet_impl_StdAllocator_char(FixedString64* first, FixedString64* mid, FixedString64* last);
void std_vector_Destroy_FixedString_128(FixedStringVector* self, FixedString64* first, FixedString64* last);
namespace std { __declspec(noreturn) __declspec(dllimport) void __cdecl _Xlength_error(const char*); }

void std_vector_Insert_FixedString_128(FixedStringVector* self, FixedStringIter where, FixedStringIter first, FixedStringIter last)
{
  size_t count = last.ptr - first.ptr;
  if (count == 0)
    ;
  else if ((size_t)(self->end - self->last) < count)
  {
    if (0x199999999999999ull - (size_t)(self->last - self->first) < count)
      std::_Xlength_error("vector<T> too long");
    size_t capacity = std_vector_Grow_to_FixedString_128(self, (size_t)(self->last - self->first) + count);
    FixedString64* newvec = (FixedString64*)bnet_impl_Memory_s_allocator(capacity * sizeof(FixedString64));
    FixedString64* ptr = newvec;
    try
    {
      FixedStringAlloc al;
      ptr = std_Uninit_move_FixedString_128(self->first, where.ptr, newvec, al, ValType(self->first), PtrCat(self->first, newvec));
      ptr = std_Uninit_copy_FixedString_128(first, last, ptr, al, PtrCat(first.ptr, ptr));
      std_Uninit_move_FixedString_128(where.ptr, self->last, ptr, al, ValType(where.ptr), PtrCat(where.ptr, ptr));
    }
    catch (...)
    {
      std_vector_Destroy_FixedString_128(self, newvec, ptr);
      bnet_impl_detail_ToValue_ctor_helper(newvec);
      throw;
    }
    count += self->last - self->first;
    if (self->first != 0)
    {
      std_vector_Destroy_FixedString_128(self, self->first, self->last);
      bnet_impl_detail_ToValue_ctor_helper(self->first);
    }
    self->end = newvec + capacity;
    self->last = newvec + count;
    self->first = newvec;
  }
  else
  {
    FixedStringAlloc al;
    std_Uninit_copy_FixedString_128(first, last, self->last, al, PtrCat(first.ptr, self->last));
    std_rotate_bnet_impl_FixedString_128_1_1_bnet_impl_StdAllocator_char(where.ptr, self->last, self->last + count);
    self->last += count;
  }
}
}   // namespace ns_std_vector_Insert_FixedString_128

// @f4 0x1426a3a30
namespace ns_std_vector_Insert_MediaImage {
// src: reasoned - VC11 std::vector<bnet::_impl::element (1264 bytes)>::_Insert(where, first, last, forward_iterator_tag)
struct FixedString64 { char data[1264]; };  // src: reasoned (element stride 1264)
struct FixedStringAlloc { };              // src: reasoned (stateless StdAllocator)
struct NonscalarPtrTag { };               // src: reasoned
inline NonscalarPtrTag PtrCat(FixedString64*&, FixedString64*&) { NonscalarPtrTag cat; return cat; }  // src: reasoned (VC11 _Ptr_cat)
inline FixedString64* ValType(FixedString64*) { return 0; }  // src: reasoned (VC11 _Val_type)
struct FixedStringIter { FixedString64* ptr; };  // src: reasoned (vector iterator)
struct FixedStringVector { FixedString64* first; FixedString64* last; FixedString64* end; };
extern void* (*bnet_impl_Memory_s_allocator)(size_t);
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

size_t std_vector_Grow_to_MediaImage(FixedStringVector* self, size_t count);
FixedString64* std_Uninit_move_MediaImage(FixedString64* first, FixedString64* last, FixedString64* dest, FixedStringAlloc& al, FixedString64* valType, NonscalarPtrTag tag);
FixedString64* std_Uninit_copy_MediaImage(FixedStringIter first, FixedStringIter last, FixedString64* dest, FixedStringAlloc& al, NonscalarPtrTag tag);
void std_rotate_bnet_MediaImage(FixedString64* first, FixedString64* mid, FixedString64* last);
void std_Destroy_range_std_Wrap_alloc_bnet_impl_StdAllocator_bnet_MediaImage(FixedString64* first, FixedString64* last, FixedStringAlloc& al, NonscalarPtrTag tag);
namespace std { __declspec(noreturn) __declspec(dllimport) void __cdecl _Xlength_error(const char*); }

void std_vector_Insert_MediaImage(FixedStringVector* self, FixedStringIter where, FixedStringIter first, FixedStringIter last)
{
  size_t count = last.ptr - first.ptr;
  if (count == 0)
    ;
  else if ((size_t)(self->end - self->last) < count)
  {
    if (0x33d91d2a2067b2ull - (size_t)(self->last - self->first) < count)
      std::_Xlength_error("vector<T> too long");
    size_t capacity = std_vector_Grow_to_MediaImage(self, (size_t)(self->last - self->first) + count);
    FixedString64* newvec = (FixedString64*)bnet_impl_Memory_s_allocator(capacity * sizeof(FixedString64));
    FixedString64* ptr = newvec;
    FixedStringAlloc al;
    try
    {
      ptr = std_Uninit_move_MediaImage(self->first, where.ptr, newvec, al, ValType(self->first), PtrCat(self->first, newvec));
      ptr = std_Uninit_copy_MediaImage(first, last, ptr, al, PtrCat(first.ptr, ptr));
      std_Uninit_move_MediaImage(where.ptr, self->last, ptr, al, ValType(where.ptr), PtrCat(where.ptr, ptr));
    }
    catch (...)
    {
      std_Destroy_range_std_Wrap_alloc_bnet_impl_StdAllocator_bnet_MediaImage(newvec, ptr, al, PtrCat(newvec, ptr));
      bnet_impl_detail_ToValue_ctor_helper(newvec);
      throw;
    }
    count += self->last - self->first;
    if (self->first != 0)
    {
      std_Destroy_range_std_Wrap_alloc_bnet_impl_StdAllocator_bnet_MediaImage(self->first, self->last, al, PtrCat(self->first, self->last));
      bnet_impl_detail_ToValue_ctor_helper(self->first);
    }
    self->end = newvec + capacity;
    self->last = newvec + count;
    self->first = newvec;
  }
  else
  {
    FixedStringAlloc al;
    std_Uninit_copy_MediaImage(first, last, self->last, al, PtrCat(first.ptr, self->last));
    std_rotate_bnet_MediaImage(where.ptr, self->last, self->last + count);
    self->last += count;
  }
}
}   // namespace ns_std_vector_Insert_MediaImage

// @f4 0x1426a3c50
namespace ns_std_vector_Insert_MediaImageFile {
// src: reasoned - VC11 std::vector<bnet::_impl::element (376 bytes)>::_Insert(where, first, last, forward_iterator_tag)
struct FixedString64 { char data[376]; };  // src: reasoned (element stride 376)
struct FixedStringAlloc { };              // src: reasoned (stateless StdAllocator)
struct NonscalarPtrTag { };               // src: reasoned
inline NonscalarPtrTag PtrCat(FixedString64*&, FixedString64*&) { NonscalarPtrTag cat; return cat; }  // src: reasoned (VC11 _Ptr_cat)
inline FixedString64* ValType(FixedString64*) { return 0; }  // src: reasoned (VC11 _Val_type)
struct FixedStringIter { FixedString64* ptr; };  // src: reasoned (vector iterator)
struct FixedStringVector { FixedString64* first; FixedString64* last; FixedString64* end; };
extern void* (*bnet_impl_Memory_s_allocator)(size_t);
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

size_t std_vector_Grow_to_MediaImageFile(FixedStringVector* self, size_t count);
FixedString64* std_Uninit_move_MediaImageFile(FixedString64* first, FixedString64* last, FixedString64* dest, FixedStringAlloc& al, FixedString64* valType, NonscalarPtrTag tag);
FixedString64* std_Uninit_copy_move_iterator_MediaImageFile(FixedStringIter first, FixedStringIter last, FixedString64* dest, FixedStringAlloc& al, NonscalarPtrTag tag);
void std_rotate_bnet_MediaImageFile(FixedString64* first, FixedString64* mid, FixedString64* last);
void std_vector_Destroy_MediaImageFile(FixedStringVector* self, FixedString64* first, FixedString64* last);
namespace std { __declspec(noreturn) __declspec(dllimport) void __cdecl _Xlength_error(const char*); }

void std_vector_Insert_MediaImageFile(FixedStringVector* self, FixedStringIter where, FixedStringIter first, FixedStringIter last)
{
  size_t count = last.ptr - first.ptr;
  if (count == 0)
    ;
  else if ((size_t)(self->end - self->last) < count)
  {
    if (0xae4c415c9882b9ull - (size_t)(self->last - self->first) < count)
      std::_Xlength_error("vector<T> too long");
    size_t capacity = std_vector_Grow_to_MediaImageFile(self, (size_t)(self->last - self->first) + count);
    FixedString64* newvec = (FixedString64*)bnet_impl_Memory_s_allocator(capacity * sizeof(FixedString64));
    FixedString64* ptr = newvec;
    try
    {
      FixedStringAlloc al;
      ptr = std_Uninit_move_MediaImageFile(self->first, where.ptr, newvec, al, ValType(self->first), PtrCat(self->first, newvec));
      ptr = std_Uninit_copy_move_iterator_MediaImageFile(first, last, ptr, al, PtrCat(first.ptr, ptr));
      std_Uninit_move_MediaImageFile(where.ptr, self->last, ptr, al, ValType(where.ptr), PtrCat(where.ptr, ptr));
    }
    catch (...)
    {
      std_vector_Destroy_MediaImageFile(self, newvec, ptr);
      bnet_impl_detail_ToValue_ctor_helper(newvec);
      throw;
    }
    count += self->last - self->first;
    if (self->first != 0)
    {
      std_vector_Destroy_MediaImageFile(self, self->first, self->last);
      bnet_impl_detail_ToValue_ctor_helper(self->first);
    }
    self->end = newvec + capacity;
    self->last = newvec + count;
    self->first = newvec;
  }
  else
  {
    FixedStringAlloc al;
    std_Uninit_copy_move_iterator_MediaImageFile(first, last, self->last, al, PtrCat(first.ptr, self->last));
    std_rotate_bnet_MediaImageFile(where.ptr, self->last, self->last + count);
    self->last += count;
  }
}
}   // namespace ns_std_vector_Insert_MediaImageFile

// @f4 0x1426a3e70
namespace ns_std_vector_Insert_MediaLink {
// src: reasoned - VC11 std::vector<bnet::_impl::element (448 bytes)>::_Insert(where, first, last, forward_iterator_tag)
struct FixedString64 { char data[448]; };  // src: reasoned (element stride 448)
struct FixedStringAlloc { };              // src: reasoned (stateless StdAllocator)
struct NonscalarPtrTag { };               // src: reasoned
inline NonscalarPtrTag PtrCat(FixedString64*&, FixedString64*&) { NonscalarPtrTag cat; return cat; }  // src: reasoned (VC11 _Ptr_cat)
inline FixedString64* ValType(FixedString64*) { return 0; }  // src: reasoned (VC11 _Val_type)
struct FixedStringIter { FixedString64* ptr; };  // src: reasoned (vector iterator)
struct FixedStringVector { FixedString64* first; FixedString64* last; FixedString64* end; };
extern void* (*bnet_impl_Memory_s_allocator)(size_t);
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

size_t std_vector_bnet_MediaLink_bnet_impl_StdAllocator_bnet_MediaLink_Grow_to(FixedStringVector* self, size_t count);
FixedString64* std_Uninit_move_MediaLink(FixedString64* first, FixedString64* last, FixedString64* dest, FixedStringAlloc& al, FixedString64* valType, NonscalarPtrTag tag);
FixedString64* std_Uninit_copy_MediaLink(FixedStringIter first, FixedStringIter last, FixedString64* dest, FixedStringAlloc& al, NonscalarPtrTag tag);
void std_rotate_bnet_MediaLink(FixedString64* first, FixedString64* mid, FixedString64* last);
void std_vector_bnet_MediaLink_bnet_impl_StdAllocator_bnet_MediaLink_Destroy(FixedStringVector* self, FixedString64* first, FixedString64* last);
namespace std { __declspec(noreturn) __declspec(dllimport) void __cdecl _Xlength_error(const char*); }

void std_vector_Insert_MediaLink(FixedStringVector* self, FixedStringIter where, FixedStringIter first, FixedStringIter last)
{
  size_t count = last.ptr - first.ptr;
  if (count == 0)
    ;
  else if ((size_t)(self->end - self->last) < count)
  {
    if (0x92492492492492ull - (size_t)(self->last - self->first) < count)
      std::_Xlength_error("vector<T> too long");
    size_t capacity = std_vector_bnet_MediaLink_bnet_impl_StdAllocator_bnet_MediaLink_Grow_to(self, (size_t)(self->last - self->first) + count);
    FixedString64* newvec = (FixedString64*)bnet_impl_Memory_s_allocator(capacity * sizeof(FixedString64));
    FixedString64* ptr = newvec;
    try
    {
      FixedStringAlloc al;
      ptr = std_Uninit_move_MediaLink(self->first, where.ptr, newvec, al, ValType(self->first), PtrCat(self->first, newvec));
      ptr = std_Uninit_copy_MediaLink(first, last, ptr, al, PtrCat(first.ptr, ptr));
      std_Uninit_move_MediaLink(where.ptr, self->last, ptr, al, ValType(where.ptr), PtrCat(where.ptr, ptr));
    }
    catch (...)
    {
      std_vector_bnet_MediaLink_bnet_impl_StdAllocator_bnet_MediaLink_Destroy(self, newvec, ptr);
      bnet_impl_detail_ToValue_ctor_helper(newvec);
      throw;
    }
    count += self->last - self->first;
    if (self->first != 0)
    {
      std_vector_bnet_MediaLink_bnet_impl_StdAllocator_bnet_MediaLink_Destroy(self, self->first, self->last);
      bnet_impl_detail_ToValue_ctor_helper(self->first);
    }
    self->end = newvec + capacity;
    self->last = newvec + count;
    self->first = newvec;
  }
  else
  {
    FixedStringAlloc al;
    std_Uninit_copy_MediaLink(first, last, self->last, al, PtrCat(first.ptr, self->last));
    std_rotate_bnet_MediaLink(where.ptr, self->last, self->last + count);
    self->last += count;
  }
}
}   // namespace ns_std_vector_Insert_MediaLink

// @f4 0x1426a4090
namespace ns_std_vector_Insert_VCCS {
// src: reasoned - VC11 std::vector<bnet::_impl::element (1808 bytes)>::_Insert(where, first, last, forward_iterator_tag)
struct FixedString64 { char data[1808]; };  // src: reasoned (element stride 1808)
struct FixedStringAlloc { };              // src: reasoned (stateless StdAllocator)
struct NonscalarPtrTag { };               // src: reasoned
inline NonscalarPtrTag PtrCat(FixedString64*&, FixedString64*&) { NonscalarPtrTag cat; return cat; }  // src: reasoned (VC11 _Ptr_cat)
inline FixedString64* ValType(FixedString64*) { return 0; }  // src: reasoned (VC11 _Val_type)
struct FixedStringIter { FixedString64* ptr; };  // src: reasoned (vector iterator)
struct FixedStringVector { FixedString64* first; FixedString64* last; FixedString64* end; };
extern void* (*bnet_impl_Memory_s_allocator)(size_t);
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

size_t std_vector_Grow_to_Price(FixedStringVector* self, size_t count);
FixedString64* std_Uninit_move_Price(FixedString64* first, FixedString64* last, FixedString64* dest, FixedStringAlloc& al, FixedString64* valType, NonscalarPtrTag tag);
FixedString64* std_Uninit_copy_move_iterator_VCCS_Price(FixedStringIter first, FixedStringIter last, FixedString64* dest, FixedStringAlloc& al, NonscalarPtrTag tag);
void std_rotate_bnet_VCCS_Price(FixedString64* first, FixedString64* mid, FixedString64* last);
void std_Destroy_range_std_Wrap_alloc_bnet_impl_StdAllocator_bnet_VCCS_Price(FixedString64* first, FixedString64* last, FixedStringAlloc& al, NonscalarPtrTag tag);
namespace std { __declspec(noreturn) __declspec(dllimport) void __cdecl _Xlength_error(const char*); }

void std_vector_Insert_VCCS(FixedStringVector* self, FixedStringIter where, FixedStringIter first, FixedStringIter last)
{
  size_t count = last.ptr - first.ptr;
  if (count == 0)
    ;
  else if ((size_t)(self->end - self->last) < count)
  {
    if (0x243f6f0243f6f0ull - (size_t)(self->last - self->first) < count)
      std::_Xlength_error("vector<T> too long");
    size_t capacity = std_vector_Grow_to_Price(self, (size_t)(self->last - self->first) + count);
    FixedString64* newvec = (FixedString64*)bnet_impl_Memory_s_allocator(capacity * sizeof(FixedString64));
    FixedString64* ptr = newvec;
    FixedStringAlloc al;
    try
    {
      ptr = std_Uninit_move_Price(self->first, where.ptr, newvec, al, ValType(self->first), PtrCat(self->first, newvec));
      ptr = std_Uninit_copy_move_iterator_VCCS_Price(first, last, ptr, al, PtrCat(first.ptr, ptr));
      std_Uninit_move_Price(where.ptr, self->last, ptr, al, ValType(where.ptr), PtrCat(where.ptr, ptr));
    }
    catch (...)
    {
      std_Destroy_range_std_Wrap_alloc_bnet_impl_StdAllocator_bnet_VCCS_Price(newvec, ptr, al, PtrCat(newvec, ptr));
      bnet_impl_detail_ToValue_ctor_helper(newvec);
      throw;
    }
    count += self->last - self->first;
    if (self->first != 0)
    {
      std_Destroy_range_std_Wrap_alloc_bnet_impl_StdAllocator_bnet_VCCS_Price(self->first, self->last, al, PtrCat(self->first, self->last));
      bnet_impl_detail_ToValue_ctor_helper(self->first);
    }
    self->end = newvec + capacity;
    self->last = newvec + count;
    self->first = newvec;
  }
  else
  {
    FixedStringAlloc al;
    std_Uninit_copy_move_iterator_VCCS_Price(first, last, self->last, al, PtrCat(first.ptr, self->last));
    std_rotate_bnet_VCCS_Price(where.ptr, self->last, self->last + count);
    self->last += count;
  }
}
}   // namespace ns_std_vector_Insert_VCCS

// @f4 0x1426a42b0
namespace ns_std_vector_Insert_UgcReleaseNote {
// src: reasoned - VC11 std::vector<bnet::_impl::element (816 bytes)>::_Insert(where, first, last, forward_iterator_tag)
struct FixedString64 { char data[816]; };  // src: reasoned (element stride 816)
struct FixedStringAlloc { };              // src: reasoned (stateless StdAllocator)
struct NonscalarPtrTag { };               // src: reasoned
inline NonscalarPtrTag PtrCat(FixedString64*&, FixedString64*&) { NonscalarPtrTag cat; return cat; }  // src: reasoned (VC11 _Ptr_cat)
inline FixedString64* ValType(FixedString64*) { return 0; }  // src: reasoned (VC11 _Val_type)
struct FixedStringIter { FixedString64* ptr; };  // src: reasoned (vector iterator)
struct FixedStringVector { FixedString64* first; FixedString64* last; FixedString64* end; };
extern void* (*bnet_impl_Memory_s_allocator)(size_t);
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

size_t std_vector_Grow_to_UgcReleaseNote(FixedStringVector* self, size_t count);
FixedString64* std_Uninit_move_UgcReleaseNote(FixedString64* first, FixedString64* last, FixedString64* dest, FixedStringAlloc& al, FixedString64* valType, NonscalarPtrTag tag);
FixedString64* std_Uninit_copy_UgcReleaseNote(FixedStringIter first, FixedStringIter last, FixedString64* dest, FixedStringAlloc& al, NonscalarPtrTag tag);
void std_rotate_bnet_UgcReleaseNote(FixedString64* first, FixedString64* mid, FixedString64* last);
void std_vector_Destroy_UgcReleaseNote(FixedStringVector* self, FixedString64* first, FixedString64* last);
namespace std { __declspec(noreturn) __declspec(dllimport) void __cdecl _Xlength_error(const char*); }

void std_vector_Insert_UgcReleaseNote(FixedStringVector* self, FixedStringIter where, FixedStringIter first, FixedStringIter last)
{
  size_t count = last.ptr - first.ptr;
  if (count == 0)
    ;
  else if ((size_t)(self->end - self->last) < count)
  {
    if (0x50505050505050ull - (size_t)(self->last - self->first) < count)
      std::_Xlength_error("vector<T> too long");
    size_t capacity = std_vector_Grow_to_UgcReleaseNote(self, (size_t)(self->last - self->first) + count);
    FixedString64* newvec = (FixedString64*)bnet_impl_Memory_s_allocator(capacity * sizeof(FixedString64));
    FixedString64* ptr = newvec;
    try
    {
      FixedStringAlloc al;
      ptr = std_Uninit_move_UgcReleaseNote(self->first, where.ptr, newvec, al, ValType(self->first), PtrCat(self->first, newvec));
      ptr = std_Uninit_copy_UgcReleaseNote(first, last, ptr, al, PtrCat(first.ptr, ptr));
      std_Uninit_move_UgcReleaseNote(where.ptr, self->last, ptr, al, ValType(where.ptr), PtrCat(where.ptr, ptr));
    }
    catch (...)
    {
      std_vector_Destroy_UgcReleaseNote(self, newvec, ptr);
      bnet_impl_detail_ToValue_ctor_helper(newvec);
      throw;
    }
    count += self->last - self->first;
    if (self->first != 0)
    {
      std_vector_Destroy_UgcReleaseNote(self, self->first, self->last);
      bnet_impl_detail_ToValue_ctor_helper(self->first);
    }
    self->end = newvec + capacity;
    self->last = newvec + count;
    self->first = newvec;
  }
  else
  {
    FixedStringAlloc al;
    std_Uninit_copy_UgcReleaseNote(first, last, self->last, al, PtrCat(first.ptr, self->last));
    std_rotate_bnet_UgcReleaseNote(where.ptr, self->last, self->last + count);
    self->last += count;
  }
}
}   // namespace ns_std_vector_Insert_UgcReleaseNote

// @f4 0x1426a44e0
namespace ns_std_vector_Insert_Platform_move_iterator {
// src: reasoned - VC11 std::vector<bnet::Platform, bnet::_impl::StdAllocator<bnet::Platform>>::_Insert(where, first, last, forward_iterator_tag)
enum Platform { };                        // src: reasoned (bnet::Platform, 4-byte enum)
struct PlatformAlloc { };                 // src: reasoned (stateless StdAllocator)
struct ScalarPtrTag { };                  // src: reasoned
inline ScalarPtrTag PtrCat(Platform*&, Platform*&) { ScalarPtrTag cat; return cat; }  // src: reasoned (VC11 _Ptr_cat)
struct PlatformIter { Platform* ptr; };   // src: reasoned (vector iterator)
struct PlatformVector { Platform* first; Platform* last; Platform* end; };
extern void* (*bnet_impl_Memory_s_allocator)(size_t);
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
Platform* std_Uninit_move_Platform(Platform* first, Platform* last, Platform* dest, PlatformAlloc& al, Platform* valType, ScalarPtrTag tag);
Platform* std_Uninit_copy_move_iterator_Platform(PlatformIter first, PlatformIter last, Platform* dest, PlatformAlloc& al, ScalarPtrTag tag);
void std_Rotate_bnet_Platform_int64_bnet_Platform(Platform* first, Platform* mid, Platform* last, long long* dist, Platform* valType);
inline void Rotate(Platform* first, Platform* mid, Platform* last) { if (first != mid && mid != last) std_Rotate_bnet_Platform_int64_bnet_Platform(first, mid, last, 0, 0); }  // src: reasoned (inlined std::rotate)
namespace std { __declspec(noreturn) __declspec(dllimport) void __cdecl _Xlength_error(const char*); }

void std_vector_Insert_Platform_move_iterator(PlatformVector* self, PlatformIter where, PlatformIter first, PlatformIter last)
{
  size_t count = last.ptr - first.ptr;
  if (count == 0)
    ;
  else if ((size_t)(self->end - self->last) < count)
  {
    if (0x3fffffffffffffffull - (size_t)(self->last - self->first) < count)
      std::_Xlength_error("vector<T> too long");
    size_t need = (size_t)(self->last - self->first) + count;
    size_t capacity = self->end - self->first;
    capacity = 0x3fffffffffffffffull - capacity / 2 < capacity ? 0 : capacity + capacity / 2;
    if (capacity < need)
      capacity = need;
    Platform* newvec = (Platform*)bnet_impl_Memory_s_allocator(capacity * sizeof(Platform));
    Platform* ptr = newvec;
    try
    {
      PlatformAlloc al;
      ptr = std_Uninit_move_Platform(self->first, where.ptr, newvec, al, 0, ScalarPtrTag());
      ptr = std_Uninit_copy_move_iterator_Platform(first, last, ptr, al, PtrCat(first.ptr, ptr));
      std_Uninit_move_Platform(where.ptr, self->last, ptr, al, 0, ScalarPtrTag());
    }
    catch (...)
    {
      bnet_impl_detail_ToValue_ctor_helper(newvec);
      throw;
    }
    count += self->last - self->first;
    if (self->first != 0)
      bnet_impl_detail_ToValue_ctor_helper(self->first);
    self->end = newvec + capacity;
    self->last = newvec + count;
    self->first = newvec;
  }
  else
  {
    PlatformAlloc al;
    std_Uninit_copy_move_iterator_Platform(first, last, self->last, al, PtrCat(first.ptr, self->last));
    Rotate(where.ptr, self->last, self->last + count);
    self->last += count;
  }
}
}   // namespace ns_std_vector_Insert_Platform_move_iterator

// @f4 0x1426a4840
namespace ns_std_Move_FixedString_10 {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

template<class Char> struct DynamicCharacters {
    Char* first;
    Char* last;
    Char* limit;

    void Release() {
        if (first) {
            bnet_impl_detail_ToValue_ctor_helper(first);
            first = nullptr;
            last = nullptr;
            limit = nullptr;
        }
    }
    DynamicCharacters& operator=(DynamicCharacters&& source) {
        if (this != &source) {
            Release();
            first = source.first;
            last = source.last;
            limit = source.limit;
            source.first = nullptr;
            source.last = nullptr;
            source.limit = nullptr;
        }
        return *this;
    }
};
namespace bnet { namespace _impl {
template<class T> class StdAllocator;
namespace _detail {
template<class Char, size_t N, bool Expand, bool Terminate, class Alloc>
class FixedString {
public:
    DynamicCharacters<Char> heap;
    size_t length;
    Char local[N];
    private:
    void Append(const Char*, size_t);
public:
    size_t Capacity() const { return heap.limit - heap.first; }
    const Char* Data() const { return Capacity() ? heap.first : local; }
    void Clear() {
        length = 0;
        local[0] = 0;
        heap.last = heap.first;
    }
    FixedString& operator=(FixedString&& source) {
        Clear();
        if (source.Capacity()) {
            heap = std::move(source.heap);
            length = source.length;
        } else {
            Append(source.Data(), source.length);
        }
        source.Clear();
        return *this;
    }
};
}}}
typedef bnet::_impl::_detail::FixedString<char, 10, true, true, bnet::_impl::StdAllocator<char> > String;
static_assert(sizeof(String) == 48, "fixed string stride");

// src: the bound append helper and the forward traversal of consecutive string objects.
String* std_Move_FixedString_10(String* first, String* last, String* destination)
{
    for (; first != last; ++first, ++destination)
        *destination = std::move(*first);
    return destination;
}
}   // namespace ns_std_Move_FixedString_10

// @f4 0x1426a4930
namespace ns_std_Move_bnet_MediaImage_bnet_MediaImage {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

struct DynamicCharacters {
    char* first;
    char* last;
    char* limit;

    void Release() {
        if (first) {
            bnet_impl_detail_ToValue_ctor_helper(first);
            first = nullptr;
            last = nullptr;
            limit = nullptr;
        }
    }
    DynamicCharacters& operator=(DynamicCharacters&& source) {
        if (this != &source) {
            Release();
            first = source.first;
            last = source.last;
            limit = source.limit;
            source.first = nullptr;
            source.last = nullptr;
            source.limit = nullptr;
        }
        return *this;
    }
};
struct TextField {
    DynamicCharacters heap;
    size_t length;
    char local[72];
    void bnet_impl_detail_FixedString_Append_70_uint64(const char*, size_t);
    size_t Capacity() const { return heap.limit - heap.first; }
    const char* Data() const { return Capacity() ? heap.first : local; }
    void Clear() {
        length = 0;
        local[0] = 0;
        heap.last = heap.first;
    }
    TextField& operator=(TextField&& source) {
        Clear();
        if (source.Capacity()) {
            heap = std::move(source.heap);
            length = source.length;
        } else {
            bnet_impl_detail_FixedString_Append_70_uint64(source.Data(), source.length);
        }
        source.Clear();
        return *this;
    }
};
struct ElementContainer {
    void* pointers[3];
    unsigned char state[0x488 - 24];
    void bnet_impl_FixedVector_operator_assign_MediaImageFile_3_1(ElementContainer&);
};
struct TextRecord {
    TextField text;
    ElementContainer elements;
    TextRecord& operator=(TextRecord&& other) {
        text = std::move(other.text);
        elements.bnet_impl_FixedVector_operator_assign_MediaImageFile_3_1(other.elements);
        return *this;
    }
};

// src: contiguous move assignment of text records and the bound ElementContainer cleanup
TextRecord* MoveTextRecords(TextRecord* first, TextRecord* last, TextRecord* dest) {
    for (; first != last; ++first, ++dest)
        *dest = std::move(*first);
    return dest;
}
}   // namespace ns_std_Move_bnet_MediaImage_bnet_MediaImage

// @f4 0x1426a4a50
namespace ns_std_Move_bnet_MediaImageFile_bnet_MediaImageFile {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

struct DynamicCharacters {
    char* first;
    char* last;
    char* limit;

    void Release() {
        if (first) {
            bnet_impl_detail_ToValue_ctor_helper(first);
            first = nullptr;
            last = nullptr;
            limit = nullptr;
        }
    }
    DynamicCharacters& operator=(DynamicCharacters&& source) {
        if (this != &source) {
            Release();
            first = source.first;
            last = source.last;
            limit = source.limit;
            source.first = nullptr;
            source.last = nullptr;
            source.limit = nullptr;
        }
        return *this;
    }
};
struct TextField {
    DynamicCharacters heap;
    size_t length;
    char local[304];
    void bnet_impl_detail_FixedString_Append_300_uint64(const char*, size_t);
    size_t Capacity() const { return heap.limit - heap.first; }
    const char* Data() const { return Capacity() ? heap.first : local; }
    void Clear() {
        length = 0;
        local[0] = 0;
        heap.last = heap.first;
    }
    TextField& operator=(TextField&& source) {
        Clear();
        if (source.Capacity()) {
            heap = std::move(source.heap);
            length = source.length;
        } else {
            bnet_impl_detail_FixedString_Append_300_uint64(source.Data(), source.length);
        }
        source.Clear();
        return *this;
    }
};
struct TextRecord {
    TextField text;
    unsigned int type;
    unsigned __int64 value;
    unsigned int flags;
    unsigned __int64 firstIndex;
    unsigned __int64 lastIndex;
    TextRecord& operator=(TextRecord&& other) {
        text = std::move(other.text);
        type = other.type;
        value = other.value;
        flags = other.flags;
        firstIndex = other.firstIndex;
        lastIndex = other.lastIndex;
        return *this;
    }
};
static_assert(sizeof(TextRecord)==0x178,"record stride");
// src: contiguous move assignment, including the bound inline-string fallback.
TextRecord* MoveTextValueRange(TextRecord* first, TextRecord* last, TextRecord* dest) {
    for (; first != last; ++first, ++dest)
        *dest = std::move(*first);
    return dest;
}
}   // namespace ns_std_Move_bnet_MediaImageFile_bnet_MediaImageFile

// @f4 0x1426a4b80
namespace ns_std_Move_bnet_MediaLink_bnet_MediaLink {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* apBlock);   // the library's deallocator
extern void* (*bnet_impl_Memory_s_allocator)(size_t auiSize);   // the library's allocator

namespace bnet {

enum LoggerSeverity {
    kLoggerSeverity_Error = 4
};

class BdkMemoryLogT;

// The library's logger.
class Logger {
public:
    template <class T>
    static void Log(LoggerSeverity aeSeverity, const char* apCategory, ...);
};

}  // namespace bnet

extern void* bnet_Logger_s_logFct;          // the log sink, when one is set
extern int bnet_Logger_s_minSeverity;            // the most severe level that is logged
extern int bnet_Logger_s_maxDetail;            // the logging threshold
extern const char str_FixedString_Warning_s_Add_BNET_FIXED_STR[];   // the library's log category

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
    template <class U> void destroy(U* apWhere) { if (apWhere)
            apWhere->~U(); }
};

template <class T, class U>
bool operator==(const StdAllocator<T>&, const StdAllocator<U>&) { return true; }
template <class T, class U>
bool operator!=(const StdAllocator<T>&, const StdAllocator<U>&) { return false; }

}  // namespace _impl
}  // namespace bnet

typedef std::vector<char, bnet::_impl::StdAllocator<char> > CharVector;

// FixedString<char,N,1,1>: the heap vector, the length and the characters in place.
template <size_t N>
struct FixedStringData {
    unsigned __int64 size() const { return uiLength; }
    const char* c_str() const { return kHeap.capacity() ? &*kHeap.begin() : acBuffer; }
    void Clear() {
        uiLength = 0;
        acBuffer[0] = 0;
        kHeap.clear();
    }

    CharVector kHeap;
    unsigned __int64 uiLength;
    char acBuffer[N];
};

// FixedString<char,72,1,1>.
struct FixedString72 : FixedStringData<72> {
    FixedString72& operator=(FixedString72&& arOther) {
        Clear();
        if (arOther.kHeap.capacity()) {
            kHeap = std::move(arOther.kHeap);
            uiLength = arOther.size();
        } else {
            bnet_impl_detail_FixedString_Append_70_uint64(arOther.c_str(), arOther.size());
        }
        arOther.Clear();
        return *this;
    }
    void bnet_impl_detail_FixedString_Append_70_uint64(const char* apText, unsigned __int64 auiLength);   // Append
};

// FixedString<char,300,1,1>.
struct FixedString300 : FixedStringData<300> {
    FixedString300& operator=(FixedString300&& arOther) {
        Clear();
        if (arOther.kHeap.capacity()) {
            kHeap = std::move(arOther.kHeap);
            uiLength = arOther.size();
        } else {
            bnet_impl_detail_FixedString_Append_300_uint64(arOther.c_str(), arOther.size());
        }
        arOther.Clear();
        return *this;
    }
    void bnet_impl_detail_FixedString_Append_300_uint64(const char* apText, unsigned __int64 auiLength);   // Append
};

// A record (0x1c0 bytes): a name, a value and a text.
struct TextRecord {
    TextRecord& operator=(TextRecord&& arOther) {
        kName = std::move(arOther.kName);
        iValue = arOther.iValue;
        kText = std::move(arOther.kText);
        return *this;
    }

    FixedString72 kName;              // 0x000
    int iValue;                                 // 0x068
    FixedString300 kText;             // 0x070
};

// src: reasoned name 0x1426a4b80: std::_Move over the records: move-assigns [first, last) to dest, returns the end of dest.
TextRecord* std_Move_bnet_MediaLink_bnet_MediaLink(TextRecord* apFirst, TextRecord* apLast, TextRecord* apDest)
{
    for (; apFirst != apLast; ++apDest, ++apFirst)
        *apDest = std::move(*apFirst);
    return apDest;
}
}   // namespace ns_std_Move_bnet_MediaLink_bnet_MediaLink

// @f4 0x1426a4d30
namespace ns_std_Move_bnet_VCCS_Price_bnet_VCCS_Price {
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

}  // namespace _impl
}  // namespace bnet

typedef std::vector<char, bnet::_impl::StdAllocator<char> > CharVector;

// A FixedString of 200 characters: the heap vector, the length and the characters in place.
struct Name {
    Name& operator=(const Name& arOther) {
        Clear();
        bnet_impl_detail_FixedString_Append_200_uint64(arOther.c_str(), arOther.size());
        return *this;
    }
    void Clear() {
        uiLength = 0;
        acBuffer[0] = 0;
        kHeap.clear();
    }
    const char* c_str() const {
        return kHeap.capacity() ? &*kHeap.begin() : acBuffer;
    }
    unsigned __int64 size() const { return uiLength; }
    void bnet_impl_detail_FixedString_Append_200_uint64(const char* apText, unsigned __int64 auiLength);   // Append

    CharVector kHeap;
    unsigned __int64 uiLength;
    char acBuffer[200];
};

// The map's StringRecord: three fixed strings (only their heap vectors matter to its destructor).
struct LocalStringRecord {
    LocalStringRecord(const LocalStringRecord& arOther);
    LocalStringRecord& operator=(const LocalStringRecord& arOther);

    CharVector kFirst;              // 0x00
    unsigned __int64 uiFirstLength;
    char acFirst[0x10];
    CharVector kSecond;             // 0x30
    unsigned __int64 uiSecondLength;
    char acSecond[0x18];
    CharVector kThird;              // 0x68
    unsigned __int64 uiThirdLength;
    char acThird[0x50];
};

// The map's Optional: a StringRecord and whether it holds one.
struct Optional {
    Optional& operator=(const Optional& arOther) {
        if (bEngaged) {
            if (arOther.bEngaged) {
                Value() = arOther.Value();
            } else {
                Value().LocalStringRecord::~LocalStringRecord();
                bEngaged = false;
            }
        } else if (arOther.bEngaged) {
            ::new (&Value()) LocalStringRecord(arOther.Value());
            bEngaged = true;
        }
        return *this;
    }
    LocalStringRecord& Value() { return *reinterpret_cast<LocalStringRecord*>(acValue); }
    const LocalStringRecord& Value() const { return *reinterpret_cast<const LocalStringRecord*>(acValue); }

    unsigned char acValue[sizeof(LocalStringRecord)];
    bool bEngaged;
};

// The part of a record assigned out of line (0x518 bytes).
struct Details {
    Details& bnet_impl_FixedVector_operator_assign_AssociatedMedia(const Details& arOther);   // its copy assignment

    unsigned char acData[0x518];
};

// The common head of a record: its kind and the fields every record carries.
struct RecordHeader {
    int iKind;
    __int64 iFirst;
    __int64 iSecond;
    bool bFlag;
};

// The map's RequestRecord (0x710 bytes), assigned member by member.
class RequestRecord : public RecordHeader {
public:
    RequestRecord(const RequestRecord& arOther);
    RequestRecord& operator=(const RequestRecord& arOther) {
        iKind = arOther.iKind;
        iFirst = arOther.iFirst;
        iSecond = arOther.iSecond;
        bFlag = arOther.bFlag;
        kName = arOther.kName;
        iThird = arOther.iThird;
        iFourth = arOther.iFourth;
        kDetails.bnet_impl_FixedVector_operator_assign_AssociatedMedia(arOther.kDetails);
        kOptional = arOther.kOptional;
        return *this;
    }

    Name kName;           // 0x020
    __int64 iThird;                 // 0x108
    __int64 iFourth;                // 0x110
    Details kDetails;     // 0x118
    Optional kOptional;   // 0x630
};

// src: reasoned name 0x1426a4d30: std::copy's loop over the map's RequestRecords (each assigned member by member).
RequestRecord* std_Move_bnet_VCCS_Price_bnet_VCCS_Price(const RequestRecord* apFirst, const RequestRecord* apLast, RequestRecord* apDest) {
    for (; apFirst != apLast; ++apDest, ++apFirst)
        *apDest = *apFirst;
    return apDest;
}
}   // namespace ns_std_Move_bnet_VCCS_Price_bnet_VCCS_Price

// @f4 0x1426a4ef0
namespace ns_std_Move_bnet_UgcReleaseNote_bnet_UgcReleaseNote {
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

namespace _detail {

// src: the shared map's FixedString<char,N,1,1,StdAllocator<char> >::Append. A heap vector, the length and the
// characters in place; the vector holds the text once it outgrows the buffer.
template <class T, int N, int A, int B, class Allocator>
class FixedString {
public:
    FixedString& operator=(const FixedString& arOther) {
        Clear();
        Append(arOther.c_str(), arOther.size());
        return *this;
    }
    void Clear() {
        uiLength = 0;
        acBuffer[0] = 0;
        kHeap.clear();
    }
    const T* c_str() const { return kHeap.capacity() ? &*kHeap.begin() : acBuffer; }
    unsigned __int64 size() const { return uiLength; }

private:
    void Append(const T* apText, unsigned __int64 auiLength);

    std::vector<T, Allocator> kHeap;
    unsigned __int64 uiLength;
    T acBuffer[N];
};

}  // namespace _detail
}  // namespace _impl
}  // namespace bnet

typedef std::vector<char, bnet::_impl::StdAllocator<char> > CharVector;
typedef bnet::_impl::_detail::FixedString<char, 10, 1, 1, bnet::_impl::StdAllocator<char> > String10;
typedef bnet::_impl::_detail::FixedString<char, 32, 1, 1, bnet::_impl::StdAllocator<char> > String32;

// The map's name for FixedString<char,512,1,0,StdAllocator<char> >.
class DynFixedString {
public:
    DynFixedString& operator=(const DynFixedString& arOther) {
        Clear();
        Append(arOther.c_str(), arOther.size());
        return *this;
    }
    void Clear() {
        uiLength = 0;
        acBuffer[0] = 0;
        kHeap.clear();
    }
    const char* c_str() const { return kHeap.capacity() ? &*kHeap.begin() : acBuffer; }
    unsigned __int64 size() const { return uiLength; }
    void Append(const char* apText, unsigned __int64 auiLength);

private:
    CharVector kHeap;
    unsigned __int64 uiLength;
    char acBuffer[512];
};

// FixedString<char,40,...>, whose Append is not in the map yet.
class String40 {
public:
    String40& operator=(const String40& arOther) {
        Clear();
        bnet_impl_detail_FixedString_Append_33_uint64(arOther.c_str(), arOther.size());
        return *this;
    }
    void Clear() {
        uiLength = 0;
        acBuffer[0] = 0;
        kHeap.clear();
    }
    const char* c_str() const { return kHeap.capacity() ? &*kHeap.begin() : acBuffer; }
    unsigned __int64 size() const { return uiLength; }
    void bnet_impl_detail_FixedString_Append_33_uint64(const char* apText, unsigned __int64 auiLength);   // Append

private:
    CharVector kHeap;
    unsigned __int64 uiLength;
    char acBuffer[40];
};

// One 0x330-byte record of the bnet library: strings and two numbers, copied member by member.
struct Record {
    String10 kShort;              // 0x000
    int iFirst;                   // 0x030
    String32 kName;               // 0x038
    DynFixedString kText;  // 0x078
    int iSecond;                  // 0x298
    String40 kThird;    // 0x2a0
    String40 kFourth;   // 0x2e8
};

// Copies [apFirst, apLast) over the records from apDest on and returns the end of the copy (std::copy's loop).
Record* std_Move_bnet_UgcReleaseNote_bnet_UgcReleaseNote(const Record* apFirst, const Record* apLast, Record* apDest) {
    for (; apFirst != apLast; ++apDest, ++apFirst)
        *apDest = *apFirst;
    return apDest;
}
}   // namespace ns_std_Move_bnet_UgcReleaseNote_bnet_UgcReleaseNote

// @f4 0x1426a5130
namespace ns_std_Rotate_bnet_impl_FixedString_10_1_1_bnet_impl_StdAllocator_char {
void std_Rotate_10(void* apA, void* apB, void* apC, int aiD, void* apE);

void std_Rotate_bnet_impl_FixedString_10_1_1_bnet_impl_StdAllocator_char(void* apA, void* apB, void* apC)
{
	std_Rotate_10(apA, apB, apC, 0, 0);
}
}   // namespace ns_std_Rotate_bnet_impl_FixedString_10_1_1_bnet_impl_StdAllocator_char

// @f4 0x1426a5150
namespace ns_std_Rotate_10 {
// src: reasoned 0x1426a5150
struct E48 { char b[0x30]; };
void std_swap_bnet_impl_FixedString_10_1_1_bnet_impl_StdAllocator_char(E48* dst, E48* src);
void std_Rotate_10(E48* first, E48* mid, E48* last)
{
    long long shift = mid - first;
    long long count = last - first;
    for (long long f = shift; f != 0;) {
        long long t = count % f;
        count = f;
        f = t;
    }
    if (count < last - first && 0 < count) {
        for (; 0 < count; --count) {
            E48* hole = first + count;
            E48* next = hole;
            E48* next1 = hole + shift == last ? first : hole + shift;
            do {
                std_swap_bnet_impl_FixedString_10_1_1_bnet_impl_StdAllocator_char(next, next1);
                next = next1;
                long long rem = last - next1;
                next1 = shift < rem ? next1 + shift : first + (shift - rem);
            } while (next1 != hole);
        }
    }
}
}   // namespace ns_std_Rotate_10

// @f4 0x1426a5290
void std_Rotate_64(void* apA, void* apB, void* apC, int aiD, void* apE);

void std_Rotate_bnet_impl_FixedString_64_1_1_bnet_impl_StdAllocator_char(void* apA, void* apB, void* apC)
{
	std_Rotate_64(apA, apB, apC, 0, 0);
}

// @f4 0x1426a52b0
namespace ns_std_Rotate_64 {
// Element type of the rotated range: bnet::_impl::FixedString<64,1,1,bnet::_impl::StdAllocator<char>>
// (a std::vector<char> followed by the inline character buffer).  // src: PDB 1.10.155
struct FixedString64
{
    char *m_bufferBegin;
    char *m_bufferEnd;
    char *m_bufferCapacity;
    unsigned __int64 m_length;
    char m_buffer[64];
};

// Swaps the two strings.  // src: PDB 1.10.155
void std_swap_bnet_impl_FixedString_64_1_1_bnet_impl_StdAllocator_char(FixedString64 *left, FixedString64 *right);

// Rotates [_First, _Last) so that _Mid becomes the first element, by following
// the cycles of the shift, one cycle per divisor of the range length.
// src: PDB 1.10.155 std::_Rotate<FixedString<64,1,1,StdAllocator<char>>*>
void std_Rotate_64(FixedString64 *_First, FixedString64 *_Mid, FixedString64 *_Last,
                   __int64 *_Count, FixedString64 *_Temp)
{
    __int64 midMinusFirst = _Mid - _First;
    __int64 lastMinusFirst = _Last - _First;

    // Greatest common divisor of the range length and the shift:
    // the number of independent cycles.
    __int64 left = lastMinusFirst;
    __int64 right = midMinusFirst;
    while (right != 0)
    {
        __int64 remainder = left % right;
        left = right;
        right = remainder;
    }
    __int64 cycleCount = left;

    if (cycleCount < lastMinusFirst && cycleCount > 0)
    {
        for (; cycleCount > 0; --cycleCount)
        {
            FixedString64 *cycleStart = _First + cycleCount;
            FixedString64 *next = cycleStart;
            FixedString64 *to = next + midMinusFirst;
            if (to == _Last)
                to = _First;
            for (;;)
            {
                std_swap_bnet_impl_FixedString_64_1_1_bnet_impl_StdAllocator_char(next, to);
                next = to;
                __int64 remaining = _Last - to;
                if (midMinusFirst < remaining)
                    to = to + midMinusFirst;
                else
                    to = _First + (midMinusFirst - remaining);
                if (to == cycleStart)
                    break;
            }
        }
    }
}
}   // namespace ns_std_Rotate_64

// @f4 0x1426a53f0
namespace ns_std_Rotate_bnet_impl_FixedString_128_1_1_bnet_impl_StdAllocator_char {
void std_Rotate_128(void* apA, void* apB, void* apC, int aiD, void* apE);

void std_Rotate_bnet_impl_FixedString_128_1_1_bnet_impl_StdAllocator_char(void* apA, void* apB, void* apC)
{
	std_Rotate_128(apA, apB, apC, 0, 0);
}
}   // namespace ns_std_Rotate_bnet_impl_FixedString_128_1_1_bnet_impl_StdAllocator_char

// @f4 0x1426a5410
namespace ns_std_Rotate_128 {
// src: reasoned 0x1426a5410
struct E160 { char b[0xa0]; };
void std_swap_bnet_impl_FixedString_128_1_1_bnet_impl_StdAllocator_char(E160* dst, E160* src);
void std_Rotate_128(E160* first, E160* mid, E160* last)
{
    long long shift = mid - first;
    long long count = last - first;
    for (long long f = shift; f != 0;) {
        long long t = count % f;
        count = f;
        f = t;
    }
    if (count < last - first && 0 < count) {
        for (; 0 < count; --count) {
            E160* hole = first + count;
            E160* next = hole;
            E160* next1 = hole + shift == last ? first : hole + shift;
            do {
                std_swap_bnet_impl_FixedString_128_1_1_bnet_impl_StdAllocator_char(next, next1);
                next = next1;
                long long rem = last - next1;
                next1 = shift < rem ? next1 + shift : first + (shift - rem);
            } while (next1 != hole);
        }
    }
}
}   // namespace ns_std_Rotate_128

// @f4 0x1426a5550
void std_Rotate_bnet_MediaImage_int64_bnet_MediaImage(void* apA, void* apB, void* apC, int aiD, void* apE);

void std_Rotate_bnet_MediaImage(void* apA, void* apB, void* apC)
{
	std_Rotate_bnet_MediaImage_int64_bnet_MediaImage(apA, apB, apC, 0, 0);
}

// @f4 0x1426a5570
namespace ns_std_Rotate_bnet_MediaImage_int64_bnet_MediaImage {
struct Elem {
    uint8_t bytes[0x4f0];
};

extern void std_swap_bnet_MediaImage(Elem* a, Elem* b);

// src: reasoned name (std::_Rotate random-access cycle swap for 0x4f0-byte elements)
void RotateCycle(Elem* first, Elem* mid, Elem* last, ptrdiff_t*, Elem*) {
    ptrdiff_t shift = mid - first;
    ptrdiff_t count = last - first;

    for (ptrdiff_t factor = shift; factor != 0; ) {
        ptrdiff_t tmp = count % factor;
        count = factor;
        factor = tmp;
    }

    if (count < last - first) {
        for (; 0 < count; --count) {
            Elem* hole = first + count;
            Elem* next = hole;
            Elem* next1 = next + shift == last ? first : next + shift;
            do {
                std_swap_bnet_MediaImage(next, next1);
                next = next1;
                next1 = shift < last - next1 ? next1 + shift : first + (shift - (last - next1));
            } while (next1 != hole);
        }
    }
}
}   // namespace ns_std_Rotate_bnet_MediaImage_int64_bnet_MediaImage

// @f4 0x1426a56b0
namespace ns_std_Rotate_bnet_MediaImageFile {
void std_Rotate_bnet_MediaImageFile_int64_bnet_MediaImageFile(void* apA, void* apB, void* apC, int aiD, void* apE);

void std_Rotate_bnet_MediaImageFile(void* apA, void* apB, void* apC)
{
	std_Rotate_bnet_MediaImageFile_int64_bnet_MediaImageFile(apA, apB, apC, 0, 0);
}
}   // namespace ns_std_Rotate_bnet_MediaImageFile

// @f4 0x1426a56d0
namespace ns_std_Rotate_bnet_MediaImageFile_int64_bnet_MediaImageFile {
struct Elem {
    uint8_t bytes[0x178];
};

extern void std_swap_bnet_MediaImageFile(Elem* a, Elem* b);

// src: reasoned name (std::_Rotate random-access cycle swap for 0x178-byte elements)
void RotateCycle(Elem* first, Elem* mid, Elem* last, ptrdiff_t*, Elem*) {
    ptrdiff_t shift = mid - first;
    ptrdiff_t count = last - first;

    for (ptrdiff_t factor = shift; factor != 0; ) {
        ptrdiff_t tmp = count % factor;
        count = factor;
        factor = tmp;
    }

    if (count < last - first) {
        for (; 0 < count; --count) {
            Elem* hole = first + count;
            Elem* next = hole;
            Elem* next1 = next + shift == last ? first : next + shift;
            do {
                std_swap_bnet_MediaImageFile(next, next1);
                next = next1;
                next1 = shift < last - next1 ? next1 + shift : first + (shift - (last - next1));
            } while (next1 != hole);
        }
    }
}
}   // namespace ns_std_Rotate_bnet_MediaImageFile_int64_bnet_MediaImageFile

// @f4 0x1426a5810
void std_Rotate_bnet_MediaLink_int64_bnet_MediaLink(void* apA, void* apB, void* apC, int aiD, void* apE);

void std_Rotate_bnet_MediaLink(void* apA, void* apB, void* apC)
{
	std_Rotate_bnet_MediaLink_int64_bnet_MediaLink(apA, apB, apC, 0, 0);
}

// @f4 0x1426a5830
namespace ns_std_Rotate_bnet_MediaLink_int64_bnet_MediaLink {
struct Elem {
    uint8_t bytes[0x1c0];
};

extern void std_swap_bnet_MediaLink(Elem* a, Elem* b);

// src: reasoned name (std::_Rotate random-access cycle swap for 0x1c0-byte elements)
void RotateCycle(Elem* first, Elem* mid, Elem* last, ptrdiff_t*, Elem*) {
    ptrdiff_t shift = mid - first;
    ptrdiff_t count = last - first;

    for (ptrdiff_t factor = shift; factor != 0; ) {
        ptrdiff_t tmp = count % factor;
        count = factor;
        factor = tmp;
    }

    if (count < last - first) {
        for (; 0 < count; --count) {
            Elem* hole = first + count;
            Elem* next = hole;
            Elem* next1 = next + shift == last ? first : next + shift;
            do {
                std_swap_bnet_MediaLink(next, next1);
                next = next1;
                next1 = shift < last - next1 ? next1 + shift : first + (shift - (last - next1));
            } while (next1 != hole);
        }
    }
}
}   // namespace ns_std_Rotate_bnet_MediaLink_int64_bnet_MediaLink

// @f4 0x1426a5970
namespace ns_std_Rotate_bnet_VCCS_Price {
void std_Rotate_bnet_VCCS_Price_int64_bnet_VCCS_Price(void* apA, void* apB, void* apC, int aiD, void* apE);

void std_Rotate_bnet_VCCS_Price(void* apA, void* apB, void* apC)
{
	std_Rotate_bnet_VCCS_Price_int64_bnet_VCCS_Price(apA, apB, apC, 0, 0);
}
}   // namespace ns_std_Rotate_bnet_VCCS_Price

// @f4 0x1426a5990
namespace ns_std_Rotate_bnet_VCCS_Price_int64_bnet_VCCS_Price {
struct Elem {
    uint8_t bytes[0x710];
};

extern void std_swap_bnet_VCCS_Price(Elem* a, Elem* b);

// src: reasoned name (std::_Rotate random-access cycle swap for 0x710-byte elements)
void RotateCycle(Elem* first, Elem* mid, Elem* last, ptrdiff_t*, Elem*) {
    ptrdiff_t shift = mid - first;
    ptrdiff_t count = last - first;

    for (ptrdiff_t factor = shift; factor != 0; ) {
        ptrdiff_t tmp = count % factor;
        count = factor;
        factor = tmp;
    }

    if (count < last - first) {
        for (; 0 < count; --count) {
            Elem* hole = first + count;
            Elem* next = hole;
            Elem* next1 = next + shift == last ? first : next + shift;
            do {
                std_swap_bnet_VCCS_Price(next, next1);
                next = next1;
                next1 = shift < last - next1 ? next1 + shift : first + (shift - (last - next1));
            } while (next1 != hole);
        }
    }
}
}   // namespace ns_std_Rotate_bnet_VCCS_Price_int64_bnet_VCCS_Price

// @f4 0x1426a5ad0
void std_Rotate_bnet_UgcReleaseNote_int64_bnet_UgcReleaseNote(void* apA, void* apB, void* apC, int aiD, void* apE);

void std_Rotate_bnet_UgcReleaseNote(void* apA, void* apB, void* apC)
{
	std_Rotate_bnet_UgcReleaseNote_int64_bnet_UgcReleaseNote(apA, apB, apC, 0, 0);
}

// @f4 0x1426a5d50
namespace ns_std_vector_Ucopy_MediaImageFile {
struct CopiedRecord;
typedef std::_Wrap_alloc<std::allocator<CopiedRecord> > RecordAllocator;
extern CopiedRecord *std_Uninit_copy_MediaImageFile_Nonscalar_ptr_iterator_tag(const CopiedRecord *first,
    const CopiedRecord *last, CopiedRecord *destination,
    RecordAllocator &allocator, std::_Nonscalar_ptr_iterator_tag tag);
class UninitializedRangeCopier {
public:
  CopiedRecord *std_vector_Ucopy_MediaImageFile(const CopiedRecord *first,
      const CopiedRecord *last, CopiedRecord *destination);
};
// src: reasoned allocator-aware non-scalar range-copy dispatch.
CopiedRecord *UninitializedRangeCopier::std_vector_Ucopy_MediaImageFile(
    const CopiedRecord *first, const CopiedRecord *last,
    CopiedRecord *destination) {
  RecordAllocator allocator;
  std::_Nonscalar_ptr_iterator_tag tag;
  return std_Uninit_copy_MediaImageFile_Nonscalar_ptr_iterator_tag(first, last, destination, allocator,
                     tag);
}
}   // namespace ns_std_vector_Ucopy_MediaImageFile

// @f4 0x1426a5d80
namespace ns_std_vector_Ucopy_FixedString_10 {
// An element iterator passed by value (one pointer).
struct ElementIterator
{
	const void* m_ptr;
};

// The tag that picks the non-scalar form of the copy.
struct NonscalarTag
{
};

// The stateless allocator wrapper, passed by reference.
struct ElementAllocator
{
	ElementAllocator() {}
	ElementAllocator(const ElementAllocator&) {}
};

void* std_Uninit_copy_FixedString_10(ElementIterator a_first, ElementIterator a_last, void* a_dest, ElementAllocator& a_allocator, NonscalarTag a_tag);

inline NonscalarTag PtrCat(ElementIterator&, void*&)
{
	NonscalarTag tag;
	return tag;
}

inline void* UninitializedCopy(ElementIterator a_first, ElementIterator a_last, void* a_dest, ElementAllocator& a_allocator)
{
	return std_Uninit_copy_FixedString_10(a_first, a_last, a_dest, a_allocator, PtrCat(a_first, a_dest));
}

// A vector with a stateless allocator.
struct ElementVectora5d80
{
	ElementAllocator GetAllocator() const { return ElementAllocator(); }

	void* std_vector_Ucopy_FixedString_10(ElementIterator a_first, ElementIterator a_last, void* a_dest);
};

// Copies [first, last) into raw storage at dest with the vector's allocator: the uninitialised copy, non-scalar form.
void* ElementVectora5d80::std_vector_Ucopy_FixedString_10(ElementIterator a_first, ElementIterator a_last, void* a_dest)
{
	ElementAllocator allocator(GetAllocator());
	return UninitializedCopy(a_first, a_last, a_dest, allocator);
}
}   // namespace ns_std_vector_Ucopy_FixedString_10

// @f4 0x1426a5dc0
namespace ns_std_vector_Ucopy_FixedString_64 {
// An element iterator passed by value (one pointer).
struct ElementIterator
{
	const void* m_ptr;
};

// The tag that picks the non-scalar form of the copy.
struct NonscalarTag
{
};

// The stateless allocator wrapper, passed by reference.
struct ElementAllocator
{
	ElementAllocator() {}
	ElementAllocator(const ElementAllocator&) {}
};

void* std_Uninit_copy_FixedString_64(ElementIterator a_first, ElementIterator a_last, void* a_dest, ElementAllocator& a_allocator, NonscalarTag a_tag);

inline NonscalarTag PtrCat(ElementIterator&, void*&)
{
	NonscalarTag tag;
	return tag;
}

inline void* UninitializedCopy(ElementIterator a_first, ElementIterator a_last, void* a_dest, ElementAllocator& a_allocator)
{
	return std_Uninit_copy_FixedString_64(a_first, a_last, a_dest, a_allocator, PtrCat(a_first, a_dest));
}

// A vector with a stateless allocator.
struct ElementVectora5dc0
{
	ElementAllocator GetAllocator() const { return ElementAllocator(); }

	void* std_vector_Ucopy_FixedString_64(ElementIterator a_first, ElementIterator a_last, void* a_dest);
};

// Copies [first, last) into raw storage at dest with the vector's allocator: the uninitialised copy, non-scalar form.
void* ElementVectora5dc0::std_vector_Ucopy_FixedString_64(ElementIterator a_first, ElementIterator a_last, void* a_dest)
{
	ElementAllocator allocator(GetAllocator());
	return UninitializedCopy(a_first, a_last, a_dest, allocator);
}
}   // namespace ns_std_vector_Ucopy_FixedString_64

// @f4 0x1426a5e00
namespace ns_std_vector_Ucopy_FixedString_128 {
// An element iterator passed by value (one pointer).
struct ElementIterator
{
	const void* m_ptr;
};

// The tag that picks the non-scalar form of the copy.
struct NonscalarTag
{
};

// The stateless allocator wrapper, passed by reference.
struct ElementAllocator
{
	ElementAllocator() {}
	ElementAllocator(const ElementAllocator&) {}
};

void* std_Uninit_copy_FixedString_128(ElementIterator a_first, ElementIterator a_last, void* a_dest, ElementAllocator& a_allocator, NonscalarTag a_tag);

inline NonscalarTag PtrCat(ElementIterator&, void*&)
{
	NonscalarTag tag;
	return tag;
}

inline void* UninitializedCopy(ElementIterator a_first, ElementIterator a_last, void* a_dest, ElementAllocator& a_allocator)
{
	return std_Uninit_copy_FixedString_128(a_first, a_last, a_dest, a_allocator, PtrCat(a_first, a_dest));
}

// A vector with a stateless allocator.
struct ElementVectora5e00
{
	ElementAllocator GetAllocator() const { return ElementAllocator(); }

	void* std_vector_Ucopy_FixedString_128(ElementIterator a_first, ElementIterator a_last, void* a_dest);
};

// Copies [first, last) into raw storage at dest with the vector's allocator: the uninitialised copy, non-scalar form.
void* ElementVectora5e00::std_vector_Ucopy_FixedString_128(ElementIterator a_first, ElementIterator a_last, void* a_dest)
{
	ElementAllocator allocator(GetAllocator());
	return UninitializedCopy(a_first, a_last, a_dest, allocator);
}
}   // namespace ns_std_vector_Ucopy_FixedString_128

// @f4 0x1426a5e40
namespace ns_std_vector_Ucopy_MediaImage {
// An element iterator passed by value (one pointer).
struct ElementIterator
{
	const void* m_ptr;
};

// The tag that picks the non-scalar form of the copy.
struct NonscalarTag
{
};

// The stateless allocator wrapper, passed by reference.
struct ElementAllocator
{
	ElementAllocator() {}
	ElementAllocator(const ElementAllocator&) {}
};

void* std_Uninit_copy_MediaImage(ElementIterator a_first, ElementIterator a_last, void* a_dest, ElementAllocator& a_allocator, NonscalarTag a_tag);

inline NonscalarTag PtrCat(ElementIterator&, void*&)
{
	NonscalarTag tag;
	return tag;
}

inline void* UninitializedCopy(ElementIterator a_first, ElementIterator a_last, void* a_dest, ElementAllocator& a_allocator)
{
	return std_Uninit_copy_MediaImage(a_first, a_last, a_dest, a_allocator, PtrCat(a_first, a_dest));
}

// A vector with a stateless allocator.
struct ElementVectora5e40
{
	ElementAllocator GetAllocator() const { return ElementAllocator(); }

	void* std_vector_Ucopy_MediaImage(ElementIterator a_first, ElementIterator a_last, void* a_dest);
};

// Copies [first, last) into raw storage at dest with the vector's allocator: the uninitialised copy, non-scalar form.
void* ElementVectora5e40::std_vector_Ucopy_MediaImage(ElementIterator a_first, ElementIterator a_last, void* a_dest)
{
	ElementAllocator allocator(GetAllocator());
	return UninitializedCopy(a_first, a_last, a_dest, allocator);
}
}   // namespace ns_std_vector_Ucopy_MediaImage

// @f4 0x1426a5e80
namespace ns_std_vector_Ucopy_MediaImageFile_move_iterator {
// An element iterator passed by value (one pointer).
struct ElementIterator
{
	const void* m_ptr;
};

// The tag that picks the non-scalar form of the copy.
struct NonscalarTag
{
};

// The stateless allocator wrapper, passed by reference.
struct ElementAllocator
{
	ElementAllocator() {}
	ElementAllocator(const ElementAllocator&) {}
};

void* std_Uninit_copy_move_iterator_MediaImageFile(ElementIterator a_first, ElementIterator a_last, void* a_dest, ElementAllocator& a_allocator, NonscalarTag a_tag);

inline NonscalarTag PtrCat(ElementIterator&, void*&)
{
	NonscalarTag tag;
	return tag;
}

inline void* UninitializedCopy(ElementIterator a_first, ElementIterator a_last, void* a_dest, ElementAllocator& a_allocator)
{
	return std_Uninit_copy_move_iterator_MediaImageFile(a_first, a_last, a_dest, a_allocator, PtrCat(a_first, a_dest));
}

// A vector with a stateless allocator.
struct ElementVectora5e80
{
	ElementAllocator GetAllocator() const { return ElementAllocator(); }

	void* std_vector_Ucopy_MediaImageFile_move_iterator(ElementIterator a_first, ElementIterator a_last, void* a_dest);
};

// Copies [first, last) into raw storage at dest with the vector's allocator: the uninitialised copy, non-scalar form.
void* ElementVectora5e80::std_vector_Ucopy_MediaImageFile_move_iterator(ElementIterator a_first, ElementIterator a_last, void* a_dest)
{
	ElementAllocator allocator(GetAllocator());
	return UninitializedCopy(a_first, a_last, a_dest, allocator);
}
}   // namespace ns_std_vector_Ucopy_MediaImageFile_move_iterator

// @f4 0x1426a5ec0
namespace ns_std_vector_Ucopy_MediaLink {
// An element iterator passed by value (one pointer).
struct ElementIterator
{
	const void* m_ptr;
};

// The tag that picks the non-scalar form of the copy.
struct NonscalarTag
{
};

// The stateless allocator wrapper, passed by reference.
struct ElementAllocator
{
	ElementAllocator() {}
	ElementAllocator(const ElementAllocator&) {}
};

void* std_Uninit_copy_MediaLink(ElementIterator a_first, ElementIterator a_last, void* a_dest, ElementAllocator& a_allocator, NonscalarTag a_tag);

inline NonscalarTag PtrCat(ElementIterator&, void*&)
{
	NonscalarTag tag;
	return tag;
}

inline void* UninitializedCopy(ElementIterator a_first, ElementIterator a_last, void* a_dest, ElementAllocator& a_allocator)
{
	return std_Uninit_copy_MediaLink(a_first, a_last, a_dest, a_allocator, PtrCat(a_first, a_dest));
}

// A vector with a stateless allocator.
struct ElementVectora5ec0
{
	ElementAllocator GetAllocator() const { return ElementAllocator(); }

	void* std_vector_Ucopy_MediaLink(ElementIterator a_first, ElementIterator a_last, void* a_dest);
};

// Copies [first, last) into raw storage at dest with the vector's allocator: the uninitialised copy, non-scalar form.
void* ElementVectora5ec0::std_vector_Ucopy_MediaLink(ElementIterator a_first, ElementIterator a_last, void* a_dest)
{
	ElementAllocator allocator(GetAllocator());
	return UninitializedCopy(a_first, a_last, a_dest, allocator);
}
}   // namespace ns_std_vector_Ucopy_MediaLink

// @f4 0x1426a5f00
namespace ns_std_vector_Ucopy_VCCS_Price_move_iterator {
// An element iterator passed by value (one pointer).
struct ElementIterator
{
	const void* m_ptr;
};

// The tag that picks the non-scalar form of the copy.
struct NonscalarTag
{
};

// The stateless allocator wrapper, passed by reference.
struct ElementAllocator
{
	ElementAllocator() {}
	ElementAllocator(const ElementAllocator&) {}
};

void* std_Uninit_copy_move_iterator_VCCS_Price(ElementIterator a_first, ElementIterator a_last, void* a_dest, ElementAllocator& a_allocator, NonscalarTag a_tag);

inline NonscalarTag PtrCat(ElementIterator&, void*&)
{
	NonscalarTag tag;
	return tag;
}

inline void* UninitializedCopy(ElementIterator a_first, ElementIterator a_last, void* a_dest, ElementAllocator& a_allocator)
{
	return std_Uninit_copy_move_iterator_VCCS_Price(a_first, a_last, a_dest, a_allocator, PtrCat(a_first, a_dest));
}

// A vector with a stateless allocator.
struct ElementVectora5f00
{
	ElementAllocator GetAllocator() const { return ElementAllocator(); }

	void* std_vector_Ucopy_VCCS_Price_move_iterator(ElementIterator a_first, ElementIterator a_last, void* a_dest);
};

// Copies [first, last) into raw storage at dest with the vector's allocator: the uninitialised copy, non-scalar form.
void* ElementVectora5f00::std_vector_Ucopy_VCCS_Price_move_iterator(ElementIterator a_first, ElementIterator a_last, void* a_dest)
{
	ElementAllocator allocator(GetAllocator());
	return UninitializedCopy(a_first, a_last, a_dest, allocator);
}
}   // namespace ns_std_vector_Ucopy_VCCS_Price_move_iterator

// @f4 0x1426a5f40
namespace ns_std_vector_Ucopy_UgcReleaseNote {
// An element iterator passed by value (one pointer).
struct ElementIterator
{
	const void* m_ptr;
};

// The tag that picks the non-scalar form of the copy.
struct NonscalarTag
{
};

// The stateless allocator wrapper, passed by reference.
struct ElementAllocator
{
	ElementAllocator() {}
	ElementAllocator(const ElementAllocator&) {}
};

void* std_Uninit_copy_UgcReleaseNote(ElementIterator a_first, ElementIterator a_last, void* a_dest, ElementAllocator& a_allocator, NonscalarTag a_tag);

inline NonscalarTag PtrCat(ElementIterator&, void*&)
{
	NonscalarTag tag;
	return tag;
}

inline void* UninitializedCopy(ElementIterator a_first, ElementIterator a_last, void* a_dest, ElementAllocator& a_allocator)
{
	return std_Uninit_copy_UgcReleaseNote(a_first, a_last, a_dest, a_allocator, PtrCat(a_first, a_dest));
}

// A vector with a stateless allocator.
struct ElementVectora5f40
{
	ElementAllocator GetAllocator() const { return ElementAllocator(); }

	void* std_vector_Ucopy_UgcReleaseNote(ElementIterator a_first, ElementIterator a_last, void* a_dest);
};

// Copies [first, last) into raw storage at dest with the vector's allocator: the uninitialised copy, non-scalar form.
void* ElementVectora5f40::std_vector_Ucopy_UgcReleaseNote(ElementIterator a_first, ElementIterator a_last, void* a_dest)
{
	ElementAllocator allocator(GetAllocator());
	return UninitializedCopy(a_first, a_last, a_dest, allocator);
}
}   // namespace ns_std_vector_Ucopy_UgcReleaseNote

// @f4 0x1426a5f80
namespace ns_std_vector_Ucopy_Platform_move_iterator {
// An element iterator passed by value (one pointer).
struct ElementIterator
{
	const void* m_ptr;
};

// The tag that picks the non-scalar form of the copy.
struct NonscalarTag
{
};

// The stateless allocator wrapper, passed by reference.
struct ElementAllocator
{
	ElementAllocator() {}
	ElementAllocator(const ElementAllocator&) {}
};

void* std_Uninit_copy_move_iterator_Platform(ElementIterator a_first, ElementIterator a_last, void* a_dest, ElementAllocator& a_allocator, NonscalarTag a_tag);

inline NonscalarTag PtrCat(ElementIterator&, void*&)
{
	NonscalarTag tag;
	return tag;
}

inline void* UninitializedCopy(ElementIterator a_first, ElementIterator a_last, void* a_dest, ElementAllocator& a_allocator)
{
	return std_Uninit_copy_move_iterator_Platform(a_first, a_last, a_dest, a_allocator, PtrCat(a_first, a_dest));
}

// A vector with a stateless allocator.
struct ElementVectora5f80
{
	ElementAllocator GetAllocator() const { return ElementAllocator(); }

	void* std_vector_Ucopy_Platform_move_iterator(ElementIterator a_first, ElementIterator a_last, void* a_dest);
};

// Copies [first, last) into raw storage at dest with the vector's allocator: the uninitialised copy, non-scalar form.
void* ElementVectora5f80::std_vector_Ucopy_Platform_move_iterator(ElementIterator a_first, ElementIterator a_last, void* a_dest)
{
	ElementAllocator allocator(GetAllocator());
	return UninitializedCopy(a_first, a_last, a_dest, allocator);
}
}   // namespace ns_std_vector_Ucopy_Platform_move_iterator

// @f4 0x1426a5fc0
namespace ns_std_vector_Umove_MediaImage {
struct Tag
{
};
void std_Uninit_move_MediaImage(void* apA, void* apB, void* apC, Tag* apD, void* apE, Tag aTag);

void std_vector_Umove_MediaImage(void* apThis, void* apA, void* apB, void* apC)
{
	Tag kTag;
	std_Uninit_move_MediaImage(apA, apB, apC, &kTag, 0, kTag);
}
}   // namespace ns_std_vector_Umove_MediaImage

// @f4 0x1426a6000
namespace ns_std_vector_Umove_MediaImageFile {
struct Tag
{
};
void std_Uninit_move_MediaImageFile(void* apA, void* apB, void* apC, Tag* apD, void* apE, Tag aTag);

void std_vector_Umove_MediaImageFile(void* apThis, void* apA, void* apB, void* apC)
{
	Tag kTag;
	std_Uninit_move_MediaImageFile(apA, apB, apC, &kTag, 0, kTag);
}
}   // namespace ns_std_vector_Umove_MediaImageFile

// @f4 0x1426a6040
namespace ns_std_vector_Umove_MediaLink {
struct Tag
{
};
void std_Uninit_move_MediaLink(void* apA, void* apB, void* apC, Tag* apD, void* apE, Tag aTag);

void std_vector_Umove_MediaLink(void* apThis, void* apA, void* apB, void* apC)
{
	Tag kTag;
	std_Uninit_move_MediaLink(apA, apB, apC, &kTag, 0, kTag);
}
}   // namespace ns_std_vector_Umove_MediaLink

// @f4 0x1426a6080
namespace ns_std_vector_Umove_Price {
struct Tag
{
};
void std_Uninit_move_Price(void* apA, void* apB, void* apC, Tag* apD, void* apE, Tag aTag);

void std_vector_Umove_Price(void* apThis, void* apA, void* apB, void* apC)
{
	Tag kTag;
	std_Uninit_move_Price(apA, apB, apC, &kTag, 0, kTag);
}
}   // namespace ns_std_vector_Umove_Price

// @f4 0x1426a60c0
namespace ns_std_vector_Umove_UgcAuthor {
struct Tag
{
};
void std_Uninit_move_UgcAuthor(void* apA, void* apB, void* apC, Tag* apD, void* apE, Tag aTag);

void std_vector_Umove_UgcAuthor(void* apThis, void* apA, void* apB, void* apC)
{
	Tag kTag;
	std_Uninit_move_UgcAuthor(apA, apB, apC, &kTag, 0, kTag);
}
}   // namespace ns_std_vector_Umove_UgcAuthor

// @f4 0x1426a6100
namespace ns_std_vector_Umove_UgcComment {
struct Tag
{
};
void std_Uninit_move_UgcComment(void* apA, void* apB, void* apC, Tag* apD, void* apE, Tag aTag);

void std_vector_Umove_UgcComment(void* apThis, void* apA, void* apB, void* apC)
{
	Tag kTag;
	std_Uninit_move_UgcComment(apA, apB, apC, &kTag, 0, kTag);
}
}   // namespace ns_std_vector_Umove_UgcComment

// @f4 0x1426a6140
namespace ns_std_vector_Umove_UgcContent {
struct Tag
{
};
void std_Uninit_move_UgcContent(void* apA, void* apB, void* apC, Tag* apD, void* apE, Tag aTag);

void std_vector_Umove_UgcContent(void* apThis, void* apA, void* apB, void* apC)
{
	Tag kTag;
	std_Uninit_move_UgcContent(apA, apB, apC, &kTag, 0, kTag);
}
}   // namespace ns_std_vector_Umove_UgcContent

// @f4 0x1426a6180
namespace ns_std_vector_Umove_UgcNotification {
struct Tag
{
};
void std_Uninit_move_UgcNotification(void* apA, void* apB, void* apC, Tag* apD, void* apE, Tag aTag);

void std_vector_Umove_UgcNotification(void* apThis, void* apA, void* apB, void* apC)
{
	Tag kTag;
	std_Uninit_move_UgcNotification(apA, apB, apC, &kTag, 0, kTag);
}
}   // namespace ns_std_vector_Umove_UgcNotification

// @f4 0x1426a61c0
namespace ns_std_vector_Umove_UgcReleaseNote {
struct Tag
{
};
void std_Uninit_move_UgcReleaseNote(void* apA, void* apB, void* apC, Tag* apD, void* apE, Tag aTag);

void std_vector_Umove_UgcReleaseNote(void* apThis, void* apA, void* apB, void* apC)
{
	Tag kTag;
	std_Uninit_move_UgcReleaseNote(apA, apB, apC, &kTag, 0, kTag);
}
}   // namespace ns_std_vector_Umove_UgcReleaseNote

// @f4 0x1426a6270
namespace ns_std_Uninit_copy_MediaImageFile_Nonscalar_ptr_iterator_tag {
// Uninitialized move of 0x178-byte elements with exception rollback via std_Wrap_alloc_destroy_MediaImageFile.
// src: reasoned name

struct Elem;
extern void bnet_MediaImageFile_ctor_2(Elem* dst, Elem* src);
extern void std_Wrap_alloc_destroy_MediaImageFile(void* alloc, Elem* p);

struct Elem
{
    uint8_t unk00[0x178];
    Elem(Elem& other) { bnet_MediaImageFile_ctor_2(this, &other); }
};

struct Alloc
{
    void destroy(Elem* p) { std_Wrap_alloc_destroy_MediaImageFile(this, p); }
};

Elem* UninitMove(Elem* first, Elem* last, Elem* dest, Alloc& alloc)
{
    Elem* next = dest;
    try
    {
        for (; first != last; ++dest, ++first)
        {
            new (dest) Elem(*first);
        }
    }
    catch (...)
    {
        for (; next != dest; ++next)
        {
            alloc.destroy(next);
        }
        throw;
    }
    return dest;
}
}   // namespace ns_std_Uninit_copy_MediaImageFile_Nonscalar_ptr_iterator_tag

// @f4 0x1426a62e0
namespace ns_std_Uninit_copy_FixedString_10 {
// Uninitialized move of 10-char bnet FixedString elements with exception rollback via std_Wrap_alloc_destroy_FixedString_10.

extern void std_Wrap_alloc_destroy_FixedString_10(void* alloc, void* ptr);

namespace bnet
{
namespace _impl
{

template <typename T>
class StdAllocator
{
public:
    template <typename U>
    void construct(U* ptr, U&& val)
    {
        new (ptr) U(static_cast<U&&>(val));
    }
    void destroy(T* ptr) { std_Wrap_alloc_destroy_FixedString_10(this, ptr); }
};

namespace _detail
{

template <typename CharT, size_t N, bool B1, bool B2, typename Alloc>
class FixedString
{
public:
    FixedString(FixedString&& other);

    uint64_t field00;
    uint64_t field08;
    uint64_t field10;
    uint64_t field18;
    uint64_t field20;
    uint64_t field28;
};

} // namespace _detail
} // namespace _impl
} // namespace bnet

typedef bnet::_impl::_detail::FixedString<char, 10, true, true, bnet::_impl::StdAllocator<char> > StringItem;

struct MoveIter
{
    StringItem* ptr;
};

StringItem* std_Uninit_copy_FixedString_10(MoveIter first, MoveIter last, StringItem* dest, bnet::_impl::StdAllocator<StringItem>& alloc)
{
    StringItem* next = dest;
    try
    {
        for (; first.ptr != last.ptr; ++dest, ++first.ptr)
        {
            alloc.construct(dest, static_cast<StringItem&&>(*first.ptr));
        }
    }
    catch (...)
    {
        for (; next != dest; ++next)
        {
            alloc.destroy(next);
        }
        throw;
    }
    return dest;
}
}   // namespace ns_std_Uninit_copy_FixedString_10

// @f4 0x1426a6360
namespace ns_std_Uninit_copy_FixedString_64 {
// Uninitialized move of 64-byte bnet FixedString elements via std::move_iterator with exception rollback.
// src: reasoned name

extern void std_Wrap_alloc_destroy_FixedString_64(void* alloc, void* elem);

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
        void deallocate(T* p, size_t);
        void destroy(T* p) { std_Wrap_alloc_destroy_FixedString_64(this, p); }
    };

namespace _detail
{
    template <class Char, int N1, int N2, int N3, class Alloc>
    class FixedString
    {
    public:
        char pad[0x60];
        FixedString(FixedString&& other);
    };
}
}
}

typedef bnet::_impl::_detail::FixedString<char, 64, 1, 1, bnet::_impl::StdAllocator<char> > FixedStr;
typedef std::move_iterator<FixedStr*> MoveIt;
typedef std::_Wrap_alloc<bnet::_impl::StdAllocator<FixedStr> > WrapAlloc;

FixedStr* UninitMove(
    MoveIt first,
    MoveIt last,
    FixedStr* dest,
    WrapAlloc& alloc,
    std::_Nonscalar_ptr_iterator_tag)
{
    FixedStr* next = dest;
    try
    {
        for (; first != last; ++dest, ++first)
            alloc.construct(dest, *first);
    }
    catch (...)
    {
        for (; next != dest; ++next)
            alloc.destroy(next);
        throw;
    }
    return dest;
}
}   // namespace ns_std_Uninit_copy_FixedString_64

// @f4 0x1426a63e0
namespace ns_std_Uninit_copy_FixedString_128 {
// Uninitialized move of bnet FixedString elements via std::move_iterator with exception rollback.
// src: reasoned name

extern void std_Wrap_alloc_destroy_FixedString_128(void* alloc, void* elem);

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
        void deallocate(T* p, size_t);
        void destroy(T* p) { std_Wrap_alloc_destroy_FixedString_128(this, p); }
    };

namespace _detail
{
    template <class Char, int N1, int N2, int N3, class Alloc>
    class FixedString
    {
    public:
        char pad[0xa0];
        FixedString(FixedString&& other);
    };
}
}
}

typedef bnet::_impl::_detail::FixedString<char, 128, 1, 1, bnet::_impl::StdAllocator<char> > FixedStr;
typedef std::move_iterator<FixedStr*> MoveIt;
typedef std::_Wrap_alloc<bnet::_impl::StdAllocator<FixedStr> > WrapAlloc;

FixedStr* UninitMove(
    MoveIt first,
    MoveIt last,
    FixedStr* dest,
    WrapAlloc& alloc,
    std::_Nonscalar_ptr_iterator_tag)
{
    FixedStr* next = dest;
    try
    {
        for (; first != last; ++dest, ++first)
            alloc.construct(dest, *first);
    }
    catch (...)
    {
        for (; next != dest; ++next)
            alloc.destroy(next);
        throw;
    }
    return dest;
}
}   // namespace ns_std_Uninit_copy_FixedString_128

// @f4 0x1426a6460
namespace ns_std_Uninit_copy_MediaImage {
struct LocalFixedString
{
	LocalFixedString(LocalFixedString&& a_other);
	~LocalFixedString();

	unsigned long long unk00;
	unsigned long long unk08;
	unsigned long long unk10;
	unsigned long long unk18;
	unsigned long long unk20;
	unsigned long long unk28;
	unsigned long long unk30;
	unsigned long long unk38;
	unsigned long long unk40;
	unsigned long long unk48;
	unsigned long long unk50;
	unsigned long long unk58;
	unsigned long long unk60;
};

struct MediaImageBuffer
{
	MediaImageBuffer() : unk00(0), unk08(0), unk10(0) {}
	~MediaImageBuffer();

	unsigned long long unk00;
	unsigned long long unk08;
	unsigned long long unk10;
};

struct MediaImageData
{
	MediaImageData(const MediaImageData& a_other) : kBuffer(), unk18(0) { bnet_impl_FixedVector_operator_assign_MediaImageFile_3_1_2(a_other); }
	~MediaImageData();
	MediaImageData& bnet_impl_FixedVector_operator_assign_MediaImageFile_3_1_2(const MediaImageData& a_other);

	MediaImageBuffer kBuffer;
	unsigned long long unk18;
};

struct MediaImage
{
	MediaImage(MediaImage&& a_other) :
		unk00(static_cast<LocalFixedString&&>(a_other.unk00)),
		unk68(a_other.unk68)
	{
	}
	~MediaImage();

	LocalFixedString unk00;
	MediaImageData unk68;
	unsigned long long unk88;
	unsigned long long unk90;
	unsigned long long unk98;
	unsigned long long unkA0;
	unsigned long long unkA8;
	unsigned long long unkB0;
	unsigned long long unkB8;
	unsigned long long unkC0;
	unsigned long long unkC8;
	unsigned long long unkD0;
	unsigned long long unkD8;
	unsigned long long unkE0;
	unsigned long long unkE8;
	unsigned long long unkF0;
	unsigned long long unkF8;
	unsigned long long unk100;
	unsigned long long unk108;
	unsigned long long unk110;
	unsigned long long unk118;
	unsigned long long unk120;
	unsigned long long unk128;
	unsigned long long unk130;
	unsigned long long unk138;
	unsigned long long unk140;
	unsigned long long unk148;
	unsigned long long unk150;
	unsigned long long unk158;
	unsigned long long unk160;
	unsigned long long unk168;
	unsigned long long unk170;
	unsigned long long unk178;
	unsigned long long unk180;
	unsigned long long unk188;
	unsigned long long unk190;
	unsigned long long unk198;
	unsigned long long unk1A0;
	unsigned long long unk1A8;
	unsigned long long unk1B0;
	unsigned long long unk1B8;
	unsigned long long unk1C0;
	unsigned long long unk1C8;
	unsigned long long unk1D0;
	unsigned long long unk1D8;
	unsigned long long unk1E0;
	unsigned long long unk1E8;
	unsigned long long unk1F0;
	unsigned long long unk1F8;
	unsigned long long unk200;
	unsigned long long unk208;
	unsigned long long unk210;
	unsigned long long unk218;
	unsigned long long unk220;
	unsigned long long unk228;
	unsigned long long unk230;
	unsigned long long unk238;
	unsigned long long unk240;
	unsigned long long unk248;
	unsigned long long unk250;
	unsigned long long unk258;
	unsigned long long unk260;
	unsigned long long unk268;
	unsigned long long unk270;
	unsigned long long unk278;
	unsigned long long unk280;
	unsigned long long unk288;
	unsigned long long unk290;
	unsigned long long unk298;
	unsigned long long unk2A0;
	unsigned long long unk2A8;
	unsigned long long unk2B0;
	unsigned long long unk2B8;
	unsigned long long unk2C0;
	unsigned long long unk2C8;
	unsigned long long unk2D0;
	unsigned long long unk2D8;
	unsigned long long unk2E0;
	unsigned long long unk2E8;
	unsigned long long unk2F0;
	unsigned long long unk2F8;
	unsigned long long unk300;
	unsigned long long unk308;
	unsigned long long unk310;
	unsigned long long unk318;
	unsigned long long unk320;
	unsigned long long unk328;
	unsigned long long unk330;
	unsigned long long unk338;
	unsigned long long unk340;
	unsigned long long unk348;
	unsigned long long unk350;
	unsigned long long unk358;
	unsigned long long unk360;
	unsigned long long unk368;
	unsigned long long unk370;
	unsigned long long unk378;
	unsigned long long unk380;
	unsigned long long unk388;
	unsigned long long unk390;
	unsigned long long unk398;
	unsigned long long unk3A0;
	unsigned long long unk3A8;
	unsigned long long unk3B0;
	unsigned long long unk3B8;
	unsigned long long unk3C0;
	unsigned long long unk3C8;
	unsigned long long unk3D0;
	unsigned long long unk3D8;
	unsigned long long unk3E0;
	unsigned long long unk3E8;
	unsigned long long unk3F0;
	unsigned long long unk3F8;
	unsigned long long unk400;
	unsigned long long unk408;
	unsigned long long unk410;
	unsigned long long unk418;
	unsigned long long unk420;
	unsigned long long unk428;
	unsigned long long unk430;
	unsigned long long unk438;
	unsigned long long unk440;
	unsigned long long unk448;
	unsigned long long unk450;
	unsigned long long unk458;
	unsigned long long unk460;
	unsigned long long unk468;
	unsigned long long unk470;
	unsigned long long unk478;
	unsigned long long unk480;
	unsigned long long unk488;
	unsigned long long unk490;
	unsigned long long unk498;
	unsigned long long unk4A0;
	unsigned long long unk4A8;
	unsigned long long unk4B0;
	unsigned long long unk4B8;
	unsigned long long unk4C0;
	unsigned long long unk4C8;
	unsigned long long unk4D0;
	unsigned long long unk4D8;
	unsigned long long unk4E0;
	unsigned long long unk4E8;
};

extern void bnet_MediaImage_dtor(MediaImage*);

struct MoveIterator
{
	MediaImage* m_current;
	MediaImage& operator*() const { return *m_current; }
	MoveIterator& operator++() { ++m_current; return *this; }
	bool operator!=(const MoveIterator& a_other) const { return m_current != a_other.m_current; }
};

MediaImage* std_Uninit_copy_MediaImage(MoveIterator first, MoveIterator last, MediaImage* output, void* a_alloc)
{
	MediaImage* next = output;
	try {
		for (; first != last; ++output, ++first)
			new (output) MediaImage(static_cast<MediaImage&&>(*first));
	} catch (...) {
		for (; next != output; ++next)
			if (next) bnet_MediaImage_dtor(next);
		throw;
	}
	return output;
}
}   // namespace ns_std_Uninit_copy_MediaImage

// @f4 0x1426a6500
namespace ns_std_Uninit_copy_move_iterator_MediaImageFile {
// src: reasoned name (VS2012 std::_Uninit_copy through std::move_iterator, i.e. an uninitialized move, for a 0x178-byte
// Bethesda.net record): move-constructs [first, last) into raw storage at dest while a vector grows; on an exception it
// destroys what it built and rethrows.

// Bethesda.net fixed-capacity string (0x150 bytes); its move constructor is not inlined in the game.
struct FixedString
{
    FixedString(FixedString&& other);
    ~FixedString();

    char* m_begin;        // 00
    char* m_end;          // 08
    char* m_capacity;     // 10
    size_t m_length;      // 18
    char m_local[0x130];  // 20
};

// The record: a string followed by plain values (layout from the member-wise move).
struct Elem
{
    Elem(Elem&& other)
        : m_name(static_cast<FixedString&&>(other.m_name)),
          m_type(other.m_type),
          m_value(other.m_value),
          m_flags(other.m_flags),
          m_data(other.m_data),
          m_extra(other.m_extra)
    {
    }

    FixedString m_name;   // 000
    int m_type;                     // 150
    void* m_value;                  // 158
    int m_flags;                    // 160
    void* m_data;                   // 168
    void* m_extra;                  // 170
};

extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* p);   // the Bethesda.net free function

namespace bnet
{
namespace _impl
{
    // src: RTTI (bnet::_impl::StdAllocator<T>, reduced)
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
        void deallocate(T* p, size_t) { bnet_impl_detail_ToValue_ctor_helper(p); }
        void destroy(T* p) { extern void std_Wrap_alloc_destroy_MediaImageFile(void*, void*); std_Wrap_alloc_destroy_MediaImageFile(this, p); }
    };
}
}

typedef std::move_iterator<Elem*> MoveIt;
typedef std::_Wrap_alloc<bnet::_impl::StdAllocator<Elem> > ElemAlloc;

Elem* UninitMove(MoveIt _First, MoveIt _Last, Elem* _Dest, ElemAlloc& _Al,
                              std::_Nonscalar_ptr_iterator_tag)
{
    Elem* _Next = _Dest;
    try
    {
        for (; _First != _Last; ++_Dest, ++_First)
            _Al.construct(_Dest, *_First);
    }
    catch (...)
    {
        for (; _Next != _Dest; ++_Next)
            _Al.destroy(_Next);
        throw;
    }
    return _Dest;
}
}   // namespace ns_std_Uninit_copy_move_iterator_MediaImageFile

// @f4 0x1426a65c0
namespace ns_std_Uninit_copy_MediaLink {
struct LocalFixedString
{
	LocalFixedString(LocalFixedString&& a_other);
	~LocalFixedString();

	unsigned long long unk00;
	unsigned long long unk08;
	unsigned long long unk10;
	unsigned long long unk18;
	unsigned long long unk20;
	unsigned long long unk28;
	unsigned long long unk30;
	unsigned long long unk38;
	unsigned long long unk40;
	unsigned long long unk48;
	unsigned long long unk50;
	unsigned long long unk58;
	unsigned long long unk60;
};

struct FixedString
{
	FixedString(FixedString&& a_other);
	~FixedString();

	unsigned long long unk00;
	unsigned long long unk08;
	unsigned long long unk10;
	unsigned long long unk18;
	unsigned long long unk20;
	unsigned long long unk28;
	unsigned long long unk30;
	unsigned long long unk38;
	unsigned long long unk40;
	unsigned long long unk48;
	unsigned long long unk50;
	unsigned long long unk58;
	unsigned long long unk60;
	unsigned long long unk68;
	unsigned long long unk70;
	unsigned long long unk78;
	unsigned long long unk80;
	unsigned long long unk88;
	unsigned long long unk90;
	unsigned long long unk98;
	unsigned long long unkA0;
	unsigned long long unkA8;
	unsigned long long unkB0;
	unsigned long long unkB8;
	unsigned long long unkC0;
	unsigned long long unkC8;
	unsigned long long unkD0;
	unsigned long long unkD8;
	unsigned long long unkE0;
	unsigned long long unkE8;
	unsigned long long unkF0;
	unsigned long long unkF8;
	unsigned long long unk100;
	unsigned long long unk108;
	unsigned long long unk110;
	unsigned long long unk118;
	unsigned long long unk120;
	unsigned long long unk128;
	unsigned long long unk130;
	unsigned long long unk138;
	unsigned long long unk140;
	unsigned long long unk148;
};

struct Value
{
	Value(Value&& a_other) :
		unk00(std::move(a_other.unk00))
	{
	}

	FixedString unk00;
};

struct Record
{
	Record(Record&& a_other);

	LocalFixedString unk00;
	unsigned int unk68;
	Value unk70;
};

Record::Record(Record&& a_other) :
	unk00(std::move(a_other.unk00)),
	unk68(a_other.unk68),
	unk70(std::move(a_other.unk70))
{
}

struct Allocator
{
};

extern void std_Wrap_alloc_destroy_MediaLink(Allocator* a_alloc, Record* a_record);

struct MoveIterator
{
	Record* m_current;
	Record& operator*() const { return *m_current; }
	MoveIterator& operator++() { ++m_current; return *this; }
	bool operator!=(const MoveIterator& a_other) const { return m_current != a_other.m_current; }
};

Record* std_Uninit_copy_MediaLink(MoveIterator first, MoveIterator last, Record* output, Allocator& a_alloc)
{
	Record* next = output;
	try {
		for (; first != last; ++output, ++first)
			new (output) Record(static_cast<Record&&>(*first));
	} catch (...) {
		for (; next != output; ++next)
			std_Wrap_alloc_destroy_MediaLink(&a_alloc, next);
		throw;
	}
	return output;
}
}   // namespace ns_std_Uninit_copy_MediaLink

// @f4 0x1426a6650
namespace ns_std_Uninit_copy_move_iterator_VCCS_Price {
// Uninitialized copy of RequestRecord elements from an iterator range with exception rollback.

class RequestRecord
{
public:
    RequestRecord(const RequestRecord& other);
    uint8_t data[0x710];
};

extern void bnet_VCCS_Price_dtor(RequestRecord* record);

struct RequestRecordIter
{
    RequestRecord* ptr;
    bool operator!=(const RequestRecordIter& other) const { return ptr != other.ptr; }
    RequestRecordIter& operator++() { ++ptr; return *this; }
    RequestRecord& operator*() const { return *ptr; }
};

RequestRecord* std_Uninit_copy_move_iterator_VCCS_Price(
    RequestRecordIter first,
    RequestRecordIter last,
    RequestRecord* dest,
    void* alloc)
{
    (void)alloc;
    RequestRecord* next = dest;
    try
    {
        for (; first != last; ++dest, ++first)
        {
            ::new (dest) RequestRecord(*first);
        }
    }
    catch (...)
    {
        for (; next != dest; ++next)
        {
            if (next)
                bnet_VCCS_Price_dtor(next);
        }
        throw;
    }
    return dest;
}
}   // namespace ns_std_Uninit_copy_move_iterator_VCCS_Price

// @f4 0x1426a66c0
namespace ns_std_Uninit_copy_UgcReleaseNote {
// src: PDB 1.10.155
namespace bnet
{
    struct UgcReleaseNote
    {
        UgcReleaseNote(UgcReleaseNote& other);
        ~UgcReleaseNote();

        // Only the element size is needed for iteration.
        std::aligned_storage<0x330, 8>::type storage;
    };

    namespace _impl
    {
        template <class T> class StdAllocator;
    }
}

// src: PDB 1.10.155
typedef std::move_iterator<std::vector<bnet::UgcReleaseNote>::iterator> ReleaseNoteMoveIterator;
typedef std::_Wrap_alloc<bnet::_impl::StdAllocator<bnet::UgcReleaseNote> > ReleaseNoteAllocator;

// src: reasoned from destruction of the successfully constructed range
void bnet_UgcReleaseNote_dtor(bnet::UgcReleaseNote* note);

// src: PDB 1.10.155 - std::_Uninit_copy
bnet::UgcReleaseNote* std_Uninit_copy_UgcReleaseNote(ReleaseNoteMoveIterator first, ReleaseNoteMoveIterator last,
    bnet::UgcReleaseNote* output, ReleaseNoteAllocator&, std::_Nonscalar_ptr_iterator_tag)
{
    bnet::UgcReleaseNote* next = output;
    try {
        for (; first != last; ++output, ++first)
            new (output) bnet::UgcReleaseNote(*first.base());
    } catch (...) {
        for (; next != output; ++next) {
            if (next)
                bnet_UgcReleaseNote_dtor(next);
        }
        throw;
    }
    return output;
}
}   // namespace ns_std_Uninit_copy_UgcReleaseNote

// @f4 0x1426a6730
namespace ns_std_Uninit_copy_move_iterator_Platform {
// vector<unsigned int> const iterator (pointer wrapper, passed by value)
struct UIntIterator
{
    uint32_t* ptr;
    const uint32_t& operator*() const { return *ptr; }
    UIntIterator& operator++() { ++ptr; return *this; }
    bool operator!=(const UIntIterator& right) const { return ptr != right.ptr; }
};
struct UIntAllocator
{
    void construct(uint32_t* p, const uint32_t& v) { ::new (p) uint32_t(v); }
    void destroy(uint32_t*) {}
};

// std::_Uninit_copy-style copy into raw storage
uint32_t* std_Uninit_copy_move_iterator_Platform(UIntIterator first, UIntIterator last, uint32_t* dest, UIntAllocator& al)
{
    uint32_t* next = dest;
    try {
        for (; first != last; ++dest, ++first)
            al.construct(dest, *first);
    } catch (...) {
        for (; next != dest; ++next)
            al.destroy(next);
        throw;
    }
    return dest;
}
}   // namespace ns_std_Uninit_copy_move_iterator_Platform

// @f4 0x1426a6770
namespace ns_std_Uninit_move_MediaImage {
// Move-constructs a range of 0x4f0-byte entries (a fixed string and a four-word container, rest left
// untouched) into uninitialised storage (uninitialized move), destroying the already built entries
// if a constructor throws. Returns the end of the destination.
// src: reasoned: LocalFixedString (move ctor named in the map), Container with its member bnet_impl_FixedVector_operator_assign_MediaImageFile_3_1_2 (the unnamed move helper), Entry, std_Uninit_move_MediaImage
struct LocalFixedString {
    __int64 data[13];
    LocalFixedString(LocalFixedString&& o);
    ~LocalFixedString();
};
struct Inner {
    __int64 w0, w1, w2;
    Inner() : w0(0), w1(0), w2(0) {}
    ~Inner();
};
struct Container {
    Inner inner;
    __int64 w3;

    Container(Container&& o) : w3(0) { bnet_impl_FixedVector_operator_assign_MediaImageFile_3_1_2(o); }
    void bnet_impl_FixedVector_operator_assign_MediaImageFile_3_1_2(Container& o);
};
struct Entry {
    LocalFixedString s;
    Container c;
    __int64 rest[0x468 / 8];
    Entry(Entry&& o) : s(static_cast<LocalFixedString&&>(o.s)), c(static_cast<Container&&>(o.c)) {}
};
extern void bnet_MediaImage_dtor(Entry* p);
struct Alloc { void destroy(Entry* p) { if (p) bnet_MediaImage_dtor(p); } };
inline void construct(Entry* where, Entry&& v) { new (where) Entry(static_cast<Entry&&>(v)); }

Entry* std_Uninit_move_MediaImage(Entry* first, Entry* last, Entry* dest, Alloc& al)
{
    Entry* next = dest;
    try {
        for (; first != last; ++dest, ++first)
            construct(dest, static_cast<Entry&&>(*first));
    } catch (...) {
        for (; next != dest; ++next)
            al.destroy(next);
        throw;
    }
    return dest;
}
}   // namespace ns_std_Uninit_move_MediaImage

// @f4 0x1426a6810
namespace ns_std_Uninit_move_MediaImageFile {
// src: reasoned from the fixed string move constructor and storage size
struct FixedString {
    __int64 data[42];
    FixedString(FixedString&& other);
    ~FixedString();
};

// src: PDB 1.10.155
namespace bnet {
    class MediaImageFile {
    public:
        MediaImageFile(MediaImageFile&& other)
            : name(std::move(other.name)), a(other.a), b(other.b), c(other.c),
              d(other.d), e(other.e) {}

        FixedString name;
        int a;
        __int64 b;
        int c;
        __int64 d;
        __int64 e;
    };

    namespace _impl {
        template<class T> class StdAllocator;
        void std_Wrap_alloc_destroy_MediaImageFile(StdAllocator<MediaImageFile>* alloc, MediaImageFile* image);

        template<class T>
        class StdAllocator : public std::allocator<T> {
        public:
            void destroy(T* image) { std_Wrap_alloc_destroy_MediaImageFile(this, image); }
        };
    }
}

// src: PDB 1.10.155
typedef bnet::MediaImageFile Image;
typedef bnet::_impl::StdAllocator<Image> ImageAllocator;

// src: PDB 1.10.155
// std::_Uninit_move for bnet::MediaImageFile
Image* std_Uninit_move_MediaImageFile(Image* first, Image* last, Image* dest,
                     std::_Wrap_alloc<ImageAllocator>& alloc, Image*,
                     std::_Nonscalar_ptr_iterator_tag)
{
    Image* next = dest;
    try {
        for (; first != last; ++dest, ++first)
            alloc.construct(dest, std::move(*first));
    } catch (...) {
        for (; next != dest; ++next)
            alloc.destroy(next);
        throw;
    }
    return dest;
}
}   // namespace ns_std_Uninit_move_MediaImageFile

// @f4 0x1426a68c0
namespace ns_std_Uninit_move_MediaLink {
// Move-constructs a range of entries (a string, an int and a second string) into uninitialised
// storage (uninitialized move), destroying the already built entries if a constructor throws.
// Returns the end of the destination.
// src: reasoned: LocalFixedString and FixedString (move ctors named in the map), Entry, Alloc, std_Uninit_move_MediaLink
struct LocalFixedString {
    __int64 data[13];
    LocalFixedString(LocalFixedString&& o);
    ~LocalFixedString();
};
struct FixedString {
    __int64 data[42];
    FixedString(FixedString&& o);
    ~FixedString();
};
struct Moved : FixedString {
    Moved(Moved&& o) : FixedString(static_cast<FixedString&&>(o)) {}
};
struct Entry {
    LocalFixedString a;
    int n;
    Moved b;
    Entry(Entry&& o) : a(static_cast<LocalFixedString&&>(o.a)), n(o.n), b(static_cast<Moved&&>(o.b)) {}
};
extern void std_Wrap_alloc_destroy_MediaLink(void* alloc, Entry* p);
struct Alloc { void destroy(Entry* p) { std_Wrap_alloc_destroy_MediaLink(this, p); } };
inline void construct(Entry* where, Entry&& v) { new (where) Entry(static_cast<Entry&&>(v)); }

Entry* std_Uninit_move_MediaLink(Entry* first, Entry* last, Entry* dest, Alloc& al)
{
    Entry* next = dest;
    try {
        for (; first != last; ++dest, ++first)
            construct(dest, static_cast<Entry&&>(*first));
    } catch (...) {
        for (; next != dest; ++next)
            al.destroy(next);
        throw;
    }
    return dest;
}
}   // namespace ns_std_Uninit_move_MediaLink

// @f4 0x1426a6940
namespace ns_std_Uninit_move_Price {
// Uninitialized copy of RequestRecord elements with exception rollback via bnet_VCCS_Price_dtor.

class RequestRecord
{
public:
    RequestRecord(const RequestRecord& other);
    char data[0x710];
};

extern void bnet_VCCS_Price_dtor(RequestRecord* record);

RequestRecord* std_Uninit_move_Price(RequestRecord* first, RequestRecord* last, RequestRecord* dest)
{
    RequestRecord* next = dest;
    try
    {
        for (; first != last; ++dest, ++first)
            ::new (dest) RequestRecord(*first);
    }
    catch (...)
    {
        for (; next != dest; ++next)
            if (next)
                bnet_VCCS_Price_dtor(next);
        throw;
    }
    return dest;
}
}   // namespace ns_std_Uninit_move_Price

// @f4 0x1426a69a0
namespace ns_std_Uninit_move_UgcAuthor {
// Move-constructs a range of fixed-size strings into uninitialized storage (uninitialized move),
// destroying the already built strings if a constructor throws. Returns the end of the destination.
// src: FixedString move ctor in shared symbol map; reasoned: std_Uninit_move_UgcAuthor
struct FixedString {
    __int64 data[9];
    FixedString(FixedString&& o);
    ~FixedString();
};
typedef FixedString Str;
void std_Wrap_alloc_destroy_UgcAuthor(void* al, Str* p);
inline void construct(Str* where, Str&& v) { ::new (where) Str(static_cast<Str&&>(v)); }

Str* std_Uninit_move_UgcAuthor(Str* first, Str* last, Str* dest, void* al)
{
    Str* next = dest;
    try {
        for (; first != last; ++dest, ++first)
            construct(dest, static_cast<Str&&>(*first));
    } catch (...) {
        for (; next != dest; ++next)
            std_Wrap_alloc_destroy_UgcAuthor(al, next);
        throw;
    }
    return dest;
}
}   // namespace ns_std_Uninit_move_UgcAuthor

// @f4 0x1426a6a00
namespace ns_std_Uninit_move_UgcComment {
// Uninitialized move of 0x4a0-byte elements with exception rollback via bnet_UgcComment_dtor.
// src: reasoned name

struct Elem;
extern void bnet_UgcComment_ctor(Elem* dst, Elem* src);
extern void bnet_UgcComment_dtor(Elem* p);

struct Elem
{
    uint8_t unk00[0x4a0];
    Elem(Elem& other) { bnet_UgcComment_ctor(this, &other); }
};

struct Alloc
{
    void destroy(Elem* p)
    {
        if (p)
            bnet_UgcComment_dtor(p);
    }
};

Elem* UninitMove(Elem* first, Elem* last, Elem* dest, Alloc& alloc)
{
    Elem* next = dest;
    try
    {
        for (; first != last; ++dest, ++first)
        {
            new (dest) Elem(*first);
        }
    }
    catch (...)
    {
        for (; next != dest; ++next)
        {
            alloc.destroy(next);
        }
        throw;
    }
    return dest;
}
}   // namespace ns_std_Uninit_move_UgcComment

// @f4 0x1426a6a60
namespace ns_std_Uninit_move_UgcContent {
// src: PDB 1.10.155

struct Elem {
    uint8_t unk00[0xbfe0];
    __forceinline Elem(Elem& o);
    ~Elem();
};
void bnet_UgcContent_ctor_2(Elem* dst, Elem* src);
inline Elem::Elem(Elem& o) { bnet_UgcContent_ctor_2(this, &o); }

// src: exception rollback destroys a constructed element only when its slot is non-null.
void DestroyElement_bnet_UgcContent_dtor(Elem* element);

struct Alloc {
    void destroy(Elem* p) { if (p) DestroyElement_bnet_UgcContent_dtor(p); }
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
}   // namespace ns_std_Uninit_move_UgcContent

// @f4 0x1426a6ac0
namespace ns_std_Uninit_move_UgcNotification {
// src: PDB 1.10.155
// std::_Uninit_move for bnet::UgcNotification.
// src: Fixed string move constructors from the shared map, member order inferred from construction.
namespace bnet { namespace _impl {
template <class T> class StdAllocator { };
namespace _detail {
template <class C, int N, bool A, bool B, class Al> class FixedString {
public:
    __int64 data[((N == 256) ? 0x120 : 0x30) / 8];
    FixedString(FixedString&& o);
    ~FixedString();
};
}
template <int N, bool A, bool B, class Al> class FixedString {
public:
    __int64 data[0x38 / 8];
    FixedString(FixedString&& o);
    ~FixedString();
};
} }
struct FixedStringCopy {
    __int64 data[6];
    FixedStringCopy(FixedStringCopy&& o);
    ~FixedStringCopy();
};
struct LocalFixedString {
    __int64 data[9];
    LocalFixedString(LocalFixedString&& o);
    ~LocalFixedString();
};
typedef bnet::_impl::FixedString<20, true, true, bnet::_impl::StdAllocator<char> > S20;
typedef bnet::_impl::_detail::FixedString<char, 256, true, true, bnet::_impl::StdAllocator<char> > S256;
typedef bnet::_impl::_detail::FixedString<char, 10, true, true, bnet::_impl::StdAllocator<char> > S10;
template <class B> struct Moved : B {
    Moved(Moved&& o) : B(static_cast<B&&>(o)) {}
};
namespace bnet {
class UgcNotification {
public:
    FixedStringCopy a;
    Moved<S20> b;
    Moved<S256> c;
    Moved<LocalFixedString> d;
    Moved<S10> e;
    UgcNotification(UgcNotification&& o)
        : a(static_cast<FixedStringCopy&&>(o.a)),
          b(static_cast<Moved<S20>&&>(o.b)),
          c(static_cast<Moved<S256>&&>(o.c)),
          d(static_cast<Moved<LocalFixedString>&&>(o.d)),
          e(static_cast<Moved<S10>&&>(o.e)) {}
};
}
using bnet::UgcNotification;
// src: reasoned from the destruction of each completed notification during unwinding.
void bnet_UgcNotification_dtor(UgcNotification* notification);

namespace std {
template <class Alloc> struct _Wrap_alloc;
struct _Nonscalar_ptr_iterator_tag {};

// src: PDB 1.10.155
template <class Input, class Output, class Alloc, class Value>
Output _Uninit_move(Input first, Input last, Output dest, _Wrap_alloc<Alloc>&,
                    Value*, _Nonscalar_ptr_iterator_tag)
{
    Output next = dest;
    try {
        for (; first != last; ++dest, ++first)
            ::new (dest) Value(static_cast<Value&&>(*first));
    } catch (...) {
        for (; next != dest; ++next) {
            if (next)
                bnet_UgcNotification_dtor(next);
        }
        throw;
    }
    return dest;
}

template UgcNotification* _Uninit_move(
    UgcNotification*, UgcNotification*, UgcNotification*,
    _Wrap_alloc<bnet::_impl::StdAllocator<UgcNotification> >&,
    UgcNotification*, _Nonscalar_ptr_iterator_tag);
}
}   // namespace ns_std_Uninit_move_UgcNotification

// @f4 0x1426a6b70
namespace ns_std_Uninit_move_UgcReleaseNote {
// Uninitialized move of 0x330-byte elements with exception rollback via bnet_UgcReleaseNote_dtor.
// src: reasoned name

struct Elem;
extern void bnet_UgcReleaseNote_ctor(Elem* dst, Elem* src);
extern void bnet_UgcReleaseNote_dtor(Elem* p);

struct Elem
{
    uint8_t unk00[0x330];
    Elem(Elem& other) { bnet_UgcReleaseNote_ctor(this, &other); }
};

struct Alloc
{
    void destroy(Elem* p)
    {
        if (p)
            bnet_UgcReleaseNote_dtor(p);
    }
};

Elem* UninitMove(Elem* first, Elem* last, Elem* dest, Alloc& alloc)
{
    Elem* next = dest;
    try
    {
        for (; first != last; ++dest, ++first)
        {
            ::new (dest) Elem(*first);
        }
    }
    catch (...)
    {
        for (; next != dest; ++next)
        {
            alloc.destroy(next);
        }
        throw;
    }
    return dest;
}
}   // namespace ns_std_Uninit_move_UgcReleaseNote

// @f4 0x1426a6bd0
namespace ns_std_Uninitialized_copy_bnet_MediaImageFile {
struct Tag
{
};
void std_Uninit_copy_MediaImageFile_Nonscalar_ptr_iterator_tag(void* apA, void* apB, void* apC, void* apD, Tag aTag);

void std_Uninitialized_copy_bnet_MediaImageFile(void* apA, void* apB, void* apC, void* apD)
{
	Tag kTag;
	std_Uninit_copy_MediaImageFile_Nonscalar_ptr_iterator_tag(apA, apB, apC, apD, kTag);
}
}   // namespace ns_std_Uninitialized_copy_bnet_MediaImageFile

// @f4 0x1426a6bf0
namespace ns_std_Uninitialized_copy_FixedString_10 {
struct Tag
{
};
void std_Uninit_copy_FixedString_10(void* apA, void* apB, void* apC, void* apD, Tag aTag);

void std_Uninitialized_copy_FixedString_10(void* apA, void* apB, void* apC, void* apD)
{
	Tag kTag;
	std_Uninit_copy_FixedString_10(apA, apB, apC, apD, kTag);
}
}   // namespace ns_std_Uninitialized_copy_FixedString_10

// @f4 0x1426a6c10
namespace ns_std_Uninitialized_copy_FixedString_64 {
struct Tag
{
};
void std_Uninit_copy_FixedString_64(void* apA, void* apB, void* apC, void* apD, Tag aTag);

void std_Uninitialized_copy_FixedString_64(void* apA, void* apB, void* apC, void* apD)
{
	Tag kTag;
	std_Uninit_copy_FixedString_64(apA, apB, apC, apD, kTag);
}
}   // namespace ns_std_Uninitialized_copy_FixedString_64

// @f4 0x1426a6c30
namespace ns_std_Uninitialized_copy_FixedString_128 {
struct Tag
{
};
void std_Uninit_copy_FixedString_128(void* apA, void* apB, void* apC, void* apD, Tag aTag);

void std_Uninitialized_copy_FixedString_128(void* apA, void* apB, void* apC, void* apD)
{
	Tag kTag;
	std_Uninit_copy_FixedString_128(apA, apB, apC, apD, kTag);
}
}   // namespace ns_std_Uninitialized_copy_FixedString_128

// @f4 0x1426a6c50
namespace ns_std_Uninitialized_copy_MediaImage {
struct Tag
{
};
void std_Uninit_copy_MediaImage(void* apA, void* apB, void* apC, void* apD, Tag aTag);

void std_Uninitialized_copy_MediaImage(void* apA, void* apB, void* apC, void* apD)
{
	Tag kTag;
	std_Uninit_copy_MediaImage(apA, apB, apC, apD, kTag);
}
}   // namespace ns_std_Uninitialized_copy_MediaImage

// @f4 0x1426a6c70
namespace ns_std_Uninitialized_copy_move_iterator_MediaImageFile {
struct Tag
{
};
void std_Uninit_copy_move_iterator_MediaImageFile(void* apA, void* apB, void* apC, void* apD, Tag aTag);

void std_Uninitialized_copy_move_iterator_MediaImageFile(void* apA, void* apB, void* apC, void* apD)
{
	Tag kTag;
	std_Uninit_copy_move_iterator_MediaImageFile(apA, apB, apC, apD, kTag);
}
}   // namespace ns_std_Uninitialized_copy_move_iterator_MediaImageFile

// @f4 0x1426a6c90
namespace ns_std_Uninitialized_copy_MediaLink {
struct Tag
{
};
void std_Uninit_copy_MediaLink(void* apA, void* apB, void* apC, void* apD, Tag aTag);

void std_Uninitialized_copy_MediaLink(void* apA, void* apB, void* apC, void* apD)
{
	Tag kTag;
	std_Uninit_copy_MediaLink(apA, apB, apC, apD, kTag);
}
}   // namespace ns_std_Uninitialized_copy_MediaLink

// @f4 0x1426a6cb0
namespace ns_std_Uninitialized_copy_move_iterator_VCCS_Price {
struct Tag
{
};
void std_Uninit_copy_move_iterator_VCCS_Price(void* apA, void* apB, void* apC, void* apD, Tag aTag);

void std_Uninitialized_copy_move_iterator_VCCS_Price(void* apA, void* apB, void* apC, void* apD)
{
	Tag kTag;
	std_Uninit_copy_move_iterator_VCCS_Price(apA, apB, apC, apD, kTag);
}
}   // namespace ns_std_Uninitialized_copy_move_iterator_VCCS_Price

// @f4 0x1426a6cd0
namespace ns_std_Uninitialized_copy_UgcReleaseNote {
struct Tag
{
};
void std_Uninit_copy_UgcReleaseNote(void* apA, void* apB, void* apC, void* apD, Tag aTag);

void std_Uninitialized_copy_UgcReleaseNote(void* apA, void* apB, void* apC, void* apD)
{
	Tag kTag;
	std_Uninit_copy_UgcReleaseNote(apA, apB, apC, apD, kTag);
}
}   // namespace ns_std_Uninitialized_copy_UgcReleaseNote

// @f4 0x1426a6cf0
namespace ns_std_Uninitialized_copy_move_iterator_Platform {
struct Tag
{
};
void std_Uninit_copy_move_iterator_Platform(void* apA, void* apB, void* apC, void* apD, Tag aTag);

void std_Uninitialized_copy_move_iterator_Platform(void* apA, void* apB, void* apC, void* apD)
{
	Tag kTag;
	std_Uninit_copy_move_iterator_Platform(apA, apB, apC, apD, kTag);
}
}   // namespace ns_std_Uninitialized_copy_move_iterator_Platform

// @f4 0x1426a6d10
namespace ns_std_Uninitialized_move_MediaImage {
// std_Uninitialized_move_MediaImage: passes its four arguments on to std_Uninit_move_MediaImage with a null fifth argument and an empty tag object
// (passed by value, which is why the call is not a tail jump).
// src: reasoned (name unknown)

struct Tag {
};

void std_Uninit_move_MediaImage(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, void* a_extra, Tag a_tag);

void std_Uninitialized_move_MediaImage(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4)
{
    Tag tag;
    std_Uninit_move_MediaImage(a_arg1, a_arg2, a_arg3, a_arg4, 0, tag);
}
}   // namespace ns_std_Uninitialized_move_MediaImage

// @f4 0x1426a6d30
namespace ns_std_Uninitialized_move_MediaImageFile {
// std_Uninitialized_move_MediaImageFile: passes its four arguments on to std_Uninit_move_MediaImageFile with a null fifth argument and an empty tag object
// (passed by value, which is why the call is not a tail jump).
// src: reasoned (name unknown)

struct Tag {
};

void std_Uninit_move_MediaImageFile(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, void* a_extra, Tag a_tag);

void std_Uninitialized_move_MediaImageFile(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4)
{
    Tag tag;
    std_Uninit_move_MediaImageFile(a_arg1, a_arg2, a_arg3, a_arg4, 0, tag);
}
}   // namespace ns_std_Uninitialized_move_MediaImageFile

// @f4 0x1426a6d50
namespace ns_std_Uninitialized_move_MediaLink {
// std_Uninitialized_move_MediaLink: passes its four arguments on to std_Uninit_move_MediaLink with a null fifth argument and an empty tag object
// (passed by value, which is why the call is not a tail jump).
// src: reasoned (name unknown)

struct Tag {
};

void std_Uninit_move_MediaLink(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, void* a_extra, Tag a_tag);

void std_Uninitialized_move_MediaLink(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4)
{
    Tag tag;
    std_Uninit_move_MediaLink(a_arg1, a_arg2, a_arg3, a_arg4, 0, tag);
}
}   // namespace ns_std_Uninitialized_move_MediaLink

// @f4 0x1426a6d70
namespace ns_std_Uninitialized_move_Price {
// std_Uninitialized_move_Price: passes its four arguments on to std_Uninit_move_Price with a null fifth argument and an empty tag object
// (passed by value, which is why the call is not a tail jump).
// src: reasoned (name unknown)

struct Tag {
};

void std_Uninit_move_Price(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, void* a_extra, Tag a_tag);

void std_Uninitialized_move_Price(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4)
{
    Tag tag;
    std_Uninit_move_Price(a_arg1, a_arg2, a_arg3, a_arg4, 0, tag);
}
}   // namespace ns_std_Uninitialized_move_Price

// @f4 0x1426a6d90
namespace ns_std_Uninitialized_move_UgcAuthor {
// std_Uninitialized_move_UgcAuthor: passes its four arguments on to std_Uninit_move_UgcAuthor with a null fifth argument and an empty tag object
// (passed by value, which is why the call is not a tail jump).
// src: reasoned (name unknown)

struct Tag {
};

void std_Uninit_move_UgcAuthor(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, void* a_extra, Tag a_tag);

void std_Uninitialized_move_UgcAuthor(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4)
{
    Tag tag;
    std_Uninit_move_UgcAuthor(a_arg1, a_arg2, a_arg3, a_arg4, 0, tag);
}
}   // namespace ns_std_Uninitialized_move_UgcAuthor

// @f4 0x1426a6db0
namespace ns_std_Uninitialized_move_UgcComment {
// std_Uninitialized_move_UgcComment: passes its four arguments on to std_Uninit_move_UgcComment with a null fifth argument and an empty tag object
// (passed by value, which is why the call is not a tail jump).
// src: reasoned (name unknown)

struct Tag {
};

void std_Uninit_move_UgcComment(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, void* a_extra, Tag a_tag);

void std_Uninitialized_move_UgcComment(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4)
{
    Tag tag;
    std_Uninit_move_UgcComment(a_arg1, a_arg2, a_arg3, a_arg4, 0, tag);
}
}   // namespace ns_std_Uninitialized_move_UgcComment

// @f4 0x1426a6dd0
namespace ns_std_Uninitialized_move_UgcContent {
// std_Uninitialized_move_UgcContent: passes its four arguments on to std_Uninit_move_UgcContent with a null fifth argument and an empty tag object
// (passed by value, which is why the call is not a tail jump).
// src: reasoned (name unknown)

struct Tag {
};

void std_Uninit_move_UgcContent(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, void* a_extra, Tag a_tag);

void std_Uninitialized_move_UgcContent(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4)
{
    Tag tag;
    std_Uninit_move_UgcContent(a_arg1, a_arg2, a_arg3, a_arg4, 0, tag);
}
}   // namespace ns_std_Uninitialized_move_UgcContent

// @f4 0x1426a6df0
namespace ns_std_Uninitialized_move_UgcNotification {
// std_Uninitialized_move_UgcNotification: passes its four arguments on to std_Uninit_move_UgcNotification with a null fifth argument and an empty tag object
// (passed by value, which is why the call is not a tail jump).
// src: reasoned (name unknown)

struct Tag {
};

void std_Uninit_move_UgcNotification(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, void* a_extra, Tag a_tag);

void std_Uninitialized_move_UgcNotification(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4)
{
    Tag tag;
    std_Uninit_move_UgcNotification(a_arg1, a_arg2, a_arg3, a_arg4, 0, tag);
}
}   // namespace ns_std_Uninitialized_move_UgcNotification

// @f4 0x1426a6e10
namespace ns_std_Uninitialized_move_UgcReleaseNote {
// std_Uninitialized_move_UgcReleaseNote: passes its four arguments on to std_Uninit_move_UgcReleaseNote with a null fifth argument and an empty tag object
// (passed by value, which is why the call is not a tail jump).
// src: reasoned (name unknown)

struct Tag {
};

void std_Uninit_move_UgcReleaseNote(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, void* a_extra, Tag a_tag);

void std_Uninitialized_move_UgcReleaseNote(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4)
{
    Tag tag;
    std_Uninit_move_UgcReleaseNote(a_arg1, a_arg2, a_arg3, a_arg4, 0, tag);
}
}   // namespace ns_std_Uninitialized_move_UgcReleaseNote

// @f4 0x1426a6fa0
namespace ns_std_vector_assign_FixedString_10 {
// Empty iterator-category tag, passed by value.
struct ForwardIteratorTag
{
};

// An element of the array (only its address is used here).
struct Element
{
	void* m_first;
	void* m_second;
};

// An iterator over the elements.
struct ElementIterator
{
	const Element* m_ptr;
};

inline ForwardIteratorTag IteratorCategory(const ElementIterator&)
{
	ForwardIteratorTag category;
	return category;
}

// A vector: begin, last and end pointers.
struct ElementVector
{
	Element* m_begin;
	Element* m_last;
	Element* m_end;

	void std_vector_clear_FixedString_10();
	void std_vector_Insert_FixedString_10(Element* a_where, ElementIterator a_first, ElementIterator a_last, ForwardIteratorTag a_category);
	void Insert(Element* a_where, ElementIterator a_first, ElementIterator a_last)
	{
		std_vector_Insert_FixedString_10(a_where, a_first, a_last, IteratorCategory(a_first));
	}
	void std_vector_assign_FixedString_10(ElementIterator a_first, ElementIterator a_last);
};

// Builds the vector from the range [a_first, a_last).
void ElementVector::std_vector_assign_FixedString_10(ElementIterator a_first, ElementIterator a_last)
{
	std_vector_clear_FixedString_10();
	Insert(m_begin, a_first, a_last);
}
}   // namespace ns_std_vector_assign_FixedString_10

// @f4 0x1426a6fe0
namespace ns_std_vector_assign_FixedString_64 {
// Empty iterator-category tag, passed by value.
struct ForwardIteratorTag
{
};

// An element of the array (only its address is used here).
struct Element
{
	void* m_first;
	void* m_second;
};

// An iterator over the elements.
struct ElementIterator
{
	const Element* m_ptr;
};

inline ForwardIteratorTag IteratorCategory(const ElementIterator&)
{
	ForwardIteratorTag category;
	return category;
}

// A vector: begin, last and end pointers.
struct ElementVector
{
	Element* m_begin;
	Element* m_last;
	Element* m_end;

	void std_vector_clear_FixedString_64();
	void std_vector_Insert_FixedString_64(Element* a_where, ElementIterator a_first, ElementIterator a_last, ForwardIteratorTag a_category);
	void Insert(Element* a_where, ElementIterator a_first, ElementIterator a_last)
	{
		std_vector_Insert_FixedString_64(a_where, a_first, a_last, IteratorCategory(a_first));
	}
	void std_vector_assign_FixedString_64(ElementIterator a_first, ElementIterator a_last);
};

// Builds the vector from the range [a_first, a_last).
void ElementVector::std_vector_assign_FixedString_64(ElementIterator a_first, ElementIterator a_last)
{
	std_vector_clear_FixedString_64();
	Insert(m_begin, a_first, a_last);
}
}   // namespace ns_std_vector_assign_FixedString_64

// @f4 0x1426a7020
namespace ns_std_vector_assign_FixedString_128 {
// Empty iterator-category tag, passed by value.
struct ForwardIteratorTag
{
};

// An element of the array (only its address is used here).
struct Element
{
	void* m_first;
	void* m_second;
};

// An iterator over the elements.
struct ElementIterator
{
	const Element* m_ptr;
};

inline ForwardIteratorTag IteratorCategory(const ElementIterator&)
{
	ForwardIteratorTag category;
	return category;
}

// A vector: begin, last and end pointers.
struct ElementVector
{
	Element* m_begin;
	Element* m_last;
	Element* m_end;

	void std_vector_clear_FixedString_128();
	void std_vector_Insert_FixedString_128(Element* a_where, ElementIterator a_first, ElementIterator a_last, ForwardIteratorTag a_category);
	void Insert(Element* a_where, ElementIterator a_first, ElementIterator a_last)
	{
		std_vector_Insert_FixedString_128(a_where, a_first, a_last, IteratorCategory(a_first));
	}
	void std_vector_assign_FixedString_128(ElementIterator a_first, ElementIterator a_last);
};

// Builds the vector from the range [a_first, a_last).
void ElementVector::std_vector_assign_FixedString_128(ElementIterator a_first, ElementIterator a_last)
{
	std_vector_clear_FixedString_128();
	Insert(m_begin, a_first, a_last);
}
}   // namespace ns_std_vector_assign_FixedString_128

// @f4 0x1426a7060
namespace ns_std_vector_assign_MediaImage {
// Stand-in for the collection whose first two words are read as lookup keys.
struct Holder {
    uint64_t m0;
    uint64_t m8;
};

// Stand-in for the word argument: the low byte is a flag, the whole word is a value.
union ArgWord {
    uint64_t word;
    uint8_t flag;
};

extern "C" void std_vector_bnet_MediaImage_bnet_impl_StdAllocator_bnet_MediaImage_erase(Holder* self, uint64_t* out, uint64_t key0, uint64_t key1);
extern "C" void std_vector_Insert_MediaImage(Holder* self, uint64_t key0, uint64_t value, uint64_t upper, uint8_t flag);

// std_vector_assign_MediaImage: real name unknown (accepted FUN_ placeholder).
void std_vector_assign_MediaImage(Holder* self, volatile ArgWord arg2, volatile uint64_t arg3) {
    uint64_t out;
    std_vector_bnet_MediaImage_bnet_impl_StdAllocator_bnet_MediaImage_erase(self, &out, self->m0, self->m8);
    std_vector_Insert_MediaImage(self, self->m0, arg2.word, arg3, arg2.flag);
}
}   // namespace ns_std_vector_assign_MediaImage

// @f4 0x1426a70b0
namespace ns_std_vector_assign_MediaImageFile {
// Empty iterator-category tag, passed by value.
struct ForwardIteratorTag
{
};

// An element of the array (only its address is used here).
struct Element
{
	void* m_first;
	void* m_second;
};

// An iterator over the elements.
struct ElementIterator
{
	const Element* m_ptr;
};

inline ForwardIteratorTag IteratorCategory(const ElementIterator&)
{
	ForwardIteratorTag category;
	return category;
}

// A vector: begin, last and end pointers.
struct ElementVector
{
	Element* m_begin;
	Element* m_last;
	Element* m_end;

	void std_vector_clear_MediaImageFile();
	void std_vector_Insert_MediaImageFile(Element* a_where, ElementIterator a_first, ElementIterator a_last, ForwardIteratorTag a_category);
	void Insert(Element* a_where, ElementIterator a_first, ElementIterator a_last)
	{
		std_vector_Insert_MediaImageFile(a_where, a_first, a_last, IteratorCategory(a_first));
	}
	void std_vector_assign_MediaImageFile(ElementIterator a_first, ElementIterator a_last);
};

// Builds the vector from the range [a_first, a_last).
void ElementVector::std_vector_assign_MediaImageFile(ElementIterator a_first, ElementIterator a_last)
{
	std_vector_clear_MediaImageFile();
	Insert(m_begin, a_first, a_last);
}
}   // namespace ns_std_vector_assign_MediaImageFile

// @f4 0x1426a70f0
namespace ns_std_vector_assign_MediaLink {
struct Elem;
struct RangeOwner { Elem* first; Elem* last; };
void std_vector_bnet_MediaLink_bnet_impl_StdAllocator_bnet_MediaLink_Destroy(void* owner, Elem* first, Elem* last);
void std_vector_Insert_MediaLink(RangeOwner* owner, Elem* first, uintptr_t value, uintptr_t extra, unsigned char tag);
union Value { volatile uintptr_t whole; unsigned char byte; };
void std_vector_assign_MediaLink(RangeOwner* owner, Value value, Value extra)
{
    std_vector_bnet_MediaLink_bnet_impl_StdAllocator_bnet_MediaLink_Destroy(owner, owner->first, owner->last);
    Elem* first = owner->first;
    owner->last = first;
    std_vector_Insert_MediaLink(owner, first, value.whole, extra.whole, value.byte);
}
}   // namespace ns_std_vector_assign_MediaLink

// @f4 0x1426a7140
namespace ns_std_vector_assign_VCCS {
// Stand-in for the collection whose first two words are read as lookup keys.
struct Holder {
    uint64_t m0;
    uint64_t m8;
};

// Stand-in for the word argument: the low byte is a flag, the whole word is a value.
union ArgWord {
    uint64_t word;
    uint8_t flag;
};

extern "C" void std_vector_bnet_VCCS_Price_bnet_impl_StdAllocator_bnet_VCCS_Price_erase(Holder* self, uint64_t* out, uint64_t key0, uint64_t key1);
extern "C" void std_vector_Insert_VCCS(Holder* self, uint64_t key0, uint64_t value, uint64_t upper, uint8_t flag);

// std_vector_assign_VCCS: real name unknown (accepted FUN_ placeholder).
void std_vector_assign_VCCS(Holder* self, volatile ArgWord arg2, volatile uint64_t arg3) {
    uint64_t out;
    std_vector_bnet_VCCS_Price_bnet_impl_StdAllocator_bnet_VCCS_Price_erase(self, &out, self->m0, self->m8);
    std_vector_Insert_VCCS(self, self->m0, arg2.word, arg3, arg2.flag);
}
}   // namespace ns_std_vector_assign_VCCS

// @f4 0x1426a7190
namespace ns_std_vector_assign_UgcReleaseNote {
// Stand-in for the collection whose first two words are read as lookup keys.
struct Holder {
    uint64_t m0;
    uint64_t m8;
};

// Stand-in for the word argument: the low byte is a flag, the whole word is a value.
union ArgWord {
    uint64_t word;
    uint8_t flag;
};

extern "C" void std_vector_erase_UgcReleaseNote(Holder* self, uint64_t* out, uint64_t key0, uint64_t key1);
extern "C" void std_vector_Insert_UgcReleaseNote(Holder* self, uint64_t key0, uint64_t value, uint64_t upper, uint8_t flag);

// std_vector_assign_UgcReleaseNote: real name unknown (accepted FUN_ placeholder).
void std_vector_assign_UgcReleaseNote(Holder* self, volatile ArgWord arg2, volatile uint64_t arg3) {
    uint64_t out;
    std_vector_erase_UgcReleaseNote(self, &out, self->m0, self->m8);
    std_vector_Insert_UgcReleaseNote(self, self->m0, arg2.word, arg3, arg2.flag);
}
}   // namespace ns_std_vector_assign_UgcReleaseNote

// @f4 0x1426a71e0
#pragma push_macro("PRE")
namespace ns_std_vector_assign_Platform_move_iterator {
// src: PC_PDB_2019 0x1426a71e0
// std::vector<bnet::Platform, bnet::_impl::StdAllocator<bnet::Platform> >::assign<move_iterator>
// src: PDB 1.10.155 0x1426a71e0
// Callee 0x1426a44e0 is std::vector<bnet::Platform>::_Insert(..., forward_iterator_tag).
// src: PDB 1.10.155 0x1426a44e0
struct Vec
{
    void* begin;
    void* finish;
    void* end;
};
struct FwdTag
{
};
struct Iter
{
    void* ptr;
};
extern "C" void std_vector_Insert_Platform_move_iterator(Vec*, void*, Iter, Iter, FwdTag);
#define PRE unsigned __int64 raw = *(unsigned __int64*)&first; FwdTag tag = (FwdTag&)raw;
struct Holder { void* p; };
void std_vector_assign_Platform_move_iterator(Vec* self, Iter first, Iter last)
{
    PRE
    Holder h; h.p = self->begin;
    self->finish = h.p;
    std_vector_Insert_Platform_move_iterator(self, h.p, first, last, tag);
}
}   // namespace ns_std_vector_assign_Platform_move_iterator
#pragma pop_macro("PRE")

// @f4 0x1426a7210
namespace ns_std_Wrap_alloc_construct_MediaImage {
// std_Wrap_alloc_construct_MediaImage: allocator construct of a (FixedString, vector) pair by move
struct LocalFixedString
{
    LocalFixedString(LocalFixedString&& arOther);
    ~LocalFixedString();
    char data[0x68];
};

struct VectorVal
{
    VectorVal() : pAlloc(0), pFirst(0), pLast(0) {}
    ~VectorVal();
    void* pAlloc;
    void* pFirst;
    void* pLast;
};

struct Vector : VectorVal
{
    Vector(Vector&& arOther) : pEnd(0)
    {
        bnet_impl_FixedVector_operator_assign_MediaImageFile_3_1_2(arOther);
    }
    void bnet_impl_FixedVector_operator_assign_MediaImageFile_3_1_2(Vector& arOther); // _Assign_rv

    void* pEnd;
};

struct Pair
{
    Pair(Pair&& arOther) : first(std::move(arOther.first)), second(std::move(arOther.second)) {}
    LocalFixedString first;   // +0x00
    Vector second;       // +0x68
};

struct Allocator
{
    void std_Wrap_alloc_construct_MediaImage(Pair* apWhere, Pair&& arValue);
};

void Allocator::std_Wrap_alloc_construct_MediaImage(Pair* apWhere, Pair&& arValue)
{
    ::new (apWhere) Pair(std::move(arValue));
}
}   // namespace ns_std_Wrap_alloc_construct_MediaImage

// @f4 0x1426a7280
namespace ns_std_allocator_traits_construct_MediaImage {
// std_allocator_traits_construct_MediaImage: allocator construct of a (FixedString, vector) pair by move
struct LocalFixedString
{
    LocalFixedString(LocalFixedString&& arOther);
    ~LocalFixedString();
    char data[0x68];
};

struct VectorVal
{
    VectorVal() : pAlloc(0), pFirst(0), pLast(0) {}
    ~VectorVal();
    void* pAlloc;
    void* pFirst;
    void* pLast;
};

struct Vector : VectorVal
{
    Vector(Vector&& arOther) : pEnd(0)
    {
        bnet_impl_FixedVector_operator_assign_MediaImageFile_3_1_2(arOther);
    }
    void bnet_impl_FixedVector_operator_assign_MediaImageFile_3_1_2(Vector& arOther); // _Assign_rv

    void* pEnd;
};

struct Pair
{
    Pair(Pair&& arOther) : first(std::move(arOther.first)), second(std::move(arOther.second)) {}
    LocalFixedString first;   // +0x00
    Vector second;       // +0x68
};

struct Allocator
{
    void std_allocator_traits_construct_MediaImage(Pair* apWhere, Pair&& arValue);
};

void Allocator::std_allocator_traits_construct_MediaImage(Pair* apWhere, Pair&& arValue)
{
    ::new (apWhere) Pair(std::move(arValue));
}
}   // namespace ns_std_allocator_traits_construct_MediaImage

// @f4 0x1426a72f0
namespace ns_std_Wrap_alloc_construct_bnet_MediaImageFile {
// src: PC_PDB_2019 0x1426a72f0 (a std allocator construct<T> instantiation that copy-constructs in place; the PDB gives each one's exact name)
void bnet_MediaImageFile_ctor_2(void *destination, const void *source);

struct Element {
    char storage[1];
    Element(const Element &other) { bnet_MediaImageFile_ctor_2(this, &other); }
};

void std_Wrap_alloc_construct_bnet_MediaImageFile(void *allocator, Element *where, const Element &value)
{
    (void)allocator;
    ::new (where) Element(value);
}
}   // namespace ns_std_Wrap_alloc_construct_bnet_MediaImageFile

// @f4 0x1426a7320
namespace ns_std_allocator_traits_construct_bnet_MediaImageFile {
void bnet_MediaImageFile_ctor_2(void* self, void* arg);

class T
{
public:
    T(void* arg, T* target)
    {
        if (target)
            bnet_MediaImageFile_ctor_2(this, arg);
    }
};

// src: PC_PDB_2019 0x1426a7320
void std_allocator_traits_construct_bnet_MediaImageFile(void* self, T* dst, void* arg)
{
    new (dst) T(arg, dst);
}
}   // namespace ns_std_allocator_traits_construct_bnet_MediaImageFile

// @f4 0x1426a7350
// std_Wrap_alloc_construct_bnet_MediaImageFile_2: placement copy-constructs an object into storage the caller
// provides. The copy constructor is out of line at 0x1426a9840.
struct _bnet_MediaImageFile_ctor
{
    int unk00;

    _bnet_MediaImageFile_ctor(const _bnet_MediaImageFile_ctor& src);
};

void std_Wrap_alloc_construct_bnet_MediaImageFile_2(void* unused, _bnet_MediaImageFile_ctor* dest, const _bnet_MediaImageFile_ctor* src)
{
    new (dest) _bnet_MediaImageFile_ctor(*src);
}

// @f4 0x1426a7380
namespace ns_std_allocator_traits_construct_bnet_MediaImageFile_2 {
// src: PC_PDB_2019 0x1426a7380 (a std allocator construct<T> instantiation that copy-constructs in place; the PDB gives each one's exact name)
void bnet_MediaImageFile_ctor(void *destination, const void *source);

struct Element {
    char storage[1];
    Element(const Element &other) { bnet_MediaImageFile_ctor(this, &other); }
};

void std_allocator_traits_construct_bnet_MediaImageFile_2(void *allocator, Element *where, const Element &value)
{
    (void)allocator;
    ::new (where) Element(value);
}
}   // namespace ns_std_allocator_traits_construct_bnet_MediaImageFile_2

// @f4 0x1426a73b0
namespace ns_std_Wrap_alloc_construct_MediaLink {
// std::allocator-style construct: copy-constructs a bnet value in place.
void bnet_impl_detail_FixedString_ctor_char_70(void* self, const void* other); // copy-constructs the base part
void bnet_impl_detail_FixedString_ctor_char_300(void* self, const void* other);  // copy-constructs the member

struct Base
{
    char data[0x68];
    Base(const Base& other) { bnet_impl_detail_FixedString_ctor_char_70(this, &other); }
    ~Base();
};

struct Member
{
    void* data[2];
    Member(const Member& other) { bnet_impl_detail_FixedString_ctor_char_300(this, &other); }
    ~Member();
};

struct Value : Base
{
    int value;
    Member member;
    Value(const Value& other) : Base(other), value(other.value), member(other.member)
    {
    }
};

struct Allocator
{
    void std_Wrap_alloc_construct_MediaLink(Value* p, const Value& value);
};

void Allocator::std_Wrap_alloc_construct_MediaLink(Value* p, const Value& value)
{
    ::new (p) Value(value);
}
}   // namespace ns_std_Wrap_alloc_construct_MediaLink

// @f4 0x1426a7410
namespace ns_std_allocator_traits_construct_MediaLink {
// std::allocator-style construct: copy-constructs a bnet value in place.
void bnet_impl_detail_FixedString_ctor_char_70(void* self, const void* other); // copy-constructs the base part
void bnet_impl_detail_FixedString_ctor_char_300(void* self, const void* other);  // copy-constructs the member

struct Base
{
    char data[0x68];
    Base(const Base& other) { bnet_impl_detail_FixedString_ctor_char_70(this, &other); }
    ~Base();
};

struct Member
{
    void* data[2];
    Member(const Member& other) { bnet_impl_detail_FixedString_ctor_char_300(this, &other); }
    ~Member();
};

struct Value : Base
{
    int value;
    Member member;
    Value(const Value& other) : Base(other), value(other.value), member(other.member)
    {
    }
};

struct Allocator
{
    void std_allocator_traits_construct_MediaLink(Value* p, const Value& value);
};

void Allocator::std_allocator_traits_construct_MediaLink(Value* p, const Value& value)
{
    ::new (p) Value(value);
}
}   // namespace ns_std_allocator_traits_construct_MediaLink

// @f4 0x1426a7470
namespace ns_std_Wrap_alloc_construct_bnet_VCCS_Price_2 {
class Elem_bnet_VCCS_Price_ctor
{
public:
    Elem_bnet_VCCS_Price_ctor(const Elem_bnet_VCCS_Price_ctor& other);
    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}
    char data[0x20];
};

struct Allocator
{
    void std_Wrap_alloc_construct_bnet_VCCS_Price_2(Elem_bnet_VCCS_Price_ctor* p, const Elem_bnet_VCCS_Price_ctor& v);
};

void Allocator::std_Wrap_alloc_construct_bnet_VCCS_Price_2(Elem_bnet_VCCS_Price_ctor* p, const Elem_bnet_VCCS_Price_ctor& v)
{
    new (p) Elem_bnet_VCCS_Price_ctor(v);
}
}   // namespace ns_std_Wrap_alloc_construct_bnet_VCCS_Price_2

// @f4 0x1426a74a0
namespace ns_std_allocator_traits_construct_bnet_VCCS_Price_2 {
// src: placeholder name std_allocator_traits_construct_bnet_VCCS_Price_2 (no PDB entry for this address)
// allocator_traits<...>::construct for a 64-character fixed string: move-construct in place.
void bnet_VCCS_Price_ctor(void *dst, void *src);

struct FixedString64 {
	FixedString64(FixedString64 &other) { bnet_VCCS_Price_ctor(this, &other); }
};

void std_allocator_traits_construct_bnet_VCCS_Price_2(void *allocator, FixedString64 *ptr, FixedString64 *value)
{
	::new (ptr) FixedString64(*value);
}
}   // namespace ns_std_allocator_traits_construct_bnet_VCCS_Price_2

// @f4 0x1426a74d0
namespace ns_std_Wrap_alloc_construct_UgcAuthor {
// src: PC_PDB_2019 0x1426a74d0 (a std allocator construct<T> instantiation that copy-constructs in place; the PDB gives each one's exact name)
void bnet_impl_detail_FixedString_ctor_char_40(void *destination, const void *source);

struct Element {
    char storage[1];
    Element(const Element &other) { bnet_impl_detail_FixedString_ctor_char_40(this, &other); }
};

void std_Wrap_alloc_construct_UgcAuthor(void *allocator, Element *where, const Element &value)
{
    (void)allocator;
    ::new (where) Element(value);
}
}   // namespace ns_std_Wrap_alloc_construct_UgcAuthor

// @f4 0x1426a7500
namespace ns_std_allocator_traits_construct_UgcAuthor {
struct ConfigEntry;
ConfigEntry* bnet_impl_detail_FixedString_ctor_char_40(ConfigEntry* self, ConfigEntry& other);

struct ConfigEntry
{
    ConfigEntry(ConfigEntry&& other) { bnet_impl_detail_FixedString_ctor_char_40(this, other); }

    void* textFirst;
    void* textLast;
    void* textEnd;
    void* data;
    bool flag;
};

struct ConfigEntryAllocator
{
    void std_allocator_traits_construct_UgcAuthor(ConfigEntry* where, ConfigEntry&& value);
};

void ConfigEntryAllocator::std_allocator_traits_construct_UgcAuthor(ConfigEntry* where, ConfigEntry&& value)
{
    ::new (where) ConfigEntry(std::move(value));
}
}   // namespace ns_std_allocator_traits_construct_UgcAuthor

// @f4 0x1426a7530
namespace ns_std_Wrap_alloc_construct_UgcComment {
// src: placeholder name std_Wrap_alloc_construct_UgcComment (no PDB entry for this address)
// allocator_traits<...>::construct for a 64-character fixed string: move-construct in place.
void bnet_UgcComment_ctor(void *dst, void *src);

struct FixedString64 {
	FixedString64(FixedString64 &other) { bnet_UgcComment_ctor(this, &other); }
};

void std_Wrap_alloc_construct_UgcComment(void *allocator, FixedString64 *ptr, FixedString64 *value)
{
	::new (ptr) FixedString64(*value);
}
}   // namespace ns_std_Wrap_alloc_construct_UgcComment

// @f4 0x1426a7560
namespace ns_std_allocator_traits_construct_UgcComment {
// src: placeholder name std_allocator_traits_construct_UgcComment (no PDB entry for this address)
// allocator_traits<...>::construct for a 64-character fixed string: move-construct in place.
void bnet_UgcComment_ctor(void *dst, void *src);

struct FixedString64 {
	FixedString64(FixedString64 &other) { bnet_UgcComment_ctor(this, &other); }
};

void std_allocator_traits_construct_UgcComment(void *allocator, FixedString64 *ptr, FixedString64 *value)
{
	::new (ptr) FixedString64(*value);
}
}   // namespace ns_std_allocator_traits_construct_UgcComment

// @f4 0x1426a7590
namespace ns_std_Wrap_alloc_construct_UgcContent {
// src: PC_PDB_2019 0x1426a7590 (a std allocator construct<T> instantiation that copy-constructs in place; the PDB gives each one's exact name)
void bnet_UgcContent_ctor_2(void *destination, const void *source);

struct Element {
    char storage[1];
    Element(const Element &other) { bnet_UgcContent_ctor_2(this, &other); }
};

void std_Wrap_alloc_construct_UgcContent(void *allocator, Element *where, const Element &value)
{
    (void)allocator;
    ::new (where) Element(value);
}
}   // namespace ns_std_Wrap_alloc_construct_UgcContent

// @f4 0x1426a75c0
namespace ns_std_allocator_traits_construct_UgcContent {
// src: placeholder name std_allocator_traits_construct_UgcContent (no PDB entry for this address)
// allocator_traits<...>::construct for a 64-character fixed string: move-construct in place.
void bnet_UgcContent_ctor_2(void *dst, void *src);

struct FixedString64 {
	FixedString64(FixedString64 &other) { bnet_UgcContent_ctor_2(this, &other); }
};

void std_allocator_traits_construct_UgcContent(void *allocator, FixedString64 *ptr, FixedString64 *value)
{
	::new (ptr) FixedString64(*value);
}
}   // namespace ns_std_allocator_traits_construct_UgcContent

// @f4 0x1426a75f0
namespace ns_std_Wrap_alloc_construct_UgcNotification {
// src: PC_PDB_2019 0x1426a75f0 (a std allocator construct<T> instantiation that copy-constructs in place; the PDB gives each one's exact name)
void bnet_UgcNotification_ctor(void *destination, const void *source);

struct Element {
    char storage[1];
    Element(const Element &other) { bnet_UgcNotification_ctor(this, &other); }
};

void std_Wrap_alloc_construct_UgcNotification(void *allocator, Element *where, const Element &value)
{
    (void)allocator;
    ::new (where) Element(value);
}
}   // namespace ns_std_Wrap_alloc_construct_UgcNotification

// @f4 0x1426a7620
namespace ns_std_allocator_traits_construct_UgcNotification {
// src: placeholder name std_allocator_traits_construct_UgcNotification (no PDB entry for this address)
// allocator_traits<...>::construct for a 64-character fixed string: move-construct in place.
void bnet_UgcNotification_ctor(void *dst, void *src);

struct FixedString64 {
	FixedString64(FixedString64 &other) { bnet_UgcNotification_ctor(this, &other); }
};

void std_allocator_traits_construct_UgcNotification(void *allocator, FixedString64 *ptr, FixedString64 *value)
{
	::new (ptr) FixedString64(*value);
}
}   // namespace ns_std_allocator_traits_construct_UgcNotification

// @f4 0x1426a7650
namespace ns_std_Wrap_alloc_construct_UgcReleaseNote {
// src: placeholder name std_Wrap_alloc_construct_UgcReleaseNote (no PDB entry for this address)
// allocator_traits<...>::construct for a 64-character fixed string: move-construct in place.
void bnet_UgcReleaseNote_ctor(void *dst, void *src);

struct FixedString64 {
	FixedString64(FixedString64 &other) { bnet_UgcReleaseNote_ctor(this, &other); }
};

void std_Wrap_alloc_construct_UgcReleaseNote(void *allocator, FixedString64 *ptr, FixedString64 *value)
{
	::new (ptr) FixedString64(*value);
}
}   // namespace ns_std_Wrap_alloc_construct_UgcReleaseNote

// @f4 0x1426a7680
namespace ns_std_allocator_traits_construct_UgcReleaseNote {
// src: placeholder name std_allocator_traits_construct_UgcReleaseNote (no PDB entry for this address)
// allocator_traits<...>::construct for a 64-character fixed string: move-construct in place.
void bnet_UgcReleaseNote_ctor(void *dst, void *src);

struct FixedString64 {
	FixedString64(FixedString64 &other) { bnet_UgcReleaseNote_ctor(this, &other); }
};

void std_allocator_traits_construct_UgcReleaseNote(void *allocator, FixedString64 *ptr, FixedString64 *value)
{
	::new (ptr) FixedString64(*value);
}
}   // namespace ns_std_allocator_traits_construct_UgcReleaseNote

// @f4 0x1426a7930
namespace ns_std_vector_insert_FixedString_10 {
struct InsertElement30
{
    char data[0x30];
};

struct InsertIteratorTag
{
};

struct InputInsertIteratorTag : InsertIteratorTag
{
};

struct ForwardInsertIteratorTag : InputInsertIteratorTag
{
};

struct InsertIterator30
{
    InsertElement30* ptr;
    InsertIterator30() {}
    explicit InsertIterator30(InsertElement30* p) : ptr(p) {}
};

inline ForwardInsertIteratorTag IteratorCategory(const InsertIterator30&)
{
    return ForwardInsertIteratorTag();
}

void std_vector_Insert_FixedString_10(void* vec, InsertElement30* where, InsertElement30* first, InsertElement30* last, ForwardInsertIteratorTag tag);

struct InsertVector30
{
    InsertElement30* first;
    InsertElement30* last;
    InsertElement30* end;
    InsertIterator30 std_vector_insert_FixedString_10(InsertIterator30 where, InsertElement30* rangeFirst, InsertElement30* rangeLast, InsertIterator30 out, unsigned char flag);
};

// src: PC_PDB_2019 1426a7930
InsertIterator30 InsertVector30::std_vector_insert_FixedString_10(InsertIterator30 where, InsertElement30* rangeFirst, InsertElement30* rangeLast, InsertIterator30 out, unsigned char flag)
{
    long long offset = where.ptr - this->first;
    std_vector_Insert_FixedString_10(this, where.ptr, rangeFirst, rangeLast, IteratorCategory(where));
    out.ptr = this->first + offset;
    return out;
}
}   // namespace ns_std_vector_insert_FixedString_10

// @f4 0x1426a79b0
namespace ns_std_vector_insert_FixedString_64 {
struct BufferedEntry
{
    char* begin;
    char* end;
    char* limit;
    size_t size;
    char inlineStorage[64];
};

class EntryIterator
{
public:
    explicit EntryIterator(BufferedEntry* entry) : entry(entry) {}

    BufferedEntry* entry;
};

struct EntryVector
{
    BufferedEntry* first;
    BufferedEntry* last;
    BufferedEntry* limit;

    void std_vector_Insert_FixedString_64(EntryIterator where, BufferedEntry* firstEntry, BufferedEntry* lastEntry,
                     std::forward_iterator_tag);
    EntryIterator std_vector_insert_FixedString_64(EntryIterator where, BufferedEntry* firstEntry, BufferedEntry* lastEntry);
};

EntryIterator EntryVector::std_vector_insert_FixedString_64(EntryIterator where, BufferedEntry* firstEntry, BufferedEntry* lastEntry)
{
    const size_t index = where.entry - first;
    std_vector_Insert_FixedString_64(where, firstEntry, lastEntry, std::_Iter_cat(firstEntry));
    return EntryIterator(first + index);
}
}   // namespace ns_std_vector_insert_FixedString_64

// @f4 0x1426a7a30
namespace ns_std_vector_insert_FixedString_128 {
struct VectorElementA0
{
    char data[0xa0];
};

struct InputIteratorTag
{
};

struct ForwardIteratorTag : InputIteratorTag
{
};

struct BidirectionalIteratorTag : ForwardIteratorTag
{
};

struct RandomAccessIteratorTag : BidirectionalIteratorTag
{
};

struct VectorIteratorA0
{
    VectorElementA0* ptr;
    VectorIteratorA0() {}
    explicit VectorIteratorA0(VectorElementA0* p) : ptr(p) {}
};

inline RandomAccessIteratorTag IteratorCategory(const VectorIteratorA0&)
{
    return RandomAccessIteratorTag();
}

extern "C" void std_vector_Insert_FixedString_128(void* vec, VectorElementA0* where, VectorElementA0* first, VectorElementA0* last, ForwardIteratorTag tag);

struct VectorA0
{
    VectorElementA0* first;
    VectorElementA0* last;
    VectorElementA0* end;
    VectorIteratorA0 std_vector_insert_FixedString_128(VectorIteratorA0 where, VectorElementA0* rangeFirst, VectorElementA0* rangeLast, unsigned char flag);
};

// src: PC_PDB_2019 0x1426a7a30
VectorIteratorA0 VectorA0::std_vector_insert_FixedString_128(VectorIteratorA0 where, VectorElementA0* rangeFirst, VectorElementA0* rangeLast, unsigned char flag)
{
    long long offset = where.ptr - this->first;
    std_vector_Insert_FixedString_128(this, where.ptr, rangeFirst, rangeLast, IteratorCategory(where));
    return VectorIteratorA0(this->first + offset);
}
}   // namespace ns_std_vector_insert_FixedString_128

// @f4 0x1426a7ab0
namespace ns_std_vector_insert_MediaImage {
// A 1264-byte vector element (layout not needed here).
struct VectorElement4F0
{
    char data[0x4f0];
};

// Iterator category tags, as in the standard library: a random-access tag is passed where a forward tag is expected.
struct InputIteratorTag
{
};

struct ForwardIteratorTag : InputIteratorTag
{
};

struct BidirectionalIteratorTag : ForwardIteratorTag
{
};

struct RandomAccessIteratorTag : BidirectionalIteratorTag
{
};

struct VectorIterator4F0
{
    VectorElement4F0* ptr;
    VectorIterator4F0() {}
    explicit VectorIterator4F0(VectorElement4F0* p) : ptr(p) {}
};

// The iterator category of a vector iterator, as the standard library's _Iter_cat computes it.
inline RandomAccessIteratorTag IteratorCategory(const VectorIterator4F0&)
{
    return RandomAccessIteratorTag();
}

void std_vector_Insert_MediaImage(void* vec, VectorElement4F0* where, VectorElement4F0* first, VectorElement4F0* last, ForwardIteratorTag tag);

struct Vector4F0
{
    VectorElement4F0* first;
    VectorElement4F0* last;
    VectorElement4F0* end;

    VectorIterator4F0 InsertRange(VectorIterator4F0 where, VectorElement4F0* rangeFirst, VectorElement4F0* rangeLast);
};

// src: reasoned name (std::vector<T>::insert(where, first, last) for a 1264-byte element): inserts the range and
// returns an iterator to the first inserted element.
VectorIterator4F0 Vector4F0::InsertRange(VectorIterator4F0 where, VectorElement4F0* rangeFirst, VectorElement4F0* rangeLast)
{
    long long offset = where.ptr - first;
    std_vector_Insert_MediaImage(this, where.ptr, rangeFirst, rangeLast, IteratorCategory(where));
    return VectorIterator4F0(first + offset);
}
}   // namespace ns_std_vector_insert_MediaImage

// @f4 0x1426a7b30
namespace ns_std_vector_insert_MediaImageFile {
struct VectorElement178
{
    char data[0x178];
};

struct InputIteratorTag
{
};

struct ForwardIteratorTag : InputIteratorTag
{
};

struct BidirectionalIteratorTag : ForwardIteratorTag
{
};

struct RandomAccessIteratorTag : BidirectionalIteratorTag
{
};

struct VectorIterator178
{
    VectorElement178* ptr;
    VectorIterator178() {}
    explicit VectorIterator178(VectorElement178* p) : ptr(p) {}
};

inline RandomAccessIteratorTag IteratorCategory(const VectorIterator178&)
{
    return RandomAccessIteratorTag();
}

extern "C" void std_vector_Insert_MediaImageFile(void* vec, VectorElement178* where, VectorElement178* first, VectorElement178* last, ForwardIteratorTag tag);

struct Vector178
{
    VectorElement178* first;
    VectorElement178* last;
    VectorElement178* end;
    VectorIterator178 std_vector_insert_MediaImageFile(VectorIterator178 where, VectorElement178* rangeFirst, VectorElement178* rangeLast);
};

// src: reasoned name (std::vector<T>::insert(where, first, last) for a 376-byte element): inserts the range and

VectorIterator178 Vector178::std_vector_insert_MediaImageFile(VectorIterator178 where, VectorElement178* rangeFirst, VectorElement178* rangeLast)
{
    long long offset = where.ptr - this->first;
    std_vector_Insert_MediaImageFile(this, where.ptr, rangeFirst, rangeLast, IteratorCategory(where));
    return VectorIterator178(this->first + offset);
}
}   // namespace ns_std_vector_insert_MediaImageFile

// @f4 0x1426a7bb0
namespace ns_std_vector_insert_MediaLink {
struct VectorElement1C0
{
    char data[0x1c0];
};

struct InputIteratorTag
{
};

struct ForwardIteratorTag : InputIteratorTag
{
};

struct BidirectionalIteratorTag : ForwardIteratorTag
{
};

struct RandomAccessIteratorTag : BidirectionalIteratorTag
{
};

struct VectorIterator1C0
{
    VectorElement1C0* ptr;
    VectorIterator1C0() {}
    explicit VectorIterator1C0(VectorElement1C0* p) : ptr(p) {}
};

inline RandomAccessIteratorTag IteratorCategory(const VectorIterator1C0&)
{
    return RandomAccessIteratorTag();
}

extern "C" void std_vector_Insert_MediaLink(void* vec, VectorElement1C0* where, VectorElement1C0* first, VectorElement1C0* last, ForwardIteratorTag tag);

struct Vector1C0
{
    VectorElement1C0* first;
    VectorElement1C0* last;
    VectorElement1C0* end;
    VectorIterator1C0 std_vector_insert_MediaLink(VectorIterator1C0 where, VectorElement1C0* rangeFirst, VectorElement1C0* rangeLast);
};

// src: PC_PDB_2019 1426a7bb0
VectorIterator1C0 Vector1C0::std_vector_insert_MediaLink(VectorIterator1C0 where, VectorElement1C0* rangeFirst, VectorElement1C0* rangeLast)
{
    long long offset = where.ptr - this->first;
    std_vector_Insert_MediaLink(this, where.ptr, rangeFirst, rangeLast, IteratorCategory(where));
    return VectorIterator1C0(this->first + offset);
}
}   // namespace ns_std_vector_insert_MediaLink

// @f4 0x1426a7c30
namespace ns_std_vector_insert_VCCS {
struct VectorElement710
{
    char data[0x710];
};

struct InputIteratorTag
{
};

struct ForwardIteratorTag : InputIteratorTag
{
};

struct BidirectionalIteratorTag : ForwardIteratorTag
{
};

struct RandomAccessIteratorTag : BidirectionalIteratorTag
{
};

struct VectorIterator710
{
    VectorElement710* ptr;
    VectorIterator710() {}
    explicit VectorIterator710(VectorElement710* p) : ptr(p) {}
};

static inline RandomAccessIteratorTag IteratorCategory(const VectorIterator710&)
{
    return RandomAccessIteratorTag();
}

extern "C" void std_vector_Insert_VCCS(void* vec, VectorElement710* where, VectorElement710* first, VectorElement710* last, ForwardIteratorTag tag);

struct Vector710
{
    VectorElement710* first;
    VectorElement710* last;
    VectorElement710* end;
    VectorIterator710 std_vector_insert_VCCS(VectorIterator710 where, VectorElement710* rangeFirst, VectorElement710* rangeLast, ForwardIteratorTag tag);
};

// src: PC_PDB_2019 0x1426a7c30
VectorIterator710 Vector710::std_vector_insert_VCCS(VectorIterator710 where, VectorElement710* rangeFirst, VectorElement710* rangeLast, ForwardIteratorTag tag)
{
    long long offset = where.ptr - this->first;
    std_vector_Insert_VCCS(this, where.ptr, rangeFirst, rangeLast, IteratorCategory(where));
    return VectorIterator710(this->first + offset);
}
}   // namespace ns_std_vector_insert_VCCS

// @f4 0x1426a7cb0
namespace ns_std_vector_insert_UgcReleaseNote {
struct VectorElement330
{
    char data[0x330];
};

struct InputIteratorTag
{
};

struct ForwardIteratorTag : InputIteratorTag
{
};

struct BidirectionalIteratorTag : ForwardIteratorTag
{
};

struct RandomAccessIteratorTag : BidirectionalIteratorTag
{
};

struct VectorIterator330
{
    VectorElement330* ptr;
    VectorIterator330() {}
    explicit VectorIterator330(VectorElement330* p) : ptr(p) {}
};

inline RandomAccessIteratorTag IteratorCategory(const VectorIterator330&)
{
    return RandomAccessIteratorTag();
}

extern "C" void std_vector_Insert_UgcReleaseNote(void* vec, VectorElement330* where, VectorElement330* first, VectorElement330* last, ForwardIteratorTag tag);

struct Vector330
{
    VectorElement330* first;
    VectorElement330* last;
    VectorElement330* end;
    VectorIterator330 std_vector_insert_UgcReleaseNote(VectorIterator330 where, VectorElement330* rangeFirst, VectorElement330* rangeLast, unsigned char flag);
};

// src: PC_PDB_2019 1426a7cb0
VectorIterator330 Vector330::std_vector_insert_UgcReleaseNote(VectorIterator330 where, VectorElement330* rangeFirst, VectorElement330* rangeLast, unsigned char flag)
{
    long long offset = where.ptr - this->first;
    std_vector_Insert_UgcReleaseNote(this, where.ptr, rangeFirst, rangeLast, IteratorCategory(where));
    return VectorIterator330(this->first + offset);
}
}   // namespace ns_std_vector_insert_UgcReleaseNote

// @f4 0x1426a7d30
namespace ns_std_vector_insert_Platform_move_iterator {
struct forward_iterator_tag {
};

struct IntVector;
void std_vector_Insert_Platform_move_iterator(IntVector* vector, int32_t* where, const int32_t* first, const int32_t* last, forward_iterator_tag tag);

struct IntIterator {
    __forceinline IntIterator(int32_t* ptr) : ptr(ptr) {}

    int32_t* ptr;
};

struct IntVector {
    IntIterator std_vector_insert_Platform_move_iterator(IntIterator where, const int32_t* first, const int32_t* last);

    int32_t* begin;
    int32_t* end;
    int32_t* capacity;
};

// src: VS2012 <vector> (insert(where, first, last))
IntIterator IntVector::std_vector_insert_Platform_move_iterator(IntIterator where, const int32_t* first, const int32_t* last) {
    ptrdiff_t offset = where.ptr - begin;
    forward_iterator_tag tag;
    std_vector_Insert_Platform_move_iterator(this, where.ptr, first, last, tag);
    return IntIterator(begin + offset);
}
}   // namespace ns_std_vector_insert_Platform_move_iterator

// @f4 0x1426a80b0
namespace ns_std_rotate_bnet_impl_FixedString_10_1_1_bnet_impl_StdAllocator_char {
struct Element {
    char data[0x30];
};
void std_Rotate_10(Element* first, Element* middle, Element* last, void* a, void* b);

// Rotates [first, last) at middle (std_Rotate_10), returning where first's element ends up.
Element* std_rotate_bnet_impl_FixedString_10_1_1_bnet_impl_StdAllocator_char(Element* first, Element* middle, Element* last)
{
    if (first != middle && middle != last) {
        std_Rotate_10(first, middle, last, 0, 0);
    }
    return first + (last - middle);
}
}   // namespace ns_std_rotate_bnet_impl_FixedString_10_1_1_bnet_impl_StdAllocator_char

// @f4 0x1426a8120
namespace ns_std_rotate_bnet_impl_FixedString_64_1_1_bnet_impl_StdAllocator_char {
struct Element {
    char data[0x60];
};
void std_Rotate_64(Element* first, Element* middle, Element* last, void* a, void* b);

// Rotates [first, last) at middle (std_Rotate_64), returning where first's element ends up.
Element* std_rotate_bnet_impl_FixedString_64_1_1_bnet_impl_StdAllocator_char(Element* first, Element* middle, Element* last)
{
    if (first != middle && middle != last) {
        std_Rotate_64(first, middle, last, 0, 0);
    }
    return first + (last - middle);
}
}   // namespace ns_std_rotate_bnet_impl_FixedString_64_1_1_bnet_impl_StdAllocator_char

// @f4 0x1426a8190
namespace ns_std_rotate_bnet_impl_FixedString_128_1_1_bnet_impl_StdAllocator_char {
// One 0xa0-byte element of the container.  src: reasoned name
struct Element {
    char pad00[0xa0];
};

void std_Rotate_128(Element* begin, Element* position, Element* end, uint32_t flags, void* extra);

// Destroys the elements between two positions and returns the matching iterator.  src: reasoned name
Element* std_rotate_bnet_impl_FixedString_128_1_1_bnet_impl_StdAllocator_char(Element* begin, Element* position, Element* end)
{
    if (begin != position && position != end)
        std_Rotate_128(begin, position, end, 0, NULL);

    return begin + (end - position);
}
}   // namespace ns_std_rotate_bnet_impl_FixedString_128_1_1_bnet_impl_StdAllocator_char

// @f4 0x1426a8200
namespace ns_std_rotate_bnet_MediaImage {
struct Element {
    char data[0x4f0];
};
void std_Rotate_bnet_MediaImage_int64_bnet_MediaImage(Element* first, Element* middle, Element* last, void* a, void* b);

// Rotates [first, last) at middle (std_Rotate_bnet_MediaImage_int64_bnet_MediaImage), returning where first's element ends up.
Element* std_rotate_bnet_MediaImage(Element* first, Element* middle, Element* last)
{
    if (first != middle && middle != last) {
        std_Rotate_bnet_MediaImage_int64_bnet_MediaImage(first, middle, last, 0, 0);
    }
    return first + (last - middle);
}
}   // namespace ns_std_rotate_bnet_MediaImage

// @f4 0x1426a8270
namespace ns_std_rotate_bnet_MediaImageFile {
struct Element {
    char data[0x178];
};
void std_Rotate_bnet_MediaImageFile_int64_bnet_MediaImageFile(Element* first, Element* middle, Element* last, void* a, void* b);

// Rotates [first, last) at middle (std_Rotate_bnet_MediaImageFile_int64_bnet_MediaImageFile), returning where first's element ends up.
Element* std_rotate_bnet_MediaImageFile(Element* first, Element* middle, Element* last)
{
    if (first != middle && middle != last) {
        std_Rotate_bnet_MediaImageFile_int64_bnet_MediaImageFile(first, middle, last, 0, 0);
    }
    return first + (last - middle);
}
}   // namespace ns_std_rotate_bnet_MediaImageFile

// @f4 0x1426a82e0
namespace ns_std_rotate_bnet_MediaLink {
namespace bnet
{
struct MediaLink
{
    char data[448];
};
}

void std_Rotate_bnet_MediaLink_int64_bnet_MediaLink(bnet::MediaLink* first, bnet::MediaLink* middle, bnet::MediaLink* last,
                   void* differenceTag, void* valueTag);

// std::rotate over a range of media links.  // src: PDB 1.10.155
bnet::MediaLink* std_rotate_bnet_MediaLink(bnet::MediaLink* first, bnet::MediaLink* middle, bnet::MediaLink* last)
{
    if (first != middle && middle != last)
        std_Rotate_bnet_MediaLink_int64_bnet_MediaLink(first, middle, last, nullptr, nullptr);
    return first + (last - middle);
}
}   // namespace ns_std_rotate_bnet_MediaLink

// @f4 0x1426a8350
namespace ns_std_rotate_bnet_VCCS_Price {
struct Element {
    char data[0x710];
};
void std_Rotate_bnet_VCCS_Price_int64_bnet_VCCS_Price(Element* first, Element* middle, Element* last, void* a, void* b);

// Rotates [first, last) at middle (std_Rotate_bnet_VCCS_Price_int64_bnet_VCCS_Price), returning where first's element ends up.
Element* std_rotate_bnet_VCCS_Price(Element* first, Element* middle, Element* last)
{
    if (first != middle && middle != last) {
        std_Rotate_bnet_VCCS_Price_int64_bnet_VCCS_Price(first, middle, last, 0, 0);
    }
    return first + (last - middle);
}
}   // namespace ns_std_rotate_bnet_VCCS_Price

// @f4 0x1426a83c0
namespace ns_std_rotate_bnet_UgcReleaseNote {
// src: reasoned name (VS2012 <algorithm> std::rotate shape, instantiated for a 0x330-byte element type):
// rotates [first, last) so mid becomes the first element, through the random-access _Rotate helper, and returns
// where the old first element ended up.

struct Element330
{
    char data[0x330];
};

void std_Rotate_bnet_UgcReleaseNote_int64_bnet_UgcReleaseNote(Element330* first, Element330* mid, Element330* last, ptrdiff_t* distanceTag, Element330* valueTag);

Element330* RotateElements330(Element330* first, Element330* mid, Element330* last)
{
    if (first != mid && mid != last)
        std_Rotate_bnet_UgcReleaseNote_int64_bnet_UgcReleaseNote(first, mid, last, (ptrdiff_t*)0, (Element330*)0);
    first += last - mid;
    return first;
}
}   // namespace ns_std_rotate_bnet_UgcReleaseNote

// @f4 0x1426ab350
namespace ns_std_vector_operator_assign_FixedString_10 {
struct Value
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
};

void std_vector_Tidy_FixedString_10(Value* object);

Value* std_vector_operator_assign_FixedString_10(Value* object, Value* source)
{
    if (object != source)
    {
        std_vector_Tidy_FixedString_10(object);
        object->unknown000 = source->unknown000;
        object->unknown008 = source->unknown008;
        object->unknown010 = source->unknown010;
        source->unknown000 = 0;
        source->unknown008 = 0;
        source->unknown010 = 0;
    }
    return object;
}
}   // namespace ns_std_vector_operator_assign_FixedString_10

// @f4 0x1426ab3a0
namespace ns_std_vector_operator_assign_FixedString_64 {
struct Value
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
};

void std_vector_Tidy_FixedString_64(Value* object);

Value* std_vector_operator_assign_FixedString_64(Value* object, Value* source)
{
    if (object != source)
    {
        std_vector_Tidy_FixedString_64(object);
        object->unknown000 = source->unknown000;
        object->unknown008 = source->unknown008;
        object->unknown010 = source->unknown010;
        source->unknown000 = 0;
        source->unknown008 = 0;
        source->unknown010 = 0;
    }
    return object;
}
}   // namespace ns_std_vector_operator_assign_FixedString_64

// @f4 0x1426ab3f0
namespace ns_std_vector_operator_assign_FixedString_128 {
struct Value
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
};

void std_vector_Tidy_FixedString_128(Value* object);

Value* std_vector_operator_assign_FixedString_128(Value* object, Value* source)
{
    if (object != source)
    {
        std_vector_Tidy_FixedString_128(object);
        object->unknown000 = source->unknown000;
        object->unknown008 = source->unknown008;
        object->unknown010 = source->unknown010;
        source->unknown000 = 0;
        source->unknown008 = 0;
        source->unknown010 = 0;
    }
    return object;
}
}   // namespace ns_std_vector_operator_assign_FixedString_128

// @f4 0x1426ab440
namespace ns_std_vector_operator_assign_MediaImage {
struct Entry;

struct EntryAllocator
{
};

void std_Destroy_range_std_Wrap_alloc_bnet_impl_StdAllocator_bnet_MediaImage(Entry* begin, Entry* end, EntryAllocator& allocator, EntryAllocator policy);
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* memory);

struct EntryVector
{
    Entry* begin;
    Entry* end;
    Entry* capacity;

    void Release()
    {
        if (begin)
        {
            EntryAllocator allocator;
            std_Destroy_range_std_Wrap_alloc_bnet_impl_StdAllocator_bnet_MediaImage(begin, end, allocator, allocator);
            bnet_impl_detail_ToValue_ctor_helper(begin);
            begin = 0;
            end = 0;
            capacity = 0;
        }
    }

    EntryVector& std_vector_operator_assign_MediaImage(EntryVector&& source);
};

EntryVector& EntryVector::std_vector_operator_assign_MediaImage(EntryVector&& source)
{
    if (this != &source)
    {
        Release();
        begin = source.begin;
        end = source.end;
        capacity = source.capacity;
        source.begin = 0;
        source.end = 0;
        source.capacity = 0;
    }
    return *this;
}
}   // namespace ns_std_vector_operator_assign_MediaImage

// @f4 0x1426ab4c0
namespace ns_std_vector_operator_assign_MediaImageFile {
struct Value
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
};

void std_vector_Tidy_MediaImageFile(Value* object);

Value* std_vector_operator_assign_MediaImageFile(Value* object, Value* source)
{
    if (object != source)
    {
        std_vector_Tidy_MediaImageFile(object);
        object->unknown000 = source->unknown000;
        object->unknown008 = source->unknown008;
        object->unknown010 = source->unknown010;
        source->unknown000 = 0;
        source->unknown008 = 0;
        source->unknown010 = 0;
    }
    return object;
}
}   // namespace ns_std_vector_operator_assign_MediaImageFile

// @f4 0x1426ab510
namespace ns_std_vector_operator_assign_MediaImageFile_2 {
// src: PDB 1.10.155
namespace bnet {
class MediaImageFile {
    // Only the element size and alignment are needed for vector arithmetic.
    std::aligned_storage<376, 8>::type storage;
};

namespace _impl {
template <class T> class StdAllocator {};
}
}

namespace std {
template <class T, class Allocator> class vector;
}

typedef bnet::MediaImageFile Image;
typedef bnet::_impl::StdAllocator<Image> ImageAllocator;
typedef std::vector<Image, ImageAllocator> ImageVector;

extern "C" {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* ptr);
void std_vector_Tidy_MediaImageFile(ImageVector* self);
void std_vector_clear_MediaImageFile(ImageVector* self);
void std_vector_Destroy_MediaImageFile(ImageVector* self, Image* first, Image* last);
Image* std_Copy_impl_bnet_MediaImageFile_bnet_MediaImageFile(Image* first, Image* last, Image* dst, ImageAllocator tag) throw(...);
Image* std_Uninit_copy_MediaImageFile_Nonscalar_ptr_iterator_tag(Image* first, Image* last, Image* dst, ImageAllocator* alloc, ImageAllocator tag) throw(...);
bool std_vector_Buy_MediaImageFile(ImageVector* self, size_t count) throw(...);
}

namespace std {
template <> class vector<Image, ImageAllocator> {
    Image* first;
    Image* last;
    Image* end;

public:
    ImageVector& operator=(const ImageVector& rhs);
};
}

// Copy-assigns a vector of 0x178-byte elements, reusing capacity or reallocating when needed.
// src: PDB 1.10.155
ImageVector& ImageVector::operator=(const ImageVector& rhs) {
    if (this != &rhs) {
        if (rhs.first == rhs.last) {
            std_vector_clear_MediaImageFile(this);
        } else if (static_cast<size_t>(rhs.last - rhs.first) <= static_cast<size_t>(last - first)) {
            ImageAllocator tag;
            Image* ptr = std_Copy_impl_bnet_MediaImageFile_bnet_MediaImageFile(rhs.first, rhs.last, first, tag);
            std_vector_Destroy_MediaImageFile(this, ptr, last);
            last = first + (rhs.last - rhs.first);
        } else if (static_cast<size_t>(rhs.last - rhs.first) <= static_cast<size_t>(end - first)) {
            ImageAllocator tag;
            Image* mid = rhs.first + (last - first);
            std_Copy_impl_bnet_MediaImageFile_bnet_MediaImageFile(rhs.first, mid, first, tag);
            last = std_Uninit_copy_MediaImageFile_Nonscalar_ptr_iterator_tag(mid, rhs.last, last, &tag, tag);
        } else {
            if (first) {
                std_vector_Destroy_MediaImageFile(this, first, last);
                bnet_impl_detail_ToValue_ctor_helper(first);
            }
            if (std_vector_Buy_MediaImageFile(this, static_cast<size_t>(rhs.last - rhs.first))) {
                try {
                    ImageAllocator tag;
                    ImageAllocator alloc;
                    last = std_Uninit_copy_MediaImageFile_Nonscalar_ptr_iterator_tag(rhs.first, rhs.last, first, &alloc, tag);
                } catch (...) {
                    std_vector_Tidy_MediaImageFile(this);
                    throw;
                }
            }
        }
    }
    return *this;
}
}   // namespace ns_std_vector_operator_assign_MediaImageFile_2
