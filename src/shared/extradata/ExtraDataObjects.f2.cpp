// Functions of shared/extradata/ExtraDataObjects in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiMatrix3.h"
#include "BSExtraData.h"
#include "NiBound.h"
#include "NiTransform.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include <math.h>
#include <float.h>
#include "BSTArray.h"
#include "NiPointer.h"
#include "types/NiTimeController.h"
#include "types/NiExtraDataContainer.h"
#include "types/NiCollisionObject.h"
#include "types/BGSEntryPoint.h"

// @f4 0x1400b7e30  shared/extradata/ExtraDataObjects.cpp:523
struct ObjectReference;

struct Form
{
    const void* methods;
    const void* sourceFiles;
    uint32_t flags;
    uint32_t formId;
};

extern ObjectReference* pPlayer_2;
bool BGSEntryPoint_HandleEntryPoint(int32_t condition, ObjectReference* subject, float* result, ...);

bool REFR_LOCK_IsBroken(const Form* form)
{
    float conditionResult = 0.0f;
    BGSEntryPoint_HandleEntryPoint(BGSEntryPoint::IGNORE_BROKEN_LOCK, pPlayer_2, &conditionResult);
    return form->formId >= (conditionResult != 0.0f ? 2u : 1u);
}

// @f4 0x1400b8810  shared/extradata/ExtraDataObjects.cpp:1148
struct ExtraCmp8810
{
    uint64_t unk00;
    uint64_t unk08;
    uint16_t unk10;
    uint8_t unk12;
    uint8_t unk13;
    uint32_t unk14;
    float unk18;
};

bool ExtraHealth_CompareImpl(const ExtraCmp8810* a, const ExtraCmp8810* b)
{
    return b->unk18 != a->unk18;
}

// @f4 0x1400b8860  shared/extradata/ExtraDataObjects.cpp:1162
namespace ns_ExtraTimeLeft_CompareImpl {
struct FloatCmp {
    uint64_t unk00;
    uint64_t unk08;
    uint16_t unk10;
    uint8_t unk12;
    uint8_t pad13[5];
    float value18;

    bool compare(const FloatCmp* other) const {
        return other->value18 != value18;
    }
};

bool ExtraTimeLeft_CompareImpl(FloatCmp* self, FloatCmp* arCompare) {
    return self->compare(arCompare);
}
}   // namespace ns_ExtraTimeLeft_CompareImpl

// @f4 0x1400b88b0  shared/extradata/ExtraDataObjects.cpp:1177
namespace ns_ExtraCharge_CompareImpl {
struct FloatCmp {
    uint64_t unk00;
    uint64_t unk08;
    uint16_t unk10;
    uint8_t unk12;
    uint8_t pad13[5];
    float value18;

    bool compare(const FloatCmp* other) const {
        return other->value18 != value18;
    }
};

bool ExtraCharge_CompareImpl(FloatCmp* self, FloatCmp* arCompare) {
    return self->compare(arCompare);
}
}   // namespace ns_ExtraCharge_CompareImpl

// @f4 0x1400b8920  shared/extradata/ExtraDataObjects.cpp:1199
namespace ns_ExtraScale_CompareImpl {
struct FloatCmp {
    uint64_t unk00;
    uint64_t unk08;
    uint16_t unk10;
    uint8_t unk12;
    uint8_t pad13[5];
    float value18;

    bool compare(const FloatCmp* other) const {
        return other->value18 != value18;
    }
};

bool ExtraScale_CompareImpl(FloatCmp* self, FloatCmp* arCompare) {
    return self->compare(arCompare);
}
}   // namespace ns_ExtraScale_CompareImpl

// @f4 0x1400bd3b0  shared/extradata/ExtraDataObjects.cpp:3114
struct ExtraTimeLeft
{
    uint8_t unk00[0x18];
    float value;
};

bool ExtraRadius_CompareImpl(ExtraTimeLeft* a, ExtraTimeLeft* b)
{
    return b->value != a->value;
}

// @f4 0x1400c08d0  shared/extradata/ExtraDataObjects.cpp:4052
struct FloatCmp_08d0 {
    char pad[0x18];
    float field18;
};

bool ExtraHeadTrackingWeight_CompareImpl(FloatCmp_08d0* a, FloatCmp_08d0* b)
{
    return b->field18 != a->field18;
}

// @f4 0x1400c08f0  shared/extradata/ExtraDataObjects.cpp:4059
struct FloatCmp_08f0 {
    char pad[0x18];
    float field18;
};

bool ExtraFavorCost_CompareImpl(FloatCmp_08f0* a, FloatCmp_08f0* b)
{
    return b->field18 != a->field18;
}

// @f4 0x1400c16d0  shared/extradata/ExtraDataObjects.cpp:4135
namespace ns_ExtraAttachedArrows3D_Update {
typedef unsigned __int64 Tick;
extern "C" __declspec(dllimport) Tick __stdcall GetTickCount64();
extern float fAttachedArrowAgeMax_uValue_str;
extern bool BSFadeNode_bFadeEnabled;

struct FadeNode {
  unsigned char sceneObject[0x108];
  Tick flags;
  unsigned char fadeParameters[0x90];
  float fade;
  bool flagged(unsigned bit) const { return ((flags >> bit) & 1) != 0; }
};
struct SceneObject {
  void **vtable;
  unsigned char objectState[0x100];
  Tick flags;
  bool isNode() const { return ((flags >> 14) & 1) != 0; }
  FadeNode *asNode() {
    typedef FadeNode *(*GetNode)(SceneObject *);
    return reinterpret_cast<GetNode>(vtable[6])(this);
  }
};
struct FadeEntry {
  SceneObject *object;
  Tick queued;
  void *context;
  bool complete() const {
    if (!object || !object->isNode())
      return false;
    FadeNode *n = object->asNode();
    return n && ((!n->flagged(15) && BSFadeNode_bFadeEnabled && n->fade <= 0.0f) ||
                 (n->flagged(38) && n->fade == 1.0f));
  }
  bool transitioning() const {
    if (!object || !object->isNode())
      return false;
    FadeNode *n = object->asNode();
    return n && (n->flagged(38) || (n->fade > 0.0f && n->fade < 1.0f));
  }
  void beginFade() const {
    if (!object || !object->isNode())
      return;
    FadeNode *n = object->asNode();
    if (n) {
      n->flags &= ~(Tick(1) << 15);
      n->flags |= Tick(1) << 38;
    }
  }
};
extern void ExtraAttachedArrows3D_DataItem_ReplaceWithNULL(FadeEntry *);
struct ExtraAttachedArrows3D {
  unsigned char metadata[0x18];
  FadeEntry *DataArray_pBuffer;
  unsigned __int64 capacity;
  unsigned DataArray_iSize;
  unsigned cursorState;
  unsigned short tail, head;
  bool expired(unsigned short i) const {
    FadeEntry *first = DataArray_pBuffer;
    Tick now = GetTickCount64();
    return float(now - first[i].queued) >= fAttachedArrowAgeMax_uValue_str * 1000.0f;
  }
    void Update(bool checkFade);
};

void ExtraAttachedArrows3D::Update(bool abFade) {
  unsigned short index = head;
  const unsigned short start = index;
  while (expired(index)) {
    if (!abFade || DataArray_pBuffer[index].complete()) {
      ExtraAttachedArrows3D_DataItem_ReplaceWithNULL(&DataArray_pBuffer[index]);
      if (++head == DataArray_iSize)
        head = 0;
    } else if (!DataArray_pBuffer[index].transitioning()) {
      DataArray_pBuffer[index].beginFade();
    }
    if (++index == DataArray_iSize)
      index = 0;
    if (index == start)
      break;
  }
}
}   // namespace ns_ExtraAttachedArrows3D_Update

// @f4 0x1400c1c50  shared/extradata/ExtraDataObjects.cpp:4213
namespace ns_ExtraAttachedArrows3D_DataItem_IsVisible {
extern bool BSFadeNode_bFadeEnabled;
extern float real_3f800000;





class BSFadeNode;

class NiObject : public NiRefObject
{
public:
    virtual void* GetRTTI() const;
    virtual void* IsNode();
    virtual void* IsSwitchNode();
    virtual void* IsFadeNode();
    virtual BSFadeNode* GetAsBSFadeNode();
};

class NiObjectNET : public NiObject
{
public:
    const char* m_kName;
    NiTimeController* m_spControllers;
    NiExtraDataContainer* m_spExtraData;
};

class NiAVObject : public NiObjectNET
{
public:
    NiAVObject* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiTransform m_kPreviousWorld;
    NiBound m_kWorldBound;
    NiCollisionObject* m_spCollisionObject;
    unsigned long long m_uFlags;
    void* m_pUserData;
    float m_fFadeAmount;
    unsigned int m_uiFlagsEx;

    bool GetFlag(unsigned int bit) const
    {
        return ((m_uFlags >> bit) & 1) != 0;
    }
};

class NiNode : public NiAVObject
{
public:
    NiAVObject** m_ppkChildren;
    unsigned short m_usArraySize;
    unsigned short m_usAllocSize;
    unsigned short m_usGrowBy;
    unsigned short m_usNumValid;
    void* m_spEffectList;
    void* m_pNodeUserData;
};

class BSFadeNode : public NiNode
{
public:
    void* m_pGeomGroup0;
    void* m_pGeomGroup1;
    void* m_pGeomGroup2;
    void* m_pGeomGroup3;
    void* m_pGeomGroup4;
    void* m_pGeomGroup5;
    float m_fNearDistSqr;
    float m_fFarDistSqr;
    float m_fLastFade;
    float m_fCurrentFadeAlpha;
    float m_fBoundRadius;
    float m_fTimeSinceUpdate;
    unsigned int m_uiFrameCounter;
    float m_fFadeStart;
    float m_fFadeEnd;
    float m_fFadeMax;
    float m_fFadeScale;
    float m_fFadeTimer;
    float m_fCurrentFade;
};

class BGSProjectile;

namespace ExtraAttachedArrows3D
{
class DataItem
{
public:
    NiPointer<NiAVObject> spArrow3D;
    unsigned __int64 uiTimeStamp;
    BGSProjectile* pSource;

    bool IsVisible() const;
};
}

struct FadeCheckResult
{
    BSFadeNode* pFadeNode;
    bool bVisible;
};

static inline FadeCheckResult CheckArrowFade(NiAVObject* apArrow)
{
    FadeCheckResult res;
    if (apArrow && apArrow->GetFlag(14))
    {
        BSFadeNode* pNode = apArrow->GetAsBSFadeNode();
        res.pFadeNode = pNode;
        if (pNode && !pNode->GetFlag(15) && BSFadeNode_bFadeEnabled && pNode->m_fCurrentFade <= 0.0f)
        {
            res.bVisible = false;
            return res;
        }
    }
    else
    {
        res.pFadeNode = 0;
    }
    res.bVisible = true;
    return res;
}

// src: PC_PDB_2019 0x1400c1c50
bool ExtraAttachedArrows3D::DataItem::IsVisible() const
{
    FadeCheckResult res = CheckArrowFade(spArrow3D);
    if (!res.bVisible)
        return false;
    if (res.pFadeNode && res.pFadeNode->GetFlag(38) && res.pFadeNode->m_fCurrentFade == real_3f800000)
        return false;
    return true;
}
}   // namespace ns_ExtraAttachedArrows3D_DataItem_IsVisible

// @f4 0x1400c1ce0  shared/extradata/ExtraDataObjects.cpp:4227
namespace ns_ExtraAttachedArrows3D_DataItem_IsFadingOut {
struct NiObject {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual __int64 s6();
};

extern unsigned char real_3f800000[];

unsigned char ExtraAttachedArrows3D_DataItem_IsFadingOut(__int64 self)
{
    __int64 v1002;
    __int64 v1003;
    __int64 v1001;
    __int64 v1004;
    __int64 v1017;

    float v1019;
    float v1020;
    unsigned char v1021;
    unsigned char v1022;
    {
    unsigned char t2;
    unsigned char t6;
    v1002 = (__int64)(*(__int64*)((char*)((__int64)(self))));
    if (v1002 != (__int64)0) {
        __int64 v1018;
          v1003 = (unsigned int)(*(unsigned int*)((char*)(v1002) + 264));
        v1001 = (__int64)((unsigned __int64)(v1003) >> (unsigned char)14);
        t2 = (unsigned char)((unsigned char)(v1001) & (unsigned char)1);
        if (t2 != (unsigned char)0) {
            {
                  __int64& v1004_in1 = v1004;
                  __int64 v1002_in1 = v1002;
                  __int64& v1001_in1 = v1001;
                  v1004_in1 = (__int64)(*(__int64*)((char*)(v1002_in1)));
                  v1001_in1 = (__int64)((NiObject*)(v1002_in1))->s6();
              }
            if (v1001 != (__int64)0) {
                v1017 = (__int64)(*(__int64*)((char*)(v1001) + 264));
                v1018 = (__int64)((unsigned __int64)(v1017) >> (unsigned char)38);
                t6 = (unsigned char)((unsigned char)(v1018) & (unsigned char)1);
                if (t6 == (unsigned char)0) {
                    v1019 = (float)(*(float*)((char*)(v1001) + 416));
                    v1020 = (float)((float)0);
                    if (v1019 <= v1020) goto LocalL;
                    if (v1019 >= (float)(*(float*)real_3f800000)) goto LocalL;
                }
                v1021 = (unsigned char)((unsigned char)1);
                return (unsigned char)(v1021);
            }
        }
    }
    }
    LocalL:;
    v1022 = (unsigned char)((unsigned char)0);
    return (unsigned char)(v1022);
}
}   // namespace ns_ExtraAttachedArrows3D_DataItem_IsFadingOut

// @f4 0x1400c2710  shared/extradata/ExtraDataObjects.cpp:4907
namespace ns_ExtraRefrPath_SetupTranslation {
extern const float real_7f7fffff;  // Largest finite float.

struct NiPoint3 {
    float x, y, z;
    NiPoint3& operator+=(const NiPoint3& delta)
    {
        x += delta.x;
        y += delta.y;
        z += delta.z;
        return *this;
    }
    void operator=(const NiPoint3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
    }
};
extern NiPoint3 NiPoint3_ZERO;

class ExtraRefrPath {
public:
    uint8_t baseData[0x18];
    NiPoint3 startPosition, startTangent, startRotation;
    NiPoint3 endPosition, endTangent, endRotation;
    float speed, maxRotationSpeed;
    float distanceTraveled, elapsed;

    void SetTranslation(const NiPoint3& from, const NiPoint3& rotation,
                        const NiPoint3& to, const NiPoint3& targetRotation,
                        float linearSpeed, float angularSpeed);
};

static __forceinline void WrapAngle(float& angle)
{
    const float pi = 3.14159265358979323846f;
    if (angle > pi)
        angle = fmodf(angle - (-pi), 2 * pi) - pi;
    else if (angle < -pi)
        angle = fmodf(angle - (-pi), 2 * pi) + pi;
}

static __forceinline void WrapAngles(NiPoint3& angles)
{
    WrapAngle(angles.x);
    WrapAngle(angles.y);
    WrapAngle(angles.z);
}

// src: ExtraRefrPath RTTI and the moving-reference setup caller.
// The rotation difference is wrapped before adding it to the starting angles.
void ExtraRefrPath::SetTranslation(const NiPoint3& arStartPos, const NiPoint3& arStartEuler,
                                   const NiPoint3& arGoalPos, const NiPoint3& arGoalEuler,
                                   float afSpeed, float afMaxRotSpeed)
{
    startPosition = arStartPos;
    startTangent = NiPoint3_ZERO;
    startRotation = arStartEuler;
    endPosition = arGoalPos;
    endTangent = NiPoint3_ZERO;

    NiPoint3 delta = {arGoalEuler.x - arStartEuler.x, arGoalEuler.y - arStartEuler.y,
                      arGoalEuler.z - arStartEuler.z};
    WrapAngles(delta);
    endRotation = startRotation;
    endRotation += delta;
    WrapAngles(startRotation);
    WrapAngles(endRotation);
    speed = afSpeed;
    maxRotationSpeed = afMaxRotSpeed == 0 ? real_7f7fffff : afMaxRotSpeed;
    distanceTraveled = 0;
    elapsed = 0;
}
}   // namespace ns_ExtraRefrPath_SetupTranslation

// @f4 0x1400c2ac0  shared/extradata/ExtraDataObjects.cpp:4952
namespace ns_ExtraRefrPath_SetupSpline {
extern "C" float fmodf(float value, float divisor);

struct NiPoint3 {
    float axis[3];
    void SetScaled(const float* direction, float scale) {
        axis[0] = direction[0] * scale;
        axis[1] = direction[1] * scale;
        axis[2] = direction[2] * scale;
    }
};

struct NiMatrix3 {
    __declspec(align(16)) float rows[3][4];
};

extern void NiMatrix3_FromEulerAnglesXYZ(NiMatrix3* rotation, float x, float y, float z);

struct PathEndpoint {
    NiPoint3 position, tangent, angles;
};

struct ExtraRefrPath {
    NiPoint3 controlPoints[2];
    PathEndpoint start, end;
    float duration, limit, elapsed;
    unsigned int eType;
    void SetupSpline(const NiPoint3& startPosition, const NiPoint3& startAngles, const NiPoint3& endPosition, const NiPoint3& endAngles, float scale, float duration, float limit);
};

void ExtraRefrPath::SetupSpline(const NiPoint3& arStartPos,
                   const NiPoint3& arStartEuler, const NiPoint3& arGoalPos,
                   const NiPoint3& arGoalEuler, float afTangentMagnitude, float afSpeed, float afMaxRotSpeed) {
    this->start.position = arStartPos;
    this->end.position = arGoalPos;
    this->start.angles = arStartEuler;
    this->end.angles = arGoalEuler;

    const float pi = 3.14159265358979323846f;
    const float lower = -pi;
    float& startX = this->start.angles.axis[0];
    if (startX > pi)
        startX = fmodf(startX - lower, 2.0f * pi) - pi;
    else if (startX < lower)
        startX = fmodf(startX - lower, 2.0f * pi) + pi;
    float& startY = this->start.angles.axis[1];
    if (startY > pi)
        startY = fmodf(startY - lower, 2.0f * pi) - pi;
    else if (startY < lower)
        startY = fmodf(startY - lower, 2.0f * pi) + pi;
    float& startZ = this->start.angles.axis[2];
    if (startZ > pi)
        startZ = fmodf(startZ - lower, 2.0f * pi) - pi;
    else if (startZ < lower)
        startZ = fmodf(startZ - lower, 2.0f * pi) + pi;
    float& endX = this->end.angles.axis[0];
    if (endX > pi)
        endX = fmodf(endX - lower, 2.0f * pi) - pi;
    else if (endX < lower)
        endX = fmodf(endX - lower, 2.0f * pi) + pi;
    float& endY = this->end.angles.axis[1];
    if (endY > pi)
        endY = fmodf(endY - lower, 2.0f * pi) - pi;
    else if (endY < lower)
        endY = fmodf(endY - lower, 2.0f * pi) + pi;
    float& endZ = this->end.angles.axis[2];
    if (endZ > pi)
        endZ = fmodf(endZ - lower, 2.0f * pi) - pi;
    else if (endZ < lower)
        endZ = fmodf(endZ - lower, 2.0f * pi) + pi;

    NiMatrix3 startRot, goalRot;
    NiMatrix3_FromEulerAnglesXYZ(&startRot, this->start.angles.axis[0], this->start.angles.axis[1], this->start.angles.axis[2]);
    this->start.tangent.SetScaled(startRot.rows[1], afTangentMagnitude);
    NiMatrix3_FromEulerAnglesXYZ(&goalRot, this->end.angles.axis[0], this->end.angles.axis[1], this->end.angles.axis[2]);
    this->end.tangent.SetScaled(goalRot.rows[1], afTangentMagnitude);
    this->duration = afSpeed;
    this->limit = afMaxRotSpeed == 0.0f ? FLT_MAX : afMaxRotSpeed;
    elapsed = 0.0f;
    eType = 1;
}
}   // namespace ns_ExtraRefrPath_SetupSpline

// @f4 0x1400c3fb0  shared/extradata/ExtraDataObjects.cpp:5364
struct Cmp6 {
    char unk00[0x58];
    float f0;
    float f1;
    float f2;
    float f3;
    float f4;
    float f5;
};

bool ExtraWaterCurrentZoneData_CompareImpl(const Cmp6* a, const Cmp6* b)
{
    return a->f0 != b->f0 || a->f1 != b->f1 || a->f2 != b->f2
        || a->f3 != b->f3 || a->f4 != b->f4 || a->f5 != b->f5;
}

// @f4 0x1400c4c50  shared/extradata/ExtraDataObjects.cpp:5610
// Stand-in for ExtraBendableSplineParams.
struct LocalExtraBendableSplineParams {
    void* vftable;       // 00
    void* next;          // 08
    char pad10[8];
    float startRadius;   // 18
    float endRadius;     // 1C
    float waviness;      // 20
    float slack;         // 24
    float thickness;     // 28
    bool detached;       // 2C

    bool ExtraBendableSplineParams_CompareImpl(const LocalExtraBendableSplineParams* other) const;
};

// src: RTTI - ExtraBendableSplineParams, virtual function slot 1: whether `other` holds different parameters.
bool LocalExtraBendableSplineParams::ExtraBendableSplineParams_CompareImpl(const LocalExtraBendableSplineParams* other) const
{
    return startRadius != other->startRadius || endRadius != other->endRadius || waviness != other->waviness ||
           slack != other->slack || thickness != other->thickness || detached != other->detached;
}

// @f4 0x1400c4eb0  shared/extradata/ExtraDataObjects.cpp:5619
extern float real_38d1b717;
extern float real_41200000;
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;

struct ExtraBendableSplineParams
{
    uint8_t unknown000[0x18];
    float Data_fSlack;
    float Data_fThickness;
    float Data_HalfExtents_x;
    float Data_HalfExtents_y;
    float Data_HalfExtents_z;
    uint8_t Data_bEndDetached;
    bool IsDefault();
};

bool ExtraBendableSplineParams::IsDefault()
{
    if (fabsf(Data_fSlack) <= real_38d1b717 &&
        fabsf(Data_fThickness - real_41200000) <= real_38d1b717 &&
        NiPoint3_ZERO == Data_HalfExtents_x &&
        NiPoint3_ZERO_y == Data_HalfExtents_y &&
        NiPoint3_ZERO_z == Data_HalfExtents_z &&
        Data_bEndDetached == 0)
        return true;
    return false;
}

// @f4 0x1400c6170  shared/extradata/ExtraDataObjects.cpp:5942
struct Cmp2 {
    char unk00[0x18];
    float f0;
    float f1;
};

bool ExtraRangedDistOverride_CompareImpl(const Cmp2* a, const Cmp2* b)
{
    return a->f1 != b->f1 || a->f0 != b->f0;
}

// @f4 0x1400c6340  shared/extradata/ExtraDataObjects.cpp:5985

namespace TESObjectACTIDefs {
struct RadioReceiverData
{
    void* pSound;
    float fStaticPercentage;
    float fRange;
    bool bEnabled;
    bool bAlwaysOn;

    bool operator==(const RadioReceiverData& o) const
    {
        return pSound == o.pSound && fStaticPercentage == o.fStaticPercentage && fRange == o.fRange &&
               bEnabled == o.bEnabled && bAlwaysOn == o.bAlwaysOn;
    }
};
}

class ExtraRadioReceiver : public BSExtraData
{
public:
    virtual bool CompareImpl(const BSExtraData& arCompare) const;

    TESObjectACTIDefs::RadioReceiverData Data;     // 0x18
};

// src: PC_PDB_2019 0x1400c6340
bool ExtraRadioReceiver::CompareImpl(const BSExtraData& arCompare) const
{
    const ExtraRadioReceiver& other = static_cast<const ExtraRadioReceiver&>(arCompare);
    return !(Data == other.Data);
}

// @f4 0x1400c6570  shared/extradata/ExtraDataObjects.cpp:6015
struct CmpFields {
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    float flt1c;
    float flt20;
    uint8_t byte24;
};

bool ExtraRadioRepeater_CompareImpl(CmpFields* p, CmpFields* q)
{
    return p->unk18 != q->unk18
        || p->flt1c != q->flt1c
        || p->flt20 != q->flt20
        || p->byte24 != q->byte24;
}

// @f4 0x1400c8380  shared/extradata/ExtraDataObjects.cpp:6963
struct S {
    char pad00[0x18];
    uint64_t unk18;
    float f20, f24, f28;
};

bool ExtraInteriorLODWorldspace_CompareImpl(S* p, S* q)
{
    return q->unk18 != p->unk18
        || q->f20 != p->f20
        || q->f24 != p->f24
        || q->f28 != p->f28;
}

// @f4 0x1400cbc10  bscore/bstarrayalg.inl:495
// src: reasoned name unknown; kept as the placeholder.

// A BSTArray of floats: the heap block, then the element count.
struct FloatArray : BSTArrayHeapAllocator, BSTArrayBase {};

// Compares two elements for equality.
struct EqualFunctor {};

// True when both arrays have the same count and every element pair is equal.
bool CompareArrays_float(const FloatArray& arArray, const FloatArray& arOtherArray,
                   const EqualFunctor& arFunctor)
{
    bool bEqual;
    if (arOtherArray.size == arArray.size) {
        bEqual = true;
        for (uint32_t i = 0; i < arArray.size && bEqual; ++i)
            bEqual = static_cast<float*>(arArray.data)[i] == static_cast<float*>(arOtherArray.data)[i];
    } else {
        bEqual = false;
    }
    return bEqual;
}

// @f4 0x1400d8970  bscore/bscoremath.inl:118
// BSWrap_float: wraps *a_value into the range [a_min, a_max] using the floating-point
// remainder of its distance from a_min. Leaves it alone when the range is inverted.

float fmodf_2(float a_x, float a_y);

void BSWrap_float(float* a_value, float a_min, float a_max)
{
    if (a_min > a_max) {
        return;
    }
    float value = *a_value;
    if (value > a_max) {
        *a_value = fmodf_2(value - a_min, a_max - a_min) + a_min;
    } else if (value < a_min) {
        *a_value = fmodf_2(value - a_min, a_max - a_min) + a_max;
    }
}

// @f4 0x1400ddc30  gamebryo/corelibs/nimain/NiPoint3.h:562
// addr: 0x1400ddc30
// src: public symbol NiPoint3 UnitCross, PC_PDB_2019 0x1400ddc30

class LocalNiPoint3
{
public:
    LocalNiPoint3() {}
    LocalNiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
    float Length() const { return sqrtf(x * x + y * y + z * z); }
    LocalNiPoint3 operator/(float s) const { float inv = 1.0f / s; return LocalNiPoint3(x * inv, y * inv, z * inv); }
    LocalNiPoint3 NiPoint3_UnitCross(LocalNiPoint3 const& pt) const;
    float x;    // 0x00
    float y;    // 0x04
    float z;    // 0x08
};

LocalNiPoint3 LocalNiPoint3::NiPoint3_UnitCross(LocalNiPoint3 const& pt) const
{
    LocalNiPoint3 cross(y * pt.z - z * pt.y, z * pt.x - x * pt.z, x * pt.y - y * pt.x);
    float length = cross.Length();
    if (length > 1.0e-6f)
        return cross / length;
    return LocalNiPoint3(0.0f, 0.0f, 0.0f);
}
