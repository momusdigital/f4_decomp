// src/f4staging/f4blk_140f60000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <stdlib.h>
#include "BSTArray.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include "BSFixedString.h"
#include "NiPoint3.h"

// @f4 0x140f6f0d0
namespace f4m_140f6f0d0 {
extern const char DAT_142c4bb83[];
extern unsigned char DAT_1458d4170[];
extern uint32_t DAT_1458d4178;

void FUN_140b33b20(void*);
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b57d10();

bool FUN_140f6f0d0()
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(DAT_1458d4170, DAT_142c4bb83);
        FUN_142936bcc(FUN_142b57d10);
    }
    FUN_140b33b20(DAT_1458d4170);
    return true;
}
}   // namespace f4m_140f6f0d0

// @f4 0x140f6f120
namespace f4m_140f6f120 {
uint64_t FUN_140e78cc0(uint64_t);

uint8_t FUN_140f6f120(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2 + 0x300);
    if (!(value1 == 0)) {
        FUN_140e78cc0(value1);
        return 1;
    }
    return 0;
}
}   // namespace f4m_140f6f120

// @f4 0x140f6f270
namespace f4m_140f6f270 {
struct VObject {
    virtual void Unk_00(int);
};
struct VObject2 {
    virtual unsigned char Unk_00(int);
};
typedef unsigned char (*Callback)(__int64);

extern __int64 DAT_1459d6fd0;
extern __int64 DAT_1459d75c8;
extern __int64 DAT_1459d9dd0;
extern __int64 DAT_1459dcd38;
extern __int64 DAT_145aa4388;
void FUN_1402f7b50(__int64, __int64, int);
unsigned char FUN_1403fb1a0(__int64, int, int);
int FUN_140e1bcd0(__int64, __int64, __int64, int, int, __int64, unsigned char, unsigned char, unsigned char, unsigned char, unsigned char);
__int64 FUN_140eb5ce0(__int64);
unsigned char FUN_140eb5da0(__int64, int);

unsigned char FUN_140f6f270(__int64 unused, __int64 value)
{
    struct Locals {
        __int64 first;
        __int64 second;
        __int64 third;
        __int64 fourth;
    } locals;
    __int64 ptr;
    __int64 value2;
    __int64 value3;
    unsigned int value4;
    __int64 ptr2;
    unsigned char result;
    __int64 ptr3;
    __int64 ptr4;
    ptr = DAT_1459dcd38;
    if (value == DAT_1459d6fd0) {
        value2 = FUN_140eb5ce0(DAT_145aa4388);
        value3 = value2;
    } else {
        value3 = 0;
    }
    if (ptr != 0) {
        value2 = ((Callback)*(__int64*)((char*)*(__int64*)ptr + 0x170))(ptr);
        if ((unsigned char)value2 != 0) {
            if (value3 != 0) {
                if (FUN_1403fb1a0(value3, (unsigned int)*(int*)((char*)ptr + 0x14), 0) != 0) {
                    FUN_1402f7b50((__int64)&locals, ptr, 0);
                    value4 = FUN_140e1bcd0(DAT_1459d75c8, value3, (__int64)&locals, 0, 1, 0, 0, 1, 1, 0, 0);
                    ptr2 = locals.second;
                    if (ptr2 != 0) {
                        if ((unsigned int)(int)_InterlockedExchangeAdd((long*)((char*)ptr2 + 8), (long)(int)(value4 | -1)) - 1 == 0) {
                            ((VObject*)ptr2)->Unk_00(1);
                        }
                    }
                    FUN_140eb5da0(DAT_145aa4388, 0);
                    result = 1;
                    goto done;
                }
            }
            ptr3 = FUN_1403fb1a0(value, (unsigned int)*(int*)((char*)ptr + 0x14), 0);
            if ((unsigned char)ptr3 != 0) {
                FUN_1402f7b50((__int64)&locals.third, ptr, 0);
                ptr3 = FUN_140e1bcd0(DAT_1459d75c8, value, (__int64)&locals.third, 0, 1, 0, 0, 1, 1, 0, 0);
                ptr4 = locals.fourth;
                if (ptr4 != 0) {
                    ptr3 = (unsigned int)(int)_InterlockedExchangeAdd((long*)((char*)ptr4 + 8), (long)(int)((unsigned int)ptr3 | -1)) - 1;
                    if ((unsigned int)ptr3 == 0) {
                        ptr3 = ((VObject2*)ptr4)->Unk_00(1);
                    }
                }
            }
            if (value == DAT_1459d6fd0) {
                ptr3 = DAT_1459d9dd0;
                *(__int64*)((char*)ptr3 + 0x1b0) = 0;
            }
            result = 1;
            goto done;
        }
    }
    result = 0;
    done:
    return result;
}
}   // namespace f4m_140f6f270

// @f4 0x140f6f430
namespace f4m_140f6f430 {
struct PlayerCharacter;
struct ObjectReference;

extern PlayerCharacter* DAT_145aa4388;
void FUN_140eb9a30(PlayerCharacter* player, ObjectReference* target);

bool FUN_140f6f430()
{
    FUN_140eb9a30(DAT_145aa4388, 0);
    return true;
}
}   // namespace f4m_140f6f430

// @f4 0x140f6f450
namespace f4m_140f6f450 {
class Actor;

namespace ActorSounds  // src: PC_PDB_2019 0x140d6e4c0
{
    void FadeAwakeSound(Actor& arActor, float fFade, unsigned short uTime);
}

class AwakeSoundFadeHandler  // src: PC_PDB_2019 0x140f6f450
{
public:
    virtual bool executeHandler(Actor& arActor, BSFixedString const& arPayload);
};

// src: PC_PDB_2019 0x140f6f450
// Splits the payload into a fade time in seconds and a duration, then fades the awake sound.
bool AwakeSoundFadeHandler::executeHandler(Actor& arActor, BSFixedString const& arPayload)
{
    bool bFaded = false;
    if (arPayload.QLength() != 0) {
        int iField;
        unsigned short uFadeTime = 0;
        float fFade = 1.0f;
        const char* pCur = arPayload.QString();
        const char* pTok = arPayload.QString();
        iField = 0;
        char buf[260];

        do {
            if (pCur == nullptr)
                break;

            char ch = *pCur++;
            if ((ch & 0xDF) == 0) {
                unsigned int uiLen = (unsigned int)(pCur - pTok);
                if (uiLen > 0x103)
                    uiLen = 0x103;
                strncpy_s(buf, (size_t)uiLen + 1, pTok, uiLen);
                buf[uiLen] = 0;
                if (iField == 0) {
                    fFade = (float)atof(buf);
                    iField = 1;
                } else {
                    bFaded = true;
                    uFadeTime = (unsigned short)atoi(buf);
                }
                pTok = pCur;
            }
        } while (!bFaded);

        if (bFaded) {
            ActorSounds::FadeAwakeSound(arActor, fFade, uFadeTime);
            return true;
        }
        return true;
    }
    return true;
}
}   // namespace f4m_140f6f450

// @f4 0x140f6f590
namespace f4m_140f6f590 {
class Actor;

class AwakeSoundStopHandler;

class BSFixedString;

void FUN_140d6e610(Actor* actor);

// src: modding community (IHandlerFunctor<Actor, BSFixedString>::ExecuteHandler, vtable slot 1) and RTTI
// (AwakeSoundStopHandler). The animation-event handler calls FUN_140d6e610 on the actor and reports the event handled.
bool ExecuteHandler(AwakeSoundStopHandler* handler, Actor& actor, const BSFixedString& tag)
{
    FUN_140d6e610(&actor);
    return true;
}
}   // namespace f4m_140f6f590

// @f4 0x140f6f5b0
namespace f4m_140f6f5b0 {
class Actor;

class AwakeSoundPauseHandler;

class BSFixedString;

void FUN_140d6e580(Actor* actor);

// src: modding community (IHandlerFunctor<Actor, BSFixedString>::ExecuteHandler, vtable slot 1) and RTTI
// (AwakeSoundPauseHandler). The animation-event handler calls FUN_140d6e580 on the actor and reports the event handled.
bool ExecuteHandler(AwakeSoundPauseHandler* handler, Actor& actor, const BSFixedString& tag)
{
    FUN_140d6e580(&actor);
    return true;
}
}   // namespace f4m_140f6f5b0

// @f4 0x140f6f5d0
namespace f4m_140f6f5d0 {
class Actor;

class AwakeSoundResumeHandler;

class BSFixedString;

void FUN_140d6e6a0(Actor* actor);

// src: modding community (IHandlerFunctor<Actor, BSFixedString>::ExecuteHandler, vtable slot 1) and RTTI
// (AwakeSoundResumeHandler). The animation-event handler calls FUN_140d6e6a0 on the actor and reports the event handled.
bool ExecuteHandler(AwakeSoundResumeHandler* handler, Actor& actor, const BSFixedString& tag)
{
    FUN_140d6e6a0(&actor);
    return true;
}
}   // namespace f4m_140f6f5d0

// @f4 0x140f6f5f0
namespace f4m_140f6f5f0 {
struct BSFixedString_140f6f5f0 {
    const char* data;                   
};

struct BSPointerHandle_140f6f5f0 {
    uint32_t value;                     
};

struct Actor_140f6f5f0 {
    virtual void unk00() {}  virtual void unk08() {}  virtual void unk10() {}  virtual void unk18() {}
    virtual void unk20() {}  virtual void unk28() {}  virtual void unk30() {}  virtual void unk38() {}
    virtual void unk40() {}  virtual void unk48() {}  virtual void unk50() {}  virtual void unk58() {}
    virtual void unk60() {}  virtual void unk68() {}  virtual void unk70() {}  virtual void unk78() {}
    virtual void unk80() {}  virtual void unk88() {}  virtual void unk90() {}  virtual void unk98() {}
    virtual void unkA0() {}  virtual void unkA8() {}  virtual void unkB0() {}  virtual void unkB8() {}
    virtual void unkC0() {}  virtual void unkC8() {}  virtual void unkD0() {}  virtual void unkD8() {}
    virtual void unkE0() {}  virtual void unkE8() {}  virtual void unkF0() {}  virtual void unkF8() {}
    virtual void unk100() {} virtual void unk108() {} virtual void unk110() {} virtual void unk118() {}
    virtual void unk120() {} virtual void unk128() {} virtual void unk130() {} virtual void unk138() {}
    virtual void unk140() {} virtual void unk148() {} virtual void unk150() {} virtual void unk158() {}
    virtual void unk160() {} virtual void unk168() {} virtual void unk170() {} virtual void unk178() {}
    virtual void unk180() {} virtual void unk188() {} virtual void unk190() {} virtual void unk198() {}
    virtual void unk1A0() {} virtual void unk1A8() {} virtual void unk1B0() {} virtual void unk1B8() {}
    virtual void unk1C0() {} virtual void unk1C8() {} virtual void unk1D0() {} virtual void unk1D8() {}
    virtual void unk1E0() {} virtual void unk1E8() {} virtual void unk1F0() {} virtual void unk1F8() {}
    virtual void unk200() {} virtual void unk208() {} virtual void unk210() {} virtual void unk218() {}
    virtual void unk220() {} virtual void unk228() {} virtual void unk230() {} virtual void unk238() {}
    virtual void unk240() {} virtual void unk248() {} virtual void unk250() {} virtual void unk258() {}
    virtual void unk260() {} virtual void unk268() {} virtual void unk270() {} virtual void unk278() {}
    virtual void unk280() {} virtual void unk288() {} virtual void unk290() {} virtual void unk298() {}
    virtual void unk2A0() {} virtual void unk2A8() {} virtual void unk2B0() {} virtual void unk2B8() {}
    virtual void unk2C0() {} virtual void unk2C8() {} virtual void unk2D0() {} virtual void unk2D8() {}
    virtual void unk2E0() {} virtual void unk2E8() {} virtual void unk2F0() {} virtual void unk2F8() {}
    virtual void unk300() {}
    virtual void unk308(int arg) {}
    uint8_t unk08Data[0x2f8];           
    void* aiProcess;                    
};

void FUN_140411410(Actor_140f6f5f0* actor, BSPointerHandle_140f6f5f0* handle);

struct BGSSynchronizedAnimationManager_140f6f5f0;

extern "C" {
    extern BGSSynchronizedAnimationManager_140f6f5f0* DAT_1459d7608;
}

struct BSScrapArray_140f6f5f0;

bool FUN_140811690(BGSSynchronizedAnimationManager_140f6f5f0* manager,
                   BSPointerHandle_140f6f5f0* handle,
                   BSScrapArray_140f6f5f0* array);

struct RefCounted_140f6f5f0 {
    virtual void unk00() {}
    virtual void release() {}
    long refCount;                      
};

struct TESObjectREFR_140f6f5f0 {
    uint8_t unk00[0x1a];                
    uint8_t type;                       
    uint8_t unk1b[5];                   
    RefCounted_140f6f5f0 refObj;        
};

void FUN_141b10d00(BSTArrayBase* base);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b114b0(BSScrapArray_140f6f5f0* array);

bool FUN_14000ab60(BSPointerHandle_140f6f5f0* handle,
                   TESObjectREFR_140f6f5f0** target);

void FUN_140e3a4d0(void* aiProcess, Actor_140f6f5f0* actor, int type,
                   int subtype, TESObjectREFR_140f6f5f0* greeter,
                   void* branch, bool b1, bool b2, bool b3, bool b4);

struct BSScrapArray_140f6f5f0 {
    void* unk00;                        
    BSPointerHandle_140f6f5f0* data;    
    uint32_t capacity;                  
    uint32_t unk14;                     
    BSTArrayBase base;                  
};

bool FUN_140f6f5f0(void* self, Actor_140f6f5f0& actor,
                   const BSFixedString_140f6f5f0* unused)
{
    actor.unk308(0);
    BSPointerHandle_140f6f5f0 actorHandle;
    FUN_140411410(&actor, &actorHandle);

    BSScrapArray_140f6f5f0 array;
    array.unk00 = 0;
    array.data = 0;
    array.capacity = 0;
    FUN_141b10d00(&array.base);

    BSPointerHandle_140f6f5f0 handleCopy = actorHandle;
    TESObjectREFR_140f6f5f0* greeter = 0;
    if (FUN_140811690(DAT_1459d7608, &handleCopy, &array)) {
        for (uint32_t index = 0; index < array.base.size; ++index) {
            if (greeter) break;
            BSPointerHandle_140f6f5f0& handle = array.data[index];
            if (handle.value == actorHandle.value) continue;
            TESObjectREFR_140f6f5f0* smartPointer = 0;
            FUN_14000ab60(&handle, &smartPointer);
            TESObjectREFR_140f6f5f0* target = smartPointer;
            if (!target) continue;
            RefCounted_140f6f5f0* refObj = &target->refObj;
            greeter = (target->type == 0x41) ? target : 0;
            if ((_InterlockedDecrement(&refObj->refCount) & 0x3ff) == 0)
                refObj->release();
        }
    }

    FUN_140e3a4d0(actor.aiProcess, &actor, 3, 45, greeter, 0, false, false, false, false);

    if (array.data) {
        FUN_141b114b0(&array);
        array.base.size = 0;
    }
    FUN_141b10fc0(&array.base);
    return true;
}
}   // namespace f4m_140f6f5f0

// @f4 0x140f6f870
namespace f4m_140f6f870 {
class BSFixedString
{
public:
    unsigned int QLength() const;
    // Q14: declared throw() for the bytes, for the same reason as Actor::GetWeaponEquipIndex below.
    const char* QString() const throw();

    const char* pString;
};

class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    long iRefCount;
};

// A reference-counted pointer: the object is deleted when its count drops to zero.
template <class T>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        Release(pObject);
    }

    static void Release(T* apObject)
    {
        if (apObject && _InterlockedDecrement(&apObject->iRefCount) == 0)
            delete apObject;
    }

    T* pObject;
};

// An object form and its instance data.
class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);

    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData> spInstanceData;
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
public:
    BGSObjectInstanceT(T* apObject, TBO_InstanceData* apInstanceData) : BGSObjectInstance(apObject, apInstanceData) {}
};

class TESObjectWEAP : public TESForm
{
};

// Which equipped item an attack uses.
class BGSEquipIndex
{
public:
    BGSEquipIndex() : uiIndex(0) {}
    explicit BGSEquipIndex(unsigned int auiIndex) : uiIndex(auiIndex) {}

    unsigned int uiIndex;
};

// Attack states (names as in the modding community's Fallout 4 headers).
enum ATTACK_STATE_ENUM
{
    ATTACK_STATE_NONE = 0,
    ATTACK_STATE_DRAW = 1,
    ATTACK_STATE_SWING = 2,
    ATTACK_STATE_HIT = 3,
    ATTACK_STATE_NEXT_ATTACK = 4,
    ATTACK_STATE_FOLLOW_THROUGH = 5,
    ATTACK_STATE_BASH = 6,
    ATTACK_STATE_BOW_DRAW = 8,
    ATTACK_STATE_BOW_ATTACHED = 9,
    ATTACK_STATE_BOW_DRAWN = 10,
    ATTACK_STATE_BOW_FOLLOW_THROUGH = 14,
    ATTACK_STATE_FIRE = 15,
    ATTACK_STATE_FIRING = 16
};

class Actor
{
public:
    // Q14: declared throw() for the bytes: the game function has no exception frame although a temporary with a
    // destructor is alive across these calls, which under /EHsc means they could not throw.
    BGSEquipIndex GetWeaponEquipIndex(const BGSObjectInstanceT<TESObjectWEAP>& akWeapon) const throw();
    ATTACK_STATE_ENUM GetAttackState(BGSEquipIndex aeEquipIndex) const throw();
    BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(BGSEquipIndex aeEquipIndex) const;
};

class TaskQueueInterface
{
public:
    // Q14: declared throw() for the bytes, as Actor::GetAttackState above.
    void QueueRemoveWeapon(Actor* apActor, TESObjectWEAP* apWeapon, BGSEquipIndex aeEquipIndex) throw();
};

extern TaskQueueInterface* DAT_145ac64f0; // the task queue


class WeaponDetachHandler
{
protected:
    virtual bool executeHandler(Actor& arActor, const BSFixedString& arPayload);
};

// src: PC_PDB_2019 0x140f6f870
bool WeaponDetachHandler::executeHandler(Actor& arActor, const BSFixedString& arPayload)
{
    BGSEquipIndex equipIndex = arPayload.QLength() == 0 ? arActor.GetWeaponEquipIndex(BGSObjectInstanceT<TESObjectWEAP>(0, 0))
                                                        : BGSEquipIndex(atoi(arPayload.QString()));
    BGSObjectInstanceT<TESObjectWEAP> weapon = arActor.GetCurrentWeapon(equipIndex);
    ATTACK_STATE_ENUM eState = arActor.GetAttackState(equipIndex);
    if (weapon.pObject && (eState == ATTACK_STATE_FIRE || eState == ATTACK_STATE_FIRING))
        DAT_145ac64f0->QueueRemoveWeapon(&arActor, static_cast<TESObjectWEAP*>(weapon.pObject), equipIndex);
    return true;
}
}   // namespace f4m_140f6f870

// @f4 0x140f6f980
namespace f4m_140f6f980 {
class BSFixedString;
class Actor;
class BGSSoundOutput;
class DialogueResponse;

class TESTopicInfo
{
public:
    BGSSoundOutput* GetSoundOutputModel() const;

    // Bit 13 of the flags word at +0x44.
    bool QFlag13() const { return ((*reinterpret_cast<const unsigned short*>(reinterpret_cast<const char*>(this) + 0x44) >> 13) & 1) != 0; }
    // The topic info at +0x30.
    TESTopicInfo* QInfo30() const { return *reinterpret_cast<TESTopicInfo* const*>(reinterpret_cast<const char*>(this) + 0x30); }
};

class DialogueItem
{
public:
    DialogueResponse* GetCurrentResponse() const;

    TESTopicInfo* QInfo() const { return *reinterpret_cast<TESTopicInfo* const*>(reinterpret_cast<const char*>(this) + 0x18); }
};

enum ACTOR_SOUND_HANDLE
{
};

class AIProcess
{
public:
    DialogueItem* GetGreetingInfo();
    void StopSoundHandle(ACTOR_SOUND_HANDLE aeHandle);
    void PlayVoiceFile(DialogueResponse* apResponse, Actor* apSpeaker, BGSSoundOutput* apOutputModel, bool abFlag);
    void SetPlayingPCap(bool abPlaying);
    void FUN_140e39150(bool abFailed); // AIProcess::SetPCapLineFailed (not in the map)
};

class Actor
{
public:
    AIProcess* QCurrentProcess() const { return *reinterpret_cast<AIProcess* const*>(reinterpret_cast<const char*>(this) + 0x300); }
    float QVoiceTimer() const { return *reinterpret_cast<const float*>(reinterpret_cast<const char*>(this) + 0x38c); }
};

class StartPCapVoiceHandler
{
protected:
    virtual bool executeHandler(Actor& arActor, const BSFixedString&);
};

// src: PC_PDB_2019 0x140f6f980
bool StartPCapVoiceHandler::executeHandler(Actor& arActor, const BSFixedString&)
{
    if (arActor.QCurrentProcess())
    {
        if (arActor.QVoiceTimer() <= 0.0f)
        {
            DialogueItem* pGreeting = arActor.QCurrentProcess()->GetGreetingInfo();
            if (pGreeting)
            {
                DialogueResponse* pResponse = pGreeting->GetCurrentResponse();
                if (pResponse)
                {
                    BGSSoundOutput* pOutputModel = 0;
                    if (pGreeting->QInfo()->QFlag13() || (pGreeting->QInfo()->QInfo30() && pGreeting->QInfo()->QInfo30()->QFlag13()))
                        pOutputModel = pGreeting->QInfo()->GetSoundOutputModel();
                    arActor.QCurrentProcess()->StopSoundHandle(static_cast<ACTOR_SOUND_HANDLE>(0));
                    arActor.QCurrentProcess()->PlayVoiceFile(pResponse, &arActor, pOutputModel, true);
                }
            }
        }
        arActor.QCurrentProcess()->SetPlayingPCap(true);
        arActor.QCurrentProcess()->FUN_140e39150(false);
    }
    return true;
}
}   // namespace f4m_140f6f980

// @f4 0x140f6fa70
namespace f4m_140f6fa70 {
// src: PC_PDB_2019 0x140f6fa70 (EjectShellCasingHandler::executeHandler, Game/AI/Animation/AnimationEventHandlers.cpp)
// The animation event handler that ejects a shell casing from the weapon in the payload's equip slot (or the slot
// of the actor's default weapon when the payload is empty).

struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>; the count is at +8)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
	~BSTSmartPointer()
	{
		T* p = pPtr;
		if (p && _InterlockedDecrement(&p->uiRefCount) == 0)
			delete p;
	}

	T* pPtr;
};

// src: PC_PDB_2019 (TBO_InstanceData : BSIntrusiveRefCounted)
class TBO_InstanceData
{
public:
	virtual ~TBO_InstanceData();

	volatile long uiRefCount;   // 08
};

class TESForm;
class TESObjectWEAP;

// src: PC_PDB_2019
class BGSObjectInstance
{
public:
	BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData) throw();

	TESForm* pObject;                                    // 00
	BSTSmartPointer<TBO_InstanceData> spInstanceData;    // 08
};

// src: PC_PDB_2019 (BGSObjectInstanceT<T>: a form and its instance data)
template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
public:
	BGSObjectInstanceT(TESForm* apObject, TBO_InstanceData* apInstanceData) : BGSObjectInstance(apObject, apInstanceData) {}
};

// src: PC_PDB_2019
class BGSEquipIndex
{
public:
	BGSEquipIndex(unsigned int auiIndex) : uiIndex(auiIndex) {}

	unsigned int uiIndex;
};

// src: PC_PDB_2019
class BSFixedString
{
public:
	const char* QString() const throw();
	unsigned int QLength() const throw();

	void* pData;
};

// src: PC_PDB_2019 (TESObjectWEAP, reduced)
class TESObjectWEAP
{
public:
	static void EjectShellCasing(TESObjectREFR& arRef, const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, BGSEquipIndex aEquipIndex) throw();
};

// src: PC_PDB_2019 (Actor, reduced)
class Actor : public TESObjectREFR
{
public:
	BGSEquipIndex GetWeaponEquipIndex(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon) const throw();
	BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(BGSEquipIndex aEquipIndex) const throw();
};

// src: PC_PDB_2019
template <class T, class U>
class IHandlerFunctor
{
public:
	virtual ~IHandlerFunctor() {}
	virtual bool executeHandler(T& arHandler, const U& arParameter) = 0;

	unsigned int uiRefCount;   // 08
};

// src: PC_PDB_2019
class EjectShellCasingHandler : public IHandlerFunctor<Actor, BSFixedString>
{
public:
	virtual bool executeHandler(Actor& arActor, const BSFixedString& arPayload);
};

bool EjectShellCasingHandler::executeHandler(Actor& arActor, const BSFixedString& arPayload)
{
	BGSEquipIndex kEquipIndex = arPayload.QLength() == 0
		? arActor.GetWeaponEquipIndex(BGSObjectInstanceT<TESObjectWEAP>(0, 0))
		: BGSEquipIndex(atoi(arPayload.QString()));
	BGSObjectInstanceT<TESObjectWEAP> kWeapon = arActor.GetCurrentWeapon(kEquipIndex);
	if (kWeapon.pObject)
		TESObjectWEAP::EjectShellCasing(arActor, kWeapon, kEquipIndex);
	return true;
}
}   // namespace f4m_140f6fa70

// @f4 0x140f6fb70
namespace f4m_140f6fb70 {
class Actor;

class BSFixedString;

class SandManKillHandler;

// src: RTTI (.?AVActor@@); fields from this function
struct SandManKillHandlerActorView {
    uint8_t unk000[0x300];
    void* unk300;   // 300
};

void FUN_140e374c0(void* value);   // the handling of the actor's +0x300 object

// src: modding community (IHandlerFunctor<Actor, BSFixedString>::ExecuteHandler, vtable slot 1) and RTTI (SandManKillHandler). Runs
// FUN_140e374c0 on the actor's +0x300 object when it has one and reports the event handled.
bool ExecuteHandler(SandManKillHandler* handler, Actor& actor, const BSFixedString& tag)
{
    void* value = reinterpret_cast<SandManKillHandlerActorView*>(&actor)->unk300;
    if (value) {
        FUN_140e374c0(value);
    }
    return true;
}
}   // namespace f4m_140f6fb70

// @f4 0x140f6fba0
namespace f4m_140f6fba0 {
struct AIProcess;
struct BGSAction;

struct ActionInputData { // ActionInput::Data  // src: PDB 1.10.155
    union {
        float fData;
        int iData;
        unsigned int uiData;
    };
};

struct ActionInput { // src: PDB 1.10.155
    void** vftable;
    void* spRef;
    void* spTargetRef;
    BGSAction* pAction;
    int ePriority;
    ActionInputData ActionData;
};

struct ActionOutput { // src: PDB 1.10.155
    BSFixedString AnimEvent;
    BSFixedString TargetAnimEvent;
    int iResult;
    void* pSequence;
    const void* pAnimObjIdle;
    unsigned int uiSequenceIndex;
};

struct BGSActionData : ActionInput, ActionOutput { // src: PDB 1.10.155
    unsigned int uiFlags;
};

struct TESActionData : BGSActionData { // src: PDB 1.10.155
};

struct NiPoint3A { // src: PDB 1.10.155
    float x;
    float y;
    float z;
    float pad;
};

struct ObjectRefData { // OBJ_REFR  // src: PDB 1.10.155
    NiPoint3A Angle;
    NiPoint3A Location;
    void* pObjectReference;
};

struct Actor { // src: PDB 1.10.155
    void** vftable;
    char pad_008[0xb8];
    ObjectRefData data;
    char pad_0e8[0x218];
    AIProcess* pCurrentProcess;
};

extern "C" {
extern const unsigned char DAT_142c4a270[];
extern const unsigned char DAT_142c4a2a8[];
extern unsigned __int64 DAT_1459d7608;

bool FUN_140d89dd0(Actor* arActor, bool abArg);                    // Actor::CanKnockDown  // src: PDB 1.10.155
unsigned int FUN_140db8920(Actor* arActor);                        // Actor::GetProcessLevel  // src: PDB 1.10.155
void FUN_140e73f40(AIProcess* pProcess, Actor* arActor, NiPoint3A* pLocation, float fMagnitude); // AIProcess::KnockExplosion  // src: PDB 1.10.155
void* FUN_140411410(Actor* arRef, void* pOut);                     // TESObjectREFR::GetHandle  // src: PDB 1.10.155
void FUN_140811e50(void* pManager, void* pHandle);                 // BGSSynchronizedAnimationManager::DisableSynchronizationForReference  // src: PDB 1.10.155
void* FUN_140802c30();                                             // AnimationSystemUtils::GetDefaultObjectForActionInitializeToBaseState  // src: PDB 1.10.155
void FUN_14016a990(ActionInput* pInput, int ePriority, Actor* arRef, BGSAction* pAction, void* pTargetRef, ActionInputData actionData); // ActionInput::ActionInput  // src: PDB 1.10.155
void FUN_141b41ca0(BSFixedString* pString);                        // BSFixedString::BSFixedString  // src: PDB 1.10.155
void FUN_141b41e60(BSFixedString* pString);                        // BSFixedString::~BSFixedString  // src: PDB 1.10.155
void FUN_140f1e880(TESActionData* pData);                          // TESActionData::DoIt  // src: PDB 1.10.155
void FUN_14016a880(ActionInput* pInput);                           // ActionInput::~ActionInput  // src: PDB 1.10.155
}

char FUN_140f6fba0(void* aThis, Actor* arActor, const void* arFormal) // KnockdownHandler::executeHandler  // src: PDB 1.10.155
{
    if (FUN_140d89dd0(arActor, false))
    {
        AIProcess* currentProcess = arActor->pCurrentProcess;
        if (currentProcess != nullptr && FUN_140db8920(arActor) == 0)
        {
            FUN_140e73f40(currentProcess, arActor, &arActor->data.Location, 0.0f);
            void* syncManager = (void*)DAT_1459d7608;
            unsigned __int64 handleOut;
            void* handle = FUN_140411410(arActor, &handleOut);
            FUN_140811e50(syncManager, handle);
        }
    }
    else if (((bool(__fastcall*)(Actor*, bool))arActor->vftable[0xC0])(arActor, true))
    {
        ActionInputData actionInputData;
        actionInputData.fData = 0.0f;
        BGSAction* action = (BGSAction*)FUN_140802c30();
        TESActionData actionData;
        FUN_14016a990(&actionData, 2, arActor, action, nullptr, actionInputData);
        FUN_141b41ca0(&actionData.AnimEvent);
        FUN_141b41ca0(&actionData.TargetAnimEvent);
        actionData.pSequence = nullptr;
        actionData.pAnimObjIdle = nullptr;
        actionData.vftable = (void**)DAT_142c4a2a8;
        actionData.iResult = 0;
        actionData.uiSequenceIndex = 0;
        actionData.uiFlags = 0;
        FUN_140f1e880(&actionData);
        actionData.vftable = (void**)DAT_142c4a270;
        FUN_141b41e60(&actionData.TargetAnimEvent);
        FUN_141b41e60(&actionData.AnimEvent);
        FUN_14016a880(&actionData);
    }
    return 1;
}
}   // namespace f4m_140f6fba0

// @f4 0x140f6fd00
namespace f4m_140f6fd00 {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

template <uint32_t Bits, uint32_t Age>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() throw() : handle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& o) throw() : handle(o.handle) {}
    uint32_t handle;
};

template <class T, class U>
class BSPointerHandle : public U
{
};

class BSFixedString;
class Actor;
class HandleManager;
class AIProcess;

template <class T>
class NiPointer
{
public:
    NiPointer() throw() : pObject(0) {}
    T* pObject;
};

template <class T, class M>
class BSPointerHandleManagerInterface
{
public:
    static __declspec(noalias) bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& aspOut) throw();
};

class TESObjectREFR
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle() throw();

    char pad00[0x20];
    class RefCountedHandle {
    public:
        virtual void Slot0();
        virtual void DeleteThis() throw();
        volatile long count;
        void DecRefHandle() throw()
        {
            if (((_InterlockedExchangeAdd(&count, -1) - 1) & 0x3ff) == 0)
                DeleteThis();
        }
    } kHandle;                  // 0x20

    void DecRef() throw() { kHandle.DecRefHandle(); }
};

class BGSSynchronizedAnimationManager
{
public:
    bool DisableSynchronizationForReference(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef) throw();
};

extern BGSSynchronizedAnimationManager* DAT_1459d7608;      // pinstanceS
extern const float DAT_14379b888;

class Actor : public TESObjectREFR
{
public:
    bool CanKnockDown(bool abFlag) throw();

    char pad30[0x300 - 0x30];
    AIProcess* pCurrentProcess;     // 0x300
    char pad308[0x380 - 0x308];
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hCurrentCombatTarget;    // 0x380
};

class AIProcess
{
public:
    void KnockExplosion(Actor* apActor, const NiPoint3& arPos, float afForce) throw();
};

int FUN_140db8920(Actor* actor) throw();

class IHandlerFunctor
{
public:
    virtual ~IHandlerFunctor();
    virtual bool executeHandler(Actor& arActor, const BSFixedString&) = 0;
};

class KnockdownTargetHandler : public IHandlerFunctor
{
protected:
    virtual bool executeHandler(Actor& arActor, const BSFixedString&);
};

// src: PC_PDB_2019 0x140f6fd00
bool KnockdownTargetHandler::executeHandler(Actor& arActor, const BSFixedString&)
{
    NiPointer<Actor> spcombatTarget;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTarget = arActor.hCurrentCombatTarget;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hTarget, spcombatTarget);
    Actor* target = spcombatTarget.pObject;
    if (target)
    {
        if (target->CanKnockDown(false))
        {
            AIProcess* process = target->pCurrentProcess;
            if (process && FUN_140db8920(target) == 0)
            {
                process->KnockExplosion(target, *(const NiPoint3*)((char*)&arActor + 0xd0), DAT_14379b888);
                BGSSynchronizedAnimationManager* pManager = DAT_1459d7608;
                pManager->DisableSynchronizationForReference(target->GetHandle());
            }
        }
        target->DecRef();
    }
    return true;
}
}   // namespace f4m_140f6fd00

// @f4 0x140f6fde0
namespace f4m_140f6fde0 {
struct Actor;

// Interned engine string (BSFixedString: one pointer into the string pool, compared by identity).
struct FixedString
{
    const char* data;
};

const FixedString* FUN_14161b6b0();
const FixedString* FUN_14161b710();
void FUN_140e03e40(Actor* actor, bool value);
void FUN_140e03e80(Actor* actor, bool value);

// Animation event handler for deferred-death sync (RTTI name SyncDeferDeathHandler).
class SyncDeferDeathHandler
{
public:
    bool FUN_140f6fde0(Actor* actor, const FixedString* eventName);
};

// Clears the matching deferred-death state on the actor for either of the two sync events.
bool SyncDeferDeathHandler::FUN_140f6fde0(Actor* actor, const FixedString* eventName)
{
    if (eventName->data == FUN_14161b6b0()->data)
        FUN_140e03e40(actor, false);
    else if (eventName->data == FUN_14161b710()->data)
        FUN_140e03e80(actor, false);
    return true;
}
}   // namespace f4m_140f6fde0

// @f4 0x140f6fe40
namespace f4m_140f6fe40 {
extern void* DAT_1459d7608;

void FUN_1408119e0(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool FUN_140f6fe40(void* context, void* const& item)
{
    FUN_1408119e0(DAT_1459d7608, item);
    return true;
}
}   // namespace f4m_140f6fe40

// @f4 0x140f6fe60
namespace f4m_140f6fe60 {
class Actor;

class BSFixedString;

class PlayerFastEquipSoundHandler;
class NiAVObject;

// src: modding community (BSIntrusiveRefCounted: the reference count at +8; the last release deletes it)
class FastEquipRefCounted {
public:
    virtual void DeletingDestructor(uint32_t flags);  // slot 0: the scalar deleting destructor (1 frees the memory)

    volatile long refCount;  // 08
    uint8_t unk0C[0x3c];
    void* sound;             // 48
};

// src: reasoned layout from this function: the equipped item (its sound at +0x1E0)
struct FastEquipItem {
    uint8_t unk000[0x1e0];
    void* sound;   // 1E0
};

// src: reasoned layout from this function: the query result, the item and a reference held on its owner
struct FastEquipResult {
    FastEquipItem* item;            // 00
    FastEquipRefCounted* owner;     // 08 (holds a reference)
};

// src: RTTI (.?AVActor@@); slot 140 gives its 3D node; fields from this function
class FastEquipActorView {
public:
    virtual void v000();
    virtual void v001();
    virtual void v002();
    virtual void v003();
    virtual void v004();
    virtual void v005();
    virtual void v006();
    virtual void v007();
    virtual void v008();
    virtual void v009();
    virtual void v010();
    virtual void v011();
    virtual void v012();
    virtual void v013();
    virtual void v014();
    virtual void v015();
    virtual void v016();
    virtual void v017();
    virtual void v018();
    virtual void v019();
    virtual void v020();
    virtual void v021();
    virtual void v022();
    virtual void v023();
    virtual void v024();
    virtual void v025();
    virtual void v026();
    virtual void v027();
    virtual void v028();
    virtual void v029();
    virtual void v030();
    virtual void v031();
    virtual void v032();
    virtual void v033();
    virtual void v034();
    virtual void v035();
    virtual void v036();
    virtual void v037();
    virtual void v038();
    virtual void v039();
    virtual void v040();
    virtual void v041();
    virtual void v042();
    virtual void v043();
    virtual void v044();
    virtual void v045();
    virtual void v046();
    virtual void v047();
    virtual void v048();
    virtual void v049();
    virtual void v050();
    virtual void v051();
    virtual void v052();
    virtual void v053();
    virtual void v054();
    virtual void v055();
    virtual void v056();
    virtual void v057();
    virtual void v058();
    virtual void v059();
    virtual void v060();
    virtual void v061();
    virtual void v062();
    virtual void v063();
    virtual void v064();
    virtual void v065();
    virtual void v066();
    virtual void v067();
    virtual void v068();
    virtual void v069();
    virtual void v070();
    virtual void v071();
    virtual void v072();
    virtual void v073();
    virtual void v074();
    virtual void v075();
    virtual void v076();
    virtual void v077();
    virtual void v078();
    virtual void v079();
    virtual void v080();
    virtual void v081();
    virtual void v082();
    virtual void v083();
    virtual void v084();
    virtual void v085();
    virtual void v086();
    virtual void v087();
    virtual void v088();
    virtual void v089();
    virtual void v090();
    virtual void v091();
    virtual void v092();
    virtual void v093();
    virtual void v094();
    virtual void v095();
    virtual void v096();
    virtual void v097();
    virtual void v098();
    virtual void v099();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual void v125();
    virtual void v126();
    virtual void v127();
    virtual void v128();
    virtual void v129();
    virtual void v130();
    virtual void v131();
    virtual void v132();
    virtual void v133();
    virtual void v134();
    virtual void v135();
    virtual void v136();
    virtual void v137();
    virtual void v138();
    virtual void v139();
    virtual NiAVObject* v140();

    uint8_t unk008[0xc8];
    uint8_t unk0D0[8];   // D0
};

extern uint32_t DAT_1458e2998;   // the key the query uses
void FUN_140dffd00(Actor* actor, FastEquipResult* result, uint32_t key);                  // finds the equipped item
void FUN_14082f530(void* sound, uint32_t flags, void* position, NiAVObject* node);       // plays the sound

// src: modding community (IHandlerFunctor<Actor, BSFixedString>::ExecuteHandler, vtable slot 1) and RTTI
// (PlayerFastEquipSoundHandler). Plays the equipped item's sound (the owner's, else the item's own) at the actor and
// reports the event handled.
bool ExecuteHandler(PlayerFastEquipSoundHandler* handler, Actor& actor, const BSFixedString& tag)
{
    FastEquipResult result;
    FUN_140dffd00(&actor, &result, DAT_1458e2998);
    if (result.item) {
        void* sound = result.owner ? result.owner->sound : result.item->sound;
        if (sound) {
            FastEquipActorView* view = reinterpret_cast<FastEquipActorView*>(&actor);
            FUN_14082f530(sound, 0, view->unk0D0, view->v140());
        }
    }
    FastEquipRefCounted* owner = result.owner;
    if (owner && _InterlockedDecrement(&owner->refCount) == 0) {
        owner->DeletingDestructor(1);
    }
    return true;
}
}   // namespace f4m_140f6fe60

// @f4 0x140f6ff00
namespace f4m_140f6ff00 {
struct Actor;

// RefrInteraction::Desync(Actor*, bool)   // src: PDB 1.10.155
void FUN_140f1d2d0(Actor* actor, bool desync);

// DesyncInteractionHandler, IHandlerFunctor<Actor, BSFixedString>   // src: RTTI
struct DesyncInteractionHandler
{
    bool executeHandler(Actor* actor, const BSFixedString& formal);
};

// src: PDB 1.10.155
bool DesyncInteractionHandler::executeHandler(Actor* actor, const BSFixedString& formal)
{
    (void)formal;
    FUN_140f1d2d0(actor, true);
    return true;
}
}   // namespace f4m_140f6ff00

// @f4 0x140f6ff20
namespace f4m_140f6ff20 {
class Actor;
class BSFixedString;
class UpdateSightedHandler;

extern BSFixedString DAT_1458d5228;  // the animation-graph variable this handler reads

// src: modding community (IAnimationGraphManagerHolder: GetGraphVariableImplBool is vtable slot 21)
class SightedGraphHolder {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual bool GetGraphVariableImplBool(const BSFixedString& name, bool& value);  // slot 21
};

// src: modding community (Actor: its IAnimationGraphManagerHolder base at +0x48); the 4-bit state at bits 14-17 of
// the flags at +0x134 from this function
struct ActorSightedView {
    uint8_t unk000[0x48];
    SightedGraphHolder graphHolder;  // 48
    uint8_t unk050[0x134 - 0x50];
    uint32_t unk134a : 14;
    uint32_t stateBits : 4;           // 134 bits 14-17
    uint32_t unk134b : 14;
};

// src: reasoned name: the actor's 4-bit state at bits 14-17, 6 and 8 being the sighted ones
inline bool IsSighted(const ActorSightedView* view)
{
    return view->stateBits == 6 || view->stateBits == 8;
}

void FUN_140e04f60(Actor* actor, int state, int unused);  // moves the actor to the given sighted state (0x6E / 0x6F)

// src: modding community (IHandlerFunctor<Actor, BSFixedString>::ExecuteHandler, vtable slot 1) and RTTI
// (UpdateSightedHandler). Reads the graph's sighted variable and, when it disagrees with the actor's state
// (states 6 and 8 count as sighted), switches the actor to state 0x6E (sighted) or 0x6F.
bool ExecuteHandler(UpdateSightedHandler* handler, Actor& actor, const BSFixedString& tag)
{
    ActorSightedView* view = reinterpret_cast<ActorSightedView*>(&actor);
    bool sighted;
    if (view->graphHolder.GetGraphVariableImplBool(DAT_1458d5228, sighted)) {
        if (IsSighted(view) != sighted) {
            if (sighted) {
                FUN_140e04f60(&actor, 0x6E, 0);
            } else {
                FUN_140e04f60(&actor, 0x6F, 0);
            }
        }
    }
    return true;
}
}   // namespace f4m_140f6ff20

// @f4 0x140f6ffa0
namespace f4m_140f6ffa0 {
struct Object_140f6ffa0;
struct Object2_140f6ffa0;
struct Object3_140f6ffa0;

struct Object_140f6ffa0
{
    int m0; 
};

struct Object2_140f6ffa0
{
    int m0; 
};

struct Object3_140f6ffa0
{
    virtual void* unk0(int);
    int m8; 
};

struct StackObj20_140f6ffa0
{
    uint8_t pad0[0x8];
    Object3_140f6ffa0* m8; 
};


extern "C" void* FUN_1402f7b50(void*, int, int);
extern "C" void* FUN_140dffdd0(void*, void*, void*);
extern "C" void* FUN_141b41fe0(void*);
extern "C" int FUN_141b42170(void*, void*, void*);
extern "C" int (*DAT_142c18020)(void*);

void* FUN_140f6ffa0(Object2_140f6ffa0* apArg1, void* apArg2, void* apArg3)
{
    int tmp;
    StackObj20_140f6ffa0 tmp2;
    int tmp3;
    tmp = 0;
    int result = FUN_141b42170(apArg3, apArg2, apArg3);
    void* value6;
    int value7;
    if (result == 0)
    {
        FUN_1402f7b50(&tmp2, 0, 0);
        value7 = 1;
        value6 = FUN_140dffdd0(apArg2, &tmp3, &tmp2);
    }
    else
    {
        void* result4 = FUN_141b41fe0(apArg3);
        int result5 = DAT_142c18020(result4);
        tmp = result5;
        value6 = &tmp;
        value7 = 0;
    }
    apArg1->m0 = *(int*)value6;
    if ((value7 & 1) != 0 && tmp2.m8 != 0)
    {
        Object3_140f6ffa0* ref = tmp2.m8;
        if (_InterlockedDecrement((long*)&ref->m8) == 0)
        {
            ref->unk0(1);
        }
    }
    return apArg1;
}
}   // namespace f4m_140f6ffa0
