// Functions of bspathfinding/BSNavmeshSearch in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <math.h>
#include "shared/INavmeshSearchFilterSet.h"

// @f4 0x14251a600  bspathfinding/BSNavmeshSearch.cpp:82
struct BSFastNavmeshEdgeHandle;
class BSNavmesh {
  public:
    virtual ~BSNavmesh();
    virtual unsigned GetID() const;
};
struct NiPoint3 {
    float x, y, z;
    void Copy(const NiPoint3 &p) {
        x = p.x;
        y = p.y;
        z = p.z;
    }
    float DistanceTo(const NiPoint3 &p) const {
        float dx = x - p.x, dy = y - p.y, dz = z - p.z;
        return sqrtf(dx * dx + dy * dy + dz * dz);
    }
};
struct BSFastNavmeshTriHandle {
    BSNavmesh *mesh;
    unsigned short triangle;
};
struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle {
    NiPoint3 position;
    BSFastNavmeshTriLocation &operator=(const BSFastNavmeshTriLocation &rhs) {
        mesh = rhs.mesh;
        triangle = rhs.triangle;
        position.Copy(rhs.position);
        return *this;
    }
    unsigned __int64 Key() const { return static_cast<unsigned __int64>(mesh->GetID() << 16) | triangle; }
};
class ScrapHeap;
class BSScrapArrayAllocator {
  public:
    ScrapHeap* heap;
    void *data;
    unsigned capacity;
    void *GetData() const { return data; }
};
template <class T> class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
  public:
    const T *Entries() const { return static_cast<const T *>(GetData()); }
    const T &operator[](unsigned i) const { return Entries()[i]; }
    unsigned GetSize() const { return size; }
    void Clear() {
        if (data)
            size = 0;
    }
};
class SearchNode {
  public:
    char searchData[80];
    SearchNode **previousLink;
    SearchNode *next;
};
class BSNavmeshSearch;
void AStarSearch_ClearSearchData_BSFastNavmeshTriLocation(BSNavmeshSearch *);
SearchNode *AStarSearch_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle_3_AddNode(BSNavmeshSearch *, unsigned __int64, const BSFastNavmeshTriLocation &, float,
                          float);
bool BSPathManagerUtils_QIsTaskletThread();
__int64 BSPrecisionTimer_GetTimer();
bool AStarSearch_BuildPathStep_BSFastNavmeshTriLocation(BSNavmeshSearch *);
void AStarSearch_GetPathToNode_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle_BSScrapArrayAllocator(BSNavmeshSearch *, SearchNode *, BSScrapArray<BSFastNavmeshTriLocation> &,
                   BSScrapArray<BSFastNavmeshEdgeHandle> &);
extern float fMaxFitnessMultiplierSC_uValue_str;

class BSNavmeshSearch {
    char nodeHeapAndMap[104];
    float fMaxFitness;
    SearchNode *Buckets[20];
    SearchNode *pBestNodeSoFar;
    SearchNode *pLastSearchedNode;
    SearchNode *pStartAStarNode;
    __int64 startTime, timeLimit;
    char connectedNodes[40];
    bool bIsRunningInTasklet;
    BSFastNavmeshTriLocation StartNode, GoalNode;
    INavmeshSearchFilterSet *pFilters;
    float fPreferredTriangleMultiplier;

    void AddStartNode(unsigned __int64 key, const BSFastNavmeshTriLocation &location, float cost) {
        SearchNode *node = AStarSearch_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle_3_AddNode(this, key, location, 0.0f, cost);
        if (!pStartAStarNode)
            pStartAStarNode = node;
    }
    bool FinishSearch(SearchNode *&best) {
        while (pLastSearchedNode && (!timeLimit || BSPrecisionTimer_GetTimer() - startTime <= timeLimit)) {
            if (!AStarSearch_BuildPathStep_BSFastNavmeshTriLocation(this))
                continue;
            best = pBestNodeSoFar;
            if (!best)
                break;
            return true;
        }
        best = pBestNodeSoFar;
        return false;
    }
    SearchNode *PopBest() {
        SearchNode *first = 0;
        for (unsigned i = 0; i < 20; ++i) {
            SearchNode *&head = Buckets[i];
            if (head) {
                first = head;
                if (first->next) {
                    first->next->previousLink = &head;
                    head = head->next;
                } else {
                    head = 0;
                }
                first->previousLink = 0;
                first->next = 0;
                break;
            }
        }
        return first;
    }

  public:
    bool BuildNodePath(const BSFastNavmeshTriLocation &arStartNode,
                       const BSFastNavmeshTriLocation &arGoalNode,
                       BSScrapArray<BSFastNavmeshTriLocation> &arReturnNodeArray,
                       BSScrapArray<BSFastNavmeshEdgeHandle> &arReturnLinkArray,
                       INavmeshSearchFilterSet &arFilters,
                       const BSScrapArray<BSFastNavmeshTriLocation> *apOptionalStartsArray);
};

// src: PC_PDB_2019 0x14251a600
bool BSNavmeshSearch::BuildNodePath(const BSFastNavmeshTriLocation &arStartNode,
                                    const BSFastNavmeshTriLocation &arGoalNode,
                                    BSScrapArray<BSFastNavmeshTriLocation> &arReturnNodeArray,
                                    BSScrapArray<BSFastNavmeshEdgeHandle> &arReturnLinkArray,
                                    INavmeshSearchFilterSet &arFilters,
                                    const BSScrapArray<BSFastNavmeshTriLocation> *apOptionalStartsArray) {
    arReturnNodeArray.Clear();
    arReturnLinkArray.Clear();
    AStarSearch_ClearSearchData_BSFastNavmeshTriLocation(this);
    StartNode = arStartNode;
    GoalNode = arGoalNode;
    float maxDistance = 0.0f;
    const float dx = StartNode.position.x - GoalNode.position.x;
    const float dy = StartNode.position.y - GoalNode.position.y;
    const float dz = StartNode.position.z - GoalNode.position.z;
    float squared = dx * dx;
    squared += dy * dy;
    squared += dz * dz;
    float distance = sqrtf(squared);
    if (distance > maxDistance)
        maxDistance = distance;
    AddStartNode(StartNode.Key(), StartNode, distance);
    if (apOptionalStartsArray) {
        for (unsigned i = 0; i < apOptionalStartsArray->GetSize(); ++i) {
            const BSFastNavmeshTriLocation &start = (*apOptionalStartsArray)[i];
            distance = start.position.DistanceTo(GoalNode.position);
            AddStartNode(start.Key(), (*apOptionalStartsArray)[i], distance);
            if (distance > maxDistance)
                maxDistance = distance;
        }
    }
    float fitness = maxDistance * fMaxFitnessMultiplierSC_uValue_str;
    pFilters = &arFilters;
    fMaxFitness = fitness;
    bIsRunningInTasklet = BSPathManagerUtils_QIsTaskletThread();
    if (!pLastSearchedNode)
        pBestNodeSoFar = pLastSearchedNode = PopBest();
    SearchNode *best;
    bool complete = FinishSearch(best);
    if (best && !pLastSearchedNode)
        AStarSearch_GetPathToNode_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle_BSScrapArrayAllocator(this, best, arReturnNodeArray, arReturnLinkArray);
    pFilters = 0;
    return complete;
}
