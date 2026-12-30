// Functions of bsmain/BSBezierCurve in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include <math.h>

// @f4 0x141cf7c40  bsmain/BSBezierCurve.cpp:197
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace ns_BSBezierCurve_GetPositionAtDistance {
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x141cf7c40 (function name and parameters)
// src: PDB 1.10.155 (class BSBezierCurve, the nested Sample, members PointsA and SamplesA, the methods
// GetPosition and GetPositionAtDistance, their parameters and the layouts; the size, 0x30)

// src: PDB 1.10.155 (class template BSTArray over the kit's BSTArrayHeapAllocator and BSTArrayBase, the
// subscript operators; its size is 0x18, with the allocator at 0 and the count at 0x10)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArray() {}

    const T& operator[](unsigned int auiIndex) const { return static_cast<const T*>(this->QBuffer())[auiIndex]; }
    T& operator[](unsigned int auiIndex) { return this->QBuffer()[auiIndex]; }
};

// src: PDB 1.10.155 (class BSBezierCurve, the nested class Sample with the members Position and
// fApproximateDistance and the accessors QPosition and QApproximateDistance, the members PointsA and
// SamplesA, the constructors and the copy assignment; the size, 0x30; Sample's size is 0x10)
class BSBezierCurve
{
public:
    class Sample
    {
    public:
        Sample();
        const Sample& operator=(const Sample& arOther);

        const NiPoint3& QPosition() const { return Position; }
        float QApproximateDistance() const { return fApproximateDistance; }

        NiPoint3 Position;
        float fApproximateDistance;
    };

    BSBezierCurve();
    BSBezierCurve(const BSBezierCurve& arOther);
    BSBezierCurve& operator=(const BSBezierCurve& arOther);

    NiPoint3 GetPosition(float afTime) const;
    void GetPositionAtDistance(float afDistance, NiPoint3& arPosition) const;

    static const unsigned int stMaxPointsS;
    static float stFactorialTableS[16];

    BSTArray<NiPoint3, BSTArrayHeapAllocator> PointsA;
    BSTArray<Sample, BSTArrayHeapAllocator> SamplesA;
};

void BSBezierCurve::GetPositionAtDistance(float afDistance, NiPoint3& arPosition) const
{
    unsigned int uiSample = 0;
    float fNormalized = 1.0f;
    if (SamplesA.size != 0)
    {
        const Sample* pSample = &SamplesA[0];
        do
        {
            if (afDistance < pSample->fApproximateDistance)
            {
                --uiSample;
                const Sample& rPrevious = SamplesA[uiSample];
                fNormalized = (float)uiSample / (float)(SamplesA.size - 1);
                fNormalized += (afDistance - rPrevious.fApproximateDistance) /
                                   (pSample->fApproximateDistance -
                                    rPrevious.fApproximateDistance) /
                               (float)(SamplesA.size - 1);
                break;
            }
            ++pSample;
            ++uiSample;
        } while (uiSample < SamplesA.size);
    }

    if (PointsA.size != 0)
    {
        if (fNormalized == 0.0f)
            arPosition = PointsA[0];
        else if (fNormalized == 1.0f)
        {
            const NiPoint3& rLast = PointsA[PointsA.size - 1];
            arPosition = rLast;
        }
        else
            arPosition = GetPosition(fNormalized);
    }
    else if (fNormalized == 0.0f)
        arPosition = SamplesA[0].Position;
    else if (fNormalized == 1.0f)
    {
        const Sample& rLast = SamplesA[SamplesA.size - 1];
        arPosition = rLast.Position;
    }
    else
    {
        float fScaled = fNormalized * (float)(SamplesA.size - 1);
        unsigned int uiSample = (unsigned int)fScaled;
        arPosition = SamplesA[uiSample].Position +
                     (fScaled - (float)uiSample) * (SamplesA[uiSample + 1].Position - SamplesA[uiSample].Position);
    }
}
}   // namespace ns_BSBezierCurve_GetPositionAtDistance
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")

// @f4 0x141cf7ed0  bsmain/BSBezierCurve.cpp:184
namespace ns_BSBezierCurve_AddSamplePoint {
struct NiPoint3 {
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float px, float py, float pz) : x(px), y(py), z(pz) {}

    NiPoint3& operator=(const NiPoint3& rhs) {
        x = rhs.x;
        y = rhs.y;
        z = rhs.z;
        return *this;
    }

    NiPoint3 operator-(const NiPoint3& rhs) const {
        return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z);
    }

    float Length() const {
        return sqrtf(x * x + y * y + z * z);
    }
};

struct BezierSample {
    NiPoint3 point;
    float length;
};

struct SampleArray {
    BezierSample* data;
    uint32_t capacity;
    uint32_t size;

    uint32_t BSTArray_BSBezierCurve_Sample_BSTArrayHeapAllocator_Add();
};

class BSBezierCurve {
public:
    uint8_t pointsArray[0x18];
    SampleArray samples;

    void AddSamplePoint(const NiPoint3& arPoint);
};

// src: PC_PDB_2019 0x141cf7ed0
void BSBezierCurve::AddSamplePoint(const NiPoint3& arPoint)
{
    uint32_t index = samples.BSTArray_BSBezierCurve_Sample_BSTArrayHeapAllocator_Add();
    samples.data[index].point = arPoint;
    samples.data[index].length = (index > 0) ? ((arPoint - samples.data[index - 1].point).Length() + samples.data[index - 1].length) : 0.0f;
}
}   // namespace ns_BSBezierCurve_AddSamplePoint

// @f4 0x141cf8220  bsmain/BSBezierCurve.cpp:59
extern "C" {
extern const float BSBezierCurve_stFactorialTableS[];
float powf_2(float, float);
}

// BSBezierCurve::GetBernsteinValue  // src: PDB 1.10.155
float BSBezierCurve_GetBernsteinValue(void* aSelf, unsigned int auiN, unsigned int auiI, float afTime)
{
    float v4 = 1.0f;
    float v8;
    if (afTime == 0.0f && (float)auiI == 0.0f)
        v8 = 1.0f;
    else
        v8 = powf_2(afTime, (float)auiI);
    if (auiN != auiI || afTime != 1.0f)
        v4 = powf_2(1.0f - afTime, (float)(auiN - auiI));
    return BSBezierCurve_stFactorialTableS[auiN] / (BSBezierCurve_stFactorialTableS[auiN - auiI] * BSBezierCurve_stFactorialTableS[auiI]) * v8 * v4;
}

// @f4 0x141cf8440  bsmain/BSBezierCurve.cpp:107
namespace ns_GenerateCurveHelper_BSScrapArrayAllocator {
struct CurvePoint {
  float x, y, z;
  void assign(const CurvePoint &p) {
    x = p.x;
    y = p.y;
    z = p.z;
  }
  float distance(const CurvePoint &p) const {
    float dx = x - p.x, dy = y - p.y, dz = z - p.z;
    return sqrtf(dx * dx + dy * dy + dz * dz);
  }
};
extern float NiPoint3_ZERO, NiPoint3_ZERO_y, NiPoint3_ZERO_z;
struct CurveSample {
  CurvePoint position;
  float length;
};
struct CurvePoints : BSTArrayHeapAllocator, BSTArrayBase {
  CurvePoint &operator[](unsigned i) const {
    return static_cast<CurvePoint *>(data)[i];
  }
};
extern bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator *, unsigned, unsigned);
extern bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator *, unsigned, unsigned, unsigned,
                          unsigned, unsigned);
struct Samples : BSTArrayHeapAllocator, BSTArrayBase {
  void BSTArray_ConstructDefaultItems_BSBezierCurve(unsigned from, unsigned count);
  CurveSample &operator[](unsigned i) {
    return static_cast<CurveSample *>(data)[i];
  }
};
extern bool BSTArray_CopyTo_NiPoint3_BSScrapArrayAllocator(void *, CurvePoints *);
extern float BSBezierCurve_GetBernsteinValue(const CurvePoints *, unsigned, unsigned, float);
void GenerateCurveHelper_BSScrapArrayAllocator(void *arSourcePointsA, unsigned auiNumSamples, const CurvePoints &arCurve,
                   Samples &arSamplesA, CurvePoints &arPointsA) {
  BSTArray_CopyTo_NiPoint3_BSScrapArrayAllocator(arSourcePointsA, &arPointsA);
  bool resized = true;
  if (auiNumSamples == 0) {
    if (arSamplesA.data)
      arSamplesA.size = 0;
  } else if (auiNumSamples != arSamplesA.size) {
    if (auiNumSamples > arSamplesA.capacity) {
      if (arSamplesA.capacity == 0)
        resized = BSTArrayHeapAllocator_Allocate(&arSamplesA, auiNumSamples, sizeof(CurveSample));
      else
        resized = BSTArrayHeapAllocator_Reallocate(&arSamplesA, auiNumSamples, arSamplesA.size, 0, 0,
                                sizeof(CurveSample));
      if (resized)
        arSamplesA.BSTArray_ConstructDefaultItems_BSBezierCurve(arSamplesA.size, auiNumSamples - arSamplesA.size);
    } else if (auiNumSamples >= arSamplesA.size) {
      arSamplesA.BSTArray_ConstructDefaultItems_BSBezierCurve(arSamplesA.size, auiNumSamples - arSamplesA.size);
    }
  }
  if (resized)
    arSamplesA.size = auiNumSamples;
  if (arSamplesA.size == 1) {
    arSamplesA[0].position.assign(arPointsA[arPointsA.size - 1]);
    arSamplesA[0].length = arSamplesA[0].position.distance(arPointsA[0]);
    return;
  }
  for (unsigned i = 0; i < arSamplesA.size; ++i) {
    unsigned n = arCurve.size;
    unsigned sampleCount = arSamplesA.size;
    unsigned j = 0;
    CurvePoint p = {NiPoint3_ZERO, NiPoint3_ZERO_y, NiPoint3_ZERO_z};
    if (n) {
      const CurvePoint *point = static_cast<CurvePoint *>(arCurve.data);
      do {
        float w = BSBezierCurve_GetBernsteinValue(&arCurve, n - 1, j,
                                float(i) / float(sampleCount - 1));
        CurvePoint weighted = {point->x * w, point->y * w, point->z * w};
        p.x += weighted.x;
        p.y += weighted.y;
        p.z += weighted.z;
        ++j;
        ++point;
      } while (j < n);
    }
    arSamplesA[i].position.assign(p);
    if (i)
      arSamplesA[i].length = arSamplesA[i - 1].length +
                          arSamplesA[i].position.distance(arSamplesA[i - 1].position);
  }
}
}   // namespace ns_GenerateCurveHelper_BSScrapArrayAllocator

// @f4 0x141cf86e0  bsmain/BSBezierCurve.cpp:107
namespace ns_GenerateCurveHelper_BSTArrayHeapAllocator {
struct CurvePoint {
  float x, y, z;
  void assign(const CurvePoint &p) {
    x = p.x;
    y = p.y;
    z = p.z;
  }
  float distance(const CurvePoint &p) const {
    float dx = x - p.x, dy = y - p.y, dz = z - p.z;
    return sqrtf(dx * dx + dy * dy + dz * dz);
  }
};
extern float NiPoint3_ZERO, NiPoint3_ZERO_y, NiPoint3_ZERO_z;
struct CurveSample {
  CurvePoint position;
  float length;
};
struct CurvePoints : BSTArrayHeapAllocator, BSTArrayBase {
  CurvePoint &operator[](unsigned i) const {
    return static_cast<CurvePoint *>(data)[i];
  }
};
extern bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator *, unsigned, unsigned);
extern bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator *, unsigned, unsigned, unsigned,
                          unsigned, unsigned);
struct Samples : BSTArrayHeapAllocator, BSTArrayBase {
  void BSTArray_ConstructDefaultItems_BSBezierCurve(unsigned from, unsigned count);
  CurveSample &operator[](unsigned i) {
    return static_cast<CurveSample *>(data)[i];
  }
};
extern bool BSTArray_CopyTo_NiPoint3(void *, CurvePoints *);
extern float BSBezierCurve_GetBernsteinValue(const CurvePoints *, unsigned, unsigned, float);
void GenerateCurveHelper_BSTArrayHeapAllocator(void *arSourcePointsA, unsigned auiNumSamples, const CurvePoints &arCurve,
                   Samples &arSamplesA, CurvePoints &arPointsA) {
  BSTArray_CopyTo_NiPoint3(arSourcePointsA, &arPointsA);
  bool resized = true;
  if (auiNumSamples == 0) {
    if (arSamplesA.data)
      arSamplesA.size = 0;
  } else if (auiNumSamples != arSamplesA.size) {
    if (auiNumSamples > arSamplesA.capacity) {
      if (arSamplesA.capacity == 0)
        resized = BSTArrayHeapAllocator_Allocate(&arSamplesA, auiNumSamples, sizeof(CurveSample));
      else
        resized = BSTArrayHeapAllocator_Reallocate(&arSamplesA, auiNumSamples, arSamplesA.size, 0, 0,
                                sizeof(CurveSample));
      if (resized)
        arSamplesA.BSTArray_ConstructDefaultItems_BSBezierCurve(arSamplesA.size, auiNumSamples - arSamplesA.size);
    } else if (auiNumSamples >= arSamplesA.size) {
      arSamplesA.BSTArray_ConstructDefaultItems_BSBezierCurve(arSamplesA.size, auiNumSamples - arSamplesA.size);
    }
  }
  if (resized)
    arSamplesA.size = auiNumSamples;
  if (arSamplesA.size == 1) {
    arSamplesA[0].position.assign(arPointsA[arPointsA.size - 1]);
    arSamplesA[0].length = arSamplesA[0].position.distance(arPointsA[0]);
    return;
  }
  for (unsigned i = 0; i < arSamplesA.size; ++i) {
    unsigned n = arCurve.size;
    unsigned sampleCount = arSamplesA.size;
    unsigned j = 0;
    CurvePoint p = {NiPoint3_ZERO, NiPoint3_ZERO_y, NiPoint3_ZERO_z};
    if (n) {
      const CurvePoint *point = static_cast<CurvePoint *>(arCurve.data);
      do {
        float w = BSBezierCurve_GetBernsteinValue(&arCurve, n - 1, j,
                                float(i) / float(sampleCount - 1));
        CurvePoint weighted = {point->x * w, point->y * w, point->z * w};
        p.x += weighted.x;
        p.y += weighted.y;
        p.z += weighted.z;
        ++j;
        ++point;
      } while (j < n);
    }
    arSamplesA[i].position.assign(p);
    if (i)
      arSamplesA[i].length = arSamplesA[i - 1].length +
                          arSamplesA[i].position.distance(arSamplesA[i - 1].position);
  }
}
}   // namespace ns_GenerateCurveHelper_BSTArrayHeapAllocator
