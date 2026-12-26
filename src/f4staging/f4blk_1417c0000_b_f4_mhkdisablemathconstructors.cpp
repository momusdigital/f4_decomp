// src/f4staging/f4blk_1417c0000_b_f4_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hkMultiMap.h"

// @f4 0x1417cb3d0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1417cb3d0 {
// src: PDB facts layouts + line map (PC_PDB_2019 0x1417cb3d0, hkDataWorldDict::renameClassMember, hkDataObjectDict.cpp:3488-3509); layout via Geiger-1 hklayout; renameMember bodies (hkDataObjectDict/StructArrayImplementation/hkDataClassDict) inlined as in the game; getTrackedObjects expanded one level (findTrackedObjectsByBase called, not defined)

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

namespace {
struct InternedString { InternedString() : m_cachedString(0) {} explicit InternedString(const char* s) : m_cachedString(s) {} bool operator==(const InternedString& o) const { return m_cachedString == o.m_cachedString; } const char* m_cachedString; };
}
extern "C" char * FUN_141654fb0(char const * src);
template<class T0, class T1> class hkStringMap;
template<class T0, class T1> class hkCachedHashMap;
template<class T0, class T1, class T2> class hkSerializeMultiMap;
template<class T0, class T1> class hkStorageStringMap;
struct StructArrayImplementation;
class hkDataArrayImpl;
class hkDataClass;
class hkDataClassDict;
class hkDataClassImpl;
class hkDataObjectDict;
class hkDataObjectImpl;
class hkDataRefCounted;
class hkDataWorld;
class hkDataWorldDict;
class hkFreeList;
struct hkStringMapOperations;
class hkTypeManager;
class hkDataWorld : public hkReferencedObject
{
public:
    // virtual list not emitted: slot 4 (+0x20) holds _purecall, not a hkDataWorld member (folded code or pure virtual)
};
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
struct hkStringMapOperations
{
};
template<class T0, class T1> class hkStringMap
{
public:
    T0 getWithDefault(const char* key, T0 def) const { return (T0)m_map.getWithDefault((unsigned __int64)key, (unsigned __int64)def); }
    hkCachedHashMap<hkStringMapOperations,T1> m_map;   // 0x0
};
class hkFreeList
{
public:
    struct Block;
    struct Element;
    // havok/source/common/base/memory/allocator/freelist/hkfreelist.h:44  (size 0x8)
    struct Element
    {
        hkFreeList::Element* m_next;   // 0x0
    };
    // havok/source/common/base/memory/allocator/freelist/hkfreelist.h:52  (size 0x20)
    struct Block
    {
        hkFreeList::Block* m_next;   // 0x0
        unsigned char* m_elementsAlloc;   // 0x8
        unsigned char* m_elements;   // 0x10
        unsigned __int64 m_numElements;   // 0x18
    };
    hkFreeList::Element* m_free;   // 0x0
    unsigned __int64 m_elementSize;   // 0x8
    hkFreeList::Block* m_lastIncrementalBlock;   // 0x10
    hkFreeList::Block* m_activeBlocks;   // 0x18
    hkFreeList::Block* m_freeBlocks;   // 0x20
    unsigned __int64 m_blockSize;   // 0x28
    unsigned __int64 m_align;   // 0x30
    unsigned __int64 m_numBlockElements;   // 0x38
    unsigned char* m_top;   // 0x40
    unsigned char* m_blockEnd;   // 0x48
    hkMemoryAllocator* m_elementAllocator;   // 0x50
    hkMemoryAllocator* m_blockAllocator;   // 0x58
    unsigned __int64 m_totalNumElements;   // 0x60
    unsigned __int64 m_numFreeElements;   // 0x68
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
                    s = FUN_141654fb0(sin);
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
class hkDataRefCounted
{
public:
    // virtual functions in vftable order (the overrides and new slots of this class)
    virtual ~hkDataRefCounted();   // slot 0 (+0x0)
    unsigned int m_memSizeAndExternalCount;   // 0x8
    int m_count;   // 0xc
};
class hkDataClassImpl : public hkDataRefCounted
{
public:
    virtual void v1();
    virtual const char* getName() const;
    // virtual list not emitted: slot 1 (+0x8) holds _purecall, not a hkDataClassImpl member (folded code or pure virtual)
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
class hkDataObjectImpl : public hkDataRefCounted
{
public:
    // virtual list not emitted: slot 1 (+0x8) holds _purecall, not a hkDataObjectImpl member (folded code or pure virtual)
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
class hkDataArrayImpl : public hkDataRefCounted
{
public:
    // virtual list not emitted: slot 1 (+0x8) holds _purecall, not a hkDataArrayImpl member (folded code or pure virtual)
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
extern "C" char * FUN_141654fb0(char const * src);   // hkString::strDup (its decorated name ?strDup@hkString@@YAPEADPEBD@Z is not in the checker's symbol map, so the call binds by address)
extern "C" int FUN_1417d4150(const hkSerializeMultiMap<hkDataClassDict * ,hkDataObjectDict * ,hkPointerMap<hkDataClassDict * ,int,hkContainerHeapAllocator> >* self, hkDataClassDict * k);
extern "C" int FUN_1417d4140(const hkSerializeMultiMap<hkDataClassDict * ,hkDataClassDict * ,hkPointerMap<hkDataClassDict * ,int,hkContainerHeapAllocator> >* self, hkDataClassDict * k);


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
        for (int i = FUN_1417d4150(&t->m_objectsFromClass, k); i != -1; i = t->m_objectsFromClass.m_valueChain[i].m_next)
        {
            objs.pushBack(t->m_objectsFromClass.m_valueChain[i].m_value);
        }
        for (int i = FUN_1417d4140(&t->m_derivedFromParent, k); i != -1; i = t->m_derivedFromParent.m_valueChain[i].m_next)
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
}   // namespace f4m_1417cb3d0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1417cb750
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1417cb750 {
// src: PDB facts layouts + line map (PC_PDB_2019 0x1417cb750, hkDataWorldDict::removeClassMember, hkDataObjectDict.cpp:3525-3544); layout via Geiger-1 hklayout; getTrackedObjects(klass.getName(), true, false, objs) hand-expanded one level (findTrackedObjectsByBase is an out-of-line game function, called not defined); InternedString in an anonymous namespace as in the game's mangled callee names

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

namespace {
struct InternedString { InternedString() : m_cachedString(0) {} explicit InternedString(const char* s) : m_cachedString(s) {} const char* m_cachedString; };
}
extern "C" char * FUN_141654fb0(char const * src);
template<class T0, class T1> class hkStringMap;
template<class T0, class T1> class hkCachedHashMap;
template<class T0, class T1, class T2> class hkSerializeMultiMap;
template<class T0, class T1> class hkStorageStringMap;
struct StructArrayImplementation;
class hkDataArrayImpl;
class hkDataClass;
class hkDataClassDict;
class hkDataClassImpl;
class hkDataObjectDict;
class hkDataObjectImpl;
class hkDataRefCounted;
class hkDataWorld;
class hkDataWorldDict;
class hkFreeList;
struct hkStringMapOperations;
class hkTypeManager;
class hkDataWorld : public hkReferencedObject
{
public:
    // virtual list not emitted: slot 4 (+0x20) holds _purecall, not a hkDataWorld member (folded code or pure virtual)
};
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
struct hkStringMapOperations
{
};
template<class T0, class T1> class hkStringMap
{
public:
    T0 getWithDefault(const char* key, T0 def) const { return (T0)m_map.getWithDefault((unsigned __int64)key, (unsigned __int64)def); }
    hkCachedHashMap<hkStringMapOperations,T1> m_map;   // 0x0
};
class hkFreeList
{
public:
    struct Block;
    struct Element;
    // havok/source/common/base/memory/allocator/freelist/hkfreelist.h:44  (size 0x8)
    struct Element
    {
        hkFreeList::Element* m_next;   // 0x0
    };
    // havok/source/common/base/memory/allocator/freelist/hkfreelist.h:52  (size 0x20)
    struct Block
    {
        hkFreeList::Block* m_next;   // 0x0
        unsigned char* m_elementsAlloc;   // 0x8
        unsigned char* m_elements;   // 0x10
        unsigned __int64 m_numElements;   // 0x18
    };
    hkFreeList::Element* m_free;   // 0x0
    unsigned __int64 m_elementSize;   // 0x8
    hkFreeList::Block* m_lastIncrementalBlock;   // 0x10
    hkFreeList::Block* m_activeBlocks;   // 0x18
    hkFreeList::Block* m_freeBlocks;   // 0x20
    unsigned __int64 m_blockSize;   // 0x28
    unsigned __int64 m_align;   // 0x30
    unsigned __int64 m_numBlockElements;   // 0x38
    unsigned char* m_top;   // 0x40
    unsigned char* m_blockEnd;   // 0x48
    hkMemoryAllocator* m_elementAllocator;   // 0x50
    hkMemoryAllocator* m_blockAllocator;   // 0x58
    unsigned __int64 m_totalNumElements;   // 0x60
    unsigned __int64 m_numFreeElements;   // 0x68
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
                    s = FUN_141654fb0(sin);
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
class hkDataRefCounted
{
public:
    // virtual functions in vftable order (the overrides and new slots of this class)
    virtual ~hkDataRefCounted();   // slot 0 (+0x0)
    unsigned int m_memSizeAndExternalCount;   // 0x8
    int m_count;   // 0xc
};
class hkDataClassImpl : public hkDataRefCounted
{
public:
    virtual void v1();
    virtual const char* getName() const;
    // virtual list not emitted: slot 1 (+0x8) holds _purecall, not a hkDataClassImpl member (folded code or pure virtual)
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
class hkDataObjectImpl : public hkDataRefCounted
{
public:
    // virtual list not emitted: slot 1 (+0x8) holds _purecall, not a hkDataObjectImpl member (folded code or pure virtual)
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
class hkDataArrayImpl : public hkDataRefCounted
{
public:
    // virtual list not emitted: slot 1 (+0x8) holds _purecall, not a hkDataArrayImpl member (folded code or pure virtual)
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
extern "C" char * FUN_141654fb0(char const * src);   // hkString::strDup (its decorated name ?strDup@hkString@@YAPEADPEBD@Z is not in the checker's symbol map, so the call binds by address)
extern "C" int FUN_1417d4150(const hkSerializeMultiMap<hkDataClassDict * ,hkDataObjectDict * ,hkPointerMap<hkDataClassDict * ,int,hkContainerHeapAllocator> >* self, hkDataClassDict * k);
extern "C" int FUN_1417d4140(const hkSerializeMultiMap<hkDataClassDict * ,hkDataClassDict * ,hkPointerMap<hkDataClassDict * ,int,hkContainerHeapAllocator> >* self, hkDataClassDict * k);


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
        for (int i = FUN_1417d4150(&t->m_objectsFromClass, k); i != -1; i = t->m_objectsFromClass.m_valueChain[i].m_next)
        {
            objs.pushBack(t->m_objectsFromClass.m_valueChain[i].m_value);
        }
        for (int i = FUN_1417d4140(&t->m_derivedFromParent, k); i != -1; i = t->m_derivedFromParent.m_valueChain[i].m_next)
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
}   // namespace f4m_1417cb750
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
