// Functions of bsaudio/xaudio2/BSXAudio2AudioListener in the original source (src: PDB 1.10.155).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <atomic>
#include <intrin.h>
#include <emmintrin.h>
#include "NiPoint3.h"
#include "types/X3DAUDIO_CONE.h"
#include "types/_D3DVECTOR.h"
#include "types/X3DAUDIO_LISTENER.h"

// @f4 0x141af5580  bsaudio/xaudio2/BSXAudio2AudioListener.cpp:18
namespace ns_BSXAudio2AudioListener_ctor {
extern "C" void BSAudioListener_ctor(void* self);
extern "C" void* BSXAudio2AudioListener_vftable;

struct BSXAudio2AudioListener {
    void* vtable;
    uint64_t unk08[8];
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint32_t X3DListener_Position_z;
    uint32_t X3DListener_Velocity_x;
    uint64_t unk70;
    uint64_t X3DListener_pCone;
};

extern "C" BSXAudio2AudioListener* BSXAudio2AudioListener_ctor(BSXAudio2AudioListener* self)
{
    BSAudioListener_ctor(self);
    self->vtable = &BSXAudio2AudioListener_vftable;
    self->unk48 = 0x3F800000ULL;
    self->X3DListener_pCone = 0;
    self->unk60 = 0;
    self->X3DListener_Position_z = 0;
    self->unk50 = 0;
    self->unk58 = 0x3F800000ULL;
    return self;
}
}   // namespace ns_BSXAudio2AudioListener_ctor

// @f4 0x141af55f0  bsaudio/xaudio2/BSXAudio2AudioListener.cpp:40
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_BSXAudio2AudioListener_SetPosition {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

extern "C" __declspec(dllimport) unsigned __int64 __stdcall GetTickCount64();
extern const float fSecondsPerMillisecondC_BSXAudio2AudioListener; // fSecondsPerMillisecondC



class BSAudioListener {
public:
    virtual ~BSAudioListener();
    virtual void SetPosition(const NiPoint3& arNewPosition);

    NiPoint3 kPosition;
    NiPoint3 kForward;
    NiPoint3 kUp;
    NiPoint3 kVelocity;
    unsigned __int64 uiLastUpdateTime;
    unsigned int fVelocity;
};

class BSXAudio2AudioListener : public BSAudioListener {
public:
    virtual void SetPosition(const NiPoint3& arNewPosition);

    X3DAUDIO_LISTENER X3DListener;
};

// Q14: passing X3DAUDIO_VECTOR& keeps the trailing uiLastUpdateTime store after the branch.
static inline void SetX3DVector(_D3DVECTOR& arDst, float fX, float fY, float fZ) {
    arDst.x = fX;
    arDst.y = fZ;
    arDst.z = fY;
}

// src: PC_PDB_2019 0x141af55f0
void BSXAudio2AudioListener::SetPosition(const NiPoint3& arNewPosition) {
    unsigned __int64 uiNow = GetTickCount64();
    NiPoint3 kOldPosition(X3DListener.Position.x, X3DListener.Position.y, X3DListener.Position.z);
    kPosition = arNewPosition;
    X3DListener.Position.x = arNewPosition.x;
    X3DListener.Position.y = arNewPosition.z;
    X3DListener.Position.z = arNewPosition.y;
    float fElapsed = static_cast<float>(uiNow - uiLastUpdateTime) * fSecondsPerMillisecondC_BSXAudio2AudioListener;
    if (fElapsed > 0.0f) {
        NiPoint3 kNewPosition(X3DListener.Position.x, X3DListener.Position.y, X3DListener.Position.z);
        kNewPosition -= kOldPosition;
        float fInvElapsed = 1.0f / fElapsed;
        float fVelX = kNewPosition.x * fInvElapsed;
        float fVelY = kNewPosition.y * fInvElapsed;
        fInvElapsed *= kNewPosition.z; // Q14: coalesce Z velocity into the reciprocal register
        kVelocity.x = fVelX;
        kVelocity.y = fVelY;
        kVelocity.z = fInvElapsed;
        SetX3DVector(X3DListener.Velocity, fVelX, fVelY, fInvElapsed);
    }
    uiLastUpdateTime = uiNow;
}
}   // namespace ns_BSXAudio2AudioListener_SetPosition
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x141af56e0  bsaudio/xaudio2/BSXAudio2AudioListener.cpp:69
struct Arg1;
struct Object;
struct Arg2;

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
};

struct Object
{
	char pad00[0x14];
	unsigned int u14;
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
	unsigned int u24;
	unsigned int u28;
	char pad2c[0x1c];
	unsigned int u48;
	unsigned int u4c;
	unsigned int u50;
	unsigned int u54;
	unsigned int u58;
	unsigned int u5c;
};

struct Arg2
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
};

void BSXAudio2AudioListener_SetOrientation(Object* apThis, Arg1* apArg1, Arg2* apArg2)
{
	apThis->u14 = apArg1->u0;
	apThis->u18 = apArg1->u4;
	apThis->u1c = apArg1->u8;
	apThis->u20 = apArg2->u0;
	apThis->u24 = apArg2->u4;
	apThis->u28 = apArg2->u8;
	apThis->u48 = apArg1->u0;
	apThis->u4c = apArg1->u8;
	apThis->u50 = apArg1->u4;
	apThis->u54 = apArg2->u0;
	apThis->u58 = apArg2->u8;
	unsigned int v0 = apArg2->u4;
	apThis->u5c = v0;
}

// @f4 0x141af5730  sdk/directx/include/d3dx9math.inl:303
// src: reasoned; three floats
struct Point {
    float x;
    float y;
    float z;
};

// src: reasoned; sets the three coordinates and returns the point. Name unknown.
Point* D3DXVECTOR3_ctor(Point* point, float x, float y, float z)
{
    point->x = x;
    point->y = y;
    point->z = z;
    return point;
}

// @f4 0x141af5750  sdk/directx/include/d3dx9math.inl:336
struct Vector3 { float x,y,z; Vector3& D3DXVECTOR3_operator_sub_assign(const Vector3& other); };
Vector3& Vector3::D3DXVECTOR3_operator_sub_assign(const Vector3& other) { x -= other.x; y -= other.y; z -= other.z; return *this; }

// @f4 0x141af5780  sdk/directx/include/d3dx9math.inl:354
struct Point3 { float x,y,z; Point3& D3DXVECTOR3_operator_div_assign(float divisor); };
// Scales each component by the reciprocal divisor.
Point3& Point3::D3DXVECTOR3_operator_div_assign(float divisor) { float reciprocal=1.0f/divisor; x*=reciprocal; y*=reciprocal; z*=reciprocal; return *this; }

// @f4 0x141af57c0
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AVBSAudioListener@@)
class BSAudioListener {
public:
    virtual ~BSAudioListener() {}
};

// src: RTTI (.?AVBSXAudio2AudioListener@@)
class BSXAudio2AudioListener : public BSAudioListener {
public:
    virtual ~BSXAudio2AudioListener() {}
};

// src: RTTI (slot 0 of BSXAudio2AudioListener's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSXAudio2AudioListener* object, unsigned int flags)
{
    object->BSXAudio2AudioListener::~BSXAudio2AudioListener();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
