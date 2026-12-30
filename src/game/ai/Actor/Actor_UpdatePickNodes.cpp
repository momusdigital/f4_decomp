#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#include "BSIntrusiveRefCounted.h"
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "hkcdRay.h"
#include "havok_base.h"
#include "Actor.h"
#include "BSExtraData.h"
#include "NiTransform.h"
#include "BSFixedString.h"
#include "BSTArray_inst.h"
#include <stdlib.h>
#include <math.h>
#include "NiPointer.h"
#include "stddef.h"
#include "shared/CFilter.h"
#include "types/BaseExtraList.h"
#include "types/BSAnimationGraphManager.h"
#include "types/bhkNPCollisionObject.h"

class hknpCollisionFilter;
struct hknpQueryFilterData {
    hkHandle<unsigned short, 0xffff, struct MaterialTag> m_materialId;
    hkPadSpu<unsigned> m_collisionFilterInfo;
    hkPadSpu<hkUlong> m_userData;
    hknpQueryFilterData()
        : m_materialId(hkHandle<unsigned short, 0xffff, struct MaterialTag>::invalid()), m_collisionFilterInfo(0),
          m_userData(0) {}
};
struct hknpCollisionQuery {
    hkPadSpu<hknpCollisionFilter *> m_filter;
    hknpQueryFilterData m_filterData;
    hkUint8 m_levelOfDetail;
    hknpCollisionQuery() {
        m_filter = 0;
        m_levelOfDetail = 0;
    }
};
struct hknpCollisionResult {
    struct BodyInfo {
        hkHandle<unsigned, 0x7fffffff, struct BodyTag> m_bodyId;
        hkHandle<unsigned short, 0xffff, struct MaterialTag> m_shapeMaterialId;
        hkPadSpu<unsigned> m_shapeKey;
        hkPadSpu<unsigned> m_shapeCollisionFilterInfo;
        hkPadSpu<hkUlong> m_shapeUserData;
        void reset() {
            m_bodyId = m_bodyId.invalid();
            m_shapeKey = ~0u;
            m_shapeMaterialId = m_shapeMaterialId.invalid();
            m_shapeCollisionFilterInfo = 0;
            m_shapeUserData = 0;
        }
    };
    hkVector4f m_position;
    hkVector4f m_normal;
    float m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    unsigned m_queryType;
    unsigned m_hitResult;
    hknpCollisionResult() { reset(); }
    void reset() {
        m_queryType = 0;
        m_hitResult = 0;
        m_position.setZero();
        m_normal.setZero();
        m_fraction = 3.40282e38f;
        m_queryBodyInfo.reset();
        m_hitBodyInfo.reset();
    }
};
struct hknpRayCastQueryResult : hknpCollisionResult {};
struct hknpRayCastQuery : hknpCollisionQuery {
    hkcdRay m_ray;
    unsigned m_flags;
    hknpRayCastQuery() : m_flags(0) {}
};
class hknpBSWorld : public hkReferencedObject {};
class hknpCollisionQueryCollector;

struct CFilterBits {
    unsigned uiLayer : 16;
    unsigned uiSystemGroup : 16;
};

extern const NiMatrix3 NiMatrix3_IDENTITY;

inline NiPoint3 operator*(const NiPoint3 &p, const NiMatrix3 &m) {
    return NiPoint3(p.x * m.m_pEntry[0].m_pt[0] + p.y * m.m_pEntry[1].m_pt[0] + p.z * m.m_pEntry[2].m_pt[0],
                    p.x * m.m_pEntry[0].m_pt[1] + p.y * m.m_pEntry[1].m_pt[1] + p.z * m.m_pEntry[2].m_pt[1],
                    p.x * m.m_pEntry[0].m_pt[2] + p.y * m.m_pEntry[1].m_pt[2] + p.z * m.m_pEntry[2].m_pt[2]);
}

class NiNode;
class NiAVObject {
  public:
    virtual ~NiAVObject();
    virtual void DeleteThis();
    virtual void *GetRTTI() const;
    virtual NiNode *IsNode();
    virtual NiNode *IsFadeNode();
    NiNode *GetAsFadeNode() { return IsFadeNode(); }

    // On Windows Clang reserves the first 16 bytes before these fields.
    // The unused reference count already fits in that prefix.
    unsigned uiRefCount;
    BSFixedString name;
    void *pad18[3];
    NiTransform local;
    NiTransform world;
};
class NiNode : public NiAVObject {
  public:
    char pad0b0[0x70];
    void *childrenVtbl;
    NiAVObject **pChildren;
    unsigned short usCapacity;
    unsigned short usSize;
    NiAVObject *GetAt(unsigned int i) const { return usSize > i ? pChildren[i] : 0; }
};

static_assert(offsetof(NiAVObject, name) == 0x10, "node name");
static_assert(offsetof(NiAVObject, world) == 0x70, "world transform");
static_assert(offsetof(NiNode, pChildren) == 0x128, "children");
static_assert(offsetof(NiNode, usSize) == 0x132, "child count");

extern float fBS2HkScaleSC_Actor;

class bhkCharacterController : public bhkNPCollisionObject {};
class bhkWorld;


extern BSExtraData *BaseExtraList_GetExtraData(BaseExtraList const *self, unsigned char acType);
extern NiPoint3 const &Actor_GetLocationOnActor(Actor const *self);
extern bhkCharacterController *AIProcess_GetCharController(AIProcess *self);
extern bhkWorld *TESObjectCELL_GetbhkWorld(TESObjectCELL const *self);

extern void BSUtilities_GetRotationZToVectorTranspose(NiPoint3A const &apVector, NiMatrix3 &arResult);
extern int BSsprintf_char_uint64(char *apDest, unsigned __int64 auiSize, char const *apFormat, ...);

class BSAutoReadLock {
  public:
    BSAutoReadLock(BSReadWriteLock *apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock() {
        if (pLock)
            pLock->UnlockRead();
    }
    BSReadWriteLock *pLock;
};

template <class T> class PickNodeArray : public BSTArray<T, BSTArrayHeapAllocator> {
  public:
    struct BSTArrayIteratorBase {
        ~BSTArrayIteratorBase() {}
    };
    struct iterator : BSTArrayIteratorBase {
        T *cur;
        iterator(T *ptr) : cur(ptr) {}
        bool operator!=(const iterator &rhs) const { return cur != rhs.cur; }
        iterator &operator++() {
            ++cur;
            return *this;
        }
        T &operator*() const { return *cur; }
    };
    iterator begin() {
        T *first = 0;
        if (size)
            first = static_cast<T *>(data);
        return iterator(first);
    }
    iterator end() {
        T *last;
        if (!size)
            last = 0;
        else
            last = static_cast<T *>(data) + size;
        return iterator(last);
    }
    T &operator[](unsigned i) { return static_cast<T *>(data)[i]; }
};

class ExtraPickNodes : public BSExtraData {
  public:
    PickNodeArray<NiAVObject *> nodes;
    PickNodeArray<bool> hitTypes;
    PickNodeArray<float> hitFractions;
    PickNodeArray<float> lengths;
};

class ExtraDataList {
  public:
    unsigned __int64 uiRefCount;
    BaseExtraList baseList;
    BSReadWriteLock lock;
    BSExtraData *GetByType(unsigned char acType) {
        BSAutoReadLock locker(&lock);
        return BaseExtraList_GetExtraData(&baseList, acType);
    }
};

struct SetSubGraphFloatVariableFunctor {
    BSFixedString name;
    float value;
    bool flag;
    SetSubGraphFloatVariableFunctor(const BSFixedString &arName, float afValue)
        : name(arName), value(afValue), flag(true) {}
};
// The call passes the graph manager and the address of the float functor.
extern void BSAnimationGraphManager_ForEachSubGraphManager_Actor(BSAnimationGraphManager *self, SetSubGraphFloatVariableFunctor &arFunctor);

struct PickNodeTransformFunctor {
    const NiPoint3 *pPoint;
    const NiMatrix3 *pRotation;
};
extern void NiNode_ForEachChild_lambda_16f6f5d8(NiNode *apNode, PickNodeTransformFunctor &arFunctor);

// Slot four returns a success flag and writes the graph manager through its second argument.
struct GraphHolderTable {
    void (*otherMethods[4])();
    bool (*GetAnimationGraphManagerImpl)(const IAnimationGraphManagerHolder *, BSAnimationGraphManager *&);
};
static inline bool GetAnimationGraphManager(const IAnimationGraphManagerHolder *holder,
                                            BSAnimationGraphManager *&manager) {
    const GraphHolderTable *methods = *reinterpret_cast<const GraphHolderTable *const *>(holder);
    auto &getManager = methods->GetAnimationGraphManagerImpl;
    return getManager(holder, manager);
}

struct LOADED_REF_DATA {
    char pad00[0x20];
    unsigned short usFlags;
    unsigned char GetPickFlags() const { return static_cast<unsigned char>(usFlags >> 12); }
};

extern float TESObjectREFR_GetDistanceSqFromPoint(TESObjectREFR const *self, const NiPoint3 &aPt);

extern float fFXPickMaxDistance_uValue_str;

extern Actor *pPlayer_2;
extern BSFixedString FXPickBoneBaseName;
extern BSFixedString FXPickBoneVariableName;
extern BSFixedString FXPickBoneVariableType;

static inline bhkCharacterController *GetCharController(Actor *actor) {
    return actor->pCurrentProcess ? AIProcess_GetCharController(actor->pCurrentProcess) : 0;
}

struct __declspec(align(16)) AlignedPoint {
    NiPoint3 point;
    float w;
    AlignedPoint(const NiPoint3 &pt) : point(pt), w(0.0f) {}
    hkVector4f ToHavok() const {
        hkVector4f v;
        v.m_quad = _mm_load_ps(&point.x);
        return v;
    }
};

static inline void setOriginDirection(hkcdRay &ray, const hkVector4f &start, const hkVector4f &direction,
                                      const hkSimdFloat32 &fraction) {
    hkVector4f dir;
    dir.setXYZ_W(direction, fraction);
    dir.zeroIfTrue(dir.equalZero());
    const __m128 estimate = _mm_rcp_ps(dir.m_quad);
    const __m128 two = _mm_load_ps(reinterpret_cast<const float *>(hkMath::hkSse_floatTwo));
    const __m128 inverse = _mm_mul_ps(estimate, _mm_sub_ps(two, _mm_mul_ps(dir.m_quad, estimate)));
    const __m128 zeros = _mm_cmpeq_ps(dir.m_quad, _mm_setzero_ps());
    const __m128 finite = _mm_andnot_ps(zeros, inverse);
    const __m128i sign = _mm_slli_epi32(_mm_srli_epi32(_mm_castps_si128(dir.m_quad), 31), 31);
    const __m128 limit = _mm_xor_ps(_mm_set1_ps(3.40282e38f), _mm_castsi128_ps(sign));
    const __m128 parallel = _mm_and_ps(zeros, limit);
    hkVector4f inv;
    inv.m_quad = _mm_or_ps(parallel, finite);
    inv.setInt24W(int(dir.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>()));
    ray.m_direction = dir;
    ray.m_invDirection = inv;
    ray.m_origin = start;
}
class bhkPickData {
  public:
    hknpRayCastQuery npCastQuery;
    hknpRayCastQueryResult npResult;
    hkRefPtr<const hknpBSWorld> spCastWorld;
    unsigned __int64 CustomCollideLayers;
    hknpCollisionQueryCollector *pnpCollector;
    unsigned eCollectorType;
    bool IncrementPickTime, AllowFailedPicks, bPickFailed;
    bhkPickData()
        : spCastWorld(0), CustomCollideLayers(0), pnpCollector(0), eCollectorType(3), IncrementPickTime(true),
          AllowFailedPicks(true), bPickFailed(false) {}
    void SetStartDirection(const NiPoint3 &arStart, const NiPoint3 &arDirection, float afLength) {
        float scale = fBS2HkScaleSC_Actor;
        AlignedPoint dir(arDirection);
        AlignedPoint start(arStart * scale);
        setOriginDirection(npCastQuery.m_ray, start.ToHavok(), dir.ToHavok(), hkSimdFloat32(scale * afLength));
    }
    void SetFilter(const CFilter &arFilter) {
        npCastQuery.m_filterData.m_collisionFilterInfo = arFilter.uiFilter;
    }
    unsigned short GetHitSystemGroup() const {
        return reinterpret_cast<const CFilterBits &>(npResult.m_hitBodyInfo.m_shapeCollisionFilterInfo)
            .uiSystemGroup;
    }
    void SortAllCollectorHits();
    float GetHitFraction(const hknpRayCastQueryResult &arResult) const;
};

extern bool bhkWorld_PickObject(bhkWorld *self, bhkPickData &arPickData);
extern NiPointer<NiNode> Main_spWorldRoot;
// Actor::UpdatePickNodes receives the actor in the first register. The shared class lacks the method.
// src: PC_PDB_2019 0x140d87fe0
void UpdatePickNodes(Actor *actor) {
    if (!actor->pLoadedData || !(actor->pLoadedData->GetPickFlags() & 1))
        return;
    ExtraPickNodes *pickNodes = static_cast<ExtraPickNodes *>(actor->spExtraList.pPtr->GetByType(0xcc));
    float maxDistanceSq = fFXPickMaxDistance_uValue_str * fFXPickMaxDistance_uValue_str;
    unsigned index = 0;
    NiAVObject *camera = Main_spWorldRoot->GetAt(0);
    NiPoint3 cameraPos = camera ? camera->world.m_Translate : Actor_GetLocationOnActor(pPlayer_2);
    if (pickNodes) {
        for (NiAVObject *node : pickNodes->nodes) {
            NiPoint3 direction = NiPoint3(0.0f, 1.0f, 0.0f) * node->world.m_Rotate;
            float length = pickNodes->lengths[index];
            NiPoint3 start(node->world.m_Translate);
            direction.Unitize();
            bhkPickData pd;
            pd.SetStartDirection(start, direction, length);
            if (GetCharController(actor))
                pd.SetFilter(GetCharController(actor)->GetCollisionFilterInfo());
            bool hit = false;
            float hitFraction = 1.0f;
            NiMatrix3 hitRot(NiMatrix3_IDENTITY);
            if (TESObjectREFR_GetDistanceSqFromPoint(actor, cameraPos) < maxDistanceSq && actor->pParentCell) {
                if (bhkWorld_PickObject(TESObjectCELL_GetbhkWorld(actor->pParentCell), pd)) {
                    pd.SortAllCollectorHits();
                    hitFraction = pd.GetHitFraction(pd.npResult);
                    hit = pd.GetHitSystemGroup() == 2;
                    __declspec(align(16)) NiPoint3A hitNormal(pd.npResult.m_normal.m_quad);
                    BSUtilities_GetRotationZToVectorTranspose(hitNormal, hitRot);
                }
            }
            BSAnimationGraphManager *spanimGraphManager = 0;
            if (GetAnimationGraphManager(actor, spanimGraphManager)) {
                char varName[32];
                const char *nodeName = node->name.QString();
                int nodeIndex = strtol(nodeName + strlen(FXPickBoneBaseName.QString()), 0, 10);
                float fraction = 1.0f - hitFraction;

                bool update;
                if (pickNodes->hitTypes[index] != hit) {
                    if (hit)
                        BSsprintf_char_uint64(varName, sizeof(varName), "%s%02d", FXPickBoneVariableName.QString(), nodeIndex);
                    else
                        BSsprintf_char_uint64(varName, sizeof(varName), "%s%02d", FXPickBoneVariableType.QString(), nodeIndex);
                    SetSubGraphFloatVariableFunctor setVariableType(BSFixedString(varName), 0.0f);
                    BSAnimationGraphManager_ForEachSubGraphManager_Actor(spanimGraphManager, setVariableType);
                    pickNodes->hitTypes[index] = hit;
                    update = true;
                } else {
                    float old = pickNodes->hitFractions[index];
                    update = fabsf(old - fraction) > 0.05f ||
                             (old != fraction && (fraction == 0.0f || fraction == 1.0f));
                }
                if (update) {
                    if (hit)
                        BSsprintf_char_uint64(varName, sizeof(varName), "%s%02d", FXPickBoneVariableType.QString(), nodeIndex);
                    else
                        BSsprintf_char_uint64(varName, sizeof(varName), "%s%02d", FXPickBoneVariableName.QString(), nodeIndex);
                    SetSubGraphFloatVariableFunctor setVariableFraction(BSFixedString(varName), fraction);
                    BSAnimationGraphManager_ForEachSubGraphManager_Actor(spanimGraphManager, setVariableFraction);
                    pickNodes->hitFractions[index] = fraction;
                }
            }
            if (NiNode *fadeNode = node->GetAsFadeNode()) {
                NiPoint3 hitPoint(0.0f, hitFraction * pickNodes->lengths[index], 0.0f);
                PickNodeTransformFunctor functor = {&hitPoint, &hitRot};
                NiNode_ForEachChild_lambda_16f6f5d8(fadeNode, functor);
            }
            ++index;
            BSAnimationGraphManager *manager = spanimGraphManager;
            if (manager && manager->DecRef() == 0)
                delete manager;
        }
    }
}
