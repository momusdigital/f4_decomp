#include "hkPlanarPrelude.h"
#include "shared/hkStringMapOperations.h"

class Dummy;

template <typename Operations, typename Allocator>
class hkCachedHashMap
{
public:
    typedef Dummy* Iterator;

    int getSize() const { return m_numElems; }
    Iterator getIterator() const;
    hkBool isValid(Iterator it) const;
    hkUlong getKey(Iterator it) const;
    hkUlong getValue(Iterator it) const;
    Iterator getNext(Iterator it) const;
    hkResult get(hkUlong key, hkUlong* value) const;

private:
    struct Elem;
    Elem* m_elem;
    int m_numElems;
    int m_hashMod;
};

template <typename Value, typename Allocator = hkContainerHeapAllocator>
class hkStringMap
{
    typedef hkCachedHashMap<hkStringMapOperations, Allocator> Map;

public:
    typedef typename Map::Iterator Iterator;

    int getSize() const { return m_map.getSize(); }
    Iterator getIterator() const { return m_map.getIterator(); }
    hkBool isValid(Iterator it) const { return m_map.isValid(it); }
    const char* getKey(Iterator it) const { return reinterpret_cast<const char*>(m_map.getKey(it)); }
    Value getValue(Iterator it) const { return static_cast<Value>(m_map.getValue(it)); }
    Iterator getNext(Iterator it) const { return m_map.getNext(it); }

    bool get(const char* key, Value* value) const
    {
        hkUlong storedValue;
        if (m_map.get(reinterpret_cast<hkUlong>(key), &storedValue) != HK_SUCCESS) {
            return false;
        }
        *value = static_cast<Value>(storedValue);
        return true;
    }

private:
    Map m_map;
};

// src: RTTI hkContainerTempAllocator::Allocator
extern hkContainerTempAllocator::Allocator hkContainerTempAllocator_s_alloc;

// Bind the shared destructor's existing allocator to its registered-by-address slot.
template <>
inline hkArray<char, hkContainerTempAllocator>::~hkArray()
{
    _clearAndDeallocate(hkContainerTempAllocator_s_alloc);
}

class hkbBehaviorGraph : public hkReferencedObject
{
public:
    void initializeMirroredEventMapping(const hkStringMap<int>& eventIds, const hkArray<hkStringPtr>& leftNames,
                                        const hkArray<hkStringPtr>& rightNames);

private:
    unsigned char m_unrecoveredBehaviorState[0xa8 - sizeof(hkReferencedObject)];
    hkArray<int> m_mirroredEventMap;
};

// src: PC_PDB_2019 0x14173f000
void hkbBehaviorGraph::initializeMirroredEventMapping(const hkStringMap<int>& eventIds,
                                                      const hkArray<hkStringPtr>& mirrorStringA,
                                                      const hkArray<hkStringPtr>& mirrorStringB)
{
    const int numEvents = eventIds.getSize();
    m_mirroredEventMap.setSize(numEvents);
    for (int eventId = 0; eventId < numEvents; ++eventId) {
        m_mirroredEventMap[eventId] = eventId;
    }

    hkStringMap<int>::Iterator it = eventIds.getIterator();
    const char marker[] = { '\xff', '\0' };
    while (eventIds.isValid(it)) {
        const char* name = eventIds.getKey(it);
        const int eventId = eventIds.getValue(it);
        hkStringBuf mirroredName(name);
        for (int i = 0; i < mirrorStringA.getSize(); ++i) {
            mirroredName.replace(mirrorStringA[i].cString(), marker, hkStringBuf::REPLACE_ALL);
            mirroredName.replace(mirrorStringB[i].cString(), mirrorStringA[i].cString(), hkStringBuf::REPLACE_ALL);
            mirroredName.replace(marker, mirrorStringB[i].cString(), hkStringBuf::REPLACE_ALL);
        }

        int mirrorId;
        if (eventIds.get(mirroredName.cString(), &mirrorId)) {
            m_mirroredEventMap[eventId] = mirrorId;
            m_mirroredEventMap[mirrorId] = eventId;
        }
        it = eventIds.getNext(it);
    }
}
