#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

#include "f4_common.h"
#include "NiPoint3.h"
#include "BSScrapArray.h"
#include "BSTSmartPointer_BSPathingCell_BSTSmartPointerIntrusiveRefCount.h"
#include "shared/AngleSinCos.h"
#include "types/Sphere.h"
#include "types/GenerateNodeForArcParameters.h"
#include "types/MovementMessage.h"

enum ANGLE_DIRECTION
{
    AD_NONE = -1,
    AD_CCW = 0,
    AD_CW = 1,
    AD_COUNT = 2
};

class BSNavmesh;
class BSNavmeshInfo;
class BSPathingLocation;
class BSPathingNode;

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    template <class T0, class T1>
    uint32_t Add(T0 a0, T1 a1);

    T& operator[](uint32_t auiIndex)
    {
        return static_cast<T*>(QBuffer())[auiIndex];
    }

    void DestructItems(uint32_t auiStart, uint32_t auiCount)
    {
        T* pBuffer = static_cast<T*>(QBuffer());
        for (uint32_t i = auiStart; i < auiStart + auiCount; ++i)
        {
            pBuffer[i].~T();
        }
    }

    void RemoveLast()
    {
        DestructItems(size - 1, 1);
        --size;
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
};


struct AngleSinCosArc
{
    float GetAngleLength() const;

    AngleSinCos Start;
    AngleSinCos End;
    ANGLE_DIRECTION Dir;
};


struct BSFastNavmeshTriHandle
{
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& aTriHandle)
        : pNavMesh(aTriHandle.pNavMesh), usTriangle(aTriHandle.usTriangle)
    {
    }
    BSFastNavmeshTriHandle() {}

    BSNavmesh* pNavMesh;
    unsigned short usTriangle;
};

struct BSFastNavmeshEdgeHandle : public BSFastNavmeshTriHandle
{
    BSFastNavmeshEdgeHandle(const BSFastNavmeshEdgeHandle& aNavMeshEdgeHandle)
        : BSFastNavmeshTriHandle(aNavMeshEdgeHandle), iEdgeIndex(aNavMeshEdgeHandle.iEdgeIndex)
    {
    }
    BSFastNavmeshEdgeHandle() {}

    int iEdgeIndex;
};

struct BSFastNavmeshEdgeLocation : public BSFastNavmeshEdgeHandle
{
    BSFastNavmeshEdgeLocation(const BSFastNavmeshEdgeLocation& arLocation)
        : BSFastNavmeshEdgeHandle(arLocation), Location(arLocation.Location)
    {
    }
    BSFastNavmeshEdgeLocation() {}

    NiPoint3 Location;
};

struct BSPathSmootherPOV
{
    enum POV_TYPE
    {
        POV_TYPE_INVALID = -1,
        POV_TYPE_LEFT_VERTEX = 0,
        POV_TYPE_RIGHT_VERTEX = 1,
        POV_TYPE_START = 2,
        POV_TYPE_GOAL = 3,
        POV_TYPE_AVOIDNODE = 4,
        POV_TYPE_AVOIDNODE_ACTOR = 5,
        POV_TYPE_NAVMESH_START_EDGE_HELPER = 6,
        POV_TYPE_NAVMESH_GOAL_EDGE_HELPER = 7,
        POV_TYPE_AVOIDNODE_START_HELPER = 8,
        POV_TYPE_AVOIDNODE_GOAL_HELPER = 9
    };

    POV_TYPE eType;
    Sphere SphereData;
    BSFastNavmeshEdgeHandle EdgeHandle;
    float fCostFactor;
    BSPathSmootherPOV* pAvoidNode;
};


class BSPathingLocation
{
public:
    BSPathingLocation(const BSFastNavmeshEdgeLocation& arEdgeLocation);

    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator>* pNavMeshes;
    BSTSmartPointer<BSPathingCell, ::BSTSmartPointerIntrusiveRefCount> spCell;
    unsigned short usTriangle;
    unsigned char uiFlags;
    unsigned char uiClientData;
};

class BSPathingNode
{
public:
    ~BSPathingNode();

    BSPathingLocation Position;
    MovementMessage* spAction;
    NiPoint3 Tangent;
};

namespace
{
    struct GroundNodeAndTangentModifyFunctor
    {
        bool operator()(BSPathingNode&) const
        {
            return true;
        }
    };

    template <typename ModifyFunctor>
    struct NodeAndTangentFunctor
    {
        BSScrapArray<BSPathingNode>& rOutNodes;
        const ModifyFunctor& rModifyFunctor;

        bool operator()(
            const AngleSinCos& arAngle,
            ANGLE_DIRECTION aeDir,
            const BSPathSmootherPOV& arPOV,
            const BSFastNavmeshEdgeLocation& arLocation) const
        {
            BSFastNavmeshEdgeLocation kLocation(arLocation);
            NiPoint3 kTangent = NiPoint3::ZERO;
            if (aeDir == AD_CCW)
            {
                kTangent.x = -arAngle.fSin;
                kTangent.y = arAngle.fCos;
            }
            else
            {
                kTangent.x = arAngle.fSin;
                kTangent.y = -arAngle.fCos;
            }
            kTangent *= arPOV.SphereData.fRadius * 3.0f;
            rOutNodes.Add(BSPathingLocation(kLocation), kTangent);
            bool bSuccess = rModifyFunctor(rOutNodes[rOutNodes.size - 1]);
            if (!bSuccess)
            {
                rOutNodes.RemoveLast();
            }
            return bSuccess;
        }
    };

    bool FindArcMidPoint(
        const BSPathSmootherPOV& arPOV,
        const AngleSinCosArc& arArc,
        const BSFastNavmeshEdgeLocation& arEntryLocation,
        AngleSinCos& arMidPointAngle,
        BSFastNavmeshEdgeLocation& arMidPointLocation);

    template <typename Functor>
    bool IterateOverArc(
        Functor& arNodeAndTangentFunctor,
        const BSPathSmootherPOV& arPOV,
        const AngleSinCosArc& arArc,
        const BSFastNavmeshEdgeLocation& arEntryLocation,
        const BSFastNavmeshEdgeLocation& arExitLocation,
        float afStepAngle);

    // src: PC_PDB_2019 0x142559ae0
    template <typename Functor>
    bool GenerateNodesForArc(
        const AngleSinCosArc& arArc,
        const BSPathSmootherPOV& arPOV,
        const BSFastNavmeshEdgeLocation& arEntryLocation,
        const BSFastNavmeshEdgeLocation& arExitLocation,
        const GenerateNodeForArcParameters& arParameters,
        Functor& arNodeAndTangentFunctor)
    {
        bool bRet = false;
        float fAngleLength = arArc.GetAngleLength();
        if ((fAngleLength > arParameters.fMinThresholdAngle &&
             arPOV.SphereData.fRadius > arParameters.fMinThresholdRadius) ||
            fAngleLength > arParameters.fMaxThresholdAngle)
        {
            bRet = IterateOverArc(
                arNodeAndTangentFunctor,
                arPOV,
                arArc,
                arEntryLocation,
                arExitLocation,
                arParameters.fStepAngle);
        }
        else
        {
            AngleSinCos midPointAngle;
            BSFastNavmeshEdgeLocation midPointLocation;
            bRet = FindArcMidPoint(arPOV, arArc, arEntryLocation, midPointAngle, midPointLocation);
            if (bRet)
            {
                arNodeAndTangentFunctor(midPointAngle, arArc.Dir, arPOV, midPointLocation);
            }
        }
        return bRet;
    }

    template bool GenerateNodesForArc<NodeAndTangentFunctor<GroundNodeAndTangentModifyFunctor> >(
        const AngleSinCosArc&,
        const BSPathSmootherPOV&,
        const BSFastNavmeshEdgeLocation&,
        const BSFastNavmeshEdgeLocation&,
        const GenerateNodeForArcParameters&,
        NodeAndTangentFunctor<GroundNodeAndTangentModifyFunctor>&);
}
