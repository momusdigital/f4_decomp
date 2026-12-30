// Functions of Havok/common/serialize/util/xml/hkXmlParser in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <cstdint>
#include <intrin.h>
#include <windows.h>
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/HkReferencedObject.h"
#include "shared/ThreadData.h"
#include "shared/ValueBuffer.h"
#include "shared/hkObj.h"
#include "types/hkStreamReader.h"

// @f4 0x141943cb0  Havok/common/serialize/util/xml/hkXmlParser.cpp:15
struct Slot {
    uint64_t key;
    uint64_t value;
};

struct SlotArray {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    Slot* items;
    int32_t unk28;
    uint32_t unk2c;
};

int hkString_strCmp(uint64_t key, void* context);

void* hkXmlParser_StartElement_getAttribute(SlotArray* array, void* context, void* defaultValue)
{
    for (int index = 0; index < array->unk28; ++index)
    {
        uint64_t key = array->items[index].key & ~(uint64_t)1;
        int result;
        if (key != 0)
        {
            if (context == 0)
                continue;
            result = hkString_strCmp(key, context);
        }
        else
        {
            result = context ? -1 : 0;
        }
        if (result == 0)
            return (void*)(array->items[index].value & ~(uint64_t)1);
    }
    return defaultValue;
}

// @f4 0x141943e40  Havok/common/serialize/util/xml/hkXmlParser.cpp:246
namespace ns_hkXmlParser_ctor {
extern const char hkXmlParser_vftable;

struct hkStringPtr {
    uint8_t unk00;
};

struct hkXmlParser {
    const void* vtable;
    uint32_t m_memSizeAndRefCount;
    uint8_t unk0c[4];
    uint64_t* m_pendingNodes_m_data;
    uint32_t words[2];
    hkStringPtr m_lastError;
};

void hkStringPtr_ctor(hkStringPtr* subObject);

static inline void ClearWord(uint32_t* word, uint32_t value)
{
    *word = value;
}

hkXmlParser* hkXmlParser_ctor(hkXmlParser* object)
{
    object->m_memSizeAndRefCount = 0xffff0001u;
    const void** vtableSlot = &object->vtable;
    *vtableSlot = (const void*)&hkXmlParser_vftable;
    ClearWord(&object->words[1], 0x80000000u);
    object->m_pendingNodes_m_data = 0;
    ClearWord(&object->words[0], 0);
    hkStringPtr_ctor(&object->m_lastError);
    return object;
}
}   // namespace ns_hkXmlParser_ctor

// @f4 0x1419445b0  Havok/common/serialize/util/xml/hkXmlParser.cpp:500
namespace ns_hkXmlParser_putBack {
struct PointerArray {
    void** data;
    uint32_t unk08;
    uint32_t unk0c;
};

struct hkXmlParser {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t m_memSizeAndRefCount;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t m_pendingNodes_m_size;
    uint32_t m_pendingNodes_m_capacityAndFlags;
};

extern uint32_t hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(void* lockBase, PointerArray* array, uint32_t allocatorTag);

void hkXmlParser_putBack(hkXmlParser* owner, void* node)
{
    PointerArray* array = (PointerArray*)&owner->unk10;

    if (array->unk08 == (owner->m_pendingNodes_m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 8);

    array->data[(int64_t)(int32_t)array->unk08] = node;
    array->unk08++;
}
}   // namespace ns_hkXmlParser_putBack

// @f4 0x1419449f0  Havok/common/serialize/util/xml/hkXmlParser.cpp:566
namespace ns_hkXmlParser_parse {
struct hkResult
{
    hkResult(int e = 0) throw() : m_enum(e) {}
    int m_enum;
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void Slot1();
    virtual void getClassType();
    int memSizeAndRefs;
    int pad;
};



template <class T> struct hkTree { void* m_root; };

class hkXmlParser : public hkReferencedObject
{
public:
    struct Node
    {
        char pad00[0x10];
        int m_type;     // 0x10
    };

    hkResult parse(hkTree<hkRefPtr<Node> >& tree, hkStreamReader* reader);

    virtual void deleteThisReferencedObject();
    virtual hkResult nextNode(Node*& node);
    virtual void putBack();
    virtual hkResult parseNode(Node* node, hkTree<hkRefPtr<Node> >& tree, hkStreamReader* reader);

    char pad10[0x20 - 0x10];
    hkStringPtr m_lastError;    // 0x20
};

// src: PC_PDB_2019 0x1419449f0
hkResult hkXmlParser::parse(hkTree<hkRefPtr<Node> >& tree, hkStreamReader* reader)
{
    Node* n;
    if (nextNode(n).m_enum != 0)
        return hkResult(1);
    if (!n)
        return hkResult(0);
    if (n->m_type != 1)
    {
        m_lastError.printf("Document does not start with an element.");
        return hkResult(1);
    }
    return parseNode(n, tree, reader);
}
}   // namespace ns_hkXmlParser_parse

// @f4 0x141944a90  Havok/common/serialize/util/xml/hkXmlParser.cpp:76
namespace ns_hkXmlParser_translateEntities {
// hkXmlParser.h
class hkXmlParser
{
	public:
			/// Replace xml entities with their ascii equivalents.
		static int translateEntities(char* dst, const char* src);
};

// src: PC_PDB_2019 0x141944a90
int hkXmlParser::translateEntities(char* dst, const char* src)
{
	char* d = dst;
	// Q14: a separate read cursor; the game re-reads the source char each pass.
	const char* s = src;
	while( *s )
	{
		char c = *s++;
		if( c == '&' )
		{
			const char* start = s;
			while( *s != ';' )
			{
				if( *s == 0 )
				{
					return -1;
				}
				s++;
			}
			s++;
			if( *start == '#' )
			{
				int len = int(s - start) - 2;
				if( len >= 10 )
				{
					return -1;
				}
				char num[16];
				hkString::strNcpy(num, start + 1, len);
				num[len] = 0;
				*d++ = char(hkString::atoi(num));
			}
			else
			{
				const char* entities[] = { "<lt", ">gt", "&amp", "\"quot", "'apos", 0 };
				int i;
				for( i = 0; entities[i]; ++i )
				{
					char ch = entities[i][0];
					const char* name = entities[i] + 1;
					if( hkString::strNcmp(start, name, hkString::strLen(name)) == 0 )
					{
						*d++ = ch;
						break;
					}
				}
				if( entities[i] == 0 )
				{
					return -1;
				}
			}
		}
		else
		{
			*d++ = c;
		}
	}
	*d = 0;
	return int(d - dst);
}
}   // namespace ns_hkXmlParser_translateEntities

// @f4 0x141944c40  Havok/common/serialize/util/xml/hkXmlParser.cpp:149
namespace ns_hkXmlParser_canonicalize {
class hkXmlParser
{
	public:
			/// Replace "spaceChars" with a single space then remove duplicate whitespace.
		static int canonicalize(char* dst, const char* src, const char* spaceChars);
};

static inline bool isSpaceChar(char c, const char* spaceChars)
{
	switch( c )
	{
		case ' ':
		case '\t':
		case '\n':
		case '\r':
			return true;
	}
	const char* s = spaceChars;
	if( s )
	{
		while( *s )
		{
			if( c == *s++ )
			{
				return true;
			}
		}
	}
	return false;
}

// src: PC_PDB_2019 0x141944c40
int hkXmlParser::canonicalize(char* dst, const char* src, const char* spaceChars)
{
	char* d = dst;
	hkBool lastWasSpace = true;
	for( int i = 0; src[i]; )
	{
		char c = src[i++];
		if( isSpaceChar(c, spaceChars) )
		{
			if( lastWasSpace )
			{
				continue;
			}
			*d = ' ';
			lastWasSpace = true;
		}
		else
		{
			lastWasSpace = false;
			*d = c;
		}
		d++;
	}
	if( d != dst && lastWasSpace )
	{
		d[-1] = 0;
		return int(d - dst);
	}
	*d = 0;
	return int(d - dst);
}
}   // namespace ns_hkXmlParser_canonicalize

// @f4 0x141944d50  Havok/common/serialize/util/xml/hkXmlParser.cpp:189
// src: PC_PDB_2019 0x141944d50
const char* eatWhite(const char* p)
{
    while (*p == ' ' || *p == '\t' || *p == '\n' || *p == '\r')
        ++p;
    return p;
}

// @f4 0x141945070  Havok/common/serialize/util/xml/hkXmlParser.cpp:320
namespace ns_eatComment {
// Stand-in for Havok's hkBufferedStreamReader (vtable 0x142dc3388; no shared header declares it yet): the four
// hkReferencedObject slots, then isOk (+0x20, returns hkBool), read (+0x28), skip (+0x30) and peek (+0x38);
// isSeekTellSupported, seek and tell follow at +0x40..+0x50 and are not needed here.
// peek() fills buf without consuming it; skip() consumes.
class hkBufferedStreamReader : public hkReferencedObject
{
public:
    virtual bool isOk() const;
    virtual int read(char* buf, int capacity);
    virtual void skip(int count);
    virtual int peek(char* buf, int capacity);
};

// src: PC_PDB_2019 0x141945070
void eatComment(char* buf, int bufSize, int bufCapacity, hkBufferedStreamReader* sb)
{
    const char endMarker[4] = "-->";   // Q14: a string initializer (not a brace list) selects the register assignment
    size_t comment = 0;
    int consumed = 0;
    while (true)
    {
        const int64_t length = bufSize;
        if (bufSize > 0)   // Q14: the guard around the loop keeps `current = buf` in the loop preheader
        {
            char* current = buf;
            do
            {
                char c = *current;
                if (c == endMarker[comment])
                {
                    ++comment;
                    if (endMarker[comment] == 0)
                        break;
                }
                else if (c != '-')
                {
                    comment = 0;
                }
                ++current;
                ++consumed;
            } while (current - buf < length);
        }
        if (consumed != bufSize)
        {
            sb->skip(consumed + 1);
            return;
        }
        sb->skip(bufSize);
        bufSize = sb->peek(buf, bufCapacity);
        if (bufSize == 0)
            return;
        // Q14: the reset at the end of the body (not at its top) keeps the loop exit as `je` out / `jmp` back,
        // without loop alignment padding
        consumed = 0;
    }
}
}   // namespace ns_eatComment

// @f4 0x141945150  Havok/common/base/container/array/hkArrayUtil.inl:33
extern void hkStringPtr_ctor_2(uint64_t, uint64_t);

void hkArrayUtil_constructWithCopy_hkXmlParser_Attribute(int64_t t,uint32_t n,int64_t tcopy)
{
  uint64_t value1;

  if (0 < (int)n) {
    value1 = (uint64_t)n;
    do {
      if (t != 0) {
        hkStringPtr_ctor_2((uint64_t)(t), (uint64_t)(tcopy));
        hkStringPtr_ctor_2((uint64_t)(t + 8), (uint64_t)(tcopy + 8));
      }
      t = t + 0x10;
      value1 = value1 - 1;
    } while (value1 != 0);
  }
  return;
}

// @f4 0x1419451c0  Havok/common/base/container/array/hkArrayUtil.inl:66
namespace ns_hkArrayUtil_destruct_hkXmlParser_Attribute {
void hkStringPtr_dtor(void* entry);

struct Attribute {
    uint64_t name;
    uint64_t value;
};

void hkArrayUtil_destruct_hkXmlParser_Attribute(Attribute* t, int n)
{
    for (int index = n - 1; index >= 0; --index)
    {
        Attribute* entry = &t[index];
        hkStringPtr_dtor(&entry->value);
        hkStringPtr_dtor(entry);
    }
}
}   // namespace ns_hkArrayUtil_destruct_hkXmlParser_Attribute

// @f4 0x141945330
namespace ns_hkXmlParser_Attribute_ctor {
struct Attribute;
struct Object2;

struct Attribute
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void hkStringPtr_ctor_2(void*, void*);

void* hkXmlParser_Attribute_ctor(Object2* apArg1, Attribute* apArg2)
{
    hkStringPtr_ctor_2(apArg1, apArg2);
    hkStringPtr_ctor_2(&apArg1->m8, &apArg2->m8);
    return apArg1;
}
}   // namespace ns_hkXmlParser_Attribute_ctor

// @f4 0x141945360
namespace ns_hkXmlParser_Attribute_ctor_2 {
struct Attribute;

struct Attribute
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void hkStringPtr_ctor(void*);

void* hkXmlParser_Attribute_ctor_2(Attribute* apArg1)
{
    hkStringPtr_ctor(apArg1);
    hkStringPtr_ctor(&apArg1->m8);
    return apArg1;
}
}   // namespace ns_hkXmlParser_Attribute_ctor_2

// @f4 0x141945380  Havok/common/serialize/util/xml/hkXmlParser.h:91
namespace ns_hkXmlParser_Characters_ctor {
struct Characters;

struct Characters
{
    void* m0; // +0x0
    unsigned int m_memSizeAndRefCount; // +0x8
    uint8_t padc[0x4];
    int type; // +0x10
    uint8_t pad14[0x4];
    unsigned char m18; // +0x18
};

extern unsigned char hkXmlParser_Characters_vftable[];
void hkStringPtr_ctor_char(void*);

void* hkXmlParser_Characters_ctor(Characters* apArg1)
{
    apArg1->m_memSizeAndRefCount = 0xffff0001;
    apArg1->type = 3;
    apArg1->m0 = hkXmlParser_Characters_vftable;
    hkStringPtr_ctor_char(&apArg1->m18);
    return apArg1;
}
}   // namespace ns_hkXmlParser_Characters_ctor

// @f4 0x1419453c0  Havok/common/serialize/util/xml/hkXmlParser.h:92
namespace ns_hkXmlParser_Characters_ctor_int {
struct Characters;

struct Characters
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    int m10; // +0x10
    uint8_t pad14[0x4];
    unsigned char m18; // +0x18
};

extern unsigned char hkXmlParser_Characters_vftable[];
void hkStringPtr_ctor_int(void*);

void* hkXmlParser_Characters_ctor_int(Characters* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m10 = 3;
    apArg1->m0 = hkXmlParser_Characters_vftable;
    hkStringPtr_ctor_int(&apArg1->m18);
    return apArg1;
}
}   // namespace ns_hkXmlParser_Characters_ctor_int

// @f4 0x141945400  Havok/common/serialize/util/xml/hkXmlParser.h:83
namespace ns_hkXmlParser_EndElement_ctor {
struct EndElement;

struct EndElement
{
    void* m0; // +0x0
    unsigned int m_memSizeAndRefCount; // +0x8
    uint8_t padc[0x4];
    int type; // +0x10
    uint8_t pad14[0x4];
    unsigned char m18; // +0x18
};

extern unsigned char hkXmlParser_EndElement_vftable[];
void hkStringPtr_ctor_char(void*);

void* hkXmlParser_EndElement_ctor(EndElement* apArg1)
{
    apArg1->m_memSizeAndRefCount = 0xffff0001;
    apArg1->type = 2;
    apArg1->m0 = hkXmlParser_EndElement_vftable;
    hkStringPtr_ctor_char(&apArg1->m18);
    return apArg1;
}
}   // namespace ns_hkXmlParser_EndElement_ctor

// @f4 0x1419454c0  Havok/common/serialize/util/xml/hkXmlParser.h:71
namespace ns_hkXmlParser_StartElement_ctor {
struct StartElement;

struct StartElement
{
    void* m0; // +0x0
    unsigned int m_memSizeAndRefCount; // +0x8
    uint8_t padc[0x4];
    int type; // +0x10
    uint8_t pad14[0x4];
    unsigned char m18; // +0x18
    uint8_t pad19[0x7];
    void* attributes_m_data; // +0x20
    int attributes_m_size; // +0x28
    unsigned int attributes_m_capacityAndFlags; // +0x2c
};

extern unsigned char hkXmlParser_StartElement_vftable[];
void hkStringPtr_ctor_char(void*);

void* hkXmlParser_StartElement_ctor(StartElement* apArg1)
{
    apArg1->m_memSizeAndRefCount = 0xffff0001;
    apArg1->type = 1;
    apArg1->m0 = hkXmlParser_StartElement_vftable;
    hkStringPtr_ctor_char(&apArg1->m18);
    apArg1->attributes_m_capacityAndFlags = 0x80000000;
    apArg1->attributes_m_data = 0;
    apArg1->attributes_m_size = 0;
    return apArg1;
}
}   // namespace ns_hkXmlParser_StartElement_ctor

// @f4 0x141945510  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkXmlParser_Node_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141945510)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkXmlParser_Node_hkContainerHeapAllocator_dtor

// @f4 0x141945620  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hkXmlParser_Node_dtor {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr {
    hkReferencedObject* m_pntr;
    ~hkRefPtr();
};

hkRefPtr::~hkRefPtr() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace ns_hkRefPtr_hkXmlParser_Node_dtor

// @f4 0x141945680
namespace ns_hkXmlParser_Attribute_dtor {
struct Attribute;

struct Attribute
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void hkStringPtr_dtor(void*);

void hkXmlParser_Attribute_dtor(Attribute* apArg1)
{
    hkStringPtr_dtor(&apArg1->m8);
    hkStringPtr_dtor(apArg1);
}
}   // namespace ns_hkXmlParser_Attribute_dtor

// @f4 0x1419456a0
namespace ns_hkXmlParser_Characters_dtor {
struct Characters;

struct Characters
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    unsigned char m18; // +0x18
};

extern unsigned char hkBaseObject_vftable[];
void hkStringPtr_dtor(void*);

void* hkXmlParser_Characters_dtor(Characters* apArg1)
{
    hkStringPtr_dtor(&apArg1->m18);
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkXmlParser_Characters_dtor

// @f4 0x1419456d0
namespace ns_hkXmlParser_EndElement_dtor {
struct EndElement;

struct EndElement
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    unsigned char m18; // +0x18
};

extern unsigned char hkBaseObject_vftable[];
void hkStringPtr_dtor(void*);

void* hkXmlParser_EndElement_dtor(EndElement* apArg1)
{
    hkStringPtr_dtor(&apArg1->m18);
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkXmlParser_EndElement_dtor

// @f4 0x141945700
namespace ns_hkTree_Node_dtor {
// src: PC_PDB_2019 0x141945700

class hkReferencedObject {
public:
    virtual void Method0();
    virtual void Method1();
    virtual void getClassType();
    virtual void DeleteThis();

    unsigned short m_referenceCount;
    unsigned short m_memSizeAndFlags;
};

class Node {
public:
    Node* m_firstChild;
    Node* m_nextSibling;
    Node* m_parent;
    hkReferencedObject* m_value;
};

void hkTree_Node_dtor(Node* self) {
    hkReferencedObject* object = self->m_value;
    if (object && object->m_memSizeAndFlags != 0) {
        unsigned int* refCount = reinterpret_cast<unsigned int*>(
            reinterpret_cast<char*>(object) + 8);
        unsigned int oldValue;
        unsigned int newValue;
        do {
            oldValue = *refCount;
            unsigned int difference = (oldValue - 1) ^ oldValue;
            newValue = (difference & 0xffff) ^ oldValue;
        } while (_InterlockedCompareExchange(refCount,
                     static_cast<long>(newValue), static_cast<long>(oldValue)) !=
                 static_cast<long>(oldValue));
        if (static_cast<unsigned short>(newValue) == 0)
            object->DeleteThis();
    }
    self->m_value = 0;
}
}   // namespace ns_hkTree_Node_dtor

// @f4 0x141945780
namespace ns_hkXmlParser_StartElement_dtor {
struct StartElement;
struct Object2;

void hkStringPtr_dtor(void*);

struct Attribute
{
    uint64_t m0; // +0x0
    uint64_t m8; // +0x8

    ~Attribute()
    {
        hkStringPtr_dtor((uint8_t*)this + 8);
        hkStringPtr_dtor(this);
    }
};

struct StartElement
{
    void* __restrict m0; // +0x0
    uint8_t pad8[0x10];
    unsigned char m18; // +0x18
    uint8_t pad19[7];
    hkArray<Attribute, hkContainerHeapAllocator> attributes; // +0x20
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*, int);
};

extern unsigned char hkBaseObject_vftable[];
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;
void hkStringPtr_dtor(void*);

void* hkXmlParser_StartElement_dtor(StartElement* apArg1)
{
    apArg1->attributes.clearAndDeallocate();
    hkStringPtr_dtor(&apArg1->m18);
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkXmlParser_StartElement_dtor

// @f4 0x141945820  Havok/common/serialize/util/xml/hkXmlParser.h:90
namespace ns_hkXmlParser_Characters_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class hkMemoryAllocator
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    hkMemoryAllocator* handler;
};

void hkXmlParser_Characters_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkXmlParser_Characters_operator_new

// @f4 0x141945850  Havok/common/serialize/util/xml/hkXmlParser.h:82
namespace ns_hkXmlParser_EndElement_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class hkMemoryAllocator
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    hkMemoryAllocator* handler;
};

void hkXmlParser_EndElement_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkXmlParser_EndElement_operator_new

// @f4 0x141945880  Havok/common/base/container/tree/hktree.h:24
namespace ns_hkTree_Node_operator_new {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkTree_Node_operator_new(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x20));
  return;
}
}   // namespace ns_hkTree_Node_operator_new

// @f4 0x1419458b0  Havok/common/serialize/util/xml/hkXmlParser.h:70
namespace ns_hkXmlParser_StartElement_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class hkMemoryAllocator
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    hkMemoryAllocator* handler;
};

void hkXmlParser_StartElement_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkXmlParser_StartElement_operator_new

// @f4 0x1419458e0  Havok/common/serialize/util/xml/hkXmlParser.h:42
namespace ns_hkXmlParser_Attribute_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);



extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;



class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void hkXmlParser_Attribute_operator_delete(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace ns_hkXmlParser_Attribute_operator_delete

// @f4 0x141945920  Havok/common/serialize/util/xml/hkXmlParser.h:90
namespace ns_hkXmlParser_Characters_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);


extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)


class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    uint16_t m_referenceCount;    // 08
    uint16_t m_memSizeAndFlags;   // 0a
};

class hkXmlParser {
public:
    class Characters : public hkReferencedObject {
    public:
        static void operator delete(void* p, size_t nbytes);
    };
};

// src: PC_PDB_2019 0x141945920
void hkXmlParser::Characters::operator delete(void* p, size_t nbytes) {
    hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
    hkMemoryRouter::getInstance().heap().blockFree(p, static_cast<int>(b->m_memSizeAndFlags == 0xffff ? nbytes : b->m_memSizeAndFlags));
}
}   // namespace ns_hkXmlParser_Characters_operator_delete

// @f4 0x141945970  Havok/common/serialize/util/xml/hkXmlParser.h:82
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkXmlParser_EndElement_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x1419459c0  Havok/common/base/container/tree/hktree.h:24
namespace ns_hkTree_Node_operator_delete {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkTree_Node_operator_delete(int64_t p)
{
  int64_t value1;

  if (p != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(p), (uint64_t)(0x20));
  }
  return;
}
}   // namespace ns_hkTree_Node_operator_delete

// @f4 0x141945a00  Havok/common/serialize/util/xml/hkXmlParser.h:54
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkXmlParser_Node_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141945a50  Havok/common/serialize/util/xml/hkXmlParser.h:70
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkXmlParser_StartElement_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141945aa0  Havok/common/serialize/util/xml/hkXmlParser.h:27
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkXmlParser_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141945b30
namespace ns_hkXmlParser_Attribute_scalar_deleting_dtor {
extern uint32_t hkMemoryRouter_s_memoryRouter;

void hkStringPtr_dtor(void* object);

struct ThreadContext
{
    uint64_t m_data;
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
    void* allocator;
};

struct AllocatorDispatch
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* object, uint32_t flags);
};

void* hkXmlParser_Attribute_scalar_deleting_dtor(void* object, uint32_t flags)
{
    hkStringPtr_dtor((char*)object + 8);
    hkStringPtr_dtor(object);

    if ((flags & 1) != 0 && object != 0)
    {
        void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        ThreadContext* context = (ThreadContext*)tls;
        AllocatorDispatch* dispatch = (AllocatorDispatch*)context->allocator;
        reinterpret_cast<hkMemoryAllocator*>(dispatch)->blockFree(object, 0x10);
    }

    return object;
}
}   // namespace ns_hkXmlParser_Attribute_scalar_deleting_dtor

// @f4 0x141945b90
namespace ns_hkXmlParser_Characters_scalar_deleting_dtor {
void hkStringPtr_dtor(void* self);

extern uint32_t hkMemoryRouter_s_memoryRouter;
extern char hkBaseObject_vftable;

struct hkMemoryAllocator {
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree(void* ptr, uint32_t size);
};

struct TlsBlock {
    char pad00[0x58];
    hkMemoryAllocator* allocator;
};

struct Characters {
    void* vtable;
    uint16_t unk08;
    uint16_t memSize;
};

Characters* hkXmlParser_Characters_scalar_deleting_dtor(Characters* self, int flags)
{
    hkStringPtr_dtor((char*)self + 0x18);
    self->vtable = &hkBaseObject_vftable;

    if (flags & 1)
    {
        uint32_t size = 0x20;
        if (self->memSize != 0xffff)
            size = self->memSize;

        TlsBlock* tls = (TlsBlock*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        hkMemoryAllocator* allocator = tls->allocator;
        allocator->blockFree(self, size);
    }

    return self;
}
}   // namespace ns_hkXmlParser_Characters_scalar_deleting_dtor

// @f4 0x141945c00
namespace ns_hkXmlParser_EndElement_scalar_deleting_dtor {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct hkXmlParserEndElement;
struct hkMemoryRouter;

struct hkXmlParserEndElement
{
    void* m0; // +0x0
    uint8_t pad8[0x2];
    unsigned short m_memSize; // +0xa, upper half of m_memSizeAndRefCount
    uint8_t padc[0xc];
    unsigned char m18; // +0x18
};

struct hkMemoryRouter
{
    uint8_t pad0[0x58];
    hkMemoryAllocator* m_heap; // +0x58
};


extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char hkBaseObject_vftable[];
void* hkStringPtr_dtor(void*, int);
extern "C" __declspec(dllimport) hkMemoryRouter* __stdcall TlsGetValue(int);

// src: PC_PDB_2019 0x141945c00 (hkXmlParser::EndElement vector deleting destructor)
void* hkXmlParserEndElement_VectorDeletingDestructor(hkXmlParserEndElement* self, int flags)
{
    hkStringPtr_dtor(&self->m18, flags);
    self->m0 = hkBaseObject_vftable;
    int value5 = flags;
    if ((flags & 1) != 0)
    {
        int value2 = 0x20;
        if (self->m_memSize != 0xffff)
        {
            value2 = self->m_memSize;
        }
        hkMemoryRouter* result2 = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        result2->m_heap->blockFree(self, value2);
        value5 = value2;
    }
    return self;
}
}   // namespace ns_hkXmlParser_EndElement_scalar_deleting_dtor

// @f4 0x141945c70
namespace ns_hkTree_Node_scalar_deleting_dtor {
struct Object;
struct Object2;
struct hkMemoryAllocator;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x58];
    hkMemoryAllocator* m58; // +0x58
};

struct hkMemoryAllocator
{
    virtual void vf0();
    virtual void blockAlloc();
    virtual void blockFree(Object*, int);
};

extern int hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) Object2* __stdcall TlsGetValue(int);

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

Object* hkTree_Node_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    if (apArg1->m18 != 0)
    {
        HkRemoveReference(apArg1->m18);
    }
    apArg1->m18 = 0;
    if ((apArg2 & 1) != 0)
    {
        TlsGetValue(hkMemoryRouter_s_memoryRouter)->m58->blockFree(apArg1, 0x20);
    }
    return apArg1;
}
}   // namespace ns_hkTree_Node_scalar_deleting_dtor

// @f4 0x141945d00
namespace ns_hkXmlParser_Node_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    self->vtbl = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x18 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkXmlParser_Node_scalar_deleting_dtor

// @f4 0x141945d60
namespace ns_hkXmlParser_StartElement_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkXmlParser_StartElement_dtor(void* self);

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hkXmlParser_StartElement_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x30 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkXmlParser_StartElement_scalar_deleting_dtor

// @f4 0x141945dc0
namespace ns_hkXmlParser_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkXmlParser_dtor(void* self);

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hkXmlParser_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x28 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkXmlParser_scalar_deleting_dtor

// @f4 0x141945e20  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkXmlParser_Node_clearAndDeallocate {
// addr: 0x141505ed0
// src: reasoned name

class hkMemoryAllocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

void hkArrayBase_hkXmlParser_Node_clearAndDeallocate(ValueBuffer* buffer, hkMemoryAllocator* alloc)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        alloc->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArrayBase_hkXmlParser_Node_clearAndDeallocate

// @f4 0x141945f10  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkXmlParser_Node_pushBack {

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

namespace hkXmlParser { struct Node; }

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x141945f10
    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<hkXmlParser::Node*>::_pushBack(hkMemoryAllocator& alloc, hkXmlParser::Node* const& t);
}   // namespace ns_hkArrayBase_hkXmlParser_Node_pushBack

// @f4 0x141945f60  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkXmlParser_Attribute_pushBack {
struct PointerArray;

struct Attribute
{
    uint64_t name;
    uint64_t value;
};

struct PairEntryArray
{
    Attribute* data;
    int32_t size;
    uint32_t capacityBits;
};
void hkArrayUtil_reserveMore(void*,PointerArray*,uint32_t);
void hkStringPtr_ctor_2(void* dest, const void* src);

void hkArrayBase_hkXmlParser_Attribute_pushBack(PairEntryArray* array, void* alloc, const Attribute* t)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(alloc, (PointerArray*)array, 0x10);

    Attribute* slot = array->data + array->size;
    if (slot != 0)
    {
        hkStringPtr_ctor_2(&slot->name, &t->name);
        hkStringPtr_ctor_2(&slot->value, &t->value);
    }

    array->size++;
}
}   // namespace ns_hkArrayBase_hkXmlParser_Attribute_pushBack

// @f4 0x141945fd0  Havok/common/base/container/tree/hktree.inl:33
namespace ns_hkTree_hkRefPtr_hkXmlParser_Node_appendChild {
// src: PC_PDB_2019 0x141945fd0
// hkTree<hkRefPtr<hkXmlParser::Node> >::appendChild -- named hkTree_hkRefPtr_hkXmlParser_Node_appendChild (Q9 flag accepted per pack.json)

namespace hkXmlParser
{
    struct Node : public hkReferencedObject
    {
    };
}

struct TreeListNode
{
    TreeListNode* m_firstChild;    // +0x00
    TreeListNode* m_nextSibling;   // +0x08
    TreeListNode* m_parent;        // +0x10
    hkRefPtr<hkXmlParser::Node> m_value; // +0x18

    TreeListNode(const hkRefPtr<hkXmlParser::Node>& value)
        : m_firstChild(0), m_nextSibling(0), m_parent(0), m_value(value)
    {
    }
};

struct TreeHolder
{
    TreeListNode* m_root;          // +0x00
};

extern "C" TreeListNode* hkTree_hkRefPtr_hkXmlParser_Node_appendChild(TreeHolder* self, TreeListNode* iter, const hkRefPtr<hkXmlParser::Node>& value)
{
    void* mem = hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(TreeListNode));
    TreeListNode* n = ::new (mem) TreeListNode(value);
    n->m_parent = iter;

    if (iter)
    {
        TreeListNode* child = iter->m_firstChild;
        if (child)
        {
            TreeListNode* next = child->m_nextSibling;
            while (next)
            {
                child = next;
                next = child->m_nextSibling;
            }
            child->m_nextSibling = n;
        }
        else
        {
            iter->m_firstChild = n;
        }
    }
    else
    {
        TreeListNode* child = self->m_root;
        if (child)
        {
            TreeListNode* next = child->m_nextSibling;
            while (next)
            {
                child = next;
                next = child->m_nextSibling;
            }
            child->m_nextSibling = n;
        }
        else
        {
            self->m_root = n;
        }
    }
    return n;
}
}   // namespace ns_hkTree_hkRefPtr_hkXmlParser_Node_appendChild

// @f4 0x141946180  Havok/common/base/container/tree/hktree.inl:23
namespace ns_hkTree_hkRefPtr_hkXmlParser_Node_clear {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void hkTree_hkRefPtr_hkXmlParser_Node_remove(Object*, void*);

void hkTree_hkRefPtr_hkXmlParser_Node_clear(Object* apArg1)
{
    if (apArg1->m0 != 0)
    {
        hkTree_hkRefPtr_hkXmlParser_Node_remove(apArg1, apArg1->m0);
        apArg1->m0 = 0;
    }
}
}   // namespace ns_hkTree_hkRefPtr_hkXmlParser_Node_clear

// @f4 0x1419461b0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hkXmlParser_Node_hkContainerHeapAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x140060630 (twin 0x1419461b0)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkXmlParser_Node_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x1419462f0  Havok/common/base/container/array/hkarray.h:355
namespace ns_hkArray_char_hkContainerHeapAllocator_insertAt {
// src: PC_PDB_2019 0x1419462f0
// hkArray<char, hkContainerHeapAllocator>::insertAt
// Inserts count elements at the given index through the array base's splice path.

class hkMemoryAllocator
{
};


// The engine's allocator instances.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

template <class T>
class hkArrayBase
{
public:
	void _insertAt(hkMemoryAllocator& alloc, int i, T const* t, int count);
};

template <class T, class ALLOC>
class hkArray : public hkArrayBase<T>
{
public:
	void insertAt(int i, T const* t, int count);
};

template <class T, class ALLOC>
void hkArray<T, ALLOC>::insertAt(int i, T const* a, int numElems)
{
	_insertAt(hkContainerHeapAllocator_s_alloc, i, a, numElems);
}

template void hkArray<char, hkContainerHeapAllocator>::insertAt(int i, char const* t, int count);
}   // namespace ns_hkArray_char_hkContainerHeapAllocator_insertAt

// @f4 0x141946330  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hkXmlParser_Node_hkContainerHeapAllocator_pushBack {
// pushBack: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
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
}   // namespace ns_hkArray_hkXmlParser_Node_hkContainerHeapAllocator_pushBack

// @f4 0x141946400  Havok/common/base/container/tree/hktree.inl:82
namespace ns_hkTree_hkRefPtr_hkXmlParser_Node_remove {
namespace hkXmlParser
{
    struct Node : hkReferencedObject {};
}

// src: PC_PDB_2019 0x141946400
class hkTree
{
public:
    struct Node
    {
        Node* m_firstChild;
        Node* m_nextSibling;
        Node* m_parent;
        void* m_value;
    };

    Node* m_root;

    void remove(Node* iter);
};

void hkTree::remove(Node* iter)
{
    Node* node = iter;
    Node* parent = iter->m_parent;
    if (parent)
    {
        if (parent->m_firstChild == iter)
        {
            parent->m_firstChild = 0;
        }
        else
        {
            Node* child = parent->m_firstChild;
            while (child->m_nextSibling != iter)
            {
                child = child->m_nextSibling;
            }
            child->m_nextSibling = iter->m_nextSibling;
        }
        iter->m_parent = 0;
    }

    for (;;)
    {
        Node* child = node->m_firstChild;
        while (child)
        {
            node = child;
            child = child->m_firstChild;
        }

        Node* next = node->m_nextSibling;
        if (!next)
        {
            next = node->m_parent;
        }
        if (node->m_parent)
        {
            node->m_parent->m_firstChild = 0;
        }

        hkXmlParser::Node* value = static_cast<hkXmlParser::Node*>(node->m_value);
        if (value)
        {
            value->removeReference();
        }
        node->m_value = 0;

        hkMemoryRouter::getInstance().heap().blockFree(node, sizeof(Node));

        node = next;
        if (!node)
        {
            break;
        }
    }
}
}   // namespace ns_hkTree_hkRefPtr_hkXmlParser_Node_remove

// @f4 0x141946520  Havok/common/base/container/array/hkarray.inl:590
void hkArray_hkXmlParser_Attribute_hkContainerHeapAllocator_swap(uint64_t *self,uint64_t *a)
{
  uint32_t value1;
  uint64_t value2;

  value2 = *self;
  *self = *a;
  *a = value2;
  value1 = *(uint32_t *)(self + 1);
  *(uint32_t *)(self + 1) = *(uint32_t *)(a + 1);
  *(uint32_t *)(a + 1) = value1;
  value1 = *(uint32_t *)((int64_t)self + 0xc);
  *(uint32_t *)((int64_t)self + 0xc) = *(uint32_t *)((int64_t)a + 0xc);
  *(uint32_t *)((int64_t)a + 0xc) = value1;
  return;
}

// @f4 0x141946550  Havok/common/base/types/hkrefptr.inl:127
// src: PC_PDB_2019 0x141946550  hkXmlParser::Node* hkRefPtr<hkXmlParser::Node>::val() const
struct hkRefPtr_hkXmlParser_Node_val
{
    void* ptr;                // 0x00
    void* getPtr() const;
};

void* hkRefPtr_hkXmlParser_Node_val::getPtr() const
{
    return ptr;
}
