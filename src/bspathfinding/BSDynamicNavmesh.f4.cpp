// Functions of bspathfinding/BSDynamicNavmesh in the original source (src: PDB 1.10.155).
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIREFOBJECTDECREF_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "Setting.h"
#include <intrin.h>
#include <stdlib.h>
#include <new>
#include <string.h>
#include "MemoryManager.h"
#include <utility>
#include <windows.h>
#include "BSScrapArray.h"
#include "TESForm.h"
#include "BSTArray_inst.h"
#include "NiTransform.h"
#include "BSIntrusiveRefCounted.h"
#include "BSReadWriteLock.h"
#include "NiPoint3A.h"
#include <float.h>
#include <xmmintrin.h>
#include "shared/BSTArrayConstIterator.h"
#include "shared/BSTArrayIteratorBase.h"
#include "shared/BSTIteratorBase.h"
#include "shared/TESChildCell.h"
#include "shared/BSTArrayIterator.h"
#include "shared/hknpThreadSafetyCheck.h"
#include "BSTSingletonSDM.h"
#include "shared/NavMeshInfo.h"
#include "NiPointer.h"
#include "shared/BSEventFlag.h"
#include "shared/BSNavmeshEdgeExtraInfo.h"
#include "shared/BSAutoLockReadLockPolicy.h"
#include "types/BSNavmeshInfo.h"
#include "types/BSNavmeshObstacleData.h"
#include "types/NavMeshObstacleManager.h"
#include "hkAabb16.h"
#include "types/hkBlockStreamAllocator.h"
#include "types/hkPrimaryCommandDispatcher.h"
#include "types/hkSecondaryCommandDispatcher.h"
#include "havok_base.h"
#include "types/bhkNPCollisionObject.h"
#include "types/BSNavmeshObstacleCoverData.h"
#include "types/bhkWorld.h"
#include "types/BSNavmeshObstacleUndoData.h"
#include "types/BSNavmeshClosedDoorInfo.h"
#include "types/BSNavmeshCoverEdge.h"
#include "types/BSNavmeshTriangle.h"
#include "types/BSNavmeshTriangleDoorPortal.h"
#include "types/BSNavmeshVertex.h"
#include "types/BSNavmeshWaypoint.h"
#include "types/BSNavmeshGrid.h"
#include "types/BSPathingCell.h"

// @f4 0x1424d75d0  bspathfinding/BSDynamicNavmesh.cpp:877
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_DynamicNavmesh_UpdateNavmeshTransformsForObject {
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1424d75d0 (function, parameter and local names)
// src: PDB 1.10.155 (class, struct, enumeration, member, method and layout names of the stand-in types; untouched
// ranges are gaps named by their offset)

class BSNavmeshObstacleData;
class NavMesh;
class TESObjectREFR;

// src: PDB 1.10.155 (enumeration MEM_CONTEXT, the enumerator the code sets)
enum MEM_CONTEXT
{
    MC_NM_PATH = 0x4a
};

// src: PDB 1.10.155 (member, the constructor, the destructor, Enter and Leave with their parameters): the thread's
// memory context is set for the scope and the old one put back at its end; the other arguments do not change the code
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        Enter(memContext, overridable, apFile, aiLine);
    }
    ~AutoMemContext() { Leave(); }

    void Enter(MEM_CONTEXT memContext, bool, const char*, int)
    {
        iOldMemContext = static_cast<MEM_CONTEXT>(etMemContextS);
        etMemContextS = memContext;
    }
    void Leave() { etMemContextS = iOldMemContext; }

    MEM_CONTEXT iOldMemContext;
};


// src: PDB 1.10.155 (Acquire and Release with their parameter): the count is the object's reference-counted base
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr) const_cast<BSIntrusiveRefCounted*>(apPtr)->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && const_cast<BSIntrusiveRefCounted*>(apPtr)->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (member, the constructors, the destructor, the dereference and the arrow): the count is the
// object's reference-counted base
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arspOther) : pPtr(arspOther.pPtr) { RefCountPolicy<T>::Acquire(arspOther.pPtr); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    T& operator*() const { return *pPtr; }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

// src: PDB 1.10.155 (member, the constructors, the destructor, the conversion and the dereference)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject) m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject) m_pObject->DecRefCount();
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

protected:
    T* m_pObject;
};



// src: PDB 1.10.155 (class BSTArray over the kit's allocator and base: the constructor, the destructor, begin and end)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArray() {}
    ~BSTArray() {}

    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer())); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer()) + size); }

    BSTArrayConstIterator<T> begin() const { return BSTArrayConstIterator<T>(size == 0 ? 0 : this->QBuffer()); }
    BSTArrayConstIterator<T> end() const
    {
        return BSTArrayConstIterator<T>(size == 0 ? 0 : this->QBuffer() + size);
    }
};

// src: PDB 1.10.155 (base, the assignments with their parameters, the size, 0x10; the flag-only kit
// NiPoint3A header carries no assignment from a NiPoint3, so it is written here over the kit's NiPoint3)
class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    const NiPoint3A& operator=(const NiPoint3& arRhs)
    {
        x = arRhs.x;
        y = arRhs.y;
        z = arRhs.z;
        return *this;
    }
    const NiPoint3A& operator=(const NiPoint3A& arRhs);

    uint8_t unknown00c[0x4]; // 0c
};

// src: PDB 1.10.155 (the assignment with its parameter, members at their offsets, the size, 0x10)
class NiPoint4
{
public:
    const NiPoint4& operator=(const NiPoint4& arRhs)
    {
        float fw = arRhs.v.w;
        float fz = arRhs.v.z;
        float fy = arRhs.v.y;
        float fx = arRhs.v.x;
        v.x = fx;
        v.y = fy;
        v.z = fz;
        v.w = fw;
        return *this;
    }

    struct NiPoint4Struct
    {
        float x;
        float y;
        float z;
        float w;
    };

    union
    {
        NiPoint4Struct v;
        float m_pt[4];
    };
};

// src: PDB 1.10.155 (member at its offset, the size, 0x30)
class NiMatrix3
{
public:
    NiPoint4 m_pEntry[3]; // 00
};

// src: PDB 1.10.155 (the default constructor, members at their offsets, the size, 0x40)
class NiTransform
{
public:
    NiTransform() { m_fScale = 1.0f; }

    NiMatrix3 m_Rotate;   // 00
    NiPoint3 m_Translate; // 30
    float m_fScale;       // 3c
};

// src: PDB 1.10.155 (class, members at their offsets, the size, 0x10; the flag-only kit TESObjectREFR header
// carries no member list, so the form id accessor is written here with the PDB's member)
class TESObjectREFR
{
public:
    unsigned int GetFormID() const { return iFormID; }

private:
    uint8_t unknown000[0x14]; // 00
    unsigned int iFormID;     // 14
    uint8_t unknown018[0x110 - 0x18]; // 18
};

// src: PDB 1.10.155 (class, members at their offsets and QTimeMS, the size, 0x40)
class BSTimer
{
public:
    unsigned __int64 QTimeMS() const { return uiLastTime; }

    uint8_t unknown000[0x18];          // 00
    unsigned __int64 uiLastTime;       // 18
    uint8_t unknown020[0x40 - 0x20];   // 20
};

// appTimer (src: PDB 1.10.155), a .data global with no name in the shared map
extern BSTimer appTimer;

// src: PDB 1.10.155 (nested classes, members at their offsets, the sizes, 0x60 and 0x18)
class BSNavmeshMath
{
public:
    class OrientedBoundingBox
    {
    public:
        NiTransform Transform;     // 00
        NiPoint3 MinLocalPos;      // 40
        NiPoint3 MaxLocalPos;      // 4c
        uint8_t unknown058[0x8];   // 58
    };

    class AxisAlignedBoundingBox
    {
    public:
        AxisAlignedBoundingBox(const OrientedBoundingBox& arOrientedBoundingBox);

        NiPoint3 Min; // 00
        NiPoint3 Max; // 0c
    };
};

// src: PDB 1.10.155 (base, members at their offsets, the size, 0x150; untouched ranges are gaps named by their offset)
class BSNavmeshObstacleData : public NiRefObject
{
public:
    uint8_t unknown010[0x10];          // 10
    NiPoint3A Center;                  // 20
    uint8_t unknown030[0x40];          // 30
    NiMatrix3 Orientation;             // 70
    uint8_t unknown0a0[0x20];          // a0
    NiPoint3A BoxMin;                  // c0
    NiPoint3A BoxMax;                  // d0
    NiPoint3A aabbMin;                 // e0
    NiPoint3A aabbMax;                 // f0
    uint8_t unknown100[0x150 - 0x100]; // 100
};

// src: PDB 1.10.155 (class, the nested operation record, members at their offsets, the size, 0xa0; untouched ranges
// are gaps named by their offset)
class DynamicNavmesh
{
public:
    struct OperationRecord;

    void UpdateNavmeshTransformsForObject(const TESObjectREFR* const apRef, const NiTransform& arTransform, const unsigned char aLayer);

    struct OperationRecord
    {
        unsigned int uiParentID;     // 00
        unsigned char Layer;         // 04
        uint8_t unknown005[0xb];     // 05
        BSNavmeshMath::OrientedBoundingBox Bounds;                 // 10
        BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount> spNavmeshToInject; // 70
        BSNavmeshMath::AxisAlignedBoundingBox NavmeshBounds;       // 78
        BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator> spObstaclesA;        // 90
        BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator> spUndercutObstaclesA; // a8
    };

private:
    uint8_t unknown000[0x68]; // 00
    BSTArray<OperationRecord, BSTArrayHeapAllocator> OperationsA; // 68
    uint8_t unknown080[0x8];                                      // 80
    BSSpinLock kUpdateOperationsLock;                             // 88
    uint8_t unknown090[0x8];                                      // 90
    float LastModificationTime;                                   // 98
    bool bNeedsBuild;                                             // 9c
    bool bWaitingForPathManager;                                  // 9d
    uint8_t unknown09e[0x2];                                      // 9e
};

// src: PC_PDB_2019 0x1424d75d0
void DynamicNavmesh::UpdateNavmeshTransformsForObject(const TESObjectREFR* const apRef, const NiTransform& arTransform,
                                                      const unsigned char aLayer)
{
    AutoMemContext memContext(MC_NM_PATH, false, __FILE__, __LINE__);
    const unsigned int uiFormID = apRef->GetFormID(); // the parent form id every record is compared against (the PDB lists no such local)
    BSAutoLock<BSSpinLock> lock(kUpdateOperationsLock);
    for (OperationRecord& operation : OperationsA)
    {
        if (operation.uiParentID == uiFormID)
        {
            operation.Layer = aLayer;
            operation.Bounds.Transform = arTransform;
            for (NiPointer<BSNavmeshObstacleData>& spObstacle : operation.spUndercutObstaclesA)
            {
                BSNavmeshObstacleData* pObstacle = spObstacle; // Q14: the obstacle pointer the bounds setup reads, kept for the bytes (1,199 B with it, 1,202 B without; the PDB lists no such local)
                pObstacle->Orientation = arTransform.m_Rotate;
                pObstacle->Center = arTransform.m_Translate;
                BSNavmeshMath::OrientedBoundingBox obb;
                obb.Transform = arTransform;
                obb.MinLocalPos = pObstacle->BoxMin;
                obb.MaxLocalPos = pObstacle->BoxMax;
                BSNavmeshMath::AxisAlignedBoundingBox aabb(obb);
                spObstacle->aabbMin = aabb.Min;
                spObstacle->aabbMax = aabb.Max;
            }
            LastModificationTime = appTimer.QTimeMS() * 0.001f;
            bNeedsBuild = true;
        }
    }
}
}   // namespace ns_DynamicNavmesh_UpdateNavmeshTransformsForObject
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

// @f4 0x1424d7a90  bspathfinding/BSDynamicNavmesh.cpp:908
namespace ns_DynamicNavmesh_RemoveNavmeshesForObject {
// The thread's memory-context id.
extern __declspec(thread) uint32_t etMemContextS;
// The current time in milliseconds.
extern uint64_t appTimer_uiLastTime;

// Sets the thread's memory context for its lifetime.
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t auiContext) : uiSaved(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiSaved; }

    uint32_t uiSaved;
};

// src: PC_PDB_2019 (class name)
class TESForm {
public:
    void* unk00;
    uint64_t SourceFiles_pArray;
    uint32_t iFormFlags;
    uint32_t formID;
};

// src: PC_PDB_2019 (class name)
class TESObjectREFR : public TESForm {
};

// src: PC_PDB_2019 (class name)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* begin() { return static_cast<T*>(this->data); }
    T& operator[](uint32_t index) { return begin()[index]; }

    void RemoveFast(uint32_t index, uint32_t count = 1)
    {
        uint32_t moveCount = count;
        if (size - index - count < moveCount) {
            moveCount = size - index - count;
        }
        DestructItems(index, count);
        MoveItems(this->data, index, size - moveCount, moveCount, sizeof(T));
        size -= count;
    }

private:
    void DestructItems(uint32_t index, uint32_t count);
};

// src: PC_PDB_2019 (class name)
class DynamicNavmesh {
public:
    // src: PC_PDB_2019 (class name)
    struct OperationRecord {
        uint32_t uiFormID;
        uint32_t unk04;
        uint64_t PrecutTogglesA_pBuffer;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t NewNavmeshesToPrecutA_pBuffer;
        uint64_t unk28;
        uint64_t unk30;
        uint64_t unk38;
        uint64_t unk40;
        uint64_t unk48;
        uint64_t ActivePrecutIDsA_pTerminator;
        uint64_t unk58;
        uint64_t ActivePrecutIDsA_pTable;
        uint64_t unk68;
        uint64_t unk70;
        uint64_t unk78;
        uint64_t unk80;
        uint64_t unk88;
        uint64_t unk90;
        uint64_t unk98;
        uint64_t unka0;
        uint64_t unka8;
        uint64_t unkb0;
        uint64_t unkb8;
    };

    void RemoveNavmeshesForObject(const TESObjectREFR* const apRef);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t NewNavmeshesToPrecutA_pBuffer;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t ActivePrecutIDsA_pTerminator;
    uint64_t unk58;
    uint64_t ActivePrecutIDsA_pTable;
    BSTArray<OperationRecord> OperationsA;
    BSSpinLock kUpdatePrecutLock;
    BSSpinLock kUpdateOperationsLock;
    void* pBuildThread;
    float LastModificationTime;
    bool bNeedsBuild;
    bool bWaitingForPathManager;
};

// src: PC_PDB_2019 0x1424d7a90
void DynamicNavmesh::RemoveNavmeshesForObject(const TESObjectREFR* const apRef)
{
    MemoryContextScope kContext(0x4a);
    {
        uint32_t uiFormID = apRef->formID;
        BSAutoLock<BSSpinLock> kLock(kUpdateOperationsLock);
        for (int i = 0; i < (int)OperationsA.size; ++i) {
            if (OperationsA[i].uiFormID == uiFormID) {
                OperationsA.RemoveFast(i);
                --i;
                LastModificationTime = (float)appTimer_uiLastTime * 0.001f;
                bNeedsBuild = true;
            }
        }
    }
}
}   // namespace ns_DynamicNavmesh_RemoveNavmeshesForObject

// @f4 0x1424d7cf0  bspathfinding/BSDynamicNavmesh.cpp:688
namespace ns_DynamicNavmesh_Update {
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* hHandle, unsigned long dwMilliseconds);

extern __declspec(thread) int32_t etMemContextS;

struct MemoryContextScope {
    MemoryContextScope(int32_t aiContext)
    {
        iPrevious = etMemContextS;
        etMemContextS = aiContext;
    }
    ~MemoryContextScope() { etMemContextS = iPrevious; }

    int32_t iPrevious;
};

class BSPathManager {
public:
    static BSPathManager* QInstance();
    void RequestPause();
    bool QPaused();
    void Resume();
};

extern uint32_t BSPathManager_QInstance_local_static_guard;
extern BSPathManager BSPathManager_QInstance_instance;
void* BSPathManager_ctor(void* apThis);
void atexit_BSPathManager_QInstance_instance();


extern NavMeshObstacleManager* BSTSingletonSDMBase_pinstanceS_NavMeshObstacleManager;


struct hknpReadScope {
    hknpReadScope(hknpThreadSafetyCheck& arCheck) : pCheck(&arCheck) { pCheck->acquireReadAccess(); }
    ~hknpReadScope() { pCheck->releaseReadAccess(); }

    hknpThreadSafetyCheck* pCheck;
};

class hknpMotionManager;
class hknpBody;
class hkStringPtr;
class hknpBodyId;
class hknpBodyManager;
class hknpMotion;
class hknpConstraint;
class hknpModifierManager;
class hknpSimulation;
class hknpSpaceSplitter;
class hknpBroadPhase;
class hknpCollisionCacheManager;
class hknpCollisionDispatcher;
class hknpCollisionQueryDispatcherBase;
class hknpContactConstraintSolver;
class hknpConstraintAtomSolver;
class hknpSolverVelocity;
class hknpSolverSumVelocity;
class hknpDeactivationManager;
class hknpMaterialLibrary;
class hknpMotionPropertiesLibrary;
class hknpBodyQualityLibrary;
class hknpShapeTagCodec;
class hknpNullShapeTagCodec;
class hknpEventDispatcher;
class hknpInternalCommandProcessor;
class hknpPostCollideTask;
class hknpPostSolveTask;
class hknpSimulationContext;
class hknpActionManager;
class hknpWorld {
public:
    void* unk000;
    void* unk008;
    hknpWorld* m_bodyManager_m_world;
    hknpMotionManager* m_bodyManager_m_motionManager;
    hknpBody* m_bodyManager_m_bodies_m_data;
    void* unk028;
    void* unk030;
    hkAabb16* m_bodyManager_m_previousAabbs_m_data;
    void* unk040;
    hkStringPtr* m_bodyManager_m_bodyNames_m_data;
    void* unk050;
    void* m_bodyManager_m_propertyMap_m_elem;
    void* unk060;
    void* unk068;
    void* unk070;
    hknpBodyId* m_bodyManager_m_activeBodyIds_m_data;
    void* unk080;
    void* m_bodyManager_m_bodyIdToCellIndexMap_m_data;
    void* unk090;
    void* m_bodyManager_m_scheduledBodyChanges_m_data;
    void* unk0A0;
    void* m_bodyManager_m_scheduledBodyChangeIndices_m_data;
    void* unk0B0;
    hknpBodyId* m_bodyManager_m_bodiesToAddAsActive_m_data;
    void* unk0C0;
    hknpBodyId* m_bodyManager_m_bodiesToAddAsInactive_m_data;
    void* unk0D0;
    hknpBodyManager* m_motionManager_m_bodyManager;
    hknpMotion* m_motionManager_m_motions_m_data;
    void* unk0E8;
    void* unk0F0;
    void* unk0F8;
    void* unk100;
    void* m_motionManager_m_activeMotionGrid_m_data;
    void* unk110;
    void* unk118;
    hknpWorld* m_constraintManager_m_world;
    hknpConstraint* m_constraintManager_m_constraintBuffer;
    void* unk130;
    void* unk138;
    void* unk140;
    void* unk148;
    hknpModifierManager* m_modifierManager;
    hkBlockStreamAllocator* m_persistentStreamAllocator_m_pntr;
    hkBlockStreamAllocator* m_stepLocalStreamAllocator;
    hknpSimulation* m_simulation;
    hknpSpaceSplitter* m_spaceSplitter;
    hknpBroadPhase* m_broadPhase;
    void* unk180;
    void* unk188;
    void* unk190;
    void* unk198;
    void* unk1A0;
    void* unk1A8;
    void* unk1B0;
    void* unk1B8;
    void* unk1C0;
    void* unk1C8;
    void* unk1D0;
    void* unk1D8;
    void* unk1E0;
    void* unk1E8;
    hknpCollisionCacheManager* m_collisionCacheManager;
    hknpCollisionDispatcher* m_collisionDispatcher;
    hknpCollisionQueryDispatcherBase* m_collisionQueryDispatcher;
    void* unk208;
    hkBlockStreamAllocator* m_lastFrameContactData_m_allocator;
    void* unk218;
    void* m_lastFrameContactData_m_blockStreamPpu;
    void* unk228;
    void* m_lastFrameContactData_m_blocks_m_data;
    void* unk238;
    void* unk240;
    void* unk248;
    void* unk250;
    void* unk258;
    void* unk260;
    void* unk268;
    void* unk270;
    void* unk278;
    void* unk280;
    void* unk288;
    void* unk290;
    void* unk298;
    void* unk2A0;
    void* unk2A8;
    void* unk2B0;
    void* unk2B8;
    void* unk2C0;
    void* unk2C8;
    void* unk2D0;
    void* unk2D8;
    void* unk2E0;
    void* unk2E8;
    void* unk2F0;
    void* unk2F8;
    void* unk300;
    void* unk308;
    void* unk310;
    hknpContactConstraintSolver* m_contactSolver;
    hknpConstraintAtomSolver* m_constraintAtomSolver;
    void* unk328;
    void* unk330;
    void* unk338;
    void* unk340;
    void* unk348;
    void* unk350;
    void* unk358;
    void* unk360;
    void* unk368;
    void* unk370;
    void* unk378;
    void* unk380;
    void* unk388;
    void* unk390;
    void* unk398;
    void* unk3A0;
    void* unk3A8;
    void* unk3B0;
    void* unk3B8;
    void* unk3C0;
    void* unk3C8;
    void* unk3D0;
    void* unk3D8;
    void* unk3E0;
    void* unk3E8;
    void* unk3F0;
    int32_t m_solverInfo_m_expectedDeltaTime;
    int32_t m_solverInfo_m_stepSolveCount;
    void* unk400;
    void* unk408;
    void* unk410;
    void* unk418;
    void* unk420;
    void* unk428;
    void* unk430;
    void* unk438;
    void* unk440;
    void* unk448;
    void* unk450;
    void* unk458;
    void* unk460;
    void* unk468;
    void* unk470;
    hknpSolverVelocity* m_solverVelocities_m_data;
    void* unk480;
    hknpSolverSumVelocity* m_solverSumVelocities_m_data;
    void* unk490;
    void* unk498;
    hknpDeactivationManager* m_deactivationManager;
    void* unk4A8;
    void* m_signals_m_worldDestroyed_m_slots_m_ptrAndInt;
    void* m_signals_m_worldShifted_m_slots_m_ptrAndInt;
    void* m_signals_m_bodyBufferFull_m_slots_m_ptrAndInt;
    void* m_signals_m_bodyBufferChanged_m_slots_m_ptrAndInt;
    void* m_signals_m_bodyCreated_m_slots_m_ptrAndInt;
    void* m_signals_m_bodyAdded_m_slots_m_ptrAndInt;
    void* m_signals_m_bodyRemoved_m_slots_m_ptrAndInt;
    void* m_signals_m_bodyDestroyed_m_slots_m_ptrAndInt;
    void* m_signals_m_motionBufferFull_m_slots_m_ptrAndInt;
    void* m_signals_m_motionBufferChanged_m_slots_m_ptrAndInt;
    void* m_signals_m_motionCreated_m_slots_m_ptrAndInt;
    void* m_signals_m_motionDestroyed_m_slots_m_ptrAndInt;
    void* m_signals_m_staticBodyMoved_m_slots_m_ptrAndInt;
    void* m_signals_m_bodySwitchStaticDynamic_m_slots_m_ptrAndInt;
    void* m_signals_m_bodyAttached_m_slots_m_ptrAndInt;
    void* m_signals_m_bodyDetached_m_slots_m_ptrAndInt;
    void* m_signals_m_bodyShapeChanged_m_slots_m_ptrAndInt;
    void* m_signals_m_bodyChanged_m_slots_m_ptrAndInt;
    void* m_signals_m_constraintBufferFull_m_slots_m_ptrAndInt;
    void* m_signals_m_constraintBufferChanged_m_slots_m_ptrAndInt;
    void* m_signals_m_constraintCreated_m_slots_m_ptrAndInt;
    void* m_signals_m_constraintDestroyed_m_slots_m_ptrAndInt;
    void* m_signals_m_constraintEnabled_m_slots_m_ptrAndInt;
    void* m_signals_m_constraintDisabled_m_slots_m_ptrAndInt;
    void* m_signals_m_immediateConstraintAdded_m_slots_m_ptrAndInt;
    void* m_signals_m_preCollide_m_slots_m_ptrAndInt;
    void* m_signals_m_postCollide_m_slots_m_ptrAndInt;
    void* m_signals_m_preSolve_m_slots_m_ptrAndInt;
    void* m_signals_m_postSolve_m_slots_m_ptrAndInt;
    hkPrimaryCommandDispatcher* m_commandDispatcher;
    hkSecondaryCommandDispatcher* m_traceDispatcher_m_pntr;
    void* m_userData;
    void* unk5B0;
    void* unk5B8;
    hkReferencedObject* m_defaultModifierSet_m_pntr;
    hknpMaterialLibrary* m_materialLibrary_m_pntr;
    hknpMotionPropertiesLibrary* m_motionPropertiesLibrary_m_pntr;
    hknpBodyQualityLibrary* m_qualityLibrary_m_pntr;
    void* m_dirtyMaterials_m_storage_m_words_m_data;
    void* unk5E8;
    void* unk5F0;
    void* m_dirtyQualities_m_storage_m_words_m_data;
    void* unk600;
    void* unk608;
    void* m_shapeManager_m_mutableShapeInfos_m_data;
    void* unk618;
    void* m_shapeManager_m_freeMutableShapeInfos_m_data;
    void* unk628;
    void* unk630;
    hknpShapeTagCodec* m_shapeTagCodec_m_pntr;
    hknpNullShapeTagCodec* m_nullShapeTagCodec;
    hknpEventDispatcher* m_eventDispatcher_m_pntr;
    hknpInternalCommandProcessor* m_internalPhysicsCommandDispatcher_m_pntr;
    void* unk658;
    hknpPostCollideTask* m_postCollideTask;
    hknpPostSolveTask* m_postSolveTask;
    void* unk670;
    hknpSimulationContext* m_simulationContext;
    hknpActionManager* m_actionManager;
    void* unk688;
    hknpThreadSafetyCheck m_threadSafetyCheck;
};

class hkTaskQueue;
class hkbnpPhysicsInterface;
class bhkWorld {
public:
    void* unk000;
    void* unk008;
    hkTaskQueue* spTaskQueue_m_pntr;
    void* StepListenerA_pBuffer;
    void* unk020;
    void* unk028;
    hkbnpPhysicsInterface* spBehaviorInterface_m_pntr;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    hknpWorld* pWorld;
};

class TESObjectCELL {
public:
    bhkWorld* GetHavokWorld();
};

class TES {
public:
    TESObjectCELL* GetCurrentCell();
};

extern TES* tes_2;
extern uint64_t appTimer_uiLastTime;

class DynamicNavmesh {
public:
    class BuildThread {
    public:
        void Finish();
        void ClearTask();
        bool HasTask() const { return pTask != 0; }
        bool IsFinished() const { return WaitForSingleObject(hFinishedEvent, 0) == 0; }

        void* unk000;
        void* PrecutTogglesA_pBuffer;
        void* unk010;
        void* unk018;
        void* NewNavmeshesToPrecutA_pBuffer;
        void* unk028;
        void* unk030;
        void* unk038;
        void* unk040;
        void* unk048;
        void* ActivePrecutIDsA_pTerminator;
        void* unk058;
        void* ActivePrecutIDsA_pTable;
        void* OperationsA_pBuffer;
        void* unk070;
        void* unk078;
        void* unk080;
        void* unk088;
        void* unk090;
        void* unk098;
        void* hFinishedEvent;
        void* pTask;
    };

    void Update();

private:
    void SubmitBuildTask();

public:
    void* unk000;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    BuildThread* pBuildThread;
    float LastModificationTime;
    bool bNeedsBuild;
    bool bWaitingForPathManager;
};

// src: PC_PDB_2019 0x1424d7cf0
void DynamicNavmesh::Update()
{
    MemoryContextScope scope(0x4a);
    if (pBuildThread->HasTask()) {
        if (pBuildThread->IsFinished()) {
            if (!bWaitingForPathManager) {
                BSPathManager::QInstance()->RequestPause();
                bWaitingForPathManager = true;
            }
            // Q14: BSPathManager::QInstance inlined here, with its function-local static "instance" written out by
            // hand, because the shared symbol map has no names for it or its guard yet
            if (!(BSPathManager_QInstance_local_static_guard & 1)) {
                BSPathManager_QInstance_local_static_guard |= 1;
                BSPathManager_ctor(&BSPathManager_QInstance_instance);
                atexit(atexit_BSPathManager_QInstance_instance);
            }
            if (BSPathManager_QInstance_instance.QPaused()) {
                BSTSingletonSDMBase_pinstanceS_NavMeshObstacleManager->RequestPause();
                if (BSTSingletonSDMBase_pinstanceS_NavMeshObstacleManager->eState == 3) {
                    pBuildThread->Finish();
                    pBuildThread->ClearTask();
                    BSPathManager::QInstance()->Resume();
                    BSTSingletonSDMBase_pinstanceS_NavMeshObstacleManager->Resume();
                    BSTSingletonSDMBase_pinstanceS_NavMeshObstacleManager->QueueUpdateAllObstacle();
                    bWaitingForPathManager = false;
                }
            }
        }
    } else if (bNeedsBuild) {
        if (static_cast<float>(appTimer_uiLastTime) * 0.001f - LastModificationTime > 5.0f) {
            TES* pTES = tes_2;
            if (pTES) {
                TESObjectCELL* pCell = pTES->GetCurrentCell();
                if (pCell && pCell->GetHavokWorld() && pCell->GetHavokWorld()->pWorld) {
                    hknpWorld* pWorld = pCell->GetHavokWorld()->pWorld;
                    int32_t iValue;
                    {
                        hknpReadScope lock(pWorld->m_threadSafetyCheck);
                        iValue = pWorld->m_solverInfo_m_stepSolveCount;
                    }
                    if (iValue) {
                        BSTSingletonSDMBase_pinstanceS_NavMeshObstacleManager->RequestPause();
                        if (BSTSingletonSDMBase_pinstanceS_NavMeshObstacleManager->eState == 3) {
                            SubmitBuildTask();
                            BSTSingletonSDMBase_pinstanceS_NavMeshObstacleManager->Resume();
                        }
                    }
                }
            }
        }
    }
}
}   // namespace ns_DynamicNavmesh_Update

// @f4 0x1424d7f60  bspathfinding/BSDynamicNavmesh.cpp:951
namespace ns_DynamicNavmesh_SetPrecutActivation {
extern __declspec(thread) unsigned etMemContextS;
struct ScopedMemoryContext {
  unsigned previous;
  ScopedMemoryContext(unsigned id) : previous(etMemContextS) {
    etMemContextS = id;
  }
  ~ScopedMemoryContext() { etMemContextS = previous; }
};
extern unsigned long long appTimer_uiLastTime;
extern const void *BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void *BSTArrayBase_IAllocatorFunctor_vftable[];
namespace BSCRC32 {
void GenerateCRC(unsigned &aiCRC, unsigned auiData, unsigned aInitialValue);
}
extern bool BSTScatterTableKernel_SetAt_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor(void *, void *, unsigned, const unsigned &,
                          const unsigned &, void *);
extern void BSTScatterTableBase_Rehash_uint_BSTSetKeyValuePolicy(void *);
namespace BSNavmeshMath {
class __declspec(align(16)) OrientedBoundingBox {
public:
  float rotation[3][4];
  NiPoint3 translation;
  float scale;
  NiPoint3 MinLocalPos, MaxLocalPos;
  OrientedBoundingBox() : scale(1.0f) {}
  OrientedBoundingBox &operator=(const OrientedBoundingBox &);
};
} // namespace BSNavmeshMath
struct PrecutEntry {
  unsigned key;
  PrecutEntry *next;
};
struct PrecutTable {
  unsigned traits, capacity, freeCount, lastFree;
  PrecutEntry *sentinel;
  void *allocator;
  PrecutEntry *entries;
  static unsigned Hash(unsigned key) {
    unsigned hash;
    BSCRC32::GenerateCRC(hash, key, 0);
    return hash;
  }
  __forceinline PrecutEntry *Find(unsigned key) const {
    unsigned hash = Hash(key);
    PrecutEntry *found = 0;
    if (entries) {
      PrecutEntry *entry = &entries[hash & (capacity - 1)];
      if (entry && entry->next) {
        do {
          if (entry->key == key) {
            found = entry;
            break;
          }
          entry = entry->next;
        } while (entry && entry != sentinel);
      }
    }
    return found;
  }
  __forceinline void Insert(const unsigned &key, unsigned hash) {
    struct NoOpPreviousValueFunctor {
    } ignore;
    while (!BSTScatterTableKernel_SetAt_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor(this, entries, hash, key, key, &ignore))
      BSTScatterTableBase_Rehash_uint_BSTSetKeyValuePolicy(this);
  }
  __forceinline void Remove(unsigned key) {
    unsigned hash = Hash(key);
    if (!entries)
      return;
    PrecutEntry *entry = &entries[hash & (capacity - 1)];
    if (!entry->next)
      return;
    PrecutEntry *previous = 0;
    do {
      if (entry->key == key) {
        PrecutEntry *next = entry->next;
        if (next == sentinel) {
          if (previous)
            previous->next = sentinel;
          entry->next = 0;
        } else {
          entry->next = 0;
          memcpy_s(entry, sizeof(*entry), next, sizeof(*next));
          next->next = 0;
        }
        ++freeCount;
        return;
      }
      previous = entry;
      entry = entry->next;
    } while (entry != sentinel);
  }
};
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  T &Append() {
    struct HeapFunctor {
      const void *const *vtable;
      BSTArrayHeapAllocator *allocator;
    };
    HeapFunctor functor = {BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable, this};
    unsigned index = AddUninitialized(
        reinterpret_cast<IAllocatorFunctor &>(functor), capacity, sizeof(T));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != ~0u)
      new (static_cast<T *>(data) + index) T;
    return static_cast<T *>(data)[index];
  }
};
class DynamicNavmesh {
  struct PrecutActivationRecord {
    unsigned PrecutID;
    BSNavmeshMath::OrientedBoundingBox Bounds;
    bool SetActive;
  };
  char singletonState[8];
  BSTArray<PrecutActivationRecord> PrecutTogglesA;
  BSTArray<unsigned> NewNavmeshesToPrecutA;
  void *setState;
  PrecutTable ActivePrecutIDsA;
  char OperationsA[24];
  BSSpinLock kUpdatePrecutLock, kUpdateOperationsLock;
  void *pBuildThread;
  float LastModificationTime;
  bool bNeedsBuild;

public:
  void SetPrecutActivation(unsigned, BSNavmeshMath::OrientedBoundingBox &,
                           bool);
};

// src: PC_PDB_2019 0x1424d7f60
void DynamicNavmesh::SetPrecutActivation(
    unsigned aPrecutID, BSNavmeshMath::OrientedBoundingBox &arOBB,
    bool aIsActive) {
  unsigned id = aPrecutID;
  ScopedMemoryContext context(74);
  BSAutoLock<BSSpinLock> lock(kUpdatePrecutLock);
  if (static_cast<unsigned char>(aIsActive) !=
      static_cast<unsigned char>(ActivePrecutIDsA.Find(id) != 0)) {
    if (aIsActive)
      ActivePrecutIDsA.Insert(aPrecutID, PrecutTable::Hash(id));
    else
      ActivePrecutIDsA.Remove(id);
    PrecutActivationRecord &record = PrecutTogglesA.Append();
    record.PrecutID = id;
    record.Bounds = arOBB;
    record.SetActive = aIsActive;
    LastModificationTime = static_cast<float>(appTimer_uiLastTime) * 0.001f;
    bNeedsBuild = true;
  }
}
}   // namespace ns_DynamicNavmesh_SetPrecutActivation

// @f4 0x1424d8240  bspathfinding/BSDynamicNavmesh.cpp:978
namespace ns_DynamicNavmesh_ApplyActivePrecutsToNavmesh {
// The pathfinding side of a navmesh form; only the slot used here is named (name reasoned: it gives the form ID).
class BSNavmesh
{
public:
    virtual ~BSNavmesh();
    virtual uint32_t QFormID() const;   // 0x08
};

// src: PC_PDB_2019 (NavMesh: the form part up to 0x28, then BSNavmesh; only that base is modelled)
class NavMesh
{
public:
    unsigned char pad_0000[0x28];
    BSNavmesh kNavmesh;   // 0x28
};

template<class T0> struct BSTSmartPointerIntrusiveRefCount;
template<class T0, template<class> class T1 = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer
{
public:
    T0* operator->() const { return pPtr; }

    T0* pPtr;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
};

// src: PC_PDB_2019 (DynamicNavmesh; the arrays not used here are kept as opaque blocks)
class DynamicNavmesh
{
public:
    unsigned char SingletonBase[0x8];                                 // 0x00
    unsigned char PrecutTogglesA[0x18];                               // 0x08
    BSTArray<uint32_t, BSTArrayHeapAllocator> NewNavmeshesToPrecutA;  // 0x20
    unsigned char ActivePrecutIDsA[0x30];                             // 0x38
    unsigned char OperationsA[0x18];                                  // 0x68
    BSSpinLock kUpdatePrecutLock;                                     // 0x80
    void ApplyActivePrecutsToNavmesh(const BSTSmartPointer<NavMesh>& arspNavmesh);
};

// The thread's memory context (declared the same way in Setting.h): allocations are filed under its current value.
extern __declspec(thread) uint32_t etMemContextS;

// Files the allocations of its scope under a memory context and restores the previous one at scope exit.
class MemoryContextScope
{
public:
    explicit MemoryContextScope(uint32_t auiContext) : uiPreviousContext(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPreviousContext; }

private:
    uint32_t uiPreviousContext;
};


// src: PC_PDB_2019 0x1424d8240
void DynamicNavmesh::ApplyActivePrecutsToNavmesh(const BSTSmartPointer<NavMesh>& arspNavmesh)
{
    MemoryContextScope kContext(0x4a);
    BSAutoLock<BSSpinLock> kLock(kUpdatePrecutLock);
    const uint32_t uiFormID = arspNavmesh->kNavmesh.QFormID();
    BSTArray<uint32_t, BSTArrayHeapAllocator>& rArray = NewNavmeshesToPrecutA;
    uint32_t uiIndex = 0xFFFFFFFF;
    const uint32_t uiSize = rArray.size;
    for (uint32_t i = 0; i < uiSize && uiIndex == 0xFFFFFFFF; ++i)
    {
        if (rArray[i] == uiFormID)
            uiIndex = i;
    }
    if (uiIndex == 0xFFFFFFFF)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kAllocator(&rArray);
        const uint32_t uiNew = rArray.AddUninitialized(kAllocator, rArray.capacity, sizeof(uint32_t));
        if (uiNew != 0xFFFFFFFF)
            new (&rArray[uiNew]) uint32_t(uiFormID);
    }
}
}   // namespace ns_DynamicNavmesh_ApplyActivePrecutsToNavmesh

// @f4 0x1424d84c0  bspathfinding/BSDynamicNavmesh.cpp:666
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_DynamicNavmesh_SubmitBuildTask {
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019, array base classes and CopyTo declaration
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    template <class U, class OtherAllocator>
    bool CopyTo(BSTArray<U, OtherAllocator>& destination) const;

    BSTArray& operator=(BSTArray&& source)
    {
        if (this->data) {
            this->Deallocate();
            size = 0;
        }

        std::swap(size, source.size);
        std::swap(this->capacity, source.capacity);
        std::swap(this->data, source.data);
        return *this;
    }
};

// src: PC_PDB_2019, singleton base and active precut set


class BSTScatterTableDefaultHashPolicy;

template <class Key, class HashPolicy>
class BSTSet {
    struct Entry;
    uintptr_t unk00;
    uint32_t unk08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    const Entry* sentinel;
    uintptr_t unk20;
    Entry* entries;
};

// src: PC_PDB_2019, allocation context guard
enum MEM_CONTEXT {
    DynamicNavmeshBuild = 0x4a // src: reasoned name, allocation context used for navmesh builds
};

class AutoMemContext {
public:
    explicit AutoMemContext(MEM_CONTEXT context, bool = false, const char* = nullptr, int = 0)
        : previousContext(etMemContextS)
    {
        etMemContextS = static_cast<uint32_t>(context);
    }

    ~AutoMemContext() { etMemContextS = previousContext; }

private:
    uint32_t previousContext;
};

// src: PC_PDB_2019, intrusive smart pointer used by the navigation mesh code
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    explicit BSTSmartPointer(T* pointer) : pPtr(pointer)
    {
        if (pPtr)
            pPtr->IncRef();
    }

    ~BSTSmartPointer()
    {
        if (pPtr && pPtr->DecRef() == 0)
            delete pPtr;
    }

    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        T* previous = pPtr;
        T* replacement = other.pPtr;
        if (replacement != previous) {
            if (replacement)
                replacement->IncRef();
            pPtr = replacement;
            if (previous && previous->DecRef() == 0)
                delete previous;
        }
        return *this;
    }

    bool HasValue() const { return pPtr != nullptr; }
    T* operator->() const { return pPtr; }

private:
    T* pPtr;
};

// src: PC_PDB_2019, class and member declarations
class DynamicNavmesh : public BSTSingletonSDM<DynamicNavmesh, BSTSingletonSDMOpStaticBuffer> {
    struct PrecutActivationRecord;
    struct OperationRecord;

public:
    class BuildTask {
    public:
        BuildTask() throw() : refCount(0) {} // Q14: The task constructor only initializes its arrays.
        static void* operator new(size_t size) throw()
        {
            return MemoryManager::Instance().Allocate(size, 0, false);
        }

        static void operator delete(void* memory)
        {
            MemoryManager::Instance().Deallocate(memory, false);
        }
        ~BuildTask();

        void IncRef() { _InterlockedIncrement(&refCount); }
        long DecRef() { return _InterlockedDecrement(&refCount); }

        long refCount; // src: reasoned name, intrusive task reference count
        BSTArray<OperationRecord> BuildOperationsA; // src: PDB 1.10.155
        BSTArray<PrecutActivationRecord> BuildPrecutTogglesA; // src: PDB 1.10.155
        BSTArray<unsigned int> BuildNewNavmeshesToPrecutA; // src: PDB 1.10.155
    };

private:
    class BuildThread {
        uintptr_t unk00;
        uintptr_t unk08;
        uintptr_t unk10;
        uintptr_t unk18;
        uintptr_t unk20;
        uintptr_t unk28;
        uintptr_t unk30;
        uintptr_t unk38;
        uintptr_t unk40;
        uintptr_t unk48;
        uintptr_t unk50;
        uintptr_t unk58;
        uintptr_t unk60;
        uintptr_t unk68;
        uintptr_t unk70;
        uintptr_t unk78;
        uintptr_t unk80;
        uintptr_t unk88;
        uintptr_t unk90;
        struct WorkEvent {
            HANDLE hEvent;
        };
        WorkEvent HasWork; // src: PDB 1.10.155
        uintptr_t unkA0;
        BSTSmartPointer<BuildTask> spBuildTask; // src: PDB 1.10.155

        void ResetAllNavmeshReplacements();
        void CreateRecordsForOverlappedNavmeshes();

    public:
        // src: reasoned name, queues a task only if the worker has no task
        void SubmitTask(const BSTSmartPointer<BuildTask>& task)
        {
            if (!spBuildTask.HasValue()) {
                spBuildTask = task;
                ResetAllNavmeshReplacements();
                CreateRecordsForOverlappedNavmeshes();
                SetEvent(HasWork.hEvent);
            }
        }
    };

    BSTArray<PrecutActivationRecord> PrecutTogglesA;
    BSTArray<unsigned int> NewNavmeshesToPrecutA;
    BSTSet<unsigned int, BSTScatterTableDefaultHashPolicy> ActivePrecutIDsA;
    BSTArray<OperationRecord> OperationsA;
    BSSpinLock kUpdatePrecutLock;
    BSSpinLock kUpdateOperationsLock;
    BuildThread* pBuildThread;
    float LastModificationTime;
    bool bNeedsBuild;
    bool bWaitingForPathManager;

    void SubmitBuildTask();
};

// src: PC_PDB_2019 0x1424d84c0
void DynamicNavmesh::SubmitBuildTask()
{
    AutoMemContext memoryContext(DynamicNavmeshBuild);
    BSAutoLock<BSSpinLock> operationsLock(kUpdateOperationsLock);
    BSAutoLock<BSSpinLock> precutLock(kUpdatePrecutLock);
    BSTSmartPointer<BuildTask> task(new BuildTask);

    OperationsA.CopyTo(task->BuildOperationsA);
    task->BuildPrecutTogglesA = std::move(PrecutTogglesA);
    task->BuildNewNavmeshesToPrecutA = std::move(NewNavmeshesToPrecutA);
    pBuildThread->SubmitTask(task);
    bNeedsBuild = false;
}
}   // namespace ns_DynamicNavmesh_SubmitBuildTask
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1424d98f0  bspathfinding/BSDynamicNavmesh.cpp:2260
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_DynamicNavmesh_BuildThread_Finish {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

struct MemoryContextScope {
    MemoryContextScope(uint32_t uiContext) : uiPrevious(etMemContextS) { etMemContextS = uiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(T* apPtr) : pPtr(0) {
        if (apPtr) {
            apPtr->IncRefCount();
            pPtr = apPtr;
        }
    }
    BSTSmartPointer& operator=(T* apPtr) {
        if (pPtr != apPtr) {
            if (pPtr && pPtr->DecRefCount() == 0)
                delete pPtr;
            if (apPtr)
                apPtr->IncRefCount();
            pPtr = apPtr;
        }
        return *this;
    }
    ~BSTSmartPointer() {
        T* p = pPtr;
        if (p) {
            if (p->DecRefCount() == 0)
                delete p;
        }
    }
    operator T*() const { return pPtr; }
    T* operator->() const { return pPtr; }
    T* get() const { return pPtr; }

    T* pPtr;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() {}
    ~BSTArray() { Clear(); }

    T* begin() {
        if (!size)
            return 0;
        return reinterpret_cast<T*>(this->QBuffer());
    }
    T* end() {
        if (!size)
            return 0;
        return reinterpret_cast<T*>(this->QBuffer()) + size;
    }

    void Clear() {
        if (this->data) {
            this->Deallocate();
            size = 0;
        }
    }

    uint32_t Find(const T& aVal) const {
        uint32_t uiFound = 0xFFFFFFFF;
        uint32_t uiSize = size;
        for (uint32_t i = 0; i < uiSize && uiFound == 0xFFFFFFFF; ++i) {
            if (reinterpret_cast<const T*>(this->data)[i] == aVal)
                uiFound = i;
        }
        return uiFound;
    }

    void AddUnique(const T& aVal) {
        if (Find(aVal) == 0xFFFFFFFF) {
            uint32_t uiIdx;
            {
                BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
                uiIdx = AddUninitialized(kFunctor, this->QAllocSize(), sizeof(T));
            }
            if (uiIdx != 0xFFFFFFFF) {
                T* pSlot = &reinterpret_cast<T*>(this->QBuffer())[uiIdx];
                if (pSlot)
                    ::new (pSlot) T(aVal);
            }
        }
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    T* begin() {
        T* p = reinterpret_cast<T*>(this->data);
        if (!size)
            p = 0;
        return p;
    }
};

class TESObjectCELL;
class BSNavmesh;
class BSNavmeshInfo;
class NavMeshInfo;
class NavMesh;

BSNavmeshInfo* BSNavmesh_QNavmeshInfo(BSNavmesh* apNavmesh);

struct BSNavmeshExternalConnection {
    uint32_t uiUnk00;
    uint32_t uiNavmeshID;
    uint32_t uiUnk08;
};

class BSNavmesh {
public:
    virtual ~BSNavmesh();
    virtual uint32_t GetNavmeshID() const;

    uint32_t uiRefCount;          // +0x08 (NavMesh +0x30)
    uint8_t pad0c[0x34];          // +0x0c..+0x3f
    BSTArray<BSNavmeshExternalConnection> ExternalConnectionsA; // +0x40 (NavMesh +0x68)

    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    uint32_t DecRefCount() { return static_cast<uint32_t>(_InterlockedDecrement(&uiRefCount)); }
    BSNavmeshInfo* QNavmeshInfo() { return BSNavmesh_QNavmeshInfo(this); }
};

class BSNavmeshInfo {
public:
    uint32_t uiNavmeshID;         // +0x00
    uint8_t pad04[0x14];          // +0x04..+0x17
    uint32_t* pStaticAdj;         // +0x18
    BSTArray<uint32_t> DynamicAdjA; // +0x20 (size 0x18 -> ends at +0x38)
    uint8_t pad38[2];             // +0x38..+0x39
    uint16_t usStaticAdjCount;    // +0x3a
    uint8_t pad3c[4];             // +0x3c..+0x3f
    BSNavmesh* pNavmesh;          // +0x40
    uint8_t pad48[0x12];          // +0x48..+0x59
    uint8_t cFlags;               // +0x5a
    uint8_t pad5b[5];             // +0x5b..+0x5f

    void RemoveAdjacentDynamicMesh(uint32_t auiID);
    void SetNavMesh(BSNavmesh* apNavmesh);

    uint16_t GetAdjacentCount() const {
        return static_cast<uint16_t>(DynamicAdjA.size + usStaticAdjCount);
    }

    uint32_t GetAdjacentID(uint16_t ausIndex) const {
        if (ausIndex < usStaticAdjCount) {
            if (pStaticAdj)
                return pStaticAdj[ausIndex];
            return 0;
        }
        uint16_t usDyn = static_cast<uint16_t>(ausIndex - usStaticAdjCount);
        if (usDyn < DynamicAdjA.size)
            return reinterpret_cast<const uint32_t*>(DynamicAdjA.data)[usDyn];
        return 0;
    }
};

class NavMeshInfo : public BSNavmeshInfo {
public:
    void SetNavMesh(NavMesh* apNavmesh);
};

class NavMesh : public TESForm, public TESChildCell, public BSNavmesh {
public:
    void SetNavMeshInfo(NavMeshInfo* apInfo);
    bool UpdateNavMeshInfo();
};

class NavMeshArray {
public:
    BSTArray<BSTSmartPointer<NavMesh> > NavmeshesA;

    void* operator new(size_t aSize) {
        return MemoryManager::Instance().Allocate(aSize, 0, false);
    }
};

class TESObjectCELL {
public:
    NavMeshArray* GetNavMeshArray();
    void SetNavMeshArray(NavMeshArray* apArray);
    bool AddNavmesh(const BSTSmartPointer<NavMesh>& aspNavmesh);
    bool RemoveNavmesh(const BSTSmartPointer<NavMesh>& aspNavmesh);
};

class BSNavmeshInfoMap {
public:
    virtual ~BSNavmeshInfoMap();
    virtual void GetNavMeshInfoFixID();
    virtual NavMeshInfo* GetNavmeshInfo(uint32_t auiID);
};

class NavMeshInfoMapBasePad {
public:
    virtual ~NavMeshInfoMapBasePad();
    uint8_t pad08[0x18];
};

class NavMeshInfoMap : public NavMeshInfoMapBasePad, public BSNavmeshInfoMap {
public:
    void RemoveNavMeshInfo(uint32_t auiID);
    void AddNavMeshInfo(NavMeshInfo* apInfo);
};

extern BSNavmeshInfoMap* BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS;

template <class T>
struct BSTArrayIter {
    T* p;
    BSTArrayIter(T* ap) : p(ap) {}
    T& operator*() { return *p; }
    void operator++() { ++p; }
    bool operator!=(const BSTArrayIter& o) const { return p != o.p; }
};

struct EmptyFunctor {};

void BSTArray_ConditionalRemove_BuildThread(void* apArray, const EmptyFunctor& arFunctor, bool abFlag);
TESObjectCELL* NavMesh_GetParentCell(NavMesh* apNavmesh);
void TESForm_SetDisabled(TESForm* apForm, bool abDisabled);
void SwapNavmesh(NavMesh* apOld, NavMesh* apNew);

namespace DynamicNavmesh {
    class BuildThread {
    public:
        struct NavmeshReplacementRecord {
            NavMeshInfo* pInfo;
            NavMesh* pNewNavmesh;
            uint8_t pad10[0x20];
        };

        struct InjectedNavmeshRecord {
            uint8_t pad00[0x10];
            BSNavmeshInfo* pInfo;
            BSTSmartPointer<NavMesh> spNavmesh;
        };

        uint8_t pad00[0x50];
        BSTArray<NavmeshReplacementRecord> CurrentNavmeshReplacementsA; // +0x50
        BSTArray<InjectedNavmeshRecord> InjectedNavmeshesA;             // +0x68
        BSTArray<NavMeshInfo*> PreviousInjectedNavmeshesA;              // +0x80
        HANDLE HasWork;                                                 // +0x98
        HANDLE WorkComplete;                                            // +0xa0
        void* spBuildTask;                                              // +0xa8
        bool Exiting;                                                   // +0xb0

        void Finish();
    };
}

// src: PC_PDB_2019 0x1424d98f0
void DynamicNavmesh::BuildThread::Finish() {
    MemoryContextScope kMemCtx(0x4a);

    { EmptyFunctor kPred; BSTArray_ConditionalRemove_BuildThread(&CurrentNavmeshReplacementsA, kPred, true); }

    {
        BSTArrayIter<NavMeshInfo*> it1(PreviousInjectedNavmeshesA.begin());
        BSTArrayIter<NavMeshInfo*> end1(PreviousInjectedNavmeshesA.end());
        for (BSTArrayIter<NavMeshInfo*>* pit1 = &it1; *pit1 != end1; ++(*pit1)) {
            NavMeshInfo* pInfo = **pit1;
            if (!pInfo)
                continue;

            BSNavmesh* pMesh = pInfo->pNavmesh;
            BSTSmartPointer<NavMesh> spprevNavmesh;
            if (pMesh)
                spprevNavmesh = static_cast<NavMesh*>(pMesh);
            if (spprevNavmesh) {
                TESObjectCELL* pCell = NavMesh_GetParentCell(spprevNavmesh);
                if (pCell)
                    pCell->RemoveNavmesh(spprevNavmesh);

                if (pInfo->cFlags & 0x80) {
                    int iCount = pInfo->GetAdjacentCount();
                    for (uint16_t i = 0; i < iCount; ++i) {
                        uint32_t uiAdjID = pInfo->GetAdjacentID(i);
                        if (uiAdjID) {
                            BSNavmeshInfo* pAdj = BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS->GetNavmeshInfo(uiAdjID);
                            if (pAdj)
                                pAdj->RemoveAdjacentDynamicMesh(spprevNavmesh->GetNavmeshID());
                        }
                    }
                }

                TESForm_SetDisabled(spprevNavmesh, true);
            }
        }
    }

    PreviousInjectedNavmeshesA.Clear();

    {
        BSTArrayIter<NavmeshReplacementRecord> it2(CurrentNavmeshReplacementsA.begin());
        BSTArrayIter<NavmeshReplacementRecord> end2(CurrentNavmeshReplacementsA.end());
        for (BSTArrayIter<NavmeshReplacementRecord>* pit2 = &it2; *pit2 != end2; ++(*pit2)) {
            NavmeshReplacementRecord& rIt = **pit2;
            BSTSmartPointer<NavMesh> spOld;
            if (rIt.pInfo->pNavmesh)
                spOld = static_cast<NavMesh*>(rIt.pInfo->pNavmesh);
            if (spOld) {
                SwapNavmesh(spOld, rIt.pNewNavmesh);
                rIt.pInfo->SetNavMesh(rIt.pNewNavmesh);
                TESForm_SetDisabled(spOld, true);
            }
        }
    }

    for (InjectedNavmeshRecord& rIt : InjectedNavmeshesA) {
        TESObjectCELL* pCell = NavMesh_GetParentCell(rIt.spNavmesh);
        if (!pCell)
            continue;

        if (!pCell->GetNavMeshArray())
            pCell->SetNavMeshArray(new NavMeshArray());

        pCell->AddNavmesh(rIt.spNavmesh);

        NavMeshInfo* pInfo = BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS->GetNavmeshInfo(rIt.spNavmesh->iFormID);
        if (pInfo) {
            pInfo->BSNavmeshInfo::SetNavMesh(rIt.spNavmesh.get());
            rIt.spNavmesh->SetNavMeshInfo(pInfo);
            NavMeshInfoMap* pMap = static_cast<NavMeshInfoMap*>(BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS);
            pMap->RemoveNavMeshInfo(pInfo->uiNavmeshID);
            pMap->AddNavMeshInfo(pInfo);
        }

        rIt.spNavmesh->UpdateNavMeshInfo();
        rIt.pInfo = rIt.spNavmesh->QNavmeshInfo();
        rIt.spNavmesh->QNavmeshInfo()->cFlags |= 0x80;

        BSScrapArray<uint32_t> adjNavmeshes;
        for (BSNavmeshExternalConnection& rConn : rIt.spNavmesh->ExternalConnectionsA) {
            adjNavmeshes.AddUnique(rConn.uiNavmeshID);
        }

        for (BSTArrayIter<uint32_t> pAdjIt(adjNavmeshes.begin()), pAdjEnd(adjNavmeshes.end()); pAdjIt != pAdjEnd; ++pAdjIt) {
            BSNavmeshInfo* pAdj = BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS->GetNavmeshInfo(*pAdjIt);
            if (pAdj)
                pAdj->DynamicAdjA.AddUnique(rIt.spNavmesh->GetNavmeshID());
        }
    }

    ResetEvent(WorkComplete);
}
}   // namespace ns_DynamicNavmesh_BuildThread_Finish
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1424da6d0  bspathfinding/BSDynamicNavmesh.cpp:1077
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIREFOBJECTDECREF_SPECIAL_MEMBERS")
namespace ns_DynamicNavmesh_BuildThread_CreateRecordsForOverlappedNavmeshes {
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIREFOBJECTDECREF_SPECIAL_MEMBERS

static inline void SetRow(NiPoint4& row, float x, float y, float z, float w) {
    row.v.x = x;
    row.v.y = y;
    row.v.z = z;
    row.v.w = w;
}

static __forceinline void CopyRotation(NiMatrix3& dest, const NiMatrix3& src) {
    SetRow(dest.m_pEntry[0], src.m_pEntry[0].v.x, src.m_pEntry[0].v.y, src.m_pEntry[0].v.z,
           src.m_pEntry[0].v.w);
    {
        const float w = src.m_pEntry[1].v.w;
        const float y = src.m_pEntry[1].v.y;
        SetRow(dest.m_pEntry[1], src.m_pEntry[1].v.x, y, src.m_pEntry[1].v.z, w);
    }
    {
        const float w = src.m_pEntry[2].v.w;
        const float y = src.m_pEntry[2].v.y;
        SetRow(dest.m_pEntry[2], src.m_pEntry[2].v.x, y, src.m_pEntry[2].v.z, w);
    }
}

namespace BSNavmeshMath {
struct OrientedBoundingBox {
    NiTransform Transform;
    NiPoint3 MinLocalPos, MaxLocalPos;
};
struct AxisAlignedBoundingBox {
    NiPoint3 Min, Max;
};
} // namespace BSNavmeshMath

template <class T> class NiPointer {
public:
    NiPointer(T* p) : m_pObject(p) {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    NiPointer(const NiPointer& rhs) : m_pObject(rhs.m_pObject) {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    T* operator->() const { return m_pObject; }
    T* m_pObject;
};


template <class T> struct BSTArrayIterator : BSTArrayIteratorBase {
    T* ptr;
    BSTArrayIterator(T* p) : ptr(p) {}
    T& operator*() const { return *ptr; }
    BSTArrayIterator& operator++() {
        ++ptr;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& o) const { return ptr != o.ptr; }
};

template <class T> class NavArray : public BSTArray<T, BSTArrayHeapAllocator> {
public:
    typedef BSTArrayIterator<T> iterator;
    T* items() const { return static_cast<T*>(data); }
    bool empty() const { return size == 0; }
    __forceinline iterator begin() const { return empty() ? 0 : items(); }
    __forceinline iterator end() const { return empty() ? 0 : items() + size; }
    __forceinline void Clear() {
        if (data) {
            T* item = items();
            for (unsigned int i = 0, count = size; i < count; ++i, ++item)
                item->~T();
            Deallocate();
            size = 0;
        }
    }
    __forceinline void Add(const T& arItem) {
        unsigned int index;
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
            index = AddUninitialized(static_cast<const IAllocatorFunctor&>(functor), capacity, sizeof(T));
        }
        if (index != 0xffffffff) {
            T* slot = new (&items()[index]) T(arItem);
            // Both stores belong to the successful construction path.
            if (slot)
                slot->m_pObject = arItem.m_pObject;
        }
    }
};

class BSNavmesh;
struct BSTScatterTableDefaultHashPolicy;
template <class T, class H> class BSTSet;
extern BSNavmeshInfo* BSNavmesh_QNavmeshInfo(const BSNavmesh* self);
class BSNavmesh : public BSIntrusiveRefCounted {
public:
    virtual ~BSNavmesh();
    void ApplyActivePrecuts(const BSTSet<unsigned int, BSTScatterTableDefaultHashPolicy>& arActivePrecutIDsA);
    void UpdatePrecutState(unsigned int aPrecutID, bool aEnablePrecut);
    BSNavmeshInfo* QNavmeshInfo() const { return BSNavmesh_QNavmeshInfo(this); }
    char data10[0x1e8 - 0xc];
    BSNavmeshInfo* pNavmeshInfo;
    char data1f0[0x208 - 0x1f0];
};

class NavMesh : public TESForm, public TESChildCell, public BSNavmesh {
public:
    virtual ~NavMesh();
    bool IsDeleted() const { return (iFormFlags >> 5) & 1; }
    bool IsInitiallyDisabled() const { return (iFormFlags >> 11) & 1; }
};

template <class T> class NavmeshPointer {
public:
    NavmeshPointer() : ptr(0) {}
    ~NavmeshPointer() {
        T* p = ptr;
        if (p) {
            long remaining = _InterlockedDecrement(&p->uiRefCount);
            if (!remaining)
                delete p;
        }
    }
    T* get() const { return ptr; }
    T* ptr;
};


class BSNavmeshInfoMap {
public:
    virtual ~BSNavmeshInfoMap();
    virtual void Unknown1();
    virtual BSNavmeshInfo* GetNavMeshInfoFixID(unsigned int aiID);
};
extern BSNavmeshInfoMap* BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS;

template <class T, class H> class BSTSet {
    char table[0x30];
};
class NavMeshObstacleManager {
public:
    char data00[0x38];
    BSTSet<unsigned int, BSTScatterTableDefaultHashPolicy> ActivePrecuts;
};
extern NavMeshObstacleManager* BSTSingletonSDMBase_pinstanceS_DynamicNavmesh;

class NavMeshObstacleManagerAutoLock {
public:
    NavMeshObstacleManagerAutoLock();
    ~NavMeshObstacleManagerAutoLock();
};

extern void BSTObjectArenaScrapAllocBase_ctor(void* self);
extern void BSTObjectArena_dtor_NavMesh(void* self);
struct ScrapArenaAllocator {
    void* heap;
    ScrapArenaAllocator() { BSTObjectArenaScrapAllocBase_ctor(this); }
};
template <class T> struct BSTObjectArena : ScrapArenaAllocator {
    struct Page {
        T entries[32];
        Page* next;
    };
    struct Iterator {
        T* entry;
        Page* block;
        Iterator(T* p, Page* c) : entry(p), block(c) {}
        T& operator*() const { return *entry; }
        bool operator!=(const Iterator& other) const { return entry != other.entry; }
        Iterator& operator++() {
            if (++entry >= block->entries + 32) {
                block = block->next;
                if (block)
                    entry = block->entries;
            }
            return *this;
        }
    };
    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    T* pCurrAddPos;
    T* pCurrHeadPos;
    unsigned int Size;
    BSTObjectArena()
        : pHead(0), ppTail(&pHead), pCurr(0), pAvail(0), pCurrAddPos(0), pCurrHeadPos(0), Size(0) {}
    ~BSTObjectArena() { BSTObjectArena_dtor_NavMesh(this); }
    __forceinline Iterator end() const {
        T* limit = pCurrAddPos;
        if (pCurr && limit >= pCurr->entries + 32 && pCurr->next)
            limit = pCurr->next->entries;
        return Iterator(limit, 0);
    }
    __forceinline Iterator begin() const {
        return pCurrHeadPos == pCurrAddPos ? end() : Iterator(pHead ? pCurrHeadPos : 0, pHead);
    }
};
struct NavMeshRef {
    NavMesh* ptr;
};
typedef BSTObjectArena<NavMeshRef> NavMeshArena;

namespace DynamicNavmesh {
struct OperationRecord {
    unsigned int uiParentID;
    unsigned char Layer;
    BSNavmeshMath::OrientedBoundingBox Bounds;
    NavMesh* spNavmeshToInject;
    BSNavmeshMath::AxisAlignedBoundingBox NavmeshBounds;
    NavArray<NiPointer<BSNavmeshObstacleData>> spObstaclesA, spUndercutObstaclesA;
};
struct PrecutActivationRecord {
    unsigned int PrecutID;
    BSNavmeshMath::OrientedBoundingBox Bounds;
    bool SetActive;
};
class BuildTask {
public:
    long refCount;
    NavArray<OperationRecord> BuildOperationsA;
    NavArray<PrecutActivationRecord> BuildPrecutTogglesA;
    NavArray<unsigned int> BuildNewNavmeshesToPrecutA;
};
class BuildThread {
public:
    struct NavmeshReplacementRecord {
        void* pInfo;
        NavMesh* spNewNavmesh;
        NavMesh* spOriginalNavmesh;
        NavArray<NiPointer<BSNavmeshObstacleData>> spObstaclesA;
    };

private:
    void CreateRecordsForOverlappedNavmeshes();

    char thread[0xa8];
    BuildTask* spBuildTask;
    bool Exiting;
};
} // namespace DynamicNavmesh

// The output is a single intrusive pointer released at the end of each iteration.
extern bool BSNavmeshInfo_GetNavMesh_BSTSmartPointer(const BSNavmeshInfo* self, NavmeshPointer<BSNavmesh>& aReturnNavMeshPtr);
// The call passes the address of a single NavMesh pointer in both loops.
extern DynamicNavmesh::BuildThread::NavmeshReplacementRecord& DynamicNavmesh_BuildThread_GetOrCreateNavmeshReplacementRecord(DynamicNavmesh::BuildThread* self,
                                                                            const NavMeshRef* arspNavmesh);
// The output arena holds pages of 32 single-pointer entries.
extern void NavMesh_GetOverlappedNavmeshes(const NiPoint3& arBoundsMin, const NiPoint3& arBoundsMax,
                          NavMeshArena& arOUTOverlappingNavmeshesA);
// Both obstacle calls use the heap array layout with one pointer per element.
extern void NavMeshObstacleManager_GatherObstaclesForReferenceID(unsigned int aRefID, bool abGatherAll,
                          NavArray<NiPointer<BSNavmeshObstacleData>>& arOUTspObstaclesA);
// The destination is the obstacle array embedded in the replacement record.
extern bool BSTArray_AppendTo_BSNavmeshObstacleData(NavArray<NiPointer<BSNavmeshObstacleData>>* self,
                          NavArray<NiPointer<BSNavmeshObstacleData>>& arDestArray);
extern BSNavmeshMath::AxisAlignedBoundingBox& BSNavmeshMath_AxisAlignedBoundingBox_ctor(BSNavmeshMath::AxisAlignedBoundingBox& arResult,
                                                            const BSNavmeshMath::OrientedBoundingBox& arBox);
extern BSNavmeshObstacleData* BSNavmeshObstacleData_ctor(BSNavmeshObstacleData* self);

static __forceinline BSNavmeshObstacleData* CreateObstacleData() {
    void* memory = MemoryManager::Instance().Allocate(sizeof(BSNavmeshObstacleData), 16, true);
    return memory ? BSNavmeshObstacleData_ctor(static_cast<BSNavmeshObstacleData*>(memory)) : 0;
}

static __forceinline float NiMax(float a, float b) {
    return a > b ? a : b;
}

// src: PC_PDB_2019 0x1424da6d0
void DynamicNavmesh::BuildThread::CreateRecordsForOverlappedNavmeshes() {
    NavMeshObstacleManagerAutoLock autoLock;

    NavArray<unsigned int>& ids = spBuildTask->BuildNewNavmeshesToPrecutA;
    BSTArrayIterator<unsigned int> idIt = ids.begin();
    for (auto idEnd = ids.end(); idIt != idEnd; ++idIt) {
        BSNavmeshInfo* pInfo = BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS->GetNavMeshInfoFixID(*idIt);
        if (pInfo) {
            NavmeshPointer<BSNavmesh> spnavmesh;
            BSNavmeshInfo_GetNavMesh_BSTSmartPointer(pInfo, spnavmesh);
            if (spnavmesh.get()) {
                NavMesh* pNavmesh = static_cast<NavMesh*>(spnavmesh.get());
                NavMeshRef navmeshRef;
                navmeshRef.ptr = pNavmesh;
                if (pNavmesh)
                    _InterlockedIncrement(&pNavmesh->uiRefCount);
                NavmeshReplacementRecord& record = DynamicNavmesh_BuildThread_GetOrCreateNavmeshReplacementRecord(this, &navmeshRef);
                if (pNavmesh && _InterlockedDecrement(&pNavmesh->uiRefCount) == 0)
                    delete pNavmesh;
                record.spOriginalNavmesh->ApplyActivePrecuts(BSTSingletonSDMBase_pinstanceS_DynamicNavmesh->ActivePrecuts);
            }
        }
    }

    NavArray<OperationRecord>& operations = spBuildTask->BuildOperationsA;
    for (OperationRecord& op : operations) {
        op.spObstaclesA.Clear();
        NavMeshArena overlappedNavmeshesA;
        BSNavmeshMath::AxisAlignedBoundingBox aabb;
        BSNavmeshMath_AxisAlignedBoundingBox_ctor(aabb, op.Bounds);
        NavMesh_GetOverlappedNavmeshes(aabb.Min, aabb.Max, overlappedNavmeshesA);
        NavMeshObstacleManager_GatherObstaclesForReferenceID(op.uiParentID, false, op.spObstaclesA);
        if (op.spObstaclesA.size == 0) {
            NiPointer<BSNavmeshObstacleData> spObstacle(CreateObstacleData());
            CopyRotation(spObstacle->Orientation, op.Bounds.Transform.m_Rotate);
            spObstacle->Center = op.Bounds.Transform.m_Translate;
            spObstacle->BoxMin = op.Bounds.MinLocalPos;
            spObstacle->BoxMax = op.Bounds.MaxLocalPos;
            spObstacle->aabbMin = aabb.Min;
            spObstacle->aabbMax = aabb.Max;
            op.spObstaclesA.Add(spObstacle);
        } else if (op.spNavmeshToInject) {
            NiPointer<BSNavmeshObstacleData> spObstacle(CreateObstacleData());
            CopyRotation(spObstacle->Orientation, op.Bounds.Transform.m_Rotate);
            spObstacle->Center = op.Bounds.Transform.m_Translate;
            spObstacle->BoxMin = op.NavmeshBounds.Min;
            spObstacle->BoxMax = op.NavmeshBounds.Max;
            spObstacle->aabbMin = aabb.Min;
            spObstacle->aabbMax = aabb.Max;
            op.spObstaclesA.Add(spObstacle);
        }

        BSTArrayIterator<NiPointer<BSNavmeshObstacleData>> obstacleIt = op.spObstaclesA.begin();
        for (auto obstacleEnd = op.spObstaclesA.end(); obstacleIt != obstacleEnd; ++obstacleIt) {
            (*obstacleIt)->aabbMax.z = NiMax((*obstacleIt)->aabbMax.z - 16.0f, (*obstacleIt)->aabbMin.z);
            (*obstacleIt)->BoxMax.z = NiMax((*obstacleIt)->BoxMax.z - 16.0f, (*obstacleIt)->BoxMin.z);
        }

        for (NavMeshArena::Iterator nav = overlappedNavmeshesA.begin(), navEnd = overlappedNavmeshesA.end();
             nav != navEnd; ++nav) {
            if (!(*nav).ptr->IsInitiallyDisabled() && !(*nav).ptr->IsDeleted() && (*nav).ptr->QNavmeshInfo() &&
                !((*nav).ptr->QNavmeshInfo()->uiFlags & 0x80)) {
                NavmeshReplacementRecord& record = DynamicNavmesh_BuildThread_GetOrCreateNavmeshReplacementRecord(this, &*nav);
                BSTArray_AppendTo_BSNavmeshObstacleData(&op.spObstaclesA, record.spObstaclesA);
            }
        }
    }

    NavArray<PrecutActivationRecord>& toggles = spBuildTask->BuildPrecutTogglesA;
    for (PrecutActivationRecord& toggle : toggles) {
        BSNavmeshMath::AxisAlignedBoundingBox worldAABB;
        BSNavmeshMath_AxisAlignedBoundingBox_ctor(worldAABB, toggle.Bounds);
        NavMeshArena navmeshesA;
        NavMesh_GetOverlappedNavmeshes(worldAABB.Min, worldAABB.Max, navmeshesA);
        for (NavMeshArena::Iterator nav = navmeshesA.begin(), navEnd = navmeshesA.end(); nav != navEnd; ++nav) {
            if (!(*nav).ptr->IsInitiallyDisabled() && !(*nav).ptr->IsDeleted() && (*nav).ptr->QNavmeshInfo() &&
                !((*nav).ptr->QNavmeshInfo()->uiFlags & 0x80)) {
                NavmeshReplacementRecord& record = DynamicNavmesh_BuildThread_GetOrCreateNavmeshReplacementRecord(this, &*nav);
                record.spOriginalNavmesh->UpdatePrecutState(toggle.PrecutID, toggle.SetActive);
            }
        }
    }
}
}   // namespace ns_DynamicNavmesh_BuildThread_CreateRecordsForOverlappedNavmeshes
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIREFOBJECTDECREF_SPECIAL_MEMBERS")

// @f4 0x1424db040  bspathfinding/BSDynamicNavmesh.cpp:1168
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("GetSaveParentCell")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("QNavmeshInfo")
namespace ns_DynamicNavmesh_BuildThread_InjectNewNavmeshes {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

extern __declspec(thread) unsigned etMemContextS; // the thread's memory context
class AutoMemoryContext {
public:
  unsigned previous;
  AutoMemoryContext(unsigned context) : previous(etMemContextS) {
    etMemContextS = context;
  }
  ~AutoMemoryContext() { etMemContextS = previous; }
};

extern BSReadWriteLock NavMeshArray_ArrayAccessLock;
struct BSAutoReadLock {
  BSAutoReadLock() { NavMeshArray_ArrayAccessLock.LockForRead(); }
  ~BSAutoReadLock() { NavMeshArray_ArrayAccessLock.UnlockRead(); }
};

struct ArrayIteratorBase {
  ~ArrayIteratorBase() {}
};
template <class T> struct ArrayIterator : ArrayIteratorBase {
  T *current;
  ArrayIterator(T *p = 0) : current(p) {}
  T &operator*() const { return *current; }
  ArrayIterator &operator++() {
    ++current;
    return *this;
  }
  bool operator!=(const ArrayIterator &other) const {
    return current != other.current;
  }
};
template <class T, class Allocator = BSTArrayHeapAllocator>
class NavmeshArrayOps : public BSTArray<T, Allocator> {
public:
  NavmeshArrayOps() {}
  ~NavmeshArrayOps() {
    T *p = static_cast<T *>(this->data);
    if (p) {
      unsigned count = size;
      for (unsigned i = 0; i < count; ++i, ++p)
        p->~T();
      this->Deallocate();
      size = 0;
    }
  }
  T *items() const { return static_cast<T *>(this->data); }
  bool empty() const { return size == 0; }
  ArrayIterator<T> begin() const { return empty() ? 0 : items(); }
  ArrayIterator<T> end() const { return empty() ? 0 : items() + size; }
  T &operator[](unsigned index) const { return items()[index]; }
  unsigned AddUninitializedItem() {
    BSTArrayAllocatorFunctor<Allocator> alloc(this);
    return AddUninitialized(static_cast<const IAllocatorFunctor &>(alloc),
                            this->capacity, sizeof(T));
  }
  void Add(const T &item) {
    unsigned index = AddUninitializedItem();
    if (index != ~0u)
      new (&(*this)[index]) T(item);
  }
};
template <class T>
class BSScrapArray : public NavmeshArrayOps<T, BSScrapArrayAllocator> {};

#define GetSaveParentCell GetParentCell
class TESObjectCELL;
struct BSNavmeshTriangle {
  unsigned short Vertices[3];
  unsigned short Triangles[3];
  float fHeight;
  unsigned uiFlags;
  unsigned uiCoverFlags;
};
class BSNavmesh {
public:
  virtual ~BSNavmesh();
  virtual unsigned GetNavmeshID() const;
  long refCount;
  NavmeshArrayOps<NiPoint3> Vertices;
  NavmeshArrayOps<BSNavmeshTriangle> Triangles;
  char gridAndPortals[0x208 - 0x40];
  void CreateGrid();
  BSNavmeshInfo *QNavmeshInfo() const;
};
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <class T,
          template <class> class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  T *pPtr;
  BSTSmartPointer(T *p = 0) : pPtr(p) {
    if (p)
      _InterlockedIncrement(&p->refCount);
  }
  BSTSmartPointer(const BSTSmartPointer &rhs) : pPtr(rhs.pPtr) {
    if (rhs.pPtr)
      _InterlockedIncrement(&rhs.pPtr->refCount);
  }
  ~BSTSmartPointer() {
    T *old = pPtr;
    if (old && !_InterlockedDecrement(&old->refCount))
      delete old;
  }
  BSTSmartPointer &operator=(const BSTSmartPointer &rhs) {
    T *p = rhs.pPtr;
    T *old = pPtr;
    if (p != old) {
      if (p)
        _InterlockedIncrement(&p->refCount);
      pPtr = p;
      if (old && !_InterlockedDecrement(&old->refCount))
        delete old;
    }
    return *this;
  }
  T *operator->() const { return pPtr; }
  bool operator==(const BSTSmartPointer &rhs) const { return pPtr == rhs.pPtr; }
};
class NavMesh : public TESForm, public TESChildCell, public BSNavmesh {
public:
  virtual void *GetChildCell() const;
  NavMesh();
  void SetParentCell(TESObjectCELL *apParentCell);
  TESObjectCELL *GetSaveParentCell() const;
  void *operator new(size_t n) {
    return MemoryManager::Instance().Allocate(n, 0, false);
  }
  void operator delete(void *);
};
class NavMeshArray : public NavmeshArrayOps<BSTSmartPointer<NavMesh>> {
public:
  BSTSmartPointer<NavMesh> GetNavMesh(unsigned index) const {
    BSAutoReadLock lock;
    return BSTSmartPointer<NavMesh>(index >= size ? 0 : (*this)[index].pPtr);
  }
  void *operator new(size_t n) {
    return MemoryManager::Instance().Allocate(n, 0, false);
  }
  void operator delete(void *);
};
class TESObjectCELL {
public:
  bhkWorld *GetbhkWorld() const;
  NavMeshArray *GetNavMeshArray();
  void SetNavMeshArray(NavMeshArray *apNavMeshArray);
};
class TES {
public:
  TESObjectCELL *GetCurrentCell();
};
extern TES *tes_2;
class BSPathingCell {
public:
  virtual ~BSPathingCell();
  long refCount;
};
class Pathing {
public:
  bool GetPathingCell(TESObjectCELL *apCell,
                      BSTSmartPointer<BSPathingCell> &aspRetCell);
};
extern Pathing *BSTSingletonSDMBase_pinstanceS_Pathing;
class BSNavmeshObstacleCutter {
public:
  char cuttingState[0x28];
  BSNavmeshObstacleCutter();
  ~BSNavmeshObstacleCutter();
  bool CutNavmesh(BSNavmesh &arNavmesh,
                  const NiPointer<BSNavmeshObstacleData> &arBox,
                  bool abRemoveOverlapped, bool abAddUndoData);
};
extern unsigned NAVMESH_COVER_HAS_COVER_MASK_BSDynamicNavmesh;
extern float real_43390000;
namespace {
void BreakNavmeshAlongCellBoundaries(
    BSTSmartPointer<NavMesh> &arspNavmesh,
    BSScrapArray<BSTSmartPointer<NavMesh>> &arOutNewNavmeshesA);
void SnapPositionToWorld(bhkWorld *apWorld, const NiPoint3A &arStartPos,
                         float afMaxZ, NiPoint3A &arOUTPos);
} // namespace

namespace DynamicNavmesh {
// One queued injection of the build task.
struct InjectionRequest {
  unsigned uiID;
  unsigned char ucLayer;
  // The transform starts at the next 16-byte boundary in each request.
  __declspec(align(16)) NiTransform Transform;
  char localBounds[0x20];
  BSTSmartPointer<NavMesh> spNavmesh;
  char bounds[0x30];
  NavmeshArrayOps<NiPointer<BSNavmeshObstacleData>> ObstaclesA;
};
class BuildTask {
public:
  void *vtable;
  NavmeshArrayOps<InjectionRequest> InjectionsA;
};
} // namespace DynamicNavmesh
struct NavmeshInjection {
  DynamicNavmesh::InjectionRequest *pRequest;
};

// The comparator belongs to a local class, so the sort calls it by address.
extern int DynamicNavmesh_BuildThread_InjectNewNavmeshes_NavmeshInjection_CompareScores(const NavmeshInjection &arInjectionA,
                         const NavmeshInjection &arInjectionB);

template <class T, class Allocator>
__forceinline void SiftDown(NavmeshArrayOps<T, Allocator> &arArray,
                            unsigned auiRoot, unsigned auiCount,
                            int (*apCompare)(const T &, const T &)) {
  unsigned parent = auiRoot;
  unsigned child = auiRoot * 2 + 1;
  T savedRoot = arArray[auiRoot];
  T *destination;
  if (child < auiCount) {
    do {
      T *pitems = arArray.items();
      if (child + 1 < auiCount &&
          apCompare(pitems[child], pitems[child + 1]) < 0)
        ++child;
      T &rchild = pitems[child];
      if (apCompare(rchild, savedRoot) < 0) {
        destination = pitems;
        break;
      }
      pitems[parent] = rchild;
      parent = child;
      child = child * 2 + 1;
      destination = arArray.items();
    } while (child < auiCount);
  } else {
    destination = arArray.items();
  }
  destination[parent] = savedRoot;
}

static __forceinline void HeapSort(BSScrapArray<NavmeshInjection> &arArray,
                                   int (*apCompare)(const NavmeshInjection &,
                                                    const NavmeshInjection &)) {
  if (arArray.size > 1) {
    for (int i = (arArray.size >> 1) - 1; i >= 0; --i)
      SiftDown(arArray, i, arArray.size, apCompare);
    for (int last = arArray.size - 1; last > 0; --last) {
      NavmeshInjection *items = arArray.items();
      auto lastRequest = items[last].pRequest;
      auto rootRequest = items[0].pRequest;
      items[0].pRequest = lastRequest;
      items[last].pRequest = rootRequest;
      SiftDown(arArray, 0, last, apCompare);
    }
  }
}

template <class T, class Allocator>
inline int AddUnique(NavmeshArrayOps<T, Allocator> &arArray, const T &arItem) {
  unsigned found = ~0u;
  const unsigned count = arArray.size;
  for (unsigned i = 0; i < count && found == ~0u; ++i) {
    if (arArray.items()[i] == arItem)
      found = i;
  }
  if (found == ~0u)
    arArray.Add(arItem);
  return found;
}

class BSThread {
public:
  virtual ~BSThread();
  char threadState[72];
};
namespace DynamicNavmesh {
class BuildThread : public BSThread {
public:
  struct NavmeshReplacementRecord {
    BSNavmeshInfo *pInfo;
    BSTSmartPointer<NavMesh> spNewNavmesh, spOriginalNavmesh;
    NavmeshArrayOps<NiPointer<BSNavmeshObstacleData>> spObstaclesA;
  };
  struct InjectedNavmeshRecord {
    unsigned uiID;
    BSTSmartPointer<BSPathingCell> spCell;
    NavMeshInfo *pInfo;
    BSTSmartPointer<NavMesh> spNavmesh;
  };
  NavmeshArrayOps<NavmeshReplacementRecord> CurrentNavmeshReplacementsA;
  NavmeshArrayOps<InjectedNavmeshRecord> InjectedNavmeshesA;
  NavmeshArrayOps<NavMeshInfo *> PreviousInjectedNavmeshesA;
  BSEventFlag HasWork;
  BSEventFlag WorkComplete;
  BSTSmartPointer<BuildTask> spBuildTask;
  bool Exiting;

  NavmeshReplacementRecord *
  GetNavmeshReplacementRecord(const BSTSmartPointer<NavMesh> &arspNavmesh) {
    const unsigned count = CurrentNavmeshReplacementsA.size;
    unsigned cursor = 0;
    for (intptr_t i = 0; i < (intptr_t)count; ++cursor, ++i) {
      NavmeshReplacementRecord &record = CurrentNavmeshReplacementsA.items()[i];
      if (record.spOriginalNavmesh.pPtr == arspNavmesh.pPtr ||
          record.spNewNavmesh.pPtr == arspNavmesh.pPtr ||
          record.pInfo == arspNavmesh.pPtr->QNavmeshInfo())
        return &CurrentNavmeshReplacementsA[cursor];
    }
    return 0;
  }

private:
  void AppendNavmeshToNavmesh(const BSTSmartPointer<NavMesh> &arspSourceNavmesh,
                              unsigned char aLayer,
                              const NiTransform &arTransform,
                              BSTSmartPointer<NavMesh> &arspDestNavmesh);
  void TessellateConnectableEdges(BSTSmartPointer<NavMesh> &arspNavmeshA,
                                  BSTSmartPointer<NavMesh> &arspNavmeshB,
                                  bool &arOUTTouchedA, bool &arOUTTouchedB);
  void InjectNewNavmeshes();
};
// src: PC_PDB_2019 0x1424db040
void BuildThread::InjectNewNavmeshes() {
  AutoMemoryContext context(74);
  TESObjectCELL *pcurrentCell = tes_2->GetCurrentCell();
  if (pcurrentCell && spBuildTask->InjectionsA.size != 0) {
    BSTSmartPointer<NavMesh> spcollectorNavmesh(new NavMesh);
    spcollectorNavmesh->SetParentCell(pcurrentCell);
    BSNavmeshObstacleCutter cutter;
    BSScrapArray<NavmeshInjection> injectionsA;
    for (auto &request : spBuildTask->InjectionsA) {
      if (request.spNavmesh.pPtr)
        injectionsA[injectionsA.AddUninitializedItem()].pRequest = &request;
    }
    HeapSort(injectionsA, DynamicNavmesh_BuildThread_InjectNewNavmeshes_NavmeshInjection_CompareScores);
    for (auto &injection : injectionsA) {
      for (auto &spobstacle : injection.pRequest->ObstaclesA)
        cutter.CutNavmesh(*spcollectorNavmesh.pPtr,
                          spobstacle, true, false);
      AppendNavmeshToNavmesh(injection.pRequest->spNavmesh,
                             injection.pRequest->ucLayer,
                             injection.pRequest->Transform, spcollectorNavmesh);
      spcollectorNavmesh->CreateGrid();
    }
    BSScrapArray<BSTSmartPointer<NavMesh>> touchedNavmeshesA;
    if (spcollectorNavmesh->Triangles.size > 0) {
      const unsigned short triangleCount =
          static_cast<unsigned short>(spcollectorNavmesh->Triangles.size);
      const int triangleTotal = triangleCount;
      unsigned short i = 0;
      if (i < triangleTotal) {
        const unsigned keptFlags = ~NAVMESH_COVER_HAS_COVER_MASK_BSDynamicNavmesh;
        do {
          spcollectorNavmesh->Triangles[i].uiFlags &= keptFlags & 0xffff1fff;
          ++i;
        } while (i < triangleTotal);
      }
      BSScrapArray<BSTSmartPointer<NavMesh>> newNavmeshesA;
      BreakNavmeshAlongCellBoundaries(spcollectorNavmesh, newNavmeshesA);
      for (auto &spnewNavmesh : newNavmeshesA) {
        if (spnewNavmesh->Triangles.size > 0) {
          const unsigned short vertexCount =
              static_cast<unsigned short>(spnewNavmesh->Vertices.size);
          for (unsigned short i = 0; i < vertexCount; ++i) {
            NiPoint3 &rvertex = spnewNavmesh->Vertices[i];
            if (tes_2->GetCurrentCell()) {
              bhkWorld *pworld = tes_2->GetCurrentCell()->GetbhkWorld();
              // The two positions occupy aligned vector slots.
              __declspec(align(16)) NiPoint3A startPos;
              startPos.x = rvertex.x;
              startPos.y = rvertex.y;
              startPos.z = rvertex.z;
              __declspec(align(16)) NiPoint3A finalPos;
              SnapPositionToWorld(pworld, startPos, startPos.z + real_43390000,
                                  finalPos);
              rvertex.x = finalPos.x;
              rvertex.y = finalPos.y;
              rvertex.z = finalPos.z;
            }
          }
          TESObjectCELL *pcell = spnewNavmesh->GetSaveParentCell();
          if (!pcell->GetNavMeshArray())
            pcell->SetNavMeshArray(new NavMeshArray);
          NavMeshArray *pnavmeshes = pcell->GetNavMeshArray();
          const unsigned navmeshCount = pnavmeshes->size;
          for (unsigned i = 0; i < navmeshCount; ++i) {
            BSTSmartPointer<NavMesh> spnavmesh = pnavmeshes->GetNavMesh(i);
            const unsigned flags = spnavmesh->iFormFlags;
            if (!(static_cast<unsigned char>(flags >> 11) & 1) &&
                !(static_cast<unsigned char>(flags >> 5) & 1)) {
              NavmeshReplacementRecord *precord =
                  GetNavmeshReplacementRecord(spnavmesh);
              if (precord && precord->spNewNavmesh.pPtr) {
                bool touchedA = false;
                bool touchedB = false;
                TessellateConnectableEdges(spnewNavmesh, precord->spNewNavmesh,
                                           touchedA, touchedB);
                if (touchedA)
                  AddUnique(touchedNavmeshesA, spnewNavmesh);
                if (touchedB)
                  AddUnique(touchedNavmeshesA, precord->spNewNavmesh);
              }
            }
          }
        }
      }
      for (auto &spnewNavmesh : newNavmeshesA) {
        if (spnewNavmesh->Triangles.size > 0) {
          spnewNavmesh->CreateGrid();
          InjectedNavmeshRecord inr;
          inr.spNavmesh = spnewNavmesh;
          inr.uiID = spnewNavmesh->GetNavmeshID();
          inr.pInfo = 0;
          Pathing *ppathing = BSTSingletonSDMBase_pinstanceS_Pathing;
          ppathing->GetPathingCell(spnewNavmesh->GetSaveParentCell(),
                                   inr.spCell);
          InjectedNavmeshesA.Add(inr);
        }
      }
    }
  }
}
} // namespace DynamicNavmesh
}   // namespace ns_DynamicNavmesh_BuildThread_InjectNewNavmeshes
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("GetSaveParentCell")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("QNavmeshInfo")

// @f4 0x1424dbc30  bspathfinding/BSDynamicNavmesh.cpp:2233
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_DynamicNavmesh_BuildThread_CutInjectedNavmeshes {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PDB 1.10.155 (base, IncRef and DecRef)
struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(&uiRefCount); }
    unsigned int DecRef() { return _InterlockedDecrement(&uiRefCount); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (Acquire and Release with their parameter): the count is the object's reference-counted base
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr) apPtr->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && apPtr->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (member, the constructors, the destructor, the dereference and the arrow): the count is the
// object's reference-counted base
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer();
    BSTSmartPointer(const BSTSmartPointer& arspOther) : pPtr(arspOther.pPtr) { RefCountPolicy<T>::Acquire(arspOther.pPtr); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    T& operator*() const { return *pPtr; }
    T* operator->() const { return pPtr; }

    T* pPtr;
};


// src: PDB 1.10.155 (class template, member, the destructor, the comparison, the dereference and the increment)
template <class T>
class BSTArrayConstIterator
{
    template <class TElement, class TArrayAllocator>
    friend class BSTArray;

public:
    ~BSTArrayConstIterator() {}

    bool operator!=(const BSTArrayConstIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    const T& operator*() const;
    const T* operator->() const;
    BSTArrayConstIterator& operator++();

protected:
    BSTArrayConstIterator(const T* apItem) : pCurrent(apItem) {}

    const T* pCurrent;
};


// src: PDB 1.10.155 (class BSTArray over the kit's allocator and base: the constructor, the destructor, begin and end)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArray();
    ~BSTArray();

    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer())); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer()) + size); }

    BSTArrayConstIterator<T> begin() const;
    BSTArrayConstIterator<T> end() const;
};

class BSPathingCell;
class TESObjectCELL;


// src: PDB 1.10.155 (base, the destructor, the constructor, virtual slot 1, the members at their offsets and
// GetTriangleCount, the size, 0x208; the maps are gaps named by their offset)
class BSNavmesh : public BSIntrusiveRefCounted
{
public:
    struct DisabledLink;

    BSNavmesh();

    virtual ~BSNavmesh();
    virtual unsigned int QNavmeshID() const = 0;

    unsigned int GetTriangleCount() const { return Triangles.size; }

    BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator> Vertices;
    BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> Triangles;
    BSTArray<BSNavmeshEdgeExtraInfo, BSTArrayHeapAllocator> ExtraEdgeInfo;
    BSTArray<BSNavmeshTriangleDoorPortal, BSTArrayHeapAllocator> DoorPortals;
    BSTArray<BSNavmeshClosedDoorInfo, BSTArrayHeapAllocator> ClosedDoors;
    BSTArray<BSNavmeshCoverEdge, BSTArrayHeapAllocator> CoverArray;
    unsigned char unknown0a0[0x30];
    BSNavmeshGrid MeshGrid;
    BSTArray<NiPointer<BSNavmeshObstacleUndoData>, BSTArrayHeapAllocator> Obstacles;
    unsigned char unknown118[0x8];
    BSTArray<unsigned short, BSTArrayHeapAllocator> ObstaclePOVs;
    unsigned char unknown138[0x90];
    BSTArray<BSNavmesh::DisabledLink, BSTArrayHeapAllocator> DisabledLinksA;
    BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> spParentCell;
    BSNavmeshInfo* pNavmeshInfo;
    BSTArray<BSNavmeshWaypoint, BSTArrayHeapAllocator> WaypointsA;
};


// src: PDB 1.10.155 (bases, the destructor, the constructor, the overrides declared, the size, 0x230)
class NavMesh : public TESForm, public TESChildCell, public BSNavmesh
{
public:
    NavMesh();

    virtual ~NavMesh();
    virtual void Save();
    virtual bool SavesBefore(TESForm* apForm);
    virtual bool SavesBefore(FORM* apGroupFORM);
    virtual void ProcessBeforeSave();
    virtual TESObjectCELL* GetSaveParentCell() const;
    virtual unsigned int QNavmeshID() const;
};

// src: PC_PDB_2019 0x14255b100, 0x14255b140, 0x14255b1a0; src: PDB 1.10.155 (the destructor, the constructor,
// CutNavmesh with its parameters, members at their offsets, the size, 0x28)
class BSNavmeshObstacleCutter
{
public:
    BSNavmeshObstacleCutter();
    ~BSNavmeshObstacleCutter();

    bool CutNavmesh(BSNavmesh& arNavmesh, const NiPointer<BSNavmeshObstacleData>& arBox, const bool abRemoveOverlapped,
                    const bool abAddUndoData);

    NiPointer<BSNavmeshObstacleData> spObstacle;
    BSNavmeshObstacleUndoData* pUndoData;
    BSTArray<unsigned short, BSTArrayHeapAllocator> OverlappedTriangles;
};

// src: PDB 1.10.155 (the base, virtual slot 1, the size, 0x50; the members are one gap named by their offset)
class BSThread
{
public:
    BSThread(const BSThread&);
    BSThread();
    BSThread& operator=(const BSThread&);

    virtual ~BSThread();
    virtual unsigned int ThreadProc();

    unsigned char unknown008[0x48];
};


namespace DynamicNavmesh
{
    struct OperationRecord;
    struct PrecutActivationRecord;

    // src: PDB 1.10.155 (base, members at their offsets, the size, 0x50)
    class BuildTask : public BSIntrusiveRefCounted
    {
    public:
        BSTArray<OperationRecord, BSTArrayHeapAllocator> BuildOperationsA;        // 08
        BSTArray<PrecutActivationRecord, BSTArrayHeapAllocator> BuildPrecutTogglesA;  // 20
        BSTArray<unsigned int, BSTArrayHeapAllocator> BuildNewNavmeshesToPrecutA;     // 38
    };

    // src: PDB 1.10.155 (members at their offsets, the size, 0xc0; the untouched members are gaps named by their
    // offset)
    struct OperationRecord
    {
        unsigned char unknown000[0x70];
        BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount> spNavmeshToInject;  // 70
        unsigned char unknown078[0x18];
        BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator> spObstaclesA;  // 90
        unsigned char unknown0a8[0x18];
    };

    // src: PC_PDB_2019 0x1424dbc30; src: PDB 1.10.155 (base, the constructor, members at their offsets, the size,
    // 0xb8; the nested records)
    class BuildThread : public BSThread
    {
    public:
        struct InjectedNavmeshRecord;
        struct NavmeshReplacementRecord;

        BuildThread();

    private:
        void CutInjectedNavmeshes();

    public:

        BSTArray<NavmeshReplacementRecord, BSTArrayHeapAllocator> CurrentNavmeshReplacementsA;      // 50
        BSTArray<InjectedNavmeshRecord, BSTArrayHeapAllocator> InjectedNavmeshesA;                  // 68
        BSTArray<NavMeshInfo*, BSTArrayHeapAllocator> PreviousInjectedNavmeshesA;                   // 80
        BSEventFlag HasWork;                                                                        // 98
        BSEventFlag WorkComplete;                                                                   // a0
        BSTSmartPointer<BuildTask, BSTSmartPointerIntrusiveRefCount> spBuildTask;                 // a8
        bool Exiting;                                                                               // b0
    };

    // src: PDB 1.10.155 (members at their offsets, the size, 0x20)
    struct BuildThread::InjectedNavmeshRecord
    {
        unsigned int uiNavmeshID;                                                              // 00
        BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> spParentCell;       // 08
        NavMeshInfo* pInfo;                                                                    // 10
        BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount> spNavmesh;                // 18
    };

    // src: PC_PDB_2019 0x1424dbc30
    void BuildThread::CutInjectedNavmeshes()
    {
        for (InjectedNavmeshRecord& record : InjectedNavmeshesA)
        {
            // Q14: the copy of this record's navmesh pointer, held across both loops, kept for the bytes (the PDB lists no such local)
            BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount> spNavmesh = record.spNavmesh;
            if (spNavmesh.pPtr && spNavmesh->GetTriangleCount() > 0)
            {
                for (OperationRecord& operation : spBuildTask->BuildOperationsA)
                {
                    if (!operation.spNavmeshToInject.pPtr)
                    {
                        BSNavmeshObstacleCutter cutter;
                        for (NiPointer<BSNavmeshObstacleData>& spObstacle : operation.spObstaclesA)
                            cutter.CutNavmesh(*spNavmesh, spObstacle, true, false);
                    }
                }
            }
        }
    }
}
}   // namespace ns_DynamicNavmesh_BuildThread_CutInjectedNavmeshes
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x1424dbe00  bspathfinding/BSDynamicNavmesh.cpp:1655
#pragma push_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
namespace ns_DynamicNavmesh_BuildThread_ConnectExternalPortals {
// src: PC_PDB_2019 0x1424dbe00
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS



template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayConstIterator<T> const_iterator;
    typedef BSTArrayIterator<T> iterator;

    BSTArray() {}
    ~BSTArray() {
        if (this->data) {
            this->Deallocate();
            size = 0;
        }
    }

    T& operator[](unsigned index) { return static_cast<T*>(this->QBuffer())[index]; }
    const T& operator[](unsigned index) const { return this->QBuffer()[index]; }
    iterator begin() { return iterator(FirstElement()); }
    iterator end() { return iterator(PastLastElement()); }
    const_iterator begin() const { return const_iterator(FirstElementConst()); }
    const_iterator end() const { return const_iterator(PastLastElement()); }

    void Add(const T& item) {
        unsigned index;
        {
            BSTArrayAllocatorFunctor<Allocator> allocator(this);
            index = AddUninitialized(allocator, this->capacity, sizeof(T));
        }
        if (index != UINT32_MAX) {
            T* pItem = &(*this)[index];
            new (pItem) T(item);
        }
    }

    void RemoveAt(unsigned index) {
        if (size == 1) {
            if (this->data)
                size = 0;
        } else {
            MoveItems(this->data, index, index + 1, size - index - 1, sizeof(T));
            --size;
        }
    }

private:
    T* FirstElement() const {
        return size == 0 ? nullptr : static_cast<T*>(this->data);
    }
    const T* FirstElementConst() const {
        return size == 0 ? nullptr : this->data;
    }
    T* PastLastElement() const {
        return size == 0 ? nullptr : static_cast<T*>(this->data) + size;
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {};

namespace BSTArrayInternal {
    void SwapElements(void* first, void* second, void* buffer, unsigned itemSize);
}

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* object) { _InterlockedIncrement((&static_cast<BSIntrusiveRefCounted*>(object)->uiRefCount)); }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(nullptr) {}
    explicit BSTSmartPointer(T* object) : pPtr(object) {
        if (pPtr)
            RefManager<T>::Acquire(pPtr);
    }
    BSTSmartPointer(const BSTSmartPointer& other) : pPtr(other.pPtr) {
        if (other.pPtr)
            RefManager<T>::Acquire(other.pPtr);
    }
    ~BSTSmartPointer() { if (pPtr) { if (pPtr->DecRef() == 0) delete pPtr; } }
    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }

    T* pPtr;
};

class BSNavmesh;

// src: PDB 1.10.155
struct BSFastNavmeshTriHandle {
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& other) : pNavMesh(other.pNavMesh), usTriangle(other.usTriangle) {}
    BSFastNavmeshTriHandle& operator=(const BSFastNavmeshTriHandle& other) {
        pNavMesh = other.pNavMesh;
        usTriangle = other.usTriangle;
        return *this;
    }

    BSNavmesh* pNavMesh;
    unsigned short usTriangle;
};

// src: PDB 1.10.155
struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    BSFastNavmeshEdgeHandle(const BSFastNavmeshEdgeHandle& other) : BSFastNavmeshTriHandle(other), iEdgeIndex(other.iEdgeIndex) {}
    BSFastNavmeshEdgeHandle& operator=(const BSFastNavmeshEdgeHandle& other) {
        BSFastNavmeshTriHandle::operator=(other);
        iEdgeIndex = other.iEdgeIndex;
        return *this;
    }
    bool operator==(const BSFastNavmeshEdgeHandle& other) const {
        return pNavMesh == other.pNavMesh && usTriangle == other.usTriangle && iEdgeIndex == other.iEdgeIndex;
    }

    int iEdgeIndex;
};

// src: PDB 1.10.155
struct BSNavmeshTriangleEdgePortal {
    unsigned int OtherMeshID;
    unsigned short sTriangle;
    unsigned char EdgeIndex;
};

// src: PDB 1.10.155
struct BSNavmeshEdgeExtraInfo {
    int eType;
    BSNavmeshTriangleEdgePortal Portal;
};

// A navmesh vertex position.  src: PDB 1.10.155 (the size, 0xc)
struct NavPoint3 {
    float x;
    float y;
    float z;
};

// src: PDB 1.10.155 (the member at its offset, the size, 0xc)
struct BSNavmeshVertex {
    NavPoint3 Location;
};
struct BSNavmeshInfo;

// src: PDB 1.10.155
class BSNavmesh : public BSIntrusiveRefCounted {
public:
    virtual ~BSNavmesh();
    virtual unsigned int QNavmeshID() const = 0;
    BSNavmeshInfo* BSNavmesh_QNavmeshInfo() const;   // the navmesh's info record
    void CreatePortal(unsigned short triangle, unsigned int edge, BSNavmesh* otherNavmesh, unsigned short otherTriangle,
                      unsigned int otherEdge);

    BSTArray<BSNavmeshVertex> Vertices;
    BSTArray<BSNavmeshTriangle> Triangles;
    BSTArray<BSNavmeshEdgeExtraInfo> ExtraEdgeInfo;
};

class TESObjectCELL;
class NavMeshArray;

// src: PDB 1.10.155
class NavMesh : public TESForm, public TESChildCell, public BSNavmesh {
public:
    bool IsDeleted() const { return (iFormFlags >> 5) & 1; }
    bool IsIgnored() const { return (iFormFlags >> 11) & 1; }
};

typedef BSTSmartPointer<NavMesh> NavMeshPtr;

// src: PDB 1.10.155
struct BSNavmeshInfo {
    unsigned int NavMeshID;
};

struct NavMeshInfo : BSNavmeshInfo {};


extern BSReadWriteLock NavMeshArray_ArrayAccessLock;   // NavMeshArray::ArrayAccessLock


// src: PDB 1.10.155
class NavMeshArray {
public:
    NavMeshPtr GetNavMeshByIndex(unsigned index) {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> locker(NavMeshArray_ArrayAccessLock);
        if (index >= NavMeshes.size)
            return NavMeshPtr();
        return NavMeshes[index];
    }

    BSTArray<NavMeshPtr> NavMeshes;
};

class TESObjectCELL {
public:
    NavMeshArray* GetNavMeshArray();
};

TESObjectCELL* NavMesh_GetParentCell(NavMesh* navmesh);   // NavMesh::GetSaveParentCell

namespace {
    // src: PC_PDB_2019 0x1424defc0 (declaration only: defined later in the same unit)
    __declspec(noalias) void GatherOpenEdges(const NavMeshPtr& arspNavmesh, BSScrapArray<BSFastNavmeshEdgeHandle>& arOpenEdgesA,
                         unsigned short aStartTriIndex, unsigned short aEndTriIndex);
}

bool AreEdgesConnectable(const BSFastNavmeshEdgeHandle& first, const BSFastNavmeshEdgeHandle& second);

// src: PC_PDB_2019 (signature)
void ClosestPointsOnNavSegments(const NavPoint3& segment1Start, const NavPoint3& segment1End, const NavPoint3& segment2Start,
                                const NavPoint3& segment2End, float& parameter1, NavPoint3& point1, float& parameter2,
                                NavPoint3& point2);

// A pair of open edges that can be joined by a portal, with its score.  src: PDB 1.10.155
struct ValidPortalLink {
    ValidPortalLink(const BSFastNavmeshEdgeHandle& edgeA, const BSFastNavmeshEdgeHandle& edgeB)
        : EdgeA(edgeA), EdgeB(edgeB), Score(-FLT_MAX) {}

    // src: PC_PDB_2019 0x1424e0ea0
    float CalculateScore()
    {
        Score = -FLT_MAX;
        BSNavmesh* navmeshA = EdgeA.pNavMesh;
        BSNavmesh* navmeshB = EdgeB.pNavMesh;
        if (navmeshA && navmeshB) {
            const BSNavmeshTriangle* triangleA = &navmeshA->Triangles[EdgeA.usTriangle];
            const BSNavmeshTriangle* triangleB = &navmeshB->Triangles[EdgeB.usTriangle];
            if (triangleA && triangleB) {
                const NavPoint3* startA = &navmeshA->Vertices[triangleA->Vertices[EdgeA.iEdgeIndex]].Location;
                const NavPoint3* endA = &navmeshA->Vertices[triangleA->Vertices[(EdgeA.iEdgeIndex + 1) % 3]].Location;
                const NavPoint3* startB = &navmeshB->Vertices[triangleB->Vertices[EdgeB.iEdgeIndex]].Location;
                const NavPoint3* endB = &navmeshB->Vertices[triangleB->Vertices[(EdgeB.iEdgeIndex + 1) % 3]].Location;
                if (startA && endA && startB && endB) {
                    const NavPoint3 segmentAStart = *startA;
                    const NavPoint3 segmentAEnd = *endA;
                    NiPoint3 directionA;
                    directionA.x = segmentAEnd.x - segmentAStart.x;
                    const float lengthA = directionA.UnitizeGetLength();
                    directionA.y = segmentAEnd.y - segmentAStart.y;
                    directionA.z = segmentAEnd.z - segmentAStart.z;

                    const NavPoint3 segmentBStart = *startB;
                    const NavPoint3 segmentBEnd = *endB;
                    NiPoint3 directionB;
                    auto t1 = segmentBStart.x;
                    directionB.x = segmentBEnd.x - t1;
                    directionB.y = segmentBEnd.y - segmentBStart.y;
                    directionB.z = segmentBEnd.z - segmentBStart.z;
                    const float lengthB = directionB.UnitizeGetLength();

                    const float alignment = fabsf(directionB.Dot(directionA));

                    float parameterA = FLT_MAX;
                    float parameterB = FLT_MAX;
                    NavPoint3 closestA = { FLT_MAX, FLT_MAX, FLT_MAX };
                    NavPoint3 closestB = { FLT_MAX, FLT_MAX, FLT_MAX };
                    ClosestPointsOnNavSegments(segmentAStart, segmentAEnd, segmentBStart, segmentBEnd, parameterA, closestA,
                                               parameterB, closestB);

                    const float deltaX = closestA.x - closestB.x;
                    const float deltaY = closestA.y - closestB.y;
                    const float lengthDifference = fabsf(lengthB - lengthA);
                    const float separation = sqrtf(deltaY * deltaY + deltaX * deltaX);
                    if (lengthDifference > 256.0f || separation > 64.0f) {
                        Score = -FLT_MAX;
                    } else {
                        float lengthScore = 256.0f - lengthDifference;
                        if (lengthScore < 0.0f)
                            lengthScore = 0.0f;
                        float separationScore = 64.0f - separation;
                        if (separationScore < 0.0f)
                            separationScore = 0.0f;
                        Score = alignment * 512.0f + lengthScore + separationScore;
                    }
                }
            }
        }
        return Score;
    }

    BSFastNavmeshEdgeHandle EdgeA;
    BSFastNavmeshEdgeHandle EdgeB;
    float Score;
};

int DynamicNavmesh_BuildThread_ConnectExternalPortals_ValidPortalLink_CompareScores(const ValidPortalLink& first, const ValidPortalLink& second);   // ValidPortalLink::CompareScores
void ArrayBuildHeap_ConnectExternalPortals(BSTArray<ValidPortalLink, BSScrapArrayAllocator>& array, unsigned start, unsigned count,
                   int (&compare)(const ValidPortalLink&, const ValidPortalLink&));   // ArrayBuildHeap

class _RTL_CRITICAL_SECTION_DEBUG;
class BSThread {
public:
    virtual ~BSThread();

    _RTL_CRITICAL_SECTION_DEBUG* CriticalSection_CriticalSection_DebugInfo;
    void* unk10;
    void* CriticalSection_CriticalSection_OwningThread;
    void* CriticalSection_CriticalSection_LockSemaphore;
    void* CriticalSection_CriticalSection_SpinCount;
    void* m_ThreadHandle;
    void* m_ParentHandle;
    void* unk40;
    void* unk48;
};

namespace DynamicNavmesh {
    class BuildTask;

    class BuildThread : public BSThread {
    public:
        // src: PDB 1.10.155
        struct NavmeshReplacementRecord {
            NavMeshInfo* pInfo;
            NavMeshPtr spNewNavmesh;
            NavMeshPtr spOriginalNavmesh;
            BSTArray<BSNavmeshObstacleData*> spObstaclesA;
        };

        // src: PDB 1.10.155
        struct InjectedNavmeshRecord {
            unsigned int uiNavmeshID;
            BSPathingCell* spParentCell;
            NavMeshInfo* pInfo;
            NavMeshPtr spNavmesh;
        };

    private:
        NavmeshReplacementRecord* GetNavmeshReplacementRecord(const NavMeshPtr& navmesh);
        NavmeshReplacementRecord* GetNavmeshReplacementRecord(unsigned int navmeshID);
        void ConnectExternalPortals();

        BSTArray<NavmeshReplacementRecord> CurrentNavmeshReplacementsA;
        BSTArray<InjectedNavmeshRecord> InjectedNavmeshesA;
    };
}

// src: PC_PDB_2019 0x1424da130
// @f4-second-body 0x1424da130
DynamicNavmesh::BuildThread::NavmeshReplacementRecord* DynamicNavmesh::BuildThread::GetNavmeshReplacementRecord(const NavMeshPtr& navmesh)
{
    const int count = CurrentNavmeshReplacementsA.size;
    for (int index = 0; index < count; ++index) {
        const NavmeshReplacementRecord& record = CurrentNavmeshReplacementsA[index];
        if (record.spOriginalNavmesh.pPtr == navmesh.pPtr || record.spNewNavmesh.pPtr == navmesh.pPtr ||
            record.pInfo == navmesh->BSNavmesh_QNavmeshInfo())
            return &CurrentNavmeshReplacementsA[index];
    }
    return nullptr;
}

// src: PC_PDB_2019 0x1424da1f0
// @f4-second-body 0x1424da1f0
DynamicNavmesh::BuildThread::NavmeshReplacementRecord* DynamicNavmesh::BuildThread::GetNavmeshReplacementRecord(unsigned int navmeshID)
{
    const int count = CurrentNavmeshReplacementsA.size;
    for (int index = 0; index < count; ++index) {
        const NavmeshReplacementRecord& record = CurrentNavmeshReplacementsA[index];
        if (record.spOriginalNavmesh->QNavmeshID() == navmeshID ||
            (record.spNewNavmesh.pPtr && record.spNewNavmesh->QNavmeshID() == navmeshID) || record.pInfo->NavMeshID == navmeshID)
            return &CurrentNavmeshReplacementsA[index];
    }
    return nullptr;
}

// src: PC_PDB_2019 0x1424dbe00
void DynamicNavmesh::BuildThread::ConnectExternalPortals()
{

    BSScrapArray<ValidPortalLink> validLinks;
    for (const InjectedNavmeshRecord& injected : InjectedNavmeshesA) {
        if (injected.spNavmesh && injected.spNavmesh->Triangles.size > 0) {
            BSScrapArray<BSFastNavmeshEdgeHandle> injectedOpenEdgesA;
            GatherOpenEdges(injected.spNavmesh, injectedOpenEdgesA, 0, 0xFFFF);
            NavMeshArray* navmeshes = NavMesh_GetParentCell(injected.spNavmesh)->GetNavMeshArray();
            if (navmeshes) {
                const unsigned navmeshCount = navmeshes->NavMeshes.size;   // Q14: the count read once before the loop
                for (unsigned index = 0; index < navmeshCount; ++index) {
                    NavMeshPtr spnavmesh = navmeshes->GetNavMeshByIndex(index);
                    if (spnavmesh != injected.spNavmesh && !spnavmesh->IsDeleted() && !spnavmesh->IsIgnored()) {
                        NavmeshReplacementRecord* record = GetNavmeshReplacementRecord(spnavmesh);
                        if (record && record->spNewNavmesh) {
                            NavMeshPtr spcurrentNavmesh = record->spNewNavmesh;
                            BSScrapArray<BSFastNavmeshEdgeHandle> currentOpenEdgesA;
                            GatherOpenEdges(spcurrentNavmesh, currentOpenEdgesA, 0, 0xFFFF);
                            for (const BSFastNavmeshEdgeHandle& injectedEdge : injectedOpenEdgesA) {
                                for (const BSFastNavmeshEdgeHandle& currentEdge : currentOpenEdgesA) {
                                    if (AreEdgesConnectable(injectedEdge, currentEdge)) {
                                        ValidPortalLink newLink(injectedEdge, currentEdge);
                                        newLink.CalculateScore();
                                        validLinks.Add(newLink);
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    if (validLinks.size > 1) {
        for (int start = (validLinks.size >> 1) - 1; start >= 0; --start)
            ArrayBuildHeap_ConnectExternalPortals(validLinks, start, validLinks.size, DynamicNavmesh_BuildThread_ConnectExternalPortals_ValidPortalLink_CompareScores);
        for (int last = validLinks.size - 1; last > 0; --last) {
            char apBufferTemp[sizeof(ValidPortalLink)];
            BSTArrayInternal::SwapElements(validLinks.QBuffer(), &validLinks[last], apBufferTemp, sizeof(ValidPortalLink));
            ArrayBuildHeap_ConnectExternalPortals(validLinks, 0, last, DynamicNavmesh_BuildThread_ConnectExternalPortals_ValidPortalLink_CompareScores);
        }
    }

    for (unsigned index = 0; index < validLinks.size; ++index) {
        ValidPortalLink& link = validLinks[index];
        if (!(link.Score < 0.0f)) {
            link.EdgeA.pNavMesh->CreatePortal(link.EdgeA.usTriangle, link.EdgeA.iEdgeIndex, link.EdgeB.pNavMesh,
                                              link.EdgeB.usTriangle, link.EdgeB.iEdgeIndex);
            for (unsigned other = index + 1; other < validLinks.size; ++other) {
                const ValidPortalLink& otherLink = validLinks[other];
                if (otherLink.EdgeA == link.EdgeA || otherLink.EdgeA == link.EdgeB || otherLink.EdgeB == link.EdgeA ||
                    otherLink.EdgeB == link.EdgeB) {
                    validLinks.RemoveAt(other);
                    --other;
                }
            }
            validLinks.RemoveAt(index);
            --index;
        }
    }

    for (const InjectedNavmeshRecord& injected : InjectedNavmeshesA) {
        const unsigned short edgeCount = static_cast<unsigned short>(injected.spNavmesh->ExtraEdgeInfo.size);
        for (unsigned short edge = 0; edge < edgeCount; ++edge) {
            BSNavmeshEdgeExtraInfo* extraInfo = &injected.spNavmesh->ExtraEdgeInfo[edge];
            if (extraInfo) {
                NavmeshReplacementRecord* record = GetNavmeshReplacementRecord(extraInfo->Portal.OtherMeshID);
                if (record)
                    extraInfo->Portal.OtherMeshID = record->pInfo->NavMeshID;
            }
        }
    }
}
}   // namespace ns_DynamicNavmesh_BuildThread_ConnectExternalPortals
#pragma pop_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")

// @f4 0x1424dd060  bspathfinding/BSDynamicNavmesh.cpp:1546
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_DynamicNavmesh_BuildThread_BreakEdgeAndUpdateOpenEdgeList_ushort {
#define BSTARRAY_SPECIAL_MEMBERS

// src: modding community (BSTArray over an allocator and the shared base)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::data)[auiIndex]; }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

// src: PC_PDB_2019 (BSNavmeshTriangle, 0x18 bytes: vertices, neighbouring triangles per edge, flags at 0x10)
struct BSNavmeshTriangle
{
    unsigned short usVertices[3];     // 0x00
    unsigned short usTriangles[3];    // 0x06 (0xffff: an open edge)
    char cData0C[4];
    unsigned int uiEdgeFlags;         // 0x10 (bits 0-2: the edge is a portal)
    char cData14[4];
};

// src: PC_PDB_2019 (BSNavmesh: Triangles at 0x28)
class BSNavmesh
{
public:
    int BreakTriangleOnEdge(unsigned short ausTriangle, int aiEdge, unsigned short ausVertex);

    unsigned short GetTriangleCount() const { return static_cast<unsigned short>(Triangles.size); }

    char cData00[0x28];
    BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> Triangles;   // 0x28
};

// src: PC_PDB_2019 (BSFastNavmeshEdgeHandle: the navmesh, the triangle, the edge)
struct BSFastNavmeshEdgeHandle
{
    BSFastNavmeshEdgeHandle(BSNavmesh* apNavmesh, unsigned short ausTriangle, int aiEdge)
        : pNavmesh(apNavmesh), usTriangle(ausTriangle), iEdge(aiEdge)
    {
    }

    BSNavmesh* pNavmesh;          // 0x00
    unsigned short usTriangle;    // 0x08
    char cPad0A[6];
    int iEdge;                    // 0x10
    char cPad14[4];
};

namespace DynamicNavmesh
{
    // src: PC_PDB_2019 (DynamicNavmesh::BuildThread)
    class BuildThread
    {
    private:
        void BreakEdgeAndUpdateOpenEdgeList(BSNavmesh* apNavmesh, int aOpenEdgeArrayIndex, unsigned short aVertIndex, BSScrapArray<BSFastNavmeshEdgeHandle>& arOpenEdgesA);
    };

    // Breaks the triangle on an open edge at a new vertex, then lists the open edges of the two triangles that adds.
    // src: PC_PDB_2019 0x1424dd060
    void BuildThread::BreakEdgeAndUpdateOpenEdgeList(BSNavmesh* apNavmesh, int aOpenEdgeArrayIndex, unsigned short aVertIndex, BSScrapArray<BSFastNavmeshEdgeHandle>& arOpenEdgesA)
    {
        const BSFastNavmeshEdgeHandle& rEdge = arOpenEdgesA[aOpenEdgeArrayIndex];
        apNavmesh->BreakTriangleOnEdge(rEdge.usTriangle, rEdge.iEdge, aVertIndex);
        const int iCount = apNavmesh->GetTriangleCount();
        for (unsigned short usTriangle = static_cast<unsigned short>(iCount - 2); usTriangle < iCount; ++usTriangle)
        {
            const BSNavmeshTriangle& rTriangle = apNavmesh->Triangles[usTriangle];
            for (int iSide = 0; iSide < 3; ++iSide)
            {
                if (!(rTriangle.uiEdgeFlags & (1 << iSide)) && rTriangle.usTriangles[iSide] == 0xffff)
                {
                    const uint32_t uiCapacity = arOpenEdgesA.capacity;
                    const uint32_t uiIndex = arOpenEdgesA.AddUninitialized(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(&arOpenEdgesA), uiCapacity, sizeof(BSFastNavmeshEdgeHandle));
                    new (&arOpenEdgesA[uiIndex]) BSFastNavmeshEdgeHandle(apNavmesh, usTriangle, iSide);
                }
            }
        }
    }
}
}   // namespace ns_DynamicNavmesh_BuildThread_BreakEdgeAndUpdateOpenEdgeList_ushort
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1424e17d0  bscore/BSTArray.inl:219
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSTArray_AppendTo_BSNavmeshObstacleData {
// src: PC_PDB_2019 0x1424e17d0
#define BSTARRAY_SPECIAL_MEMBERS



typedef NiPointer<BSNavmeshObstacleData> ObstaclePointer;

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    template <class U, class A>
    bool AppendTo(BSTArray<U, A>& arDestArray) const;

    __forceinline bool Reserve(unsigned int auiCount)
    {
        if (this->capacity < auiCount)
            return SetAllocSize(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, auiCount, sizeof(T));
        return true;
    }

    __forceinline unsigned int Grow()
    {
        BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
        return AddUninitialized(kFunctor, this->capacity, sizeof(T));
    }

    __forceinline void Add(const T& arValue)
    {
        unsigned int uiIndex = Grow();
        if (uiIndex != 0xffffffff)
            new (static_cast<T*>(this->Allocator::data) + uiIndex) T(arValue);
    }

    __forceinline const T* begin() const
    {
        if (!size)
            return 0;
        return static_cast<const T*>(this->Allocator::data);
    }
    __forceinline const T* end() const
    {
        if (!size)
            return 0;
        return static_cast<const T*>(this->Allocator::data) + size;
    }
};

template <class T, class Allocator>
template <class U, class A>
bool BSTArray<T, Allocator>::AppendTo(BSTArray<U, A>& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.Reserve(size + arDestArray.size)) {
        bResult = true;
        for (BSTArrayConstIterator<T> it = begin(), itEnd = end(); it != itEnd; ++it)
            arDestArray.Add(*it);
    }
    return bResult;
}

template bool BSTArray<ObstaclePointer, BSTArrayHeapAllocator>::AppendTo<ObstaclePointer, BSTArrayHeapAllocator>(
    BSTArray<ObstaclePointer, BSTArrayHeapAllocator>&) const;
}   // namespace ns_BSTArray_AppendTo_BSNavmeshObstacleData
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1424e1d90  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_OperationRecord {
namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

template <class T>
class BSTArrayIterator : public BSTIteratorBase
{
public:
    explicit BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    // The iterator to an index (null in an empty array).
    template <class Array>
    BSTArrayIterator(Array& arArray, uint32_t auiIndex)
    {
        if (!arArray.size)
            pEntry = 0;
        else
            pEntry = static_cast<T*>(arArray.data) + auiIndex;
    }
    T& operator*() const { return *pEntry; }
    BSTArrayIterator& operator++()
    {
        ++pEntry;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pEntry != arOther.pEntry; }

    T* pEntry;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    // Removes items, keeping the order of the rest.
    void Remove(uint32_t auiIndex, uint32_t auiCount)
    {
        if (size == auiCount)
        {
            if (this->data)
            {
                DestructItems(0, auiCount);
                size = 0;
            }
        }
        else
        {
            DestructItems(auiIndex, auiCount);
            MoveItems(this->data, auiIndex, auiIndex + auiCount, size - auiIndex - auiCount, sizeof(T));
            size -= auiCount;
        }
    }

    // Removes items by moving as many of the last ones into their place.
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount)
    {
        uint32_t uiMoveCount = auiCount;
        const uint32_t uiAvailable = size - auiIndex - auiCount;
        if (uiAvailable < uiMoveCount)
            uiMoveCount = uiAvailable;
        DestructItems(auiIndex, auiCount);
        MoveItems(this->data, auiIndex, size - uiMoveCount, uiMoveCount, sizeof(T));
        size -= auiCount;
    }

    // Removes the item at the iterator, keeping the order; gives the iterator to the item now at its place.
    iterator RemoveAt(iterator aIter)
    {
        const uint32_t uiIndex = static_cast<uint32_t>(aIter.pEntry - static_cast<T*>(this->data));
        Remove(uiIndex, 1);
        return iterator(*this, uiIndex);
    }

    // Removes the item at the iterator by moving the last item into its place.
    iterator RemoveFast(iterator aIter)
    {
        const uint32_t uiIndex = static_cast<uint32_t>(aIter.pEntry - static_cast<T*>(this->data));
        RemoveFast(uiIndex, 1);
        return iterator(*this, uiIndex);
    }

    // Removes every item the functor marks, until it says stop.
    template <class F>
    void ConditionalRemove(const F& aFunctor, bool abRemoveFast)
    {
        iterator it = begin();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        while (it != end() && eResult == BSContainer::kContinue)
        {
            bool bshouldDelete = false;
            eResult = aFunctor(*it, bshouldDelete);
            if (bshouldDelete)
            {
                if (abRemoveFast)
                    it = RemoveFast(it);
                else
                    it = RemoveAt(it);
            }
            else
            {
                ++it;
            }
        }
    }

private:
    void DestructItems(uint32_t auiIndex, uint32_t auiCount);
};

namespace DynamicNavmesh
{
// One queued navmesh operation (0xC0 bytes; only the operation type is read here).
struct OperationRecord
{
    ~OperationRecord();

    uint32_t uiOperationType;      // 0x00
    unsigned char pad_0004[0xBC];
};
}

// The predicate of the navmesh cleanup: marks the operations whose type is 0xFF000000 or above (meaning reasoned) and notes
// that something was removed.  src: PC_PDB_2019 (<lambda_a1fc535be24e142f0557127160205835>, a reference capture)
struct lambda_a1fc535be24e142f0557127160205835
{
    BSContainer::ForEachResult operator()(const DynamicNavmesh::OperationRecord& arRecord, bool& abShouldDelete) const
    {
        if (arRecord.uiOperationType >= 0xFF000000)
        {
            abShouldDelete = true;
            bAnyOperationsRemoved = true;
        }
        return BSContainer::kContinue;
    }

    bool& bAnyOperationsRemoved;
};

// src: PC_PDB_2019 0x1424e1d90
template void BSTArray<DynamicNavmesh::OperationRecord, BSTArrayHeapAllocator>::ConditionalRemove<lambda_a1fc535be24e142f0557127160205835>(
    const lambda_a1fc535be24e142f0557127160205835& aFunctor, bool abRemoveFast);
}   // namespace ns_BSTArray_ConditionalRemove_OperationRecord

// @f4 0x1424e2080  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_OperationRecord {
class BSNavmeshObstacleData;

class TESFileArray;
class TESForm {
public:
    virtual ~TESForm();
    TESFileArray* SourceFiles;
    unsigned iFormFlags, iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};
class TESChildCell {
public:
    virtual void* GetChildCell() = 0;
};
struct BSIntrusiveRefCounted { long refCount; };
class BSNavmesh : public BSIntrusiveRefCounted {
public:
    virtual ~BSNavmesh();
};
class NavMesh : public TESForm, public TESChildCell, public BSNavmesh {};
struct BSTSmartPointerIntrusiveRefCount {};
template<class T, class P> class BSTSmartPointer {
    T* ptr;
public:
    BSTSmartPointer(const BSTSmartPointer& rhs) : ptr(rhs.ptr) {
        if (rhs.ptr)
            _InterlockedIncrement(&rhs.ptr->refCount);
    }
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray(const BSTArray&);
    template<class P> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

struct NiMatrix3 {
    __declspec(align(16)) float rows[3][4];
    NiMatrix3(const NiMatrix3& rhs) {
        _mm_store_ps(rows[0], _mm_load_ps(rhs.rows[0]));
        _mm_store_ps(rows[1], _mm_load_ps(rhs.rows[1]));
        _mm_store_ps(rows[2], _mm_load_ps(rhs.rows[2]));
    }
};
struct NiTransform {
    NiMatrix3 rotate;
    union {
        struct { float x, y, z, scale; };
        float translationAndScale[4];
    };
    NiTransform(const NiTransform& rhs) : rotate(rhs.rotate), scale(1.0f) {
        _mm_store_ps(translationAndScale, _mm_load_ps(rhs.translationAndScale));
    }
};
namespace BSNavmeshMath {
struct OrientedBoundingBox { NiTransform Transform; NiPoint3 MinLocalPos, MaxLocalPos; };
struct AxisAlignedBoundingBox { NiPoint3 min, max; };
}
class DynamicNavmesh {
public:
    struct OperationRecord {
        unsigned uiParentID;
        unsigned char Layer;
        BSNavmeshMath::OrientedBoundingBox Bounds;
        BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount> spNavmeshToInject;
        BSNavmeshMath::AxisAlignedBoundingBox NavmeshBounds;
        BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator> spObstaclesA, spUndercutObstaclesA;
    };
};

typedef DynamicNavmesh::OperationRecord Record;
typedef BSTArray<Record, BSTArrayHeapAllocator> OperationArray;

template<> template<>
// src: PC_PDB_2019 0x1424e2080
void OperationArray::ConstructItems<const Record&>(unsigned aiStartIndex, unsigned aiCount, const Record& aP0) {
    Record* next = static_cast<Record*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) Record(aP0);
}
}   // namespace ns_BSTArray_ConstructItems_OperationRecord

// @f4 0x1424e4960  bscore/BSTArray.inl:616
namespace ns_BSTArray_DynamicNavmesh_OperationRecord_BSTArrayHeapAllocator_Add_BSDynamicNavmesh_2 {
// src: PDB 1.10.155

extern "C" void BSTArrayHeapAllocator_ctor(void* p);
extern "C" void BSTArrayBase_ctor(void* p);
extern "C" void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern "C" void* BSTArrayBase_IAllocatorFunctor_vftable[];

struct RawBSTArray {
    uint8_t alloc[0x10];
    uint8_t base[0x08];
    __forceinline RawBSTArray() {
        BSTArrayHeapAllocator_ctor(alloc);
        BSTArrayBase_ctor(base);
    }
};

struct DynamicNavmesh {
    struct OperationRecord {
        uint8_t unk00[0x4c];
        float f4c;
        uint8_t unk50[0x20];
        uint64_t f70;
        uint8_t unk78[0x18];
        RawBSTArray arr1;
        RawBSTArray arr2;
        __forceinline OperationRecord() : f4c(1.0f), f70(0), arr1(), arr2() {}
    };
};

struct LocalFunctor {
    void* vftable;
    BSTArrayHeapAllocator* allocator;
    __forceinline LocalFunctor(BSTArrayHeapAllocator* a) : vftable(BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable), allocator(a) {}
    __forceinline ~LocalFunctor() { vftable = BSTArrayBase_IAllocatorFunctor_vftable; }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add();
};

template <>
uint32_t BSTArray<DynamicNavmesh::OperationRecord, BSTArrayHeapAllocator>::Add() {
    uint32_t idx;
    {
        LocalFunctor func(this);
        idx = AddUninitialized(*reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&func), capacity, sizeof(DynamicNavmesh::OperationRecord));
    }
    if (idx != 0xffffffffu) {
        ::new (static_cast<DynamicNavmesh::OperationRecord*>(data) + idx) DynamicNavmesh::OperationRecord();
    }
    return idx;
}
}   // namespace ns_BSTArray_DynamicNavmesh_OperationRecord_BSTArrayHeapAllocator_Add_BSDynamicNavmesh_2
