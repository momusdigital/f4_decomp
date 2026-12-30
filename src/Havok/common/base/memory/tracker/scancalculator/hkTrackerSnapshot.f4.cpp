// Functions of Havok/common/base/memory/tracker/scancalculator/hkTrackerSnapshot in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "types/hkClass.h"
#include "types/hkMemorySnapshot.h"

// @f4 0x141abb6f0  Havok/common/base/memory/tracker/scancalculator/hkTrackerSnapshot.cpp:100
namespace ns_hkTrackerSnapshot_init {

struct hkDefaultMemoryTracker {
    struct ClassAlloc {
        hkUint64 q[4];
    };
    virtual ~hkDefaultMemoryTracker();
    virtual void onDeleteReferencedObject();
    virtual void onNewObject();
    virtual void onDeleteObject();
    virtual void onNewRaw();
    virtual void onDeleteRaw();
    virtual void addTypeDefinition();
    virtual void clearTypeDefinitions();
    virtual void findTypeDefinition();
    virtual const hkClass* getClassType() const;

    hkUint8 m_pad[0x98];
    hkMapBase<hkUlong, ClassAlloc*> m_classMap;
};


class hkMemorySystem {
public:
    static hkMemorySystem& getInstance();
    virtual ~hkMemorySystem();
    virtual void mainInit();
    virtual void mainQuit();
    virtual void threadInit();
    virtual void threadQuit();
    virtual void setHeapSoftLimit();
    virtual void getHeapSoftLimit();
    virtual void solverCanAllocSingleBlock();
    virtual void heapCanAllocTotal();
    virtual void printStatistics(hkOstream& out);
    virtual void getMemoryStatistics();
    virtual void getUncachedLockedHeapAllocator();
    virtual void garbageCollectThread();
    virtual void garbageCollectShared();
    virtual void garbageCollect();
    virtual void advanceFrame();
    virtual void getDebugInterface();
    virtual hkResult getMemorySnapshot(hkMemorySnapshot& snapshot);
};

struct hkArrayStreamWriter : public hkStreamWriter {
    hkArrayBase<char>* m_arr;
    hkMemoryAllocator* m_alloc;
    int m_offset;
    int m_ownerShip;

    inline hkArrayStreamWriter(hkArrayBase<char>* arr, hkMemoryAllocator* alloc, int ownerShip)
        : m_arr(arr), m_alloc(alloc), m_offset(arr->getSize()), m_ownerShip(ownerShip) {
        m_arr->_reserve(*m_alloc, m_arr->getSize() + 1);
        (*m_arr)[m_arr->getSize()] = 0;
    }
    virtual ~hkArrayStreamWriter() {
        if (m_ownerShip == 0) {
            hkArrayBase<char>* a = m_arr;
            if (a) {
                hkMemoryRouter::getInstance().heap().blockFree(a, sizeof(hkArrayBase<char>));
            }
        }
    }
    virtual int write(const void*, int) { return 0; }
    virtual hkBool isOk() const { return true; }
};

namespace hkAlgorithm {
    template <typename T, typename Cmp>
    void quickSortRecursive(T* a, int lo, int hi, Cmp cmp);
}

extern "C" hkDefaultMemoryTracker* hkMemoryTracker_s_singleton;
extern "C" hkClass hkDefaultMemoryTrackerClass;
extern "C" unsigned int compareClassAllocs(const hkDefaultMemoryTracker::ClassAlloc& a, const hkDefaultMemoryTracker::ClassAlloc& b);

struct hkTrackerSnapshot {
    hkMemoryAllocator* m_mem;
    hkArrayBase<hkDefaultMemoryTracker::ClassAlloc> m_classAllocs;
    hkMemorySnapshot m_snapshot;
    hkArrayBase<char> m_memStats;

    hkResult hkTrackerSnapshot_init(hkMemorySystem* memSys, hkDefaultMemoryTracker* tracker);
};

hkResult hkTrackerSnapshot::hkTrackerSnapshot_init(hkMemorySystem* memorySystem, hkDefaultMemoryTracker* tracker) {
    m_classAllocs._clearAndDeallocate(*m_mem);

    if (!tracker) {
        tracker = hkMemoryTracker_s_singleton;
        if (!tracker || !hkDefaultMemoryTrackerClass.equals(tracker->getClassType())) {
            return HK_FAILURE;
        }
    }

    if (!memorySystem) {
        memorySystem = &hkMemorySystem::getInstance();
    }

    m_snapshot.setAllocator(m_mem);
    memorySystem->getMemorySnapshot(m_snapshot);
    m_snapshot.sort();

    {
        hkArrayStreamWriter writer(&m_memStats, m_mem, 1);
        hkOstream memoryOstream(&writer);
        memorySystem->printStatistics(memoryOstream);
    }

    m_classAllocs._reserve(*m_mem, tracker->m_classMap.getSize());
    m_classAllocs.clear();

    const hkMapBase<hkUlong, hkDefaultMemoryTracker::ClassAlloc*>& classMap = tracker->m_classMap;
    for (hkMapBase<hkUlong, hkDefaultMemoryTracker::ClassAlloc*>::Iterator it = classMap.getIterator();
         classMap.isValid(it);
         it = classMap.getNext(it)) {
        hkDefaultMemoryTracker::ClassAlloc* ca = classMap.getValue(it);
        m_classAllocs._expandOne(*m_mem) = *ca;
    }

    if (m_classAllocs.getSize() > 1) {
        hkAlgorithm::quickSortRecursive<hkDefaultMemoryTracker::ClassAlloc, unsigned int (*)(const hkDefaultMemoryTracker::ClassAlloc&, const hkDefaultMemoryTracker::ClassAlloc&)>(
            m_classAllocs.begin(), 0, m_classAllocs.getSize() - 1, compareClassAllocs);
    }

    return HK_SUCCESS;
}
}   // namespace ns_hkTrackerSnapshot_init

// @f4 0x141abc160  Havok/common/base/system/io/writer/array/hkArrayStreamWriter.h:213
namespace ns_hkArrayStreamWriter_ctor_hkArrayBase {


template <class T> struct hkArrayBase {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};



class hkArrayStreamWriter : public hkStreamWriter
{
public:
    enum ArrayOwnership { ARRAY_BORROW, ARRAY_TAKE };

    hkArrayStreamWriter(hkArrayBase<char>* arr, hkMemoryAllocator& allocator, ArrayOwnership o);
    virtual ~hkArrayStreamWriter();

    hkArrayBase<char>* m_arr;
    hkMemoryAllocator& m_allocator;
    int m_offset;
    ArrayOwnership m_ownerShip;
};

// src: PC_PDB_2019 0x141abc160
hkArrayStreamWriter::hkArrayStreamWriter(hkArrayBase<char>* arr, hkMemoryAllocator& allocator, ArrayOwnership o)
    : m_arr(arr), m_allocator(allocator), m_offset(arr->m_size), m_ownerShip(o)
{
    int n = m_arr->m_size + 1;
    int cap = m_arr->m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int grown = cap * 2;
        hkResult r = hkArrayUtil::_reserve(m_allocator, m_arr, n < grown ? grown : n, 1);
    }
    m_arr->m_data[m_arr->m_size] = 0;
}
}   // namespace ns_hkArrayStreamWriter_ctor_hkArrayBase
