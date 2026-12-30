#include "f4_common.h"
#include "BSTArray_inst.h"
#include "types/NavMeshInfo.h"
#include "types/BSNavmesh.h"

template<class T0> struct BSTSmartPointerIntrusiveRefCount;
template<class T0, template<class> class T1> class BSTSmartPointer;


// A navmesh; its first 0x28 bytes are not modelled here.
class NavMesh
{
public:
    char      unk00[0x28];
    BSNavmesh navmesh;   // 0x28
};

template<> class BSTSmartPointer<NavMesh, ::BSTSmartPointerIntrusiveRefCount>
{
public:
    NavMesh* operator->() const { return pPtr; }

    NavMesh* pPtr;   // 0x0
};

class DynamicNavmesh
{
public:
    class BuildThread
    {
    public:
        // One replaced navmesh (layout from the 2019 PC symbols).
        struct NavmeshReplacementRecord
        {
            NavMeshInfo*                                                     pInfo;               // 0x00
            BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount>       spNewNavmesh;        // 0x08
            BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount>       spOriginalNavmesh;   // 0x10
            char                                                             spObstaclesA[0x18];  // 0x18: BSTArray<NiPointer<BSNavmeshObstacleData> >, not modelled here
        };

    private:
        NavmeshReplacementRecord* GetNavmeshReplacementRecord(const BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount>& arspNavmesh);

        char unk00[0x50];   // the thread base and members before the array, not modelled here
        BSTArray<NavmeshReplacementRecord, BSTArrayHeapAllocator> CurrentNavmeshReplacementsA;   // 0x50
    };
};

// src: PC_PDB_2019 0x1424da130
DynamicNavmesh::BuildThread::NavmeshReplacementRecord* DynamicNavmesh::BuildThread::GetNavmeshReplacementRecord(const BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount>& arspNavmesh)
{
    NavmeshReplacementRecord* pResult = 0;
    const __int64 iCount = CurrentNavmeshReplacementsA.size;
    unsigned int uiIndex = 0;
    for (__int64 i = 0; i < iCount; ++uiIndex, ++i)
    {
        const NavmeshReplacementRecord& rRecord = static_cast<NavmeshReplacementRecord*>(CurrentNavmeshReplacementsA.data)[i];
        if (rRecord.spOriginalNavmesh.pPtr == arspNavmesh.pPtr || rRecord.spNewNavmesh.pPtr == arspNavmesh.pPtr || rRecord.pInfo == arspNavmesh->navmesh.QNavmeshInfo())
        {
            pResult = &static_cast<NavmeshReplacementRecord*>(CurrentNavmeshReplacementsA.data)[uiIndex];
            break;
        }
    }
    return pResult;
}
