// Functions of game/ai/combat/CombatBehaviorChargingMovement in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSIntrusiveRefCounted.h"
#include "NiPoint3.h"
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "types/BSNavmeshVertex.h"
#include "types/BSTObjectArenaScrapAlloc.h"

// @f4 0x140874260  game/ai/combat/CombatTunnelPath.inl:34
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace ns_CombatPathingSearchPolicyTunnel_GetNodeConnections_CombatPathingSearchPolicyCharge {
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

// src: PC_PDB_2019 (BSTArray<T, Allocator>; the members used here)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->data)[auiIndex]; }

    template <class A, class B>
    uint32_t Add(A a, B b);
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

template <class A, class B>
struct BSTTuple
{
    A first;
    B second;
};

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount)
template <class T>
struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 (BSTSmartPointer<T, RefManager>)
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }

    T* pPtr;
};


// src: PC_PDB_2019 (BSNavmeshTriangle, 24 bytes)
struct BSNavmeshTriangle
{
    // Flag 6 of the triangle flags.  src: reasoned name
    bool IsTunnelable() const { return static_cast<bool>((TriangleFlags >> 6) & 1); }

    unsigned short Vertices[3];   // 0x00
    unsigned short Triangles[3];  // 0x06
    float fHeight;                // 0x0c
    unsigned int TriangleFlags;   // 0x10
    unsigned char ucTraversalFlags;   // 0x14
};

// src: PC_PDB_2019 (BSNavmesh, 520 bytes): Vertices at 0x10, Triangles at 0x28
class BSNavmesh : public BSIntrusiveRefCounted
{
public:
    virtual ~BSNavmesh();

    BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator> Vertices;      // 0x10
    BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> Triangles;   // 0x28
};

// src: PC_PDB_2019 (BSFastNavmeshTriHandle)
struct BSFastNavmeshTriHandle
{
    BSFastNavmeshTriHandle() : pNavmesh(0), usTriangle(0xFFFF) {}
    BSFastNavmeshTriHandle(BSNavmesh* apNavmesh) : pNavmesh(apNavmesh) {}
    BSFastNavmeshTriHandle(bool) {}
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& aRhs) : pNavmesh(aRhs.pNavmesh), usTriangle(aRhs.usTriangle) {}

    BSNavmesh* pNavmesh;        // 0x00
    unsigned short usTriangle;  // 0x08
};

// src: PC_PDB_2019 (BSFastNavmeshEdgeHandle)
struct BSFastNavmeshEdgeHandle : public BSFastNavmeshTriHandle
{
    BSFastNavmeshEdgeHandle() : iEdgeIndex(0xFFFF) {}

    int iEdgeIndex;  // 0x10
};

// src: PC_PDB_2019 (BSFastNavmeshTriLocation)
struct BSFastNavmeshTriLocation : public BSFastNavmeshTriHandle
{
    BSFastNavmeshTriLocation() : BSFastNavmeshTriHandle(false) {}
    BSFastNavmeshTriLocation(BSNavmesh* apNavmesh) : BSFastNavmeshTriHandle(apNavmesh) {}
    NiPoint3 Location;  // 0x10
};

// src: PC_PDB_2019 (CombatFlagsT<char>)
template <class T>
struct CombatFlagsT
{
    T Flags;
};

// src: PC_PDB_2019 (CombatNavmeshSearchNode, 40 bytes)
class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation
{
public:
    CombatNavmeshSearchNode(BSNavmesh* apNavmesh, unsigned short ausTriangle, const NiPoint3& arLocation, char acFlags) : fDistance(0), usUserData(0), ucGoalIndex(0)
    {
        pNavmesh = apNavmesh;
        usTriangle = ausTriangle;
        Location = arLocation;
        Flags.Flags = acFlags;
    }
    CombatNavmeshSearchNode(BSNavmesh* apNavmesh, unsigned short ausTriangle, const NiPoint3& arLocation, bool abPreferred) : fDistance(0), usUserData(0), ucGoalIndex(0)
    {
        pNavmesh = apNavmesh;
        usTriangle = ausTriangle;
        Location = arLocation;
        Flags.Flags = abPreferred ? 4 : 0;
    }
    CombatNavmeshSearchNode(BSNavmesh* apNavmesh, unsigned short ausTriangle, const NiPoint3& arLocation) : fDistance(0), usUserData(0), ucGoalIndex(0)
    {
        pNavmesh = apNavmesh;
        usTriangle = ausTriangle;
        Location = arLocation;
        Flags.Flags = 0;
    }
    CombatNavmeshSearchNode& SetFlags(bool abPreferred)
    {
        Flags.Flags = abPreferred ? 4 : 0;
        return *this;
    }
    CombatNavmeshSearchNode(const BSFastNavmeshTriLocation& arLocation, char acFlags) : BSFastNavmeshTriLocation(arLocation), fDistance(0), usUserData(0), ucGoalIndex(0)
    {
        Flags.Flags = acFlags;
    }

    float fDistance;              // 0x20
    unsigned short usUserData;    // 0x24
    unsigned char ucGoalIndex;    // 0x26
    CombatFlagsT<char> Flags;     // 0x27
};

// src: PC_PDB_2019 (AStarNode<T, L>; the members used here)
template <class T, class L>
class AStarNode
{
public:
    float fCost;       // 0x00
    float fHeuristic;  // 0x04
    T NodeData;        // 0x08
};

extern unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType;   // the sphere's shape type

namespace CombatMathUtilities
{
// src: PC_PDB_2019 (CombatMathUtilities::Sphere): a shape at a centre with a radius
struct Sphere
{
    Sphere(const NiPoint3& arCenter, float afRadius) : usUnknown00(0), ucType(CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType), ucUnknown03(0), Center(arCenter), fRadius(afRadius) {}

    unsigned short usUnknown00;  // meaning unknown
    unsigned char ucType;
    unsigned char ucUnknown03;   // meaning unknown
    NiPoint3 Center;
    float fRadius;
};

class GenericShape;
}

// Tests each preferred shape against the sphere.  src: PC_PDB_2019 (lambda of CombatPathingSearchArea::CheckLocation)
struct lambda_d7f309108005e42297cc784045c26c59
{
    lambda_d7f309108005e42297cc784045c26c59(const CombatMathUtilities::Sphere& arSphere) : kSphere(arSphere) {}

    const CombatMathUtilities::Sphere& kSphere;
};

template <int N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t uiAllocSize;
    union
    {
        void* pHeapBuffer;
        char cLocalBuffer[N];
    };
};

class CombatMathUtilities_GenericShapeArraySmall320 : public BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> >
{
public:
    // src: PC_PDB_2019 (BSTArray<GenericShape, BSTSmallArrayHeapAllocator<320> >::ForEach<lambda_d7f3...>)
    int BSTArray_ForEach_lambda_d7f30910(const lambda_d7f309108005e42297cc784045c26c59& arFunctor) const;
};

// src: PC_PDB_2019 (CombatPathingSearchArea)
class CombatPathingSearchArea
{
public:
    virtual ~CombatPathingSearchArea();

    // src: PC_PDB_2019 0x14086c1f0 (kept copy)
    bool CheckLocation(const NiPoint3& arLocation, float afRadius) const
    {
        CombatMathUtilities::Sphere kSphere(arLocation, afRadius);
        return Shapes.BSTArray_ForEach_lambda_d7f30910(lambda_d7f309108005e42297cc784045c26c59(kSphere)) == 1;
    }
    bool CheckPreferredLocation(const NiPoint3& arLocation, float afRadius) const;

    void* pUnknown08;                                       // 0x08
    CombatMathUtilities_GenericShapeArraySmall320 Shapes;   // 0x10
};

// src: PC_PDB_2019 (CombatPathingRequest, 360 bytes; BSPathingRequest is its first 320): the members used here
class CombatPathingRequest
{
public:
    char pad000[0x58];
    NiPoint3 GoalLocation;               // 0x58 (Goal's BSPathingLocation)
    char pad064[0x82 - 0x64];
    unsigned char ucGoalLocationFlags;   // 0x82
    char pad083[0xba - 0x83];
    // Flag 4 of the search flags: the tunnel search stays near the goal.  src: reasoned name
    bool IsGoalRadiusLimited() const { return static_cast<bool>((uiSearchFlags >> 4) & 1); }
    unsigned short uiSearchFlags;        // 0xba
    char pad0bc[0xc0 - 0xbc];
    float fActorRadius;                  // 0xc0
    char pad0c4[0xdc - 0xc4];
    unsigned char ucTraversalFlags;      // 0xdc
    char pad0dd[0x158 - 0xdd];
    CombatPathingSearchArea* pSearchArea;   // 0x158

    // True when the search area prefers the location.  src: reasoned name
    bool IsPreferredLocation(const NiPoint3& arLocation) const { return pSearchArea && pSearchArea->CheckPreferredLocation(arLocation, fActorRadius); }
};

// src: PC_PDB_2019 (CombatNavmeshSearch, 464 bytes): the members used here
class CombatNavmeshSearch
{
public:
    char pad000[0x170];
    BSTSmartPointer<CombatPathingRequest> spRequest;   // 0x170
};

// src: PC_PDB_2019 (CombatPathingSearchPolicy)
class CombatPathingSearchPolicy
{
public:
    CombatNavmeshSearch* pSearch;
};

// src: PC_PDB_2019 (CombatPathingSearchPolicyStandard, 24 bytes)
class CombatPathingSearchPolicyStandard : public CombatPathingSearchPolicy
{
public:
    bool GetNodeConnections(const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apNode, BSScrapArray<BSTTuple<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> >& arConnectionArray) { return false; }

    CombatPathingRequest* pRequest;   // 0x08
    bool bBackwardSearch;             // 0x10
    bool bLargeActor;                 // 0x11
    bool bCanWalk;                    // 0x12
    bool bCanSwim;                    // 0x13
    bool bCanFloat;                   // 0x14
};

// src: PC_PDB_2019 (CombatPathingSearchPolicyCharge, 88 bytes)
class CombatPathingSearchPolicyCharge : public CombatPathingSearchPolicyStandard
{
public:
    bool GetNodeConnections(const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apNode, BSScrapArray<BSTTuple<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> >& arConnectionArray);

    uint64_t spTargetLocationSearch_m_pObject;   // meaning unknown
    uint64_t spSearchData_m_pObject;   // meaning unknown
    uint64_t unk28;   // meaning unknown
    uint64_t unk30;   // meaning unknown
    uint64_t unk38;   // meaning unknown
    uint64_t NodeMap_pTerminator;   // meaning unknown
    uint64_t unk48;   // meaning unknown
    uint64_t NodeMap_pTable;   // meaning unknown
};


// src: PC_PDB_2019 (BSTObjectArena<T, Allocator, N>; layout, iterator, begin and end as the verified 0x141408290)
template <class T, class Allocator, int N>
class BSTObjectArena : public Allocator
{
public:
    struct Page
    {
        T kItems[N];
        Page* pNext;
    };

    struct Iterator
    {

        Iterator(const Iterator& aRhs) : pCurrPos(aRhs.pCurrPos), pCurrPage(aRhs.pCurrPage) {}

        bool operator!=(const Iterator& aRhs) const { return pCurrPos != aRhs.pCurrPos; }
        T& operator*() const { return *pCurrPos; }
        T* operator->() const { return pCurrPos; }
        Iterator& operator++()
        {
            ++pCurrPos;
            if (pCurrPos >= pCurrPage->kItems + N)
            {
                pCurrPage = pCurrPage->pNext;
                if (pCurrPage)
                    pCurrPos = pCurrPage->kItems;
            }
            return *this;
        }

    private:
        friend class BSTObjectArena;
        Iterator(T* apCurrPos, Page* apCurrPage) : pCurrPos(apCurrPos), pCurrPage(apCurrPage) {}

        T* pCurrPos;
        Page* pCurrPage;
    };

    BSTObjectArena() : pHead(0), ppTail(&pHead), pCurr(0), pAvail(0), pCurrAddPos(0), pCurrHeadPos(0), Size(0) {}
    ~BSTObjectArena();

    Iterator begin() const
    {
        return (pCurrHeadPos == pCurrAddPos) ? end() : Iterator(pHead ? reinterpret_cast<T*>(pCurrHeadPos) : 0, pHead);
    }

    Iterator end() const
    {
        char* pPos = pCurrAddPos;
        if (pCurr && pPos >= reinterpret_cast<char*>(pCurr->kItems + N) && pCurr->pNext)
            pPos = reinterpret_cast<char*>(pCurr->pNext->kItems);
        return Iterator(reinterpret_cast<T*>(pPos), 0);
    }

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

typedef BSTObjectArena<BSTSmartPointer<BSNavmesh>, BSTObjectArenaScrapAlloc, 32> NavmeshArena;

// src: PC_PDB_2019 (BSPathing: the navmesh access of the pathing singleton)
class BSPathing
{
public:
    virtual ~BSPathing();
    virtual void GetPotentialNavMeshInfoForLocation() = 0;
    virtual void Unknown10() = 0;
    virtual void Unknown18() = 0;
    virtual void Unknown20() = 0;
    // Collects every loaded navmesh.  src: reasoned name (slot 5)
    virtual bool GetAllLoadedNavmeshes(NavmeshArena& arNavmeshes) = 0;
};

class Pathing : public BSPathing
{
};

extern Pathing* BSTSingletonSDMBase_pinstanceS_Pathing;   // Pathing::pinstanceS (BSTSingletonSDM<Pathing>)
extern float real_7f7fffff;      // the tunnel cost limit
extern float fCombatPathingTunnelHavokSearchDistance_uValue_str;      // the tunnel search radius

inline bool CheckTraversal(const CombatPathingRequest& arRequest, unsigned char aucFlags)
{
    const bool bGround = (aucFlags & 1) != 0;
    const bool bWater = ((aucFlags >> 2) & 1) != 0;
    const unsigned char ucReq = arRequest.ucTraversalFlags;
    const bool bCanFly = ((ucReq >> 3) & 1) != 0;
    const bool bCanWalk = !((ucReq >> 4) & 1);
    const bool bCanSwim = ((ucReq >> 1) & 1) != 0;
    if ((aucFlags & 0x10) != 0 && !bCanFly)
        return false;
    if (bGround && !bCanWalk)
        return false;
    if (bWater && !bCanSwim && !bCanFly)
        return false;
    return true;
}
// src: PC_PDB_2019 (CombatPathingSearchPolicyTunnel<P>)
template <class P>
class CombatPathingSearchPolicyTunnel : public P
{
public:
    bool GetNodeConnections(const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apNode, BSScrapArray<BSTTuple<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> >& arConnectionArray);

    float fTunnelCost;
    bool bTunneled;
};

template <class P>
bool CombatPathingSearchPolicyTunnel<P>::GetNodeConnections(const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apNode, BSScrapArray<BSTTuple<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> >& arConnectionArray)
{
    if (!bTunneled && fTunnelCost < real_7f7fffff && apNode->NodeData.pNavmesh->Triangles[apNode->NodeData.usTriangle].IsTunnelable())
    {
        CombatPathingRequest* pRequest = this->pSearch->spRequest;
        if (!(pRequest->IsGoalRadiusLimited() && (pRequest->ucGoalLocationFlags & 2) > 0))
        {
            NavmeshArena navmeshArray;
            BSTSingletonSDMBase_pinstanceS_Pathing->GetAllLoadedNavmeshes(navmeshArray);
            for (NavmeshArena::Iterator it = navmeshArray.begin(), itEnd = navmeshArray.end(); it != itEnd; ++it)
            {
                for (unsigned short i = 0; i < (*it)->Triangles.size; ++i)
                {
                    BSTSmartPointer<BSNavmesh>& sp = *it;
                    BSNavmesh* pNavmesh = sp;
                    const BSNavmeshTriangle& rTriangle = sp->Triangles[i];
                    if (!rTriangle.IsTunnelable())
                        continue;
                    if (pNavmesh == apNode->NodeData.pNavmesh && i == apNode->NodeData.usTriangle)
                        continue;
                    if (!CheckTraversal(*pRequest, rTriangle.ucTraversalFlags))
                        continue;
                    // Q14: the vertex array read through the smart pointer, the triangle through the raw pointer (decides the index register)
                    const BSNavmeshVertex* pVertices = &sp->Vertices[0];
                    const BSNavmeshTriangle& rCenterTriangle = pNavmesh->Triangles[i];
                    BSFastNavmeshTriLocation triangleLocation(pNavmesh);
                    const NiPoint3& kV0 = pVertices[rCenterTriangle.Vertices[0]].Location;
                    // Q14: the triangle index stored after the first vertex is located (store order)
                    triangleLocation.usTriangle = i;
                    NiPoint3 kCenter = kV0;
                    kCenter += pVertices[rCenterTriangle.Vertices[1]].Location;
                    kCenter += pVertices[rCenterTriangle.Vertices[2]].Location;
                    kCenter *= 0.333333f;
                    triangleLocation.Location = kCenter;
                    if (pRequest->IsGoalRadiusLimited())
                    {
                        const NiPoint3 kDelta = kCenter - pRequest->GoalLocation;
                        if (kDelta.x * kDelta.x + kDelta.y * kDelta.y + kDelta.z * kDelta.z >= fCombatPathingTunnelHavokSearchDistance_uValue_str * fCombatPathingTunnelHavokSearchDistance_uValue_str)
                            continue;
                    }
                    if (pRequest->pSearchArea && !pRequest->pSearchArea->CheckLocation(kCenter, pRequest->fActorRadius))
                        continue;
                    // Q14: the flags set through an inline setter on the temporary (store order of the node fields)
                    arConnectionArray.Add(CombatNavmeshSearchNode(pNavmesh, i, kCenter).SetFlags(this->pSearch->spRequest->IsPreferredLocation(triangleLocation.Location)), BSFastNavmeshEdgeHandle());
                }
            }
        }
        bTunneled = true;
    }
    return P::GetNodeConnections(apNode, arConnectionArray);
}

// src: PC_PDB_2019 0x140874260
template bool CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyCharge>::GetNodeConnections(const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apNode, BSScrapArray<BSTTuple<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> >& arConnectionArray);

}   // namespace ns_CombatPathingSearchPolicyTunnel_GetNodeConnections_CombatPathingSearchPolicyCharge
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")

// @f4 0x140874740  game/ai/combat/CombatTunnelPath.inl:34
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace ns_CombatPathingSearchPolicyTunnel_GetNodeConnections_CombatPathingSearchPolicyWithdraw {
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

// src: PC_PDB_2019 (BSTArray<T, Allocator>; the members used here)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->data)[auiIndex]; }

    template <class A, class B>
    uint32_t Add(A a, B b);
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

template <class A, class B>
struct BSTTuple
{
    A first;
    B second;
};

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount)
template <class T>
struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 (BSTSmartPointer<T, RefManager>)
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }

    T* pPtr;
};


// src: PC_PDB_2019 (BSNavmeshTriangle, 24 bytes)
struct BSNavmeshTriangle
{
    // Flag 6 of the triangle flags.  src: reasoned name
    bool IsTunnelable() const { return static_cast<bool>((TriangleFlags >> 6) & 1); }

    unsigned short Vertices[3];   // 0x00
    unsigned short Triangles[3];  // 0x06
    float fHeight;                // 0x0c
    unsigned int TriangleFlags;   // 0x10
    unsigned char ucTraversalFlags;   // 0x14
};

// src: PC_PDB_2019 (BSNavmesh, 520 bytes): Vertices at 0x10, Triangles at 0x28
class BSNavmesh : public BSIntrusiveRefCounted
{
public:
    virtual ~BSNavmesh();

    BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator> Vertices;      // 0x10
    BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> Triangles;   // 0x28
};

// src: PC_PDB_2019 (BSFastNavmeshTriHandle)
struct BSFastNavmeshTriHandle
{
    BSFastNavmeshTriHandle() : pNavmesh(0), usTriangle(0xFFFF) {}
    BSFastNavmeshTriHandle(BSNavmesh* apNavmesh) : pNavmesh(apNavmesh) {}
    BSFastNavmeshTriHandle(bool) {}
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& aRhs) : pNavmesh(aRhs.pNavmesh), usTriangle(aRhs.usTriangle) {}

    BSNavmesh* pNavmesh;        // 0x00
    unsigned short usTriangle;  // 0x08
};

// src: PC_PDB_2019 (BSFastNavmeshEdgeHandle)
struct BSFastNavmeshEdgeHandle : public BSFastNavmeshTriHandle
{
    BSFastNavmeshEdgeHandle() : iEdgeIndex(0xFFFF) {}

    int iEdgeIndex;  // 0x10
};

// src: PC_PDB_2019 (BSFastNavmeshTriLocation)
struct BSFastNavmeshTriLocation : public BSFastNavmeshTriHandle
{
    BSFastNavmeshTriLocation() : BSFastNavmeshTriHandle(false) {}
    BSFastNavmeshTriLocation(BSNavmesh* apNavmesh) : BSFastNavmeshTriHandle(apNavmesh) {}
    NiPoint3 Location;  // 0x10
};

// src: PC_PDB_2019 (CombatFlagsT<char>)
template <class T>
struct CombatFlagsT
{
    T Flags;
};

// src: PC_PDB_2019 (CombatNavmeshSearchNode, 40 bytes)
class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation
{
public:
    CombatNavmeshSearchNode(BSNavmesh* apNavmesh, unsigned short ausTriangle, const NiPoint3& arLocation, char acFlags) : fDistance(0), usUserData(0), ucGoalIndex(0)
    {
        pNavmesh = apNavmesh;
        usTriangle = ausTriangle;
        Location = arLocation;
        Flags.Flags = acFlags;
    }
    CombatNavmeshSearchNode(BSNavmesh* apNavmesh, unsigned short ausTriangle, const NiPoint3& arLocation, bool abPreferred) : fDistance(0), usUserData(0), ucGoalIndex(0)
    {
        pNavmesh = apNavmesh;
        usTriangle = ausTriangle;
        Location = arLocation;
        Flags.Flags = abPreferred ? 4 : 0;
    }
    CombatNavmeshSearchNode(BSNavmesh* apNavmesh, unsigned short ausTriangle, const NiPoint3& arLocation) : fDistance(0), usUserData(0), ucGoalIndex(0)
    {
        pNavmesh = apNavmesh;
        usTriangle = ausTriangle;
        Location = arLocation;
        Flags.Flags = 0;
    }
    CombatNavmeshSearchNode& SetFlags(bool abPreferred)
    {
        Flags.Flags = abPreferred ? 4 : 0;
        return *this;
    }
    CombatNavmeshSearchNode(const BSFastNavmeshTriLocation& arLocation, char acFlags) : BSFastNavmeshTriLocation(arLocation), fDistance(0), usUserData(0), ucGoalIndex(0)
    {
        Flags.Flags = acFlags;
    }

    float fDistance;              // 0x20
    unsigned short usUserData;    // 0x24
    unsigned char ucGoalIndex;    // 0x26
    CombatFlagsT<char> Flags;     // 0x27
};

// src: PC_PDB_2019 (AStarNode<T, L>; the members used here)
template <class T, class L>
class AStarNode
{
public:
    float fCost;       // 0x00
    float fHeuristic;  // 0x04
    T NodeData;        // 0x08
};

extern unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType;   // the sphere's shape type

namespace CombatMathUtilities
{
// src: PC_PDB_2019 (CombatMathUtilities::Sphere): a shape at a centre with a radius
struct Sphere
{
    Sphere(const NiPoint3& arCenter, float afRadius) : usUnknown00(0), ucType(CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType), ucUnknown03(0), Center(arCenter), fRadius(afRadius) {}

    unsigned short usUnknown00;  // meaning unknown
    unsigned char ucType;
    unsigned char ucUnknown03;   // meaning unknown
    NiPoint3 Center;
    float fRadius;
};

class GenericShape;
}

// Tests each preferred shape against the sphere.  src: PC_PDB_2019 (lambda of CombatPathingSearchArea::CheckLocation)
struct lambda_d7f309108005e42297cc784045c26c59
{
    lambda_d7f309108005e42297cc784045c26c59(const CombatMathUtilities::Sphere& arSphere) : kSphere(arSphere) {}

    const CombatMathUtilities::Sphere& kSphere;
};

template <int N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t uiAllocSize;
    union
    {
        void* pHeapBuffer;
        char cLocalBuffer[N];
    };
};

class CombatMathUtilities_GenericShapeArraySmall320 : public BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> >
{
public:
    // src: PC_PDB_2019 (BSTArray<GenericShape, BSTSmallArrayHeapAllocator<320> >::ForEach<lambda_d7f3...>)
    int BSTArray_ForEach_lambda_d7f30910(const lambda_d7f309108005e42297cc784045c26c59& arFunctor) const;
};

// src: PC_PDB_2019 (CombatPathingSearchArea)
class CombatPathingSearchArea
{
public:
    virtual ~CombatPathingSearchArea();

    // src: PC_PDB_2019 0x14086c1f0 (kept copy)
    bool CheckLocation(const NiPoint3& arLocation, float afRadius) const
    {
        CombatMathUtilities::Sphere kSphere(arLocation, afRadius);
        return Shapes.BSTArray_ForEach_lambda_d7f30910(lambda_d7f309108005e42297cc784045c26c59(kSphere)) == 1;
    }
    bool CheckPreferredLocation(const NiPoint3& arLocation, float afRadius) const;

    void* pUnknown08;                                       // 0x08
    CombatMathUtilities_GenericShapeArraySmall320 Shapes;   // 0x10
};

// src: PC_PDB_2019 (CombatPathingRequest, 360 bytes; BSPathingRequest is its first 320): the members used here
class CombatPathingRequest
{
public:
    char pad000[0x58];
    NiPoint3 GoalLocation;               // 0x58 (Goal's BSPathingLocation)
    char pad064[0x82 - 0x64];
    unsigned char ucGoalLocationFlags;   // 0x82
    char pad083[0xba - 0x83];
    // Flag 4 of the search flags: the tunnel search stays near the goal.  src: reasoned name
    bool IsGoalRadiusLimited() const { return static_cast<bool>((uiSearchFlags >> 4) & 1); }
    unsigned short uiSearchFlags;        // 0xba
    char pad0bc[0xc0 - 0xbc];
    float fActorRadius;                  // 0xc0
    char pad0c4[0xdc - 0xc4];
    unsigned char ucTraversalFlags;      // 0xdc
    char pad0dd[0x158 - 0xdd];
    CombatPathingSearchArea* pSearchArea;   // 0x158

    // True when the search area prefers the location.  src: reasoned name
    bool IsPreferredLocation(const NiPoint3& arLocation) const { return pSearchArea && pSearchArea->CheckPreferredLocation(arLocation, fActorRadius); }
};

// src: PC_PDB_2019 (CombatNavmeshSearch, 464 bytes): the members used here
class CombatNavmeshSearch
{
public:
    char pad000[0x170];
    BSTSmartPointer<CombatPathingRequest> spRequest;   // 0x170
};

// src: PC_PDB_2019 (CombatPathingSearchPolicy)
class CombatPathingSearchPolicy
{
public:
    CombatNavmeshSearch* pSearch;
};

// src: PC_PDB_2019 (CombatPathingSearchPolicyStandard, 24 bytes)
class CombatPathingSearchPolicyStandard : public CombatPathingSearchPolicy
{
public:
    bool GetNodeConnections(const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apNode, BSScrapArray<BSTTuple<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> >& arConnectionArray) { return false; }

    CombatPathingRequest* pRequest;   // 0x08
    bool bBackwardSearch;             // 0x10
    bool bLargeActor;                 // 0x11
    bool bCanWalk;                    // 0x12
    bool bCanSwim;                    // 0x13
    bool bCanFloat;                   // 0x14
};

// src: PC_PDB_2019 (CombatPathingSearchPolicyWithdraw, 32 bytes)
class CombatPathingSearchPolicyWithdraw : public CombatPathingSearchPolicyStandard
{
public:
    float fUnknown18;   // meaning unknown
    float fUnknown1c;   // meaning unknown
};


// src: PC_PDB_2019 (BSTObjectArena<T, Allocator, N>; layout, iterator, begin and end as the verified 0x141408290)
template <class T, class Allocator, int N>
class BSTObjectArena : public Allocator
{
public:
    struct Page
    {
        T kItems[N];
        Page* pNext;
    };

    struct Iterator
    {
        struct PosBox { T* p; };

        Iterator(const Iterator& aRhs) : pos(aRhs.pos), pCurrPage(aRhs.pCurrPage) {}

        bool operator!=(const Iterator& aRhs) const { return pos.p != aRhs.pos.p; }
        T& operator*() const { return *pos.p; }
        T* operator->() const { return pos.p; }
        Iterator& operator++()
        {
            ++pos.p;
            if (pos.p >= pCurrPage->kItems + N)
            {
                pCurrPage = pCurrPage->pNext;
                if (pCurrPage)
                    pos.p = pCurrPage->kItems;
            }
            return *this;
        }

    private:
        friend class BSTObjectArena;
        Iterator(T* apCurrPos, Page* apCurrPage) : pCurrPage(apCurrPage) { pos.p = apCurrPos; }

        PosBox pos;
        Page* pCurrPage;
    };

    BSTObjectArena() : pHead(0), ppTail(&pHead), pCurr(0), pAvail(0), pCurrAddPos(0), pCurrHeadPos(0), Size(0) {}
    ~BSTObjectArena();

    Iterator begin() const
    {
        return (pCurrHeadPos == pCurrAddPos) ? end() : Iterator(pHead ? reinterpret_cast<T*>(pCurrHeadPos) : 0, pHead);
    }

    Iterator end() const
    {
        char* pPos = pCurrAddPos;
        if (pCurr && pPos >= reinterpret_cast<char*>(pCurr->kItems + N) && pCurr->pNext)
            pPos = reinterpret_cast<char*>(pCurr->pNext->kItems);
        return Iterator(reinterpret_cast<T*>(pPos), 0);
    }

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

typedef BSTObjectArena<BSTSmartPointer<BSNavmesh>, BSTObjectArenaScrapAlloc, 32> NavmeshArena;

// src: PC_PDB_2019 (BSPathing: the navmesh access of the pathing singleton)
class BSPathing
{
public:
    virtual ~BSPathing();
    virtual void GetPotentialNavMeshInfoForLocation() = 0;
    virtual void Unknown10() = 0;
    virtual void Unknown18() = 0;
    virtual void Unknown20() = 0;
    // Collects every loaded navmesh.  src: reasoned name (slot 5)
    virtual bool GetAllLoadedNavmeshes(NavmeshArena& arNavmeshes) = 0;
};

class Pathing : public BSPathing
{
};

extern Pathing* BSTSingletonSDMBase_pinstanceS_Pathing;   // Pathing::pinstanceS (BSTSingletonSDM<Pathing>)
extern float real_7f7fffff;      // the tunnel cost limit
extern float fCombatPathingTunnelHavokSearchDistance_uValue_str;      // the tunnel search radius

inline bool CheckTraversal(const CombatPathingRequest& arRequest, unsigned char aucFlags)
{
    const bool bGround = (aucFlags & 1) != 0;
    const bool bWater = ((aucFlags >> 2) & 1) != 0;
    const unsigned char ucReq = arRequest.ucTraversalFlags;
    const bool bCanFly = ((ucReq >> 3) & 1) != 0;
    const bool bCanWalk = !((ucReq >> 4) & 1);
    const bool bCanSwim = ((ucReq >> 1) & 1) != 0;
    if ((aucFlags & 0x10) != 0 && !bCanFly)
        return false;
    if (bGround && !bCanWalk)
        return false;
    if (bWater && !bCanSwim && !bCanFly)
        return false;
    return true;
}
// src: PC_PDB_2019 (CombatPathingSearchPolicyTunnel<P>)
template <class P>
class CombatPathingSearchPolicyTunnel : public P
{
public:
    bool GetNodeConnections(const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apNode, BSScrapArray<BSTTuple<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> >& arConnectionArray);

    float fTunnelCost;
    bool bTunneled;
};

template <class P>
bool CombatPathingSearchPolicyTunnel<P>::GetNodeConnections(const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apNode, BSScrapArray<BSTTuple<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> >& arConnectionArray)
{
    if (!bTunneled && fTunnelCost < real_7f7fffff && apNode->NodeData.pNavmesh->Triangles[apNode->NodeData.usTriangle].IsTunnelable())
    {
        CombatPathingRequest* pRequest = this->pSearch->spRequest;
        if (!(pRequest->IsGoalRadiusLimited() && (pRequest->ucGoalLocationFlags & 2) > 0))
        {
            NavmeshArena navmeshArray;
            BSTSingletonSDMBase_pinstanceS_Pathing->GetAllLoadedNavmeshes(navmeshArray);
            struct IdxBox { unsigned short v; };
            for (NavmeshArena::Iterator it = navmeshArray.begin(), itEnd = navmeshArray.end(); it != itEnd; ++it)
            {
                IdxBox idx;
                for (idx.v = 0; idx.v < (*it)->Triangles.size; ++idx.v)
                {
                    BSTSmartPointer<BSNavmesh>& sp = *it;
                    const BSNavmeshTriangle& rTriangle = sp->Triangles[idx.v];
                    BSNavmesh* pNavmesh = sp;
                    if (!rTriangle.IsTunnelable())
                        continue;
                    if (pNavmesh == apNode->NodeData.pNavmesh && idx.v == apNode->NodeData.usTriangle)
                        continue;
                    if (!CheckTraversal(*pRequest, rTriangle.ucTraversalFlags))
                        continue;
                    const BSNavmeshVertex* pVertices = &pNavmesh->Vertices[0];
                    const BSNavmeshTriangle& rCenterTriangle = pNavmesh->Triangles[idx.v];
                    BSFastNavmeshTriLocation triangleLocation(pNavmesh);
                    const NiPoint3& kV0 = pVertices[(&rCenterTriangle.Vertices[0])[0]].Location;
                    (&triangleLocation.usTriangle)[0] = idx.v;
                    NiPoint3 kCenter = kV0;
                    kCenter += pVertices[rCenterTriangle.Vertices[1]].Location;
                    kCenter += pVertices[rCenterTriangle.Vertices[2]].Location;
                    kCenter *= 0.333333f;
                    triangleLocation.Location = kCenter;
                    if (pRequest->IsGoalRadiusLimited())
                    {
                        const NiPoint3 kDelta = kCenter - pRequest->GoalLocation;
                        if (kDelta.x * kDelta.x + kDelta.y * kDelta.y + kDelta.z * kDelta.z >= fCombatPathingTunnelHavokSearchDistance_uValue_str * fCombatPathingTunnelHavokSearchDistance_uValue_str)
                            continue;
                    }
                    if (pRequest->pSearchArea && !pRequest->pSearchArea->CheckLocation(kCenter, pRequest->fActorRadius))
                        continue;
                    arConnectionArray.Add(CombatNavmeshSearchNode(pNavmesh, idx.v, kCenter).SetFlags(this->pSearch->spRequest->IsPreferredLocation(triangleLocation.Location)), BSFastNavmeshEdgeHandle());
                }
            }
        }
        bTunneled = true;
    }
    return P::GetNodeConnections(apNode, arConnectionArray);
}

// src: PC_PDB_2019 0x140874740
template bool CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyWithdraw>::GetNodeConnections(const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apNode, BSScrapArray<BSTTuple<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> >& arConnectionArray);
}   // namespace ns_CombatPathingSearchPolicyTunnel_GetNodeConnections_CombatPathingSearchPolicyWithdraw
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
