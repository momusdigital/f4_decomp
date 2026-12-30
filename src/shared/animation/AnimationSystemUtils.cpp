// Functions of shared/animation/AnimationSystemUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiMatrix3.h"
#include <atomic>
#include <intrin.h>
#include "NiPoint3.h"
#include <stdint.h>
#include "BSFixedString.h"
#include <string.h>
#include "BSTArray.h"
#include <new>
#include "BSScrapArray.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <emmintrin.h>
#include "shared/BlockTree.h"
#include "shared/EntryManager.h"
#include "shared/ManagedObject.h"
#include "shared/OwnerStandIn.h"
#include "shared/Position.h"
#include "shared/RegistryHost.h"
#include "shared/RegistryKey.h"
#include "shared/SubgraphIdentifier.h"
#include "shared/TreeBlock.h"
#include "shared/SubgraphHandle.h"
#include "Setting.h"
#include "NiPoint4.h"
#include "shared/TESObjectWEAP.h"
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "Actor.h"
#include "TESForm.h"
#include "shared/Filter.h"
#include "types/BSAnimationGraphManager.h"
#include "types/AnimationClipDataSingleton.h"
#include "types/BGSGamebryoSequenceGeneratorHolderSingleton.h"
#include "types/BGSSynchronizedAnimationManager.h"
#include "types/BSLimbIKModifierUtility.h"
#include "types/BSiStateTaggingListenerSingleton.h"
#include "types/hkbCharacter.h"
#include "types/BShkbAnimationGraph.h"
#include "shared/NiQuaternion.h"
#include "shared/LookupKey.h"
#include "types/BSStateMachineCallbackSingleton.h"
#include "enums/BSContainer.h"

// @f4 0x1407ff740  bsmain/BSQueuedResourceCollection.h:216
namespace ns_AnimationSystemUtils_lambda_3917b636_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool AnimationSystemUtils_lambda_3917b636_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_AnimationSystemUtils_lambda_3917b636_operator_call

// @f4 0x1407ff790  bsmain/BSQueuedResourceCollection.h:251
namespace ns_AnimationSystemUtils_lambda_4b841932_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool AnimationSystemUtils_lambda_4b841932_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_AnimationSystemUtils_lambda_4b841932_operator_call

// @f4 0x1407ff7e0  shared/animation/AnimationSystemUtils.cpp:129
// src: REASONED initializes the selected object fields to their observed default values.
uint8_t* InitializeFields0And8And10And18(uint8_t* fields) {
    *reinterpret_cast<uint64_t*>(fields + 0) = 0;
    *reinterpret_cast<uint64_t*>(fields + 8) = 0;
    *reinterpret_cast<uint64_t*>(fields + 16) = 0;
    *reinterpret_cast<uint32_t*>(fields + 24) = 0;
    return fields;
}

// @f4 0x1407ff800  shared/animation/AnimationSystemUtils.cpp:141
namespace ns_AnimationSystemUtils_UtilsClipData_ctor_ClipGeneratorData_BoundAnimationData {
struct UtilsClipData;

#pragma pack(push, 1)
struct UtilsClipData
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned int u10;
	unsigned __int64 u14;
};
#pragma pack(pop)

UtilsClipData* AnimationSystemUtils_UtilsClipData_ctor_ClipGeneratorData_BoundAnimationData(UtilsClipData* apThis, unsigned __int64 apClipData, unsigned __int64 apAnimData)
{
	apThis->u0 = apClipData;
	apThis->u8 = apAnimData;
	apThis->u10 = 0x3f800000;
	apThis->u14 = 0x3f800000;
	return apThis;
}
}   // namespace ns_AnimationSystemUtils_UtilsClipData_ctor_ClipGeneratorData_BoundAnimationData

// @f4 0x1407ff820  shared/animation/AnimationSystemUtils.cpp:157
// Two pointers followed by three floats.
struct Record {
    void* first;
    void* second;
    float x;
    float y;
    float z;
};

// AnimationSystemUtils_UtilsClipData_ctor_float: fills a record and returns it.  src: reasoned name (placeholder kept)
Record* AnimationSystemUtils_UtilsClipData_ctor_float(Record* self, void* first, void* second, float x, float y, float z)
{
    self->first = first;
    self->second = second;
    self->x = x;
    self->y = y;
    self->z = z;
    return self;
}

// @f4 0x1407ff850  shared/animation/AnimationSystemUtils.cpp:177
namespace ns_AnimationSystemUtils_UtilsClipData_ctor_2 {
struct UtilsClipData
{
    uint64_t field00;
    uint64_t field08;
    uint32_t field10;
    uint32_t field14;
    uint32_t field18;
};

extern "C" UtilsClipData* AnimationSystemUtils_UtilsClipData_ctor(UtilsClipData* dest, const UtilsClipData* arCopy)
{
    dest->field00 = arCopy->field00;
    dest->field08 = arCopy->field08;
    dest->field10 = arCopy->field10;
    dest->field14 = arCopy->field14;
    dest->field18 = arCopy->field18;

    return dest;
}
}   // namespace ns_AnimationSystemUtils_UtilsClipData_ctor_2

// @f4 0x1407ff880  shared/animation/AnimationSystemUtils.cpp:183
struct DataBlock
{
    uint64_t field00;
    uint64_t field08;
    uint32_t field10;
    uint32_t field14;
    uint32_t field18;
};

extern "C" DataBlock* AnimationSystemUtils_UtilsClipData_operator_assign(DataBlock* dest, const DataBlock* src)
{
    dest->field00 = src->field00;
    dest->field08 = src->field08;
    dest->field10 = src->field10;
    dest->field14 = src->field14;
    dest->field18 = src->field18;

    return dest;
}

// @f4 0x1407ff8b0  shared/animation/AnimationSystemUtils.cpp:162
namespace ns_AnimationSystemUtils_UtilsClipData_dtor {
struct UtilsClipData;

struct UtilsClipData
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};

extern __declspec(thread) unsigned int etMemContextS;

void AnimationSystemUtils_UtilsClipData_dtor(UtilsClipData* apThis)
{
	unsigned int v0 = etMemContextS;
	apThis->u0 = 0;
	apThis->u8 = 0;
	etMemContextS = v0;
}
}   // namespace ns_AnimationSystemUtils_UtilsClipData_dtor

// @f4 0x1407ffd20  shared/animation/AnimationSystemUtils.cpp:320
namespace ns_AnimationSystemUtils_GetStoredClipInfoFromEvent {
struct StackObj38
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern int BSFixedString_QEmptyString_local_static_guard;
extern unsigned char str_empty[];
extern unsigned char BSFixedString_QEmptyString_empty[];
extern void* BSTSingletonSDMBase_pinstanceS_AnimationClipDataSingleton;
unsigned char AnimationEventLookupSingleton_GetClipGeneratorForEvent(void*, void*, void*);
unsigned char BSTArray_Add_AnimationSystemUtils(void*, void*, void*);
unsigned char AnimationClipDataSingleton_GetClipInformation_2(void*, void*, void*, void*, void*);
void* BSFixedString_ctor(void*, void*, void*, void*);
void* BSFixedString_ctor_char(void*, void*);
void* BSFixedString_dtor(void*);
void* atexit_atonexit(void (*)());
void atexit_BSFixedString_QEmptyString_empty();

int AnimationSystemUtils_GetStoredClipInfoFromEvent(void* arSubGraphIdentifier, void* arEventName, void* arGraphName, void* arClipData)
{
    unsigned char clipGeneratorName[8];
    StackObj38 tmp2;
    unsigned char value7;
    void* result;
    unsigned char result2;
    void* result3;
    void* result4;
    unsigned char result5;
    unsigned char result6;
    void* result7;
    result = BSFixedString_ctor(clipGeneratorName, arEventName, arGraphName, arClipData);
    result2 = AnimationEventLookupSingleton_GetClipGeneratorForEvent(arGraphName, arEventName, clipGeneratorName);
    unsigned char value9;
    if (result2 != 0)
    {
        if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
        {
            BSFixedString_QEmptyString_local_static_guard = BSFixedString_QEmptyString_local_static_guard | 1;
            result3 = BSFixedString_ctor_char(BSFixedString_QEmptyString_empty, str_empty);
            result4 = atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
        }
        tmp2.m0 = 0;
        tmp2.m8 = 0;
        result5 = AnimationClipDataSingleton_GetClipInformation_2(BSTSingletonSDMBase_pinstanceS_AnimationClipDataSingleton, arSubGraphIdentifier, clipGeneratorName, BSFixedString_QEmptyString_empty, &tmp2);
        if (result5 == 0)
        {
            value7 = result5;
            goto L_bb;
        }
        result6 = BSTArray_Add_AnimationSystemUtils(arClipData, tmp2.m0, tmp2.m8);
        value9 = 1;
    }
    else
    {
        value7 = result2;
        L_bb: ;
        value9 = 0;
    }
    result7 = BSFixedString_dtor(clipGeneratorName);
    return value9;
}
}   // namespace ns_AnimationSystemUtils_GetStoredClipInfoFromEvent

// @f4 0x1407ffe10  shared/animation/AnimationSystemUtils.cpp:390
namespace ns_AnimationSystemUtils_SumAnimationDataToTime {
// A point (three floats), copied float by float.
struct NiPoint3 {
    float x;   // 00
    float y;   // 04
    float z;   // 08

    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
};


class P_FE10Source;

extern float NiPoint3_ZERO;              // the zero point's x
extern float NiPoint3_ZERO_y;              // the zero point's y
extern float NiPoint3_ZERO_z;              // the zero point's z
extern NiQuaternion NiQuaternion_IDENTITY;     // the identity rotation

bool GetAnimationDataAtTime(P_FE10Source* source, float time, NiPoint3* point, NiQuaternion* rotation);  // samples
void NiQuaternion_FastNormalize(NiQuaternion* rotation);                                        // inverts a rotation
NiQuaternion* NiQuaternion_UnitInverse(NiQuaternion* result, const NiQuaternion* rotation);  // normalises a rotation
void NiQuaternion_operator_mul_assign(NiQuaternion* rotation, const NiQuaternion* by);             // rotates by a rotation

// src: reasoned name (samples a pose relative to the start; the real name is not known yet).
// Samples the source at the time and at 0; makes the sampled pose relative to the start pose (offset taken off,
// rotation combined with the normalised inverse start rotation). Fails when either sample fails.
bool AnimationSystemUtils_SumAnimationDataToTime(P_FE10Source* arClipData, float afTime, NiPoint3& arTranslate, NiQuaternion& arRotation)
{
    NiPoint3 startPoint(NiPoint3_ZERO, NiPoint3_ZERO_y, NiPoint3_ZERO_z);
    NiQuaternion qstartRotation = NiQuaternion_IDENTITY;
    if (GetAnimationDataAtTime(arClipData, afTime, &arTranslate, &arRotation) && GetAnimationDataAtTime(arClipData, 0.0f, &startPoint, &qstartRotation)) {
        NiQuaternion_FastNormalize(&qstartRotation);
        NiQuaternion normalised;
        qstartRotation = *NiQuaternion_UnitInverse(&normalised, &qstartRotation);
        arTranslate.x -= startPoint.x;
        arTranslate.y -= startPoint.y;
        arTranslate.z -= startPoint.z;
        NiQuaternion_operator_mul_assign(&arRotation, &qstartRotation);
        return true;
    }
    return false;
}
}   // namespace ns_AnimationSystemUtils_SumAnimationDataToTime

// @f4 0x140800120  shared/animation/AnimationSystemUtils.cpp:412
class MeasureSource;
class MeasureTarget;

// src: reasoned name. Measures between two objects, writing two float results; returns whether it succeeded.
bool AnimationSystemUtils_GetTimesForClipDataFromEvent(MeasureSource* source, MeasureTarget* target, float* primary, float* secondary, bool flag);

// The same measurement when only the first result is wanted.
bool AnimationSystemUtils_GetEventTimeFromClipData(MeasureSource* source, MeasureTarget* target, float* primary, bool flag)
{
    float unused;
    return AnimationSystemUtils_GetTimesForClipDataFromEvent(source, target, primary, &unused, flag);
}

// @f4 0x140800520  shared/animation/AnimationSystemUtils.cpp:503
namespace ns_AnimationSystemUtils_GetAnimationTranslation {
struct NiPoint3 {
    float x, y, z;
    NiPoint3() {}
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
    NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
    NiPoint3& operator=(const NiPoint3& p) {
        x = p.x; y = p.y; z = p.z; return *this;
    }
    NiPoint3 operator-(const NiPoint3& p) const {
        return NiPoint3(x - p.x, y - p.y, z - p.z);
    }
    NiPoint3 operator*(float weight) const {
        return NiPoint3(x * weight, y * weight, z * weight);
    }
    void operator+=(const NiPoint3& p) { x += p.x; y += p.y; z += p.z; }
};
extern const NiPoint3 NiPoint3_ZERO;
struct MotionSamples {
    unsigned __int64 taggedData;
    unsigned count;
    bool hasTaggedStorage() const { return (static_cast<unsigned char>(taggedData) & 1) != 0; }
    const NiPoint3& last() const;
};
extern const NiPoint3* BSTInterpolatorData_NiPoint3_GetZeroItem(const MotionSamples*);
inline const NiPoint3& MotionSamples::last() const {
    if (count > static_cast<unsigned>(!hasTaggedStorage()))
        return reinterpret_cast<const NiPoint3*>(taggedData & ~1ULL)[count - 1];
    return *BSTInterpolatorData_NiPoint3_GetZeroItem(this);
}
struct MotionTrack {
    void* type;
    MotionSamples samples;
    char trackState[0x18];
    float duration;
};
struct MotionClip {
    char playback[12];
    float offset;
    bool loop, mirror;
};
struct MotionContribution {
    MotionClip* clip;
    MotionTrack* track;
    float rate, weight;
    unsigned __int64 state;
};
struct MotionBlend {
    void* type;
    MotionContribution* entries;
    unsigned capacity, allocatorState, count;
};
extern void BoundAnimationData_GetTranslationAtTime(MotionTrack*, float, NiPoint3&);
bool AnimationSystemUtils_GetAnimationTranslation(const MotionBlend* arClipData, NiPoint3& arTranslate) {
    arTranslate = NiPoint3_ZERO;
    bool contributed = false;
    for (unsigned i = 0; i < arClipData->count; ++i) {
        if (!(arClipData->entries[i].weight <= 0.0f) && arClipData->entries[i].track && arClipData->entries[i].clip) {
            NiPoint3 endpoint = !(arClipData->entries[i].rate < 0) ? arClipData->entries[i].track->samples.last() : NiPoint3_ZERO;
            NiPoint3 nipstart = NiPoint3_ZERO;
            float rate = arClipData->entries[i].rate;
            float time = rate > 0 ? rate * 0.0f + arClipData->entries[i].clip->offset
                                  : rate * 0.0f + arClipData->entries[i].track->duration - arClipData->entries[i].clip->offset;
            BoundAnimationData_GetTranslationAtTime(arClipData->entries[i].track, time, nipstart);
            NiPoint3 delta = (endpoint - nipstart) * arClipData->entries[i].weight;
            if (arClipData->entries[i].clip->mirror)
                delta.x = -delta.x;
            arTranslate += delta;
            contributed = true;
        }
    }
    return contributed;
}
}   // namespace ns_AnimationSystemUtils_GetAnimationTranslation

// @f4 0x140800dc0  shared/animation/AnimationSystemUtils.cpp:628
namespace ns_AnimationSystemUtils_GetTranslationFromClipData {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
  NiPoint3(const NiPoint3 &pt) : x(pt.x), y(pt.y), z(pt.z) {}
  NiPoint3 &operator=(const NiPoint3 &pt) {
    x = pt.x;
    y = pt.y;
    z = pt.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &pt) const {
    return NiPoint3(x - pt.x, y - pt.y, z - pt.z);
  }
  NiPoint3 &operator*=(float fScalar) {
    x *= fScalar;
    y *= fScalar;
    z *= fScalar;
    return *this;
  }
  NiPoint3 &operator-=(const NiPoint3 &pt) {
    x -= pt.x;
    y -= pt.y;
    z -= pt.z;
    return *this;
  }
  NiPoint3 operator*(float fScalar) const {
    return NiPoint3(x * fScalar, y * fScalar, z * fScalar);
  }
};
extern const NiPoint3 NiPoint3_ZERO;

struct InterpolatorSamples {
  unsigned __int64 taggedData;
  unsigned count;
  bool hasTaggedStorage() const {
    return (static_cast<unsigned char>(taggedData) & 1) != 0;
  }
  const NiPoint3 &last() const;
};
extern const NiPoint3 *BSTInterpolatorData_NiPoint3_GetZeroItem(const InterpolatorSamples *);
inline const NiPoint3 &InterpolatorSamples::last() const {
  if (count > static_cast<unsigned>(!hasTaggedStorage()))
    return reinterpret_cast<const NiPoint3 *>(taggedData & ~1ULL)[count - 1];
  return *BSTInterpolatorData_NiPoint3_GetZeroItem(this);
}

class BoundAnimationData {
public:
  void *type;
  InterpolatorSamples Translations;
  char animation[0x18];
  float duration;
  void GetTranslationAtTime(float afDelta, NiPoint3 &arOut) const;
};

struct ClipTiming {
  char playback[12];
  float offset;
  bool loop, mirror;
};

template <class T> class BSScrapArray {
public:
  void *heap;
  T *data;
  unsigned __int64 capacity;
  unsigned size;
};

namespace AnimationSystemUtils {
struct UtilsClipData {
  ClipTiming *clip;
  BoundAnimationData *bound;
  float speed;
  float weight;
  unsigned __int64 state;
  float TimeAt(float afTime) const {
    return speed > 0 ? speed * afTime + clip->offset
                     : speed * afTime + bound->duration - clip->offset;
  }
};

// src: PC_PDB_2019 0x140800dc0
void GetTranslationFromClipData(const BSScrapArray<UtilsClipData> &arClipData,
                                float afTime, NiPoint3 &arOut) {
  arOut = NiPoint3_ZERO;
  for (unsigned i = 0; i < arClipData.size; ++i) {
    if (arClipData.data[i].bound && arClipData.data[i].clip) {
      NiPoint3 niptempTranslation = NiPoint3_ZERO;
      arClipData.data[i].bound->GetTranslationAtTime(
          arClipData.data[i].TimeAt(afTime), niptempTranslation);
      if (arClipData.data[i].speed < 0)
        niptempTranslation -= arClipData.data[i].bound->Translations.last();
      niptempTranslation *= arClipData.data[i].weight;
      float fX = niptempTranslation.x;
      if (arClipData.data[i].clip->mirror)
        fX = -fX;
      arOut.x += fX;
      arOut.y += niptempTranslation.y;
      arOut.z += niptempTranslation.z;
    }
  }
}
} // namespace AnimationSystemUtils
}   // namespace ns_AnimationSystemUtils_GetTranslationFromClipData

// @f4 0x140800fc0  shared/animation/AnimationSystemUtils.cpp:648
namespace ns_AnimationSystemUtils_GetVelocityFromClipData {
struct NiPoint3 {
    float x, y, z;
    NiPoint3() {}
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
    NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
    NiPoint3& operator=(const NiPoint3& p) {
        x = p.x; y = p.y; z = p.z; return *this;
    }
    NiPoint3 operator-(const NiPoint3& p) const {
        return NiPoint3(x - p.x, y - p.y, z - p.z);
    }
    NiPoint3 operator*(float weight) const {
        return NiPoint3(x * weight, y * weight, z * weight);
    }
};
extern const NiPoint3 NiPoint3_ZERO;
struct MotionSamples {
    unsigned __int64 taggedData;
    unsigned count;
};
struct MotionTrack {
    void* type;
    MotionSamples samples;
    char trackState[0x18];
    float duration;
};
struct MotionClip {
    char playback[12];
    float offset;
    bool loop, mirror;
};
struct MotionContribution {
    MotionClip* clip;
    MotionTrack* track;
    float rate, weight;
    unsigned __int64 state;
};
struct MotionBlend {
    void* type;
    MotionContribution* entries;
    unsigned capacity, allocatorState, count;
};
extern void BoundAnimationData_GetTranslationAtTime(MotionTrack*, float, NiPoint3&);
extern float AnimationSystemUtils_GetAnimationEndTime(const MotionBlend*);
inline float sampleTime(const MotionContribution& entry, float time) {
    return entry.rate > 0 ? entry.rate * time + entry.clip->offset
                          : entry.rate * time + entry.track->duration - entry.clip->offset;
}
void AnimationSystemUtils_GetVelocityFromClipData(const MotionBlend* arClipDataC, float afTime, NiPoint3& arOut) {
    arOut = NiPoint3_ZERO;
    const float sampleInterval = 0.03333f;
    float duration = AnimationSystemUtils_GetAnimationEndTime(arClipDataC);
    if (duration >= sampleInterval) {
        if (afTime > duration)
            afTime = duration;
        else if (!(afTime >= sampleInterval))
            afTime = sampleInterval;
        float previousTime = afTime - sampleInterval;
        for (unsigned i = 0; i < arClipDataC->count; ++i) {
            if (arClipDataC->entries[i].track && arClipDataC->entries[i].clip) {
                NiPoint3 transBefore = NiPoint3_ZERO;
                NiPoint3 transAfter = NiPoint3_ZERO;
                BoundAnimationData_GetTranslationAtTime(arClipDataC->entries[i].track, sampleTime(arClipDataC->entries[i], previousTime), transBefore);
                BoundAnimationData_GetTranslationAtTime(arClipDataC->entries[i].track, sampleTime(arClipDataC->entries[i], afTime), transAfter);
                arOut = (transAfter - transBefore) * (1.0f / sampleInterval);
            }
        }
    }
}
}   // namespace ns_AnimationSystemUtils_GetVelocityFromClipData

// @f4 0x1408011d0  shared/animation/AnimationSystemUtils.cpp:676
namespace ns_AnimationSystemUtils_GetRotSpeedFromClipData {
extern "C" {
extern float real_3d08850a;
extern unsigned NiQuaternion_IDENTITY;
extern unsigned NiQuaternion_IDENTITY_m_fX;
extern unsigned NiQuaternion_IDENTITY_m_fY;
extern unsigned NiQuaternion_IDENTITY_m_fZ;
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
}

struct NiQuaternion {  // src: PDB 1.10.155
    float m_fW;
    float m_fX;
    float m_fY;
    float m_fZ;
};


struct AnimationData {  // src: PDB 1.10.155
    char pad0[0xC];
    float startTime;
};

struct BoundAnimationData {  // src: PDB 1.10.155
    char pad0[0x30];
    float duration;
};

struct UtilsClipData {  // src: PDB 1.10.155
    AnimationData* spAnimation;
    BoundAnimationData* pBound;
    float speed;
    char pad1[0x0C];
};

struct ClipDataArray {  // src: PDB 1.10.155
    char pad0[8];
    UtilsClipData* pBuffer;
    char pad1[8];
    uint32_t size;
};

extern "C" {
extern float AnimationSystemUtils_GetAnimationEndTime(const ClipDataArray* clip);
extern void BoundAnimationData_GetRotationAtTime(BoundAnimationData* bound, float time, NiQuaternion* out);
extern NiQuaternion* NiQuaternion_UnitInverse(NiQuaternion* result, const NiQuaternion* quat);
extern NiQuaternion* NiQuaternion_operator_mul_assign(NiQuaternion* self, const NiQuaternion* other);
extern void NiQuaternion_ToRotation(const NiQuaternion* quat, NiMatrix3* out);
extern void NiMatrix3_ToEulerAnglesZXY(const NiMatrix3* matrix, float* fz, float* fx, float* fy);
}

namespace AnimationSystemUtils {  // src: PDB 1.10.155

// Returns the rotational speed derived from the clip data at the given time.
void GetRotSpeedFromClipData(const ClipDataArray* arClipDataC, float afTime, NiPoint3* arOut)
{
    arOut->x = NiPoint3_ZERO;
    arOut->y = NiPoint3_ZERO_y;
    arOut->z = NiPoint3_ZERO_z;

    const float endTime = AnimationSystemUtils_GetAnimationEndTime(arClipDataC);
    if (endTime >= real_3d08850a) {
        if (afTime > endTime)
            afTime = endTime;
        else if (!(afTime >= real_3d08850a))
            afTime = real_3d08850a;

        const float elapsed = afTime - real_3d08850a;

        for (uint32_t i = 0; i < arClipDataC->size; ++i) {
            uint64_t slot = 32ULL * i;
            BoundAnimationData* pBound = *(BoundAnimationData**)((uint8_t*)arClipDataC->pBuffer + slot + 8);
            if (pBound == nullptr || *(uint64_t*)((uint8_t*)arClipDataC->pBuffer + slot) == 0)
                continue;

            NiQuaternion quatBefore;
            memcpy(&quatBefore.m_fW, &NiQuaternion_IDENTITY, 4);
            NiQuaternion quatAfter;
            memcpy(&quatAfter, &NiQuaternion_IDENTITY, sizeof(quatAfter));
            memcpy(&quatBefore.m_fX, &NiQuaternion_IDENTITY_m_fX, 4);
            memcpy(&quatBefore.m_fY, &NiQuaternion_IDENTITY_m_fY, 4);
            memcpy(&quatBefore.m_fZ, &NiQuaternion_IDENTITY_m_fZ, 4);

            const float speed = *(const float*)((uint8_t*)arClipDataC->pBuffer + slot + 0x10);
            AnimationData* spAnimation = *(AnimationData**)((uint8_t*)arClipDataC->pBuffer + slot);
            float beforeTime = speed;
            if (speed > 0.0f)
                beforeTime = beforeTime * elapsed + spAnimation->startTime;
            else
                beforeTime = (beforeTime * elapsed + pBound->duration) - spAnimation->startTime;
            BoundAnimationData_GetRotationAtTime(pBound, beforeTime, &quatBefore);

            uint8_t* pBufferAfter = (uint8_t*)arClipDataC->pBuffer;
            const float speedAfter = *(const float*)&pBufferAfter[slot + 0x10];
            float afterTime = speedAfter;
            if (speedAfter > 0.0f)
                afterTime = afterTime * afTime + (*(AnimationData**)&pBufferAfter[slot])->startTime;
            else
                afterTime = (afterTime * afTime + (*(BoundAnimationData**)&pBufferAfter[slot + 8])->duration) - (*(AnimationData**)&pBufferAfter[slot])->startTime;
            BoundAnimationData_GetRotationAtTime(*(BoundAnimationData**)&pBufferAfter[slot + 8], afterTime, &quatAfter);

            NiQuaternion result;
            NiQuaternion* inverse = NiQuaternion_UnitInverse(&result, &quatBefore);

            NiQuaternion combined = quatAfter;
            NiQuaternion* rotated = NiQuaternion_operator_mul_assign(&combined, inverse);

            NiQuaternion quatDiff;
            memcpy(&quatDiff.m_fW, &rotated->m_fW, 4);
            memcpy(&quatDiff.m_fX, &rotated->m_fX, 4);
            const unsigned quatY = *(const unsigned*)&rotated->m_fY;
            const unsigned quatZ = *(const unsigned*)&rotated->m_fZ;
            *(unsigned*)&quatDiff.m_fZ = quatZ;
            *(unsigned*)&quatDiff.m_fY = quatY;

            NiMatrix3 trans;
            NiQuaternion_ToRotation(&quatDiff, &trans);

            float fx = 0.0f;
            float fy = 0.0f;
            float fz = 0.0f;
            NiMatrix3_ToEulerAnglesZXY(&trans, &fz, &fx, &fy);

            NiPoint3 rotationSpeed;
            rotationSpeed.x = fx * 30.003f;
            rotationSpeed.y = fy * 30.003f;
            rotationSpeed.z = fz * 30.003f;
            *arOut = rotationSpeed;
        }
    }
}

}  // namespace AnimationSystemUtils
}   // namespace ns_AnimationSystemUtils_GetRotSpeedFromClipData

// @f4 0x140801950  shared/animation/AnimationSystemUtils.cpp:303
namespace ns_AnimationSystemUtils_CreateAnimationClipInfoFromStoredData {
uint64_t AnimationClipDataSingleton_GetClipInformation_2(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t BSTArray_Add_AnimationSystemUtils(uint64_t, uint64_t, uint64_t);

extern uint64_t BSTSingletonSDMBase_pinstanceS_AnimationClipDataSingleton;

uint8_t AnimationSystemUtils_CreateAnimationClipInfoFromStoredData(uint64_t arIdentifier, uint64_t arClipGeneratorName, uint64_t arAnimationName, uint64_t arClipData)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 clipData;
    const uint64_t value1 = BSTSingletonSDMBase_pinstanceS_AnimationClipDataSingleton;
    clipData.value1 = static_cast<uint64_t>(0);
    clipData.value2 = static_cast<uint64_t>(0);
    const uint64_t callResult1 = AnimationClipDataSingleton_GetClipInformation_2(value1, arIdentifier, arClipGeneratorName, arAnimationName, reinterpret_cast<uintptr_t>(&clipData));
    if (!(static_cast<uint8_t>(callResult1) == 0)) {
        const uint64_t value22 = clipData.value2;
        const uint64_t value12 = clipData.value1;
        BSTArray_Add_AnimationSystemUtils(arClipData, value12, value22);
        return 1;
    }
    return 0;
}
}   // namespace ns_AnimationSystemUtils_CreateAnimationClipInfoFromStoredData

// @f4 0x1408019b0  shared/animation/AnimationSystemUtils.cpp:1593
namespace ns_AnimationSystemUtils_GetAnimationEndpoint_NiQuaternion {
// A three component vector scaled in place.  src: reasoned name
struct Vec3 {
    float x;  // 0x00
    float y;  // 0x04
    float z;  // 0x08
};

// The object the measurement is taken from.  src: reasoned name
struct MeasuredObject {
    unsigned char unknown00[0x18];
};

extern "C" float AnimationSystemUtils_GetAnimationEndTime(MeasuredObject* obj);
extern "C" bool AnimationSystemUtils_SumAnimationDataToTime(MeasuredObject* obj, float measured, Vec3* vector,
                              void* context);

// Measures the object, stores the result and scales the vector when the measurement
// succeeds.  src: reasoned name
bool ScaleByMeasurement(float afScale, MeasuredObject* arClipData, Vec3* arEndPoint, void* arEndRotation,
                        float* arfEndTime)
{
    float measured = AnimationSystemUtils_GetAnimationEndTime(arClipData);
    *arfEndTime = measured;
    if (AnimationSystemUtils_SumAnimationDataToTime(arClipData, measured, arEndPoint, arEndRotation)) {
        arEndPoint->x *= afScale;
        arEndPoint->y *= afScale;
        arEndPoint->z *= afScale;
        return true;
    }
    return false;
}
}   // namespace ns_AnimationSystemUtils_GetAnimationEndpoint_NiQuaternion

// @f4 0x140801a40  shared/animation/AnimationSystemUtils.cpp:1618
namespace ns_AnimationSystemUtils_GetAnimationEndpoint {
static const float sampleInterval = 0.03333f;
struct NiPoint3 {
  float x, y, z;
  void operator*=(float factor) {
    x *= factor;
    y *= factor;
    z *= factor;
  }
  void operator-=(const NiPoint3 &other) {
    x -= other.x;
    y -= other.y;
    z -= other.z;
  }
};
struct NiPoint4 {
  float x, y, z, w;
  void Set(float newX, float newY, float newZ, float newW) {
    x = newX;
    y = newY;
    z = newZ;
    w = newW;
  }
  NiPoint4 &operator=(const NiPoint4 &other) {
    Set(other.x, other.y, other.z, other.w);
    return *this;
  }
};
struct __declspec(align(16)) NiMatrix3 {
  NiPoint4 row[3];
  NiMatrix3 &operator=(const NiMatrix3 &other) {
    for (int i = 0; i < 3; ++i) {
      const NiPoint4 &source = other.row[i];
      row[i] = source;
    }
    return *this;
  }
  NiMatrix3 TransposeTimes(const NiMatrix3 &) const;
  bool NiMatrix3_ToEulerAnglesZXY(float &, float &, float &) const;
  void angles(NiPoint3 &result) const {
    NiMatrix3_ToEulerAnglesZXY(result.z, result.x, result.y);
  }
};
struct NiQuaternion {
  float w, x, y, z;
  void NiQuaternion_ToRotation(NiMatrix3 &) const;
};
struct Movement;
extern float AnimationSystemUtils_GetAnimationEndTime(Movement *);
extern bool AnimationSystemUtils_SumAnimationDataToTime(Movement *, float, NiPoint3 &, NiQuaternion &);
bool AnimationSystemUtils_GetAnimationEndpoint(float afScale, Movement *arClipData, NiPoint3 &arEndPoint,
                   NiPoint3 &arEndRotation, float &arfEndTime,
                   NiPoint3 &arStartVelocity, NiPoint3 &arEndVelocity,
                   NiPoint3 &arStartRotationSpeed, NiPoint3 &arEndRotationSpeed) {
  NiQuaternion rotation;
  arfEndTime = AnimationSystemUtils_GetAnimationEndTime(arClipData);
  bool sampled = AnimationSystemUtils_SumAnimationDataToTime(arClipData, arfEndTime, arEndPoint, rotation);
  if (sampled) {
    arEndPoint *= afScale;
    NiMatrix3 endRotMat;
    rotation.NiQuaternion_ToRotation(endRotMat);
    endRotMat.angles(arEndRotation);
    sampled = AnimationSystemUtils_SumAnimationDataToTime(arClipData, arfEndTime - sampleInterval, arEndVelocity,
                            rotation);
    if (sampled) {
      arEndVelocity *= afScale;
      arEndVelocity -= arEndPoint;
      arEndVelocity *= -1.0f / sampleInterval;
      NiMatrix3 endRotVelMat;
      rotation.NiQuaternion_ToRotation(endRotVelMat);
      endRotVelMat = endRotVelMat.TransposeTimes(endRotMat);
      endRotVelMat.angles(arEndRotationSpeed);
      arEndRotationSpeed *= 1.0f / sampleInterval;
      sampled =
          AnimationSystemUtils_SumAnimationDataToTime(arClipData, sampleInterval, arStartVelocity, rotation);
      if (sampled) {
        arStartVelocity *= afScale;
        arStartVelocity *= 1.0f / sampleInterval;
        NiMatrix3 startRotVelMat;
        rotation.NiQuaternion_ToRotation(startRotVelMat);
        startRotVelMat.angles(arStartRotationSpeed);
        arStartRotationSpeed *= 1.0f / sampleInterval;
      }
    }
  }
  return sampled;
}
}   // namespace ns_AnimationSystemUtils_GetAnimationEndpoint

// @f4 0x140802090  shared/animation/AnimationSystemUtils.cpp:883
namespace ns_AnimationSystemUtils_GetContourInformation {
class IAnimationGraphManagerHolder
{
public:
    void** vtable;
};


struct ContourQueryParams
{
    bool* result;
    SubgraphIdentifier* identifier;
    BSFixedString* contourName;
};

struct VisithkbGraphFunctor
{
    ContourQueryParams* params;
    BSFixedString contourName;
    SubgraphIdentifier identifier;
};

struct RefCountedGraph
{
    void** vtable;
    long refCount;
};

typedef bool (*GetGraphFn)(IAnimationGraphManagerHolder* holder, BSAnimationGraphManager** manager);

void SubgraphIdentifier_ctor_BSSubGraphDataTypes(SubgraphIdentifier* identifier);
void BSFixedString_ctor(BSFixedString* str);
void BSFixedString_dtor(BSFixedString* str);
void BSAnimationGraphManager_VisitActiveGraph_lambda_a3494641(BSAnimationGraphManager* manager, VisithkbGraphFunctor* visitor);

class AnimationSystemUtils
{
public:
    static bool GetContourInformation(IAnimationGraphManagerHolder const& arHolderC,
                                      SubgraphIdentifier& arIdentifier,
                                      BSFixedString& arContourName);
};

// src: PC_PDB_2019 0x140802090
bool AnimationSystemUtils::GetContourInformation(IAnimationGraphManagerHolder const& arHolderC,
                                                 SubgraphIdentifier& arIdentifier,
                                                 BSFixedString& arContourName)
{
    bool bvalidContour = false;
    BSAnimationGraphManager* spmanager = 0;

    if (reinterpret_cast<GetGraphFn>(arHolderC.vtable[4])(const_cast<IAnimationGraphManagerHolder*>(&arHolderC), &spmanager))
    {
        VisithkbGraphFunctor myhkbVisitor;
        ContourQueryParams graphContourQuery;

        SubgraphIdentifier_ctor_BSSubGraphDataTypes(&myhkbVisitor.identifier);
        BSFixedString_ctor(&myhkbVisitor.contourName);
        graphContourQuery.result = &bvalidContour;
        graphContourQuery.identifier = &arIdentifier;
        graphContourQuery.contourName = &arContourName;
        myhkbVisitor.params = &graphContourQuery;
        BSAnimationGraphManager_VisitActiveGraph_lambda_a3494641(spmanager, &myhkbVisitor);
        BSFixedString_dtor(&myhkbVisitor.contourName);
    }

    RefCountedGraph* object = reinterpret_cast<RefCountedGraph*>(spmanager);
    bool result = bvalidContour;
    if (object && _InterlockedDecrement(&object->refCount) == 0)
        reinterpret_cast<void (*)(RefCountedGraph*, int)>(object->vtable[0])(object, 1);

    return result;
}
}   // namespace ns_AnimationSystemUtils_GetContourInformation

// @f4 0x140802260  shared/animation/AnimationSystemUtils.cpp:917
// A point in the lookup result.  src: reasoned name
struct Point {
    float x, y, z;
};

// The lookup result: a large record ending in a point at +0x108.
// src: reasoned name
struct LookupInfo {
    uint8_t pad000[0x108];
    Point   point;   // +0x108
};

// The asset lookup and the extension setter.  src: reasoned name
extern "C" bool FilePathUtilities_SplitExt(void* path, void* name, LookupInfo* out);
extern "C" void BSStringT_char_260_FixedLengthMemoryManagementPol_operator_add_assign(void* name, const char* extension);

// Finds the .hkx beside the requested asset.  src: reasoned name
bool AnimationSystemUtils_GetProjectFromModel(void* path, void* name)
{
    LookupInfo info;
    memset(&info.point, 0, sizeof(info.point));

    if (FilePathUtilities_SplitExt(path, name, &info))
    {
        BSStringT_char_260_FixedLengthMemoryManagementPol_operator_add_assign(name, ".hkx");
        return true;
    }

    return false;
}

// @f4 0x1408025e0  shared/animation/AnimationSystemUtils.cpp:991
namespace ns_AnimationSystemUtils_ActivateGamebryoSequence {
void* NiControllerManager_GetSequenceByName(void*, void*);
void* NiControllerManager_GetNiControllerManager();
uint8_t NiControllerSequence_Activate(void*, int, bool, float, float, int64_t, uint8_t);

bool AnimationSystemUtils_ActivateGamebryoSequence(void*, void* arSequenceNameC)
{
    void* result = NiControllerManager_GetNiControllerManager();
    if (result != 0) {
        void* result2 = NiControllerManager_GetSequenceByName(result, arSequenceNameC);
        if (result2 != 0) {
            if (NiControllerSequence_Activate(result2, 0, true, 1.0f, 0.0f, 0, 0) != 0) {
                return true;
            }
        }
    }
    return false;
}
}   // namespace ns_AnimationSystemUtils_ActivateGamebryoSequence

// @f4 0x140802650  shared/animation/AnimationSystemUtils.cpp:1000
namespace ns_AnimationSystemUtils_DoesControllerManagerHaveActiveSequences {
// An entry of the searched array.  src: reasoned name
struct Entry {
    unsigned char pad00[0x68];  // 0x00
    uint32_t field68;           // 0x68
};

// The object holding the array of entries.  src: reasoned name
struct EntryHolder {
    unsigned char pad00[0x50];  // 0x50
    Entry** entries;            // 0x50
    unsigned char pad58[2];     // 0x58
    uint16_t count;             // 0x5a
};

extern "C" EntryHolder* NiControllerManager_GetNiControllerManager(void* arg);

// Checks whether any entry carries the wanted value.  src: reasoned name
bool AnimationSystemUtils_DoesControllerManagerHaveActiveSequences(void* ar3D)
{
    bool found = false;
    EntryHolder* holder = NiControllerManager_GetNiControllerManager(ar3D);
    if (holder != 0) {
        uint32_t count = holder->count;
        for (uint32_t i = 0; i < count && !found; ++i) {
            Entry* entry = holder->entries[i];
            found = entry != 0 && entry->field68 == 1;
        }
    }
    return found;
}
}   // namespace ns_AnimationSystemUtils_DoesControllerManagerHaveActiveSequences

// @f4 0x1408026b0  shared/animation/AnimationSystemUtils.cpp:1553
class VisitedItem6B0;
void BShkbAnimationGraph_SyncFromTargetImpl(VisitedItem6B0* item);  // visits the item

// src: reasoned name. A functor that remembers whether it visited anything.
struct VisitedAny6B0 {
    bool visited;  // 00
};

// src: reasoned name (one instance of a functor template). Visits the item when there is one and notes it;
// asks to continue.
uint32_t AnimationSystemUtils_SyncFromTargetFunctor_operator_call(VisitedAny6B0* functor, VisitedItem6B0* const* item)
{
    if (*item) {
        BShkbAnimationGraph_SyncFromTargetImpl(*item);
        functor->visited = true;
    }
    return 1;
}

// @f4 0x1408026e0  shared/animation/AnimationSystemUtils.cpp:1566
// src: reasoned name. An owner with a member at +0x1c8 that callers take the address of.
struct MemberOwner1C8 {
    char unk000[0x1c8];
    char member[8];  // 1C8
};

// src: reasoned name (one instance of a getter template). Hands out the address of the member at +0x1c8; returns
// whether that address is null.
uint32_t AnimationSystemUtils_GetAnimCharacterFunctor_operator_call(char** result, MemberOwner1C8* owner)
{
    char* member = owner->member;
    *result = member;
    return member == 0;
}

// @f4 0x140802700  shared/animation/AnimationSystemUtils.cpp:1573
class TestedItem700;
bool BShkbAnimationGraph_GetStateImpl(TestedItem700* item, void* argument);  // the test

// src: reasoned name. A functor holding the argument and the last answer.
struct TestFunctor700 {
    void* argument;  // 00
    bool result;     // 08
};

// src: reasoned name (one instance of a functor template). Tests the item with the stored argument when there is
// one and keeps the answer.
void AnimationSystemUtils_GetMotionStateFunctor_operator_call(TestFunctor700* functor, TestedItem700* const* item)
{
    if (*item) {
        functor->result = BShkbAnimationGraph_GetStateImpl(*item, functor->argument);
    }
}

// @f4 0x140802730  shared/animation/AnimationSystemUtils.cpp:1580
namespace ns_AnimationSystemUtils_GetNameFunctor_operator_call {
class NamedObject;


const BSFixedString* BShkbAnimationGraph_GetProjectNameImpl(NamedObject* object);  // the object's name
void BSFixedString_operator_assign(BSFixedString* string, const BSFixedString* other);  // BSFixedString's assignment

// src: reasoned name (one instance of a functor template). Copies the held object's name into the target string.
void AnimationSystemUtils_GetNameFunctor_operator_call(BSFixedString** target, NamedObject** aspGraph)
{
    if (*aspGraph) {
        BSFixedString_operator_assign(*target, BShkbAnimationGraph_GetProjectNameImpl(*aspGraph));
    }
}
}   // namespace ns_AnimationSystemUtils_GetNameFunctor_operator_call

// @f4 0x1408029f0  shared/animation/AnimationSystemUtils.cpp:1207
namespace ns_AnimationSystemUtils_RetrieveBehaviorGraphDataFrom3D {

void BSFixedString_operator_assign(BSFixedString* string, const BSFixedString* other);  // BSFixedString's assignment

// src: reasoned name. What the lookup finds: its name at +0x18.
struct NamedLookupEntry {
    char unk00[0x18];
    BSFixedString name;  // 18
};

extern LookupKey BSBehaviorGraphExtraData_TagS;  // the key looked up

class NameTable;
NamedLookupEntry* NiObjectNET_GetExtraData(NameTable* table, LookupKey* key);  // finds the entry for the key

// src: reasoned name (the second parameter is unused). Copies the name found for the key into the result; false when
// there is none.
bool AnimationSystemUtils_RetrieveBehaviorGraphDataFrom3D(NameTable* ar3D, void* apModelName, BSFixedString& arGraphPath)
{
    NamedLookupEntry* entry = NiObjectNET_GetExtraData(ar3D, &BSBehaviorGraphExtraData_TagS);
    if (entry) {
        BSFixedString_operator_assign(&arGraphPath, &entry->name);
        return true;
    }
    return false;
}
}   // namespace ns_AnimationSystemUtils_RetrieveBehaviorGraphDataFrom3D

// @f4 0x140802ab0  shared/animation/AnimationSystemUtils.cpp:1265
namespace ns_AnimationSystemUtils_QMotionDrivenEvent {

BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);  // BSFixedString's constructor from text
void BSFixedString_ctor_2(BSFixedString* string, const BSFixedString* other);  // BSFixedString's copy constructor
void BSFixedString_ctor(BSFixedString* string);                                  // BSFixedString's default constructor
void BSFixedString_dtor(BSFixedString* string);                                  // BSFixedString's destructor
int atexit_atonexit(void (*function)());  // atexit
void atexit_AnimationSystemUtils_QMotionDrivenEvent_motionDrivenEventSC();  // destroys the static entry at exit

// src: reasoned name. A named entry built once: a value, its name and a second name.
struct BSAnimationGraphEvent {
    void* uiHolderIDC;                // 00
    BSFixedString TagC;    // 08
    BSFixedString PayloadC;  // 10
};

extern BSAnimationGraphEvent motionDrivenEventSC;  // the entry
extern uint32_t S11_AnimationSystemUtils;          // its construction guard (bit 0)

// src: reasoned name (a function-local static, written out with its guard). Builds the "StartMotionDriven" entry
// on the first call, arranges for its destruction at exit, and returns it.
BSAnimationGraphEvent* AnimationSystemUtils_QMotionDrivenEvent()
{
    if (!(S11_AnimationSystemUtils & 1)) {
        S11_AnimationSystemUtils |= 1;
        BSFixedString name;
        const BSFixedString* built = BSFixedString_ctor_char(&name, "StartMotionDriven");
        motionDrivenEventSC.uiHolderIDC = 0;
        BSFixedString_ctor_2(&motionDrivenEventSC.TagC, built);
        BSFixedString_ctor(&motionDrivenEventSC.PayloadC);
        BSFixedString_dtor(&name);
        atexit_atonexit(atexit_AnimationSystemUtils_QMotionDrivenEvent_motionDrivenEventSC);
    }
    return &motionDrivenEventSC;
}
}   // namespace ns_AnimationSystemUtils_QMotionDrivenEvent

// @f4 0x140802b30  shared/animation/AnimationSystemUtils.cpp:1272
namespace ns_AnimationSystemUtils_QAnimationDrivenEvent {

BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);  // BSFixedString's constructor from text
void BSFixedString_ctor_2(BSFixedString* string, const BSFixedString* other);  // BSFixedString's copy constructor
void BSFixedString_ctor(BSFixedString* string);                                  // BSFixedString's default constructor
void BSFixedString_dtor(BSFixedString* string);                                  // BSFixedString's destructor
int atexit_atonexit(void (*function)());  // atexit
void atexit_AnimationSystemUtils_QAnimationDrivenEvent_animationDrivenEventSC();  // destroys the static entry at exit

// src: reasoned name. A named entry built once: a value, its name and a second name.
struct BSAnimationGraphEvent {
    void* uiHolderIDC;                // 00
    BSFixedString TagC;    // 08
    BSFixedString PayloadC;  // 10
};

extern BSAnimationGraphEvent animationDrivenEventSC;  // the entry
extern uint32_t S12_AnimationSystemUtils;          // its construction guard (bit 0)

// src: reasoned name (a function-local static, written out with its guard). Builds the "StartAnimationDriven" entry
// on the first call, arranges for its destruction at exit, and returns it.
BSAnimationGraphEvent* AnimationSystemUtils_QAnimationDrivenEvent()
{
    if (!(S12_AnimationSystemUtils & 1)) {
        S12_AnimationSystemUtils |= 1;
        BSFixedString name;
        const BSFixedString* built = BSFixedString_ctor_char(&name, "StartAnimationDriven");
        animationDrivenEventSC.uiHolderIDC = 0;
        BSFixedString_ctor_2(&animationDrivenEventSC.TagC, built);
        BSFixedString_ctor(&animationDrivenEventSC.PayloadC);
        BSFixedString_dtor(&name);
        atexit_atonexit(atexit_AnimationSystemUtils_QAnimationDrivenEvent_animationDrivenEventSC);
    }
    return &animationDrivenEventSC;
}
}   // namespace ns_AnimationSystemUtils_QAnimationDrivenEvent

// @f4 0x140802bb0  shared/animation/AnimationSystemUtils.cpp:1279
namespace ns_AnimationSystemUtils_QAllowRotationEvent {

BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);  // BSFixedString's constructor from text
void BSFixedString_ctor_2(BSFixedString* string, const BSFixedString* other);  // BSFixedString's copy constructor
void BSFixedString_ctor(BSFixedString* string);                                  // BSFixedString's default constructor
void BSFixedString_dtor(BSFixedString* string);                                  // BSFixedString's destructor
int atexit_atonexit(void (*function)());  // atexit
void atexit_AnimationSystemUtils_QAllowRotationEvent_allowRotationEventSC();  // destroys the static entry at exit

// src: reasoned name. A named entry built once: a value, its name and a second name.
struct BSAnimationGraphEvent {
    void* uiHolderIDC;                // 00
    BSFixedString TagC;    // 08
    BSFixedString PayloadC;  // 10
};

extern BSAnimationGraphEvent allowRotationEventSC;  // the entry
extern uint32_t S13_AnimationSystemUtils;          // its construction guard (bit 0)

// src: reasoned name (a function-local static, written out with its guard). Builds the "StartAllowRotation" entry
// on the first call, arranges for its destruction at exit, and returns it.
BSAnimationGraphEvent* AnimationSystemUtils_QAllowRotationEvent()
{
    if (!(S13_AnimationSystemUtils & 1)) {
        S13_AnimationSystemUtils |= 1;
        BSFixedString name;
        const BSFixedString* built = BSFixedString_ctor_char(&name, "StartAllowRotation");
        allowRotationEventSC.uiHolderIDC = 0;
        BSFixedString_ctor_2(&allowRotationEventSC.TagC, built);
        BSFixedString_ctor(&allowRotationEventSC.PayloadC);
        BSFixedString_dtor(&name);
        atexit_atonexit(atexit_AnimationSystemUtils_QAllowRotationEvent_allowRotationEventSC);
    }
    return &allowRotationEventSC;
}
}   // namespace ns_AnimationSystemUtils_QAllowRotationEvent

// @f4 0x140802c30  shared/animation/AnimationSystemUtils.cpp:1286
namespace ns_AnimationSystemUtils_GetDefaultObjectForActionInitializeToBaseState {
// src: modding community (TESForm: form type byte at +0x1a; type 6 is BGSAction)
class TESForm {
public:
    char unk00[0x1a];
    uint8_t formType;  // 1a
};


extern TESForm* ActionInitializeToBaseStateDO_SC_pForm;  // a cached form

// src: reasoned name (one instance of the cached-form cast). Returns the cached form when it is an action (form
// type 6), else null.
TESForm* AnimationSystemUtils_GetDefaultObjectForActionInitializeToBaseState()
{
    TESForm* form = ActionInitializeToBaseStateDO_SC_pForm;
    return form && form->formType == 6 ? form : 0;
}
}   // namespace ns_AnimationSystemUtils_GetDefaultObjectForActionInitializeToBaseState

// @f4 0x140802c50  shared/animation/AnimationSystemUtils.cpp:1292
namespace ns_AnimationSystemUtils_GetDefaultObjectForActionInstantInitializeToBaseState {
// src: modding community (TESForm: form type byte at +0x1a; type 6 is BGSAction)
class TESForm {
public:
    char unk00[0x1a];
    uint8_t formType;  // 1a
};


extern TESForm* ActionInstantInitializeToBaseStateDO_SC_pForm;  // a cached form

// src: reasoned name (one instance of the cached-form cast). Returns the cached form when it is an action (form
// type 6), else null.
TESForm* AnimationSystemUtils_GetDefaultObjectForActionInstantInitializeToBaseState()
{
    TESForm* form = ActionInstantInitializeToBaseStateDO_SC_pForm;
    return form && form->formType == 6 ? form : 0;
}
}   // namespace ns_AnimationSystemUtils_GetDefaultObjectForActionInstantInitializeToBaseState

// @f4 0x140802c70  shared/animation/AnimationSystemUtils.cpp:1298
namespace ns_AnimationSystemUtils_GetDefaultObjectForActionInstantAttackReset {
// src: modding community (TESForm: form type byte at +0x1a; type 6 is BGSAction)
class TESForm {
public:
    char unk00[0x1a];
    uint8_t formType;  // 1a
};


extern TESForm* ActionInstantAttackReset_DO_pForm;  // a cached form

// src: reasoned name (one instance of the cached-form cast). Returns the cached form when it is an action (form
// type 6), else null.
TESForm* AnimationSystemUtils_GetDefaultObjectForActionInstantAttackReset()
{
    TESForm* form = ActionInstantAttackReset_DO_pForm;
    return form && form->formType == 6 ? form : 0;
}
}   // namespace ns_AnimationSystemUtils_GetDefaultObjectForActionInstantAttackReset

// @f4 0x140802c90  shared/animation/AnimationSystemUtils.cpp:1304
namespace ns_AnimationSystemUtils_GetDefaultObjectForActionIdleFlavor {
// src: modding community (TESForm: form type byte at +0x1a; type 6 is BGSAction)
class TESForm {
public:
    char unk00[0x1a];
    uint8_t formType;  // 1a
};


extern TESForm* ActionIdleFlavorDO_SC_pForm;  // a cached form

// src: reasoned name (one instance of the cached-form cast). Returns the cached form when it is an action (form
// type 6), else null.
TESForm* AnimationSystemUtils_GetDefaultObjectForActionIdleFlavor()
{
    TESForm* form = ActionIdleFlavorDO_SC_pForm;
    return form && form->formType == 6 ? form : 0;
}
}   // namespace ns_AnimationSystemUtils_GetDefaultObjectForActionIdleFlavor

// @f4 0x140802cb0  shared/animation/AnimationSystemUtils.cpp:1310
namespace ns_AnimationSystemUtils_GetDefaultObjectForActionChangeAnimArchetype {
// src: modding community (TESForm: form type byte at +0x1a; type 6 is BGSAction)
class TESForm {
public:
    char unk00[0x1a];
    uint8_t formType;  // 1a
};


extern TESForm* ActionChangeAnimArchetypeDO_SC_pForm;  // a cached form

// src: reasoned name (one instance of the cached-form cast). Returns the cached form when it is an action (form
// type 6), else null.
TESForm* AnimationSystemUtils_GetDefaultObjectForActionChangeAnimArchetype()
{
    TESForm* form = ActionChangeAnimArchetypeDO_SC_pForm;
    return form && form->formType == 6 ? form : 0;
}
}   // namespace ns_AnimationSystemUtils_GetDefaultObjectForActionChangeAnimArchetype

// @f4 0x140802cd0  shared/animation/AnimationSystemUtils.cpp:1316
namespace ns_AnimationSystemUtils_GetDefaultObjectForActionChangeAnimFlavor {
// src: modding community (TESForm: form type byte at +0x1a; type 6 is BGSAction)
class TESForm {
public:
    char unk00[0x1a];
    uint8_t formType;  // 1a
};


extern TESForm* ActionChangeAnimFlavorDO_SC_pForm;  // a cached form

// src: reasoned name (one instance of the cached-form cast). Returns the cached form when it is an action (form
// type 6), else null.
TESForm* AnimationSystemUtils_GetDefaultObjectForActionChangeAnimFlavor()
{
    TESForm* form = ActionChangeAnimFlavorDO_SC_pForm;
    return form && form->formType == 6 ? form : 0;
}
}   // namespace ns_AnimationSystemUtils_GetDefaultObjectForActionChangeAnimFlavor

// @f4 0x140802cf0  shared/animation/AnimationSystemUtils.cpp:1322
namespace ns_AnimationSystemUtils_GetDefaultObjectForActionEnterDialogueCameraState {
// src: modding community (TESForm: form type byte at +0x1a; type 6 is BGSAction)
class TESForm {
public:
    char unk00[0x1a];
    uint8_t formType;  // 1a
};


extern TESForm* ActionEnterDialogueCameraStateDO_SC_pForm;  // a cached form

// src: reasoned name (one instance of the cached-form cast). Returns the cached form when it is an action (form
// type 6), else null.
TESForm* AnimationSystemUtils_GetDefaultObjectForActionEnterDialogueCameraState()
{
    TESForm* form = ActionEnterDialogueCameraStateDO_SC_pForm;
    return form && form->formType == 6 ? form : 0;
}
}   // namespace ns_AnimationSystemUtils_GetDefaultObjectForActionEnterDialogueCameraState

// @f4 0x140802d10  shared/animation/AnimationSystemUtils.cpp:1328
namespace ns_AnimationSystemUtils_GetDefaultObjectForActionDeferredKill {
// src: modding community (TESForm: form type byte at +0x1a; type 6 is BGSAction)
class TESForm {
public:
    char unk00[0x1a];
    uint8_t formType;  // 1a
};


extern TESForm* ActionDeferredKillDO_SC_pForm;  // a cached form

// src: reasoned name (one instance of the cached-form cast). Returns the cached form when it is an action (form
// type 6), else null.
TESForm* AnimationSystemUtils_GetDefaultObjectForActionDeferredKill()
{
    TESForm* form = ActionDeferredKillDO_SC_pForm;
    return form && form->formType == 6 ? form : 0;
}
}   // namespace ns_AnimationSystemUtils_GetDefaultObjectForActionDeferredKill

// @f4 0x140802d30  shared/animation/AnimationSystemUtils.cpp:1334
namespace ns_AnimationSystemUtils_GetDefaultObjectForUnconsciousStateStart {
// src: modding community (TESForm: form type byte at +0x1a; type 6 is BGSAction)
class TESForm {
public:
    char unk00[0x1a];
    uint8_t formType;  // 1a
};


extern TESForm* ActionUnconsciousStateStartDO_SC_pForm;  // a cached form

// src: reasoned name (one instance of the cached-form cast). Returns the cached form when it is an action (form
// type 6), else null.
TESForm* AnimationSystemUtils_GetDefaultObjectForUnconsciousStateStart()
{
    TESForm* form = ActionUnconsciousStateStartDO_SC_pForm;
    return form && form->formType == 6 ? form : 0;
}
}   // namespace ns_AnimationSystemUtils_GetDefaultObjectForUnconsciousStateStart

// @f4 0x140802d50  shared/animation/AnimationSystemUtils.cpp:1340
namespace ns_AnimationSystemUtils_GetDefaultObjectForUnconsciousStateEnd {
// src: modding community (TESForm: form type byte at +0x1a; type 6 is BGSAction)
class TESForm {
public:
    char unk00[0x1a];
    uint8_t formType;  // 1a
};


extern TESForm* ActionUnconsciousStateEndDO_SC_pForm;  // a cached form

// src: reasoned name (one instance of the cached-form cast). Returns the cached form when it is an action (form
// type 6), else null.
TESForm* AnimationSystemUtils_GetDefaultObjectForUnconsciousStateEnd()
{
    TESForm* form = ActionUnconsciousStateEndDO_SC_pForm;
    return form && form->formType == 6 ? form : 0;
}
}   // namespace ns_AnimationSystemUtils_GetDefaultObjectForUnconsciousStateEnd

// @f4 0x140802d70  shared/animation/AnimationSystemUtils.cpp:1346
namespace ns_AnimationSystemUtils_GetDefaultObjectForActionPerkCannibal {
// src: modding community (TESForm: form type byte at +0x1a; type 6 is BGSAction)
class TESForm {
public:
    char unk00[0x1a];
    uint8_t formType;  // 1a
};


extern TESForm* ActionPerkCannibalDO_SC_pForm;  // a cached form

// src: reasoned name (one instance of the cached-form cast). Returns the cached form when it is an action (form
// type 6), else null.
TESForm* AnimationSystemUtils_GetDefaultObjectForActionPerkCannibal()
{
    TESForm* form = ActionPerkCannibalDO_SC_pForm;
    return form && form->formType == 6 ? form : 0;
}
}   // namespace ns_AnimationSystemUtils_GetDefaultObjectForActionPerkCannibal

// @f4 0x140802d90  shared/animation/AnimationSystemUtils.cpp:1352
namespace ns_AnimationSystemUtils_GetDefaultObjectForActionPerkSandman {
// src: modding community (TESForm: form type byte at +0x1a; type 6 is BGSAction)
class TESForm {
public:
    char unk00[0x1a];
    uint8_t formType;  // 1a
};


extern TESForm* ActionPerkSandmanDO_SC_pForm;  // a cached form

// src: reasoned name (one instance of the cached-form cast). Returns the cached form when it is an action (form
// type 6), else null.
TESForm* AnimationSystemUtils_GetDefaultObjectForActionPerkSandman()
{
    TESForm* form = ActionPerkSandmanDO_SC_pForm;
    return form && form->formType == 6 ? form : 0;
}
}   // namespace ns_AnimationSystemUtils_GetDefaultObjectForActionPerkSandman

// @f4 0x140802db0  shared/animation/AnimationSystemUtils.cpp:1358
namespace ns_AnimationSystemUtils_GetDefaultObjectForActionFlinchStart {
// src: modding community (TESForm: form type byte at +0x1a; type 6 is BGSAction)
class TESForm {
public:
    char unk00[0x1a];
    uint8_t formType;  // 1a
};


extern TESForm* ActionFlinchStartDO_SC_pForm;  // a cached form

// src: reasoned name (one instance of the cached-form cast). Returns the cached form when it is an action (form
// type 6), else null.
TESForm* AnimationSystemUtils_GetDefaultObjectForActionFlinchStart()
{
    TESForm* form = ActionFlinchStartDO_SC_pForm;
    return form && form->formType == 6 ? form : 0;
}
}   // namespace ns_AnimationSystemUtils_GetDefaultObjectForActionFlinchStart

// @f4 0x140802dd0  shared/animation/AnimationSystemUtils.cpp:1363
namespace ns_AnimationSystemUtils_GetDefaultObjectForRobotModCameraSwitch {
// src: modding community (TESForm: form type byte at +0x1a; type 6 is BGSAction)
class TESForm {
public:
    char unk00[0x1a];
    uint8_t formType;  // 1a
};


extern TESForm* RobotModCameraSwitchDO_SC_pForm;  // a cached form

// src: reasoned name (one instance of the cached-form cast). Returns the cached form when it is an action (form
// type 6), else null.
TESForm* AnimationSystemUtils_GetDefaultObjectForRobotModCameraSwitch()
{
    TESForm* form = RobotModCameraSwitchDO_SC_pForm;
    return form && form->formType == 6 ? form : 0;
}
}   // namespace ns_AnimationSystemUtils_GetDefaultObjectForRobotModCameraSwitch

// @f4 0x140802df0  shared/animation/AnimationSystemUtils.cpp:1369
namespace ns_AnimationSystemUtils_GetFemaleToMirrorFrontIdle {
// src: modding community (TESForm: form type byte at +0x1a)
class TESForm {
public:
    char unk00[0x1a];
    uint8_t formType;  // 1a
};

extern TESForm* IdleMaleToFemaleSwitchDO_SC_pForm;  // a cached form

// src: reasoned name (one instance of the cached-form cast). Returns the cached form when its form type is 0x51,
// else null.
TESForm* AnimationSystemUtils_GetFemaleToMirrorFrontIdle()
{
    TESForm* form = IdleMaleToFemaleSwitchDO_SC_pForm;
    return form && form->formType == 0x51 ? form : 0;
}
}   // namespace ns_AnimationSystemUtils_GetFemaleToMirrorFrontIdle

// @f4 0x140802e10  shared/animation/AnimationSystemUtils.cpp:1375
namespace ns_AnimationSystemUtils_GetMaleToMirrorFrontIdle {
// src: modding community (TESForm: form type byte at +0x1a)
class TESForm {
public:
    char unk00[0x1a];
    uint8_t formType;  // 1a
};

extern TESForm* IdleFemaleToMaleSwitchDO_SC_pForm;  // a cached form

// src: reasoned name (one instance of the cached-form cast). Returns the cached form when its form type is 0x51,
// else null.
TESForm* AnimationSystemUtils_GetMaleToMirrorFrontIdle()
{
    TESForm* form = IdleFemaleToMaleSwitchDO_SC_pForm;
    return form && form->formType == 0x51 ? form : 0;
}
}   // namespace ns_AnimationSystemUtils_GetMaleToMirrorFrontIdle

// @f4 0x140802e30  shared/animation/AnimationSystemUtils.cpp:1381
namespace ns_AnimationSystemUtils_GetFemaleFrontBodyMenuIdle {
// src: modding community (TESForm: form type byte at +0x1a)
class TESForm {
public:
    char unk00[0x1a];
    uint8_t formType;  // 1a
};

extern TESForm* IdleFemaleFrontBodyMenuDO_SC_pForm;  // a cached form

// src: reasoned name (one instance of the cached-form cast). Returns the cached form when its form type is 0x51,
// else null.
TESForm* AnimationSystemUtils_GetFemaleFrontBodyMenuIdle()
{
    TESForm* form = IdleFemaleFrontBodyMenuDO_SC_pForm;
    return form && form->formType == 0x51 ? form : 0;
}
}   // namespace ns_AnimationSystemUtils_GetFemaleFrontBodyMenuIdle

// @f4 0x140802e50  shared/animation/AnimationSystemUtils.cpp:1387
namespace ns_AnimationSystemUtils_GetMaleFrontBodyMenuIdle {
// src: modding community (TESForm: form type byte at +0x1a)
class TESForm {
public:
    char unk00[0x1a];
    uint8_t formType;  // 1a
};

extern TESForm* IdleMaleFrontBodyMenuDO_SC_pForm;  // a cached form

// src: reasoned name (one instance of the cached-form cast). Returns the cached form when its form type is 0x51,
// else null.
TESForm* AnimationSystemUtils_GetMaleFrontBodyMenuIdle()
{
    TESForm* form = IdleMaleFrontBodyMenuDO_SC_pForm;
    return form && form->formType == 0x51 ? form : 0;
}
}   // namespace ns_AnimationSystemUtils_GetMaleFrontBodyMenuIdle

// @f4 0x140802e70  shared/animation/AnimationSystemUtils.cpp:1393
namespace ns_AnimationSystemUtils_GetSurgeryMenuBodyCamStartIdle {
// src: modding community (TESForm: form type byte at +0x1a)
class TESForm {
public:
    char unk00[0x1a];
    uint8_t formType;  // 1a
};

extern TESForm* IdleSurgeryMenuBodyCamStartDO_SC_pForm;  // a cached form

// src: reasoned name (one instance of the cached-form cast). Returns the cached form when its form type is 0x51,
// else null.
TESForm* AnimationSystemUtils_GetSurgeryMenuBodyCamStartIdle()
{
    TESForm* form = IdleSurgeryMenuBodyCamStartDO_SC_pForm;
    return form && form->formType == 0x51 ? form : 0;
}
}   // namespace ns_AnimationSystemUtils_GetSurgeryMenuBodyCamStartIdle

// @f4 0x140802e90  shared/animation/AnimationSystemUtils.cpp:1399
namespace ns_AnimationSystemUtils_GetSurgeryMenuBodyCamEndIdle {
// src: modding community (TESForm: form type byte at +0x1a)
class TESForm {
public:
    char unk00[0x1a];
    uint8_t formType;  // 1a
};

extern TESForm* IdleSurgeryMenuBodyCamEndDO_SC_pForm;  // a cached form

// src: reasoned name (one instance of the cached-form cast). Returns the cached form when its form type is 0x51,
// else null.
TESForm* AnimationSystemUtils_GetSurgeryMenuBodyCamEndIdle()
{
    TESForm* form = IdleSurgeryMenuBodyCamEndDO_SC_pForm;
    return form && form->formType == 0x51 ? form : 0;
}
}   // namespace ns_AnimationSystemUtils_GetSurgeryMenuBodyCamEndIdle

// @f4 0x140803230  shared/animation/AnimationSystemUtils.cpp:1461
namespace ns_AnimationSystemUtils_KillSDM {
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
    unsigned previous;
    MemoryContext(unsigned category) : previous(etMemContextS) { etMemContextS = category; }
    ~MemoryContext() throw() { etMemContextS = previous; }
};

class BSFixedString {
    const char* data;
public:
    ~BSFixedString() throw();
};
class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate() throw();
    unsigned capacity;
};
template<class T, unsigned Count>
class BSTSmallArray : public BSTSmallArrayHeapAllocatorCore {
    union {
        T* heap;
        unsigned char local[sizeof(T) * Count];
    };
    unsigned size;
    T* GetData() { return capacity >> 31 ? reinterpret_cast<T*>(local) : heap; }
public:
    void Free() {
        if (GetData()) {
            T* item = GetData();
            unsigned count = size;
            for (unsigned i = 0; i < count; ++i)
                item[i].~T();
            Deallocate();
            size = 0;
        }
    }
};

struct IOTask {
    virtual ~IOTask();
    char pad[0x28];
    volatile long refCount;
};
struct Singleton {
    virtual ~Singleton();
};
class BGSAnimationSubGraphDataSingleton {
public:
    ~BGSAnimationSubGraphDataSingleton() throw();
};

extern IOTask* spQueuedAnimationTextData;
extern char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
extern Singleton* BSTSingletonSDMBase_pinstanceS_AnimationClipDataSingleton;
extern Singleton* BSTSingletonSDMBase_pinstanceS_BGSSynchronizedAnimationManager;
extern Singleton* BSTSingletonSDMBase_pinstanceS_BGSGamebryoSequenceGeneratorHolderSingleton;
extern Singleton* BSTSingletonSDMBase_pinstanceS_BSLimbIKModifierUtility;
extern Singleton* BSTSingletonSDMBase_pinstanceS_BSiStateTaggingListenerSingleton;
extern void* IGamebryoSequenceGeneratorHolderSingleton_pInstance;
extern void* BSILimbIKModifierSingleton_pInstanceS;
extern void* IiStateTaggingListenerSingleton_pInstance;
extern BGSAnimationSubGraphDataSingleton* BSTSingletonSDMBase_pinstanceS_BGSAnimationSubGraphDataSingleton;
extern BSTSmallArray<BSFixedString, 4> SyncPointEventNames;

extern void BSResource_EntryBucketQueue_Process_lambda_16c84ab0(void*, char**) throw();
extern void AnimationFileLookupSingleton_KillSDM() throw();  // AnimationFileLookupSingleton::KillSDM
extern void AnimationEventLookupSingleton_KillSDM() throw();  // AnimationEventLookupSingleton::KillSDM
extern void DynamicIdleDataSingleton_KillSDM() throw();  // DynamicIdleDataSingleton::KillSDM
extern void BGSFootIkRaycastInterfaceDB_KillSDM() throw();  // BGSFootIkRaycastInterfaceDB::KillSDM
extern void BSBehaviorGraphSwapSingleton_KillSDM() throw();  // BSBehaviorGraphSwapSingleton::KillSDM
extern void BSBehaviorGraphSwapUtils_KillSDM() throw();  // BSBehaviorGraphSwapUtils::KillSDM
extern void BSSubBehaviorGraphSingleton_KillSDM() throw();  // BSSubBehaviorGraphSingleton::KillSDM
extern void UniqueBehaviorServer_KillSDM() throw();  // UniqueBehaviorServer::KillSDM
extern void AnimationSpeedInformationSingleton_KillSDM() throw();  // AnimationSpeedInformationSingleton::KillSDM
extern void AnimationStanceDataSingleton_KillSDM() throw();  // AnimationStanceDataSingleton::KillSDM
extern void BSStateMachineCallbackSingleton_KillSDM() throw();  // BSStateMachineCallbackSingleton::KillSDM

template<class T> static inline void Kill(T*& p) throw() {
    if (p) {
        p->~T();
        p = 0;
    }
}

static inline void Release(IOTask*& p) throw() {
    if (IOTask* old = p) {
        p = 0;
        if (_InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
}

namespace AnimationSystemUtils {
// src: PC_PDB_2019 0x140803230
void KillSDM()
{
    MemoryContext context(0x73);
    Release(spQueuedAnimationTextData);
    char* base = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x100;
    char* cursor = base;
    for (int i = 0; i < 32; ++i)
        BSResource_EntryBucketQueue_Process_lambda_16c84ab0(base + 0x22600, &cursor);
    {
        MemoryContext context(0x75);
        Kill(BSTSingletonSDMBase_pinstanceS_AnimationClipDataSingleton);
        {
            MemoryContext context(0x76);
            AnimationFileLookupSingleton_KillSDM();
        }
        {
            MemoryContext context(0x77);
            Kill(BSTSingletonSDMBase_pinstanceS_BGSSynchronizedAnimationManager);
        }
        {
            MemoryContext context(0x78);
            AnimationEventLookupSingleton_KillSDM();
            DynamicIdleDataSingleton_KillSDM();
        }
    }
    IGamebryoSequenceGeneratorHolderSingleton_pInstance = 0;
    Kill(BSTSingletonSDMBase_pinstanceS_BGSGamebryoSequenceGeneratorHolderSingleton);
    BGSFootIkRaycastInterfaceDB_KillSDM();
    BSILimbIKModifierSingleton_pInstanceS = 0;
    Kill(BSTSingletonSDMBase_pinstanceS_BSLimbIKModifierUtility);
    Kill(BSTSingletonSDMBase_pinstanceS_BGSAnimationSubGraphDataSingleton);
    BSBehaviorGraphSwapSingleton_KillSDM();
    BSBehaviorGraphSwapUtils_KillSDM();
    BSSubBehaviorGraphSingleton_KillSDM();
    UniqueBehaviorServer_KillSDM();
    IiStateTaggingListenerSingleton_pInstance = 0;
    Kill(BSTSingletonSDMBase_pinstanceS_BSiStateTaggingListenerSingleton);
    AnimationSpeedInformationSingleton_KillSDM();
    AnimationStanceDataSingleton_KillSDM();
    BSStateMachineCallbackSingleton_KillSDM();
    SyncPointEventNames.Free();
}
}
}   // namespace ns_AnimationSystemUtils_KillSDM

// @f4 0x140803440  shared/animation/AnimationSystemUtils.cpp:1522
namespace ns_AnimationSystemUtils_PreloadAnimationData {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned int *apuiInitFence) throw();
extern void *MemoryManager_Allocate(MemoryManager *self, unsigned __int64 aSize, unsigned int auiAlignment, bool abAlignmentRequired) throw();

class BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase {
public:
  BSTObjectArenaScrapAlloc() : uiUsed(0), uiShift(6) {}
  void *Allocate(unsigned int auiSize) const throw();
  unsigned int uiUsed;
  unsigned int uiShift;
};

struct BTreeNode {
  char pad00[0x30];
  BTreeNode *pChild;
  char pad38[0x30];
  unsigned int uiCount;
};
extern void BSTBTreePolicy_IterateNode_SubgraphIdentifier(BTreeNode *apNode, void *apVisitor) throw();
extern void BSTBTreePolicy_dtor_SubgraphIdentifier(void *self) throw();

template <class T> class BSTScrapSet : public BSTObjectArenaScrapAlloc {
public:
  BSTScrapSet() : pRoot(0), pExtra(0) {
    BTreeNode *pNode = static_cast<BTreeNode *>(Allocate(sizeof(BTreeNode) + 0x10));
    pNode->uiCount = 0;
    pNode->pChild = 0;
    pRoot = pNode;
  }
  ~BSTScrapSet() { BSTBTreePolicy_dtor_SubgraphIdentifier(this); }
  template <class F> void ForEach(F &arFunctor) {
    struct Visitor {
      F *pFunctor;
    } visitor = {&arFunctor};
    if (pRoot)
      BSTBTreePolicy_IterateNode_SubgraphIdentifier(pRoot, &visitor);
  }
  BTreeNode *pRoot;
  void *pExtra;
};

namespace WeaponUtils {
bool FindImportantWeaponSubgraphs(BSTScrapSet<SubgraphIdentifier> &arImportantIdentifiersA) throw();
bool FillWeaponAnimationTimes(TESObjectWEAP &arWeapon) throw();
}

class QueuedFile {
public:
  virtual ~QueuedFile();
  void QueueMe() throw();
  void DeleteThis() throw() { delete this; }
  char pad08[0x28];
  volatile long iRefCount;
  char pad34[0xac];
};
enum IO_TASK_PRIORITY {};
namespace BShkbHkxDB {
class QueuedHandles : public QueuedFile {
public:
  QueuedHandles(IO_TASK_PRIORITY aePriority, QueuedFile *apParent) throw();
  void SetCallback(void *apArg, void (*apCallback)(void *)) throw();
  static void *operator new(size_t aSize) {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer), aSize, 0, false);
  }
  static void operator delete(void *);
};
}

template <class T> class BSTSmartPointer {
public:
  BSTSmartPointer &operator=(T *apObject) throw() {
    if (apObject != pObject) {
      T *pOld = pObject;
      if (apObject)
        _InterlockedIncrement(&apObject->iRefCount);
      pObject = apObject;
      if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
        pOld->DeleteThis();
    }
    return *this;
  }
  T *operator->() const { return pObject; }
  T *pObject;
};

extern BSTSmartPointer<BShkbHkxDB::QueuedHandles> spQueuedAnimationTextData;
extern void *BSTSingletonSDMBase_pinstanceS_AnimationClipDataSingleton;
extern void QueuedTextDataCallback(void *);

template <class T> struct FormArrayT : BSTArrayHeapAllocator, BSTArrayBase {
  T *begin() const {
    if (!size)
      return 0;
    return static_cast<T *>(data);
  }
  T *end() const {
    if (!size)
      return 0;
    return static_cast<T *>(data) + size;
  }
};
class TESDataHandler {
public:
  char pad000[0x470];
  FormArrayT<TESObjectWEAP *> weaponArray;
};
extern TESDataHandler *BSTSingletonSDMBase_pinstanceS_TESDataHandler;

struct QueueFunctor {
  bool *pbqueuedSomething;
};

namespace AnimationSystemUtils {
// src: PC_PDB_2019 0x140803440
void PreloadAnimationData() {
  bool bqueuedSomething = false;
  BSTScrapSet<SubgraphIdentifier> importantIdentifiersA;
  if (BSTSingletonSDMBase_pinstanceS_AnimationClipDataSingleton && WeaponUtils::FindImportantWeaponSubgraphs(importantIdentifiersA)) {
    spQueuedAnimationTextData = new BShkbHkxDB::QueuedHandles(IO_TASK_PRIORITY(0), 0);
    spQueuedAnimationTextData->SetCallback(0, QueuedTextDataCallback);
    QueueFunctor functor = {&bqueuedSomething};
    importantIdentifiersA.ForEach(functor);
    if (bqueuedSomething)
      spQueuedAnimationTextData->QueueMe();
  }
  if (!bqueuedSomething) {
    FormArrayT<TESObjectWEAP *> &weapons = BSTSingletonSDMBase_pinstanceS_TESDataHandler->weaponArray;
    for (TESObjectWEAP **it = weapons.begin(), **end = weapons.end(); it != end; ++it) {
      if (*it)
        WeaponUtils::FillWeaponAnimationTimes(**it);
    }
  }
}
}
}   // namespace ns_AnimationSystemUtils_PreloadAnimationData

// @f4 0x1408035f0  shared/animation/AnimationSystemUtils.cpp:1544
namespace ns_AnimationSystemUtils_ClearPreloadedAnimationData {
// src: reasoned name. A counted object (count at +0x30, deleted through its virtual destructor at zero).
class IOTask {
public:
    virtual ~IOTask();

    char unk08[0x28];  // 08
    long iRefCount;     // 30
};

extern IOTask* spQueuedAnimationTextData;  // the held object

// src: reasoned name (a global reset). Forgets the global object, drops its reference and deletes it at zero.
void AnimationSystemUtils_ClearPreloadedAnimationData()
{
    IOTask* held = spQueuedAnimationTextData;
    if (held) {
        spQueuedAnimationTextData = 0;
        if (_InterlockedDecrement(&held->iRefCount) == 0) {
            delete held;
        }
    }
}
}   // namespace ns_AnimationSystemUtils_ClearPreloadedAnimationData

// @f4 0x140803620  shared/animation/AnimationSystemUtils.cpp:1670
namespace ns_AnimationSystemUtils_IsFileInHkxDB {
// src: PC_PDB_2019 0x140803620 (AnimationSystemUtils::IsFileInHkxDB, Shared/Animation/AnimationSystemUtils.cpp)

extern const char str_empty[];  // ""

// src: PC_PDB_2019 (FixedLengthMemoryManagementPol<T, N>: the characters live inside the string)
template <class T, int N>
class FixedLengthMemoryManagementPol
{
public:
    T Buffer[N];  // 00
};

// src: PC_PDB_2019 (BSStringT<char,260,FixedLengthMemoryManagementPol>)
template <class T, int N, template <class, int> class Pol>
class BSStringT : public Pol<T, N>
{
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}

    bool Set(const char* apString, uint64_t auiMaxLen = 0);
    BSStringT& operator+=(const char* apString);

    const T* c_str() const { return pString ? pString : str_empty; }

    T* pString;        // 108
    uint16_t sLen;     // 110
    uint16_t sMaxLen;  // 112
};

// src: PC_PDB_2019 (BSStaticStringT<N>, 280 bytes)
template <int N>
class BSStaticStringT : public BSStringT<char, N, FixedLengthMemoryManagementPol>
{
};

namespace FilePathUtilities
{
    bool SplitExt(const char* apPath, BSStaticStringT<260>& arsName, BSStaticStringT<260>& arsExtension);
}

namespace BSResource
{
    // src: PC_PDB_2019 (BSResource::ID: file, extension and directory hashes)
    struct ID
    {
        ID(const char* apPath);

        uint32_t uiFile;  // 00
        uint32_t uiExt;   // 04
        uint32_t uiDir;   // 08
    };

    class IEntryDB
    {
    public:
        bool ExistsIn(const ID& arID) const;
    };
}

namespace BShkbHkxDBUtils
{
    const BSFixedString& QTXTExtension();
    const BSFixedString& QHKTExtension();
}

namespace BShkbHkxDB
{
    // src: PC_PDB_2019 (BShkbHkxDB::NameContext)
    struct NameContext
    {
        NameContext(const char* apName);

        char acBuffer[260];  // 000
        const char* pName;   // 108
    };
}

// BSResource::EntryDB<BShkbHkxDB::...>::pinstanceS
extern BSResource::IEntryDB* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

namespace AnimationSystemUtils
{
    bool IsFileInHkxDB(const char* arFilenameA)
    {
        BSStaticStringT<260> file;
        BSStaticStringT<260> ext;
        FilePathUtilities::SplitExt(arFilenameA, file, ext);

        bool bResult;
        {
        BSStaticStringT<260> hkxFile;
        hkxFile.Set(file.c_str());
        hkxFile += BShkbHkxDBUtils::QTXTExtension().QString();
        BSResource::ID hkxID(hkxFile.c_str());
        BShkbHkxDB::NameContext hkxName(hkxFile.c_str());
        BSResource::ID hkxContextID(hkxName.pName);
        bResult = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->ExistsIn(hkxID) || BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->ExistsIn(hkxContextID);
        }

        if (!bResult)

        {
        BSStaticStringT<260> hktFile;
        hktFile.Set(file.c_str());
        hktFile += BShkbHkxDBUtils::QHKTExtension().QString();
        BSResource::ID hktID(hktFile.c_str());
        BShkbHkxDB::NameContext hktName(hktFile.c_str());
        BSResource::ID hktContextID(hktName.pName);
        bResult = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->ExistsIn(hktID) || BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->ExistsIn(hktContextID);
        }
        return bResult;
    }
}
}   // namespace ns_AnimationSystemUtils_IsFileInHkxDB

// @f4 0x140803be0  shared/animation/AnimationSystemUtils.cpp:1839
namespace ns_AnimationSystemUtils_ReleaseSubGraph {
class ElementWalker;

// src: reasoned name. An element with a count at +0x18.
struct CountedElement {
    char unk00[0x18];
    uint32_t count;  // 18
};

// src: reasoned name. A functor holding the walker.
struct ElementWalkFunctor {
    ElementWalker* walker;  // 00
};

void BSAnimationGraphManager_ForEachAnimationGraph_AnimationSystemUtils(ElementWalker* walker, CountedElement*** element);  // walks the element

// src: reasoned name (one instance of a functor template). Hands non-empty elements to the walker.
void AnimationSystemUtils_ReleaseSubGraph(ElementWalkFunctor* arspGraphManager, CountedElement* element)
{
    if (element->count) {
        CountedElement* held = element;
        CountedElement** myhkbVisitor = &held;
        BSAnimationGraphManager_ForEachAnimationGraph_AnimationSystemUtils(arspGraphManager->walker, &myhkbVisitor);
    }
}
}   // namespace ns_AnimationSystemUtils_ReleaseSubGraph

// @f4 0x140804140  shared/animation/AnimationSystemUtils.cpp:891
namespace ns_AnimationSystemUtils_lambda_a3494641_operator_call {
class TrackedElement;

bool BShkbAnimationGraph_GetCurrentSpeedContourData(TrackedElement* element, void* first, void* second);  // the test run on the element

// src: reasoned name. The test's arguments and where its answer goes.
struct KindTestArguments {
    bool* answer;   // 00
    void* first;    // 08
    void* second;   // 10
};

// src: reasoned name (one instance of a visitor template). Runs the test on the element with the stored
// arguments, stores the answer and stops (returns 0).
uint32_t AnimationSystemUtils_lambda_a3494641_operator_call(KindTestArguments* arguments, TrackedElement* arhkbAnimationGraph)
{
    *arguments->answer = BShkbAnimationGraph_GetCurrentSpeedContourData(arhkbAnimationGraph, arguments->first, arguments->second);
    return BSContainer::Stop;
}
}   // namespace ns_AnimationSystemUtils_lambda_a3494641_operator_call

// @f4 0x140804170  shared/animation/AnimationSystemUtils.cpp:1505
namespace ns_QueuedTextDataCallback {
void WeaponUtils_FillWeaponAnimationTimes(Actor* actor);

template <class T>
struct Array {
    struct It {
        __forceinline It() : position(0) {}
        __forceinline bool operator!=(const It& other) const {
            return position != other.position;
        }
        __forceinline It& operator++() {
            ++position;
            return *this;
        }
        __forceinline T& operator*() const {
            return *position;
        }
        T* position;
    };
    __forceinline It begin() const {
        It it;
        if (size) {
            it.position = data;
        }
        return it;
    }
    __forceinline It end() const {
        It it;
        if (size) {
            it.position = data + size;
        }
        return it;
    }

    T* data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;
};

struct ProcessLists {
    uint8_t unk000[0x470];
    Array<Actor*> actors;
};

extern ProcessLists* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

// Updates every actor in the list.
void QueuedTextDataCallback() {
    Array<Actor*>& actors = BSTSingletonSDMBase_pinstanceS_TESDataHandler->actors;
    for (Array<Actor*>::It it = actors.begin(), last = actors.end(); it != last; ++it) {
        Actor* actor = *it;
        if (actor) {
            WeaponUtils_FillWeaponAnimationTimes(actor);
        }
    }
}
}   // namespace ns_QueuedTextDataCallback

// @f4 0x1408041d0  shared/animation/AnimationSystemUtils.cpp:1512
namespace ns_AnimationSystemUtils_lambda_c5973651_operator_call {
void WeaponUtils_FillWeaponAnimationTimes(void*, void*);

int AnimationSystemUtils_lambda_c5973651_operator_call(void* apArg1, void* apWeapon)
{
    if (apWeapon != 0)
    {
        WeaponUtils_FillWeaponAnimationTimes(apWeapon, apWeapon);
    }
    return BSContainer::Continue;
}
}   // namespace ns_AnimationSystemUtils_lambda_c5973651_operator_call

// @f4 0x140804200  shared/animation/AnimationSystemUtils.cpp:1516
namespace ns_AnimationSystemUtils_lambda_c5973651_helper_func_cdecl {
void WeaponUtils_FillWeaponAnimationTimes(void*);

int AnimationSystemUtils_lambda_c5973651_helper_func_cdecl(void* apWeapon)
{
    if (apWeapon != 0)
    {
        WeaponUtils_FillWeaponAnimationTimes(apWeapon);
    }
    return BSContainer::Continue;
}
}   // namespace ns_AnimationSystemUtils_lambda_c5973651_helper_func_cdecl

// @f4 0x140804240  shared/animation/AnimationSystemUtils.cpp:1529
namespace ns_AnimationSystemUtils_lambda_d21a29df_operator_call {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    unsigned char m0; // +0x0
};

extern void* BSTSingletonSDMBase_pinstanceS_AnimationClipDataSingleton;
extern void* spQueuedAnimationTextData;
unsigned char AnimationClipDataSingleton_ContainsSubgraphAndOffsetData(void*, void*);
unsigned char AnimationClipDataSingleton_QueueSubgraphAndOffsetData(void*, void*, void*);

int AnimationSystemUtils_lambda_d21a29df_operator_call(Object* apArg1, void* arIdentifier)
{
    if ((AnimationClipDataSingleton_ContainsSubgraphAndOffsetData(BSTSingletonSDMBase_pinstanceS_AnimationClipDataSingleton, arIdentifier)) == 0)
    {
        int value;
        if ((AnimationClipDataSingleton_QueueSubgraphAndOffsetData(BSTSingletonSDMBase_pinstanceS_AnimationClipDataSingleton, arIdentifier, spQueuedAnimationTextData)) == 0 && apArg1->m0->m0 == 0)
        {
            value = 0;
        }
        else
        {
            value = 1;
        }
        apArg1->m0->m0 = value;
    }
    return BSContainer::Continue;
}
}   // namespace ns_AnimationSystemUtils_lambda_d21a29df_operator_call

// @f4 0x1408042c0  bsmain/BSQueuedResourceCollection.h:216
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool AnimationSystemUtils_lambda_46833101_operator_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->table, entry, key->id);
    }
    return false;
}

// @f4 0x140804340  bsmain/BSQueuedResourceCollection.h:216
namespace ns_AnimationSystemUtils_lambda_d9f693eb_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool AnimationSystemUtils_lambda_d9f693eb_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_AnimationSystemUtils_lambda_d9f693eb_operator_call

// @f4 0x1408043d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_AnimationSystemUtils_lambda_f091e8c5_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool AnimationSystemUtils_lambda_f091e8c5_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_AnimationSystemUtils_lambda_f091e8c5_operator_call

// @f4 0x140804420  bsmain/BSQueuedResourceCollection.h:251
namespace ns_AnimationSystemUtils_lambda_f091e8c5_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool AnimationSystemUtils_lambda_f091e8c5_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_AnimationSystemUtils_lambda_f091e8c5_helper_func_cdecl

// @f4 0x1408044a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_AnimationSystemUtils_lambda_016a79b4_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool AnimationSystemUtils_lambda_016a79b4_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_AnimationSystemUtils_lambda_016a79b4_operator_call

// @f4 0x1408044c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_AnimationSystemUtils_lambda_016a79b4_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool AnimationSystemUtils_lambda_016a79b4_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_AnimationSystemUtils_lambda_016a79b4_helper_func_cdecl

// @f4 0x1408044f0  bscore/BSTArray.inl:641
namespace ns_BSTArray_Add_AnimationSystemUtils {
class ClipGeneratorData;
class BoundAnimationData;

struct UtilsClipData
{
    UtilsClipData(const ClipGeneratorData* clip, const BoundAnimationData* anim)
        : clipData(clip), animData(anim), weight(1.0f), speed(1.0f), offset(0.0f) {}

    const ClipGeneratorData* clipData;      // 0x00
    const BoundAnimationData* animData;     // 0x08
    float weight;                           // 0x10
    float speed;                            // 0x14
    float offset;                           // 0x18
    uint32_t pad1c;
};

class ScrapHeap;
class BSScrapArrayAllocator
{
public:
    ScrapHeap* heap;                             // 0x00
    UtilsClipData* data;          // 0x08
    uint32_t capacity;                      // 0x10
};

class ScrapArray : public BSScrapArrayAllocator
{
public:
    BSTArrayBase base;                      // 0x18
};

uint32_t BSTArray_Add_AnimationSystemUtils(ScrapArray* array, const ClipGeneratorData* aP0, const BoundAnimationData* aP1)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    uint32_t index = array->base.AddUninitialized(functor, capacity, sizeof(UtilsClipData));
    if (index != 0xffffffff)
        new (array->data + index) UtilsClipData(aP0, aP1);
    return index;
}
}   // namespace ns_BSTArray_Add_AnimationSystemUtils

// @f4 0x140804570  bscore/BSTArray.inl:677
namespace ns_BSTArray_Add_AnimationSystemUtils_UtilsClipData_BSScrapArrayAllocator_ClipGeneratorData_BoundAnimationData_float {
struct Object;
struct Elem1_8;

struct Object
{
	BSScrapArrayAllocator k0;
	BSTArrayBase k18;
};

struct Elem1_8
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	float f10;
	float f14;
	float f18;
	char pad1c[0x4];
};

unsigned int BSTArray_Add_AnimationSystemUtils_UtilsClipData_BSScrapArrayAllocator_ClipGeneratorData_BoundAnimationData_float(Object* apThis, unsigned __int64 aP0, unsigned __int64 aP1, float aP2, float aP3, float aP4)
{
	unsigned int capacity2 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kLocalm28(&apThis->k0);
	unsigned int r0 = apThis->k18.AddUninitialized(kLocalm28, capacity2, 0x20);
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem1_8* v1 = (Elem1_8*)&((Elem1_8*)apThis->k0.data)[(unsigned __int64)((unsigned int)r0)];
	if (v1)
	{
	v1->f10 = aP2;
	v1->u0 = aP0;
	v1->u8 = aP1;
	v1->f14 = aP3;
	v1->f18 = aP4;
	}
	}
	return r0;
}
}   // namespace ns_BSTArray_Add_AnimationSystemUtils_UtilsClipData_BSScrapArrayAllocator_ClipGeneratorData_BoundAnimationData_float

// @f4 0x140804610  bscore/bstbtree.h:359
namespace ns_BSTBTreePolicy_ClearEachImpl_SubgraphIdentifier {
struct Node {
    uint8_t unk00[0x30];
    Node* next;
};

struct Pool {
    void* allocator;
    uint32_t count;
    uint8_t unk0C[0x4];
    uint8_t table[0x8];
    Node* head;
};

void BSTBTreePolicy_ClearNode_SubgraphIdentifier(Pool* pool, void* table, void* key, bool freeNodes);
void BSTObjectArenaScrapAlloc_Deallocate(Pool* pool, Node* node);

// Clears the pool; with freeNodes set, every node in its list is released too.
void BSTBTreePolicy_ClearEachImpl_SubgraphIdentifier(Pool* pool, void* arFunctor, bool abFreeMemory)
{
    BSTBTreePolicy_ClearNode_SubgraphIdentifier(pool, pool->table, arFunctor, abFreeMemory);
    if (abFreeMemory) {
        Node* node = pool->head;
        while (node) {
            Node* current = node;
            node = node->next;
            BSTObjectArenaScrapAlloc_Deallocate(pool, current);
        }
    }
    pool->count = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearEachImpl_SubgraphIdentifier

// @f4 0x140804670  bscore/bstbtree.h:1145
namespace ns_BSTBTreePolicy_ClearNode_SubgraphIdentifier {
struct TreeNode;

struct TreeOwner {
    char field_00[0xc];
    int total;
    char field_10[8];
    TreeNode* free_list;
};

struct TreeNode {
    char field_00[0x30];
    TreeNode* children[7];
    unsigned int count;
};

extern void BSTObjectArenaScrapAlloc_Deallocate(TreeOwner* owner, TreeNode* node);

// Recursively releases a node and its children, either freeing or recycling it.
void BSTBTreePolicy_ClearNode_SubgraphIdentifier(TreeOwner* owner, TreeNode** appNode, void* arFunctor, bool abFreeMemory)
{
    TreeNode* node = *appNode;
    if (node != 0) {
        unsigned int count = node->count;
        if (count != 0) {
            TreeNode** child = node->children;
            do {
                BSTBTreePolicy_ClearNode_SubgraphIdentifier(owner, child, arFunctor, abFreeMemory);
                ++child;
                --count;
            } while (count != 0);
            BSTBTreePolicy_ClearNode_SubgraphIdentifier(owner, child, arFunctor, abFreeMemory);
        }
        if (abFreeMemory) {
            BSTObjectArenaScrapAlloc_Deallocate(owner, node);
            owner->total -= 6;
        } else {
            node->children[0] = owner->free_list;
            node->count = 0;
            owner->free_list = node;
        }
    }
    *appNode = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearNode_SubgraphIdentifier

// @f4 0x140804750  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_BSFixedString_32 {
void BSFixedString_ctor_2(void* element, void* argument);

struct ElementArray
{
    uint32_t flags;
    uint8_t unknown004[4];
    void* elements;
};

void BSTArray_ConstructItems_BSFixedString_32(ElementArray* object, uint32_t aiStartIndex, uint32_t aiCount, void* aP0)
{
    void** elements;
    if (object->flags & 0x80000000)
        elements = &object->elements;
    else
        elements = (void**)object->elements;
    void** current = elements + aiStartIndex;
    for (uint32_t i = 0; i < aiCount; ++i)
    {
        if (current != NULL)
            BSFixedString_ctor_2(current, aP0);
        ++current;
    }
}
}   // namespace ns_BSTArray_ConstructItems_BSFixedString_32

// @f4 0x140804850  bscore/BSTArray.h:700
// src: reasoned name. One 0x20-byte entry of the walked array.
struct WalkedEntry20 {
    char bytes[0x20];
};

// src: reasoned name. The visitor each entry is handed to; it returns 1 to go on.
class EntryWalker20 {
public:
    uint32_t AnimationSystemUtils_lambda_9f7e6d3f_operator_call(WalkedEntry20* entry);
};

// src: reasoned name. A scrap-allocator array of 0x20-byte entries (block at +8, count at +0x18).
struct WalkedEntryArray20 {
    void* heap;              // 00
    WalkedEntry20* entries;  // 08
    uint32_t capacity;       // 10
    uint32_t pad14;          // 14
    uint32_t count;          // 18
};

// src: reasoned name (one instance of a BSTArray walk template). Hands each entry to the walker until it asks to
// stop, and returns its last answer (1 when the walk reached the end).
uint32_t BSTArray_ForEach_lambda_9f7e6d3f(WalkedEntryArray20* array, EntryWalker20* walker)
{
    WalkedEntry20* end = 0;
    WalkedEntry20* it = 0;
    if (array->count) {
        it = array->entries;
        end = it + array->count;
    }
    uint32_t result = 1;
    for (; it != end; ++it) {
        result = walker->AnimationSystemUtils_lambda_9f7e6d3f_operator_call(it);
        if (result != 1) {
            break;
        }
    }
    return result;
}

// @f4 0x1408048c0  bscore/bstscrapset.h:82
extern "C" {
    void BSTBTreePolicy_IterateNode_SubgraphIdentifier(void* param_rcx, void* param_rdx);
}

void BSTScrapSet_SubgraphIdentifier_ForEach_lambda_d21a29df(void* self, void* arFunctor)
{
    void* param_rcx_10 = *(void**)((uint8_t*)self + 0x10);
    void* param_rdx_ptr = arFunctor;

    if (param_rcx_10 != nullptr)
    {
        BSTBTreePolicy_IterateNode_SubgraphIdentifier(param_rcx_10, &param_rdx_ptr);
    }
}

// @f4 0x140804900  bsanimation/BSAnimationGraphManager.h:157
namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_SubBehaviorLoadedQueryFunctor {
// Under memory context 0x73 and the owner's lock: walks the owner's small
// array and hands each element whose object has the wanted exact type to the
// visitor, stopping once the visitor asks to stop.

extern __declspec(thread) uint32_t etMemContextS;
extern void* BShkbAnimationGraph_GraphTypeName;

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void** BShkbAnimationGraph_GetGraphTypeImpl(void* element);
int SubBehaviorLoadedQueryFunctor_operator_call(void* visitor, void* element);

struct ContextSave_BSAnimationGraphManager_ForEachAnimationGraph_SubBehaviorLoadedQueryFunctor
{
    explicit ContextSave_BSAnimationGraphManager_ForEachAnimationGraph_SubBehaviorLoadedQueryFunctor(uint32_t context) : old(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = old; }
    uint32_t old;
};

struct LockGuard_BSAnimationGraphManager_ForEachAnimationGraph_SubBehaviorLoadedQueryFunctor
{
    explicit LockGuard_BSAnimationGraphManager_ForEachAnimationGraph_SubBehaviorLoadedQueryFunctor(BSSpinLock* l) : lock(l) { BSSpinLock_Lock(lock, 0); }
    void Release()
    {
        if (lock)
        {
            lock->Unlock();
        }
    }
    BSSpinLock* lock;
};

struct BSAnimationGraphManager
{
    char pad00[0x40];
    uint32_t arrayFlags;   // 40: high bit set = elements stored inline
    void* spGraphA_ExtendedBuffer_Core_Buffer;       // 48: inline storage or heap pointer
    uint32_t spGraphA_iSize;    // 50
    char pad54[0xc8 - 0x54];
    BSSpinLock lock;       // c8
};

void BSAnimationGraphManager_ForEachAnimationGraph_SubBehaviorLoadedQueryFunctor(BSAnimationGraphManager* owner, void** arFunctor)
{
    ContextSave_BSAnimationGraphManager_ForEachAnimationGraph_SubBehaviorLoadedQueryFunctor save(0x73);
    LockGuard_BSAnimationGraphManager_ForEachAnimationGraph_SubBehaviorLoadedQueryFunctor guard(&owner->lock);
    int result = 1;
    for (uint32_t i = 0; i < owner->spGraphA_iSize; ++i)
    {
        if (result != 1)
            break;
        void** data = (owner->arrayFlags & 0x80000000) ? (void**)&owner->spGraphA_ExtendedBuffer_Core_Buffer : (void**)owner->spGraphA_ExtendedBuffer_Core_Buffer;
        void** slot = &data[i];
        result = 1;
        if (*slot && *BShkbAnimationGraph_GetGraphTypeImpl(*slot) == BShkbAnimationGraph_GraphTypeName)
            result = SubBehaviorLoadedQueryFunctor_operator_call(*arFunctor, *slot);
    }
    guard.Release();
    save.Restore();
}
}   // namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_SubBehaviorLoadedQueryFunctor

// @f4 0x140804a20  bsanimation/BSAnimationGraphManager.h:157
namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_AnimationSystemUtils {
// Under memory context 0x73 and the owner's lock: walks the owner's small
// array and hands each element whose object has the wanted exact type to the
// visitor, stopping once the visitor asks to stop.

extern __declspec(thread) uint32_t etMemContextS;
extern void* BShkbAnimationGraph_GraphTypeName;

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void** BShkbAnimationGraph_GetGraphTypeImpl(void* element);
int SubBehaviorReleaseFunctor_operator_call_AnimationSystemUtils(void* visitor, void* element);

struct ContextSave_BSAnimationGraphManager_ForEachAnimationGraph_AnimationSystemUtils
{
    explicit ContextSave_BSAnimationGraphManager_ForEachAnimationGraph_AnimationSystemUtils(uint32_t context) : old(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = old; }
    uint32_t old;
};

struct LockGuard_BSAnimationGraphManager_ForEachAnimationGraph_AnimationSystemUtils
{
    explicit LockGuard_BSAnimationGraphManager_ForEachAnimationGraph_AnimationSystemUtils(BSSpinLock* l) : lock(l) { BSSpinLock_Lock(lock, 0); }
    void Release()
    {
        if (lock)
        {
            lock->Unlock();
        }
    }
    BSSpinLock* lock;
};

struct BSAnimationGraphManager
{
    char pad00[0x40];
    uint32_t arrayFlags;   // 40: high bit set = elements stored inline
    void* spGraphA_ExtendedBuffer_Core_Buffer;       // 48: inline storage or heap pointer
    uint32_t spGraphA_iSize;    // 50
    char pad54[0xc8 - 0x54];
    BSSpinLock lock;       // c8
};

void BSAnimationGraphManager_ForEachAnimationGraph_AnimationSystemUtils(BSAnimationGraphManager* owner, void** arFunctor)
{
    ContextSave_BSAnimationGraphManager_ForEachAnimationGraph_AnimationSystemUtils save(0x73);
    LockGuard_BSAnimationGraphManager_ForEachAnimationGraph_AnimationSystemUtils guard(&owner->lock);
    int result = 1;
    for (uint32_t i = 0; i < owner->spGraphA_iSize; ++i)
    {
        if (result != 1)
            break;
        void** data = (owner->arrayFlags & 0x80000000) ? (void**)&owner->spGraphA_ExtendedBuffer_Core_Buffer : (void**)owner->spGraphA_ExtendedBuffer_Core_Buffer;
        void** slot = &data[i];
        result = 1;
        if (*slot && *BShkbAnimationGraph_GetGraphTypeImpl(*slot) == BShkbAnimationGraph_GraphTypeName)
            result = SubBehaviorReleaseFunctor_operator_call_AnimationSystemUtils(*arFunctor, *slot);
    }
    guard.Release();
    save.Restore();
}
}   // namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_AnimationSystemUtils

// @f4 0x140804b40  shared/fileio/TESDataHandler.h:413
namespace ns_TESDataHandler_ForEachFormOfType_lambda_c5973651 {

void WeaponUtils_FillWeaponAnimationTimes(TESForm* form);

class BSTFormArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    TESForm** begin() const { return empty() ? 0 : static_cast<TESForm**>(data); }
    TESForm** end() const { return empty() ? 0 : static_cast<TESForm**>(data) + size; }
};

class TESDataHandler {
public:
    void ForEachFormOfType(int32_t formType);

    uint64_t unk00;
    uint64_t pSinksA_pBuffer;
    BSTFormArray unk10;
    BSTFormArray unk28;
    BSTFormArray unk40;
    uint64_t unk58;
    uint64_t pObjectList;
    BSTFormArray formArrays[159];
};

void TESDataHandler::ForEachFormOfType(int32_t aeType)
{
    BSTFormArray& forms = formArrays[aeType];
    for (TESForm* form : forms) {
        if (form) {
            WeaponUtils_FillWeaponAnimationTimes(form);
        }
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_lambda_c5973651

// @f4 0x140804bd0  bscore/bstbtree.h:1018
namespace ns_BSTBTreePolicy_IterateNode_SubgraphIdentifier {
struct FormKey
{
    uint64_t value;
};

struct Database;

// Node of an order-7 search tree: up to six keys and seven children.
struct TreeNode
{
    FormKey keys[6];
    TreeNode* children[7];  // 0x30
    uint32_t count;         // 0x68
};

// Shared state of a visit: the flag that is raised when any key matches.
struct MatchState
{
    bool* matched;
};

// What the tree walk applies to every key.
struct KeyVisitor
{
    MatchState* state;
};

extern Database* BSTSingletonSDMBase_pinstanceS_AnimationClipDataSingleton;
extern Filter* spQueuedAnimationTextData;

bool AnimationClipDataSingleton_ContainsSubgraphAndOffsetData(Database* database, FormKey* key);
bool AnimationClipDataSingleton_QueueSubgraphAndOffsetData(Database* database, FormKey* key, Filter* filter);

// Walks the subtree in key order; each key that the database does not skip raises the flag when it passes the filter.
// Returns 1 to continue, or the first other value a subtree returned.
int BSTBTreePolicy_IterateNode_SubgraphIdentifier(TreeNode* apNode, KeyVisitor* arFunctor)
{
    uint32_t count = apNode->count;
    if (count)
    {
        TreeNode** child = apNode->children;
        FormKey* key = apNode->keys;
        do
        {
            if (*child)
            {
                int result = BSTBTreePolicy_IterateNode_SubgraphIdentifier(*child, arFunctor);
                if (result != 1)
                    return result;
            }
            MatchState* state = arFunctor->state;
            if (!AnimationClipDataSingleton_ContainsSubgraphAndOffsetData(BSTSingletonSDMBase_pinstanceS_AnimationClipDataSingleton, key))
                *state->matched = AnimationClipDataSingleton_QueueSubgraphAndOffsetData(BSTSingletonSDMBase_pinstanceS_AnimationClipDataSingleton, key, spQueuedAnimationTextData) || *state->matched;
            ++child;
            ++key;
        } while (--count);
        int result = 1;
        if (*child)
            result = BSTBTreePolicy_IterateNode_SubgraphIdentifier(*child, arFunctor);
        return result;
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTBTreePolicy_IterateNode_SubgraphIdentifier

// @f4 0x140804cb0  bsresource/bsresourceentryqueue.h:275
namespace ns_BSResource_EntryBucketQueue_Process_lambda_16c84ab0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct QueueNode {
    uint8_t field_00[0x18];
    QueueNode* next;
};

struct QueueSlot {
    long lock;
    QueueNode* head;
    QueueNode** tail;
};

struct SlotRing {
    QueueSlot slots[32];
    long cursor;
};

struct NodeSink {
    void* target;
};

void BSResource_EntryDBBase_ReleaseEntry_BShkbHkxDB(void* target, QueueNode* node, uint32_t index);

// Takes the next slot of a ring, pops one node under that slot's lock and hands it on; repeats while nodes remain.
void BSResource_EntryBucketQueue_Process_lambda_16c84ab0(SlotRing* ring, NodeSink* aFunctor)
{
    long oldValue;
    do {
        oldValue = ring->cursor;
    } while (_InterlockedCompareExchange(&ring->cursor, (oldValue + 1) & 0x1f, oldValue) != oldValue);

    uint32_t index = oldValue;
    QueueSlot* slot = &ring->slots[index];
    QueueNode* node = 0;
    for (;;) {
        unsigned int spins = 0;
        while (_InterlockedCompareExchange(&slot->lock, 1, 0) != 0) {
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
        QueueNode* first = slot->head;
        bool found;
        if (first) {
            node = first;
            slot->head = first->next;
            first->next = 0;
            found = true;
            if (!slot->head)
                slot->tail = &slot->head;
        } else {
            found = false;
        }
        _mm_mfence();
        _InterlockedExchange(&slot->lock, 0);
        if (!found)
            break;
        BSResource_EntryDBBase_ReleaseEntry_BShkbHkxDB(aFunctor->target, node, index);
    }
}
}   // namespace ns_BSResource_EntryBucketQueue_Process_lambda_16c84ab0

// @f4 0x1408050a0  bscore/BSTArray.inl:102
namespace ns_BSTArray_SubgraphHandle_BSTSmallArrayHeapAllocator_16_ctor_AnimationSystemUtils {
extern uint8_t BSTArrayBase_IAllocatorFunctor_vftable;
extern unsigned char BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_16_vftable[];

void BSTArrayBase_ctor(void*);
bool BSTArrayBase_InitialReserve(void*, const BSTArrayBase::IAllocatorFunctor&, uint32_t, uint32_t) throw();
uint32_t BSTArrayBase_AddUninitialized(void*, BSTArrayBase::IAllocatorFunctor&, uint32_t, uint32_t);

struct Object
{
    uint32_t m0;
    uint8_t pad4[0x4];
    void* m8;
    uint8_t pad10[0x8];
    BSTArrayBase m18;
};

struct Object2
{
    uint32_t m0;
    uint8_t pad4[0x4];
    void* m8;
    uint8_t pad10[0x8];
    uint32_t m18;
};

struct FunctorStorage
{
    void* vtable;
    Object* allocator;
};

Object* BSTArray_SubgraphHandle_BSTSmallArrayHeapAllocator_16_ctor_AnimationSystemUtils(Object* aCopy, Object2* aOther)
{
    FunctorStorage functor;
    aCopy->m0 = 0x80000000;
    BSTArrayBase_ctor(&aCopy->m18);
    functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_16_vftable;
    functor.allocator = aCopy;
    BSTArrayBase_InitialReserve(&aCopy->m18, *(BSTArrayBase::IAllocatorFunctor*)&functor, aOther->m18, 8);

    uint32_t count = aOther->m18;
    void* first;
    if (count == 0)
        first = 0;
    else if ((aOther->m0 & 0x80000000) != 0)
        first = (uint8_t*)aOther + 8;
    else
        first = *(void**)((uint8_t*)aOther + 8);

    void* last = 0;
    if (count != 0)
    {
        void* src;
        if ((aOther->m0 & 0x80000000) != 0)
            src = (uint8_t*)aOther + 8;
        else
            src = *(void**)((uint8_t*)aOther + 8);
        last = (uint8_t*)src + (uint64_t)count * 8;
    }

    if (first != last)
    {
        void* cur = first;
        do
        {
            uint32_t newCount = aCopy->m0 & 0x7fffffff;
            functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_16_vftable;
            functor.allocator = aCopy;
            uint32_t index = BSTArrayBase_AddUninitialized(&aCopy->m18, *(BSTArrayBase::IAllocatorFunctor*)&functor, newCount, 8);
            functor.vtable = &BSTArrayBase_IAllocatorFunctor_vftable;
            if (index != 0xffffffff)
            {
                void* destBase;
                if ((aCopy->m0 & 0x80000000) != 0)
                    destBase = (uint8_t*)aCopy + 8;
                else
                    destBase = *(void**)((uint8_t*)aCopy + 8);
                void* dest = (uint8_t*)destBase + (uint64_t)index * 8;
                if (dest != 0)
                    *(void**)dest = *(void**)cur;
            }
            cur = (uint8_t*)cur + 8;
        } while (cur != last);
    }
    return aCopy;
}
}   // namespace ns_BSTArray_SubgraphHandle_BSTSmallArrayHeapAllocator_16_ctor_AnimationSystemUtils

// @f4 0x1408051c0  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_32_ctor {
void BSTArrayBase_ctor(void*);

void* BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_32_ctor(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x28);
    return apArg1;
}
}   // namespace ns_BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_32_ctor

// @f4 0x1408051f0  bscore/bstbtree.h:1212
namespace ns_BSTBTree_ctor_SubgraphIdentifier {
void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTBTree_ctor_SubgraphIdentifier(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace ns_BSTBTree_ctor_SubgraphIdentifier

// @f4 0x140805240  bscore/bstbtree.h:212
namespace ns_BSTBTreePolicy_ctor_SubgraphIdentifier {
void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTBTreePolicy_ctor_SubgraphIdentifier(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace ns_BSTBTreePolicy_ctor_SubgraphIdentifier

// @f4 0x140805290  bscore/bsthashmap.h:151
namespace ns_BSTHashMapBase_ctor_SubgraphIdentifier {
void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTHashMapBase_ctor_SubgraphIdentifier(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace ns_BSTHashMapBase_ctor_SubgraphIdentifier

// @f4 0x1408052e0  bscore/BSTObjectArena.h:145
namespace ns_BSTObjectArena_ctor_AnimationGraphData {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor_AnimationGraphData(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_ctor_AnimationGraphData

// @f4 0x140805320  bscore/bstscrapset.h:48
namespace ns_BSTScrapSet_SubgraphIdentifier_ctor {
void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTScrapSet_SubgraphIdentifier_ctor(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace ns_BSTScrapSet_SubgraphIdentifier_ctor

// @f4 0x140805370  bscore/BSTSmallArray.inl:165
void BSTArray_SubgraphHandle_BSTSmallArrayHeapAllocator_16_ctor_AnimationSystemUtils(void* apThis);

void* BSTSmallArray_SubgraphHandle_2_ctor_AnimationSystemUtils(void* apThis)
{
	BSTArray_SubgraphHandle_BSTSmallArrayHeapAllocator_16_ctor_AnimationSystemUtils(apThis);
	return apThis;
}

// @f4 0x140805390  bscore/BSTSmallArray.inl:129
namespace ns_BSTSmallArray_BSFixedString_4_ctor {
void BSTArrayBase_ctor(void*);

void* BSTSmallArray_BSFixedString_4_ctor(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x28);
    return apArg1;
}
}   // namespace ns_BSTSmallArray_BSFixedString_4_ctor

// @f4 0x1408054b0  shared/animation/AnimationSystemUtils.cpp:1749
namespace ns_SubBehaviorLoadedQueryFunctor_ctor {
// src: reasoned name. A named value: the name part, then an optional 32-bit value (+0x20, flag +0x24).
struct SubBehaviorLoadedQueryFunctor {
    char name[0x20];   // 00
    uint32_t ePriorityC;    // 20
    bool bLoaded;      // 24
};

void BSTArray_SubgraphHandle_BSTSmallArrayHeapAllocator_16_ctor_AnimationSystemUtils(void* name, const void* source);  // builds the name part

// src: reasoned name (a constructor, written out). Builds the name and takes the value; returns the object.
SubBehaviorLoadedQueryFunctor* SubBehaviorLoadedQueryFunctor_ctor(SubBehaviorLoadedQueryFunctor* object, const void* arHandleContainer, const uint32_t* arePriorityC)
{
    BSTArray_SubgraphHandle_BSTSmallArrayHeapAllocator_16_ctor_AnimationSystemUtils(object->name, arHandleContainer);
    uint32_t taken = *arePriorityC;
    object->bLoaded = true;
    object->ePriorityC = taken;
    return object;
}
}   // namespace ns_SubBehaviorLoadedQueryFunctor_ctor

// @f4 0x140805500  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_32_dtor {
extern "C" {
void BSFixedString_dtor(void* elem);
void BSTSmallArrayHeapAllocatorCore_Deallocate(void* arr);
void BSTArrayBase_dtor(void* member);
}

struct Elem {
    uint8_t bytes[8];
};

struct SmallArr {
    uint32_t cap : 31;
    uint32_t local : 1;
    uint32_t pad04;
    union {
        void* buf;
        uint8_t inlineBuf[32];
    };
    uint32_t size;

    void* Data() { return local ? inlineBuf : buf; }
    void Clear();
};

// Destroys inline or heap elements in a small-buffer array, frees backing storage, and tears down the trailing member.
// src: reasoned name
void SmallArr::Clear() {
    if (Data()) {
        uint32_t n = size;
        Elem* p = (Elem*)Data();
        for (uint32_t i = 0; i < n; ++i) {
            BSFixedString_dtor(&p[i]);
        }
        BSTSmallArrayHeapAllocatorCore_Deallocate(this);
        size = 0;
    }
    BSTArrayBase_dtor(&size);
}
}   // namespace ns_BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_32_dtor

// @f4 0x140805590  bscore/bstbtree.h:237
namespace ns_BSTBTreePolicy_dtor_SubgraphIdentifier {
struct Node {
    uint8_t unk00[0x30];
    union {
        void* children[7];
        Node* next;
    };
    uint32_t count;
};

struct Tree;
extern "C" void BSTBTreePolicy_ClearNode_SubgraphIdentifier(Tree* self, void** child, void* scratch, bool flag);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(Tree* self, void* node);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(Tree* self);

struct Tree {
    uint64_t unk00;
    uint32_t size;
    int32_t cap;
    Node* root;
    Node* freeList;

    void BSTBTreePolicy_dtor_SubgraphIdentifier();
};

void Tree::BSTBTreePolicy_dtor_SubgraphIdentifier() {
    Node* r = root;
    if (r != nullptr) {
        uint32_t n = r->count;
        if (n != 0) {
            void** p = r->children;
            uint32_t scratch;
            do {
                BSTBTreePolicy_ClearNode_SubgraphIdentifier(this, p, &scratch, true);
                ++p;
            } while (--n != 0);
            BSTBTreePolicy_ClearNode_SubgraphIdentifier(this, p, &scratch, true);
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, r);
        cap -= 6;
    }
    root = nullptr;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    for (Node* cur = freeList; cur != nullptr; ) {
        Node* p = cur;
        cur = cur->next;
        BSTObjectArenaScrapAlloc_Deallocate(this, p);
    }
    size = 0;
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace ns_BSTBTreePolicy_dtor_SubgraphIdentifier

// @f4 0x140805660  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_dtor_AnimationGraphData {
extern "C" void BSFixedString_dtor(void* str);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* q);

struct FixedStr {
    void* data;
    ~FixedStr() {
        BSFixedString_dtor(this);
    }
};

struct Item {
    uint64_t unk00;
    FixedStr str1;
    FixedStr str2;
    uint8_t unk18[0x18];
};

struct Page {
    Item items[32];
    Page* next;
};

struct ChunkQueue {
    uint64_t unk00;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Item* headPtr;
    Item* curItem;
    uint32_t count;

    void PopFrontPage(Page* cur, Page* next) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        head = next;
    }

    ~ChunkQueue();
};

// Destroys remaining dual-string items and frees active and free-list pages.
// src: reasoned name
ChunkQueue::~ChunkQueue() {
    while (count != 0) {
        curItem->~Item();
        Page* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    while (freeList != NULL) {
        Page* next = freeList->next;
        BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
        freeList = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace ns_BSTObjectArena_dtor_AnimationGraphData

// @f4 0x1408057c0
namespace ns_SubBehaviorLoadedQueryFunctor_dtor {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x10 bytes inline (count after the inline space).
struct SubBehaviorLoadedQueryFunctor : public BSTSmallArrayHeapAllocator<0x10>, public BSTArrayBase {
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(void* allocator);      // frees the heap block of a small array
void BSTArrayBase_dtor(BSTArrayBase* base);  // BSTArrayBase's destructor

// src: reasoned name (BSTSmallArray<T>::~BSTSmallArray, one instance of the template, written out as a free
// function; the items need no destructor). Frees the heap block when there is one, then runs the base destructor.
void SubBehaviorLoadedQueryFunctor_dtor(SubBehaviorLoadedQueryFunctor* array)
{
    void* data = (array->capacityAndFlag & 0x80000000) ? array->inlineData : array->heapData;
    if (data) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(array);
        array->size = 0;
    }
    BSTArrayBase_dtor(array);
}
}   // namespace ns_SubBehaviorLoadedQueryFunctor_dtor

// @f4 0x140805800
namespace ns_AnimationGraphData_WeightedClipData_dtor {

// Object holding two released slots at +0x08 and +0x10.
struct WeightedClipData
{
    void*   ulIdentifier;    // +0x00
    BSFixedString ClipGeneratorName;    // +0x08
    BSFixedString AnimationFilename;   // +0x10
};

void BSFixedString_dtor(BSFixedString* slot);

// Releases both held references, the second one in tail position.
void AnimationGraphData_WeightedClipData_dtor(WeightedClipData* self)
{
    BSFixedString_dtor(&self->AnimationFilename);
    return BSFixedString_dtor(&self->ClipGeneratorName);
}
}   // namespace ns_AnimationGraphData_WeightedClipData_dtor

// @f4 0x1408058b0  gamebryo/corelibs/nimain/NiQuaternion.inl:38
namespace ns_NiQuaternion_operator_mul_AnimationSystemUtils {
extern "C" void* NiQuaternion_operator_mul_assign(void*, const void*);

struct NiQuaternion
{
    int m_fW;
    int m_fX;
    int m_fY;
    int m_fZ;

    NiQuaternion NiQuaternion_operator_mul_AnimationSystemUtils(const NiQuaternion& q) const;
};

NiQuaternion NiQuaternion::NiQuaternion_operator_mul_AnimationSystemUtils(const NiQuaternion& q) const
{
    NiQuaternion qtemp;
    qtemp.m_fW = m_fW;
    qtemp.m_fX = m_fX;
    qtemp.m_fY = m_fY;
    qtemp.m_fZ = m_fZ;
    return *(NiQuaternion*)NiQuaternion_operator_mul_assign(&qtemp, &q);
}
}   // namespace ns_NiQuaternion_operator_mul_AnimationSystemUtils

// @f4 0x140805960  bscore/bstscrapset.h:125
namespace ns_BSTScrapSet_SetForEachConstShimFunctor_lambda_d21a29df_operator_call {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    unsigned char m0; // +0x0
};

extern void* BSTSingletonSDMBase_pinstanceS_AnimationClipDataSingleton;
extern void* spQueuedAnimationTextData;
unsigned char AnimationClipDataSingleton_ContainsSubgraphAndOffsetData(void*, void*);
unsigned char AnimationClipDataSingleton_QueueSubgraphAndOffsetData(void*, void*, void*);

// src: PC_PDB_2019 names this the operator() of BSTScrapSet<SubgraphIdentifier>::SetForEachConstShimFunctor for a
// lambda, which has no name a source can spell, so the placeholder stays
int BSTScrapSet_SetForEachConstShimFunctor_lambda_d21a29df_operator_call(Object* apArg1, void* akKey)
{
    Object2* value = apArg1->m0;
    if ((AnimationClipDataSingleton_ContainsSubgraphAndOffsetData(BSTSingletonSDMBase_pinstanceS_AnimationClipDataSingleton, akKey)) == 0)
    {
        int value2;
        if ((AnimationClipDataSingleton_QueueSubgraphAndOffsetData(BSTSingletonSDMBase_pinstanceS_AnimationClipDataSingleton, akKey, spQueuedAnimationTextData)) == 0 && value->m0->m0 == 0)
        {
            value2 = 0;
        }
        else
        {
            value2 = 1;
        }
        value->m0->m0 = value2;
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTScrapSet_SetForEachConstShimFunctor_lambda_d21a29df_operator_call

// @f4 0x1408059c0  shared/animation/animationsystemutils_visitor.h:38
namespace ns_AnimationSystemUtils_VisithkbGraphFunctor_operator_call_GetSyncInfoFunctor {
extern unsigned __int64 BShkbAnimationGraph_GraphTypeName;

struct LocalSyncInfo
{
    char pad00[0x40];
    float fCurrentTime;
    float fTimeMultiplier;
    float fDuration;
};
struct GetSyncInfoFunctor { LocalSyncInfo* SyncInfo; };
struct ProjectDBData
{
    char pad00[0xd8];
    char EventNamesA;
};
struct AnimationGraph
{
    char pad00[0x1c8];
    char CharacterInstance;
    char pad01[0x370 - 0x1c8 - 1];
    ProjectDBData* pProjectDBData;
};
struct SmartPointer { AnimationGraph* pPtr; };
struct Visitor { GetSyncInfoFunctor* rFunctor; };

extern "C" unsigned __int64* BShkbAnimationGraph_GetGraphTypeImpl(AnimationGraph* graph);
extern "C" void BShkbUtils_GetActiveSyncInfo(char* characterInstance, char* eventNames, float* currentTime, float* timeMultiplier, float* duration, void* syncInfo);

int AnimationSystemUtils_VisithkbGraphFunctor_operator_call_GetSyncInfoFunctor(Visitor* visitor, SmartPointer* aspGraph)
{
    int result = 1;
    if (aspGraph->pPtr != 0)
    {
        unsigned __int64* typeInfo = BShkbAnimationGraph_GetGraphTypeImpl(aspGraph->pPtr);
        unsigned __int64 expectedType = BShkbAnimationGraph_GraphTypeName;
        if (*typeInfo == expectedType)
        {
            ProjectDBData* projectDBData = aspGraph->pPtr->pProjectDBData;
            GetSyncInfoFunctor* functor = visitor->rFunctor;
            if (projectDBData != 0 && &projectDBData->EventNamesA != 0)
            {
                BShkbUtils_GetActiveSyncInfo(&aspGraph->pPtr->CharacterInstance,
                              &projectDBData->EventNamesA,
                              &functor->SyncInfo->fCurrentTime,
                              &functor->SyncInfo->fTimeMultiplier,
                              &functor->SyncInfo->fDuration,
                              functor->SyncInfo);
            }
            result = 0;
        }
    }
    return result;
}
}   // namespace ns_AnimationSystemUtils_VisithkbGraphFunctor_operator_call_GetSyncInfoFunctor

// @f4 0x140805a50  shared/animation/animationsystemutils_visitor.h:38
namespace ns_AnimationSystemUtils_VisithkbGraphFunctor_operator_call_GraphInTransitionFunctor {
enum ForEachResult
{
    FOREACH_STOP = 0,
    FOREACH_CONTINUE = 1
};


namespace BShkbUtils
{
    bool IsGraphInTransition(const hkbCharacter& arCharacter);
}

struct HkClassInfo
{
    void* type;
};

class BShkbAnimationGraph
{
public:
    char pad000[0x1c8];
    hkbCharacter characterInstance;     // 0x1c8
};

extern void* BShkbAnimationGraph_GraphTypeName;
HkClassInfo* BShkbAnimationGraph_GetGraphTypeImpl(BShkbAnimationGraph* apGraph);

struct BSTSmartPointer_BShkbAnimationGraph
{
    BShkbAnimationGraph* pPtr;
};

struct LocalGraphInTransitionFunctor
{
    bool bInTransition;
    void operator()(const BShkbAnimationGraph& arGraph)
    {
        bInTransition = bInTransition || BShkbUtils::IsGraphInTransition(arGraph.characterInstance);
    }
};

struct LocalVisithkbGraphFunctor
{
    LocalGraphInTransitionFunctor& rFunctor;

    ForEachResult AnimationSystemUtils_VisithkbGraphFunctor_operator_call_GraphInTransitionFunctor(const BSTSmartPointer_BShkbAnimationGraph& aspGraph) const;
};

// src: PC_PDB_2019 0x140805a50 (AnimationSystemUtils::VisithkbGraphFunctor<`anonymous namespace'::GraphInTransitionFunctor>::operator())
ForEachResult LocalVisithkbGraphFunctor::AnimationSystemUtils_VisithkbGraphFunctor_operator_call_GraphInTransitionFunctor(const BSTSmartPointer_BShkbAnimationGraph& aspGraph) const
{
    if (aspGraph.pPtr && BShkbAnimationGraph_GetGraphTypeImpl(aspGraph.pPtr)->type == BShkbAnimationGraph_GraphTypeName)
        rFunctor(*aspGraph.pPtr);
    return FOREACH_CONTINUE;
}
}   // namespace ns_AnimationSystemUtils_VisithkbGraphFunctor_operator_call_GraphInTransitionFunctor

// @f4 0x140805ac0  shared/animation/animationsystemutils_visitor.h:28
namespace ns_AnimationSystemUtils_VisithkbGraphFunctor_operator_call_SubBehaviorLoadedQueryFunctor {
struct UnkTyped
{
    void* type;  // 00
};

struct UnkOwner
{
    void* handler;  // 00
};

extern void* BShkbAnimationGraph_GraphTypeName;

UnkTyped* BShkbAnimationGraph_GetGraphTypeImpl(void* object);
int SubBehaviorLoadedQueryFunctor_operator_call(void* handler, void* object, UnkTyped* typed);
int AnimationSystemUtils_VisithkbGraphFunctor_operator_call_SubBehaviorLoadedQueryFunctor(UnkOwner* owner, void** aspGraph)
{
    int result = 1;
    if (*aspGraph)
    {
        UnkTyped* typed = BShkbAnimationGraph_GetGraphTypeImpl(*aspGraph);
        if (typed->type == BShkbAnimationGraph_GraphTypeName)
        {
            result = SubBehaviorLoadedQueryFunctor_operator_call(owner->handler, *aspGraph, typed);
        }
    }
    return result;
}
}   // namespace ns_AnimationSystemUtils_VisithkbGraphFunctor_operator_call_SubBehaviorLoadedQueryFunctor

// @f4 0x140805b20  shared/animation/animationsystemutils_visitor.h:28
namespace ns_AnimationSystemUtils_VisithkbGraphFunctor_operator_call_SubBehaviorReleaseFunctor {
struct UnkTyped
{
    void* type;  // 00
};

struct UnkOwner
{
    void* handler;  // 00
};

extern void* BShkbAnimationGraph_GraphTypeName;

UnkTyped* BShkbAnimationGraph_GetGraphTypeImpl(void* object);
int SubBehaviorReleaseFunctor_operator_call_AnimationSystemUtils(void* handler, void* object, UnkTyped* typed);
int AnimationSystemUtils_VisithkbGraphFunctor_operator_call_SubBehaviorReleaseFunctor(UnkOwner* owner, void** aspGraph)
{
    int result = 1;
    if (*aspGraph)
    {
        UnkTyped* typed = BShkbAnimationGraph_GetGraphTypeImpl(*aspGraph);
        if (typed->type == BShkbAnimationGraph_GraphTypeName)
        {
            result = SubBehaviorReleaseFunctor_operator_call_AnimationSystemUtils(owner->handler, *aspGraph, typed);
        }
    }
    return result;
}
}   // namespace ns_AnimationSystemUtils_VisithkbGraphFunctor_operator_call_SubBehaviorReleaseFunctor

// @f4 0x140805b80  shared/animation/animationsystemutils_visitor.h:38
namespace ns_AnimationSystemUtils_VisithkbGraphFunctor_operator_call_WillEventChangeStateFunctor {
extern "C" void** BShkbAnimationGraph_GetGraphTypeImpl(void* object);
extern "C" bool BShkbUtils_WillEventChangeState(void* map, void* key, void* value);
extern "C" void* BShkbAnimationGraph_GraphTypeName;

struct Target
{
    uint8_t m_auGap000[0x1c8];
    uint8_t m_kMap1c8[1];     // 0x1c8
    uint8_t m_auGap1c9[0x1a7];
    void* m_pField370;        // 0x370
};

struct Owner
{
    void* m_pKey;       // 0x00
    uint8_t* m_pFlag;   // 0x08
};

struct Self
{
    Owner* m_pOwner;  // 0x00
};

int AnimationSystemUtils_VisithkbGraphFunctor_operator_call_WillEventChangeStateFunctor(Self* self, Target** aspGraph)
{
    int result = 1;
    Target* target = *aspGraph;
    if (target)
    {
        if (*BShkbAnimationGraph_GetGraphTypeImpl(target) == BShkbAnimationGraph_GraphTypeName)
        {
            Target* target2 = *aspGraph;
            Owner* owner = self->m_pOwner;
            void* field = target2->m_pField370;
            if (field)
            {
                void* sub = (uint8_t*)field + 0xa8;
                if (sub)
                {
                    int result = BShkbUtils_WillEventChangeState(target2->m_kMap1c8, sub, owner->m_pKey);
                    *owner->m_pFlag = result;
                }
            }
            result = 0;
        }
    }
    return result;
}
}   // namespace ns_AnimationSystemUtils_VisithkbGraphFunctor_operator_call_WillEventChangeStateFunctor

// @f4 0x140805c00  shared/animation/animationsystemutils_visitor.h:38
namespace ns_AnimationSystemUtils_VisithkbGraphFunctor_lambda_a3494641_operator_call {
// src: reasoned name unknown; kept as the placeholder.

struct Captures {
    uint8_t* result;
    void* arg1;
    void* arg2;
};

struct Visitor {
    Captures* captures;
    uint32_t AnimationSystemUtils_VisithkbGraphFunctor_lambda_a3494641_operator_call(void** item);
};

void** BShkbAnimationGraph_GetGraphTypeImpl(void* obj);
bool BShkbAnimationGraph_GetCurrentSpeedContourData(void* obj, void* arg1, void* arg2);
extern void* BShkbAnimationGraph_GraphTypeName;

// Visits one item: when its kind record matches the global kind, stores the
// query result and stops (returns 0); otherwise continues (returns 1).
uint32_t Visitor::AnimationSystemUtils_VisithkbGraphFunctor_lambda_a3494641_operator_call(void** aspGraph)
{
    uint32_t keepGoing = 1;
    if (*aspGraph) {
        void** kind = BShkbAnimationGraph_GetGraphTypeImpl(*aspGraph);
        if (*kind == BShkbAnimationGraph_GraphTypeName) {
            Captures* c = captures;
            uint32_t found = BShkbAnimationGraph_GetCurrentSpeedContourData(*aspGraph, c->arg1, c->arg2);
            *c->result = (uint8_t)found;
            keepGoing = 0;
        }
    }
    return keepGoing;
}
}   // namespace ns_AnimationSystemUtils_VisithkbGraphFunctor_lambda_a3494641_operator_call

// @f4 0x140805c70  shared/animation/AnimationSystemUtils.cpp:793
namespace ns_GetSyncInfoFunctor_operator_call {
uint64_t BShkbUtils_GetActiveSyncInfo(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

uint32_t GetSyncInfoFunctor_operator_call(uint64_t arg1, uint64_t arGraph)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arGraph + 0x370);
    if (value1 == 0) {
        return BSContainer::Stop;
    }
    if (value1 + 0xd8 == 0) {
        return BSContainer::Stop;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    BShkbUtils_GetActiveSyncInfo(arGraph + 0x1c8, value1 + 0xd8, value2 + 0x40, value2 + 0x44, value2 + 0x48, value2);
    return BSContainer::Stop;
}
}   // namespace ns_GetSyncInfoFunctor_operator_call

// @f4 0x140805cc0  shared/animation/AnimationSystemUtils.cpp:1238
// src: reasoned name. An element whose part at +0x1c8 is tested.
struct TestedPartOwner {
    char unk000[0x1c8];
    char part[8];  // 1C8
};

bool BShkbUtils_IsGraphInTransition(void* part);  // the test

// src: reasoned name. A visitor remembering whether any element passed.
struct AnyPartVisitor {
    bool any;  // 00
};

// src: reasoned name (one instance of a visitor template). Remembers whether any element's part passes the test;
// always asks for the next one.
uint32_t GraphInTransitionFunctor_operator_call(AnyPartVisitor* visitor, TestedPartOwner* element)
{
    visitor->any = visitor->any || BShkbUtils_IsGraphInTransition(element->part);
    return 1;
}

// @f4 0x140805d10  shared/animation/AnimationSystemUtils.cpp:1755
namespace ns_SubBehaviorLoadedQueryFunctor_operator_call {
struct SmallArr {
    uint32_t capacity;
    uint32_t unk04;
    union {
        uint64_t* heap;
        uint64_t local[2];
    };
    BSTArrayBase base;
    uint32_t unk1C;
    uint32_t unk20;
    uint8_t flag24;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSBehaviorGraphSwapSingleton;
extern int32_t BSBehaviorGraphSwapSingleton_IsSubGraphLoaded(void* mgr, void* arg2, uint64_t* elem, uint32_t* p20);

uint32_t SubBehaviorLoadedQueryFunctor_operator_call(SmallArr* arr, void* arAnimGraph) {
    bool done = false;
    for (uint32_t i = 0; i < arr->base.size && !done; ++i) {
        uint64_t* d = (arr->capacity & 0x80000000) ? arr->local : arr->heap;
        int32_t res = BSBehaviorGraphSwapSingleton_IsSubGraphLoaded(BSTSingletonSDMBase_pinstanceS_BSBehaviorGraphSwapSingleton, arAnimGraph, &d[i], &arr->unk20);
        done = (res != 0);
        if (res == 2) {
            uint32_t size = arr->base.size;
            uint32_t count = 1;
            uint32_t rem = size - i - 1;
            if (rem < count) {
                count = rem;
            }
            uint32_t src = size - count;
            uint64_t* d2 = (arr->capacity & 0x80000000) ? arr->local : arr->heap;
            arr->base.MoveItems(d2, i, src, count, sizeof(uint64_t));
            arr->base.size--;
        } else if (res == 1) {
            arr->flag24 = 0;
        }
    }
    return arr->flag24 != 0;
}
}   // namespace ns_SubBehaviorLoadedQueryFunctor_operator_call

// @f4 0x140805e10  shared/animation/AnimationSystemUtils.cpp:1815
namespace ns_SubBehaviorReleaseFunctor_operator_call_AnimationSystemUtils {
// src: PC_PDB_2019 0x140805e10

namespace BSContainer {
enum ForEachResult {
    kContinue = 1,
    kStop = 0
};
}


struct SubgraphIdentifier {
    void* pData;
};


extern "C" void SubgraphIdentifier_ctor_BSSubGraphDataTypes(SubgraphIdentifier* identifier);

class BSBehaviorGraphSwapSingleton {
public:
    bool ReleaseSubGraph(BShkbAnimationGraph& graph,
                         SubgraphHandle const& handle,
                         SubgraphIdentifier& identifier,
                         bool remove);
};

extern BSBehaviorGraphSwapSingleton* BSTSingletonSDMBase_pinstanceS_BSBehaviorGraphSwapSingleton;

struct SubBehaviorArray {
    uint32_t capacity;
    union {
        void* heapBuffer;
        char inlineBuffer[8];
    };
    uint64_t allocatorPad;
    BSTArrayBase base;

    void* Data() {
        return (capacity & 0x80000000u) ? inlineBuffer : heapBuffer;
    }
};

namespace {
struct SubBehaviorReleaseFunctor {
    BSContainer::ForEachResult operator()(BShkbAnimationGraph& arAnimGraphC);

    SubBehaviorArray* pArray;
};
}

BSContainer::ForEachResult SubBehaviorReleaseFunctor::operator()(BShkbAnimationGraph& arAnimGraphC)
{
    SubgraphIdentifier identifier;
    SubgraphIdentifier_ctor_BSSubGraphDataTypes(&identifier);

    uint32_t index = 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    if (index < pArray->base.size) {
        do {
            if (identifier.pData != 0)
                break;
            SubgraphHandle const& handle = ((SubgraphHandle*)pArray->Data())[index];
            if (BSTSingletonSDMBase_pinstanceS_BSBehaviorGraphSwapSingleton->ReleaseSubGraph(arAnimGraphC, handle, identifier, true)) {
                uint32_t count = pArray->base.size;
                uint32_t moveCount = 1;
                uint32_t tail = count - index - 1;
                if (tail < moveCount)
                    moveCount = tail;
                uint32_t sourceIndex = count - moveCount;
                BSTArrayBase* base = &pArray->base;
                base->MoveItems(pArray->Data(), index, sourceIndex, moveCount, sizeof(SubgraphHandle));
                --base->size;
            } else {
                ++index;
            }
        } while (index < pArray->base.size);
    }

    return result;
}
}   // namespace ns_SubBehaviorReleaseFunctor_operator_call_AnimationSystemUtils

// @f4 0x140805f10  shared/animation/AnimationSystemUtils.cpp:204
namespace ns_WillEventChangeStateFunctor_operator_call {
struct Sub
{
    int dummy;
};

struct Inner
{
    char pad00[0xa8];
    Sub sub;          // 0xa8
};

struct Object
{
    char pad000[0x1c8];
    char field1c8[0x370 - 0x1c8];
    Inner* inner;     // 0x370
};

struct Context
{
    void* context;              // 0x00
    char* result;               // 0x08
};

uint8_t BShkbUtils_WillEventChangeState(void* field, Sub* sub, void* context);

int WillEventChangeStateFunctor_operator_call(Context* self, Object* arGraph)
{
    Inner* inner = arGraph->inner;
    if (inner)
    {
        Sub* sub = &inner->sub;
        if (sub)
            *self->result = BShkbUtils_WillEventChangeState(arGraph->field1c8, sub, self->context);
    }
    return BSContainer::Stop;
}
}   // namespace ns_WillEventChangeStateFunctor_operator_call

// @f4 0x140805f60  gamebryo/corelibs/nimain/NiQuaternion.inl:44
namespace ns_NiQuaternion_operator_mul_assign {
class NiQuaternion
{
public:
    NiQuaternion& operator*=(NiQuaternion const& q);

    float m_fW;
    float m_fX;
    float m_fY;
    float m_fZ;
};

// src: PC_PDB_2019 0x140805f60
NiQuaternion& NiQuaternion::operator*=(NiQuaternion const& q)
{
    float t3 = m_fW * q.m_fW - m_fX * q.m_fX - m_fY * q.m_fY - m_fZ * q.m_fZ;
    float t0 = m_fW * q.m_fX + q.m_fW * m_fX + m_fY * q.m_fZ - m_fZ * q.m_fY;
    float t1 = m_fW * q.m_fY + m_fY * q.m_fW + m_fZ * q.m_fX - q.m_fZ * m_fX;
    float t2 = m_fW * q.m_fZ + m_fZ * q.m_fW + q.m_fY * m_fX - m_fY * q.m_fX;
    m_fW = t3;
    m_fX = t0;
    m_fY = t1;
    m_fZ = t2;
    return *this;
}
}   // namespace ns_NiQuaternion_operator_mul_assign

// @f4 0x1408060a0
namespace ns_BGSAnimationSubGraphDataSingleton_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BGSAnimationSubGraphDataSingleton_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSAnimationSubGraphDataSingleton_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BGSAnimationSubGraphDataSingleton_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BGSAnimationSubGraphDataSingleton_scalar_deleting_dtor

// @f4 0x140806100
namespace ns_AnimationGraphData_WeightedClipData_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: reasoned name. An object seen only as the parts its destructor destroys.
struct WeightedClipData {
    char unk000[0x8];
    char part008[8];  // 8
    char part010[8];  // 10
};

void BSFixedString_dtor(void* part);  // destroys a member

// src: reasoned name (a scalar deleting destructor, written out). Destroys the member at +0x10, the member at +0x8,
// then returns the memory to the engine heap when bit 0 of flags is set.
void* AnimationGraphData_WeightedClipData_scalar_deleting_dtor(WeightedClipData* object, unsigned int flags)
{
    BSFixedString_dtor(object->part010);
    BSFixedString_dtor(object->part008);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AnimationGraphData_WeightedClipData_scalar_deleting_dtor

// @f4 0x140806200  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_AnimationSystemUtils {
// A BSTArray of 0x20-byte items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapArray20 : public BSScrapArrayAllocator, public BSTArrayBase {
};

// src: reasoned name (BSScrapArray<T>::AddUninitialized, one instance of the template). Makes room for one more
// 0x20-byte item through the scrap allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized_AnimationSystemUtils(ScrapArray20* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, 0x20);
}
}   // namespace ns_BSTArray_AddUninitialized_AnimationSystemUtils

// @f4 0x140806240  bscore/BSTArray.inl:731
namespace ns_BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_32_AddUninitialized {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x20 bytes inline (count after the inline space).
struct SmallArray20 : public BSTSmallArrayHeapAllocator<0x20>, public BSTArrayBase {
};

// src: reasoned name (BSTSmallArray<T>::AddUninitialized, one instance of the template). Makes room for one more
// 0x8-byte item through the small-array allocator's functor and returns its index, or -1.
uint32_t BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_32_AddUninitialized(SmallArray20* array)
{
    uint32_t capacity = array->capacityAndFlag & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x20>> allocator(array);
    return array->AddUninitialized(allocator, capacity, 0x8);
}
}   // namespace ns_BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_32_AddUninitialized

// @f4 0x140806280  bscore/BSTObjectArena.h:554
// src: reasoned name. A block of a chunked queue: 0x200 bytes of items, then the link to the next block.
struct QueueBlock200 {
    char items[0x200];    // 000
    QueueBlock200* next;  // 200
};

// src: reasoned name. A position in a chunked queue: the item pointer and the block it lies in (null for "at the
// read position").
struct QueuePosition {
    QueuePosition(char* item, QueueBlock200* block) : item(item), block(block) {}

    char* item;            // 00
    QueueBlock200* block;  // 08
};

// src: reasoned name. A chunked queue of 0x200-byte blocks.
struct ChunkedQueue200 {
    void* unk00;           // 00
    QueueBlock200* first;  // 08
    void* unk10;           // 10
    QueueBlock200* last;   // 18
    void* unk20;           // 20
    char* readPosition;    // 28
    char* writePosition;   // 30
};

class ChunkedQueue200Reader : public ChunkedQueue200 {
public:
    QueuePosition BSTObjectArena_Begin_BSFixedString_float();

    // The read position, moved on to the next block when it sits at the end of the last one.
    char* ReadStart() const
    {
        char* item = readPosition;
        if (last) {
            char* end = last->items + sizeof(last->items);
            if (item >= end && last->next) {
                item = reinterpret_cast<char*>(last->next);
            }
        }
        return item;
    }
};

// src: reasoned name (one instance of a chunked-queue template; the class exists only to make it a member). The
// position to start reading from: when nothing is queued it is the read position, moved on to the next block when
// it sits at the end of the last one; otherwise the write position in the first block.
QueuePosition ChunkedQueue200Reader::BSTObjectArena_Begin_BSFixedString_float()
{
    return writePosition == readPosition ? QueuePosition(ReadStart(), 0)
                                         : QueuePosition(first ? writePosition : 0, first);
}

// @f4 0x1408062f0  bscore/BSTObjectArena.h:554
namespace ns_BSTObjectArena_Begin_AnimationGraphData {
struct Page
{
    unsigned char data[0x600];
    Page* next;
};

class PagedBuffer
{
public:
    unsigned char* StartPosition() const
    {
        unsigned char* where = start;
        if (page && where >= page->data + 0x600 && page->next)
            where = page->next->data;
        return where;
    }

    Position BSTObjectArena_Begin_AnimationGraphData() const;

    unsigned char unknown000[0x8];
    void* owner;
    unsigned char unknown010[0x8];
    Page* page;
    unsigned char unknown020[0x8];
    unsigned char* start;
    unsigned char* current;
};

Position PagedBuffer::BSTObjectArena_Begin_AnimationGraphData() const
{
    return current == start ? Position(StartPosition(), 0) : Position(owner ? current : 0, owner);
}
}   // namespace ns_BSTObjectArena_Begin_AnimationGraphData

// @f4 0x140806360  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_32_Clear {
extern "C" {
void BSFixedString_dtor(void* elem);
void BSTSmallArrayHeapAllocatorCore_Deallocate(void* arr);
}

struct Elem {
    uint8_t raw[0x8];
    ~Elem() { BSFixedString_dtor(this); }
};

struct SmallArr {
    uint32_t cap : 31;
    uint32_t local : 1;
    uint32_t pad04;
    union {
        void* heapPtr;
        uint8_t inlineBuf[0x20];
    };
    uint32_t size;

    Elem* Data() {
        return local ? (Elem*)inlineBuf : (Elem*)heapPtr;
    }

    static __forceinline void DestroyItems(Elem* p, uint32_t count) {
        for (size_t i = count; i > 0; --i) {
            p->~Elem();
            ++p;
        }
    }

    void ClearElements(bool freeMem);
};

// Destroys elements in inline-or-heap small array storage and optionally frees buffer.
// src: reasoned name
void SmallArr::ClearElements(bool abFreeMemory) {
    if (Data()) {
        uint32_t n = size;
        Elem* p = Data();
        if (n) {
            DestroyItems(p, n);
        }
        if (abFreeMemory) {
            BSTSmallArrayHeapAllocatorCore_Deallocate(this);
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_32_Clear

// @f4 0x1408063e0  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_Clear_AnimationGraphData {
extern "C" void BSFixedString_dtor(void* str);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);

struct Str {
    void* ptr;

    ~Str() {
        BSFixedString_dtor(this);
    }
};

struct Item {
    uint64_t unk00;
    Str s08;
    Str s10;
    uint64_t unk18[3];
};

struct Page {
    Item items[32];
    Page* next;
};

struct ChunkQueue {
    uint64_t unk00;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Item* headPtr;
    Item* curItem;
    uint32_t count;

    void PopFrontPage(Page* cur, Page* next, bool freePages) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        if (freePages) {
            BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        } else {
            cur->next = freeList;
            freeList = head;
        }
        head = next;
    }

    void Clear(bool freePages);
};

// Destroys remaining string-pair items and clears or frees backing queue pages.
// src: reasoned name
void ChunkQueue::Clear(bool abFreeMemory) {
    while (count != 0) {
        curItem->~Item();
        Page* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next, abFreeMemory);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next, abFreeMemory);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    if (abFreeMemory) {
        while (freeList != NULL) {
            Page* next = freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
            freeList = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_Clear_AnimationGraphData

// @f4 0x140806540  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_ClearFront_AnimationGraphData {
// src: modding community (BSFixedString: one pooled string handle).
struct PooledStringHandle {
    void* handle;  // 00
};

void BSFixedString_dtor(PooledStringHandle* string);  // BSFixedString's destructor

// src: reasoned name. One 0x30-byte entry of the stack: two names at +0x10 and +0x8.
struct NamedStackEntry30 {
    char unk00[0x8];
    PooledStringHandle name08;  // 08
    PooledStringHandle name10;  // 10
    char unk18[0x18];
};

// src: reasoned name. A stack of entries kept in 0x600-byte blocks: the block at +0x8, the top at +0x30 and
// the count at +0x38.
struct NamedEntryStack30 {
    char unk00[0x8];
    char* block;  // 08
    char unk10[0x20];
    NamedStackEntry30* top;  // 30
    uint32_t count;  // 38
};

void BSTObjectArena_RemoveHeadPage_AnimationGraphData(NamedEntryStack30* stack, bool flag);  // moves to the next block

// src: reasoned name (one instance of a pop template). Destroys the top entry's names, steps past it (moving to the
// next block at the end of this one) and counts one entry less.
void BSTObjectArena_ClearFront_AnimationGraphData(NamedEntryStack30* stack, bool abFreeMemory)
{
    NamedStackEntry30* entry = stack->top;
    BSFixedString_dtor(&entry->name10);
    BSFixedString_dtor(&entry->name08);
    stack->top = reinterpret_cast<NamedStackEntry30*>(reinterpret_cast<char*>(stack->top) + 0x30);
    if (reinterpret_cast<char*>(stack->top) >= stack->block + 0x600) {
        BSTObjectArena_RemoveHeadPage_AnimationGraphData(stack, abFreeMemory);
    }
    --stack->count;
}
}   // namespace ns_BSTObjectArena_ClearFront_AnimationGraphData

// @f4 0x1408065a0  bscore/bstbtree.h:401
namespace ns_BSTBTreePolicy_ClearImpl_SubgraphIdentifier {
extern void BSTBTreePolicy_ClearNode_SubgraphIdentifier(void* self, void* a2, uint32_t* a3, bool flag);
extern void BSTObjectArenaScrapAlloc_Deallocate(void* self, void* node);

void BSTBTreePolicy_ClearImpl_SubgraphIdentifier(void* self, bool freeNodes)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t dummy;
    BSTBTreePolicy_ClearNode_SubgraphIdentifier(self, base + 0x10, &dummy, freeNodes);
    if (freeNodes) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x18); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x30);
            BSTObjectArenaScrapAlloc_Deallocate(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x8) = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearImpl_SubgraphIdentifier

// @f4 0x140806670  bscore/bstbtree.h:1122
namespace ns_BSTBTreePolicy_DeleteNode_SubgraphIdentifier {
void BSTObjectArenaScrapAlloc_Deallocate(void);

void BSTBTreePolicy_DeleteNode_SubgraphIdentifier(void* apArg1, void* apNode, uint8_t abFreeMemory)
{
    void* obj = apArg1;
    if (abFreeMemory != 0)
    {
        BSTObjectArenaScrapAlloc_Deallocate();
        *((int32_t*)((uintptr_t)obj + 0xc)) -= 6;
    }
    else
    {
        void* value = *((void**)((uintptr_t)obj + 0x18));
        *((int32_t*)((uintptr_t)apNode + 0x68)) = 0;
        *((void**)((uintptr_t)apNode + 0x30)) = value;
        *((void**)((uintptr_t)obj + 0x18)) = apNode;
    }
}
}   // namespace ns_BSTBTreePolicy_DeleteNode_SubgraphIdentifier

// @f4 0x140806710  bscore/BSTArray.inl:1452
namespace ns_BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_32_DestructItems {
// Destroys the fixed string at `item`.
void BSFixedString_dtor(BSFixedString* item);

// An array of fixed strings whose block lives either on the heap or,
// for small arrays, in storage embedded right after the size. The top bit of
// `capacity` is set while the block is the embedded one.
class BSFixedStringArray {
public:
    void DestroyRange(uint32_t first, uint32_t count);

    uint32_t capacity;
    uint32_t size;
    void* heapBlock;
};

// BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_32_DestructItems  // src: reasoned name
// Destroys `count` elements starting at element `first`.
void BSFixedStringArray::DestroyRange(uint32_t aiStartIndex, uint32_t aiCount)
{
    BSFixedString* base = (capacity & 0x80000000u) != 0
        ? (BSFixedString*)((char*)this + 8)
        : (BSFixedString*)heapBlock;

    uint64_t index = aiStartIndex;
    BSFixedString* item = &base[index];
    if (aiCount != 0)
    {
        uint64_t remaining = aiCount;
        do
        {
            BSFixedString_dtor(item);
            item++;
        } while (--remaining != 0);
    }
}
}   // namespace ns_BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_32_DestructItems

// @f4 0x1408069c0  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_InitSDM_AnimationClipDataSingleton {
struct LazyStatic;
struct LazyResult;

LazyResult* AnimationClipDataSingleton_ctor(LazyStatic* object);  // sets up the static object and returns what it provides

extern LazyStatic BSTSingletonSDMOpStaticBuffer_AnimationClipDataSingleton_QBuffer_cBuffer;   // the static object
extern LazyResult* BSTSingletonSDMBase_pinstanceS_AnimationClipDataSingleton;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object the first time.
void BSTSingletonSDM_InitSDM_AnimationClipDataSingleton()
{
    if (!BSTSingletonSDMBase_pinstanceS_AnimationClipDataSingleton) {
        BSTSingletonSDMBase_pinstanceS_AnimationClipDataSingleton = AnimationClipDataSingleton_ctor(&BSTSingletonSDMOpStaticBuffer_AnimationClipDataSingleton_QBuffer_cBuffer);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_AnimationClipDataSingleton

// @f4 0x1408069f0  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_InitSDM_BGSAnimationSubGraphDataSingleton {
struct LazyStatic;
struct LazyResult;

LazyResult* BGSAnimationSubGraphDataSingleton_ctor(LazyStatic* object);  // sets up the static object and returns what it provides

extern LazyStatic BSTSingletonSDMOpStaticBuffer_cBuffer_BGSAnimationSubGraphDataSingleton;   // the static object
extern LazyResult* BSTSingletonSDMBase_pinstanceS_BGSAnimationSubGraphDataSingleton;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object the first time.
void BSTSingletonSDM_InitSDM_BGSAnimationSubGraphDataSingleton()
{
    if (!BSTSingletonSDMBase_pinstanceS_BGSAnimationSubGraphDataSingleton) {
        BSTSingletonSDMBase_pinstanceS_BGSAnimationSubGraphDataSingleton = BGSAnimationSubGraphDataSingleton_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BGSAnimationSubGraphDataSingleton);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BGSAnimationSubGraphDataSingleton

// @f4 0x140806a20  bscore/bstsingleton.h:184
struct LazyStatic;
struct LazyResult;

LazyResult* BGSGamebryoSequenceGeneratorHolderSingleton_ctor(LazyStatic* object);  // sets up the static object and returns what it provides

extern LazyStatic BSTSingletonSDMOpStaticBuffer_cBuffer_BGSGamebryoSequenceGeneratorHolderSingleton;   // the static object
extern LazyResult* BSTSingletonSDMBase_pinstanceS_BGSGamebryoSequenceGeneratorHolderSingleton;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object the first time.
void BSTSingletonSDM_InitSDM_BGSGamebryoSequenceGeneratorHolderSingleton()
{
    if (!BSTSingletonSDMBase_pinstanceS_BGSGamebryoSequenceGeneratorHolderSingleton) {
        BSTSingletonSDMBase_pinstanceS_BGSGamebryoSequenceGeneratorHolderSingleton = BGSGamebryoSequenceGeneratorHolderSingleton_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BGSGamebryoSequenceGeneratorHolderSingleton);
    }
}

// @f4 0x140806a50  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_InitSDM_BGSSynchronizedAnimationManager {
struct LazyStatic;
struct LazyResult;

LazyResult* BGSSynchronizedAnimationManager_ctor(LazyStatic* object);  // sets up the static object and returns what it provides

extern LazyStatic BSTSingletonSDMOpStaticBuffer_cBuffer_BGSSynchronizedAnimationManager;   // the static object
extern LazyResult* BSTSingletonSDMBase_pinstanceS_BGSSynchronizedAnimationManager;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object the first time.
void BSTSingletonSDM_InitSDM_BGSSynchronizedAnimationManager()
{
    if (!BSTSingletonSDMBase_pinstanceS_BGSSynchronizedAnimationManager) {
        BSTSingletonSDMBase_pinstanceS_BGSSynchronizedAnimationManager = BGSSynchronizedAnimationManager_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BGSSynchronizedAnimationManager);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BGSSynchronizedAnimationManager

// @f4 0x140806a80  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_InitSDM_BSLimbIKModifierUtility {
struct LazyStatic;
struct LazyResult;

LazyResult* BSLimbIKModifierUtility_ctor(LazyStatic* object);  // sets up the static object and returns what it provides

extern LazyStatic BSTSingletonSDMOpStaticBuffer_BSLimbIKModifierUtility_QBuffer_cBuffer;   // the static object
extern LazyResult* BSTSingletonSDMBase_pinstanceS_BSLimbIKModifierUtility;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object the first time.
void BSTSingletonSDM_InitSDM_BSLimbIKModifierUtility()
{
    if (!BSTSingletonSDMBase_pinstanceS_BSLimbIKModifierUtility) {
        BSTSingletonSDMBase_pinstanceS_BSLimbIKModifierUtility = BSLimbIKModifierUtility_ctor(&BSTSingletonSDMOpStaticBuffer_BSLimbIKModifierUtility_QBuffer_cBuffer);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BSLimbIKModifierUtility

// @f4 0x140806ab0  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_InitSDM_BSStateMachineCallbackSingleton {
struct LazyStatic;
struct LazyResult;

LazyResult* BSStateMachineCallbackSingleton_ctor(LazyStatic* object);  // sets up the static object and returns what it provides

extern LazyStatic BSTSingletonSDMOpStaticBuffer_cBuffer_BSStateMachineCallbackSingleton;   // the static object
extern LazyResult* BSTSingletonSDMBase_pinstanceS_BSStateMachineCallbackSingleton;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object the first time.
void BSTSingletonSDM_InitSDM_BSStateMachineCallbackSingleton()
{
    if (!BSTSingletonSDMBase_pinstanceS_BSStateMachineCallbackSingleton) {
        BSTSingletonSDMBase_pinstanceS_BSStateMachineCallbackSingleton = BSStateMachineCallbackSingleton_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSStateMachineCallbackSingleton);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BSStateMachineCallbackSingleton

// @f4 0x140806ae0  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_InitSDM_BSiStateTaggingListenerSingleton {
struct LazyStatic;
struct LazyResult;

LazyResult* BSiStateTaggingListenerSingleton_ctor(LazyStatic* object);  // sets up the static object and returns what it provides

extern LazyStatic BSTSingletonSDMOpStaticBuffer_cBuffer_BSiStateTaggingListenerSingleton;   // the static object
extern LazyResult* BSTSingletonSDMBase_pinstanceS_BSiStateTaggingListenerSingleton;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object the first time.
void BSTSingletonSDM_InitSDM_BSiStateTaggingListenerSingleton()
{
    if (!BSTSingletonSDMBase_pinstanceS_BSiStateTaggingListenerSingleton) {
        BSTSingletonSDMBase_pinstanceS_BSiStateTaggingListenerSingleton = BSiStateTaggingListenerSingleton_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSiStateTaggingListenerSingleton);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BSiStateTaggingListenerSingleton

// @f4 0x140806b10  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_AnimationClipDataSingleton {
struct LazyStatic;
struct LazyResult;

LazyResult* AnimationClipDataSingleton_ctor(LazyStatic* object);  // sets up the static object and returns what it provides

extern LazyStatic BSTSingletonSDMOpStaticBuffer_AnimationClipDataSingleton_QBuffer_cBuffer;   // the static object
extern LazyResult* BSTSingletonSDMBase_pinstanceS_AnimationClipDataSingleton;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object the first time.
void BSTSingletonSDMBase_InitSDM_AnimationClipDataSingleton()
{
    if (!BSTSingletonSDMBase_pinstanceS_AnimationClipDataSingleton) {
        BSTSingletonSDMBase_pinstanceS_AnimationClipDataSingleton = AnimationClipDataSingleton_ctor(&BSTSingletonSDMOpStaticBuffer_AnimationClipDataSingleton_QBuffer_cBuffer);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_AnimationClipDataSingleton

// @f4 0x140806b40  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_BGSAnimationSubGraphDataSingleton {
struct LazyStatic;
struct LazyResult;

LazyResult* BGSAnimationSubGraphDataSingleton_ctor(LazyStatic* object);  // sets up the static object and returns what it provides

extern LazyStatic BSTSingletonSDMOpStaticBuffer_cBuffer_BGSAnimationSubGraphDataSingleton;   // the static object
extern LazyResult* BSTSingletonSDMBase_pinstanceS_BGSAnimationSubGraphDataSingleton;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object the first time.
void BSTSingletonSDMBase_InitSDM_BGSAnimationSubGraphDataSingleton()
{
    if (!BSTSingletonSDMBase_pinstanceS_BGSAnimationSubGraphDataSingleton) {
        BSTSingletonSDMBase_pinstanceS_BGSAnimationSubGraphDataSingleton = BGSAnimationSubGraphDataSingleton_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BGSAnimationSubGraphDataSingleton);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BGSAnimationSubGraphDataSingleton

// @f4 0x140806b70  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_BGSGamebryoSequenceGeneratorHolderSingleton {
struct LazyStatic;
struct LazyResult;

LazyResult* BGSGamebryoSequenceGeneratorHolderSingleton_ctor(LazyStatic* object);  // sets up the static object and returns what it provides

extern LazyStatic BSTSingletonSDMOpStaticBuffer_cBuffer_BGSGamebryoSequenceGeneratorHolderSingleton;   // the static object
extern LazyResult* BSTSingletonSDMBase_pinstanceS_BGSGamebryoSequenceGeneratorHolderSingleton;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object the first time.
void BSTSingletonSDMBase_InitSDM_BGSGamebryoSequenceGeneratorHolderSingleton()
{
    if (!BSTSingletonSDMBase_pinstanceS_BGSGamebryoSequenceGeneratorHolderSingleton) {
        BSTSingletonSDMBase_pinstanceS_BGSGamebryoSequenceGeneratorHolderSingleton = BGSGamebryoSequenceGeneratorHolderSingleton_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BGSGamebryoSequenceGeneratorHolderSingleton);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BGSGamebryoSequenceGeneratorHolderSingleton

// @f4 0x140806ba0  bscore/bstsingleton.h:101
struct LazyStatic;
struct LazyResult;

LazyResult* BGSSynchronizedAnimationManager_ctor(LazyStatic* object);  // sets up the static object and returns what it provides

extern LazyStatic BSTSingletonSDMOpStaticBuffer_cBuffer_BGSSynchronizedAnimationManager;   // the static object
extern LazyResult* BSTSingletonSDMBase_pinstanceS_BGSSynchronizedAnimationManager;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object the first time.
void BSTSingletonSDMBase_InitSDM_BGSSynchronizedAnimationManager()
{
    if (!BSTSingletonSDMBase_pinstanceS_BGSSynchronizedAnimationManager) {
        BSTSingletonSDMBase_pinstanceS_BGSSynchronizedAnimationManager = BGSSynchronizedAnimationManager_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BGSSynchronizedAnimationManager);
    }
}

// @f4 0x140806bd0  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_BSLimbIKModifierUtility {
struct LazyStatic;
struct LazyResult;

LazyResult* BSLimbIKModifierUtility_ctor(LazyStatic* object);  // sets up the static object and returns what it provides

extern LazyStatic BSTSingletonSDMOpStaticBuffer_BSLimbIKModifierUtility_QBuffer_cBuffer;   // the static object
extern LazyResult* BSTSingletonSDMBase_pinstanceS_BSLimbIKModifierUtility;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object the first time.
void BSTSingletonSDMBase_InitSDM_BSLimbIKModifierUtility()
{
    if (!BSTSingletonSDMBase_pinstanceS_BSLimbIKModifierUtility) {
        BSTSingletonSDMBase_pinstanceS_BSLimbIKModifierUtility = BSLimbIKModifierUtility_ctor(&BSTSingletonSDMOpStaticBuffer_BSLimbIKModifierUtility_QBuffer_cBuffer);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BSLimbIKModifierUtility

// @f4 0x140806c00  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_BSStateMachineCallbackSingleton {
struct LazyStatic;
struct LazyResult;

LazyResult* BSStateMachineCallbackSingleton_ctor(LazyStatic* object);  // sets up the static object and returns what it provides

extern LazyStatic BSTSingletonSDMOpStaticBuffer_cBuffer_BSStateMachineCallbackSingleton;   // the static object
extern LazyResult* BSTSingletonSDMBase_pinstanceS_BSStateMachineCallbackSingleton;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object the first time.
void BSTSingletonSDMBase_InitSDM_BSStateMachineCallbackSingleton()
{
    if (!BSTSingletonSDMBase_pinstanceS_BSStateMachineCallbackSingleton) {
        BSTSingletonSDMBase_pinstanceS_BSStateMachineCallbackSingleton = BSStateMachineCallbackSingleton_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSStateMachineCallbackSingleton);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BSStateMachineCallbackSingleton

// @f4 0x140806c30  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_BSiStateTaggingListenerSingleton {
struct BSiStateTaggingListenerSingleton;

extern BSiStateTaggingListenerSingleton* BSTSingletonSDMBase_pinstanceS_BSiStateTaggingListenerSingleton;
extern BSiStateTaggingListenerSingleton BSTSingletonSDMOpStaticBuffer_cBuffer_BSiStateTaggingListenerSingleton;

BSiStateTaggingListenerSingleton* BSiStateTaggingListenerSingleton_ctor(BSiStateTaggingListenerSingleton* storage);

void BSTSingletonSDMBase_InitSDM_BSiStateTaggingListenerSingleton()
{
    if (!BSTSingletonSDMBase_pinstanceS_BSiStateTaggingListenerSingleton)
    {
        BSTSingletonSDMBase_pinstanceS_BSiStateTaggingListenerSingleton = BSiStateTaggingListenerSingleton_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSiStateTaggingListenerSingleton);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BSiStateTaggingListenerSingleton

// @f4 0x140806c60  shared/animation/BGSGamebryoSequenceGeneratorHolderSingleton.h:61
namespace ns_BGSGamebryoSequenceGeneratorHolderSingleton_InitSDM {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BGSGamebryoSequenceGeneratorHolderSingleton[];
extern void* BSTSingletonSDMBase_pinstanceS_BGSGamebryoSequenceGeneratorHolderSingleton;
extern void* IGamebryoSequenceGeneratorHolderSingleton_pInstance;

void* BGSGamebryoSequenceGeneratorHolderSingleton_ctor(const void* source);

void BGSGamebryoSequenceGeneratorHolderSingleton_InitSDM()
{
    void* instance = BSTSingletonSDMBase_pinstanceS_BGSGamebryoSequenceGeneratorHolderSingleton;
    if (instance == 0)
    {
        instance = BGSGamebryoSequenceGeneratorHolderSingleton_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BGSGamebryoSequenceGeneratorHolderSingleton);
        BSTSingletonSDMBase_pinstanceS_BGSGamebryoSequenceGeneratorHolderSingleton = instance;
    }
    IGamebryoSequenceGeneratorHolderSingleton_pInstance = instance;
}
}   // namespace ns_BGSGamebryoSequenceGeneratorHolderSingleton_InitSDM

// @f4 0x140806c90  shared/animation/BSLimbIKModifierUtility.h:101

extern void* BSTSingletonSDMBase_pinstanceS_BSLimbIKModifierUtility;
extern void* BSTSingletonSDMOpStaticBuffer_BSLimbIKModifierUtility_QBuffer_cBuffer;
extern void* BSILimbIKModifierSingleton_pInstanceS;

void* BSLimbIKModifierUtility_ctor(void* aManager);

void BSLimbIKModifierUtility::InitSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSLimbIKModifierUtility == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BSLimbIKModifierUtility = BSLimbIKModifierUtility_ctor(&BSTSingletonSDMOpStaticBuffer_BSLimbIKModifierUtility_QBuffer_cBuffer);
    }
    BSILimbIKModifierSingleton_pInstanceS = BSTSingletonSDMBase_pinstanceS_BSLimbIKModifierUtility;
}


// @f4 0x140806cc0  bsanimation/BSStateMachineCallbackSingleton.h:48

extern void* BSTSingletonSDMBase_pinstanceS_BSStateMachineCallbackSingleton;
extern void* BSTSingletonSDMOpStaticBuffer_cBuffer_BSStateMachineCallbackSingleton;
extern void* IStateMachineCallbackSingleton_pInstance;

void* BSStateMachineCallbackSingleton_ctor(void* aManager);

void BSStateMachineCallbackSingleton::InitSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSStateMachineCallbackSingleton == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BSStateMachineCallbackSingleton = BSStateMachineCallbackSingleton_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSStateMachineCallbackSingleton);
    }
    IStateMachineCallbackSingleton_pInstance = BSTSingletonSDMBase_pinstanceS_BSStateMachineCallbackSingleton;
}


// @f4 0x140806cf0  bsanimation/BSiStateTaggingListenerSingleton.h:52

extern void* BSTSingletonSDMBase_pinstanceS_BSiStateTaggingListenerSingleton;
extern void* BSTSingletonSDMOpStaticBuffer_cBuffer_BSiStateTaggingListenerSingleton;
extern void* IiStateTaggingListenerSingleton_pInstance;

void* BSiStateTaggingListenerSingleton_ctor(void* aManager);

void BSiStateTaggingListenerSingleton::InitSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSiStateTaggingListenerSingleton == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BSiStateTaggingListenerSingleton = BSiStateTaggingListenerSingleton_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSiStateTaggingListenerSingleton);
    }
    IiStateTaggingListenerSingleton_pInstance = BSTSingletonSDMBase_pinstanceS_BSiStateTaggingListenerSingleton;
}


// @f4 0x140806d20  bscore/BSTArray.inl:1486
namespace ns_BSTArray_SubgraphHandle_BSTSmallArrayHeapAllocator_16_InitialReserve {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x10 bytes inline, seen as its allocator and base parts.
struct SmallArrayParts10 {
    BSTSmallArrayHeapAllocator<0x10> allocator;  // 00
    BSTArrayBase base;                            // after the inline space
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSTSmallArray<T>::reserve, one instance of the template). Makes room for count items of 0x8
// bytes through the small-array allocator's functor.
void BSTArray_SubgraphHandle_BSTSmallArrayHeapAllocator_16_InitialReserve(SmallArrayParts10* array, uint32_t aiReserveSize)
{
    BSTArrayBase_InitialReserve(&array->base, BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x10>>(&array->allocator), aiReserveSize, 0x8);
}
}   // namespace ns_BSTArray_SubgraphHandle_BSTSmallArrayHeapAllocator_16_InitialReserve

// @f4 0x140806d80  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_AnimationClipDataSingleton {

extern AnimationClipDataSingleton* BSTSingletonSDMBase_pinstanceS_AnimationClipDataSingleton_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<AnimationClipDataSingleton,BSTSingletonSDMOpStaticBuffer>
struct AnimationClipDataSingletonSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void AnimationClipDataSingletonSingleton::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_AnimationClipDataSingleton_global) {
        BSTSingletonSDMBase_pinstanceS_AnimationClipDataSingleton_global->~AnimationClipDataSingleton();
        BSTSingletonSDMBase_pinstanceS_AnimationClipDataSingleton_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_AnimationClipDataSingleton

// @f4 0x140806db0  bscore/bstsingleton.h:197
extern void* BSTSingletonSDMBase_pinstanceS_BGSAnimationSubGraphDataSingleton;
void BGSAnimationSubGraphDataSingleton_dtor(void*);

void BSTSingletonSDM_KillSDM_BGSAnimationSubGraphDataSingleton()
{
    if (BSTSingletonSDMBase_pinstanceS_BGSAnimationSubGraphDataSingleton != 0)
    {
        BGSAnimationSubGraphDataSingleton_dtor(BSTSingletonSDMBase_pinstanceS_BGSAnimationSubGraphDataSingleton);
        BSTSingletonSDMBase_pinstanceS_BGSAnimationSubGraphDataSingleton = 0;
    }
}

// @f4 0x140806de0  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BGSGamebryoSequenceGeneratorHolderSingleton {

extern BGSGamebryoSequenceGeneratorHolderSingleton* BSTSingletonSDMBase_pinstanceS_BGSGamebryoSequenceGeneratorHolderSingleton_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BGSGamebryoSequenceGeneratorHolderSingleton,BSTSingletonSDMOpStaticBuffer>
struct BGSGamebryoSequenceGeneratorHolderSingletonSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BGSGamebryoSequenceGeneratorHolderSingletonSingleton::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BGSGamebryoSequenceGeneratorHolderSingleton_global) {
        BSTSingletonSDMBase_pinstanceS_BGSGamebryoSequenceGeneratorHolderSingleton_global->~BGSGamebryoSequenceGeneratorHolderSingleton();
        BSTSingletonSDMBase_pinstanceS_BGSGamebryoSequenceGeneratorHolderSingleton_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BGSGamebryoSequenceGeneratorHolderSingleton

// @f4 0x140806e10  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BGSSynchronizedAnimationManager {

extern BGSSynchronizedAnimationManager* BSTSingletonSDMBase_pinstanceS_BGSSynchronizedAnimationManager_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BGSSynchronizedAnimationManager,BSTSingletonSDMOpStaticBuffer>
struct BGSSynchronizedAnimationManagerSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BGSSynchronizedAnimationManagerSingleton::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BGSSynchronizedAnimationManager_global) {
        BSTSingletonSDMBase_pinstanceS_BGSSynchronizedAnimationManager_global->~BGSSynchronizedAnimationManager();
        BSTSingletonSDMBase_pinstanceS_BGSSynchronizedAnimationManager_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BGSSynchronizedAnimationManager

// @f4 0x140806e40  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSLimbIKModifierUtility {

extern BSLimbIKModifierUtility* BSTSingletonSDMBase_pinstanceS_BSLimbIKModifierUtility_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSLimbIKModifierUtility,BSTSingletonSDMOpStaticBuffer>
struct BSLimbIKModifierUtilitySingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSLimbIKModifierUtilitySingleton::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSLimbIKModifierUtility_global) {
        BSTSingletonSDMBase_pinstanceS_BSLimbIKModifierUtility_global->~BSLimbIKModifierUtility();
        BSTSingletonSDMBase_pinstanceS_BSLimbIKModifierUtility_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSLimbIKModifierUtility

// @f4 0x140806e70  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSiStateTaggingListenerSingleton {

extern BSiStateTaggingListenerSingleton* BSTSingletonSDMBase_pinstanceS_BSiStateTaggingListenerSingleton_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSiStateTaggingListenerSingleton,BSTSingletonSDMOpStaticBuffer>
struct BSiStateTaggingListenerSingletonSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSiStateTaggingListenerSingletonSingleton::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSiStateTaggingListenerSingleton_global) {
        BSTSingletonSDMBase_pinstanceS_BSiStateTaggingListenerSingleton_global->~BSiStateTaggingListenerSingleton();
        BSTSingletonSDMBase_pinstanceS_BSiStateTaggingListenerSingleton_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSiStateTaggingListenerSingleton

// @f4 0x140806ea0  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_AnimationClipDataSingleton {

extern AnimationClipDataSingleton* BSTSingletonSDMBase_pinstanceS_AnimationClipDataSingleton_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<AnimationClipDataSingleton,BSTSingletonSDMOpStaticBuffer<AnimationClipDataSingleton>>>
struct AnimationClipDataSingletonSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void AnimationClipDataSingletonSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_AnimationClipDataSingleton_global) {
        BSTSingletonSDMBase_pinstanceS_AnimationClipDataSingleton_global->~AnimationClipDataSingleton();
        BSTSingletonSDMBase_pinstanceS_AnimationClipDataSingleton_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_AnimationClipDataSingleton

// @f4 0x140806ed0  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_BGSAnimationSubGraphDataSingleton {
extern void* BSTSingletonSDMBase_pinstanceS_BGSAnimationSubGraphDataSingleton;
void BGSAnimationSubGraphDataSingleton_dtor(void*);

void BSTSingletonSDMBase_KillSDM_BGSAnimationSubGraphDataSingleton()
{
    if (BSTSingletonSDMBase_pinstanceS_BGSAnimationSubGraphDataSingleton != 0)
    {
        BGSAnimationSubGraphDataSingleton_dtor(BSTSingletonSDMBase_pinstanceS_BGSAnimationSubGraphDataSingleton);
        BSTSingletonSDMBase_pinstanceS_BGSAnimationSubGraphDataSingleton = 0;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BGSAnimationSubGraphDataSingleton

// @f4 0x140806f00  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_BGSGamebryoSequenceGeneratorHolderSingleton {

extern BGSGamebryoSequenceGeneratorHolderSingleton* BSTSingletonSDMBase_pinstanceS_BGSGamebryoSequenceGeneratorHolderSingleton_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BGSGamebryoSequenceGeneratorHolderSingleton,BSTSingletonSDMOpStaticBuffer<BGSGamebryoSequenceGeneratorHolderSingleton>>>
struct BGSGamebryoSequenceGeneratorHolderSingletonSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BGSGamebryoSequenceGeneratorHolderSingletonSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BGSGamebryoSequenceGeneratorHolderSingleton_global) {
        BSTSingletonSDMBase_pinstanceS_BGSGamebryoSequenceGeneratorHolderSingleton_global->~BGSGamebryoSequenceGeneratorHolderSingleton();
        BSTSingletonSDMBase_pinstanceS_BGSGamebryoSequenceGeneratorHolderSingleton_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BGSGamebryoSequenceGeneratorHolderSingleton

// @f4 0x140806f30  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_BGSSynchronizedAnimationManager {

extern BGSSynchronizedAnimationManager* BSTSingletonSDMBase_pinstanceS_BGSSynchronizedAnimationManager_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BGSSynchronizedAnimationManager,BSTSingletonSDMOpStaticBuffer<BGSSynchronizedAnimationManager>>>
struct BGSSynchronizedAnimationManagerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BGSSynchronizedAnimationManagerSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BGSSynchronizedAnimationManager_global) {
        BSTSingletonSDMBase_pinstanceS_BGSSynchronizedAnimationManager_global->~BGSSynchronizedAnimationManager();
        BSTSingletonSDMBase_pinstanceS_BGSSynchronizedAnimationManager_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BGSSynchronizedAnimationManager

// @f4 0x140806f60  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_BSLimbIKModifierUtility {

extern BSLimbIKModifierUtility* BSTSingletonSDMBase_pinstanceS_BSLimbIKModifierUtility_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSLimbIKModifierUtility,BSTSingletonSDMOpStaticBuffer<BSLimbIKModifierUtility>>>
struct BSLimbIKModifierUtilitySDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSLimbIKModifierUtilitySDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSLimbIKModifierUtility_global) {
        BSTSingletonSDMBase_pinstanceS_BSLimbIKModifierUtility_global->~BSLimbIKModifierUtility();
        BSTSingletonSDMBase_pinstanceS_BSLimbIKModifierUtility_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BSLimbIKModifierUtility

// @f4 0x140806f90  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_BSiStateTaggingListenerSingleton {

extern BSiStateTaggingListenerSingleton* BSTSingletonSDMBase_pinstanceS_BSiStateTaggingListenerSingleton_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSiStateTaggingListenerSingleton,BSTSingletonSDMOpStaticBuffer<BSiStateTaggingListenerSingleton>>>
struct BSiStateTaggingListenerSingletonSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSiStateTaggingListenerSingletonSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSiStateTaggingListenerSingleton_global) {
        BSTSingletonSDMBase_pinstanceS_BSiStateTaggingListenerSingleton_global->~BSiStateTaggingListenerSingleton();
        BSTSingletonSDMBase_pinstanceS_BSiStateTaggingListenerSingleton_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BSiStateTaggingListenerSingleton

// @f4 0x140806fc0  shared/animation/BGSGamebryoSequenceGeneratorHolderSingleton.h:67
namespace ns_BGSGamebryoSequenceGeneratorHolderSingleton_KillSDM {
struct BGSGamebryoSequenceGeneratorHolderSingleton
{
    virtual void unknown000(bool releaseMemory) = 0;
};

extern BGSGamebryoSequenceGeneratorHolderSingleton* BSTSingletonSDMBase_pinstanceS_BGSGamebryoSequenceGeneratorHolderSingleton;
extern void* IGamebryoSequenceGeneratorHolderSingleton_pInstance;

void BGSGamebryoSequenceGeneratorHolderSingleton_KillSDM()
{
    BGSGamebryoSequenceGeneratorHolderSingleton* object = BSTSingletonSDMBase_pinstanceS_BGSGamebryoSequenceGeneratorHolderSingleton;
    IGamebryoSequenceGeneratorHolderSingleton_pInstance = NULL;
    if (object != NULL)
    {
        object->unknown000(false);
        BSTSingletonSDMBase_pinstanceS_BGSGamebryoSequenceGeneratorHolderSingleton = NULL;
    }
}
}   // namespace ns_BGSGamebryoSequenceGeneratorHolderSingleton_KillSDM

// @f4 0x140807000  shared/animation/BSLimbIKModifierUtility.h:108
namespace ns_BSLimbIKModifierUtility_KillSDM {
struct LazyStatic;
struct LazyResult;

// src: reasoned name. Any object with a virtual destructor in vtable slot 0.
struct BSLimbIKModifierUtility {
    virtual ~BSLimbIKModifierUtility();
};

extern LazyResult* BSTSingletonSDMBase_pinstanceS_BSLimbIKModifierUtility;  // the cached result
extern void* BSILimbIKModifierSingleton_pInstanceS;        // a pointer cleared with it

// src: reasoned name (one instance of a lazy-static teardown, the partner of the initializer that fills
// BSTSingletonSDMBase_pinstanceS_BSLimbIKModifierUtility). Clears the companion pointer, then destroys the cached result (without freeing it) and forgets it.
void BSLimbIKModifierUtility_KillSDM()
{
    LazyResult* result = BSTSingletonSDMBase_pinstanceS_BSLimbIKModifierUtility;
    BSILimbIKModifierSingleton_pInstanceS = 0;
    if (result) {
        reinterpret_cast<BSLimbIKModifierUtility*>(result)->~BSLimbIKModifierUtility();
        BSTSingletonSDMBase_pinstanceS_BSLimbIKModifierUtility = 0;
    }
}
}   // namespace ns_BSLimbIKModifierUtility_KillSDM

// @f4 0x140807040  bsanimation/BSiStateTaggingListenerSingleton.h:58
namespace ns_BSiStateTaggingListenerSingleton_KillSDM {
struct LazyStatic;
struct LazyResult;

// src: reasoned name. Any object with a virtual destructor in vtable slot 0.
struct BSiStateTaggingListenerSingleton {
    virtual ~BSiStateTaggingListenerSingleton();
};

extern LazyResult* BSTSingletonSDMBase_pinstanceS_BSiStateTaggingListenerSingleton;  // the cached result
extern void* IiStateTaggingListenerSingleton_pInstance;        // a pointer cleared with it

// src: reasoned name (one instance of a lazy-static teardown, the partner of the initializer that fills
// BSTSingletonSDMBase_pinstanceS_BSiStateTaggingListenerSingleton). Clears the companion pointer, then destroys the cached result (without freeing it) and forgets it.
void BSiStateTaggingListenerSingleton_KillSDM()
{
    LazyResult* result = BSTSingletonSDMBase_pinstanceS_BSiStateTaggingListenerSingleton;
    IiStateTaggingListenerSingleton_pInstance = 0;
    if (result) {
        reinterpret_cast<BSiStateTaggingListenerSingleton*>(result)->~BSiStateTaggingListenerSingleton();
        BSTSingletonSDMBase_pinstanceS_BSiStateTaggingListenerSingleton = 0;
    }
}
}   // namespace ns_BSiStateTaggingListenerSingleton_KillSDM

// @f4 0x140807080  bscore/BSTArray.inl:1478
namespace ns_BSTArray_SubgraphHandle_BSTSmallArrayHeapAllocator_16_MoveItems {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x10 bytes inline (count after the inline space).
struct SmallArray10 : public BSTSmallArrayHeapAllocator<0x10>, public BSTArrayBase {
};

// src: reasoned name (BSTSmallArray<T>::MoveItems, one instance of the template). Moves count 0x8-byte items
// from srcIndex to destIndex within the array's storage (inline or heap).
void BSTArray_SubgraphHandle_BSTSmallArrayHeapAllocator_16_MoveItems(SmallArray10* array, uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    void* data = (array->capacityAndFlag & 0x80000000) ? array->inlineData : array->heapData;
    array->MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 0x8);
}
}   // namespace ns_BSTArray_SubgraphHandle_BSTSmallArrayHeapAllocator_16_MoveItems

// @f4 0x140807330  bscore/BSTArray.inl:1146
struct SmallArray
{
    uint32_t flags;             // 0x00: bit 31 = elements live inline at 0x08
    uint32_t pad04;
    union
    {
        void* heapData;         // 0x08
        char inlineData[16];
    };
    BSTArrayBase base;          // 0x18

    void* Data() { return (flags & 0x80000000) ? inlineData : heapData; }

    void BSTArray_SubgraphHandle_BSTSmallArrayHeapAllocator_16_RemoveFast(uint32_t index, uint32_t count);
};

void SmallArray::BSTArray_SubgraphHandle_BSTSmallArrayHeapAllocator_16_RemoveFast(uint32_t index, uint32_t count)
{
    uint32_t size = base.size;
    uint32_t total = count;
    uint32_t remaining = size - index - count;
    if (remaining < count)
        count = remaining;
    uint32_t src = size - count;
    base.MoveItems(Data(), index, src, count, 8);
    base.size -= total;
}

// @f4 0x140807390  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_AnimationGraphData {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* queue, void* page);

struct Page {
    uint8_t items[0x600];
    Page* next;
};

struct ChunkQueue {
    uint64_t unk00;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    uint8_t* headPtr;
    uint8_t* curItem;
    uint32_t count;
};

// src: reasoned name
void PopFrontPage(ChunkQueue* queue, bool abFreeMemory) {
    Page* cur = queue->head;
    Page* next = cur->next;
    if (cur == queue->tail) {
        queue->tailNext = &queue->head;
        queue->headPtr = 0;
        queue->curItem = 0;
        queue->tail = 0;
    } else {
        queue->curItem = next->items;
    }
    if (abFreeMemory) {
        BSTObjectArenaScrapAlloc_Deallocate(queue, cur);
    } else {
        cur->next = queue->freeList;
        queue->freeList = queue->head;
    }
    queue->head = next;
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_AnimationGraphData

// @f4 0x140807490  bscore/BSTObjectArena.h:555
// src: reasoned name. A block of a chunked queue: 0x600 bytes of items, then the link to the next block.
struct QueueBlock600 {
    char items[0x600];    // 000
    QueueBlock600* next;  // 600
};

// src: reasoned name. A position in a chunked queue: the item pointer and the block it lies in (null for "at the
// read position").
struct QueuePosition600 {
    QueuePosition600(char* item, QueueBlock600* block) : item(item), block(block) {}

    char* item;            // 00
    QueueBlock600* block;  // 08
};

// src: reasoned name. A chunked queue of 0x600-byte blocks.
struct ChunkedQueue600 {
    void* unk00;           // 00
    QueueBlock600* first;  // 08
    void* unk10;           // 10
    QueueBlock600* last;   // 18
    void* unk20;           // 20
    char* readPosition;    // 28
    char* writePosition;   // 30
};

class ChunkedQueue600Reader : public ChunkedQueue600 {
public:
    QueuePosition600 BSTObjectArena_begin_AnimationGraphData();

    // The read position, moved on to the next block when it sits at the end of the last one.
    char* ReadStart() const
    {
        char* item = readPosition;
        if (last) {
            char* end = last->items + sizeof(last->items);
            if (item >= end && last->next) {
                item = reinterpret_cast<char*>(last->next);
            }
        }
        return item;
    }
};

// src: reasoned name (one instance of a chunked-queue template; the class exists only to make it a member). The
// position to start reading from: when nothing is queued it is the read position, moved on to the next block when
// it sits at the end of the last one; otherwise the write position in the first block.
QueuePosition600 ChunkedQueue600Reader::BSTObjectArena_begin_AnimationGraphData()
{
    return writePosition == readPosition ? QueuePosition600(ReadStart(), 0)
                                         : QueuePosition600(first ? writePosition : 0, first);
}

// @f4 0x142a6ba90  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_AnimationSystemUtils {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_AnimationSystemUtils;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_AnimationSystemUtils(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_AnimationSystemUtils);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_AnimationSystemUtils

// @f4 0x142a6baa0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_AnimationSystemUtils {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_AnimationSystemUtils;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_AnimationSystemUtils(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_AnimationSystemUtils);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_AnimationSystemUtils

// @f4 0x142a6bab0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_AnimationSystemUtils {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_AnimationSystemUtils;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_AnimationSystemUtils(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_AnimationSystemUtils);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_AnimationSystemUtils

// @f4 0x142a6bac0  shared/animation/AnimationSystemUtils.cpp:72
namespace ns_init_ActionChangeAnimArchetypeDO_SC {
extern unsigned char ActionChangeAnimArchetypeDO_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_ActionChangeAnimArchetypeDO_SC();

void init_ActionChangeAnimArchetypeDO_SC()
{
    BGSDefaultObject_ctor(ActionChangeAnimArchetypeDO_SC, "ActionChangeAnimArchetype_DO", 6, "The action to get called to transition to a new anim archetype.");
    atexit_atonexit(atexit_ActionChangeAnimArchetypeDO_SC);
}
}   // namespace ns_init_ActionChangeAnimArchetypeDO_SC

// @f4 0x142a6bb00  shared/animation/AnimationSystemUtils.cpp:73
namespace ns_init_ActionChangeAnimFlavorDO_SC {
extern unsigned char ActionChangeAnimFlavorDO_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_ActionChangeAnimFlavorDO_SC();

void init_ActionChangeAnimFlavorDO_SC()
{
    BGSDefaultObject_ctor(ActionChangeAnimFlavorDO_SC, "ActionChangeAnimFlavor_DO", 6, "The action to get called to transition to a new anim flavor type.");
    atexit_atonexit(atexit_ActionChangeAnimFlavorDO_SC);
}
}   // namespace ns_init_ActionChangeAnimFlavorDO_SC

// @f4 0x142a6bb40  shared/animation/AnimationSystemUtils.cpp:75
namespace ns_init_ActionDeferredKillDO_SC {
extern unsigned char ActionDeferredKillDO_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_ActionDeferredKillDO_SC();

void init_ActionDeferredKillDO_SC()
{
    BGSDefaultObject_ctor(ActionDeferredKillDO_SC, "ActionDeferredKill_DO", 6, "The action to get called when a deferred kill occurs.");
    atexit_atonexit(atexit_ActionDeferredKillDO_SC);
}
}   // namespace ns_init_ActionDeferredKillDO_SC

// @f4 0x142a6bb80  shared/animation/AnimationSystemUtils.cpp:74
extern unsigned char ActionEnterDialogueCameraStateDO_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_ActionEnterDialogueCameraStateDO_SC();

void init_ActionEnterDialogueCameraStateDO_SC()
{
    BGSDefaultObject_ctor(ActionEnterDialogueCameraStateDO_SC, "ActionEnterDialogueCameraState_DO", 6, "The action to get called when entering the dialogue camera state.");
    atexit_atonexit(atexit_ActionEnterDialogueCameraStateDO_SC);
}

// @f4 0x142a6bbc0  shared/animation/AnimationSystemUtils.cpp:81
namespace ns_init_ActionFlinchStartDO_SC {
extern unsigned char ActionFlinchStartDO_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_ActionFlinchStartDO_SC();

void init_ActionFlinchStartDO_SC()
{
    BGSDefaultObject_ctor(ActionFlinchStartDO_SC, "ActionFlinchStart_DO", 6, "The action that gets called when an actor has been hit with a basic damaging attack.");
    atexit_atonexit(atexit_ActionFlinchStartDO_SC);
}
}   // namespace ns_init_ActionFlinchStartDO_SC

// @f4 0x142a6bc00  shared/animation/AnimationSystemUtils.cpp:71
namespace ns_init_ActionIdleFlavorDO_SC {
extern unsigned char ActionIdleFlavorDO_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_ActionIdleFlavorDO_SC();

void init_ActionIdleFlavorDO_SC()
{
    BGSDefaultObject_ctor(ActionIdleFlavorDO_SC, "ActionIdleFlavor_DO", 6, "The action to get called to play a flavor idle.");
    atexit_atonexit(atexit_ActionIdleFlavorDO_SC);
}
}   // namespace ns_init_ActionIdleFlavorDO_SC

// @f4 0x142a6bc40  shared/animation/AnimationSystemUtils.cpp:69
namespace ns_init_ActionInitializeToBaseStateDO_SC {
extern unsigned char ActionInitializeToBaseStateDO_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_ActionInitializeToBaseStateDO_SC();

void init_ActionInitializeToBaseStateDO_SC()
{
    BGSDefaultObject_ctor(ActionInitializeToBaseStateDO_SC, "ActionInitializeToBaseState_DO", 6, "The action to get called to reinitialize the graph into it's current default state.");
    atexit_atonexit(atexit_ActionInitializeToBaseStateDO_SC);
}
}   // namespace ns_init_ActionInitializeToBaseStateDO_SC

// @f4 0x142a6bc80  shared/animation/AnimationSystemUtils.cpp:78
namespace ns_init_ActionInstantAttackReset_DO {
extern unsigned char ActionInstantAttackReset_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_ActionInstantAttackReset_DO();

void init_ActionInstantAttackReset_DO()
{
    BGSDefaultObject_ctor(ActionInstantAttackReset_DO, "ActionInstantAttackReset_DO", 6, "The action to call when you only want to instant reset the graph's attack state.");
    atexit_atonexit(atexit_ActionInstantAttackReset_DO);
}
}   // namespace ns_init_ActionInstantAttackReset_DO

// @f4 0x142a6bcc0  shared/animation/AnimationSystemUtils.cpp:70
namespace ns_init_ActionInstantInitializeToBaseStateDO_SC {
extern unsigned char ActionInstantInitializeToBaseStateDO_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_ActionInstantInitializeToBaseStateDO_SC();

void init_ActionInstantInitializeToBaseStateDO_SC()
{
    BGSDefaultObject_ctor(ActionInstantInitializeToBaseStateDO_SC, "ActionInstantInitializeToBaseState_DO", 6, "The action to get called to reinitialize the graph into it's current default state instantly.");
    atexit_atonexit(atexit_ActionInstantInitializeToBaseStateDO_SC);
}
}   // namespace ns_init_ActionInstantInitializeToBaseStateDO_SC

// @f4 0x142a6bd00  shared/animation/AnimationSystemUtils.cpp:79
namespace ns_init_ActionPerkCannibalDO_SC {
extern unsigned char ActionPerkCannibalDO_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_ActionPerkCannibalDO_SC();

void init_ActionPerkCannibalDO_SC()
{
    BGSDefaultObject_ctor(ActionPerkCannibalDO_SC, "ActionPerkCannibal_DO", 6, "The action that gets called when beginning the cannibal state.");
    atexit_atonexit(atexit_ActionPerkCannibalDO_SC);
}
}   // namespace ns_init_ActionPerkCannibalDO_SC

// @f4 0x142a6bd40  shared/animation/AnimationSystemUtils.cpp:80
namespace ns_init_ActionPerkSandmanDO_SC {
extern unsigned char ActionPerkSandmanDO_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_ActionPerkSandmanDO_SC();

void init_ActionPerkSandmanDO_SC()
{
    BGSDefaultObject_ctor(ActionPerkSandmanDO_SC, "ActionPerkSandman_DO", 6, "The action that gets called when beginning a sandman kill.");
    atexit_atonexit(atexit_ActionPerkSandmanDO_SC);
}
}   // namespace ns_init_ActionPerkSandmanDO_SC

// @f4 0x142a6bd80  shared/animation/AnimationSystemUtils.cpp:77
extern unsigned char ActionUnconsciousStateEndDO_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_ActionUnconsciousStateEndDO_SC();

void init_ActionUnconsciousStateEndDO_SC()
{
    BGSDefaultObject_ctor(ActionUnconsciousStateEndDO_SC, "ActionUnconsciousStateEnd_DO", 6, "he action that gets called when exiting from the unconscious state.");
    atexit_atonexit(atexit_ActionUnconsciousStateEndDO_SC);
}

// @f4 0x142a6bdc0  shared/animation/AnimationSystemUtils.cpp:76
namespace ns_init_ActionUnconsciousStateStartDO_SC {
extern unsigned char ActionUnconsciousStateStartDO_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_ActionUnconsciousStateStartDO_SC();

void init_ActionUnconsciousStateStartDO_SC()
{
    BGSDefaultObject_ctor(ActionUnconsciousStateStartDO_SC, "ActionUnconsciousStateStart_DO", 6, "The action that gets called when entering into the unconscious state.");
    atexit_atonexit(atexit_ActionUnconsciousStateStartDO_SC);
}
}   // namespace ns_init_ActionUnconsciousStateStartDO_SC

// @f4 0x142a6be00  bscore/bscoremath.h:47
namespace ns_init_DEG_15_AnimationSystemUtils {
extern float DEG_1_AnimationSystemUtils;
extern float DEG_15_AnimationSystemUtils;

// Derives one global setting from another at startup.
void init_DEG_15_AnimationSystemUtils()
{
    DEG_15_AnimationSystemUtils = DEG_1_AnimationSystemUtils * 15.0f;
}
}   // namespace ns_init_DEG_15_AnimationSystemUtils

// @f4 0x142a6be20  bscore/bscoremath.h:44
namespace ns_init_DEG_1_AnimationSystemUtils {
extern float DEG_TO_RAD_AnimationSystemUtils;
extern float DEG_1_AnimationSystemUtils;

void init_DEG_1_AnimationSystemUtils()
{
    DEG_1_AnimationSystemUtils = DEG_TO_RAD_AnimationSystemUtils;
}
}   // namespace ns_init_DEG_1_AnimationSystemUtils

// @f4 0x142a6be40  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_AnimationSystemUtils[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_AnimationSystemUtils()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_AnimationSystemUtils, 0);
}

// @f4 0x142a6bea0  shared/animation/AnimationSystemUtils.cpp:86
namespace ns_init_IdleFemaleFrontBodyMenuDO_SC {
extern unsigned char IdleFemaleFrontBodyMenuDO_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_IdleFemaleFrontBodyMenuDO_SC();

void init_IdleFemaleFrontBodyMenuDO_SC()
{
    BGSDefaultObject_ctor(IdleFemaleFrontBodyMenuDO_SC, "IdleFemaleFrontBodyMenu_DO", 0x51, "Chargen Only: The idle to change the camera/actor into female body modification mode.");
    atexit_atonexit(atexit_IdleFemaleFrontBodyMenuDO_SC);
}
}   // namespace ns_init_IdleFemaleFrontBodyMenuDO_SC

// @f4 0x142a6bee0  shared/animation/AnimationSystemUtils.cpp:84
namespace ns_init_IdleFemaleToMaleSwitchDO_SC {
extern unsigned char IdleFemaleToMaleSwitchDO_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_IdleFemaleToMaleSwitchDO_SC();

void init_IdleFemaleToMaleSwitchDO_SC()
{
    BGSDefaultObject_ctor(IdleFemaleToMaleSwitchDO_SC, "IdleFemaleToMaleSwitch_DO", 0x51, "Chargen Only: The idle to change the female to male");
    atexit_atonexit(atexit_IdleFemaleToMaleSwitchDO_SC);
}
}   // namespace ns_init_IdleFemaleToMaleSwitchDO_SC

// @f4 0x142a6bf20  shared/animation/AnimationSystemUtils.cpp:87
namespace ns_init_IdleMaleFrontBodyMenuDO_SC {
extern unsigned char IdleMaleFrontBodyMenuDO_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_IdleMaleFrontBodyMenuDO_SC();

void init_IdleMaleFrontBodyMenuDO_SC()
{
    BGSDefaultObject_ctor(IdleMaleFrontBodyMenuDO_SC, "IdleMaleFrontBodyMenu_DO", 0x51, "Chargen Only: The idle to change the camera/actor into male body modification mode.");
    atexit_atonexit(atexit_IdleMaleFrontBodyMenuDO_SC);
}
}   // namespace ns_init_IdleMaleFrontBodyMenuDO_SC

// @f4 0x142a6bf60  shared/animation/AnimationSystemUtils.cpp:85
extern unsigned char IdleMaleToFemaleSwitchDO_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_IdleMaleToFemaleSwitchDO_SC();

void init_IdleMaleToFemaleSwitchDO_SC()
{
    BGSDefaultObject_ctor(IdleMaleToFemaleSwitchDO_SC, "IdleMaleToFemaleSwitch_DO", 0x51, "Chargen Only: The idle to change the male to female.");
    atexit_atonexit(atexit_IdleMaleToFemaleSwitchDO_SC);
}

// @f4 0x142a6bfa0  shared/animation/AnimationSystemUtils.cpp:89
namespace ns_init_IdleSurgeryMenuBodyCamEndDO_SC {
extern unsigned char IdleSurgeryMenuBodyCamEndDO_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_IdleSurgeryMenuBodyCamEndDO_SC();

void init_IdleSurgeryMenuBodyCamEndDO_SC()
{
    BGSDefaultObject_ctor(IdleSurgeryMenuBodyCamEndDO_SC, "IdleSurgeryMenuBodyCamEnd_DO", 0x51, "Plastic Surgery: The idle to change the camera/actor out of male body modification mode.");
    atexit_atonexit(atexit_IdleSurgeryMenuBodyCamEndDO_SC);
}
}   // namespace ns_init_IdleSurgeryMenuBodyCamEndDO_SC

// @f4 0x142a6bfe0  shared/animation/AnimationSystemUtils.cpp:88
namespace ns_init_IdleSurgeryMenuBodyCamStartDO_SC {
extern unsigned char IdleSurgeryMenuBodyCamStartDO_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_IdleSurgeryMenuBodyCamStartDO_SC();

void init_IdleSurgeryMenuBodyCamStartDO_SC()
{
    BGSDefaultObject_ctor(IdleSurgeryMenuBodyCamStartDO_SC, "IdleSurgeryMenuBodyCamStart_DO", 0x51, "Plastic Surgery: The idle to change the camera/actor into male body modification mode.");
    atexit_atonexit(atexit_IdleSurgeryMenuBodyCamStartDO_SC);
}
}   // namespace ns_init_IdleSurgeryMenuBodyCamStartDO_SC

// @f4 0x142a6c020  shared/animation/AnimationSystemUtils.cpp:82
namespace ns_init_RobotModCameraSwitchDO_SC {
extern unsigned char RobotModCameraSwitchDO_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_RobotModCameraSwitchDO_SC();

void init_RobotModCameraSwitchDO_SC()
{
    BGSDefaultObject_ctor(RobotModCameraSwitchDO_SC, "RobotModCameraSwitchDO_SC", 6, "The action that gets called when the player presses a camera switch button in robot mod menu.");
    atexit_atonexit(atexit_RobotModCameraSwitchDO_SC);
}
}   // namespace ns_init_RobotModCameraSwitchDO_SC

// @f4 0x142a6c060  shared/animation/AnimationSystemUtils.cpp:100
namespace ns_init_SyncPointEventNames {
struct GlobalObject;
extern GlobalObject SyncPointEventNames_iSize;
void BSTArrayBase_ctor(GlobalObject* object);
void atexit_SyncPointEventNames();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_SyncPointEventNames()
{
    BSTArrayBase_ctor(&SyncPointEventNames_iSize);
    return atexit_atonexit(atexit_SyncPointEventNames);
}
}   // namespace ns_init_SyncPointEventNames

// @f4 0x142a6c080  shared/animation/AnimationSystemUtils.cpp:91
namespace ns_init_bApplyFootSyncVelocityChangeS {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bApplyFootSyncVelocityChangeS;   // INISetting "bApplyFootSyncVelocityChange:Animation"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bApplyFootSyncVelocityChangeS();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bApplyFootSyncVelocityChange:Animation": registers it with the INISettingCollection.
// src: STRING "bApplyFootSyncVelocityChange:Animation" (the key of the setting at bApplyFootSyncVelocityChangeS)
void InitINISetting_bApplyFootSyncVelocityChange_Animation()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bApplyFootSyncVelocityChangeS);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_bApplyFootSyncVelocityChangeS);
}
}   // namespace ns_init_bApplyFootSyncVelocityChangeS

// @f4 0x142a6c0e0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_AnimationSystemUtils {
extern float fHk2BSScaleSC_AnimationSystemUtils;
extern float fBS2HkScaleSC_AnimationSystemUtils;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_AnimationSystemUtils()
{
    fBS2HkScaleSC_AnimationSystemUtils = 1.0f / fHk2BSScaleSC_AnimationSystemUtils;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_AnimationSystemUtils

// @f4 0x142a6c100  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_AnimationSystemUtils {
extern float DEG_15_AnimationSystemUtils;
extern float fMaxAngleToConsiderForwardC_AnimationSystemUtils;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_AnimationSystemUtils()
{
    fMaxAngleToConsiderForwardC_AnimationSystemUtils = DEG_15_AnimationSystemUtils;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_AnimationSystemUtils

// @f4 0x142a6c120  bsanimation/AnimationSpeedInformation.h:148
extern float DEG_15_AnimationSystemUtils;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_AnimationSystemUtils;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_AnimationSystemUtils()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_AnimationSystemUtils = DEG_15_AnimationSystemUtils;
}

// @f4 0x142a6c1b0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_AnimationSystemUtils {
extern float DEG_1_AnimationSystemUtils;
extern float fSmallAngleS_AnimationSystemUtils;

void init_Movement_Constants_fSmallAngleS_AnimationSystemUtils()
{
    fSmallAngleS_AnimationSystemUtils = DEG_1_AnimationSystemUtils;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_AnimationSystemUtils

// @f4 0x142a6c1d0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_AnimationSystemUtils {
extern float DEG_1_AnimationSystemUtils;
extern float fSmallAngleSpeedS_AnimationSystemUtils;

void init_Movement_Constants_fSmallAngleSpeedS_AnimationSystemUtils()
{
    fSmallAngleSpeedS_AnimationSystemUtils = DEG_1_AnimationSystemUtils;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_AnimationSystemUtils

// @f4 0x142a6c1f0  shared/animation/AnimationSystemUtils.cpp:1502
namespace ns_init_spQueuedAnimationTextData {
extern uint8_t atexit_spQueuedAnimationTextData;
void* atexit_atonexit(void*);

void* init_spQueuedAnimationTextData(void) {
    return atexit_atonexit(&atexit_spQueuedAnimationTextData);
}
}   // namespace ns_init_spQueuedAnimationTextData

// @f4 0x142a6c2c0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_AnimationSystemUtils {
extern float fBS2HkScaleSC_AnimationSystemUtils;
extern float vBS2HkScaleSC_AnimationSystemUtils;
extern float vBS2HkScaleSC_m128_f32_1_AnimationSystemUtils;
extern float vBS2HkScaleSC_m128_f32_2_AnimationSystemUtils;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_AnimationSystemUtils()
{
    vBS2HkScaleSC_AnimationSystemUtils = fBS2HkScaleSC_AnimationSystemUtils;
    vBS2HkScaleSC_m128_f32_1_AnimationSystemUtils = fBS2HkScaleSC_AnimationSystemUtils;
    vBS2HkScaleSC_m128_f32_2_AnimationSystemUtils = fBS2HkScaleSC_AnimationSystemUtils;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_AnimationSystemUtils

// @f4 0x142a6c2f0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_AnimationSystemUtils {
extern float fHk2BSScaleSC_AnimationSystemUtils;
extern float vHk2BSScaleSC_AnimationSystemUtils;
extern float vHk2BSScaleSC_m128_f32_1_AnimationSystemUtils;
extern float vHk2BSScaleSC_m128_f32_2_AnimationSystemUtils;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_AnimationSystemUtils()
{
    vHk2BSScaleSC_AnimationSystemUtils = fHk2BSScaleSC_AnimationSystemUtils;
    vHk2BSScaleSC_m128_f32_1_AnimationSystemUtils = fHk2BSScaleSC_AnimationSystemUtils;
    vHk2BSScaleSC_m128_f32_2_AnimationSystemUtils = fHk2BSScaleSC_AnimationSystemUtils;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_AnimationSystemUtils

// @f4 0x142bc2410
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_AnimationSystemUtils {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_AnimationSystemUtils()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_AnimationSystemUtils

// @f4 0x142bc2420
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_AnimationSystemUtils {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_AnimationSystemUtils()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_AnimationSystemUtils

// @f4 0x142bc2430
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_AnimationSystemUtils()
{
}

// @f4 0x142bc2440
namespace ns_atexit_ActionChangeAnimArchetypeDO_SC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ActionChangeAnimArchetypeDO_SC;
void BGSDefaultObject_dtor(void *object);

void atexit_ActionChangeAnimArchetypeDO_SC() { BGSDefaultObject_dtor(&ActionChangeAnimArchetypeDO_SC); }
}   // namespace ns_atexit_ActionChangeAnimArchetypeDO_SC

// @f4 0x142bc2450
namespace ns_atexit_ActionChangeAnimFlavorDO_SC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ActionChangeAnimFlavorDO_SC;
void BGSDefaultObject_dtor(void *object);

void atexit_ActionChangeAnimFlavorDO_SC() { BGSDefaultObject_dtor(&ActionChangeAnimFlavorDO_SC); }
}   // namespace ns_atexit_ActionChangeAnimFlavorDO_SC

// @f4 0x142bc2460
namespace ns_atexit_ActionDeferredKillDO_SC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ActionDeferredKillDO_SC;
void BGSDefaultObject_dtor(void *object);

void atexit_ActionDeferredKillDO_SC() { BGSDefaultObject_dtor(&ActionDeferredKillDO_SC); }
}   // namespace ns_atexit_ActionDeferredKillDO_SC

// @f4 0x142bc2470
namespace ns_atexit_ActionEnterDialogueCameraStateDO_SC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ActionEnterDialogueCameraStateDO_SC;
void BGSDefaultObject_dtor(void *object);

void atexit_ActionEnterDialogueCameraStateDO_SC() { BGSDefaultObject_dtor(&ActionEnterDialogueCameraStateDO_SC); }
}   // namespace ns_atexit_ActionEnterDialogueCameraStateDO_SC

// @f4 0x142bc2480
namespace ns_atexit_ActionFlinchStartDO_SC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ActionFlinchStartDO_SC;
void BGSDefaultObject_dtor(void *object);

void atexit_ActionFlinchStartDO_SC() { BGSDefaultObject_dtor(&ActionFlinchStartDO_SC); }
}   // namespace ns_atexit_ActionFlinchStartDO_SC

// @f4 0x142bc2490
namespace ns_atexit_ActionIdleFlavorDO_SC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ActionIdleFlavorDO_SC;
void BGSDefaultObject_dtor(void *object);

void atexit_ActionIdleFlavorDO_SC() { BGSDefaultObject_dtor(&ActionIdleFlavorDO_SC); }
}   // namespace ns_atexit_ActionIdleFlavorDO_SC

// @f4 0x142bc24a0
namespace ns_atexit_ActionInitializeToBaseStateDO_SC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ActionInitializeToBaseStateDO_SC;
void BGSDefaultObject_dtor(void *object);

void atexit_ActionInitializeToBaseStateDO_SC() { BGSDefaultObject_dtor(&ActionInitializeToBaseStateDO_SC); }
}   // namespace ns_atexit_ActionInitializeToBaseStateDO_SC

// @f4 0x142bc24b0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ActionInstantAttackReset_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_ActionInstantAttackReset_DO() { BGSDefaultObject_dtor(&ActionInstantAttackReset_DO); }

// @f4 0x142bc24c0
namespace ns_atexit_ActionInstantInitializeToBaseStateDO_SC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ActionInstantInitializeToBaseStateDO_SC;
void BGSDefaultObject_dtor(void *object);

void atexit_ActionInstantInitializeToBaseStateDO_SC() { BGSDefaultObject_dtor(&ActionInstantInitializeToBaseStateDO_SC); }
}   // namespace ns_atexit_ActionInstantInitializeToBaseStateDO_SC

// @f4 0x142bc24d0
namespace ns_atexit_ActionPerkCannibalDO_SC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ActionPerkCannibalDO_SC;
void BGSDefaultObject_dtor(void *object);

void atexit_ActionPerkCannibalDO_SC() { BGSDefaultObject_dtor(&ActionPerkCannibalDO_SC); }
}   // namespace ns_atexit_ActionPerkCannibalDO_SC

// @f4 0x142bc24e0
namespace ns_atexit_ActionPerkSandmanDO_SC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ActionPerkSandmanDO_SC;
void BGSDefaultObject_dtor(void *object);

void atexit_ActionPerkSandmanDO_SC() { BGSDefaultObject_dtor(&ActionPerkSandmanDO_SC); }
}   // namespace ns_atexit_ActionPerkSandmanDO_SC

// @f4 0x142bc24f0
namespace ns_atexit_ActionUnconsciousStateEndDO_SC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ActionUnconsciousStateEndDO_SC;
void BGSDefaultObject_dtor(void *object);

void atexit_ActionUnconsciousStateEndDO_SC() { BGSDefaultObject_dtor(&ActionUnconsciousStateEndDO_SC); }
}   // namespace ns_atexit_ActionUnconsciousStateEndDO_SC

// @f4 0x142bc2500
namespace ns_atexit_ActionUnconsciousStateStartDO_SC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ActionUnconsciousStateStartDO_SC;
void BGSDefaultObject_dtor(void *object);

void atexit_ActionUnconsciousStateStartDO_SC() { BGSDefaultObject_dtor(&ActionUnconsciousStateStartDO_SC); }
}   // namespace ns_atexit_ActionUnconsciousStateStartDO_SC

// @f4 0x142bc2510
namespace ns_atexit_IdleFemaleFrontBodyMenuDO_SC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IdleFemaleFrontBodyMenuDO_SC;
void BGSDefaultObject_dtor(void *object);

void atexit_IdleFemaleFrontBodyMenuDO_SC() { BGSDefaultObject_dtor(&IdleFemaleFrontBodyMenuDO_SC); }
}   // namespace ns_atexit_IdleFemaleFrontBodyMenuDO_SC

// @f4 0x142bc2520
namespace ns_atexit_IdleFemaleToMaleSwitchDO_SC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IdleFemaleToMaleSwitchDO_SC;
void BGSDefaultObject_dtor(void *object);

void atexit_IdleFemaleToMaleSwitchDO_SC() { BGSDefaultObject_dtor(&IdleFemaleToMaleSwitchDO_SC); }
}   // namespace ns_atexit_IdleFemaleToMaleSwitchDO_SC

// @f4 0x142bc2530
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IdleMaleFrontBodyMenuDO_SC;
void BGSDefaultObject_dtor(void *object);

void atexit_IdleMaleFrontBodyMenuDO_SC() { BGSDefaultObject_dtor(&IdleMaleFrontBodyMenuDO_SC); }

// @f4 0x142bc2540
namespace ns_atexit_IdleMaleToFemaleSwitchDO_SC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IdleMaleToFemaleSwitchDO_SC;
void BGSDefaultObject_dtor(void *object);

void atexit_IdleMaleToFemaleSwitchDO_SC() { BGSDefaultObject_dtor(&IdleMaleToFemaleSwitchDO_SC); }
}   // namespace ns_atexit_IdleMaleToFemaleSwitchDO_SC

// @f4 0x142bc2550
namespace ns_atexit_IdleSurgeryMenuBodyCamEndDO_SC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IdleSurgeryMenuBodyCamEndDO_SC;
void BGSDefaultObject_dtor(void *object);

void atexit_IdleSurgeryMenuBodyCamEndDO_SC() { BGSDefaultObject_dtor(&IdleSurgeryMenuBodyCamEndDO_SC); }
}   // namespace ns_atexit_IdleSurgeryMenuBodyCamEndDO_SC

// @f4 0x142bc2560
namespace ns_atexit_IdleSurgeryMenuBodyCamStartDO_SC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IdleSurgeryMenuBodyCamStartDO_SC;
void BGSDefaultObject_dtor(void *object);

void atexit_IdleSurgeryMenuBodyCamStartDO_SC() { BGSDefaultObject_dtor(&IdleSurgeryMenuBodyCamStartDO_SC); }
}   // namespace ns_atexit_IdleSurgeryMenuBodyCamStartDO_SC

// @f4 0x142bc2570
namespace ns_atexit_RobotModCameraSwitchDO_SC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char RobotModCameraSwitchDO_SC;
void BGSDefaultObject_dtor(void *object);

void atexit_RobotModCameraSwitchDO_SC() { BGSDefaultObject_dtor(&RobotModCameraSwitchDO_SC); }
}   // namespace ns_atexit_RobotModCameraSwitchDO_SC

// @f4 0x142bc2580
namespace ns_atexit_SyncPointEventNames {
// src: RTTI
class BSFixedString
{
public:
    ~BSFixedString();
    void* pData;
};

extern "C" uint32_t SyncPointEventNames;
extern "C" BSFixedString* SyncPointEventNames_ExtendedBuffer_Core_Buffer_InternalA_0;
extern "C" uint32_t SyncPointEventNames_iSize;

extern "C" void BSTSmallArrayHeapAllocatorCore_Deallocate(void* array);
extern "C" void BSTArrayBase_dtor(void* storage);

void atexit_SyncPointEventNames()
{
    uint32_t rawSize = SyncPointEventNames;
    BSFixedString* stored = SyncPointEventNames_ExtendedBuffer_Core_Buffer_InternalA_0;
    uint32_t inlineFlag = rawSize >> 31;

    if (inlineFlag != 0 || stored != 0)
    {
        BSFixedString* elements = (BSFixedString*)&SyncPointEventNames_ExtendedBuffer_Core_Buffer_InternalA_0;
        if (inlineFlag == 0)
            elements = stored;

        uint32_t count = SyncPointEventNames_iSize;
        for (uint32_t i = 0; i < count; ++i)
            elements[i].~BSFixedString();

        BSTSmallArrayHeapAllocatorCore_Deallocate(&SyncPointEventNames);
        SyncPointEventNames_iSize = 0;
    }

    BSTArrayBase_dtor(&SyncPointEventNames_iSize);
}
}   // namespace ns_atexit_SyncPointEventNames

// @f4 0x142bc2610
namespace ns_atexit_AnimationSystemUtils_QAllowRotationEvent_allowRotationEventSC {
struct GlobalObject;
extern GlobalObject allowRotationEventSC_PayloadC_pData;
void BSFixedString_dtor(GlobalObject* object);
void AnimationSystemUtils_QAllowRotationEvent_helper();
int BSFixedString_dtor(void (*function)());

// Constructs a global object and schedules its destruction.
int atexit_AnimationSystemUtils_QAllowRotationEvent_allowRotationEventSC()
{
    BSFixedString_dtor(&allowRotationEventSC_PayloadC_pData);
    return BSFixedString_dtor(AnimationSystemUtils_QAllowRotationEvent_helper);
}
}   // namespace ns_atexit_AnimationSystemUtils_QAllowRotationEvent_allowRotationEventSC

// @f4 0x142bc2630
namespace ns_atexit_AnimationSystemUtils_QAnimationDrivenEvent_animationDrivenEventSC {
struct GlobalObject;
extern GlobalObject animationDrivenEventSC_PayloadC_pData;
void BSFixedString_dtor(GlobalObject* object);
void AnimationSystemUtils_QAnimationDrivenEvent_helper();
int BSFixedString_dtor(void (*function)());

// Constructs a global object and schedules its destruction.
int atexit_AnimationSystemUtils_QAnimationDrivenEvent_animationDrivenEventSC()
{
    BSFixedString_dtor(&animationDrivenEventSC_PayloadC_pData);
    return BSFixedString_dtor(AnimationSystemUtils_QAnimationDrivenEvent_helper);
}
}   // namespace ns_atexit_AnimationSystemUtils_QAnimationDrivenEvent_animationDrivenEventSC

// @f4 0x142bc2650
namespace ns_atexit_bApplyFootSyncVelocityChangeS {
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_INISettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_INISettingCollection_pCollection;

// src: STRING "bApplyFootSyncVelocityChange:Animation" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *bApplyFootSyncVelocityChangeS;

void SettingDestructor_bApplyFootSyncVelocityChange_Animation()
{
    bApplyFootSyncVelocityChangeS = &SettingT_INISettingCollection_vftable;

    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Remove(&bApplyFootSyncVelocityChangeS);

    Setting_dtor(&bApplyFootSyncVelocityChangeS);
}
}   // namespace ns_atexit_bApplyFootSyncVelocityChangeS

// @f4 0x142bc2690
namespace ns_atexit_fMaxVelocityChangePercentS {
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_INISettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_INISettingCollection_pCollection;

// src: STRING "fMaxVelocityAdjustPercent:Animation" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *fMaxVelocityChangePercentS;

void SettingDestructor_fMaxVelocityAdjustPercent_Animation()
{
    fMaxVelocityChangePercentS = &SettingT_INISettingCollection_vftable;

    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Remove(&fMaxVelocityChangePercentS);

    Setting_dtor(&fMaxVelocityChangePercentS);
}
}   // namespace ns_atexit_fMaxVelocityChangePercentS

// @f4 0x142bc26d0
namespace ns_atexit_AnimationSystemUtils_QMotionDrivenEvent_motionDrivenEventSC {
struct GlobalObject;
extern GlobalObject motionDrivenEventSC_PayloadC_pData;
void BSFixedString_dtor(GlobalObject* object);
void AnimationSystemUtils_QMotionDrivenEvent_helper();
int BSFixedString_dtor(void (*function)());

// Constructs a global object and schedules its destruction.
int atexit_AnimationSystemUtils_QMotionDrivenEvent_motionDrivenEventSC()
{
    BSFixedString_dtor(&motionDrivenEventSC_PayloadC_pData);
    return BSFixedString_dtor(AnimationSystemUtils_QMotionDrivenEvent_helper);
}
}   // namespace ns_atexit_AnimationSystemUtils_QMotionDrivenEvent_motionDrivenEventSC

// @f4 0x142bc26f0
namespace ns_atexit_spQueuedAnimationTextData {
struct IOTask
{
    virtual ~IOTask();
    unsigned char unknown[0x28];
    volatile long refs;
};
extern IOTask* spQueuedAnimationTextData;

void atexit_spQueuedAnimationTextData()
{
    IOTask* object = spQueuedAnimationTextData;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        delete object;
}
}   // namespace ns_atexit_spQueuedAnimationTextData
