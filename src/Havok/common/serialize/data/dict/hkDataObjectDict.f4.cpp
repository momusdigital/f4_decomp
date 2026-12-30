// Functions of Havok/common/serialize/data/dict/hkDataObjectDict in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hkMultiMap.h"
#include "shared/hkDataObject_Handle.h"
#include "shared/hkStringMapOperations.h"
#include "havok_base.h"
#include "shared/InternedString.h"
#include "shared/hkCachedHashMap.h"
#include "types/hkDataArrayImpl.h"
#include "types/hkDataWorld.h"
#include "types/hkDataWorldDict.h"
#include "types/hkDataObjectDict.h"
#include "types/hkFreeList.h"
#include "types/hkDataClassImpl.h"
#include "types/hkStridedBasicArray.h"
#include "types/hkDataObjectImpl.h"
#include "types/hkDataRefCounted.h"
#include "types/hkDataObject_Value.h"

// @f4 0x1417ca5d0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:3222
namespace ns_hkDataWorldDict_ctor_hkDataObjectDict {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

extern uint32_t hkMemoryRouter_s_memoryRouter;


struct hkMemoryRouter {
    uint8_t pad[0x58];
    hkMemoryAllocator* m_heap;

    static hkMemoryRouter& getInstance() {
        return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    }

    hkMemoryAllocator* heap() {
        return m_heap;
    }
};




class hkTypeManager {
public:
    hkTypeManager();
    uint8_t m_pad[0x100];
};

class hkDataWorldDict : public hkDataWorld {
public:
    class ObjectTracker {
    public:
        ObjectTracker(hkMemoryAllocator* allocator);
        uint8_t m_pad[0xb8];

        static void* operator new(size_t size) {
            return hkMemoryRouter::getInstance().heap()->blockAlloc(static_cast<int>(size));
        }
        static void operator delete(void*) {}
    };

    hkDataWorldDict();

    ObjectTracker* m_tracker;
    hkMemoryAllocator* m_allocator;
    hkTypeManager m_typeManager;
};

// src: PC_PDB_2019 0x1417ca5d0
hkDataWorldDict::hkDataWorldDict() {
    m_allocator = hkMemoryRouter::getInstance().heap();
    m_tracker = new ObjectTracker(m_allocator);
}
}   // namespace ns_hkDataWorldDict_ctor_hkDataObjectDict

// @f4 0x1417ca790  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:3252
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkDataWorldDict_newClass {
// src: Havok 2013.2 Common/Serialize/Data/Dict/hkDataObjectDict.cpp:3240-3266 + PC_PDB_2019 0x1417ca790
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

extern "C" char* hkString_strDup(const char* src);   // hkString::strDup (unbound in kit symbol map)

template<class T0, class T1> class hkStringMap;
template<class T0, class T1> class hkCachedHashMap;
template<class T0, class T1, class T2> class hkSerializeMultiMap;
template<class T0, class T1> class hkStorageStringMap;
class hkDataClass;
class hkDataClassDict;
class hkDataClassImpl;
class hkDataWorldDict;
class hkTypeManager;

namespace
{
    // src: Havok 2013.2 Common/Serialize/Data/Dict/hkDataObjectDict.cpp:42-59
    struct InternedString
    {
        InternedString() : m_cachedString(0) {}
        explicit InternedString(const char* s) : m_cachedString(s) {}
        const char* m_cachedString;
    };
}


// src: Havok 2013.2 Common/Base/Container/StringMap/hkCachedHashMap.h:12-66
template<class Operations, class Allocator> class hkCachedHashMap
{
public:
    struct Elem;
    hkUlong getWithDefault(hkUlong key, hkUlong def) const;
    void insert(hkUlong key, hkUlong val);
    Elem* m_elem;   // 0x0
    int m_numElems;   // 0x8
    int m_hashMod;   // 0xc
    Operations m_ops;   // 0x10
};

// src: Havok 2013.2 Common/Base/Container/StringMap/hkStringMap.h:35-89
template<class V, class Allocator> class hkStringMap
{
public:
    __forceinline void insert(const char* key, V val)
    {
        m_map.insert(hkUlong(key), hkUlong(val));
    }
    __forceinline V getWithDefault(const char* key, V def) const
    {
        return (V)m_map.getWithDefault(hkUlong(key), hkUlong(def));
    }
    hkCachedHashMap<hkStringMapOperations, Allocator> m_map;   // 0x0
};

template<class V, class Allocator> class hkStorageStringMap : public hkStringMap<V, Allocator>
{
public:
};

// src: PC_PDB_2019 0x1417ca790 (hkTypeManager layout)
class hkTypeManager : public hkReferencedObject
{
public:
    struct Type;
    enum SubType {};
    struct Type
    {
        hkTypeManager::SubType m_subType;   // 0x0
        hkTypeManager::Type* m_parent;   // 0x8
        __declspec(align(8)) unsigned char m_extra[0x8];   // 0x10
    };
    virtual ~hkTypeManager();   // slot 0 (+0x0)
    hkTypeManager::Type* addClass(const char* clsName);
    hkTypeManager::Type* m_homogenousClass;   // 0x10
    hkTypeManager::Type* m_builtInTypes[10];   // 0x18
    hkStorageStringMap<hkTypeManager::Type*, hkContainerHeapAllocator> m_classMap;   // 0x68
    hkPointerMultiMap<unsigned int, hkTypeManager::Type*> m_typeMultiMap;   // 0x80
    hkFreeList m_typeFreeList;   // 0x90
};

// src: Havok 2013.2 Common/Serialize/Data/hkDataObject.h:343-373
class hkDataClass
{
public:
    struct Cinfo
    {
        struct Member
        {
            const char* name;   // 0x0
            hkTypeManager::Type* type;   // 0x8
            const void* valuePtr;   // 0x10
        };
        const char* name;   // 0x0
        int version;   // 0x8
        const char* parent;   // 0x10
        hkArray<hkDataClass::Cinfo::Member, hkContainerHeapAllocator> members;   // 0x18
    };
    hkDataClassImpl* m_impl;   // 0x0
};


// src: Havok 2013.2 Common/Serialize/Util/hkSerializeMultiMap.h:18-45
template<class T0, class T1, class T2> class hkSerializeMultiMap
{
public:
    struct Value { T1 m_value; int m_next; };
    hkArray<Value, hkContainerHeapAllocator> m_valueChain;   // 0x0
    T2 m_indexMap;   // 0x10
    int m_freeChainStart;   // 0x20
};

// src: Havok 2013.2 Common/Serialize/Data/Dict/hkDataObjectDict.cpp:237-289,3160-3176
class hkDataWorldDict : public hkDataWorld
{
public:
    class ObjectTracker
    {
    public:
        inline void trackClass(hkDataClassDict* klass);
        inline hkDataClassDict* findTrackedClass(const char* name) const
        {
            return name ? m_classes.getWithDefault(name, 0) : 0;
        }
        inline InternedString intern(const char* sin)
        {
            if (sin != 0)
            {
                char* s = m_interns.getWithDefault(sin, 0);
                if (s == 0)
                {
                    s = hkString_strDup(sin);
                    m_interns.insert(s, s);
                }
                return InternedString(s);
            }
            else
            {
                return InternedString();
            }
        }
        hkMemoryAllocator* m_allocator;   // 0x0
        hkStringMap<hkDataClassDict*, hkContainerHeapAllocator> m_classes;   // 0x8
        hkSerializeMultiMap<hkDataClassDict*, hkDataClassDict*, hkPointerMap<hkDataClassDict*, int, hkContainerHeapAllocator> > m_derivedFromParent;   // 0x20
        hkDataObjectDict* m_topLevelObject;   // 0x48
        hkSerializeMultiMap<hkDataClassDict*, hkDataObjectDict*, hkPointerMap<hkDataClassDict*, int, hkContainerHeapAllocator> > m_objectsFromClass;   // 0x50
        hkStringMap<char*, hkContainerHeapAllocator> m_interns;   // 0x78
        __declspec(align(8)) unsigned char m_internedClassNames[0x18];   // 0x90
        hkPointerMap<hkDataClassDict*, hkPointerMap<hkDataArrayImpl*, int, hkContainerHeapAllocator>*, hkContainerHeapAllocator> m_arraysFromClass;   // 0xa8
    };
    virtual hkDataClassImpl* newClass(const hkDataClass::Cinfo& cinfo);   // the target
    hkDataWorldDict::ObjectTracker* m_tracker;   // 0x10
    hkMemoryAllocator* m_allocator;   // 0x18
    hkTypeManager m_typeManager;   // 0x20
};

// src: Havok 2013.2 Common/Serialize/Data/hkDataObjectImpl.h:49-100
class hkDataRefCounted
{
public:
    __forceinline void* __cdecl operator new(hk_size_t nbytes)
    {
        hkDataRefCounted* b = static_cast<hkDataRefCounted*>(hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes)));
        return b;
    }
    __forceinline void __cdecl operator delete(void*, hk_size_t) {}
    __forceinline void* __cdecl operator new(hk_size_t, void* p) { return p; }
    __forceinline void __cdecl operator delete(void*, void*) {}
    virtual ~hkDataRefCounted();   // slot 0 (+0x0)
    void addReference() const { ++m_count; }
    void removeReference() const { if (--m_count == 0) delete this; }
    mutable hkUint16 m_memSize;   // 0x8
    mutable hkInt16 m_externalCount;   // 0xa
    mutable hkInt32 m_count;   // 0xc
};

class hkDataClassImpl : public hkDataRefCounted
{
public:
};

// src: Havok 2013.2 Common/Serialize/Data/Dict/hkDataObjectDict.cpp:295-726
class hkDataClassDict : public hkDataClassImpl
{
public:
    struct Enum;
    struct MemberInfo
    {
        MemberInfo() : m_type(0)
        {
            m_default = 0;
        }
        MemberInfo(const MemberInfo& other)
            : m_name(other.m_name), m_default(other.m_default), m_type(other.m_type), m_valuePtr(other.m_valuePtr)
        {
        }
        InternedString m_name;   // 0x0
        void* m_default;   // 0x8
        hkTypeManager::Type* m_type;   // 0x10
        const void* m_valuePtr;   // 0x18
    };
    hkDataClassDict(hkDataWorldDict* root, const char* name, int version);
    inline hkMemoryAllocator& getAllocator() const { return *m_world->m_allocator; }
    void setParent(hkDataClassDict* newParent) { m_parent = newParent; }
    void addMember(InternedString name, hkTypeManager::Type* type, const void* valuePtr)
    {
        MemberInfo m;
        m.m_name = name;
        m.m_type = type;
        m.m_default = 0;
        m.m_valuePtr = valuePtr;
        m_memberInfo._pushBack(getAllocator(), m);
    }
    hkDataWorldDict* m_world;   // 0x10
    __declspec(align(8)) unsigned char m_name[0x8];   // 0x18
    int m_version;   // 0x20
    hkRefPtr<hkDataClassDict> m_parent;   // 0x28
    hkArrayBase<hkDataClassDict::Enum*> m_enums;   // 0x30
    hkArrayBase<hkDataClassDict::MemberInfo> m_memberInfo;   // 0x40
    hkArrayBase<hkDataClassDict::MemberInfo> m_hiddenMemberInfo;   // 0x50
};

// src: Havok 2013.2 Common/Serialize/Data/Dict/hkDataObjectDict.cpp:3240-3266
hkDataClassImpl* hkDataWorldDict::newClass(const hkDataClass::Cinfo& cinfo)
{
    hkDataClassDict* c = new hkDataClassDict(this, cinfo.name, cinfo.version);

    if (cinfo.parent)
    {
        hkDataClassImpl* parent = m_tracker->findTrackedClass(cinfo.parent);
        c->setParent(static_cast<hkDataClassDict*>(parent));
    }
    c->addReference();
    m_tracker->trackClass(c);

    for (int i = 0; i < cinfo.members.getSize(); ++i)
    {
        const hkDataClass::Cinfo::Member& m = cinfo.members[i];
        c->addMember(m_tracker->intern(m.name), m.type, 0);
    }

    m_typeManager.addClass(cinfo.name);

    return c;
}
}   // namespace ns_hkDataWorldDict_newClass
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1417ca950  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:3280
namespace ns_hkDataWorldDict_newArray {
class hkDataObjectImpl;
class hkDataArrayImpl;

// Havok 2014.1 hkTypeManager.h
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
			__forceinline Type* getParent() const { return m_parent; }
			__forceinline SubType getSubType() const { return m_subType; }

			protected:
			SubType m_subType;
			Type* m_parent;
		};
};

// Havok 2014.1 hkDataObjectDeclarations.h
struct _hkDataObject_MemberHandle;
typedef const _hkDataObject_MemberHandle* hkDataObject_MemberHandle;
typedef int hkDataObject_Iterator;
typedef hkTypeManager::Type* hkDataObject_Type;

struct hkDataClass_MemberInfo
{
	const char* m_name;
	const hkDataClassImpl* m_owner;
	hkTypeManager::Type* m_type;
	const void* m_valuePtr;
};

// Havok 2014.1 hkDataObjectImpl.h
class hkDataRefCounted
{
	public:
		virtual ~hkDataRefCounted() {}

		void addReference() const
		{
			++m_count;
		}

		void removeReference() const
		{
			if (--m_count == 0)
			{
				delete this;
			}
		}

		void addExternalReference() const
		{
			m_memSizeAndExternalCount = (m_memSizeAndExternalCount & 0xFFFF0000) | (((m_memSizeAndExternalCount & 0xFFFF) + 1) & 0xFFFF);
			addReference();
		}

		void removeExternalReference() const
		{
			m_memSizeAndExternalCount = (m_memSizeAndExternalCount & 0xFFFF0000) | (((m_memSizeAndExternalCount & 0xFFFF) - 1) & 0xFFFF);
			removeReference();
		}

		mutable hkUint32 m_memSizeAndExternalCount;
		mutable hkInt32 m_count;
};

class hkDataObjectImpl : public hkDataRefCounted
{
	public:
		typedef hkDataObject_Iterator Iterator;
		typedef hkDataObject_MemberHandle MemberHandle;
		typedef hkDataObject_Handle Handle;
		typedef hkDataObject_Value Value;

		virtual Handle getHandle() const = 0;
		virtual const hkDataClassImpl* getClass() const = 0;
		virtual Value accessByName(const char* name) = 0;
		virtual hkBool32 hasMember(const char* name) const = 0;
		virtual Iterator getMemberIterator() const = 0;
		virtual hkBool32 isValid(Iterator it) const = 0;
		virtual Iterator getNextMember(Iterator it) const = 0;
		virtual const char* getMemberName(Iterator it) const = 0;
		virtual const Value getMemberValue(Iterator it) const = 0;
		virtual hkDataArrayImpl* asArray(MemberHandle handle) = 0;
		virtual const char* asString(MemberHandle handle) = 0;
		virtual hkInt64 asInt(MemberHandle handle) = 0;
		virtual hkDataObjectImpl* asObject(MemberHandle handle) = 0;
		virtual const hkReal* asVec(MemberHandle handle, int nreal) = 0;
		virtual hkReal asReal(MemberHandle handle) = 0;
		virtual void assign(MemberHandle handle, const Value& valueIn) = 0;
		virtual void assign(MemberHandle handle, hkDataObjectImpl* value) = 0;
		virtual void assign(MemberHandle handle, hkDataArrayImpl* value) = 0;
		virtual void assign(MemberHandle handle, const char* value) = 0;
		virtual void assign(MemberHandle handle, hkReal r) = 0;
		virtual void assign(MemberHandle handle, hkHalf r) = 0;
		virtual void assign(MemberHandle handle, const hkReal* r, int nreal) = 0;
		virtual void assign(MemberHandle handle, int valueIn) = 0;
		virtual void assign(MemberHandle handle, hkInt64 valueIn) = 0;
};

class hkDataArrayImpl : public hkDataRefCounted
{
};

// Havok 2014.1 hkDataObject.h
class hkDataObject
{
	public:
		typedef hkDataObject_MemberHandle MemberHandle;

		hkDataObjectImpl* getImplementation() { return m_impl; }

	protected:
		hkDataObjectImpl* m_impl;
};

class hkDataArray
{
	public:
		explicit __forceinline hkDataArray(hkDataArrayImpl* i) : m_impl(i)
		{
			if (m_impl)
			{
				m_impl->addExternalReference();
			}
		}

		__forceinline ~hkDataArray()
		{
			if (m_impl)
			{
				m_impl->removeExternalReference();
			}
		}

		hkDataArrayImpl* getImplementation() { return m_impl; }

	protected:
		hkDataArrayImpl* m_impl;
};


// Havok 2014.1 hkDataObjectDict.h
class hkDataWorldDict : public hkDataWorld
{
	public:
		virtual hkDataArrayImpl* newArray(hkDataObject& obj, hkDataObject::MemberHandle handle, const hkDataClass_MemberInfo& minfo) const;
};

// hkTypeManager::Type::getTupleSize (name missing from the shared map)
int hkTypeManager_Type_getTupleSize(const hkTypeManager::Type* type);
// static creator of the dict array impl in hkDataObjectDict.cpp (name missing from the shared map)
hkDataArrayImpl* hkDataArrayDict_create(const hkDataWorldDict* world, const hkTypeManager::Type* type, int tupleCount);

// src: PC_PDB_2019 0x1417ca950
hkDataArrayImpl* hkDataWorldDict::newArray(hkDataObject& obj, hkDataObject::MemberHandle handle, const hkDataClass_MemberInfo& minfo) const
{
	hkTypeManager::Type* type = minfo.m_type;
	hkDataArrayImpl* a;
	if (type->getSubType() == hkTypeManager::SUB_TYPE_TUPLE)
	{
		int tupleSize = hkTypeManager_Type_getTupleSize(type);
		a = hkDataArrayDict_create(this, type->getParent(), tupleSize);
	}
	else
	{
		a = hkDataArrayDict_create(this, type->getParent(), 0);
	}
	hkDataObjectImpl* impl = obj.getImplementation();
	hkDataArray arr(a);
	impl->assign(handle, arr.getImplementation());
	return a;
}
}   // namespace ns_hkDataWorldDict_newArray

// @f4 0x1417cae10  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:3367
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkDataWorldDict_copyClassFromWorld {
// src: PDB facts layouts + line map (PC_PDB_2019 0x1417cae10, hkDataWorldDict::copyClassFromWorld, hkDataObjectDict.cpp:3355-3399); layout via Geiger-1 hklayout; class/MemberInfo/Cinfo shapes from Havok 2014 SDK Common/Serialize/Data/hkDataObject.h:344-399 and hkDataObjectDeclarations.h:32-41; hkDataWorld virtual order from hkDataObject.h:439-508 (slots 4..24); the game's parent branch also copies the parent class first

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

template<class T0, class T1> class hkStringMap;
template<class T0, class T1, class T2> class hkSerializeMultiMap;
template<class T0, class T1> class hkStorageStringMap;
class hkDataClass;
class hkDataClassDict;
class hkDataObjectDict;
class hkDataWorld;
class hkDataClass;
class hkDataWorldDict;
class hkTypeManager;

template<class T0, class T1, class T2> class hkSerializeMultiMap
{
public:
    struct Value { Value() : m_next(-1) {} T1 m_value; int m_next; };
    hkArray<Value,hkContainerHeapAllocator> m_valueChain;   // 0x0
    T2 m_indexMap;   // 0x10
    int m_freeChainStart;   // 0x20
};
template<class T0, class T1> class hkStringMap
{
public:
    hkCachedHashMap<hkStringMapOperations,T1> m_map;   // 0x0
};
template<class T0, class T1> class hkStorageStringMap : public hkStringMap<T0,T1>
{
public:
};
class hkTypeManager : public hkReferencedObject
{
public:
    struct Type;
    enum SubType { SUB_TYPE_CLASS = 6 };
    // havok/source/common/serialize/typemanager/hktypemanager.h:125  (size 0x18)
    struct Type
    {
        hkTypeManager::Type * findTerminal();   // callee 0x141935b30
        hkBool isClass() const { return m_subType == SUB_TYPE_CLASS; }
        hkTypeManager::SubType m_subType;   // 0x0
        hkTypeManager::Type* m_parent;   // 0x8
        __declspec(align(8)) unsigned char m_extra[0x8];   // 0x10: unnamed type in the PDB (no record); its bytes up to the next field
    };
    // virtual functions in vftable order (the overrides and new slots of this class)
    virtual ~hkTypeManager();   // slot 0 (+0x0)
    hkTypeManager::Type * copyType(hkTypeManager::Type * type);   // callee 0x1419366d0
    hkTypeManager::Type* m_homogenousClass;   // 0x10
    hkTypeManager::Type* m_builtInTypes[10];   // 0x18
    hkStorageStringMap<hkTypeManager::Type *,hkContainerHeapAllocator> m_classMap;   // 0x68
    hkPointerMultiMap<unsigned int,hkTypeManager::Type *> m_typeMultiMap;   // 0x80
    hkFreeList m_typeFreeList;   // 0x90
};
struct hkDataClass_MemberInfo
{
    hkDataClass_MemberInfo() : m_name(0), m_owner(0), m_type(0), m_valuePtr(0) {}
    const char* m_name;
    const hkDataClassImpl* m_owner;
    hkTypeManager::Type* m_type;
    const void* m_valuePtr;
};
struct hkDataClassCinfo
{
    struct Member { const char* name; hkTypeManager::Type* type; const void* valuePtr; };
    const char* name;
    int version;
    const char* parent;
    hkArray<Member> members;
};
class hkDataWorld : public hkReferencedObject
{
public:
    virtual hkDataClassImpl* newClass(const hkDataClassCinfo& cinfo) = 0;   // slot 4
    virtual void newObject() = 0;
    virtual void newArray() = 0;
    virtual void getType() = 0;
    virtual void getContents() = 0;
    virtual void findAllClasses() = 0;
    virtual hkDataClassImpl* findClass(const char* name) const = 0;   // slot 10
    virtual void findObject() = 0;
    virtual void getTypeManager() = 0;
    virtual void renameClass() ;
    virtual void removeClass() ;
    virtual void setClassVersion() ;
    virtual void setClassParent() ;
    virtual void addClassMember(hkDataClass& klass, const char* name, hkTypeManager::Type* type, const void* valuePtr);   // slot 17
    virtual void setClassMemberDefault();
    virtual void renameClassMember();
    virtual void removeClassMember();
    virtual void findObjectsByBaseClass();
    virtual void findObjectsByExactClass();
    virtual void castObject();
    virtual hkDataClassImpl* copyClassFromWorld(const char* name, const hkDataWorld& worldFrom);   // slot 24
};
class hkDataWorldDict : public hkDataWorld
{
public:
    class ObjectTracker;
    // Havok/common/serialize/data/dict/hkdataobjectdict.cpp:238  (size 0xb8)
    class ObjectTracker
    {
    public:
        hkMemoryAllocator* m_allocator;   // 0x0
        hkStringMap<hkDataClassDict *,hkContainerHeapAllocator> m_classes;   // 0x8
        hkSerializeMultiMap<hkDataClassDict *,hkDataClassDict *,hkPointerMap<hkDataClassDict *,int,hkContainerHeapAllocator> > m_derivedFromParent;   // 0x20
        hkDataObjectDict* m_topLevelObject;   // 0x48
        hkSerializeMultiMap<hkDataClassDict *,hkDataObjectDict *,hkPointerMap<hkDataClassDict *,int,hkContainerHeapAllocator> > m_objectsFromClass;   // 0x50
        hkStringMap<char *,hkContainerHeapAllocator> m_interns;   // 0x78
        __declspec(align(8)) unsigned char m_internedClassNames[0x18];   // 0x90: unnamed type in the PDB (no record); its bytes up to the next field
        hkPointerMap<hkDataClassDict *,hkPointerMap<hkDataArrayImpl *,int,hkContainerHeapAllocator> *,hkContainerHeapAllocator> m_arraysFromClass;   // 0xa8
    };
    // virtual list not emitted: base hkDataWorld: slot 4 (+0x20) holds _purecall, not a hkDataWorld member (folded code or pure virtual)
    virtual hkDataClassImpl * copyClassFromWorld(char const * name, hkDataWorld const & worldFrom);   // the target
    hkDataWorldDict::ObjectTracker* m_tracker;   // 0x10
    hkMemoryAllocator* m_allocator;   // 0x18
    hkTypeManager m_typeManager;   // 0x20
};
class hkDataClassDict : public hkDataClassImpl
{
public:
    struct Enum;
    struct MemberInfo;
    hkDataWorldDict* m_world;   // 0x10
    __declspec(align(8)) unsigned char m_name[0x8];   // 0x18: unnamed type in the PDB (no record); its bytes up to the next field
    int m_version;   // 0x20
    hkRefPtr<hkDataClassDict> m_parent;   // 0x28
    hkArrayBase<hkDataClassDict::Enum *> m_enums;   // 0x30
    hkArrayBase<hkDataClassDict::MemberInfo> m_memberInfo;   // 0x40
    hkArrayBase<hkDataClassDict::MemberInfo> m_hiddenMemberInfo;   // 0x50
};
class hkDataObjectDict : public hkDataObjectImpl
{
public:
    struct MemberData;
    hkRefPtr<hkDataClassDict const > m_class;   // 0x10
    hkArrayBase<hkDataObjectDict::MemberData> m_memberData;   // 0x18
    unsigned int m_createdDuringPatching;   // 0x28
};
class hkDataClass
{
public:
    hkDataClass(hkDataClassImpl* impl) : m_impl(impl) {}
    hkBool32 isNull() const { return m_impl == 0; }
    const char* getName() const { return m_impl->getName(); }
    int getVersion() const { return m_impl->getVersion(); }
    hkDataClass getParent() const { return hkDataClass(m_impl->getParent()); }
    int getNumDeclaredMembers() const { return m_impl->getNumDeclaredMembers(); }
    void getAllDeclaredMemberInfo(hkArrayBase<hkDataClass_MemberInfo> & minfos) const;   // callee 0x141938550
    hkDataClassImpl* m_impl;   // 0x0
};
extern "C" char const * hkTypeManager_Type_getTypeName(const hkTypeManager::Type* self);   // hkTypeManager::Type::getTypeName (its decorated name ?getTypeName@Type@hkTypeManager@@QEBAPEBDXZ is not in the checker's symbol map, so the call binds by address)

hkDataClassImpl* hkDataWorldDict::copyClassFromWorld(const char* name, const hkDataWorld& worldFrom)
{
    hkDataClassImpl* copied = findClass(name);
    if (copied)
    {
        return copied;
    }
    hkDataClass c = worldFrom.findClass(name);
    hkDataClassCinfo cinfo;
    cinfo.name = c.getName();
    cinfo.version = c.getVersion();
    hkDataClass parent = c.getParent();
    if (parent.isNull())
    {
        cinfo.parent = 0;
    }
    else
    {
        cinfo.parent = parent.getName();
        copyClassFromWorld(parent.getName(), worldFrom);
        copied = findClass(cinfo.name);
        if (copied)
        {
            return copied;
        }
    }

    copied = newClass(cinfo);
    hkArray<hkDataClass_MemberInfo, hkContainerTempAllocator> members(c.getNumDeclaredMembers());
    c.getAllDeclaredMemberInfo(members);
    cinfo.members.reserve(members.getSize());
    hkDataClass classToAddMembers(copied);
    for (int i = 0; i < members.getSize(); ++i)
    {
        hkDataClass_MemberInfo& minfoFrom = members[i];

        hkTypeManager::Type* dstType = m_typeManager.copyType(minfoFrom.m_type);

        hkTypeManager::Type* terminalType = dstType->findTerminal();
        if (terminalType->isClass() && worldFrom.findClass(hkTypeManager_Type_getTypeName(dstType)))
        {
            copyClassFromWorld(hkTypeManager_Type_getTypeName(terminalType), worldFrom);
        }

        addClassMember(classToAddMembers, minfoFrom.m_name, dstType, 0);
    }
    return copied;
}
}   // namespace ns_hkDataWorldDict_copyClassFromWorld
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1417cb3d0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:3502
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkDataWorldDict_renameClassMember {
// src: PDB facts layouts + line map (PC_PDB_2019 0x1417cb3d0, hkDataWorldDict::renameClassMember, hkDataObjectDict.cpp:3488-3509); layout via Geiger-1 hklayout; renameMember bodies (hkDataObjectDict/StructArrayImplementation/hkDataClassDict) inlined as in the game; getTrackedObjects expanded one level (findTrackedObjectsByBase called, not defined)

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

namespace {
struct InternedString { InternedString() : m_cachedString(0) {} explicit InternedString(const char* s) : m_cachedString(s) {} bool operator==(const InternedString& o) const { return m_cachedString == o.m_cachedString; } const char* m_cachedString; };
}
extern "C" char * hkString_strDup(char const * src);
template<class T0, class T1> class hkStringMap;
template<class T0, class T1> class hkCachedHashMap;
template<class T0, class T1, class T2> class hkSerializeMultiMap;
template<class T0, class T1> class hkStorageStringMap;
struct StructArrayImplementation;
class hkDataClass;
class hkDataClassDict;
class hkDataObjectDict;
class hkDataWorldDict;
class hkTypeManager;
template<class T0, class T1, class T2> class hkSerializeMultiMap
{
public:
    struct Value { Value() : m_next(-1) {} T1 m_value; int m_next; };
    hkArray<Value,hkContainerHeapAllocator> m_valueChain;   // 0x0
    T2 m_indexMap;   // 0x10
    int m_freeChainStart;   // 0x20
};
template<class T0, class T1> class hkCachedHashMap
{
public:
    struct Elem;
    unsigned __int64 getWithDefault(unsigned __int64 key, unsigned __int64 def) const;   // callee 0x1417c8e30
    void insert(unsigned __int64 key, unsigned __int64 val);   // callee 0x1417c8ee0
    typename hkCachedHashMap::Elem* m_elem;   // 0x0
    int m_numElems;   // 0x8
    int m_hashMod;   // 0xc
    T0 m_ops;   // 0x10
};
template<class T0, class T1> class hkStringMap
{
public:
    T0 getWithDefault(const char* key, T0 def) const { return (T0)m_map.getWithDefault((unsigned __int64)key, (unsigned __int64)def); }
    hkCachedHashMap<hkStringMapOperations,T1> m_map;   // 0x0
};
template<class T0, class T1> class hkStorageStringMap : public hkStringMap<T0,T1>
{
public:
};
class hkTypeManager : public hkReferencedObject
{
public:
    struct Type;
    enum SubType {};   // enumerators are not in the PDB facts
    // havok/source/common/serialize/typemanager/hktypemanager.h:125  (size 0x18)
    struct Type
    {
        hkTypeManager::SubType m_subType;   // 0x0
        hkTypeManager::Type* m_parent;   // 0x8
        __declspec(align(8)) unsigned char m_extra[0x8];   // 0x10: unnamed type in the PDB (no record); its bytes up to the next field
    };
    // virtual functions in vftable order (the overrides and new slots of this class)
    virtual ~hkTypeManager();   // slot 0 (+0x0)
    hkTypeManager::Type* m_homogenousClass;   // 0x10
    hkTypeManager::Type* m_builtInTypes[10];   // 0x18
    hkStorageStringMap<hkTypeManager::Type *,hkContainerHeapAllocator> m_classMap;   // 0x68
    hkPointerMultiMap<unsigned int,hkTypeManager::Type *> m_typeMultiMap;   // 0x80
    hkFreeList m_typeFreeList;   // 0x90
};
class hkDataWorldDict : public hkDataWorld
{
public:
    class ObjectTracker;
    // Havok/common/serialize/data/dict/hkdataobjectdict.cpp:238  (size 0xb8)
    class ObjectTracker
    {
    public:
        void findTrackedObjectsByBase(char const * className, unsigned int baseClass, unsigned int addStructs, hkArray<hkDataObjectImpl *,hkContainerTempAllocator> & objectsOut) const;   // callee 0x1417d39b0
        void getTrackedStructArrays(hkDataClassDict * c, unsigned int baseClass, hkArray<hkDataArrayImpl *,hkContainerTempAllocator> & arraysOut);   // callee 0x1417d4a20
        hkDataClassDict* findTrackedClass(const char* name) const { if (name == 0) { return 0; } return m_classes.getWithDefault(name, 0); }
        InternedString intern(const char* sin)
        {
            if (sin != 0)
            {
                char* s = m_interns.getWithDefault(sin, 0);
                if (s == 0)
                {
                    s = hkString_strDup(sin);
                    m_interns.m_map.insert((unsigned __int64)s, (unsigned __int64)s);
                }
                return InternedString(s);
            }
            else
            {
                return InternedString();
            }
        }
        hkMemoryAllocator* m_allocator;   // 0x0
        hkStringMap<hkDataClassDict *,hkContainerHeapAllocator> m_classes;   // 0x8
        hkSerializeMultiMap<hkDataClassDict *,hkDataClassDict *,hkPointerMap<hkDataClassDict *,int,hkContainerHeapAllocator> > m_derivedFromParent;   // 0x20
        hkDataObjectDict* m_topLevelObject;   // 0x48
        hkSerializeMultiMap<hkDataClassDict *,hkDataObjectDict *,hkPointerMap<hkDataClassDict *,int,hkContainerHeapAllocator> > m_objectsFromClass;   // 0x50
        hkStringMap<char *,hkContainerHeapAllocator> m_interns;   // 0x78
        __declspec(align(8)) unsigned char m_internedClassNames[0x18];   // 0x90: unnamed type in the PDB (no record); its bytes up to the next field
        hkPointerMap<hkDataClassDict *,hkPointerMap<hkDataArrayImpl *,int,hkContainerHeapAllocator> *,hkContainerHeapAllocator> m_arraysFromClass;   // 0xa8
    };
    // virtual list not emitted: base hkDataWorld: slot 4 (+0x20) holds _purecall, not a hkDataWorld member (folded code or pure virtual)
    virtual void renameClassMember(hkDataClass & klass, char const * oldName, char const * newName);   // the target
    hkDataWorldDict::ObjectTracker* m_tracker;   // 0x10
    hkMemoryAllocator* m_allocator;   // 0x18
    hkTypeManager m_typeManager;   // 0x20
};
class hkDataClassDict : public hkDataClassImpl
{
public:
    struct Enum;
    struct MemberInfo;
    // Havok/common/serialize/data/dict/hkdataobjectdict.cpp:334  (size 0x18)
    struct Enum
    {
        struct Item;
        __declspec(align(8)) unsigned char m_name[0x8];   // 0x0: unnamed type in the PDB (no record); its bytes up to the next field
        hkArrayBase<hkDataClassDict::Enum::Item> m_items;   // 0x8
    };
    // Havok/common/serialize/data/dict/hkdataobjectdict.cpp:300  (size 0x20)
    struct MemberInfo
    {
        InternedString m_name;   // 0x0
        unsigned __int64 m_default;   // 0x8
        hkTypeManager::Type* m_type;   // 0x10
        const void* m_valuePtr;   // 0x18
    };
    // virtual list not emitted: base hkDataClassImpl: slot 1 (+0x8) holds _purecall, not a hkDataClassImpl member (folded code or pure virtual)
    hkResult removeMember(InternedString name);   // callee 0x1417d60a0
    void renameMember(InternedString oldName, InternedString newName)
    {
        int idx = _findDeclaredMemberByName(oldName, m_memberInfo);
        m_memberInfo[idx].m_name = newName;
    }
    static int _findDeclaredMemberByName(InternedString name, hkArrayBase<MemberInfo>& info)
    {
        for (int i = info.getSize() - 1; i >= 0; --i)
        {
            if (info[i].m_name == name)
            {
                return i;
            }
        }
        return -1;
    }
    hkDataWorldDict* m_world;   // 0x10
    __declspec(align(8)) unsigned char m_name[0x8];   // 0x18: unnamed type in the PDB (no record); its bytes up to the next field
    int m_version;   // 0x20
    hkRefPtr<hkDataClassDict> m_parent;   // 0x28
    hkArrayBase<hkDataClassDict::Enum *> m_enums;   // 0x30
    hkArrayBase<hkDataClassDict::MemberInfo> m_memberInfo;   // 0x40
    hkArrayBase<hkDataClassDict::MemberInfo> m_hiddenMemberInfo;   // 0x50
};
class hkDataObjectDict : public hkDataObjectImpl
{
public:
    struct MemberData;
    // Havok/common/serialize/data/dict/hkdataobjectdict.cpp:743  (size 0x10)
    struct MemberData
    {
        InternedString m_memberName;   // 0x0
        unsigned __int64 m_value;   // 0x8
    };
    // virtual list not emitted: base hkDataObjectImpl: slot 1 (+0x8) holds _purecall, not a hkDataObjectImpl member (folded code or pure virtual)
    void removeMember(InternedString name, bool destroyStructs);   // callee 0x1417d61a0
    void renameMember(InternedString oldname, InternedString newname)
    {
        for (int i = 0; i < m_memberData.getSize(); ++i)
        {
            if (m_memberData[i].m_memberName == oldname)
            {
                m_memberData[i].m_memberName = newname;
                return;
            }
        }
    }
    hkRefPtr<hkDataClassDict const > m_class;   // 0x10
    hkArrayBase<hkDataObjectDict::MemberData> m_memberData;   // 0x18
    unsigned int m_createdDuringPatching;   // 0x28
};
class hkDataClass
{
public:
    const char* getName() const { return m_impl->getName(); }
    hkDataClassImpl* getImplementation() const { return m_impl; }
    hkDataClassImpl* m_impl;   // 0x0
};
struct StructArrayImplementation : public hkDataArrayImpl
{
    struct MemberData;
    // Havok/common/serialize/data/dict/hkdataobjectdict.cpp:2192  (size 0x10)
    struct MemberData
    {
        InternedString m_memberName;   // 0x0
        hkDataArrayImpl* m_values;   // 0x8
    };
    // virtual list not emitted: base hkDataArrayImpl: slot 1 (+0x8) holds _purecall, not a hkDataArrayImpl member (folded code or pure virtual)
    void removeMember(InternedString s);   // callee 0x1417d6000
    void renameMember(InternedString oldName, InternedString newName)
    {
        for (int i = 0; i < m_memberData.getSize(); ++i)
        {
            MemberData& md = m_memberData[i];
            if (md.m_memberName == oldName)
            {
                md.m_memberName = newName;
                break;
            }
        }
    }
    hkArrayBase<StructArrayImplementation::MemberData> m_memberData;   // 0x10
    hkRefPtr<hkDataClassDict const > m_class;   // 0x20
    hkTypeManager::Type* m_type;   // 0x28
    int m_size;   // 0x30
    hkDataWorldDict* m_world;   // 0x38
};
extern "C" char * hkString_strDup(char const * src);   // hkString::strDup (its decorated name ?strDup@hkString@@YAPEADPEBD@Z is not in the checker's symbol map, so the call binds by address)
extern "C" int hkSerializeMultiMap_getFirstIndex_hkDataObjectDict(const hkSerializeMultiMap<hkDataClassDict * ,hkDataObjectDict * ,hkPointerMap<hkDataClassDict * ,int,hkContainerHeapAllocator> >* self, hkDataClassDict * k);
extern "C" int hkSerializeMultiMap_getFirstIndex_hkDataClassDict_hkPointerMap(const hkSerializeMultiMap<hkDataClassDict * ,hkDataClassDict * ,hkPointerMap<hkDataClassDict * ,int,hkContainerHeapAllocator> >* self, hkDataClassDict * k);

void hkDataWorldDict::renameClassMember(hkDataClass& klass, const char* oldName, const char* newName)
{
    hkArray<char> sibpad0; hkArray<char> sibpad1;
    hkDataClassDict* c = static_cast<hkDataClassDict*>(klass.getImplementation());
    InternedString internedOldName = m_tracker->intern(oldName);
    InternedString internedNewName = m_tracker->intern(newName);
    hkArray<hkDataObjectImpl*, hkContainerTempAllocator> objs;
    // getTrackedObjects(klass.getName(), true, false, objs) with findTrackedObjectsByBase expanded one level
    const char* className = klass.getName();
    ObjectTracker* t = m_tracker;
    objs.clear();
    hkDataClassDict* k = t->findTrackedClass(className);
    if (k)
    {
        for (int i = hkSerializeMultiMap_getFirstIndex_hkDataObjectDict(&t->m_objectsFromClass, k); i != -1; i = t->m_objectsFromClass.m_valueChain[i].m_next)
        {
            objs.pushBack(t->m_objectsFromClass.m_valueChain[i].m_value);
        }
        for (int i = hkSerializeMultiMap_getFirstIndex_hkDataClassDict_hkPointerMap(&t->m_derivedFromParent, k); i != -1; i = t->m_derivedFromParent.m_valueChain[i].m_next)
        {
            t->findTrackedObjectsByBase(t->m_derivedFromParent.m_valueChain[i].m_value->getName(), 1, 0, objs);
        }
    }
    for (int index = 0; index < objs.getSize(); ++index)
    {
        static_cast<hkDataObjectDict*>(objs[index])->renameMember(internedOldName, internedNewName);
    }
    hkArray<hkDataArrayImpl*, hkContainerTempAllocator> arrays;
    m_tracker->getTrackedStructArrays(c, true, arrays);
    for (int i = 0; i < arrays.getSize(); ++i)
    {
        static_cast<StructArrayImplementation*>(arrays[i])->renameMember(internedOldName, internedNewName);
    }
    c->renameMember(internedOldName, internedNewName);
}
}   // namespace ns_hkDataWorldDict_renameClassMember
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1417cb750  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:3525
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkDataWorldDict_removeClassMember {
// src: PDB facts layouts + line map (PC_PDB_2019 0x1417cb750, hkDataWorldDict::removeClassMember, hkDataObjectDict.cpp:3525-3544); layout via Geiger-1 hklayout; getTrackedObjects(klass.getName(), true, false, objs) hand-expanded one level (findTrackedObjectsByBase is an out-of-line game function, called not defined); InternedString in an anonymous namespace as in the game's mangled callee names

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

namespace {
struct InternedString { InternedString() : m_cachedString(0) {} explicit InternedString(const char* s) : m_cachedString(s) {} const char* m_cachedString; };
}
extern "C" char * hkString_strDup(char const * src);
template<class T0, class T1> class hkStringMap;
template<class T0, class T1> class hkCachedHashMap;
template<class T0, class T1, class T2> class hkSerializeMultiMap;
template<class T0, class T1> class hkStorageStringMap;
struct StructArrayImplementation;
class hkDataClass;
class hkDataClassDict;
class hkDataObjectDict;
class hkDataWorldDict;
class hkTypeManager;
template<class T0, class T1, class T2> class hkSerializeMultiMap
{
public:
    struct Value { Value() : m_next(-1) {} T1 m_value; int m_next; };
    hkArray<Value,hkContainerHeapAllocator> m_valueChain;   // 0x0
    T2 m_indexMap;   // 0x10
    int m_freeChainStart;   // 0x20
};
template<class T0, class T1> class hkCachedHashMap
{
public:
    struct Elem;
    unsigned __int64 getWithDefault(unsigned __int64 key, unsigned __int64 def) const;   // callee 0x1417c8e30
    void insert(unsigned __int64 key, unsigned __int64 val);   // callee 0x1417c8ee0
    typename hkCachedHashMap::Elem* m_elem;   // 0x0
    int m_numElems;   // 0x8
    int m_hashMod;   // 0xc
    T0 m_ops;   // 0x10
};
template<class T0, class T1> class hkStringMap
{
public:
    T0 getWithDefault(const char* key, T0 def) const { return (T0)m_map.getWithDefault((unsigned __int64)key, (unsigned __int64)def); }
    hkCachedHashMap<hkStringMapOperations,T1> m_map;   // 0x0
};
template<class T0, class T1> class hkStorageStringMap : public hkStringMap<T0,T1>
{
public:
};
class hkTypeManager : public hkReferencedObject
{
public:
    struct Type;
    enum SubType {};   // enumerators are not in the PDB facts
    // havok/source/common/serialize/typemanager/hktypemanager.h:125  (size 0x18)
    struct Type
    {
        hkTypeManager::SubType m_subType;   // 0x0
        hkTypeManager::Type* m_parent;   // 0x8
        __declspec(align(8)) unsigned char m_extra[0x8];   // 0x10: unnamed type in the PDB (no record); its bytes up to the next field
    };
    // virtual functions in vftable order (the overrides and new slots of this class)
    virtual ~hkTypeManager();   // slot 0 (+0x0)
    hkTypeManager::Type* m_homogenousClass;   // 0x10
    hkTypeManager::Type* m_builtInTypes[10];   // 0x18
    hkStorageStringMap<hkTypeManager::Type *,hkContainerHeapAllocator> m_classMap;   // 0x68
    hkPointerMultiMap<unsigned int,hkTypeManager::Type *> m_typeMultiMap;   // 0x80
    hkFreeList m_typeFreeList;   // 0x90
};
class hkDataWorldDict : public hkDataWorld
{
public:
    class ObjectTracker;
    // Havok/common/serialize/data/dict/hkdataobjectdict.cpp:238  (size 0xb8)
    class ObjectTracker
    {
    public:
        void findTrackedObjectsByBase(char const * className, unsigned int baseClass, unsigned int addStructs, hkArray<hkDataObjectImpl *,hkContainerTempAllocator> & objectsOut) const;   // callee 0x1417d39b0
        void getTrackedStructArrays(hkDataClassDict * c, unsigned int baseClass, hkArray<hkDataArrayImpl *,hkContainerTempAllocator> & arraysOut);   // callee 0x1417d4a20
        hkDataClassDict* findTrackedClass(const char* name) const { if (name == 0) { return 0; } return m_classes.getWithDefault(name, 0); }
        InternedString intern(const char* sin)
        {
            if (sin != 0)
            {
                char* s = m_interns.getWithDefault(sin, 0);
                if (s == 0)
                {
                    s = hkString_strDup(sin);
                    m_interns.m_map.insert((unsigned __int64)s, (unsigned __int64)s);
                }
                return InternedString(s);
            }
            else
            {
                return InternedString();
            }
        }
        hkMemoryAllocator* m_allocator;   // 0x0
        hkStringMap<hkDataClassDict *,hkContainerHeapAllocator> m_classes;   // 0x8
        hkSerializeMultiMap<hkDataClassDict *,hkDataClassDict *,hkPointerMap<hkDataClassDict *,int,hkContainerHeapAllocator> > m_derivedFromParent;   // 0x20
        hkDataObjectDict* m_topLevelObject;   // 0x48
        hkSerializeMultiMap<hkDataClassDict *,hkDataObjectDict *,hkPointerMap<hkDataClassDict *,int,hkContainerHeapAllocator> > m_objectsFromClass;   // 0x50
        hkStringMap<char *,hkContainerHeapAllocator> m_interns;   // 0x78
        __declspec(align(8)) unsigned char m_internedClassNames[0x18];   // 0x90: unnamed type in the PDB (no record); its bytes up to the next field
        hkPointerMap<hkDataClassDict *,hkPointerMap<hkDataArrayImpl *,int,hkContainerHeapAllocator> *,hkContainerHeapAllocator> m_arraysFromClass;   // 0xa8
    };
    // virtual list not emitted: base hkDataWorld: slot 4 (+0x20) holds _purecall, not a hkDataWorld member (folded code or pure virtual)
    virtual void removeClassMember(hkDataClass & klass, char const * name);   // the target
    hkDataWorldDict::ObjectTracker* m_tracker;   // 0x10
    hkMemoryAllocator* m_allocator;   // 0x18
    hkTypeManager m_typeManager;   // 0x20
};
class hkDataClassDict : public hkDataClassImpl
{
public:
    struct Enum;
    struct MemberInfo;
    // Havok/common/serialize/data/dict/hkdataobjectdict.cpp:334  (size 0x18)
    struct Enum
    {
        struct Item;
        __declspec(align(8)) unsigned char m_name[0x8];   // 0x0: unnamed type in the PDB (no record); its bytes up to the next field
        hkArrayBase<hkDataClassDict::Enum::Item> m_items;   // 0x8
    };
    // Havok/common/serialize/data/dict/hkdataobjectdict.cpp:300  (size 0x20)
    struct MemberInfo
    {
        __declspec(align(8)) unsigned char m_name[0x8];   // 0x0: unnamed type in the PDB (no record); its bytes up to the next field
        __declspec(align(8)) unsigned char m_default[0x8];   // 0x8: unnamed type in the PDB (no record); its bytes up to the next field
        hkTypeManager::Type* m_type;   // 0x10
        const void* m_valuePtr;   // 0x18
    };
    // virtual list not emitted: base hkDataClassImpl: slot 1 (+0x8) holds _purecall, not a hkDataClassImpl member (folded code or pure virtual)
    hkResult removeMember(InternedString name);   // callee 0x1417d60a0
    hkDataWorldDict* m_world;   // 0x10
    __declspec(align(8)) unsigned char m_name[0x8];   // 0x18: unnamed type in the PDB (no record); its bytes up to the next field
    int m_version;   // 0x20
    hkRefPtr<hkDataClassDict> m_parent;   // 0x28
    hkArrayBase<hkDataClassDict::Enum *> m_enums;   // 0x30
    hkArrayBase<hkDataClassDict::MemberInfo> m_memberInfo;   // 0x40
    hkArrayBase<hkDataClassDict::MemberInfo> m_hiddenMemberInfo;   // 0x50
};
class hkDataObjectDict : public hkDataObjectImpl
{
public:
    struct MemberData;
    // Havok/common/serialize/data/dict/hkdataobjectdict.cpp:743  (size 0x10)
    struct MemberData
    {
        __declspec(align(8)) unsigned char m_memberName[0x8];   // 0x0: unnamed type in the PDB (no record); its bytes up to the next field
        __declspec(align(8)) unsigned char m_value[0x8];   // 0x8: unnamed type in the PDB (no record); its bytes up to the next field
    };
    // virtual list not emitted: base hkDataObjectImpl: slot 1 (+0x8) holds _purecall, not a hkDataObjectImpl member (folded code or pure virtual)
    void removeMember(InternedString name, bool destroyStructs);   // callee 0x1417d61a0
    hkRefPtr<hkDataClassDict const > m_class;   // 0x10
    hkArrayBase<hkDataObjectDict::MemberData> m_memberData;   // 0x18
    unsigned int m_createdDuringPatching;   // 0x28
};
class hkDataClass
{
public:
    const char* getName() const { return m_impl->getName(); }
    hkDataClassImpl* getImplementation() const { return m_impl; }
    hkDataClassImpl* m_impl;   // 0x0
};
struct StructArrayImplementation : public hkDataArrayImpl
{
    struct MemberData;
    // Havok/common/serialize/data/dict/hkdataobjectdict.cpp:2192  (size 0x10)
    struct MemberData
    {
        __declspec(align(8)) unsigned char m_memberName[0x8];   // 0x0: unnamed type in the PDB (no record); its bytes up to the next field
        hkDataArrayImpl* m_values;   // 0x8
    };
    // virtual list not emitted: base hkDataArrayImpl: slot 1 (+0x8) holds _purecall, not a hkDataArrayImpl member (folded code or pure virtual)
    void removeMember(InternedString s);   // callee 0x1417d6000
    hkArrayBase<StructArrayImplementation::MemberData> m_memberData;   // 0x10
    hkRefPtr<hkDataClassDict const > m_class;   // 0x20
    hkTypeManager::Type* m_type;   // 0x28
    int m_size;   // 0x30
    hkDataWorldDict* m_world;   // 0x38
};
extern "C" char * hkString_strDup(char const * src);   // hkString::strDup (its decorated name ?strDup@hkString@@YAPEADPEBD@Z is not in the checker's symbol map, so the call binds by address)
extern "C" int hkSerializeMultiMap_getFirstIndex_hkDataObjectDict(const hkSerializeMultiMap<hkDataClassDict * ,hkDataObjectDict * ,hkPointerMap<hkDataClassDict * ,int,hkContainerHeapAllocator> >* self, hkDataClassDict * k);
extern "C" int hkSerializeMultiMap_getFirstIndex_hkDataClassDict_hkPointerMap(const hkSerializeMultiMap<hkDataClassDict * ,hkDataClassDict * ,hkPointerMap<hkDataClassDict * ,int,hkContainerHeapAllocator> >* self, hkDataClassDict * k);

void hkDataWorldDict::removeClassMember(hkDataClass& klass, const char* name)
{
    hkDataClassDict* c = static_cast<hkDataClassDict*>(klass.getImplementation());
    InternedString internedName = m_tracker->intern(name);
    hkArray<hkDataObjectImpl*, hkContainerTempAllocator> objs;
    // getTrackedObjects(klass.getName(), true, false, objs) with findTrackedObjectsByBase expanded one level
    const char* className = klass.getName();
    ObjectTracker* t = m_tracker;
    objs.clear();
    hkDataClassDict* k = t->findTrackedClass(className);
    if (k)
    {
        for (int i = hkSerializeMultiMap_getFirstIndex_hkDataObjectDict(&t->m_objectsFromClass, k); i != -1; i = t->m_objectsFromClass.m_valueChain[i].m_next)
        {
            objs.pushBack(t->m_objectsFromClass.m_valueChain[i].m_value);
        }
        for (int i = hkSerializeMultiMap_getFirstIndex_hkDataClassDict_hkPointerMap(&t->m_derivedFromParent, k); i != -1; i = t->m_derivedFromParent.m_valueChain[i].m_next)
        {
            t->findTrackedObjectsByBase(t->m_derivedFromParent.m_valueChain[i].m_value->getName(), 1, 0, objs);
        }
    }
    for (int index = 0; index < objs.getSize(); ++index)
    {
        static_cast<hkDataObjectDict*>(objs[index])->removeMember(internedName, false);
    }
    hkArray<hkDataArrayImpl*, hkContainerTempAllocator> arrays;
    m_tracker->getTrackedStructArrays(c, true, arrays);
    for (int i = 0; i < arrays.getSize(); ++i)
    {
        static_cast<StructArrayImplementation*>(arrays[i])->removeMember(internedName);
    }
    c->removeMember(internedName);
}
}   // namespace ns_hkDataWorldDict_removeClassMember
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1417cbf90  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:2779
namespace ns_hkDataWorldDict_ObjectTracker_ctor {
template<class Ops,class Allocator> class hkCachedHashMap {
public:
    struct Elem;
    Elem* m_elem;
    int m_numElems;
    int m_hashMod;
    Ops m_ops;
    hkCachedHashMap(Ops operations);
};
template<class V,class Allocator=hkContainerHeapAllocator> class hkStringMap:public hkCachedHashMap<hkStringMapOperations,Allocator> {
public:
    hkStringMap():hkCachedHashMap<hkStringMapOperations,Allocator>(hkStringMapOperations()) {}
};
template<class K,class V,class Map=hkPointerMap<K,int> > class hkSerializeMultiMap {
public:
    struct Value { V m_value; int m_next; };
    hkArray<Value> m_valueChain;
    Map m_indexMap;
    int m_freeChainStart;
    hkSerializeMultiMap():m_freeChainStart(-1) {}
};
class hkDataClassDict;
class InternedStringRefCounted;
class hkDataWorldDict {
public:
    class ObjectTracker {
    public:
        hkMemoryAllocator* m_allocator;
        hkStringMap<hkDataClassDict*> m_classes;
        hkSerializeMultiMap<hkDataClassDict*,hkDataClassDict*> m_derivedFromParent;
        hkDataObjectDict* m_topLevelObject;
        hkSerializeMultiMap<hkDataClassDict*,hkDataObjectDict*> m_objectsFromClass;
        hkStringMap<char*> m_interns;
        hkStringMap<InternedStringRefCounted*> m_internedClassNames;
        hkPointerMap<hkDataClassDict*,hkPointerMap<hkDataArrayImpl*,int>*> m_arraysFromClass;
        ObjectTracker(hkMemoryAllocator* allocator);
    };
};
// src: PC_PDB_2019 0x1417cbf90
hkDataWorldDict::ObjectTracker::ObjectTracker(hkMemoryAllocator* mall)
    :m_allocator(mall),m_topLevelObject(0) {}
}   // namespace ns_hkDataWorldDict_ObjectTracker_ctor

// @f4 0x1417cc040  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:2784
namespace ns_hkDataWorldDict_ObjectTracker_dtor {
// src: PC_PDB_2019 0x1417cc040
// Written after the Havok 2013.2.0 SDK source (Common/Serialize/Data/Dict/hkDataObjectDict.cpp) and the
// Havok 2014.1.0 SDK headers for the container, memory and ref-counted layouts.

class hkDataObjectDict;
class hkDataObjectImpl;
class hkDataClassImpl;
class hkDataClassDict;
class hkDataWorld;

// hkCachedHashMap.h (the shared map names the out-of-line members)
template <typename MapOps, typename MapAlloc>
class hkCachedHashMap
{
public:
	typedef class Dummy* Iterator;

	~hkCachedHashMap();

	Iterator getIterator() const;
	hkBool isValid(Iterator i) const;
	hkUlong getValue(Iterator i) const;
	Iterator getNext(Iterator i) const;

	int getSize() const { return m_numElems; }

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
	MapOps m_ops;
};

// hkStringMap.h
template <typename StoredData, typename MapAlloc = hkContainerHeapAllocator>
class hkStringMap
{
public:
	typedef typename hkCachedHashMap<hkStringMapOperations, MapAlloc>::Iterator Iterator;

	Iterator getIterator() const { return m_map.getIterator(); }
	hkBool isValid(Iterator i) const { return m_map.isValid(i); }
	StoredData getValue(Iterator i) const { return (StoredData)m_map.getValue(i); }
	Iterator getNext(Iterator i) const { return m_map.getNext(i); }
	int getSize() const { return m_map.getSize(); }

private:
	hkCachedHashMap<hkStringMapOperations, MapAlloc> m_map;
};

// hkSerializeMultiMap.h
template <typename KeyType, typename ItemType, typename IndexMapType = hkPointerMap<KeyType, int> >
class hkSerializeMultiMap
{
public:
	struct Value
	{
		ItemType value;
		int next;
	};

	void clear();
	int getFirstIndex(KeyType k) const;
	const ItemType& getValue(int i) const { return m_valueChain[i].value; }
	int getNextIndex(int i) const { return m_valueChain[i].next; }
	void removeKey(KeyType k);

	hkArray<Value> m_valueChain;
	IndexMapType m_indexMap;
	int m_freeChainStart;
};

// hkLocalArray.h
template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
	hkLocalArray(int capacity)
		: m_initialCapacity(capacity)
	{
		this->m_data = (capacity ? hkAllocateStack<T>(capacity) : (T*)0);
		this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
		m_localMemory = this->m_data;
	}

	bool wasReallocated() const { return m_localMemory != this->m_data; }

	~hkLocalArray()
	{
		if (!wasReallocated())
		{
			hkArray<T>::clear();
		}
		hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
	}

	T* m_localMemory;
	int m_initialCapacity;
};

// hkDataObjectImpl.h
class hkDataRefCounted
{
public:
	virtual ~hkDataRefCounted();

	void removeReference() const
	{
		if (--m_count == 0)
		{
			delete this;
		}
	}

	int getExternalReferenceCount() const { return m_memSizeAndExternalCount & 0xFFFF; }

	mutable hkUint32 m_memSizeAndExternalCount;
	mutable hkInt32 m_count;
};

class hkDataClassImpl : public hkDataRefCounted
{
public:
	virtual const hkDataWorld* getWorld() const = 0;
	virtual const char* getName() const = 0;
};

class hkDataObjectImpl : public hkDataRefCounted
{
public:
	virtual hkUint64 getHandle() const = 0;
	virtual const hkDataClassImpl* getClass() const = 0;
};

class hkDataObjectDict : public hkDataObjectImpl
{
public:
	void selfDestruct();
};

class hkDataClassDict : public hkDataClassImpl
{
};

namespace
{
	class InternedStringRefCounted : public hkReferencedObject
	{
	public:
		const char* m_cachedString;
	};
}

class hkDataWorldDict
{
public:
	class ObjectTracker
	{
	public:
		~ObjectTracker();

	private:
		typedef hkPointerMap<hkDataArrayImpl*, int, hkContainerHeapAllocator> ArrayMap;
		typedef hkPointerMap<hkDataClassDict*, ArrayMap*, hkContainerHeapAllocator> ClassToArraysMap;

		hkMemoryAllocator* m_allocator;
		hkStringMap<hkDataClassDict*> m_classes;
		hkSerializeMultiMap<hkDataClassDict*, hkDataClassDict*, hkPointerMap<hkDataClassDict*, int, hkContainerHeapAllocator> > m_derivedFromParent;
		hkDataObjectDict* m_topLevelObject;
		hkSerializeMultiMap<hkDataClassDict*, hkDataObjectDict*, hkPointerMap<hkDataClassDict*, int, hkContainerHeapAllocator> > m_objectsFromClass;
		hkStringMap<char*> m_interns;
		hkStringMap<InternedStringRefCounted*> m_internedClassNames;
		ClassToArraysMap m_arraysFromClass;
	};
};

// hkSerializeMultiMap<hkDataClassDict*, hkDataObjectDict*>::getFirstIndex (the shared map has no name at this address).
int hkSerializeMultiMap_getFirstIndex_hkDataObjectDict(const hkSerializeMultiMap<hkDataClassDict*, hkDataObjectDict*, hkPointerMap<hkDataClassDict*, int, hkContainerHeapAllocator> >* map, hkDataClassDict* k);

// hkError::messageWarning (the shared map has no name at this address).
int hkError_messageWarning(int id, const char* text, const char* file, int line);

// hkString::strFree (the shared map has no name at this address).
void hkString_strFree(char* s);

hkDataWorldDict::ObjectTracker::~ObjectTracker()
{
	hkLocalArray<hkDataObjectDict*> objs(m_objectsFromClass.m_valueChain.getSize());
	hkLocalArray<hkDataClassDict*> classes(m_classes.getSize());
	m_derivedFromParent.clear();
	m_topLevelObject = 0;

	for (hkStringMap<hkDataClassDict*>::Iterator it = m_classes.getIterator(); m_classes.isValid(it); it = m_classes.getNext(it))
	{
		hkDataClassDict* c = m_classes.getValue(it);
		classes.pushBackUnchecked(c);
		int i = hkSerializeMultiMap_getFirstIndex_hkDataObjectDict(&m_objectsFromClass, c);
		if (i != -1)
		{
			for (; i != -1; i = m_objectsFromClass.getNextIndex(i))
			{
				hkDataObjectDict* obj = m_objectsFromClass.getValue(i);
				objs.pushBack(obj);
			}
			m_objectsFromClass.removeKey(c);
		}
	}
	for (int i = 0; i < objs.getSize(); ++i)
	{
		hkDataObjectDict* obj = objs[i];

		if (obj->getExternalReferenceCount() > 0)
		{
			char assertBuf[512];
			hkErrStream ostr(assertBuf, sizeof(assertBuf));
			ostr << "The object of class " << obj->getClass()->getName() << " is about to be removed and all references to it will be invalid.\nHowever, the object is referenced (" << obj->getExternalReferenceCount() << ") from outside the world and it will lead to unexpected behavior or crash.";
			hkError_messageWarning(0x760d3795, assertBuf, "Data\\Dict\\hkDataObjectDict.cpp", 0xafd);
		}

		obj->selfDestruct();
	}
	for (int i = 0; i < objs.getSize(); ++i)
	{
		objs[i]->removeReference();
	}

	for (int i = 0; i < classes.getSize(); ++i)
	{
		classes[i]->removeReference();
	}

	for (hkStringMap<InternedStringRefCounted*>::Iterator it = m_internedClassNames.getIterator(); m_internedClassNames.isValid(it); it = m_internedClassNames.getNext(it))
	{
		m_internedClassNames.getValue(it)->removeReference();
	}

	for (hkStringMap<char*>::Iterator it = m_interns.getIterator(); m_interns.isValid(it); it = m_interns.getNext(it))
	{
		hkString_strFree(m_interns.getValue(it));
	}

	{
		ClassToArraysMap::Iterator iter = m_arraysFromClass.getIterator();
		for (; m_arraysFromClass.isValid(iter); iter = m_arraysFromClass.getNext(iter))
		{
			ArrayMap* map = m_arraysFromClass.getValue(iter);
			delete map;
		}
	}
}
}   // namespace ns_hkDataWorldDict_ObjectTracker_dtor

// @f4 0x1417cd830  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:2595
namespace ns_StructArrayImplementation_ctor {
class hkDataWorldDict;

struct hkTypeManager
{
    struct Type;
};

struct LocalMemberInfo
{
    char pad[0x20];
};

class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted() throw() {}

    uint16_t m_referenceCount;          // 0x08
    uint16_t m_memSizeAndFlags;         // 0x0A
    int m_pad;                          // 0x0C
};

class hkDataArrayImpl : public hkDataRefCounted
{
public:
    hkDataArrayImpl() throw()
    {
        m_pad = 0;
        m_referenceCount = 0;
        m_memSizeAndFlags = 0xFFFF;
    }
};

template <class T>
struct hkArrayBase
{
    enum { DONT_DEALLOCATE_FLAG = 0x80000000 };
    hkArrayBase() throw() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
    T* m_data;                          // 0x00
    int m_size;                         // 0x08
    int m_capacityAndFlags;             // 0x0C
};

class hkDataClassImpl
{
public:
    virtual void Slot00();
    virtual void getWorld();
    virtual void getName();
    virtual void getVersion();
    virtual void getParent();
    virtual void isSuperClass();
    virtual void getNumDeclaredMembers();
    virtual void getDeclaredMemberInfo();
    virtual void getDeclaredMemberIndexByName();
    virtual int getNumMembers() const;     // 0x48
    int pad08;
    mutable int m_referenceCount;          // 0x0C
};

class hkDataClassDict : public hkDataClassImpl
{
public:
    struct MemberInfo : LocalMemberInfo {};

    const MemberInfo& getMemberInfo(int index) const
    {
        int local = index - getNumMembers();
        const hkDataClassDict* c = this;
        do
        {
            local += c->m_memberInfo.m_size;
            if (local >= 0)
                return c->m_memberInfo.m_data[local];
            c = c->m_parent;
        } while (c);
        return m_memberInfo.m_data[-1];
    }

    char pad010[0x28 - 0x10];
    hkDataClassDict* m_parent;                     // 0x28
    char pad030[0x40 - 0x30];
    hkArrayBase<MemberInfo> m_memberInfo;          // 0x40
};

template <class T>
class hkRefPtr
{
public:
    hkRefPtr(T* p)
    {
        if (p)
            ++p->m_referenceCount;
        m_pntr = p;
    }
    T* m_pntr;
};

class StructArrayImplementation : public hkDataArrayImpl
{
public:
    StructArrayImplementation(hkDataWorldDict* world, hkTypeManager::Type* type, const hkDataClassDict* klass, int size);
    virtual ~StructArrayImplementation() throw();
    int _addMember(const hkDataClassDict::MemberInfo& info, int size);

    hkArrayBase<char[0x20]> m_memberData;       // 0x10
    hkRefPtr<const hkDataClassDict> m_class;    // 0x20
    hkTypeManager::Type* m_type;                // 0x28
    int m_size;                                 // 0x30
    hkDataWorldDict* m_world;                   // 0x38
};

class hkDataWorldDict
{
public:
    class ObjectTracker
    {
    public:
        void trackStructArray(hkDataArrayImpl* array);
    };

    char pad00[0x10];
    ObjectTracker* m_tracker;           // 0x10
};

// src: PC_PDB_2019 0x1417cd830
StructArrayImplementation::StructArrayImplementation(hkDataWorldDict* world, hkTypeManager::Type* type, const hkDataClassDict* klass, int size)
    : m_class(klass), m_type(type), m_size(size), m_world(world)
{
    for (int i = 0; i < m_class.m_pntr->getNumMembers(); i++)
        _addMember(m_class.m_pntr->getMemberInfo(i), m_size);
    m_world->m_tracker->trackStructArray(this);
}
}   // namespace ns_StructArrayImplementation_ctor

// @f4 0x1417cdbf0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1287
namespace ns_BasicArrayImplementation_float_dtor {


struct hkDataWorldNative
{
	uint8_t            unk00[0x18];
	hkMemoryAllocator* m_allocator;  // 18
};

class hkDataRefCounted  // src: RTTI
{
public:
	virtual ~hkDataRefCounted() {}

	uint32_t m_count;  // 08
	uint32_t pad0C;    // 0C
};

class hkDataArrayImpl : public hkDataRefCounted  // src: RTTI
{
};

template <class T>
class BasicArrayImplementation : public hkDataArrayImpl  // src: RTTI
{
public:
	virtual ~BasicArrayImplementation();

	hkArrayBase<T>     m_data;   // 10
	hkDataWorldNative* m_world;  // 20
};

// src: RTTI (BasicArrayImplementation<float>) - destructor
template <>
BasicArrayImplementation<float>::~BasicArrayImplementation()
{
	m_data._clearAndDeallocate(*m_world->m_allocator);
}
}   // namespace ns_BasicArrayImplementation_float_dtor

// @f4 0x1417cdc50  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1287
namespace ns_BasicArrayImplementation_char_dtor {

struct hkDataWorld {
    uint8_t unk_00[0x18];
    hkMemoryAllocator* allocator;
};

template <typename T>
struct hkArrayBase {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    void clearAndDeallocate(hkMemoryAllocator& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * sizeof(T));
        }
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }
};

class hkDataRefCounted {
public:
    virtual ~hkDataRefCounted() {}
    uint8_t unk_08[0x08];
};

// src: RTTI
template <typename T>
class BasicArrayImplementation : public hkDataRefCounted {
public:
    virtual ~BasicArrayImplementation();

    hkArrayBase<T> m_array;
    hkDataWorld* m_world;
};

template <>
BasicArrayImplementation<char*>::~BasicArrayImplementation() {
    m_array.clearAndDeallocate(*m_world->allocator);
}
}   // namespace ns_BasicArrayImplementation_char_dtor

// @f4 0x1417ce150  Havok/common/base/container/localarray/hklocalarray.h:54
namespace ns_hkLocalArray_hkDataClassDict_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);
    // hkLifoAllocator::slowBlockFree  // src: modding community (Buffout 4 PDB)
    void slowBlockFree(void* block, int numBytes);

    // Takes a block from the top of the current slab, or asks for a new slab.  src: reasoned
    void* blockAlloc(int numBytes)
    {
        void* block = current;
        char* end = static_cast<char*>(block) + numBytes;
        if (numBytes <= slabSize && end <= slabEnd) {
            current = end;
            return block;
        }
        return hkLifoAllocator_allocateFromNewSlab(numBytes);
    }

    // Frees a block; the top block of the current slab just moves the top back.  src: reasoned
    void blockFree(void* block, int numBytes)
    {
        int alignedBytes = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + alignedBytes == current && firstNonLifoEnd != block) {
            current = block;
        } else {
            slowBlockFree(block, alignedBytes);
        }
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
    void* firstNonLifoEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;

inline hkLifoAllocator& hkStackAllocator()
{
    return *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
}

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
T* hkAllocateStack(int numElements, const char* what);

template <class T>
inline T* hkAllocateStackInline(int numElements)
{
    hkLifoAllocator& allocator = hkStackAllocator();
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return allocator.blockAlloc(numBytes);
}

// Frees numElements Ts taken from the thread's Havok stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
inline void hkDeallocateStackInline(T* elements, int numElements)
{
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    hkStackAllocator().blockFree(elements, numBytes);
}

// src: RTTI (class key)
class hkDataClassDict;

// Havok's heap allocator for containers.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (bufFree is slot 4)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& numBytes);
    virtual void bufFree(void* buffer, int numBytes);
};

// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator ~hkArray frees through)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;



// An hkArray whose first block comes from the thread's stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
class hkLocalArray : public hkArray<T> {
public:
    ~hkLocalArray();

    T* m_localMemory;
    int m_initialCapacity;
};

// Frees the stack block (and the heap block, if the array grew past it).  src: modding community (Buffout 4 PDB)
template <>
hkLocalArray<hkDataClassDict*>::~hkLocalArray()
{
    if (m_localMemory == m_data) {
        m_size = 0;
    }
    hkDeallocateStackInline(m_localMemory, m_initialCapacity);
}
}   // namespace ns_hkLocalArray_hkDataClassDict_dtor

// @f4 0x1417ce210  Havok/common/base/container/localarray/hklocalarray.h:54
namespace ns_hkLocalArray_hkDataObjectDict_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);
    // hkLifoAllocator::slowBlockFree  // src: modding community (Buffout 4 PDB)
    void slowBlockFree(void* block, int numBytes);

    // Takes a block from the top of the current slab, or asks for a new slab.  src: reasoned
    void* blockAlloc(int numBytes)
    {
        void* block = current;
        char* end = static_cast<char*>(block) + numBytes;
        if (numBytes <= slabSize && end <= slabEnd) {
            current = end;
            return block;
        }
        return hkLifoAllocator_allocateFromNewSlab(numBytes);
    }

    // Frees a block; the top block of the current slab just moves the top back.  src: reasoned
    void blockFree(void* block, int numBytes)
    {
        int alignedBytes = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + alignedBytes == current && firstNonLifoEnd != block) {
            current = block;
        } else {
            slowBlockFree(block, alignedBytes);
        }
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
    void* firstNonLifoEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;

inline hkLifoAllocator& hkStackAllocator()
{
    return *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
}

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
T* hkAllocateStack(int numElements, const char* what);

template <class T>
inline T* hkAllocateStackInline(int numElements)
{
    hkLifoAllocator& allocator = hkStackAllocator();
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return allocator.blockAlloc(numBytes);
}

// Frees numElements Ts taken from the thread's Havok stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
inline void hkDeallocateStackInline(T* elements, int numElements)
{
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    hkStackAllocator().blockFree(elements, numBytes);
}

// src: RTTI (class key)

// Havok's heap allocator for containers.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (bufFree is slot 4)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& numBytes);
    virtual void bufFree(void* buffer, int numBytes);
};

// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator ~hkArray frees through)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;



// An hkArray whose first block comes from the thread's stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
class hkLocalArray : public hkArray<T> {
public:
    ~hkLocalArray();

    T* m_localMemory;
    int m_initialCapacity;
};

// Frees the stack block (and the heap block, if the array grew past it).  src: modding community (Buffout 4 PDB)
template <>
hkLocalArray<hkDataObjectDict*>::~hkLocalArray()
{
    if (m_localMemory == m_data) {
        m_size = 0;
    }
    hkDeallocateStackInline(m_localMemory, m_initialCapacity);
}
}   // namespace ns_hkLocalArray_hkDataObjectDict_dtor

// @f4 0x1417ce490
namespace ns_hkSerializeMultiMap_dtor_hkDataObjectDict {
// Havok serialization: the destructor of a multi-map from class dictionaries to object dictionaries. Its index map
// gives its storage back and is destroyed, then its value chain array frees its buffer through the container heap
// allocator and is left empty.
// Written after the Havok 2014.1.0 SDK headers (src: Havok 2014.1.0 SDK, hkSerializeMultiMap.h, hkPointerMap.h,
// hkMap.h, hkArray.h/.inl, hkContainerAllocators.h, hkMemoryAllocator.h); the instance and the allocator global's
// name from the PDB (src: PDB 1.10.155). The map base's member and destructor keep their placeholders (in comments);
// the global keeps its placeholder.

typedef uint64_t hkUint64;   // src: Havok 2014.1.0 SDK, hkBaseTypes.h

// src: Havok 2014.1.0 SDK, hkMemoryAllocator.h (the first slots)
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
    virtual void* bufAlloc(int& reqNumBytesInOut) = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

// src: Havok 2014.1.0 SDK, hkContainerAllocators.h
struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
        virtual void* blockAlloc(int numBytes);
        virtual void blockFree(void* p, int numBytes);
        virtual void* bufAlloc(int& reqNumBytesInOut);
        virtual void bufFree(void* p, int numBytes);
    };

    hkMemoryAllocator& get(const void*);
};

extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc (src: PDB 1.10.155)

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}




typedef hkMapBase<hkUint64, hkUint64> hkPointerMapStorageBase;

void hkMapBase_dtor_uint64(hkPointerMapStorageBase* map);   // hkMapBase's destructor (src: PDB 1.10.155)


// src: Havok 2014.1.0 SDK, hkPointerMap.h (pointer and int keys and values share 64-bit storage)
template <typename K, typename V, typename Allocator = hkContainerHeapAllocator>
class hkPointerMap
{
public:
    ~hkPointerMap() {}

    hkMap<hkUint64, hkUint64, Allocator> m_map;
};

class hkDataClassDict;    // src: RTTI
class hkDataObjectDict;   // src: RTTI

// src: Havok 2014.1.0 SDK, hkSerializeMultiMap.h
template <typename KEY, typename VALUE, typename INDEXMAPTYPE = hkPointerMap<KEY, int> >
class hkSerializeMultiMap
{
public:
    ~hkSerializeMultiMap();

    struct Value
    {
        VALUE value;
        int   next;
    };

    hkArray<Value> m_valueChain;
    INDEXMAPTYPE   m_indexMap;
    int            m_freeChainStart;
};

template <>
hkSerializeMultiMap<hkDataClassDict*, hkDataObjectDict*,
                    hkPointerMap<hkDataClassDict*, int, hkContainerHeapAllocator> >::~hkSerializeMultiMap()
{
}
}   // namespace ns_hkSerializeMultiMap_dtor_hkDataObjectDict

// @f4 0x1417cf3e0
namespace ns_BasicArrayImplementation_char_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;


struct hkMemoryRouter
{
    uint64_t unk00;
    uint64_t m_stack_m_impl;
    uint64_t unk10;
    uint64_t m_stack_m_cur;
    uint64_t m_stack_m_end;
    uint64_t m_stack_m_firstNonLifoEnd;
    uint64_t m_stack_m_cachedEmptySlab;
    uint64_t m_stack_m_slabAllocator;
    uint64_t m_stack_m_largeAllocator;
    uint64_t m_stack_m_internalAllocator;
    uint64_t m_temp;
    hkMemoryAllocator* heap;
};

class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted() {}

    void operator delete(void* p, size_t numBytes)
    {
        hkDataRefCounted* object = static_cast<hkDataRefCounted*>(p);
        int size = object->m_memSize == 0xffff ? (int)numBytes : object->m_memSize;
        hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        router->heap->blockFree(p, size);
    }

    uint16_t unk08;
    uint16_t m_memSize;
    int32_t m_count;
};


template <typename T>
struct hkArrayBase
{
    void _clearAndDeallocate(hkMemoryAllocator& allocator)
    {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0)
        {
            allocator.bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * sizeof(T));
        }
        m_data = 0;
        m_capacityAndFlags = (int)0x80000000;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T>
class BasicArrayImplementation : public hkDataRefCounted
{
public:
    virtual ~BasicArrayImplementation()
    {
        m_array._clearAndDeallocate(*m_world->m_allocator);
    }

    hkArrayBase<T> m_array;
    hkDataWorldDict* m_world;
    uint64_t m_stack_m_firstNonLifoEnd;
};

template class BasicArrayImplementation<char*>;

}   // namespace ns_BasicArrayImplementation_char_scalar_deleting_dtor

// @f4 0x1417d0070  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:2246
namespace ns_StructArrayImplementation_addMember_hkDataClassDict {
class hkDataWorld;
class hkDataWorldDict;
class hkDataClassImpl;
class hkDataArrayImpl;
class hkDataObjectImpl;
class hkDataObject;
class hkDataClass;

// src: PC_PDB_2019 type symbols and member dispatch.
class hkTypeManager
{
public:
    enum SubType
    {
        SUB_TYPE_VOID = 1,
        SUB_TYPE_BYTE = 2,
        SUB_TYPE_REAL = 3,
        SUB_TYPE_INT = 4,
        SUB_TYPE_CSTRING = 5,
        SUB_TYPE_CLASS = 6,
        SUB_TYPE_TUPLE = 9
    };

    struct Type
    {
        SubType m_subType;
        Type* m_parent;

        Type* findTerminal();
    };
};

const char* hkTypeManager_Type_getTypeName(const hkTypeManager::Type* type);

// src: PC_PDB_2019 reference-counted data implementation symbols.
class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted();

    void addReference() const { ++m_refCount; }

    void addExternalReference() const
    {
        ++m_externalRefCount;
        addReference();
    }

    void removeReference() const
    {
        if (--m_refCount == 0)
            delete this;
    }

    void removeExternalReference() const
    {
        --m_externalRefCount;
        removeReference();
    }

private:
    mutable unsigned short m_externalRefCount;
    mutable int m_refCount;
};

class hkDataObjectImpl : public hkDataRefCounted
{
};

// src: PC_PDB_2019 array implementation symbols.
class hkDataArrayImpl : public hkDataRefCounted
{
public:
    virtual hkTypeManager::Type* getType() const = 0;
    virtual const hkDataClassImpl* getClass() const = 0;
    virtual int getSize() const = 0;
    virtual void setSize(int size) = 0;
    virtual void reserve(int size) = 0;
    virtual void clear() = 0;
    virtual hkDataArrayImpl* swizzleObjectMember(const char* name) const = 0;
    virtual hkDataArrayImpl* asArray(int index) const;
    virtual void setArray(int index, hkDataArrayImpl* array) = 0;
    virtual int getUnderlyingIntegerSize() const;
    virtual const float* asVec(int index) const;
    virtual void setVec(int index, const float* value);
    virtual const char* asString(int index) const;
    virtual void setString(int index, const char* value);
    virtual float asReal(int index) const;
    virtual void setReal(int index, float value);
    virtual int asInt(int index) const;
    virtual void setInt(int index, int value);
    virtual hkInt64 asInt64(int index) const;
    virtual void setInt64(int index, hkInt64 value);
    virtual hkDataObjectImpl* asObject(int index) const;
    virtual void setObject(int index, hkDataObjectImpl* value);
};

// src: Reasoned names for the data handles and their ownership.
class hkDataClass
{
public:
    explicit hkDataClass(const hkDataClassImpl* impl) : m_impl(impl) {}

private:
    const hkDataClassImpl* m_impl;
};

class hkDataObject
{
public:
    explicit hkDataObject(hkDataObjectImpl* impl) : m_impl(impl)
    {
        if (m_impl)
            m_impl->addExternalReference();
    }

    ~hkDataObject()
    {
        if (m_impl)
            m_impl->removeExternalReference();
    }

    hkDataObjectImpl* getImplementation() const { return m_impl; }

private:
    hkDataObjectImpl* m_impl;
};

template <typename Operations, typename Allocator>
class hkCachedHashMap
{
public:
    hkUlong getWithDefault(hkUlong key, hkUlong defaultValue) const;
};

// src: Reasoned layout from class lookup and allocation.
struct ObjectTracker
{
    hkUlong m_worldId;
    hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_classes;

    hkDataClassImpl* findClass(const char* name) const
    {
        return name ? reinterpret_cast<hkDataClassImpl*>(
                          m_classes.getWithDefault(reinterpret_cast<hkUlong>(name), 0))
                    : 0;
    }
};

class hkDataWorld
{
public:
    virtual ~hkDataWorld();
    virtual int getType() const = 0;
    virtual hkDataObject getContents() const = 0;
    virtual hkDataClassImpl* newClass(const void* info) = 0;
    virtual hkDataArrayImpl* newArray(hkDataObject& object, const void* member,
                                      const void* info) const = 0;
    virtual hkDataObjectImpl* newObject(const hkDataClass& klass, bool createdDuringPatching) const = 0;
};

class hkDataWorldDict : public hkDataWorld
{
public:
    hkTypeManager* m_typeManager;
    ObjectTracker* m_tracker;
    hkMemoryAllocator* m_allocator;

    hkDataClassImpl* findClass(const char* name) const { return m_tracker->findClass(name); }
};

class hkDataClassImpl : public hkDataRefCounted
{
public:
    virtual const hkDataWorldDict* getWorld() const = 0;
};

// src: PC_PDB_2019 member information layout.
class hkDataClassDict : public hkDataClassImpl
{
public:
    struct MemberInfo
    {
        const char* m_name;
        hkUint64 m_default;
        hkTypeManager::Type* m_type;
        const void* m_valuePtr;
    };

    const hkDataWorldDict* m_world;
};

hkDataArrayImpl* hkDataArrayDict_create(hkDataWorldDict* world, hkTypeManager::Type* type, int tupleSize);

// src: PC_PDB_2019 array implementation layout.
struct StructArrayImplementation : public hkDataArrayImpl
{
    struct MemberData
    {
        MemberData() : m_name(0) {}

        const char* m_name;
        hkDataArrayImpl* m_array;
    };

    hkArrayBase<MemberData> m_memberData;
    hkRefPtr<const hkDataClassDict> m_class;
    hkTypeManager::Type* m_type;
    int m_size;
    hkDataWorldDict* m_world;

    int _addMember(const hkDataClassDict::MemberInfo& mi, int size);
};

// src: PC_PDB_2019 0x1417d0070
int StructArrayImplementation::_addMember(const hkDataClassDict::MemberInfo& mi, int size)
{
    if (mi.m_type->m_subType == hkTypeManager::SUB_TYPE_VOID)
        return -1;

    MemberData& member = m_memberData._expandOne(*m_world->m_allocator);
    member.m_name = mi.m_name;
    hkTypeManager::Type* type = mi.m_type;
    hkTypeManager::Type* terminal = type->findTerminal();
    if (terminal->m_subType == hkTypeManager::SUB_TYPE_CLASS)
        hkTypeManager_Type_getTypeName(terminal);

    member.m_array = hkDataArrayDict_create(m_world, type, 0);
    member.m_array->addReference();
    member.m_array->setSize(size);

    if (mi.m_valuePtr || type->m_subType == hkTypeManager::SUB_TYPE_CLASS)
    {
        for (int i = 0; i < size; ++i)
        {
            if (type->m_subType == hkTypeManager::SUB_TYPE_BYTE ||
                type->m_subType == hkTypeManager::SUB_TYPE_INT)
            {
                member.m_array->setInt64(i, *static_cast<const hkInt64*>(mi.m_valuePtr));
            }
            else if (type->m_subType == hkTypeManager::SUB_TYPE_REAL)
            {
                member.m_array->setReal(i, *static_cast<const float*>(mi.m_valuePtr));
            }
            else if (type->m_subType == hkTypeManager::SUB_TYPE_TUPLE)
            {
                if (type->m_parent->m_subType == hkTypeManager::SUB_TYPE_REAL)
                    member.m_array->setVec(i, static_cast<const float*>(mi.m_valuePtr));
            }
            else if (type->m_subType == hkTypeManager::SUB_TYPE_CLASS)
            {
                hkDataClass klass(m_class->getWorld()->findClass(hkTypeManager_Type_getTypeName(type)));
                hkDataObject object(m_class->m_world->newObject(klass, false));
                member.m_array->setObject(i, object.getImplementation());
            }
            else if (type->m_subType == hkTypeManager::SUB_TYPE_CSTRING)
            {
                member.m_array->setString(i, static_cast<const char*>(mi.m_valuePtr));
            }
        }
    }

    return m_memberData.getSize() - 1;
}
}   // namespace ns_StructArrayImplementation_addMember_hkDataClassDict

// @f4 0x1417d1060  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1507

// hkError::messageAssert (PC_PDB_2019 0x1416ddfb0; the symbol map has no name for it, so it is called by its address name)
int hkError_messageWarning(int id, const char* description, const char* file, int line);




// src: PC_PDB_2019 (VariableIntArrayImplementation)
struct VariableIntArrayImplementation : public hkDataArrayImpl
{
    hkDataWorldDict* m_world;           // 10
    int m_arrayType;                    // 18
    hkArrayBase<int> m_int32Array;      // 20
    hkArrayBase<__int64> m_int64Array;  // 30
    hkBool m_assigned;                  // 40

    void _reallocateArray();
};

// src: PC_PDB_2019 0x1417d1060
void VariableIntArrayImplementation::_reallocateArray()
{
    if (m_assigned)
    {
        char assertBuf[512];
        hkErrStream ostr(assertBuf, 512);
        ostr << "Converting DataObjectArray from 32-bit to 64-bit. If this is intended, always use 64-bit values";
        hkError_messageWarning(0x3599e1ed, assertBuf, "Data\\Dict\\hkDataObjectDict.cpp", 1511);
    }

    const hkArrayBase<int>& int32Array = m_int32Array;
    const int size = int32Array.getSize();
    m_int64Array._reserve(*m_world->m_allocator, size);
    m_int64Array.setSizeUnchecked(size);

    for (int i = 0; i < m_int32Array.getSize(); i++)
    {
        m_int64Array[i] = m_int32Array[i];
    }

    m_int32Array._clearAndDeallocate(*m_world->m_allocator);
    m_arrayType = 1;
}
