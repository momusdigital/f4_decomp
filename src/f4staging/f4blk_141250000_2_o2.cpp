// src/f4staging/f4blk_141250000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include <stddef.h>
#include <stdint.h>
#include <intrin.h>
#include <atomic>

// @f4 0x141252090
namespace f4m_141252090 {
struct Record_141252090 { unsigned char unknown[0x90]; unsigned values[3]; };

void FUN_141252090(const Record_141252090* record, unsigned* result)
{
    result[0] = record->values[0];
    result[1] = record->values[1];
    result[2] = record->values[2];
}
}   // namespace f4m_141252090

// @f4 0x1412520c0
namespace f4m_1412520c0 {
// Whether the third-person camera rotates freely: in animator mode, with free rotation enabled, or while the player toggles the point of view.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// PlayerControlsData after CommonLibF4 PlayerControls.h (the members before togglePOV as one block).
struct PlayerControlsData
{
    unsigned char unknown00[0x46];
    bool togglePOV;   // 46
};

// src: RTTI (PlayerControls); data after CommonLibF4 PlayerControls.h
class PlayerControls
{
public:
    virtual ~PlayerControls();

    unsigned char unknown008[0x3C];
    PlayerControlsData data;   // 044
};

extern PlayerControls* DAT_1459da218;   // PlayerControls::singleton (src: CommonLibF4 PlayerControls.h id 544871; F4SE GameInput.cpp)

// src: RTTI (ThirdPersonState); members after CommonLibF4 TESCamera.h
class ThirdPersonState
{
public:
    virtual ~ThirdPersonState();
    bool FUN_1412520c0() const;   // ThirdPersonState's GetFreeRotationMode (src: CommonLibF4 TESCamera.h, slot 12)

    unsigned char unknown008[0x120];
    bool freeRotationEnabled;   // 128
    bool zoomingInto1st;        // 129
    bool show3rdPersonModel;    // 12A
    bool preserveRotation;      // 12B
    bool animatorMode;          // 12C
};

bool ThirdPersonState::FUN_1412520c0() const
{
    return animatorMode || freeRotationEnabled || DAT_1459da218->data.togglePOV;
}
}   // namespace f4m_1412520c0

// @f4 0x1412520f0
namespace f4m_1412520f0 {
class Actor;

struct RefBase {            // BSHandleRefObject-like at Actor+0x20
    virtual void r0() throw();
    virtual void DeleteThis() throw();
    volatile long m_uiRefCount;
    __forceinline void DecRefCount() throw() {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

class Actor {
public:
    virtual void s0() throw();
    virtual void s1() throw();
    virtual void s2() throw();
    virtual void s3() throw();
    virtual void s4() throw();
    virtual void s5() throw();
    virtual void s6() throw();
    virtual void s7() throw();
    virtual void s8() throw();
    virtual void s9() throw();
    virtual void s10() throw();
    virtual void s11() throw();
    virtual void s12() throw();
    virtual void s13() throw();
    virtual void s14() throw();
    virtual void s15() throw();
    virtual void s16() throw();
    virtual void s17() throw();
    virtual void s18() throw();
    virtual void s19() throw();
    virtual void s20() throw();
    virtual void s21() throw();
    virtual void s22() throw();
    virtual void s23() throw();
    virtual void s24() throw();
    virtual void s25() throw();
    virtual void s26() throw();
    virtual void s27() throw();
    virtual void s28() throw();
    virtual void s29() throw();
    virtual void s30() throw();
    virtual void s31() throw();
    virtual void s32() throw();
    virtual void s33() throw();
    virtual void s34() throw();
    virtual void s35() throw();
    virtual void s36() throw();
    virtual void s37() throw();
    virtual void s38() throw();
    virtual void s39() throw();
    virtual void s40() throw();
    virtual void s41() throw();
    virtual void s42() throw();
    virtual void s43() throw();
    virtual void s44() throw();
    virtual void s45() throw();
    virtual void s46() throw();
    virtual void s47() throw();
    virtual void s48() throw();
    virtual void s49() throw();
    virtual void s50() throw();
    virtual void s51() throw();
    virtual void s52() throw();
    virtual void s53() throw();
    virtual void s54() throw();
    virtual void s55() throw();
    virtual void s56() throw();
    virtual void s57() throw();
    virtual void s58() throw();
    virtual void s59() throw();
    virtual void s60() throw();
    virtual void s61() throw();
    virtual void s62() throw();
    virtual void s63() throw();
    virtual void s64() throw();
    virtual void s65() throw();
    virtual void s66() throw();
    virtual void s67() throw();
    virtual void s68() throw();
    virtual void s69() throw();
    virtual void s70() throw();
    virtual void s71() throw();
    virtual void s72() throw();
    virtual void s73() throw();
    virtual void s74() throw();
    virtual void s75() throw();
    virtual void s76() throw();
    virtual void s77() throw();
    virtual void s78() throw();
    virtual void s79() throw();
    virtual void s80() throw();
    virtual void s81() throw();
    virtual void s82() throw();
    virtual void s83() throw();
    virtual void s84() throw();
    virtual void s85() throw();
    virtual void s86() throw();
    virtual void s87() throw();
    virtual void s88() throw();
    virtual void s89() throw();
    virtual void s90() throw();
    virtual void s91() throw();
    virtual void s92() throw();
    virtual void s93() throw();
    virtual void s94() throw();
    virtual void s95() throw();
    virtual void s96() throw();
    virtual void s97() throw();
    virtual void s98() throw();
    virtual void s99() throw();
    virtual void s100() throw();
    virtual void s101() throw();
    virtual void s102() throw();
    virtual void s103() throw();
    virtual void s104() throw();
    virtual void s105() throw();
    virtual void s106() throw();
    virtual void s107() throw();
    virtual void s108() throw();
    virtual void s109() throw();
    virtual void s110() throw();
    virtual void s111() throw();
    virtual void s112() throw();
    virtual void s113() throw();
    virtual void s114() throw();
    virtual void s115() throw();
    virtual void s116() throw();
    virtual void s117() throw();
    virtual void s118() throw();
    virtual void s119() throw();
    virtual void s120() throw();
    virtual void s121() throw();
    virtual void s122() throw();
    virtual void s123() throw();
    virtual void s124() throw();
    virtual void s125() throw();
    virtual void s126() throw();
    virtual void s127() throw();
    virtual void s128() throw();
    virtual void s129() throw();
    virtual void s130() throw();
    virtual void s131() throw();
    virtual void s132() throw();
    virtual void s133() throw();
    virtual void s134() throw();
    virtual void s135() throw();
    virtual void s136() throw();
    virtual void s137() throw();
    virtual void s138() throw();
    virtual void s139() throw();
    virtual void s140() throw();
    virtual void s141() throw();
    virtual void s142() throw();
    virtual void s143() throw();
    virtual void s144() throw();
    virtual void s145() throw();
    virtual void s146() throw();
    virtual void s147() throw();
    virtual void s148() throw();
    virtual void s149() throw();
    virtual void s150() throw();
    virtual void s151() throw();
    virtual void s152() throw();
    virtual void s153() throw();
    virtual void s154() throw();
    virtual void s155() throw();
    virtual void s156() throw();
    virtual void s157() throw();
    virtual void s158() throw();
    virtual void s159() throw();
    virtual void s160() throw();
    virtual void s161() throw();
    virtual void s162() throw();
    virtual void s163() throw();
    virtual void s164() throw();
    virtual void s165() throw();
    virtual void s166() throw();
    virtual void s167() throw();
    virtual void s168() throw();
    virtual void s169() throw();
    virtual void s170() throw();
    virtual void s171() throw();
    virtual void s172() throw();
    virtual void s173() throw();
    virtual void s174() throw();
    virtual void s175() throw();
    virtual void s176() throw();
    virtual void s177() throw();
    virtual void s178() throw();
    virtual void s179() throw();
    virtual void s180() throw();
    virtual void s181() throw();
    virtual void s182() throw();
    virtual void s183() throw();
    virtual void s184() throw();
    virtual void s185() throw();
    virtual void s186() throw();
    virtual void s187() throw();
    virtual void s188() throw();
    virtual void s189() throw();
    virtual void s190() throw();
    virtual void s191() throw();
    virtual void s192() throw();
    virtual void s193() throw();
    virtual void s194() throw();
    virtual void s195() throw();
    virtual void s196() throw();
    virtual void s197() throw();
    virtual void s198() throw();
    virtual float GetYaw199() throw();
    virtual void s200() throw();
    virtual void s201() throw();
    virtual void s202() throw();
    virtual void s203() throw();
    virtual void s204() throw();
    virtual void s205() throw();
    virtual void s206() throw();
    virtual void s207() throw();
    virtual void s208() throw();
    virtual void s209() throw();
    virtual void s210() throw();
    virtual void s211() throw();
    virtual void s212() throw();
    virtual void s213() throw();
    virtual void s214() throw();
    virtual void s215() throw();
    virtual void s216() throw();
    virtual void s217() throw();
    virtual void s218() throw();
    virtual void s219() throw();
    virtual void s220() throw();
    virtual void s221() throw();
    virtual void s222() throw();
    virtual void s223() throw();
    virtual void s224() throw();
    virtual void s225() throw();
    virtual void s226() throw();
    virtual void s227() throw();
    virtual void s228() throw();
    virtual void s229() throw();
    virtual void s230() throw();
    virtual void s231() throw();
    virtual void s232() throw();
    virtual void s233() throw();
    virtual void s234() throw();
    virtual void s235() throw();
    virtual void s236() throw();
    virtual void s237() throw();
    virtual void s238() throw();
    virtual void s239() throw();
    virtual void s240() throw();
    virtual void s241() throw();
    virtual void s242() throw();
    virtual void s243() throw();
    virtual void s244() throw();
    virtual void s245() throw();
    virtual void s246() throw();
    virtual void s247() throw();
    virtual void s248() throw();
    virtual void s249() throw();
    virtual void s250() throw();
    virtual void s251() throw();
    virtual void s252() throw();
    virtual void s253() throw();
    virtual void s254() throw();
    virtual void s255() throw();
    virtual void s256() throw();
    virtual void s257() throw();
    virtual void s258() throw();
    virtual void s259() throw();
    virtual void s260() throw();
    virtual void s261() throw();
    virtual void s262() throw();
    virtual void s263() throw();
    virtual void s264() throw();
    virtual void s265() throw();
    virtual void s266() throw();
    virtual void s267() throw();
    virtual void s268() throw();
    virtual void s269() throw();
    virtual void s270() throw();
    virtual void s271() throw();
    virtual void s272() throw();
    virtual void s273() throw();
    virtual void s274() throw();
    virtual void s275() throw();
    virtual void s276() throw();
    virtual bool Check277() throw();
    char pad8[0x18];
    RefBase ref;            // +0x20
    char pad30[0x100];
    unsigned int flags130;  // +0x130
};

template<class T> class NiPointer {
public:
    T* m_pObject;
    __forceinline NiPointer() throw() : m_pObject(0) {}
    __forceinline ~NiPointer() throw() { if (m_pObject) m_pObject->ref.DecRefCount(); }
    __forceinline T* operator->() const throw() { return m_pObject; }
    __forceinline operator T*() const throw() { return m_pObject; }
};

struct NiPoint2 { float x, y; };

struct CamSub { char pad[0x20]; unsigned int uiState; };

class TESCamera {
public:
    char pad[0x28];
    CamSub* pSub;   // +0x28
    __forceinline bool InVanity() const throw() { return pSub ? pSub->uiState >= 8 : false; }
    bool FUN_14124d2e0(NiPointer<Actor>& rTarget) throw();   // FUN_14124d2e0
};

struct UIGlobal { char pad[0x8a]; bool b8a; };

extern void* DAT_1458ceb28;
extern UIGlobal* DAT_1459da218;
extern Actor* DAT_1459d6fd0;
extern NiPoint2 DAT_145c08fd8;

__declspec(noalias) bool FUN_140db0240(Actor*) throw();
float FUN_140db8820(Actor*) throw();
__declspec(noalias) bool FUN_14124e7f0(void*, int) throw();
void FUN_140d72200(Actor*, float) throw();
void FUN_140d984a0(Actor*, float) throw();

class ThirdPersonState {
public:
    virtual ~ThirdPersonState();
    char pad8[0x10];
    TESCamera* rCamera;          // +0x18
    char pad20[0xa0];
    NiPoint2 FreeRotation;       // +0xc0
    char padc8[0x60];
    bool bFreeRotationEnabled;   // +0x128
    bool bZoomingInto1st;
    bool bShow3rdPersonModel;
    bool bPreserveRotation;
    bool bAnimatorMode;          // +0x12c
    bool bApplyOffsets;
    bool bTogglePOVPressRegistered;
    bool bWasUsingScreenSpaceLastFrame; // +0x12f
    void FUN_1412520f0(bool abCameraEnable, bool abModifyRotation) throw();
};

void ThirdPersonState::FUN_1412520f0(bool abCameraEnable, bool abModifyRotation) throw()
{
    NiPointer<Actor> sptarget;
    if (rCamera->FUN_14124d2e0(sptarget)) {
        bool bVanity = FUN_140db0240(sptarget) && rCamera->InVanity();
        bool bMoving = FUN_140db8820(sptarget) > 0.0f || (sptarget->flags130 & 0x1e0000) == 0x100000;
        bool bEnable = (abCameraEnable && (!bMoving || bVanity)) || sptarget->Check277();
        bEnable = FUN_14124e7f0(DAT_1458ceb28, 12) ? true : bEnable;
        if (bFreeRotationEnabled != bEnable && !DAT_1459da218->b8a && !bAnimatorMode) {
            if (abModifyRotation && !bWasUsingScreenSpaceLastFrame && (bMoving || !abCameraEnable) && sptarget == DAT_1459d6fd0) {
                FUN_140d72200(sptarget, FreeRotation.x);
                FUN_140d984a0(sptarget, -FreeRotation.y);
            }
            if (bVanity) {
                FreeRotation.x = sptarget->GetYaw199();
            } else {
                FreeRotation = DAT_145c08fd8;
            }
            bFreeRotationEnabled = bEnable;
        }
        bWasUsingScreenSpaceLastFrame = bVanity;
    }
}
}   // namespace f4m_1412520f0

// @f4 0x141252300
namespace f4m_141252300 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual Object2* vf2();
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    void* m0; // +0x0
};

extern int DAT_145a59228;
extern int DAT_145a673a8;
extern void* DAT_145a59220;
extern void* DAT_145a673a0;
Object3* FUN_140b3ba40(void*);
unsigned char FUN_141255850(void*);
void* FUN_141b41d40(void*, const char*);
void* FUN_142936bcc(void (*)());
void FUN_142bc3ae0();
void FUN_142bcc7f0();

bool FUN_141252300(void* apArg1, Object* apArg2)
{
    int tmp;
    if ((DAT_145a59228 & 1) == 0)
    {
        DAT_145a59228 = DAT_145a59228 | 1;
        FUN_141b41d40(&DAT_145a59220, "TogglePOV");
        FUN_142936bcc(FUN_142bc3ae0);
    }
    Object2* result3 = (Object2*)apArg2->vf2();
    if ((void*)result3->m0 != (void*)DAT_145a59220)
    {
        if ((DAT_145a673a8 & 1) == 0)
        {
            DAT_145a673a8 = DAT_145a673a8 | 1;
            FUN_141b41d40(&DAT_145a673a0, "ZoomIn");
            FUN_142936bcc(FUN_142bcc7f0);
        }
        Object2* result6 = (Object2*)apArg2->vf2();
        if ((void*)result6->m0 != (void*)DAT_145a673a0)
        {
            Object3* result7 = (Object3*)FUN_140b3ba40(DAT_145a673a0);
            Object2* result8 = (Object2*)apArg2->vf2();
            if ((void*)result8->m0 != (void*)result7->m0)
            {
                goto tail_p2;
            }
        }
    }
    unsigned char result9 = FUN_141255850(&tmp);
    if (result9 == 0)
    {
        return true;
    }
    tail_p2:
    return false;
}
}   // namespace f4m_141252300

// @f4 0x141252710
namespace f4m_141252710 {
struct Object_141252710 {
    uint64_t unk00;               
    uint64_t unk08;               
};

struct RefObject_141252710 {
    virtual void unk00() = 0;     
    virtual void unk08() = 0;   
    long refCount;                
    Object_141252710 name;   
};

struct Host_141252710 {
    uint8_t unk00[0xc8];          
    void* unkc8;                  
    uint8_t unkd0[0x10];          
    RefObject_141252710* object;  
    uint8_t unke8[0x30];          
    float value118;               
    float value11C;               
};

extern Object_141252710 DAT_1458d4170;
extern uint32_t DAT_1458d4178;
extern const char DAT_142c4bb83[];
extern char DAT_142b57d10;
extern const float DAT_142c48d60;
extern const float DAT_142c4b1f0;

void FUN_141b41d40(Object_141252710* name, const char* text);
void FUN_142936bcc(void* arg);
void FUN_141b41ed0(void* target, const Object_141252710* name);

void FUN_141252710(Host_141252710* self, RefObject_141252710* incoming, bool flag)
{
    RefObject_141252710* previous = self->object;
    if (previous != incoming)
    {
        if (incoming != 0)
            _InterlockedIncrement(&incoming->refCount);
        self->object = incoming;
        if (previous != 0 && _InterlockedDecrement(&previous->refCount) == 0)
            previous->unk08();
    }

    RefObject_141252710* current = self->object;
    const Object_141252710* name;
    if (current != 0)
    {
        name = &current->name;
    }
    else
    {
        uint32_t initFlags = DAT_1458d4178;
        name = &DAT_1458d4170;
        if ((initFlags & 1) == 0)
        {
            DAT_1458d4178 = initFlags | 1;
            FUN_141b41d40(&DAT_1458d4170, DAT_142c4bb83);
            FUN_142936bcc(&DAT_142b57d10);
        }
    }
    FUN_141b41ed0(&self->unkc8, name);

    current = self->object;
    float one = DAT_142c48d60;
    self->value11C = (current != 0) ? one : DAT_142c4b1f0;
    if (!flag)
    {
        self->value118 = (current != 0) ? one : 0.0f;
    }
    else if (current != 0)
    {
        self->value118 = 0.0f;
    }
}
}   // namespace f4m_141252710

// @f4 0x141252820
namespace f4m_141252820 {
class TESForm;
class NiAVObject;
class NiNode;

// src: PC_PDB_2019 (NiPoint3)
struct NiPoint3
{
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    NiPoint3& operator=(const NiPoint3& other) { x = other.x; y = other.y; z = other.z; return *this; }

    float x, y, z;
};

// src: PC_PDB_2019 (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* form, uint32_t flags);
    void SaveVariableSizedValue(uint32_t value);
    void SaveString(const char* string, uint32_t flags);
    void SaveDataEndian(const void* data, uint32_t size, uint32_t elementSize, uint32_t flags);

    // writes count copies of value; values wider than 16 bytes go through SaveDataEndian
    template <class T>
    __forceinline void Write(const T& value, uint32_t count = 1)
    {
        for (uint32_t i = 0; i < count; ++i) {
            if (sizeof(T) > 16) {
                SaveDataEndian(&value, sizeof(T), sizeof(T), 0);
            } else {
                WriteValue(value);
            }
        }
    }

    // copies one value into the buffer
    template <class T>
    void WriteValue(T value)
    {
        const uint32_t size = m_size + sizeof(T);
        if (size > m_capacity)
            ExpandBuffer(size);
        *(T*)(m_buffer + m_size) = value;
        m_size = size;
    }

protected:
    void ExpandBuffer(uint32_t size);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};


// src: PC_PDB_2019 (BGSSaveFormBuffer)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    uint8_t Header[0x10];   // 18
    TESForm* pForm;         // 28
};

// src: PC_PDB_2019 (NiPoint2)
struct NiPoint2
{
    float x;
    float y;
};

// src: PC_PDB_2019 (NiQuaternion)
struct NiQuaternion
{
    float w, x, y, z;
};

// src: RTTI (TESCameraState)
class TESCameraState
{
public:
    virtual ~TESCameraState();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

    uint8_t pad08[0x28 - 0x08];
};

// src: PC_PDB_2019 (ThirdPersonState)
class ThirdPersonState : public TESCameraState
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

    NiQuaternion Rotation;                  // 28
    NiQuaternion AnimationRotation;         // 38
    NiPoint3 Translation;                   // 48
    NiPoint3 PreCollisionTranslation;       // 54
    NiPoint3 TargetShoulderOffset;          // 60
    NiPoint3 CurrentShoulderOffset;         // 6c
    NiPoint3 AnimationTranslation;          // 78
    NiPoint3 LastTranslation;               // 84
    NiPoint3 RootOffset;                    // 90
    NiPoint3 SideOffsetCollisionBlend;      // 9c
    NiPoint3 NearestHit;                    // a8
    NiPoint3 NearestHitDir;                 // b4
    NiPoint2 FreeRotation;                  // c0
    BSFixedString AnimatedBoneName;         // c8
    NiAVObject* p3rdPersonCameraObj;        // d0
    NiNode* p3rdPersonFOVControl;           // d8
    NiAVObject* spAnimatedBone;             // e0
    float fTargetZoomOffset;                // e8
    float fCurrentZoomOffset;               // ec
    float fTargetYaw;                       // f0
    float fCurrentYaw;                      // f4
    float fCameraHeightAdjust;              // f8
    float fSavedZoomOffset;                 // fc
    float fPitchZoomOffset;                 // 100
    float fZoomChange;                      // 104
    NiPoint2 _StartTogglePOVFreeRot;        // 108
    float fCollisionRecoveryFactor;         // 110
    float fSavedCollisionPercent;           // 114
    float fAnimationBlend;                  // 118
    float fAnimationBlendDirection;         // 11c
    float fSearchDistanceBlend;             // 120
    float fSearchLastCameraYaw;             // 124
    bool bFreeRotationEnabled;              // 128
    bool bZoomingInto1st;                   // 129
    bool bShow3rdPersonModel;               // 12a
    bool bPreserveRotation;                 // 12b
    bool bAnimatorMode;                     // 12c
    bool bApplyOffsets;                     // 12d
    bool bTogglePOVPressRegistered;         // 12e
    bool bWasUsingScreenSpaceLastFrame;     // 12f
    bool bIronSights;                       // 130
};

// src: PC_PDB_2019 0x141252820
void ThirdPersonState::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    apSaveGameBuffer->Write(TargetShoulderOffset);
    apSaveGameBuffer->Write(fTargetZoomOffset);
    apSaveGameBuffer->Write(FreeRotation);
    apSaveGameBuffer->Write(bFreeRotationEnabled);
    apSaveGameBuffer->Write(fSavedZoomOffset);
    apSaveGameBuffer->SaveString(AnimatedBoneName.QString(), 0);
    apSaveGameBuffer->Write(bWasUsingScreenSpaceLastFrame);
}
}   // namespace f4m_141252820

// @f4 0x1412529a0
namespace f4m_1412529a0 {
uint64_t FUN_140d06e20(uint64_t, uint64_t, uint32_t, uint32_t);
uint64_t FUN_140d06d40(uint64_t, uint64_t);

uint64_t FUN_1412529a0(uint64_t arg1, uint64_t arg2)
{
    FUN_140d06e20(arg2, arg1 + 0x60, static_cast<uint32_t>(static_cast<uint64_t>(4) + 0x8), 4);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0x60);
    *reinterpret_cast<uint32_t*>(arg1 + 0x6c) = value2;
    const uint32_t value4 = *reinterpret_cast<const uint32_t*>(arg1 + 0x64);
    *reinterpret_cast<uint32_t*>(arg1 + 0x70) = value4;
    const uint32_t value6 = *reinterpret_cast<const uint32_t*>(arg1 + 0x68);
    *reinterpret_cast<uint32_t*>(arg1 + 0x74) = value6;
    FUN_140d06e20(arg2, arg1 + 0xe8, 4, 4);
    const uint32_t value9 = *reinterpret_cast<const uint32_t*>(arg1 + 0xe8);
    *reinterpret_cast<uint32_t*>(arg1 + 0xec) = value9;
    FUN_140d06e20(arg2, arg1 + 0xc0, static_cast<uint32_t>(static_cast<uint64_t>(4) + 0x4), 4);
    FUN_140d06e20(arg2, arg1 + 0x128, 1, 1);
    FUN_140d06e20(arg2, arg1 + 0xfc, 4, 4);
    FUN_140d06d40(arg2, arg1 + 0xc8);
    return FUN_140d06e20(arg2, arg1 + 0x12f, 1, 1);
}
}   // namespace f4m_1412529a0

// @f4 0x141252a90
namespace f4m_141252a90 {
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern int DAT_143848c00;
extern int DAT_143848c04;
extern int DAT_143848c08;
extern int DAT_143848c0c;
extern int DAT_1458d4178;
extern unsigned char DAT_1458d4170[];
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_142b57d10[];
extern unsigned char DAT_145c08fd8[];

void FUN_141b41d40(void*, const char*);
void FUN_141b41ed0(void*, void*);
extern "C" int atexit(void (*)());

struct Point3
{
    float x;
    float y;
    float z;
};

struct ShoulderGroup
{
    Point3 target;
    Point3 current;
};

void FUN_141252a90(__int64 a0)
{
    uint32_t startRot[2];
    uint64_t zero = 0;

    startRot[0] = 0x7f7fffff;
    *(float*)((uint8_t*)a0 + 0x48) = DAT_145c08da0;
    startRot[1] = 0x7f7fffff;
    __int64 self = a0;
    *(float*)((uint8_t*)a0 + 0x4c) = DAT_145c08da4;
    *(float*)((uint8_t*)a0 + 0x50) = DAT_145c08da8;

    *(uint32_t*)((uint8_t*)a0 + 0x28) = (uint32_t)DAT_143848c00;
    *(uint32_t*)((uint8_t*)a0 + 0x2c) = (uint32_t)DAT_143848c04;
    *(uint32_t*)((uint8_t*)a0 + 0x30) = (uint32_t)DAT_143848c08;
    *(uint32_t*)((uint8_t*)a0 + 0x34) = (uint32_t)DAT_143848c0c;

    ShoulderGroup* sh = (ShoulderGroup*)((uint8_t*)a0 + 0x60);
    sh->target.x = DAT_145c08da0;
    sh->target.y = DAT_145c08da4;
    sh->target.z = DAT_145c08da8;
    ((uint32_t*)&sh->current.x)[0] = ((uint32_t*)&sh->target.x)[0];
    ((uint32_t*)&sh->current.y)[0] = ((uint32_t*)&sh->target.y)[0];
    ((uint32_t*)&sh->current.z)[0] = ((uint32_t*)&sh->target.z)[0];

    uint64_t rotPair = *(uint64_t*)startRot;
    *(uint32_t*)((uint8_t*)a0 + 0x100) = (uint32_t)zero;
    *(uint64_t*)((uint8_t*)a0 + 0xe8) = zero;
    *(uint32_t*)((uint8_t*)a0 + 0x104) = 0x7f7fffff;
    *(uint64_t*)((uint8_t*)a0 + 0x108) = rotPair;

    uint64_t freeRot = *(uint64_t*)DAT_145c08fd8;
    *(uint32_t*)((uint8_t*)a0 + 0x128) = 1;
    *(uint32_t*)((uint8_t*)a0 + 0xfc) = (uint32_t)zero;
    *(uint64_t*)((uint8_t*)a0 + 0xc0) = freeRot;
    *(uint8_t*)((uint8_t*)a0 + 0x12c) = (uint8_t)zero;

    void* bone = *(void**)((uint8_t*)a0 + 0xe0);
    if (bone)
    {
        *(uint64_t*)((uint8_t*)self + 0xe0) = zero;
        if (_InterlockedDecrement((long*)((uint8_t*)bone + 8)) == 0)
        {
            void** vtable = *(void***)bone;
            ((void (*)())vtable[1])();
        }
    }

    if ((DAT_1458d4178 & 1) == 0)
    {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(DAT_1458d4170, (const char*)DAT_142c4bb83);
        atexit((void (*)())(void*)DAT_142b57d10);
    }

    FUN_141b41ed0((uint8_t*)self + 0xc8, DAT_1458d4170);

    *(uint32_t*)((uint8_t*)self + 0x38) = (uint32_t)DAT_143848c00;
    *(uint32_t*)((uint8_t*)self + 0x3c) = (uint32_t)DAT_143848c04;
    *(uint32_t*)((uint8_t*)self + 0x40) = (uint32_t)DAT_143848c08;
    *(uint32_t*)((uint8_t*)self + 0x44) = (uint32_t)DAT_143848c0c;
    ((float*)((uint8_t*)self + 0x78))[0] = DAT_145c08da0;
    ((float*)((uint8_t*)self + 0x7c))[0] = DAT_145c08da4;
    ((float*)((uint8_t*)self + 0x80))[0] = DAT_145c08da8;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    *(uint32_t*)((uint8_t*)self + 0x118) = (uint32_t)zero;
    *(uint32_t*)((uint8_t*)self + 0x11c) = 0x3f800000;
    *(uint8_t*)((uint8_t*)self + 0x12f) = (uint8_t)zero;
    *(uint64_t*)((uint8_t*)self + 0x110) = 0x7f7fffff;
    ((float*)((uint8_t*)self + 0x54))[0] = DAT_145c08da0;
    ((float*)((uint8_t*)self + 0x58))[0] = DAT_145c08da4;
    ((float*)((uint8_t*)self + 0x5c))[0] = DAT_145c08da8;
}
}   // namespace f4m_141252a90
