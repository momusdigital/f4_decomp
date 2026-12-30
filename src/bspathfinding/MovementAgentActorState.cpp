// Functions of bspathfinding/MovementAgentActorState in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <intrin.h>
#include <stdint.h>
#include <xmmintrin.h>
#include "shared/CreatorObject.h"
#include "shared/FactoryBase.h"
#include "shared/MovementAgent.h"
#include "shared/RefCounted.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "shared/BSTDerivedCreator.h"
#include "shared/IMovementControllerRegisterInterface.h"

// @f4 0x142502540  bspathfinding/MovementAgentActorState.cpp:55
namespace ns_MovementAgentActorState_ctor {
struct MovementAgentActorState;
struct Object2;
struct Object3;

struct Object3
{
    void* volatile m0;
};

class IMovementControllerRegisterInterface;
class MovementParameters;
struct MovementAgentActorState
{
    void* m0;
    uint8_t pad8[0x10];
    void* m18;
    void* m20;
    void* m28;
    int CurrentFaceTarget_eType;
    float CurrentFaceTarget_Point_x;
    float CurrentFaceTarget_Point_y;
    float CurrentFaceTarget_Point_z;
    int CurrentFaceTarget_fAngle;
    int CurrentFaceTarget_fAngleToleranceCCW;
    __int64 m48;
    IMovementControllerRegisterInterface* pRegisterInterface;
    int eState;
    uint8_t pad5c[0x4];
    void* spParameters;
    unsigned char m68;
    uint8_t pad69[0x7];
    int ePriority;

    void* MovementAgentActorState_ctor();
};

struct Object2
{
    void* m0;
    int m8;
    uint8_t padc[0x4];
    float m10;
    float m14;
    float m18;
    int m1c;
    int m20;
    int m24;
    int m28;
};

extern float NiPoint3_INFINITY_POINT3;
extern float NiPoint3_INFINITY_POINT3_y;
extern float NiPoint3_INFINITY_POINT3_z;
extern float DefaultRotationSpeedMultS_MovementAgentActorState;
extern float DefaultRotationSpeedMultS_y_MovementAgentActorState;
extern float DefaultRotationSpeedMultS_z_MovementAgentActorState;
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MovementParameters_vftable[];
extern unsigned char MovementAgentActorState_vftable_MovementAgent[];
extern unsigned char MovementAgentActorState_vftable_IMovementPlannerAgent[];
extern unsigned char MovementAgentActorState_vftable_IMovementSetState[];
extern unsigned char MovementAgentActorState_vftable_IMovementQueryState[];
extern unsigned char MemoryManager_Instance_cbuffer[];
Object2* MemoryManager_Allocate(void*, int, int, int);
void* MemoryManager_UpdateInitState(void*, void*);
Object3* BSReadWriteLock_ctor(void*);
void* MovementPlannerAgent_ctor(void*);

void* MovementAgentActorState::MovementAgentActorState_ctor()
{
    MovementAgentActorState* apArg1 = this;
    MovementPlannerAgent_ctor(apArg1);
    apArg1->m0 = MovementAgentActorState_vftable_MovementAgent;
    apArg1->m18 = MovementAgentActorState_vftable_IMovementPlannerAgent;
    apArg1->m20 = MovementAgentActorState_vftable_IMovementSetState;
    apArg1->m28 = MovementAgentActorState_vftable_IMovementQueryState;
    (&apArg1->CurrentFaceTarget_eType)[0] = 0;
    apArg1->CurrentFaceTarget_Point_x = NiPoint3_INFINITY_POINT3;
    apArg1->CurrentFaceTarget_Point_y = NiPoint3_INFINITY_POINT3_y;
    (&apArg1->CurrentFaceTarget_Point_z)[0] = NiPoint3_INFINITY_POINT3_z;
    apArg1->CurrentFaceTarget_fAngle = 0;
    apArg1->CurrentFaceTarget_fAngleToleranceCCW = 0x7f7fffff;
    apArg1->m48 = 0x7f7fffff;
    apArg1->pRegisterInterface = 0;
    apArg1->eState = 1;
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Object2* result3 = (Object2*)(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0 + 0x30, 0, 0));
    Object2* value4;
    if (result3 != 0)
    {
        result3->m8 = 0;
        result3->m0 = MovementParameters_vftable;
        result3->m10 = DefaultRotationSpeedMultS_MovementAgentActorState;
        result3->m14 = DefaultRotationSpeedMultS_y_MovementAgentActorState;
        (&result3->m18)[0] = DefaultRotationSpeedMultS_z_MovementAgentActorState;
        result3->m1c = 0;
        result3->m20 = 0x3f800000;
        result3->m24 = 0x3f800000;
        result3->m28 = 0x3f800000;
        value4 = result3;
    }
    else
    {
        value4 = 0;
    }
    apArg1->spParameters = value4;
    if (value4 != 0)
    {
        _InterlockedIncrement((long*)&value4->m8);
    }
    (void)*BSReadWriteLock_ctor(&apArg1->m68);
    apArg1->ePriority = 0;
    return apArg1;
}
}   // namespace ns_MovementAgentActorState_ctor

// @f4 0x142502680  bspathfinding/MovementAgentActorState.cpp:60
namespace ns_MovementAgentActorState_dtor {
extern "C" void IMovementInterface_dtor(void* self);
extern "C" void MovementPlannerAgent_dtor(void* self);
extern "C" void* IMovementSetState_TypeString;
extern "C" void* IMovementQueryState_TypeString;
extern "C" void* MovementAgentActorState_vftable_MovementAgent;
extern "C" void* MovementAgentActorState_vftable_IMovementPlannerAgent;
extern "C" void* MovementAgentActorState_vftable_IMovementSetState;
extern "C" void* MovementAgentActorState_vftable_IMovementQueryState;
extern "C" void* IMovementQueryState_vftable;
extern "C" void* IMovementSetState_vftable;

class MovementParameters;
struct MovementAgentActorState {
    void* vtbl00;
    uint8_t unk08[0x10];
    void* vtbl18;
    void* vtbl20;
    void* vtbl28;
    uint8_t unk30[0x20];
    IMovementControllerRegisterInterface* pRegisterInterface;
    uint8_t unk58[8];
    MovementParameters* spParameters;
};

extern "C" void MovementAgentActorState_dtor(MovementAgentActorState* self)
{
    self->vtbl00 = &MovementAgentActorState_vftable_MovementAgent;
    self->vtbl18 = &MovementAgentActorState_vftable_IMovementPlannerAgent;
    self->vtbl20 = &MovementAgentActorState_vftable_IMovementSetState;
    self->vtbl28 = &MovementAgentActorState_vftable_IMovementQueryState;

    void* p50 = self->pRegisterInterface;
    if (p50 != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(p50);
        reinterpret_cast<void(*)(void*, void*)>(vtbl[4])(p50, &IMovementSetState_TypeString);
        void* p50b = self->pRegisterInterface;
        void** vtbl2 = *reinterpret_cast<void***>(p50b);
        reinterpret_cast<void(*)(void*, void*)>(vtbl2[4])(p50b, &IMovementQueryState_TypeString);
        self->pRegisterInterface = nullptr;
    }

    void* p60 = self->spParameters;
    if (p60 != nullptr) {
        RefCounted* rc = reinterpret_cast<RefCounted*>(p60);
        if (_InterlockedDecrement(&rc->refCount) == 0) {
            void** vtbl = *reinterpret_cast<void***>(p60);
            delete reinterpret_cast<IMovementControllerRegisterInterface*>(p60);
        }
    }

    self->vtbl28 = &IMovementQueryState_vftable;
    IMovementInterface_dtor(&self->vtbl28);
    self->vtbl20 = &IMovementSetState_vftable;
    IMovementInterface_dtor(&self->vtbl20);
    MovementPlannerAgent_dtor(self);
}
}   // namespace ns_MovementAgentActorState_dtor

// @f4 0x142502750  bspathfinding/MovementAgentActorState.cpp:70
namespace ns_MovementAgentActorState_RegisterWithController {
class MovementAgentActorState;

extern const void* IMovementSetState_TypeString;  // an interface id
extern const void* IMovementQueryState_TypeString;  // an interface id

struct IMovementControllerRegisterInterface {
    virtual void Unused0();
    virtual void Find(const void* const* id, void* result);
};

// src: RTTI (slot 4 of MovementAgentActorState's vtable); the function's name is not known. Keeps the registry at
// +0x50 and asks it for its two interfaces, stored at +0x20 and +0x28.
void MovementAgentActorState_RegisterWithController(MovementAgentActorState* object, IMovementControllerRegisterInterface& arRegisterInterface)
{
    char* bytes = reinterpret_cast<char*>(object);
    *reinterpret_cast<IMovementControllerRegisterInterface**>(bytes + 0x50) = &arRegisterInterface;
    arRegisterInterface.Find(&IMovementSetState_TypeString, bytes + 0x20);
    (*reinterpret_cast<IMovementControllerRegisterInterface**>(bytes + 0x50))->Find(&IMovementQueryState_TypeString, bytes + 0x28);
}
}   // namespace ns_MovementAgentActorState_RegisterWithController

// @f4 0x1425027a0  bspathfinding/MovementAgentActorState.cpp:86
namespace ns_MovementAgentActorState_UnregisterWithController {
class MovementAgentActorState;

extern const void* IMovementSetState_TypeString;  // an interface id
extern const void* IMovementQueryState_TypeString;  // an interface id

struct IMovementControllerRegisterInterface {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Remove(const void* const* id);
};

// src: RTTI (slot 10 of MovementAgentActorState's vtable); the function's name is not known. Withdraws its two
// interfaces from the registry kept at +0x50 and forgets the registry.
void MovementAgentActorState_UnregisterWithController(MovementAgentActorState* object)
{
    IMovementControllerRegisterInterface*& registry = *reinterpret_cast<IMovementControllerRegisterInterface**>(reinterpret_cast<char*>(object) + 0x50);
    if (registry) {
        registry->Remove(&IMovementSetState_TypeString);
        registry->Remove(&IMovementQueryState_TypeString);
        registry = 0;
    }
}
}   // namespace ns_MovementAgentActorState_UnregisterWithController

// @f4 0x1425027f0  bspathfinding/MovementAgentActorState.cpp:99
namespace ns_MovementAgentActorState_Activate {
class MovementAgentActorState;

struct IMovementState {
    virtual void Unused0();
    virtual uint32_t GetValue();
};

// src: RTTI (slot 6 of MovementAgentActorState's vtable); the function's name is not known. Caches the value the object at +0x10
// reports (its second virtual function) in the 32-bit member at +0x4C.
void MovementAgentActorState_Activate(MovementAgentActorState* object)
{
    char* bytes = reinterpret_cast<char*>(object);
    *reinterpret_cast<uint32_t*>(bytes + 0x4C) = (*reinterpret_cast<IMovementState**>(bytes + 0x10))->GetValue();
}
}   // namespace ns_MovementAgentActorState_Activate

// @f4 0x142502820  bspathfinding/MovementAgentActorState.cpp:107
namespace ns_MovementAgentActorState_Init {
struct MovementAgentActorState
{
    uint8_t unknown000[0x58];
    uint32_t eState;
    uint8_t unknown05c[0x14];
    uint32_t ePriority;
};

struct BSPathingStreamRead
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020(uint32_t* value);
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050(uint8_t* flag);
};

void MovementAgentActorState_Init(MovementAgentActorState* object, BSPathingStreamRead& source)
{
    uint32_t value;
    source.unknown020(&value);
    object->ePriority = value;
    uint8_t flag = 1;
    source.unknown050(&flag);
    object->eState = flag ? 1 : 2;
}
}   // namespace ns_MovementAgentActorState_Init

// @f4 0x142502880  bspathfinding/MovementAgentActorState.cpp:121
namespace ns_MovementAgentActorState_GetAgentType {
struct FixedString;

extern FixedString typeString_MovementAgentActorState;
extern uint32_t S4_MovementAgentActorState;
void atexit_MovementAgentActorState_QClassAgentType_typeString_address();

void BSFixedString_ctor_char(FixedString* text, const char* value);
int atexit_atonexit(void (*callback)());

FixedString* MovementAgentActorState_GetAgentType()
{
    FixedString* label = &typeString_MovementAgentActorState;
    if (!(S4_MovementAgentActorState & 1))
    {
        S4_MovementAgentActorState |= 1;
        BSFixedString_ctor_char(label, "Actor State");
        atexit_atonexit(atexit_MovementAgentActorState_QClassAgentType_typeString_address);
    }
    return label;
}
}   // namespace ns_MovementAgentActorState_GetAgentType

// @f4 0x1425028e0  bspathfinding/MovementAgentActorState.cpp:128
namespace ns_MovementAgentActorState_QClassAgentType {
extern int S4_MovementAgentActorState;
extern unsigned char typeString_MovementAgentActorState[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_MovementAgentActorState_QClassAgentType_typeString();

void* MovementAgentActorState_QClassAgentType()
{
    if ((S4_MovementAgentActorState & 1) == 0)
    {
        S4_MovementAgentActorState = S4_MovementAgentActorState | 1;
        BSFixedString_ctor_char(typeString_MovementAgentActorState, "Actor State");
        atexit_atonexit(atexit_MovementAgentActorState_QClassAgentType_typeString);
    }
    return typeString_MovementAgentActorState;
}
}   // namespace ns_MovementAgentActorState_QClassAgentType

// @f4 0x142502940  bspathfinding/MovementAgentActorState.cpp:136
// Reports the object's type tag.
char MovementAgentActorState_GetAgentSaveType()
{
    return 0x0A;
}

// @f4 0x142502950  bspathfinding/MovementAgentActorState.cpp:143
// Returns a small constant tag.
unsigned char MovementAgentActorState_QClassAgentSaveType()
{
    return 0x0A;
}

// @f4 0x142502b60  bspathfinding/MovementAgentActorState.cpp:189
namespace ns_MovementAgentActorState_UpdateLargeDelta {
class MovementAgentActorState;

void MovementAgentActorState_UpdateLargeDelta(MovementAgentActorState*)
{
}
}   // namespace ns_MovementAgentActorState_UpdateLargeDelta

// @f4 0x142502b70  bspathfinding/MovementAgentActorState.cpp:195
namespace ns_MovementAgentActorState_SetFaceTarget {
extern const float real_3f800000;  // a float constant
extern const float DefaultRotationSpeedMultS_z_MovementAgentActorState;  // a float setting

struct MovementAgentActorState {
    virtual void Unused0();
    virtual void Update(void* context, float first, float second);
};

// src: RTTI (slot 2 of MovementAgentActorState's vtable); the function's name is not known. Calls the object's second
// virtual function with the context it is given, DefaultRotationSpeedMultS_z_MovementAgentActorState and real_3f800000.
void MovementAgentActorState_SetFaceTarget(MovementAgentActorState* object, void* arNewFaceTargetC)
{
    object->Update(arNewFaceTargetC, DefaultRotationSpeedMultS_z_MovementAgentActorState, real_3f800000);
}
}   // namespace ns_MovementAgentActorState_SetFaceTarget

// @f4 0x142502c60  bspathfinding/MovementAgentActorState.cpp:228
namespace ns_MovementAgentActorState_QFaceTarget {
class MovementAgentActorState;


void BSReadWriteLock_LockForRead(BSReadWriteLock* lock) throw();  // BSReadWriteLock::LockForRead
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock) throw();  // BSReadWriteLock::UnlockRead

// src: modding community (BSAutoReadLock: locks for reading for its lifetime)
struct BSAutoReadLock {
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~BSAutoReadLock()
    {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }

    BSReadWriteLock* lock;
};

// src: RTTI (slot 1 of MovementAgentActorState's vtable); the function's name is not known. Takes and drops the read
// lock at +0x40 and returns the interface at +0x8.
char* MovementAgentActorState_QFaceTarget(MovementAgentActorState* object)
{
    char* bytes = reinterpret_cast<char*>(object);
    {
        BSAutoReadLock locker(reinterpret_cast<BSReadWriteLock*>(bytes + 0x40));
    }
    return bytes + 8;
}
}   // namespace ns_MovementAgentActorState_QFaceTarget

// @f4 0x142502e00  bspathfinding/MovementAgentActorState.cpp:285
// src: reasoned layout from this function: the save stream's virtual writers (slot 1 a float, slot 4 a 32-bit value)
class MovementSaveStream {
public:
    virtual void v00();
    virtual void WriteFloat(float value);
    virtual void v02();
    virtual void v03();
    virtual void WriteUInt32(uint32_t value);
};

// src: reasoned layout from this function: the actor's movement data (a point at +0x10, a speed at +0x28)
struct MovementActorData {
    uint8_t unk00[0x10];
    float x;       // 10
    float y;       // 14
    float z;       // 18
    uint8_t unk1C[0xc];
    float speed;   // 28
};

// src: RTTI (.?AVMovementAgentActorState@@, a MovementAgent); fields from this function
struct MovementAgentActorStateView {
    uint8_t unk00[0x30];
    uint8_t unk30[0x28];       // 30
    uint32_t unk58;            // 58
    uint8_t unk5C[4];
    MovementActorData* data;   // 60
    uint8_t unk68[8];
    uint32_t unk70;            // 70
};

void BSPathingFaceTarget_Write(void* value, MovementSaveStream* stream);   // saves the member at +0x30

// src: RTTI (slot 11 of MovementAgentActorState's vtable); the function's name is not known. Saves the member at
// +0x30, the data's point and speed, then the values at +0x58 and +0x70.
void MovementAgentActorState_SaveGame(MovementAgentActorStateView* state, MovementSaveStream* stream)
{
    BSPathingFaceTarget_Write(state->unk30, stream);
    MovementActorData* data = state->data;
    stream->WriteFloat(data->x);
    stream->WriteFloat(data->y);
    stream->WriteFloat(data->z);
    stream->WriteFloat(state->data->speed);
    stream->WriteUInt32(state->unk58);
    stream->WriteUInt32(state->unk70);
}

// @f4 0x142503110  bspathfinding/bspathingstream.h:142
namespace ns_BSPathingStreamRead_ReadEnum_MovementAgentActorState {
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
}   // namespace ns_BSPathingStreamRead_ReadEnum_MovementAgentActorState

// @f4 0x142503130  bspathfinding/bspathingstream.h:142
namespace ns_BSPathingStreamRead_ReadEnum_MovementAgentActorState_STATE {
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
}   // namespace ns_BSPathingStreamRead_ReadEnum_MovementAgentActorState_STATE

// @f4 0x142503160  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_MovementAgentActorState {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementAgentActorState;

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
class AutoRegisterFactory<BSTDerivedCreator<MovementAgentActorState, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > : public BSTDerivedCreator<MovementAgentActorState, MovementAgent > {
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
class AutoRegisterCreator<MovementAgentActorState, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<MovementAgentActorState, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<MovementAgentActorState, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<MovementAgentActorState, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_MovementAgentActorState

// @f4 0x1425031b0  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_MovementAgentActorState {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementAgent;
class MovementAgentActorState;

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
AutoRegisterFactory<BSTDerivedCreator<MovementAgentActorState, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<MovementAgent>* creator = this;
    BSTSingletonImplicit_QInstance_MovementAgent()->creators.BSTScatterTableBase_SetAtImpl_MovementAgent(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_MovementAgentActorState

// @f4 0x142503200  bspathfinding/MovementAgent.h:166
namespace ns_AutoRegisterMovementAgentCreator_MovementAgentActorState_ctor {
// Vtables stored into the object during construction.
extern void* AutoRegisterFactory_vftable_MovementAgentActorState;
extern void* AutoRegisterMovementAgentCreator_MovementAgentActorState_vftable;

FactoryBase* BSTSingletonImplicit_QInstance_MovementAgent(CreatorObject* object);
void BSTScatterTableBase_SetAtImpl_MovementAgent(void* subobject, void* manager, CreatorObject** owner);
void MovementAgent_RegisterSaveType(bool flag, void* manager);

// Constructs the creator: registers it with the factory manager
// under the factory vtable, then switches to the creator's own vtable and finishes the registration.
CreatorObject* AutoRegisterMovementAgentCreator_MovementAgentActorState_ctor(CreatorObject* object, void* arIdentifier, bool aucSaveType)
{
    object->vtable = &AutoRegisterFactory_vftable_MovementAgentActorState;
    CreatorObject* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_MovementAgent(object);
    BSTScatterTableBase_SetAtImpl_MovementAgent(&base->field_08, arIdentifier, &self);
    object->vtable = &AutoRegisterMovementAgentCreator_MovementAgentActorState_vftable;
    MovementAgent_RegisterSaveType(aucSaveType, arIdentifier);
    return object;
}
}   // namespace ns_AutoRegisterMovementAgentCreator_MovementAgentActorState_ctor

// @f4 0x142503300  bspathfinding/movementmodifiers.h:76
namespace ns_WeightedModifier_operator_assign {
struct RefCounted {
    void** vtable;
    volatile long refCount;
    uint32_t unk0c;
};

struct Obj {
    uint32_t unk00;
    uint32_t pad04;
    RefCounted* ptr;
};

typedef void (*FUN_VTABLE_DTOR)(RefCounted*, int);

extern "C" Obj* WeightedModifier_operator_assign(Obj* self, Obj* aModifier)
{
    self->unk00 = aModifier->unk00;
    RefCounted* newPtr = aModifier->ptr;
    RefCounted* oldPtr = self->ptr;
    if (newPtr != oldPtr) {
        if (newPtr != nullptr) {
            _InterlockedIncrement(&newPtr->refCount);
        }
        self->ptr = newPtr;
        if (oldPtr != nullptr) {
            if (_InterlockedDecrement(&oldPtr->refCount) == 0) {
                FUN_VTABLE_DTOR dtor =
                    reinterpret_cast<FUN_VTABLE_DTOR>(oldPtr->vtable[0]);
                dtor(oldPtr, 1);
            }
        }
    }
    return self;
}
}   // namespace ns_WeightedModifier_operator_assign

// @f4 0x142503370
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MovementAgentActorState {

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
//   AutoRegisterCreator<MovementAgentActorState, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementAgent>* AutoRegisterCreator_MovementAgentActorState_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* creator, uint32_t flags)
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
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MovementAgentActorState

// @f4 0x1425033c0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MovementAgentActorState {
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

	void* AutoRegisterFactory_scalar_deleting_dtor_MovementAgentActorState(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::AutoRegisterFactory_scalar_deleting_dtor_MovementAgentActorState(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MovementAgentActorState

// @f4 0x142503410
namespace ns_AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementAgentActorState {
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

	void* AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementAgentActorState(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementAgentActorState(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementAgentActorState

// @f4 0x142503460
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_MovementAgentActorState {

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
//   BSTDerivedCreator<MovementAgentActorState, MovementAgent>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementAgent>* BSTDerivedCreator_MovementAgentActorState_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* creator, uint32_t flags)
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
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_MovementAgentActorState

// @f4 0x1425034b0
namespace ns_IMovementSetState_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void IMovementInterface_dtor(void* object);

// src: RTTI (IMovementSetState, vtable slot 0 is its scalar deleting destructor)
class IMovementSetState
{
public:
	virtual ~IMovementSetState() { IMovementInterface_dtor(this); }

	void* IMovementSetState_scalar_deleting_dtor(unsigned int flags);
};

void* IMovementSetState::IMovementSetState_scalar_deleting_dtor(unsigned int flags)
{
	this->IMovementSetState::~IMovementSetState();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_IMovementSetState_scalar_deleting_dtor

// @f4 0x142503510
namespace ns_MovementAgentActorState_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void MovementAgentActorState_dtor(void*, int);

void* MovementAgentActorState_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    MovementAgentActorState_dtor(apArg1, apArg2);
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
}   // namespace ns_MovementAgentActorState_scalar_deleting_dtor

// @f4 0x142503570  bssystem/bstcreatefactory.h:110

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed


class MovementAgentActorState;


void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
MovementAgent* MovementAgentActorState_ctor(void* memory);  // MovementAgentActorState's constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<MovementAgentActorState, MovementAgent>'s vtable, shared by the factory classes built on it). Makes a new MovementAgentActorState on the
// engine heap for this creator.
MovementAgent* Create(BSTDerivedCreator<MovementAgentActorState, MovementAgent>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x78, 0, false);
    if (memory) {
        return MovementAgentActorState_ctor(memory);
    }
    return 0;
}

// @f4 0x1425035c0  bssystem/bstcreatefactory.h:111
#pragma push_macro("MovementAgent_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef MovementAgent_DESTRUCTOR_DECLARED
#define MovementAgent_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_MovementAgentActorState_MovementAgent_Destroy(void*, MovementAgent* product)
{
    delete product;
}
#pragma pop_macro("MovementAgent_DESTRUCTOR_DECLARED")

// @f4 0x142b3aa70  bspathfinding/MovementAgentActorState.cpp:40
namespace ns_init_IMovementQueryState_TypeString {
class BSFixedString;

extern BSFixedString IMovementQueryState_TypeString;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_IMovementQueryState_TypeString();

// src: The initializer's string literal supplies the name.
void InitializeIMovementQueryStateFixedString()
{
    BSFixedString_ctor_char(&IMovementQueryState_TypeString, "IMovementQueryState");
    atexit_atonexit(atexit_IMovementQueryState_TypeString);
}
}   // namespace ns_init_IMovementQueryState_TypeString

// @f4 0x142b3aaa0  bspathfinding/MovementAgentActorState.cpp:39
namespace ns_init_IMovementSetState_TypeString {
class BSFixedString;

extern BSFixedString IMovementSetState_TypeString;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_IMovementSetState_TypeString();

// src: The initializer's string literal supplies the name.
void InitializeIMovementSetStateFixedString()
{
    BSFixedString_ctor_char(&IMovementSetState_TypeString, "IMovementSetState");
    atexit_atonexit(atexit_IMovementSetState_TypeString);
}
}   // namespace ns_init_IMovementSetState_TypeString

// @f4 0x142b3aad0  bscore/bscoremath.h:47
extern float DEG_1_MovementAgentActorState;
extern float real_41700000;
extern float DEG_15_MovementAgentActorState;

void init_DEG_15_MovementAgentActorState()
{
	DEG_15_MovementAgentActorState = real_41700000 * DEG_1_MovementAgentActorState;
}

// @f4 0x142b3aaf0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_MovementAgentActorState {
extern float DEG_TO_RAD_MovementAgentActorState;
extern float DEG_1_MovementAgentActorState;

void init_DEG_1_MovementAgentActorState()
{
    DEG_1_MovementAgentActorState = DEG_TO_RAD_MovementAgentActorState;
}
}   // namespace ns_init_DEG_1_MovementAgentActorState

// @f4 0x142b3aca0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementAgentActorState {
extern float DEG_15_MovementAgentActorState;
extern float fMaxAngleToConsiderForwardC_MovementAgentActorState;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementAgentActorState()
{
    fMaxAngleToConsiderForwardC_MovementAgentActorState = DEG_15_MovementAgentActorState;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementAgentActorState

// @f4 0x142b3acc0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_MovementAgentActorState {
extern float DEG_1_MovementAgentActorState;
extern float fSmallAngleS_MovementAgentActorState;

void init_Movement_Constants_fSmallAngleS_MovementAgentActorState()
{
    fSmallAngleS_MovementAgentActorState = DEG_1_MovementAgentActorState;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_MovementAgentActorState

// @f4 0x142b3ace0  bspathfinding/MovementDefines.h:208
extern float DEG_1_MovementAgentActorState;
extern float fSmallAngleSpeedS_MovementAgentActorState;

void init_Movement_Constants_fSmallAngleSpeedS_MovementAgentActorState()
{
    fSmallAngleSpeedS_MovementAgentActorState = DEG_1_MovementAgentActorState;
}

// @f4 0x142c027a0
namespace ns_atexit_IMovementQueryState_TypeString {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IMovementQueryState_TypeString;
void BSFixedString_dtor(void *object);

void atexit_IMovementQueryState_TypeString() { BSFixedString_dtor(&IMovementQueryState_TypeString); }
}   // namespace ns_atexit_IMovementQueryState_TypeString

// @f4 0x142c027b0
namespace ns_atexit_IMovementSetState_TypeString {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IMovementSetState_TypeString;
void BSFixedString_dtor(void *object);

void atexit_IMovementSetState_TypeString() { BSFixedString_dtor(&IMovementSetState_TypeString); }
}   // namespace ns_atexit_IMovementSetState_TypeString

// @f4 0x142c027c0
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_MovementAgent_vftable;
extern void* autoRegisterMovementAgentActorState;

void atexit_autoRegisterMovementAgentActorState()
{
    autoRegisterMovementAgentActorState = &IBSTCreator_MovementAgent_vftable;
}

// @f4 0x142c02810
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char typeString_MovementAgentActorState;
void BSFixedString_dtor(void *object);

void atexit_MovementAgentActorState_QClassAgentType_typeString() { BSFixedString_dtor(&typeString_MovementAgentActorState); }
