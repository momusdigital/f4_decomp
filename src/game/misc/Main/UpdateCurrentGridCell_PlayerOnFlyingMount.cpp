#include "f4_common.h"
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#include "Actor.h"
#include "BSIntrusiveRefCounted.h"
#include "BSPathingLocation.h"
#include "BSTArray_inst.h"
#include "IMovementInterface.h"
#include "MemoryManager.h"
#include "NiPointer.h"
#include "Setting.h"
#include <math.h>

extern SettingT<INIPrefSettingCollection> uGridsToLoad;
extern SettingT<INISettingCollection> bUsePlayerFlyMountCellUpdateLogic;
extern SettingT<INISettingCollection> bUsePlayerFlyMountCellNextCellQueue;
extern SettingT<INISettingCollection> bUsePlayerFlyMountCellUpdateCustomGridCenter;
extern SettingT<INISettingCollection> fPlayerFlyMountCellUpdateCustomGridCenterSpeed;
extern SettingT<INISettingCollection> bPreloadPlayerFlyMountPathCells;

// Q14: the engine's aligned point keeps its stack temporaries 16-byte aligned; the shared NiPoint3A does not carry align(16) yet
struct __declspec(align(16)) AlignedPoint : NiPoint3A {
    AlignedPoint() {}
    AlignedPoint(const __m128& v) { _mm_store_ps(&x, v); }
    // Q14: y is copied before x to give the order in which the scaled step is computed
    AlignedPoint(const NiPoint3& pt) { y = pt.y; x = pt.x; z = pt.z; }
    operator __m128() const { return _mm_load_ps(&x); }
    AlignedPoint& operator=(const AlignedPoint& pt) { const __m128 v = pt; _mm_store_ps(&x, v); return *this; }
    AlignedPoint& operator=(const NiPoint3& pt) { x = pt.x; y = pt.y; z = pt.z; return *this; }
    AlignedPoint operator-(const AlignedPoint& pt) const { return AlignedPoint(_mm_sub_ps(*this, pt)); }
    AlignedPoint& operator+=(const AlignedPoint& pt) { _mm_store_ps(&x, _mm_add_ps(pt, *this)); return *this; }
};

class TESWorldSpace;
class BSPathingRequest : public BSIntrusiveRefCounted {
public:
    virtual ~BSPathingRequest();
    virtual unsigned int GetType() const = 0;

    unsigned char pad_0010[0x48];
    BSPathingLocation goal;
};

class PathingRequestFlyOrbit : public BSPathingRequest {
public:
    unsigned char pad_0088[0x18];
    NiPoint3 center;
};

class BSPathingNode {
public:
    BSPathingLocation location;
    unsigned char pad_0030[0x18];
};

class BSPathingSolution : public BSIntrusiveRefCounted {
public:
    ~BSPathingSolution();
    static void operator delete(void* p) { MemoryManager::Instance().Deallocate(p, false); }

    const BSPathingNode& GetNode(unsigned int index) const
    {
        return static_cast<const BSPathingNode*>(nodes.data)[index];
    }

    unsigned char pad_0004[0x8c];
    BSTArray<BSPathingNode, BSTArrayHeapAllocator> nodes;
};

template<class T> struct BSTSmartPointerIntrusiveRefCount {
    static void Release(T* apPtr)
    {
        // Q14: the remaining count is held in a 64-bit local; DecRef itself returns 32 bits
        size_t uiCount = apPtr->DecRef();
        if (uiCount == 0)
            delete apPtr;
    }
};

template<class T, template<class> class Policy>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        T* pOld = pPtr;
        if (pOld) Policy<T>::Release(pOld);
    }
    operator T*() const { return pPtr; }
    T* operator->() const { return pPtr; }
    T* pPtr;
};

typedef BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> PathSolution;
typedef BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> PathRequest;
typedef BSTSmartPointer<MovementControllerNPC, BSTSmartPointerIntrusiveRefCount> ControllerPtr;

// Only the path accessors and current node lookup are used here.
class IMovementQueryPathFollowing : public IMovementInterface {
public:
    virtual bool IsFinished() const = 0;
    virtual void Query2() const = 0;
    virtual void Query3() const = 0;
    virtual void Query4() const = 0;
    virtual bool IsMoving() const = 0;
    virtual void GetPathingRequest(PathRequest& request) const = 0;
    virtual void GetPathingSolution(PathSolution& solution) const = 0;
    virtual void Query8() const = 0;
    virtual void Query9() const = 0;
    virtual void Query10() const = 0;
    virtual void Query11() const = 0;
    virtual void Query12() const = 0;
    virtual void Query13() const = 0;
    virtual void Query14() const = 0;
    virtual void Query15() const = 0;
    virtual void Query16() const = 0;
    virtual void Query17() const = 0;
    virtual void Query18() const = 0;
    virtual void Query19() const = 0;
    virtual void Query20() const = 0;
    virtual int GetNumNodesRemaining() const = 0;
    virtual const BSPathingNode* GetNextNode() const = 0;
    virtual const BSPathingNode* GetLastNode() const = 0;
    virtual unsigned int FindLastCloserNode() const = 0;
};

class MovementControllerNPC {
public:
    virtual ~MovementControllerNPC();
    virtual void Query1() const = 0;
    virtual void Query2() const = 0;
    virtual const IMovementQueryPathFollowing* GetInterface(const BSFixedString&) const = 0;
};

class PlayerCharacter : public Actor {
public:
    unsigned char pad_0490[0x520];
    AlignedPoint gridCenter;
    BSPathingSolution* lastPreloadPath;
    TESObjectCELL* lastPreloadCell;
};

class TES {
public:
    TESObjectCELL* GetCellForPoint(NiPoint3);
    TESObjectCELL* GetCurrentCell();
    void UpdateCurrentGridCell(const NiPoint3& center, bool force, TESObjectCELL* nextCell);
};
extern TES* tes;
extern NiPointer<PlayerCharacter> pPlayer;

extern "C" {
    extern const BSFixedString IMovementQueryPathFollowing_TypeString;  // Path-following interface identifier.
    extern float appTimer_fDelta;  // Frame time.

    bool Actor_IsOnFlyingMount_(const Actor*);
    bool Actor_GetMount_(const Actor*, NiPointer<Actor>&);
    const ControllerPtr& Actor_QMovementControllerNPC_(const Actor*);
    TESWorldSpace* TESObjectREFR_GetWorldSpace_(const TESObjectREFR*);

    // src: STRING "PathingRequestFly"
    unsigned int PathingRequestFly_Type_PathingRequestFly_GetClassType();
    // src: STRING "PathingRequestFlyLand"
    unsigned int PathingRequestFlyLand_Type_PathingRequestFlyLand_GetClassType();
    // src: STRING "PathingRequestFlyOrbit"
    unsigned int PathingRequestFlyOrbit_Type_PathingRequestFlyOrbit_GetClassType();
    // src: STRING "PathingRequestFlyHover"
    unsigned int PathingRequestFlyHover_Type_PathingRequestFlyHover_GetClassType();
}

namespace {
    // Q14: the step is a small inline helper so that it is loaded before the centre in the add
    inline void Advance(AlignedPoint& point, const NiPoint3& direction, const float distance) { point += AlignedPoint(direction * distance); }
    inline float XYDistance(AlignedPoint diff) { return sqrtf(diff.SqrXYLength()); }

    void PreloadCellsOnPath(const IMovementQueryPathFollowing*, const PathSolution&, const PathRequest&, TESWorldSpace*);
    void ApplyPlayerFlyMountSpeedScaling(const NiPointer<Actor>&, const PathRequest&);

    // src: PC_PDB_2019 0x140d414f0
    bool UpdateCurrentGridCell_PlayerOnFlyingMount()
    {
        bool updated = false;
        AlignedPoint& center = pPlayer->gridCenter;
        if (bUsePlayerFlyMountCellUpdateLogic.uValue.b && Actor_IsOnFlyingMount_(pPlayer) == true) {
            NiPointer<Actor> spflyingMount;
            Actor_GetMount_(pPlayer, spflyingMount);
            const IMovementQueryPathFollowing* query =
                Actor_QMovementControllerNPC_(spflyingMount).pPtr->GetInterface(IMovementQueryPathFollowing_TypeString);
            PathRequest sppathingRequest;
            if (query) {
                query->GetPathingRequest(sppathingRequest);
                if (sppathingRequest && (sppathingRequest->GetType() == PathingRequestFly_Type_PathingRequestFly_GetClassType() ||
                                sppathingRequest->GetType() == PathingRequestFlyLand_Type_PathingRequestFlyLand_GetClassType() ||
                                sppathingRequest->GetType() == PathingRequestFlyOrbit_Type_PathingRequestFlyOrbit_GetClassType() ||
                                sppathingRequest->GetType() == PathingRequestFlyHover_Type_PathingRequestFlyHover_GetClassType())) {
                    PathSolution sppathingSolution;
                    query->GetPathingSolution(sppathingSolution);
                    if (sppathingSolution && sppathingSolution->nodes.size > 0) {
                        unsigned int type = sppathingRequest->GetType();
                        // Orbit requests use the center of the circle instead of their end point.
                        AlignedPoint gridCenterTarget;
                        gridCenterTarget = type == PathingRequestFlyOrbit_Type_PathingRequestFlyOrbit_GetClassType() ?
                            static_cast<const PathingRequestFlyOrbit*>(sppathingRequest.pPtr)->center : sppathingRequest->goal.Location;
                        bool custom = bUsePlayerFlyMountCellUpdateCustomGridCenter.uValue.b == true &&
                            (type == PathingRequestFlyOrbit_Type_PathingRequestFlyOrbit_GetClassType() ||
                             type == PathingRequestFlyLand_Type_PathingRequestFlyLand_GetClassType() ||
                             type == PathingRequestFlyHover_Type_PathingRequestFlyHover_GetClassType()) &&
                            XYDistance(gridCenterTarget - static_cast<const AlignedPoint&>(spflyingMount->data.Location)) <= (uGridsToLoad.uValue.u / 2) * 4096;

                        TESObjectCELL* next = 0;
                        if (!custom) {
                            if (bUsePlayerFlyMountCellNextCellQueue.uValue.b == true) {
                                // Keep the current node as the center and queue the first different cell.
                                unsigned int index = query->FindLastCloserNode();
                                const BSPathingNode& current = sppathingSolution->GetNode(index);
                                TESObjectCELL* cell = tes->GetCellForPoint(current.location.Location);
                                if (!cell)
                                    cell = pPlayer->pParentCell;
                                for (++index; index < sppathingSolution->nodes.size && !next; ++index) {
                                    TESObjectCELL* other = tes->GetCellForPoint(sppathingSolution->GetNode(index).location.Location);
                                    if (other && other != cell)
                                        next = other;
                                }
                                if (next)
                                    gridCenterTarget = current.location.Location;
                                else
                                    gridCenterTarget = static_cast<const AlignedPoint&>(pPlayer->data.Location);
                            } else {
                                gridCenterTarget = static_cast<const AlignedPoint&>(pPlayer->data.Location);
                            }
                        }

                        if (custom == true) {
                            // Advance the grid center horizontally by at most one frame of travel.
                            center.z = 0.0f;
                            gridCenterTarget.z = 0.0f;
                            float step = fPlayerFlyMountCellUpdateCustomGridCenterSpeed.Float() * appTimer_fDelta;
                            // Q14: Normalize a three-component copy of the aligned displacement.
                            NiPoint3 vecToTarget(gridCenterTarget - center);
                            if (sqrtf(vecToTarget.SqrXYLength()) < step) {
                                center = gridCenterTarget;
                            } else {
                                vecToTarget.Unitize();
                                Advance(center, vecToTarget, step);
                            }
                        } else {
                            center = gridCenterTarget;
                        }
                        tes->UpdateCurrentGridCell(center, true, next);
                        updated = true;
                    }

                    TESObjectCELL* currentCell = tes->GetCurrentCell();
                    bool preload = sppathingSolution.pPtr != pPlayer->lastPreloadPath || pPlayer->lastPreloadCell != currentCell;
                    if (bPreloadPlayerFlyMountPathCells.uValue.b == true && preload == true) {
                        PreloadCellsOnPath(query, sppathingSolution, sppathingRequest, TESObjectREFR_GetWorldSpace_(pPlayer));
                        pPlayer->lastPreloadPath = sppathingSolution.pPtr;
                        pPlayer->lastPreloadCell = currentCell;
                    }
                }
            }
            ApplyPlayerFlyMountSpeedScaling(spflyingMount, sppathingRequest);
        }

        if (!updated)
            center = static_cast<const AlignedPoint&>(pPlayer->data.Location);
        return updated;
    }
}
