// Functions of bspathfinding/BSPathingRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include <new>
#include <stdint.h>
#include <cstdint>
#include <float.h>
#include <intrin.h>
#include "BSIntrusiveRefCounted.h"
#include "BSTSingletonImplicit.h"
#include "BSTSmartPointer_BSPathingCell_BSTSmartPointerIntrusiveRefCount.h"
#include "NiMatrix3.h"
#include "NiTransform.h"
#include <DirectXMath.h>
#include <xmmintrin.h>
#include <xlocale>
#include "shared/BSStream.h"
#include "shared/Factory.h"
#include "shared/FactoryCreator.h"
#include "shared/StaticObject.h"
#include "shared/BSPathingRequest.h"
#include "MemoryManager.h"
#include "shared/BSTDerivedCreator.h"
#include "shared/BSPathingLockData.h"
#include "BSFixedString.h"
#include "shared/BSPathingStreamRead.h"
#include "BSPathingLocation.h"
#include "shared/BSPathingSearchParameters.h"
#include "shared/BSPathingActorAttributes.h"
#include "shared/RefObject.h"
#include "shared/IPathBuilderTracker.h"
#include "BSTArray_inst.h"
#include "types/BSPathingGoal.h"
#include "types/BSPathingRestrictions.h"
#include "types/BSNavmeshInfo.h"
#include "types/BSPathingCell.h"
#include "enums/BSCRC32.h"
#include "types/MovementActorAvoidanceParameters.h"

// @f4 0x1424c1f50  bspathfinding/BSPathingRequest.cpp:140
namespace ns_BSPathingRequest_ctor {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3(const NiPoint3 &arSrc) : x(arSrc.x), y(arSrc.y), z(arSrc.z) {}
};
extern const NiPoint3 NiPoint3_ZERO;
extern const NiPoint3 NiPoint3_INFINITY_POINT3;

class BSPathingCell;
class BSPathingLocation {
public:
  BSPathingLocation() throw();
  NiPoint3 Location;
  const BSNavmeshInfo* pNavMesh;
  const void *pNavMeshes;
  BSPathingCell* spCell;
  unsigned short usTriangle;
  unsigned char uiFlags;
  unsigned char uiClientData;
  void ClearClientData() throw() { uiClientData &= ~3; }
};

class BSPathingStart {
public:
  BSPathingStart() throw() : Tangent(FLT_MAX) { Location.ClearClientData(); }
  BSPathingLocation Location;
  float Tangent;
};

class BSPathingGoal {
public:
  BSPathingGoal() throw()
      : TargetPoint(NiPoint3_ZERO), fTargetAngleTolerance(FLT_MAX), fZDelta(FLT_MAX),
        fGoalRadius(FLT_MAX), fNormalizedSpeedAtGoal(0) {
    Location.uiClientData = 0;
  }
  NiPoint3 TargetPoint;
  float fTargetAngleTolerance;
  BSPathingLocation Location;
  float fZDelta;
  float fGoalRadius;
  float fNormalizedSpeedAtGoal;
};

class AvoidNodeArray;
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
  BSTSmartPointer() throw() : pObject(0) {}
  T *pObject;
};

class BSPathingRestrictions {
public:
  BSPathingRestrictions() throw() : AreaCenter(NiPoint3_INFINITY_POINT3), fAreaRadius(FLT_MAX) {}
  BSTSmartPointer<AvoidNodeArray> spAvoidNodeArray;
  NiPoint3 AreaCenter;
  float fAreaRadius;
};

class BSPathingSearchParameters {
public:
  BSPathingSearchParameters() throw();
  float fPreferredCostFactor;
  float fTangentSmoothingFactor;
  unsigned short uiRetryCount;
  unsigned short uiFlags;
  void AddFlags(unsigned short ausFlags) throw() { uiFlags |= ausFlags; }
};

class BSPathingActorAttributes {
public:
  BSPathingActorAttributes() throw()
      : fRadius(FLT_MAX), fHeight(FLT_MAX), fFloatHeight(0), uiData(4),
        ucTraversalFlags(3) {}
  void SetFlag(unsigned auiFlag, bool abSet) throw() {
    if (abSet)
      uiData |= auiFlag;
    else
      uiData &= ~auiFlag;
  }
  void SetRadius(float afRadius) throw() { fRadius = afRadius; }
  void SetHeight(float afHeight) throw() { fHeight = afHeight; }
  void AddTraversalFlags(unsigned char aucFlags) throw() { ucTraversalFlags |= aucFlags; }
  float fRadius;
  float fHeight;
  float fFloatHeight;
  BSTSmartPointer<BSPathingLockData> spLockData;
  unsigned uiData;
  unsigned char ucTraversalFlags;
};

class MovementActorAvoidanceParameters {
public:
  MovementActorAvoidanceParameters() throw();
  void *pAvoidanceData[4];
};

class MeanderSettingsData {
public:
  MeanderSettingsData() throw() : eMeanderType(0) {}
  unsigned eMeanderType;
  float fMeanderValues[5];
};

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator *self) throw();
extern void BSTArrayBase_ctor(BSTArrayBase *self) throw();
template <class T> class BSTArray {
public:
  BSTArray() throw() {
    BSTArrayHeapAllocator_ctor(&block);
    BSTArrayBase_ctor(&count);
  }
  BSTArrayHeapAllocator block;
  BSTArrayBase count;
};

class IMovementParameters;

class BSIntrusiveRefCounted {
public:
  BSIntrusiveRefCounted() throw() : uiRefCount(0) {}
  long uiRefCount;
};

class BSPathingRequest : public BSIntrusiveRefCounted {
public:
  BSPathingRequest();
  virtual ~BSPathingRequest();
  BSPathingStart Start;
  BSPathingGoal Goal;
  BSPathingRestrictions Restrictions;
  BSPathingSearchParameters SearchParameters;
  BSPathingActorAttributes ActorAttributes;
  MovementActorAvoidanceParameters ActorAvoidanceParameters;
  BSTSmartPointer<IMovementParameters> spDefaultParameters;
  MeanderSettingsData MeanderSettings;
  BSTArray<BSPathingStart> OptionalStartArray;
  bool bShouldMotionCorrectStartIdle;
  bool bRequiresPathStartIdle;
  bool bDisablePathEndIdle;
};

// src: PC_PDB_2019 0x1424c1f50
BSPathingRequest::BSPathingRequest()
    : bShouldMotionCorrectStartIdle(true), bRequiresPathStartIdle(false), bDisablePathEndIdle(false) {
  Goal.fGoalRadius = 35.0f;
  Goal.fZDelta = 180.0f;
  ActorAttributes.SetFlag(2, false);
  ActorAttributes.SetFlag(1, true);
  ActorAttributes.SetRadius(35.0f);
  ActorAttributes.SetHeight(128.0f);
  ActorAttributes.AddTraversalFlags(3);
  SearchParameters.AddFlags(9);
  ActorAttributes.SetFlag(0x400, true);
}
}   // namespace ns_BSPathingRequest_ctor

// @f4 0x1424c2110  bspathfinding/BSPathingRequest.cpp:176
namespace ns_BSPathingRequest_dtor {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev
struct BSPathingRequest;
struct Object2;
struct IMovementParameters;
struct BSPathingLockData;

class BSPathingAvoidNodeArray;
struct BSPathingRequest
{
    ~BSPathingRequest();
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
    uint8_t pad11[0x47];
    unsigned char m58; // +0x58
    uint8_t pad59[0x3f];
    BSPathingAvoidNodeArray* Restrictions_spAvoidNodeArray_m_pObject; // +0x98
    uint8_t pada0[0x30];
    BSPathingLockData* ActorAttributes_spLockData_pPtr; // +0xd0
    uint8_t padd8[0x8];
    unsigned char me0; // +0xe0
    uint8_t pade1[0x1f];
    IMovementParameters* spDefaultParameters_pPtr; // +0x100
    uint8_t pad108[0x18];
    unsigned char m120; // +0x120
};

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

struct IMovementParameters
{
    virtual void* vf0(int);
    int uiRefCount; // +0x8
};

struct BSPathingLockData
{
    virtual void* vf0(int);
    int uiRefCount; // +0x8
};


extern unsigned char BSPathingRequest_vftable[];
void* BSTArrayRefCounted_BSPathingAvoidNode_BSTArrayHeapAllocator_DecRefCount(void*);
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_Deallocate(Object2*);
void* BSTArrayHeapAllocator_dtor(Object2*);
void* BSPathingLocation_dtor(void*);
void* MovementActorAvoidanceParameters_dtor(void*);

// src: PC_PDB_2019 0x1424c2110
BSPathingRequest::~BSPathingRequest()
{
    this->m0 = BSPathingRequest_vftable;
    Object2* sub = (Object2*)&this->m120;
    void* value9 = sub->m0;
    if (sub->m0 != 0)
    {
        void* value7 = sub->m0;
        if (sub->m10 != 0)
        {
            int value2 = sub->m10;
            void* value3 = sub->m0;
            void* cur = value3;
            unsigned __int64 cur2 = (unsigned int)value2;
            do
            {
                BSPathingLocation_dtor(cur);
                cur = (uint8_t*)cur + 0x38;
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value7 = cur;
        }
        BSTArrayHeapAllocator_Deallocate(sub);
        sub->m10 = 0;
        value9 = value7;
    }
    BSTArrayBase_dtor(&sub->m10);
    BSTArrayHeapAllocator_dtor(sub);
    if (this->spDefaultParameters_pPtr != 0)
    {
        IMovementParameters* value12 = this->spDefaultParameters_pPtr;
        if (_InterlockedDecrement((long*)&this->spDefaultParameters_pPtr->uiRefCount) == 0)
        {
            value12->vf0(1);
        }
    }
    MovementActorAvoidanceParameters_dtor(&this->me0);
    if (this->ActorAttributes_spLockData_pPtr != 0)
    {
        BSPathingLockData* value15 = this->ActorAttributes_spLockData_pPtr;
        if (_InterlockedDecrement((long*)&this->ActorAttributes_spLockData_pPtr->uiRefCount) == 0)
        {
            value15->vf0(1);
        }
    }
    if (this->Restrictions_spAvoidNodeArray_m_pObject != 0)
    {
        BSTArrayRefCounted_BSPathingAvoidNode_BSTArrayHeapAllocator_DecRefCount(this->Restrictions_spAvoidNodeArray_m_pObject);
    }
    BSPathingLocation_dtor(&this->m58);
    BSPathingLocation_dtor(&this->m10);
}
}   // namespace ns_BSPathingRequest_dtor

// @f4 0x1424c2210  bspathfinding/BSPathingRequest.cpp:126
// Does nothing (an empty override or callback).
void BSPathingRequest_InitSDM()
{
}

// @f4 0x1424c2220  bspathfinding/BSPathingRequest.cpp:129
// Does nothing (an empty override or callback).
void BSPathingRequest_KillSDM()
{
}

// @f4 0x1424c2230  bspathfinding/BSPathingRequest.cpp:205
namespace ns_BSPathingRequest_GetType {
extern int icrc_BSPathingRequest;
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);

int BSPathingRequest_GetType()
{
    if (icrc_BSPathingRequest == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&icrc_BSPathingRequest, "BSPathingRequest", BSCRC32::FORCE_CASE_NONE, 0);
    }
    return icrc_BSPathingRequest;
}
}   // namespace ns_BSPathingRequest_GetType

// @f4 0x1424c2270  bspathfinding/BSPathingRequest.cpp:212
extern int icrc_BSPathingRequest;
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);

int BSPathingRequest_GetClassType()
{
    if (icrc_BSPathingRequest == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&icrc_BSPathingRequest, "BSPathingRequest", BSCRC32::FORCE_CASE_NONE, 0);
    }
    return icrc_BSPathingRequest;
}

// @f4 0x1424c22b0  bspathfinding/BSPathingRequest.cpp:181
namespace ns_BSPathingRequest_CopyTo {
class BSNavmeshInfo;
class BSPathingCell;
class BSPathingLocation {
public:
  NiPoint3 Location;
  const BSNavmeshInfo* pNavMesh;
  const void *pNavMeshes;
  BSPathingCell* spCell;
  unsigned short usTriangle;
  unsigned char uiFlags;
  unsigned char uiClientData;
  BSPathingLocation &operator=(const BSPathingLocation &arLoc);
};

class BSPathingStart {
public:
  BSPathingLocation StartLocation;
  float fStartDirection;
};

class BSPathingGoal {
public:
  NiPoint3 GoalPoint;
  float fGoalDirection;
  BSPathingLocation GoalLocation;
  float fGoalRadius;
  float fGoalHeight;
  unsigned uiGoalFlags;
  BSPathingGoal &operator=(const BSPathingGoal &arGoal) {
    GoalLocation = arGoal.GoalLocation;
    fGoalRadius = arGoal.fGoalRadius;
    fGoalHeight = arGoal.fGoalHeight;
    GoalPoint = arGoal.GoalPoint;
    fGoalDirection = arGoal.fGoalDirection;
    uiGoalFlags = arGoal.uiGoalFlags;
    return *this;
  }
};

class BSPathingAvoidNode;
template <class T, class Allocator> class BSTArrayRefCounted {
public:
  char arrayData[0x18];
  volatile long iRefCount;
  void IncRefCount() { _InterlockedIncrement(&iRefCount); }
  void DecRefCount();
};
typedef BSTArrayRefCounted<BSPathingAvoidNode, BSTArrayHeapAllocator> AvoidNodeArray;

template <class T> class BSTSmartPointer {
public:
  T *pObject;
  BSTSmartPointer &operator=(const BSTSmartPointer &arRhs) {
    T *pOld = pObject;
    T *pNew = arRhs.pObject;
    if (pOld != pNew) {
      if (pNew)
        pNew->IncRefCount();
      pObject = pNew;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  BSTSmartPointer &operator=(T *apRhs) {
    T *pOld = pObject;
    if (apRhs != pOld) {
      if (apRhs)
        apRhs->IncRefCount();
      pObject = apRhs;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  T *get() const { return pObject; }
};

class BSPathingRestrictions {
public:
  BSTSmartPointer<AvoidNodeArray> spAvoidNodeArray;
  float fRestrictionValues[4];
};

class BSPathingSearchParameters {
public:
  float fSearchValues[2];
  unsigned short usSearchLimitA;
  unsigned short usSearchLimitB;
  BSPathingSearchParameters &operator=(const BSPathingSearchParameters &arRhs) {
    fSearchValues[0] = arRhs.fSearchValues[0];
    fSearchValues[1] = arRhs.fSearchValues[1];
    usSearchLimitA = arRhs.usSearchLimitA;
    usSearchLimitB = arRhs.usSearchLimitB;
    return *this;
  }

};

class BSPathingActorAttributes {
public:
  void *pAttributeData[4];
  const BSPathingActorAttributes &operator=(const BSPathingActorAttributes &arAttributes);
};

class MovementActorAvoidanceParameters {
public:
  void *pAvoidanceData[4];
  void CopyTo(MovementActorAvoidanceParameters &arOther) const;
};

class BSIntrusiveRefCounted {
public:
  volatile long uiRefCount;
};

class IMovementParameters {
public:
  virtual ~IMovementParameters();
  BSIntrusiveRefCounted kRefCount;
  void IncRefCount() { _InterlockedIncrement(&kRefCount.uiRefCount); }
  void DecRefCount() {
    if (_InterlockedDecrement(&kRefCount.uiRefCount) == 0)
      delete this;
  }
};

extern bool BSTArray_CopyTo_BSPathingStart(const void *self, void *arDestArray);

class BSPathingRequest {
public:
  virtual ~BSPathingRequest();
  BSIntrusiveRefCounted kRefCount;
  BSPathingStart Start;
  BSPathingGoal Goal;
  BSPathingRestrictions Restrictions;
  BSPathingSearchParameters SearchParameters;
  BSPathingActorAttributes ActorAttributes;
  MovementActorAvoidanceParameters ActorAvoidanceParameters;
  BSTSmartPointer<IMovementParameters> spDefaultParameters;
  void *MeanderSettings[3];
  void *OptionalStartArray[3];
  bool bShouldMotionCorrectStartIdle;
  bool bRequiresPathStartIdle;
  bool bDisablePathEndIdle;
  virtual void CopyTo(BSPathingRequest *apDest) const;
};

// src: PC_PDB_2019 0x1424c22b0
void BSPathingRequest::CopyTo(BSPathingRequest *apDest) const {
  if (apDest) {
    apDest->Start = Start;
    apDest->Goal = Goal;
    apDest->Restrictions = Restrictions;
    apDest->SearchParameters = SearchParameters;
    apDest->ActorAttributes = ActorAttributes;
    ActorAvoidanceParameters.CopyTo(apDest->ActorAvoidanceParameters);
    apDest->spDefaultParameters = spDefaultParameters.get();
    BSTArray_CopyTo_BSPathingStart(OptionalStartArray, apDest->OptionalStartArray);
    apDest->bShouldMotionCorrectStartIdle = bShouldMotionCorrectStartIdle;
    apDest->bRequiresPathStartIdle = bRequiresPathStartIdle;
    apDest->bDisablePathEndIdle = bDisablePathEndIdle;
  }
}
}   // namespace ns_BSPathingRequest_CopyTo

// @f4 0x1424c2480  bspathfinding/BSPathingRequest.cpp:223
namespace ns_BSPathingRequest_Write {
class BSPathingStreamWrite {
public:
    virtual bool WriteFixedString(const BSFixedString&) = 0;
    virtual bool WriteFloat(float) = 0;
    virtual bool WriteUnsigned64(uint64_t) = 0;
    virtual bool WriteSigned64(int64_t) = 0;
    virtual bool WriteUnsigned32(unsigned int) = 0;
    virtual bool WriteSigned32(int) = 0;
    virtual bool WriteUnsigned16(unsigned short) = 0;
    virtual bool WriteSigned16(short) = 0;
    virtual bool WriteUnsigned8(unsigned char) = 0;
    virtual bool WriteSigned8(char) = 0;
    virtual bool WriteBool(bool) = 0;
};


struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    operator bool() const { return pointer != nullptr; }
    T* operator->() const { return pointer; }

private:
    T* pointer;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned int index) const { return static_cast<const T*>(this->data)[index]; }
};

template <unsigned int Bytes>
class BSTSmallArrayHeapAllocator {
    unsigned int capacityAndLocalFlag;
    union {
        void* heap;
        unsigned char local[Bytes];
    };
};


class BSPathingStart {
public:
    void Write(BSPathingStreamWrite& stream) const;

private:
    BSPathingLocation location;
    float angle;
};

class BSPathingGoal {
public:
    void Write(BSPathingStreamWrite& stream) const;

private:
    NiPoint3 faceTarget;
    float facingTolerance;
    BSPathingLocation location;
    float angleTolerance;
    float radius;
    float endSpeed;
};

class BSPathingAvoidNodeArray;
class BSPathingRestrictions {
public:
    void Write(BSPathingStreamWrite& stream) const;

private:
    BSTSmartPointer<BSPathingAvoidNodeArray> avoidNodes;
    NiPoint3 center;
    float radius;
};

class BSPathingSearchParameters {
public:
    void Write(BSPathingStreamWrite& stream) const;

private:
    float preferredFactor;
    float tangentSmoothingFactor;
    uint16_t retryCount;
    uint16_t flags;
};

class BSPathingActorAttributes {
public:
    void Write(BSPathingStreamWrite& stream) const;

private:
    float radius;
    float height;
    float floatHeight;
    BSTSmartPointer<BSPathingLockData> lockData;
    uint32_t flags;
    uint8_t traversalFlags;
};

class MovementActorAvoidanceParameters {
public:
    void Write(BSPathingStreamWrite& stream) const;

private:
    BSTArray<unsigned int, BSTSmallArrayHeapAllocator<4> > actorIDs;
    unsigned int avoidanceMode;
};

class IMovementParameters : public BSIntrusiveRefCounted {
public:
    virtual ~IMovementParameters();
    virtual float GetStartSpeed() const = 0;
    virtual float GetDeceleration() const = 0;
    virtual float GetAcceleration() const = 0;
    virtual float GetTurnSpeed() const = 0;
    virtual void GetMovementSpeeds(NiPoint3& speeds) const = 0;
    virtual unsigned int GetType() const = 0;
    virtual void Write(BSPathingStreamWrite& stream) const = 0;
    virtual void Read(BSPathingStreamRead& stream) = 0;
};

class BSPathingRequest : public BSIntrusiveRefCounted {
public:
    virtual ~BSPathingRequest();
    virtual unsigned int GetType() const;
    virtual void CopyTo(BSPathingRequest* request) const;
    virtual void Write(BSPathingStreamWrite& stream) const;
    virtual void Read(BSPathingStreamRead& stream);

private:
    BSPathingStart start;
    BSPathingGoal goal;
    BSPathingRestrictions restrictions;
    BSPathingSearchParameters search;
    BSPathingActorAttributes actor;
    MovementActorAvoidanceParameters avoidance;
    BSTSmartPointer<IMovementParameters> movementParameters;
    uint32_t requestState;
    unsigned char unmodeledState[0x14];
    BSTArray<BSPathingStart> optionalStarts;
    bool useStartIdleCorrection;
    bool straightLinePath;
    bool useEndSpeed;
};

// src: PC_PDB_2019 0x1424c2480
void BSPathingRequest::Write(BSPathingStreamWrite& arStream) const
{
    start.Write(arStream);
    goal.Write(arStream);
    restrictions.Write(arStream);
    search.Write(arStream);
    actor.Write(arStream);
    if (movementParameters) {
        const unsigned int type = movementParameters->GetType();
        arStream.WriteUnsigned32(type);
        movementParameters->Write(arStream);
    } else {
        arStream.WriteUnsigned32(0);
    }
    avoidance.Write(arStream);
    const unsigned int count = optionalStarts.size;
    arStream.WriteUnsigned32(count);
    for (unsigned int index = 0; index < count; ++index)
        optionalStarts[index].Write(arStream);
    arStream.WriteBool(useStartIdleCorrection);
    arStream.WriteBool(straightLinePath);
    arStream.WriteBool(useEndSpeed);
}
}   // namespace ns_BSPathingRequest_Write

// @f4 0x1424c25b0  bspathfinding/BSPathingRequest.cpp:246
namespace ns_BSPathingRequest_Read {
// src: PC_PDB_2019 0x1424c25b0

class BSPathingStreamRead {
public:
    virtual void ReadU8(unsigned char& value) = 0;
    virtual void ReadU16(unsigned short& value) = 0;
    virtual void ReadU32(unsigned int& value) = 0;
    virtual void ReadI64(long long& value) = 0;
    virtual void ReadU32At4(uint32_t& value) = 0;
    virtual void ReadF32(float& value) = 0;
    virtual void ReadF64(double& value) = 0;
    virtual void ReadText() = 0;
    virtual void Align() = 0;
    virtual void Skip() = 0;
    virtual void ReadBool(bool& value) = 0;
};

struct BSPathingStart {
    unsigned char data[0x38];
};





struct MovementActorAvoidanceParameters {
    unsigned char data[0x20];
};

struct MeanderSettingsData {
    unsigned char data[0x18];
};

struct IMovementParameters {
};

struct BSTSmartPointerIntrusiveRefCount {
};

template <class T, class P>
class BSTSmartPointer {
    void* ptr;
};

template <class T, class A>
class BSTArray {
public:
    T* data;
    uint32_t capacity;
    uint32_t size;
    uint64_t reserved;
    uint32_t Add();
};

class BSPathingRequest {
public:
    unsigned char refCountBase[0x10];
    BSPathingStart Start;
    BSPathingGoal Goal;
    BSPathingRestrictions Restrictions;
    BSPathingSearchParameters SearchParameters;
    BSPathingActorAttributes ActorAttributes;
    MovementActorAvoidanceParameters ActorAvoidanceParameters;
    BSTSmartPointer<IMovementParameters, BSTSmartPointerIntrusiveRefCount> spDefaultParameters;
    MeanderSettingsData MeanderSettings;
    BSTArray<BSPathingStart, BSTArrayHeapAllocator> OptionalStartArray;
    bool bShouldMotionCorrectStartIdle;
    bool bRequiresPathStartIdle;
    bool bDisablePathEndIdle;
};

void BSPathingStart_Read(BSPathingStart& start, BSPathingStreamRead& stream);
void BSPathingGoal_Read(BSPathingGoal& goal, BSPathingStreamRead& stream);
void BSPathingRestrictions_Read(BSPathingRestrictions& restrictions, BSPathingStreamRead& stream);
void BSPathingSearchParameters_Read(BSPathingSearchParameters& parameters, BSPathingStreamRead& stream);
void BSPathingActorAttributes_Read(BSPathingActorAttributes& attributes, BSPathingStreamRead& stream);
void BSTPathingFactoryManager_Read_IMovementParameters(BSPathingStreamRead& stream, BSTSmartPointer<IMovementParameters, BSTSmartPointerIntrusiveRefCount>& params);
void MovementActorAvoidanceParameters_Read(MovementActorAvoidanceParameters& parameters, BSPathingStreamRead& stream);
uint32_t BSTArray_BSPathingStart_BSTArrayHeapAllocator_Add_BSPathingRequest_2(BSTArray<BSPathingStart, BSTArrayHeapAllocator>& array);

void BSPathingRequest_Read(BSPathingRequest* pThis, BSPathingStreamRead& arStream)
{
    BSPathingStart_Read(pThis->Start, arStream);
    BSPathingGoal_Read(pThis->Goal, arStream);
    BSPathingRestrictions_Read(pThis->Restrictions, arStream);
    BSPathingSearchParameters_Read(pThis->SearchParameters, arStream);
    BSPathingActorAttributes_Read(pThis->ActorAttributes, arStream);
    BSTPathingFactoryManager_Read_IMovementParameters(arStream, pThis->spDefaultParameters);
    MovementActorAvoidanceParameters_Read(pThis->ActorAvoidanceParameters, arStream);

    uint32_t inumOptionalStarts = 0;
    arStream.ReadU32At4(inumOptionalStarts);
    for (uint32_t i = 0; i < inumOptionalStarts; ++i)
    {
        BSTArray_BSPathingStart_BSTArrayHeapAllocator_Add_BSPathingRequest_2(pThis->OptionalStartArray);
        BSPathingStart_Read(pThis->OptionalStartArray.data[i], arStream);
    }

    arStream.ReadBool(pThis->bShouldMotionCorrectStartIdle);
    arStream.ReadBool(pThis->bRequiresPathStartIdle);
    arStream.ReadBool(pThis->bDisablePathEndIdle);
}
}   // namespace ns_BSPathingRequest_Read

// @f4 0x1424c26c0  bspathfinding/BSPathingRequest.cpp:324
namespace ns_BSPathingRequest_CheckValid {
class QuestPathingRequest;

// src: RTTI (slot 5 of QuestPathingRequest's vtable, shared with 45 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void BSPathingRequest_CheckValid(QuestPathingRequest* object)
{
}
}   // namespace ns_BSPathingRequest_CheckValid

// @f4 0x1424c26d0  bspathfinding/BSPathingRequest.cpp:273
namespace ns_BSPathingRequest_SetActorLockData {
// Stores a reference-counted object at +0xd0 and records in the flags at +0xd8 whether one was given.

// src: Gamebryo NiRefObject (vtable, interlocked reference count at +8)
class NiRefObject
{
public:
    virtual ~NiRefObject();

    void IncRefCount() { _InterlockedIncrement((long*)&m_uiRefCount); }
    void DecRefCount()
    {
        if (_InterlockedDecrement((long*)&m_uiRefCount) == 0)
            delete this;
    }

    uint32_t m_uiRefCount;   // 08
};

// src: Gamebryo NiPointer<T>
template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* pObject)
    {
        T* old = m_pObject;
        if (pObject != old)
        {
            if (pObject)
                pObject->IncRefCount();
            m_pObject = pObject;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }

    NiPointer& operator=(const NiPointer& ptr) { return *this = ptr.m_pObject; }

    T* m_pObject;
};

class BSPathingRequest
{
public:
    void BSPathingRequest_SetActorLockData(const NiPointer<NiRefObject>& object);

    char pad[0xd0];
    NiPointer<NiRefObject> m_object;   // d0
    uint32_t ActorAttributes_uiData;                  // d8
};

void BSPathingRequest::BSPathingRequest_SetActorLockData(const NiPointer<NiRefObject>& aspLockData)
{
    if (aspLockData.m_pObject)
    {
        ActorAttributes_uiData |= 0xC;
        m_object = aspLockData;
    }
    else
    {
        ActorAttributes_uiData &= ~4u;
        ActorAttributes_uiData |= 8;
    }
}
}   // namespace ns_BSPathingRequest_SetActorLockData

// @f4 0x1424c28a0  bspathfinding/BSPathingRequest.cpp:294
struct Obj { char m_pad[1]; };
Obj* BSPathingRequest_QActorAvoidanceParameters(Obj* self) { return (Obj*)(self + 0xe0); }

// @f4 0x1424c28b0  bspathfinding/BSPathingRequest.cpp:301
int MovementActorAvoidanceParameters_SetActorAvoidanceType(void* self, unsigned int value);

// src: reasoned - advances self by 0xe0 and tail-calls MovementActorAvoidanceParameters_SetActorAvoidanceType with 0
int BSPathingRequest_SetActorAvoidanceParametersAllActors(void* self)
{
    return MovementActorAvoidanceParameters_SetActorAvoidanceType((char*)self + 0xe0, MovementActorAvoidanceParameters::AVOID_ALL_ACTORS);
}

// @f4 0x1424c28d0  bspathfinding/BSPathingRequest.cpp:308
namespace ns_BSPathingRequest_SetActorAvoidanceParametersNoActor {
void MovementActorAvoidanceParameters_SetActorAvoidanceType(void* member, int mode);

// Calls MovementActorAvoidanceParameters_SetActorAvoidanceType on the object's member at offset 0xE0 with mode 1.
void BSPathingRequest_SetActorAvoidanceParametersNoActor(char* object)
{
    MovementActorAvoidanceParameters_SetActorAvoidanceType(object + 0xE0, MovementActorAvoidanceParameters::AVOID_NO_ACTORS);
}
}   // namespace ns_BSPathingRequest_SetActorAvoidanceParametersNoActor

// @f4 0x1424c28f0  bspathfinding/BSPathingRequest.cpp:316
void MovementActorAvoidanceParameters_SetActorAvoidanceType(void* member, int mode);
void MovementActorAvoidanceParameters_AddActor(void* member, uint32_t value);

// Switches the object's member at +0xE0 to mode 3 (MovementActorAvoidanceParameters_SetActorAvoidanceType), then hands it the value (MovementActorAvoidanceParameters_AddActor).
void BSPathingRequest_SetActorAvoidanceParametersIgnoreOneActor(char* object, uint32_t value)
{
    char* member = object + 0xE0;
    MovementActorAvoidanceParameters_SetActorAvoidanceType(member, MovementActorAvoidanceParameters::IGNORE_SELECTED);
    MovementActorAvoidanceParameters_AddActor(member, value);
}

// @f4 0x1424c2930  bspathfinding/BSPathingRequest.cpp:330
typedef void (*StoredCallback1)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
typedef void (*StoredCallback2)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
extern uint8_t str_Origin_s[];
extern uint8_t str_Destination_s[];
void BSPathingLocation_PrintDebugText(uint64_t, uint64_t, uint64_t);

void BSPathingRequest_PrintDebugText(int64_t self,int64_t *apDebugText)

{
  uint8_t value1 [272];

  BSPathingLocation_PrintDebugText((uint64_t)(self + 0x10),(uint64_t)(value1),(uint64_t)(0x104));
  (*reinterpret_cast<const StoredCallback1*>((*apDebugText + 0x30)))((uint64_t)(apDebugText), (uint64_t)(0), (uint64_t)(1), (uint64_t)(str_Origin_s), (uint64_t)(value1));
  BSPathingLocation_PrintDebugText((uint64_t)(self + 0x58),(uint64_t)(value1),(uint64_t)(0x104));
  (*reinterpret_cast<const StoredCallback2*>((*apDebugText + 0x30)))((uint64_t)(apDebugText), (uint64_t)(0), (uint64_t)(1), (uint64_t)(str_Destination_s), (uint64_t)(value1));
  return;
}

// @f4 0x1424c29d0  bspathfinding/BSPathingRequest.cpp:361

// Counted pointer (NiPointer): assignment takes the new reference before dropping the old one.
struct RefPointer
{
    RefPointer& operator=(RefObject* object)
    {
        RefObject* old = pointer;
        if (object != old)
        {
            if (object)
                _InterlockedIncrement(&object->refCount);
            pointer = object;
            if (old && _InterlockedDecrement(&old->refCount) == 0)
                delete old;
        }
        return *this;
    }

    RefObject* pointer;
};

// Snapshot of a source's state.
struct SourceState
{
    uint32_t id;
    uint32_t pad04;
    RefPointer object;  // 0x08
    bool enabled;       // 0x10
    bool pending;       // 0x11
};

// The source whose state is copied out.
struct StateSource
{
    uint8_t headerData[0xb0];
    uint32_t id;          // 0xb0
    uint8_t padb4[0x1c];
    RefObject* object;    // 0xd0
    uint32_t flags;       // 0xd8
    bool enabled;         // 0xdc
};

// Fills state from the source; pending is set when the two-bit mode in bits 2-3 is 1.
void BSPathingRequest_GetSmoothingParameters(StateSource* source, SourceState* state)
{
    state->id = source->id;
    state->object = source->object;
    state->enabled = source->enabled;
    state->pending = (source->flags & 0xc) == 4;
}

// @f4 0x1424c2a60  bspathfinding/BSPathingRequest.cpp:380
namespace ns_BSPathingRequest_GetPathBuilderTracker {

class NullPathBuilderTracker : public IPathBuilderTracker, public BSTSingletonImplicit<NullPathBuilderTracker>
{
};

class BSPathingRequest : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingRequest();
    IPathBuilderTracker& GetPathBuilderTracker() const;
};

// src: PC_PDB_2019 0x1424c2a60
IPathBuilderTracker& BSPathingRequest::GetPathBuilderTracker() const
{
    return NullPathBuilderTracker::QInstance();
}
}   // namespace ns_BSPathingRequest_GetPathBuilderTracker

// @f4 0x1424c2a70  bspathfinding/BSPathingRequest.cpp:393
namespace ns_BSPathingRequest_IsValid {


// src: PC_PDB_2019 (BSPathingLocation, 0x30 bytes; the shared layout with its GetCell)
class BSPathingLocation
{
public:
    const BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& GetCell() const;

    NiPoint3 Location;                                                          // 0x00
    const BSNavmeshInfo* pNavMesh;                                              // 0x10
    const BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator>* pNavMeshes;    // 0x18
    BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> spCell;    // 0x20
    unsigned short usTriangle;                                                  // 0x28
    unsigned char uiFlags;                                                      // 0x2a (bit 1: no goal cell needed)
    unsigned char uiClientData;                                                 // 0x2b
};

// src: PC_PDB_2019 (BSPathingStart, 0x38 bytes; the location first, member name assumed)
struct BSPathingStart
{
    BSPathingLocation Location;   // 0x00
    char cData30[0x8];
};

// src: PC_PDB_2019 (BSPathingGoal, 0x50 bytes; its location at 0x10, member name assumed)
struct BSPathingGoal
{
    char cData00[0x10];
    BSPathingLocation Location;   // 0x10
    char cData40[0x10];
};

// src: PC_PDB_2019 (BSPathingActorAttributes, 0x20 bytes; three flag bits at 0x1c, their names unknown)
struct BSPathingActorAttributes
{
    char cData00[0x1C];
    bool bAttribute0 : 1;  // 0x1c
    bool bAttribute1 : 1;
    bool bAttribute2 : 1;
};

// src: PC_PDB_2019 (BSPathingRequest: Start 0x10, Goal 0x48, ActorAttributes 0xc0)
class BSPathingRequest
{
public:
    bool IsValid() const;

    char cData00[0x10];
    BSPathingStart Start;                          // 0x10
    BSPathingGoal Goal;                            // 0x48
    char cData98[0x28];                            // Restrictions, SearchParameters
    BSPathingActorAttributes ActorAttributes;      // 0xc0
};

// Whether the request has a start cell, a goal cell unless the goal does not need one, and one of the three attribute bits set.
// src: PC_PDB_2019 0x1424c2a70
bool BSPathingRequest::IsValid() const
{
    return !Start.Location.GetCell().pPtr ? false : (!((Goal.Location.uiFlags & 2) > 0) && !Goal.Location.GetCell().pPtr) ? false : (ActorAttributes.bAttribute0 || ActorAttributes.bAttribute1 || ActorAttributes.bAttribute2) ? true : false;
}
}   // namespace ns_BSPathingRequest_IsValid

// @f4 0x1424c2ad0  bspathfinding/BSPathingRequest.cpp:421
extern const float fPathingLargeActorRadius_uValue_str;  // a float setting

// Answers true when flag 0x10 of the byte at +0xDC is set, or when the value at +0xC0 reaches fPathingLargeActorRadius_uValue_str.
bool BSPathingRequest_GetLargeCreature(const char* object)
{
    if ((object[0xDC] & 0x10) || !(fPathingLargeActorRadius_uValue_str > *reinterpret_cast<const float*>(object + 0xC0))) {
        return true;
    }
    return false;
}

// @f4 0x1424c2b00  bspathfinding/BSPathingRequest.cpp:346
namespace ns_BSPathingRequest_AddOptionalStart {
extern "C" uint32_t BSTArray_BSPathingStart_BSTArrayHeapAllocator_Add_BSPathingRequest_2(void* array);
extern "C" void BSPathingLocation_operator_assign(void* entry, const void* source);

// One element of the value array, 0x38 bytes.  src: reasoned name
struct Elem {
    int32_t value00;        // +0x00
    int32_t value04;        // +0x04
    int32_t value08;        // +0x08
    void* data10;           // +0x10
    void* data18;           // +0x18
    void* ref20;            // +0x20
    uint16_t flags28;       // +0x28
    uint8_t flags2a;        // +0x2a
    uint8_t flags;          // +0x2b
    char pad2c[0x04];
    float value30;          // +0x30

    // Clears the pending bit and marks the element as in use.
    void MarkUsed() { flags &= ~2u; flags |= 1; }
    // Sets or clears the flagged bit.
    void MarkFlagged(bool on) { flags &= ~8u; flags |= on ? 8 : 0; }
};

// The owning object and its growable array at +0x120.  src: reasoned name
struct BSPathingRequest {
    char pad00[0x120];
    Elem* OptionalStartArray_pBuffer;            // +0x120
    uint32_t OptionalStartArray_iAllocSize;      // +0x128
    uint32_t pad12c;        // +0x12c
    uint32_t OptionalStartArray_iSize;          // +0x130
    void AddOptionalStart(const void* source, bool active, float value, bool flagged);
};

// The most recently appended element.  src: reasoned name
static inline Elem& Last(BSPathingRequest* self)
{
    return self->OptionalStartArray_pBuffer[self->OptionalStartArray_iSize - 1];
}

// Appends a copy of a value and marks the new element.  src: reasoned name
void BSPathingRequest::AddOptionalStart(const void* aLocation, bool abUseInitialHeading, float afInitialPathHeading, bool aStartsMovingC)
{
    BSTArray_BSPathingStart_BSTArrayHeapAllocator_Add_BSPathingRequest_2(&OptionalStartArray_pBuffer);

    Elem& entry = Last(this);
    uint8_t saved = entry.flags;
    BSPathingLocation_operator_assign(&entry, aLocation);
    entry.flags = saved;

    if (abUseInitialHeading) {
        Last(this).value30 = afInitialPathHeading;
        Last(this).MarkUsed();
        Last(this).MarkFlagged(aStartsMovingC);
    }
}
}   // namespace ns_BSPathingRequest_AddOptionalStart

// @f4 0x1424c2be0  bspathfinding/BSPathingRequest.cpp:447
class QuestPathingRequest;

// src: RTTI (slot 7 of QuestPathingRequest's vtable, shared with 22 other vtables); the function's name is not known. It returns true.
bool BSPathingRequest_UpdateRequest(QuestPathingRequest* object)
{
    return true;
}

// @f4 0x1424c2bf0  bspathfinding/BSPathingRequest.cpp:436
void* BSPathingRequest_lambda_6dea40eb_ctor(void** self, void* value) { *self = value; return self; }

// @f4 0x1424c2c00  bspathfinding/BSPathingRequest.cpp:433
// Stores into *result whether the 32-bit id at +0x20 of the entry equals the id the key points to; always returns 1.
unsigned int BSPathingRequest_lambda_6dea40eb_operator_call(const unsigned int** key, const char* entry, bool* result)
{
    *result = *reinterpret_cast<const unsigned int*>(entry + 0x20) == **key;
    return 1;
}

// @f4 0x1424c2db0  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_BSPathingStart {
class BSPathingLocation;
extern void BSPathingLocation_ctor_2(BSPathingLocation* destination, const BSPathingLocation& source) throw();

class BSPathingLocation {
public:
    BSPathingLocation(const BSPathingLocation& other) { BSPathingLocation_ctor_2(this, other); }
private:
    __declspec(align(8)) unsigned char locationData[48];
};

class BSPathingStart {
    BSPathingLocation Location;
    float Tangent;
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

template<class T, class Allocator>
template<class P>
// src: PC_PDB_2019 0x1424c2db0
void BSTArray<T, Allocator>::ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0) {
    T* next = static_cast<T*>(this->data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) T(aP0);
}

template void BSTArray<BSPathingStart, BSTArrayHeapAllocator>::ConstructItems<const BSPathingStart&>(
    unsigned, unsigned, const BSPathingStart&);
}   // namespace ns_BSTArray_ConstructItems_BSPathingStart

// @f4 0x1424c2e10  bscore/BSTArray.inl:166
namespace ns_BSTArray_CopyTo_BSPathingStart {
class BSPathingLocation
{
public:
    BSPathingLocation& operator=(const BSPathingLocation& arOther);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t pNavMesh;
    uint64_t pNavMeshes;
    uint64_t spCell_pPtr;
    uint64_t unk28;
};

class BSPathingStart
{
public:
    BSPathingLocation kLocation;
    uint32_t Tangent;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct const_iterator {
        const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}
        const T& operator*() const { return *pCurrent; }
        const_iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const T* pCurrent;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data) + size); }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::data)[auiIndex]; }

    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiSize);

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

// src: PC_PDB_2019 0x1424c2e10
template <>
template <>
bool BSTArray<BSPathingStart, BSTArrayHeapAllocator>::CopyTo<BSPathingStart, BSTArrayHeapAllocator>(BSTArray<BSPathingStart, BSTArrayHeapAllocator>& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= size)
    {
        uint32_t uiIndex = 0;
        for (auto& rItem : *this)
            arDestArray[uiIndex++] = rItem;
        arDestArray.SetSize(size);
        bResult = true;
    }
    else
    {
        const uint32_t uiCapacity = arDestArray.capacity;
        if (uiCapacity >= size || arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&arDestArray), uiCapacity, size, sizeof(BSPathingStart)))
        {
            uint32_t uiIndex = 0;
            const uint32_t uiDestSize = arDestArray.size;
            for (auto& rItem : *this)
            {
                if (uiIndex < uiDestSize)
                    arDestArray[uiIndex++] = rItem;
                else
                    arDestArray.Add(rItem);
            }
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace ns_BSTArray_CopyTo_BSPathingStart

// @f4 0x1424c2f60  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSPathingRequest {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool BSTScatterTableKernel_GetAt_BSPathingRequest(TableHeader* table, TableEntry* apTable, uint32_t auiHashValue, const uint32_t* aKey, void** aValue)
{
	TableEntry* found = NULL;
	if (apTable)
	{
		TableEntry* entry = &apTable[auiHashValue & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *aKey)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*aValue = found->value;
	return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSPathingRequest

// @f4 0x1424c2fd0  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_BSPathingRequest_BSTSmartPointerPathingFactoryManager {
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_QuestPathingRequest_2(uint32_t& key, IBSTCreator<BSPathingRequest>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_BSPathingRequest();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<BSPathingRequest, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > : public BSTDerivedCreator<BSPathingRequest, BSPathingRequest > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<BSPathingRequest>* creator = this;
        BSTSingletonImplicit_QInstance_BSPathingRequest()->creators.BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_QuestPathingRequest_2(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<BSPathingRequest, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<BSPathingRequest, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<BSPathingRequest, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<BSPathingRequest, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_BSPathingRequest_BSTSmartPointerPathingFactoryManager

// @f4 0x1424c3020  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_BSPathingRequest_BSTSmartPointerPathingFactoryManager {
class BSPathingRequest;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_QuestPathingRequest_2(uint32_t& key, IBSTCreator<BSPathingRequest>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_BSPathingRequest();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<BSPathingRequest, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<BSPathingRequest>* creator = this;
    BSTSingletonImplicit_QInstance_BSPathingRequest()->creators.BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_QuestPathingRequest_2(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_BSPathingRequest_BSTSmartPointerPathingFactoryManager

// @f4 0x1424c3070  bspathfinding/bstpathingfactory.h:116
namespace ns_AutoRegisterPathing_ctor_BSPathingRequest {
extern const uint8_t AutoRegisterFactory_vftable_BSPathingRequest_BSTSmartPointerPathingFactoryManager;
extern const uint8_t AutoRegisterPathing_vftable_BSPathingRequest;

struct FactoryManager {
    uint8_t field_0[0x618];
    void* registry;
};

struct FactoryInstance {
    uint64_t field_0;
    FactoryManager manager;
};

FactoryInstance* BSTSingletonImplicit_QInstance_BSPathingRequest();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
bool BSTScatterTableKernel_SetAt_QuestPathingRequest(FactoryManager* manager, void* registry, uint32_t hash, uint32_t* key,
                   Factory** owner, bool* inserted);
void BSTScatterTableBase_Rehash_BSPathingRequest_64(FactoryManager* manager);

// Registers the factory with the factory manager, retrying until the registration is accepted.
Factory* AutoRegisterPathing_ctor_BSPathingRequest(Factory* factory, uint32_t aiIdentifier)
{
    bool inserted;
    uint32_t hash;
    Factory* owner;

    owner = factory;
    uint32_t key = aiIdentifier;
    factory->vtable = &AutoRegisterFactory_vftable_BSPathingRequest_BSTSmartPointerPathingFactoryManager;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_BSPathingRequest()->manager;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_QuestPathingRequest(manager, manager->registry, bucket, &aiIdentifier, &owner, &inserted)) {
        BSTScatterTableBase_Rehash_BSPathingRequest_64(manager);
    }
    factory->vtable = &AutoRegisterPathing_vftable_BSPathingRequest;
    return factory;
}
}   // namespace ns_AutoRegisterPathing_ctor_BSPathingRequest

// @f4 0x1424c3130  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSPathingStart_BSTArrayHeapAllocator_ctor {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
void BSTArrayBase_ctor(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* BSTArray_BSPathingStart_BSTArrayHeapAllocator_ctor(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace ns_BSTArray_BSPathingStart_BSTArrayHeapAllocator_ctor

// @f4 0x1424c3290  bspathfinding/BSPathingStart.h:64
namespace ns_BSPathingStart_ctor_BSPathingRequest {
extern "C" {
    void BSPathingLocation_ctor_2(void* param1);
}

struct BSPathingStart {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t Location_pNavMesh;
    uint64_t Location_pNavMeshes;
    uint64_t Location_spCell;
    uint64_t unk_field_6;
    uint32_t Tangent;
};

BSPathingStart* BSPathingStart_ctor_BSPathingRequest(BSPathingStart* self, const BSPathingStart& arStart) {
    BSPathingLocation_ctor_2(self);
    uint32_t val = arStart.Tangent;
    self->Tangent = val;
    return self;
}
}   // namespace ns_BSPathingStart_ctor_BSPathingRequest

// @f4 0x1424c32c0  bspathfinding/BSPathingStart.h:43
namespace ns_BSPathingStart_ctor_START_TANGENT_TYPE_float {
void BSPathingLocation_ctor(void* object);

// Sets up the common part (BSPathingLocation_ctor), stores the value at +0x30 and the two low flag bits of the byte at +0x2B;
// returns the object.
char* BSPathingStart_ctor_START_TANGENT_TYPE_float(char* object, uint32_t aeType, float aTangent)
{
    BSPathingLocation_ctor(object);
    *reinterpret_cast<float*>(object + 0x30) = aTangent;
    object[0x2B] &= ~3;
    object[0x2B] |= static_cast<char>(aeType);
    return object;
}
}   // namespace ns_BSPathingStart_ctor_START_TANGENT_TYPE_float

// @f4 0x1424c3360  bscore/BSTArray.inl:155
extern void BSPathingLocation_dtor(void* elem);
extern void BSTArrayBase_dtor(void* base);
extern void BSTArrayHeapAllocator_dtor(void* alloc);

void BSTArray_BSPathingStart_BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* self)
{
    uint8_t* data = static_cast<uint8_t*>(self->data);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10);
        if (count != 0) {
            uint64_t n = count;
            do {
                BSPathingLocation_dtor(data);
                data += 0x38;
                --n;
            } while (n != 0);
        }
        self->Deallocate();
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10) = 0;
    }
    BSTArrayBase_dtor(reinterpret_cast<uint8_t*>(self) + 0x10);
    BSTArrayHeapAllocator_dtor(self);
}

// @f4 0x1424c3460  bssystem/BSTSmartPointer.h:194
namespace ns_BSTSmartPointer_operator_assign_BSPathingRequest {
// A reference-counted object; slot 0 is its deleting destructor.
struct BSPathingLockData {
    virtual void DeleteThis(uint32_t flags);
    long uiRefCount;  // 08
};

// NiPointer / BSTSmartPointer.
struct SmartPointer {
    BSPathingLockData* object;

    SmartPointer* BSTSmartPointer_operator_assign_BSPathingRequest(const SmartPointer& other);
};

// operator=: take a reference to the other pointer's object and release the old one.
SmartPointer* SmartPointer::BSTSmartPointer_operator_assign_BSPathingRequest(const SmartPointer& aRhs)
{
    BSPathingLockData* newObject = aRhs.object;
    BSPathingLockData* oldObject = object;
    if (newObject != oldObject)
    {
        if (newObject != NULL)
        {
            _InterlockedIncrement(&newObject->uiRefCount);
        }
        object = newObject;
        if (oldObject != NULL && _InterlockedDecrement(&oldObject->uiRefCount) == 0)
        {
            oldObject->DeleteThis(1);
        }
    }
    return this;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BSPathingRequest

// @f4 0x1424c34a0  bspathfinding/BSPathingActorAttributes.h:124
struct SharedRefCount {
    virtual void unk00(int flags);

    long refCount;
};

struct ValueRecord {
    uint32_t x;
    uint32_t y;
    uint32_t z;
    uint32_t unk0C;
    uint32_t unk10_pad;
    uint32_t unk14;
    uint32_t unk18;
    uint8_t flag;
};

ValueRecord* BSPathingActorAttributes_operator_assign(ValueRecord* dest, ValueRecord* src)
{
    dest->x = src->x;
    dest->y = src->y;
    dest->z = src->z;

    SharedRefCount* incoming = *(SharedRefCount**)&src->unk10_pad;
    SharedRefCount* current = *(SharedRefCount**)&dest->unk10_pad;
    if (incoming != current) {
        if (incoming != 0) {
            _InterlockedIncrement(&incoming->refCount);
        }
        *(SharedRefCount**)&dest->unk10_pad = incoming;
        if (current != 0) {
            if (_InterlockedDecrement(&current->refCount) == 0) {
                current->unk00(1);
            }
        }
    }

    dest->unk18 = src->unk18;
    dest->flag = src->flag;
    return dest;
}

// @f4 0x1424c3510  bspathfinding/BSPathingRestrictions.h:50
namespace ns_BSPathingRestrictions_operator_assign {
extern "C" void BSTArrayRefCounted_BSPathingAvoidNode_BSTArrayHeapAllocator_DecRefCount(void* ptr);

struct RefCounted {
    uint8_t unk00[0x18];
    volatile long refCount;
};

struct Cls {
    void* ptr;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
};

extern "C" Cls* BSPathingRestrictions_operator_assign(Cls* self, Cls* arRestrictions)
{
    RefCounted* rax = static_cast<RefCounted*>(arRestrictions->ptr);
    void* rcx = self->ptr;
    if (rcx != rax) {
        if (rax != nullptr) {
            _InterlockedIncrement(&rax->refCount);
        }
        self->ptr = rax;
        if (rcx != nullptr) {
            BSTArrayRefCounted_BSPathingAvoidNode_BSTArrayHeapAllocator_DecRefCount(rcx);
        }
    }
    self->unk08 = arRestrictions->unk08;
    self->unk0c = arRestrictions->unk0c;
    self->unk10 = arRestrictions->unk10;
    self->unk14 = arRestrictions->unk14;
    return self;
}
}   // namespace ns_BSPathingRestrictions_operator_assign

// @f4 0x1424c3590  bspathfinding/BSPathingStart.h:69
extern "C" {
    void BSPathingLocation_operator_assign(void* param1);
}

struct TargetObject {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint32_t unk_field_0x30;
};

TargetObject* BSPathingStart_operator_assign(TargetObject* self, TargetObject* source) {
    BSPathingLocation_operator_assign(self);
    uint32_t val = source->unk_field_0x30;
    self->unk_field_0x30 = val;
    return self;
}

// @f4 0x1424c3620
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BSPathingRequest_BSTSmartPointerPathingFactoryManager {

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BSPathingRequest, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSPathingRequest>* AutoRegisterCreator_BSPathingRequest_ScalarDeletingDestructor(IBSTCreator<BSPathingRequest>* creator, uint32_t flags)
{
    creator->IBSTCreator<BSPathingRequest>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BSPathingRequest_BSTSmartPointerPathingFactoryManager

// @f4 0x1424c3670
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSPathingRequest_BSTSmartPointerPathingFactoryManager {

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}


// Interface for objects that create instances of T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
    virtual T* Create() const = 0;
};

// Factory registered for pathing requests.
class PathingRequestFactory : public IBSTCreator<BSPathingRequest>
{
public:
    virtual BSPathingRequest* Create() const;

    PathingRequestFactory* AutoRegisterFactory_scalar_deleting_dtor_BSPathingRequest_BSTSmartPointerPathingFactoryManager(uint32_t flags);
};

// Deleting destructor: destroys the factory and frees it when asked to.
PathingRequestFactory* PathingRequestFactory::AutoRegisterFactory_scalar_deleting_dtor_BSPathingRequest_BSTSmartPointerPathingFactoryManager(uint32_t flags)
{
    this->PathingRequestFactory::~PathingRequestFactory();
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSPathingRequest_BSTSmartPointerPathingFactoryManager

// @f4 0x1424c36c0
namespace ns_AutoRegisterPathing_scalar_deleting_dtor_BSPathingRequest {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<BSPathingRequest>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterPathing_scalar_deleting_dtor_BSPathingRequest(unsigned int flags);
};

template <>
void* IBSTCreator<BSPathingRequest>::AutoRegisterPathing_scalar_deleting_dtor_BSPathingRequest(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterPathing_scalar_deleting_dtor_BSPathingRequest

// @f4 0x1424c3710

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<BSPathingRequest, BSPathingRequest>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSPathingRequest>* BSTDerivedCreator_BSPathingRequest_ScalarDeletingDestructor(IBSTCreator<BSPathingRequest>* creator, uint32_t flags)
{
    creator->IBSTCreator<BSPathingRequest>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}

// @f4 0x1424c3760
namespace ns_BSPathingRequest_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSPathingRequest_dtor(void*, int);

void* BSPathingRequest_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSPathingRequest_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSPathingRequest_scalar_deleting_dtor

// @f4 0x1424c37c0
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void IPathBuilderTracker_dtor(void*, int);

void* IPathBuilderTracker_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    IPathBuilderTracker_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}

// @f4 0x1424c3820
namespace ns_NullPathBuilderTracker_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NullPathBuilderTracker_dtor(void*, int);

void* NullPathBuilderTracker_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    NullPathBuilderTracker_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_NullPathBuilderTracker_scalar_deleting_dtor

// @f4 0x1424c3880  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSPathingStart_BSTArrayHeapAllocator_Add_BSPathingRequest {
extern void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
extern void* BSTArrayBase_IAllocatorFunctor_vftable;

extern uint32_t BSTArrayBase_AddUninitialized(void* pBase, void* pFunctor, uint32_t uiAlloc, uint32_t uiElemSize);
extern void BSPathingLocation_ctor_2(void* pDst, const void* pSrc);

struct BSTArrayAllocatorFunctor {
    void* vftable;
    void* m_pArray;
};

struct BSPathingStart {
    uint8_t m_o0[0x30];
    uint32_t Tangent;
    uint8_t m_o34[0x4];
};

struct Array {
    void* m_o0;
    uint32_t m_o8;
    uint8_t m_oC[0x4];
    uint8_t m_o10[0x8];
};

uint32_t BSTArray_BSPathingStart_BSTArrayHeapAllocator_Add_BSPathingRequest(Array* pThis, const BSPathingStart* aValue) {
    BSTArrayAllocatorFunctor functor;
    functor.vftable = &BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.m_pArray = pThis;

    uint32_t idx = BSTArrayBase_AddUninitialized(&pThis->m_o10, &functor, pThis->m_o8, 0x38);
    functor.vftable = &BSTArrayBase_IAllocatorFunctor_vftable;

    if (idx != 0xFFFFFFFFu) {
        BSPathingStart* pElem = reinterpret_cast<BSPathingStart*>(
            reinterpret_cast<uint8_t*>(pThis->m_o0) + static_cast<size_t>(idx) * 0x38);
        if (pElem != nullptr) {
            BSPathingLocation_ctor_2(pElem, aValue);
            pElem->Tangent = aValue->Tangent;
        }
    }

    return idx;
}
}   // namespace ns_BSTArray_BSPathingStart_BSTArrayHeapAllocator_Add_BSPathingRequest

// @f4 0x1424c3920  bscore/BSTArray.inl:616
namespace ns_BSTArray_BSPathingStart_BSTArrayHeapAllocator_Add_BSPathingRequest_2 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

class Unknown_NavmeshInfo;
class Unknown_Navmeshes;
class Unknown_Cell;

// A point on the navmesh.  src: PC_PDB_2019 BSPathingLocation, f4decomp_symbols.json (constructor)
class BSPathingLocation {
public:
    BSPathingLocation() throw();

    void SetClientData(uint8_t value) { uiClientData = (uiClientData & 0xfc) | value; }

    float x;
    float y;
    float z;
    const Unknown_NavmeshInfo* pNavMesh;
    const Unknown_Navmeshes* pNavMeshes;
    Unknown_Cell* spCell;
    uint16_t usTriangle;
    uint8_t uiFlags;
    uint8_t uiClientData;
};

// The start of a path: a location and a tangent.  src: PC_PDB_2019 BSPathingStart
class Unknown_Start {
public:
    Unknown_Start()
    {
        tangent = FLT_MAX;
        location.SetClientData(0);
    }

    BSPathingLocation location;
    float tangent;
};

// A BSTArray of path starts on the heap allocator.
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    // Adds a default-constructed start and returns its index.
    // src: PC_PDB_2019 0x1424c3920 (BSTArray<BSPathingStart,BSTArrayHeapAllocator>::Add)
    uint32_t BSTArray_BSPathingStart_BSTArrayHeapAllocator_Add_BSPathingRequest_2();
};

uint32_t Unknown_Array::BSTArray_BSPathingStart_BSTArrayHeapAllocator_Add_BSPathingRequest_2()
{
    Unknown_Functor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.allocator = this;
    uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(Unknown_Start));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != 0xffffffff) {
        new (static_cast<Unknown_Start*>(data) + index) Unknown_Start();
    }
    return index;
}
}   // namespace ns_BSTArray_BSPathingStart_BSTArrayHeapAllocator_Add_BSPathingRequest_2

// @f4 0x1424c39b0  bscore/BSTArray.inl:731
namespace ns_BSTArray_BSPathingStart_BSTArrayHeapAllocator_AddUninitialized {
struct BSPathingStart;  // BSPathingStart

// BSTArray<BSPathingStart, BSTArrayHeapAllocator>
struct BSPathingStartArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSPathingStartArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 56  /* sizeof(BSPathingStart) */);
}
}   // namespace ns_BSTArray_BSPathingStart_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x1424c39f0  bscore/BSTArray.inl:1313
namespace ns_BSTArray_BSPathingStart_BSTArrayHeapAllocator_ConstructDefaultItems {
// An element of the start array occupies 0x38 bytes; only the fields written here need names.
struct BSPathingStartStub {
    char reserved0[0x2b];
    unsigned char flags;
    char reserved1[4];
    float distance;
    char reserved2[4];
};

// Default constructor of BSPathingLocation; bound to its address in the shared symbol map.
void BSPathingLocation_ctor(BSPathingStartStub* item);

struct PathArrayView {
    BSPathingStartStub* data;
};

void BSTArray_BSPathingStart_BSTArrayHeapAllocator_ConstructDefaultItems(PathArrayView* array, unsigned int aiStartIndex, unsigned int aiCount) {
    BSPathingStartStub* item = array->data + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i) {
        if (item) {
            BSPathingLocation_ctor(item);
            float* distance = &item->distance;
            unsigned char* flags = &item->flags;
            *distance = FLT_MAX;
            *flags = static_cast<unsigned char>(*flags & 0xfc);
        }
        ++item;
    }
}
}   // namespace ns_BSTArray_BSPathingStart_BSTArrayHeapAllocator_ConstructDefaultItems

// @f4 0x1424c3a40  bssystem/bstcreatefactory.h:79
class BSFixedString;
class FactoryManager;

FactoryManager* BSTSingletonImplicit_QInstance_IMovementParameters();
FactoryCreator* BSTFactoryManager_GetFactory_IMovementParameters(FactoryManager* manager, const BSFixedString& name);

// src: reasoned name (singleton creator table lookup by name, then the creator's Create slot)
void* CreateByName(const BSFixedString& name)
{
    void* result = 0;
    FactoryCreator* creator = BSTFactoryManager_GetFactory_IMovementParameters(BSTSingletonImplicit_QInstance_IMovementParameters(), name);
    if (creator)
        result = creator->Create();
    return result;
}

// @f4 0x1424c3a80  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_BSPathingRequest_BSPathingRequest_Create {

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed



void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
BSPathingRequest* BSPathingRequest_ctor(void* memory);  // BSPathingRequest's constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<BSPathingRequest, BSPathingRequest>'s vtable, shared by the factory classes built on it). Makes a new BSPathingRequest on the
// engine heap for this creator.
BSPathingRequest* Create(BSTDerivedCreator<BSPathingRequest, BSPathingRequest>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x140, 0, false);
    if (memory) {
        return BSPathingRequest_ctor(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_BSPathingRequest_BSPathingRequest_Create

// @f4 0x1424c3ad0  bssystem/bstcreatefactory.h:111
#pragma push_macro("BSPathingRequest_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSPathingRequest_DESTRUCTOR_DECLARED
#define BSPathingRequest_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_BSPathingRequest_BSPathingRequest_Destroy(void*, BSPathingRequest* product)
{
    delete product;
}
#pragma pop_macro("BSPathingRequest_DESTRUCTOR_DECLARED")

// @f4 0x1424c3af0  bscore/bsthashmap.h:211
namespace ns_BSTHashMapBase_GetAt_IMovementParameters {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_GetAtImpl_IMovementParameters(void*);

void BSTHashMapBase_GetAt_IMovementParameters(Object* apArg1)
{
    BSTScatterTableBase_GetAtImpl_IMovementParameters(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_GetAt_IMovementParameters

// @f4 0x1424c3b00  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSPathingRequest_2 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t m_next;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_BSPathingRequest_2(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BSPathingRequest_2(TableEntry* apTable, uint32_t aHashValue, const uint32_t& aKey) const {
    TableEntry* res = 0;
    if (apTable) {
        TableEntry* entry = &apTable[aHashValue & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = aKey;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSPathingRequest_2

// @f4 0x1424c3b60  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_IMovementParameters {
struct HashEntry
{
    uint32_t key;                     // 0x00
    uint32_t pad04;
    uint64_t value;                   // 0x08
    HashEntry* next;        // 0x10
};

struct HashTable
{
    uint32_t pad00;
    uint32_t capacity;                // 0x04
    char pad08[0x8];
    HashEntry* sentinel;    // 0x10
    char pad18[0x600];
    HashEntry* entries;     // 0x618
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

static inline HashEntry* Find(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key)
{
    HashEntry* result = 0;
    if (entries)
    {
        HashEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == *key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}

bool BSTScatterTableBase_GetAtImpl_IMovementParameters(HashTable* table, const uint32_t* aKey, uint64_t* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    HashEntry* entry = Find(table, table->entries, hash, aKey);
    bool found = entry ? true : false;
    if (found)
        *aValue = entry->value;
    return found;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_IMovementParameters

// @f4 0x1424c3c10  bssystem/bstfactory.h:124
namespace ns_BSTFactoryManager_GetFactory_IMovementParameters {
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

struct ScatterEntry { uint32_t key; void* value; ScatterEntry* next; };

struct ScatterTable {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry* sentinel;
    uint8_t pad18[0x600];
    ScatterEntry* entries;

    __forceinline ScatterEntry* find(const uint32_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_2(&hash, key, 0);
        ScatterEntry* result = 0;
        if (entries) {
            ScatterEntry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner {
    uint8_t pad0[0x8];
    ScatterTable table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue(Owner* self, const uint32_t& arName)
{
    void* value = 0;
    ScatterEntry* e = self->table.find(arName);
    if (e)
        value = e->value;
    return value;
}
}   // namespace ns_BSTFactoryManager_GetFactory_IMovementParameters

// @f4 0x1424c3cf0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_BSPathingAvoidNode_BSTArrayHeapAllocator_MoveItems {
struct BSPathingAvoidNode;  // BSPathingAvoidNode

// BSTArray<BSPathingAvoidNode, BSTArrayHeapAllocator>
struct BSPathingAvoidNodeArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSPathingAvoidNodeArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 36  /* sizeof(BSPathingAvoidNode) */);
}
}   // namespace ns_BSTArray_BSPathingAvoidNode_BSTArrayHeapAllocator_MoveItems

// @f4 0x1424c3d40  bscore/bstsingleton.h:412
namespace ns_BSTSingletonImplicit_NullPathBuilderTracker_QInstance {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

extern int BSTSingletonImplicit_NullPathBuilderTracker_QInstance_initBarrier;
extern uint32_t BSTSingletonImplicit_NullPathBuilderTracker_QInstance_local_static_guard;
extern StaticObject BSTSingletonImplicit_NullPathBuilderTracker_QInstance_instance;
extern char NullPathBuilderTracker_vftable;
extern void atexit_BSTSingletonImplicit_instance_NullPathBuilderTracker();

void atexit_atonexit(void (*function)());

static inline int BeginInit(int* flag)
{
    int state = *flag;
    if (state != 2) {
        state = _InterlockedCompareExchange(reinterpret_cast<long*>(flag), 1, 0);
        if (state == 1) {
            unsigned int tries = 0;
            do {
                unsigned long delay;
                if (tries < 10000) {
                    ++tries;
                    delay = 0;
                } else {
                    delay = 1;
                }
                Sleep(delay);
                state = *flag;
            } while (state == 1);
        }
    }
    return state;
}

// Returns a lazily constructed static object, guarded by a spin-wait initialisation flag.
StaticObject* BSTSingletonImplicit_NullPathBuilderTracker_QInstance()
{
    int state = BeginInit(&BSTSingletonImplicit_NullPathBuilderTracker_QInstance_initBarrier);
    if ((BSTSingletonImplicit_NullPathBuilderTracker_QInstance_local_static_guard & 1) == 0) {
        BSTSingletonImplicit_NullPathBuilderTracker_QInstance_local_static_guard |= 1;
        BSTSingletonImplicit_NullPathBuilderTracker_QInstance_instance.vtable = &NullPathBuilderTracker_vftable;
        atexit_atonexit(atexit_BSTSingletonImplicit_instance_NullPathBuilderTracker);
    }
    if (state == 0) {
        _mm_mfence();
        BSTSingletonImplicit_NullPathBuilderTracker_QInstance_initBarrier = 2;
    }
    return &BSTSingletonImplicit_NullPathBuilderTracker_QInstance_instance;
}
}   // namespace ns_BSTSingletonImplicit_NullPathBuilderTracker_QInstance

// @f4 0x1424c3e00  bspathfinding/bstpathingfactory.h:42
namespace ns_BSTPathingFactoryManager_Read_IMovementParameters {
struct IMovementParameters {
    void (**vtbl)(void);
    volatile long refCount;

    __forceinline void Read(BSStream* stream) {
        ((void (*)(IMovementParameters*, BSStream*))vtbl[8])(this, stream);
    }
    __forceinline void Delete() {
        ((void (*)(IMovementParameters*, int32_t))vtbl[0])(this, 1);
    }
};

struct Creator {
    void (**vtbl)(void);
    __forceinline IMovementParameters* Create() {
        return ((IMovementParameters* (*)(Creator*))vtbl[1])(this);
    }
};

struct FactoryEntry {
    uint32_t key;
    uint32_t unk04;
    Creator* creator;
    FactoryEntry* next;
};

struct FactoryManager {
    uint8_t unk00[0x0c];
    uint32_t capacity;
    uint8_t unk10[0x08];
    FactoryEntry* sentinel;
    uint8_t unk20[0x600];
    FactoryEntry* entries;

    __forceinline FactoryEntry* Find(uint32_t key, uint32_t hash) {
        FactoryEntry* found = 0;
        if (entries != 0) {
            FactoryEntry* e = &entries[hash & (capacity - 1)];
            if (e != 0 && e->next != 0) {
                do {
                    if (e->key == key) {
                        found = e;
                        break;
                    }
                    e = e->next;
                } while (e != 0 && e != sentinel);
            }
        }
        return found;
    }
};

struct SmartPtr {
    IMovementParameters* ptr;

    __forceinline void Assign(IMovementParameters* p) {
        IMovementParameters* old = ptr;
        if (p != old) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old) {
                if (_InterlockedDecrement(&old->refCount) == 0) {
                    old->Delete();
                }
            }
        }
    }

    __forceinline void Clear() {
        if (ptr != 0) {
            IMovementParameters* old = ptr;
            ptr = 0;
            if (old && (_InterlockedExchangeAdd(&old->refCount, -1) - 1) == 0) {
                old->Delete();
            }
        }
    }
};

extern "C" {
FactoryManager& BSTSingletonImplicit_QInstance_IMovementParameters();
void BSCRC32_GenerateCRC_2(uint32_t& outCrc, uint32_t val, uint32_t seed);
}

// src: PC_PDB_2019 0x1424c3e00
bool LocalRead(BSStream* stream, SmartPtr& aspRetObject) {
    uint32_t typeId;
    stream->ReadU32(typeId);
    if (typeId != 0) {
        IMovementParameters* created = 0;
        FactoryManager& mgr = BSTSingletonImplicit_QInstance_IMovementParameters();
        uint32_t crc;
        BSCRC32_GenerateCRC_2(crc, typeId, 0);
        FactoryEntry* e = mgr.Find(typeId, crc);
        if (e != 0 && e->creator != 0) {
            created = e->creator->Create();
        }
        aspRetObject.Assign(created);
        aspRetObject.ptr->Read(stream);
    } else {
        aspRetObject.Clear();
    }
    return true;
}
}   // namespace ns_BSTPathingFactoryManager_Read_IMovementParameters

// @f4 0x1424c3f20  bscore/BSTArray.inl:1040
void BSTArray_BSPathingAvoidNode_BSTArrayHeapAllocator_Remove(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 36);
        array->elements.size -= count;
    }
}

// @f4 0x1424c3f80  bscore/BSTArray.inl:1076
namespace ns_BSTArray_BSPathingAvoidNode_BSTArrayHeapAllocator_RemoveAt {
struct Node {
    uint32_t a; // +0x0
    uint32_t b; // +0x4
    uint32_t c; // +0x8
    uint32_t d; // +0xc
    uint32_t e; // +0x10
    uint32_t f; // +0x14
    uint32_t g; // +0x18
    uint32_t h; // +0x1c
    uint32_t i; // +0x20
};

struct VoltIter {
    __int64 volatile ptr; // +0x0
};

struct Iter {
    Node* ptr; // +0x0
    Iter(Node* p) : ptr(p) {}
};

class NodeArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Iter BSTArray_BSPathingAvoidNode_BSTArrayHeapAllocator_RemoveAt(const VoltIter& it);
};

Iter NodeArray::BSTArray_BSPathingAvoidNode_BSTArrayHeapAllocator_RemoveAt(const VoltIter& aWhere)
{
    uint32_t index = (uint32_t)(((__int64)aWhere.ptr - (__int64)data) / (__int64)sizeof(Node));
    if (size == 1) {
        if (data) size = 0;
    } else {
        MoveItems(data, index, index + 1, size - index - 1, sizeof(Node));
        --size;
    }
    return Iter(size == 0 ? 0 : (Node*)data + index);
}
}   // namespace ns_BSTArray_BSPathingAvoidNode_BSTArrayHeapAllocator_RemoveAt

// @f4 0x1424c4040  bscore/BSTArray.inl:1121
struct Item {
    uint8_t unk00[0x24];
};

struct Arr {
    Item* data;
    uint32_t capacity;
    uint32_t unk0C;
    BSTArrayBase base;
};

Item** BSTArray_BSPathingAvoidNode_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator(Arr* arr, Item** out, Item** pos) {
    uint32_t size = arr->base.size;
    intptr_t idx = *pos - arr->data;
    uint32_t moveCount = 1;
    if (size - (uint32_t)idx - 1 < moveCount) {
        moveCount = size - (uint32_t)idx - 1;
    }
    arr->base.MoveItems(arr->data, (uint32_t)idx, size - moveCount, moveCount, sizeof(Item));
    arr->base.size--;
    if (arr->base.size == 0) {
        *out = 0;
    } else {
        *out = &arr->data[(uint32_t)idx];
    }
    return out;
}

// @f4 0x1424c40f0  bscore/BSTArray.inl:1146
namespace ns_BSTArray_BSPathingAvoidNode_BSTArrayHeapAllocator_RemoveFast_uint {
struct Record;
struct RecordArray
{
    Record* entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;
};

int BSTArrayBase_MoveItems(uint32_t* count, Record* buffer, uint32_t destinationIndex,
                    uint32_t sourceIndex, uint32_t moveCount, uint32_t elementSize);

void BSTArray_BSPathingAvoidNode_BSTArrayHeapAllocator_RemoveFast_uint(RecordArray* array, uint32_t aiIndex, uint32_t aiHowMany)
{
    const uint32_t count = array->count;
    const uint32_t trailing = count - aiIndex - aiHowMany;
    const uint32_t moveCount = trailing < aiHowMany ? trailing : aiHowMany;
    BSTArrayBase_MoveItems(&array->count, array->entries, aiIndex, count - moveCount, moveCount, 36);
    array->count -= aiHowMany;
}
}   // namespace ns_BSTArray_BSPathingAvoidNode_BSTArrayHeapAllocator_RemoveFast_uint

// @f4 0x1424c4150  bscore/BSTArray.inl:451
namespace ns_BSTArray_BSPathingStart_BSTArrayHeapAllocator_SetAllocSize {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_BSPathingStart_BSTArrayHeapAllocator_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_BSPathingStart_BSTArrayHeapAllocator_SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 56);
}
}   // namespace ns_BSTArray_BSPathingStart_BSTArrayHeapAllocator_SetAllocSize

// @f4 0x1424c41d0  bscore/BSTArray.inl:380
namespace ns_BSTArray_BSPathingStart_BSTArrayHeapAllocator_SetSize {
// A place on the navmesh: 48 bytes with an out-of-line destructor (size and destructor from the PDB
// class facts). Its fields are left opaque here because their types are not in the shared headers.
// src: PC_PDB_2019 0x1424891c0
class BSPathingLocation {
public:
	~BSPathingLocation();

private:
	unsigned char pData[0x30];
};

// One start point of a path request: 56 bytes, a location at offset 0 followed by 8 more bytes (the
// element stride shows 56 bytes and that the location's destructor runs when an element is destroyed;
// what the last 8 bytes hold, and the member names, are inferred).
class BSPathingStart {
public:
	BSPathingLocation kLocation;
	unsigned char unknownTail[8];
};

// The heap allocator's grow functions (BSTArrayHeapAllocator::Allocate and ::Reallocate); the shared
// header does not declare them yet, so they are called as free functions taking the allocator.
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* apAllocator, uint32_t auiCount, uint32_t auiItemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* apAllocator, uint32_t auiMinCount, uint32_t auiFrontCount,
	uint32_t auiShiftCount, uint32_t auiBackCount, uint32_t auiItemSize);

// A growable array: the allocator at offset 0, the shared element count after it.
// src: PC_PDB_2019 0x1424c41d0
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
	bool SetSize(uint32_t aiNewSize);

private:
	void ConstructDefaultItems(uint32_t aiStartIndex, uint32_t aiCount);

	// DestructItems(aiStartIndex, aiCount): runs the destructor of aiCount elements from aiStartIndex.
	// Its code is shared with an identical copy whose name is bound elsewhere, so it is called by
	// its placeholder name.
	void DestructItems(uint32_t aiStartIndex, uint32_t aiCount);
};

typedef BSTArray<BSPathingStart, BSTArrayHeapAllocator> BSPathingStartArray;

// Resizes the array to aiNewSize elements: growing allocates or reallocates the block and
// default-constructs the new elements, shrinking destroys the extra ones. Returns false
// only when the block could not grow.
// src: PC_PDB_2019 0x1424c41d0
template <>
bool BSPathingStartArray::SetSize(uint32_t aiNewSize)
{
	bool bResult = true;
	if (aiNewSize == 0) {
		BSPathingStart* pItems = static_cast<BSPathingStart*>(data);
		if (pItems) {
			const uint32_t uiCount = size;
			for (uint32_t i = 0; i < uiCount; ++i) {
				pItems[i].~BSPathingStart();
			}
			size = 0;
		}
	} else if (aiNewSize == size) {
		bResult = true;
	} else if (aiNewSize > capacity) {
		if (capacity == 0) {
			bResult = BSTArrayHeapAllocator_Allocate(this, aiNewSize, sizeof(BSPathingStart));
		} else {
			bResult = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, sizeof(BSPathingStart));
		}
		if (bResult) {
			ConstructDefaultItems(size, aiNewSize - size);
		}
	} else if (aiNewSize < size) {
		DestructItems(aiNewSize, size - aiNewSize);
	} else {
		ConstructDefaultItems(size, aiNewSize - size);
	}
	if (bResult) {
		size = aiNewSize;
	}
	return bResult;
}
}   // namespace ns_BSTArray_BSPathingStart_BSTArrayHeapAllocator_SetSize

// @f4 0x1424c42c0  bspathfinding/bstpathingfactory.h:67
class Listener;

class Source {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual uint32_t GetID();
    virtual void Attach(Listener* listener);
};

class Listener {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void SetID(uint32_t id);

    bool BSTPathingFactoryManager_Write_IMovementParameters(Source** source);
};

// Binds to the source (or clears the id).
bool Listener::BSTPathingFactoryManager_Write_IMovementParameters(Source** source) {
    if (*source) {
        uint32_t id = (*source)->GetID();
        SetID(id);
        (*source)->Attach(this);
    } else {
        SetID(0);
    }
    return true;
}

// @f4 0x142b38ff0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BSPathingRequest {
extern float DEG_1_BSPathingRequest;
extern float real_41700000;
extern float DEG_15_BSPathingRequest;

void init_DEG_15_BSPathingRequest()
{
	DEG_15_BSPathingRequest = real_41700000 * DEG_1_BSPathingRequest;
}
}   // namespace ns_init_DEG_15_BSPathingRequest

// @f4 0x142b39010  bscore/bscoremath.h:44
extern float DEG_TO_RAD_BSPathingRequest;
extern float DEG_1_BSPathingRequest;

void init_DEG_1_BSPathingRequest()
{
    DEG_1_BSPathingRequest = DEG_TO_RAD_BSPathingRequest;
}

// @f4 0x142b39030  bspathfinding/BSPathingRequest.cpp:38
namespace ns_init_autoRegisterBSPathingRequest {
extern int icrc_BSPathingRequest;
extern unsigned char autoRegisterBSPathingRequest[];
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);
void AutoRegisterPathing_ctor_BSPathingRequest(void*, int);
void atexit_atonexit(void (*)());
void atexit_autoRegisterBSPathingRequest();

void init_autoRegisterBSPathingRequest()
{
    if (icrc_BSPathingRequest == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&icrc_BSPathingRequest, "BSPathingRequest", BSCRC32::FORCE_CASE_NONE, 0);
    }
    AutoRegisterPathing_ctor_BSPathingRequest(autoRegisterBSPathingRequest, icrc_BSPathingRequest);
    atexit_atonexit(atexit_autoRegisterBSPathingRequest);
}
}   // namespace ns_init_autoRegisterBSPathingRequest

// @f4 0x142b39080  bspathfinding/MovementDefines.h:247
extern float DEG_15_BSPathingRequest;
extern float fMaxAngleToConsiderForwardC_BSPathingRequest;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BSPathingRequest()
{
    fMaxAngleToConsiderForwardC_BSPathingRequest = DEG_15_BSPathingRequest;
}

// @f4 0x142b390a0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_BSPathingRequest {
extern float DEG_1_BSPathingRequest;
extern float fSmallAngleS_BSPathingRequest;

void init_Movement_Constants_fSmallAngleS_BSPathingRequest()
{
    fSmallAngleS_BSPathingRequest = DEG_1_BSPathingRequest;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BSPathingRequest

// @f4 0x142b390c0  bspathfinding/MovementDefines.h:208
extern float DEG_1_BSPathingRequest;
extern float fSmallAngleSpeedS_BSPathingRequest;

void init_Movement_Constants_fSmallAngleSpeedS_BSPathingRequest()
{
    fSmallAngleSpeedS_BSPathingRequest = DEG_1_BSPathingRequest;
}

// @f4 0x142c021a0
namespace ns_atexit_autoRegisterBSPathingRequest {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_BSPathingRequest_vftable;
extern void* autoRegisterBSPathingRequest;

void atexit_autoRegisterBSPathingRequest()
{
    autoRegisterBSPathingRequest = &IBSTCreator_BSPathingRequest_vftable;
}
}   // namespace ns_atexit_autoRegisterBSPathingRequest

// @f4 0x142c021b0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSTSingletonImplicit_NullPathBuilderTracker_QInstance_instance;
void NullPathBuilderTracker_dtor(void *object);

void atexit_BSTSingletonImplicit_instance_NullPathBuilderTracker() { NullPathBuilderTracker_dtor(&BSTSingletonImplicit_NullPathBuilderTracker_QInstance_instance); }
