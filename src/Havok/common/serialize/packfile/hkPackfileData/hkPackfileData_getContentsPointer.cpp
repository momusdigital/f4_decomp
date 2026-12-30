// src: rebuilt from the listing and PDB layouts (hklayout types); hkClassNameRegistry virtuals getName/getClassByName from Havok 2014 SDK Common/Base/Reflection/Registry/hkClassNameRegistry.h:19-21; hkPostFinishAttribute from Common/Base/Reflection/Attributes/hkAttributes.h:292-299; m_trackedTypes declared mutable as in Common/Serialize/Packfile/hkPackfileData.h:111; body (flow) rebuilt from the listing, no SDK .cpp ships

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
#include "hkPlanarPrelude.h"
#include "shared/hkCachedHashMap.h"
#include "shared/hkStringMapOperations.h"
#include "shared/hkTypeInfo.h"
#include "types/hkClass.h"
#include "types/hkClassEnum.h"
#include "types/hkClassNameRegistry.h"
#include "types/hkCustomAttributes.h"

template<class T0, class T1> class hkStringMap;
class hkPackfileData;
class hkResource;
class hkTypeInfoRegistry;
class hkResource : public hkReferencedObject
{
public:
    struct Export;
    struct Import;
    struct Export
    {
        const char* name;   // 0x0
        void* data;   // 0x8
    };
    struct Import
    {
        const char* name;   // 0x0
        void** location;   // 0x8
    };
};
template<> class hkCachedHashMap<hkStringMapOperations,hkContainerHeapAllocator>
{
public:
    struct Elem;
    void insert(unsigned __int64 key, unsigned __int64 val);   // callee 0x1417c8ee0
    hkCachedHashMap<hkStringMapOperations,hkContainerHeapAllocator>::Elem* m_elem;   // 0x0
    int m_numElems;   // 0x8
    int m_hashMod;   // 0xc
    hkStringMapOperations m_ops;   // 0x10
};
template<> class hkStringMap<hkTypeInfo const *,hkContainerHeapAllocator>
{
public:
    hkCachedHashMap<hkStringMapOperations,hkContainerHeapAllocator> m_map;   // 0x0
};
class hkPackfileData : public hkResource
{
public:
    struct Chunk;
#include <pshpack1.h>
    struct Chunk
    {
        void* pointer;   // 0x0
        int numBytes;   // 0x8
        HK_MEMORY_CLASS memClass;   // 0xc
        unsigned char pad_000c[0x4];
    };
#include <poppack.h>
    virtual void * getContentsPointer(char const * typeName, hkTypeInfoRegistry const * typeRegistry) const;   // the target
    unsigned int finishedObjects() const;   // callee 0x14193fd20
    void* m_topLevelObject;   // 0x10
    char* m_name;   // 0x18
    hkPointerMap<void *,char const *,hkContainerHeapAllocator> m_trackedObjects;   // 0x20
    mutable hkStringMap<hkTypeInfo const *,hkContainerHeapAllocator> m_trackedTypes;   // 0x30
    hkRefPtr<hkClassNameRegistry const > m_packfileClassRegistry;   // 0x48
    unsigned int m_destructorsEnabled;   // 0x50
    hkArray<void *,hkContainerHeapAllocator> m_memory;   // 0x58
    hkArray<hkPackfileData::Chunk,hkContainerHeapAllocator> m_chunks;   // 0x68
    hkArray<hkResource::Export,hkContainerHeapAllocator> m_exports;   // 0x78
    hkArray<hkResource::Import,hkContainerHeapAllocator> m_imports;   // 0x88
    hkArray<hkVariant,hkContainerHeapAllocator> m_postFinishObjects;   // 0x98
};
class hkTypeInfoRegistry : public hkReferencedObject, public hkSingleton<hkTypeInfoRegistry>
{
public:
    virtual ~hkTypeInfoRegistry();   // slot 0 (+0x0)
    virtual void registerTypeInfo(hkTypeInfo const * info);   // slot 4 (+0x20)
    virtual hkTypeInfo const * finishLoadedObject(void * obj, char const * className) const;   // slot 5 (+0x28)
    virtual hkTypeInfo const * cleanupLoadedObject(void * obj, char const * className) const;   // slot 6 (+0x30)
    virtual void merge(hkTypeInfoRegistry const & mergeFrom);   // slot 7 (+0x38)
    virtual hkTypeInfo const * getTypeInfo(char const * typeName) const;   // slot 8 (+0x40)
    hkStringMap<hkTypeInfo const *,hkContainerHeapAllocator> m_map;   // 0x10
    int m_finishFlag;   // 0x28
    int m_informMemoryTracker;   // 0x2c
};


struct hkPostFinishAttribute { void (*m_postFinishFunction)(void*); };

void* hkPackfileData::getContentsPointer(const char* typeName, const hkTypeInfoRegistry* typeRegistry) const
{
    if (m_topLevelObject)
    {
        const char* actualName = m_trackedObjects.getWithDefault(m_topLevelObject, 0);
        if (typeName)
        {
            const hkClassNameRegistry* reg = m_packfileClassRegistry;
            const hkClass* actualClass = reg->getClassByName(actualName);
            const hkClass* wantClass = reg->getClassByName(typeName);
            if (!wantClass->isSuperClass(*actualClass)) goto fail;
        }
        if (!finishedObjects() && typeRegistry)
        {
            hkBool failed = false;
            for (hkPointerMap<void*, const char*, hkContainerHeapAllocator>::Iterator it = m_trackedObjects.getIterator(); m_trackedObjects.isValid(it); it = m_trackedObjects.getNext(it))
            {
                void* obj = m_trackedObjects.getKey(it);
                const char* name = m_trackedObjects.getValue(it);
                const hkTypeInfo* info = typeRegistry->finishLoadedObject(obj, name);
                if (info) m_trackedTypes.m_map.insert((unsigned __int64)name, (unsigned __int64)info);
                else failed = true;
            }
            if (failed) goto fail;
            for (const hkVariant* vp = m_postFinishObjects.begin(); vp < m_postFinishObjects.end(); ++vp)
            {
                const hkClass* k = vp->m_class;
                void* o = vp->m_object;
                const hkPostFinishAttribute* a = (const hkPostFinishAttribute*)k->getAttribute("hk.PostFinish")->m_object;
                a->m_postFinishFunction(o);
            }
        }
        return m_topLevelObject;
    }
fail:
    return 0;
}
