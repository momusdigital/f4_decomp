// Functions of shared/pathfinding/movement/MovementHandlerAgentGraphDrivenAnimationDriven in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include <intrin.h>
#include <new>
#include <stdlib.h>
#include "NiPoint3.h"
#include <math.h>
#include <xmmintrin.h>
#include "MemoryManager.h"
#include <emmintrin.h>
#include "BSSpinLock.h"
#include <stdint.h>
#include "BSTArray.h"
#include "shared/BSPathingStreamRead.h"
#include "shared/FixedString.h"
#include "shared/IMovementHandlerAgent.h"
#include "shared/ManagedObject.h"
#include "shared/PolymorphicObject.h"
#include "BSPointerHandle.h"
#include "IMovementState.h"
#include "TESObjectREFR.h"
#include "BSFixedString.h"
#include "shared/MovementAgent.h"
#include "shared/BSTDerivedCreator.h"

// @f4 0x140282b10  shared/pathfinding/movement/MovementHandlerAgentGraphDrivenAnimationDriven.cpp:32
namespace ns_MovementHandlerAgentGraphDrivenAnimationDriven_ctor {
struct MovementHandlerAgentGraphDrivenAnimationDriven
{
	void** pVtable;
	char pad08[0x10];
	void** pVtable18;
	unsigned int u20;
	char pad24[0x4];
	unsigned __int64 u28;
	unsigned int u30;
};
extern void* MovementHandlerAgentGraphDrivenAnimationDriven_vftable_MovementAgent[];
void MovementHandlerAgent_ctor(MovementHandlerAgentGraphDrivenAnimationDriven* apThis);
extern void* MovementHandlerAgentGraphDrivenAnimationDriven_vftable_IMovementHandlerAgent[];

MovementHandlerAgentGraphDrivenAnimationDriven* MovementHandlerAgentGraphDrivenAnimationDriven_ctor(MovementHandlerAgentGraphDrivenAnimationDriven* apThis)
{
	MovementHandlerAgent_ctor(apThis);
	apThis->pVtable = MovementHandlerAgentGraphDrivenAnimationDriven_vftable_MovementAgent;
	apThis->pVtable18 = MovementHandlerAgentGraphDrivenAnimationDriven_vftable_IMovementHandlerAgent;
	apThis->u20 = 0;
	apThis->u28 = 0;
	apThis->u30 = 0;
	return apThis;
}
}   // namespace ns_MovementHandlerAgentGraphDrivenAnimationDriven_ctor

// @f4 0x140282b80  shared/pathfinding/movement/MovementHandlerAgentGraphDrivenAnimationDriven.cpp:43
namespace ns_MovementHandlerAgentGraphDrivenAnimationDriven_Activate {
template <uint32_t A, uint32_t B>
class BSUntypedPointerHandle {
public:
    uint32_t handle;
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& o) : handle(o.handle) {}
};


class TESObjectREFR {
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> GetHandle();
};

class TESForm {
public:
    virtual void V0(); virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent();
    virtual void InitComponent(); virtual void V5(); virtual void V6(); virtual void InitializeData();
    virtual void ClearData(); virtual void Load(); virtual void LoadPartial(); virtual void LoadEdit();
    virtual void CreateDuplicateForm(); virtual void AddChange(); virtual void RemoveChange(); virtual void FindInFileFast();
    virtual void CheckSaveGame(); virtual void SaveGame(); virtual void LoadGame(); virtual void InitLoadGame();
    virtual void FinishLoadGame(); virtual void Revert(); virtual void InitItemImpl(); virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile(); virtual void GetSavedFormType(); virtual void GetFormDetailedString(); virtual void GetKnown();
    virtual void GetRandomAnim(); virtual void GetPlayable(); virtual void IsHeadingMarker(); virtual void IsHeadtrackMarker();
    virtual void GetDangerous(); virtual void QHasCurrents(); virtual void GetObstacle(); virtual void QIsLODLandObject();
    virtual void GetOnLocalMap(); virtual void GetMustUpdate(); virtual void SetOnLocalMap(); virtual void GetIgnoredBySandbox();
    virtual void SetDelete(); virtual void SetAltered(); virtual void SaveObjectBound(); virtual void LoadObjectBound();
    virtual void SavePreviewTransform(); virtual void LoadPreviewTransform(); virtual void IsBoundObject(); virtual void IsObject();
    virtual void IsMagicItem(); virtual void IsWater(); virtual void V50();
    virtual TESObjectREFR* AsReference();

    static TESForm* GetFormByNumericID(uint32_t id);
};

class IMovementMotionDrivenControl {
public:
    virtual void V0(); virtual void SetAnimationDriven(); virtual void SetMotionDriven(); virtual void SetAnimationDrivenAllowRotation();
    virtual void GetMotionDriven(); virtual void GetAnimationDriven(); virtual void GetAllowRotation(); virtual void GetGraphDriven();
    virtual void Reset(uint32_t arg);
};

class IMovementControllerRegisterInterface {
public:
    virtual void V0(); virtual void RegisterInterface(); virtual void V2();
    virtual IMovementMotionDrivenControl* Find(void* key);
};

class IMovementState {
public:
    virtual void V0();
    virtual uint32_t GetFormID();
};

extern "C" char IMovementMotionDrivenControl_TypeString[];
extern "C" BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle_21_5_hNull;

struct MovementHandlerAgentGraphDrivenAnimationDriven {
    uint8_t pad00[0x10];
    IMovementState* provider;
    uint8_t pad18[8];
    uint32_t state20;
    uint32_t pad24;
    IMovementControllerRegisterInterface* container28;
    BSUntypedPointerHandle<21, 5> handle30;
};

void MovementHandlerAgentGraphDrivenAnimationDriven_Activate(MovementHandlerAgentGraphDrivenAnimationDriven* self) {
    self->state20 = 0;
    if (self->container28) {
        IMovementMotionDrivenControl* sub = self->container28->Find(IMovementMotionDrivenControl_TypeString);
        if (sub) {
            sub->Reset(0);
            self->state20 = 1;
        }
    }
    uint32_t formId = self->provider->GetFormID();
    TESForm* form = TESForm::GetFormByNumericID(formId);
    TESObjectREFR* refr = nullptr;
    self->handle30 = (form && (refr = form->AsReference()) != nullptr)
                         ? static_cast<BSUntypedPointerHandle<21, 5>>(refr->GetHandle())
                         : BSUntypedPointerHandle_21_5_hNull;
}
}   // namespace ns_MovementHandlerAgentGraphDrivenAnimationDriven_Activate

// @f4 0x140282c30  shared/pathfinding/movement/MovementHandlerAgentGraphDrivenAnimationDriven.cpp:63
namespace ns_MovementHandlerAgentGraphDrivenAnimationDriven_Deactivate {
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

struct MovementHandlerAgentGraphDrivenAnimationDriven {
    char base[0x20];
    unsigned int mode;
    IMovementControllerRegisterInterface* graph;
};

void MovementHandlerAgentGraphDrivenAnimationDriven_Deactivate(MovementHandlerAgentGraphDrivenAnimationDriven* handler)
{
    if (handler->mode == 1) {
        if (handler->graph) {
            IMovementMotionDrivenControl* control = handler->graph->FindControl(&IMovementMotionDrivenControl_TypeString);
            if (control)
                control->SetActive(true);
        }
    }
    handler->mode = 0;
}
}   // namespace ns_MovementHandlerAgentGraphDrivenAnimationDriven_Deactivate

// @f4 0x140282c90  shared/pathfinding/movement/MovementHandlerAgentGraphDrivenAnimationDriven.cpp:76
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void MovementHandlerAgentGraphDrivenAnimationDriven_RegisterWithController(UnkObject* self, void* value) {
    self->unk28 = value;
}

// @f4 0x140282ca0  shared/pathfinding/movement/MovementHandlerAgentGraphDrivenAnimationDriven.cpp:83
struct Obj {
    char m_pad_0x0[0x28];
    void* m_value;
};

void MovementHandlerAgentGraphDrivenAnimationDriven_UnregisterWithController(Obj* self) { self->m_value = 0; }

// @f4 0x140282cb0  shared/pathfinding/movement/MovementHandlerAgentGraphDrivenAnimationDriven.cpp:90
namespace ns_MovementHandlerAgentGraphDrivenAnimationDriven_GetAgentType {
extern uint32_t S2_MovementHandlerAgentGraphDrivenAnimation;
extern FixedString typeString_MovementHandlerAgentGraphDrivenAnimation;

void BSFixedString_ctor_char(FixedString* string, const char* text);
int atexit_atonexit(void (*function)());
void atexit_MovementHandlerAgentGraphDrivenAnimationDriven_QClassAgentType_typeString();

// The handler agent name, built on first use and released at exit.
const FixedString* MovementHandlerAgentGraphDrivenAnimationDriven_GetAgentType()
{
    if (!(S2_MovementHandlerAgentGraphDrivenAnimation & 1))
    {
        S2_MovementHandlerAgentGraphDrivenAnimation |= 1;
        BSFixedString_ctor_char(&typeString_MovementHandlerAgentGraphDrivenAnimation, "Graph Driven Animation Driven Handler Agent");
        atexit_atonexit(atexit_MovementHandlerAgentGraphDrivenAnimationDriven_QClassAgentType_typeString);
    }
    return &typeString_MovementHandlerAgentGraphDrivenAnimation;
}
}   // namespace ns_MovementHandlerAgentGraphDrivenAnimationDriven_GetAgentType

// @f4 0x140282d10  shared/pathfinding/movement/MovementHandlerAgentGraphDrivenAnimationDriven.cpp:97
namespace ns_MovementHandlerAgentGraphDrivenAnimationDriven_QClassAgentType {
struct StringEntry;

extern FixedString typeString_MovementHandlerAgentGraphDrivenAnimation;
extern uint32_t S2_MovementHandlerAgentGraphDrivenAnimation;

void BSFixedString_ctor_char(FixedString* name, const char* text);
int atexit_atonexit(void (*cleanup)());
void atexit_MovementHandlerAgentGraphDrivenAnimationDriven_QClassAgentType_typeString();

FixedString* MovementHandlerAgentGraphDrivenAnimationDriven_QClassAgentType()
{
    if (!(S2_MovementHandlerAgentGraphDrivenAnimation & 1))
    {
        S2_MovementHandlerAgentGraphDrivenAnimation |= 1;
        BSFixedString_ctor_char(&typeString_MovementHandlerAgentGraphDrivenAnimation, "Graph Driven Animation Driven Handler Agent");
        atexit_atonexit(atexit_MovementHandlerAgentGraphDrivenAnimationDriven_QClassAgentType_typeString);
    }
    return &typeString_MovementHandlerAgentGraphDrivenAnimation;
}
}   // namespace ns_MovementHandlerAgentGraphDrivenAnimationDriven_QClassAgentType

// @f4 0x140282d70  shared/pathfinding/movement/MovementHandlerAgentGraphDrivenAnimationDriven.cpp:105
// Graph-driven, animation-driven movement agent handler (RTTI).
class MovementHandlerAgentGraphDrivenAnimationDriven
{
public:
    virtual unsigned char GetAgentSaveType();
};

// Movement agent type code reported by this handler.
unsigned char MovementHandlerAgentGraphDrivenAnimationDriven::GetAgentSaveType()
{
    return 0x83;
}

// @f4 0x140282d80  shared/pathfinding/movement/MovementHandlerAgentGraphDrivenAnimationDriven.cpp:112
// Returns a fixed byte value.
unsigned char MovementHandlerAgentGraphDrivenAnimationDriven_QClassAgentSaveType() { return 0x83; }

// @f4 0x140282ea0  shared/pathfinding/movement/MovementHandlerAgentGraphDrivenAnimationDriven.cpp:146
// Does nothing (an empty override or callback).
void MovementHandlerAgentGraphDrivenAnimationDriven_UpdateLargeDelta()
{
}

// @f4 0x140282eb0  shared/pathfinding/movement/MovementHandlerAgentGraphDrivenAnimationDriven.cpp:153
struct SourceObject
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
};

struct TargetObject
{
    void** vtable;
};

void MovementHandlerAgentGraphDrivenAnimationDriven_SaveGame(SourceObject* source, TargetObject* target)
{
    ((void (*)(TargetObject*, uint32_t))target->vtable[4])(target, source->unk20);
}

// @f4 0x140282ed0  shared/pathfinding/movement/MovementHandlerAgentGraphDrivenAnimationDriven.cpp:160
namespace ns_MovementHandlerAgentGraphDrivenAnimationDriven_LoadGame {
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

// A movement handler driven by the animation graph.  src: PC_PDB_2019 MovementHandlerAgentGraphDrivenAnimationDriven
class MovementHandlerAgentGraphDrivenAnimationDriven : public MovementHandlerAgent {
public:
    // src: PC_PDB_2019 MovementHandlerAgentGraphDrivenAnimationDriven::StateData
    struct StateData {
        enum TRANSITION_STATE {
        };

        void Read(BSPathingStreamRead& arStream)
        {
            uint32_t uiState;
            arStream.ReadUInt32(uiState);
            eTransitionState = static_cast<TRANSITION_STATE>(uiState);
        }

        TRANSITION_STATE eTransitionState;
    };

    virtual void LoadGame(BSPathingStreamRead& arStream);

    StateData State;
    IMovementControllerRegisterInterface* pRegisterInterface;
    BSPointerHandle<TESObjectREFR> hRefr;
};

// Reads the transition state; outside state 1 the switched interface is turned on again.  src: PC_PDB_2019 0x140282ed0
void MovementHandlerAgentGraphDrivenAnimationDriven::LoadGame(BSPathingStreamRead& arStream)
{
    State.Read(arStream);
    if (State.eTransitionState != 1 && pRegisterInterface) {
        IMovementMotionDrivenControl* pInterface = pRegisterInterface->QueryInterface(IMovementMotionDrivenControl_TypeString);
        if (pInterface) {
            pInterface->SetEnabled(true);
        }
    }
}
}   // namespace ns_MovementHandlerAgentGraphDrivenAnimationDriven_LoadGame

// @f4 0x140282f40  bsmain/BSQueuedResourceCollection.h:216
namespace ns_MovementHandlerAgentGraphDrivenAnimation_lambda_d759a514_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool MovementHandlerAgentGraphDrivenAnimation_lambda_d759a514_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_MovementHandlerAgentGraphDrivenAnimation_lambda_d759a514_operator_call

// @f4 0x140282fc0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_MovementHandlerAgentGraphDrivenAnimation_lambda_a654efd8_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool MovementHandlerAgentGraphDrivenAnimation_lambda_a654efd8_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_MovementHandlerAgentGraphDrivenAnimation_lambda_a654efd8_operator_call

// @f4 0x140283050  bsmain/BSQueuedResourceCollection.h:251
namespace ns_MovementHandlerAgentGraphDrivenAnimation_lambda_f54a845f_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool MovementHandlerAgentGraphDrivenAnimation_lambda_f54a845f_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_MovementHandlerAgentGraphDrivenAnimation_lambda_f54a845f_operator_call

// @f4 0x1402830a0  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool MovementHandlerAgentGraphDrivenAnimation_lambda_f54a845f_helper_func_cdecl(ManagedObject* const& object)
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

// @f4 0x140283120  bsmain/BSQueuedResourceCollection.h:251
namespace ns_MovementHandlerAgentGraphDrivenAnimation_lambda_5edcf983_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool MovementHandlerAgentGraphDrivenAnimation_lambda_5edcf983_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_MovementHandlerAgentGraphDrivenAnimation_lambda_5edcf983_operator_call

// @f4 0x140283140  bsmain/BSQueuedResourceCollection.h:251
namespace ns_MovementHandlerAgentGraphDrivenAnimation_lambda_5edcf983_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool MovementHandlerAgentGraphDrivenAnimation_lambda_5edcf983_helper_func_cdecl(void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_MovementHandlerAgentGraphDrivenAnimation_lambda_5edcf983_helper_func_cdecl

// @f4 0x140283170  bspathfinding/bspathingstream.h:142
// An object; slot 4 writes a 32-bit value and returns a status.
struct Source {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void* GetValue(uint32_t* value);
};

// Read the source's value into `*value` (through a local) and pass its status back.
void* BSPathingStreamRead_ReadEnum_MovementHandlerAgentGraphDrivenAnimationDriven(Source* source, uint32_t* value)
{
    uint32_t result;
    void* status = source->GetValue(&result);
    *value = result;
    return status;
}

// @f4 0x1402831a0  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_MovementHandlerAgentGraphDrivenAnimationDriven {
class MovementHandlerAgentGraphDrivenAnimationDriven;


template <class Key, class Product, int Buckets>
class BSTCreateFactoryManager
{
public:
    class FactoryMap
    {
    public:
        void BSTScatterTableBase_SetAtImpl_MovementAgent(const Key& key, void* const& factory);
    };

    static BSTCreateFactoryManager* BSTSingletonImplicit_QInstance_MovementAgent();

    void* vtable;
    FactoryMap factories;
};

template <class Creator, class Manager>
class AutoRegisterFactory
{
public:
    virtual ~AutoRegisterFactory() {}

    AutoRegisterFactory(const BSFixedString& key)
    {
        void* factory = this;
        Manager::BSTSingletonImplicit_QInstance_MovementAgent()->factories.BSTScatterTableBase_SetAtImpl_MovementAgent(key, factory);
    }
};

template <class Product, class Manager>
class AutoRegisterCreator : public AutoRegisterFactory<BSTDerivedCreator<Product, MovementAgent>, Manager>
{
public:
    AutoRegisterCreator(const BSFixedString& key)
        : AutoRegisterFactory<BSTDerivedCreator<Product, MovementAgent>, Manager>(key)
    {
    }

    AutoRegisterCreator* AutoRegisterCreator_ctor_MovementHandlerAgentGraphDrivenAnimationDriven(const BSFixedString& key);
};

typedef AutoRegisterCreator<MovementHandlerAgentGraphDrivenAnimationDriven,
    BSTCreateFactoryManager<BSFixedString, MovementAgent, 64> > GraphDrivenMovementCreator;

template <>
GraphDrivenMovementCreator* GraphDrivenMovementCreator::AutoRegisterCreator_ctor_MovementHandlerAgentGraphDrivenAnimationDriven(const BSFixedString& arIdentifier)
{
    this->AutoRegisterCreator::AutoRegisterCreator(arIdentifier);
    return this;
}
}   // namespace ns_AutoRegisterCreator_ctor_MovementHandlerAgentGraphDrivenAnimationDriven

// @f4 0x1402831f0  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_MovementHandlerAgentGraphDrivenAnimationDriven {
// vtable of AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentGraphDrivenAnimationDriven, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>
extern const void* const AutoRegisterFactory_vftable_MovementHandlerAgentGraphDrivenAnimationDriven;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_MovementAgent();
void BSTScatterTableBase_SetAtImpl_MovementAgent(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentGraphDrivenAnimationDriven, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>
// (constructor): registers the creator under its key with the MovementAgent factory manager.
const void** AutoRegisterFactory_MovementHandlerAgentGraphDrivenAnimationDriven(const void** creator, const BSFixedString& aIdentifier)
{
    *creator = &AutoRegisterFactory_vftable_MovementHandlerAgentGraphDrivenAnimationDriven;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_MovementAgent(static_cast<char*>(BSTSingletonImplicit_QInstance_MovementAgent()) + 8, aIdentifier, &self);
    return creator;
}
}   // namespace ns_AutoRegisterFactory_ctor_MovementHandlerAgentGraphDrivenAnimationDriven

// @f4 0x140283240  bspathfinding/MovementAgent.h:166
namespace ns_AutoRegisterMovementAgentCreator_ctor_MovementHandlerAgentGraphDrivenAnimationDriven {

// BSTCreateFactoryManager<BSFixedString,MovementAgent,64> // src: PDB 1.10.155
struct FactoryManager
{
    void* singletonData;     // +0
    char factories[1];       // +8 scatter table
};

// AutoRegisterMovementAgentCreator<MovementHandlerAgentGraphDrivenAnimationDriven> // src: PDB 1.10.155
struct Creator
{
    void* vftable;           // +0
};

// vftables of the base and derived AutoRegisterCreator specializations.
extern char AutoRegisterFactory_vftable_MovementHandlerAgentGraphDrivenAnimationDriven[];    // src: PDB 1.10.155 — AutoRegisterFactory vftable
extern char AutoRegisterMovementAgentCreator_vftable_MovementHandlerAgentGraphDrivenAnimationDriven[];    // src: PDB 1.10.155 — AutoRegisterMovementAgentCreator vftable

extern "C" FactoryManager* BSTSingletonImplicit_QInstance_MovementAgent();                                   // src: PDB 1.10.155 — QInstance
extern "C" void BSTScatterTableBase_SetAtImpl_MovementAgent(void* table, const BSFixedString* id, Creator** outCreator); // src: PDB 1.10.155 — SetAtImpl
extern "C" void MovementAgent_RegisterSaveType(unsigned char saveType, const BSFixedString* id); // src: PDB 1.10.155 — RegisterSaveType

// AutoRegisterMovementAgentCreator<...>::AutoRegisterMovementAgentCreator // src: PDB 1.10.155
Creator* AutoRegisterMovementAgentCreator_ctor_MovementHandlerAgentGraphDrivenAnimationDriven(Creator* thisObj, const BSFixedString* arIdentifier, unsigned char aucSaveType)
{
    Creator* registeredCreator = thisObj;
    thisObj->vftable = &AutoRegisterFactory_vftable_MovementHandlerAgentGraphDrivenAnimationDriven;

    FactoryManager* instance = BSTSingletonImplicit_QInstance_MovementAgent();
    BSTScatterTableBase_SetAtImpl_MovementAgent(&instance->factories, arIdentifier, &registeredCreator);

    thisObj->vftable = &AutoRegisterMovementAgentCreator_vftable_MovementHandlerAgentGraphDrivenAnimationDriven;
    MovementAgent_RegisterSaveType(aucSaveType, arIdentifier);
    return thisObj;
}
}   // namespace ns_AutoRegisterMovementAgentCreator_ctor_MovementHandlerAgentGraphDrivenAnimationDriven

// @f4 0x140283320
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MovementHandlerAgentGraphDrivenAnimationDriven {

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
//   AutoRegisterCreator<MovementHandlerAgentGraphDrivenAnimationDriven, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementAgent>* AutoRegisterCreator_MovementHandlerAgentGraphDrivenAnimationDriven_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* creator, uint32_t flags)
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
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MovementHandlerAgentGraphDrivenAnimationDriven

// @f4 0x140283370
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MovementHandlerAgentGraphDrivenAnimationDriven {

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

// src: RTTI (AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentGraphDrivenAnimationDriven, MovementAgent>> vtable slot 0,
// the scalar deleting destructor)
IBSTCreator<MovementAgent>* MovementHandlerAgentGraphDrivenAnimationDrivenCreator_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* creator, uint32_t flags)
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
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MovementHandlerAgentGraphDrivenAnimationDriven

// @f4 0x1402833c0
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_MovementAgent_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementHandlerAgentGraphDrivenAnimationDriven(PolymorphicObject* object, uint32_t flags)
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

// @f4 0x140283410
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_MovementHandlerAgentGraphDrivenAnimationDriven {

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, uint32_t options);

inline void ReleaseMemory(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
}

template <class Product>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}

    IBSTCreator* BSTDerivedCreator_scalar_deleting_dtor_MovementHandlerAgentGraphDrivenAnimationDriven(uint8_t deleteFlags)
    {
        this->IBSTCreator::~IBSTCreator();
        if (deleteFlags & 1)
        {
            ReleaseMemory(this);
        }
        return this;
    }
};

template class IBSTCreator<MovementAgent>;
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_MovementHandlerAgentGraphDrivenAnimationDriven

// @f4 0x140283460
namespace ns_MovementHandlerAgentGraphDrivenAnimationDriven_scalar_deleting_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct MovementHandlerAgentGraphDrivenAnimationDriven
{
	void** pVtable;
	char pad08[0x10];
	void** pVtable18;
	char pad20[0x8];
	unsigned __int64 pRegisterInterface;
};
extern void* MovementHandlerAgentGraphDrivenAnimationDriven_vftable_MovementAgent[];
extern void* MovementHandlerAgentGraphDrivenAnimationDriven_vftable_IMovementHandlerAgent[];
void MovementHandlerAgent_dtor(MovementHandlerAgentGraphDrivenAnimationDriven* apThis);

MovementHandlerAgentGraphDrivenAnimationDriven* MovementHandlerAgentGraphDrivenAnimationDriven_scalar_deleting_dtor(MovementHandlerAgentGraphDrivenAnimationDriven* apThis, unsigned int auiFlags)
{
	apThis->pVtable = MovementHandlerAgentGraphDrivenAnimationDriven_vftable_MovementAgent;
	apThis->pRegisterInterface = 0;
	apThis->pVtable18 = MovementHandlerAgentGraphDrivenAnimationDriven_vftable_IMovementHandlerAgent;
	MovementHandlerAgent_dtor(apThis);
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_MovementHandlerAgentGraphDrivenAnimationDriven_scalar_deleting_dtor

// @f4 0x1402834e0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_MovementHandlerAgentGraphDrivenAnimationDriven {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

// src: RTTI vtable ??_7MovementHandlerAgentGraphDrivenAnimationDriven@@6B@
extern const void* const MovementHandlerAgentGraphDrivenAnimationDriven_vftable_MovementAgent[];
// src: RTTI vtable ??_7MovementHandlerAgentGraphDrivenAnimationDriven@@6BIMovementHandlerAgent@@@
extern const void* const MovementHandlerAgentGraphDrivenAnimationDriven_vftable_IMovementHandlerAgent[];

// MovementHandlerAgentGraphDrivenAnimationDriven (src: RTTI), 0x38 bytes
struct MovementHandlerAgentGraphDrivenAnimationDriven {
    const void* const* vtable;
    char unknown08[0x10];
    const void* const* vtableIMovementHandlerAgent;
    uint32_t State_eTransitionState;
    char unknown24[0x04];
    uint64_t pRegisterInterface;
    uint32_t hRefr_iBits;
    char unknown34[0x04];
};

// base class constructor
void MovementHandlerAgent_ctor(MovementHandlerAgentGraphDrivenAnimationDriven* object);

// src: RTTI (allocates and constructs a MovementHandlerAgentGraphDrivenAnimationDriven)
MovementHandlerAgentGraphDrivenAnimationDriven* CreateMovementHandlerAgentGraphDrivenAnimationDriven()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MovementHandlerAgentGraphDrivenAnimationDriven* object = static_cast<MovementHandlerAgentGraphDrivenAnimationDriven*>(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(MovementHandlerAgentGraphDrivenAnimationDriven), 0, false));
    if (object) {
        MovementHandlerAgent_ctor(object);
        object->vtable = MovementHandlerAgentGraphDrivenAnimationDriven_vftable_MovementAgent;
        object->vtableIMovementHandlerAgent = MovementHandlerAgentGraphDrivenAnimationDriven_vftable_IMovementHandlerAgent;
        object->State_eTransitionState = 0;
        object->pRegisterInterface = 0;
        object->hRefr_iBits = 0;
        return object;
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_MovementHandlerAgentGraphDrivenAnimationDriven

// @f4 0x140283560  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_MovementHandlerAgentGraphDrivenAnimationDriven {
class MovementHandlerAgentGraphDrivenAnimationDriven
{
public:
    virtual ~MovementHandlerAgentGraphDrivenAnimationDriven();
};

class MovementHandlerAgentGraphDrivenAnimationDrivenCreator
{
public:
    void BSTDerivedCreator_Destroy_MovementHandlerAgentGraphDrivenAnimationDriven(MovementHandlerAgentGraphDrivenAnimationDriven* agent);
};

void MovementHandlerAgentGraphDrivenAnimationDrivenCreator::BSTDerivedCreator_Destroy_MovementHandlerAgentGraphDrivenAnimationDriven(MovementHandlerAgentGraphDrivenAnimationDriven* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_MovementHandlerAgentGraphDrivenAnimationDriven

// @f4 0x140283580  bspathfinding/IMovementState.h:99
namespace ns_IMovementState_GetMovementRotation {
struct IMovementState {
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


void IMovementState_GetMovementRotation(__int64 self)
{
    (*(__int64*)((char*)((__int64)(self))));
    ((IMovementState*)((__int64)(self)))->s9();
    return;
}
}   // namespace ns_IMovementState_GetMovementRotation

// @f4 0x140283590  bspathfinding/IMovementState.h:98
namespace ns_IMovementState_GetRotationSpeed {
struct IMovementState {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
};


void IMovementState_GetRotationSpeed(__int64 self)
{
    (*(__int64*)((char*)((__int64)(self))));
    ((IMovementState*)((__int64)(self)))->s8();
    return;
}
}   // namespace ns_IMovementState_GetRotationSpeed

// @f4 0x1429be980  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MovementHandlerAgentGraphDrivenAnimation {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MovementHandlerAgentGraphDrivenAnimation();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MovementHandlerAgentGraphDrivenAnimation() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MovementHandlerAgentGraphDrivenAnimation);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MovementHandlerAgentGraphDrivenAnimation

// @f4 0x1429be9b0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MovementHandlerAgentGraphDrivenAnimation {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MovementHandlerAgentGraphDrivenAnimation;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MovementHandlerAgentGraphDrivenAnimation(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MovementHandlerAgentGraphDrivenAnimation);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MovementHandlerAgentGraphDrivenAnimation

// @f4 0x1429be9c0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MovementHandlerAgentGraphDrivenAnimation {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MovementHandlerAgentGraphDrivenAnimation;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MovementHandlerAgentGraphDrivenAnimation(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MovementHandlerAgentGraphDrivenAnimation);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MovementHandlerAgentGraphDrivenAnimation

// @f4 0x1429be9d0  bscore/bscoremath.h:47
extern float DEG_1_MovementHandlerAgentGraphDrivenAnimation;
extern float real_41700000;
extern float DEG_15_MovementHandlerAgentGraphDrivenAnimation;

void init_DEG_15_MovementHandlerAgentGraphDrivenAnimation()
{
	DEG_15_MovementHandlerAgentGraphDrivenAnimation = real_41700000 * DEG_1_MovementHandlerAgentGraphDrivenAnimation;
}

// @f4 0x1429be9f0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_MovementHandlerAgentGraphDrivenAnimation {
extern float DEG_TO_RAD_MovementHandlerAgentGraphDrivenAnimation;
extern float DEG_1_MovementHandlerAgentGraphDrivenAnimation;

void init_DEG_1_MovementHandlerAgentGraphDrivenAnimation()
{
    DEG_1_MovementHandlerAgentGraphDrivenAnimation = DEG_TO_RAD_MovementHandlerAgentGraphDrivenAnimation;
}
}   // namespace ns_init_DEG_1_MovementHandlerAgentGraphDrivenAnimation

// @f4 0x1429bea10  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_MovementHandlerAgentGraphDrivenAnimation[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_MovementHandlerAgentGraphDrivenAnimation()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_MovementHandlerAgentGraphDrivenAnimation, 0);
}

// @f4 0x1429beb40  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementHandlerAgentGraphDrivenAnimation {
extern float DEG_15_MovementHandlerAgentGraphDrivenAnimation;
extern float fMaxAngleToConsiderForwardC_MovementHandlerAgentGraphDrivenAnimation;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementHandlerAgentGraphDrivenAnimation()
{
    fMaxAngleToConsiderForwardC_MovementHandlerAgentGraphDrivenAnimation = DEG_15_MovementHandlerAgentGraphDrivenAnimation;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementHandlerAgentGraphDrivenAnimation

// @f4 0x1429beb60  bspathfinding/MovementDefines.h:205
extern float DEG_1_MovementHandlerAgentGraphDrivenAnimation;
extern float fSmallAngleS_MovementHandlerAgentGraphDrivenAnimation;

void init_Movement_Constants_fSmallAngleS_MovementHandlerAgentGraphDrivenAnimation()
{
    fSmallAngleS_MovementHandlerAgentGraphDrivenAnimation = DEG_1_MovementHandlerAgentGraphDrivenAnimation;
}

// @f4 0x1429beb80  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MovementHandlerAgentGraphDrivenAnimation {
extern float DEG_1_MovementHandlerAgentGraphDrivenAnimation;
extern float fSmallAngleSpeedS_MovementHandlerAgentGraphDrivenAnimation;

void init_Movement_Constants_fSmallAngleSpeedS_MovementHandlerAgentGraphDrivenAnimation()
{
    fSmallAngleSpeedS_MovementHandlerAgentGraphDrivenAnimation = DEG_1_MovementHandlerAgentGraphDrivenAnimation;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MovementHandlerAgentGraphDrivenAnimation

// @f4 0x142b61810
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MovementHandlerAgentGraphDrivenAnimation {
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MovementHandlerAgentGraphDrivenAnimation

// @f4 0x142b61870
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MovementHandlerAgentGraphDrivenAnimation {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MovementHandlerAgentGraphDrivenAnimation()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MovementHandlerAgentGraphDrivenAnimation

// @f4 0x142b61880
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MovementHandlerAgentGraphDrivenAnimation {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MovementHandlerAgentGraphDrivenAnimation()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MovementHandlerAgentGraphDrivenAnimation

// @f4 0x142b61890
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_MovementAgent_vftable;
extern void* autoRegisterMovementHandlerAgentGraphDrivenAnimationDriven;

void atexit_autoRegisterMovementHandlerAgentGraphDrivenAnimationDriven()
{
    autoRegisterMovementHandlerAgentGraphDrivenAnimationDriven = &IBSTCreator_MovementAgent_vftable;
}

// @f4 0x142b618a0
namespace ns_atexit_MovementHandlerAgentGraphDrivenAnimationDriven_QClassAgentType_typeString {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char typeString_MovementHandlerAgentGraphDrivenAnimation;
void BSFixedString_dtor(void *object);

void atexit_MovementHandlerAgentGraphDrivenAnimationDriven_QClassAgentType_typeString() { BSFixedString_dtor(&typeString_MovementHandlerAgentGraphDrivenAnimation); }
}   // namespace ns_atexit_MovementHandlerAgentGraphDrivenAnimationDriven_QClassAgentType_typeString
