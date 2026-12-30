// Functions of game/ai/combat/CombatCoverUtilities in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include <float.h>
#include <math.h>
#include "Setting.h"
#include "shared/ActorStance.h"
#include "shared/BGSEquipIndex.h"
#include "TESObjectREFR.h"
#include "types/CombatCoverEdge.h"
#include "types/BSNavmesh.h"
#include "types/CombatConnectedCoverLocation.h"
#include "types/BSNavmeshCoverEdge.h"
#include "types/BSNavmeshEdgeHandle.h"
#include "Actor.h"
#include "types/BSNavmeshInfo.h"
#include "shared/CombatCoverEdgeLocation.h"
#include "types/CombatCoverEdgeSegment.h"
#include "types/CombatCoverSearchData.h"
#include "types/CombatPathingRequest.h"
#include "types/CombatCoverUtilities.h"
#include "enums/ACTOR_STANCE_LOCATION.h"

// @f4 0x141008880  game/ai/combat/CombatCoverUtilities.cpp:305
namespace ns_CombatCoverEdge_GetCoverHeight_CombatCoverUtilities {
struct CombatCoverEdge;
struct Object2;
struct BSNavmesh;
struct Object4;

struct CombatCoverEdge
{
    BSNavmeshInfo* hEdge_pNavMeshInfo;
    uint8_t pad8[0x40];
    float fLength;
    uint8_t pad4c[0x4];
    unsigned short usCoverEdgeIndexArray0;
    unsigned short usCoverEdgeIndexArray1;
    unsigned char GetCoverHeight(float afOffset);
};

struct Object2
{
    uint8_t pad0[0x4];
    unsigned char flags;
};

struct BSNavmesh
{
    virtual void* vf0(int);
    int uiRefCount;
};

struct Object4
{
    void* m0;
};

extern unsigned char BSNavmeshCoverEdgeBase_HEIGHT_MASK;

unsigned short BSNavmesh_QCoverEdgeCount(void*);
Object2* BSNavmesh_QCoverEdge(void*, unsigned short);
float BSNavmeshCoverUtilities_GetVertexPosition(Object2*, unsigned int);
unsigned char BSNavmeshInfo_GetNavMesh_BSTSmartPointer(void*, void*);

unsigned char CombatCoverEdge::GetCoverHeight(float afOffset)
{
    Object4 spnavmesh;
    spnavmesh.m0 = 0;
    unsigned char result = 0;
    void* navmeshInfo = hEdge_pNavMeshInfo;
    if (navmeshInfo != 0)
    {
        if (BSNavmeshInfo_GetNavMesh_BSTSmartPointer(navmeshInfo, &spnavmesh) != 0)
        {
            if (afOffset >= 0.0f && afOffset <= fLength)
            {
                unsigned short endIndex = usCoverEdgeIndexArray1;
                unsigned short count = BSNavmesh_QCoverEdgeCount(spnavmesh.m0);
                if (endIndex < count)
                {
                    unsigned short index = usCoverEdgeIndexArray0;
                    if (index == endIndex)
                    {
                        Object2* edge = BSNavmesh_QCoverEdge(spnavmesh.m0, index);
                        result = edge->flags & BSNavmeshCoverEdgeBase_HEIGHT_MASK;
                    }
                    else
                    {
                        float ratio = afOffset / fLength;
                        if (index <= endIndex && result == 0)
                        {
                            do
                            {
                                if (result != 0)
                                {
                                    break;
                                }
                                Object2* edge = BSNavmesh_QCoverEdge(spnavmesh.m0, index);
                                float vertexPosition = BSNavmeshCoverUtilities_GetVertexPosition(edge, 1);
                                if (vertexPosition >= ratio)
                                {
                                    float vertexPosition2 = BSNavmeshCoverUtilities_GetVertexPosition(edge, 0);
                                    if (vertexPosition2 <= ratio)
                                    {
                                        result = edge->flags & BSNavmeshCoverEdgeBase_HEIGHT_MASK;
                                    }
                                }
                                index++;
                            } while (index <= usCoverEdgeIndexArray1);
                        }
                    }
                }
            }
        }
    }
    BSNavmesh* smartPtr = (BSNavmesh*)spnavmesh.m0;
    if (smartPtr != 0)
    {
        if ((_InterlockedDecrement((long*)&smartPtr->uiRefCount)) == 0)
        {
            smartPtr->vf0(1);
        }
    }
    return result;
}
}   // namespace ns_CombatCoverEdge_GetCoverHeight_CombatCoverUtilities

// @f4 0x1410089b0  game/ai/combat/CombatCoverUtilities.cpp:339
namespace ns_CombatCoverEdge_GetCoverHeight_uchar {
class BSNavmeshCoverEdge {
public:
  unsigned short usVertexIndexArray[2];
  unsigned char ucFlags;
};
class BSNavmesh {
public:
  virtual ~BSNavmesh();
  void DeleteThis() throw() { delete this; }
  unsigned short QCoverEdgeCount() const throw();
  const BSNavmeshCoverEdge &QCoverEdge(unsigned short ausCoverEdgeIndex) const throw();
  volatile long iRefCount;
};
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  BSTSmartPointer() : pObject(0) {}
  ~BSTSmartPointer() throw() {
    T *pTemp = pObject;
    if (pTemp && _InterlockedDecrement(&pTemp->iRefCount) == 0)
      pTemp->DeleteThis();
  }
  T *operator->() const { return pObject; }
  T *pObject;
};
class BSNavmeshInfo {
public:
  bool GetNavMesh(BSTSmartPointer<BSNavmesh> &aReturnNavMeshPtr) const throw();
};
struct BSNavmeshEdgeHandle {
  BSNavmeshInfo *pNavmeshInfo;
  char Data[0x10];
};
namespace BSNavmeshCoverUtilities {
float GetVertexPosition(const BSNavmeshCoverEdge &arCoverEdge, unsigned int auiDirection) throw();
}
extern unsigned char BSNavmeshCoverEdgeBase_HEIGHT_MAX;
extern unsigned char BSNavmeshCoverEdgeBase_HEIGHT_MASK;
template <class T> inline T Min(T a, T b) { return a < b ? a : b; }
template <class T> inline T Max(T a, T b) { return a > b ? a : b; }

class CombatCoverEdge {
public:
  bool GetCoverHeight(float afStartOffset, float afEndOffset, unsigned char &arucMinCoverHeight, unsigned char &arucMaxCoverHeight) const;

  BSNavmeshEdgeHandle hEdge;
  NiPoint3 VertexArray[2];
  NiPoint3 Normal;
  NiPoint3 EdgeVector;
  float fLength;
  unsigned int uiCoverKey;
  unsigned short usCoverEdgeIndexArray[2];
};

// src: PC_PDB_2019 0x1410089b0
bool CombatCoverEdge::GetCoverHeight(float afStartOffset, float afEndOffset, unsigned char &arucMinCoverHeight, unsigned char &arucMaxCoverHeight) const {
  BSTSmartPointer<BSNavmesh> spnavmesh;
  bool bResult = false;
  if (hEdge.pNavmeshInfo && hEdge.pNavmeshInfo->GetNavMesh(spnavmesh) &&
      usCoverEdgeIndexArray[1] < spnavmesh->QCoverEdgeCount()) {
    arucMinCoverHeight = afStartOffset < 0.0f || afEndOffset > fLength ? 0 : BSNavmeshCoverEdgeBase_HEIGHT_MAX;
    bResult = true;
    arucMaxCoverHeight = 0;
    unsigned short usIndex = usCoverEdgeIndexArray[0];
    if (usIndex == usCoverEdgeIndexArray[1]) {
      const BSNavmeshCoverEdge &rEdge = spnavmesh->QCoverEdge(usIndex);
      arucMinCoverHeight = Min<unsigned char>(arucMinCoverHeight, rEdge.ucFlags & BSNavmeshCoverEdgeBase_HEIGHT_MASK);
      arucMaxCoverHeight = rEdge.ucFlags & BSNavmeshCoverEdgeBase_HEIGHT_MASK;
    } else {
      float fInvLength = 1.0f / fLength;
      float fStart = fInvLength * afStartOffset;
      float fEnd = fInvLength * afEndOffset;
      for (; usIndex <= usCoverEdgeIndexArray[1]; ++usIndex) {
        const BSNavmeshCoverEdge &rEdge = spnavmesh->QCoverEdge(usIndex);
        if (BSNavmeshCoverUtilities::GetVertexPosition(rEdge, 1) < fStart ||
            BSNavmeshCoverUtilities::GetVertexPosition(rEdge, 0) > fEnd)
          continue;
        arucMinCoverHeight = Min<unsigned char>(arucMinCoverHeight, rEdge.ucFlags & BSNavmeshCoverEdgeBase_HEIGHT_MASK);
        arucMaxCoverHeight = Max<unsigned char>(arucMaxCoverHeight, rEdge.ucFlags & BSNavmeshCoverEdgeBase_HEIGHT_MASK);
      }
    }
  }
  return bResult;
}
}   // namespace ns_CombatCoverEdge_GetCoverHeight_uchar

// @f4 0x141009ce0  game/ai/combat/CombatCoverUtilities.cpp:680
namespace ns_CombatCoverSearchData_GetEdgeOffset {
// src: PC_PDB_2019 0x141009ce0

class CombatCoverEdgeSegment {
public:
    int type;                      // +0x00
    short pad4;                    // +0x04
    short flags;                   // +0x06
    float fOffsetArray[2];         // +0x08
    float fLOSOffsetArray[2];      // +0x10
};

struct CombatFlagsT_int {
    unsigned char b0;
    unsigned char b1;
    unsigned char b2;
    unsigned char b3;
};

class CombatCoverSearchData {
public:
    char pad0[4];                      // +0x00
    CombatFlagsT_int Flags;            // +0x04
    char pad8[16];                     // +0x08
    float fActorRadius;                // +0x18
    float fActorHighAttackOffset;      // +0x1c
    float fActorLowAttackOffset;       // +0x20
    char pad36[84];                    // +0x24
    float GetEdgeOffset(const CombatCoverEdgeSegment& seg, unsigned int dir) const;
};

extern "C" {
    extern const float real_7f7fffff;   // FLT_MAX
    extern const float fCombatCoverReservationRadius_uValue_str;   // 24.0f
    extern const float real_3f000000;   // 0.5f
    extern const float real_38d1b717;   // 1e-4f
}

float CombatCoverSearchData::GetEdgeOffset(const CombatCoverEdgeSegment& arCoverEdgeSegment, unsigned int auiDirection) const
{
    float maxv = real_7f7fffff;
    float offset = arCoverEdgeSegment.fLOSOffsetArray[auiDirection];
    if (offset >= maxv)
        return maxv;

    float height;
    if (Flags.b2 & 1) {
        if (arCoverEdgeSegment.type == 6)
            height = fActorHighAttackOffset;
        else
            height = fActorLowAttackOffset;
    } else {
        height = fCombatCoverReservationRadius_uValue_str + fActorRadius;
    }

    if (!(Flags.b2 & 1))
        offset = arCoverEdgeSegment.fOffsetArray[auiDirection];

    float radius = fActorRadius;
    if ((unsigned char)((unsigned int)(short)arCoverEdgeSegment.flags >> 2) & 1) {
        offset = (arCoverEdgeSegment.fOffsetArray[1] + arCoverEdgeSegment.fOffsetArray[0]) * real_3f000000;
    } else {
        float lim;
        if (auiDirection == 0) {
            lim = arCoverEdgeSegment.fOffsetArray[1] - radius - real_38d1b717;
            offset += height;
            if (offset >= lim)
                offset = lim;
        } else {
            lim = radius + arCoverEdgeSegment.fOffsetArray[0] + real_38d1b717;
            offset -= height;
            if (offset <= lim)
                offset = lim;
        }
    }

    if (!((unsigned char)((unsigned int)(short)arCoverEdgeSegment.flags >> 2) & 1)) {
        float check;
        if (auiDirection == 0)
            check = offset;
        else
            check = arCoverEdgeSegment.fOffsetArray[1] - offset;
        if (check < radius)
            return maxv;
    }
    return offset;
}
}   // namespace ns_CombatCoverSearchData_GetEdgeOffset

// @f4 0x141009dc0  game/ai/combat/CombatCoverUtilities.cpp:709
namespace ns_CombatCoverSearchData_GetCoverOffset {
// src: PC_PDB_2019 0x141009dc0
// CombatCoverSearchData::GetCoverOffset (Game/AI/Combat/CombatCoverUtilities.cpp): where along a cover edge
// segment an actor should stand: the middle of a single-position segment, otherwise the wanted offset clamped
// so the actor's radius stays inside the segment end it moves toward.

// src: PC_PDB_2019 (CombatCoverData, reduced)
class CombatCoverData
{
public:
    enum { FLAG_SINGLE_POSITION = 1 << 2 };

    bool QSinglePosition() const { return ((unsigned int)sFlags >> 2) & 1; }

    char unk00[6];
    short sFlags;    // 06
};

// src: PC_PDB_2019 (CombatCoverEdgeSegment)
class CombatCoverEdgeSegment : public CombatCoverData
{
public:
    float fOffsetArray[2];       // 08
    float fLOSOffsetArray[2];    // 10
};

extern const float real_3f000000;    // 0.5
extern const float real_38d1b717;    // 0.0001

class CombatCoverSearchData
{
public:
    static float GetCoverOffset(const CombatCoverEdgeSegment& arCoverEdgeSegment, unsigned int auiDirection, float afEdgeOffset, float afActorOffset, float afActorRadius);
};

float CombatCoverSearchData::GetCoverOffset(const CombatCoverEdgeSegment& arCoverEdgeSegment, unsigned int auiDirection, float afEdgeOffset, float afActorOffset, float afActorRadius)
{
    if (arCoverEdgeSegment.QSinglePosition())
        return (arCoverEdgeSegment.fOffsetArray[1] + arCoverEdgeSegment.fOffsetArray[0]) * real_3f000000;

    if (auiDirection == 0)
    {
        float fMaxOffset = arCoverEdgeSegment.fOffsetArray[1] - afActorRadius - real_38d1b717;
        float fOffset = afEdgeOffset + afActorOffset;
        return fOffset >= fMaxOffset ? fMaxOffset : fOffset;
    }
    else
    {
        float fMinOffset = afActorRadius + arCoverEdgeSegment.fOffsetArray[0] + real_38d1b717;
        float fOffset = afEdgeOffset - afActorOffset;
        return fOffset <= fMinOffset ? fMinOffset : fOffset;
    }
}
}   // namespace ns_CombatCoverSearchData_GetCoverOffset

// @f4 0x141009e30  game/ai/combat/CombatCoverUtilities.cpp:719
namespace ns_CombatCoverSearchData_GetAttackOffset {
struct CombatCoverSearchData
{
    int32_t hActor;
    uint32_t Flags;
    float GetAttackOffset(void* object, int kind, int* index);
};

struct ActorStance
{
    uint8_t ucStance;
    uint8_t ucStanceModifier;
    uint8_t bMirrored;

    void Reset(uint8_t newKind)
    {
        ucStance = newKind;
        ucStanceModifier = 1;
        bMirrored = 0;
    }
};

struct ScanKey
{
    uint8_t kind;
    uint8_t form;
    uint8_t negative;
};

struct NiPoint3
{
    float x;
    float y;
    float z;
};

extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
extern float real_bf800000;

extern "C" float Actor_GetFireLocationHorizontalOffset(void* object, int index, ActorStance* key);
extern "C" float Actor_GetFireLocationVerticalOffset(void* object, int index, ScanKey* key);
extern "C" bool Actor_GetStanceLocationOffset(void* object, int index, ActorStance* key, NiPoint3* out);

float CombatCoverSearchData::GetAttackOffset(void* arActor, int kind, int* arEquipIndex)
{
    ActorStance key;
    float value;
    if (kind >= 4)
    {
        key.Reset((uint8_t)kind);
        value = Actor_GetFireLocationHorizontalOffset(arActor, *arEquipIndex, &key);
    }
    else
    {
        ScanKey scanKey = { (uint8_t)kind, 1, 0 };
        value = Actor_GetFireLocationVerticalOffset(arActor, *arEquipIndex, &scanKey);
    }

    NiPoint3 headLocation = { NiPoint3_ZERO, NiPoint3_ZERO_y, NiPoint3_ZERO_z };
    if (value <= 0.0f)
    {
        const uint8_t shifted = (uint8_t)(Flags >> 2);
        if (shifted & 1)
        {
            key.Reset((uint8_t)kind);
            if (Actor_GetStanceLocationOffset(arActor, STANCE_LOCATION_HEAD, &key, &headLocation))
                value = (kind >= 4) ? headLocation.x : headLocation.z;
        }
    }
    if (value > 0.0f)
        return value;
    else
        return real_bf800000;
}
}   // namespace ns_CombatCoverSearchData_GetAttackOffset

// @f4 0x14100a000  game/ai/combat/CombatCoverUtilities.cpp:790
namespace ns_CombatCoverSearchData_CheckRange {
// Three-component point.
struct NiPoint3 {
    float x;
    float y;
    float z;
    NiPoint3() {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    NiPoint3 operator-(const NiPoint3& o) const { return NiPoint3(x - o.x, y - o.y, z - o.z); }
    float SqrLength() const { return x * x + y * y + z * z; }
};

// Ring around a centre: inner radius at +0x10, outer radius at +0x14, centre at +0x3c.
struct CombatCoverSearchData {
    void* unk00;
    void* OptimalRange;
    float MaximumRange_fMinRange;
    float MaximumRange_fMaxRange;
    uint8_t unk18[0x24];
    NiPoint3 center;

    bool CombatCoverSearchData_CheckRange(const NiPoint3& point, float margin) const;
};

// True when the point lies between the inner radius and the outer radius plus the margin.
bool CombatCoverSearchData::CombatCoverSearchData_CheckRange(const NiPoint3& arLocation, float afMaxRangeBuffer) const
{
    float distanceSquared = (arLocation - center).SqrLength();
    float outer = afMaxRangeBuffer + MaximumRange_fMaxRange;
    return distanceSquared >= MaximumRange_fMinRange * MaximumRange_fMinRange && distanceSquared <= outer * outer;
}
}   // namespace ns_CombatCoverSearchData_CheckRange

// @f4 0x14100af70  game/ai/combat/CombatCoverUtilities.cpp:946
namespace ns_CombatCoverSearch_AddCoverEdgeLocation {
// addr: 0x14100af70
// src: reasoned from the cover search layout and callee signatures


struct CombatCoverEdgeSegment
{
    uint32_t eCoverType;             // 0x00
    uint32_t pad04;
    float fOffsetArray[2];      // 0x08
    float fLOSOffsetArray[2];   // 0x10

    bool operator==(const CombatCoverEdgeSegment& arRHS) const { return eCoverType == arRHS.eCoverType && fOffsetArray[0] == arRHS.fOffsetArray[0] && fOffsetArray[1] == arRHS.fOffsetArray[1]; }
};


struct LocalCoverEdgeArray
{
    CombatCoverEdge* data;  // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0c;
    uint32_t size;              // 0x10
    uint32_t pad14;

    CombatCoverEdge& back() { return data[size - 1]; }
    uint32_t BSTArray_CombatCoverEdge_BSTArrayHeapAllocator_Add(const CombatCoverEdge& arItem);
};

struct LocalCoverEdgeSegmentArray
{
    CombatCoverEdgeSegment* data;   // 0x00
    uint32_t capacity;                  // 0x08
    uint32_t pad0c;
    uint32_t size;                      // 0x10
    uint32_t pad14;

    CombatCoverEdgeSegment& back() { return data[size - 1]; }
    uint32_t BSTArray_CombatCoverEdgeSegment_BSTArrayHeapAllocator_Add(const CombatCoverEdgeSegment& arItem);
};

struct LocalCoverEdgeLocationArray
{
    CombatCoverEdgeLocation* data;  // 0x00
    uint32_t capacity;                  // 0x08
    uint32_t pad0c;
    uint32_t size;                      // 0x10
    uint32_t pad14;

    CombatCoverEdgeLocation& back() { return data[size - 1]; }
    uint32_t BSTArray_Add_CombatCoverEdgeLocation_uint(uint32_t auiEdgeIndex, uint32_t auiSegmentIndex, float afCoverOffset);
};

// CombatCoverSearch
struct CombatCoverSearch
{
    char pad00[0x88];
    LocalCoverEdgeArray CoverEdgeArray;                    // 0x88
    LocalCoverEdgeSegmentArray CoverEdgeSegmentArray;      // 0xa0
    LocalCoverEdgeLocationArray CoverEdgeLocationArray;    // 0xb8

    const CombatCoverEdgeLocation& CombatCoverSearch_AddCoverEdgeLocation(const CombatCoverEdge& arCoverEdge, const CombatCoverEdgeSegment& arCoverEdgeSegment, float afCoverOffset);
};

// CombatCoverSearch::AddCoverEdgeLocation
const CombatCoverEdgeLocation& CombatCoverSearch::CombatCoverSearch_AddCoverEdgeLocation(const CombatCoverEdge& arCoverEdge, const CombatCoverEdgeSegment& arCoverEdgeSegment, float afCoverOffset)
{
    uint32_t edgeIndex;
    uint32_t segmentIndex;
    bool bAddSegment = true;
    if (CoverEdgeArray.size != 0 && arCoverEdge.uiCoverKey == CoverEdgeArray.back().uiCoverKey)
    {
        edgeIndex = CoverEdgeArray.size - 1;
        if (arCoverEdgeSegment == CoverEdgeSegmentArray.back())
            bAddSegment = false;
    }
    else
    {
        edgeIndex = CoverEdgeArray.BSTArray_CombatCoverEdge_BSTArrayHeapAllocator_Add(arCoverEdge);
    }
    if (bAddSegment)
        segmentIndex = CoverEdgeSegmentArray.BSTArray_CombatCoverEdgeSegment_BSTArrayHeapAllocator_Add(arCoverEdgeSegment);
    else
        segmentIndex = CoverEdgeSegmentArray.size - 1;
    CoverEdgeLocationArray.BSTArray_Add_CombatCoverEdgeLocation_uint(edgeIndex, segmentIndex, afCoverOffset);
    return CoverEdgeLocationArray.back();
}
}   // namespace ns_CombatCoverSearch_AddCoverEdgeLocation

// @f4 0x14100bba0  game/ai/combat/CombatCoverUtilities.cpp:1186
namespace ns_CombatCoverLocation_Initialize {

enum ACTOR_STANCE { ACTOR_STANCE_COUNT = 5 };

template <class T> class CombatFlagsT {
public:
  T Flags;
  bool IsFlagSet(int iBit) const {
    return ((static_cast<unsigned int>(Flags) >> iBit) & 1) != 0;
  }
  void SetFlag(T mask, bool bSet) {
    if (bSet)
      Flags |= mask;
    else
      Flags &= ~mask;
  }
};

class CombatCoverSearchData {
public:
  unsigned int hActor;
  CombatFlagsT<int> Flags;
  float OptimalRange[2];
  float MaximumRange[2];
  float fActorRadius;
  float fActorHighAttackOffset;
  float fActorLowAttackOffset;
};


class CombatCoverEdgeSegment {
public:
  int eType;
  short sIndex;
  short sFlags;
  float fStart[2];
  float fMinOffset;
  float fMaxOffset;
  bool IsFlagSet(int iBit) const {
    return ((static_cast<unsigned int>(sFlags) >> iBit) & 1) != 0;
  }
  bool IsBlocked(bool bLeft) const {
    return bLeft ? IsFlagSet(4) : IsFlagSet(3);
  }
};

extern unsigned int S29_CombatCoverUtilities, uioffset_CombatCoverUtilities_3;

static inline bool IsOffsetFlagSet(float fOffset) {
  unsigned int uiIndex;
  if (!(S29_CombatCoverUtilities & 1)) {
    S29_CombatCoverUtilities |= 1;
    uiIndex = uioffset_CombatCoverUtilities_3 = 0;
  } else
    uiIndex = uioffset_CombatCoverUtilities_3;
  return (reinterpret_cast<unsigned char *>(&fOffset)[uiIndex] & 2) != 0;
}

class CombatObject {
public:
  virtual ~CombatObject();
  unsigned int uiRefCount;
};

class CombatCoverLocation : public CombatObject {
public:
  CombatCoverEdge CoverEdge;
  CombatCoverEdgeSegment CoverEdgeSegment;
  NiPoint3 CoverLocation;
  NiPoint3 AttackLocation;
  NiPoint3 ThreatLocation;
  unsigned int hActor;
  ACTOR_STANCE eActorStance;
  CombatFlagsT<int> Flags;
  float fCoverOffset;
  float fAttackOffset;
  unsigned char ucMinHeight;
  unsigned char ucMaxHeight;
  void Initialize(const CombatCoverSearchData &arSearchData,
                  const NiPoint3 &arCoverLocation,
                  const NiPoint3 &arAttackLocation, float afAttackOffset,
                  ACTOR_STANCE aeActorStance);
};

// src: PC_PDB_2019 0x14100bba0
void CombatCoverLocation::Initialize(const CombatCoverSearchData &arSearchData,
                                     const NiPoint3 &arCoverLocation,
                                     const NiPoint3 &arAttackLocation,
                                     float afAttackOffset,
                                     ACTOR_STANCE aeActorStance) {
  CoverLocation = arCoverLocation;
  AttackLocation = arAttackLocation;
  eActorStance = aeActorStance;
  fAttackOffset = afAttackOffset > -FLT_MAX ? afAttackOffset : fCoverOffset;

  int eType = CoverEdgeSegment.eType;
  bool bCanAttack =
      eType == 2 ||
      (CoverEdgeSegment.IsFlagSet(2) &&
       !CoverEdgeSegment.IsBlocked(Flags.IsFlagSet(3))) ||
      (eType == 1 && CoverLocation == AttackLocation);
  Flags.SetFlag(0x400, bCanAttack);

  float fOffset = fCoverOffset;
  bool bInRange =
      IsOffsetFlagSet(fOffset) ||
      (Flags.IsFlagSet(3)
           ? CoverEdgeSegment.IsFlagSet(0) &&
                 !(fOffset - arSearchData.fActorLowAttackOffset >
                   CoverEdgeSegment.fMinOffset)
           : CoverEdgeSegment.IsFlagSet(1) &&
                 fOffset + arSearchData.fActorLowAttackOffset >=
                     CoverEdgeSegment.fMaxOffset);
  Flags.SetFlag(0x10, bInRange);

  bool bCanPeek;
  if (bInRange || eType <= 4)
    bCanPeek = true;
  else
    bCanPeek = (Flags.Flags & 0x60) && eActorStance != 4;
  Flags.SetFlag(0x800, bCanPeek);

  bool bCanStand = false;
  switch (eType) {
  case 3:
  case 4:
    bCanStand = bInRange;
    break;
  case 5:
    bCanStand = (Flags.Flags & 0xe0) != 0;
    break;
  case 6:
    bCanStand = true;
    break;
  }
  Flags.SetFlag(0x100, bCanStand);
}
}   // namespace ns_CombatCoverLocation_Initialize

// @f4 0x14100c2f0  game/ai/combat/CombatCoverUtilities.cpp:1316
namespace ns_CombatCoverUtilities_CheckCover_CombatNavmeshSearchNode {
// addr: 0x14100c2f0
// src: reasoned from PC_PDB_2019 0x14100c2f0 names

struct NavmeshTri { char pad[0x10]; uint32_t flags; char pad14[4]; };
struct BSNavmesh { char pad[0x28]; NavmeshTri* triangles; };

struct CombatNavmeshSearchNode {
    BSNavmesh* pNavmesh;
    uint16_t usTriangle;
    char pad0a[6];
    float x, y, z;
    float fDistance;
};

struct CombatCoverSearch {
    char pad00[0x20];
    float fMinDistance;
    float fMaxDistanceOffset;
    char pad28[0x4c - 0x28];
    float x, y, z;
};

struct Vec3 {
    float x, y, z;
    float SqrLength() const { return x * x + y * y + z * z; }
    Vec3 operator-(const Vec3& o) const { Vec3 r = { x - o.x, y - o.y, z - o.z }; return r; }
};

extern const unsigned NAVMESH_COVER_HAS_COVER_MASK_CombatCoverUtilities; // cover mask
extern const float fCombatCoverCheckCoverMaxRangeBuffer_uValue_str;

class LocalCombatCoverUtilities {
public:
    static bool CombatCoverUtilities_CheckCover(const CombatNavmeshSearchNode& arNode, CombatCoverSearch* apCoverSearch);
};

// CombatCoverUtilities::CheckCover
bool LocalCombatCoverUtilities::CombatCoverUtilities_CheckCover(const CombatNavmeshSearchNode& arNode, CombatCoverSearch* apCoverSearch)
{
    if ((NAVMESH_COVER_HAS_COVER_MASK_CombatCoverUtilities & arNode.pNavmesh->triangles[arNode.usTriangle].flags) > 0) {
        Vec3 d = *(const Vec3*)&arNode.x - *(const Vec3*)&apCoverSearch->x;
        float distSq = d.SqrLength();
        float minDist = apCoverSearch->fMinDistance;
        float maxDist = fCombatCoverCheckCoverMaxRangeBuffer_uValue_str + apCoverSearch->fMaxDistanceOffset;
        if (distSq >= minDist * minDist && distSq <= maxDist * maxDist)
            return true;
    }
    return false;
}
}   // namespace ns_CombatCoverUtilities_CheckCover_CombatNavmeshSearchNode

// @f4 0x14100ce70  game/ai/combat/CombatCoverUtilities.cpp:1803
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace ns_CombatCoverUtilities_FindConnectedCoverLocations_CombatCoverLocation {
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS

extern float real_7f7fffff; // the large distance constant


class BSNavmeshInfo {
public:
    uint64_t unk00;           // 0x00
    uint64_t unk08;           // 0x08
    uint64_t pConnectedDoorsA;           // 0x10
    uint64_t pAdjacentMeshesA;           // 0x18
    uint64_t AdjacentDynamicMeshesA_pBuffer;           // 0x20
    uint64_t unk28;           // 0x28
    uint64_t unk30;           // 0x30
    uint64_t unk38;           // 0x38
    BSNavmesh* pNavmesh;      // 0x40
};

class BSNavmeshEdgeHandle {
public:
    BSNavmeshInfo* pNavmeshInfo; // 0x00
    uint64_t unk08;              // 0x08
    uint64_t unk10;              // 0x10
};

class CombatCoverEdge {
public:
    BSNavmeshEdgeHandle hEdge;          // 0x00
    NiPoint3 VertexArray[2];            // 0x18
    NiPoint3 Normal;                    // 0x30
    NiPoint3 EdgeVector;                // 0x3C
    float fLength;                      // 0x48
    uint32_t uiCoverKey;                // 0x4C
    uint16_t usCoverEdgeIndexArray[2];  // 0x50
    uint32_t unk54;                     // 0x54
};


class CombatObject {
public:
    uint64_t unk00;           // 0x00
    uint64_t unk08;           // 0x08
};

class CombatCoverLocation : public CombatObject {
public:
    CombatCoverEdge CoverEdge;                  // 0x10
    CombatCoverEdgeSegment CoverEdgeSegment;    // 0x68
    NiPoint3 CoverLocation;                     // 0x80
    NiPoint3 AttackLocation;                    // 0x8C
    NiPoint3 ThreatLocation;                    // 0x98
    uint32_t hActor;                            // 0xA4
    int eActorStance;                           // 0xA8
    int Flags;                                  // 0xAC
    float fCoverOffset;                         // 0xB0
    float fAttackOffset;                        // 0xB4
    uint8_t ucMinHeight;                        // 0xB8
    uint8_t ucMaxHeight;                        // 0xB9
};


class CombatCoverSearchArray {
public:
    void* pBuffer;            // 0x00
    uint32_t uiCapacity;      // 0x08
    uint32_t unk0C;           // 0x0C
    uint32_t uiSize;          // 0x10
    uint32_t unk14;           // 0x14
};

class CombatCoverSearchKeySet {
public:
    uint64_t unk00;           // 0x00
    uint32_t uiSize;          // 0x08
    uint32_t uiFree;          // 0x0C
    uint32_t uiLastFree;      // 0x10
    uint32_t unk14;           // 0x14
    void* pSentinel;          // 0x18
    uint64_t unk20;           // 0x20
    void* pEntries;           // 0x28
};

class CombatCoverSearchResult;
class CombatPathingSearchArea;
class CombatCoverSearch : public CombatObject {
public:
    CombatCoverSearchData SearchData;                   // 0x010
    CombatCoverSearchArray CoverEdgeArray;              // 0x088
    CombatCoverSearchArray CoverEdgeSegmentArray;       // 0x0A0
    CombatCoverSearchArray CoverEdgeLocationArray;      // 0x0B8
    CombatCoverSearchKeySet CoverKeySet;                // 0x0D0
    CombatCoverSearchKeySet CoverLocationKeySet;        // 0x100
    CombatCoverSearchResult* pCoverSearchResult;                           // 0x130
    const CombatPathingRequest* pRequest;                               // 0x138
    CombatPathingSearchArea* spSearchArea;                                 // 0x140
    int eResult;                                        // 0x148
    NiPoint3 CoverLocation;                             // 0x14C
    NiPoint3 CurrentLocation;                           // 0x158
    float fCurrentDistance;                             // 0x164
    float fCurrentCoverOffset;                          // 0x168
};


template <class Element, int Size>
class BSTSmallArray {
public:
    uint32_t uiCapacity : 31;       // 0x000
    uint32_t bLocal : 1;
    union {
        Element* pHeapBuffer;
        Element LocalBuffer[Size];
    };                              // 0x008
    uint32_t size;                  // 0x108
};

class CombatNavmeshCoverEdge {
public:
    NiPoint3 StartVertex;     // 0x00
    NiPoint3 EndVertex;       // 0x0C
    BSNavmesh* pNavmesh;      // 0x18
    uint16_t usTriangle;      // 0x20
    uint16_t unk22;           // 0x22
    uint32_t unk24;           // 0x24
    int iEdge;                // 0x28
    uint32_t unk2C;           // 0x2C
    uint32_t uiCoverKey;      // 0x30
    uint16_t usCoverIndex;    // 0x34

    CombatNavmeshCoverEdge(BSNavmesh* apNavmesh, uint16_t ausCoverIndex, const NiPoint3& arStartVertex, const NiPoint3& arEndVertex);
    CombatNavmeshCoverEdge() {}

    // Q14: inline initialisation with the body of the out-of-line constructor; the original expands it in place
    void InitInlined(BSNavmesh* apNavmesh, uint16_t ausCoverIndex, const NiPoint3& arStartVertex, const NiPoint3& arEndVertex) {
        StartVertex = arStartVertex;
        EndVertex = arEndVertex;
        pNavmesh = apNavmesh;
        usTriangle = 0xFFFF;
        iEdge = -1;
        usCoverIndex = ausCoverIndex;
        pNavmesh->GetEdgeForCoverEdge(usCoverIndex, usTriangle, iEdge);
        uint32_t uiIndex = usCoverIndex;
        uiCoverKey = (pNavmesh->QNavmeshID() << 16) | uiIndex;
    }

    // Q14: edge length helper
    float GetLength() const {
        return (StartVertex - EndVertex).Length();
    }
};

namespace BSNavmeshCoverUtilities {
    uint16_t FindConnectedCoverEdge(const BSNavmesh* apNavmesh, uint16_t ausCoverIndex, uint32_t auiSide);
    uint8_t GetConnectionHeight(const BSNavmesh* apNavmesh, uint16_t ausFromIndex, uint16_t ausToIndex, uint32_t auiSide);
    uint16_t FindContinuousEdgeExtent(const BSNavmesh* apNavmesh, uint16_t ausCoverIndex, uint32_t auiSide);
    uint16_t FindContinuousConnectedEdgeExtent(const BSNavmesh* apNavmesh, uint16_t ausCoverIndex, uint32_t auiSide);
    void GetCoverEdgeVertices(const BSNavmesh* apNavmesh, uint16_t ausLeftIndex, uint16_t ausRightIndex, NiPoint3& arLeftVertex, NiPoint3& arRightVertex);
}

class CombatCoverUtilities {
public:
    static uint16_t GetCoverIndex(const CombatCoverEdge& arCoverEdge, float afCoverOffset);
    static bool FindConnectedCoverLocations(
        const CombatCoverLocation* apCoverLocation,
        CombatCoverSearch* apCoverSearch,
        float afMaxDistance,
        BSTSmallArray<CombatConnectedCoverLocation, 16>& arConnectedCoverLocationArray);
protected:
    static uint32_t FindConnectedCoverLocations(
        const CombatNavmeshCoverEdge& arNavmeshEdge,
        CombatCoverSearch* apCoverSearch,
        uint16_t ausLeftIndex,
        uint16_t ausRightIndex,
        uint8_t aucMinHeight,
        BSTSmallArray<CombatConnectedCoverLocation, 16>& arConnectedCoverLocationArray);
};

// src: PC_PDB_2019 0x14100ce70
bool CombatCoverUtilities::FindConnectedCoverLocations(
    const CombatCoverLocation* apCoverLocation,
    CombatCoverSearch* apCoverSearch,
    float afMaxDistance,
    BSTSmallArray<CombatConnectedCoverLocation, 16>& arConnectedCoverLocationArray)
{
    BSNavmeshInfo* pNavmeshInfo = apCoverLocation->CoverEdge.hEdge.pNavmeshInfo;
    if (pNavmeshInfo && pNavmeshInfo->pNavmesh) {
        BSNavmesh* pNavmesh = pNavmeshInfo->pNavmesh;
        uint16_t usCoverIndex = GetCoverIndex(apCoverLocation->CoverEdge, apCoverLocation->fCoverOffset);
        if (pNavmesh && usCoverIndex != 0xFFFF) {
            // Q14: high height read first, then the smaller of the two by a conditional
            uint8_t ucHigh = apCoverSearch->SearchData.ucActorHighCoverHeight;
            uint8_t ucLow = apCoverSearch->SearchData.ucActorLowCoverHeight;
            uint8_t ucHeight = (ucLow < ucHigh) ? ucLow : ucHigh;
            uint32_t usLeftIndex = BSNavmeshCoverUtilities::FindContinuousConnectedEdgeExtent(pNavmesh, usCoverIndex, 0);
            uint32_t usRightIndex = BSNavmeshCoverUtilities::FindContinuousConnectedEdgeExtent(pNavmesh, usCoverIndex, 1);
            NiPoint3 vertexArray[2];
            BSNavmeshCoverUtilities::GetCoverEdgeVertices(pNavmesh, usLeftIndex, usRightIndex, vertexArray[0], vertexArray[1]);
            CombatNavmeshCoverEdge startNavmeshEdge(pNavmesh, apCoverLocation->CoverEdge.usCoverEdgeIndexArray[0], vertexArray[0], vertexArray[1]);
            apCoverSearch->fCurrentCoverOffset = apCoverLocation->fCoverOffset;
            apCoverSearch->fCurrentDistance = 0.0f;
            uint32_t uiFlags = FindConnectedCoverLocations(startNavmeshEdge, apCoverSearch, usLeftIndex, usRightIndex, ucHeight, arConnectedCoverLocationArray);

            apCoverSearch->fCurrentCoverOffset = FLT_MAX;
            float fDist = (uiFlags & 1) ? apCoverLocation->fCoverOffset : real_7f7fffff;
            while (fDist < afMaxDistance) {
                uint16_t usNextIndex = BSNavmeshCoverUtilities::FindConnectedCoverEdge(pNavmesh, usLeftIndex, 0);
                if (usNextIndex == 0xFFFF || BSNavmeshCoverUtilities::GetConnectionHeight(pNavmesh, usLeftIndex, usNextIndex, 0) < ucHeight) {
                    break;
                }
                usLeftIndex = BSNavmeshCoverUtilities::FindContinuousConnectedEdgeExtent(pNavmesh, usNextIndex, 0);
                NiPoint3 connectedVertexArray[2];
                CombatNavmeshCoverEdge navmeshEdge;

                BSNavmeshCoverUtilities::GetCoverEdgeVertices(pNavmesh, usLeftIndex, usNextIndex, connectedVertexArray[0], connectedVertexArray[1]);
                navmeshEdge.InitInlined(pNavmesh, BSNavmeshCoverUtilities::FindContinuousEdgeExtent(pNavmesh, usLeftIndex, 0), connectedVertexArray[0], connectedVertexArray[1]);
                apCoverSearch->fCurrentDistance = fDist;
                uint32_t uiHit = FindConnectedCoverLocations(navmeshEdge, apCoverSearch, usLeftIndex, usNextIndex, ucHeight, arConnectedCoverLocationArray);
                fDist += (uiHit & 1) ? navmeshEdge.GetLength() : real_7f7fffff;
            }

            // Q14: the backward default is read before the cover offset store
            float fBackDist = real_7f7fffff;
            apCoverSearch->fCurrentCoverOffset = -FLT_MAX;
            if (uiFlags & 2) {
                fBackDist = apCoverLocation->CoverEdge.fLength - apCoverLocation->fCoverOffset;
            }
            while (fBackDist < afMaxDistance) {
                uint16_t usNextIndex = BSNavmeshCoverUtilities::FindConnectedCoverEdge(pNavmesh, usRightIndex, 1);
                if (usNextIndex == 0xFFFF || BSNavmeshCoverUtilities::GetConnectionHeight(pNavmesh, usRightIndex, usNextIndex, 1) < ucHeight) {
                    break;
                }
                usRightIndex = BSNavmeshCoverUtilities::FindContinuousConnectedEdgeExtent(pNavmesh, usNextIndex, 1);
                NiPoint3 connectedVertexArray[2];
                CombatNavmeshCoverEdge navmeshEdge;

                BSNavmeshCoverUtilities::GetCoverEdgeVertices(pNavmesh, usNextIndex, usRightIndex, connectedVertexArray[0], connectedVertexArray[1]);
                navmeshEdge.InitInlined(pNavmesh, usNextIndex, connectedVertexArray[0], connectedVertexArray[1]);
                apCoverSearch->fCurrentDistance = fBackDist;
                uint32_t uiHit = FindConnectedCoverLocations(navmeshEdge, apCoverSearch, usNextIndex, usRightIndex, ucHeight, arConnectedCoverLocationArray);
                fBackDist += (uiHit & 2) ? navmeshEdge.GetLength() : real_7f7fffff;
            }
        }
    }
    return arConnectedCoverLocationArray.size > 0;
}
}   // namespace ns_CombatCoverUtilities_FindConnectedCoverLocations_CombatCoverLocation
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")

// @f4 0x14100d3d0  game/ai/combat/CombatCoverUtilities.cpp:2139
namespace ns_CombatCoverUtilities_CalculateCoverAttackOffset {


class CombatCoverData
{
public:
    char cCoverData[6];
    short sFlags;           // 0x06

    bool IsFlagSet(short asFlag) const { return (sFlags & asFlag) != 0; }
};

class CombatCoverEdgeSegment : public CombatCoverData
{
public:
    float fOffsetArray[2];      // 0x08
    float fLOSOffsetArray[2];   // 0x10
};

class CombatCoverUtilities
{
public:
    static float CalculateCoverAttackOffset(const CombatCoverEdge& arCoverEdge, const CombatCoverEdgeSegment& arCoverEdgeSegment, const NiPoint3& arCoverLocation, float afCoverOffset, unsigned int auiDirection, float afActorAttackOffset, float afActorRadius, const NiPoint3& arTargetLocation);
};

float MapRangeClamped(float afValue, float afInMin, float afInMax, float afOutMin, float afOutMax);

extern const float TWOPI_CombatCoverUtilities;  // TWOPI
extern const float DEG_1_CombatCoverUtilities;  // DEG_1
extern float fCombatCoverAttackOffsetOuterAngle_uValue_str;
extern float fCombatCoverAttackOffsetInnerAngle_uValue_str;

// src: PC_PDB_2019 0x14100d3d0
float CombatCoverUtilities::CalculateCoverAttackOffset(const CombatCoverEdge& arCoverEdge, const CombatCoverEdgeSegment& arCoverEdgeSegment, const NiPoint3& arCoverLocation, float afCoverOffset, unsigned int auiDirection, float afActorAttackOffset, float afActorRadius, const NiPoint3& arTargetLocation)
{
    float fResult;
    if (afActorAttackOffset != FLT_MAX)
    {
        if (auiDirection == 0)
            afActorAttackOffset = -afActorAttackOffset;

        if (arCoverEdgeSegment.IsFlagSet(4))
            afCoverOffset = arCoverEdgeSegment.fLOSOffsetArray[auiDirection] - afActorAttackOffset;

        NiPoint3 targetAttackVec = arTargetLocation - (arCoverLocation + arCoverEdge.EdgeVector * afActorAttackOffset);
        float fNormalAngle = (-arCoverEdge.Normal).GetZAngleFromVector();
        float fAngle = targetAttackVec.GetZAngleFromVector() - fNormalAngle;

        float fSign = 0.0f;
        if (fAngle != 0.0f)
        {
            fSign = 1.0f;
            if (fAngle < 0.0f)
            {
                if (fAngle > -3.1415927f)
                {
                    fAngle = -fAngle;
                    fSign = -1.0f;
                }
                else
                {
                    fAngle += TWOPI_CombatCoverUtilities;
                }
            }
            else if (fAngle > 3.1415927f)
            {
                fAngle = TWOPI_CombatCoverUtilities - fAngle;
                fSign = -1.0f;
            }
        }
        fAngle = fabsf(fAngle);

        float fMaxAngle = ((fSign > 0.0f) != (auiDirection == 0)) ? fCombatCoverAttackOffsetOuterAngle_uValue_str : fCombatCoverAttackOffsetInnerAngle_uValue_str;
        fResult = afCoverOffset - MapRangeClamped(fAngle, 0.0f, DEG_1_CombatCoverUtilities * fMaxAngle, 0.0f, afActorRadius) * fSign;
    }
    else
    {
        fResult = arCoverEdgeSegment.fLOSOffsetArray[auiDirection];
    }
    return fResult;
}
}   // namespace ns_CombatCoverUtilities_CalculateCoverAttackOffset

// @f4 0x14100d5d0  game/ai/combat/CombatCoverUtilities.cpp:2038
namespace ns_CombatCoverUtilities_GetCoverIndex {
// addr: 0x14100d5d0
// src: reasoned name, PC_PDB_2019 0x14100d5d0 CombatCoverUtilities::GetCoverIndex

extern float real_3f800000;     // upper bound of the normalized offset
extern float BSNavmeshCoverEdgeBase_VERTEX_POSITION_MULT;     // 1 / 65535 position scale
extern uint32_t BSNavmeshCoverEdgeBase_CONTINUOUS_MASK_1_uiMask;  // cover edge flag mask


class BSNavmesh
{
public:
    virtual void DeleteThis(unsigned int aFlags);
    void DecRefCount() throw()
    {
        if (_InterlockedDecrement(&refCount) == 0)
            DeleteThis(1);
    }

    long refCount;     // 0x08
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class R>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer() throw()
    {
        T* p = pPtr;
        if (p)
        {
            if (_InterlockedDecrement(&p->refCount) == 0)
                p->DeleteThis(1);
        }
    }
    T* pPtr;
};

class BSNavmeshInfo
{
public:
    bool GetNavMesh(BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>& arNavmesh) const throw();
};

struct BSNavmeshEdgeHandle
{
    BSNavmeshInfo* pInfo;
    char pad08[0x18 - 8];
};

struct NiPoint3
{
    float x, y, z;
};

extern "C" const BSNavmeshCoverEdge& BSNavmesh_QCoverEdge(const BSNavmesh* apNavmesh, uint16_t ausIndex) throw();
extern "C" bool BSNavmeshInfo_GetNavMesh_BSTSmartPointer(const BSNavmeshInfo* apInfo, BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>& arNavmesh) throw();

class CombatCoverEdge
{
public:
    BSNavmeshEdgeHandle hEdge;          // 0x00
    NiPoint3 VertexArray[2];            // 0x18
    NiPoint3 Normal;                    // 0x30
    NiPoint3 EdgeVector;                // 0x3c
    float fLength;                      // 0x48
    uint32_t uiCoverKey;                // 0x4c
    uint16_t usCoverEdgeIndexArray[4];  // 0x50
};

class LocalCombatCoverUtilities
{
public:
    static unsigned short GetCoverIndex(const CombatCoverEdge& arCoverEdge, float afOffset);
};

unsigned short LocalCombatCoverUtilities::GetCoverIndex(const CombatCoverEdge& arCoverEdge, float afOffset)
{
    unsigned short usIndex = 0xFFFF;
    float fFraction = afOffset / arCoverEdge.fLength;
    if (fFraction >= 0.0f && fFraction <= real_3f800000)
    {
        BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> spnavmesh;
        BSNavmeshInfo* pInfo = arCoverEdge.hEdge.pInfo;
        if (pInfo && BSNavmeshInfo_GetNavMesh_BSTSmartPointer(pInfo, spnavmesh))
        {
            usIndex = arCoverEdge.usCoverEdgeIndexArray[0];
            while (BSNavmesh_QCoverEdge(spnavmesh.pPtr, usIndex).uiData & BSNavmeshCoverEdgeBase_CONTINUOUS_MASK_1_uiMask)
            {
                if ((float)BSNavmesh_QCoverEdge(spnavmesh.pPtr, usIndex).usVertexArray[1] * BSNavmeshCoverEdgeBase_VERTEX_POSITION_MULT >= fFraction)
                    break;
                ++usIndex;
            }
        }
    }
    return usIndex;
}
}   // namespace ns_CombatCoverUtilities_GetCoverIndex

// @f4 0x14100db40  game/ai/combat/CombatCoverUtilities.cpp:2174
namespace ns_CombatCoverUtilities_CheckCover_CombatCoverEdge {
extern SettingT<GameSettingCollection> fCombatCoverCheckExtendEdgeDistance;
extern SettingT<GameSettingCollection> fCombatCoverCheckCoverHeightMin;
extern SettingT<GameSettingCollection> fCombatCoverCheckCoverHeightOffset;




template <class T>
class CombatFlagsT
{
public:
    bool IsSet(int aiBit) const { return (((unsigned int)Flags >> aiBit) & 1) != 0; }

    T Flags;
};

// Field names of CombatCoverData are guesses: only the offsets and widths are known.
class CombatCoverData
{
public:
    uint32_t uiUnknown00;   // meaning unknown
    uint8_t ucHeight;       // guess: cover height
    uint8_t ucUnknown05;    // meaning unknown
    CombatFlagsT<short> Flags;   // guess
};

class CombatCoverEdgeSegment : public CombatCoverData
{
public:
    float fOffsetArray[2];
    float fLOSOffsetArray[2];
};

class BSNavmeshMath
{
public:
    static bool LineSegmentToLine2DIntersection(const NiPoint3& arStart, const NiPoint3& arEnd,
                                                const NiPoint3& arLineStart, const NiPoint3& arLineEnd,
                                                NiPoint3* apIntersection);
};

class CombatCoverUtilities
{
public:
    static bool CheckCover(const CombatCoverEdge& arCoverEdge, const CombatCoverEdgeSegment& arCoverEdgeSegment,
                           const NiPoint3& arCoverLocation, unsigned int auiDirection,
                           const NiPoint3& arThreatLocation);
};

// src: PC_PDB_2019 0x14100db40
bool CombatCoverUtilities::CheckCover(const CombatCoverEdge& arCoverEdge, const CombatCoverEdgeSegment& arCoverEdgeSegment,
                                      const NiPoint3& arCoverLocation, unsigned int auiDirection,
                                      const NiPoint3& arThreatLocation)
{
    bool bResult = false;
    NiPoint3 intersection;
    if (BSNavmeshMath::LineSegmentToLine2DIntersection(arCoverLocation, arThreatLocation, arCoverEdge.VertexArray[0],
                                                       arCoverEdge.VertexArray[1], &intersection))
    {
        // Distance of the intersection along the edge.
        float fOffset = (intersection - arCoverEdge.VertexArray[0]).Dot(arCoverEdge.EdgeVector);

        // Open segment ends may be extended past their offsets.
        float afOffset[2];
        afOffset[0] = (auiDirection == 1 && arCoverEdgeSegment.Flags.IsSet(3))
                          ? arCoverEdgeSegment.fOffsetArray[0] - fCombatCoverCheckExtendEdgeDistance.uValue.f
                          : arCoverEdgeSegment.fOffsetArray[0];
        afOffset[1] = (auiDirection == 0 && arCoverEdgeSegment.Flags.IsSet(4))
                          ? arCoverEdgeSegment.fOffsetArray[1] + fCombatCoverCheckExtendEdgeDistance.uValue.f
                          : arCoverEdgeSegment.fOffsetArray[1];

        if (fOffset >= afOffset[0] && fOffset <= afOffset[1])
        {
            float fHeight = (float)arCoverEdgeSegment.ucHeight;
            float fHeightMin = fCombatCoverCheckCoverHeightMin.uValue.f;
            fHeight = fHeight > fHeightMin ? fHeight : fHeightMin;
            if (arCoverLocation.z + fHeight > intersection.z + fCombatCoverCheckCoverHeightOffset.uValue.f)
                bResult = true;
        }
    }
    return bResult;
}
}   // namespace ns_CombatCoverUtilities_CheckCover_CombatCoverEdge

// @f4 0x14100dc80  game/ai/combat/CombatCoverUtilities.cpp:2270
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS

extern const float real_7f7fffff;




// src: PC_PDB_2019 0x14100dc80
bool CombatCoverUtilities::CheckLedgeCover(const CombatCoverEdge &arCoverEdge, const NiPoint3 &arCoverLocation,
                                          const NiPoint3 &arThreatLocation, float afHeight) {
    const float fProjection = arCoverEdge.EdgeVector.Dot(arCoverLocation - arCoverEdge.VertexArray[0]);
    const float fOffset = fProjection > arCoverEdge.fLength ? arCoverEdge.fLength :
                          (fProjection < 0.0f ? 0.0f : fProjection);

    float fDistance = real_7f7fffff;
    const float endZ = arCoverEdge.VertexArray[1].z;
    const float startZ = arCoverEdge.VertexArray[0].z;
    const float fMinZ = startZ < endZ ? startZ : endZ;
    if (arThreatLocation.z < fMinZ + afHeight) {
        NiPoint3 toEdge = arCoverEdge.VertexArray[0] + arCoverEdge.EdgeVector * fOffset;
        toEdge -= arThreatLocation;
        fDistance = toEdge.XYLength() * afHeight / (fMinZ - arThreatLocation.z);
    }

    const NiPoint3 edgePoint = arCoverEdge.VertexArray[0] + arCoverEdge.EdgeVector * fOffset;
    const NiPoint3 delta = arCoverLocation - edgePoint;
    return delta.Dot(delta) >= fDistance * fDistance;
}
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x14100de50  game/ai/combat/CombatCoverUtilities.cpp:2282
namespace ns_CombatCoverUtilities_CalculateLedgeCoverDistance {
class CombatCoverEdge {
public:
    char unknown00[0x18];
    NiPoint3 start;
    NiPoint3 end;
    char unknown30[0xC];
    NiPoint3 direction;
};

class CombatCoverUtilities {
public:
    static float CalculateLedgeCoverDistance(const CombatCoverEdge& edge, float edgePosition, const NiPoint3& location, float height);
};

template <class T>
inline T Min(T a, T b) {
    return a < b ? a : b;
}

// src: PC_PDB_2019 0x14100de50
float CombatCoverUtilities::CalculateLedgeCoverDistance(const CombatCoverEdge& arCoverEdge, float afCoverOffset, const NiPoint3& arThreatLocation, float afHeight)
{
    float ledgeZ = Min(arCoverEdge.start.z, arCoverEdge.end.z);
    if (arThreatLocation.z < ledgeZ + afHeight) {
        float dx = arCoverEdge.start.x + arCoverEdge.direction.x * afCoverOffset - arThreatLocation.x;
        float dy = arCoverEdge.start.y + arCoverEdge.direction.y * afCoverOffset - arThreatLocation.y;
        float distance = sqrtf(dy * dy + dx * dx);
        return distance * afHeight / (ledgeZ - arThreatLocation.z);
    }
    return FLT_MAX;
}
}   // namespace ns_CombatCoverUtilities_CalculateLedgeCoverDistance

// @f4 0x14100e1d0  game/ai/combat/CombatCoverUtilities.cpp:2528
namespace ns_CombatCoverUtilities_CalculateCoverLocations_Actor {



extern float Actor_GetForwardLength(const Actor *self);
extern float Actor_GetWidth(const Actor *self);


class CombatCoverEdgeSegment {
public:
  int eType;
  short sIndex;
  short sFlags;
  float fStart;
  float fEnd;
  float fOffsetArray[2];
  bool IsFlagSet(int iBit) const {
    return ((static_cast<unsigned int>(sFlags) >> iBit) & 1) != 0;
  }
};

class CombatObject {
public:
  virtual ~CombatObject();
  unsigned int uiRefCount;
};

class CombatCoverLocation : public CombatObject {
public:
  CombatCoverEdge CoverEdge;
  CombatCoverEdgeSegment CoverEdgeSegment;
  NiPoint3 CoverLocation;
  NiPoint3 AttackLocation;
  NiPoint3 ThreatLocation;
  unsigned int hActor;
  int eActorStance;
  int Flags;
  float fCoverOffset;
  float fAttackOffset;
  void GetLocation(float afOffset, NiPoint3 &arLocation) const {
    arLocation = CoverEdge.EdgeVector * (afOffset - fCoverOffset) + CoverLocation;
  }
};

class CombatCoverUtilities {
public:
  static float CalculateCoverAttackOffset(
      const CombatCoverEdge &arCoverEdge,
      const CombatCoverEdgeSegment &arCoverEdgeSegment,
      const NiPoint3 &arCoverLocation, float afCoverOffset,
      unsigned int auiDirection, float afActorAttackOffset,
      float afActorRadius, const NiPoint3 &arTargetLocation);
  static void CalculateCoverLocations(
      Actor &arActor, const CombatCoverLocation &arCombatCoverLocation,
      const ActorStance &arStance, const NiPoint3 &arThreatLocation,
      float &arfCoverOffset, float &arfAttackOffset, NiPoint3 &arCoverLocation,
      NiPoint3 &arAttackLocation);
};

// src: PC_PDB_2019 0x14100e1d0
void CombatCoverUtilities::CalculateCoverLocations(
    Actor &arActor, const CombatCoverLocation &arCombatCoverLocation,
    const ActorStance &arStance, const NiPoint3 &arThreatLocation,
    float &arfCoverOffset, float &arfAttackOffset, NiPoint3 &arCoverLocation,
    NiPoint3 &arAttackLocation) {
  float fForwardLength = Actor_GetForwardLength(&arActor);
  float fActorRadius = Actor_GetWidth(&arActor) * 0.5f;
  if (!(fActorRadius > fForwardLength))
    fActorRadius = fForwardLength;
  float fAttackOffset = fabsf(arActor.GetFireLocationHorizontalOffset(
      arActor.GetRangedWeaponEquipIndex(), arStance));
  const CombatCoverEdgeSegment &rSegment =
      arCombatCoverLocation.CoverEdgeSegment;
  float fOffset = arCombatCoverLocation.CoverEdgeSegment.fOffsetArray[!arStance.bMirrored];
  if (rSegment.IsFlagSet(2)) {
    fOffset = (rSegment.fEnd + rSegment.fStart) * 0.5f;
  } else if (arStance.bMirrored) {
    fOffset += fAttackOffset;
    float fMax = rSegment.fEnd - fActorRadius - 0.0001f;
    if (!(fOffset < fMax))
      fOffset = fMax;
  } else {
    fOffset -= fAttackOffset;
    float fMin = fActorRadius + rSegment.fStart + 0.0001f;
    if (!(fOffset > fMin))
      fOffset = fMin;
  }
  arfCoverOffset = fOffset;
  arCombatCoverLocation.GetLocation(arfCoverOffset, arCoverLocation);
  arfAttackOffset = CalculateCoverAttackOffset(
      arCombatCoverLocation.CoverEdge, rSegment, arCoverLocation,
      arfCoverOffset, !arStance.bMirrored, fAttackOffset, fActorRadius,
      arThreatLocation);
  arCombatCoverLocation.GetLocation(arfAttackOffset, arAttackLocation);
}
}   // namespace ns_CombatCoverUtilities_CalculateCoverLocations_Actor

// @f4 0x141010ac0  game/ai/combat/CombatCoverUtilities.cpp:2113
namespace ns_CombatCoverUtilities_AdjustCoverLocations {
// addr: 0x141010ac0
// src: PC_PDB_2019 0x141010ac0
// src: reasoned from the cover search layout and callee signatures
// CombatCoverUtilities::AdjustCoverLocations

class CombatAimController;


// CombatUtilities::CalculateObstacleLOS
bool CombatUtilities_CalculateObstacleLOS(NiPoint3 const& arStart, NiPoint3 const& arEnd,
                   NiPoint3* apGroundLocation, TESObjectREFR** appObstacle,
                   float* apfFraction);

struct CombatCoverEdgeSegment
{
    int iCoverType;            // 0x00
    int iCoverFlags;           // 0x04
    float fOffsetArray[2];     // 0x08
    float fLOSOffsetArray[2];  // 0x10
};

struct CombatCoverSearchData
{
    uint32_t hActor;                                  // 0x00
    int Flags;                                        // 0x04
    char pad08[0x68];                                 // 0x08
    CombatAimController* spAimController;   // 0x70
};

extern float fCombatCoverCheckGroundHeightOffset_uValue_str;

class LocalCombatCoverUtilities
{
public:
    static void CombatCoverUtilities_AdjustCoverLocations(CombatCoverEdgeSegment const& arCoverEdgeSegment,
                              CombatCoverSearchData const& arSearchData,
                              NiPoint3& arCoverLocation,
                              NiPoint3& arAttackLocation);
};

void LocalCombatCoverUtilities::CombatCoverUtilities_AdjustCoverLocations(CombatCoverEdgeSegment const& arCoverEdgeSegment,
                                                   CombatCoverSearchData const& arSearchData,
                                                   NiPoint3& arCoverLocation,
                                                   NiPoint3& arAttackLocation)
{
    NiPoint3 groundLocation;

    if (!arSearchData.spAimController && !(arSearchData.Flags & 1))
        return;
    if (arCoverEdgeSegment.iCoverType >= 5)
        return;

    if (CombatUtilities_CalculateObstacleLOS(
            NiPoint3(arAttackLocation.x, arAttackLocation.y, arAttackLocation.z + fCombatCoverCheckGroundHeightOffset_uValue_str),
            NiPoint3(arAttackLocation.x, arAttackLocation.y, arAttackLocation.z - fCombatCoverCheckGroundHeightOffset_uValue_str),
            &groundLocation, nullptr, nullptr))
        return;

    arCoverLocation = (arCoverLocation == arAttackLocation) ? groundLocation : arCoverLocation;
    arAttackLocation.x = groundLocation.x;
    arAttackLocation.y = groundLocation.y;
    arAttackLocation.z = groundLocation.z;
}
}   // namespace ns_CombatCoverUtilities_AdjustCoverLocations
