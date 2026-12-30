// Functions of Havok/common/base/reflection/typetree/hkTrackerTypeTreeParser in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <new>
#include <limits.h>
#include <stdint.h>
#include "shared/hkSubString.h"
#include "havok_base.h"
#include "types/hkTrackerTypeTreeNode.h"
#include "types/hkTrackerTypeTreeCache.h"

// @f4 0x141ac6290  Havok/common/base/reflection/typetree/hkTrackerTypeTreeParser.cpp:673
namespace ns_hkTrackerTypeTreeParser_parseType_char {


namespace hkString
{
    int strLen(const char* s);
}


class hkTrackerTypeTreeParser
{
public:
    static const hkTrackerTypeTreeNode* parseType(const char* typeName, hkTrackerTypeTreeCache& cache);
    static const hkTrackerTypeTreeNode* parseNewType(const hkSubString& str, hkTrackerTypeTreeCache& cache);
};

// src: PC_PDB_2019 0x141ac6290
const hkTrackerTypeTreeNode* hkTrackerTypeTreeParser::parseType(const char* typeName, hkTrackerTypeTreeCache& cache)
{
    const hkTrackerTypeTreeNode* node;
    if (!cache.getTypeExpressionTree(typeName, &node))
    {
        hkSubString str;
        str.m_start = typeName;
        str.m_end = typeName + hkString::strLen(typeName);
        node = parseNewType(str, cache);
        cache.setTypeExpressionTree(typeName, node);
    }
    return node;
}
}   // namespace ns_hkTrackerTypeTreeParser_parseType_char

// @f4 0x141ac6310  Havok/common/base/reflection/typetree/hkTrackerTypeTreeParser.cpp:689
// Copies the string range [begin, end) into a NUL-terminated scratch buffer taken from the thread's LIFO allocator
// (hkAllocateStack / hkDeallocateStack), runs hkTrackerTypeTreeParser_parseType_char on it with `context`, frees the buffer and returns the
// result. Real names unknown.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot of the thread's router)



template <class T>
T* LocalHkAllocateStack(int n)
{
    hkLifoAllocator& stack = hkMemoryRouter::getInstance().stack();
    return (T*)stack.fastBlockAlloc((n * (int)sizeof(T) + 127) & ~127);
}

template <class T>
void LocalHkDeallocateStack(T* p, int n)
{
    hkMemoryRouter::getInstance().stack().fastBlockFree(p, (n * (int)sizeof(T) + 127) & ~127);
}

// src: Havok (hkString::memCpy)
void hkString_strNcpy(void* dst, const void* src, int n);

struct Context;
void* hkTrackerTypeTreeParser_parseType_char(const char* text, Context* context);

struct StringRange
{
    const char* begin;   // 00
    const char* end;     // 08
};

void* hkTrackerTypeTreeParser_parseType_hkSubString(const StringRange& range, Context* context)
{
    int size = (int)(range.end - range.begin) + 1;
    char* text = LocalHkAllocateStack<char>(size);
    hkString_strNcpy(text, range.begin, (int)(range.end - range.begin));
    text[(int)(range.end - range.begin)] = 0;
    void* result = hkTrackerTypeTreeParser_parseType_char(text, context);
    LocalHkDeallocateStack(text, size);
    return result;
}

// @f4 0x141ac63f0  Havok/common/base/reflection/typetree/hkTrackerTypeTreeParser.cpp:650
struct Pair
{
    Pair() throw() : first(0), second(0) {}
    void* first;
    void* second;
};

struct Entry
{
    uint64_t key;               // 0x00
    Pair pair;        // 0x08
};

struct List
{
    List() throw() : count(0) {}

    int count;                  // 0x00
    int pad04;
    Entry entries[64];    // 0x08
};

struct QueryResult
{
    bool ok;
    char pad01[7];
};

struct Range
{
    Entry* current;
    Entry* last;
};

struct Owner;

void hkTrackerTypeTreeParser_parseTokens(QueryResult* result, Owner* owner, List* list);
void* hkTrackerTypeTreeParser_parseType_TokenRange(Range* range, void* key);

void* hkTrackerTypeTreeParser_parseNewType(Owner* owner, void* key)
{
    List list;
    QueryResult query;
    hkTrackerTypeTreeParser_parseTokens(&query, owner, &list);
    if (!query.ok)
        return 0;
    Range range;
    range.current = &list.entries[0];
    range.last = list.entries + list.count - 1;
    void* found = hkTrackerTypeTreeParser_parseType_TokenRange(&range, key);
    void* result = 0;
    if (range.current == range.last)
        result = found;
    return result;
}

// @f4 0x141ac64b0  Havok/common/base/reflection/typetree/hkTrackerTypeTreeParser.cpp:15
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkTrackerTypeTreeParser_parseTokens {
// src: Havok 2013.2.0 Common/Base/Reflection/TypeTree/hkTrackerTypeTreeParser.cpp:14-172 + PC_PDB_2019 0x141ac64b0
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif

// src: Havok 2013.2.0 Common/Base/Container/SubString/hkSubString.h:18 + hkSubString.inl:16-54
struct hkSubString
{
	__forceinline explicit hkSubString(const char* start, const char* end) : m_start(start), m_end(end) {}
	__forceinline hkSubString(const hkSubString& rhs) : m_start(rhs.m_start), m_end(rhs.m_end) {}
	__forceinline hkSubString() : m_start(0), m_end(0) {}
	__forceinline void operator=(const hkSubString& rhs) { m_start = rhs.m_start; m_end = rhs.m_end; }

	hkBool operator==(const char* rhs) const;

	const char* m_start;   // 0x0
	const char* m_end;     // 0x8
};

// src: Havok 2013.2.0 Common/Base/Reflection/TypeTree/hkTrackerTypeTreeNode.h:14
class hkTrackerTypeTreeNode
{
public:
	enum Type
	{
		TYPE_UNKNOWN,
		TYPE_POINTER,
		TYPE_REFERENCE,
		TYPE_CLASS_TEMPLATE,
		TYPE_INT8,
		TYPE_INT16,
		TYPE_INT32,
		TYPE_INT64,
		TYPE_UINT8,
		TYPE_UINT16,
		TYPE_UINT32,
		TYPE_UINT64,
		TYPE_FLOAT32,
		TYPE_FLOAT64,
		TYPE_BOOL,
		TYPE_VOID,
		TYPE_NAMED,
		TYPE_ENUM,
		TYPE_CLASS,
		TYPE_ARRAY,
		TYPE_INT_VALUE,
		TYPE_END
	};
};

// src: Havok 2013.2.0 Common/Base/Reflection/TypeTree/hkTrackerTypeTreeParser.h:28
class hkTrackerTypeTreeParser
{
public:
	typedef hkTrackerTypeTreeNode::Type Type;

protected:
	enum TokenType
	{
		TOKEN_REFERENCE,
		TOKEN_POINTER,
		TOKEN_IDENTIFIER,
		TOKEN_CLASS,
		TOKEN_ENUM,
		TOKEN_BUILT_IN,
		TOKEN_UNSIGNED,
		TOKEN_SIGNED,
		TOKEN_LT,
		TOKEN_GT,
		TOKEN_COMMA,
		TOKEN_TERMINATOR,
		TOKEN_OPEN_SQUARE,
		TOKEN_CLOSE_SQUARE,
		TOKEN_INT_VALUE
	};

	struct Token
	{
		TokenType m_token;                         // 0x0
		hkTrackerTypeTreeNode::Type m_builtInType; // 0x4
		hkSubString m_string;                      // 0x8
	};

	struct TokenContainer
	{
		void addToken(TokenType tokenType, const hkSubString& string = hkSubString(), hkTrackerTypeTreeNode::Type builtInType = hkTrackerTypeTreeNode::TYPE_UNKNOWN)
		{
			Token& token = m_tokens[m_numTokens++];
			token.m_token = tokenType;
			token.m_string = string;
			token.m_builtInType = builtInType;
		}

		enum { MAX_TOKENS = 64 };

		int m_numTokens;                 // 0x0
		Token m_tokens[MAX_TOKENS];      // 0x8
	};

	static hkBool __cdecl _parseTokens(const hkSubString& str, TokenContainer& container);
	__forceinline static hkBool __cdecl _isLetter(char c)
	{
		return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
	}
	__forceinline static hkBool __cdecl _isDigit(char c)
	{
		return (c >= '0' && c <= '9');
	}
	static hkTrackerTypeTreeNode::Type __cdecl _calcBuiltInType(const hkSubString& subString);
};

// src: Havok 2013.2.0 Common/Base/Reflection/TypeTree/hkTrackerTypeTreeParser.cpp:14-172
hkBool __cdecl hkTrackerTypeTreeParser::_parseTokens(const hkSubString& str, TokenContainer& container)
{
	const char* cur = str.m_start;
	const char* end = str.m_end;

	while (cur < end)
	{
		const char c = *cur++;
		switch (c)
		{
			case '[':
			{
				container.addToken(TOKEN_OPEN_SQUARE);
				break;
			}
			case ']':
			{
				container.addToken(TOKEN_CLOSE_SQUARE);
				break;
			}
			case ',':
			{
				container.addToken(TOKEN_COMMA);
				break;
			}
			case '<':
			{
				container.addToken(TOKEN_LT);
				break;
			}
			case '>':
			{
				container.addToken(TOKEN_GT);
				break;
			}
			case '*':
			{
				container.addToken(TOKEN_POINTER);
				break;
			}
			case '&':
			{
				container.addToken(TOKEN_REFERENCE);
				break;
			}
			case ' ':
			{
				break;
			}
			case '(':
			{
				// a function or method pointer: skip to the matching ')'
				hkUint8 counter = 1;
				while (cur < end && counter != 0)
				{
					if (*cur == '(')
					{
						++counter;
					}
					else if (*cur == ')')
					{
						--counter;
					}
					++cur;
				}
				break;
			}
			default:
			{
				if (c == '-' || _isDigit(c))
				{
					const char* start = cur - 1;
					while (cur < end && _isDigit(*cur)) cur++;

					container.addToken(TOKEN_INT_VALUE, hkSubString(start, cur));
					break;
				}

				if (c == '`')
				{
					// `anonymous namespace' opens with a backtick and closes with a single quote
					while (cur < end && (*cur) != '\'') { cur++; }
					if (cur[0] == '\'')
						cur++;
					break;
				}

				if (_isLetter(c) || c == '_' || c == ':')
				{
					const char* start = cur - 1;
					while (cur < end &&
						(_isLetter(*cur) || _isDigit(*cur) || *cur == ':' || *cur == '_'))
					{
						cur++;
					}

					// strip a leading ::
					if ((cur - start) > 2 && start[0] == ':' && start[1] == ':')
					{
						start += 2;
					}

					hkSubString ident(start, cur);

					if (ident == "const")
					{
						break;
					}
					if (ident == "restrict")
					{
						break;
					}
					if (ident == "enum")
					{
						container.addToken(TOKEN_ENUM, ident);
						break;
					}
					if (ident == "struct" || ident == "class")
					{
						container.addToken(TOKEN_CLASS, ident);
						break;
					}
					if (ident == "unsigned")
					{
						container.addToken(TOKEN_UNSIGNED);
						break;
					}
					if (ident == "signed")
					{
						container.addToken(TOKEN_SIGNED);
						break;
					}

					Type builtInType = _calcBuiltInType(ident);
					if (builtInType != hkTrackerTypeTreeNode::TYPE_UNKNOWN)
					{
						container.addToken(TOKEN_BUILT_IN, ident, builtInType);
						break;
					}
					container.addToken(TOKEN_IDENTIFIER, ident);
					break;
				}

				// unknown character
				return false;
			}
		}
	}

	container.addToken(TOKEN_TERMINATOR);
	return true;
}
}   // namespace ns_hkTrackerTypeTreeParser_parseTokens
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141ac69a0  Havok/common/base/reflection/typetree/hkTrackerTypeTreeParser.cpp:463
struct MatchResult {
    bool equal;
    MatchResult(bool value) : equal(value) {}
    operator bool() const { return equal; }
};


struct TypeName {
    const char* begin;
    const char* end;
    MatchResult hkSubString_operator_eq_char(const char*) const;
};

enum BuiltinType {
    Unknown = 0, Signed8 = 4, Signed16, Signed32, Signed64,
    Unsigned8, Unsigned16, Unsigned32, Unsigned64, Float32, Float64, Boolean, Void
};

BuiltinType hkTrackerTypeTreeParser_calcBuiltInType(const TypeName* name)
{
    int length = static_cast<int>(name->end - name->begin);
    if (length > 0) {
        switch (*name->begin) {
        case 'f': {
            if (name->hkSubString_operator_eq_char("float")) return Float32;
            break;
        }
        case 'd': {
            if (name->hkSubString_operator_eq_char("double")) return Float64;
            break;
        }
        case 's': {
            if (name->hkSubString_operator_eq_char("short")) return Signed16;
            break;
        }
        case 'i': {
            if (name->hkSubString_operator_eq_char("int")) return Signed32;
            break;
        }
        case 'l': {
            if (name->hkSubString_operator_eq_char("long")) return Signed32;
            break;
        }
        case 'h': {
            if (length < 2 || name->begin[1] != 'k') break;
            if (name->hkSubString_operator_eq_char("hkUint8")) return Unsigned8;
            if (name->hkSubString_operator_eq_char("hkInt8")) return Signed8;
            if (name->hkSubString_operator_eq_char("hkUint16")) return Unsigned16;
            if (name->hkSubString_operator_eq_char("hkInt16")) return Signed16;
            if (name->hkSubString_operator_eq_char("hkUint32")) return Unsigned32;
            if (name->hkSubString_operator_eq_char("hkInt32")) return Signed32;
            if (name->hkSubString_operator_eq_char("hkUint64")) return Unsigned64;
            if (name->hkSubString_operator_eq_char("hkInt64")) return Signed64;
            if (name->hkSubString_operator_eq_char("hkUlong")) return Unsigned64;
            if (name->hkSubString_operator_eq_char("hkLong")) return Signed64;
            if (name->hkSubString_operator_eq_char("hkReal")) return Float32;
            if (name->hkSubString_operator_eq_char("hkFloat32")) return Float32;
            if (name->hkSubString_operator_eq_char("hkDouble64")) return Float64;
            break;
        }
        case '_': {
            if (name->hkSubString_operator_eq_char("__int8")) return Signed8;
            if (name->hkSubString_operator_eq_char("__int16")) return Signed16;
            if (name->hkSubString_operator_eq_char("__int32")) return Signed32;
            if (name->hkSubString_operator_eq_char("__int64")) return Signed64;
            if (name->hkSubString_operator_eq_char("__uint8")) return Unsigned8;
            if (name->hkSubString_operator_eq_char("__uint16")) return Unsigned16;
            if (name->hkSubString_operator_eq_char("__uint32")) return Unsigned32;
            if (name->hkSubString_operator_eq_char("__uint64")) return Unsigned64;
            break;
        }
        case 'c': {
            if (name->hkSubString_operator_eq_char("char")) return Signed8;
            break;
        }
        case 'v': {
            if (name->hkSubString_operator_eq_char("void")) return Void;
            break;
        }
        case 'b': {
            if (name->hkSubString_operator_eq_char("bool")) return Boolean;
            break;
        }
        }
    }
    return Unknown;
}

// @f4 0x141ac7450  Havok/common/base/reflection/typetree/hkTrackerTypeTreeParser.cpp:286
namespace ns_hkTrackerTypeTreeParser_parseTerminalType_UndoPlaceHolders_dtor {
class hkMemoryAllocator
{
public:
    virtual void vf0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;

template <typename T>
struct hkArrayBase
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T>
struct hkArray : hkArrayBase<T>
{
    void clearAndDeallocate()
    {
        this->m_size = 0;
        int capacityAndFlags = this->m_capacityAndFlags;
        if (capacityAndFlags >= 0)
        {
            hkMemoryAllocator* allocator = &hkContainerTempAllocator_s_alloc;
            void** vtable = *(void***)allocator;
            T* data = this->m_data;
            int size = (capacityAndFlags & 0x3fffffff) * sizeof(T);
            ((void (__fastcall *)(hkMemoryAllocator*, T*, int))vtable[4])(allocator, data, size);
        }
        this->m_data = nullptr;
        this->m_capacityAndFlags = (int)0x80000000;
    }
};

class hkTrackerTypeTreeParser
{
    struct PlaceHolder
    {
        uint64_t value;
    };

    struct UndoPlaceHolders
    {
        hkArray<PlaceHolder*> m_placeHolders;

        ~UndoPlaceHolders();
    };
};

// src: PC_PDB_2019 0x141ac7450
hkTrackerTypeTreeParser::UndoPlaceHolders::~UndoPlaceHolders()
{
    int index = 0;
    for (int i = 0; i < m_placeHolders.m_size; ++i)
    {
        PlaceHolder* holder = m_placeHolders.m_data[i];
        if (holder->value == 16)
            holder->value = 0;
    }
    m_placeHolders.clearAndDeallocate();
}
}   // namespace ns_hkTrackerTypeTreeParser_parseTerminalType_UndoPlaceHolders_dtor

// @f4 0x141ac74e0  Havok/common/base/reflection/typetree/hkTrackerTypeTreeParser.cpp:297
namespace ns_hkTrackerTypeTreeParser_parseTerminalType_UndoPlaceHolders_addPlaceHolder {
extern "C" void hkArrayUtil_reserveMore(void* a, void* b, uint32_t c);
extern "C" char hkContainerTempAllocator_s_alloc;

struct UndoPlaceHolders {
    void** nodesWithPlaceholders_m_data;
    uint32_t nodesWithPlaceholders_m_size;
    uint32_t nodesWithPlaceholders_m_capacityAndFlags;
};

extern "C" void hkTrackerTypeTreeParser_parseTerminalType_UndoPlaceHolders_addPlaceHolder(UndoPlaceHolders* self, void** n)
{
    *n = reinterpret_cast<void*>(0x10);
    uint32_t cap = self->nodesWithPlaceholders_m_capacityAndFlags & 0x3FFFFFFF;
    if (self->nodesWithPlaceholders_m_size == cap) {
        hkArrayUtil_reserveMore(&hkContainerTempAllocator_s_alloc, self, 8);
    }
    int32_t idx = static_cast<int32_t>(self->nodesWithPlaceholders_m_size);
    self->nodesWithPlaceholders_m_data[idx] = n;
    self->nodesWithPlaceholders_m_size++;
}
}   // namespace ns_hkTrackerTypeTreeParser_parseTerminalType_UndoPlaceHolders_addPlaceHolder

// @f4 0x141ac7620  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkTrackerTypeTreeNode_hkContainerTempAllocator_dtor {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerTempAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_hkTrackerTypeTreeNode_hkContainerTempAllocator_dtor(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerTempAllocator_s_alloc[4](&hkContainerTempAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 8);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_hkTrackerTypeTreeNode_hkContainerTempAllocator_dtor

// @f4 0x141ac76a0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkTrackerTypeTreeNode_clearAndDeallocate {
typedef void* Element;
struct hkMemoryAllocator {
    virtual void slot0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_hkTrackerTypeTreeNode_clearAndDeallocate(hkMemoryAllocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_hkTrackerTypeTreeNode_clearAndDeallocate(hkMemoryAllocator& alloc) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        alloc.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_hkTrackerTypeTreeNode_clearAndDeallocate

// @f4 0x141ac7730  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkTrackerTypeTreeNode_pushBack {
// src: New Vegas reference; FO4 target uses its address-specific name.
typedef void* Element;
template<class T> inline void ConstructWithCopy(T* destination, int count, const T& value) {
 for(int i=0; i<count; ++i) destination[i]=value;
}
struct Allocator;
extern void hkArrayUtil_reserveMore(Allocator&, void*, int);
struct Array {
 Element* data; int count; int capacity;
 void hkArrayBase_hkTrackerTypeTreeNode_pushBack(Allocator& allocator, const Element& value);
};
void Array::hkArrayBase_hkTrackerTypeTreeNode_pushBack(Allocator& alloc, const Element& t) {
 if(count==(capacity&0x3fffffff)) hkArrayUtil_reserveMore(alloc,this,sizeof(Element));
 ConstructWithCopy(data+count,1,t);
 ++count;
}
}   // namespace ns_hkArrayBase_hkTrackerTypeTreeNode_pushBack

// @f4 0x141ac77c0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkTrackerTypeTreeNode {
struct hkMemoryAllocator
{
    virtual void* Allocate(int32_t bytes);
    virtual void* AllocateBuffer(int32_t& bytes);
    virtual void Free(void* address, int32_t bytes);
    virtual void Reserve(int32_t bytes);
    virtual void FreeBuffer(void* address, int32_t bytes);
};
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;

struct HandleArray
{
    uint64_t* entries;
    int32_t count;
    int32_t capacityAndFlags;

    void hkArray_clearAndDeallocate_hkTrackerTypeTreeNode();
};

void HandleArray::hkArray_clearAndDeallocate_hkTrackerTypeTreeNode()
{
    const int32_t capacity = capacityAndFlags;
    count = 0;
    if (capacity >= 0)
    {
        hkMemoryAllocator* allocator = &hkContainerTempAllocator_s_alloc;
        allocator->FreeBuffer(entries, (capacity & 0x3fffffff) * static_cast<int32_t>(sizeof(*entries)));
    }
    entries = 0;
    capacityAndFlags = INT_MIN;
}
}   // namespace ns_hkArray_clearAndDeallocate_hkTrackerTypeTreeNode

// @f4 0x141ac7850  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hkTrackerTypeTreeNode_hkContainerTempAllocator_pushBack {
// pushBack: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerTempAllocator_s_alloc;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void pushBack(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::pushBack(const T& e)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, e);
    m_size++;
}

template void hkArray<uint64_t>::pushBack(const uint64_t& t);
}   // namespace ns_hkArray_hkTrackerTypeTreeNode_hkContainerTempAllocator_pushBack
