#include "f4_common.h"
#include "BSSimpleList.h"
#include <string.h>
#include "MemoryManager.h"

extern void MemoryManager_UpdateInitState(char * apInstanceBuffer, unsigned int * apuiInitFence);
extern void * MemoryManager_Allocate(MemoryManager *self, unsigned __int64 aSize, unsigned int auiAlignment, bool abAlignmentRequired);
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
};
extern const NiPoint3 NiPoint3_ZERO;

class BGSStaticCollection {
public:
    struct REF_COL_DATA {
        NiPoint3 location;
        NiPoint3 angle;
        float scale;
        REF_COL_DATA() : location(NiPoint3_ZERO), angle(NiPoint3_ZERO), scale(-1.0f) {}
        bool operator==(const REF_COL_DATA& rhs) const { return memcmp(this, &rhs, sizeof(REF_COL_DATA)) == 0; }
    };
};

template <>
class BSSimpleList<BGSStaticCollection::REF_COL_DATA> {
public:
    typedef BGSStaticCollection::REF_COL_DATA T;
    T m_item;
    BSSimpleList* m_pkNext;

    BSSimpleList(const T& item) : m_item(item), m_pkNext(0) {}
    static void* operator new(size_t n) {
        if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate((MemoryManager*)MemoryManager_Instance_cbuffer, n, 0, false);
    }

    void AddHead(const T& item, BSSimpleList* (*apAllocateFn)(T, void*), void* apArg);
};

// src: PC_PDB_2019 0x140303dc0
void BSSimpleList<BGSStaticCollection::REF_COL_DATA>::AddHead(const T& item, BSSimpleList* (*apAllocateFn)(T, void*), void* apArg) {
    if (item == T())
        return;
    if (!(m_item == T())) {
        BSSimpleList* pNode;
        if (apAllocateFn)
            pNode = apAllocateFn(m_item, apArg);
        else
            pNode = new BSSimpleList(m_item);
        pNode->m_pkNext = m_pkNext;
        m_pkNext = pNode;
    }
    m_item = item;
}
