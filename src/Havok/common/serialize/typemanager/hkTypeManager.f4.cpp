// Functions of Havok/common/serialize/typemanager/hkTypeManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "shared/hkStringMapOperations.h"

// @f4 0x141935bd0  Havok/common/serialize/typemanager/hkTypeManager.cpp:137
namespace ns_hkTypeManager_Type_asString {
class hkTypeManager
{
	public:
		class Type
		{
			public:
				void asText(hkOstream& stream) const;
				hkStringPtr asString() const;
		};
};

// src: PC_PDB_2019 0x141935bd0
hkStringPtr hkTypeManager::Type::asString() const
{
	hkArray<char> buffer;
	hkOstream stream(buffer);
	asText(stream);
	buffer.pushBack(0);
	return buffer.begin();
}
}   // namespace ns_hkTypeManager_Type_asString

// @f4 0x1419366d0  Havok/common/serialize/typemanager/hkTypeManager.cpp:577
namespace ns_hkTypeManager_copyType {
// Havok 2014.1 hkTypeManager.h, only what this function uses.
class hkTypeManager : public hkReferencedObject
{
	public:
		enum SubType
		{
			SUB_TYPE_INVALID,
			SUB_TYPE_VOID,
			SUB_TYPE_BYTE,
			SUB_TYPE_REAL,
			SUB_TYPE_INT,
			SUB_TYPE_CSTRING,
			SUB_TYPE_CLASS,
			SUB_TYPE_POINTER,
			SUB_TYPE_ARRAY,
			SUB_TYPE_TUPLE,
			SUB_TYPE_COUNT_OF
		};

		struct Type
		{
			__forceinline hkBool isClass() const { return m_subType == SUB_TYPE_CLASS; }
			__forceinline SubType getSubType() const { return m_subType; }

			static void __cdecl getTypePath(Type* type, hkArray<Type*>& types);

			protected:
			SubType m_subType;
			Type* m_parent;
			union
			{
				const char* m_name;
				int m_size;
			} m_extra;
		};

		Type* addClass(const char* clsName);
		hkBool isOwned(Type* type) const;
		Type* copyType(Type* type);
		Type* getSubType(SubType type) const { return m_builtInTypes[type]; }
		Type* replaceParent(Type* typeIn, Type* parent);

	public:
		Type* m_homogenousClass;
		Type* m_builtInTypes[SUB_TYPE_COUNT_OF];
};

// hkTypeManager::Type::getTypeName (name missing from the shared map)
extern "C" const char* hkTypeManager_Type_getTypeName(const hkTypeManager::Type* type);

// src: PC_PDB_2019 0x1419366d0
hkTypeManager::Type* hkTypeManager::copyType(Type* type)
{
	if ( isOwned(type) )
	{
		return type;
	}

	hkInplaceArray<Type*, 16> path;
	Type::getTypePath(type, path);

	Type* last = path.back();
	Type* newType;
	if ( last->getSubType() == SUB_TYPE_CLASS )
	{
		newType = addClass(hkTypeManager_Type_getTypeName(last));
	}
	else
	{
		newType = getSubType(last->getSubType());
	}

	if ( !newType )
	{
		return 0;
	}
	for ( int i = path.getSize() - 2; i >= 0; i-- )
	{
		newType = replaceParent(path[i], newType);
	}
	return newType;
}
}   // namespace ns_hkTypeManager_copyType

// @f4 0x141936a30  Havok/common/serialize/typemanager/hkTypeManager.cpp:513
// hkTypeManager::replaceTerminal
// src: PC_PDB_2019 0x141936a30

class hkTypeManager {
public:
    struct Type {
        int m_subType;   // 00
        Type* m_parent;  // 08
    };

    Type* replaceParent(Type* type, Type* newParent);
    Type* replaceTerminal(Type* type, Type* newTerminal);
};

hkTypeManager::Type* hkTypeManager::replaceTerminal(Type* type, Type* newTerminal)
{
    hkInplaceArray<Type*, 16> path;
    Type* cur = type;
    do {
        path.pushBack(cur);
        cur = cur->m_parent;
    } while (cur != 0);
    if (path[path.getSize() - 1] == newTerminal) {
        return type;
    }
    Type* result = newTerminal;
    for (int i = path.getSize() - 1; i >= 0; --i) {
        result = replaceParent(path[i], result);
    }
    return result;
}

// @f4 0x1419372e0  Havok/common/serialize/typemanager/hkTypeManager.cpp:222
namespace ns_hkTypeManager_ctor {
// src: PC_PDB_2019 0x1419372e0

// String hash map header: 0x18 bytes, constructor takes the operations by value.
struct StringHashMap
{
    void* m_elem;      // 0x00
    int m_numElems;    // 0x08
    int m_hashMod;     // 0x0c
    int m_pad10;       // 0x10
    int m_pad14;       // 0x14
};

// Integer multi map: 0x10 bytes.
struct IntMultiMap
{
    void* m_elem;    // 0x00
    int m_numElems;  // 0x08
    int m_hashMod;   // 0x0c
};

// Fixed-size element pool. alloc() is the inline fast path the ctor uses.
class hkMemoryAllocator;
class hkFreeList
{
public:
    struct Element
    {
        Element* m_next;
    };

    void* alloc()
    {
        if (m_free != 0)
        {
            --m_numFreeElements;
            Element* data = m_free;
            m_free = m_free->m_next;
            return data;
        }
        if (m_top >= m_blockEnd)
        {
            return addSpace();
        }
        --m_numFreeElements;
        void* data = m_top;
        m_top += m_elementSize;
        return data;
    }

protected:
    void* addSpace();

private:
    Element* m_free;                      // 0x00
    unsigned __int64 m_elementSize;       // 0x08
    void* m_lastIncrementalBlock;         // 0x10
    void* m_activeBlocks;                 // 0x18
    void* m_freeBlocks;                   // 0x20
    unsigned __int64 m_blockSize;         // 0x28
    unsigned __int64 m_align;             // 0x30
    unsigned __int64 m_numBlockElements;  // 0x38
    unsigned char* m_top;                 // 0x40
    unsigned char* m_blockEnd;            // 0x48
    hkMemoryAllocator* m_elementAllocator;             // 0x50
    hkMemoryAllocator* m_blockAllocator;               // 0x58
    unsigned __int64 m_totalNumElements;  // 0x60
    unsigned __int64 m_numFreeElements;   // 0x68
};

extern "C" void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_ctor(void* map, hkStringMapOperations operations);
extern "C" void hkMultiMap_ctor_uint64_hkMultiMapOperations(void* map);
extern "C" void hkString_memSet(void* dst, int fill, unsigned __int64 count);
extern "C" void hkMultiMap_insert_uint64_hkMultiMapOperations(void* map, unsigned int key, void* value);
extern "C" void hkFreeList_ctor(void* freeList, unsigned __int64 elementSize,
                              unsigned __int64 alignment, unsigned __int64 blockSize,
                              void* elementAllocator, void* blockAllocator);

class hkTypeManager : public hkReferencedObject
{
public:
    enum SubType
    {
        SUB_TYPE_INVALID = 0,
        SUB_TYPE_VOID = 1,
        SUB_TYPE_BYTE = 2,
        SUB_TYPE_REAL = 3,
        SUB_TYPE_INT = 4,
        SUB_TYPE_CSTRING = 5,
        SUB_TYPE_CLASS = 6
    };

    struct Type
    {
        int m_subType;      // 0x00
        Type* m_parent;     // 0x08
        union
        {
            const char* m_name;
            int m_size;
        } m_extra;          // 0x10

        unsigned int calcHash() const;
    };

    hkTypeManager();
    Type* _addBuiltIn(SubType subType);

private:
    Type* m_homogenousClass;       // 0x10
    Type* m_builtInTypes[10];      // 0x18
    StringHashMap m_classMap;      // 0x68
    IntMultiMap m_typeMultiMap;    // 0x80
    hkFreeList m_typeFreeList;     // 0x90
};

hkTypeManager::hkTypeManager()
{
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_ctor(&m_classMap, hkStringMapOperations());
    hkMultiMap_ctor_uint64_hkMultiMapOperations(&m_typeMultiMap);
    hkFreeList_ctor(&m_typeFreeList, 0x18, 8, 0x800, 0, 0);

    hkString_memSet(m_builtInTypes, 0, 0x50);

    _addBuiltIn(SUB_TYPE_VOID);
    _addBuiltIn(SUB_TYPE_INT);
    _addBuiltIn(SUB_TYPE_REAL);
    _addBuiltIn(SUB_TYPE_CSTRING);
    _addBuiltIn(SUB_TYPE_BYTE);

    Type* homogenous = static_cast<Type*>(m_typeFreeList.alloc());
    homogenous->m_subType = SUB_TYPE_CLASS;
    homogenous->m_parent = 0;
    homogenous->m_extra.m_name = 0;

    unsigned int hash = homogenous->calcHash();
    hkMultiMap_insert_uint64_hkMultiMapOperations(&m_typeMultiMap, hash, homogenous);
    m_homogenousClass = homogenous;
}
}   // namespace ns_hkTypeManager_ctor
