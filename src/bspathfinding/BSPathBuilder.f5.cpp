// Functions of bspathfinding/BSPathBuilder in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSTSmallArrayHeapAllocator_112.h"
#include "NiPoint3.h"
#include <math.h>
#include <intrin.h>
#include <new>
#include "shared/IPathBuilder.h"
#include "types/BSNavmeshInfo.h"
#include "types/BSVirtualPathingNode.h"
#include "types/ScrapHeap.h"
#include "types/MeanderSettingsData.h"

// @f4 0x142520ee0  bspathfinding/BSPathBuilder.cpp:2684
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_BSPathBuilder_ApplyMeanderSettings {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS


// src: PC_PDB_2019 BSIntrusiveRefCounted
struct BSIntrusiveRefCounted
{
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }
    void IncRef() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PC_PDB_2019 BSTSmartPointerIntrusiveRefCount
template <class T> struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apObject)
    {
        if (apObject)
            apObject->IncRef();
        return apObject;
    }
    static void Release(T* apObject)
    {
        if (apObject->DecRef() == 0)
            delete apObject;
    }
};

// src: PC_PDB_2019 BSTSmartPointer
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer
{
  public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arRhs) : pPtr(arRhs.pPtr)
    {
        RefManager<T>::Acquire(arRhs.pPtr);
    }
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject)
            RefManager<T>::Release(pObject);
    }

    T* operator->() const { return pPtr; }

    T* pPtr;
};

// src: PC_PDB_2019 BSPathingCell
class BSPathingCell : public BSIntrusiveRefCounted
{
  public:
    virtual ~BSPathingCell();
};

// src: PC_PDB_2019 BSPathingLocation
class BSPathingLocation
{
  public:
    BSPathingLocation(const NiPoint3& arLocation, const BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& arspCell);
    ~BSPathingLocation();
    BSPathingLocation& operator=(const BSPathingLocation& arLocation);
    const BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& GetCell() const;
    bool ResolveNavMeshInfo();
    void SetLocation(const NiPoint3& arLocation);

    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const void* pNavMeshes;
    BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> spCell;
    unsigned short usTriangle;
    unsigned char uiFlags;
    unsigned char uiClientData;
};

// src: PC_PDB_2019 BSTArray
template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase
{
  public:
    BSTArray() {}
    ~BSTArray()
    {
        if (this->QBuffer())
        {
            DestructItems(0, size);
            Allocator::Deallocate();
            size = 0;
        }
    }

    void DestructItems(unsigned int auiStart, unsigned int auiCount)
    {
        if (auiCount)
        {
            T* pItem = static_cast<T*>(this->QBuffer()) + auiStart;
            for (uint64_t i = auiCount; i; --i, ++pItem)
                pItem->~T();
        }
    }

    void Clear()
    {
        if (this->QBuffer())
        {
            DestructItems(0, size);
            Allocator::Deallocate();
            size = 0;
        }
    }

    unsigned int QSize() const { return size; }
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
    bool SetSize(unsigned int auiSize);

    unsigned int Add(const T& arItem)
    {
        unsigned int uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->QAllocSize(), sizeof(T));
        if (uiIndex != 0xFFFFFFFF)
        {
            void* pItem = static_cast<T*>(this->QBuffer()) + uiIndex;
            if (pItem)
                new (pItem) T(arItem);
        }
        return uiIndex;
    }

    bool Insert(unsigned int auiIndex, const T& arItem)
    {
        if (InsertUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->QBuffer(), this->QAllocSize(), auiIndex, sizeof(T)))
        {
            void* pItem = static_cast<T*>(this->QBuffer()) + auiIndex;
            if (pItem)
                new (pItem) T(arItem);
            return true;
        }
        return false;
    }

    void RemoveFast(unsigned int auiIndex)
    {
        if (size == 1)
        {
            if (this->QBuffer())
                size = 0;
        }
        else
        {
            MoveItems(this->QBuffer(), auiIndex, auiIndex + 1, size - auiIndex - 1, sizeof(T));
            --size;
        }
    }
};

// src: PC_PDB_2019 BSPathingNode
class BSPathingNode
{
  public:
    ~BSPathingNode();

    BSPathingLocation Location;
    uint64_t spActionAtNode_pPtr;
    uint64_t unk38;
    uint64_t unk40;
};

// src: PC_PDB_2019 BSPathingSolution
class BSPathingSolution : public BSIntrusiveRefCounted
{
  public:
    float ComputeTotalPathLength() const;

    BSTArray<BSVirtualPathingNode, BSTSmallArrayHeapAllocator<112> > VirtualPathingNodes;
    int iFirstLoadedVirtualNodeIndex;
    int iLastLoadedVirtualNodeIndex;
    BSTArray<BSPathingNode, BSTArrayHeapAllocator> CurrentPathingNodes;
};

// The request's meander settings: a mode and the ranges of the side offset and of the wave length.
struct MeanderSettingsData
{
    int eType;
    float AmplitudeRange_x;
    float AmplitudeRange_y;
    float WavelengthRange_x;
    float WavelengthRange_y;
};

// src: PC_PDB_2019 BSPathingRequest
class BSPathingRequest : public BSIntrusiveRefCounted
{
  public:
    virtual ~BSPathingRequest();

    uint32_t unk0c;
    NiPoint3 StartPoint;
    uint32_t unk1c;
    uint64_t Start_Location_pNavMesh;
    uint64_t Start_Location_pNavMeshes;
    uint64_t Start_Location_spCell_pPtr;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    NiPoint3 GoalPoint;
    uint32_t unk64;
    uint64_t Goal_Location_pNavMesh;
    uint64_t Goal_Location_pNavMeshes;
    uint64_t Goal_Location_spCell_pPtr;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t Restrictions_spAvoidNodeArray_m_pObject;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t ActorAttributes_spLockData_pPtr;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t spDefaultParameters_pPtr;
    MeanderSettingsData MeanderSettings;
};

class BSPathingCellManager
{
  public:
    virtual ~BSPathingCellManager();
    virtual void FindCell(const NiPoint3& arPoint, const BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& arspHintCell,
                          BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& arspCell);
};
extern BSPathingCellManager* BSTSingletonExplicit_BSPathingCellManager_QinstancePtr_pInstanceS;

namespace BSRandom
{
    float Float0To1();
}


// src: PC_PDB_2019 BSPathBuilder
class BSPathBuilder : public IPathBuilder
{
  public:
    void ApplyMeanderSettings();

  private:
    bool CheckStraightPath(BSPathingLocation& arFrom, BSPathingLocation& arTo) const;

    BSPathingLocation StartLocation;
    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;
    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spSolution;
    ScrapHeap* pScrapHeap;
    bool bPathUpdate;
};

static const float fMeanderPi = 3.14159265f;
static const float fMinNodeSpacing = 16.0f;

// src: PC_PDB_2019 0x142520ee0
void BSPathBuilder::ApplyMeanderSettings()
{
    BSPathingRequest* pRequest = spRequest.pPtr;
    if (pRequest->MeanderSettings.eType == ::MeanderSettingsData::MT_None)
        return;
    int iNumPathNodes = spSolution->CurrentPathingNodes.QSize();
    if (iNumPathNodes < 2)
        return;

    struct NodeData
    {
        float fDistance;
        NiPoint3 Point;
    };
    struct WaveSettings
    {
        float fWaveLength;
        float fInsertDistance;
        float fStartDistance;
    };

    NiPoint3 startPoint = pRequest->StartPoint;
    NiPoint3 goalPoint = pRequest->GoalPoint;
    float fWaveRange = pRequest->MeanderSettings.WavelengthRange_y - pRequest->MeanderSettings.WavelengthRange_x;
    bool bAddGoal = (goalPoint - spSolution->CurrentPathingNodes[iNumPathNodes - 1].Location.Location).SqrXYLength() > 0.0001f;
    float fInsertRange = pRequest->MeanderSettings.AmplitudeRange_y - pRequest->MeanderSettings.AmplitudeRange_x;
    bool bAddStart = (startPoint - spSolution->CurrentPathingNodes[0].Location.Location).SqrXYLength() > 0.0001f;

    BSTArray<NodeData, BSScrapArrayAllocator> nodeDataA;
    NodeData newData;
    float fDistance = 0.0f;
    if (bAddStart)
    {
        newData.fDistance = 0.0f;
        newData.Point = startPoint;
        nodeDataA.Add(newData);
        NiPoint3 startDelta = spSolution->CurrentPathingNodes[0].Location.Location;
        startDelta -= startPoint;
        fDistance = sqrtf(startDelta * startDelta);
    }

    for (int i = 0; i < iNumPathNodes; ++i)
    {
        NiPoint3 nodePoint = spSolution->CurrentPathingNodes[i].Location.Location;
        newData.fDistance = fDistance;
        newData.Point = nodePoint;
        nodeDataA.Add(newData);
        if (i < iNumPathNodes - 1)
        {
            NiPoint3 nodeDelta = spSolution->CurrentPathingNodes[i + 1].Location.Location;
            nodeDelta -= nodePoint;
            fDistance += nodeDelta.Length();
        }
    }

    if (bAddGoal)
    {
        NodeData& lastData = nodeDataA[nodeDataA.QSize() - 1];
        newData.fDistance = (goalPoint - lastData.Point).Length() + lastData.fDistance;
        newData.Point = goalPoint;
        nodeDataA.Add(newData);
    }

    int iNumNodes = nodeDataA.QSize();
    const int m0 = (int)nodeDataA.QSize(); (void)m0; const int m1 = (int)nodeDataA.QSize(); (void)m1; const int m2 = (int)nodeDataA.QSize(); (void)m2; const int m3 = (int)nodeDataA.QSize(); (void)m3; const int m4 = (int)nodeDataA.QSize(); (void)m4; const int m5 = (int)nodeDataA.QSize(); (void)m5; const int m6 = (int)nodeDataA.QSize(); (void)m6; const int m7 = (int)nodeDataA.QSize(); (void)m7; const int m8 = (int)nodeDataA.QSize(); (void)m8; const int m9 = (int)nodeDataA.QSize(); (void)m9; const int m10 = (int)nodeDataA.QSize(); (void)m10; const int m11 = (int)nodeDataA.QSize(); (void)m11; const int m12 = (int)nodeDataA.QSize(); (void)m12; const int m13 = (int)nodeDataA.QSize(); (void)m13; const int m14 = (int)nodeDataA.QSize(); (void)m14; const int m15 = (int)nodeDataA.QSize(); (void)m15; const int m16 = (int)nodeDataA.QSize(); (void)m16; const int m17 = (int)nodeDataA.QSize(); (void)m17; const int m18 = (int)nodeDataA.QSize(); (void)m18; const int m19 = (int)nodeDataA.QSize(); (void)m19; const int m20 = (int)nodeDataA.QSize(); (void)m20; const int m21 = (int)nodeDataA.QSize(); (void)m21; const int m22 = (int)nodeDataA.QSize(); (void)m22; const int m23 = (int)nodeDataA.QSize(); (void)m23; const int m24 = (int)nodeDataA.QSize(); (void)m24; const int m25 = (int)nodeDataA.QSize(); (void)m25; const int m26 = (int)nodeDataA.QSize(); (void)m26; const int m27 = (int)nodeDataA.QSize(); (void)m27; const int m28 = (int)nodeDataA.QSize(); (void)m28; const int m29 = (int)nodeDataA.QSize(); (void)m29; const int m30 = (int)nodeDataA.QSize(); (void)m30; const int m31 = (int)nodeDataA.QSize(); (void)m31; const int m32 = (int)nodeDataA.QSize(); (void)m32; const int m33 = (int)nodeDataA.QSize(); (void)m33; const int m34 = (int)nodeDataA.QSize(); (void)m34; const int m35 = (int)nodeDataA.QSize(); (void)m35; const int m36 = (int)nodeDataA.QSize(); (void)m36; const int m37 = (int)nodeDataA.QSize(); (void)m37; const int m38 = (int)nodeDataA.QSize(); (void)m38; const int m39 = (int)nodeDataA.QSize(); (void)m39; const int m40 = (int)nodeDataA.QSize(); (void)m40; const int m41 = (int)nodeDataA.QSize(); (void)m41; const int m42 = (int)nodeDataA.QSize(); (void)m42; const int m43 = (int)nodeDataA.QSize(); (void)m43; const int m44 = (int)nodeDataA.QSize(); (void)m44; const int m45 = (int)nodeDataA.QSize(); (void)m45; const int m46 = (int)nodeDataA.QSize(); (void)m46; const int m47 = (int)nodeDataA.QSize(); (void)m47; const int m48 = (int)nodeDataA.QSize(); (void)m48; const int m49 = (int)nodeDataA.QSize(); (void)m49; const int m50 = (int)nodeDataA.QSize(); (void)m50; const int m51 = (int)nodeDataA.QSize(); (void)m51; const int m52 = (int)nodeDataA.QSize(); (void)m52; const int m53 = (int)nodeDataA.QSize(); (void)m53; const int m54 = (int)nodeDataA.QSize(); (void)m54; const int m55 = (int)nodeDataA.QSize(); (void)m55; const int m56 = (int)nodeDataA.QSize(); (void)m56; const int m57 = (int)nodeDataA.QSize(); (void)m57; const int m58 = (int)nodeDataA.QSize(); (void)m58; const int m59 = (int)nodeDataA.QSize(); (void)m59;
    float fPathLength = spSolution->ComputeTotalPathLength();
    if (fPathLength > pRequest->MeanderSettings.WavelengthRange_x)
    {
        BSTArray<WaveSettings, BSScrapArrayAllocator> waveSettingsA;
        float fWaveStart = 0.0f;
        float fDirection = pRequest->MeanderSettings.eType == ::MeanderSettingsData::MT_StartLeft ? -1.0f : 1.0f;
        while (fWaveStart < fPathLength)
        {
            float fWaveRandom = BSRandom::Float0To1();
            float fInsertRandom = BSRandom::Float0To1();
            WaveSettings waveSettings;
            waveSettings.fWaveLength = fWaveRandom * fWaveRange + pRequest->MeanderSettings.WavelengthRange_x;
            waveSettings.fInsertDistance = (fInsertRandom * fInsertRange + pRequest->MeanderSettings.AmplitudeRange_x) * fDirection;
            waveSettings.fStartDistance = fWaveStart;
            waveSettingsA.Add(waveSettings);
            fWaveStart += waveSettings.fWaveLength;
            fDirection *= -1.0f;
        }

        int iNumWaves = waveSettingsA.QSize();
        for (int w = 0; w < iNumWaves; ++w)
        {
            float finsertDistance[2];
            finsertDistance[0] = waveSettingsA[w].fStartDistance;
            finsertDistance[1] = waveSettingsA[w].fWaveLength * 0.5f + waveSettingsA[w].fStartDistance;
            for (int k = 0; k < 2; ++k)
            {
                float fInsert = finsertDistance[k];
                for (int j = 1; j < iNumNodes; ++j)
                {
                    NodeData& prevData = nodeDataA[j - 1];
                    NodeData& nextData = nodeDataA[j];
                    if (fInsert >= prevData.fDistance && fInsert < nextData.fDistance)
                    {
                        float fSegment = nextData.fDistance - prevData.fDistance;
                        float fRatio;
                        if (fSegment > 0.001f)
                            fRatio = (fInsert - prevData.fDistance) / fSegment;
                        else
                            fRatio = 1.0f;
                        fRatio = fRatio > 1.0f ? 1.0f : (fRatio < 0.0f ? 0.0f : fRatio);
                        NodeData newNodeData;
                        newNodeData.fDistance = fInsert;
                        newNodeData.Point = nextData.Point * fRatio + prevData.Point * (1.0f - fRatio);
                        nodeDataA.Insert(j, newNodeData);
                        ++iNumNodes;
                        break;
                    }
                }
            }
        }

        for (int i = 1; i < iNumNodes; ++i)
            if (nodeDataA[i].fDistance - nodeDataA[i - 1].fDistance <= fMinNodeSpacing)
            {
                nodeDataA.RemoveFast(i);
                --iNumNodes;
                --i;
            }

        if (iNumNodes >= 2)
        {
            struct NodeLocationData
            {
                BSPathingLocation Location;
                NiPoint3 OriginalPoint;
                bool bMeandered;
            };

            BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> sphintCell = spSolution->CurrentPathingNodes[0].Location.GetCell();
            BSTArray<NodeLocationData, BSScrapArrayAllocator> nodeLocations;
            nodeLocations.SetSize(iNumNodes);

            int iWave = 0;
            for (int i = 0; i < iNumNodes; ++i)
            {
                NodeData& nodeData = nodeDataA[i];
                while (iWave < iNumWaves - 1 && nodeData.fDistance > waveSettingsA[iWave].fWaveLength + waveSettingsA[iWave].fStartDistance)
                    ++iWave;
                float fSin = sinf((nodeData.fDistance - waveSettingsA[iWave].fStartDistance) / waveSettingsA[iWave].fWaveLength * fMeanderPi);
                NiPoint3 currentPoint = nodeData.Point;
                NiPoint3 direction;
                if (i == 0)
                    direction = nodeDataA[i + 1].Point - currentPoint;
                else if (i == iNumNodes - 1)
                    direction = currentPoint - nodeDataA[i - 1].Point;
                else
                    direction = (nodeDataA[i + 1].Point - currentPoint) + (currentPoint - nodeDataA[i - 1].Point);
                direction.Unitize();
                NiPoint3 side = direction.Cross(NiPoint3::UNIT_Z);
                float fSideLength = sqrtf(side.x * side.x + side.y * side.y + side.z * side.z);
                if (fSideLength > 1e-06f)
                {
                    float fRecip; { if (i < 0) { if (iWave < 0) fRecip = 1.0f / fSideLength; else fRecip = 1.0f / fSideLength; } else { if (iWave < 0) fRecip = 1.0f / fSideLength; else fRecip = 1.0f / fSideLength; } }
                    side.x *= fRecip;
                    side.y *= fRecip;
                    side.z *= fRecip;
                }
                else
                {
                    side.x = 0.0f;
                    side.y = 0.0f;
                    side.z = 0.0f;
                }
                side *= fSin;

                NiPoint3 newTargetPoint;
                float fIns = waveSettingsA[iWave].fInsertDistance; newTargetPoint.x = currentPoint.x + fIns * side.x; newTargetPoint.y = currentPoint.y + fIns * side.y; newTargetPoint.z = currentPoint.z + fIns * side.z;
                BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> spfinalCell;
                BSTSingletonExplicit_BSPathingCellManager_QinstancePtr_pInstanceS->FindCell(newTargetPoint, sphintCell, spfinalCell);
                BSPathingLocation currentLoc(newTargetPoint, spfinalCell);
                currentLoc.ResolveNavMeshInfo();
                NodeLocationData& locationData = nodeLocations[i];
                locationData.Location = currentLoc;
                locationData.OriginalPoint = currentPoint;
                locationData.bMeandered = fabsf(fSin) > 0.0001f;
            }

            spSolution->CurrentPathingNodes.Clear();
            spSolution->CurrentPathingNodes.SetSize(iNumNodes);

            for (int i = 0; i < iNumNodes; ++i)
            {
                NodeLocationData& locationData = nodeLocations[i];
                if (!locationData.bMeandered)
                    continue;
                if (i == 0)
                {
                    if (CheckStraightPath(locationData.Location, nodeLocations[i + 1].Location))
                        continue;
                }
                else if (i == iNumNodes - 1)
                {
                    if (CheckStraightPath(nodeLocations[i - 1].Location, locationData.Location))
                        continue;
                }
                else
                {
                    BSPathingLocation& nextLocation = nodeLocations[i + 1].Location;
                    if (CheckStraightPath(nodeLocations[i - 1].Location, locationData.Location) && CheckStraightPath(locationData.Location, nextLocation))
                        continue;
                }
                locationData.bMeandered = false;
                locationData.Location.SetLocation(locationData.OriginalPoint);
                locationData.Location.ResolveNavMeshInfo();
                int iRestart = i - 2;
                i = iRestart < 0 ? 0 : iRestart;
            }

            for (int i = 0; i < iNumNodes; ++i)
                spSolution->CurrentPathingNodes[i].Location = nodeLocations[i].Location;
        }
    }
}
}   // namespace ns_BSPathBuilder_ApplyMeanderSettings
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
