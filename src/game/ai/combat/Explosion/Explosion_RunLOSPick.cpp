#include "f4_common.h"
#include "NiMatrix3.h"
#include "hkPlanarPrelude.h"
#include "Actor.h"
#include "TESObjectREFR.h"
#include "NiPoint3A.h"
#include "BSPointerHandle.h"
#include <math.h>
#include "NiTransform.h"
#include "NiObjectNET.h"

class NiAVObject;
class Explosion;
class TESObjectCELL;
class bhkWorld;
class hknpBSWorld;
class bhkCharacterController;
class bhkNPCollisionObject;
struct hknpRayCastQueryResult;

// The world bound of a 3D object: its centre and radius.
class NiNode;

struct NiBound { NiPoint3 m_kCenter; int m_iRadiusAsInt; };


class NiAVObject : public NiObjectNET
{
public:
    NiNode* m_pkParent;           // 0x28
    NiTransform m_kLocal;         // 0x30
    NiTransform m_kWorld;         // 0x70
    NiBound m_kWorldBound;        // 0xb0
};

// TESObjectREFR's own vtable slots (??_7TESObjectREFR@@6BTESForm@@@): TESForm's end at 0x250.
class TESObjectREFRVirtuals : public TESObjectREFR
{
public:
    virtual void UnknownVirtual250(); virtual void UnknownVirtual258(); virtual void UnknownVirtual260();
    virtual void UnknownVirtual268(); virtual void UnknownVirtual270(); virtual void UnknownVirtual278();
    virtual void UnknownVirtual280(); virtual void UnknownVirtual288(); virtual void UnknownVirtual290();
    virtual void UnknownVirtual298(); virtual void UnknownVirtual2A0(); virtual void UnknownVirtual2A8();
    virtual void UnknownVirtual2B0(); virtual void UnknownVirtual2B8(); virtual void UnknownVirtual2C0();
    virtual void UnknownVirtual2C8(); virtual void UnknownVirtual2D0(); virtual void UnknownVirtual2D8();
    virtual void UnknownVirtual2E0(); virtual void UnknownVirtual2E8(); virtual void UnknownVirtual2F0();
    virtual void UnknownVirtual2F8(); virtual void UnknownVirtual300(); virtual void UnknownVirtual308();
    virtual void UnknownVirtual310(); virtual void UnknownVirtual318(); virtual void UnknownVirtual320();
    virtual void UnknownVirtual328(); virtual void UnknownVirtual330(); virtual void UnknownVirtual338();
    virtual void UnknownVirtual340(); virtual void UnknownVirtual348(); virtual void UnknownVirtual350();
    virtual void UnknownVirtual358(); virtual void UnknownVirtual360(); virtual void UnknownVirtual368();
    virtual void UnknownVirtual370(); virtual void UnknownVirtual378(); virtual void UnknownVirtual380();
    virtual void UnknownVirtual388(); virtual void UnknownVirtual390(); virtual void UnknownVirtual398();
    virtual void UnknownVirtual3A0(); virtual void UnknownVirtual3A8(); virtual void UnknownVirtual3B0();
    virtual void UnknownVirtual3B8(); virtual void UnknownVirtual3C0(); virtual void UnknownVirtual3C8();
    virtual void UnknownVirtual3D0(); virtual void UnknownVirtual3D8(); virtual void UnknownVirtual3E0();
    virtual void UnknownVirtual3E8(); virtual void UnknownVirtual3F0(); virtual void UnknownVirtual3F8();
    virtual void UnknownVirtual400(); virtual void UnknownVirtual408(); virtual void UnknownVirtual410();
    virtual void UnknownVirtual418(); virtual void UnknownVirtual420(); virtual void UnknownVirtual428();
    virtual void UnknownVirtual430(); virtual void UnknownVirtual438(); virtual void UnknownVirtual440();
    virtual void UnknownVirtual448(); virtual void UnknownVirtual450();
    virtual NiAVObject* Get3D() const;                   // 0x460
    virtual NiAVObject* Get3D(bool abFirstPerson) const;  // 0x458
};

class CFilter
{
public:
    unsigned short GetSystemGroup() const { return static_cast<unsigned short>(uiFilter >> 16); }
    unsigned int uiFilter;
};

class bhkNPCollisionObject
{
public:
    CFilter GetCollisionFilterInfo() const;
    bool GetAabb(hkAabb& arAabb) const;
};

class TESObjectCELL
{
public:
    bhkWorld* GetHavokWorld();
};

class bhkPickData;

class bhkWorld
{
public:
    bool PickObject(bhkPickData& arPickData);
    uint64_t uiUnknown00;
    uint64_t uiUnknown08;
    uint64_t uiUnknown10;
    uint64_t uiUnknown18;
    uint64_t uiUnknown20;
    uint64_t uiUnknown28;
    uint64_t uiUnknown30;
    uint64_t uiUnknown38;
    uint64_t uiUnknown40;
    uint64_t uiUnknown48;
    uint64_t uiUnknown50;
    uint64_t uiUnknown58;
    hknpBSWorld* pWorld;   // 0x60
};

struct hknpRayCastQueryResult
{
    hkVector4f m_position;   // 0x00
    hkVector4f m_normal;     // 0x10
    hkVector4f m_fraction;   // 0x20
    hkVector4f m_hitBody;    // 0x30
    hkVector4f m_queryBody;  // 0x40
    hkVector4f m_userData;   // 0x50
};

class hknpCollisionQueryCollector : public hkBaseObject
{
public:
    virtual void reset();
    virtual void addHit(const hknpRayCastQueryResult& arResult);
    virtual bool hasHit() const;
    virtual int getNumHits() const;
    int m_hints;                         // 0x08
    hkVector4f m_earlyOutHitFraction;    // 0x10
};

class hknpClosestHitCollector : public hknpCollisionQueryCollector
{
public:
    hknpRayCastQueryResult m_closestHit;   // 0x20
    bool m_hasHit;                         // 0x80
};

class ExplosionClosestHitCollector : public hknpClosestHitCollector
{
public:
    ExplosionClosestHitCollector(const Explosion* apExplosion, const hknpBSWorld& arWorld);
    const Explosion* pExplosion;   // 0x88
    const hknpBSWorld* pWorld;     // 0x90
    hkVector4f vUnknownA0;         // 0xa0
};

class bhkPickData
{
public:
    bhkPickData(CFilter aFilter, const NiPoint3A& arStart, const NiPoint3A& arEnd);
    ~bhkPickData() { if (spResult) spResult->removeReference(); }
    float GetHitFraction(const hknpRayCastQueryResult& arResult) const;
    NiAVObject* GetNiAVObject(const hknpRayCastQueryResult& arResult) const;

    hkVector4f vStart;                            // 0x00
    hkVector4f vEnd;                              // 0x10
    hkVector4f vUnknown20;                        // 0x20
    hkVector4f vUnknown30;                        // 0x30
    hkVector4f vUnknown40;                        // 0x40
    hkVector4f vUnknown50;                        // 0x50
    hkVector4f vUnknown60;                        // 0x60
    hkVector4f vUnknown70;                        // 0x70
    hkVector4f vUnknown80;                        // 0x80
    hkVector4f vUnknown90;                        // 0x90
    hkVector4f vUnknownA0;                        // 0xa0
    hkVector4f vUnknownB0;                        // 0xb0
    hkReferencedObject* spResult;                 // 0xc0
    uint64_t uiPickFlags;                         // 0xc8
    hknpCollisionQueryCollector* pCollector;      // 0xd0
    int eCollectorType;                           // 0xd8
};

class Explosion : public TESObjectREFR
{
public:
    static bool RunLOSPick(const Explosion* apExplosion, const NiPoint3A& aLocation, TESObjectREFR* apTarget,
                           const NiPoint3A& arTargetLocation, const NiPoint3A& arImpactNormal,
                           BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >);
};

extern TESObjectREFR* TESObjectREFR_pPlayerRefr;   // the player reference
extern float fExplosionLOSBufferDistance_uValue_str;   // 24.0f: how far the ray starts out along the impact normal
extern float fExplosionLOSBuffer_uValue_str;   // 3.0f: hits nearer than this along the ray only count on a downward normal
extern __m128 vHk2BSScaleSC_Explosion;   // vHk2BSScaleSC: Havok to game units

bhkNPCollisionObject* AIProcess_GetPoseBound(AIProcess* apProcess);                 // AIProcess::GetPoseBound
bhkCharacterController* Actor_GetCharController(const Actor* apActor);   // Actor::GetCharController
TESObjectREFR* TESObjectREFR_FindReferenceFor3D(NiAVObject* apObject);        // TESObjectREFR::FindReferenceFor3D

// The game's NiPoint3A is 16-byte aligned and its arithmetic works on all four lanes at once.
static inline __m128 Quad(const NiPoint3A& arPoint) { return _mm_load_ps(&arPoint.x); }
static inline void SetQuad(NiPoint3A& arPoint, __m128 aQuad) { _mm_store_ps(&arPoint.x, aQuad); }

// The actor's current AI process (inline accessor).
inline AIProcess* GetCurrentProcess(const Actor* apActor) { return apActor->pCurrentProcess; }

// src: PC_PDB_2019 0x140faf550
bool Explosion::RunLOSPick(const Explosion* apExplosion, const NiPoint3A& aLocation, TESObjectREFR* apTarget,
                           const NiPoint3A& arTargetLocation, const NiPoint3A& arImpactNormal,
                           BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >)
{
    __m128 vLocation = Quad(aLocation);
    if (apTarget)
    {
        bool bIsPlayer = apTarget == TESObjectREFR_pPlayerRefr;
        NiAVObject* p3D = static_cast<TESObjectREFRVirtuals*>(apTarget)->Get3D(!bIsPlayer);
        if (p3D && p3D->m_kWorldBound.m_iRadiusAsInt != 0)
        {
            TESObjectCELL* pCell = apTarget->pParentCell;
            bhkWorld* pWorld = pCell ? pCell->GetHavokWorld() : 0;
            if (!pWorld)
                return false;
            __declspec(align(16)) NiPoint3A actorCenter;
            actorCenter.x = p3D->m_kWorldBound.m_kCenter.x;
            actorCenter.y = p3D->m_kWorldBound.m_kCenter.y;
            actorCenter.z = p3D->m_kWorldBound.m_kCenter.z;
            Actor* pActor = apTarget->cFormType == 0x41 ? static_cast<Actor*>(apTarget) : 0;
            AIProcess* pProcess = pActor ? GetCurrentProcess(pActor) : 0;
            if (pProcess && AIProcess_GetPoseBound(pProcess) != 0)
            {
                hkAabb aabb;
                aabb.setEmpty();
                AIProcess_GetPoseBound(pProcess)->GetAabb(aabb);
                if (aabb.isValid())
                {
                    hkVector4f vCenter;
                    aabb.getCenter(vCenter);
                    SetQuad(actorCenter, _mm_mul_ps(vCenter.m_quad, vHk2BSScaleSC_Explosion));
                }
            }

            __m128 vTargetLocation = _mm_add_ps(Quad(arTargetLocation), Quad(actorCenter));
            __declspec(align(16)) NiPoint3A targetLocation;
            SetQuad(targetLocation, vTargetLocation);
            __m128 vToTarget = _mm_sub_ps(vTargetLocation, Quad(apTarget->data.Location));
            __declspec(align(16)) NiPoint3A location;
            SetQuad(location, vToTarget);

            CFilter filter;
            filter.uiFilter = 6 << 16;
            if (pActor && Actor_GetCharController(pActor))
                filter.uiFilter = reinterpret_cast<bhkNPCollisionObject*>(Actor_GetCharController(pActor))->GetCollisionFilterInfo().GetSystemGroup() << 16;

            __m128 vOffset = _mm_mul_ps(Quad(arImpactNormal), _mm_set1_ps(fExplosionLOSBufferDistance_uValue_str));
            __declspec(align(16)) NiPoint3A offset;
            SetQuad(offset, vOffset);
            __m128 vStart = _mm_add_ps(vOffset, vLocation);
            __declspec(align(16)) NiPoint3A start;
            SetQuad(start, vStart);
            __declspec(align(16)) NiPoint3A length;
            SetQuad(length, _mm_sub_ps(vToTarget, vStart));
            bhkPickData pd(filter, start, location);
            ExplosionClosestHitCollector collector(apExplosion, *pWorld->pWorld);
            hknpCollisionQueryCollector* pCollector = &collector;
            pd.pCollector = pCollector;
            pd.eCollectorType = 1;
            pd.uiPickFlags = 0x20026216;
            pWorld->PickObject(pd);

            bool bClear = true;
            for (int i = 0; bClear && i < (pCollector->hasHit() == true ? 1 : 0); ++i)
            {
                const hknpRayCastQueryResult& hit = (&collector.m_closestHit)[i];
                __declspec(align(16)) NiPoint3A hitOffset;
                SetQuad(hitOffset, _mm_mul_ps(_mm_set1_ps(pd.GetHitFraction(hit)), Quad(length)));
                if (arImpactNormal.z >= -0.98
                    || sqrtf(hitOffset.x * hitOffset.x + hitOffset.y * hitOffset.y + hitOffset.z * hitOffset.z) >= fExplosionLOSBuffer_uValue_str)
                {
                    TESObjectREFR* pRef = TESObjectREFR_FindReferenceFor3D(pd.GetNiAVObject(hit));
                    if (pRef)
                        pRef->IncRefCount();
                    bClear = pRef == apTarget;
                    if (pRef)
                        pRef->DecRefCount();
                }
            }
            return bClear;
        }
    }
    return false;
}
