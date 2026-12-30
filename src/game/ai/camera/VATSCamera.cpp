// Functions of game/ai/camera/VATSCamera in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include "NiTransform.h"
#include <intrin.h>
#include "NiPoint3.h"
#include <xmmintrin.h>
#include <stdint.h>
#include "Actor.h"
#include <string.h>
#include <math.h>
#include "BSTArray.h"
#include <new>
#include "NiPointer.h"
#include "shared/Part.h"
#include "types/NiNode.h"

// @f4 0x14083dc80  game/ai/camera/VATSCamera.cpp:129
namespace ns_VATSCamera_BaseCamera_InitCameraRoot {

// A matrix row. Assignment goes through the by-value setter: the game copies the first component through a general
// register and the other three through SSE registers, which is how this forwarding compiles.
class __declspec(align(16)) NiPoint4
{
public:
    NiPoint4& operator=(const NiPoint4& src)
    {
        Set(src.x, src.y, src.z, src.w);
        return *this;
    }

    void Set(float fX, float fY, float fZ, float fW)
    {
        x = fX;
        y = fY;
        z = fZ;
        w = fW;
    }

    float x;
    float y;
    float z;
    float w;
};

class NiMatrix3
{
public:
    NiPoint4 m_pEntry[3];
};



class VATSCamera
{
public:
    struct StateOutput
    {
        NiMatrix3 Rotation;
        NiPoint3 Translation;
        float fFOV;
    };

    class BaseState;
    class IStateTransitionCallback;

    class BaseCamera
    {
    public:
        void InitCameraRoot(const NiPointer<NiNode>& aspRoot, const NiPoint3& arInitialPosition,
                            const NiMatrix3& arInitialRotation, float afInitialFOV);

        StateOutput CurrentStateData;
        StateOutput PrevStateData;
        BaseState* pCurrentState;
        IStateTransitionCallback* pStateTransitionCallback;
        NiPointer<NiNode> spRoot;
    };
};

// src: PC_PDB_2019 0x14083dc80
void VATSCamera::BaseCamera::InitCameraRoot(const NiPointer<NiNode>& aspRoot, const NiPoint3& arInitialPosition,
                                            const NiMatrix3& arInitialRotation, float afInitialFOV)
{
    spRoot = aspRoot;
    CurrentStateData.Translation = arInitialPosition;
    CurrentStateData.Rotation = arInitialRotation;
    CurrentStateData.fFOV = afInitialFOV;
    PrevStateData = CurrentStateData;
}
}   // namespace ns_VATSCamera_BaseCamera_InitCameraRoot

// @f4 0x14083ddf0  game/ai/camera/VATSCamera.cpp:143
namespace ns_VATSCamera_BaseCamera_SetCurrentState {
// addr: 0x14083ddf0
// src: public symbol name, PC_PDB_2019 0x14083ddf0

class BaseState;
struct LocalNiPoint3 {
    float x, y, z;
    LocalNiPoint3(const LocalNiPoint3& rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
    LocalNiPoint3& operator=(const LocalNiPoint3& rhs) { x = rhs.x; y = rhs.y; z = rhs.z; return *this; }
};
struct CameraVector {
    unsigned type;
    LocalNiPoint3 value;
    CameraVector& operator=(CameraVector src) { type = src.type; value = src.value; return *this; }
};
struct PosPoint {
    float x, y, z;
    PosPoint(const PosPoint& r) { y = r.y; x = r.x; z = r.z; }
    PosPoint& operator=(const PosPoint& r) { x = r.x; y = r.y; z = r.z; return *this; }
};
struct PosVec {
    unsigned type;
    PosPoint value;
    PosVec& operator=(PosVec s) { value.x = s.value.x; value.y = s.value.y; type = s.type; value.z = s.value.z; return *this; }
};
struct StateOutput {
    PosVec position;
    CameraVector target, rotation;
    float fieldOfView, roll, blend, distance;
};
struct IStateTransitionCallback {
    virtual ~IStateTransitionCallback();
    virtual void OnTransition();
};
class BaseCamera {
    StateOutput CurrentStateData, PrevStateData;
    BaseState* pCurrentState;
    IStateTransitionCallback* pStateTransitionCallback;
    void* spRoot;
    float fTransitionDurationSec, fTransitionElapsedSec;
    bool bApplyTransform, bStateFirstUpdate;
public:
    void VATSCamera_BaseCamera_SetCurrentState(BaseState* apState, float afTransitionSec);
};

void BaseCamera::VATSCamera_BaseCamera_SetCurrentState(BaseState* apState, float afTransitionSec) {
    if (pCurrentState) {
        PrevStateData = CurrentStateData;
        if (pStateTransitionCallback) pStateTransitionCallback->OnTransition();
    }
    fTransitionDurationSec = afTransitionSec;
    fTransitionElapsedSec = 0;
    pCurrentState = apState;
    bStateFirstUpdate = true;
}
}   // namespace ns_VATSCamera_BaseCamera_SetCurrentState

// @f4 0x14083def0  game/ai/camera/VATSCamera.cpp:40
namespace ns_VATSCamera_BaseCamera_ctor {
// src: reasoned layout for the three aligned rows of the rotation matrix
struct __declspec(align(16)) CameraRotation
{
    float rows[3][4];
};

extern const CameraRotation NiMatrix3_IDENTITY;
extern const NiPoint3 NiPoint3_ZERO;



namespace VATSCamera
{
class BaseState;
class IStateTransitionCallback;

// src: PC_PDB_2019, BaseCamera field types
struct StateOutput
{
    // src: reasoned names from the three aligned rotation rows and three position coordinates
    CameraRotation rotation;
    NiPoint3 position;
    uint32_t flags; // src: reasoned name for the zero-initialized camera output word

    StateOutput()
    {
        _mm_store_ps(rotation.rows[0], _mm_load_ps(NiMatrix3_IDENTITY.rows[0]));
        _mm_store_ps(rotation.rows[1], _mm_load_ps(NiMatrix3_IDENTITY.rows[1]));
        _mm_store_ps(rotation.rows[2], _mm_load_ps(NiMatrix3_IDENTITY.rows[2]));
        _mm_store_ss(&position.x, _mm_load_ss(&NiPoint3_ZERO.x));
        _mm_store_ss(&position.y, _mm_load_ss(&NiPoint3_ZERO.y));
        _mm_store_ss(&position.z, _mm_load_ss(&NiPoint3_ZERO.z));
        flags = 0;
    }
};

// src: PC_PDB_2019, BaseCamera layout
class BaseCamera
{
protected:
    BaseCamera();

    StateOutput CurrentStateData;
    StateOutput PrevStateData;
    BaseState* pCurrentState;
    IStateTransitionCallback* pStateTransitionCallback;
    NiPointer<NiNode> spRoot;
    float fTransitionDurationSec;
    float fTransitionElapsedSec;
    bool bApplyTransform;
    bool bStateFirstUpdate;
};
}

// src: PC_PDB_2019 0x14083def0
VATSCamera::BaseCamera::BaseCamera()
    : pCurrentState(nullptr),
      pStateTransitionCallback(nullptr),
      fTransitionDurationSec(0.0f),
      fTransitionElapsedSec(0.0f),
      bApplyTransform(true),
      bStateFirstUpdate(false)
{
}
}   // namespace ns_VATSCamera_BaseCamera_ctor

// @f4 0x14083dfc0  game/ai/camera/VATSCamera.cpp:44
// src: reasoned name. A reference-counted object (NiRefObject-style: count at +8, vtable slot 1 frees it).
class CountedAt90 {
public:
    virtual ~CountedAt90();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: reasoned name. An object holding a counted reference at +0x90.
struct HolderAt90 {
    char unk00[0x90];
    CountedAt90* object;  // 90
};

// src: reasoned name (a member release, written out). Releases the counted reference at +0x90.
void VATSCamera_BaseCamera_dtor(HolderAt90* holder)
{
    CountedAt90* held = holder->object;
    if (held && _InterlockedDecrement(&held->refCount) == 0) {
        held->DeleteThis();
    }
}

// @f4 0x14083dff0  game/ai/camera/VATSCamera.cpp:174
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
void VATSCamera_BaseCamera_ctor();
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
uint64_t MemoryManager_Allocate(uint64_t, uint64_t, uint64_t, uint64_t);
void VATSCamera_LookAtCameraState_ctor(uint64_t);
void VATSCamera_StationaryCameraState_ctor(uint64_t);
void VATSCamera_ActorLookCameraState_ctor(uint64_t);

int64_t VATSCamera_Camera_ctor(int64_t self)

{
  int64_t allocate;

  VATSCamera_BaseCamera_ctor();
  if (MemoryManager_Instance_uiinitFence != 2) {
    MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(reinterpret_cast<uintptr_t>(&MemoryManager_Instance_uiinitFence)));
  }
  allocate = MemoryManager_Allocate((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(0x250),(uint64_t)(0),(uint64_t)(0));
  if (allocate != 0) {
    VATSCamera_LookAtCameraState_ctor((uint64_t)(allocate));
    VATSCamera_StationaryCameraState_ctor((uint64_t)(allocate + 0x140));
    VATSCamera_ActorLookCameraState_ctor((uint64_t)(allocate + 0x1b0));
    *(int64_t *)(self + 0xb0) = allocate;
    return self;
  }
  *(uint64_t *)(self + 0xb0) = 0;
  return self;
}

// @f4 0x14083e0a0  game/ai/camera/VATSCamera.cpp:180
namespace ns_VATSCamera_Camera_dtor {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

struct NiRefObject
{
    virtual void Slot0();
    virtual void DeleteThis();
    volatile long refCount;
};

namespace VATSCamera {

class LookAtCameraState
{
public:
    virtual ~LookAtCameraState() throw();
    char pad08[0x138];
};

class BaseState
{
public:
    virtual ~BaseState() throw();
    char pad08[0x68];
};

class ActorLookCameraState
{
public:
    virtual ~ActorLookCameraState() throw();
    char pad08[0x68];
};

struct CameraData
{
    static void operator delete(void* memory)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
    }

    LookAtCameraState lookAt;           // 0x000
    BaseState base;                     // 0x140
    ActorLookCameraState actorLook;     // 0x1b0
};

class BaseCamera
{
public:
    char pad00[0x90];
    NiRefObject* spRef;             // 0x90
    char pad98[0x18];
};

class Camera : public BaseCamera
{
public:
    ~Camera() throw();

    CameraData* pData;                  // 0xb0
};

// src: PC_PDB_2019 0x14083e0a0
Camera::~Camera() throw()
{
    delete pData;
    pData = 0;
    NiRefObject* ref = spRef;
    if (ref && AtomicDecrement(&ref->refCount) == 0)
        ref->DeleteThis();
}

}
}   // namespace ns_VATSCamera_Camera_dtor

// @f4 0x14083e140  game/ai/camera/VATSCamera.cpp:186
// src: reasoned name. An object with a void* field at +0xb0.
struct FieldHolder_ptr_b0 {
    char unk00[0xb0];
    void* field;  // b0
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* VATSCamera_Camera_GetState_VATSCamera_LookAtCameraState(const FieldHolder_ptr_b0* holder)
{
    return holder->field;
}

// @f4 0x14083e150  game/ai/camera/VATSCamera.cpp:187
namespace ns_VATSCamera_Camera_GetState_VATSCamera_StationaryCameraState {

struct CameraData {
    uint64_t unk00;  // 00
    uint64_t LookAtState_Mods_pBuffer;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t LookAtState_spLookAtTarget;  // 20
    uint64_t LookAtState_spLookAtPart;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t LookAtState_LookAtRefrData_spTarget;  // 60
    uint64_t LookAtState_LookAtRefrData_rPositionSpring;  // 68
    uint64_t LookAtState_LookAtRefrData_rMaxExtentSpring;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t LookAtState_CopyStateMod_rData;  // F0
    uint64_t unkF8;  // F8
    uint64_t LookAtState_LookAtRefrMod_rData;  // 100
    uint64_t unk108;  // 108
    uint64_t LookAtState_LookAtObjMod_rData;  // 110
    uint64_t unk118;  // 118
    uint64_t LookAtState_RotationSpringMod_rData;  // 120
    uint64_t unk128;  // 128
    uint64_t LookAtState_FOVSpringMod_rData;  // 130
    uint64_t unk138;  // 138
    Part part;  // 140
};

struct Camera {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t pCurrentState;  // 80
    uint64_t pStateTransitionCallback;  // 88
    uint64_t spRoot;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    CameraData* inner;  // B0

    Part* VATSCamera_Camera_GetState_VATSCamera_StationaryCameraState();
};

Part* Camera::VATSCamera_Camera_GetState_VATSCamera_StationaryCameraState()
{
    return &inner->part;
}
}   // namespace ns_VATSCamera_Camera_GetState_VATSCamera_StationaryCameraState

// @f4 0x14083e170  game/ai/camera/VATSCamera.cpp:188
namespace ns_VATSCamera_Camera_GetState_VATSCamera_ActorLookCameraState {

struct CameraData {
    uint64_t unk00;  // 00
    uint64_t LookAtState_Mods_pBuffer;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t LookAtState_spLookAtTarget;  // 20
    uint64_t LookAtState_spLookAtPart;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t LookAtState_LookAtRefrData_spTarget;  // 60
    uint64_t LookAtState_LookAtRefrData_rPositionSpring;  // 68
    uint64_t LookAtState_LookAtRefrData_rMaxExtentSpring;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t LookAtState_CopyStateMod_rData;  // F0
    uint64_t unkF8;  // F8
    uint64_t LookAtState_LookAtRefrMod_rData;  // 100
    uint64_t unk108;  // 108
    uint64_t LookAtState_LookAtObjMod_rData;  // 110
    uint64_t unk118;  // 118
    uint64_t LookAtState_RotationSpringMod_rData;  // 120
    uint64_t unk128;  // 128
    uint64_t LookAtState_FOVSpringMod_rData;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t StayAtState_Mods_pBuffer;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t StayAtState_CopyStateMod_rData;  // 1A8
    Part part;  // 1B0
};

struct Camera {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t pCurrentState;  // 80
    uint64_t pStateTransitionCallback;  // 88
    uint64_t spRoot;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    CameraData* inner;  // B0

    Part* VATSCamera_Camera_GetState_VATSCamera_ActorLookCameraState();
};

Part* Camera::VATSCamera_Camera_GetState_VATSCamera_ActorLookCameraState()
{
    return &inner->part;
}
}   // namespace ns_VATSCamera_Camera_GetState_VATSCamera_ActorLookCameraState

// @f4 0x14083e180
namespace ns_VATSCamera_CameraData_ctor {
// src: reasoned name. A record of three parts.
struct CameraData {
    void* part0;  // 0
    char unk8[0x138];
    void* part140;  // 140
    char unk148[0x68];
    void* part1b0;  // 1b0
};

void VATSCamera_StationaryCameraState_ctor(void* part);  // constructs one part
void VATSCamera_LookAtCameraState_ctor(void* part);  // constructs one part
void VATSCamera_ActorLookCameraState_ctor(void* part);  // constructs one part

// src: reasoned name (one instance of a constructor, written out as a free function). Constructs the three parts and returns the record.
CameraData* VATSCamera_CameraData_ctor(CameraData* record)
{
    VATSCamera_LookAtCameraState_ctor(&record->part0);
    VATSCamera_StationaryCameraState_ctor(&record->part140);
    VATSCamera_ActorLookCameraState_ctor(&record->part1b0);
    return record;
}
}   // namespace ns_VATSCamera_CameraData_ctor

// @f4 0x14083e250
namespace ns_VATSCamera_CameraData_dtor {
// src: reasoned name. A record of three parts.
struct CameraData {
    void* part0;  // 0
    char unk8[0x138];
    void* part140;  // 140
    char unk148[0x68];
    void* part1b0;  // 1b0
};

void VATSCamera_BaseState_dtor(void* part);  // destroys one part
void VATSCamera_LookAtCameraState_dtor(void* part);  // destroys one part
void VATSCamera_ActorLookCameraState_dtor(void* part);  // destroys one part

// src: reasoned name (one instance of a destructor, written out as a free function). Destroys the three parts, last first.
void VATSCamera_CameraData_dtor(CameraData* record)
{
    VATSCamera_ActorLookCameraState_dtor(&record->part1b0);
    VATSCamera_BaseState_dtor(&record->part140);
    VATSCamera_LookAtCameraState_dtor(&record->part0);
}
}   // namespace ns_VATSCamera_CameraData_dtor

// @f4 0x14083e290
namespace ns_VATSCamera_StateOutput_operator_assign {
// A matrix row. Assignment goes through the by-value setter: the game copies the first component through a general
// register and the other three through SSE registers, which is how this forwarding compiles.
class NiPoint4
{
public:
    NiPoint4& operator=(const NiPoint4& src)
    {
        Set(src.x, src.y, src.z, src.w);
        return *this;
    }

    void Set(float fX, float fY, float fZ, float fW)
    {
        x = fX;
        y = fY;
        z = fZ;
        w = fW;
    }

    float x;
    float y;
    float z;
    float w;
};

class NiMatrix3
{
public:
    NiPoint4 m_pEntry[3];
};


class VATSCamera
{
public:
    struct StateOutput
    {
        StateOutput& operator=(const StateOutput& __that);

        NiMatrix3 Rotation;
        NiPoint3 Translation;
        float fFOV;
    };
};

// src: PC_PDB_2019 0x14083e290
VATSCamera::StateOutput& VATSCamera::StateOutput::operator=(const StateOutput& __that)
{
    Rotation = __that.Rotation;
    Translation = __that.Translation;
    fFOV = __that.fFOV;
    return *this;
}
}   // namespace ns_VATSCamera_StateOutput_operator_assign

// @f4 0x14083e320
namespace ns_VATSCamera_CameraData_scalar_deleting_dtor {
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t      MemoryManager_Instance_uiinitFence; // 2 once the heap is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state) throw();
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned) throw();

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

void VATSCamera_ActorLookCameraState_dtor(void* member) throw(); // destroys the member at 0x1B0
void VATSCamera_BaseState_dtor(void* member) throw(); // destroys the member at 0x140

// src: reasoned
struct CameraData
{
    CameraData* VATSCamera_CameraData_scalar_deleting_dtor(uint32_t flags);

    uint8_t base[0x140];      // 0x000, the base class part
    uint8_t member140[0x70];  // 0x140
    uint8_t member1B0[0x10];  // 0x1B0
};

void VATSCamera_LookAtCameraState_dtor(CameraData* object) throw(); // base class destructor

// Scalar deleting destructor: destroys the members and the base part, then frees the block when asked.
CameraData* CameraData::VATSCamera_CameraData_scalar_deleting_dtor(uint32_t flags)
{
    VATSCamera_ActorLookCameraState_dtor(member1B0);
    VATSCamera_BaseState_dtor(member140);
    VATSCamera_LookAtCameraState_dtor(this);
    if (flags & 1)
    {
        MemoryManager_Deallocate(&MemoryManager::GetSingleton(), this, false);
    }
    return this;
}
}   // namespace ns_VATSCamera_CameraData_scalar_deleting_dtor

// @f4 0x142a6f680  bscore/bscoremath.h:47
extern float DEG_1_VATSCamera;
extern float DEG_15_VATSCamera;

// Derives one global setting from another at startup.
void init_DEG_15_VATSCamera()
{
    DEG_15_VATSCamera = DEG_1_VATSCamera * 15.0f;
}

// @f4 0x142a6f6a0  bscore/bscoremath.h:44
extern float DEG_TO_RAD_VATSCamera;
extern float DEG_1_VATSCamera;

void init_DEG_1_VATSCamera()
{
    DEG_1_VATSCamera = DEG_TO_RAD_VATSCamera;
}

// @f4 0x142a6f6c0  bspathfinding/MovementDefines.h:247
extern float DEG_15_VATSCamera;
extern float fMaxAngleToConsiderForwardC_VATSCamera;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_VATSCamera()
{
    fMaxAngleToConsiderForwardC_VATSCamera = DEG_15_VATSCamera;
}

// @f4 0x142a6f6e0  bspathfinding/MovementDefines.h:205
extern float DEG_1_VATSCamera;
extern float fSmallAngleS_VATSCamera;

void init_Movement_Constants_fSmallAngleS_VATSCamera()
{
    fSmallAngleS_VATSCamera = DEG_1_VATSCamera;
}

// @f4 0x142a6f700  bspathfinding/MovementDefines.h:208
extern float DEG_1_VATSCamera;
extern float fSmallAngleSpeedS_VATSCamera;

void init_Movement_Constants_fSmallAngleSpeedS_VATSCamera()
{
    fSmallAngleSpeedS_VATSCamera = DEG_1_VATSCamera;
}
