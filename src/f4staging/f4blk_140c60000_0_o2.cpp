// src/f4staging/f4blk_140c60000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSoundHandle.h"
#include "MemoryManager.h"
#include <stdint.h>
#include "NiPoint3.h"

// @f4 0x140c600b0
namespace f4m_140c600b0 {
// The effect context getter.  src: traced callee
extern "C" void* FUN_140d064c0(void* p);

// The effect reset.  src: traced callee
extern "C" void FUN_140c4fa80(void* self, void* a2);

// The context's virtual table; slot 232 is the apply.  src: reasoned name
struct VTable {
    void* m_pad000[0xe8];
    void (*m_pMethod232)(void* self, bool a2, float a3);   // +0x740
};

// The context.  src: reasoned name
struct Result {
    VTable* m_pVTable;   // +0x00
};

// Resets the effect and applies the context.  src: reasoned name
void FUN_140c600b0(void* self, void* a2)
{
    Result* r = (Result*)FUN_140d064c0((char*)a2 + 0x28);
    FUN_140c4fa80(self, a2);
    r->m_pVTable->m_pMethod232(r, true, 0.0f);
}
}   // namespace f4m_140c600b0

// @f4 0x140c60110
namespace f4m_140c60110 {
void FUN_140c8aee0();

void FUN_140c60110(void)
{
    FUN_140c8aee0();
    return;
}
}   // namespace f4m_140c60110

// @f4 0x140c60120
namespace f4m_140c60120 {
class ActorValueInfo;

template <class T> class BSTSingletonImplicit {
public:
    static T& QInstance();
};

class ActorValue : public BSTSingletonImplicit<ActorValue> {
public:
    char precedingValues[0x108];
    const ActorValueInfo* invisibility;  // src: STRING "Invisibility"
};

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& value) const;
};

class Actor {
public:
    void SetAlpha(float alpha)
    {
        typedef void (*SetAlphaFn)(Actor*, float);
        reinterpret_cast<SetAlphaFn>(vtable[0x7e0 / sizeof(void*)])(this, alpha);
    }

    void SetRefraction(bool enabled, float amount)
    {
        typedef void (*SetRefractionFn)(Actor*, bool, float);
        reinterpret_cast<SetRefractionFn>(vtable[0x740 / sizeof(void*)])(this, enabled, amount);
    }

    const ActorValueOwner& GetActorValueOwner() const { return actorValues; }

private:
    const void* const* vtable;
    char beforeActorValues[0x58 - sizeof(void*)];
    ActorValueOwner actorValues;
};

class MagicTarget {
public:
    Actor* GetTargetAsActor();
};

class ActiveEffect {
protected:
    virtual void Start();

    char beforeTarget[0x58 - sizeof(void*)];
    MagicTarget* target;
};

class ValueModifierEffect : public ActiveEffect {
protected:
    virtual void Start();
};

class InvisibilityEffect : public ValueModifierEffect {
protected:
    virtual void Start();
};

namespace MagicSystem {
float GetInvisibilityMaxRefraction();
float GetInvisibilityMinRefraction();
}

// src: PC_PDB_2019 0x140c60120
void InvisibilityEffect::Start()
{
    Actor* actor = target ? target->GetTargetAsActor() : 0;
    ValueModifierEffect::Start();
    if (actor) {
        actor->SetAlpha(1.0f);
        const ActorValueInfo& invisibilityValue = *ActorValue::QInstance().invisibility;
        const float value = actor->GetActorValueOwner().GetActorValue(invisibilityValue) * 0.01f;
        float invisibility = 0.0f;
        if (value >= 0.0f) {
            invisibility = value;
            if (invisibility > 1.0f)
                invisibility = 1.0f;
        }
        const float maximum = MagicSystem::GetInvisibilityMaxRefraction();
        const float minimum = MagicSystem::GetInvisibilityMinRefraction();
        actor->SetRefraction(true, minimum + (maximum - minimum) * (1.0f - invisibility));
    }
}
}   // namespace f4m_140c60120

// @f4 0x140c60330
namespace f4m_140c60330 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd8;

void FUN_140006840(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_140c60330(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_140006840((char*)DAT_1438ccfd8 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_140c60330

// @f4 0x140c603b0
namespace f4m_140c603b0 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c603b0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c603b0

// @f4 0x140c60440
namespace f4m_140c60440 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140c60440(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140c60440

// @f4 0x140c60460
namespace f4m_140c60460 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void FUN_140004050(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool FUN_140c60460(EventSink* sink)
{
    FUN_140004050(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140c60460

// @f4 0x140c604b0
namespace f4m_140c604b0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140c604b0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140c604b0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140c604b0* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry140c604b0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140c604b0(void* context, Entry140c604b0** item)
{
    EntryManager140c604b0* manager = DAT_1438ccfd0;
    Entry140c604b0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140c604b0

// @f4 0x140c60500
namespace f4m_140c60500 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c60500(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140c60500

// @f4 0x140c60570
namespace f4m_140c60570 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class InvisibilityEffect;

void FUN_140c4e550(InvisibilityEffect* object);  // InvisibilityEffect's destructor

// src: RTTI (slot 0 of InvisibilityEffect's vtable, .?AVInvisibilityEffect@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(InvisibilityEffect* object, unsigned int flags)
{
    FUN_140c4e550(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c60570

// @f4 0x140c60640
namespace f4m_140c60640 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c60640(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c60640

// @f4 0x140c60690
namespace f4m_140c60690 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c60690(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140c60690

// @f4 0x140c606e0
namespace f4m_140c606e0 {
struct Object;

struct SoundHandle
{
    uint32_t low; // +0x0
    uint32_t high; // +0x4
};

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0xa0];
    void* __restrict ma8; // +0xa8
    unsigned int mb0; // +0xb0
    uint8_t padb4[4u];
    void* __restrict mb8; // +0xb8
    uint8_t mc0; // +0xc0
    uint8_t padc1[0x7u];
    void* mc8; // +0xc8
    uint32_t md0; // +0xd0
    uint32_t md4; // +0xd4
    uint8_t md8; // +0xd8
    uint8_t padd9[0x3u];
    SoundHandle mdc; // +0xdc
};

extern uint8_t DAT_142d2faf8[];
extern char DAT_142d2fc10[];
extern unsigned char DAT_142d2fc28[];
extern uint32_t DAT_142d2fc78[];
extern SoundHandle DAT_143841aa8;
void FUN_140c8a820(void*) throw();
void* FUN_140c606e0(Object* apArg1)
{
    FUN_140c8a820(apArg1);
    apArg1->mb0 = 0xffffffff;
    (&apArg1->m0)[0] = DAT_142d2faf8;
    (&apArg1->mc0)[0] = 1;
    (&apArg1->ma8)[0] = DAT_142d2fc10;
    (&apArg1->mb8)[0] = DAT_142d2fc28;
    apArg1->mc8 = DAT_142d2fc78;
    apArg1->md0 = 0;
    apArg1->md4 = 0;
    apArg1->md8 = 0;
    apArg1->mdc = DAT_143841aa8;
    return apArg1;
}
}   // namespace f4m_140c606e0

// @f4 0x140c60760
namespace f4m_140c60760 {
// The engine's heap.  src: reasoned name
struct MemoryManager {
    char unknown000[1];
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state) throw();
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned) throw();

// The thread's current allocation context id.  src: reasoned name
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Switches the thread's allocation context for a scope.  src: reasoned name
struct AllocationContextScope {
    uint32_t saved;

    AllocationContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~AllocationContextScope() { DAT_146a8c9c0 = saved; }
};

// src: reasoned name
struct Owner;
// src: reasoned name
struct Source;
// src: reasoned name
struct Settings;
// The created object (0xe8 bytes).  src: reasoned name
struct Created;

Created* FUN_140c606e0(void* memory, Owner* owner, Source* source, Settings* settings) throw();

// Creates the object in allocation context 0x5c.
Created* FUN_140c60760(Owner* owner, Source* source, Settings* settings)
{
    AllocationContextScope scope(0x5c);
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0xe8, 0, false);
    return memory ? FUN_140c606e0(memory, owner, source, settings) : 0;
}
}   // namespace f4m_140c60760

// @f4 0x140c60820
namespace f4m_140c60820 {
extern "C" void FUN_140c4fa00(void* self);
extern "C" void* FUN_140c6cc60(void* self);
extern "C" void FUN_140aa5400(void* self, void* ptr);
extern "C" void* DAT_1459d6fd0;
extern "C" void* DAT_1458d0898;

struct Cls_140c60820 {
    uint8_t unk00[0x58];
    void* ptr58;
    uint8_t unk60[0x68];
    uint8_t unkC8;
};

extern "C" void FUN_140c60820(Cls_140c60820* self)
{
    FUN_140c4fa00(self);
    void* p = self->ptr58;
    if (p != nullptr) {
        void* r = FUN_140c6cc60(p);
        if (r != nullptr && r == DAT_1459d6fd0) {
            FUN_140aa5400(static_cast<uint8_t*>(DAT_1458d0898) + 0x70, &self->unkC8);
        }
    }
}
}   // namespace f4m_140c60820

// @f4 0x140c60880
namespace f4m_140c60880 {
void FUN_140c4fa80(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_140c60880(char* arg0)
{
    FUN_140c4fa80(arg0);
    char* value2 = *reinterpret_cast<char**>(arg0);
    (*reinterpret_cast<void (***)(char*)>(arg0))[23](arg0);
}
}   // namespace f4m_140c60880

// @f4 0x140c608b0
namespace f4m_140c608b0 {
uint64_t FUN_140c60d10(uint64_t);

uint32_t FUN_140c608b0(uint64_t arg1, uint64_t arg2)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg2 + 0x8);
    if (value1 == 0) {
        return 0;
    }
    const uint8_t value2 = *reinterpret_cast<const uint8_t*>(arg1 + 0x10);
    if (value2 == 0) {
        return 0;
    }
    FUN_140c60d10((arg1 + 0xffffffffffffff38ULL));
    return 0;
}
}   // namespace f4m_140c608b0

// @f4 0x140c60d10
namespace f4m_140c60d10 {
class BSFixedString {
public:
    const char* data;
    BSFixedString() throw();
    ~BSFixedString() throw();
};
class BGSAction;
class TESObjectREFR;

class ActionInput {
public:
    enum ACTIONPRIORITY { Normal = 2 };
    struct Data {
        union {
            float f;
            unsigned u;
        };
        Data(float value) : f(value) {}
    };

protected:
    ActionInput(ACTIONPRIORITY, TESObjectREFR*, BGSAction*, TESObjectREFR*, Data) throw();

public:
    virtual ~ActionInput() throw();
    virtual void* GetSourceContext() const;
    virtual void* GetTargetContext() const;
    virtual void* GetSourceObject() const;
    TESObjectREFR* spRef;
    TESObjectREFR* spTargetRef;
    BGSAction* pAction;
    unsigned ePriority;
    Data ActionData;
};
class TESIdleForm;
class ActionOutput {
public:
    BSFixedString AnimEvent, TargetAnimEvent;
    unsigned iResult;
    TESIdleForm* pSequence;
    const TESIdleForm* pAnimObjIdle;
    unsigned uiSequenceIndex;
    ActionOutput() throw() : iResult(0), pSequence(0), pAnimObjIdle(0), uiSequenceIndex(0) {}
};
class BGSActionData : public ActionInput, public ActionOutput {
public:
    virtual ~BGSActionData() throw() {}
    virtual BGSActionData* CreateCopy() const;
    virtual bool DoIt() throw();
    unsigned uiFlags;
    BGSActionData(ACTIONPRIORITY priority, TESObjectREFR* source, BGSAction* action, TESObjectREFR* target, Data data) throw()
        : ActionInput(priority, source, action, target, data), uiFlags(0) {}
};
class TESActionData : public BGSActionData {
public:
    virtual void* GetSourceContext() const;
    virtual void* GetTargetContext() const;
    virtual void* GetSourceObject() const;
    virtual BGSActionData* CreateCopy() const;
    virtual bool DoIt() throw();
    TESActionData(ACTIONPRIORITY priority, TESObjectREFR* source, BGSAction* action, TESObjectREFR* target, Data data) throw()
        : BGSActionData(priority, source, action, target, data) {}
};

class TESObjectREFR {
public:
    virtual ~TESObjectREFR();
};
class bhkCharacterController;
class Actor : public TESObjectREFR {
public:
    bhkCharacterController* GetCharController() const throw();
};

class hknpCharacterState {
public:
    enum hknpCharacterStateType { kStateOnGround, kStateJetpack = 6 };
};
class hknpCharacterContext {
public:
    hknpCharacterState::hknpCharacterStateType getState() const throw();
    char data[0x60];
};
class bhkCharacterController {
public:
    void GetPosition(NiPoint3& arPos) const throw();
    char pad000[0x2a0];
    hknpCharacterContext Context;
    unsigned iFlags;
    hknpCharacterState::hknpCharacterStateType eWantState;
    float fVelocityTime, fRotMod, fRotModTime, fCalculatePitchTimer, fAcrobatics, fCenter, fWaterHeight, fJumpHeight;
    float fFallStartHeight;
    float fFallTime;
};

namespace JetpackUtils {
BGSAction* GetActionPostJetpack() throw();
}

extern bool FUN_141ac8110(BSSoundHandle* self) throw();  // BSSoundHandle::Stop (not in the symbol map)
extern BSSoundHandle DAT_143841aa8;

class ValueModifierEffect {
public:
    char pad000[0xa8];

protected:
    Actor* GetTarget() throw();
};
class BSInputEventSingleUser {
public:
    char pad[0x20];
};
class MenuModeChangeEvent;
template <class T>
class BSTEventSink {
public:
    void* vtbl;
};

class JetpackEffect : public ValueModifierEffect, public BSInputEventSingleUser, public BSTEventSink<MenuModeChangeEvent> {
public:
    float fVelocityModAccumulated;
    float fJetpackActiveTime;
    bool bJetpackThrustActive;
    BSSoundHandle JetpackThrustSound;

    void JetpackStop();
};

// src: PC_PDB_2019 0x140c60d10
void JetpackEffect::JetpackStop()
{
    Actor* pTarget = GetTarget();
    if (pTarget) {
        bhkCharacterController* pController = pTarget->GetCharController();
        if (pController) {
            if (pController->Context.getState() == hknpCharacterState::kStateJetpack) {
                NiPoint3 vpos;
                pController->GetPosition(vpos);
                pController->eWantState = hknpCharacterState::hknpCharacterStateType(2);
                pController->fFallStartHeight = vpos.z;
                BGSAction* pAction = JetpackUtils::GetActionPostJetpack();
                TESActionData actionData(ActionInput::Normal, pTarget, pAction, 0, ActionInput::Data(0));
                actionData.DoIt();
                pController->fFallTime = -(fVelocityModAccumulated * 0.00145574531f);
            }
            FUN_141ac8110(&JetpackThrustSound);
            JetpackThrustSound = DAT_143841aa8;
            bJetpackThrustActive = false;
            pController->iFlags &= ~0x8000u;
        }
    }
}
}   // namespace f4m_140c60d10

// @f4 0x140c60f80
namespace f4m_140c60f80 {
extern "C" void FUN_140c8ade0(void* self);
extern "C" void* FUN_140c6cc60(void* self);
extern "C" void FUN_140aa5400(void* self, void* ptr);
extern "C" void FUN_141b2d3a0(void* self, void* ptr);
extern "C" void* DAT_1459d6fd0;
extern "C" void* DAT_1458d0898;
extern "C" void* DAT_145a5fa60;

struct Cls_140c60f80 {
    uint8_t unk00[0x58];
    void* ptr58;
    uint8_t unk60[0x48];
    uint8_t unkA8[0x20];
    uint8_t unkC8[0x8];
};

extern "C" void FUN_140c60f80(Cls_140c60f80* self)
{
    FUN_140c8ade0(self);
    void* p = self->ptr58;
    if (p != nullptr) {
        void* r = FUN_140c6cc60(p);
        if (r != nullptr && r == DAT_1459d6fd0) {
            FUN_140aa5400(static_cast<uint8_t*>(DAT_1458d0898) + 0x70, self->unkC8);
        }
    }
    FUN_141b2d3a0(DAT_145a5fa60, self->unkA8);
}
}   // namespace f4m_140c60f80

// @f4 0x140c60fe0
namespace f4m_140c60fe0 {
class MagicTarget;
class JetpackActor;
extern JetpackActor* DAT_1459d6fd0;   // the player actor
extern uint8_t* DAT_1458d0898;        // the object whose +0x70 member is updated

// src: RTTI (.?AVJetpackEffect@@, an ActiveEffect); fields from this function
struct JetpackEffectView {
    uint8_t unk00[0x58];
    MagicTarget* target;     // 58
    uint8_t unk60[0x68];
    uint8_t unkC8[0x10];     // C8
    bool unkD8;              // D8
};

void FUN_140c8b0d0(JetpackEffectView* effect);                  // the base effect's step
JetpackActor* FUN_140c6cc60(MagicTarget* target);              // the target's actor
void FUN_140c60d10(JetpackEffectView* effect);                  // the step when +0xD8 is set
void FUN_140aa6be0(void* member, void* value);                  // updates the member with the effect's value

// src: RTTI (slot 23 of JetpackEffect's vtable); the function's name is not known. Runs the base step; for a target
// actor, runs FUN_140c60d10 when +0xD8 is set and, for the player, updates DAT_1458d0898's +0x70 member with +0xC8.
void FUN_140c60fe0(JetpackEffectView* effect)
{
    FUN_140c8b0d0(effect);
    if (effect->target) {
        JetpackActor* actor = FUN_140c6cc60(effect->target);
        if (actor) {
            if (effect->unkD8) {
                FUN_140c60d10(effect);
            }
            if (actor == DAT_1459d6fd0) {
                FUN_140aa6be0(DAT_1458d0898 + 0x70, effect->unkC8);
            }
        }
    }
}
}   // namespace f4m_140c60fe0
