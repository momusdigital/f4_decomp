// Functions of game/ai/ActorState in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdint.h>
#include <emmintrin.h>
#include <stddef.h>
#include "shared/DispatchObject.h"
#include "IMovementState.h"
#include "TESForm.h"
#include "MemoryManager.h"
#include "enums/GUN_STATE.h"

// @f4 0x140e22df0  game/ai/ActorState.cpp:82
namespace ns_ActorState_SetWeaponMagicDrawn {
// Marks the actor's weapon drawn (3) or sheathed (0), unless it already wants the other state (4 or 1).
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: CommonLibF4 Actor.h
enum class WEAPON_STATE : uint32_t
{
    kSheathed,
    kWantToDraw,
    kDrawing,
    kDrawn,
    kWantToSheathe,
    kSheathing
};


// src: RTTI (ActorState), members after CommonLibF4 Actor.h
class ActorState : public IMovementState
{
public:
    bool SetWeaponMagicDrawn(bool drawn);   // src: CommonLibF4 Actor.h (ActorState slot 21; vtable from the f4decomp symbol map)

    uint32_t moveMode : 14;           // 08:00
    uint32_t flyState : 3;            // 08:14
    uint32_t lifeState : 4;           // 08:17
    uint32_t knockState : 4;          // 08:21
    uint32_t meleeAttackState : 3;    // 08:25
    uint32_t talkingToPlayer : 1;     // 08:28
    uint32_t forceRun : 1;            // 08:29
    uint32_t forceSneak : 1;          // 08:30
    uint32_t headTracking : 1;        // 08:31
    uint32_t reanimating : 1;         // 0C:00
    WEAPON_STATE weaponState : 3;     // 0C:01
};

bool ActorState::SetWeaponMagicDrawn(bool abTF)
{
    if (weaponState != (abTF ? WEAPON_STATE::kWantToSheathe : WEAPON_STATE::kWantToDraw))
        weaponState = abTF ? WEAPON_STATE::kDrawn : WEAPON_STATE::kSheathed;
    return true;
}
}   // namespace ns_ActorState_SetWeaponMagicDrawn

// @f4 0x140e22e40  game/ai/ActorState.cpp:91
// Reasoned: a 3-bit mode in bits 1-3 of the word at 0x0c.
struct ActorState_SetWeaponState_Object
{
    bool ActorState_SetWeaponState(uint32_t mode);

    uint8_t  unk00[0xc];
    uint32_t unk0C_0 : 1; // 0x0c
    uint32_t mode : 3;
    uint32_t unkHigh : 28;
};

bool ActorState_SetWeaponState_Object::ActorState_SetWeaponState(uint32_t value)
{
    mode = value;
    return true;
}

// @f4 0x140e22e60  game/ai/ActorState.cpp:47
struct FlagsHolder
{
    uint64_t unk00;
    uint16_t flags;
};

uint16_t ActorState_GetMoveModeForMaxSpeed(FlagsHolder* holder, uint8_t mode)
{
    uint16_t flags = holder->flags & 0x0f3f;

    switch (mode)
    {
    case 1:
        flags |= 0x1000;
        break;
    case 2:
        flags |= 0x0080;
        break;
    case 3:
        flags |= 0x2000;
        break;
    default:
        flags |= 0x0040;
        break;
    }

    return flags;
}

// @f4 0x140e22eb0  game/ai/ActorState.cpp:135
namespace ns_ActorState_SetGunState {
struct ActorState;

struct ActorState
{
    uint8_t pad0[0xc];
    int mc;
    void ActorState_SetGunState(int apArg2, unsigned char apArg3);
};

void ActorState::ActorState_SetGunState(int aeState, uint8_t abVal)
{
    if (abVal)
    {
        if (aeState == GUN_STATE_FIRING)
        {
            unsigned int old = this->mc;
            int diff = (int)((old >> 0xe) & 0xf) - 6;
            bool b = diff == 0 || diff == 2;
            int v;
            v = (b != 0);
            v += 7;
            this->mc = (old ^ (v << 0xe)) & 0x3c000 ^ old;
            return;
        }
        if (aeState == GUN_STATE_SIGHTED)
        {
            unsigned int old = this->mc;
            unsigned int gun = (old >> 0xe) & 0xf;
            this->mc = (((gun - 7) <= 1 ? 8 : 6) * 0x4000 ^ old) & 0x3c000 ^ old;
            return;
        }
        this->mc &= -0x3c001;
        this->mc |= (aeState & 0xf) * 0x4000;
        return;
    }
    if (aeState == GUN_STATE_FIRING)
    {
        if ((this->mc & 0x3c000) != 0x20000)
        {
            goto L_d3;
        }
        (&this->mc)[0] = (this->mc & 0xfffdbfff) | 0x18000;
        return;
    }
    if (aeState == GUN_STATE_SIGHTED)
    {
        if ((this->mc & 0x3c000) == 0x20000)
        {
            this->mc = (this->mc & 0xfffdffff) | 0x1c000;
            return;
        }
        L_d3: ;
    }
    if (aeState == (int)(0xf & ((unsigned int)this->mc >> 0xe)))
    {
        auto t1 = this->mc;
        (&this->mc)[0] = t1 & 0xfffc3fff;
    }
}
}   // namespace ns_ActorState_SetGunState

// @f4 0x140e22fb0  game/ai/ActorState.cpp:41
namespace ns_ActorState_ctor {
struct ActorState;

struct ActorState
{
	void** pVtable;
	unsigned int u8;
	unsigned int uc;
};

extern void* ActorState_vftable[];

ActorState* ActorState_ctor(ActorState* apThis)
{
	apThis->uc = apThis->uc & 0xfff00100;
	apThis->uc = apThis->uc | 0x100100;
	apThis->pVtable = ActorState_vftable;
	apThis->u8 = 0x80000000;
	return apThis;
}
}   // namespace ns_ActorState_ctor

// @f4 0x140e22fe0  game/ai/ActorState.cpp:97
namespace ns_ActorState_DoSetMoveMode {
// Sets the move mode.
// Written after the matched Skyrim SE source of the same function (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.


// src: RTTI (ActorState), members after CommonLibF4 Actor.h
class ActorState : public IMovementState
{
public:
    bool DoSetMoveMode(uint16_t mode);

    uint32_t moveMode : 14;           // 08:00
    uint32_t flyState : 3;            // 08:14
    uint32_t lifeState : 4;           // 08:17
    uint32_t knockState : 4;          // 08:21
    uint32_t meleeAttackState : 3;    // 08:25
    uint32_t talkingToPlayer : 1;     // 08:28
    uint32_t forceRun : 1;            // 08:29
    uint32_t forceSneak : 1;          // 08:30
    uint32_t headTracking : 1;        // 08:31
};

bool ActorState::DoSetMoveMode(uint16_t anMoveMode)
{
    moveMode = anMoveMode;
    return true;
}
}   // namespace ns_ActorState_DoSetMoveMode

// @f4 0x140e23000  game/ai/ActorState.cpp:103
namespace ns_ActorState_DoSetMoveModeBits {
// Sets the given bits of the move mode.
// Written after the matched Skyrim SE source of the same function (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.


// src: RTTI (ActorState), members after CommonLibF4 Actor.h
class ActorState : public IMovementState
{
public:
    bool DoSetMoveModeBits(uint16_t bits);

    uint32_t moveMode : 14;           // 08:00
    uint32_t flyState : 3;            // 08:14
    uint32_t lifeState : 4;           // 08:17
    uint32_t knockState : 4;          // 08:21
    uint32_t meleeAttackState : 3;    // 08:25
    uint32_t talkingToPlayer : 1;     // 08:28
    uint32_t forceRun : 1;            // 08:29
    uint32_t forceSneak : 1;          // 08:30
    uint32_t headTracking : 1;        // 08:31
};

bool ActorState::DoSetMoveModeBits(uint16_t asBits)
{
    moveMode |= asBits;
    return true;
}
}   // namespace ns_ActorState_DoSetMoveModeBits

// @f4 0x140e23020  game/ai/ActorState.cpp:109
// Clears the given bits of the move mode.
// Written after the matched Skyrim SE source of the same function (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.


// src: RTTI (ActorState), members after CommonLibF4 Actor.h
class ActorState : public IMovementState
{
public:
    bool DoClearMoveModeBits(uint16_t bits);

    uint32_t moveMode : 14;           // 08:00
    uint32_t flyState : 3;            // 08:14
    uint32_t lifeState : 4;           // 08:17
    uint32_t knockState : 4;          // 08:21
    uint32_t meleeAttackState : 3;    // 08:25
    uint32_t talkingToPlayer : 1;     // 08:28
    uint32_t forceRun : 1;            // 08:29
    uint32_t forceSneak : 1;          // 08:30
    uint32_t headTracking : 1;        // 08:31
};

bool ActorState::DoClearMoveModeBits(uint16_t bits)
{
    moveMode &= ~bits;
    return true;
}

// @f4 0x140e23040  game/ai/ActorState.cpp:115
namespace ns_ActorState_DoGetMoveMode {
struct ActorState {
    void* f00;
    unsigned int value;
    unsigned int DoGetMoveMode();
};

// src: reasoned — 14-bit field read
unsigned int ActorState::DoGetMoveMode()
{
    return value & 0x3fff;
}
}   // namespace ns_ActorState_DoGetMoveMode

// @f4 0x140e23050  game/ai/ActorState.cpp:121
struct FlaggedObject {
    uint64_t field_0;
    uint32_t flags;
};

bool ActorState_DoGetMoveMode_ushort(FlaggedObject* object, uint16_t mask) {
    return (object->flags & mask & 0x3fff) != 0;
}

// @f4 0x140e23070  game/ai/ActorState.cpp:127
namespace ns_ActorState_DoGetMoveModeBits {
// True when all the given bits of the move mode are set.
// Written after the matched Skyrim SE source of the same function (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.


// src: RTTI (ActorState), members after CommonLibF4 Actor.h
class ActorState : public IMovementState
{
public:
    bool ActorState_DoGetMoveModeBits(uint16_t bits) const;

    uint32_t moveMode : 14;           // 08:00
    uint32_t flyState : 3;            // 08:14
    uint32_t lifeState : 4;           // 08:17
    uint32_t knockState : 4;          // 08:21
    uint32_t meleeAttackState : 3;    // 08:25
    uint32_t talkingToPlayer : 1;     // 08:28
    uint32_t forceRun : 1;            // 08:29
    uint32_t forceSneak : 1;          // 08:30
    uint32_t headTracking : 1;        // 08:31
};

bool ActorState::ActorState_DoGetMoveModeBits(uint16_t asBits) const
{
    return (moveMode & asBits) == asBits ? true : false;
}
}   // namespace ns_ActorState_DoGetMoveModeBits

// @f4 0x140e23090  game/ai/ActorState.cpp:160
class Actor;

// src: RTTI (slot 38 of Actor's vtable, shared with 1 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void ActorState_SetReloadingImpl(Actor* object)
{
}

// @f4 0x140e230a0  game/ai/ActorState.cpp:251
namespace ns_ActorState_DoGetSprinting {
struct ActorState {
    void* f00;
    unsigned int value;
};

// src: reasoned — flag bit 8 of the dword at 0x8
bool ActorState_DoGetSprinting(const ActorState* self)
{
    if ((self->value >> 8) & 1)
        return true;
    return false;
}
}   // namespace ns_ActorState_DoGetSprinting

// @f4 0x140e230b0  game/ai/ActorState.cpp:166
namespace ns_ActorState_SaveGame {

// src: PC_PDB_2019 (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* form, uint32_t flags);
    void SaveVariableSizedValue(uint32_t value);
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


// src: PC_PDB_2019 (ActorState)
class ActorState : public IMovementState
{
protected:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

public:
    uint32_t nMoveMode : 14;            // 08
    uint32_t nFlyState : 3;
    uint32_t nLifeState : 4;
    uint32_t nKnockState : 4;
    uint32_t nMeleeAttackState : 3;
    uint32_t bTalkingToPlayer : 1;
    uint32_t bForceRun : 1;
    uint32_t bForceSneak : 1;
    uint32_t bHeadTracking : 1;
    uint32_t bReanimating : 1;          // 0c
    uint32_t nWeaponState : 3;
    uint32_t bWantBlocking : 1;
    uint32_t bFlightBlocked : 1;
    uint32_t nRecoil : 2;
    uint32_t bAllowFlying : 1;
    uint32_t bStaggered : 1;
    uint32_t bInWrongProcessLevel : 1;
    uint32_t nStance : 3;
    uint32_t nGunState : 4;
    uint32_t nInteractingState : 2;
    uint32_t bHeadTrackRotation : 1;
    uint32_t bInSyncAnim : 1;
};

// src: PC_PDB_2019 0x140e230b0
void ActorState::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    {
        uint16_t data = nMoveMode;
        apSaveGameBuffer->Write(data);
    }
    {
        uint8_t data = nFlyState;
        apSaveGameBuffer->Write(data);
    }
    {
        uint8_t data = nLifeState;
        apSaveGameBuffer->Write(data);
    }
    {
        uint8_t data = nKnockState;
        apSaveGameBuffer->Write(data);
    }
    {
        uint8_t data = nMeleeAttackState;
        apSaveGameBuffer->Write(data);
    }
    {
        uint8_t data = bTalkingToPlayer;
        apSaveGameBuffer->Write(data);
    }
    {
        uint8_t data = bForceRun;
        apSaveGameBuffer->Write(data);
    }
    {
        uint8_t data = bForceSneak;
        apSaveGameBuffer->Write(data);
    }
    {
        uint8_t data = bHeadTracking;
        apSaveGameBuffer->Write(data);
    }
    {
        uint8_t data = bReanimating;
        apSaveGameBuffer->Write(data);
    }
    {
        uint8_t data = nWeaponState;
        apSaveGameBuffer->Write(data);
    }
    {
        uint8_t data = bWantBlocking;
        apSaveGameBuffer->Write(data);
    }
    {
        uint8_t data = nRecoil;
        apSaveGameBuffer->Write(data);
    }
    {
        uint8_t data = bAllowFlying;
        apSaveGameBuffer->Write(data);
    }
    {
        uint8_t data = bStaggered;
        apSaveGameBuffer->Write(data);
    }
    {
        uint8_t data = bFlightBlocked;
        apSaveGameBuffer->Write(data);
    }
    {
        uint8_t data = nStance;
        apSaveGameBuffer->Write(data);
    }
    {
        uint8_t data = nGunState;
        apSaveGameBuffer->Write(data);
    }
    {
        uint8_t data = nInteractingState;
        apSaveGameBuffer->Write(data);
    }
    {
        uint8_t data = bHeadTrackRotation;
        apSaveGameBuffer->Write(data);
    }
    {
        uint8_t data = bInSyncAnim;
        apSaveGameBuffer->Write(data);
    }
}
}   // namespace ns_ActorState_SaveGame

// @f4 0x140e234d0  game/ai/ActorState.cpp:193
// Reads a packed settings block back from a save-game reader, one field per value; the last field only exists
// from format version 0x3C on.

// The save-game reader.
class Reader
{
public:
    virtual void Unk_00();
    virtual uint8_t GetVersion();
};

void BGSLoadGameBuffer_LoadDataEndian(Reader* reader, void* destination, uint32_t size, uint32_t align);

// Reads one value of the given type.
template <class T>
inline T Read(Reader* reader)
{
    T value;
    BGSLoadGameBuffer_LoadDataEndian(reader, &value, sizeof(T), sizeof(T));
    return value;
}

// Two words of packed settings.
struct PackedState
{
    void* owner;              // 00
    uint32_t primary0 : 14;   // 08
    uint32_t primary14 : 3;
    uint32_t primary17 : 4;
    uint32_t primary21 : 4;
    uint32_t primary25 : 3;
    uint32_t primary28 : 1;
    uint32_t primary29 : 1;
    uint32_t primary30 : 1;
    uint32_t primary31 : 1;
    uint32_t secondary0 : 1;  // 0C
    uint32_t secondary1 : 3;
    uint32_t secondary4 : 1;
    uint32_t secondary5 : 1;
    uint32_t secondary6 : 2;
    uint32_t secondary8 : 1;
    uint32_t secondary9 : 1;
    uint32_t secondary10 : 1;
    uint32_t secondary11 : 3;
    uint32_t secondary14 : 4;
    uint32_t secondary18 : 2;
    uint32_t secondary20 : 1;
    uint32_t secondary21 : 1;
};


void ActorState_LoadGame(PackedState* state, Reader* reader)
{
    state->primary0 = Read<uint16_t>(reader);
    state->primary14 = Read<uint8_t>(reader);
    state->primary17 = Read<uint8_t>(reader);
    state->primary21 = Read<uint8_t>(reader);
    state->primary25 = Read<uint8_t>(reader);
    state->primary28 = Read<uint8_t>(reader);
    state->primary29 = Read<uint8_t>(reader);
    state->primary30 = Read<uint8_t>(reader);
    state->primary31 = Read<uint8_t>(reader);
    state->secondary0 = Read<uint8_t>(reader);
    state->secondary1 = Read<uint8_t>(reader);
    state->secondary4 = Read<uint8_t>(reader);
    state->secondary6 = Read<uint8_t>(reader);
    state->secondary8 = Read<uint8_t>(reader);
    state->secondary9 = Read<uint8_t>(reader);
    state->secondary5 = Read<uint8_t>(reader);
    state->secondary11 = Read<uint8_t>(reader);
    state->secondary14 = Read<uint8_t>(reader);
    state->secondary18 = Read<uint8_t>(reader);
    state->secondary20 = Read<uint8_t>(reader);
    if (reader->GetVersion() >= 0x3C)
        state->secondary21 = Read<uint8_t>(reader);
    else
        state->secondary21 = 0;
}

// @f4 0x140e23850  game/ai/ActorState.cpp:224
// Stand-in for the object whose pending-state bits are adjusted here.
struct PendingState {
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
};

// ActorState_Revert: signal the pending flag, normalise the state bits, and return them.
int ActorState_Revert(PendingState* self) {
    int bits = self->unk0c;
    self->unk08 = 0x80000000;
    bits = (bits & 0xffd00100) | 0x100100;
    self->unk0c = bits;
    return bits;
}

// @f4 0x140e23870
extern const char IMovementState_vftable[];

DispatchObject* IMovementState_ctor(DispatchObject* self)
{
    self->dispatch = IMovementState_vftable;
    return self;
}

// @f4 0x140e23880
namespace ns_ActorState_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void IMovementInterface_dtor(void* object);

// src: RTTI (IMovementState, vtable slot 0 is its scalar deleting destructor)
class IMovementState
{
public:
	virtual ~IMovementState() { IMovementInterface_dtor(this); }

	void* ActorState_scalar_deleting_dtor(unsigned int flags);
};

void* IMovementState::ActorState_scalar_deleting_dtor(unsigned int flags)
{
	this->IMovementState::~IMovementState();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_ActorState_scalar_deleting_dtor
