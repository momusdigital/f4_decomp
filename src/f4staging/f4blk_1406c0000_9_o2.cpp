// src/f4staging/f4blk_1406c0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <new>
#include <stdint.h>
#include <atomic>
#include <intrin.h>

// @f4 0x1406c9050
namespace f4m_1406c9050 {
class IProcedure;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSProcedureDialogue, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* AutoRegisterCreator_BGSProcedureDialogue_ScalarDeletingDestructor(IBSTCreator<IProcedure>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedure>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406c9050

// @f4 0x1406c90a0
namespace f4m_1406c90a0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c49d38;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1406c90a0(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c49d38;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1406c90a0

// @f4 0x1406c90f0
namespace f4m_1406c90f0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c49858;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1406c90f0(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c49858;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1406c90f0

// @f4 0x1406c9140
namespace f4m_1406c9140 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140010cf0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1406c9140(void* apArg1, int apArg2)
{
    FUN_140010cf0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1406c9140

// @f4 0x1406c91a0
namespace f4m_1406c91a0 {
class IProcedure;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<BGSProcedureDialogue, IProcedure>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* BSTDerivedCreator_BGSProcedureDialogue_ScalarDeletingDestructor(IBSTCreator<IProcedure>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedure>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406c91a0

// @f4 0x1406c91f0
namespace f4m_1406c91f0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const void* const DAT_142cf27e8[];

struct DialogueProcedure
{
    const void* const* dispatch;
};

void FUN_140010cf0(DialogueProcedure* procedure);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

DialogueProcedure* FUN_1406c91f0(DialogueProcedure* procedure, unsigned int flags)
{
    procedure->dispatch = DAT_142cf27e8;
    FUN_140010cf0(procedure);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, procedure, false);
    }
    return procedure;
}
}   // namespace f4m_1406c91f0

// @f4 0x1406c92f0
#pragma push_macro("IProcedure_DESTRUCTOR_DECLARED")
namespace f4m_1406c92f0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedure_DESTRUCTOR_DECLARED
#define IProcedure_DESTRUCTOR_DECLARED
class IProcedure {
public:
    virtual ~IProcedure();
};
#endif

void FUN_1406c92f0(void*, IProcedure* product)
{
    delete product;
}
}   // namespace f4m_1406c92f0
#pragma pop_macro("IProcedure_DESTRUCTOR_DECLARED")

// @f4 0x1406c9310
namespace f4m_1406c9310 {
// src: reasoned name

extern unsigned char DAT_145a03030[];

void* FUN_1406c9310()
{
    return DAT_145a03030;
}
}   // namespace f4m_1406c9310

// @f4 0x1406c9320
namespace f4m_1406c9320 {
// src: RTTI identifies the procedure parameter table element type.
struct BGSProcedureParamInfo {
    const char* name;
    const void* metadata;
    uint8_t type;
};

extern const BGSProcedureParamInfo DAT_14373c160[];

uint8_t FUN_1406c9320(const void*, uint32_t index)
{
    return DAT_14373c160[index].type;
}
}   // namespace f4m_1406c9320

// @f4 0x1406c9340
namespace f4m_1406c9340 {
struct Flags
{
	char pad00[0xdfd];
	unsigned char ucLow : 4;
	unsigned char ucField : 1;
};

bool FUN_1406c9340(const Flags* apThis)
{
	return apThis->ucField;
}
}   // namespace f4m_1406c9340

// @f4 0x1406c9350
namespace f4m_1406c9350 {
// src: reasoned name

extern unsigned char DAT_145a03030[];

void* FUN_1406c9350()
{
    return DAT_145a03030;
}
}   // namespace f4m_1406c9350

// @f4 0x1406c9360
namespace f4m_1406c9360 {
// src: PC_PDB_2019 0x1406c9360
// BSFadeNode::IsFullyVisible
// Original source file: Shared/AI/BGSProcedureDialogue.cpp
//
// A fade node is fully visible when it carries the always-visible flag, when the engine-wide fade
// system is switched off (the global in DAT_1438c4e44), or when it has faded all the way in, that is
// when its current fade has reached the threshold in DAT_142c48d60.

extern "C" uint8_t DAT_1438c4e44;    // fade system enabled
extern "C" float DAT_142c48d60;      // fade level counted as fully visible

// The fade node's own state, on top of the NiNode it extends: the object flags at 0x108 and the
// per-frame fade bookkeeping from 0x1A0.
class BSFadeNode
{
public:
	uint8_t pad000[0x108];
	unsigned long long uiFlags;      // 0x108
	uint8_t pad110[0x1A0 - 0x110];
	float fCurrentFade;              // 0x1A0

	bool IsFullyVisible() const;
};

bool BSFadeNode::IsFullyVisible() const
{
	unsigned long long u = uiFlags >> 15;
	if (((unsigned char)u) & 1)
		return true;
	if (DAT_1438c4e44) {
		if (DAT_142c48d60 > fCurrentFade)
			return false;
	}
	return true;
}
}   // namespace f4m_1406c9360

// @f4 0x1406c9390
namespace f4m_1406c9390 {
// src: RTTI identifies the procedure parameter table element type.
struct BGSProcedureParamInfo {
    const char* name;
    const void* metadata;
    uint8_t type;
};

extern const BGSProcedureParamInfo DAT_14373c160[];

const char* FUN_1406c9390(const void*, uint32_t index)
{
    return DAT_14373c160[index].name;
}
}   // namespace f4m_1406c9390

// @f4 0x1406c93b0
namespace f4m_1406c93b0 {
extern "C" {
    extern void* DAT_14373c168[];
}

extern "C" void* FUN_1406c93b0(void* unused_rcx, uint32_t edx) {
    uint64_t index = (uint64_t)edx * 3;
    return DAT_14373c168[index];
}
}   // namespace f4m_1406c93b0

// @f4 0x1406c93d0
namespace f4m_1406c93d0 {
// FUN_1406c93d0: calls virtual function 1 of the object in entry a_index of the table DAT_14373c168.
// src: reasoned (name unknown)
class Inner_1406c93d0 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08
};

struct Entry_1406c93d0 {
    Inner_1406c93d0* object;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

extern Entry_1406c93d0 DAT_14373c168[];

struct Object_1406c93d0 {
    uint64_t unk00;  // 00

    void FUN_1406c93d0(uint32_t a_index);
};

void Object_1406c93d0::FUN_1406c93d0(uint32_t a_index)
{
    DAT_14373c168[a_index].object->Unk01();
}
}   // namespace f4m_1406c93d0

// @f4 0x1406c93f0
namespace f4m_1406c93f0 {
extern "C" void FUN_142936bcc(void* self);
extern "C" void* DAT_142cf2910;
extern "C" uint32_t DAT_145a050b8;
extern "C" void* DAT_145a050b0;
extern "C" void* DAT_142bb96a0;

extern "C" void* FUN_1406c93f0()
{
    uint32_t flags = DAT_145a050b8;
    if ((flags & 1) == 0) {
        DAT_145a050b8 = flags | 1;
        DAT_145a050b0 = &DAT_142cf2910;
        FUN_142936bcc(&DAT_142bb96a0);
    }
    return &DAT_145a050b0;
}
}   // namespace f4m_1406c93f0

// @f4 0x1406c9440
namespace f4m_1406c9440 {
class BSFixedString;
extern BSFixedString DAT_145a030c0;

class BGSProcedureBase;
struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedureDialogueParamTypes[];

template <class Base, const BGSProcedureParamInfo* Params>
class BGSProcedureTyped;

template <>
class BGSProcedureTyped<BGSProcedureBase, kProcedureDialogueParamTypes> {
public:
    virtual const BSFixedString& FUN_1406c9440() const;
};

const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureDialogueParamTypes>::FUN_1406c9440() const
{
    return DAT_145a030c0;
}
}   // namespace f4m_1406c9440

// @f4 0x1406c9450
namespace f4m_1406c9450 {
// src: reasoned name

extern unsigned char DAT_145a030c0[];

void* FUN_1406c9450()
{
    return DAT_145a030c0;
}
}   // namespace f4m_1406c9450

// @f4 0x1406c9460
namespace f4m_1406c9460 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_1406c9460(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_1406c9460

// @f4 0x1406c9480
namespace f4m_1406c9480 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_1406c9480(void **item);
};

bool HolderStub::FUN_1406c9480(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_1406c9480

// @f4 0x1406c94c0
namespace f4m_1406c94c0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_1406c94c0(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1406c94c0

// @f4 0x1406c94d0
namespace f4m_1406c94d0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1406c94d0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406c94d0

// @f4 0x1406c9520
namespace f4m_1406c9520 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void FUN_14000e040(DispatchSink* sink, Record* record);

bool FUN_1406c9520(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1406c9520

// @f4 0x1406c9570
namespace f4m_1406c9570 {
// src: RTTI .?AVBGSProcedureDialogueActivate@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureDialogueActivate {
public:
    virtual uint32_t FUN_1406c9570();  // vtable slot 17
};

// Returns the constant 3 for this class.
uint32_t BGSProcedureDialogueActivate::FUN_1406c9570()
{
    return 3;
}
}   // namespace f4m_1406c9570

// @f4 0x1406c9580
namespace f4m_1406c9580 {
extern __declspec(thread) unsigned DAT_146a8c9c0;

struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned id) : previous(DAT_146a8c9c0) {
    DAT_146a8c9c0 = id;
  }
  ~MemoryContext() throw() { DAT_146a8c9c0 = previous; }
};

class BSHandleRefObject : public NiRefObject {
public:
  void DecRefCount() throw() {
    unsigned refs =
        _InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount));
    if (!(refs & 0x3ff))
      DeleteThis();
  }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
extern const unsigned DAT_1438cce04;
template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  NiPointer(const NiPointer &rhs) : m_pObject(rhs.m_pObject) {
    if (m_pObject)
      m_pObject->IncRefCount();
  }
  ~NiPointer() throw() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(DAT_1438cce04) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs)
      : iBits(aRhs.iBits) {}
  unsigned int iBits;
};
template <class T, class Handle> class BSPointerHandle : public Handle {};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectHandle;

template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
class HandleManager
    : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5>> {};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry
    DAT_1438cd030[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool
  IsValid(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle) {
    const unsigned int iIndex = aHandle.iBits & 0x1fffff;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry =
        DAT_1438cd030[iIndex];
    bool bValid = false;
    if ((rEntry.iHandleEntryBits & 0x4000000) &&
        (rEntry.iHandleEntryBits & 0x3e00000) == (aHandle.iBits & 0x3e00000))
      bValid = (rEntry.spPointer.m_pObject->m_uiRefCount >> 11) == iIndex;
    return bValid;
  }
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                  NiPointer<T> &spSmartPointerOut) throw();
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
    NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry =
        DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    RefrHandles;

class Actor;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
class AIProcess;
class Actor : public TESObjectREFR {
public:
  char refAndActorState[0x300 - 0x30];
  AIProcess *pCurrentProcess;
  ActorHandle GetActorHandle() throw();
};
class TESPackage;
class BGSPackageDataList;
struct TargetContext {
  Actor *actor;
  TESPackage *package;
  TargetContext(Actor &actor, TESPackage *package)
      : actor(&actor), package(package) {}
};
class IAITarget {
public:
  virtual void TargetMethod0();
  virtual void TargetMethod1();
  virtual void TargetMethod2();
  virtual void TargetMethod3();
  virtual ObjectHandle GetTarget(const TargetContext &) throw();
};
class IPackageData {
public:
  virtual ~IPackageData();
  unsigned char flags;
  bool Boolean() const { return ((flags >> 1) & 1) != 0; }
};
class TargetData : public IAITarget, public IPackageData {};

class IAIWorldLocation {
public:
  struct Methods {
    void *slots[19];
    bool (*IsValid)(const IAIWorldLocation *);
  } *methods;
  bool IsValid() const throw() { return methods->IsValid(this); }
};

class BGSAIWorldLocationRefRadius : public IAIWorldLocation {
public:
  static BGSAIWorldLocationRefRadius *
  Allocate(const NiPointer<TESObjectREFR> &aspRef, float afRadius) throw();
};

class BGSAIWorldLocationFactory {
public:
  static void DestroySafe(const IAIWorldLocation *) throw();
};
class BGSProcedureDialogueActivateExecState {
public:
  virtual ~BGSProcedureDialogueActivateExecState();
  const IAIWorldLocation *pWaitLocation;
  const IAIWorldLocation *pTargetTriggerLocation;
  void *spPathRequest;
  ActorHandle hActorToSpeakTo;
  float fEventWaitTimer;
  unsigned __int64 TopicSelection;
  void *pDialogueExecState;
  bool bHeadTrackTarget;
  ActorHandle GetActorToSpeakTo() const { return hActorToSpeakTo; }
};
struct PackageContext {
  Actor *actor;
  TESPackage *package;
  BGSPackageDataList *data;
};
class BGSProcessContext {
public:
  PackageContext *package;
  BGSProcedureDialogueActivateExecState *state;
  BGSPackageDataList &Data() const { return *package->data; }
};
class IPackageDataAIWorldLocationHandle;
class BGSProcedureBase {
public:
  struct ParameterArray {
    void *entries;
    unsigned capacity;
    unsigned size;
    bool bPointerMode;
    IPackageData *FUN_1406c09e0(unsigned, BGSPackageDataList &) const throw();
  };
  virtual ~BGSProcedureBase();
  ParameterArray Parameters;
  IPackageDataAIWorldLocationHandle *
  AllocateLocation(BGSProcessContext &, unsigned,
                   const IAIWorldLocation *&) const throw();
  bool GetBool(const BGSProcessContext &context, unsigned index) const {
    IPackageData *pParam = Parameters.FUN_1406c09e0(index, context.Data());
    return pParam ? pParam->Boolean() : true;
  }
};

class BGSProcedureDialogueActivate : public BGSProcedureBase {
public:
  virtual void InitExecState(BGSProcessContext &arContext) const throw();
};
// src: PC_PDB_2019 0x1406c9580
void BGSProcedureDialogueActivate::InitExecState(
    BGSProcessContext &arContext) const throw() {
  Actor *actor = arContext.package->actor;
  if (!actor->pCurrentProcess)
    return;
  BGSProcedureDialogueActivateExecState *state = arContext.state;
  if (BSPointerHandleManagerInterface<Actor, HandleManager>::IsValid(
          state->GetActorToSpeakTo()))
    return;
  TargetData *target =
      static_cast<TargetData *>(Parameters.FUN_1406c09e0(0, arContext.Data()));
  TargetContext targContext(*actor, arContext.package->package);
  ObjectHandle htarget =
      target ? ObjectHandle(target->GetTarget(targContext)) : ObjectHandle();
  NiPointer<TESObjectREFR> sptarget;
  RefrHandles::GetSmartPointer(htarget, sptarget);
  if (sptarget) {
    Actor *targetActor = sptarget.m_pObject->cFormType == 0x41
                             ? static_cast<Actor *>(sptarget.m_pObject)
                             : 0;
    if (targetActor)
      state->hActorToSpeakTo = targetActor->GetActorHandle();
    if (!state->pWaitLocation || !state->pWaitLocation->IsValid()) {
      AllocateLocation(arContext, 1, state->pWaitLocation);
      if (!state->pWaitLocation || !state->pWaitLocation->IsValid()) {
        MemoryContext context(0x70);
        BGSAIWorldLocationFactory::DestroySafe(state->pWaitLocation);
        state->pWaitLocation =
            BGSAIWorldLocationRefRadius::Allocate(sptarget, 128.0f);
      }
    }
    state->bHeadTrackTarget = GetBool(arContext, 2);
  }
}
}   // namespace f4m_1406c9580

// @f4 0x1406c97c0
namespace f4m_1406c97c0 {
extern "C" void FUN_140716ee0(void* self, void* ptr);

struct VTable_1406c97c0 {
    uint64_t unk_field_1[9];
    void* (__fastcall* func48)(void* self);
};

struct Obj_1406c97c0 {
    VTable_1406c97c0* vtable;
};

struct Inner_1406c97c0 {
    uint64_t unk_field_2;
    void* ptr;
};

struct Arg_1406c97c0 {
    uint64_t unk_field_3;
    Inner_1406c97c0* inner;
};

extern "C" void FUN_1406c97c0(Obj_1406c97c0* self, Arg_1406c97c0* arg, void* out)
{
    Inner_1406c97c0* inner = arg->inner;
    if (inner->ptr == nullptr) {
        self->vtable->func48(self);
    }
    void* ptr = inner->ptr;
    if (ptr != nullptr) {
        FUN_140716ee0(out, ptr);
    }
}
}   // namespace f4m_1406c97c0

// @f4 0x1406c99d0
namespace f4m_1406c99d0 {
class BGSProcedureDialogueActivate; // src: RTTI
class IProcedure;                   // src: RTTI

class BSFixedString // src: RTTI
{
public:
    uint64_t data;

    void Assign( const char* text );
};

template <class Derived, class Base>
struct BSTDerivedCreator {}; // src: RTTI

struct ProcedureFactoryTable; // src: reasoned

extern "C" BSFixedString* FUN_141b41d40( BSFixedString* outStr, const char* text );
extern "C" void           FUN_141b41fc0( BSFixedString* dst, const BSFixedString* src );
extern "C" void           FUN_141b41e60( BSFixedString* str );
extern "C" void           FUN_141b10830( uint32_t* outHash, uint64_t key, uint32_t seed );
extern "C" bool           FUN_140010200(
    ProcedureFactoryTable* table,
    void*                  entries,
    uint32_t               hash,
    const BSFixedString*   key,
    void* const*           value,
    bool*                  existingOut );
extern "C" void FUN_140012400( ProcedureFactoryTable* table );
extern "C" int  FUN_142936bcc( void ( *func )() );

inline void BSFixedString::Assign( const char* text )
{
    BSFixedString temp;
    FUN_141b41fc0( this, FUN_141b41d40( &temp, text ) );
    FUN_141b41e60( &temp );
}

struct ProcedureFactoryTable // src: reasoned
{
    uint8_t headerBytes[0x1818];
    void*   entries;
};

template <class Key, class Base, unsigned int Capacity>
class BSTCreateFactoryManager // src: RTTI
{
public:
    uint64_t              headerWord00;
    ProcedureFactoryTable table;
};

typedef BSTCreateFactoryManager<BSFixedString, IProcedure, 256>     ProcedureFactoryManager;
typedef BSTDerivedCreator<BGSProcedureDialogueActivate, IProcedure> ProcedureDialogueActivateCreator;

extern "C" ProcedureFactoryManager* FUN_140012080();

extern "C" BSFixedString DAT_145a030d0;
extern "C" uint64_t      DAT_145a05120;
extern "C" uint32_t      DAT_145a05128;
extern "C" void          DAT_142bb9870();

template <class Creator, class FactoryManager>
class AutoRegisterFactory // src: RTTI
{
public:
    AutoRegisterFactory() {}
    virtual void Create() {}
};

template <class Product, class FactoryManager>
class AutoRegisterCreator // src: RTTI
    : public AutoRegisterFactory<BSTDerivedCreator<Product, IProcedure>, FactoryManager>
{
public:
    AutoRegisterCreator() {}
};

void RegisterProcedureDialogueActivateFactory() // src: RTTI
{
    DAT_145a030d0.Assign( "DialogueActivate" );

    if ( ( DAT_145a05128 & 1 ) == 0 )
    {
        DAT_145a05128 |= 1;
        void* self = new ( &DAT_145a05120 )
            AutoRegisterFactory<ProcedureDialogueActivateCreator, ProcedureFactoryManager>();
        ProcedureFactoryTable* table = &FUN_140012080()->table;
        uint32_t               crc;
        FUN_141b10830( &crc, DAT_145a030d0.data, 0 );
        uint32_t hash = crc;
        bool     existing;
        while ( !FUN_140010200( table, table->entries, hash, &DAT_145a030d0, &self, &existing ) )
        {
            FUN_140012400( table );
        }
        new ( &DAT_145a05120 )
            AutoRegisterCreator<BGSProcedureDialogueActivate, ProcedureFactoryManager>();
        FUN_142936bcc( &DAT_142bb9870 );
    }
}
}   // namespace f4m_1406c99d0

// @f4 0x1406c9b00
namespace f4m_1406c9b00 {
extern uint8_t DAT_142cf2d98[];
void FUN_1405a0e50(uint64_t);

uint64_t * FUN_1406c9b00(uint64_t *argument1)

{
  *argument1 = (uint64_t)DAT_142cf2d98;
  argument1[1] = 0;
  argument1[2] = 0;
  argument1[3] = 0;
  *(uint32_t *)(argument1 + 4) = 0;
  *(uint32_t *)((int64_t)argument1 + 0x24) = 0xbf800000;
  FUN_1405a0e50((uint64_t)(argument1 + 5));
  argument1[6] = 0;
  *(uint16_t *)(argument1 + 7) = 0;
  *(uint8_t *)((int64_t)argument1 + 0x3a) = 0;
  return argument1;
}
}   // namespace f4m_1406c9b00

// @f4 0x1406c9c60
namespace f4m_1406c9c60 {
uint64_t FUN_1406c9cb0();
uint64_t FUN_1405a0e60(uint64_t);
class DispatchInterface1406c9c60_38 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

extern unsigned char DAT_142cf2d98[];
extern unsigned char DAT_142c49808[];

uint64_t FUN_1406c9c60(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142cf2d98);
    FUN_1406c9cb0();
    FUN_1405a0e60(arg1 + 0x28);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    if (value4 == 0) {
        *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c49808);
        return reinterpret_cast<uintptr_t>(DAT_142c49808);
    }
    const uint32_t atomicValue5 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value4 + 0x8)->fetch_sub(1) - 1);
    if (atomicValue5 != 0) {
        *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c49808);
        return reinterpret_cast<uintptr_t>(DAT_142c49808);
    }
    reinterpret_cast<DispatchInterface1406c9c60_38*>(value4)->Invoke(1);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c49808);
    return reinterpret_cast<uintptr_t>(DAT_142c49808);
}
}   // namespace f4m_1406c9c60

// @f4 0x1406c9e10
namespace f4m_1406c9e10 {
// src: RTTI .?AVBGSProcedureDialogueActivateExecState@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureDialogueActivateExecState {
public:
    virtual void FUN_1406c9e10();  // vtable slot 1
};

// Does nothing in this class.
void BGSProcedureDialogueActivateExecState::FUN_1406c9e10()
{
}
}   // namespace f4m_1406c9e10

// @f4 0x1406c9e20
namespace f4m_1406c9e20 {
extern "C" int FUN_140db8920(void* self);
extern "C" void FUN_1406cadd0(void* self, void* arg);
extern "C" void FUN_1406ca460(void* self, void* arg);

extern "C" void FUN_1406c9e20(void* self, void* arg)
{
    void* vtable = *reinterpret_cast<void**>(arg);
    void* obj = *reinterpret_cast<void**>(vtable);
    int result = FUN_140db8920(obj);
    if (result < 0) {
        return;
    }
    if (result > 1) {
        if (result > 3) {
            return;
        }
        FUN_1406cadd0(self, arg);
        return;
    }
    FUN_1406ca460(self, arg);
}
}   // namespace f4m_1406c9e20

// @f4 0x1406c9e80
namespace f4m_1406c9e80 {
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

// src: RTTI (Actor)
class Actor : public TESForm, public BSHandleRefObject
{
};

// src: symbol map (BSPointerHandle<Actor>)
struct ActorHandle
{
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer)
bool FUN_140023740(ActorHandle& handle, Actor*& actor);

// src: reasoned name (counted actor pointer returned by a handle lookup)
struct ActorPointer
{
    Actor* m_pointer;
};

// src: reasoned name (resolves an actor handle to a counted pointer)
inline ActorPointer LookupActor(const ActorHandle& h)
{
    ActorHandle handle = h;
    ActorPointer actor;
    actor.m_pointer = 0;
    FUN_140023740(handle, actor.m_pointer);
    return actor;
}

// src: symbol map (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* form, uint32_t flags);
    void SaveString(const char* string, uint32_t flags);
    void SaveDataEndian(const void* data, uint32_t size, uint32_t elementSize, uint32_t flags);

    // writes count copies of value; values wider than 8 bytes go through SaveDataEndian
    template <class T>
    void Write(const T& value, uint32_t count = 1)
    {
        for (uint32_t i = 0; i < count; ++i) {
            if (sizeof(T) > 8) {
                SaveDataEndian(&value, sizeof(T), sizeof(T), 0);
            } else {
                const T copy = value;
                const uint32_t size = m_size + sizeof(T);
                if (size > m_capacity)
                    ExpandBuffer(size);
                *(T*)(m_buffer + m_size) = copy;
                m_size = size;
            }
        }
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

// src: symbol map (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T>
struct BSTSmartPointer
{
    BSTSmartPointer(const BSTSmartPointer& other) : m_pointer(other.m_pointer)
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

// src: PC_PDB_2019 (BGSTopicSubtypeUnion)
class BGSTopicSubtypeUnion
{
public:
    void SaveGame(BGSSaveFormBuffer* buffer);

    uint8_t pad00[0x8];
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

class BGSProcedureDialogueExecState : public IProcedureTreeExecState
{
};

// src: PC_PDB_2019 (BGSProcedureDialogueActivateExecState)
class BGSProcedureDialogueActivateExecState : public IProcedureTreeExecState
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData* apCustomData);

    const IAIWorldLocation* pWaitLocation;                  // 08
    const IAIWorldLocation* pTargetTriggerLocation;         // 10
    BSTSmartPointer<BSPathingRequest> spPathRequest;        // 18
    ActorHandle hActorToSpeakTo;                            // 20
    float fEventWaitTimer;                                  // 24
    BGSTopicSubtypeUnion TopicSelection;                    // 28
    BGSProcedureDialogueExecState* pDialogueExecState;      // 30
    bool bHeadTrackTarget;                                  // 38
    bool bSceneRequested;                                   // 39
    bool bScenePlaying;                                     // 3a
};

// src: PC_PDB_2019 0x1406c9e80
void BGSProcedureDialogueActivateExecState::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData* apCustomData)
{
    bool bhasWaitLocation = pWaitLocation != 0;
    bool bhasTargetTriggerLocation = pTargetTriggerLocation != 0;
    bool bhasDialogueExecState = pDialogueExecState != 0;
    apSaveGameBuffer->Write(bhasWaitLocation);
    if (bhasWaitLocation) {
        apSaveGameBuffer->SaveString(pWaitLocation->GetSaveTypeName().QString(), 0);
        pWaitLocation->SaveGame(apSaveGameBuffer);
    }
    apSaveGameBuffer->Write(bhasTargetTriggerLocation);
    if (bhasTargetTriggerLocation) {
        apSaveGameBuffer->SaveString(pTargetTriggerLocation->GetSaveTypeName().QString(), 0);
        pTargetTriggerLocation->SaveGame(apSaveGameBuffer);
    }
    ActorPointer actor = LookupActor(hActorToSpeakTo);
    apSaveGameBuffer->SaveFormID(actor.m_pointer, 0);
    if (actor.m_pointer)
        actor.m_pointer->DecRefHandle();
    TopicSelection.SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->Write(bhasDialogueExecState);
    if (bhasDialogueExecState)
        pDialogueExecState->SaveGame(apSaveGameBuffer, apCustomData);
    apSaveGameBuffer->Write(bHeadTrackTarget);
    PathingStreamSaveGame stream;
    stream.FUN_140f3fe10(apSaveGameBuffer);
    BSTSmartPointer<BSPathingRequest> sprequest(spPathRequest);
    stream.Stream().WriteRequest(sprequest);
    BSPathingRequest* request = sprequest.m_pointer;
    if (request && _InterlockedDecrement(&request->m_refCount) == 0)
        delete request;
    stream.FUN_140f3fe30();
}
}   // namespace f4m_1406c9e80
