// Functions of bshavok/bhkCharacterController in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <stddef.h>
#include "NiObject.h"
#include "NiPoint3.h"
#include "BSScrapArray.h"
#include "NiExtraData.h"
#include "NiRefObject.h"
#include "BSFixedString.h"
#include <new>
#include "NiPoint3A.h"
#include "NiAVObject.h"
#include "NiTransform.h"
#include "shared/CFilter.h"
#include "shared/NoOpPreviousValueFunctor.h"
#include "shared/SetEntry.h"

// @f4 0x141d96170  bshavok/bhkCharacterController.cpp:587
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("s_memoryRouter")
namespace ns_bhkCharacterControllerCinfo_ctor {
#define s_memoryRouter hkMemoryRouter_s_memoryRouter
#define g_vectorfConstants g_vectorfConstants_2
#undef s_memoryRouter
#undef g_vectorfConstants

class NiAVObject;
class bhkWorld;
template <class T> class NiPointer
{
  public:
    __forceinline NiPointer() : m_pObject(0)
    {
    }
    ~NiPointer();
    T *m_pObject;
};
class CFilter
{
  public:
    __forceinline CFilter() : uiFilter(0)
    {
    }
    unsigned int uiFilter;
};
enum MEM_CONTEXT : int
{
};
extern __declspec(thread) MEM_CONTEXT etMemContextS;
// Temporarily direct allocations to the selected thread memory category.
class AutoMemContext
{
  public:
    __forceinline AutoMemContext(MEM_CONTEXT context) : iOldMemContext(etMemContextS)
    {
        etMemContextS = context;
    }
    __forceinline ~AutoMemContext()
    {
        etMemContextS = iOldMemContext;
    }
    MEM_CONTEXT iOldMemContext;
};
class hknpCharacterState : public hkReferencedObject
{
  public:
    enum hknpCharacterStateType : int
    {
    };
    __forceinline hknpCharacterState()
    {
    }
    virtual ~hknpCharacterState();
};
class bhkCharacterState : public hknpCharacterState
{
  public:
    __forceinline bhkCharacterState()
    {
    }
    virtual ~bhkCharacterState();
};
class bhkCharacterStateOnGround : public bhkCharacterState
{
  public:
    bhkCharacterStateOnGround();
    virtual ~bhkCharacterStateOnGround();
    bool bKillVelocityOnLaunch;
};
class bhkCharacterStateInAir : public bhkCharacterState
{
  public:
    bhkCharacterStateInAir();
    virtual ~bhkCharacterStateInAir();
    float fMaxVelocityDelta;
};
class bhkCharacterStateJumping : public bhkCharacterState
{
  public:
    bhkCharacterStateJumping();
    virtual ~bhkCharacterStateJumping();
};
class bhkCharacterStateSwimming : public bhkCharacterState
{
  public:
    bhkCharacterStateSwimming();
    virtual ~bhkCharacterStateSwimming();
};
class bhkCharacterStateFloating : public bhkCharacterState
{
  public:
    bhkCharacterStateFloating();
    virtual ~bhkCharacterStateFloating();
};
class bhkCharacterStateClimbing : public bhkCharacterState
{
  public:
    __forceinline bhkCharacterStateClimbing()
    {
    }
    virtual ~bhkCharacterStateClimbing();
};
class bhkCharacterStateFlying : public bhkCharacterState
{
  public:
    __forceinline bhkCharacterStateFlying()
    {
    }
    virtual ~bhkCharacterStateFlying();
};
class hknpCharacterStateManager : public hkReferencedObject
{
  public:
    hknpCharacterStateManager();
    virtual ~hknpCharacterStateManager();
    void registerState(hknpCharacterState *, hknpCharacterState::hknpCharacterStateType);
    hknpCharacterState *m_states[11];
};
// Only the inherited reference interface is needed for shape pointers here.
class hknpShape : public hkReferencedObject
{
};
class hknpCollisionFilter : public hkReferencedObject
{
  public:
    enum Type : int
    {
    };
    hkEnum<Type, unsigned char> m_type;
};
template <class T> struct BSTSingletonSDMOpStaticBuffer
{
};
template <class T, class Ops> struct BSTSDMTraits
{
    typedef Ops Operations;
};
template <class Traits> struct BSTSingletonSDMBase : Traits, Traits::Operations
{
};
template <class T, template <class> class Ops> struct BSTSingletonSDM : BSTSingletonSDMBase<BSTSDMTraits<T, Ops<T>>>
{
};
// The remaining collision-filter fields are unused by group allocation.
class bhkCollisionFilter : public hknpCollisionFilter,
                           public BSTSingletonSDM<bhkCollisionFilter, BSTSingletonSDMOpStaticBuffer>
{
  public:
    unsigned int uiNextGroup;
    __forceinline unsigned int GetNewGroup()
    {
        uiNextGroup = (uiNextGroup + 1) & 0xffff;
        if (uiNextGroup == 0)
            uiNextGroup = 10;
        return uiNextGroup;
    }
};
enum SHAPE_TYPES : int
{
};
class bhkCharacterControllerCinfo
{
  public:
    bhkCharacterControllerCinfo(bool abDefaultStates, bool abShrinkConvex);
    virtual ~bhkCharacterControllerCinfo();
    void SetManager(hknpCharacterStateManager *);
    NiAVObject *pObject;
    CFilter iColFilter;
    bhkWorld *pWorld;
    float fAcrobatics;
    float fGravity;
    hknpCharacterState::hknpCharacterStateType eStartState;
    NiPointer<NiAVObject> spNiShape;
    hkRefPtr<hknpCharacterStateManager> spManager;
    float fStepHeight;
    float fScale;
    SHAPE_TYPES eShapeType;
    unsigned int iPriority;
    float fCenter;
    float fHeight;
    float fRadius;
    float fDestRadius;
    float fActorHeight;
    unsigned int uiFlags;
    hkVector4f RotCenter;
    hkRefPtr<hknpShape> spShapes[2];
    bool bInit;
    bool bCollisionBox;
    bool bUseDefaultShape;
    bool bHasBumper;
    bool bKeepScaledCharacterStep;
    bool bAllowCustomControllerShapes;
    bool bShrinkConvex;
    bool bCalculateRotationCenter;
    bool bImmobile;
    bool ScaleCustomShape;
};
extern float fHk2BSScaleSC_bhkCharacterController;
static const float fBS2HkScaleSC_bhkCharacterController = 1.0f / fHk2BSScaleSC_bhkCharacterController;
extern bhkCollisionFilter *BSTSingletonSDMBase_pinstanceS_bhkCollisionFilter;
extern hknpCharacterStateManager *bhkCharacterControllerCinfo_pDefaultManager;

// src: PC_PDB_2019 0x141d96170
bhkCharacterControllerCinfo::bhkCharacterControllerCinfo(bool abDefaultStates, bool abShrinkConvex)
    : pObject(0), pWorld(0), fAcrobatics(0.0f), fGravity(1.0f),
      eStartState(static_cast<hknpCharacterState::hknpCharacterStateType>(0)), fStepHeight(fBS2HkScaleSC_bhkCharacterController * 31.0f),
      fScale(1.0f), eShapeType(static_cast<SHAPE_TYPES>(1)), iPriority(0), fCenter(0.0f), fHeight(10.0f), fRadius(2.0f),
      fDestRadius(2.0f), fActorHeight(0.0f), uiFlags(0), RotCenter(hkVector4f::getZero()), bInit(false),
      bCollisionBox(false), bUseDefaultShape(false), bHasBumper(false), bKeepScaledCharacterStep(false),
      bAllowCustomControllerShapes(true), bShrinkConvex(abShrinkConvex), bCalculateRotationCenter(true),
      bImmobile(false), ScaleCustomShape(false)
{
    AutoMemContext context(static_cast<MEM_CONTEXT>(53));
    iColFilter.uiFilter = (BSTSingletonSDMBase_pinstanceS_bhkCollisionFilter->GetNewGroup() << 16) | 30;
    if (abDefaultStates)
    {
        if (!bhkCharacterControllerCinfo_pDefaultManager)
        {
            bhkCharacterControllerCinfo_pDefaultManager = new hknpCharacterStateManager;
            // Registration retains each state; this pointer owns the initial reference.
            hkRefPtr<bhkCharacterState> state;
            state.setAndDontIncrementRefCount(new bhkCharacterStateOnGround);
            bhkCharacterControllerCinfo_pDefaultManager->registerState(state.val(), static_cast<hknpCharacterState::hknpCharacterStateType>(0));
            state.setAndDontIncrementRefCount(new bhkCharacterStateSwimming);
            bhkCharacterControllerCinfo_pDefaultManager->registerState(state.val(), static_cast<hknpCharacterState::hknpCharacterStateType>(5));
            state.setAndDontIncrementRefCount(new bhkCharacterStateJumping);
            bhkCharacterControllerCinfo_pDefaultManager->registerState(state.val(), static_cast<hknpCharacterState::hknpCharacterStateType>(1));
            state.setAndDontIncrementRefCount(new bhkCharacterStateInAir);
            bhkCharacterControllerCinfo_pDefaultManager->registerState(state.val(), static_cast<hknpCharacterState::hknpCharacterStateType>(2));
            state.setAndDontIncrementRefCount(new bhkCharacterStateClimbing);
            bhkCharacterControllerCinfo_pDefaultManager->registerState(state.val(), static_cast<hknpCharacterState::hknpCharacterStateType>(3));
            state.setAndDontIncrementRefCount(new bhkCharacterStateFlying);
            bhkCharacterControllerCinfo_pDefaultManager->registerState(state.val(), static_cast<hknpCharacterState::hknpCharacterStateType>(4));
            state.setAndDontIncrementRefCount(new bhkCharacterStateFloating);
            bhkCharacterControllerCinfo_pDefaultManager->registerState(state.val(), static_cast<hknpCharacterState::hknpCharacterStateType>(6));
        }
        SetManager(bhkCharacterControllerCinfo_pDefaultManager);
    }
}

static_assert(sizeof(bhkCharacterControllerCinfo) == 160, "Cinfo size");
static_assert(offsetof(bhkCharacterControllerCinfo, pObject) == 8, "pObject offset");
static_assert(offsetof(bhkCharacterControllerCinfo, iColFilter) == 16, "iColFilter offset");
static_assert(offsetof(bhkCharacterControllerCinfo, pWorld) == 24, "pWorld offset");
static_assert(offsetof(bhkCharacterControllerCinfo, fAcrobatics) == 32, "fAcrobatics offset");
static_assert(offsetof(bhkCharacterControllerCinfo, fGravity) == 36, "fGravity offset");
static_assert(offsetof(bhkCharacterControllerCinfo, eStartState) == 40, "eStartState offset");
static_assert(offsetof(bhkCharacterControllerCinfo, spNiShape) == 48, "spNiShape offset");
static_assert(offsetof(bhkCharacterControllerCinfo, spManager) == 56, "spManager offset");
static_assert(offsetof(bhkCharacterControllerCinfo, fStepHeight) == 64, "fStepHeight offset");
static_assert(offsetof(bhkCharacterControllerCinfo, fScale) == 68, "fScale offset");
static_assert(offsetof(bhkCharacterControllerCinfo, eShapeType) == 72, "eShapeType offset");
static_assert(offsetof(bhkCharacterControllerCinfo, iPriority) == 76, "iPriority offset");
static_assert(offsetof(bhkCharacterControllerCinfo, fCenter) == 80, "fCenter offset");
static_assert(offsetof(bhkCharacterControllerCinfo, fHeight) == 84, "fHeight offset");
static_assert(offsetof(bhkCharacterControllerCinfo, fRadius) == 88, "fRadius offset");
static_assert(offsetof(bhkCharacterControllerCinfo, fDestRadius) == 92, "fDestRadius offset");
static_assert(offsetof(bhkCharacterControllerCinfo, fActorHeight) == 96, "fActorHeight offset");
static_assert(offsetof(bhkCharacterControllerCinfo, uiFlags) == 100, "uiFlags offset");
static_assert(offsetof(bhkCharacterControllerCinfo, RotCenter) == 112, "RotCenter offset");
static_assert(offsetof(bhkCharacterControllerCinfo, spShapes) == 128, "spShapes offset");
static_assert(offsetof(bhkCharacterControllerCinfo, bInit) == 144, "bInit offset");
static_assert(offsetof(bhkCharacterControllerCinfo, bCollisionBox) == 145, "bCollisionBox offset");
static_assert(offsetof(bhkCharacterControllerCinfo, bUseDefaultShape) == 146, "bUseDefaultShape offset");
static_assert(offsetof(bhkCharacterControllerCinfo, bHasBumper) == 147, "bHasBumper offset");
static_assert(offsetof(bhkCharacterControllerCinfo, bKeepScaledCharacterStep) == 148,
              "bKeepScaledCharacterStep offset");
static_assert(offsetof(bhkCharacterControllerCinfo, bAllowCustomControllerShapes) == 149,
              "bAllowCustomControllerShapes offset");
static_assert(offsetof(bhkCharacterControllerCinfo, bShrinkConvex) == 150, "bShrinkConvex offset");
static_assert(offsetof(bhkCharacterControllerCinfo, bCalculateRotationCenter) == 151,
              "bCalculateRotationCenter offset");
static_assert(offsetof(bhkCharacterControllerCinfo, bImmobile) == 152, "bImmobile offset");
static_assert(offsetof(bhkCharacterControllerCinfo, ScaleCustomShape) == 153, "ScaleCustomShape offset");
static_assert(sizeof(CFilter) == 4, "CFilter size");
static_assert(sizeof(AutoMemContext) == 4, "AutoMemContext size");
static_assert(sizeof(NiPointer<NiAVObject>) == 8, "NiPointer<NiAVObject> size");
static_assert(sizeof(hknpCharacterState) == 16, "hknpCharacterState size");
static_assert(sizeof(bhkCharacterState) == 16, "bhkCharacterState size");
static_assert(sizeof(hknpCharacterStateManager) == 104, "hknpCharacterStateManager size");
static_assert(sizeof(bhkCharacterStateOnGround) == 24, "bhkCharacterStateOnGround size");
static_assert(sizeof(bhkCharacterStateInAir) == 24, "bhkCharacterStateInAir size");
static_assert(sizeof(hknpCollisionFilter) == 24, "hknpCollisionFilter size");
static_assert(offsetof(bhkCollisionFilter, uiNextGroup) == 28, "uiNextGroup offset");
}   // namespace ns_bhkCharacterControllerCinfo_ctor
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("s_memoryRouter")

// @f4 0x141d966a0  bshavok/bhkCharacterController.cpp:626
namespace ns_bhkCharacterControllerCinfo_dtor {
class NiAVObject : public NiRefObject {};

template <class T> class NiPointer {
public:
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  T *m_pObject;
};

class hknpCharacterStateManager : public hkReferencedObject {};
class hknpShape : public hkReferencedObject {};
class bhkWorld;

class bhkCharacterControllerCinfo {
public:
  virtual ~bhkCharacterControllerCinfo();
  NiAVObject *pObject;
  unsigned iColFilter;
  bhkWorld *pWorld;
  float fAcrobatics, fGravity;
  unsigned eStartState;
  NiPointer<NiAVObject> spNiShape;
  hkRefPtr<hknpCharacterStateManager> spManager;
  float fStepHeight, fScale;
  unsigned eShapeType, iPriority;
  float fCenter, fHeight, fRadius, fDestRadius, fActorHeight;
  unsigned uiFlags;
  hkVector4f RotCenter;
  hkRefPtr<hknpShape> spShapes[2];
  bool bInit, bCollisionBox, bUseDefaultShape, bHasBumper, bKeepScaledCharacterStep, bAllowCustomControllerShapes,
      bShrinkConvex, bCalculateRotationCenter, bImmobile, ScaleCustomShape;
};

// src: PC_PDB_2019 0x141d966a0
bhkCharacterControllerCinfo::~bhkCharacterControllerCinfo() {
  spManager = 0;
  for (int i = 0; i < 2; ++i)
    spShapes[i] = 0;
}
}   // namespace ns_bhkCharacterControllerCinfo_dtor

// @f4 0x141d98360  bshavok/bhkCharacterController.cpp:1325
namespace ns_bhkCharacterController_dtor {
extern __declspec(thread) unsigned etMemContextS;

struct MemoryContext {
  unsigned previous;
  MemoryContext(unsigned context) : previous(etMemContextS) { etMemContextS = context; }
  ~MemoryContext() { etMemContextS = previous; }
};


template <class T> class NiPointer {
public:
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  T *m_pObject;
};

class BSBound : public NiExtraData {
public:
  float center[3];
  float extents[3];
};

class bhkNPCollisionObject : public NiObject {
public:
  virtual ~bhkNPCollisionObject();
  char data[0x20];
};

template <class Event> class BSTEventSource {
public:
  ~BSTEventSource();
  char data[0x58];
};

class bhkCharacterMoveFinishEvent;
class bhkNonSupportContactEvent;
class bhkCharacterStateChangeEvent;

struct BSTScatterTableDefaultKVStorage;
template <class Key> struct BSTScatterTableDefaultHashPolicy;
template <class Key, class Value, class Storage> struct BSTScatterTableEntry;
template <class Entry> struct BSTScatterTableHeapAllocator;
template <class Key, class Value, class Storage, class Hash, class Allocator, unsigned Size> struct BSTScatterTableTraits;

template <class Traits> class BSTScatterTableBase {
protected:
  ~BSTScatterTableBase();
  char data[0x28];
};

struct BSTScatterTableHead {
  void *pad;
};

template <class Key, class Value>
class BSTHashMap
    : public BSTScatterTableHead,
      public BSTScatterTableBase<BSTScatterTableTraits<
          Key, Value, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<Key>,
          BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> > {};

class hknpShape : public hkReferencedObject {};

class hknpCharacterContext : public hkReferencedObject {
public:
  virtual ~hknpCharacterContext();
  char data[0x50];
};

class bhkICharOrientationController {
public:
  virtual ~bhkICharOrientationController();
  virtual void SetSizeImpl();
  virtual void UpdateSupportQueryLocationsImpl();
  virtual void AddToClosestSupportImpl();
  virtual void AdjustCastBasedOnSupportImpl();
  virtual void AdjustMovingBumpedObjectImpl();
  virtual void ApplyRotationForBumpedCharacterImpl();
  virtual void IsContactPointTooHighImpl();
  virtual void CalculatePitchAndRollImpl();
  virtual void ResetSupportImpl();
  virtual bool DeleteWithController();
};

struct DamageImpactData;

class bhkCharacterController : public bhkNPCollisionObject,
                               public BSTEventSource<bhkCharacterMoveFinishEvent>,
                               public BSTEventSource<bhkNonSupportContactEvent>,
                               public BSTEventSource<bhkCharacterStateChangeEvent> {
public:
  virtual ~bhkCharacterController();
  void ClearHurtfulHits();

  char state_138[0x1f0 - 0x138];
  BSBound CollisionBound;
  BSBound BumperCollisionBound;
  char state_250[0x268 - 0x250];
  bhkICharOrientationController *pOrientationCtrl;
  char SurfaceInfo[0x30];
  hknpCharacterContext Context;
  char state_300[0x360 - 0x300];
  hkRefPtr<hknpShape> spShapes[2];
  char state_370[0x390 - 0x370];
  NiPointer<bhkNPCollisionObject> spSupportBody;
  float fBumpedForce;
  NiPointer<bhkNPCollisionObject> spBumpedBody;
  NiPointer<bhkNPCollisionObject> spBumpedCharCollisionObject;
  BSTHashMap<unsigned int, float> BumpedBodyIdExpirationM;
  void *pUserData;
  BSTHashMap<bhkNPCollisionObject *, DamageImpactData *> DamageImpacts;
  char state_418[0x450 - 0x418];
};

// src: PC_PDB_2019 0x141d98360
bhkCharacterController::~bhkCharacterController() {
  MemoryContext context(0x38);
  ClearHurtfulHits();
  if (pOrientationCtrl->DeleteWithController())
    delete pOrientationCtrl;
}
}   // namespace ns_bhkCharacterController_dtor

// @f4 0x141d98730  bshavok/bhkCharacterController.cpp:3195
namespace ns_bhkCharacterController_CheckGoodPos {
class hknpBody;
class hknpWorld;
class bhkWorld;

// src: PC_PDB_2019 (hkcdRay, 0x30 bytes); setEndPoints is the body of its kept copy 0x140027460
struct hkcdRay;
inline void hkcdRay_setDirection(const hkVector4f& direction, const hkSimdFloat32& fraction, hkcdRay* __restrict ray);

struct hkcdRay
{
    void setEndPoints(const hkVector4f& start, const hkVector4f& end, const hkSimdFloat32& fraction)
    {
        hkVector4f dir;
        dir.setSub(end, start);
        hkcdRay_setDirection(dir, fraction, this);
        m_origin = start;
    }

    hkVector4f m_origin;         // 0x00
    hkVector4f m_direction;      // 0x10
    hkVector4f m_invDirection;   // 0x20
};

inline void hkcdRay_setDirection(const hkVector4f& direction, const hkSimdFloat32& fraction, hkcdRay* __restrict ray)
{
    hkVector4f dir;
    dir.setXYZ_W(direction, fraction);
    hkVector4f zero;
    zero.setZero();
    dir.zeroIfTrue(zero.equal(dir));
    const hkVector4f& cleanDir = dir;
    hkVector4f invDirection;
    {
        const hkQuadFloat32 equalsZero = zero.equal(cleanDir).m_mask;
        hkVector4f aNonZero = cleanDir;
        hkVector4_AdvancedInterface::avoidDivideByZeroInDebug<HK_ACC_23_BIT>(equalsZero, aNonZero.m_quad);
        hkQuadFloat32 e;
        hkVector4_AdvancedInterface::unrollf_setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>::apply(e, aNonZero);
        hkQuadFloat32 huge = _mm_set_ps1(3.40282e+38f);
        const __m128i mask = _mm_slli_epi32(_mm_srli_epi32(_mm_castps_si128(cleanDir.m_quad), 31), 31);
        huge = _mm_xor_ps(huge, _mm_castsi128_ps(mask));
        invDirection.m_quad = _mm_or_ps(_mm_and_ps(equalsZero, huge), _mm_andnot_ps(equalsZero, e));
    }
    invDirection.setInt24W(cleanDir.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>());
    ray->m_direction = cleanDir;
    ray->m_invDirection = invDirection;
}

// src: reasoned (Havok's hknpShapeType::Enum: the capsule shape)
struct hknpShapeType
{
    enum Enum
    {
        CAPSULE = 3
    };
};

// src: PC_PDB_2019 (hknpShape, 0x30 bytes: hkReferencedObject, then m_convexRadius at 0x14); getType is virtual slot 4
class hkRefCountedProperties;
class hknpShape : public hkReferencedObject
{
public:
    virtual hknpShapeType::Enum getType() const = 0;

    hkUint16 m_flags;             // 0x10
    hkUint8 m_numShapeKeyBits;    // 0x12
    hkUint8 m_dispatchType;       // 0x13
    float m_convexRadius;         // 0x14
    hkUint64 m_userData;          // 0x18
    hkRefCountedProperties* m_properties;           // 0x20
};

// src: PC_PDB_2019 (hknpCollisionFilter, 0x18 bytes)
class hknpCollisionFilter : public hkReferencedObject
{
public:
    enum Type
    {
        TYPE_UNKNOWN,
        TYPE_CONSTRAINT,
        TYPE_GROUP,
        TYPE_PAIR,
        TYPE_USER
    };

    hknpCollisionFilter(Type type) : m_type(type) {}

    hkEnum<Type, hkUint8> m_type;   // 0x10
};

// src: PC_PDB_2019 (hknpBSCustomCollisionFilter, 0x28 bytes); the default constructor is the body of its kept copy
// 0x1410be5e0
class hknpBSCustomCollisionFilter : public hknpCollisionFilter
{
public:
    hknpBSCustomCollisionFilter(unsigned __int64 auiCollideAgainstLayers, CFilter aCustomFilter)
        : hknpCollisionFilter(TYPE_USER), CollideAgainstLayers(auiCollideAgainstLayers), CustomFilter(aCustomFilter),
          IgnoreNoCollisionFlag(false)
    {
    }

    unsigned __int64 CollideAgainstLayers;   // 0x18
    CFilter CustomFilter;                    // 0x20
    bool IgnoreNoCollisionFlag;              // 0x24
};

// src: PC_PDB_2019 (hknpQueryFilterData, 0x10 bytes)
struct hknpQueryFilterData
{
    hknpQueryFilterData() : m_materialId(0xffff), m_collisionFilterInfo(0), m_userData(0) {}

    hkUint16 m_materialId;                       // 0x0
    hkPadSpu<hkUint32> m_collisionFilterInfo;    // 0x4
    hkPadSpu<hkUint64> m_userData;               // 0x8
};

// src: PC_PDB_2019 (hknpCollisionQuery, 0x20 bytes)
struct hknpCollisionQuery
{
    hknpCollisionQuery()
    {
        m_filter = 0;
        m_levelOfDetail = 0;
    }

    hkPadSpu<const hknpCollisionFilter*> m_filter;   // 0x00
    hknpQueryFilterData m_filterData;                // 0x08
    hkUint8 m_levelOfDetail;                         // 0x18
};

// src: PC_PDB_2019 (hknpClosestPointsQuery, 0x38 bytes)
struct hknpClosestPointsQuery : public hknpCollisionQuery
{
    hknpClosestPointsQuery(const hknpShape& shape, float maxDistance) : m_shape(&shape), m_maxDistance(maxDistance), m_body(0) {}

    hkPadSpu<const hknpShape*> m_shape;   // 0x20
    hkPadSpu<float> m_maxDistance;        // 0x28
    hkPadSpu<const hknpBody*> m_body;     // 0x30
};

// src: PC_PDB_2019 (hknpShapeCastQuery, 0x80 bytes); the constructor is the body of its kept copy 0x140065000
struct hknpShapeCastQuery : public hknpCollisionQuery
{
    __forceinline hknpShapeCastQuery(const hknpShape& shape, const hkVector4f& castStart, const hkVector4f& castEnd)
        : m_shape(&shape), m_accuracy(0.001f), m_body(0)
    {
        // Q14: the tolerances are set in the body (not the initialiser list): this keeps the body pointer store first
        m_startTolerance = 0.0f;
        m_hitTolerance = 0.0f;
        m_ray.setEndPoints(castStart, castEnd, hkSimdFloat32::getConstant<HK_QUADREAL_1>());
    }

    hkPadSpu<const hknpShape*> m_shape;         // 0x20
    hkcdRay m_ray;                              // 0x30
    hkPadSpu<float> m_accuracy;                 // 0x60
    hkPadSpu<float> m_startTolerance;           // 0x64
    hkPadSpu<float> m_hitTolerance;             // 0x68
    hkPadSpu<const hknpBody*> m_body;           // 0x70
};

// src: PC_PDB_2019 (hknpCollisionResult, 0x60 bytes); BodyInfo's empty constructor is its kept copy 0x14001f3a0, reset
// as the stores of hknpClosestHitCollector::reset 0x1400273f0
struct hknpCollisionResult
{
    struct BodyInfo
    {
        BodyInfo() {}

        void reset()
        {
            m_bodyId = 0x7fffffff;
            m_shapeKey = 0xffffffff;
            m_shapeMaterialId = 0xffff;
            m_shapeCollisionFilterInfo = 0;
            m_shapeUserData = 0;
        }

        hkUint32 m_bodyId;                           // 0x00 (hknpBodyId)
        hkUint16 m_shapeMaterialId;                  // 0x04 (hknpMaterialId)
        hkUint32 m_shapeKey;                         // 0x08
        hkPadSpu<hkUint32> m_shapeCollisionFilterInfo;   // 0x0c
        hkPadSpu<hkUint64> m_shapeUserData;          // 0x10
    };

    hknpCollisionResult() { reset(); }

    void reset()
    {
        m_queryType = 0;
        m_hitResult = 0;
        m_position.setZero();
        m_normal.setZero();
        m_fraction = 3.40282e38f;
        m_queryBodyInfo.reset();
        m_hitBodyInfo.reset();
    }

    hkVector4f m_position;                       // 0x00
    hkVector4f m_normal;                         // 0x10
    hkPadSpu<float> m_fraction;                  // 0x20
    BodyInfo m_queryBodyInfo;                    // 0x28
    BodyInfo m_hitBodyInfo;                      // 0x40
    int m_queryType;                             // 0x58 (hknpCollisionQueryType::Enum)
    hkPadSpu<hkUint32> m_hitResult;              // 0x5c
};

// src: PC_PDB_2019 (hknpCollisionQueryCollector, 0x20 bytes); the constructor is the body of its kept copy 0x14001f990
class hknpCollisionQueryCollector : public hkBaseObject
{
public:
    hknpCollisionQueryCollector() : m_hints(0), m_earlyOutThreshold(hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>()) {}
    virtual ~hknpCollisionQueryCollector() {}

    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult& hit) = 0;
    virtual bool hasHit() const = 0;
    virtual int getNumHits() const = 0;
    virtual const hknpCollisionResult* getHits() const = 0;

    int m_hints;                         // 0x08
    hkSimdFloat32 m_earlyOutThreshold;   // 0x10
};

// src: PC_PDB_2019 (hknpClosestHitCollector, 0x90 bytes); the constructor, reset and hasHit are the bodies of the kept
// copies 0x14001f8a0, 0x1400273f0 and 0x140027260
class hknpClosestHitCollector : public hknpCollisionQueryCollector
{
public:
    hknpClosestHitCollector() { reset(); }

    virtual void reset()
    {
        m_earlyOutThreshold = hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>();
        m_hit.reset();
        m_hasHit = false;
    }
    virtual void addHit(const hknpCollisionResult& hit);
    virtual bool hasHit() const { return m_hasHit; }
    virtual int getNumHits() const;
    virtual const hknpCollisionResult* getHits() const;

    hknpCollisionResult m_hit;   // 0x20
    hkBool m_hasHit;             // 0x80
};

// src: PC_PDB_2019 (hknpAnyHitCollector: a closest-hit collector with the any-hit hint)
class hknpAnyHitCollector : public hknpClosestHitCollector
{
public:
    hknpAnyHitCollector() { m_hints |= 1; }

    virtual void addHit(const hknpCollisionResult& hit);
};

// src: PC_PDB_2019 (hknpThreadSafetyCheck)
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

// The world's read access for a scope (as the verified 0x141f957f0).  src: reasoned name
class hknpReadAccessScope
{
public:
    explicit hknpReadAccessScope(hknpThreadSafetyCheck& arCheck) : rCheck(arCheck) { rCheck.acquireReadAccess(); }
    ~hknpReadAccessScope() { rCheck.releaseReadAccess(); }

private:
    hknpThreadSafetyCheck& rCheck;
};

// src: PC_PDB_2019 (hknpModifierManager: m_collisionFilter at 0x5e8)
class hknpModifierManager
{
public:
    hkUint8 pad_000[0x5e8];
    hkRefPtr<hknpCollisionFilter> m_collisionFilter;   // 0x5e8
};

// src: PC_PDB_2019 (hknpWorld, 0x6d0 bytes: m_modifierManager at 0x150, m_threadSafetyCheck at 0x690)
class hknpWorld : public hkReferencedObject
{
public:
    void getClosestPoints(const hknpClosestPointsQuery& query, const hkTransformf& queryShapeTransform,
                          hknpCollisionQueryCollector* collector) const;
    void castShape(const hknpShapeCastQuery& query, const hkRotationf& queryShapeOrientation,
                   hknpCollisionQueryCollector* collector, hknpCollisionQueryCollector* startPointCollector) const;

    // src: reasoned name (the world's collision filter, read under the world's read access)
    __forceinline hknpCollisionFilter* getCollisionFilter()
    {
        hknpReadAccessScope readAccess(m_threadSafetyCheck);
        return m_modifierManager->m_collisionFilter;
    }

    hkUint8 pad_010[0x150 - 0x10];
    hknpModifierManager* m_modifierManager;          // 0x150
    hkUint8 pad_158[0x690 - 0x158];
    hknpThreadSafetyCheck m_threadSafetyCheck;       // 0x690
};

// src: PC_PDB_2019 (hknpBSWorld); its read and write marks are not in the map
class hknpBSWorld : public hknpWorld
{
public:
    void markForRead();   // marks the world for reading
    void unmarkForRead();   // unmarks a read
    void unmarkForWrite();   // unmarks a write
};

// src: PC_PDB_2019 (bhkWorld: spWorldNP at 0x60)
class bhkWorld
{
public:
    hkUint8 pad_000[0x60];
    hkRefPtr<hknpBSWorld> spWorldNP;   // 0x60
};

// Set on a thread that already holds the physics world (no read mark needed).  src: reasoned name (thread-local bool)
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

// Holds the physics world for reading for its scope (unless the thread already holds it).  src: reasoned name; the
// constructor and destructor are the game's inlined code (as in the verified 0x140d72ae0)
class bhkWorldReadScope
{
public:
    explicit bhkWorldReadScope(hknpBSWorld* apWorld) : pWorld(apWorld), iMode(0)
    {
        if (!bhkAutoWorldMark_UseEmptyMarks)
        {
            if (pWorld)
                pWorld->markForRead();
        }
        else
        {
            pWorld = 0;
            iMode = 2;
        }
    }
    ~bhkWorldReadScope()
    {
        if (pWorld)
        {
            if (iMode == 0)
                pWorld->unmarkForRead();
            else
                pWorld->unmarkForWrite();
        }
    }

    hknpBSWorld* pWorld;
    int iMode;
};

// src: PC_PDB_2019 (bhkNPCollisionObject, 0x30 bytes); only SetCollisionFilterInfo (slot 48) is named, the other slots
// are placeholders
class bhkNPCollisionObject
{
public:
    virtual ~bhkNPCollisionObject();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
    virtual void unresolved_vfunc_5();
    virtual void unresolved_vfunc_6();
    virtual void unresolved_vfunc_7();
    virtual void unresolved_vfunc_8();
    virtual void unresolved_vfunc_9();
    virtual void unresolved_vfunc_10();
    virtual void unresolved_vfunc_11();
    virtual void unresolved_vfunc_12();
    virtual void unresolved_vfunc_13();
    virtual void unresolved_vfunc_14();
    virtual void unresolved_vfunc_15();
    virtual void unresolved_vfunc_16();
    virtual void unresolved_vfunc_17();
    virtual void unresolved_vfunc_18();
    virtual void unresolved_vfunc_19();
    virtual void unresolved_vfunc_20();
    virtual void unresolved_vfunc_21();
    virtual void unresolved_vfunc_22();
    virtual void unresolved_vfunc_23();
    virtual void unresolved_vfunc_24();
    virtual void unresolved_vfunc_25();
    virtual void unresolved_vfunc_26();
    virtual void unresolved_vfunc_27();
    virtual void unresolved_vfunc_28();
    virtual void unresolved_vfunc_29();
    virtual void unresolved_vfunc_30();
    virtual void unresolved_vfunc_31();
    virtual void unresolved_vfunc_32();
    virtual void unresolved_vfunc_33();
    virtual void unresolved_vfunc_34();
    virtual void unresolved_vfunc_35();
    virtual void unresolved_vfunc_36();
    virtual void unresolved_vfunc_37();
    virtual void unresolved_vfunc_38();
    virtual void unresolved_vfunc_39();
    virtual void unresolved_vfunc_40();
    virtual void unresolved_vfunc_41();
    virtual void unresolved_vfunc_42();
    virtual void unresolved_vfunc_43();
    virtual void unresolved_vfunc_44();
    virtual void unresolved_vfunc_45();
    virtual void unresolved_vfunc_46();
    virtual void unresolved_vfunc_47();
    virtual bool SetCollisionFilterInfo(CFilter aFilter);   // 0x141d80740

    CFilter GetCollisionFilterInfo() const;   // 0x141d80640

    hkUint8 pad_008[0x28];
};

// src: PC_PDB_2019 (bhkNPCollisionObjectUnlinked: the base of bhkCharacterController)
class bhkNPCollisionObjectUnlinked : public bhkNPCollisionObject
{
};

// src: PC_PDB_2019 (bhkCharacterController, 0x450 bytes: spShapes at 0x360, fRadius at 0x370; the pure private Impl
// virtuals from slot 49, named where a controller's override has a map name, reasoned names for slots 55 and 64)
class bhkCharacterController : public bhkNPCollisionObjectUnlinked
{
public:
    // src: PC_PDB_2019 (CheckGoodType, 5 bytes)
    struct CheckGoodType
    {
        bool bCheckDangerous;         // 0x0
        bool bCheckActors;            // 0x1
        bool bCheckGround;            // 0x2
        bool bCheckEnvironment;       // 0x3
        bool bUseHitToleranceCheck;   // 0x4
    };

    hknpShape* GetShape() const;   // 0x14082c130
    bool CheckGoodPos(const NiPoint3& arPosition, const CheckGoodType& arCheckType, bool abCastToPoint);

private:
    virtual void unresolved_vfunc_49() = 0;
    virtual void unresolved_vfunc_50() = 0;
    virtual void GetPositionImpl(hkVector4f& arPosition, bool abApplyCenterOffset) const = 0;
    virtual void SetPositionImpl(const hkVector4f& arPosition, bool abApplyCenterOffset, bool abForceWarp) = 0;
    virtual void GetPredictedPositionImpl(hkVector4f& arPosition, bool abApplyCenterOffset) const = 0;
    virtual void unresolved_vfunc_54() = 0;
    virtual void GetTransformImpl(hkTransformf& arTransform) const = 0;
    virtual void SetTransformImpl(const hkTransformf& arTransform) = 0;
    virtual void unresolved_vfunc_57() = 0;
    virtual void unresolved_vfunc_58() = 0;
    virtual bool CheckPenetrationImpl() = 0;
    virtual void unresolved_vfunc_60() = 0;
    virtual void unresolved_vfunc_61() = 0;
    virtual void unresolved_vfunc_62() = 0;
    virtual void SetWorldImpl(bhkWorld* apWorld) = 0;
    virtual bhkWorld* GetWorldImpl() const = 0;

public:
    hkUint8 pad_030[0x360 - 0x30];
    hkRefPtr<hknpShape> spShapes[2];   // 0x360
    float fRadius;                     // 0x370
};

// Unnamed globals of the unit: the closest-points clearance bound, the hit tolerance bound and the closest-points
// query's filter info.  src: reasoned names (data)
extern const float fGoodPosCheckDepthS_uValue_str;
extern const float fGoodPosCastCheckDepthS_uValue_str;
extern unsigned int hknpBSCustomCollisionFilter_QueryFilterValueSC;
// Havok world scale (game units to Havok units)
extern float fBS2HkScaleSC_bhkCharacterController;

// src: PC_PDB_2019 0x141d98730
bool bhkCharacterController::CheckGoodPos(const NiPoint3& arPosition, const CheckGoodType& arCheckType, bool abCastToPoint)
{
    bool bBlocked = false;
    float fRadius = this->fRadius;
    if (spShapes[0] && spShapes[0]->getType() == hknpShapeType::CAPSULE)
        fRadius = spShapes[0]->m_convexRadius;
    const float fNearDistance = -0.9f * fRadius;
    const float fClearance = fNearDistance > -fGoodPosCheckDepthS_uValue_str ? fNearDistance : -fGoodPosCheckDepthS_uValue_str;
    const float fTolerance = -fNearDistance > fGoodPosCastCheckDepthS_uValue_str ? -fNearDistance : fGoodPosCastCheckDepthS_uValue_str;
    hknpBSWorld* pWorld = GetWorldImpl() ? GetWorldImpl()->spWorldNP.val() : 0;
    hknpShape* pShape = GetShape();
    if (pWorld && pShape)
    {
        bhkWorldReadScope kReadScope(pWorld);
        unsigned __int64 uiLayers = 0;
        if (arCheckType.bCheckDangerous)
            uiLayers |= 0x1c15000;
        if (arCheckType.bCheckActors)
            uiLayers |= 0x340000100ULL;
        if (arCheckType.bCheckGround)
            uiLayers |= 1ULL << 17;
        if (arCheckType.bCheckEnvironment)
            uiLayers |= 0x9c00220eU;
        CFilter charFilter = GetCollisionFilterInfo();
        hknpClosestPointsQuery goalPositionQuery(*pShape, fClearance);
        hknpBSCustomCollisionFilter customFilter(uiLayers, charFilter);
        goalPositionQuery.m_filterData.m_collisionFilterInfo = hknpBSCustomCollisionFilter_QueryFilterValueSC;
        goalPositionQuery.m_filter = &customFilter;
        hknpAnyHitCollector goalPositionCollector;
        hkTransformf currentTransf;
        GetTransformImpl(currentTransf);
        hkVector4f offsetPos;
        GetPositionImpl(offsetPos, true);
        hkVector4f goalPos;
        goalPos(0) = arPosition.x * fBS2HkScaleSC_bhkCharacterController;
        goalPos(1) = arPosition.y * fBS2HkScaleSC_bhkCharacterController;
        goalPos(2) = arPosition.z * fBS2HkScaleSC_bhkCharacterController;
        goalPos(3) = 0.0f;
        hkTransformf goalTransf = currentTransf;
        goalTransf.getTranslation().sub(offsetPos);
        goalTransf.getTranslation().add(goalPos);
        pWorld->getClosestPoints(goalPositionQuery, goalTransf, &goalPositionCollector);
        bBlocked = goalPositionCollector.hasHit();
        if (abCastToPoint && !goalPositionCollector.hasHit())
        {
            hknpShapeCastQuery pathToGoalQuery(*pShape, currentTransf.getTranslation(), goalTransf.getTranslation());
            pathToGoalQuery.m_filterData.m_collisionFilterInfo = charFilter.uiFilter;
            pathToGoalQuery.m_filter = pWorld->getCollisionFilter();
            if (arCheckType.bUseHitToleranceCheck)
                pathToGoalQuery.m_hitTolerance = fTolerance;
            hknpAnyHitCollector pathToGoalCollector;
            pWorld->castShape(pathToGoalQuery, currentTransf.getRotation(), &pathToGoalCollector, 0);
            bBlocked = pathToGoalCollector.hasHit();
        }
    }
    return !bBlocked;
}
}   // namespace ns_bhkCharacterController_CheckGoodPos

// @f4 0x141d990f0  bshavok/bhkCharacterController.cpp:3098
namespace ns_bhkCharacterController_SetBumperEnabled {
struct hknpShapeType
{
	enum Enum
	{
		DYNAMIC_COMPOUND = 8,
	};
};

class hknpShape : public hkReferencedObject
{
public:
	virtual hknpShapeType::Enum getType() const;
};

struct hknpShapeInstanceIdDiscriminant;

typedef hkHandle<short, 0x7fff, hknpShapeInstanceIdDiscriminant> hknpShapeInstanceId;

struct hknpShapeInstance
{
	enum Flags
	{
		IS_ENABLED = 1 << 6,
	};

	hknpShapeInstance(const hknpShapeInstance& other);

	unsigned int getFlags() const { return m_transform[0].getInt24W(); }
	void setFlags(int flags) { m_transform[0].setInt24W(flags); }
	bool isEnabled() const { return (getFlags() >> 6) & 1; }
	void setEnabled(bool enabled)
	{
		setFlags(enabled ? getFlags() | IS_ENABLED : getFlags() & ~IS_ENABLED);
	}
	const hknpShape* getShape() const { return m_shape.val(); }

	hkVector4f m_transform[4];
	hkVector4f m_scale;
	hkRefPtr<const hknpShape> m_shape;
	uint16_t m_shapeTag;
	uint16_t m_destructionTag;
	uint8_t m_padding[4];
	uint8_t m_isFree;
	uint8_t m_padding2[25];
};

class hknpDynamicCompoundShape : public hknpShape
{
public:
	struct InstanceIterator
	{
		const void* m_owner;
		union { int m_index; short m_id; };
	};

	hknpShapeInstanceId getId(const InstanceIterator& it) const { return hknpShapeInstanceId(it.m_id); }
	bool isValid(const InstanceIterator& it) const { return it.m_index != -1; }
	const hknpShapeInstance& getValue(const InstanceIterator& it) const { return m_instances[getId(it).m_value]; }
	void next(InstanceIterator& it) const
	{
		while (++it.m_index < m_numInstances)
		{
			if (!m_instances[getId(it).m_value].m_isFree)
				return;
		}
		it.m_index = -1;
	}
	InstanceIterator getShapeInstanceIterator() const { InstanceIterator it; it.m_owner = this; it.m_index = -1; next(it); return it; }

	void updateInstances(const hknpShapeInstanceId* ids, int numIds, const hknpShapeInstance* instances);

	char pad10[0x50];
	hknpShapeInstance* m_instances;
	int m_numInstances;
};

namespace bhkUtilFunctions
{
	unsigned int GetMaterialForShape(const hknpShape* apShape, unsigned int auiDefault);
}

extern unsigned int bhkCharacterController_uiBumperMaterialIDS;

class hknpBSWorld;
class bhkWorld
{
public:
	char pad0[0x60];
	hknpBSWorld* pWorld;
};

class bhkCharacterController
{
public:
	virtual void v00(); virtual void DeleteThis(); virtual void GetRTTI(); virtual void v03();
	virtual void v04(); virtual void IsSwitchNode(); virtual void IsFadeNode(); virtual void IsMultiBoundNode();
	virtual void IsGeometry(); virtual void IsTriStrips(); virtual void IsTriShape(); virtual void IsDynamicTriShape();
	virtual void IsSegmentedTriShape(); virtual void IsSubIndexTriShape(); virtual void IsNiGeometry(); virtual void IsNiTriBasedGeom();
	virtual void IsNiTriShape(); virtual void IsParticlesGeom(); virtual void IsParticleSystem(); virtual void IsLinesGeom();
	virtual void IsLight(); virtual void IsBhkNiCollisionObject(); virtual void IsBhkBlendCollisionObject(); virtual void IsBhkRigidBody();
	virtual void IsBhkLimitedHingeConstraint(); virtual void IsbhkNPCollisionObject(); virtual void CreateClone(); virtual void LoadBinary();
	virtual void LinkObject(); virtual void RegisterStreamables(); virtual void SaveBinary(); virtual void IsEqual();
	virtual void ProcessClone(); virtual void PostLinkObject(); virtual void StreamCanSkip(); virtual void GetStreamableRTTI();
	virtual void GetBlockAllocationSize(); virtual void GetGroup(); virtual void SetGroup(); virtual void IsNiControllerManager();
	virtual void SetSceneGraphObject(); virtual void UpdateWorldData(); virtual void Initialize(); virtual void Convert();
	virtual void LockMotionImpl(); virtual void CreateInstance(); virtual void AddToWorld(); virtual void RemoveFromWorld();
	virtual void SetCollisionFilterInfo(); virtual void GetKeepDistanceImpl(); virtual void InitPhysicsSystemImpl(); virtual void GetPositionImpl();
	virtual void SetPositionImpl(); virtual void GetPredictedPositionImpl(); virtual void ClearPreviousStepCachedDataImpl(); virtual void GetTransformImpl();
	virtual void SetTransformImpl(); virtual void GetLinearVelocityImpl(); virtual void SetLinearVelocityImpl(); virtual void CheckPenetrationImpl();
	virtual void IntegrateStepImpl(); virtual void FinishMoveImpl(); virtual void CheckSupportImpl(); virtual void SetWorldImpl();
	virtual bhkWorld* GetWorld();

	hknpShape* GetShape() const;
	bool IsInWorld() { bhkWorld* world = GetWorld(); return world && world->pWorld; }
	void SetBumperEnabled(bool abEnable);

	char pad8[0x438];
	bool bUseBumper;
	bool bHasBumper;
};

inline bool ShapeHasMaterial(const hknpShape* shape, unsigned int material)
{
	return bhkUtilFunctions::GetMaterialForShape(shape, 0xffffffff) == material;
}

// src: PC_PDB_2019 0x141d990f0
void bhkCharacterController::SetBumperEnabled(bool abEnable)
{
	if (!bHasBumper || bUseBumper == abEnable)
		return;
	bUseBumper = abEnable;
	hknpShape* shape = GetShape();
	if (!shape || shape->getType() != hknpShapeType::DYNAMIC_COMPOUND || !IsInWorld())
		return;
	hknpDynamicCompoundShape* compound = static_cast<hknpDynamicCompoundShape*>(shape);
	for (hknpDynamicCompoundShape::InstanceIterator it = compound->getShapeInstanceIterator(); compound->isValid(it); compound->next(it))
	{
		const hknpShapeInstance& instance = compound->getValue(it);
		if (ShapeHasMaterial(instance.getShape(), bhkCharacterController_uiBumperMaterialIDS) && instance.isEnabled() != abEnable)
		{
			hknpShapeInstanceId newId = compound->getId(it);
			hknpShapeInstance newInstance(instance);
			newInstance.setEnabled(abEnable);
			compound->updateInstances(&newId, 1, &newInstance);
		}
	}
}
}   // namespace ns_bhkCharacterController_SetBumperEnabled

// @f4 0x141d993f0  bshavok/bhkCharacterController.cpp:3315
#pragma push_macro("VSLOT")
namespace ns_bhkCharacterController_SetImmobile {
struct hknpBodyId
{
    hkUint32 m_serialAndIndex;
};

struct hknpMotionPropertiesId
{
    enum Preset
    {
        STATIC = 0,
        DYNAMIC,
        KEYFRAMED,
        FROZEN,
        DEBRIS,
        NUM_PRESETS
    };

    hknpMotionPropertiesId() {}
    hknpMotionPropertiesId(Preset aePreset) : m_value((hkUint16)aePreset) {}

    hkUint16 m_value;
};

extern const float real_3f800000;   // 1.0f
extern const float real_411cf5c3;   // default gravity

class hknpMotionProperties
{
public:
    hknpMotionProperties()
    {
        m_isExclusive = 0;
        setPreset(hknpMotionPropertiesId::DYNAMIC);
    }

    void setPreset(hknpMotionPropertiesId::Preset preset, float gravity = real_411cf5c3, float unitScale = real_3f800000);

    hkUint32 m_isExclusive;   // 00
    hkUint8 pad04[0x40 - 0x04];
};

class hknpMotionPropertiesLibrary
{
public:
    hknpMotionPropertiesId addEntry(const hknpMotionProperties& motionProperties);
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
    void acquireWriteAccess();
    void releaseWriteAccess();

    struct WriteScope
    {
        WriteScope(hknpThreadSafetyCheck* apCheck) : m_pCheck(apCheck) { m_pCheck->acquireWriteAccess(); }
        ~WriteScope() { m_pCheck->releaseWriteAccess(); }
        hknpThreadSafetyCheck* m_pCheck;
    };

    struct ReadScope
    {
        ReadScope(hknpThreadSafetyCheck* apCheck) : m_pCheck(apCheck) { m_pCheck->acquireReadAccess(); }
        ~ReadScope() { m_pCheck->releaseReadAccess(); }
        hknpThreadSafetyCheck* m_pCheck;
    };

    hkUint8 m_data[0x28];
};

class hknpWorld
{
public:
    __forceinline hknpMotionPropertiesLibrary* accessMotionPropertiesLibrary()
    {
        hknpThreadSafetyCheck::WriteScope scope(&m_threadSafetyCheck);
        m_threadSafetyCheck.acquireReadAccess();
        m_threadSafetyCheck.releaseReadAccess();
        return m_motionPropertiesLibrary;
    }

    void setBodyMotionProperties(hknpBodyId bodyId, hknpMotionPropertiesId motionPropertiesId);

    hkUint8 pad000[0x5d0];
    hknpMotionPropertiesLibrary* m_motionPropertiesLibrary;   // 5D0
    hkUint8 pad5d8[0x690 - 0x5d8];
    hknpThreadSafetyCheck m_threadSafetyCheck;                // 690
};

// stand-in for the Bethesda hknpWorld subclass
class hknpBSWorld : public hknpWorld
{
public:
    void hknpBSWorld_markForWrite();   // markForWrite
    void hknpBSWorld_markForRead();   // markForRead
    void hknpBSWorld_unmarkForWrite();   // unmarkForWrite
    void hknpBSWorld_unmarkForRead();   // unmarkForRead
};

extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

// stand-in for the scoped hknpBSWorld access lock (same form as verified 0x141dc7b90 / 0x141dcb240)
class bhkWorldLock
{
public:
    enum LockType
    {
        kRead = 0,
        kWrite = 1,
        kNone = 2
    };

    void Lock()
    {
        if (eType == kRead)
            pWorld->hknpBSWorld_markForRead();
        else
            pWorld->hknpBSWorld_markForWrite();
    }

    bhkWorldLock(hknpBSWorld* apWorld, LockType aeType) : pWorld(apWorld), eType(aeType)
    {
        if (!bhkAutoWorldMark_UseEmptyMarks)
        {
            if (pWorld)
                Lock();
        }
        else
        {
            pWorld = 0;
            eType = kNone;
        }
    }

    ~bhkWorldLock()
    {
        if (pWorld)
        {
            if (eType == kRead)
                pWorld->hknpBSWorld_unmarkForRead();
            else
                pWorld->hknpBSWorld_unmarkForWrite();
        }
    }

    hknpBSWorld* pWorld;
    LockType eType;
};

#define VSLOT(n) virtual void VirtualSlot##n();

class bhkCharacterController
{
public:
    VSLOT(00) VSLOT(01) VSLOT(02) VSLOT(03) VSLOT(04) VSLOT(05) VSLOT(06) VSLOT(07) VSLOT(08) VSLOT(09)
    VSLOT(10) VSLOT(11) VSLOT(12) VSLOT(13) VSLOT(14) VSLOT(15) VSLOT(16) VSLOT(17) VSLOT(18) VSLOT(19)
    VSLOT(20) VSLOT(21) VSLOT(22) VSLOT(23) VSLOT(24) VSLOT(25) VSLOT(26) VSLOT(27) VSLOT(28) VSLOT(29)
    VSLOT(30) VSLOT(31) VSLOT(32) VSLOT(33) VSLOT(34) VSLOT(35) VSLOT(36) VSLOT(37) VSLOT(38) VSLOT(39)
    VSLOT(40) VSLOT(41) VSLOT(42) VSLOT(43) VSLOT(44) VSLOT(45) VSLOT(46) VSLOT(47) VSLOT(48) VSLOT(49)
    VSLOT(50) VSLOT(51) VSLOT(52) VSLOT(53) VSLOT(54) VSLOT(55) VSLOT(56) VSLOT(57) VSLOT(58) VSLOT(59)
    VSLOT(60) VSLOT(61) VSLOT(62) VSLOT(63) VSLOT(64)
    virtual void GetBodyId(hknpBodyId& arBodyId) const;   // slot 65 (+0x208)

    void SetImmobile(bool abImmobile);
    hknpBSWorld* bhkNPCollisionObject_AccessWorld();   // bhkNPCollisionObject::AccessWorld
};

// src: PC_PDB_2019 0x141d993f0
void bhkCharacterController::SetImmobile(bool abImmobile)
{
    hknpBodyId bodyId;
    GetBodyId(bodyId);
    hknpBSWorld* pWorld = bhkNPCollisionObject_AccessWorld();
    if (bodyId.m_serialAndIndex != 0x7fffffff && pWorld)
    {
        bhkWorldLock lock(pWorld, bhkWorldLock::kWrite);
        hknpMotionPropertiesId motionPropertiesId = hknpMotionPropertiesId::KEYFRAMED;
        if (abImmobile)
        {
            hknpMotionProperties motionProperties;
            motionProperties.setPreset(hknpMotionPropertiesId::STATIC);
            motionProperties.m_isExclusive = 0;
            motionPropertiesId = pWorld->accessMotionPropertiesLibrary()->addEntry(motionProperties);
        }
        pWorld->setBodyMotionProperties(bodyId, motionPropertiesId);
    }
}
}   // namespace ns_bhkCharacterController_SetImmobile
#pragma pop_macro("VSLOT")

// @f4 0x141d99570  bshavok/bhkCharacterController.cpp:1403
namespace ns_bhkCharacterController_SetBSReference {
struct hknpBodyId
    : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdBaseDiscriminant> {};

class hknpThreadSafetyCheck {
public:
  void acquireReadAccess() throw();
  void releaseReadAccess() throw();
  void acquireWriteAccess() throw();
  void releaseWriteAccess() throw();
};

class hknpBodyManager {
public:
  struct PropertyBuffer {
    int m_bufferSize;
    hkArray<hkUint32> m_occupancy;
    int m_numBits;
    void *m_properties;
  };
  char pad00[0x48];
  hkMap<unsigned short, PropertyBuffer *> m_propertyMap;

  template <typename T>
  __forceinline T *getProperty(hknpBodyId bodyId, unsigned short key) const {
    PropertyBuffer *buffer = m_propertyMap.getWithDefault(key, 0);
    if (buffer && (unsigned)buffer->m_numBits > bodyId.value() &&
        ((buffer->m_occupancy[(int)bodyId.value() >> 5] >>
          ((int)bodyId.value() & 0x1f)) & 1))
      return &static_cast<T *>(buffer->m_properties)[bodyId.value()];
    return 0;
  }
  template <typename T>
  void setProperty(hknpBodyId bodyId, unsigned short key, const T &value) throw();
};

class hknpWorld {
public:
  char pad000[0x10];
  hknpBodyManager m_bodyManager;
  char pad[0x690 - 0x10 - sizeof(hknpBodyManager)];
  mutable hknpThreadSafetyCheck m_check;

  struct ReadAccess {
    hknpThreadSafetyCheck &check;
    __forceinline ReadAccess(hknpThreadSafetyCheck &c) throw() : check(c) { check.acquireReadAccess(); }
    __forceinline ~ReadAccess() throw() { check.releaseReadAccess(); }
  };
  struct WriteAccess {
    hknpThreadSafetyCheck &check;
    __forceinline WriteAccess(hknpThreadSafetyCheck &c) throw() : check(c) { check.acquireWriteAccess(); }
    __forceinline ~WriteAccess() throw() { check.releaseWriteAccess(); }
  };
  template <typename T>
  __forceinline T *getBodyProperty(hknpBodyId bodyId, unsigned short key) const {
    ReadAccess access(m_check);
    return m_bodyManager.getProperty<T>(bodyId, key);
  }
  template <typename T>
  __forceinline void setBodyProperty(hknpBodyId bodyId, unsigned short key, const T &value) {
    WriteAccess access(m_check);
    m_bodyManager.setProperty<T>(bodyId, key, value);
  }
};
class hknpBSWorld : public hknpWorld {};

extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;
extern void hknpBSWorld_markForWrite(const hknpBSWorld *) throw();
extern void hknpBSWorld_unmarkForWrite(const hknpBSWorld *) throw();
extern void hknpBSWorld_unmarkForRead(const hknpBSWorld *) throw();

class WorldLock {
  enum Mode { Read, Write, None };
  hknpBSWorld *world;
  Mode mode;

public:
  explicit WorldLock(hknpBSWorld *w, Mode access = Write) throw()
      : world(w), mode(access) {
    if (!bhkAutoWorldMark_UseEmptyMarks) {
      if (world) {
        if (mode == Write)
          hknpBSWorld_markForWrite(world);
      }
    } else {
      world = 0;
      mode = None;
    }
  }
  ~WorldLock() throw() {
    if (world) {
      if (mode == Read)
        hknpBSWorld_unmarkForRead(world);
      else
        hknpBSWorld_unmarkForWrite(world);
    }
  }
};

class bhkWorld {
public:
  char pad00[0x60];
  hknpBSWorld *spWorldNP;
};

class bhkCharacterController {
public:
  virtual void Virtual00();
  virtual void DeleteThis();
  virtual void GetRTTI();
  virtual void Virtual03();
  virtual void Virtual04();
  virtual void IsSwitchNode();
  virtual void IsFadeNode();
  virtual void IsMultiBoundNode();
  virtual void IsGeometry();
  virtual void IsTriStrips();
  virtual void IsTriShape();
  virtual void IsDynamicTriShape();
  virtual void IsSegmentedTriShape();
  virtual void IsSubIndexTriShape();
  virtual void IsNiGeometry();
  virtual void IsNiTriBasedGeom();
  virtual void IsNiTriShape();
  virtual void IsParticlesGeom();
  virtual void IsParticleSystem();
  virtual void IsLinesGeom();
  virtual void IsLight();
  virtual void IsBhkNiCollisionObject();
  virtual void IsBhkBlendCollisionObject();
  virtual void IsBhkRigidBody();
  virtual void IsBhkLimitedHingeConstraint();
  virtual void IsbhkNPCollisionObject();
  virtual void CreateClone();
  virtual void LoadBinary();
  virtual void LinkObject();
  virtual void RegisterStreamables();
  virtual void SaveBinary();
  virtual void IsEqual();
  virtual void ProcessClone();
  virtual void PostLinkObject();
  virtual void StreamCanSkip();
  virtual void GetStreamableRTTI();
  virtual void GetBlockAllocationSize();
  virtual void GetGroup();
  virtual void SetGroup();
  virtual void IsNiControllerManager();
  virtual void SetSceneGraphObject();
  virtual void UpdateWorldData();
  virtual void Initialize();
  virtual void Convert();
  virtual void LockMotionImpl();
  virtual void CreateInstance();
  virtual void AddToWorld();
  virtual void RemoveFromWorld();
  virtual void SetCollisionFilterInfo();
  virtual void GetKeepDistanceImpl();
  virtual void InitPhysicsSystemImpl();
  virtual void GetPositionImpl();
  virtual void SetPositionImpl();
  virtual void GetPredictedPositionImpl();
  virtual void ClearPreviousStepCachedDataImpl();
  virtual void GetTransformImpl();
  virtual void SetTransformImpl();
  virtual void GetLinearVelocityImpl();
  virtual void SetLinearVelocityImpl();
  virtual void CheckPenetrationImpl();
  virtual void IntegrateStepImpl();
  virtual void FinishMoveImpl();
  virtual void CheckSupportImpl();
  virtual void SetWorldImpl();
  virtual bhkWorld *GetbhkWorld() throw();
  virtual hknpBodyId GetBodyId() throw();
  void SetBSReference(unsigned int aiKey, void *apObject);
};

// src: PC_PDB_2019 0x141d99570
void bhkCharacterController::SetBSReference(unsigned int aiKey, void *apObject) {
  hknpBodyId bodyId = GetBodyId();
  hknpBSWorld *world = GetbhkWorld() ? GetbhkWorld()->spWorldNP : 0;
  WorldLock lock(world);
  if (world && bodyId.isValid()) {
    if (!world->getBodyProperty<void *>(bodyId, (unsigned short)aiKey)) {
      world = GetbhkWorld()->spWorldNP;
      world->setBodyProperty<void *>(bodyId, (unsigned short)aiKey, apObject);
    }
  }
}
}   // namespace ns_bhkCharacterController_SetBSReference

// @f4 0x141d9b8d0  bshavok/bhkCharacterController.cpp:3031
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_bhkCharacterController_RemoveCharConWorldObjFrom3D {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

template <class T> class NiPointer {
public:
  T *m_pObject;
  NiPointer(T *object = 0) : m_pObject(object) {
    if (object)
      object->IncRefCount();
  }
  NiPointer(const NiPointer &rhs) : m_pObject(rhs.m_pObject) {
    if (m_pObject)
      m_pObject->IncRefCount();
  }
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  T *operator->() const { return m_pObject; }
  bool operator!=(const NiPointer &rhs) const {
    return m_pObject != rhs.m_pObject;
  }
  operator T *() const { return m_pObject; }
  void reset() {
    T *old = m_pObject;
    if (old) {
      m_pObject = 0;
      old->DecRefCount();
    }
  }
};
class NiNode;
class NiAVObject;
class BSDynamicTriShape;
class BSFadeNode;
class BSGeometry;
class BSLines;
class BSMultiBoundNode;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class BSTriShape;
class NiCloningProcess;
class NiControllerManager;
class NiGeometry;
class NiLight;
class NiNode;
class NiObjectGroup;
class NiParticleSystem;
class NiParticles;
class NiRTTI;
class NiStream;
class NiSwitchNode;
class NiTriBasedGeom;
class NiTriShape;
class NiTriStrips;
struct bhkBlendCollisionObject;
struct bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
struct bhkNiCollisionObject;
struct bhkRigidBody;

class NiObject : public NiRefObject {
public:
  virtual ~NiObject();
  virtual NiRTTI const *GetRTTI() const;
  virtual NiNode *IsNode();
  virtual NiNode const *IsNode() const;
  virtual NiSwitchNode *IsSwitchNode();
  virtual BSFadeNode *IsFadeNode();
  virtual BSMultiBoundNode *IsMultiBoundNode();
  virtual BSGeometry *IsGeometry();
  virtual NiTriStrips *IsTriStrips();
  virtual BSTriShape *IsTriShape();
  virtual BSDynamicTriShape *IsDynamicTriShape();
  virtual BSSegmentedTriShape *IsSegmentedTriShape();
  virtual BSSubIndexTriShape *IsSubIndexTriShape();
  virtual NiGeometry *IsNiGeometry();
  virtual NiTriBasedGeom *IsNiTriBasedGeom();
  virtual NiTriShape *IsNiTriShape();
  virtual NiParticles *IsParticlesGeom();
  virtual NiParticleSystem *IsParticleSystem();
  virtual BSLines *IsLinesGeom();
  virtual NiLight *IsLight();
  virtual bhkNiCollisionObject *IsBhkNiCollisionObject();
  virtual bhkBlendCollisionObject *IsBhkBlendCollisionObject();
  virtual bhkRigidBody *IsBhkRigidBody() const;
  virtual bhkLimitedHingeConstraint *IsBhkLimitedHingeConstraint();
  virtual bhkNPCollisionObject *IsbhkNPCollisionObject();
  virtual NiObject *CreateClone(NiCloningProcess &__formal);
  virtual void LinkObject(NiStream &__formal);
  virtual void unresolved_vfunc_28();
  virtual bool RegisterStreamables(NiStream &stream);
  virtual void SaveBinary(NiStream &__formal);
  virtual bool IsEqual(NiObject *pObject);
  virtual void ProcessClone(NiCloningProcess &kCloning);
  virtual unsigned int GetBlockAllocationSize() const;
  virtual void PostLinkObject(NiStream &__formal);
  virtual NiRTTI const *GetStreamableRTTI() const;
  virtual void SetGroup(NiObjectGroup *__formal);
  virtual NiObjectGroup *GetGroup() const;
  virtual NiControllerManager *IsNiControllerManager();
  virtual void unresolved_vfunc_39();
};
class NiTimeController;
class NiExtraDataContainer;
class NiObjectNET : public NiObject {
public:
  BSFixedString m_kName;
  NiTimeController* m_spControllers;
  NiExtraDataContainer* pExtra;
  NiExtraData *GetExtraData(const BSFixedString &) const;
};
class NiCollisionObject : public NiObject {
public:
  virtual void SetSceneGraphObject(NiAVObject *apSceneObject);
  NiAVObject *m_pkSceneObject;
};
class NiAVObject : public NiObjectNET {
public:
  NiNode *m_pkParent;
  char m_kLocal[0x40], m_kWorld[0x40], m_kWorldBound[0x10],
      m_kPreviousWorld[0x40];
  NiPointer<NiCollisionObject> m_spCollisionObject;
  void DetachFromScenegraph();
};
template <class T> class NiTNewInterface {};
template <class T, class Policy = NiTNewInterface<T>> class NiTArray {
public:
  virtual ~NiTArray();
  void Compact();
  T *m_pBase;
  unsigned short m_usMaxSize, m_usSize, m_usESize, m_usGrowBy;
};
class NiNode : public NiAVObject {
public:
  unsigned __int64 m_uFlags, uiUserData;
  float fFadeAmount;
  unsigned char eMultType, cMeshLODFadingLevel, ucCurrentMeshLODLevel,
      ucPreviousMeshLODLevel;
  NiTArray<NiPointer<NiAVObject>> m_kChildren;
};
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> AllocatorFunctor;
  BSScrapArray() {}
  explicit BSScrapArray(unsigned count) {
    InitialReserve(AllocatorFunctor(this), count, sizeof(T));
  }
  ~BSScrapArray() {
    T *first = static_cast<T *>(data);
    if (first) {
      if (size) {
        size_t count = size;
        do {
          first->~T();
          ++first;
        } while (--count);
      }
      Deallocate();
      size = 0;
    }
  }
  T &operator[](unsigned index) { return static_cast<T *>(data)[index]; }
  template <class U> void append(U *object) {
    unsigned index;
    {
      AllocatorFunctor allocator(this);
      index = AddUninitialized(allocator, capacity, sizeof(T));
    }
    if (index != ~0u)
      new (&(*this)[index]) T(object);
  }
};
struct FindCharacterWorldObjFunctor {
  BSScrapArray<NiPointer<NiCollisionObject>> worldObjects;
  NiPointer<NiCollisionObject> character;
  bool foundCharacter, foundWorld;
  FindCharacterWorldObjFunctor() : foundCharacter(false), foundWorld(false) {
    worldObjects.SetAllocSize(
        BSScrapArray<NiPointer<NiCollisionObject>>::AllocatorFunctor(
            &worldObjects),
        worldObjects.capacity, 15, sizeof(character));
  }
};
class BSBoneMap : public NiExtraData {
public:
  bool RemoveBone(const BSFixedString &);
};
class BSFlattenedBoneTree {
public:
  static bool RemoveAVObjectFromScenegraph(NiNode *, NiAVObject *);
};
extern int BSVisit_TraverseScenegraphNPCollision_FindCharacterWorldObjFunctor(NiAVObject *, FindCharacterWorldObjFunctor &);
extern BSFixedString BSBoneMap_TagS;
class bhkCharacterController {
public:
  static void RemoveCharConWorldObjFrom3D(NiAVObject &ar3d);
};
// src: PC_PDB_2019 0x141d9b8d0
void bhkCharacterController::RemoveCharConWorldObjFrom3D(NiAVObject &ar3d) {
  FindCharacterWorldObjFunctor functor;
  BSVisit_TraverseScenegraphNPCollision_FindCharacterWorldObjFunctor(&ar3d, functor);
  const unsigned count = functor.worldObjects.size;
  BSScrapArray<NiPointer<NiAVObject>> controllerAvObjA(count + 1);
  if (functor.character)
    controllerAvObjA.append(functor.character->m_pkSceneObject);
  for (unsigned i = 0; i < functor.worldObjects.size; ++i)
    if (functor.worldObjects[i])
      controllerAvObjA.append(functor.worldObjects[i]->m_pkSceneObject);

  NiNode *root = ar3d.IsNode();
  BSBoneMap *boneMap =
      static_cast<BSBoneMap *>(ar3d.GetExtraData(BSBoneMap_TagS));
  for (unsigned i = 0; i < controllerAvObjA.size; ++i) {
    unsigned index = i;
    if (controllerAvObjA[index]->m_pkParent) {
      if (boneMap)
        boneMap->RemoveBone(controllerAvObjA[index]->m_kName);
      BSFlattenedBoneTree::RemoveAVObjectFromScenegraph(
          root, controllerAvObjA[index]);
      controllerAvObjA[index]->DetachFromScenegraph();
    } else {
      controllerAvObjA[index]->m_spCollisionObject->SetSceneGraphObject(0);
      NiAVObject *object = controllerAvObjA[index];
      object->m_spCollisionObject.reset();
      if (object->m_spCollisionObject &&
          object->m_spCollisionObject->m_pkSceneObject != object)
        object->m_spCollisionObject->SetSceneGraphObject(object);
    }
  }
  if (root) {
    NiTArray<NiPointer<NiAVObject>> &children = root->m_kChildren;
    children.Compact();
    while (children.m_usSize > 0) {
      if (children.m_pBase[children.m_usSize - 1] != NiPointer<NiAVObject>(0))
        break;
      --children.m_usSize;
    }
  }
}
}   // namespace ns_bhkCharacterController_RemoveCharConWorldObjFrom3D
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x141d9bc60  bshavok/bhkCharacterController.cpp:2897
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_bhkCharacterController_ProcessHurtfulBody {
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

class bhkNPCollisionObject;
class hknpBSWorld;
class bhkCharacterController;

struct hknpBodyId {
  unsigned int value;
};

class hkContactPoint {
public:
  hkVector4f m_position;
  hkVector4f m_separatingNormal;
};

class CFilter {
public:
  CFilter() {}
  CFilter(const CFilter &o) : filter(o.filter) {}
  unsigned int GetCollisionLayer() const { return filter & 0x7f; }
  unsigned int filter;
};

template <class T> class NiPointer {
public:
  T *m_pObject;
  NiPointer &operator=(T *);
};

// Both contact vectors are stored aligned, and the record occupies 64 bytes.
struct __declspec(align(16)) DamageImpactData {
  DamageImpactData();
  static void *operator new(size_t size);
  NiPoint3A kLocation;
  NiPoint3A kNormal;
  NiPoint3A kVelocity;
  NiPointer<bhkNPCollisionObject> spColObj;
};


struct MapEntry {
  bhkNPCollisionObject *key;
  DamageImpactData *value;
  MapEntry *next;
};

template <class Entry> struct ScatterTable {
  unsigned int reserved;
  unsigned int capacity;
  unsigned int free;
  unsigned int freeCount;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
};

namespace BSCRC32 {
void GenerateCRC(unsigned int &crc, unsigned int data, unsigned int initial);
void GenerateCRC(unsigned int &crc, unsigned __int64 data,
                 unsigned int initial);
} // namespace BSCRC32
class bhkNPCollisionObject {
public:
  static bhkNPCollisionObject *Getbhk(const hknpBSWorld *, const hknpBodyId &);
  CFilter GetCollisionFilterInfo() const;
  bool GetLinearVelocity(hkVector4f &) const;
};
enum COL_LAYER { L_CHARCONTROLLER = 0x1e };
// The anonymous layer lookup writes the controller layer through its reference.
extern bool GetCharacterBumperLayer(COL_LAYER &layer);
// SetAt takes the table kernel following the map policy. Both table calls use
// that same receiver.
extern bool BSTScatterTableKernel_SetAt_DamageImpactData(ScatterTable<MapEntry> *self, MapEntry *table,
                          unsigned int hash, bhkNPCollisionObject *const &key,
                          DamageImpactData *const &value,
                          NoOpPreviousValueFunctor &handler);
extern void BSTScatterTableBase_Rehash_DamageImpactData(ScatterTable<MapEntry> *self);

extern float fHk2BSScaleSC_bhkCharacterController;
extern const hkVector4f hkVector4fComparison_maskToComparison_4_bhkCharacterController, hkVector4fComparison_maskToComparison_8_bhkCharacterController, hkVector4fComparison_maskToComparison_16_bhkCharacterController;
extern __m128 vHk2BSScaleSC_bhkCharacterController;

class bhkWorld {
public:
  char worldState[0x60];
  hkRefPtr<hknpBSWorld> spWorldNP;
};

class bhkCharacterController {
public:
  struct Methods {
    void *methods[64];
    bhkWorld *(*GetWorldImpl)(const bhkCharacterController *);
  };
  Methods *methods;
  void GetLinearVelocity(NiPoint3 &) const;
  void ProcessHurtfulBody(const hknpBodyId &arBodyId,
                          const hkContactPoint &arContactPointC);
  char controllerState[0x390 - sizeof(Methods *)];
  NiPointer<bhkNPCollisionObject> spSupportBody;
  float fBumpedForce;
  NiPointer<bhkNPCollisionObject> spBumpedBody;
  NiPointer<bhkNPCollisionObject> spBumpedCharCollisionObject;
  struct BodyTimers {
    void *policy;
    ScatterTable<SetEntry> table;
  } BumpedBodyIdExpirationM;
  void *pUserData;
  struct ImpactMap {
    void *policy;
    ScatterTable<MapEntry> table;
  } DamageImpacts;
};

static __forceinline unsigned objectHash(bhkNPCollisionObject *object) {
  unsigned crc;
  BSCRC32::GenerateCRC(crc, reinterpret_cast<unsigned __int64>(object), 0);
  return crc;
}

static __forceinline float component(const __m128 &v, __m128 mask) {
  __m128 a = _mm_and_ps(mask, v);
  __m128 b = _mm_or_ps(_mm_shuffle_ps(a, a, 0x4e), a);
  return _mm_cvtss_f32(_mm_or_ps(_mm_shuffle_ps(b, b, 0xb1), b));
}

static __forceinline NiPoint3 worldVelocity(__m128 linVel) {
  NiPoint3 velocity;
  velocity.x = component(linVel, hkVector4fComparison_maskToComparison_4_bhkCharacterController.m_quad) * fHk2BSScaleSC_bhkCharacterController;
  velocity.y = component(linVel, hkVector4fComparison_maskToComparison_8_bhkCharacterController.m_quad) * fHk2BSScaleSC_bhkCharacterController;
  velocity.z = component(linVel, hkVector4fComparison_maskToComparison_16_bhkCharacterController.m_quad) * fHk2BSScaleSC_bhkCharacterController;
  return velocity;
}

static __forceinline MapEntry *
findImpact(const ScatterTable<MapEntry> &impacts,
           bhkNPCollisionObject *const &pcolObj) {
  MapEntry *result = 0;
  const unsigned crc = objectHash(pcolObj);
  MapEntry *entries = impacts.entries;
  if (entries) {
    MapEntry *e = entries + (crc & (impacts.capacity - 1));
    if (e && e->next) {
      do {
        if (e->key == pcolObj) {
          result = e;
          break;
        }
        e = e->next;
      } while (e && e != impacts.sentinel);
    }
  }
  return result;
}

// src: PC_PDB_2019 0x141d9bc60
void bhkCharacterController::ProcessHurtfulBody(
    const hknpBodyId &arBodyId, const hkContactPoint &arContactPointC) {
  bhkNPCollisionObject *key = bhkNPCollisionObject::Getbhk(
      methods->GetWorldImpl(this)->spWorldNP.val(), arBodyId);
  bhkNPCollisionObject *const pcolObj = key;
  if (!pcolObj || pcolObj == spSupportBody.m_pObject)
    return;
  {
    unsigned int id = arBodyId.value;
    unsigned int crc;
    BSCRC32::GenerateCRC(crc, id, 0);
    if (BumpedBodyIdExpirationM.table.entries) {
      SetEntry *e = BumpedBodyIdExpirationM.table.entries +
                    (crc & (BumpedBodyIdExpirationM.table.capacity - 1));
      if (e && e->next) {
        do {
          if (e->key == id)
            return;
          e = e->next;
        } while (e && e != BumpedBodyIdExpirationM.table.sentinel);
      }
    }
  }
  unsigned int layer = pcolObj->GetCollisionFilterInfo().GetCollisionLayer();
  {
    COL_LAYER echaracterBumperLayer = L_CHARCONTROLLER;
    GetCharacterBumperLayer(echaracterBumperLayer);
    if (layer == L_CHARCONTROLLER || layer == echaracterBumperLayer)
      return;
  }
  hkVector4f linVel;
  pcolObj->GetLinearVelocity(linVel);
  NiPoint3 velocity = worldVelocity(linVel.m_quad);
  float lenSq = velocity.Dot(velocity);
  if (lenSq > 0.0f) {
    {
      NiPoint3 currentVelocity(NiPoint3::ZERO);
      GetLinearVelocity(currentVelocity);
      float dot = currentVelocity.Dot(velocity);
      float scale = 1.0f / lenSq;
      NiPoint3 projection = velocity;
      projection *= dot;
      projection *= scale;
      if (projection.Dot(velocity) > 0.0f) {
        velocity -= projection;
        lenSq = velocity.Dot(velocity);
      }
    }
    if (lenSq > 0.0f) {
      ScatterTable<MapEntry> &impacts = DamageImpacts.table;
      MapEntry *match = findImpact(impacts, pcolObj);
      DamageImpactData *phit;
      if (!match || !(phit = match->value)) {
        DamageImpactData *value = new DamageImpactData();
        phit = value;
        NoOpPreviousValueFunctor handler;
        const unsigned hash = objectHash(pcolObj);
        while (!BSTScatterTableKernel_SetAt_DamageImpactData(&impacts, impacts.entries, hash, key, value,
                              handler))
          BSTScatterTableBase_Rehash_DamageImpactData(&impacts);
      }
      phit->spColObj = pcolObj;
      _mm_store_ps(
          &phit->kLocation.x,
          _mm_mul_ps(arContactPointC.m_position.m_quad, vHk2BSScaleSC_bhkCharacterController));
      _mm_store_ps(
          &phit->kNormal.x,
          _mm_mul_ps(arContactPointC.m_separatingNormal.m_quad, vHk2BSScaleSC_bhkCharacterController));
      phit->kVelocity = velocity;
    }
  }
}
}   // namespace ns_bhkCharacterController_ProcessHurtfulBody
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x141d9faf0  bshavok/bhkCharacterController.cpp:724
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
namespace ns_AddBumperShape {
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS

class bhkNPCollisionObject {
public:
    unsigned char collisionState[0x10];
    NiAVObject *m_pkSceneObject;
    const class hknpShape *GetShape() const;
};
class hkRefCountedProperties {
    hkArrayBase<void *> m_entries;
public:
    enum ReferenceCountHandling { ADD_REFERENCE };
    hkRefCountedProperties();
    void *operator new(size_t n) { return hkMemoryRouter::getInstance().heap().blockAlloc(int(n)); }
};
extern void hkRefCountedProperties_addPropertyInternal(hkRefCountedProperties *self, unsigned short propertyKey,
                          hkReferencedObject *propertyObject, hkRefCountedProperties::ReferenceCountHandling referenceHandling);
class __declspec(align(16)) hknpShape : public hkReferencedObject {
public:
    struct MassConfig;
    enum Type { CAPSULE = 3, COMPOUND = 8, SCALED_CONVEX = 11 };
    enum ScaleMode { SCALE_SURFACE };
    virtual Type getType() const;
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits, m_dispatchType;
    float m_convexRadius;
    hkUlong m_userData;
    hkRefCountedProperties *m_properties;
    unsigned char padding[8];

    __forceinline void setMaterialProperties(hkReferencedObject *properties) {
        if (!m_properties)
            m_properties = new hkRefCountedProperties;
        hkRefCountedProperties_addPropertyInternal(m_properties, 0xf601, properties, hkRefCountedProperties::ADD_REFERENCE);
    }
};
class hknpCapsuleShape : public hknpShape {
public:
    unsigned char polytopeData[32];
    hkVector4f m_a, m_b;
};
class hknpScaledConvexShapeBase : public hknpShape {
public:
    const hknpShape *m_coreShape;
    int m_coreShapeSize;
    hkVector4f m_scale, m_translation;
};
struct hknpShapeInstance {
    hkTransformf m_transform;
    hkVector4f m_scale;
    hkRefPtr<const hknpShape> m_shape;
    unsigned short m_shapeTag, m_destructionTag;
    unsigned char m_padding[30];

    __forceinline hknpShapeInstance()
        : m_transform(hkTransformf::getIdentity()), m_scale(hkVector4f::getConstant<HK_QUADREAL_1>()),
          m_shapeTag(0xffff), m_destructionTag(0xffff) {
        m_transform.getColumn(0).setInt24W(0x40);
        hkString::memSet(m_padding, 0, sizeof(m_padding));
    }
    hknpShapeInstance &operator=(const hknpShapeInstance &);
    void setShape(const hknpShape *);
    void setScale(const hkVector4f &, hknpShape::ScaleMode mode = hknpShape::SCALE_SURFACE);
    void setFlag(int mask, bool enabled) {
        int flags = m_transform.getColumn<0>().getInt24W();
        if (enabled)
            flags |= mask;
        else
            flags &= ~mask;
        m_transform.getColumn(0).setInt24W(flags);
    }
    bool isEmpty() const { return m_padding[4] != 0; }
};
typedef hkHandle<short, 0x7fff, struct hknpShapeInstanceIdDiscriminant> hknpShapeInstanceId;
struct ShapeInstances {
    hkArray<hknpShapeInstance> m_elements;
    int m_firstFree;
    struct Iterator {
        const ShapeInstances &instances;
        int index;
        Iterator(const ShapeInstances &source) : instances(source), index(-1) { next(); }
        __forceinline void next() {
            for (;;) {
                int slot = ++index;
                if (slot >= instances.m_elements.getSize()) {
                    index = -1;
                    return;
                }
                if (!instances.m_elements[hknpShapeInstanceId(index).value()].isEmpty())
                    return;
            }
        }
        const hknpShapeInstance &getValue() const {
            return instances.m_elements[hknpShapeInstanceId(index).value()];
        }
    };
};
class hknpCompoundShape : public hknpShape {
public:
    unsigned char compositeState[0x30];
    ShapeInstances m_instances;
    hkAabb m_aabb;
    hkBool m_isMutable;
    hkUint64 m_mutationSignals[3];
};
struct hknpCompoundShapeCinfo {
    const hknpShapeInstance *m_instances;
    int m_numInstances, m_capacity;
    bool m_isMutable;
    const hknpShape::MassConfig *m_massConfig;
    hknpShapeInstanceId *m_instanceIdsOut;
    hknpCompoundShapeCinfo(const hknpShapeInstance *, int, const hknpShape::MassConfig * = 0);
};
class hknpDynamicCompoundShapeData;
class hknpDynamicCompoundShape : public hknpCompoundShape {
    hknpDynamicCompoundShapeData* m_boundingVolumeData;
public:
    hknpDynamicCompoundShape(const hknpCompoundShapeCinfo &);
};
class hknpBSMaterial : public hkReferencedObject {
public:
    unsigned m_uiFilterInfo, m_uiMaterialCRC;
    hknpBSMaterial(unsigned filter, unsigned crc) : m_uiFilterInfo(filter), m_uiMaterialCRC(crc) {}
    hknpBSMaterial(const hknpBSMaterial &other)
        : m_uiFilterInfo(other.m_uiFilterInfo), m_uiMaterialCRC(other.m_uiMaterialCRC) {}
};
class hknpBSMaterialProperties : public hkReferencedObject {
public:
    hkArray<hknpBSMaterial> m_MaterialA;
    virtual ~hknpBSMaterialProperties();
};

template<class T> class hkLocalArray : public hkArray<T> {
    T *m_localMemory;
    int m_initialCapacity;
public:
    __forceinline hkLocalArray(int count) : m_initialCapacity(count) {
        this->m_data = hkAllocateStack<T>(count);
        m_localMemory = this->m_data;
        this->m_capacityAndFlags = count | this->DONT_DEALLOCATE_FLAG;
    }
    __forceinline ~hkLocalArray() {
        if (m_localMemory == this->m_data)
            this->clear();
        hkDeallocateStack(m_localMemory, m_initialCapacity);
    }
};
static_assert(sizeof(hknpShapeInstance) == 128, "Shape instance layout");
static_assert(sizeof(hknpDynamicCompoundShape) == 208, "Compound shape layout");

class bhkCharacterControllerShapeManager {
public:
    hknpCapsuleShape *GetCapsuleShape(const NiPoint3 &arVertA, const NiPoint3 &arVertB, float afRadius);
};
enum COL_LAYER { L_NONE = 0, L_CHARCONTROLLER = 30 };
class bhkCollisionFilter {
public:
    bool FindLayerByName(const BSFixedString &arName, COL_LAYER &areLayerValue) const;
};
extern bhkCharacterControllerShapeManager *BSTSingletonSDMBase_pinstanceS_bhkCharacterControllerShapeManager;
extern bhkCollisionFilter *BSTSingletonSDMBase_pinstanceS_bhkCollisionFilter;
extern COL_LAYER echarBumperLayer;
extern unsigned bhkCharacterController_uiBumperMaterialIDS;
extern bool bAllowCharacterBumper_uValue_str;
extern float fHk2BSScaleSC_bhkCharacterController;
extern __declspec(align(16)) const float hkVector4fComparison_maskToComparison_4_bhkCharacterController[4], hkVector4fComparison_maskToComparison_8_bhkCharacterController[4], hkVector4fComparison_maskToComparison_16_bhkCharacterController[4];
extern __m128 vHk2BSScaleSC_bhkCharacterController;

extern const char str_L_CHARBUMPER[];  // L_CHARBUMPER
extern const float real_3f800000;

static __forceinline float component(__m128 v, __m128 mask) {
    __m128 lane = _mm_and_ps(mask, v);
    __m128 pair = _mm_or_ps(_mm_shuffle_ps(lane, lane, 0x4e), lane);
    return _mm_cvtss_f32(_mm_or_ps(_mm_shuffle_ps(pair, pair, 0xb1), pair));
}

static __forceinline NiPoint3A transformVertex(const NiTransform &transf, const NiPoint3 &vertex) {
    const __m128 point = _mm_load_ps(&vertex.x);
    const NiPoint4 *rows = transf.m_Rotate.m_pEntry;
    __m128 x = _mm_mul_ps(_mm_shuffle_ps(point, point, 0), _mm_load_ps(rows[0].m_pt));
    __m128 y = _mm_mul_ps(_mm_shuffle_ps(point, point, 0x55), _mm_load_ps(rows[1].m_pt));
    __m128 z = _mm_mul_ps(_mm_shuffle_ps(point, point, 0xaa), _mm_load_ps(rows[2].m_pt));
    __m128 translated = _mm_load_ps(&transf.m_Translate.x);
    __m128 scale = _mm_shuffle_ps(translated, translated, 0xff);
    __m128 rotated = _mm_add_ps(_mm_add_ps(x, y), z);
    NiPoint4 result;
    _mm_store_ps(result.m_pt, _mm_add_ps(_mm_mul_ps(rotated, scale), translated));
    return NiPoint3A(_mm_load_ps(result.m_pt));
}

static __forceinline bool getBumperLayer(COL_LAYER &layer) {
    if (echarBumperLayer == L_NONE) {
        bhkCollisionFilter *filter = BSTSingletonSDMBase_pinstanceS_bhkCollisionFilter;
        bool found = filter->FindLayerByName(BSFixedString(str_L_CHARBUMPER), echarBumperLayer);
        if (!found)
            return false;
    }
    layer = echarBumperLayer;
    return true;
}

// src: PC_PDB_2019 0x141d9faf0
hknpShape *AddBumperShape(bhkNPCollisionObject *apBumperObj, hknpShape *apCharConShape,
                          const hkVector4f &arRotCenter, float aScale) {
    if (!apBumperObj || !apBumperObj->GetShape() || !apCharConShape || !bAllowCharacterBumper_uValue_str)
        return apCharConShape;

    NiAVObject *scene = apBumperObj->m_pkSceneObject;
    hkRefPtr<const hknpShape> bumper = apBumperObj->GetShape();
    hkVector4f bumperScale;
    bumperScale.setAll(aScale);
    if (scene) {
        float x = component(arRotCenter.m_quad, _mm_load_ps(hkVector4fComparison_maskToComparison_4_bhkCharacterController)) * fHk2BSScaleSC_bhkCharacterController;
        float y = component(arRotCenter.m_quad, _mm_load_ps(hkVector4fComparison_maskToComparison_8_bhkCharacterController)) * fHk2BSScaleSC_bhkCharacterController;
        float z = component(arRotCenter.m_quad, _mm_load_ps(hkVector4fComparison_maskToComparison_16_bhkCharacterController)) * fHk2BSScaleSC_bhkCharacterController;
        if (bumper->getType() == hknpShape::SCALED_CONVEX)
            bumper = static_cast<const hknpScaledConvexShapeBase *>(bumper.val())->m_coreShape;
        if (bumper->getType() == hknpShape::CAPSULE) {
            const hknpCapsuleShape *capsule = static_cast<const hknpCapsuleShape *>(bumper.val());
            __declspec(align(16)) NiPoint3A vertA, vertB;
            vertA = _mm_mul_ps(capsule->m_a.m_quad, vHk2BSScaleSC_bhkCharacterController);
            vertB = _mm_mul_ps(capsule->m_b.m_quad, vHk2BSScaleSC_bhkCharacterController);
            NiTransform transf;
            transf.m_Rotate = scene->m_kLocal.m_Rotate;
            // The packed translation copy overwrites the initial scale with the scene scale.
            transf.m_fScale = real_3f800000;
            _mm_store_ps(&transf.m_Translate.x, _mm_load_ps(&scene->m_kLocal.m_Translate.x));
            transf.m_Translate.x -= x;
            transf.m_Translate.y -= y;
            transf.m_Translate.z -= z;
            vertA = transformVertex(transf, vertA);
            vertB = transformVertex(transf, vertB);
            hknpCapsuleShape *replacement = BSTSingletonSDMBase_pinstanceS_bhkCharacterControllerShapeManager->GetCapsuleShape(vertA, vertB, capsule->m_convexRadius);
            bumper.setAndDontIncrementRefCount(replacement);
            replacement->m_userData = capsule->m_userData;
        }
    }

    hkLocalArray<hknpShapeInstance> instanceA(5);
    if (apCharConShape->getType() == hknpShape::COMPOUND) {
        const ShapeInstances &instances = static_cast<hknpCompoundShape *>(apCharConShape)->m_instances;
        for (ShapeInstances::Iterator iter(instances); iter.index != -1; iter.next()) {
            hknpShapeInstance &instance = instanceA.expandOne();
            instance = iter.getValue();
            instance.m_shapeTag = 1;
        }
    } else {
        const hknpShape *controller = apCharConShape;
        hkVector4f charControllerScale = hkVector4f::getConstant<HK_QUADREAL_1>();
        if (apCharConShape->getType() == hknpShape::SCALED_CONVEX) {
            hknpScaledConvexShapeBase *scaled = static_cast<hknpScaledConvexShapeBase *>(apCharConShape);
            charControllerScale = scaled->m_scale;
            controller = scaled->m_coreShape;
        }
        hknpShapeInstance &instance = instanceA.expandOne();
        instance.setShape(controller);
        instance.setScale(charControllerScale);
        instance.m_shapeTag = 1;
    }
    hknpShapeInstance &extra = instanceA.expandOne();
    extra.setShape(bumper);
    extra.setFlag(0x40, false);
    extra.setScale(bumperScale);
    extra.m_shapeTag = 0;

    hknpCompoundShapeCinfo csInfo(instanceA.begin(), instanceA.getSize());
    hknpDynamicCompoundShape *result = new hknpDynamicCompoundShape(csInfo);
    hknpBSMaterialProperties *properties = new hknpBSMaterialProperties;
    // The caller assumes the bumper layer is registered and ignores lookup failure.
    COL_LAYER ebumperLayer;
    getBumperLayer(ebumperLayer);
    properties->m_MaterialA.pushBack(hknpBSMaterial(ebumperLayer, bhkCharacterController_uiBumperMaterialIDS));
    properties->m_MaterialA.pushBack(hknpBSMaterial(L_CHARCONTROLLER, 0));
    result->setMaterialProperties(properties);
    properties->removeReference();
    return result;
}
}   // namespace ns_AddBumperShape
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")

// @f4 0x141da0d60  Havok/physics/physics/dynamics/world/hknpWorld.inl:441
namespace ns_hknpWorld_getBodyProperty_void {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

class hkLocalFrame;

struct hknpBodyId {
    __forceinline hkUint32 value() const { return m_serialAndIndex; }

    hkUint32 m_serialAndIndex;
};

class hknpThreadSafetyCheck {
public:
    void acquireReadAccess();
    void releaseReadAccess();

    hkUint32 m_state;
};

struct hknpReadAccessScope {
    __forceinline hknpReadAccessScope(hknpThreadSafetyCheck* check) : m_check(check) { m_check->acquireReadAccess(); }
    __forceinline ~hknpReadAccessScope() { m_check->releaseReadAccess(); }
    hknpThreadSafetyCheck* m_check;
};

struct hknpBitField {
    __forceinline int get(int index) const { return (m_words[index >> 5] >> (index & 0x1f)) & 1; }

    hkUint32* m_words;
    int m_wordsSize;
    int m_wordsCapacity;
    hkUint32 m_numBits;
};

class hknpBodyManager {
public:
    struct PropertyBuffer {
        int m_propertySize;
        int m_propertyCapacity;
        hknpBitField m_occupancy;    // 0x08
        void* m_properties;          // 0x20
    };

    template <typename T>
    __forceinline T* getProperty(hknpBodyId bodyId, hkUint16 key) const
    {
        PropertyBuffer* buffer = m_propertyMap.getWithDefault(key, 0);
        if (buffer && buffer->m_occupancy.m_numBits > bodyId.value() && buffer->m_occupancy.get(bodyId.value()))
            return &static_cast<T*>(buffer->m_properties)[bodyId.value()];
        return 0;
    }

    hkUint8 m_bodies[0x48];   // the body, motion and id arrays before the property map
    hkMapBase<hkUint16, PropertyBuffer*, hkMapOperations<hkUint16> > m_propertyMap;   // 0x48 (world + 0x58)
};

class hknpWorld : public hkReferencedObject {
public:
    template <typename T>
    T* getBodyProperty(hknpBodyId bodyId, hkUint16 key) const;

    hknpBodyManager m_bodyManager;                     // 0x10
    hkUint8 m_managers[0x690 - 0x10 - sizeof(hknpBodyManager)];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck; // 0x690
};

// src: PC_PDB_2019 0x141da0d60
template <>
hkLocalFrame** hknpWorld::getBodyProperty<hkLocalFrame*>(hknpBodyId bodyId, hkUint16 key) const
{
    hknpReadAccessScope scope(&m_threadSafetyCheck);
    return m_bodyManager.getProperty<hkLocalFrame*>(bodyId, key);
}
}   // namespace ns_hknpWorld_getBodyProperty_void

// @f4 0x141da54c0  Havok/physics/physics/dynamics/world/hknpWorld.inl:468
namespace ns_hknpWorld_clearAllPropertiesFromBody {
// src: PC_PDB_2019 0x141da54c0

struct hknpBodyIdBaseDiscriminant;

template <typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle
{
    TYPE m_value;
};

struct hknpBodyId : hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
{
};

class hknpBodyManager
{
public:
    unsigned char m_pad[0xc8];
    void clearAllPropertiesFromBody(hknpBodyId bodyId);
};

class hknpThreadSafetyCheck
{
public:
    unsigned char m_pad[0x40];
    void acquireWriteAccess();
    void releaseWriteAccess();
};

struct hknpWriteAccessGuard
{
    hknpThreadSafetyCheck& m_check;
    hknpWriteAccessGuard(hknpThreadSafetyCheck& check) : m_check(check)
    {
        m_check.acquireWriteAccess();
    }
    ~hknpWriteAccessGuard()
    {
        m_check.releaseWriteAccess();
    }
};

class hknpWorld
{
public:
    unsigned char m_base[0x10];
    hknpBodyManager m_bodyManager;
    unsigned char m_mid[0x690 - 0x10 - sizeof(hknpBodyManager)];
    hknpThreadSafetyCheck m_threadSafetyCheck;

    void clearAllPropertiesFromBody(hknpBodyId bodyId);
};

void hknpWorld::clearAllPropertiesFromBody(hknpBodyId bodyId)
{
    hknpWriteAccessGuard guard(m_threadSafetyCheck);
    m_bodyManager.clearAllPropertiesFromBody(bodyId);
}
}   // namespace ns_hknpWorld_clearAllPropertiesFromBody
