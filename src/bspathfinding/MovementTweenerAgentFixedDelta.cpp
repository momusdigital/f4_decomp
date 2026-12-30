// Functions of bspathfinding/MovementTweenerAgentFixedDelta in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include <stdint.h>
#include "NiPoint3.h"
#include "MemoryManager.h"
#include "shared/CreatorObject.h"
#include "shared/DispatchObject.h"
#include "shared/FactoryBase.h"
#include "shared/IMovementQueryTweenerState.h"
#include "shared/IMovementSetCorrectionData.h"
#include "shared/MovementAgent.h"
#include "shared/IMovementControllerRegisterInterface.h"
#include "BSFixedString.h"
#include "shared/BSTDerivedCreator.h"
#include "fields/MovementTweenerAgentFixedDelta.h"
#include "IMovementState.h"

// @f4 0x1424f7ec0  bspathfinding/MovementTweenerAgentFixedDelta.cpp:53
namespace ns_IMovementSetCorrectionData_dtor {
extern const char IMovementSetCorrectionData_vftable[];
void IMovementInterface_dtor(DispatchObject* self);

void IMovementSetCorrectionData_dtor(DispatchObject* self)
{
    self->dispatch = IMovementSetCorrectionData_vftable;
    IMovementInterface_dtor(self);
}
}   // namespace ns_IMovementSetCorrectionData_dtor

// @f4 0x1424f7ee0  bspathfinding/MovementTweenerAgentFixedDelta.cpp:58
namespace ns_IMovementQueryTweenerState_dtor {
extern const char IMovementQueryTweenerState_vftable[];
void IMovementInterface_dtor(DispatchObject* self);

void IMovementQueryTweenerState_dtor(DispatchObject* self)
{
    self->dispatch = IMovementQueryTweenerState_vftable;
    IMovementInterface_dtor(self);
}
}   // namespace ns_IMovementQueryTweenerState_dtor

// @f4 0x1424f7f00  bspathfinding/MovementTweenerAgentFixedDelta.cpp:76
namespace ns_MovementTweenerAgentFixedDelta_ctor {
extern uint8_t MovementTweenerAgentFixedDelta_vftable_MovementAgent[];
extern uint8_t MovementTweenerAgentFixedDelta_vftable_IMovementTweenerAgent[];
extern uint8_t MovementTweenerAgentFixedDelta_vftable_IMovementSetCorrectionData[];
extern uint8_t MovementTweenerAgentFixedDelta_vftable_IMovementQueryTweenerState[];
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
extern void MovementTweenerAgent_ctor(void);

uint64_t * MovementTweenerAgentFixedDelta_ctor(uint64_t *self)
{
  MovementTweenerAgent_ctor();
  *self = reinterpret_cast<uint64_t>(MovementTweenerAgentFixedDelta_vftable_MovementAgent);
  self[3] = reinterpret_cast<uint64_t>(MovementTweenerAgentFixedDelta_vftable_IMovementTweenerAgent);
  self[4] = reinterpret_cast<uint64_t>(MovementTweenerAgentFixedDelta_vftable_IMovementSetCorrectionData);
  self[5] = reinterpret_cast<uint64_t>(MovementTweenerAgentFixedDelta_vftable_IMovementQueryTweenerState);
  self[6] = 0;
  *(float *)(self + 7) = NiPoint3_ZERO;
  ((fields::MovementTweenerAgentFixedDelta *)self)->NormalizedTranslation_y = NiPoint3_ZERO_y;
  *(float *)(self + 8) = NiPoint3_ZERO_z;
  ((fields::MovementTweenerAgentFixedDelta *)self)->StartVelocity_x = NiPoint3_ZERO;
  *(float *)(self + 9) = NiPoint3_ZERO_y;
  ((fields::MovementTweenerAgentFixedDelta *)self)->StartVelocity_z = NiPoint3_ZERO_z;
  *(float *)(self + 10) = NiPoint3_ZERO;
  ((fields::MovementTweenerAgentFixedDelta *)self)->EndVelocity_y = NiPoint3_ZERO_y;
  *(float *)(self + 0xb) = NiPoint3_ZERO_z;
  ((fields::MovementTweenerAgentFixedDelta *)self)->NormalizedRotation_x = NiPoint3_ZERO;
  *(float *)(self + 0xc) = NiPoint3_ZERO_y;
  ((fields::MovementTweenerAgentFixedDelta *)self)->NormalizedRotation_z = NiPoint3_ZERO_z;
  *(float *)(self + 0xd) = NiPoint3_ZERO;
  ((fields::MovementTweenerAgentFixedDelta *)self)->StartRotSpeed_y = NiPoint3_ZERO_y;
  *(float *)(self + 0xe) = NiPoint3_ZERO_z;
  ((fields::MovementTweenerAgentFixedDelta *)self)->EndRotSpeed_x = NiPoint3_ZERO;
  *(float *)(self + 0xf) = NiPoint3_ZERO_y;
  ((fields::MovementTweenerAgentFixedDelta *)self)->EndRotSpeed_z = NiPoint3_ZERO_z;
  self[0x10] = 0;
  self[0x11] = 0;
  *(uint32_t *)(self + 0x12) = 0;
  self[0x13] = 0;
  return self;
}
}   // namespace ns_MovementTweenerAgentFixedDelta_ctor

// @f4 0x1424f8060  bspathfinding/MovementTweenerAgentFixedDelta.cpp:82
namespace ns_MovementTweenerAgentFixedDelta_dtor {
uint64_t IMovementInterface_dtor(uint64_t);
uint64_t MovementTweenerAgent_dtor(uint64_t);
class IMovementControllerRegisterInterface {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t UnregisterInterface(uint64_t) = 0;
};
class DispatchInterface_67 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t UnregisterInterface(uint64_t) = 0;
};

extern unsigned char MovementTweenerAgentFixedDelta_vftable_MovementAgent[];
extern unsigned char MovementTweenerAgentFixedDelta_vftable_IMovementTweenerAgent[];
extern unsigned char MovementTweenerAgentFixedDelta_vftable_IMovementSetCorrectionData[];
extern unsigned char MovementTweenerAgentFixedDelta_vftable_IMovementQueryTweenerState[];
extern unsigned char IMovementQueryTweenerState_vftable[];
extern unsigned char IMovementSetCorrectionData_vftable[];
extern unsigned char IMovementSetCorrectionData_TypeString[];
extern unsigned char IMovementQueryTweenerState_TypeString[];

uint64_t MovementTweenerAgentFixedDelta_dtor(uint64_t self)
{
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(MovementTweenerAgentFixedDelta_vftable_MovementAgent);
    *reinterpret_cast<uint64_t*>(self + 0x18) = reinterpret_cast<uintptr_t>(MovementTweenerAgentFixedDelta_vftable_IMovementTweenerAgent);
    *reinterpret_cast<uint64_t*>(self + 0x20) = reinterpret_cast<uintptr_t>(MovementTweenerAgentFixedDelta_vftable_IMovementSetCorrectionData);
    *reinterpret_cast<uint64_t*>(self + 0x28) = reinterpret_cast<uintptr_t>(MovementTweenerAgentFixedDelta_vftable_IMovementQueryTweenerState);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(self + 0x98);
    if (value5 == 0) {
        *reinterpret_cast<uint64_t*>(self + 0x28) = reinterpret_cast<uintptr_t>(IMovementQueryTweenerState_vftable);
        const uint64_t callResult1 = IMovementInterface_dtor(self + 0x28);
        *reinterpret_cast<uint64_t*>(self + 0x20) = reinterpret_cast<uintptr_t>(IMovementSetCorrectionData_vftable);
        const uint64_t callResult2 = IMovementInterface_dtor(self + 0x20);
        return MovementTweenerAgent_dtor(self);
    }
    const uint64_t callResult1 = reinterpret_cast<IMovementControllerRegisterInterface*>(value5)->UnregisterInterface(reinterpret_cast<uintptr_t>(IMovementSetCorrectionData_TypeString));
    const uint64_t value8 = *reinterpret_cast<const uint64_t*>(self + 0x98);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface_67*>(value8)->UnregisterInterface(reinterpret_cast<uintptr_t>(IMovementQueryTweenerState_TypeString));
    *reinterpret_cast<uint64_t*>(self + 0x98) = 0;
    *reinterpret_cast<uint64_t*>(self + 0x28) = reinterpret_cast<uintptr_t>(IMovementQueryTweenerState_vftable);
    IMovementInterface_dtor(self + 0x28);
    *reinterpret_cast<uint64_t*>(self + 0x20) = reinterpret_cast<uintptr_t>(IMovementSetCorrectionData_vftable);
    IMovementInterface_dtor(self + 0x20);
    return MovementTweenerAgent_dtor(self);
}
}   // namespace ns_MovementTweenerAgentFixedDelta_dtor

// @f4 0x1424f8120  bspathfinding/MovementTweenerAgentFixedDelta.cpp:89
namespace ns_MovementTweenerAgentFixedDelta_Activate {
class MovementTweenerAgentFixedDelta;

struct IMovementState {
    virtual void Unused0();
    virtual uint32_t GetValue();
};

// src: RTTI (slot 6 of MovementTweenerAgentFixedDelta's vtable); the function's name is not known. Caches the value the object at +0x10
// reports (its second virtual function) in the 32-bit member at +0x34.
void MovementTweenerAgentFixedDelta_Activate(MovementTweenerAgentFixedDelta* object)
{
    char* bytes = reinterpret_cast<char*>(object);
    *reinterpret_cast<uint32_t*>(bytes + 0x34) = (*reinterpret_cast<IMovementState**>(bytes + 0x10))->GetValue();
}
}   // namespace ns_MovementTweenerAgentFixedDelta_Activate

// @f4 0x1424f8150  bspathfinding/MovementTweenerAgentFixedDelta.cpp:102
namespace ns_MovementTweenerAgentFixedDelta_Init {
// A point or vector of three floats.
struct NiPoint3
{
	float x;  // 00
	float y;  // 04
	float z;  // 08

	NiPoint3& operator=(const NiPoint3& a_other)
	{
		x = a_other.x;
		y = a_other.y;
		z = a_other.z;
		return *this;
	}
};

// A global point every vector here is reset to (zero-initialised storage, set elsewhere).
extern NiPoint3 NiPoint3_ZERO;

// The object reset here. Its first 0x30 bytes are not touched by this function.
struct MovementTweenerAgentFixedDelta
{
	void* unk00;          // 00
	void* unk08;          // 08
	IMovementState* pMovementState;          // 10
	void* unk18;          // 18
	void* unk20;          // 20
	void* unk28;          // 28
	int State;          // 30
	int MyID;            // 34
	NiPoint3 NormalizedTranslation;  // 38
	NiPoint3 StartVelocity;  // 44
	NiPoint3 EndVelocity;  // 50
	NiPoint3 NormalizedRotation;  // 5C
	NiPoint3 StartRotSpeed;  // 68
	NiPoint3 EndRotSpeed;  // 74
	void* m_pointer80;    // 80
	void* m_pointer88;    // 88
	int fClipTime;        // 90

	void MovementTweenerAgentFixedDelta_Init();
};

// Clears the count, sets the six vectors to the global point and clears the trailing fields.
void MovementTweenerAgentFixedDelta::MovementTweenerAgentFixedDelta_Init()
{
	State = 0;
	NormalizedRotation = NiPoint3_ZERO;
	NormalizedTranslation = NiPoint3_ZERO;
	StartVelocity = NiPoint3_ZERO;
	EndVelocity = NiPoint3_ZERO;
	StartRotSpeed = NiPoint3_ZERO;
	EndRotSpeed = NiPoint3_ZERO;
	m_pointer80 = 0;
	m_pointer88 = 0;
	fClipTime = 0;
}
}   // namespace ns_MovementTweenerAgentFixedDelta_Init

// @f4 0x1424f8260  bspathfinding/MovementTweenerAgentFixedDelta.cpp:124
namespace ns_MovementTweenerAgentFixedDelta_RegisterWithController {
extern "C" void* IMovementSetCorrectionData_TypeString;
extern "C" void* IMovementQueryTweenerState_TypeString;

struct VTable {
    void* pTraits;
    void (*func08)(void*, void*, void*);
};

class IMovementControllerRegisterInterface;
struct MovementTweenerAgentFixedDelta {
    uint8_t pTraits[0x20];
    uint8_t unk20[0x08];
    uint8_t unk28[0x70];
    void* pRegisterInterface;
};

extern "C" void MovementTweenerAgentFixedDelta_RegisterWithController(MovementTweenerAgentFixedDelta* self, void* arRegisterInterface)
{
    self->pRegisterInterface = arRegisterInterface;
    VTable* vt = *reinterpret_cast<VTable**>(arRegisterInterface);
    vt->func08(arRegisterInterface, &IMovementSetCorrectionData_TypeString, self->unk20);
    void* p = self->pRegisterInterface;
    VTable* vt2 = *reinterpret_cast<VTable**>(p);
    vt2->func08(p, &IMovementQueryTweenerState_TypeString, self->unk28);
}
}   // namespace ns_MovementTweenerAgentFixedDelta_RegisterWithController

// @f4 0x1424f82b0  bspathfinding/MovementTweenerAgentFixedDelta.cpp:139
namespace ns_MovementTweenerAgentFixedDelta_UnregisterWithController {
extern "C" void* IMovementSetCorrectionData_TypeString;
extern "C" void* IMovementQueryTweenerState_TypeString;

class IMovementControllerRegisterInterface;
struct MovementTweenerAgentFixedDelta {
    uint8_t unk00[0x98];
    IMovementControllerRegisterInterface* pRegisterInterface;
};

extern "C" void MovementTweenerAgentFixedDelta_UnregisterWithController(MovementTweenerAgentFixedDelta* self)
{
    void* obj = self->pRegisterInterface;
    if (obj != nullptr) {
        void** vtable = *reinterpret_cast<void***>(obj);
        typedef void (*VFunc)(void*, void*);
        reinterpret_cast<VFunc>(vtable[4])(obj, &IMovementSetCorrectionData_TypeString);
        void* obj2 = self->pRegisterInterface;
        void** vtable2 = *reinterpret_cast<void***>(obj2);
        reinterpret_cast<VFunc>(vtable2[4])(obj2, &IMovementQueryTweenerState_TypeString);
        self->pRegisterInterface = nullptr;
    }
}
}   // namespace ns_MovementTweenerAgentFixedDelta_UnregisterWithController

// @f4 0x1424f8300  bspathfinding/MovementTweenerAgentFixedDelta.cpp:158
extern int S4_MovementTweenerAgentFixedDelta;
extern unsigned char typeString_MovementTweenerAgentFixedDelta[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_MovementTweenerAgentFixedDelta_QClassAgentType_typeString();

void* MovementTweenerAgentFixedDelta_GetAgentType()
{
    if ((S4_MovementTweenerAgentFixedDelta & 1) == 0)
    {
        S4_MovementTweenerAgentFixedDelta = S4_MovementTweenerAgentFixedDelta | 1;
        BSFixedString_ctor_char(typeString_MovementTweenerAgentFixedDelta, "Fixed Delta");
        atexit_atonexit(atexit_MovementTweenerAgentFixedDelta_QClassAgentType_typeString);
    }
    return typeString_MovementTweenerAgentFixedDelta;
}

// @f4 0x1424f8360  bspathfinding/MovementTweenerAgentFixedDelta.cpp:166
namespace ns_MovementTweenerAgentFixedDelta_QClassAgentType {
extern int S4_MovementTweenerAgentFixedDelta;
extern unsigned char typeString_MovementTweenerAgentFixedDelta[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_MovementTweenerAgentFixedDelta_QClassAgentType_typeString();

void* MovementTweenerAgentFixedDelta_QClassAgentType()
{
    if ((S4_MovementTweenerAgentFixedDelta & 1) == 0)
    {
        S4_MovementTweenerAgentFixedDelta = S4_MovementTweenerAgentFixedDelta | 1;
        BSFixedString_ctor_char(typeString_MovementTweenerAgentFixedDelta, "Fixed Delta");
        atexit_atonexit(atexit_MovementTweenerAgentFixedDelta_QClassAgentType_typeString);
    }
    return typeString_MovementTweenerAgentFixedDelta;
}
}   // namespace ns_MovementTweenerAgentFixedDelta_QClassAgentType

// @f4 0x1424f83c0  bspathfinding/MovementTweenerAgentFixedDelta.cpp:175
// Returns the agent's fixed delta index.
unsigned char MovementTweenerAgentFixedDelta_GetAgentSaveType()
{
    return 0x13;
}

// @f4 0x1424f83d0  bspathfinding/MovementTweenerAgentFixedDelta.cpp:183
// Returns the agent's fixed delta index.
unsigned char MovementTweenerAgentFixedDelta_QClassAgentSaveType()
{
    return 0x13;
}

// @f4 0x1424f86c0  bspathfinding/MovementTweenerAgentFixedDelta.cpp:394
struct Object;
class Arg1;

struct Object
{
	char pad00[0x30];
	float f30;
	char pad34[0x4];
	float f38;
	float f3c;
	float f40;
	float f44;
	float f48;
	float f4c;
	float f50;
	float f54;
	float f58;
	float f5c;
	float f60;
	float f64;
	float f68;
	float f6c;
	float f70;
	float f74;
	float f78;
	float f7c;
	float f80;
	float f84;
	float f88;
	float f8c;
	float f90;
};

class Arg1
{

public:
	virtual void V0();
	virtual void V1(float);
};

void MovementTweenerAgentFixedDelta_SaveGame(Object* apThis, Arg1* apArg1)
{
	apArg1->V1(apThis->f38);
	apArg1->V1(apThis->f3c);
	apArg1->V1(apThis->f40);
	apArg1->V1(apThis->f44);
	apArg1->V1(apThis->f48);
	apArg1->V1(apThis->f4c);
	apArg1->V1(apThis->f50);
	apArg1->V1(apThis->f54);
	apArg1->V1(apThis->f58);
	apArg1->V1(apThis->f5c);
	apArg1->V1(apThis->f60);
	apArg1->V1(apThis->f64);
	apArg1->V1(apThis->f68);
	apArg1->V1(apThis->f6c);
	apArg1->V1(apThis->f70);
	apArg1->V1(apThis->f74);
	apArg1->V1(apThis->f78);
	apArg1->V1(apThis->f7c);
	apArg1->V1(apThis->f80);
	apArg1->V1(apThis->f84);
	apArg1->V1(apThis->f30);
	apArg1->V1(apThis->f90);
	apArg1->V1(apThis->f88);
	apArg1->V1(apThis->f8c);
}

// @f4 0x1424f8840  bspathfinding/MovementTweenerAgentFixedDelta.cpp:413
namespace ns_MovementTweenerAgentFixedDelta_LoadGame {
// The reading side of a pathing stream.
class BSPathingStreamRead {
public:
    virtual ~BSPathingStreamRead();
    virtual bool DoRead(float& arValue);  // slot 1
};

namespace BSPathingStream {
    template <class T>
    struct Trait;

    // src: PC_PDB_2019 0x140024da0
    template <>
    struct Trait<float> {
        static bool Read(BSPathingStreamRead& arStream, float& arValue)
        {
            return arStream.DoRead(arValue);
        }
    };

    template <>
    struct Trait<NiPoint3> {
        static bool Read(BSPathingStreamRead& arStream, NiPoint3& arValue)
        {
            Trait<float>::Read(arStream, arValue.x);
            Trait<float>::Read(arStream, arValue.y);
            return Trait<float>::Read(arStream, arValue.z);
        }
    };

    template <class T>
    bool Read(BSPathingStreamRead& arStream, T& arValue)
    {
        return Trait<T>::Read(arStream, arValue);
    }
}

class MovementAgent {
public:
    virtual ~MovementAgent();
    virtual void LoadGame(BSPathingStreamRead& arStream);
    void* unk08;
    IMovementState* pMovementState;
    void* unk18;
};

class MovementTweenerAgent : public MovementAgent {
};


class MovementTweenerAgentFixedDelta : public MovementTweenerAgent, public IMovementSetCorrectionData, public IMovementQueryTweenerState {
public:
    struct StateData {
        float fCurrentTime;
    };

    virtual void LoadGame(BSPathingStreamRead& arStream);

    StateData State;                // +0x30
    uint32_t MyID;                  // +0x34
    NiPoint3 NormalizedTranslation; // +0x38
    NiPoint3 StartVelocity;         // +0x44
    NiPoint3 EndVelocity;           // +0x50
    NiPoint3 NormalizedRotation;    // +0x5c
    NiPoint3 StartRotSpeed;         // +0x68
    NiPoint3 EndRotSpeed;           // +0x74
    float fStartTime;               // +0x80
    float fEndTime;                 // +0x84
    float fStartRotateTime;         // +0x88
    float fEndRotateTime;           // +0x8c
    float fClipTime;                // +0x90
    IMovementControllerRegisterInterface* pRegisterInterface;  // +0x98
};

// src: PC_PDB_2019 0x1424f8840
void MovementTweenerAgentFixedDelta::LoadGame(BSPathingStreamRead& arStream)
{
    BSPathingStream::Read(arStream, NormalizedTranslation);
    BSPathingStream::Read(arStream, StartVelocity);
    BSPathingStream::Read(arStream, EndVelocity);
    BSPathingStream::Read(arStream, NormalizedRotation);
    BSPathingStream::Read(arStream, StartRotSpeed);
    BSPathingStream::Read(arStream, EndRotSpeed);
    BSPathingStream::Read(arStream, fStartTime);
    BSPathingStream::Read(arStream, fEndTime);
    BSPathingStream::Read(arStream, State.fCurrentTime);
    BSPathingStream::Read(arStream, fClipTime);
    BSPathingStream::Read(arStream, fStartRotateTime);
    BSPathingStream::Read(arStream, fEndRotateTime);
}
}   // namespace ns_MovementTweenerAgentFixedDelta_LoadGame

// @f4 0x1424f89c0  bspathfinding/MovementTweenerAgentFixedDelta.cpp:254
struct MovementCorrectionData
{
    NiPoint3 TargetLocation;
    NiPoint3 TargetRotation;
    NiPoint3 TranslationCorrection;
    NiPoint3 RotationCorrection;
    NiPoint3 StartVelocity;
    NiPoint3 EndVelocity;
    NiPoint3 StartRotSpeed;
    NiPoint3 EndRotSpeed;
    float fCorrectionStartTime;
    float fCorrectionEndTime;
    float fCorrectionStartRotateTime;
    float fCorrectionEndRotateTime;
    float fTotalTime;
};

// MovementTweenerAgentFixedDelta::SetCorrection // src: PDB 1.10.155
extern "C" void MovementTweenerAgentFixedDelta_SetCorrection(
    void* agent,
    const NiPoint3* translationCorrection,
    const NiPoint3* rotationCorrection,
    const NiPoint3* startVelocity,
    const NiPoint3* endVelocity,
    const NiPoint3* startRotSpeed,
    const NiPoint3* endRotSpeed,
    float correctionStartTime,
    float correctionEndTime,
    float correctionStartRotateTime,
    float correctionEndRotateTime,
    float totalTime);

// MovementTweenerAgentFixedDelta::SetCorrectionData // src: PDB 1.10.155
extern "C" void MovementTweenerAgentFixedDelta_SetCorrectionData(void* thisPtr, const MovementCorrectionData* arCorrection)
{
    MovementTweenerAgentFixedDelta_SetCorrection(
        (char*)thisPtr - 32,
        &arCorrection->TranslationCorrection,
        &arCorrection->RotationCorrection,
        &arCorrection->StartVelocity,
        &arCorrection->EndVelocity,
        &arCorrection->StartRotSpeed,
        &arCorrection->EndRotSpeed,
        arCorrection->fCorrectionStartTime,
        arCorrection->fCorrectionEndTime,
        arCorrection->fCorrectionStartRotateTime,
        arCorrection->fCorrectionEndRotateTime,
        arCorrection->fTotalTime);
}

// @f4 0x1424f8a80  bspathfinding/MovementTweenerAgentFixedDelta.cpp:270
class MovementTweenerAgentFixedDelta;

// src: RTTI (slot 2 of MovementTweenerAgentFixedDelta's vtable); the function's name is not known. Returns how far the
// later of the two end times (+0x5C, +0x64) lies past the current time (+0x8), or 0 when it does not.
float MovementTweenerAgentFixedDelta_GetTweenerTimeRemaining(MovementTweenerAgentFixedDelta* object)
{
    const float* fields = reinterpret_cast<const float*>(object);
    float second = fields[0x64 / 4];
    float first = fields[0x5C / 4];
    float end = first > second ? first : second;
    float left = end - fields[2];
    if (left > 0.0f) {
        return left;
    }
    return 0.0f;
}

// @f4 0x1424f8e70  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_MovementTweenerAgentFixedDelta {
class MovementTweenerAgentFixedDelta;


template <class Key, class Product, int Buckets>
class BSTCreateFactoryManager
{
public:
    class FactoryMap
    {
    public:
        void BSTScatterTableBase_SetAtImpl_MovementAgent(const Key& key, void* const& factory);
    };

    static BSTCreateFactoryManager* BSTSingletonImplicit_QInstance_MovementAgent();

    void* vtable;
    FactoryMap factories;
};

template <class Creator, class Manager>
class AutoRegisterFactory
{
public:
    virtual ~AutoRegisterFactory() {}

    AutoRegisterFactory(const BSFixedString& key)
    {
        void* factory = this;
        Manager::BSTSingletonImplicit_QInstance_MovementAgent()->factories.BSTScatterTableBase_SetAtImpl_MovementAgent(key, factory);
    }
};

template <class Product, class Manager>
class AutoRegisterCreator : public AutoRegisterFactory<BSTDerivedCreator<Product, MovementAgent>, Manager>
{
public:
    AutoRegisterCreator(const BSFixedString& key)
        : AutoRegisterFactory<BSTDerivedCreator<Product, MovementAgent>, Manager>(key)
    {
    }

    AutoRegisterCreator* AutoRegisterCreator_ctor_MovementTweenerAgentFixedDelta(const BSFixedString& key);
};

typedef AutoRegisterCreator<MovementTweenerAgentFixedDelta,
    BSTCreateFactoryManager<BSFixedString, MovementAgent, 64> > FixedDeltaCreator;

template <>
FixedDeltaCreator* FixedDeltaCreator::AutoRegisterCreator_ctor_MovementTweenerAgentFixedDelta(const BSFixedString& arIdentifier)
{
    this->AutoRegisterCreator::AutoRegisterCreator(arIdentifier);
    return this;
}
}   // namespace ns_AutoRegisterCreator_ctor_MovementTweenerAgentFixedDelta

// @f4 0x1424f8ec0  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_MovementTweenerAgentFixedDelta {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementAgent;
class MovementTweenerAgentFixedDelta;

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
AutoRegisterFactory<BSTDerivedCreator<MovementTweenerAgentFixedDelta, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<MovementAgent>* creator = this;
    BSTSingletonImplicit_QInstance_MovementAgent()->creators.BSTScatterTableBase_SetAtImpl_MovementAgent(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_MovementTweenerAgentFixedDelta

// @f4 0x1424f8f10  bspathfinding/MovementAgent.h:166
namespace ns_AutoRegisterMovementAgentCreator_MovementTweenerAgentFixedDelta_ctor {
// Vtables stored into the object during construction.
extern void* AutoRegisterFactory_vftable_MovementTweenerAgentFixedDelta;
extern void* AutoRegisterMovementAgentCreator_MovementTweenerAgentFixedDelta_vftable;

FactoryBase* BSTSingletonImplicit_QInstance_MovementAgent(CreatorObject* object);
void BSTScatterTableBase_SetAtImpl_MovementAgent(void* subobject, void* manager, CreatorObject** owner);
void MovementAgent_RegisterSaveType(bool flag, void* manager);

// Constructs the creator: registers it with the factory manager
// under the factory vtable, then switches to the creator's own vtable and finishes the registration.
CreatorObject* AutoRegisterMovementAgentCreator_MovementTweenerAgentFixedDelta_ctor(CreatorObject* object, void* arIdentifier, bool aucSaveType)
{
    object->vtable = &AutoRegisterFactory_vftable_MovementTweenerAgentFixedDelta;
    CreatorObject* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_MovementAgent(object);
    BSTScatterTableBase_SetAtImpl_MovementAgent(&base->field_08, arIdentifier, &self);
    object->vtable = &AutoRegisterMovementAgentCreator_MovementTweenerAgentFixedDelta_vftable;
    MovementAgent_RegisterSaveType(aucSaveType, arIdentifier);
    return object;
}
}   // namespace ns_AutoRegisterMovementAgentCreator_MovementTweenerAgentFixedDelta_ctor

// @f4 0x1424f9020
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MovementTweenerAgentFixedDelta {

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
//   AutoRegisterCreator<MovementTweenerAgentFixedDelta, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementAgent>* AutoRegisterCreator_MovementTweenerAgentFixedDelta_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* creator, uint32_t flags)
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
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MovementTweenerAgentFixedDelta

// @f4 0x1424f9070
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MovementTweenerAgentFixedDelta {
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

	void* AutoRegisterFactory_scalar_deleting_dtor_MovementTweenerAgentFixedDelta(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::AutoRegisterFactory_scalar_deleting_dtor_MovementTweenerAgentFixedDelta(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MovementTweenerAgentFixedDelta

// @f4 0x1424f90c0
namespace ns_AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementTweenerAgentFixedDelta {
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

	void* AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementTweenerAgentFixedDelta(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementTweenerAgentFixedDelta(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementTweenerAgentFixedDelta

// @f4 0x1424f9110

// Interface for factory creators producing objects of type T0.
template <class T0>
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
//   BSTDerivedCreator<MovementTweenerAgentFixedDelta, MovementAgent>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementAgent>* BSTDerivedCreator_MovementTweenerAgentFixedDelta_MovementAgent_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* object, uint32_t flags)
{
    object->IBSTCreator<MovementAgent>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}

// @f4 0x1424f9160
namespace ns_IMovementQueryTweenerState_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void IMovementInterface_dtor(void* object);

// src: RTTI (IMovementQueryTweenerState, vtable slot 0 is its scalar deleting destructor)
class IMovementQueryTweenerState
{
public:
	virtual ~IMovementQueryTweenerState() { IMovementInterface_dtor(this); }

	void* IMovementQueryTweenerState_scalar_deleting_dtor(unsigned int flags);
};

void* IMovementQueryTweenerState::IMovementQueryTweenerState_scalar_deleting_dtor(unsigned int flags)
{
	this->IMovementQueryTweenerState::~IMovementQueryTweenerState();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_IMovementQueryTweenerState_scalar_deleting_dtor

// @f4 0x1424f91c0
namespace ns_IMovementSetCorrectionData_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void IMovementInterface_dtor(void* object);

// src: RTTI (IMovementSetCorrectionData, vtable slot 0 is its scalar deleting destructor)
class IMovementSetCorrectionData
{
public:
	virtual ~IMovementSetCorrectionData() { IMovementInterface_dtor(this); }

	void* IMovementSetCorrectionData_scalar_deleting_dtor(unsigned int flags);
};

void* IMovementSetCorrectionData::IMovementSetCorrectionData_scalar_deleting_dtor(unsigned int flags)
{
	this->IMovementSetCorrectionData::~IMovementSetCorrectionData();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_IMovementSetCorrectionData_scalar_deleting_dtor

// @f4 0x1424f9220
namespace ns_MovementTweenerAgentFixedDelta_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void MovementTweenerAgentFixedDelta_dtor(void*, int);

void* MovementTweenerAgentFixedDelta_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    MovementTweenerAgentFixedDelta_dtor(apArg1, apArg2);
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
}   // namespace ns_MovementTweenerAgentFixedDelta_scalar_deleting_dtor

// @f4 0x1424f9280  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_MovementTweenerAgentFixedDelta_MovementAgent_Create {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class MovementAgent;

class MovementTweenerAgentFixedDelta;

template <class TDerived, class TBase> struct BSTDerivedCreator;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
MovementAgent* MovementTweenerAgentFixedDelta_ctor(void* memory);  // MovementTweenerAgentFixedDelta's constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<MovementTweenerAgentFixedDelta, MovementAgent>'s vtable, shared by the factory classes built on it). Makes a new MovementTweenerAgentFixedDelta on the
// engine heap for this creator.
MovementAgent* Create(BSTDerivedCreator<MovementTweenerAgentFixedDelta, MovementAgent>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xa0, 0, false);
    if (memory) {
        return MovementTweenerAgentFixedDelta_ctor(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_MovementTweenerAgentFixedDelta_MovementAgent_Create

// @f4 0x1424f92d0  bssystem/bstcreatefactory.h:111
#pragma push_macro("MovementAgent_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef MovementAgent_DESTRUCTOR_DECLARED
#define MovementAgent_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_MovementTweenerAgentFixedDelta_MovementAgent_Destroy(void*, MovementAgent* product)
{
    delete product;
}
#pragma pop_macro("MovementAgent_DESTRUCTOR_DECLARED")

// @f4 0x1424f92f0  bspathfinding/MovementTweenerAgentFixedDelta.h:113
namespace ns_MovementTweenerAgentFixedDelta_StateData_Init {
struct StateData {
    int fCurrentTime;
    void Init();
};

void StateData::Init() { fCurrentTime = 0; }
}   // namespace ns_MovementTweenerAgentFixedDelta_StateData_Init

// @f4 0x142b3a2e0  bspathfinding/MovementTweenerAgentFixedDelta.cpp:48
namespace ns_init_IMovementQueryTweenerState_TypeString {
class BSFixedString;

extern BSFixedString IMovementQueryTweenerState_TypeString;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_IMovementQueryTweenerState_TypeString();
extern int atexit_atonexit(void (*cleanup)());

void init_IMovementQueryTweenerState_TypeString()
{
    BSFixedString_ctor_char(&IMovementQueryTweenerState_TypeString, "Fixed Delta Query Tweener State");
    atexit_atonexit(atexit_IMovementQueryTweenerState_TypeString);
}
}   // namespace ns_init_IMovementQueryTweenerState_TypeString

// @f4 0x142b3a310  bspathfinding/MovementTweenerAgentFixedDelta.cpp:47
namespace ns_init_IMovementSetCorrectionData_TypeString {
class BSFixedString;

extern BSFixedString IMovementSetCorrectionData_TypeString;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_IMovementSetCorrectionData_TypeString();
extern int atexit_atonexit(void (*cleanup)());

void init_IMovementSetCorrectionData_TypeString()
{
    BSFixedString_ctor_char(&IMovementSetCorrectionData_TypeString, "Fixed Delta Set Correction Data");
    atexit_atonexit(atexit_IMovementSetCorrectionData_TypeString);
}
}   // namespace ns_init_IMovementSetCorrectionData_TypeString

// @f4 0x142b3a340  bscore/bscoremath.h:47
namespace ns_init_DEG_15_MovementTweenerAgentFixedDelta {
extern float DEG_1_MovementTweenerAgentFixedDelta;
extern float real_41700000;
extern float DEG_15_MovementTweenerAgentFixedDelta;

void init_DEG_15_MovementTweenerAgentFixedDelta()
{
	DEG_15_MovementTweenerAgentFixedDelta = real_41700000 * DEG_1_MovementTweenerAgentFixedDelta;
}
}   // namespace ns_init_DEG_15_MovementTweenerAgentFixedDelta

// @f4 0x142b3a360  bscore/bscoremath.h:44
extern float DEG_TO_RAD_MovementTweenerAgentFixedDelta;
extern float DEG_1_MovementTweenerAgentFixedDelta;

void init_DEG_1_MovementTweenerAgentFixedDelta()
{
    DEG_1_MovementTweenerAgentFixedDelta = DEG_TO_RAD_MovementTweenerAgentFixedDelta;
}

// @f4 0x142b3a4a0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementTweenerAgentFixedDelta {
extern float DEG_15_MovementTweenerAgentFixedDelta;
extern float fMaxAngleToConsiderForwardC_MovementTweenerAgentFixedDelta;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementTweenerAgentFixedDelta()
{
    fMaxAngleToConsiderForwardC_MovementTweenerAgentFixedDelta = DEG_15_MovementTweenerAgentFixedDelta;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementTweenerAgentFixedDelta

// @f4 0x142b3a4c0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_MovementTweenerAgentFixedDelta {
extern float DEG_1_MovementTweenerAgentFixedDelta;
extern float fSmallAngleS_MovementTweenerAgentFixedDelta;

void init_Movement_Constants_fSmallAngleS_MovementTweenerAgentFixedDelta()
{
    fSmallAngleS_MovementTweenerAgentFixedDelta = DEG_1_MovementTweenerAgentFixedDelta;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_MovementTweenerAgentFixedDelta

// @f4 0x142b3a4e0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MovementTweenerAgentFixedDelta {
extern float DEG_1_MovementTweenerAgentFixedDelta;
extern float fSmallAngleSpeedS_MovementTweenerAgentFixedDelta;

void init_Movement_Constants_fSmallAngleSpeedS_MovementTweenerAgentFixedDelta()
{
    fSmallAngleSpeedS_MovementTweenerAgentFixedDelta = DEG_1_MovementTweenerAgentFixedDelta;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MovementTweenerAgentFixedDelta

// @f4 0x142c02640
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IMovementQueryTweenerState_TypeString;
void BSFixedString_dtor(void *object);

void atexit_IMovementQueryTweenerState_TypeString() { BSFixedString_dtor(&IMovementQueryTweenerState_TypeString); }

// @f4 0x142c02650
namespace ns_atexit_IMovementSetCorrectionData_TypeString {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IMovementSetCorrectionData_TypeString;
void BSFixedString_dtor(void *object);

void atexit_IMovementSetCorrectionData_TypeString() { BSFixedString_dtor(&IMovementSetCorrectionData_TypeString); }
}   // namespace ns_atexit_IMovementSetCorrectionData_TypeString

// @f4 0x142c02660
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_MovementAgent_vftable;
extern void* autoRegisterMovementTweenerAgentFixedDelta;

void atexit_autoRegisterMovementTweenerAgentFixedDelta()
{
    autoRegisterMovementTweenerAgentFixedDelta = &IBSTCreator_MovementAgent_vftable;
}

// @f4 0x142c026b0
namespace ns_atexit_MovementTweenerAgentFixedDelta_QClassAgentType_typeString {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char typeString_MovementTweenerAgentFixedDelta;
void BSFixedString_dtor(void *object);

void atexit_MovementTweenerAgentFixedDelta_QClassAgentType_typeString() { BSFixedString_dtor(&typeString_MovementTweenerAgentFixedDelta); }
}   // namespace ns_atexit_MovementTweenerAgentFixedDelta_QClassAgentType_typeString
