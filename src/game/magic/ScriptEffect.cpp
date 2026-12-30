// Functions of game/magic/ScriptEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "TESForm.h"
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include "shared/BGSSaveLoadBuffer.h"
#include "shared/HandleManager.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "BSPointerHandle.h"
#include "fields/ScriptEffect.h"
#include "types/BGSLoadFormBuffer.h"
#include "types/Script.h"
#include "MagicTarget.h"
#include "enums/EffectArchetypes.h"

// @f4 0x140c7eaf0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_ScriptEffect_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool ScriptEffect_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_ScriptEffect_lambda_3917b636_operator_call

// @f4 0x140c7eb40  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ScriptEffect_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ScriptEffect_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_ScriptEffect_lambda_4b841932_operator_call

// @f4 0x140c7eb90  game/magic/ScriptEffect.cpp:44
namespace ns_ScriptEffect_ctor {
class Actor;
class EffectItem;
class MagicItem;
class ScriptEffect;
extern "C" void ActiveEffect_ctor(void* self);
extern "C" void* EffectItem_GetScript(void* self);
extern "C" void* ScriptEffect_vftable;

extern "C" void* ScriptEffect_ctor(ScriptEffect* self, Actor* apCaster, MagicItem* apSpell, EffectItem* apEffect)
{
    ActiveEffect_ctor(self);
    *(void**)self = &ScriptEffect_vftable;
    void* result = EffectItem_GetScript(apEffect);
    *(void* *)&((fields::ScriptEffect *)self)->pScript = result;
    *(void* *)&((fields::ScriptEffect *)self)->pEffectLocals = nullptr;
    return self;
}
}   // namespace ns_ScriptEffect_ctor

// @f4 0x140c7ebe0  game/magic/ScriptEffect.cpp:51
namespace ns_ScriptEffect_dtor {
extern void* ScriptEffect_vftable[];
void ActiveEffect_ClearTarget(void* apThis);
void ActiveEffect_dtor(void* apThis);

void ScriptEffect_dtor(void** apThis)
{
	*apThis = ScriptEffect_vftable;
	ActiveEffect_ClearTarget(apThis);
	ActiveEffect_dtor(apThis);
}
}   // namespace ns_ScriptEffect_dtor

// @f4 0x140c7ec10  game/magic/ScriptEffect.cpp:57
namespace ns_ScriptEffect_ClearTargetImpl {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

void ScriptLocals_dtor(char*);
void ActiveEffect_ClearTargetImpl(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void ScriptEffect_ClearTargetImpl(char* self)
{
    char* value1 = *reinterpret_cast<char**>((self + 0xA0));
    if (value1 != 0) {
        ScriptLocals_dtor(value1);
        int value3 = MemoryManager_Instance_uiinitFence;
        if (value3 != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(value1, false);
    }
    ActiveEffect_ClearTargetImpl(self);
}
}   // namespace ns_ScriptEffect_ClearTargetImpl

// @f4 0x140c7ed60  game/magic/ScriptEffect.cpp:79
namespace ns_ScriptEffect_Start {
extern "C" void* Script_CloneLocals(void* self);
extern "C" void Script_RunScriptEffectStart(void* a, void* b, void* c);

class ScriptLocals;
struct ScriptEffect {
    uint8_t unk00[0x58];
    MagicTarget* pTarget;
    uint8_t unk60[0x38];
    Script* pScript;
    void* pEffectLocals;
};

extern "C" void ScriptEffect_Start(ScriptEffect* self)
{
    void* p98 = self->pScript;
    if (p98 == nullptr) {
        return;
    }
    if (self->pTarget == nullptr) {
        return;
    }
    void* r = Script_CloneLocals(p98);
    void* p58 = self->pTarget;
    self->pEffectLocals = r;
    typedef void* (*Fn)(void*);
    void* v = reinterpret_cast<MagicTarget*>(p58)->GetTargetStatsObject();
    Script_RunScriptEffectStart(self->pScript, v, r);
}
}   // namespace ns_ScriptEffect_Start

// @f4 0x140c7edc0  game/magic/ScriptEffect.cpp:89
namespace ns_ScriptEffect_Finish {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

void Script_RunScriptEffectFinish(char*, char*, char*);
void ScriptLocals_dtor(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void ScriptEffect_Finish(char* self)
{
    char* value1 = *reinterpret_cast<char**>((self + 0x98));
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>((self + 0x58));
        if (value2 != 0) {
            char* value3 = *reinterpret_cast<char**>(value2);
            char* value4 = *reinterpret_cast<char**>((self + 0xA0));
            char* result5 = (*reinterpret_cast<char* (***)(char*)>(value2))[2](value2);
            char* value6 = *reinterpret_cast<char**>((self + 0x98));
            Script_RunScriptEffectFinish(value6, result5, value4);
        }
    }
    char* value8 = *reinterpret_cast<char**>((self + 0xA0));
    if (value8 != 0) {
        ScriptLocals_dtor(value8);
        int value10 = MemoryManager_Instance_uiinitFence;
        if (value10 != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(value8, false);
        *reinterpret_cast<char**>((self + 0xA0)) = 0;
    }
}
}   // namespace ns_ScriptEffect_Finish

// @f4 0x140c7ee60  game/magic/ScriptEffect.cpp:106
namespace ns_ScriptEffect_Update {
struct ScriptEffect;
class MagicTarget;

struct ScriptEffect
{
	char pad00[0x58];
	MagicTarget* pTarget;
	char pad60[0x38];
	unsigned __int64 pScript;
	unsigned __int64 pEffectLocals;
};

class MagicTarget
{

public:
	virtual void V0();
	virtual void AddTarget();
	virtual unsigned __int64 GetTargetStatsObject();
};

void Script_RunScriptEffectUpdate(unsigned __int64, unsigned __int64, unsigned __int64, float);

void ScriptEffect_Update(ScriptEffect* apThis, float afSecondsElapsed)
{
	if (apThis->pScript)
	{
	MagicTarget* p582 = apThis->pTarget;
	if (p582)
	{
	unsigned __int64 r0 = p582->GetTargetStatsObject();
	Script_RunScriptEffectUpdate(apThis->pScript, r0, apThis->pEffectLocals, afSecondsElapsed);
	}
	}
}
}   // namespace ns_ScriptEffect_Update

// @f4 0x140c7eec0  game/magic/ScriptEffect.cpp:116
namespace ns_ScriptEffect_SaveGame {
// src: PC_PDB_2019 0x140c7eec0 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method and parameter names, bases, slots, layouts, the save helpers' layering)


// src: PDB 1.10.155 (members, the virtual destructor, SaveDataEndian, ExpandBuffer, the SaveData overload used here
// and SaveSimpleData, with their parameters); SaveData writes a value of its own size directly and hands any other
// size to SaveDataEndian, and SaveSimpleData grows the buffer when needed, as the game's own copies of them do
// (SaveData for bool 0x140006c00, SaveSimpleData<bool> 0x140002410)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiElementSize,
                        unsigned int aiUnusuedMetaDataArg);

    void SaveData(const bool* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(bool))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(bool), aiUnusuedMetaDataArg);
    }

    template <class T>
    void SaveSimpleData(T aData)
    {
        unsigned int newPosition = iBufferPosition + sizeof(T);
        if (newPosition > iBufferSize)
            ExpandBuffer(newPosition);
        *(Buffer.pBuffer + iBufferPosition) = aData;
        iBufferPosition = newPosition;
    }

protected:
    void ExpandBuffer(unsigned int);

    BGSSaveLoadBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

// src: PDB 1.10.155 (base)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
};

// src: PDB 1.10.155 (SaveGame)
class ScriptLocals
{
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
};


// src: PDB 1.10.155 (the virtual destructor, slots 1 to 10, SaveGame and LoadGame in slots 11 and 12; the size, 0x98)
class ActiveEffect
{
public:
    virtual ~ActiveEffect();
    virtual void unknownVirtual008();
    virtual void OnAdd();
    virtual void OnRemove();
    virtual void GetVisualsTarget();
    virtual void Update();
    virtual void EvaluateConditions();
    virtual void EvaluateActiveStatus();
    virtual void IsCausingHealthDamage();
    virtual void IsCausingRadDamage();
    virtual void SetLocation();
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

private:
    uint8_t unknown008[0x90];
};

// src: PDB 1.10.155 (base, members, SaveGame; the size, 0xA8)
class ScriptEffect : public ActiveEffect
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;

private:
    Script* pScript;
    ScriptLocals* pEffectLocals;
};

// Saves the active effect, then whether the effect has script locals, and the locals when it has them. The metadata
// argument is unused by this write and the game's code shows no value for it: written 0.
void ScriptEffect::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const
{
    ActiveEffect::SaveGame(apSaveGameBuffer);
    bool bhasLocals = pEffectLocals != 0;
    apSaveGameBuffer->SaveData(&bhasLocals, sizeof(bhasLocals), 0);
    if (bhasLocals)
        pEffectLocals->SaveGame(apSaveGameBuffer);
}
}   // namespace ns_ScriptEffect_SaveGame

// @f4 0x140c7ef50  game/magic/ScriptEffect.cpp:129
namespace ns_ScriptEffect_LoadGame {
extern "C" void ActiveEffect_LoadGame(void* self);
extern "C" void BGSLoadGameBuffer_LoadDataEndian(void* self, void* out, uint32_t a, uint32_t b);
extern "C" void* Script_CloneLocals(void* self);
extern "C" void ScriptLocals_LoadGame(void* self, void* arg);
extern "C" void ScriptLocals_ctor(void* self);
extern "C" void ScriptLocals_dtor(void* self);

class ScriptLocals;
struct ScriptEffect {
    uint8_t unk00[0x98];
    void* pScript;
    void* pEffectLocals;
};

extern "C" void ScriptEffect_LoadGame(ScriptEffect* self, BGSLoadFormBuffer* apLoadGameBuffer)
{
    ActiveEffect_LoadGame(self);
    uint8_t bhasLocals = 0;
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &bhasLocals, 1, 1);
    if (bhasLocals != 0) {
        if (self->pEffectLocals == nullptr) {
            self->pEffectLocals = Script_CloneLocals(self->pScript);
        }
        void* p = self->pEffectLocals;
        if (p != nullptr) {
            ScriptLocals_LoadGame(p, apLoadGameBuffer);
            return;
        }
        uint8_t tempLocals[0x30];
        ScriptLocals_ctor(tempLocals);
        ScriptLocals_LoadGame(tempLocals, apLoadGameBuffer);
        ScriptLocals_dtor(tempLocals);
    }
}
}   // namespace ns_ScriptEffect_LoadGame

// @f4 0x140c7f010  bsmain/BSQueuedResourceCollection.h:216
namespace ns_ScriptEffect_lambda_fcb2d004_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool ScriptEffect_lambda_fcb2d004_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_ScriptEffect_lambda_fcb2d004_operator_call

// @f4 0x140c7f090  bsmain/BSQueuedResourceCollection.h:216
namespace ns_ScriptEffect_lambda_37e0beb8_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool ScriptEffect_lambda_37e0beb8_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_ScriptEffect_lambda_37e0beb8_operator_call

// @f4 0x140c7f110  bsmain/BSQueuedResourceCollection.h:216
namespace ns_ScriptEffect_lambda_075645f5_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool ScriptEffect_lambda_075645f5_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_ScriptEffect_lambda_075645f5_operator_call

// @f4 0x140c7f1a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ScriptEffect_lambda_36ed6259_operator_call {
struct ResourceEntry
{
    const void* operations;
    uint32_t references;
    volatile uint32_t flags;
};
struct ResourceRegistry { void* entries; };
struct ResourceSystem
{
    uint8_t managerState[0x100];
    ResourceRegistry registry;
};
struct ResourceVisitor;
extern ResourceSystem* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(ResourceRegistry* registry, ResourceEntry* entry);

bool ScriptEffect_lambda_36ed6259_operator_call(ResourceVisitor*, ResourceEntry* const* aHandle)
{
    ResourceEntry* entry = *aHandle;
    ResourceSystem* system = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    const uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&system->registry, entry);
        static_cast<void>(entry->flags);
    }
    return true;
}
}   // namespace ns_ScriptEffect_lambda_36ed6259_operator_call

// @f4 0x140c7f1f0  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ScriptEffect_lambda_36ed6259_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}

// @f4 0x140c7f270  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ScriptEffect_lambda_e6b961f6_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool ScriptEffect_lambda_e6b961f6_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_ScriptEffect_lambda_e6b961f6_operator_call

// @f4 0x140c7f290  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ScriptEffect_lambda_e6b961f6_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool ScriptEffect_lambda_e6b961f6_helper_func_cdecl(EventSink* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_ScriptEffect_lambda_e6b961f6_helper_func_cdecl

// @f4 0x140c7f2c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ScriptEffect_lambda_7279a5ce_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ScriptEffect_lambda_7279a5ce_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_ScriptEffect_lambda_7279a5ce_operator_call

// @f4 0x140c7f310  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ScriptEffect_lambda_7279a5ce_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ScriptEffect_lambda_7279a5ce_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_ScriptEffect_lambda_7279a5ce_helper_func_cdecl

// @f4 0x140c7f370  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_Explosion {
class FindExplosionFunctor
{
public:
    uint32_t FindExplosionFunctor_operator_call(uint32_t* value);
};

class ValueArray
{
public:
    uint32_t BSTArray_ForEach_Explosion(FindExplosionFunctor* visitor);

    uint32_t* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ValueArray::BSTArray_ForEach_Explosion(FindExplosionFunctor* functor)
{
    uint32_t result = 1;
    uint32_t* begin = count == 0 ? 0 : data;
    uint32_t* end = count == 0 ? 0 : data + count;
    for (uint32_t* element = begin; element != end; ++element)
    {
        uint32_t value = *element;
        result = functor->FindExplosionFunctor_operator_call(&value);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_Explosion

// @f4 0x140c7f3f0  game/ai/combat/Explosion.h:243
namespace ns_Explosion_Manager_ForEach_FindExplosionFunctor {
// BSSpinLock::Lock  // src: PDB 1.10.155
extern void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArray<BSPointerHandle<Explosion>,BSTArrayHeapAllocator>::ForEach<FindExplosionFunctor>  // src: PDB 1.10.155
extern void BSTArray_ForEach_Explosion(void* listData, void* functor);

// Explosion::Manager  // src: PDB 1.10.155
struct Manager {
    uint32_t field_0;
    BSSpinLock ManagerLock;   // src: PDB 1.10.155
    uint8_t pad[4];
    uint8_t listData[1];      // src: PDB 1.10.155
    void ForEach(void* functor);
};

// Holds the manager's spin lock.
struct LockHolder {
    BSSpinLock* lock;
    LockHolder(Manager* manager) : lock(&manager->ManagerLock) {}
};

// Explosion::Manager::ForEach<FindExplosionFunctor>  // src: PDB 1.10.155
void Manager::ForEach(void* functor)
{
    LockHolder holder(this);
    BSSpinLock_Lock(holder.lock, nullptr);
    BSTArray_ForEach_Explosion(&listData, functor);
    if (holder.lock != nullptr) {
        holder.lock->Unlock();
    }
}
}   // namespace ns_Explosion_Manager_ForEach_FindExplosionFunctor

// @f4 0x140c7f470  bsmain/bspointerhandlesmartpointer.h:69
namespace ns_BSPointerHandleSmartPointer_ctor_Explosion {
extern "C" {
    void BSPointerHandleManagerInterface_Explosion_HandleManager_GetSmartPointer(void* param1, void* param2);
}

struct TargetObject {
    void* unk_field_0;
};

TargetObject* BSPointerHandleSmartPointer_ctor_Explosion(TargetObject* self, void* ahHandle) {
    self->unk_field_0 = nullptr;
    BSPointerHandleManagerInterface_Explosion_HandleManager_GetSmartPointer(ahHandle, self);
    return self;
}
}   // namespace ns_BSPointerHandleSmartPointer_ctor_Explosion

// @f4 0x140c7f4f0  game/magic/ScriptEffect.cpp:194
namespace ns_ScriptedRefEffect_ctor {
void ActiveEffect_ctor();
char* EffectItem_GetScript(char*);
extern char ScriptEffect_vftable[];
extern char ScriptedRefEffect_vftable[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* ScriptedRefEffect_ctor(char* self, char* apCaster, char* apSpell, char* apEffect)
{
    ActiveEffect_ctor();
    *reinterpret_cast<char**>(self) = ScriptEffect_vftable;
    char* result2 = EffectItem_GetScript(apEffect);
    *reinterpret_cast<char**>((self + 0x98)) = result2;
    *reinterpret_cast<char**>((self + 0xA0)) = 0;
    *reinterpret_cast<char**>(self) = ScriptedRefEffect_vftable;
    return self;
}
}   // namespace ns_ScriptedRefEffect_ctor

// @f4 0x140c7f5d0
namespace ns_FindExplosionFunctor_dtor {
class NiRefObject
{
public:
    virtual void unknown000();
    virtual void DeleteThis();

    long m_uiRefCount;
};

struct CountedHolder
{
    uint8_t unknown000[0x20];
    NiRefObject counted;
};

struct FindExplosionFunctor
{
    uint8_t unknown000[8];
    CountedHolder* spOwner;
    CountedHolder* spFoundExplosion;
};

static inline void DecRefCount(NiRefObject* counted)
{
    if ((_InterlockedDecrement(&counted->m_uiRefCount) & 0x3ff) == 0)
        counted->DeleteThis();
}

void FindExplosionFunctor_dtor(FindExplosionFunctor* object)
{
    CountedHolder* first = object->spFoundExplosion;
    if (first != NULL)
        DecRefCount(&first->counted);
    CountedHolder* second = object->spOwner;
    if (second != NULL)
        DecRefCount(&second->counted);
}
}   // namespace ns_FindExplosionFunctor_dtor

// @f4 0x140c7f630
namespace ns_ScriptedRefEffect_dtor {
extern void* ScriptEffect_vftable[];
void ActiveEffect_ClearTarget(void* apThis);
void ActiveEffect_dtor(void* apThis);

void ScriptedRefEffect_dtor(void** apThis)
{
	*apThis = ScriptEffect_vftable;
	ActiveEffect_ClearTarget(apThis);
	ActiveEffect_dtor(apThis);
}
}   // namespace ns_ScriptedRefEffect_dtor

// @f4 0x140c7f660  gamebryo/corelibs/nimain/nismartpointer.h:143
namespace ns_NiPointer_Explosion_operator_assign_ScriptEffect {
struct NiRefObject
{
    virtual void unknown000();
    virtual void DeleteThis();
    long m_uiRefCount;
};

struct RefObject
{
    uint8_t unknown000[0x20];
    NiRefObject counted;
};

struct RefPtr
{
    RefObject* object;
};

RefPtr& NiPointer_Explosion_operator_assign_ScriptEffect(RefPtr* self, RefPtr* arPtr)
{
    RefObject* next = arPtr->object;
    RefObject* previous = self->object;
    if (previous != next)
    {
        if (next != NULL)
            _InterlockedIncrement(&next->counted.m_uiRefCount);
        self->object = next;
        if (previous != NULL)
        {
            NiRefObject* oldCounted = &previous->counted;
            long newCount = _InterlockedDecrement(&oldCounted->m_uiRefCount);
            if ((newCount & 0x3ff) == 0)
                oldCounted->DeleteThis();
        }
    }
    return *self;
}
}   // namespace ns_NiPointer_Explosion_operator_assign_ScriptEffect

// @f4 0x140c7f6b0  gamebryo/corelibs/nimain/nismartpointer.h:155
namespace ns_NiPointer_Explosion_operator_assign_ScriptEffect_2 {
struct FirstBase {
    virtual void unk00();

    char unk08[0x18];
};

// Reference-counted base; the count keeps its own 10-bit field, so dropping to zero is a masked test.
struct NiRefObject {
    virtual void unk00();
    virtual void release();

    long volatile refCount;    // 0x08

    void ReleaseReference()
    {
        if ((_InterlockedDecrement(&this->refCount) & 0x3ff) != 0)
            return;
        release();
    }
};

struct RefObject : FirstBase, NiRefObject {
};

struct PtrHolder {
    RefObject* ptr;

    PtrHolder* NiPointer_Explosion_operator_assign_ScriptEffect_2(RefObject* rhs);
};

PtrHolder* PtrHolder::NiPointer_Explosion_operator_assign_ScriptEffect_2(RefObject* apObject)
{
    RefObject* prev = this->ptr;
    if (prev != apObject) {
        if (apObject != 0) {
            _InterlockedIncrement(&apObject->refCount);
        }
        this->ptr = apObject;
        if (prev != 0) {
            prev->ReleaseReference();
        }
    }
    return this;
}
}   // namespace ns_NiPointer_Explosion_operator_assign_ScriptEffect_2

// @f4 0x140c7f890
namespace ns_ScriptEffect_scalar_deleting_dtor {
void ActiveEffect_ClearTarget(void* object);
extern const void* const ScriptEffect_vftable[];
void ActiveEffect_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI ScriptEffect; REASONED destroys the object and conditionally releases its storage.
void* DeleteScriptEffect(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = ScriptEffect_vftable;
    ActiveEffect_ClearTarget(object);
    ActiveEffect_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ScriptEffect_scalar_deleting_dtor

// @f4 0x140c7f900
void ActiveEffect_ClearTarget(void* object);
extern const void* const ScriptEffect_vftable[];
void ActiveEffect_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI ScriptedRefEffect; REASONED destroys the object and conditionally releases its storage.
void* DeleteScriptedRefEffect(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = ScriptEffect_vftable;
    ActiveEffect_ClearTarget(object);
    ActiveEffect_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}

// @f4 0x140c7fbc0  bsmain/bspointerhandlemanager.h:460
namespace ns_BSPointerHandleManagerInterface_Explosion_HandleManager_GetSmartPointer {
// src: PC_PDB_2019 0x140c7fbc0
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

// Base of every object a pointer handle can hold: a vtable, then the reference count.  The low ten
// bits of the count hold the number of handle references, the owning handle's index sits above bit 11.
class BSHandleRefObject
{
public:
	virtual void Unk_00();
	virtual void DeleteThis() throw();

	void IncRef() { _InterlockedIncrement(&m_uiRefCount); }
	void DecRef() throw()
	{
		if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
			DeleteThis();
	}
	uint32_t GetHandleIndex() const { return static_cast<uint32_t>(m_uiRefCount) >> 11; }

	volatile long m_uiRefCount;	// 0x08
};


// A reference keeps its handle-counted part at 0x20.
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

template <class T>
class NiPointer
{
public:
	NiPointer() : m_pObject(0) {}
	~NiPointer()
	{
		if (m_pObject)
			m_pObject->DecRef();
	}

	NiPointer& operator=(T* apObject)
	{
		if (m_pObject != apObject)
		{
			if (apObject)
				apObject->IncRef();
			T* pOld = m_pObject;
			m_pObject = apObject;
			if (pOld)
				pOld->DecRef();
		}
		return *this;
	}

	// Takes apObject, reading the held object out first and releasing it last.
	void Set(T* apObject) throw()
	{
		T* pOld = m_pObject;
		if (pOld != apObject)
		{
			if (apObject)
				apObject->IncRef();
			m_pObject = apObject;
			if (pOld)
				pOld->DecRef();
		}
	}

	operator T*() const { return m_pObject; }

	T* m_pObject;	// 0x00
};

// A handle: 21 bits of slot index, 5 bits of age and a used flag.
template <int kBlockBits, int kHandleBits>
class BSUntypedPointerHandle
{
public:
	uint32_t uiHandle;	// 0x00
};


struct HandleEntry
{
	uint32_t uiHandle;		// 0x00
	uint32_t uiUnk04;		// 0x04
	BSHandleRefObject* pObject;	// 0x08, points 0x20 into the object
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class HandleManagerT>
class BSPointerHandleManagerInterface
{
public:
	typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > Handle;

	static bool GetSmartPointer(Handle& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Resolves aHandle into spSmartPointerOut and clears the handle if the slot no longer belongs to it.
template <>
bool BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(Handle& aHandle, NiPointer<TESObjectREFR>& spSmartPointerOut)
{
	uint32_t uiHandle = aHandle.uiHandle;
	if (uiHandle)
	{
		uint32_t uiIndex = uiHandle & 0x1fffff;
		uint32_t uiAge = uiHandle & 0x3e00000;
		HandleEntry* pEntry = &BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
		spSmartPointerOut.Set(pEntry->pObject ? static_cast<TESObjectREFR*>(pEntry->pObject) : 0);
		if ((pEntry->uiHandle & 0x4000000) == 0
			|| (pEntry->uiHandle & 0x3e00000) != uiAge
			|| static_cast<TESObjectREFR*>(spSmartPointerOut)->GetHandleIndex() != uiIndex)
		{
			aHandle.uiHandle = 0;
			spSmartPointerOut = 0;
		}
	}
	else
	{
		spSmartPointerOut = 0;
	}
	return spSmartPointerOut != 0;
}
}   // namespace ns_BSPointerHandleManagerInterface_Explosion_HandleManager_GetSmartPointer

// @f4 0x142a980c0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ScriptEffect {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ScriptEffect();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ScriptEffect() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ScriptEffect);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ScriptEffect

// @f4 0x142a980f0  bsmain/bspointerhandlemanager.h:614
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_ScriptEffect {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_ScriptEffect()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_ScriptEffect

// @f4 0x142a98100  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ScriptEffect {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ScriptEffect();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ScriptEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ScriptEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ScriptEffect

// @f4 0x142a98110  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ScriptEffect {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ScriptEffect();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ScriptEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ScriptEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ScriptEffect

// @f4 0x142a98120  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ScriptEffect {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ScriptEffect();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ScriptEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ScriptEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ScriptEffect

// @f4 0x142a98130  bscore/bscoremath.h:47
namespace ns_init_DEG_15_ScriptEffect {
extern float DEG_1_ScriptEffect;
extern float real_41700000;
extern float DEG_15_ScriptEffect;

void init_DEG_15_ScriptEffect()
{
	DEG_15_ScriptEffect = real_41700000 * DEG_1_ScriptEffect;
}
}   // namespace ns_init_DEG_15_ScriptEffect

// @f4 0x142a98150  bscore/bscoremath.h:44
namespace ns_init_DEG_1_ScriptEffect {
extern float DEG_TO_RAD_ScriptEffect;
extern float DEG_1_ScriptEffect;

void init_DEG_1_ScriptEffect()
{
    DEG_1_ScriptEffect = DEG_TO_RAD_ScriptEffect;
}
}   // namespace ns_init_DEG_1_ScriptEffect

// @f4 0x142a98170  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_ScriptEffect[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_ScriptEffect()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_ScriptEffect, 0);
}

// @f4 0x142a98180  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_ScriptEffect {
extern float fHk2BSScaleSC_ScriptEffect;
extern float fBS2HkScaleSC_ScriptEffect;

float init_bhkConvert_fBS2HkScaleSC_ScriptEffect()
{
    fBS2HkScaleSC_ScriptEffect = 1.0f / fHk2BSScaleSC_ScriptEffect;
    return 1.0f / fHk2BSScaleSC_ScriptEffect;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_ScriptEffect

// @f4 0x142a981a0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_ScriptEffect {
extern float DEG_15_ScriptEffect;
extern float fMaxAngleToConsiderForwardC_ScriptEffect;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_ScriptEffect()
{
    fMaxAngleToConsiderForwardC_ScriptEffect = DEG_15_ScriptEffect;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_ScriptEffect

// @f4 0x142a981c0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_ScriptEffect {
extern float DEG_1_ScriptEffect;
extern float fSmallAngleS_ScriptEffect;

void init_Movement_Constants_fSmallAngleS_ScriptEffect()
{
    fSmallAngleS_ScriptEffect = DEG_1_ScriptEffect;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_ScriptEffect

// @f4 0x142a981e0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_ScriptEffect {
extern float DEG_1_ScriptEffect;
extern float fSmallAngleSpeedS_ScriptEffect;

void init_Movement_Constants_fSmallAngleSpeedS_ScriptEffect()
{
    fSmallAngleSpeedS_ScriptEffect = DEG_1_ScriptEffect;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_ScriptEffect

// @f4 0x142a98200  game/magic/ScriptEffect.cpp:237
namespace ns_init_scriptRegistrar {
extern unsigned char scriptRegistrar[];

void ActiveEffectFactory_AutoAERegistrar_ctor(void*, uint32_t, void (*)(), int, int64_t);
void ScriptEffect_Instantiate();

void init_scriptRegistrar()
{
    ActiveEffectFactory_AutoAERegistrar_ctor(scriptRegistrar, EffectArchetypes::SCRIPT, ScriptEffect_Instantiate, 0, 0);
}
}   // namespace ns_init_scriptRegistrar

// @f4 0x142a98230  game/magic/ScriptEffect.cpp:236
namespace ns_init_spawnScriptedRegistar {
extern unsigned char spawnScriptedRegistar[];

void ActiveEffectFactory_AutoAERegistrar_ctor(void*, uint32_t, void (*)(), int, void (*)());
void ScriptedRefEffect_CheckTarget();
void ScriptedRefEffect_Instantiate();

void init_spawnScriptedRegistar()
{
    ActiveEffectFactory_AutoAERegistrar_ctor(spawnScriptedRegistar, EffectArchetypes::SPAWN_SCRIPTED_REF, ScriptedRefEffect_Instantiate, 0, ScriptedRefEffect_CheckTarget);
}
}   // namespace ns_init_spawnScriptedRegistar

// @f4 0x142a98260  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_ScriptEffect {
extern float fBS2HkScaleSC_ScriptEffect;
extern float vBS2HkScaleSC_ScriptEffect;
extern float vBS2HkScaleSC_m128_f32_1_ScriptEffect;
extern float vBS2HkScaleSC_m128_f32_2_ScriptEffect;

// Copies one float constant into three float globals.
void init_bhkConvert_vBS2HkScaleSC_ScriptEffect() {
    float value = fBS2HkScaleSC_ScriptEffect;
    vBS2HkScaleSC_ScriptEffect = value;
    vBS2HkScaleSC_m128_f32_1_ScriptEffect = value;
    vBS2HkScaleSC_m128_f32_2_ScriptEffect = value;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_ScriptEffect

// @f4 0x142a98290  bshavok/bhkconvert.h:55
extern float fHk2BSScaleSC_ScriptEffect;
extern float vHk2BSScaleSC_ScriptEffect;
extern float vHk2BSScaleSC_m128_f32_1_ScriptEffect;
extern float vHk2BSScaleSC_m128_f32_2_ScriptEffect;

void init_bhkConvert_vHk2BSScaleSC_ScriptEffect()
{
	vHk2BSScaleSC_ScriptEffect = fHk2BSScaleSC_ScriptEffect;
	vHk2BSScaleSC_m128_f32_1_ScriptEffect = fHk2BSScaleSC_ScriptEffect;
	vHk2BSScaleSC_m128_f32_2_ScriptEffect = fHk2BSScaleSC_ScriptEffect;
}

// @f4 0x142bd5e80
extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}

// @f4 0x142bd5ee0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ScriptEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ScriptEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ScriptEffect

// @f4 0x142bd5ef0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ScriptEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ScriptEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ScriptEffect

// @f4 0x142bd5f00
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ScriptEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ScriptEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ScriptEffect
