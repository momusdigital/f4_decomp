#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include "NiPoint3.h"
#include "BSIntrusiveRefCounted.h"
#include "BSPointerHandle.h"
#include "BSTSmallArrayHeapAllocator_112.h"
#include "Setting.h"
#include "BSTSmartPointer_BSPathingCell_BSTSmartPointerIntrusiveRefCount.h"
#include <new>
#include "shared/BSPathingActorAttributes.h"
#include "Actor.h"

class BSNavmeshInfo;
class BSNavmesh;
class BSPathingNode;
class CombatPathingRequest;
class BSPathingSolution;

template <class T>
class BSTArray<T, BSScrapArrayAllocator> : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->data)[auiIndex]; }

    uint32_t Add(const T& aItem)
    {
        uint32_t index;
        {
            BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
            index = AddUninitialized(functor, this->QAllocSize(), sizeof(T));
        }
        if (index != 0xFFFFFFFF)
            new (static_cast<T*>(this->data) + index) T(aItem);
        return index;
    }
};

template <>
class BSTArray<BSPathingNode, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    template <class A1, class A2>
    uint32_t Add(A1 aArg1, A2 aArg2);
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    explicit BSScrapArray(uint32_t auiCount)
    {
        this->InitialReserve(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), auiCount, sizeof(T));
    }
    ~BSScrapArray()
    {
        if (this->QBuffer()) {
            this->Deallocate();
            this->size = 0;
        }
    }
};

struct BSFastNavmeshTriHandle {
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& aOther)
        : pUnknown00(aOther.pUnknown00), uiUnknown08(aOther.uiUnknown08) {}
    BSNavmesh* pUnknown00;  // meaning unknown
    uint16_t uiUnknown08;  // meaning unknown
};

struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle {
    NiPoint3 Location;
};

struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    int32_t iEdgeIndex;
};

class BSPathingLocation {
public:
    BSPathingLocation(const BSFastNavmeshTriLocation& arTriLocation);
    BSPathingLocation(const BSPathingLocation& arOther);
    ~BSPathingLocation();

    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator>* pNavMeshes;
    BSTSmartPointer<BSPathingCell, ::BSTSmartPointerIntrusiveRefCount> spCell;
    unsigned short usTriangle;
    unsigned char uiFlags;
    unsigned char uiClientData;
};

template <class T, template<class> class RefManager>
class BSTSmartPointer {
public:
    T* operator->() const { return pPtr; }
    T* pPtr;
};

template <class T>
class CombatFlagsT {
public:
    T Flags;
};

class BSPathingStart {
public:
    BSPathingLocation Unknown00;  // meaning unknown
    float fUnknown30;  // meaning unknown
};

class BSPathingGoal {
public:
    NiPoint3 Unknown00;  // meaning unknown
    float fUnknown0C;  // meaning unknown
    BSPathingLocation Unknown10;  // meaning unknown
    float fUnknown40;  // meaning unknown
    float fUnknown44;  // meaning unknown
    uint32_t uiUnknown48;  // meaning unknown
};

class BSPathingAvoidNode;
template <class T, class A> class BSTArrayRefCounted;

class BSPathingRestrictions {
public:
    BSTSmartPointer<BSTArrayRefCounted<BSPathingAvoidNode, BSTArrayHeapAllocator>, ::BSTSmartPointerIntrusiveRefCount> Unknown00;  // meaning unknown
    float fUnknown08;  // meaning unknown
    float fUnknown0C;  // meaning unknown
    float fUnknown10;  // meaning unknown
    float fUnknown14;  // meaning unknown
};

class BSPathingSearchParameters {
public:
    float fUnknown00;  // meaning unknown
    float fUnknown04;  // meaning unknown
    uint16_t uiUnknown08;  // meaning unknown
    uint16_t uiUnknown0A;  // meaning unknown
};

class BSPathingLockData;


class MovementActorAvoidanceParameters {
public:
    BSTArray<unsigned int, BSTSmallArrayHeapAllocator<4> > Unknown00;  // meaning unknown
    uint32_t uiUnknown18;  // meaning unknown
};

class MeanderSettingsData {
public:
    uint32_t uiUnknown00;  // meaning unknown
    float fUnknown04;  // meaning unknown
    float fUnknown08;  // meaning unknown
    float fUnknown0C;  // meaning unknown
    float fUnknown10;  // meaning unknown
};

class IMovementParameters;

// The request constructor and CopyTo establish the component layout before the combat flags.
class BSPathingRequest : public BSIntrusiveRefCounted {
public:
    virtual ~BSPathingRequest();
    BSPathingStart Start;
    BSPathingGoal Goal;
    BSPathingRestrictions Restrictions;
    BSPathingSearchParameters SearchParameters;
    BSPathingActorAttributes ActorAttributes;
    MovementActorAvoidanceParameters ActorAvoidanceParameters;
    BSTSmartPointer<IMovementParameters, ::BSTSmartPointerIntrusiveRefCount> spDefaultParameters;
    MeanderSettingsData MeanderSettings;
    BSTArray<BSPathingStart, BSTArrayHeapAllocator> OptionalStartArray;
    bool bShouldMotionCorrectStartIdle;
    bool bRequiresPathStartIdle;
    bool bDisablePathEndIdle;
};


class CombatPathingRequest : public BSPathingRequest {
public:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
    CombatFlagsT<int> Flags;
};

class BSVirtualPathingNode;
template <class T, int N> class BSTSmallArray;
template <>
class BSTSmallArray<BSVirtualPathingNode, 2>
    : public BSTArray<BSVirtualPathingNode, BSTSmallArrayHeapAllocator<112> > {};

class BSPathingSolution : public BSIntrusiveRefCounted {
public:
    BSTSmallArray<BSVirtualPathingNode, 2> VirtualPathingNodes;
    int iFirstLoadedVirtualNodeIndex;
    int iLastLoadedVirtualNodeIndex;
    BSTArray<BSPathingNode, BSTArrayHeapAllocator> CurrentPathingNodes;
};

class IPathBuilder {
public:
    virtual ~IPathBuilder();
};

class CombatPathBuilder : public IPathBuilder {
public:
    BSTSmartPointer<CombatPathingRequest, ::BSTSmartPointerIntrusiveRefCount> spRequest;
    BSTSmartPointer<BSPathingSolution, ::BSTSmartPointerIntrusiveRefCount> spSolution;
};

extern SettingT<INISettingCollection> bCombatPathSmoothing;

namespace CombatPathBuilderUtilities {
bool SmoothPath(CombatPathBuilder* apBuilder, const BSScrapArray<BSFastNavmeshTriLocation>& arNodeArray,
                const BSScrapArray<BSFastNavmeshTriLocation>& arSmoothNodeArray,
                const BSScrapArray<BSFastNavmeshEdgeHandle>& arLinkArray);
bool SmoothPath(CombatPathBuilder* apBuilder, const BSScrapArray<BSFastNavmeshTriLocation>& arNodeArray,
                const BSScrapArray<BSFastNavmeshEdgeHandle>& arLinkArray, unsigned int auiStartIndex,
                unsigned int auiEndIndex);
}

// src: PC_PDB_2019 0x1411e7780
bool CombatPathBuilderUtilities::SmoothPath(CombatPathBuilder* apBuilder,
                                            const BSScrapArray<BSFastNavmeshTriLocation>& arNodeArray,
                                            const BSScrapArray<BSFastNavmeshEdgeHandle>& arLinkArray,
                                            unsigned int auiStartIndex, unsigned int auiEndIndex)
{
    bool bResult = true;
    if (auiEndIndex >= auiStartIndex &&
        !static_cast<bool>((static_cast<unsigned int>(apBuilder->spRequest->Flags.Flags) >> 18) & 1) &&
        bCombatPathSmoothing.uValue.b) {
        BSScrapArray<BSFastNavmeshTriLocation> nodeArray(auiEndIndex - auiStartIndex + 1);
        for (unsigned int i = auiStartIndex; i < auiEndIndex + 1; ++i)
            nodeArray.Add(arNodeArray[i]);

        BSScrapArray<BSFastNavmeshEdgeHandle> linkArray(auiEndIndex - auiStartIndex);
        for (unsigned int i = auiStartIndex; i < auiEndIndex; ++i)
            linkArray.Add(arLinkArray[i]);

        bResult = SmoothPath(apBuilder, arNodeArray, nodeArray, linkArray);
    } else {
        for (unsigned int i = auiStartIndex; i < auiEndIndex + 1; ++i) {
            BSPathingLocation location(arNodeArray[i]);
            apBuilder->spSolution->CurrentPathingNodes.Add(location, NiPoint3::ZERO);
        }
    }
    return bResult;
}
