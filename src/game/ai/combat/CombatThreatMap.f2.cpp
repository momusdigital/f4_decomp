// Functions of game/ai/combat/CombatThreatMap in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiMatrix3.h"
#include "AITimeStamp.h"
#include "AITimer.h"
#include "BSPointerHandle.h"
#include "BSTArray.h"
#include "types/ScrapHeap.h"
#include "types/TESObjectCELL.h"
#include "TESObjectREFR.h"

// @f4 0x1410a6580  game/ai/combat/CombatThreatMap.cpp:298
extern "C" float sinf_2(float x);
extern "C" float cosf_2(float x);
extern "C" void NiPoint3_Unitize(void* self);
extern "C" float NiPoint3_ZERO;
extern "C" float NiPoint3_ZERO_y;
extern "C" float NiPoint3_ZERO_z;

struct Cls {
    uint8_t unk00[0x2c];
    float unk2c;
    uint8_t unk30[8];
    float unk38;
    uint8_t unk3c[0x20];
    float unk5c;
    float unk60;
};

extern "C" void CombatThreat_GetThreatHeading(Cls* self, float* out)
{
    out[0] = NiPoint3_ZERO;
    out[1] = NiPoint3_ZERO_y;
    out[2] = NiPoint3_ZERO_z;
    if (0.0f < self->unk38) {
        float angle = self->unk2c;
        out[0] = sinf_2(angle);
        out[1] = cosf_2(angle);
        return;
    }
    out[0] = self->unk5c;
    out[1] = self->unk60;
    out[2] = 0.0f;
    NiPoint3_Unitize(out);
}

// @f4 0x1410a6a90  game/ai/combat/CombatThreatMap.cpp:202
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatThreat_CreateCollisionShape {
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS

extern const unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType;
extern const unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
extern const unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Cone_uiShapeType;
extern const unsigned char CombatMathUtilities_ShapeT_uiShapeType_Cone;
extern const unsigned char CombatMathUtilities_ShapeT_uiShapeType_Capsule;

namespace CombatMathUtilities {
class Shape {
public:
  unsigned short usID;
  unsigned char ucType;
  unsigned char Flags;
  Shape() {}
  Shape(const Shape &arShape) { memcpy(this, &arShape, sizeof(Shape)); }
  Shape(unsigned char aucType) : usID(0), ucType(aucType) {}
  Shape(unsigned char aucType, unsigned char aucFlags) : usID(0), ucType(aucType), Flags(aucFlags) {}
};

class Sphere : public Shape {
public:
  NiPoint3 Center;
  float fRadius;
  Sphere(const NiPoint3 &arCenter, float afRadius) : Shape(CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType, 0), Center(arCenter), fRadius(afRadius) {}
};

class Capsule : public Shape {
public:
  NiPoint3 Origin;
  NiPoint3 Axis;
  float fLengthSquared;
  float fRadius;
  Capsule(const NiPoint3 &arStart, const NiPoint3 &arEnd, float afRadius)
      : Shape(CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType, 0), Origin(arStart), Axis(arEnd - arStart), fLengthSquared(Axis.Dot(Axis)), fRadius(afRadius) {}
};

class Cone : public Shape {
public:
  NiPoint3 Origin;
  NiPoint3 Axis;
  float fLengthSquared;
  float fStartRadius;
  float fEndRadius;
  Cone(const NiPoint3 &arStart, const NiPoint3 &arEnd, float afStartRadius)
      : Shape(CombatMathUtilities_ShapeT_CombatMathUtilities_Cone_uiShapeType, 0), Origin(arStart), Axis(arEnd - arStart), fLengthSquared(Axis.Dot(Axis)), fStartRadius(afStartRadius) {}
  Cone &SetEndRadius(float afEndRadius) {
    fEndRadius = afEndRadius;
    return *this;
  }
};

template <class T> class SweptShape : public Shape {
public:
  T mShape;
  NiPoint3 Translation;
  SweptShape(unsigned char aucType, const T &arShape, const NiPoint3 &arTranslation)
      : Shape(aucType), mShape(arShape),
        Translation(arTranslation) {
    Flags = 0;
  }
};

class GenericShape {
public:
  Shape Header;
  char cShapeData[156];
  template <class T> GenericShape(const T &arShape) {
    memcpy_s(this, sizeof(*this), &arShape, sizeof(arShape));
  }
};

template <class T>
GenericShape CreateGenericMovingShape(const T &arShape, const NiPoint3 &arTranslation);
} // namespace CombatMathUtilities

extern float AITimer_fTimer;
extern float fCombatThreatCollisionMaximumMoveTime_uValue_str;
extern float DEG_1_CombatThreatMap;
extern const NiPoint3 NiPoint3_UNIT_Y;

class TESObjectREFR;
class CombatThreat {
  typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;
public:
  char combatObject[0x10];
  unsigned int iThreatID;
  RefHandle hThreatRef;
  NiPoint3 ThreatLocation;
  NiPoint3 ThreatAngle;
  float fRadius;
  float fDamage;
  float fLength;
  float fHeight;
  float fAngle;
  float fGravity;
  AITimeStamp fStartTimeStamp;
  AITimeStamp fEndTimeStamp;
  int Flags;
  RefHandle hOwner;
  RefHandle hTarget;
  NiPoint3 CachedLinearVelocity;
  AITimer CachedLinearVelocityTimer;

protected:
  bool CreateCollisionShape(float afStartTime, float afEndTime, CombatMathUtilities::GenericShape &arShape) const;
};

// src: PC_PDB_2019 0x1410a6a90
bool CombatThreat::CreateCollisionShape(float afStartTime, float afEndTime,
                                        CombatMathUtilities::GenericShape &arShape) const {
  using namespace CombatMathUtilities;

  float fThreatStart = fStartTimeStamp.fTimeStamp - AITimer_fTimer;
  float fThreatEnd = fEndTimeStamp.fTimeStamp - AITimer_fTimer;
  afStartTime = afStartTime > fThreatStart ? afStartTime : fThreatStart;
  afStartTime = afStartTime < fThreatEnd ? afStartTime : fThreatEnd;
  float fDuration = afEndTime - afStartTime;
  fDuration = fDuration < fThreatEnd ? fDuration : fThreatEnd;

  float fLeadTime;
  float fSpeed = CachedLinearVelocity.Dot(CachedLinearVelocity) > 0.0001f ? CachedLinearVelocity.Length() : 0.0f;
  if (fSpeed > 0.0f) {
    fLeadTime = fRadius / fSpeed;
    fLeadTime = fLeadTime < fDuration ? fLeadTime : fDuration;
    fLeadTime = fLeadTime < fCombatThreatCollisionMaximumMoveTime_uValue_str ? fLeadTime : fCombatThreatCollisionMaximumMoveTime_uValue_str;
  } else {
    fLeadTime = 0.0f;
  }
  float fOffset = fLeadTime + afStartTime;
  fDuration -= fLeadTime;
  NiPoint3 start = CachedLinearVelocity * fOffset + ThreatLocation;
  NiPoint3 threatVector = CachedLinearVelocity * fDuration;

  if (fLength > 0.0f || fHeight > 0.0f) {
    NiMatrix3 rotation;
    rotation.FromEulerAnglesZYX(ThreatAngle.z, ThreatAngle.y, ThreatAngle.x);
    NiPoint3 end = rotation * (NiPoint3_UNIT_Y * fLength) + ThreatLocation;
    if (fHeight > 0.0f) {
      arShape = fAngle > DEG_1_CombatThreatMap * 10.0f
                    ? CreateGenericMovingShape(
                          SweptShape<Cone>(CombatMathUtilities_ShapeT_uiShapeType_Cone,
                                           Cone(start, end, fRadius).SetEndRadius(sinf(fAngle) * fLength + fRadius),
                                           NiPoint3(0.0f, 0.0f, fHeight)),
                          threatVector)
                    : CreateGenericMovingShape(
                          SweptShape<Capsule>(CombatMathUtilities_ShapeT_uiShapeType_Capsule, Capsule(start, end, fRadius),
                                              NiPoint3(0.0f, 0.0f, fHeight)),
                          threatVector);
    } else {
      arShape = fAngle > DEG_1_CombatThreatMap * 10.0f
                    ? CreateGenericMovingShape(Cone(start, end, fRadius).SetEndRadius(sinf(fAngle) * fLength + fRadius), threatVector)
                    : CreateGenericMovingShape(Capsule(start, end, fRadius), threatVector);
    }
  } else if (threatVector.Dot(threatVector) > 0.0001f && fAngle > 0.0f) {
    NiPoint3 end = start + threatVector;
    arShape = fAngle > DEG_1_CombatThreatMap * 10.0f
                  ? GenericShape(Cone(start, end, fRadius).SetEndRadius(sinf(fAngle) * sqrtf(threatVector.Dot(threatVector)) + fRadius))
                  : GenericShape(Capsule(start, end, fRadius));
  } else {
    arShape = CreateGenericMovingShape(Sphere(start, fRadius), threatVector);
  }
  return true;
}
}   // namespace ns_CombatThreat_CreateCollisionShape
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x1410a7580  game/ai/combat/CombatThreatMap.cpp:247
namespace ns_CombatThreat_CheckValid {
extern float AITimer_fTimer;



struct CombatThreat
{
    uint8_t unknown000[0x4c];
    float fEndTimeStamp;
};

bool CombatThreat_CheckValid(const CombatThreat* target, TESObjectREFR* apThreat)
{
    if (apThreat != nullptr)
    {
        TESObjectCELL* inner = apThreat->pParentCell;
        if (inner != nullptr && inner->cCellState == 8)
        {
            if (AITimer_fTimer < target->fEndTimeStamp)
                return true;
        }
    }
    return false;
}
}   // namespace ns_CombatThreat_CheckValid

// @f4 0x1410a75d0  game/ai/combat/CombatThreatMap.cpp:264
namespace ns_CombatThreat_CheckDetection {
float GetAngleDelta_BGSProcedureActivate(float a, float b);
float NiPoint3_GetUnclampedZAngleFromVector(NiPoint3 const* v);

extern float fCombatThreatViewCone_uValue_str;
extern float DEG_1_CombatThreatMap;
extern float real_3f000000;

class CombatThreat
{
public:
    virtual void v0();
    virtual void DeleteThis();
    virtual void GetObjectType();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void Initialize();
    virtual void CheckValid();
    virtual void CheckExpired();
    virtual bool CheckDetection(NiPoint3 const& arActorLocation, float afActorHeading) const;

    char pad10[0x10];
    NiPoint3 ThreatLocation;
};

// src: PC_PDB_2019 0x1410a75d0
bool CombatThreat::CheckDetection(NiPoint3 const& arActorLocation, float afActorHeading) const
{
    NiPoint3 vec;
    vec.x = ThreatLocation.x - arActorLocation.x;
    vec.y = ThreatLocation.y - arActorLocation.y;
    vec.z = ThreatLocation.z - arActorLocation.z;

    float angle;
    if (vec.x != 0.0f || vec.y != 0.0f)
        angle = NiPoint3_GetUnclampedZAngleFromVector(&vec);
    else
        angle = afActorHeading;

    float delta = GetAngleDelta_BGSProcedureActivate(afActorHeading, angle);
    float limit = DEG_1_CombatThreatMap * fCombatThreatViewCone_uValue_str * real_3f000000;
    return limit > (delta >= 0.0f ? delta : -delta);
}
}   // namespace ns_CombatThreat_CheckDetection

// @f4 0x1410a7a20  game/ai/combat/CombatThreatMap.cpp:498
namespace ns_CombatThreatMelee_CheckValid {
// The float threshold.  src: reasoned name
extern "C" float AITimer_fTimer;

// Runs the final test on the object.  src: reasoned name
extern "C" bool Actor_IsStartingMeleeAttack(void* aObject);

// The owner.  src: reasoned name
struct CombatThreatMelee
{
    char pad000[0x4c];
    float fEndTimeStamp;  // 0x4c
};

// The sub-record.  src: reasoned name
struct Sub
{
    char pad000[0x44];
    unsigned char m_b44;  // 0x44
};

// The candidate object.  src: reasoned name

// Reports whether the object qualifies.
// src: reasoned name
bool CombatThreatMelee_CheckValid(const CombatThreatMelee* self, TESObjectREFR* apThreat)
{
    if (apThreat != NULL)
    {
        Sub* sub = (Sub*)apThreat->pParentCell;
        if (sub != NULL)
        {
            if (sub->m_b44 == 8)
            {
                if (AITimer_fTimer < self->fEndTimeStamp)
                    return Actor_IsStartingMeleeAttack(apThreat->cFormType == 0x41 ? apThreat : NULL);
            }
        }
    }
    return false;
}
}   // namespace ns_CombatThreatMelee_CheckValid

// @f4 0x1410aae30  bscore/bstarrayalg.inl:210
namespace ns_FindFirstGreaterEqualSorted_NiPointer_CombatThreat_SortThreatFunctor_BSScrapArrayAllocator_bool {
class BSScrapArrayAllocator {
public:
    // Field names inferred from the allocator layout.
    ScrapHeap* pScrapHeap;
    void* pData;
    unsigned int uiCapacity;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned int index) const {
        return static_cast<const T*>(this->pData)[index];
    }
};

// Only the field this function reads; its offset is real, the other members are unknown.
class CombatThreat {
public:
    uint64_t uiUnknown00; // meaning unknown
    uint64_t uiUnknown08; // meaning unknown
    uint64_t uiUnknown10; // meaning unknown
    uint64_t uiUnknown18; // meaning unknown
    uint64_t uiUnknown20; // meaning unknown
    uint64_t uiUnknown28; // meaning unknown
    uint32_t uiUnknown30; // meaning unknown
    float fThreatValue;   // name inferred: the value threats are sorted by
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
};

struct SortThreatFunctor {
    int operator()(const NiPointer<CombatThreat>& akLeft, const NiPointer<CombatThreat>& akRight) const {
        return akLeft.m_pObject->fThreatValue > akRight.m_pObject->fThreatValue ? -1 : 1;
    }
};

// src: PC_PDB_2019 0x1410aae30
template <class T, class Functor, class Allocator, class V>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const V& arValue,
                                         const Functor& arFunctor, bool& arbFoundExact)
{
    unsigned int found = 0xffffffffu;
    arbFoundExact = false;
    if (!arArray.size) {
        found = 0;
    } else {
        int low = 0;
        int high = arArray.size - 1;
        while (low <= high && found == 0xffffffffu) {
            int mid = low + ((high - low) >> 1);
            int comparison = arFunctor(arValue, arArray[mid]);
            if (comparison > 0)
                low = mid + 1;
            else if (comparison < 0)
                high = mid - 1;
            else {
                found = mid;
                arbFoundExact = true;
            }
        }
        if (found == 0xffffffffu)
            found = low;
    }
    return found;
}

template unsigned int FindFirstGreaterEqualSorted<NiPointer<CombatThreat>, SortThreatFunctor, BSScrapArrayAllocator,
    NiPointer<CombatThreat> >(const BSTArray<NiPointer<CombatThreat>, BSScrapArrayAllocator>&,
    const NiPointer<CombatThreat>&, const SortThreatFunctor&, bool&);
}   // namespace ns_FindFirstGreaterEqualSorted_NiPointer_CombatThreat_SortThreatFunctor_BSScrapArrayAllocator_bool
