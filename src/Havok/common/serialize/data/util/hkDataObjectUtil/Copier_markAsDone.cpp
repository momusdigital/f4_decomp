// src: Havok 2013.2.0 SDK, Common/Serialize/Data/Util/hkDataObjectUtil.cpp
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "types/hkClassNameRegistry.h"
#include "types/hkPackfileData.h"
#include "types/hkClass.h"


// hkDataObjectDeclarations.h
struct hkDataObject_Handle
{
    void* p0;
    void* p1;
    hkBool32 operator==(const hkDataObject_Handle& h) const { return p0 == h.p0 && p1 == h.p1; }
    hkBool32 operator!=(const hkDataObject_Handle& h) const { return p0 != h.p0 || p1 != h.p1; }
};

template <>
struct hkMapOperations<hkDataObject_Handle>
{
    inline static unsigned hash(hkDataObject_Handle key, unsigned mod) { return unsigned(((hkUlong(key.p0) >> 4) * 2654435761U) & (unsigned)(-1)) & mod; }
    inline static void invalidate(hkDataObject_Handle& key) { key.p0 = (void*)(hkUlong)(-1); key.p1 = (void*)(hkUlong)(-1); }
    inline static hkBool32 isValid(hkDataObject_Handle key) { return key.p0 != (void*)(hkUlong)(-1); }
    inline static hkBool32 equal(hkDataObject_Handle key0, hkDataObject_Handle key1) { return key0 == key1; }
};


// hkReferencedObjectClass: the SDK's `extern const hkClass hkReferencedObjectClass;` (function-local in
// Copier::isReferencedObject); the shared map has no name at this address, so it is read through its placeholder.
extern const hkClass hkReferencedObjectClass_2;

// hkSerializeMultiMap.h (declarations; the shared map names the out-of-line members)
template <typename KeyType, typename ItemType, typename IndexMapType>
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
    void removeKey(KeyType k);

    hkArray<Value> m_valueChain;
    IndexMapType m_indexMap;
    int m_freeChainStart;
};

struct Copier
{
    struct LiveObjectInfo
    {
        LiveObjectInfo() : m_refCount(0), m_size(-1) { m_variant.m_object = 0; m_variant.m_class = 0; }
        hkVariant m_variant;
        int m_refCount;
        int m_size;
    };

    struct PointerPatch
    {
        void* m_addr;
        hkBool m_isVariant;
        hkBool m_isOwning;
    };

    typedef hkMap<hkDataObject_Handle, int> IndexMapType;
    typedef hkMap<hkDataObject_Handle, LiveObjectInfo> LiveObjectInfoFromHandle;

    hkArray<hkDataObject_Handle> m_todos;
    hkSerializeMultiMap<hkDataObject_Handle, PointerPatch, IndexMapType> m_pointerPatchesFromHandle;
    LiveObjectInfoFromHandle m_liveInfoFromHandle;
    hkArray<hkDataObject_Handle> m_copyStack;
    hkArray<hkVariant> m_postFinishObjects;

    hkRefPtr<const hkClassNameRegistry> m_classReg;
    hkRefPtr<hkPackfileData> m_trackedData;
    hkBool32 m_allocatedOnHeap;
    hkBool32 m_destroyOnCopy;

    hkBool32 isReferencedObject(const hkClass& klass)
    {
        return klass.hasVtable() && hkReferencedObjectClass_2.isSuperClass(klass);
    }

    void markAsDone(const hkDataObject_Handle& handle, hkVariant& v, int objectSize);
};

void Copier::markAsDone(const hkDataObject_Handle& handle, hkVariant& v, int objectSize)
{
    int refCount = 0;

    // update any pending references to this object
    {
        int firstIndex = m_pointerPatchesFromHandle.getFirstIndex(handle);
        for (int i = firstIndex; i != -1; i = m_pointerPatchesFromHandle.getNextIndex(i))
        {
            PointerPatch cur = m_pointerPatchesFromHandle.getValue(i);
            if (cur.m_isVariant)
            {
                *static_cast<hkVariant*>(cur.m_addr) = v;
            }
            else
            {
                *static_cast<void**>(cur.m_addr) = v.m_object;
            }
            refCount += cur.m_isOwning;
        }
        m_pointerPatchesFromHandle.removeKey(handle);
    }
    // remember it for future
    {
        LiveObjectInfo info;
        info.m_variant = v;
        info.m_refCount = isReferencedObject(*v.m_class) ? refCount : 0;
        info.m_size = objectSize;
        m_liveInfoFromHandle.insert(handle, info);
    }
}
