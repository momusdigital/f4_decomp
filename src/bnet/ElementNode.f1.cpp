// Functions of bnet/ElementNode in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdlib>
#include <stdlib.h>
#include <new>
#include <utility>
#include <vector>
#include <stdio.h>

// @f4 0x14269cb60
namespace ns_bnet_ElementNode_GetIntegerArray {
struct IntegerArray
{
	int* begin;
	int* end;
	int* capacity;
	unsigned __int64 size;
	int static_values[32];
};

struct ElementRecord
{
	int type;
	char reserved[20];
	char value[48];
};

struct ElementCollection
{
	char reserved[0x30];
	unsigned __int64 count;
	ElementRecord* elements;
};

extern "C" void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

struct StringResult
{
	char* data;
	char reserved_08[8];
	char* end;
	char reserved_18[8];
	char inline_data[128];

	~StringResult()
	{
		if (data)
			bnet_impl_detail_ToValue_ctor_helper(data);
	}

	const char& front() const
	{
		return end - data != 0 ? *data : inline_data[0];
	}
};

namespace std
{
	__declspec(dllimport) __declspec(noreturn) void _Xlength_error(const char*);
}

extern "C"
{
	void std_vector_int_bnet_impl_StdAllocator_int_Reallocate(IntegerArray*, unsigned __int64);
	void std_vector_int_bnet_impl_StdAllocator_int_Reserve(IntegerArray*, int);
	void std_vector_int_bnet_impl_StdAllocator_int_push_back_BSBNetAccountManager_2(IntegerArray*, int*);
	StringResult* bnet_BasicSubString_char_str(char*, StringResult*);
	void bnet_impl_FixedVector_CopyStaticToDynamic_int_32(IntegerArray*, unsigned __int64);
	int bnet_ElementNode_GetNodeReference(void*, char*, ElementCollection**, int);
}

// bnet::ElementNode::GetIntegerArray<bnet::_impl::FixedVector<int,32,1,bnet::_impl::StdAllocator<int>>>(char*,bnet::_impl::FixedVector<int,32,1,bnet::_impl::StdAllocator<int>>&) // src: PDB 1.10.155
extern "C" int bnet_ElementNode_GetIntegerArray(void* element_node, char* name, IntegerArray& values)
{
	if (values.begin != values.end)
		values.end = values.begin;
	values.size = 0;

	ElementCollection* collection;
	int result = bnet_ElementNode_GetNodeReference(element_node, name, &collection, 2);
	if (result == 0)
	{
		ElementRecord* element = collection->elements;
		unsigned __int64 element_count = collection->count;
		unsigned __int64 available = values.begin != values.end ? values.capacity - values.begin : 32;
		if (element_count > available && static_cast<unsigned __int64>(values.capacity - values.begin) < element_count)
		{
			if (element_count > 0x3FFFFFFFFFFFFFFFULL)
				std::_Xlength_error("vector<T> too long");
			std_vector_int_bnet_impl_StdAllocator_int_Reallocate(&values, element_count);
		}

		if (element != collection->elements + collection->count)
		{
			do
			{
				if (element->type != 4)
					return 24;

				int parsed_value;
				int vector_value;
				{
					StringResult string_result;
					parsed_value = atoi(&bnet_BasicSubString_char_str(element->value, &string_result)->front());
					vector_value = parsed_value;
				}

				if (values.begin != values.end)
				{
					if (&vector_value >= values.end || values.begin > &vector_value)
					{
						if (values.end == values.capacity)
							std_vector_int_bnet_impl_StdAllocator_int_Reserve(&values, 1);
						if (values.end != nullptr)
							*values.end = parsed_value;
					}
					else
					{
						__int64 source_index = &vector_value - values.begin;
						if (values.end == values.capacity)
							std_vector_int_bnet_impl_StdAllocator_int_Reserve(&values, 1);
						if (values.end != nullptr)
							*values.end = values.begin[source_index];
					}
					++values.end;
					values.size = values.end - values.begin;
				}
				else
				{
					unsigned __int64 new_size = values.size + 1;
					if (new_size > 32)
					{
						bnet_impl_FixedVector_CopyStaticToDynamic_int_32(&values, new_size);
						std_vector_int_bnet_impl_StdAllocator_int_push_back_BSBNetAccountManager_2(&values, &vector_value);
						values.size = values.end - values.begin;
					}
					else
					{
						int* destination = &values.static_values[new_size - 1];
						if (destination != nullptr)
							*destination = parsed_value;
						++values.size;
					}
				}

				element++;
			} while (element != collection->elements + collection->count);
		}
	}
	return result;
}
}   // namespace ns_bnet_ElementNode_GetIntegerArray

// @f4 0x14269f800
namespace ns_bnet_ElementNode_GetDouble {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(char* allocation);

namespace bnet { namespace _impl {
template <class T> class StdAllocator;

// Template name and arguments come from the Append symbol. Field names are inferred.
namespace _detail {
template <class T, unsigned N, int, int, class Allocator>
class FixedString
{
public:
    T* allocation;
    T* end;
    T* capacityEnd;
    size_t uiUnknown18;  // meaning unknown
    T inlineText[N];  // Inline character storage.

    ~FixedString()
    {
        if (allocation)
            bnet_impl_detail_ToValue_ctor_helper(allocation);
    }

    const char* GetText() const
    {
        const size_t capacity = capacityEnd - allocation;
        return capacity ? allocation : inlineText;
    }
};
}}}

typedef bnet::_impl::_detail::FixedString<char, 128, 1, 1, bnet::_impl::StdAllocator<char> > FixedString128;

// Guessed name: a pointer and length into the source text.
struct TextRange
{
    const char* data;
    size_t length;
    FixedString128 bnet_BasicSubString_char_str() const;
};

int bnet_ElementNode_GetNodeValue(void* context, const char* path, TextRange* range, int expectedType);

// src: reasoned from the numeric element lookup and decimal conversion
int ReadDoubleElement(void* context, const char* path, double* result)
{
    TextRange range = {};
    const int status = bnet_ElementNode_GetNodeValue(context, path, &range, 4);
    if (status == 0)
        *result = strtod(range.bnet_BasicSubString_char_str().GetText(), nullptr);
    return status;
}
}   // namespace ns_bnet_ElementNode_GetDouble

// @f4 0x14269f8a0
namespace ns_bnet_ElementNode_GetInteger {
extern "C" {
    extern void* const bnet_impl_detail_ToValue_ctor_helper;
}

namespace bnet {
namespace _impl {

template <class T>
class StdAllocator {
public:
    typedef T value_type;
};

namespace _detail {

template <class CharT, size_t N, int A, int B, class Allocator = bnet::_impl::StdAllocator<CharT> >
class FixedString {
public:
    CharT* _Myfirst;
    CharT* _Mylast;
    CharT* _Myend;
    unsigned __int64 m_length;
    CharT m_buffer[N];

    ~FixedString() throw() {
        if (_Myfirst) {
            ((void (*)(void*))bnet_impl_detail_ToValue_ctor_helper)(_Myfirst);
        }
    }

    const CharT* c_str() const {
        return (_Myend - _Myfirst != 0) ? _Myfirst : m_buffer;
    }
};

} // namespace _detail
} // namespace _impl
} // namespace bnet

typedef bnet::_impl::_detail::FixedString<char, 128, 1, 1> FixedStr128;

struct StringSlice {
    const char* ptr;
    size_t len;

    FixedStr128 bnet_BasicSubString_char_str() const;
};

extern "C" int bnet_ElementNode_GetNodeValue(const void* node, const char* path, StringSlice* out, int type);

// bnet_ElementNode_GetInteger  // src: reasoned (bnet::ElementNode integer getter)
int bnet_ElementNode_GetInteger(const void* node, const char* path, int* outValue) {
    StringSlice slice;
    slice.ptr = 0;
    slice.len = 0;
    int err = bnet_ElementNode_GetNodeValue(node, path, &slice, 4);
    if (err == 0) {
        const char* p = slice.ptr;
        const char* end = p + slice.len;
        for (; p < end; ++p) {
            if (*p == '.') {
                return 20;
            }
        }

        *outValue = atoi(slice.bnet_BasicSubString_char_str().c_str());
    }
    return err;
}
}   // namespace ns_bnet_ElementNode_GetInteger

// @f4 0x14269f970
namespace ns_bnet_ElementNode_GetLong {
// The allocator entry the network library frees a character buffer with.
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

// The dynamic character buffer of a fixed string: three pointers into the allocation.
// src: PDB 1.10.155 bnet::_impl::FixedString
struct CharBuffer
{
    __int64 capacity() const { return m_capacityEnd - m_begin; }

    ~CharBuffer()
    {
        if (m_begin)
        {
            bnet_impl_detail_ToValue_ctor_helper(m_begin);
            m_begin = 0;
            m_end = 0;
            m_capacityEnd = 0;
        }
    }

    char* m_begin;        // 0x00
    char* m_end;          // 0x08
    char* m_capacityEnd;  // 0x10
};

// A character string that keeps short text in the object itself.
// src: PDB 1.10.155 bnet::_impl::_detail::FixedString<char,128,1,1>
struct FixedString
{
    char* c_str()
    {
        return m_dynamicBuffer.capacity() == 0 ? m_buffer : m_dynamicBuffer.m_begin;
    }

    CharBuffer m_dynamicBuffer;   // 0x00
    unsigned __int64 m_length;    // 0x18
    char m_buffer[0x80];          // 0x20
};

// A range of characters inside a parsed document.
// src: PDB 1.10.155 bnet::BasicSubString<char>
struct BasicSubString
{
    BasicSubString() : m_begin(0), m_length(0) {}

    FixedString bnet_BasicSubString_char_str() const;

    char* m_begin;              // 0x00
    unsigned __int64 m_length;  // 0x08
};

// An element of a parsed document.
// src: PDB 1.10.155 bnet::ElementNode
namespace bnet
{
    struct ElementNode
    {
        int bnet_ElementNode_GetNodeValue(char* name, BasicSubString& value, int kind);
        int GetLong(char* name, long& value);
    };
}

// Reads the child element `name` as a whole number; a decimal point means it is not one.
// src: PDB 1.10.155 bnet::ElementNode::GetLong(char*,long&)
int bnet::ElementNode::GetLong(char* name, long& value)
{
    BasicSubString text;
    int result = bnet_ElementNode_GetNodeValue(name, text, 4);
    if (result == 0)
    {
        char* current = text.m_begin;
        char* last = text.m_begin + text.m_length;
        while (current < last)
        {
            if (*current == '.')
                return 21;
            ++current;
        }

        value = strtol(text.bnet_BasicSubString_char_str().c_str(), 0, 10);
    }
    return result;
}
}   // namespace ns_bnet_ElementNode_GetLong

// @f4 0x14269fa40
namespace ns_bnet_ElementNode_GetLongLong {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(char* allocation);

namespace bnet { namespace _impl {
template <class T> class StdAllocator;

// Template name and arguments from the RTTI; field names are guesses from their use.
template <unsigned N, int, int, class Allocator>
class FixedString
{
public:
    char* allocation;
    char* end;
    char* capacityEnd;
    size_t uiUnknown18;  // meaning unknown
    char inlineText[N];

    ~FixedString()
    {
        if (allocation)
            bnet_impl_detail_ToValue_ctor_helper(allocation);
    }

    const char* GetText() const
    {
        const size_t capacity = capacityEnd - allocation;
        return capacity ? allocation : inlineText;
    }
};
}}

typedef bnet::_impl::FixedString<128, 1, 1, bnet::_impl::StdAllocator<char> > FixedString128;

// Guessed name: a pointer and length into the source text.
struct TextRange
{
    const char* data;
    size_t length;
    FixedString128 bnet_BasicSubString_char_str() const;
};

int bnet_ElementNode_GetNodeValue(void* context, const char* path, TextRange* range, int expectedType);

// src: reasoned from numeric element lookup and signed decimal conversion
int ReadInt64Element(void* context, const char* path, __int64* result)
{
    TextRange range = {};
    const int status = bnet_ElementNode_GetNodeValue(context, path, &range, 4);
    if (status == 0) {
        const char* current = range.data;
        const char* end = current + range.length;
        for (; current < end; ++current) {
            if (*current == '.')
                return 23;
        }

        *result = _strtoi64(range.bnet_BasicSubString_char_str().GetText(), nullptr, 10);
    }
    return status;
}
}   // namespace ns_bnet_ElementNode_GetLongLong

// @f4 0x14269fb20
namespace ns_bnet_ElementNode_GetNodeReference {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

namespace bnet
{
    enum JsonError
    {
        JSON_SUCCESS = 0,
        JSON_ERROR_INVALID_TYPE = 0x1c,
        JSON_ERROR_EMPTY_PATH = 0x1e,
        JSON_ERROR_NO_CHILDREN = 0x1f,
        JSON_ERROR_WRONG_TYPE = 0x20,
        JSON_ERROR_NOT_FOUND = 0x21,
        JSON_ERROR_NULL = 0x22,
    };

    enum JsonElementType
    {
        JSON_TYPE_OBJECT = 1,
        JSON_TYPE_ARRAY = 2,
        JSON_TYPE_NULL = 6,
    };

    // A pointer/length pair into the parsed JSON text.
    struct StringRef
    {
        StringRef() {}
        StringRef(const StringRef& arOther)
        {
            const char* apData = arOther.pData;
            const size_t uiSize = arOther.uiLength;
            pData = apData;
            uiLength = uiSize;
        }

        const char* pData;
        size_t uiLength;
    };

    struct JsonElement;

    // The children of an element: their allocator, their count and the array itself.
    struct JsonChildArray
    {
        void* pAllocator;
        size_t uiCount;
        JsonElement* pNodes;

        const JsonElement* begin() const { return pNodes; }
        const JsonElement* end() const;
    };

    struct JsonElement
    {
        JsonElementType eType;
        StringRef kName;
        StringRef kValue;
        JsonChildArray kChildren;
        void* pPool;
    };

    inline const JsonElement* JsonChildArray::end() const { return pNodes + uiCount; }

    // A dotted path split into its parts: inline storage for short paths, a heap buffer for long ones.
    struct PathParts
    {
        StringRef* pBegin;
        StringRef* pEnd;
        StringRef* pCapacityEnd;
        size_t uiCount;
        StringRef akInlineParts[10];

        PathParts() : pBegin(0), pEnd(0), pCapacityEnd(0), uiCount(0) {}
        ~PathParts()
        {
            if (pBegin)
                bnet_impl_detail_ToValue_ctor_helper(pBegin);
        }

        const StringRef& GetPart(size_t uiIndex) const
        {
            return pBegin != pEnd ? pBegin[uiIndex] : akInlineParts[uiIndex];
        }
    };
}

using namespace bnet;

// Q14: the splitter only writes through its own arguments (what the original build knew of its unit); keeps the parts cached
__declspec(noalias) void bnet_ElementNode_TokenizeString(const char* apPath, char acSeparator, PathParts& arParts);
const JsonElement* std_Find_if_bnet_ElementNode_bnet_KeyIs(const JsonElement* apFirst, const JsonElement* apEnd, StringRef akKey);

// src: reasoned name 0x14269fb20: resolves a dotted path from a parsed JSON element to the element it names and
// checks its type (sibling of GetJsonElementValue, 0x14269fcc0, which returns the element's value instead).
JsonError GetJsonElement(const JsonElement* apElement, const char* apPath, const JsonElement** appResult, JsonElementType aeType)
{
    if (aeType != JSON_TYPE_OBJECT && aeType != JSON_TYPE_ARRAY)
        return JSON_ERROR_INVALID_TYPE;
    if (*apPath == '\0')
    {
        if (aeType != JSON_TYPE_OBJECT && apElement->eType != JSON_TYPE_ARRAY)
            return JSON_ERROR_INVALID_TYPE;
        *appResult = apElement;
        return JSON_SUCCESS;
    }

    PathParts kParts;
    bnet_ElementNode_TokenizeString(apPath, '.', kParts);
    const size_t uiCount = kParts.uiCount;
    if (uiCount == 0)
        return JSON_ERROR_EMPTY_PATH;

    unsigned int i = 0;
    if (apElement->kChildren.uiCount == 0)
        return JSON_ERROR_NO_CHILDREN;

    const JsonElement* pFirst = apElement->kChildren.begin();
    const JsonElement* pLast = apElement->kChildren.end();

    const JsonElement* pFound;
    for (;;)
    {
        const JsonElement* pChild = std_Find_if_bnet_ElementNode_bnet_KeyIs(pFirst, pLast, kParts.GetPart(i));
        if (pChild == pLast)
            return JSON_ERROR_NOT_FOUND;
        if (uiCount == i + 1)
        {
            pFound = pChild;
            break;
        }
        if (pChild->kChildren.uiCount == 0)
            return JSON_ERROR_NOT_FOUND;
        ++i;
        pFirst = pChild->kChildren.begin();
        pLast = pChild->kChildren.end();
    }

    if (aeType == JSON_TYPE_ARRAY)
    {
        if (pFound->eType == JSON_TYPE_NULL)
            return JSON_ERROR_NULL;
        if (pFound->eType != JSON_TYPE_ARRAY)
            return JSON_ERROR_WRONG_TYPE;
    }
    *appResult = pFound;
    return JSON_SUCCESS;
}
}   // namespace ns_bnet_ElementNode_GetNodeReference

// @f4 0x14269fcc0
namespace ns_bnet_ElementNode_GetNodeValue {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* apBlock);
extern void* (*bnet_impl_Memory_s_allocator)(size_t auiSize);

namespace bnet {
namespace _impl {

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

enum JsonError
{
    kJsonSuccess = 0,
    kJsonEmptyPath = 30,
    kJsonNoChildren = 31,
    kJsonWrongType = 32,
    kJsonElementNotFound = 33,
    kJsonNullElement = 34
};

enum JsonElementType
{
    kJsonTypeNull = 6
};

struct StringRef
{
    StringRef() {}
    StringRef(const StringRef& arOther)
        : pData(arOther.pData), uiLength(arOther.uiLength) {}
    const char* pData;
    size_t uiLength;
};

struct JsonElement;

template <typename T>
struct JsonChildArray
{
    void* pAllocator;
    size_t uiCount;
    T* pNodes;

    size_t size() const { return uiCount; }
    bool empty() const { return uiCount == 0; }
    const T* begin() const { return pNodes; }
    const T* end() const;
};

struct JsonElement
{
    JsonElementType eType;
    StringRef kName;
    StringRef kValue;
    JsonChildArray<JsonElement> kChildren;
    void* pPool;
};

template <typename T>
inline const T* JsonChildArray<T>::end() const
{
    return pNodes + uiCount;
}

struct LocalPathParts
{
    std::vector<StringRef, _impl::StdAllocator<StringRef> > kHeap;
    size_t uiCount;
    StringRef akInlineParts[10];

    LocalPathParts() : uiCount(0) {}
    const StringRef& operator[](size_t auiIndex) const
    {
        return !kHeap.empty() ? kHeap[auiIndex] : akInlineParts[auiIndex];
    }
    size_t size() const { return uiCount; }
    void clear()
    {
        if (!kHeap.empty())
            kHeap.clear();
        uiCount = 0;
    }
    void MigrateToDynamic(size_t auiCount)
    {
        kHeap.reserve(auiCount);
        for (size_t i = 0; i < uiCount; ++i)
            kHeap.push_back(akInlineParts[i]);
    }
    void push_back(const StringRef& arValue)
    {
        if (!kHeap.empty()) {
            kHeap.push_back(arValue);
            uiCount = kHeap.size();
        } else if (uiCount + 1 > 10) {
            MigrateToDynamic(uiCount + 1);
            kHeap.push_back(arValue);
            uiCount = kHeap.size();
        } else {
            akInlineParts[uiCount++] = arValue;
        }
    }
};

}  // namespace bnet

size_t bnet_impl_StringUtil_CodePointLength_char(const char* apText);

// Q14: Defined in-unit (as in the original TU) so intra-TU alias analysis proves PathParts does not escape across std_Find_if_bnet_ElementNode_bnet_KeyIs.
void bnet_ElementNode_TokenizeString(const char* apText, char acSeparator, bnet::LocalPathParts& arParts)
{
    arParts.clear();
    size_t uiStart = 0;
    size_t i = 0;
    for (; i < bnet_impl_StringUtil_CodePointLength_char(apText); ++i) {
        if (apText[i] == acSeparator) {
            bnet::StringRef kPart;
            kPart.pData = apText + uiStart;
            kPart.uiLength = i - uiStart;
            arParts.push_back(kPart);
            uiStart = i + 1;
        }
    }
    if (i != uiStart) {
        bnet::StringRef kPart;
        kPart.pData = apText + uiStart;
        kPart.uiLength = i - uiStart;
        arParts.push_back(kPart);
    }
}

const bnet::JsonElement* std_Find_if_bnet_ElementNode_bnet_KeyIs(
    const bnet::JsonElement* apFirst,
    const bnet::JsonElement* apLast,
    bnet::StringRef akName);

// Q14: Models the inlined std::find_if wrapper (0x14269f060) forwarding its by-value predicate to std::_Find_if (0x14269ee10).
inline const bnet::JsonElement* FindChildByName(
    const bnet::JsonElement* apFirst,
    const bnet::JsonElement* apLast,
    bnet::StringRef akName)
{
    return std_Find_if_bnet_ElementNode_bnet_KeyIs(apFirst, apLast, akName);
}

// src: reasoned name 0x14269fcc0: walks a dotted path from a parsed JSON element and extracts its raw value when its type matches.
bnet::JsonError GetJsonElementValue(
    const bnet::JsonElement* apNode,
    const char* apPath,
    bnet::StringRef& arValue,
    bnet::JsonElementType aeExpectedType)
{
    using namespace bnet;

    if (!*apPath) {
        if (apNode->eType == kJsonTypeNull)
            return kJsonNullElement;
        if (apNode->eType != aeExpectedType)
            return kJsonWrongType;
        arValue = apNode->kValue;
        return kJsonSuccess;
    }

    LocalPathParts kParts;
    bnet_ElementNode_TokenizeString(apPath, '.', kParts);
    if (kParts.size() == 0)
        return kJsonEmptyPath;
    if (apNode->kChildren.empty())
        return kJsonNoChildren;

    const JsonElement* pFirst = apNode->kChildren.begin();
    const JsonElement* pEnd = apNode->kChildren.end();
    const JsonElement* pFound = 0;
    for (size_t i = 0;;) {
        const JsonElement* pChild = FindChildByName(pFirst, pEnd, kParts[i]);
        if (pChild == pEnd)
            return kJsonElementNotFound;
        if (kParts.size() == i + 1) {
            pFound = pChild;
            break;
        }
        if (pChild->kChildren.empty())
            return kJsonElementNotFound;
        ++i;
        pFirst = pChild->kChildren.begin();
        pEnd = pChild->kChildren.end();
    }

    if (pFound->eType == kJsonTypeNull)
        return kJsonNullElement;
    if (pFound->eType != aeExpectedType)
        return kJsonWrongType;
    arValue = pFound->kValue;
    return kJsonSuccess;
}
}   // namespace ns_bnet_ElementNode_GetNodeValue

// @f4 0x14269ff50
namespace ns_bnet_ElementNode_GetSizeType {
extern char str_Iu[];
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* p);

namespace std
{
    // src: STL <vector> (VS2012), reduced to what this function uses
    template <class T, class Alloc>
    class vector
    {
    public:
        ~vector()
        {
            if (_Myfirst)
                Alloc().deallocate(_Myfirst, _Myend - _Myfirst);
        }

        T* _Myfirst;
        T* _Mylast;
        T* _Myend;
    };
}

namespace bnet
{
namespace _impl
{
    // src: RTTI (bnet::_impl::StdAllocator<T>, reduced)
    template <class T>
    class StdAllocator
    {
    public:
        void deallocate(T* p, size_t) { bnet_impl_detail_ToValue_ctor_helper(p); }
    };

namespace _detail
{
    // src: PC_PDB_2019 (bnet::_impl::_detail::FixedString<CharT, N, ?, ?, Alloc>, reduced)
    template <class CharT, int N, int A, int B, class Alloc>
    class FixedString
    {
    public:
        const CharT* c_str() const
        {
            return (m_dynamicBuffer._Myend - m_dynamicBuffer._Myfirst) != 0 ? m_dynamicBuffer._Myfirst : m_buffer;
        }

        std::vector<CharT, Alloc> m_dynamicBuffer;   // 00
        unsigned __int64 m_length;                  // 18
        CharT m_buffer[N];                          // 20
    };
}

    struct StringView
    {
        _detail::FixedString<char, 32, 1, 1, StdAllocator<char> > bnet_BasicSubString_str_32() const;

        bool Contains(char c) const
        {
            for (const char* p = m_data; p < m_data + m_length; ++p)
            {
                if (*p == c)
                    return true;
            }
            return false;
        }

        const char* m_data;
        unsigned __int64 m_length;
    };
}
}

int bnet_ElementNode_GetNodeValue(const void* apObject, const char* apKey, bnet::_impl::StringView* apValue, int aiType);

int bnet_ElementNode_GetSizeType(const void* apObject, const char* apKey, unsigned __int64* apValue)
{
    bnet::_impl::StringView kView = { 0, 0 };
    int iResult = bnet_ElementNode_GetNodeValue(apObject, apKey, &kView, 4);
    if (iResult == 0)
    {
        if (kView.Contains('.') || kView.Contains('-'))
            return 22;
        sscanf_s(kView.bnet_BasicSubString_str_32().c_str(), str_Iu, apValue);
    }
    return iResult;
}
}   // namespace ns_bnet_ElementNode_GetSizeType

// @f4 0x1426a0070
namespace ns_bnet_ElementNode_GetUnsignedLongLong {
// bnet_ElementNode_GetUnsignedLongLong: Bethesda.net library helper. Reads a string field as a decimal unsigned 64-bit number; a
// fraction ('.') or a sign ('-') is rejected with EINVAL (22).

extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* p);

namespace std
{
    // src: STL <vector> (VS2012), reduced to what this function uses
    template <class T, class Alloc>
    class vector
    {
    public:
        ~vector()
        {
            if (_Myfirst)
                Alloc().deallocate(_Myfirst, _Myend - _Myfirst);
        }

        T* _Myfirst;
        T* _Mylast;
        T* _Myend;
    };
}

namespace bnet
{
namespace _impl
{
    // src: RTTI (bnet::_impl::StdAllocator<T>, reduced)
    template <class T>
    class StdAllocator
    {
    public:
        void deallocate(T* p, size_t) { bnet_impl_detail_ToValue_ctor_helper(p); }
    };


namespace _detail
{
    // src: PC_PDB_2019 (bnet::_impl::_detail::FixedString<CharT, N, ?, ?, Alloc>, reduced)
    template <class CharT, int N, int A, int B, class Alloc>
    class FixedString
    {
    public:
        const CharT* c_str() const
        {
            return (m_dynamicBuffer._Myend - m_dynamicBuffer._Myfirst) != 0 ? m_dynamicBuffer._Myfirst : m_buffer;
        }

        std::vector<CharT, Alloc> m_dynamicBuffer;   // 00
        unsigned __int64 m_length;                  // 18
        CharT m_buffer[N];                          // 20
    };
}
}
}

namespace bnet
{
namespace _impl
{
    struct StringView
    {
        _detail::FixedString<char, 128, 1, 1, StdAllocator<char> > bnet_BasicSubString_char_str() const;

        bool Contains(char c) const
        {
            for (const char* p = m_data; p < m_data + m_length; ++p)
            {
                if (*p == c)
                    return true;
            }
            return false;
        }

        const char* m_data;
        unsigned __int64 m_length;
    };
}
}

typedef bnet::_impl::_detail::FixedString<char, 128, 1, 1, bnet::_impl::StdAllocator<char> > FixedString128;

int bnet_ElementNode_GetNodeValue(const void* apObject, const char* apKey, bnet::_impl::StringView* apValue, int aiType);

int bnet_ElementNode_GetUnsignedLongLong(const void* apObject, const char* apKey, unsigned __int64* apValue)
{
    bnet::_impl::StringView kView = { 0, 0 };
    int iResult = bnet_ElementNode_GetNodeValue(apObject, apKey, &kView, 4);
    if (iResult == 0)
    {
        if (kView.Contains('.') || kView.Contains('-'))
            return 22;
        *apValue = _strtoui64(kView.bnet_BasicSubString_char_str().c_str(), 0, 10);
    }
    return iResult;
}
}   // namespace ns_bnet_ElementNode_GetUnsignedLongLong
