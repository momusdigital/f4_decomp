// src/f4staging/f4blk_140790000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSPathingLocation.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x1407932e0
namespace f4m_1407932e0 {
class BSPathingStreamWrite {
public:
    virtual ~BSPathingStreamWrite();
    virtual void WriteFloat(float) = 0;
    virtual void WriteDouble(double) = 0;
    virtual void WriteInt(int) = 0;
    virtual void WriteUInt(unsigned int) = 0;
    virtual void WriteShort(short) = 0;
    virtual void WriteUShort(unsigned short) = 0;
    virtual void WriteChar(char) = 0;
    virtual void WriteByte(unsigned char) = 0;
    virtual void WriteString(const char *) = 0;
    virtual void WriteBool(bool) = 0;
    virtual void WriteNumericID(unsigned int) = 0;
};

class TESForm {
public:
    virtual ~TESForm();
    void *sourceFiles;
    unsigned int formFlags;
    unsigned int formID;
    unsigned short inGameFormFlags;
    unsigned char formType;
    unsigned int GetFormID() const { return formID; }
};
class TESIdleForm : public TESForm {};
extern unsigned DAT_1438cce04;
template <int Bits, int Age> class BSUntypedPointerHandle {
public:
  unsigned uiHandle;
  BSUntypedPointerHandle() : uiHandle(DAT_1438cce04) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &other)
      : uiHandle(other.uiHandle) {}
};
template <class T, class H = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : public H {};

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long uiRefCount;
  void IncRefCount() throw() { _InterlockedIncrement(&uiRefCount); }
  void DecRefCount() throw() {
    if (!(_InterlockedDecrement(&uiRefCount) & 0x3ff))
      DeleteThis();
  }
};
template <class T> class NiPointer {
public:
  T *pObject;
  NiPointer() : pObject(0) {}
  ~NiPointer() throw() {
    if (pObject)
      pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) throw() {
    T *pold = pObject;
    if (pold != apObject) {
      if (apObject)
        apObject->IncRefCount();
      pObject = apObject;
      if (pold)
        pold->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return pObject; }
  T *operator->() const { return pObject; }
};

template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
class HandleManager
    : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5>> {};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry
    DAT_1438cd030[];
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(const BSPointerHandle<T> &aHandle,
                              NiPointer<T> &spSmartPointerOut) throw();
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const BSPointerHandle<T> &aHandle,
    NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned int iBits = aHandle.uiHandle;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry =
        DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (static_cast<unsigned int>(spSmartPointerOut.pObject->uiRefCount) >>
         11) != iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.pObject != 0;
}

class TESObjectREFR : public TESForm, public BSHandleRefObject {};

enum DEFAULT_OBJECT {};

template <class T> static inline void WriteForm(BSPathingStreamWrite &arStream, const T *const &apForm) {
    bool bHasForm = apForm != 0;
    arStream.WriteBool(bHasForm);
    if (bHasForm)
        arStream.WriteNumericID(apForm->GetFormID());
}

class PathingRequestFly {
public:
    virtual ~PathingRequestFly();
    virtual void Write(BSPathingStreamWrite &arStream) const;
    char flyData[0x158];
};

class PathingRequestFlyAction : public PathingRequestFly {
public:
    virtual void Write(BSPathingStreamWrite &arStream) const;
    DEFAULT_OBJECT eActionType;
    BSPointerHandle<TESObjectREFR> hTarget;
    NiPoint3 TargetLocation;
    const TESIdleForm *pFormEntry;
    const TESIdleForm *pFormAction;
    const TESIdleForm *pFormActionFailed;
    bool bDisableCollisionChecks;
    unsigned int uiTargetCollisionGroup;
};

// src: PC_PDB_2019 0x1407932e0
void PathingRequestFlyAction::Write(BSPathingStreamWrite &arStream) const {
    PathingRequestFly::Write(arStream);
    arStream.WriteUInt(eActionType);
    NiPointer<TESObjectREFR> sptarget;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hTarget, sptarget);
    WriteForm<TESObjectREFR>(arStream, sptarget);
    arStream.WriteFloat(TargetLocation.x);
    arStream.WriteFloat(TargetLocation.y);
    arStream.WriteFloat(TargetLocation.z);
    WriteForm(arStream, pFormEntry);
    WriteForm(arStream, pFormAction);
    WriteForm(arStream, pFormActionFailed);
    arStream.WriteBool(bDisableCollisionChecks);
    arStream.WriteUInt(uiTargetCollisionGroup);
}
}   // namespace f4m_1407932e0

// @f4 0x140793ca0
namespace f4m_140793ca0 {
class NiPoint3 {
public:
    float x,y,z;
    NiPoint3() {}
    NiPoint3(const NiPoint3& point) : x(point.x), y(point.y), z(point.z) {}
};
struct NiPoint2 { float x,y; };
template<class T> struct RequestPointer { T* pObject; };
void FUN_141b10fd0(BSTArrayHeapAllocator*);
void FUN_141b10d00(BSTArrayBase*);
template<class T> class RequestArray {
public:
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    RequestArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }
};
struct BSPathingStart { BSPathingLocation Location; float Tangent; };
struct BSPathingGoal {
    NiPoint3 TargetPoint;
    float fTargetAngleTolerance;
    BSPathingLocation Location;
    float fZDelta, fGoalRadius, fNormalizedSpeedAtGoal;
};
class BSPathingAvoidNodeArray;
struct BSPathingSearchAreaRestrictions { NiPoint3 Center; float fRadius; };
struct BSPathingRestrictions { RequestPointer<BSPathingAvoidNodeArray> spAvoidNodeArray; BSPathingSearchAreaRestrictions AreaRestrictions; };
struct BSPathingSearchParameters { float fPreferredCostFactor, fTangentSmoothingFactor; unsigned short uiRetryCount, uiFlags; };
class BSPathingLockData;
struct BSPathingActorAttributes { float fRadius, fHeight, fFloatHeight; RequestPointer<BSPathingLockData> spLockData; unsigned int uiData; unsigned char ucTraversalFlags; };
struct RequestSmallArrayAllocator {
    union { void* pHeap; unsigned int inlineActor; } data;
    unsigned int capacity;
};
struct RequestSmallArray { RequestSmallArrayAllocator allocator; BSTArrayBase base; };
struct MovementActorAvoidanceParameters { RequestSmallArray Actors; unsigned int uiFlags; };
struct MeanderSettingsData { enum MeanderType { NONE=0 } eType; NiPoint2 AmplitudeRange, WavelengthRange; };
class IMovementParameters;
struct BSIntrusiveRefCounted { unsigned int m_refCount; };
class BSPathingRequest : public BSIntrusiveRefCounted {
public:
    virtual ~BSPathingRequest();
    BSPathingStart Start;
    BSPathingGoal Goal;
    BSPathingRestrictions Restrictions;
    BSPathingSearchParameters SearchParameters;
    BSPathingActorAttributes ActorAttributes;
    MovementActorAvoidanceParameters ActorAvoidanceParameters;
    RequestPointer<IMovementParameters> spDefaultParameters;
    MeanderSettingsData MeanderSettings;
    RequestArray<BSPathingStart> OptionalStartArray;
    bool bShouldMotionCorrectStartIdle, bRequiresPathStartIdle, bDisablePathEndIdle;
};
class PathingRequest : public BSPathingRequest {};
class TESIdleForm;
class PathingRequestFly : public PathingRequest {
public:
    unsigned int hRef;
    const TESIdleForm* pIdle;
    float fIdleTargetSpeed, fHeightOffsetMin, fHeightOffsetMax;
    bool bUseHeightOffset;
    PathingRequestFly();
};
extern NiPoint3 DAT_145c08da0;
class PathingRequestFlyHover : public PathingRequestFly {
public:
    NiPoint3 HoverLocation;
    RequestArray<BSPathingGoal> ProspectiveGoalsA;
    PathingRequestFlyHover();
    virtual ~PathingRequestFlyHover();
};
static_assert(sizeof(PathingRequestFly) == 352, "PathingRequestFly layout");
// src: PC_PDB_2019 0x140793ca0
PathingRequestFlyHover::PathingRequestFlyHover() : HoverLocation(DAT_145c08da0) {}
}   // namespace f4m_140793ca0
