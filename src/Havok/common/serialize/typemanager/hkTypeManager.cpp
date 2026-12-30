// Functions of Havok/common/serialize/typemanager/hkTypeManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <cstdint>
#include <stdint.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/ValueBuffer.h"
#include "shared/hkCachedHashMap.h"
#include "shared/hkObj.h"
#include "shared/hkStringMapOperations.h"
#include "hkMultiMap.h"
#include "shared/ListNode.h"
#include "types/hkFreeList.h"
#include "types/hkLegacyType.h"

// @f4 0x141935b30  Havok/common/serialize/typemanager/hkTypeManager.cpp:88
namespace ns_hkTypeManager_Type_findTerminal {
struct hkTypeManager
{
    enum SubType : int
    {
        SUB_TYPE_INVALID = 0x0,
        SUB_TYPE_VOID = 0x1,
        SUB_TYPE_BYTE = 0x2,
        SUB_TYPE_REAL = 0x3,
        SUB_TYPE_INT = 0x4,
        SUB_TYPE_CSTRING = 0x5,
        SUB_TYPE_CLASS = 0x6,
        SUB_TYPE_POINTER = 0x7,
        SUB_TYPE_ARRAY = 0x8,
        SUB_TYPE_TUPLE = 0x9,
        SUB_TYPE_COUNT_OF = 0xA,
    };

    struct Type
    {
        SubType m_subType;  // offset 0
        Type* m_parent;     // offset 8
        union
        {
            const char* m_name;
            int m_size;
        } m_extra;          // offset 16

        Type* findTerminal();
    };
};

// Returns the last type in the parent chain (the terminal ancestor).
hkTypeManager::Type* hkTypeManager::Type::findTerminal()  // src: PC_PDB_2019 0x141935b30
{
    Type* terminal = this;
    for (Type* parent = m_parent; parent != nullptr; parent = parent->m_parent)
        terminal = parent;
    return terminal;
}
}   // namespace ns_hkTypeManager_Type_findTerminal

// @f4 0x141935b60  Havok/common/serialize/typemanager/hkTypeManager.cpp:21
namespace ns_hkTypeManager_Type_getTupleSize {
struct Type;

struct Type
{
    int m0; // +0x0
    uint8_t pad4[0xc];
    int m10; // +0x10
    int getTupleSize();
};


int Type::getTupleSize()
{
    if (m0 == 9)
    {
        return m10;
    }
    return -1;
}
}   // namespace ns_hkTypeManager_Type_getTupleSize

// @f4 0x141935b80  Havok/common/serialize/typemanager/hkTypeManager.cpp:26
namespace ns_hkTypeManager_Type_getTypeName {
struct Type;

struct Type
{
    int m0; // +0x0
    uint8_t pad4[0xc];
    void* m10; // +0x10
    void* getTypeName();
};


void*Type::getTypeName()
{
    if (m0 == 6)
    {
        return m10;
    }
    return 0;
}
}   // namespace ns_hkTypeManager_Type_getTypeName

// @f4 0x141935ba0  Havok/common/serialize/typemanager/hkTypeManager.cpp:65
int hkTypeManager_Type_calcHash_2();

int hkTypeManager_Type_calcHash()
{
    int result = hkTypeManager_Type_calcHash_2();
    return (result == -1 ? 0x7af1f32a : result);
}

// @f4 0x141935bc0  Havok/common/serialize/typemanager/hkTypeManager.cpp:132
void hkTypeManager_Type_asText_2();

void hkTypeManager_Type_asText(void)
{
    hkTypeManager_Type_asText_2();
    return;
}

// @f4 0x141935cb0  Havok/common/serialize/typemanager/hkTypeManager.cpp:205
namespace ns_hkTypeManager_Type_isEqual {
struct Object;

struct Object
{
    unsigned char m0; // +0x0
};

void hkTypeManager_Type_isEqual_2(void*, void*, void*);

void* hkTypeManager_Type_isEqual(void* apArg1, Object* apArg2, void* type)
{
    if (type == apArg1)
    {
        apArg2->m0 = 1;
        return apArg2;
    }
    hkTypeManager_Type_isEqual_2(apArg2, apArg1, type);
    return apArg2;
}
}   // namespace ns_hkTypeManager_Type_isEqual

// @f4 0x141935cf0  Havok/common/serialize/typemanager/hkTypeManager.cpp:98
namespace ns_hkTypeManager_Type_asText_2 {
struct StringBuilder;

StringBuilder* hkOstream_operator_shl_char_2(StringBuilder* builder, const char* text);
StringBuilder* hkOstream_operator_shl_int(StringBuilder* builder, uint32_t value);

extern char str_empty_6[];
extern char str_int[];
extern char str_empty_4[];
extern char str_empty_21[];
extern char str_empty_44[];
extern char str_empty_45[];

struct Type {
    int32_t m_subType;
    uint32_t unk04;
    Type* m_parent;
    uint32_t value;
};

const char* hkTypeManager_Type_getTypeName(Type* node);

void hkTypeManager_Type_asText_2(Type* cur, StringBuilder* stream)
{
    if (!cur)
        return;

    do {
        switch (cur->m_subType) {
        case 0:
            hkOstream_operator_shl_char_2(stream, str_empty_6);
            break;
        case 1:
            hkOstream_operator_shl_char_2(stream, "void");
            break;
        case 2:
            hkOstream_operator_shl_char_2(stream, "byte");
            break;
        case 3:
            hkOstream_operator_shl_char_2(stream, "real");
            break;
        case 4:
            hkOstream_operator_shl_char_2(stream, str_int);
            break;
        case 5:
            hkOstream_operator_shl_char_2(stream, "cstring");
            break;
        case 6: {
            const char* name = hkTypeManager_Type_getTypeName(cur);
            if (name) {
                name = hkTypeManager_Type_getTypeName(cur);
                hkOstream_operator_shl_char_2(hkOstream_operator_shl_char_2(stream, "class "), name);
            } else {
                hkOstream_operator_shl_char_2(stream, "homogeneous/variant class");
            }
            break;
        }
        case 7:
            hkOstream_operator_shl_char_2(stream, str_empty_4);
            break;
        case 8:
            hkOstream_operator_shl_char_2(stream, str_empty_21);
            break;
        case 9:
            hkOstream_operator_shl_char_2(hkOstream_operator_shl_int(hkOstream_operator_shl_char_2(stream, str_empty_44), cur->value), str_empty_45);
            break;
        }
        cur = cur->m_parent;
    } while (cur);
}
}   // namespace ns_hkTypeManager_Type_asText_2

// @f4 0x141935e60  Havok/common/serialize/typemanager/hkTypeManager.cpp:149
namespace ns_hkTypeManager_Type_getTypePath {
struct EntryArray;

struct PtrArray {
    void** data;
    uint32_t unk08;
    uint32_t unk0c;
};


extern char hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*, EntryArray*, uint32_t);

void hkTypeManager_Type_getTypePath(ListNode* type, PtrArray* types)
{
    types->unk08 = 0;
    while (type != 0) {
        if (types->unk08 == (types->unk0c & 0x3fffffff))
            hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, reinterpret_cast<EntryArray*>(types), 8);

        types->data[(int64_t)(int32_t)types->unk08] = type;
        types->unk08++;
        type = type->next;
    }
}
}   // namespace ns_hkTypeManager_Type_getTypePath

// @f4 0x141935ed0  Havok/common/serialize/typemanager/hkTypeManager.cpp:31
namespace ns_hkTypeManager_Type_calcHash_2 {
struct Type {
    uint32_t unk00;
    uint32_t unk04;
    Type* next;
    uint32_t unk10;
};

uint32_t hkTypeManager_Type_calcHash_2(Type* cur)
{
    uint32_t hash = 0;
    do
    {
        hash = _rotl(hash, 1);
        uint32_t kind = cur->unk00;
        hash ^= kind * 0x9e3779b1u;
        switch (kind)
        {
        case 6:
            hash ^= (uint32_t)(uintptr_t)cur;
            break;
        case 9:
            hash ^= cur->unk10;
            break;
        }
        cur = cur->next;
    } while (cur != 0);
    return hash;
}
}   // namespace ns_hkTypeManager_Type_calcHash_2

// @f4 0x141935f20  Havok/common/serialize/typemanager/hkTypeManager.cpp:72
namespace ns_hkTypeManager_Type_equals {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
    int m10; // +0x10
};

struct Object2
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
    int m10; // +0x10
};

struct Object3
{
    unsigned char m0; // +0x0
};


Object3* hkTypeManager_Type_equals(Object* apArg1, Object3* apArg2, Object2* rhs)
{
    if (apArg1->m0 == rhs->m0 && apArg1->m8 == rhs->m8)
    {
        if (apArg1->m0 != 6)
        {
            if (apArg1->m0 != 9)
            {
                apArg2->m0 = 1;
                return apArg2;
            }
            apArg2->m0 = (apArg1->m10 == rhs->m10);
            return apArg2;
        }
        apArg2->m0 = ((void*)(*(void**)&apArg1->m10) == (void*)(*(void**)&rhs->m10));
        return apArg2;
    }
    apArg2->m0 = 0;
    return apArg2;
}
}   // namespace ns_hkTypeManager_Type_equals

// @f4 0x141935f80  Havok/common/serialize/typemanager/hkTypeManager.cpp:159
namespace ns_hkTypeManager_Type_isEqual_2 {
// hkTypeManager::Type::_isEqual
// src: PC_PDB_2019 0x141935f80

class hkTypeManager {
public:
    enum SubType {
        SUB_TYPE_CLASS = 6,
        SUB_TYPE_TUPLE = 9
    };

    struct Type {
        SubType m_subType;  // 00
        Type* m_parent;     // 08

    protected:
        static hkBool __cdecl _isEqual(const Type* a, const Type* b);
    };
};

int hkTypeManager_Type_getTupleSize(const hkTypeManager::Type* type);
const char* hkTypeManager_Type_getTypeName(const hkTypeManager::Type* type);

hkBool hkTypeManager::Type::_isEqual(const Type* a, const Type* b)
{
    while (a && b) {
        if (a->m_subType != b->m_subType) {
            return false;
        }
        switch (a->m_subType) {
        case SUB_TYPE_CLASS: {
            const char* nameA = hkTypeManager_Type_getTypeName(a);
            const char* nameB = hkTypeManager_Type_getTypeName(b);
            if (nameA == 0 || nameB == 0) {
                return true;
            }
            if (hkString::strCmp(nameA, nameB) != 0) {
                return false;
            }
            break;
        }
        case SUB_TYPE_TUPLE: {
            if (hkTypeManager_Type_getTupleSize(a) != hkTypeManager_Type_getTupleSize(b)) {
                return false;
            }
            break;
        }
        default:
            break;
        }
        a = a->m_parent;
        b = b->m_parent;
    }
    return a == 0 && b == 0;
}
}   // namespace ns_hkTypeManager_Type_isEqual_2

// @f4 0x141936050  Havok/common/serialize/typemanager/hkTypeManager.cpp:470
namespace ns_hkTypeManager_addClass {
// src: PC_PDB_2019 0x141936050
// Havok/Common/Serialize/TypeManager/hkTypeManager.cpp

class Dummy;

// The class-name map: an opaque handle plus the hash/value pairs stored in it.
template <class OPS, class ALLOC>
struct hkCachedHashMap
{
    Dummy* findKey(unsigned __int64 key) const;
    hkBool isValid(Dummy* dummy) const;
    unsigned __int64 getKey(Dummy* dummy) const;
    void insert(unsigned __int64 key, unsigned __int64 value);
    char m_storage[0x18];
};

// Replaces the value held at an existing map handle.
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_setValue(hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator>* map,
                   Dummy* dummy, void* value);


template <class KEY, class VALUE, class OPS, class ALLOC>
struct hkMultiMap
{
    void insert(KEY key, VALUE value);
    char m_storage[0x10];
};

// A pool of fixed-size type records: a free chain, then a bump-allocated block.
struct hkFreeList
{
    friend struct hkTypeManager;

    void* m_freeChain;              // +0x00
    unsigned __int64 m_itemSize;    // +0x08
    char m_gap0[8];                 // +0x10
    void* m_current;                // +0x18
    char m_gap1[0x20];              // +0x20
    void* m_next;                   // +0x40
    void* m_end;                    // +0x48
    char m_gap2[0x18];              // +0x50
    unsigned __int64 m_count;       // +0x68

protected:
    void* addSpace();
};

extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

struct hkTypeManager
{
    struct Type
    {
        int m_subType;              // +0x00
        Type* m_parent;             // +0x08
        const char* m_name;         // +0x10
        unsigned int calcHash() const;
    };

    Type* getClass(const char* clsName) const;
    Type* addClass(const char* clsName);

    char m_gap0[0x10];
    Type* m_homogenousClass;                                        // +0x10
    Type* m_builtInTypes[10];                                       // +0x18
    hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_classMap; // +0x68
    hkMultiMap<unsigned __int64, unsigned __int64,
               hkMultiMapOperations<unsigned __int64>, hkContainerHeapAllocator> m_typeMultiMap; // +0x80
    hkFreeList m_typeFreeList;                                      // +0x90
};

hkTypeManager::Type* hkTypeManager::addClass(char const* clsName)
{
    Type* type = getClass(clsName);
    if (type)
    {
        return type;
    }

    hkFreeList& freeList = m_typeFreeList;
    if (freeList.m_freeChain)
    {
        --freeList.m_count;
        type = static_cast<Type*>(freeList.m_freeChain);
        freeList.m_freeChain = *static_cast<void**>(static_cast<void*>(type));
    }
    else
    {
        void* slot = freeList.m_next;
        if (slot >= freeList.m_end)
        {
            slot = freeList.addSpace();
        }
        else
        {
            --freeList.m_count;
            freeList.m_next = static_cast<char*>(slot) + freeList.m_itemSize;
        }
        type = static_cast<Type*>(slot);
    }

    type->m_subType = 6;
    type->m_parent = 0;

    typedef hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> ClassMap;
    Dummy* dummy = m_classMap.findKey(reinterpret_cast<unsigned __int64>(clsName));
    hkBool valid = m_classMap.isValid(dummy);
    const char* name;
    if (!valid)
    {
        name = hkString::strDup(clsName, hkContainerHeapAllocator_s_alloc);
        m_classMap.insert(reinterpret_cast<unsigned __int64>(name),
                          reinterpret_cast<unsigned __int64>(type));
    }
    else
    {
        name = reinterpret_cast<const char*>(m_classMap.getKey(dummy));
        hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_setValue(&m_classMap, dummy, type);
    }

    type->m_name = name;
    m_typeMultiMap.insert(static_cast<unsigned __int64>(type->calcHash()),
                          reinterpret_cast<unsigned __int64>(type));
    return type;
}
}   // namespace ns_hkTypeManager_addClass

// @f4 0x141936170  Havok/common/serialize/typemanager/hkTypeManager.cpp:307
// src: PC_PDB_2019 0x141936170 (declaration types; members are read and written at byte offsets)

extern uint8_t hkContainerHeapAllocator_s_alloc[];
uint64_t hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_getKey(uint8_t*, uint8_t*);
uint8_t* hkString_strDup_hkMemoryAllocator(uint8_t*, uint8_t*);
uint8_t* hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_findKey(uint8_t*, uint64_t);
uint8_t* hkTypeManager_getClass(uint8_t*, uint8_t*);
void hkString_strFree_hkMemoryAllocator(uint8_t*, uint8_t*);
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert(uint8_t*, uint64_t, uint64_t);
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_isValid(uint8_t*, uint8_t*, uint8_t*);
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_remove_Dummy(uint8_t*, uint8_t*);
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_setValue(uint8_t*, uint8_t*, uint8_t*);

void hkTypeManager_renameClass(uint8_t* self, uint8_t* clsName, uint8_t* newName)
{
    uint8_t h20;
    uint8_t* v0;
    uint8_t* v1;
    uint8_t* v2;
    uint8_t* v3;
    uint8_t* v4;
    uint8_t* v5;
    uint8_t* v6;
    uint8_t* v7;
    uint8_t* r0;
    uint8_t* r1;
    uint8_t* findKey;
    uint64_t key;
    uint8_t* findKey2;
    uint8_t* hkMemoryAllocator;
    uint64_t key2;
    r0 = hkTypeManager_getClass(self, clsName);
    if (((uint64_t)r0 != (uint64_t)0)) {
        r1 = hkTypeManager_getClass(self, newName);
        if (((uint64_t)r1 == (uint64_t)0)) {
            findKey = hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_findKey((self + 0x68), (uint64_t)clsName);
            hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_isValid((self + 0x68), (uint8_t*)&h20, findKey);
            if ((h20 != (uint8_t)0x0)) {
                key = hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_getKey((self + 0x68), findKey);
                hkString_strFree_hkMemoryAllocator((uint8_t*)key, hkContainerHeapAllocator_s_alloc);
                hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_remove_Dummy((self + 0x68), findKey);
            }
            findKey2 = hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_findKey((self + 0x68), (uint64_t)newName);
            hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_isValid((self + 0x68), (uint8_t*)&h20, findKey2);
            if ((h20 == (uint8_t)0x0)) {
                hkMemoryAllocator = hkString_strDup_hkMemoryAllocator(newName, hkContainerHeapAllocator_s_alloc);
                hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert((self + 0x68), (uint64_t)hkMemoryAllocator, (uint64_t)r0);
                v0 = hkMemoryAllocator;
            } else {
                key2 = hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_getKey((self + 0x68), findKey2);
                hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_setValue((self + 0x68), findKey2, r0);
                v0 = (uint8_t*)key2;
            }
            *(uint64_t*)(r0 + 0x10) = (uint64_t)v0;
            v1 = findKey2;
            v2 = v0;
            v3 = (self + 0x68);
        } else {
            v1 = clsName;
            v2 = newName;
            v3 = self;
        }
        v4 = v1;
        v5 = v2;
        v6 = v3;
        v7 = r0;
    } else {
        v4 = clsName;
        v5 = newName;
        v6 = self;
        v7 = 0;
    }
}

// @f4 0x141936290  Havok/common/serialize/typemanager/hkTypeManager.cpp:289
namespace ns_hkTypeManager_findTypesUsingClass {
// src: PC_PDB_2019 0x141936290
// hkTypeManager::findTypesUsingClass
// Havok/Common/Serialize/TypeManager/hkTypeManager.cpp

class hkTypeManager : public hkReferencedObject
{
public:
    struct Type
    {
        int m_subType;          // +0x00
        Type* m_parent;         // +0x08
        void* m_extra;          // +0x10
        Type* findTerminal();
    };

    Type* m_homogenousClass;                                // +0x10
    Type* m_builtInTypes[10];                               // +0x18 .. +0x68
    char m_classMap[24];                                    // +0x68 .. +0x80
    hkPointerMap<unsigned int, Type*> m_typeMultiMap;       // +0x80

    void findTypesUsingClass(Type* clsType,
                             hkArray<Type*, hkContainerHeapAllocator>& types);
};

void hkTypeManager::findTypesUsingClass(Type* clsType,
                                        hkArray<Type*, hkContainerHeapAllocator>& types)
{
    types.clear();

    hkPointerMap<unsigned int, Type*>::Iterator it = m_typeMultiMap.getIterator();
    while (m_typeMultiMap.isValid(it))
    {
        Type* t = m_typeMultiMap.getValue(it);
        if (t->findTerminal() == clsType)
        {
            types.pushBack(t);
        }
        it = m_typeMultiMap.getNext(it);
    }
}
}   // namespace ns_hkTypeManager_findTypesUsingClass

// @f4 0x1419363c0  Havok/common/serialize/typemanager/hkTypeManager.cpp:329
namespace ns_hkTypeManager_removeClass {
// hkTypeManager::removeClass  // src: PC_PDB_2019 0x1419363c0
//
// The Havok serialization type manager keeps one record per registered type: the record is indexed by the type's hash in
// a multimap and the class name is indexed in a string map. Removing a class detaches every type that belongs to it,
// drops the class name from the string map and releases the two working arrays.
// The declarations below are the layouts this unit works with.

// src: Havok Content Tools 2012.1.0
typedef unsigned int hkUint32;
typedef unsigned __int64 hkUint64;

class hkMemoryAllocator
{
public:
	virtual ~hkMemoryAllocator() {}
	virtual void* blockAlloc( int numBytes ) = 0;
	virtual void blockFree( void* p, int numBytes ) = 0;
	virtual void* bufAlloc( int& reqSize, int alignment ) = 0;
	virtual void bufFree( void* p, int numBytes ) = 0;
	virtual void* bufRealloc( void* p, int numBytes, int& newSize ) = 0;
};

struct hkContainerHeapAllocator
{
	// The heap allocator of the serialization containers.  // src: PC_PDB_2019 0x142dbcf68 (vtable)
	class Allocator : public hkMemoryAllocator
	{
	public:
		void* blockAlloc( int numBytes );
		void blockFree( void* p, int numBytes );
		void* bufAlloc( int& reqSize, int alignment );
		void bufFree( void* p, int numBytes );
		void* bufRealloc( void* p, int numBytes, int& newSize );
	};

	static hkMemoryAllocator& getAllocator();
};

// The one allocator the serialization containers share.  // src: PC_PDB_2019 0x14382a4d0
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::getAllocator()
{
	return hkContainerHeapAllocator_s_alloc;
}

// The result code of an operation that can run out of memory.
struct hkResult
{
	enum Result
	{
		RESULT_OK,
		RESULT_FAILURE
	};

	hkResult( Result r = RESULT_OK ) : m_result( r ) {}
	hkResult( const hkResult& r ) : m_result( r.m_result ) {}
	hkResult& operator=( const hkResult& r )
	{
		m_result = r.m_result;
		return *this;
	}

	Result m_result;
};

// A boolean that Havok passes by value.
class hkBool
{
public:
	hkBool() : m_bool( 0 ) {}
	hkBool( bool b ) : m_bool( b ) {}
	hkBool( const hkBool& b ) : m_bool( b.m_bool ) {}

	operator bool() const { return m_bool != 0; }

	unsigned char m_bool;
};

// The element a hash map hands out in place of a key.
class Dummy;

// The larger of two values.
template <typename T>
T hkMax( T a, T b )
{
	return a < b ? b : a;
}

class hkArrayUtil
{
public:
	static hkResult _reserve( hkMemoryAllocator& allocator, void* array, int numElements, int sizeElem );
};

namespace hkString
{
	void strFree( char* str, hkMemoryAllocator& allocator );
}

// The operations of a map whose keys are the addresses of stored strings.
struct hkStringMapOperations
{
	typedef hkUint64 Key;
};

template <typename KEY>
struct hkMultiMapOperations
{
};

// The map keyed by class name: keys are text the map owns, addressed as integers.
template <typename OPS, typename ALLOCATOR>
class hkCachedHashMap
{
public:
	Dummy* findKey( typename OPS::Key key ) const;
	hkUint64 getKey( Dummy* key ) const;
	hkBool isValid( Dummy* key ) const;
	void remove( Dummy* key );

	void* m_data;
	int m_size;
	int m_capacityAndFlags;
};

// A map from a hash to the types that carry it.
template <typename KEY, typename VALUE, typename OPS, typename ALLOCATOR>
class hkMultiMap
{
public:
	hkResult remove( KEY key, VALUE value );

	void* m_data;
	int m_size;
	int m_capacityAndFlags;
};

// A plain block of elements; this unit hands the block back itself instead of running a destructor.
template <typename T, typename ALLOCATOR>
class hkArray
{
public:
	int getSize() const { return m_size; }

	void setSize( int numElements )
	{
		int capacity = m_capacityAndFlags & 0x3fffffff;
		int needed = hkMax( numElements, capacity * 2 );
		if ( capacity < numElements )
		{
			hkArrayUtil::_reserve( ALLOCATOR::getAllocator(), this, needed, sizeof( T ) );
		}
		m_size = numElements;
	}

	T& operator[]( int i ) { return m_data[i]; }

	T* m_data;
	int m_size;
	int m_capacityAndFlags;
};

// The parent class of every reference-counted Havok object.
class hkReferencedObject
{
public:
	virtual ~hkReferencedObject() {}

	unsigned short m_memSizeAndFlags;
	short m_referenceCount;
};

// A string-keyed map that keeps the text of its keys.
template <typename VALUE, typename ALLOCATOR>
class hkStorageStringMap : public hkCachedHashMap<hkStringMapOperations, ALLOCATOR>
{
public:
	void* m_keyStorage;
};


class hkTypeManager : public hkReferencedObject
{
public:
	// A registered type: what the tag describes, the class it belongs to, and the name or object the tag refers to.
	struct Type
	{
		hkUint32 m_subType;
		Type* m_parent;
		union
		{
			void* m_pointer;
			hkUint64 m_data;
		} m_extra;

		hkUint32 calcHash() const;
	};

	void removeClass( Type* clsType );
	void findTypesUsingClass( Type* clsType, hkArray<Type*, hkContainerHeapAllocator>& types );

	Type* m_homogenousClass;
	Type* m_builtInTypes[10];
	hkStorageStringMap<Type*, hkContainerHeapAllocator> m_classMap;
	hkMultiMap<hkUint64, hkUint64, hkMultiMapOperations<hkUint64>, hkContainerHeapAllocator> m_typeMultiMap;
	hkFreeList m_typeFreeList;
};

// hkTypeManager::Type::getTypeName  // src: PC_PDB_2019 0x141935b80
const char* hkTypeManager_Type_getTypeName( hkTypeManager::Type* clsType );

void hkTypeManager::removeClass( Type* clsType )
{
	const char* typeName = hkTypeManager_Type_getTypeName( clsType );

	// The two working arrays of one removal: the types that belong to the class, and the hash of each of them.
	struct WorkingArrays
	{
		hkArray<Type*, hkContainerHeapAllocator> types;
		hkArray<hkUint32, hkContainerHeapAllocator> hashes;
	};

	WorkingArrays arrays;
	hkArray<Type*, hkContainerHeapAllocator>& types = arrays.types;
	hkArray<hkUint32, hkContainerHeapAllocator>& hashes = arrays.hashes;

	types.m_data = 0;
	types.m_size = 0;
	types.m_capacityAndFlags = 0x80000000;
	findTypesUsingClass( clsType, types );

	hashes.m_data = 0;
	hashes.m_size = 0;
	hashes.m_capacityAndFlags = 0x80000000;
	hashes.setSize( types.getSize() );

	for ( int i = 0; i < types.getSize(); ++i )
	{
		hashes.m_data[i] = types.m_data[i]->calcHash();
	}

	for ( int i = 0; i < types.getSize(); ++i )
	{
		Type* type = types[i];
		m_typeMultiMap.remove( hashes[i], (hkUint64)type );
		type->m_subType = 0;
		type->m_parent = 0;
	}

	Dummy* key = m_classMap.findKey( (hkUint64)typeName );
	{
		hkBool validResult = m_classMap.isValid( key );
		if ( validResult.m_bool )
		{
			hkString::strFree( (char*)m_classMap.getKey( key ), hkContainerHeapAllocator::getAllocator() );
			m_classMap.remove( key );
		}
	}

	hashes.m_size = 0;
	if ( hashes.m_capacityAndFlags >= 0 )
	{
		hkContainerHeapAllocator::getAllocator().bufFree( hashes.m_data, ( hashes.m_capacityAndFlags & 0x3fffffff ) * sizeof( hkUint32 ) );
	}
	hashes.m_data = 0;
	hashes.m_capacityAndFlags = 0x80000000;

	types.m_size = 0;
	if ( types.m_capacityAndFlags >= 0 )
	{
		hkContainerHeapAllocator::getAllocator().bufFree( types.m_data, ( types.m_capacityAndFlags & 0x3fffffff ) * sizeof( Type* ) );
	}
	types.m_data = 0;
	types.m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkTypeManager_removeClass

// @f4 0x1419365d0  Havok/common/serialize/typemanager/hkTypeManager.cpp:465
namespace ns_hkTypeManager_getClass {
struct hkTypeManager;

struct hkTypeManager
{
    uint8_t pad0[0x68];
    unsigned char m68; // +0x68
    void getClass(void* apArg2);
};

void hkCachedHashMap_getWithDefault_hkContainerHeapAllocator(void*, void*, int);

void hkTypeManager::getClass(void* clsName)
{
    hkCachedHashMap_getWithDefault_hkContainerHeapAllocator(&m68, clsName, 0);
}
}   // namespace ns_hkTypeManager_getClass

// @f4 0x1419367f0  Havok/common/serialize/typemanager/hkTypeManager.cpp:377
namespace ns_hkTypeManager_garbageCollect {
extern unsigned char hkContainerHeapAllocator_s_alloc[];


struct Element
{
    Element* m_next;
};

class hkFreeList
{
public:
    Element* m_freeBlocks;
    uint8_t pad08[0x60];
    uint64_t m_numObjects;
};

extern "C" void hkFreeList_walkMemory(hkFreeList* list, void (__fastcall* callback)(void*, uint64_t, bool, int, void*), bool reverse, void* userData);
extern "C" int hkFreeList_findGarbage(hkFreeList* list);
extern "C" int hkFreeList_freeAllFreeBlocks(hkFreeList* list);
extern "C" void freeListCallback(void* block, uint64_t size, bool isFree, int flags, void* array);


class hkTypeManager : public hkReferencedObject
{
public:
    void* m_homogenousClass;
    void* m_builtInTypes[10];
    uint8_t pad68[0x40];
    hkFreeList m_typeFreeList;

    void garbageCollect();
};

struct hkGarbageArray
{
    Element** m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x1419367f0
void hkTypeManager::garbageCollect()
{
    hkGarbageArray array;
    array.m_data = nullptr;
    array.m_size = 0;
    array.m_capacityAndFlags = (int)0x80000000;

    hkFreeList* list = (hkFreeList*)((uint8_t*)this + 0x90);
    hkFreeList_walkMemory(list, freeListCallback, false, &array);

    int index = 0;
    if (array.m_size > 0)
    {
        do
        {
            Element* block = array.m_data[index];
            ++index;
            ++list->m_numObjects;
            block->m_next = list->m_freeBlocks;
            list->m_freeBlocks = block;
        } while (index < array.m_size);
    }

    hkFreeList_findGarbage(list);
    hkFreeList_freeAllFreeBlocks(list);

    int capacityAndFlags = array.m_capacityAndFlags;
    array.m_size = 0;
    if (capacityAndFlags >= 0)
    {
        reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(array.m_data, (capacityAndFlags & 0x3fffffff) * 8);
    }
}
}   // namespace ns_hkTypeManager_garbageCollect

// @f4 0x1419368c0  Havok/common/serialize/typemanager/hkTypeManager.cpp:390
namespace ns_hkTypeManager_makePointer {
class hkTypeManager;
struct StackObj20
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
    void* m10; // +0x10
};

void hkTypeManager_addType(void*, void*);

void hkTypeManager_makePointer(hkTypeManager* apArg1, void* parent)
{
    StackObj20 type;
    type.m8 = parent;
    type.m0 = 7;
    type.m10 = 0;
    hkTypeManager_addType(apArg1, &type);
}
}   // namespace ns_hkTypeManager_makePointer

// @f4 0x1419368f0  Havok/common/serialize/typemanager/hkTypeManager.cpp:402
namespace ns_hkTypeManager_makeArray {
// Havok type-system types. The shared headers do not declare them.
// src: PC_PDB_2019 0x1419368f0


class hkTypeManager : public hkReferencedObject
{
public:
    struct Type
    {
        int m_subType;             // 0x00
        Type* m_parent;            // 0x08
        unsigned long long m_extra; // 0x10
    };

    Type* makeArray(Type* parent);
    Type* _addType(const Type& type);
};

hkTypeManager::Type* hkTypeManager::makeArray(Type* parent)
{
    Type type;
    type.m_parent = parent;
    type.m_subType = 8;
    return _addType(type);
}
}   // namespace ns_hkTypeManager_makeArray

// @f4 0x141936920  Havok/common/serialize/typemanager/hkTypeManager.cpp:413
namespace ns_hkTypeManager_makeTuple {
class hkTypeManager;
struct StackObj20
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
    int m10; // +0x10
};

void hkTypeManager_addType(void*, void*, int);

void hkTypeManager_makeTuple(hkTypeManager* apArg1, void* parent, int tupleSize)
{
    StackObj20 type;
    type.m8 = parent;
    type.m0 = 9;
    type.m10 = tupleSize;
    hkTypeManager_addType(apArg1, &type, tupleSize);
}
}   // namespace ns_hkTypeManager_makeTuple

// @f4 0x141936970  Havok/common/serialize/typemanager/hkTypeManager.cpp:551
namespace ns_hkTypeManager_getClassPointer {
// src: PDB 1.10.155 (names and layouts of this function and its classes)
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class hkTypeManager
{
public:
    struct Type;

    Type* addClass(const char* name);
    Type* makePointer(Type* type);
    Type* getClassPointer(const char* name);
};

hkTypeManager::Type* hkTypeManager::getClassPointer(const char* name)
{
    return makePointer(addClass(name));
}
}   // namespace ns_hkTypeManager_getClassPointer

// @f4 0x1419369a0  Havok/common/serialize/typemanager/hkTypeManager.cpp:493
namespace ns_hkTypeManager_replaceParent {
class hkTypeManager
{
public:
    enum SubType
    {
        SUB_PTR = 7,
        SUB_ARRAY = 8,
        SUB_TUPLE = 9
    };
    struct Type
    {
        SubType m_subType;
        Type* m_parent;
    };

    Type* makePointer(Type* parent);
    Type* makeArray(Type* parent);
    Type* makeTuple(Type* parent, int size);
    Type* replaceParent(Type* typeIn, Type* parent);
};

int hkTypeManager_Type_getTupleSize(hkTypeManager::Type* type);

// src: PC_PDB_2019 0x1419369a0
hkTypeManager::Type* hkTypeManager::replaceParent(Type* typeIn, Type* parent)
{
    if (typeIn->m_parent == parent)
        return typeIn;
    switch (typeIn->m_subType)
    {
    case SUB_PTR:
        return makePointer(parent);
    case SUB_ARRAY:
        return makeArray(parent);
    case SUB_TUPLE:
        return makeTuple(parent, hkTypeManager_Type_getTupleSize(typeIn));
    }
    return 0;
}
}   // namespace ns_hkTypeManager_replaceParent

// @f4 0x141936b50  Havok/common/serialize/typemanager/hkTypeManager.cpp:642
class hkTypeManager : public hkReferencedObject {
public:
    struct Type;
    enum SubType { Invalid, Void, Byte, Real, Integer, String };
    Type *m_homogenousClass;
    Type *m_builtInTypes[10];
    Type *makePointer(Type *);
    Type *makeArray(Type *);
    Type *makeTuple(Type *, int);
    Type *addClass(const char *);
    Type *parseTypeExpression(const char *typeExpression);
};

// src: PC_PDB_2019 0x141936b50
hkTypeManager::Type *hkTypeManager::parseTypeExpression(const char *typeExpression)
{
    switch (*typeExpression) {
    case '!': return m_builtInTypes[Invalid];
    case 'v': return m_builtInTypes[Void];
    case 'b': return m_builtInTypes[Byte];
    case 'r': return m_builtInTypes[Real];
    case 'i': return m_builtInTypes[Integer];
    case 's': return m_builtInTypes[String];
    case '*': return makePointer(parseTypeExpression(typeExpression + 1));
    case '[': return makeArray(parseTypeExpression(typeExpression + 2));
    case '{': {
        const char *start = typeExpression + 1;
        const char *end = start;
        while (*end >= '0' && *end <= '9')
            ++end;
        int length = static_cast<int>(end - start);
        char buffer[10];
        if (length <= 0 || length >= static_cast<int>(sizeof(buffer)) || *end != '}')
            return 0;
        hkString::strNcpy(buffer, start, length);
        buffer[length] = 0;
        int count = hkString::atoi(buffer, 0);
        return makeTuple(parseTypeExpression(end + 1), count);
    }
    case 'C': {
        const char *start = typeExpression + 1;
        const char *end = start;
        while ((*end >= 'a' && *end <= 'z') || (*end >= 'A' && *end <= 'Z') ||
               (*end >= '0' && *end <= '9') || *end == ':' || *end == '_')
            ++end;
        int length = static_cast<int>(end - start);
        char buffer[128];
        if (length <= 0 || length >= static_cast<int>(sizeof(buffer)) || *end != ';')
            return 0;
        hkString::strNcpy(buffer, start, length);
        buffer[length] = 0;
        return addClass(buffer);
    }
    default:
        return 0;
    }
}

// @f4 0x141936e10  Havok/common/serialize/typemanager/hkTypeManager.cpp:619
namespace ns_hkTypeManager_appendTypeExpression {
struct LocalNode;

struct Type
{
    int32_t type;
    Type* next;
};

struct Builder;

extern const char str_empty_6;
extern const char str_v;
extern const char str_b;
extern const char str_r;
extern const char str_i_2;
extern const char str_s_6;
extern const char str_C;
extern const char str_empty_32;
extern const char str_empty_4;
extern const char str_empty_21;
extern const char str_empty_44;
extern const char str_empty_45;

Builder* hkOstream_operator_shl_char_2(Builder* builder, const char* text);
Builder* hkOstream_operator_shl_int(Builder* builder, uint32_t value);
const char* hkTypeManager_Type_getTypeName(Type* node);
int hkTypeManager_Type_getTupleSize(LocalNode*);

void hkTypeManager_appendTypeExpression(Type* node, Builder* stream)
{
    if (!node)
        return;

    do
    {
        switch (node->type)
        {
        case 0:
            hkOstream_operator_shl_char_2(stream, &str_empty_6);
            break;
        case 1:
            hkOstream_operator_shl_char_2(stream, &str_v);
            break;
        case 2:
            hkOstream_operator_shl_char_2(stream, &str_b);
            break;
        case 3:
            hkOstream_operator_shl_char_2(stream, &str_r);
            break;
        case 4:
            hkOstream_operator_shl_char_2(stream, &str_i_2);
            break;
        case 5:
            hkOstream_operator_shl_char_2(stream, &str_s_6);
            break;
        case 6:
        {
            const char* name = hkTypeManager_Type_getTypeName(node);
            Builder* result = hkOstream_operator_shl_char_2(stream, &str_C);
            result = hkOstream_operator_shl_char_2(result, name);
            hkOstream_operator_shl_char_2(result, &str_empty_32);
            break;
        }
        case 7:
            hkOstream_operator_shl_char_2(stream, &str_empty_4);
            break;
        case 8:
            hkOstream_operator_shl_char_2(stream, &str_empty_21);
            break;
        case 9:
        {
            uint32_t value = hkTypeManager_Type_getTupleSize((LocalNode*)node);
            Builder* result = hkOstream_operator_shl_char_2(stream, &str_empty_44);
            result = hkOstream_operator_shl_int(result, value);
            hkOstream_operator_shl_char_2(result, &str_empty_45);
            break;
        }
        }
        node = node->next;
    } while (node);
}
}   // namespace ns_hkTypeManager_appendTypeExpression

// @f4 0x141936f80  Havok/common/serialize/typemanager/hkTypeManager.cpp:725
namespace ns_hkTypeManager_getType {
// src: PC_PDB_2019 0x141936f80
namespace hkLegacyType {
    enum Type {
        TYPE_VOID = 0,
        TYPE_BOOL = 1,
        TYPE_INT = 2,
        TYPE_REAL = 3,
        TYPE_CSTRING = 4,
        TYPE_VECTOR4 = 5,
        TYPE_QUATERNION = 6,
        TYPE_MATRIX3 = 7,
        TYPE_TRANSFORM = 8,
        TYPE_OBJECT_PTR = 9,
        TYPE_OBJECT = 10,
        FLAG_ARRAY = 0x10,
        FLAG_TUPLE = 0x20
    };
}

class hkTypeManager {
public:
    struct Type {
        int m_dummy;
    };

    Type* addClass(const char* className);
    Type* makePointer(Type* type);
    Type* makeArray(Type* type);
    Type* makeTuple(Type* type, int size);
    Type* getType(hkLegacyType::Type legacyType, const char* className, int tupleSize);

    void* m_vtbl;
    void* m_memSizeAndFlags;
    Type* m_structBase;
    void* m_reserved;
    Type* m_voidType;
    Type* m_boolType;
    Type* m_realType;
    Type* m_intType;
    Type* m_cstringType;
};

hkTypeManager::Type* hkTypeManager::getType(hkLegacyType::Type legacyType, const char* className, int tupleSize) {
    Type* type = 0;
    switch (legacyType & 0xf) {
        case 0:
            type = m_voidType;
            break;
        case 1:
            type = m_boolType;
            break;
        case 2:
            type = m_intType;
            break;
        case 3:
            type = m_realType;
            break;
        case 10:
            type = m_cstringType;
            break;
        case 4:
            type = makeTuple(m_realType, 4);
            break;
        case 5:
            type = makeTuple(m_realType, 8);
            break;
        case 6:
            type = makeTuple(m_realType, 12);
            break;
        case 7:
            type = makeTuple(m_realType, 16);
            break;
        case 8:
            if (className) {
                type = makePointer(addClass(className));
            } else {
                type = makePointer(m_structBase);
            }
            break;
        case 9:
            type = className ? addClass(className) : m_structBase;
            break;
        default:
            return 0;
    }

    if (type) {
        if (legacyType & 0x10) {
            return makeArray(type);
        }
        if (legacyType & 0x20) {
            return makeTuple(type, tupleSize);
        }
        return type;
    }
    return 0;
}
}   // namespace ns_hkTypeManager_getType

// @f4 0x141937110  Havok/common/serialize/typemanager/hkTypeManager.cpp:804
namespace ns_hkTypeManager_getTerminalLegacyType {
// src: PC_PDB_2019 0x141937110

extern "C" const char* hkTypeManager_Type_getTypeName(void* type);
extern "C" int hkTypeManager_Type_getTupleSize(void* type);

struct Type {
    int m_subType;
    unsigned char pad04[4];
    Type* m_parent;
    unsigned char extra[8];
};

int hkTypeManager_getTerminalLegacyType(Type* type, const char** classNameOut)
{
    *classNameOut = 0;
    switch (type->m_subType) {
    case 1:
    case 8:
        return hkLegacyType::TYPE_VOID;
    case 2:
        return hkLegacyType::TYPE_BYTE;
    case 4:
        return hkLegacyType::TYPE_INT;
    case 3:
        return hkLegacyType::TYPE_REAL;
    case 5:
        return hkLegacyType::TYPE_CSTRING;
    case 6:
        *classNameOut = hkTypeManager_Type_getTypeName(type);
        return hkLegacyType::TYPE_STRUCT;
    case 7:
        if (type->m_parent->m_subType != 6) {
            break;
        }
        *classNameOut = hkTypeManager_Type_getTypeName(type->m_parent);
        return hkLegacyType::TYPE_OBJECT;
    case 9:
        if (type->m_parent->m_subType != 3) {
            break;
        }
        switch (hkTypeManager_Type_getTupleSize(type)) {
        case 4: return hkLegacyType::TYPE_VEC_4;
        case 8: return hkLegacyType::TYPE_VEC_8;
        case 12: return hkLegacyType::TYPE_VEC_12;
        case 16: return hkLegacyType::TYPE_VEC_16;
        }
        break;
    }
    return hkLegacyType::TYPE_VOID;
}
}   // namespace ns_hkTypeManager_getTerminalLegacyType

// @f4 0x141937230  Havok/common/serialize/typemanager/hkTypeManager.cpp:853
namespace ns_hkTypeManager_getLegacyType {
struct Type
{
    uint32_t kind;
    uint32_t unk04;
    void* child;
    uint32_t subKind;
};

int hkTypeManager_getTerminalLegacyType(void* node, void** out);
int hkTypeManager_Type_getTupleSize(Type* node);

int hkTypeManager_getLegacyType(Type* type, void** className, uint32_t* numTupleOut)
{
    *className = 0;
    *numTupleOut = 0;

    switch (type->kind)
    {
    case 9:
    {
        Type* child = (Type*)type->child;
        if (child->kind == 3)
        {
            uint32_t mask = type->subKind - 4;
            if ((mask & 0xfffffff3) == 0)
                return hkTypeManager_getTerminalLegacyType(type, className);
        }
        break;
    }
    case 8:
    {
        int inner = hkTypeManager_getTerminalLegacyType(type->child, className);
        return inner | 0x10;
    }
    default:
        return hkTypeManager_getTerminalLegacyType(type, className);
    }

    int result = hkTypeManager_Type_getTupleSize(type);
    *numTupleOut = result;
    int inner = hkTypeManager_getTerminalLegacyType(type->child, className);
    return inner | 0x20;
}
}   // namespace ns_hkTypeManager_getLegacyType

// @f4 0x141937430  Havok/common/serialize/typemanager/hkTypeManager.cpp:246
namespace ns_hkTypeManager_dtor {
struct hkTypeManager;

struct hkTypeManager
{
    void* m0; // +0x0
    uint8_t pad8[0x60];
    unsigned char m68; // +0x68
    uint8_t pad69[0x17];
    unsigned char m80; // +0x80
    uint8_t pad81[0xf];
    unsigned char m90; // +0x90
};

extern unsigned char hkBaseObject_vftable[];
extern unsigned char hkTypeManager_vftable[];
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_dtor(void*);
void hkStorageStringMap_hkTypeManager_Type_hkContainerHeapAllocator_clear(void*);
void hkFreeList_freeAllMemory(void*);
void hkMultiMap_dtor_hkMultiMapOperations(void*);

void* hkTypeManager_dtor(hkTypeManager* apArg1)
{
    apArg1->m0 = hkTypeManager_vftable;
    hkFreeList_freeAllMemory(&apArg1->m90);
    hkMultiMap_dtor_hkMultiMapOperations(&apArg1->m80);
    hkStorageStringMap_hkTypeManager_Type_hkContainerHeapAllocator_clear(&apArg1->m68);
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_dtor(&apArg1->m68);
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkTypeManager_dtor

// @f4 0x141937490  Havok/common/serialize/typemanager/hkTypeManager.cpp:250
namespace ns_hkTypeManager_addBuiltIn {
struct Key
{
    int index;
    uint64_t unk08;
    uint64_t unk10;
};

struct hkTypeManager
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_homogenousClass;
    void* items[1];
};

void* hkTypeManager_addType(void* self, Key* key);

void* hkTypeManager_addBuiltIn(hkTypeManager* self, int subType)
{
    Key type;
    type.index = subType;
    type.unk08 = 0;
    type.unk10 = 0;

    void* result = hkTypeManager_addType(self, &type);
    self->items[subType] = result;
    return result;
}
}   // namespace ns_hkTypeManager_addBuiltIn

// @f4 0x1419376b0  Havok/common/serialize/typemanager/hkTypeManager.cpp:364
namespace ns_freeListCallback {
struct EntryArray;

struct PtrArray {
    void** data;
    uint32_t size;
    uint32_t capacityBits;
};

extern char hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*,EntryArray*,uint32_t);

void freeListCallback(int* start, void* unused, uint8_t allocated, void* pool, PtrArray* param)
{
    if (!allocated)
        return;

    if (*start != 0)
        return;

    if (param->size == (param->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, (EntryArray*)param, 8);

    param->data[(int64_t)(int32_t)param->size] = start;
    param->size++;
}
}   // namespace ns_freeListCallback

// @f4 0x141937820  Havok/common/base/container/pointermultimap/hkpointermultimap.h:78
void hkMultiMap_ctor_uint64_hkMultiMapOperations(void*);

void* hkPointerMultiMap_unsigned_int_hkTypeManager_Type_ctor(void* apArg1)
{
    hkMultiMap_ctor_uint64_hkMultiMapOperations(apArg1);
    return apArg1;
}

// @f4 0x141937840
namespace ns_hkStorageStringMap_hkTypeManager_Type_hkContainerHeapAllocator_ctor {
// src: PC_PDB_2019 0x141937840

struct hkContainerHeapAllocator
{
};

class hkTypeManager
{
public:
    struct Type
    {
    };
};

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

template class hkStringMap<hkTypeManager::Type *, hkContainerHeapAllocator>;
}   // namespace ns_hkStorageStringMap_hkTypeManager_Type_hkContainerHeapAllocator_ctor

// @f4 0x141937860  Havok/common/base/container/stringmap/hkstringmap.h:48
namespace ns_hkStringMap_hkTypeManager_Type_hkContainerHeapAllocator_ctor {
struct hkContainerHeapAllocator;

template <typename Operations, typename Allocator>
class hkCachedHashMap {
public:
    hkCachedHashMap(Operations ops = Operations());
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

class hkTypeManager {
public:
    class Type;
};

template <typename V, typename Allocator>
class hkStringMap {
public:
    hkStringMap();
    hkCachedHashMap<hkStringMapOperations, Allocator> m_map;
};

// src: PC_PDB_2019 0x141937860
template <>
hkStringMap<hkTypeManager::Type*, hkContainerHeapAllocator>::hkStringMap() {
}
}   // namespace ns_hkStringMap_hkTypeManager_Type_hkContainerHeapAllocator_ctor

// @f4 0x141937880  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkTypeManager_Type_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141937880)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};


template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkTypeManager_Type_hkContainerHeapAllocator_dtor

// @f4 0x1419378f0  Havok/common/base/container/array/hkarray.h:389
namespace ns_hkInplaceArray_hkTypeManager_Type_16_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x1419378f0)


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
}   // namespace ns_hkInplaceArray_hkTypeManager_Type_16_hkContainerHeapAllocator_dtor

// @f4 0x141937960  Havok/common/base/container/stringmap/hkstoragestringmap.h:25
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_dtor(void*);
void hkStorageStringMap_hkTypeManager_Type_hkContainerHeapAllocator_clear(void*);

void hkStorageStringMap_hkTypeManager_Type_hkContainerHeapAllocator_dtor(void* apArg1)
{
    hkStorageStringMap_hkTypeManager_Type_hkContainerHeapAllocator_clear(apArg1);
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_dtor(apArg1);
}

// @f4 0x1419379a0  Havok/common/serialize/typemanager/hkTypeManager.h:103
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkTypeManager_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141937a00
namespace ns_hkTypeManager_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkTypeManager_dtor(void* self);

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
    hkTypeManager_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x100 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkTypeManager_scalar_deleting_dtor

// @f4 0x141937a80  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkTypeManager_Type_clearAndDeallocate {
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

void hkArrayBase_hkTypeManager_Type_clearAndDeallocate(ValueBuffer* buffer, hkMemoryAllocator* alloc)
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
}   // namespace ns_hkArrayBase_hkTypeManager_Type_clearAndDeallocate

// @f4 0x141937ae0  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkTypeManager_Type_pushBack {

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

namespace hkTypeManager { struct Type; }

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x141937ae0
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

template void hkArrayBase<hkTypeManager::Type*>::_pushBack(hkMemoryAllocator& alloc, hkTypeManager::Type* const& t);
}   // namespace ns_hkArrayBase_hkTypeManager_Type_pushBack

// @f4 0x141937b90  Havok/common/base/container/stringmap/hkstoragestringmap.h:85
namespace ns_hkStorageStringMap_hkTypeManager_Type_hkContainerHeapAllocator_clear {
class hkMemoryAllocator;

// Heap allocator instance used by hkContainerHeapAllocator.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

namespace hkString {
void strFree(char* s, hkMemoryAllocator& alloc);
}


class Dummy;


template <class Operations, class Allocator> class hkCachedHashMap {
public:
    Dummy* getIterator() const;
    hkBool isValid(Dummy* it) const;
    unsigned __int64 getKey(Dummy* it) const;
    Dummy* getNext(Dummy* it) const;
    void clear();

    void* m_elem;      // +0x00
    int m_numElems;    // +0x08
    int m_hashMod;     // +0x0C
};

template <class V, class Allocator> class hkStringMap {
public:
    Dummy* getIterator() const { return m_map.getIterator(); }
    Dummy* getNext(Dummy* it) const { return m_map.getNext(it); }
    hkBool isValid(Dummy* it) const { return m_map.isValid(it); }
    void clear() { m_map.clear(); }

    hkCachedHashMap<hkStringMapOperations, Allocator> m_map; // +0x00
};

template <class V, class Allocator> class hkStorageStringMap : public hkStringMap<V, Allocator> {
public:
    void clear();
};

struct hkTypeManager {
    struct Type;
};

// Frees every stored key string, then empties the underlying map.
template <>
void hkStorageStringMap<hkTypeManager::Type*, hkContainerHeapAllocator>::clear()
// src: PC_PDB_2019 0x141937b90
{
    typedef hkStringMap<hkTypeManager::Type*, hkContainerHeapAllocator> StringMap;
    for (Dummy* it = StringMap::getIterator(); StringMap::isValid(it); it = StringMap::getNext(it)) {
        hkString::strFree(reinterpret_cast<char*>(m_map.getKey(it)), hkContainerHeapAllocator_s_alloc);
    }
    StringMap::clear();
}
}   // namespace ns_hkStorageStringMap_hkTypeManager_Type_hkContainerHeapAllocator_clear

// @f4 0x141937c30  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hkTypeManager_Type_hkContainerHeapAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x140060630 (twin 0x141937c30)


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
}   // namespace ns_hkArray_hkTypeManager_Type_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x141937cd0  Havok/common/base/memory/allocator/freelist/hkFreeList.inl:124
void hkFreeList_findGarbage(void*);
void hkFreeList_freeAllFreeBlocks(void*);

void hkFreeList_garbageCollect(void* apArg1)
{
    hkFreeList_findGarbage(apArg1);
    hkFreeList_freeAllFreeBlocks(apArg1);
}

// @f4 0x141937f30  Havok/common/base/container/stringmap/hkstoragestringmap.h:33
namespace ns_hkStorageStringMap_hkTypeManager_Type_hkContainerHeapAllocator_insert {
extern char hkContainerHeapAllocator_s_alloc;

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
const char* hkStorageStringMap_hkTypeManager_Type_hkContainerHeapAllocator_insert(StorageStringMap* self, const char* key, Type* val)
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
}   // namespace ns_hkStorageStringMap_hkTypeManager_Type_hkContainerHeapAllocator_insert

// @f4 0x141938010  Havok/common/base/container/stringmap/hkstringmap.h:161
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_isValid(void*, void*);

void* hkStringMap_hkTypeManager_Type_hkContainerHeapAllocator_isValid(void* apArg1, void* apArg2)
{
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_isValid(apArg1, apArg2);
    return apArg2;
}

// @f4 0x141938040  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hkTypeManager_Type_hkContainerHeapAllocator_pushBack {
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
}   // namespace ns_hkArray_hkTypeManager_Type_hkContainerHeapAllocator_pushBack

// @f4 0x1419380a0  Havok/common/base/container/pointermultimap/hkpointermultimap.h:168
namespace ns_hkPointerMultiMap_unsigned_int_hkTypeManager_Type_remove {

struct hkTypeManager {
    struct Type;
};


template <typename K, typename V, typename Ops = hkMultiMapOperations<K>, typename Alloc = hkContainerHeapAllocator>
class hkMultiMap {
public:
    hkResult remove(K key, V val);
};

template <typename K, typename V>
class hkPointerMultiMap {
public:
    hkResult remove(K key, V val);

    hkMultiMap<uint64_t, uint64_t> m_map;
};

// src: PC_PDB_2019 0x1419380a0
template <typename K, typename V>
hkResult hkPointerMultiMap<K, V>::remove(K key, V val) {
    return m_map.remove(static_cast<uint64_t>(key), reinterpret_cast<uint64_t>(val));
}

template hkResult hkPointerMultiMap<unsigned int, hkTypeManager::Type*>::remove(unsigned int key, hkTypeManager::Type* val);
}   // namespace ns_hkPointerMultiMap_unsigned_int_hkTypeManager_Type_remove

// @f4 0x1419380c0  Havok/common/base/container/stringmap/hkstoragestringmap.h:73
namespace ns_hkStorageStringMap_hkTypeManager_Type_hkContainerHeapAllocator_remove_char {
class Dummy;
class hkMemoryAllocator;

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;     // hkContainerHeapAllocator::s_alloc

struct hkContainerHeapAllocator
{
    hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};


namespace hkString
{
    void strFree(char* s, hkMemoryAllocator& a);
}

struct hkResult
{
    enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };
    hkResult(hkResultEnum e) : m_enum(e) {}
    hkResultEnum m_enum;
};
namespace hkTypeManager { struct Type; }

template <typename Ops, typename Alloc>
class hkCachedHashMap
{
public:
    void clear();
    Dummy* getIterator() const;
    Dummy* getNext(Dummy* it) const;
    uint64_t getKey(Dummy* it) const;
    Dummy* findKey(uint64_t key) const;
    void remove(Dummy* it);
    hkBool isValid(Dummy* it) const;
    char data[24];
};

template <typename V, typename Alloc>
class hkStringMap
{
public:
    typedef Dummy* Iterator;
    Iterator getIterator() const { return m_map.getIterator(); }
    const char* getKey(Iterator i) const { return (const char*)m_map.getKey(i); }
    Iterator getNext(Iterator i) const { return m_map.getNext(i); }
    hkBool isValid(Iterator i) const { return m_map.isValid(i); }
    void clear() { m_map.clear(); }
    Iterator findKey(const char* key) const { return m_map.findKey((uint64_t)key); }
    void remove(Iterator i) { m_map.remove(i); }

    hkCachedHashMap<hkStringMapOperations, Alloc> m_map;
};

template <typename V, typename Alloc>
class hkStorageStringMap : public hkStringMap<V, Alloc>
{
public:
    hkResult remove(const char* key);
};

// src: PC_PDB_2019 0x1419380c0
template <typename V, typename Alloc>
hkResult hkStorageStringMap<V, Alloc>::remove(const char* key)
{
    typename hkStringMap<V, Alloc>::Iterator i = this->findKey(key);
    if (this->isValid(i))
    {
        hkString::strFree(const_cast<char*>(this->getKey(i)), hkContainerHeapAllocator().get());
        hkStringMap<V, Alloc>::remove(i);
        return hkResult::HK_SUCCESS;
    }
    return hkResult::HK_FAILURE;
}

template hkResult hkStorageStringMap<hkTypeManager::Type*, hkContainerHeapAllocator>::remove(const char*);
}   // namespace ns_hkStorageStringMap_hkTypeManager_Type_hkContainerHeapAllocator_remove_char

// @f4 0x141938150  Havok/common/base/container/stringmap/hkstoragestringmap.h:65
namespace ns_hkStorageStringMap_hkTypeManager_Type_hkContainerHeapAllocator_remove_Dummy {
extern char hkContainerHeapAllocator_s_alloc;

void* hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_getKey();
void hkString_strFree_hkMemoryAllocator(void* self, const char* name);
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_remove_Dummy(void* self, void* arg);

struct Object
{
    void* unk00;
};

void hkStorageStringMap_hkTypeManager_Type_hkContainerHeapAllocator_remove(Object* self, void* it)
{
    void* result = hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_getKey();
    hkString_strFree_hkMemoryAllocator(result, &hkContainerHeapAllocator_s_alloc);
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_remove_Dummy(self, it);
}
}   // namespace ns_hkStorageStringMap_hkTypeManager_Type_hkContainerHeapAllocator_remove_Dummy
