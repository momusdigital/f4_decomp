// Functions of game/ai/movement/MovementHandlerAgentPlayerControlsActionTrigger in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include "MemoryManager.h"
#include "BSFixedString.h"
#include <intrin.h>
#include "BSTArray.h"
#include "shared/EntryManager.h"
#include "shared/HandleOwner.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/TwoPointers.h"
#include "shared/MovementAgent.h"
#include "shared/BSTDerivedCreator.h"

// @f4 0x140f38bf0  bsmain/BSModelDB.h:365
TwoPointers* MovementHandlerAgentPlayerControlsAction_lambda_3763db3e_ctor(TwoPointers* ptr, void* first, void* second)
{
    ptr->first = first;
    ptr->second = second;
    return ptr;
}

// @f4 0x140f38c10  bsmain/BSModelDB.h:365
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool MovementHandlerAgentPlayerControlsAction_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::MovementHandlerAgentPlayerControlsAction_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}

// @f4 0x140f38c50  bsmain/BSQueuedResourceCollection.h:216
namespace ns_MovementHandlerAgentPlayerControlsAction_lambda_3917b636_ctor {
struct Pair { int value; };

Pair* MovementHandlerAgentPlayerControlsAction_lambda_3917b636_ctor(Pair* self, Pair* _AeNewPriority)
{
    self->value = _AeNewPriority->value;
    return self;
}
}   // namespace ns_MovementHandlerAgentPlayerControlsAction_lambda_3917b636_ctor

// @f4 0x140f38c60  bsmain/BSQueuedResourceCollection.h:216
namespace ns_MovementHandlerAgentPlayerControlsAction_lambda_3917b636_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool MovementHandlerAgentPlayerControlsAction_lambda_3917b636_operator_call(HandleOwner* owner, void** aHandle)
{
    void* entry = *aHandle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_NiNode((char*)BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_MovementHandlerAgentPlayerControlsAction_lambda_3917b636_operator_call

// @f4 0x140f38cb0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_MovementHandlerAgentPlayerControlsAction_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool MovementHandlerAgentPlayerControlsAction_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_MovementHandlerAgentPlayerControlsAction_lambda_4b841932_operator_call

// @f4 0x140f38d00  game/ai/movement/MovementHandlerAgentPlayerControlsActionTrigger.cpp:24
namespace ns_MovementHandlerAgentPlayerControlsActionTrigger_ctor {
struct MovementHandlerAgentPlayerControlsActionTrigger
{
	void** pVtable;
	char pad08[0x10];
	void** pVtable18;
	volatile unsigned int u20;
};
extern void* MovementHandlerAgentPlayerControlsActionTrigger_vftable_MovementAgent[];
void MovementHandlerAgent_ctor(MovementHandlerAgentPlayerControlsActionTrigger* apThis);
extern void* MovementHandlerAgentPlayerControlsActionTrigger_vftable_IMovementHandlerAgent[];

MovementHandlerAgentPlayerControlsActionTrigger* MovementHandlerAgentPlayerControlsActionTrigger_ctor(MovementHandlerAgentPlayerControlsActionTrigger* apThis)
{
	MovementHandlerAgent_ctor(apThis);
	apThis->pVtable = MovementHandlerAgentPlayerControlsActionTrigger_vftable_MovementAgent;
	apThis->pVtable18 = MovementHandlerAgentPlayerControlsActionTrigger_vftable_IMovementHandlerAgent;
	apThis->u20 = 0;
	return apThis;
}
}   // namespace ns_MovementHandlerAgentPlayerControlsActionTrigger_ctor

// @f4 0x140f38d60  game/ai/movement/MovementHandlerAgentPlayerControlsActionTrigger.cpp:63
namespace ns_MovementHandlerAgentPlayerControlsActionTrigger_GetAgentType {
// Returns the address of a process-lifetime object whose one-time setup runs on the first call.
// The setup stores the label "Player Controls Actions Trigger" and registers the teardown at exit.

extern uint32_t S2_MovementHandlerAgentPlayerControlsAction;
extern uint64_t typeString_MovementHandlerAgentPlayerControlsAction;
extern uint64_t atexit_MovementHandlerAgentPlayerControlsActionTrigger_QClassAgentType_typeString_address;

void BSFixedString_ctor_char(void* self, const char* text);
void atexit_atonexit(void* teardown);

void* MovementHandlerAgentPlayerControlsActionTrigger_GetAgentType() {
    if ((S2_MovementHandlerAgentPlayerControlsAction & 1) == 0) {
        S2_MovementHandlerAgentPlayerControlsAction |= 1;
        BSFixedString_ctor_char(&typeString_MovementHandlerAgentPlayerControlsAction, "Player Controls Actions Trigger");
        atexit_atonexit(&atexit_MovementHandlerAgentPlayerControlsActionTrigger_QClassAgentType_typeString_address);
    }
    return &typeString_MovementHandlerAgentPlayerControlsAction;
}
}   // namespace ns_MovementHandlerAgentPlayerControlsActionTrigger_GetAgentType

// @f4 0x140f38dc0  game/ai/movement/MovementHandlerAgentPlayerControlsActionTrigger.cpp:71
namespace ns_MovementHandlerAgentPlayerControlsActionTrigger_QClassAgentType {
extern int S2_MovementHandlerAgentPlayerControlsAction;
extern unsigned char typeString_MovementHandlerAgentPlayerControlsAction[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_MovementHandlerAgentPlayerControlsActionTrigger_QClassAgentType_typeString();

void* MovementHandlerAgentPlayerControlsActionTrigger_QClassAgentType()
{
    if ((S2_MovementHandlerAgentPlayerControlsAction & 1) == 0)
    {
        S2_MovementHandlerAgentPlayerControlsAction = S2_MovementHandlerAgentPlayerControlsAction | 1;
        BSFixedString_ctor_char(typeString_MovementHandlerAgentPlayerControlsAction, "Player Controls Actions Trigger");
        atexit_atonexit(atexit_MovementHandlerAgentPlayerControlsActionTrigger_QClassAgentType_typeString);
    }
    return typeString_MovementHandlerAgentPlayerControlsAction;
}
}   // namespace ns_MovementHandlerAgentPlayerControlsActionTrigger_QClassAgentType

// @f4 0x140f38e20  game/ai/movement/MovementHandlerAgentPlayerControlsActionTrigger.cpp:80
uint8_t MovementHandlerAgentPlayerControlsActionTrigger_GetAgentSaveType()
{
    return 0x85;
}

// @f4 0x140f38e30  game/ai/movement/MovementHandlerAgentPlayerControlsActionTrigger.cpp:88
uint8_t MovementHandlerAgentPlayerControlsActionTrigger_QClassAgentSaveType()
{
    return 0x85;
}

// @f4 0x140f38e40  game/ai/movement/MovementHandlerAgentPlayerControlsActionTrigger.cpp:34
namespace ns_MovementHandlerAgentPlayerControlsActionTrigger_Activate {
class FormHandle {
public:
    FormHandle(const FormHandle& other) : value(other.value) {}
    FormHandle& operator=(const FormHandle& other) { value = other.value; return *this; }

    uint32_t value;
};

class LinkedForm {
public:
    uint8_t unk00[0x1a];
    uint8_t formType;

    FormHandle Actor_GetActorHandle();
};

class IMovementState {
public:
    virtual void Unk00();
    virtual uint32_t GetId();
};

struct MovementHandlerAgentPlayerControlsActionTrigger {
    uint64_t unk00;
    uint64_t unk08;
    IMovementState* pMovementState;
    uint64_t unk18;
    FormHandle MyHandle;
};

LinkedForm* TESForm_GetFormByNumericID(uint32_t id);
class HandleRegistry;
extern HandleRegistry* BSTSingletonSDMBase_pinstanceS_PlayerControls;
void PlayerControls_RegisterActor(HandleRegistry* registry, FormHandle* handle);

// Looks up the source's form; for type 0x41 stores its handle and registers it.
void MovementHandlerAgentPlayerControlsActionTrigger_Activate(MovementHandlerAgentPlayerControlsActionTrigger* watcher) {
    LinkedForm* form = TESForm_GetFormByNumericID(watcher->pMovementState->GetId());
    if (form && form->formType == 0x41) {
        watcher->MyHandle = form->Actor_GetActorHandle();
        if (BSTSingletonSDMBase_pinstanceS_PlayerControls) {
            PlayerControls_RegisterActor(BSTSingletonSDMBase_pinstanceS_PlayerControls, &watcher->MyHandle);
        }
    }
}
}   // namespace ns_MovementHandlerAgentPlayerControlsActionTrigger_Activate

// @f4 0x140f38ea0  game/ai/movement/MovementHandlerAgentPlayerControlsActionTrigger.cpp:50
namespace ns_MovementHandlerAgentPlayerControlsActionTrigger_Deactivate {
// MovementHandlerAgentPlayerControlsActionTrigger, virtual function slot 9.  src: RTTI (class and vtable).
// The private field at offset 0x20 mirrors a global action-trigger id; the manager is notified of a change.
struct MovementHandlerAgentPlayerControlsActionTrigger {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t pMovementState;
    uint64_t unk18;
    int triggerId;  // 0x20
};

extern int BSUntypedPointerHandle_21_5_hNull;
extern void* BSTSingletonSDMBase_pinstanceS_PlayerControls;

void PlayerControls_UnregisterActor(void* manager, int* triggerId);

void MovementHandlerAgentPlayerControlsActionTrigger_Deactivate(MovementHandlerAgentPlayerControlsActionTrigger* self)
{
    int* triggerId = &self->triggerId;
    if (*triggerId != BSUntypedPointerHandle_21_5_hNull) {
        if (BSTSingletonSDMBase_pinstanceS_PlayerControls)
            PlayerControls_UnregisterActor(BSTSingletonSDMBase_pinstanceS_PlayerControls, triggerId);
        *triggerId = BSUntypedPointerHandle_21_5_hNull;
    }
}
}   // namespace ns_MovementHandlerAgentPlayerControlsActionTrigger_Deactivate

// @f4 0x140f38ee0  game/ai/movement/MovementHandlerAgentPlayerControlsActionTrigger.cpp:96
class MovementHandlerAgentPlayerControlsActionTrigger;

// src: RTTI (slot 2 of MovementHandlerAgentPlayerControlsActionTrigger's vtable); the function's name is not known. It does nothing (an empty virtual function).
void MovementHandlerAgentPlayerControlsActionTrigger_UpdateSmallDelta(MovementHandlerAgentPlayerControlsActionTrigger* object)
{
}

// @f4 0x140f38ef0  game/ai/movement/MovementHandlerAgentPlayerControlsActionTrigger.cpp:105
namespace ns_MovementHandlerAgentPlayerControlsActionTrigger_UpdateLargeDelta {
class MovementHandlerAgentPlayerControlsActionTrigger;

// src: RTTI (slot 3 of MovementHandlerAgentPlayerControlsActionTrigger's vtable); the function's name is not known. It does nothing (an empty virtual function).
void MovementHandlerAgentPlayerControlsActionTrigger_UpdateLargeDelta(MovementHandlerAgentPlayerControlsActionTrigger* object)
{
}
}   // namespace ns_MovementHandlerAgentPlayerControlsActionTrigger_UpdateLargeDelta

// @f4 0x140f38f00  bsmain/BSQueuedResourceCollection.h:216
namespace ns_MovementHandlerAgentPlayerControlsAction_lambda_50a6e630_ctor {
struct Pair { int value; };

Pair* MovementHandlerAgentPlayerControlsAction_lambda_50a6e630_ctor(Pair* self, Pair* _AeNewPriority)
{
    self->value = _AeNewPriority->value;
    return self;
}
}   // namespace ns_MovementHandlerAgentPlayerControlsAction_lambda_50a6e630_ctor

// @f4 0x140f38f10  bsmain/BSQueuedResourceCollection.h:216
namespace ns_MovementHandlerAgentPlayerControlsAction_lambda_50a6e630_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool MovementHandlerAgentPlayerControlsAction_lambda_50a6e630_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_MovementHandlerAgentPlayerControlsAction_lambda_50a6e630_operator_call

// @f4 0x140f38f90  bsmain/BSQueuedResourceCollection.h:216
namespace ns_MovementHandlerAgentPlayerControlsAction_lambda_3a06bc90_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool MovementHandlerAgentPlayerControlsAction_lambda_3a06bc90_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_MovementHandlerAgentPlayerControlsAction_lambda_3a06bc90_operator_call

// @f4 0x140f39020  bsmain/BSQueuedResourceCollection.h:251
namespace ns_MovementHandlerAgentPlayerControlsAction_lambda_98ad5653_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool MovementHandlerAgentPlayerControlsAction_lambda_98ad5653_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_MovementHandlerAgentPlayerControlsAction_lambda_98ad5653_operator_call

// @f4 0x140f39040  bsmain/BSQueuedResourceCollection.h:251
namespace ns_MovementHandlerAgentPlayerControlsAction_lambda_98ad5653_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool MovementHandlerAgentPlayerControlsAction_lambda_98ad5653_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_MovementHandlerAgentPlayerControlsAction_lambda_98ad5653_helper_func_cdecl

// @f4 0x140f39090  bsmain/BSQueuedResourceCollection.h:251
namespace ns_MovementHandlerAgentPlayerControlsAction_lambda_cc362898_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool MovementHandlerAgentPlayerControlsAction_lambda_cc362898_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_MovementHandlerAgentPlayerControlsAction_lambda_cc362898_operator_call

// @f4 0x140f390e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_MovementHandlerAgentPlayerControlsAction_lambda_cc362898_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool MovementHandlerAgentPlayerControlsAction_lambda_cc362898_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_MovementHandlerAgentPlayerControlsAction_lambda_cc362898_helper_func_cdecl

// @f4 0x140f39140  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_MovementHandlerAgentPlayerControlsActionTrigger {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementHandlerAgentPlayerControlsActionTrigger;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_MovementAgent(BSFixedString& key, IBSTCreator<MovementAgent>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_MovementAgent();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentPlayerControlsActionTrigger, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > : public BSTDerivedCreator<MovementHandlerAgentPlayerControlsActionTrigger, MovementAgent > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<MovementAgent>* creator = this;
        BSTSingletonImplicit_QInstance_MovementAgent()->creators.BSTScatterTableBase_SetAtImpl_MovementAgent(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<MovementHandlerAgentPlayerControlsActionTrigger, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentPlayerControlsActionTrigger, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<MovementHandlerAgentPlayerControlsActionTrigger, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentPlayerControlsActionTrigger, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_MovementHandlerAgentPlayerControlsActionTrigger

// @f4 0x140f39190  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_MovementHandlerAgentPlayerControlsActionTrigger {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementAgent;
class MovementHandlerAgentPlayerControlsActionTrigger;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_MovementAgent(BSFixedString& key, IBSTCreator<MovementAgent>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_MovementAgent();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentPlayerControlsActionTrigger, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<MovementAgent>* creator = this;
    BSTSingletonImplicit_QInstance_MovementAgent()->creators.BSTScatterTableBase_SetAtImpl_MovementAgent(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_MovementHandlerAgentPlayerControlsActionTrigger

// @f4 0x140f391e0  bspathfinding/MovementAgent.h:166
namespace ns_AutoRegisterMovementAgentCreator_ctor_MovementHandlerAgentPlayerControlsActionTrigger {
class MovementHandlerAgentPlayerControlsActionTrigger;

// Keeps the factories of one object family by id.  src: RTTI
template <class Key, class Base, uint32_t Size>
class BSTCreateFactoryManager {
public:
    typedef Key KeyType;
    typedef Base BaseType;

    // The id-to-factory table.
    struct Table {
        void BSTScatterTableBase_SetAtImpl_MovementAgent(const Key& key, void* const& factory);
    };

    static BSTCreateFactoryManager* BSTSingletonImplicit_QInstance_MovementAgent();

    void* unk00;
    Table factories;
};

// A factory that adds itself to its manager when it is built.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory {
public:
    AutoRegisterFactory(const typename Manager::KeyType& key)
    {
        void* self = this;
        Manager::BSTSingletonImplicit_QInstance_MovementAgent()->factories.BSTScatterTableBase_SetAtImpl_MovementAgent(key, self);
    }

    virtual typename Manager::BaseType* Create() = 0;
};

void MovementAgent_RegisterSaveType(bool flag, const BSFixedString& name);

// The self-registering factory of one movement agent type.  src: RTTI
template <class Type>
class AutoRegisterMovementAgentCreator
    : public AutoRegisterFactory<BSTDerivedCreator<Type, MovementAgent>,
                                 BSTCreateFactoryManager<BSFixedString, MovementAgent, 64> > {
public:
    AutoRegisterMovementAgentCreator(const BSFixedString& name, bool flag);

    virtual MovementAgent* Create();
};

// Registers the factory under its name, then reports the name and flag to the movement system.
// src: RTTI (the two vtables this constructor installs)
template <class Type>
AutoRegisterMovementAgentCreator<Type>::AutoRegisterMovementAgentCreator(const BSFixedString& name, bool flag)
    : AutoRegisterFactory<BSTDerivedCreator<Type, MovementAgent>,
                          BSTCreateFactoryManager<BSFixedString, MovementAgent, 64> >(name)
{
    MovementAgent_RegisterSaveType(flag, name);
}

template AutoRegisterMovementAgentCreator<MovementHandlerAgentPlayerControlsActionTrigger>::
    AutoRegisterMovementAgentCreator(const BSFixedString& name, bool flag);
}   // namespace ns_AutoRegisterMovementAgentCreator_ctor_MovementHandlerAgentPlayerControlsActionTrigger

// @f4 0x140f392b0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MovementHandlerAgentPlayerControlsActionTrigger {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class BSFixedString;

class MovementAgent;

class MovementHandlerAgentPlayerControlsActionTrigger;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VMovementAgent@@@@)
template <>
struct IBSTCreator<MovementAgent> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VMovementHandlerAgentPlayerControlsActionTrigger@@VMovementAgent@@@@)
template <>
struct BSTDerivedCreator<MovementHandlerAgentPlayerControlsActionTrigger, MovementAgent> : public IBSTCreator<MovementAgent> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VMovementHandlerAgentPlayerControlsActionTrigger@@VMovementAgent@@@@V?$BSTCreateFactoryManager@VBSFixedString@@VMovementAgent@@$0EA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentPlayerControlsActionTrigger, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> : public BSTDerivedCreator<MovementHandlerAgentPlayerControlsActionTrigger, MovementAgent> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VMovementHandlerAgentPlayerControlsActionTrigger@@V?$BSTCreateFactoryManager@VBSFixedString@@VMovementAgent@@$0EA@@@@@)
template <>
struct AutoRegisterCreator<MovementHandlerAgentPlayerControlsActionTrigger, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> : public AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentPlayerControlsActionTrigger, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<MovementHandlerAgentPlayerControlsActionTrigger, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<MovementHandlerAgentPlayerControlsActionTrigger, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<MovementHandlerAgentPlayerControlsActionTrigger, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MovementHandlerAgentPlayerControlsActionTrigger

// @f4 0x140f39300
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MovementHandlerAgentPlayerControlsActionTrigger {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class BSFixedString;

class MovementAgent;

class MovementHandlerAgentPlayerControlsActionTrigger;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VMovementAgent@@@@)
template <>
struct IBSTCreator<MovementAgent> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VMovementHandlerAgentPlayerControlsActionTrigger@@VMovementAgent@@@@)
template <>
struct BSTDerivedCreator<MovementHandlerAgentPlayerControlsActionTrigger, MovementAgent> : public IBSTCreator<MovementAgent> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VMovementHandlerAgentPlayerControlsActionTrigger@@VMovementAgent@@@@V?$BSTCreateFactoryManager@VBSFixedString@@VMovementAgent@@$0EA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentPlayerControlsActionTrigger, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> : public BSTDerivedCreator<MovementHandlerAgentPlayerControlsActionTrigger, MovementAgent> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentPlayerControlsActionTrigger, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentPlayerControlsActionTrigger, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentPlayerControlsActionTrigger, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MovementHandlerAgentPlayerControlsActionTrigger

// @f4 0x140f39350
namespace ns_AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementHandlerAgentPlayerControlsActionTrigger {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class BSFixedString;

class MovementAgent;

class MovementHandlerAgentPlayerControlsActionTrigger;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class T> struct AutoRegisterMovementAgentCreator;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VMovementAgent@@@@)
template <>
struct IBSTCreator<MovementAgent> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VMovementHandlerAgentPlayerControlsActionTrigger@@VMovementAgent@@@@)
template <>
struct BSTDerivedCreator<MovementHandlerAgentPlayerControlsActionTrigger, MovementAgent> : public IBSTCreator<MovementAgent> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VMovementHandlerAgentPlayerControlsActionTrigger@@VMovementAgent@@@@V?$BSTCreateFactoryManager@VBSFixedString@@VMovementAgent@@$0EA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentPlayerControlsActionTrigger, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> : public BSTDerivedCreator<MovementHandlerAgentPlayerControlsActionTrigger, MovementAgent> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VMovementHandlerAgentPlayerControlsActionTrigger@@V?$BSTCreateFactoryManager@VBSFixedString@@VMovementAgent@@$0EA@@@@@)
template <>
struct AutoRegisterCreator<MovementHandlerAgentPlayerControlsActionTrigger, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> : public AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentPlayerControlsActionTrigger, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AU?$AutoRegisterMovementAgentCreator@VMovementHandlerAgentPlayerControlsActionTrigger@@@@)
template <>
struct AutoRegisterMovementAgentCreator<MovementHandlerAgentPlayerControlsActionTrigger> : public AutoRegisterCreator<MovementHandlerAgentPlayerControlsActionTrigger, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> {
public:
    virtual ~AutoRegisterMovementAgentCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterMovementAgentCreator<MovementHandlerAgentPlayerControlsActionTrigger>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterMovementAgentCreator<MovementHandlerAgentPlayerControlsActionTrigger>* object, unsigned int flags)
{
    object->AutoRegisterMovementAgentCreator<MovementHandlerAgentPlayerControlsActionTrigger>::~AutoRegisterMovementAgentCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementHandlerAgentPlayerControlsActionTrigger

// @f4 0x140f393a0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_MovementHandlerAgentPlayerControlsActionTrigger {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class MovementAgent;

class MovementHandlerAgentPlayerControlsActionTrigger;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VMovementAgent@@@@)
template <>
struct IBSTCreator<MovementAgent> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VMovementHandlerAgentPlayerControlsActionTrigger@@VMovementAgent@@@@)
template <>
struct BSTDerivedCreator<MovementHandlerAgentPlayerControlsActionTrigger, MovementAgent> : public IBSTCreator<MovementAgent> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<MovementHandlerAgentPlayerControlsActionTrigger, MovementAgent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<MovementHandlerAgentPlayerControlsActionTrigger, MovementAgent>* object, unsigned int flags)
{
    object->BSTDerivedCreator<MovementHandlerAgentPlayerControlsActionTrigger, MovementAgent>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_MovementHandlerAgentPlayerControlsActionTrigger

// @f4 0x140f393f0
namespace ns_MovementHandlerAgentPlayerControlsActionTrigger_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// MovementHandlerAgentPlayerControlsActionTrigger (src: RTTI)
struct MovementHandlerAgentPlayerControlsActionTrigger {
    const void* const* vtable;
    char unknown08[0x10];
    const void* const* vtableIMovementHandlerAgent;
};

// src: RTTI vtable ??_7MovementHandlerAgentPlayerControlsActionTrigger@@6B@
extern const void* const MovementHandlerAgentPlayerControlsActionTrigger_vftable_MovementAgent[];
// src: RTTI vtable ??_7MovementHandlerAgentPlayerControlsActionTrigger@@6BIMovementHandlerAgent@@@
extern const void* const MovementHandlerAgentPlayerControlsActionTrigger_vftable_IMovementHandlerAgent[];
void MovementHandlerAgent_dtor(void* object);

// src: RTTI (scalar deleting destructor, slot 0 of the MovementHandlerAgentPlayerControlsActionTrigger vtable)
MovementHandlerAgentPlayerControlsActionTrigger* MovementHandlerAgentPlayerControlsActionTrigger_ScalarDeletingDestructor(MovementHandlerAgentPlayerControlsActionTrigger* object, uint32_t flags)
{
    object->vtable = MovementHandlerAgentPlayerControlsActionTrigger_vftable_MovementAgent;
    object->vtableIMovementHandlerAgent = MovementHandlerAgentPlayerControlsActionTrigger_vftable_IMovementHandlerAgent;
    MovementHandlerAgent_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_MovementHandlerAgentPlayerControlsActionTrigger_scalar_deleting_dtor

// @f4 0x140f39460  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_MovementHandlerAgentPlayerControlsActionTrigger {
// BSTDerivedCreator<MovementHandlerAgentPlayerControlsActionTrigger, MovementAgent>::Create: allocates the
// 0x28-byte agent from the engine heap, runs the MovementHandlerAgent base constructor, installs the derived
// primary and secondary vtables, then zeroes the agent's own trailing field.
// src: reasoned name unknown; kept as the placeholder.

extern uint8_t MemoryManager_Instance_cbuffer[];   // the engine heap
extern int32_t MemoryManager_Instance_uiinitFence;     // its initialisation state (2 = ready)

void MemoryManager_UpdateInitState(void* heap, int32_t* state);
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);
void MovementHandlerAgent_ctor(void* agent) throw();   // MovementHandlerAgent base constructor

extern const uint8_t MovementHandlerAgentPlayerControlsActionTrigger_vftable_MovementAgent[];   // MovementHandlerAgentPlayerControlsActionTrigger primary vtable
extern const uint8_t MovementHandlerAgentPlayerControlsActionTrigger_vftable_IMovementHandlerAgent[];   // its secondary vtable

// The MovementHandlerAgent part with the derived vtables installed.
struct AgentBase {
    AgentBase()
    {
        MovementHandlerAgent_ctor(this);
        vtable = MovementHandlerAgentPlayerControlsActionTrigger_vftable_MovementAgent;
        vtable18 = MovementHandlerAgentPlayerControlsActionTrigger_vftable_IMovementHandlerAgent;
    }

    const void* vtable;     // 00
    uint8_t unk08[0x10];    // 08
    const void* vtable18;   // 18
};

// Zero-initialised 32-bit field owned by the derived agent.
struct Field {
    Field() : value(0) {}

    uint32_t value;
};

struct Agent : public AgentBase {
    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, false);
    }

    Field unk20;   // 20
};

struct Creator {
    Agent* BSTDerivedCreator_Create_MovementHandlerAgentPlayerControlsActionTrigger();
};

Agent* Creator::BSTDerivedCreator_Create_MovementHandlerAgentPlayerControlsActionTrigger()
{
    return new Agent;
}
}   // namespace ns_BSTDerivedCreator_Create_MovementHandlerAgentPlayerControlsActionTrigger

// @f4 0x140f394e0  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_MovementHandlerAgentPlayerControlsActionTrigger {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class MovementHandlerAgentPlayerControlsActionTrigger;




// src: RTTI (slot 2 of BSTDerivedCreator<MovementHandlerAgentPlayerControlsActionTrigger, MovementAgent>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<MovementHandlerAgentPlayerControlsActionTrigger, MovementAgent>* creator, MovementAgent* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_MovementHandlerAgentPlayerControlsActionTrigger

// @f4 0x142aaec60  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MovementHandlerAgentPlayerControlsAction {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MovementHandlerAgentPlayerControlsAction();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MovementHandlerAgentPlayerControlsAction() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MovementHandlerAgentPlayerControlsAction);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MovementHandlerAgentPlayerControlsAction

// @f4 0x142aaec90  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_MovementHandlerAgentPlayerControlsAction()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142aaeca0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MovementHandlerAgentPlayerControlsAction {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MovementHandlerAgentPlayerControlsAction();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MovementHandlerAgentPlayerControlsAction()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MovementHandlerAgentPlayerControlsAction);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MovementHandlerAgentPlayerControlsAction

// @f4 0x142aaecb0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MovementHandlerAgentPlayerControlsAction {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MovementHandlerAgentPlayerControlsAction();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MovementHandlerAgentPlayerControlsAction()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MovementHandlerAgentPlayerControlsAction);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MovementHandlerAgentPlayerControlsAction

// @f4 0x142aaecc0  bsresource/bsresourcestreamer.h:162
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MovementHandlerAgentPlayerControlsAction();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MovementHandlerAgentPlayerControlsAction()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MovementHandlerAgentPlayerControlsAction);
}

// @f4 0x142aaecd0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_MovementHandlerAgentPlayerControlsAction {
extern float DEG_1_MovementHandlerAgentPlayerControlsAction;
extern float real_41700000;
extern float DEG_15_MovementHandlerAgentPlayerControlsAction;

void init_DEG_15_MovementHandlerAgentPlayerControlsAction()
{
	DEG_15_MovementHandlerAgentPlayerControlsAction = real_41700000 * DEG_1_MovementHandlerAgentPlayerControlsAction;
}
}   // namespace ns_init_DEG_15_MovementHandlerAgentPlayerControlsAction

// @f4 0x142aaecf0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_MovementHandlerAgentPlayerControlsAction {
extern float DEG_TO_RAD_MovementHandlerAgentPlayerControlsAction;
extern float DEG_1_MovementHandlerAgentPlayerControlsAction;

void init_DEG_1_MovementHandlerAgentPlayerControlsAction()
{
    DEG_1_MovementHandlerAgentPlayerControlsAction = DEG_TO_RAD_MovementHandlerAgentPlayerControlsAction;
}
}   // namespace ns_init_DEG_1_MovementHandlerAgentPlayerControlsAction

// @f4 0x142aaed10  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_MovementHandlerAgentPlayerControlsAction[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_MovementHandlerAgentPlayerControlsAction()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_MovementHandlerAgentPlayerControlsAction, 0);
}

// @f4 0x142aaee40  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_MovementHandlerAgentPlayerControlsAction {
extern const float real_3f800000;
extern const float fHk2BSScaleSC_MovementHandlerAgentPlayerControlsAction;
extern float fBS2HkScaleSC_MovementHandlerAgentPlayerControlsAction;

// Static initializer: stores the ratio of two constants in a global float.
void init_bhkConvert_fBS2HkScaleSC_MovementHandlerAgentPlayerControlsAction()
{
    fBS2HkScaleSC_MovementHandlerAgentPlayerControlsAction = real_3f800000 / fHk2BSScaleSC_MovementHandlerAgentPlayerControlsAction;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_MovementHandlerAgentPlayerControlsAction

// @f4 0x142aaee60  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementHandlerAgentPlayerControlsAction {
extern float DEG_15_MovementHandlerAgentPlayerControlsAction;
extern float fMaxAngleToConsiderForwardC_MovementHandlerAgentPlayerControlsAction;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementHandlerAgentPlayerControlsAction()
{
    fMaxAngleToConsiderForwardC_MovementHandlerAgentPlayerControlsAction = DEG_15_MovementHandlerAgentPlayerControlsAction;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementHandlerAgentPlayerControlsAction

// @f4 0x142aaee80  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_MovementHandlerAgentPlayerControlsAction {
extern float DEG_1_MovementHandlerAgentPlayerControlsAction;
extern float fSmallAngleS_MovementHandlerAgentPlayerControlsAction;

void init_Movement_Constants_fSmallAngleS_MovementHandlerAgentPlayerControlsAction()
{
    fSmallAngleS_MovementHandlerAgentPlayerControlsAction = DEG_1_MovementHandlerAgentPlayerControlsAction;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_MovementHandlerAgentPlayerControlsAction

// @f4 0x142aaeea0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MovementHandlerAgentPlayerControlsAction {
extern float DEG_1_MovementHandlerAgentPlayerControlsAction;
extern float fSmallAngleSpeedS_MovementHandlerAgentPlayerControlsAction;

void init_Movement_Constants_fSmallAngleSpeedS_MovementHandlerAgentPlayerControlsAction()
{
    fSmallAngleSpeedS_MovementHandlerAgentPlayerControlsAction = DEG_1_MovementHandlerAgentPlayerControlsAction;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MovementHandlerAgentPlayerControlsAction

// @f4 0x142aaeec0  bshavok/bhkconvert.h:61
extern float fBS2HkScaleSC_MovementHandlerAgentPlayerControlsAction;
extern float vBS2HkScaleSC_MovementHandlerAgentPlayerControlsAction;
extern float vBS2HkScaleSC_m128_f32_1_MovementHandlerAgentPlayerControlsAction;
extern float vBS2HkScaleSC_m128_f32_2_MovementHandlerAgentPlayerControlsAction;

void init_bhkConvert_vBS2HkScaleSC_MovementHandlerAgentPlayerControlsAction()
{
	vBS2HkScaleSC_MovementHandlerAgentPlayerControlsAction = fBS2HkScaleSC_MovementHandlerAgentPlayerControlsAction;
	vBS2HkScaleSC_m128_f32_1_MovementHandlerAgentPlayerControlsAction = fBS2HkScaleSC_MovementHandlerAgentPlayerControlsAction;
	vBS2HkScaleSC_m128_f32_2_MovementHandlerAgentPlayerControlsAction = fBS2HkScaleSC_MovementHandlerAgentPlayerControlsAction;
}

// @f4 0x142aaeef0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_MovementHandlerAgentPlayerControlsAction {
extern float fHk2BSScaleSC_MovementHandlerAgentPlayerControlsAction;
extern float vHk2BSScaleSC_MovementHandlerAgentPlayerControlsAction;
extern float vHk2BSScaleSC_m128_f32_1_MovementHandlerAgentPlayerControlsAction;
extern float vHk2BSScaleSC_m128_f32_2_MovementHandlerAgentPlayerControlsAction;

void init_bhkConvert_vHk2BSScaleSC_MovementHandlerAgentPlayerControlsAction()
{
	vHk2BSScaleSC_MovementHandlerAgentPlayerControlsAction = fHk2BSScaleSC_MovementHandlerAgentPlayerControlsAction;
	vHk2BSScaleSC_m128_f32_1_MovementHandlerAgentPlayerControlsAction = fHk2BSScaleSC_MovementHandlerAgentPlayerControlsAction;
	vHk2BSScaleSC_m128_f32_2_MovementHandlerAgentPlayerControlsAction = fHk2BSScaleSC_MovementHandlerAgentPlayerControlsAction;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_MovementHandlerAgentPlayerControlsAction

// @f4 0x142be51a0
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

// @f4 0x142be5200
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MovementHandlerAgentPlayerControlsAction {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MovementHandlerAgentPlayerControlsAction()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MovementHandlerAgentPlayerControlsAction

// @f4 0x142be5210
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MovementHandlerAgentPlayerControlsAction {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MovementHandlerAgentPlayerControlsAction()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MovementHandlerAgentPlayerControlsAction

// @f4 0x142be5220
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MovementHandlerAgentPlayerControlsAction {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MovementHandlerAgentPlayerControlsAction()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MovementHandlerAgentPlayerControlsAction

// @f4 0x142be5230
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_MovementAgent_vftable;
extern void* autoRegisterMovementHandlerAgentPlayerControlsActionTrigger;

void atexit_autoRegisterMovementHandlerAgentPlayerControlsActionTrigger()
{
    autoRegisterMovementHandlerAgentPlayerControlsActionTrigger = &IBSTCreator_MovementAgent_vftable;
}

// @f4 0x142be5240
namespace ns_atexit_MovementHandlerAgentPlayerControlsActionTrigger_QClassAgentType_typeString {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char typeString_MovementHandlerAgentPlayerControlsAction;
void BSFixedString_dtor(void *object);

void atexit_MovementHandlerAgentPlayerControlsActionTrigger_QClassAgentType_typeString() { BSFixedString_dtor(&typeString_MovementHandlerAgentPlayerControlsAction); }
}   // namespace ns_atexit_MovementHandlerAgentPlayerControlsActionTrigger_QClassAgentType_typeString
