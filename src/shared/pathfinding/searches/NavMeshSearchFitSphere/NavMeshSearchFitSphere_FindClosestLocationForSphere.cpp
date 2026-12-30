#include "f4_common.h"
#define BSTARRAY_SPECIAL_MEMBERS
#include "BSTArray.h"
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "NiPoint3.h"
#include "BSPathingLocation.h"
#include <intrin.h>
#include <new>
#include "shared/AStarNode.h"

// src: PC_PDB_2019 0x1407858f0


class BSNavmesh {
public:
    virtual void DeleteThis(unsigned int auiFlags);
    virtual unsigned int GetID() const;

    unsigned int uiRefCount;
};

template <>
class BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount> {
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arPointer) : pPtr(arPointer.pPtr)
    {
        if (arPointer.pPtr)
            _InterlockedIncrement((long*)&arPointer.pPtr->uiRefCount);
    }
    ~BSTSmartPointer()
    {
        BSNavmesh* p = pPtr;
        if (p && _InterlockedDecrement((long*)&p->uiRefCount) == 0)
            p->DeleteThis(1);
    }
    BSNavmesh* operator->() const { return pPtr; }

    BSNavmesh* pPtr;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() {}
    ~BSTArray()
    {
        if (this->data) {
            this->Deallocate();
            size = 0;
        }
    }
    T& operator[](uint32_t i) { return ((T*)this->data)[i]; }
    uint32_t Add(const T& arItem)
    {
        uint32_t uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, sizeof(T));
        if (uiIndex != 0xFFFFFFFF) {
            T* p = (T*)this->data + uiIndex;
            if (p)
                new (p) T(arItem);
        }
        return uiIndex;
    }
};

class BSPathingAvoidNodeArray;

struct BSFastNavmeshTriLocation {
    BSFastNavmeshTriLocation(BSNavmesh* apNavmesh, unsigned short ausTri, const NiPoint3& arLoc)
        : pNavmesh(apNavmesh), usTriangle(ausTri), Location(arLoc) {}

    BSNavmesh* pNavmesh;
    unsigned short usTriangle;
    unsigned short usUnk0A;
    unsigned int uiUnk0C;
    NiPoint3 Location;
    unsigned int uiUnk1C;
};


bool BSPathingLocation_ResolveNavMeshInfo(BSPathingLocation* apLoc);
bool BSPathingLocation_GetNavMeshAndTriangle_BSTSmartPointer(const BSPathingLocation* apLoc, BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>& arspMesh, unsigned short& arusTri);
void BSPathingLocation_ctor_BSFastNavmeshTriLocation(BSPathingLocation* apThis, const BSFastNavmeshTriLocation& arLoc);
void BSPathingLocation_operator_assign(BSPathingLocation* apThis, const BSPathingLocation& arLoc);
void BSPathingLocation_dtor(BSPathingLocation* apThis);
int64_t BSPrecisionTimer_GetTimer();
bool BSPathManagerUtils_QIsTaskletThread();

template <class T, class U, int N>
class AStarSearch {
public:
    typedef ::AStarNode<T, U> AStarNode;
    virtual ~AStarSearch();

    __declspec(noalias) AStarNode* AddNode(uint64_t auiKey, const T& arLoc, float afCost, float afHeuristic);
    void BuildPathStart();
    bool BuildPathStep();
    void GetPathToNode(const AStarNode* apNode, BSTArray<T, BSTArrayHeapAllocator>& arPath, BSTArray<void*, BSTArrayHeapAllocator>& arLinks);

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    float fMaxCost;   // 0x68
    unsigned int unk6C;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    const AStarNode* pGoalNode;   // 0x110
    void* pOpenList;   // 0x118
    AStarNode* pStartNode;   // 0x120
    int64_t iStartTime;   // 0x128
    int64_t iTimeLimit;   // 0x130
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    bool bTaskletThread;   // 0x160
};

class NavMeshSearchFitSphere : public AStarSearch<BSFastNavmeshTriLocation, void*, 3> {
public:
    bool FindClosestLocationForSphere(BSPathingLocation& arSearchStart, float afSearchRadius, float afSphereRadius, BSPathingLocation& arOutLocation, BSPathingAvoidNodeArray* apAvoidNodeArray, unsigned char aucActorTraversalFlags, bool abAllowWaterTriangles);

    NiPoint3 SearchCenter;   // 0x168
    float fSearchRadius;   // 0x174
    float fSphereRadius;   // 0x178
    BSTArray<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> keepMeshesAround;   // 0x180
    BSPathingAvoidNodeArray* pAvoidNodeArray;   // 0x198
    bool bAllowWaterTriangles;   // 0x1a0
    unsigned char ucActorTraversalFlags;   // 0x1a1
};

bool NavMeshSearchFitSphere::FindClosestLocationForSphere(BSPathingLocation& arSearchStart, float afSearchRadius, float afSphereRadius, BSPathingLocation& arOutLocation, BSPathingAvoidNodeArray* apAvoidNodeArray, unsigned char aucActorTraversalFlags, bool abAllowWaterTriangles)
{
    bool bResult = false;
    SearchCenter = arSearchStart.Location;
    pAvoidNodeArray = apAvoidNodeArray;
    fSearchRadius = afSearchRadius;
    fSphereRadius = afSphereRadius;
    ucActorTraversalFlags = aucActorTraversalFlags;
    bAllowWaterTriangles = abAllowWaterTriangles;
    if (BSPathingLocation_ResolveNavMeshInfo(&arSearchStart)) {
        BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount> spstartMesh;
        unsigned short usstartTri;
        if (BSPathingLocation_GetNavMeshAndTriangle_BSTSmartPointer(&arSearchStart, spstartMesh, usstartTri)) {
            keepMeshesAround.Add(spstartMesh);
            unsigned short usTri = usstartTri;
            BSFastNavmeshTriLocation startLoc(spstartMesh.pPtr, usTri, SearchCenter);
            uint64_t uiKey = (uint64_t)(startLoc.pNavmesh->GetID() << 16) | usTri;
            AStarNode* pNode = AddNode(uiKey, startLoc, 0.0f, 0.0f);
            if (!pStartNode)
                pStartNode = pNode;
            fMaxCost = fSearchRadius;
            BSTArray<BSFastNavmeshTriLocation, BSTArrayHeapAllocator> nodes;
            BSTArray<void*, BSTArrayHeapAllocator> ignoreLinks;
            bTaskletThread = BSPathManagerUtils_QIsTaskletThread();
            BuildPathStart();
            while (pOpenList) {
                if (iTimeLimit && BSPrecisionTimer_GetTimer() - iStartTime > iTimeLimit)
                    break;
                if (!BuildPathStep())
                    continue;
                {
                    if (pGoalNode) {
                        if (!pOpenList)
                            GetPathToNode(pGoalNode, nodes, ignoreLinks);
                        BSPathingLocation kLoc;
                        BSPathingLocation_ctor_BSFastNavmeshTriLocation(&kLoc, nodes[nodes.size - 1]);
                        BSPathingLocation_operator_assign(&arOutLocation, kLoc);
                        BSPathingLocation_dtor(&kLoc);
                        bResult = true;
                    }
                    break;
                }
            }
        }
    }
    return bResult;
}
