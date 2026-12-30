// Functions of game/ai/combat/CombatPathBuilder in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include "BSIntrusiveRefCounted.h"
#include "BSPathingLocation.h"
#include "Setting.h"
#include <intrin.h>
#include "shared/BSPathingSolution.h"
#include "shared/IPathBuilder.h"
#include "types/BSFastNavmeshEdgeHandle.h"
#include "types/ExpiredNavmeshesReadLock.h"
#include "types/CombatNavmeshSearchNode.h"

// @f4 0x1411e6530  game/ai/combat/CombatPathBuilder.cpp:1351
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1411e6530 (CombatPathBuilderOpen::BuildDetailedPath)

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr)
            _InterlockedIncrement(reinterpret_cast<long*>(&static_cast<BSIntrusiveRefCounted*>(apPtr)->uiRefCount));
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && _InterlockedDecrement(reinterpret_cast<long*>(&static_cast<BSIntrusiveRefCounted*>(apPtr)->uiRefCount)) == 0)
            delete apPtr;
    }
};

template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(T* apPtr) : pPtr(apPtr) { RefCountPolicy<T>::Acquire(apPtr); }
    BSTSmartPointer(const BSTSmartPointer& arspOther) : pPtr(arspOther.pPtr) { RefCountPolicy<T>::Acquire(arspOther.pPtr); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    T* operator->() const { return pPtr; }
    T* GetPtr() const { return pPtr; }

    T* pPtr;
};

class CombatNavmeshSearch;
class CombatPathingRequest;

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* QData() { return static_cast<T*>(this->QBuffer()); }
    const T* QData() const { return this->QBuffer(); }

    unsigned int QSize() const { return size; }
    bool QEmpty() const { return size == 0; }

    T& QFront() { return (*this)[0]; }
    const T& QFront() const { return (*this)[0]; }
    T& QBack() { return (*this)[size - 1]; }
    const T& QBack() const { return (*this)[size - 1]; }

    T& operator[](unsigned int auiIndex) { return QData()[auiIndex]; }
    const T& operator[](unsigned int auiIndex) const { return QData()[auiIndex]; }
};

struct BSPathingSearchParameters
{
    enum FLAGS
    {
        ALLOW_INCOMPLETE_PATH = 1,
        REQUIRES_HAVOK = 0x10
    };

    unsigned short QFlags() const { return uiFlags; }

    float fPreferredCostFactor;
    float fTangentSmoothingFactor;
    unsigned short uiRetryCount;
    unsigned short uiFlags;
};

class BSPathingRequest : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingRequest();

    bool QRequiresHavok() const { return ((SearchParameters.QFlags() >> 4) & 1) != 0; }
    bool GetAllowIncompletePath() const { return (SearchParameters.QFlags() & BSPathingSearchParameters::ALLOW_INCOMPLETE_PATH) != 0; }

    uint8_t unk0C[0xA4];
    BSPathingSearchParameters SearchParameters;
};

class CombatPathingRequest : public BSPathingRequest
{
public:
    virtual ~CombatPathingRequest();
};



class CombatPathBuilder : public IPathBuilder
{
public:
    enum STATE
    {
        NORMAL = 0,
        RESUMING = 1,
        RETRYING = 2,
        WAITING = 3,
        SUCCESS = 4,
        FAILURE = 5
    };

    virtual ~CombatPathBuilder();
    virtual float GetGoalRadius() const;
    virtual void BuildPathStep() = 0;

protected:
    virtual void FinishPath();
    bool CreateSearch();

public:
    virtual CombatNavmeshSearch* CreateNavmeshSearch() = 0;

    BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;
    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spSolution;
    BSPathingLocation StartLocation;
    STATE eState;
    unsigned int uiStage;
    BSTSmartPointer<CombatNavmeshSearch, BSTSmartPointerIntrusiveRefCount> spSearch;
    ExpiredNavmeshesReadLock NavmeshLock;
    uint8_t unk59[7];
    BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> BadLinkArray;
    unsigned int uiRetryCount;
    uint8_t unk7C[4];
};


class CombatNavmeshSearch
{
public:
    enum STATE
    {
        NONE = 0,
        FINISHED = 1,
        FAILED = 2
    };

    virtual ~CombatNavmeshSearch();
    virtual void GetNodeConnections() = 0;
    virtual void IsGoalNode() = 0;
    virtual void AddStartNode() = 0;
    virtual void AddStartNodes() = 0;
    virtual void AddNode() = 0;
    virtual void AddGoalNode() = 0;
    virtual STATE Search() = 0;

    uint8_t unk08Data[0x170];
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> NodeArray;
    uint8_t unk190[0x38];
    STATE eState;
};

class CombatPathBuilderOpen : public CombatPathBuilder
{
public:
    virtual void BuildPathStep();

protected:
    void BuildDetailedPath();
};

class BSPathManager
{
public:
    static BSPathManager* QInstance();
    bool QueueHavokPathRequest(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& arspRequest);
};

namespace BSPathManagerUtils
{
    bool QIsTaskletThread();
}

extern SettingT<GameSettingCollection> fCombatPathingIncompletePathMinDistance;

// src: PC_PDB_2019 0x1411e6530
void CombatPathBuilderOpen::BuildDetailedPath()
{
    if (spRequest->QRequiresHavok() && BSPathManagerUtils::QIsTaskletThread())
    {
        eState = eState == NORMAL && BSPathManager::QInstance()->QueueHavokPathRequest(spRequest.GetPtr())
            ? WAITING
            : spSearch.GetPtr() && spSearch->eState == CombatNavmeshSearch::FINISHED ? NORMAL : FAILURE;
        return;
    }

    CombatNavmeshSearch::STATE eSearchState = CombatNavmeshSearch::FAILED;
    NavmeshLock.Lock();
    if (CreateSearch())
    {
        eSearchState = spSearch->Search();
        if (eSearchState == CombatNavmeshSearch::FAILED && !spSearch->NodeArray.QEmpty() && spRequest->GetAllowIncompletePath())
        {
            NiPoint3 ptDelta = spSearch->NodeArray.QFront().Location - spSearch->NodeArray.QBack().Location;
            if (ptDelta.Dot(ptDelta) > fCombatPathingIncompletePathMinDistance.uValue.f * fCombatPathingIncompletePathMinDistance.uValue.f)
            {
                eSearchState = CombatNavmeshSearch::FINISHED;
                spSearch->eState = eSearchState;
            }
        }
    }
    eState = eState == RESUMING ? WAITING : eSearchState != CombatNavmeshSearch::FAILED ? NORMAL : FAILURE;
}
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
