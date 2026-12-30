// Functions of Havok/common/serialize/data/dict/hkDataObjectDict in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hkMultiMap.h"
#include "shared/hkStringMapOperations.h"
#include "types/hkDataObjectDict.h"

// @f4 0x1417d8500  Havok/common/serialize/data/dict/hkDataObjectDict.cpp:3041
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkDataWorldDict_ObjectTracker_untrackClass {
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

// src: Havok 2014.1.0 SDK Common/Base/Container/LocalArray/hkLocalArray.h
template <class T>
class hkLocalArray : public hkArray<T>
{
public:
    __forceinline hkLocalArray(int capacity) : m_initialCapacity(capacity)
    {
        this->m_data = (capacity ? hkAllocateStack<T>(capacity) : 0);
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }
    __forceinline hkBool wasReallocated() const { return m_localMemory != this->m_data; }
    __forceinline ~hkLocalArray()
    {
        if (wasReallocated() != true)
        {
            hkArray<T>::clear();
        }
        hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
    }
    T* m_localMemory;
    int m_initialCapacity;
};

// src: Havok 2013.2 Common/Serialize/Data/Dict/hkDataObjectDict.cpp (InternedStringRefCounted)
struct InternedStringRefCounted : public hkReferencedObject
{
    const char* m_string;
};

class hkDataClassDict;

// src: Havok 2013.2 Common/Serialize/Util/hkSerializeMultiMap.h
template <class KEY, class VALUE, class INDEXMAPTYPE>
class hkSerializeMultiMap
{
public:
    struct Value
    {
        Value() : m_next(-1) {}
        VALUE m_value;
        int m_next;
    };
    int getFirstIndex(KEY k) const;
    const VALUE& getValue(int i) const { return m_valueChain[i].m_value; }
    int getNextIndex(int i) const { return m_valueChain[i].m_next; }
    int removeByIndex(KEY k, int index);
    void removeByValue(KEY k, const VALUE& v);
    void removeKey(KEY k);

    hkArray<Value, hkContainerHeapAllocator> m_valueChain;   // 0x0
    INDEXMAPTYPE m_indexMap;   // 0x10
    int m_freeChainStart;   // 0x20
};

// src: Havok 2013.2 Common/Serialize/Util/hkSerializeMultiMap.inl:129-143
template <class KEY, class VALUE, class INDEXMAPTYPE>
void hkSerializeMultiMap<KEY, VALUE, INDEXMAPTYPE>::removeByValue(KEY key, const VALUE& v)
{
    for (int i = getFirstIndex(key); i != -1; i = getNextIndex(i))
    {
        if (getValue(i) == v)
        {
            removeByIndex(key, i);
            return;
        }
    }
}

typedef hkSerializeMultiMap<hkDataClassDict*, hkDataClassDict*, hkPointerMap<hkDataClassDict*, int, hkContainerHeapAllocator> > DerivedClassMultiMap;
typedef hkSerializeMultiMap<hkDataClassDict*, hkDataObjectDict*, hkPointerMap<hkDataClassDict*, int, hkContainerHeapAllocator> > ClassObjectMultiMap;

// hkSerializeMultiMap<hkDataClassDict*, hkDataClassDict*, ...>::getFirstIndex
extern "C" int hkSerializeMultiMap_getFirstIndex_hkDataClassDict_hkPointerMap(const DerivedClassMultiMap* map, hkDataClassDict* key);

// src: Havok 2014.1.0 SDK Common/Base/Container/StringMap/hkCachedHashMap.h
template <class OPS, class ALLOC>
class hkCachedHashMap
{
public:
    struct Elem;
    hkUlong getWithDefault(hkUlong key, hkUlong def) const;
    hkResult remove(hkUlong key);

    Elem* m_elem;   // 0x0
    int m_numElems;   // 0x8
    int m_hashMod;   // 0xc
    OPS m_ops;   // 0x10
};

// src: Havok 2014.1.0 SDK Common/Base/Container/StringMap/hkStringMap.h
template <class V, class ALLOC>
class hkStringMap
{
public:
    V getWithDefault(const char* key, V def) const { return (V)m_map.getWithDefault((hkUlong)key, (hkUlong)def); }
    void remove(const char* key) { m_map.remove((hkUlong)key); }

    hkCachedHashMap<hkStringMapOperations, ALLOC> m_map;   // 0x0
};

class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted();
    void removeReference()
    {
        if (--m_count == 0)
        {
            delete this;
        }
    }
    unsigned int m_memSizeAndExternalCount;   // 0x8
    int m_count;   // 0xc
};

class hkDataClassImpl : public hkDataRefCounted
{
public:
    virtual void getWorld();
    virtual const char* getName() const;
    virtual void getVersion();
    virtual hkDataClassImpl* getParent() const;
};

class hkDataClassDict : public hkDataClassImpl
{
public:
    void selfDestruct();
};

// src: Havok 2013.2 Common/Serialize/Data/Dict/hkDataObjectDict.cpp:238
class hkDataWorldDict
{
public:
    class ObjectTracker
    {
    public:
        void untrackClass(hkDataClassDict* klass);
        // src: Havok 2013.2 Common/Serialize/Data/Dict/hkDataObjectDict.cpp:250-253
        hkDataClassDict* findTrackedClass(const char* name) const { return name ? m_classes.getWithDefault(name, 0) : 0; }
    private:
        void removeClassContent(hkDataClassDict* klass);
    public:
        hkMemoryAllocator* m_allocator;   // 0x0
        hkStringMap<hkDataClassDict*, hkContainerHeapAllocator> m_classes;   // 0x8
        DerivedClassMultiMap m_derivedFromParent;   // 0x20
        hkDataObjectDict* m_topLevelObject;   // 0x48
        ClassObjectMultiMap m_objectsFromClass;   // 0x50
        hkStringMap<char*, hkContainerHeapAllocator> m_interns;   // 0x78
        hkStringMap<InternedStringRefCounted*, hkContainerHeapAllocator> m_internedClassNames;   // 0x90
    };
};

// src: Havok 2013.2 Common/Serialize/Data/Dict/hkDataObjectDict.cpp:3029-3091
void hkDataWorldDict::ObjectTracker::untrackClass(hkDataClassDict* klass)
{
    const char* className = klass->getName();
    hkDataClassDict* c = findTrackedClass(className);

    removeClassContent(klass);

    if (hkDataClassDict* parent = static_cast<hkDataClassDict*>(c->getParent()))
    {
        m_derivedFromParent.removeByValue(parent, klass);
    }

    klass->selfDestruct();

    {
        hkLocalArray<hkDataClassDict*> classes(64);
        int i = hkSerializeMultiMap_getFirstIndex_hkDataClassDict_hkPointerMap(&m_derivedFromParent, klass);
        bool foundDerivedClasses = i != -1;
        if (foundDerivedClasses)
        {
            for (; i != -1; i = m_derivedFromParent.getNextIndex(i))
            {
                hkDataClassDict* derived = m_derivedFromParent.getValue(i);
                classes.pushBack(derived);
            }
        }
        for (i = 0; i < classes.getSize(); ++i)
        {
            untrackClass(classes[i]);
            classes[i]->removeReference();
        }
        if (foundDerivedClasses)
        {
            m_derivedFromParent.removeKey(klass);
        }
    }

    InternedStringRefCounted* internedName = m_internedClassNames.getWithDefault(className, 0);
    m_internedClassNames.remove(className);
    internedName->removeReference();
    m_classes.remove(className);
}
}   // namespace ns_hkDataWorldDict_ObjectTracker_untrackClass
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
