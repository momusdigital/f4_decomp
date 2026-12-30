#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#include "BSPointerHandle.h"
#include "TESObjectREFR.h"
#include "BSExtraData.h"
#include "BSIntrusiveRefCounted.h"
#include "BSTArray_inst.h"
#include "NiPointer.h"
#include <string.h>
#include "shared/BSNavmeshEdgeExtraInfo.h"
#include "shared/NoOpPreviousValueFunctor.h"
#include "shared/TESChildCell.h"

class NavMesh;
struct NAVMESH_PORTAL {
    union { unsigned int NavMeshID; NavMesh* pNavMesh; };
    unsigned short iTriIndex;
};
class ExtraNavMeshPortal : public BSExtraData {
public:
    NAVMESH_PORTAL Portal;
};
class ExtraDataList {
public:
    ExtraNavMeshPortal* GetNavMeshPortal();
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > DoorHandle;
class PathingDoor {
public:
    DoorHandle QDoor() const;
};

template <class H> class BSPointerHandleManager {
  public:
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// The handle lookup takes the input handle and output reference without a manager object.
// @f4-second-body 0x14000ac90
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const DoorHandle &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut) {
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<TESObjectREFR *>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
            (spSmartPointerOut->m_uiRefCount >> 11) != iIndex)
            spSmartPointerOut = nullptr;
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut != nullptr;
}

struct BSNavmeshTriangleDoorPortal {
    PathingDoor* spDoor;
    unsigned short iOwningTriangleIndex;
};

struct BSNavmeshTriangle {
    unsigned short Vertices[3], Triangles[3];
    float fHeight;
    unsigned int TriangleFlags;
    unsigned char ucTraversalFlags;

    unsigned int GetFlags() const { return TriangleFlags; }
    void SetFlags(unsigned int flags) { TriangleFlags = flags; }
    static unsigned int EdgeMask(int edge) { return 1 << edge; }
    bool HasExtraEdges() const { return (GetFlags() & 7) != 0; }
    bool IsDoorPortal() const { return (GetFlags() & 0x400) > 0; }
    unsigned short GetTriangle(int edge) const { return Triangles[edge]; }
    bool HasExtraEdge(int edge) const { return (GetFlags() & EdgeMask(edge)) != 0; }
    void SetTriangle(int edge, unsigned short triangle, bool extra = false) {
        if (extra)
            SetFlags(GetFlags() | EdgeMask(edge));
        else
            SetFlags(GetFlags() & ~EdgeMask(edge));
        Triangles[edge] = triangle;
    }
};

template<class T> struct MeshArray : BSTArray<T, BSTArrayHeapAllocator> {
    unsigned int GetSize() const { return size; }
    T& operator[](unsigned int index) { return static_cast<T*>(data)[index]; }
    __forceinline void RemoveAt(unsigned int index) {
        unsigned int after = size - index - 1;
        unsigned int count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(T));
        --size;
    }
};

namespace BSCRC32 {
    void GenerateCRC(unsigned int& aiCRC, unsigned int auiData, unsigned int aInitialValue);
}
struct CoverEntry {
    unsigned short key, value;
    CoverEntry* next;
};
struct CoverTable;
// The cover insertion passes the table, entry buffer and hash before the two word references.
extern bool BSTScatterTableKernel_SetAt_ushort_NoOpPreviousValueFunctor(CoverTable*, CoverEntry*, unsigned int, const unsigned short&,
                          const unsigned short&, NoOpPreviousValueFunctor&);
// Rehash receives the same cover table as the insertion.
extern void BSTScatterTableBase_Rehash_ushort_BSTScatterTableHeapAllocator(CoverTable*);

struct CoverTable {
    unsigned int growSize, capacity, freeCount, lastFree;
    CoverEntry* sentinel;
    void* allocator;
    CoverEntry* entries;

    static unsigned int Hash(unsigned short key) {
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, key, 0);
        return crc;
    }

    __forceinline bool Remove(const unsigned short& key, unsigned short& value) {
        unsigned int hash = Hash(key);
        if (!entries)
            return false;
        CoverEntry* entry = entries + (hash & (capacity - 1));
        if (!entry->next)
            return false;
        CoverEntry* previous = 0;
        do {
            if (entry->key == key) {
                CoverEntry* next = entry->next;
                value = entry->value;
                if (next == sentinel) {
                    if (previous)
                        previous->next = sentinel;
                    entry->next = 0;
                } else {
                    entry->next = 0;
                    memcpy_s(entry, sizeof(*entry), next, sizeof(*next));
                    next->next = 0;
                }
                ++freeCount;
                return true;
            }
            previous = entry;
            entry = entry->next;
        } while (entry != sentinel);
        return false;
    }
    __forceinline void SetAt(const unsigned short& key, const unsigned short& value) {
        unsigned int hash = Hash(key);
        NoOpPreviousValueFunctor previous;
        while (!BSTScatterTableKernel_SetAt_ushort_NoOpPreviousValueFunctor(this, entries, hash, key, value, previous))
            BSTScatterTableBase_Rehash_ushort_BSTScatterTableHeapAllocator(this);
    }
};

struct PrecutUpdate {
    unsigned short& aiTri;
    unsigned int& itriSize;
};
typedef BSTArray<unsigned short, BSTArrayHeapAllocator> TriangleIndices;
// The callback receives the two captured indices by reference, then the key and triangle list.
extern int NavMesh_lambda_fcdff03b_operator_call(PrecutUpdate*, unsigned int, TriangleIndices*);
struct PrecutTable {
    struct Entry { unsigned int key; TriangleIndices* value; Entry* next; };
    void* policy;
    unsigned int growSize, capacity, freeCount, lastFree;
    Entry* sentinel;
    void* allocator;
    Entry* entries;

    static bool Empty(Entry* it, Entry* end) { return it < end && !it->next; }
    __forceinline void ForEach(PrecutUpdate& update) {
        Entry* it = 0;
        Entry* limit = 0;
        if (entries) {
            it = entries;
            limit = it + capacity;
            while (Empty(it, limit))
                ++it;
        }
        Entry* end = entries ? entries + capacity : 0;
        int result = 1;
        while (it != end && result == 1) {
            result = NavMesh_lambda_fcdff03b_operator_call(&update, it->key, it->value);
            do {
                ++it;
            } while (it < limit && !it->next);
        }
    }
};

class BSNavmesh : public BSIntrusiveRefCounted {
public:
    virtual ~BSNavmesh();
    unsigned int GetTriangleCount() const { return Triangles.GetSize(); }
    BSNavmeshTriangle& GetTriangle(unsigned int index) { return Triangles[index]; }
    BSNavmeshTriangleDoorPortal& GetDoorPortal(unsigned int index) { return DoorPortals[index]; }

    int GetDoorPortalArrayIndex(unsigned short aiTriangleIndex) const;
    void CreateGrid();

    MeshArray<struct BSNavmeshVertex> Vertices;
    MeshArray<BSNavmeshTriangle> Triangles;
    MeshArray<BSNavmeshEdgeExtraInfo> ExtraEdgeInfo;
    MeshArray<BSNavmeshTriangleDoorPortal> DoorPortals;
    MeshArray<struct BSNavmeshClosedDoorInfo> ClosedDoors;
    MeshArray<struct BSNavmeshCoverEdge> CoverArray;
    void* coverPolicy;
    CoverTable CoverMap;
    unsigned char MeshGrid[48];
    MeshArray<class BSNavmeshObstacleUndoData*> Obstacles;
    void* pTriangleToObstacleMap;
    MeshArray<unsigned short> ObstaclePOVs;
    PrecutTable Precuts;
};
class NavMesh : public TESForm, public TESChildCell, public BSNavmesh {
public:
    virtual ~NavMesh();
    void DeleteDoorPortalFromArray(unsigned int aiIndex);
    void DeleteTriangle(unsigned short aiTri);
    __forceinline void RemoveDoorPortals(unsigned short aiTri) {
        int index;
        while ((index = GetDoorPortalArrayIndex(aiTri)) != -1)
            DeleteDoorPortalFromArray(index);
        GetTriangle(aiTri).TriangleFlags &= ~0x400u;
    }
};
// The portal repair receives the address of a single owning pointer.
extern void NavMesh_FixPortalsFromTriangleRemoval(NavMesh*& apNavmesh, unsigned short aTriIndex);

static inline void UpdateDoorTriangle(const DoorHandle& handle, const unsigned short& aiTri) {
    NiPointer<TESObjectREFR> spdoor;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(handle, spdoor);
    if (spdoor) {
        ExtraNavMeshPortal* portal = spdoor->spExtraList.pPtr->GetNavMeshPortal();
        if (portal)
            portal->Portal.iTriIndex = aiTri;
    }
}

// src: PC_PDB_2019 0x14073dc30
void NavMesh::DeleteTriangle(unsigned short aiTri)
{
    if (GetTriangle(aiTri).HasExtraEdges()) {
        for (int edge = 0; edge < 3; ++edge) {
            if (!GetTriangle(aiTri).HasExtraEdge(edge))
                continue;
            unsigned int removed = GetTriangle(aiTri).GetTriangle(edge);
            ExtraEdgeInfo.RemoveAt(removed);
            unsigned int last = ExtraEdgeInfo.GetSize();
            if (removed != last) {
                unsigned int count = GetTriangleCount();
                for (unsigned int i = 0; i < count; ++i) {
                    if (GetTriangle(i).HasExtraEdges()) {
                        for (int j = 0; j < 3; ++j) {
                            if (GetTriangle(i).HasExtraEdge(j) && GetTriangle(i).GetTriangle(j) == last) {
                                GetTriangle(i).SetTriangle(j, GetTriangle(aiTri).GetTriangle(edge), true);
                                break;
                            }
                        }
                    }
                }
            }
        }
    }
    if (GetTriangle(aiTri).IsDoorPortal()) {
        RemoveDoorPortals(aiTri);
    }
    Triangles.RemoveAt(aiTri);
    unsigned int doors = DoorPortals.GetSize();
    unsigned int itriSize = GetTriangleCount();
    if (doors > 0) {
        for (unsigned int i = 0; i < doors; ++i) {
            if (GetDoorPortal(i).iOwningTriangleIndex == itriSize) {
                GetDoorPortal(i).iOwningTriangleIndex = aiTri;
                UpdateDoorTriangle(GetDoorPortal(i).spDoor->QDoor(), aiTri);
            }
        }
    }
    for (unsigned int edge = 0; edge < 3; ++edge) {
        unsigned short uscoverIndex;
        if (CoverMap.Remove(static_cast<unsigned short>((itriSize << 2) | edge), uscoverIndex)) {
            unsigned short usnewEdgeKey = static_cast<unsigned short>((aiTri << 2) | edge);
            CoverMap.SetAt(usnewEdgeKey, uscoverIndex);
        }
    }
    for (unsigned int i = 0; i < itriSize; ++i)
        for (int j = 0; j < 3; ++j)
            if (!GetTriangle(i).HasExtraEdge(j) && GetTriangle(i).GetTriangle(j) == aiTri)
                GetTriangle(i).SetTriangle(j, 0xffff);
    for (unsigned int i = 0; i < itriSize; ++i)
        for (int j = 0; j < 3; ++j)
            if (!GetTriangle(i).HasExtraEdge(j) && GetTriangle(i).GetTriangle(j) == itriSize)
                GetTriangle(i).SetTriangle(j, aiTri);

    PrecutUpdate update = { aiTri, itriSize };
    Precuts.ForEach(update);
    NavMesh* navMeshPtr = this;
    _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount));
    NavMesh_FixPortalsFromTriangleRemoval(navMeshPtr, aiTri);
    CreateGrid();
    if (DecRef() == 0)
        delete this;
}
