// BSCompoundFrustum: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "NiPoint3.h"
#include "types/NiFrustumPlanes.h"

class BSOcclusionBox;
class BSOcclusionPlane;
class BSOcclusionShape;
class BSPortal;
class NiAVObject;
class NiBound;
class NiCamera;
class NiFrustumPlanes;

class BSCompoundFrustum
{
public:
    static BSCompoundFrustum *Allocate();
    bool Process(const NiBound &);
    bool Process(NiAVObject *);
    bool ProcessPlane(BSOcclusionPlane *);
    void StartGroupIntersection();
    void AddPortal(BSPortal *, bool);
    void AddOcclusionShapeIfBaseVisible(BSOcclusionShape *, const NiFrustumPlanes &, bool &);
    void AddOcclusionPlane(BSOcclusionPlane *);
    bool AddOcclusionBox(BSOcclusionBox *);
    void ShiftOps(int, bool);
    void MakeIntoUnion();
    void BuildForPortal(BSCompoundFrustum *, BSPortal *);
    void GetActivePlaneState(int *, unsigned int);
    void SetActivePlaneState(int *, unsigned int);
    void PrethreadOpList();
    bool TestNotContained(const NiBound &, NiFrustumPlanes &);

    BSTArray<NiFrustumPlanes,BSTArrayHeapAllocator> kPlanes;   // 0x0
    __declspec(align(8)) uint8_t kFunctionOperators[0x18];   // BSTArray<BSCompoundFrustum::FunctionOp,BSTArrayHeapAllocator>, 0x18
    NiFrustumPlanes kViewFrustum;   // 0x30
    NiPoint3 kViewPosition;   // 0xa0
    const NiCamera *pCamera;   // 0xb0
    void *pCPUFeatures;   // const BSCoreUtils::BSCPUFeatures *, 0xb8
    int iFreePlane;   // 0xc0
    int iFreeOp;   // 0xc4
    int iFirstOp;   // 0xc8
    bool bSkipViewFrustum;   // 0xcc
    bool bPrethreaded;   // 0xcd

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static void Free(BSCompoundFrustum *);
    void CopyMembers(BSCompoundFrustum *);
    void Reset();
    bool ProcessOcclusionShape(BSOcclusionShape *);
    void SetCamera(const NiCamera *);
    void StartGroupUnion();
    void EndGroup();
    void AddOcclusionShapeIfVisible(BSOcclusionShape *, BSCompoundFrustum *);
    void MakeIntoIntersection();
    bool QEmpty();
    int QOpCount();
    void RemoveEmptyGroups();
    void VerifyGroups();
    bool QSkipViewFrustum() const;
};   // 0xd0
