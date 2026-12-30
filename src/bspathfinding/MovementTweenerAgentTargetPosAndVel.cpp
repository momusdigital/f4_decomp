// Functions of bspathfinding/MovementTweenerAgentTargetPosAndVel in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include "BSFixedString.h"
#include "NiPoint3.h"
#include <xmmintrin.h>
#include <locale>
#include <new>
#include <intrin.h>
#include "shared/FactoryBase.h"
#include "shared/FixedString.h"
#include "shared/IMovementQueryTweenerState.h"
#include "shared/IMovementSetCorrectionData.h"
#include "shared/IMovementTweenerAgent.h"
#include "shared/MovementAgent.h"
#include "shared/IMovementControllerRegisterInterface.h"
#include "MemoryManager.h"
#include "shared/BSTDerivedCreator.h"
#include "Setting.h"
#include "IMovementState.h"

// @f4 0x14254f480  bspathfinding/MovementTweenerAgentTargetPosAndVel.cpp:66
namespace ns_MovementTweenerAgentTargetPosAndVel_ctor {
// src: PC_PDB_2019 0x14254f480
extern "C" {
extern const float NiPoint3_ZERO;
extern const float NiPoint3_ZERO_y;
extern const float NiPoint3_ZERO_z;
}

class NiPoint3 {
public:
    float x, y, z;
    NiPoint3() : x(NiPoint3_ZERO), y(NiPoint3_ZERO_y), z(NiPoint3_ZERO_z) {}
};

class MovementAgent {
public:
    virtual ~MovementAgent();
    char unk08[0x10];
};

class MovementTweenerAgent : public MovementAgent, public IMovementTweenerAgent, public IMovementSetCorrectionData, public IMovementQueryTweenerState {
public:
    MovementTweenerAgent();
};

class MovementTweenerAgentTargetPosAndVel : public MovementTweenerAgent {
public:
    NiPoint3 p30;
    NiPoint3 p3c;
    unsigned int u48;
    NiPoint3 p4c;
    NiPoint3 p58;
    NiPoint3 p64;
    NiPoint3 p70;
    unsigned int u7c;
    unsigned int u80;
    unsigned int u84;
    char unk88[8];
    unsigned int u90;
    unsigned char b94;
    char unk95[3];
    unsigned long long q98;

    MovementTweenerAgentTargetPosAndVel();
};

// src: PC_PDB_2019 0x14254f480
MovementTweenerAgentTargetPosAndVel::MovementTweenerAgentTargetPosAndVel()
    : u48(0), u7c(0), u80(0), u84(0), u90(0), b94(0), q98(0) {}
}   // namespace ns_MovementTweenerAgentTargetPosAndVel_ctor

// @f4 0x14254f5e0  bspathfinding/MovementTweenerAgentTargetPosAndVel.cpp:72
namespace ns_MovementTweenerAgentTargetPosAndVel_dtor {
uint64_t IMovementQueryTweenerState_dtor(uint64_t);
uint64_t IMovementSetCorrectionData_dtor(uint64_t);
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

extern unsigned char MovementTweenerAgentTargetPosAndVel_vftable_MovementAgent[];
extern unsigned char MovementTweenerAgentTargetPosAndVel_vftable_IMovementTweenerAgent[];
extern unsigned char MovementTweenerAgentTargetPosAndVel_vftable_IMovementSetCorrectionData[];
extern unsigned char MovementTweenerAgentTargetPosAndVel_vftable_IMovementQueryTweenerState[];
extern unsigned char IMovementSetCorrectionData_TypeString[];
extern unsigned char IMovementQueryTweenerState_TypeString[];

uint64_t MovementTweenerAgentTargetPosAndVel_dtor(uint64_t self)
{
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(MovementTweenerAgentTargetPosAndVel_vftable_MovementAgent);
    *reinterpret_cast<uint64_t*>(self + 0x18) = reinterpret_cast<uintptr_t>(MovementTweenerAgentTargetPosAndVel_vftable_IMovementTweenerAgent);
    *reinterpret_cast<uint64_t*>(self + 0x20) = reinterpret_cast<uintptr_t>(MovementTweenerAgentTargetPosAndVel_vftable_IMovementSetCorrectionData);
    *reinterpret_cast<uint64_t*>(self + 0x28) = reinterpret_cast<uintptr_t>(MovementTweenerAgentTargetPosAndVel_vftable_IMovementQueryTweenerState);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(self + 0x98);
    if (value5 == 0) {
        const uint64_t callResult1 = IMovementQueryTweenerState_dtor(self + 0x28);
        const uint64_t callResult2 = IMovementSetCorrectionData_dtor(self + 0x20);
        return MovementTweenerAgent_dtor(self);
    }
    const uint64_t callResult1 = reinterpret_cast<IMovementControllerRegisterInterface*>(value5)->UnregisterInterface(reinterpret_cast<uintptr_t>(IMovementSetCorrectionData_TypeString));
    const uint64_t value8 = *reinterpret_cast<const uint64_t*>(self + 0x98);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface_67*>(value8)->UnregisterInterface(reinterpret_cast<uintptr_t>(IMovementQueryTweenerState_TypeString));
    *reinterpret_cast<uint64_t*>(self + 0x98) = 0;
    IMovementQueryTweenerState_dtor(self + 0x28);
    IMovementSetCorrectionData_dtor(self + 0x20);
    return MovementTweenerAgent_dtor(self);
}
}   // namespace ns_MovementTweenerAgentTargetPosAndVel_dtor

// @f4 0x14254f690  bspathfinding/MovementTweenerAgentTargetPosAndVel.cpp:79
namespace ns_MovementTweenerAgentTargetPosAndVel_Activate {
class MovementTweenerAgentTargetPosAndVel;

struct IMovementState {
    virtual void Unused0();
    virtual uint32_t GetValue();
};

// src: RTTI (slot 6 of MovementTweenerAgentTargetPosAndVel's vtable); the function's name is not known. Caches the value the object at +0x10
// reports (its second virtual function) in the 32-bit member at +0x7C.
void MovementTweenerAgentTargetPosAndVel_Activate(MovementTweenerAgentTargetPosAndVel* object)
{
    char* bytes = reinterpret_cast<char*>(object);
    *reinterpret_cast<uint32_t*>(bytes + 0x7C) = (*reinterpret_cast<IMovementState**>(bytes + 0x10))->GetValue();
}
}   // namespace ns_MovementTweenerAgentTargetPosAndVel_Activate

// @f4 0x14254f6c0  bspathfinding/MovementTweenerAgentTargetPosAndVel.cpp:92
namespace ns_MovementTweenerAgentTargetPosAndVel_Init {
extern "C" float NiPoint3_ZERO;
extern "C" float NiPoint3_ZERO_y;
extern "C" float NiPoint3_ZERO_z;

// src: PDB 1.10.155
struct NiPoint3
{
	float x;
	float y;
	float z;

	void SetToZero()
	{
		x = NiPoint3_ZERO;
		y = NiPoint3_ZERO_y;
		z = NiPoint3_ZERO_z;
	}
};

// src: PDB 1.10.155
struct StateData
{
	NiPoint3 PreviousLocation;
	NiPoint3 PreviousEuler;
	float fCurrentTime;
};

// The read stream dispatches through its vtable; the read routine lives at +0x50.
// src: PDB 1.10.155
struct BSPathingStreamRead
{
	virtual void slot00() = 0;
	virtual void slot01() = 0;
	virtual void slot02() = 0;
	virtual void slot03() = 0;
	virtual void slot04() = 0;
	virtual void slot05() = 0;
	virtual void slot06() = 0;
	virtual void slot07() = 0;
	virtual void slot08() = 0;
	virtual void slot09() = 0;
	virtual void DoRead_11(bool* value) = 0;
};

// src: PDB 1.10.155
struct MovementTweenerAgentTargetPosAndVel
{
	unsigned char baseClasses[0x30];
	StateData State;
	NiPoint3 GoalLocation;
	NiPoint3 EndVelocity;
	NiPoint3 GoalRotation;
	NiPoint3 EndRotSpeed;
	unsigned int MyID;
	float fStartTime;
	float fEndTime;
	float fStartTimeRotate;
	float fEndTimeRotate;
	float fClipTime;
	bool UpdateToFaceTarget;

	void Init(BSPathingStreamRead& arInitStream);
};

// MovementTweenerAgentTargetPosAndVel::Init
void MovementTweenerAgentTargetPosAndVel::Init(BSPathingStreamRead& arInitStream)
{
	State.fCurrentTime = 0.0f;
	State.PreviousLocation.SetToZero();
	State.PreviousEuler.SetToZero();
	GoalLocation.SetToZero();
	GoalRotation.SetToZero();
	EndVelocity.SetToZero();
	EndRotSpeed.SetToZero();
	fStartTime = 0.0f;
	fEndTime = 0.0f;
	fStartTimeRotate = 0.0f;
	fEndTimeRotate = 0.0f;
	fClipTime = 0.0f;
	arInitStream.DoRead_11(&UpdateToFaceTarget);
}
}   // namespace ns_MovementTweenerAgentTargetPosAndVel_Init

// @f4 0x14254f7e0  bspathfinding/MovementTweenerAgentTargetPosAndVel.cpp:112
namespace ns_MovementTweenerAgentTargetPosAndVel_RegisterWithController {
class MovementTweenerAgentTargetPosAndVel;

extern const void* IMovementSetCorrectionData_TypeString;  // an interface id
extern const void* IMovementQueryTweenerState_TypeString;  // an interface id

struct IMovementControllerRegisterInterface {
    virtual void Unused0();
    virtual void Find(const void* const* id, void* result);
};

// src: RTTI (slot 4 of MovementTweenerAgentTargetPosAndVel's vtable); the function's name is not known. Keeps the registry at +0x98 and asks it
// for its two interfaces, stored at +0x20 and +0x28.
void MovementTweenerAgentTargetPosAndVel_RegisterWithController(MovementTweenerAgentTargetPosAndVel* object, IMovementControllerRegisterInterface& arRegisterInterface)
{
    char* bytes = reinterpret_cast<char*>(object);
    *reinterpret_cast<IMovementControllerRegisterInterface**>(bytes + 0x98) = &arRegisterInterface;
    arRegisterInterface.Find(&IMovementSetCorrectionData_TypeString, bytes + 0x20);
    (*reinterpret_cast<IMovementControllerRegisterInterface**>(bytes + 0x98))->Find(&IMovementQueryTweenerState_TypeString, bytes + 0x28);
}
}   // namespace ns_MovementTweenerAgentTargetPosAndVel_RegisterWithController

// @f4 0x14254f830  bspathfinding/MovementTweenerAgentTargetPosAndVel.cpp:127
namespace ns_MovementTweenerAgentTargetPosAndVel_UnregisterWithController {
// UnregisterWithController: MovementTweenerAgentTargetPosAndVel, virtual function slot 10: removes the
// agent's two interfaces from the movement controller and detaches from it.

struct InterfaceID
{
    unsigned char data[0x8];
};

extern InterfaceID IMovementSetCorrectionData_TypeString;
extern InterfaceID IMovementQueryTweenerState_TypeString;

class IMovementControllerRegisterInterface
{
public:
    virtual void Unk_00();
    virtual void RegisterInterface();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void UnregisterInterface(InterfaceID* a_id);
};

class MovementTweenerAgentTargetPosAndVel
{
public:
    void UnregisterWithController();

    unsigned char pad00[0x98];
    IMovementControllerRegisterInterface* controller;
};

void MovementTweenerAgentTargetPosAndVel::UnregisterWithController()
{
    if (controller) {
        controller->UnregisterInterface(&IMovementSetCorrectionData_TypeString);
        controller->UnregisterInterface(&IMovementQueryTweenerState_TypeString);
        controller = 0;
    }
}
}   // namespace ns_MovementTweenerAgentTargetPosAndVel_UnregisterWithController

// @f4 0x14254f880  bspathfinding/MovementTweenerAgentTargetPosAndVel.cpp:146
namespace ns_MovementTweenerAgentTargetPosAndVel_GetAgentType {
extern uint32_t S4_MovementTweenerAgentTargetPosAndVel;  // initialization guard bits
extern BSFixedString typeString_MovementTweenerAgentTargetPosAndVel;

void BSFixedString_ctor_char(BSFixedString* str, const char* text);
void atexit_MovementTweenerAgentTargetPosAndVel_QClassAgentType_typeString_address();
int atexit_atonexit(void (*function)());

// src: STRING "Target Pos and Vel" (returns the shared name string, interning it on first use)
BSFixedString* GetTargetPosAndVelName()
{
    if (!(S4_MovementTweenerAgentTargetPosAndVel & 1)) {
        S4_MovementTweenerAgentTargetPosAndVel |= 1;
        BSFixedString_ctor_char(&typeString_MovementTweenerAgentTargetPosAndVel, "Target Pos and Vel");
        atexit_atonexit(atexit_MovementTweenerAgentTargetPosAndVel_QClassAgentType_typeString_address);
    }
    return &typeString_MovementTweenerAgentTargetPosAndVel;
}
}   // namespace ns_MovementTweenerAgentTargetPosAndVel_GetAgentType

// @f4 0x14254f8e0  bspathfinding/MovementTweenerAgentTargetPosAndVel.cpp:154
namespace ns_MovementTweenerAgentTargetPosAndVel_QClassAgentType {
extern int S4_MovementTweenerAgentTargetPosAndVel;
extern unsigned char typeString_MovementTweenerAgentTargetPosAndVel[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_MovementTweenerAgentTargetPosAndVel_QClassAgentType_typeString();

void* MovementTweenerAgentTargetPosAndVel_QClassAgentType()
{
    if ((S4_MovementTweenerAgentTargetPosAndVel & 1) == 0)
    {
        S4_MovementTweenerAgentTargetPosAndVel = S4_MovementTweenerAgentTargetPosAndVel | 1;
        BSFixedString_ctor_char(typeString_MovementTweenerAgentTargetPosAndVel, "Target Pos and Vel");
        atexit_atonexit(atexit_MovementTweenerAgentTargetPosAndVel_QClassAgentType_typeString);
    }
    return typeString_MovementTweenerAgentTargetPosAndVel;
}
}   // namespace ns_MovementTweenerAgentTargetPosAndVel_QClassAgentType

// @f4 0x14254f940  bspathfinding/MovementTweenerAgentTargetPosAndVel.cpp:163
// Returns a fixed byte-sized constant.
unsigned char MovementTweenerAgentTargetPosAndVel_GetAgentSaveType() { return 20; }

// @f4 0x14254f950  bspathfinding/MovementTweenerAgentTargetPosAndVel.cpp:171
// Returns a fixed byte-sized constant.
unsigned char MovementTweenerAgentTargetPosAndVel_QClassAgentSaveType() { return 20; }

// @f4 0x14254ffb0  bspathfinding/MovementTweenerAgentTargetPosAndVel.cpp:414
namespace ns_MovementTweenerAgentTargetPosAndVel_SaveGame {
struct MovementTweenerAgentTargetPosAndVel;
class BSPathingStreamWrite;

struct MovementTweenerAgentTargetPosAndVel
{
	char pad00[0x30];
	float State_PreviousLocation_x;
	float State_PreviousLocation_y;
	float State_PreviousLocation_z;
	float State_PreviousEuler_x;
	float State_PreviousEuler_y;
	float State_PreviousEuler_z;
	float State_fCurrentTime;
	float GoalLocation_x;
	float GoalLocation_y;
	float GoalLocation_z;
	float EndVelocity_x;
	float EndVelocity_y;
	float EndVelocity_z;
	float GoalRotation_x;
	float GoalRotation_y;
	float GoalRotation_z;
	float EndRotSpeed_x;
	float EndRotSpeed_y;
	float EndRotSpeed_z;
	char pad7c[0x4];
	float fStartTime;
	float fEndTime;
	float fStartTimeRotate;
	float fEndTimeRotate;
	float fClipTime;
	unsigned char UpdateToFaceTarget;
};

class BSPathingStreamWrite
{

public:
	virtual void V0();
	virtual void V1(float);
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10(unsigned int);
};

void MovementTweenerAgentTargetPosAndVel_SaveGame(const MovementTweenerAgentTargetPosAndVel* apThis, BSPathingStreamWrite& arStream)
{
	arStream.V1(apThis->GoalLocation_x);
	arStream.V1(apThis->GoalLocation_y);
	arStream.V1(apThis->GoalLocation_z);
	arStream.V1(apThis->EndVelocity_x);
	arStream.V1(apThis->EndVelocity_y);
	arStream.V1(apThis->EndVelocity_z);
	arStream.V1(apThis->GoalRotation_x);
	arStream.V1(apThis->GoalRotation_y);
	arStream.V1(apThis->GoalRotation_z);
	arStream.V1(apThis->EndRotSpeed_x);
	arStream.V1(apThis->EndRotSpeed_y);
	arStream.V1(apThis->EndRotSpeed_z);
	arStream.V1(apThis->fStartTime);
	arStream.V1(apThis->fEndTime);
	arStream.V1(apThis->fClipTime);
	arStream.V1(apThis->State_fCurrentTime);
	arStream.V1(apThis->State_PreviousLocation_x);
	arStream.V1(apThis->State_PreviousLocation_y);
	arStream.V1(apThis->State_PreviousLocation_z);
	arStream.V1(apThis->State_PreviousEuler_x);
	arStream.V1(apThis->State_PreviousEuler_y);
	arStream.V1(apThis->State_PreviousEuler_z);
	arStream.V10(apThis->UpdateToFaceTarget);
	arStream.V1(apThis->fStartTimeRotate);
	arStream.V1(apThis->fEndTimeRotate);
}
}   // namespace ns_MovementTweenerAgentTargetPosAndVel_SaveGame

// @f4 0x142550140  bspathfinding/MovementTweenerAgentTargetPosAndVel.cpp:434
namespace ns_MovementTweenerAgentTargetPosAndVel_LoadGame {
class BSPathingStreamRead
{
public:
    virtual ~BSPathingStreamRead();
    virtual void ReadFloat(float& arValue);
    virtual void ReadUInt64(unsigned __int64& arValue);
    virtual void ReadInt64(__int64& arValue);
    virtual void ReadUInt32(unsigned int& arValue);
    virtual void ReadInt32(int& arValue);
    virtual void ReadUInt16(unsigned short& arValue);
    virtual void ReadInt16(short& arValue);
    virtual void ReadUInt8(unsigned char& arValue);
    virtual void ReadInt8(char& arValue);
    virtual void ReadBool(bool& arValue);
};

inline void LoadPoint(BSPathingStreamRead& arStream, NiPoint3& arPoint)
{
    arStream.ReadFloat(arPoint.x);
    arStream.ReadFloat(arPoint.y);
    arStream.ReadFloat(arPoint.z);
}


class MovementTweenerAgent
{
public:
    virtual ~MovementTweenerAgent();

protected:
    unsigned int uiRefCount;
    IMovementState* pMovementController;
    void* pMovementAgentData;
};

class MovementTweenerAgentTargetPosAndVel : public MovementTweenerAgent,
                                            public IMovementSetCorrectionData,
                                            public IMovementQueryTweenerState
{
public:
    struct StateData
    {
        NiPoint3 Location;
        NiPoint3 Rotation;
        float fTime;
    };

    virtual void LoadGame(BSPathingStreamRead& arStream);

    StateData State;
    NiPoint3 GoalLocation;
    NiPoint3 EndVelocity;
    NiPoint3 GoalRotation;
    NiPoint3 EndRotSpeed;
    unsigned int MyID;
    float fStartTime;
    float fEndTime;
    float fStartTimeRotate;
    float fEndTimeRotate;
    float fClipTime;
    bool UpdateToFaceTarget;
    IMovementControllerRegisterInterface* pRegisterInterface;
};

// src: PC_PDB_2019 0x142550140
void MovementTweenerAgentTargetPosAndVel::LoadGame(BSPathingStreamRead& arStream)
{
    LoadPoint(arStream, GoalLocation);
    LoadPoint(arStream, EndVelocity);
    LoadPoint(arStream, GoalRotation);
    LoadPoint(arStream, EndRotSpeed);
    arStream.ReadFloat(fStartTime);
    arStream.ReadFloat(fEndTime);
    arStream.ReadFloat(fClipTime);
    arStream.ReadFloat(State.fTime);
    LoadPoint(arStream, State.Location);
    LoadPoint(arStream, State.Rotation);
    arStream.ReadBool(UpdateToFaceTarget);
    arStream.ReadFloat(fStartTimeRotate);
    arStream.ReadFloat(fEndTimeRotate);
}
}   // namespace ns_MovementTweenerAgentTargetPosAndVel_LoadGame

// @f4 0x1425502d0  bspathfinding/MovementTweenerAgentTargetPosAndVel.cpp:355
namespace ns_MovementTweenerAgentTargetPosAndVel_SetCorrectionData {

struct MovementCorrectionData
{
    char pad00[0x0c];
    NiPoint3 TargetRotation;        // 0x0c
    char pad18[0x3c - 0x18];
    NiPoint3 EndVelocity;        // 0x3c
    char pad48[0x54 - 0x48];
    NiPoint3 EndRotSpeed;          // 0x54
    float values[5];                // 0x60
};

struct MovementTweenerAgentTargetPosAndVel
{
    char pad00[0x20];
};

void MovementTweenerAgentTargetPosAndVel_SetCorrection(MovementTweenerAgentTargetPosAndVel* self, MovementCorrectionData* params, NiPoint3* position,
                   NiPoint3* velocity, NiPoint3* target,
                   float a, float b, float c, float d, float e);

struct Tweener
{
    MovementTweenerAgentTargetPosAndVel* Agent() { return (MovementTweenerAgentTargetPosAndVel*)(this - 0x20); }
    void MovementTweenerAgentTargetPosAndVel_SetCorrectionData(MovementCorrectionData* p);
};

void Tweener::MovementTweenerAgentTargetPosAndVel_SetCorrectionData(MovementCorrectionData* arCorrection)
{
    MovementTweenerAgentTargetPosAndVel_SetCorrection(Agent(), arCorrection, &arCorrection->TargetRotation, &arCorrection->EndVelocity, &arCorrection->EndRotSpeed,
                  arCorrection->values[0], arCorrection->values[1], arCorrection->values[2], arCorrection->values[3], arCorrection->values[4]);
}
}   // namespace ns_MovementTweenerAgentTargetPosAndVel_SetCorrectionData

// @f4 0x142550330  bspathfinding/MovementTweenerAgentTargetPosAndVel.cpp:363
namespace ns_MovementTweenerAgentTargetPosAndVel_GetTweenerActive {
class MovementTweenerAgentTargetPosAndVel;

// src: RTTI (slot 1 of MovementTweenerAgentTargetPosAndVel's vtable); the function's name is not known. Answers whether
// the time at +0x20 lies in the window [+0x58, +0x5C).
bool MovementTweenerAgentTargetPosAndVel_GetTweenerActive(const MovementTweenerAgentTargetPosAndVel* object)
{
    const float* fields = reinterpret_cast<const float*>(object);
    float time = fields[0x20 / 4];
    return time >= fields[0x58 / 4] && !(time >= fields[0x5C / 4]);
}
}   // namespace ns_MovementTweenerAgentTargetPosAndVel_GetTweenerActive

// @f4 0x142550350  bspathfinding/MovementTweenerAgentTargetPosAndVel.cpp:370
namespace ns_MovementTweenerAgentTargetPosAndVel_GetTweenerTimeRemaining {
class MovementTweenerAgentTargetPosAndVel;

// src: RTTI (slot 2 of MovementTweenerAgentTargetPosAndVel's vtable); the function's name is not known. Returns the time
// left until the end of the window (+0x5C minus +0x20), or 0 when none is left.
float MovementTweenerAgentTargetPosAndVel_GetTweenerTimeRemaining(const MovementTweenerAgentTargetPosAndVel* object)
{
    const float* fields = reinterpret_cast<const float*>(object);
    float left = fields[0x5C / 4] - fields[0x20 / 4];
    if (left > 0.0f) {
        return left;
    }
    return 0.0f;
}
}   // namespace ns_MovementTweenerAgentTargetPosAndVel_GetTweenerTimeRemaining

// @f4 0x142550370  bspathfinding/MovementTweenerAgentTargetPosAndVel.cpp:393
namespace ns_MovementTweenerAgentTargetPosAndVel_SetCorrection {
struct NiPoint3;
struct MovementTweenerAgentTargetPosAndVel;
struct Object3;
struct Object4;
struct Object5;
struct IMovementState;

struct NiPoint3
{
    int x;
    int y;
    int z;
};

struct MovementTweenerAgentTargetPosAndVel
{
    uint8_t pad0[0x10];
    IMovementState* pMovementState;
    uint8_t pad18[0x18];
    unsigned char m30;
    uint8_t pad31[0xb];
    unsigned char m3c;
    uint8_t pad3d[0xf];
    int GoalLocation_x;
    int GoalLocation_y;
    int GoalLocation_z;
    int EndVelocity_x;
    int EndVelocity_y;
    int EndVelocity_z;
    int GoalRotation_x;
    int GoalRotation_y;
    int GoalRotation_z;
    int EndRotSpeed_x;
    int EndRotSpeed_y;
    int EndRotSpeed_z;
    uint8_t pad7c[0x4];
    float fStartTime;
    float fEndTime;
    float fStartTimeRotate;
    float fEndTimeRotate;
    float fClipTime;
    void SetCorrection(const NiPoint3& apArg2, Object3* apArg3, Object4* apArg4, Object5* apArg5, float apArg6, float apArg7, float apArg8, float apArg9, float apArg10);
};

struct Object3
{
    int m0;
    int m4;
    int m8;
};

struct Object4
{
    int m0;
    int m4;
    int m8;
};

struct Object5
{
    int m0;
    int m4;
    int m8;
};

struct IMovementState
{
    virtual void vf0();
    virtual void DoGetNumericID();
    virtual void DoGetPathingLocation();
    virtual void DoGetLocation(void*, Object3*, Object4*);
    virtual void DoGetEulerAngles(void*);
};

void MovementTweenerAgentTargetPosAndVel::SetCorrection(const NiPoint3& arGoalLocation, Object3* arGoalRotation, Object4* arEndVelocity, Object5* arEndRotSpeed, float afStartTime, float afEndTime, float afStartRotatetime, float afEndRotateTime, float afClipTime)
{
    GoalLocation_x = arGoalLocation.x;
    GoalLocation_y = arGoalLocation.y;
    GoalLocation_z = arGoalLocation.z;
    GoalRotation_x = arGoalRotation->m0;
    GoalRotation_y = arGoalRotation->m4;
    GoalRotation_z = arGoalRotation->m8;
    EndVelocity_x = arEndVelocity->m0;
    EndVelocity_y = arEndVelocity->m4;
    EndVelocity_z = arEndVelocity->m8;
    EndRotSpeed_x = arEndRotSpeed->m0;
    EndRotSpeed_y = arEndRotSpeed->m4;
    (&EndRotSpeed_z)[0] = arEndRotSpeed->m8;
    IMovementState* value2 = pMovementState;
    fStartTime = afStartTime;
    fEndTime = afEndTime;
    fStartTimeRotate = afStartRotatetime;
    fEndTimeRotate = afEndRotateTime;
    fClipTime = afClipTime;
    value2->DoGetLocation(&m30, arGoalRotation, arEndVelocity);
    pMovementState->DoGetEulerAngles(&m3c);
}
}   // namespace ns_MovementTweenerAgentTargetPosAndVel_SetCorrection

// @f4 0x142550440  bspathfinding/MovementTweenerAgentTargetPosAndVel.cpp:325
namespace ns_MovementTweenerAgentTargetPosAndVel_GetCorrectionLocations {
extern "C" {
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
extern char  IMovementQueryAnimDeltas_TypeString;
}

struct __declspec(align(16)) NiPoint3A : NiPoint3 {
    NiPoint3A() {}
    NiPoint3A(float ax, float ay, float az) { x = ax; y = ay; z = az; }
};

static inline NiPoint3A operator-(NiPoint3A a, const NiPoint3A& b)
{
    *reinterpret_cast<__m128*>(&a) =
        _mm_sub_ps(*reinterpret_cast<const __m128*>(&a),
                   *reinterpret_cast<const __m128*>(&b));
    return a;
}

class IMovementControllerRegisterInterface {
public:
    virtual ~IMovementControllerRegisterInterface() {}
    virtual void* RegisterInterface() = 0;
    virtual void* vf2() = 0;
    virtual void* GetController(const char* a) = 0;   // +0x18
};

class IMovementQueryAnimDeltas {
public:
    virtual ~IMovementQueryAnimDeltas() {}
    virtual void GetLastAnimDeltas() = 0;
    virtual void GetAnimDeltas(float time, NiPoint3A& outDelta, NiPoint3A& outRotDelta) = 0;  // +0x10
};

class IMovementState {
public:
    virtual ~IMovementState() {}
    virtual void DoGetNumericID() = 0;
    virtual void DoGetPathingLocation() = 0;
    virtual void GetCurrentLocation(NiPoint3A& out) = 0;  // +0x18
    virtual void GetCurrentEuler(NiPoint3A& out) = 0;     // +0x20
};

class MovementTweenerAgent {
public:
    virtual ~MovementTweenerAgent() {}
    uint64_t field08;
    IMovementState* pQuery;
    uint64_t field18;
};


struct StateData {
    uint32_t f0;
    uint32_t f4;
    uint32_t f8;
    uint32_t f12;
    uint32_t f16;
    uint32_t f20;
    float f24;
};

class MovementTweenerAgentTargetPosAndVel
    : public MovementTweenerAgent
    , public IMovementSetCorrectionData
    , public IMovementQueryTweenerState
{
public:
    StateData State;                                   // +0x30
    NiPoint3 GoalLocation;                             // +0x4C
    NiPoint3 EndVelocity;                              // +0x58
    NiPoint3 GoalRotation;                             // +0x64
    NiPoint3 EndRotSpeed;                              // +0x70
    uint32_t MyID;                                     // +0x7C
    float fStartTime;                                  // +0x80
    float fEndTime;                                    // +0x84
    float fStartTimeRotate;                            // +0x88
    float fEndTimeRotate;                              // +0x8C
    float fClipTime;                                   // +0x90
    bool UpdateToFaceTarget;                           // +0x94
    IMovementControllerRegisterInterface* pRegisterInterface;  // +0x98

    // src: PC_PDB_2019 0x142550440
    void GetCorrectionLocations(NiPoint3A& arOutDeltaToGoal, NiPoint3A& arOutDeltaRotToGoal);
};

void MovementTweenerAgentTargetPosAndVel::GetCorrectionLocations(
    NiPoint3A& arOutDeltaToGoal, NiPoint3A& arOutDeltaRotToGoal)
{
    NiPoint3A remainingAnimDelta(NiPoint3_ZERO, NiPoint3_ZERO_y, NiPoint3_ZERO_z);
    NiPoint3A remainingAnimRotDelta(NiPoint3_ZERO, NiPoint3_ZERO_y, NiPoint3_ZERO_z);

    IMovementControllerRegisterInterface* const reg = pRegisterInterface;
    if (reg) {
        void* const controller = reg->GetController(&IMovementQueryAnimDeltas_TypeString);
        if (controller) {
            static_cast<IMovementQueryAnimDeltas*>(controller)->GetAnimDeltas(
                fClipTime - State.f24, remainingAnimDelta, remainingAnimRotDelta);
        }
    }

    NiPoint3A currentLocation;
    pQuery->GetCurrentLocation(currentLocation);

    arOutDeltaToGoal.x = GoalLocation.x;
    arOutDeltaToGoal.y = GoalLocation.y;
    arOutDeltaToGoal.z = GoalLocation.z;
    arOutDeltaToGoal = arOutDeltaToGoal - currentLocation;
    arOutDeltaToGoal = arOutDeltaToGoal - remainingAnimDelta;

    NiPoint3A currentEuler;
    pQuery->GetCurrentEuler(currentEuler);

    arOutDeltaRotToGoal.x = GoalRotation.x;
    arOutDeltaRotToGoal.y = GoalRotation.y;
    arOutDeltaRotToGoal.z = GoalRotation.z;
    arOutDeltaRotToGoal = arOutDeltaRotToGoal - currentEuler;
    arOutDeltaRotToGoal = arOutDeltaRotToGoal - remainingAnimRotDelta;
}
}   // namespace ns_MovementTweenerAgentTargetPosAndVel_GetCorrectionLocations

// @f4 0x142550560  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_MovementTweenerAgentTargetPosAndVel {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const AutoRegisterFactory_vftable_MovementTweenerAgentTargetPosAndVel[];
extern const void* const AutoRegisterCreator_vftable_MovementTweenerAgentTargetPosAndVel[];

struct FactoryManager {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager* BSTSingletonImplicit_QInstance_MovementAgent();
// Register a creator under a name.
void BSTScatterTableBase_SetAtImpl_MovementAgent(void* factories, const FixedString& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct LocalAutoRegisterCreator {
    const void* const* vftable;

    LocalAutoRegisterCreator* AutoRegisterCreator_ctor_MovementTweenerAgentTargetPosAndVel(const FixedString& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
LocalAutoRegisterCreator* LocalAutoRegisterCreator::AutoRegisterCreator_ctor_MovementTweenerAgentTargetPosAndVel(const FixedString& arIdentifier)
{
    vftable = AutoRegisterFactory_vftable_MovementTweenerAgentTargetPosAndVel;
    void* self = this;
    BSTScatterTableBase_SetAtImpl_MovementAgent(BSTSingletonImplicit_QInstance_MovementAgent()->factories, arIdentifier, self);
    vftable = AutoRegisterCreator_vftable_MovementTweenerAgentTargetPosAndVel;
    return this;
}
}   // namespace ns_AutoRegisterCreator_ctor_MovementTweenerAgentTargetPosAndVel

// @f4 0x1425505b0  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_MovementTweenerAgentTargetPosAndVel {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementTweenerAgentTargetPosAndVel;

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
AutoRegisterFactory<BSTDerivedCreator<MovementTweenerAgentTargetPosAndVel, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<MovementAgent>* creator = this;
    BSTSingletonImplicit_QInstance_MovementAgent()->creators.BSTScatterTableBase_SetAtImpl_MovementAgent(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_MovementTweenerAgentTargetPosAndVel

// @f4 0x142550600  bspathfinding/MovementAgent.h:166
namespace ns_AutoRegisterMovementAgentCreator_ctor_MovementTweenerAgentTargetPosAndVel {
// src: RTTI - vtables of AutoRegisterFactory<BSTDerivedCreator<MovementTweenerAgentTargetPosAndVel, MovementAgent>,
// BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> and AutoRegisterMovementAgentCreator<MovementTweenerAgentTargetPosAndVel>
extern void* AutoRegisterFactory_vftable_MovementTweenerAgentTargetPosAndVel;
extern void* AutoRegisterMovementAgentCreator_vftable_MovementTweenerAgentTargetPosAndVel;

// Auto-registering movement-agent creator: only the vtable pointer is touched here.
struct AutoRegisterMovementAgentCreator {
    void* vtable;
};

FactoryBase* BSTSingletonImplicit_QInstance_MovementAgent(AutoRegisterMovementAgentCreator* object);
void BSTScatterTableBase_SetAtImpl_MovementAgent(void* subobject, void* manager, AutoRegisterMovementAgentCreator** owner);
void MovementAgent_RegisterSaveType(bool flag, void* manager);

// Constructs the creator for MovementTweenerAgentTargetPosAndVel: registers it with the factory manager
// under the factory vtable, then switches to the creator's own vtable and finishes the registration.
AutoRegisterMovementAgentCreator* AutoRegisterMovementAgentCreator_ctor_MovementTweenerAgentTargetPosAndVel(AutoRegisterMovementAgentCreator* object, void* arIdentifier, bool aucSaveType)
{
    object->vtable = &AutoRegisterFactory_vftable_MovementTweenerAgentTargetPosAndVel;
    AutoRegisterMovementAgentCreator* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_MovementAgent(object);
    BSTScatterTableBase_SetAtImpl_MovementAgent(&base->field_08, arIdentifier, &self);
    object->vtable = &AutoRegisterMovementAgentCreator_vftable_MovementTweenerAgentTargetPosAndVel;
    MovementAgent_RegisterSaveType(aucSaveType, arIdentifier);
    return object;
}
}   // namespace ns_AutoRegisterMovementAgentCreator_ctor_MovementTweenerAgentTargetPosAndVel

// @f4 0x142550740
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MovementTweenerAgentTargetPosAndVel {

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
//   AutoRegisterCreator<MovementTweenerAgentTargetPosAndVel, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementAgent>* AutoRegisterCreator_MovementTweenerAgentTargetPosAndVel_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* creator, uint32_t flags)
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
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MovementTweenerAgentTargetPosAndVel

// @f4 0x142550790
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MovementTweenerAgentTargetPosAndVel {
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

	void* AutoRegisterFactory_scalar_deleting_dtor_MovementTweenerAgentTargetPosAndVel(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::AutoRegisterFactory_scalar_deleting_dtor_MovementTweenerAgentTargetPosAndVel(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MovementTweenerAgentTargetPosAndVel

// @f4 0x1425507e0
namespace ns_AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementTweenerAgentTargetPosAndVel {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

struct MovementAgentCreatorDispatch;
extern const MovementAgentCreatorDispatch IBSTCreator_MovementAgent_vftable;

struct MovementAgentCreator {
    const MovementAgentCreatorDispatch* dispatch;
};

MovementAgentCreator* AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementTweenerAgentTargetPosAndVel(MovementAgentCreator* creator, uint32_t deleteFlags)
{
    creator->dispatch = &IBSTCreator_MovementAgent_vftable;
    if (deleteFlags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, creator, false);
    }
    return creator;
}
}   // namespace ns_AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementTweenerAgentTargetPosAndVel

// @f4 0x142550830
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_MovementTweenerAgentTargetPosAndVel {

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
//   BSTDerivedCreator<MovementTweenerAgentTargetPosAndVel, MovementAgent>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementAgent>* BSTDerivedCreator_MovementTweenerAgentTargetPosAndVel_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* creator, uint32_t flags)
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
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_MovementTweenerAgentTargetPosAndVel

// @f4 0x142550880
namespace ns_MovementTweenerAgentTargetPosAndVel_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void MovementTweenerAgentTargetPosAndVel_dtor(void*, int);

void* MovementTweenerAgentTargetPosAndVel_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    MovementTweenerAgentTargetPosAndVel_dtor(apArg1, apArg2);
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
}   // namespace ns_MovementTweenerAgentTargetPosAndVel_scalar_deleting_dtor

// @f4 0x1425508e0  bssystem/bstcreatefactory.h:110

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed


class MovementTweenerAgentTargetPosAndVel;


void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
MovementAgent* MovementTweenerAgentTargetPosAndVel_ctor(void* memory);  // MovementTweenerAgentTargetPosAndVel's constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<MovementTweenerAgentTargetPosAndVel, MovementAgent>'s vtable, shared by the factory classes built on it). Makes a new MovementTweenerAgentTargetPosAndVel on the
// engine heap for this creator.
MovementAgent* Create(BSTDerivedCreator<MovementTweenerAgentTargetPosAndVel, MovementAgent>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xa0, 0, false);
    if (memory) {
        return MovementTweenerAgentTargetPosAndVel_ctor(memory);
    }
    return 0;
}

// @f4 0x142550930  bssystem/bstcreatefactory.h:111
#pragma push_macro("MovementAgent_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef MovementAgent_DESTRUCTOR_DECLARED
#define MovementAgent_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_MovementTweenerAgentTargetPosAndVel(void*, MovementAgent* product)
{
    delete product;
}
#pragma pop_macro("MovementAgent_DESTRUCTOR_DECLARED")

// @f4 0x142550950  bspathfinding/MovementTweenerAgentTargetPosAndVel.h:121
namespace ns_MovementTweenerAgentTargetPosAndVel_StateData_Init {
struct StateData;

struct StateData
{
	float PreviousLocation_x;
	float PreviousLocation_y;
	float PreviousLocation_z;
	float PreviousEuler_x;
	float PreviousEuler_y;
	float PreviousEuler_z;
	unsigned int fCurrentTime;
    void Init();
};

extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;

void StateData::Init()
{
	fCurrentTime = 0;
	PreviousLocation_x = NiPoint3_ZERO;
	PreviousLocation_y = NiPoint3_ZERO_y;
	PreviousLocation_z = NiPoint3_ZERO_z;
	PreviousEuler_x = NiPoint3_ZERO;
	float v0 = NiPoint3_ZERO_y;
	PreviousEuler_y = v0;
	PreviousEuler_z = NiPoint3_ZERO_z;
}
}   // namespace ns_MovementTweenerAgentTargetPosAndVel_StateData_Init

// @f4 0x142b3f240  bscore/bscoremath.h:47
namespace ns_init_DEG_15_MovementTweenerAgentTargetPosAndVel {
extern float DEG_1_MovementTweenerAgentTargetPosAndVel;
extern float real_41700000;
extern float DEG_15_MovementTweenerAgentTargetPosAndVel;

void init_DEG_15_MovementTweenerAgentTargetPosAndVel()
{
	DEG_15_MovementTweenerAgentTargetPosAndVel = real_41700000 * DEG_1_MovementTweenerAgentTargetPosAndVel;
}
}   // namespace ns_init_DEG_15_MovementTweenerAgentTargetPosAndVel

// @f4 0x142b3f260  bscore/bscoremath.h:44
namespace ns_init_DEG_1_MovementTweenerAgentTargetPosAndVel {
extern float DEG_TO_RAD_MovementTweenerAgentTargetPosAndVel;
extern float DEG_1_MovementTweenerAgentTargetPosAndVel;

void init_DEG_1_MovementTweenerAgentTargetPosAndVel()
{
    DEG_1_MovementTweenerAgentTargetPosAndVel = DEG_TO_RAD_MovementTweenerAgentTargetPosAndVel;
}
}   // namespace ns_init_DEG_1_MovementTweenerAgentTargetPosAndVel

// @f4 0x142b3f3a0  bspathfinding/MovementTweenerAgentTargetPosAndVel.cpp:49


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bContinueTweeningAfterTweenerEndS;   // INISetting "bContinueTweeingAfterTweenerEnd:Pathfinding"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bContinueTweeningAfterTweenerEndS();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bContinueTweeingAfterTweenerEnd:Pathfinding": registers it with the INISettingCollection.
// src: STRING "bContinueTweeingAfterTweenerEnd:Pathfinding" (the key of the setting at bContinueTweeningAfterTweenerEndS)
void InitINISetting_bContinueTweeingAfterTweenerEnd_Pathfinding()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bContinueTweeningAfterTweenerEndS);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_bContinueTweeningAfterTweenerEndS);
}

// @f4 0x142b3f400  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementTweenerAgentTargetPosAndVel {
extern float DEG_15_MovementTweenerAgentTargetPosAndVel;
extern float fMaxAngleToConsiderForwardC_MovementTweenerAgentTargetPosAndVel;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementTweenerAgentTargetPosAndVel()
{
    fMaxAngleToConsiderForwardC_MovementTweenerAgentTargetPosAndVel = DEG_15_MovementTweenerAgentTargetPosAndVel;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementTweenerAgentTargetPosAndVel

// @f4 0x142b3f420  bspathfinding/MovementTweenerAgentTargetPosAndVel.cpp:47
extern float TWOPI_MovementTweenerAgentTargetPosAndVel;
extern float fMaxTweeningRotSpeedSC;

void init_fMaxTweeningRotSpeedSC()
{
    fMaxTweeningRotSpeedSC = TWOPI_MovementTweenerAgentTargetPosAndVel;
}

// @f4 0x142b3f440  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_MovementTweenerAgentTargetPosAndVel {
extern float DEG_1_MovementTweenerAgentTargetPosAndVel;
extern float fSmallAngleS_MovementTweenerAgentTargetPosAndVel;

void init_Movement_Constants_fSmallAngleS_MovementTweenerAgentTargetPosAndVel()
{
    fSmallAngleS_MovementTweenerAgentTargetPosAndVel = DEG_1_MovementTweenerAgentTargetPosAndVel;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_MovementTweenerAgentTargetPosAndVel

// @f4 0x142b3f460  bspathfinding/MovementDefines.h:208
extern float DEG_1_MovementTweenerAgentTargetPosAndVel;
extern float fSmallAngleSpeedS_MovementTweenerAgentTargetPosAndVel;

void init_Movement_Constants_fSmallAngleSpeedS_MovementTweenerAgentTargetPosAndVel()
{
    fSmallAngleSpeedS_MovementTweenerAgentTargetPosAndVel = DEG_1_MovementTweenerAgentTargetPosAndVel;
}

// @f4 0x142c03c60
namespace ns_atexit_autoRegisterMovementTweenerAgentTargetPosAndVel {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_MovementAgent_vftable;
extern void* autoRegisterMovementTweenerAgentTargetPosAndVel;

void atexit_autoRegisterMovementTweenerAgentTargetPosAndVel()
{
    autoRegisterMovementTweenerAgentTargetPosAndVel = &IBSTCreator_MovementAgent_vftable;
}
}   // namespace ns_atexit_autoRegisterMovementTweenerAgentTargetPosAndVel

// @f4 0x142c03c70
namespace ns_atexit_bContinueTweeningAfterTweenerEndS {


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* bContinueTweeningAfterTweenerEndS;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bContinueTweeingAfterTweenerEnd:Pathfinding" (the key of the setting at bContinueTweeningAfterTweenerEndS)
void DestroyINISetting_bContinueTweeingAfterTweenerEnd_Pathfinding()
{
	bContinueTweeningAfterTweenerEndS = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&bContinueTweeningAfterTweenerEndS));
	Setting_dtor(&bContinueTweeningAfterTweenerEndS);
}
}   // namespace ns_atexit_bContinueTweeningAfterTweenerEndS

// @f4 0x142c03cb0
namespace ns_atexit_MovementTweenerAgentTargetPosAndVel_QClassAgentType_typeString {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char typeString_MovementTweenerAgentTargetPosAndVel;
void BSFixedString_dtor(void *object);

void atexit_MovementTweenerAgentTargetPosAndVel_QClassAgentType_typeString() { BSFixedString_dtor(&typeString_MovementTweenerAgentTargetPosAndVel); }
}   // namespace ns_atexit_MovementTweenerAgentTargetPosAndVel_QClassAgentType_typeString
