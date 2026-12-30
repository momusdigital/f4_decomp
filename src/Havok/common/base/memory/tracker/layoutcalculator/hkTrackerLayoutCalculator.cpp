// Functions of Havok/common/base/memory/tracker/layoutcalculator/hkTrackerLayoutCalculator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <atomic>
#include <cstdint>
#include <new>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <stdint.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/HashSlot.h"
#include "shared/ThreadData.h"
#include "shared/ValueBuffer.h"
#include "shared/hkCachedHashMap.h"
#include "shared/hkObj.h"
#include "shared/hkStringMapOperations.h"
#include "shared/hkSubString.h"
#include "types/hkTrackerTypeTreeNode.h"
#include "types/hkTrackerTypeTreeCache.h"
#include "types/hkTrackerLayoutHandler.h"

// @f4 0x141abcd00  Havok/common/base/memory/tracker/layoutcalculator/hkTrackerLayoutCalculator.cpp:268
namespace ns_hkTrackerLayoutCalculator_addHandler {
// hkTrackerLayoutCalculator::addHandler
// src: PC_PDB_2019 0x141abcd00


template <typename Operations, typename Allocator>
class hkCachedHashMap {
public:
    typedef class Dummy* Iterator;

    Iterator findKey(hkUlong key) const;
    hkBool isValid(Iterator it) const;
    hkUlong getValue(Iterator it) const;
    hkUlong getKey(Iterator it) const;
    void insert(hkUlong key, hkUlong val);
};

// hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator>::setValue
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_setValue(hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator>* map, class Dummy* it, hkUlong val);

namespace hkString {
char* __cdecl strDup(const char* src, hkMemoryAllocator& alloc);
}

// A string map that owns copies of its keys.
template <typename V>
class hkStorageStringMap {
public:
    typedef hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> Map;
    typedef Map::Iterator Iterator;

    Iterator findKey(const char* key) const { return m_map.findKey(hkUlong(key)); }
    hkBool isValid(Iterator it) const { return m_map.isValid(it); }
    V getValue(Iterator it) const { return V(m_map.getValue(it)); }

    __forceinline void insert(const char* key, V val)
    {
        Iterator it = findKey(key);
        if (!isValid(it)) {
            const char* k = hkString::strDup(key, hkContainerHeapAllocator::s_alloc);
            m_map.insert(hkUlong(k), hkUlong(val));
        } else {
            const char* k = reinterpret_cast<const char*>(m_map.getKey(it));
            hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_setValue(&m_map, it, hkUlong(val));
        }
    }

    Map m_map;
};

class hkTrackerLayoutHandler : public hkReferencedObject {
};

class hkTrackerLayoutCalculator : public hkReferencedObject {
public:
    void addHandler(const char* name, hkTrackerLayoutHandler* handler);

protected:
    hkUint8 m_pad10[0x28];
    hkStorageStringMap<hkTrackerLayoutHandler*> m_handlers;  // 38
};

void hkTrackerLayoutCalculator::addHandler(const char* name, hkTrackerLayoutHandler* handler)
{
    hkStorageStringMap<hkTrackerLayoutHandler*>::Iterator it = m_handlers.findKey(name);
    if (m_handlers.isValid(it)) {
        m_handlers.getValue(it)->removeReference();
    }
    handler->addReference();
    m_handlers.insert(name, handler);
}
}   // namespace ns_hkTrackerLayoutCalculator_addHandler

// @f4 0x141abcf10  Havok/common/base/memory/tracker/layoutcalculator/hkTrackerLayoutCalculator.cpp:309
extern uint8_t hkContainerHeapAllocator_s_alloc[];
extern uint64_t hkMapBase_getWithDefault_uint64(uint64_t, uint64_t, uint64_t);
extern void hkMapBase_insert_uint64(uint64_t, uint64_t, uint64_t, uint64_t);
extern uint64_t hkTrackerLayoutCalculator_createClassLayout(uint64_t, uint64_t);

int64_t hkTrackerLayoutCalculator_getLayout(int64_t self,uint64_t type)
{
  int64_t value1;

  value1 = hkMapBase_getWithDefault_uint64((uint64_t)(self + 0x10), (uint64_t)(type), (uint64_t)(0));
  if (value1 == 0) {
    value1 = hkTrackerLayoutCalculator_createClassLayout((uint64_t)(self), (uint64_t)(type));
    if (value1 != 0) {
      hkMapBase_insert_uint64((uint64_t)(self + 0x10), (uint64_t)(hkContainerHeapAllocator_s_alloc), (uint64_t)(type), (uint64_t)(value1));
    }
  }
  return value1;
}

// @f4 0x141abcf80  Havok/common/base/memory/tracker/layoutcalculator/hkTrackerLayoutCalculator.cpp:292
namespace ns_hkTrackerLayoutCalculator_setLayout {

// Havok 2014.1 hkTrackerLayoutCalculator.h
class hkTrackerTypeLayout : public hkReferencedObject
{
};

// Havok 2014.1 hkTrackerLayoutCalculator.h
class hkTrackerLayoutCalculator : public hkReferencedObject
{
	public:
		typedef hkTrackerTypeTreeNode Node;

		void setLayout(const Node*, const hkTrackerTypeLayout* layout);

	protected:
		hkPointerMap<const Node*, const hkTrackerTypeLayout*> m_layoutMap;
};

// src: PC_PDB_2019 0x141abcf80
void hkTrackerLayoutCalculator::setLayout(const Node* type, const hkTrackerTypeLayout* layout)
{
	hkPointerMap<const Node*, const hkTrackerTypeLayout*>::Iterator iter = m_layoutMap.findKey(type);
	if (m_layoutMap.isValid(iter))
	{
		const hkTrackerTypeLayout* old = m_layoutMap.getValue(iter);
		old->removeReference();
	}
	layout->addReference();
	m_layoutMap.insert(type, layout);
}
}   // namespace ns_hkTrackerLayoutCalculator_setLayout

// @f4 0x141abd050  Havok/common/base/memory/tracker/layoutcalculator/hkTrackerLayoutCalculator.cpp:538
namespace ns_hkTrackerLayoutCalculator_getReferences {

struct hkTrackerLayoutBlock
{
    const hkTrackerTypeTreeNode* m_type;    // 0x00
    const void* m_start;                    // 0x08
    uint64_t m_size;                        // 0x10
    int m_arraySize;                        // 0x18
};


class hkTrackerLayoutCalculator
{
public:
    void getReferences(hkTrackerLayoutBlock* block, hkArray<const hkTrackerLayoutBlock*, hkContainerTempAllocator>& newBlocks);
    void getReferencesRecursive(hkTrackerLayoutBlock* block, const void* start, const hkTrackerTypeTreeNode* type, hkArray<const hkTrackerLayoutBlock*, hkContainerTempAllocator>& newBlocks);
    uint64_t calcTypeSize(const hkTrackerTypeTreeNode* type);
};

// src: PC_PDB_2019 0x141abd050
void hkTrackerLayoutCalculator::getReferences(hkTrackerLayoutBlock* block, hkArray<const hkTrackerLayoutBlock*, hkContainerTempAllocator>& newBlocks)
{
    if (block->m_arraySize > 1)
    {
        uint64_t size = calcTypeSize(block->m_type);
        const char* cur = (const char*)block->m_start;
        for (int i = 0; i < block->m_arraySize; ++i)
        {
            getReferencesRecursive(block, cur, block->m_type, newBlocks);
            cur += size;
        }
    }
    else
    {
        getReferencesRecursive(block, block->m_start, block->m_type, newBlocks);
    }
}
}   // namespace ns_hkTrackerLayoutCalculator_getReferences

// @f4 0x141abd350  Havok/common/base/memory/tracker/layoutcalculator/hkTrackerLayoutCalculator.cpp:244
namespace ns_hkTrackerLayoutCalculator_clear {


// Havok 2014.1 hkCachedHashMap.h
template <typename Operations, typename Allocator>
class hkCachedHashMap
{
	public:

		typedef class Dummy* Iterator;

		Iterator getIterator() const;
		hkUlong getKey( Iterator i ) const;
		hkUlong getValue( Iterator i ) const;
		Iterator getNext( Iterator i ) const;
		hkBool isValid( Iterator i ) const;
		void clear();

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

// Havok 2014.1 hkStringMap.h
template <typename V, typename Allocator = hkContainerHeapAllocator>
class hkStringMap
{
	public:

		typedef typename hkCachedHashMap<hkStringMapOperations, Allocator>::Iterator Iterator;

		Iterator getIterator() const
		{
			return m_map.getIterator();
		}

		V getValue( Iterator i ) const
		{
			return (V)m_map.getValue(i);
		}

		Iterator getNext( Iterator i ) const
		{
			return m_map.getNext(i);
		}

		hkBool isValid( Iterator i ) const
		{
			return m_map.isValid(i);
		}

		void clear()
		{
			m_map.clear();
		}

	protected:

		hkCachedHashMap<hkStringMapOperations, Allocator> m_map;
};

// Havok 2014.1 hkStorageStringMap.h
template <typename V, typename Allocator = hkContainerHeapAllocator>
class hkStorageStringMap : public hkStringMap<V, Allocator>
{
	public:

		typedef typename hkStringMap<V>::Iterator Iterator;

		void clear()
		{
			for( Iterator it = hkStringMap<V,Allocator>::getIterator(); hkStringMap<V,Allocator>::isValid(it); it = hkStringMap<V,Allocator>::getNext(it) )
			{
				char* k = (char*)this->m_map.getKey(it);
				hkString::strFree( k, Allocator().get(this) );
			}
			hkStringMap<V,Allocator>::clear();
		}
};

// Havok 2014.1 hkTrackerLayoutCalculator.h
class hkTrackerTypeLayout : public hkReferencedObject
{
};

// Havok 2014.1 hkTrackerLayoutCalculator.h
class hkTrackerLayoutHandler : public hkReferencedObject
{
};

// Havok 2014.1 hkTrackerLayoutCalculator.h
class hkTrackerLayoutCalculator : public hkReferencedObject
{
	public:

		typedef hkTrackerTypeTreeNode Node;

		void clear();

	protected:

		hkPointerMap<const Node*, const hkTrackerTypeLayout*> m_layoutMap;
		hkPointerMap<const Node*, int> m_reportedType;

		hkRefPtr<hkTrackerTypeTreeCache> m_typeCache;
		hkStorageStringMap<hkTrackerLayoutHandler*> m_handlers;

		hkPointerMap<const Node*, hk_size_t> m_sizeMap;
};

// src: PC_PDB_2019 0x141abd350
void hkTrackerLayoutCalculator::clear()
{
	{
		hkStorageStringMap<hkTrackerLayoutHandler*>::Iterator iter = m_handlers.getIterator();
		for (; m_handlers.isValid(iter); iter = m_handlers.getNext(iter))
		{
			hkTrackerLayoutHandler* handler = m_handlers.getValue(iter);
			handler->removeReference();
		}
		m_handlers.clear();
	}
	{
		hkPointerMap<const Node*, const hkTrackerTypeLayout*>::Iterator iter = m_layoutMap.getIterator();
		for (; m_layoutMap.isValid(iter); iter = m_layoutMap.getNext(iter))
		{
			const hkTrackerTypeLayout* layout = m_layoutMap.getValue(iter);
			layout->removeReference();
		}
		m_layoutMap.clear();
	}
}
}   // namespace ns_hkTrackerLayoutCalculator_clear

// @f4 0x141abd540  Havok/common/base/memory/tracker/layoutcalculator/hkTrackerLayoutCalculator.cpp:596
namespace ns_hkTrackerLayoutCalculator_calcTypeSize {
struct hkTrackerLayoutTypeInfo {
    hk_size_t m_size;
    hk_size_t m_alignment;
};

class hkTrackerTypeTreeNode {
public:
    enum Type {
        TYPE_CLASS = 3,
        TYPE_NAMED = 16,
        TYPE_STRUCT = 18,
        TYPE_ARRAY = 19,
    };
    Type m_type;
    hkSubString m_name;
    int m_dimension;
    const hkTrackerTypeTreeNode* m_contains;
};

class hkTrackerLayoutCalculator;

class hkTrackerLayoutHandler {
public:
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void getClassType() = 0;
    virtual void deleteThisReferencedObject() = 0;
    virtual void getReferences() = 0;
    virtual hk_size_t getSize(const hkTrackerTypeTreeNode* type, hkTrackerLayoutCalculator* calc) = 0;
};

class hkTrackerLayoutCalculator {
public:
    char pad[0x50];
    hkMapBase<hkUint64, hkUint64> m_sizeMap;

    static hk_size_t calcBasicSize(hkTrackerTypeTreeNode::Type type);
    hkTrackerLayoutHandler* getHandler(const hkSubString& name) const;
    hkResult calcTypeInfo(const hkTrackerTypeTreeNode* type, hkTrackerLayoutTypeInfo& info);
protected:
    hk_size_t _calcTypeSizeFromMember(const hkTrackerTypeTreeNode* type);
public:
    hk_size_t calcTypeSize(const hkTrackerTypeTreeNode* type);
};

hk_size_t hkTrackerLayoutCalculator::calcTypeSize(const hkTrackerTypeTreeNode* type) {
    hk_size_t size = calcBasicSize(type->m_type);
    if (size) {
        return size;
    }
    size = m_sizeMap.getWithDefault((hkUint64)type, 0);
    if (size) {
        return size;
    }
    switch (type->m_type) {
        case hkTrackerTypeTreeNode::TYPE_ARRAY:
            return calcTypeSize(type->m_contains) * type->m_dimension;
        case hkTrackerTypeTreeNode::TYPE_CLASS:
        case hkTrackerTypeTreeNode::TYPE_NAMED:
        case hkTrackerTypeTreeNode::TYPE_STRUCT: {
            hkTrackerLayoutHandler* handler = getHandler(type->m_name);
            if (handler) {
                size = handler->getSize(type, this);
                m_sizeMap.insert(hkContainerHeapAllocator::s_alloc, (hkUint64)type, size);
                return size;
            }
            hkTrackerLayoutTypeInfo typeInfo;
            hkResult res = calcTypeInfo(type, typeInfo);
            if (res == HK_SUCCESS) {
                return typeInfo.m_size;
            }
            size = _calcTypeSizeFromMember(type);
            if (size) {
                m_sizeMap.insert(hkContainerHeapAllocator::s_alloc, (hkUint64)type, size);
                return size;
            }
            return 0;
        }
        default:
            return 0;
    }
}
}   // namespace ns_hkTrackerLayoutCalculator_calcTypeSize

// @f4 0x141abd670  Havok/common/base/memory/tracker/layoutcalculator/hkTrackerLayoutCalculator.cpp:591
namespace ns_hkTrackerLayoutCalculator_setTypeSize {
struct hkTrackerLayoutCalculator;

struct hkTrackerLayoutCalculator
{
    uint8_t pad0[0x50];
    unsigned char m50; // +0x50
    void setTypeSize(void* apArg2, void* apArg3);
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_insert_uint64(void*, void*, void*, void*);

void hkTrackerLayoutCalculator::setTypeSize(void* type, void* size)
{
    hkMapBase_insert_uint64(&m50, hkContainerHeapAllocator_s_alloc, type, size);
}
}   // namespace ns_hkTrackerLayoutCalculator_setTypeSize

// @f4 0x141abd690  Havok/common/base/memory/tracker/layoutcalculator/hkTrackerLayoutCalculator.cpp:656
namespace ns_hkTrackerLayoutCalculator_calcMembers {
class hkTrackerTypeTreeNode {
public:
  enum Type {
    Pointer = 1,
    Reference,
    ClassTemplate,
    Named = 16,
    Class = 18,
    Array
  };
  Type m_type;
  const char *m_nameStart;
  const char *m_nameEnd;
  int m_dimension;
  const hkTrackerTypeTreeNode *m_contains;
};

class hkTrackerTypeLayout : public hkReferencedObject {
public:
  struct Member {
    const hkTrackerTypeTreeNode *m_type;
    unsigned short m_offset, m_size;
    const char *m_name;
    int m_flags;
  };
  const hkTrackerTypeTreeNode *m_type;
  hkArray<Member> m_members;
};

class hkTrackerLayoutCalculator {
public:
  const hkTrackerTypeLayout *getLayout(const hkTrackerTypeTreeNode *);
  hk_size_t calcTypeSize(const hkTrackerTypeTreeNode *);
  void calcMembers(const hkTrackerTypeTreeNode *, hk_size_t,
                   hkArray<hkTrackerTypeLayout::Member> &, int, int);
};

// src: PC_PDB_2019 0x141abd690
void hkTrackerLayoutCalculator::calcMembers(
    const hkTrackerTypeTreeNode *type, hk_size_t size,
    hkArray<hkTrackerTypeLayout::Member> &membersOut, int baseIndex,
    int flags) {
  if (!type) {
    hkTrackerTypeLayout::Member &member = membersOut.expandOne();
    member.m_name = 0;
    member.m_offset = (unsigned short)baseIndex;
    member.m_type = 0;
    member.m_size = (unsigned short)size;
    member.m_flags = flags;
    return;
  }
  switch (type->m_type) {
  case hkTrackerTypeTreeNode::Named:
  case hkTrackerTypeTreeNode::Class:
  case hkTrackerTypeTreeNode::ClassTemplate:
    if (const hkTrackerTypeLayout *layout = getLayout(type)) {
      for (int i = 0; i < layout->m_members.getSize(); ++i) {
        const hkTrackerTypeLayout::Member &member = layout->m_members[i];
        calcMembers(member.m_type, member.m_size, membersOut,
                    baseIndex + member.m_offset, flags | member.m_flags);
      }
    }
    break;
  case hkTrackerTypeTreeNode::Pointer:
  case hkTrackerTypeTreeNode::Reference: {
    hkTrackerTypeLayout::Member &member = membersOut.expandOne();
    member.m_name = 0;
    member.m_offset = (unsigned short)baseIndex;
    member.m_type = type;
    member.m_size = sizeof(void *);
    member.m_flags = flags;
    break;
  }
  case hkTrackerTypeTreeNode::Array: {
    const int count = type->m_dimension;
    const hkTrackerTypeTreeNode *element = type->m_contains;
    const hk_size_t stride = calcTypeSize(element);
    if (stride >= sizeof(void *)) {
      int offset = baseIndex;
      for (int i = 0; i < count; ++i) {
        calcMembers(element, stride, membersOut, offset, flags);
        offset += (int)stride;
      }
    }
    break;
  }
  }
}
}   // namespace ns_hkTrackerLayoutCalculator_calcMembers

// @f4 0x141abd8e0  Havok/common/base/memory/tracker/layoutcalculator/hkTrackerLayoutCalculator.cpp:832
namespace ns_hkTrackerLayoutCalculator_calcMemberNames {
// src: PC_PDB_2019 0x141abd8e0

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern "C" hkMemoryAllocator hkContainerTempAllocator_s_alloc;






class hkTrackerLayoutCalculator {
public:
    void calcMemberNames(
        hkTrackerTypeTreeNode const* type,
        hkArray<char, hkContainerHeapAllocator>& buffer,
        hkArray<int, hkContainerHeapAllocator>& namesOffset) throw();

protected:
    void _calcMemberNames(
        hkTrackerTypeTreeNode const* type,
        hkStringBuf& baseName,
        hkArray<char, hkContainerHeapAllocator>& buffer,
        hkArray<int, hkContainerHeapAllocator>& namesOffset) throw();
};

void hkTrackerLayoutCalculator::calcMemberNames(
    hkTrackerTypeTreeNode const* type,
    hkArray<char, hkContainerHeapAllocator>& buffer,
    hkArray<int, hkContainerHeapAllocator>& namesOffset) throw()
{
    hkStringBuf baseName;
    _calcMemberNames(type, baseName, buffer, namesOffset);
}
}   // namespace ns_hkTrackerLayoutCalculator_calcMemberNames

// @f4 0x141abdbf0  Havok/common/base/memory/tracker/layoutcalculator/hkTrackerLayoutCalculator.cpp:365
namespace ns_hkTrackerLayoutCalculator_calcTypeInfo {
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
			TYPE_END,
		};

		Type m_type;
		hkSubString m_name;
		int m_dimension;
		mutable const hkTrackerTypeTreeNode* m_contains;
		mutable const hkTrackerTypeTreeNode* m_next;
};

// Havok 2014.1 hkMemoryTracker.h
class hkMemoryTracker
{
	public:
		struct TypeDefinition
		{
			enum Type
			{
				TYPE_BASIC,
				TYPE_CLASS,
				TYPE_SCAN,
			};
			const char* m_typeName;
			const char* m_library;
			hkUint16 m_size;
			hkUint8 m_alignment;
			hkUint8 m_type;
		};

		const TypeDefinition* findTypeDefinition(const hkSubString& name);
		static hkMemoryTracker& __cdecl getInstance();
};

// Havok 2014.1 hkTrackerLayoutCalculator.h
class hkTrackerTypeLayout : public hkReferencedObject
{
	public:
		typedef hkTrackerTypeTreeNode Node;

		struct Member
		{
			const Node* m_type;
			hkUint16 m_offset;
			hkUint16 m_size;
			const char* m_name;
			int m_flags;
		};

		const Node* m_type;
		hkArray<Member> m_members;
		hkArray<char> m_nameBuffer;
		hkUint8 m_alignment;
		hkUint16 m_size;
		hkBool m_isVirtual;
		hkBool m_fullScan;
};

// Havok 2014.1 hkTrackerLayoutCalculator.h
struct hkTrackerLayoutTypeInfo
{
	hk_size_t m_size;
	int m_alignment;
};

// Havok 2014.1 hkTrackerLayoutCalculator.h
class hkTrackerLayoutCalculator : public hkReferencedObject
{
	public:
		typedef hkTrackerTypeTreeNode Node;

		const hkTrackerTypeLayout* getLayout(const Node* node);
		hkResult calcTypeInfo(const Node* type, hkTrackerLayoutTypeInfo& typeInfo);
		static hk_size_t __cdecl calcBasicAlignment(Node::Type);
		static hk_size_t __cdecl calcBasicSize(Node::Type type);

	protected:
		const hkTrackerTypeLayout* _getLayout(const Node* type) const { return m_layoutMap.getWithDefault(type, 0); }

		hkPointerMap<const Node*, const hkTrackerTypeLayout*> m_layoutMap;
};

// src: PC_PDB_2019 0x141abdbf0
hkResult hkTrackerLayoutCalculator::calcTypeInfo(const Node* type, hkTrackerLayoutTypeInfo& typeInfo)
{
	switch (type->m_type)
	{
		case Node::TYPE_POINTER:
		case Node::TYPE_REFERENCE:
		{
			typeInfo.m_size = calcBasicSize(type->m_type);
			typeInfo.m_alignment = int(calcBasicAlignment(type->m_type));
			return HK_SUCCESS;
		}
		case Node::TYPE_ARRAY:
		{
			hkResult res = calcTypeInfo(type->m_contains, typeInfo);
			if (res == HK_FAILURE)
			{
				return HK_FAILURE;
			}
			typeInfo.m_size *= type->m_dimension;
			return HK_SUCCESS;
		}
		case Node::TYPE_NAMED:
		case Node::TYPE_CLASS:
		{
			const hkTrackerTypeLayout* layout = _getLayout(type);
			if (!layout)
			{
				hkMemoryTracker& tracker = hkMemoryTracker::getInstance();
				const hkMemoryTracker::TypeDefinition* typeDef = tracker.findTypeDefinition(type->m_name);
				if (typeDef && typeDef->m_type == hkMemoryTracker::TypeDefinition::TYPE_BASIC)
				{
					typeInfo.m_size = typeDef->m_size;
					typeInfo.m_alignment = typeDef->m_alignment;
					return HK_SUCCESS;
				}
				layout = getLayout(type);
				if (!layout)
				{
					return HK_FAILURE;
				}
			}
			typeInfo.m_size = layout->m_size;
			typeInfo.m_alignment = layout->m_alignment;
			return HK_SUCCESS;
		}
		case Node::TYPE_ENUM:
		{
			hkMemoryTracker& tracker = hkMemoryTracker::getInstance();
				const hkMemoryTracker::TypeDefinition* typeDef = tracker.findTypeDefinition(type->m_name);
			if (typeDef)
			{
				typeInfo.m_size = typeDef->m_size;
				typeInfo.m_alignment = typeDef->m_alignment;
				return HK_SUCCESS;
			}
			return HK_FAILURE;
		}
		case Node::TYPE_CLASS_TEMPLATE:
		{
			return HK_FAILURE;
		}
		default:
		{
			break;
		}
	}
	const hk_size_t size = calcBasicSize(type->m_type);
	typeInfo.m_size = size;
	typeInfo.m_alignment = int(calcBasicAlignment(type->m_type));
	if (size > 0 && typeInfo.m_alignment > 0)
	{
		return HK_SUCCESS;
	}
	return HK_FAILURE;
}
}   // namespace ns_hkTrackerLayoutCalculator_calcTypeInfo

// @f4 0x141abddb0  Havok/common/base/memory/tracker/layoutcalculator/hkTrackerLayoutCalculator.cpp:120
extern uint64_t hkSubString_operator_eq_char(uint64_t, uint64_t, uint64_t);
extern uint64_t hkSubString_operator_eq(uint64_t, uint64_t, uint64_t);
extern uint64_t hkMemoryTracker_findClassDefinition_hkSubString(uint64_t, uint64_t);
extern uint64_t hkMemoryTracker_findClassDefinition_char(uint64_t, uint64_t);
extern uint64_t hkMemoryTracker_getInstance(void);

uint8_t * hkTrackerLayoutCalculator_isDerived(uint64_t argument1,uint8_t *argument2,uint64_t argument3,uint64_t argument4)
{
  char *value1;
  uint64_t instance;
  int64_t value3;
  uint8_t buffer18 [16];

  value1 = (char *)hkSubString_operator_eq((uint64_t)(argument3), (uint64_t)(buffer18), (uint64_t)(argument4));
  if (*value1 != '\0') {
    *argument2 = 1;
    return argument2;
  }
  instance = hkMemoryTracker_getInstance();
  for (value3 = hkMemoryTracker_findClassDefinition_hkSubString((uint64_t)(instance), (uint64_t)(argument3));
      (value3 != 0 && (value3 = *(int64_t *)(value3 + 0x20), value3 != 0));
      value3 = hkMemoryTracker_findClassDefinition_char((uint64_t)(instance), (uint64_t)(value3))) {
    value1 = (char *)hkSubString_operator_eq_char((uint64_t)(argument4), (uint64_t)(buffer18), (uint64_t)(value3));
    if (*value1 != '\0') {
      *argument2 = 1;
      return argument2;
    }
  }
  *argument2 = 0;
  return argument2;
}

// @f4 0x141abe660  Havok/common/base/memory/tracker/layoutcalculator/hkTrackerLayoutCalculator.cpp:344
namespace ns_hkTrackerLayoutCalculator_calcBasicAlignment {
class hkTrackerTypeTreeNode
{
public:
	enum Type {};
};

class hkTrackerLayoutCalculator
{
public:
	static unsigned __int64 calcBasicAlignment(hkTrackerTypeTreeNode::Type type);
};

// src: PC_PDB_2019 0x141abe660
unsigned __int64 hkTrackerLayoutCalculator::calcBasicAlignment(hkTrackerTypeTreeNode::Type type)
{
	switch (type) {
	case ::hkTrackerTypeTreeNode::TYPE_INT8:
	case ::hkTrackerTypeTreeNode::TYPE_UINT8:
	case ::hkTrackerTypeTreeNode::TYPE_BOOL:
		return 1;
	case ::hkTrackerTypeTreeNode::TYPE_INT16:
	case ::hkTrackerTypeTreeNode::TYPE_UINT16:
		return 2;
	case ::hkTrackerTypeTreeNode::TYPE_INT32:
	case ::hkTrackerTypeTreeNode::TYPE_UINT32:
	case ::hkTrackerTypeTreeNode::TYPE_FLOAT32:
		return 4;
	case ::hkTrackerTypeTreeNode::TYPE_POINTER:
	case ::hkTrackerTypeTreeNode::TYPE_REFERENCE:
	case ::hkTrackerTypeTreeNode::TYPE_INT64:
	case ::hkTrackerTypeTreeNode::TYPE_UINT64:
	case ::hkTrackerTypeTreeNode::TYPE_FLOAT64:
		return 8;
	default:
		return 0;
	}
}
}   // namespace ns_hkTrackerLayoutCalculator_calcBasicAlignment

// @f4 0x141abe6e0  Havok/common/base/memory/tracker/layoutcalculator/hkTrackerLayoutCalculator.cpp:323
namespace ns_hkTrackerLayoutCalculator_calcBasicSize {
// src: PC_PDB_2019 0x141abe6e0

class hkTrackerTypeTreeNode {
public:
    enum Type {
        TYPE_UNKNOWN = 0,
        TYPE_POINTER = 1,
        TYPE_REFERENCE = 2,
        TYPE_NAMED = 3,
        TYPE_INT8 = 4,
        TYPE_INT16 = 5,
        TYPE_INT32 = 6,
        TYPE_INT64 = 7,
        TYPE_UINT8 = 8,
        TYPE_UINT16 = 9,
        TYPE_UINT32 = 10,
        TYPE_UINT64 = 11,
        TYPE_FLOAT32 = 12,
        TYPE_FLOAT64 = 13,
        TYPE_BOOL = 14
    };
};

class hkTrackerLayoutCalculator {
public:
    static unsigned __int64 calcBasicSize(hkTrackerTypeTreeNode::Type type);
};

unsigned __int64 hkTrackerLayoutCalculator::calcBasicSize(hkTrackerTypeTreeNode::Type type)
{
    switch (type) {
    case hkTrackerTypeTreeNode::TYPE_INT8:
    case hkTrackerTypeTreeNode::TYPE_UINT8:
    case hkTrackerTypeTreeNode::TYPE_BOOL:
        return 1;
    case hkTrackerTypeTreeNode::TYPE_INT16:
    case hkTrackerTypeTreeNode::TYPE_UINT16:
        return 2;
    case hkTrackerTypeTreeNode::TYPE_INT32:
    case hkTrackerTypeTreeNode::TYPE_UINT32:
    case hkTrackerTypeTreeNode::TYPE_FLOAT32:
        return 4;
    case hkTrackerTypeTreeNode::TYPE_POINTER:
    case hkTrackerTypeTreeNode::TYPE_REFERENCE:
    case hkTrackerTypeTreeNode::TYPE_INT64:
    case hkTrackerTypeTreeNode::TYPE_UINT64:
    case hkTrackerTypeTreeNode::TYPE_FLOAT64:
        return 8;
    default:
        return 0;
    }
}
}   // namespace ns_hkTrackerLayoutCalculator_calcBasicSize

// @f4 0x141abea40  Havok/common/base/memory/tracker/layoutcalculator/hkTrackerLayoutCalculator.cpp:557
namespace ns_hkTrackerLayoutCalculator_calcTypeSizeFromMember {
class hkTrackerTypeTreeNode;
class hkTrackerTypeTreeCache;

class hkMemoryTracker {
public:
    struct Member {
        unsigned short m_flags;
        unsigned short m_size;
        unsigned int m_pad;
        const char* m_typeName;
        char m_rest[0x10];
    };

    struct TypeDefinition {
        char m_head[0x13];
        unsigned char m_type;
        char m_pad[4];
        const Member* m_members;
        char m_gap[0x8];
        unsigned short m_numMembers;
    };

    static hkMemoryTracker& __cdecl getInstance() throw();

    virtual void onNewReferencedObject();
    virtual void onDeleteReferencedObject();
    virtual void onNewObject();
    virtual void onDeleteObject();
    virtual void onNewRaw();
    virtual void onDeleteRaw();
    virtual void addTypeDefinition();
    virtual void clearTypeDefinitions();
    virtual void findTypeDefinition();
    virtual void getClassType();
    virtual hk_size_t getAllTypeDefinitions(const TypeDefinition** out) throw();
};

class hkTrackerTypeTreeParser {
public:
    static const hkTrackerTypeTreeNode* __cdecl parseType(const char* name, hkTrackerTypeTreeCache& cache) throw();
};

class hkTrackerLayoutCalculator : public hkReferencedObject {
public:
    unsigned __int64 _calcTypeSizeFromMember(const hkTrackerTypeTreeNode* type) throw();

    char m_pad[0x20];
    hkRefPtr<hkTrackerTypeTreeCache> m_typeCache;
    char m_rest[0x28];
};

// src: PC_PDB_2019 0x141abea40
unsigned __int64 hkTrackerLayoutCalculator::_calcTypeSizeFromMember(const hkTrackerTypeTreeNode* type) throw()
{
    hkMemoryTracker& tracker = hkMemoryTracker::getInstance();
    int numTypes = (int)tracker.getAllTypeDefinitions(0);
    hkArray<const hkMemoryTracker::TypeDefinition*, hkContainerHeapAllocator> types;
    types.setSize(numTypes);
    tracker.getAllTypeDefinitions(types.begin());

    for (int i = 0; i < types.getSize(); ++i) {
        const hkMemoryTracker::TypeDefinition* def = types[i];
        if (def->m_type == 1) {
            for (int j = 0; j < def->m_numMembers; ++j) {
                const hkMemoryTracker::Member& member = def->m_members[j];
                const hkTrackerTypeTreeNode* memberType =
                    hkTrackerTypeTreeParser::parseType(member.m_typeName, *m_typeCache);
                if (type == memberType)
                    return member.m_size;
            }
        }
    }
    return 0;
}
}   // namespace ns_hkTrackerLayoutCalculator_calcTypeSizeFromMember

// @f4 0x141abebc0  Havok/common/base/memory/tracker/layoutcalculator/hkTrackerLayoutCalculator.cpp:762
namespace ns_hkTrackerLayoutCalculator_calcMemberNames_hkStringBuf {
// src: PC_PDB_2019 0x141abebc0
// hkTrackerLayoutCalculator::_calcMemberNames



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
    Type m_type;                              // 0
    char m_pad0[4];                           // 4
    const char* m_name;                       // 8
    int m_nameLength;                         // 16
    char m_pad1[4];                           // 20
    int m_dimension;                          // 24
    char m_pad2[4];                           // 28
    const hkTrackerTypeTreeNode* m_contains;  // 32
    const hkTrackerTypeTreeNode* m_next;      // 40
};

class hkTrackerTypeLayout;

class hkStringBuf
{
public:
    char* m_data;                             // 0
    int m_length;                             // 8
    int m_capacity;                           // 12
    char m_inline[128];                       // 16

    void appendPrintf(const char* fmt, ...);
    void chompEnd(int n);
    void append(const char* s, int n);
};

class hkTrackerTypeLayout
{
public:
    struct Member
    {
        const hkTrackerTypeTreeNode* m_type;  // 0
        unsigned short m_offset;              // 8
        unsigned short m_size;                // 10
        const char* m_name;                   // 16
        int m_flags;                          // 20
        char m_pad[4];                        // 24
    };
    char m_base[16];                          // 0: hkReferencedObject
    const hkTrackerTypeTreeNode* m_type;      // 16
    Member* m_members;                        // 24
    int m_membersCount;                       // 32
    char m_rest[100];
};

class hkTrackerLayoutCalculator
{
public:
    const hkTrackerTypeLayout* getLayout(const hkTrackerTypeTreeNode* t);
    unsigned long long calcTypeSize(const hkTrackerTypeTreeNode* t);

protected:
    void _calcMemberNames(const hkTrackerTypeTreeNode* type, hkStringBuf& baseName,
                          hkArray<char, hkContainerHeapAllocator>& buffer,
                          hkArray<int, hkContainerHeapAllocator>& namesOffset);
};

extern "C" {
    void concatMemberName(const char* name, int index, hkStringBuf* baseName);
    void addName(hkStringBuf* baseName, hkArray<char, hkContainerHeapAllocator>* buffer,
                       hkArray<int, hkContainerHeapAllocator>* namesOffset);
}

void hkTrackerLayoutCalculator::_calcMemberNames(const hkTrackerTypeTreeNode* type, hkStringBuf& baseName,
                                                 hkArray<char, hkContainerHeapAllocator>& buffer,
                                                 hkArray<int, hkContainerHeapAllocator>& namesOffset)
{
    if (type == 0)
    {
        addName(&baseName, &buffer, &namesOffset);
        return;
    }

    switch (type->m_type)
    {
    case hkTrackerTypeTreeNode::TYPE_CLASS_TEMPLATE:
    case hkTrackerTypeTreeNode::TYPE_NAMED:
    case hkTrackerTypeTreeNode::TYPE_CLASS:
        {
            const hkTrackerTypeLayout* layout = getLayout(type);
            if (layout)
            {
                for (int i = 0; i < layout->m_membersCount; ++i)
                {
                    const hkTrackerTypeLayout::Member& member = layout->m_members[i];
                    const int oldLength = baseName.m_length;
                    concatMemberName(member.m_name, i, &baseName);
                    _calcMemberNames(member.m_type, baseName, buffer, namesOffset);
                    baseName.chompEnd(baseName.m_length - oldLength);
                }
            }
            break;
        }
    case hkTrackerTypeTreeNode::TYPE_POINTER:
    case hkTrackerTypeTreeNode::TYPE_REFERENCE:
        addName(&baseName, &buffer, &namesOffset);
        break;
    case hkTrackerTypeTreeNode::TYPE_ARRAY:
        {
            const int dimension = type->m_dimension;
            const hkTrackerTypeTreeNode* contained = type->m_contains;
            if (calcTypeSize(contained) >= 8)
            {
                for (int i = 0; i < dimension; ++i)
                {
                    const int oldLength = baseName.m_length;
                    baseName.append("[", -1);
                    baseName.appendPrintf("%i", i);
                    baseName.append("]", -1);
                    _calcMemberNames(contained, baseName, buffer, namesOffset);
                    baseName.chompEnd(baseName.m_length - oldLength);
                }
            }
            break;
        }
    default:
        break;
    }
}
}   // namespace ns_hkTrackerLayoutCalculator_calcMemberNames_hkStringBuf

// @f4 0x141abedd0  Havok/common/base/memory/tracker/layoutcalculator/hkTrackerLayoutCalculator.cpp:728
extern char str_empty_2;
extern char str_unknown_i;

void hkStringBuf_append(void* str, const char* text, int length);
void hkStringBuf_appendPrintf(void* str, const char* format, int value);
int hkString_strLen(const char* str);

void concatMemberName(void* str, int value, void* source)
{
    int length = *reinterpret_cast<int*>(reinterpret_cast<char*>(source) + 8) - 1;
    if (length > 0)
        hkStringBuf_append(source, &str_empty_2, -1);

    const char* text = static_cast<const char*>(str);
    if (text != 0)
    {
        int textLength = hkString_strLen(text);
        const char* end = text + textLength - 1;
        while (end >= text && *end != ':')
            --end;
        hkStringBuf_append(source, end + 1, -1);
    }
    else
    {
        hkStringBuf_appendPrintf(source, &str_unknown_i, value);
    }
}

// @f4 0x141abee80  Havok/common/base/memory/tracker/layoutcalculator/hkTrackerLayoutCalculator.cpp:751
// hkString's byte copy (dst, src, n) at 0x1416550a0 (the symbol map names that address memSet).
void hkString_memCpy(void* apDst, const void* apSrc, int aiBytes);

// src: inferred 0x141abee80 (hkTrackerLayoutCalculator.cpp, no symbol): appends a NUL-terminated name to a string
// pool and records its start offset.
void addName(const hkArray<char, hkContainerHeapAllocator>& arName, hkArray<char, hkContainerHeapAllocator>& arPool,
                   hkArray<int, hkContainerHeapAllocator>& arOffsets)
{
    arOffsets.pushBack(arPool.getSize());
    const int iSize = arName.getSize();
    char* pDst = arPool.expandBy(iSize);
    hkString_memCpy(pDst, arName.begin(), arName.getSize() - 1);
    arPool[arPool.getSize() - 1] = 0;
}

// @f4 0x141abf1d0
namespace ns_hkStorageStringMap_hkTrackerLayoutHandler_hkContainerHeapAllocator_ctor {
// src: PC_PDB_2019 0x141abf1d0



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

template class hkStringMap<hkTrackerLayoutHandler*, hkContainerHeapAllocator>;
}   // namespace ns_hkStorageStringMap_hkTrackerLayoutHandler_hkContainerHeapAllocator_ctor

// @f4 0x141abf1f0  Havok/common/base/container/stringmap/hkstringmap.h:48

void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_ctor(void* pThis, hkStringMapOperations operations);

void* hkStringMap_hkTrackerLayoutHandler_hkContainerHeapAllocator_ctor(void* pThis)
{
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_ctor(pThis, hkStringMapOperations());
    return pThis;
}

// @f4 0x141abf400  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkMemoryTracker_TypeDefinition_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141abf400)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};


template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkMemoryTracker_TypeDefinition_hkContainerHeapAllocator_dtor

// @f4 0x141abf460  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkTrackerLayoutBlock_hkContainerTempAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141abf460)


extern "C" void* hkContainerTempAllocator_s_alloc;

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
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkTrackerLayoutBlock_hkContainerTempAllocator_dtor

// @f4 0x141abf4c0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkTrackerTypeLayout_Member_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141abf4c0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[4];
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
}   // namespace ns_hkArray_hkTrackerTypeLayout_Member_hkContainerHeapAllocator_dtor

// @f4 0x141abf550  Havok/common/base/container/pointermap/hkpointermap.h:123
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor_uint64(void*);
void hkMapBase_clearAndDeallocate_uint64(void*, void*);

void hkPointerMap_dtor_hkTrackerTypeLayout(void* apArg1)
{
    hkMapBase_clearAndDeallocate_uint64(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor_uint64(apArg1);
}

// @f4 0x141abf580  Havok/common/base/container/pointermap/hkpointermap.h:123
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor_uint64(void*);
void hkMapBase_clearAndDeallocate_uint64(void*, void*);

void hkPointerMap_dtor_hkTrackerTypeTreeNode_uint64(void* apArg1)
{
    hkMapBase_clearAndDeallocate_uint64(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor_uint64(apArg1);
}

// @f4 0x141abf5b0  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hkTrackerTypeTreeCache_dtor {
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
}   // namespace ns_hkRefPtr_hkTrackerTypeTreeCache_dtor

// @f4 0x141abf610  Havok/common/base/container/stringmap/hkstoragestringmap.h:25
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_dtor(void*);
void hkStorageStringMap_hkTrackerLayoutHandler_hkContainerHeapAllocator_clear(void*);

void hkStorageStringMap_hkTrackerLayoutHandler_hkContainerHeapAllocator_dtor(void* apArg1)
{
    hkStorageStringMap_hkTrackerLayoutHandler_hkContainerHeapAllocator_clear(apArg1);
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_dtor(apArg1);
}

// @f4 0x141abf7a0  Havok/common/base/memory/tracker/layoutcalculator/handler/hkTrackerArrayLayoutHandler.h:18
namespace ns_hkTrackerArrayLayoutHandler_operator_new {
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

void hkTrackerArrayLayoutHandler_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkTrackerArrayLayoutHandler_operator_new

// @f4 0x141abf7d0  Havok/common/base/memory/tracker/layoutcalculator/handler/hkTrackerEnumLayoutHandler.h:23
namespace ns_hkTrackerEnumLayoutHandler_operator_new {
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

void hkTrackerEnumLayoutHandler_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkTrackerEnumLayoutHandler_operator_new

// @f4 0x141abf800  Havok/common/base/memory/tracker/layoutcalculator/handler/hkTrackerFlagsLayoutHandler.h:23
namespace ns_hkTrackerFlagsLayoutHandler_operator_new {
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

void hkTrackerFlagsLayoutHandler_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkTrackerFlagsLayoutHandler_operator_new

// @f4 0x141abf830  Havok/common/base/memory/tracker/layoutcalculator/handler/hkTrackerJobQueueLayoutHandler.h:39
namespace ns_hkTrackerJobQueueDynamicDataLayoutHandler_operator_new {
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

void hkTrackerJobQueueDynamicDataLayoutHandler_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkTrackerJobQueueDynamicDataLayoutHandler_operator_new

// @f4 0x141abf860  Havok/common/base/memory/tracker/layoutcalculator/handler/hkTrackerJobQueueLayoutHandler.h:22
namespace ns_hkTrackerJobQueueLayoutHandler_operator_new {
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

void hkTrackerJobQueueLayoutHandler_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkTrackerJobQueueLayoutHandler_operator_new

// @f4 0x141abf890  Havok/common/base/memory/tracker/layoutcalculator/handler/hkTrackerPadSpuLayoutHandler.h:18
namespace ns_hkTrackerPadSpuLayoutHandler_operator_new {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkTrackerPadSpuLayoutHandler : public hkReferencedObject {
public:
    static void* operator new(size_t nbytes);
public:
    static void operator delete(void* p, size_t nbytes);
};

// src: PC_PDB_2019 0x141abf890 (HK_DECLARE_CLASS_ALLOCATOR new)
void* hkTrackerPadSpuLayoutHandler::operator new(size_t nbytes) {
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_hkTrackerPadSpuLayoutHandler_operator_new

// @f4 0x141abf8c0  Havok/common/base/memory/tracker/layoutcalculator/handler/hkTrackerPointerMapLayoutHandler.h:18
namespace ns_hkTrackerPointerMapLayoutHandler_operator_new {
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

void hkTrackerPointerMapLayoutHandler_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkTrackerPointerMapLayoutHandler_operator_new

// @f4 0x141abf8f0  Havok/common/base/memory/tracker/layoutcalculator/handler/hkTrackerQueueLayoutHandler.h:18
namespace ns_hkTrackerQueueLayoutHandler_operator_new {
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

void hkTrackerQueueLayoutHandler_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkTrackerQueueLayoutHandler_operator_new

// @f4 0x141abf920  Havok/common/base/memory/tracker/layoutcalculator/handler/hkTrackerRefPtrLayoutHandler.h:18
namespace ns_hkTrackerRefPtrLayoutHandler_operator_new {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);




class hkTrackerSetLayoutHandler : public hkTrackerLayoutHandler {
public:
    static void* operator new(size_t nbytes);
};

// The class allocator: blocks come from the heap of the calling thread's router.
// src: PC_PDB_2019 0x141abf920
void* hkTrackerSetLayoutHandler::operator new(size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_hkTrackerRefPtrLayoutHandler_operator_new

// @f4 0x141abf950  Havok/common/base/memory/tracker/layoutcalculator/handler/hkTrackerSetLayoutHandler.h:18
namespace ns_hkTrackerSetLayoutHandler_operator_new {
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

void hkTrackerSetLayoutHandler_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkTrackerSetLayoutHandler_operator_new

// @f4 0x141abf980  Havok/common/base/memory/tracker/layoutcalculator/handler/hkTrackerStringMapLayoutHandler.h:18
namespace ns_hkTrackerStringMapLayoutHandler_operator_new {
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

void hkTrackerStringMapLayoutHandler_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkTrackerStringMapLayoutHandler_operator_new

// @f4 0x141abf9b0  Havok/common/base/memory/tracker/layoutcalculator/handler/hkTrackerStringPtrLayoutHandler.h:18
namespace ns_hkTrackerStringPtrLayoutHandler_operator_new {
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

void hkTrackerStringPtrLayoutHandler_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkTrackerStringPtrLayoutHandler_operator_new

// @f4 0x141abf9e0  Havok/common/base/memory/tracker/layoutcalculator/hkTrackerLayoutCalculator.h:19
namespace ns_hkTrackerTypeLayout_operator_new {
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

void hkTrackerTypeLayout_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkTrackerTypeLayout_operator_new

// @f4 0x141abfa10  Havok/common/base/memory/tracker/layoutcalculator/handler/hkTrackerArrayLayoutHandler.h:18
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkTrackerArrayLayoutHandler_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141abfa60  Havok/common/base/memory/tracker/layoutcalculator/handler/hkTrackerEnumLayoutHandler.h:23
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkTrackerEnumLayoutHandler_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141abfab0  Havok/common/base/memory/tracker/layoutcalculator/handler/hkTrackerFlagsLayoutHandler.h:23
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkTrackerFlagsLayoutHandler_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141abfb00  Havok/common/base/memory/tracker/layoutcalculator/handler/hkTrackerJobQueueLayoutHandler.h:39
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkTrackerJobQueueDynamicDataLayoutHandler_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141abfb50  Havok/common/base/memory/tracker/layoutcalculator/handler/hkTrackerJobQueueLayoutHandler.h:22
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkTrackerJobQueueLayoutHandler_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141abfba0  Havok/common/base/memory/tracker/layoutcalculator/hkTrackerLayoutCalculator.h:107
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkTrackerLayoutCalculator_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141abfbf0  Havok/common/base/memory/tracker/layoutcalculator/hkTrackerLayoutCalculator.h:90
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkTrackerLayoutHandler_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141abfc40  Havok/common/base/memory/tracker/layoutcalculator/handler/hkTrackerPadSpuLayoutHandler.h:18
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkTrackerPadSpuLayoutHandler_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141abfc90  Havok/common/base/memory/tracker/layoutcalculator/handler/hkTrackerPointerMapLayoutHandler.h:18
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkTrackerPointerMapLayoutHandler_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141abfce0  Havok/common/base/memory/tracker/layoutcalculator/handler/hkTrackerQueueLayoutHandler.h:18
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkTrackerQueueLayoutHandler_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141abfd30  Havok/common/base/memory/tracker/layoutcalculator/handler/hkTrackerRefPtrLayoutHandler.h:18
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkTrackerRefPtrLayoutHandler_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141abfd80  Havok/common/base/memory/tracker/layoutcalculator/handler/hkTrackerSetLayoutHandler.h:18
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkTrackerSetLayoutHandler_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141abfdd0  Havok/common/base/memory/tracker/layoutcalculator/handler/hkTrackerStringMapLayoutHandler.h:18
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkTrackerStringMapLayoutHandler_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141abfe20  Havok/common/base/memory/tracker/layoutcalculator/handler/hkTrackerStringPtrLayoutHandler.h:18
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkTrackerStringPtrLayoutHandler_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141abfe70  Havok/common/base/memory/tracker/layoutcalculator/hkTrackerLayoutCalculator.h:19
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkTrackerTypeLayout_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141abff00
namespace ns_hkTrackerArrayLayoutHandler_scalar_deleting_dtor {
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
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkTrackerArrayLayoutHandler_scalar_deleting_dtor

// @f4 0x141abff60
namespace ns_hkTrackerEnumLayoutHandler_scalar_deleting_dtor {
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
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkTrackerEnumLayoutHandler_scalar_deleting_dtor

// @f4 0x141abffc0
namespace ns_hkTrackerFlagsLayoutHandler_scalar_deleting_dtor {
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
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkTrackerFlagsLayoutHandler_scalar_deleting_dtor

// @f4 0x141ac0020
namespace ns_hkTrackerJobQueueDynamicDataLayoutHandler_scalar_deleting_dtor {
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
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkTrackerJobQueueDynamicDataLayoutHandler_scalar_deleting_dtor

// @f4 0x141ac0080
namespace ns_hkTrackerJobQueueLayoutHandler_scalar_deleting_dtor {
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
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkTrackerJobQueueLayoutHandler_scalar_deleting_dtor

// @f4 0x141ac00e0
namespace ns_hkTrackerLayoutCalculator_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkTrackerLayoutCalculator_dtor(void* self);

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
    hkTrackerLayoutCalculator_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x60 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkTrackerLayoutCalculator_scalar_deleting_dtor

// @f4 0x141ac0140
namespace ns_hkTrackerLayoutHandler_scalar_deleting_dtor {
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
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkTrackerLayoutHandler_scalar_deleting_dtor

// @f4 0x141ac01a0
namespace ns_hkTrackerPadSpuLayoutHandler_scalar_deleting_dtor {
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
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkTrackerPadSpuLayoutHandler_scalar_deleting_dtor

// @f4 0x141ac0200
namespace ns_hkTrackerPointerMapLayoutHandler_scalar_deleting_dtor {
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
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkTrackerPointerMapLayoutHandler_scalar_deleting_dtor

// @f4 0x141ac0260
namespace ns_hkTrackerQueueLayoutHandler_scalar_deleting_dtor {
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
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkTrackerQueueLayoutHandler_scalar_deleting_dtor

// @f4 0x141ac02c0
namespace ns_hkTrackerRefPtrLayoutHandler_scalar_deleting_dtor {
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
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkTrackerRefPtrLayoutHandler_scalar_deleting_dtor

// @f4 0x141ac0320
namespace ns_hkTrackerSetLayoutHandler_scalar_deleting_dtor {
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
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkTrackerSetLayoutHandler_scalar_deleting_dtor

// @f4 0x141ac0380
namespace ns_hkTrackerStringMapLayoutHandler_scalar_deleting_dtor {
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
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkTrackerStringMapLayoutHandler_scalar_deleting_dtor

// @f4 0x141ac03e0
namespace ns_hkTrackerStringPtrLayoutHandler_scalar_deleting_dtor {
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
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkTrackerStringPtrLayoutHandler_scalar_deleting_dtor

// @f4 0x141ac0440
namespace ns_hkTrackerTypeLayout_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkTrackerTypeLayout_dtor(void* self);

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
    hkTrackerTypeLayout_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x40 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkTrackerTypeLayout_scalar_deleting_dtor

// @f4 0x141ac04c0  Havok/common/base/container/array/hkarray.inl:406
namespace ns_hkArrayBase_hkTrackerLayoutBlock_append {



class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    template<typename T>
    static void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            dst[i] = src[i];
        }
    }
};

struct hkTrackerLayoutBlock;

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // src: PC_PDB_2019 0x141ac04c0
    void _append(hkMemoryAllocator& alloc, const T* a, int numtoinsert)
    {
        const int newsize = m_size + numtoinsert;
        if (newsize > getCapacity())
        {
            _reserve(alloc, newsize);
        }
        hkArrayUtil::copy<T>(m_data + m_size, a, numtoinsert);
        m_size = newsize;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<const hkTrackerLayoutBlock*>::_append(hkMemoryAllocator& alloc, const hkTrackerLayoutBlock* const* a, int numtoinsert);
}   // namespace ns_hkArrayBase_hkTrackerLayoutBlock_append

// @f4 0x141ac0560  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkMemoryTracker_TypeDefinition_clearAndDeallocate {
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

void hkArrayBase_hkMemoryTracker_TypeDefinition_clearAndDeallocate(ValueBuffer* buffer, hkMemoryAllocator* alloc)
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
}   // namespace ns_hkArrayBase_hkMemoryTracker_TypeDefinition_clearAndDeallocate

// @f4 0x141ac05c0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkTrackerLayoutBlock_clearAndDeallocate {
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

void hkArrayBase_hkTrackerLayoutBlock_clearAndDeallocate(ValueBuffer* buffer, hkMemoryAllocator* alloc)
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
}   // namespace ns_hkArrayBase_hkTrackerLayoutBlock_clearAndDeallocate

// @f4 0x141ac0620  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkTrackerTypeLayout_Member_clearAndDeallocate {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141ac0620)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem {
    uint64_t f[4];
};

template <typename T>
struct hkArrayBase {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator& alloc) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            alloc.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase<Elem>;
}   // namespace ns_hkArrayBase_hkTrackerTypeLayout_Member_clearAndDeallocate

// @f4 0x141ac0680  Havok/common/base/container/array/hkarray.inl:361
namespace ns_hkArrayBase_hkTrackerTypeLayout_Member_expandOne {
struct LocalEntryArray;

struct Member
{
    uint64_t m_type;
    uint64_t unk08;
    uint64_t m_name;
    uint64_t unk18;
};

struct EntryArray
{
    Member* data;
    int32_t size;
    uint32_t flags;
};
void hkArrayUtil_reserveMore(void*, LocalEntryArray*, uint32_t);

Member* hkArrayBase_hkTrackerTypeLayout_Member_expandOne(EntryArray* array, void* alloc)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(alloc, reinterpret_cast<LocalEntryArray*>(array), 0x20);

    return array->data + array->size++;
}
}   // namespace ns_hkArrayBase_hkTrackerTypeLayout_Member_expandOne

// @f4 0x141ac06e0  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_void_pushBack_hkTrackerLayoutCalculator {

// src: PC_PDB_2019 (hkArrayUtil::_reserveMore)
struct hkArrayUtil
{
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

// Copy-constructs n elements in place (Havok's hkArrayUtil::construct).
template <class T>
inline void hkConstructElements(T* p, int n, const T& t)
{
	for (int i = 0; i < n; ++i)
		p[i] = t;
}

// src: PC_PDB_2019 (hkArrayBase<T>: data, size, capacity and flags)
template <class T>
class hkArrayBase
{
public:
	enum { CAPACITY_MASK = 0x3fffffff };

	void _pushBack(hkMemoryAllocator& alloc, const T& e);

	T* m_data;
	int m_size;
	int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x141ac06e0
template <class T>
void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
	if (m_size == (m_capacityAndFlags & CAPACITY_MASK))
		hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
	hkConstructElements(m_data + m_size, 1, t);
	m_size++;
}

template void hkArrayBase<const void*>::_pushBack(hkMemoryAllocator& alloc, const void* const& e);
}   // namespace ns_hkArrayBase_void_pushBack_hkTrackerLayoutCalculator

// @f4 0x141ac0730  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hkMemoryTracker_TypeDefinition_reserve {
struct HashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void hkArrayUtil_reserve(HashSlot* slot, void* key, HashTable* table, int capacity, int mode);

HashSlot* hkArrayBase_hkMemoryTracker_TypeDefinition_reserve(HashTable* table, HashSlot* slot, void* alloc, int n)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < n)
    {
        const int doubled = count * 2;
        if (n < doubled)
            n = doubled;
        hkArrayUtil_reserve(slot, alloc, table, n, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hkMemoryTracker_TypeDefinition_reserve

// @f4 0x141ac0780  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hkTrackerLayoutBlock_reserve {
struct HashSlot;
struct HashTable;

struct LocalHashSlot
{
    uint32_t value;
};

struct LocalHashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot*,void*,HashTable*,int,int);

LocalHashSlot* hkArrayBase_hkTrackerLayoutBlock_reserve(LocalHashTable* table, LocalHashSlot* slot, void* alloc, int n)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < n)
    {
        const int doubled = count * 2;
        if (n < doubled)
            n = doubled;
        hkArrayUtil_reserve((HashSlot*)slot, alloc, (HashTable*)table, n, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hkTrackerLayoutBlock_reserve

// @f4 0x141ac07d0  Havok/common/base/container/array/hkarray.inl:310
namespace ns_hkArrayBase_hkMemoryTracker_TypeDefinition_setSize {
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[8];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141ac07d0
template <>
void hkArrayBase<Elem>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = n;
}
}   // namespace ns_hkArrayBase_hkMemoryTracker_TypeDefinition_setSize

// @f4 0x141ac08b0  Havok/common/base/container/stringmap/hkstoragestringmap.h:85
namespace ns_hkStorageStringMap_hkTrackerLayoutHandler_hkContainerHeapAllocator_clear {
typedef unsigned __int64 hkUlong;


class hkMemoryAllocator;
class hkTrackerLayoutHandler;
class Dummy;


namespace hkString {
void strFree(char* s, hkMemoryAllocator& a);
}

// hkContainerHeapAllocator::s_alloc (RTTI: hkContainerHeapAllocator::Allocator); the keys are freed with it.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

template <class Operations, class Allocator>
class hkCachedHashMap {
public:
    typedef Dummy* Iterator;

    Iterator getIterator() const;
    hkBool isValid(Iterator i) const;
    hkUlong getKey(Iterator i) const;
    Iterator getNext(Iterator i) const;
    void clear();

    void* m_elem;
    int m_numElems;
    int m_hashMod;
};

template <class V, class Allocator>
class hkStringMap {
public:
    typedef typename hkCachedHashMap<hkStringMapOperations, Allocator>::Iterator Iterator;

    Iterator getIterator() const { return m_map.getIterator(); }
    hkBool isValid(Iterator i) const { return m_map.isValid(i); }
    char* getKey(Iterator i) const { return reinterpret_cast<char*>(m_map.getKey(i)); }
    Iterator getNext(Iterator i) const { return m_map.getNext(i); }
    void clear() { m_map.clear(); }

    hkCachedHashMap<hkStringMapOperations, Allocator> m_map;
};

template <class V, class Allocator>
class hkStorageStringMap : public hkStringMap<V, Allocator> {
public:
    void clear();
};

// src: PC_PDB_2019 0x141ac08b0
template <>
void hkStorageStringMap<hkTrackerLayoutHandler*, hkContainerHeapAllocator>::clear() {
    for (Iterator it = this->getIterator(); this->isValid(it); it = this->getNext(it)) {
        hkString::strFree(this->getKey(it), hkContainerHeapAllocator_s_alloc);
    }
    hkStringMap<hkTrackerLayoutHandler*, hkContainerHeapAllocator>::clear();
}
}   // namespace ns_hkStorageStringMap_hkTrackerLayoutHandler_hkContainerHeapAllocator_clear

// @f4 0x141ac0950  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkMemoryTracker {
// src: PC_PDB_2019 0x140060630 (twin 0x141ac0950)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};


template struct hkArray<Elem>;
}   // namespace ns_hkArray_clearAndDeallocate_hkMemoryTracker

// @f4 0x141ac09b0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hkTrackerLayoutBlock_hkContainerTempAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x140060630 (twin 0x141ac09b0)


extern "C" void* hkContainerTempAllocator_s_alloc;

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
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkTrackerLayoutBlock_hkContainerTempAllocator_clearAndDeallocate

// @f4 0x141ac0a10  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkTrackerTypeLayout {
// src: PC_PDB_2019 0x140060630 (twin 0x141ac0a10)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[4];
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
}   // namespace ns_hkArray_clearAndDeallocate_hkTrackerTypeLayout

// @f4 0x141ac0a70  Havok/common/base/container/array/hkarray.h:351
namespace ns_hkArray_hkTrackerTypeLayout_Member_hkContainerHeapAllocator_expandOne {
struct Member
{
    uint64_t m_type;
    uint64_t unk08;
    uint64_t m_name;
    uint64_t unk18;
};

struct LocalEntryArray
{
    Member* data;
    int32_t size;
    uint32_t flags;
};

extern uint8_t hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(void* lock, LocalEntryArray* array, uint32_t count);

Member* hkArray_hkTrackerTypeLayout_Member_hkContainerHeapAllocator_expandOne(LocalEntryArray* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 0x20);

    return array->data + array->size++;
}
}   // namespace ns_hkArray_hkTrackerTypeLayout_Member_hkContainerHeapAllocator_expandOne

// @f4 0x141ac0c40  Havok/common/base/container/pointermap/hkpointermap.h:179
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0xc];
    int mc; // +0xc
};

struct Object2
{
    unsigned char m0; // +0x0
};

int hkMapBase_findKey_uint64(void*, void*, void*);

void* hkPointerMap_hkTrackerTypeTreeNode_int_hkContainerHeapAllocator_hasKey(Object* apArg1, Object2* apArg2, void* apArg3)
{
    apArg2->m0 = (hkMapBase_findKey_uint64(apArg1, apArg3, apArg3) <= apArg1->mc);
    return apArg2;
}

// @f4 0x141ac0cb0  Havok/common/base/container/stringmap/hkstoragestringmap.h:33
namespace ns_hkStorageStringMap_insert_hkTrackerLayoutHandler {
extern uint32_t hkContainerHeapAllocator_s_alloc;

// src: PC_PDB_2019 0x1417c8ad0
class Dummy;

// src: PC_PDB_2019 0x141654ea0


// src: PC_PDB_2019 hkCachedHashMap<hkStringMapOperations,hkContainerHeapAllocator>

// src: PC_PDB_2019 hkCachedHashMap<hkStringMapOperations,hkContainerHeapAllocator>
template <class Operations, class Allocator>
class hkCachedHashMap {
public:
    struct Elem;

    // src: PC_PDB_2019 0x1417c8ee0
    void insert(unsigned __int64 key, unsigned __int64 val);
    // src: PC_PDB_2019 0x1417c8ad0
    Dummy* findKey(unsigned __int64 key) const;
    // src: PC_PDB_2019 0x1417c8d60
    unsigned __int64 getKey(Dummy* it) const;
    // src: PC_PDB_2019 0x1417c90b0
    hkBool isValid(Dummy* it) const;

    Elem* m_elem;
    int m_numElems;
    int m_hashMod;
    Operations m_ops;
};

typedef hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> StringHashMap;

// src: PC_PDB_2019 0x141654ea0
namespace hkString {
char* strDup(const char* src, hkMemoryAllocator& alloc);
}

void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_setValue(StringHashMap* map, Dummy* it, unsigned __int64 val);

struct Type;

// A string-keyed map: thin typed wrappers over the shared hash map.
struct StringMap {
    Dummy* findKey(const char* key) const { return map.findKey((unsigned __int64)key); }
    hkBool isValid(Dummy* it) const { return map.isValid(it); }
    const char* getKey(Dummy* it) const { return (const char*)map.getKey(it); }
    void setValue(Dummy* it, Type* val) { hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_setValue(&map, it, (unsigned __int64)val); }
    void insert(const char* key, Type* val) { map.insert((unsigned __int64)key, (unsigned __int64)val); }

    StringHashMap map;
};

// A string map that owns copies of its keys.
struct StorageStringMap : StringMap {
};

// Sets the value stored under key, copying the key when it is new, and returns the stored key.
const char* hkStorageStringMap_insert_hkTrackerLayoutHandler(StorageStringMap* self, const char* key, Type* val)
{
    Dummy* it = self->findKey(key);
    if (!self->isValid(it))
    {
        key = hkString::strDup(key, *(hkMemoryAllocator*)&hkContainerHeapAllocator_s_alloc);
        self->insert(key, val);
    }
    else
    {
        key = self->getKey(it);
        self->setValue(it, val);
    }
    return key;
}
}   // namespace ns_hkStorageStringMap_insert_hkTrackerLayoutHandler

// @f4 0x141ac0d70  Havok/common/base/container/stringmap/hkstringmap.h:161
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_isValid(void*, void*);

void* hkStringMap_hkTrackerLayoutHandler_hkContainerHeapAllocator_isValid(void* apArg1, void* apArg2)
{
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_isValid(apArg1, apArg2);
    return apArg2;
}

// @f4 0x141ac0d90  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_void_hkContainerHeapAllocator_pushBack_hkTrackerLayoutCalculator {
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
}   // namespace ns_hkArray_void_hkContainerHeapAllocator_pushBack_hkTrackerLayoutCalculator

// @f4 0x141ac0df0  Havok/common/base/container/array/hkarray.h:348
namespace ns_hkArray_hkMemoryTracker_TypeDefinition_hkContainerHeapAllocator_setSize {
class hkMemoryAllocator {};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct LocalAlloc {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[8];
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x141ac0df0
template <>
void hkArray<Elem, LocalAlloc>::setSize(int size) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < size) {
        int cap2 = 2 * cap;
        int newCap = (size < cap2) ? cap2 : size;
        hkArrayUtil::_reserve(LocalAlloc::get(), this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = size;
}
}   // namespace ns_hkArray_hkMemoryTracker_TypeDefinition_hkContainerHeapAllocator_setSize
