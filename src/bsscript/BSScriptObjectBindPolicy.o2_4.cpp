// Functions of bsscript/BSScriptObjectBindPolicy in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <algorithm>
#include <utility>
#include <stdint.h>

// @f4 0x142680240
namespace ns_std_Adjust_heap_HttpHeader {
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

void std_Push_heap_HttpHeader(HttpHeaderT* apFirst, __int64 aiHole, __int64 aiTop, HttpHeaderT&& arValue);

void std_Adjust_heap_HttpHeader(HttpHeaderT* apFirst, __int64 aiHole, __int64 aiBottom, HttpHeaderT&& arValue)
{
	__int64 iTop = aiHole;
	__int64 iIdx = 2 * aiHole + 2;
	for (; iIdx < aiBottom; iIdx = 2 * iIdx + 2) {
		if (*(apFirst + iIdx) < *(apFirst + (iIdx - 1)))
			--iIdx;
		*(apFirst + aiHole) = std::move(*(apFirst + iIdx));
		aiHole = iIdx;
	}
	if (iIdx == aiBottom) {
		*(apFirst + aiHole) = std::move(*(apFirst + (aiBottom - 1)));
		aiHole = aiBottom - 1;
	}
	std_Push_heap_HttpHeader(apFirst, aiHole, iTop, std::move(arValue));
}
}   // namespace ns_std_Adjust_heap_HttpHeader

// @f4 0x142680450
namespace ns_std_Insertion_sort1_HttpHeader {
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

template void std::_Insertion_sort1<bnet::HttpHeader<bnet::BasicSubString<char>, bnet::BasicSubString<char> >*, bnet::HttpHeader<bnet::BasicSubString<char>, bnet::BasicSubString<char> > >(bnet::HttpHeader<bnet::BasicSubString<char>, bnet::BasicSubString<char> >*, bnet::HttpHeader<bnet::BasicSubString<char>, bnet::BasicSubString<char> >*, bnet::HttpHeader<bnet::BasicSubString<char>, bnet::BasicSubString<char> >*);
}   // namespace ns_std_Insertion_sort1_HttpHeader

// @f4 0x142680b50
namespace ns_std_Push_heap_HttpHeader {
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

template void std::_Push_heap<bnet::HttpHeader<bnet::BasicSubString<char>, bnet::BasicSubString<char> >*, __int64, bnet::HttpHeader<bnet::BasicSubString<char>, bnet::BasicSubString<char> >>(bnet::HttpHeader<bnet::BasicSubString<char>, bnet::BasicSubString<char> >*, __int64, __int64, bnet::HttpHeader<bnet::BasicSubString<char>, bnet::BasicSubString<char> >&&);
}   // namespace ns_std_Push_heap_HttpHeader

// @f4 0x1426deb10
namespace ns_std_Adjust_heap_bnet_ElementNode_int64_bnet_ElementNode_lessThanKey {
int bnet_impl_StringUtil_Compare_char_uint64(const char* apFirst, const char* apSecond, unsigned __int64 auiCount);   // std::char_traits<char>::compare

// A view of a string: where it is and how long.
struct StringRef {
    const char* data() const { return pText; }
    unsigned __int64 size() const { return uiLength; }
    int compare(const StringRef& arOther) const
    {
        int iResult = bnet_impl_StringUtil_Compare_char_uint64(data(), arOther.data(), std::min(size(), arOther.size()));
        if (iResult == 0 && size() != arOther.size())
            return size() > arOther.size() ? 1 : -1;
        return iResult;
    }

    const char* pText;
    unsigned __int64 uiLength;
};

struct ElementNode;

// A node's children: their count and where they are; moving hands them over.
struct ChildArray {
    ChildArray& operator=(ChildArray&& arOther)
    {
        uiCount = arOther.uiCount;
        pNodes = arOther.pNodes;
        arOther.uiCount = 0;
        arOther.pNodes = 0;
        return *this;
    }

    unsigned __int64 uiCount;
    ElementNode* pNodes;
};

// One node of a parsed reply (0x48 bytes); moving it hands its children over.
struct ElementNode {
    ElementNode& operator=(ElementNode&& arOther)
    {
        iType = arOther.iType;
        kName = arOther.kName;
        kValue = arOther.kValue;
        uiValue = arOther.uiValue;
        kChildren = std::move(arOther.kChildren);
        pParent = arOther.pParent;
        return *this;
    }

    int iType;                                  // 0x00
    StringRef kName;                  // 0x08
    StringRef kValue;                 // 0x18
    unsigned __int64 uiValue;                   // 0x28
    ChildArray kChildren;             // 0x30

    ElementNode* pParent;             // 0x40
};

// Orders nodes by their names.
struct NameLess {
    bool operator()(const ElementNode& arLeft, const ElementNode& arRight) const
    {
        return arLeft.kName.compare(arRight.kName) < 0;
    }
};

void std_Push_heap_bnet_ElementNode_int64_bnet_ElementNode_lessThanKey(ElementNode* apFirst, __int64 aiHole, __int64 aiTop, ElementNode&& arValue, NameLess akPred);   // std::_Push_heap

// src: reasoned name 0x1426deb10: std::_Adjust_heap over the nodes ordered by name (Visual C++ 2012 <algorithm>).
void std_Adjust_heap_bnet_ElementNode_int64_bnet_ElementNode_lessThanKey(ElementNode* _First, __int64 _Hole, __int64 _Bottom, ElementNode&& _Val, NameLess _Pred)
{
    __int64 _Top = _Hole;
    __int64 _Idx = 2 * _Hole + 2;

    for (; _Idx < _Bottom; _Idx = 2 * _Idx + 2) {
        if (_Pred(*(_First + _Idx), *(_First + (_Idx - 1))))
            --_Idx;
        *(_First + _Hole) = std::move(*(_First + _Idx));
        _Hole = _Idx;
    }

    if (_Idx == _Bottom) {
        *(_First + _Hole) = std::move(*(_First + (_Bottom - 1)));
        _Hole = _Bottom - 1;
    }
    std_Push_heap_bnet_ElementNode_int64_bnet_ElementNode_lessThanKey(_First, _Hole, _Top, std::move(_Val), _Pred);
}
}   // namespace ns_std_Adjust_heap_bnet_ElementNode_int64_bnet_ElementNode_lessThanKey

// @f4 0x1426df570
namespace ns_std_Push_heap_bnet_ElementNode_int64_bnet_ElementNode_lessThanKey {
int bnet_impl_StringUtil_Compare_char_uint64(const void* a, const void* b, unsigned __int64 n);

namespace bnet {

class NodeChildren
{
public:
    NodeChildren& operator=(NodeChildren&& rhs)
    {
        m_pBegin = rhs.m_pBegin;
        m_pEnd = rhs.m_pEnd;
        rhs.m_pBegin = 0;
        rhs.m_pEnd = 0;
        return *this;
    }

    void* m_pBegin;
    void* m_pEnd;
};

class ElementNode
{
public:
    ElementNode& operator=(ElementNode&& rhs)
    {
        m_uiType = rhs.m_uiType;
        m_pKey = rhs.m_pKey;
        m_uiKeyLength = rhs.m_uiKeyLength;
        m_uiValue0 = rhs.m_uiValue0;
        m_uiValue1 = rhs.m_uiValue1;
        m_uiValue2 = rhs.m_uiValue2;
        m_kChildren = static_cast<NodeChildren&&>(rhs.m_kChildren);
        m_uiFlags = rhs.m_uiFlags;
        return *this;
    }

    unsigned __int64 KeyLength() const { return m_uiKeyLength; }

    unsigned int m_uiType;
    const char* m_pKey;
    unsigned __int64 m_uiKeyLength;
    unsigned __int64 m_uiValue0;
    unsigned __int64 m_uiValue1;
    unsigned __int64 m_uiValue2;
    NodeChildren m_kChildren;
    unsigned __int64 m_uiFlags;
};

}

struct lessThanKey
{
    static int Compare(const bnet::ElementNode& kLeft, const bnet::ElementNode& kRight)
    {
        int iResult = bnet_impl_StringUtil_Compare_char_uint64(kLeft.m_pKey, kRight.m_pKey, std::min(kLeft.KeyLength(), kRight.KeyLength()));
        if (iResult == 0)
        {
            if (kLeft.m_uiKeyLength != kRight.m_uiKeyLength)
                return kLeft.m_uiKeyLength > kRight.m_uiKeyLength ? 1 : -1;
        }
        return iResult;
    }

    bool operator()(const bnet::ElementNode& kLeft, const bnet::ElementNode& kRight) const
    {
        return Compare(kLeft, kRight) < 0;
    }
};

void std_Push_heap_bnet_ElementNode_int64_bnet_ElementNode_lessThanKey(bnet::ElementNode* pFirst, __int64 lHole, __int64 lTop, bnet::ElementNode&& kVal)
{
    lessThanKey kPred;
    __int64 lIdx = (lHole - 1) / 2;
    while (lTop < lHole && kPred(*(pFirst + lIdx), kVal))
    {
        *(pFirst + lHole) = static_cast<bnet::ElementNode&&>(*(pFirst + lIdx));
        lHole = lIdx;
        lIdx = (lHole - 1) / 2;
    }
    *(pFirst + lHole) = static_cast<bnet::ElementNode&&>(kVal);
}
}   // namespace ns_std_Push_heap_bnet_ElementNode_int64_bnet_ElementNode_lessThanKey

// @f4 0x1426df700
namespace ns_std_Sort_bnet_ElementNode_int64_lessThanKey {
int bnet_impl_StringUtil_Compare_char_uint64(const void* a, const void* b, unsigned __int64 n);

namespace bnet {

class NodeChildren
{
public:
    NodeChildren& operator=(NodeChildren&& rhs)
    {
        m_pBegin = rhs.m_pBegin;
        m_pEnd = rhs.m_pEnd;
        rhs.m_pBegin = 0;
        rhs.m_pEnd = 0;
        return *this;
    }

    void* m_pBegin;
    void* m_pEnd;
};

class ElementNode
{
public:
    ElementNode& operator=(ElementNode&& rhs)
    {
        m_uiType = rhs.m_uiType;
        m_pKey = rhs.m_pKey;
        m_uiKeyLength = rhs.m_uiKeyLength;
        m_uiValue0 = rhs.m_uiValue0;
        m_uiValue1 = rhs.m_uiValue1;
        m_uiValue2 = rhs.m_uiValue2;
        m_kChildren = static_cast<NodeChildren&&>(rhs.m_kChildren);
        m_uiFlags = rhs.m_uiFlags;
        return *this;
    }

    unsigned __int64 KeyLength() const { return m_uiKeyLength; }

    unsigned int m_uiType;
    const char* m_pKey;
    unsigned __int64 m_uiKeyLength;
    unsigned __int64 m_uiValue0;
    unsigned __int64 m_uiValue1;
    unsigned __int64 m_uiValue2;
    NodeChildren m_kChildren;
    unsigned __int64 m_uiFlags;
};

}

struct lessThanKey
{
    static int Compare(const bnet::ElementNode& kLeft, const bnet::ElementNode& kRight)
    {
        int iResult = bnet_impl_StringUtil_Compare_char_uint64(kLeft.m_pKey, kRight.m_pKey, std::min(kLeft.KeyLength(), kRight.KeyLength()));
        if (iResult == 0)
        {
            if (kLeft.m_uiKeyLength != kRight.m_uiKeyLength)
                return kLeft.m_uiKeyLength > kRight.m_uiKeyLength ? 1 : -1;
        }
        return iResult;
    }

    bool operator()(const bnet::ElementNode& kLeft, const bnet::ElementNode& kRight) const
    {
        return Compare(kLeft, kRight) < 0;
    }
};

typedef bnet::ElementNode ElementNodeT;

std::pair<ElementNodeT*, ElementNodeT*> std_Unguarded_partition_bnet_ElementNode_lessThanKey(ElementNodeT* pFirst, ElementNodeT* pLast, lessThanKey kPred);
void std_Make_heap_bnet_ElementNode_int64_bnet_ElementNode_lessThanKey(ElementNodeT* pFirst, ElementNodeT* pLast, lessThanKey kPred, __int64* pDiff, ElementNodeT* pVal);
void std_Sort_heap_bnet_ElementNode_lessThanKey(ElementNodeT* pFirst, ElementNodeT* pLast, lessThanKey kPred);
void std_Insertion_sort1_bnet_ElementNode_lessThanKey_bnet_ElementNode(ElementNodeT* pFirst, ElementNodeT* pLast, lessThanKey kPred, ElementNodeT* pVal);

void std_Sort_bnet_ElementNode_int64_lessThanKey(ElementNodeT* pFirst, ElementNodeT* pLast, __int64 lIdeal, lessThanKey kPred)
{
    __int64 lCount;
    for (; 32 < (lCount = pLast - pFirst) && 0 < lIdeal;)
    {
        std::pair<ElementNodeT*, ElementNodeT*> kMid = std_Unguarded_partition_bnet_ElementNode_lessThanKey(pFirst, pLast, kPred);
        lIdeal /= 2;
        lIdeal += lIdeal / 2;
        if (kMid.first - pFirst < pLast - kMid.second)
        {
            std_Sort_bnet_ElementNode_int64_lessThanKey(pFirst, kMid.first, lIdeal, kPred);
            pFirst = kMid.second;
        }
        else
        {
            std_Sort_bnet_ElementNode_int64_lessThanKey(kMid.second, pLast, lIdeal, kPred);
            pLast = kMid.first;
        }
    }
    if (32 < lCount)
    {
        if (1 < pLast - pFirst)
            std_Make_heap_bnet_ElementNode_int64_bnet_ElementNode_lessThanKey(pFirst, pLast, kPred, 0, 0);
        std_Sort_heap_bnet_ElementNode_lessThanKey(pFirst, pLast, kPred);
    }
    else if (1 < lCount)
    {
        std_Insertion_sort1_bnet_ElementNode_lessThanKey_bnet_ElementNode(pFirst, pLast, kPred, 0);
    }
}
}   // namespace ns_std_Sort_bnet_ElementNode_int64_lessThanKey

// @f4 0x1426df970
namespace ns_std_Unguarded_partition_bnet_ElementNode_lessThanKey {
extern int bnet_impl_StringUtil_Compare_char_uint64(const char* lhs, const char* rhs, unsigned __int64 count); // ?Compare@StringUtil@_impl@bnet@@SAHPEBD0_K@Z (src: PDB 1.10.155)

namespace bnet
{
// src: PDB 1.10.155 (the class name and its template argument, from the callees' public names; there is no type record, so the
// members are offset names: a non-owning view of a character range, the data pointer at 0 and the length at 8)
template <class T>
class BasicSubString
{
public:
    const T*         unknown000;
    unsigned __int64 unknown008;

    unsigned __int64 Length() const { return unknown008; }

    int Compare(const BasicSubString& rhs) const
    {
        int result = bnet_impl_StringUtil_Compare_char_uint64(unknown000, rhs.unknown000, std::min(Length(), rhs.Length()));
        if (result == 0 && Length() != rhs.Length())
            return Length() > rhs.Length() ? 1 : -1;
        return result;
    }
};

// src: PDB 1.10.155 (the class name, from the instance's public name; no type record: the key substring at 8 is measured from the
// code, the rest of the element is gaps named by their offset)
class ElementNode
{
public:
    uint8_t unknown000[8];
    BasicSubString<char> unknown008;
    uint8_t unknown018[0x30];
};
}

// src: PDB 1.10.155 (the predicate's name, from the instance's public name; its call operator compares the elements' key substrings)
struct lessThanKey
{
    bool operator()(const bnet::ElementNode& lhs, const bnet::ElementNode& rhs) const
    {
        return lhs.unknown008.Compare(rhs.unknown008) < 0;
    }
};

extern void std_Median_bnet_ElementNode_lessThanKey(bnet::ElementNode* first, bnet::ElementNode* mid, bnet::ElementNode* last, lessThanKey pred); // ??$_Median@PEAVElementNode@bnet@@UlessThanKey@@@std@@YAXPEAVElementNode@bnet@@00UlessThanKey@@@Z (src: PDB 1.10.155)
extern void std_swap_bnet_ElementNode(bnet::ElementNode& lhs, bnet::ElementNode& rhs); // ??$swap@VElementNode@bnet@@@std@@YAXAEAVElementNode@bnet@@0@Z (src: PDB 1.10.155)

// Unguarded partition of [first, last) around the median element, by the key predicate.
std::pair<bnet::ElementNode*, bnet::ElementNode*> std_Unguarded_partition_bnet_ElementNode_lessThanKey(bnet::ElementNode* first, bnet::ElementNode* last, lessThanKey pred)
{
    bnet::ElementNode* mid = first + (last - first) / 2;
    std_Median_bnet_ElementNode_lessThanKey(first, mid, last - 1, pred);
    bnet::ElementNode* pfirst = mid;
    bnet::ElementNode* plast = pfirst + 1;

    while (first < pfirst && !pred(*(pfirst - 1), *pfirst) && !pred(*pfirst, *(pfirst - 1)))
        --pfirst;
    while (plast < last && !pred(*plast, *pfirst) && !pred(*pfirst, *plast))
        ++plast;

    bnet::ElementNode* gfirst = plast;
    bnet::ElementNode* glast = pfirst;

    for (;;)
    {
        for (; gfirst < last; ++gfirst)
            if (pred(*pfirst, *gfirst))
                ;
            else if (pred(*gfirst, *pfirst))
                break;
            else
                std_swap_bnet_ElementNode(*plast++, *gfirst);
        for (; first < glast; --glast)
            if (pred(*(glast - 1), *pfirst))
                ;
            else if (pred(*pfirst, *(glast - 1)))
                break;
            else
                std_swap_bnet_ElementNode(*--pfirst, *(glast - 1));
        if (glast == first && gfirst == last)
            return std::pair<bnet::ElementNode*, bnet::ElementNode*>(pfirst, plast);

        if (glast == first)
        {
            if (plast != gfirst)
                std_swap_bnet_ElementNode(*pfirst, *plast);
            ++plast;
            std_swap_bnet_ElementNode(*pfirst++, *gfirst++);
        }
        else if (gfirst == last)
        {
            if (--glast != --pfirst)
                std_swap_bnet_ElementNode(*glast, *pfirst);
            std_swap_bnet_ElementNode(*pfirst, *--plast);
        }
        else
            std_swap_bnet_ElementNode(*gfirst++, *--glast);
    }
}
}   // namespace ns_std_Unguarded_partition_bnet_ElementNode_lessThanKey
