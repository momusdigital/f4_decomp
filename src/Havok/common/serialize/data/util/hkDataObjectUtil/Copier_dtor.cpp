#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "shared/hkDataObject_Handle.h"
#include "types/hkClassNameRegistry.h"
#include "types/hkPackfileData.h"


template <>
struct hkMapOperations<hkDataObject_Handle> {
    static unsigned hash(hkDataObject_Handle key, unsigned mod);
    static void invalidate(hkDataObject_Handle& key);
    static hkBool32 isValid(hkDataObject_Handle key);
    static hkBool32 equal(hkDataObject_Handle a, hkDataObject_Handle b);
};



template <class K, class V, class M>
struct hkSerializeMultiMap {
    hkArray<V, hkContainerHeapAllocator> m_storage;
    M m_indexMap;
    char m_pad[8];
};

struct Copier {
    struct PointerPatch {
        unsigned char m_data[24];
    };
    struct LiveObjectInfo {
        unsigned char m_data[8];
    };

    ~Copier() throw();

    hkArray<hkDataObject_Handle, hkContainerHeapAllocator> m_todos;
    hkSerializeMultiMap<hkDataObject_Handle, PointerPatch, hkMap<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle>, hkContainerHeapAllocator> > m_pointerPatchesFromHandle;
    hkMap<hkDataObject_Handle, LiveObjectInfo, hkMapOperations<hkDataObject_Handle>, hkContainerHeapAllocator> m_liveInfoFromHandle;
    hkArray<hkDataObject_Handle, hkContainerHeapAllocator> m_copyStack;
    hkArray<hkVariant, hkContainerHeapAllocator> m_postFinishObjects;
    hkRefPtr<const hkClassNameRegistry> m_classReg;
    hkRefPtr<hkPackfileData> m_trackedData;
    unsigned int m_allocatedOnHeap;
    unsigned int m_destroyOnCopy;
};

template <> inline hkMapBase<hkDataObject_Handle, Copier::LiveObjectInfo, hkMapOperations<hkDataObject_Handle> >::~hkMapBase() {}
template <> inline hkMapBase<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle> >::~hkMapBase() {}

// src: PC_PDB_2019 0x1417dc830
Copier::~Copier() throw()
{
}
