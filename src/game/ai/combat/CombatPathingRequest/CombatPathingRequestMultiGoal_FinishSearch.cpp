#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include "BSIntrusiveRefCounted.h"
#include "BSTSmartPointer_BSPathingCell_BSTSmartPointerIntrusiveRefCount.h"
#include "shared/IDebugText.h"
#include "shared/BSPathingStreamRead.h"
#include "shared/CombatPathBuilder.h"
#include "shared/BSPathingSolution.h"
#include "shared/ArrayEqualFunctor.h"
#include "types/BSPathingStreamWrite.h"
#include "types/BSPathingCell.h"

// src: PC_PDB_2019 0x1411eeac0 (function name, parameter and the matchingEdge local)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumerator names, bases and layouts of the stand-in types)

class BSNavmeshInfo;
class BSNavmesh;
class CombatNavmeshSearch;
template <class T, class TAllocator>
class BSTArray;
template <class T>
struct BSTSmartPointerIntrusiveRefCount;

// a .rdata float with no name in the shared map, read where the chosen goal carries no radius of its own
extern const float real_7f7fffff;

// src: PDB 1.10.155 (class template: the flag word)
template <class T>
class CombatFlagsT
{
public:
    CombatFlagsT(T aFlags);

    T Flags;
};

// src: PDB 1.10.155 (class, members, the assignment and its parameter; the size, 0x30)
class BSPathingLocation
{
public:
    BSPathingLocation& operator=(const BSPathingLocation& arLoc);

    NiPoint3 Location;                                                                                      // 00
    unsigned char unknown00c[0x4];
    const BSNavmeshInfo* pNavMesh;                                                                          // 10
    const BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator>* pNavMeshes;                                // 18
    BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> spCell;                                // 20
    unsigned short usTriangle;                                                                              // 28
    unsigned char uiFlags;                                                                                  // 2a
    unsigned char uiClientData;                                                                             // 2b
    unsigned char unknown02c[0x4];
};

// src: PDB 1.10.155 (class BSPathingGoal: members, SetLocation, SetGoalRadius; size 0x50)
class BSPathingGoal
{
public:
    void SetLocation(const BSPathingLocation& arLocation)
    {
        unsigned char ucClientData = Location.uiClientData;
        Location = arLocation;
        Location.uiClientData = ucClientData;
    }

    void SetGoalRadius(float afGoalRadius)
    {
        fGoalRadius = afGoalRadius <= 0.0f ? real_7f7fffff : afGoalRadius;
    }

    NiPoint3 TargetPoint;       // 00
    float fTargetAngleTolerance; // 0c
    BSPathingLocation Location; // 10
    float fZDelta;              // 40
    float fGoalRadius;          // 44
    float fNormalizedSpeedAtGoal; // 48
};

// src: PDB 1.10.155 (struct, members, the assignments; the size, 0x10)
struct BSFastNavmeshTriHandle
{
    BSFastNavmeshTriHandle& operator=(const BSFastNavmeshTriHandle& arOther)
    {
        pNavMesh = arOther.pNavMesh;
        usTriangle = arOther.usTriangle;
        return *this;
    }

    bool operator==(const BSFastNavmeshTriHandle& arOther) const
    {
        return pNavMesh == arOther.pNavMesh && usTriangle == arOther.usTriangle;
    }

    BSNavmesh* pNavMesh;       // 00
    unsigned short usTriangle; // 08
    unsigned char unknown00a[0x6];
};

// src: PDB 1.10.155 (struct, base, members, the assignment; the size, 0x18)
struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle
{
    BSFastNavmeshEdgeHandle& operator=(const BSFastNavmeshEdgeHandle& arOther)
    {
        static_cast<BSFastNavmeshTriHandle&>(*this) = arOther;
        iEdgeIndex = arOther.iEdgeIndex;
        return *this;
    }

    int iEdgeIndex; // 10
};

// src: PDB 1.10.155 (struct, base, the location member; the size, 0x20)
struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle
{
    bool operator==(const BSFastNavmeshTriLocation& arOther) const
    {
        return BSFastNavmeshTriHandle::operator==(arOther) &&
               Location.x == arOther.Location.x && Location.y == arOther.Location.y && Location.z == arOther.Location.z;
    }

    NiPoint3 Location; // 10
};

// src: PDB 1.10.155 (class BSTArray over the kit's allocator and base types)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
    const T& operator[](unsigned int auiIndex) const { return static_cast<const T*>(this->QBuffer())[auiIndex]; }

    T& GetLast() { return (*this)[size - 1]; }

    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount)
    {
        T* pItems = static_cast<T*>(this->QBuffer()) + aiStartIndex;
        for (unsigned int uiElement = 0; uiElement < aiCount; ++uiElement)
        {
            pItems[uiElement].~T();
        }
    }

    void Clear(bool abFreeMemory)
    {
        if (this->QBuffer())
        {
            DestructItems(0, size);
            if (abFreeMemory) this->Deallocate();
            size = 0;
        }
    }
};

// src: PDB 1.10.155 (class, base, members; the size, 0x28)
class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation
{
public:
    float fDistance;                    // 20
    unsigned short usUserData;          // 24
    unsigned char ucGoalIndex;          // 26
    CombatFlagsT<char> Flags;           // 27
};


// src: PC_PDB_2019 0x14085adb0, 0x14078ba70 (Reverse)
template <class T, class TAllocator>
void Reverse(BSTArray<T, TAllocator>& arArray);

// src: PC_PDB_2019 0x1411f0ab0 (Find)
template <class T, class TFunctor, class TAllocator, class TSearchValue>
inline unsigned int Find(const BSTArray<T, TAllocator>& arArray, const TSearchValue& arValue, unsigned int aiStartIndex,
                         const TFunctor& arFunctor)
{
    unsigned int uiResult = 0xffffffff;
    for (unsigned int uiIndex = aiStartIndex; uiIndex < arArray.size && uiResult == 0xffffffff; ++uiIndex)
    {
        if (arFunctor(arArray[uiIndex], arValue))
            uiResult = uiIndex;
    }
    return uiResult;
}

// src: PDB 1.10.155 (class, the static member and its parameters)
class BSNavmesh
{
public:
    static bool GetMatchingEdge(const BSFastNavmeshEdgeHandle& arThisEdge, BSFastNavmeshEdgeHandle& arRetOtherEdge);
};

// src: PDB 1.10.155 (class, base, virtual slots 0 to 7, the goal member, the size, 0x140)
class BSPathingRequest : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingRequest();
    virtual unsigned int GetType() const;
    virtual void CopyTo(BSPathingRequest* apDest) const;
    virtual void Write(BSPathingStreamWrite& arStream) const;
    virtual void Read(BSPathingStreamRead& arStream);
    virtual void CheckValid() const;
    virtual void PrintDebugText(IDebugText* apDebugText) const;
    virtual bool UpdateRequest();

    unsigned char unknown00c[0x3c];
    BSPathingGoal Goal; // 48
    unsigned char unknown098[0xa8];
};

// src: PDB 1.10.155 (class, base, virtual slots 8 to 10, the flag test and its parameter, the flags word, the size, 0x168)
class CombatPathingRequest : public BSPathingRequest
{
public:
    virtual ~CombatPathingRequest();
    virtual unsigned int GetType() const;
    virtual void CopyTo(BSPathingRequest* apDest) const;
    virtual void Write(BSPathingStreamWrite& arStream) const;
    virtual void Read(BSPathingStreamRead& arStream);
    virtual void CheckValid() const;
    virtual void PrintDebugText(IDebugText* apDebugText) const;
    virtual bool UpdateRequest();
    virtual bool SetupSearch(CombatNavmeshSearch* apSearch);
    virtual bool StartSearch(CombatNavmeshSearch* apSearch);
    virtual bool FinishSearch(CombatNavmeshSearch* apSearch);

    bool QFlag(int aFlags) const { return (Flags.Flags & aFlags) != 0; }

    unsigned char unknown140[0x4];
    CombatFlagsT<int> Flags; // 144
    unsigned char unknown148[0x20];
};

// src: PDB 1.10.155 (class, base, members; the size, 0x1d0)
class CombatNavmeshSearch
{
public:
    virtual ~CombatNavmeshSearch();

    unsigned char unknown008[0x170];
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> NodeArray;       // 178
    BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> LinkArray;       // 190
    unsigned char unknown1a8[0x28];
};

// src: PDB 1.10.155 (class, the goal base and its members; the size, 0x38)
class CombatPathingLocationGoal
{
public:
    BSPathingLocation Location; // 00
    float fRadius;              // 30
};

// src: PDB 1.10.155 (class, base, the cost member; the size, 0x40)
class CombatPathingLocationWeightedGoal : public CombatPathingLocationGoal
{
public:
    float fCost; // 38
    unsigned char unknown03c[0x4];
};

// src: PDB 1.10.155 (class, base, the virtual finish, members; the size, 0x1a0)
class CombatPathingRequestMultiGoal : public CombatPathingRequest
{
public:
    virtual bool FinishSearch(CombatNavmeshSearch* apSearch);

    BSTArray<CombatPathingLocationWeightedGoal, BSTArrayHeapAllocator> GoalArray;          // 168
    BSTArray<BSFastNavmeshTriLocation, BSTArrayHeapAllocator> GoalLocationArray;           // 180
    unsigned int uiChosenGoal;                                                             // 198
};

// src: PC_PDB_2019 0x1411eeac0
bool CombatPathingRequestMultiGoal::FinishSearch(CombatNavmeshSearch* apSearch)
{
    if (!QFlag(2))
    {
        Reverse(apSearch->NodeArray);
        Reverse(apSearch->LinkArray);

        BSFastNavmeshEdgeHandle matchingEdge;
        BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator>& linkArray = apSearch->LinkArray; // Q14: reference to the search's link array, kept for the bytes (the PDB lists no such local); 412 B with it (exact), 405 B without
        for (unsigned int uiIndex = 0; uiIndex < linkArray.size; ++uiIndex)
        {
            if (linkArray[uiIndex].usTriangle != 0xffff)
            {
                if (BSNavmesh::GetMatchingEdge(linkArray[uiIndex], matchingEdge))
                    linkArray[uiIndex] = matchingEdge;
            }
        }

        if (apSearch->NodeArray.size != 0)
        {
            const CombatNavmeshSearchNode& rLastNode = apSearch->NodeArray.GetLast();
            uiChosenGoal = Find(GoalLocationArray, rLastNode, 0,
                                ArrayEqualFunctor<BSFastNavmeshTriLocation, CombatNavmeshSearchNode>());

            if (uiChosenGoal != 0xffffffff)
            {
                Goal.SetLocation(GoalArray[uiChosenGoal].Location);
                Goal.SetGoalRadius(GoalArray[uiChosenGoal].fRadius);
            }
        }

        GoalLocationArray.Clear(true);
    }
    return true;
}
