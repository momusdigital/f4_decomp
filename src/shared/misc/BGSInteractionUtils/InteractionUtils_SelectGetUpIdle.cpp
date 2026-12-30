// Q14: Use the release version of the inline rotation and vector functions.
#define NDEBUG
#include <float.h>
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSFixedString.h"
#include "BSIntrusiveRefCounted.h"
#include "BSTArray_inst.h"
#include "TESObjectREFR.h"
#include "NiPoint3.h"
#include "NiTransform.h"
#include "BSTSmartPointer_BSPathingCell_BSTSmartPointerIntrusiveRefCount.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <DirectXMath.h>
#include "shared/SubgraphIdentifier.h"
#include "SEX.h"
#include "types/BSPathingCell.h"
#include "types/BGSKeyword.h"
#include "types/TBO_InstanceData.h"
#include "types/TESRace.h"
#include "types/BSFurnitureMarker.h"
#include "shared/NiQuaternion.h"
extern float real_41c80000;
extern BSFixedString FixedStrings_strSyncFootLeftEvent;
extern BSFixedString FixedStrings_strSyncFootRightEvent;
namespace AnimationSystemUtils
{
class ClipGeneratorData;
class BoundAnimationData;
struct UtilsClipData
{
    ~UtilsClipData();
    const ClipGeneratorData *pClipData;
    const BoundAnimationData *pAnimData;
    float fPlaybackSpeed;
    float fMotionWeight;
    float fCurrentTime;
};
}
template <class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
  public:
    T *QBuffer() { return static_cast<T *>(this->data); }
    T &operator[](uint32_t uiIndex) { return QBuffer()[uiIndex]; }
    void Clear(bool abFreeMemory)
    {
        T *pBuf = QBuffer();
        if (pBuf)
        {
            BSTArrayBase &rBase = *this;
            uint32_t uiSize = rBase.size;
            for (uint32_t i = 0; i < uiSize; ++i)
            {
                pBuf[i].~T();
            }
            if (abFreeMemory)
            {
                this->Deallocate();
            }
            rBase.size = 0;
        }
    }
    inline ~BSScrapArray() { Clear(true); }
};
class TESIdleForm;
namespace InteractionUtils
{
struct InteractionData
{
    BSScrapArray<AnimationSystemUtils::UtilsClipData> ClipData;
    SubgraphIdentifier Identifier;
    const BSFixedString DynamicAnimationFilename;
    const TESIdleForm &rIdleToPlay;
};
}
class BGSAnimationSubGraphDataSingleton
{
  public:
    enum Role : int
    {
        FurnitureRole = 2
    }; // Our name for the furniture role.
};
static_assert(sizeof(AnimationSystemUtils::UtilsClipData) == 0x20, "clip stride");
static_assert(sizeof(BSScrapArray<AnimationSystemUtils::UtilsClipData>) == 0x20, "clip array size");
static_assert(sizeof(InteractionUtils::InteractionData) == 0x38, "interaction stride");
struct EVENT_COLLECT_FILTER
{
    explicit EVENT_COLLECT_FILTER(uint32_t flags);
    uint32_t AnimationFilter;
    bool bDefaultCheckConditions;
};
static_assert(sizeof(EVENT_COLLECT_FILTER) == 8, "event filter size");
// Our shorthand for the shared pointer specialization.
typedef BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> PathingCellPointer;
class TESWorldSpace;
class Pathing
{
  public:
    bool GetPathingCell(const NiPoint3 &point, TESObjectCELL *parentCell, TESWorldSpace *worldspace,
                        PathingCellPointer &output);
    bool FindClosestPointOnNavmesh(const PathingCellPointer &cell, const NiPoint3 &point, NiPoint3 &output);
};
// Our virtual views supply the missing keyword signature and reference slots.
// The dimension names and unknown slot names are ours.
class KeywordQuery
{
  public:
    virtual ~KeywordQuery();
    virtual bool HasKeyword(const BGSKeyword *apKeyword, const TBO_InstanceData *apData) const;
};
class ReferenceBounds : public TESObjectREFR
{
  public:
    virtual void UnknownSlot74();
    virtual void UnknownSlot75();
    virtual void UnknownSlot76();
    virtual void UnknownSlot77();
    virtual void UnknownSlot78();
    virtual void UnknownSlot79();
    virtual void UnknownSlot80();
    virtual void UnknownSlot81();
    virtual void UnknownSlot82();
    virtual void UnknownSlot83();
    virtual void UnknownSlot84();
    virtual void UnknownSlot85();
    virtual void UnknownSlot86();
    virtual void UnknownSlot87();
    virtual void UnknownSlot88();
    virtual void UnknownSlot89();
    virtual void UnknownSlot90();
    virtual void UnknownSlot91();
    virtual void UnknownSlot92();
    virtual void UnknownSlot93();
    virtual void UnknownSlot94();
    virtual void UnknownSlot95();
    virtual void UnknownSlot96();
    virtual void UnknownSlot97();
    virtual void UnknownSlot98();
    virtual void UnknownSlot99();
    virtual void UnknownSlot100();
    virtual void UnknownSlot101();
    virtual void UnknownSlot102();
    virtual float GetActorWidthOrRefDiameter() const;
    virtual float GetActorHeightOrRefBound() const;
};
extern Pathing *BSTSingletonSDMBase_pinstanceS_Pathing;
extern BGSKeyword *FurnitureAllowExitThroughGeometryDO_SC_pForm;
bool TESObjectREFR_IsFurniture(const TESObjectREFR *ref); // TESObjectREFR::IsFurniture
class TESFurniture
{
  public:
    static bool IsFirstOnly(const TESObjectREFR &reference);
};
namespace InteractionUtils
{
bool CollectInteractionData(const TESRace &race, SEX sex, bool firstOnly,
                            BGSAnimationSubGraphDataSingleton::Role role, uint32_t flags,
                            const TESObjectREFR *interactingRef, const TESObjectREFR &interactionRef,
                            const EVENT_COLLECT_FILTER *filter, BSScrapArray<InteractionData> &exitData);
}
namespace AnimationSystemUtils
{
bool GetEventTimeFromClipData(const BSScrapArray<UtilsClipData> &ClipData, const BSFixedString &name, float &time,
                              bool relativeToCurrent);
bool GetAnimationEndpoint(float scale, const BSScrapArray<UtilsClipData> &ClipData, NiPoint3 &endPoint,
                          NiPoint3 &endRotation, float &fendTime, NiPoint3 &startVelocity, NiPoint3 &endVelocity,
                          NiPoint3 &startRotationSpeed, NiPoint3 &endRotationSpeed);
}
float TESObjectREFR_GetScale(const TESObjectREFR *ref); // TESObjectREFR::GetScale
static_assert(sizeof(NiQuaternion) == 0x10, "quaternion");
TESWorldSpace *TESObjectREFR_GetWorldSpace(TESObjectREFR *ref); // TESObjectREFR::GetWorldspace
namespace InteractionUtils
{
bool SphereCast(const NiPoint3 &start, const NiPoint3 &end, bool checkFlag, const TESObjectREFR &interactionRef,
                float width, float height, bool filterFlag, TESObjectREFR **hitReference, bool finalFlag);
}

// Q14: Our IdleTransform adds unit scale construction to the shared layout.
// Construct each result after the rotation and before the packed translation.
struct IdleTransform : NiTransform
{
    IdleTransform() { m_fScale = 1.0f; }
    IdleTransform operator*(const IdleTransform &xform) const;
};

// Q14: Use the vector functions and our ColumnParts groups. Stage four outputs.
// Load origin, left X and Y, right X and Y, then left Z.
inline IdleTransform IdleTransform::operator*(const IdleTransform &xform) const
{
    using namespace DirectX;
    struct ColumnParts
    {
        XMVECTOR x, y, z;
    };
    struct
    {
        XMVECTOR r0, r1, r2, t;
    } tmp;
    const XMVECTOR origin = _mm_load_ps(&m_Translate.x);
    const XMVECTOR r0 = _mm_load_ps(m_Rotate.m_pEntry[0].m_pt);
    const XMVECTOR r1 = _mm_load_ps(m_Rotate.m_pEntry[1].m_pt);
    const XMVECTOR x0 = _mm_load_ps(xform.m_Rotate.m_pEntry[0].m_pt);
    const XMVECTOR x1 = _mm_load_ps(xform.m_Rotate.m_pEntry[1].m_pt);
    const XMVECTOR r2 = _mm_load_ps(m_Rotate.m_pEntry[2].m_pt);
    {
        ColumnParts parts;
        // Q14: For columns zero and one, multiply X first and add Z last.
        parts.x = XMVectorMultiply(XMVectorSplatX(x0), r0);
        parts.y = XMVectorSplatY(x0);
        parts.z = XMVectorSplatZ(x0);
        tmp.r0 = XMVectorAdd(XMVectorAdd(XMVectorMultiply(parts.y, r1), parts.x), XMVectorMultiply(parts.z, r2));
    }
    {
        ColumnParts parts;
        parts.x = XMVectorMultiply(XMVectorSplatX(x1), r0);
        parts.y = XMVectorSplatY(x1);
        parts.z = XMVectorSplatZ(x1);
        // Q14: Stage the third input in its output slot before finishing the second column.
        tmp.r2 = _mm_load_ps(xform.m_Rotate.m_pEntry[2].m_pt);
        tmp.r1 = XMVectorAdd(XMVectorAdd(XMVectorMultiply(parts.y, r1), parts.x), XMVectorMultiply(parts.z, r2));
    }
    {
        ColumnParts parts;
        // Q14: Splat all three components of column two before multiplying X.
        parts.x = XMVectorSplatX(tmp.r2);
        parts.y = XMVectorSplatY(tmp.r2);
        parts.z = XMVectorSplatZ(tmp.r2);
        tmp.r2 = XMVectorAdd(XMVectorAdd(XMVectorMultiply(parts.y, r1), XMVectorMultiply(parts.x, r0)),
                             XMVectorMultiply(parts.z, r2));
    }
    IdleTransform result;

    const XMVECTOR t = _mm_load_ps(&xform.m_Translate.x);
    const XMVECTOR w = _mm_and_ps(t, DirectX::g_XMMaskW.v);
    // Q14: Name the X product and accumulate Y plus X before Z.
    const XMVECTOR dx = XMVectorMultiply(r0, XMVectorSplatX(t));
    XMVECTOR v = XMVectorAdd(XMVectorAdd(XMVectorMultiply(r1, XMVectorSplatY(t)), dx),
                             XMVectorMultiply(r2, XMVectorSplatZ(t)));
    v = _mm_or_ps(w, _mm_and_ps(v, DirectX::g_XMMask3.v));
    tmp.t = XMVectorAdd(XMVectorMultiply(v, XMVectorSplatW(origin)), _mm_and_ps(origin, DirectX::g_XMMask3.v));
    // Q14: Store translation first, then columns two, zero and one.
    _mm_store_ps(&result.m_Translate.x, tmp.t);
    _mm_store_ps(result.m_Rotate.m_pEntry[2].m_pt, tmp.r2);
    _mm_store_ps(result.m_Rotate.m_pEntry[0].m_pt, tmp.r0);
    _mm_store_ps(result.m_Rotate.m_pEntry[1].m_pt, tmp.r1);
    return result;
}

// Q14: Our StoreZRotation takes the temporary by reference and uses the shared Z axis directly.
static inline void StoreZRotation(NiMatrix3 &rotation, const DirectX::XMMATRIX &m)
{
    _mm_store_ps(rotation.m_pEntry[0].m_pt, m.r[0]);
    _mm_store_ps(rotation.m_pEntry[1].m_pt, m.r[1]);
    _mm_store_ps(rotation.m_pEntry[2].m_pt, DirectX::g_XMIdentityR2.v);
}
inline void NiMatrix3::MakeZRotation(float fAngle)
{
    StoreZRotation(*this, DirectX::XMMatrixRotationZ(-fAngle));
}

namespace InteractionUtils
{
// Local names outside the symbol list are ours.
// src: PC_PDB_2019 0x14019a8e0
const TESIdleForm *SelectGetUpIdle(TESObjectREFR &arInteractingRef, const TESRace &arInteractingRace,
                                   SEX aInteractingSex, bool abForPlayer, TESObjectREFR &arInteractionRef,
                                   const BSFurnitureMarker &arMarker)
{
    // Q14: Initialize the unmarked choice before the furniture test and the event choice after composition.
    const TESIdleForm *unmarkedIdle = 0;
    const TESBoundObject *furniture =
        TESObjectREFR_IsFurniture(&arInteractionRef) ? arInteractionRef.data.pObjectReference : 0;
    BSScrapArray<InteractionData> exitData;
    exitData.InitialReserve(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(&exitData), 9,
                            sizeof(InteractionUtils::InteractionData));
    EVENT_COLLECT_FILTER filter(arMarker.AllowedAnimations);
    CollectInteractionData(arInteractingRace, aInteractingSex,
                           abForPlayer && furniture && TESFurniture::IsFirstOnly(arInteractionRef),
                           BGSAnimationSubGraphDataSingleton::FurnitureRole, 0x8b, &arInteractingRef,
                           arInteractionRef, &filter, exitData);

    // Q14: Set rotation first for furniture and position first for the marker.
    // Assign scale after both components even with the unit scale constructor.
    IdleTransform furnXForm;
    furnXForm.m_Rotate.MakeZRotation(arInteractionRef.data.Angle.z);
    furnXForm.m_Translate = arInteractionRef.data.Location;
    furnXForm.m_fScale = 1.0f;
    IdleTransform markerXForm;
    markerXForm.m_Translate = arMarker.Position;
    markerXForm.m_Rotate.MakeZRotation(arMarker.Heading);
    markerXForm.m_fScale = 1.0f;
    const IdleTransform startPointXForm = furnXForm * markerXForm;
    // Q14: Bind the cast endpoints by reference.
    const NiPoint3 &castStart = startPointXForm.m_Translate;
    const TESIdleForm *eventIdle = 0;
    bool found = false;
    float bestEventDistSq = FLT_MAX;
    float bestUnmarkedDistSq = FLT_MAX;

    for (uint32_t index = 0; index < exitData.size && !found; ++index)
    {
        float funused = 0.0f;
        const bool hasEvent = AnimationSystemUtils::GetEventTimeFromClipData(exitData[index].ClipData,
                                                                             FixedStrings_strSyncFootLeftEvent, funused, false) ||
                              AnimationSystemUtils::GetEventTimeFromClipData(exitData[index].ClipData,
                                                                             FixedStrings_strSyncFootRightEvent, funused, false);
        NiPoint3 endPoint(NiPoint3::ZERO);
        NiPoint3 endRotation(NiPoint3::ZERO);
        NiPoint3 startVelocity(NiPoint3::ZERO);
        NiPoint3 endVelocity(NiPoint3::ZERO);
        NiPoint3 startRotationSpeed(NiPoint3::ZERO);
        NiPoint3 endRotationSpeed(NiPoint3::ZERO);
        float fendTime = 0.0f;
        // Q14: Read scale before indexing the clip array again.
        float scale = TESObjectREFR_GetScale(&arInteractingRef);
        bool gotEnd = AnimationSystemUtils::GetAnimationEndpoint(scale, exitData[index].ClipData, endPoint,
                                                                 endRotation, fendTime, startVelocity, endVelocity,
                                                                 startRotationSpeed, endRotationSpeed);
        if (gotEnd)
        {
            IdleTransform idleXForm;
            idleXForm.m_Translate = endPoint;
            NiQuaternion quat;
            quat.FromEulerAnglesXYZ(endRotation.x, endRotation.y, endRotation.z);
            quat.ToRotation(idleXForm.m_Rotate);
            // Q14: The idle scale is written both at construction and after ToRotation.
            idleXForm.m_fScale = 1.0f;
            const IdleTransform finalXForm = startPointXForm * idleXForm;
            NiPoint3 vnavMeshPoint(NiPoint3::ZERO);
            // Our CellGuard releases the reference held by the data-only specialization.
            struct CellGuard
            {
                PathingCellPointer cell;
                CellGuard() { cell.pPtr = 0; }
                ~CellGuard()
                {
                    BSPathingCell *const p = cell.pPtr;
                    if (p && p->DecRef() == 0)
                        delete p;
                }
            } spcell;
            const NiPoint3 &endpoint = finalXForm.m_Translate;
            // Q14: Cache the cell and pathing service before the world query.
            TESObjectCELL *parentCell = arInteractingRef.pParentCell;
            Pathing *pathing = BSTSingletonSDMBase_pinstanceS_Pathing;
            float distSq = FLT_MAX;
            if (pathing->GetPathingCell(endpoint, parentCell, TESObjectREFR_GetWorldSpace(&arInteractingRef), spcell.cell) &&
                BSTSingletonSDMBase_pinstanceS_Pathing->FindClosestPointOnNavmesh(spcell.cell, endpoint, vnavMeshPoint))
            {
                const float dx = endpoint.x - vnavMeshPoint.x;
                const float dy = endpoint.y - vnavMeshPoint.y;
                // Q14: Accumulate the squared Y distance first.
                distSq = dy * dy + dx * dx;
            }
            // Q14: Bind the keyword base before using our virtual views.
            const IKeywordFormBase &keywordForm = arInteractionRef;
            const ReferenceBounds &bounds =
                static_cast<const ReferenceBounds &>(arInteractingRef);
            if (reinterpret_cast<const KeywordQuery &>(keywordForm).HasKeyword(FurnitureAllowExitThroughGeometryDO_SC_pForm, 0) ||
                !SphereCast(castStart, endpoint, false, arInteractionRef, bounds.GetActorWidthOrRefDiameter(),
                            bounds.GetActorHeightOrRefBound(), false, 0, false))
            {
                if (!hasEvent)
                {
                    if (distSq < real_41c80000)
                    {
                        unmarkedIdle = &exitData[index].rIdleToPlay;
                        found = true;
                    }
                    else if (distSq < bestUnmarkedDistSq || unmarkedIdle == 0)
                    {
                        bestUnmarkedDistSq = distSq;
                        unmarkedIdle = &exitData[index].rIdleToPlay;
                    }
                }
                else
                {
                    if (distSq < bestEventDistSq || eventIdle == 0)
                    {
                        bestEventDistSq = distSq;
                        eventIdle = &exitData[index].rIdleToPlay;
                    }
                }
            }
        }
    }
    // Q14: Keep separate returns for a close exit and a shorter unmarked distance.
    if (found)
        return unmarkedIdle;
    if (bestUnmarkedDistSq < bestEventDistSq)
        return unmarkedIdle;
    if (bestUnmarkedDistSq != FLT_MAX || bestEventDistSq != FLT_MAX)
        return eventIdle;
    return unmarkedIdle ? unmarkedIdle : eventIdle;
}
}
