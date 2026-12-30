#define NIPOINT3A_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSPointerHandle.h"
#include "BSTArray_inst.h"
#include "NiPoint2.h"
#include "TESObjectREFR.h"
#include "Setting.h"
#include <float.h>
#include <math.h>
#include "shared/HandleManager.h"
#include "Actor.h"


template<class T>
class NiPointer
{
public:
    T* m_pObject;
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

template<class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    typedef T ObjectType;
    static bool GetSmartPointer(const ActorHandle&, NiPointer<T>&);
};

template<class Interface>
class BSPointerHandleSmartPointer : public NiPointer<typename Interface::ObjectType>
{
};

class bhkCollisionQueryResultHandle
{
public:
    uint64_t uiUnknown00; // meaning unknown
};

class AimModelPlayerComponent
{
public:
    class ActorTarget
    {
    public:
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> > spActor;
        bhkCollisionQueryResultHandle hCollisionQuery;
        float fAimDeviation;
        bool bOcclusionChecked;
        bool bOccluded;
    };
    class ActorTargetCollector;
protected:
    static int ActorTargetDistComparator(const ActorTarget&, const ActorTarget&);
};

template<>
class BSTSmallArrayHeapAllocator<96>
{
public:
    uint32_t uiUnknown00; // meaning unknown
    union
    {
        const AimModelPlayerComponent::ActorTarget* pUnknown08; // meaning unknown
        AimModelPlayerComponent::ActorTarget ExtendedBuffer[4]; // Inline storage for four target entries.
    };
};

typedef BSTSmallArrayHeapAllocator<96> ActorTargetAllocator;

template<>
class BSTArray<AimModelPlayerComponent::ActorTarget, ActorTargetAllocator> :
    public ActorTargetAllocator, public BSTArrayBase
{
public:
    bool Insert(unsigned int, const AimModelPlayerComponent::ActorTarget&);
    void RemoveLast();
};

template<class T, int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
};

class AimModelPlayerComponent::ActorTargetCollector
{
public:
    bool operator()(const ActorHandle& ahActor);
    BSTSmallArray<ActorTarget, 4> Actors;
    __declspec(align(16)) NiPoint3A AimingPos;
    NiPoint3A AimingDir;
    NiPoint3A AimPlaneBasisX;
    NiPoint3A AimPlaneBasisY;
    NiPoint2 ZProjUnit;
    NiPoint2 ZProjPerp;
    float fZScale;
};

template<class T, class Compare, class Allocator, class V>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>&, const V&, Compare&);

extern Actor* pPlayer_2;
extern SettingT<INISettingCollection> fAimModelPlayerSnapMaxDist;
extern SettingT<INISettingCollection> fAimModelPlayerSnapCapsuleRadius;

// src: PC_PDB_2019 0x1408448d0
bool AimModelPlayerComponent::ActorTargetCollector::operator()(const ActorHandle& ahActor)
{
    typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorHandleInterface;
    NiPointer<Actor> spactor = {0};
    ActorHandleInterface::GetSmartPointer(ahActor, spactor);
    NiPointer<Actor> actor = spactor;
    if (!actor.m_pObject)
        return true;
    // Q14: TESObjectREFR::IsDead occupies primary virtual slot 192.
    typedef bool (*IsDeadFunction)(const TESObjectREFR*, bool);
    const IsDeadFunction* vtable = *reinterpret_cast<const IsDeadFunction* const*>(actor.m_pObject);
    if (vtable[192](actor.m_pObject, false))
        goto finished;

    {
        __m128 displacement = _mm_sub_ps(actor.m_pObject->data.Location, AimingPos);
        NiPoint3 delta = {
            displacement.m128_f32[0], displacement.m128_f32[1], displacement.m128_f32[2]
        };
        float rangeSquared = delta.Dot(delta);
        float maxRange = fAimModelPlayerSnapMaxDist.uValue.f;
        if (rangeSquared >= maxRange * maxRange)
            goto finished;
        if (delta.Dot(AimingDir) <= 0.0f)
            goto finished;
        NiPoint2 actorPosProj = {delta.Dot(AimPlaneBasisX), delta.Dot(AimPlaneBasisY)};
        float aimDeviation = fabsf(actorPosProj.x * ZProjPerp.x + actorPosProj.y * ZProjPerp.y);
        if (aimDeviation >= fAimModelPlayerSnapCapsuleRadius.uValue.f)
            goto finished;
        NiPoint2 closestPointProj = ZProjPerp;
        closestPointProj.x *= aimDeviation;
        closestPointProj.y *= aimDeviation;
        NiPoint2 closestSegment = closestPointProj;
        closestSegment -= actorPosProj;
        float height = actor.m_pObject->GetHeight();
        float along = closestSegment.x * ZProjUnit.x + closestSegment.y * ZProjUnit.y;
        float actorHeightProjected = height * fZScale;
        float radius = fZScale * fAimModelPlayerSnapCapsuleRadius.uValue.f;

        bool inside = false;
        if (along >= -radius) {
            if (along < 0.0f) {
                inside = actorPosProj.SqrLength() <= radius * radius;
            } else if (along <= actorHeightProjected) {
                inside = true;
            } else if (along > actorHeightProjected && along <= actorHeightProjected + radius) {
                // Q14: Keep both bounds on the upper cap.
                NiPoint2 shift = ZProjUnit;
                shift.x *= actorHeightProjected;
                shift.y *= actorHeightProjected;
                NiPoint2 actorHeightPosProj = actorPosProj;
                actorHeightPosProj.x += shift.x;
                actorHeightPosProj.y += shift.y;
                inside = actorHeightPosProj.SqrLength() <= radius * radius;
            }
        }
        if (!inside)
            goto finished;
        float worst = Actors.size >= 4 ?
            ((Actors.uiUnknown00 & 0x80000000u) ? Actors.ExtendedBuffer :
             Actors.pUnknown08)[Actors.size - 1].fAimDeviation : FLT_MAX;
        if (aimDeviation < worst && actor.m_pObject->GetHostileToActor(pPlayer_2)) {
            if (Actors.size >= 4)
                Actors.RemoveLast();
            ActorTarget target;
            target.spActor.m_pObject = actor.m_pObject;
            actor.m_pObject->IncRefCount();
            target.hCollisionQuery.uiUnknown00 = uint64_t(-1);
            target.fAimDeviation = aimDeviation;
            target.bOcclusionChecked = false;
            target.bOccluded = true;
            // Q14: Reuse the handle lookup result after acquiring the target reference.
            actor.m_pObject = spactor.m_pObject;
            target.spActor.m_pObject = actor.m_pObject;
            unsigned int index = FindFirstGreaterEqualSorted(Actors, target, ActorTargetDistComparator);
            if (index != unsigned(-1))
                Actors.Insert(index, target);
            if (target.spActor.m_pObject) {
                target.spActor.m_pObject->DecRefCount();
                actor.m_pObject = spactor.m_pObject;
            }
        }
    }
finished:
    actor.m_pObject->DecRefCount();
    return true;
}
