// Functions of bspathfinding/MovementAgentPathFollowerFlight in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include <math.h>
#include "types/ScrapHeap.h"
#include "types/MovementMessage.h"
#include "types/BSPathingCell.h"
#include "types/MovementAgentPathFollowerFlight.h"

// @f4 0x142541180  bspathfinding/MovementAgentPathFollowerFlight.cpp:912
namespace ns_MovementAgentPathFollowerFlight_NextCurve {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3 operator-(const NiPoint3 &p) const {
    return NiPoint3(x - p.x, y - p.y, z - p.z);
  }
  bool operator==(const NiPoint3 &p) const {
    return x == p.x && y == p.y && z == p.z;
  }
};
class BSScrapArrayAllocator {
public:
  ScrapHeap* pScrapHeap;
  void *pBuffer;
  unsigned uiAllocSize;
  BSScrapArrayAllocator() : pScrapHeap(0), pBuffer(0), uiAllocSize(0) {}
  void Deallocate();
};
extern void BSTArrayBase_ctor(BSTArrayBase *);
extern void BSTArrayBase_dtor(BSTArrayBase *);
extern bool BSTArrayBase_InitialReserve(BSTArrayBase *,
                          const BSTArrayBase::IAllocatorFunctor &, unsigned,
                          unsigned);
extern const char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[], BSTArrayBase_IAllocatorFunctor_vftable[];
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
  struct Functor {
    const void *table;
    BSScrapArrayAllocator *alloc;
    Functor(BSScrapArrayAllocator *a) : table(BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable), alloc(a) {}
    ~Functor() { table = BSTArrayBase_IAllocatorFunctor_vftable; }
    operator BSTArrayBase::IAllocatorFunctor &() {
      return *reinterpret_cast<BSTArrayBase::IAllocatorFunctor *>(this);
    }
  };

public:
  BSScrapArray(unsigned reserve) {
    BSTArrayBase_ctor(this);
    Functor functor(this);
    BSTArrayBase_InitialReserve(this, functor, reserve + 1, sizeof(T));
  }
  ~BSScrapArray() {
    if (pBuffer) {
      Deallocate();
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  T &operator[](unsigned i) const { return static_cast<T *>(pBuffer)[i]; }
  void Append(const T &point) {
    unsigned index;
    {
      Functor functor(this);
      index = AddUninitialized(functor, uiAllocSize, sizeof(T));
    }
    if (index != ~0u)
      new (&(*this)[index]) T(point);
  }
};
struct BSPathingNode {
  struct {
    NiPoint3 Point;
    char locationData[36];
  } Location;
  MovementMessage* spActionAtNode;
  NiPoint3 Tangent;
};
template <class T> struct PathArray : BSTArrayHeapAllocator, BSTArrayBase {
  T &operator[](unsigned i) const { return static_cast<T *>(data)[i]; }
};
struct BSPathingSolution {
  char virtualNodes[144];
  PathArray<BSPathingNode> CurrentPathingNodes;
};
struct BSPathingRequest {
  char requestStart[72];
  struct {
    NiPoint3 TargetPoint;
    float fTargetAngleTolerance;
    struct {
      NiPoint3 Point;
    } Location;
  } Goal;
};
class BSBezierCurve {
public:
  PathArray<NiPoint3> PointsA;
  float QApproximateLength() const;
};
extern void BSBezierCurve_GenerateCurve_BSScrapArray(BSBezierCurve *, BSScrapArray<NiPoint3> const &,
                          unsigned);
class MovementAgentPathFollowerFlight {
  char movementAgent[80];
  struct {
    int ePathFollowerState;
    float fCurveDistanceTraveled;
  } State;
  BSPathingRequest *spRequest;
  BSPathingSolution *spPath;
  float fApproximateSolutionDistance, fSolutionDistanceTraveled;
  unsigned uiCurPathNodeIndex, uiLastPathNodeIndex;
  BSBezierCurve Curve;
  void NextCurve(const NiPoint3 &, const NiPoint3 &);
};
// src: PC_PDB_2019 0x142541180
void MovementAgentPathFollowerFlight::NextCurve(
    const NiPoint3 &arMovementLocation, const NiPoint3 &) {
  if (uiCurPathNodeIndex >= spPath->CurrentPathingNodes.size)
    return;
  uiLastPathNodeIndex = uiCurPathNodeIndex;
  BSScrapArray<NiPoint3> controlPoints(spPath->CurrentPathingNodes.size);
  controlPoints.Append(arMovementLocation);
  if (!uiCurPathNodeIndex)
    uiCurPathNodeIndex = 1;
  unsigned count = 8 - controlPoints.size;

  for (unsigned i = 0;
       i < count && uiCurPathNodeIndex < spPath->CurrentPathingNodes.size;
       ++i) {
    const NiPoint3 &point =
        spPath->CurrentPathingNodes[uiCurPathNodeIndex].Location.Point;
    controlPoints.Append(point);
    if (point == spRequest->Goal.Location.Point) {
      ++uiCurPathNodeIndex;
      goto finishCurve;
    }
    ++uiCurPathNodeIndex;
  }
  if (uiCurPathNodeIndex < spPath->CurrentPathingNodes.size &&
      controlPoints.size > 1) {
    const NiPoint3 &last = controlPoints[controlPoints.size - 1];
    const NiPoint3 &next =
        spPath->CurrentPathingNodes[uiCurPathNodeIndex].Location.Point;
    NiPoint3 control = last - (next - last);
    NiPoint3 &prev = controlPoints[controlPoints.size - 2];
    control.z = control.z > prev.z ? control.z : prev.z;
    prev = control;
  }
finishCurve:
  BSBezierCurve_GenerateCurve_BSScrapArray(&Curve, controlPoints, 256);
  fSolutionDistanceTraveled += State.fCurveDistanceTraveled;
  if (Curve.PointsA.size &&
      Curve.PointsA[Curve.PointsA.size - 1] == spRequest->Goal.Location.Point)
    fApproximateSolutionDistance =
        fSolutionDistanceTraveled + Curve.QApproximateLength();
  State.fCurveDistanceTraveled = 0;
}
}   // namespace ns_MovementAgentPathFollowerFlight_NextCurve

// @f4 0x1425419e0  bspathfinding/MovementAgentPathFollowerFlight.cpp:1138
namespace ns_MovementAgentPathFollowerFlight_ProcessFollowingVirtualPath {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(float x_,float y_,float z_) : x(x_),y(y_),z(z_) {}
    NiPoint3(const NiPoint3 &p) : x(p.x),y(p.y),z(p.z) {}
    NiPoint3 &operator=(const NiPoint3 &p) { x=p.x; y=p.y; z=p.z; return *this; }
    NiPoint3 operator-(const NiPoint3 &p) const { return NiPoint3(x-p.x,y-p.y,z-p.z); }
    NiPoint3 operator*(float s) const { return NiPoint3(x*s,y*s,z*s); }
    void operator+=(const NiPoint3 &p) { x+=p.x; y+=p.y; z+=p.z; }
    float Unitize() {
        float length=sqrtf(x*x+y*y+z*z);
        if (length>1e-6f) { float s=1.0f/length; x*=s; y*=s; z*=s; }
        else { x=0; y=0; z=0; length=0; } return length;
    }
};
struct RefObject {
    virtual void Destroy(unsigned) throw();
    long refCount;
    void Inc() { _InterlockedIncrement(&refCount); }
    void Dec() throw() { if (!_InterlockedDecrement(&refCount)) Destroy(1); }
};
struct MovementParameters : RefObject { virtual float GetSpeed() const; };
template<class T> struct Ref {
    T *ptr;
    Ref(T *p=0) throw():ptr(p) { if(p) p->Inc(); }
    Ref(const Ref &other) throw():ptr(other.ptr) { if(ptr) ptr->Inc(); }
    ~Ref() throw() { if(ptr) ptr->Dec(); }
    Ref &operator=(const Ref &other) throw() {
        T *old=ptr, *next=other.ptr;
        if(next!=old) { if(next) next->Inc(); ptr=next; if(old) old->Dec(); }
        return *this;
    }
};
class IMovementState;
struct StateMethods {
    void *base[3];
    void (*GetPosition)(IMovementState *,NiPoint3 &);
    void (*GetRotation)(IMovementState *,NiPoint3 &);
    void *movementQueries[13];
    void (*GetParameters)(IMovementState *,Ref<MovementParameters> &);
};
class IMovementState { public: StateMethods *methods; void GetParameters(Ref<MovementParameters> &p) throw() { methods->GetParameters(this,p); } float DenormalizeSpeed(float) const throw(); };
struct BSPathingRequest { char requestData[0x100]; Ref<MovementParameters> spMovementParameters; };
struct BSTSmartPointerIntrusiveRefCount {};
template<class T,class Policy=BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer;
class BSPathingLocation {
public:
    NiPoint3 Location;
    void *pNavMesh,*pNavMeshes,*spCell;
    unsigned short usTriangle;
    unsigned char uiFlags,uiClientData;
    BSPathingLocation(const NiPoint3 &,const BSTSmartPointer<BSPathingCell> &) throw();
    ~BSPathingLocation() throw();
    const BSTSmartPointer<BSPathingCell> &GetCell() const throw();
};
struct BSVirtualPathingNode { BSPathingLocation location; void *action; };
struct BSPathingSolution {
    void *base;
    unsigned capacity;
    union { BSVirtualPathingNode *heap; char local[112]; };
    unsigned size;
    const BSVirtualPathingNode &operator[](unsigned index) const {
        return ((capacity & 0x80000000) ? reinterpret_cast<const BSVirtualPathingNode *>(local) : heap)[index];
    }
};
extern NiPoint3 NiPoint3_ZERO;
extern float MovementUtils_ComputeHeadingFromVector(const NiPoint3 &) throw();
extern float MovementUtils_ComputePitchFromVector(const NiPoint3 &) throw();
extern char MemoryManager_Instance_cbuffer[], IMovementMessageInterface_TypeString[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char *,unsigned *) throw();
extern void *MemoryManager_Allocate(void *,size_t,unsigned,bool) throw();
class MovementMessage : public RefObject {};
class MovementMessageWarpToLocation : public MovementMessage {
    BSPathingLocation Location;
    NiPoint3 EulerAngles;
public:
    MovementMessageWarpToLocation(const BSPathingLocation &,const NiPoint3 &) throw();
    static __forceinline void *operator new(size_t size) throw() {
        if(MemoryManager_Instance_uiinitFence!=2) MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer,&MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(MemoryManager_Instance_cbuffer,size,0,false);
    }
    static void operator delete(void *) throw();
};
struct IMovementMessageInterface {
    virtual void base0();
    virtual void base1();
    virtual void Send(const Ref<MovementMessage> &) throw();
    void SendMessage(const Ref<MovementMessage> &m) throw() { Send(m); }
};
struct IMovementControllerRegisterInterface {
    virtual void base0();
    virtual void base1();
    virtual void base2();
    virtual IMovementMessageInterface *Query(const void *);
};
struct MovementPlannerUpdateDataLargeDelta { float delta; };
class MovementAgentPathFollowerFlight {
    char agentBase[16];
    IMovementState *pMovementState;
    char interfaces[56];
    struct { int ePathFollowerState; float fCurveDistanceTraveled; } State;
    BSPathingRequest *spRequest;
    BSPathingSolution *spPath;
    float fApproximateSolutionDistance, fSolutionDistanceTraveled;
    unsigned uiCurPathNodeIndex,uiLastPathNodeIndex;
    char Curve[48]; unsigned MyID;
    IMovementControllerRegisterInterface *pRegisterInterface;
    void ProcessFollowingVirtualPath(const MovementPlannerUpdateDataLargeDelta &);
};
// src: PC_PDB_2019 0x1425419e0
void MovementAgentPathFollowerFlight::ProcessFollowingVirtualPath(const MovementPlannerUpdateDataLargeDelta &arUpdateData) {
    if (!spRequest->spMovementParameters.ptr) {
        Ref<MovementParameters> spmovementParameters;
        pMovementState->GetParameters(spmovementParameters);
        spRequest->spMovementParameters=spmovementParameters;
    }
    IMovementState *state=pMovementState;
    float distance=state->DenormalizeSpeed(spRequest->spMovementParameters.ptr->GetSpeed())*arUpdateData.delta;
    if (distance>0 && uiCurPathNodeIndex<spPath->size-1) {
        NiPoint3 loc,eulerAngles;
        pMovementState->methods->GetPosition(pMovementState,loc);
        pMovementState->methods->GetRotation(pMovementState,eulerAngles);
        NiPoint3 dir=NiPoint3_ZERO;
        float length;
        do {
            const NiPoint3 next=(*spPath)[uiCurPathNodeIndex+1].location.Location;
            dir=next-loc;
            length=dir.Unitize();
            if(distance>length) {
                loc=next;
                ++uiCurPathNodeIndex;
                distance-=length;
                if(uiCurPathNodeIndex==spPath->size-1) {
                    State.ePathFollowerState=::MovementAgentPathFollowerFlight::PATH_FOLLOWER_STATE_PATH_COMPLETE;
                    break;
                }
            } else {
                loc+=dir*distance;
                break;
            }
        } while(distance>0);
        if(length>0.1f) {
            eulerAngles.z=MovementUtils_ComputeHeadingFromVector(dir);
            eulerAngles.x=MovementUtils_ComputePitchFromVector(dir);
        }
        if(pRegisterInterface) {
            IMovementMessageInterface *receiver=pRegisterInterface->Query(IMovementMessageInterface_TypeString);
            if(receiver) {
                Ref<MovementMessage> message=new MovementMessageWarpToLocation(
                    BSPathingLocation(loc,(*spPath)[uiCurPathNodeIndex].location.GetCell()),eulerAngles);
                receiver->SendMessage(Ref<MovementMessage>(message));
            }
        }
    }
}
}   // namespace ns_MovementAgentPathFollowerFlight_ProcessFollowingVirtualPath
