// Functions of shared/pathfinding/movement/MovementHandlerAgentAnimationDriven in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <stdint.h>
#include "NiPoint3.h"
#include <new>
#include <string.h>
#include <math.h>
#include <xmmintrin.h>
#include <cstdint>
#include <stdlib.h>
#include "BSTArray.h"
#include "shared/BSPathingStreamRead.h"
#include "shared/ChainTarget.h"
#include "shared/CreatorObject.h"
#include "shared/FactoryBase.h"
#include "shared/FactoryMapEntry.h"
#include "shared/HashEntry.h"
#include "shared/HashTable.h"
#include "shared/IBSTCreator.h"
#include "shared/IMovementHandlerAgent.h"
#include "shared/ManagedObject.h"
#include "shared/MovementAgent.h"
#include "shared/PolymorphicObject.h"
#include "shared/Vector3.h"
#include "IMovementState.h"
#include "TESObjectREFR.h"
#include "MemoryManager.h"
#include "BSFixedString.h"
#include "shared/NoOpPreviousValueFunctor.h"
#include "shared/IMovementControllerRegisterInterface.h"
#include "BSTSingletonImplicit.h"

// @f4 0x140280b80  shared/pathfinding/movement/MovementHandlerAgentAnimationDriven.cpp:39
namespace ns_MovementHandlerAgentAnimationDriven_ctor {
struct StateData
{
	char data[0x38];
};

struct MovementHandlerAgentAnimationDriven
{
	void** pVtable;
	char pad08[0x10];
	void** pVtable18;
	StateData State;
	unsigned __int64 pRegisterInterface;
	unsigned int hRefr;
};
void MovementHandlerAgent_ctor(MovementHandlerAgentAnimationDriven* apThis);
extern void* MovementHandlerAgentAnimationDriven_vftable_MovementAgent[];
extern void* MovementHandlerAgentAnimationDriven_vftable_IMovementHandlerAgent[];
void MovementHandlerAgentAnimationDriven_StateData_ctor(void* apThis);

MovementHandlerAgentAnimationDriven* MovementHandlerAgentAnimationDriven_ctor(MovementHandlerAgentAnimationDriven* apThis)
{
	MovementHandlerAgent_ctor(apThis);
	apThis->pVtable = MovementHandlerAgentAnimationDriven_vftable_MovementAgent;
	apThis->pVtable18 = MovementHandlerAgentAnimationDriven_vftable_IMovementHandlerAgent;
	MovementHandlerAgentAnimationDriven_StateData_ctor(&apThis->State);
	apThis->pRegisterInterface = 0;
	apThis->hRefr = 0;
	return apThis;
}
}   // namespace ns_MovementHandlerAgentAnimationDriven_ctor

// @f4 0x140280c00  shared/pathfinding/movement/MovementHandlerAgentAnimationDriven.cpp:54
namespace ns_MovementHandlerAgentAnimationDriven_Activate {
// addr: 0x140280c00
// src: reasoned (form lookup by id, reference handle with invalid-handle fallback)

struct Handle
{
    uint32_t value;
};

struct RefHandle : Handle
{
    RefHandle();
};

struct TESForm;

struct Ref
{
    RefHandle TESObjectREFR_GetHandle();
};

struct TESForm
{
    virtual void V00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual TESForm* QueryInterface(void* type);
    virtual void InitComponent();
    virtual void V28();
    virtual void V30();
    virtual void InitializeData();
    virtual void Notify(int flags);
    virtual void Load(); virtual void LoadPartial(); virtual void LoadEdit(); virtual void CreateDuplicateForm();
    virtual void AddChange(); virtual void RemoveChange(); virtual void FindInFileFast(); virtual void CheckSaveGame();
    virtual void SaveGame(); virtual void LoadGame(); virtual void InitLoadGame(); virtual void FinishLoadGame();
    virtual void Revert(); virtual void InitItemImpl(); virtual void GetRevertFile(); virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType(); virtual void GetFormDetailedString(); virtual void GetKnown(); virtual void GetRandomAnim();
    virtual void GetPlayable(); virtual void IsHeadingMarker(); virtual void IsHeadtrackMarker(); virtual void GetDangerous();
    virtual void QHasCurrents(); virtual void GetObstacle(); virtual void QIsLODLandObject(); virtual void GetOnLocalMap();
    virtual void GetMustUpdate(); virtual void SetOnLocalMap(); virtual void GetIgnoredBySandbox(); virtual void SetDelete();
    virtual void SetAltered(); virtual void SaveObjectBound(); virtual void LoadObjectBound(); virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform(); virtual void IsBoundObject(); virtual void IsObject(); virtual void IsMagicItem();
    virtual void IsWater(); virtual void V190();
    virtual Ref* AsReference();
};

struct IMovementState
{
    virtual void V00();
    virtual uint32_t GetFormID();
};

struct MovementHandlerAgentAnimationDriven
{
    char pad00[0x10];
    IMovementState* pMovementState;       // 0x10
    char pad18[0x08];
    uint32_t State_eTransitionState;                 // 0x20
    char pad24[0x34];
    TESForm* pRegisterInterface;       // 0x58
    Handle hRefr;        // 0x60
};

extern char IMovementMotionDrivenControl_TypeString;
extern Handle BSUntypedPointerHandle_21_5_hNull;

TESForm* TESForm_GetFormByNumericID(uint32_t id);

void MovementHandlerAgentAnimationDriven_Activate(MovementHandlerAgentAnimationDriven* holder)
{
    holder->State_eTransitionState = 0;
    if (holder->pRegisterInterface)
    {
        TESForm* found = holder->pRegisterInterface->QueryInterface(&IMovementMotionDrivenControl_TypeString);
        if (found)
        {
            found->Notify(0);
            holder->State_eTransitionState = 1;
        }
    }
    TESForm* form = TESForm_GetFormByNumericID(holder->pMovementState->GetFormID());
    Ref* ref = form ? form->AsReference() : 0;
    holder->hRefr = ref ? ref->TESObjectREFR_GetHandle() : BSUntypedPointerHandle_21_5_hNull;
}
}   // namespace ns_MovementHandlerAgentAnimationDriven_Activate

// @f4 0x140280cb0  shared/pathfinding/movement/MovementHandlerAgentAnimationDriven.cpp:78
namespace ns_MovementHandlerAgentAnimationDriven_Deactivate {
struct AnimationEventName;
extern AnimationEventName IMovementMotionDrivenControl_TypeString;

class IMovementMotionDrivenControl {
public:
    virtual void Slot0();
    virtual void SetAnimationDriven();
    virtual void SetMotionDriven();
    virtual void SetAnimationDrivenAllowRotation();
    virtual void GetMotionDriven();
    virtual void GetAnimationDriven();
    virtual void GetAllowRotation();
    virtual void GetGraphDriven();
    virtual void SetActive(bool active);
};

class IMovementControllerRegisterInterface {
public:
    virtual void Slot0();
    virtual void RegisterInterface();
    virtual void Slot2();
    virtual IMovementMotionDrivenControl* FindControl(const AnimationEventName* name);
};

struct MovementHandlerAgentAnimationDriven {
    char base[0x20];
    unsigned int State_eTransitionState;
    char reserved[0x34];
    IMovementControllerRegisterInterface* pRegisterInterface;
};

void MovementHandlerAgentAnimationDriven_Deactivate(MovementHandlerAgentAnimationDriven* handler)
{
    if (handler->State_eTransitionState == 1) {
        if (handler->pRegisterInterface) {
            IMovementMotionDrivenControl* control = handler->pRegisterInterface->FindControl(&IMovementMotionDrivenControl_TypeString);
            if (control)
                control->SetActive(true);
        }
    }
    handler->State_eTransitionState = 0;
}
}   // namespace ns_MovementHandlerAgentAnimationDriven_Deactivate

// @f4 0x140280d10  shared/pathfinding/movement/MovementHandlerAgentAnimationDriven.cpp:100
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    void* unk58;
};

void MovementHandlerAgentAnimationDriven_RegisterWithController(UnkObject* self, void* value) {
    self->unk58 = value;
}

// @f4 0x140280d20  shared/pathfinding/movement/MovementHandlerAgentAnimationDriven.cpp:108
struct Obj {
    char m_pad_0x0[0x58];
    void* m_value;
};

void MovementHandlerAgentAnimationDriven_UnregisterWithController(Obj* self) { if (self->m_value) self->m_value = 0; }

// @f4 0x140280d40  shared/pathfinding/movement/MovementHandlerAgentAnimationDriven.cpp:120
namespace ns_MovementHandlerAgentAnimationDriven_GetAgentType {
extern int S2_MovementHandlerAgentAnimationDriven;
extern unsigned char typeString_MovementHandlerAgentAnimationDriven[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_MovementHandlerAgentAnimationDriven_QClassAgentType_typeString();

void* MovementHandlerAgentAnimationDriven_GetAgentType()
{
    if ((S2_MovementHandlerAgentAnimationDriven & 1) == 0)
    {
        S2_MovementHandlerAgentAnimationDriven = S2_MovementHandlerAgentAnimationDriven | 1;
        BSFixedString_ctor_char(typeString_MovementHandlerAgentAnimationDriven, "Animation Driven Handler Agent");
        atexit_atonexit(atexit_MovementHandlerAgentAnimationDriven_QClassAgentType_typeString);
    }
    return typeString_MovementHandlerAgentAnimationDriven;
}
}   // namespace ns_MovementHandlerAgentAnimationDriven_GetAgentType

// @f4 0x140280da0  shared/pathfinding/movement/MovementHandlerAgentAnimationDriven.cpp:128
namespace ns_MovementHandlerAgentAnimationDriven_QClassAgentType {
extern int S2_MovementHandlerAgentAnimationDriven;
extern unsigned char typeString_MovementHandlerAgentAnimationDriven[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_MovementHandlerAgentAnimationDriven_QClassAgentType_typeString();

void* MovementHandlerAgentAnimationDriven_QClassAgentType()
{
    if ((S2_MovementHandlerAgentAnimationDriven & 1) == 0)
    {
        S2_MovementHandlerAgentAnimationDriven = S2_MovementHandlerAgentAnimationDriven | 1;
        BSFixedString_ctor_char(typeString_MovementHandlerAgentAnimationDriven, "Animation Driven Handler Agent");
        atexit_atonexit(atexit_MovementHandlerAgentAnimationDriven_QClassAgentType_typeString);
    }
    return typeString_MovementHandlerAgentAnimationDriven;
}
}   // namespace ns_MovementHandlerAgentAnimationDriven_QClassAgentType

// @f4 0x140280e00  shared/pathfinding/movement/MovementHandlerAgentAnimationDriven.cpp:137
// Returns a fixed byte-sized constant.
unsigned char MovementHandlerAgentAnimationDriven_GetAgentSaveType() { return 0x82; }

// @f4 0x140280e10  shared/pathfinding/movement/MovementHandlerAgentAnimationDriven.cpp:145
// Returns a fixed flag byte.
unsigned char MovementHandlerAgentAnimationDriven_QClassAgentSaveType()
{
    return 0x82;
}

// @f4 0x140281220  shared/pathfinding/movement/MovementHandlerAgentAnimationDriven.cpp:225
// Does nothing (an empty override or callback).
void MovementHandlerAgentAnimationDriven_UpdateLargeDelta()
{
}

// @f4 0x140281230  shared/pathfinding/movement/MovementHandlerAgentAnimationDriven.cpp:233
class DispatchInterface_19 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};
class DispatchInterface_27 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface_35 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface_43 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface_51 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface_5f {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface_77 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};

uint64_t MovementHandlerAgentAnimationDriven_SaveGame(uint64_t self, uint64_t arStream)
{
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(self + 0x20);
    reinterpret_cast<DispatchInterface_19*>(arStream)->Invoke(value2);
    const float value5 = *reinterpret_cast<const float*>(self + 0x3c);
    reinterpret_cast<DispatchInterface_27*>(arStream)->Invoke(value5);
    const float value8 = *reinterpret_cast<const float*>(self + 0x40);
    reinterpret_cast<DispatchInterface_35*>(arStream)->Invoke(value8);
    const float value11 = *reinterpret_cast<const float*>(self + 0x44);
    reinterpret_cast<DispatchInterface_43*>(arStream)->Invoke(value11);
    const float value14 = *reinterpret_cast<const float*>(self + 0x48);
    reinterpret_cast<DispatchInterface_51*>(arStream)->Invoke(value14);
    const float value17 = *reinterpret_cast<const float*>(self + 0x4c);
    reinterpret_cast<DispatchInterface_5f*>(arStream)->Invoke(value17);
    const float value20 = *reinterpret_cast<const float*>(self + 0x50);
    return reinterpret_cast<DispatchInterface_77*>(arStream)->Invoke(value20);
}

// @f4 0x1402812c0  shared/pathfinding/movement/MovementHandlerAgentAnimationDriven.cpp:243
namespace ns_MovementHandlerAgentAnimationDriven_LoadGame {
// The key of the movement interface the handler switches.
class Unknown_InterfaceID;
extern const Unknown_InterfaceID IMovementMotionDrivenControl_TypeString;

// A movement interface that can be turned on and off.
class IMovementMotionDrivenControl {
public:
    virtual ~IMovementMotionDrivenControl();
    virtual void SetAnimationDriven();
    virtual void SetMotionDriven();
    virtual void SetAnimationDrivenAllowRotation();
    virtual void GetMotionDriven();
    virtual void GetAnimationDriven();
    virtual void GetAllowRotation();
    virtual void GetGraphDriven();
    virtual void SetEnabled(bool abEnabled);
};

// Where a movement agent registers with its controller.  src: RTTI (IMovementControllerRegisterInterface)
class IMovementControllerRegisterInterface {
public:
    virtual ~IMovementControllerRegisterInterface();
    virtual void RegisterInterface();
    virtual void Unknown10();
    virtual IMovementMotionDrivenControl* QueryInterface(const Unknown_InterfaceID& arID);
};



// A part of a movement controller.  src: PC_PDB_2019 MovementAgent
class MovementAgent : public BSIntrusiveRefCounted {
public:
    virtual ~MovementAgent();

    const IMovementState* pMovementState;
};

// A movement agent that handles movement.  src: PC_PDB_2019 MovementHandlerAgent
class MovementHandlerAgent : public MovementAgent, public IMovementHandlerAgent {
};

// A handle to a reference.  src: PC_PDB_2019 BSPointerHandle
template <class T>
class BSPointerHandle {
public:
    uint32_t uiHandle;
};

// How each type is read from a pathing stream.  src: f4decomp_symbols.json (BSPathingStream::Trait<float>::Read)
namespace BSPathingStream {
    template <class T>
    struct Trait;

    template <>
    struct Trait<float> {
        static bool Read(BSPathingStreamRead& arStream, float& arValue) { return arStream.ReadFloat(arValue); }
    };

    template <>
    struct Trait<NiPoint3> {
        static bool Read(BSPathingStreamRead& arStream, NiPoint3& arValue)
        {
            Trait<float>::Read(arStream, arValue.x);
            Trait<float>::Read(arStream, arValue.y);
            return Trait<float>::Read(arStream, arValue.z);
        }
    };
}

// A movement handler driven by animation.  src: PC_PDB_2019 MovementHandlerAgentAnimationDriven
class MovementHandlerAgentAnimationDriven : public MovementHandlerAgent {
public:
    // src: PC_PDB_2019 MovementHandlerAgentAnimationDriven::StateData
    struct StateData {
        enum TRANSITION_STATE {
        };

        TRANSITION_STATE eTransitionState;
        NiPoint3 vLastDelta;
        NiPoint3 vLastRotationDelta;
        NiPoint3 vThisDelta;
        NiPoint3 vThisRotationDelta;
    };

    virtual void LoadGame(BSPathingStreamRead& arStream);

    StateData State;
    IMovementControllerRegisterInterface* pRegisterInterface;
    BSPointerHandle<TESObjectREFR> hRefr;
};

// Reads the transition state and this frame's deltas; outside state 1 the switched interface is turned on again.
// src: PC_PDB_2019 0x1402812c0
void MovementHandlerAgentAnimationDriven::LoadGame(BSPathingStreamRead& arStream)
{
    uint32_t uiState;
    arStream.ReadUInt32(uiState);
    State.eTransitionState = static_cast<StateData::TRANSITION_STATE>(uiState);
    BSPathingStream::Trait<NiPoint3>::Read(arStream, State.vThisDelta);
    BSPathingStream::Trait<NiPoint3>::Read(arStream, State.vThisRotationDelta);
    if (State.eTransitionState != 1 && pRegisterInterface) {
        IMovementMotionDrivenControl* pInterface = pRegisterInterface->QueryInterface(IMovementMotionDrivenControl_TypeString);
        if (pInterface) {
            pInterface->SetEnabled(true);
        }
    }
}
}   // namespace ns_MovementHandlerAgentAnimationDriven_LoadGame

// @f4 0x140281390  bsmain/BSQueuedResourceCollection.h:216
namespace ns_MovementHandlerAgentAnimationDriven_lambda_f683f703_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool MovementHandlerAgentAnimationDriven_lambda_f683f703_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_MovementHandlerAgentAnimationDriven_lambda_f683f703_operator_call

// @f4 0x140281410  bsmain/BSQueuedResourceCollection.h:216
namespace ns_MovementHandlerAgentAnimationDriven_lambda_029f7e6b_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool MovementHandlerAgentAnimationDriven_lambda_029f7e6b_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_MovementHandlerAgentAnimationDriven_lambda_029f7e6b_operator_call

// @f4 0x1402814a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_MovementHandlerAgentAnimationDriven_lambda_cc6e57e2_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool MovementHandlerAgentAnimationDriven_lambda_cc6e57e2_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_MovementHandlerAgentAnimationDriven_lambda_cc6e57e2_operator_call

// @f4 0x1402814f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_MovementHandlerAgentAnimationDriven_lambda_cc6e57e2_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool MovementHandlerAgentAnimationDriven_lambda_cc6e57e2_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_MovementHandlerAgentAnimationDriven_lambda_cc6e57e2_helper_func_cdecl

// @f4 0x140281570  bsmain/BSQueuedResourceCollection.h:251
namespace ns_MovementHandlerAgentAnimationDriven_lambda_81038996_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool MovementHandlerAgentAnimationDriven_lambda_81038996_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_MovementHandlerAgentAnimationDriven_lambda_81038996_operator_call

// @f4 0x140281590  bsmain/BSQueuedResourceCollection.h:251
namespace ns_MovementHandlerAgentAnimationDriven_lambda_81038996_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool MovementHandlerAgentAnimationDriven_lambda_81038996_helper_func_cdecl(void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_MovementHandlerAgentAnimationDriven_lambda_81038996_helper_func_cdecl

// @f4 0x1402815d0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_MovementAgent {
// src: PC_PDB_2019 0x1402815d0
struct BSFixedString { void* data; ~BSFixedString(); };
struct Entry { BSFixedString key; void* value; void* extra; };
struct Table {
    uint8_t pad0[4];
    uint32_t count;
    uint32_t f8;
    uint32_t fc;
    uint8_t pad1[0x608];
    Entry* table;
};
void BSTScatterTableBase_KillTable_MovementAgent(Table* self, void(__cdecl* aFunctor)(BSFixedString const&, void* const&), bool abFreeMemory) {
    Table* s = self;
    Entry* p = s->table;
    if (p) {
        uint32_t n = s->count;
        if (n) {
            do {
                --n;
                if (p->extra) { aFunctor(p->key, p->value); p->extra = nullptr; p->key.~BSFixedString(); }
                p = (Entry*)((uint8_t*)p + 0x18);
            } while (n);
        }
        if (abFreeMemory) { s->count = 0; s->table = nullptr; }
    } else { s->count = 0; }
    uint32_t c = s->count; s->f8 = c; s->fc = c;
}
}   // namespace ns_BSTScatterTableBase_KillTable_MovementAgent

// @f4 0x140281680  bspathfinding/bspathingstream.h:122
namespace ns_BSPathingStreamRead_Read_NiPoint3 {
struct VTable {
    void* pTraits;
    void (*func08)(void* self, void* out);
};

struct BSPathingStreamRead {
    VTable* vtable;
};

extern "C" bool BSPathingStreamRead_Read_NiPoint3(BSPathingStreamRead* self, uint8_t* arRetVal)
{
    self->vtable->func08(self, arRetVal);
    self->vtable->func08(self, arRetVal + 4);
    self->vtable->func08(self, arRetVal + 8);
    return true;
}
}   // namespace ns_BSPathingStreamRead_Read_NiPoint3

// @f4 0x1402816c0  bspathfinding/bspathingstream.h:142
namespace ns_BSPathingStreamRead_ReadEnum_MovementHandlerAgentAnimationDriven {
// An object; slot 4 writes a 32-bit value and returns a status.
struct BSPathingStreamRead {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void* GetValue(uint32_t* value);
    void* ReadEnum(uint32_t* value);
};

// Read the source's value into `*value` (through a local) and pass its status back.
void* BSPathingStreamRead::ReadEnum(uint32_t* areRetValue)
{
    uint32_t ivalue;
    void* status = GetValue(&ivalue);
    *areRetValue = ivalue;
    return status;
}
}   // namespace ns_BSPathingStreamRead_ReadEnum_MovementHandlerAgentAnimationDriven

// @f4 0x1402816e0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_MovementHandlerAgentAnimationDrive {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntry
{
	BSFixedString m_key;           // 00
	void* m_value;                 // 08
	ScatterEntry* m_next;     // 10

	ScatterEntry(const BSFixedString& a_key, void* const& a_value, ScatterEntry* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void BSCRC32_GenerateCRC_uint64(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void BSTScatterTableKernel_ConstructEntry_MovementAgent(ScatterEntry* a_entry, ScatterEntry* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTable
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntry* m_eolPtr;   // 10

	ScatterEntry* BSTScatterTableKernel_GetNewEntry_MovementAgent(ScatterEntry* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntry* Find(ScatterEntry* a_start, const BSFixedString& a_key) const
	{
		ScatterEntry* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_MovementHandlerAgentAnimationDrive(ScatterEntry* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable::BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_MovementHandlerAgentAnimationDrive(ScatterEntry* a_entries, unsigned int auiHashValue, const BSFixedString& aKey, void* const& aValue)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntry* entry = &a_entries[auiHashValue & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntry(aKey, aValue, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntry* found = Find(entry, aKey);
			if (found) {
				found->m_value = aValue;
				inserted = true;
			} else {
				ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_MovementAgent(a_entries);
				if (freeEntry) {
					unsigned int hash;
					BSCRC32_GenerateCRC_uint64(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntry* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						BSTScatterTableKernel_ConstructEntry_MovementAgent(freeEntry, entry->m_next, aKey, aValue);
						entry->m_next = freeEntry;
					} else {
						ScatterEntry* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
						prev->m_next = freeEntry;
						BSTScatterTableKernel_ConstructEntry_MovementAgent(entry, m_eolPtr, aKey, aValue);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_MovementHandlerAgentAnimationDrive

// @f4 0x140281850  bscore/BSTScatterTable.h:1058
extern "C" {
void BSCRC32_GenerateCRC_uint64(unsigned int* outIndex, void* key, unsigned int flags);
unsigned char BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_MovementHandlerAgentAnimationDrive(void* self, void* list, unsigned int index, void* item, void* arg5, void* arg6);
void BSTScatterTableBase_Rehash_MovementAgent(void* self);
}

struct EntryOwner
{
    char pad_0[0x618];
    void* entryList_618;
};

// src: reasoned name
unsigned char ResolveEntryAndInvoke(EntryOwner* self, void** item, void* arg3, void* arg4)
{
    unsigned int slot;
    unsigned int index;
    unsigned char result;

    BSCRC32_GenerateCRC_uint64(&slot, *item, 0);
    index = slot;
    result = BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_MovementHandlerAgentAnimationDrive(self, self->entryList_618, index, item, arg3, arg4);
    while (result == 0)
    {
        BSTScatterTableBase_Rehash_MovementAgent(self);
        result = BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_MovementHandlerAgentAnimationDrive(self, self->entryList_618, index, item, arg3, arg4);
    }
    return result;
}

// @f4 0x140281900  bspathfinding/bspathingstream.h:215
struct BSPathingStreamWrite_Write_NiPoint3_Struct
{
    void** vtable;
};

typedef void (*BSPathingStreamWrite_Write_NiPoint3_VFunc)(void*, float);

extern "C" bool BSPathingStreamWrite_Write_NiPoint3(BSPathingStreamWrite_Write_NiPoint3_Struct* self, float* values)
{
    BSPathingStreamWrite_Write_NiPoint3_VFunc fn = reinterpret_cast<BSPathingStreamWrite_Write_NiPoint3_VFunc>(self->vtable[1]);
    fn(self, values[0]);
    fn = reinterpret_cast<BSPathingStreamWrite_Write_NiPoint3_VFunc>(self->vtable[1]);
    fn(self, values[1]);
    fn = reinterpret_cast<BSPathingStreamWrite_Write_NiPoint3_VFunc>(self->vtable[1]);
    fn(self, values[2]);
    return true;
}

// @f4 0x140281960  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_MovementHandlerAgentAnimationDriven {
// vtable of AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentAnimationDriven, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>
extern const void* const AutoRegisterFactory_vftable_MovementHandlerAgentAnimationDriven;
// vtable of AutoRegisterCreator<MovementHandlerAgentAnimationDriven, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>
extern const void* const AutoRegisterCreator_vftable_MovementHandlerAgentAnimationDriven;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_MovementAgent();
void BSTScatterTableBase_SetAtImpl_MovementAgent(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<MovementHandlerAgentAnimationDriven, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the MovementAgent
// factory manager, then the derived vtable is installed.
const void** AutoRegisterCreator_MovementHandlerAgentAnimationDriven(const void** creator, const BSFixedString& arIdentifier)
{
    *creator = &AutoRegisterFactory_vftable_MovementHandlerAgentAnimationDriven;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_MovementAgent(static_cast<char*>(BSTSingletonImplicit_QInstance_MovementAgent()) + 8, arIdentifier, &self);
    *creator = &AutoRegisterCreator_vftable_MovementHandlerAgentAnimationDriven;
    return creator;
}
}   // namespace ns_AutoRegisterCreator_ctor_MovementHandlerAgentAnimationDriven

// @f4 0x1402819b0  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_MovementHandlerAgentAnimationDriven {
// vtable of AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentAnimationDriven, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>
extern const void* const AutoRegisterFactory_vftable_MovementHandlerAgentAnimationDriven;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_MovementAgent();
void BSTScatterTableBase_SetAtImpl_MovementAgent(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentAnimationDriven, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>
// (constructor): registers the creator under its key with the MovementAgent factory manager.
const void** AutoRegisterFactory_MovementHandlerAgentAnimationDriven(const void** creator, const BSFixedString& aIdentifier)
{
    *creator = &AutoRegisterFactory_vftable_MovementHandlerAgentAnimationDriven;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_MovementAgent(static_cast<char*>(BSTSingletonImplicit_QInstance_MovementAgent()) + 8, aIdentifier, &self);
    return creator;
}
}   // namespace ns_AutoRegisterFactory_ctor_MovementHandlerAgentAnimationDriven

// @f4 0x140281a00  bspathfinding/MovementAgent.h:166
namespace ns_AutoRegisterMovementAgentCreator_ctor_MovementHandlerAgentAnimationDriven {
// Vtables stored into the object during construction.
extern void* AutoRegisterFactory_vftable_MovementHandlerAgentAnimationDriven;
extern void* AutoRegisterMovementAgentCreator_vftable_MovementHandlerAgentAnimationDriven;

FactoryBase* BSTSingletonImplicit_QInstance_MovementAgent(CreatorObject* object);
void BSTScatterTableBase_SetAtImpl_MovementAgent(void* subobject, void* manager, CreatorObject** owner);
void MovementAgent_RegisterSaveType(bool flag, void* manager);

// Constructs the creator: registers it with the factory manager
// under the factory vtable, then switches to the creator's own vtable and finishes the registration.
CreatorObject* AutoRegisterMovementAgentCreator_ctor_MovementHandlerAgentAnimationDriven(CreatorObject* object, void* arIdentifier, bool aucSaveType)
{
    object->vtable = &AutoRegisterFactory_vftable_MovementHandlerAgentAnimationDriven;
    CreatorObject* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_MovementAgent(object);
    BSTScatterTableBase_SetAtImpl_MovementAgent(&base->field_08, arIdentifier, &self);
    object->vtable = &AutoRegisterMovementAgentCreator_vftable_MovementHandlerAgentAnimationDriven;
    MovementAgent_RegisterSaveType(aucSaveType, arIdentifier);
    return object;
}
}   // namespace ns_AutoRegisterMovementAgentCreator_ctor_MovementHandlerAgentAnimationDriven

// @f4 0x140281b20  bscore/BSTScatterTable.h:1611
namespace ns_BSTScatterTableDefaultKVStorage_ctor_MovementAgent {
void BSFixedString_ctor_2(void*, void*, void*);

void* BSTScatterTableDefaultKVStorage_ctor_MovementAgent(void* apArg1, void* aKey, void* aValue)
{
    BSFixedString_ctor_2(apArg1, aKey, aValue);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(aValue);
    return apArg1;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_ctor_MovementAgent

// @f4 0x140281b50  bscore/BSTScatterTable.h:70
extern "C" {
void BSFixedString_ctor_2(void* dst, const void* src);
}

struct PairItem {
    const char* name;
    uint64_t val;
    uint64_t unk10;

    PairItem* BSTScatterTableEntry_ctor_MovementAgent(uint64_t a, const void* s, const uint64_t& v);
};

PairItem* PairItem::BSTScatterTableEntry_ctor_MovementAgent(uint64_t a, const void* s, const uint64_t& v) {
    BSFixedString_ctor_2(&name, s);
    val = v;
    unk10 = a;
    return this;
}

// @f4 0x140281c10  bspathfinding/movementtypes.h:70
// addr: 0x140281c10
// src: reasoned name

struct LocalV3
{
    float x;
    float y;
    float z;
};

struct LocalS
{
    float ex;
    float ey;
    float ez;
    char pad0[4];
    float speed;
};

LocalS* MovementVector_ctor(LocalS* self, int type, const LocalV3* v, float speed)
{
    self->speed = speed;
    switch (type)
    {
    case 0:
        self->ex = v->x;
        self->ey = v->y;
        self->ez = v->z;
        break;
    case 1:
        {
            __m128 vy = _mm_load_ss(&v->y);
            __m128 vx = _mm_load_ss(&v->x);
            __m128 q = _mm_sqrt_ps(_mm_add_ss(_mm_mul_ss(vx, vx), _mm_mul_ss(vy, vy)));
            self->ex = -atan2f(v->z, q.m128_f32[0]);
            self->ey = 0.0f;
            self->ez = atan2f(_mm_cvtss_f32(vx), _mm_cvtss_f32(vy));
        }
        break;
    }
    return self;
}

// @f4 0x140281cb0  shared/pathfinding/movement/MovementHandlerAgentAnimationDriven.h:90
namespace ns_MovementHandlerAgentAnimationDriven_StateData_ctor {
struct StateData;

struct StateData
{
	unsigned int eTransitionState;
	float vLastDelta_x;
	float vLastDelta_y;
	float vLastDelta_z;
	float vLastRotationDelta_x;
	float vLastRotationDelta_y;
	float vLastRotationDelta_z;
	float vThisDelta_x;
	float vThisDelta_y;
	float vThisDelta_z;
	float vThisRotationDelta_x;
	float vThisRotationDelta_y;
	float vThisRotationDelta_z;
};

extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;

StateData* MovementHandlerAgentAnimationDriven_StateData_ctor(StateData* apThis)
{
	apThis->eTransitionState = 0;
	apThis->vLastDelta_x = NiPoint3_ZERO;
	apThis->vLastDelta_y = NiPoint3_ZERO_y;
	apThis->vLastDelta_z = NiPoint3_ZERO_z;
	apThis->vLastRotationDelta_x = NiPoint3_ZERO;
	apThis->vLastRotationDelta_y = NiPoint3_ZERO_y;
	apThis->vLastRotationDelta_z = NiPoint3_ZERO_z;
	apThis->vThisDelta_x = NiPoint3_ZERO;
	apThis->vThisDelta_y = NiPoint3_ZERO_y;
	apThis->vThisDelta_z = NiPoint3_ZERO_z;
	apThis->vThisRotationDelta_x = NiPoint3_ZERO;
	float v0 = NiPoint3_ZERO_y;
	apThis->vThisRotationDelta_y = v0;
	apThis->vThisRotationDelta_z = NiPoint3_ZERO_z;
	return apThis;
}
}   // namespace ns_MovementHandlerAgentAnimationDriven_StateData_ctor

// @f4 0x140281d60
namespace ns_AutoRegisterCreator_dtor_MovementHandlerAgentAnimationDriven {
// Object whose vtable is installed here (src: RTTI IBSTCreator<MovementAgent>).
struct IBSTCreator_MovementAgent {
    const void* const* vtable;
};

// vtable of IBSTCreator<MovementAgent> (src: RTTI .?AU?$IBSTCreator@VMovementAgent@@@@)
extern const void* const IBSTCreator_MovementAgent_vftable[];

// src: RTTI (constructor of IBSTCreator<MovementAgent> with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructIBSTCreator_MovementAgent(IBSTCreator_MovementAgent* object)
{
    object->vtable = IBSTCreator_MovementAgent_vftable;
}
}   // namespace ns_AutoRegisterCreator_dtor_MovementHandlerAgentAnimationDriven

// @f4 0x140281d70
namespace ns_AutoRegisterFactory_dtor_MovementHandlerAgentAnimationDriven {
// Object whose vtable is installed here (src: RTTI IBSTCreator<MovementAgent>).
struct IBSTCreator_MovementAgent {
    const void* const* vtable;
};

// vtable of IBSTCreator<MovementAgent> (src: RTTI .?AU?$IBSTCreator@VMovementAgent@@@@)
extern const void* const IBSTCreator_MovementAgent_vftable[];

// src: RTTI (constructor of IBSTCreator<MovementAgent> with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructIBSTCreator_MovementAgent(IBSTCreator_MovementAgent* object)
{
    object->vtable = IBSTCreator_MovementAgent_vftable;
}
}   // namespace ns_AutoRegisterFactory_dtor_MovementHandlerAgentAnimationDriven

// @f4 0x140281d80
namespace ns_AutoRegisterMovementAgentCreator_dtor {
// Object whose vtable is installed here (src: RTTI IBSTCreator<MovementAgent>).
struct IBSTCreator_MovementAgent {
    const void* const* vtable;
};

// vtable of IBSTCreator<MovementAgent> (src: RTTI .?AU?$IBSTCreator@VMovementAgent@@@@)
extern const void* const IBSTCreator_MovementAgent_vftable[];

// src: RTTI (constructor of IBSTCreator<MovementAgent> with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructIBSTCreator_MovementAgent(IBSTCreator_MovementAgent* object)
{
    object->vtable = IBSTCreator_MovementAgent_vftable;
}
}   // namespace ns_AutoRegisterMovementAgentCreator_dtor

// @f4 0x140281d90
namespace ns_BSTDerivedCreator_MovementHandlerAgentAnimationDriven_MovementAgent_dtor {
// Object whose vtable is installed here (src: RTTI IBSTCreator<MovementAgent>).
struct IBSTCreator_MovementAgent {
    const void* const* vtable;
};

// vtable of IBSTCreator<MovementAgent> (src: RTTI .?AU?$IBSTCreator@VMovementAgent@@@@)
extern const void* const IBSTCreator_MovementAgent_vftable[];

// src: RTTI (constructor of IBSTCreator<MovementAgent> with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructIBSTCreator_MovementAgent(IBSTCreator_MovementAgent* object)
{
    object->vtable = IBSTCreator_MovementAgent_vftable;
}
}   // namespace ns_BSTDerivedCreator_MovementHandlerAgentAnimationDriven_MovementAgent_dtor

// @f4 0x140281da0
namespace ns_BSTFactoryManager_dtor_MovementAgent {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_dtor_MovementAgent(void*);

void BSTFactoryManager_dtor_MovementAgent(Object* apArg1)
{
    BSTScatterTableBase_dtor_MovementAgent(&apArg1->m8);
}
}   // namespace ns_BSTFactoryManager_dtor_MovementAgent

// @f4 0x140281db0  bscore/bsthashmap.h:460
namespace ns_BSTHashMap_dtor_MovementAgent {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_dtor_MovementAgent(void*);

void BSTHashMap_dtor_MovementAgent(Object* apArg1)
{
    BSTScatterTableBase_dtor_MovementAgent(&apArg1->m8);
}
}   // namespace ns_BSTHashMap_dtor_MovementAgent

// @f4 0x140281dc0  bscore/bsthashmap.h:163
namespace ns_BSTHashMapBase_dtor_MovementAgent {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_dtor_MovementAgent(void*);

void BSTHashMapBase_dtor_MovementAgent(Object* apArg1)
{
    BSTScatterTableBase_dtor_MovementAgent(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_dtor_MovementAgent

// @f4 0x140281dd0
void BSTScatterTableBase_dtor_MovementAgent();

void BSTScatterTable_dtor_MovementAgent(void)
{
    BSTScatterTableBase_dtor_MovementAgent();
    return;
}

// @f4 0x140281de0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_MovementAgent {
struct BSFixedString {
    ~BSFixedString();
};

struct ScatterEntry {
    BSFixedString key;
    uint64_t val;
    ScatterEntry* next;
};

void BSTScatterTableKernel_NoOpFunctor_MovementAgent(ScatterEntry* a_entry, uint64_t* a_val);

struct Pad64 {
    uint64_t q0, q1, q2, q3, q4, q5, q6, q7;
};

struct Pad512 {
    Pad64 b0, b1, b2, b3, b4, b5, b6, b7;
};

struct ScatterTable {
    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t unk0c;
    Pad512 p10;
    Pad512 p210;
    Pad512 p410;
    uint64_t p610;
    ScatterEntry* entries;

    void BSTScatterTableBase_dtor_MovementAgent();
};

void ScatterTable::BSTScatterTableBase_dtor_MovementAgent() {
    ScatterEntry* cur = entries;
    if (cur != nullptr) {
        uint32_t n = capacity;
        while (n != 0) {
            --n;
            if (cur->next != nullptr) {
                BSTScatterTableKernel_NoOpFunctor_MovementAgent(cur, &cur->val);
                cur->next = nullptr;
                cur->key.~BSFixedString();
            }
            ++cur;
        }
        capacity = 0;
        freeCount = 0;
        entries = nullptr;
        unk0c = 0;
    } else {
        capacity = 0;
        freeCount = 0;
        unk0c = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_MovementAgent

// @f4 0x140281f20
namespace ns_MovementHandlerAgentAnimationDriven_vector_deleting_dtor {
struct MovementHandlerAgentAnimationDrivenPrimaryBase {
    virtual ~MovementHandlerAgentAnimationDrivenPrimaryBase();
    char pad[0x10];
};

struct MovementHandlerAgentAnimationDrivenSecondaryBase {
    virtual ~MovementHandlerAgentAnimationDrivenSecondaryBase();
};

class MovementHandlerAgentAnimationDriven : public MovementHandlerAgentAnimationDrivenPrimaryBase, public MovementHandlerAgentAnimationDrivenSecondaryBase {
public:
    // src: RTTI 0x140281f20
    virtual ~MovementHandlerAgentAnimationDriven();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<MovementHandlerAgentAnimationDriven>();
}   // namespace ns_MovementHandlerAgentAnimationDriven_vector_deleting_dtor

// @f4 0x140281f30
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MovementHandlerAgentAnimationDriven {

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
//   AutoRegisterCreator<MovementHandlerAgentAnimationDriven, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementAgent>* AutoRegisterCreator_MovementHandlerAgentAnimationDriven_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* creator, uint32_t flags)
{
    creator->IBSTCreator<MovementAgent>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MovementHandlerAgentAnimationDriven

// @f4 0x140281f80
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MovementHandlerAgentAnimationDriven {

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
//   AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentAnimationDriven, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementAgent>* AutoRegisterFactory_BSTDerivedCreator_MovementHandlerAgentAnimationDriven_MovementAgent_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* object, uint32_t flags)
{
    object->IBSTCreator<MovementAgent>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MovementHandlerAgentAnimationDriven

// @f4 0x140281fd0
namespace ns_AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementHandlerAgentAnimationDriven {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_MovementAgent_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementHandlerAgentAnimationDriven(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IBSTCreator_MovementAgent_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementHandlerAgentAnimationDriven

// @f4 0x140282020
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_MovementHandlerAgentAnimationDriven {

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

// src: RTTI (BSTDerivedCreator<MovementHandlerAgentAnimationDriven, MovementAgent> vtable slot 0,
// the scalar deleting destructor; the derived destructor is empty, so only the IBSTCreator vtable store remains)
IBSTCreator<MovementAgent>* BSTDerivedCreator_MovementHandlerAgentAnimationDriven_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* creator, uint32_t flags)
{
    creator->IBSTCreator<MovementAgent>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_MovementHandlerAgentAnimationDriven

// @f4 0x140282070
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_MovementAgent {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_dtor_MovementAgent(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    BSFixedString_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_MovementAgent

// @f4 0x1402820d0
namespace ns_IBSTCreator_MovementAgent_scalar_deleting_dtor {

// Interface of a factory that creates products of one type.
template <class Product>
struct IBSTCreator
{
    virtual ~IBSTCreator() {}
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence; // 2 once the memory manager is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Deleting destructor of the movement-agent creator interface.
IBSTCreator<MovementAgent>* IBSTCreator_MovementAgent_scalar_deleting_dtor(IBSTCreator<MovementAgent>* creator, unsigned int flags)
{
    creator->IBSTCreator<MovementAgent>::~IBSTCreator();
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, creator, false);
    }
    return creator;
}
}   // namespace ns_IBSTCreator_MovementAgent_scalar_deleting_dtor

// @f4 0x140282120
namespace ns_MovementHandlerAgentAnimationDriven_scalar_deleting_dtor {
extern "C" void MovementHandlerAgent_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" char MovementHandlerAgentAnimationDriven_vftable_MovementAgent[];
extern "C" char MovementHandlerAgentAnimationDriven_vftable_IMovementHandlerAgent[];
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer[];

struct MovementHandlerAgentAnimationDriven {
    void* vtable0;
    uint64_t unk08;
    uint64_t pMovementState;
    void* vtable18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    IMovementControllerRegisterInterface* pRegisterInterface;
};

extern "C" MovementHandlerAgentAnimationDriven* MovementHandlerAgentAnimationDriven_scalar_deleting_dtor(MovementHandlerAgentAnimationDriven* self, uint32_t flags)
{
    void* vt0 = MovementHandlerAgentAnimationDriven_vftable_MovementAgent;
    uint32_t f = flags;
    void* vt18 = MovementHandlerAgentAnimationDriven_vftable_IMovementHandlerAgent;
    MovementHandlerAgentAnimationDriven* obj = self;
    self->vtable0 = vt0;
    self->vtable18 = vt18;
    if (self->pRegisterInterface != nullptr) {
        self->pRegisterInterface = nullptr;
    }
    MovementHandlerAgent_dtor(self);
    if (f & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, MemoryManager_Instance_uiinitFence ? (void*)&MemoryManager_Instance_uiinitFence : (void*)&MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, obj, false);
    }
    return obj;
}
}   // namespace ns_MovementHandlerAgentAnimationDriven_scalar_deleting_dtor

// @f4 0x1402821c0  bscore/BSTScatterTable.h:209
namespace ns_BSTScatterTableKernel_ConstructEntry_MovementAgent {
void BSFixedString_ctor_2(ChainTarget* target, void* key);

// Stores the key, links the target and copies the value the caller points at.
void BSTScatterTableKernel_ConstructEntry_MovementAgent(ChainTarget* apEntry, void* apNext, void* aKey, void** aValue)
{
    if (apEntry == 0)
        return;
    BSFixedString_ctor_2(apEntry, aKey);
    apEntry->unk08 = *aValue;
    apEntry->unk10 = apNext;
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_MovementAgent

// @f4 0x1402822b0  bssystem/bstcreatefactory.h:111
#pragma push_macro("MovementAgent_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef MovementAgent_DESTRUCTOR_DECLARED
#define MovementAgent_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_MovementHandlerAgentAnimationDriven(void*, MovementAgent* product)
{
    delete product;
}
#pragma pop_macro("MovementAgent_DESTRUCTOR_DECLARED")

// @f4 0x1402822d0  bscore/BSTScatterTable.h:211
namespace ns_BSTScatterTableKernel_DestructEntry_MovementAgent {
void BSFixedString_dtor(void*);

class TESObjectREFR {
public:
    void BSTScatterTableKernel_DestructEntry_MovementAgent();
};

void TESObjectREFR::BSTScatterTableKernel_DestructEntry_MovementAgent()
{
    *reinterpret_cast<void**>(reinterpret_cast<char*>(this) + 0x10) = nullptr;
    BSFixedString_dtor(this);
}
}   // namespace ns_BSTScatterTableKernel_DestructEntry_MovementAgent

// @f4 0x1402822e0  bspathfinding/movementtypes.h:106
namespace ns_MovementVector_GetDirection {
void MovementUtils_ComputeDirectionFromEulerAngles();

void MovementVector_GetDirection(void)
{
    MovementUtils_ComputeDirectionFromEulerAngles();
    return;
}
}   // namespace ns_MovementVector_GetDirection

// @f4 0x1402822f0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_MovementAgent {
// BSTScatterTableEntry<BSFixedString, IBSTCreator<MovementAgent>*>: one slot of the hash table.
struct BSFixedStringIBSTCreatorMovementAgentEntry {
    void* key;
    void* value;
    BSFixedStringIBSTCreatorMovementAgentEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values IBSTCreator<MovementAgent>*: the counts of a hash table.
struct BSFixedStringIBSTCreatorMovementAgentEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringIBSTCreatorMovementAgentEntry* BSTScatterTableKernel_GetNewEntry_MovementAgent(BSFixedStringIBSTCreatorMovementAgentEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringIBSTCreatorMovementAgentEntry* BSFixedStringIBSTCreatorMovementAgentEntryKernel::BSTScatterTableKernel_GetNewEntry_MovementAgent(BSFixedStringIBSTCreatorMovementAgentEntry* apTable)
{
    BSFixedStringIBSTCreatorMovementAgentEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!apTable[freeIndex].next) {
                entry = &apTable[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_MovementAgent

// @f4 0x1402823b0  bspathfinding/movementtypes.h:192
namespace ns_MovementVector_MakeVector {
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;

void MovementUtils_ComputeDirectionFromEulerAngles();

struct MovementVector {
    char unk00[0x10];
    float fSpeed;
    void MakeVector(Vector3* vector);
};

void MovementVector::MakeVector(Vector3* arRetVector)
{
    if (!(0.0f >= fSpeed))
    {
        MovementUtils_ComputeDirectionFromEulerAngles();
        float s = fSpeed;
        arRetVector->x *= s;
        arRetVector->y *= s;
        arRetVector->z *= s;
    }
    else
    {
        arRetVector->x = NiPoint3_ZERO;
        arRetVector->y = NiPoint3_ZERO_y;
        arRetVector->z = NiPoint3_ZERO_z;
    }
}
}   // namespace ns_MovementVector_MakeVector

// @f4 0x140282440  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_MovementAgent {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_MovementAgent()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_MovementAgent

// @f4 0x140282450  bspathfinding/IMovementMotionDrivenControl.h:41
namespace ns_IMovementMotionDrivenControl_QClassType {
// src: reasoned name

extern unsigned char IMovementMotionDrivenControl_TypeString[];

void* IMovementMotionDrivenControl_QClassType()
{
    return IMovementMotionDrivenControl_TypeString;
}
}   // namespace ns_IMovementMotionDrivenControl_QClassType

// @f4 0x140282460  bspathfinding/movementtypes.h:114
// Returns the object itself.
void* MovementVector_QEulerAngles(void* self) { return self; }

// @f4 0x140282470  bscore/bstsingleton.h:412
// src: PC_PDB_2019 0x140282470
// BSTSingletonImplicit<BSTFactoryManager<unsigned int,IBSTCreator<MovementAgent>,64,BSTSingletonImplicit> >::QInstance

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);


// The scatter tables' shared end-of-chain sentinel ("deadbeef").
extern char BSTScatterTableKernel_deadbeef_MovementAgent;

// src: PC_PDB_2019 (BSTFactoryManager: a BSTStaticHashMap<Key, const Creator*, N>, reduced)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    typedef FactoryMapEntry<Key, Creator> Entry;

    BSTFactoryManager() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel((Entry*)&BSTScatterTableKernel_deadbeef_MovementAgent), pEntries(0) {}
    ~BSTFactoryManager();

    uint64_t uiHashPad;                 // 00
    uint32_t uiPad08;                   // 08
    uint32_t uiCapacity;                // 0c
    uint32_t uiFree;                    // 10
    uint32_t uiGood;                    // 14
    Entry* pSentinel;                   // 18
    Entry staticEntries[N];             // 20
    Entry* pEntries;                    // 620 (N = 64)
};


typedef BSTFactoryManager<BSFixedString, IBSTCreator<MovementAgent>, 64, BSTSingletonImplicit> FactoryInstance;

extern unsigned int BSTSingletonImplicit_initBarrier_MovementAgent;
extern uint32_t BSTSingletonImplicit_local_static_guard_MovementAgent;
extern FactoryInstance BSTSingletonImplicit_instance_MovementAgent;
void atexit_BSTSingletonImplicit_instance_MovementAgent();

template <>
FactoryInstance& BSTSingletonImplicit<FactoryInstance>::QInstance()
{
    struct SpinCounter { unsigned int uiCount; };
    unsigned int uiBarrier = BSTSingletonImplicit_initBarrier_MovementAgent;
    if (uiBarrier != 2)
    {
        uiBarrier = (unsigned int)_InterlockedCompareExchange((long*)&BSTSingletonImplicit_initBarrier_MovementAgent, 1, 0);
        if (uiBarrier == 1)
        {
            SpinCounter spin = { 0 };
            do
            {
                if (spin.uiCount < 10000)
                {
                    ++spin.uiCount;
                    Sleep(0);
                }
                else
                {
                    Sleep(1);
                }
                uiBarrier = BSTSingletonImplicit_initBarrier_MovementAgent;
            } while (uiBarrier == 1);
        }
    }

    if (!(BSTSingletonImplicit_local_static_guard_MovementAgent & 1))
    {
        BSTSingletonImplicit_local_static_guard_MovementAgent |= 1;
        new (&BSTSingletonImplicit_instance_MovementAgent) FactoryInstance;
        atexit(atexit_BSTSingletonImplicit_instance_MovementAgent);
    }

    if (uiBarrier == 0)
    {
        _mm_mfence();
        BSTSingletonImplicit_initBarrier_MovementAgent = 2;
    }
    return BSTSingletonImplicit_instance_MovementAgent;
}

// @f4 0x1402825d0  bspathfinding/bspathingstreamhelper.h:321
namespace ns_BSPathingStream_Trait_NiPoint3_Read {
struct VTable {
    void* pTraits;
    void (*func08)(void* self, void* out);
};

struct BSPathingStreamRead {
    VTable* vtable;
};

extern "C" bool BSPathingStream_Trait_NiPoint3_Read(BSPathingStreamRead* arStream, uint8_t* arRetVal)
{
    arStream->vtable->func08(arStream, arRetVal);
    arStream->vtable->func08(arStream, arRetVal + 4);
    arStream->vtable->func08(arStream, arRetVal + 8);
    return true;
}
}   // namespace ns_BSPathingStream_Trait_NiPoint3_Read

// @f4 0x140282610  bssystem/bstfactory.h:100
namespace ns_BSTFactoryManager_RegisterFactory_MovementAgent {
struct Arg;

// An object with a member at +0x08.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[8];
    Member member;

    bool BSTFactoryManager_RegisterFactory_MovementAgent(Arg* first, Arg* second);
};

void BSTScatterTableBase_SetAtImpl_MovementAgent(Member* member, Arg* first, Arg** second);

// Hands both arguments to the member; always succeeds.
bool Holder::BSTFactoryManager_RegisterFactory_MovementAgent(Arg* arName, Arg* apFactory)
{
    BSTScatterTableBase_SetAtImpl_MovementAgent(&member, arName, &apFactory);
    return true;
}
}   // namespace ns_BSTFactoryManager_RegisterFactory_MovementAgent

// @f4 0x140282630  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_MovementAgent {
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);
extern void BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_MovementHandlerAgentAnimationDrive_2(void* table, void* entries, uint32_t hash, void* entry);

void BSTScatterTableBase_Rehash_MovementAgent(void* self)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t oldCap = *reinterpret_cast<uint32_t*>(base + 4);
    uint8_t* oldEntries = *reinterpret_cast<uint8_t**>(base + 0x618);
    uint32_t newCap = (oldCap != 0) ? (oldCap * 2) : 0x40;
    uint8_t* newEntries = base + 0x18;
    *reinterpret_cast<uint32_t*>(base + 4) = newCap;
    *reinterpret_cast<uint32_t*>(base + 8) = newCap;
    *reinterpret_cast<uint8_t**>(base + 0x618) = newEntries;
    *reinterpret_cast<uint32_t*>(base + 0xc) = newCap;
    if (newEntries != nullptr && newCap != 0) {
        uint8_t* p = newEntries + 0x10;
        uint32_t n = newCap;
        do {
            *reinterpret_cast<void**>(p) = nullptr;
            p += 0x18;
            --n;
        } while (n != 0);
    }
    if (oldEntries != nullptr && oldCap != 0) {
        uint32_t n = oldCap;
        do {
            --n;
            if (*reinterpret_cast<void**>(oldEntries + 0x10) != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, *reinterpret_cast<uint64_t*>(oldEntries), 0);
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_MovementHandlerAgentAnimationDrive_2(self, *reinterpret_cast<void**>(base + 0x618), hash, oldEntries);
            }
            oldEntries += 0x18;
        } while (n != 0);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_MovementAgent

// @f4 0x1402826f0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_MovementHandlerAgentAnimationDrive_2 {
extern HashEntry* BSTScatterTableKernel_GetNewEntry_MovementAgent(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_MovementHandlerAgentAnimationDrive_2(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const HashEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_MovementAgent(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_MovementHandlerAgentAnimationDrive_2

// @f4 0x140282840  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_MovementHandlerAgentAnimationDri_2 {
struct IBSTCreator;

struct BSTScatterTableBase_282840
{
    uint8_t pad0[0x618];
    void* entries;
};

extern "C" void BSCRC32_GenerateCRC_uint64(unsigned int* hash, const void* key, unsigned int seed);
extern "C" bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_MovementHandlerAgentAnimationDrive(void* table, void* entries, unsigned int hash, const void* key,
                              const void* value, NoOpPreviousValueFunctor* functor);
extern "C" void BSTScatterTableBase_Rehash_MovementAgent(void* table);

// src: PC_PDB_2019 0x140282840
void BSTScatterTableBase_282840_SetAtImpl(BSTScatterTableBase_282840* table, const BSFixedString* aKey,
                                          IBSTCreator const* const* aValue)
{
    unsigned int hashOut;
    BSCRC32_GenerateCRC_uint64(&hashOut, *(const void**)aKey, 0);
    unsigned int hash = hashOut;
    NoOpPreviousValueFunctor functor;
    if (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_MovementHandlerAgentAnimationDrive(table, table->entries, hash, aKey, aValue, &functor)) {
        do {
            BSTScatterTableBase_Rehash_MovementAgent(table);
        } while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_MovementHandlerAgentAnimationDrive(table, table->entries, hash, aKey, aValue, &functor));
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_MovementHandlerAgentAnimationDri_2

// @f4 0x1402828d0  bspathfinding/movementtypes.h:148
namespace ns_MovementVector_SetDirection {
// src: PC_PDB_2019 layout of MovementVector
class __declspec(align(16)) NiPoint3A : public NiPoint3
{
};

// src: PC_PDB_2019 0x1402828d0
class MovementVector
{
public:
    void SetDirection(const NiPoint3& arDirection);

private:
    NiPoint3A EulerAngles;
    float fSpeed;
};

// src: PC_PDB_2019 0x1402828d0
void MovementVector::SetDirection(const NiPoint3& arDirection)
{
    // Q14: Save the horizontal components in this order before computing the angles.
    const __m128 y = _mm_load_ss(&arDirection.y);
    const __m128 x = _mm_load_ss(&arDirection.x);
    const __m128 xSquared = _mm_mul_ss(x, x);
    const __m128 ySquared = _mm_mul_ss(y, y);
    const float horizontalLength = _mm_cvtss_f32(_mm_sqrt_ps(_mm_add_ss(xSquared, ySquared)));
    const float pitch = -atan2f(arDirection.z, horizontalLength);
    EulerAngles.y = 0.0f;
    EulerAngles.x = pitch;
    EulerAngles.z = atan2f(_mm_cvtss_f32(x), _mm_cvtss_f32(y));
}
}   // namespace ns_MovementVector_SetDirection

// @f4 0x140282940  bspathfinding/movementtypes.h:185
namespace ns_MovementVector_SetDirectionAndSpeed_MovementHandlerAgentAnimationDriven {
extern "C" float atan2f(float, float);

class __declspec(align(16)) NiPoint3A : public NiPoint3 {};

class MovementVector {
public:
    void SetDirectionAndSpeed(const NiPoint3& arDirectionAndSpeed);
    NiPoint3A EulerAngles;
    float fSpeed;
};

// src: PC_PDB_2019 0x140282940
void MovementVector::SetDirectionAndSpeed(const NiPoint3& arDirectionAndSpeed) {
    const __m128 vx = _mm_load_ss(&arDirectionAndSpeed.x);
    const __m128 vy = _mm_load_ss(&arDirectionAndSpeed.y);
    const __m128 vz = _mm_load_ss(&arDirectionAndSpeed.z);
    const __m128 planarSquared = _mm_add_ss(_mm_mul_ss(vx, vx), _mm_mul_ss(vy, vy));
    fSpeed = _mm_cvtss_f32(_mm_sqrt_ps(_mm_add_ss(planarSquared, _mm_mul_ss(vz, vz))));

    // Q14: Read y before x and keep the horizontal length in a scalar temporary.
    const __m128 y = _mm_load_ss(&arDirectionAndSpeed.y);
    const __m128 x = _mm_load_ss(&arDirectionAndSpeed.x);
    const float z = arDirectionAndSpeed.z;
    const __m128 horizontalSquared = _mm_add_ss(_mm_mul_ss(x, x), _mm_mul_ss(y, y));
    const float horizontal = _mm_cvtss_f32(_mm_sqrt_ps(horizontalSquared));
    EulerAngles.x = -atan2f(z, horizontal);
    EulerAngles.y = 0.0f;
    EulerAngles.z = atan2f(_mm_cvtss_f32(x), _mm_cvtss_f32(y));
}
}   // namespace ns_MovementVector_SetDirectionAndSpeed_MovementHandlerAgentAnimationDriven

// @f4 0x140282a50  bspathfinding/bspathingstreamhelper.h:314
class FloatWriter
{
public:
    virtual ~FloatWriter();
    virtual void WriteFloat(float value);
};

bool BSPathingStream_Trait_NiPoint3_Write(FloatWriter* writer, const Vector3& vector)
{
    writer->WriteFloat(vector.x);
    writer->WriteFloat(vector.y);
    writer->WriteFloat(vector.z);
    return true;
}

// @f4 0x1429be760  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MovementHandlerAgentAnimationDriven {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MovementHandlerAgentAnimationDriven();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MovementHandlerAgentAnimationDriven() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MovementHandlerAgentAnimationDriven);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MovementHandlerAgentAnimationDriven

// @f4 0x1429be790  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MovementHandlerAgentAnimationDriven {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MovementHandlerAgentAnimationDriven;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MovementHandlerAgentAnimationDriven(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MovementHandlerAgentAnimationDriven);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MovementHandlerAgentAnimationDriven

// @f4 0x1429be7a0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MovementHandlerAgentAnimationDriven {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MovementHandlerAgentAnimationDriven;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MovementHandlerAgentAnimationDriven(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MovementHandlerAgentAnimationDriven);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MovementHandlerAgentAnimationDriven

// @f4 0x1429be7b0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_MovementHandlerAgentAnimationDriven {
extern float DEG_1_MovementHandlerAgentAnimationDriven;
extern float real_41700000;
extern float DEG_15_MovementHandlerAgentAnimationDriven;

void init_DEG_15_MovementHandlerAgentAnimationDriven()
{
	DEG_15_MovementHandlerAgentAnimationDriven = real_41700000 * DEG_1_MovementHandlerAgentAnimationDriven;
}
}   // namespace ns_init_DEG_15_MovementHandlerAgentAnimationDriven

// @f4 0x1429be7d0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_MovementHandlerAgentAnimationDriven {
extern float DEG_TO_RAD_MovementHandlerAgentAnimationDriven;
extern float DEG_1_MovementHandlerAgentAnimationDriven;

void init_DEG_1_MovementHandlerAgentAnimationDriven()
{
    DEG_1_MovementHandlerAgentAnimationDriven = DEG_TO_RAD_MovementHandlerAgentAnimationDriven;
}
}   // namespace ns_init_DEG_1_MovementHandlerAgentAnimationDriven

// @f4 0x1429be7f0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_MovementHandlerAgentAnimationDriven[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_MovementHandlerAgentAnimationDriven()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_MovementHandlerAgentAnimationDriven, 0);
}

// @f4 0x1429be920  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementHandlerAgentAnimationDriven {
extern float DEG_15_MovementHandlerAgentAnimationDriven;
extern float fMaxAngleToConsiderForwardC_MovementHandlerAgentAnimationDriven;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementHandlerAgentAnimationDriven()
{
    fMaxAngleToConsiderForwardC_MovementHandlerAgentAnimationDriven = DEG_15_MovementHandlerAgentAnimationDriven;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementHandlerAgentAnimationDriven

// @f4 0x1429be940  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_MovementHandlerAgentAnimationDriven {
extern float DEG_1_MovementHandlerAgentAnimationDriven;
extern float fSmallAngleS_MovementHandlerAgentAnimationDriven;

void init_Movement_Constants_fSmallAngleS_MovementHandlerAgentAnimationDriven()
{
    fSmallAngleS_MovementHandlerAgentAnimationDriven = DEG_1_MovementHandlerAgentAnimationDriven;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_MovementHandlerAgentAnimationDriven

// @f4 0x1429be960  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MovementHandlerAgentAnimationDriven {
extern float DEG_1_MovementHandlerAgentAnimationDriven;
extern float fSmallAngleSpeedS_MovementHandlerAgentAnimationDriven;

void init_Movement_Constants_fSmallAngleSpeedS_MovementHandlerAgentAnimationDriven()
{
    fSmallAngleSpeedS_MovementHandlerAgentAnimationDriven = DEG_1_MovementHandlerAgentAnimationDriven;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MovementHandlerAgentAnimationDriven

// @f4 0x142b61760
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MovementHandlerAgentAnimationDriven {
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    volatile long referenceCountAndFlags;
};

struct ObjectHandleSlot {
    BSHandleRefObject* object;
    uint64_t handleState;
};

const int objectHandleSlotCount = 1 << 21;
extern ObjectHandleSlot BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[objectHandleSlotCount];

// src: reasoned name from releasing every object reference in the global handle table.
void ReleaseObjectHandleTable()
{
    const long referenceCountMask = 0x3ff;
    int remaining = objectHandleSlotCount - 1;
    ObjectHandleSlot* slot = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + objectHandleSlotCount;
    do {
        BSHandleRefObject* object = (--slot)->object;
        if (object && (_InterlockedDecrement(&object->referenceCountAndFlags) & referenceCountMask) == 0) {
            object->DeleteThis();
        }
    } while (--remaining >= 0);
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MovementHandlerAgentAnimationDriven

// @f4 0x142b617c0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MovementHandlerAgentAnimationDriven {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MovementHandlerAgentAnimationDriven()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MovementHandlerAgentAnimationDriven

// @f4 0x142b617d0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MovementHandlerAgentAnimationDriven {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MovementHandlerAgentAnimationDriven()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MovementHandlerAgentAnimationDriven

// @f4 0x142b617e0
namespace ns_atexit_autoRegisterMovementHandlerAgentAnimationDriven {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_MovementAgent_vftable;
extern void* autoRegisterMovementHandlerAgentAnimationDriven;

void atexit_autoRegisterMovementHandlerAgentAnimationDriven()
{
    autoRegisterMovementHandlerAgentAnimationDriven = &IBSTCreator_MovementAgent_vftable;
}
}   // namespace ns_atexit_autoRegisterMovementHandlerAgentAnimationDriven

// @f4 0x142b617f0
namespace ns_atexit_BSTSingletonImplicit_instance_MovementAgent {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char instance_at_8_MovementHandlerAgentAnimationDriven;
void BSTScatterTableBase_dtor_MovementAgent(void *object);

void atexit_BSTSingletonImplicit_instance_MovementAgent() { BSTScatterTableBase_dtor_MovementAgent(&instance_at_8_MovementHandlerAgentAnimationDriven); }
}   // namespace ns_atexit_BSTSingletonImplicit_instance_MovementAgent

// @f4 0x142b61800
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char typeString_MovementHandlerAgentAnimationDriven;
void BSFixedString_dtor(void *object);

void atexit_MovementHandlerAgentAnimationDriven_QClassAgentType_typeString() { BSFixedString_dtor(&typeString_MovementHandlerAgentAnimationDriven); }
