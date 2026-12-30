// Functions of bspathfinding/MovementPathManagerAgentStaticAvoider in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "BSTArray.h"
#include "MemoryManager.h"
#include <new>
#include "shared/CreatorObject.h"
#include "shared/FactoryBase.h"
#include "shared/MovementAgent.h"
#include "Setting.h"
#include "shared/IMovementPathManagerAgent.h"
#include "shared/BSPathingSolution.h"
#include "BSFixedString.h"
#include "types/BSPathingAvoidNode.h"

// @f4 0x14252e1a0  bspathfinding/MovementPathManagerAgentStaticAvoider.cpp:82
namespace ns_MovementPathManagerAgentStaticAvoider_ctor {
struct MovementPathManagerAgentStaticAvoider;

struct MovementErrorTracker
{
	char data[0x38];
};

struct Membera8_Object
{
	char data[0x8];
};

struct MovementPathManagerAgentStaticAvoider
{
	void** pVtable;
	char pad08[0x10];
	void** pVtable18;
	void** pVtable20;
	void** pVtable28;
	unsigned int MyID;
	char pad34[0x4];
	unsigned __int64 pRegisterInterface;
	MovementErrorTracker ErrorTracker;
	unsigned int u78;
	char pad7c[0x2c];
	Membera8_Object ka8;
	unsigned __int64 spRequest;
	unsigned __int64 ub8;
	unsigned int eState;
};

extern void* MovementPathManagerAgentStaticAvoider_vftable_MovementAgent[];
extern void* MovementPathManagerAgentStaticAvoider_vftable_IMovementPathManagerAgent[];
extern void* MovementPathManagerAgentStaticAvoider_vftable_IMovementQueryStaticAvoider[];
extern void* MovementPathManagerAgentStaticAvoider_vftable_IMovementSetStaticAvoider[];
void MovementPathManagerAgent_ctor();
void MovementErrorTracker_ctor(void*);
void BSTArrayBase_ctor(void*);

MovementPathManagerAgentStaticAvoider* MovementPathManagerAgentStaticAvoider_ctor(MovementPathManagerAgentStaticAvoider* apThis)
{
	MovementPathManagerAgent_ctor();
	apThis->pVtable = MovementPathManagerAgentStaticAvoider_vftable_MovementAgent;
	apThis->pVtable18 = MovementPathManagerAgentStaticAvoider_vftable_IMovementPathManagerAgent;
	apThis->pVtable20 = MovementPathManagerAgentStaticAvoider_vftable_IMovementQueryStaticAvoider;
	apThis->MyID = 0;
	apThis->pVtable28 = MovementPathManagerAgentStaticAvoider_vftable_IMovementSetStaticAvoider;
	apThis->pRegisterInterface = 0;
	MovementErrorTracker_ctor(&apThis->ErrorTracker);
	apThis->u78 = 0x80000000;
	BSTArrayBase_ctor(&apThis->ka8);
	apThis->spRequest = 0;
	apThis->ub8 = 0;
	apThis->eState = 0;
	return apThis;
}
}   // namespace ns_MovementPathManagerAgentStaticAvoider_ctor

// @f4 0x14252e230  bspathfinding/MovementPathManagerAgentStaticAvoider.cpp:88
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_MovementPathManagerAgentStaticAvoider_dtor {
#define BSTARRAY_SPECIAL_MEMBERS

struct MovementAgent {
    virtual void A0();
    void* data_[2];
};
struct MovementPathManagerAgent : MovementAgent, IMovementPathManagerAgent {
    virtual ~MovementPathManagerAgent() throw();
};
struct IPipelineStageInterface {
    virtual void Stage0();
};
void IMovementInterface_dtor(IPipelineStageInterface* stage) throw();
struct IMovementQueryStaticAvoider : IPipelineStageInterface {
    virtual ~IMovementQueryStaticAvoider() { IMovementInterface_dtor(this); }
    virtual void Q0();
};
struct IMovementSetStaticAvoider : IPipelineStageInterface {
    virtual ~IMovementSetStaticAvoider() { IMovementInterface_dtor(this); }
    virtual void S0();
};
struct MovementErrorTracker {
    ~MovementErrorTracker() throw();
    char state_[56];
};
struct IMovementControllerRegisterInterface {
    virtual void v0();
    virtual void RegisterInterface();
    virtual void v2();
    virtual void v3();
    virtual void Unregister(const void* key);
};
struct BSPathingRequest {
    virtual ~BSPathingRequest();
    int refCount;
};
struct BSTSmallArrayHeapAllocatorCore {
    void Deallocate() throw();
    uint32_t capacity;
    uint32_t pad_;
    union {
        void* heapData;
        char localData[40];
    };
};
struct AvoidNodeArray : BSTSmallArrayHeapAllocatorCore, BSTArrayBase {
    ~AvoidNodeArray()
    {
        void* items = (capacity & 0x80000000) ? localData : heapData;
        if (items) {
            Deallocate();
            size = 0;
        }
    }
};
extern char IMovementQueryStaticAvoider_TypeString[], IMovementSetStaticAvoider_TypeString[];
void DestroyMovementPathManagerAgent(MovementPathManagerAgent* agent);

struct MovementPathManagerAgentStaticAvoider : MovementPathManagerAgent, IMovementQueryStaticAvoider, IMovementSetStaticAvoider {
    ~MovementPathManagerAgentStaticAvoider() throw();
    unsigned int MyID;
    IMovementControllerRegisterInterface* pRegisterInterface;
    MovementErrorTracker ErrorTracker;
    AvoidNodeArray AvoidNodes;
    BSPathingRequest* spRequest;
};

// src: PC_PDB_2019 0x14252e230
MovementPathManagerAgentStaticAvoider::~MovementPathManagerAgentStaticAvoider() throw()
{
    if (pRegisterInterface) {
        pRegisterInterface->Unregister(IMovementQueryStaticAvoider_TypeString);
        pRegisterInterface->Unregister(IMovementSetStaticAvoider_TypeString);
        pRegisterInterface = 0;
    }
    BSPathingRequest* request = spRequest;
    if (request && _InterlockedDecrement((long*)&request->refCount) == 0)
        delete request;
}
}   // namespace ns_MovementPathManagerAgentStaticAvoider_dtor
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14252e350  bspathfinding/MovementPathManagerAgentStaticAvoider.cpp:102
namespace ns_MovementPathManagerAgentStaticAvoider_GetAgentType {
extern int S4_MovementPathManagerAgentStaticAvoider;
extern unsigned char typeString_MovementPathManagerAgentStaticAvoider[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_MovementPathManagerAgentStaticAvoider_QClassAgentType_typeString();

void* MovementPathManagerAgentStaticAvoider_GetAgentType()
{
    if ((S4_MovementPathManagerAgentStaticAvoider & 1) == 0)
    {
        S4_MovementPathManagerAgentStaticAvoider = S4_MovementPathManagerAgentStaticAvoider | 1;
        BSFixedString_ctor_char(typeString_MovementPathManagerAgentStaticAvoider, "Static Avoider");
        atexit_atonexit(atexit_MovementPathManagerAgentStaticAvoider_QClassAgentType_typeString);
    }
    return typeString_MovementPathManagerAgentStaticAvoider;
}
}   // namespace ns_MovementPathManagerAgentStaticAvoider_GetAgentType

// @f4 0x14252e3b0  bspathfinding/MovementPathManagerAgentStaticAvoider.cpp:110
namespace ns_MovementPathManagerAgentStaticAvoider_QClassAgentType {
extern int S4_MovementPathManagerAgentStaticAvoider;
extern unsigned char typeString_MovementPathManagerAgentStaticAvoider[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_MovementPathManagerAgentStaticAvoider_QClassAgentType_typeString();

void* MovementPathManagerAgentStaticAvoider_QClassAgentType()
{
    if ((S4_MovementPathManagerAgentStaticAvoider & 1) == 0)
    {
        S4_MovementPathManagerAgentStaticAvoider = S4_MovementPathManagerAgentStaticAvoider | 1;
        BSFixedString_ctor_char(typeString_MovementPathManagerAgentStaticAvoider, "Static Avoider");
        atexit_atonexit(atexit_MovementPathManagerAgentStaticAvoider_QClassAgentType_typeString);
    }
    return typeString_MovementPathManagerAgentStaticAvoider;
}
}   // namespace ns_MovementPathManagerAgentStaticAvoider_QClassAgentType

// @f4 0x14252e410  bspathfinding/MovementPathManagerAgentStaticAvoider.cpp:119
unsigned char MovementPathManagerAgentStaticAvoider_GetAgentSaveType()
{
    return 18;
}

// @f4 0x14252e420  bspathfinding/MovementPathManagerAgentStaticAvoider.cpp:127
// Returns a small constant tag.
unsigned char MovementPathManagerAgentStaticAvoider_QClassAgentSaveType()
{
    return 0x12;
}

// @f4 0x14252e430  bspathfinding/MovementPathManagerAgentStaticAvoider.cpp:173
namespace ns_MovementPathManagerAgentStaticAvoider_Activate {
class MovementPathManagerAgentStaticAvoider;

struct IMovementState {
    virtual void Unused0();
    virtual uint32_t GetValue();
};

// src: RTTI (slot 6 of MovementPathManagerAgentStaticAvoider's vtable); the function's name is not known. Caches the value the object at +0x10
// reports (its second virtual function) in the 32-bit member at +0x30.
void MovementPathManagerAgentStaticAvoider_Activate(MovementPathManagerAgentStaticAvoider* object)
{
    char* bytes = reinterpret_cast<char*>(object);
    *reinterpret_cast<uint32_t*>(bytes + 0x30) = (*reinterpret_cast<IMovementState**>(bytes + 0x10))->GetValue();
}
}   // namespace ns_MovementPathManagerAgentStaticAvoider_Activate

// @f4 0x14252e460  bspathfinding/MovementPathManagerAgentStaticAvoider.cpp:183
class MovementPathManagerAgentStaticAvoider_Init_Interface
{
public:
    virtual void Unk00();
    virtual void Run(); // 0x08
};

// Reasoned: forwards to the interface member at 0x28.
struct MovementPathManagerAgentStaticAvoider_Init_Owner
{
    void MovementPathManagerAgentStaticAvoider_Init();

    uint8_t           unk00[0x28];
    MovementPathManagerAgentStaticAvoider_Init_Interface part; // 0x28
};

void MovementPathManagerAgentStaticAvoider_Init_Owner::MovementPathManagerAgentStaticAvoider_Init()
{
    part.Run();
}

// @f4 0x14252e480  bspathfinding/MovementPathManagerAgentStaticAvoider.cpp:135
namespace ns_MovementPathManagerAgentStaticAvoider_RegisterWithController {
class MovementPathManagerAgentStaticAvoider;

extern const void* IMovementQueryStaticAvoider_TypeString;  // an interface id
extern const void* IMovementSetStaticAvoider_TypeString;  // an interface id

struct IMovementControllerRegisterInterface {
    virtual void Unused0();
    virtual void Find(const void* const* id, void* result);
};

// src: RTTI (slot 4 of MovementPathManagerAgentStaticAvoider's vtable); the function's name is not known. Keeps the
// registry at +0x38 and asks it for its two interfaces, stored at +0x20 and +0x28.
void MovementPathManagerAgentStaticAvoider_RegisterWithController(MovementPathManagerAgentStaticAvoider* object, IMovementControllerRegisterInterface& arRegisterInterface)
{
    char* bytes = reinterpret_cast<char*>(object);
    *reinterpret_cast<IMovementControllerRegisterInterface**>(bytes + 0x38) = &arRegisterInterface;
    arRegisterInterface.Find(&IMovementQueryStaticAvoider_TypeString, bytes + 0x20);
    (*reinterpret_cast<IMovementControllerRegisterInterface**>(bytes + 0x38))->Find(&IMovementSetStaticAvoider_TypeString, bytes + 0x28);
}
}   // namespace ns_MovementPathManagerAgentStaticAvoider_RegisterWithController

// @f4 0x14252e4d0  bspathfinding/MovementPathManagerAgentStaticAvoider.cpp:148
namespace ns_MovementPathManagerAgentStaticAvoider_UnregisterWithController {
class MovementPathManagerAgentStaticAvoider;

extern const void* IMovementQueryStaticAvoider_TypeString;  // an interface id
extern const void* IMovementSetStaticAvoider_TypeString;  // an interface id

struct IMovementControllerRegisterInterface {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Remove(const void* const* id);
};

// src: RTTI (slot 10 of MovementPathManagerAgentStaticAvoider's vtable); the function's name is not known. Withdraws
// its two interfaces from the registry kept at +0x38 and forgets the registry.
void MovementPathManagerAgentStaticAvoider_UnregisterWithController(MovementPathManagerAgentStaticAvoider* object)
{
    IMovementControllerRegisterInterface*& registry = *reinterpret_cast<IMovementControllerRegisterInterface**>(reinterpret_cast<char*>(object) + 0x38);
    if (registry) {
        registry->Remove(&IMovementQueryStaticAvoider_TypeString);
        registry->Remove(&IMovementSetStaticAvoider_TypeString);
        registry = 0;
    }
}
}   // namespace ns_MovementPathManagerAgentStaticAvoider_UnregisterWithController

// @f4 0x14252e520  bspathfinding/MovementPathManagerAgentStaticAvoider.cpp:196
namespace ns_MovementPathManagerAgentStaticAvoider_SetNewPath {
struct BSTSmartPointerIntrusiveRefCount {
  template <class T> static void Acquire(T *p) { _InterlockedIncrement(&p->uiRefCount); }
  template <class T> static void Release(T *p) {
    if (_InterlockedDecrement(&p->uiRefCount) == 0)
      delete p;
  }
};
template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  BSTSmartPointer &operator=(const BSTSmartPointer &aRhs) {
    T *pNew = aRhs.pObject;
    T *pOld = pObject;
    if (pNew != pOld) {
      if (pNew)
        RefCount::Acquire(pNew);
      pObject = pNew;
      if (pOld)
        RefCount::Release(pOld);
    }
    return *this;
  }
  T *pObject;
};

class IMovementParameters {
public:
  virtual ~IMovementParameters();
  virtual float GetDefaultSpeed() const;
  virtual float GetAcceleration() const;
  virtual float GetDeceleration() const;
};
class BSPathingRequest {
public:
  virtual ~BSPathingRequest();
  long uiRefCount;
  char requestData[0x100 - 0xc];
  IMovementParameters *pMovementParameters;
};

namespace Movement {
struct MaxSpeeds {
  MaxSpeeds() {
    for (int i = 0; i < 7; ++i)
      for (int j = 0; j < 4; ++j)
        speeds[i][j] = 0.0f;
  }
  float speeds[7][4];
};
}
namespace MovementUtils {
float DenormalizeSpeed(float afSpeedC, const Movement::MaxSpeeds &arCurrentMaxSpeedsC, bool abSprintingC);
float DenormalizeAcceleration(float afAcceleration, const Movement::MaxSpeeds &arCurrentMaxSpeeds);
bool EstimateTransitionDistance(float afCurrentSpeed, float afTargetSpeed, float afAcceleration,
                                float afDeceleration, float &arOutDistance, float &arOutTime);
}

class IMovementInterface {
public:
  virtual void v00();
  virtual void DoGetNumericID();
  virtual void DoGetPathingLocation();
  virtual void DoGetLocation();
  virtual void DoGetEulerAngles();
  virtual float GetCurrentSpeed() const;
  virtual void DoGetAnimationSpeed();
  virtual void DoGetCurrentSpeed();
  virtual void DoGetRotationSpeed();
  virtual void DoGetMovementRotation();
  virtual void GetMaxSpeeds(Movement::MaxSpeeds &arMaxSpeeds) const;
  virtual void DoGetMovementRadius();
  virtual void DoGetMovementWidth();
  virtual void DoGetMovementLength();
  virtual void DoGetMovementHeight();
  virtual void DoGetMovementPitch();
  virtual void DoGetLookingHeight();
  virtual float GetScale() const;
};

extern const float fTotalDisplacementThresholdRadiusMultC_uValue_str;
extern const float fTotalTimeThresholdC_uValue_str;

class MovementAgent {
public:
  virtual ~MovementAgent();
  long uiRefCount;
  IMovementInterface *pMovementController;
};
class IMovementPathManagerAgent {
public:
  virtual void SetNewPath(const BSTSmartPointer<BSPathingRequest> &aspRequest,
                          const BSTSmartPointer<BSPathingSolution> &aspPath) = 0;
};
class MovementPathManagerAgent : public MovementAgent, public IMovementPathManagerAgent {};
class IMovementQueryStaticAvoider {
public:
  virtual ~IMovementQueryStaticAvoider();
};
class IMovementSetStaticAvoider {
public:
  virtual ~IMovementSetStaticAvoider();
  virtual void UpdateAvoidance();
};
class IMovementControllerRegisterInterface;
class MovementPathManagerAgentStaticAvoider : public MovementPathManagerAgent,
                                              public IMovementQueryStaticAvoider,
                                              public IMovementSetStaticAvoider {
public:
  unsigned MyID;
  IMovementControllerRegisterInterface* pRegisterInterface;
  char ErrorTracker[0x38];
  char AvoidNodes[0x38];
  BSTSmartPointer<BSPathingRequest> spRequest;
  float fErrorDistanceThreshold;
  float fErrorTimeThreshold;
  int eState;
  virtual void SetNewPath(const BSTSmartPointer<BSPathingRequest> &aspRequest,
                          const BSTSmartPointer<BSPathingSolution> &);
};

// src: PC_PDB_2019 0x14252e520
void MovementPathManagerAgentStaticAvoider::SetNewPath(
    const BSTSmartPointer<BSPathingRequest> &aspRequest,
    const BSTSmartPointer<BSPathingSolution> &) {
  spRequest = aspRequest;
  float fScale = pMovementController->GetScale();
  float fMinDistance = fTotalDisplacementThresholdRadiusMultC_uValue_str * fScale;
  IMovementParameters *pParameters =
      spRequest.pObject ? spRequest.pObject->pMovementParameters : 0;
  Movement::MaxSpeeds maxSpeeds;
  pMovementController->GetMaxSpeeds(maxSpeeds);
  if (pParameters) {
    float fSpeed = MovementUtils::DenormalizeSpeed(pParameters->GetDefaultSpeed(), maxSpeeds, false);
    float fAcceleration = MovementUtils::DenormalizeAcceleration(pParameters->GetAcceleration(), maxSpeeds);
    float fDeceleration = MovementUtils::DenormalizeAcceleration(pParameters->GetDeceleration(), maxSpeeds);
    if (fAcceleration > 0.0f && fDeceleration > 0.0f) {
      MovementUtils::EstimateTransitionDistance(pMovementController->GetCurrentSpeed(), fSpeed,
                                                fAcceleration, fDeceleration,
                                                fErrorDistanceThreshold, fErrorTimeThreshold);
      if (fMinDistance > fErrorDistanceThreshold)
        fErrorDistanceThreshold = fMinDistance;
      if (fTotalTimeThresholdC_uValue_str > fErrorTimeThreshold)
        fErrorTimeThreshold = fTotalTimeThresholdC_uValue_str;
      UpdateAvoidance();
      return;
    }
  }
  fErrorDistanceThreshold = fMinDistance;
  fErrorTimeThreshold = fTotalTimeThresholdC_uValue_str;
  UpdateAvoidance();
}
}   // namespace ns_MovementPathManagerAgentStaticAvoider_SetNewPath

// @f4 0x14252ebb0  bspathfinding/MovementPathManagerAgentStaticAvoider.cpp:347
namespace ns_MovementPathManagerAgentStaticAvoider_ClearPath {
// src: modding community (a reference-counted object, deleting destructor in slot 0)
struct BSPathingRequest
{
    virtual void DeleteThis(uint32_t free); // slot 0

    volatile long refCount; // 0x08
};

// src: RTTI
class MovementPathManagerAgentStaticAvoider
{
public:
    void ClearPath();

    uint8_t           unk00[0x98];
    BSPathingRequest* path; // 0x98
};

// Virtual slot 6: drops the path.
void MovementPathManagerAgentStaticAvoider::ClearPath()
{
    BSPathingRequest* old = path;
    if (old)
    {
        path = NULL;
        if (_InterlockedDecrement(&old->refCount) == 0)
            old->DeleteThis(1);
    }
}
}   // namespace ns_MovementPathManagerAgentStaticAvoider_ClearPath

// @f4 0x14252ebf0  bspathfinding/MovementPathManagerAgentStaticAvoider.cpp:483
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint8_t unk20;
};

void* MovementPathManagerAgentStaticAvoider_GetErrorTracker(UnkObject* self) {
    return &self->unk20;
}

// @f4 0x14252ec00  bspathfinding/MovementPathManagerAgentStaticAvoider.cpp:501
namespace ns_MovementPathManagerAgentStaticAvoider_GetIsBlocked {
class MovementPathManagerAgentStaticAvoider;

extern const float fAcceptableErrorRatioC_uValue_str;  // a scale factor (0.9)

// src: RTTI (slot 2 of MovementPathManagerAgentStaticAvoider's vtable); the function's name is not known. Answers true
// while the value at +0x9C is below +0x3C and the scaled value at +0x48 is below +0x40.
bool MovementPathManagerAgentStaticAvoider_GetIsBlocked(const MovementPathManagerAgentStaticAvoider* object)
{
    const float* fields = reinterpret_cast<const float*>(object);
    if (fields[0x9C / 4] >= fields[0x3C / 4] || fAcceptableErrorRatioC_uValue_str * fields[0x48 / 4] >= fields[0x40 / 4]) {
        return false;
    }
    return true;
}
}   // namespace ns_MovementPathManagerAgentStaticAvoider_GetIsBlocked

// @f4 0x14252ec30  bspathfinding/MovementPathManagerAgentStaticAvoider.cpp:356
struct Getter {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    void* f28;
    void* f30;
    void* f38;
    void* f40;
    void* f48;
    int f50;
    unsigned char value54;
};

unsigned char MovementPathManagerAgentStaticAvoider_GetHadTimeToFindErrors(Getter* self) {
    return self->value54;
}

// @f4 0x14252ec40  bspathfinding/MovementPathManagerAgentStaticAvoider.cpp:489
extern const float fTotalTimePaddingC_uValue_str;  // the extra avoidance radius

struct Owner {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void GetPosition(__m128* position);
};

void MovementErrorTracker_Reset(void* avoider, const __m128* position, float radius);

// src: RTTI (slot 1 of MovementPathManagerAgentStaticAvoider's vtable, a base at +0x18); the function's name is not
// known. Restarts the avoidance at the owner's position with the radius (+0x94 plus fTotalTimePaddingC_uValue_str).
void MovementPathManagerAgentStaticAvoider_ResetErrorTracker(char* base)
{
    __m128 position;
    (*reinterpret_cast<Owner**>(base - 0x18))->GetPosition(&position);
    MovementErrorTracker_Reset(base + 0x18, &position, fTotalTimePaddingC_uValue_str + *reinterpret_cast<float*>(base + 0x94));
    *reinterpret_cast<uint32_t*>(base + 0x98) = 0;
}

// @f4 0x14252ec90  bspathfinding/MovementPathManagerAgentStaticAvoider.cpp:511
struct Cls {
    void* vtable;
    uint8_t unk00[0x90];
    uint32_t unk98;
};

extern "C" void MovementPathManagerAgentStaticAvoider_SetTriggerPathFailure(Cls* self, uint8_t flag)
{
    uint8_t cur = (self->unk98 == 0) ? 1 : 0;
    if (flag != cur) {
        reinterpret_cast<void(*)(Cls*)>(reinterpret_cast<void**>(self->vtable)[1])(self);
        self->unk98 = (flag == 0) ? 1 : 0;
    }
}

// @f4 0x14252ece0  bspathfinding/MovementPathManagerAgentStaticAvoider.cpp:457
namespace ns_MovementPathManagerAgentStaticAvoider_SaveGame {
// src: reasoned layout from this function: the save stream's virtual writers (slot 1 a float, 4 a 32-bit value, 12 a
// handle)
class BSPathingStreamWrite {
public:
    virtual void v00();
    virtual void WriteFloat(float value);
    virtual void v02();
    virtual void v03();
    virtual void WriteUInt32(uint32_t value);
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void DoWriteNumericID();
    virtual void WriteHandle(const void* handle);
};

// src: RTTI (.?AVMovementPathManagerAgentStaticAvoider@@); fields from this function
struct MovementPathManagerAgentStaticAvoider {
    uint8_t unk00[0x40];
    uint8_t unk40[0x38];   // 40
    uint8_t unk78[0x38];   // 78
    uint8_t unkB0[8];      // B0 (a handle)
    float fErrorDistanceThreshold;           // B8
    float fErrorTimeThreshold;           // BC
    uint32_t eState;        // C0
};

void MovementErrorTracker_Write(void* value, BSPathingStreamWrite* stream);   // saves the member at +0x40
void BSPathingStream_Trait_Write_BSPathingAvoidNode(BSPathingStreamWrite* stream, void* value);   // saves the member at +0x78

// src: RTTI (slot 11 of MovementPathManagerAgentStaticAvoider's vtable); the function's name is not known. Saves the
// members at +0x40 and +0x78, the handle at +0xB0, the floats at +0xB8 and +0xBC and the value at +0xC0.
void MovementPathManagerAgentStaticAvoider_SaveGame(MovementPathManagerAgentStaticAvoider* agent, BSPathingStreamWrite* arStream)
{
    MovementErrorTracker_Write(agent->unk40, arStream);
    BSPathingStream_Trait_Write_BSPathingAvoidNode(arStream, agent->unk78);
    arStream->WriteHandle(agent->unkB0);
    arStream->WriteFloat(agent->fErrorDistanceThreshold);
    arStream->WriteFloat(agent->fErrorTimeThreshold);
    arStream->WriteUInt32(agent->eState);
}
}   // namespace ns_MovementPathManagerAgentStaticAvoider_SaveGame

// @f4 0x14252ed60  bspathfinding/MovementPathManagerAgentStaticAvoider.cpp:471
namespace ns_MovementPathManagerAgentStaticAvoider_LoadGame {
// src: reasoned layout from this function: the load stream's virtual readers (slot 1 a float, 4 a 32-bit value,
// 13 a handle)
class BSPathingStreamRead {
public:
    virtual void v00();
    virtual void ReadFloat(float* value);
    virtual void v02();
    virtual void v03();
    virtual void ReadUInt32(uint32_t* value);
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void ReadHandle(void* handle);
};

// src: RTTI (.?AVMovementPathManagerAgentStaticAvoider@@); fields from this function
struct MovementPathManagerAgentStaticAvoider {
    uint8_t unk00[0x40];
    uint8_t unk40[0x38];   // 40
    uint8_t unk78[0x38];   // 78
    uint8_t unkB0[8];      // B0 (a handle)
    float fErrorDistanceThreshold;           // B8
    float fErrorTimeThreshold;           // BC
    uint32_t eState;        // C0
};

void MovementErrorTracker_Read(void* value, BSPathingStreamRead* stream);   // loads the member at +0x40
void BSPathingStream_Trait_Read_BSPathingAvoidNode(BSPathingStreamRead* stream, void* value);   // loads the member at +0x78

// src: RTTI (slot 12 of MovementPathManagerAgentStaticAvoider's vtable); the function's name is not known. Loads what
// slot 11 saves: the members at +0x40 and +0x78, the handle at +0xB0, the floats at +0xB8 and +0xBC and the value at
// +0xC0.
void MovementPathManagerAgentStaticAvoider_LoadGame(MovementPathManagerAgentStaticAvoider* agent, BSPathingStreamRead& arStream)
{
    MovementErrorTracker_Read(agent->unk40, &arStream);
    BSPathingStream_Trait_Read_BSPathingAvoidNode(&arStream, agent->unk78);
    arStream.ReadHandle(agent->unkB0);
    arStream.ReadFloat(&agent->fErrorDistanceThreshold);
    arStream.ReadFloat(&agent->fErrorTimeThreshold);
    uint32_t value;
    arStream.ReadUInt32(&value);
    agent->eState = value;
}
}   // namespace ns_MovementPathManagerAgentStaticAvoider_LoadGame

// @f4 0x14252ee10  bspathfinding/bspathingstream.h:142
namespace ns_BSPathingStreamRead_ReadEnum_MovementPathManagerAgentStaticAvoider_STATE {
// An object; slot 4 writes a 32-bit value and returns a status.
struct BSPathingStreamRead {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void* GetValue(uint32_t* value);
    void* ReadEnum(uint32_t* value);
};

// Read the source's value into `*value` (through a local) and pass its status back.
void* BSPathingStreamRead::ReadEnum(uint32_t* areRetValue)
{
    uint32_t ivalue;
    void* status = GetValue(&ivalue);
    *areRetValue = ivalue;
    return status;
}
}   // namespace ns_BSPathingStreamRead_ReadEnum_MovementPathManagerAgentStaticAvoider_STATE

// @f4 0x14252ee50  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_MovementPathManagerAgentStaticAvoider {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementPathManagerAgentStaticAvoider;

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
    bool BSTScatterTableBase_SetAtImpl_MovementAgent(BSFixedString& key, IBSTCreator<MovementAgent>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_MovementAgent();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementPathManagerAgentStaticAvoider, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > : public BSTDerivedCreator<MovementPathManagerAgentStaticAvoider, MovementAgent > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<MovementAgent>* creator = this;
        BSTSingletonImplicit_QInstance_MovementAgent()->creators.BSTScatterTableBase_SetAtImpl_MovementAgent(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<MovementPathManagerAgentStaticAvoider, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<MovementPathManagerAgentStaticAvoider, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<MovementPathManagerAgentStaticAvoider, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<MovementPathManagerAgentStaticAvoider, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_MovementPathManagerAgentStaticAvoider

// @f4 0x14252eea0  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_MovementPathManagerAgentStaticAvoider {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementAgent;
class MovementPathManagerAgentStaticAvoider;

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
    bool BSTScatterTableBase_SetAtImpl_MovementAgent(BSFixedString& key, IBSTCreator<MovementAgent>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_MovementAgent();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<MovementPathManagerAgentStaticAvoider, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<MovementAgent>* creator = this;
    BSTSingletonImplicit_QInstance_MovementAgent()->creators.BSTScatterTableBase_SetAtImpl_MovementAgent(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_MovementPathManagerAgentStaticAvoider

// @f4 0x14252eef0  bspathfinding/MovementAgent.h:166
namespace ns_AutoRegisterMovementAgentCreator_ctor_MovementPathManagerAgentStaticAvoider {
// Vtables stored into the object during construction.
extern void* AutoRegisterFactory_vftable_MovementPathManagerAgentStaticAvoider;
extern void* AutoRegisterMovementAgentCreator_vftable_MovementPathManagerAgentStaticAvoider;

FactoryBase* BSTSingletonImplicit_QInstance_MovementAgent(CreatorObject* object);
void BSTScatterTableBase_SetAtImpl_MovementAgent(void* subobject, void* manager, CreatorObject** owner);
void MovementAgent_RegisterSaveType(bool flag, void* manager);

// Constructs the creator: registers it with the factory manager
// under the factory vtable, then switches to the creator's own vtable and finishes the registration.
CreatorObject* AutoRegisterMovementAgentCreator_ctor_MovementPathManagerAgentStaticAvoider(CreatorObject* object, void* arIdentifier, bool aucSaveType)
{
    object->vtable = &AutoRegisterFactory_vftable_MovementPathManagerAgentStaticAvoider;
    CreatorObject* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_MovementAgent(object);
    BSTScatterTableBase_SetAtImpl_MovementAgent(&base->field_08, arIdentifier, &self);
    object->vtable = &AutoRegisterMovementAgentCreator_vftable_MovementPathManagerAgentStaticAvoider;
    MovementAgent_RegisterSaveType(aucSaveType, arIdentifier);
    return object;
}
}   // namespace ns_AutoRegisterMovementAgentCreator_ctor_MovementPathManagerAgentStaticAvoider

// @f4 0x14252ef60  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSPathingAvoidNode_BSTSmallArrayHeapAllocator_36_ctor {
extern "C" {
    void BSTArrayBase_ctor(void* param);
}

struct TargetObject {
    int32_t unk_field_0;
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint32_t unk_field_6;
};

TargetObject* BSTArray_BSPathingAvoidNode_BSTSmallArrayHeapAllocator_36_ctor(TargetObject* self) {
    self->unk_field_0 = static_cast<int32_t>(0x80000000);
    BSTArrayBase_ctor((uint8_t*)self + 0x30);
    return self;
}
}   // namespace ns_BSTArray_BSPathingAvoidNode_BSTSmallArrayHeapAllocator_36_ctor

// @f4 0x14252efa0  bscore/BSTSmallArray.inl:129
namespace ns_BSTSmallArray_BSPathingAvoidNode_1_ctor {
extern "C" {
    void BSTArrayBase_ctor(void* param);
}

struct TargetObject {
    int32_t unk_field_0;
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint32_t unk_field_6;
};

TargetObject* BSTSmallArray_BSPathingAvoidNode_1_ctor(TargetObject* self) {
    self->unk_field_0 = static_cast<int32_t>(0x80000000);
    BSTArrayBase_ctor((uint8_t*)self + 0x30);
    return self;
}
}   // namespace ns_BSTSmallArray_BSPathingAvoidNode_1_ctor

// @f4 0x14252f020  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSPathingAvoidNode_BSTSmallArrayHeapAllocator_36_dtor {
// BSTArray_BSPathingAvoidNode_BSTSmallArrayHeapAllocator_36_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_14252f020 {
    void* Data() { return (flags & 0x80000000) ? &local : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_14252f020 {
    void BSTArray_BSPathingAvoidNode_BSTSmallArrayHeapAllocator_36_dtor();

    SmallArrayAllocator_14252f020 allocator;  // 00
    BSTArrayBase              base;       // 30
};

void SmallArray_14252f020::BSTArray_BSPathingAvoidNode_BSTSmallArrayHeapAllocator_36_dtor()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_BSTArray_BSPathingAvoidNode_BSTSmallArrayHeapAllocator_36_dtor

// @f4 0x14252f070
namespace ns_BSTSmallArray_BSPathingAvoidNode_1_dtor {
// BSTSmallArray_BSPathingAvoidNode_1_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_14252f070 {
    void* Data() { return (flags & 0x80000000) ? &local : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_14252f070 {
    void BSTSmallArray_BSPathingAvoidNode_1_dtor();

    SmallArrayAllocator_14252f070 allocator;  // 00
    BSTArrayBase              base;       // 30
};

void SmallArray_14252f070::BSTSmallArray_BSPathingAvoidNode_1_dtor()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_BSTSmallArray_BSPathingAvoidNode_1_dtor

// @f4 0x14252f110
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MovementPathManagerAgentStaticAvoider {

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
//   AutoRegisterCreator<MovementPathManagerAgentStaticAvoider, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementAgent>* AutoRegisterCreator_MovementPathManagerAgentStaticAvoider_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* creator, uint32_t flags)
{
    creator->IBSTCreator<MovementAgent>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MovementPathManagerAgentStaticAvoider

// @f4 0x14252f160
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MovementPathManagerAgentStaticAvoider {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<MovementAgent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_MovementPathManagerAgentStaticAvoider(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::AutoRegisterFactory_scalar_deleting_dtor_MovementPathManagerAgentStaticAvoider(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MovementPathManagerAgentStaticAvoider

// @f4 0x14252f1b0
namespace ns_AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementPathManagerAgentStaticAvoider {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<MovementAgent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementPathManagerAgentStaticAvoider(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementPathManagerAgentStaticAvoider(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementPathManagerAgentStaticAvoider

// @f4 0x14252f200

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
//   BSTDerivedCreator<MovementPathManagerAgentStaticAvoider, MovementAgent>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementAgent>* BSTDerivedCreator_MovementPathManagerAgentStaticAvoider_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* creator, uint32_t flags)
{
    creator->IBSTCreator<MovementAgent>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}

// @f4 0x14252f250
namespace ns_IMovementQueryStaticAvoider_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void IMovementInterface_dtor(void* object);

// src: RTTI (IMovementQueryStaticAvoider, vtable slot 0 is its scalar deleting destructor)
class IMovementQueryStaticAvoider
{
public:
	virtual ~IMovementQueryStaticAvoider() { IMovementInterface_dtor(this); }

	void* IMovementQueryStaticAvoider_scalar_deleting_dtor(unsigned int flags);
};

void* IMovementQueryStaticAvoider::IMovementQueryStaticAvoider_scalar_deleting_dtor(unsigned int flags)
{
	this->IMovementQueryStaticAvoider::~IMovementQueryStaticAvoider();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_IMovementQueryStaticAvoider_scalar_deleting_dtor

// @f4 0x14252f2b0
namespace ns_IMovementSetStaticAvoider_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void IMovementInterface_dtor(void* object);

// src: RTTI (IMovementSetStaticAvoider, vtable slot 0 is its scalar deleting destructor)
class IMovementSetStaticAvoider
{
public:
	virtual ~IMovementSetStaticAvoider() { IMovementInterface_dtor(this); }

	void* IMovementSetStaticAvoider_scalar_deleting_dtor(unsigned int flags);
};

void* IMovementSetStaticAvoider::IMovementSetStaticAvoider_scalar_deleting_dtor(unsigned int flags)
{
	this->IMovementSetStaticAvoider::~IMovementSetStaticAvoider();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_IMovementSetStaticAvoider_scalar_deleting_dtor

// @f4 0x14252f310
namespace ns_MovementPathManagerAgentStaticAvoider_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void MovementPathManagerAgentStaticAvoider_dtor(void*, int);

void* MovementPathManagerAgentStaticAvoider_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    MovementPathManagerAgentStaticAvoider_dtor(apArg1, apArg2);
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
}   // namespace ns_MovementPathManagerAgentStaticAvoider_scalar_deleting_dtor

// @f4 0x14252f420  bscore/BSTArray.inl:731
extern const void* const BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_36_vftable[];

// src: REASONED grows the array using the allocator identified by RTTI and returns the new entry index.
uint32_t AppendInlineEntryOfSize24(uint8_t* fields) {
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields) & 0x7fffffff;
    const void* callback[] = {BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_36_vftable, fields};
    return reinterpret_cast<BSTArrayBase*>(fields + 0x30)->AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0x24);
}

// @f4 0x14252f460  bscore/BSTArray.inl:1188
// BSTArray_BSPathingAvoidNode_BSTSmallArrayHeapAllocator_36_Clear: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_14252f460 {
    void* Data() { return (flags & 0x80000000) ? &local : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
};

struct SmallArray_14252f460 {
    void BSTArray_BSPathingAvoidNode_BSTSmallArrayHeapAllocator_36_Clear(bool a_freeMemory);

    SmallArrayAllocator_14252f460 allocator;  // 00
    BSTArrayBase              base;       // 30
};

void SmallArray_14252f460::BSTArray_BSPathingAvoidNode_BSTSmallArrayHeapAllocator_36_Clear(bool a_freeMemory)
{
    if (allocator.Data()) {
        if (a_freeMemory) {
            allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        }
        base.size = 0;
    }
}

// @f4 0x14252f4b0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_MovementPathManagerAgentStaticAvoider {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class MovementAgent;

class MovementPathManagerAgentStaticAvoider;

template <class TDerived, class TBase> struct BSTDerivedCreator;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
MovementAgent* MovementPathManagerAgentStaticAvoider_ctor(void* memory);  // MovementPathManagerAgentStaticAvoider's constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<MovementPathManagerAgentStaticAvoider, MovementAgent>'s vtable, shared by the factory classes built on it). Makes a new MovementPathManagerAgentStaticAvoider on the
// engine heap for this creator.
MovementAgent* Create(BSTDerivedCreator<MovementPathManagerAgentStaticAvoider, MovementAgent>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xc8, 0, false);
    if (memory) {
        return MovementPathManagerAgentStaticAvoider_ctor(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_MovementPathManagerAgentStaticAvoider

// @f4 0x14252f500  bssystem/bstcreatefactory.h:111
#pragma push_macro("MovementAgent_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef MovementAgent_DESTRUCTOR_DECLARED
#define MovementAgent_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_MovementPathManagerAgentStaticAvoider(void*, MovementAgent* product)
{
    delete product;
}
#pragma pop_macro("MovementAgent_DESTRUCTOR_DECLARED")

// @f4 0x14252f520  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_BSPathingAvoidNode_BSTSmallArrayHeapAllocator_36_DestructItems()
{
}

// @f4 0x14252f530  bspathfinding/MovementError.h:66
struct Getter14252f530 {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    void* f28;
    int f30;
    unsigned char value34;
};

unsigned char MovementErrorTracker_QBuffering(Getter14252f530* self) {
    return self->value34;
}

// @f4 0x14252f540  bspathfinding/MovementError.h:212
namespace ns_MovementErrorTracker_QError {
struct MovementErrorTracker {
    char m_pad[0x20];
    float fTotalError;
    float QError();
};

float MovementErrorTracker::QError() { return fTotalError; }
}   // namespace ns_MovementErrorTracker_QError

// @f4 0x14252f550  bspathfinding/MovementError.h:233
struct MovementErrorTracker {
    char m_pad[0x28];
    float fTotalPredictedDisplacement;
    float QPredictedDisplacement();
};

float MovementErrorTracker::QPredictedDisplacement() { return fTotalPredictedDisplacement; }

// @f4 0x14252f560  bspathfinding/bspathingstreamhelper.h:239
namespace ns_BSPathingStream_Trait_Read_BSPathingAvoidNode {
struct BSPathingStreamRead
{
    virtual void Reset();
    virtual void ReadFloat(float* value);
    virtual void ReadFlags(uint32_t* value);
    virtual void ReadIndex(uint32_t* value);
    virtual void ReadCount(uint32_t* count);
};

struct Sample
{
    float values[9];
};

struct SampleBuffer
{
    uint32_t storageFlags;
    union
    {
        Sample* heap;
        Sample inlineSamples[1];
    };

    Sample* Data()
    {
        return (storageFlags & 0x80000000) ? inlineSamples : heap;
    }

    Sample& operator[](uint32_t index)
    {
        return Data()[index];
    }
};

bool BSTArray_BSPathingAvoidNode_BSTSmallArrayHeapAllocator_36_SetSize(SampleBuffer* samples, uint32_t count);
void BSPathingAvoidNode_Read(Sample* sample, BSPathingStreamRead* reader);

bool BSPathingStream_Trait_Read_BSPathingAvoidNode(BSPathingStreamRead* reader, SampleBuffer* arRetVal)
{
    uint32_t count;
    reader->ReadCount(&count);
    BSTArray_BSPathingAvoidNode_BSTSmallArrayHeapAllocator_36_SetSize(arRetVal, count);
    for (uint32_t index = 0; index < count; ++index)
        BSPathingAvoidNode_Read(&(*arRetVal)[index], reader);
    return true;
}
}   // namespace ns_BSPathingStream_Trait_Read_BSPathingAvoidNode

// @f4 0x14252f600  bspathfinding/bspathingstream.h:69
void BSPathingAvoidNode_Read(void *value, void *object);

bool BSPathingStream_Trait_BSPathingAvoidNode_Read(void *object, void *value) {
  BSPathingAvoidNode_Read(value, object);
  return true;
}

// @f4 0x14252f620  bscore/BSTArray.inl:380
namespace ns_BSTArray_BSPathingAvoidNode_BSTSmallArrayHeapAllocator_36_SetSize {
struct BSPathingAvoidNode;  // BSPathingAvoidNode

// The part of a small-buffer array block that does not depend on the buffer size.  src: modding community (Buffout 4 PDB)
class BSTSmallArrayHeapAllocatorCore {
public:
    // BSTSmallArrayHeapAllocatorCore::Allocate  // src: modding community (Buffout 4 PDB)
    bool BSTSmallArrayHeapAllocatorCore_Allocate(uint32_t count, uint32_t itemSize, uint32_t localSize);
    // BSTSmallArrayHeapAllocatorCore::Reallocate  // src: modding community (Buffout 4 PDB)
    bool BSTSmallArrayHeapAllocatorCore_Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize, uint32_t localSize);
};

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    bool Allocate(uint32_t count, uint32_t itemSize) { return BSTSmallArrayHeapAllocatorCore_Allocate(count, itemSize, LocalSize); }
    bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize)
    {
        return BSTSmallArrayHeapAllocatorCore_Reallocate(minCount, frontCount, shiftCount, backCount, itemSize, LocalSize);
    }

    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }
    // The items: the local storage while the flag is set, else the heap block.  src: reasoned
    void* GetData() { return (capacityAndFlag & 0x80000000) ? static_cast<void*>(localData) : heapData; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

// BSTArray<BSPathingAvoidNode, BSTSmallArrayHeapAllocator<36>>
struct BSPathingAvoidNodeArraySmall36 : BSTSmallArrayHeapAllocator<36>, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool BSPathingAvoidNodeArraySmall36::SetSize(uint32_t aiNewSize)
{
    bool result = true;
    if (aiNewSize == 0) {
        if (GetData()) {
            size = 0;
        }
    } else if (aiNewSize == size) {
        result = true;
    } else {
        uint32_t capacity = GetCapacity();
        if (aiNewSize > capacity) {
            if (capacity == 0) {
                result = Allocate(aiNewSize, 36  /* sizeof(BSPathingAvoidNode) */);
            } else {
                result = Reallocate(aiNewSize, size, 0, 0, 36  /* sizeof(BSPathingAvoidNode) */);
            }
        }
    }
    if (result) {
        size = aiNewSize;
    }
    return result;
}
}   // namespace ns_BSTArray_BSPathingAvoidNode_BSTSmallArrayHeapAllocator_36_SetSize

// @f4 0x14252f6d0  bspathfinding/bspathingstreamhelper.h:226
namespace ns_BSPathingStream_Trait_Write_BSPathingAvoidNode {
struct Element_14252f6d0
{
    char data[0x24];
};

class BSPathingStreamWrite
{
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void Reserve(uint32_t count);   // 0x20

    bool BSPathingStream_Trait_Write_BSPathingAvoidNode(void* array);
};

struct SmallArray_14252f6d0
{
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    uint32_t pad04;
    void* external;             // 0x08 (or inline storage)
    char inlineRest[0x30 - 0x10];
    uint32_t size;              // 0x30

};

void BSPathingAvoidNode_Write(Element_14252f6d0* element, BSPathingStreamWrite* stream) throw();

bool BSPathingStreamWrite::BSPathingStream_Trait_Write_BSPathingAvoidNode(void* arVal)
{
    SmallArray_14252f6d0* array = (SmallArray_14252f6d0*)arVal;
    uint32_t count = array->size;
    Reserve(count);
    for (uint32_t i = 0; i < count; ++i) {
        void* base = array->isLocal ? (void*)&array->external : array->external;
        BSPathingAvoidNode_Write(&((Element_14252f6d0*)base)[i], this);
    }
    return true;
}
}   // namespace ns_BSPathingStream_Trait_Write_BSPathingAvoidNode

// @f4 0x14252f760  bspathfinding/bspathingstream.h:64
namespace ns_BSPathingStream_Trait_BSPathingAvoidNode_Write {
// src: reasoned name

void BSPathingAvoidNode_Write(void*, void*);

bool BSPathingStream_Trait_BSPathingAvoidNode_Write(char* arStream, char* arVal)
{
    BSPathingAvoidNode_Write(arVal, arStream);
    return 1;
}
}   // namespace ns_BSPathingStream_Trait_BSPathingAvoidNode_Write

// @f4 0x142b3bbf0  bspathfinding/MovementPathManagerAgentStaticAvoider.cpp:66
namespace ns_init_IMovementQueryStaticAvoider_TypeString {
class BSFixedString;

extern BSFixedString IMovementQueryStaticAvoider_TypeString;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_IMovementQueryStaticAvoider_TypeString();

// src: The initializer's string literal supplies the name.
void InitializeIMovementQueryStaticAvoiderFixedString()
{
    BSFixedString_ctor_char(&IMovementQueryStaticAvoider_TypeString, "IMovementQueryStaticAvoider");
    atexit_atonexit(atexit_IMovementQueryStaticAvoider_TypeString);
}
}   // namespace ns_init_IMovementQueryStaticAvoider_TypeString

// @f4 0x142b3bc20  bspathfinding/MovementPathManagerAgentStaticAvoider.cpp:58
namespace ns_init_IMovementSetStaticAvoider_TypeString {
class BSFixedString;

extern BSFixedString IMovementSetStaticAvoider_TypeString;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_IMovementSetStaticAvoider_TypeString();
extern int atexit_atonexit(void (*cleanup)());

void init_IMovementSetStaticAvoider_TypeString()
{
    BSFixedString_ctor_char(&IMovementSetStaticAvoider_TypeString, "IMovementSetStaticAvoider");
    atexit_atonexit(atexit_IMovementSetStaticAvoider_TypeString);
}
}   // namespace ns_init_IMovementSetStaticAvoider_TypeString

// @f4 0x142b3bc50  bscore/bscoremath.h:47
extern float DEG_1_MovementPathManagerAgentStaticAvoider;
extern float real_41700000;
extern float DEG_15_MovementPathManagerAgentStaticAvoider;

void init_DEG_15_MovementPathManagerAgentStaticAvoider()
{
	DEG_15_MovementPathManagerAgentStaticAvoider = real_41700000 * DEG_1_MovementPathManagerAgentStaticAvoider;
}

// @f4 0x142b3bc70  bscore/bscoremath.h:44
namespace ns_init_DEG_1_MovementPathManagerAgentStaticAvoider {
extern float DEG_TO_RAD_MovementPathManagerAgentStaticAvoider;
extern float DEG_1_MovementPathManagerAgentStaticAvoider;

void init_DEG_1_MovementPathManagerAgentStaticAvoider()
{
    DEG_1_MovementPathManagerAgentStaticAvoider = DEG_TO_RAD_MovementPathManagerAgentStaticAvoider;
}
}   // namespace ns_init_DEG_1_MovementPathManagerAgentStaticAvoider

// @f4 0x142b3bc90  bscore/bscoremath.h:58
namespace ns_init_DEG_360_MovementPathManagerAgentStaticAvoider {
extern float DEG_1_MovementPathManagerAgentStaticAvoider;
extern float real_43b40000;
extern float DEG_360_MovementPathManagerAgentStaticAvoider;

void init_DEG_360_MovementPathManagerAgentStaticAvoider()
{
	DEG_360_MovementPathManagerAgentStaticAvoider = real_43b40000 * DEG_1_MovementPathManagerAgentStaticAvoider;
}
}   // namespace ns_init_DEG_360_MovementPathManagerAgentStaticAvoider

// @f4 0x142b3bdd0  bspathfinding/MovementPathManagerAgentStaticAvoider.cpp:43
namespace ns_init_bStaticAvoidanceTriggerMovementBlockedSC {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bStaticAvoidanceTriggerMovementBlockedSC;   // INISetting "bStaticAvoidanceTriggerMovementBlocked:Pathfinding"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bStaticAvoidanceTriggerMovementBlockedSC();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bStaticAvoidanceTriggerMovementBlocked:Pathfinding": registers it with the INISettingCollection.
// src: STRING "bStaticAvoidanceTriggerMovementBlocked:Pathfinding" (the key of the setting at bStaticAvoidanceTriggerMovementBlockedSC)
void InitINISetting_bStaticAvoidanceTriggerMovementBlocked_Pathfinding()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bStaticAvoidanceTriggerMovementBlockedSC);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_bStaticAvoidanceTriggerMovementBlockedSC);
}
}   // namespace ns_init_bStaticAvoidanceTriggerMovementBlockedSC

// @f4 0x142b3bf80  bspathfinding/MovementDefines.h:247
extern float DEG_15_MovementPathManagerAgentStaticAvoider;
extern float fMaxAngleToConsiderForwardC_MovementPathManagerAgentStaticAvoider;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementPathManagerAgentStaticAvoider()
{
    fMaxAngleToConsiderForwardC_MovementPathManagerAgentStaticAvoider = DEG_15_MovementPathManagerAgentStaticAvoider;
}

// @f4 0x142b3bfa0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_MovementPathManagerAgentStaticAvoider {
extern float DEG_1_MovementPathManagerAgentStaticAvoider;
extern float fSmallAngleS_MovementPathManagerAgentStaticAvoider;

void init_Movement_Constants_fSmallAngleS_MovementPathManagerAgentStaticAvoider()
{
    fSmallAngleS_MovementPathManagerAgentStaticAvoider = DEG_1_MovementPathManagerAgentStaticAvoider;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_MovementPathManagerAgentStaticAvoider

// @f4 0x142b3bfc0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MovementPathManagerAgentStaticAvoider {
extern float DEG_1_MovementPathManagerAgentStaticAvoider;
extern float fSmallAngleSpeedS_MovementPathManagerAgentStaticAvoider;

void init_Movement_Constants_fSmallAngleSpeedS_MovementPathManagerAgentStaticAvoider()
{
    fSmallAngleSpeedS_MovementPathManagerAgentStaticAvoider = DEG_1_MovementPathManagerAgentStaticAvoider;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MovementPathManagerAgentStaticAvoider

// @f4 0x142b3c050  bspathfinding/MovementPathManagerAgentStaticAvoider.cpp:45
namespace ns_init_fTotalTimePaddingC {

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_INISettingCollection_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting fTotalTimePaddingC;
void DestroyINISetting_fTotalTimePadding_Pathfinding();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fTotalTimePadding:Pathfinding"
void InitINISetting_fTotalTimePadding_Pathfinding()
{
    INISettingCollection::Register(&fTotalTimePaddingC, 0.5f);
    atexit_atonexit(DestroyINISetting_fTotalTimePadding_Pathfinding);
}
}   // namespace ns_init_fTotalTimePaddingC

// @f4 0x142c02e40
namespace ns_atexit_IMovementQueryStaticAvoider_TypeString {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IMovementQueryStaticAvoider_TypeString;
void BSFixedString_dtor(void *object);

void atexit_IMovementQueryStaticAvoider_TypeString() { BSFixedString_dtor(&IMovementQueryStaticAvoider_TypeString); }
}   // namespace ns_atexit_IMovementQueryStaticAvoider_TypeString

// @f4 0x142c02e50
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IMovementSetStaticAvoider_TypeString;
void BSFixedString_dtor(void *object);

void atexit_IMovementSetStaticAvoider_TypeString() { BSFixedString_dtor(&IMovementSetStaticAvoider_TypeString); }

// @f4 0x142c02e60
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_MovementAgent_vftable;
extern void* autoRegisterMovementPathManagerAgentStaticAvoider;

void atexit_autoRegisterMovementPathManagerAgentStaticAvoider()
{
    autoRegisterMovementPathManagerAgentStaticAvoider = &IBSTCreator_MovementAgent_vftable;
}

// @f4 0x142c02e70
namespace ns_atexit_bStaticAvoidanceTriggerMovementBlockedSC {


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* bStaticAvoidanceTriggerMovementBlockedSC;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bStaticAvoidanceTriggerMovementBlocked:Pathfinding" (the key of the setting at bStaticAvoidanceTriggerMovementBlockedSC)
void DestroyINISetting_bStaticAvoidanceTriggerMovementBlocked_Pathfinding()
{
	bStaticAvoidanceTriggerMovementBlockedSC = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&bStaticAvoidanceTriggerMovementBlockedSC));
	Setting_dtor(&bStaticAvoidanceTriggerMovementBlockedSC);
}
}   // namespace ns_atexit_bStaticAvoidanceTriggerMovementBlockedSC

// @f4 0x142c02eb0
namespace ns_atexit_fAcceptableErrorRatioC {


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* fAcceptableErrorRatioC;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fAcceptableErrorRatio:Pathfinding" (the key of the setting at fAcceptableErrorRatioC)
void DestroyINISetting_fAcceptableErrorRatio_Pathfinding()
{
	fAcceptableErrorRatioC = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fAcceptableErrorRatioC));
	Setting_dtor(&fAcceptableErrorRatioC);
}
}   // namespace ns_atexit_fAcceptableErrorRatioC

// @f4 0x142c02ef0


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* fDefaultAvoidNodeCostC;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fDefaultAvoidNodeCost:Pathfinding" (the key of the setting at fDefaultAvoidNodeCostC)
void DestroyINISetting_fDefaultAvoidNodeCost_Pathfinding()
{
	fDefaultAvoidNodeCostC = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fDefaultAvoidNodeCostC));
	Setting_dtor(&fDefaultAvoidNodeCostC);
}

// @f4 0x142c02f30
namespace ns_atexit_fDefaultStaticAvoidNodeRadiusSC {


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* fDefaultStaticAvoidNodeRadiusSC;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fDefaultStaticAvoidNodeRadius:Pathfinding" (the key of the setting at fDefaultStaticAvoidNodeRadiusSC)
void DestroyINISetting_fDefaultStaticAvoidNodeRadius_Pathfinding()
{
	fDefaultStaticAvoidNodeRadiusSC = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fDefaultStaticAvoidNodeRadiusSC));
	Setting_dtor(&fDefaultStaticAvoidNodeRadiusSC);
}
}   // namespace ns_atexit_fDefaultStaticAvoidNodeRadiusSC

// @f4 0x142c02f70
namespace ns_atexit_fTotalDisplacementThresholdRadiusMultC {


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* fTotalDisplacementThresholdRadiusMultC;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fTotalDisplacementThresholdRadiusMult:Pathfinding" (the key of the setting at fTotalDisplacementThresholdRadiusMultC)
void DestroyINISetting_fTotalDisplacementThresholdRadiusMult_Pathfinding()
{
	fTotalDisplacementThresholdRadiusMultC = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fTotalDisplacementThresholdRadiusMultC));
	Setting_dtor(&fTotalDisplacementThresholdRadiusMultC);
}
}   // namespace ns_atexit_fTotalDisplacementThresholdRadiusMultC

// @f4 0x142c02fb0
namespace ns_atexit_fTotalTimePaddingC {


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* fTotalTimePaddingC;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fTotalTimePadding:Pathfinding" (the key of the setting at fTotalTimePaddingC)
void DestroyINISetting_fTotalTimePadding_Pathfinding()
{
	fTotalTimePaddingC = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fTotalTimePaddingC));
	Setting_dtor(&fTotalTimePaddingC);
}
}   // namespace ns_atexit_fTotalTimePaddingC

// @f4 0x142c02ff0


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* fTotalTimeThresholdC;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fTotalTimeThreshold:Pathfinding" (the key of the setting at fTotalTimeThresholdC)
void DestroyINISetting_fTotalTimeThreshold_Pathfinding()
{
	fTotalTimeThresholdC = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fTotalTimeThresholdC));
	Setting_dtor(&fTotalTimeThresholdC);
}

// @f4 0x142c03030
namespace ns_atexit_MovementPathManagerAgentStaticAvoider_QClassAgentType_typeString {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char typeString_MovementPathManagerAgentStaticAvoider;
void BSFixedString_dtor(void *object);

void atexit_MovementPathManagerAgentStaticAvoider_QClassAgentType_typeString() { BSFixedString_dtor(&typeString_MovementPathManagerAgentStaticAvoider); }
}   // namespace ns_atexit_MovementPathManagerAgentStaticAvoider_QClassAgentType_typeString
