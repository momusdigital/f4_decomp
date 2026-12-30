// Functions of bnet/MediaLink in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <type_traits>
#include <stdint.h>
#include <utility>
#include <new>
#include <algorithm>

// @f4 0x1426227f0
extern void (*bnet_impl_detail_ToValue_ctor_helper_address)(void* buffer);

struct Buffer
{
    uint8_t* begin;
    uint8_t* end;
    uint8_t* capacityEnd;

    void Release()
    {
        if (begin)
        {
            bnet_impl_detail_ToValue_ctor_helper_address(begin);
            begin = 0;
            end = 0;
            capacityEnd = 0;
        }
    }
};

struct BufferedRecord
{
    Buffer input;
    uint8_t recordState[0x58];
    Buffer output;
};

void bnet_MediaLink_dtor(BufferedRecord* record)
{
    record->output.Release();
    record->input.Release();
}

// @f4 0x1426a9960
// An entry's move constructor: two strings moved through their base move constructors, the value copied.
// src: reasoned names (Entry, Moved); the string move constructors are from the shared map.
struct LocalFixedString { __int64 data[0x68 / 8]; LocalFixedString(LocalFixedString&& other); ~LocalFixedString(); };
struct FixedString { __int64 text; FixedString(FixedString&& other); ~FixedString(); };
// A string type that moves through its base's move constructor.
template <class Base> struct Moved : Base {
  Moved(Moved&& other) : Base(static_cast<Base&&>(other)) {} };
template <class T> inline T&& LocalMove(T& v) { return static_cast<T&&>(v); }
struct Entry {
  Moved<LocalFixedString> name;
  int value;
  Moved<FixedString> text;
  Entry(Entry&& other);
};
Entry::Entry(Entry&& other)
  : name(LocalMove(other.name)), value(other.value), text(LocalMove(other.text))
{
}

// @f4 0x1426aba50
namespace bnet
{
	namespace _impl
	{
		template <class T> class StdAllocator;
	}
}

namespace std
{
	// reduced: only the members these strings use
	template <class T, class A> class vector
	{
	public:
		vector& operator=(vector&& _Right);

		size_t capacity() const { return _Myend - _Myfirst; }
		void clear() { _Mylast = _Myfirst; }

		T* _Myfirst;
		T* _Mylast;
		T* _Myend;
	};
}

// src: reasoned (bnet fixed string whose Append is bnet_impl_detail_FixedString_Append_70_uint64)
class LocalDynFixedString
{
public:
	LocalDynFixedString& operator=(LocalDynFixedString&& arOther)
	{
		m_uiLength = 0;
		m_acBuffer[0] = 0;
		m_kHeap.clear();
		if (arOther.m_kHeap.capacity() != 0)
		{
			m_kHeap = static_cast<std::vector<char, bnet::_impl::StdAllocator<char> >&&>(arOther.m_kHeap);
			m_uiLength = arOther.m_uiLength;
		}
		else
		{
			bnet_impl_detail_FixedString_Append_70_uint64(arOther.m_acBuffer, arOther.m_uiLength);
		}
		arOther.m_uiLength = 0;
		arOther.m_acBuffer[0] = 0;
		arOther.m_kHeap.clear();
		return *this;
	}

	void bnet_impl_detail_FixedString_Append_70_uint64(const char* apText, size_t auiLength);   // Append

	std::vector<char, bnet::_impl::StdAllocator<char> > m_kHeap;   // 00
	uint64_t m_uiLength;                                           // 18
	char m_acBuffer[0x48];                                         // 20
};

// src: reasoned (bnet fixed string whose Append is bnet_impl_detail_FixedString_Append_300_uint64)
class DynFixedString
{
public:
	DynFixedString& operator=(DynFixedString&& arOther)
	{
		m_uiLength = 0;
		m_acBuffer[0] = 0;
		m_kHeap.clear();
		if (arOther.m_kHeap.capacity() != 0)
		{
			m_kHeap = static_cast<std::vector<char, bnet::_impl::StdAllocator<char> >&&>(arOther.m_kHeap);
			m_uiLength = arOther.m_uiLength;
		}
		else
		{
			bnet_impl_detail_FixedString_Append_300_uint64(arOther.m_acBuffer, arOther.m_uiLength);
		}
		arOther.m_uiLength = 0;
		arOther.m_acBuffer[0] = 0;
		arOther.m_kHeap.clear();
		return *this;
	}

	void bnet_impl_detail_FixedString_Append_300_uint64(const char* apText, size_t auiLength);   // Append

	std::vector<char, bnet::_impl::StdAllocator<char> > m_kHeap;   // 00
	uint64_t m_uiLength;                                           // 18
	char m_acBuffer[0x28];                                         // 20
};

// src: reasoned (a bnet record of two fixed strings around a 32-bit value; its move assignment is the target)
struct Record
{
	Record& operator=(Record&& arOther);

	LocalDynFixedString kFirst;    // 00
	unsigned int uiValue;               // 68
	DynFixedString kSecond;   // 70
};

Record& Record::operator=(Record&& arOther)
{
	kFirst = static_cast<LocalDynFixedString&&>(arOther.kFirst);
	uiValue = arOther.uiValue;
	kSecond = static_cast<DynFixedString&&>(arOther.kSecond);
	return *this;
}
