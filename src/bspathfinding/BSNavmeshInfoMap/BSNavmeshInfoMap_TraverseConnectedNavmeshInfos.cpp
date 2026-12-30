#include "f4_common.h"
#include <intrin.h>
#include <new>
#include "MemoryManager.h"
#include "BSTArray_inst.h"
#include "BSPathingLocation.h"
#include "types/ScrapHeap.h"


extern int BSsprintf(char* apDest, size_t auiSize, const char* apFormat, ...);

// A doubly linked list on the thread's scrap heap. The end node is made on first use.
template <class T>
class BSScrapList {
public:
    struct Node {
        Node* pNext;
        Node* pPrev;
        T Item;
    };

    BSScrapList() : pEnd(0) {}
    __forceinline ~BSScrapList()
    {
        if (pEnd) {
            Clear();
            Free(pEnd);
        }
    }

    static Node* Alloc() { return static_cast<Node*>(MemoryManager::Instance().GetThreadScrapHeap()->Allocate(sizeof(Node), 8)); }
    static void Free(Node* apNode) { MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(apNode); }

    bool IsEmpty() const { return !pEnd || pEnd->pNext == pEnd; }
    T& Front() { return pEnd->pNext->Item; }

    __forceinline void PushBack(const T& arItem)
    {
        if (!pEnd) {
            pEnd = Alloc();
            if (!pEnd)
                return;
            pEnd->pNext = pEnd;
            pEnd->pPrev = pEnd;
        }
        Node* pnode = Alloc();
        if (pnode) {
            new (&pnode->Item) T(arItem);
            pnode->pNext = pEnd;
            pnode->pPrev = pEnd->pPrev;
            pEnd->pPrev->pNext = pnode;
            pEnd->pPrev = pnode;
        }
    }

    __forceinline void PopFront()
    {
        Node* pnode = pEnd->pNext;
        pnode->pPrev->pNext = pnode->pNext;
        pnode->pNext->pPrev = pnode->pPrev;
        pnode->pPrev = 0;
        pnode->pNext = 0;
        Free(pnode);
    }

    __forceinline void Clear()
    {
        Node* pnode = pEnd->pNext;
        while (pnode != pEnd) {
            Node* pnext = pnode->pNext;
            Free(pnode);
            pnode = pnext;
        }
        pEnd->pPrev = pEnd;
        pEnd->pNext = pEnd;
    }

    Node* pEnd;
};

template <class T, template<class> class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arOther)
    {
        T* pObject = arOther.pPtr;
        pPtr = pObject;
        if (arOther.pPtr)
            _InterlockedIncrement(&pObject->uiRefCount);
    }
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject && _InterlockedDecrement(&pObject->uiRefCount) == 0)
            delete pObject;
    }
    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }

    T* pPtr;
};

// The location is constructed before the door tests and destroyed after visiting it.
extern void BSPathingLocation_ctor(BSPathingLocation* self);
extern void BSPathingLocation_dtor(BSPathingLocation* self);
extern bool BSPathingLocation_ResolveNavMeshInfoOnly(BSPathingLocation* self);
extern const BSNavmeshInfo* BSPathingLocation_GetBestNavMeshInfo(const BSPathingLocation* self);

class BSPathingDoor {
public:
    virtual ~BSPathingDoor();
    virtual void GetType();
    virtual void GetNumericID();
    virtual void Write();
    virtual void Read();
    virtual void FixupNumericID();
    virtual void IsOpen();
    virtual void IsClosed();
    virtual void IsOpening();
    virtual void IsClosing();
    virtual void GetThisSideDoorLoc();
    virtual bool GetLocation(BSPathingLocation& arLocation) const;
    virtual void GetThisSideHeading();
    virtual void GetOtherSideHeading();
    virtual void GetApproachDistance();
    virtual void GetAdditionalPathingCost();
    virtual bool GetMatchingDoor(BSTSmartPointer<BSPathingDoor>& arspDoor) const;
    virtual bool IsSameDoor(const BSTSmartPointer<BSPathingDoor>& arspDoor) const;
    virtual void PrintDebugText(char* apBuffer, unsigned int auiMaxSize) const;

    long uiRefCount;
};

static inline bool IsSameDoor(const BSTSmartPointer<BSPathingDoor>& arspDoor, BSTSmartPointer<BSPathingDoor> aspOther)
{
    return arspDoor->IsSameDoor(aspOther);
}

static inline void PrintDoorDebugText(BSPathingDoor* apDoor, char* apBuffer, unsigned int auiMaxSize)
{
    if (apDoor)
        apDoor->PrintDebugText(apBuffer, auiMaxSize);
    else
        BSsprintf(apBuffer, auiMaxSize, "<Unknown Door>");
}

class BSNavmeshInfo {
public:
    void PrintDebugText(char* apBuffer, unsigned int auiMaxSize) const;

    unsigned short GetConnectionCount() const { return static_cast<unsigned short>(usAdjacentMeshCount + AdjacentDynamicMeshesA.size); }
    unsigned int GetConnection(unsigned short ausIndex) const
    {
        unsigned int id = 0;
        if (ausIndex < usAdjacentMeshCount) {
            if (pAdjacentMeshesA)
                id = pAdjacentMeshesA[ausIndex];
        } else {
            unsigned short index = ausIndex - usAdjacentMeshCount;
            if (index < AdjacentDynamicMeshesA.size)
                id = static_cast<const unsigned int*>(AdjacentDynamicMeshesA.data)[index];
        }
        return id;
    }

    unsigned int NavMeshID;
    NiPoint3 ApproxLocation;
    BSTSmartPointer<BSPathingDoor>* pConnectedDoorsA;
    unsigned int* pAdjacentMeshesA;
    BSTArray<unsigned int, BSTArrayHeapAllocator> AdjacentDynamicMeshesA;
    unsigned short usConnectedDoorCount;
    unsigned short usAdjacentMeshCount;
    float fPreferredPercent;
    class BSNavmesh* pNavMesh;
    class BSCompressedNavmeshBounds* pBounds;
    BSTSmartPointer<BSPathingCell> spCell;
    unsigned short usPreferredStartIndex;
    unsigned char uiFlags;
};

class BSNavmeshInfoMap {
public:
    struct IRecursiveVisitor {
        virtual ~IRecursiveVisitor();
        virtual int VisitConnection(const BSNavmeshInfo* apFrom, const BSNavmeshInfo* apTo, bool abPreferred);
        virtual int VisitDoor(const BSNavmeshInfo* apFrom, BSPathingDoor* apDoor, BSPathingDoor* apMatchingDoor, const BSNavmeshInfo* apTo);
    };

    virtual ~BSNavmeshInfoMap();
    virtual void GetNavMeshInfoFixID();
    virtual const BSNavmeshInfo* GetNavmeshInfo(unsigned int auiID);

    void TraverseConnectedNavmeshInfos(const BSNavmeshInfo& arStartInfo, IRecursiveVisitor& arVisitor);
};

// src: PC_PDB_2019 0x1425140b0
void BSNavmeshInfoMap::TraverseConnectedNavmeshInfos(const BSNavmeshInfo& arStartInfo, IRecursiveVisitor& arVisitor)
{
    BSScrapList<const BSNavmeshInfo*> pending;
    pending.PushBack(&arStartInfo);
    while (!pending.IsEmpty()) {
        const BSNavmeshInfo* pinfo = pending.Front();
        pending.PopFront();
        for (unsigned short i = 0; i < pinfo->GetConnectionCount(); ++i) {
            const BSNavmeshInfo* pconnected = GetNavmeshInfo(pinfo->GetConnection(i));
            if (pconnected) {
                if (arVisitor.VisitConnection(pinfo, pconnected, i >= arStartInfo.usPreferredStartIndex) == 1)
                    pending.PushBack(pconnected);
            } else {
                char navmeshInfoBuffer[260];
                pinfo->PrintDebugText(navmeshInfoBuffer, 260);
            }
        }
        for (unsigned short door = 0; door < pinfo->usConnectedDoorCount; ++door) {
            BSTSmartPointer<BSPathingDoor> spdoor(pinfo->pConnectedDoorsA[door]);
            bool bduplicate = false;
            for (unsigned short other = 0; other < door && !bduplicate; ++other) {
                if (IsSameDoor(pinfo->pConnectedDoorsA[other], spdoor))
                    bduplicate = true;
            }
            if (bduplicate) {
                char navmeshInfoBuffer[260];
                char doorBuffer[260];
                pinfo->PrintDebugText(navmeshInfoBuffer, 260);
                PrintDoorDebugText(spdoor, doorBuffer, 260);
            } else {
                BSTSmartPointer<BSPathingDoor> spmatchingDoor;
                BSPathingLocation matchingDoorLoc;
                BSPathingLocation_ctor(&matchingDoorLoc);
                if (spdoor && spdoor->GetLocation(matchingDoorLoc) &&
                    spdoor->GetMatchingDoor(spmatchingDoor) && BSPathingLocation_ResolveNavMeshInfoOnly(&matchingDoorLoc)) {
                    const BSNavmeshInfo* pconnected = BSPathingLocation_GetBestNavMeshInfo(&matchingDoorLoc);
                    if (pconnected) {
                        if (arVisitor.VisitDoor(pinfo, spdoor, spmatchingDoor, pconnected) == 1)
                            pending.PushBack(pconnected);
                    }
                } else {
                    char navmeshInfoBuffer[260];
                    char doorBuffer[260];
                    char matchingDoorBuffer[260];
                    pinfo->PrintDebugText(navmeshInfoBuffer, 260);
                    PrintDoorDebugText(spdoor, doorBuffer, 260);
                    PrintDoorDebugText(spmatchingDoor, matchingDoorBuffer, 260);
                }
                BSPathingLocation_dtor(&matchingDoorLoc);
            }
        }
    }
}
