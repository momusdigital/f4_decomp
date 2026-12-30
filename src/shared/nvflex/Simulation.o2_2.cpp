// Functions of shared/nvflex/Simulation in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <new>
#include "hknpCollisionTypes.h"
#include "shared/hknpThreadSafetyCheck.h"
#include "types/FlexParams.h"

// @f4 0x14026c720  shared/nvflex/simulation.cpp:664
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_NVFlex_Simulation_updateCollisionGeometryCache {
#define BSTARRAY_SPECIAL_MEMBERS

struct __declspec(align(16)) hkAabb16 { union { __m128i bounds; double packed[2]; }; };
class hknpBody {
public:
    hkTransformf m_transform;
    unsigned m_flags, m_collisionFilterInfo;
    bool HasFilterFlag(unsigned bit) const { return (m_collisionFilterInfo >> bit) & 1; }
    hkBool32 isAddedToWorld() const { return m_broadPhaseId + 1; }
    const hknpShape* m_shape;
    hkAabb16 m_aabb;
    hknpBodyId m_id, m_nextAttachedBodyId;
    unsigned m_motionId, m_broadPhaseId;
    char motionProperties[32];
};
struct hknpBodyManager {
    class hknpWorld* m_world;
    class hknpMotionManager* m_motionManager;
    hkArray<hknpBody> m_bodies;
    char bodyState[64];
    unsigned m_peakBodyIndex;
    struct BodyIterator {
        const hknpBodyManager& m_bodyManager;
        int m_bodyIndex;
        BodyIterator(const hknpBodyManager& m) : m_bodyManager(m), m_bodyIndex(0) { next(); }
        void next() {
            while (++m_bodyIndex <= static_cast<int>(m_bodyManager.m_peakBodyIndex))
                if (m_bodyManager.m_bodies[m_bodyIndex].m_flags & 3) return;
            m_bodyIndex = -1;
        }
    };
};
class hknpWorld : public hkReferencedObject {
public:
    hknpBodyManager m_bodyManager;
    char worldManagers[0x690 - sizeof(hkReferencedObject) - sizeof(hknpBodyManager)];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
    struct ReadAccess {
        hknpThreadSafetyCheck& check;
        explicit ReadAccess(hknpThreadSafetyCheck& c) : check(c) { check.acquireReadAccess(); }
        ~ReadAccess() { check.releaseReadAccess(); }
    };

    hknpBodyManager::BodyIterator getBodyIterator() const {
        ReadAccess read(m_threadSafetyCheck);
        return hknpBodyManager::BodyIterator(m_bodyManager);
    }
};
class hknpBSWorld : public hknpWorld {};
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;
extern void hknpBSWorld_markForRead(const hknpBSWorld*);
extern void hknpBSWorld_unmarkForRead(const hknpBSWorld*);
extern void hknpBSWorld_unmarkForWrite(const hknpBSWorld*);
struct WorldLock {
    const hknpBSWorld* world;
    enum Mode { Read, Write, None } mode;
    explicit WorldLock(const hknpBSWorld* w) : world(w), mode(Read) {
        if (!bhkAutoWorldMark_UseEmptyMarks) hknpBSWorld_markForRead(w);
        else { world = 0; mode = None; }
    }
    ~WorldLock() {
        if (world) {
            if (mode == Read) hknpBSWorld_unmarkForRead(world);
            else hknpBSWorld_unmarkForWrite(world);
        }
    }
};
template<class T, class A> class BSTArray : public A, public BSTArrayBase {
public:
    ~BSTArray() { if (this->data) { this->Deallocate(); size = 0; } }
    void add(const T& value) {
        unsigned index = AddUninitialized(BSTArrayAllocatorFunctor<A>(this), this->capacity, sizeof(T));
        if (index != ~0u) new (static_cast<T*>(this->data) + index) T(value);
    }
};
class bhkNPCollisionObject {
public:
    static bhkNPCollisionObject* Getbhk(const hknpBody&);
    bool IsTrigger() const;
};
struct FlexSolver;
extern const char str_NVFlex_Simulation_updateCollisionGeometr[], str_Collect_Havok_Ids[];
namespace NVFlex {
namespace timer { class CPU; }
template<class Clock> class Timer {
    const char* name;
    double enterTime;
    bool myTimerOff;
public:
    Timer(const char*);
    ~Timer();
};
typedef BSTArray<hknpBodyId, BSTArrayHeapAllocator> BodyArray;
const hknpBSWorld* getHavokWorld();
bool isEmpty(const hkAabb16&);
class CollisionGeometryCache {
public:
    void Add(const BodyArray&);
    void GetCollisionGeometries(float, const BodyArray&);
    void PushToDevice(FlexSolver*);
};
class Simulation {
public:
    FlexSolver* solver;
    struct FlexExtContainer* container;
    FlexParams parameters;
    char simulationData[0x580 - 2 * sizeof(void*) - sizeof(FlexParams)];
    CollisionGeometryCache collisionGeometry;
    hkAabb computeBounds(hkAabb16&);
    void updateCollisionGeometryCache(float) throw();  // Q14: no unwind frame in the original method.
};
// src: PC_PDB_2019 0x14026c720
void Simulation::updateCollisionGeometryCache(float) throw() {
    Timer<timer::CPU> t(str_NVFlex_Simulation_updateCollisionGeometr);
    const hknpBSWorld* world = getHavokWorld();
    if (world) {
        BodyArray bodiesToCache;
        {
            WorldLock lock(world);
            hkAabb16 simAabb16;
            {
                hkAabb16 bounds;
                computeBounds(bounds);
                simAabb16 = bounds;
            }
            {
                Timer<timer::CPU> t2(str_Collect_Havok_Ids);
                hknpBodyManager::BodyIterator it = world->getBodyIterator();
                for (; it.m_bodyIndex != -1; it.next()) {
                    const hknpBody& body = it.m_bodyManager.m_bodies[it.m_bodyIndex];
                    if (body.m_flags & 0x10000000) continue;
                    bhkNPCollisionObject* object = bhkNPCollisionObject::Getbhk(body);
                    if (object && object->IsTrigger()) continue;
                    if (body.HasFilterFlag(14)) continue;
                    const int layer = body.m_collisionFilterInfo & 127;
                    const unsigned __int64 cachedLayers = 0xff833c3e2000ULL;
                    if (layer > 11 && (static_cast<unsigned>(layer) > 47 ||
                                       ((1ULL << layer) & cachedLayers) == 0)) continue;
                    if (!body.isAddedToWorld() && (!(layer == 8 || static_cast<unsigned>(layer - 32) <= 1) || layer == 32)) continue;
                    if (layer == 3 && body.m_shape && body.m_shape->getType() == 1) continue;
                    const __m128i& bounds = body.m_aabb.bounds;
                    hkAabb16 overlapAabb;
                    __m128i upper = _mm_min_epi16(bounds, simAabb16.bounds);
                    __m128i lower = _mm_max_epi16(bounds, simAabb16.bounds);
                    overlapAabb.bounds = upper;
                    overlapAabb.packed[0] = _mm_cvtsd_f64(_mm_castsi128_pd(lower));
                    if (!isEmpty(overlapAabb)) bodiesToCache.add(body.m_id);
                }
            }
        }
        collisionGeometry.Add(bodiesToCache);
        collisionGeometry.GetCollisionGeometries(parameters.mRadius, bodiesToCache);
        collisionGeometry.PushToDevice(solver);
    }
}
}
}   // namespace ns_NVFlex_Simulation_updateCollisionGeometryCache
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
