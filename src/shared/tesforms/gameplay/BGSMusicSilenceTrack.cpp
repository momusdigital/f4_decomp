// Functions of shared/tesforms/gameplay/BGSMusicSilenceTrack in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include <intrin.h>
#include <new>
#include <stdlib.h>
#include <stdint.h>
#include <stddef.h>
#include <windows.h>
#include "MemoryManager.h"
#include "shared/BSIMusicTrack.h"
#include "enums/BSCRC32.h"

// @f4 0x1404b88d0  shared/tesforms/gameplay/BGSMusicSilenceTrack.cpp:39
extern int uiSilenceClassKey;
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);

int BGSMusicSilenceTrack_GetTrackTypeS()
{
    if (uiSilenceClassKey == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&uiSilenceClassKey, "BGSMusicSilenceTrack", BSCRC32::FORCE_CASE_NONE, 0);
    }
    return uiSilenceClassKey;
}

// @f4 0x1404b8910  shared/tesforms/gameplay/BGSMusicSilenceTrack.cpp:97
namespace ns_BGSMusicSilenceTrack_Load {
// Loads a silence music track from its plugin record: each subrecord the base track knows is handed to it, and the
// FLTV subrecord gives the duration.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class TESFile
{
public:
    uint32_t TESFile_GetTESChunk();            // TESFile::GetTESChunk (src: CommonLibF4 TESFile.h, id 641361)
    bool TESFile_NextChunk();                // moves to the next subrecord
    void TESFile_GetChunkData_uint(void* data, uint32_t size);
};

// src: RTTI (BGSMusicTrack)
class BGSMusicTrack
{
public:
    bool BGSMusicTrack_IsConditionChunk(uint32_t type);
    void BGSMusicTrack_LoadConditions(TESFile* file);

    unsigned char unknown000[0x18];
};

// src: RTTI (BGSMusicSilenceTrack); the field as the record format names it (xEdit: FLTV, Duration).
class BGSMusicSilenceTrack : public BGSMusicTrack
{
public:
    void BGSMusicSilenceTrack_Load(TESFile* file);

    float duration;
};

void BGSMusicSilenceTrack::BGSMusicSilenceTrack_Load(TESFile* apFile)
{
    uint32_t type = apFile->TESFile_GetTESChunk();
    while (type)
    {
        if (BGSMusicTrack_IsConditionChunk(type))
            BGSMusicTrack_LoadConditions(apFile);
        else if (type == 0x56544C46)     // 'FLTV'
            apFile->TESFile_GetChunkData_uint(&duration, sizeof(duration));
        if (!apFile->TESFile_NextChunk())
            break;
        type = apFile->TESFile_GetTESChunk();
    }
}
}   // namespace ns_BGSMusicSilenceTrack_Load

// @f4 0x1404b89a0  shared/tesforms/gameplay/BGSMusicSilenceTrack.cpp:49
namespace ns_BGSMusicSilenceTrack_DoUpdate {
extern unsigned long long (*imp_GetTickCount64)();


class BGSMusicSilenceTrack
{
public:
    virtual void Dummy0();
    virtual void DoUpdate();
    virtual void DoPlay();
    virtual void DoPause();
    virtual void DoFinish();
    virtual void GetDurationImpl();
    virtual void GetType();
    virtual void TestCanPlay();
    virtual int GetState();

    void BGSMusicSilenceTrack_DoUpdate();

    int state;          // 0x08
    char pad0c[0x18 - 0x0c];
    float duration;     // 0x18
    char pad1c[4];
    unsigned long long startTime;   // 0x20
};

void BGSMusicSilenceTrack::BGSMusicSilenceTrack_DoUpdate()
{
    uint64_t limit = (uint64_t)(int64_t)(duration * 1000.0f);
    if (GetState() == 1)
    {
        if (imp_GetTickCount64() - startTime > (uint32_t)limit)
            state = 4;
    }
}
}   // namespace ns_BGSMusicSilenceTrack_DoUpdate

// @f4 0x1404b8a00  shared/tesforms/gameplay/BGSMusicSilenceTrack.cpp:59
namespace ns_BGSMusicSilenceTrack_DoPlay {
// Plays the silent track: resumed from a pause, its play time moves on by the paused time; otherwise it starts now. Its status becomes playing (1).
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (BSIMusicTrack); slots 00-08 and trackStatus after CommonLibF4 FormComponents.h
class BSIMusicTrack
{
public:
    virtual ~BSIMusicTrack();
    virtual void DoUpdate();
    virtual void DoPlay();
    virtual void DoPause();
    virtual void DoFinish(bool immediate, float fadeTime);
    virtual float GetDurationImpl() const;
    virtual uint32_t GetType() const;
    virtual bool TestCanPlay() const;
    virtual int32_t GetMusicStatus() const;   // MUSIC_STATUS

    int32_t trackStatus;   // 08
};

// src: RTTI (BGSMusicTrack)
class BGSMusicTrack : public BSIMusicTrack
{
};

// src: RTTI (BGSMusicSilenceTrack); the tick count fields are named in our own words
class BGSMusicSilenceTrack : public BGSMusicTrack
{
public:
    void BGSMusicSilenceTrack_DoPlay();   // BGSMusicSilenceTrack's DoPlay (src: CommonLibF4 FormComponents.h, slot 02)

    unsigned char unknown010[0x10];
    ULONGLONG playTickCount;    // 020
    ULONGLONG pauseTickCount;   // 028
};

void BGSMusicSilenceTrack::BGSMusicSilenceTrack_DoPlay()
{
    ULONGLONG now = GetTickCount64();
    if (GetMusicStatus() == 2)
    {
        playTickCount += now - pauseTickCount;
        trackStatus = 1;
        return;
    }
    playTickCount = now;
    trackStatus = 1;
}
}   // namespace ns_BGSMusicSilenceTrack_DoPlay

// @f4 0x1404b8a60  shared/tesforms/gameplay/BGSMusicSilenceTrack.cpp:77
namespace ns_BGSMusicSilenceTrack_DoPause {
// Pauses the silent track: remembers the tick count at the pause and sets the status to paused (2).
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (BSIMusicTrack); trackStatus after CommonLibF4 FormComponents.h
class BSIMusicTrack
{
public:
    virtual ~BSIMusicTrack();

    int32_t trackStatus;   // 08
};

// src: RTTI (BGSMusicTrack)
class BGSMusicTrack : public BSIMusicTrack
{
};

// src: RTTI (BGSMusicSilenceTrack); the tick count field is named in our own words
class BGSMusicSilenceTrack : public BGSMusicTrack
{
public:
    void BGSMusicSilenceTrack_DoPause();   // BGSMusicSilenceTrack's DoPause (src: CommonLibF4 FormComponents.h, slot 03)

    unsigned char unknown010[0x18];
    ULONGLONG pauseTickCount;   // 028
};

void BGSMusicSilenceTrack::BGSMusicSilenceTrack_DoPause()
{
    pauseTickCount = GetTickCount64();
    trackStatus = 2;
}
}   // namespace ns_BGSMusicSilenceTrack_DoPause

// @f4 0x1404b8a90  shared/tesforms/gameplay/BGSMusicSilenceTrack.cpp:85
struct Object_1404b8a90
{
    void BGSMusicSilenceTrack_DoFinish();

    uint8_t unk00[0x8];
    uint32_t value; // 0x08
};

// Sets the field at 0x8 to 4.
void Object_1404b8a90::BGSMusicSilenceTrack_DoFinish()
{
    value = 4;
}

// @f4 0x1404b8aa0  bssystem/bstcreatefactory.h:124
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSMusicSilenceTrack, BSIMusicTrack>, BSTCreateFactoryManager<unsigned int, BSIMusicTrack, 8>>
extern const void* const AutoRegisterFactory_vftable_BGSMusicSilenceTrack;
// vtable of AutoRegisterCreator<BGSMusicSilenceTrack, BSTCreateFactoryManager<unsigned int, BSIMusicTrack, 8>>
extern const void* const AutoRegisterCreator_vftable_BGSMusicSilenceTrack;

void* BSTSingletonImplicit_QInstance_BSIMusicTrack();
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_BGSMusicPaletteTrack_2(void* creators, const unsigned int& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSMusicSilenceTrack, BSTCreateFactoryManager<unsigned int, BSIMusicTrack, 8>>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the BSIMusicTrack
// factory manager, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSMusicSilenceTrack(const void** creator, const unsigned int& key)
{
    *creator = &AutoRegisterFactory_vftable_BGSMusicSilenceTrack;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_BGSMusicPaletteTrack_2(static_cast<char*>(BSTSingletonImplicit_QInstance_BSIMusicTrack()) + 8, key, &self);
    *creator = &AutoRegisterCreator_vftable_BGSMusicSilenceTrack;
    return creator;
}

// @f4 0x1404b8af0  bssystem/bstfactory.h:205
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSMusicSilenceTrack, BSIMusicTrack>, BSTCreateFactoryManager<unsigned int, BSIMusicTrack, 8>>
extern const void* const AutoRegisterFactory_vftable_BGSMusicSilenceTrack;

void* BSTSingletonImplicit_QInstance_BSIMusicTrack();
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_BGSMusicPaletteTrack_2(void* creators, const unsigned int& key, const void* const* creator);

// src: RTTI AutoRegisterFactory<BSTDerivedCreator<BGSMusicSilenceTrack, BSIMusicTrack>, BSTCreateFactoryManager<unsigned int, BSIMusicTrack, 8>>
// (constructor): registers the creator under its key with the BSIMusicTrack factory manager.
const void** AutoRegisterFactory_BGSMusicSilenceTrack(const void** creator, const unsigned int& key)
{
    *creator = &AutoRegisterFactory_vftable_BGSMusicSilenceTrack;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_BGSMusicPaletteTrack_2(static_cast<char*>(BSTSingletonImplicit_QInstance_BSIMusicTrack()) + 8, key, &self);
    return creator;
}

// @f4 0x1404b8b50  shared/tesforms/gameplay/BGSMusicSilenceTrack.h:37
struct Object
{
	void** pVtable;
	char pad08[0x10];
	unsigned int u18;
	char pad1c[0x4];
	unsigned __int64 u20;
	unsigned __int64 u28;
};
extern void* BGSMusicSilenceTrack_vftable[];
void BGSMusicTrack_ctor(Object* apThis);

Object* BGSMusicSilenceTrack_ctor(Object* apThis)
{
	BGSMusicTrack_ctor(apThis);
	apThis->pVtable = BGSMusicSilenceTrack_vftable;
	apThis->u18 = 0;
	apThis->u20 = 0;
	apThis->u28 = 0;
	return apThis;
}

// @f4 0x1404b8bc0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSMusicSilenceTrack {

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
//   AutoRegisterCreator<BGSMusicSilenceTrack, BSTCreateFactoryManager<unsigned int, BSIMusicTrack, 8>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSIMusicTrack>* AutoRegisterCreator_BGSMusicSilenceTrack_ScalarDeletingDestructor(IBSTCreator<BSIMusicTrack>* creator, uint32_t flags)
{
    creator->IBSTCreator<BSIMusicTrack>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSMusicSilenceTrack

// @f4 0x1404b8c10
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSMusicSilenceTrack {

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
//   AutoRegisterFactory<BSTDerivedCreator<BGSMusicSilenceTrack, BSIMusicTrack>, BSTCreateFactoryManager<unsigned int, BSIMusicTrack, 8>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSIMusicTrack>* AutoRegisterFactory_BSTDerivedCreator_BGSMusicSilenceTrack_BSIMusicTrack_ScalarDeletingDestructor(IBSTCreator<BSIMusicTrack>* object, uint32_t flags)
{
    object->IBSTCreator<BSIMusicTrack>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSMusicSilenceTrack

// @f4 0x1404b8c60
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BGSMusicSilenceTrack {

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

inline MemoryManager* GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return &MemoryManager_Instance_cbuffer;
}


// src: RTTI
template <class T>
struct IBSTCreator {
    virtual ~IBSTCreator() {}
    virtual T* Create() const = 0;
};

// Deleting destructor of the music-track creator: destroys it and frees it when asked to.
IBSTCreator<BSIMusicTrack>* BSTDerivedCreator_scalar_deleting_dtor_BGSMusicSilenceTrack(IBSTCreator<BSIMusicTrack>* creator, uint32_t flags)
{
    creator->IBSTCreator<BSIMusicTrack>::~IBSTCreator();
    if (flags & 1)
        MemoryManager_Deallocate(GetMemoryManager(), creator, false);
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BGSMusicSilenceTrack

// @f4 0x1404b8cb0
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BGSMusicTrack_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSMusicSilenceTrack_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BGSMusicTrack_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}

// @f4 0x1404b8d10  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_BGSMusicSilenceTrack_BSIMusicTrack_Create {
extern char MemoryManager_Instance_cbuffer;      // the memory manager
extern int MemoryManager_Instance_uiinitFence;       // its initialization state (2 = ready)

void MemoryManager_UpdateInitState(void* manager, int* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);


class BSIMusicTrack_BGSMusicTrack_ctor
{
public:
    BSIMusicTrack_BGSMusicTrack_ctor() throw();
    virtual void Dummy0();

    char pad08[0x18 - 8];
};

class BGSMusicSilenceTrack : public BSIMusicTrack_BGSMusicTrack_ctor
{
public:
    BGSMusicSilenceTrack() throw() : fDuration(0), uiPlayTime(0), uiPauseTime(0) {}

    static void* operator new(size_t size) throw()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }

    virtual void Dummy0();

    uint32_t fDuration;
    void* uiPlayTime;
    void* uiPauseTime;
};

template <class Derived, class Base>
struct BSTDerivedCreator
{
    virtual void Dummy0();
    Base* BSTDerivedCreator_BGSMusicSilenceTrack_BSIMusicTrack_Create();
};

template <>
BSIMusicTrack* BSTDerivedCreator<BGSMusicSilenceTrack, BSIMusicTrack>::BSTDerivedCreator_BGSMusicSilenceTrack_BSIMusicTrack_Create()
{
    return (BSIMusicTrack*)new BGSMusicSilenceTrack();
}
}   // namespace ns_BSTDerivedCreator_BGSMusicSilenceTrack_BSIMusicTrack_Create

// @f4 0x1404b8d80  bssystem/bstcreatefactory.h:111
#pragma push_macro("BSIMusicTrack_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSIMusicTrack_DESTRUCTOR_DECLARED
#define BSIMusicTrack_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_BGSMusicSilenceTrack_BSIMusicTrack_Destroy(void*, BSIMusicTrack* product)
{
    delete product;
}
#pragma pop_macro("BSIMusicTrack_DESTRUCTOR_DECLARED")

// @f4 0x1404b8da0  shared/tesforms/gameplay/BGSMusicSilenceTrack.h:69
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    float unk18;
};

float BGSMusicSilenceTrack_GetDurationImpl(C* self)
{
    return self->unk18;
}

// @f4 0x1404b8db0  shared/tesforms/gameplay/BGSMusicSilenceTrack.h:66
extern int uiSilenceClassKey;
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);

int BGSMusicSilenceTrack_GetType()
{
    if (uiSilenceClassKey == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&uiSilenceClassKey, "BGSMusicSilenceTrack", BSCRC32::FORCE_CASE_NONE, 0);
    }
    return uiSilenceClassKey;
}

// @f4 0x1429d00d0  shared/tesforms/gameplay/BGSMusicSilenceTrack.cpp:28
namespace ns_init_registerBGSMusicSilenceTrack {
extern uint32_t uiSilenceClassKey;
extern void* registerBGSMusicSilenceTrack;
extern char AutoRegisterFactory_vftable_BGSMusicSilenceTrack;
extern char AutoRegisterCreator_vftable_BGSMusicSilenceTrack;
extern char atexit_registerBGSMusicSilenceTrack;

struct Registry {
    uint8_t pad_00[0xd8];
    void* table;
};

void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* id, const char* name, int flag_a, int flag_b);
void* BSTSingletonImplicit_QInstance_BSIMusicTrack();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flag);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_BSIMusicTrack_BGSMusicPaletteTrack(Registry* registry, void* table, uint32_t key, uint32_t* id, void** factory, void* result);
void BSTScatterTableBase_Rehash_BSIMusicTrack(Registry* registry);
int atexit_atonexit(void* function);

// Registers a creator with the factory manager during static initialisation.
int init_registerBGSMusicSilenceTrack() {
    if (uiSilenceClassKey == 0) {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&uiSilenceClassKey, "BGSMusicSilenceTrack", BSCRC32::FORCE_CASE_NONE, 0);
    }
    {
        uint8_t result;
        uint32_t id = uiSilenceClassKey;
        registerBGSMusicSilenceTrack = &AutoRegisterFactory_vftable_BGSMusicSilenceTrack;
        void* factory = &registerBGSMusicSilenceTrack;
        Registry* registry = reinterpret_cast<Registry*>(static_cast<char*>(BSTSingletonImplicit_QInstance_BSIMusicTrack()) + 8);
        uint32_t key;
        BSCRC32_GenerateCRC_2(&key, id, 0);
        uint32_t hash = key;
        while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_BSIMusicTrack_BGSMusicPaletteTrack(registry, registry->table, hash, &id, &factory, &result)) {
            BSTScatterTableBase_Rehash_BSIMusicTrack(registry);
        }
    }
    registerBGSMusicSilenceTrack = &AutoRegisterCreator_vftable_BGSMusicSilenceTrack;
    return atexit_atonexit(&atexit_registerBGSMusicSilenceTrack);
}
}   // namespace ns_init_registerBGSMusicSilenceTrack

// @f4 0x142b6bc70
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_BSIMusicTrack_vftable;
extern void* registerBGSMusicSilenceTrack;

void atexit_registerBGSMusicSilenceTrack()
{
    registerBGSMusicSilenceTrack = &IBSTCreator_BSIMusicTrack_vftable;
}
