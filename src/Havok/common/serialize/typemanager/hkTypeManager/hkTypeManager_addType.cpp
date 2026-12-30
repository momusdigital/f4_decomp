// src: hkTypeManager::_addType, Havok 2013.2 SDK Source/Common/Serialize/TypeManager/hkTypeManager.cpp:262-286; layout from PDB facts (PC_PDB_2019 0x1419374d0, hkTypeManager.obj, params typeIn). getNext is the SDK inline member, Havok 2014.1 SDK (hk2014_1_0_r1) Source/Common/Base/Container/PointerMultiMap/hkMultiMap.h:247, written here as a specialisation; hkFreeList::alloc is Source/Common/Base/Memory/Allocator/FreeList/hkFreeList.inl:70-96, layout Source/Common/Base/Memory/Allocator/FreeList/hkFreeList.h:197-232.
#include "hkPlanarPrelude.h"
#include "hkMultiMap.h"

// hkMultiMap<hkUint64, hkUint64>::insert (SDK Source/Common/Base/Container/PointerMultiMap/hkMultiMap.h:101, not carried in the shared hkMultiMap.h), called by address.
extern "C" void hkMultiMap_insert_uint64_hkMultiMapOperations(hkMultiMap<hkUint64, hkUint64>* map, hkUint64 key, hkUint64 val);

template <>
inline hkMultiMap<hkUint64, hkUint64>::Iterator hkMultiMap<hkUint64, hkUint64>::getNext(Iterator it, hkUint64 key) const;

class hkFreeList
{
public:
    struct Element
    {
        Element* m_next;
    };
    struct Block
    {
        Block* m_next;
        unsigned char* m_elementsAlloc;
        unsigned char* m_elements;
        hk_size_t m_numElements;
    };

    __forceinline void* alloc()
    {
        if (m_free)
        {
            m_numFreeElements--;
            void* data = m_free;
            m_free = m_free->m_next;
            return data;
        }
        if (m_top >= m_blockEnd)
        {
            return addSpace();
        }
        m_numFreeElements--;
        void* data = m_top;
        m_top += m_elementSize;
        return data;
    }

protected:
    void* addSpace();

    Element* m_free;
    hk_size_t m_elementSize;
    Block* m_lastIncrementalBlock;
    Block* m_activeBlocks;
    Block* m_freeBlocks;
    hk_size_t m_blockSize;
    hk_size_t m_align;
    hk_size_t m_numBlockElements;
    unsigned char* m_top;
    unsigned char* m_blockEnd;
    hkMemoryAllocator* m_elementAllocator;
    hkMemoryAllocator* m_blockAllocator;
    hk_size_t m_totalNumElements;
    hk_size_t m_numFreeElements;
};

class hkTypeManager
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
        friend class hkTypeManager;

        hkUint32 calcHash() const;

    protected:
        hkBool _equals(const Type& rhs) const;

    public:
        SubType m_subType;
        Type* m_parent;
        union
        {
            const char* m_name;
            int m_size;
        } m_extra;
    };

    Type* _addType(const Type& typeIn);

    // The hkPointerMultiMap forwards (SDK Source/Common/Base/Container/PointerMultiMap/hkPointerMultiMap.h:79-98,194-240) over the shared hkMultiMap, which declares only getNext of them.
    struct TypeMultiMap
    {
        hkMultiMap<hkUint64, hkUint64> m_map;
        typedef hkMultiMap<hkUint64, hkUint64>::Iterator Iterator;
        __forceinline Iterator findKey(hkUint64 key) const { return m_map.findKey(key); }
        __forceinline hkBool isValid(Iterator it) const { return m_map.isValid(it); }
        __forceinline Iterator getNext(Iterator it, hkUint64 key) const { return m_map.getNext(it, key); }
        __forceinline hkUint64 getValue(Iterator it) const { return m_map.getValue(it); }
        __forceinline void insert(hkUint64 key, hkUint64 val) { hkMultiMap_insert_uint64_hkMultiMapOperations(&m_map, key, val); }
    };

    char pad[0x80];
    TypeMultiMap m_typeMultiMap;
    hkFreeList m_typeFreeList;
};

template <>
inline hkMultiMap<hkUint64, hkUint64>::Iterator hkMultiMap<hkUint64, hkUint64>::getNext(Iterator it, hkUint64 key) const
{
    int i = HK_MULTI_MAP_ITERATOR_TO_INDEX(it) + 1;
    int hashMod = m_hashMod;
    for (;;)
    {
        for (; i <= hashMod; i++)
        {
            if (!hkMultiMapOperations<hkUint64>::isValid(m_elem[i].key)) return HK_MULTI_MAP_INDEX_TO_ITERATOR(hashMod + 1);
            if (hkMultiMapOperations<hkUint64>::equal(m_elem[i].key, key)) return HK_MULTI_MAP_INDEX_TO_ITERATOR(i);
        }
        i = 0;
    }
}

// @f4-second-body 0x141935f20
hkBool hkTypeManager::Type::_equals(const Type& rhs) const
{
    if (m_subType != rhs.m_subType || m_parent != rhs.m_parent)
    {
        return false;
    }
    switch (m_subType)
    {
        case hkTypeManager::SUB_TYPE_CLASS: return m_extra.m_name == rhs.m_extra.m_name;
        case hkTypeManager::SUB_TYPE_TUPLE: return m_extra.m_size == rhs.m_extra.m_size;
        default: return true;
    }
}

hkTypeManager::Type* hkTypeManager::_addType(const Type& typeIn)
{
    const hkUint32 hash = typeIn.calcHash();
    TypeMultiMap::Iterator iter = m_typeMultiMap.findKey(hash);
    for (; m_typeMultiMap.isValid(iter); iter = m_typeMultiMap.getNext(iter, hash))
    {
        Type* type = (Type*)m_typeMultiMap.getValue(iter);
        if (typeIn._equals(*type))
        {
            return type;
        }
    }
    Type* type = (Type*)m_typeFreeList.alloc();
    *type = typeIn;
    m_typeMultiMap.insert(hash, (hkUint64)type);
    return type;
}
