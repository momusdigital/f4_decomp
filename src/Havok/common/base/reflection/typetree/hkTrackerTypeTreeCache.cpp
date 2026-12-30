// Functions of Havok/common/base/reflection/typetree/hkTrackerTypeTreeCache in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <atomic>
#include <cstdint>
#include <new>
#include "hkPlanarPrelude.h"
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkCachedHashMap.h"
#include "shared/hkStringMapOperations.h"
#include "shared/hkSubString.h"
#include "havok_base.h"
#include "types/hkFreeList.h"
#include "types/hkTrackerTypeTreeNode.h"

// @f4 0x141abc570  Havok/common/base/reflection/typetree/hkTrackerTypeTreeCache.cpp:25
namespace ns_hkTrackerTypeTreeCache_getTypeExpressionTree {
struct LookupTable
{
    uint8_t unk000[0x158];
    uint8_t table;
};

void* hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_findKey(void* table, const void* key);
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_isValid(void* table, uint8_t* found, void* entry);
void* hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_getValue(void* table, void* entry);

uint8_t* hkTrackerTypeTreeCache_getTypeExpressionTree(LookupTable* self, uint8_t* found, const void* name, void** nodeOut)
{
    void* table = &self->table;
    void* entry = hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_findKey(table, name);
    uint8_t local;
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_isValid(table, &local, entry);
    if (local != 0)
    {
        void* value = hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_getValue(table, entry);
        *found = 1;
        *nodeOut = value;
    }
    else
    {
        *nodeOut = 0;
        *found = 0;
    }
    return found;
}
}   // namespace ns_hkTrackerTypeTreeCache_getTypeExpressionTree

// @f4 0x141abc620  Havok/common/base/reflection/typetree/hkTrackerTypeTreeCache.cpp:46
namespace ns_hkTrackerTypeTreeCache_setTypeExpressionTree {
struct hkTrackerTypeTreeCache;

struct hkTrackerTypeTreeCache
{
    uint8_t pad0[0x158];
    unsigned char m158; // +0x158
    void setTypeExpressionTree();
};

void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert(void*);

void hkTrackerTypeTreeCache::setTypeExpressionTree()
{
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert(&m158);
}
}   // namespace ns_hkTrackerTypeTreeCache_setTypeExpressionTree

// @f4 0x141abc640  Havok/common/base/reflection/typetree/hkTrackerTypeTreeCache.cpp:52
namespace ns_hkTrackerTypeTreeCache_newNode {
// src: PC_PDB_2019 0x141abc640

class hkTrackerTypeTreeNode {
public:
    enum Type {
        TYPE_NONE = 0
    };

    hkTrackerTypeTreeNode(Type type) throw();
};

class hkFreeList {
public:
    void* m_free;
    size_t m_elementSize;
    char m_pad10[0x30];
    char* m_top;
    char* m_end;
    char m_pad50[0x18];
    size_t m_numFreeElements;

    inline void* allocate() {
        void* elem = m_free;
        if (elem) {
            m_numFreeElements--;
            m_free = *(void**)elem;
            return elem;
        }
        if (m_top >= m_end) {
            return addSpace();
        }
        void* result = m_top;
        m_numFreeElements--;
        m_top += m_elementSize;
        return result;
    }

protected:
    void* addSpace();
};

class hkTrackerTypeTreeCache {
public:
    char m_pad0[0xb8];
    hkFreeList m_nodeFreeList;

    hkTrackerTypeTreeNode* newNode(hkTrackerTypeTreeNode::Type type);
};

hkTrackerTypeTreeNode* hkTrackerTypeTreeCache::newNode(hkTrackerTypeTreeNode::Type type)
{
    void* p = m_nodeFreeList.allocate();
    if (p) {
        return new (p) hkTrackerTypeTreeNode(type);
    }
    return 0;
}
}   // namespace ns_hkTrackerTypeTreeCache_newNode

// @f4 0x141abc7a0  Havok/common/base/reflection/typetree/hkTrackerTypeTreeCache.cpp:70
namespace ns_hkTrackerTypeTreeCache_newNamedNode_char {
struct hkBool
{
    char m_bool;
};


struct hkTrackerTypeTreeNode
{
    enum Type : int
    {
        TYPE_NAMED = 16
    };
    Type m_type;
    char pad04[4];
    hkSubString m_name;
    int m_dimension;
    char pad1c[4];
    const hkTrackerTypeTreeNode* m_contains;
    const hkTrackerTypeTreeNode* m_next;
};

struct hkFreeList
{
    struct Element
    {
        Element* m_next;
    };
    Element* m_free;
    uint64_t m_elementSize;
    char pad10[0x30];
    uint8_t* m_top;
    uint8_t* m_blockEnd;
    char pad50[0x18];
    uint64_t m_numFreeElements;
};


struct hkTrackerTypeTreeCache : hkReferencedObject
{
    const hkTrackerTypeTreeNode* m_builtInTypes[21];
    hkFreeList m_nodeFreeList;
    char m_textMap[24];
    char m_namedTypeMap[24];
    char m_expressionTypeMap[24];

    const hkTrackerTypeTreeNode* getNamedNode(const char* name) const;
    const char* newText(const char* text);
    const hkTrackerTypeTreeNode* newNamedNode(hkTrackerTypeTreeNode::Type type, const char* name, hkBool allocName);
};

extern "C" hkTrackerTypeTreeNode* hkTrackerTypeTreeCache_getNamedNode(hkTrackerTypeTreeCache* self, const char* name);
extern "C" void* hkFreeList_addSpace(hkFreeList* self);
extern "C" hkTrackerTypeTreeNode* hkTrackerTypeTreeNode_ctor(hkTrackerTypeTreeNode* self, hkTrackerTypeTreeNode::Type type);
extern "C" const char* hkTrackerTypeTreeCache_newText(hkTrackerTypeTreeCache* self, const char* text);
extern "C" void hkSubString_operator_assign(hkSubString* self, const char* text);
extern "C" void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert(void* map, const char* key, const hkTrackerTypeTreeNode* value);

// src: PC_PDB_2019 0x141abc7a0
const hkTrackerTypeTreeNode* hkTrackerTypeTreeCache::newNamedNode(hkTrackerTypeTreeNode::Type type, const char* name, hkBool allocName)
{
    const hkTrackerTypeTreeNode* found = hkTrackerTypeTreeCache_getNamedNode(this, name);
    if (found != 0 && found->m_next == 0)
    {
        if (found->m_type == type || type == hkTrackerTypeTreeNode::TYPE_NAMED)
            return found;
        ((hkTrackerTypeTreeNode*)found)->m_type = type;
        return found;
    }

    hkFreeList* freeList = &m_nodeFreeList;
    hkFreeList::Element* space = freeList->m_free;
    if (space != 0)
    {
        --freeList->m_numFreeElements;
        freeList->m_free = space->m_next;
    }
    else
    {
        space = (hkFreeList::Element*)freeList->m_top;
        if (space >= (hkFreeList::Element*)freeList->m_blockEnd)
        {
            space = (hkFreeList::Element*)hkFreeList_addSpace(freeList);
        }
        else
        {
            --freeList->m_numFreeElements;
            freeList->m_top = (uint8_t*)space + freeList->m_elementSize;
        }
    }

    hkTrackerTypeTreeNode* node;
    if (space != 0)
        node = hkTrackerTypeTreeNode_ctor((hkTrackerTypeTreeNode*)space, type);
    else
        node = 0;

    if (allocName.m_bool != 0)
        name = hkTrackerTypeTreeCache_newText(this, name);

    hkSubString_operator_assign(&node->m_name, name);
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert(&m_namedTypeMap, name, node);
    return node;
}
}   // namespace ns_hkTrackerTypeTreeCache_newNamedNode_char

// @f4 0x141abc8a0  Havok/common/base/reflection/typetree/hkTrackerTypeTreeCache.cpp:108
struct hkTrackerTypeTreeCache;

struct hkTrackerTypeTreeCache
{
    uint8_t pad0[0x140];
    unsigned char m140; // +0x140
    void getNamedNode(void* apArg2);
};

void hkCachedHashMap_getWithDefault_hkContainerHeapAllocator(void*, void*, int);

void hkTrackerTypeTreeCache::getNamedNode(void* apArg2)
{
    hkCachedHashMap_getWithDefault_hkContainerHeapAllocator(&m140, apArg2, 0);
}

// @f4 0x141abc8c0  Havok/common/base/reflection/typetree/hkTrackerTypeTreeCache.cpp:113
namespace ns_hkTrackerTypeTreeCache_newText {
// Havok 2014.1 hkCachedHashMap.h
template <typename Operations, typename Allocator>
class hkCachedHashMap
{
public:
	typedef class Dummy* Iterator;

	hkUlong getKey(Iterator i) const;
	hkBool isValid(Iterator i) const;
	void insert(hkUlong key, hkUlong val);
	Iterator findKey(hkUlong key) const;

protected:
	struct Elem
	{
		hkUlong hash;
		hkUlong key;
		hkUlong value;
	};

	Elem* m_elem;
	int m_numElems;
	int m_hashMod;
	Operations m_ops;
};

void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_setValue(hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator>* map, Dummy* i, hkUlong v);

// Havok 2014.1 hkStringMap.h
template <typename V, typename Allocator = hkContainerHeapAllocator>
class hkStringMap
{
public:
	typedef typename hkCachedHashMap<hkStringMapOperations, Allocator>::Iterator Iterator;

	__forceinline void insert(const char* key, V val) { m_map.insert(hkUlong(key), hkUlong(val)); }
	__forceinline Iterator findKey(const char* key) const { return m_map.findKey(hkUlong(key)); }
	const char* getKey(Iterator i) const { return reinterpret_cast<const char*>(m_map.getKey(i)); }
	void setValue(Iterator i, V v) { hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_setValue(&m_map, i, hkUlong(v)); }
	hkBool isValid(Iterator i) const { return m_map.isValid(i); }

protected:
	hkCachedHashMap<hkStringMapOperations, Allocator> m_map;
};

// Havok 2014.1 hkStorageStringMap.h
template <typename V, typename Allocator = hkContainerHeapAllocator>
class hkStorageStringMap : public hkStringMap<V, Allocator>
{
public:
	typedef typename hkStringMap<V>::Iterator Iterator;

	__forceinline const char* insert(const char* key, V val)
	{
		Iterator it = this->findKey(key);
		const char* ret;
		if (!this->isValid(it))
		{
			ret = hkString::strDup(key, Allocator().get(this));
			hkStringMap<V, Allocator>::insert(ret, val);
		}
		else
		{
			ret = this->getKey(it);
			this->setValue(it, val);
		}
		return ret;
	}
};


// Havok 2014.1 hkTrackerTypeTreeNode.h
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

// Havok 2014.1 hkTrackerTypeTreeCache.h
class hkTrackerTypeTreeCache : public hkReferencedObject
{
public:
	typedef hkTrackerTypeTreeNode Node;

	const char* newText(const char* text);

protected:
	typedef hkStorageStringMap<int> TextMap;
	typedef hkStringMap<const Node*> ExpressionTypeMap;
	typedef hkStringMap<const Node*> NamedTypeMap;

	const Node* m_builtInTypes[hkTrackerTypeTreeNode::TYPE_END];
	hkFreeList m_nodeFreeList;
	TextMap m_textMap;
	NamedTypeMap m_namedTypeMap;
	ExpressionTypeMap m_expressionTypeMap;
};

// src: PC_PDB_2019 0x141abc8c0
const char* hkTrackerTypeTreeCache::newText(const char* text)
{
	TextMap::Iterator iter = m_textMap.findKey(text);
	if (m_textMap.isValid(iter))
	{
		return m_textMap.getKey(iter);
	}
	return m_textMap.insert(text, 1);
}
}   // namespace ns_hkTrackerTypeTreeCache_newText

// @f4 0x141abc9b0  Havok/common/base/reflection/typetree/hkTrackerTypeTreeCache.cpp:127
namespace ns_hkTrackerTypeTreeCache_clear {
struct hkTrackerTypeTreeCache;

struct hkTrackerTypeTreeCache
{
    uint8_t pad0[0xb8];
    unsigned char mb8; // +0xb8
    uint8_t padb9[0x6f];
    unsigned char m128; // +0x128
    uint8_t pad129[0x17];
    unsigned char m140; // +0x140
    uint8_t pad141[0x17];
    unsigned char m158; // +0x158
    void clear();
};

void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_clear(void*);
void hkStorageStringMap_int_hkContainerHeapAllocator_clear(void*);
void hkFreeList_freeAllMemory(void*);

void hkTrackerTypeTreeCache::clear()
{
    hkFreeList_freeAllMemory(&mb8);
    hkStorageStringMap_int_hkContainerHeapAllocator_clear(&m128);
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_clear(&m158);
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_clear(&m140);
}
}   // namespace ns_hkTrackerTypeTreeCache_clear

// @f4 0x141abca00  Havok/common/base/reflection/typetree/hkTrackerTypeTreeCache.cpp:14
namespace ns_hkTrackerTypeTreeCache_ctor {
// src: PC_PDB_2019 0x141abca00
// hkTrackerTypeTreeCache::hkTrackerTypeTreeCache

extern unsigned int hkMemoryRouter_s_memoryRouter;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

void hkFreeList_ctor(void* pThis, unsigned __int64 auiA, unsigned __int64 auiB, unsigned __int64 auiC,
                   void* pAllocator, void* pAllocator2);

void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_ctor(void* pThis, hkStringMapOperations aOperations);
void hkString_memSet(void* pDest, int aiValue, unsigned __int64 auiSize);


class hkTrackerTypeTreeCache
{
public:
    hkTrackerTypeTreeCache();
    virtual ~hkTrackerTypeTreeCache();

    unsigned int m_uiFlags;                  // +0x08
    unsigned char m_uiPad0C[0x04];           // +0x0C
    unsigned char m_typeInfo[0x20];          // +0x10
    hkTrackerTypeTreeNode* m_nodes[12];      // +0x30
    unsigned char m_typeInfo2[0x28];         // +0x90
    unsigned char m_freeList[0x70];          // +0xB8
    unsigned char m_typeExpressionMap[0x18]; // +0x128
    unsigned char m_newExpressionMap[0x18];  // +0x140
    unsigned char m_namedExpressionMap[0x18];// +0x158

    hkTrackerTypeTreeNode* newNode(int aeType);
};

hkTrackerTypeTreeCache::hkTrackerTypeTreeCache()
{
    m_uiFlags = 0xFFFF0001;

    hkFreeList_ctor(m_freeList, 0x30, 8, 0x400,
                  *(void**)((char*)TlsGetValue(hkMemoryRouter_s_memoryRouter) + 0x58), 0);
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_ctor(m_typeExpressionMap, hkStringMapOperations());
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_ctor(m_newExpressionMap, hkStringMapOperations());
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_ctor(m_namedExpressionMap, hkStringMapOperations());

    hkString_memSet(m_typeInfo, 0, 0xa8);

    for (int i = 4; i <= 0xF; ++i)
        m_nodes[i - 4] = newNode(i);
}
}   // namespace ns_hkTrackerTypeTreeCache_ctor

// @f4 0x141abcae0  Havok/common/base/container/stringmap/hkstringmap.h:48
namespace ns_hkStringMap_hkTrackerTypeTreeNode_hkContainerHeapAllocator_ctor {
// src: PC_PDB_2019 0x141abcae0


template<class T, class Alloc>
class hkStringMap : public hkCachedHashMap<hkStringMapOperations, Alloc>
{
public:
    hkStringMap();
};

template<class T, class Alloc>
hkStringMap<T, Alloc>::hkStringMap()
    : hkCachedHashMap<hkStringMapOperations, Alloc>(hkStringMapOperations())
{
}

template class hkStringMap<const hkTrackerTypeTreeNode *, hkContainerHeapAllocator>;
}   // namespace ns_hkStringMap_hkTrackerTypeTreeNode_hkContainerHeapAllocator_ctor

// @f4 0x141abcb10
namespace ns_hkTrackerTypeTreeCache_dtor {
struct hkTrackerTypeTreeCache;

struct hkTrackerTypeTreeCache
{
    void* m0; // +0x0
    uint8_t pad8[0xb0];
    unsigned char mb8; // +0xb8
    uint8_t padb9[0x6f];
    unsigned char m128; // +0x128
    uint8_t pad129[0x17];
    unsigned char m140; // +0x140
    uint8_t pad141[0x17];
    unsigned char m158; // +0x158
};

extern unsigned char hkBaseObject_vftable[];
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_dtor(void*);
void hkStorageStringMap_int_hkContainerHeapAllocator_clear(void*);
void hkFreeList_freeAllMemory(void*);

void* hkTrackerTypeTreeCache_dtor(hkTrackerTypeTreeCache* apArg1)
{
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_dtor(&apArg1->m158);
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_dtor(&apArg1->m140);
    hkStorageStringMap_int_hkContainerHeapAllocator_clear(&apArg1->m128);
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_dtor(&apArg1->m128);
    hkFreeList_freeAllMemory(&apArg1->mb8);
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkTrackerTypeTreeCache_dtor

// @f4 0x141abcb80  Havok/common/base/reflection/typetree/hkTrackerTypeTreeCache.h:30
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkTrackerTypeTreeCache_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141abcbe0
namespace ns_hkTrackerTypeTreeCache_scalar_deleting_dtor {
struct hkTrackerTypeTreeCache;
struct Object2;
struct hkMemoryAllocator;

struct hkTrackerTypeTreeCache
{
    void* m0; // +0x0
    uint8_t pad8[0x2];
    unsigned short ma; // +0xa
    uint8_t padc[0xac];
    unsigned char mb8; // +0xb8
    uint8_t padb9[0x6f];
    unsigned char m128; // +0x128
    uint8_t pad129[0x17];
    unsigned char m140; // +0x140
    uint8_t pad141[0x17];
    unsigned char m158; // +0x158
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
    virtual void blockFree(void*, int);
};

extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char hkBaseObject_vftable[];
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_dtor(void*);
void hkStorageStringMap_int_hkContainerHeapAllocator_clear(void*);
void hkFreeList_freeAllMemory(void*);
extern "C" __declspec(dllimport) Object2* __stdcall TlsGetValue(int);

void* hkTrackerTypeTreeCache_scalar_deleting_dtor(hkTrackerTypeTreeCache* apArg1, int apArg2)
{
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_dtor(&apArg1->m158);
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_dtor(&apArg1->m140);
    hkStorageStringMap_int_hkContainerHeapAllocator_clear(&apArg1->m128);
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_dtor(&apArg1->m128);
    hkFreeList_freeAllMemory(&apArg1->mb8);
    apArg1->m0 = hkBaseObject_vftable;
    if ((apArg2 & 1) != 0)
    {
        int value6 = 0x170;
        if (apArg1->ma != 0xffff)
        {
            value6 = apArg1->ma;
        }
        Object2* result6 = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        result6->m58->blockFree(apArg1, value6);
    }
    return apArg1;
}
}   // namespace ns_hkTrackerTypeTreeCache_scalar_deleting_dtor

// @f4 0x141abcce0  Havok/common/base/container/stringmap/hkstringmap.h:161
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_isValid(void*, void*);

void* hkStringMap_hkTrackerTypeTreeNode_hkContainerHeapAllocator_isValid(void* apArg1, void* apArg2)
{
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_isValid(apArg1, apArg2);
    return apArg2;
}
