// Functions of Havok/common/serialize/version/hkVersionPatchManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <windows.h>
#include "havok_base.h"
#include <cstdint>
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/ValueBuffer.h"
#include "shared/hkObj.h"
#include "shared/hkStringMapOperations.h"
#include "shared/hkDataObject_Handle.h"
#include "shared/hkDataObject.h"
#include "types/hkDataObjectImpl.h"
#include "types/hkDataArrayImpl.h"
#include "types/hkDataClassImpl.h"
#include "types/hkTypeManager.h"
#include "types/hkDataClass_MemberInfo.h"
#include "types/hkClassNameRegistry.h"
#include "types/hkDataWorld.h"
#include "shared/hkDataClass.h"
#include "shared/hkCachedHashMap.h"
#include "types/UidItem.h"

// @f4 0x1417f4f70  Havok/common/serialize/version/hkVersionPatchManager.cpp:209
namespace ns_hkVersionPatchManager_dtor {
struct Object2;
struct hkMemoryAllocator;
struct Object4;

struct Object2
{
    uint8_t pad0[0x58];
    hkMemoryAllocator* m58;
};

struct hkMemoryAllocator
{
    virtual void vf0() throw();
    virtual void blockAlloc() throw();
    virtual void blockFree(void*, int) throw();
};

struct Object4
{
    virtual void vf0() throw();
    virtual void blockAlloc() throw();
    virtual void blockFree() throw();
    virtual void bufAlloc() throw();
    virtual void bufFree(void*, int) throw();
};

extern int hkMemoryRouter_s_memoryRouter;
extern uint8_t hkBaseObject_vftable[];
extern uint8_t hkVersionPatchManager_vftable[];
extern uint8_t hkContainerHeapAllocator_s_alloc[];
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void*) throw();
void hkMapBase_dtor_uint64(void*) throw();
void hkMapBase_clearAndDeallocate_uint64(void*, void*) throw();
void hkVersionPatchManager_UidFromClassVersion_dtor(void*) throw();
extern "C" __declspec(dllimport) Object2* __stdcall TlsGetValue(int) throw();

struct hkBaseObject
{
    void* vtbl;
    uint64_t baseFields;

    ~hkBaseObject() throw()
    {
        vtbl = hkBaseObject_vftable;
    }
};

struct hkArray
{
    void* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray() throw()
    {
        int cap = m_capacityAndFlags;
        m_size = 0;
        if (cap >= 0)
        {
            ((Object4*)hkContainerHeapAllocator_s_alloc)->bufFree(m_data, (cap & 0x3fffffff) * 8);
        }
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }
};

struct hkMap
{
    uint8_t data[0x10];

    ~hkMap() throw()
    {
        hkMapBase_clearAndDeallocate_uint64(this, &hkContainerHeapAllocator_s_alloc);
        hkMapBase_dtor_uint64(this);
    }
};

struct hkCriticalSection
{
    uint8_t data[0x28];

    ~hkCriticalSection() throw()
    {
        DeleteCriticalSection(this);
    }
};

struct hkVersionPatchManager : public hkBaseObject
{
    void* m_uidFromClassVersion;
    hkArray m_patches;
    hkMap m_map;
    hkCriticalSection m_criticalSection;

    ~hkVersionPatchManager() throw();
};

hkVersionPatchManager::~hkVersionPatchManager() throw()
{
    vtbl = hkVersionPatchManager_vftable;
    void* value = m_uidFromClassVersion;
    if (value != 0)
    {
        hkVersionPatchManager_UidFromClassVersion_dtor(value);
        Object2* result2 = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        result2->m58->blockFree(value, 0x40);
    }
}
}   // namespace ns_hkVersionPatchManager_dtor

// @f4 0x1417f5170  Havok/common/serialize/version/hkVersionPatchManager.cpp:1236
namespace ns_hkVersionPatchManager_addPatch {
class hkMemoryAllocator;

// src: Havok (hkContainerHeapAllocator::s_alloc)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// src: Havok (hkArrayUtil::_reserveMore)
void hkArrayUtil_reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);


// src: PC_PDB_2019 (hkVersionPatchManager, reduced to the members used here)
class hkVersionPatchManager
{
public:
    struct PatchInfo;

    void addPatch(const PatchInfo* p);

    void* vtable;                                           // 00
    unsigned int m_memSizeAndRefCount;                      // 08
    void* m_uidFromClassVersion;                            // 10
    hkArray<const PatchInfo*> m_patchInfos;                 // 18
    hkMapBase<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64> > m_patchIndexFromUid;   // 28
};

// src: PC_PDB_2019 (isValidPatch)
unsigned int isValidPatch(const hkVersionPatchManager::PatchInfo* p);

// src: PC_PDB_2019 0x1417f5170
// Registers a patch and invalidates the uid lookup, which is rebuilt on demand.
void hkVersionPatchManager::addPatch(const PatchInfo* p)
{
    if (isValidPatch(p)) {
        m_patchInfos.pushBack(p);
        m_patchIndexFromUid.clear();
    }
}
}   // namespace ns_hkVersionPatchManager_addPatch

// @f4 0x1417f5f50  Havok/common/serialize/version/hkVersionPatchManager.cpp:1047
namespace ns_hkVersionPatchManager_applyPatchesDebug {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

void applyPatchesFinally(void*, void*, void*);

void* hkVersionPatchManager_applyPatchesDebug(Object* apArg1, void* apArg2, void* worldToUpdate)
{
    applyPatchesFinally(apArg2, worldToUpdate, &apArg1->m18);
    return apArg2;
}
}   // namespace ns_hkVersionPatchManager_applyPatchesDebug

// @f4 0x1417f5f90  Havok/common/serialize/version/hkVersionPatchManager.cpp:219
namespace ns_hkVersionPatchManager_getUid {
struct hkVersionPatchManager;

struct hkVersionPatchManager
{
    uint8_t pad0[0x10];
    void* m_uidFromClassVersion; // +0x10
    void getUid();
};

void hkVersionPatchManager_UidFromClassVersion_get(void*);

void hkVersionPatchManager::getUid()
{
    hkVersionPatchManager_UidFromClassVersion_get(m_uidFromClassVersion);
}
}   // namespace ns_hkVersionPatchManager_getUid

// @f4 0x1417f5fa0  Havok/common/serialize/version/hkVersionPatchManager.cpp:224
namespace ns_hkVersionPatchManager_getClassName {
struct hkVersionPatchManager;

struct hkVersionPatchManager
{
    uint8_t pad0[0x10];
    void* m_uidFromClassVersion; // +0x10
    void getClassName();
};

void hkVersionPatchManager_UidFromClassVersion_getName(void*);

void hkVersionPatchManager::getClassName()
{
    hkVersionPatchManager_UidFromClassVersion_getName(m_uidFromClassVersion);
}
}   // namespace ns_hkVersionPatchManager_getClassName

// @f4 0x1417f5fb0  Havok/common/serialize/version/hkVersionPatchManager.cpp:229
namespace ns_hkVersionPatchManager_getClassVersion {
struct hkVersionPatchManager;

struct hkVersionPatchManager
{
    uint8_t pad0[0x10];
    void* m_uidFromClassVersion; // +0x10
    void getClassVersion();
};

void hkVersionPatchManager_UidFromClassVersion_getVersion(void*);

void hkVersionPatchManager::getClassVersion()
{
    hkVersionPatchManager_UidFromClassVersion_getVersion(m_uidFromClassVersion);
}
}   // namespace ns_hkVersionPatchManager_getClassVersion

// @f4 0x1417f6150  Havok/common/serialize/version/hkVersionPatchManager.cpp:191
namespace ns_hkVersionPatchManager_clearProductPatches {
// src: PC_PDB_2019 0x1417f6150


template <class Operations, class Allocator>
class hkCachedHashMap
{
public:
    void* m_elem;
    int m_numElems;
    int m_hashMod;
    void* m_cachedIterator;

    hkCachedHashMap(Operations operations) throw();
    ~hkCachedHashMap();
};

class hkVersionPatchManager : public hkReferencedObject
{
public:
    struct PatchInfo
    {
        unsigned int m_version;   // +0x00
        char const* m_name;       // +0x08
    };

    class UidFromClassVersion
    {
    public:
        hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_byName;  // +0x00
        hkArray<PatchInfo const*, hkContainerHeapAllocator> m_infos;                // +0x18
        hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_byUid;   // +0x28

        __forceinline void* operator new(hk_size_t size)
        {
            return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(size));
        }
        __forceinline void operator delete(void* p)
        {
            hkMemoryRouter::getInstance().heap().blockFree(p, static_cast<int>(sizeof(UidFromClassVersion)));
        }
        __forceinline void* operator new(hk_size_t, void* p) { return p; }
        __forceinline void operator delete(void*, void*) {}

        UidFromClassVersion()
            : m_byName(hkStringMapOperations()), m_infos(), m_byUid(hkStringMapOperations()) {}
        ~UidFromClassVersion();
    };

    UidFromClassVersion* m_uidFromClassVersion;                                       // +0x10
    hkArray<PatchInfo const*, hkContainerHeapAllocator> m_patchInfos;                  // +0x18
    hkPointerMap<unsigned __int64, int, hkContainerHeapAllocator> m_patchIndexFromUid; // +0x28
    char m_section[0x28];                                                             // +0x38

    void clearProductPatches(char const* productPrefix);
};

void hkVersionPatchManager::clearProductPatches(char const* productPrefix)
{
    int prefixLength = hkString::strLen(productPrefix);
    for (int i = m_patchInfos.getSize() - 1; i >= 0; --i)
    {
        PatchInfo const* info = m_patchInfos[i];
        if (info->m_name && hkString::strNcmp(productPrefix, info->m_name, prefixLength) == 0)
        {
            m_patchInfos.removeAt(i);
        }
    }

    m_patchIndexFromUid.clear();

    delete m_uidFromClassVersion;

    void* memory = hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(UidFromClassVersion));
    if (memory != 0)
        m_uidFromClassVersion = new (memory) UidFromClassVersion();
    else
        m_uidFromClassVersion = 0;
}
}   // namespace ns_hkVersionPatchManager_clearProductPatches

// @f4 0x1417f6390  Havok/common/serialize/version/hkVersionPatchManager.cpp:136
namespace ns_hkVersionPatchManager_UidFromClassVersion_get {
typedef unsigned __int64 hkUlong;
typedef unsigned __int64 hkUint64;

// src: Havok (hkMemoryAllocator)
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

// hkContainerHeapAllocator::s_alloc
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;


// src: Havok (hkCachedHashMap<Operations, Allocator>)
template <class Operations, class Allocator>
class hkCachedHashMap
{
public:
    hkUlong getOrInsert(hkUlong key, hkUlong def);

    void* m_elem;
    int m_numElems;
    int m_hashMod;
    char unk10[0x18 - 0x10];
};

// src: Havok (hkStringMap<V, Allocator>: string keys over hkCachedHashMap)
template <class V, class Allocator>
class hkStringMap
{
public:
    V getOrInsert(const char* key, V def) { return (V)m_map.getOrInsert(hkUlong(key), hkUlong(def)); }

    hkCachedHashMap<hkStringMapOperations, Allocator> m_map;
};

// src: PC_PDB_2019 (class hkVersionPatchManager)
class hkVersionPatchManager
{
public:
    // src: PC_PDB_2019 (class hkVersionPatchManager::UidFromClassVersion, 64 bytes)
    class UidFromClassVersion
    {
    public:
        hkUint64 get(const char* name, int ver) const;

    private:
        const char* cache(const char* name) const;

        mutable hkStringMap<int, hkContainerHeapAllocator> m_indexFromName;    // 00
        mutable hkArray<const char*, hkContainerHeapAllocator> m_names;        // 18
        mutable hkStringMap<char*, hkContainerHeapAllocator> m_cachedNames;    // 28
    };
};

// src: PC_PDB_2019 0x1417f6390
hkUint64 hkVersionPatchManager::UidFromClassVersion::get(const char* name, int ver) const
{
    const char* cachedName = cache(name);
    int idx = m_indexFromName.getOrInsert(cachedName, m_names.getSize());
    if (idx == m_names.getSize()) {
        m_names.pushBack(cachedName);
    }
    return (hkUint64(ver) << 32) | unsigned(idx);
}
}   // namespace ns_hkVersionPatchManager_UidFromClassVersion_get

// @f4 0x1417f6430  Havok/common/serialize/version/hkVersionPatchManager.cpp:148
namespace ns_hkVersionPatchManager_UidFromClassVersion_getName {
struct UidFromClassVersion
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void** items;
    void* getName(int index);
};

void*UidFromClassVersion::getName(int uid)
{
    return items[uid];
}
}   // namespace ns_hkVersionPatchManager_UidFromClassVersion_getName

// @f4 0x1417f6450  Havok/common/serialize/version/hkVersionPatchManager.cpp:154
namespace ns_hkVersionPatchManager_UidFromClassVersion_getVersion {
class hkVersionPatchManager { public: class UidFromClassVersion { public: int getVersion(unsigned __int64 uid) const; }; };
// src: PC_PDB_2019 0x1417f6450
int hkVersionPatchManager::UidFromClassVersion::getVersion(unsigned __int64 uid) const { return static_cast<int>(uid >> 32); }
}   // namespace ns_hkVersionPatchManager_UidFromClassVersion_getVersion

// @f4 0x1417f6460  Havok/common/serialize/version/hkVersionPatchManager.cpp:159
namespace ns_hkVersionPatchManager_UidFromClassVersion_cache {
struct UidFromClassVersion;

struct UidFromClassVersion
{
    uint8_t pad0[0x28];
    unsigned char m28; // +0x28
    void* cache(void* apArg2);
};

void* hkString_strDup(void*);
void* hkCachedHashMap_getWithDefault_hkContainerHeapAllocator(void*, void*, int);
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert(void*, void*, void*);

void* UidFromClassVersion::cache(void* name)
{
    if (name != 0)
    {
        void* result = hkCachedHashMap_getWithDefault_hkContainerHeapAllocator(&m28, name, 0);
        void* value4 = result;
        if (result == 0)
        {
            void* result2 = hkString_strDup(name);
            hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert(&m28, result2, result2);
            value4 = result2;
        }
        return value4;
    }
    return 0;
}
}   // namespace ns_hkVersionPatchManager_UidFromClassVersion_cache

// @f4 0x1417f6ff0  Havok/common/serialize/version/hkVersionPatchManager.cpp:53
namespace ns_hkDefaultClassWrapper_wrapClass {

// Havok 2014.1 hkDataObjectDeclarations.h
struct _hkDataObject_MemberHandle;
typedef const _hkDataObject_MemberHandle* hkDataObject_MemberHandle;

// Havok 2014.1 hkDataObject.h
class hkDataClass
{
	public:
		typedef hkDataClass_MemberInfo MemberInfo;
		struct Cinfo;
};

// Havok 2014.1 hkDataObject.h
class hkDataObject
{
	public:
		typedef hkDataObject_MemberHandle MemberHandle;
		typedef hkDataObject_Handle Handle;
};

// Havok 2014.1 hkDataObject.h
class hkDataWorld : public hkReferencedObject
{
	public:
		virtual hkDataClassImpl* newClass(const hkDataClass::Cinfo& cinfo) = 0;
		virtual hkDataObjectImpl* newObject(const hkDataClass& klass, bool createdDuringPatching = false) const = 0;
		virtual hkDataArrayImpl* newArray(hkDataObject& obj, hkDataObject::MemberHandle handle, const hkDataClass::MemberInfo& minfo) const = 0;

		enum DataWorldType
		{
			TYPE_NATIVE,
			TYPE_DICTIONARY
		};

		virtual hkEnum<DataWorldType, hkInt32> getType() const = 0;
		virtual hkDataObject getContents() const = 0;
		virtual void findAllClasses(hkArray<hkDataClassImpl*>::Temp& classesOut) const = 0;
		virtual hkDataClassImpl* findClass(const char* name) const = 0;
		virtual hkDataObject findObject(const hkDataObject::Handle& handle) const = 0;
		virtual hkTypeManager& getTypeManager() = 0;
};

// Havok 2014.1 hkDataObjectDict.h
class hkDataWorldDict : public hkDataWorld
{
	public:
		hkDataClassImpl* wrapClass(const hkClass& klass);
};


// Havok 2014.1 hkVersionPatchManager.h
class hkVersionPatchManager
{
	public:
		class ClassWrapper : public hkReferencedObject
		{
			public:
				virtual hkDataClassImpl* wrapClass(hkDataWorld* world, const char* typeName) = 0;
		};
};

// Havok 2014.1 hkVersionPatchManager.h
class hkDefaultClassWrapper : public hkVersionPatchManager::ClassWrapper
{
	public:
		virtual hkDataClassImpl* wrapClass(hkDataWorld* world, const char* typeName);

	protected:
		hkRefPtr<const hkClassNameRegistry> m_nameReg;
};

// src: PC_PDB_2019 0x1417f6ff0
hkDataClassImpl* hkDefaultClassWrapper::wrapClass(hkDataWorld* world, const char* typeName)
{
	hkDataClassImpl* clsImpl = world->findClass(typeName);
	if (clsImpl)
	{
		return clsImpl;
	}
	const hkClass* klass = m_nameReg->getClassByName(typeName);
	if (!klass)
	{
		return 0;
	}
	if (world->getType() == hkDataWorld::TYPE_DICTIONARY)
	{
		return static_cast<hkDataWorldDict*>(world)->wrapClass(*klass);
	}
	return 0;
}
}   // namespace ns_hkDefaultClassWrapper_wrapClass

// @f4 0x1417f7140  Havok/common/serialize/version/hkVersionPatchManager.cpp:29
namespace ns_hkVersionPatchManagercreate {
extern uint32_t hkMemoryRouter_s_memoryRouter;

void hkVersionPatchManager_ctor(void* object);

struct ThreadState
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* currentObject;
};

struct hkMemoryAllocator
{
    virtual void unk00();
    virtual void* blockAlloc(uint32_t index);
};

void hkVersionPatchManagercreate()
{
    ThreadState* state = (ThreadState*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    hkMemoryAllocator* provider = *(hkMemoryAllocator**)((uint8_t*)state + 0x58);
    void* object = provider->blockAlloc(0x60);
    if (object != 0)
        hkVersionPatchManager_ctor(object);
}
}   // namespace ns_hkVersionPatchManagercreate

// @f4 0x1417f7180  Havok/common/serialize/version/hkVersionPatchManager.cpp:92
namespace ns_walkDependencies {
template <typename K, typename V, typename A> class hkPointerMap;

template <typename K, typename V, typename Map>
class hkSerializeMultiMap
{
public:
    struct Value
    {
        V m_value;
        int m_next;
    };

    int getFirstIndex(K key) const;
    hkArray<Value> m_values; // Member names inferred from traversal.
};

class hkVersionPatchManager
{
public:
    struct PatchInfo;
};

typedef hkSerializeMultiMap<int, int, hkPointerMap<int, int, hkContainerHeapAllocator> > DependencyMap;

// src: PC_PDB_2019 0x1417f7180
int walkDependencies(int curIndex, hkArray<int>& order, const DependencyMap& incoming,
                     int counter, hkArray<int>& pending,
                     const hkArray<const hkVersionPatchManager::PatchInfo*>& patchInfos)
{
    if (order[curIndex] == -1)
    {
        order[curIndex] = -2;
        pending.pushBack(curIndex);
        for (int i = incoming.getFirstIndex(curIndex); i != -1; i = incoming.m_values[i].m_next)
        {
            int dependency = incoming.m_values[i].m_value;
            switch (order[dependency])
            {
            case -1:
                counter = walkDependencies(dependency, order, incoming, counter, pending, patchInfos);
                break;
            case -2: // a cycle: the dependency is still on the pending stack
                pending.pushBack(dependency);
                pending.popBack();
                break;
            }
        }

        pending.popBack();
        order[curIndex] = counter;
        ++counter;
    }
    return counter;
}
}   // namespace ns_walkDependencies

// @f4 0x1417f72f0  Havok/common/serialize/version/hkVersionPatchManager.cpp:234
namespace ns_isValidPatch {
struct PatchInfo {
    void* firstData;
    void* secondData;
    int32_t firstCount;
    int32_t secondCount;
};

int isValidPatch(PatchInfo* patch)
{
    if (patch->firstCount == -1) {
        if (patch->firstData != nullptr) return 0;
        if (patch->secondCount == -1) return 0;
        if (patch->secondData != nullptr) goto succ;
        return 0;
    }
    if (patch->secondCount == -1) {
        if (patch->firstData == nullptr) return 0;
        if (patch->secondData == nullptr) goto succ;
        return 0;
    }
    if (patch->firstData == nullptr) return 0;
    goto succ;
succ:
    return 1;
}
}   // namespace ns_isValidPatch

// @f4 0x1417f7340  Havok/common/serialize/version/hkVersionPatchManager.cpp:296
namespace ns_findPatchIndexInDependencies {
class hkMemoryAllocator { public: virtual void v0(); };
struct hkContainerHeapAllocator : hkMemoryAllocator {};
extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

class Dummy;


template <class K, class V, class Ops>
class hkMapBase
{
public:
    Dummy* findKey(K key) const;
    unsigned int insert(hkMemoryAllocator& alloc, K key, V value);

    void* m_elem;
    int m_numElems;
    int m_hashMod;
};


template <class K, class V, class M>
class hkSerializeMultiMap
{
public:
    struct Item { int m_value; int m_next; };
    Item* m_items;
    int m_numItems;
    int m_capacity;
    M m_indexMap;

    int getFirstIndex(int key) const;
    int getNextIndex(int index) const { return m_items[index].m_next; }
};

typedef hkSerializeMultiMap<int, int, hkPointerMap<int, int, hkContainerHeapAllocator> > hkIntMultiMap;
typedef hkMapBase<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64> > hkUint64Map;

// src: PC_PDB_2019 0x1417f7340
int findPatchIndexInDependencies(int indexToFind, int startIndex, const hkIntMultiMap& incoming, hkUint64Map& done)
{
    if ((int)(__int64)done.findKey(startIndex) > done.m_hashMod)
    {
        done.insert(hkContainerHeapAllocator_s_alloc, startIndex, 0);
        for (int i = incoming.getFirstIndex(startIndex); i != -1; i = incoming.getNextIndex(i))
        {
            int dep = incoming.m_items[i].m_value;
            if (indexToFind == dep || findPatchIndexInDependencies(indexToFind, dep, incoming, done))
                return 1;
        }
    }
    return 0;
}
}   // namespace ns_findPatchIndexInDependencies

// @f4 0x1417f7400  Havok/common/serialize/version/hkVersionPatchManager.cpp:606
namespace ns_setAllDependeciesToDo {
extern "C" unsigned __int64 hkVersionPatchManager_getUid(const void* manager, const char* classname, int version);

struct _hkDataObject_MemberHandle;


struct UidItem
{
    hkUint64 uid;
    int index;
    bool operator==(UidItem rhs) const { return uid == rhs.uid; }
};

template<class T>
class HeapArray
{
public:
    hkArray<T> m_items; // inferred
    void insert(const T&);
};

typedef hkPointerMap<hkUint64, int> UidMap;

class hkVersionPatchManager : public hkReferencedObject
{
public:
    class UidFromClassVersion;
    enum PatchType { PATCH_DEPENDS = 7 };
    struct DependsPatch { const char* name; int version; };
    struct ComponentPatch { PatchType type; const void* data; };
    struct PatchInfo
    {
        const char* oldName;
        const char* newName;
        int oldVersion;
        int newVersion;
        const ComponentPatch* component;
        int numComponent;
    };

    hkUint64 getClassVersion(const char*, int) const;
    UidFromClassVersion* m_uidFromClassVersion;
    hkArray<const PatchInfo*> m_patches;
    UidMap m_patchIndexFromUid; // inferred
};

// src: PC_PDB_2019 0x1417f7400
void setAllDependeciesToDo(HeapArray<UidItem>& todo, const char* classname, int version,
                           const hkDataWorld& worldToUpdate, const hkVersionPatchManager& man,
                           const UidMap& idxNewSrcFromUid, const UidMap& patchesDone)
{
    const hkUint64 uid = hkVersionPatchManager_getUid(&man, classname, version);
    const hkDataClassImpl* cls = worldToUpdate.findClass(classname);
    int index = -1;
    if (!cls || cls->getVersion() != version)
        index = idxNewSrcFromUid.getWithDefault(uid, -1);
    int state = patchesDone.getWithDefault(uid, 0);
    if (index == -1 || state == 1)
        index = man.m_patchIndexFromUid.getWithDefault(uid, -1);

    {
        UidItem item = { uid, index };
        if (state != 2)
        {
            bool found = false;
            for (int i = 0; i < todo.m_items.getSize(); ++i)
            {
                if (item == todo.m_items[i])
                {
                    found = true;
                    break;
                }
            }
            if (!found)
                todo.insert(item);
        }
    }
    if (index >= 0)
    {
        const hkVersionPatchManager::PatchInfo* p = man.m_patches[index];
        for (int i = p->numComponent - 1; i >= 0; --i)
        {
            const hkVersionPatchManager::ComponentPatch& component = p->component[i];
            if (component.type == hkVersionPatchManager::PATCH_DEPENDS)
            {
                const hkVersionPatchManager::DependsPatch* dep =
                    static_cast<const hkVersionPatchManager::DependsPatch*>(component.data);
                setAllDependeciesToDo(todo, dep->name, dep->version, worldToUpdate, man,
                                     idxNewSrcFromUid, patchesDone);
            }
        }
    }
}
}   // namespace ns_setAllDependeciesToDo

// @f4 0x1417f80a0  Havok/common/base/container/stringmap/hkstringmap.h:48
namespace ns_hkStringMap_hkDataClassImpl_hkContainerHeapAllocator_ctor {
// src: PC_PDB_2019 0x1417f80a0
// hkStringMap<hkDataClassImpl*, hkContainerHeapAllocator>::hkStringMap
// Starts the map empty.


template <typename KEY, typename ALLOC>
class hkStringMap : public hkCachedHashMap<hkStringMapOperations, ALLOC>
{
public:
	hkStringMap();
};

template <typename KEY, typename ALLOC>
hkStringMap<KEY, ALLOC>::hkStringMap()
	: hkCachedHashMap<hkStringMapOperations, ALLOC>(hkStringMapOperations())
{
}

template class hkStringMap<hkDataClassImpl*, hkContainerHeapAllocator>;
}   // namespace ns_hkStringMap_hkDataClassImpl_hkContainerHeapAllocator_ctor

// @f4 0x1417f80e0
namespace ns_hkVersionPatchManager_UidFromClassVersion_ctor {

template <typename Ops, typename Alloc>
class hkCachedHashMap
{
public:
    hkCachedHashMap(Ops ops);
    char m_storage[0x18];
};

template <typename V, typename Alloc>
class hkStringMap : public hkCachedHashMap<hkStringMapOperations, Alloc>
{
public:
    hkStringMap() : hkCachedHashMap<hkStringMapOperations, Alloc>(hkStringMapOperations()) {}
};

template <typename T, typename Alloc>
class hkArray
{
public:
    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkVersionPatchManager
{
    class UidFromClassVersion
    {
    public:
        UidFromClassVersion();

        hkStringMap<int, hkContainerHeapAllocator> m_indexFromName;     // 0x00
        hkArray<const char*, hkContainerHeapAllocator> m_names;         // 0x18
        hkStringMap<char*, hkContainerHeapAllocator> m_cachedNames;     // 0x28
    };
}

// src: PC_PDB_2019 0x1417f80e0
hkVersionPatchManager::UidFromClassVersion::UidFromClassVersion()
{
}
}   // namespace ns_hkVersionPatchManager_UidFromClassVersion_ctor

// @f4 0x1417f8120
namespace ns_HeapArray_UidItem_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x1417f8120)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[2];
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
}   // namespace ns_HeapArray_UidItem_dtor

// @f4 0x1417f8180  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkVersionPatchManager_PatchInfo_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x1417f8180)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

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
}   // namespace ns_hkArray_hkVersionPatchManager_PatchInfo_hkContainerHeapAllocator_dtor

// @f4 0x1417f81e0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_ClassVersion_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x1417f81e0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[2];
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
}   // namespace ns_hkArray_ClassVersion_hkContainerHeapAllocator_dtor

// @f4 0x1417f8240  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_UidItem_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x1417f8240)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[2];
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
}   // namespace ns_hkArray_UidItem_hkContainerHeapAllocator_dtor

// @f4 0x1417f82a0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_hkVersionPatchManager {
// src: PC_PDB_2019 0x140060630 (twin 0x1417f82a0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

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
}   // namespace ns_hkArray_dtor_hkVersionPatchManager

// @f4 0x1417f8300  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_char {
// src: PC_PDB_2019 0x140060630 (twin 0x1417f8300)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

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
}   // namespace ns_hkArray_dtor_char

// @f4 0x1417f8360  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_hkSerializeMultiMap_uint64_hkPointerMap_Value {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct hkResult {
    hkResult() {}
    int m_enum;
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& a, void* array, int reqCapacity, int sizeElem);
};
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void _reserve(hkMemoryAllocator& alloc, int n) {
        const int capacity = getCapacity();
        if (capacity < n) {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }
    T* _expandBy(hkMemoryAllocator& alloc, int n);
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    ~hkArray();
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};

template <class K, class V, class A> class hkPointerMap {};
template <class K, class V, class Map>
class hkSerializeMultiMap {
public:
    struct Value {
        V m_value;
        int m_next;
    };
};
typedef hkSerializeMultiMap<uint64_t, int, hkPointerMap<uint64_t, int, hkContainerHeapAllocator> >::Value MultiValue;

// src: PC_PDB_2019 0x1417f8360
template <>
hkArray<MultiValue, hkContainerHeapAllocator>::~hkArray() {
    this->m_size = 0;
    releaseMemory();
}
}   // namespace ns_hkArray_dtor_hkSerializeMultiMap_uint64_hkPointerMap_Value

// @f4 0x1417f8420  Havok/common/base/container/pointermap/hkpointermap.h:123
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor_uint64(void*);
void hkMapBase_clearAndDeallocate_uint64(void*, void*);

void hkPointerMap_char_int_hkContainerHeapAllocator_dtor(void* apArg1)
{
    hkMapBase_clearAndDeallocate_uint64(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor_uint64(apArg1);
}

// @f4 0x1417f8450
namespace ns_hkSerializeMultiMap_dtor_hkVersionPatchManager {
class hkMemoryAllocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern char hkContainerHeapAllocator_s_alloc;

void hkMapBase_clearAndDeallocate_uint64(void* obj, void* allocator);
void hkMapBase_dtor_uint64(void* obj);

struct BufferOwner {
    void* data;
    uint32_t unk08;
    int32_t count;
    uint64_t unk10;
    uint64_t unk18;
};

void hkSerializeMultiMap_dtor_hkVersionPatchManager(BufferOwner* buffer)
{
    hkMapBase_clearAndDeallocate_uint64(&buffer->unk10, (&hkContainerHeapAllocator_s_alloc));
    hkMapBase_dtor_uint64(&buffer->unk10);

    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        hkMemoryAllocator* allocator = reinterpret_cast<hkMemoryAllocator*>(reinterpret_cast<uint8_t*>(&hkContainerHeapAllocator_s_alloc));
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkSerializeMultiMap_dtor_hkVersionPatchManager

// @f4 0x1417f84c0
namespace ns_hkSerializeMultiMap_dtor_char {
class hkMemoryAllocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern char hkContainerHeapAllocator_s_alloc;

void hkMapBase_clearAndDeallocate_uint64(void* obj, void* allocator);
void hkMapBase_dtor_uint64(void* obj);

struct BufferOwner {
    void* data;
    uint32_t unk08;
    int32_t count;
    uint64_t unk10;
    uint64_t unk18;
};

void hkSerializeMultiMap_dtor_char(BufferOwner* buffer)
{
    hkMapBase_clearAndDeallocate_uint64(&buffer->unk10, (&hkContainerHeapAllocator_s_alloc));
    hkMapBase_dtor_uint64(&buffer->unk10);

    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        hkMemoryAllocator* allocator = reinterpret_cast<hkMemoryAllocator*>(reinterpret_cast<uint8_t*>(&hkContainerHeapAllocator_s_alloc));
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkSerializeMultiMap_dtor_char

// @f4 0x1417f8530
namespace ns_hkSerializeMultiMap_dtor_uint64 {
class hkMemoryAllocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern char hkContainerHeapAllocator_s_alloc;

void hkMapBase_clearAndDeallocate_uint64(void* obj, void* allocator);
void hkMapBase_dtor_uint64(void* obj);

struct BufferOwner {
    void* data;
    uint32_t unk08;
    int32_t count;
    uint64_t unk10;
    uint64_t unk18;
};

void hkSerializeMultiMap_dtor_uint64(BufferOwner* buffer)
{
    hkMapBase_clearAndDeallocate_uint64(&buffer->unk10, (&hkContainerHeapAllocator_s_alloc));
    hkMapBase_dtor_uint64(&buffer->unk10);

    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        hkMemoryAllocator* allocator = reinterpret_cast<hkMemoryAllocator*>(reinterpret_cast<uint8_t*>(&hkContainerHeapAllocator_s_alloc));
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkSerializeMultiMap_dtor_uint64

// @f4 0x1417f85b0  Havok/common/serialize/version/hkVersionPatchManager.h:230
namespace ns_hkVersionPatchManager_UidFromClassVersion_operator_new {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkVersionPatchManager_UidFromClassVersion_operator_new(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x40));
  return;
}
}   // namespace ns_hkVersionPatchManager_UidFromClassVersion_operator_new

// @f4 0x1417f85e0  Havok/common/serialize/version/hkVersionPatchManager.h:24
namespace ns_hkVersionPatchManager_operator_new {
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

void hkVersionPatchManager_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkVersionPatchManager_operator_new

// @f4 0x1417f8610  Havok/common/serialize/version/hkVersionPatchManager.h:154
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkVersionPatchManager_ClassWrapper_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x1417f8660  Havok/common/serialize/version/hkVersionPatchManager.h:230
namespace ns_hkVersionPatchManager_UidFromClassVersion_operator_delete {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkVersionPatchManager_UidFromClassVersion_operator_delete(int64_t p)
{
  int64_t value1;

  if (p != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(p), (uint64_t)(0x40));
  }
  return;
}
}   // namespace ns_hkVersionPatchManager_UidFromClassVersion_operator_delete

// @f4 0x1417f86a0  Havok/common/serialize/version/hkVersionPatchManager.h:258
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkDefaultClassWrapper_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x1417f86f0  Havok/common/serialize/version/hkVersionPatchManager.h:24
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkVersionPatchManager_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x1417f8810
namespace ns_hkVersionPatchManager_ClassWrapper_scalar_deleting_dtor {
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
}   // namespace ns_hkVersionPatchManager_ClassWrapper_scalar_deleting_dtor

// @f4 0x1417f8870
namespace ns_hkVersionPatchManager_UidFromClassVersion_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkVersionPatchManager_UidFromClassVersion_dtor(void* self);

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

void* target(void* self, uint32_t flags) {
    hkVersionPatchManager_UidFromClassVersion_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x40);
    }
    return self;
}
}   // namespace ns_hkVersionPatchManager_UidFromClassVersion_scalar_deleting_dtor

// @f4 0x1417f88c0
namespace ns_hkDefaultClassWrapper_scalar_deleting_dtor {
// src: PC_PDB_2019 0x1417f88c0 (twin 0x1417f88c0)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void blockAlloc() = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

struct Router {
    uint64_t f0[11];
    hkMemoryAllocator* m_heap;
};

struct hkRefObj {
    void* vftable;
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_refAndFlags;
    };

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal - 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                typedef void (*DtorFn)(const hkRefObj*);
                reinterpret_cast<DtorFn*>(vftable)[3](this);
            }
        }
    }
};

struct Wrapper {
    void* vftable;
    uint16_t m_refCount;
    uint16_t m_memSizeAndFlags;
    uint32_t f_0c;
    const hkRefObj* m_nameReg;

    void* hkDefaultClassWrapper_scalar_deleting_dtor(uint32_t flags) {
        if (m_nameReg) {
            m_nameReg->removeReference();
        }
        m_nameReg = nullptr;
        vftable = &hkBaseObject_vftable;
        if (flags & 1) {
            int sz = (m_memSizeAndFlags == 0xFFFF) ? 24 : m_memSizeAndFlags;
            Router* r = reinterpret_cast<Router*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
            r->m_heap->blockFree(this, sz);
        }
        return this;
    }
};

void* call(Wrapper* w, uint32_t flags) {
    return w->hkDefaultClassWrapper_scalar_deleting_dtor(flags);
}
}   // namespace ns_hkDefaultClassWrapper_scalar_deleting_dtor

// @f4 0x1417f8970
namespace ns_hkVersionPatchManager_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkVersionPatchManager_dtor(void* self);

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
    hkVersionPatchManager_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x60 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkVersionPatchManager_scalar_deleting_dtor

// @f4 0x1417f89d0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkVersionPatchManager_PatchInfo_clearAndDeallocate {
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

void hkArrayBase_hkVersionPatchManager_PatchInfo_clearAndDeallocate(ValueBuffer* buffer, hkMemoryAllocator* alloc)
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
}   // namespace ns_hkArrayBase_hkVersionPatchManager_PatchInfo_clearAndDeallocate

// @f4 0x1417f8a30  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_ClassVersion_clearAndDeallocate {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x1417f8a30)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem {
    uint64_t f[2];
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
}   // namespace ns_hkArrayBase_ClassVersion_clearAndDeallocate

// @f4 0x1417f8a90  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_UidItem_clearAndDeallocate {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x1417f8a90)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem {
    uint64_t f[2];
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
}   // namespace ns_hkArrayBase_UidItem_clearAndDeallocate

// @f4 0x1417f8af0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_clearAndDeallocate_hkVersionPatchManager {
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

void hkArrayBase_clearAndDeallocate_hkVersionPatchManager(ValueBuffer* buffer, hkMemoryAllocator* alloc)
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
}   // namespace ns_hkArrayBase_clearAndDeallocate_hkVersionPatchManager

// @f4 0x1417f8b50  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_clearAndDeallocate_char {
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

void hkArrayBase_clearAndDeallocate_char(ValueBuffer* buffer, hkMemoryAllocator* alloc)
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
}   // namespace ns_hkArrayBase_clearAndDeallocate_char

// @f4 0x1417f8bb0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_clearAndDeallocate_hkSerializeMultiMap_uint64_hkPointerMap_Value {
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

void hkArrayBase_clearAndDeallocate_hkSerializeMultiMap_uint64(ValueBuffer* buffer, hkMemoryAllocator* alloc)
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
}   // namespace ns_hkArrayBase_clearAndDeallocate_hkSerializeMultiMap_uint64_hkPointerMap_Value

// @f4 0x1417f8c10  Havok/common/base/container/array/hkarray.inl:361
namespace ns_hkArrayBase_expandOne_hkVersionPatchManager {
// src: PC_PDB_2019 0x1417f8c10
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
};

class hkArrayUtil
{
public:
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

struct Unnamed
{
	char m_pad[8];
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	T& _expandOne(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x1417f8c10
template <typename T>
T& hkArrayBase<T>::_expandOne(hkMemoryAllocator& alloc)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
	T& ref = m_data[m_size];
	++m_size;
	return ref;
}

template class hkArrayBase<Unnamed>;
}   // namespace ns_hkArrayBase_expandOne_hkVersionPatchManager

// @f4 0x1417f8c60  Havok/common/base/container/array/hkarray.inl:361
namespace ns_hkArrayBase_expandOne_char {
// src: PC_PDB_2019 0x1417f8c60
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
};

class hkArrayUtil
{
public:
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

struct Unnamed
{
	char m_pad[8];
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	T& _expandOne(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x1417f8c60
template <typename T>
T& hkArrayBase<T>::_expandOne(hkMemoryAllocator& alloc)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
	T& ref = m_data[m_size];
	++m_size;
	return ref;
}

template class hkArrayBase<Unnamed>;
}   // namespace ns_hkArrayBase_expandOne_char

// @f4 0x1417f8cb0  Havok/common/base/container/array/hkarray.inl:361
namespace ns_hkArrayBase_expandOne_uint64_hkPointerMap {
// src: PC_PDB_2019 0x1417f8cb0
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
};

class hkArrayUtil
{
public:
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

struct Unnamed
{
	char m_pad[8];
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	T& _expandOne(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x1417f8cb0
template <typename T>
T& hkArrayBase<T>::_expandOne(hkMemoryAllocator& alloc)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
	T& ref = m_data[m_size];
	++m_size;
	return ref;
}

template class hkArrayBase<Unnamed>;
}   // namespace ns_hkArrayBase_expandOne_uint64_hkPointerMap

// @f4 0x1417f8d00  Havok/common/base/container/array/hkarray.inl:436
namespace ns_hkArrayBase_UidItem_insertAt_hkVersionPatchManager {
// src: PC_PDB_2019 0x1417f8d00
// hkArrayBase<UidItem>::_insertAt
// Inserts one element at the given index by forwarding to the counted overload.


template <class T>
class hkArrayBase
{
public:
	void _insertAt(hkMemoryAllocator& alloc, int i, T const& t);
	void _insertAt(hkMemoryAllocator& alloc, int i, T const* t, int count);
};

template <class T>
void hkArrayBase<T>::_insertAt(hkMemoryAllocator& alloc, int i, T const& t)
{
	_insertAt(alloc, i, &t, 1);
}

template void hkArrayBase<UidItem>::_insertAt(hkMemoryAllocator& alloc, int i, UidItem const& t);
}   // namespace ns_hkArrayBase_UidItem_insertAt_hkVersionPatchManager

// @f4 0x1417f8d20  Havok/common/base/container/array/hkarray.inl:400
namespace ns_hkArrayBase_UidItem_insertAt_hkVersionPatchManager_2 {
// src: PC_PDB_2019 0x1417f8d20
// hkArrayBase<UidItem>::_insertAt
// Inserts count elements at the given index through the splice path.

class hkMemoryAllocator
{
};

struct UidItem
{
};

template <class T>
class hkArrayBase
{
public:
	void _insertAt(hkMemoryAllocator& alloc, int i, T const* t, int count);
	void _spliceInto(hkMemoryAllocator& alloc, int i, int front, T const* t, int count);
};

template <class T>
void hkArrayBase<T>::_insertAt(hkMemoryAllocator& alloc, int index, T const* p, int numtoinsert)
{
	_spliceInto(alloc, index, 0, p, numtoinsert);
}

template void hkArrayBase<UidItem>::_insertAt(hkMemoryAllocator& alloc, int i, UidItem const* t, int count);
}   // namespace ns_hkArrayBase_UidItem_insertAt_hkVersionPatchManager_2

// @f4 0x1417f8d40  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkVersionPatchManager_PatchInfo_pushBack {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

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

namespace hkVersionPatchManager { struct PatchInfo; }

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x1417f8d40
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

template void hkArrayBase<const hkVersionPatchManager::PatchInfo*>::_pushBack(hkMemoryAllocator& alloc, const hkVersionPatchManager::PatchInfo* const& t);
}   // namespace ns_hkArrayBase_hkVersionPatchManager_PatchInfo_pushBack

// @f4 0x1417f8d90  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_UidItem_pushBack {
// addr: 0x1417f8d90
// src: reasoned (hkArray push_back of a 16-byte element)

struct UidItem
{
    uint64_t uid;
    uint64_t unk08;
};

struct TwoQwordEntryArray
{
    UidItem* data;
    int32_t size;
    uint32_t capacityBits;
};

void hkArrayUtil_reserveMore(void* lock, void* owner, int size);

void hkArrayBase_UidItem_pushBack(TwoQwordEntryArray* array, void* alloc, const UidItem* t)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(alloc, array, 0x10);

    UidItem* slot = array->data + array->size;
    if (slot != 0)
        *slot = *t;

    array->size++;
}
}   // namespace ns_hkArrayBase_UidItem_pushBack

// @f4 0x1417f8df0  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hkVersionPatchManager_PatchInfo_reserve {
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

LocalHashSlot* hkArrayBase_hkVersionPatchManager_PatchInfo_reserve(LocalHashTable* table, LocalHashSlot* slot, void* alloc, int n)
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
}   // namespace ns_hkArrayBase_hkVersionPatchManager_PatchInfo_reserve

// @f4 0x1417f8e40  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_UidItem_reserve {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[16];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1417f8e40
template <>
hkResult hkArrayBase<Elem>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    return hkResult(0);
}
}   // namespace ns_hkArrayBase_UidItem_reserve

// @f4 0x1417f8e90  Havok/common/base/container/array/hkarray.inl:65
namespace ns_hkArrayBase_ClassVersion_reserveExactly {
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

LocalHashSlot* hkArrayBase_ClassVersion_reserveExactly(LocalHashTable* table, LocalHashSlot* slot, void* alloc, int n)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < n)
        hkArrayUtil_reserve((HashSlot*)slot, alloc, (HashTable*)table, n, 0x10);
    else
        slot->value = 0;
    return slot;
}
}   // namespace ns_hkArrayBase_ClassVersion_reserveExactly

// @f4 0x1417f8ee0  Havok/common/base/container/array/hkarray.inl:310
namespace ns_hkArrayBase_hkVersionPatchManager_PatchInfo_setSize {
// src: PC_PDB_2019 0x1417f8ee0

namespace hkVersionPatchManager { struct PatchInfo; }

class hkMemoryAllocator;

struct hkResult
{
    hkResult(int status = 0) : m_status(status) {}
    int m_status;
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int newNumElems, int elemSize);
};

namespace hkMath
{
    template <typename T>
    inline T max2(T a, T b)
    {
        return a < b ? b : a;
    }
}

template <typename T>
class hkArrayBase
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    enum { CAPACITY_MASK = 0x3fffffff };

    void _setSize(hkMemoryAllocator& alloc, int n);
};

template <typename T>
void hkArrayBase<T>::_setSize(hkMemoryAllocator& alloc, int n)
{
    if ((m_capacityAndFlags & CAPACITY_MASK) < n)
    {
        int newCapacity = hkMath::max2(n, (m_capacityAndFlags & CAPACITY_MASK) * 2);
        hkArrayUtil::_reserve(alloc, this, newCapacity, sizeof(T));
        m_size = n;
    }
    else
    {
        m_size = n;
    }
}

template class hkArrayBase<hkVersionPatchManager::PatchInfo const*>;
}   // namespace ns_hkArrayBase_hkVersionPatchManager_PatchInfo_setSize

// @f4 0x1417f8f40  Havok/common/base/container/array/hkarray.inl:382
namespace ns_hkArrayBase_UidItem_spliceInto {
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

namespace hkMemUtil
{
    void memMove(void* dst, const void* src, int nbytes);
}

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // Copies tcopy into n elements (the POD path assigns).
    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }

    // Copy-constructs n elements (the non-POD path).
    template<typename T>
    static void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            new (dst + i) T(src[i]);
        }
    }
};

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

    // Replaces numdel elements at index with numtoinsert elements copied from p (POD).
    // src: PC_PDB_2019 0x1417f8f40
    void _spliceInto(hkMemoryAllocator& alloc, int index, int numdel, const T* p, int numtoinsert)
    {
        int newsize = m_size - numdel + numtoinsert;
        int numToMove = m_size - index - numdel;
        if (newsize > getCapacity())
        {
            _reserve(alloc, newsize);
        }
        hkMemUtil::memMove(m_data + index + numtoinsert, m_data + index + numdel, numToMove * static_cast<int>(sizeof(T)));
        hkArrayUtil::copy<T>(m_data + index, p, numtoinsert);
        m_size = newsize;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct UidItem
{
    unsigned __int64 uid;
    int              patchIndex;
};

template void hkArrayBase<UidItem>::_spliceInto(hkMemoryAllocator& alloc, int index, int numdel, UidItem const* p, int numtoinsert);
}   // namespace ns_hkArrayBase_UidItem_spliceInto

// @f4 0x1417f9090  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkVersionPatchManager {
// src: PC_PDB_2019 0x140060630 (twin 0x1417f9090)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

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
}   // namespace ns_hkArray_clearAndDeallocate_hkVersionPatchManager

// @f4 0x1417f90f0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_ClassVersion_hkContainerHeapAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x140060630 (twin 0x1417f90f0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[2];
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
}   // namespace ns_hkArray_ClassVersion_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x1417f9150  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_UidItem_hkContainerHeapAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x140060630 (twin 0x1417f9150)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[2];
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
}   // namespace ns_hkArray_UidItem_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x1417f91b0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkSerializeMultiMap_hkVersionPatchManager {
// src: PC_PDB_2019 0x140060630 (twin 0x1417f91b0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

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
}   // namespace ns_hkArray_clearAndDeallocate_hkSerializeMultiMap_hkVersionPatchManager

// @f4 0x1417f9210  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_char {
// src: PC_PDB_2019 0x140060630 (twin 0x1417f9210)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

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
}   // namespace ns_hkArray_clearAndDeallocate_char

// @f4 0x1417f9270  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkSerializeMultiMap_uint64_hkPointerMap_Value {
// src: PC_PDB_2019 0x140060630 (twin 0x1417f9270)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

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
}   // namespace ns_hkArray_clearAndDeallocate_hkSerializeMultiMap_uint64_hkPointerMap_Value

// @f4 0x1417f92d0  Havok/common/base/container/array/hkarray.h:351
namespace ns_hkArray_expandOne_hkVersionPatchManager {
struct QwordArray {
    uint64_t* data;
    int32_t size;
    uint32_t flags;
};

extern char hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(void* lockBase, QwordArray* array, uint32_t itemSize);

uint64_t* hkArray_expandOne_hkVersionPatchManager(QwordArray* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 8);

    uint64_t* slot = &array->data[array->size];
    array->size++;
    return slot;
}
}   // namespace ns_hkArray_expandOne_hkVersionPatchManager

// @f4 0x1417f9320  Havok/common/base/container/array/hkarray.h:351
namespace ns_hkArray_expandOne_char {
struct QwordArray;

struct LocalQwordArray {
    uint64_t* data;
    int32_t size;
    uint32_t flags;
};

extern char hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*, QwordArray*, uint32_t);

uint64_t* hkArray_expandOne_char(LocalQwordArray* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, reinterpret_cast<QwordArray*>(array), 8);

    uint64_t* slot = &array->data[array->size];
    array->size++;
    return slot;
}
}   // namespace ns_hkArray_expandOne_char

// @f4 0x1417f9370  Havok/common/base/container/array/hkarray.h:351
namespace ns_hkArray_expandOne_uint64_hkPointerMap {
struct QwordArray;

struct LocalQwordArray {
    uint64_t* data;
    int32_t size;
    uint32_t flags;
};

extern char hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*, QwordArray*, uint32_t);

uint64_t* hkArray_expandOne_uint64_hkPointerMap(LocalQwordArray* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, reinterpret_cast<QwordArray*>(array), 8);

    uint64_t* slot = &array->data[array->size];
    array->size++;
    return slot;
}
}   // namespace ns_hkArray_expandOne_uint64_hkPointerMap

// @f4 0x1417f9420  Havok/common/serialize/util/hkserializemultimap.inl:27
void hkMapBase_getWithDefault_uint64(void* self, int64_t index, int64_t count);

void hkSerializeMultiMap_getFirstIndex_hkPointerMap(void* self, int32_t index)
{
    hkMapBase_getWithDefault_uint64(static_cast<char*>(self) + 0x10, index, -1);
}

// @f4 0x1417f9430  Havok/common/serialize/util/hkserializemultimap.inl:27
namespace ns_hkSerializeMultiMap_getFirstIndex_char {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void hkMapBase_getWithDefault_uint64(void*, void*, __int64);

void hkSerializeMultiMap_getFirstIndex_char(Object* apArg1, void* k)
{
    hkMapBase_getWithDefault_uint64(&apArg1->m10, k, -1);
}
}   // namespace ns_hkSerializeMultiMap_getFirstIndex_char

// @f4 0x1417f9440  Havok/common/serialize/util/hkserializemultimap.inl:27
namespace ns_hkSerializeMultiMap_getFirstIndex_uint64 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void hkMapBase_getWithDefault_uint64(void*, void*, __int64);

void hkSerializeMultiMap_getFirstIndex_uint64(Object* apArg1, void* k)
{
    hkMapBase_getWithDefault_uint64(&apArg1->m10, k, -1);
}
}   // namespace ns_hkSerializeMultiMap_getFirstIndex_uint64

// @f4 0x1417f9450  Havok/common/serialize/util/hkserializemultimap.inl:10
namespace ns_hkSerializeMultiMap_getFreeIndex_hkVersionPatchManager {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkResult { hkResult() {} hkResult(int e) : m_enum(e) {} int m_enum; };
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };   // hkContainerTempAllocator::s_alloc
struct hkContainerTempAllocator { static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; } };
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void clear() { m_size = 0; }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n) {
        const int cap = this->getCapacity();
        if (cap < n) {
            int cc = (n < 2 * cap) ? 2 * cap : n;
            return hkArrayUtil::_reserve(Allocator::get(), this, cc, sizeof(T));
        }
        return hkResult(0);
    }
    T& expandOne() {
        if (this->m_size == this->getCapacity())
            hkArrayUtil::_reserveMore(Allocator::get(), this, sizeof(T));
        return this->m_data[this->m_size++];
    }
    T& operator[](int i) { return this->m_data[i]; }
    ~hkArray() {
        this->m_size = 0;
        releaseMemory();
    }
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
template <class K, class V, class A> class hkPointerMap { public: uint64_t m_a, m_b; };
template <class K, class V, class M>
class hkSerializeMultiMap {
protected:
    struct Value { V value; int next; };
    int getFreeIndex();
public:
    hkArray<Value, hkContainerHeapAllocator> m_valueChain;   // 00
    M m_indexMap;                                            // 10
    int m_freeChainStart;                                    // 20
};
typedef hkSerializeMultiMap<int, int, hkPointerMap<int, int, hkContainerHeapAllocator> > IntMultiMap;

// src: PC_PDB_2019 0x1417f9450
template <>
int IntMultiMap::getFreeIndex() {
    int index = m_freeChainStart;
    if (index != -1) {
        m_freeChainStart = m_valueChain[index].next;
        return index;
    }
    index = m_valueChain.m_size;
    m_valueChain.expandOne();
    return index;
}
}   // namespace ns_hkSerializeMultiMap_getFreeIndex_hkVersionPatchManager

// @f4 0x1417f94b0  Havok/common/serialize/util/hkserializemultimap.inl:10
namespace ns_hkSerializeMultiMap_getFreeIndex_char {
class hkMemoryAllocator {
public:
    virtual void Slot0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void Free(void*, int) throw();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elemSize);
};

template <typename K, typename V, typename M>
class hkSerializeMultiMap
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    struct Item
    {
        V value;
        int next;
    };

    int getFreeIndex();

    Item* m_data;               // 0x00
    int m_size;                 // 0x08
    int m_capacityAndFlags;     // 0x0c
    char m_indexMap[0x10];      // 0x10
    int m_freeList;             // 0x20
};

template <typename K, typename V, typename A> class hkPointerMap { };
struct hkContainerHeapAllocator { };

// src: PC_PDB_2019 0x1417f94b0
template <>
int hkSerializeMultiMap<const char*, int, hkPointerMap<const char*, int, hkContainerHeapAllocator> >::getFreeIndex()
{
    int index = m_freeList;
    if (index != -1)
    {
        m_freeList = m_data[index].next;
        return index;
    }
    index = m_size;
    if (m_size == (m_capacityAndFlags & CAPACITY_MASK))
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, 8);
    ++m_size;
    return index;
}
}   // namespace ns_hkSerializeMultiMap_getFreeIndex_char

// @f4 0x1417f9510  Havok/common/serialize/util/hkserializemultimap.inl:10
namespace ns_hkSerializeMultiMap_getFreeIndex_uint64 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}

template<typename T, typename Allocator>
class hkArray
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getSize() const { return m_size; }

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline T& _expandOne(hkMemoryAllocator& alloc)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        return m_data[m_size++];
    }

    T& expandOne() { return _expandOne(Allocator::get(this)); }

    T& operator[](int i) { return m_data[i]; }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename K, typename V, typename M>
class hkSerializeMultiMap
{
public:
    struct Value
    {
        V   value;
        int next;
    };

protected:
    // A recycled slot from the free list, or a new one at the end of the value chain.
    // src: PC_PDB_2019 0x1417f9510
    int getFreeIndex()
    {
        int i;
        if (m_freeChainStart != -1)
        {
            i = m_freeChainStart;
            m_freeChainStart = m_valueChain[i].next;
        }
        else
        {
            i = m_valueChain.getSize();
            m_valueChain.expandOne();
        }
        return i;
    }

public:
    hkArray<Value, hkContainerHeapAllocator> m_valueChain;
    M m_indexMap;
    int m_freeChainStart;
};

template<typename K, typename V, typename Allocator>
class hkPointerMap
{
public:
    void* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

template int hkSerializeMultiMap<unsigned __int64, int, hkPointerMap<unsigned __int64, int, hkContainerHeapAllocator> >::getFreeIndex();
}   // namespace ns_hkSerializeMultiMap_getFreeIndex_uint64

// @f4 0x1417f9760  Havok/common/base/container/pointermap/hkpointermap.h:179
namespace ns_hkPointerMap_unsigned_int64_int_hkContainerHeapAllocator_hasKey {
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

void* hkPointerMap_unsigned_int64_int_hkContainerHeapAllocator_hasKey(Object* apArg1, Object2* apArg2, void* key)
{
    apArg2->m0 = (hkMapBase_findKey_uint64(apArg1, key, key) <= apArg1->mc);
    return apArg2;
}
}   // namespace ns_hkPointerMap_unsigned_int64_int_hkContainerHeapAllocator_hasKey

// @f4 0x1417f9790  Havok/common/serialize/version/hkVersionPatchManager.cpp:554
namespace ns_HeapArray_UidItem_insert {
// src: PC_PDB_2019 0x1417f9790
// HeapArray<UidItem>::insert
// Keeps the uid list ordered by patch index: inserts before the first entry whose patch index is greater,
// otherwise appends at the end.

class hkMemoryAllocator;

// The heap allocator instance this unit's containers use.
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

class hkArrayUtil
{
public:
	static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};


template <class T>
class hkArrayBase
{
public:
	void _insertAt(hkMemoryAllocator& alloc, int index, T const& t);

	int getSize() const
	{
		return m_size;
	}

	T& operator[](int index)
	{
		return m_data[index];
	}

protected:
	T* m_data;				// 0x00
	int m_size;				// 0x08
	int m_capacityAndFlags;	// 0x0C

	int getCapacity() const
	{
		return m_capacityAndFlags & 0x3FFFFFFF;
	}
};

template <class T, class A>
class hkArray : public hkArrayBase<T>
{
public:
	void pushBack(const T& e)
	{
		if (m_size == getCapacity())
			hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(T));

		T* slot = &m_data[m_size];
		if (slot)
			new (slot) T(e);
		++m_size;
	}
};

template <class T>
struct HeapArray
{
	void insert(const T& e);

	hkArray<T, hkContainerHeapAllocator> m_elems;
};

inline bool patchIndexLess(int key, UidItem item)
{
	return key < item.patchIndex;
}

template <>
void HeapArray<UidItem>::insert(const UidItem& e)
{
	for (int i = 0; i < m_elems.getSize(); ++i)
	{
		if (patchIndexLess(e.patchIndex, m_elems[i]))
		{
			m_elems._insertAt(hkContainerHeapAllocator_s_alloc, i, e);
			return;
		}
	}
	m_elems.pushBack(e);
}
}   // namespace ns_HeapArray_UidItem_insert

// @f4 0x1417f9870  Havok/common/serialize/util/hkserializemultimap.inl:33
namespace ns_hkSerializeMultiMap_insert_hkVersionPatchManager {
typedef uint32_t hkUint32;
typedef hkUint32 hkBool32;
typedef unsigned __int64 hkUlong;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};


template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    VAL getWithDefault(KEY key, VAL def) const;

    hkBool32 insert(hkMemoryAllocator& alloc, KEY key, VAL val);

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}

template<typename KEY, typename VAL, typename OPS, typename Allocator>
class hkMap : public hkMapBase<KEY, VAL, OPS>
{
public:
    hkBool32 insert(KEY key, VAL val) { return hkMapBase<KEY, VAL, OPS>::insert(Allocator::get(this), key, val); }
};

template<typename K, typename V, typename Allocator>
class hkPointerMap
{
public:
    V getWithDefault(K key, V def) const { return V(m_map.getWithDefault(hkUlong(key), hkUlong(def))); }

    hkBool32 insert(K key, V val) { return m_map.insert(hkUlong(key), hkUlong(val)); }

    hkMap<hkUlong, hkUlong, hkMapOperations<hkUlong>, Allocator> m_map;
};


template<typename K, typename V, typename M>
class hkSerializeMultiMap
{
public:
    struct Value
    {
        V   value;
        int next;
    };

    // Adds v to the front of the chain of k.
    // src: PC_PDB_2019 0x1417f9870
    hkBool32 insert(K k, const V& v)
    {
        int next = m_indexMap.getWithDefault(k, -1);
        int i = getFreeIndex();
        Value& slot = m_valueChain[i];
        slot.value = v;
        slot.next = next;
        return m_indexMap.insert(k, i);
    }

protected:
    int getFreeIndex();

public:
    hkArray<Value, hkContainerHeapAllocator> m_valueChain;
    M m_indexMap;
    int m_freeChainStart;
};

template hkBool32 hkSerializeMultiMap<int, int, hkPointerMap<int, int, hkContainerHeapAllocator> >::insert(int k, const int& v);
}   // namespace ns_hkSerializeMultiMap_insert_hkVersionPatchManager

// @f4 0x1417f98f0  Havok/common/serialize/util/hkserializemultimap.inl:33
namespace ns_hkSerializeMultiMap_insert_char {
typedef uint32_t hkUint32;
typedef hkUint32 hkBool32;
typedef unsigned __int64 hkUlong;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};


template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    VAL getWithDefault(KEY key, VAL def) const;

    hkBool32 insert(hkMemoryAllocator& alloc, KEY key, VAL val);

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}

template<typename KEY, typename VAL, typename OPS, typename Allocator>
class hkMap : public hkMapBase<KEY, VAL, OPS>
{
public:
    hkBool32 insert(KEY key, VAL val) { return hkMapBase<KEY, VAL, OPS>::insert(Allocator::get(this), key, val); }
};

template<typename K, typename V, typename Allocator>
class hkPointerMap
{
public:
    V getWithDefault(K key, V def) const { return V(m_map.getWithDefault(hkUlong(key), hkUlong(def))); }

    hkBool32 insert(K key, V val) { return m_map.insert(hkUlong(key), hkUlong(val)); }

    hkMap<hkUlong, hkUlong, hkMapOperations<hkUlong>, Allocator> m_map;
};


template<typename K, typename V, typename M>
class hkSerializeMultiMap
{
public:
    struct Value
    {
        V   value;
        int next;
    };

    // Adds v to the front of the chain of k.
    // src: PC_PDB_2019 0x1417f98f0
    hkBool32 insert(K k, const V& v)
    {
        int next = m_indexMap.getWithDefault(k, -1);
        int i = getFreeIndex();
        Value& slot = m_valueChain[i];
        slot.value = v;
        slot.next = next;
        return m_indexMap.insert(k, i);
    }

protected:
    int getFreeIndex();

public:
    hkArray<Value, hkContainerHeapAllocator> m_valueChain;
    M m_indexMap;
    int m_freeChainStart;
};

typedef const char* ConstCharPtr;

template hkBool32 hkSerializeMultiMap<ConstCharPtr, int, hkPointerMap<ConstCharPtr, int, hkContainerHeapAllocator> >::insert(ConstCharPtr k, const int& v);
}   // namespace ns_hkSerializeMultiMap_insert_char

// @f4 0x1417f9970  Havok/common/serialize/util/hkserializemultimap.inl:33
namespace ns_hkSerializeMultiMap_insert_uint64 {
typedef uint32_t hkUint32;
typedef hkUint32 hkBool32;
typedef unsigned __int64 hkUlong;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};


template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    VAL getWithDefault(KEY key, VAL def) const;

    hkBool32 insert(hkMemoryAllocator& alloc, KEY key, VAL val);

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}

template<typename KEY, typename VAL, typename OPS, typename Allocator>
class hkMap : public hkMapBase<KEY, VAL, OPS>
{
public:
    hkBool32 insert(KEY key, VAL val) { return hkMapBase<KEY, VAL, OPS>::insert(Allocator::get(this), key, val); }
};

template<typename K, typename V, typename Allocator>
class hkPointerMap
{
public:
    V getWithDefault(K key, V def) const { return V(m_map.getWithDefault(hkUlong(key), hkUlong(def))); }

    hkBool32 insert(K key, V val) { return m_map.insert(hkUlong(key), hkUlong(val)); }

    hkMap<hkUlong, hkUlong, hkMapOperations<hkUlong>, Allocator> m_map;
};


template<typename K, typename V, typename M>
class hkSerializeMultiMap
{
public:
    struct Value
    {
        V   value;
        int next;
    };

    // Adds v to the front of the chain of k.
    // src: PC_PDB_2019 0x1417f9970
    hkBool32 insert(K k, const V& v)
    {
        int next = m_indexMap.getWithDefault(k, -1);
        int i = getFreeIndex();
        Value& slot = m_valueChain[i];
        slot.value = v;
        slot.next = next;
        return m_indexMap.insert(k, i);
    }

protected:
    int getFreeIndex();

public:
    hkArray<Value, hkContainerHeapAllocator> m_valueChain;
    M m_indexMap;
    int m_freeChainStart;
};

template hkBool32 hkSerializeMultiMap<unsigned __int64, int, hkPointerMap<unsigned __int64, int, hkContainerHeapAllocator> >::insert(unsigned __int64 k, const int& v);
}   // namespace ns_hkSerializeMultiMap_insert_uint64

// @f4 0x1417f9a30  Havok/common/base/container/stringmap/hkstringmap.h:161
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_isValid(void*, void*);

void* hkStringMap_hkDataClassImpl_hkContainerHeapAllocator_isValid(void* apArg1, void* apArg2)
{
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_isValid(apArg1, apArg2);
    return apArg2;
}

// @f4 0x1417f9a90  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_pushBack_hkVersionPatchManager {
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
}   // namespace ns_hkArray_pushBack_hkVersionPatchManager

// @f4 0x1417f9af0  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_UidItem_hkContainerHeapAllocator_pushBack {
struct UidItem
{
    uint64_t uid;
    uint64_t unknown008;
};

struct Array
{
    UidItem* entries;
    int32_t count;
    int32_t capacityAndFlags;
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];

void hkArrayUtil_reserveMore(unsigned char* allocator, Array* array, int entrySize);

void hkArray_UidItem_hkContainerHeapAllocator_pushBack(Array* array, const UidItem* e)
{
    if (array->count == (array->capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, array, sizeof(UidItem));
    UidItem* entry = array->entries + array->count;
    if (entry != nullptr)
    {
        entry->uid = e->uid;
        entry->unknown008 = e->unknown008;
    }
    array->count++;
}
}   // namespace ns_hkArray_UidItem_hkContainerHeapAllocator_pushBack

// @f4 0x1417f9b70  Havok/common/base/container/stringmap/hkstringmap.h:112
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_remove_uint64(void*, void*);

void* hkStringMap_hkDataClassImpl_hkContainerHeapAllocator_remove(void* apArg1, void* apArg2)
{
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_remove_uint64(apArg1, apArg2);
    return apArg2;
}

// @f4 0x1417f9c10  Havok/common/base/container/array/hkarray.h:347
namespace ns_hkArray_ClassVersion_hkContainerHeapAllocator_reserveExactly {
struct Source
{
    uint64_t unk00;
    uint32_t unk08;
    uint32_t count;
};

extern const char hkContainerHeapAllocator_s_alloc[];

void hkArrayUtil_reserve(void* dest, const char* format, Source* source, int index, int size);

uint32_t* hkArray_ClassVersion_hkContainerHeapAllocator_reserveExactly(Source* source, uint32_t* dest, int size)
{
    if ((int)(source->count & 0x3fffffff) < size)
    {
        hkArrayUtil_reserve(dest, hkContainerHeapAllocator_s_alloc, source, size, 0x10);
        return dest;
    }

    *dest = 0;
    return dest;
}
}   // namespace ns_hkArray_ClassVersion_hkContainerHeapAllocator_reserveExactly

// @f4 0x1417f9c60  Havok/common/base/container/array/hkarray.h:349
namespace ns_hkArray_int_hkContainerHeapAllocator_setSize_hkVersionPatchManager {


class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // Copies tcopy into n elements (the POD path assigns).
    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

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

    // Resizes to n elements, filling new ones with a copy of fill.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void _setSize(hkMemoryAllocator& alloc, int n, const T& fill)
    {
        _reserve(alloc, n);
        const int numToAdd = n - m_size;
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, numToAdd, fill);
        m_size = n;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};


struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // src: PC_PDB_2019 0x1417f9c60
    void setSize(int size, const T& fill)
    {
        this->_setSize(Allocator::get(this), size, fill);
    }
};

template void hkArray<int, hkContainerHeapAllocator>::setSize(int n, int const& fill);
}   // namespace ns_hkArray_int_hkContainerHeapAllocator_setSize_hkVersionPatchManager

// @f4 0x1417f9d00  Havok/common/base/container/array/hkarray.h:348
namespace ns_hkArray_hkVersionPatchManager_PatchInfo_hkContainerHeapAllocator_setSize {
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

// src: PC_PDB_2019 0x1417f9d00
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
}   // namespace ns_hkArray_hkVersionPatchManager_PatchInfo_hkContainerHeapAllocator_setSize

// @f4 0x1417f9d60  Havok/common/base/container/array/hkarray.h:348
namespace ns_hkArray_hkDataClass_MemberInfo_hkContainerHeapAllocator_setSize {
struct hkDataClass_MemberInfo {
 void* m_name; void* field08; void* field10; void* field18;
 hkDataClass_MemberInfo():m_name(0),field08(0),field10(0),field18(0){}
};
// src: PC_PDB_2019 0x1417f9d60
void hkArray_hkDataClass_MemberInfo_hkContainerHeapAllocator_setSize(hkArray<hkDataClass_MemberInfo,hkContainerHeapAllocator>* self,int size){self->setSize(size);}
}   // namespace ns_hkArray_hkDataClass_MemberInfo_hkContainerHeapAllocator_setSize

// @f4 0x1417f9df0  Havok/common/base/container/array/hkarray.inl:590
void hkArray_hkVersionPatchManager_PatchInfo_hkContainerHeapAllocator_swap(uint64_t *self,uint64_t *a)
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

// @f4 0x1417f9e20  Havok/common/serialize/version/hkVersionPatchManager.cpp:566
namespace ns_HeapArray_UidItem_top {
// src: PC_PDB_2019 0x1417f9e20  HeapArray<UidItem>::top
struct HeapArray
{
    void* topPtr;             // 0x00
    void* top() const;
};

void* HeapArray::top() const
{
    return topPtr;
}
}   // namespace ns_HeapArray_UidItem_top

// @f4 0x142ae1e50  Havok/common/serialize/version/hkVersionPatchManager.cpp:29
extern "C" {
    extern void* hkSingletonInitList_2;
    extern void* hkSingletonRegisterhkVersionPatchManager_m_next;
    extern float hkSingletonRegisterhkVersionPatchManager;
}

void init_hkSingletonRegisterhkVersionPatchManager() {
    void* temp = hkSingletonInitList_2;
    hkSingletonRegisterhkVersionPatchManager_m_next = temp;
    hkSingletonInitList_2 = (void*)&hkSingletonRegisterhkVersionPatchManager;
}
