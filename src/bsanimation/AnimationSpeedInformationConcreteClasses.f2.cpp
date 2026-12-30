// Functions of bsanimation/AnimationSpeedInformationConcreteClasses in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <float.h>
#include <math.h>
#include "BSScrapArray.h"
#include <new>
#include "BSTArray_inst.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "types/AnimationSpeedContour.h"
#include "types/BSSpeedSampleStateData.h"
#include "enums/AnimationSpeedInformationTypes.h"

// @f4 0x1416ef000  bsanimation/AnimationSpeedInformationConcreteClasses.cpp:97
namespace ns_IndividualClipAnimationSpeedContour_GetGraphSpeedForRequestedSpeedAndDirectionImpl {

namespace AnimationSpeedInformationTypes {
enum GraphSpeedInputResponse { kNone = 0, kExact = 1, kAdjusted = 2 };
struct RequestedSpeed {
  float fSpeed;
};
struct GraphSpeedInput {
  GraphSpeedInput(float afSpeed) throw();
  float fSpeed;
};
struct AnimationStateAdjustment;
}

template <class T, class Allocator, unsigned N> class BSTObjectArena {
public:
  template <class A, class B> unsigned int Add(A a, B b) throw();
};

typedef BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16> StateAdjustmentArena;

class AnimationSpeedContour {
public:
  virtual ~AnimationSpeedContour();
  void *unk08;
  BSTArrayHeapAllocator directionsData;
  BSTArrayBase directions;
  char pad24[0x58 - 0x24];
protected:
  bool AreDirectionsCloseEnoughToUseAsBin(float afDirection1C, float afDirection2C) const throw();
};

class IndividualClipAnimationSpeedContour : public AnimationSpeedContour {
public:
  NiPoint3 MovementDirection;
  BSFixedString PlaybackSpeedVariable;
  float fSpeed;
private:
  virtual AnimationSpeedInformationTypes::GraphSpeedInputResponse GetGraphSpeedForRequestedSpeedAndDirectionImpl(
      const AnimationSpeedInformationTypes::RequestedSpeed &arRequestedSpeed, float afDirectionC,
      const StateAdjustmentArena &, AnimationSpeedInformationTypes::GraphSpeedInput &arGraphSpeedInput,
      StateAdjustmentArena &arStateAdjustementToMakeA) const;
};

extern float fMaxSpeedAdjustmentPercentS_uValue_str;

// src: PC_PDB_2019 0x1416ef000
AnimationSpeedInformationTypes::GraphSpeedInputResponse
IndividualClipAnimationSpeedContour::GetGraphSpeedForRequestedSpeedAndDirectionImpl(
    const AnimationSpeedInformationTypes::RequestedSpeed &arRequestedSpeed, float afDirectionC,
    const StateAdjustmentArena &, AnimationSpeedInformationTypes::GraphSpeedInput &arGraphSpeedInput,
    StateAdjustmentArena &arStateAdjustementToMakeA) const {
  if (!directions.size ||
      !AreDirectionsCloseEnoughToUseAsBin(afDirectionC, static_cast<const float *>(directionsData.data)[0]))
    return AnimationSpeedInformationTypes::kNone;
  arGraphSpeedInput = AnimationSpeedInformationTypes::GraphSpeedInput(fSpeed);
  if (PlaybackSpeedVariable.QLength()) {
    float fRatio = (arRequestedSpeed.fSpeed - fSpeed) / fSpeed;
    float fMaxAdjustment = fMaxSpeedAdjustmentPercentS_uValue_str;
    if (fabsf(fRatio) < fMaxAdjustment) {
      arGraphSpeedInput = AnimationSpeedInformationTypes::GraphSpeedInput(arRequestedSpeed.fSpeed);
      arStateAdjustementToMakeA.Add<const BSFixedString &, float>(PlaybackSpeedVariable, fRatio + 1.0f);
      return AnimationSpeedInformationTypes::kExact;
    }
    arGraphSpeedInput = AnimationSpeedInformationTypes::GraphSpeedInput(
        ((fRatio > 0.0f ? 1.0f : -1.0f) * fMaxAdjustment + 1.0f) * fSpeed);
    arStateAdjustementToMakeA.Add<const BSFixedString &, float>(
        PlaybackSpeedVariable, fRatio < 1.0f ? 1.0f - fMaxAdjustment : fMaxAdjustment + 1.0f);
    return AnimationSpeedInformationTypes::kAdjusted;
  }
  if (fabsf(arRequestedSpeed.fSpeed - fSpeed) < FLT_EPSILON) {
    arGraphSpeedInput = AnimationSpeedInformationTypes::GraphSpeedInput(fSpeed);
    return AnimationSpeedInformationTypes::kExact;
  }
  return AnimationSpeedInformationTypes::kNone;
}
}   // namespace ns_IndividualClipAnimationSpeedContour_GetGraphSpeedForRequestedSpeedAndDirectionImpl

// @f4 0x1416ef1c0  bsanimation/AnimationSpeedInformationConcreteClasses.cpp:128
namespace ns_IndividualClipAnimationSpeedContour_GetOptimalSpeedsForDirectionImpl {
namespace AnimationSpeedInformationTypes
{
struct RequestedSpeed
{
    float speed;
    RequestedSpeed(float speed);
};
}
template <class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {};
template <class T, class A> unsigned int AddUnique(BSTArray<T, A>& array, const T& value);
extern const float real_40490fdb;
extern const float real_c0490fdb;
extern const float real_40c90fdb;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_AnimationSpeedInformationConcreteClasses;
class IndividualClipAnimationSpeedContour
{
private:
    virtual bool GetOptimalSpeedsForDirectionImpl(float afDirectionC,
        BSScrapArray<AnimationSpeedInformationTypes::RequestedSpeed>& arOptimalSpeedA) const;
};

// src: PC_PDB_2019 0x1416ef1c0
bool IndividualClipAnimationSpeedContour::GetOptimalSpeedsForDirectionImpl(float afDirectionC,
    BSScrapArray<AnimationSpeedInformationTypes::RequestedSpeed>& arOptimalSpeedA) const
{
    const NiPoint3& movement = *reinterpret_cast<const NiPoint3*>(reinterpret_cast<const char*>(this) + 88);
    if (0.0f == movement.x && 0.0f == movement.y)
        return false;
    float angle = afDirectionC - movement.GetZAngleFromVector();
    if (angle > real_40490fdb)
        angle = fmodf(angle - real_c0490fdb, real_40c90fdb) - real_40490fdb;
    else if (!(angle >= real_c0490fdb))
        angle = fmodf(angle - real_c0490fdb, real_40c90fdb) + real_40490fdb;
    const float magnitude = static_cast<float>(fabs(angle));
    if (!(magnitude >= fMaxDirectionAngleDifferenceToDetermineAlignedSC_AnimationSpeedInformationConcreteClasses))
    {
        const float speed = *reinterpret_cast<const float*>(reinterpret_cast<const char*>(this) + 112);
        AddUnique<AnimationSpeedInformationTypes::RequestedSpeed, BSScrapArrayAllocator>(arOptimalSpeedA, AnimationSpeedInformationTypes::RequestedSpeed(speed));
        return true;
    }
    return false;
}
}   // namespace ns_IndividualClipAnimationSpeedContour_GetOptimalSpeedsForDirectionImpl

// @f4 0x1416ef2b0  bsanimation/AnimationSpeedInformationConcreteClasses.cpp:146
extern unsigned char real_40490fdb[];
extern unsigned char real_c0490fdb[];
extern unsigned char real_40c90fdb[];
extern unsigned char fMaxSpeedAdjustmentPercentS_uValue_str[];
__int64 AnimationSpeedInformationTypes_RequestedSpeed_ctor_float(__int64, float);
unsigned char BSTArray_Add_AnimationSpeedInformationConcreteClasses(__int64, float, int);
int BSFixedString_QLength(__int64);
float NiPoint3_GetZAngleFromVector(__int64);

unsigned char IndividualClipAnimationSpeedContour_CreateDirectionalMinAndMaxArraysImpl(__int64 self, __int64 arDirectionMinA, __int64 arDirectionMaxA)
{
    __int64 v1008;
    float v1009;
    __int64 v1010;
    __int64 v1011;
    __int64 v1012;
    unsigned char v1013;
    float zAngleFromVector;
    float v1027;
    float v1028;
    float v1029;
    float v1030;
    float v1031;
    float v1039;
    float v1045;
    float v1046;
    float v1047;
    float v1048;
    float v1049;
    float v1057;
    float v1063;
    __int64 v1064;
    unsigned int length;
    float v1078;
    __int64 v1079;
    float v1080;
    float v1081;
    float v1082;
    __int64 v1087;
    float v1096;
    __int64 v1097;
    unsigned int v1098;
    __int64 v1112;
    float v1113;
    float v1114;
    float v1115;
    __int64 v1120;
    float v1129;
    __int64 v1130;
    unsigned int v1131;
    unsigned char animationSpeedInformationConcreteClasses;
    __int64 v_lh0;
    v1008 = (__int64)((__int64)(self));
    v1009 = (float)((float)0);
    v1010 = (__int64)((__int64)(self) + (__int64)88);
    v1011 = (__int64)((__int64)(arDirectionMaxA));
    v1012 = (__int64)((__int64)(arDirectionMinA));
    if (!(v1009 != (float)*(float*)((char*)(v1010)))) {
        if (!(v1009 != (float)*(float*)((char*)(v1010) + 4))) {
            v1013 = (unsigned char)((unsigned char)0);
            goto LCopy;
        }
    }
    zAngleFromVector = (float)NiPoint3_GetZAngleFromVector((__int64)(v1010));
    v1027 = (float)((float)(*(float*)real_40490fdb));
    v1028 = (float)(zAngleFromVector);
    if (!(v1028 <= v1027)) {
        v1029 = (float)(v1028 - (float)(*(float*)real_c0490fdb));
        v1030 = (float)((float)(*(float*)real_40c90fdb));
        v1031 = (float)(v1029);
        v1039 = (float)fmodf((float)(v1031), (float)(v1030));
        v1045 = (float)(v1039);
        v1028 = (float)(v1045 - v1027);
        goto LocalL;
    }
    v1046 = (float)((float)(*(float*)real_c0490fdb));
    if (!(v1028 >= v1046)) {
        v1047 = (float)((float)(*(float*)real_40c90fdb));
        v1048 = (float)(v1028 - v1046);
        v1049 = (float)(v1048);
        v1057 = (float)fmodf((float)(v1049), (float)(v1047));
        v1063 = (float)(v1057);
        v1028 = (float)(v1063 + v1027);
    }
    LocalL:;
    v1064 = (__int64)(v1008 + (__int64)104);
    length = (int)BSFixedString_QLength((__int64)(v1064));
    if (length != (unsigned int)0) {
        v1009 = (float)((float)(*(float*)fMaxSpeedAdjustmentPercentS_uValue_str));
    }
    v1078 = (float)((float)1.0f);
    v1079 = (__int64)((__int64)&v_lh0);
    v1080 = (float)(v1078);
    v1081 = (float)(v1080 - v1009);
    v1082 = (float)(v1081 * (float)*(float*)((char*)(v1008) + 112));
    v1087 = (__int64)AnimationSpeedInformationTypes_RequestedSpeed_ctor_float((__int64)(v1079), (float)(v1082));
    v1096 = (float)(v1028);
    v1097 = (__int64)(v1012);
    v1098 = (unsigned int)(*(int*)((char*)(v1087)));
    BSTArray_Add_AnimationSpeedInformationConcreteClasses((__int64)(v1097), (float)(v1096), (int)((int)(v1098)));
    v1112 = (__int64)((__int64)&v_lh0);
    v1113 = (float)(v1078 + v1009);
    v1114 = (float)(v1113 * (float)*(float*)((char*)(v1008) + 112));
    v1115 = (float)(v1114);
    v1120 = (__int64)AnimationSpeedInformationTypes_RequestedSpeed_ctor_float((__int64)(v1112), (float)(v1115));
    v1129 = (float)(v1028);
    v1130 = (__int64)(v1011);
    v1131 = (unsigned int)(*(int*)((char*)(v1120)));
    animationSpeedInformationConcreteClasses = (unsigned char)BSTArray_Add_AnimationSpeedInformationConcreteClasses((__int64)(v1130), (float)(v1129), (int)((int)(v1131)));
    v1013 = (unsigned char)((unsigned char)1);
    LCopy:;
    return (unsigned char)(v1013);
}

// @f4 0x1416ef570  bsanimation/AnimationSpeedInformationConcreteClasses.cpp:257
namespace ns_SpeedSampledAnimationSpeedContour_GetGraphSpeedForRequestedSpeedAndDirectionImpl {
template <class T> struct ContourSamples : BSTArrayHeapAllocator, BSTArrayBase {
  const T &at(unsigned index) const {
    return static_cast<const T *>(data)[index];
  }
  void find(const float &value, unsigned &index) const {
    unsigned result = unsigned(-1);
    if (!size)
      result = 0;
    else {
      int low = 0;
      int high = size - 1;
      while (low <= high && result == unsigned(-1)) {
        unsigned mid = low + ((high - low) >> 1);
        int order = at(mid).compare(value);
        if (order > 0)
          low = mid + 1;
        else if (order < 0)
          high = mid - 1;
        else
          result = mid;
      }
      if (result == unsigned(-1))
        result = low;
    }
    index = result;
  }
};

struct SpeedPoint {
  float value, key;
  int compare(float a) const { return a > key ? 1 : (a < key ? -1 : 0); }
};
struct DirectionCurve {
  ContourSamples<SpeedPoint> points;
  float key;
  int compare(float a) const { return a > key ? 1 : (a < key ? -1 : 0); }
};
struct SpeedSampledAnimationSpeedContour {
  char contourData[0x58];
  ContourSamples<DirectionCurve> curves;
  char samplingData[0x30];
  bool linear;
};
extern float TWOPI_AnimationSpeedInformationConcreteClasses;
extern const SpeedPoint NiPoint2_ZERO;
struct SpeedValue {
  float value;
};
extern SpeedValue *AnimationSpeedInformationTypes_GraphSpeedInput_ctor_float(SpeedValue *, float);

int SpeedSampledAnimationSpeedContour_GetGraphSpeedForRequestedSpeedAndDirectionImpl(const SpeedSampledAnimationSpeedContour *contour,
                  const float &arRequestedSpeed, float inputAngle, void *,
                  SpeedValue &arGraphSpeedInput) {
  float angle = inputAngle;
  if (!contour->linear) {
    float period = TWOPI_AnimationSpeedInformationConcreteClasses;
    if (period >= 0) {
      if (angle > period)
        angle = fmodf(angle, period);
      else if (angle < 0)
        angle = fmodf(angle, period) + period;
    }
  }
  unsigned curveIndex;
  contour->curves.find(angle, curveIndex);
  if (curveIndex == unsigned(-1) || curveIndex == contour->curves.size)
    curveIndex = 0;
  if (curveIndex < contour->curves.size) {
    const ContourSamples<SpeedPoint> &points =
        contour->curves.at(curveIndex).points;
    unsigned pointIndex;
    points.find(arRequestedSpeed, pointIndex);
    if (pointIndex != unsigned(-1) && pointIndex < points.size) {
      const SpeedPoint &next = points.at(pointIndex);
      const SpeedPoint &previous =
          pointIndex ? points.at(pointIndex - 1) : NiPoint2_ZERO;
      float span = next.key - previous.key;
      float weight = 1.0f;
      if (fabsf(span) > FLT_EPSILON)
        weight = (next.key - arRequestedSpeed) / span;
      SpeedValue result;
      arGraphSpeedInput = *AnimationSpeedInformationTypes_GraphSpeedInput_ctor_float(&result, previous.value * weight +
                                        next.value * (1.0f - weight));
      return AnimationSpeedInformationTypes::GSIR_CAN_BE_REACHED;
    }
    if (pointIndex == points.size) {
      SpeedValue result;
      arGraphSpeedInput = *AnimationSpeedInformationTypes_GraphSpeedInput_ctor_float(&result, points.at(points.size - 1).value);
      return AnimationSpeedInformationTypes::GSIR_NEAREST_RETURNED;
    }
  }
  return AnimationSpeedInformationTypes::GSIR_NO_SPEED_INFO_AVAILABLE;
}
}   // namespace ns_SpeedSampledAnimationSpeedContour_GetGraphSpeedForRequestedSpeedAndDirectionImpl

// @f4 0x1416ef7b0  bsanimation/AnimationSpeedInformationConcreteClasses.cpp:312
namespace ns_SpeedSampledAnimationSpeedContour_GetOptimalSpeedsForDirectionImpl {
namespace AnimationSpeedInformationTypes {
struct RequestedSpeed {
    float fSpeed;
    explicit RequestedSpeed(float afSpeed);
    bool operator==(const RequestedSpeed& other) const { return fSpeed == other.fSpeed; }
};
}
using AnimationSpeedInformationTypes::RequestedSpeed;
template<class K, class V> struct BSTTuple { K first; V second; };
template<class T> struct BSTArrayIterator {
    const T* current;
    explicit BSTArrayIterator(const T* p) : current(p) {}
    const T& operator*() const { return *current; }
    BSTArrayIterator& operator++() { ++current; return *this; }
    bool operator!=(const BSTArrayIterator& other) const { return current != other.current; }
};
template<class T> struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {
    typedef BSTArrayIterator<T> Iterator;
    Iterator begin() const { const T* first; if (!size) first = 0; else first = static_cast<const T*>(data); return Iterator(first); }
    Iterator end() const { const T* last; if (!size) last = 0; else last = static_cast<const T*>(data)+size; return Iterator(last); }
};
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];
struct ScrapFunctor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};
template<class T> class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    __forceinline unsigned Find(const T& item) const {
        unsigned found = -1;
        for (unsigned i = 0; i < size && found == -1; ++i)
            if (static_cast<const T*>(data)[i] == item)
                found = i;
        return found;
    }
    __forceinline void AddUnique(const T& item) {
        if (Find(item) != -1)
            return;
        ScrapFunctor functor = {BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, this};
        unsigned index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != -1)
            new (&static_cast<T*>(data)[index]) T(item);
    }
};
extern const float real_40490fdb;
extern float fDirectionAngleDifferenceToUseBinForSC;
class SpeedSampledAnimationSpeedContour : public AnimationSpeedContour {
    BSSpeedSampleStateData StoredSpeedData;
    BSTArray<BSTTuple<float,float> > OptimalDirectionAndSpeedA;
    bool DataZeroCentered;
    virtual bool GetOptimalSpeedsForDirectionImpl(float afDirectionC, BSScrapArray<RequestedSpeed>& arOptimalSpeedA) const;
};

// src: PC_PDB_2019 0x1416ef7b0
bool SpeedSampledAnimationSpeedContour::GetOptimalSpeedsForDirectionImpl(float afDirectionC, BSScrapArray<RequestedSpeed>& arOptimalSpeedA) const {
    bool result = false;
    for (const auto& optimal : OptimalDirectionAndSpeedA) {
        float direction = optimal.first - afDirectionC;
        if (direction > real_40490fdb)
            direction = fmodf(direction - -3.1415927f, 6.2831855f) - real_40490fdb;
        else if (!(direction >= -3.1415927f))
            direction = fmodf(direction - -3.1415927f, 6.2831855f) + real_40490fdb;
        if (fabsf(direction) < fDirectionAngleDifferenceToUseBinForSC) {
            arOptimalSpeedA.AddUnique(RequestedSpeed(optimal.second));
            result = true;
        }
    }
    return result;
}
}   // namespace ns_SpeedSampledAnimationSpeedContour_GetOptimalSpeedsForDirectionImpl

// @f4 0x1416efa20  bsanimation/AnimationSpeedInformationConcreteClasses.cpp:329
namespace ns_SpeedSampledAnimationSpeedContour_CreateDirectionalMinAndMaxArraysImpl {
template <class T1, class T2>
struct BSTTuple
{
    BSTTuple(T1 aFirst, T2 aSecond) : first(aFirst), second(aSecond) {}

    T1 first;
    T2 second;
};

extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

template <class T>
struct BSTArrayIterator
{
    const T* ptr;

    explicit BSTArrayIterator(const T* p) : ptr(p) {}
    const T& operator*() const { return *ptr; }
    const T* operator->() const { return ptr; }
    BSTArrayIterator& operator++()
    {
        ++ptr;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return ptr != other.ptr; }
};

template <class T>
BSTArrayIterator<T> Begin(const BSTArray<T, BSTArrayHeapAllocator>& a)
{
    const T* first = 0;
    if (a.size)
        first = static_cast<const T*>(a.data);
    return BSTArrayIterator<T>(first);
}

template <class T>
BSTArrayIterator<T> End(const BSTArray<T, BSTArrayHeapAllocator>& a)
{
    const T* last = 0;
    if (!a.size)
        last = 0;
    else
        last = static_cast<const T*>(a.data) + a.size;
    return BSTArrayIterator<T>(last);
}

template <class TupleT, class T1, class T2>
uint32_t Add(BSTArray<TupleT, BSTArrayHeapAllocator>& a, T1 aFirst, T2 aSecond)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&a);
    uint32_t uiIndex = a.AddUninitialized(functor, a.capacity, sizeof(TupleT));
    reinterpret_cast<const void**>(&functor)[0] = BSTArrayBase_IAllocatorFunctor_vftable;
    if (uiIndex != 0xFFFFFFFF)
        new (static_cast<TupleT*>(a.data) + uiIndex) TupleT(aFirst, aSecond);
    return uiIndex;
}

namespace AnimationSpeedInformationTypes
{
struct RequestedSpeed
{
    RequestedSpeed(float afSpeed);

    float fSpeed;
};
}

class BSSpeedSampleStateData
{
public:
    struct DirectionSampleData
    {
        BSTArray<BSTTuple<float, float>, BSTArrayHeapAllocator> SpeedSamplesA;
        float fDirection;
    };

    BSTArray<DirectionSampleData, BSTArrayHeapAllocator> DirectionSamplesA;
    uint32_t uiUnknown18;
    float fUnknown1C;
    float fUnknown20;
    float fUnknown24;
    float fUnknown28;
};

typedef BSTArray<BSTTuple<float, AnimationSpeedInformationTypes::RequestedSpeed>, BSTArrayHeapAllocator> RequestedSpeedArray;


class SpeedSampledAnimationSpeedContour : public AnimationSpeedContour
{
private:
    virtual bool CreateDirectionalMinAndMaxArraysImpl(RequestedSpeedArray& arDirectionMinA, RequestedSpeedArray& arDirectionMaxA) const;

public:
    BSSpeedSampleStateData StoredSpeedData;
    BSTArray<BSTTuple<float, float>, BSTArrayHeapAllocator> OptimalDirectionAndSpeedA;
    bool DataZeroCentered;
};

extern const float real_40490fdb;
extern const float real_c0490fdb;
extern const float real_40c90fdb;

// src: PC_PDB_2019 0x1416efa20
bool SpeedSampledAnimationSpeedContour::CreateDirectionalMinAndMaxArraysImpl(RequestedSpeedArray& arDirectionMinA, RequestedSpeedArray& arDirectionMaxA) const
{
    const float fMinAngle = -3.1415927f;
    const float fAngleRange = 6.2831855f;

    bool result = false;
    BSTArrayIterator<BSSpeedSampleStateData::DirectionSampleData> it = Begin(StoredSpeedData.DirectionSamplesA);
    BSTArrayIterator<BSSpeedSampleStateData::DirectionSampleData> end = End(StoredSpeedData.DirectionSamplesA);
    for (; it != end; ++it)
    {
        if (it->SpeedSamplesA.size == 0)
            continue;

        float direction = it->fDirection;
        if (!DataZeroCentered)
        {
            if (direction > real_40490fdb)
                direction = fmodf(direction - fMinAngle, fAngleRange) - real_40490fdb;
            else if (direction < fMinAngle)
                direction = fmodf(direction - fMinAngle, fAngleRange) + real_40490fdb;
        }

        Add(arDirectionMinA, direction, AnimationSpeedInformationTypes::RequestedSpeed(static_cast<const BSTTuple<float, float>*>(it->SpeedSamplesA.data)[0].second));
        uint32_t lastIndex = it->SpeedSamplesA.size - 1;
        Add(arDirectionMaxA, direction, AnimationSpeedInformationTypes::RequestedSpeed(static_cast<const BSTTuple<float, float>*>(it->SpeedSamplesA.data)[lastIndex].second));
        result = true;
    }
    return result;
}
}   // namespace ns_SpeedSampledAnimationSpeedContour_CreateDirectionalMinAndMaxArraysImpl

// @f4 0x1416efe90  bsanimation/AnimationSpeedInformationConcreteClasses.cpp:480
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_CollectionAnimationSpeedContour_CreateDirectionalMinAndMaxArraysImpl {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

namespace AnimationSpeedInformationTypes {
struct RequestedSpeed {
    float fSpeed;
    RequestedSpeed(float);
};
}

template <class A, class B> struct BSTTuple {
    A first;
    B second;
    BSTTuple(const BSTTuple &other) : first(other.first), second(other.second) {}
};

template <class T> class BSTArrayIterator {
    const T *pCurrent;
  public:
    explicit BSTArrayIterator(const T *p) : pCurrent(p) {}
    const T &operator*() const { return *pCurrent; }
    BSTArrayIterator &operator++() { ++pCurrent; return *this; }
    bool operator!=(const BSTArrayIterator &other) const { return pCurrent != other.pCurrent; }
};

template <class T> static inline BSTArrayIterator<T> begin(const BSTArray<T, BSTArrayHeapAllocator> &array) {
    return BSTArrayIterator<T>(!array.size ? nullptr : static_cast<const T *>(array.QBuffer()));
}

template <class T> static inline BSTArrayIterator<T> end(const BSTArray<T, BSTArrayHeapAllocator> &array) {
    return BSTArrayIterator<T>(!array.size ? nullptr : static_cast<const T *>(array.QBuffer()) + array.size);
}

template <class T> static inline T &At(BSTArray<T, BSTArrayHeapAllocator> &array, unsigned i) {
    return static_cast<T *>(array.QBuffer())[i];
}

template <class T> static inline const T &At(const BSTArray<T, BSTArrayHeapAllocator> &array, unsigned i) {
    return static_cast<const T *>(array.QBuffer())[i];
}

typedef BSTTuple<float, AnimationSpeedInformationTypes::RequestedSpeed> DirectionSpeed;
typedef BSTArray<DirectionSpeed, BSTArrayHeapAllocator> DirectionArray;
// Append and copy pass the source as the first argument and the destination by reference.
extern bool BSTArray_AppendTo_BSTTuple(const DirectionArray *, DirectionArray &);
extern bool BSTArray_CopyTo_RequestedSpeed(const DirectionArray *, DirectionArray &);
extern bool DirectionCloseEnough(const DirectionSpeed &, const DirectionSpeed &);
extern bool BSTArray_Insert_AnimationSpeedInformationTypes(DirectionArray *, unsigned, const DirectionSpeed &);
extern const void *BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void *BSTArrayBase_IAllocatorFunctor_vftable[];

static __forceinline unsigned InsertionIndex(const DirectionArray &array, unsigned count,
                                             const float &direction) {
    unsigned index = unsigned(-1);
    if (!count)
        return 0;
    int low = 0;
    int high = count - 1;
    while (low <= high && index == unsigned(-1)) {
        unsigned mid = low + ((high - low) >> 1);
        if (!(direction > At(array, mid).first)) {
            if (At(array, mid).first > direction)
                high = mid - 1;
            else
                index = mid;
        } else
            low = mid + 1;
    }
    if (index == unsigned(-1))
        index = low;
    return index;
}

static __forceinline void InsertDirection(DirectionArray &array, unsigned index, const DirectionSpeed &value) {
    // The allocator passes its table and heap pointer together and resets the table after insertion.
    struct ArrayFunctor {
        const void **vtable;
        BSTArrayHeapAllocator *allocator;
    } functor = {BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable, &array};
    bool inserted = array.InsertUninitialized(reinterpret_cast<const BSTArrayBase::IAllocatorFunctor &>(functor),
                                              array.data, array.capacity, index, sizeof(DirectionSpeed));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (inserted)
        new (static_cast<DirectionSpeed *>(array.data) + index) DirectionSpeed(value);
}

template <bool Minimum>
static __forceinline void MergeDirections(const DirectionArray &source, DirectionArray &output) {
    for (const auto &entry : source) {
        unsigned count = output.size;
        unsigned found = unsigned(-1);
        for (unsigned i = 0; i < count && found == unsigned(-1); ++i) {
            if (DirectionCloseEnough(At(output, i), entry))
                found = i;
        }
        if (found != unsigned(-1)) {
            DirectionSpeed &current = At(output, found);
            float a = current.second.fSpeed, b = entry.second.fSpeed;
            current.second =
                AnimationSpeedInformationTypes::RequestedSpeed(Minimum ? (a < b ? a : b) : (a > b ? a : b));
        } else {
            unsigned index = InsertionIndex(output, count, entry.first);
            if (index != unsigned(-1)) {
                if (Minimum)
                    BSTArray_Insert_AnimationSpeedInformationTypes(&output, index, entry);
                else
                    InsertDirection(output, index, entry);
            }
        }
    }
}

class AnimationSpeedContour {
  public:
    virtual ~AnimationSpeedContour();
    volatile long uiRefCount;
    DirectionArray DirectionMinA, DirectionMaxA;
    char contourInfo[0x18];
};

template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <class T, template <class> class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
  public:
    T *pPtr;
    operator T *() const { return pPtr; }
    T *operator->() const { return pPtr; }
};

class CollectionAnimationSpeedContour : public AnimationSpeedContour {
    BSTArray<BSTSmartPointer<AnimationSpeedContour>, BSTArrayHeapAllocator> ContourA;
    bool bDirectionCollection;
    virtual bool CreateDirectionalMinAndMaxArraysImpl(DirectionArray &arDirectionMinA,
                                                      DirectionArray &arDirectionMaxA) const;
};

// src: PC_PDB_2019 0x1416efe90
bool CollectionAnimationSpeedContour::CreateDirectionalMinAndMaxArraysImpl(
    DirectionArray &arDirectionMinA, DirectionArray &arDirectionMaxA) const {
    bool result = false;
    const auto &contours = ContourA;
    if (contours.size) {
        if (bDirectionCollection) {
            for (const auto &item : ContourA) {
                // Keep the contour alive while either output array can grow.
                AnimationSpeedContour *contour = item.pPtr;
                if (item.pPtr)
                    _InterlockedIncrement(&item.pPtr->uiRefCount);
                if (contour) {
                    if ((!arDirectionMinA.size && !arDirectionMaxA.size) ||
                        (contour->DirectionMinA.size == 1 && contour->DirectionMaxA.size == 1)) {
                        BSTArray_AppendTo_BSTTuple(&contour->DirectionMinA, arDirectionMinA);
                        BSTArray_AppendTo_BSTTuple(&contour->DirectionMaxA, arDirectionMaxA);
                    } else {
                        MergeDirections<true>(contour->DirectionMinA, arDirectionMinA);
                        MergeDirections<false>(contour->DirectionMaxA, arDirectionMaxA);
                    }
                    result = true;
                    if (!_InterlockedDecrement(&contour->uiRefCount))
                        delete contour;
                }
            }
        } else if (At(contours, 0) && At(contours, ContourA.size - 1)) {
            BSTArray_CopyTo_RequestedSpeed(&At(contours, 0)->DirectionMinA, arDirectionMinA);
            BSTArray_CopyTo_RequestedSpeed(&At(contours, ContourA.size - 1)->DirectionMaxA, arDirectionMaxA);
            result = true;
        }
    }
    return result;
}
}   // namespace ns_CollectionAnimationSpeedContour_CreateDirectionalMinAndMaxArraysImpl
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x1416f0340  bsanimation/AnimationSpeedInformationConcreteClasses.cpp:581
namespace ns_CollectionAnimationSpeedContour_GetGraphSpeedForRequestedSpeedAndDirectionForSpeedContourHelper {
namespace AnimationSpeedInformationTypes
{
    struct RequestedSpeed
    {
        float fRequestedSpeed;
    };

    struct GraphSpeedInput
    {
        float fGraphSpeedInput;
    };

    enum class GraphSpeedInputResponse
    {
        eNone = 0
    };

    struct AnimationStateAdjustment;
}


template <class T, class A, unsigned int N>
struct BSTObjectArena : BSTObjectArenaScrapAlloc
{
    void* pHead;
    void** ppTail;
    void* pCurr;
    void* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

typedef BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16> AdjustmentArena;


extern float real_7f7fffff;
extern float real_3d4ccccd;

extern "C" float AnimationSpeedContour_CompareSpeedToContour(const AnimationSpeedContour* contour,
    const AnimationSpeedInformationTypes::RequestedSpeed* request,
    float direction, const AdjustmentArena* arena);

extern "C" AnimationSpeedInformationTypes::GraphSpeedInputResponse AnimationSpeedContour_GetGraphSpeedForRequestedSpeedAndDirection(
    const AnimationSpeedContour* contour,
    const AnimationSpeedInformationTypes::RequestedSpeed* request,
    float direction, const AdjustmentArena* arena,
    AnimationSpeedInformationTypes::GraphSpeedInput* graphInput,
    AdjustmentArena* stateAdjustment);

struct CollectionAnimationSpeedContour : AnimationSpeedContour
{
    BSTArray<AnimationSpeedContour*, BSTArrayHeapAllocator> ContourA;
    bool bDirectionCollection;

    AnimationSpeedInformationTypes::GraphSpeedInputResponse GetGraphSpeedForRequestedSpeedAndDirectionForSpeedContourHelper(
        const AnimationSpeedInformationTypes::RequestedSpeed& arRequestedSpeedC,
        float afDirectionC,
        const AdjustmentArena& arLastStateAdjustementMadeAC,
        AnimationSpeedInformationTypes::GraphSpeedInput& arGraphSpeedInput,
        AdjustmentArena& arStateAdjustementToMakeA) const;
};

// src: PC_PDB_2019 0x1416f0340
AnimationSpeedInformationTypes::GraphSpeedInputResponse CollectionAnimationSpeedContour::GetGraphSpeedForRequestedSpeedAndDirectionForSpeedContourHelper(
    const AnimationSpeedInformationTypes::RequestedSpeed& arRequestedSpeedC,
    float afDirectionC,
    const AdjustmentArena& arLastStateAdjustementMadeAC,
    AnimationSpeedInformationTypes::GraphSpeedInput& arGraphSpeedInput,
    AdjustmentArena& arStateAdjustementToMakeA) const
{
    AnimationSpeedInformationTypes::GraphSpeedInputResponse response = AnimationSpeedInformationTypes::GraphSpeedInputResponse::eNone;
    int chosen = -1;
    int fallback = -1;
    unsigned int index = 0;
    bool negativeFound = false;
    float bestDelta = real_7f7fffff;

    if (ContourA.size > 0)
    {
        float lowThreshold = -1.5f;
        float zero = 0.0f;

        do
        {
            if (chosen != -1 || negativeFound)
                break;

            unsigned int contourIndex = index;
            AnimationSpeedContour* contour = ((AnimationSpeedContour**)ContourA.data)[contourIndex];
            if (contour)
            {
                float delta = AnimationSpeedContour_CompareSpeedToContour(contour, &arRequestedSpeedC, afDirectionC, &arLastStateAdjustementMadeAC);
                float absDelta = fabsf(delta);

                if (absDelta <= real_3d4ccccd)
                {
                    chosen = (int)index;
                }
                else if (delta < zero && index == 0)
                {
                    chosen = -1;
                    if (delta >= lowThreshold)
                        chosen = 0;
                    negativeFound = true;
                }
                else if (absDelta < bestDelta)
                {
                    bestDelta = absDelta;
                    fallback = (int)index;
                }
            }
        } while (++index < ContourA.size);
    }

    if (chosen == -1 && fallback != -1)
        chosen = fallback;

    if ((unsigned int)chosen < ContourA.size)
    {
        AnimationSpeedContour* contour = ((AnimationSpeedContour**)ContourA.data)[(unsigned int)chosen];
        if (contour)
            response = AnimationSpeedContour_GetGraphSpeedForRequestedSpeedAndDirection(contour, &arRequestedSpeedC, afDirectionC, &arLastStateAdjustementMadeAC, &arGraphSpeedInput, &arStateAdjustementToMakeA);
    }

    return response;
}
}   // namespace ns_CollectionAnimationSpeedContour_GetGraphSpeedForRequestedSpeedAndDirectionForSpeedContourHelper

// @f4 0x1416f0bf0  bsanimation/AnimationSpeedInformationConcreteClasses.cpp:468
extern float fDirectionAngleDifferenceToUseBinForSC;

bool DirectionCloseEnough(float* a, float* b)
{
    float d = *a - *b;
    if (d > 3.1415927f) {
        d = fmodf(d - -3.1415927f, 6.2831855f) - 3.1415927f;
    } else if (d < -3.1415927f) {
        d = fmodf(d - -3.1415927f, 6.2831855f) + 3.1415927f;
    }
    return fDirectionAngleDifferenceToUseBinForSC > fabsf(d);
}

// @f4 0x1416f1200  bscore/bstarrayalg.h:197
struct FloatArray
{
    char pad00[8];
    float* data;            // 0x08
    char pad10[8];
    uint32_t size;          // 0x18

    uint32_t Find_AnimationSpeedInformationTypes_RequestedSpeed(const float* value, uint32_t start);
};

uint32_t FloatArray::Find_AnimationSpeedInformationTypes_RequestedSpeed(const float* value, uint32_t start)
{
    uint32_t found = 0xffffffff;
    for (uint32_t i = start; i < size && found == 0xffffffff; ++i)
    {
        if (data[i] == *value)
            found = i;
    }
    return found;
}
