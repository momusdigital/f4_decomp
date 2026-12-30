// Functions of game/ai/RefrInteraction in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include "NiRefObject.h"
#include "TESForm.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "Actor.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include <emmintrin.h>
#include "MemoryManager.h"
#include <stddef.h>
#include <windows.h>
#include "shared/BGSDefaultObjectManager.h"
#include "shared/Collector.h"
#include "shared/FactoryCreator.h"
#include "shared/Form.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "BSPointerHandle.h"
#include "shared/HandleManager.h"
#include "shared/SyncQueueObj.h"
#include "ActorState.h"
#include "shared/ReadWriteLock.h"
#include "BSReadWriteLock.h"
#include "shared/RefCounted.h"
#include "shared/Container.h"
#include "BSIntrusiveRefCounted.h"
#include "types/BGSAnimationSequencer.h"
#include "types/BaseExtraList.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/BGSLoadFormBuffer.h"
#include "shared/IBSTCreator.h"
#include "types/TESObjectCELL.h"
#include "enums/BSContainer.h"

// @f4 0x140f1c550  bsmain/BSQueuedResourceCollection.h:216
namespace ns_RefrInteraction_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool RefrInteraction_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_RefrInteraction_lambda_3917b636_operator_call

// @f4 0x140f1c5a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_RefrInteraction_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool RefrInteraction_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_RefrInteraction_lambda_4b841932_operator_call

// @f4 0x140f1c610  game/ai/RefrInteraction.cpp:41
namespace ns_RefrInteraction_ctor {
// The invalid handle value.  src: reasoned (.data)
extern uint32_t BSUntypedPointerHandle_21_5_hNull;

// A handle to a reference; starts invalid.  src: modding community (Buffout 4 PDB)
struct ObjectRefHandle {
    ObjectRefHandle() : handle(BSUntypedPointerHandle_21_5_hNull) {}

    uint32_t handle;
};

// A reference count kept in the object.  src: modding community (Buffout 4 PDB)
class BSIntrusiveRefCounted {
public:
    BSIntrusiveRefCounted() : refCount(0) {}

    uint32_t refCount;
};

// An interaction between two references.  src: modding community (Buffout 4 PDB)
class RefrInteraction : public BSIntrusiveRefCounted {
public:
    RefrInteraction();
    virtual ~RefrInteraction();

    uint32_t pad0C;
    ObjectRefHandle actor;  // src: reasoned
    ObjectRefHandle target;  // src: reasoned
    bool active;  // src: reasoned
};

// src: modding community (Buffout 4 PDB)
RefrInteraction::RefrInteraction() : active(false)
{
}
}   // namespace ns_RefrInteraction_ctor

// @f4 0x140f1c650  game/ai/RefrInteraction.cpp:44
namespace ns_RefrInteraction_ctor_Actor {
extern "C" uint32_t& Actor_GetActorHandle(void* object, uint32_t& storage);
extern "C" uint32_t& TESObjectREFR_GetHandle(void* object, uint32_t& storage);

// The first base subobject of RefrInteraction; it only holds the flag at 0x08.
// src: reasoned name
class InteractionBase
{
public:
    InteractionBase()
        : m_uiField08(0)
    {
    }

    uint32_t m_uiField08;
};

// A polymorphic interaction record tying two references together.
// src: RTTI (class key ??_7RefrInteraction@@6B@)
class RefrInteraction : public InteractionBase
{
public:
    RefrInteraction(void* first, void* second);

    virtual void Resolve();

    uint32_t m_uiField0C;  // 0x0c
    uint32_t m_uiIds[2];   // 0x10
    uint8_t m_uiField18;   // 0x18
};

RefrInteraction::RefrInteraction(void* arActor, void* arTargetRefr)
{
    m_uiIds[0] = 0;
    m_uiIds[1] = 0;
    m_uiField18 = 0;
    uint32_t storage;
    m_uiIds[0] = Actor_GetActorHandle(arActor, storage);
    m_uiIds[1] = TESObjectREFR_GetHandle(arTargetRefr, storage);
}
}   // namespace ns_RefrInteraction_ctor_Actor

// @f4 0x140f1c6c0  game/ai/RefrInteraction.cpp:34
namespace ns_RefrInteraction_dtor {
// src: RTTI
class SyncQueueObj
{
public:
    SyncQueueObj() {}
    virtual ~SyncQueueObj();

    void RefrInteraction_dtor();
};

// Installs the class vtable (the body of an empty constructor or destructor).
void SyncQueueObj::RefrInteraction_dtor()
{
    this->SyncQueueObj::SyncQueueObj();
}
}   // namespace ns_RefrInteraction_dtor

// @f4 0x140f1c6e0  game/ai/RefrInteraction.cpp:260
struct Object
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual uint32_t unknown018() = 0;

    uint8_t unknown008_bytes[0x8];
    uint32_t unknown010_field;
    uint32_t unknown014;
};

bool RefrInteraction_operator_eq(Object* object, Object* const& source)
{
    Object* other = source;
    return object->unknown010_field == other->unknown010_field
        && object->unknown014 == other->unknown014
        && object->unknown018() == other->unknown018();
}

// @f4 0x140f1c7d0  game/ai/RefrInteraction.cpp:435
namespace ns_RefrInteraction_IsInteractionTarget_BSPointerHandle {
struct Arg1;
struct RefrInteraction;

struct Arg1
{
	unsigned int u0;
};

struct RefrInteraction
{
	char pad00[0x14];
	unsigned int hTargetRefr;
    unsigned char IsInteractionTarget(Arg1* apArg1);
};

extern unsigned int BSUntypedPointerHandle_21_5_hNull;

unsigned char RefrInteraction::IsInteractionTarget(Arg1* arhTargetRefr)
{
	unsigned int v0 = arhTargetRefr->u0;
	if (v0 != BSUntypedPointerHandle_21_5_hNull)
	{
	if (v0 == hTargetRefr)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace ns_RefrInteraction_IsInteractionTarget_BSPointerHandle

// @f4 0x140f1c7f0  game/ai/RefrInteraction.cpp:451
namespace ns_RefrInteraction_SaveGame {
// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};



// src: PC_PDB_2019 (BSHandleRefObject; vtable slots from the code)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference; the low 10 bits count them)
    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;              // 08
};

// src: PC_PDB_2019
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: PC_PDB_2019
class Actor : public TESObjectREFR
{
};


// src: PC_PDB_2019 (NiPointer<T>; released explicitly here)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    T* m_pObject;
};

// src: symbol map (BSPointerHandleManagerInterface<T, HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arPointer);
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

// src: reasoned name (a looked-up pointer that holds one handle reference)
template <class T>
struct HandlePointer
{
    T* m_pointer;
};

// src: reasoned name (resolves a handle to a counted pointer)
template <class T>
inline HandlePointer<T> LookupHandle(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle)
{
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > handle = arHandle;
    NiPointer<T> sppointer;
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handle, sppointer);
    HandlePointer<T> result;
    result.m_pointer = sppointer.m_pObject;
    return result;
}

// src: PC_PDB_2019
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* apForm, uint32_t auiFlags);
    void SaveDataEndian(const void* apData, uint32_t auiSize, uint32_t auiElementSize, uint32_t auiFlags);

    // writes count copies of a value; values wider than 8 bytes go through SaveDataEndian
    template <class T>
    void Write(const T& aValue, uint32_t auiCount = 1)
    {
        for (uint32_t i = 0; i < auiCount; ++i) {
            if (sizeof(T) > 8) {
                SaveDataEndian(&aValue, sizeof(T), sizeof(T), 0);
            } else {
                const T copy = aValue;
                const uint32_t uiSize = m_size + sizeof(T);
                if (uiSize > m_capacity)
                    ExpandBuffer(uiSize);
                *(T*)(m_buffer + m_size) = copy;
                m_size = uiSize;
            }
        }
    }

protected:
    void ExpandBuffer(uint32_t auiSize);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};

// src: PC_PDB_2019
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    uint8_t Header[0x10];       // 18 BGSSaveLoadFormHeader
    TESForm* pForm;             // 28
};


// src: PC_PDB_2019 (vtable slots from the code)
class RefrInteraction : public SyncQueueObj
{
public:
    // src: reasoned name
    enum METHOD
    {
        METHOD_NONE = 0,
    };

    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;

    virtual void vr01();
    virtual void vr02();
    virtual METHOD GetMethod() const;                                   // slot 3 (reasoned name)
    virtual void vr04();
    virtual void vr05();
    virtual void vr06();
    virtual void vr07();
    virtual void vr08();
    virtual void vr09();
    virtual void vr10();
    virtual void SaveGameImpl(BGSSaveFormBuffer* apSaveGameBuffer) const; // slot 11 (reasoned name)

    ActorHandle hActor;                 // 10
    ObjectRefHandle hTargetRefr;        // 14
    bool bSynced;                       // 18
};

// src: PC_PDB_2019 0x140f1c7f0
void RefrInteraction::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const
{
    const METHOD emethod = GetMethod();
    apSaveGameBuffer->SaveDataEndian(&emethod, 4, 4, 0);
    HandlePointer<Actor> spactor = LookupHandle(hActor);
    apSaveGameBuffer->SaveFormID(spactor.m_pointer, 0);
    if (spactor.m_pointer)
        spactor.m_pointer->DecRefHandle();
    HandlePointer<TESObjectREFR> sptarget = LookupHandle(hTargetRefr);
    apSaveGameBuffer->SaveFormID(sptarget.m_pointer, 0);
    if (sptarget.m_pointer)
        sptarget.m_pointer->DecRefHandle();
    apSaveGameBuffer->Write(bSynced);
    SaveGameImpl(apSaveGameBuffer);
}
}   // namespace ns_RefrInteraction_SaveGame

// @f4 0x140f1c920  game/ai/RefrInteraction.cpp:499
class DispatchInterface_c {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface_20 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t RefrInteraction_FinishLoadGame(uint64_t self)
{
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface_c*>(self)->Invoke();
    const uint8_t value3 = *reinterpret_cast<const uint8_t*>(self + 0x18);
    if (value3 == 0) {
        return callResult1;
    }
    return reinterpret_cast<DispatchInterface_20*>(self)->Invoke();
}

// @f4 0x140f1c950  game/ai/RefrInteraction.cpp:510
void RefrInteraction_ClearHelper(void* obj, int value);

void RefrInteraction_Revert(void* obj)
{
	RefrInteraction_ClearHelper(obj, 0);
}

// @f4 0x140f1ca40  game/ai/RefrInteraction.cpp:251
namespace ns_RefrInteraction_GetActor {
struct RefrInteraction;
struct Object2;
struct Object3;
struct Actor;
struct NiRefObject;
struct Object6;

struct RefrInteraction
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    bool GetActor(Object2* apArg2);
};

struct Object2
{
    Actor* m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
    uint8_t pad21[0x7];
    int m28; // +0x28
};

struct Actor
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct NiRefObject
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount; // +0x8
};

struct Object6
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount; // +0x8
};


void* BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(void*, void*);

bool RefrInteraction::GetActor(Object2* arspActor)
{
    Object3* tmp;
    tmp = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(&m10, &tmp);
    if (arspActor->m0 != (void*)tmp)
    {
        Actor* value3 = arspActor->m0;
        if (tmp != 0)
        {
            void* value2 = arspActor->m0;
            _InterlockedIncrement((long*)&tmp->m28);
            value3 = (Actor*)value2;
        }
        arspActor->m0 = (Actor*)tmp;
        if (value3 != 0)
        {
            NiRefObject* sub = (NiRefObject*)&value3->m20;
            long result2 = _InterlockedDecrement((long*)&sub->m_uiRefCount);
            if (((result2) & 0x3ff) == 0)
            {
                sub->DeleteThis();
            }
        }
    }
    int value10 = -1;
    if (tmp != 0)
    {
        Object6* sub2 = (Object6*)&tmp->m20;
        long result4 = _InterlockedDecrement((long*)&sub2->m_uiRefCount);
        if (((result4) & 0x3ff) == 0)
        {
            sub2->DeleteThis();
        }
        value10 = result4;
    }
    return (arspActor->m0 != 0);
}
}   // namespace ns_RefrInteraction_GetActor

// @f4 0x140f1caf0  game/ai/RefrInteraction.cpp:527
namespace ns_RefrInteraction_GetTargetActorHandle {
struct Arg1;

struct Arg1
{
	unsigned int u0;
};

extern unsigned int BSUntypedPointerHandle_21_5_hNull;

Arg1* RefrInteraction_GetTargetActorHandle(void*, Arg1* apArg1)
{
	apArg1->u0 = BSUntypedPointerHandle_21_5_hNull;
	return apArg1;
}
}   // namespace ns_RefrInteraction_GetTargetActorHandle

// @f4 0x140f1cb10  game/ai/RefrInteraction.cpp:596
class MountInteraction;

// src: RTTI (slot 5 of MountInteraction's vtable, shared with 1 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void RefrInteraction_InitHavok(MountInteraction* object)
{
}

// @f4 0x140f1cb20  game/ai/RefrInteraction.cpp:521
int RefrInteraction_GetFurnMarkerIndex()
{
    return -1;
}

// @f4 0x140f1cb30  game/ai/RefrInteraction.cpp:273
namespace ns_RefrInteraction_BeginInteraction {
class Actor;
class BSHandleRefObject : public NiRefObject {
  public:
    virtual void DeleteThis() throw();
    void Release() throw() {
        if (!(_InterlockedDecrement(&m_uiRefCount) & 0x3ff))
            DeleteThis();
    }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
template <class T> class NiPointer {
  public:
    T *ptr;
    NiPointer() : ptr(0) {}
    template <class H> explicit NiPointer(const H &handle) throw();
    ~NiPointer() throw() {
        if (ptr)
            ptr->Release();
    }
    void Set(T *value) throw() {
        T *old = ptr;
        if (old != value) {
            if (value)
                value->IncRefCount();
            ptr = value;
            if (old)
                old->Release();
        }
    }
};
template <unsigned I, unsigned A> class BSUntypedPointerHandle {
  public:
    unsigned value;
};
template <class T, class H> class BSPointerHandle : public H {
  public:
    BSPointerHandle(unsigned bits = 0) { value = bits; }
    BSPointerHandle(const BSPointerHandle &rhs) throw() { value = rhs.value; }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ObjectRefHandle;
class HandleManager;
struct HandleEntry {
    unsigned state;
    BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template <class T, class M> class BSPointerHandleManagerInterface {
  public:
    typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> H;
    static bool GetSmartPointer(const H &handle, NiPointer<T> &out) throw() {
        if (handle.value) {
            unsigned index = handle.value & 0x1fffff;
            unsigned age = handle.value & 0x3e00000;
            HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
            out.Set(static_cast<T *>(entry.object));
            if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
                (out.ptr->m_uiRefCount >> 11) != index) {

                out.Set(0);
            }
        } else
            out.Set(0);
        return out.ptr != 0;
    }
};
extern void BSFixedString_ctor(BSFixedString *) throw();
extern void BSFixedString_dtor(BSFixedString *) throw();
struct ActionEventName : BSFixedString {
    ActionEventName() throw() { BSFixedString_ctor(this); }
    ~ActionEventName() throw() { BSFixedString_dtor(this); }
};
class ActionQueue;
class ActionInput {
  public:
    enum ACTIONPRIORITY { Normal = 2 };
    struct Data {
        union {
            float fData;
            unsigned uiData;
        };
        Data(float value) throw() : fData(value) {}
    };

  protected:
    ActionInput(ACTIONPRIORITY, TESObjectREFR *, BGSAction *, TESObjectREFR *, Data) throw();

  public:
    virtual ~ActionInput() throw();
    virtual ActorState *GetActorState() const;
    virtual ActionQueue *GetActionQueue() const;
    virtual BGSAnimationSequencer *GetAnimationSequencer() const;
    TESObjectREFR *spRef;
    TESObjectREFR *spTargetRef;
    BGSAction *pAction;
    unsigned ePriority;
    Data ActionData;
};
class TESIdleForm;
class ActionOutput {
  public:
    ActionEventName AnimEvent, TargetAnimEvent;
    unsigned iResult;
    TESIdleForm *pSequence;
    const TESIdleForm *pAnimObjIdle;
    unsigned uiSequenceIndex;
    ~ActionOutput() throw() {}
    ActionOutput() throw() : iResult(0), pSequence(0), pAnimObjIdle(0), uiSequenceIndex(0) {}
};
class BGSActionData : public ActionInput, public ActionOutput {
  public:
    virtual ~BGSActionData() throw() {}
    virtual BGSActionData *CreateCopy() const;
    virtual bool DoIt() throw();
    unsigned uiFlags;
    BGSActionData(ACTIONPRIORITY priority, TESObjectREFR *source, BGSAction *action, TESObjectREFR *target,
                  Data data) throw()
        : ActionInput(priority, source, action, target, data), uiFlags(0) {}
};
class TESActionData : public BGSActionData {
  public:
    virtual ActorState *GetActorState() const;
    virtual ActionQueue *GetActionQueue() const;
    virtual BGSAnimationSequencer *GetAnimationSequencer() const;
    virtual BGSActionData *CreateCopy() const;
    ~TESActionData() throw() {}
    virtual bool DoIt() throw();
    TESActionData(ACTIONPRIORITY priority, TESObjectREFR *source, BGSAction *action, TESObjectREFR *target,
                  Data data) throw()
        : BGSActionData(priority, source, action, target, data) {}
};

extern BGSDefaultObjectManager &BSTSingletonImplicit_BGSDefaultObjectManager_QInstance() throw();

enum SIT_SLEEP_STATE { Sitting = 3 };
class AIProcess {
  public:
    void SetFurniture(Actor &, ObjectRefHandle) throw();
    void SetFurnitureMarkerID(unsigned) throw();
    void SetCurrentFurnitureToOccupied() throw();
    void SetSitSleepState(Actor *, SIT_SLEEP_STATE) throw();
    void ReleaseFurnitureSubGraphs(const Actor &, bool, bool) throw();
    bool LoadInstantInteractionAnimations(Actor &) throw();
    void SwapFurnitureSubGraphs() throw();
};
class Actor : public TESObjectREFR {
  public:
    char actorData[0x300 - sizeof(TESObjectREFR)];
    AIProcess *pCurrentProcess;
};
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
  public:
    T *ptr;
};
enum SYNC_STATUS { SYNC_DONE, SYNC_WAITING, SYNC_FAILED };
class RefrInteraction {
  public:
    virtual void InteractionSlot0();
    virtual void InteractionSlot1();
    virtual void InteractionSlot2();
    virtual void InteractionSlot3();
    virtual void InteractionSlot4();
    virtual void InteractionSlot5();
    virtual unsigned GetFurnMarkerIndex() const throw();
    virtual void InteractionSlot7();
    virtual void InteractionSlot8();
    virtual void InteractionSlot9();
    virtual void InteractionSlot10();
    virtual void InteractionSlot11();
    virtual void InteractionSlot12();
    virtual void InteractionSlot13();
    virtual void BeginInteractionFinalizeImpl() throw();
    virtual void InteractionSlot15();
    virtual SIT_SLEEP_STATE GetSitSleepState() const throw();
    virtual SYNC_STATUS BeginInteractionImpl(TESActionData &, bool) throw();
    unsigned uiRefCount;
    unsigned alignment;
    ActorHandle hActor;
    ObjectRefHandle hTargetRefr;
    bool bSynced;

  private:
    void AssignHelper(bool) throw();

  protected:
    bool CanBeginInteraction(Actor *) const throw();

  public:
    static bool BeginInteraction(Actor *, BSTSmartPointer<RefrInteraction> &, bool) throw();
};
template <class T> template <class H> NiPointer<T>::NiPointer(const H &handle) throw() : ptr(0) {
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handle, *this);
}

// src: PC_PDB_2019 0x140f1cb30
bool RefrInteraction::BeginInteraction(Actor *apActor, BSTSmartPointer<RefrInteraction> &arspInteraction,
                                       bool abInstant) throw() {
    bool ready = true;
    if (apActor && arspInteraction.ptr && arspInteraction.ptr->CanBeginInteraction(apActor) &&
        apActor->pCurrentProcess) {
        AIProcess *process = apActor->pCurrentProcess;
        process->SetFurniture(*apActor, arspInteraction.ptr->hTargetRefr);
        process->SetFurnitureMarkerID(arspInteraction.ptr->GetFurnMarkerIndex());
        process->SetCurrentFurnitureToOccupied();
        process->SetSitSleepState(apActor, arspInteraction.ptr->GetSitSleepState());
        if (abInstant) {
            process->ReleaseFurnitureSubGraphs(*apActor, true, true);
            ready = process->LoadInstantInteractionAnimations(*apActor);
            if (ready)
                process->SetSitSleepState(apActor, Sitting);
        } else {
            process->SwapFurnitureSubGraphs();
            process->ReleaseFurnitureSubGraphs(*apActor, true, false);
        }
        NiPointer<TESObjectREFR> sptarget(ObjectRefHandle(arspInteraction.ptr->hTargetRefr));
        BGSAction *action = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance().objects[138];
        TESActionData actionData(ActionInput::Normal, apActor, action, sptarget.ptr, 0.0f);
        bool started;
        RefrInteraction *interaction;
        SYNC_STATUS status = SYNC_FAILED;
        if (ready) {
            interaction = arspInteraction.ptr;
            status = interaction->BeginInteractionImpl(actionData, abInstant);
        }
        if (status != SYNC_FAILED) {
            interaction->AssignHelper(true);
            if (abInstant && status == SYNC_DONE)
                interaction->BeginInteractionFinalizeImpl();
            started = true;
            TESActionData targetActionData(ActionInput::Normal, sptarget.ptr, action, apActor, 0.0f);
            targetActionData.DoIt();
        } else
            started = false;
        return started;
    }
    return false;
}
}   // namespace ns_RefrInteraction_BeginInteraction

// @f4 0x140f1ce20  game/ai/RefrInteraction.cpp:345
namespace ns_RefrInteraction_EndInteraction {
class Actor;
class BSHandleRefObject : public NiRefObject {
public:
  virtual void DeleteThis() throw();
  void Release() throw() {
    if (!(_InterlockedDecrement(&m_uiRefCount) &
          0x3ff))
      DeleteThis();
  }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  template <class H> explicit NiPointer(const H &handle) throw();
  ~NiPointer() throw() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) throw() {
    T *old = ptr;
    if (old != value) {
      if (value)
        value->IncRefCount();
      ptr = value;
      if (old)
        old->Release();
    }
  }
};
template <unsigned I, unsigned A> class BSUntypedPointerHandle {
public:
  unsigned value;
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectRefHandle;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template <class T, class M> class BSPointerHandleManagerInterface {
public:
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> H;
  static bool GetSmartPointer(const H &handle, NiPointer<T> &out) throw() {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (out.ptr->m_uiRefCount >> 11) != index) {

        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
extern void BSFixedString_ctor(BSFixedString *) throw();
extern void BSFixedString_dtor(BSFixedString *) throw();
struct ActionEventName : BSFixedString {
  ActionEventName() throw() { BSFixedString_ctor(this); }
  ~ActionEventName() throw() { BSFixedString_dtor(this); }
};
class ActorState;
class ActionQueue;
class ActionInput {
public:
  enum ACTIONPRIORITY { Normal = 2 };
  struct Data {
    union {
      float fData;
      unsigned uiData;
    };
    Data(float value) throw() : fData(value) {}
  };

protected:
  ActionInput(ACTIONPRIORITY, TESObjectREFR *, BGSAction *, TESObjectREFR *,
              Data) throw();

public:
  virtual ~ActionInput() throw();
  virtual ActorState *GetActorState() const;
  virtual ActionQueue *GetActionQueue() const;
  virtual BGSAnimationSequencer *GetAnimationSequencer() const;
  TESObjectREFR *spRef;
  TESObjectREFR *spTargetRef;
  BGSAction *pAction;
  unsigned ePriority;
  Data ActionData;
};
class TESIdleForm;
class ActionOutput {
public:
  ActionEventName AnimEvent, TargetAnimEvent;
  unsigned iResult;
  TESIdleForm *pSequence;
  const TESIdleForm *pAnimObjIdle;
  unsigned uiSequenceIndex;
  ~ActionOutput() throw() {}
  ActionOutput() throw()
      : iResult(0), pSequence(0), pAnimObjIdle(0), uiSequenceIndex(0) {}
};
class BGSActionData : public ActionInput, public ActionOutput {
public:
  virtual ~BGSActionData() throw() {}
  virtual BGSActionData *CreateCopy() const;
  virtual bool DoIt() throw();
  unsigned uiFlags;
  BGSActionData(ACTIONPRIORITY priority, TESObjectREFR *source,
                BGSAction *action, TESObjectREFR *target, Data data) throw()
      : ActionInput(priority, source, action, target, data), uiFlags(0) {}
};
class TESActionData : public BGSActionData {
public:
  virtual ActorState *GetActorState() const;
  virtual ActionQueue *GetActionQueue() const;
  virtual BGSAnimationSequencer *GetAnimationSequencer() const;
  virtual BGSActionData *CreateCopy() const;
  ~TESActionData() throw() {}
  virtual bool DoIt() throw();
  TESActionData(ACTIONPRIORITY priority, TESObjectREFR *source,
                BGSAction *action, TESObjectREFR *target, Data data) throw()
      : BGSActionData(priority, source, action, target, data) {}
};

extern BGSDefaultObjectManager &BSTSingletonImplicit_BGSDefaultObjectManager_QInstance() throw();

enum SIT_SLEEP_STATE { Standing, SitExit = 4, SleepExit = 8 };
class ActorState {
public:
  virtual void StateSlot0();
  virtual void StateSlot1();
  virtual void StateSlot2();
  virtual void StateSlot3();
  virtual void StateSlot4();
  virtual void StateSlot5();
  virtual void StateSlot6();
  virtual void StateSlot7();
  virtual void StateSlot8();
  virtual void StateSlot9();
  virtual void StateSlot10();
  virtual void StateSlot11();
  virtual void StateSlot12();
  virtual void StateSlot13();
  virtual void StateSlot14();
  virtual void StateSlot15();
  virtual void StateSlot16();
  virtual void StateSlot17();
  virtual void StateSlot18();
  virtual void StateSlot19();
  virtual void StateSlot20();
  virtual void StateSlot21();
  virtual void StateSlot22();
  virtual void StateSlot23();
  virtual void StateSlot24();
  virtual void StateSlot25();
  virtual void StateSlot26();
  virtual void StateSlot27();
  virtual void StateSlot28();
  virtual void StateSlot29();
  virtual void StateSlot30();
  virtual void StateSlot31();
  virtual void StateSlot32();
  virtual void StateSlot33();
  virtual void StateSlot34();
  virtual void StateSlot35();
  virtual SIT_SLEEP_STATE DoGetSitSleepState() const throw();
  unsigned movementFlags, animationFlags;
};
class AIProcess {
public:
  void SetSitSleepState(Actor *, SIT_SLEEP_STATE) throw();
};
class Actor : public TESObjectREFR {
public:
  char referenceData[0x128 - sizeof(TESObjectREFR)];
  ActorState state;
  char actorData[0x300 - 0x138];
  AIProcess *pCurrentProcess;
};
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  T *ptr;
};
enum DefaultActionIndex {
  ExitInteraction = 139,
  AlternateExitInteraction = 141
};
enum INTERACTION_EXIT { NormalExit, AlternateExit, InstantExit };
extern BGSAction *AnimationSystemUtils_GetDefaultObjectForActionInstantInitializeToBaseState() throw();
class RefrInteraction {
public:
  virtual void InteractionSlot0();
  virtual void InteractionSlot1();
  virtual void InteractionSlot2();
  virtual void InteractionSlot3();
  virtual void InteractionSlot4();
  virtual void InteractionSlot5();
  virtual void InteractionSlot6();
  virtual void InteractionSlot7();
  virtual void InteractionSlot8();
  virtual void InteractionSlot9();
  virtual void InteractionSlot10();
  virtual void InteractionSlot11();
  virtual void InteractionSlot12();
  virtual void InteractionSlot13();
  virtual void InteractionSlot14();
  virtual void InteractionSlot15();
  virtual void InteractionSlot16();
  virtual void InteractionSlot17();
  virtual bool EndInteractionImpl(TESActionData &, bool) throw();
  unsigned uiRefCount;
  unsigned alignment;
  ActorHandle hActor;
  ObjectRefHandle hTargetRefr;
  bool bSynced;

private:
  void ClearHelper(bool) throw();

public:
  static bool EndInteraction(const BSTSmartPointer<RefrInteraction> &,
                             INTERACTION_EXIT) throw();
};

template <class T>
template <class H>
NiPointer<T>::NiPointer(const H &handle) throw() : ptr(0) {
  BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handle,
                                                                     *this);
}

// src: PC_PDB_2019 0x140f1ce20
bool RefrInteraction::EndInteraction(
    const BSTSmartPointer<RefrInteraction> &arspInteraction,
    INTERACTION_EXIT aeExitType) throw() {
  bool ended = false;
  NiPointer<Actor> spactor(ActorHandle(arspInteraction.ptr->hActor));
  NiPointer<TESObjectREFR> sptarget(
      ObjectRefHandle(arspInteraction.ptr->hTargetRefr));
  if (spactor.ptr && sptarget.ptr && spactor.ptr->pCurrentProcess) {
    SIT_SLEEP_STATE state = spactor.ptr->state.DoGetSitSleepState();
    if (state > Standing) {
      if (state > SitExit) {
        if (state <= SleepExit)
          state = SleepExit;
      } else
        state = SitExit;
    }
    spactor.ptr->pCurrentProcess->SetSitSleepState(spactor.ptr, state);
    bool instant = false;
    BGSAction *action = 0;
    switch (aeExitType) {
    case NormalExit:
      action = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance().objects[ExitInteraction];
      break;
    case AlternateExit:
      action = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance().objects[AlternateExitInteraction];
      break;
    case InstantExit:
      action = AnimationSystemUtils_GetDefaultObjectForActionInstantInitializeToBaseState();
      instant = true;
      break;
    }
    TESActionData actionData(ActionInput::Normal, spactor.ptr, action,
                             sptarget.ptr, 0.0f);
    ended = arspInteraction.ptr->EndInteractionImpl(actionData, instant);
    BGSAction *targetAction =
        aeExitType == InstantExit
            ? BSTSingletonImplicit_BGSDefaultObjectManager_QInstance().objects[AlternateExitInteraction]
            : action;
    TESActionData targetActionData(ActionInput::Normal, sptarget.ptr,
                                   targetAction, spactor.ptr, 0.0f);
    targetActionData.DoIt();
  }
  if (!ended)
    arspInteraction.ptr->ClearHelper(false);
  return ended;
}
}   // namespace ns_RefrInteraction_EndInteraction

// @f4 0x140f1d210  game/ai/RefrInteraction.cpp:150
namespace ns_RefrInteraction_Assign {
struct RefrInteraction_Assign_Object;
void RefrInteraction_AssignHelper(RefrInteraction_Assign_Object* object, void* argument);

// Reasoned: calls RefrInteraction_AssignHelper on the held object with no argument.
struct RefrInteraction_Assign_Ref
{
    RefrInteraction_Assign_Object* object;
    void RefrInteraction_Assign();
};

void RefrInteraction_Assign_Ref::RefrInteraction_Assign()
{
    if (object)
        RefrInteraction_AssignHelper(object, NULL);
}
}   // namespace ns_RefrInteraction_Assign

// @f4 0x140f1d230  game/ai/RefrInteraction.cpp:192
namespace ns_RefrInteraction_Sync {
struct ExtraData;
struct InventoryList;
struct LoadedReference;
struct EventSink;

template<class T>
struct GameArray
{
    T* entries;
    uint32_t capacity;
    uint32_t allocatorFlags;
    uint32_t size;

};

struct EventSource
{
    uint64_t sinkLock;
    GameArray<EventSink*> sinks;
    GameArray<EventSink*> pendingRegistrations;
    GameArray<EventSink*> pendingRemovals;
    uint8_t notifying;
};



struct ExtraDataList
{
    uint32_t referenceCount;
    BaseExtraList records;
    ReadWriteLock lock;
};

class TESFileArray;
struct TESObjectREFR
{
    void* formVtable;
    TESFileArray* SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
    void* referenceCountVtable;
    uint32_t m_uiRefCount;
    void* graphInactiveSink;
    void* animationGraphSink;
    void* inventoryListSink;
    void* animationGraphHolder;
    void* keywordInterface;
    void* actorValueInterface;
    EventSource mLock;
    TESObjectCELL* pParentCell;
    float pitch, roll, yaw;
    uint32_t angleAlignment;
    float x, y, z;
    uint32_t locationAlignment;
    Form* data_pObjectReference;
    uint64_t transformAlignment;
    LoadedReference* pLoadedData;
    InventoryList* pInventoryList;
    ExtraDataList* spExtraList;
};

bool BaseExtraList_HasExtra(const BaseExtraList* records, uint8_t type);
void BSReadWriteLock_LockForRead(ReadWriteLock* lock);
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);

struct ExtraDataReadScope
{
    ReadWriteLock* lock;

    void Enter(ReadWriteLock& recordsLock)
    {
        lock = &recordsLock;
        BSReadWriteLock_LockForRead(lock);
    }

    void Leave()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }
};

static_assert(offsetof(TESObjectREFR, spExtraList) == 0x100, "extra data offset");
static_assert(offsetof(ExtraDataList, lock) == 0x20, "extra data lock offset");


struct ReferenceAttachment;
typedef void (*DeleteAttachment)(ReferenceAttachment* attachment, uint32_t flags);
typedef void (*UpdateAttachment)(ReferenceAttachment* attachment);

struct ReferenceAttachment
{
    const void* const* vtable;
    long references;

    void Update()
    {
        reinterpret_cast<UpdateAttachment>(vtable[9])(this);
    }

    void Release()
    {
        if (_InterlockedDecrement(&references) == 0)
            reinterpret_cast<DeleteAttachment>(vtable[0])(this, 1);
    }
};

bool TESObjectREFR_GetInteraction(TESObjectREFR* reference, ReferenceAttachment** attachment);

void RefrInteraction_Sync(TESObjectREFR* reference)
{
    ExtraDataList* extras = reference->spExtraList;
    ExtraDataReadScope scope;
    scope.Enter(extras->lock);
    const bool present = BaseExtraList_HasExtra(&extras->records, 0xa9);
    scope.Leave();

    if (present)
    {
        ReferenceAttachment* attachment = 0;
        if (TESObjectREFR_GetInteraction(reference, &attachment))
            attachment->Update();
        if (attachment)
            attachment->Release();
    }
}
}   // namespace ns_RefrInteraction_Sync

// @f4 0x140f1d2d0  game/ai/RefrInteraction.cpp:205
namespace ns_RefrInteraction_Desync {
class RefrInteraction;
class RefrInteraction {
public:
    static void Desync(TESObjectREFR const & arRef, bool aDeleting);
};

bool TESObjectREFR_GetInteraction(uint8_t *, uint8_t *);

inline void decref_21(int64_t * v1, int64_t * home_8)
{
    if (_InterlockedDecrement((long *)&*v1) == 0) {
        (*(void (**)(int64_t *, uint64_t))*home_8)(home_8,1);
    }
}

// src: PC_PDB_2019 0x140f1d2d0
void RefrInteraction::Desync(TESObjectREFR const & arRef, bool aDeleting)
{
    uint8_t * a1 = (uint8_t *)&arRef;
    struct { uint8_t *v; } w_self;
    int64_t *v1;
    int64_t v2;
    bool v3;
    int64_t *spint;

    v2 = *(int64_t *)(a1 + 0x100);
    w_self.v = (uint8_t *)(v2 + 0x20);
    ((BSReadWriteLock *)(w_self.v))->LockForRead();
    v3 = ((BaseExtraList *)((uint8_t *)(v2 + 8)))->HasExtra(0xa9);
    if (w_self.v != (uint8_t *)0x0) {
        ((BSReadWriteLock *)(w_self.v))->UnlockRead();
    }
    if (v3) {
        spint = (int64_t *)0x0;
        v3 = TESObjectREFR_GetInteraction(a1,(uint8_t *)&spint);
        if (v3) {
            (*(void (**)(int64_t *, uint64_t, bool))(*spint + 0x50))(spint,0,aDeleting);
        }
        if (spint != (int64_t *)0x0) {
            v1 = spint + 1;
            decref_21(v1, spint);
        }
    }
    return;
}
}   // namespace ns_RefrInteraction_Desync

// @f4 0x140f1d380  game/ai/RefrInteraction.cpp:159
namespace ns_RefrInteraction_ClearAllInteractions {
extern BSSpinLock ExtraInteraction_Lock;

extern "C" void* TESObjectREFR_GetInteractionExtra();
extern "C" void BSSpinLock_Lock(BSSpinLock* manager, uint32_t flags);
extern "C" void BSTArray_ForEach_lambda_e333792d(void* obj, void* arg);

void RefrInteraction_ClearAllInteractions(void* arg)
{
    void* saved = arg;
    void* obj = TESObjectREFR_GetInteractionExtra();
    if (obj != nullptr)
    {
        BSSpinLock_Lock(&ExtraInteraction_Lock, 0);
        BSTArray_ForEach_lambda_e333792d((uint8_t*)obj + 0x18, &saved);

        long count = ExtraInteraction_Lock.lockCount;
        long decremented = count - 1;
        if (decremented == 0)
        {
            ExtraInteraction_Lock.owningThread = decremented;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&ExtraInteraction_Lock.lockCount, decremented, count);
        }
        else
        {
            _InterlockedDecrement((long*)&ExtraInteraction_Lock.lockCount);
        }
    }
}
}   // namespace ns_RefrInteraction_ClearAllInteractions

// @f4 0x140f1d3f0  game/ai/RefrInteraction.cpp:465
namespace ns_RefrInteraction_LoadGame {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint32_t auiKey, uint32_t auiSeed);
}

extern __declspec(thread) uint32_t etMemContextS;  // memory context (form type) of this thread

// Saves the thread's form type and sets a new one.  src: reasoned name
struct FormTypeScope
{
    FormTypeScope(uint32_t type) : m_saved(etMemContextS) { etMemContextS = type; }
    void Restore() { etMemContextS = m_saved; }
    uint32_t m_saved;
};

// src: reasoned name (the invalid handle value a default handle copies)
extern uint32_t BSUntypedPointerHandle_21_5_hNull;



// src: PC_PDB_2019
class TESForm
{
public:
    virtual ~TESForm();

    static TESForm* GetFormByNumericID(uint32_t auiFormID);

    uint8_t pad08[0x20 - 0x08];
};

// src: PC_PDB_2019 (BSHandleRefObject; vtable slots from the code)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    bool IsHandleValid() const { return (m_uiRefCount & 0x3ff) != 0; }
    uint32_t GetHandleIndex() const { return (uint32_t)m_uiRefCount >> 11; }
    void IncRefHandle() { _InterlockedIncrement(&m_uiRefCount); }

    // src: reasoned name (drops one reference; the low 10 bits count them)
    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;              // 08
};

class ExtraDataList;

// src: PC_PDB_2019
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    uint8_t pad30[0x100 - 0x30];
    ExtraDataList* m_extraList;     // 100
};

// src: PC_PDB_2019
class Actor : public TESObjectREFR
{
};


// src: reasoned name (an entry of the handle manager's table)
struct HandleEntry
{
    uint32_t m_flags;                   // 00: age in bits 21-25, bit 26 = in use
    BSHandleRefObject* m_pointer;       // 08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];     // the handle manager's table

// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() { m_handle.m_handle = BSUntypedPointerHandle_21_5_hNull; }
    BSPointerHandle(const BSPointerHandle& other) : m_handle(other.m_handle) {}

    BSPointerHandle& operator=(const BSPointerHandle& other) { m_handle = other.m_handle; return *this; }

    Handle m_handle;
};

// src: PC_PDB_2019 (NiPointer<T>; released explicitly here)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject)
                apObject->IncRefHandle();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefHandle();
        }
        return *this;
    }

    T* m_pObject;
};

// src: symbol map (BSPointerHandleManagerInterface<T, HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T> CreateHandle(T* apPointer);
    // src: symbol map (body reconstructed from its out-of-line copy)
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arPointer)
    {
        const uint32_t handle = arHandle.m_handle.m_handle;
        if (handle) {
            const uint32_t index = handle & 0x1fffff;
            const uint32_t age = handle & 0x3e00000;
            HandleEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
            arPointer = entry.m_pointer ? static_cast<T*>(entry.m_pointer) : 0;
            if (!(entry.m_flags & 0x4000000) || (entry.m_flags & 0x3e00000) != age
                || arPointer.m_pObject->GetHandleIndex() != index) {
                arHandle.m_handle.m_handle = 0;
                arPointer = 0;
            }
        } else {
            arPointer = 0;
        }
        return arPointer.m_pObject != 0;
    }

    // A handle to the object, or the invalid handle when it cannot have one.  src: reasoned name
    static BSPointerHandle<T> GetHandle(T* apPointer)
    {
        if (!apPointer || apPointer->IsHandleValid())
            return CreateHandle(apPointer);
        return BSPointerHandle<T>();
    }
};

typedef BSPointerHandle<Actor> ActorHandle;
typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

// Reads a form ID and returns a handle to that reference.  src: reasoned name
template <class T>
inline void LoadHandle(BGSLoadGameBuffer* apBuffer, BSPointerHandle<T>& arHandle)
{
    uint32_t uiformID = 0;
    apBuffer->LoadFormID(uiformID);
    T* pref = dynamic_cast<T*>(TESForm::GetFormByNumericID(uiformID));
    arHandle = BSPointerHandleManagerInterface<T, HandleManager>::GetHandle(pref);
}

// src: symbol map (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: symbol map (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>; released explicitly here)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    explicit BSTSmartPointer(T* apPointer) : m_pointer(apPointer)
    {
        if (apPointer)
            _InterlockedIncrement(&apPointer->m_refCount);
    }

    // The release a destructor would do, written out.  src: reasoned name
    void Release()
    {
        T* ppointer = m_pointer;
        if (ppointer && _InterlockedDecrement(&ppointer->m_refCount) == 0)
            delete ppointer;
    }

    T* operator->() const { return m_pointer; }

    T* m_pointer;
};

class RefrInteraction;

// src: PC_PDB_2019
class ExtraDataList
{
public:
    void SetInteraction(const BSTSmartPointer<RefrInteraction, BSTSmartPointerIntrusiveRefCount>& arInteraction);
};


// src: symbol map (BSTFactoryManager<Key, IBSTCreator<T>, N, BSTSingletonImplicit>)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    // src: reasoned name (an entry of the creator table)
    struct Entry
    {
        Key key;            // 00
        Creator* value;     // 08
        Entry* next;        // 10
    };

    // src: reasoned name (finds the entry of a key in the creator table)
    Entry* Find(const Key& key) const
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        Entry* result = 0;
        if (m_entries) {
            Entry* entry = &m_entries[hash & (m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != m_sentinel);
            }
        }
        return result;
    }

    // src: reasoned name (the creator registered for a key)
    Creator* GetCreator(const Key& key) const
    {
        Entry* entry = Find(key);
        return entry ? entry->value : 0;
    }

    uint8_t pad00[0x0c];
    uint32_t m_capacity;        // 0c
    uint8_t pad10[0x18 - 0x10];
    Entry* m_sentinel;          // 18
    uint8_t m_storage[0xe0 - 0x20];
    Entry* m_entries;           // e0
};

// src: symbol map (BSTSingletonImplicit<T>::QInstance)
template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

// src: PC_PDB_2019 (vtable slots from the code)
class SyncQueueObj
{
public:
    virtual ~SyncQueueObj();

    volatile long m_refCount;   // 08
};

// src: PC_PDB_2019 (vtable slots from the code)
class RefrInteraction : public SyncQueueObj
{
public:
    // src: PC_PDB_2019
    enum INTERACT_METHOD
    {
        INTERACT_METHOD_NONE = 0,
    };

    static void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    virtual void vr01();
    virtual void vr02();
    virtual void vr03();
    virtual void vr04();
    virtual void vr05();
    virtual void vr06();
    virtual void vr07();
    virtual void vr08();
    virtual void vr09();
    virtual void vr10();
    virtual void vr11();
    virtual bool LoadGameImpl(BGSLoadFormBuffer* apLoadGameBuffer);    // slot 12 (src: reasoned name)

    ActorHandle hActor;                 // 10
    ObjectRefHandle hTargetRefr;        // 14
    bool bSynced;                       // 18
};

typedef BSTFactoryManager<RefrInteraction::INTERACT_METHOD, IBSTCreator<RefrInteraction>, 2, BSTSingletonImplicit>
    InteractionFactory;

// src: PC_PDB_2019 0x140f1d3f0
void RefrInteraction::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    FormTypeScope scope(0x65);
    INTERACT_METHOD emethod;
    apLoadGameBuffer->LoadDataEndian(&emethod, sizeof(emethod), sizeof(emethod));
    RefrInteraction* pinteraction = 0;
    IBSTCreator<RefrInteraction>* pcreator = BSTSingletonImplicit<InteractionFactory>::QInstance().GetCreator(emethod);
    if (pcreator)
        pinteraction = pcreator->Create();
    BSTSmartPointer<RefrInteraction> spinteraction(pinteraction);
    ActorHandle hactor;
    LoadHandle(apLoadGameBuffer, hactor);
    ObjectRefHandle htarget;
    LoadHandle(apLoadGameBuffer, htarget);
    bool bsync = true;
    apLoadGameBuffer->LoadDataEndian(&bsync, sizeof(bsync), sizeof(bsync));
    if (spinteraction.m_pointer && spinteraction->LoadGameImpl(apLoadGameBuffer) && hactor.m_handle.m_handle
        && htarget.m_handle.m_handle) {
        spinteraction->bSynced = bsync;
        RefrInteraction& interaction = *spinteraction.m_pointer;
        interaction.hActor = hactor;
        interaction.hTargetRefr = htarget;
        NiPointer<Actor> spactor;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hactor, spactor);
        Actor* pactor = spactor.m_pObject;
        if (pactor) {
            pactor->m_extraList->SetInteraction(spinteraction);
            pactor->DecRefHandle();
        }
    }
    spinteraction.Release();
    scope.Restore();
}
}   // namespace ns_RefrInteraction_LoadGame

// @f4 0x140f1d660  game/ai/RefrInteraction.cpp:226
namespace ns_RefrInteraction_CanBeginInteraction {
// src: modding community (NiPointer<T>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    explicit NiPointer(T* apObject, bool) : m_pObject(apObject) {}  // adopts a reference already taken
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer)
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const unsigned int& arHandle, NiPointer<TESObjectREFR>& arSmartPointerOut) throw();
// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer)
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const unsigned int& arHandle, Actor*& arpActorOut) throw();

// src: PC_PDB_2019 (RefrInteraction, reduced: SyncQueueObj base vtable, handles at +0x10/+0x14)
class RefrInteraction
{
public:
    virtual ~RefrInteraction();
    virtual void QueuedSync();
    virtual void GetTargetActorHandle();
    virtual void QInteractMethod();
    virtual void CanInteractionTeleport();
    virtual void InitHavok();
    virtual void GetFurnMarkerIndex();
    virtual void AssignInteractionImpl();
    virtual bool CanInitiatorInteract(Actor* apInitiator) const;  // 08: true unless a subclass says otherwise

    bool CanBeginInteraction(Actor* apInitiator) const throw();

    void* pSyncQueueData;      // 08
    unsigned int hActor;       // 10
    unsigned int hTargetRefr;  // 14
    bool bSynced;              // 18
};

// src: PC_PDB_2019 0x140f1d660
bool RefrInteraction::CanBeginInteraction(Actor* apInitiator) const throw()
{
    bool bResult = false;
    NiPointer<TESObjectREFR> sptarget;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(hTargetRefr, sptarget);
    Actor* pActor = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(hActor, pActor);
    NiPointer<Actor> spactor(pActor, true);
    if (spactor && sptarget && spactor == apInitiator)
        bResult = CanInitiatorInteract(apInitiator);
    return bResult;
}
}   // namespace ns_RefrInteraction_CanBeginInteraction

// @f4 0x140f1dad0  game/ai/RefrInteraction.cpp:58
namespace ns_RefrInteraction_BeginInteractionHelper {
extern "C" void RefrInteraction_AssignHelper(void* self, bool flag);

struct RefrInteraction {
    void** vtable;
};

extern "C" bool RefrInteraction_BeginInteractionHelper(RefrInteraction* self, uint32_t arActionData, bool abInstant)
{
    typedef uint32_t (__fastcall *Fn88)(RefrInteraction*);
    typedef void (__fastcall *Fn70)(RefrInteraction*);
    uint32_t result = reinterpret_cast<Fn88>(self->vtable[0x88 / 8])(self);
    if (result != 2) {
        RefrInteraction_AssignHelper(self, true);
        if (abInstant != 0 && result == 0) {
            reinterpret_cast<Fn70>(self->vtable[0x70 / 8])(self);
        }
    }
    return result != 2;
}
}   // namespace ns_RefrInteraction_BeginInteractionHelper

// @f4 0x140f1db60  game/ai/RefrInteraction.cpp:542
namespace ns_RefrInteraction_AssignInteractionImpl {
class RefrInteraction;

// src: RTTI (slot 7 of RefrInteraction's vtable); the function's name is not known. It does nothing (an empty virtual function).
void RefrInteraction_AssignInteractionImpl(RefrInteraction* object)
{
}
}   // namespace ns_RefrInteraction_AssignInteractionImpl

// @f4 0x140f1db70  game/ai/RefrInteraction.cpp:535
namespace ns_RefrInteraction_CanBeginInteractionImpl {
class RefrInteraction;

// src: RTTI (slot 8 of RefrInteraction's vtable); the function's name is not known. It returns true.
bool RefrInteraction_CanBeginInteractionImpl(RefrInteraction* object)
{
    return true;
}
}   // namespace ns_RefrInteraction_CanBeginInteractionImpl

// @f4 0x140f1db80  game/ai/RefrInteraction.cpp:548
// src: reasoned name (marks an object as ready and reports success)
struct UnkObject
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint8_t ready;
};

int RefrInteraction_SyncImpl(UnkObject* obj)
{
	obj->ready = 1;
	return 0;
}

// @f4 0x140f1db90  game/ai/RefrInteraction.cpp:560
struct Record
{
    unsigned char unk00;
    unsigned char unk01;
    unsigned char unk02;
    unsigned char unk03;
    unsigned char unk04;
    unsigned char unk05;
    unsigned char unk06;
    unsigned char unk07;
    unsigned char unk08;
    unsigned char unk09;
    unsigned char unk0a;
    unsigned char unk0b;
    unsigned char unk0c;
    unsigned char unk0d;
    unsigned char unk0e;
    unsigned char unk0f;
    unsigned char unk10;
    unsigned char unk11;
    unsigned char unk12;
    unsigned char unk13;
    unsigned char unk14;
    unsigned char unk15;
    unsigned char unk16;
    unsigned char unk17;
    unsigned char value;
};
bool RefrInteraction_DesyncImpl(Record* record)
{
    record->value = 0;
    return true;
}

// @f4 0x140f1dba0  game/ai/RefrInteraction.cpp:567
namespace ns_RefrInteraction_SaveGameImpl {
class PassengerInteraction;

// src: RTTI (slot 11 of PassengerInteraction's vtable, shared with 2 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void RefrInteraction_SaveGameImpl(PassengerInteraction* object)
{
}
}   // namespace ns_RefrInteraction_SaveGameImpl

// @f4 0x140f1dbb0  game/ai/RefrInteraction.cpp:573
namespace ns_RefrInteraction_LoadGameImpl {
class PassengerInteraction;

// src: RTTI (slot 12 of PassengerInteraction's vtable, shared with 2 other vtables); the function's name is not known. It returns true.
bool RefrInteraction_LoadGameImpl(PassengerInteraction* object)
{
    return true;
}
}   // namespace ns_RefrInteraction_LoadGameImpl

// @f4 0x140f1dbc0  game/ai/RefrInteraction.cpp:579
namespace ns_RefrInteraction_FinishLoadGameImpl {
class RefrInteraction;

// src: RTTI (slot 13 of RefrInteraction's vtable); the function's name is not known. It does nothing (an empty virtual function).
void RefrInteraction_FinishLoadGameImpl(RefrInteraction* object)
{
}
}   // namespace ns_RefrInteraction_FinishLoadGameImpl

// @f4 0x140f1dbd0  game/ai/RefrInteraction.cpp:584
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
};


void RefrInteraction_BeginInteractionFinalizeImpl(__int64 self)
{
    (*(__int64*)((char*)((__int64)(self))));
    ((vc0*)((__int64)(self)))->s9();
    return;
}

// @f4 0x140f1dbe0  game/ai/RefrInteraction.cpp:590
namespace ns_RefrInteraction_EndInteractionFinalizeImpl {
class RefrInteraction;

// src: RTTI (slot 15 of RefrInteraction's vtable); the function's name is not known. It does nothing (an empty virtual function).
void RefrInteraction_EndInteractionFinalizeImpl(RefrInteraction* object)
{
}
}   // namespace ns_RefrInteraction_EndInteractionFinalizeImpl

// @f4 0x140f1dbf0  game/ai/RefrInteraction.cpp:604
// Reasoned: calls virtual 0x50 with both flags set; returns true.
class RefrInteraction_EndInteractionImpl_Object
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();    virtual void Update(bool a, bool b); // 0x50

    bool RefrInteraction_EndInteractionImpl();
};

bool RefrInteraction_EndInteractionImpl_Object::RefrInteraction_EndInteractionImpl()
{
    bool flag = true;
    Update(flag, flag);
    return true;
}

// @f4 0x140f1dc20  game/ai/AIProcess.h:1380
namespace ns_RefrInteraction_lambda_b6d79f2b_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int RefrInteraction_lambda_b6d79f2b_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_RefrInteraction_lambda_b6d79f2b_operator_call

// @f4 0x140f1dc50  game/ai/AIProcess.h:1395
namespace ns_RefrInteraction_lambda_aaa3fe5d_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int RefrInteraction_lambda_aaa3fe5d_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_RefrInteraction_lambda_aaa3fe5d_operator_call

// @f4 0x140f1de20  bsmain/BSQueuedResourceCollection.h:216
namespace ns_RefrInteraction_lambda_f2ecfc69_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool RefrInteraction_lambda_f2ecfc69_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_RefrInteraction_lambda_f2ecfc69_operator_call

// @f4 0x140f1dea0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_RefrInteraction_lambda_4384c8c1_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool RefrInteraction_lambda_4384c8c1_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_RefrInteraction_lambda_4384c8c1_operator_call

// @f4 0x140f1df30  bsmain/BSQueuedResourceCollection.h:251
namespace ns_RefrInteraction_lambda_87dad9ef_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool RefrInteraction_lambda_87dad9ef_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_RefrInteraction_lambda_87dad9ef_operator_call

// @f4 0x140f1df50  bsmain/BSQueuedResourceCollection.h:251
namespace ns_RefrInteraction_lambda_87dad9ef_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool RefrInteraction_lambda_87dad9ef_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_RefrInteraction_lambda_87dad9ef_helper_func_cdecl

// @f4 0x140f1dfa0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_RefrInteraction_lambda_9ba70e48_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool RefrInteraction_lambda_9ba70e48_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_RefrInteraction_lambda_9ba70e48_operator_call

// @f4 0x140f1dff0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_RefrInteraction_lambda_9ba70e48_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool RefrInteraction_lambda_9ba70e48_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_RefrInteraction_lambda_9ba70e48_helper_func_cdecl

// @f4 0x140f1e0d0  game/ai/AIProcess.h:1441
namespace ns_RefrInteraction_lambda_2643dc39_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int RefrInteraction_lambda_2643dc39_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_RefrInteraction_lambda_2643dc39_operator_call

// @f4 0x140f1e110  game/ai/AIProcess.h:1453
namespace ns_RefrInteraction_lambda_4b9b8b0e_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int RefrInteraction_lambda_4b9b8b0e_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_RefrInteraction_lambda_4b9b8b0e_operator_call

// @f4 0x140f1e150  game/ai/AIProcess.h:1441
namespace ns_RefrInteraction_lambda_8dfe3dfc_operator_call {

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* collector, Form** form);

struct Functor
{
    const uint8_t* formType;
    Collector** collector;

    uint32_t operator()(Form** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add((*collector)->unk00, form);
        return 1;
    }
};

uint32_t RefrInteraction_lambda_8dfe3dfc_operator_call(Functor* self, Form** arEquippedItem)
{
    return (*self)(arEquippedItem);
}
}   // namespace ns_RefrInteraction_lambda_8dfe3dfc_operator_call

// @f4 0x140f1e180  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_e333792d {
// BSTArray_ForEach_lambda_e333792d: visits every ref-counted entry of an array with a visitor,
// stopping at the first result other than 1 (continue).


template <class T>
class NiPointer
{
public:
	NiPointer(T* a_object) : object(a_object)
	{
		if (object)
			_InterlockedIncrement((long*)&object->refCount);
	}

	NiPointer(const NiPointer& a_rhs) : object(a_rhs.object)
	{
		if (object)
			_InterlockedIncrement((long*)&object->refCount);
	}

	~NiPointer()
	{
		if (object && _InterlockedDecrement((long*)&object->refCount) == 0)
			object = 0;
	}

	T* object;
};

struct EntryArray
{
	struct iterator
	{
		iterator(RefCounted** a_ptr) : ptr(a_ptr) {}
		bool operator!=(const iterator& a_rhs) const { return ptr != a_rhs.ptr; }
		iterator& operator++() { ++ptr; return *this; }
		RefCounted* operator*() const { return *ptr; }

		RefCounted** ptr;
	};

	iterator begin() { return iterator(size == 0 ? 0 : (RefCounted**)allocator.data); }
	iterator end() { return iterator(size == 0 ? 0 : (RefCounted**)allocator.data + size); }

	BSTArrayHeapAllocator allocator;
	uint32_t size;
};

uint32_t RefrInteraction_lambda_e333792d_operator_call(void* visitor, NiPointer<RefCounted> entry);

uint32_t BSTArray_ForEach_lambda_e333792d(EntryArray* entries, void* functor)
{
	uint32_t result = 1;
	for (EntryArray::iterator it = entries->begin(), last = entries->end(); it != last; ++it) {
		result = [&it, functor]() { return RefrInteraction_lambda_e333792d_operator_call(functor, NiPointer<RefCounted>(*it)); }();
		if (result != 1)
			break;
	}
	return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_e333792d

// @f4 0x140f1e220  shared/extradata/ExtraDataObjects.h:3379
namespace ns_ExtraInteraction_ForEach_lambda_e333792d {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

extern BSSpinLock ExtraInteraction_Lock;

// Holds the spin lock for its scope.
struct BSAutoLock
{
    explicit BSAutoLock(BSSpinLock* lock) throw() : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock() throw()
    {
        if (lock)
        {
            uint32_t expected = lock->lockCount;
            uint32_t count = expected - 1;
            if (count == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, count, expected);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};


struct ExtraInteraction
{
    char pad00[0x18];
    char member[8];
    void ForEach(void* arg);
};

void BSTArray_ForEach_lambda_e333792d(void* member, void* arg) throw();

void ExtraInteraction::ForEach(void* arFunctor)
{
    BSAutoLock guard(&ExtraInteraction_Lock);
    BSTArray_ForEach_lambda_e333792d(member, arFunctor);
}
}   // namespace ns_ExtraInteraction_ForEach_lambda_e333792d

// @f4 0x140f1e290  shared/tesforms/world/TESObjectREFR.h:709
namespace ns_TESObjectREFR_ForEachInteraction_lambda_e333792d {
typedef volatile long vlong;

void* TESObjectREFR_GetInteractionExtra(void* owner);
void BSSpinLock_Lock(BSSpinLock* lock, int reserved);
void BSTArray_ForEach_lambda_e333792d(void* collection, void** out);

extern BSSpinLock ExtraInteraction_Lock;

struct EntryCollection {
    char unk00[0x18];
    void* entries;
};

void TESObjectREFR_ForEachInteraction_lambda_e333792d(void* owner, void* aFunc)
{
    void* entries = TESObjectREFR_GetInteractionExtra(owner);
    if (entries)
    {
        BSSpinLock* lock = &ExtraInteraction_Lock;
        BSSpinLock_Lock(lock, 0);
        BSTArray_ForEach_lambda_e333792d(&((EntryCollection*)entries)->entries, &aFunc);

        long count = (long)lock->lockCount;
        long next = count - 1;
        if (next == 0)
        {
            lock->owningThread = (uint32_t)next;
            _mm_mfence();
            _InterlockedCompareExchange((vlong*)&lock->lockCount, next, count);
        }
        else
        {
            _InterlockedDecrement((vlong*)&lock->lockCount);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInteraction_lambda_e333792d

// @f4 0x140f1e300  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_RefrInteraction {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool BSTScatterTableKernel_GetAt_RefrInteraction(TableHeader* table, TableEntry* apTable, uint32_t auiHashValue, const uint32_t* aKey, void** aValue)
{
	TableEntry* found = NULL;
	if (apTable)
	{
		TableEntry* entry = &apTable[auiHashValue & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *aKey)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*aValue = found->value;
	return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_RefrInteraction

// @f4 0x140f1e3b0
namespace ns_RefrInteraction_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed


// src: RTTI (.?AVSyncQueueObj@@)
class SyncQueueObj : public BSIntrusiveRefCounted {
public:
    virtual ~SyncQueueObj() {}
};

// src: RTTI (.?AVRefrInteraction@@)
class RefrInteraction : public SyncQueueObj {
public:
    virtual ~RefrInteraction() {}
};

// src: RTTI (slot 0 of RefrInteraction's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(RefrInteraction* object, unsigned int flags)
{
    object->RefrInteraction::~RefrInteraction();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_RefrInteraction_scalar_deleting_dtor

// @f4 0x140f1e400
namespace ns_SyncQueueObj_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed


// src: RTTI (.?AVSyncQueueObj@@)
class SyncQueueObj : public BSIntrusiveRefCounted {
public:
    virtual ~SyncQueueObj() {}
};

// src: RTTI (slot 0 of SyncQueueObj's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(SyncQueueObj* object, unsigned int flags)
{
    object->SyncQueueObj::~SyncQueueObj();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_SyncQueueObj_scalar_deleting_dtor

// @f4 0x140f1e450  bssystem/bstcreatefactory.h:79
namespace ns_BSTCreateFactoryManager_Create_RefrInteraction {
class BSFixedString;
class FactoryManager;

FactoryManager* BSTSingletonImplicit_QInstance_RefrInteraction();
FactoryCreator* BSTFactoryManager_GetFactory_RefrInteraction(FactoryManager* manager, const BSFixedString& name);

// src: reasoned name (singleton creator table lookup by name, then the creator's Create slot)
void* CreateByName(const BSFixedString& arIdentifier)
{
    void* result = 0;
    FactoryCreator* creator = BSTFactoryManager_GetFactory_RefrInteraction(BSTSingletonImplicit_QInstance_RefrInteraction(), arIdentifier);
    if (creator)
        result = creator->Create();
    return result;
}
}   // namespace ns_BSTCreateFactoryManager_Create_RefrInteraction

// @f4 0x140f1e4a0  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_RefrInteraction_2 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t m_next;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_RefrInteraction_2(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_RefrInteraction_2(TableEntry* apTable, uint32_t aHashValue, const uint32_t& aKey) const {
    TableEntry* res = 0;
    if (apTable) {
        TableEntry* entry = &apTable[aHashValue & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = aKey;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_RefrInteraction_2

// @f4 0x140f1e500  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_RefrInteraction {
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

bool BSTScatterTableBase_GetAtImpl_RefrInteraction(const void* table, const uint32_t* aKey, uint64_t* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);

    const uint8_t* base = static_cast<const uint8_t*>(table);
    const uint8_t* entries = *reinterpret_cast<const uint8_t* const*>(base + 0xd8);
    const uint8_t* found = nullptr;

    if (entries != nullptr) {
        uint32_t capacity = *reinterpret_cast<const uint32_t*>(base + 0x4);
        const uint8_t* entry = entries + static_cast<size_t>(hash & (capacity - 1)) * 0x18;
        if (entry != nullptr && *reinterpret_cast<const uint8_t* const*>(entry + 0x10) != nullptr) {
            do {
                if (*reinterpret_cast<const uint32_t*>(entry) == *aKey) {
                    found = entry;
                    break;
                }
                entry = *reinterpret_cast<const uint8_t* const*>(entry + 0x10);
            } while (entry != nullptr && entry != *reinterpret_cast<const uint8_t* const*>(base + 0x10));
        }
    }

    bool ok = (found != nullptr);
    if (ok) {
        *aValue = *reinterpret_cast<const uint64_t*>(found + 0x8);
    }
    return ok;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_RefrInteraction

// @f4 0x140f1e5a0  bssystem/bstfactory.h:124
namespace ns_BSTFactoryManager_GetFactory_RefrInteraction {
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

struct Entry { uint32_t key; void* value; Entry* next; };

struct Table {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry* sentinel;
    uint8_t pad18[0xc0];
    Entry* entries;

    __forceinline Entry* find(const uint32_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_2(&hash, key, 0);
        Entry* result = 0;
        if (entries) {
            Entry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner {
    uint8_t pad0[0x8];
    Table table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue(Owner* table, const uint32_t& arName)
{
    void* value = 0;
    Entry* e = table->table.find(arName);
    if (e)
        value = e->value;
    return value;
}
}   // namespace ns_BSTFactoryManager_GetFactory_RefrInteraction

// @f4 0x142aadc60  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_RefrInteraction {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_RefrInteraction();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_RefrInteraction() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_RefrInteraction);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_RefrInteraction

// @f4 0x142aadc90  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_RefrInteraction()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142aadca0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_RefrInteraction {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_RefrInteraction();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_RefrInteraction()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_RefrInteraction);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_RefrInteraction

// @f4 0x142aadcb0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_RefrInteraction {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_RefrInteraction();

void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_RefrInteraction()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_RefrInteraction);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_RefrInteraction

// @f4 0x142aadcc0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_RefrInteraction {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_RefrInteraction();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_RefrInteraction()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_RefrInteraction);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_RefrInteraction

// @f4 0x142aadcd0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_RefrInteraction {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_RefrInteraction();

void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_RefrInteraction()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_RefrInteraction);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_RefrInteraction

// @f4 0x142aadce0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_RefrInteraction {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_RefrInteraction();

void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_RefrInteraction()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_RefrInteraction);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_RefrInteraction

// @f4 0x142aadcf0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_RefrInteraction {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_RefrInteraction();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_RefrInteraction()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_RefrInteraction);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_RefrInteraction

// @f4 0x142aadd00  bscore/bscoremath.h:47
namespace ns_init_DEG_15_RefrInteraction {
extern float DEG_1_RefrInteraction;
extern float real_41700000;
extern float DEG_15_RefrInteraction;

void init_DEG_15_RefrInteraction()
{
	DEG_15_RefrInteraction = real_41700000 * DEG_1_RefrInteraction;
}
}   // namespace ns_init_DEG_15_RefrInteraction

// @f4 0x142aadd20  bscore/bscoremath.h:44
namespace ns_init_DEG_1_RefrInteraction {
extern float DEG_TO_RAD_RefrInteraction;
extern float DEG_1_RefrInteraction;

void init_DEG_1_RefrInteraction()
{
    DEG_1_RefrInteraction = DEG_TO_RAD_RefrInteraction;
}
}   // namespace ns_init_DEG_1_RefrInteraction

// @f4 0x142aadd40  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_RefrInteraction[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_RefrInteraction()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_RefrInteraction, 0);
}

// @f4 0x142aadd50  bshavok/bhkconvert.h:58
extern float fHk2BSScaleSC_RefrInteraction;
extern float fBS2HkScaleSC_RefrInteraction;

float init_bhkConvert_fBS2HkScaleSC_RefrInteraction()
{
    fBS2HkScaleSC_RefrInteraction = 1.0f / fHk2BSScaleSC_RefrInteraction;
    return 1.0f / fHk2BSScaleSC_RefrInteraction;
}

// @f4 0x142aadd70  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_RefrInteraction {
extern float DEG_15_RefrInteraction;
extern float fMaxAngleToConsiderForwardC_RefrInteraction;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_RefrInteraction()
{
    fMaxAngleToConsiderForwardC_RefrInteraction = DEG_15_RefrInteraction;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_RefrInteraction

// @f4 0x142aadd90  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_RefrInteraction {
extern float DEG_15_RefrInteraction;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_RefrInteraction;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_RefrInteraction()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_RefrInteraction = DEG_15_RefrInteraction;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_RefrInteraction

// @f4 0x142aaddb0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_RefrInteraction {
extern float DEG_1_RefrInteraction;
extern float fSmallAngleS_RefrInteraction;

void init_Movement_Constants_fSmallAngleS_RefrInteraction()
{
    fSmallAngleS_RefrInteraction = DEG_1_RefrInteraction;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_RefrInteraction

// @f4 0x142aaddd0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_RefrInteraction {
extern float DEG_1_RefrInteraction;
extern float fSmallAngleSpeedS_RefrInteraction;

void init_Movement_Constants_fSmallAngleSpeedS_RefrInteraction()
{
    fSmallAngleSpeedS_RefrInteraction = DEG_1_RefrInteraction;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_RefrInteraction

// @f4 0x142aaddf0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_RefrInteraction {
extern float fBS2HkScaleSC_RefrInteraction;
extern float vBS2HkScaleSC_RefrInteraction;
extern float vBS2HkScaleSC_m128_f32_1_RefrInteraction;
extern float vBS2HkScaleSC_m128_f32_2_RefrInteraction;

void init_bhkConvert_vBS2HkScaleSC_RefrInteraction()
{
	vBS2HkScaleSC_RefrInteraction = fBS2HkScaleSC_RefrInteraction;
	vBS2HkScaleSC_m128_f32_1_RefrInteraction = fBS2HkScaleSC_RefrInteraction;
	vBS2HkScaleSC_m128_f32_2_RefrInteraction = fBS2HkScaleSC_RefrInteraction;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_RefrInteraction

// @f4 0x142aade20  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_RefrInteraction {
extern float fHk2BSScaleSC_RefrInteraction;
extern float vHk2BSScaleSC_RefrInteraction;
extern float vHk2BSScaleSC_m128_f32_1_RefrInteraction;
extern float vHk2BSScaleSC_m128_f32_2_RefrInteraction;

void init_bhkConvert_vHk2BSScaleSC_RefrInteraction()
{
	vHk2BSScaleSC_RefrInteraction = fHk2BSScaleSC_RefrInteraction;
	vHk2BSScaleSC_m128_f32_1_RefrInteraction = fHk2BSScaleSC_RefrInteraction;
	vHk2BSScaleSC_m128_f32_2_RefrInteraction = fHk2BSScaleSC_RefrInteraction;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_RefrInteraction

// @f4 0x142be4c10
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

// @f4 0x142be4c70
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_RefrInteraction {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_RefrInteraction()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_RefrInteraction

// @f4 0x142be4c80
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_RefrInteraction {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_RefrInteraction()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_RefrInteraction

// @f4 0x142be4c90
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_RefrInteraction {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_RefrInteraction()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_RefrInteraction

// @f4 0x142be4ca0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_RefrInteraction {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_RefrInteraction()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_RefrInteraction

// @f4 0x142be4cb0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_RefrInteraction {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_RefrInteraction()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_RefrInteraction

// @f4 0x142be4cc0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_RefrInteraction {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_RefrInteraction()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_RefrInteraction
