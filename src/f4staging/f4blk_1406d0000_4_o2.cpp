// src/f4staging/f4blk_1406d0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <atomic>
#include <intrin.h>
#include <stdint.h>

// @f4 0x1406d4220
namespace f4m_1406d4220 {
class BSFixedString {
public:
  const char *data;
};
extern void FUN_141b10830(unsigned int &aiCRC, unsigned __int64 auiData, unsigned int aInitialValue) throw();

class BGSPackageDataList;
class BGSProcessContext;
class AIProcess;

class IPackageData {
public:
  virtual ~IPackageData();
};
class BGSPackageDataBool : public IPackageData {
public:
  unsigned char bUnused : 1;
  bool bData : 1;
};

class RefrStub {
public:
  virtual void refr00();
  virtual void refr01();
  virtual void refr02();
  virtual void refr03();
  virtual void refr04();
  virtual void refr05();
  virtual void refr06();
  virtual void refr07();
  virtual void refr08();
  virtual void refr09();
  virtual void refr0a();
  virtual void refr0b();
  virtual void refr0c();
  virtual void refr0d();
  virtual void refr0e();
  virtual void refr0f();
  virtual void refr10();
  virtual void refr11();
  virtual void refr12();
  virtual void refr13();
  virtual void refr14();
  virtual void refr15();
  virtual void refr16();
  virtual void refr17();
  virtual void refr18();
  virtual void refr19();
  virtual void refr1a();
  virtual void refr1b();
  virtual void refr1c();
  virtual void refr1d();
  virtual void refr1e();
  virtual void refr1f();
  virtual void refr20();
  virtual void refr21();
  virtual void refr22();
  virtual void refr23();
  virtual void refr24();
  virtual void refr25();
  virtual void refr26();
  virtual void refr27();
  virtual void refr28();
  virtual void refr29();
  virtual void refr2a();
  virtual void refr2b();
  virtual void refr2c();
  virtual void refr2d();
  virtual void refr2e();
  virtual void refr2f();
  virtual void refr30();
  virtual void refr31();
  virtual void refr32();
  virtual void refr33();
  virtual void refr34();
  virtual void refr35();
  virtual void refr36();
  virtual void refr37();
  virtual void refr38();
  virtual void refr39();
  virtual void refr3a();
  virtual void refr3b();
  virtual void refr3c();
  virtual void refr3d();
  virtual void refr3e();
  virtual void refr3f();
  virtual void refr40();
  virtual void refr41();
  virtual void refr42();
  virtual void refr43();
  virtual void refr44();
  virtual void refr45();
  virtual void refr46();
  virtual void refr47();
  virtual void refr48();
  virtual void refr49();
  virtual void refr4a();
  virtual void refr4b();
  virtual void refr4c();
  virtual void refr4d();
  virtual void refr4e();
  virtual void refr4f();
  virtual void refr50();
  virtual void refr51();
  virtual void refr52();
  virtual void refr53();
  virtual void refr54();
  virtual void refr55();
  virtual void refr56();
  virtual void refr57();
  virtual void refr58();
  virtual void refr59();
  virtual void refr5a();
  virtual void refr5b();
  virtual void refr5c();
  virtual void refr5d();
  virtual void refr5e();
  virtual void refr5f();
  virtual void refr60();
  virtual void refr61();
  virtual void refr62();
  virtual void refr63();
  virtual void refr64();
  virtual void refr65();
  virtual void refr66();
  virtual void refr67();
  virtual void refr68();
  virtual void refr69();
  virtual void refr6a();
  virtual void refr6b();
  virtual void refr6c();
  virtual void refr6d();
  virtual void refr6e();
  virtual void refr6f();
  virtual void refr70();
  virtual void refr71();
  virtual void refr72();
  virtual void refr73();
  virtual void refr74();
  virtual void refr75();
  virtual void refr76();
  virtual void refr77();
  virtual void refr78();
  virtual void refr79();
  virtual void refr7a();
  virtual void refr7b();
  virtual void refr7c();
  virtual void refr7d();
  virtual void refr7e();
  virtual void refr7f();
  virtual void refr80();
  virtual void refr81();
  virtual void refr82();
  virtual void refr83();
  virtual void refr84();
  virtual void refr85();
  virtual void refr86();
  virtual void refr87();
  virtual void refr88();
  virtual void refr89();
  virtual void refr8a();
  virtual void refr8b();
  virtual void refr8c();
  virtual void refr8d();
  virtual void refr8e();
  virtual void refr8f();
  virtual void refr90();
  virtual void refr91();
  virtual void refr92();
  virtual void refr93();
  virtual void refr94();
  virtual void refr95();
  virtual void refr96();
  virtual void refr97();
  virtual void refr98();
  virtual void refr99();
  virtual void refr9a();
  virtual void refr9b();
  virtual void refr9c();
  virtual void refr9d();
  virtual void refr9e();
  virtual void refr9f();
  virtual void refra0();
  virtual void refra1();
  virtual void refra2();
  virtual void refra3();
  virtual void refra4();
  virtual void refra5();
  virtual void refra6();
  virtual void refra7();
  virtual void refra8();
  virtual void refra9();
  virtual void refraa();
  virtual void refrab();
  virtual void refrac();
  virtual void refrad();
  virtual void refrae();
  virtual void refraf();
  virtual void refrb0();
  virtual void refrb1();
  virtual void refrb2();
  virtual void refrb3();
  virtual void refrb4();
  virtual void refrb5();
  virtual void refrb6();
  virtual void refrb7();
  virtual void refrb8();
  virtual void refrb9();
  virtual void refrba();
  virtual void refrbb();
  virtual void refrbc();
  virtual void refrbd();
  virtual void refrbe();
  virtual void refrbf();
  virtual void refrc0();
  virtual void refrc1();
  virtual void refrc2();
  virtual void refrc3();
  virtual void refrc4();
  virtual void refrc5();
  virtual void refrc6();
  virtual void refrc7();
  virtual void refrc8();
  virtual void refrc9();
  virtual void refrca();
  virtual void refrcb();
  virtual void refrcc();
  virtual void refrcd();
  virtual void refrce();
  virtual void refrcf();
  virtual void refrd0();
  virtual void refrd1();
  virtual void refrd2();
  virtual void refrd3();
  virtual void refrd4();
  virtual void refrd5();
  virtual void refrd6();
  virtual void refrd7();
  virtual void refrd8();
  virtual void refrd9();
  virtual void refrda();
  virtual void refrdb();
  virtual void refrdc();
  virtual void refrdd();
  virtual void refrde();
  virtual void refrdf();
  virtual void refre0();
  virtual void refre1();
  virtual void refre2();
  virtual void refre3();
  virtual void refre4();
  virtual void refre5();
  virtual void refre6();
  virtual void refre7();
  virtual void refre8();
  virtual void refre9();
  virtual void refrea();
  virtual void refreb();
  virtual void refrec();
  virtual void refred();
  virtual void refree();
  virtual void refref();
  virtual void refrf0();
  virtual void refrf1();
  virtual void refrf2();
  virtual void refrf3();
  virtual void refrf4();
  virtual void refrf5();
  virtual void refrf6();
  virtual void refrf7();
  virtual void refrf8();
  virtual void InitiateGetUpPackage() throw();
  char refrData[0x120];
};
class ActorState {
public:
  virtual void state00();
  virtual void state01();
  virtual void state02();
  virtual void state03();
  virtual void state04();
  virtual void state05();
  virtual void state06();
  virtual void state07();
  virtual void state08();
  virtual void state09();
  virtual void state0a();
  virtual void state0b();
  virtual void state0c();
  virtual void state0d();
  virtual void state0e();
  virtual void state0f();
  virtual void state10();
  virtual void state11();
  virtual void state12();
  virtual void state13();
  virtual void state14();
  virtual void state15();
  virtual void state16();
  virtual void state17();
  virtual void state18();
  virtual void state19();
  virtual void state1a();
  virtual void state1b();
  virtual void state1c();
  virtual void state1d();
  virtual void state1e();
  virtual void state1f();
  virtual void state20();
  virtual void state21();
  virtual void state22();
  virtual void state23();
  virtual unsigned int DoGetSitSleepState() const throw();
  char stateData[8];
};
class Actor : public RefrStub, public ActorState {
public:
  bool IsInSittingSleepingState(bool abIncludeMount) throw();
  char actorData[0x1c8];
  AIProcess *currentProcess;
};

class IAIWorldLocation {
public:
  virtual void loc00();
  virtual void loc01();
  virtual void loc02();
  virtual bool IsAt(Actor *apActor) const throw();
  virtual void loc04();
  virtual void loc05();
  virtual void loc06();
  virtual void loc07();
  virtual void loc08();
  virtual void loc09();
  virtual void loc0a();
  virtual void loc0b();
  virtual void loc0c();
  virtual void loc0d();
  virtual void loc0e();
  virtual void loc0f();
  virtual void loc10();
  virtual void loc11();
  virtual void loc12();
  virtual bool IsValid() const throw();
};

class IProcedureTreeExecState {
public:
  virtual ~IProcedureTreeExecState();
};
class BGSProcedureTravelExecState : public IProcedureTreeExecState {
public:
  void Init(const IAIWorldLocation *apDestination) throw();
  void Process(BGSProcessContext &arContext, bool abRideHorse) throw();
};
class BGSProcedureFleeExecState : public IProcedureTreeExecState {
public:
  void ProcessHigh(BGSProcessContext &arContext, bool abRideHorse) throw();
  IAIWorldLocation *pFleeLocation;
  BGSProcedureTravelExecState *pTravelExecState;
};

struct IBSTCreator {
  virtual ~IBSTCreator();
  virtual IProcedureTreeExecState *Create() throw();
};
struct FactoryEntry {
  const char *key;
  IBSTCreator *value;
  FactoryEntry *next;
};
struct BSTFactoryManager {
  char pad0[0xc];
  unsigned capacity;
  char pad10[8];
  FactoryEntry *sentinel;
  FactoryEntry local[256];
  FactoryEntry *entries;

  __forceinline FactoryEntry *Find(const BSFixedString &name) {
    unsigned hash;
    FUN_141b10830(hash, (unsigned __int64)name.data, 0);
    FactoryEntry *found = 0;
    if (entries) {
      FactoryEntry *e = entries + (hash & (capacity - 1));
      if (e && e->next) {
        do {
          if (e->key == name.data) {
            found = e;
            break;
          }
          e = e->next;
          if (!e)
            break;
        } while (e != sentinel);
      }
    }
    return found;
  }
};
extern BSTFactoryManager &FUN_1406bf130() throw();
extern BSFixedString DAT_1458ceba8;

struct ProcessContextData {
  Actor *pActor;
  void *pPackage;
  BGSPackageDataList *pDataList;
};
class BGSProcessContext {
public:
  BGSPackageDataList &GetDataList() const { return *pData->pDataList; }
  ProcessContextData *pData;
  IProcedureTreeExecState *pExecState;
};

class BGSProcedureBase {
public:
  class ParameterArray {
  public:
    IPackageData *FUN_1406c09e0(unsigned int aiIndex, BGSPackageDataList &aPackageDataList) const throw();
    void *pTypes;
  };
  virtual ~BGSProcedureBase();
  ParameterArray Params;
};
class BGSProcedureFlee : public BGSProcedureBase {
protected:
  void UpdateExecState(BGSProcessContext &arContext) const throw();
  void ProcessHigh(BGSProcessContext &arContext) const;
};

// src: PC_PDB_2019 0x1406d4220
void BGSProcedureFlee::ProcessHigh(BGSProcessContext &arContext) const {
  Actor *pactor = arContext.pData->pActor;
  if (pactor->currentProcess) {
    BGSProcedureFleeExecState *pexecState = static_cast<BGSProcedureFleeExecState *>(arContext.pExecState);
    UpdateExecState(arContext);
    unsigned int eSitSleepState = pactor->DoGetSitSleepState();
    if (pactor->IsInSittingSleepingState(false)) {
      pactor->InitiateGetUpPackage();
    } else if (pexecState->pFleeLocation && pexecState->pFleeLocation->IsValid() && !pexecState->pFleeLocation->IsAt(pactor)) {
      if (!pexecState->pTravelExecState) {
        IProcedureTreeExecState *pstate = 0;
        FactoryEntry *pentry = FUN_1406bf130().Find(DAT_1458ceba8);
        if (pentry && pentry->value)
          pstate = pentry->value->Create();
        BGSProcedureTravelExecState *ptravel = static_cast<BGSProcedureTravelExecState *>(pstate);
        pexecState->pTravelExecState = ptravel;
        ptravel->Init(pexecState->pFleeLocation);
      }
      if (pexecState->pTravelExecState) {
        BGSPackageDataBool *pparam = static_cast<BGSPackageDataBool *>(Params.FUN_1406c09e0(6, arContext.GetDataList()));
        bool bRideHorse = pparam ? pparam->bData : false;
        pexecState->pTravelExecState->Process(arContext, bRideHorse);
      }
    } else if (!eSitSleepState) {
      BGSPackageDataBool *pparam = static_cast<BGSPackageDataBool *>(Params.FUN_1406c09e0(6, arContext.GetDataList()));
      bool bRideHorse = pparam ? pparam->bData : false;
      pexecState->ProcessHigh(arContext, bRideHorse);
    }
  }
}
}   // namespace f4m_1406d4220

// @f4 0x1406d43f0
namespace f4m_1406d43f0 {
class Actor;

// A procedure object made by a factory.
class D43F0Object;

// A factory filed in the registry: slot 1 makes an object.
class D43F0Factory {
public:
    virtual void Unk00();
    virtual D43F0Object* Create();  // 1
};

// One registry entry (24 bytes): its key, factory and chain link.
struct D43F0Entry {
    const void* key;            // 00
    D43F0Factory* factory;      // 08
    D43F0Entry* next;           // 10
};

// The procedure handler registry.
struct D43F0Registry {
    char unk0000[0x0C];          // 0000
    uint32_t capacity;           // 000C
    char unk0010[0x08];          // 0010
    D43F0Entry* sentinel;        // 0018
    char unk0020[0x1800];        // 0020
    D43F0Entry* entries;         // 1820
};

// A pooled type name.
struct D43F0Name {
    void* data;
};

// The procedure's target: slot 5 says whether an actor rules it out, slot 19 whether it is usable.
class D43F0Target {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual bool Excludes(Actor* actor);  // 5
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual bool IsUsable();              // 19
};

// What runs the procedure: the actor at +0x00 and the package at +0x10.
struct D43F0Owner {
    Actor* actor;     // 00
    void* unk08;      // 08
    void* package;    // 10
};

// The procedure's running state: its target, the procedure object and a timer part.
struct D43F0State {
    char unk00[0x08];           // 00
    D43F0Target* target;        // 08
    D43F0Object* object;        // 10
    char timer[0x08];           // 18
};

// The procedure's execution context.
struct D43F0Context {
    D43F0Owner* owner;    // 00
    D43F0State* state;    // 08
};

// A package data entry: flags at +0x08 (bit 1).
struct D43F0PackageData {
    char unk00[0x08];   // 00
    uint8_t flags;      // 08
};

extern D43F0Name DAT_1458ceba8;  // the registered procedure type name

void FUN_1406d3f00(void* procedure, D43F0Context* context);                          // updates the procedure
void FUN_1407170e0(D43F0Context* context);                                           // finishes the procedure
D43F0Registry* FUN_1406bf130();                                                      // the handler registry
void FUN_141b10830(uint32_t* result, const void* key, uint32_t seed);               // hashes a key
void FUN_140702750(D43F0Object* object, D43F0Target* target);                       // sets the object's target
D43F0PackageData* FUN_1406c09e0(void* data, uint32_t index, void* package);          // a package data entry, or NULL
void FUN_140702790(D43F0Object* object, D43F0Context* context, bool flag);           // runs the object
void FUN_140dae8e0(Actor* actor, void* timer);                                       // updates the actor's timer

// The registry entry filed under a key, or NULL.
__forceinline D43F0Entry* D43F0Find(D43F0Registry* registry, const D43F0Name& key)
{
    D43F0Entry* found = NULL;
    uint32_t hash;
    FUN_141b10830(&hash, key.data, 0);
    D43F0Entry* entries = registry->entries;
    if (entries) {
        D43F0Entry* entry = &entries[hash & (registry->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == key.data) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != registry->sentinel);
        }
    }
    return found;
}

// Makes an object through the factory registered under a name, or returns NULL.
__forceinline D43F0Object* D43F0Make(const D43F0Name& name)
{
    D43F0Object* object = NULL;
    D43F0Entry* entry = D43F0Find(FUN_1406bf130(), name);
    if (entry && entry->factory) {
        object = entry->factory->Create();
    }
    return object;
}

// The actor's +0x300 part.
inline void* D43F0ActorPart(Actor* actor)
{
    return *reinterpret_cast<void**>(reinterpret_cast<char*>(actor) + 0x300);
}

// src: reasoned name (a procedure update step; the real name is not known yet).
// For an actor with its +0x300 part: updates the procedure, then finishes it when the target is missing, unusable or
// rules the actor out; otherwise makes the procedure object on first use (aimed at the target), runs it with the
// package's flag (data entry 6, bit 1) and updates the actor's timer.
void FUN_1406d43f0(void* procedure, D43F0Context* context)
{
    Actor* actor = context->owner->actor;
    if (!D43F0ActorPart(actor)) {
        return;
    }
    D43F0State* state = context->state;
    FUN_1406d3f00(procedure, context);
    if (!state->target || !state->target->IsUsable() || state->target->Excludes(actor)) {
        FUN_1407170e0(context);
        return;
    }
    if (!state->object) {
        state->object = D43F0Make(DAT_1458ceba8);
        FUN_140702750(state->object, state->target);
        if (!state->object) {
            return;
        }
    }
    void* package = context->owner->package;
    D43F0PackageData* data = FUN_1406c09e0(static_cast<char*>(procedure) + 8, 6, package);
    const bool flag = data ? (data->flags >> 1) & 1 : false;
    FUN_140702790(state->object, context, flag);
    FUN_140dae8e0(actor, state->timer);
}
}   // namespace f4m_1406d43f0

// @f4 0x1406d4580
namespace f4m_1406d4580 {
typedef BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> HeapAllocatorFunctor;

void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);
void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t count, uint32_t itemSize);

extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern uint32_t DAT_1438cce04;
extern const void* const DAT_142cf40c8[];

// The engine's heap-backed array of handles.  src: reasoned name
class HandleArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;    // 0x10

    inline explicit HandleArray(uint32_t count)
    {
        FUN_141b10fd0(this);
        FUN_141b10d00(&base);
        HeapAllocatorFunctor allocator(this);
        FUN_141b10d50(&base, allocator, count, sizeof(uint32_t));
    }
};

// Where the actor starts running from.  src: reasoned name
struct InitialPosition {
    float x;
    float y;
    float z;

    inline InitialPosition() : x(DAT_145c08da0), y(DAT_145c08da4), z(DAT_145c08da8) {}
};

// How far the flee attempt has got.  src: reasoned name
struct FleeStatus {
    uint32_t flags;
    bool finished;

    inline FleeStatus() : flags(0x100), finished(false) {}
};

// The execution state of the flee procedure.  src: RTTI (vtable)
class BGSProcedureFleeExecState {
public:
    const void* dispatch;                 // 0x00
    void* path;                           // 0x08
    void* target;                         // 0x10
    void* controller;                     // 0x18
    InitialPosition initialPosition;      // 0x20
    float maximumDistance;                // 0x2C
    float minimumDistance;                // 0x30
    float searchDistance;                 // 0x34
    float elapsedTime;                    // 0x38
    uint32_t attemptCount;                // 0x3C
    HandleArray candidates;               // 0x40
    uint32_t threat;                      // 0x58
    uint32_t destination;                 // 0x5C
    FleeStatus status;                    // 0x60
};

BGSProcedureFleeExecState* FUN_1406d4580(BGSProcedureFleeExecState* state)
{
    state->dispatch = DAT_142cf40c8;
    state->path = 0;
    state->target = 0;
    state->controller = 0;
    state->initialPosition.InitialPosition::InitialPosition();
    state->maximumDistance = 512.0f;
    state->minimumDistance = 256.0f;
    state->searchDistance = 256.0f;
    state->elapsedTime = 0.0f;
    state->attemptCount = 0;
    state->candidates.HandleArray::HandleArray(4);
    state->threat = DAT_1438cce04;
    state->destination = DAT_1438cce04;
    state->status.FleeStatus::FleeStatus();
    return state;
}
}   // namespace f4m_1406d4580

// @f4 0x1406d4660
namespace f4m_1406d4660 {
uint64_t FUN_1406d4e40();
uint64_t FUN_141b10fc0(uint64_t);
uint64_t FUN_141b11250(uint64_t);
class DispatchInterface1406d4660_5c {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};
uint64_t FUN_141b111f0(uint64_t);

extern unsigned char DAT_142cf40c8[];
extern unsigned char DAT_142c49808[];

uint64_t FUN_1406d4660(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142cf40c8);
    FUN_1406d4e40();
    const uint64_t value281 = *reinterpret_cast<const uint64_t*>(arg1 + 0x40);
    if (!(value281 == 0)) {
        FUN_141b111f0(arg1 + 0x40);
        *reinterpret_cast<uint32_t*>(arg1 + 0x50) = 0;
    }
    FUN_141b10fc0(arg1 + 0x50);
    FUN_141b11250(arg1 + 0x40);
    const uint64_t value691 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    if (!(value691 == 0)) {
        const uint32_t atomicValue781 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value691 + 0x8)->fetch_sub(1) - 1);
        if (!(atomicValue781 != 0)) {
            const uint64_t value841 = *reinterpret_cast<const uint64_t*>(value691);
            reinterpret_cast<DispatchInterface1406d4660_5c*>(value691)->Invoke(1);
        }
    }
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c49808);
    return reinterpret_cast<uintptr_t>(DAT_142c49808);
}
}   // namespace f4m_1406d4660

// @f4 0x1406d4e40
namespace f4m_1406d4e40 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

class MyArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    void clear()
    {
        if (data != 0)
        {
            Deallocate();
            size = 0;
        }
    }
};

struct Object
{
    void* m0;
    Object2* pLocation;
    Object4* pTravelExecState;
    void* spRequest;
    float pFleePointX;
    float pFleePointY;
    float pFleePointZ;
    float fFleeDist;
    float fFleeDestinationRadius;
    float fAvoidNodeRadius;
    float fDialogueTimer;
    float fMaxDistRemaining;
    MyArray AvoidRefsA;
    int hTeleportDoor;
    int hRefFleeTo;
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void* vf23();
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(void*);
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void* vf5();
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(void*);
};

extern int DAT_1438cce04;
Object3* FUN_140004370(void*, void*);
void* FUN_140005480();
Object5* FUN_1406beae0(void*, void*);
void* FUN_1406bf130();

void FUN_1406d4e40(Object* apArg1)
{
    if (apArg1->pLocation != 0)
    {
        void* value = apArg1->pLocation;
        void* result = apArg1->pLocation->vf23();
        void* result2 = FUN_140005480();
        Object3* result3 = (Object3*)(FUN_140004370(result2, result));
        if (result3 != 0)
        {
            result3->vf2(value);
        }
    }
    if (apArg1->pTravelExecState != 0)
    {
        void* value7 = apArg1->pTravelExecState;
        void* result5 = apArg1->pTravelExecState->vf5();
        void* result6 = FUN_1406bf130();
        Object5* result7 = (Object5*)(FUN_1406beae0(result6, result5));
        if (result7 != 0)
        {
            result7->vf2(value7);
        }
    }
    apArg1->pLocation = 0;
    apArg1->pTravelExecState = 0;
    apArg1->hTeleportDoor = DAT_1438cce04;
    apArg1->hRefFleeTo = DAT_1438cce04;
    apArg1->AvoidRefsA.clear();
}
}   // namespace f4m_1406d4e40

// @f4 0x1406d4f10
namespace f4m_1406d4f10 {
struct Container
{
    uint8_t unknown000[0x300];
    void* unknown300;
};

void FUN_140e358c0(void* item, Container* container, int index, bool flag);
void FUN_140e73bd0(void* item, int index);

void FUN_1406d4f10(void* object, Container* const& containerRef)
{
    Container* container = containerRef;
    void* item = container->unknown300;
    if (item != NULL)
    {
        FUN_140e358c0(item, container, 0, true);
        FUN_140e73bd0(item, 0);
    }
}
}   // namespace f4m_1406d4f10

// @f4 0x1406d4f50
namespace f4m_1406d4f50 {
class TESForm
{
public:
    virtual ~TESForm();

    uint8_t pad08[0x20 - 0x08];
};

// stand-in: BSHandleRefObject (the refcount of a reference)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();          // 08

    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&m_refCount) & 0x3ff) == 0)
            DeleteThis();
    }

    volatile long m_refCount;           // 08
};

// src: RTTI (TESObjectREFR)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: symbol map (BSPointerHandle<TESObjectREFR>)
struct ObjectRefHandle
{
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer)
bool FUN_14000ab60(ObjectRefHandle& handle, TESObjectREFR*& ref);

// src: reasoned name (counted reference pointer returned by a handle lookup)
struct ObjectRefPointer
{
    TESObjectREFR* m_pointer;
};

// src: reasoned name (resolves a reference handle to a counted pointer)
inline ObjectRefPointer LookupRef(const ObjectRefHandle& h)
{
    ObjectRefHandle handle = h;
    ObjectRefPointer ref;
    ref.m_pointer = 0;
    FUN_14000ab60(handle, ref.m_pointer);
    return ref;
}

// src: symbol map (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* form, uint32_t flags);
    void SaveString(const char* string, uint32_t flags);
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
    uint8_t pad18[0x30 - 0x18];
};

class CustomActorPackageData;

// src: RTTI (BSPathingRequest)
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();

    volatile long m_refCount;   // 08
};

// src: RTTI (PathingRequest)
class PathingRequest : public BSPathingRequest
{
};

struct NiPoint3
{
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    NiPoint3& operator=(const NiPoint3& other) { x = other.x; y = other.y; z = other.z; return *this; }

    float x, y, z;
};

// src: symbol map (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T>
struct BSTSmartPointer
{
    BSTSmartPointer(const BSTSmartPointer& other) : m_pointer(other.m_pointer)
    {
        if (m_pointer)
            _InterlockedIncrement(&m_pointer->m_refCount);
    }

    template <class U>
    BSTSmartPointer(const BSTSmartPointer<U>& other) : m_pointer(other.m_pointer)
    {
        if (m_pointer)
            _InterlockedIncrement(&m_pointer->m_refCount);
    }

    T* m_pointer;
};

// src: RTTI (BSPathingStreamWrite)
class BSPathingStreamWrite
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    // src: reasoned name (slot 12, writes a pathing request smart pointer)
    virtual void WriteRequest(const BSTSmartPointer<BSPathingRequest>& request);
};

// src: symbol map (PathingStreamSaveGame); constructor and destructor are out of line
struct PathingStreamSaveGame
{
    void FUN_140f3fe10(BGSSaveGameBuffer* buffer);                // constructor
    void FUN_140f3fe30();                                         // destructor

    BSPathingStreamWrite& Stream() { return *reinterpret_cast<BSPathingStreamWrite*>(this); }

    void* m_vtable;                 // 00
    BGSSaveGameBuffer* m_buffer;    // 08
};

// src: RTTI (IAIWorldLocation)
class IAIWorldLocation
{
public:
    virtual ~IAIWorldLocation();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    virtual void vf0d();
    virtual void vf0e();
    virtual void vf0f();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    // src: reasoned name (slot 23, the type name saved before the location)
    virtual const BSFixedString& GetSaveTypeName() const;
    virtual void SaveGame(BGSSaveFormBuffer* buffer) const;       // slot 24
};

// src: symbol map (BSTArray<BSPointerHandle<TESObjectREFR>, BSTArrayHeapAllocator>)
class ObjectRefHandleArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    ObjectRefHandle& operator[](uint32_t index) const { return static_cast<ObjectRefHandle*>(data)[index]; }
};

// src: PC_PDB_2019 (IProcedureTreeExecState)
class IProcedureTreeExecState
{
public:
    virtual ~IProcedureTreeExecState();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData* apCustomData);   // slot 6
};

class BGSProcedureTravelExecState : public IProcedureTreeExecState
{
};

// src: PC_PDB_2019 (BGSProcedureFleeExecState)
class BGSProcedureFleeExecState : public IProcedureTreeExecState
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData* apCustomData);

    // src: reasoned name (saves the form ID of the reference behind a handle)
    static void SaveRef(BGSSaveFormBuffer* buffer, const ObjectRefHandle& handle)
    {
        ObjectRefPointer ref = LookupRef(handle);
        buffer->SaveFormID(ref.m_pointer, 0);
        if (ref.m_pointer)
            ref.m_pointer->DecRefHandle();
    }

    const IAIWorldLocation* pLocation;                      // 08
    BGSProcedureTravelExecState* pTravelExecState;          // 10
    BSTSmartPointer<BSPathingRequest> spRequest;            // 18
    NiPoint3 pFleePoint;                                    // 20
    float fFleeDist;                                        // 2c
    float fFleeDestinationRadius;                           // 30
    float fAvoidNodeRadius;                                 // 34
    float fDialogueTimer;                                   // 38
    float fMaxDistRemaining;                                // 3c
    ObjectRefHandleArray AvoidRefsA;                        // 40
    ObjectRefHandle hTeleportDoor;                          // 58
    ObjectRefHandle hRefFleeTo;                             // 5c
    bool bFleeSucceeded;                                    // 60
    bool bUseDynamicGoalLocation;                           // 61
    bool bForgetDeadThreats;                                // 62
    bool bQuiet;                                            // 63
    bool bFaceFleeTarget;                                   // 64
};

// src: PC_PDB_2019 0x1406d4f50
void BGSProcedureFleeExecState::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData* apCustomData)
{
    bool bhasLocation = pLocation != 0;
    apSaveGameBuffer->Write(bhasLocation);
    if (bhasLocation) {
        apSaveGameBuffer->SaveString(pLocation->GetSaveTypeName().QString(), 0);
        pLocation->SaveGame(apSaveGameBuffer);
    }
    bool btravelExecState = pTravelExecState != 0;
    apSaveGameBuffer->Write(btravelExecState);
    if (btravelExecState)
        pTravelExecState->SaveGame(apSaveGameBuffer, apCustomData);
    apSaveGameBuffer->Write(pFleePoint);
    apSaveGameBuffer->Write(fFleeDist);
    apSaveGameBuffer->Write(fFleeDestinationRadius);
    apSaveGameBuffer->Write(fAvoidNodeRadius);
    apSaveGameBuffer->Write(fDialogueTimer);
    apSaveGameBuffer->Write(fMaxDistRemaining);
    const ObjectRefHandleArray* refs = &AvoidRefsA;
    const uint32_t count = refs ? AvoidRefsA.size : 0;
    apSaveGameBuffer->SaveVariableSizedValue(count);
    for (uint32_t i = 0; i < count; ++i)
        SaveRef(apSaveGameBuffer, (*refs)[i]);
    SaveRef(apSaveGameBuffer, hTeleportDoor);
    SaveRef(apSaveGameBuffer, hRefFleeTo);
    apSaveGameBuffer->Write(bFleeSucceeded);
    apSaveGameBuffer->Write(bUseDynamicGoalLocation);
    PathingStreamSaveGame stream;
    stream.FUN_140f3fe10(apSaveGameBuffer);
    BSTSmartPointer<BSPathingRequest> sprequest(spRequest);
    stream.Stream().WriteRequest(sprequest);
    BSPathingRequest* request = sprequest.m_pointer;
    if (request && _InterlockedDecrement(&request->m_refCount) == 0)
        delete request;
    stream.FUN_140f3fe30();
}
}   // namespace f4m_1406d4f50
