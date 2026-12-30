// Functions of bspathfinding/MovementHandlerAgentStandard in the original source (src: PDB 1.10.155).
#define NIPOINT3A_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "IMovementInterface.h"
#include "BSFixedString.h"
#include <intrin.h>
#include <stdint.h>
#include <locale>
#include <new>
#include "shared/CreatorObject.h"
#include "shared/FactoryBase.h"
#include "shared/MovementAgent.h"
#include "shared/IMovementHandlerAgent.h"
#include "shared/IMovementTweenerAgent.h"
#include "shared/IMovementControllerRegisterInterface.h"
#include "BSPathingLocation.h"
#include "stddef.h"
#include "types/CurrentMovementData.h"
#include "types/DesiredMovementData.h"
#include "types/BSPathingFaceTarget.h"

// @f4 0x1425512a0  bspathfinding/MovementHandlerAgentStandard.cpp:74
namespace ns_MovementHandlerAgentStandard_ctor {
// src: PC_PDB_2019 0x1425512a0




class MovementAgent
{
public:
    MovementAgent();
    virtual void Unused0();
    virtual void Unused1();

    uint64_t m_uiPad08;   // 0x08
    uint64_t m_uiPad10;   // 0x10
};


class MovementHandlerAgentStandard : public MovementAgent,
                                     public IMovementHandlerAgent,
                                     public IMovementTweenerAgent
{
public:
    struct __declspec(align(16)) StateData
    {
        void* m_pData0;         // 0x00
        void* m_pData1;         // 0x08
        NiPoint3A m_kPoint0;    // 0x10
        NiPoint3A m_kPoint1;    // 0x20
        NiPoint3A m_kPoint2;    // 0x30
        int m_iState;           // 0x40
        bool m_bFlag;           // 0x44

        void ClearState()
        {
            m_iState = 0;
            m_bFlag = false;
        }
    };

    MovementHandlerAgentStandard();

    StateData State;                                            // 0x30
    IMovementControllerRegisterInterface* pRegisterInterface;    // 0x80
};

extern const NiPoint3 NiPoint3_ZERO;

MovementHandlerAgentStandard::MovementHandlerAgentStandard()
{
    State.m_pData0 = 0;
    State.m_pData1 = 0;

    State.m_kPoint0.x = NiPoint3_ZERO.x;
    State.m_kPoint0.y = NiPoint3_ZERO.y;
    State.m_kPoint0.z = NiPoint3_ZERO.z;

    State.m_kPoint1.x = NiPoint3_ZERO.x;
    State.m_kPoint1.y = NiPoint3_ZERO.y;
    State.m_kPoint1.z = NiPoint3_ZERO.z;

    State.m_kPoint2.x = NiPoint3_ZERO.x;
    State.m_kPoint2.y = NiPoint3_ZERO.y;
    State.m_kPoint2.z = NiPoint3_ZERO.z;

    State.ClearState();
    pRegisterInterface = 0;
}
}   // namespace ns_MovementHandlerAgentStandard_ctor

// @f4 0x142551370  bspathfinding/MovementHandlerAgentStandard.cpp:80
namespace ns_MovementHandlerAgentStandard_dtor {
extern const void* const MovementHandlerAgentStandard_vftable_MovementAgent[];
extern const void* const MovementHandlerAgentStandard_vftable_IMovementHandlerAgent[];
extern const void* const MovementHandlerAgentStandard_vftable_IMovementTweenerAgent[];

struct PipelineStage
{
    const void* const* dispatch;
};

struct MovementHandlerCore
{
    const void* const* dispatch;
    void* owner;
    uint64_t state;
};

void IPipelineStageInterface_dtor(PipelineStage* stage) throw();
void MovementAgent_dtor(MovementHandlerCore* core) throw();

struct MovementHandlerAgentStandard : MovementHandlerCore
{
    PipelineStage updateStage;
    PipelineStage outputStage;

    void MovementHandlerAgentStandard_dtor();
};

void MovementHandlerAgentStandard::MovementHandlerAgentStandard_dtor()
{
    dispatch = MovementHandlerAgentStandard_vftable_MovementAgent;
    updateStage.dispatch = MovementHandlerAgentStandard_vftable_IMovementHandlerAgent;
    outputStage.dispatch = MovementHandlerAgentStandard_vftable_IMovementTweenerAgent;
    IPipelineStageInterface_dtor(&outputStage);
    IPipelineStageInterface_dtor(&updateStage);
    MovementAgent_dtor(this);
}
}   // namespace ns_MovementHandlerAgentStandard_dtor

// @f4 0x1425513d0  bspathfinding/MovementHandlerAgentStandard.cpp:88
class MovementHandlerAgentStandard;

extern void* IMovementHandlerAgent_StageString;  // an interface id
extern void* IMovementTweenerAgent_StageString;  // an interface id

// src: RTTI (slot 3 of MovementHandlerAgentStandard's vtable); the function's name is not known. Returns the object's interface for the id
// it is asked for: +0x18 for IMovementHandlerAgent_StageString, +0x20 for IMovementTweenerAgent_StageString, otherwise null.
void* MovementHandlerAgentStandard_GetPipelineStageInterface(MovementHandlerAgentStandard* object, void* const* id)
{
    void* key = *id;
    if (key == IMovementHandlerAgent_StageString) {
        return object ? reinterpret_cast<char*>(object) + 0x18 : 0;
    }
    if (key == IMovementTweenerAgent_StageString) {
        return object ? reinterpret_cast<char*>(object) + 0x20 : 0;
    }
    return 0;
}

// @f4 0x142551410  bspathfinding/MovementHandlerAgentStandard.cpp:100
extern int S7_MovementHandlerAgentStandard;
extern unsigned char typeString_MovementHandlerAgentStandard[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_MovementHandlerAgentStandard_QClassAgentType_typeString();

void* MovementHandlerAgentStandard_GetAgentType()
{
    if ((S7_MovementHandlerAgentStandard & 1) == 0)
    {
        S7_MovementHandlerAgentStandard = S7_MovementHandlerAgentStandard | 1;
        BSFixedString_ctor_char(typeString_MovementHandlerAgentStandard, "Standard Handler Agent");
        atexit_atonexit(atexit_MovementHandlerAgentStandard_QClassAgentType_typeString);
    }
    return typeString_MovementHandlerAgentStandard;
}

// @f4 0x142551470  bspathfinding/MovementHandlerAgentStandard.cpp:108
extern int S7_MovementHandlerAgentStandard;
extern unsigned char typeString_MovementHandlerAgentStandard[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_MovementHandlerAgentStandard_QClassAgentType_typeString();

void* MovementHandlerAgentStandard_QClassAgentType()
{
    if ((S7_MovementHandlerAgentStandard & 1) == 0)
    {
        S7_MovementHandlerAgentStandard = S7_MovementHandlerAgentStandard | 1;
        BSFixedString_ctor_char(typeString_MovementHandlerAgentStandard, "Standard Handler Agent");
        atexit_atonexit(atexit_MovementHandlerAgentStandard_QClassAgentType_typeString);
    }
    return typeString_MovementHandlerAgentStandard;
}

// @f4 0x1425514d0  bspathfinding/MovementHandlerAgentStandard.cpp:117
// Returns a fixed byte-sized constant.
unsigned char MovementHandlerAgentStandard_GetAgentSaveType() { return 22; }

// @f4 0x1425514e0  bspathfinding/MovementHandlerAgentStandard.cpp:125
// Returns a fixed byte-sized constant.
unsigned char MovementHandlerAgentStandard_QClassAgentSaveType() { return 22; }

// @f4 0x1425514f0  bspathfinding/MovementHandlerAgentStandard.cpp:134
// The primary base: the first 0x18 bytes.
struct Primary
{
    virtual void unk00();
    virtual void Run(); // slot 1

    uint8_t unk08[0x10];
};

// The secondary base whose interface forwards to the primary.
struct Interface
{
    virtual void Forward();
};

struct Owner : Primary, Interface
{
    virtual void Forward();
};

// Forwards the call to the primary base's Run.
void Owner::Forward()
{
    Run();
}

// @f4 0x142551510  bspathfinding/MovementHandlerAgentStandard.cpp:143
namespace ns_MovementHandlerAgentStandard_GetTweenerAgentType {
struct MovementHandlerAgentStandard
{
    void* vftable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

void MovementHandlerAgentStandard_GetTweenerAgentType(const MovementHandlerAgentStandard* self)
{
    MovementHandlerAgentStandard* other = (MovementHandlerAgentStandard*)((uint8_t*)self - 0x20);
    ((void (**)(MovementHandlerAgentStandard*))other->vftable)[1](other);
}
}   // namespace ns_MovementHandlerAgentStandard_GetTweenerAgentType

// @f4 0x142551530  bspathfinding/MovementHandlerAgentStandard.cpp:152
namespace ns_MovementHandlerAgentStandard_RegisterWithController {
struct MovementHandlerAgentStandard {
    char m_pad_0x0[0x80];
    void* m_value;
};

void MovementHandlerAgentStandard_RegisterWithController(MovementHandlerAgentStandard* self, void* arRegisterInterface) { self->m_value = arRegisterInterface; }
}   // namespace ns_MovementHandlerAgentStandard_RegisterWithController

// @f4 0x142551540  bspathfinding/MovementHandlerAgentStandard.cpp:159
struct BSStaticStringT_128_dtor_Target
{
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_10;
    uint64_t unk_field_11;
    uint64_t unk_field_12;
    uint64_t unk_field_13;
    uint64_t unk_field_14;
    uint64_t unk_field_15;
    uint64_t unk_field_16;
    uint64_t unk80;
};

extern "C" void MovementHandlerAgentStandard_UnregisterWithController(BSStaticStringT_128_dtor_Target* self)
{
    if (self->unk80 != 0)
    {
        self->unk80 = 0;
    }
}

// @f4 0x142551560  bspathfinding/MovementHandlerAgentStandard.cpp:266
namespace ns_MovementHandlerAgentStandard_Init {
extern char IMovementSelectIdle_TypeString;

class BSPathingStreamRead
{
public:
    virtual ~BSPathingStreamRead();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual void V08();
    virtual void V09();
    virtual void GetActive(bool* active);
};

class IMovementSelectIdle
{
public:
    virtual ~IMovementSelectIdle();
    virtual void SelectIdle();
    virtual void RetrieveIdleData();
    virtual void PlayIdle();
    virtual void StopIdle();
    virtual void Activate();
    virtual bool IsReady();
};

class IMovementControllerRegisterInterface
{
public:
    virtual ~IMovementControllerRegisterInterface();
    virtual void RegisterInterface();
    virtual void V02();
    virtual IMovementSelectIdle* QueryInterface(const void* id);
};

class IMovementState
{
public:
    virtual ~IMovementState();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual float GetSpeed();
    virtual void V06();
    virtual void V07();
    virtual void Apply(void* data);
};

class MovementHandlerAgentStandard
{
public:
    const void* const* vtable;
    void* unk08;
    IMovementState* controller;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    int state;
    bool unk74;
    void* unk78;
    IMovementControllerRegisterInterface* provider;

    void Init(BSPathingStreamRead& source);
};

void MovementHandlerAgentStandard::Init(BSPathingStreamRead& arInitStream)
{
    bool bmotionDriven = true;
    arInitStream.GetActive(&bmotionDriven);
    if (state == 2 || state == 3) {
        IMovementSelectIdle* graph;
        if (provider && (graph = provider->QueryInterface(&IMovementSelectIdle_TypeString)) != 0) {
            if (state == 3 && !graph->IsReady())
                state = 2;
            if (state == 2 && bmotionDriven)
                graph->Activate();
        } else {
            state = 0;
        }
    } else if (state == 8 && bmotionDriven) {
        state = 0;
    } else if (state == 5) {
        state = 4;
    }
    unk74 = false;
    if (controller->GetSpeed() >= 5.0f)
        controller->Apply(&unk60);
}
}   // namespace ns_MovementHandlerAgentStandard_Init

// @f4 0x1425526b0  bspathfinding/MovementHandlerAgentStandard.cpp:597
class MovementHandlerAgentStandard;

// src: RTTI (slot 3 of MovementHandlerAgentStandard's vtable); the function's name is not known. It does nothing (an empty virtual function).
void MovementHandlerAgentStandard_UpdateLargeDelta(MovementHandlerAgentStandard* object)
{
}

// @f4 0x1425526c0  bspathfinding/MovementHandlerAgentStandard.cpp:606
class MovementHandlerAgentStandard;

extern const float NiPoint3_ZERO[3];  // the zero point

// src: RTTI (slot 2 of MovementHandlerAgentStandard's vtable); the function's name is not known. Writes the zero point
// and the handler's point at +0x20 into the output.
void MovementHandlerAgentStandard_Update(MovementHandlerAgentStandard* object, void* unused, float* out)
{
    const uint32_t* point = reinterpret_cast<const uint32_t*>(reinterpret_cast<const char*>(object) + 0x20);
    uint32_t* target = reinterpret_cast<uint32_t*>(out + 3);
    target[0] = point[0];
    target[1] = point[1];
    target[2] = point[2];
    out[0] = NiPoint3_ZERO[0];
    out[1] = NiPoint3_ZERO[1];
    out[2] = NiPoint3_ZERO[2];
}

// @f4 0x142552710  bspathfinding/MovementHandlerAgentStandard.cpp:614
namespace ns_MovementHandlerAgentStandard_SaveGame {
// src: reasoned layout from this function: the save stream's virtual writers (slot 1 a float, 4 a 32-bit value, 10 a
// bool)
class BSPathingStreamWrite {
public:
    virtual void v00();
    virtual void WriteFloat(float value);
    virtual void v02();
    virtual void v03();
    virtual void WriteUInt32(uint32_t value);
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void WriteBool(bool value);
};

// src: RTTI (.?AVMovementHandlerAgentStandard@@); fields from this function
struct MovementHandlerAgentStandard {
    uint8_t unk00[0x30];
    uint8_t unk30[0x10];   // 30
    float unk40;           // 40
    float unk44;           // 44
    float unk48;           // 48
    uint8_t unk4C[4];
    float unk50;           // 50
    float unk54;           // 54
    float unk58;           // 58
    uint8_t unk5C[4];
    float unk60;           // 60
    float unk64;           // 64
    float unk68;           // 68
    uint8_t unk6C[4];
    uint32_t unk70;        // 70
    bool unk74;            // 74
};

void MovementLargeDelta_IdleSelectionData_SaveGame(void* value, BSPathingStreamWrite* stream);   // saves the member at +0x30

// src: RTTI (slot 11 of MovementHandlerAgentStandard's vtable); the function's name is not known. Saves the member at
// +0x30, two points (+0x40 and +0x50), the value at +0x70, a third point (+0x60) and the flag at +0x74.
void MovementHandlerAgentStandard_SaveGame(MovementHandlerAgentStandard* agent, BSPathingStreamWrite* arStream)
{
    MovementLargeDelta_IdleSelectionData_SaveGame(agent->unk30, arStream);
    arStream->WriteFloat(agent->unk40);
    arStream->WriteFloat(agent->unk44);
    arStream->WriteFloat(agent->unk48);
    arStream->WriteFloat(agent->unk50);
    arStream->WriteFloat(agent->unk54);
    arStream->WriteFloat(agent->unk58);
    arStream->WriteUInt32(agent->unk70);
    arStream->WriteFloat(agent->unk60);
    arStream->WriteFloat(agent->unk64);
    arStream->WriteFloat(agent->unk68);
    arStream->WriteBool(agent->unk74);
}
}   // namespace ns_MovementHandlerAgentStandard_SaveGame

// @f4 0x1425527e0  bspathfinding/MovementHandlerAgentStandard.cpp:626
namespace ns_MovementHandlerAgentStandard_LoadGame {
class BSPathingStreamRead {
public:
    virtual ~BSPathingStreamRead();
    virtual bool ReadFloat(float&);
    virtual bool ReadDouble(double&);
    virtual bool ReadInt(int&);
    virtual bool ReadUInt(unsigned int&);
    virtual bool ReadShort(short&);
    virtual bool ReadUShort(unsigned short&);
    virtual bool ReadChar(char&);
    virtual bool ReadByte(unsigned char&);
    virtual bool ReadString(char*&);
    virtual bool ReadBool(bool&);
    virtual void Slot11();
    virtual void Slot12();
    virtual void DoReadPathingRequest();
    virtual void DoReadPathingSolution();
    virtual void DoReadPlayIdleResult();
    virtual void Slot16();
    virtual void GetType();
    virtual void GetStaticDataVersionNumber();
    virtual unsigned int GetVersion() const;
};


namespace MovementLargeDelta {
struct IdleSelectionData {
    void LoadGame(BSPathingStreamRead& stream);
    unsigned int selection[4];
};
}

static inline bool ReadPoint(BSPathingStreamRead& stream, NiPoint3& point)
{
    bool read = stream.ReadFloat(point.x);
    read &= stream.ReadFloat(point.y);
    read &= stream.ReadFloat(point.z);
    return read;
}

#ifdef __clang__
// Keep the vfptr in an eight-byte-aligned base so the aligned points
// don't push the movement state into the controller pointer at 0x80.
struct AgentHeader {
    virtual void LoadGame(BSPathingStreamRead& stream) = 0;
    unsigned char agentData[0x28];
};
class MovementHandlerAgentStandard : public AgentHeader {
#else
class MovementHandlerAgentStandard {
#endif
public:
    virtual void LoadGame(BSPathingStreamRead& stream);

private:
    enum State {
        kIdle = 0,
        kEnteringIdle = 1,
        kMoving = 6,
        kEnteringMovement = 7
    };

#ifndef __clang__
    unsigned char agentData[0x28];
#endif
    MovementLargeDelta::IdleSelectionData idleSelection;
    NiPoint3A lastPositionDelta;
    NiPoint3A lastRotationDelta;
    NiPoint3A lastRequestedVelocity;
    State currentState;
    bool useRequestedMovement;
};

// src: PC_PDB_2019 0x1425527e0
void MovementHandlerAgentStandard::LoadGame(BSPathingStreamRead& arStream)
{
    static_assert(offsetof(MovementHandlerAgentStandard, idleSelection) == 0x30, "idle");
    static_assert(offsetof(MovementHandlerAgentStandard, currentState) == 0x70, "state");
    static_assert(offsetof(MovementHandlerAgentStandard, useRequestedMovement) == 0x74, "movement");
    idleSelection.LoadGame(arStream);
    ReadPoint(arStream, lastPositionDelta);
    ReadPoint(arStream, lastRotationDelta);

    unsigned int state;
    arStream.ReadUInt(state);
    currentState = static_cast<State>(state);

    ReadPoint(arStream, lastRequestedVelocity);
    if (arStream.GetVersion() >= 9)
        arStream.ReadBool(useRequestedMovement);
    else
        useRequestedMovement = false;

    if (currentState == kEnteringIdle)
        currentState = kIdle;
    else if (currentState == kEnteringMovement)
        currentState = kMoving;
}
}   // namespace ns_MovementHandlerAgentStandard_LoadGame

// @f4 0x1425528f0  bspathfinding/MovementHandlerAgentStandard.cpp:655
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
namespace ns_MovementHandlerAgentStandard_SelectIdleForMovementParameters {
#define NIPOINT3A_SPECIAL_MEMBERS

extern const BSFixedString IMovementSelectIdle_TypeString;  // IMovementSelectIdle::TypeString
extern const BSFixedString IMovementQueryState_TypeString;  // IMovementQueryState::TypeString
extern const BSFixedString IMovementQueryPathFollowing_TypeString;  // IMovementQueryPathFollowing::TypeString

namespace Movement
{
    struct MaxSpeeds // src: PDB 1.10.155
    {
        float Speeds[7][4];
    };
}



class IMovementSelectIdle : public IMovementInterface // src: PDB 1.10.155
{
public:
    enum MOVEMENT_IDLE_TYPE // src: PDB 1.10.155
    {
        MOVEMENT_IDLE_LARGE_DELTA = 2
    };

    virtual void unresolved_vfunc_1();     // slot 1 (+0x8)  SelectIdle
    virtual void unresolved_vfunc_2();     // slot 2 (+0x10) RetrieveIdleData
    virtual void unresolved_vfunc_3();     // slot 3 (+0x18) PlayIdle
    virtual void unresolved_vfunc_4();     // slot 4 (+0x20) StopIdle
    virtual void unresolved_vfunc_5();     // slot 5 (+0x28) FlushIdle
    virtual bool IsWaitingForIdle() const; // slot 6 (+0x30)

    static const BSFixedString& QClassType() { return IMovementSelectIdle_TypeString; }
};

struct IdleSelectionMovementData // src: PDB 1.10.155
{
    IdleSelectionMovementData();

    IMovementSelectIdle::MOVEMENT_IDLE_TYPE eType;
    __declspec(align(16)) CurrentMovementData CurrentMovement;
    DesiredMovementData DesiredMovement;
    Movement::MaxSpeeds Speeds;
    bool bRequestQuickTurn;
};

struct __declspec(align(16)) MovementVector // src: PDB 1.10.155
{
    NiPoint3A EulerAngles;
    float fSpeed;
};

struct MovementHandlerUpdateDataSmallDelta // src: PDB 1.10.155
{
    unsigned char MovingSphereObstacles[64];
    unsigned char PolygonObstacles[64];
    MovementVector Translation;
    NiPoint3 Angle;
    bool bValidGoalData;
    float fPredictedGoalPathingDistance;
    float fPredictedGoalSpeedAtGoal;
    bool bPredictedGoalSoftGoalRadius;
    bool bValidActionData;
    float fDistanceUntilAction;
    float fRequestedSpeedAtAction;
    float fTimeDelta;
    float fMaxAcceleration;
    float fMaxDeceleration;
    NiPoint3 MaxRotationSpeed;
    float fAngleAcceleration;
};


// src: PDB 1.10.155 (IMovementState: the interface's first pure virtuals in slot order; the public non-virtual
// accessors call the Do* virtuals)
struct IMovementState : public IMovementInterface
{
    virtual unsigned int DoGetNumericID() const = 0;                          // slot 1
    virtual void DoGetPathingLocation(BSPathingLocation&) const = 0;          // slot 2
    virtual void DoGetLocation(NiPoint3&) const = 0;                          // slot 3
    virtual void DoGetEulerAngles(NiPoint3&) const = 0;                       // slot 4
    virtual float DoGetMovementSpeed() const = 0;                             // slot 5
    virtual float DoGetAnimationSpeed() const = 0;                            // slot 6
    virtual float DoGetCurrentSpeed() const = 0;                              // slot 7
    virtual void DoGetRotationSpeed(NiPoint3&) const = 0;                     // slot 8
    virtual void DoGetMovementRotation(NiPoint3&) const = 0;                  // slot 9
    virtual bool DoGetCurrentMaxSpeeds(Movement::MaxSpeeds&) const = 0;       // slot 10 (+0x50)

    bool GetCurrentMaxSpeeds(Movement::MaxSpeeds& arSpeeds) const { return DoGetCurrentMaxSpeeds(arSpeeds); }
};

class IMovementQueryPathFollowing : public IMovementInterface // src: PDB 1.10.155
{
public:
    virtual void unresolved_vfunc_1();     // slot 1 (+0x8)  QLastGoalReached
    virtual void unresolved_vfunc_2();     // slot 2 (+0x10) QLastPathInterrupted
    virtual void unresolved_vfunc_3();     // slot 3 (+0x18) QCurrentPathParameter
    virtual void unresolved_vfunc_4();     // slot 4 (+0x20) IsPathing
    virtual void unresolved_vfunc_5();     // slot 5 (+0x28) IsMoving
    virtual void unresolved_vfunc_6();     // slot 6 (+0x30) GetCurrentRequest
    virtual void unresolved_vfunc_7();     // slot 7 (+0x38) GetCurrentPath
    virtual void unresolved_vfunc_8();     // slot 8 (+0x40) GetCurrentGoalAndRadius
    virtual void unresolved_vfunc_9();     // slot 9 (+0x48) GetDistanceToCurrentGoal

    static const BSFixedString& QClassType() { return IMovementQueryPathFollowing_TypeString; }
};


class IMovementQueryState : public IMovementInterface // src: PDB 1.10.155
{
public:
    virtual const BSPathingFaceTarget& QFaceTarget() const = 0;   // slot 1 (+0x8)
    virtual bool CanIgnoreFaceTarget() const = 0;                 // slot 2 (+0x10)

    static const BSFixedString& QClassType() { return IMovementQueryState_TypeString; }
};

// src: PDB 1.10.155 (virtual slots 0 to 4; the GetInterface member template; VS2012 lays the overloaded pair out in
// reverse order, so the non-const lookup is slot 3, +0x18)
class IMovementControllerRegisterInterface
{
public:
    virtual ~IMovementControllerRegisterInterface();
    virtual bool RegisterInterface(const BSFixedString&, IMovementInterface&) = 0;
    virtual IMovementInterface* GetInterface(const BSFixedString&) = 0;
    virtual const IMovementInterface* GetInterface(const BSFixedString&) const = 0;
    virtual void UnregisterInterface(const BSFixedString&) = 0;

    template <class T>
    T* GetInterface()
    {
        return static_cast<T*>(GetInterface(T::QClassType()));
    }
};

namespace MovementLargeDelta // src: PDB 1.10.155
{
    enum SPEED // src: PDB 1.10.155
    {
        STANDING = 0,
        WALKING = 1,
        SPEED_COUNT = 3,
    };

    enum FROM_DIRECTION // src: PDB 1.10.155
    {
        FROM_FACING_FORWARD = 0,
        FROM_STRAFING_RIGHT = 1,
        FROM_STRAFING_BACKWARD = 2,
        FROM_STRAFING_LEFT = 3,
        FROM_DIRECTION_COUNT = 4,
    };

    enum TO_DIRECTION // src: PDB 1.10.155
    {
        TO_FACING_FORWARD = 0,
        TO_STRAFING_RIGHT = 1,
        TO_STRAFING_BACKWARD = 2,
        TO_STRAFING_LEFT = 3,
        TO_FACING_RIGHT = 4,
        TO_FACING_BACKWARD = 5,
        TO_FACING_LEFT = 6,
        TO_DIRECTION_COUNT = 7,
    };

    struct CurrentState // src: PDB 1.10.155
    {
        SPEED eFromSpeed;
        FROM_DIRECTION eFromDirection;
    };

    struct DesiredState // src: PDB 1.10.155
    {
        SPEED eToSpeed;
        TO_DIRECTION eToDirection;
    };

    struct IdleSelectionData // src: PDB 1.10.155
    {
        CurrentState FromState;
        DesiredState ToState;
    };

    void GenerateIdleSelectionEnums(const IdleSelectionMovementData& arMovementDataC, IdleSelectionData& arIdleData);
}

namespace MovementUtils
{
    void ComputeDirectionFromEulerAngles(const NiPoint3& arEulerAnglesC, NiPoint3& arDirection);
}

namespace MovementSelectIdleUtils
{
    bool PickAndPlayLargeDeltaWithPathIdle(const IMovementState& arMovementStateC,
                                          IMovementSelectIdle& arSelectIdle,
                                          const IMovementQueryPathFollowing& arPathFollowingInterfaceC,
                                          const IdleSelectionMovementData& arIdleSelectionDataC,
                                          const IMovementQueryState& arQueryStateC,
                                          float afMaxDeceleration,
                                          float afPredictedGoalPathingDistance,
                                          float afPredictedGoalSpeedAtGoal,
                                          bool abCanIgnoreFaceTarget);

    bool PickAndPlayLargeDeltaWithoutPathIdle(const IMovementState& arMovementStateC,
                                             IMovementSelectIdle& arSelectIdle,
                                             const IdleSelectionMovementData& arIdleSelectionDataC);
}

class MovementHandlerAgentStandard // src: PDB 1.10.155
{
public:
    struct StateData // src: PDB 1.10.155
    {
        MovementLargeDelta::IdleSelectionData IdleEnums;
        unsigned char pad_0010[64];
    };

private:
    unsigned char pad_0000[16];                               // MovementAgent base
    const IMovementState* pMovementState;                     // 0x10
    // src: reasoned name (the agent's movement state as a reference). Q14: the state is read through this inline accessor
    // at its uses; with direct *pMovementState reads the PickAndPlayLargeDeltaWithPathIdle arguments load rdx before rcx
    // and the face-target bool lands in cl (4 rows)
    const IMovementState& QMovementState() const { return *pMovementState; }
    unsigned char pad_0018[24];
    StateData State;                                          // 0x30
    IMovementControllerRegisterInterface* pRegisterInterface; // 0x80

    bool SelectIdleForMovementParameters(const MovementHandlerUpdateDataSmallDelta& arUpdateDataC,
                                        const NiPoint3& arLastFrameMovementVectorC,
                                        const NiPoint3& arLastFrameRotationSpeedC,
                                        const NiPoint3& arDesiredOrientationDeltaC,
                                        const NiPoint3& arDesiredMovementAngleC,
                                        const float& arDesiredSpeedC,
                                        bool abRequestQuickTurnC,
                                        MovementLargeDelta::IdleSelectionData& arCalculatedIdleEnum);
};

// src: PC_PDB_2019 0x1425528f0
bool MovementHandlerAgentStandard::SelectIdleForMovementParameters(const MovementHandlerUpdateDataSmallDelta& arUpdateDataC,
                                                                  const NiPoint3& arLastFrameMovementVectorC,
                                                                  const NiPoint3& arLastFrameRotationSpeedC,
                                                                  const NiPoint3& arDesiredOrientationDeltaC,
                                                                  const NiPoint3& arDesiredMovementAngleC,
                                                                  const float& afDesiredSpeedC,
                                                                  bool abRequestQuickTurnC,
                                                                  MovementLargeDelta::IdleSelectionData& arCalculatedIdleEnum)
{
    IMovementQueryPathFollowing* pPathFollowing = nullptr;
    IMovementQueryState* pQueryState = nullptr;
    IMovementSelectIdle* pSelectIdle = pRegisterInterface != nullptr ? pRegisterInterface->GetInterface<IMovementSelectIdle>() : nullptr;

    bool bSelected = false;

    if (pSelectIdle != nullptr && !pSelectIdle->IsWaitingForIdle())
    {
        IdleSelectionMovementData idleSelectionData;
        QMovementState().GetCurrentMaxSpeeds(idleSelectionData.Speeds);

        idleSelectionData.eType = IMovementSelectIdle::MOVEMENT_IDLE_LARGE_DELTA;
        idleSelectionData.CurrentMovement.MovementSpeed = arLastFrameMovementVectorC;
        idleSelectionData.CurrentMovement.RotationSpeed = arLastFrameRotationSpeedC;
        idleSelectionData.DesiredMovement.Orientation = arDesiredOrientationDeltaC;
        idleSelectionData.DesiredMovement.Position = NiPoint3::ZERO;
        idleSelectionData.bRequestQuickTurn = abRequestQuickTurnC;
        idleSelectionData.DesiredMovement.RotationSpeed = NiPoint3::ZERO;

        MovementVector desiredMovementVector_BS;
        desiredMovementVector_BS.fSpeed = afDesiredSpeedC;
        desiredMovementVector_BS.EulerAngles = arDesiredMovementAngleC;

        if (desiredMovementVector_BS.fSpeed > 0.0f)
        {
            MovementUtils::ComputeDirectionFromEulerAngles(desiredMovementVector_BS.EulerAngles, idleSelectionData.DesiredMovement.MovementSpeed);
            idleSelectionData.DesiredMovement.MovementSpeed.x *= desiredMovementVector_BS.fSpeed;
            idleSelectionData.DesiredMovement.MovementSpeed.y *= desiredMovementVector_BS.fSpeed;
            idleSelectionData.DesiredMovement.MovementSpeed.z *= desiredMovementVector_BS.fSpeed;
        }
        else
        {
            idleSelectionData.DesiredMovement.MovementSpeed = NiPoint3::ZERO;
        }

        MovementLargeDelta::GenerateIdleSelectionEnums(idleSelectionData, arCalculatedIdleEnum);

        if ((arCalculatedIdleEnum.FromState.eFromSpeed != arCalculatedIdleEnum.ToState.eToSpeed
             || arCalculatedIdleEnum.FromState.eFromDirection != arCalculatedIdleEnum.ToState.eToDirection)
            && (arCalculatedIdleEnum.FromState.eFromSpeed != State.IdleEnums.FromState.eFromSpeed
                || arCalculatedIdleEnum.FromState.eFromDirection != State.IdleEnums.FromState.eFromDirection
                || arCalculatedIdleEnum.ToState.eToSpeed != State.IdleEnums.ToState.eToSpeed
                || arCalculatedIdleEnum.ToState.eToDirection != State.IdleEnums.ToState.eToDirection)
            && (arCalculatedIdleEnum.FromState.eFromSpeed <= MovementLargeDelta::STANDING
                || arCalculatedIdleEnum.ToState.eToSpeed != MovementLargeDelta::STANDING))
        {
            pPathFollowing = pRegisterInterface != nullptr ? pRegisterInterface->GetInterface<IMovementQueryPathFollowing>() : nullptr;
            pQueryState = pRegisterInterface != nullptr ? pRegisterInterface->GetInterface<IMovementQueryState>() : nullptr;
            if (pQueryState != nullptr)
            {
                if (pPathFollowing != nullptr)
                {
                    // Q14: the result is compared with false into a named bool; a plain copy reorders the argument setup
                    const bool bIgnoreFaceTarget = pQueryState->CanIgnoreFaceTarget() != false;
                    bSelected = MovementSelectIdleUtils::PickAndPlayLargeDeltaWithPathIdle(QMovementState(), *pSelectIdle, *pPathFollowing, idleSelectionData, *pQueryState, arUpdateDataC.fMaxDeceleration, arUpdateDataC.fPredictedGoalPathingDistance, arUpdateDataC.fPredictedGoalSpeedAtGoal, bIgnoreFaceTarget);
                }
                else
                    bSelected = MovementSelectIdleUtils::PickAndPlayLargeDeltaWithoutPathIdle(QMovementState(), *pSelectIdle, idleSelectionData);
            }
        }
    }

    if (!bSelected && abRequestQuickTurnC)
        bSelected = SelectIdleForMovementParameters(arUpdateDataC,
                                                    arLastFrameMovementVectorC,
                                                    arLastFrameRotationSpeedC,
                                                    arDesiredOrientationDeltaC,
                                                    arDesiredMovementAngleC,
                                                    afDesiredSpeedC,
                                                    false,
                                                    arCalculatedIdleEnum);

    return bSelected;
}
}   // namespace ns_MovementHandlerAgentStandard_SelectIdleForMovementParameters
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")

// @f4 0x142552ee0  bspathfinding/MovementHandlerAgentStandard.cpp:789
namespace ns_MovementHandlerAgentStandard_UpdateLastFrameMovementDataBasedOnRequestedAnimation {
extern const NiPoint3 NiPoint3_ZERO; // NiPoint3::ZERO

class NiPoint3A : public NiPoint3
{
public:
    float w;
    NiPoint3A& operator=(const NiPoint3& p) { x = p.x; y = p.y; z = p.z; return *this; }
};

class IMovementState
{
public:
    float DenormalizeSpeed(float afSpeed) const;
};

class MovementHandlerAgentStandard
{
public:
    char pad00[0x10];
    IMovementState* pMovementState; // +0x10
    char pad18[0x20];
    int iSpeedType;                 // +0x38
    unsigned int uiRotationType;    // +0x3c
private:
    void UpdateLastFrameMovementDataBasedOnRequestedAnimation(float& arLastFrameMovementSpeed, NiPoint3A& arLastFrameMovementAngle, NiPoint3A& arLastFrameAngularVelocity) const;
};

void MovementHandlerAgentStandard::UpdateLastFrameMovementDataBasedOnRequestedAnimation(float& arLastFrameMovementSpeed, NiPoint3A& arLastFrameMovementAngle, NiPoint3A& arLastFrameAngularVelocity) const
{
    int iType = iSpeedType;
    if (iType == 0)
    {
        arLastFrameMovementSpeed = 0.0f;
    }
    else if (5.0f > arLastFrameMovementSpeed)
    {
        arLastFrameMovementSpeed = pMovementState->DenormalizeSpeed(iType == 2 ? 2.0f : 1.0f);
    }
    unsigned int uiRot = uiRotationType;
    if ((uiRot & ~5u) == 0 && uiRot != 1)
        arLastFrameMovementAngle = NiPoint3_ZERO;
    arLastFrameAngularVelocity = NiPoint3_ZERO;
}
}   // namespace ns_MovementHandlerAgentStandard_UpdateLastFrameMovementDataBasedOnRequestedAnimation

// @f4 0x142553ac0  bspathfinding/bspathingstream.h:142
namespace ns_BSPathingStreamRead_ReadEnum_MovementHandlerAgentStandard_STATE {
// An object; slot 4 writes a 32-bit value and returns a status.
struct Source {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void* GetValue(uint32_t* value);
};

// Read the source's value into `*value` (through a local) and pass its status back.
void* BSPathingStreamRead_ReadEnum_MovementHandlerAgentStandard_STATE(Source* source, uint32_t* areRetValue)
{
    uint32_t result;
    void* status = source->GetValue(&result);
    *areRetValue = result;
    return status;
}
}   // namespace ns_BSPathingStreamRead_ReadEnum_MovementHandlerAgentStandard_STATE

// @f4 0x142553af0  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_MovementHandlerAgentStandard {
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementAgent;
class MovementHandlerAgentStandard;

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
class AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentStandard, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > : public BSTDerivedCreator<MovementHandlerAgentStandard, MovementAgent > {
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
class AutoRegisterCreator<MovementHandlerAgentStandard, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentStandard, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<MovementHandlerAgentStandard, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentStandard, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_MovementHandlerAgentStandard

// @f4 0x142553b40  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_MovementHandlerAgentStandard {
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementAgent;
class MovementHandlerAgentStandard;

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
AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentStandard, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<MovementAgent>* creator = this;
    BSTSingletonImplicit_QInstance_MovementAgent()->creators.BSTScatterTableBase_SetAtImpl_MovementAgent(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_MovementHandlerAgentStandard

// @f4 0x142553b90  bspathfinding/MovementAgent.h:166
namespace ns_AutoRegisterMovementAgentCreator_MovementHandlerAgentStandard_ctor {
// Vtables stored into the object during construction.
extern void* AutoRegisterFactory_vftable_MovementHandlerAgentStandard;
extern void* AutoRegisterMovementAgentCreator_MovementHandlerAgentStandard_vftable;

FactoryBase* BSTSingletonImplicit_QInstance_MovementAgent(CreatorObject* object);
void BSTScatterTableBase_SetAtImpl_MovementAgent(void* subobject, void* manager, CreatorObject** owner);
void MovementAgent_RegisterSaveType(bool flag, void* manager);

// Constructs the creator: registers it with the factory manager
// under the factory vtable, then switches to the creator's own vtable and finishes the registration.
CreatorObject* AutoRegisterMovementAgentCreator_MovementHandlerAgentStandard_ctor(CreatorObject* object, void* arIdentifier, bool aucSaveType)
{
    object->vtable = &AutoRegisterFactory_vftable_MovementHandlerAgentStandard;
    CreatorObject* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_MovementAgent(object);
    BSTScatterTableBase_SetAtImpl_MovementAgent(&base->field_08, arIdentifier, &self);
    object->vtable = &AutoRegisterMovementAgentCreator_MovementHandlerAgentStandard_vftable;
    MovementAgent_RegisterSaveType(aucSaveType, arIdentifier);
    return object;
}
}   // namespace ns_AutoRegisterMovementAgentCreator_MovementHandlerAgentStandard_ctor

// @f4 0x142553d30
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MovementHandlerAgentStandard {
class MovementAgent;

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
//   AutoRegisterCreator<MovementHandlerAgentStandard, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementAgent>* AutoRegisterCreator_MovementHandlerAgentStandard_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* creator, uint32_t flags)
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
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MovementHandlerAgentStandard

// @f4 0x142553d80
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MovementHandlerAgentStandard {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class MovementAgent;

// src: RTTI (IBSTCreator<MovementAgent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_MovementHandlerAgentStandard(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::AutoRegisterFactory_scalar_deleting_dtor_MovementHandlerAgentStandard(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MovementHandlerAgentStandard

// @f4 0x142553dd0
namespace ns_AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementHandlerAgentStandard {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class MovementAgent;

// src: RTTI (IBSTCreator<MovementAgent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementHandlerAgentStandard(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementHandlerAgentStandard(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementHandlerAgentStandard

// @f4 0x142553e20
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_MovementHandlerAgentStandard {
class MovementAgent;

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
//   BSTDerivedCreator<MovementHandlerAgentStandard, MovementAgent>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementAgent>* BSTDerivedCreator_MovementHandlerAgentStandard_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* creator, uint32_t flags)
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
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_MovementHandlerAgentStandard

// @f4 0x142553e70
namespace ns_MovementHandlerAgentStandard_scalar_deleting_dtor {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
    unsigned char m20; // +0x20
};

struct Object2
{
    void* m0; // +0x0
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MovementHandlerAgentStandard_vftable_MovementAgent[];
extern unsigned char MovementHandlerAgentStandard_vftable_IMovementHandlerAgent[];
extern unsigned char MovementHandlerAgentStandard_vftable_IMovementTweenerAgent[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* MovementAgent_dtor(void*);
void* IPipelineStageInterface_dtor(void*);

void* MovementHandlerAgentStandard_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m0 = MovementHandlerAgentStandard_vftable_MovementAgent;
    apArg1->m18 = MovementHandlerAgentStandard_vftable_IMovementHandlerAgent;
    Object2* sub = (Object2*)&apArg1->m20;
    sub->m0 = MovementHandlerAgentStandard_vftable_IMovementTweenerAgent;
    IPipelineStageInterface_dtor(sub);
    IPipelineStageInterface_dtor(&apArg1->m18);
    MovementAgent_dtor(apArg1);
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
}   // namespace ns_MovementHandlerAgentStandard_scalar_deleting_dtor

// @f4 0x142553f10  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_MovementHandlerAgentStandard_MovementAgent_Create {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class MovementAgent;

class MovementHandlerAgentStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
MovementAgent* MovementHandlerAgentStandard_ctor(void* memory);  // MovementHandlerAgentStandard's constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<MovementHandlerAgentStandard, MovementAgent>'s vtable, shared by the factory classes built on it). Makes a new MovementHandlerAgentStandard on the
// engine heap for this creator.
MovementAgent* Create(BSTDerivedCreator<MovementHandlerAgentStandard, MovementAgent>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x90, 0, false);
    if (memory) {
        return MovementHandlerAgentStandard_ctor(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_MovementHandlerAgentStandard_MovementAgent_Create

// @f4 0x142554060  bssystem/bstcreatefactory.h:111
#pragma push_macro("MovementAgent_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_MovementHandlerAgentStandard_MovementAgent_Destroy {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef MovementAgent_DESTRUCTOR_DECLARED
#define MovementAgent_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_MovementHandlerAgentStandard_MovementAgent_Destroy(void*, MovementAgent* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_MovementHandlerAgentStandard_MovementAgent_Destroy
#pragma pop_macro("MovementAgent_DESTRUCTOR_DECLARED")

// @f4 0x142554080  bspathfinding/movementhandlerupdatedata.h:160
namespace ns_MovementHandlerUpdateDataSmallDelta_GetDataForActionOrGoal {
struct Object
{
    uint8_t unknown000[0xac];
    uint8_t flag0ac;
    uint8_t unknown0ad[3];
    uint32_t value0b0;
    uint32_t value0b4;
    uint8_t unknown0b8;
    uint8_t flag0b9;
    uint8_t unknown0ba[2];
    uint32_t value0bc;
    uint32_t value0c0;
};

bool MovementHandlerUpdateDataSmallDelta_GetDataForActionOrGoal(Object* object, uint32_t* arfGoalOrActionSpeed, uint32_t* arfGoalOrActionDistance)
{
    bool result;
    if (object->flag0b9)
    {
        uint32_t value = object->value0c0;
        result = true;
        *arfGoalOrActionSpeed = value;
        *arfGoalOrActionDistance = object->value0bc;
    }
    else if (object->flag0ac)
    {
        *arfGoalOrActionSpeed = object->value0b4;
        *arfGoalOrActionDistance = object->value0b0;
        result = true;
    }
    else
        result = false;
    return result;
}
}   // namespace ns_MovementHandlerUpdateDataSmallDelta_GetDataForActionOrGoal

// @f4 0x142b3f640  bscore/bscoremath.h:47
namespace ns_init_DEG_15_MovementHandlerAgentStandard {
extern float DEG_1_MovementHandlerAgentStandard;
extern float real_41700000;
extern float DEG_15_MovementHandlerAgentStandard;

void init_DEG_15_MovementHandlerAgentStandard()
{
	DEG_15_MovementHandlerAgentStandard = real_41700000 * DEG_1_MovementHandlerAgentStandard;
}
}   // namespace ns_init_DEG_15_MovementHandlerAgentStandard

// @f4 0x142b3f660  bscore/bscoremath.h:56
namespace ns_init_DEG_180_MovementHandlerAgentStandard {
extern float DEG_1_MovementHandlerAgentStandard;
extern float real_43340000;
extern float DEG_180_MovementHandlerAgentStandard;

void init_DEG_180_MovementHandlerAgentStandard()
{
	DEG_180_MovementHandlerAgentStandard = real_43340000 * DEG_1_MovementHandlerAgentStandard;
}
}   // namespace ns_init_DEG_180_MovementHandlerAgentStandard

// @f4 0x142b3f680  bscore/bscoremath.h:44
namespace ns_init_DEG_1_MovementHandlerAgentStandard {
extern float DEG_TO_RAD_MovementHandlerAgentStandard;
extern float DEG_1_MovementHandlerAgentStandard;

void init_DEG_1_MovementHandlerAgentStandard()
{
    DEG_1_MovementHandlerAgentStandard = DEG_TO_RAD_MovementHandlerAgentStandard;
}
}   // namespace ns_init_DEG_1_MovementHandlerAgentStandard

// @f4 0x142b3f6a0  bscore/bscoremath.h:52
namespace ns_init_DEG_90_MovementHandlerAgentStandard {
extern float DEG_1_MovementHandlerAgentStandard;
extern float real_42b40000;
extern float DEG_90_MovementHandlerAgentStandard;

void init_DEG_90_MovementHandlerAgentStandard()
{
	DEG_90_MovementHandlerAgentStandard = real_42b40000 * DEG_1_MovementHandlerAgentStandard;
}
}   // namespace ns_init_DEG_90_MovementHandlerAgentStandard

// @f4 0x142b3f7e0  bspathfinding/MovementHandlerAgentStandard.cpp:65
namespace ns_init_bAttemptMovementTransitionAnimationsS {
extern __declspec(thread) int32_t etMemContextS;
struct RegistryEntry;
extern RegistryEntry bAttemptMovementTransitionAnimationsS;

struct Registry
{
    virtual void Clear() = 0;
    virtual void Register(RegistryEntry* entry) = 0;
};
extern Registry* SettingT_INISettingCollection_pCollection;

void SettingT_INISettingCollection_InitCollection();
void atexit_bAttemptMovementTransitionAnimationsS();
int atexit_atonexit(void (*cleanup)());

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }
    void Leave() { etMemContextS = previous; }
};

int init_bAttemptMovementTransitionAnimationsS()
{
    AllocationContextScope context;
    context.Enter(0x63);
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Register(&bAttemptMovementTransitionAnimationsS);
    context.Leave();
    return atexit_atonexit(atexit_bAttemptMovementTransitionAnimationsS);
}
}   // namespace ns_init_bAttemptMovementTransitionAnimationsS

// @f4 0x142b3f840  bspathfinding/MovementHandlerAgentStandard.cpp:64
namespace ns_init_bAttemptTurnToRunAnimationsS {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bAttemptTurnToRunAnimationsS;   // INISetting "bAttemptTurnToRunAnimations:Pathfinding"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bAttemptTurnToRunAnimationsS();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bAttemptTurnToRunAnimations:Pathfinding": registers it with the INISettingCollection.
// src: STRING "bAttemptTurnToRunAnimations:Pathfinding" (the key of the setting at bAttemptTurnToRunAnimationsS)
void InitINISetting_bAttemptTurnToRunAnimations_Pathfinding()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bAttemptTurnToRunAnimationsS);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_bAttemptTurnToRunAnimationsS);
}
}   // namespace ns_init_bAttemptTurnToRunAnimationsS

// @f4 0x142b3f8a0  bspathfinding/MovementHandlerAgentStandard.cpp:63
namespace ns_init_bTweenToFullRotationSpeedS {
// dynamic initializer for 'bTweenToFullRotationSpeedS'  // src: PDB 1.10.155

extern unsigned tls_index;                        // _tls_index
extern unsigned __int64 SettingT_INISettingCollection_pCollection;                // INISettingCollection instance
extern unsigned char bTweenToFullRotationSpeedS[];                 // bTweenToFullRotationSpeedS setting
extern "C" __declspec(thread) int etMemContextS;      // dynamic-initialization guard

void SettingT_INISettingCollection_InitCollection();                    // initialize the INI settings collection
__int64 atexit_atonexit(__int64);          // register an atexit callback
void atexit_bTweenToFullRotationSpeedS();                    // atexit destructor for the setting

typedef void (*AddSettingFn)(void* collection, void* setting);

__int64 init_bTweenToFullRotationSpeedS()
{
    int savedGuard = etMemContextS;
    etMemContextS = 99;

    SettingT_INISettingCollection_InitCollection();

    void* collection = (void*)SettingT_INISettingCollection_pCollection;
    AddSettingFn* vtable = *(AddSettingFn**)collection;
    vtable[1](collection, bTweenToFullRotationSpeedS);

    etMemContextS = savedGuard;

    return atexit_atonexit((__int64)atexit_bTweenToFullRotationSpeedS);
}
}   // namespace ns_init_bTweenToFullRotationSpeedS

// @f4 0x142b3f9e0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementHandlerAgentStandard {
extern float DEG_15_MovementHandlerAgentStandard;
extern float fMaxAngleToConsiderForwardC_MovementHandlerAgentStandard;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementHandlerAgentStandard()
{
    fMaxAngleToConsiderForwardC_MovementHandlerAgentStandard = DEG_15_MovementHandlerAgentStandard;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementHandlerAgentStandard

// @f4 0x142b3fa70  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_MovementHandlerAgentStandard {
extern float DEG_1_MovementHandlerAgentStandard;
extern float fSmallAngleS_MovementHandlerAgentStandard;

void init_Movement_Constants_fSmallAngleS_MovementHandlerAgentStandard()
{
    fSmallAngleS_MovementHandlerAgentStandard = DEG_1_MovementHandlerAgentStandard;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_MovementHandlerAgentStandard

// @f4 0x142b3fa90  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MovementHandlerAgentStandard {
extern float DEG_1_MovementHandlerAgentStandard;
extern float fSmallAngleSpeedS_MovementHandlerAgentStandard;

void init_Movement_Constants_fSmallAngleSpeedS_MovementHandlerAgentStandard()
{
    fSmallAngleSpeedS_MovementHandlerAgentStandard = DEG_1_MovementHandlerAgentStandard;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MovementHandlerAgentStandard

// @f4 0x142c03ce0
namespace ns_atexit_autoRegisterMovementHandlerAgentStandard {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_MovementAgent_vftable;
extern void* autoRegisterMovementHandlerAgentStandard;

void atexit_autoRegisterMovementHandlerAgentStandard()
{
    autoRegisterMovementHandlerAgentStandard = &IBSTCreator_MovementAgent_vftable;
}
}   // namespace ns_atexit_autoRegisterMovementHandlerAgentStandard

// @f4 0x142c03cf0
namespace ns_atexit_bAttemptMovementTransitionAnimationsS {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* bAttemptMovementTransitionAnimationsS;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bAttemptMovementTransitionAnimations:Pathfinding" (the key of the setting at bAttemptMovementTransitionAnimationsS)
void DestroyINISetting_bAttemptMovementTransitionAnimations_Pathfinding()
{
	bAttemptMovementTransitionAnimationsS = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&bAttemptMovementTransitionAnimationsS));
	Setting_dtor(&bAttemptMovementTransitionAnimationsS);
}
}   // namespace ns_atexit_bAttemptMovementTransitionAnimationsS

// @f4 0x142c03d30
namespace ns_atexit_bAttemptTurnToRunAnimationsS {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* bAttemptTurnToRunAnimationsS;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bAttemptTurnToRunAnimations:Pathfinding" (the key of the setting at bAttemptTurnToRunAnimationsS)
void DestroyINISetting_bAttemptTurnToRunAnimations_Pathfinding()
{
	bAttemptTurnToRunAnimationsS = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&bAttemptTurnToRunAnimationsS));
	Setting_dtor(&bAttemptTurnToRunAnimationsS);
}
}   // namespace ns_atexit_bAttemptTurnToRunAnimationsS

// @f4 0x142c03d70
namespace ns_atexit_bTweenToFullRotationSpeedS {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* bTweenToFullRotationSpeedS;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bTweenToFullRotationSpeed:Pathfinding" (the key of the setting at bTweenToFullRotationSpeedS)
void DestroyINISetting_bTweenToFullRotationSpeed_Pathfinding()
{
	bTweenToFullRotationSpeedS = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&bTweenToFullRotationSpeedS));
	Setting_dtor(&bTweenToFullRotationSpeedS);
}
}   // namespace ns_atexit_bTweenToFullRotationSpeedS

// @f4 0x142c03db0
namespace ns_atexit_fMaxAngleDeltaToTurnInPlaceS {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* fMaxAngleDeltaToTurnInPlaceS;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fMaxAngleDeltaToTurnInPlace:Pathfinding" (the key of the setting at fMaxAngleDeltaToTurnInPlaceS)
void DestroyINISetting_fMaxAngleDeltaToTurnInPlace_Pathfinding()
{
	fMaxAngleDeltaToTurnInPlaceS = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fMaxAngleDeltaToTurnInPlaceS));
	Setting_dtor(&fMaxAngleDeltaToTurnInPlaceS);
}
}   // namespace ns_atexit_fMaxAngleDeltaToTurnInPlaceS

// @f4 0x142c03df0
namespace ns_atexit_fMaxAngleToConsiderFacingAndDirectionAlignedS {
// Dynamic atexit destructor for the INISettingCollection setting
// fMaxAngleToConsiderFacingAndDirectionAlignedS. // src: PDB 1.10.155
extern const unsigned char SettingT_INISettingCollection_vftable[]; // SettingT vftable
extern unsigned __int64 fMaxAngleToConsiderFacingAndDirectionAlignedS;      // setting object (vftable slot)
extern unsigned __int64 SettingT_INISettingCollection_pCollection;      // pointer to the settings collection

extern void SettingT_INISettingCollection_InitCollection();                       // InitCollection
extern void Setting_dtor(unsigned __int64* setting); // Setting::~Setting

struct SettingsCollectionVtable {
    void* reserved0;
    void* reserved8;
    void (*Remove)(void* collection, unsigned __int64* setting);
};

struct SettingsCollection {
    SettingsCollectionVtable* vftable;
};

void atexit_fMaxAngleToConsiderFacingAndDirectionAlignedS()
{
    fMaxAngleToConsiderFacingAndDirectionAlignedS = reinterpret_cast<unsigned __int64>(&SettingT_INISettingCollection_vftable);
    SettingT_INISettingCollection_InitCollection();
    SettingsCollection* collection = reinterpret_cast<SettingsCollection*>(SettingT_INISettingCollection_pCollection);
    collection->vftable->Remove(collection, &fMaxAngleToConsiderFacingAndDirectionAlignedS);
    Setting_dtor(&fMaxAngleToConsiderFacingAndDirectionAlignedS);
}
}   // namespace ns_atexit_fMaxAngleToConsiderFacingAndDirectionAlignedS

// @f4 0x142c03e30
namespace ns_atexit_fMaxAngleToCrossBlendS {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* fMaxAngleToCrossBlendS;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fMaxAngleToCrossBlend:Pathfinding" (the key of the setting at fMaxAngleToCrossBlendS)
void DestroyINISetting_fMaxAngleToCrossBlend_Pathfinding()
{
	fMaxAngleToCrossBlendS = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fMaxAngleToCrossBlendS));
	Setting_dtor(&fMaxAngleToCrossBlendS);
}
}   // namespace ns_atexit_fMaxAngleToCrossBlendS

// @f4 0x142c03e70
namespace ns_atexit_MovementHandlerAgentStandard_QClassAgentType_typeString {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char typeString_MovementHandlerAgentStandard;
void BSFixedString_dtor(void *object);

void atexit_MovementHandlerAgentStandard_QClassAgentType_typeString() { BSFixedString_dtor(&typeString_MovementHandlerAgentStandard); }
}   // namespace ns_atexit_MovementHandlerAgentStandard_QClassAgentType_typeString
