// Functions of bspathfinding/MovementHandlerAgentAnglePassThrough in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "NiMatrix3.h"
#include <DirectXMath.h>
#include <intrin.h>
#include "shared/MovementAgent.h"
#include "BSFixedString.h"
#include "MemoryManager.h"

// @f4 0x142547f30  bspathfinding/MovementHandlerAgentAnglePassThrough.cpp:23
namespace ns_MovementHandlerAgentAnglePassThrough_ctor {
extern void* MovementHandlerAgentAnglePassThrough_vftable_MovementAgent[];
extern void* MovementHandlerAgentAnglePassThrough_vftable_IMovementHandlerAgent[];
void MovementHandlerAgent_ctor(void* apThis);

void** MovementHandlerAgentAnglePassThrough_ctor(void** apThis)
{
	MovementHandlerAgent_ctor(apThis);
	apThis[0] = MovementHandlerAgentAnglePassThrough_vftable_MovementAgent;
	apThis[3] = MovementHandlerAgentAnglePassThrough_vftable_IMovementHandlerAgent;
	return apThis;
}
}   // namespace ns_MovementHandlerAgentAnglePassThrough_ctor

// @f4 0x142547f70  bspathfinding/MovementHandlerAgentAnglePassThrough.cpp:30
extern int S4_MovementHandlerAgentAnglePassThrough;
extern unsigned char typeString_MovementHandlerAgentAnglePassThrough[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_MovementHandlerAgentAnglePassThrough_QClassAgentType_typeString();

void* MovementHandlerAgentAnglePassThrough_GetAgentType()
{
    if ((S4_MovementHandlerAgentAnglePassThrough & 1) == 0)
    {
        S4_MovementHandlerAgentAnglePassThrough = S4_MovementHandlerAgentAnglePassThrough | 1;
        BSFixedString_ctor_char(typeString_MovementHandlerAgentAnglePassThrough, "Angle Pass Through");
        atexit_atonexit(atexit_MovementHandlerAgentAnglePassThrough_QClassAgentType_typeString);
    }
    return typeString_MovementHandlerAgentAnglePassThrough;
}

// @f4 0x142547fd0  bspathfinding/MovementHandlerAgentAnglePassThrough.cpp:38
namespace ns_MovementHandlerAgentAnglePassThrough_QClassAgentType {
extern int S4_MovementHandlerAgentAnglePassThrough;
extern unsigned char typeString_MovementHandlerAgentAnglePassThrough[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_MovementHandlerAgentAnglePassThrough_QClassAgentType_typeString();

void* MovementHandlerAgentAnglePassThrough_QClassAgentType()
{
    if ((S4_MovementHandlerAgentAnglePassThrough & 1) == 0)
    {
        S4_MovementHandlerAgentAnglePassThrough = S4_MovementHandlerAgentAnglePassThrough | 1;
        BSFixedString_ctor_char(typeString_MovementHandlerAgentAnglePassThrough, "Angle Pass Through");
        atexit_atonexit(atexit_MovementHandlerAgentAnglePassThrough_QClassAgentType_typeString);
    }
    return typeString_MovementHandlerAgentAnglePassThrough;
}
}   // namespace ns_MovementHandlerAgentAnglePassThrough_QClassAgentType

// @f4 0x142548030  bspathfinding/MovementHandlerAgentAnglePassThrough.cpp:47
// Returns a fixed byte-sized constant.
unsigned char MovementHandlerAgentAnglePassThrough_GetAgentSaveType() { return 4; }

// @f4 0x142548040  bspathfinding/MovementHandlerAgentAnglePassThrough.cpp:55
// Returns a fixed byte-sized constant.
unsigned char MovementHandlerAgentAnglePassThrough_QClassAgentSaveType() { return 4; }

// @f4 0x142548050  bspathfinding/MovementHandlerAgentAnglePassThrough.cpp:63
// src: modding community (NiPoint3)
struct AnglePassPoint3 {
    float x;
    float y;
    float z;
};

// src: reasoned layout: the agent's owner (slot 4 fills a point: its current angles)
class AnglePassOwner {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void GetAngles(AnglePassPoint3& angles);  // slot 4
};

// src: reasoned layout from this function: the movement parameters (limits at +0xA0, +0xA8, +0xC4)
struct AnglePassParameters {
    uint8_t unk00[0xa0];
    float limitX;    // A0
    float unkA4;
    float limitZ;    // A8
    uint8_t unkAC[0xc4 - 0xac];
    float unkC4;     // C4
};

// src: reasoned layout from this function: the output angles (+0x10 and +0x18)
struct AnglePassOutput {
    uint8_t unk00[0x10];
    float x;        // 10
    float unk14;
    float z;        // 18
};

// src: reasoned layout: what the handler is given (the parameters, then the output)
struct AnglePassContext {
    AnglePassParameters* parameters;  // 00
    AnglePassOutput* output;          // 08
};

float MovementUtils_ComputeRotationFromDelta(float value, float limit, float rate);  // limits one angle

// src: RTTI (.?AVMovementHandlerAgentAnglePassThrough@@; the owner pointer sits just before this part)
struct AnglePassThroughView {
    AnglePassOwner* owner;  // -08
    void* vtable;           // 00 (this)
};

// src: RTTI (slot 2 of MovementHandlerAgentAnglePassThrough's vtable); the function's name is not known. Passes the
// owner's current angles through, each limited by the parameters, into the output.
void MovementHandlerAgentAnglePassThrough_UpdateSmallDelta(void* handler, AnglePassContext* context)
{
    AnglePassThroughView* view = reinterpret_cast<AnglePassThroughView*>(static_cast<char*>(handler) - 8);
    AnglePassPoint3 angles;
    view->owner->GetAngles(angles);
    context->output->z = MovementUtils_ComputeRotationFromDelta(angles.z, context->parameters->limitZ, context->parameters->unkC4);
    context->output->x = MovementUtils_ComputeRotationFromDelta(angles.x, context->parameters->limitX, context->parameters->unkC4);
}

// @f4 0x1425480d0  bspathfinding/MovementHandlerAgentAnglePassThrough.cpp:75
class MovementHandlerAgentAnglePassThrough;

void MovementHandlerAgentAnglePassThrough_UpdateLargeDelta(MovementHandlerAgentAnglePassThrough*)
{
}

// @f4 0x1425480e0  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_MovementHandlerAgentAnglePassThrough {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementHandlerAgentAnglePassThrough;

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
class AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentAnglePassThrough, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > : public BSTDerivedCreator<MovementHandlerAgentAnglePassThrough, MovementAgent > {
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
class AutoRegisterCreator<MovementHandlerAgentAnglePassThrough, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentAnglePassThrough, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<MovementHandlerAgentAnglePassThrough, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentAnglePassThrough, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_MovementHandlerAgentAnglePassThrough

// @f4 0x142548130  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_MovementHandlerAgentAnglePassThrough {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementAgent;
class MovementHandlerAgentAnglePassThrough;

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
AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentAnglePassThrough, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<MovementAgent>* creator = this;
    BSTSingletonImplicit_QInstance_MovementAgent()->creators.BSTScatterTableBase_SetAtImpl_MovementAgent(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_MovementHandlerAgentAnglePassThrough

// @f4 0x142548180  bspathfinding/MovementAgent.h:166
namespace ns_AutoRegisterMovementAgentCreator_ctor_MovementHandlerAgentAnglePassThrough {
struct BSFixedString;   // src: PDB 1.10.155

// BSTFactoryManager<BSFixedString,IBSTCreator<MovementAgent>,64,BSTSingletonImplicit> // src: PDB 1.10.155
struct FactoryManager
{
    void* singletonData;     // +0
    char factories[1];       // +8 scatter table
};

// AutoRegisterMovementAgentCreator<MovementHandlerAgentAnglePassThrough> // src: PDB 1.10.155
struct AutoRegisterMovementAgentCreator
{
    AutoRegisterMovementAgentCreator* AutoRegisterMovementAgentCreator_ctor_MovementHandlerAgentAnglePassThrough(const BSFixedString* arIdentifier, unsigned char aucSaveType);

    void* vftable;           // +0
};

// vftables of the base and derived AutoRegisterFactory/AutoRegisterMovementAgentCreator specializations.
extern char AutoRegisterFactory_vftable_MovementHandlerAgentAnglePassThrough[];    // src: PDB 1.10.155 — AutoRegisterFactory vftable
extern char AutoRegisterMovementAgentCreator_vftable_MovementHandlerAgentAnglePassThrough[];    // src: PDB 1.10.155 — AutoRegisterMovementAgentCreator vftable

extern "C" FactoryManager* BSTSingletonImplicit_QInstance_MovementAgent();                                   // src: PDB 1.10.155 — QInstance
extern "C" void BSTScatterTableBase_SetAtImpl_MovementAgent(void* table, const BSFixedString* id, AutoRegisterMovementAgentCreator** outCreator); // src: PDB 1.10.155 — SetAtImpl
extern "C" void MovementAgent_RegisterSaveType(unsigned char saveType, const BSFixedString* id); // src: PDB 1.10.155 — RegisterSaveType

// AutoRegisterMovementAgentCreator<MovementHandlerAgentAnglePassThrough>::AutoRegisterMovementAgentCreator // src: PDB 1.10.155
AutoRegisterMovementAgentCreator* AutoRegisterMovementAgentCreator::AutoRegisterMovementAgentCreator_ctor_MovementHandlerAgentAnglePassThrough(const BSFixedString* arIdentifier, unsigned char aucSaveType)
{
    AutoRegisterMovementAgentCreator* registeredCreator = this;
    this->vftable = &AutoRegisterFactory_vftable_MovementHandlerAgentAnglePassThrough;

    FactoryManager* instance = BSTSingletonImplicit_QInstance_MovementAgent();
    BSTScatterTableBase_SetAtImpl_MovementAgent(&instance->factories, arIdentifier, &registeredCreator);

    this->vftable = &AutoRegisterMovementAgentCreator_vftable_MovementHandlerAgentAnglePassThrough;
    MovementAgent_RegisterSaveType(aucSaveType, arIdentifier);
    return this;
}
}   // namespace ns_AutoRegisterMovementAgentCreator_ctor_MovementHandlerAgentAnglePassThrough

// @f4 0x142548260
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MovementHandlerAgentAnglePassThrough {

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

template <class Agent>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}

    IBSTCreator* AutoRegisterCreator_scalar_deleting_dtor_MovementHandlerAgentAnglePassThrough(uint8_t deleteFlags)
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
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MovementHandlerAgentAnglePassThrough

// @f4 0x1425482b0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MovementHandlerAgentAnglePassThrough {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<MovementAgent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_MovementHandlerAgentAnglePassThrough(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::AutoRegisterFactory_scalar_deleting_dtor_MovementHandlerAgentAnglePassThrough(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MovementHandlerAgentAnglePassThrough

// @f4 0x142548300
namespace ns_AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementHandlerAgentAnglePassThrough {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<MovementAgent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementHandlerAgentAnglePassThrough(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementHandlerAgentAnglePassThrough(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementHandlerAgentAnglePassThrough

// @f4 0x142548350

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
//   BSTDerivedCreator<MovementHandlerAgentAnglePassThrough, MovementAgent>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementAgent>* BSTDerivedCreator_MovementHandlerAgentAnglePassThrough_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* creator, uint32_t flags)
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

// @f4 0x1425483a0
namespace ns_MovementHandlerAgentAnglePassThrough_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void MovementHandlerAgent_dtor(void*, int);

void* MovementHandlerAgentAnglePassThrough_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    MovementHandlerAgent_dtor(apArg1, apArg2);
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
}   // namespace ns_MovementHandlerAgentAnglePassThrough_scalar_deleting_dtor

// @f4 0x142548400  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_MovementHandlerAgentAnglePassThrough {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

// src: RTTI vtable ??_7MovementHandlerAgentAnglePassThrough@@6B@
extern const void* const MovementHandlerAgentAnglePassThrough_vftable_MovementAgent[];
// src: RTTI vtable ??_7MovementHandlerAgentAnglePassThrough@@6BIMovementHandlerAgent@@@
extern const void* const MovementHandlerAgentAnglePassThrough_vftable_IMovementHandlerAgent[];

// MovementHandlerAgentAnglePassThrough (src: RTTI), 0x20 bytes
struct MovementHandlerAgentAnglePassThrough {
    const void* const* vtable;
    char unknown08[0x10];
    const void* const* vtableIMovementHandlerAgent;
};

// base class constructor
void MovementHandlerAgent_ctor(MovementHandlerAgentAnglePassThrough* object);

// src: RTTI (allocates and constructs a MovementHandlerAgentAnglePassThrough)
MovementHandlerAgentAnglePassThrough* CreateMovementHandlerAgentAnglePassThrough()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MovementHandlerAgentAnglePassThrough* object = static_cast<MovementHandlerAgentAnglePassThrough*>(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(MovementHandlerAgentAnglePassThrough), 0, false));
    if (object) {
        MovementHandlerAgent_ctor(object);
        object->vtable = MovementHandlerAgentAnglePassThrough_vftable_MovementAgent;
        object->vtableIMovementHandlerAgent = MovementHandlerAgentAnglePassThrough_vftable_IMovementHandlerAgent;
        return object;
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_MovementHandlerAgentAnglePassThrough

// @f4 0x142548470  bssystem/bstcreatefactory.h:111
#pragma push_macro("MovementAgent_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef MovementAgent_DESTRUCTOR_DECLARED
#define MovementAgent_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_MovementHandlerAgentAnglePassThrough(void*, MovementAgent* product)
{
    delete product;
}
#pragma pop_macro("MovementAgent_DESTRUCTOR_DECLARED")

// @f4 0x142b3e380  bscore/bscoremath.h:47
namespace ns_init_DEG_15_MovementHandlerAgentAnglePassThrough {
extern float DEG_1_MovementHandlerAgentAnglePassThrough;
extern float real_41700000;
extern float DEG_15_MovementHandlerAgentAnglePassThrough;

void init_DEG_15_MovementHandlerAgentAnglePassThrough()
{
	DEG_15_MovementHandlerAgentAnglePassThrough = real_41700000 * DEG_1_MovementHandlerAgentAnglePassThrough;
}
}   // namespace ns_init_DEG_15_MovementHandlerAgentAnglePassThrough

// @f4 0x142b3e3a0  bscore/bscoremath.h:44
extern float DEG_TO_RAD_MovementHandlerAgentAnglePassThrough;
extern float DEG_1_MovementHandlerAgentAnglePassThrough;

void init_DEG_1_MovementHandlerAgentAnglePassThrough()
{
    DEG_1_MovementHandlerAgentAnglePassThrough = DEG_TO_RAD_MovementHandlerAgentAnglePassThrough;
}

// @f4 0x142b3e4e0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementHandlerAgentAnglePassThrough {
extern float DEG_15_MovementHandlerAgentAnglePassThrough;
extern float fMaxAngleToConsiderForwardC_MovementHandlerAgentAnglePassThrough;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementHandlerAgentAnglePassThrough()
{
    fMaxAngleToConsiderForwardC_MovementHandlerAgentAnglePassThrough = DEG_15_MovementHandlerAgentAnglePassThrough;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementHandlerAgentAnglePassThrough

// @f4 0x142b3e500  bspathfinding/MovementDefines.h:205
extern float DEG_1_MovementHandlerAgentAnglePassThrough;
extern float fSmallAngleS_MovementHandlerAgentAnglePassThrough;

void init_Movement_Constants_fSmallAngleS_MovementHandlerAgentAnglePassThrough()
{
    fSmallAngleS_MovementHandlerAgentAnglePassThrough = DEG_1_MovementHandlerAgentAnglePassThrough;
}

// @f4 0x142b3e520  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MovementHandlerAgentAnglePassThrough {
extern float DEG_1_MovementHandlerAgentAnglePassThrough;
extern float fSmallAngleSpeedS_MovementHandlerAgentAnglePassThrough;

void init_Movement_Constants_fSmallAngleSpeedS_MovementHandlerAgentAnglePassThrough()
{
    fSmallAngleSpeedS_MovementHandlerAgentAnglePassThrough = DEG_1_MovementHandlerAgentAnglePassThrough;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MovementHandlerAgentAnglePassThrough

// @f4 0x142c03a00
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_MovementAgent_vftable;
extern void* autoRegisterMovementHandlerAgentAnglePassThrough;

void atexit_autoRegisterMovementHandlerAgentAnglePassThrough()
{
    autoRegisterMovementHandlerAgentAnglePassThrough = &IBSTCreator_MovementAgent_vftable;
}

// @f4 0x142c03a10
namespace ns_atexit_MovementHandlerAgentAnglePassThrough_QClassAgentType_typeString {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char typeString_MovementHandlerAgentAnglePassThrough;
void BSFixedString_dtor(void *object);

void atexit_MovementHandlerAgentAnglePassThrough_QClassAgentType_typeString() { BSFixedString_dtor(&typeString_MovementHandlerAgentAnglePassThrough); }
}   // namespace ns_atexit_MovementHandlerAgentAnglePassThrough_QClassAgentType_typeString
