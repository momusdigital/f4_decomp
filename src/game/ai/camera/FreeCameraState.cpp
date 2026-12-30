// Functions of game/ai/camera/FreeCameraState in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiMatrix3.h"
#include <stdint.h>
#include "NiPoint3.h"
#include <intrin.h>
#include "shared/Member38_Object.h"
#include "shared/BSTPointDefaultOps.h"
#include "types/BGSSaveFormBuffer.h"
#include "types/BGSLoadGameBuffer.h"

// @f4 0x1412452b0  game/ai/camera/FreeCameraState.cpp:53
// src: RTTI
class BSInputEventUser
{
public:
    BSInputEventUser() {}
    virtual ~BSInputEventUser();

    void FreeCameraState_dtor();
};

// Installs the class vtable (the body of an empty constructor or destructor).
void BSInputEventUser::FreeCameraState_dtor()
{
    this->BSInputEventUser::BSInputEventUser();
}

// @f4 0x1412452d0  game/ai/camera/FreeCameraState.cpp:58
namespace ns_FreeCameraState_Begin {
// src: modding community (Setting: a game setting, its value at +8)
struct FreeCameraSetting {
    void* vtable;
    float value;   // 08
    uint32_t pad0C;
    const char* name;  // 10
};

// src: modding community (NiPoint2)
struct FreeCameraPoint2 {
    float x;
    float y;
};

extern FreeCameraSetting fTriggerDeadzone_G;  // the first setting the free camera overrides
extern FreeCameraSetting fMovementAxisDeadzone_G;  // the second one
extern float fFreeCameraTriggerDeadzone_G_uValue_str;              // the first setting's free-camera value
extern float fSavedTriggerDeadzone;              // the saved values, restored when the camera ends
extern float fSavedMovementDeadzone;
extern FreeCameraPoint2 BSTPoint2_float_BSTPointDefaultOps_float_ZERO;   // NiPoint2::ZERO
extern void* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;              // the player controls

void SettingHandlerMap_SettingUpdated(FreeCameraSetting* setting);              // reports a changed setting
void BSInputEnableManager_ForceUserEventEnabled(void* controls, int context, bool enable);  // switches the input context

// src: RTTI (.?AVFreeCameraState@@, a TESCameraState); fields from this function
struct FreeCameraState {
    uint8_t unk00[0x3c];
    FreeCameraPoint2 UpDown;  // 3C
    uint8_t unk44[0x10];
    uint16_t iWorldZDirection;             // 54
};

// src: modding community (TESCameraState::Begin, slot 9, overridden by FreeCameraState) and RTTI. Saves and overrides
// two camera settings, resets the state's rotation, and switches to input context 3.
void Begin(FreeCameraState* state)
{
    fSavedTriggerDeadzone = fTriggerDeadzone_G.value;
    fTriggerDeadzone_G.value = fFreeCameraTriggerDeadzone_G_uValue_str;
    SettingHandlerMap_SettingUpdated(&fTriggerDeadzone_G);
    fSavedMovementDeadzone = fMovementAxisDeadzone_G.value;
    fMovementAxisDeadzone_G.value = 0.0f;
    SettingHandlerMap_SettingUpdated(&fMovementAxisDeadzone_G);
    state->iWorldZDirection = 0;
    state->UpDown.x = BSTPoint2_float_BSTPointDefaultOps_float_ZERO.x;
    state->UpDown.y = BSTPoint2_float_BSTPointDefaultOps_float_ZERO.y;
    BSInputEnableManager_ForceUserEventEnabled(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, 3, true);
}
}   // namespace ns_FreeCameraState_Begin

// @f4 0x141245370  game/ai/camera/FreeCameraState.cpp:73
namespace ns_FreeCameraState_End {
extern unsigned char fMovementAxisDeadzone_G[];
extern float fMovementAxisDeadzone_G_uValue_str;
extern unsigned char fTriggerDeadzone_G[];
extern float fTriggerDeadzone_G_uValue_str;
extern void* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;
extern float fSavedTriggerDeadzone;
extern float fSavedMovementDeadzone;

void BSInputEnableManager_ClearForcedState(void*);
void SettingHandlerMap_SettingUpdated(void*);

void FreeCameraState_End()
{
    fTriggerDeadzone_G_uValue_str = fSavedTriggerDeadzone;
    SettingHandlerMap_SettingUpdated(fTriggerDeadzone_G);
    fMovementAxisDeadzone_G_uValue_str = fSavedMovementDeadzone;
    SettingHandlerMap_SettingUpdated(fMovementAxisDeadzone_G);
    BSInputEnableManager_ClearForcedState(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager);
}
}   // namespace ns_FreeCameraState_End

// @f4 0x141245560  game/ai/camera/FreeCameraState.cpp:184
namespace ns_FreeCameraState_GetRotation {

void NiMatrix3_FromEulerAnglesZXY(NiMatrix3* matrix, float x, float y, float z); // FromEulerAnglesXYZ
void NiQuaternion_FromRotation(void* rotation, const NiMatrix3* matrix);      // NiQuaternion::FromRotation

// src: RTTI
class FreeCameraState
{
public:
    void GetRotation(void* rotation);

    uint8_t unk00[0x34];
    float   yaw;   // 0x34
    float   pitch; // 0x38
};

// Virtual slot 12: the camera rotation from its pitch and yaw.
void FreeCameraState::GetRotation(void* arRotation)
{
    NiMatrix3 rotMat;
    NiMatrix3_FromEulerAnglesZXY(&rotMat, pitch, yaw, 0.0f);
    NiQuaternion_FromRotation(arRotation, &rotMat);
}
}   // namespace ns_FreeCameraState_GetRotation

// @f4 0x1412455a0  game/ai/camera/FreeCameraState.cpp:207
// src: REASONED copies the observed fields in order.
void CopyDword28To0And2CTo4And30To8(const uint32_t* src, uint32_t* dest) {
    dest[0] = src[10];
    dest[1] = src[11];
    dest[2] = src[12];
}

// @f4 0x1412455c0  game/ai/camera/FreeCameraState.cpp:195
namespace ns_FreeCameraState_SetRotation {
struct Localm38;
struct FreeCameraState;
struct Local8;

struct Localm38
{
	char pad00[0x30];
};

struct Member34_Object
{
	char data[0x4];
};

struct FreeCameraState
{
	char pad00[0x34];
	Member34_Object Rotation;
	Member38_Object k38;
    void SetRotation(unsigned __int64 auiArg1);
};

struct Local8
{
	char pad00[0x8];
};

void NiQuaternion_ToRotation(unsigned __int64, void*);
void NiMatrix3_ToEulerAnglesZXY(void*, void*, void*, void*);

void FreeCameraState::SetRotation(unsigned __int64 arRotation)
{
	Localm38 rotMat;
	Local8 funused;
	NiQuaternion_ToRotation(arRotation, &rotMat);
	NiMatrix3_ToEulerAnglesZXY(&rotMat, &k38, &Rotation, &funused);
}
}   // namespace ns_FreeCameraState_SetRotation

// @f4 0x141245600  game/ai/camera/FreeCameraState.cpp:215
namespace ns_FreeCameraState_ShouldHandleEvent {
class FreeCameraState;
struct GlobalState
{
    uint8_t unk00[0x1aa];
    uint8_t flag;
};

extern GlobalState* BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern uint8_t bUseDebugGamepad_uValue_str;
extern uint32_t UserEvents_QRun_local_static_guard;
extern uint64_t UserEvents_QRun_RunStr;
extern uint64_t strCameraZUp;
extern uint64_t strCameraZDown;
extern uint64_t strWorldZUp;
extern uint64_t strWorldZDown;
extern uint64_t strLockToZPlane;
extern const char str_Run[];
extern uint8_t atexit_UserEvents_QRun_RunStr[];

void BSFixedString_ctor_char(uint64_t* storage, const char* text);
void atexit_atonexit(void* target);

struct InputEvent;

struct ResultObject
{
    uint64_t name;
};

struct ObjectVtable
{
    void* unk00;
    void* unk08;
    ResultObject* (*unk10)(InputEvent* self);
};

struct InputEvent
{
    ObjectVtable* vtable;
    uint8_t unk08[4];
    uint32_t _DeviceID;
};

bool FreeCameraState_ShouldHandleEvent(FreeCameraState* unused, InputEvent* apEvent)
{
    if (BSTSingletonSDMBase_pinstanceS_PlayerCamera->flag != 0 && bUseDebugGamepad_uValue_str != 0 && apEvent->_DeviceID == 1)
        return true;

    ResultObject* result = apEvent->vtable->unk10(apEvent);

    uint32_t flags = UserEvents_QRun_local_static_guard;
    if ((flags & 1) == 0)
    {
        UserEvents_QRun_local_static_guard = flags | 1;
        BSFixedString_ctor_char(&UserEvents_QRun_RunStr, str_Run);
        atexit_atonexit(atexit_UserEvents_QRun_RunStr);
    }

    uint64_t name = result->name;
    return name == UserEvents_QRun_RunStr ||
           name == strCameraZUp ||
           name == strCameraZDown ||
           name == strWorldZUp ||
           name == strWorldZDown ||
           name == strLockToZPlane;
}
}   // namespace ns_FreeCameraState_ShouldHandleEvent

// @f4 0x141245870  game/ai/camera/FreeCameraState.cpp:280
namespace ns_FreeCameraState_HandleEvent_ThumbstickEvent {
class PlayerCamera {
private:
    char cameraState[0x1aa];

public:
    bool useGamepadForFreeCamera;
};

extern PlayerCamera* BSTSingletonSDMBase_pinstanceS_PlayerCamera;

class ThumbstickEvent {
private:
    char inputEventData[0x30];

public:
    enum THUMBSTICK_ID {
        kLeft = 0xB,
        kRight = 0xC,
    };

    THUMBSTICK_ID thumbstick;
    bool handled;
    float x;
    float y;
};

class FreeCameraState {
public:
    virtual void HandleEvent(const ThumbstickEvent* event);

private:
    struct NiPoint2 {
        NiPoint2(float xValue, float yValue) : x(xValue), y(yValue) {}
        NiPoint2& operator=(const NiPoint2& point) {
            x = point.x;
            y = point.y;
            return *this;
        }

        float x;
        float y;
    };

    char cameraState[0x3c];
    NiPoint2 moveInput;
    NiPoint2 lookInput;
};

// src: PC_PDB_2019 0x141245870
void FreeCameraState::HandleEvent(const ThumbstickEvent* apEvent) {
    if (BSTSingletonSDMBase_pinstanceS_PlayerCamera->useGamepadForFreeCamera) {
        switch (apEvent->thumbstick) {
        case ThumbstickEvent::kLeft:
            moveInput = NiPoint2(apEvent->x, apEvent->y);
            break;
        case ThumbstickEvent::kRight:
            lookInput = NiPoint2(apEvent->x, apEvent->y);
            break;
        }
    }
}
}   // namespace ns_FreeCameraState_HandleEvent_ThumbstickEvent

// @f4 0x1412458c0  game/ai/camera/FreeCameraState.cpp:300
namespace ns_FreeCameraState_SaveGame {
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t count);
extern "C" void BGSSaveGameBuffer_SaveDataEndian(void* self, const void* src, uint32_t a, uint32_t b, uint32_t c);

struct FreeCameraState {
    uint8_t unk00[0x28];
    float Translation_x;
    float Translation_y;
    float Translation_z;
    uint8_t unk34[8];
    uint8_t unk3c[0x18];
    uint16_t iWorldZDirection;
    uint8_t bRunInput;
    uint8_t bLockToZPlane;
};

struct BGSSaveFormBuffer {
    uint8_t unk00[8];
    uint8_t* Buffer;
    uint32_t iBufferSize;
    uint32_t iBufferPosition;
};

extern "C" void FreeCameraState_SaveGame(FreeCameraState* src, BGSSaveFormBuffer* apSaveGameBuffer)
{
    uint32_t idx = apSaveGameBuffer->iBufferPosition + 0xc;
    float f28 = src->Translation_x;
    float f2c = src->Translation_y;
    float f30 = src->Translation_z;
    if (idx > apSaveGameBuffer->iBufferSize) {
        BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, idx);
    }
    uint8_t* p = apSaveGameBuffer->Buffer + apSaveGameBuffer->iBufferPosition;
    *reinterpret_cast<float*>(p) = f28;
    *reinterpret_cast<float*>(p + 4) = f2c;
    *reinterpret_cast<float*>(p + 8) = f30;
    apSaveGameBuffer->iBufferPosition = idx;

    BGSSaveGameBuffer_SaveDataEndian(apSaveGameBuffer, &src->unk34, 8, 4, 0);
    BGSSaveGameBuffer_SaveDataEndian(apSaveGameBuffer, &src->unk3c, 8, 4, 0);

    uint32_t idx2 = apSaveGameBuffer->iBufferPosition + 2;
    uint16_t u542 = src->iWorldZDirection;
    if (idx2 > apSaveGameBuffer->iBufferSize) {
        BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, idx2);
    }
    *reinterpret_cast<uint16_t*>(apSaveGameBuffer->Buffer + apSaveGameBuffer->iBufferPosition) = u542;
    apSaveGameBuffer->iBufferPosition = idx2;

    uint32_t idx3 = idx2 + 1;
    uint8_t u562 = src->bRunInput;
    if (idx3 > apSaveGameBuffer->iBufferSize) {
        BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, idx3);
    }
    *(apSaveGameBuffer->Buffer + apSaveGameBuffer->iBufferPosition) = u562;
    apSaveGameBuffer->iBufferPosition = idx3;

    uint32_t idx4 = idx3 + 1;
    uint8_t u572 = src->bLockToZPlane;
    if (idx4 > apSaveGameBuffer->iBufferSize) {
        BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, idx4);
    }
    *(apSaveGameBuffer->Buffer + apSaveGameBuffer->iBufferPosition) = u572;
    apSaveGameBuffer->iBufferPosition = idx4;
}
}   // namespace ns_FreeCameraState_SaveGame

// @f4 0x141245a00  game/ai/camera/FreeCameraState.cpp:312
namespace ns_FreeCameraState_LoadGame {
class BGSLoadFormBuffer;
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_PlayerCamera;

// src: PDB 1.10.155 - BSTPoint2<float, BSTPointDefaultOps<float> >
struct BSTPoint2Float
{
    float x;
    float y;
};

// src: PDB 1.10.155 - FreeCameraState layout (TESCameraState base is 0x28 bytes)
struct FreeCameraState
{
    char base[0x28];
    NiPoint3 Translation;       // 0x28
    BSTPoint2Float Rotation;    // 0x34
    BSTPoint2Float UpDown;      // 0x3c
    BSTPoint2Float LeftThumbstick;  // 0x44
    BSTPoint2Float RightThumbstick; // 0x4c
    short iWorldZDirection;     // 0x54
    bool bRunInput;             // 0x56
    bool bLockToZPlane;         // 0x57

    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);  // src: PDB 1.10.155
};

extern "C" bool PlayerCamera_QCameraEquals(unsigned __int64 camera, unsigned int cameraId);
extern "C" void BGSLoadGameBuffer_LoadDataEndian(void* buffer, void* data, unsigned int size, unsigned int elemSize);

// src: PDB 1.10.155 - FreeCameraState::LoadGame
void FreeCameraState::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    NiPoint3 tempPosition;
    char tempData;
    bool* pLastData;

    if (!PlayerCamera_QCameraEquals(BSTSingletonSDMBase_pinstanceS_PlayerCamera, 3))
    {
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &this->Translation, sizeof(this->Translation), sizeof(float));
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &this->Rotation, 8, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &this->UpDown, 8, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &this->iWorldZDirection, 2, 2);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &this->bRunInput, 1, 1);
        pLastData = &this->bLockToZPlane;
    }
    else
    {
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &tempPosition, sizeof(tempPosition), sizeof(float));
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &tempData, 8, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &tempData, 8, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &tempData, 2, 2);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &tempData, 1, 1);
        pLastData = (bool*)&tempData;
    }
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, pLastData, 1, 1);
}
}   // namespace ns_FreeCameraState_LoadGame

// @f4 0x141245b30  game/ai/camera/FreeCameraState.cpp:337
namespace ns_FreeCameraState_Revert {
// src: PC_PDB_2019 0x141245b30 (function name, parameter name)
// src: PDB 1.10.155 (class, member, method and static names, bases, slots, layouts)



// src: PDB 1.10.155 (member, GetRevertOnly; the flag's bit from the game's own copy of GetRevertOnly, 0x14042b580;
// the size, 0x28)
class BGSLoadFormData
{
public:
    bool GetRevertOnly() { return ((usFlags >> 2) & 1) != 0; }

private:
    uint8_t unknown000[0x20];
    unsigned short usFlags;
    uint8_t unknown022[0x6];
};

// src: PDB 1.10.155 (bases)
class BGSLoadFormBuffer : public BGSLoadGameBuffer, public BGSLoadFormData
{
};

// src: PDB 1.10.155 (members, the copy assignment it declares, with its parameter)
class NiPoint3
{
public:
    NiPoint3& operator=(const NiPoint3& arOther)
    {
        x = arOther.x;
        y = arOther.y;
        z = arOther.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

// src: PDB 1.10.155 (members, the copy assignment it declares, with its parameter)
template <class T>
class BSTPoint2Base
{
public:
    BSTPoint2Base& operator=(const BSTPoint2Base& arPointBase)
    {
        x = arPointBase.x;
        y = arPointBase.y;
        return *this;
    }

    T x;
    T y;
};


// src: PDB 1.10.155 (bases)
template <class T, class Ops>
class BSTPoint2 : public BSTPoint2Base<T>, private Ops
{
};

// NiPoint3::ZERO (src: PDB 1.10.155), not named in the shared map
extern const NiPoint3 NiPoint3_ZERO;
// BSTPoint2<float, BSTPointDefaultOps<float> >::ZERO (src: PDB 1.10.155), the one instance this unit reads, not named
// in the shared map
extern const BSTPoint2<float, BSTPointDefaultOps<float> > BSTPoint2_float_BSTPointDefaultOps_float_ZERO;

// src: PDB 1.10.155 (the virtual destructor, SaveGame, LoadGame and Revert in slots 14 to 16; the size, 0x28)
class TESCameraState
{
public:
    virtual ~TESCameraState();
    virtual void unknownVirtual008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void Begin();
    virtual void End();
    virtual void Update();
    virtual void GetRotation();
    virtual void GetTranslation();
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
    virtual void Revert(BGSLoadFormBuffer* apLoadGameBuffer);

private:
    uint8_t unknown008[0x20];
};

// src: PDB 1.10.155 (base, members, Revert; the size, 0x58)
class FreeCameraState : public TESCameraState
{
public:
    virtual void Revert(BGSLoadFormBuffer* apLoadGameBuffer);

private:
    NiPoint3 Translation;
    BSTPoint2<float, BSTPointDefaultOps<float> > Rotation;
    BSTPoint2<float, BSTPointDefaultOps<float> > UpDown;
    uint8_t unknown044[0x10];
    short iWorldZDirection;
    bool bRunInput;
    bool bLockToZPlane;
};

// On a revert-only load, puts the camera back at the origin with no rotation or vertical movement and clears its
// direction and input flags.
void FreeCameraState::Revert(BGSLoadFormBuffer* apLoadGameBuffer)
{
    if (apLoadGameBuffer->GetRevertOnly())
    {
        Translation = NiPoint3_ZERO;
        Rotation = BSTPoint2_float_BSTPointDefaultOps_float_ZERO;
        UpDown = BSTPoint2_float_BSTPointDefaultOps_float_ZERO;
        iWorldZDirection = 0;
        bRunInput = false;
        bLockToZPlane = false;
    }
}
}   // namespace ns_FreeCameraState_Revert

// @f4 0x141245f80  game/savegame/buffers/BGSSaveGameBuffer.h:102
namespace ns_BGSSaveGameBuffer_SaveData_float {
void BGSSaveGameBuffer_SaveDataEndian(void*, void*, void*, uint32_t, uint32_t);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void BGSSaveGameBuffer_SaveData_float(void* self, void* apData, void* auiSize, uint32_t aiUnusuedMetaDataArg)
{
    BGSSaveGameBuffer_SaveDataEndian(self, apData, auiSize, 4, aiUnusuedMetaDataArg);
}
}   // namespace ns_BGSSaveGameBuffer_SaveData_float

// @f4 0x142ac35e0  bscore/BSTScatterTable.h:163
extern float Scaleform_Render_Matrix3x4_float_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Scaleform_Render_Matrix3x4_float_Identity[row][col] = 0.0f;
    Scaleform_Render_Matrix3x4_float_Identity[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[2][2] = 1.0f;
}

// @f4 0x142ac37f0  game/ai/camera/FreeCameraState.cpp:46
namespace ns_init_strCameraZDown {
class BSFixedString;

extern BSFixedString strCameraZDown;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_strCameraZDown();

// src: The initializer's string literal supplies the name.
void InitializeCameraZDownFixedString()
{
    BSFixedString_ctor_char(&strCameraZDown, "CameraZDown");
    atexit_atonexit(atexit_strCameraZDown);
}
}   // namespace ns_init_strCameraZDown

// @f4 0x142ac3820  game/ai/camera/FreeCameraState.cpp:45
namespace ns_init_strCameraZUp {
class BSFixedString;

extern BSFixedString strCameraZUp;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_strCameraZUp();

// src: The initializer's string literal supplies the name.
void InitializeCameraZUpFixedString()
{
    BSFixedString_ctor_char(&strCameraZUp, "CameraZUp");
    atexit_atonexit(atexit_strCameraZUp);
}
}   // namespace ns_init_strCameraZUp

// @f4 0x142ac3850  game/ai/camera/FreeCameraState.cpp:49
namespace ns_init_strLockToZPlane {
class BSFixedString;

extern BSFixedString strLockToZPlane;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_strLockToZPlane();

// src: The initializer's string literal supplies the name.
void InitializeLockToZPlaneFixedString()
{
    BSFixedString_ctor_char(&strLockToZPlane, "LockToZPlane");
    atexit_atonexit(atexit_strLockToZPlane);
}
}   // namespace ns_init_strLockToZPlane

// @f4 0x142ac3880  game/ai/camera/FreeCameraState.cpp:48
class BSFixedString;

extern BSFixedString strWorldZDown;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_strWorldZDown();
extern int atexit_atonexit(void (*cleanup)());

void init_strWorldZDown()
{
    BSFixedString_ctor_char(&strWorldZDown, "WorldZDown");
    atexit_atonexit(atexit_strWorldZDown);
}

// @f4 0x142ac38b0  game/ai/camera/FreeCameraState.cpp:47
namespace ns_init_strWorldZUp {
class BSFixedString;

extern BSFixedString strWorldZUp;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_strWorldZUp();
extern int atexit_atonexit(void (*cleanup)());

void init_strWorldZUp()
{
    BSFixedString_ctor_char(&strWorldZUp, "WorldZUp");
    atexit_atonexit(atexit_strWorldZUp);
}
}   // namespace ns_init_strWorldZUp

// @f4 0x142beecc0
namespace ns_atexit_strCameraZDown {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strCameraZDown;
void BSFixedString_dtor(void *object);

void atexit_strCameraZDown() { BSFixedString_dtor(&strCameraZDown); }
}   // namespace ns_atexit_strCameraZDown

// @f4 0x142beecd0
namespace ns_atexit_strCameraZUp {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strCameraZUp;
void BSFixedString_dtor(void *object);

void atexit_strCameraZUp() { BSFixedString_dtor(&strCameraZUp); }
}   // namespace ns_atexit_strCameraZUp

// @f4 0x142beece0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strLockToZPlane;
void BSFixedString_dtor(void *object);

void atexit_strLockToZPlane() { BSFixedString_dtor(&strLockToZPlane); }

// @f4 0x142beecf0
namespace ns_atexit_strWorldZDown {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strWorldZDown;
void BSFixedString_dtor(void *object);

void atexit_strWorldZDown() { BSFixedString_dtor(&strWorldZDown); }
}   // namespace ns_atexit_strWorldZDown

// @f4 0x142beed00
namespace ns_atexit_strWorldZUp {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strWorldZUp;
void BSFixedString_dtor(void *object);

void atexit_strWorldZUp() { BSFixedString_dtor(&strWorldZUp); }
}   // namespace ns_atexit_strWorldZUp
