// Functions of shared/pathfinding/searches/PathingRequestCover in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "NiPointer.h"
#include "shared/BSPathingStreamRead.h"

// @f4 0x140791610  shared/pathfinding/searches/PathingRequestCover.cpp:240
namespace ns_PathingCoverLocation_GetDynamicCoverObstacleTimeStamp {
// The reference count shared by the engine's intrusively counted classes.
class BSIntrusiveRefCounted
{
public:
    void IncRef() { _InterlockedIncrement(&iRefCount); }
    unsigned int DecRef() { return _InterlockedDecrement(&iRefCount); }

    long iRefCount;
};

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Release(T* apObject)
    {
        if (apObject->DecRef() == 0)
            delete apObject;
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject)
            RefManager::Release(pObject);
    }
    T* operator->() const { return pPtr; }

    T* pPtr;
};


// src: PC_PDB_2019 names (BSNavmeshObstacleData, BSNavmesh::GetObstacleForTriangle); time stamp offset from the game code
class BSNavmeshObstacleData : public NiRefObject
{
public:
    char cObstacleData[0x100];
    unsigned long long uiTimeStamp;   // 0x110
};

class BSNavmesh : public BSIntrusiveRefCounted
{
public:
    virtual ~BSNavmesh();
    bool GetObstacleForTriangle(unsigned short ausTriangle, NiPointer<BSNavmeshObstacleData>& arspObstacle) const;
};

// src: PC_PDB_2019 (BSPathingLocation::GetNavMesh); its fields are not in the facts yet
class BSPathingLocation
{
public:
    bool GetNavMesh(BSTSmartPointer<BSNavmesh>& arspNavmesh) const;

    char cLocationData[0x28];
    unsigned short usTriangle;        // 0x28: the navmesh triangle the location lies on
};

// src: PC_PDB_2019 (PathingCoverLocation layout)
class PathingCoverLocation : public BSPathingLocation
{
public:
    virtual ~PathingCoverLocation();

    unsigned long long GetDynamicCoverObstacleTimeStamp();

    NiPoint3 LeftVertex;              // 0x38
    NiPoint3 RightVertex;             // 0x44
    NiPoint3 EdgeDirection;           // 0x50
    unsigned char cCoverHeight;       // 0x5c
    bool bStandCover;
    bool bHigherThanCrouch;
    bool bLeftEdgeOpen;
    bool bRightEdgeOpen;
    unsigned char cEdge;
    unsigned char cState;
};

// src: PC_PDB_2019 0x140791610
unsigned long long PathingCoverLocation::GetDynamicCoverObstacleTimeStamp()
{
    BSTSmartPointer<BSNavmesh> spnavMesh;
    if (GetNavMesh(spnavMesh))
    {
        NiPointer<BSNavmeshObstacleData> spObstacle;
        if (spnavMesh->GetObstacleForTriangle(usTriangle, spObstacle))
            return spObstacle->uiTimeStamp;
    }
    return (unsigned long long)-1;
}
}   // namespace ns_PathingCoverLocation_GetDynamicCoverObstacleTimeStamp

// @f4 0x1407916c0  shared/pathfinding/searches/PathingRequestCover.cpp:221
namespace ns_PathingCoverLocation_CheckDynamicCoverValid {

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    T* m_pObject;
};

class BSNavmeshObstacleData : public NiRefObject {
public:
    // Fields +0x10..+0x108: meaning unknown.
    uint64_t uiUnknown10, uiUnknown18, uiUnknown20, uiUnknown28, uiUnknown30, uiUnknown38, uiUnknown40, uiUnknown48;
    uint64_t uiUnknown50, uiUnknown58, uiUnknown60, uiUnknown68, uiUnknown70, uiUnknown78, uiUnknown80, uiUnknown88;
    uint64_t uiUnknown90, uiUnknown98, uiUnknownA0, uiUnknownA8, uiUnknownB0, uiUnknownB8, uiUnknownC0, uiUnknownC8;
    uint64_t uiUnknownD0, uiUnknownD8, uiUnknownE0, uiUnknownE8, uiUnknownF0, uiUnknownF8, uiUnknown100, uiUnknown108;
    uint64_t uiUnknown110; // meaning unknown; compared with the cover's last moved time
};

class BSNavmesh {
public:
    virtual ~BSNavmesh();
    long uiRefCount;

    bool GetObstacleForTriangle(unsigned short asTriangle, NiPointer<BSNavmeshObstacleData>& aspObstacle) const;
};

// Same shape as the game's out-of-line Release copies: decrement, delete at zero.
template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Release(T* apPtr)
    {
        if (apPtr && _InterlockedDecrement(&apPtr->uiRefCount) == 0)
            delete apPtr;
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        if (pPtr)
            RefManager<T>::Release(pPtr);
    }
    T* pPtr;
};


class BSPathingLocation {
public:
    // 0x30 bytes; PathingCoverLocation keeps it at +0x08, after its vtable pointer
    unsigned long long uiUnknown00; // meaning unknown
    unsigned long long uiUnknown08; // meaning unknown
    unsigned long long uiUnknown10; // meaning unknown
    unsigned long long uiUnknown18; // meaning unknown
    unsigned long long uiUnknown20; // meaning unknown
    unsigned short sTriangle; // name reasoned: passed as the triangle to GetObstacleForTriangle

    bool GetNavMesh(BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>& aspNavMesh) const;
};

class PathingCoverLocation : public BSPathingLocation {
public:
    virtual void Read(BSPathingStreamRead& aStream);
    bool CheckDynamicCoverValid(unsigned int aiLastMovedTime);
};

// src: PC_PDB_2019 0x1407916c0
bool PathingCoverLocation::CheckDynamicCoverValid(unsigned int aiLastMovedTime)
{
    BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> spnavMesh;
    if (GetNavMesh(spnavMesh)) {
        NiPointer<BSNavmeshObstacleData> spObstacle;
        if (spnavMesh.pPtr->GetObstacleForTriangle(sTriangle, spObstacle)
            && spObstacle.m_pObject->uiUnknown110 == aiLastMovedTime)
            return true;
    }
    return false;
}
}   // namespace ns_PathingCoverLocation_CheckDynamicCoverValid
