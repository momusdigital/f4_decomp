// Functions of Havok/common/serialize/data/dict/hkDataObjectDict in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <new>
#include <stdint.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <limits.h>
#include "shared/HkReferencedObject.h"
#include "shared/Pointer.h"
#include "shared/Scaleform_ArrayDataBase_GetCapacity_ButtonActionBase_Object.h"
#include "shared/SharedObject.h"
#include "shared/hkStringMapOperations.h"
#include "shared/Alloc.h"
#include "fields/hkDataWorldDict.h"
#include "fields/CstringArrayImplementation.h"
#include "fields/hkDataClassDict.h"
#include "fields/hkDataObjectDict.h"
#include "types/hkDataObjectImpl.h"
#include "types/hkDataObjectDict.h"
#include "types/hkDataArrayImpl.h"
#include "types/hkDataClassImpl.h"
#include "types/hkDataObject_Value.h"
#include "types/hkDataRefCounted.h"
#include "types/hkDataWorld.h"
#include "types/StructArrayImplementation.h"
#include "types/hkTypeManager.h"
#include "types/hkDataWorldDict.h"
#include "types/hkClass.h"
#include "types/hkClassMemberAccessor.h"
#include "types/hkStridedBasicArray.h"
#include "types/hkDataClass_MemberInfo.h"
#include "types/ArrayOfTuplesImplementation.h"

// @f4 0x1417ca660  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:3228
namespace ns_hkDataWorldDict_ctor_hkMemoryAllocator {
struct hkDataWorldDict;
struct Object2;
struct hkMemoryAllocator;

struct hkDataWorldDict
{
    void* m0; // +0x0
    unsigned int m_memSizeAndRefCount; // +0x8
    uint8_t padc[0x4];
    void* m_tracker; // +0x10
    void* m_allocator; // +0x18
    unsigned char m20; // +0x20
};

struct Object2
{
    uint8_t pad0[0x58];
    hkMemoryAllocator* m58; // +0x58
};

struct hkMemoryAllocator
{
    virtual void vf0();
    virtual void* blockAlloc(int);
};

extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char hkDataWorldDict_vftable[];
void* hkDataWorldDict_ObjectTracker_ctor(void*, void*);
void hkTypeManager_ctor(void*, void*);
extern "C" __declspec(dllimport) Object2* __stdcall TlsGetValue(int);

void* hkDataWorldDict_ctor(hkDataWorldDict* apArg1, hkMemoryAllocator* mall)
{
    apArg1->m_memSizeAndRefCount = 0xffff0001;
    apArg1->m0 = hkDataWorldDict_vftable;
    hkTypeManager_ctor(&apArg1->m20, mall);
    apArg1->m_allocator = mall;
    Object2* result2 = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void* result3 = result2->m58->blockAlloc(0xb8);
    if (result3 != 0)
    {
        void* result4 = hkDataWorldDict_ObjectTracker_ctor(result3, apArg1->m_allocator);
        apArg1->m_tracker = result4;
        return apArg1;
    }
    apArg1->m_tracker = 0;
    return apArg1;
}
}   // namespace ns_hkDataWorldDict_ctor_hkMemoryAllocator

// @f4 0x1417ca6f0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:3234
namespace ns_hkDataWorldDict_dtor {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t hkBaseObject_vftable[];
extern uint8_t hkDataWorldDict_vftable[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkDataWorldDict_ObjectTracker_dtor(uint64_t);
extern void hkTypeManager_dtor(uint64_t);

void hkDataWorldDict_dtor(uint64_t *self)
{
  int64_t value1;
  int64_t value2;

  value1 = self[2];
  *self = reinterpret_cast<uint64_t>(hkDataWorldDict_vftable);
  if (value1 != 0) {
    hkDataWorldDict_ObjectTracker_dtor((uint64_t)(value1));
    value2 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value2 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value2 + 0x58)), (uint64_t)(value1), (uint64_t)(0xb8));
  }
  hkTypeManager_dtor((uint64_t)(self + 4));
  *self = reinterpret_cast<uint64_t>(hkBaseObject_vftable);
  return;
}
}   // namespace ns_hkDataWorldDict_dtor

// @f4 0x1417ca760  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:3239
int64_t * hkDataWorldDict_getContents(int64_t argument1,int64_t *argument2)
{
  int64_t value1;

  value1 = *(int64_t *)(*(int64_t *)(argument1 + 0x10) + 0x48);
  *argument2 = value1;
  if (value1 != 0) {
    *(short *)(value1 + 8) = *(short *)(value1 + 8) + 1;
    *(int *)(value1 + 0xc) = *(int *)(value1 + 0xc) + 1;
  }
  return argument2;
}

// @f4 0x1417caa00  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:3244
namespace ns_hkDataWorldDict_newObject {
extern DWORD hkMemoryRouter_s_memoryRouter;



class hkDataRefCounted
{
public:
    hkDataRefCounted() : m_memSizeAndRefCount(0xffff0000), m_count(0) {}
    virtual ~hkDataRefCounted();

    void addExternalReference() const { ++m_count; }

    static void* operator new(size_t numBytes) { return hkMemoryRouter::getInstance().heap().blockAlloc((int)numBytes); }
    static void operator delete(void* p);

    uint32_t m_memSizeAndRefCount;
    mutable int m_count;
};

class hkDataClassImpl : public hkDataRefCounted
{
};

class hkDataClassDict : public hkDataClassImpl
{
};

// A counted reference: adds one when set.
template <class T>
class hkDataRefPtr
{
public:
    hkDataRefPtr(T* p)
    {
        if (p)
            p->addExternalReference();
        m_pntr = p;
    }

    T* m_pntr;
};

class hkDataClass
{
public:
    hkDataClassImpl* getImpl() const { return m_impl; }

    hkDataClassImpl* m_impl;
};

class hkDataObjectImpl : public hkDataRefCounted
{
public:
    virtual void getHandle();
    virtual hkDataClassImpl* getClass() const = 0;
};

class hkDataObjectDict : public hkDataObjectImpl
{
public:
    struct MemberData;

    hkDataObjectDict(hkDataClassDict* klass, bool createdDuringPatching)
        : m_class(klass), m_memberData(0), m_size(0), m_capacityAndFlags(0x80000000), m_createdDuringPatching(createdDuringPatching)
    {
    }

    virtual hkDataClassImpl* getClass() const;

    hkDataRefPtr<hkDataClassDict> m_class;
    MemberData* m_memberData;
    int m_size;
    int m_capacityAndFlags;
    int m_createdDuringPatching;
};

template <class K, class V, class Map>
class hkSerializeMultiMap
{
public:
    unsigned int insert(K k, const V& v);
};



class hkDataWorld
{
public:
    virtual ~hkDataWorld();
    virtual void v08();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void newClass();
    virtual hkDataObjectImpl* newObject(const hkDataClass& klass, bool createdDuringPatching) const = 0;

    uint64_t unk08;
};

class hkDataWorldDict : public hkDataWorld
{
public:
    // Keeps every object made in the world, by class, and the first one made.
    class ObjectTracker
    {
    public:
        void trackObject(hkDataObjectImpl* obj)
        {
            m_objectsFromClass.insert(static_cast<hkDataClassDict*>(obj->getClass()), static_cast<hkDataObjectDict*>(obj));
            if (!m_topLevelObject)
                m_topLevelObject = obj;
        }

        uint64_t unk00;
        uint64_t unk08;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
        uint64_t unk28;
        uint64_t unk30;
        uint64_t unk38;
        uint64_t unk40;
        hkDataObjectImpl* m_topLevelObject;
        hkSerializeMultiMap<hkDataClassDict*, hkDataObjectDict*, hkPointerMap<hkDataClassDict*, int, hkContainerHeapAllocator> > m_objectsFromClass;
    };

    virtual hkDataObjectImpl* newObject(const hkDataClass& klass, bool createdDuringPatching) const;

    ObjectTracker* m_tracker;
    hkMemoryAllocator* m_allocator;
    hkTypeManager m_typeManager;
};

// src: PC_PDB_2019 0x1417caa00
hkDataObjectImpl* hkDataWorldDict::newObject(const hkDataClass& klass, bool createdDuringPatching) const
{
    hkDataObjectDict* obj = new hkDataObjectDict(static_cast<hkDataClassDict*>(klass.getImpl()), createdDuringPatching);
    obj->addExternalReference();
    m_tracker->trackObject(obj);
    return obj;
}
}   // namespace ns_hkDataWorldDict_newObject

// @f4 0x1417caad0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:3303
namespace ns_hkDataWorldDict_getType {
struct Object;

struct Object
{
    int m0; // +0x0
};


Object* hkDataWorldDict_getType(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 1;
    return apArg2;
}
}   // namespace ns_hkDataWorldDict_getType

// @f4 0x1417caae0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:3309
namespace ns_hkDataWorldDict_findAllClasses {


void hkDataWorldDict_ObjectTracker_findTrackedClasses(void*);

void hkDataWorldDict_findAllClasses(hkDataWorldDict* apArg1)
{
    hkDataWorldDict_ObjectTracker_findTrackedClasses(apArg1->m_tracker);
}
}   // namespace ns_hkDataWorldDict_findAllClasses

// @f4 0x1417caaf0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:3419
namespace ns_hkDataWorldDict_findClass {
// src: PC_PDB_2019 0x1417caaf0



template <typename Ops, typename Alloc>
class hkCachedHashMap
{
public:
    unsigned __int64 getWithDefault(unsigned __int64 key, unsigned __int64 defaultValue) const;

private:
    void* m_elem;
    int m_numElems;
    int m_hashMod;
    Ops m_ops;
};

class ObjectTracker
{
public:
    void* m_unknown;
    hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_classMap;
};


class hkDataWorldDict : public hkDataWorld
{
public:
    virtual hkDataClassImpl* findClass(const char* name) const;

private:
    ObjectTracker* m_tracker;
};

hkDataClassImpl* hkDataWorldDict::findClass(const char* name) const
{
    ObjectTracker* tracker = m_tracker;
    return name ? (hkDataClassImpl*)tracker->m_classMap.getWithDefault((unsigned __int64)name, 0) : 0;
}
}   // namespace ns_hkDataWorldDict_findClass

// @f4 0x1417cab10  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:3314
namespace ns_hkDataWorldDict_wrapClass {
extern "C" const char str_typeName[];
extern "C" const char* s_hkDataObjectTypeAttributeID;


struct hkTypeManager
{
    void* m_vtable;
    unsigned int m_memSizeAndExternalCount;
    int m_count;
    void* m_homogenousClass;
    struct Type {};
    Type* m_builtInTypes[10];
};

struct hkDataRefCounted
{
    void** m_vtable;
    unsigned int m_memSizeAndExternalCount;
    int m_count;
};

struct hkDataClassImpl : hkDataRefCounted {};
struct hkDataWorldDict;

struct hkCachedHashMap
{
    void* m_elem;
    int m_numElems;
    int m_hashMod;
    void* m_operations;
};
struct hkStringMap
{
    hkCachedHashMap m_map;
};
struct InternedStringHandle
{
    const char* m_cachedString;
};
struct hkDataClassDict : hkDataClassImpl
{
    struct MemberInfo
    {
        InternedStringHandle m_name;
        union { void* m_default; __int64 m_defaultInt; };
        hkTypeManager::Type* m_type;
        const void* m_valuePtr;
    };
    struct Array
    {
        MemberInfo* m_data;
        int m_size;
        int m_capacityAndFlags;
    };
    hkDataWorldDict* m_world;
    InternedStringHandle m_name;
    int m_version;
    struct Ref { hkDataClassImpl* m_pntr; } m_parent;
    struct PointerArray { void** m_data; int m_size; int m_capacityAndFlags; } m_enums;
    Array m_memberInfo;
    Array m_hiddenMemberInfo;
};

struct hkDataWorldDict : hkDataWorld
{
    struct ObjectTracker
    {
        hkMemoryAllocator* m_allocator;
        hkStringMap m_classes;
        struct MultiMap
        {
            struct Array { void* m_data; int m_size; int m_capacityAndFlags; } m_values;
            struct Map { void* m_data; int m_size; int m_capacityAndFlags; } m_index;
            int m_freeChainStart;
        } m_derivedFromParent;
        void* m_topLevelObject;
        MultiMap m_objectsFromClass;
        hkStringMap m_interns;
        hkStringMap m_internedClassNames;
        struct Map { void* m_data; int m_size; int m_capacityAndFlags; } m_arraysFromClass;
    };
    ObjectTracker* m_tracker;
    hkMemoryAllocator* m_allocator;
    hkTypeManager m_typeManager;

    hkDataClassImpl* wrapClass(const hkClass& klass);
};


extern "C"
{
int hkClass_getDescribedVersion(const hkClass*);
const char* hkClass_getName(const hkClass*);
const hkClass* hkClass_getParent(const hkClass*);
const hkClassMember* hkClass_getDeclaredMember(const hkClass*, int);
int hkClass_getNumDeclaredMembers(const hkClass*);
const void* hkClass_getAttribute(const hkClass*, const char*);
const hkClass* hkClassMember_getClass(const hkClassMember*);
int hkClassMember_getCstyleArraySize(const hkClassMember*);
const void* hkClassMember_getAttribute(const hkClassMember*, const char*);
void* hkCachedHashMap_getWithDefault_hkContainerHeapAllocator(void*, const char*, int);
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert(void*, const char*, unsigned __int64);
hkDataClassDict* hkDataClassDict_ctor(hkDataClassDict*, hkDataWorldDict*, const char*, int);
void hkDataWorldDict_ObjectTracker_trackClass(void*, hkDataClassDict*);
hkTypeManager::Type* hkDataObjectUtil_getTypeFromMemberTypeClassName(hkTypeManager*, int, int, const char*, int);
void hkClassMemberAccessor_ctor_hkVariant(hkClassMemberAccessor*, const void*, const char*);
const char** hkClassMemberAccessor_asCstring(hkClassMemberAccessor*, int);
void hkArrayUtil_reserveMore(hkMemoryAllocator*, void*, int);
__int64 hkString_strDup(const char*);
}

// src: PC_PDB_2019 0x1417cab10
hkDataClassImpl* hkDataWorldDict::wrapClass(const hkClass& klass)
{
    hkClass* classInfo = const_cast<hkClass*>(&klass);
    hkDataClassDict* allocation = static_cast<hkDataClassDict*>(hkMemoryRouter::getInstance().heap().blockAlloc(96));
    hkDataClassDict* result;
    if (allocation != 0)
        result = hkDataClassDict_ctor(allocation, this, hkClass_getName(classInfo), hkClass_getDescribedVersion(classInfo));
    else
        result = 0;
    if (hkClass_getParent(classInfo) != 0)
    {
        const hkClass* parentClass = hkClass_getParent(classInfo);
        const char* parentName = hkClass_getName(parentClass);
        hkDataWorldDict::ObjectTracker* tracker = m_tracker;
        hkDataClassDict* found = parentName != 0 ? static_cast<hkDataClassDict*>(hkCachedHashMap_getWithDefault_hkContainerHeapAllocator(&tracker->m_classes.m_map, parentName, 0)) : 0;
        hkDataClassDict* parent = found ? found : static_cast<hkDataClassDict*>(wrapClass(*hkClass_getParent(classInfo)));
        if (parent != 0)
            ++parent->m_count;
        hkDataClassImpl* oldParent = result->m_parent.m_pntr;
        if (oldParent != 0 && --oldParent->m_count == 0)
            reinterpret_cast<void (__fastcall *)(hkDataClassImpl*, int)>(oldParent->m_vtable[0])(oldParent, 1);
        result->m_parent.m_pntr = parent;
    }
    ++result->m_count;
    hkDataWorldDict_ObjectTracker_trackClass(m_tracker, result);
    int memberIndex = 0;
    if (hkClass_getNumDeclaredMembers(classInfo) > 0)
    {
        hkDataClassDict::Array* members = &result->m_memberInfo;
        hkClassMemberAccessor attrTypeName;
        hkClassMemberAccessor classAttrTypeName;
        for (;;)
        {
            const hkClassMember* member = hkClass_getDeclaredMember(classInfo, memberIndex);
            unsigned short memberFlags = member->getFlags().get();
            hkTypeManager::Type* type = m_typeManager.m_builtInTypes[1];
            if (((unsigned char)((unsigned int)memberFlags >> 10) & 1) == 0)
            {
                const hkClass* memberClass = hkClassMember_getClass(member);
                const char* typeName = 0;
                if (memberClass != 0)
                {
                    typeName = hkClass_getName(memberClass);
                    const void* attribute = hkClassMember_getAttribute(member, s_hkDataObjectTypeAttributeID);
                    if (attribute != 0)
                    {
                        hkClassMemberAccessor_ctor_hkVariant(&attrTypeName, attribute, str_typeName);
                        typeName = *hkClassMemberAccessor_asCstring(&attrTypeName, 0);
                    }
                    else
                    {
                        attribute = hkClass_getAttribute(memberClass, s_hkDataObjectTypeAttributeID);
                        if (attribute != 0)
                        {
                            hkClassMemberAccessor_ctor_hkVariant(&classAttrTypeName, attribute, str_typeName);
                            typeName = *hkClassMemberAccessor_asCstring(&classAttrTypeName, 0);
                        }
                    }
                }
                type = hkDataObjectUtil_getTypeFromMemberTypeClassName(&m_typeManager, member->getType(), member->getSubType(), typeName, hkClassMember_getCstyleArraySize(member));
            }
            const char* name = member->getName();
            hkCachedHashMap* tracker = reinterpret_cast<hkCachedHashMap*>(m_tracker);
            const char* cachedName;
            if (name != 0)
            {
                cachedName = static_cast<const char*>(hkCachedHashMap_getWithDefault_hkContainerHeapAllocator(&tracker[5], name, 0));
                if (cachedName == 0)
                {
                    cachedName = reinterpret_cast<const char*>(hkString_strDup(name));
                    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert(&tracker[5], cachedName, reinterpret_cast<unsigned __int64>(cachedName));
                }
            }
            else
                cachedName = 0;
            if (members->m_size == (members->m_capacityAndFlags & 0x3FFFFFFF))
                hkArrayUtil_reserveMore(result->m_world->m_allocator, &members->m_data, 32);
            const char** cachedString = &members->m_data[members->m_size].m_name.m_cachedString;
            if (cachedString != 0)
            {
                cachedString[0] = cachedName;
                cachedString[1] = 0;
                cachedString[2] = reinterpret_cast<const char*>(type);
                cachedString[3] = 0;
            }
            ++members->m_size;
            ++memberIndex;
            if (memberIndex >= hkClass_getNumDeclaredMembers(&klass))
                return result;
        }
    }
    return result;
}
}   // namespace ns_hkDataWorldDict_wrapClass

// @f4 0x1417cb140  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:3429
namespace ns_hkDataWorldDict_renameClass {
// src: PC_PDB_2019 0x1417cb140
// hkDataWorldDict::renameClass, Havok/Common/Serialize/Data/Dict/hkDataObjectDict.cpp

typedef unsigned long long hkUint64;


class hkDataClass {
public:
    const char* getName() const { return m_impl->getName(); }

    hkDataClassImpl* m_impl;
};

class ObjectTracker;


class hkDataWorldDict {
public:
    virtual void renameClass(hkDataClass& klass, char const* newName);

    void* m_unk08;
    ObjectTracker* m_tracker;
    hkMemoryAllocator* m_allocator;
    hkTypeManager m_typeManager;
};

class ObjectTracker {
public:
    void* m_unk00;
    void* m_unk08;
    void* m_unk10;
    void* m_unk18;
    void* m_unk20;
    void* m_unk28;
    void* m_unk30;
    void* m_unk38;
    void* m_unk40;
    void* m_unk48;
    void* m_unk50;
    void* m_unk58;
    void* m_unk60;
    void* m_unk68;
    void* m_unk70;
    hkUint64 m_nameMap;
};

hkUint64 hkCachedHashMap_getWithDefault_hkContainerHeapAllocator(void const* map, hkUint64 key, hkUint64 def);
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert(void* map, hkUint64 key, hkUint64 value);
char* hkString_strDup(char const* string);
void* hkTypeManager_getClass(void const* typeManager, char const* name);
void hkTypeManager_renameClass(void* typeManager, char const* oldName, char const* newName);
void hkDataWorldDict_ObjectTracker_retrackRenamedClass(ObjectTracker* tracker, char const* oldName, char const* newName);

void hkDataWorldDict::renameClass(hkDataClass& klass, char const* newName)
{
    char const* const oldName = klass.getName();
    ObjectTracker* tracker = m_tracker;
    char const* current;

    if (oldName)
    {
        current = (char const*)hkCachedHashMap_getWithDefault_hkContainerHeapAllocator(&tracker->m_nameMap, (hkUint64)oldName, 0);
        if (!current)
        {
            current = hkString_strDup(oldName);
            hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert(&tracker->m_nameMap, (hkUint64)current, (hkUint64)current);
        }
    }
    else
    {
        current = 0;
    }

    if (hkTypeManager_getClass(&m_typeManager, current))
    {
        hkTypeManager_renameClass(&m_typeManager, current, newName);
    }

    hkDataWorldDict_ObjectTracker_retrackRenamedClass(m_tracker, current, newName);
}
}   // namespace ns_hkDataWorldDict_renameClass

// @f4 0x1417cb200  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:3445
namespace ns_hkDataWorldDict_removeClass {
struct hkDataClass;
struct hkDataClassImpl;
struct hkDataWorldDict;

struct hkDataClass
{
    hkDataClassImpl* m_impl; // +0x0
};

struct hkDataClassImpl
{
    virtual void vf0(int);
    virtual void getWorld();
    virtual void* getName(hkDataClass*);
    uint8_t pad8[0x4];
    int m_count; // +0xc
};

struct hkDataWorldDict
{
    uint8_t pad0[0x10];
    void* m_tracker; // +0x10
    uint8_t pad18[0x8];
    unsigned char m20; // +0x20
};

void hkDataWorldDict_ObjectTracker_untrackClass(void*, void*);
void hkTypeManager_removeClass(void*, void*);
void* hkTypeManager_getClass(void*, void*);

void hkDataWorldDict_removeClass(hkDataWorldDict* apArg1, hkDataClass& klass)
{
    void* result = klass.m_impl->getName(&klass);
    void* result2 = hkTypeManager_getClass(&apArg1->m20, result);
    if (result2 != 0)
    {
        hkTypeManager_removeClass(&apArg1->m20, result2);
    }
    hkDataClassImpl* value4 = klass.m_impl;
    klass.m_impl = 0;
    hkDataWorldDict_ObjectTracker_untrackClass(apArg1->m_tracker, value4);
    if (--value4->m_count == 0)
    {
        value4->vf0(1);
    }
}
}   // namespace ns_hkDataWorldDict_removeClass

// @f4 0x1417cb280  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:3461
namespace ns_hkDataWorldDict_setClassVersion {
class hkDataWorldDict;
struct hkDataClass;
struct Object2;

struct hkDataClass
{
    Object2* m_impl; // +0x0
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};


void* hkDataWorldDict_setClassVersion(hkDataWorldDict* apArg1, hkDataClass& klass, int newVersion)
{
    void* value = klass.m_impl;
    klass.m_impl->m20 = newVersion;
    return value;
}
}   // namespace ns_hkDataWorldDict_setClassVersion

// @f4 0x1417cb290  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:3467
namespace ns_hkDataWorldDict_setClassParent {
struct hkDataClass;
struct Object2;
struct Object3;
struct hkDataRefCounted;

struct hkDataClass
{
    Object2* m_impl; // +0x0
};

struct Object2
{
    virtual void vf0();
    virtual void getWorld();
    virtual void getName();
    virtual void getVersion();
    virtual void* getParent(hkDataClass*, void*);
    uint8_t pad8[0x20];
    hkDataRefCounted* m28; // +0x28
};

struct Object3
{
    hkDataClassImpl* m0; // +0x0
};


struct hkDataRefCounted
{
    virtual void vf0(int);
    uint8_t pad8[0x4];
    int m_count; // +0xc
};


void hkDataWorldDict_ObjectTracker_retrackDerivedClass(void*, void*, void*);

void hkDataWorldDict_setClassParent(hkDataWorldDict* apArg1, hkDataClass& klass, Object3* parent)
{
    void* result = klass.m_impl->getParent(&klass, parent);
    void* value4 = parent->m0;
    Object2* value5 = klass.m_impl;
    if (parent->m0 != 0)
    {
        void* value2 = parent->m0;
        void* value3 = klass.m_impl;
        ++parent->m0->m_count;
        value4 = value2;
        value5 = (Object2*)value3;
    }
    if (value5->m28 != 0)
    {
        hkDataRefCounted* value6 = value5->m28;
        if (--value5->m28->m_count == 0)
        {
            value6->vf0(1);
        }
    }
    value5->m28 = (hkDataRefCounted*)value4;
    hkDataWorldDict_ObjectTracker_retrackDerivedClass(apArg1->m_tracker, result, klass.m_impl);
}
}   // namespace ns_hkDataWorldDict_setClassParent

// @f4 0x1417cb320  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:3477
namespace ns_hkDataWorldDict_addClassMember {
struct Result
{
    uint64_t unk00;
};

struct ObjectTracker
{
    uint64_t unk00;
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
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
};

struct hkDataWorldDict
{
    uint64_t unk00;
    uint64_t unk08;
    ObjectTracker* m_tracker;
};

struct hkDataClassDict
{
    virtual void unk00() = 0;
    virtual void getWorld() = 0;
    virtual void getName() = 0;
    virtual void getVersion() = 0;
    virtual void getParent() = 0;
    virtual void isSuperClass() = 0;
    virtual void getNumDeclaredMembers() = 0;
    virtual void getDeclaredMemberInfo() = 0;
    virtual int getDeclaredMemberIndexByName(void* arg) = 0;
};

struct LocalValue
{
    uint64_t value;
};

Result* hkCachedHashMap_getWithDefault_hkContainerHeapAllocator(uint64_t* entry, void* arg, int flags);
Result* hkString_strDup(void* arg);
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert(uint64_t* entry, Result* first, Result* second);
void hkDataClassDict_removeMember(hkDataClassDict* object, LocalValue* local, Result* result);
void hkDataClassDict_addMember(hkDataClassDict* object, Result* result, void* arg4, void* arg5);

void hkDataWorldDict_addClassMember(hkDataWorldDict* outer, hkDataClassDict** klass, void* name, void* type, void* valuePtr)
{
    hkDataClassDict* object = *klass;
    ObjectTracker* container = outer->m_tracker;
    Result* result;

    if (name != 0) {
        result = hkCachedHashMap_getWithDefault_hkContainerHeapAllocator(&container->unk78, name, 0);
        if (result == nullptr) {
            result = hkString_strDup(name);
            hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert(&container->unk78, result, result);
        }
    } else {
        result = nullptr;
    }

    if (object->getDeclaredMemberIndexByName(name) != -1) {
        LocalValue local;
        hkDataClassDict_removeMember(object, &local, result);
    }

    hkDataClassDict_addMember(object, result, type, valuePtr);
}
}   // namespace ns_hkDataWorldDict_addClassMember

// @f4 0x1417cb9f0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:3492
namespace ns_hkDataWorldDict_setClassMemberDefault {
struct hkDataClass;
struct hkDataWorldDict;
struct ObjectTracker;
struct Object4;
struct Object5;

struct hkDataClass
{
    hkDataClassImpl* m_impl; // +0x0
};

struct hkDataWorldDict
{
    uint8_t pad0[0x10];
    ObjectTracker* m_tracker; // +0x10
};

struct ObjectTracker
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

struct Object4
{
    uint8_t pad0[0x40];
    void* m40; // +0x40
    int m48; // +0x48
};

struct Object5
{
    void* m0; // +0x0
};

void* hkString_strDup(void*);
void* hkCachedHashMap_getWithDefault_hkContainerHeapAllocator(void*, void*, int, void*);
void* hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert(void*, void*, void*);

void* hkDataWorldDict_setClassMemberDefault(hkDataWorldDict* apArg1, hkDataClass& klass, void* name, void* valuePtr)
{
    ObjectTracker* tracker = apArg1->m_tracker;
    void* arg2Value = (&klass.m_impl)[0];
    void* result2;
    void* value7;
    void* result;
    Object4* value11;
    void* value19;
    void* value10;
    if (name)
    {
        result = hkCachedHashMap_getWithDefault_hkContainerHeapAllocator(&tracker->m78, name, 0, valuePtr);
        if (result != 0)
        {
            value10 = result;
            value11 = (Object4*)arg2Value;
            goto L_61;
        }
        result2 = hkString_strDup(name);
        hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert(&tracker->m78, result2, result2);
        value7 = result2;
    }
    else
    {
        value7 = 0;
    }
    value10 = value7;
    value11 = (Object4*)arg2Value;
    L_61: ;
    int value18;
    for (value18 = value11->m48 - 1; value18 >= 0; --value18)
    {
        if (*(void**)((uint8_t*)value11->m40 + ((__int64)value18 << 5)) == value10)
            goto L_93;
    }
    value18 = -1;
    L_93: ;
    value19 = (&value11->m40)[0];
    (*(void**)((uint8_t*)value11->m40 + ((__int64)value18 << 5) + 0x18)) = valuePtr;
    return value19;
}
}   // namespace ns_hkDataWorldDict_setClassMemberDefault

// @f4 0x1417cbab0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:3424
int64_t * hkDataWorldDict_findObject(uint64_t argument1,int64_t *argument2,int64_t *argument3)
{
  int64_t value1;

  value1 = *argument3;
  *argument2 = value1;
  if (value1 != 0) {
    *(short *)(value1 + 8) = *(short *)(value1 + 8) + 1;
    *(int *)(value1 + 0xc) = *(int *)(value1 + 0xc) + 1;
  }
  return argument2;
}

// @f4 0x1417cbad0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:3548
namespace ns_hkDataWorldDict_castObject {
struct hkDataClass;
struct hkDataObject;

struct hkDataClass
{
    hkDataClassImpl* m_impl; // +0x0
};

struct hkDataObject
{
    hkDataObjectImpl* m_impl; // +0x0
};


void hkDataWorldDict_ObjectTracker_retractCastedObject(void*, void*, void*);

void hkDataWorldDict_castObject(hkDataWorldDict* apArg1, hkDataObject& obj, const hkDataClass& castClass)
{
    hkDataWorldDict_ObjectTracker_retractCastedObject(apArg1->m_tracker, obj.m_impl, castClass.m_impl);
}
}   // namespace ns_hkDataWorldDict_castObject

// @f4 0x1417cbaf0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:3562
namespace ns_hkDataWorldDict_findObjectsByBaseClass {
class hkDataWorldDict;
struct OutArray {
    void* data;
    int size;
    int capacity;
};

// src: PC_PDB_2019 0x1417cbaf0 (hkDataWorldDict::findObjectsByExactClass; name unverified)
extern "C" void hkDataWorldDict_ObjectTracker_findTrackedObjectsByBase(void* tracker, const char* className, int a, int b, OutArray* out);

void hkDataWorldDict_findObjectsByBaseClass(const hkDataWorldDict* self, const char* className, OutArray* objectsOut)
{
    void* tracker = *(void* *)&((fields::hkDataWorldDict *)self)->m_tracker;
    objectsOut->size = 0;
    hkDataWorldDict_ObjectTracker_findTrackedObjectsByBase(tracker, className, 1, 1, objectsOut);
}
}   // namespace ns_hkDataWorldDict_findObjectsByBaseClass

// @f4 0x1417cbb20  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:3557
namespace ns_hkDataWorldDict_findObjectsByExactClass {
struct ObjectTracker {
    unsigned long long opaque;
};

struct DataArray {
    void* data;   // +0x00
    int count;    // +0x08
};

struct hkDataWorldDict {
    unsigned long long pad00;  // +0x00
    unsigned long long pad08;  // +0x08
    ObjectTracker* m_tracker;  // +0x10
};

extern void hkDataWorldDict_ObjectTracker_findTrackedObjectsByBase(ObjectTracker* tracker, const char* className,
                          int zero, int one, DataArray* objectsOut);

// src: PC_PDB_2019 0x1417cbb20
void hkDataWorldDict_findObjectsByExactClass(const hkDataWorldDict* self, const char* className,
                   DataArray* objectsOut)
{
    ObjectTracker* tracker = self->m_tracker;
    DataArray* out = objectsOut;
    out->count = 0;
    hkDataWorldDict_ObjectTracker_findTrackedObjectsByBase(tracker, className, 0, 1, out);
}
}   // namespace ns_hkDataWorldDict_findObjectsByExactClass

// @f4 0x1417cbb50  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:2690
namespace ns_hkDataArrayDict_create {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Creates the dictionary-world array implementation that stores elements of a given type.

extern unsigned long hkMemoryRouter_s_memoryRouter;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* BlockAlloc(int32_t numBytes);
};

// Per-thread allocator set: the stack allocator object, then the temp and heap allocators.
struct hkMemoryRouter
{
    char stackAllocator[0x50];
    hkMemoryAllocator* temp;
    hkMemoryAllocator* heap;
};

inline void* AllocateBlock(int32_t numBytes)
{
    hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    return router->heap->BlockAlloc(numBytes);
}

enum SubType
{
    kSubType_Void = 0,
    kSubType_Invalid = 1,
    kSubType_Byte = 2,
    kSubType_Real = 3,
    kSubType_Int = 4,
    kSubType_Cstring = 5,
    kSubType_Class = 6,
    kSubType_Pointer = 7,
    kSubType_Array = 8,
    kSubType_Tuple = 9
};

struct Type
{
    int32_t subType;
    Type* parent;
};

int32_t hkTypeManager_Type_getTupleSize(const Type* type);
const char* hkTypeManager_Type_getTypeName(const Type* type);


class hkDataWorldDict
{
public:
    virtual ~hkDataWorldDict();
    virtual void Unk01();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void newClass();
    virtual void newObject();
    virtual void newArray();
    virtual void getType();
    virtual void getContents();
    virtual void findAllClasses();
    virtual hkDataClassImpl* FindClass(const char* name);
};


class hkDataRefCounted
{
public:
    hkDataRefCounted() : memSizeAndRefCount(0xffff0000), externalCount(0) {}
    virtual ~hkDataRefCounted();

    uint32_t memSizeAndRefCount;
    int32_t externalCount;
};

class hkDataArrayImpl : public hkDataRefCounted
{
public:
    virtual void getType();
    virtual void clear();
    virtual void reserve();
    virtual void SetSize(int32_t size);
    virtual void getSize();
    virtual void getClass();
    virtual void getWorld();
    virtual void asStridedBasicArray();
    virtual void getUnderlyingIntegerSize();
    virtual void swizzleObjectMember();
    virtual void asVec();
    virtual void setVec();
    virtual void asString();
    virtual void setString();
    virtual void asReal();
    virtual void setReal();
    virtual void asInt();
    virtual void setInt();
    virtual void asInt64();
    virtual void setInt64();
    virtual void asObject();
    virtual void setObject();
    virtual void asArray();
    virtual void SetArray(int32_t index, hkDataArrayImpl* value);
};

template <typename T>
struct BasicArrayImplementation : public hkDataArrayImpl
{
    BasicArrayImplementation(hkDataWorldDict* world, const Type* type) : world(world), type(type) {}

    hkArray<T> values;
    hkDataWorldDict* world;
    const Type* type;
};

struct ArrayArrayImplementation : public BasicArrayImplementation<hkDataArrayImpl*>
{
    ArrayArrayImplementation(hkDataWorldDict* world, const Type* type) : BasicArrayImplementation(world, type) {}
};

struct ByteArrayImplementation : public BasicArrayImplementation<unsigned char>
{
    ByteArrayImplementation(hkDataWorldDict* world, const Type* type) : BasicArrayImplementation(world, type) {}
};

struct RealArrayImplementation : public BasicArrayImplementation<float>
{
    RealArrayImplementation(hkDataWorldDict* world, const Type* type) : BasicArrayImplementation(world, type) {}
};

struct CstringArrayImplementation : public BasicArrayImplementation<char*>
{
    CstringArrayImplementation(hkDataWorldDict* world, const Type* type) : BasicArrayImplementation(world, type) {}
};

struct PointerArrayImplementation : public BasicArrayImplementation<hkDataObjectImpl*>
{
    PointerArrayImplementation(hkDataWorldDict* world, const Type* type) : BasicArrayImplementation(world, type) {}
};

struct VecArrayImplementation : public hkDataArrayImpl
{
    VecArrayImplementation(hkDataWorldDict* world, const Type* type) : world(world), type(type) {}

    hkArray<float> values;
    hkDataWorldDict* world;
    const Type* type;
};

struct VariableIntArrayImplementation : public hkDataArrayImpl
{
    VariableIntArrayImplementation(hkDataWorldDict* world) : world(world), lastIndex(0), wide(false) {}

    hkDataWorldDict* world;
    int32_t lastIndex;
    hkArray<int32_t> narrowValues;
    hkArray<int64_t> wideValues;
    bool wide;
};

hkDataArrayImpl* ArrayOfTuplesImplementation_ctor(void* memory, hkDataWorldDict* world, hkDataArrayImpl* elements, int32_t tupleSize);
hkDataArrayImpl* StructArrayImplementation_ctor(void* memory, hkDataWorldDict* world, const Type* type, hkDataClassImpl* klass,
                               int32_t size);

hkDataArrayImpl* hkDataArrayDict_create(hkDataWorldDict* world, const Type* t, int32_t size)
{
    switch (t->subType)
    {
    case kSubType_Array:
    {
        void* memory = AllocateBlock(sizeof(ArrayArrayImplementation));
        ArrayArrayImplementation* arrays = memory ? new (memory) ArrayArrayImplementation(world, t) : 0;
        arrays->SetSize(size);
        for (int32_t i = 0; i < size; ++i)
        {
            hkDataArrayImpl* element = hkDataArrayDict_create(world, t->parent, 0);
            arrays->SetArray(i, element);
        }
        return arrays;
    }
    case kSubType_Tuple:
    {
        const Type* elementType = t->parent;
        if (elementType->subType == kSubType_Real)
        {
            void* memory = AllocateBlock(sizeof(VecArrayImplementation));
            return memory ? new (memory) VecArrayImplementation(world, t) : 0;
        }
        hkDataArrayImpl* elements = hkDataArrayDict_create(world, elementType, 0);
        void* memory = AllocateBlock(0x30);
        return memory ? ArrayOfTuplesImplementation_ctor(memory, world, elements, hkTypeManager_Type_getTupleSize(t)) : 0;
    }
    case kSubType_Int:
    {
        void* memory = AllocateBlock(sizeof(VariableIntArrayImplementation));
        return memory ? new (memory) VariableIntArrayImplementation(world) : 0;
    }
    case kSubType_Cstring:
    {
        void* memory = AllocateBlock(sizeof(CstringArrayImplementation));
        return memory ? new (memory) CstringArrayImplementation(world, t) : 0;
    }
    case kSubType_Real:
    {
        void* memory = AllocateBlock(sizeof(RealArrayImplementation));
        return memory ? new (memory) RealArrayImplementation(world, t) : 0;
    }
    case kSubType_Byte:
    {
        void* memory = AllocateBlock(sizeof(ByteArrayImplementation));
        return memory ? new (memory) ByteArrayImplementation(world, t) : 0;
    }
    case kSubType_Pointer:
    {
        const Type* targetType = t->parent;
        if (hkTypeManager_Type_getTypeName(targetType) && !world->FindClass(hkTypeManager_Type_getTypeName(targetType)))
            return 0;
        void* memory = AllocateBlock(sizeof(PointerArrayImplementation));
        return memory ? new (memory) PointerArrayImplementation(world, t) : 0;
    }
    case kSubType_Class:
    {
        hkDataClassImpl* klass = world->FindClass(hkTypeManager_Type_getTypeName(t));
        if (!klass)
            return 0;
        void* memory = AllocateBlock(0x40);
        return memory ? StructArrayImplementation_ctor(memory, world, t, klass, size) : 0;
    }
    }
    return 0;
}
}   // namespace ns_hkDataArrayDict_create

// @f4 0x1417cbf70  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:2060
uint64_t hkRealArrayImplementation_getReals(uint64_t arrayIn, uint64_t numReals)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arrayIn + 0x18);
    if (!(static_cast<int32_t>(value1) < static_cast<int32_t>(static_cast<uint32_t>(numReals)))) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arrayIn + 0x10);
        return value2;
    }
    return static_cast<uint64_t>(0);
}

// @f4 0x1417cc7f0  Havok/common/base/memory/allocator/hkMemoryAllocator.h:187
namespace ns_hkMemoryAllocator_bufAlloc_hkDataClass_MemberInfo {
struct hkMemoryAllocator {
    virtual void unknown000();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void* bufAlloc(int* value);
};

void* hkMemoryAllocator_bufAlloc_hkDataClass_MemberInfo(hkMemoryAllocator* object, uint32_t& reqNumInOut)
{
    int scaled = reqNumInOut << 5;
    void* result = object->bufAlloc(&scaled);
    reqNumInOut = scaled / 32;
    return result;
}
}   // namespace ns_hkMemoryAllocator_bufAlloc_hkDataClass_MemberInfo

// @f4 0x1417ccbf0  Havok/common/base/memory/router/hkMemoryRouter.h:372
namespace ns_hkAllocateStack_hkDataClassDict {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* allocateFromNewSlab(int numBytes);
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
        return allocateFromNewSlab(numBytes);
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
    return static_cast<T*>(allocator.blockAlloc(numBytes));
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

// Takes numElements Ts from the thread's Havok stack allocator; what names the use.  src: modding community (Buffout 4 PDB)
template <>
hkDataClassDict** hkAllocateStack<hkDataClassDict*>(int numElements, const char* what)
{
    return hkAllocateStackInline<hkDataClassDict*>(numElements);
}
}   // namespace ns_hkAllocateStack_hkDataClassDict

// @f4 0x1417ccc40  Havok/common/base/memory/router/hkMemoryRouter.h:372
namespace ns_hkAllocateStack_hkDataObjectDict {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* allocateFromNewSlab(int numBytes);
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
        return allocateFromNewSlab(numBytes);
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
    return static_cast<T*>(allocator.blockAlloc(numBytes));
}

// Frees numElements Ts taken from the thread's Havok stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
inline void hkDeallocateStackInline(T* elements, int numElements)
{
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    hkStackAllocator().blockFree(elements, numBytes);
}

// src: RTTI (class key)
class hkDataObjectDict;

// Takes numElements Ts from the thread's Havok stack allocator; what names the use.  src: modding community (Buffout 4 PDB)
template <>
hkDataObjectDict** hkAllocateStack<hkDataObjectDict*>(int numElements, const char* what)
{
    return hkAllocateStackInline<hkDataObjectDict*>(numElements);
}
}   // namespace ns_hkAllocateStack_hkDataObjectDict

// @f4 0x1417ccc90  Havok/common/base/memory/router/hkMemoryRouter.h:385
namespace ns_hkDeallocateStack_hkDataClassDict {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockFree  // src: modding community (Buffout 4 PDB)
    void slowBlockFree(void* block, int numBytes);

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
    uint8_t pad20[0x8];
    void* firstNonLifoEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;

// src: RTTI (class key)
class hkDataClassDict;

// Frees numElements Ts taken from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
void hkDeallocateStack(T* elements, int numElements);

template <>
void hkDeallocateStack<hkDataClassDict*>(hkDataClassDict** elements, int numElements)
{
    int numBytes = (numElements * static_cast<int>(sizeof(hkDataClassDict*)) + 127) & ~127;
    hkLifoAllocator& allocator = *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    allocator.blockFree(elements, numBytes);
}
}   // namespace ns_hkDeallocateStack_hkDataClassDict

// @f4 0x1417ccd00  Havok/common/base/memory/router/hkMemoryRouter.h:385
namespace ns_hkDeallocateStack_hkDataObjectDict {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockFree  // src: modding community (Buffout 4 PDB)
    void slowBlockFree(void* block, int numBytes);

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
    uint8_t pad20[0x8];
    void* firstNonLifoEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;

// src: RTTI (class key)
class hkDataObjectDict;

// Frees numElements Ts taken from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
void hkDeallocateStack(T* elements, int numElements);

template <>
void hkDeallocateStack<hkDataObjectDict*>(hkDataObjectDict** elements, int numElements)
{
    int numBytes = (numElements * static_cast<int>(sizeof(hkDataObjectDict*)) + 127) & ~127;
    hkLifoAllocator& allocator = *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    allocator.blockFree(elements, numBytes);
}
}   // namespace ns_hkDeallocateStack_hkDataObjectDict

// @f4 0x1417cd200  Havok/common/base/container/localarray/hklocalarray.h:35
namespace ns_hkLocalArray_hkDataClassDict_ctor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern unsigned long hkMemoryRouter_s_memoryRouter;

struct ScratchAllocator
{
    void* dispatch;
    void* slab;
    int32_t maximumInlineSize;
    uintptr_t cursor;
    uintptr_t limit;
};

void* hkLifoAllocator_allocateFromNewSlab(ScratchAllocator* allocator, int32_t bytes);

inline void* AllocateScratch(uint32_t count)
{
    ScratchAllocator* allocator = static_cast<ScratchAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    const int32_t bytes = (count * sizeof(void*) + 127u) & ~127u;
    const uintptr_t cursor = allocator->cursor;
    const uintptr_t next = cursor + bytes;
    if (bytes > allocator->maximumInlineSize || next > allocator->limit)
        return hkLifoAllocator_allocateFromNewSlab(allocator, bytes);
    allocator->cursor = next;
    return reinterpret_cast<void*>(cursor);
}

struct ScratchArray
{
    void* data;
    uint32_t size;
    int32_t capacityAndFlags;
    void* allocation;
    uint32_t initialCapacity;
};

ScratchArray* hkLocalArray_hkDataClassDict_ctor(ScratchArray* array, int32_t capacity)
{
    const int32_t externalStorage = INT32_MIN;
    array->capacityAndFlags = externalStorage;
    array->initialCapacity = capacity;
    array->data = 0;
    array->size = 0;

    void* storage = capacity ? AllocateScratch(capacity) : 0;
    array->data = storage;
    array->allocation = storage;
    array->capacityAndFlags = capacity | externalStorage;
    return array;
}
}   // namespace ns_hkLocalArray_hkDataClassDict_ctor

// @f4 0x1417cd290  Havok/common/base/container/localarray/hklocalarray.h:35
namespace ns_hkLocalArray_hkDataObjectDict_ctor {
extern void* (__stdcall *imp_TlsGetValue)(unsigned long idx);
extern unsigned long hkMemoryRouter_s_memoryRouter;

struct ScratchHeap {
    char pad[0x10];
    int limit;
    char* cursor;
    char* end;
};

void* hkLifoAllocator_allocateFromNewSlab(ScratchHeap* heap, int size);

enum { DONT_DEALLOCATE_FLAG = 0x80000000 };

struct ScratchArray {
    void* data;
    int size;
    int capacityAndFlags;
    void* data2;
    int count;
};

ScratchArray* hkLocalArray_hkDataObjectDict_ctor(ScratchArray* t, int capacity) {
    t->capacityAndFlags = DONT_DEALLOCATE_FLAG;
    t->count = capacity;
    t->data = 0;
    t->size = 0;
    void* mem = 0;
    if (capacity != 0) {
        ScratchHeap* heap = (ScratchHeap*)imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
        int bytes = (capacity * 8 + 0x7f) & ~0x7f;
        char* newCursor = heap->cursor + bytes;
        if (bytes <= heap->limit && newCursor <= heap->end) {
            mem = heap->cursor;
            heap->cursor = newCursor;
        } else {
            mem = hkLifoAllocator_allocateFromNewSlab(heap, bytes);
        }
    }
    t->data = mem;
    t->data2 = mem;
    t->capacityAndFlags = capacity | DONT_DEALLOCATE_FLAG;
    return t;
}
}   // namespace ns_hkLocalArray_hkDataObjectDict_ctor

// @f4 0x1417cd450  Havok/common/base/container/stringmap/hkstringmap.h:48
namespace ns_hkStringMap_char_hkContainerHeapAllocator_ctor_hkDataObjectDict {
// An empty tag passed by value.
struct Tag {
};
struct Object {
    Object* hkStringMap_char_hkContainerHeapAllocator_ctor();
};
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_ctor(Object* object, Tag tag);

Object* Object::hkStringMap_char_hkContainerHeapAllocator_ctor()
{
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_ctor(this, Tag());
    return this;
}
}   // namespace ns_hkStringMap_char_hkContainerHeapAllocator_ctor_hkDataObjectDict

// @f4 0x1417cd470  Havok/common/base/container/stringmap/hkstringmap.h:48
namespace ns_hkStringMap_InternedStringRefCounted_hkContainerHeapAllocator_ctor {
// An empty tag passed by value.
struct Tag {
};
struct Object {
    Object* hkStringMap_InternedStringRefCounted_hkContainerHeapAllocator_ctor();
};
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_ctor(Object* object, Tag tag);

Object* Object::hkStringMap_InternedStringRefCounted_hkContainerHeapAllocator_ctor()
{
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_ctor(this, Tag());
    return this;
}
}   // namespace ns_hkStringMap_InternedStringRefCounted_hkContainerHeapAllocator_ctor

// @f4 0x1417cd490  Havok/common/base/container/stringmap/hkstringmap.h:48
namespace ns_hkStringMap_hkDataClassDict_hkContainerHeapAllocator_ctor {
// An empty tag passed by value.
struct Tag {
};
struct Object {
    Object* hkStringMap_hkDataClassDict_hkContainerHeapAllocator_ctor();
};
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_ctor(Object* object, Tag tag);

Object* Object::hkStringMap_hkDataClassDict_hkContainerHeapAllocator_ctor()
{
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_ctor(this, Tag());
    return this;
}
}   // namespace ns_hkStringMap_hkDataClassDict_hkContainerHeapAllocator_ctor

// @f4 0x1417cd4e0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1751
namespace ns_ArrayOfTuplesImplementation_ctor {
// ArrayOfTuplesImplementation_ctor: 54 bytes.
// Real name (PC_PDB_2019): ArrayOfTuplesImplementation::ArrayOfTuplesImplementation
// Declaration: ArrayOfTuplesImplementation::ArrayOfTuplesImplementation(hkDataWorldDict* world, hkDataArrayImpl* arr, int tc)
// Decorated: ??0ArrayOfTuplesImplementation@@QEAA@PEAVhkDataWorldDict@@PEAVhkDataArrayImpl@@H@Z
// Original source file: Havok/Common/Serialize/Data/Dict/hkDataObjectDict.cpp
// Tag it: // src: PC_PDB_2019 0x1417cd4e0   (pack.json "pdb" has the layouts of the classes involved)
// Read it with `python3 f4check.py --disasm 0x1417cd4e0` (from your own executable),
// write it below, then check with `python3 f4check.py starter.cpp --pack .`

// src: PC_PDB_2019 0x1417cd4e0


class hkDataRefCounted
{
public:
    hkDataRefCounted() : m_externalCount(0), m_memSize(0xffff), m_count(0) {}
    virtual ~hkDataRefCounted() {}

    void addReference() const { ++m_count; }

    unsigned short m_externalCount;
    unsigned short m_memSize;
    mutable int m_count;
};

class hkDataArrayImpl : public hkDataRefCounted
{
public:
    virtual ~hkDataArrayImpl() {}
};

struct ArrayOfTuplesImplementation : public hkDataArrayImpl
{
    ArrayOfTuplesImplementation(hkDataWorldDict* world, hkDataArrayImpl* arr, int tc);
    virtual ~ArrayOfTuplesImplementation();

    hkDataWorldDict* m_world;
    hkDataArrayImpl* m_impl;
    int m_tupleCount;
    ArrayOfTuplesImplementation* m_swizzle;
};

ArrayOfTuplesImplementation::ArrayOfTuplesImplementation(hkDataWorldDict* world, hkDataArrayImpl* arr, int tc) :
    m_world(world), m_impl(arr), m_tupleCount(tc), m_swizzle(0)
{
    if (m_impl)
        m_impl->addReference();
}
}   // namespace ns_ArrayOfTuplesImplementation_ctor

// @f4 0x1417cd520  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1621
namespace ns_ByteArrayImplementation_ctor {
struct ByteArrayImplementation;

class hkDataWorldDict;
struct ByteArrayImplementation
{
    void* m0; // +0x0
    unsigned int m_memSizeAndExternalCount; // +0x8
    int m_count; // +0xc
    void* m_data_m_data; // +0x10
    int m_data_m_size; // +0x18
    unsigned int m_data_m_capacityAndFlags; // +0x1c
    void* m_world; // +0x20
    void* m_type; // +0x28
};

extern unsigned char ByteArrayImplementation_vftable[];

ByteArrayImplementation* ByteArrayImplementation_ctor(ByteArrayImplementation* apThis, hkDataWorldDict* world, void* type)
{
    apThis->m_memSizeAndExternalCount = 0xffff0000;
    apThis->m_count = 0;
    apThis->m_data_m_data = 0;
    apThis->m_data_m_size = 0;
    (&apThis->m_data_m_capacityAndFlags)[0] = 0x80000000;
    apThis->m_world = world;
    apThis->m0 = ByteArrayImplementation_vftable;
    apThis->m_type = type;
    return apThis;
}
}   // namespace ns_ByteArrayImplementation_ctor

// @f4 0x1417cd550
namespace ns_hkDataClass_Cinfo_ctor {
struct Cinfo
{
	char pad00[0x18];
	unsigned __int64 members_m_data;
	unsigned int members_m_size;
	unsigned int members_m_capacityAndFlags;
};


Cinfo* hkDataClass_Cinfo_ctor(Cinfo* apThis)
{
	apThis->members_m_capacityAndFlags = 0x80000000;
	apThis->members_m_data = 0;
	apThis->members_m_size = 0;
	return apThis;
}
}   // namespace ns_hkDataClass_Cinfo_ctor

// @f4 0x1417cd570  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:2103
extern uint8_t CstringArrayImplementation_vftable[];

uint64_t * CstringArrayImplementation_ctor(uint64_t *self,uint64_t world,uint64_t type)
{
  *(uint32_t *)(self + 1) = 0xffff0000;
  *(uint32_t *)&((fields::CstringArrayImplementation *)self)->m_count = 0;
  self[2] = 0;
  *(uint32_t *)(self + 3) = 0;
  *(uint32_t *)&((fields::CstringArrayImplementation *)self)->m_data_m_capacityAndFlags = 0x80000000;
  self[4] = world;
  ((void **)self)[0] = (void *)&CstringArrayImplementation_vftable;
  self[5] = type;
  return self;
}

// @f4 0x1417cd5a0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:54
void* InternedString_ctor_char(void** self, void* value) { *self = value; return self; }

// @f4 0x1417cd5b0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:44
Pointer* InternedString_ctor_hkDataObjectDict(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}

// @f4 0x1417cd5c0
namespace ns_InternedStringHandle_ctor_hkDataObjectDict {
class InternedStringRefCounted
{
public:
    char pad00[8];
    union
    {
        volatile long state;        // 0x08
        struct
        {
            uint16_t count;
            uint16_t extra;
        };
    };

    void AddRef() throw()
    {
        if (extra)
        {
            long old, desired;
            do
            {
                old = state;
                desired = old ^ (((old + 1) ^ old) & 0xffff);
            } while (_InterlockedCompareExchange(&state, desired, old) != old);
        }
    }
};

struct InternedStringHandle
{
    InternedStringRefCounted* object;
};

InternedStringHandle* InternedStringHandle_ctor_hkDataObjectDict(InternedStringHandle* self, InternedStringHandle* other)
{
    InternedStringRefCounted* p = other->object;
    if (p)
        p->AddRef();
    self->object = other->object;
    return self;
}
}   // namespace ns_InternedStringHandle_ctor_hkDataObjectDict

// @f4 0x1417cd600  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:91
namespace ns_InternedStringHandle_ctor_hkDataObjectDict_2 {
// src: PC_PDB_2019 0x1417cd600
// `anonymous namespace'::InternedStringHandle::InternedStringHandle()

extern "C" {
    extern short InternedNullRefCounted_at_a;
    extern long InternedNullRefCounted_m_memSizeAndRefCount;
    extern char InternedNullRefCounted[];
}

struct InternedStringRefCounted
{
    void* vftable;      // +0x0
    union {
        long refCount;  // +0x8
        struct { short countLo; short flagsHi; };  // +0x8 / +0xa
    };
};

namespace {
struct InternedStringHandle
{
    InternedStringRefCounted* m_ptr;
    InternedStringHandle();
};

InternedStringHandle::InternedStringHandle()
{
    m_ptr = 0;
    if (InternedNullRefCounted_at_a)
    {
        long old, n;
        do {
            old = InternedNullRefCounted_m_memSizeAndRefCount;
            long t = (old + 1) ^ old;
            n = (t & 0xffff) ^ old;
        } while (_InterlockedCompareExchange(&InternedNullRefCounted_m_memSizeAndRefCount, n, old) != old);
    }
    InternedStringRefCounted* p = m_ptr;
    if (p && p->flagsHi)
    {
        long old, n;
        do {
            old = p->refCount;
            long t = (old - 1) ^ old;
            n = (t & 0xffff) ^ old;
        } while (_InterlockedCompareExchange(&p->refCount, n, old) != old);
        if ((short)n == 0)
        {
            typedef void (*Fn)(void*);
            Fn* vt = *(Fn**)p;
            vt[3](p);
        }
    }
    m_ptr = (InternedStringRefCounted*)InternedNullRefCounted;
}
}
}   // namespace ns_InternedStringHandle_ctor_hkDataObjectDict_2

// @f4 0x1417cda10  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:375
namespace ns_hkDataClassDict_ctor {
struct hkDataClassDict;
struct hkDataWorldDict;

struct hkDataClassDict
{
    void* m0; // +0x0
    unsigned int m_memSizeAndExternalCount; // +0x8
    int m_count; // +0xc
    hkDataWorldDict* m_world; // +0x10
    unsigned char m18; // +0x18
    uint8_t pad19[0x7];
    int m_version; // +0x20
    uint8_t pad24[0x4];
    hkDataClassDict* m_parent; // +0x28
    void* m_enums_m_data; // +0x30
    int m_enums_m_size; // +0x38
    int m_enums_m_capacityAndFlags; // +0x3c
    void* m_memberInfo_m_data; // +0x40
    uint32_t m_memberInfo_m_size; // +0x48
    uint32_t m_memberInfo_m_capacityAndFlags; // +0x4c
    void* __restrict m50; // +0x50
    int m_hiddenMemberInfo_m_size; // +0x58
    unsigned int m_hiddenMemberInfo_m_capacityAndFlags; // +0x5c
};

struct hkDataWorldDict
{
    uint8_t pad0[0x10];
    void* __restrict m10; // +0x10
};

extern unsigned char hkDataClassDict_vftable[];
void hkDataWorldDict_ObjectTracker_internClassNameHandle(void*, void*, void*, int) throw();
void* hkDataClassDict_ctor(hkDataClassDict* apArg1, hkDataWorldDict* root, void* name, int version)
{
    apArg1->m_memSizeAndExternalCount = 0xffff0000;
    apArg1->m_count = 0;
    apArg1->m0 = hkDataClassDict_vftable;
    apArg1->m_world = root;
    auto t1 = root->m10;
    hkDataWorldDict_ObjectTracker_internClassNameHandle(((t1)), &apArg1->m18, name, version);
    apArg1->m_version = version;
    apArg1->m_parent = 0;
    apArg1->m_enums_m_data = 0;
    apArg1->m_enums_m_size = 0;
    (&apArg1->m_enums_m_capacityAndFlags)[0] = 0x80000000;
    apArg1->m_memberInfo_m_data = 0;
    (&apArg1->m_memberInfo_m_size)[0] = 0;
    (&apArg1->m_memberInfo_m_capacityAndFlags)[0] = 0x80000000;
    apArg1->m50 = 0;
    apArg1->m_hiddenMemberInfo_m_size = 0;
    apArg1->m_hiddenMemberInfo_m_capacityAndFlags = 0x80000000;
    return apArg1;
}
}   // namespace ns_hkDataClassDict_ctor

// @f4 0x1417cdb90  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1287
namespace ns_BasicArrayImplementation_unsigned_char_dtor {
struct Object;
struct hkDataWorldDict;

struct Object
{
    void* __restrict m0; // +0x0
    bool pad8[0x8];
    void* m10; // +0x10
    int m18; // +0x18
    int m1c; // +0x1c
    hkDataWorldDict* m20; // +0x20
};

struct hkDataWorldDict
{
    uint8_t pad0[24];
    hkMemoryAllocator* __restrict m18; // +0x18
};


extern bool hkDataRefCounted_vftable[];
extern unsigned char BasicArrayImplementation_unsigned_char_vftable[];

void* BasicArrayImplementation_unsigned_char_dtor(Object* apArg1)
{
    apArg1->m0 = BasicArrayImplementation_unsigned_char_vftable;
    int value2;
    hkMemoryAllocator* value3;
    value3 = apArg1->m20->m18;
    value2 = (&apArg1->m1c)[0];
    (&apArg1->m18)[0] = 0;
    if (0 <= value2)
    {
        value3->bufFree((apArg1->m10), value2 & 0x3fffffff);
    }
    apArg1->m10 = 0;
    apArg1->m1c = 0x80000000;
    (&apArg1->m0)[0] = hkDataRefCounted_vftable;
    return hkDataRefCounted_vftable;
}
}   // namespace ns_BasicArrayImplementation_unsigned_char_dtor

// @f4 0x1417cdcb0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1287
namespace ns_BasicArrayImplementation_hkDataArrayImpl_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    int m18; // +0x18
    int m1c; // +0x1c
    hkDataWorldDict* m20; // +0x20
};



extern unsigned char hkDataRefCounted_vftable[];
extern unsigned char BasicArrayImplementation_hkDataArrayImpl_vftable[];

void* BasicArrayImplementation_hkDataArrayImpl_dtor(Object* apArg1)
{
    apArg1->m0 = BasicArrayImplementation_hkDataArrayImpl_vftable;
    hkMemoryAllocator* value3 = apArg1->m20->m_allocator;
    int value2 = (&apArg1->m1c)[0];
    (&apArg1->m18)[0] = 0;
    if (value2 >= 0)
    {
        auto t1 = apArg1->m10;
        value3->bufFree(t1, 8 * (value2 & 0x3fffffff));
    }
    apArg1->m10 = 0;
    apArg1->m1c = 0x80000000;
    apArg1->m0 = hkDataRefCounted_vftable;
    return hkDataRefCounted_vftable;
}
}   // namespace ns_BasicArrayImplementation_hkDataArrayImpl_dtor

// @f4 0x1417cdd10  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1287
namespace ns_BasicArrayImplementation_hkDataObjectImpl_dtor {
struct Object;
struct Object2;
struct hkMemoryAllocator;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    int m18; // +0x18
    int m1c; // +0x1c
    Object2* m20; // +0x20
};

struct Object2
{
    uint8_t pad0[0x18];
    hkMemoryAllocator* m18; // +0x18
};

struct hkMemoryAllocator
{
    virtual void vf0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc() throw();
    virtual void* bufFree(void*, int);
};

extern unsigned char hkDataRefCounted_vftable[];
extern unsigned char BasicArrayImplementation_hkDataObjectImpl_vftable[];

void* BasicArrayImplementation_hkDataObjectImpl_dtor(Object* apArg1)
{
    apArg1->m0 = BasicArrayImplementation_hkDataObjectImpl_vftable;
    hkMemoryAllocator* value3 = apArg1->m20->m18;
    int value2 = (&apArg1->m1c)[0];
    (&apArg1->m18)[0] = 0;
    if (value2 >= 0)
    {
        auto t1 = apArg1->m10;
        value3->bufFree(t1, 8 * (value2 & 0x3fffffff));
    }
    apArg1->m10 = 0;
    apArg1->m1c = 0x80000000;
    apArg1->m0 = hkDataRefCounted_vftable;
    return hkDataRefCounted_vftable;
}
}   // namespace ns_BasicArrayImplementation_hkDataObjectImpl_dtor

// @f4 0x1417cdd70  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkDataArrayImpl_hkContainerTempAllocator_dtor {
extern unsigned __int64 hkContainerTempAllocator_s_alloc;

// Havok array: data buffer, element count, capacity/flags word.
struct HkArrayDataArrayImpl
{
    void* m_data;             // 0x0
    int m_size;               // 0x8
    int m_capacityAndFlags;   // 0xc
};

struct HkContainerTempAllocatorVtable
{
    void* reserved[4];        // 0x00 .. 0x1f
    void (*bufFree)(void* allocator, void* data, unsigned int byteCount); // 0x20
};

// hkArray<hkDataArrayImpl *, hkContainerTempAllocator>::~hkArray  // src: PDB 1.10.155
void hkArray_hkDataArrayImpl_hkContainerTempAllocator_dtor(HkArrayDataArrayImpl* array)
{
    int capacityAndFlags = array->m_capacityAndFlags;
    array->m_size = 0;
    if (capacityAndFlags >= 0)
    {
        ((HkContainerTempAllocatorVtable*)hkContainerTempAllocator_s_alloc)->bufFree(
            &hkContainerTempAllocator_s_alloc, array->m_data, (capacityAndFlags & 0x3fffffff) * 8);
        array->m_data = nullptr;
        array->m_capacityAndFlags = 0x80000000;
    }
    else
    {
        array->m_data = nullptr;
        array->m_capacityAndFlags = 0x80000000;
    }
}
}   // namespace ns_hkArray_hkDataArrayImpl_hkContainerTempAllocator_dtor

// @f4 0x1417cddd0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkDataClassDict_hkContainerHeapAllocator_dtor {
struct hkMemoryAllocator
{
    virtual void v0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void Free(void *block, unsigned int bytes);
};

extern "C" char hkContainerHeapAllocator_s_alloc;

struct BufferStub
{
    void *data;
    unsigned int size;
    unsigned int capacity;

    // src: reasoned name - frees the block through the shared allocator and marks the buffer unallocated.
    void hkArray_hkDataClassDict_hkContainerHeapAllocator_dtor();
};

void BufferStub::hkArray_hkDataClassDict_hkContainerHeapAllocator_dtor()
{
    unsigned int cap = this->capacity;
    this->size = 0;

    if ((int)cap >= 0) {
        hkMemoryAllocator *allocator = (hkMemoryAllocator *)&hkContainerHeapAllocator_s_alloc;
        allocator->Free(this->data, (cap & 0x3fffffff) * 8);
        this->data = 0;
        this->capacity = 0x80000000;
        return;
    }

    this->data = 0;
    this->capacity = 0x80000000;
}
}   // namespace ns_hkArray_hkDataClassDict_hkContainerHeapAllocator_dtor

// @f4 0x1417cde30  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkDataObjectDict_hkContainerHeapAllocator_dtor {
struct hkMemoryAllocator
{
    virtual void v0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void Free(void *block, unsigned int bytes);
};

extern "C" char hkContainerHeapAllocator_s_alloc;

struct BufferStub
{
    void *data;
    unsigned int size;
    unsigned int capacity;

    // src: reasoned name - frees the block through the shared allocator and marks the buffer unallocated.
    void hkArray_hkDataObjectDict_hkContainerHeapAllocator_dtor();
};

void BufferStub::hkArray_hkDataObjectDict_hkContainerHeapAllocator_dtor()
{
    unsigned int cap = this->capacity;
    this->size = 0;

    if ((int)cap >= 0) {
        hkMemoryAllocator *allocator = (hkMemoryAllocator *)&hkContainerHeapAllocator_s_alloc;
        allocator->Free(this->data, (cap & 0x3fffffff) * 8);
        this->data = 0;
        this->capacity = 0x80000000;
        return;
    }

    this->data = 0;
    this->capacity = 0x80000000;
}
}   // namespace ns_hkArray_hkDataObjectDict_hkContainerHeapAllocator_dtor

// @f4 0x1417cde90  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkDataObjectImpl_hkContainerTempAllocator_dtor {
struct hkMemoryAllocator
{
    virtual void v0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void Free(void *block, unsigned int bytes);
};

extern "C" char hkContainerTempAllocator_s_alloc;

struct BufferStub
{
    void *data;
    unsigned int size;
    unsigned int capacity;

    // src: reasoned name - frees the block through the shared allocator and marks the buffer unallocated.
    void hkArray_hkDataObjectImpl_hkContainerTempAllocator_dtor();
};

void BufferStub::hkArray_hkDataObjectImpl_hkContainerTempAllocator_dtor()
{
    unsigned int cap = this->capacity;
    this->size = 0;

    if ((int)cap >= 0) {
        hkMemoryAllocator *allocator = (hkMemoryAllocator *)&hkContainerTempAllocator_s_alloc;
        allocator->Free(this->data, (cap & 0x3fffffff) * 8);
        this->data = 0;
        this->capacity = 0x80000000;
        return;
    }

    this->data = 0;
    this->capacity = 0x80000000;
}
}   // namespace ns_hkArray_hkDataObjectImpl_hkContainerTempAllocator_dtor

// @f4 0x1417cdef0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkDataClass_Cinfo_Member_hkContainerHeapAllocator_dtor {

extern "C" uint8_t hkContainerHeapAllocator_s_alloc[];

struct Arr {
    void* data;
    uint32_t size;
    int32_t capAndFlags;

    // src: reasoned name
    void Clear();
};

void Arr::Clear() {
    int32_t cap = capAndFlags;
    size = 0;
    if (cap >= 0) {
        ((Alloc*)hkContainerHeapAllocator_s_alloc)->Free(data, (uint32_t)(cap & 0x3fffffff) * 0x18);
    }
    data = 0;
    capAndFlags = (int32_t)0x80000000u;
}
}   // namespace ns_hkArray_hkDataClass_Cinfo_Member_hkContainerHeapAllocator_dtor

// @f4 0x1417cdf50  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_hkSerializeMultiMap_hkDataClassDict {
struct hkMemoryAllocator
{
    virtual ~hkMemoryAllocator();
    virtual void* Allocate(uint32_t bytes);
    virtual void Reset();
    virtual void Trim();
    virtual void Release(void* memory, uint32_t bytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct ScratchArray
{
    void* entries;
    uint32_t size;
    int32_t capacityAndFlags;

    void hkArray_dtor_hkSerializeMultiMap_hkDataClassDict();
};

inline void ReleaseScratchBuffer(void* buffer, uint32_t bytes)
{
    hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
    allocator->Release(buffer, bytes);
}

void ScratchArray::hkArray_dtor_hkSerializeMultiMap_hkDataClassDict()
{
    int32_t capacity = capacityAndFlags;
    size = 0;
    if (capacity >= 0)
    {
        ReleaseScratchBuffer(entries, (capacity & 0x3fffffff) * 16u);
    }
    entries = 0;
    capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_dtor_hkSerializeMultiMap_hkDataClassDict

// @f4 0x1417cdfb0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_hkDataObjectDict {
// The Havok container heap allocator; slot 4 frees a buffer.
struct hkMemoryAllocator {
    virtual void Slot0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void BufFree(void* buffer, int32_t bytes);
};
// The allocator instance (hkContainerHeapAllocator::s_alloc).
extern char hkContainerHeapAllocator_s_alloc[];

// A 16-byte element.
struct LocalItem {
    float v[4];
};

// hkArray<Item>: data, size, capacity (top bit = buffer not owned).
struct HavokArray {
    LocalItem* data;  // 00
    int32_t size;         // 08
    int32_t capacity;     // 0C

    void hkArray_dtor_hkDataObjectDict();
};

// hkArray::clearAndDeallocate.
void HavokArray::hkArray_dtor_hkDataObjectDict()
{
    size = 0;
    if (capacity >= 0)
    {
        reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc)->BufFree(data, (capacity & 0x3fffffff) * static_cast<int32_t>(sizeof(LocalItem)));
    }
    data = NULL;
    capacity = static_cast<int32_t>(0x80000000);
}
}   // namespace ns_hkArray_dtor_hkDataObjectDict

// @f4 0x1417ce010  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkDataClass_MemberInfo_hkContainerTempAllocator_dtor {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerTempAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_hkDataClass_MemberInfo_hkContainerTempAllocator_dtor(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerTempAllocator_s_alloc[4](&hkContainerTempAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 32);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_hkDataClass_MemberInfo_hkContainerTempAllocator_dtor

// @f4 0x1417ce2d0  Havok/common/base/container/pointermap/hkpointermap.h:123
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor_uint64(void*);
void hkMapBase_clearAndDeallocate_uint64(void*, void*);

void hkPointerMap_hkDataArrayImpl_int_hkContainerHeapAllocator_dtor(void* apArg1)
{
    hkMapBase_clearAndDeallocate_uint64(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor_uint64(apArg1);
}

// @f4 0x1417ce300  Havok/common/base/container/pointermap/hkpointermap.h:123
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor_uint64(void*);
void hkMapBase_clearAndDeallocate_uint64(void*, void*);

void hkPointerMap_hkDataClassDict_int_hkContainerHeapAllocator_dtor(void* apArg1)
{
    hkMapBase_clearAndDeallocate_uint64(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor_uint64(apArg1);
}

// @f4 0x1417ce330  Havok/common/base/container/pointermap/hkpointermap.h:123
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor_uint64(void*);
void hkMapBase_clearAndDeallocate_uint64(void*, void*);

void hkPointerMap_dtor_hkDataClassDict(void* apArg1)
{
    hkMapBase_clearAndDeallocate_uint64(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor_uint64(apArg1);
}

// @f4 0x1417ce360  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hkDataClassDict_dtor_hkDataObjectDict {
struct hkDataClassDict
{
    virtual void unknown000(int value);
    uint8_t unknown008[0x4];
    uint32_t m_count;
};

struct ObjectHolder
{
    hkDataClassDict* object;
};

void hkRefPtr_hkDataClassDict_dtor_hkDataObjectDict(ObjectHolder* holder)
{
    hkDataClassDict* object = holder->object;
    if (object != NULL)
    {
        if (--object->m_count == 0)
            object->unknown000(1);
    }
    holder->object = NULL;
}
}   // namespace ns_hkRefPtr_hkDataClassDict_dtor_hkDataObjectDict

// @f4 0x1417ce390  Havok/common/base/types/hkrefptr.inl:61
// Drops one owner from the object held in the slot, frees it through its vtable when the last owner
// goes, then clears the slot.
void hkRefPtr_InternedStringRefCounted_dtor(SharedObject** slot)
{
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = nullptr;
}

// @f4 0x1417ce3f0  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hkDataClassDict_dtor_hkDataObjectDict_2 {
struct hkDataClassDict
{
    virtual void unknown000(int value);
    uint8_t unknown008[0x4];
    uint32_t m_count;
};

struct ObjectHolder
{
    hkDataClassDict* object;
};

void hkRefPtr_hkDataClassDict_dtor_hkDataObjectDict_2(ObjectHolder* holder)
{
    hkDataClassDict* object = holder->object;
    if (object != NULL)
    {
        if (--object->m_count == 0)
            object->unknown000(1);
    }
    holder->object = NULL;
}
}   // namespace ns_hkRefPtr_hkDataClassDict_dtor_hkDataObjectDict_2

// @f4 0x1417ce420
namespace ns_hkSerializeMultiMap_dtor_hkDataClassDict_hkPointerMap {
extern unsigned __int64 hkContainerHeapAllocator_s_alloc;

extern void hkMapBase_clearAndDeallocate_uint64(void* map, void* allocator);   // src: PDB 1.10.155 hkMapBase::clearAndDeallocate
extern void hkMapBase_dtor_uint64(void* map);                    // src: PDB 1.10.155 hkMapBase::~hkMapBase

typedef long long (*BufFreeFn)(void* self, void* data, unsigned int byteCount);

struct HkSerializeMultiMap {
    void* m_valueChainData;         // 0x00
    int m_valueChainSize;           // 0x08
    int m_valueChainCapacity;       // 0x0c
    char m_indexMap[0x10];          // 0x10
};

// hkSerializeMultiMap<hkDataClassDict*, hkDataClassDict*, hkPointerMap<hkDataClassDict*, int> >::~hkSerializeMultiMap  // src: PDB 1.10.155
void hkSerializeMultiMap_dtor_hkDataClassDict(HkSerializeMultiMap* self)
{
    hkMapBase_clearAndDeallocate_uint64(&self->m_indexMap, (void*)&hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor_uint64(&self->m_indexMap);

    int capacity = self->m_valueChainCapacity;
    self->m_valueChainSize = 0;
    if (capacity >= 0) {
        long long vtable = *(long long*)&hkContainerHeapAllocator_s_alloc;
        ((BufFreeFn*)vtable)[4]((void*)&hkContainerHeapAllocator_s_alloc, self->m_valueChainData,
                                (unsigned int)((capacity & 0x3FFFFFFF) * 16));
    }
    self->m_valueChainData = nullptr;
    self->m_valueChainCapacity = (int)0x80000000;
}
}   // namespace ns_hkSerializeMultiMap_dtor_hkDataClassDict_hkPointerMap

// @f4 0x1417ce530  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:2129
namespace ns_ArrayArrayImplementation_dtor {
struct ArrayDispatch;
extern const ArrayDispatch ArrayArrayImplementation_vftable;
extern const ArrayDispatch BasicArrayImplementation_hkDataArrayImpl_vftable;
extern const ArrayDispatch hkDataRefCounted_vftable;

struct hkMemoryAllocator
{
    virtual ~hkMemoryAllocator();
    virtual void* AllocateBlock(int32_t bytes);
    virtual void FreeBlock(void* block, int32_t bytes);
    virtual void* AllocateBuffer(int32_t& bytes);
    virtual void Release(void* block, int32_t bytes);
};

struct hkDataWorldDict
{
    void* temporaryHeap;
    void* debugHeap;
    void* m_tracker;
    hkMemoryAllocator* heap;
};


struct ArrayStorage
{
    hkDataArrayImpl** entries;
    int32_t count;
    int32_t capacityAndFlags;

    void Release(hkMemoryAllocator* heap)
    {
        const int32_t capacity = capacityAndFlags;
        count = 0;
        if (capacity >= 0)
            heap->Release(entries, (capacity & 0x3fffffff) * int32_t(sizeof(*entries)));
        entries = 0;
        capacityAndFlags = INT_MIN;
    }
};

struct ArrayArrayImplementation
{
    const ArrayDispatch* dispatch;
    uint64_t referenceState;
    ArrayStorage m_data;
    hkDataWorldDict* m_world;

    void ClearStorage()
    {
        dispatch = &BasicArrayImplementation_hkDataArrayImpl_vftable;
        m_data.Release(m_world->heap);
        dispatch = &hkDataRefCounted_vftable;
    }
};

void ArrayArrayImplementation_dtor(ArrayArrayImplementation* array)
{
    array->dispatch = &ArrayArrayImplementation_vftable;
    int32_t index = 0;
    if (index < array->m_data.count)
    {
        size_t offset = 0;
        do
        {
            hkDataArrayImpl* const* slot = reinterpret_cast<hkDataArrayImpl* const*>(
                reinterpret_cast<const uint8_t*>(array->m_data.entries) + offset);
            hkDataArrayImpl* entry = *slot;
            if (entry && --entry->m_count == 0)
                delete entry;
            ++index;
            offset += sizeof(*slot);
        } while (index < array->m_data.count);
    }
    array->ClearStorage();
}
}   // namespace ns_ArrayArrayImplementation_dtor

// @f4 0x1417ce5f0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1759
namespace ns_ArrayOfTuplesImplementation_dtor {
struct hkDataRefCounted
{
    virtual void Delete(uint32_t flags) = 0;
    uint32_t m_memSizeAndExternalCount;
    uint32_t m_count;

    void Release()
    {
        if (--m_count == 0)
        {
            Delete(1);
        }
    }
};

struct HeldData
{
    hkDataRefCounted* implementation;
    size_t elementOffset;

    void Release()
    {
        if (implementation)
        {
            implementation->Release();
        }
    }
};

struct ArrayOfTuplesImplementation
{
    const void* vtable;
    uint32_t dataFlags;
    uint32_t referenceCount;
    size_t tupleWidth;
    HeldData values;
    HeldData indices;
};

extern const void* ArrayOfTuplesImplementation_vftable;
extern const void* hkDataRefCounted_vftable;

void ArrayOfTuplesImplementation_dtor(ArrayOfTuplesImplementation* array)
{
    array->vtable = &ArrayOfTuplesImplementation_vftable;
    array->values.Release();
    array->indices.Release();
    array->vtable = &hkDataRefCounted_vftable;
}
}   // namespace ns_ArrayOfTuplesImplementation_dtor

// @f4 0x1417ce650
namespace ns_ByteArrayImplementation_dtor {
struct ByteArrayImplementation;
struct hkDataWorldDict;
struct hkMemoryAllocator;

struct ByteArrayImplementation
{
    void* __restrict m0; // +0x0
    bool pad8[0x8];
    void* m_data_m_data; // +0x10
    int m_data_m_size; // +0x18
    int m_data_m_capacityAndFlags; // +0x1c
    hkDataWorldDict* m_world; // +0x20
};

struct hkDataWorldDict
{
    uint8_t pad0[24];
    hkMemoryAllocator* __restrict m18; // +0x18
};

struct hkMemoryAllocator
{
    virtual void vf1() throw();
    virtual void blockAlloc() throw();
    virtual void blockFree();
    virtual void bufAlloc() throw();
    virtual void bufFree(void*, unsigned int);
};

extern bool hkDataRefCounted_vftable[];
extern unsigned char BasicArrayImplementation_unsigned_char_vftable[];

void* ByteArrayImplementation_dtor(ByteArrayImplementation* apArg1)
{
    apArg1->m0 = BasicArrayImplementation_unsigned_char_vftable;
    int value2;
    hkMemoryAllocator* value3;
    value3 = apArg1->m_world->m18;
    value2 = (&apArg1->m_data_m_capacityAndFlags)[0];
    (&apArg1->m_data_m_size)[0] = 0;
    if (0 <= value2)
    {
        value3->bufFree((apArg1->m_data_m_data), value2 & 0x3fffffff);
    }
    apArg1->m_data_m_data = 0;
    apArg1->m_data_m_capacityAndFlags = 0x80000000;
    (&apArg1->m0)[0] = hkDataRefCounted_vftable;
    return hkDataRefCounted_vftable;
}
}   // namespace ns_ByteArrayImplementation_dtor

// @f4 0x1417ce6b0
namespace ns_hkDataClass_Cinfo_dtor {
struct hkMemoryAllocator
{
    virtual ~hkMemoryAllocator();
    virtual void* Allocate(uint32_t bytes);
    virtual void Reset();
    virtual void Trim();
    virtual void Release(void* memory, uint32_t bytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct Cinfo
{
    const void* name;
    uint64_t referenceState;
    void* parent;
    void* members_m_data;
    uint32_t members_m_size;
    int32_t members_m_capacityAndFlags;

    void hkDataClass_Cinfo_dtor();
};

inline void ReleaseScratchBuffer(void* buffer, uint32_t bytes)
{
    hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
    allocator->Release(buffer, bytes);
}

void Cinfo::hkDataClass_Cinfo_dtor()
{
    const int32_t capacity = members_m_capacityAndFlags;
    members_m_size = 0;
    if (capacity >= 0)
        ReleaseScratchBuffer(members_m_data, (capacity & 0x3fffffff) * 24u);
    members_m_data = 0;
    members_m_capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkDataClass_Cinfo_dtor

// @f4 0x1417ce720  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:2105
namespace ns_CstringArrayImplementation_dtor {
struct ArrayDispatch;
extern const ArrayDispatch CstringArrayImplementation_vftable;
extern const ArrayDispatch BasicArrayImplementation_char_vftable;
extern const ArrayDispatch hkDataRefCounted_vftable;

struct hkMemoryAllocator
{
    virtual ~hkMemoryAllocator();
    virtual void* AllocateBlock(int32_t bytes);
    virtual void FreeBlock(void* block, int32_t bytes);
    virtual void* AllocateBuffer(int32_t& bytes);
    virtual void Release(void* block, int32_t bytes);
};

struct hkDataWorldDict
{
    void* temporaryHeap;
    void* debugHeap;
    void* m_tracker;
    hkMemoryAllocator* heap;
};

struct StringStorage
{
    char** entries;
    int32_t count;
    int32_t capacityAndFlags;

    void Release(hkMemoryAllocator* heap)
    {
        const int32_t capacity = capacityAndFlags;
        count = 0;
        if (capacity >= 0)
            heap->Release(entries, (capacity & 0x3fffffff) * int32_t(sizeof(*entries)));
        entries = 0;
        capacityAndFlags = INT_MIN;
    }
};

struct CstringArrayImplementation
{
    const ArrayDispatch* dispatch;
    uint64_t referenceState;
    StringStorage m_data;
    hkDataWorldDict* m_world;

    void ClearStorage()
    {
        dispatch = &BasicArrayImplementation_char_vftable;
        m_data.Release(m_world->heap);
        dispatch = &hkDataRefCounted_vftable;
    }
};
void hkString_strFree(char* text);

void CstringArrayImplementation_dtor(CstringArrayImplementation* array)
{
    array->dispatch = &CstringArrayImplementation_vftable;
    int32_t index = 0;
    if (index < array->m_data.count)
    {
        size_t offset = 0;
        do
        {
            char* const* entry = reinterpret_cast<char* const*>(
                reinterpret_cast<const uint8_t*>(array->m_data.entries) + offset);
            hkString_strFree(*entry);
            ++index;
            offset += sizeof(*entry);
        }
        while (index < array->m_data.count);
    }
    array->ClearStorage();
}
}   // namespace ns_CstringArrayImplementation_dtor

// @f4 0x1417ce7e0
// Drops one owner from the object held in the slot, frees it through its vtable when the last owner
// goes, then clears the slot.
void InternedStringHandle_dtor(SharedObject** slot)
{
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = nullptr;
}

// @f4 0x1417ce860  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:2079
namespace ns_PointerArrayImplementation_dtor {
struct ArrayDispatch;
extern const ArrayDispatch PointerArrayImplementation_vftable;
extern const ArrayDispatch BasicArrayImplementation_hkDataObjectImpl_vftable;
extern const ArrayDispatch hkDataRefCounted_vftable;

struct hkMemoryAllocator
{
    virtual ~hkMemoryAllocator();
    virtual void* AllocateBlock(int32_t bytes);
    virtual void FreeBlock(void* block, int32_t bytes);
    virtual void* AllocateBuffer(int32_t& bytes);
    virtual void Release(void* block, int32_t bytes);
};

struct hkDataWorldDict
{
    void* temporaryHeap;
    void* debugHeap;
    void* m_tracker;
    hkMemoryAllocator* heap;
};


struct ArrayStorage
{
    hkDataObjectImpl** entries;
    int32_t count;
    int32_t capacityAndFlags;

    void Release(hkMemoryAllocator* heap)
    {
        const int32_t capacity = capacityAndFlags;
        count = 0;
        if (capacity >= 0)
            heap->Release(entries, (capacity & 0x3fffffff) * int32_t(sizeof(*entries)));
        entries = 0;
        capacityAndFlags = INT_MIN;
    }
};

struct PointerArrayImplementation
{
    const ArrayDispatch* dispatch;
    uint64_t referenceState;
    ArrayStorage m_data;
    hkDataWorldDict* m_world;

    void ClearStorage()
    {
        dispatch = &BasicArrayImplementation_hkDataObjectImpl_vftable;
        m_data.Release(m_world->heap);
        dispatch = &hkDataRefCounted_vftable;
    }
};

void PointerArrayImplementation_dtor(PointerArrayImplementation* array)
{
    array->dispatch = &PointerArrayImplementation_vftable;
    int32_t index = 0;
    if (index < array->m_data.count)
    {
        size_t offset = 0;
        do
        {
            hkDataObjectImpl* const* slot = reinterpret_cast<hkDataObjectImpl* const*>(
                reinterpret_cast<const uint8_t*>(array->m_data.entries) + offset);
            hkDataObjectImpl* entry = *slot;
            if (entry && --entry->m_count == 0)
                delete entry;
            ++index;
            offset += sizeof(*slot);
        } while (index < array->m_data.count);
    }
    array->ClearStorage();
}
}   // namespace ns_PointerArrayImplementation_dtor

// @f4 0x1417ce920
namespace ns_RealArrayImplementation_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;     // hkMemoryRouter::s_memoryRouter (TLS index)



class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted() throw() {}

    void operator delete(void* p, size_t nbytes)
    {
        hkDataRefCounted* object = static_cast<hkDataRefCounted*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags == 0xFFFF ? (int)nbytes : object->m_memSizeAndFlags);
    }

    uint16_t m_referenceCount;          // 0x08
    uint16_t m_memSizeAndFlags;         // 0x0A
};

class hkMemoryAllocator
{
public:
    virtual void Unknown00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void Free(void* p, uint32_t count);     // 0x20
};

struct hkDataWorldHolder
{
    char pad00[0x18];
    hkMemoryAllocator* allocator;         // 0x18
};

template <class T>
struct hkArrayBase
{
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            alloc.Free(m_data, getCapacity() * sizeof(T));
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }
    T* m_data;                          // 0x10
    int m_size;                         // 0x18
    int m_capacityAndFlags;             // 0x1C
};

template <class T>
class BasicArrayImplementation : public hkDataRefCounted
{
public:
    virtual ~BasicArrayImplementation() throw()
    {
        m_array._clearAndDeallocate(*m_world->allocator);
    }

    hkArrayBase<T> m_array;   // 0x10
    hkDataWorldHolder* m_world;         // 0x20
    char pad28[0x8];
};

struct RealArrayImplementation : public BasicArrayImplementation<float>
{
    virtual ~RealArrayImplementation() throw();
};

// src: PC_PDB_2019 0x1417ce920
RealArrayImplementation::~RealArrayImplementation() throw()
{
}
}   // namespace ns_RealArrayImplementation_dtor

// @f4 0x1417ce990  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:2603
namespace ns_StructArrayImplementation_dtor {
// src: PC_PDB_2019 0x1417ce990
// StructArrayImplementation::~StructArrayImplementation() (Havok/Common/Serialize/Data/Dict/hkDataObjectDict.cpp):
// releases each member's value array, takes this array out of the world tracker's per-class array set, frees the
// member table through the world's allocator and releases the class.





typedef hkMapBase<unsigned __int64, unsigned __int64> hkUlongMap;

// src: Havok (hkDataRefCounted)
class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted() {}

    void removeReference() const
    {
        if (--m_count == 0)
            delete this;
    }

    int m_externalCount;           // 08
    mutable int m_count;           // 0c
};


// src: Havok (hkDataArrayImpl, slot 6 getClass)
class hkDataArrayImpl : public hkDataRefCounted
{
public:
    virtual int getType() const = 0;
    virtual void clear() = 0;
    virtual void reserve(int n) = 0;
    virtual void setSize(int size) = 0;
    virtual int getSize() const = 0;
    virtual const hkDataClassImpl* getClass() const = 0;
};

// src: Havok (hkDataClassDict, reduced)
class hkDataClassDict : public hkDataRefCounted
{
};


// src: Havok (the world's object tracker, reduced: per-class sets of the arrays made for that class)
struct ObjectTracker
{
    void removeArray(hkDataArrayImpl* arr)
    {
        hkUlongMap* arrays = (hkUlongMap*)m_arraysFromClass.getWithDefault((unsigned __int64)arr->getClass(), 0);
        arrays->remove((unsigned __int64)arr);
    }

    char m_unk00[0xa8];
    hkUlongMap m_arraysFromClass;   // a8
};

// src: Havok (hkDataWorldDict, reduced)
class hkDataWorldDict
{
public:
    char m_unk00[0x10];
    ObjectTracker* m_tracker;    // 10
    hkMemoryAllocator* m_allocator;    // 18
};


// src: PC_PDB_2019 (StructArrayImplementation, 64 bytes)
struct StructArrayImplementation : public hkDataArrayImpl
{
    struct MemberData
    {
        const char* m_name;           // 00
        hkDataArrayImpl* m_values;    // 08
    };

    virtual ~StructArrayImplementation() throw();
    virtual const hkDataClassImpl* getClass() const;

    hkArrayBase<MemberData> m_memberData;   // 10
    hkRefPtr<const hkDataClassDict> m_class;  // 20
    void* m_type;                           // 28 hkTypeManager::Type*
    int m_size;                             // 30
    hkDataWorldDict* m_world;               // 38
};

StructArrayImplementation::~StructArrayImplementation() throw()
{
    for (int i = 0; i < m_memberData.getSize(); ++i)
        m_memberData[i].m_values->removeReference();
    m_world->m_tracker->removeArray(this);
    m_memberData._clearAndDeallocate(*m_world->m_allocator);
}
}   // namespace ns_StructArrayImplementation_dtor

// @f4 0x1417cea90  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1336
namespace ns_VariableIntArrayImplementation_dtor {
// Havok memory allocator; slot 4 frees a block of a known size.
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void Function02();
    virtual void Function03();
    virtual void blockFree(void* p, int numBytes) throw();
};

// Owner of the data objects; holds their allocator.
struct hkDataWorld
{
    uint8_t pad00[0x18];
    hkMemoryAllocator* allocator;  // 0x18
};

// Havok array: data, size and capacity with the "don't deallocate" flag in bit 31.
template <class T>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate(hkMemoryAllocator* allocator)
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0)
            allocator->blockFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (int)sizeof(T));
        m_data = 0;
        m_capacityAndFlags = (int)0x80000000;
    }
};

// Reference-counted Havok data object.  src: RTTI
class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted() {}

    uint32_t m_memSizeAndFlags;  // 0x08
};

// Variable-size integer array of a Havok data world.  src: RTTI
class VariableIntArrayImplementation : public hkDataRefCounted
{
public:
    __forceinline ~VariableIntArrayImplementation() throw()
    {
        m_small.clearAndDeallocate(m_world->allocator);
        m_large.clearAndDeallocate(m_world->allocator);
    }

    void VariableIntArrayImplementation_dtor();

    hkDataWorld* m_world;              // 0x10
    uint8_t pad18[8];
    hkArray<int32_t> m_small;          // 0x20
    hkArray<int64_t> m_large;          // 0x30
};

// Destructor: frees both arrays, then tears down to the reference-counted base.
void VariableIntArrayImplementation::VariableIntArrayImplementation_dtor()
{
    this->VariableIntArrayImplementation::~VariableIntArrayImplementation();
}
}   // namespace ns_VariableIntArrayImplementation_dtor

// @f4 0x1417ceb30  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1982
namespace ns_VecArrayImplementation_dtor {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* BlockAllocate(int size);
    virtual void BlockFree(void* memory, int size);
    virtual void* BufferAllocate(int& size);
    virtual void BufferFree(void* memory, int size);
};

struct hkDataWorldDict
{
    void* stackAllocator;
    hkMemoryAllocator* debug;
    hkMemoryAllocator* m_tracker;
    hkMemoryAllocator* m_allocator;
};

struct HavokIndexArray
{
    uint32_t* entries;
    int32_t count;
    int32_t capacityAndFlags;

    void ClearAndDeallocate(hkMemoryAllocator* heap)
    {
        const int32_t capacity = capacityAndFlags;
        count = 0;
        if (capacity >= 0)
            heap->BufferFree(entries, (capacity & 0x3fffffff) * 4);
        entries = 0;
        capacityAndFlags = INT_MIN;
    }
};

struct VecArrayImplementation
{
    const void* const* dispatch;
    uint32_t referenceCount;
    uint32_t memoryFlags;
    HavokIndexArray indices;
    hkDataWorldDict* router;
};

extern const void* const VecArrayImplementation_vftable[];
extern const void* const hkDataRefCounted_vftable[];

void VecArrayImplementation_dtor(VecArrayImplementation* array)
{
    array->dispatch = VecArrayImplementation_vftable;
    array->indices.ClearAndDeallocate(array->router->m_allocator);
    array->dispatch = hkDataRefCounted_vftable;
}
}   // namespace ns_VecArrayImplementation_dtor

// @f4 0x1417cebe0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:437
namespace ns_hkDataClassDict_dtor {
struct hkDataClassDict;
struct hkDataRefCounted;

struct hkDataClassDict
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m_name; // +0x18
    uint8_t pad20[0x8];
    hkDataRefCounted* m_parent; // +0x28
};

struct hkDataRefCounted
{
    virtual void vf0(int);
    uint8_t pad8[0x4];
    int m_count; // +0xc
};

extern unsigned char hkDataRefCounted_vftable[];
extern unsigned char hkDataClassDict_vftable[];
void hkDataClassDict_selfDestruct(hkDataClassDict*);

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

void* hkDataClassDict_dtor(hkDataClassDict* apArg1)
{
    apArg1->m0 = hkDataClassDict_vftable;
    hkDataClassDict_selfDestruct(apArg1);
    if (apArg1->m_parent != 0)
    {
        hkDataRefCounted* value2 = apArg1->m_parent;
        if (--apArg1->m_parent->m_count == 0)
        {
            value2->vf0(1);
        }
    }
    (&apArg1->m_parent)[0] = 0;
    if (apArg1->m_name != 0)
    {
        HkRemoveReference(apArg1->m_name);
    }
    apArg1->m_name = 0;
    apArg1->m0 = hkDataRefCounted_vftable;
    return hkDataRefCounted_vftable;
}
}   // namespace ns_hkDataClassDict_dtor

// @f4 0x1417cec80  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:774
namespace ns_hkDataObjectDict_dtor {
typedef void (*StoredCallback1)(uint64_t, uint64_t);
extern uint8_t hkDataRefCounted_vftable[];
extern uint8_t hkDataObjectDict_vftable[];
void hkDataObjectDict_selfDestruct();

void hkDataObjectDict_dtor(uint64_t *self)

{
  int *destination1;
  uint64_t *value2;

  *self = (uint64_t)hkDataObjectDict_vftable;
  hkDataObjectDict_selfDestruct();
  value2 = (uint64_t *)self[2];
  if (value2 != (uint64_t *)0x0) {
    destination1 = (int *)((int64_t)value2 + 0xc);
    *destination1 = *destination1 + -1;
    if (*destination1 == 0) {
      (*reinterpret_cast<const StoredCallback1*>(*value2))((uint64_t)(value2), (uint64_t)(1));
    }
  }
  self[2] = 0;
  *self = (uint64_t)hkDataRefCounted_vftable;
  return;
}
}   // namespace ns_hkDataObjectDict_dtor

// @f4 0x1417ced00  Havok/common/base/container/pointermap/hkpointermap.h:85
namespace ns_hkPointerMap_hkDataArrayImpl_int_hkContainerHeapAllocator_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator new of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void* hkPointerMap_hkDataArrayImpl_int_hkContainerHeapAllocator_operator_new()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x10);
}
}   // namespace ns_hkPointerMap_hkDataArrayImpl_int_hkContainerHeapAllocator_operator_new

// @f4 0x1417ced30  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:64
namespace ns_InternedStringRefCounted_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* InternedStringRefCounted_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_InternedStringRefCounted_operator_new

// @f4 0x1417ced60  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:240
namespace ns_hkDataWorldDict_ObjectTracker_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator new of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void* hkDataWorldDict_ObjectTracker_operator_new()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0xb8);
}
}   // namespace ns_hkDataWorldDict_ObjectTracker_operator_new

// @f4 0x1417ced90  Havok/common/serialize/data/hkDataObjectImpl.h:55
namespace ns_hkDataRefCounted_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hkDataRefCounted_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_hkDataRefCounted_operator_new

// @f4 0x1417cedc0  Havok/common/base/container/pointermap/hkpointermap.h:85
namespace ns_hkPointerMap_operator_delete_hkDataArrayImpl {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkPointerMap_operator_delete_hkDataArrayImpl(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x10);
    }
}
}   // namespace ns_hkPointerMap_operator_delete_hkDataArrayImpl

// @f4 0x1417cee00  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:335
namespace ns_hkDataClassDict_Enum_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkDataClassDict_Enum_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x18);
    }
}
}   // namespace ns_hkDataClassDict_Enum_operator_delete

// @f4 0x1417cee40  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:64
namespace ns_InternedStringRefCounted_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void InternedStringRefCounted_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_InternedStringRefCounted_operator_delete

// @f4 0x1417cee90  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:240
namespace ns_hkDataWorldDict_ObjectTracker_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkDataWorldDict_ObjectTracker_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0xb8);
    }
}
}   // namespace ns_hkDataWorldDict_ObjectTracker_operator_delete

// @f4 0x1417ceed0  Havok/common/serialize/data/hkDataObjectImpl.h:55
namespace ns_hkDataRefCounted_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void hkDataRefCounted_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hkDataRefCounted_operator_delete

// @f4 0x1417cef20  Havok/common/serialize/data/hkDataObject.h:436
namespace ns_hkDataWorld_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void hkDataWorld_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hkDataWorld_operator_delete

// @f4 0x1417cef70  Havok/common/serialize/data/dict/hkDataObjectDict.h:29
namespace ns_hkDataWorldDict_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void hkDataWorldDict_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hkDataWorldDict_operator_delete

// @f4 0x1417cefc0  Havok/common/base/types/hkrefptr.inl:109
void hkRefPtr_InternedStringRefCounted_operator_assign(SharedObject** slot, SharedObject* object)
{
    if (object && object->owners) {
        long old;
        long updated;
        do {
            old = object->bits;
            updated = (((old + 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&object->bits, updated, old) != old);
    }
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = object;
}

// @f4 0x1417cf050  Havok/common/base/types/hkrefptr.inl:109
typedef void (*StoredCallback1)(uint64_t, uint64_t);

void hkRefPtr_hkDataClassDict_operator_assign(int64_t *self,int64_t e)

{

  int *destination1;

  uint64_t *value2;

  if (e != 0) {

    ((fields::hkDataClassDict *)e)->m_count = ((fields::hkDataClassDict *)e)->m_count + 1;

  }

  value2 = (uint64_t *)*self;

  if (value2 != (uint64_t *)0x0) {

    destination1 = (int *)((int64_t)value2 + 0xc);

    *destination1 = *destination1 + -1;

    if (*destination1 == 0) {

      (*reinterpret_cast<const StoredCallback1*>(*value2))((uint64_t)(value2), (uint64_t)(1));

      *self = e;

      return;

    }

  }

  *self = e;

  return;

}

// @f4 0x1417cf280
namespace ns_BasicArrayImplementation_unsigned_char_scalar_deleting_dtor {
// G030 (havok): referenced-array re-seat, 165 B. The object opens as the
// basic-array view, borrows the referenced block's resize operation while
// its count word is unflagged (the capacity field uses bit 31 as the
// "never allocated" sentinel, so the signed high-bit test guards the
// resize and CAPACITY_MASK 0x3fffffff strips the flag bits), then
// re-stamps as the data-ref object with buffers and counters cleared,
// and frees through the referenced-object class delete when the
// deleting flag is on.
// Field layout verified from the pack of the claim: vft +0x00, u64 word
// +0x08, data +0x10, dword flag field +0x18 (32-bit zero before the
// branch), signed count/capacity word +0x1c, block +0x20. The byte span
// keeps its own mask and multiply: (cf & 0x3fffffff) stays and+shl,
// while (x & 0x3fffffff) << 2 gets folded into a scaled lea by the
// compiler. m_block is a volatile member (property of the stand-in type,
// cf. R1510/L520 — not a volatile local) which pins the count read and
// the ops dereference at their shipped positions.
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsSlot);
extern unsigned int hkMemoryRouter_s_memoryRouter;    // hkMemoryRouter::s_memoryRouter TLS index
extern unsigned char BasicArrayImplementation_unsigned_char_vftable[]; // BasicArrayImplementation<char> vftable
extern unsigned char hkDataRefCounted_vftable[]; // hkDataRefCounted vftable

typedef unsigned long long hkUptr;
typedef unsigned int hkUint32;
typedef int hkInt32;


class hkArrayOps {
public:
    virtual ~hkArrayOps();
    virtual void vslot1(); virtual void vslot2(); virtual void vslot3();
    virtual void resizeBytes(void* data, unsigned int nbytes);       // vft slot +0x20
};

struct hkDataRefCountedStub {
    void** volatile m_vft;      // +0x00
    void* m_reserved0;          // +0x08
    void* m_data;               // +0x10
    hkUint32 m_extra;           // +0x18 (dword zero store before the branch)
    hkInt32 m_countFlag;        // +0x1c capacity word with the flag bits
    void* volatile m_block;     // +0x20
};

void* BasicArrayImplementation_unsigned_char_scalar_deleting_dtor(void* self, hkUint32 flags)
{
    hkDataRefCountedStub* o = static_cast<hkDataRefCountedStub*>(self);
    o->m_vft = reinterpret_cast<void**>(BasicArrayImplementation_unsigned_char_vftable);                 // base-view ctor vft
    hkUptr blk = reinterpret_cast<hkUptr>(o->m_block);
    hkArrayOps* ops = *reinterpret_cast<hkArrayOps**>(reinterpret_cast<char*>(blk) + 0x18);
    hkInt32 cf = o->m_countFlag;
    o->m_extra = 0;
    if (cf >= 0) {                                                      // signed: high bit set = no resize
        ops->resizeBytes(o->m_data, (cf & 0x3fffffff));             // strip flags, elements * sizeof(elem)
    }
    o->m_data = 0;
    o->m_countFlag = static_cast<hkInt32>(0x80000000);                  // sentinel: re-stamped object owns nothing
    o->m_vft = reinterpret_cast<void**>(hkDataRefCounted_vftable);                 // data-ref vft
    if (flags & 1) {                                                    // deleting destructor
        hkUint32 n = 0x30;
        const unsigned short stored = *reinterpret_cast<unsigned short*>(
            static_cast<char*>(self) + 0xa);                            // memSizeAndRefCount high half
        if (stored != 0xffff) {
            n = stored;
        }
        hkMemoryAllocator* heap = *reinterpret_cast<hkMemoryAllocator**>(
            static_cast<char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)) + 0x58);
        heap->blockFree(self, n);
    }
    return self;
}
}   // namespace ns_BasicArrayImplementation_unsigned_char_scalar_deleting_dtor

// @f4 0x1417cf330
namespace ns_BasicArrayImplementation_float_scalar_deleting_dtor {
// G030 (havok): referenced-array re-seat, 165 B. The object opens as the
// basic-array view, borrows the referenced block's resize operation while
// its count word is unflagged (the capacity field uses bit 31 as the
// "never allocated" sentinel, so the signed high-bit test guards the
// resize and CAPACITY_MASK 0x3fffffff strips the flag bits), then
// re-stamps as the data-ref object with buffers and counters cleared,
// and frees through the referenced-object class delete when the
// deleting flag is on.
// Field layout verified from the pack of the claim: vft +0x00, u64 word
// +0x08, data +0x10, dword flag field +0x18 (32-bit zero before the
// branch), signed count/capacity word +0x1c, block +0x20. The byte span
// keeps its own mask and multiply: (cf & 0x3fffffff) * 4 stays and+shl,
// while (x & 0x3fffffff) << 2 gets folded into a scaled lea by the
// compiler. m_block is a volatile member (property of the stand-in type,
// cf. R1510/L520 — not a volatile local) which pins the count read and
// the ops dereference at their shipped positions.
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsSlot);
extern unsigned int hkMemoryRouter_s_memoryRouter;    // hkMemoryRouter::s_memoryRouter TLS index
extern unsigned char BasicArrayImplementation_float_vftable[]; // BasicArrayImplementation<char> vftable
extern unsigned char hkDataRefCounted_vftable[]; // hkDataRefCounted vftable

typedef unsigned long long hkUptr;
typedef unsigned int hkUint32;
typedef int hkInt32;


class hkArrayOps {
public:
    virtual ~hkArrayOps();
    virtual void vslot1(); virtual void vslot2(); virtual void vslot3();
    virtual void resizeBytes(void* data, unsigned int nbytes);       // vft slot +0x20
};

struct hkDataRefCountedStub {
    void** volatile m_vft;      // +0x00
    void* m_reserved0;          // +0x08
    void* m_data;               // +0x10
    hkUint32 m_extra;           // +0x18 (dword zero store before the branch)
    hkInt32 m_countFlag;        // +0x1c capacity word with the flag bits
    void* volatile m_block;     // +0x20
};

void* BasicArrayImplementation_float_scalar_deleting_dtor(void* self, hkUint32 flags)
{
    hkDataRefCountedStub* o = static_cast<hkDataRefCountedStub*>(self);
    o->m_vft = reinterpret_cast<void**>(BasicArrayImplementation_float_vftable);                 // base-view ctor vft
    hkUptr blk = reinterpret_cast<hkUptr>(o->m_block);
    hkArrayOps* ops = *reinterpret_cast<hkArrayOps**>(reinterpret_cast<char*>(blk) + 0x18);
    hkInt32 cf = o->m_countFlag;
    o->m_extra = 0;
    if (cf >= 0) {                                                      // signed: high bit set = no resize
        ops->resizeBytes(o->m_data, (cf & 0x3fffffff) * 4);             // strip flags, elements * sizeof(elem)
    }
    o->m_data = 0;
    o->m_countFlag = static_cast<hkInt32>(0x80000000);                  // sentinel: re-stamped object owns nothing
    o->m_vft = reinterpret_cast<void**>(hkDataRefCounted_vftable);                 // data-ref vft
    if (flags & 1) {                                                    // deleting destructor
        hkUint32 n = 0x30;
        const unsigned short stored = *reinterpret_cast<unsigned short*>(
            static_cast<char*>(self) + 0xa);                            // memSizeAndRefCount high half
        if (stored != 0xffff) {
            n = stored;
        }
        hkMemoryAllocator* heap = *reinterpret_cast<hkMemoryAllocator**>(
            static_cast<char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)) + 0x58);
        heap->blockFree(self, n);
    }
    return self;
}
}   // namespace ns_BasicArrayImplementation_float_scalar_deleting_dtor

// @f4 0x1417cf490
namespace ns_BasicArrayImplementation_hkDataArrayImpl_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;     // hkMemoryRouter::s_memoryRouter (TLS index)



class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted() throw() {}

    void operator delete(void* p, size_t nbytes)
    {
        hkDataRefCounted* object = static_cast<hkDataRefCounted*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags == 0xFFFF ? (int)nbytes : object->m_memSizeAndFlags);
    }

    uint16_t m_referenceCount;          // 0x08
    uint16_t m_memSizeAndFlags;         // 0x0A
};

class hkDataArrayImpl;

class hkMemoryAllocator
{
public:
    virtual void Unknown00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void Free(void* p, uint32_t count);     // 0x20
};

struct hkDataWorldHolder
{
    char pad00[0x18];
    hkMemoryAllocator* allocator;         // 0x18
};

template <class T>
struct hkArrayBase
{
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            alloc.Free(m_data, getCapacity() * sizeof(T));
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }
    T* m_data;                          // 0x10
    int m_size;                         // 0x18
    int m_capacityAndFlags;             // 0x1C
};

template <class T>
class BasicArrayImplementation : public hkDataRefCounted
{
public:
    virtual ~BasicArrayImplementation() throw()
    {
        m_array._clearAndDeallocate(*m_world->allocator);
    }
    void* BasicArrayImplementation_hkDataArrayImpl_scalar_deleting_dtor(uint32_t flags);
    hkArrayBase<T> m_array;   // 0x10
    hkDataWorldHolder* m_world;         // 0x20
    char pad28[0x8];
};
template <class T>
void* BasicArrayImplementation<T>::BasicArrayImplementation_hkDataArrayImpl_scalar_deleting_dtor(uint32_t flags)
{
    this->BasicArrayImplementation<T>::~BasicArrayImplementation();
    if (flags & 1)
        operator delete(this, sizeof(*this));
    return this;
}
template class BasicArrayImplementation<hkDataArrayImpl*>;
}   // namespace ns_BasicArrayImplementation_hkDataArrayImpl_scalar_deleting_dtor

// @f4 0x1417cf540
namespace ns_BasicArrayImplementation_hkDataObjectImpl_scalar_deleting_dtor {
// G030 (havok): referenced-array re-seat, 165 B. The object opens as the
// basic-array view, borrows the referenced block's resize operation while
// its count word is unflagged (the capacity field uses bit 31 as the
// "never allocated" sentinel, so the signed high-bit test guards the
// resize and CAPACITY_MASK 0x3fffffff strips the flag bits), then
// re-stamps as the data-ref object with buffers and counters cleared,
// and frees through the referenced-object class delete when the
// deleting flag is on.
// Field layout verified from the pack of the claim: vft +0x00, u64 word
// +0x08, data +0x10, dword flag field +0x18 (32-bit zero before the
// branch), signed count/capacity word +0x1c, block +0x20. The byte span
// keeps its own mask and multiply: (cf & 0x3fffffff) * 8 stays and+shl,
// while (x & 0x3fffffff) << 2 gets folded into a scaled lea by the
// compiler. m_block is a volatile member (property of the stand-in type,
// cf. R1510/L520 — not a volatile local) which pins the count read and
// the ops dereference at their shipped positions.
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsSlot);
extern unsigned int hkMemoryRouter_s_memoryRouter;    // hkMemoryRouter::s_memoryRouter TLS index
extern unsigned char BasicArrayImplementation_hkDataObjectImpl_vftable[]; // BasicArrayImplementation<char> vftable
extern unsigned char hkDataRefCounted_vftable[]; // hkDataRefCounted vftable

typedef unsigned long long hkUptr;
typedef unsigned int hkUint32;
typedef int hkInt32;


class hkArrayOps {
public:
    virtual ~hkArrayOps();
    virtual void vslot1(); virtual void vslot2(); virtual void vslot3();
    virtual void resizeBytes(void* data, unsigned int nbytes);       // vft slot +0x20
};

struct hkDataRefCountedStub {
    void** volatile m_vft;      // +0x00
    void* m_reserved0;          // +0x08
    void* m_data;               // +0x10
    hkUint32 m_extra;           // +0x18 (dword zero store before the branch)
    hkInt32 m_countFlag;        // +0x1c capacity word with the flag bits
    void* volatile m_block;     // +0x20
};

void* BasicArrayImplementation_hkDataObjectImpl_scalar_deleting_dtor(void* self, hkUint32 flags)
{
    hkDataRefCountedStub* o = static_cast<hkDataRefCountedStub*>(self);
    o->m_vft = reinterpret_cast<void**>(BasicArrayImplementation_hkDataObjectImpl_vftable);                 // base-view ctor vft
    hkUptr blk = reinterpret_cast<hkUptr>(o->m_block);
    hkArrayOps* ops = *reinterpret_cast<hkArrayOps**>(reinterpret_cast<char*>(blk) + 0x18);
    hkInt32 cf = o->m_countFlag;
    o->m_extra = 0;
    if (cf >= 0) {                                                      // signed: high bit set = no resize
        ops->resizeBytes(o->m_data, (cf & 0x3fffffff) * 8);             // strip flags, elements * sizeof(elem)
    }
    o->m_data = 0;
    o->m_countFlag = static_cast<hkInt32>(0x80000000);                  // sentinel: re-stamped object owns nothing
    o->m_vft = reinterpret_cast<void**>(hkDataRefCounted_vftable);                 // data-ref vft
    if (flags & 1) {                                                    // deleting destructor
        hkUint32 n = 0x30;
        const unsigned short stored = *reinterpret_cast<unsigned short*>(
            static_cast<char*>(self) + 0xa);                            // memSizeAndRefCount high half
        if (stored != 0xffff) {
            n = stored;
        }
        hkMemoryAllocator* heap = *reinterpret_cast<hkMemoryAllocator**>(
            static_cast<char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)) + 0x58);
        heap->blockFree(self, n);
    }
    return self;
}
}   // namespace ns_BasicArrayImplementation_hkDataObjectImpl_scalar_deleting_dtor

// @f4 0x1417cf5f0
namespace ns_hkPointerMap_scalar_deleting_dtor_hkDataArrayImpl {
struct Result2;
class hkMemoryAllocator;

struct Result2
{
	char pad00[0x58];
	hkMemoryAllocator* p58;
};

class hkMemoryAllocator
{

public:
	virtual void V0();
	virtual void blockAlloc();
	virtual void blockFree(unsigned __int64, unsigned int);
};

extern unsigned int hkMemoryRouter_s_memoryRouter;
extern char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_clearAndDeallocate_uint64(unsigned __int64, void*);
void hkMapBase_dtor_uint64(unsigned __int64);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

unsigned __int64 hkPointerMap_scalar_deleting_dtor_hkDataArrayImpl(unsigned __int64 auiArg0, unsigned int auiArg1)
{
	hkMapBase_clearAndDeallocate_uint64(auiArg0, hkContainerHeapAllocator_s_alloc);
	hkMapBase_dtor_uint64(auiArg0);
	if (((unsigned char)((unsigned int)auiArg1) & 1))
	{
	if (auiArg0)
	{
	Result2* r2 = (Result2*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
	r2->p58->blockFree(auiArg0, 0x10);
	}
	}
	return auiArg0;
}
}   // namespace ns_hkPointerMap_scalar_deleting_dtor_hkDataArrayImpl

// @f4 0x1417cf650
namespace ns_ArrayArrayImplementation_scalar_deleting_dtor {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




extern void ArrayArrayImplementation_dtor(hkReferencedObject* self);   // the class's destructor, out of line

// scalar deleting destructor of a Havok referenced object (HK_DECLARE_CLASS_ALLOCATOR delete)
void* ArrayArrayImplementation_scalar_deleting_dtor(hkReferencedObject* self, unsigned int flags)
{
    ArrayArrayImplementation_dtor(self);
    if (flags & 1)
    {
        hkReferencedObject::operator delete(self, 0x30);
    }
    return self;
}
}   // namespace ns_ArrayArrayImplementation_scalar_deleting_dtor

// @f4 0x1417cf6b0
namespace ns_ArrayOfTuplesImplementation_scalar_deleting_dtor {
extern const void* const ArrayOfTuplesImplementation_vftable[];
extern const void* const hkDataRefCounted_vftable[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern void* (__stdcall* imp_TlsGetValue)(uint32_t index);

struct hkDataRefCounted {
    virtual void unk00(int flags);
    uint32_t m_memSizeAndExternalCount;
    uint32_t m_count;
};

struct ArrayOfTuplesImplementation {
    const void* const* vtable;
    uint32_t m_memSizeAndExternalCount;
    uint32_t m_count;
    uint32_t field10;
    uint32_t unk14;
    hkDataRefCounted* m_impl;
    uint64_t unk20;
    hkDataRefCounted* m_swizzle;
};

struct Object {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* memory, uint32_t size);
};

struct TlsBlock {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t field10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    Object* allocator;
};

void* ArrayOfTuplesImplementation_scalar_deleting_dtor(ArrayOfTuplesImplementation* object, uint32_t flags)
{
    object->vtable = ArrayOfTuplesImplementation_vftable;

    hkDataRefCounted* first = object->m_impl;
    if (first != 0 && --first->m_count == 0)
        first->unk00(1);

    hkDataRefCounted* second = object->m_swizzle;
    if (second != 0 && --second->m_count == 0)
        second->unk00(1);

    object->vtable = hkDataRefCounted_vftable;

    if (flags & 1)
    {
        uint32_t size = 0x30;
        uint16_t stored = *(uint16_t*)((uint8_t*)object + 0xa);
        if (stored != 0xffff)
            size = stored;

        TlsBlock* tls = (TlsBlock*)imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
        Object* allocator = tls->allocator;
        allocator->unk10(object, size);
    }

    return object;
}
}   // namespace ns_ArrayOfTuplesImplementation_scalar_deleting_dtor

// @f4 0x1417cf750
namespace ns_ByteArrayImplementation_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;     // hkMemoryRouter::s_memoryRouter (TLS index)



class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted() throw() {}

    void operator delete(void* p, size_t nbytes)
    {
        hkDataRefCounted* object = static_cast<hkDataRefCounted*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags == 0xFFFF ? (int)nbytes : object->m_memSizeAndFlags);
    }

    uint16_t m_referenceCount;          // 0x08
    uint16_t m_memSizeAndFlags;         // 0x0A
};

class hkMemoryAllocator
{
public:
    virtual void Unknown00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void Free(void* p, uint32_t count);     // 0x20
};

struct hkDataWorldHolder
{
    char pad00[0x18];
    hkMemoryAllocator* allocator;         // 0x18
};

template <class T>
struct hkArrayBase
{
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            alloc.Free(m_data, getCapacity() * sizeof(T));
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }
    T* m_data;                          // 0x10
    int m_size;                         // 0x18
    int m_capacityAndFlags;             // 0x1C
};

template <class T>
class BasicArrayImplementation : public hkDataRefCounted
{
public:
    virtual ~BasicArrayImplementation() throw()
    {
        m_array._clearAndDeallocate(*m_world->allocator);
    }
    void* ByteArrayImplementation_scalar_deleting_dtor(uint32_t flags);
    hkArrayBase<T> m_array;   // 0x10
    hkDataWorldHolder* m_world;         // 0x20
    char pad28[0x8];
};
template <class T>
void* BasicArrayImplementation<T>::ByteArrayImplementation_scalar_deleting_dtor(uint32_t flags)
{
    this->BasicArrayImplementation<T>::~BasicArrayImplementation();
    if (flags & 1)
        operator delete(this, sizeof(*this));
    return this;
}
template class BasicArrayImplementation<unsigned char>;
}   // namespace ns_ByteArrayImplementation_scalar_deleting_dtor

// @f4 0x1417cf800
namespace ns_CstringArrayImplementation_scalar_deleting_dtor {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




extern void CstringArrayImplementation_dtor(hkReferencedObject* self);   // the class's destructor, out of line

// scalar deleting destructor of a Havok referenced object (HK_DECLARE_CLASS_ALLOCATOR delete)
void* CstringArrayImplementation_scalar_deleting_dtor(hkReferencedObject* self, unsigned int flags)
{
    CstringArrayImplementation_dtor(self);
    if (flags & 1)
    {
        hkReferencedObject::operator delete(self, 0x30);
    }
    return self;
}
}   // namespace ns_CstringArrayImplementation_scalar_deleting_dtor

// @f4 0x1417cf860
namespace ns_hkDataClassDict_Enum_scalar_deleting_dtor {
class hkMemoryAllocator {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t blockFree(uint64_t, uint32_t) = 0;
};

extern uint32_t hkMemoryRouter_s_memoryRouter;

uint64_t hkDataClassDict_Enum_scalar_deleting_dtor(uint64_t arg1, uint64_t arg2)
{
    if (!((static_cast<uint8_t>(arg2) & 1) == 0)) {
        if (!(arg1 == 0)) {
            const uint32_t value191 = hkMemoryRouter_s_memoryRouter;
            const uint64_t callResult251 = reinterpret_cast<uintptr_t>(TlsGetValue(static_cast<DWORD>(value191)));
            const uint64_t value401 = *reinterpret_cast<const uint64_t*>(callResult251 + 0x58);
            const uint64_t value441 = *reinterpret_cast<const uint64_t*>(value401);
            reinterpret_cast<hkMemoryAllocator*>(value401)->blockFree(arg1, 0x18);
        }
    }
    return arg1;
}
}   // namespace ns_hkDataClassDict_Enum_scalar_deleting_dtor

// @f4 0x1417cf8a0
namespace ns_InternedStringRefCounted_scalar_deleting_dtor {
struct InternedStringRefCounted;
struct Result0;
class hkMemoryAllocator;

struct InternedStringRefCounted
{
	void** pVtable;
	char pad08[0x2];
	unsigned short ua;
};

struct Result0
{
	char pad00[0x58];
	hkMemoryAllocator* p58;
};

class hkMemoryAllocator
{

public:
	virtual void V0();
	virtual void blockAlloc();
	virtual void blockFree(InternedStringRefCounted*, unsigned int);
};

extern unsigned int hkMemoryRouter_s_memoryRouter;
extern void* hkBaseObject_vftable[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

InternedStringRefCounted* InternedStringRefCounted_scalar_deleting_dtor(InternedStringRefCounted* apThis, unsigned char auiArg1)
{
	apThis->pVtable = hkBaseObject_vftable;
	if (((unsigned char)auiArg1 & 1))
	{
	unsigned short v0 = apThis->ua;
	unsigned int v1;
	v1 = 0x18;
	if ((unsigned short)v0 != 0xffff)
	{
	v1 = (unsigned short)v0;
	}
	Result0* r0 = (Result0*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
	r0->p58->blockFree(apThis, v1);
	}
	return apThis;
}
}   // namespace ns_InternedStringRefCounted_scalar_deleting_dtor

// @f4 0x1417cf900
namespace ns_StructArrayImplementation_Object_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;  // hkMemoryRouter::s_memoryRouter (TLS slot of the thread's router)



// src: RTTI (hkDataRefCounted)
class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted() {}

    uint16_t m_externalCount;  // 08
    uint16_t m_memSize;        // 0a 0xffff: allocated with the class size
    int m_count;               // 0c
};


// src: RTTI (StructArrayImplementation::Object, the hkDataObject view of one element of a struct array)
class StructArrayImplementation
{
public:
    class Object : public hkDataRefCounted
    {
    public:
        Object* ScalarDeletingDestructor(unsigned int flags);

        static void operator delete(void* p)
        {
            Object* object = static_cast<Object*>(p);
            int size = object->m_memSize == 0xffff ? sizeof(Object) : object->m_memSize;
            hkMemoryRouter::getInstance().heap().blockFree(p, size);
        }

        StructArrayImplementation* m_impl;  // 10
        int m_index;                        // 18
    };
};

// src: RTTI, virtual slot 0 (scalar deleting destructor)
StructArrayImplementation::Object* StructArrayImplementation::Object::ScalarDeletingDestructor(unsigned int flags)
{
    this->Object::~Object();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_StructArrayImplementation_Object_scalar_deleting_dtor

// @f4 0x1417cf960
namespace ns_hkDataWorldDict_ObjectTracker_scalar_deleting_dtor {
struct Result1;
class hkMemoryAllocator;

struct Result1
{
	char pad00[0x58];
	hkMemoryAllocator* p58;
};

class hkMemoryAllocator
{

public:
	virtual void V0();
	virtual void blockAlloc();
	virtual void blockFree(unsigned __int64, unsigned int);
};

extern unsigned int hkMemoryRouter_s_memoryRouter;
void hkDataWorldDict_ObjectTracker_dtor();
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

unsigned __int64 hkDataWorldDict_ObjectTracker_scalar_deleting_dtor(unsigned __int64 auiArg0, unsigned int auiArg1)
{
	hkDataWorldDict_ObjectTracker_dtor();
	if (((unsigned char)((unsigned int)auiArg1) & 1))
	{
	if (auiArg0)
	{
	Result1* r1 = (Result1*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
	r1->p58->blockFree(auiArg0, 0xb8);
	}
	}
	return auiArg0;
}
}   // namespace ns_hkDataWorldDict_ObjectTracker_scalar_deleting_dtor

// @f4 0x1417cf9b0
namespace ns_PointerArrayImplementation_scalar_deleting_dtor {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




extern void PointerArrayImplementation_dtor(hkReferencedObject* self);   // the class's destructor, out of line

// scalar deleting destructor of a Havok referenced object (HK_DECLARE_CLASS_ALLOCATOR delete)
void* PointerArrayImplementation_scalar_deleting_dtor(hkReferencedObject* self, unsigned int flags)
{
    PointerArrayImplementation_dtor(self);
    if (flags & 1)
    {
        hkReferencedObject::operator delete(self, 0x30);
    }
    return self;
}
}   // namespace ns_PointerArrayImplementation_scalar_deleting_dtor

// @f4 0x1417cfa10
namespace ns_RealArrayImplementation_scalar_deleting_dtor {
// G030 (havok): referenced-array re-seat, 165 B. The object opens as the
// basic-array view, borrows the referenced block's resize operation while
// its count word is unflagged (the capacity field uses bit 31 as the
// "never allocated" sentinel, so the signed high-bit test guards the
// resize and CAPACITY_MASK 0x3fffffff strips the flag bits), then
// re-stamps as the data-ref object with buffers and counters cleared,
// and frees through the referenced-object class delete when the
// deleting flag is on.
// Field layout verified from the pack of the claim: vft +0x00, u64 word
// +0x08, data +0x10, dword flag field +0x18 (32-bit zero before the
// branch), signed count/capacity word +0x1c, block +0x20. The byte span
// keeps its own mask and multiply: (cf & 0x3fffffff) * 4 stays and+shl,
// while (x & 0x3fffffff) << 2 gets folded into a scaled lea by the
// compiler. m_block is a volatile member (property of the stand-in type,
// cf. R1510/L520 — not a volatile local) which pins the count read and
// the ops dereference at their shipped positions.
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsSlot);
extern unsigned int hkMemoryRouter_s_memoryRouter;    // hkMemoryRouter::s_memoryRouter TLS index
extern unsigned char BasicArrayImplementation_float_vftable[]; // BasicArrayImplementation<char> vftable
extern unsigned char hkDataRefCounted_vftable[]; // hkDataRefCounted vftable

typedef unsigned long long hkUptr;
typedef unsigned int hkUint32;
typedef int hkInt32;


class hkArrayOps {
public:
    virtual ~hkArrayOps();
    virtual void vslot1(); virtual void vslot2(); virtual void vslot3();
    virtual void resizeBytes(void* data, unsigned int nbytes);       // vft slot +0x20
};

struct hkDataRefCountedStub {
    void** volatile m_vft;      // +0x00
    void* m_reserved0;          // +0x08
    void* m_data;               // +0x10
    hkUint32 m_extra;           // +0x18 (dword zero store before the branch)
    hkInt32 m_countFlag;        // +0x1c capacity word with the flag bits
    void* volatile m_block;     // +0x20
};

void* RealArrayImplementation_scalar_deleting_dtor(void* self, hkUint32 flags)
{
    hkDataRefCountedStub* o = static_cast<hkDataRefCountedStub*>(self);
    o->m_vft = reinterpret_cast<void**>(BasicArrayImplementation_float_vftable);                 // base-view ctor vft
    hkUptr blk = reinterpret_cast<hkUptr>(o->m_block);
    hkArrayOps* ops = *reinterpret_cast<hkArrayOps**>(reinterpret_cast<char*>(blk) + 0x18);
    hkInt32 cf = o->m_countFlag;
    o->m_extra = 0;
    if (cf >= 0) {                                                      // signed: high bit set = no resize
        ops->resizeBytes(o->m_data, (cf & 0x3fffffff) * 4);             // strip flags, elements * sizeof(elem)
    }
    o->m_data = 0;
    o->m_countFlag = static_cast<hkInt32>(0x80000000);                  // sentinel: re-stamped object owns nothing
    o->m_vft = reinterpret_cast<void**>(hkDataRefCounted_vftable);                 // data-ref vft
    if (flags & 1) {                                                    // deleting destructor
        hkUint32 n = 0x30;
        const unsigned short stored = *reinterpret_cast<unsigned short*>(
            static_cast<char*>(self) + 0xa);                            // memSizeAndRefCount high half
        if (stored != 0xffff) {
            n = stored;
        }
        hkMemoryAllocator* heap = *reinterpret_cast<hkMemoryAllocator**>(
            static_cast<char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)) + 0x58);
        heap->blockFree(self, n);
    }
    return self;
}
}   // namespace ns_RealArrayImplementation_scalar_deleting_dtor

// @f4 0x1417cfac0
namespace ns_RealArrayView_scalar_deleting_dtor {
struct RealArrayView;
struct Result0;
class hkMemoryAllocator;

struct RealArrayView
{
	void** pVtable;
	char pad08[0x2];
	unsigned short ua;
};

struct Result0
{
	char pad00[0x58];
	hkMemoryAllocator* p58;
};

class hkMemoryAllocator
{

public:
	virtual void V0();
	virtual void blockAlloc();
	virtual void blockFree(RealArrayView*, unsigned int);
};

extern unsigned int hkMemoryRouter_s_memoryRouter;
extern void* hkDataRefCounted_vftable[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

RealArrayView* RealArrayView_scalar_deleting_dtor(RealArrayView* apThis, unsigned char auiArg1)
{
	apThis->pVtable = hkDataRefCounted_vftable;
	if (((unsigned char)auiArg1 & 1))
	{
	unsigned short v0 = apThis->ua;
	unsigned int v1;
	v1 = 0x28;
	if ((unsigned short)v0 != 0xffff)
	{
	v1 = (unsigned short)v0;
	}
	Result0* r0 = (Result0*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
	r0->p58->blockFree(apThis, v1);
	}
	return apThis;
}
}   // namespace ns_RealArrayView_scalar_deleting_dtor

// @f4 0x1417cfb20
namespace ns_StructArrayImplementation_scalar_deleting_dtor {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




extern void StructArrayImplementation_dtor(hkReferencedObject* self);   // the class's destructor, out of line

// scalar deleting destructor of a Havok referenced object (HK_DECLARE_CLASS_ALLOCATOR delete)
void* StructArrayImplementation_scalar_deleting_dtor(hkReferencedObject* self, unsigned int flags)
{
    StructArrayImplementation_dtor(self);
    if (flags & 1)
    {
        hkReferencedObject::operator delete(self, 0x40);
    }
    return self;
}
}   // namespace ns_StructArrayImplementation_scalar_deleting_dtor

// @f4 0x1417cfb80
namespace ns_VariableIntArrayImplementation_scalar_deleting_dtor {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




extern void VariableIntArrayImplementation_dtor(hkReferencedObject* self);   // the class's destructor, out of line

// scalar deleting destructor of a Havok referenced object (HK_DECLARE_CLASS_ALLOCATOR delete)
void* VariableIntArrayImplementation_scalar_deleting_dtor(hkReferencedObject* self, unsigned int flags)
{
    VariableIntArrayImplementation_dtor(self);
    if (flags & 1)
    {
        hkReferencedObject::operator delete(self, 0x48);
    }
    return self;
}
}   // namespace ns_VariableIntArrayImplementation_scalar_deleting_dtor

// @f4 0x1417cfbe0
namespace ns_VecArrayImplementation_scalar_deleting_dtor {
// G030 (havok): referenced-array re-seat, 165 B. The object opens as the
// basic-array view, borrows the referenced block's resize operation while
// its count word is unflagged (the capacity field uses bit 31 as the
// "never allocated" sentinel, so the signed high-bit test guards the
// resize and CAPACITY_MASK 0x3fffffff strips the flag bits), then
// re-stamps as the data-ref object with buffers and counters cleared,
// and frees through the referenced-object class delete when the
// deleting flag is on.
// Field layout verified from the pack of the claim: vft +0x00, u64 word
// +0x08, data +0x10, dword flag field +0x18 (32-bit zero before the
// branch), signed count/capacity word +0x1c, block +0x20. The byte span
// keeps its own mask and multiply: (cf & 0x3fffffff) * 4 stays and+shl,
// while (x & 0x3fffffff) << 2 gets folded into a scaled lea by the
// compiler. m_block is a volatile member (property of the stand-in type,
// cf. R1510/L520 — not a volatile local) which pins the count read and
// the ops dereference at their shipped positions.
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsSlot);
extern unsigned int hkMemoryRouter_s_memoryRouter;    // hkMemoryRouter::s_memoryRouter TLS index
extern unsigned char VecArrayImplementation_vftable[]; // BasicArrayImplementation<char> vftable
extern unsigned char hkDataRefCounted_vftable[]; // hkDataRefCounted vftable

typedef unsigned long long hkUptr;
typedef unsigned int hkUint32;
typedef int hkInt32;


class hkArrayOps {
public:
    virtual ~hkArrayOps();
    virtual void vslot1(); virtual void vslot2(); virtual void vslot3();
    virtual void resizeBytes(void* data, unsigned int nbytes);       // vft slot +0x20
};

struct hkDataRefCountedStub {
    void** volatile m_vft;      // +0x00
    void* m_reserved0;          // +0x08
    void* m_data;               // +0x10
    hkUint32 m_extra;           // +0x18 (dword zero store before the branch)
    hkInt32 m_countFlag;        // +0x1c capacity word with the flag bits
    void* volatile m_block;     // +0x20
};

void* VecArrayImplementation_scalar_deleting_dtor(void* self, hkUint32 flags)
{
    hkDataRefCountedStub* o = static_cast<hkDataRefCountedStub*>(self);
    o->m_vft = reinterpret_cast<void**>(VecArrayImplementation_vftable);                 // base-view ctor vft
    hkUptr blk = reinterpret_cast<hkUptr>(o->m_block);
    hkArrayOps* ops = *reinterpret_cast<hkArrayOps**>(reinterpret_cast<char*>(blk) + 0x18);
    hkInt32 cf = o->m_countFlag;
    o->m_extra = 0;
    if (cf >= 0) {                                                      // signed: high bit set = no resize
        ops->resizeBytes(o->m_data, (cf & 0x3fffffff) * 4);             // strip flags, elements * sizeof(elem)
    }
    o->m_data = 0;
    o->m_countFlag = static_cast<hkInt32>(0x80000000);                  // sentinel: re-stamped object owns nothing
    o->m_vft = reinterpret_cast<void**>(hkDataRefCounted_vftable);                 // data-ref vft
    if (flags & 1) {                                                    // deleting destructor
        hkUint32 n = 0x30;
        const unsigned short stored = *reinterpret_cast<unsigned short*>(
            static_cast<char*>(self) + 0xa);                            // memSizeAndRefCount high half
        if (stored != 0xffff) {
            n = stored;
        }
        hkMemoryAllocator* heap = *reinterpret_cast<hkMemoryAllocator**>(
            static_cast<char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)) + 0x58);
        heap->blockFree(self, n);
    }
    return self;
}
}   // namespace ns_VecArrayImplementation_scalar_deleting_dtor

// @f4 0x1417cfc90
namespace ns_ArrayOfTuplesImplementation_View_scalar_deleting_dtor {
// ArrayOfTuplesImplementation::View::`scalar deleting destructor'  // src: PDB 1.10.155

extern const unsigned char hkDataRefCounted_vftable[];  // hkDataRefCounted::`vftable'
extern unsigned hkMemoryRouter_s_memoryRouter;               // hkMemoryRouter::s_memoryRouter.m_slotID

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);


// src: PDB 1.10.155 hkMemoryRouter
struct hkMemoryRouter
{
    unsigned char stack[0x50];
    hkMemoryAllocator* m_temp;
    hkMemoryAllocator* m_heap;
};

// src: PDB 1.10.155 hkDataRefCounted (the base whose fields this destructor uses)
struct View
{
    const unsigned char* vftable;              // 0x00
    unsigned char padding[2];                  // 0x08
    unsigned short m_memSizeAndExternalCount;  // 0x0a (high half of the dword)
};

// Restores the base vtable, then frees the object's storage when the flags ask for it.
View* ArrayOfTuplesImplementation_View_scalar_deleting_dtor(View* self, char flags)
{
    self->vftable = hkDataRefCounted_vftable;
    if ((flags & 1) != 0)
    {
        unsigned int size = 32;
        if (self->m_memSizeAndExternalCount != (unsigned short)0xffff)
            size = self->m_memSizeAndExternalCount;

        hkMemoryRouter* router = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        router->m_heap->blockFree(self, (int)size);
    }
    return self;
}
}   // namespace ns_ArrayOfTuplesImplementation_View_scalar_deleting_dtor

// @f4 0x1417cfcf0
namespace ns_hkDataArrayImpl_scalar_deleting_dtor {
// src: PC_PDB_2019 0x1417cfcf0
// hkbLayerGeneratorInternalState's scalar deleting destructor: frees the layer state array, then (when asked)
// returns the object to the thread's Havok heap using its recorded allocation size.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

struct hkContainerHeapAllocator
{
    class Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get();
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance();
    hkMemoryAllocator& heap() { return *m_heap; }

    uint8_t unk00[0x58];
    hkMemoryAllocator* m_heap;
};

extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
extern unsigned long hkMemoryRouter_s_memoryRouter;                         // hkMemoryRouter::s_memoryRouter (TLS index)

inline hkMemoryAllocator& hkContainerHeapAllocator::get()
{
    return hkContainerHeapAllocator_s_alloc;
}

inline hkMemoryRouter& hkMemoryRouter::getInstance()
{
    return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
}



class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted() {}

    uint16_t m_referenceCount;
    uint16_t m_memSizeAndFlags;
};

class __declspec(novtable) hkDataArrayImpl : public hkDataRefCounted
{
public:
    virtual ~hkDataArrayImpl() {}

    void operator delete(void* p)
    {
        hkDataRefCounted* b = static_cast<hkDataRefCounted*>(p);
        int size = (b->m_memSizeAndFlags == 0xffff) ? (int)sizeof(hkDataArrayImpl) : b->m_memSizeAndFlags;
        hkMemoryRouter::getInstance().heap().blockFree(p, size);
    }

    void* hkDataArrayImpl_scalar_deleting_dtor(unsigned int auiFlags);
};

// The compiler-generated deleting destructor, written out under the placeholder name.
void* hkDataArrayImpl::hkDataArrayImpl_scalar_deleting_dtor(unsigned int auiFlags)
{
    this->hkDataArrayImpl::~hkDataArrayImpl();
    if (auiFlags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_hkDataArrayImpl_scalar_deleting_dtor

// @f4 0x1417cfd50
namespace ns_hkDataClassDict_scalar_deleting_dtor {
// src: PC_PDB_2019 0x1417cfd50
// hkDataClassDict's vector deleting destructor: runs the destructor, then (when asked) returns the object to the thread's
// Havok heap using its recorded allocation size (or the class size when none was recorded).

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);


class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance();
    hkMemoryAllocator& heap() { return *m_heap; }

    uint8_t unk00[0x58];
    hkMemoryAllocator* m_heap;
};

extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS index)

inline hkMemoryRouter& hkMemoryRouter::getInstance()
{
    return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
}


class hkReferencedObject : public hkBaseObject
{
public:
    uint16_t m_referenceCount;
    uint16_t m_memSizeAndFlags;
};

class __declspec(novtable) hkDataClassDict : public hkReferencedObject
{
public:
    virtual ~hkDataClassDict();

    void operator delete(void* p)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        int size = (b->m_memSizeAndFlags == 0xffff) ? (int)sizeof(hkDataClassDict) : b->m_memSizeAndFlags;
        hkMemoryRouter::getInstance().heap().blockFree(p, size);
    }

    void* hkDataClassDict_scalar_deleting_dtor(unsigned int auiFlags);

    uint8_t unk10[0x60 - 0x10];
};

// The compiler-generated vector deleting destructor, written out under the placeholder name.
void* hkDataClassDict::hkDataClassDict_scalar_deleting_dtor(unsigned int auiFlags)
{
    this->hkDataClassDict::~hkDataClassDict();
    if (auiFlags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_hkDataClassDict_scalar_deleting_dtor

// @f4 0x1417cfdb0
namespace ns_hkDataClassImpl_scalar_deleting_dtor {
// src: PC_PDB_2019 0x1417cfdb0
// hkbLayerGeneratorInternalState's scalar deleting destructor: frees the layer state array, then (when asked)
// returns the object to the thread's Havok heap using its recorded allocation size.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

struct hkContainerHeapAllocator
{
    class Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get();
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance();
    hkMemoryAllocator& heap() { return *m_heap; }

    uint8_t unk00[0x58];
    hkMemoryAllocator* m_heap;
};

extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
extern unsigned long hkMemoryRouter_s_memoryRouter;                         // hkMemoryRouter::s_memoryRouter (TLS index)

inline hkMemoryAllocator& hkContainerHeapAllocator::get()
{
    return hkContainerHeapAllocator_s_alloc;
}

inline hkMemoryRouter& hkMemoryRouter::getInstance()
{
    return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
}



class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted() {}

    uint16_t m_referenceCount;
    uint16_t m_memSizeAndFlags;
};

class __declspec(novtable) hkDataClassImpl : public hkDataRefCounted
{
public:
    virtual ~hkDataClassImpl() {}

    void operator delete(void* p)
    {
        hkDataRefCounted* b = static_cast<hkDataRefCounted*>(p);
        int size = (b->m_memSizeAndFlags == 0xffff) ? (int)sizeof(hkDataClassImpl) : b->m_memSizeAndFlags;
        hkMemoryRouter::getInstance().heap().blockFree(p, size);
    }

    void* hkDataClassImpl_scalar_deleting_dtor(unsigned int auiFlags);
};

// The compiler-generated deleting destructor, written out under the placeholder name.
void* hkDataClassImpl::hkDataClassImpl_scalar_deleting_dtor(unsigned int auiFlags)
{
    this->hkDataClassImpl::~hkDataClassImpl();
    if (auiFlags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_hkDataClassImpl_scalar_deleting_dtor

// @f4 0x1417cfe10
namespace ns_hkDataObjectDict_scalar_deleting_dtor {
struct hkDataObjectDict;
struct hkDataRefCounted;
struct Object3;
struct hkMemoryAllocator;

struct hkDataObjectDict
{
    void* m0; // +0x0
    uint8_t pad8[0x2];
    unsigned short ma; // +0xa
    uint8_t padc[0x4];
    hkDataRefCounted* m_class; // +0x10
};

struct hkDataRefCounted
{
    virtual void vf0(int);
    uint8_t pad8[0x4];
    int m_count; // +0xc
};

struct Object3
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
extern unsigned char hkDataRefCounted_vftable[];
extern unsigned char hkDataObjectDict_vftable[];
void hkDataObjectDict_selfDestruct(hkDataObjectDict*, int);
extern "C" __declspec(dllimport) Object3* __stdcall TlsGetValue(int);

void* hkDataObjectDict_scalar_deleting_dtor(hkDataObjectDict* apArg1, int apArg2)
{
    apArg1->m0 = hkDataObjectDict_vftable;
    hkDataObjectDict_selfDestruct(apArg1, apArg2);
    if (apArg1->m_class != 0)
    {
        hkDataRefCounted* value2 = apArg1->m_class;
        if (--apArg1->m_class->m_count == 0)
        {
            value2->vf0(1);
        }
    }
    apArg1->m_class = 0;
    apArg1->m0 = hkDataRefCounted_vftable;
    if ((apArg2 & 1) != 0)
    {
        int value4 = 0x30;
        if (apArg1->ma != 0xffff)
        {
            value4 = apArg1->ma;
        }
        Object3* result3 = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        result3->m58->blockFree(apArg1, value4);
    }
    return apArg1;
}
}   // namespace ns_hkDataObjectDict_scalar_deleting_dtor

// @f4 0x1417cfea0
namespace ns_hkDataObjectImpl_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern unsigned long hkMemoryRouter_s_memoryRouter;     // hkMemoryRouter::s_memoryRouter (TLS index)


class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter); }
    hkMemoryAllocator& heap() { return *m_heap; }

    char pad00[0x58];
    hkMemoryAllocator* m_heap;          // 0x58
};

class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted() throw() {}
    uint16_t m_pad08;                   // 0x08
    uint16_t m_memSizeAndFlags;         // 0x0A
    char pad0C[4];
};

// src: PC_PDB_2019 0x1417cfea0
class __declspec(novtable) hkDataObjectImpl : public hkDataRefCounted
{
public:
    virtual ~hkDataObjectImpl() throw() {}

    void operator delete(void* p, size_t nbytes)
    {
        hkDataObjectImpl* object = static_cast<hkDataObjectImpl*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags == 0xFFFF ? (int)nbytes : object->m_memSizeAndFlags);
    }

    void* hkDataObjectImpl_scalar_deleting_dtor(uint32_t flags);
};

void* hkDataObjectImpl::hkDataObjectImpl_scalar_deleting_dtor(uint32_t flags)
{
    this->hkDataObjectImpl::~hkDataObjectImpl();
    if (flags & 1)
        operator delete(this, sizeof(*this));
    return this;
}
}   // namespace ns_hkDataObjectImpl_scalar_deleting_dtor

// @f4 0x1417cff00
namespace ns_hkDataRefCounted_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;     // hkMemoryRouter::s_memoryRouter (TLS index)



// src: RTTI
class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted() throw() {}

    // HK_DECLARE_CLASS_ALLOCATOR: frees through the thread's Havok heap.
    void operator delete(void* p, size_t nbytes)
    {
        hkDataRefCounted* object = static_cast<hkDataRefCounted*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_count == 0xFFFF ? (int)nbytes : object->m_count);
    }

    void* hkDataRefCounted_scalar_deleting_dtor(uint32_t flags);

    uint16_t m_memSize;     // 0x08
    uint16_t m_count;       // 0x0a
    uint32_t pad0c;
};

void* hkDataRefCounted::hkDataRefCounted_scalar_deleting_dtor(uint32_t flags)
{
    this->hkDataRefCounted::~hkDataRefCounted();
    if (flags & 1)
        operator delete(this, sizeof(*this));
    return this;
}
}   // namespace ns_hkDataRefCounted_scalar_deleting_dtor

// @f4 0x1417cff60
namespace ns_hkDataWorld_scalar_deleting_dtor {
// src: PC_PDB_2019 0x1417cff60
// hkbLayerGeneratorInternalState's scalar deleting destructor: frees the layer state array, then (when asked)
// returns the object to the thread's Havok heap using its recorded allocation size.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

struct hkContainerHeapAllocator
{
    class Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get();
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance();
    hkMemoryAllocator& heap() { return *m_heap; }

    uint8_t unk00[0x58];
    hkMemoryAllocator* m_heap;
};

extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
extern unsigned long hkMemoryRouter_s_memoryRouter;                         // hkMemoryRouter::s_memoryRouter (TLS index)

inline hkMemoryAllocator& hkContainerHeapAllocator::get()
{
    return hkContainerHeapAllocator_s_alloc;
}

inline hkMemoryRouter& hkMemoryRouter::getInstance()
{
    return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
}



class hkReferencedObject : public hkBaseObject
{
public:
    uint16_t m_referenceCount;
    uint16_t m_memSizeAndFlags;
};

class __declspec(novtable) hkDataWorld : public hkReferencedObject
{
public:
    virtual ~hkDataWorld() {}

    void operator delete(void* p)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        int size = (b->m_memSizeAndFlags == 0xffff) ? (int)sizeof(hkDataWorld) : b->m_memSizeAndFlags;
        hkMemoryRouter::getInstance().heap().blockFree(p, size);
    }

    void* hkDataWorld_scalar_deleting_dtor(unsigned int auiFlags);
};

// The compiler-generated deleting destructor, written out under the placeholder name.
void* hkDataWorld::hkDataWorld_scalar_deleting_dtor(unsigned int auiFlags)
{
    this->hkDataWorld::~hkDataWorld();
    if (auiFlags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_hkDataWorld_scalar_deleting_dtor

// @f4 0x1417cffc0
namespace ns_hkDataWorldDict_scalar_deleting_dtor {
// src: PC_PDB_2019 0x1417cffc0
// hkDataWorldDict's vector deleting destructor: runs the destructor, then (when asked) returns the object to the thread's
// Havok heap using its recorded allocation size (or the class size when none was recorded).

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);


class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance();
    hkMemoryAllocator& heap() { return *m_heap; }

    uint8_t unk00[0x58];
    hkMemoryAllocator* m_heap;
};

extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS index)

inline hkMemoryRouter& hkMemoryRouter::getInstance()
{
    return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
}


class hkReferencedObject : public hkBaseObject
{
public:
    uint16_t m_referenceCount;
    uint16_t m_memSizeAndFlags;
};

class __declspec(novtable) hkDataWorldDict : public hkReferencedObject
{
public:
    virtual ~hkDataWorldDict();

    void operator delete(void* p)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        int size = (b->m_memSizeAndFlags == 0xffff) ? (int)sizeof(hkDataWorldDict) : b->m_memSizeAndFlags;
        hkMemoryRouter::getInstance().heap().blockFree(p, size);
    }

    void* hkDataWorldDict_scalar_deleting_dtor(unsigned int auiFlags);

    uint8_t unk10[0x120 - 0x10];
};

// The compiler-generated vector deleting destructor, written out under the placeholder name.
void* hkDataWorldDict::hkDataWorldDict_scalar_deleting_dtor(unsigned int auiFlags)
{
    this->hkDataWorldDict::~hkDataWorldDict();
    if (auiFlags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_hkDataWorldDict_scalar_deleting_dtor

// @f4 0x1417d02c0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkDataClassDict_Enum_clearAndDeallocate {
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
    void hkArrayBase_hkDataClassDict_Enum_clearAndDeallocate(hkMemoryAllocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_hkDataClassDict_Enum_clearAndDeallocate(hkMemoryAllocator& alloc) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        alloc.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_hkDataClassDict_Enum_clearAndDeallocate

// @f4 0x1417d0320  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkDataArrayImpl_clearAndDeallocate {

// A Havok array of pointer-sized elements.
struct hkPointerArray {
    enum {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = (int)0x80000000
    };

    void* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate(hkMemoryAllocator& alloc);
};

// src: reasoned name (Havok hkArrayBase::_clearAndDeallocate)
void hkPointerArray::clearAndDeallocate(hkMemoryAllocator& alloc)
{
    m_size = 0;
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * (int)sizeof(void*));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArrayBase_hkDataArrayImpl_clearAndDeallocate

// @f4 0x1417d0380  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkDataClassDict_clearAndDeallocate {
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
    void hkArrayBase_hkDataClassDict_clearAndDeallocate(hkMemoryAllocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_hkDataClassDict_clearAndDeallocate(hkMemoryAllocator& alloc) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        alloc.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_hkDataClassDict_clearAndDeallocate

// @f4 0x1417d03e0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkDataObjectDict_clearAndDeallocate {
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
    void hkArrayBase_hkDataObjectDict_clearAndDeallocate(hkMemoryAllocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_hkDataObjectDict_clearAndDeallocate(hkMemoryAllocator& alloc) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        alloc.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_hkDataObjectDict_clearAndDeallocate

// @f4 0x1417d0440  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkDataObjectImpl_clearAndDeallocate {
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
    void hkArrayBase_hkDataObjectImpl_clearAndDeallocate(hkMemoryAllocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_hkDataObjectImpl_clearAndDeallocate(hkMemoryAllocator& alloc) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        alloc.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_hkDataObjectImpl_clearAndDeallocate

// @f4 0x1417d04a0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkDataClassDict_Enum_Item_clearAndDeallocate {
struct Item { void* agent; void* collidable; };
struct hkMemoryAllocator {
    virtual void slot0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Item* data;
    int count;
    int capacity;
    void hkArrayBase_hkDataClassDict_Enum_Item_clearAndDeallocate(hkMemoryAllocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_hkDataClassDict_Enum_Item_clearAndDeallocate(hkMemoryAllocator& alloc) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        alloc.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Item));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_hkDataClassDict_Enum_Item_clearAndDeallocate

// @f4 0x1417d0500  Havok/common/base/container/array/hkarray.inl:169

// A 24-byte array element; its fields are not used here.
struct hkArrayElement {
    void* first;
    void* second;
    void* third;
};


// src: reasoned name (hkArray::_clearAndDeallocate for a 24-byte element)
void hkArray_ClearAndDeallocate(hkArray<hkArrayElement>* array, hkMemoryAllocator& alloc)
{
    array->_clearAndDeallocate(alloc);
}

// @f4 0x1417d0550  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_StructArrayImplementation_MemberData_clearAndDeallocate {
struct MemberData { void* agent; void* collidable; };
struct hkMemoryAllocator {
    virtual void slot0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    MemberData* data;
    int count;
    int capacity;
    void hkArrayBase_StructArrayImplementation_MemberData_clearAndDeallocate(hkMemoryAllocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_StructArrayImplementation_MemberData_clearAndDeallocate(hkMemoryAllocator& alloc) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        alloc.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(MemberData));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_StructArrayImplementation_MemberData_clearAndDeallocate

// @f4 0x1417d05b0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkDataObjectDict_MemberData_clearAndDeallocate {
struct MemberData { void* agent; void* collidable; };
struct hkMemoryAllocator {
    virtual void slot0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    MemberData* data;
    int count;
    int capacity;
    void hkArrayBase_hkDataObjectDict_MemberData_clearAndDeallocate(hkMemoryAllocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_hkDataObjectDict_MemberData_clearAndDeallocate(hkMemoryAllocator& alloc) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        alloc.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(MemberData));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_hkDataObjectDict_MemberData_clearAndDeallocate

// @f4 0x1417d0610  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkDataClassDict_MemberInfo_clearAndDeallocate {
struct MemberInfo { const char* name; int type; const char* valueClass; int flags; };
struct hkMemoryAllocator {
    virtual void slot0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    MemberInfo* data;
    int count;
    int capacity;
    void hkArrayBase_hkDataClassDict_MemberInfo_clearAndDeallocate(hkMemoryAllocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_hkDataClassDict_MemberInfo_clearAndDeallocate(hkMemoryAllocator& alloc) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        alloc.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(MemberInfo));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_hkDataClassDict_MemberInfo_clearAndDeallocate

// @f4 0x1417d0670  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_clearAndDeallocate_hkSerializeMultiMap_hkDataClassDict {
struct Element { void* agent; void* collidable; };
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
    void hkArrayBase_clearAndDeallocate_hkSerializeMultiMap_hkDataClassDict(hkMemoryAllocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_clearAndDeallocate_hkSerializeMultiMap_hkDataClassDict(hkMemoryAllocator& alloc) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        alloc.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_clearAndDeallocate_hkSerializeMultiMap_hkDataClassDict

// @f4 0x1417d06d0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_clearAndDeallocate_hkDataObjectDict {
struct Element { void* agent; void* collidable; };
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
    void hkArrayBase_clearAndDeallocate_hkDataObjectDict(hkMemoryAllocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_clearAndDeallocate_hkDataObjectDict(hkMemoryAllocator& alloc) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        alloc.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_clearAndDeallocate_hkDataObjectDict

// @f4 0x1417d0730  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkDataClass_MemberInfo_clearAndDeallocate {
struct hkMemoryAllocator {
    virtual void slot0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    hkDataClass_MemberInfo* data;
    int count;
    int capacity;
    void hkArrayBase_hkDataClass_MemberInfo_clearAndDeallocate(hkMemoryAllocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_hkDataClass_MemberInfo_clearAndDeallocate(hkMemoryAllocator& alloc) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        alloc.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(hkDataClass_MemberInfo));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_hkDataClass_MemberInfo_clearAndDeallocate

// @f4 0x1417d0790  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_int64_clearAndDeallocate {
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
    void hkArrayBase_int64_clearAndDeallocate(hkMemoryAllocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_int64_clearAndDeallocate(hkMemoryAllocator& alloc) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        alloc.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_int64_clearAndDeallocate

// @f4 0x1417d07f0  Havok/common/base/container/array/hkarray.inl:351
namespace ns_hkArrayBase_hkDataArrayImpl_expandBy {
struct PodArray;

// The stateless allocator of a POD array.
struct ArrayAllocator {
    void hkArrayUtil_reserve(void* heap, PodArray* array, int32_t capacity, int32_t elementSize);
};

struct PodArray {
    void** hkArrayBase_hkDataArrayImpl_expandBy(void* heap, int32_t count);

    void** data;
    int32_t size;
    uint32_t capacityAndFlags;
};

// Makes room for count more elements (at least doubling) and returns the first new one.
void** PodArray::hkArrayBase_hkDataArrayImpl_expandBy(void* alloc, int32_t count) {
    int32_t oldSize = size;
    int32_t capacity = capacityAndFlags & 0x3FFFFFFF;
    int32_t needed = oldSize + count;
    if (capacity < needed) {
        int32_t doubled = capacity * 2;
        ArrayAllocator allocator;
        allocator.hkArrayUtil_reserve(alloc, this, needed < doubled ? doubled : needed, 8);
    }
    size += count;
    return data + oldSize;
}
}   // namespace ns_hkArrayBase_hkDataArrayImpl_expandBy

// @f4 0x1417d0860  Havok/common/base/container/array/hkarray.inl:361
namespace ns_hkArrayBase_StructArrayImplementation_MemberData_expandOne {
struct MemberData
{
    uint64_t unknown000;
    uint8_t unknown008[8];
};

struct Array
{
    MemberData* entries;
    int32_t count;
    int32_t capacity;
};

void hkArrayUtil_reserveMore(void* source, Array* array, int entrySize);

MemberData* hkArrayBase_StructArrayImplementation_MemberData_expandOne(Array* array, void* alloc)
{
    if (array->count == (array->capacity & 0x3fffffff))
        hkArrayUtil_reserveMore(alloc, array, sizeof(MemberData));
    MemberData* entry = array->entries + array->count;
    if (entry != nullptr)
        entry->unknown000 = 0;
    return array->entries + array->count++;
}
}   // namespace ns_hkArrayBase_StructArrayImplementation_MemberData_expandOne

// @f4 0x1417d08c0  Havok/common/base/container/array/hkarray.inl:361
namespace ns_hkArrayBase_hkDataObjectDict_MemberData_expandOne {
struct ArrayAllocator;
struct MemberData
{
    void* object;
    uint64_t metadata;

    MemberData() : object(0) {}
};

struct EntryArray
{
    MemberData* entries;
    int32_t count;
    int32_t capacityAndFlags;

    MemberData* hkArrayBase_hkDataObjectDict_MemberData_expandOne(ArrayAllocator* allocator);
};

void hkArrayUtil_reserveMore(ArrayAllocator* allocator, EntryArray* array, int32_t entrySize);

MemberData* EntryArray::hkArrayBase_hkDataObjectDict_MemberData_expandOne(ArrayAllocator* alloc)
{
    if (count == (capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(alloc, this, sizeof(MemberData));

    new (&entries[count]) MemberData;
    return &entries[count++];
}
}   // namespace ns_hkArrayBase_hkDataObjectDict_MemberData_expandOne

// @f4 0x1417d0920  Havok/common/base/container/array/hkarray.inl:361
namespace ns_hkArrayBase_expandOne_hkDataClassDict_hkPointerMap {
struct Entry
{
    uint8_t data[0x10];
};

struct Array
{
    Entry* entries;
    int32_t count;
    int32_t capacity;
};

void hkArrayUtil_reserveMore(void* source, Array* array, int entrySize);

Entry* hkArrayBase_expandOne_hkDataClassDict_hkPointerMap(Array* array, void* alloc)
{
    if (array->count == (array->capacity & 0x3fffffff))
        hkArrayUtil_reserveMore(alloc, array, sizeof(Entry));
    return array->entries + array->count++;
}
}   // namespace ns_hkArrayBase_expandOne_hkDataClassDict_hkPointerMap

// @f4 0x1417d0970  Havok/common/base/container/array/hkarray.inl:361
namespace ns_hkArrayBase_expandOne_hkDataObjectDict {
struct Element { void* object; void* context; };
struct Allocator;
struct Array;
void hkArrayUtil_reserveMore(Allocator& allocator, Array* array, int elementSize);
struct Array
{
    Element* data;
    int count;
    int capacity;
    Element& hkArrayBase_expandOne_hkDataObjectDict(Allocator& allocator);
};

// src: New Vegas Havok array expansion reference.
Element& Array::hkArrayBase_expandOne_hkDataObjectDict(Allocator& alloc)
{
    if (count == (capacity & 0x3fffffff))
        hkArrayUtil_reserveMore(alloc, this, sizeof(Element));
    return data[count++];
}
}   // namespace ns_hkArrayBase_expandOne_hkDataObjectDict

// @f4 0x1417d0b20  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:2350
namespace ns_StructArrayImplementation_findOrAdd {
struct MemberData
{
    void* key;
    void* value;
};

class StructArrayImplementation
{
public:
    virtual void d0();
    virtual void d1();
    virtual void d2();
    virtual void d3();
    virtual void d4();
    virtual int GetNext();          // 0x28

    int Find(void* const* item) const
    {
        for (int i = 0; i < count; ++i)
        {
            if (entries[i].key == *item)
                return i;
        }
        return -1;
    }

    int StructArrayImplementation_addMember_hkDataClassDict(void* const* item, int index) throw();
    int StructArrayImplementation_findOrAdd(void* const* item);

    char pad08[8];
    MemberData* entries;        // 0x10
    int count;                      // 0x18
};

int StructArrayImplementation::StructArrayImplementation_findOrAdd(void* const* handle)
{
    int index = Find(handle);
    if (index != -1)
        return index;
    return StructArrayImplementation_addMember_hkDataClassDict(handle, GetNext());
}
}   // namespace ns_StructArrayImplementation_findOrAdd

// @f4 0x1417d0c10  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:998
namespace ns_hkDataObjectDict_hasMember_InternedString {
namespace
{
struct InternedString
{
    const char* m_str;
};
}


class hkDataClassDict
{
public:
    struct Member
    {
        InternedString m_name;
        uint64_t m_unk08;
        uint64_t m_unk10;
        const void* m_defaultValue;
    };

    const Member* findMember(InternedString name) const
    {
        for (const hkDataClassDict* cls = this; cls; cls = cls->m_parent)
        {
            for (int i = 0; i < cls->m_membersCount; ++i)
            {
                if (cls->m_members[i].m_name.m_str == name.m_str)
                {
                    return &cls->m_members[i];
                }
            }
        }
        return 0;
    }

    uint64_t m_unk00;
    uint64_t m_unk08;
    uint64_t m_unk10;
    uint64_t m_unk18;
    uint64_t m_unk20;
    const hkDataClassDict* m_parent;
    uint64_t m_unk30;
    uint64_t m_unk38;
    const Member* m_members;
    int32_t m_membersCount;
};

// src: PC_PDB_2019 0x1417d0c10
class hkDataObjectDict : public hkDataObjectImpl
{
public:
    struct MemberData
    {
        InternedString m_name;
        uint64_t m_unk08;
    };

    unsigned int _hasMember(InternedString name) const;

    const hkDataClassDict* m_class;
    const MemberData* m_memberData;
    int32_t m_memberDataCount;
    int32_t m_memberDataCapacity;
    uint32_t m_createdDuringPatching;
};

unsigned int hkDataObjectDict::_hasMember(InternedString name) const
{
    for (int i = 0; i < m_memberDataCount; ++i)
    {
        if (m_memberData[i].m_name.m_str == name.m_str)
        {
            return 1;
        }
    }
    if (m_class)
    {
        const hkDataClassDict::Member* m = m_class->findMember(name);
        if (m)
        {
            return m->m_defaultValue != 0;
        }
    }
    return 0;
}
}   // namespace ns_hkDataObjectDict_hasMember_InternedString

// @f4 0x1417d0c90  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkDataClassDict_pushBack {
// src: New Vegas reference; FO4 target uses its address-specific name.
typedef void* Element;
template<class T> inline void ConstructWithCopy(T* destination, int count, const T& value) {
 for(int i=0; i<count; ++i) destination[i]=value;
}
struct Allocator;
extern void hkArrayUtil_reserveMore(Allocator&, void*, int);
struct Array {
 Element* data; int count; int capacity;
 void hkArrayBase_hkDataClassDict_pushBack(Allocator& allocator, const Element& value);
};
void Array::hkArrayBase_hkDataClassDict_pushBack(Allocator& alloc, const Element& t) {
 if(count==(capacity&0x3fffffff)) hkArrayUtil_reserveMore(alloc,this,sizeof(Element));
 ConstructWithCopy(data+count,1,t);
 ++count;
}
}   // namespace ns_hkArrayBase_hkDataClassDict_pushBack

// @f4 0x1417d0ce0  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkDataObjectDict_pushBack {
// src: New Vegas reference; FO4 target uses its address-specific name.
typedef void* Element;
template<class T> inline void ConstructWithCopy(T* destination, int count, const T& value) {
 for(int i=0; i<count; ++i) destination[i]=value;
}
struct Allocator;
extern void hkArrayUtil_reserveMore(Allocator&, void*, int);
struct Array {
 Element* data; int count; int capacity;
 void hkArrayBase_hkDataObjectDict_pushBack(Allocator& allocator, const Element& value);
};
void Array::hkArrayBase_hkDataObjectDict_pushBack(Allocator& alloc, const Element& t) {
 if(count==(capacity&0x3fffffff)) hkArrayUtil_reserveMore(alloc,this,sizeof(Element));
 ConstructWithCopy(data+count,1,t);
 ++count;
}
}   // namespace ns_hkArrayBase_hkDataObjectDict_pushBack

// @f4 0x1417d0d30  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkDataObjectImpl_pushBack {
// src: New Vegas reference; FO4 target uses its address-specific name.
typedef void* Element;
template<class T> inline void ConstructWithCopy(T* destination, int count, const T& value) {
 for(int i=0; i<count; ++i) destination[i]=value;
}
struct Allocator;
extern void hkArrayUtil_reserveMore(Allocator&, void*, int);
struct Array {
 Element* data; int count; int capacity;
 void hkArrayBase_hkDataObjectImpl_pushBack(Allocator& allocator, const Element& value);
};
void Array::hkArrayBase_hkDataObjectImpl_pushBack(Allocator& alloc, const Element& t) {
 if(count==(capacity&0x3fffffff)) hkArrayUtil_reserveMore(alloc,this,sizeof(Element));
 ConstructWithCopy(data+count,1,t);
 ++count;
}
}   // namespace ns_hkArrayBase_hkDataObjectImpl_pushBack

// @f4 0x1417d0d80  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkDataClassDict_MemberInfo_pushBack {
struct MemberInfo {
    uint64_t a;
    uint64_t b;
    uint64_t c;
    uint64_t d;
};

struct ItemArray {
    MemberInfo* data;
    int32_t size;
    uint32_t capacityAndFlags;

    void hkArrayBase_hkDataClassDict_MemberInfo_pushBack(void* context, const MemberInfo* item);
};

void hkArrayUtil_reserveMore(void* context, ItemArray* array, uint32_t elementSize);

void ItemArray::hkArrayBase_hkDataClassDict_MemberInfo_pushBack(void* alloc, const MemberInfo* t)
{
    if (size == (int32_t)(capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(alloc, this, 0x20);
    MemberInfo* slot = data + size;
    if (slot) {
        slot->a = t->a;
        slot->b = t->b;
        slot->c = t->c;
        slot->d = t->d;
    }
    ++size;
}
}   // namespace ns_hkArrayBase_hkDataClassDict_MemberInfo_pushBack

// @f4 0x1417d0df0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:881
namespace ns_hkDataObjectDict_readAccess {
class hkTypeManager {
public:
  enum SubType {
    TYPE_BYTE = 2,
    TYPE_REAL = 3,
    TYPE_INT = 4,
    TYPE_CSTRING = 5,
    TYPE_CLASS = 6,
    TYPE_POINTER = 7,
    TYPE_ARRAY = 8,
    TYPE_TUPLE = 9
  };
  struct Type {
    SubType m_subType;
    const Type *m_parent;
  };
};
struct _hkDataObject_MemberHandle {
  const char *name;
  void *owner;
  const hkTypeManager::Type *type;
  const void *defaultValue;
};
class hkDataRefCounted {
public:
  virtual ~hkDataRefCounted();
  unsigned short m_externalCount, m_memSize;
  int m_count;
};
class hkDataObject {
public:
  hkDataRefCounted *m_impl;
  hkDataObject(hkDataRefCounted *impl) : m_impl(impl) {
    if (m_impl) {
      ++m_impl->m_externalCount;
      ++m_impl->m_count;
    }
  }
  ~hkDataObject() {
    if (m_impl) {
      --m_impl->m_externalCount;
      if (!--m_impl->m_count)
        delete m_impl;
    }
  }
};
class hkDataWorld;
class hkDataClass {
public:
  struct Cinfo;
  hkDataClassImpl *m_impl;
};
class hkDataArrayImpl : public hkDataRefCounted {
public:
  virtual hkTypeManager::Type *getType() const = 0;
  virtual void clear() = 0;
  virtual void reserve(int) = 0;
  virtual void setSize(int) = 0;
  virtual int getSize() const = 0;
  virtual hkDataClassImpl *getClass() const = 0;
  virtual hkDataWorld *getWorld() const = 0;
  virtual hkResult asStridedBasicArray(hkStridedBasicArray &) = 0;
  virtual int getUnderlyingIntegerSize() const;
  virtual hkDataArrayImpl *swizzleObjectMember(const char *) const;
  virtual const float *asVec(int) const;
  virtual void setVec(int, const float *);
  virtual const char *asString(int) const;
  virtual void setString(int, const char *);
  virtual float asReal(int) const;
  virtual void setReal(int, float);
};
class hkDataWorld : public hkReferencedObject {
public:
  enum DataWorldType { WORLD_DICT };
  virtual hkDataClassImpl *newClass(const hkDataClass::Cinfo &) = 0;
  virtual hkDataRefCounted *newObject(const hkDataClass &, bool) const = 0;
  virtual hkDataArrayImpl *newArray(hkDataObject &,
                                    const _hkDataObject_MemberHandle *,
                                    const hkDataClass_MemberInfo &) const = 0;
  virtual hkEnum<DataWorldType, int> getType() const = 0;
  virtual hkDataObject getContents() const = 0;
  virtual void findAllClasses(
      hkArray<hkDataClassImpl *, hkContainerTempAllocator> &) const = 0;
  virtual hkDataClassImpl *findClass(const char *) const = 0;
};
class hkDataWorldDict : public hkDataWorld {
public:
  void *m_tracker;
  hkMemoryAllocator *m_allocator;
};
class hkDataClassDict {
public:
  hkDataRefCounted m_base;
  hkDataWorldDict *m_world;
  hkDataWorldDict *getWorld() const { return m_world; }
};
extern hkDataArrayImpl *hkDataArrayDict_create(hkDataWorldDict *,
                                      const hkTypeManager::Type *, int);
extern int hkTypeManager_Type_getTupleSize(const hkTypeManager::Type *);
extern const char *hkTypeManager_Type_getTypeName(const hkTypeManager::Type *);
extern char *hkString_strDup(const char *);

class hkDataObjectDict {
public:
  struct MemberData {
    const char *m_name;
    union {
      hkDataArrayImpl *array;
      hkDataRefCounted *object;
      hkInt64 integer;
      float real;
      char *string;
    } m_value;
    MemberData() : m_name(0) {}
  };
  struct MemberAccess {
    const _hkDataObject_MemberHandle *handle;
    int index;
  };
  hkDataRefCounted m_base;
  hkDataClassDict *m_class;
  hkArrayBase<MemberData> m_memberData;
  unsigned m_createdDuringPatching;
  MemberAccess _readAccess(const _hkDataObject_MemberHandle *,
                           hkTypeManager::SubType);
};
// src: PC_PDB_2019 0x1417d0df0
hkDataObjectDict::MemberAccess
hkDataObjectDict::_readAccess(const _hkDataObject_MemberHandle *handle,
                              hkTypeManager::SubType subType) {
  int index = -1;
  for (int i = 0; i < m_memberData.getSize(); ++i)
    if (m_memberData[i].m_name == handle->name)
      index = i;
  if (index == -1) {
    index = m_memberData.getSize();
    MemberData &member =
        m_memberData._expandOne(*m_class->getWorld()->m_allocator);
    member.m_name = handle->name;
    const hkTypeManager::Type *type = handle->type;
    if (type->m_subType == hkTypeManager::TYPE_ARRAY) {
      member.m_value.array =
          hkDataArrayDict_create(m_class->getWorld(), type->m_parent, 0u);
      ++member.m_value.array->m_count;
    } else if (type->m_subType == hkTypeManager::TYPE_TUPLE) {
      const hkTypeManager::Type *element = type->m_parent;
      member.m_value.array = hkDataArrayDict_create(m_class->getWorld(), element, 0);
      member.m_value.array->setSize(hkTypeManager_Type_getTupleSize(type));
      ++member.m_value.array->m_count;
      if (handle->defaultValue &&
          element->m_subType == hkTypeManager::TYPE_REAL) {
        int size = hkTypeManager_Type_getTupleSize(type);
        const float *values = static_cast<const float *>(handle->defaultValue);
        for (int i = 0; i < size; ++i)
          member.m_value.array->setReal(i, values[i]);
      }
    } else if (type->m_subType == hkTypeManager::TYPE_POINTER)
      member.m_value.object = 0;
    else if (type->m_subType == hkTypeManager::TYPE_CLASS) {
      hkDataClass dataClass = {
          m_class->getWorld()->findClass(hkTypeManager_Type_getTypeName(type))};
      hkDataObject object(m_class->getWorld()->newObject(dataClass, true));
      member.m_value.object = object.m_impl;
      ++member.m_value.object->m_count;
    } else if (handle->defaultValue) {
      if (type->m_subType == hkTypeManager::TYPE_BYTE ||
          type->m_subType == hkTypeManager::TYPE_INT)
        member.m_value.integer =
            *static_cast<const hkInt64 *>(handle->defaultValue);
      else if (type->m_subType == hkTypeManager::TYPE_REAL)
        member.m_value.real = *static_cast<const float *>(handle->defaultValue);
      else if (type->m_subType == hkTypeManager::TYPE_CSTRING)
        member.m_value.string =
            hkString_strDup(static_cast<const char *>(handle->defaultValue));
    } else
      member.m_value.object = 0;
  }
  MemberAccess result = {handle, index};
  return result;
}
}   // namespace ns_hkDataObjectDict_readAccess

// @f4 0x1417d11a0  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_float_reserve_hkDataObjectDict {
// Havok's heap allocator interface.  src: modding community (Buffout 4 PDB)



// Havok's untyped array growth.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    // hkArrayUtil::_reserve  // src: modding community (Buffout 4 PDB)
    static hkResult hkArrayUtil_reserve(hkMemoryAllocator& allocator, void* array, int requestedCapacity, int elementSize);
    // hkArrayUtil::_reserveMore  // src: modding community (Buffout 4 PDB)
    static void hkArrayUtil_reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    hkResult _reserve(hkMemoryAllocator& allocator, int n);
    T& _expandOne(hkMemoryAllocator& allocator);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Grows the block to room for at least n items (doubling).  src: modding community (Buffout 4 PDB)
template <>
hkResult hkArrayBase<float>::_reserve(hkMemoryAllocator& alloc, int n)
{
    int capacity = getCapacity();
    if (capacity < n) {
        int doubled = capacity * 2;
        int newCapacity = n < doubled ? doubled : n;
        return hkArrayUtil::hkArrayUtil_reserve(alloc, this, newCapacity, sizeof(float));
    }
    return HK_SUCCESS;
}
}   // namespace ns_hkArrayBase_float_reserve_hkDataObjectDict

// @f4 0x1417d11f0  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_char_reserve_hkDataObjectDict {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* hkArrayBase_char_reserve_hkDataObjectDict(hkArray16* self, int32_t* res, void* alloc, int n) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, alloc, self, (n < cap2) ? cap2 : n, 8);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace ns_hkArrayBase_char_reserve_hkDataObjectDict

// @f4 0x1417d1240  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hkDataArrayImpl_reserve {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* hkArrayBase_hkDataArrayImpl_reserve(hkArray16* self, int32_t* res, void* alloc, int n) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, alloc, self, (n < cap2) ? cap2 : n, 8);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace ns_hkArrayBase_hkDataArrayImpl_reserve

// @f4 0x1417d1290  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hkDataClassImpl_reserve {
struct ArrayAllocator;

struct ArrayResult
{
    enum Status { Success, Failure };
    Status status;
};

struct PointerArray
{
    void** entries;
    int32_t size;
    int32_t capacityAndFlags;

    ArrayResult* hkArrayBase_hkDataClassImpl_reserve(ArrayResult* result, ArrayAllocator* allocator, int32_t requestedCapacity);
};

void hkArrayUtil_reserve(ArrayResult* result, ArrayAllocator* allocator, PointerArray* array,
                   int32_t capacity, int32_t elementSize);

ArrayResult* PointerArray::hkArrayBase_hkDataClassImpl_reserve(ArrayResult* result, ArrayAllocator* alloc, int32_t n)
{
    const int32_t capacity = capacityAndFlags & 0x3fffffff;
    if (capacity < n)
    {
        const int32_t doubledCapacity = capacity * 2;
        hkArrayUtil_reserve(result, alloc, this,
            n < doubledCapacity ? doubledCapacity : n, sizeof(void*));
    }
    else
    {
        result->status = ArrayResult::Success;
    }
    return result;
}
}   // namespace ns_hkArrayBase_hkDataClassImpl_reserve

// @f4 0x1417d12e0  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hkDataObjectImpl_reserve {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* hkArrayBase_hkDataObjectImpl_reserve(hkArray16* self, int32_t* res, void* alloc, int n) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, alloc, self, (n < cap2) ? cap2 : n, 8);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace ns_hkArrayBase_hkDataObjectImpl_reserve

// @f4 0x1417d1330  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hkDataClass_Cinfo_Member_reserve {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* hkArrayBase_hkDataClass_Cinfo_Member_reserve(hkArray16* self, int32_t* res, void* alloc, int n) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, alloc, self, (n < cap2) ? cap2 : n, 0x18);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace ns_hkArrayBase_hkDataClass_Cinfo_Member_reserve

// @f4 0x1417d1380  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_int64_reserve {
struct MemoryAllocator;

// Success (0) or failure result of an operation.
struct OperationResult
{
    int value;

    OperationResult() {}
    explicit OperationResult(int v) : value(v) {}
};

struct DynamicArray;

OperationResult hkArrayUtil_reserve(MemoryAllocator* allocator, DynamicArray* array, int capacity, int elementSize);

// Dynamic array of 8-byte elements; the top two bits of the capacity word are flags.
struct DynamicArray
{
    void* data;
    int size;                // 0x08
    int capacityAndFlags;    // 0x0c

    OperationResult hkArrayBase_int64_reserve(MemoryAllocator* allocator, int capacity);
};

// Makes room for at least capacity elements, at least doubling when it has to grow.
OperationResult DynamicArray::hkArrayBase_int64_reserve(MemoryAllocator* alloc, int n)
{
    int current = capacityAndFlags & 0x3fffffff;
    if (current < n)
    {
        int doubled = current * 2;
        int newCapacity = n < doubled ? doubled : n;
        return hkArrayUtil_reserve(alloc, this, newCapacity, 8);
    }
    return OperationResult(0);
}
}   // namespace ns_hkArrayBase_int64_reserve

// @f4 0x1417d13e0  Havok/common/base/container/array/hkarray.inl:319
namespace ns_hkArrayBase_int_setSize_hkDataObjectDict {
// Grows an int list to the given length (reserving at least double its capacity when it must grow) and fills the
// new slots with the given value.

struct GrowResult
{
    void* data;
    uint32_t capacity;
};

struct IntList
{
    int32_t* data;                  // 0x00
    int32_t  size;                  // 0x08
    uint32_t capacityAndFlags;      // 0x0c

    void hkArrayBase_int_setSize(void* context, int32_t newSize, const int32_t* value);
};

void hkArrayUtil_reserve(uint32_t* result, void* context, IntList* list, int32_t capacity, int32_t itemSize);

void IntList::hkArrayBase_int_setSize(void* alloc, int32_t newSize, const int32_t* fill)
{
    int32_t capacity = capacityAndFlags & 0x3fffffff;
    if (capacity < newSize)
    {
        uint32_t result;
        int32_t doubled = capacity + capacity;
        hkArrayUtil_reserve(&result, alloc, this, newSize < doubled ? doubled : newSize, 4);
    }
    int32_t count = newSize - size;
    int32_t* slot = data + size;
    for (int32_t i = 0; i < count; ++i)
        slot[i] = *fill;
    size = newSize;
}
}   // namespace ns_hkArrayBase_int_setSize_hkDataObjectDict

// @f4 0x1417d1470  Havok/common/base/container/array/hkarray.inl:310
namespace ns_hkArrayBase_float_setSize_hkDataObjectDict {
// The container the count belongs to: the count is packed with flags at +0xC,
// the live count at +0x8.  src: reasoned name
struct CountedStore {
    char pad00[8];
    uint32_t count;      // +0x08
    uint32_t packed;     // +0x0C (low 30 bits are the capacity)
};

// Reallocates the store's backing block.  src: reasoned name
extern "C" void hkArrayUtil_reserve(uint32_t* context, void* owner, CountedStore* store,
                              uint32_t capacity, uint32_t itemSize);

// Sets the store's count, growing the backing block when needed.
// src: reasoned name
void hkArrayBase_float_setSize_hkDataObjectDict(CountedStore* self, void* alloc, int count)
{
    int capacity = static_cast<int>(self->packed & 0x3FFFFFFF);
    if (capacity < count)
    {
        int doubled = capacity + capacity;
        uint32_t context;
        int target = count < doubled ? doubled : count;
        hkArrayUtil_reserve(&context, alloc, self, static_cast<uint32_t>(target), 4);
    }

    self->count = static_cast<uint32_t>(count);
}
}   // namespace ns_hkArrayBase_float_setSize_hkDataObjectDict

// @f4 0x1417d14d0  Havok/common/base/container/array/hkarray.inl:319
namespace ns_hkArrayBase_float_setSize_hkDataObjectDict_2 {


// Grows an array's storage to hold at least the given number of elements of the given size.
hkResult hkArrayUtil_reserve(hkMemoryAllocator& allocator, void* array, int numElements, int elementSize);

// Havok's array storage for float elements: the elements, their count, and the capacity with its flags.
struct hkRealArray {
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & static_cast<int>(CAPACITY_MASK); }

    void hkArrayBase_float_setSize_hkDataObjectDict_2(hkMemoryAllocator& allocator, int newSize, const float& fill);

    float* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Sets the number of elements, growing the storage when needed (to at least double the capacity) and giving every
// new element the fill value.
void hkRealArray::hkArrayBase_float_setSize_hkDataObjectDict_2(hkMemoryAllocator& alloc, int n, const float& fill)
{
    int capacity = getCapacity();
    if (capacity < n) {
        int doubled = 2 * capacity;
        int newCapacity = (n < doubled) ? doubled : n;
        hkArrayUtil_reserve(alloc, this, newCapacity, sizeof(float));
    }

    float* added = m_data + m_size;
    int count = n - m_size;
    for (int i = 0; i < count; ++i) {
        added[i] = fill;
    }
    m_size = n;
}
}   // namespace ns_hkArrayBase_float_setSize_hkDataObjectDict_2

// @f4 0x1417d15a0  Havok/common/base/container/array/hkarray.inl:319
namespace ns_hkArrayBase_char_setSize_hkDataObjectDict {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);
struct hkArray8 { uint64_t* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
void hkArrayBase_char_setSize(hkArray8* self, void* alloc, int numElem, const uint64_t& fill) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int32_t res;
        int cap2 = cap + cap;
        hkArrayUtil_reserve(&res, alloc, self, (numElem < cap2) ? cap2 : numElem, 8);
    }
    int oldSize = self->m_size;
    int count = numElem - oldSize;
    uint64_t* dst = &self->m_data[oldSize];
    for (int i = 0; i < count; ++i) {
        dst[i] = fill;
    }
    self->m_size = numElem;
}
}   // namespace ns_hkArrayBase_char_setSize_hkDataObjectDict

// @f4 0x1417d1630  Havok/common/base/container/array/hkarray.inl:319
namespace ns_hkArrayBase_hkDataArrayImpl_setSize {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);
struct hkArray8 { uint64_t* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
void hkArrayBase_hkDataArrayImpl_setSize(hkArray8* self, void* alloc, int numElem, const uint64_t& fill) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int32_t res;
        int cap2 = cap + cap;
        hkArrayUtil_reserve(&res, alloc, self, (numElem < cap2) ? cap2 : numElem, 8);
    }
    int oldSize = self->m_size;
    int count = numElem - oldSize;
    uint64_t* dst = &self->m_data[oldSize];
    for (int i = 0; i < count; ++i) {
        dst[i] = fill;
    }
    self->m_size = numElem;
}
}   // namespace ns_hkArrayBase_hkDataArrayImpl_setSize

// @f4 0x1417d16c0  Havok/common/base/container/array/hkarray.inl:319
namespace ns_hkArrayBase_hkDataObjectImpl_setSize {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);
struct hkArray8 { uint64_t* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
void hkArrayBase_hkDataObjectImpl_setSize(hkArray8* self, void* alloc, int numElem, const uint64_t& fill) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int32_t res;
        int cap2 = cap + cap;
        hkArrayUtil_reserve(&res, alloc, self, (numElem < cap2) ? cap2 : numElem, 8);
    }
    int oldSize = self->m_size;
    int count = numElem - oldSize;
    uint64_t* dst = &self->m_data[oldSize];
    for (int i = 0; i < count; ++i) {
        dst[i] = fill;
    }
    self->m_size = numElem;
}
}   // namespace ns_hkArrayBase_hkDataObjectImpl_setSize

// @f4 0x1417d1750  Havok/common/base/container/array/hkarray.inl:310
namespace ns_hkArrayBase_int64_setSize_hkDataObjectDict {


struct HavokPointerArray {
    void** data;
    int size;
    int capacityAndFlags;
};

hkResult* hkArrayUtil_reserve(hkResult* result, hkMemoryAllocator* allocator, HavokPointerArray* array,
                      int capacity, int elementSize);

// src: reasoned name from growing the Havok array and setting its logical size.
void ResizeHavokPointerArray(HavokPointerArray* array, hkMemoryAllocator* alloc, int size)
{
    const int capacityMask = 0x3fffffff;
    const int capacity = array->capacityAndFlags & capacityMask;
    if (capacity < size) {
        const int doubledCapacity = capacity * 2;
        const int newCapacity = size < doubledCapacity ? doubledCapacity : size;
        hkResult result;
        hkArrayUtil_reserve(&result, alloc, array, newCapacity, sizeof(*array->data));
    }
    array->size = size;
}
}   // namespace ns_hkArrayBase_int64_setSize_hkDataObjectDict

// @f4 0x1417d17b0  Havok/common/base/container/array/hkarray.inl:319
namespace ns_hkArrayBase_int64_setSize_hkDataObjectDict_2 {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);
struct hkArray8 { uint64_t* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
void hkArrayBase_int64_setSize(hkArray8* self, void* alloc, int numElem, const uint64_t& fill) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int32_t res;
        int cap2 = cap + cap;
        hkArrayUtil_reserve(&res, alloc, self, (numElem < cap2) ? cap2 : numElem, 8);
    }
    int oldSize = self->m_size;
    int count = numElem - oldSize;
    uint64_t* dst = &self->m_data[oldSize];
    for (int i = 0; i < count; ++i) {
        dst[i] = fill;
    }
    self->m_size = numElem;
}
}   // namespace ns_hkArrayBase_int64_setSize_hkDataObjectDict_2

// @f4 0x1417d1840  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:976
namespace ns_hkDataObjectDict_writeAccess {
namespace hkTypeManager
{
    class Type;
    enum SubType
    {
        SUB_TYPE_VOID = 0
    };
}

struct _hkDataObject_MemberHandle;

class hkDataWorldDict : public hkReferencedObject
{
public:
    void* m_tracker;
    hkMemoryAllocator* m_allocator;

    hkMemoryAllocator& getAllocator() const { return *m_allocator; }
};

class hkDataClassDict : public hkReferencedObject
{
public:
    struct MemberInfo
    {
        const char* m_name;
        const void* m_valuePtr;
        hkTypeManager::Type* m_type;
    };

    hkDataWorldDict* m_world;
};


union hkDataObjectValueUnion
{
    hkInt64 i;
    double r;
    void* p;
};

void Union_clearArray(hkTypeManager::Type* type, hkDataObjectValueUnion* value, int count, int start);

class hkDataObjectDict : public hkDataObjectImpl
{
public:
    struct MemberData
    {
        MemberData() : m_memberName(0) {}
        const char* m_memberName;
        hkDataObjectValueUnion m_value;
    };

    struct MemberAccess
    {
        const hkDataClassDict::MemberInfo* info;
        int index;
    };

    MemberAccess _writeAccess(const _hkDataObject_MemberHandle* handle, hkTypeManager::SubType subType);

    hkRefPtr<const hkDataClassDict> m_class;
    hkArrayBase<MemberData> m_memberData;
    unsigned int m_createdDuringPatching;
};

// src: PC_PDB_2019 0x1417d1840
hkDataObjectDict::MemberAccess hkDataObjectDict::_writeAccess(const _hkDataObject_MemberHandle* handle, hkTypeManager::SubType subType)
{
    const hkDataClassDict::MemberInfo* minfo = reinterpret_cast<const hkDataClassDict::MemberInfo*>(handle);
    MemberAccess access;
    for (int i = 0; i < m_memberData.getSize(); ++i)
    {
        if (m_memberData[i].m_memberName == minfo->m_name)
        {
            Union_clearArray(minfo->m_type, &m_memberData[i].m_value, 1, 0);
            access.info = minfo;
            access.index = i;
            return access;
        }
    }
    int index = m_memberData.getSize();
    MemberData& d = m_memberData._expandOne(m_class->m_world->getAllocator());
    d.m_memberName = minfo->m_name;
    d.m_value.p = 0;
    access.info = minfo;
    access.index = index;
    return access;
}
}   // namespace ns_hkDataObjectDict_writeAccess

// @f4 0x1417d1930  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:2400
namespace ns_StructArrayImplementation_Object_accessByName {
// src: PC_PDB_2019 0x1417d1930 StructArrayImplementation::Object::accessByName (layouts from disasm)
struct hkDataObject_Value { void* m_impl; void* m_handle; };
struct Member { const char* name; char pad[0x18]; };
struct ClassDecl { char pad0[0x28]; ClassDecl* next; char pad1[0x10]; Member* members; int numMembers; };
struct World { char pad[0x78]; char map[1]; };
struct L3 { char pad[0x10]; World* world; };
struct L2 { char pad[0x10]; L3* l3; };
const char* hkString_strDup(const char* s);
const char* hkCachedHashMap_getWithDefault_hkContainerHeapAllocator(void* map, const char* key, const char* def);
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert(void* map, const char* key, const char* val);
struct Obj { char pad[0x10]; struct Impl* m_impl; };
struct Impl { char pad[0x20]; ClassDecl* cls; };
struct ImplA { char pad[0x20]; struct ImplB* b; };
struct ImplB { char pad[0x10]; L3* l3; };
struct ObjA { char pad[0x10]; ImplA* m_impl; };
hkDataObject_Value* StructArrayImplementation_Object_accessByName(ObjA* self, hkDataObject_Value* ret, const char* nameIn)
{
  World* world = self->m_impl->b->l3->world;
  const char* key;
  if (nameIn) {
    key = hkCachedHashMap_getWithDefault_hkContainerHeapAllocator(&world->map, nameIn, 0);
    if (!key) {
      key = hkString_strDup(nameIn);
      hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert(&world->map, key, key);
    }
  } else {
    key = 0;
  }
  for (ClassDecl* c = (ClassDecl*)self->m_impl->b; c; c = c->next) {
    int idx = 0;
    for (int64_t i = 0; i < c->numMembers; i++) {
      if (c->members[i].name == key) {
        Member* m = (Member*)((char*)c->members + (int64_t)idx * 32);
        if (m) { ret->m_handle = m; ret->m_impl = self; return ret; }
        goto fail;
      }
      idx++;
    }
  }
fail:
  ret->m_impl = 0;
  ret->m_handle = 0;
  return ret;
}
}   // namespace ns_StructArrayImplementation_Object_accessByName

// @f4 0x1417d1a40  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1041
__int64 hkString_strDup(__int64);
__int64 hkCachedHashMap_getWithDefault_hkContainerHeapAllocator(__int64, __int64, int, __int64);
__int64 hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert(__int64, __int64, __int64);

__int64 hkDataObjectDict_accessByName(__int64 obj, __int64 obj2, __int64 value)
{
    __int64 ptr;
    __int64 ptr2;
    __int64 value2;
    __int64 value3;
    __int64 strDup;
    __int64 value5;
    __int64 value6;
    __int64 value7;
    __int64 ptr3;
    __int64 value8;
    unsigned int index;
    __int64 index2;
    __int64 cursor;
    __int64 value9;
    ptr = *(__int64*)(obj + 0x10);
    ptr2 = *(__int64*)(ptr + 0x10);
    value2 = *(__int64*)(ptr2 + 0x10);
    if (value != 0) {
        ptr = hkCachedHashMap_getWithDefault_hkContainerHeapAllocator(value2 + 120, value, 0, ptr2);
        value3 = ptr;
        if (ptr != 0) goto done;
        strDup = hkString_strDup(value);
        value5 = value2 + 120;
        value6 = strDup;
        value7 = strDup;
        value3 = strDup;
        ptr = hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert(value5, value7, value6);
        goto done;
    }
    value3 = 0;
    done:
    ptr3 = *(__int64*)(obj + 0x10);
    if (ptr3 != 0) {
        do {
            value8 = *(int*)(ptr3 + 0x48);
            index = 0;
            index2 = 0;
            if (value8 > 0) {
                cursor = *(__int64*)(ptr3 + 0x40);
                do {
                    if (*(__int64*)cursor == value3) goto done2;
                    ++index2;
                    ++index;
                    cursor += 32;
                } while (index2 < value8);
            }
            ptr3 = *(__int64*)(ptr3 + 0x28);
        } while (ptr3 != 0);
    }
    again:
    *(__int64*)obj2 = 0;
    *(__int64*)(obj2 + 8) = 0;
    return obj2;
    done2:
    value9 = ((__int64)(int)index << 5) + *(__int64*)(ptr3 + 0x40);
    if (value9 == 0) goto again;
    *(__int64*)(obj2 + 8) = value9;
    *(__int64*)obj2 = obj;
    return obj2;
}

// @f4 0x1417d1b40  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:2344
namespace ns_StructArrayImplementation_addMember_hkDataObject_MemberHandle {
class StructArrayImplementation {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t getSize() = 0;
};
uint64_t StructArrayImplementation_addMember_hkDataClassDict(uint64_t, uint64_t, uint32_t);

uint64_t StructArrayImplementation_addMember_hkDataObject_MemberHandle(uint64_t self, uint64_t handle)
{
    const uint64_t callResult1 = reinterpret_cast<StructArrayImplementation*>(self)->getSize();
    return StructArrayImplementation_addMember_hkDataClassDict(self, handle, static_cast<uint32_t>(callResult1));
}
}   // namespace ns_StructArrayImplementation_addMember_hkDataObject_MemberHandle

// @f4 0x1417d1b70  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:624
namespace ns_hkDataClassDict_addMember {
struct hkDataWorldDict;

namespace hkTypeManager
{
    struct Type;
}

namespace
{
    struct InternedString
    {
        void* m0;
    };
}

class hkDataClassDict
{
public:
    struct MemberInfo
    {
        InternedString m_name;
        void* m4;
        hkTypeManager::Type* m_type;
        const void* m_valuePtr;
    };

    void addMember(InternedString name, hkTypeManager::Type* type, const void* valuePtr);

private:
    char pad00[16];
    hkDataWorldDict* m_world;
    char pad18[40];
    struct Array
    {
        MemberInfo* m_data;
        int m_size;
        int m_capacityAndFlags;
    } m_memberInfo;
    Array m_hiddenMemberInfo;
};

extern "C" void hkArrayUtil_reserveMore(void*, void*, int);

// src: PC_PDB_2019 0x1417d1b70
void hkDataClassDict::addMember(InternedString name, hkTypeManager::Type* type, const void* valuePtr)
{
    int capacity = m_memberInfo.m_capacityAndFlags & 0x3fffffff;
    Array* members = &m_memberInfo;
    InternedString memberName = name;
    hkTypeManager::Type* memberType = type;
    const void* memberValue = valuePtr;
    if (members->m_size == capacity)
    {
        void* allocator = *(void**)((char*)m_world + 0x18);
        hkArrayUtil_reserveMore(allocator, members, 0x20);
    }
    MemberInfo* slot = &members->m_data[members->m_size];
    if (slot)
    {
        slot->m_name = memberName;
        slot->m4 = 0;
        slot->m_type = memberType;
        slot->m_valuePtr = memberValue;
    }
    ++members->m_size;
}
}   // namespace ns_hkDataClassDict_addMember

// @f4 0x1417d1bf0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:2173
namespace ns_ArrayArrayImplementation_asArray {
struct hkDataWorldImpl;
struct Type { void* pad; void* typeData; };

class hkDataArrayImpl
{
public:
    virtual ~hkDataArrayImpl();
    int pad08;
    int m_refCount;     // 0x0c (inc dword [+0xc])
};
extern "C" hkDataArrayImpl* hkDataArrayDict_create(hkDataWorldImpl* world, void* type, int a);

struct ArrayArrayImplementation
{
    virtual void v0(); virtual void getType(); virtual void clear(); virtual void reserve();
    virtual void setSize(); virtual void getSize(); virtual void getClass(); virtual void getWorld();
    virtual void asStridedBasicArray(); virtual void getUnderlyingIntegerSize(); virtual void swizzleObjectMember(); virtual void asVec();
    virtual void setVec(); virtual void asString(); virtual void setString(); virtual void asReal();
    virtual void setReal(); virtual void asInt(); virtual void setInt(); virtual void asInt64();
    virtual void setInt64(); virtual void asObject(); virtual void setObject();
    virtual hkDataArrayImpl* asArray(int i) const;
    void* pad08;
    hkDataArrayImpl** m_data_m_data;                 // 0x10
    int m_size, m_cap;
    hkDataWorldImpl* m_world;       // 0x20
    Type* m_type;         // 0x28
};

// src: PC_PDB_2019 0x1417d1bf0
hkDataArrayImpl* ArrayArrayImplementation::asArray(int i) const
{
    hkDataArrayImpl* a = m_data_m_data[i];
    if (!a)
    {
        void* t = m_type->typeData; a = hkDataArrayDict_create(m_world, t, 0);
        a->m_refCount++;
        m_data_m_data[i] = a;
    }
    return a;
}
}   // namespace ns_ArrayArrayImplementation_asArray

// @f4 0x1417d1c50  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1837
namespace ns_ArrayOfTuplesImplementation_asArray {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;     // hkMemoryRouter TLS index


class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter); }
    hkMemoryAllocator& heap() { return *m_heap; }

    char pad00[0x58];
    hkMemoryAllocator* m_heap;          // 0x58
};

class hkDataRefCounted
{
public:
    hkDataRefCounted() : m_memSizeAndRefCount(0xFFFF0000), pad0c(0) {}
    virtual ~hkDataRefCounted() throw();

    void* operator new(size_t nbytes)
    {
        return hkMemoryRouter::getInstance().heap().blockAlloc((int)nbytes);
    }

    void* operator new(size_t, void* p) { return p; }

    uint32_t m_memSizeAndRefCount;      // 0x08
    uint32_t pad0c;
};

class ArrayOfTuplesImplementation
{
public:
    class View : public hkDataRefCounted
    {
    public:
        View(ArrayOfTuplesImplementation* i, uint32_t idx) : impl(i), index(idx) {}
        virtual ~View();
        virtual void Dummy10();
        virtual void Dummy18();
        virtual void Dummy20();
        virtual void Dummy28();
        virtual void Dummy30();
        virtual void Dummy38();
        virtual void Dummy40();
        virtual void Dummy48();
        virtual void Dummy50();
        virtual void Dummy58();

        ArrayOfTuplesImplementation* impl;  // 0x10
        uint32_t index;                     // 0x18
    };

    virtual void Slot00();
    virtual void getType();
    virtual void clear();
    virtual void reserve();
    virtual void setSize();
    virtual void getSize();
    virtual void getClass();
    virtual void getWorld();
    virtual void asStridedBasicArray();
    virtual void getUnderlyingIntegerSize();
    virtual void swizzleObjectMember();
    virtual void asVec();
    virtual void setVec();
    virtual void asString();
    virtual void setString();
    virtual void asReal();
    virtual void setReal();
    virtual void asInt();
    virtual void setInt();
    virtual void asInt64();
    virtual void setInt64();
    virtual void asObject();
    virtual void setObject();
    virtual View* asArray(int n);    // slot 23

    char pad08[0x18];
    uint32_t stride;                    // 0x20
};

ArrayOfTuplesImplementation::View* ArrayOfTuplesImplementation::asArray(int idx)
{
    void* memory = hkDataRefCounted::operator new(sizeof(View));
    if (memory)
        return new (memory) View(this, stride * idx);
    return (View*)memory;
}
}   // namespace ns_ArrayOfTuplesImplementation_asArray

// @f4 0x1417d1cc0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:2494
namespace ns_StructArrayImplementation_Object_asArray {
extern "C" int StructArrayImplementation_findOrAdd(void* self);

struct Object {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
    uint32_t unk18;
    uint32_t unk1c;
};

extern "C" void StructArrayImplementation_Object_asArray(Object* self)
{
    int index = StructArrayImplementation_findOrAdd(self->unk10);
    uint8_t* base = reinterpret_cast<uint8_t*>(self->unk10);
    uint8_t* table = *reinterpret_cast<uint8_t**>(base + 0x10);
    void* entry = *reinterpret_cast<void**>(table + (static_cast<int64_t>(index) * 2) * 8 + 8);
    uint32_t arg = self->unk18;
    void** vtable = *reinterpret_cast<void***>(entry);
    typedef void (*Func)(void*, uint32_t);
    Func func = reinterpret_cast<Func>(vtable[0x17]);
    func(entry, arg);
}
}   // namespace ns_StructArrayImplementation_Object_asArray

// @f4 0x1417d1d00  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:2018
namespace ns_VecArrayImplementation_asArray {
extern "C" int hkTypeManager_Type_getTupleSize(void* self);
extern "C" void* (__stdcall *imp_TlsGetValue)(uint32_t);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" uint8_t RealArrayView_vftable[];

struct VecArrayImplementation {
    uint8_t unk00[0x10];
    void* m_data_m_data;
    uint8_t unk18[8];
    hkDataWorldDict* m_world;
    void* m_type;
};

struct Tls {
    uint8_t unk00[0x58];
    void* unk58;
};

struct Alloc {
    void** vtbl;
    uint32_t m_size;
    uint32_t unk0c;
    void* unk10;
    void* unk18;
    uint32_t unk20;
};

extern "C" void* VecArrayImplementation_asArray(const VecArrayImplementation* self, int index)
{
    void* owner = self->m_type;
    int stride = hkTypeManager_Type_getTupleSize(owner);
    void* tls = imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Tls* t = static_cast<Tls*>(tls);
    void* obj = t->unk58;
    void** vtbl = *reinterpret_cast<void***>(obj);
    Alloc* mem = static_cast<Alloc*>(
        reinterpret_cast<hkMemoryAllocator*>(obj)->blockAlloc(0x28));
    if (mem != nullptr) {
        int total = stride * index;
        void* end = reinterpret_cast<uint8_t*>(self->m_data_m_data) + static_cast<int64_t>(total) * 4;
        void* src = self->m_world;
        mem->m_size = 0xffff0000U;
        mem->unk0c = 0;
        mem->vtbl = reinterpret_cast<void**>(RealArrayView_vftable);
        mem->unk10 = src;
        mem->unk18 = end;
        mem->unk20 = static_cast<uint32_t>(stride);
        return mem;
    }
    return nullptr;
}
}   // namespace ns_VecArrayImplementation_asArray

// @f4 0x1417d1da0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1741
namespace ns_ArrayOfTuplesImplementation_View_asArray {


struct View {
    void* unk00;            // 00
    void* unk08;            // 08
    ArrayOfTuplesImplementation* owner; // 10
    int base;               // 18
};

// src: reasoned; slot 23 of the owner's target with the index offset by this view's base. Name unknown.
void* ArrayOfTuplesImplementation_View_asArray(const View* view, int index)
{
    return view->owner->m_impl->asArray(index + view->base);
}
}   // namespace ns_ArrayOfTuplesImplementation_View_asArray

// @f4 0x1417d1dc0  Havok/common/serialize/data/hkDataObjectImpl.h:140
namespace ns_hkDataArrayImpl_asArray {
class hkDataArrayImpl
{
public:
    virtual hkDataArrayImpl* asArray(int index) const;
};

// src: PC_PDB_2019 0x1417d1dc0
hkDataArrayImpl* hkDataArrayImpl::asArray(int index) const
{
    return NULL;
}
}   // namespace ns_hkDataArrayImpl_asArray

// @f4 0x1417d1dd0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1058
namespace ns_hkDataObjectDict_asArray {
struct SearchResult {
    uint64_t unk00;
    int32_t index;
};

struct MemberData {
    uint64_t m_memberName;
    void* unk08;
};

struct hkDataObjectDict {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_class;
    MemberData* m_memberData_m_data;
};

void hkDataObjectDict_readAccess(hkDataObjectDict* self, SearchResult* result, void* arg, uint32_t count);

void* hkDataObjectDict_asArray(hkDataObjectDict* self, void* handle)
{
    SearchResult mem;
    hkDataObjectDict_readAccess(self, &mem, handle, 8);
    return self->m_memberData_m_data[mem.index].unk08;
}
}   // namespace ns_hkDataObjectDict_asArray

// @f4 0x1417d1e10  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:2497
namespace ns_StructArrayImplementation_Object_asHalf {
struct Value {
    Value(const Value& other);

    uint64_t data[2];
};

class hkDataArrayImpl {
public:
    virtual void v00();
    virtual void getType();
    virtual void clear();
    virtual void reserve();
    virtual void setSize();
    virtual void getSize();
    virtual void getClass();
    virtual void getWorld();
    virtual void asStridedBasicArray();
    virtual void getUnderlyingIntegerSize();
    virtual void swizzleObjectMember();
    virtual void asVec();
    virtual void setVec();
    virtual void asString();
    virtual void setString();
    virtual void asReal();
    virtual void setReal();
    virtual void asInt();
    virtual void setInt();
    virtual void asInt64();
    virtual void setInt64();
    virtual void asObject();
    virtual void setObject();
    virtual void asArray();
    virtual void setArray();
    virtual Value GetValue(uint32_t key);
};

struct MemberData {
    uint64_t unk00;
    hkDataArrayImpl* source;
};

struct StructArrayImplementation {
    int32_t StructArrayImplementation_findOrAdd(void* id);

    uint8_t unk00[0x10];
    MemberData* m_memberData_m_data;
};

struct Object {
    Value StructArrayImplementation_Object_asHalf(void* id);

    uint8_t unk00[0x10];
    StructArrayImplementation* list;
    uint32_t key;
};

// Reads the value from the source registered for id.
Value Object::StructArrayImplementation_Object_asHalf(void* handle) {
    int32_t index = list->StructArrayImplementation_findOrAdd(handle);
    return list->m_memberData_m_data[index].source->GetValue(key);
}
}   // namespace ns_StructArrayImplementation_Object_asHalf

// @f4 0x1417d1e60  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1484
namespace ns_VariableIntArrayImplementation_asHalf {
// src: reasoned; a 4-byte entry whose first 16 bits are returned
struct Entry {
    unsigned short id;    // 00
    unsigned short unk02; // 02
};

struct Table {
    char unk00[0x20];
    Entry* entries;  // 20
};

// src: reasoned; writes entry i's id to *result and returns result. Name unknown.
unsigned short* VariableIntArrayImplementation_asHalf(const Table* table, unsigned short* result, int index)
{
    *result = table->entries[index].id;
    return result;
}
}   // namespace ns_VariableIntArrayImplementation_asHalf

// @f4 0x1417d1e80  Havok/common/serialize/data/hkDataObjectImpl.h:142
namespace ns_hkDataArrayImpl_asHalf {
// hkDataArrayImpl::asHalf, from the PDB 1.10.155 symbol.


class hkDataArrayImpl
{
public:
    hkHalf* asHalf(hkHalf* dst);
};

hkHalf* hkDataArrayImpl::asHalf(hkHalf* dst)
{
    hkHalf value;
    *dst = value;
    return dst;
}
}   // namespace ns_hkDataArrayImpl_asHalf

// @f4 0x1417d1e90  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1623
uint32_t ByteArrayImplementation_asInt64(uint64_t self, uint64_t i)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x10);
    const uint8_t value2 = *reinterpret_cast<const uint8_t*>(value1 + static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(i)))));
    return static_cast<uint32_t>(value2);
}

// @f4 0x1417d1ed0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1739
namespace ns_ArrayOfTuplesImplementation_View_asInt64 {
// src: reasoned; the object the view forwards to
class hkDataArrayImpl {
public:
    virtual void Slot00();
    virtual void getType();
    virtual void clear();
    virtual void reserve();
    virtual void setSize();
    virtual void getSize();
    virtual void getClass();
    virtual void getWorld();
    virtual void asStridedBasicArray();
    virtual void getUnderlyingIntegerSize();
    virtual void swizzleObjectMember();
    virtual void asVec();
    virtual void setVec();
    virtual void asString();
    virtual void setString();
    virtual void asReal();
    virtual void setReal();
    virtual void asInt();
    virtual void setInt();
    virtual void* asInt64(int index);
};

struct ArrayOfTuplesImplementation {
    char unk00[0x18];
    hkDataArrayImpl* m_impl;  // 18
};

struct View {
    void* unk00;          // 00
    void* unk08;          // 08
    ArrayOfTuplesImplementation* owner;      // 10
    int base;             // 18
};

// src: reasoned; slot 19 of the owner target with the index offset by this view base. Name unknown.
void* ArrayOfTuplesImplementation_View_asInt64(const View* view, int index)
{
    return view->owner->m_impl->asInt64(index + view->base);
}
}   // namespace ns_ArrayOfTuplesImplementation_View_asInt64

// @f4 0x1417d1ef0  Havok/common/serialize/data/hkDataObjectImpl.h:138
namespace ns_hkDataArrayImpl_asInt64 {
// src: PC_PDB_2019 (hkDataArrayImpl), 16 bytes
class hkDataArrayImpl {
public:
    virtual __int64 asInt64(int index) const;
};

// The base data array holds no typed values.
// src: PC_PDB_2019 0x1417d1ef0
__int64 hkDataArrayImpl::asInt64(int index) const
{
    return 0;
}
}   // namespace ns_hkDataArrayImpl_asInt64

// @f4 0x1417d1f00  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1622
uint32_t ByteArrayImplementation_asInt(uint64_t self, uint64_t i)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x10);
    const uint8_t value2 = *reinterpret_cast<const uint8_t*>(value1 + static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(i)))));
    return static_cast<uint32_t>(value2);
}

// @f4 0x1417d1f10  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:2495
namespace ns_StructArrayImplementation_Object_asInt {
class hkDataArrayImpl {
public:
    virtual void Slot00();
    virtual void getType();
    virtual void clear();
    virtual void reserve();
    virtual void setSize();
    virtual void getSize();
    virtual void getClass();
    virtual void getWorld();
    virtual void asStridedBasicArray();
    virtual void getUnderlyingIntegerSize();
    virtual void swizzleObjectMember();
    virtual void asVec();
    virtual void setVec();
    virtual void asString();
    virtual void setString();
    virtual void asReal();
    virtual void setReal();
    virtual void asInt();
    virtual void setInt();
    virtual void* asInt64(int index);
};

struct Entry {
    void* unk00;            // 00
    hkDataArrayImpl* target;      // 08
};

struct Inner {
    void* unk00;              // 00
    void* unk08;              // 08
    Entry* entries;        // 10
};

int StructArrayImplementation_findOrAdd(void* inner);

struct Object {
    void* unk00;           // 00
    void* unk08;           // 08
    Inner* m_impl;       // 10
    int m_index;             // 18
};

// src: reasoned; slot 19 of the current entry target (StructArrayImplementation_findOrAdd picks it) with this view index. Name unknown.
void* StructArrayImplementation_Object_asInt(const Object* view)
{
    int current = StructArrayImplementation_findOrAdd(view->m_impl);
    return view->m_impl->entries[current].target->asInt64(view->m_index);
}
}   // namespace ns_StructArrayImplementation_Object_asInt

// @f4 0x1417d1f80  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1738
namespace ns_ArrayOfTuplesImplementation_View_asInt {
// src: reasoned; the object the view forwards to
class hkDataArrayImpl {
public:
    virtual void Slot00();
    virtual void getType();
    virtual void clear();
    virtual void reserve();
    virtual void setSize();
    virtual void getSize();
    virtual void getClass();
    virtual void getWorld();
    virtual void asStridedBasicArray();
    virtual void getUnderlyingIntegerSize();
    virtual void swizzleObjectMember();
    virtual void asVec();
    virtual void setVec();
    virtual void asString();
    virtual void setString();
    virtual void asReal();
    virtual void setReal();
    virtual void* asInt(int index);
};

struct ArrayOfTuplesImplementation {
    char unk00[0x18];
    hkDataArrayImpl* m_impl;  // 18
};

struct View {
    void* unk00;          // 00
    void* unk08;          // 08
    ArrayOfTuplesImplementation* owner;      // 10
    int base;             // 18
};

// src: reasoned; slot 17 of the owner target with the index offset by this view base. Name unknown.
void* ArrayOfTuplesImplementation_View_asInt(const View* view, int index)
{
    return view->owner->m_impl->asInt(index + view->base);
}
}   // namespace ns_ArrayOfTuplesImplementation_View_asInt

// @f4 0x1417d1fa0  Havok/common/serialize/data/hkDataObjectImpl.h:137
namespace ns_hkDataArrayImpl_asInt {
// src: PC_PDB_2019 (hkDataArrayImpl), 16 bytes
class hkDataArrayImpl {
public:
    virtual int asInt(int index) const;
};

// The base data array holds no typed values.
// src: PC_PDB_2019 0x1417d1fa0
int hkDataArrayImpl::asInt(int index) const
{
    return 0;
}
}   // namespace ns_hkDataArrayImpl_asInt

// @f4 0x1417d1fb0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1072
namespace ns_hkDataObjectDict_asInt {
class hkTypeManager
{
public:
    enum SubType
    {
        SUB_TYPE_VOID = 1,
        SUB_TYPE_BYTE = 2,
        SUB_TYPE_REAL = 3,
        SUB_TYPE_INT = 4
    };

    struct Type
    {
        SubType m_subType;
    };
};

struct _hkDataObject_MemberHandle
{
    const char* m_name;
    const char* m_description;
    const hkTypeManager::Type* m_type;
    const void* m_defaultValue;
};


class hkDataClassDict;

class hkDataObjectImpl : public hkDataRefCounted
{
public:
    virtual hkInt64 asInt(const _hkDataObject_MemberHandle* handle) = 0;
};

class hkDataObjectDict : public hkDataObjectImpl
{
public:
    virtual hkInt64 asInt(const _hkDataObject_MemberHandle* handle);

    struct MemberAccess
    {
        const _hkDataObject_MemberHandle* m_member;
        int m_index;
    };

    MemberAccess _readAccess(const _hkDataObject_MemberHandle* handle, hkTypeManager::SubType type);

private:
    struct MemberValue
    {
        const char* m_name;
        union
        {
            hkInt64 m_int;
            hkReal m_real;
            const void* m_ptr;
        };
    };

    hkDataClassDict* m_class;
    hkArrayBase<MemberValue> m_members;
};

// src: PC_PDB_2019 0x1417d1fb0
hkInt64 hkDataObjectDict::asInt(const _hkDataObject_MemberHandle* handle)
{
    const MemberAccess mem = _readAccess(handle, hkTypeManager::SUB_TYPE_VOID);
    const hkInt64& integer = m_members[mem.m_index].m_int;
    switch (mem.m_member->m_type->m_subType) {
    case hkTypeManager::SUB_TYPE_BYTE:
    case hkTypeManager::SUB_TYPE_INT:
        return integer;
    default:
        return 0;
    }
}
}   // namespace ns_hkDataObjectDict_asInt

// @f4 0x1417d2000  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:2501
namespace ns_StructArrayImplementation_Object_asObject {
class hkDataArrayImpl {
public:
    virtual void Slot00();
    virtual void getType();
    virtual void clear();
    virtual void reserve();
    virtual void setSize();
    virtual void getSize();
    virtual void getClass();
    virtual void getWorld();
    virtual void asStridedBasicArray();
    virtual void getUnderlyingIntegerSize();
    virtual void swizzleObjectMember();
    virtual void asVec();
    virtual void setVec();
    virtual void asString();
    virtual void setString();
    virtual void asReal();
    virtual void setReal();
    virtual void asInt();
    virtual void setInt();
    virtual void asInt64();
    virtual void setInt64();
    virtual void* asObject(int index);
};

struct Entry {
    void* unk00;            // 00
    hkDataArrayImpl* target;      // 08
};

struct Inner {
    void* unk00;              // 00
    void* unk08;              // 08
    Entry* entries;        // 10
};

int StructArrayImplementation_findOrAdd(void* inner);

struct Object {
    void* unk00;           // 00
    void* unk08;           // 08
    Inner* inner;       // 10
    int index;             // 18
};

// src: reasoned; slot 21 of the current entry target (StructArrayImplementation_findOrAdd picks it) with this view index. Name unknown.
void* StructArrayImplementation_Object_asObject(const Object* view)
{
    int current = StructArrayImplementation_findOrAdd(view->inner);
    return view->inner->entries[current].target->asObject(view->index);
}
}   // namespace ns_StructArrayImplementation_Object_asObject

// @f4 0x1417d2040  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:2089
namespace ns_PointerArrayImplementation_asObject {
class hkDataObjectImpl;
// src: reasoned layout: an element array at +0x10
struct PointerArrayImplementation {
    void* unk00;  // 00
    void* unk08;  // 08
    void** m_data_m_data;  // 10
};

// src: reasoned; pointer element i. Name unknown.
void* PointerArrayImplementation_asObject(const PointerArrayImplementation* array, int i)
{
    return array->m_data_m_data[i];
}
}   // namespace ns_PointerArrayImplementation_asObject

// @f4 0x1417d2050  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:2617
namespace ns_StructArrayImplementation_asObject {
extern "C" void* (__stdcall* imp_TlsGetValue)(unsigned long dwTlsIndex);   // TlsGetValue import
extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)
class hkReferencedObject {
public:
    hkReferencedObject() : m_memSizeAndRefCount(0xffff0000) {}
    virtual ~hkReferencedObject() {}
    uint32_t m_memSizeAndRefCount;   // 08 (low 16: reference count, high 16: memory size)
    int m_externalCount;             // 0c (hkDataObjectImpl's count, packed into the base's tail)
};
class hkDataObjectImpl : public hkReferencedObject {
public:
    hkDataObjectImpl() { m_externalCount = 0; }
    virtual ~hkDataObjectImpl() {}
};
class StructArrayImplementation {
public:
    virtual hkDataObjectImpl* asObject(int i) const;
    class Object : public hkDataObjectImpl {
    public:
        static void* operator new(size_t nbytes) { return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes)); }
        static void operator delete(void* p, size_t nbytes);
        Object(const StructArrayImplementation* impl, int index) : m_impl(impl), m_index(index) {}
        virtual ~Object();
        const StructArrayImplementation* m_impl;   // 10
        int m_index;                               // 18
    };
};

// src: PC_PDB_2019 0x1417d2050
hkDataObjectImpl* StructArrayImplementation::asObject(int i) const {
    return new Object(this, i);
}
}   // namespace ns_StructArrayImplementation_asObject

// @f4 0x1417d20c0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1740
namespace ns_ArrayOfTuplesImplementation_View_asObject {
class hkDataObjectImpl;
// src: reasoned; the object the view forwards to
class hkDataArrayImpl {
public:
    virtual void Slot00();
    virtual void getType();
    virtual void clear();
    virtual void reserve();
    virtual void setSize();
    virtual void getSize();
    virtual void getClass();
    virtual void getWorld();
    virtual void asStridedBasicArray();
    virtual void getUnderlyingIntegerSize();
    virtual void swizzleObjectMember();
    virtual void asVec();
    virtual void setVec();
    virtual void asString();
    virtual void setString();
    virtual void asReal();
    virtual void setReal();
    virtual void asInt();
    virtual void setInt();
    virtual void asInt64();
    virtual void setInt64();
    virtual void* asObject(int index);
};

struct Owner {
    char unk00[0x18];
    hkDataArrayImpl* target;  // 18
};

struct View {
    void* unk00;          // 00
    void* unk08;          // 08
    Owner* owner;      // 10
    int base;             // 18
};

// src: reasoned; slot 21 of the owner target with the index offset by this view base. Name unknown.
void* ArrayOfTuplesImplementation_View_asObject(const View* view, int index)
{
    return view->owner->target->asObject(index + view->base);
}
}   // namespace ns_ArrayOfTuplesImplementation_View_asObject

// @f4 0x1417d20e0  Havok/common/serialize/data/hkDataObjectImpl.h:139


// The base data array holds no objects.
// src: PC_PDB_2019 0x1417d20e0
hkDataObjectImpl* hkDataArrayImpl::asObject(int index) const
{
    return NULL;
}

// @f4 0x1417d20f0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1084
namespace ns_hkDataObjectDict_asObject {
struct LookupResult {
    uint64_t unk00;
    int32_t index;
};

struct hkDataObjectDict {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_class;
    void** m_memberData_m_data;
};

void hkDataObjectDict_readAccess(hkDataObjectDict* owner, LookupResult* result, void* key, int count);

void* hkDataObjectDict_asObject(hkDataObjectDict* owner, void* handle)
{
    LookupResult mem;
    hkDataObjectDict_readAccess(owner, &mem, handle, 6);
    int64_t index = mem.index;
    return owner->m_memberData_m_data[index * 2 + 1];
}
}   // namespace ns_hkDataObjectDict_asObject

// @f4 0x1417d2130  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:2496
namespace ns_StructArrayImplementation_Object_asReal {
struct hkDataArrayImpl
{
    const uintptr_t* dispatch;

    void AccessValue(uint32_t index)
    {
        typedef void (*AccessValueFn)(hkDataArrayImpl*, uint32_t);
        return reinterpret_cast<AccessValueFn>(dispatch[15])(this, index);
    }
};

struct MemberData
{
    const char* name;
    hkDataArrayImpl* m_values;
};

struct PropertyName
{
    const char* data;
};

struct StructArrayImplementation
{
    void* context;
    void* schema;
    MemberData* m_memberData_m_data;
};

struct Object
{
    const void* dispatch;
    void* owner;
    StructArrayImplementation* m_impl;
    uint32_t m_index;
};

int32_t StructArrayImplementation_findOrAdd(StructArrayImplementation* array, const PropertyName& name);

void StructArrayImplementation_Object_asReal(Object* object, const PropertyName& handle)
{
    const int32_t property = StructArrayImplementation_findOrAdd(object->m_impl, handle);
    return object->m_impl->m_memberData_m_data[property].m_values->AccessValue(object->m_index);
}
}   // namespace ns_StructArrayImplementation_Object_asReal

// @f4 0x1417d2170  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1905
namespace ns_RealArrayImplementation_asReal {
// src: reasoned layout: an element array at +0x10
struct RealArrayImplementation {
    void* unk00;  // 00
    void* unk08;  // 08
    float* m_data_m_data;  // 10
};

// src: reasoned; float element i. Name unknown.
float RealArrayImplementation_asReal(const RealArrayImplementation* array, int i)
{
    return array->m_data_m_data[i];
}
}   // namespace ns_RealArrayImplementation_asReal

// @f4 0x1417d2180  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1938
namespace ns_RealArrayView_asReal {
// src: reasoned layout: an element array at +0x18
class hkDataWorldDict;
struct RealArrayView {
    void* unk00;  // 00
    void* unk08;  // 08
    hkDataWorldDict* m_world;  // 10
    float* m_data;  // 18
};

// src: reasoned; float element i. Name unknown.
float RealArrayView_asReal(const RealArrayView* array, int i)
{
    return array->m_data[i];
}
}   // namespace ns_RealArrayView_asReal

// @f4 0x1417d2190  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1737
struct IndexedStore;


struct IndexedStoreDispatch
{
    void (*otherOperations[15])();
    void (*SelectEntry)(IndexedStore* store, uint32_t index);
};

struct IndexedStore
{
    const IndexedStoreDispatch* dispatch;
};

struct StoreBinding
{
    void* owner;
    void* source;
    void* runtime;
    IndexedStore* store;
};

struct StoreRange
{
    void* owner;
    void* descriptor;
    StoreBinding* binding;
    uint32_t firstIndex;
};

void ArrayOfTuplesImplementation_View_asReal(StoreRange* range, uint32_t index)
{
    StoreBinding* binding = range->binding;
    index += range->firstIndex;
    IndexedStore* store = binding->store;
    return store->dispatch->SelectEntry(store, index);
}

// @f4 0x1417d21b0  Havok/common/serialize/data/hkDataObjectImpl.h:136
namespace ns_hkDataArrayImpl_asReal {
// src: PC_PDB_2019 0x1417d21b0  hkDataArrayImpl::asReal
struct hkDataArrayImpl
{
    void** vtbl;              // 0x00
    float asReal(int index) const;
};

float hkDataArrayImpl::asReal(int index) const
{
    return 0.0f;
}
}   // namespace ns_hkDataArrayImpl_asReal

// @f4 0x1417d21c0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1099
namespace ns_hkDataObjectDict_asReal {
struct LookupResult;
struct Owner;

struct MatchResult {
    uint64_t unk00;
    int32_t index;
    uint32_t unk0c;
};

struct MemberData {
    uint64_t unk00;
    float value;
    uint32_t unk0c;
};

struct hkDataObjectDict {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_class;
    MemberData* m_memberData_m_data;
};
void hkDataObjectDict_readAccess(Owner*,LookupResult*,void*,int);

float hkDataObjectDict_asReal(hkDataObjectDict* self, void* handle)
{
    MatchResult mem;
    hkDataObjectDict_readAccess((Owner*)self, (LookupResult*)&mem, handle, 3);
    int64_t index = mem.index;
    return self->m_memberData_m_data[index].value;
}
}   // namespace ns_hkDataObjectDict_asReal

// @f4 0x1417d2200  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:2185
namespace ns_ArrayArrayImplementation_asStridedBasicArray {
// A four-byte result returned through memory.
struct Result
{
    Result(uint32_t value) : value(value) {}

    uint32_t value;
};

struct ArrayArrayImplementation
{
    Result ArrayArrayImplementation_asStridedBasicArray();
};

// Always returns 1.
Result ArrayArrayImplementation::ArrayArrayImplementation_asStridedBasicArray()
{
    return Result(1);
}
}   // namespace ns_ArrayArrayImplementation_asStridedBasicArray

// @f4 0x1417d2210  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1891
namespace ns_ArrayOfTuplesImplementation_asStridedBasicArray {
// A four-byte result returned through memory.
struct Result
{
    Result(uint32_t value) : value(value) {}

    uint32_t value;
};

struct ArrayOfTuplesImplementation
{
    Result ArrayOfTuplesImplementation_asStridedBasicArray();
};

// Always returns 1.
Result ArrayOfTuplesImplementation::ArrayOfTuplesImplementation_asStridedBasicArray()
{
    return Result(1);
}
}   // namespace ns_ArrayOfTuplesImplementation_asStridedBasicArray

// @f4 0x1417d2220  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1628
namespace ns_ByteArrayImplementation_asStridedBasicArray {
struct Arg2;
struct Object;
struct Arg1;

struct Arg2
{
	unsigned int u0;
	unsigned int u4;
	unsigned __int64 u8;
	unsigned int u10;
	unsigned int u14;
};

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
	unsigned int u18;
};

struct Arg1
{
	unsigned int u0;
};

Arg1* ByteArrayImplementation_asStridedBasicArray(Object* apThis, Arg1* apArg1, Arg2* arrOut)
{
	arrOut->u0 = 4;
	unsigned int u182 = apThis->u18;
	apArg1->u0 = 0;
	arrOut->u10 = u182;
	unsigned __int64 u102 = apThis->u10;
	arrOut->u4 = 1;
	arrOut->u8 = u102;
	arrOut->u14 = 1;
	return apArg1;
}
}   // namespace ns_ByteArrayImplementation_asStridedBasicArray

// @f4 0x1417d2250  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:2117
namespace ns_CstringArrayImplementation_asStridedBasicArray {
// A four-byte result returned through memory.
struct Result
{
    Result(uint32_t value) : value(value) {}

    uint32_t value;
};

struct CstringArrayImplementation
{
    Result CstringArrayImplementation_asStridedBasicArray();
};

// Always returns 1.
Result CstringArrayImplementation::CstringArrayImplementation_asStridedBasicArray()
{
    return Result(1);
}
}   // namespace ns_CstringArrayImplementation_asStridedBasicArray

// @f4 0x1417d2260  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:2098
namespace ns_PointerArrayImplementation_asStridedBasicArray {
// A four-byte result returned through memory.
struct Result
{
    Result(uint32_t value) : value(value) {}

    uint32_t value;
};

struct PointerArrayImplementation
{
    Result PointerArrayImplementation_asStridedBasicArray();
};

// Always returns 1.
Result PointerArrayImplementation::PointerArrayImplementation_asStridedBasicArray()
{
    return Result(1);
}
}   // namespace ns_PointerArrayImplementation_asStridedBasicArray

// @f4 0x1417d2270  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1909
namespace ns_RealArrayImplementation_asStridedBasicArray {
struct Object;
struct Arg1;
struct Arg2;

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
	unsigned int u18;
};

struct Arg1
{
	unsigned int u0;
};

struct Arg2
{
	unsigned int u0;
	unsigned int u4;
	unsigned __int64 u8;
	unsigned int u10;
	unsigned int u14;
};

Arg1* RealArrayImplementation_asStridedBasicArray(Object* apThis, Arg1* apArg1, Arg2* arrOut)
{
	unsigned __int64 u102 = apThis->u10;
	apArg1->u0 = 0;
	arrOut->u8 = u102;
	unsigned int u182 = apThis->u18;
	arrOut->u14 = 4;
	arrOut->u10 = u182;
	arrOut->u0 = 0xb;
	arrOut->u4 = 1;
	return apArg1;
}
}   // namespace ns_RealArrayImplementation_asStridedBasicArray

// @f4 0x1417d22a0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1953
namespace ns_RealArrayView_asStridedBasicArray {
struct Object;
struct Arg1;
struct Arg2;

struct Object
{
	char pad00[0x18];
	unsigned __int64 u18;
	unsigned int u20;
};

struct Arg1
{
	unsigned int u0;
};

struct Arg2
{
	unsigned int u0;
	unsigned int u4;
	unsigned __int64 u8;
	unsigned int u10;
	unsigned int u14;
};

Arg1* RealArrayView_asStridedBasicArray(Object* apThis, Arg1* apArg1, Arg2* arrOut)
{
	unsigned __int64 u182 = apThis->u18;
	apArg1->u0 = 0;
	arrOut->u8 = u182;
	unsigned int u202 = apThis->u20;
	arrOut->u14 = 4;
	arrOut->u10 = u202;
	arrOut->u4 = 1;
	arrOut->u0 = 0xb;
	return apArg1;
}
}   // namespace ns_RealArrayView_asStridedBasicArray

// @f4 0x1417d22d0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:2319
namespace ns_StructArrayImplementation_asStridedBasicArray {
// A four-byte result returned through memory.
struct Result
{
    Result(uint32_t value) : value(value) {}

    uint32_t value;
};

struct StructArrayImplementation
{
    Result StructArrayImplementation_asStridedBasicArray();
};

// Always returns 1.
Result StructArrayImplementation::StructArrayImplementation_asStridedBasicArray()
{
    return Result(1);
}
}   // namespace ns_StructArrayImplementation_asStridedBasicArray

// @f4 0x1417d22e0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1389
namespace ns_VariableIntArrayImplementation_asStridedBasicArray {
struct Source {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    uint32_t unk1c;
    uint64_t unk20;
    uint32_t unk28;
    uint32_t unk2c;
    uint64_t unk30;
    uint32_t unk38;
};

struct Result {
    uint32_t unk00;
    uint32_t unk04;
    uint64_t value;
    uint32_t unk10;
    uint32_t unk14;
};

Result* VariableIntArrayImplementation_asStridedBasicArray(Source* source, Result* out, Result* arrOut)
{
    if (source->unk18 == 0) {
        arrOut->unk00 = 7;
        arrOut->unk10 = source->unk28;
        arrOut->value = source->unk20;
        arrOut->unk14 = 4;
    } else {
        arrOut->unk00 = 9;
        arrOut->unk10 = source->unk38;
        arrOut->value = source->unk30;
        arrOut->unk14 = 8;
    }
    arrOut->unk04 = 1;
    out->unk00 = 0;
    return out;
}
}   // namespace ns_VariableIntArrayImplementation_asStridedBasicArray

// @f4 0x1417d2340  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:2047
namespace ns_VecArrayImplementation_asStridedBasicArray {
struct Source_VecArrayImplementation_asStridedBasicArray {
    void* field00;
    void* field08;
    void* data10;
    int32_t total18;
    uint32_t field1c;
    void* field20;
    void* group28;
};

struct Info_VecArrayImplementation_asStridedBasicArray {
    uint32_t kind00;
    uint32_t count04;
    void* data08;
    uint32_t perItem10;
    uint32_t bytes14;
};

int32_t hkTypeManager_Type_getTupleSize(void* group) throw();

uint32_t* VecArrayImplementation_asStridedBasicArray(Source_VecArrayImplementation_asStridedBasicArray* self, uint32_t* result, Info_VecArrayImplementation_asStridedBasicArray* arrOut)
{
    arrOut->data08 = self->data10;
    int32_t total = self->total18;
    arrOut->perItem10 = total / hkTypeManager_Type_getTupleSize(self->group28);
    arrOut->bytes14 = hkTypeManager_Type_getTupleSize(self->group28) << 2;
    arrOut->kind00 = 0xb;
    arrOut->count04 = hkTypeManager_Type_getTupleSize(self->group28);
    *result = 0;
    return result;
}
}   // namespace ns_VecArrayImplementation_asStridedBasicArray

// @f4 0x1417d23c0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1730
namespace ns_ArrayOfTuplesImplementation_View_asStridedBasicArray {
// A four-byte result returned through memory.
struct Result
{
    Result(uint32_t value) : value(value) {}

    uint32_t value;
};

struct View
{
    Result ArrayOfTuplesImplementation_View_asStridedBasicArray();
};

// Always returns 1.
Result View::ArrayOfTuplesImplementation_View_asStridedBasicArray()
{
    return Result(1);
}
}   // namespace ns_ArrayOfTuplesImplementation_View_asStridedBasicArray

// @f4 0x1417d23d0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:2111
namespace ns_CstringArrayImplementation_asString {
// src: reasoned layout: an element array at +0x10
struct CstringArrayImplementation {
    void* unk00;  // 00
    void* unk08;  // 08
    void** m_data_m_data;  // 10
};

// src: reasoned; pointer element i. Name unknown.
void* CstringArrayImplementation_asString(const CstringArrayImplementation* array, int i)
{
    return array->m_data_m_data[i];
}
}   // namespace ns_CstringArrayImplementation_asString

// @f4 0x1417d23e0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:2493
namespace ns_StructArrayImplementation_Object_asString {
struct hkDataArrayImpl
{
    const uintptr_t* dispatch;

    void AccessValue(uint32_t index)
    {
        typedef void (*AccessValueFn)(hkDataArrayImpl*, uint32_t);
        return reinterpret_cast<AccessValueFn>(dispatch[13])(this, index);
    }
};

struct MemberData
{
    const char* name;
    hkDataArrayImpl* column;
};

struct PropertyName
{
    const char* data;
};

struct StructArrayImplementation
{
    void* context;
    void* schema;
    MemberData* m_memberData_m_data;
};

struct Object
{
    const void* dispatch;
    void* owner;
    StructArrayImplementation* m_impl;
    uint32_t m_index;
};

int32_t StructArrayImplementation_findOrAdd(StructArrayImplementation* array, const PropertyName& name);

void StructArrayImplementation_Object_asString(Object* object, const PropertyName& handle)
{
    const int32_t property = StructArrayImplementation_findOrAdd(object->m_impl, handle);
    return object->m_impl->m_memberData_m_data[property].column->AccessValue(object->m_index);
}
}   // namespace ns_StructArrayImplementation_Object_asString

// @f4 0x1417d2420  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1736
namespace ns_ArrayOfTuplesImplementation_View_asString {
// A tuple-access interface.  src: RTTI (ArrayOfTuplesImplementation vtable)
struct hkDataArrayImpl {
    virtual void unk00();
    virtual void getType();
    virtual void clear();
    virtual void reserve();
    virtual void setSize();
    virtual void getSize();
    virtual void getClass();
    virtual void getWorld();
    virtual void asStridedBasicArray();
    virtual void getUnderlyingIntegerSize();
    virtual void swizzleObjectMember();
    virtual void asVec();
    virtual void setVec();
    virtual void GetTuple(int index);
};

// Holds the tuple-access interface.  src: reasoned layout (tuple array implementation)
struct TupleAccessHolder {
    void* unk00;
    void* unk08;
    void* unk10;
    hkDataArrayImpl* access;
};

struct ArrayOfTuplesImplementation {
    // A bounded view over the tuple array.  src: RTTI (??_7View@ArrayOfTuplesImplementation@@6B@)
    struct View {
        void* vtable;
        void* unk08;
        TupleAccessHolder* holder;
        int firstIndex;

        void GetTuple(int index);
    };
};

// Forwards a tuple lookup to the underlying array, shifted by the view's start.
// src: RTTI (View vtable slot 13), reasoned name from the forwarded tuple index.
void ArrayOfTuplesImplementation::View::GetTuple(int index)
{
    holder->access->GetTuple(index + firstIndex);
}
}   // namespace ns_ArrayOfTuplesImplementation_View_asString

// @f4 0x1417d2440  Havok/common/serialize/data/hkDataObjectImpl.h:135
namespace ns_hkDataArrayImpl_asString {
// src: PC_PDB_2019 (hkDataArrayImpl), 16 bytes
class hkDataArrayImpl {
public:
    virtual const char* asString(int index) const;
};

// The base data array holds no strings.
// src: PC_PDB_2019 0x1417d2440
const char* hkDataArrayImpl::asString(int index) const
{
    return NULL;
}
}   // namespace ns_hkDataArrayImpl_asString

// @f4 0x1417d2450  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1065
namespace ns_hkDataObjectDict_asString {
struct Result {
    uint64_t unk00;
    int32_t index;
};

struct hkDataObjectDict {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_class;
    uint64_t* m_memberData_m_data;
};

void hkDataObjectDict_readAccess(hkDataObjectDict* self, Result* result, void* arg, int count);

uint64_t hkDataObjectDict_asString(hkDataObjectDict* self, void* handle)
{
    Result mem;
    hkDataObjectDict_readAccess(self, &mem, handle, 5);
    int64_t index = mem.index;
    uint64_t* entries = self->m_memberData_m_data;
    return entries[index * 2 + 1];
}
}   // namespace ns_hkDataObjectDict_asString

// @f4 0x1417d2490  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:2482
namespace ns_StructArrayImplementation_Object_asVec {
class hkDataArrayImpl {
public:
    virtual void Slot00();
    virtual void getType();
    virtual void clear();
    virtual void reserve();
    virtual void setSize();
    virtual void getSize();
    virtual void getClass();
    virtual void getWorld();
    virtual void asStridedBasicArray();
    virtual void getUnderlyingIntegerSize();
    virtual void swizzleObjectMember();
    virtual void* asVec(int index);
};

struct MemberData {
    void* unk00;            // 00
    hkDataArrayImpl* target;      // 08
};

struct StructArrayImplementation {
    void* unk00;              // 00
    void* unk08;              // 08
    MemberData* m_memberData_m_data;        // 10
};

int StructArrayImplementation_findOrAdd(void* inner);

struct Object {
    void* unk00;           // 00
    void* unk08;           // 08
    StructArrayImplementation* m_impl;       // 10
    int m_index;             // 18
};

// src: reasoned; slot 11 of the current entry target (StructArrayImplementation_findOrAdd picks it) with this view index. Name unknown.
void* StructArrayImplementation_Object_asVec(const Object* view)
{
    int current = StructArrayImplementation_findOrAdd(view->m_impl);
    return view->m_impl->m_memberData_m_data[current].target->asVec(view->m_index);
}
}   // namespace ns_StructArrayImplementation_Object_asVec

// @f4 0x1417d24d0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1988
namespace ns_VecArrayImplementation_asVec {
int hkTypeManager_Type_getTupleSize(void* layout);

// Vector array: element data at 0x10, layout description at 0x28.
class hkDataWorldDict;
struct VecArrayImplementation
{
    virtual void Unk00();
    void* unk08;
    float* data;    // 0x10
    void* unk18;
    hkDataWorldDict* m_world;
    void* layout;   // 0x28

    float* asVec(int index);
};

// Returns the first component of the vector at index.
float* VecArrayImplementation::asVec(int index)
{
    return &data[hkTypeManager_Type_getTupleSize(layout) * index];
}
}   // namespace ns_VecArrayImplementation_asVec

// @f4 0x1417d2510  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1735
namespace ns_ArrayOfTuplesImplementation_View_asVec {
// src: reasoned; the object the view forwards to
class hkDataArrayImpl {
public:
    virtual void Slot00();
    virtual void getType();
    virtual void clear();
    virtual void reserve();
    virtual void setSize();
    virtual void getSize();
    virtual void getClass();
    virtual void getWorld();
    virtual void asStridedBasicArray();
    virtual void getUnderlyingIntegerSize();
    virtual void swizzleObjectMember();
    virtual void* asVec(int index);
};

struct ArrayOfTuplesImplementation {
    char unk00[0x18];
    hkDataArrayImpl* m_impl;  // 18
};

struct View {
    void* unk00;          // 00
    void* unk08;          // 08
    ArrayOfTuplesImplementation* owner;      // 10
    int base;             // 18
};

// src: reasoned; slot 11 of the owner target with the index offset by this view base. Name unknown.
void* ArrayOfTuplesImplementation_View_asVec(const View* view, int index)
{
    return view->owner->m_impl->asVec(index + view->base);
}
}   // namespace ns_ArrayOfTuplesImplementation_View_asVec

// @f4 0x1417d2530  Havok/common/serialize/data/hkDataObjectImpl.h:134
namespace ns_hkDataArrayImpl_asVec {
// src: PC_PDB_2019 (hkDataArrayImpl), 16 bytes
class hkDataArrayImpl {
public:
    virtual const float* asVec(int index) const;
};

// The base data array holds no vectors.
// src: PC_PDB_2019 0x1417d2530
const float* hkDataArrayImpl::asVec(int index) const
{
    return NULL;
}
}   // namespace ns_hkDataArrayImpl_asVec

// @f4 0x1417d2540  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1090
namespace ns_hkDataObjectDict_asVec {
// addr: 0x1417d2540
// src: reasoned; reads vector member handle from dictionary object and returns vector data pointer

struct MemberAccess
{
    uint64_t unk00;
    int32_t index;
    int32_t unk0C;
};

struct MemberData
{
    uint64_t unk00;
    uintptr_t value;
};

struct hkDataObjectDict
{
    uint8_t unk00[0x18];
    MemberData* m_memberData_m_data;
};

extern "C" void hkDataObjectDict_readAccess(hkDataObjectDict* self, MemberAccess* out, const void* handle, int32_t subType);
extern "C" __declspec(noalias) const float* hkRealArrayImplementation_getReals(uintptr_t value, int32_t count);

const float* hkDataObjectDict_asVec(hkDataObjectDict* self, const void* handle, int32_t nreal)
{
    MemberAccess mem;
    hkDataObjectDict_readAccess(self, &mem, handle, 9);
    return hkRealArrayImplementation_getReals(self->m_memberData_m_data[mem.index].value, nreal);
}
}   // namespace ns_hkDataObjectDict_asVec

// @f4 0x1417d2590  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:2507
namespace ns_StructArrayImplementation_Object_assign_hkDataObject_Value {
extern "C" int32_t StructArrayImplementation_findOrAdd(void* self);
extern "C" void hkDataArrayImpl_set(void* self, uint32_t index, void* out);

struct Object {
    uint64_t unk00;
    uint64_t unk08;
    void* m_impl;
    uint32_t m_index;
    uint32_t unk1c;
};

extern "C" void StructArrayImplementation_Object_assign_hkDataObject_Value(Object* self, void* handle, void* valueIn)
{
    int32_t index = StructArrayImplementation_findOrAdd(self->m_impl);
    uint32_t count = self->m_index;
    void* target = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self->m_impl) + 0x10);
    void* entry = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(target) + (static_cast<int64_t>(index) * 2) * 8 + 8);
    hkDataArrayImpl_set(entry, count, valueIn);
}
}   // namespace ns_StructArrayImplementation_Object_assign_hkDataObject_Value

// @f4 0x1417d25e0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:2549
namespace ns_StructArrayImplementation_Object_assign_signed {
extern "C" int32_t StructArrayImplementation_findOrAdd(void* self);

struct Object {
    uint64_t unk00;
    uint64_t unk08;
    void* m_impl;
    uint32_t m_index;
    uint32_t unk1c;
};

extern "C" void StructArrayImplementation_Object_assign_signed(Object* self, int32_t handle, int8_t valueIn)
{
    int32_t index = StructArrayImplementation_findOrAdd(self->m_impl);
    uint8_t* table = *reinterpret_cast<uint8_t**>(reinterpret_cast<uint8_t*>(self->m_impl) + 0x10);
    int64_t idx = static_cast<int64_t>(index);
    void* obj = *reinterpret_cast<void**>(table + (idx * 2) * 8 + 8);
    void** vtable = *reinterpret_cast<void***>(obj);
    typedef void (*Func)(void*, int32_t, int32_t);
    Func func = reinterpret_cast<Func>(vtable[0x90 / 8]);
    func(obj, self->m_index, valueIn);
}
}   // namespace ns_StructArrayImplementation_Object_assign_signed

// @f4 0x1417d2630  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:2555
namespace ns_StructArrayImplementation_Object_assign_short {
extern "C" int StructArrayImplementation_findOrAdd(void* self);

struct Object {
    uint8_t unk00[0x10];
    void* m_impl;
    uint32_t m_index;
};

extern "C" void StructArrayImplementation_Object_assign_short(Object* self, uint32_t handle, int16_t valueIn)
{
    int idx = StructArrayImplementation_findOrAdd(self->m_impl);
    void* p = self->m_impl;
    void** table = *reinterpret_cast<void***>(reinterpret_cast<uint8_t*>(p) + 0x10);
    void* obj = table[idx * 2 + 1];
    uint32_t edx = self->m_index;
    void** vtbl = *reinterpret_cast<void***>(obj);
    void (*fn)(void*, uint32_t, int) = reinterpret_cast<void (*)(void*, uint32_t, int)>(vtbl[0x90 / 8]);
    fn(obj, edx, valueIn);
}
}   // namespace ns_StructArrayImplementation_Object_assign_short

// @f4 0x1417d2680  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:2561
namespace ns_StructArrayImplementation_Object_assign_int {
typedef void (*StoredCallback1)(uint64_t, uint64_t, uint64_t);
uint64_t StructArrayImplementation_findOrAdd(uint64_t);

void StructArrayImplementation_Object_assign_int(int64_t self,uint64_t handle,uint32_t valueIn)

{
  int64_t *value1;
  int findOrAdd;

  findOrAdd = (int)(StructArrayImplementation_findOrAdd((uint64_t)(*(uint64_t *)(self + 0x10))));
  value1 = *(int64_t **)
            (*(int64_t *)(*(int64_t *)(self + 0x10) + 0x10) + 8 + (int64_t)findOrAdd * 0x10);


  (*reinterpret_cast<const StoredCallback1*>((*value1 + 0x90)))((uint64_t)(value1), (uint64_t)(*(uint32_t *)(self + 0x18)), (uint64_t)(valueIn));
  return;
}
}   // namespace ns_StructArrayImplementation_Object_assign_int

// @f4 0x1417d26d0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:2531
namespace ns_StructArrayImplementation_Object_assign_float {
struct hkDataArrayImpl {
    virtual void v0(); virtual void getType(); virtual void clear(); virtual void reserve();
    virtual void setSize(); virtual void getSize(); virtual void getClass(); virtual void getWorld();
    virtual void asStridedBasicArray(); virtual void getUnderlyingIntegerSize(); virtual void swizzleObjectMember(); virtual void asVec();
    virtual void setVec(); virtual void asString(); virtual void setString(); virtual void asReal();
    virtual void Apply(uint32_t a, float c);
};

struct MemberData { void* a; hkDataArrayImpl* e; };

struct StructArrayImplementation {
    char pad[0x10];
    MemberData* items;
};

int StructArrayImplementation_findOrAdd(StructArrayImplementation* p);

struct Object {
    char pad[0x8];
    StructArrayImplementation* m_impl;
    uint32_t m_index;
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void StructArrayImplementation_Object_assign_float(uint64_t unused, float x);
};

void Object::StructArrayImplementation_Object_assign_float(uint64_t handle, float valueIn)
{
    int idx = StructArrayImplementation_findOrAdd(m_impl);
    m_impl->items[idx].e->Apply(m_index, valueIn);
}
}   // namespace ns_StructArrayImplementation_Object_assign_float

// @f4 0x1417d2720  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:2519
namespace ns_StructArrayImplementation_Object_assign_hkDataArrayImpl {
extern "C" int32_t StructArrayImplementation_findOrAdd(void* self);

struct Object {
    uint64_t unk00;
    uint64_t unk08;
    void* m_impl;
    uint32_t m_index;
    uint32_t unk1c;
};

extern "C" void StructArrayImplementation_Object_assign_hkDataArrayImpl(Object* self, void* handle, hkDataArrayImpl* valueIn)
{
    int32_t index = StructArrayImplementation_findOrAdd(self->m_impl);
    uint8_t* base = *reinterpret_cast<uint8_t**>(reinterpret_cast<uint8_t*>(self->m_impl) + 0x10);
    void* obj = *reinterpret_cast<void**>(base + (static_cast<int64_t>(index) * 2) * 8 + 8);
    uint32_t value = self->m_index;
    reinterpret_cast<hkDataArrayImpl*>(obj)->setArray(value, valueIn);
}
}   // namespace ns_StructArrayImplementation_Object_assign_hkDataArrayImpl

// @f4 0x1417d2770  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:2513
namespace ns_StructArrayImplementation_Object_assign_hkDataObjectImpl {
typedef void (*StoredCallback1)(uint64_t, uint64_t, uint64_t);
uint64_t StructArrayImplementation_findOrAdd(uint64_t);

void StructArrayImplementation_Object_assign_hkDataObjectImpl(int64_t self,uint64_t handle,uint64_t valueIn)

{
  int64_t *value1;
  int findOrAdd;

  findOrAdd = (int)(StructArrayImplementation_findOrAdd((uint64_t)(*(uint64_t *)(self + 0x10))));
  value1 = *(int64_t **)
            (*(int64_t *)(*(int64_t *)(self + 0x10) + 0x10) + 8 + (int64_t)findOrAdd * 0x10);


  (*reinterpret_cast<const StoredCallback1*>((*value1 + 0xb0)))((uint64_t)(value1), (uint64_t)(*(uint32_t *)(self + 0x18)), (uint64_t)(valueIn));
  return;
}
}   // namespace ns_StructArrayImplementation_Object_assign_hkDataObjectImpl

// @f4 0x1417d27c0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:2525
namespace ns_StructArrayImplementation_Object_assign_char {
struct MemberValue;

// One column of a struct array: slot 14 writes the value of one element.
class hkDataArrayImpl
{
public:
    virtual ~hkDataArrayImpl();
    virtual void getType();
    virtual void clear();
    virtual void reserve();
    virtual void setSize();
    virtual void getSize();
    virtual void getClass();
    virtual void getWorld();
    virtual void asStridedBasicArray();
    virtual void getUnderlyingIntegerSize();
    virtual void swizzleObjectMember();
    virtual void asVec();
    virtual void setVec();
    virtual void asString();
    virtual bool SetElementValue(uint32_t element, MemberValue* value);
};

// Column table entry: name key, column.
struct MemberData
{
    uint64_t key;
    hkDataArrayImpl* column;  // 0x08
};

// Shared implementation of a struct array: the column table.
struct StructArrayImplementation
{
    uint8_t unk00[0x10];
    MemberData* columns;  // 0x10
};

// One element of a struct array (StructArrayImplementation::Object).
struct Object
{
    void* vtable;
    uint64_t unk08;
    StructArrayImplementation* m_impl;  // 0x10
    uint32_t m_index;        // 0x18

    bool StructArrayImplementation_Object_assign_char(const char* name, MemberValue* value);
};

int StructArrayImplementation_findOrAdd(StructArrayImplementation* array, const char* name);

// Sets the named member of this element.
bool Object::StructArrayImplementation_Object_assign_char(const char* handle, MemberValue* valueIn)
{
    int column = StructArrayImplementation_findOrAdd(m_impl, handle);
    return m_impl->columns[column].column->SetElementValue(m_index, valueIn);
}
}   // namespace ns_StructArrayImplementation_Object_assign_char

// @f4 0x1417d2810  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:2543
namespace ns_StructArrayImplementation_Object_assign_float_int {
typedef void (*StoredCallback1)(uint64_t, uint64_t, uint64_t);
uint64_t StructArrayImplementation_findOrAdd(uint64_t);

void StructArrayImplementation_Object_assign_float_int(int64_t self,uint64_t handle,uint64_t valueIn)

{
  int64_t *value1;
  int findOrAdd;

  findOrAdd = (int)(StructArrayImplementation_findOrAdd((uint64_t)(*(uint64_t *)(self + 0x10))));
  value1 = *(int64_t **)
            (*(int64_t *)(*(int64_t *)(self + 0x10) + 0x10) + 8 + (int64_t)findOrAdd * 0x10);


  (*reinterpret_cast<const StoredCallback1*>((*value1 + 0x60)))((uint64_t)(value1), (uint64_t)(*(uint32_t *)(self + 0x18)), (uint64_t)(valueIn));
  return;
}
}   // namespace ns_StructArrayImplementation_Object_assign_float_int

// @f4 0x1417d2860  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:2537
namespace ns_StructArrayImplementation_Object_assign_hkHalf {
struct hkHalf { uint16_t value; };

class hkDataArrayImpl
{
public:
    virtual void v00();
    virtual void getType();
    virtual void clear();
    virtual void reserve();
    virtual void setSize();
    virtual void getSize();
    virtual void getClass();
    virtual void getWorld();
    virtual void asStridedBasicArray();
    virtual void getUnderlyingIntegerSize();
    virtual void swizzleObjectMember();
    virtual void asVec();
    virtual void setVec();
    virtual void asString();
    virtual void setString();
    virtual void asReal();
    virtual void setReal();
    virtual void asInt();
    virtual void setInt();
    virtual void asInt64();
    virtual void setInt64();
    virtual void asObject();
    virtual void setObject();
    virtual void asArray();
    virtual void setArray();
    virtual void asHalf();
    virtual void Apply(uint32_t index, hkHalf options);
};

struct MemberData { uint64_t pad; hkDataArrayImpl* element; };

struct StructArrayImplementation
{
    char pad[0x10];
    MemberData* m_memberData_m_data;      // 0x10
};

int StructArrayImplementation_findOrAdd(StructArrayImplementation* table);

class Object
{
public:
    char pad[0x10];
    StructArrayImplementation* table;     // 0x10
    uint32_t index;             // 0x18
    void StructArrayImplementation_Object_assign_hkHalf(void* unused, hkHalf options);
};

void Object::StructArrayImplementation_Object_assign_hkHalf(void* handle, hkHalf valueIn)
{
    int slot = StructArrayImplementation_findOrAdd(table);
    table->m_memberData_m_data[slot].element->Apply(index, valueIn);
}
}   // namespace ns_StructArrayImplementation_Object_assign_hkHalf

// @f4 0x1417d28b0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:2567
namespace ns_StructArrayImplementation_Object_assign_int64 {
struct StructArrayImplementation
{
    uint8_t unk00[0x10];
    void* m_memberData_m_data;
};

struct DispatchEntry
{
    uint8_t unk00[8];
    void* object;
};

struct DispatchObjectVtbl
{
    uint8_t unk00[0xa0];
    void* (*dispatch)(void* self, uint32_t value, void* arg);
};

struct DispatchObject
{
    DispatchObjectVtbl* vtbl;
};

struct Object
{
    uint8_t unk00[0x10];
    StructArrayImplementation* m_impl;
    uint32_t m_index;
};

int StructArrayImplementation_findOrAdd(void* table, void* key);

void* StructArrayImplementation_Object_assign_int64(Object* self, void* handle, void* valueIn)
{
    int index = StructArrayImplementation_findOrAdd(self->m_impl, handle);

    DispatchEntry* entries = (DispatchEntry*)self->m_impl->m_memberData_m_data;
    DispatchObject* object = (DispatchObject*)entries[index].object;

    return object->vtbl->dispatch(object, self->m_index, valueIn);
}
}   // namespace ns_StructArrayImplementation_Object_assign_int64

// @f4 0x1417d2900  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1106
namespace ns_hkDataObjectDict_assign_hkDataObject_Value {
// src: PC_PDB_2019 0x1417d2900

struct _hkDataObject_MemberHandle;
class hkDataObject_Value;

namespace hkTypeManager
{
    enum SubType
    {
        SUB_TYPE_INVALID = 0,
        SUB_TYPE_VOID = 1,
        SUB_TYPE_BYTE = 2,
        SUB_TYPE_REAL = 3,
        SUB_TYPE_INT = 4,
        SUB_TYPE_CSTRING = 5,
        SUB_TYPE_CLASS = 6,
        SUB_TYPE_POINTER = 7,
        SUB_TYPE_ARRAY = 8,
        SUB_TYPE_TUPLE = 9
    };

    struct Type
    {
        SubType m_subtype;                         // 0x00
    };
}

// hkDataClass::MemberDecl: declared member type lives at +0x10.
struct hkDataClass_MemberDecl
{
    void* unk00;                                   // 0x00
    void* unk08;                                   // 0x08
    hkTypeManager::Type* m_type;                   // 0x10
};

// Reference-counted base of Havok data dictionary objects and arrays.
class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted();
    void addReference() const { m_referenceCount++; }

    unsigned short m_externalReferenceCount;       // 0x08
    unsigned short unk0A;                          // 0x0A
    mutable int m_referenceCount;                  // 0x0C
};

class hkDataObjectImpl : public hkDataRefCounted
{
public:
    virtual ~hkDataObjectImpl();
    virtual void assign(const _hkDataObject_MemberHandle* handle, const hkDataObject_Value& value);
};

class hkDataObject_Value
{
public:
    hkDataObjectImpl* m_impl;                      // 0x00
    const _hkDataObject_MemberHandle* m_handle;    // 0x08
};

class hkDataClassDict;
class hkDataObjectDict : public hkDataObjectImpl
{
public:
    struct MemberAccess
    {
        const hkDataClass_MemberDecl* m_decl;      // 0x00
        int m_offset;                              // 0x08
    };

    // Tagged-union payload stored in each member slot (Havok Union in hkDataObjectDict.cpp).
    union MemberValue
    {
        hkInt64 i;
        hkReal r;
        const char* s;
        hkDataRefCounted* rc;
    };

    struct MemberData
    {
        const _hkDataObject_MemberHandle* m_handle; // 0x00
        MemberValue m_value;                        // 0x08
    };

    // Q14: In hkDataObjectDict.cpp, _readAccess and _writeAccess are defined in the same translation unit, so the
    // compiler knows their hidden return-value buffers (&src and &dst) do not escape. Declaring them noalias here
    // preserves that intra-TU non-escape information (and drops out once all three share a unit).
    __declspec(noalias) MemberAccess _readAccess(const _hkDataObject_MemberHandle* handle, hkTypeManager::SubType subType); // Q14:
    __declspec(noalias) MemberAccess _writeAccess(const _hkDataObject_MemberHandle* handle, hkTypeManager::SubType subType); // Q14:
    virtual void assign(const _hkDataObject_MemberHandle* handle, const hkDataObject_Value& value);

    hkDataClassDict* m_class;                                 // 0x10 hkRefPtr<hkDataClassDict const>
    hkArrayBase<MemberData> m_memberData;          // 0x18
    unsigned int m_createdDuringPatching;          // 0x28
};

// src: PC_PDB_2019 0x1417d2900
void hkDataObjectDict::assign(const _hkDataObject_MemberHandle* handle, const hkDataObject_Value& value)
{
    hkDataObjectDict* srcObject = static_cast<hkDataObjectDict*>(value.m_impl);
    MemberAccess src = srcObject->_readAccess(value.m_handle, hkTypeManager::SUB_TYPE_VOID);
    MemberAccess dst = _writeAccess(handle, hkTypeManager::SUB_TYPE_VOID);

    // Q14: Reading the source union value before the type pointers keeps it in rax while the member decls use rcx.
    MemberValue srcValue = srcObject->m_memberData[src.m_offset].m_value;
    hkTypeManager::Type* srcType = src.m_decl->m_type;
    hkTypeManager::Type* dstType = dst.m_decl->m_type;

    if (srcType->m_subtype == hkTypeManager::SUB_TYPE_ARRAY || srcType->m_subtype == hkTypeManager::SUB_TYPE_TUPLE)
    {
        if (dstType->m_subtype == hkTypeManager::SUB_TYPE_ARRAY || dstType->m_subtype == hkTypeManager::SUB_TYPE_TUPLE)
        {
            if (srcValue.rc)
            {
                srcValue.rc->addReference();
            }
        }
    }
    else if (srcType->m_subtype == hkTypeManager::SUB_TYPE_POINTER && dstType->m_subtype == hkTypeManager::SUB_TYPE_POINTER)
    {
        if (srcValue.rc)
        {
            srcValue.rc->addReference();
        }
    }
    else if (srcType->m_subtype == hkTypeManager::SUB_TYPE_CLASS && srcType == dstType)
    {
        if (srcValue.rc)
        {
            srcValue.rc->addReference();
        }
    }

    m_memberData[dst.m_offset].m_value = srcObject->m_memberData[src.m_offset].m_value;
}
}   // namespace ns_hkDataObjectDict_assign_hkDataObject_Value

// @f4 0x1417d29d0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1249
namespace ns_hkDataObjectDict_assign_int {
// src: PC_PDB_2019 0x1417d29d0

struct _hkDataObject_MemberHandle;
struct hkDataClassDict;

namespace hkTypeManager
{
	enum SubType
	{
		SUB_TYPE_INVALID = 0,
	};
}



class hkDataObjectDict : public hkDataObjectImpl
{
public:
	struct MemberData
	{
		void* m_member;
		uint64_t m_value;
	};

	struct MemberAccess
	{
		_hkDataObject_MemberHandle* m_handle;
		int m_index;
		int _pad;
	};

	hkRefPtr<const hkDataClassDict> m_class;      // +0x10
	MemberData* m_memberData;                       // +0x18
	int m_memberDataSize;                           // +0x20
	int m_memberDataCapacity;                       // +0x24
	uint32_t m_createdDuringPatching;               // +0x28
	uint32_t _pad2c;                                // +0x2C

	virtual void assign(const _hkDataObject_MemberHandle* handle, int valueIn);
	MemberAccess _writeAccess(const _hkDataObject_MemberHandle* handle, hkTypeManager::SubType subType);
};

void hkDataObjectDict::assign(const _hkDataObject_MemberHandle* handle, int valueIn)
{
	MemberAccess mem = _writeAccess(handle, (hkTypeManager::SubType)1);
	int subType = *(int*)(*(uintptr_t*)((char*)mem.m_handle + 0x10));
	MemberData* data = &m_memberData[mem.m_index];
	switch (subType)
	{
	case 2:
	case 4:
		data->m_value = (int64_t)valueIn;
		break;
	case 3:
		*(float*)&data->m_value = (float)valueIn;
		break;
	}
}
}   // namespace ns_hkDataObjectDict_assign_int

// @f4 0x1417d2a40  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1192
namespace ns_hkDataObjectDict_assign_float {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkTypeManager {
enum SubType {
    TYPE_FLOAT = 3
};
}

struct _hkDataObject_MemberHandle;

struct MemberData {
    uint64_t unknown000;
    float value;
};

class hkDataObjectDict {
public:
    struct MemberAccess {
        uint8_t unknown000[0x8];
        int index;
    };

    MemberAccess _writeAccess(const _hkDataObject_MemberHandle* handle, hkTypeManager::SubType type);

    uint8_t unknown000[0x18];
    MemberData* m_memberData_m_data;

    void assign(const _hkDataObject_MemberHandle* handle, float value);
};

void hkDataObjectDict_assign_float(hkDataObjectDict* object, const _hkDataObject_MemberHandle* handle, float r)
{
    hkDataObjectDict::MemberAccess mem = object->_writeAccess(handle, hkTypeManager::TYPE_FLOAT);
    object->m_memberData_m_data[mem.index].value = r;
}
}   // namespace ns_hkDataObjectDict_assign_float

// @f4 0x1417d2a90  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1160
namespace ns_hkDataObjectDict_assign_hkDataArrayImpl {
struct hkTypeManager {
    enum SubType { SUB_TYPE_ARRAY = 1 };
    struct Type {
        int m_subType;
        hkBool isEqual(const Type* other) const;
    };
};
const char* hkTypeManager_Type_getTypeName(const hkTypeManager::Type* t);   // hkTypeManager::Type::getTypeName (not in the symbol map)

struct hkDataRefCounted {
    virtual void dtor0();
    virtual const hkTypeManager::Type* getType();
    int pad;
    int m_refCount;
    void addReference() { ++m_refCount; }
};
struct hkDataArrayImpl : hkDataRefCounted {};
struct _hkDataObject_MemberHandle;

struct MemberInfo { void* a; const hkTypeManager::Type* type; };
struct MemberEntry { void* a; void* b; MemberInfo* info; };

struct hkDataObjectImpl { virtual void v0(); char pad[8]; };

class hkDataClassDict;
struct hkDataObjectDict : hkDataObjectImpl {
    struct MemberAccess { MemberEntry* entry; int index; };
    struct MemberData { void* name; hkDataRefCounted* value; };
    hkDataClassDict* m_class;
    MemberData* m_memberData;
    MemberAccess _writeAccess(const _hkDataObject_MemberHandle* handle, hkTypeManager::SubType st);
    virtual void assign(const _hkDataObject_MemberHandle* handle, hkDataArrayImpl* value);
};

// src: PC_PDB_2019 0x1417d2a90
void hkDataObjectDict::assign(const _hkDataObject_MemberHandle* handle, hkDataArrayImpl* value)
{
    value->addReference();
    MemberAccess mem = _writeAccess(handle, hkTypeManager::SUB_TYPE_ARRAY);
    const hkTypeManager::Type* vt = value->getType();
    const hkTypeManager::Type* mt = mem.entry->info->type;
    if (mt->isEqual(vt))
    {
        m_memberData[mem.index].value = value;
    }
    else if (mt->m_subType == 6 && hkTypeManager_Type_getTypeName(mt) == 0 && vt->m_subType == 6)
    {
        m_memberData[mem.index].value = value;
    }
}
}   // namespace ns_hkDataObjectDict_assign_hkDataArrayImpl

// @f4 0x1417d2b30  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1150
namespace ns_hkDataObjectDict_assign_hkDataObjectImpl {

struct MatchResult
{
    uint64_t unk00;
    int32_t index;
};

struct hkDataObjectDict
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_class;
    void** m_memberData_m_data;
};

void hkDataObjectDict_writeAccess(hkDataObjectDict* self, MatchResult* result, void* value, int mode);

void hkDataObjectDict_assign_hkDataObjectImpl(hkDataObjectDict* self, void* handle, hkDataObjectImpl* value)
{
    if (value != 0)
        ++value->m_count;

    MatchResult mem;
    hkDataObjectDict_writeAccess(self, &mem, handle, 6);

    int index = mem.index;
    self->m_memberData_m_data[index * 2 + 1] = value;
}
}   // namespace ns_hkDataObjectDict_assign_hkDataObjectImpl

// @f4 0x1417d2be0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1204
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkDataObjectDict_assign_float_int {
// src: rebuilt from the listing and PDB layouts (PC_PDB_2019 0x1417d2be0, hkDataObjectDict::assign(handle, const float*, nreal), hkDataObjectDict.cpp:1204-1227); layout via Geiger-1 hklayout, trimmed to the types used.
// hkRealArrayImplementation_getReals is hkRealArrayImplementation_getReals (13 bytes), ported from its listing: the game compiles it as a static helper in this unit.
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

struct _hkDataObject_MemberHandle;
class hkDataWorldDict;
class hkDataArrayImpl;

namespace hkString
{
    void __cdecl memCpy(void* dst, const void* src, int nbytes);   // callee 0x1417cb... (the game's folded memcpy body)
}

// Havok 2014 SDK Common/Serialize/Data/hkDataObjectImpl.h
class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted();   // slot 0 (+0x0)
    void addReference() const { ++m_count; }
    mutable unsigned int m_memSizeAndExternalCount;   // 0x8
    mutable int m_count;   // 0xc
};


// Havok 2014 SDK hkDataObjectImpl.h hkDataArrayImpl virtual order: getType, clear, reserve, setSize (slot 4, +0x20)
class hkDataArrayImpl : public hkDataRefCounted
{
public:
    virtual int getType() const = 0;   // slot 1
    virtual void clear() = 0;   // slot 2
    virtual void reserve(int n) = 0;   // slot 3
    virtual void setSize(int size) = 0;   // slot 4
};

// Havok 2014 SDK Common/Serialize/TypeManager/hkTypeManager.h:109-175
class hkTypeManager
{
public:
    enum SubType
    {
        SUB_TYPE_INVALID, SUB_TYPE_VOID, SUB_TYPE_BYTE, SUB_TYPE_REAL, SUB_TYPE_INT, SUB_TYPE_CSTRING,
        SUB_TYPE_CLASS, SUB_TYPE_POINTER, SUB_TYPE_ARRAY, SUB_TYPE_TUPLE, SUB_TYPE_COUNT_OF
    };
    struct Type
    {
        __forceinline hkBool isTuple() const { return m_subType == SUB_TYPE_TUPLE; }   // SDK hkTypeManager.h:132
        __forceinline hkBool isReal() const { return m_subType == SUB_TYPE_REAL; }   // :154
        __forceinline Type* getParent() const { return m_parent; }   // SDK hkTypeManager.h:169 HK_FORCE_INLINE
        int getTupleSize() const;   // callee 0x141935b60
        hkTypeManager::SubType m_subType;   // 0x0
        hkTypeManager::Type* m_parent;   // 0x8
        __declspec(align(8)) unsigned char m_extra[0x8];   // 0x10
    };
};

class hkDataWorldDict
{
public:
    unsigned char m_pad[0x120];
};

class hkDataClassDict
{
public:
    struct MemberInfo
    {
        __declspec(align(8)) unsigned char m_name[0x8];   // 0x0
        __declspec(align(8)) unsigned char m_default[0x8];   // 0x8
        hkTypeManager::Type* m_type;   // 0x10
        const void* m_valuePtr;   // 0x18
    };
    unsigned char m_pad[0x10];
    hkDataWorldDict* m_world;   // 0x10
};

// the game's RealArrayImplementation: hkDataArrayImpl base then m_data (data pointer 0x10, size 0x18)
struct RealArrayImplementation : public hkDataArrayImpl
{
    hkArray<float,hkContainerHeapAllocator> m_data;   // 0x10
};

hkDataArrayImpl* hkDataArrayDict_create(hkDataWorldDict* world, hkTypeManager::Type* t, int size);   // hkDataArrayDict_create (0x1417cbb50)
int hkTypeManager_Type_getTupleSize(hkTypeManager::Type* t);   // hkTypeManager::Type::getTupleSize (0x141935b60)
void hkString_memCpy(void* dst, const void* src, int nbytes);   // the game's folded memcpy body (0x1416550a0)

// the trailing ... only keeps the compiler from inlining this one-use helper (the game calls it out of line)
static float* hkRealArrayImplementation_getReals(hkDataArrayImpl* arrayIn, int numReals, ...)
{
    RealArrayImplementation* array = static_cast<RealArrayImplementation*>(arrayIn);

    if (array->m_data.getSize() >= numReals)
    {
        return array->m_data.begin();
    }
    return 0;
}

class hkDataObjectDict : public hkDataObjectImpl
{
public:
    struct MemberAccess
    {
        const hkDataClassDict::MemberInfo* info;
        int index;
    };
    struct MemberData
    {
        __declspec(align(8)) unsigned char m_memberName[0x8];   // 0x0
        hkDataArrayImpl* m_value;   // 0x8: the game's Union (array pointer member used here)
    };
    virtual void assign(const _hkDataObject_MemberHandle* handle, const float* r, int nreal);
    hkDataObjectDict::MemberAccess _writeAccess(const _hkDataObject_MemberHandle* handle, hkTypeManager::SubType subType);   // callee 0x1417d1840
    const hkDataClassDict* m_class;   // 0x10
    hkArrayBase<hkDataObjectDict::MemberData> m_memberData;   // 0x18
    unsigned int m_createdDuringPatching;   // 0x28
};

void hkDataObjectDict::assign(const _hkDataObject_MemberHandle* handle, const float* r, int nreal)
{
    MemberAccess mem = _writeAccess(handle, hkTypeManager::SUB_TYPE_VOID);

    hkTypeManager::Type* type = mem.info->m_type;
    if (type->isTuple() && type->getParent()->isReal())
    {
        hkDataArrayImpl*& u = m_memberData[mem.index].m_value;
        if (u == 0)
        {
            u = hkDataArrayDict_create(m_class->m_world, type->getParent(), 0);
            u->setSize(hkTypeManager_Type_getTupleSize(type));
            u->addReference();
        }

        float* dst = hkRealArrayImplementation_getReals(u, nreal);
        hkString_memCpy(dst, r, sizeof(float) * nreal);
    }
}


}   // namespace ns_hkDataObjectDict_assign_float_int
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1417d2cb0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1198
namespace ns_hkDataObjectDict_assign_hkHalf {
class hkTypeManager
{
public:
    enum SubType
    {
        SUB_TYPE_REAL = 3
    };
};

struct _hkDataObject_MemberHandle;
class hkDataClassDict;



class hkDataObjectDict : public hkDataObjectImpl
{
public:
    virtual void assign(const _hkDataObject_MemberHandle* handle, hkHalf value);

    struct MemberAccess
    {
        const _hkDataObject_MemberHandle* m_member;
        int m_index;
    };

    MemberAccess _writeAccess(const _hkDataObject_MemberHandle* handle, hkTypeManager::SubType type);

private:
    struct MemberValue
    {
        const char* m_name;
        union
        {
            hkInt64 m_int;
            hkReal m_real;
            const void* m_ptr;
        };
    };

    hkDataClassDict* m_class;
    hkArrayBase<MemberValue> m_members;
};

// src: PC_PDB_2019 0x1417d2cb0
void hkDataObjectDict::assign(const _hkDataObject_MemberHandle* handle, hkHalf r)
{
    const MemberAccess mem = _writeAccess(handle, hkTypeManager::SUB_TYPE_REAL);
    hkReal real;
    r.store(&real);
    m_members[mem.m_index].m_real = real;
}
}   // namespace ns_hkDataObjectDict_assign_hkHalf

// @f4 0x1417d2d00  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1230
namespace ns_hkDataObjectDict_assign_int64 {
struct MatchResult;
struct Owner;

struct TypeInfo
{
    int32_t type;
};

struct Node
{
    uint64_t unk00;
    uint64_t unk08;
    TypeInfo* typeInfo;
};

struct LookupResult
{
    Node* node;
    int32_t index;
};

struct MemberData
{
    uint64_t unk00;
    uint64_t value;
};

struct hkDataObjectDict
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_class;
    MemberData* m_memberData_m_data;
};
void hkDataObjectDict_writeAccess(Owner*,MatchResult*,void*,int);

void hkDataObjectDict_assign_int64(hkDataObjectDict* owner, void* handle, int64_t valueIn)
{
    LookupResult mem;
    hkDataObjectDict_writeAccess((Owner*)owner, (MatchResult*)&mem, handle, 1);

    int32_t type = mem.node->typeInfo->type;
    MemberData* entry = &owner->m_memberData_m_data[mem.index];

    switch (type)
    {
    case 2:
    case 4:
        entry->value = (uint64_t)valueIn;
        break;
    case 3:
        *(float*)&entry->value = (float)valueIn;
        break;
    }
}
}   // namespace ns_hkDataObjectDict_assign_int64

// @f4 0x1417d2d90  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1306
namespace ns_BasicArrayImplementation_unsigned_char_clear {
struct Obj {
    char m_pad_0x0[0x18];
    int m_value;
};

void BasicArrayImplementation_unsigned_char_clear(Obj* self) { self->m_value = 0; }
}   // namespace ns_BasicArrayImplementation_unsigned_char_clear

// @f4 0x1417d2da0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1306
namespace ns_BasicArrayImplementation_float_clear {
struct Obj {
    char m_pad_0x0[0x18];
    int m_value;
};

void BasicArrayImplementation_float_clear(Obj* self) { self->m_value = 0; }
}   // namespace ns_BasicArrayImplementation_float_clear

// @f4 0x1417d2db0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1306
namespace ns_BasicArrayImplementation_char_clear {
struct Obj {
    char m_pad_0x0[0x18];
    int m_value;
};

void BasicArrayImplementation_char_clear(Obj* self) { self->m_value = 0; }
}   // namespace ns_BasicArrayImplementation_char_clear

// @f4 0x1417d2dc0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1306
namespace ns_BasicArrayImplementation_hkDataArrayImpl_clear {
struct Obj {
    char m_pad_0x0[0x18];
    int m_value;
};

void BasicArrayImplementation_hkDataArrayImpl_clear(Obj* self) { self->m_value = 0; }
}   // namespace ns_BasicArrayImplementation_hkDataArrayImpl_clear

// @f4 0x1417d2dd0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1306
namespace ns_BasicArrayImplementation_hkDataObjectImpl_clear {
struct Obj {
    char m_pad_0x0[0x18];
    int m_value;
};

void BasicArrayImplementation_hkDataObjectImpl_clear(Obj* self) { self->m_value = 0; }
}   // namespace ns_BasicArrayImplementation_hkDataObjectImpl_clear

// @f4 0x1417d2de0  Havok/common/base/container/array/hkarray.inl:90
// src: REASONED sets the field to the observed constant.
void hkArrayBase_hkDataClassDict_Enum_clear(uint32_t* fields) {
    fields[2] = 0x0;
}

// @f4 0x1417d2df0  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_hkDataArrayImpl_clear {
struct Object
{
    void hkArrayBase_hkDataArrayImpl_clear();

    uint8_t unk00[0x8];
    uint32_t value; // 0x08
};

// Sets the field at 0x8 to 0.
void Object::hkArrayBase_hkDataArrayImpl_clear()
{
    value = 0;
}
}   // namespace ns_hkArrayBase_hkDataArrayImpl_clear

// @f4 0x1417d2e00  Havok/common/base/container/array/hkarray.inl:90
// src: REASONED sets the field to the observed constant.
void SetDwordAt8To0(uint32_t* fields) {
    fields[2] = 0x0;
}

// @f4 0x1417d2e10  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_hkDataObjectDict_clear {
// hkArrayBase_hkDataObjectDict_clear: sets the 32-bit value at +0x08 to zero.
// src: reasoned (name unknown)
struct Object {
    uint64_t unk00;  // 00
    uint32_t value;  // 08

    void hkArrayBase_hkDataObjectDict_clear();
};

void Object::hkArrayBase_hkDataObjectDict_clear()
{
    value = 0;
}
}   // namespace ns_hkArrayBase_hkDataObjectDict_clear

// @f4 0x1417d2e20  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_hkDataObjectImpl_clear {
// hkArrayBase_hkDataObjectImpl_clear: sets the 32-bit value at +0x08 to zero.
// src: reasoned (name unknown)
struct Object {
    uint64_t unk00;  // 00
    uint32_t value;  // 08

    void hkArrayBase_hkDataObjectImpl_clear();
};

void Object::hkArrayBase_hkDataObjectImpl_clear()
{
    value = 0;
}
}   // namespace ns_hkArrayBase_hkDataObjectImpl_clear

// @f4 0x1417d2e30  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_hkDataClassDict_Enum_Item_clear {
// hkArrayBase_hkDataClassDict_Enum_Item_clear: sets the 32-bit value at +0x08 to zero.
// src: reasoned (name unknown)
struct Object {
    uint64_t unk00;  // 00
    uint32_t value;  // 08

    void hkArrayBase_hkDataClassDict_Enum_Item_clear();
};

void Object::hkArrayBase_hkDataClassDict_Enum_Item_clear()
{
    value = 0;
}
}   // namespace ns_hkArrayBase_hkDataClassDict_Enum_Item_clear

// @f4 0x1417d2e40  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_hkDataClass_Cinfo_Member_clear {
struct Object
{
    void hkArrayBase_hkDataClass_Cinfo_Member_clear();

    uint64_t unk00;
    uint32_t count; // 0x08
};

// Resets the count.
void Object::hkArrayBase_hkDataClass_Cinfo_Member_clear()
{
    count = 0;
}
}   // namespace ns_hkArrayBase_hkDataClass_Cinfo_Member_clear

// @f4 0x1417d2e50  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_StructArrayImplementation_MemberData_clear {
// hkArrayBase_StructArrayImplementation_MemberData_clear: sets the 32-bit value at +0x08 to zero.
// src: reasoned (name unknown)
struct Object {
    uint64_t unk00;  // 00
    uint32_t value;  // 08

    void hkArrayBase_StructArrayImplementation_MemberData_clear();
};

void Object::hkArrayBase_StructArrayImplementation_MemberData_clear()
{
    value = 0;
}
}   // namespace ns_hkArrayBase_StructArrayImplementation_MemberData_clear

// @f4 0x1417d2e60  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_hkDataObjectDict_MemberData_clear {
// hkArrayBase_hkDataObjectDict_MemberData_clear: sets the 32-bit value at +0x08 to zero.
// src: reasoned (name unknown)
struct Object {
    uint64_t unk00;  // 00
    uint32_t value;  // 08

    void hkArrayBase_hkDataObjectDict_MemberData_clear();
};

void Object::hkArrayBase_hkDataObjectDict_MemberData_clear()
{
    value = 0;
}
}   // namespace ns_hkArrayBase_hkDataObjectDict_MemberData_clear

// @f4 0x1417d2e70  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_hkDataClassDict_MemberInfo_clear {
// hkArrayBase_hkDataClassDict_MemberInfo_clear: sets the 32-bit value at +0x08 to zero.
// src: reasoned (name unknown)
struct Object {
    uint64_t unk00;  // 00
    uint32_t value;  // 08

    void hkArrayBase_hkDataClassDict_MemberInfo_clear();
};

void Object::hkArrayBase_hkDataClassDict_MemberInfo_clear()
{
    value = 0;
}
}   // namespace ns_hkArrayBase_hkDataClassDict_MemberInfo_clear

// @f4 0x1417d2e80  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_clear_hkSerializeMultiMap_hkDataClassDict {
// hkArrayBase_clear_hkSerializeMultiMap_hkDataClassDict: sets the 32-bit value at +0x08 to zero.
// src: reasoned (name unknown)
struct Object {
    uint64_t unk00;  // 00
    uint32_t value;  // 08

    void hkArrayBase_clear_hkSerializeMultiMap_hkDataClassDict();
};

void Object::hkArrayBase_clear_hkSerializeMultiMap_hkDataClassDict()
{
    value = 0;
}
}   // namespace ns_hkArrayBase_clear_hkSerializeMultiMap_hkDataClassDict

// @f4 0x1417d2e90  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_clear_hkDataObjectDict {
// hkArrayBase_clear_hkDataObjectDict: sets the 32-bit value at +0x08 to zero.
// src: reasoned (name unknown)
struct Object {
    uint64_t unk00;  // 00
    uint32_t value;  // 08

    void hkArrayBase_clear_hkDataObjectDict();
};

void Object::hkArrayBase_clear_hkDataObjectDict()
{
    value = 0;
}
}   // namespace ns_hkArrayBase_clear_hkDataObjectDict

// @f4 0x1417d2ea0  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_hkDataClass_MemberInfo_clear {
struct Object
{
    void hkArrayBase_hkDataClass_MemberInfo_clear();

    uint8_t unk00[0x8];
    uint32_t value; // 0x08
};

// Sets the field at 0x8 to 0.
void Object::hkArrayBase_hkDataClass_MemberInfo_clear()
{
    value = 0;
}
}   // namespace ns_hkArrayBase_hkDataClass_MemberInfo_clear

// @f4 0x1417d2eb0  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_int64_clear {
// hkArrayBase_int64_clear: sets the 32-bit value at +0x08 to zero.
// src: reasoned (name unknown)
struct Object {
    uint64_t unk00;  // 00
    uint32_t value;  // 08

    void hkArrayBase_int64_clear();
};

void Object::hkArrayBase_int64_clear()
{
    value = 0;
}
}   // namespace ns_hkArrayBase_int64_clear

// @f4 0x1417d2ec0  Havok/common/base/container/pointermap/hkpointermap.h:281
void hkMapBase_clear_uint64();

void hkPointerMap_hkDataClassDict_int_hkContainerHeapAllocator_clear(void)
{
    hkMapBase_clear_uint64();
    return;
}

// @f4 0x1417d2ed0  Havok/common/serialize/util/hkserializemultimap.inl:68
namespace ns_hkSerializeMultiMap_clear_hkDataClassDict {
struct Member10
{
	char data[0x10];
};

struct Object
{
	char pad00[0x8];
	unsigned int u8;
	char pad0c[0x4];
	Member10 k10;
	unsigned int u20;
};
void hkMapBase_clear_uint64(void* apThis);

void hkSerializeMultiMap_clear_hkDataClassDict(Object* apThis)
{
	apThis->u8 = 0;
	hkMapBase_clear_uint64(&apThis->k10);
	apThis->u20 = 0xffffffff;
}
}   // namespace ns_hkSerializeMultiMap_clear_hkDataClassDict

// @f4 0x1417d2f00  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:2134
namespace ns_ArrayArrayImplementation_clear {
struct ArrayArrayImplementation {
    uint8_t unk00[0x10];
    void** m_data_m_data;
    int32_t m_data_m_size;
};

struct RefObj {
    void** vtable;
    uint32_t unk08;
    uint32_t refCount;
};

extern "C" void ArrayArrayImplementation_clear(ArrayArrayImplementation* self)
{
    int32_t i = 0;
    if (self->m_data_m_size <= 0) {
        return;
    }
    do {
        RefObj* obj = static_cast<RefObj*>(self->m_data_m_data[i]);
        if (obj != nullptr) {
            if (--obj->refCount == 0) {
                typedef void (*DtorFn)(RefObj*, int);
                delete reinterpret_cast<hkDataRefCounted*>(obj);
            }
        }
        ++i;
    } while (i < self->m_data_m_size);
}
}   // namespace ns_ArrayArrayImplementation_clear

// @f4 0x1417d2f60  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1820
namespace ns_ArrayOfTuplesImplementation_clear {

struct ArrayOfTuplesImplementation {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t m_world;  // 10
    hkDataArrayImpl* inner;  // 18

    void ArrayOfTuplesImplementation_clear();
};

void ArrayOfTuplesImplementation::ArrayOfTuplesImplementation_clear()
{
    inner->clear();
}
}   // namespace ns_ArrayOfTuplesImplementation_clear

// @f4 0x1417d2f70  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:95
namespace ns_InternedStringHandle_clear {
// The reference word: a 16-bit count with 16 bits of flags.  src: reasoned name
union RefWord
{
    volatile long m_iWord;
    struct
    {
        unsigned short m_uCount;
        unsigned short m_uFlags;
    };
};

// A reference-counted object.  src: reasoned name
struct InternedStringRefCounted
{
    virtual void m_vfunc00();
    virtual void m_vfunc08();
    virtual void m_vfunc10();
    virtual void m_vfunc18();

    RefWord m_uRef;  // 0x08
};

// The object holding the reference.  src: reasoned name
struct InternedStringHandle
{
    InternedStringRefCounted* m_pField0;  // 0x00
    void clear();
};

extern "C" InternedStringRefCounted InternedNullRefCounted;

// Adds one to the low 16 bits, preserving the high 16.  src: reasoned name
inline void IncrementRef(volatile long* word)
{
    long old;
    long next;
    do
    {
        old = *word;
        next = (old & ~0xFFFFL) | ((old + 1) & 0xFFFFL);
    } while (_InterlockedCompareExchange(word, next, old) != old);
}

// Subtracts one from the low 16 bits, preserving the high 16.  src: reasoned name
inline long DecrementRef(volatile long* word)
{
    long old;
    long next;
    do
    {
        old = *word;
        next = (old & ~0xFFFFL) | ((old - 1) & 0xFFFFL);
    } while (_InterlockedCompareExchange(word, next, old) != old);
    return next;
}

// src: reasoned name — releases the held object and stores the empty sentinel.
void InternedStringHandle::clear()
{
    if (InternedNullRefCounted.m_uRef.m_uFlags != 0)
        IncrementRef(&InternedNullRefCounted.m_uRef.m_iWord);

    InternedStringRefCounted* target = m_pField0;
    if (target && target->m_uRef.m_uFlags != 0)
    {
        long next = DecrementRef(&target->m_uRef.m_iWord);
        if ((unsigned short)next == 0)
            target->m_vfunc18();
    }

    m_pField0 = &InternedNullRefCounted;
}
}   // namespace ns_InternedStringHandle_clear

// @f4 0x1417d3010  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1950
class RealArrayView;

void RealArrayView_clear(RealArrayView*)
{
}

// @f4 0x1417d3020  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:2642
namespace ns_StructArrayImplementation_clear {
struct hkDataArrayImpl {
    virtual void unk00();
    virtual void getType();
    virtual void clear();
    virtual void reserve();
    virtual void setSize();
};

struct MemberData {
    uint64_t unk00;
    hkDataArrayImpl* entry;
};

struct StructArrayImplementation {
    uint64_t unk00;
    uint64_t unk08;
    MemberData* m_memberData_m_data;
    int m_memberData_m_size;
    int m_memberData_m_capacityAndFlags;
    uint64_t m_class;
    uint64_t m_type;
    int m_size;
};

void StructArrayImplementation_clear(StructArrayImplementation* notifier)
{
    int i = 0;
    if (notifier->m_memberData_m_size > 0) {
        do {
            notifier->m_memberData_m_data[i].entry->clear();
            ++i;
        } while (i < notifier->m_memberData_m_size);
    }
    notifier->m_size = 0;
}
}   // namespace ns_StructArrayImplementation_clear

// @f4 0x1417d30a0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1360
namespace ns_VariableIntArrayImplementation_clear {
struct VariableIntArrayImplementation;

struct VariableIntArrayImplementation
{
    uint8_t pad0[0x10];
    hkDataWorldDict* m_world; // +0x10
    int m_arrayType; // +0x18
    uint8_t pad1c[0xc];
    int m_int32Array_m_size; // +0x28
    uint8_t pad2c[0x4];
    void* m_int64Array_m_data; // +0x30
    int m_int64Array_m_size; // +0x38
    int m_int64Array_m_capacityAndFlags; // +0x3c
    unsigned char m_assigned; // +0x40
};




void VariableIntArrayImplementation_clear(VariableIntArrayImplementation* apArg1)
{
    hkDataWorldDict* value = apArg1->m_world;
    apArg1->m_int32Array_m_size = 0;
    hkMemoryAllocator* value3 = value->m_allocator;
    int value2 = (&apArg1->m_int64Array_m_capacityAndFlags)[0];
    apArg1->m_int64Array_m_size = 0;
    if (value2 >= 0)
    {
        value3->bufFree(apArg1->m_int64Array_m_data, (value2 & 0x3fffffff) * 8);
    }
    apArg1->m_int64Array_m_data = 0;
    apArg1->m_int64Array_m_capacityAndFlags = 0x80000000;
    apArg1->m_arrayType = 0;
    apArg1->m_assigned = 0;
}
}   // namespace ns_VariableIntArrayImplementation_clear

// @f4 0x1417d3100  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:2009
namespace ns_VecArrayImplementation_clear {
struct VecArrayImplementation {
    char m_pad_0x0[0x18];
    int m_data_m_size;
};

void VecArrayImplementation_clear(VecArrayImplementation* self) { self->m_data_m_size = 0; }
}   // namespace ns_VecArrayImplementation_clear

// @f4 0x1417d3110  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1687
namespace ns_ArrayOfTuplesImplementation_View_clear {
// The inner object only needs the virtual slot at +0x10.  src: reasoned name
struct hkDataArrayImpl
{
    virtual void Reserved0();
    virtual void getType();
    virtual void* Call();   // vtable +0x10
};

struct Middle { unsigned char pad18[0x18]; hkDataArrayImpl* target; };
struct View { unsigned char pad10[0x10]; Middle* middle; };

// Calls the target's virtual method through the two levels of indirection.
extern "C" void* ArrayOfTuplesImplementation_View_clear(View* self)
{
    return self->middle->target->Call();
}
}   // namespace ns_ArrayOfTuplesImplementation_View_clear

// @f4 0x1417d3120  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:867
namespace ns_hkDataObjectDict_clear {
// src: Havok 2013.2.0 SDK, Common/Serialize/Data/Dict/hkDataObjectDict.cpp


struct hkTypeManager
{
    struct Type;
};

namespace
{
    struct InternedString
    {
        InternedString() : m_cachedString(0) {}
        inline hkBool32 operator==(const InternedString& o) const { return m_cachedString == o.m_cachedString; }
        const char* m_cachedString;
    };

    class InternedStringRefCounted : public hkReferencedObject
    {
    public:
        const char* m_cachedString;
    };

    struct InternedStringHandle
    {
        hkRefPtr<InternedStringRefCounted> m_cached;
    };

    union Union
    {
        hkInt64 i;
        void* p;
        hkReal r;
        char* s;
        hkDataObjectImpl* o;
        hkDataArrayImpl* a;

        void clear(hkTypeManager::Type* typeIn, hkBool32 destroyStructs = false);
    };
}

// `anonymous namespace'::Union::clearArray (Union::clear's one-element call). Its name in the shared map carries the
// game's anonymous-namespace hash, which no compile of ours reproduces: called through its placeholder, declared with
// external linkage and not defined.
void Union_clearArray(hkTypeManager::Type* typeIn, Union* u, int n, hkBool32 destroyStructs);

inline void Union::clear(hkTypeManager::Type* typeIn, hkBool32 destroyStructs)
{
    Union_clearArray(typeIn, this, 1, destroyStructs);
}




class hkDataClassDict : public hkDataClassImpl
{
public:
    struct MemberInfo
    {
        InternedString m_name;
        Union m_default;
        hkTypeManager::Type* m_type;
        const void* m_valuePtr;
    };

    struct Enum;

    const MemberInfo* getMemberInfoByName(InternedString name) const
    {
        const hkDataClassDict* cur = this;
        while (cur)
        {
            for (int i = 0; i < cur->m_memberInfo.getSize(); ++i)
            {
                if (cur->m_memberInfo[i].m_name == name)
                {
                    return cur->m_memberInfo.begin() + i;
                }
            }
            cur = cur->m_parent;
        }
        return 0;
    }

    hkDataWorldDict* m_world;
    InternedStringHandle m_name;
    int m_version;
    hkRefPtr<hkDataClassDict> m_parent;
    hkArrayBase<Enum*> m_enums;
    hkArrayBase<MemberInfo> m_memberInfo;
    hkArrayBase<MemberInfo> m_hiddenMemberInfo;
};

class hkDataObjectDict : public hkDataObjectImpl
{
public:
    struct MemberData
    {
        InternedString m_memberName;
        Union m_value;
    };
    typedef hkDataClassDict::MemberInfo MemberInfo;

    void clear(int oindex, hkBool32 destroyStructs = false);

    hkRefPtr<const hkDataClassDict> m_class;
    hkArrayBase<MemberData> m_memberData;
    hkBool32 m_createdDuringPatching;
};

void hkDataObjectDict::clear(int oindex, hkBool32 destroyStructs)
{
    if (const MemberInfo* minfo = m_class->getMemberInfoByName(m_memberData[oindex].m_memberName))
    {
        Union& value = m_memberData[oindex].m_value;
        value.clear(minfo->m_type, destroyStructs);
    }
}
}   // namespace ns_hkDataObjectDict_clear

// @f4 0x1417d31b0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hkDataArrayImpl_hkContainerTempAllocator_clearAndDeallocate {
struct hkMemoryAllocator
{
    virtual void v0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void Free(void *block, unsigned int bytes);
};

extern "C" char hkContainerTempAllocator_s_alloc;

struct BufferStub
{
    void *data;
    unsigned int size;
    unsigned int capacity;

    // src: reasoned name - frees the block through the shared allocator and marks the buffer unallocated.
    void hkArray_hkDataArrayImpl_hkContainerTempAllocator_clearAndDeallocate();
};

void BufferStub::hkArray_hkDataArrayImpl_hkContainerTempAllocator_clearAndDeallocate()
{
    unsigned int cap = this->capacity;
    this->size = 0;

    if ((int)cap >= 0) {
        hkMemoryAllocator *allocator = (hkMemoryAllocator *)&hkContainerTempAllocator_s_alloc;
        allocator->Free(this->data, (cap & 0x3fffffff) * 8);
        this->data = 0;
        this->capacity = 0x80000000;
        return;
    }

    this->data = 0;
    this->capacity = 0x80000000;
}
}   // namespace ns_hkArray_hkDataArrayImpl_hkContainerTempAllocator_clearAndDeallocate

// @f4 0x1417d3210  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hkDataClassDict_hkContainerHeapAllocator_clearAndDeallocate {
struct hkMemoryAllocator
{
    virtual void v0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void Free(void *block, unsigned int bytes);
};

extern "C" char hkContainerHeapAllocator_s_alloc;

struct BufferStub
{
    void *data;
    unsigned int size;
    unsigned int capacity;

    // src: reasoned name - frees the block through the shared allocator and marks the buffer unallocated.
    void hkArray_hkDataClassDict_hkContainerHeapAllocator_clearAndDeallocate();
};

void BufferStub::hkArray_hkDataClassDict_hkContainerHeapAllocator_clearAndDeallocate()
{
    unsigned int cap = this->capacity;
    this->size = 0;

    if ((int)cap >= 0) {
        hkMemoryAllocator *allocator = (hkMemoryAllocator *)&hkContainerHeapAllocator_s_alloc;
        allocator->Free(this->data, (cap & 0x3fffffff) * 8);
        this->data = 0;
        this->capacity = 0x80000000;
        return;
    }

    this->data = 0;
    this->capacity = 0x80000000;
}
}   // namespace ns_hkArray_hkDataClassDict_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x1417d3270  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hkDataObjectDict_hkContainerHeapAllocator_clearAndDeallocate {
struct hkMemoryAllocator
{
    virtual void v0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void Free(void *block, unsigned int bytes);
};

extern "C" char hkContainerHeapAllocator_s_alloc;

struct BufferStub
{
    void *data;
    unsigned int size;
    unsigned int capacity;

    // src: reasoned name - frees the block through the shared allocator and marks the buffer unallocated.
    void hkArray_hkDataObjectDict_hkContainerHeapAllocator_clearAndDeallocate();
};

void BufferStub::hkArray_hkDataObjectDict_hkContainerHeapAllocator_clearAndDeallocate()
{
    unsigned int cap = this->capacity;
    this->size = 0;

    if ((int)cap >= 0) {
        hkMemoryAllocator *allocator = (hkMemoryAllocator *)&hkContainerHeapAllocator_s_alloc;
        allocator->Free(this->data, (cap & 0x3fffffff) * 8);
        this->data = 0;
        this->capacity = 0x80000000;
        return;
    }

    this->data = 0;
    this->capacity = 0x80000000;
}
}   // namespace ns_hkArray_hkDataObjectDict_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x1417d32d0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hkDataObjectImpl_hkContainerTempAllocator_clearAndDeallocate {
struct hkMemoryAllocator
{
    virtual void v0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void Free(void *block, unsigned int bytes);
};

extern "C" char hkContainerTempAllocator_s_alloc;

struct BufferStub
{
    void *data;
    unsigned int size;
    unsigned int capacity;

    // src: reasoned name - frees the block through the shared allocator and marks the buffer unallocated.
    void hkArray_hkDataObjectImpl_hkContainerTempAllocator_clearAndDeallocate();
};

void BufferStub::hkArray_hkDataObjectImpl_hkContainerTempAllocator_clearAndDeallocate()
{
    unsigned int cap = this->capacity;
    this->size = 0;

    if ((int)cap >= 0) {
        hkMemoryAllocator *allocator = (hkMemoryAllocator *)&hkContainerTempAllocator_s_alloc;
        allocator->Free(this->data, (cap & 0x3fffffff) * 8);
        this->data = 0;
        this->capacity = 0x80000000;
        return;
    }

    this->data = 0;
    this->capacity = 0x80000000;
}
}   // namespace ns_hkArray_hkDataObjectImpl_hkContainerTempAllocator_clearAndDeallocate

// @f4 0x1417d3330  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkDataClass {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArray_clearAndDeallocate_hkDataClass(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 24);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_clearAndDeallocate_hkDataClass

// @f4 0x1417d3390  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkSerializeMultiMap_hkDataClassDict {
// The Havok container heap allocator; slot 4 frees a buffer.
struct hkMemoryAllocator {
    virtual void Slot0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void BufFree(void* buffer, int32_t bytes);
};
// The allocator instance (hkContainerHeapAllocator::s_alloc).
extern char hkContainerHeapAllocator_s_alloc[];

// A 16-byte element.
struct LocalItem {
    float v[4];
};

// hkArray<Item>: data, size, capacity (top bit = buffer not owned).
struct HavokArray {
    LocalItem* data;  // 00
    int32_t size;         // 08
    int32_t capacity;     // 0C

    void hkArray_clearAndDeallocate_hkSerializeMultiMap_hkDataClassDict();
};

// hkArray::clearAndDeallocate.
void HavokArray::hkArray_clearAndDeallocate_hkSerializeMultiMap_hkDataClassDict()
{
    size = 0;
    if (capacity >= 0)
    {
        reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc)->BufFree(data, (capacity & 0x3fffffff) * static_cast<int32_t>(sizeof(LocalItem)));
    }
    data = NULL;
    capacity = static_cast<int32_t>(0x80000000);
}
}   // namespace ns_hkArray_clearAndDeallocate_hkSerializeMultiMap_hkDataClassDict

// @f4 0x1417d33f0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkDataObjectDict {
// The Havok container heap allocator; slot 4 frees a buffer.
struct hkMemoryAllocator {
    virtual void Slot0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void BufFree(void* buffer, int32_t bytes);
};
// The allocator instance (hkContainerHeapAllocator::s_alloc).
extern char hkContainerHeapAllocator_s_alloc[];

// A 16-byte element.
struct LocalItem {
    float v[4];
};

// hkArray<Item>: data, size, capacity (top bit = buffer not owned).
struct HavokArray {
    LocalItem* data;  // 00
    int32_t size;         // 08
    int32_t capacity;     // 0C

    void hkArray_clearAndDeallocate_hkDataObjectDict();
};

// hkArray::clearAndDeallocate.
void HavokArray::hkArray_clearAndDeallocate_hkDataObjectDict()
{
    size = 0;
    if (capacity >= 0)
    {
        reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc)->BufFree(data, (capacity & 0x3fffffff) * static_cast<int32_t>(sizeof(LocalItem)));
    }
    data = NULL;
    capacity = static_cast<int32_t>(0x80000000);
}
}   // namespace ns_hkArray_clearAndDeallocate_hkDataObjectDict

// @f4 0x1417d3450  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkDataClass_MemberInfo_hkContainerTempAllocator {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerTempAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_clearAndDeallocate_hkDataClass_MemberInfo(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerTempAllocator_s_alloc[4](&hkContainerTempAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 32);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_clearAndDeallocate_hkDataClass_MemberInfo_hkContainerTempAllocator

// @f4 0x1417d34b0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:115
namespace ns_Union_clearArray {
// src: PC_PDB_2019 0x1417d34b0
// Havok/Common/Serialize/Data/Dict/hkDataObjectDict.cpp

void hkString_strFree(char* s);

namespace hkTypeManager {

enum SubType
{
	SUBTYPE_VOID = 0,
	SUBTYPE_BYTE,
	SUBTYPE_INT,
	SUBTYPE_REAL,
	SUBTYPE_VEC_4,
	SUBTYPE_VEC_8,
	SUBTYPE_VEC_12,
	SUBTYPE_VEC_16,
	SUBTYPE_OBJECT,
	SUBTYPE_STRUCT,
	SUBTYPE_CSTRING,
	SUBTYPE_CLASS,
	SUBTYPE_POINTER,
	SUBTYPE_TUPLE
};

struct Type
{
	int m_subType;
	Type* m_parent;
	void* m_extra;
};

}

struct DictRefObject
{
	void** vfptr;
	int memSizeAndFlags;
	int referenceCount;
};

static void releaseOne(DictRefObject* obj)
{
	if (!obj)
		return;
	if (--obj->referenceCount == 0)
	{
		typedef void (__fastcall *DtorFn)(DictRefObject*, int);
		(*(DtorFn*)obj->vfptr)(obj, 1);
	}
}

namespace {

class Union
{
public:
	static void clearArray(hkTypeManager::Type* typeIn, Union* u, int n, unsigned int destroyStructs);
};

// src: PC_PDB_2019 0x1417d34b0
void Union::clearArray(hkTypeManager::Type* typeIn, Union* u, int n, unsigned int destroyStructs)
{
	int subType = typeIn->m_subType;
	if ((unsigned)(subType - 8) > 1u)
	{
		switch (subType)
		{
		case 7:
			for (int i = 0; i < n; ++i)
			{
				DictRefObject* obj = *((DictRefObject**)u + i);
				*((void**)u + i) = 0;
				if (obj)
				{
					if (--obj->referenceCount == 0)
					{
						typedef void (__fastcall *DtorFn)(DictRefObject*, int);
						(*(DtorFn*)obj->vfptr)(obj, 1);
					}
				}
			}
			break;
		case 6:
		{
			for (int i = 0; i < n; ++i)
			{
				DictRefObject* obj = *((DictRefObject**)u + i);
				*((void**)u + i) = 0;
				if (obj)
				{
					if (destroyStructs)
					{
						typedef void (__fastcall *DestroyFn)(DictRefObject*);
						(*(DestroyFn*)((char*)obj->vfptr + 0xe0))(obj);
					}
					if (--obj->referenceCount == 0)
					{
						typedef void (__fastcall *DtorFn)(DictRefObject*, int);
						(*(DtorFn*)obj->vfptr)(obj, 1);
					}
				}
			}
			break;
		}
		case 5:
			for (int i = 0; i < n; ++i)
			{
				char** slot = (char**)u + i;
				hkString_strFree(*slot);
				*slot = 0;
			}
			break;
		default:
			break;
		}
	}
	else
	{
		releaseOne(*(DictRefObject**)u);
		*(void**)u = 0;
	}
}

}
}   // namespace ns_Union_clearArray

// @f4 0x1417d35e0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:2579
int StructArrayImplementation_Object_createdDuringPatching()
{
    return 0;
}

// @f4 0x1417d35f0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:779
namespace ns_hkDataObjectDict_createdDuringPatching {
// src: PC_PDB_2019 0x1417d35f0  virtual unsigned int hkDataObjectDict::createdDuringPatching() const
struct hkDataObjectDict_createdDuringPatching
{
    uint8_t pad0[0x28];   // 0x00
    int value;                // 0x28
    int get() const;
};

int hkDataObjectDict_createdDuringPatching::get() const
{
    return value;
}
}   // namespace ns_hkDataObjectDict_createdDuringPatching

// @f4 0x1417d3600  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:2478
// Does nothing (an empty override or callback).
void StructArrayImplementation_Object_destroy()
{
}

// @f4 0x1417d3610  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:811
namespace ns_hkDataObjectDict_destroy {
// src: Havok 2013.2.0 SDK, Common/Serialize/Data/Dict/hkDataObjectDict.cpp

class hkDataObjectDict;
class hkDataObjectImpl;
class hkDataClassDict;
class hkDataWorldDict;

// hkCachedHashMap.h, hkStringMap.h (declarations; the shared map names the out-of-line members)
template <typename MapOps, typename MapAlloc>
class hkCachedHashMap
{
public:
    typedef class Dummy* Iterator;

    Iterator findKey(hkUlong key) const;
    hkBool isValid(Iterator i) const;
    void insert(hkUlong key, hkUlong val);
    hkUlong getWithDefault(hkUlong key, hkUlong def) const;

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

template <typename StoredData, typename MapAlloc = hkContainerHeapAllocator>
class hkStringMap
{
public:
    void insert(const char* key, StoredData val) { m_map.insert(hkUlong(key), hkUlong(val)); }
    StoredData getWithDefault(const char* key, StoredData def) const { return (StoredData)m_map.getWithDefault(hkUlong(key), hkUlong(def)); }

private:
    hkCachedHashMap<hkStringMapOperations, MapAlloc> m_map;
};

// hkTypeManager.h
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
        hkBool isClass() const { return m_subType == SUB_TYPE_CLASS; }
        hkBool isTuple() const { return m_subType == SUB_TYPE_TUPLE; }
        hkBool isArray() const { return m_subType == SUB_TYPE_ARRAY; }
        hkBool isPointer() const { return m_subType == SUB_TYPE_POINTER; }
        hkBool isReal() const { return m_subType == SUB_TYPE_REAL; }
        Type* getParent() const { return m_parent; }
        int getTupleSize() const;
        SubType getSubType() const { return m_subType; }

        SubType m_subType;
        Type* m_parent;
        union
        {
            const char* m_name;
            int m_size;
        } m_extra;
    };
};

// hkDataObjectDeclarations.h
struct _hkDataObject_MemberHandle;
typedef const _hkDataObject_MemberHandle* hkDataObject_MemberHandle;
typedef hkTypeManager::Type* hkDataObject_Type;

class hkDataObject
{
public:
    typedef hkDataObject_Type Type;
    typedef hkDataObject_MemberHandle MemberHandle;
};

// hkDataObjectImpl.h
class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted();

    mutable hkUint16 m_memSize;
    mutable hkInt16 m_externalCount;
    mutable hkInt32 m_count;
};


class hkDataObjectImpl : public hkDataRefCounted
{
public:
    typedef hkDataObject_MemberHandle MemberHandle;
};

class hkDataWorld : public hkReferencedObject
{
};

class hkDataWorldDict : public hkDataWorld
{
public:
    class ObjectTracker;

    ObjectTracker* m_tracker;
    hkMemoryAllocator* m_allocator;
};

namespace
{
    struct InternedString
    {
        InternedString() : m_cachedString(0) {}
        explicit InternedString(const char* s) : m_cachedString(s) {}
        inline hkBool32 operator==(const InternedString& o) const { return m_cachedString == o.m_cachedString; }
        const char* m_cachedString;
    };

    class InternedStringRefCounted : public hkReferencedObject
    {
    public:
        const char* m_cachedString;
    };

    struct InternedStringHandle
    {
        hkRefPtr<InternedStringRefCounted> m_cached;
    };

    union Union
    {
        hkInt64 i;
        void* p;
        hkReal r;
        char* s;
        hkDataObjectImpl* o;
        hkDataArrayImpl* a;

        void clear(hkDataObject::Type typeIn, hkBool32 destroyStructs = false);
    };
}

// `anonymous namespace'::Union::clearArray (Union::clear's one-element call). Its name in the shared map carries the
// game's anonymous-namespace hash, which no compile of ours reproduces: called through its placeholder, declared with
// external linkage and not defined.
void Union_clearArray(hkTypeManager::Type* typeIn, Union* u, int n, hkBool32 destroyStructs);

inline void Union::clear(hkDataObject::Type typeIn, hkBool32 destroyStructs)
{
    Union_clearArray(typeIn, this, 1, destroyStructs);
}


class hkDataClassDict : public hkDataClassImpl
{
public:
    struct MemberInfo
    {
        InternedString m_name;
        Union m_default;
        hkDataObject::Type m_type;
        const void* m_valuePtr;
    };

    struct Enum;

    hkDataWorldDict* m_world;
    InternedStringHandle m_name;
    int m_version;
    hkRefPtr<hkDataClassDict> m_parent;
    hkArrayBase<Enum*> m_enums;
    hkArrayBase<MemberInfo> m_memberInfo;
    hkArrayBase<MemberInfo> m_hiddenMemberInfo;

    inline InternedString intern(const char* in) const;

    const MemberInfo* getMemberInfoByName(InternedString name) const
    {
        const hkDataClassDict* cur = this;
        while (cur)
        {
            for (int i = 0; i < cur->m_memberInfo.getSize(); ++i)
            {
                if (cur->m_memberInfo[i].m_name == name)
                {
                    return cur->m_memberInfo.begin() + i;
                }
            }
            cur = cur->m_parent;
        }
        return 0;
    }

    virtual int getDeclaredMemberIndexByName(const char* nameIn) const;
};

class hkDataWorldDict::ObjectTracker
{
public:
    inline InternedString intern(const char*);

private:
    hkMemoryAllocator* m_allocator;
    hkStringMap<hkDataClassDict*> m_classes;
    char m_pad[0x78 - 0x20];
    hkStringMap<char*> m_interns;
};

// hkString::strDup (the shared map has no name at this address).
char* hkString_strDup(const char* s);

inline InternedString hkDataWorldDict::ObjectTracker::intern(const char* sin)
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

inline InternedString hkDataClassDict::intern(const char* in) const
{
    return m_world->m_tracker->intern(in);
}

class hkDataObject_Value
{
public:
    hkDataObjectImpl* m_impl;
    hkDataObject_MemberHandle m_handle;
};

class hkDataObjectDict : public hkDataObjectImpl
{
public:
    inline hkMemoryAllocator& getAllocator() { return *m_class->m_world->m_allocator; }

    struct MemberData
    {
        InternedString m_memberName;
        Union m_value;
    };
    typedef hkDataClassDict::MemberInfo MemberInfo;

    hkRefPtr<const hkDataClassDict> m_class;
    hkArrayBase<MemberData> m_memberData;
    hkBool32 m_createdDuringPatching;

    struct MemberAccess
    {
        MemberAccess(const MemberInfo* m, int i) : info(m), index(i) {}
        const MemberInfo* info;
        int index;
    };

    virtual void destroy();

    void clear(int oindex, hkBool32 destroyStructs = false)
    {
        if (const MemberInfo* minfo = m_class->getMemberInfoByName(m_memberData[oindex].m_memberName))
        {
            Union& value = m_memberData[oindex].m_value;
            value.clear(minfo->m_type, destroyStructs);
        }
    }

    MemberAccess _readAccess(MemberHandle handle, hkTypeManager::SubType subType);
    MemberAccess _writeAccess(MemberHandle handle, hkTypeManager::SubType subType);
};

void hkDataObjectDict::destroy()
{
    for (int i = 0; i < m_memberData.getSize(); ++i)
    {
        clear(i, true);
    }
    m_memberData._clearAndDeallocate(getAllocator());
}
}   // namespace ns_hkDataObjectDict_destroy

// @f4 0x1417d3700  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:2585
// Does nothing (an empty override or callback).
void StructArrayImplementation_Object_destroyMember()
{
}

// @f4 0x1417d3710  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1273
namespace ns_hkDataObjectDict_destroyMember {
struct Container;

struct ObjectTracker
{
    uint64_t unk00;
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
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint8_t unk78;
};

struct hkDataWorldDict
{
    uint64_t unk00;
    uint64_t unk08;
    ObjectTracker* m_tracker;
};

struct hkDataClassDict
{
    uint64_t unk00;
    uint64_t unk08;
    hkDataWorldDict* m_world;
};

struct hkDataObjectDict
{
    uint64_t unk00;
    uint64_t unk08;
    hkDataClassDict* m_class;
};
void* hkCachedHashMap_getWithDefault_hkContainerHeapAllocator(Container*,void*,void*);
void* hkString_strDup(void* key);
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert(Container*,void*,void*);
void hkDataObjectDict_removeMember(hkDataObjectDict* self, void* entry, bool flag);

void hkDataObjectDict_destroyMember(hkDataObjectDict* self, void* name)
{
    ObjectTracker* inner = self->m_class->m_world->m_tracker;
    void* entry;

    if (name != 0)
    {
        entry = hkCachedHashMap_getWithDefault_hkContainerHeapAllocator((Container*)&inner->unk78, name, (void*)0);
        if (entry == 0)
        {
            void* created = hkString_strDup(name);
            entry = created;
            hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert((Container*)&inner->unk78, created, created);
        }
    }
    else
    {
        entry = 0;
    }

    hkDataObjectDict_removeMember(self, entry, true);
}
}   // namespace ns_hkDataObjectDict_destroyMember

// @f4 0x1417d37b0  Havok/common/base/container/array/hkarray.h:352
namespace ns_hkArray_hkDataArrayImpl_hkContainerTempAllocator_expandBy {
// src: Havok (hkArray<T>::expandBy -> hkArrayBase<T>::_expandBy for a 8-byte element): grows the array by n elements (reserving
// max(new size, twice the capacity) through hkArrayUtil::_reserve when needed) and returns the first new element.

class hkMemoryAllocator;


struct Element
{
    char data[0x8];
};

// src: Havok (hkArrayBase<T>)
template <class T>
class LocalHkArrayBase
{
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    T* _expandBy(hkMemoryAllocator& alloc, int n);

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

// src: Havok (hkArrayUtil::_reserve)
hkResult hkArrayUtil_reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);

template <class T>
T* LocalHkArrayBase<T>::_expandBy(hkMemoryAllocator& alloc, int n)
{
    int oldSize = m_size;
    int newSize = oldSize + n;
    if (getCapacity() < newSize) {
        int capacity2 = 2 * getCapacity();
        int newCapacity = (newSize < capacity2) ? capacity2 : newSize;
        hkArrayUtil_reserve(alloc, this, newCapacity, sizeof(T));
    }
    m_size += n;
    return m_data + oldSize;
}

extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc

// src: Havok (hkArray<T, hkContainerHeapAllocator>::expandBy)
template <class T>
class LocalHkArray : public LocalHkArrayBase<T>
{
public:
    T* expandBy(int n) { return this->_expandBy(hkContainerTempAllocator_s_alloc, n); }
};

template class LocalHkArray<Element>;
}   // namespace ns_hkArray_hkDataArrayImpl_hkContainerTempAllocator_expandBy

// @f4 0x1417d3820  Havok/common/base/container/array/hkarray.h:351
namespace ns_hkArray_expandOne_hkDataClassDict_hkPointerMap {
struct Entry
{
    uint8_t data[0x10];
};

struct Array
{
    Entry* entries;
    int32_t count;
    int32_t capacity;
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];

void hkArrayUtil_reserveMore(void* source, Array* array, int entrySize);

Entry* hkArray_expandOne_hkDataClassDict_hkPointerMap(Array* array)
{
    if (array->count == (array->capacity & 0x3fffffff))
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, array, sizeof(Entry));
    return array->entries + array->count++;
}
}   // namespace ns_hkArray_expandOne_hkDataClassDict_hkPointerMap

// @f4 0x1417d3870  Havok/common/base/container/array/hkarray.h:351
namespace ns_hkArray_expandOne_hkDataObjectDict {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];
extern "C" void hkArrayUtil_reserveMore(const void** alloc, void* arr, int elemSize);
struct Elem16 { uint64_t a, b; };
struct hkArray16 { Elem16* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
Elem16* hkArray_expandOne_hkDataObjectDict(hkArray16* self) {
    if (self->m_size == (self->m_capacityAndFlags & 0x3fffffff)) {
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, self, (int)sizeof(Elem16));
    }
    return &self->m_data[self->m_size++];
}
}   // namespace ns_hkArray_expandOne_hkDataObjectDict

// @f4 0x1417d38f0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:2932
extern unsigned char hkContainerTempAllocator_s_alloc[];
void hkArrayUtil_reserve(__int64, __int64, __int64, int, int);
__int64 hkCachedHashMap_getIterator_hkContainerHeapAllocator(__int64);
__int64 hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_getNext(__int64, __int64);
__int64 hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_getValue(__int64, __int64);
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_isValid(__int64, __int64, __int64);

void hkDataWorldDict_ObjectTracker_findTrackedClasses(__int64 self, __int64 classesOut)
{
    unsigned char valid;
    unsigned int cap = *(unsigned int*)(classesOut + 12) & (unsigned int)0x3fffffff;
    unsigned int rsrv = *(unsigned int*)(self + 16);
    if ((int)cap < (int)rsrv) {
        unsigned int doubled = cap + cap;
        if ((int)rsrv < (int)doubled) {
            rsrv = doubled;
        }
        hkArrayUtil_reserve((__int64)&valid, (__int64)hkContainerTempAllocator_s_alloc, classesOut, (int)rsrv, 8);
    }
    __int64 map = self + 8;
    __int64 iter = hkCachedHashMap_getIterator_hkContainerHeapAllocator(map);
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_isValid(map, (__int64)&valid, iter);
    if (valid != 0) {
        do {
            __int64 value = hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_getValue(map, iter);
            __int64* data = *(__int64**)classesOut;
            int index = *(int*)(classesOut + 8);
            data[index] = value;
            ++*(int*)(classesOut + 8);
            iter = hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_getNext(map, iter);
            hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_isValid(map, (__int64)&valid, iter);
        } while (valid != 0);
    }
    return;
}

// @f4 0x1417d39b0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:2942
namespace ns_hkDataWorldDict_ObjectTracker_findTrackedObjectsByBase {
// src: Havok 2013.2.0 SDK, Common/Serialize/Data/Dict/hkDataObjectDict.cpp

class hkDataArrayImpl;
class hkDataClassDict;
class hkDataWorldDict;

// hkCachedHashMap.h, hkStringMap.h (declarations; the shared map names the out-of-line members)
template <typename MapOps, typename MapAlloc>
class hkCachedHashMap
{
public:
    typedef class Dummy* Iterator;

    Iterator findKey(hkUlong key) const;
    hkBool isValid(Iterator i) const;
    void insert(hkUlong key, hkUlong val);
    hkUlong getWithDefault(hkUlong key, hkUlong def) const;
    hkResult remove(hkUlong key);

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

template <typename StoredData, typename MapAlloc = hkContainerHeapAllocator>
class hkStringMap
{
public:
    void insert(const char* key, StoredData val) { m_map.insert(hkUlong(key), hkUlong(val)); }
    hkResult remove(const char* key) { return m_map.remove(hkUlong(key)); }
    StoredData getWithDefault(const char* key, StoredData def) const { return (StoredData)m_map.getWithDefault(hkUlong(key), hkUlong(def)); }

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

    int getFirstIndex(KeyType k) const;
    const ItemType& getValue(int i) const { return m_valueChain[i].value; }
    int getNextIndex(int i) const { return m_valueChain[i].next; }
    hkBool32 insert(KeyType k, const ItemType& v);

    hkArray<Value> m_valueChain;
    IndexMapType m_indexMap;
    int m_freeChainStart;
};

// hkTypeManager.h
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
        hkBool isClass() const { return m_subType == SUB_TYPE_CLASS; }
        hkBool isTuple() const { return m_subType == SUB_TYPE_TUPLE; }
        hkBool isArray() const { return m_subType == SUB_TYPE_ARRAY; }
        hkBool isPointer() const { return m_subType == SUB_TYPE_POINTER; }
        hkBool isReal() const { return m_subType == SUB_TYPE_REAL; }
        Type* getParent() const { return m_parent; }
        int getTupleSize() const;
        SubType getSubType() const { return m_subType; }

        SubType m_subType;
        Type* m_parent;
        union
        {
            const char* m_name;
            int m_size;
        } m_extra;
    };
};

// hkDataObjectDeclarations.h
struct _hkDataObject_MemberHandle;
typedef const _hkDataObject_MemberHandle* hkDataObject_MemberHandle;
typedef hkTypeManager::Type* hkDataObject_Type;


class hkDataObject
{
public:
    typedef hkDataObject_Value Value;
    typedef hkDataObject_Type Type;
    typedef hkDataObject_MemberHandle MemberHandle;
};





class hkDataWorldDict : public hkDataWorld
{
public:
    class ObjectTracker;

    ObjectTracker* m_tracker;
    hkMemoryAllocator* m_allocator;
};

namespace
{
    struct InternedString
    {
        InternedString() : m_cachedString(0) {}
        explicit InternedString(const char* s) : m_cachedString(s) {}
        inline hkBool32 operator==(const InternedString& o) const { return m_cachedString == o.m_cachedString; }
        inline const char* getString() const { return m_cachedString; }
        const char* m_cachedString;
    };

    class InternedStringRefCounted : public hkReferencedObject
    {
    public:
        const char* m_cachedString;
    };

    struct InternedStringHandle
    {
        hkRefPtr<InternedStringRefCounted> m_cached;
    };

    union Union
    {
        hkInt64 i;
        void* p;
        hkReal r;
        char* s;
        hkDataObjectImpl* o;
        hkDataArrayImpl* a;

        void clear(hkDataObject::Type typeIn, hkBool32 destroyStructs = false);
    };
}

// `anonymous namespace'::Union::clearArray (Union::clear's one-element call). Its name in the shared map carries the
// game's anonymous-namespace hash, which no compile of ours reproduces: called through its placeholder, declared with
// external linkage and not defined.
void Union_clearArray(hkTypeManager::Type* typeIn, Union* u, int n, hkBool32 destroyStructs);

inline void Union::clear(hkDataObject::Type typeIn, hkBool32 destroyStructs)
{
    Union_clearArray(typeIn, this, 1, destroyStructs);
}

class hkDataArrayImpl : public hkDataRefCounted
{
public:
    typedef hkDataObject_Type Type;

    virtual Type getType() const = 0;
    virtual void clear() = 0;
    virtual void reserve(int n) = 0;
    virtual void setSize(int size) = 0;
    virtual int getSize() const = 0;
    virtual const hkDataClassImpl* getClass() const = 0;
    virtual hkDataWorld* getWorld() const = 0;
    virtual hkResult asStridedBasicArray(hkStridedBasicArray& arrOut) = 0;
    virtual int getUnderlyingIntegerSize() const { return 0; }
    virtual hkDataArrayImpl* swizzleObjectMember(const char* name) const { return 0; }
    virtual const hkReal* asVec(int index) const { return 0; }
    virtual void setVec(int index, const hkReal* val) {}
    virtual const char* asString(int index) const { return 0; }
    virtual void setString(int index, const char* val) {}
    virtual hkReal asReal(int index) const { return (hkReal)0; }
    virtual void setReal(int index, hkReal val) {}
    virtual int asInt(int index) const { return 0; }
    virtual void setInt(int index, int val) {}
    virtual hkInt64 asInt64(int index) const { return 0; }
    virtual void setInt64(int index, hkInt64 val) {}
    virtual hkDataObjectImpl* asObject(int index) const { return 0; }
};


class hkDataClassDict : public hkDataClassImpl
{
public:
    struct MemberInfo
    {
        InternedString m_name;
        Union m_default;
        hkDataObject::Type m_type;
        const void* m_valuePtr;
    };

    struct Enum;

    hkDataWorldDict* m_world;
    InternedStringHandle m_name;
    int m_version;
    hkRefPtr<hkDataClassDict> m_parent;
    hkArrayBase<Enum*> m_enums;
    hkArrayBase<MemberInfo> m_memberInfo;
    hkArrayBase<MemberInfo> m_hiddenMemberInfo;

    inline InternedString intern(const char* in) const;

    const MemberInfo* getMemberInfoByName(InternedString name) const
    {
        const hkDataClassDict* cur = this;
        while (cur)
        {
            for (int i = 0; i < cur->m_memberInfo.getSize(); ++i)
            {
                if (cur->m_memberInfo[i].m_name == name)
                {
                    return cur->m_memberInfo.begin() + i;
                }
            }
            cur = cur->m_parent;
        }
        return 0;
    }

    virtual int getDeclaredMemberIndexByName(const char* nameIn) const;
};

class hkDataWorldDict::ObjectTracker
{
public:
    typedef hkSerializeMultiMap<hkDataClassDict*, hkDataObjectDict*> ObjectsFromClassMap;
    typedef hkSerializeMultiMap<hkDataClassDict*, hkDataClassDict*> DerivedClassFromParentMap;

    inline hkDataClassDict* findTrackedClass(const char* name) const
    {
        return name ? m_classes.getWithDefault(name, 0) : 0;
    }
    void retrackRenamedClass(const char* oldName, const char* newName);
    inline InternedString intern(const char*);
    void findTrackedObjectsByBase(const char* className, hkBool32 baseClass, hkBool32 addStructs, hkArray<hkDataObjectImpl*>::Temp& objectsOut) const;

private:
    inline void replaceClassNameInInternHandle(const char* oldName, const char* newName);

    hkMemoryAllocator* m_allocator;
    hkStringMap<hkDataClassDict*> m_classes;
    DerivedClassFromParentMap m_derivedFromParent;
    hkDataObjectDict* m_topLevelObject;
    ObjectsFromClassMap m_objectsFromClass;
    hkStringMap<char*> m_interns;
    hkStringMap<InternedStringRefCounted*> m_internedClassNames;

    typedef hkPointerMap<hkDataArrayImpl*, int> ArrayMap;
    typedef hkPointerMap<hkDataClassDict*, ArrayMap*> ClassToArraysMap;

    ClassToArraysMap m_arraysFromClass;
};

// hkString::strDup (the shared map has no name at this address).
char* hkString_strDup(const char* s);

inline InternedString hkDataWorldDict::ObjectTracker::intern(const char* sin)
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

inline InternedString hkDataClassDict::intern(const char* in) const
{
    return m_world->m_tracker->intern(in);
}

inline void hkDataWorldDict::ObjectTracker::replaceClassNameInInternHandle(const char* oldName, const char* newName)
{
    if (oldName != newName)
    {
        InternedStringRefCounted* interned = m_internedClassNames.getWithDefault(oldName, 0);
        m_internedClassNames.remove(oldName);
        interned->m_cachedString = newName;
        m_internedClassNames.insert(newName, interned);
    }
}

// hkSerializeMultiMap<hkDataClassDict*, hkDataClassDict*>::getFirstIndex and
// hkSerializeMultiMap<hkDataClassDict*, hkDataObjectDict*>::getFirstIndex (the shared map has no name at these addresses).
int hkSerializeMultiMap_getFirstIndex_hkDataClassDict_hkPointerMap(const hkDataWorldDict::ObjectTracker::DerivedClassFromParentMap* map, hkDataClassDict* k);
int hkSerializeMultiMap_getFirstIndex_hkDataObjectDict(const hkDataWorldDict::ObjectTracker::ObjectsFromClassMap* map, hkDataClassDict* k);

void hkDataWorldDict::ObjectTracker::findTrackedObjectsByBase(const char* className, hkBool32 baseClass, hkBool32 addStructs, hkArray<hkDataObjectImpl*>::Temp& objectsOut) const
{
    hkDataClassDict* c = findTrackedClass(className);
    if (c)
    {
        for (int i = hkSerializeMultiMap_getFirstIndex_hkDataObjectDict(&m_objectsFromClass, c); i != -1; i = m_objectsFromClass.getNextIndex(i))
        {
            objectsOut.pushBack(m_objectsFromClass.getValue(i));
        }
        if (addStructs)
        {
            ArrayMap* map = m_arraysFromClass.getWithDefault(c, 0);
            if (map && map->getSize() > 0)
            {
                ArrayMap::Iterator iter = map->getIterator();
                for (; map->isValid(iter); iter = map->getNext(iter))
                {
                    hkDataArrayImpl* a = map->getKey(iter);

                    for (int j = 0; j < a->getSize(); ++j)
                    {
                        objectsOut.pushBack(a->asObject(j));
                    }
                }
            }
        }
        if (baseClass)
        {
            for (int i = hkSerializeMultiMap_getFirstIndex_hkDataClassDict_hkPointerMap(&m_derivedFromParent, c); i != -1; i = m_derivedFromParent.getNextIndex(i))
            {
                findTrackedObjectsByBase(m_derivedFromParent.getValue(i)->getName(), baseClass, addStructs, objectsOut);
            }
        }
    }
}
}   // namespace ns_hkDataWorldDict_ObjectTracker_findTrackedObjectsByBase

// @f4 0x1417d3c30  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:2470
void StructArrayImplementation_Object_getAllMemberHandles(int64_t self,int64_t *handles)

{

  int64_t value1;

  int64_t value2;

  int64_t index;

  int64_t value4;

  int64_t value5;

  value1 = *handles + (int64_t)(int)handles[1] * 8;

  for (value2 = *(int64_t *)(*(int64_t *)(self + 0x10) + 0x20); value2 != 0;

      value2 = *(int64_t *)(value2 + 0x28)) {

    value5 = (int64_t)*(int *)(value2 + 0x48);

    value4 = *(int64_t *)(value2 + 0x40);

    value1 = value1 + value5 * -8;

    index = 0;

    if (0 < value5) {

      do {

        *(int64_t *)(value1 + index * 8) = value4;

        index = index + 1;

        value4 = value4 + 0x20;

      } while (index < value5);

    }

  }

  return;

}

// @f4 0x1417d3c90  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:797
void hkDataObjectDict_getAllMemberHandles(int64_t self,int64_t *handles)
{
  int64_t value1;
  int64_t value2;
  int64_t index;
  int64_t value4;
  int64_t value5;

  value1 = *handles + (int64_t)(int)handles[1] * 8;
  for (value2 = *(int64_t *)&((fields::hkDataObjectDict *)self)->m_class_m_pntr; value2 != 0; value2 = *(int64_t *)(value2 + 0x28)) {
    value5 = (int64_t)*(int *)(value2 + 0x48);
    value4 = *(int64_t *)(value2 + 0x40);
    value1 = value1 + value5 * -8;
    index = 0;
    if (0 < value5) {
      do {
        *(int64_t *)(value1 + index * 8) = value4;
        index = index + 1;
        value4 = value4 + 0x20;
      } while (index < value5);
    }
  }
  return;
}

// @f4 0x1417d3cf0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:554
namespace ns_hkDataClassDict_getAllMemberInfo {
struct Record
{
    uint64_t unk00;
    void* owner;
    uint64_t unk10;
    uint64_t unk18;
};

struct hkDataClassDict
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_world;
    uint64_t m_name;
    uint64_t unk20;
    hkDataClassDict* m_parent;
    uint64_t m_enums_m_data;
    uint64_t unk38;
    Record* m_memberInfo_m_data;
    int32_t m_memberInfo_m_size;
};

struct Context
{
    Record* records;
    int32_t index;
};

void hkDataClassDict_getAllMemberInfo(hkDataClassDict* head, Context* infos)
{
    Record* dest = infos->records + infos->index;
    hkDataClassDict* current = head;
    while (current != 0)
    {
        int32_t count = current->m_memberInfo_m_size;
        Record* source = current->m_memberInfo_m_data;
        dest -= count;
        for (int32_t i = 0; i < count; ++i)
        {
            dest[i].unk00 = source[i].unk00;
            dest[i].owner = head;
            dest[i].unk10 = source[i].unk10;
            dest[i].unk18 = source[i].unk18;
        }
        current = current->m_parent;
    }
}
}   // namespace ns_hkDataClassDict_getAllMemberInfo

// @f4 0x1417d3d80  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1290
// src: reasoned - chained pointer 0x20 -> 0x18
void* BasicArrayImplementation_unsigned_char_getAllocator(void* self)
{
    void* inner = *(void**)((char*)self + 0x20);
    return *(void**)((char*)inner + 0x18);
}

// @f4 0x1417d3d90  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1290

struct Self {
    uint8_t unk00[0x20];
    hkDataWorldDict *inner;   // 0x20
};

void *BasicArrayImplementation_float_getAllocator(Self *self)
{
    return self->inner->m_allocator;
}

// @f4 0x1417d3da0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1290
namespace ns_BasicArrayImplementation_char_getAllocator {
// BasicArrayImplementation_char_getAllocator: returns the pointer at +0x18 of the object held at +0x20.
// src: reasoned (name unknown)

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    hkDataWorldDict* inner;  // 20

    void* BasicArrayImplementation_char_getAllocator();
};

void* Object::BasicArrayImplementation_char_getAllocator()
{
    return inner->m_allocator;
}
}   // namespace ns_BasicArrayImplementation_char_getAllocator

// @f4 0x1417d3db0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1290
namespace ns_BasicArrayImplementation_hkDataArrayImpl_getAllocator {
// BasicArrayImplementation_hkDataArrayImpl_getAllocator: returns the pointer at +0x18 of the object held at +0x20.
// src: reasoned (name unknown)

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    hkDataWorldDict* inner;  // 20

    void* BasicArrayImplementation_hkDataArrayImpl_getAllocator();
};

void* Object::BasicArrayImplementation_hkDataArrayImpl_getAllocator()
{
    return inner->m_allocator;
}
}   // namespace ns_BasicArrayImplementation_hkDataArrayImpl_getAllocator

// @f4 0x1417d3dc0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1290
namespace ns_BasicArrayImplementation_hkDataObjectImpl_getAllocator {
// BasicArrayImplementation_hkDataObjectImpl_getAllocator: returns the pointer at +0x18 of the object held at +0x20.
// src: reasoned (name unknown)

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    hkDataWorldDict* inner;  // 20

    void* BasicArrayImplementation_hkDataObjectImpl_getAllocator();
};

void* Object::BasicArrayImplementation_hkDataObjectImpl_getAllocator()
{
    return inner->m_allocator;
}
}   // namespace ns_BasicArrayImplementation_hkDataObjectImpl_getAllocator

// @f4 0x1417d3dd0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:2204
namespace ns_StructArrayImplementation_getAllocator {
// StructArrayImplementation_getAllocator: returns the pointer at +0x18 of the object held at +0x38.
// src: reasoned (name unknown)
struct hkDataWorldDict {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t m_tracker;  // 10
    hkMemoryAllocator*    value;  // 18
};

struct StructArrayImplementation {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t m_memberData_m_data;  // 10
    uint64_t unk18;  // 18
    uint64_t m_class;  // 20
    uint64_t m_type;  // 28
    uint64_t unk30;  // 30
    hkDataWorldDict* m_world;  // 38

    void* StructArrayImplementation_getAllocator();
};

void* StructArrayImplementation::StructArrayImplementation_getAllocator()
{
    return m_world->value;
}
}   // namespace ns_StructArrayImplementation_getAllocator

// @f4 0x1417d3de0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1985
namespace ns_VecArrayImplementation_getAllocator {
// VecArrayImplementation_getAllocator: returns the pointer at +0x18 of the object held at +0x20.
// src: reasoned (name unknown)
struct hkDataWorldDict {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t m_tracker;  // 10
    hkMemoryAllocator*    value;  // 18
};

struct VecArrayImplementation {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t m_data_m_data;  // 10
    uint64_t unk18;  // 18
    hkDataWorldDict* m_world;  // 20

    void* VecArrayImplementation_getAllocator();
};

void* VecArrayImplementation::VecArrayImplementation_getAllocator()
{
    return m_world->value;
}
}   // namespace ns_VecArrayImplementation_getAllocator

// @f4 0x1417d3df0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:354
namespace ns_hkDataClassDict_getAllocator {
// hkDataClassDict_getAllocator: returns the pointer at +0x18 of the object held at +0x10.
// src: reasoned (name unknown)
struct hkDataWorldDict {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t m_tracker;  // 10
    hkMemoryAllocator*    value;  // 18
};

struct hkDataClassDict {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    hkDataWorldDict* m_world;  // 10

    void* hkDataClassDict_getAllocator();
};

void* hkDataClassDict::hkDataClassDict_getAllocator()
{
    return m_world->value;
}
}   // namespace ns_hkDataClassDict_getAllocator

// @f4 0x1417d3e00  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:733
// src: REASONED follows the stored pointers and returns the final field.
uint64_t ReadNestedQwordAt10And10And18(const void* const* fields) {
    const void* const* level1 = static_cast<const void* const*>(fields[2]);
    const uint64_t* level2 = static_cast<const uint64_t*>(level1[2]);
    return level2[3];
}

// @f4 0x1417d3e10  Havok/common/base/container/array/hkarray.inl:47
namespace ns_hkArrayBase_hkDataClassDict_Enum_getCapacity {
struct Object {
    uint8_t pad0[0xc];
    uint32_t field;
};

uint32_t hkArrayBase_hkDataClassDict_Enum_getCapacity(Object* obj)
{
    return obj->field & 0x3fffffff;
}
}   // namespace ns_hkArrayBase_hkDataClassDict_Enum_getCapacity

// @f4 0x1417d3e20  Havok/common/base/container/array/hkarray.inl:47
namespace ns_hkArrayBase_hkDataArrayImpl_getCapacity {
struct Object {
    uint8_t pad0[0xc];
    uint32_t field;
};

uint32_t hkArrayBase_hkDataArrayImpl_getCapacity(Object* obj)
{
    return obj->field & 0x3fffffff;
}
}   // namespace ns_hkArrayBase_hkDataArrayImpl_getCapacity

// @f4 0x1417d3e30  Havok/common/base/container/array/hkarray.inl:47
namespace ns_hkArrayBase_hkDataClassDict_getCapacity {
struct Object {
    uint8_t pad0[0xc];
    uint32_t field;
};

uint32_t hkArrayBase_hkDataClassDict_getCapacity(Object* obj)
{
    return obj->field & 0x3fffffff;
}
}   // namespace ns_hkArrayBase_hkDataClassDict_getCapacity

// @f4 0x1417d3e40  Havok/common/base/container/array/hkarray.inl:47
namespace ns_hkArrayBase_hkDataObjectDict_getCapacity {
struct Object {
    uint8_t pad0[0xc];
    uint32_t field;
};

uint32_t hkArrayBase_hkDataObjectDict_getCapacity(Object* obj)
{
    return obj->field & 0x3fffffff;
}
}   // namespace ns_hkArrayBase_hkDataObjectDict_getCapacity

// @f4 0x1417d3e50  Havok/common/base/container/array/hkarray.inl:47
namespace ns_hkArrayBase_hkDataObjectImpl_getCapacity {
struct Object {
    uint8_t pad0[0xc];
    uint32_t field;
};

uint32_t hkArrayBase_hkDataObjectImpl_getCapacity(Object* obj)
{
    return obj->field & 0x3fffffff;
}
}   // namespace ns_hkArrayBase_hkDataObjectImpl_getCapacity

// @f4 0x1417d3e60  Havok/common/base/container/array/hkarray.inl:47
namespace ns_hkArrayBase_hkDataClassDict_Enum_Item_getCapacity {
struct Object {
    uint8_t pad0[0xc];
    uint32_t field;
};

uint32_t hkArrayBase_hkDataClassDict_Enum_Item_getCapacity(Object* obj)
{
    return obj->field & 0x3fffffff;
}
}   // namespace ns_hkArrayBase_hkDataClassDict_Enum_Item_getCapacity

// @f4 0x1417d3e70  Havok/common/base/container/array/hkarray.inl:47
namespace ns_hkArrayBase_hkDataClass_Cinfo_Member_getCapacity {
struct Object {
    uint8_t pad0[0xc];
    uint32_t field;
};

uint32_t hkArrayBase_hkDataClass_Cinfo_Member_getCapacity(Object* obj)
{
    return obj->field & 0x3fffffff;
}
}   // namespace ns_hkArrayBase_hkDataClass_Cinfo_Member_getCapacity

// @f4 0x1417d3e80  Havok/common/base/container/array/hkarray.inl:47
namespace ns_hkArrayBase_StructArrayImplementation_MemberData_getCapacity {
struct Object {
    uint8_t pad0[0xc];
    uint32_t field;
};

uint32_t hkArrayBase_StructArrayImplementation_MemberData_getCapacity(Object* obj)
{
    return obj->field & 0x3fffffff;
}
}   // namespace ns_hkArrayBase_StructArrayImplementation_MemberData_getCapacity

// @f4 0x1417d3e90  Havok/common/base/container/array/hkarray.inl:47
namespace ns_hkArrayBase_hkDataObjectDict_MemberData_getCapacity {
struct Object {
    uint8_t pad0[0xc];
    uint32_t field;
};

uint32_t hkArrayBase_hkDataObjectDict_MemberData_getCapacity(Object* obj)
{
    return obj->field & 0x3fffffff;
}
}   // namespace ns_hkArrayBase_hkDataObjectDict_MemberData_getCapacity

// @f4 0x1417d3ea0  Havok/common/base/container/array/hkarray.inl:47
namespace ns_hkArrayBase_hkDataClassDict_MemberInfo_getCapacity {
struct Object {
    uint8_t pad0[0xc];
    uint32_t field;
};

uint32_t hkArrayBase_hkDataClassDict_MemberInfo_getCapacity(Object* obj)
{
    return obj->field & 0x3fffffff;
}
}   // namespace ns_hkArrayBase_hkDataClassDict_MemberInfo_getCapacity

// @f4 0x1417d3eb0  Havok/common/base/container/array/hkarray.inl:47
namespace ns_hkArrayBase_getCapacity_hkDataObjectDict_2 {
struct Object {
    uint8_t pad0[0xc];
    uint32_t field;
};

uint32_t hkArrayBase_getCapacity_hkDataObjectDict_2(Object* obj)
{
    return obj->field & 0x3fffffff;
}
}   // namespace ns_hkArrayBase_getCapacity_hkDataObjectDict_2

// @f4 0x1417d3ec0  Havok/common/base/container/array/hkarray.inl:47
namespace ns_hkArrayBase_getCapacity_hkDataObjectDict {
struct Object {
    uint8_t pad0[0xc];
    uint32_t field;
};

uint32_t hkArrayBase_getCapacity_hkDataObjectDict(Object* obj)
{
    return obj->field & 0x3fffffff;
}
}   // namespace ns_hkArrayBase_getCapacity_hkDataObjectDict

// @f4 0x1417d3ed0  Havok/common/base/container/array/hkarray.inl:47
namespace ns_hkArrayBase_hkDataClass_MemberInfo_getCapacity {
struct Object {
    uint8_t pad0[0xc];
    uint32_t field;
};

uint32_t hkArrayBase_hkDataClass_MemberInfo_getCapacity(Object* obj)
{
    return obj->field & 0x3fffffff;
}
}   // namespace ns_hkArrayBase_hkDataClass_MemberInfo_getCapacity

// @f4 0x1417d3ee0  Havok/common/base/container/array/hkarray.inl:47
namespace ns_hkArrayBase_int64_getCapacity {
struct Object {
    uint8_t pad0[0xc];
    uint32_t field;
};

uint32_t hkArrayBase_int64_getCapacity(Object* obj)
{
    return obj->field & 0x3fffffff;
}
}   // namespace ns_hkArrayBase_int64_getCapacity

// @f4 0x1417d3ef0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1302
class ByteArrayImplementation;

int BasicArrayImplementation_unsigned_char_getClass(const ByteArrayImplementation*)
{
    return 0;
}

// @f4 0x1417d3f00  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1302
class RealArrayImplementation;

int BasicArrayImplementation_float_getClass(const RealArrayImplementation*)
{
    return 0;
}

// @f4 0x1417d3f10  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1302
class CstringArrayImplementation;

int BasicArrayImplementation_char_getClass(const CstringArrayImplementation*)
{
    return 0;
}

// @f4 0x1417d3f20  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1302
class ArrayArrayImplementation;

int BasicArrayImplementation_hkDataArrayImpl_getClass(const ArrayArrayImplementation*)
{
    return 0;
}

// @f4 0x1417d3f30  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1302
class PointerArrayImplementation;

int BasicArrayImplementation_hkDataObjectImpl_getClass(const PointerArrayImplementation*)
{
    return 0;
}

// @f4 0x1417d3f40  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1809
namespace ns_ArrayOfTuplesImplementation_getClass {
// Tuple metadata returned by the slot-1 accessor.  src: RTTI
struct TupleHeader {
    uint32_t elementCount;   // 6 selects the handled case
};

// Explicit callback table; the accept entry lives at offset 0x50.  src: RTTI
struct CallbackTable {
    void* slot00;
    void* slot01;
    void* slot02;
    void* slot03;
    void* slot04;
    void* slot05;
    void* slot06;
    void* slot07;
    void* slot08;
    void* slot09;
    void* (*accept)(void* self, void* value);
};

// A consumer whose first member points at its callback table.  src: RTTI
struct hkDataWorldDict {
    CallbackTable* callbacks;
};

// ArrayOfTuplesImplementation, virtual function slot 6.  src: RTTI
class ArrayOfTuplesImplementation {
public:
    virtual void* slot0();
    virtual TupleHeader* getType();
    virtual void* clear();
    virtual void* reserve();
    virtual void* setSize();
    virtual void* getSize();
    void* getClass();

private:
    void* m_ownedNode;
    hkDataWorldDict* m_consumer;
};

void* hkTypeManager_Type_getTypeName(void* tuple, hkDataWorldDict* consumer);

void* ArrayOfTuplesImplementation::getClass()
{
    TupleHeader* header = getType();
    if (header->elementCount == 6) {
        CallbackTable* table = m_consumer->callbacks;
        void* value = hkTypeManager_Type_getTypeName(header, m_consumer);
        return table->accept(m_consumer, value);
    }
    return nullptr;
}
}   // namespace ns_ArrayOfTuplesImplementation_getClass

// @f4 0x1417d3f90  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:2396
namespace ns_StructArrayImplementation_Object_getClass {

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    StructArrayImplementation* inner;  // 10

    void StructArrayImplementation_Object_getClass();
};

void Object::StructArrayImplementation_Object_getClass()
{
    inner->getClass();
}
}   // namespace ns_StructArrayImplementation_Object_getClass

// @f4 0x1417d3fa0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1947
class RealArrayView;

int RealArrayView_getClass(const RealArrayView*)
{
    return 0;
}

// @f4 0x1417d3fb0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:2613
namespace ns_StructArrayImplementation_getClass {
class hkDataClassDict;
struct StructArrayImplementation {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_memberData_m_data;
    uint64_t unk18;
    hkDataClassDict* m_class;
};

void* StructArrayImplementation_getClass(const StructArrayImplementation* self) {
    return self->m_class;
}
}   // namespace ns_StructArrayImplementation_getClass

// @f4 0x1417d3fc0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1598
class VariableIntArrayImplementation;

int VariableIntArrayImplementation_getClass(const VariableIntArrayImplementation*)
{
    return 0;
}

// @f4 0x1417d3fd0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:2006
class VecArrayImplementation;

int VecArrayImplementation_getClass(const VecArrayImplementation*)
{
    return 0;
}

// @f4 0x1417d3fe0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1671
namespace ns_ArrayOfTuplesImplementation_View_getClass {
typedef uint64_t (*StoredCallback1)();
typedef uint64_t (*StoredCallback2)(uint64_t, uint64_t);
uint64_t hkTypeManager_Type_getTypeName(uint64_t);

uint64_t ArrayOfTuplesImplementation_View_getClass(int64_t *self)

{
  int64_t value1;
  int *destination2;
  uint64_t value3;

  destination2 = (int *)(*reinterpret_cast<const StoredCallback1*>((*self + 8)))();
  if (*destination2 == 6) {
    value1 = **(int64_t **)(self[2] + 0x10);
    value3 = hkTypeManager_Type_getTypeName((uint64_t)(destination2));


    value3 = (*reinterpret_cast<const StoredCallback2*>((value1 + 0x50)))((uint64_t)(*(uint64_t *)(self[2] + 0x10)), (uint64_t)(value3));
    return value3;
  }
  return 0;
}
}   // namespace ns_ArrayOfTuplesImplementation_View_getClass

// @f4 0x1417d4030  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:792
uint64_t hkDataObjectDict_getClass(Scaleform_ArrayDataBase_GetCapacity_ButtonActionBase_Object *object)
{
    return object->unk10;
}

// @f4 0x1417d4040  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:482
namespace ns_hkDataClassDict_getDeclaredMemberIndexByName {
// src: Havok 2013.2.0 SDK, Common/Serialize/Data/Dict/hkDataObjectDict.cpp

class hkDataClassDict;
class hkDataWorldDict;

// hkCachedHashMap.h, hkStringMap.h (declarations; the shared map names the out-of-line members)
template <typename MapOps, typename MapAlloc>
class hkCachedHashMap
{
public:
    typedef class Dummy* Iterator;

    Iterator findKey(hkUlong key) const;
    hkBool isValid(Iterator i) const;
    void insert(hkUlong key, hkUlong val);
    hkUlong getWithDefault(hkUlong key, hkUlong def) const;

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

template <typename StoredData, typename MapAlloc = hkContainerHeapAllocator>
class hkStringMap
{
public:
    void insert(const char* key, StoredData val) { m_map.insert(hkUlong(key), hkUlong(val)); }
    StoredData getWithDefault(const char* key, StoredData def) const { return (StoredData)m_map.getWithDefault(hkUlong(key), hkUlong(def)); }

private:
    hkCachedHashMap<hkStringMapOperations, MapAlloc> m_map;
};

// hkTypeManager.h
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
        hkBool isClass() const { return m_subType == SUB_TYPE_CLASS; }
        hkBool isTuple() const { return m_subType == SUB_TYPE_TUPLE; }
        hkBool isArray() const { return m_subType == SUB_TYPE_ARRAY; }
        hkBool isPointer() const { return m_subType == SUB_TYPE_POINTER; }
        hkBool isReal() const { return m_subType == SUB_TYPE_REAL; }
        Type* getParent() const { return m_parent; }
        int getTupleSize() const;
        SubType getSubType() const { return m_subType; }

        SubType m_subType;
        Type* m_parent;
        union
        {
            const char* m_name;
            int m_size;
        } m_extra;
    };
};

// hkDataObjectDeclarations.h
struct _hkDataObject_MemberHandle;
typedef const _hkDataObject_MemberHandle* hkDataObject_MemberHandle;
typedef hkTypeManager::Type* hkDataObject_Type;

class hkDataObject
{
public:
    typedef hkDataObject_Type Type;
    typedef hkDataObject_MemberHandle MemberHandle;
};





class hkDataWorldDict : public hkDataWorld
{
public:
    class ObjectTracker;

    ObjectTracker* m_tracker;
    hkMemoryAllocator* m_allocator;
};

namespace
{
    struct InternedString
    {
        InternedString() : m_cachedString(0) {}
        explicit InternedString(const char* s) : m_cachedString(s) {}
        inline hkBool32 operator==(const InternedString& o) const { return m_cachedString == o.m_cachedString; }
        const char* m_cachedString;
    };

    class InternedStringRefCounted : public hkReferencedObject
    {
    public:
        const char* m_cachedString;
    };

    struct InternedStringHandle
    {
        hkRefPtr<InternedStringRefCounted> m_cached;
    };

    union Union
    {
        hkInt64 i;
        void* p;
        hkReal r;
        char* s;
        hkDataObjectImpl* o;
        hkDataArrayImpl* a;

        void clear(hkDataObject::Type typeIn, hkBool32 destroyStructs = false);
    };
}

// `anonymous namespace'::Union::clearArray (Union::clear's one-element call). Its name in the shared map carries the
// game's anonymous-namespace hash, which no compile of ours reproduces: called through its placeholder, declared with
// external linkage and not defined.
void Union_clearArray(hkTypeManager::Type* typeIn, Union* u, int n, hkBool32 destroyStructs);

inline void Union::clear(hkDataObject::Type typeIn, hkBool32 destroyStructs)
{
    Union_clearArray(typeIn, this, 1, destroyStructs);
}


class hkDataClassDict : public hkDataClassImpl
{
public:
    struct MemberInfo
    {
        InternedString m_name;
        Union m_default;
        hkDataObject::Type m_type;
        const void* m_valuePtr;
    };

    struct Enum;

    hkDataWorldDict* m_world;
    InternedStringHandle m_name;
    int m_version;
    hkRefPtr<hkDataClassDict> m_parent;
    hkArrayBase<Enum*> m_enums;
    hkArrayBase<MemberInfo> m_memberInfo;
    hkArrayBase<MemberInfo> m_hiddenMemberInfo;

    inline InternedString intern(const char* in) const;
    virtual int getDeclaredMemberIndexByName(const char* nameIn) const;
};

class hkDataWorldDict::ObjectTracker
{
public:
    inline InternedString intern(const char*);

private:
    hkMemoryAllocator* m_allocator;
    hkStringMap<hkDataClassDict*> m_classes;
    char m_pad[0x78 - 0x20];
    hkStringMap<char*> m_interns;
};

// hkString::strDup (the shared map has no name at this address).
char* hkString_strDup(const char* s);

inline InternedString hkDataWorldDict::ObjectTracker::intern(const char* sin)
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

inline InternedString hkDataClassDict::intern(const char* in) const
{
    return m_world->m_tracker->intern(in);
}

int hkDataClassDict::getDeclaredMemberIndexByName(const char* nameIn) const
{
    InternedString internedMemberName = intern(nameIn);
    for (int i = 0; i < m_memberInfo.getSize(); ++i)
    {
        if (m_memberInfo[i].m_name == internedMemberName)
        {
            return i;
        }
    }
    return -1;
}
}   // namespace ns_hkDataClassDict_getDeclaredMemberIndexByName

// @f4 0x1417d4100  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:494
void hkDataClassDict_getDeclaredMemberInfo(int64_t self,int i,uint64_t *info)
{
  uint64_t value1;
  uint64_t *memberInfo_m_data;

  memberInfo_m_data = (uint64_t *)((int64_t)i * 0x20 + *(int64_t *)&((fields::hkDataClassDict *)self)->m_memberInfo_m_data);
  value1 = *memberInfo_m_data;
  info[1] = self;
  *info = value1;
  info[2] = memberInfo_m_data[2];
  info[3] = memberInfo_m_data[3];
  return;
}

// @f4 0x1417d4130  Havok/common/serialize/data/hkDataObjectImpl.h:93
namespace ns_hkDataRefCounted_getExternalReferenceCount {
struct hkDataRefCounted {
    uint64_t unk00;
    uint16_t unk08;
    unsigned int getExternalReferenceCount();
};

unsigned int hkDataRefCounted::getExternalReferenceCount() {
    return unk08;
}
}   // namespace ns_hkDataRefCounted_getExternalReferenceCount

// @f4 0x1417d4140  Havok/common/serialize/util/hkserializemultimap.inl:27
namespace ns_hkSerializeMultiMap_getFirstIndex_hkDataClassDict_hkPointerMap {
void* hkMapBase_getWithDefault_uint64(void* string, const char* text, unsigned long long length);

// src: reasoned layout: a string member at +0x10
struct Owner {
    void* unk00;     // 00
    void* unk08;     // 08
    char text[8];    // 10
};

// src: reasoned; hkMapBase_getWithDefault_uint64 on the +0x10 member with the whole text (length -1). Name unknown.
void* hkSerializeMultiMap_getFirstIndex_hkDataClassDict_hkPointerMap(Owner* owner, const char* k)
{
    return hkMapBase_getWithDefault_uint64(owner->text, k, (unsigned long long)-1);
}
}   // namespace ns_hkSerializeMultiMap_getFirstIndex_hkDataClassDict_hkPointerMap

// @f4 0x1417d4150  Havok/common/serialize/util/hkserializemultimap.inl:27
namespace ns_hkSerializeMultiMap_getFirstIndex_hkDataObjectDict {
void* hkMapBase_getWithDefault_uint64(void* string, const char* text, unsigned long long length);

// src: reasoned layout: a string member at +0x10
struct Owner {
    void* unk00;     // 00
    void* unk08;     // 08
    char text[8];    // 10
};

// src: reasoned; hkMapBase_getWithDefault_uint64 on the +0x10 member with the whole text (length -1), a second copy. Name unknown.
void* hkSerializeMultiMap_getFirstIndex_hkDataObjectDict(Owner* owner, const char* k)
{
    return hkMapBase_getWithDefault_uint64(owner->text, k, (unsigned long long)-1);
}
}   // namespace ns_hkSerializeMultiMap_getFirstIndex_hkDataObjectDict

// @f4 0x1417d4160  Havok/common/serialize/util/hkserializemultimap.inl:10
namespace ns_hkSerializeMultiMap_getFreeIndex_hkDataClassDict_hkPointerMap {
extern "C" void hkArrayUtil_reserveMore(void* a, void* b, uint32_t c);
extern "C" char hkContainerHeapAllocator_s_alloc;

struct Cls {
    void* data;
    uint32_t size;
    uint32_t capacity;
    uint8_t unk10[0x10];
    int32_t index;
};

extern "C" int32_t hkSerializeMultiMap_getFreeIndex_hkDataObjectDict_2(Cls* self)
{
    int32_t idx = self->index;
    if (idx != -1) {
        uint8_t* base = static_cast<uint8_t*>(self->data);
        int32_t next = *reinterpret_cast<int32_t*>(base + static_cast<int64_t>(idx) * 16 + 8);
        self->index = next;
        return idx;
    }
    uint32_t size = self->size;
    uint32_t cap = self->capacity & 0x3FFFFFFF;
    if (size == cap) {
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, self, 0x10);
    }
    ++self->size;
    return static_cast<int32_t>(size);
}
}   // namespace ns_hkSerializeMultiMap_getFreeIndex_hkDataClassDict_hkPointerMap

// @f4 0x1417d41d0  Havok/common/serialize/util/hkserializemultimap.inl:10
namespace ns_hkSerializeMultiMap_getFreeIndex_hkDataObjectDict {
extern "C" void hkArrayUtil_reserveMore(void* a, void* b, uint32_t c);
extern "C" char hkContainerHeapAllocator_s_alloc;

struct Cls {
    void* data;
    uint32_t size;
    uint32_t capacity;
    uint8_t unk10[0x10];
    int32_t index;
};

extern "C" int32_t hkSerializeMultiMap_getFreeIndex_hkDataObjectDict(Cls* self)
{
    int32_t idx = self->index;
    if (idx != -1) {
        uint8_t* base = static_cast<uint8_t*>(self->data);
        int32_t next = *reinterpret_cast<int32_t*>(base + static_cast<int64_t>(idx) * 16 + 8);
        self->index = next;
        return idx;
    }
    uint32_t size = self->size;
    uint32_t cap = self->capacity & 0x3FFFFFFF;
    if (size == cap) {
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, self, 0x10);
    }
    ++self->size;
    return static_cast<int32_t>(size);
}
}   // namespace ns_hkSerializeMultiMap_getFreeIndex_hkDataObjectDict

// @f4 0x1417d4240  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:2441
namespace ns_StructArrayImplementation_Object_getHandle {
// src: reasoned; an (object, index) cursor returned by value
struct Cursor {
    void* object;              // 00
    unsigned long long index;  // 08
};

class Object {
public:
    Cursor StructArrayImplementation_Object_getHandle();
};

// src: reasoned; a cursor at the start of this container. Name unknown.
Cursor Object::StructArrayImplementation_Object_getHandle()
{
    Cursor cursor;
    cursor.object = this;
    cursor.index = 0;
    return cursor;
}
}   // namespace ns_StructArrayImplementation_Object_getHandle

// @f4 0x1417d4250  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:784
namespace ns_hkDataObjectDict_getHandle {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};


Object* hkDataObjectDict_getHandle(void* apArg1, Object* apArg2)
{
    apArg2->m0 = apArg1;
    apArg2->m8 = 0;
    return apArg2;
}
}   // namespace ns_hkDataObjectDict_getHandle

// @f4 0x1417d4260  Havok/common/serialize/data/hkDataObject.h:332
__int64 hkDataArray_getImplementation(const __int64* value)
{
    return *value;
}

// @f4 0x1417d4270  Havok/common/serialize/data/hkDataObject.h:418
__int64 hkDataClass_getImplementation_hkDataObjectDict(const __int64* value)
{
    return *value;
}

// @f4 0x1417d4280  Havok/common/serialize/data/hkDataObject.h:416
namespace ns_hkDataClass_getImplementation_hkDataObjectDict_2 {
struct hkDataClass
{
    uint64_t m_impl; // 0x00
    uint64_t getImplementation() const;
};

// Returns the 64-bit field at offset 0x0.
uint64_t hkDataClass::getImplementation() const
{
    return m_impl;
}
}   // namespace ns_hkDataClass_getImplementation_hkDataObjectDict_2

// @f4 0x1417d4290  Havok/common/serialize/data/hkDataObject.h:141
__int64 hkDataObject_getImplementation(const __int64* value)
{
    return *value;
}

// @f4 0x1417d42a0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:738
namespace ns_hkDataObjectDict_getInnerWorld {
class hkDataWorldDict;
struct hkDataClassDict
{
    uint8_t unk00[0x10];
    hkDataWorldDict* value; // 0x10
};

struct hkDataObjectDict
{
    hkDataWorldDict* hkDataObjectDict_getInnerWorld() const;

    uint8_t unk00[0x10];
    hkDataClassDict* m_class; // 0x10
};

// Returns the inner object's value.
hkDataWorldDict* hkDataObjectDict::hkDataObjectDict_getInnerWorld() const
{
    return m_class->value;
}
}   // namespace ns_hkDataObjectDict_getInnerWorld

// @f4 0x1417d42b0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1603
namespace ns_VariableIntArrayImplementation_getIntType {
struct VariableIntArrayImplementation
{
    int unk00;
    int unk04;
    int m_memSizeAndExternalCount;
    int m_count;
    int unk10;
    int unk14;
    int m_arrayType;
};
int VariableIntArrayImplementation_getIntType(VariableIntArrayImplementation* record)
{
    return record->m_arrayType;
}
}   // namespace ns_VariableIntArrayImplementation_getIntType

// @f4 0x1417d42c0  Havok/common/base/container/pointermap/hkpointermap.h:245
namespace ns_hkPointerMap_hkDataArrayImpl_int_hkContainerHeapAllocator_getIterator {
struct Entry
{
    uint64_t value;
    uint8_t unknown008[0x8];
};

struct Container
{
    Entry* entries;
    uint8_t unknown008[0x4];
    int32_t count;
};

int64_t hkPointerMap_hkDataArrayImpl_int_hkContainerHeapAllocator_getIterator(Container* object)
{
    int64_t count = object->count;
    int32_t index = 0;
    int64_t i = 0;
    if (count >= 0)
    {
        Entry* entry = object->entries;
        do
        {
            if (entry->value != -1)
                break;
            ++i;
            ++index;
            ++entry;
        } while (i <= count);
    }
    return index;
}
}   // namespace ns_hkPointerMap_hkDataArrayImpl_int_hkContainerHeapAllocator_getIterator

// @f4 0x1417d42f0  Havok/common/base/container/pointermap/hkpointermap.h:245
namespace ns_hkPointerMap_getIterator {
struct Entry
{
    uint64_t value;
    uint8_t unknown008[0x8];
};

struct Container
{
    Entry* entries;
    uint8_t unknown008[0x4];
    int32_t count;
};

int64_t hkPointerMap_getIterator(Container* object)
{
    int64_t count = object->count;
    int32_t index = 0;
    int64_t i = 0;
    if (count >= 0)
    {
        Entry* entry = object->entries;
        do
        {
            if (entry->value != -1)
                break;
            ++i;
            ++index;
            ++entry;
        } while (i <= count);
    }
    return index;
}
}   // namespace ns_hkPointerMap_getIterator

// @f4 0x1417d4320  Havok/common/base/container/stringmap/hkstringmap.h:130
void hkCachedHashMap_getIterator_hkContainerHeapAllocator();

void hkStringMap_char_hkContainerHeapAllocator_getIterator(void)
{
    hkCachedHashMap_getIterator_hkContainerHeapAllocator();
    return;
}

// @f4 0x1417d4330  Havok/common/base/container/stringmap/hkstringmap.h:130
void hkCachedHashMap_getIterator_hkContainerHeapAllocator();

void hkStringMap_getIterator_InternedStringRefCounted(void)
{
    hkCachedHashMap_getIterator_hkContainerHeapAllocator();
    return;
}

// @f4 0x1417d4340  Havok/common/base/container/stringmap/hkstringmap.h:130
void hkCachedHashMap_getIterator_hkContainerHeapAllocator();

void hkStringMap_hkDataClassDict_hkContainerHeapAllocator_getIterator(void)
{
    hkCachedHashMap_getIterator_hkContainerHeapAllocator();
    return;
}

// @f4 0x1417d4350  Havok/common/base/container/pointermap/hkpointermap.h:251
namespace ns_hkPointerMap_hkDataArrayImpl_int_hkContainerHeapAllocator_getKey {
// src: reasoned; a 16-byte entry (pointer, then a 32-bit value)
struct Entry {
    void* pointer;       // 00
    unsigned int value;  // 08
    unsigned int unk0c;  // 0c
};

struct Array {
    Entry* entries;  // 00
};

// src: reasoned; the pointer of entry i. Name unknown.
void* hkPointerMap_hkDataArrayImpl_int_hkContainerHeapAllocator_getKey(const Array* array, int i)
{
    return array->entries[i].pointer;
}
}   // namespace ns_hkPointerMap_hkDataArrayImpl_int_hkContainerHeapAllocator_getKey

// @f4 0x1417d4360  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:516
namespace ns_hkDataClassDict_getMemberIndexByName {
typedef uint64_t hkUlong;



template <typename Operations, typename Allocator>
class hkCachedHashMap
{
public:
    hkUlong getWithDefault(hkUlong key, hkUlong def) const;
    void insert(hkUlong key, hkUlong val);

    struct Elem;
    Elem* m_elem;
    int m_numElems;
    int m_hashMod;
    Operations m_ops;
};

// hkString::strDup; the allocator argument is not passed at this call site
char* hkString_strDup(const char* src);

namespace
{
    struct InternedStringHandle
    {
        const char* m_cachedString;
        bool operator==(const InternedStringHandle& o) const { return m_cachedString == o.m_cachedString; }
    };
}

struct ObjectTracker
{
    char pad0[0x78];
    hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_interned;  // +0x78

    InternedStringHandle intern(const char* s)
    {
        InternedStringHandle h;
        if (s)
        {
            const char* r = (const char*)m_interned.getWithDefault((hkUlong)s, 0);
            if (r == 0)
            {
                r = hkString_strDup(s);
                m_interned.insert((hkUlong)r, (hkUlong)r);
            }
            h.m_cachedString = r;
        }
        else
        {
            h.m_cachedString = 0;
        }
        return h;
    }
};

class hkDataWorldDict
{
public:
    char pad0[0x10];
    ObjectTracker* m_tracker;  // +0x10
};




class hkDataClassDict : public hkDataClassImpl
{
public:
    struct Enum;
    struct MemberInfo
    {
        InternedStringHandle m_name;
        char pad[0x18];
    };

    virtual int getMemberIndexByName(const char* nameIn) const;

    hkDataWorldDict* m_world;                       // +0x10
    const char* m_name;                             // +0x18
    int m_version;                                  // +0x20
    hkRefPtr<hkDataClassDict> m_parent;             // +0x28
    hkArrayBase<Enum*> m_enums;                     // +0x30
    hkArrayBase<MemberInfo> m_memberInfo;           // +0x40
    hkArrayBase<MemberInfo> m_hiddenMemberInfo;     // +0x50
};

// src: PC_PDB_2019 0x1417d4360
int hkDataClassDict::getMemberIndexByName(const char* nameIn) const
{
    InternedStringHandle name = m_world->m_tracker->intern(nameIn);
    for (const hkDataClassDict* c = this; c != 0; c = c->m_parent)
    {
        for (int i = 0; i < c->m_memberInfo.getSize(); ++i)
        {
            if (c->m_memberInfo[i].m_name == name)
            {
                return i - c->getNumDeclaredMembers() + c->getNumMembers();
            }
        }
    }
    return -1;
}
}   // namespace ns_hkDataClassDict_getMemberIndexByName

// @f4 0x1417d4440  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:2573
namespace ns_StructArrayImplementation_Object_getMemberInfo {
// StructArrayImplementation::Object, virtual function slot 25.  src: RTTI
struct StructArrayObject {
    uint64_t data0;  // 0x00
    uint64_t data1;  // 0x08
    uint64_t data2;  // 0x10
    uint64_t data3;  // 0x18

    void copyInto(const StructArrayObject* src, StructArrayObject* dst) const;
};

// Copy the object's fields into the destination, leaving the second field clear.
void StructArrayObject::copyInto(const StructArrayObject* handle, StructArrayObject* infoOut) const {
    infoOut->data0 = handle->data0;
    infoOut->data1 = 0;
    infoOut->data2 = handle->data2;
    infoOut->data3 = handle->data3;
}
}   // namespace ns_StructArrayImplementation_Object_getMemberInfo

// @f4 0x1417d4460  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:534
namespace ns_hkDataClassDict_getMemberInfo {
// src: PC_PDB_2019 0x1417d4460

class hkDataClassImpl;
struct hkDataClass_MemberInfo
{
    const char* m_name;
    const void* m_owner;
    void* m_type;
    const void* m_valuePtr;
};

struct hkMemberInfoArray
{
    hkDataClass_MemberInfo* m_data;
    int m_size;
    int m_capacity;
};

struct hkDataClassDict;

struct hkDataClassImplVTable
{
    void* m_slots[9];
    int (*m_getNumMembers)(const hkDataClassDict*);
};

struct hkDataClassDict
{
    const hkDataClassImplVTable* m_vtable;  // 0
    char m_pad0[32];                        // 8
    hkDataClassDict* m_parent;              // 40
    char m_pad1[16];                        // 48
    hkMemberInfoArray m_memberInfo;         // 64
};

void hkDataClassDict_getMemberInfo(const hkDataClassDict* self, int memberIndex, hkDataClass_MemberInfo& info)
{
    int index = memberIndex - self->m_vtable->m_getNumMembers(self);
    const hkDataClassDict* dict = self;
    while (dict)
    {
        index += dict->m_memberInfo.m_size;
        if (index >= 0)
            break;
        dict = dict->m_parent;
    }
    if (!dict)
        return;
    const hkDataClass_MemberInfo& member = dict->m_memberInfo.m_data[index];
    info.m_name = member.m_name;
    info.m_owner = dict;
    info.m_type = member.m_type;
    info.m_valuePtr = member.m_valuePtr;
}
}   // namespace ns_hkDataClassDict_getMemberInfo

// @f4 0x1417d44e0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1267
void hkDataObjectDict_getMemberInfo(uint64_t self,uint64_t *handle,uint64_t *infoOut)
{
  uint64_t value1;

  value1 = *handle;
  infoOut[1] = 0;
  *infoOut = value1;
  infoOut[2] = handle[2];
  infoOut[3] = handle[3];
  return;
}

// @f4 0x1417d45b0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:2449
int StructArrayImplementation_Object_getMemberIterator()
{
    return 0;
}

// @f4 0x1417d45c0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:845
namespace ns_hkDataObjectDict_getMemberIterator {
// src: PC_PDB_2019 (hkDataObjectDict), 48 bytes
class hkDataObjectDict {
public:
    virtual int getMemberIterator() const;
};

// No member iterator is available for the base dictionary.
// src: PC_PDB_2019 0x1417d45c0
int hkDataObjectDict::getMemberIterator() const
{
    return 0;
}
}   // namespace ns_hkDataObjectDict_getMemberIterator

// @f4 0x1417d45d0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:2461
namespace ns_StructArrayImplementation_Object_getMemberName {
// StructArrayImplementation::Object, virtual function slot 8.  src: RTTI
// Reads the first word of the element at the given index.  src: reasoned name
struct StructArrayElement {
    uint64_t value;  // 0x00
    uint64_t unk08;  // 0x08
};

struct StructArrayStorage {
    uint64_t unk00;  // 0x00
    uint64_t unk08;  // 0x08
    StructArrayElement* elements;  // 0x10
};

struct StructArrayObject {
    uint64_t unk00;  // 0x00
    uint64_t unk08;  // 0x08
    StructArrayStorage* storage;  // 0x10

    uint64_t getElement(int index) const;
};

uint64_t StructArrayObject::getElement(int it) const {
    return storage->elements[it].value;
}
}   // namespace ns_StructArrayImplementation_Object_getMemberName

// @f4 0x1417d45f0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:858
namespace ns_hkDataObjectDict_getMemberName {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct MemberData
{
    char const* m_name;
    uint8_t unknown008[8];
};

struct hkArrayBase
{
    MemberData* m_data;
    uint32_t m_size;
    uint32_t m_capacity;
};

struct hkDataObjectDict
{
    uint8_t unknown000[0x18];
    hkArrayBase m_memberData;
    uint32_t m_createdDuringPatching;
};

char const* hkDataObjectDict_getMemberName(hkDataObjectDict const* object, int it)
{
    return object->m_memberData.m_data[it].m_name;
}
}   // namespace ns_hkDataObjectDict_getMemberName

// @f4 0x1417d4600  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:2465
namespace ns_StructArrayImplementation_Object_getMemberValue {
struct StructInstance;

struct MemberData
{
    StructInstance* m_memberName;
    uint64_t m_values;
};

struct StructArrayImplementation
{
    uint64_t size;
    uint64_t capacity;
    const MemberData* entries;
};

struct ElementHandle;

struct Object
{
    const void* dispatch;
    uint64_t arrayType;
    const StructArrayImplementation* m_impl;

    ElementHandle StructArrayImplementation_Object_getMemberValue(int32_t index) const;
};

struct ElementHandle
{
    const Object* owner;
    StructInstance* value;
};

ElementHandle Object::StructArrayImplementation_Object_getMemberValue(int32_t it) const
{
    ElementHandle result = { this, m_impl->entries[it].m_memberName };
    return result;
}
}   // namespace ns_StructArrayImplementation_Object_getMemberValue

// @f4 0x1417d4620  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:862
namespace ns_hkDataObjectDict_getMemberValue {
struct Pair {
    void* first;
    void* second;
};

struct hkDataObjectDict {
    char m_space[0x18];
    void** m_memberData_m_data;
    Pair hkDataObjectDict_getMemberValue(int index);
};

Pair hkDataObjectDict::hkDataObjectDict_getMemberValue(int it) {
    Pair result = {this, m_memberData_m_data[it * 2]};
    return result;
}
}   // namespace ns_hkDataObjectDict_getMemberValue

// @f4 0x1417d4640  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:447
namespace ns_hkDataClassDict_getName {
struct hkDataClassDict;
struct InternedStringRefCounted;

struct hkDataClassDict
{
    uint8_t pad0[0x18];
    InternedStringRefCounted* m_name; // +0x18
};

struct InternedStringRefCounted
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};


void* hkDataClassDict_getName(const hkDataClassDict* apArg1)
{
    return apArg1->m_name->m10;
}
}   // namespace ns_hkDataClassDict_getName

// @f4 0x1417d4650  Havok/common/base/container/pointermap/hkpointermap.h:269
namespace ns_hkPointerMap_hkDataArrayImpl_int_hkContainerHeapAllocator_getNext {
struct Entry
{
    uint64_t value;
    uint8_t unknown008[0x8];
};

struct Container
{
    Entry* entries;
    uint8_t unknown008[0x4];
    int32_t count;
};

int64_t hkPointerMap_hkDataArrayImpl_int_hkContainerHeapAllocator_getNext(Container* object, int32_t i)
{
    int64_t count = object->count;
    int32_t nextIndex = i + 1;
    int64_t index = nextIndex;
    if (index <= count)
    {
        Entry* entry = object->entries + index;
        do
        {
            if (entry->value != -1)
                break;
            ++index;
            ++nextIndex;
            ++entry;
        } while (index <= count);
    }
    return nextIndex;
}
}   // namespace ns_hkPointerMap_hkDataArrayImpl_int_hkContainerHeapAllocator_getNext

// @f4 0x1417d4690  Havok/common/base/container/pointermap/hkpointermap.h:269
namespace ns_hkPointerMap_getNext {
struct Entry
{
    uint64_t value;
    uint8_t unknown008[0x8];
};

struct Container
{
    Entry* entries;
    uint8_t unknown008[0x4];
    int32_t count;
};

int64_t hkPointerMap_getNext(Container* object, int32_t i)
{
    int64_t count = object->count;
    int32_t nextIndex = i + 1;
    int64_t index = nextIndex;
    if (index <= count)
    {
        Entry* entry = object->entries + index;
        do
        {
            if (entry->value != -1)
                break;
            ++index;
            ++nextIndex;
            ++entry;
        } while (index <= count);
    }
    return nextIndex;
}
}   // namespace ns_hkPointerMap_getNext

// @f4 0x1417d46d0  Havok/common/base/container/stringmap/hkstringmap.h:155
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_getNext();

void hkStringMap_char_hkContainerHeapAllocator_getNext(void)
{
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_getNext();
    return;
}

// @f4 0x1417d46e0  Havok/common/base/container/stringmap/hkstringmap.h:155
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_getNext();

void hkStringMap_InternedStringRefCounted_hkContainerHeapAllocator_getNext(void)
{
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_getNext();
    return;
}

// @f4 0x1417d46f0  Havok/common/base/container/stringmap/hkstringmap.h:155
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_getNext();

void hkStringMap_hkDataClassDict_hkContainerHeapAllocator_getNext(void)
{
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_getNext();
    return;
}

// @f4 0x1417d4700  Havok/common/serialize/util/hkserializemultimap.h:53
namespace ns_hkSerializeMultiMap_getNextIndex_hkDataObjectDict_2 {
// src: reasoned; a 16-byte entry (pointer, then a 32-bit value)
struct Entry {
    void* pointer;       // 00
    unsigned int value;  // 08
    unsigned int unk0c;  // 0c
};

struct Array {
    Entry* entries;  // 00
};

// src: reasoned; the 32-bit value of entry i. Name unknown.
unsigned int hkSerializeMultiMap_getNextIndex_hkDataObjectDict_2(const Array* array, int i)
{
    return array->entries[i].value;
}
}   // namespace ns_hkSerializeMultiMap_getNextIndex_hkDataObjectDict_2

// @f4 0x1417d4710  Havok/common/serialize/util/hkserializemultimap.h:53
namespace ns_hkSerializeMultiMap_getNextIndex_hkDataObjectDict {
// src: reasoned; a 16-byte entry (pointer, then a 32-bit value)
struct Entry {
    void* pointer;       // 00
    unsigned int value;  // 08
    unsigned int unk0c;  // 0c
};

struct Array {
    Entry* entries;  // 00
};

// src: reasoned; the 32-bit value of entry i, a second accessor. Name unknown.
unsigned int hkSerializeMultiMap_getNextIndex_hkDataObjectDict(const Array* array, int i)
{
    return array->entries[i].value;
}
}   // namespace ns_hkSerializeMultiMap_getNextIndex_hkDataObjectDict

// @f4 0x1417d4720  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:2457
unsigned int StructArrayImplementation_Object_getNextMember(const void* context, unsigned int value)
{
    return value + 1;
}

// @f4 0x1417d4730  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:853
namespace ns_hkDataObjectDict_getNextMember {
// src: PC_PDB_2019 0x1417d4730  StructArrayImplementation::Object::getNextMember
struct hkDataObjectDict
{
    void** vtbl;              // 0x00
    int getNextMember(int it) const;
};

int hkDataObjectDict::getNextMember(int it) const
{
    return it + 1;
}
}   // namespace ns_hkDataObjectDict_getNextMember

// @f4 0x1417d4740  Havok/common/serialize/data/hkDataObject.inl:46
namespace ns_hkDataClass_getNumDeclaredMembers {
struct hkDataClass;

struct hkDataClass
{
    hkDataClassImpl* m_impl; // +0x0
    void getNumDeclaredMembers();
};



void hkDataClass::getNumDeclaredMembers()
{
    m_impl->getNumDeclaredMembers();
}
}   // namespace ns_hkDataClass_getNumDeclaredMembers

// @f4 0x1417d4750  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:478
namespace ns_hkDataClassDict_getNumDeclaredMembers {
// src: PC_PDB_2019 0x1417d4750  virtual int hkDataClassDict::getNumDeclaredMembers() const
struct hkDataClassDict_getNumDeclaredMembers
{
    uint8_t pad0[0x48];   // 0x00
    int value;                // 0x48
    int get() const;
};

int hkDataClassDict_getNumDeclaredMembers::get() const
{
    return value;
}
}   // namespace ns_hkDataClassDict_getNumDeclaredMembers

// @f4 0x1417d4760  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:504
namespace ns_hkDataClassDict_getNumMembers {
struct hkDataClassDict {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_world;
    uint64_t m_name;
    uint64_t unk20;
    hkDataClassDict* m_parent;
    uint64_t m_enums_m_data;
    uint64_t unk38;
    uint64_t m_memberInfo_m_data;
    uint32_t m_memberInfo_m_size;
};

uint32_t hkDataClassDict_getNumMembers(const hkDataClassDict* node)
{
    hkDataClassDict* child = node->m_parent;
    uint32_t total = node->m_memberInfo_m_size;
    while (child)
    {
        total += child->m_memberInfo_m_size;
        child = child->m_parent;
    }
    return total;
}
}   // namespace ns_hkDataClassDict_getNumMembers

// @f4 0x1417d4780  Havok/common/serialize/typemanager/hkTypeManager.h:169
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *hkTypeManager_Type_getParent();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::hkTypeManager_Type_getParent()
{
    return form;
}

// @f4 0x1417d4790  Havok/common/serialize/data/hkDataObject.inl:32
namespace ns_hkDataClass_getParent {
class hkDataClassImpl;

class hkDataClass {
public:
    hkDataClass(hkDataClassImpl* impl) : m_impl(impl) {}

    hkDataClass getParent() const;

private:
    hkDataClassImpl* m_impl;   // +0x00
};

class hkDataClassImpl {
public:
    virtual void v00();
    virtual void getWorld();
    virtual void getName();
    virtual void getVersion();

    virtual hkDataClassImpl* getParent() const;   // slot 4
};

// src: PC_PDB_2019 0x1417d4790
hkDataClass hkDataClass::getParent() const
{
    return hkDataClass(m_impl->getParent());
}
}   // namespace ns_hkDataClass_getParent

// @f4 0x1417d47b0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:457
// An object whose 8-byte field at offset 0x28 is read and returned.
struct Word28Holder
{
    uint64_t unk00; // 000
    uint64_t unk08; // 008
    uint64_t unk10; // 010
    uint64_t unk18; // 018
    uint64_t unk20; // 020
    uint64_t unk28; // 028
};

uint64_t hkDataClassDict_getParent(Word28Holder* object)
{
    return object->unk28;
}

// @f4 0x1417d47c0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1318
namespace ns_BasicArrayImplementation_unsigned_char_getSize {
struct Object
{
    uint8_t unk00[0x18];
    uint32_t value; // 0x18
};

// Returns the 32-bit field at offset 0x18.
uint32_t BasicArrayImplementation_unsigned_char_getSize(const Object* object)
{
    return object->value;
}
}   // namespace ns_BasicArrayImplementation_unsigned_char_getSize

// @f4 0x1417d47d0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1318
namespace ns_BasicArrayImplementation_float_getSize {
struct Object
{
    uint8_t unk00[0x18];
    uint32_t value; // 0x18
};

// Returns the 32-bit field at offset 0x18.
uint32_t BasicArrayImplementation_float_getSize(const Object* object)
{
    return object->value;
}
}   // namespace ns_BasicArrayImplementation_float_getSize

// @f4 0x1417d47e0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1318
namespace ns_BasicArrayImplementation_char_getSize {
struct Object
{
    uint8_t unk00[0x18];
    uint32_t value; // 0x18
};

// Returns the 32-bit field at offset 0x18.
uint32_t BasicArrayImplementation_char_getSize(const Object* object)
{
    return object->value;
}
}   // namespace ns_BasicArrayImplementation_char_getSize

// @f4 0x1417d47f0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1318
namespace ns_BasicArrayImplementation_hkDataArrayImpl_getSize {
struct Object
{
    uint8_t unk00[0x18];
    uint32_t value; // 0x18
};

// Returns the 32-bit field at offset 0x18.
uint32_t BasicArrayImplementation_hkDataArrayImpl_getSize(const Object* object)
{
    return object->value;
}
}   // namespace ns_BasicArrayImplementation_hkDataArrayImpl_getSize

// @f4 0x1417d4800  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1318
namespace ns_BasicArrayImplementation_hkDataObjectImpl_getSize {
struct Object
{
    uint8_t unk00[0x18];
    uint32_t value; // 0x18
};

// Returns the 32-bit field at offset 0x18.
uint32_t BasicArrayImplementation_hkDataObjectImpl_getSize(const Object* object)
{
    return object->value;
}
}   // namespace ns_BasicArrayImplementation_hkDataObjectImpl_getSize

// @f4 0x1417d4810  Havok/common/base/container/array/hkarray.inl:41
namespace ns_hkArrayBase_hkDataClassDict_Enum_getSize {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int hkArrayBase_hkDataClassDict_Enum_getSize(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace ns_hkArrayBase_hkDataClassDict_Enum_getSize

// @f4 0x1417d4820  Havok/common/base/container/array/hkarray.inl:41
namespace ns_hkArrayBase_hkDataArrayImpl_getSize {
struct Object
{
    uint8_t unk00[0x8];
    uint32_t value; // 0x08
};

// Returns the 32-bit field at offset 0x8.
uint32_t hkArrayBase_hkDataArrayImpl_getSize(const Object* object)
{
    return object->value;
}
}   // namespace ns_hkArrayBase_hkDataArrayImpl_getSize

// @f4 0x1417d4830  Havok/common/base/container/array/hkarray.inl:41
namespace ns_hkArrayBase_hkDataClassDict_getSize {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int hkArrayBase_hkDataClassDict_getSize(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace ns_hkArrayBase_hkDataClassDict_getSize

// @f4 0x1417d4840  Havok/common/base/container/array/hkarray.inl:41
namespace ns_hkArrayBase_hkDataObjectDict_getSize {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int hkArrayBase_hkDataObjectDict_getSize(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace ns_hkArrayBase_hkDataObjectDict_getSize

// @f4 0x1417d4850  Havok/common/base/container/array/hkarray.inl:41
namespace ns_hkArrayBase_hkDataObjectImpl_getSize {
struct Object
{
    uint8_t unk00[0x8];
    uint32_t value; // 0x08
};

// Returns the 32-bit field at offset 0x8.
uint32_t hkArrayBase_hkDataObjectImpl_getSize(const Object* object)
{
    return object->value;
}
}   // namespace ns_hkArrayBase_hkDataObjectImpl_getSize

// @f4 0x1417d4860  Havok/common/base/container/array/hkarray.inl:41
namespace ns_hkArrayBase_hkDataClass_Cinfo_Member_getSize {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int hkArrayBase_hkDataClass_Cinfo_Member_getSize(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace ns_hkArrayBase_hkDataClass_Cinfo_Member_getSize

// @f4 0x1417d4870  Havok/common/base/container/array/hkarray.inl:41
namespace ns_hkArrayBase_StructArrayImplementation_MemberData_getSize {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int hkArrayBase_StructArrayImplementation_MemberData_getSize(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace ns_hkArrayBase_StructArrayImplementation_MemberData_getSize

// @f4 0x1417d4880  Havok/common/base/container/array/hkarray.inl:41
namespace ns_hkArrayBase_hkDataObjectDict_MemberData_getSize {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int hkArrayBase_hkDataObjectDict_MemberData_getSize(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace ns_hkArrayBase_hkDataObjectDict_MemberData_getSize

// @f4 0x1417d4890  Havok/common/base/container/array/hkarray.inl:41
namespace ns_hkArrayBase_hkDataClassDict_MemberInfo_getSize {
struct Object
{
    uint8_t unk00[0x8];
    uint32_t value; // 0x08
};

// Returns the 32-bit field at offset 0x8.
uint32_t hkArrayBase_hkDataClassDict_MemberInfo_getSize(const Object* object)
{
    return object->value;
}
}   // namespace ns_hkArrayBase_hkDataClassDict_MemberInfo_getSize

// @f4 0x1417d48a0  Havok/common/base/container/array/hkarray.inl:41
namespace ns_hkArrayBase_getSize_hkSerializeMultiMap_hkDataClassDict {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int hkArrayBase_getSize_hkSerializeMultiMap_hkDataClassDict(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace ns_hkArrayBase_getSize_hkSerializeMultiMap_hkDataClassDict

// @f4 0x1417d48b0  Havok/common/base/container/array/hkarray.inl:41
namespace ns_hkArrayBase_getSize_hkDataObjectDict {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int hkArrayBase_getSize_hkDataObjectDict(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace ns_hkArrayBase_getSize_hkDataObjectDict

// @f4 0x1417d48c0  Havok/common/base/container/array/hkarray.inl:41
namespace ns_hkArrayBase_hkDataClass_MemberInfo_getSize {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int hkArrayBase_hkDataClass_MemberInfo_getSize(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace ns_hkArrayBase_hkDataClass_MemberInfo_getSize

// @f4 0x1417d48d0  Havok/common/base/container/array/hkarray.inl:41
namespace ns_hkArrayBase_int64_getSize {
struct Object
{
    uint8_t unk00[0x8];
    uint32_t value; // 0x08
};

// Returns the 32-bit field at offset 0x8.
uint32_t hkArrayBase_int64_getSize(const Object* object)
{
    return object->value;
}
}   // namespace ns_hkArrayBase_int64_getSize

// @f4 0x1417d48e0  Havok/common/base/container/pointermap/hkpointermap.h:215
// Object whose flags word lives at offset 8.
struct Unk {
    void* unk00;
    uint32_t unk08;
};

// Returns the flags word with the top bit cleared.
uint32_t hkPointerMap_hkDataArrayImpl_int_hkContainerHeapAllocator_getSize(Unk* obj) {
    return obj->unk08 & ~(1u << 31);
}

// @f4 0x1417d48f0  Havok/common/base/container/stringmap/hkstringmap.h:118
namespace ns_hkStringMap_hkDataClassDict_hkContainerHeapAllocator_getSize {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int hkStringMap_hkDataClassDict_hkContainerHeapAllocator_getSize(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace ns_hkStringMap_hkDataClassDict_hkContainerHeapAllocator_getSize

// @f4 0x1417d4900  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1832
namespace ns_ArrayOfTuplesImplementation_getSize {

// src: reasoned layout from this function
class hkDataWorldDict;

// src: reasoned; the source slot 5 size divided by the stride (an element count). Name unknown.
int ArrayOfTuplesImplementation_getSize(const ArrayOfTuplesImplementation* view)
{
    return view->m_impl->getSize() / view->m_tupleCount;
}
}   // namespace ns_ArrayOfTuplesImplementation_getSize

// @f4 0x1417d4920  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1946
namespace ns_RealArrayView_getSize {
struct RealArrayView
{
    int unk00;
    int unk04;
    int m_memSizeAndExternalCount;
    int m_count;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int m_size;
};
int RealArrayView_getSize(const RealArrayView* record)
{
    return record->m_size;
}
}   // namespace ns_RealArrayView_getSize

// @f4 0x1417d4930  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:2665
namespace ns_StructArrayImplementation_getSize {
struct StructArrayImplementation
{
    int unk00;
    int unk04;
    int m_memSizeAndExternalCount;
    int m_count;
    int unk10;
    int unk14;
    int m_memberData_m_size;
    int m_memberData_m_capacityAndFlags;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int m_size;
};
int StructArrayImplementation_getSize(const StructArrayImplementation* record)
{
    return record->m_size;
}
}   // namespace ns_StructArrayImplementation_getSize

// @f4 0x1417d4940  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1429
namespace ns_VariableIntArrayImplementation_getSize {
// src: reasoned layout from this function
struct VariableIntArrayImplementation {
    char unk00[0x18];
    int m_arrayType;          // 18
    int unk1c;         // 1c
    void* m_int32Array_m_data;       // 20
    int m_int32Array_m_size;         // 28
    int m_int32Array_m_capacityAndFlags;         // 2c
    void* m_int64Array_m_data;       // 30
    int m_int64Array_m_size;        // 38
};

// src: reasoned; the value that goes with the kind (0: +0x28, 1: +0x38, otherwise 0). Name unknown.
int VariableIntArrayImplementation_getSize(const VariableIntArrayImplementation* view)
{
    switch (view->m_arrayType) {
    case 0:
        return view->m_int32Array_m_size;
    case 1:
        return view->m_int64Array_m_size;
    }
    return 0;
}
}   // namespace ns_VariableIntArrayImplementation_getSize

// @f4 0x1417d4960  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:2015
namespace ns_VecArrayImplementation_getSize {
int hkTypeManager_Type_getTupleSize(void* format);

// src: reasoned layout from this function
class hkDataWorldDict;
struct VecArrayImplementation {
    char unk00[0x18];
    int m_data_m_size;         // 18
    int m_data_m_capacityAndFlags;        // 1c
    hkDataWorldDict* m_world;      // 20
    void* m_type;     // 28
};

// src: reasoned; the size divided by hkTypeManager_Type_getTupleSize of the format (an element count). Name unknown.
int VecArrayImplementation_getSize(const VecArrayImplementation* view)
{
    int size = view->m_data_m_size;
    return size / hkTypeManager_Type_getTupleSize(view->m_type);
}
}   // namespace ns_VecArrayImplementation_getSize

// @f4 0x1417d4980  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1699
namespace ns_ArrayOfTuplesImplementation_View_getSize {
int hkTypeManager_Type_getTupleSize(void* format);

class ArrayOfTuplesImplementation {
public:
    virtual void Slot00();
    virtual void* getType();
};

struct View {
    void* unk00;               // 00
    void* unk08;               // 08
    ArrayOfTuplesImplementation* source;  // 10
};

// src: reasoned; hkTypeManager_Type_getTupleSize of the source slot 1 result. Name unknown.
int ArrayOfTuplesImplementation_View_getSize(const View* view)
{
    return hkTypeManager_Type_getTupleSize(view->source->getType());
}
}   // namespace ns_ArrayOfTuplesImplementation_View_getSize

// @f4 0x1417d4a20  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:2884
namespace ns_hkDataWorldDict_ObjectTracker_getTrackedStructArrays {
// src: Havok 2013.2.0 SDK, Common/Serialize/Data/Dict/hkDataObjectDict.cpp

class hkDataClassDict;
class hkDataWorldDict;

// hkCachedHashMap.h, hkStringMap.h (declarations; the shared map names the out-of-line members)
template <typename MapOps, typename MapAlloc>
class hkCachedHashMap
{
public:
    typedef class Dummy* Iterator;

    Iterator findKey(hkUlong key) const;
    hkBool isValid(Iterator i) const;
    void insert(hkUlong key, hkUlong val);
    hkUlong getWithDefault(hkUlong key, hkUlong def) const;
    hkResult remove(hkUlong key);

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

template <typename StoredData, typename MapAlloc = hkContainerHeapAllocator>
class hkStringMap
{
public:
    void insert(const char* key, StoredData val) { m_map.insert(hkUlong(key), hkUlong(val)); }
    hkResult remove(const char* key) { return m_map.remove(hkUlong(key)); }
    StoredData getWithDefault(const char* key, StoredData def) const { return (StoredData)m_map.getWithDefault(hkUlong(key), hkUlong(def)); }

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

    int getFirstIndex(KeyType k) const;
    const ItemType& getValue(int i) const { return m_valueChain[i].value; }
    int getNextIndex(int i) const { return m_valueChain[i].next; }
    hkBool32 insert(KeyType k, const ItemType& v);

    hkArray<Value> m_valueChain;
    IndexMapType m_indexMap;
    int m_freeChainStart;
};

// hkTypeManager.h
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
        hkBool isClass() const { return m_subType == SUB_TYPE_CLASS; }
        hkBool isTuple() const { return m_subType == SUB_TYPE_TUPLE; }
        hkBool isArray() const { return m_subType == SUB_TYPE_ARRAY; }
        hkBool isPointer() const { return m_subType == SUB_TYPE_POINTER; }
        hkBool isReal() const { return m_subType == SUB_TYPE_REAL; }
        Type* getParent() const { return m_parent; }
        int getTupleSize() const;
        SubType getSubType() const { return m_subType; }

        SubType m_subType;
        Type* m_parent;
        union
        {
            const char* m_name;
            int m_size;
        } m_extra;
    };
};

// hkDataObjectDeclarations.h
struct _hkDataObject_MemberHandle;
typedef const _hkDataObject_MemberHandle* hkDataObject_MemberHandle;
typedef hkTypeManager::Type* hkDataObject_Type;


class hkDataObject
{
public:
    typedef hkDataObject_Value Value;
    typedef hkDataObject_Type Type;
    typedef hkDataObject_MemberHandle MemberHandle;
};





class hkDataWorldDict : public hkDataWorld
{
public:
    class ObjectTracker;

    ObjectTracker* m_tracker;
    hkMemoryAllocator* m_allocator;
};

namespace
{
    struct InternedString
    {
        InternedString() : m_cachedString(0) {}
        explicit InternedString(const char* s) : m_cachedString(s) {}
        inline hkBool32 operator==(const InternedString& o) const { return m_cachedString == o.m_cachedString; }
        inline const char* getString() const { return m_cachedString; }
        const char* m_cachedString;
    };

    class InternedStringRefCounted : public hkReferencedObject
    {
    public:
        const char* m_cachedString;
    };

    struct InternedStringHandle
    {
        hkRefPtr<InternedStringRefCounted> m_cached;
    };

    union Union
    {
        hkInt64 i;
        void* p;
        hkReal r;
        char* s;
        hkDataObjectImpl* o;
        hkDataArrayImpl* a;

        void clear(hkDataObject::Type typeIn, hkBool32 destroyStructs = false);
    };
}

// `anonymous namespace'::Union::clearArray (Union::clear's one-element call). Its name in the shared map carries the
// game's anonymous-namespace hash, which no compile of ours reproduces: called through its placeholder, declared with
// external linkage and not defined.
void Union_clearArray(hkTypeManager::Type* typeIn, Union* u, int n, hkBool32 destroyStructs);

inline void Union::clear(hkDataObject::Type typeIn, hkBool32 destroyStructs)
{
    Union_clearArray(typeIn, this, 1, destroyStructs);
}


class hkDataClassDict : public hkDataClassImpl
{
public:
    struct MemberInfo
    {
        InternedString m_name;
        Union m_default;
        hkDataObject::Type m_type;
        const void* m_valuePtr;
    };

    struct Enum;

    hkDataWorldDict* m_world;
    InternedStringHandle m_name;
    int m_version;
    hkRefPtr<hkDataClassDict> m_parent;
    hkArrayBase<Enum*> m_enums;
    hkArrayBase<MemberInfo> m_memberInfo;
    hkArrayBase<MemberInfo> m_hiddenMemberInfo;

    inline InternedString intern(const char* in) const;

    const MemberInfo* getMemberInfoByName(InternedString name) const
    {
        const hkDataClassDict* cur = this;
        while (cur)
        {
            for (int i = 0; i < cur->m_memberInfo.getSize(); ++i)
            {
                if (cur->m_memberInfo[i].m_name == name)
                {
                    return cur->m_memberInfo.begin() + i;
                }
            }
            cur = cur->m_parent;
        }
        return 0;
    }

    virtual int getDeclaredMemberIndexByName(const char* nameIn) const;
};

class hkDataWorldDict::ObjectTracker
{
public:
    typedef hkSerializeMultiMap<hkDataClassDict*, hkDataObjectDict*> ObjectsFromClassMap;
    typedef hkSerializeMultiMap<hkDataClassDict*, hkDataClassDict*> DerivedClassFromParentMap;

    inline hkDataClassDict* findTrackedClass(const char* name) const
    {
        return name ? m_classes.getWithDefault(name, 0) : 0;
    }
    void retrackRenamedClass(const char* oldName, const char* newName);
    inline InternedString intern(const char*);
    void getTrackedStructArrays(hkDataClassDict* c, hkBool32 baseClass, hkArray<hkDataArrayImpl*>::Temp& arraysOut);

private:
    inline void replaceClassNameInInternHandle(const char* oldName, const char* newName);

    hkMemoryAllocator* m_allocator;
    hkStringMap<hkDataClassDict*> m_classes;
    DerivedClassFromParentMap m_derivedFromParent;
    hkDataObjectDict* m_topLevelObject;
    ObjectsFromClassMap m_objectsFromClass;
    hkStringMap<char*> m_interns;
    hkStringMap<InternedStringRefCounted*> m_internedClassNames;

    typedef hkPointerMap<hkDataArrayImpl*, int> ArrayMap;
    typedef hkPointerMap<hkDataClassDict*, ArrayMap*> ClassToArraysMap;

    ClassToArraysMap m_arraysFromClass;
};

// hkString::strDup (the shared map has no name at this address).
char* hkString_strDup(const char* s);

inline InternedString hkDataWorldDict::ObjectTracker::intern(const char* sin)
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

inline InternedString hkDataClassDict::intern(const char* in) const
{
    return m_world->m_tracker->intern(in);
}

inline void hkDataWorldDict::ObjectTracker::replaceClassNameInInternHandle(const char* oldName, const char* newName)
{
    if (oldName != newName)
    {
        InternedStringRefCounted* interned = m_internedClassNames.getWithDefault(oldName, 0);
        m_internedClassNames.remove(oldName);
        interned->m_cachedString = newName;
        m_internedClassNames.insert(newName, interned);
    }
}

// hkSerializeMultiMap<hkDataClassDict*, hkDataClassDict*>::getFirstIndex (the shared map has no name at this address).
int hkSerializeMultiMap_getFirstIndex_hkDataClassDict_hkPointerMap(const hkDataWorldDict::ObjectTracker::DerivedClassFromParentMap* map, hkDataClassDict* k);

void hkDataWorldDict::ObjectTracker::getTrackedStructArrays(hkDataClassDict* c, hkBool32 baseClass, hkArray<hkDataArrayImpl*>::Temp& arraysOut)
{
    {
        ArrayMap* map = m_arraysFromClass.getWithDefault(c, 0);
        if (map && map->getSize() > 0)
        {
            hkDataArrayImpl** dst = arraysOut.expandBy(map->getSize());
            ArrayMap::Iterator iter = map->getIterator();
            for (; map->isValid(iter); iter = map->getNext(iter))
            {
                *dst++ = map->getKey(iter);
            }
        }
    }

    if (baseClass)
    {
        for (int i = hkSerializeMultiMap_getFirstIndex_hkDataClassDict_hkPointerMap(&m_derivedFromParent, c); i != -1; i = m_derivedFromParent.getNextIndex(i))
        {
            getTrackedStructArrays(m_derivedFromParent.getValue(i), baseClass, arraysOut);
        }
    }
}
}   // namespace ns_hkDataWorldDict_ObjectTracker_getTrackedStructArrays

// @f4 0x1417d4b90  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1294
namespace ns_BasicArrayImplementation_unsigned_char_getType {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void* BasicArrayImplementation_unsigned_char_getType(UnkObject* self) {
    return self->unk28;
}
}   // namespace ns_BasicArrayImplementation_unsigned_char_getType

// @f4 0x1417d4ba0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1294
namespace ns_BasicArrayImplementation_float_getType {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void* BasicArrayImplementation_float_getType(UnkObject* self) {
    return self->unk28;
}
}   // namespace ns_BasicArrayImplementation_float_getType

// @f4 0x1417d4bb0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1294
namespace ns_BasicArrayImplementation_char_getType {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void* BasicArrayImplementation_char_getType(UnkObject* self) {
    return self->unk28;
}
}   // namespace ns_BasicArrayImplementation_char_getType

// @f4 0x1417d4bc0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1294
namespace ns_BasicArrayImplementation_hkDataArrayImpl_getType {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void* BasicArrayImplementation_hkDataArrayImpl_getType(UnkObject* self) {
    return self->unk28;
}
}   // namespace ns_BasicArrayImplementation_hkDataArrayImpl_getType

// @f4 0x1417d4bd0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1294
namespace ns_BasicArrayImplementation_hkDataObjectImpl_getType {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void* BasicArrayImplementation_hkDataObjectImpl_getType(UnkObject* self) {
    return self->unk28;
}
}   // namespace ns_BasicArrayImplementation_hkDataObjectImpl_getType

// @f4 0x1417d4be0  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1799
namespace ns_ArrayOfTuplesImplementation_getType {
void* hkTypeManager_makeTuple(void* target, void* source, int value);


class hkDataWorldDict {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void newClass();
    virtual void newObject();
    virtual void newArray();
    virtual void getType();
    virtual void getContents();
    virtual void findAllClasses();
    virtual void findClass();
    virtual void findObject();
    virtual void* getTypeManager();
};

struct ArrayOfTuplesImplementation {
    void* unk00;                 // 00
    void* unk08;                 // 08
    hkDataWorldDict* m_world;    // 10
    hkDataArrayImpl* m_impl;    // 18
    int m_tupleCount;                   // 20
};

// src: reasoned; hkTypeManager_makeTuple on the target slot 12 result with the source slot 1 result and the +0x20 value. Name unknown.
void* ArrayOfTuplesImplementation_getType(const ArrayOfTuplesImplementation* view)
{
    void* source = view->m_impl->getType();
    return hkTypeManager_makeTuple(view->m_world->getTypeManager(), source, view->m_tupleCount);
}
}   // namespace ns_ArrayOfTuplesImplementation_getType

// @f4 0x1417d4c20  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1942
namespace ns_RealArrayView_getType {
// src: reasoned; the record slot 12 returns keeps its value at +0x30
struct Record {
    char unk00[0x30];
    void* value;  // 30
};

class hkDataWorldDict {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void newClass();
    virtual void newObject();
    virtual void newArray();
    virtual void getType();
    virtual void getContents();
    virtual void findAllClasses();
    virtual void findClass();
    virtual void findObject();
    virtual Record* getTypeManager();
};

struct RealArrayView {
    void* unk00;               // 00
    void* unk08;               // 08
    hkDataWorldDict* m_world;  // 10
};

// src: reasoned; the +0x30 value of the record the source slot 12 returns. Name unknown.
void* RealArrayView_getType(const RealArrayView* view)
{
    return view->m_world->getTypeManager()->value;
}
}   // namespace ns_RealArrayView_getType

// @f4 0x1417d4c40  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:2634

void* StructArrayImplementation_getType(const StructArrayImplementation* self) {
    return self->m_type;
}

// @f4 0x1417d4c50  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1343
namespace ns_VariableIntArrayImplementation_getType {
struct hkDataWorldDict
{
    uint8_t unk00[0x58];
    void* value; // 0x58
};

struct VariableIntArrayImplementation
{
    void* VariableIntArrayImplementation_getType() const;

    uint8_t unk00[0x10];
    hkDataWorldDict* inner; // 0x10
};

// Returns the inner object's value.
void* VariableIntArrayImplementation::VariableIntArrayImplementation_getType() const
{
    return inner->value;
}
}   // namespace ns_VariableIntArrayImplementation_getType

// @f4 0x1417d4c60  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:1998
namespace ns_VecArrayImplementation_getType {
struct VecArrayImplementation {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_data_m_data;
    uint64_t unk18;
    uint64_t m_world;
    void* m_type;
};

void* VecArrayImplementation_getType(const VecArrayImplementation* self) {
    return self->m_type;
}
}   // namespace ns_VecArrayImplementation_getType
