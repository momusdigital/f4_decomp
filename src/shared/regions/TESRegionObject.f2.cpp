// Functions of shared/regions/TESRegionObject in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include <stdint.h>
#include "TESForm.h"
#include <stddef.h>
#include "types/TESRegionObjectBase.h"
#include "types/TESRegionObjectList.h"
#include "types/TESRegionObject.h"

// @f4 0x1402944a0  shared/regions/TESRegionObject.cpp:778
namespace ns_TESRegionObject_ConvertOldToNew {
class TESRegionObject
{
public:
    struct REGION_OBJECT_DATA_OLD
    {
        unsigned char cDensity;              // 0x00
        unsigned char cCluster;              // 0x01
        unsigned char cMinSlopeDegrees;      // 0x02
        unsigned char cMaxSlopeDegrees;      // 0x03
        unsigned short sParentRadius;        // 0x04
        unsigned short sGenerateNearRadius;  // 0x06
        unsigned short sDistanceFromWaterLevel; // 0x08
        int eUnderwater;                     // 0x0c
    };

    struct REGION_OBJECT_DATA
    {
        float fDensity;                      // 0x00
        unsigned char cCluster;              // 0x04
        unsigned char cMinSlopeDegrees;      // 0x05
        unsigned char cMaxSlopeDegrees;      // 0x06
        unsigned char cObjectFlags;          // 0x07
        unsigned short sParentRadius;        // 0x08
        unsigned short sGenerateNearRadius;  // 0x0a
        float fMinimumZ;                     // 0x0c
        float fMaximumZ;                     // 0x10
        float fSinkBase;                     // 0x14
        float fSinkVariance;                 // 0x18
        float fScaleVariance;                // 0x1c
        short sXAngleVariance;               // 0x20
        short sYAngleVariance;               // 0x22
        short sZAngleVariance;               // 0x24
        unsigned int dVertexColor;           // 0x28
    };

    // src: PC_PDB_2019 0x1402944a0
    static void ConvertOldToNew(REGION_OBJECT_DATA_OLD& aOld, REGION_OBJECT_DATA& aNew);
};

void TESRegionObject::ConvertOldToNew(TESRegionObject::REGION_OBJECT_DATA_OLD& aOld, TESRegionObject::REGION_OBJECT_DATA& aNew)
{
    aNew.fDensity = static_cast<float>(aOld.cDensity);
    aNew.cCluster = aOld.cCluster;
    aNew.cMinSlopeDegrees = aOld.cMinSlopeDegrees;
    aNew.cMaxSlopeDegrees = aOld.cMaxSlopeDegrees;
    aNew.sParentRadius = aOld.sParentRadius;
    aNew.sGenerateNearRadius = aOld.sGenerateNearRadius;

    const float fDistance = fabsf(static_cast<float>(aOld.sDistanceFromWaterLevel));
    const float fNegDistance = -fDistance;

    switch (aOld.eUnderwater)
    {
    case ::TESRegionObject::ROWS_ABOVE_ONLY_ATLEAST:
        aNew.fMinimumZ = fDistance;
        aNew.fMaximumZ = 200000.0F;
        break;
    case ::TESRegionObject::ROWS_ABOVE_ONLY_ATMOST:
        aNew.fMinimumZ = 0.0F;
        aNew.fMaximumZ = fDistance;
        break;
    case ::TESRegionObject::ROWS_BELOW_ONLY_ATLEAST:
        aNew.fMinimumZ = -200000.0F;
        aNew.fMaximumZ = fNegDistance;
        break;
    case ::TESRegionObject::ROWS_BELOW_ONLY_ATMOST:
        aNew.fMinimumZ = fNegDistance;
        aNew.fMaximumZ = 0.0F;
        break;
    case ::TESRegionObject::ROWS_BOTH_ATLEAST:
        break;
    case ::TESRegionObject::ROWS_BOTH_ATMOST:
        aNew.fMinimumZ = fNegDistance;
        aNew.fMaximumZ = fDistance;
        break;
    case ::TESRegionObject::ROWS_BOTH_ATMOST_ABOVE:
        aNew.fMinimumZ = -200000.0F;
        aNew.fMaximumZ = fDistance;
        break;
    case ::TESRegionObject::ROWS_BOTH_ATMOST_BELOW:
        aNew.fMinimumZ = fNegDistance;
        aNew.fMaximumZ = 200000.0F;
        break;
    default:
        aNew.fMinimumZ = 0.0F;
        aNew.fMaximumZ = 200000.0F;
        break;
    }
}

}   // namespace ns_TESRegionObject_ConvertOldToNew

// @f4 0x140294d00  shared/regions/TESRegionObject.cpp:261
extern "C" float real_42c80000;
extern "C" void TESRegionObject_ConstrainData(void* self);

extern "C" bool TESRegionObject_SetDensity(void* self, float value)
{
    if (!(value < 0.0f) && !(value > real_42c80000) && value != *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(self) + 0x10)) {
        *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(self) + 0x10) = value;
        TESRegionObject_ConstrainData(self);
        return true;
    }
    return false;
}

// @f4 0x140294f10  shared/regions/TESRegionObject.cpp:363
uint64_t TESRegionObject_ConstrainData();

uint8_t TESRegionObject_SetMinimumZ(uint64_t self, float afMinimumZ)
{
    const float value41 = *reinterpret_cast<const float*>(self + 0x1c);
    if (!(afMinimumZ == value41)) {
        const float value101 = *reinterpret_cast<const float*>(self + 0x20);
        if (!(afMinimumZ > value101)) {
            *reinterpret_cast<float*>(self + 0x1c) = afMinimumZ;
            TESRegionObject_ConstrainData();
            return 1;
        } else {
            return 0;
        }
    } else {
        return 0;
    }
}

// @f4 0x140294f40  shared/regions/TESRegionObject.cpp:378
uint64_t TESRegionObject_ConstrainData();

uint8_t TESRegionObject_SetMaximumZ(uint64_t self, float afMaximumZ)
{
    const float value41 = *reinterpret_cast<const float*>(self + 0x20);
    if (!(afMaximumZ == value41)) {
        const float value101 = *reinterpret_cast<const float*>(self + 0x1c);
        if (!(afMaximumZ < value101)) {
            *reinterpret_cast<float*>(self + 0x20) = afMaximumZ;
            TESRegionObject_ConstrainData();
            return 1;
        } else {
            return 0;
        }
    } else {
        return 0;
    }
}

// @f4 0x140295070  shared/regions/TESRegionObject.cpp:442
// Last dimensions computed by TESRegionObject::GetDimension (all zero when nothing has been measured yet).
extern float flastXDim;   // flastXDim
extern float flastYDim;   // flastYDim
extern float fLastDiagonalDim;   // fLastDiagonalDim

class TESBoundObject;

class TESBoundObject : public TESForm
{
public:
	virtual ~TESBoundObject();
};




// src: PC_PDB_2019 0x140295070
float TESRegionObject::GetDimension(bool abX, bool abY) const
{
	if (!pForm)
		return 0.0f;

	TESBoundObject *pObject = dynamic_cast<TESBoundObject *>(pForm);
	if (!pObject)
		return 0.0f;

	float fXDim = 0.0f;
	float fYDim = 0.0f;
	float fDiagonalDim = 0.0f;
	if (flastXDim != 0.0f || flastYDim != 0.0f)
	{
		fDiagonalDim = sqrtf(fXDim * fXDim + fYDim * fYDim);
		flastXDim = fXDim;
		flastYDim = fYDim;
		fLastDiagonalDim = fDiagonalDim;
	}

	if (abX)
	{
		if (abY)
			return fLastDiagonalDim;
		return flastXDim;
	}
	if (abY)
		return flastYDim;
	return 0.0f;
}

// @f4 0x1402951e0  shared/regions/TESRegionObject.cpp:545
namespace ns_TESRegionObject_Copy {
struct MemoryManager;
struct TESForm;
struct TESRegionObject;
struct RegionLink {
  TESRegionObject *item;
  RegionLink *next;
};
struct TESRegionObjectList {
  void *methods;
  RegionLink head;
};
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager *, int *);
extern void *MemoryManager_Allocate(MemoryManager *, size_t, size_t, bool);
extern TESRegionObject *TESRegionObject_ctor_TESForm(void *, TESRegionObject *, TESForm *,
                                      unsigned short);
extern void TESRegionObject_ConstrainData(TESRegionObject *);
extern void TESRegionObjectList_Copy(TESRegionObjectList *, TESRegionObjectList *);
struct TESRegionObject {
  void *methods;
  TESForm *form;
  float density;
  unsigned char clustering, minSlope, maxSlope, flags;
  unsigned short radius, parentRadius;
  float minHeight, maxHeight, sink, sinkVariance, sizeVariance;
  short angleX, angleY, angleZ;
  unsigned color;
  unsigned rgb() const { return color & 0xffffff; }
  unsigned char alpha() const {
    return static_cast<unsigned char>(color >> 24);
  }
  void setRGB(unsigned value) {
    color |= 0xffffff;
    color &= (value | 0xff000000);
  }
  void setAlpha(unsigned char value) {
    color |= 0xff000000;
    color &= ((unsigned(value) << 24) | 0xffffff);
  }

  TESRegionObjectList *children;
  TESRegionObject *parent;
    TESRegionObject * Copy(bool copyChildren, TESRegionObject *dest);
};
static int clampAngle(short v, short lo, short hi) {
  if (v < lo)
    v = lo;
  if (v > hi)
    return hi;
  return v;
}
static void setAngles(TESRegionObject *dest, short x, short y, short z) {
  dest->angleX = clampAngle(x, -180, 180);
  dest->angleY = clampAngle(y, -180, 180);
  dest->angleZ = clampAngle(z, -180, 180);
}
// src: TESRegionObject constructor and its child list
TESRegionObject *TESRegionObject::Copy(
                               bool abCopyChildren,
                               TESRegionObject *apCopyInto) {
  if (!apCopyInto) {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void *storage =
        MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(TESRegionObject), 0, false);
    apCopyInto = storage ? TESRegionObject_ctor_TESForm(storage, parent, form,
                                   parentRadius)
                   : 0;
  }
  float density = this->density;
  if (density >= 0 && density <= 100 && density != apCopyInto->density) {
    apCopyInto->density = density;
    TESRegionObject_ConstrainData(apCopyInto);
  }
  unsigned char clustering = this->clustering;
  if (clustering <= 100 && clustering != apCopyInto->clustering) {
    apCopyInto->clustering = clustering;
    TESRegionObject_ConstrainData(apCopyInto);
  }
  {
    unsigned char value = minSlope;
    if (apCopyInto->parent)
      value = apCopyInto->parent->minSlope > value ? apCopyInto->parent->minSlope : value;
    if (value <= 90 && value <= apCopyInto->maxSlope && value != apCopyInto->minSlope) {
      apCopyInto->minSlope = value;
      RegionLink *link = apCopyInto->children ? &apCopyInto->children->head : 0;
      if (apCopyInto->parent) {
        if (apCopyInto->minSlope < apCopyInto->parent->minSlope)
          apCopyInto->minSlope = apCopyInto->parent->minSlope;
        if (apCopyInto->maxSlope > apCopyInto->parent->maxSlope)
          apCopyInto->maxSlope = apCopyInto->parent->maxSlope;
      }
      while (link && link->item) {
        TESRegionObject_ConstrainData(link->item);
        link = link->next;
      }
    }
  }
  {
    unsigned char value = maxSlope;
    if (apCopyInto->parent)
      value = apCopyInto->parent->maxSlope < value ? apCopyInto->parent->maxSlope : value;
    if (value <= 90 && value >= apCopyInto->minSlope && value != apCopyInto->maxSlope) {
      apCopyInto->maxSlope = value;
      RegionLink *link = apCopyInto->children ? &apCopyInto->children->head : 0;
      if (apCopyInto->parent) {
        if (apCopyInto->minSlope < apCopyInto->parent->minSlope)
          apCopyInto->minSlope = apCopyInto->parent->minSlope;
        if (apCopyInto->maxSlope > apCopyInto->parent->maxSlope)
          apCopyInto->maxSlope = apCopyInto->parent->maxSlope;
      }
      while (link && link->item) {
        TESRegionObject_ConstrainData(link->item);
        link = link->next;
      }
    }
  }
  if (parentRadius != apCopyInto->parentRadius) {
    apCopyInto->parentRadius = parentRadius;
    TESRegionObject_ConstrainData(apCopyInto);
  }
  if (radius >= apCopyInto->parentRadius && radius != apCopyInto->radius) {
    apCopyInto->radius = radius;
    TESRegionObject_ConstrainData(apCopyInto);
  }
  if (minHeight != apCopyInto->minHeight &&
      minHeight <= apCopyInto->maxHeight) {
    apCopyInto->minHeight = minHeight;
    TESRegionObject_ConstrainData(apCopyInto);
  }
  if (maxHeight != apCopyInto->maxHeight &&
      maxHeight >= apCopyInto->minHeight) {
    apCopyInto->maxHeight = maxHeight;
    TESRegionObject_ConstrainData(apCopyInto);
  }
  apCopyInto->sink = sink;
  float variance = sizeVariance;
  if (variance > 100)
    variance = 100;
  else if (variance < -100)
    variance = -100;
  apCopyInto->sizeVariance = variance;
  apCopyInto->sinkVariance = fabsf(sinkVariance);
  apCopyInto->flags = flags;
  apCopyInto->setRGB(rgb());
  apCopyInto->setAlpha(alpha());
  setAngles(apCopyInto, angleX, angleY, angleZ);
  if (abCopyChildren == 1)
    TESRegionObjectList_Copy(children, apCopyInto->children);
  RegionLink *link = apCopyInto->children ? &apCopyInto->children->head : 0;
  for (; link && link->item; link = link->next)
    link->item->parent = apCopyInto;
  return apCopyInto;
}
}   // namespace ns_TESRegionObject_Copy

// @f4 0x140295620  shared/regions/TESRegionObject.cpp:713
// src: reasoned name. Angle between a vector and the +Z axis: unitizes a copy (Gamebryo NiPoint3::Unitize shape,
// epsilon 1e-6) and returns acos of its z over the original length.

// src: Gamebryo (NiPoint3)
struct NiPoint3
{
    float Length() const { return sqrtf(y * y + x * x + z * z); }
    float Unitize()
    {
        float length = Length();
        if (length > 1e-06f) {
            float recip = 1.0f / length;
            x *= recip;
            y *= recip;
            z *= recip;
        } else {
            x = 0.0f;
            y = 0.0f;
            z = 0.0f;
            length = 0.0f;
        }
        return length;
    }

    float x, y, z;
};

float AngleFromUp(const NiPoint3& vector)
{
    NiPoint3 unit = vector;
    float length = unit.Unitize();
    return acosf(unit.z / length);
}
